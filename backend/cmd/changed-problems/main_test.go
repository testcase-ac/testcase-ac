package main

import (
	"bytes"
	"encoding/json"
	"os"
	"os/exec"
	"path"
	"path/filepath"
	"slices"
	"testing"
)

func TestSelectProblems(t *testing.T) {
	tests := []struct {
		name                 string
		changedEntries       []changedEntry
		logicalToPhysical    map[string]string
		problemDirs          map[string]bool
		deletedUnsupported   map[string]bool
		wantAffected         []string
		wantSanitize         []string
		wantUnsupportedPaths []string
		wantUnowned          []string
	}{
		{
			name:           "nested KOI problem",
			changedEntries: []changedEntry{{Path: "testcase/koi/2026/1/elem/3/validator.cpp", Status: "M"}},
			problemDirs:    map[string]bool{"testcase/koi/2026/1/elem/3": true},
			wantAffected:   []string{"testcase/koi/2026/1/elem/3"},
			wantSanitize:   []string{"testcase/koi/2026/1/elem/3"},
		},
		{
			name:           "physical target and current consumer",
			changedEntries: []changedEntry{{Path: "testcase/boj/B/validator.cpp", Status: "M"}},
			logicalToPhysical: map[string]string{
				"boj/B/validator.cpp": "boj/B/validator.cpp",
				"boj/A/validator.cpp": "boj/B/validator.cpp",
			},
			problemDirs: map[string]bool{
				"testcase/boj/A": true,
				"testcase/boj/B": true,
			},
			wantAffected: []string{"testcase/boj/A", "testcase/boj/B"},
			wantSanitize: []string{"testcase/boj/A", "testcase/boj/B"},
		},
		{
			name:           "problem directory symlink",
			changedEntries: []changedEntry{{Path: "testcase/koi/2020/1/high/1", Status: "A"}},
			problemDirs:    map[string]bool{"testcase/koi/2020/1/high/1": true},
			wantAffected:   []string{"testcase/koi/2020/1/high/1"},
		},
		{
			name:           "deleted C++ file in surviving problem skips sanitize",
			changedEntries: []changedEntry{{Path: "testcase/boj/1000/correct_old.cpp", Status: "D"}},
			problemDirs:    map[string]bool{"testcase/boj/1000": true},
			wantAffected:   []string{"testcase/boj/1000"},
		},
		{
			name: "rejected C++ and non-C++ edits skip sanitize",
			changedEntries: []changedEntry{
				{Path: "testcase/boj/1000/rejected_wa.cpp", Status: "A"},
				{Path: "testcase/boj/1001/correct_main.py", Status: "M"},
				{Path: "testcase/boj/1002/metadata.yaml", Status: "M"},
				{Path: "testcase/boj/1003/correct_main.c", Status: "A"},
			},
			problemDirs: map[string]bool{
				"testcase/boj/1000": true,
				"testcase/boj/1001": true,
				"testcase/boj/1002": true,
				"testcase/boj/1003": true,
			},
			wantAffected: []string{"testcase/boj/1000", "testcase/boj/1001", "testcase/boj/1002", "testcase/boj/1003"},
			wantSanitize: []string{"testcase/boj/1003"},
		},
		{
			name:           "entirely deleted problem",
			changedEntries: []changedEntry{{Path: "testcase/boj/1000/validator.cpp", Status: "D"}},
			wantUnowned:    []string{"testcase/boj/1000/validator.cpp"},
		},
		{
			name: "unsupported registry and deleted unsupported problem",
			changedEntries: []changedEntry{
				{Path: "testcase/boj/unsupported.yaml", Status: "M"},
				{Path: "testcase/boj/12096/metadata.yaml", Status: "D"},
				{Path: "testcase/UNSUPPORTED.md", Status: "M"},
			},
			deletedUnsupported:   map[string]bool{"testcase/boj/12096/metadata.yaml": true},
			wantUnsupportedPaths: []string{"testcase/boj/unsupported.yaml"},
		},
		{
			name:           "outside testcase",
			changedEntries: []changedEntry{{Path: "backend/main.go", Status: "M"}},
		},
	}

	for _, tt := range tests {
		t.Run(tt.name, func(t *testing.T) {
			findProblemDirForPath := func(filePath string) (string, error) {
				if tt.problemDirs[filePath] {
					return filePath, nil
				}
				parent := path.Dir(filePath)
				if tt.problemDirs[parent] {
					return parent, nil
				}
				return "", nil
			}
			isDeletedUnsupported := func(filePath string) (bool, error) {
				return tt.deletedUnsupported[filePath], nil
			}

			got, err := selectProblems(tt.changedEntries, tt.logicalToPhysical, findProblemDirForPath, isDeletedUnsupported)
			if err != nil {
				t.Fatal(err)
			}
			if !slices.Equal(got.AffectedProblemDirs, nonNil(tt.wantAffected)) {
				t.Fatalf("affectedProblemDirs = %v, want %v", got.AffectedProblemDirs, tt.wantAffected)
			}
			if !slices.Equal(got.SanitizeProblemDirs, nonNil(tt.wantSanitize)) {
				t.Fatalf("sanitizeProblemDirs = %v, want %v", got.SanitizeProblemDirs, tt.wantSanitize)
			}
			if !slices.Equal(got.UnsupportedRegistryPaths, nonNil(tt.wantUnsupportedPaths)) {
				t.Fatalf("unsupportedRegistryPaths = %v, want %v", got.UnsupportedRegistryPaths, tt.wantUnsupportedPaths)
			}
			if !slices.Equal(got.UnownedTestcasePaths, nonNil(tt.wantUnowned)) {
				t.Fatalf("unownedTestcasePaths = %v, want %v", got.UnownedTestcasePaths, tt.wantUnowned)
			}
		})
	}
}

func TestRun(t *testing.T) {
	repoRoot := t.TempDir()
	runGit(t, repoRoot, "init", "-q")
	writeFile(t, filepath.Join(repoRoot, "testcase", "boj", "B", "validator.cpp"), "base\n")
	consumerPath := filepath.Join(repoRoot, "testcase", "boj", "A", "validator.cpp")
	if err := os.MkdirAll(filepath.Dir(consumerPath), 0o755); err != nil {
		t.Fatal(err)
	}
	if err := os.Symlink(filepath.Join("..", "B", "validator.cpp"), consumerPath); err != nil {
		t.Fatal(err)
	}
	commitAll(t, repoRoot, "base")
	base := runGit(t, repoRoot, "rev-parse", "HEAD")

	writeFile(t, filepath.Join(repoRoot, "testcase", "boj", "B", "validator.cpp"), "changed\n")
	commitAll(t, repoRoot, "change target")

	var output bytes.Buffer
	if err := run([]string{"--repo-root", repoRoot, "--base", base}, &output); err != nil {
		t.Fatal(err)
	}
	var got commandResult
	if err := json.Unmarshal(output.Bytes(), &got); err != nil {
		t.Fatal(err)
	}
	want := []string{"testcase/boj/A", "testcase/boj/B"}
	if !slices.Equal(got.AffectedProblemDirs, want) {
		t.Fatalf("affectedProblemDirs = %v, want %v", got.AffectedProblemDirs, want)
	}
	if !slices.Equal(got.SanitizeProblemDirs, want) {
		t.Fatalf("sanitizeProblemDirs = %v, want %v", got.SanitizeProblemDirs, want)
	}
	if got.UnownedTestcasePaths == nil || len(got.UnownedTestcasePaths) != 0 {
		t.Fatalf("unownedTestcasePaths = %v, want []", got.UnownedTestcasePaths)
	}
}

func TestRunSanitizeProblemDirsSkipsDeletedCpp(t *testing.T) {
	repoRoot := t.TempDir()
	runGit(t, repoRoot, "init", "-q")
	writeFile(t, filepath.Join(repoRoot, "testcase", "boj", "1000", "correct_keep.cpp"), "int main(){}\n")
	writeFile(t, filepath.Join(repoRoot, "testcase", "boj", "1000", "correct_drop.cpp"), "int main(){}\n")
	writeFile(t, filepath.Join(repoRoot, "testcase", "boj", "1001", "correct_main.CPP"), "int main(){}\n")
	commitAll(t, repoRoot, "base")
	base := runGit(t, repoRoot, "rev-parse", "HEAD")

	if err := os.Remove(filepath.Join(repoRoot, "testcase", "boj", "1000", "correct_drop.cpp")); err != nil {
		t.Fatal(err)
	}
	writeFile(t, filepath.Join(repoRoot, "testcase", "boj", "1001", "correct_main.CPP"), "int main(){return 0;}\n")
	commitAll(t, repoRoot, "delete and update C++")

	var output bytes.Buffer
	if err := run([]string{"--repo-root", repoRoot, "--base", base}, &output); err != nil {
		t.Fatal(err)
	}
	var got commandResult
	if err := json.Unmarshal(output.Bytes(), &got); err != nil {
		t.Fatal(err)
	}
	if want := []string{"testcase/boj/1000", "testcase/boj/1001"}; !slices.Equal(got.AffectedProblemDirs, want) {
		t.Fatalf("affectedProblemDirs = %v, want %v", got.AffectedProblemDirs, want)
	}
	if want := []string{"testcase/boj/1001"}; !slices.Equal(got.SanitizeProblemDirs, want) {
		t.Fatalf("sanitizeProblemDirs = %v, want %v", got.SanitizeProblemDirs, want)
	}
}

func TestRunAllowsRemovingProblemListedInUnsupportedRegistry(t *testing.T) {
	repoRoot := t.TempDir()
	runGit(t, repoRoot, "init", "-q")
	writeFile(t, filepath.Join(repoRoot, "testcase", "boj", "12096", "metadata.yaml"), "title: \"\"\n")
	commitAll(t, repoRoot, "base")
	base := runGit(t, repoRoot, "rev-parse", "HEAD")

	if err := os.RemoveAll(filepath.Join(repoRoot, "testcase", "boj", "12096")); err != nil {
		t.Fatal(err)
	}
	writeFile(t, filepath.Join(repoRoot, "testcase", "boj", "unsupported.yaml"), "schemaVersion: 1\njoke:\n  - 12096\n")
	commitAll(t, repoRoot, "mark 12096 unsupported")

	var output bytes.Buffer
	if err := run([]string{"--repo-root", repoRoot, "--base", base}, &output); err != nil {
		t.Fatal(err)
	}
	var got commandResult
	if err := json.Unmarshal(output.Bytes(), &got); err != nil {
		t.Fatal(err)
	}
	if len(got.AffectedProblemDirs) != 0 {
		t.Fatalf("affectedProblemDirs = %v, want []", got.AffectedProblemDirs)
	}
	if want := []string{"testcase/boj/unsupported.yaml"}; !slices.Equal(got.UnsupportedRegistryPaths, want) {
		t.Fatalf("unsupportedRegistryPaths = %v, want %v", got.UnsupportedRegistryPaths, want)
	}
	if len(got.UnownedTestcasePaths) != 0 {
		t.Fatalf("unownedTestcasePaths = %v, want []", got.UnownedTestcasePaths)
	}
}

func TestRunAllowsStrippingProvidersFromPreservedUnsupportedProblem(t *testing.T) {
	repoRoot := t.TempDir()
	runGit(t, repoRoot, "init", "-q")
	writeFile(t, filepath.Join(repoRoot, "testcase", "boj", "25672", "metadata.yaml"), "title: Even and Odd Combinations\n")
	writeFile(t, filepath.Join(repoRoot, "testcase", "boj", "25672", "correct_main.rs"), "fn main() {}\n")
	writeFile(t, filepath.Join(repoRoot, "testcase", "boj", "25672", "generator_sample.cpp"), "int main() {}\n")
	commitAll(t, repoRoot, "base")
	base := runGit(t, repoRoot, "rev-parse", "HEAD")

	if err := os.Remove(filepath.Join(repoRoot, "testcase", "boj", "25672", "generator_sample.cpp")); err != nil {
		t.Fatal(err)
	}
	writeFile(t, filepath.Join(repoRoot, "testcase", "boj", "unsupported.yaml"), "schemaVersion: 1\ntwoStep:\n  - 25672\n")
	commitAll(t, repoRoot, "strip generator from unsupported 25672")

	var output bytes.Buffer
	if err := run([]string{"--repo-root", repoRoot, "--base", base}, &output); err != nil {
		t.Fatal(err)
	}
	var got commandResult
	if err := json.Unmarshal(output.Bytes(), &got); err != nil {
		t.Fatal(err)
	}
	if len(got.AffectedProblemDirs) != 0 {
		t.Fatalf("affectedProblemDirs = %v, want []", got.AffectedProblemDirs)
	}
	if len(got.UnownedTestcasePaths) != 0 {
		t.Fatalf("unownedTestcasePaths = %v, want []", got.UnownedTestcasePaths)
	}
}

func TestRunRejectsInvalidUnsupportedRegistry(t *testing.T) {
	repoRoot := t.TempDir()
	runGit(t, repoRoot, "init", "-q")
	writeFile(t, filepath.Join(repoRoot, "testcase", "boj", "1000", "metadata.yaml"), "title: A+B\n")
	commitAll(t, repoRoot, "base")
	base := runGit(t, repoRoot, "rev-parse", "HEAD")

	writeFile(t, filepath.Join(repoRoot, "testcase", "boj", "unsupported.yaml"), "schemaVersion: 1\ninvalidBucket:\n  - 1000\n")
	commitAll(t, repoRoot, "bad unsupported registry")

	var output bytes.Buffer
	if err := run([]string{"--repo-root", repoRoot, "--base", base}, &output); err == nil {
		t.Fatal("run() succeeded for invalid unsupported.yaml, want error")
	}
}

func nonNil(values []string) []string {
	if values == nil {
		return []string{}
	}
	return values
}

func writeFile(t *testing.T, filePath, content string) {
	t.Helper()
	if err := os.MkdirAll(filepath.Dir(filePath), 0o755); err != nil {
		t.Fatal(err)
	}
	if err := os.WriteFile(filePath, []byte(content), 0o644); err != nil {
		t.Fatal(err)
	}
}

func commitAll(t *testing.T, repoRoot, message string) {
	t.Helper()
	runGit(t, repoRoot, "add", "testcase")
	runGit(t, repoRoot, "-c", "user.name=Test", "-c", "user.email=test@example.com", "commit", "-q", "-m", message)
}

func runGit(t *testing.T, repoRoot string, args ...string) string {
	t.Helper()
	gitArgs := append([]string{"-C", repoRoot}, args...)
	output, err := exec.Command("git", gitArgs...).CombinedOutput()
	if err != nil {
		t.Fatalf("git %v: %v\n%s", args, err, output)
	}
	return string(bytes.TrimSpace(output))
}
