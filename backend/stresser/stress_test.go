package main

import (
	"context"
	"fmt"
	"math/rand"
	"reflect"
	"runtime"
	"strconv"
	"strings"
	"testing"
	"time"

	"github.com/testcase-ac/testcase-ac/backend/contracts"
	"github.com/testcase-ac/testcase-ac/backend/internal/executor"
	"github.com/testcase-ac/testcase-ac/backend/internal/util"
)

func textProvider(id, content string) contracts.CaseProvider {
	return contracts.CaseProvider{
		Type:    contracts.CaseProviderText,
		ID:      id,
		Content: content,
	}
}

func generatorProvider(id string, code string) contracts.CaseProvider {
	return contracts.CaseProvider{
		Type:     contracts.CaseProviderGenerator,
		ID:       id,
		Code:     code,
		Language: contracts.LanguageCpp23,
	}
}

func singlegenProvider(id string, code string) contracts.CaseProvider {
	return contracts.CaseProvider{
		Type:     contracts.CaseProviderSinglegen,
		ID:       id,
		Code:     code,
		Language: contracts.LanguageCpp23,
	}
}

func TestOperationStressSmoke(t *testing.T) {
	result, err := fakeStresser(newFakeRuntime()).operationStress(contracts.StressEvent{
		Operation:          contracts.OperationStress,
		TargetCode:         "sum",
		TargetCodeLang:     contracts.LanguageCpp23,
		CorrectCode:        "sum",
		CorrectCodeLang:    contracts.LanguageCpp23,
		TargetTimeLimit:    2,
		TargetMemoryLimit:  256,
		CorrectTimeLimit:   2,
		CorrectMemoryLimit: 256,
		Iterations:         1,
		CaseProviders: []contracts.CaseProvider{
			singlegenProvider("sg-1", "case:1 2"),
		},
	}, nil)

	if err != nil {
		t.Fatalf("operationStress() error = %v", err)
	}
	if result.Error {
		t.Fatalf("operationStress() returned error result: %+v", result)
	}
	if result.TotalCases != 1 {
		t.Fatalf("TotalCases = %d, want 1", result.TotalCases)
	}
	if result.CorrectCasesCount != 1 {
		t.Fatalf("CorrectCasesCount = %d, want 1", result.CorrectCasesCount)
	}
	if result.WrongCasesCount != 0 {
		t.Fatalf("WrongCasesCount = %d, want 0", result.WrongCasesCount)
	}
	if result.ExecutionFailedCasesCount != 0 {
		t.Fatalf("ExecutionFailedCasesCount = %d, want 0", result.ExecutionFailedCasesCount)
	}
}

func TestOperationStressReportsProgress(t *testing.T) {
	var got []contracts.StressProgress
	result, err := fakeStresser(newFakeRuntime()).operationStress(contracts.StressEvent{
		Operation:          contracts.OperationStress,
		TargetCode:         "sum",
		TargetCodeLang:     contracts.LanguageCpp23,
		CorrectCode:        "sum",
		CorrectCodeLang:    contracts.LanguageCpp23,
		TargetTimeLimit:    2,
		TargetMemoryLimit:  256,
		CorrectTimeLimit:   2,
		CorrectMemoryLimit: 256,
		Iterations:         1,
		CaseProviders: []contracts.CaseProvider{
			singlegenProvider("sg-1", "case:1 2"),
		},
	}, func(progress contracts.StressProgress) {
		got = append(got, progress)
	})

	if err != nil || result.Error {
		t.Fatalf("operationStress() result = %+v, error = %v", result, err)
	}

	want := []contracts.StressProgress{
		{Stage: contracts.StressProgressStageCompiling, Source: contracts.StressProgressSourceTarget},
		{Stage: contracts.StressProgressStageCompiling, Source: contracts.StressProgressSourceCorrect},
		{Stage: contracts.StressProgressStageCompiling, Source: contracts.StressProgressSourceSinglegen, SourceID: "sg-1"},
		{Stage: contracts.StressProgressStageRunning, CompletedIterations: new(0)},
		{Stage: contracts.StressProgressStageRunning, CompletedIterations: new(1)},
		{Stage: contracts.StressProgressStageFinalizing},
	}
	if !reflect.DeepEqual(got, want) {
		t.Fatalf("progress = %#v, want %#v", got, want)
	}
}

func TestOperationStressReportsFinalizingAfterStressError(t *testing.T) {
	var got []contracts.StressProgress
	_, err := fakeStresser(newFakeRuntime()).operationStress(contracts.StressEvent{
		Operation:          contracts.OperationStress,
		TargetCode:         "sum",
		TargetCodeLang:     contracts.LanguageCpp23,
		CorrectCode:        "rte",
		CorrectCodeLang:    contracts.LanguageCpp23,
		TargetTimeLimit:    2,
		TargetMemoryLimit:  256,
		CorrectTimeLimit:   2,
		CorrectMemoryLimit: 256,
		Iterations:         1,
		CaseProviders: []contracts.CaseProvider{
			generatorProvider("gen", "case:1 1"),
		},
	}, func(progress contracts.StressProgress) {
		got = append(got, progress)
	})

	if err == nil {
		t.Fatal("operationStress() error = nil, want correct execution failure")
	}
	if len(got) == 0 || got[len(got)-1].Stage != contracts.StressProgressStageFinalizing {
		t.Fatalf("last progress = %#v, want finalizing", got)
	}
}

func TestOperationStressPreservesTextProviderBytes(t *testing.T) {
	fake := newFakeRuntime()
	result, err := fakeStresser(fake).operationStress(contracts.StressEvent{
		Operation:          contracts.OperationStress,
		TargetCode:         "sum",
		TargetCodeLang:     contracts.LanguageCpp23,
		CorrectCode:        "sum",
		CorrectCodeLang:    contracts.LanguageCpp23,
		TargetTimeLimit:    2,
		TargetMemoryLimit:  256,
		CorrectTimeLimit:   2,
		CorrectMemoryLimit: 256,
		Iterations:         1,
		CaseProviders:      []contracts.CaseProvider{textProvider("tc-raw", "1 2 \n")},
	}, nil)

	if err != nil || result.Error {
		t.Fatalf("operationStress() result = %+v, error = %v", result, err)
	}
	want := []string{"1 2 \n", "1 2 \n"}
	if got := fake.runInputs["sum"]; !reflect.DeepEqual(got, want) {
		t.Fatalf("sum inputs = %q, want %q", got, want)
	}
}

func TestOperationStressPreservesGeneratorStdoutBytes(t *testing.T) {
	fake := newFakeRuntime()
	result, err := fakeStresser(fake).operationStress(contracts.StressEvent{
		Operation:          contracts.OperationStress,
		TargetCode:         "sum",
		TargetCodeLang:     contracts.LanguageCpp23,
		CorrectCode:        "sum",
		CorrectCodeLang:    contracts.LanguageCpp23,
		TargetTimeLimit:    2,
		TargetMemoryLimit:  256,
		CorrectTimeLimit:   2,
		CorrectMemoryLimit: 256,
		Iterations:         1,
		CaseProviders:      []contracts.CaseProvider{generatorProvider("gen-raw", "case:1 2 ")},
	}, nil)

	if err != nil || result.Error {
		t.Fatalf("operationStress() result = %+v, error = %v", result, err)
	}
	want := []string{"1 2 \n", "1 2 \n"}
	if got := fake.runInputs["sum"]; !reflect.DeepEqual(got, want) {
		t.Fatalf("sum inputs = %q, want %q", got, want)
	}
}

func TestTopCaseCollectorUsesExactTestcaseBytes(t *testing.T) {
	collector := newTopCaseCollector[contracts.GeneratedBy](caseLimitInResponse)
	buildCalls := 0
	build := func(item stressIteration) contracts.GeneratedBy {
		buildCalls++
		return item.GeneratedBy
	}

	collector.add(stressIteration{
		Testcase:    "abc\n",
		GeneratedBy: contracts.GeneratedBy{Stage: contracts.CaseProviderText, ID: "plain"},
	}, build)
	collector.add(stressIteration{
		Testcase:    "abc \n",
		GeneratedBy: contracts.GeneratedBy{Stage: contracts.CaseProviderText, ID: "trailing-space"},
	}, build)
	collector.add(stressIteration{
		Testcase:    "abc\n",
		GeneratedBy: contracts.GeneratedBy{Stage: contracts.CaseProviderText, ID: "plain-dup"},
	}, build)

	got := collector.values()
	if collector.count != 3 {
		t.Fatalf("count = %d, want 3", collector.count)
	}
	if buildCalls != 2 {
		t.Fatalf("buildCalls = %d, want 2 (duplicate must not rebuild)", buildCalls)
	}
	want := []contracts.GeneratedBy{
		{Stage: contracts.CaseProviderText, ID: "plain"},
		{Stage: contracts.CaseProviderText, ID: "trailing-space"},
	}
	if !reflect.DeepEqual(got, want) {
		t.Fatalf("values() = %#v, want %#v", got, want)
	}
}

func TestTopCaseCollectorSelectionEvictionAndTieBreaking(t *testing.T) {
	t.Run("evicts worst by score and skips formatting rejected candidates", func(t *testing.T) {
		collector := newTopCaseCollector[string](caseLimitInResponse)
		var built []string
		build := func(item stressIteration) string {
			built = append(built, item.GeneratedBy.ID)
			return item.GeneratedBy.ID
		}

		items := []stressIteration{
			// score = 10 + 0 + 0 = 10
			{Testcase: "0123456789", GeneratedBy: contracts.GeneratedBy{ID: "score-10"}},
			// score = 2 + 5 + 2 = 9 (newlines in targetOutput + correctOutput count toward score)
			{
				Testcase:      "aa",
				GeneratedBy:   contracts.GeneratedBy{ID: "score-9-newlines"},
				CorrectOutput: "a\nb\n",
				TargetRun:     targetRun{TargetOutput: "1\n2\n3\n4\n5\n"},
			},
			// score = 6 + 0 + 0 = 6
			{Testcase: "abcdef", GeneratedBy: contracts.GeneratedBy{ID: "score-6"}},
			// score = 12 (worse than worst kept 10 -> rejected before build)
			{Testcase: "0123456789ab", GeneratedBy: contracts.GeneratedBy{ID: "score-12-rejected"}},
			// score = 4 (evicts score-10)
			{Testcase: "abcd", GeneratedBy: contracts.GeneratedBy{ID: "score-4"}},
			// score = 1 (evicts score-9-newlines with testcase "aa")
			{Testcase: "x", GeneratedBy: contracts.GeneratedBy{ID: "score-1"}},
			// duplicate of evicted "aa" with empty outputs (score = 2 < worst kept 6) must still be ignored
			{Testcase: "aa", GeneratedBy: contracts.GeneratedBy{ID: "score-9-newlines-dup"}},
		}
		for _, item := range items {
			collector.add(item, build)
		}

		if collector.count != len(items) {
			t.Fatalf("count = %d, want %d", collector.count, len(items))
		}
		wantValues := []string{"score-1", "score-4", "score-6"}
		if got := collector.values(); !reflect.DeepEqual(got, wantValues) {
			t.Fatalf("values() = %#v, want %#v", got, wantValues)
		}
		wantBuilt := []string{"score-10", "score-9-newlines", "score-6", "score-4", "score-1"}
		if !reflect.DeepEqual(built, wantBuilt) {
			t.Fatalf("built = %#v, want %#v", built, wantBuilt)
		}
	})

	t.Run("breaks score ties by first-line ints then insertion order", func(t *testing.T) {
		collector := newTopCaseCollector[string](caseLimitInResponse)
		builtCount := 0
		build := func(item stressIteration) string {
			builtCount++
			return item.GeneratedBy.ID
		}

		// All testcases have length 5 and 0 output newlines (score = 5).
		items := []stressIteration{
			{Testcase: "10 0\n", GeneratedBy: contracts.GeneratedBy{ID: "first-10-0"}},
			{Testcase: "2 9a\n", GeneratedBy: contracts.GeneratedBy{ID: "first-2"}},
			{Testcase: "2 1b\n", GeneratedBy: contracts.GeneratedBy{ID: "second-2"}},
			{Testcase: "2 1c\n", GeneratedBy: contracts.GeneratedBy{ID: "third-2"}},
			{Testcase: "2 1d\n", GeneratedBy: contracts.GeneratedBy{ID: "fourth-2-dropped"}},
			{Testcase: "1 99\n", GeneratedBy: contracts.GeneratedBy{ID: "first-1-99"}},
		}
		for _, item := range items {
			collector.add(item, build)
		}

		if collector.count != len(items) {
			t.Fatalf("count = %d, want %d", collector.count, len(items))
		}
		// Order by first-line ints: [1, 99] < [2] (first-2, order 2) < [2] (second-2, order 3).
		want := []string{"first-1-99", "first-2", "second-2"}
		if got := collector.values(); !reflect.DeepEqual(got, want) {
			t.Fatalf("values() = %#v, want %#v", got, want)
		}
		// fourth-2-dropped tied worst kept ([2]) with higher order, so build must not run for it.
		if builtCount != 5 {
			t.Fatalf("builtCount = %d, want 5", builtCount)
		}
	})
}

func TestCompileAndGetProgramReportsTotalRuntimeLimitTimeout(t *testing.T) {
	t.Run("before compile", func(t *testing.T) {
		ctx, cancel := context.WithCancel(context.Background())
		cancel()

		_, err := fakeStresser(newFakeRuntime()).compileAndGetProgram(
			ctx,
			"sum",
			contracts.LanguageCpp23,
			executor.Limits{TimeSeconds: 2, MemoryMB: 256},
			contracts.ErrorTypeTargetCompilationFailed,
		)
		assertCompilationTimedOut(t, err)
	})

	t.Run("during compile", func(t *testing.T) {
		ctx, cancel := context.WithCancel(context.Background())
		stresser := fakeStresser(newFakeRuntime())
		stresser.compile = func(_ context.Context, _ executor.Source) executor.CompileResult {
			cancel()
			return executor.CompileResult{Success: false, Stderr: "killed"}
		}

		_, err := stresser.compileAndGetProgram(
			ctx,
			"sum",
			contracts.LanguageCpp23,
			executor.Limits{TimeSeconds: 2, MemoryMB: 256},
			contracts.ErrorTypeTargetCompilationFailed,
		)
		assertCompilationTimedOut(t, err)
	})
}

func assertCompilationTimedOut(t *testing.T, err error) {
	t.Helper()
	if err == nil {
		t.Fatalf("compileAndGetProgram() error = nil, want timeout")
	}
	responseErr, ok := err.(*ResponseError)
	if !ok {
		t.Fatalf("compileAndGetProgram() error = %T, want *ResponseError", err)
	}
	if responseErr.errorType != contracts.ErrorTypeCompilationTimedOut {
		t.Fatalf("errorType = %q, want %q", responseErr.errorType, contracts.ErrorTypeCompilationTimedOut)
	}
	message, _ := responseErr.details["message"].(string)
	if message != "Compilation did not finish before the total runtime limit." {
		t.Fatalf("message = %q, want shorter total runtime limit explanation", message)
	}
}

func TestOperationStressStopsAtTotalRuntimeLimit(t *testing.T) {
	fake := newFakeRuntime()
	fake.runDelay = 250 * time.Millisecond
	start := time.Now()

	result, err := fakeStresser(fake).operationStress(contracts.StressEvent{
		Operation:                contracts.OperationStress,
		TargetCode:               "sum",
		TargetCodeLang:           contracts.LanguageCpp23,
		CorrectCode:              "sum",
		CorrectCodeLang:          contracts.LanguageCpp23,
		TargetTimeLimit:          2,
		TargetMemoryLimit:        256,
		CorrectTimeLimit:         2,
		CorrectMemoryLimit:       256,
		Iterations:               100,
		TotalRuntimeLimitSeconds: 1,
		CaseProviders: []contracts.CaseProvider{
			generatorProvider("gen-slow", "case:1 2"),
		},
	}, nil)

	if err != nil {
		t.Fatalf("operationStress() error = %v", err)
	}
	if result.Error {
		t.Fatalf("operationStress() returned error result: %+v", result)
	}
	if result.TotalCases >= 100 {
		t.Fatalf("TotalCases = %d, want fewer than requested iterations after total runtime limit", result.TotalCases)
	}
	if elapsed := time.Since(start); elapsed > 3*time.Second {
		t.Fatalf("operationStress() elapsed = %s, want total runtime context to interrupt the loop", elapsed)
	}
}

func TestOperationStressFindsCounterexample(t *testing.T) {
	result, err := fakeStresser(newFakeRuntime()).operationStress(contracts.StressEvent{
		Operation:          contracts.OperationStress,
		TargetCode:         "buggy-three",
		TargetCodeLang:     contracts.LanguageCpp23,
		CorrectCode:        "sum",
		CorrectCodeLang:    contracts.LanguageCpp23,
		TargetTimeLimit:    2,
		TargetMemoryLimit:  256,
		CorrectTimeLimit:   2,
		CorrectMemoryLimit: 256,
		Iterations:         4,
		CaseProviders: []contracts.CaseProvider{
			textProvider("tc-1", "1 2"),
			textProvider("tc-2", "1 1"),
			textProvider("tc-3", "3 7"),
			textProvider("tc-4", "10 9"),
		},
	}, nil)

	if err != nil {
		t.Fatalf("operationStress() error = %v", err)
	}
	if result.Error {
		t.Fatalf("operationStress() returned error result: %+v", result)
	}
	if result.TotalCases != 4 {
		t.Fatalf("TotalCases = %d, want 4", result.TotalCases)
	}
	if result.WrongCasesCount == 0 {
		t.Fatalf("WrongCasesCount = 0, want > 0")
	}
	if len(result.WrongCases) == 0 {
		t.Fatalf("WrongCases was empty")
	}
}

func TestOperationStressSurfaceRuntimeErrorVerdict(t *testing.T) {
	result, err := fakeStresser(newFakeRuntime()).operationStress(contracts.StressEvent{
		Operation:          contracts.OperationStress,
		TargetCode:         "rte",
		TargetCodeLang:     contracts.LanguageCpp23,
		CorrectCode:        "sum",
		CorrectCodeLang:    contracts.LanguageCpp23,
		TargetTimeLimit:    2,
		TargetMemoryLimit:  256,
		CorrectTimeLimit:   2,
		CorrectMemoryLimit: 256,
		Iterations:         3,
		CaseProviders: []contracts.CaseProvider{
			generatorProvider("gen-rte", "case:1 2"),
		},
	}, nil)

	if err != nil {
		t.Fatalf("operationStress() error = %v", err)
	}
	if result.Error {
		t.Fatalf("operationStress() returned error result: %+v", result)
	}
	if result.TotalCases != 3 {
		t.Fatalf("TotalCases = %d, want 3", result.TotalCases)
	}
	if result.WrongCasesCount != 0 {
		t.Fatalf("WrongCasesCount = %d, want 0", result.WrongCasesCount)
	}
	if result.ExecutionFailedCasesCount != 3 {
		t.Fatalf("ExecutionFailedCasesCount = %d, want 3", result.ExecutionFailedCasesCount)
	}
	if len(result.ExecutionFailedCases) == 0 {
		t.Fatalf("ExecutionFailedCases was empty")
	}
	for _, failedCase := range result.ExecutionFailedCases {
		if failedCase.Reason != contracts.VerdictRuntimeError {
			t.Fatalf("execution failed reason = %q, want RTE", failedCase.Reason)
		}
		if failedCase.Stderr == nil || failedCase.Stderr.Text == "" {
			t.Fatalf("expected stderr for runtime error failure: %+v", failedCase)
		}
	}
}

func TestOperationStressCheckerMismatch(t *testing.T) {
	fake := newFakeRuntime()
	result, err := fakeStresser(fake).operationStress(contracts.StressEvent{
		Operation:          contracts.OperationStress,
		TargetCode:         "wrong-output",
		TargetCodeLang:     contracts.LanguageCpp23,
		CorrectCode:        "sum",
		CorrectCodeLang:    contracts.LanguageCpp23,
		CheckerCode:        "checker",
		TargetTimeLimit:    2,
		TargetMemoryLimit:  256,
		CorrectTimeLimit:   2,
		CorrectMemoryLimit: 256,
		Iterations:         3,
		CaseProviders: []contracts.CaseProvider{
			generatorProvider("gen-checker", "case:3 7"),
		},
	}, nil)

	if err != nil {
		t.Fatalf("operationStress() error = %v", err)
	}
	if result.Error {
		t.Fatalf("operationStress() returned error result: %+v", result)
	}
	if result.TotalCases != 3 {
		t.Fatalf("TotalCases = %d, want 3", result.TotalCases)
	}
	if result.WrongCasesCount != 3 {
		t.Fatalf("WrongCasesCount = %d, want 3", result.WrongCasesCount)
	}
	foundCheckerOutput := false
	for _, wrongCase := range result.WrongCases {
		if wrongCase.Stderr != nil {
			t.Fatalf("wrong case stderr = %+v, want empty submitted-code stderr", wrongCase.Stderr)
		}
		if wrongCase.CheckerOutput != nil && wrongCase.CheckerOutput.Text != "" {
			foundCheckerOutput = true
			break
		}
	}
	if !foundCheckerOutput {
		t.Fatalf("expected checker output in at least one counterexample: %+v", result.WrongCases)
	}
	if len(fake.checkerLimits) != 3 {
		t.Fatalf("len(checkerLimits) = %d, want 3", len(fake.checkerLimits))
	}
	for i, limits := range fake.checkerLimits {
		if limits != executor.HelperLimits() {
			t.Fatalf("checkerLimits[%d] = %+v, want %+v", i, limits, executor.HelperLimits())
		}
	}
}

func TestOperationStressDetectsNullCharacterDifference(t *testing.T) {
	result, err := fakeStresser(newFakeRuntime()).operationStress(contracts.StressEvent{
		Operation:          contracts.OperationStress,
		TargetCode:         "null-sum",
		TargetCodeLang:     contracts.LanguageCpp23,
		CorrectCode:        "sum",
		CorrectCodeLang:    contracts.LanguageCpp23,
		TargetTimeLimit:    2,
		TargetMemoryLimit:  256,
		CorrectTimeLimit:   2,
		CorrectMemoryLimit: 256,
		Iterations:         3,
		CaseProviders: []contracts.CaseProvider{
			generatorProvider("gen-null", "case:3 7"),
		},
	}, nil)

	if err != nil {
		t.Fatalf("operationStress() error = %v", err)
	}
	if result.Error {
		t.Fatalf("operationStress() returned error result: %+v", result)
	}
	if result.TotalCases != 3 {
		t.Fatalf("TotalCases = %d, want 3", result.TotalCases)
	}
	if result.WrongCasesCount != 3 {
		t.Fatalf("WrongCasesCount = %d, want 3", result.WrongCasesCount)
	}
	for _, wrongCase := range result.WrongCases {
		if wrongCase.Verdict == nil || *wrongCase.Verdict != contracts.VerdictWrongAnswer {
			t.Fatalf("counterexample verdict = %v, want WA", wrongCase.Verdict)
		}
	}
}

func TestOperationStressUsesMultipleGenerators(t *testing.T) {
	result, err := fakeStresser(newFakeRuntime()).operationStress(contracts.StressEvent{
		Operation:          contracts.OperationStress,
		TargetCode:         "wrong-one",
		TargetCodeLang:     contracts.LanguageCpp23,
		CorrectCode:        "sum",
		CorrectCodeLang:    contracts.LanguageCpp23,
		TargetTimeLimit:    2,
		TargetMemoryLimit:  256,
		CorrectTimeLimit:   2,
		CorrectMemoryLimit: 256,
		Iterations:         40,
		CaseProviders: []contracts.CaseProvider{
			generatorProvider("gen-1", "case:1 1"),
			generatorProvider("gen-2", "case:2 2"),
		},
	}, nil)

	if err != nil {
		t.Fatalf("operationStress() error = %v", err)
	}
	if result.Error {
		t.Fatalf("operationStress() returned error result: %+v", result)
	}
	if result.TotalCases != 40 {
		t.Fatalf("TotalCases = %d, want 40", result.TotalCases)
	}
	if result.WrongCasesCount == 0 {
		t.Fatalf("WrongCasesCount = 0, want > 0")
	}
	if result.CorrectCasesCount == 0 {
		t.Fatalf("CorrectCasesCount = 0, want > 0")
	}
}

func TestOperationStressSkipsFailingGenerator(t *testing.T) {
	result, err := fakeStresser(newFakeRuntime()).operationStress(contracts.StressEvent{
		Operation:          contracts.OperationStress,
		TargetCode:         "sum",
		TargetCodeLang:     contracts.LanguageCpp23,
		CorrectCode:        "sum",
		CorrectCodeLang:    contracts.LanguageCpp23,
		TargetTimeLimit:    2,
		TargetMemoryLimit:  256,
		CorrectTimeLimit:   2,
		CorrectMemoryLimit: 256,
		Iterations:         50,
		CaseProviders: []contracts.CaseProvider{
			generatorProvider("gen-bad", "fail-generator"),
			generatorProvider("gen-good", "case:2 2"),
		},
	}, nil)

	if err != nil {
		t.Fatalf("operationStress() error = %v", err)
	}
	if result.Error {
		t.Fatalf("operationStress() returned error result: %+v", result)
	}
	if result.TotalCases >= 50 {
		t.Fatalf("TotalCases = %d, want < 50 to reflect skipped failing generator iterations", result.TotalCases)
	}
	if result.TotalCases < 40 {
		t.Fatalf("TotalCases = %d, want >= 40 so the healthy generator still dominates after failures", result.TotalCases)
	}
	if result.WrongCasesCount != 0 {
		t.Fatalf("WrongCasesCount = %d, want 0", result.WrongCasesCount)
	}
	if result.CorrectCasesCount != result.TotalCases {
		t.Fatalf("CorrectCasesCount = %d, want %d", result.CorrectCasesCount, result.TotalCases)
	}
}

func TestBuildStressResponseDedupsAndLimitsReturnedFailures(t *testing.T) {
	collected := newStressAccumulator(false)
	for _, item := range []stressIteration{
		{
			Testcase:      "9 9\n",
			GeneratedBy:   contracts.GeneratedBy{Stage: contracts.CaseProviderGenerator, ID: "g3"},
			CorrectOutput: "18\n",
			TargetRun: targetRun{
				Verdict:      contracts.VerdictWrongAnswer,
				TargetOutput: "0\n",
			},
		},
		{
			Testcase:      "1 1\n",
			GeneratedBy:   contracts.GeneratedBy{Stage: contracts.CaseProviderGenerator, ID: "g1"},
			CorrectOutput: "2\n",
			TargetRun: targetRun{
				Verdict:      contracts.VerdictWrongAnswer,
				TargetOutput: "0\n",
			},
		},
		{
			Testcase:      "1 1\n",
			GeneratedBy:   contracts.GeneratedBy{Stage: contracts.CaseProviderGenerator, ID: "g1-dup"},
			CorrectOutput: "2\n",
			TargetRun: targetRun{
				Verdict:      contracts.VerdictWrongAnswer,
				TargetOutput: "1\n",
			},
		},
		{
			Testcase:      "5 5\n",
			GeneratedBy:   contracts.GeneratedBy{Stage: contracts.CaseProviderGenerator, ID: "g6"},
			CorrectOutput: "10\n",
			TargetRun: targetRun{
				Verdict:      contracts.VerdictWrongAnswer,
				TargetOutput: "0\n",
			},
		},
		{
			Testcase:      "7 7\n",
			GeneratedBy:   contracts.GeneratedBy{Stage: contracts.CaseProviderGenerator, ID: "g7"},
			CorrectOutput: "14\n",
			TargetRun: targetRun{
				Verdict:      contracts.VerdictWrongAnswer,
				TargetOutput: "0\n",
			},
		},
		{
			Testcase:      "2 2\n",
			GeneratedBy:   contracts.GeneratedBy{Stage: contracts.CaseProviderGenerator, ID: "g2"},
			CorrectOutput: "4\n",
			TargetRun: targetRun{
				Verdict:      contracts.VerdictRuntimeError,
				TargetOutput: "",
				Stderr:       "boom",
			},
		},
		{
			Testcase:      "3 3\n",
			GeneratedBy:   contracts.GeneratedBy{Stage: contracts.CaseProviderGenerator, ID: "g4"},
			CorrectOutput: "6\n",
			TargetRun: targetRun{
				Verdict:      contracts.VerdictTimeLimit,
				TargetOutput: "",
			},
		},
		{
			Testcase:    "4 4\n",
			GeneratedBy: contracts.GeneratedBy{Stage: contracts.CaseProviderGenerator, ID: "g5"},
			TargetRun:   targetRun{Verdict: contracts.VerdictAccepted},
		},
	} {
		collected.add(item)
	}

	result := buildStressResponse(collected)
	if result.TotalCases != 8 {
		t.Fatalf("TotalCases = %d, want 8", result.TotalCases)
	}
	if result.WrongCasesCount != 5 {
		t.Fatalf("WrongCasesCount = %d, want 5", result.WrongCasesCount)
	}
	if result.ExecutionFailedCasesCount != 2 {
		t.Fatalf("ExecutionFailedCasesCount = %d, want 2", result.ExecutionFailedCasesCount)
	}
	if result.CorrectCasesCount != 1 {
		t.Fatalf("CorrectCasesCount = %d, want 1", result.CorrectCasesCount)
	}
	if len(result.WrongCases) != caseLimitInResponse {
		t.Fatalf("len(WrongCases) = %d, want %d", len(result.WrongCases), caseLimitInResponse)
	}
	if len(result.ExecutionFailedCases) != 2 {
		t.Fatalf("len(ExecutionFailedCases) = %d, want 2", len(result.ExecutionFailedCases))
	}

	wantWrongTestcases := []string{"1 1\n", "5 5\n", "7 7\n"}
	for i := range wantWrongTestcases {
		if got := result.WrongCases[i].Testcase.Text; got != wantWrongTestcases[i] {
			t.Fatalf("WrongCases[%d].Testcase.Text = %q, want %q", i, got, wantWrongTestcases[i])
		}
	}
	if got := result.WrongCases[0].GeneratedBy.ID; got != "g1" {
		t.Fatalf("WrongCases[0].GeneratedBy.ID = %q, want %q (first occurrence)", got, "g1")
	}

	wantFailedTestcases := []string{"2 2\n", "3 3\n"}
	for i := range wantFailedTestcases {
		if got := result.ExecutionFailedCases[i].Testcase.Text; got != wantFailedTestcases[i] {
			t.Fatalf("ExecutionFailedCases[%d].Testcase.Text = %q, want %q", i, got, wantFailedTestcases[i])
		}
	}
}

func TestBuildStressResponseCleansReturnedStdout(t *testing.T) {
	collected := newStressAccumulator(true)
	collected.add(stressIteration{
		Testcase:      "1 2 \n",
		GeneratedBy:   contracts.GeneratedBy{Stage: contracts.CaseProviderText, ID: "tc"},
		CorrectOutput: "3  \n\n",
		TargetRun: targetRun{
			Verdict:       contracts.VerdictWrongAnswer,
			TargetOutput:  "4\t \n\n",
			CheckerOutput: "expected 3  \n",
		},
	})
	collected.add(stressIteration{
		Testcase:      "2 2\n",
		GeneratedBy:   contracts.GeneratedBy{Stage: contracts.CaseProviderText, ID: "tc-fail"},
		CorrectOutput: "4  \n\n",
		TargetRun: targetRun{
			Verdict: contracts.VerdictRuntimeError,
			Stderr:  "boom  \n\n",
		},
	})

	result := buildStressResponse(collected)
	if got := result.WrongCases[0].Testcase.Text; got != "1 2 \n" {
		t.Fatalf("Testcase.Text = %q, want exact input case %q", got, "1 2 \n")
	}
	if got := result.WrongCases[0].TargetOutput.Text; got != "4" {
		t.Fatalf("TargetOutput.Text = %q, want %q", got, "4")
	}
	if got := result.WrongCases[0].CorrectOutput.Text; got != "3" {
		t.Fatalf("CorrectOutput.Text = %q, want %q", got, "3")
	}
	if result.WrongCases[0].CheckerOutput == nil {
		t.Fatalf("CheckerOutput = nil, want output")
	}
	if got := result.WrongCases[0].CheckerOutput.Text; got != "expected 3" {
		t.Fatalf("CheckerOutput.Text = %q, want %q", got, "expected 3")
	}
	if got := result.ExecutionFailedCases[0].CorrectOutput.Text; got != "4" {
		t.Fatalf("ExecutionFailed CorrectOutput.Text = %q, want %q", got, "4")
	}
	if got := result.ExecutionFailedCases[0].Stderr.Text; got != "boom  \n\n" {
		t.Fatalf("Stderr.Text = %q, want raw stderr", got)
	}
}

func TestBuildStressResponsePreservesWhitespaceOnlyMismatchWithoutChecker(t *testing.T) {
	tests := []struct {
		name        string
		target      string
		correct     string
		wantTarget  string
		wantCorrect string
	}{
		{
			name:        "cleaned outputs identical",
			target:      "  *\n ***\n*****\n",
			correct:     "  *  \n *** \n*****\n\n",
			wantTarget:  "  *\n ***\n*****",
			wantCorrect: "  *  \n *** \n*****",
		},
		{
			name:        "cleaned outputs CompareOutput-equivalent via space vs newline",
			target:      "1 \n2\n",
			correct:     "1 2\n",
			wantTarget:  "1 \n2",
			wantCorrect: "1 2",
		},
	}

	for _, tt := range tests {
		t.Run(tt.name, func(t *testing.T) {
			collected := newStressAccumulator(false)
			collected.add(stressIteration{
				Testcase:      "1\n",
				GeneratedBy:   contracts.GeneratedBy{Stage: contracts.CaseProviderText, ID: "sample_1.in"},
				CorrectOutput: tt.correct,
				TargetRun: targetRun{
					Verdict:      contracts.VerdictWrongAnswer,
					TargetOutput: tt.target,
				},
			})

			result := buildStressResponse(collected)
			if got := result.WrongCases[0].TargetOutput.Text; got != tt.wantTarget {
				t.Fatalf("TargetOutput.Text = %q, want %q", got, tt.wantTarget)
			}
			if got := result.WrongCases[0].CorrectOutput.Text; got != tt.wantCorrect {
				t.Fatalf("CorrectOutput.Text = %q, want %q", got, tt.wantCorrect)
			}
		})
	}
}

func TestRunStressLoopDoesNotRetainLargeOutputs(t *testing.T) {
	const (
		chunkBytes = 2 << 20 // 2 MiB per large string
		iterations = 15      // 5 AC + 5 WA + 5 RTE => 100 MiB total across iterations
	)

	makeBlob := func(prefix string, size int) string {
		buf := make([]byte, size)
		copy(buf, prefix)
		for i := len(prefix); i < len(buf); i++ {
			buf[i] = 'a'
		}
		return string(buf)
	}

	iter := 0
	s := stresser{
		compile: func(_ context.Context, source executor.Source) executor.CompileResult {
			return executor.CompileResult{
				Success: true,
				Program: &executor.CompiledProgram{Dir: source.Code, Language: source.Language},
			}
		},
		run: func(_ context.Context, program executor.CompiledProgram, input string, _ []string, _ executor.Limits) executor.ExecutionResult {
			switch program.Dir {
			case "gen":
				iter++
				return accepted(makeBlob(fmt.Sprintf("%d\n", iter), chunkBytes))
			case "correct":
				return accepted(makeBlob("ok\n", chunkBytes))
			case "target":
				switch iter % 3 {
				case 0:
					return accepted(makeBlob("ok\n", chunkBytes))
				case 1:
					return accepted(makeBlob("wa\n", chunkBytes))
				default:
					return executor.ExecutionResult{
						Success:    false,
						Verdict:    contracts.VerdictRuntimeError,
						ReturnCode: 1,
						Stdout:     makeBlob("partial\n", chunkBytes),
						Stderr:     makeBlob("rte\n", chunkBytes),
					}
				}
			default:
				return accepted("")
			}
		},
		newRandom: func() *rand.Rand {
			return rand.New(rand.NewSource(1))
		},
	}

	runtime.GC()
	runtime.GC()
	var before runtime.MemStats
	runtime.ReadMemStats(&before)

	var inLoopHeapAlloc uint64
	inLoopSampled := false
	result, err := s.operationStress(contracts.StressEvent{
		Operation:   contracts.OperationStress,
		TargetCode:  "target",
		CorrectCode: "correct",
		Iterations:  iterations,
		CaseProviders: []contracts.CaseProvider{
			generatorProvider("gen-large", "gen"),
		},
	}, func(progress contracts.StressProgress) {
		if progress.Stage == contracts.StressProgressStageRunning &&
			progress.CompletedIterations != nil &&
			*progress.CompletedIterations == iterations {
			// Sample while runStressLoop still holds the live accumulator.
			runtime.GC()
			runtime.GC()
			var mid runtime.MemStats
			runtime.ReadMemStats(&mid)
			inLoopHeapAlloc = mid.HeapAlloc
			inLoopSampled = true
		}
	})
	if err != nil {
		t.Fatalf("operationStress() error = %v", err)
	}

	runtime.GC()
	runtime.GC()
	var after runtime.MemStats
	runtime.ReadMemStats(&after)
	runtime.KeepAlive(result)

	if !inLoopSampled {
		t.Fatal("did not sample in-loop heap allocation at final iteration")
	}
	if result.TotalCases != iterations || result.CorrectCasesCount != 5 || result.WrongCasesCount != 5 || result.ExecutionFailedCasesCount != 5 {
		t.Fatalf("counts = total:%d ac:%d wa:%d failed:%d, want 15/5/5/5",
			result.TotalCases, result.CorrectCasesCount, result.WrongCasesCount, result.ExecutionFailedCasesCount)
	}
	if len(result.WrongCases) != caseLimitInResponse || len(result.ExecutionFailedCases) != caseLimitInResponse {
		t.Fatalf("samples = wa:%d failed:%d, want %d/%d", len(result.WrongCases), len(result.ExecutionFailedCases), caseLimitInResponse, caseLimitInResponse)
	}

	// Unbounded in-loop retention of all 15 iterations would keep ~100 MiB live at
	// the final progress callback; substring pinning in the 6 kept samples would keep ~36 MiB.
	const maxRetainedBytes = 10 << 20
	if inLoopHeapAlloc > before.HeapAlloc+maxRetainedBytes {
		t.Fatalf("in-loop retained heap grew by %d bytes (before=%d, inLoop=%d), want <= %d",
			inLoopHeapAlloc-before.HeapAlloc, before.HeapAlloc, inLoopHeapAlloc, maxRetainedBytes)
	}
	if after.HeapAlloc > before.HeapAlloc+maxRetainedBytes {
		t.Fatalf("post-return retained heap grew by %d bytes (before=%d, after=%d), want <= %d",
			after.HeapAlloc-before.HeapAlloc, before.HeapAlloc, after.HeapAlloc, maxRetainedBytes)
	}
}

type fakeRuntime struct {
	compileFailures map[string]executor.CompileResult
	runDelay        time.Duration
	runInputs       map[string][]string
	checkerLimits   []executor.Limits
}

func newFakeRuntime() *fakeRuntime {
	return &fakeRuntime{
		compileFailures: map[string]executor.CompileResult{},
		runInputs:       map[string][]string{},
	}
}

func fakeStresser(fake *fakeRuntime) stresser {
	return stresser{
		compile:    fake.compile,
		run:        fake.run,
		runChecker: fake.runChecker,
		newRandom: func() *rand.Rand {
			return rand.New(rand.NewSource(1))
		},
	}
}

func (f *fakeRuntime) compile(_ context.Context, source executor.Source) executor.CompileResult {
	if result, ok := f.compileFailures[source.Code]; ok {
		return result
	}
	program := &executor.CompiledProgram{
		Dir:      source.Code,
		Language: source.Language,
	}
	return executor.CompileResult{Success: true, Program: program}
}

func (f *fakeRuntime) run(ctx context.Context, program executor.CompiledProgram, input string, args []string, _ executor.Limits) executor.ExecutionResult {
	f.runInputs[program.Dir] = append(f.runInputs[program.Dir], input)
	if f.runDelay > 0 {
		select {
		case <-time.After(f.runDelay):
		case <-ctx.Done():
			return executor.ExecutionResult{Success: false, Verdict: contracts.VerdictTimeLimit, ReturnCode: -101}
		}
	}
	switch program.Dir {
	case "sum":
		return accepted(sumOutput(input))
	case "buggy-three":
		a, b := firstTwoInts(input)
		if a == 3 {
			return accepted(fmt.Sprintf("%d\n", a-b))
		}
		return accepted(fmt.Sprintf("%d\n", a+b))
	case "rte":
		return executor.ExecutionResult{Success: false, Verdict: contracts.VerdictRuntimeError, ReturnCode: 1, Stderr: "boom"}
	case "wrong-output":
		return accepted("0\n")
	case "null-sum":
		return accepted(strings.TrimSpace(sumOutput(input)) + "\x00")
	case "wrong-one":
		a, b := firstTwoInts(input)
		if a == 1 {
			return accepted(fmt.Sprintf("%d\n", a+b-1))
		}
		return accepted(fmt.Sprintf("%d\n", a+b))
	case "fail-generator":
		return executor.ExecutionResult{Success: false, Verdict: contracts.VerdictRuntimeError, ReturnCode: 1, Stderr: "generator failed"}
	}
	if content, ok := strings.CutPrefix(program.Dir, "case:"); ok {
		if len(args) > 0 && args[0] == "" {
			return executor.ExecutionResult{Success: false, Verdict: contracts.VerdictInternalError, ReturnCode: -100}
		}
		return accepted(content + "\n")
	}
	return accepted(program.Dir + "\n")
}

func (f *fakeRuntime) runChecker(_ context.Context, _ executor.CompiledProgram, input, participant, jury string, limits executor.Limits) executor.ExecutionResult {
	f.checkerLimits = append(f.checkerLimits, limits)
	if util.CompareOutput(participant, jury) {
		return executor.ExecutionResult{Success: true, Verdict: contracts.VerdictAccepted, ReturnCode: 0}
	}
	return executor.ExecutionResult{
		Success:    true,
		Verdict:    contracts.VerdictWrongAnswer,
		ReturnCode: 1,
		Stdout:     fmt.Sprintf("expected %s got %s on %s", strings.TrimSpace(jury), strings.TrimSpace(participant), strings.TrimSpace(input)),
	}
}

func accepted(stdout string) executor.ExecutionResult {
	return executor.ExecutionResult{Success: true, Verdict: contracts.VerdictAccepted, ReturnCode: 0, Stdout: stdout}
}

func sumOutput(input string) string {
	a, b := firstTwoInts(input)
	return fmt.Sprintf("%d\n", a+b)
}

func firstTwoInts(input string) (int, int) {
	fields := strings.Fields(input)
	if len(fields) < 2 {
		return 0, 0
	}
	a, _ := strconv.Atoi(fields[0])
	b, _ := strconv.Atoi(fields[1])
	return a, b
}
