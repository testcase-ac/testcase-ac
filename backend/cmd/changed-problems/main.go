// Command changed-problems selects current testcase problems affected by a Git diff.
package main

import (
	"bytes"
	"encoding/json"
	"errors"
	"flag"
	"fmt"
	"io"
	"os"
	"os/exec"
	"path"
	"path/filepath"
	"sort"
	"strings"

	"github.com/testcase-ac/testcase-ac/backend/internal/authorindex"
	"github.com/testcase-ac/testcase-ac/backend/internal/loader"
)

type commandResult struct {
	AffectedProblemDirs      []string `json:"affectedProblemDirs"`
	SanitizeProblemDirs      []string `json:"sanitizeProblemDirs"`
	UnsupportedRegistryPaths []string `json:"unsupportedRegistryPaths"`
	UnownedTestcasePaths     []string `json:"unownedTestcasePaths"`
}

type changedEntry struct {
	Path   string
	Status string
}

func main() {
	if err := run(os.Args[1:], os.Stdout); err != nil {
		fmt.Fprintln(os.Stderr, err)
		os.Exit(1)
	}
}

// run expects CLI arguments naming a clean tested-merge checkout and its base.
// It writes the affected and unowned paths as JSON to output.
func run(args []string, output io.Writer) error {
	flags := flag.NewFlagSet("changed-problems", flag.ContinueOnError)
	flags.SetOutput(io.Discard)
	repoRoot := flags.String("repo-root", "", "path to the repository root")
	base := flags.String("base", "", "Git base revision")
	if err := flags.Parse(args); err != nil {
		return err
	}
	if strings.TrimSpace(*repoRoot) == "" || strings.TrimSpace(*base) == "" || flags.NArg() != 0 {
		return errors.New("usage: changed-problems --repo-root <path> --base <ref>")
	}

	logicalToPhysical, err := authorindex.LogicalToPhysical(*repoRoot)
	if err != nil {
		return fmt.Errorf("index testcase paths: %w", err)
	}
	changed, err := gitChangedEntries(*repoRoot, *base)
	if err != nil {
		return err
	}
	unsupportedCache := map[string]*loader.UnsupportedProblems{}
	loadUnsupported := func(problemType string) (*loader.UnsupportedProblems, error) {
		if registry, ok := unsupportedCache[problemType]; ok {
			return registry, nil
		}
		registry, err := loader.LoadUnsupportedProblems(filepath.Join(*repoRoot, "testcase", problemType))
		if err != nil {
			return nil, fmt.Errorf("validate testcase/%s/unsupported.yaml: %w", problemType, err)
		}
		unsupportedCache[problemType] = registry
		return registry, nil
	}

	result, err := selectProblems(
		changed,
		logicalToPhysical,
		func(filePath string) (string, error) {
			return problemDirForPath(*repoRoot, filePath)
		},
		func(filePath string) (bool, error) {
			return isDeletedUnsupportedProblemPath(*repoRoot, filePath, loadUnsupported)
		},
	)
	if err != nil {
		return err
	}
	for _, registryPath := range result.UnsupportedRegistryPaths {
		problemType := strings.Split(registryPath, "/")[1]
		if _, err := loadUnsupported(problemType); err != nil {
			return err
		}
	}
	if err := json.NewEncoder(output).Encode(result); err != nil {
		return fmt.Errorf("encode result: %w", err)
	}
	return nil
}

// gitChangedEntries returns repository-relative paths and git status codes changed from base to HEAD.
// The -z flag makes Git delimit status and path tokens with NUL, so unusual path characters remain unambiguous.
func gitChangedEntries(repoRoot, base string) ([]changedEntry, error) {
	output, err := exec.Command(
		"git", "-C", repoRoot, "diff", "--name-status", "-z", "--no-renames", base, "HEAD", "--",
	).CombinedOutput()
	if err != nil {
		return nil, fmt.Errorf("list changed paths: %w: %s", err, strings.TrimSpace(string(output)))
	}
	parts := bytes.Split(output, []byte{0})
	entries := make([]changedEntry, 0, len(parts)/2)
	for i := 0; i+1 < len(parts); i += 2 {
		status := string(parts[i])
		filePath := string(parts[i+1])
		if status == "" || filePath == "" {
			continue
		}
		entries = append(entries, changedEntry{Path: filePath, Status: status})
	}
	return entries, nil
}

// selectProblems combines repository-relative changed entries with the current
// testcase-relative target index and returns sorted affected, sanitizable,
// unsupported registry, and unowned paths. It expects findProblemDirForPath to
// return "" when a path has no current owning problem.
func selectProblems(
	changedEntries []changedEntry,
	logicalToPhysical map[string]string,
	findProblemDirForPath func(string) (string, error),
	isDeletedUnsupported func(string) (bool, error),
) (commandResult, error) {
	affected := map[string]bool{}
	sanitize := map[string]bool{}
	unsupportedRegistries := map[string]bool{}
	unowned := map[string]bool{}

	for _, entry := range changedEntries {
		changedPath := entry.Path
		if !strings.HasPrefix(changedPath, "testcase/") {
			continue
		}
		if isUnsupportedRegistryPath(changedPath) {
			unsupportedRegistries[changedPath] = true
			continue
		}
		if isTestcaseDocPath(changedPath) {
			continue
		}
		if isDeletedUnsupported != nil {
			allowed, err := isDeletedUnsupported(changedPath)
			if err != nil {
				return commandResult{}, err
			}
			if allowed {
				continue
			}
		}
		problemDir, err := findProblemDirForPath(changedPath)
		if err != nil {
			return commandResult{}, err
		}
		sanitizableChange := entry.Status != "D" && isSanitizableCppFile(changedPath)
		if problemDir == "" {
			unowned[changedPath] = true
		} else {
			affected[problemDir] = true
			if sanitizableChange {
				sanitize[problemDir] = true
			}
		}

		logicalPath := strings.TrimPrefix(changedPath, "testcase/")
		physicalPath, ok := logicalToPhysical[logicalPath]
		if !ok || physicalPath != logicalPath {
			continue
		}
		for consumerPath, consumerTarget := range logicalToPhysical {
			if consumerTarget != physicalPath {
				continue
			}
			consumerRepoPath := "testcase/" + consumerPath
			problemDir, err := findProblemDirForPath(consumerRepoPath)
			if err != nil {
				return commandResult{}, err
			}
			if problemDir != "" {
				affected[problemDir] = true
				if sanitizableChange && isSanitizableCppFile(consumerRepoPath) {
					sanitize[problemDir] = true
				}
			}
		}
	}

	return commandResult{
		AffectedProblemDirs:      sortedKeys(affected),
		SanitizeProblemDirs:      sortedKeys(sanitize),
		UnsupportedRegistryPaths: sortedKeys(unsupportedRegistries),
		UnownedTestcasePaths:     sortedKeys(unowned),
	}, nil
}

func isSanitizableCppFile(repoPath string) bool {
	name := path.Base(repoPath)
	ext := strings.ToLower(path.Ext(name))
	if ext != ".c" && ext != ".cpp" {
		return false
	}
	return name == "validator.cpp" ||
		name == "checker.cpp" ||
		loader.IsRoleFile(name, "correct") ||
		loader.IsRoleFile(name, "generator") ||
		loader.IsRoleFile(name, "singlegen")
}

func isUnsupportedRegistryPath(repoPath string) bool {
	parts := strings.Split(repoPath, "/")
	return len(parts) == 3 && parts[0] == "testcase" && parts[1] != "" && parts[2] == "unsupported.yaml"
}

func isTestcaseDocPath(repoPath string) bool {
	switch repoPath {
	case "testcase/FORMAT.md", "testcase/FORMAT.en.md", "testcase/UNSUPPORTED.md":
		return true
	default:
		return false
	}
}

func isDeletedUnsupportedProblemPath(
	repoRoot string,
	repoPath string,
	loadUnsupported func(problemType string) (*loader.UnsupportedProblems, error),
) (bool, error) {
	fullPath := filepath.Join(repoRoot, filepath.FromSlash(repoPath))
	if _, err := os.Lstat(fullPath); err == nil {
		return false, nil
	} else if !errors.Is(err, os.ErrNotExist) {
		return false, fmt.Errorf("inspect deleted testcase path %s: %w", repoPath, err)
	}

	rel := strings.TrimPrefix(repoPath, "testcase/")
	problemType, rest, ok := strings.Cut(rel, "/")
	if !ok || problemType == "" || rest == "" {
		return false, nil
	}

	registry, err := loadUnsupported(problemType)
	if err != nil {
		return false, err
	}
	if registry == nil {
		return false, nil
	}

	if parent := path.Dir(rest); parent != "." && registry.IsUnsupported(parent) {
		return true, nil
	}
	return registry.IsUnsupported(rest), nil
}

// problemDirForPath expects a slash-separated path relative to repoRoot. It
// returns the current problem directory found at that path or its immediate
// parent; missing and non-directory candidates have no owner.
func problemDirForPath(repoRoot, repoPath string) (string, error) {
	for _, candidate := range []string{repoPath, path.Dir(repoPath)} {
		fullPath := filepath.Join(repoRoot, filepath.FromSlash(candidate))
		info, err := os.Stat(fullPath)
		if errors.Is(err, os.ErrNotExist) {
			continue
		}
		if err != nil {
			return "", fmt.Errorf("inspect problem directory %s: %w", candidate, err)
		}
		if !info.IsDir() {
			continue
		}
		isProblem, err := loader.IsProblemDir(fullPath)
		if err != nil {
			return "", fmt.Errorf("inspect problem markers in %s: %w", candidate, err)
		}
		if isProblem {
			return candidate, nil
		}
	}
	return "", nil
}

func sortedKeys(values map[string]bool) []string {
	result := make([]string, 0, len(values))
	for value := range values {
		result = append(result, value)
	}
	sort.Strings(result)
	return result
}
