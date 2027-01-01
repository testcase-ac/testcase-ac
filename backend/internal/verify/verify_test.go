package verify

import (
	"context"
	"fmt"
	"reflect"
	"strings"
	"testing"
	"time"

	"github.com/testcase-ac/testcase-ac/backend/contracts"
	"github.com/testcase-ac/testcase-ac/backend/internal/executor"
	"github.com/testcase-ac/testcase-ac/backend/internal/loader"
)

func TestMissingValidatorFails(t *testing.T) {
	problem := fakeProblem(
		[]string{"correct_main.py"},
		nil,
		[]loader.TestcaseFile{{Filename: "testcase_1.txt", Content: "1\n"}},
		false,
	)

	report := fakeVerifier(newFakeExecutor()).verifyProblem(context.Background(), problem)

	if !report.HasErrorFinding {
		t.Fatalf("HasErrorFinding = false, want true")
	}
	if !hasFinding(report, SeverityError, StageStatic, "validator.cpp") {
		t.Fatalf("expected missing validator finding, got %+v", report.Findings)
	}
}

func TestWarningFindingDoesNotMarkReportFailed(t *testing.T) {
	problem := fakeProblem(
		nil,
		&loader.CodeFile{Filename: "validator.cpp", Language: contracts.LanguageCpp23},
		[]loader.TestcaseFile{{Filename: "testcase_1.txt", Content: "1\n"}},
		false,
	)

	report := fakeVerifier(newFakeExecutor()).verifyProblem(context.Background(), problem)

	if report.HasErrorFinding {
		t.Fatalf("HasErrorFinding = true, findings = %+v", report.Findings)
	}
	if !hasFinding(report, SeverityWarning, StageStatic, "") {
		t.Fatalf("expected no-correct warning finding, got %+v", report.Findings)
	}
}

func TestLocalValidatorInspectionArtifactsDoNotFailStaticVerification(t *testing.T) {
	problem := fakeProblem(
		[]string{"correct_main.py"},
		&loader.CodeFile{Filename: "validator.cpp", Language: contracts.LanguageCpp23},
		[]loader.TestcaseFile{{Filename: "testcase_1.txt", Content: "1\n"}},
		false,
	)
	problem.UnknownFiles = []string{
		"validator_inspection_summary.txt",
		"testcase_validator_inspection_case.txt",
		"notes.txt",
	}

	report := fakeVerifier(newFakeExecutor()).verifyProblem(context.Background(), problem)

	if !hasFinding(report, SeverityError, StageStatic, "notes.txt") {
		t.Fatalf("expected unrelated unknown file finding, got %+v", report.Findings)
	}
	if hasFinding(report, SeverityError, StageStatic, "validator_inspection_summary.txt") {
		t.Fatalf("inspection summary should be ignored, got %+v", report.Findings)
	}
	if hasFinding(report, SeverityError, StageStatic, "testcase_validator_inspection_case.txt") {
		t.Fatalf("inspection testcase should be ignored, got %+v", report.Findings)
	}
}

func TestOutputOnlyIgnoredMaterialsFailStatically(t *testing.T) {
	problem := loader.Problem{
		ProblemType:   "boj",
		ExternalID:    "1",
		Title:         "Fake",
		TimeLimitMS:   2000,
		MemoryLimitMB: 256,
		OutputOnly:    true,
		CorrectCodes: []loader.CodeFile{{
			Filename: "correct_main.py",
			Content:  "correct_main.py",
			Language: contracts.LanguagePython3,
		}},
		IgnoredOutputOnlyFiles: []loader.IgnoredOutputOnlyFile{
			{Filename: "validator.cpp", Role: "validator"},
			{Filename: "testcase_1.in", Role: "testcase"},
			{Filename: "testcase_1.out", Role: "answer"},
		},
	}

	report := fakeVerifier(newFakeExecutor()).verifyProblem(context.Background(), problem)

	for _, filename := range []string{"validator.cpp", "testcase_1.in", "testcase_1.out"} {
		if !hasFinding(report, SeverityError, StageStatic, filename) {
			t.Fatalf("expected output-only ignored file finding for %s, got %+v", filename, report.Findings)
		}
	}
}

func TestOutputOnlyFullModeRunsCorrectsOnceWithEmptyInput(t *testing.T) {
	fake := newFakeExecutor()
	problem := loader.Problem{
		ProblemType:   "boj",
		ExternalID:    "1",
		Title:         "Fake",
		TimeLimitMS:   2000,
		MemoryLimitMB: 256,
		OutputOnly:    true,
		CorrectCodes: []loader.CodeFile{
			{Filename: "correct_a.py", Content: "correct_a.py", Language: contracts.LanguagePython3},
			{Filename: "correct_b.py", Content: "correct_b.py", Language: contracts.LanguagePython3},
		},
		Checker: &loader.CodeFile{Filename: "checker.cpp", Content: "checker.cpp", Language: contracts.LanguageCpp23},
	}

	report := fakeVerifier(fake).verifyProblem(context.Background(), problem)

	if report.HasErrorFinding {
		t.Fatalf("HasErrorFinding = true, findings = %+v", report.Findings)
	}
	if report.SampledCasesCount != 1 {
		t.Fatalf("SampledCasesCount = %d, want 1", report.SampledCasesCount)
	}
	want := []string{
		"run correct_a.py input=",
		"checker input= participant=correct_a.py jury=correct_a.py",
		"run correct_b.py input=",
		"checker input= participant=correct_b.py jury=correct_a.py",
	}
	if !reflect.DeepEqual(fake.calls, want) {
		t.Fatalf("calls:\n%s\nwant:\n%s", strings.Join(fake.calls, "\n"), strings.Join(want, "\n"))
	}
}

func TestOutputOnlyValidateInputsModeSkipsRuntime(t *testing.T) {
	fake := newFakeExecutor()
	problem := loader.Problem{
		ProblemType:   "boj",
		ExternalID:    "1",
		Title:         "Fake",
		TimeLimitMS:   2000,
		MemoryLimitMB: 256,
		OutputOnly:    true,
		CorrectCodes: []loader.CodeFile{{
			Filename: "correct_main.py",
			Content:  "correct_main.py",
			Language: contracts.LanguagePython3,
		}},
	}

	report := fakeVerifier(fake).verifyProblemWithOptions(context.Background(), problem, VerifyOptions{Mode: VerifyModeValidateInputs})

	if report.HasErrorFinding {
		t.Fatalf("HasErrorFinding = true, findings = %+v", report.Findings)
	}
	if report.SampledCasesCount != 0 {
		t.Fatalf("SampledCasesCount = %d, want 0", report.SampledCasesCount)
	}
	if len(fake.calls) != 0 {
		t.Fatalf("calls:\n%s\nwant none", strings.Join(fake.calls, "\n"))
	}
}

func TestLimitsForAppliesBojLanguagePolicy(t *testing.T) {
	problem := loader.Problem{
		ProblemType:   "boj",
		TimeLimitMS:   2000,
		MemoryLimitMB: 4,
	}

	got := limitsFor(problem, contracts.LanguagePython3)

	if got.TimeSeconds != 8 {
		t.Fatalf("TimeSeconds = %.3f, want 8", got.TimeSeconds)
	}
	if got.MemoryMB != 40 {
		t.Fatalf("MemoryMB = %d, want 40", got.MemoryMB)
	}
}

func TestInputPipelineIsSerial(t *testing.T) {
	fake := newFakeExecutor()
	problem := fakeProblem(
		[]string{"correct_a.py", "correct_b.py"},
		&loader.CodeFile{Filename: "validator.cpp", Language: contracts.LanguageCpp23},
		[]loader.TestcaseFile{
			{Filename: "testcase_1.txt", Content: "1\n"},
			{Filename: "testcase_2.txt", Content: "2\n"},
		},
		true,
	)

	report := fakeVerifier(fake).verifyProblem(context.Background(), problem)

	if report.HasErrorFinding {
		t.Fatalf("HasErrorFinding = true, findings = %+v", report.Findings)
	}
	want := []string{
		"run validator.cpp input=1",
		"run correct_a.py input=1",
		"checker input=1 participant=correct_a.py jury=correct_a.py",
		"run correct_b.py input=1",
		"checker input=1 participant=correct_b.py jury=correct_a.py",
		"run validator.cpp input=2",
		"run correct_a.py input=2",
		"checker input=2 participant=correct_a.py jury=correct_a.py",
		"run correct_b.py input=2",
		"checker input=2 participant=correct_b.py jury=correct_a.py",
	}
	if !reflect.DeepEqual(fake.calls, want) {
		t.Fatalf("calls:\n%s\nwant:\n%s", strings.Join(fake.calls, "\n"), strings.Join(want, "\n"))
	}
}

func TestValidatorRejectStopsInput(t *testing.T) {
	fake := newFakeExecutor()
	fake.setRunResult("validator.cpp", "bad", nil, executor.ExecutionResult{Success: false, Verdict: contracts.VerdictWrongAnswer, ReturnCode: 1})
	fake.setSuccessfulRunResult("validator.cpp", "good", nil, "")
	problem := fakeProblem(
		[]string{"correct_a.py"},
		&loader.CodeFile{Filename: "validator.cpp", Language: contracts.LanguageCpp23},
		[]loader.TestcaseFile{
			{Filename: "testcase_bad.txt", Content: "bad\n"},
			{Filename: "testcase_good.txt", Content: "good\n"},
		},
		true,
	)

	report := fakeVerifier(fake).verifyProblem(context.Background(), problem)

	if !report.HasErrorFinding {
		t.Fatalf("HasErrorFinding = false, want true")
	}
	want := []string{
		"run validator.cpp input=bad",
		"run validator.cpp input=good",
		"run correct_a.py input=good",
		"checker input=good participant=correct_a.py jury=correct_a.py",
	}
	if !reflect.DeepEqual(fake.calls, want) {
		t.Fatalf("calls:\n%s\nwant:\n%s", strings.Join(fake.calls, "\n"), strings.Join(want, "\n"))
	}
}

func TestValidateInputsModeSkipsCorrectAndCheckerAfterValidatorAccepts(t *testing.T) {
	fake := newFakeExecutor()
	problem := fakeProblem(
		[]string{"correct_a.py", "correct_b.py"},
		&loader.CodeFile{Filename: "validator.cpp", Language: contracts.LanguageCpp23},
		[]loader.TestcaseFile{{Filename: "testcase_1.txt", Content: "1\n"}},
		true,
	)

	report := fakeVerifier(fake).verifyProblemWithOptions(context.Background(), problem, VerifyOptions{Mode: VerifyModeValidateInputs})

	if report.HasErrorFinding {
		t.Fatalf("HasErrorFinding = true, findings = %+v", report.Findings)
	}
	want := []string{
		"run validator.cpp input=1",
	}
	if !reflect.DeepEqual(fake.calls, want) {
		t.Fatalf("calls:\n%s\nwant:\n%s", strings.Join(fake.calls, "\n"), strings.Join(want, "\n"))
	}
}

func TestValidateInputsModePreservesFixedTestcaseBytes(t *testing.T) {
	fake := newFakeExecutor()
	problem := fakeProblem(
		[]string{"correct_a.py"},
		&loader.CodeFile{Filename: "validator.cpp", Language: contracts.LanguageCpp23},
		[]loader.TestcaseFile{{Filename: "testcase_1.txt", Content: "value \n"}},
		false,
	)

	report := fakeVerifier(fake).verifyProblemWithOptions(context.Background(), problem, VerifyOptions{Mode: VerifyModeValidateInputs})

	if report.HasErrorFinding {
		t.Fatalf("HasErrorFinding = true, findings = %+v", report.Findings)
	}
	want := []string{"value \n"}
	if got := fake.rawRunInputs["validator.cpp"]; !reflect.DeepEqual(got, want) {
		t.Fatalf("validator inputs = %q, want %q", got, want)
	}
}

func TestValidateInputsModeRunsGeneratorsWithoutDiversityGate(t *testing.T) {
	fake := newFakeExecutor()
	fake.setSuccessfulRunResult("generator_a.py", "", []string{"0"}, "7\n")
	fake.setSuccessfulRunResult("generator_a.py", "", []string{"1"}, "7\n")
	problem := fakeProblem(
		[]string{"correct_a.py"},
		&loader.CodeFile{Filename: "validator.cpp", Language: contracts.LanguageCpp23},
		nil,
		false,
	)
	problem.Generators = []loader.CodeFile{{Filename: "generator_a.py", Language: contracts.LanguagePython3, Content: "generator_a.py"}}

	report := fakeVerifier(fake).verifyProblemWithOptions(context.Background(), problem, VerifyOptions{Mode: VerifyModeValidateInputs})

	if report.HasErrorFinding {
		t.Fatalf("HasErrorFinding = true, findings = %+v", report.Findings)
	}
	wantPrefix := []string{
		"run generator_a.py input= args=0",
		"run validator.cpp input=7",
		"run generator_a.py input= args=1",
		"run validator.cpp input=7",
	}
	if len(fake.calls) < len(wantPrefix) || !reflect.DeepEqual(fake.calls[:len(wantPrefix)], wantPrefix) {
		t.Fatalf("calls prefix:\n%s\nwant:\n%s", strings.Join(fake.calls[:min(len(fake.calls), len(wantPrefix))], "\n"), strings.Join(wantPrefix, "\n"))
	}
}

func TestValidateInputsModePreservesGeneratorStdoutBytes(t *testing.T) {
	fake := newFakeExecutor()
	fake.setSuccessfulRunResult("generator_a.py", "", []string{"0"}, "7 \n")
	problem := fakeProblem(
		[]string{"correct_a.py"},
		&loader.CodeFile{Filename: "validator.cpp", Language: contracts.LanguageCpp23},
		nil,
		false,
	)
	problem.Generators = []loader.CodeFile{{Filename: "generator_a.py", Language: contracts.LanguagePython3, Content: "generator_a.py"}}

	report := fakeVerifier(fake).verifyProblemWithOptions(context.Background(), problem, VerifyOptions{Mode: VerifyModeValidateInputs})

	if report.HasErrorFinding {
		t.Fatalf("HasErrorFinding = true, findings = %+v", report.Findings)
	}
	if got := fake.rawRunInputs["validator.cpp"][0]; got != "7 \n" {
		t.Fatalf("first validator input = %q, want %q", got, "7 \n")
	}
}

func TestValidateInputsModeRunsSinglegenOnce(t *testing.T) {
	fake := newFakeExecutor()
	fake.setSuccessfulRunResult("singlegen_a.py", "", nil, "7\n")
	problem := fakeProblem(
		[]string{"correct_a.py"},
		&loader.CodeFile{Filename: "validator.cpp", Language: contracts.LanguageCpp23},
		nil,
		false,
	)
	problem.Singlegens = []loader.CodeFile{{Filename: "singlegen_a.py", Language: contracts.LanguagePython3, Content: "singlegen_a.py"}}

	report := fakeVerifier(fake).verifyProblemWithOptions(context.Background(), problem, VerifyOptions{Mode: VerifyModeValidateInputs})

	if report.HasErrorFinding {
		t.Fatalf("HasErrorFinding = true, findings = %+v", report.Findings)
	}
	want := []string{
		"run singlegen_a.py input=",
		"run validator.cpp input=7",
	}
	if !reflect.DeepEqual(fake.calls, want) {
		t.Fatalf("calls:\n%s\nwant:\n%s", strings.Join(fake.calls, "\n"), strings.Join(want, "\n"))
	}
}

func TestSinglegenDeterminismUsesExactStdoutBytes(t *testing.T) {
	fake := newFakeExecutor()
	fake.setRunResults("singlegen_a.py", "", nil,
		executor.ExecutionResult{Success: true, Verdict: contracts.VerdictAccepted, Stdout: "7\n"},
		executor.ExecutionResult{Success: true, Verdict: contracts.VerdictAccepted, Stdout: "7 \n"},
	)
	problem := fakeProblem(
		[]string{"correct_a.py"},
		&loader.CodeFile{Filename: "validator.cpp", Language: contracts.LanguageCpp23},
		nil,
		false,
	)
	problem.Singlegens = []loader.CodeFile{{Filename: "singlegen_a.py", Language: contracts.LanguagePython3, Content: "singlegen_a.py"}}

	report := fakeVerifier(fake).verifyProblem(context.Background(), problem)

	if !hasFinding(report, SeverityError, StageSinglegen, "singlegen_a.py") {
		t.Fatalf("expected exact-byte singlegen determinism finding, got %+v", report.Findings)
	}
}

func TestValidateInputsModeSkipsOutputJudgingStaticChecks(t *testing.T) {
	problem := fakeProblem(
		nil,
		&loader.CodeFile{Filename: "validator.cpp", Language: contracts.LanguageCpp23},
		[]loader.TestcaseFile{{Filename: "testcase_1.in", Content: "1\n"}},
		false,
	)
	problem.AnswerFiles = []loader.AnswerFile{
		{Filename: "first.out", Content: "1\n", TargetProviderFilename: "testcase_1.in"},
		{Filename: "second.out", Content: "1\n", TargetProviderFilename: "testcase_1.in"},
	}

	report := fakeVerifier(newFakeExecutor()).verifyProblemWithOptions(context.Background(), problem, VerifyOptions{Mode: VerifyModeValidateInputs})

	if report.HasErrorFinding {
		t.Fatalf("HasErrorFinding = true, findings = %+v", report.Findings)
	}
	if len(report.Findings) != 0 {
		t.Fatalf("findings = %+v, want none", report.Findings)
	}
}

func TestPrimaryCorrectFailureStillRunsRemainingCorrects(t *testing.T) {
	fake := newFakeExecutor()
	fake.setRunResult("correct_a.py", "1", nil, executor.ExecutionResult{Success: false, Verdict: contracts.VerdictRuntimeError, ReturnCode: 1})
	problem := fakeProblem(
		[]string{"correct_a.py", "correct_b.py", "correct_c.py"},
		&loader.CodeFile{Filename: "validator.cpp", Language: contracts.LanguageCpp23},
		[]loader.TestcaseFile{{Filename: "testcase_1.txt", Content: "1\n"}},
		true,
	)

	report := fakeVerifier(fake).verifyProblem(context.Background(), problem)

	if !report.HasErrorFinding {
		t.Fatalf("HasErrorFinding = false, want true")
	}
	want := []string{
		"run validator.cpp input=1",
		"run correct_a.py input=1",
		"run correct_b.py input=1",
		"run correct_c.py input=1",
	}
	if !reflect.DeepEqual(fake.calls, want) {
		t.Fatalf("calls:\n%s\nwant:\n%s", strings.Join(fake.calls, "\n"), strings.Join(want, "\n"))
	}
	if len(fake.checkerCalls) != 0 {
		t.Fatalf("checker calls:\n%s\nwant none", strings.Join(fake.checkerCalls, "\n"))
	}
}

func TestSingleCorrectStillRunsAndCheckerSmokeRuns(t *testing.T) {
	fake := newFakeExecutor()
	problem := fakeProblem(
		[]string{"correct_only.py"},
		&loader.CodeFile{Filename: "validator.cpp", Language: contracts.LanguageCpp23},
		[]loader.TestcaseFile{{Filename: "testcase_1.txt", Content: "1\n"}},
		true,
	)

	report := fakeVerifier(fake).verifyProblem(context.Background(), problem)

	if report.HasErrorFinding {
		t.Fatalf("HasErrorFinding = true, findings = %+v", report.Findings)
	}
	want := []string{
		"run validator.cpp input=1",
		"run correct_only.py input=1",
		"checker input=1 participant=correct_only.py jury=correct_only.py",
	}
	if !reflect.DeepEqual(fake.calls, want) {
		t.Fatalf("calls:\n%s\nwant:\n%s", strings.Join(fake.calls, "\n"), strings.Join(want, "\n"))
	}
}

func TestCorrectConsistencyUsesPrimaryAgainstOthers(t *testing.T) {
	fake := newFakeExecutor()
	problem := fakeProblem(
		[]string{"correct_a.py", "correct_b.py", "correct_c.py"},
		&loader.CodeFile{Filename: "validator.cpp", Language: contracts.LanguageCpp23},
		[]loader.TestcaseFile{{Filename: "testcase_1.txt", Content: "1\n"}},
		true,
	)

	report := fakeVerifier(fake).verifyProblem(context.Background(), problem)

	if report.HasErrorFinding {
		t.Fatalf("HasErrorFinding = true, findings = %+v", report.Findings)
	}
	want := []string{
		"checker input=1 participant=correct_a.py jury=correct_a.py",
		"checker input=1 participant=correct_b.py jury=correct_a.py",
		"checker input=1 participant=correct_c.py jury=correct_a.py",
	}
	if !reflect.DeepEqual(fake.checkerCalls, want) {
		t.Fatalf("checker calls:\n%s\nwant:\n%s", strings.Join(fake.checkerCalls, "\n"), strings.Join(want, "\n"))
	}
}

func TestRejectedAcceptedOnAllSampledInputsFails(t *testing.T) {
	// Given: a rejected solution whose output matches the primary correct solution.
	fake := newFakeExecutor()
	problem := fakeProblem(
		[]string{"correct_a.py"},
		&loader.CodeFile{Filename: "validator.cpp", Language: contracts.LanguageCpp23},
		[]loader.TestcaseFile{{Filename: "testcase_1.txt", Content: "1\n"}},
		false,
	)
	problem.RejectedCodes = []loader.CodeFile{{Filename: "rejected_slow.py", Content: "correct_a.py", Language: contracts.LanguagePython3}}

	// When: full verification samples that input.
	report := fakeVerifier(fake).verifyProblem(context.Background(), problem)

	// Then: the verifier reports that the rejected solution was accepted everywhere.
	finding, ok := findFinding(report, SeverityError, StageRejected, "rejected_slow.py")
	if !ok {
		t.Fatalf("expected rejected solution finding, got %+v", report.Findings)
	}
	if !strings.Contains(finding.Message, "rejected solution was accepted by all sampled case providers") {
		t.Fatalf("message = %q", finding.Message)
	}
}

func TestRejectedNonAcceptedOnSampledInputPassesAndStops(t *testing.T) {
	// Given: the first fixed testcase exposes the rejected solution as wrong.
	fake := newFakeExecutor()
	problem := fakeProblem(
		[]string{"correct_a.py"},
		&loader.CodeFile{Filename: "validator.cpp", Language: contracts.LanguageCpp23},
		[]loader.TestcaseFile{
			{Filename: "testcase_1.txt", Content: "1\n"},
			{Filename: "testcase_2.txt", Content: "2\n"},
		},
		false,
	)
	problem.RejectedCodes = []loader.CodeFile{{Filename: "rejected_slow.py", Content: "rejected_slow.py", Language: contracts.LanguagePython3}}

	// When: full verification samples both inputs.
	report := fakeVerifier(fake).verifyProblem(context.Background(), problem)

	// Then: no rejected finding is emitted and that rejected source is not run again.
	if report.HasErrorFinding {
		t.Fatalf("HasErrorFinding = true, findings = %+v", report.Findings)
	}
	if got := countCalls(fake.calls, "run rejected_slow.py input="); got != 1 {
		t.Fatalf("rejected run count = %d, want 1; calls:\n%s", got, strings.Join(fake.calls, "\n"))
	}
}

func TestValidateInputsModeSkipsRejectedSolutions(t *testing.T) {
	// Given: input-validation mode with a rejected source present.
	fake := newFakeExecutor()
	problem := fakeProblem(
		[]string{"correct_a.py"},
		&loader.CodeFile{Filename: "validator.cpp", Language: contracts.LanguageCpp23},
		[]loader.TestcaseFile{{Filename: "testcase_1.txt", Content: "1\n"}},
		false,
	)
	problem.RejectedCodes = []loader.CodeFile{{Filename: "rejected_slow.py", Content: "rejected_slow.py", Language: contracts.LanguagePython3}}

	// When: verification is limited to input validation.
	report := fakeVerifier(fake).verifyProblemWithOptions(context.Background(), problem, VerifyOptions{Mode: VerifyModeValidateInputs})

	// Then: the rejected source is neither compiled nor run.
	if report.HasErrorFinding {
		t.Fatalf("HasErrorFinding = true, findings = %+v", report.Findings)
	}
	wantCompileCalls := []string{"validator.cpp"}
	if !reflect.DeepEqual(fake.compileCalls, wantCompileCalls) {
		t.Fatalf("compile calls = %v, want %v", fake.compileCalls, wantCompileCalls)
	}
	wantCalls := []string{"run validator.cpp input=1"}
	if !reflect.DeepEqual(fake.calls, wantCalls) {
		t.Fatalf("calls:\n%s\nwant:\n%s", strings.Join(fake.calls, "\n"), strings.Join(wantCalls, "\n"))
	}
}

func TestRejectedCompileFailureReportsCompileErrorOnly(t *testing.T) {
	// Given: a rejected solution that does not compile.
	fake := newFakeExecutor()
	fake.setCompileResult("rejected_slow.py", executor.CompileResult{
		Success: false,
		Stderr:  "compile error",
	})
	problem := fakeProblem(
		[]string{"correct_a.py"},
		&loader.CodeFile{Filename: "validator.cpp", Language: contracts.LanguageCpp23},
		[]loader.TestcaseFile{{Filename: "testcase_1.txt", Content: "1\n"}},
		false,
	)
	problem.RejectedCodes = []loader.CodeFile{{Filename: "rejected_slow.py", Content: "rejected_slow.py", Language: contracts.LanguagePython3}}

	// When: full verification compiles problem source files.
	report := fakeVerifier(fake).verifyProblem(context.Background(), problem)

	// Then: the compile error is reported, but it is not counted as a rejected proof.
	if !hasFinding(report, SeverityError, StageCompile, "rejected_slow.py") {
		t.Fatalf("expected rejected compile finding, got %+v", report.Findings)
	}
	if hasFinding(report, SeverityError, StageRejected, "rejected_slow.py") {
		t.Fatalf("compile failure should not add accepted-all finding, got %+v", report.Findings)
	}
}

func TestRejectedSkipsInputWhenOracleIsBroken(t *testing.T) {
	// Given: the primary correct solution fails, so this input has no usable oracle.
	fake := newFakeExecutor()
	fake.setRunResult("correct_a.py", "1", nil, executor.ExecutionResult{
		Success:    false,
		Verdict:    contracts.VerdictRuntimeError,
		ReturnCode: 1,
	})
	problem := fakeProblem(
		[]string{"correct_a.py"},
		&loader.CodeFile{Filename: "validator.cpp", Language: contracts.LanguageCpp23},
		[]loader.TestcaseFile{{Filename: "testcase_1.txt", Content: "1\n"}},
		false,
	)
	problem.RejectedCodes = []loader.CodeFile{{Filename: "rejected_slow.py", Content: "rejected_slow.py", Language: contracts.LanguagePython3}}

	// When: full verification samples the broken input.
	report := fakeVerifier(fake).verifyProblem(context.Background(), problem)

	// Then: the normal oracle finding remains and rejected verification skips that input.
	if !hasFinding(report, SeverityError, StageCorrectConsistency, "correct_a.py") {
		t.Fatalf("expected correct-consistency finding, got %+v", report.Findings)
	}
	if hasFinding(report, SeverityError, StageRejected, "rejected_slow.py") {
		t.Fatalf("broken oracle input should not add rejected finding, got %+v", report.Findings)
	}
	want := []string{
		"run validator.cpp input=1",
		"run correct_a.py input=1",
	}
	if !reflect.DeepEqual(fake.calls, want) {
		t.Fatalf("calls:\n%s\nwant:\n%s", strings.Join(fake.calls, "\n"), strings.Join(want, "\n"))
	}
}

func TestRejectedSkipsAnswerFileInputWhenCorrectDiffersFromAnswer(t *testing.T) {
	tests := []struct {
		name        string
		withChecker bool
	}{
		{name: "without checker"},
		{name: "with checker", withChecker: true},
	}
	for _, tt := range tests {
		t.Run(tt.name, func(t *testing.T) {
			// Given: a fixed answer file that rejects the correct solution output.
			fake := newFakeExecutor()
			fake.setSuccessfulRunResult("correct_a.py", "1", nil, "actual\n")
			if tt.withChecker {
				fake.setCheckerResult("1", "actual", "expected", executor.ExecutionResult{
					Success:    true,
					Verdict:    contracts.VerdictWrongAnswer,
					ReturnCode: 0,
					Stdout:     "answer mismatch\n",
				})
			}
			problem := fakeProblem(
				[]string{"correct_a.py"},
				&loader.CodeFile{Filename: "validator.cpp", Language: contracts.LanguageCpp23},
				[]loader.TestcaseFile{{Filename: "testcase_1.in", Content: "1\n"}},
				tt.withChecker,
			)
			problem.AnswerFiles = []loader.AnswerFile{{Filename: "testcase_1.out", Content: "expected\n", TargetProviderFilename: "testcase_1.in"}}
			problem.RejectedCodes = []loader.CodeFile{{Filename: "rejected_slow.py", Content: "rejected_slow.py", Language: contracts.LanguagePython3}}

			// When: full verification samples the input with the broken answer oracle.
			report := fakeVerifier(fake).verifyProblem(context.Background(), problem)

			// Then: the normal oracle finding remains and rejected verification skips that input.
			if !hasFinding(report, SeverityError, StageCorrectConsistency, "correct_a.py") {
				t.Fatalf("expected correct-consistency finding, got %+v", report.Findings)
			}
			if hasFinding(report, SeverityError, StageRejected, "rejected_slow.py") {
				t.Fatalf("broken answer oracle should not add rejected finding, got %+v", report.Findings)
			}
			if got := countCalls(fake.calls, "run rejected_slow.py input="); got != 0 {
				t.Fatalf("rejected run count = %d, want 0; calls:\n%s", got, strings.Join(fake.calls, "\n"))
			}
		})
	}
}

func TestOutputOnlyRejectedSolutionUsesEmptyInput(t *testing.T) {
	// Given: an output-only problem with a rejected solution.
	fake := newFakeExecutor()
	problem := loader.Problem{
		ProblemType:   "boj",
		ExternalID:    "1",
		Title:         "Fake",
		TimeLimitMS:   2000,
		MemoryLimitMB: 256,
		OutputOnly:    true,
		CorrectCodes: []loader.CodeFile{{
			Filename: "correct_a.py",
			Content:  "correct_a.py",
			Language: contracts.LanguagePython3,
		}},
		RejectedCodes: []loader.CodeFile{{
			Filename: "rejected_slow.py",
			Content:  "rejected_slow.py",
			Language: contracts.LanguagePython3,
		}},
	}

	// When: full verification runs the implicit output-only case.
	report := fakeVerifier(fake).verifyProblem(context.Background(), problem)

	// Then: the rejected solution is judged against empty stdin and no finding is emitted when it differs.
	if report.HasErrorFinding {
		t.Fatalf("HasErrorFinding = true, findings = %+v", report.Findings)
	}
	want := []string{
		"run correct_a.py input=",
		"run rejected_slow.py input=",
	}
	if !reflect.DeepEqual(fake.calls, want) {
		t.Fatalf("calls:\n%s\nwant:\n%s", strings.Join(fake.calls, "\n"), strings.Join(want, "\n"))
	}
}

func TestCorrectFailureReportsFixedTestcaseProvider(t *testing.T) {
	// Given: a fixed testcase that makes the primary correct solution fail.
	fake := newFakeExecutor()
	fake.setRunResult("correct_a.py", "1", nil, executor.ExecutionResult{
		Success:    false,
		Verdict:    contracts.VerdictRuntimeError,
		ReturnCode: 1,
	})
	problem := fakeProblem(
		[]string{"correct_a.py"},
		&loader.CodeFile{Filename: "validator.cpp", Language: contracts.LanguageCpp23},
		[]loader.TestcaseFile{{Filename: "case_1.in", Content: "1\n"}},
		false,
	)

	// When: verification runs correct-consistency checks.
	report := fakeVerifier(fake).verifyProblem(context.Background(), problem)

	// Then: the finding keeps the failing correct file and the input provider.
	finding, ok := findFinding(report, SeverityError, StageCorrectConsistency, "correct_a.py")
	if !ok {
		t.Fatalf("expected correct failure finding, got %+v", report.Findings)
	}
	if finding.InputFilename != "case_1.in" {
		t.Fatalf("InputFilename = %q, want %q", finding.InputFilename, "case_1.in")
	}
}

func TestCorrectFailureReportsGeneratorProviderAndSeed(t *testing.T) {
	// Given: one generated input makes the primary correct solution fail.
	fake := newFakeExecutor()
	fake.setSuccessfulRunResult("generator_a.py", "", []string{"7"}, "bad\n")
	fake.setRunResult("correct_a.py", "bad", nil, executor.ExecutionResult{
		Success:    false,
		Verdict:    contracts.VerdictRuntimeError,
		ReturnCode: 1,
	})
	problem := fakeProblem(
		[]string{"correct_a.py"},
		&loader.CodeFile{Filename: "validator.cpp", Language: contracts.LanguageCpp23},
		nil,
		false,
	)
	problem.Generators = []loader.CodeFile{{Filename: "generator_a.py", Language: contracts.LanguagePython3, Content: "generator_a.py"}}

	// When: verification runs generator-backed correct-consistency checks.
	report := fakeVerifier(fake).verifyProblem(context.Background(), problem)

	// Then: the finding keeps the failing correct file, generator provider, and seed.
	finding, ok := findFindingWithInput(report, SeverityError, StageCorrectConsistency, "correct_a.py", "generator_a.py")
	if !ok {
		t.Fatalf("expected generator-backed correct failure finding, got %+v", report.Findings)
	}
	if finding.Seed == nil || *finding.Seed != 7 {
		t.Fatalf("Seed = %v, want 7", finding.Seed)
	}
}

func TestAnswerFileMismatchFailsWithoutChecker(t *testing.T) {
	// Given: a testcase answer file whose expected text differs from the correct output.
	fake := newFakeExecutor()
	fake.setSuccessfulRunResult("correct_a.py", "1", nil, "actual\n")
	problem := fakeProblem(
		[]string{"correct_a.py"},
		&loader.CodeFile{Filename: "validator.cpp", Language: contracts.LanguageCpp23},
		[]loader.TestcaseFile{{
			Filename: "testcase_1.in.txt",
			Content:  "1\n",
		}},
		false,
	)
	problem.AnswerFiles = []loader.AnswerFile{{Filename: "testcase_1.out.txt", Content: "expected\n", TargetProviderFilename: "testcase_1.in.txt"}}

	// When: verification runs without a checker.
	report := fakeVerifier(fake).verifyProblem(context.Background(), problem)

	// Then: the answer mismatch is reported as a correct-consistency error.
	if !report.HasErrorFinding {
		t.Fatalf("HasErrorFinding = false, want true")
	}
	if !hasFinding(report, SeverityError, StageCorrectConsistency, "correct_a.py") {
		t.Fatalf("expected answer mismatch finding, got %+v", report.Findings)
	}
}

func TestNoCheckerJudgingUsesRawOutputsForTrailingWhitespace(t *testing.T) {
	t.Run("answer file rejects two extra trailing spaces and accepts one", func(t *testing.T) {
		fake := newFakeExecutor()
		fake.setSuccessfulRunResult("correct_bad.py", "1", nil, "  *  \n *** \n*****\n")
		fake.setSuccessfulRunResult("correct_ok.py", "1", nil, "  * \n *** \n*****\n")
		problem := fakeProblem(
			[]string{"correct_bad.py", "correct_ok.py"},
			&loader.CodeFile{Filename: "validator.cpp", Language: contracts.LanguageCpp23},
			[]loader.TestcaseFile{{Filename: "sample_1.in", Content: "1\n"}},
			false,
		)
		problem.AnswerFiles = []loader.AnswerFile{{
			Filename:               "sample_1.out",
			Content:                "  *\r\n ***\r\n*****\r\n",
			TargetProviderFilename: "sample_1.in",
		}}

		report := fakeVerifier(fake).verifyProblem(context.Background(), problem)

		if !hasFinding(report, SeverityError, StageCorrectConsistency, "correct_bad.py") {
			t.Fatalf("expected trailing-space mismatch finding for correct_bad.py, got %+v", report.Findings)
		}
		if hasFinding(report, SeverityError, StageCorrectConsistency, "correct_ok.py") {
			t.Fatalf("unexpected finding for single-trailing-space output: %+v", report.Findings)
		}
	})

	t.Run("primary vs secondary correct and rejected use raw CompareOutput", func(t *testing.T) {
		fake := newFakeExecutor()
		fake.setSuccessfulRunResult("correct_a.py", "1", nil, "  *\n ***\n*****\n")
		fake.setSuccessfulRunResult("correct_b.py", "1", nil, "  *  \n *** \n*****\n")
		fake.setSuccessfulRunResult("rejected_spaces.py", "1", nil, "  *  \n *** \n*****\n")
		problem := fakeProblem(
			[]string{"correct_a.py", "correct_b.py"},
			&loader.CodeFile{Filename: "validator.cpp", Language: contracts.LanguageCpp23},
			[]loader.TestcaseFile{{Filename: "testcase_1.txt", Content: "1\n"}},
			false,
		)
		problem.RejectedCodes = []loader.CodeFile{{Filename: "rejected_spaces.py", Content: "rejected_spaces.py", Language: contracts.LanguagePython3}}

		report := fakeVerifier(fake).verifyProblem(context.Background(), problem)

		if !hasFinding(report, SeverityError, StageCorrectConsistency, "correct_b.py") {
			t.Fatalf("expected trailing-space mismatch finding for correct_b.py, got %+v", report.Findings)
		}
		if hasFinding(report, SeverityError, StageRejected, "rejected_spaces.py") {
			t.Fatalf("expected rejected_spaces.py to be proved rejected by trailing-space mismatch, got %+v", report.Findings)
		}
		if got := countCalls(fake.calls, "run rejected_spaces.py input="); got != 1 {
			t.Fatalf("rejected run count = %d, want 1; calls:\n%s", got, strings.Join(fake.calls, "\n"))
		}
	})

	t.Run("answer-backed rejected proof uses primary reference stdout under non-transitive CompareOutput", func(t *testing.T) {
		fake := newFakeExecutor()
		fake.setSuccessfulRunResult("correct_a.py", "1", nil, "1\n2\n")
		fake.setSuccessfulRunResult("rejected_spaces.py", "1", nil, "1 \n2\n")
		problem := fakeProblem(
			[]string{"correct_a.py"},
			&loader.CodeFile{Filename: "validator.cpp", Language: contracts.LanguageCpp23},
			[]loader.TestcaseFile{{Filename: "sample_1.in", Content: "1\n"}},
			false,
		)
		problem.AnswerFiles = []loader.AnswerFile{{
			Filename:               "sample_1.out",
			Content:                "1 2\n",
			TargetProviderFilename: "sample_1.in",
		}}
		problem.RejectedCodes = []loader.CodeFile{{Filename: "rejected_spaces.py", Content: "rejected_spaces.py", Language: contracts.LanguagePython3}}

		report := fakeVerifier(fake).verifyProblem(context.Background(), problem)

		if !hasFinding(report, SeverityError, StageRejected, "rejected_spaces.py") {
			t.Fatalf("expected StageRejected finding because stresser accepts rejected_spaces.py against correct_a.py, got %+v", report.Findings)
		}
	})

	t.Run("custom checker still receives CleanStdout-normalized outputs", func(t *testing.T) {
		fake := newFakeExecutor()
		fake.setSuccessfulRunResult("correct_a.py", "1", nil, "  *  \n *** \n\n")
		fake.setSuccessfulRunResult("rejected_a.py", "1", nil, "  * \t\n ***  \n\n")
		problem := fakeProblem(
			[]string{"correct_a.py"},
			&loader.CodeFile{Filename: "validator.cpp", Language: contracts.LanguageCpp23},
			[]loader.TestcaseFile{{Filename: "sample_1.in", Content: "1\n"}},
			true,
		)
		problem.AnswerFiles = []loader.AnswerFile{{
			Filename:               "sample_1.out",
			Content:                "  *  \n ***  \n\n",
			TargetProviderFilename: "sample_1.in",
		}}
		problem.RejectedCodes = []loader.CodeFile{{Filename: "rejected_a.py", Content: "rejected_a.py", Language: contracts.LanguagePython3}}

		_ = fakeVerifier(fake).verifyProblem(context.Background(), problem)

		want := []checkerCall{
			{input: "1\n", participant: "  *\n ***", jury: "  *\n ***"},
			{input: "1\n", participant: "  *\n ***", jury: "  *\n ***"},
			{input: "1\n", participant: "  *\n ***", jury: "  *\n ***"},
		}
		if !reflect.DeepEqual(fake.rawCheckerCalls, want) {
			t.Fatalf("rawCheckerCalls = %#v, want %#v", fake.rawCheckerCalls, want)
		}
	})
}

func TestAnswerFileMismatchThroughCheckerFails(t *testing.T) {
	// Given: a checker-backed testcase answer file that rejects the correct output.
	fake := newFakeExecutor()
	fake.setSuccessfulRunResult("correct_a.py", "1", nil, "actual\n")
	fake.setCheckerResult("1", "actual", "expected", executor.ExecutionResult{
		Success:    true,
		Verdict:    contracts.VerdictWrongAnswer,
		ReturnCode: 0,
		Stdout:     "answer mismatch\n",
	})
	problem := fakeProblem(
		[]string{"correct_a.py"},
		&loader.CodeFile{Filename: "validator.cpp", Language: contracts.LanguageCpp23},
		[]loader.TestcaseFile{{
			Filename: "testcase_1.in.txt",
			Content:  "1\n",
		}},
		true,
	)
	problem.AnswerFiles = []loader.AnswerFile{{Filename: "testcase_1.out.txt", Content: "expected\n", TargetProviderFilename: "testcase_1.in.txt"}}

	// When: verification runs with the checker.
	report := fakeVerifier(fake).verifyProblem(context.Background(), problem)

	// Then: the verifier checks against the answer text and reports the checker rejection.
	if !report.HasErrorFinding {
		t.Fatalf("HasErrorFinding = false, want true")
	}
	if !hasFinding(report, SeverityError, StageCorrectConsistency, "correct_a.py") {
		t.Fatalf("expected checker mismatch finding, got %+v", report.Findings)
	}
	want := []string{
		"checker input=1 participant=expected jury=expected",
		"checker input=1 participant=actual jury=expected",
	}
	if !reflect.DeepEqual(fake.checkerCalls, want) {
		t.Fatalf("checker calls:\n%s\nwant:\n%s", strings.Join(fake.checkerCalls, "\n"), strings.Join(want, "\n"))
	}
}

func TestSinglegenAnswerFileMismatchFails(t *testing.T) {
	// Given: a singlegen answer file whose expected text differs from the correct output.
	fake := newFakeExecutor()
	fake.setSuccessfulRunResult("singlegen_1.py", "", nil, "1\n")
	fake.setSuccessfulRunResult("correct_a.py", "1", nil, "actual\n")
	problem := fakeProblem(
		[]string{"correct_a.py"},
		&loader.CodeFile{Filename: "validator.cpp", Language: contracts.LanguageCpp23},
		nil,
		false,
	)
	problem.Singlegens = []loader.CodeFile{{Filename: "singlegen_1.py", Language: contracts.LanguagePython3, Content: "singlegen_1.py"}}
	problem.AnswerFiles = []loader.AnswerFile{{Filename: "singlegen_1.py.out", Content: "expected\n", TargetProviderFilename: "singlegen_1.py"}}

	// When: verification runs the singlegen input.
	report := fakeVerifier(fake).verifyProblem(context.Background(), problem)

	// Then: the singlegen answer mismatch is reported as a correct-consistency error.
	if !report.HasErrorFinding {
		t.Fatalf("HasErrorFinding = false, want true")
	}
	if !hasFinding(report, SeverityError, StageCorrectConsistency, "correct_a.py") {
		t.Fatalf("expected singlegen answer mismatch finding, got %+v", report.Findings)
	}
}

func TestDuplicateAnswerFilesForProviderFailsStatically(t *testing.T) {
	// Given: two answer files mapped to the same testcase provider.
	problem := fakeProblem(
		[]string{"correct_a.py"},
		&loader.CodeFile{Filename: "validator.cpp", Language: contracts.LanguageCpp23},
		[]loader.TestcaseFile{{Filename: "testcase_1.in.txt", Content: "1\n"}},
		false,
	)
	problem.AnswerFiles = []loader.AnswerFile{
		{Filename: "first.out.txt", Content: "1\n", TargetProviderFilename: "testcase_1.in.txt"},
		{Filename: "second.out.txt", Content: "1\n", TargetProviderFilename: "testcase_1.in.txt"},
	}

	// When: verification performs static checks.
	report := fakeVerifier(newFakeExecutor()).verifyProblem(context.Background(), problem)

	// Then: the duplicate provider mapping is reported before runtime judging matters.
	if !hasFinding(report, SeverityError, StageStatic, "second.out.txt") {
		t.Fatalf("expected duplicate answer static finding, got %+v", report.Findings)
	}
}

func TestLargeFixedTestcaseFileFailsStatically(t *testing.T) {
	// Given: a committed fixed testcase file larger than 1 MiB.
	fake := newFakeExecutor()
	problem := fakeProblem(
		[]string{"correct_a.py"},
		&loader.CodeFile{Filename: "validator.cpp", Language: contracts.LanguageCpp23},
		[]loader.TestcaseFile{{Filename: "testcase_large.txt", Content: strings.Repeat("1", 1*1024*1024+1)}},
		false,
	)

	// When: verification performs static checks.
	report := fakeVerifier(fake).verifyProblem(context.Background(), problem)

	// Then: the contributor sees the fixed-file limit and oversized fixed input is not executed.
	finding, ok := findFinding(report, SeverityError, StageStatic, "testcase_large.txt")
	if !ok {
		t.Fatalf("expected fixed testcase size finding, got %+v", report.Findings)
	}
	for _, want := range []string{"1048576 bytes", "generator_*", "singlegen_*"} {
		if !strings.Contains(finding.Message, want) {
			t.Fatalf("finding message = %q, want to contain %q", finding.Message, want)
		}
	}
	if len(fake.calls) != 0 {
		t.Fatalf("oversized fixed testcase should not run validator or correct, got calls: %v", fake.calls)
	}
}

func TestStressPayloadEstimateFailsWhenDefaultDispatchWouldExceedLimit(t *testing.T) {
	// Given: default-selected provider material that fits the fixed testcase cap
	// but would make the API-to-stresser event too large.
	problem := fakeProblem(
		[]string{"correct_a.py"},
		&loader.CodeFile{Filename: "validator.cpp", Language: contracts.LanguageCpp23},
		[]loader.TestcaseFile{{Filename: "testcase_large.in", Content: strings.Repeat("1", 1*1024*1024)}},
		false,
	)
	problem.Generators = []loader.CodeFile{{
		Filename: "generator_large.py",
		Content:  strings.Repeat("g", 2*1024*1024),
		Language: contracts.LanguagePython3,
	}}
	problem.Singlegens = []loader.CodeFile{{
		Filename: "singlegen_large.py",
		Content:  strings.Repeat("s", 3*1024*1024),
		Language: contracts.LanguagePython3,
	}}

	// When: full verification performs static checks.
	report := fakeVerifier(newFakeExecutor()).verifyProblem(context.Background(), problem)

	// Then: verification reports that the default stress dispatch would be too large.
	finding, ok := findFinding(report, SeverityError, StageStatic, "")
	if !ok {
		t.Fatalf("expected stress payload size finding, got %+v", report.Findings)
	}
	for _, want := range []string{
		"stress event payload estimate exceeds",
		"5242880 bytes",
		"524288 bytes reserved for submitted code",
	} {
		if !strings.Contains(finding.Message, want) {
			t.Fatalf("finding message = %q, want to contain %q", finding.Message, want)
		}
	}
}

func TestFixedTestcaseUnderRaisedLimitDoesNotFailSizeCheck(t *testing.T) {
	// Given: a fixed testcase larger than the old 8 KiB cap but under 1 MiB.
	problem := fakeProblem(
		[]string{"correct_a.py"},
		&loader.CodeFile{Filename: "validator.cpp", Language: contracts.LanguageCpp23},
		[]loader.TestcaseFile{{Filename: "testcase_data_5.in", Content: strings.Repeat("1", 755125)}},
		false,
	)

	// When: verification performs static checks.
	report := fakeVerifier(newFakeExecutor()).verifyProblem(context.Background(), problem)

	// Then: the fixed testcase size rule does not reject the official-data-sized input.
	if finding, ok := findFinding(report, SeverityError, StageStatic, "testcase_data_5.in"); ok {
		t.Fatalf("unexpected fixed testcase size finding: %+v", finding)
	}
}

func TestAnswerFileSizeLimit(t *testing.T) {
	problem := fakeProblem(
		nil,
		&loader.CodeFile{Filename: "validator.cpp", Language: contracts.LanguageCpp23},
		[]loader.TestcaseFile{
			{Filename: "testcase_ok.in", Content: "1\n"},
			{Filename: "testcase_big.in", Content: "2\n"},
		},
		false,
	)
	problem.AnswerFiles = []loader.AnswerFile{
		{Filename: "testcase_ok.out", Content: strings.Repeat("1", 1*1024*1024), TargetProviderFilename: "testcase_ok.in"},
		{Filename: "testcase_big.out", Content: strings.Repeat("1", 1*1024*1024+1), TargetProviderFilename: "testcase_big.in"},
	}

	report := fakeVerifier(newFakeExecutor()).verifyProblem(context.Background(), problem)

	if finding, ok := findFinding(report, SeverityError, StageStatic, "testcase_ok.out"); ok {
		t.Fatalf("unexpected answer file size finding for 1 MiB answer: %+v", finding)
	}
	finding, ok := findFinding(report, SeverityError, StageStatic, "testcase_big.out")
	if !ok {
		t.Fatalf("expected answer file size finding, got %+v", report.Findings)
	}
	if !strings.Contains(finding.Message, "1048576 bytes") {
		t.Fatalf("finding message = %q, want to contain %q", finding.Message, "1048576 bytes")
	}
}

func TestGeneratorAndSinglegenStdoutLimits(t *testing.T) {
	if MaxSinglegenTestcaseBytes > executor.MaxRunStdoutBytes {
		t.Fatalf("MaxSinglegenTestcaseBytes = %d exceeds executor.MaxRunStdoutBytes = %d", MaxSinglegenTestcaseBytes, executor.MaxRunStdoutBytes)
	}

	fake := newFakeExecutor()
	problem := fakeProblem(
		nil,
		&loader.CodeFile{Filename: "validator.cpp", Language: contracts.LanguageCpp23},
		nil,
		false,
	)
	problem.Generators = []loader.CodeFile{{Filename: "generator_a.py", Language: contracts.LanguagePython3, Content: "generator_a.py"}}
	problem.Singlegens = []loader.CodeFile{{Filename: "singlegen_a.py", Language: contracts.LanguagePython3, Content: "singlegen_a.py"}}

	_ = fakeVerifier(fake).verifyProblem(context.Background(), problem)

	if got := fake.runLimits["generator_a.py"]; len(got) != GeneratorRuns+1 {
		t.Fatalf("generator run count = %d, want %d", len(got), GeneratorRuns+1)
	} else {
		for i, limits := range got {
			if limits.StdoutBytes != 16*1024*1024 {
				t.Fatalf("generator run %d StdoutBytes = %d, want %d", i, limits.StdoutBytes, 16*1024*1024)
			}
		}
	}
	if got := fake.runLimits["singlegen_a.py"]; len(got) != 2 {
		t.Fatalf("singlegen run count = %d, want 2 (initial + determinism repeat)", len(got))
	} else {
		for i, limits := range got {
			if limits.StdoutBytes != 80*1024*1024 {
				t.Fatalf("singlegen run %d StdoutBytes = %d, want %d", i, limits.StdoutBytes, 80*1024*1024)
			}
		}
	}
}

func fakeProblem(corrects []string, validator *loader.CodeFile, testcases []loader.TestcaseFile, withChecker bool) loader.Problem {
	problem := loader.Problem{
		ProblemType:   "boj",
		ExternalID:    "1",
		Title:         "Fake",
		TimeLimitMS:   2000,
		MemoryLimitMB: 256,
		Testcases:     testcases,
	}
	if validator != nil {
		validatorCopy := *validator
		if validatorCopy.Content == "" {
			validatorCopy.Content = validatorCopy.Filename
		}
		problem.Validator = &validatorCopy
	}
	for _, filename := range corrects {
		problem.CorrectCodes = append(problem.CorrectCodes, loader.CodeFile{
			Filename: filename,
			Content:  filename,
			Language: contracts.LanguagePython3,
		})
	}
	if withChecker {
		problem.Checker = &loader.CodeFile{Filename: "checker.cpp", Content: "checker.cpp", Language: contracts.LanguageCpp23}
	}
	return problem
}

func fakeVerifier(fake *fakeExecutor) verifier {
	return verifier{
		compile:    fake.Compile,
		run:        fake.Run,
		runChecker: fake.RunChecker,
		sleep:      func(time.Duration) {},
	}
}

type fakeExecutor struct {
	runResultsByInput     map[runCall]executor.ExecutionResult
	runResultSequences    map[runCall][]executor.ExecutionResult
	checkerResultsByInput map[checkerCall]executor.ExecutionResult
	compileResultsByCode  map[string]executor.CompileResult
	compileCalls          []string
	compileSanitized      map[string]bool
	calls                 []string
	checkerCalls          []string
	rawCheckerCalls       []checkerCall
	rawRunInputs          map[string][]string
	runLimits             map[string][]executor.Limits
}

func newFakeExecutor() *fakeExecutor {
	return &fakeExecutor{
		runResultsByInput:     map[runCall]executor.ExecutionResult{},
		runResultSequences:    map[runCall][]executor.ExecutionResult{},
		checkerResultsByInput: map[checkerCall]executor.ExecutionResult{},
		compileResultsByCode:  map[string]executor.CompileResult{},
		compileSanitized:      map[string]bool{},
		rawRunInputs:          map[string][]string{},
		runLimits:             map[string][]executor.Limits{},
	}
}

func (f *fakeExecutor) Compile(_ context.Context, source executor.Source) executor.CompileResult {
	f.compileCalls = append(f.compileCalls, source.Code)
	f.compileSanitized[source.Code] = source.Sanitize
	if result, ok := f.compileResultsByCode[source.Code]; ok {
		return result
	}
	sanitized := false
	switch source.Language {
	case contracts.LanguageCpp23, contracts.LanguageCpp20, contracts.LanguageCpp17, contracts.LanguageCpp14,
		contracts.LanguageC11, contracts.LanguageC99:
		sanitized = source.Sanitize
	}
	program := &executor.CompiledProgram{
		Dir:       source.Code,
		Language:  source.Language,
		Sanitized: sanitized,
	}
	return executor.CompileResult{Success: true, Program: program}
}

func (f *fakeExecutor) setCompileResult(code string, result executor.CompileResult) {
	f.compileResultsByCode[code] = result
}

func (f *fakeExecutor) Run(_ context.Context, program executor.CompiledProgram, input string, args []string, limits executor.Limits) executor.ExecutionResult {
	f.rawRunInputs[program.Dir] = append(f.rawRunInputs[program.Dir], input)
	f.runLimits[program.Dir] = append(f.runLimits[program.Dir], limits)
	key := newRunCall(program.Dir, input, args)
	call := fmt.Sprintf("run %s input=%s", key.program, key.input)
	if len(args) > 0 {
		call += " args=" + strings.Join(args, ",")
	}
	f.calls = append(f.calls, call)
	if sequence := f.runResultSequences[key]; len(sequence) > 0 {
		result := sequence[0]
		f.runResultSequences[key] = sequence[1:]
		return result
	}

	if result, ok := f.runResultsByInput[key]; ok {
		return result
	}
	return executor.ExecutionResult{
		Success:    true,
		Verdict:    contracts.VerdictAccepted,
		ReturnCode: 0,
		Stdout:     program.Dir + "\n",
	}
}

type runCall struct {
	program string
	input   string
	argsKey string
}

func (f *fakeExecutor) setRunResult(program, input string, args []string, result executor.ExecutionResult) {
	f.runResultsByInput[newRunCall(program, input, args)] = result
}

func (f *fakeExecutor) setSuccessfulRunResult(program, input string, args []string, stdout string) {
	f.setRunResult(program, input, args, executor.ExecutionResult{
		Success:    true,
		Verdict:    contracts.VerdictAccepted,
		ReturnCode: 0,
		Stdout:     stdout,
	})
}

func (f *fakeExecutor) setRunResults(program, input string, args []string, results ...executor.ExecutionResult) {
	f.runResultSequences[newRunCall(program, input, args)] = results
}

func newRunCall(program, input string, args []string) runCall {
	return runCall{
		program: program,
		input:   cleanCallInput(input),
		argsKey: strings.Join(args, "\x00"),
	}
}

type checkerCall struct {
	input       string
	participant string
	jury        string
}

func (f *fakeExecutor) setCheckerResult(input, participant, jury string, result executor.ExecutionResult) {
	f.checkerResultsByInput[checkerCall{
		input:       cleanCallInput(input),
		participant: cleanCallInput(participant),
		jury:        cleanCallInput(jury),
	}] = result
}

func (f *fakeExecutor) RunChecker(_ context.Context, _ executor.CompiledProgram, input, participant, jury string, _ executor.Limits) executor.ExecutionResult {
	key := checkerCall{
		input:       cleanCallInput(input),
		participant: cleanCallInput(participant),
		jury:        cleanCallInput(jury),
	}
	call := fmt.Sprintf(
		"checker input=%s participant=%s jury=%s",
		key.input,
		key.participant,
		key.jury,
	)
	f.calls = append(f.calls, call)
	f.checkerCalls = append(f.checkerCalls, call)
	f.rawCheckerCalls = append(f.rawCheckerCalls, checkerCall{
		input:       input,
		participant: participant,
		jury:        jury,
	})

	if result, ok := f.checkerResultsByInput[key]; ok {
		return result
	}
	return executor.ExecutionResult{Success: true, Verdict: contracts.VerdictAccepted, ReturnCode: 0}
}

func cleanCallInput(value string) string {
	return strings.TrimSpace(value)
}

func hasFinding(report VerifyReport, severity Severity, stage Stage, filename string) bool {
	_, ok := findFinding(report, severity, stage, filename)
	return ok
}

func countCalls(calls []string, prefix string) int {
	count := 0
	for _, call := range calls {
		if strings.HasPrefix(call, prefix) {
			count++
		}
	}
	return count
}

func findFinding(report VerifyReport, severity Severity, stage Stage, filename string) (Finding, bool) {
	for _, finding := range report.Findings {
		if finding.Severity == severity && finding.Stage == stage && finding.Filename == filename {
			return finding, true
		}
	}
	return Finding{}, false
}

func findFindingWithInput(report VerifyReport, severity Severity, stage Stage, filename, inputFilename string) (Finding, bool) {
	for _, finding := range report.Findings {
		if finding.Severity == severity && finding.Stage == stage && finding.Filename == filename && finding.InputFilename == inputFilename {
			return finding, true
		}
	}
	return Finding{}, false
}

func TestVerifySanitizeExemptsRejectedAndReportsCheckerErrors(t *testing.T) {
	problem := fakeProblem(
		[]string{"correct.cpp"},
		&loader.CodeFile{Filename: "validator.cpp", Content: "validator.cpp", Language: contracts.LanguageCpp23},
		[]loader.TestcaseFile{{Filename: "testcase_1.in", Content: "1\n"}},
		true,
	)
	problem.CorrectCodes[0].Language = contracts.LanguageCpp23
	problem.RejectedCodes = []loader.CodeFile{
		{Filename: "rejected_bad.cpp", Content: "rejected_bad.cpp", Language: contracts.LanguageCpp23},
	}

	t.Run("sanitizes non-rejected files only and records effective timeout", func(t *testing.T) {
		multiProblem := problem
		multiProblem.TimeLimitMS = 1000
		multiProblem.CorrectCodes = []loader.CodeFile{
			{Filename: "correct.cpp", Content: "correct.cpp", Language: contracts.LanguageCpp23},
			{Filename: "correct.py", Content: "correct.py", Language: contracts.LanguagePython3},
		}
		fake := newFakeExecutor()
		fake.setSuccessfulRunResult("correct.cpp", "1\n", nil, "ok\n")
		fake.setSuccessfulRunResult("correct.py", "1\n", nil, "ok\n")
		fake.setSuccessfulRunResult("rejected_bad.cpp", "1\n", nil, "wrong\n")
		fake.setCheckerResult("1\n", "wrong", "ok", executor.ExecutionResult{
			Success: true, Verdict: contracts.VerdictWrongAnswer, ReturnCode: 1,
		})

		report := fakeVerifier(fake).verifyProblemWithOptions(context.Background(), multiProblem, VerifyOptions{Sanitize: true})
		if report.HasErrorFinding {
			t.Fatalf("unexpected findings: %+v", report.Findings)
		}
		for _, sanitizedCode := range []string{"correct.cpp", "validator.cpp", "checker.cpp"} {
			if !fake.compileSanitized[sanitizedCode] {
				t.Fatalf("expected %s to compile with Sanitize=true", sanitizedCode)
			}
		}
		if fake.compileSanitized["rejected_bad.cpp"] {
			t.Fatalf("expected rejected_bad.cpp to compile with Sanitize=false")
		}
		timings := map[string]float64{}
		for _, timing := range report.ReferenceTimings {
			timings[timing.ReferenceFilename] = timing.TimeLimitSeconds
		}
		if timings["correct.cpp"] != 10 {
			t.Fatalf("correct.cpp TimeLimitSeconds = %v, want 10", timings["correct.cpp"])
		}
		if timings["correct.py"] != 5 {
			t.Fatalf("correct.py TimeLimitSeconds = %v, want 5 (nominal BOJ Python limit)", timings["correct.py"])
		}
	})

	t.Run("checker runtime error on rejected output reports checker finding without claiming acceptance", func(t *testing.T) {
		fake := newFakeExecutor()
		fake.setSuccessfulRunResult("correct.cpp", "1\n", nil, "ok\n")
		fake.setSuccessfulRunResult("rejected_bad.cpp", "1\n", nil, "bad\n")
		fake.setCheckerResult("1\n", "bad", "ok", executor.ExecutionResult{
			Success: false, Verdict: contracts.VerdictRuntimeError, ReturnCode: 77, Stderr: "AddressSanitizer: heap-buffer-overflow",
		})

		report := fakeVerifier(fake).verifyProblemWithOptions(context.Background(), problem, VerifyOptions{Sanitize: true})
		if !report.HasErrorFinding {
			t.Fatalf("expected checker error finding, got clean report")
		}
		if !hasFinding(report, SeverityError, StageChecker, "checker.cpp") {
			t.Fatalf("expected StageChecker error finding, got %+v", report.Findings)
		}
		if hasFinding(report, SeverityError, StageRejected, "rejected_bad.cpp") {
			t.Fatalf("must not claim rejected_bad.cpp was accepted when checker crashed, got %+v", report.Findings)
		}
	})
}
