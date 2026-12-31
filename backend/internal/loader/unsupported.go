package loader

import (
	"bytes"
	"errors"
	"fmt"
	"io"
	"io/fs"
	"path"
	"path/filepath"
	"slices"
	"strings"

	"github.com/testcase-ac/testcase-ac/backend/contracts"
	"go.yaml.in/yaml/v3"
)

const unsupportedProblemsName = "unsupported.yaml"

// UnsupportedReason classifies why a problem is out of scope for testcase.ac.
type UnsupportedReason = contracts.UnsupportedReason

const (
	UnsupportedReasonInteractive            = contracts.UnsupportedReasonInteractive
	UnsupportedReasonFunctionImplementation = contracts.UnsupportedReasonFunctionImplementation
	UnsupportedReasonTwoStep                = contracts.UnsupportedReasonTwoStep
	UnsupportedReasonJoke                   = contracts.UnsupportedReasonJoke
	UnsupportedReasonScoring                = contracts.UnsupportedReasonScoring
	UnsupportedReasonTextOnly               = contracts.UnsupportedReasonTextOnly
	UnsupportedReasonPlatformSpecific       = contracts.UnsupportedReasonPlatformSpecific
	UnsupportedReasonEsotericLanguage       = contracts.UnsupportedReasonEsotericLanguage
)

var unsupportedReasonOrder = []UnsupportedReason{
	UnsupportedReasonInteractive,
	UnsupportedReasonFunctionImplementation,
	UnsupportedReasonTwoStep,
	UnsupportedReasonJoke,
	UnsupportedReasonScoring,
	UnsupportedReasonTextOnly,
	UnsupportedReasonPlatformSpecific,
	UnsupportedReasonEsotericLanguage,
}

// UnsupportedProblems holds the unsupported problem registry for one problem type.
type UnsupportedProblems struct {
	reasonsByID map[string][]UnsupportedReason
}

// Reasons returns the deduplicated unsupported reasons for externalID in canonical reason order.
func (u *UnsupportedProblems) Reasons(externalID string) []UnsupportedReason {
	if u == nil {
		return nil
	}
	reasons := u.reasonsByID[externalID]
	if len(reasons) == 0 {
		return nil
	}
	return slices.Clone(reasons)
}

// IsUnsupported reports whether externalID is listed in the registry.
func (u *UnsupportedProblems) IsUnsupported(externalID string) bool {
	return u != nil && len(u.reasonsByID[externalID]) > 0
}

// BuildUnsupportedProblems loads testcase/<type>/unsupported.yaml for every problem type directory.
func BuildUnsupportedProblems(testcaseRoot string) (map[string]*UnsupportedProblems, error) {
	return newProblemLoader().buildUnsupportedProblems(testcaseRoot)
}

// LoadUnsupportedProblems loads testcase/<type>/unsupported.yaml if present.
// When the file does not exist, it returns (nil, nil).
func LoadUnsupportedProblems(typePath string) (*UnsupportedProblems, error) {
	return newProblemLoader().loadUnsupportedProblems(typePath)
}

func (l problemLoader) buildUnsupportedProblems(testcaseRoot string) (map[string]*UnsupportedProblems, error) {
	registries := make(map[string]*UnsupportedProblems)
	err := l.forEachTypeDir(testcaseRoot, func(problemType, typePath string) error {
		registry, err := l.loadUnsupportedProblems(typePath)
		if err != nil {
			return fmt.Errorf("load unsupported problems %s: %w", problemType, err)
		}
		if registry != nil {
			registries[problemType] = registry
		}
		return nil
	})
	if err != nil {
		return nil, err
	}
	return registries, nil
}

// ResolveProblemIdentity resolves (testcaseRoot, problemType, externalID) for a problem
// directory located under a "testcase" directory. It supports both flat IDs (boj/1000)
// and nested IDs (koi/2026/1/elem/3).
func ResolveProblemIdentity(problemDir string) (testcaseRoot, problemType, externalID string, ok bool) {
	cleaned := filepath.Clean(problemDir)
	if abs, err := filepath.Abs(cleaned); err == nil {
		cleaned = abs
	}

	current := cleaned
	for {
		parent := filepath.Dir(current)
		if filepath.Base(current) == "testcase" {
			rel, err := filepath.Rel(current, cleaned)
			if err == nil && rel != "." && !strings.HasPrefix(rel, "..") {
				slashed := filepath.ToSlash(rel)
				if pType, extID, found := strings.Cut(slashed, "/"); found && pType != "" && extID != "" {
					return current, pType, extID, true
				}
			}
		}
		if parent == current {
			break
		}
		current = parent
	}
	return "", "", "", false
}

func (l problemLoader) loadUnsupportedProblems(typePath string) (*UnsupportedProblems, error) {
	registryPath := filepath.Join(typePath, unsupportedProblemsName)
	data, err := l.files.ReadFile(registryPath)
	if err != nil {
		if errors.Is(err, fs.ErrNotExist) {
			return nil, nil
		}
		return nil, err
	}
	return parseUnsupportedProblems(data)
}

func parseUnsupportedProblems(data []byte) (*UnsupportedProblems, error) {
	var doc yaml.Node
	decoder := yaml.NewDecoder(bytes.NewReader(data))
	if err := decoder.Decode(&doc); err != nil {
		if errors.Is(err, io.EOF) {
			return nil, fmt.Errorf("parse unsupported problems: empty file")
		}
		return nil, fmt.Errorf("parse unsupported problems: %w", err)
	}
	var extra yaml.Node
	if err := decoder.Decode(&extra); err != nil && !errors.Is(err, io.EOF) {
		return nil, fmt.Errorf("parse unsupported problems: %w", err)
	} else if err == nil {
		return nil, fmt.Errorf("parse unsupported problems: unexpected additional YAML document")
	}

	if doc.Kind != yaml.DocumentNode || len(doc.Content) != 1 || doc.Content[0].Kind != yaml.MappingNode {
		return nil, fmt.Errorf("parse unsupported problems: root must be a YAML mapping")
	}
	root := doc.Content[0]

	knownReasons := make(map[string]UnsupportedReason, len(unsupportedReasonOrder))
	for _, reason := range unsupportedReasonOrder {
		knownReasons[string(reason)] = reason
	}

	seenKeys := make(map[string]bool, len(root.Content)/2)
	nodesByReason := make(map[UnsupportedReason]*yaml.Node, len(unsupportedReasonOrder))
	hasSchemaVersion := false

	for i := 0; i < len(root.Content); i += 2 {
		keyNode := root.Content[i]
		valNode := root.Content[i+1]
		if keyNode.Kind != yaml.ScalarNode || keyNode.Tag != "!!str" {
			return nil, fmt.Errorf("parse unsupported problems: top-level keys must be strings")
		}
		key := keyNode.Value
		if seenKeys[key] {
			return nil, fmt.Errorf("parse unsupported problems: duplicate top-level key %q", key)
		}
		seenKeys[key] = true

		if key == "schemaVersion" {
			if valNode.Kind != yaml.ScalarNode || valNode.Tag != "!!int" || valNode.Value != "1" {
				return nil, fmt.Errorf("unsupported schemaVersion %q", valNode.Value)
			}
			hasSchemaVersion = true
			continue
		}

		reason, ok := knownReasons[key]
		if !ok {
			return nil, fmt.Errorf("parse unsupported problems: unknown field %q", key)
		}
		nodesByReason[reason] = valNode
	}

	if !hasSchemaVersion {
		return nil, fmt.Errorf("unsupported schemaVersion 0")
	}

	reasonsByID := make(map[string][]UnsupportedReason)
	for _, reason := range unsupportedReasonOrder {
		node := nodesByReason[reason]
		if node == nil {
			continue
		}
		ids, err := parseUnsupportedIDList(reason, *node)
		if err != nil {
			return nil, err
		}
		for _, id := range ids {
			if !slices.Contains(reasonsByID[id], reason) {
				reasonsByID[id] = append(reasonsByID[id], reason)
			}
		}
	}

	return &UnsupportedProblems{reasonsByID: reasonsByID}, nil
}

func parseUnsupportedIDList(reason UnsupportedReason, node yaml.Node) ([]string, error) {
	if node.Kind == 0 || node.Tag == "!!null" {
		return nil, nil
	}
	if node.Kind != yaml.SequenceNode {
		return nil, fmt.Errorf("%s must be a list of problem IDs", reason)
	}
	ids := make([]string, 0, len(node.Content))
	for _, item := range node.Content {
		if item.Kind != yaml.ScalarNode || (item.Tag != "!!str" && item.Tag != "!!int") {
			return nil, fmt.Errorf("%s entries must be string or integer problem IDs", reason)
		}
		id := item.Value
		if item.Tag == "!!int" && !isPlainDecimalDigits(id) {
			return nil, fmt.Errorf("%s integer ID %q must use plain base-10 digits", reason, id)
		}
		if id == "" || id == "." || strings.TrimSpace(id) != id || strings.Contains(id, `\`) {
			return nil, fmt.Errorf("%s contains invalid problem ID %q", reason, id)
		}
		if strings.HasPrefix(id, "/") || strings.HasSuffix(id, "/") || path.Clean(id) != id || strings.HasPrefix(id, "..") {
			return nil, fmt.Errorf("%s contains invalid problem ID %q", reason, id)
		}
		ids = append(ids, id)
	}
	return ids, nil
}

func isPlainDecimalDigits(value string) bool {
	if value == "" {
		return false
	}
	for i := 0; i < len(value); i++ {
		if value[i] < '0' || value[i] > '9' {
			return false
		}
	}
	return true
}
