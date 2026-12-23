package main

import (
	"os"
	"path/filepath"
	"strings"
	"testing"

	"github.com/testcase-ac/testcase-ac/backend/internal/verify"
)

func TestFindingLocationIncludesInputProvider(t *testing.T) {
	// Given: a correct-consistency finding from a fixed testcase.
	finding := verify.Finding{
		Filename:      "correct_main.cpp",
		InputFilename: "additional_2.in",
	}

	// When: the text report formats the finding location.
	got := findingLocation(finding)

	// Then: the location includes both the failing file and input provider.
	want := "correct_main.cpp input=additional_2.in"
	if got != want {
		t.Fatalf("findingLocation() = %q, want %q", got, want)
	}
}

func TestFindingLocationIncludesGeneratorSeed(t *testing.T) {
	// Given: a correct-consistency finding from a generator output.
	seed := 7
	finding := verify.Finding{
		Filename:      "correct_main.cpp",
		InputFilename: "generator_sample.cpp",
		Seed:          &seed,
	}

	// When: the text report formats the finding location.
	got := findingLocation(finding)

	// Then: the location includes both provider filename and seed.
	want := "correct_main.cpp input=generator_sample.cpp seed=7"
	if got != want {
		t.Fatalf("findingLocation() = %q, want %q", got, want)
	}
}

func TestVerifyProblemRejectsUnsupportedProblemBeforeLoadingFiles(t *testing.T) {
	root := t.TempDir()
	problemDir := filepath.Join(root, "testcase", "boj", "23043")
	if err := os.MkdirAll(problemDir, 0o755); err != nil {
		t.Fatal(err)
	}
	if err := os.WriteFile(filepath.Join(root, "testcase", "boj", "unsupported.yaml"), []byte("schemaVersion: 1\ninteractive:\n  - 23043\n"), 0o644); err != nil {
		t.Fatal(err)
	}
	if err := os.WriteFile(filepath.Join(problemDir, "metadata.yaml"), []byte("bad: [unclosed\n"), 0o644); err != nil {
		t.Fatal(err)
	}

	report := verifyProblem(problemDir, verify.VerifyOptions{})

	if !report.HasErrorFinding {
		t.Fatalf("HasErrorFinding = false, want true")
	}
	if report.ProblemType != "boj" || report.ExternalID != "23043" {
		t.Fatalf("identity = %s/%s, want boj/23043", report.ProblemType, report.ExternalID)
	}
	if len(report.Findings) != 1 || !strings.Contains(report.Findings[0].Message, "listed as unsupported (interactive)") {
		t.Fatalf("findings = %+v, want unsupported finding", report.Findings)
	}
}

func TestVerifyProblemFailsOnMalformedUnsupportedRegistry(t *testing.T) {
	root := t.TempDir()
	problemDir := filepath.Join(root, "testcase", "boj", "1000")
	if err := os.MkdirAll(problemDir, 0o755); err != nil {
		t.Fatal(err)
	}
	if err := os.WriteFile(filepath.Join(root, "testcase", "boj", "unsupported.yaml"), []byte("schemaVersion: 99\n"), 0o644); err != nil {
		t.Fatal(err)
	}

	report := verifyProblem(problemDir, verify.VerifyOptions{})

	if !report.HasErrorFinding {
		t.Fatalf("HasErrorFinding = false, want true")
	}
	if len(report.Findings) != 1 || !strings.Contains(report.Findings[0].Message, "load unsupported problems") {
		t.Fatalf("findings = %+v, want load unsupported problems finding", report.Findings)
	}
}
