package loader

import (
	"os"
	"path/filepath"
	"slices"
	"testing"
)

func TestLoadUnsupportedProblemsParsesIntsStringsAndDeduplicates(t *testing.T) {
	loader := newFakeProblemLoader(map[string]string{
		"boj/" + unsupportedProblemsName: `schemaVersion: 1
interactive:
  - 23043
  - 23043
functionImplementation:
  - 15596
twoStep:
  - "19938"
joke:
  - 12096
  - 23043
scoring: []
textOnly:
  - 27719
platformSpecific:
  - 7287
esotericLanguage:
  - 1809
`,
	})

	registry, err := loader.loadUnsupportedProblems("boj")
	if err != nil {
		t.Fatal(err)
	}
	if registry == nil {
		t.Fatal("loadUnsupportedProblems() = nil, want registry")
	}

	if got, want := registry.Reasons("23043"), []UnsupportedReason{UnsupportedReasonInteractive, UnsupportedReasonJoke}; !slices.Equal(got, want) {
		t.Fatalf("Reasons(23043) = %v, want %v", got, want)
	}
	if got, want := registry.Reasons("15596"), []UnsupportedReason{UnsupportedReasonFunctionImplementation}; !slices.Equal(got, want) {
		t.Fatalf("Reasons(15596) = %v, want %v", got, want)
	}
	if got, want := registry.Reasons("19938"), []UnsupportedReason{UnsupportedReasonTwoStep}; !slices.Equal(got, want) {
		t.Fatalf("Reasons(19938) = %v, want %v", got, want)
	}
	if got, want := registry.Reasons("27719"), []UnsupportedReason{UnsupportedReasonTextOnly}; !slices.Equal(got, want) {
		t.Fatalf("Reasons(27719) = %v, want %v", got, want)
	}
	if got, want := registry.Reasons("7287"), []UnsupportedReason{UnsupportedReasonPlatformSpecific}; !slices.Equal(got, want) {
		t.Fatalf("Reasons(7287) = %v, want %v", got, want)
	}
	if got, want := registry.Reasons("1809"), []UnsupportedReason{UnsupportedReasonEsotericLanguage}; !slices.Equal(got, want) {
		t.Fatalf("Reasons(1809) = %v, want %v", got, want)
	}
	if registry.IsUnsupported("1000") {
		t.Fatal("IsUnsupported(1000) = true, want false")
	}
}

func TestLoadUnsupportedProblemsMissingFileReturnsNil(t *testing.T) {
	loader := newFakeProblemLoader(map[string]string{})

	registry, err := loader.loadUnsupportedProblems("boj")
	if err != nil {
		t.Fatal(err)
	}
	if registry != nil {
		t.Fatalf("loadUnsupportedProblems() = %#v, want nil", registry)
	}
}

func TestParseUnsupportedProblemsRejectsInvalidInput(t *testing.T) {
	tests := []struct {
		name    string
		content string
	}{
		{
			name:    "empty file",
			content: "",
		},
		{
			name:    "unsupported schemaVersion",
			content: "schemaVersion: 2\n",
		},
		{
			name:    "fractional schemaVersion",
			content: "schemaVersion: 1.5\n",
		},
		{
			name:    "string schemaVersion",
			content: "schemaVersion: \"1\"\n",
		},
		{
			name:    "duplicate top-level key",
			content: "schemaVersion: 1\njoke:\n  - 1237\njoke:\n  - 12096\n",
		},
		{
			name:    "unknown reason key",
			content: "schemaVersion: 1\nother:\n  - 1000\n",
		},
		{
			name:    "non-list bucket",
			content: "schemaVersion: 1\ninteractive: 23043\n",
		},
		{
			name:    "boolean entry",
			content: "schemaVersion: 1\ninteractive:\n  - true\n",
		},
		{
			name:    "null entry",
			content: "schemaVersion: 1\ninteractive:\n  - null\n",
		},
		{
			name:    "dot entry",
			content: "schemaVersion: 1\ninteractive:\n  - \".\"\n",
		},
		{
			name:    "backslash entry",
			content: "schemaVersion: 1\ninteractive:\n  - '2026\\1'\n",
		},
		{
			name:    "non-canonical int underscore",
			content: "schemaVersion: 1\ninteractive:\n  - 1_000\n",
		},
		{
			name:    "non-canonical int hex",
			content: "schemaVersion: 1\ninteractive:\n  - 0x10\n",
		},
		{
			name:    "non-canonical int signed",
			content: "schemaVersion: 1\ninteractive:\n  - +23043\n",
		},
		{
			name:    "whitespace-padded entry",
			content: "schemaVersion: 1\ninteractive:\n  - \" 23043 \"\n",
		},
		{
			name:    "parent traversal entry",
			content: "schemaVersion: 1\ninteractive:\n  - \"../1000\"\n",
		},
	}

	for _, tt := range tests {
		t.Run(tt.name, func(t *testing.T) {
			if _, err := parseUnsupportedProblems([]byte(tt.content)); err == nil {
				t.Fatalf("parseUnsupportedProblems(%s) succeeded, want error", tt.name)
			}
		})
	}
}

func TestResolveProblemIdentityAndLoadNestedUnsupported(t *testing.T) {
	root := t.TempDir()
	koiDir := filepath.Join(root, "testcase", "koi", "2026", "1", "high", "4")
	if err := os.MkdirAll(koiDir, 0o755); err != nil {
		t.Fatal(err)
	}
	registryPath := filepath.Join(root, "testcase", "koi", unsupportedProblemsName)
	if err := os.WriteFile(registryPath, []byte("schemaVersion: 1\ninteractive:\n  - 2026/1/high/4\n"), 0o644); err != nil {
		t.Fatal(err)
	}

	testcaseRoot, problemType, externalID, ok := ResolveProblemIdentity(koiDir)
	if !ok {
		t.Fatal("ResolveProblemIdentity() ok = false, want true")
	}
	if testcaseRoot != filepath.Join(root, "testcase") || problemType != "koi" || externalID != "2026/1/high/4" {
		t.Fatalf("ResolveProblemIdentity() = (%q, %q, %q), want (%q, %q, %q)", testcaseRoot, problemType, externalID, filepath.Join(root, "testcase"), "koi", "2026/1/high/4")
	}

	registry, err := LoadUnsupportedProblems(filepath.Join(testcaseRoot, problemType))
	if err != nil {
		t.Fatal(err)
	}
	if want := []UnsupportedReason{UnsupportedReasonInteractive}; !slices.Equal(registry.Reasons(externalID), want) {
		t.Fatalf("Reasons(%q) = %v, want %v", externalID, registry.Reasons(externalID), want)
	}
}

func TestBuildUnsupportedProblemsLoadsPerTypeRegistries(t *testing.T) {
	root := t.TempDir()
	if err := os.MkdirAll(filepath.Join(root, "boj"), 0o755); err != nil {
		t.Fatal(err)
	}
	if err := os.MkdirAll(filepath.Join(root, "koi"), 0o755); err != nil {
		t.Fatal(err)
	}
	if err := os.WriteFile(
		filepath.Join(root, "boj", unsupportedProblemsName),
		[]byte("schemaVersion: 1\ninteractive:\n  - 23043\n"),
		0o644,
	); err != nil {
		t.Fatal(err)
	}

	registries, err := BuildUnsupportedProblems(root)
	if err != nil {
		t.Fatal(err)
	}
	if len(registries) != 1 {
		t.Fatalf("len(registries) = %d, want 1", len(registries))
	}
	if got, want := registries["boj"].Reasons("23043"), []UnsupportedReason{UnsupportedReasonInteractive}; !slices.Equal(got, want) {
		t.Fatalf("boj Reasons(23043) = %v, want %v", got, want)
	}
	if registries["koi"] != nil {
		t.Fatalf("registries[koi] = %#v, want nil", registries["koi"])
	}

	missing, err := BuildUnsupportedProblems(filepath.Join(root, "does-not-exist"))
	if err != nil {
		t.Fatal(err)
	}
	if len(missing) != 0 {
		t.Fatalf("len(missing) = %d, want 0", len(missing))
	}
}
