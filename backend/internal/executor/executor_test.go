package executor

import (
	"context"
	"errors"
	"fmt"
	"os"
	"os/exec"
	"sort"
	"strings"
	"sync/atomic"
	"testing"
	"time"

	"github.com/testcase-ac/testcase-ac/backend/contracts"
	"github.com/testcase-ac/testcase-ac/backend/internal/util"
)

func TestMain(m *testing.M) {
	if missing := missingExecutorRuntimePrerequisites(); len(missing) > 0 {
		fmt.Fprintf(os.Stderr, "missing executor runtime prerequisites:\n")
		for _, item := range missing {
			fmt.Fprintf(os.Stderr, "  - %s\n", item)
		}
		fmt.Fprintf(os.Stderr, "run ./tests/dockertest/run_test.sh ./internal/executor for the Docker-backed executor test environment\n")
		os.Exit(1)
	}
	os.Exit(m.Run())
}

func missingExecutorRuntimePrerequisites() []string {
	requiredCommands := map[string]struct{}{}
	requiredPaths := map[string]struct{}{
		"/var/task/CsharpApp/obj/project.assets.json": {},
	}
	for _, smokeCase := range supportedLanguageSmokeCases() {
		for _, name := range smokeCase.RequiredExecutables {
			requiredCommands[name] = struct{}{}
		}
		for _, path := range smokeCase.RequiredPaths {
			requiredPaths[path] = struct{}{}
		}
	}

	missing := []string{}
	for name := range requiredCommands {
		if _, err := exec.LookPath(name); err != nil {
			missing = append(missing, fmt.Sprintf("command %q", name))
		}
	}
	for path := range requiredPaths {
		if _, err := os.Stat(path); err != nil {
			missing = append(missing, fmt.Sprintf("path %q", path))
		}
	}
	cmd := exec.Command("bash", "-lc", "ulimit -v 65536")
	if output, err := cmd.CombinedOutput(); err != nil {
		detail := strings.TrimSpace(string(output))
		if detail == "" {
			detail = err.Error()
		}
		missing = append(missing, fmt.Sprintf("Linux-style virtual memory limits for MLE tests (%s)", detail))
	}
	sort.Strings(missing)
	return missing
}

func requireCommands(t *testing.T, names ...string) {
	t.Helper()
	for _, name := range names {
		if _, err := exec.LookPath(name); err != nil {
			t.Fatalf("required command %q is not available; run ./tests/dockertest/run_test.sh ./internal/executor for the Docker-backed executor test environment", name)
		}
	}
}

func requirePaths(t *testing.T, paths ...string) {
	t.Helper()
	for _, path := range paths {
		if _, err := os.Stat(path); err != nil {
			t.Fatalf("required path %q is not available; run ./tests/dockertest/run_test.sh ./internal/executor for the Docker-backed executor test environment", path)
		}
	}
}

func requireVirtualMemoryLimitSupport(t *testing.T) {
	t.Helper()
	cmd := exec.Command("bash", "-lc", "ulimit -v 65536")
	output, err := cmd.CombinedOutput()
	if err != nil {
		t.Fatalf("this environment does not support Linux-style virtual memory limits for MLE tests: %s; run ./tests/dockertest/run_test.sh ./internal/executor for the Docker-backed executor test environment", strings.TrimSpace(string(output)))
	}
}

func compileCodeCached(code string, lang contracts.Language) CompileResult {
	return Compile(context.Background(), Source{Code: code, Language: lang})
}

func runCode(workDir, inputData string, lang contracts.Language, timeLimit float64, memoryLimit int, additionalArgs []string) ExecutionResult {
	limits := Limits{TimeSeconds: timeLimit, MemoryMB: memoryLimit}
	program := CompiledProgram{Dir: workDir, Language: lang}
	return Run(context.Background(), program, inputData, additionalArgs, limits)
}

func TestNormalizeLimitsUsesExecutorDefaults(t *testing.T) {
	got := normalizeLimits(Limits{})
	want := DefaultRunLimits()
	if got != want {
		t.Fatalf("normalizeLimits() = %+v, want %+v", got, want)
	}
}

func TestDefaultRunLimitsAllowLargestKnownReferenceOutput(t *testing.T) {
	const boj1616MaxOutputBytes = 78_888_890

	got := DefaultRunLimits().StdoutBytes
	if got < boj1616MaxOutputBytes {
		t.Fatalf("DefaultRunLimits().StdoutBytes = %d, want at least %d", got, boj1616MaxOutputBytes)
	}
}

func truncateText(value string, maxChars, maxLines int) string {
	lines := strings.Split(value, "\n")
	if len(lines) > maxLines {
		lines = lines[:maxLines]
		value = strings.Join(lines, "\n")
	}
	if len(value) > maxChars {
		return value[:maxChars]
	}
	return value
}

func TestSupportedLanguagesAreRegisteredForExecutionAndSmokeTests(t *testing.T) {
	smokeCasesByLanguage := map[contracts.Language]languageSmokeCase{}
	for _, smokeCase := range supportedLanguageSmokeCases() {
		if _, exists := smokeCasesByLanguage[smokeCase.Lang]; exists {
			t.Fatalf("duplicate smoke case for language %q", smokeCase.Lang)
		}
		smokeCasesByLanguage[smokeCase.Lang] = smokeCase
	}

	for language := range contracts.SupportedLanguages {
		if _, ok := languages[language]; !ok {
			t.Errorf("supported language %q is missing from executor language registry", language)
		}
		if _, ok := smokeCasesByLanguage[language]; !ok {
			t.Errorf("supported language %q is missing from supportedLanguageSmokeCases", language)
		}
	}
	for language := range languages {
		if !contracts.IsSupportedLanguage(language) {
			t.Errorf("executor language registry contains unsupported language %q", language)
		}
	}
	for language := range smokeCasesByLanguage {
		if !contracts.IsSupportedLanguage(language) {
			t.Errorf("supportedLanguageSmokeCases contains unsupported language %q", language)
		}
	}
}

func TestCompileCodeCachedFailureDoesNotCache(t *testing.T) {
	requireCommands(t, "g++")

	invalidCPP := `#include <iostream>

int main() {
    std::cout << "Hello";
`

	cacheDir := GetCacheDirectory(invalidCPP, "cpp23")
	_ = os.RemoveAll(cacheDir)

	result := compileCodeCached(invalidCPP, "cpp23")
	if result.Success {
		t.Fatalf("compileCodeCached() unexpectedly succeeded for invalid code")
	}
	if result.ReturnCode == 0 {
		t.Fatalf("compileCodeCached() returned success code for invalid code")
	}
	if result.Stderr == "" {
		t.Fatalf("compileCodeCached() stderr was empty for invalid code")
	}
	if _, err := os.Stat(cacheDir); !os.IsNotExist(err) {
		t.Fatalf("failed compilation should not leave cache directory %q behind", cacheDir)
	}
}

func TestClassifyCompileStepDoesNotFailSuccessfulCompileWhenDiagnosticsExceeded(t *testing.T) {
	_, failed := classifyCompileStep(0, []string{"gcc", "Main.c"}, nil, processOutput{
		Stdout:         "compiler note",
		Stderr:         "compiler warning",
		StdoutExceeded: true,
		StderrExceeded: true,
	})
	if failed {
		t.Fatalf("classifyCompileStep() failed despite successful compiler exit")
	}
}

func TestClassifyCompileStepTrimsDiagnosticsOnCompileFailure(t *testing.T) {
	result, failed := classifyCompileStep(0, []string{"gcc", "Main.c"}, errors.New("compile failed"), processOutput{
		Stdout:         "compiler note",
		Stderr:         "compiler warning",
		StdoutExceeded: true,
		StderrExceeded: true,
	})
	if !failed {
		t.Fatalf("classifyCompileStep() succeeded despite compiler error")
	}
	if !strings.Contains(result.Stdout, "compiler stdout exceeded") {
		t.Fatalf("classifyCompileStep() stdout did not include output limit message: %q", result.Stdout)
	}
	if !strings.Contains(result.Stderr, "compiler stderr exceeded") {
		t.Fatalf("classifyCompileStep() stderr did not include output limit message: %q", result.Stderr)
	}
}

func TestCompileCodeCachedDefinesBOJMacros(t *testing.T) {
	requireCommands(t, "g++", "gcc")

	tests := []struct {
		name string
		lang contracts.Language
		code string
	}{
		{
			name: "cpp23",
			lang: contracts.LanguageCpp23,
			code: `#include <iostream>

int main() {
#ifdef ONLINE_JUDGE
    const char* oj = "OJ";
#else
    const char* oj = "LOCAL";
#endif
#ifdef BOJ
    const char* boj = "BOJ";
#else
    const char* boj = "NOBOJ";
#endif
    std::cout << oj << " " << boj << "\n";
    return 0;
}
`,
		},
		{
			name: "c11",
			lang: contracts.LanguageC11,
			code: `#include <stdio.h>

int main() {
#ifdef ONLINE_JUDGE
    const char* oj = "OJ";
#else
    const char* oj = "LOCAL";
#endif
#ifdef BOJ
    const char* boj = "BOJ";
#else
    const char* boj = "NOBOJ";
#endif
    printf("%s %s\n", oj, boj);
    return 0;
}
`,
		},
	}

	for _, tt := range tests {
		t.Run(tt.name, func(t *testing.T) {
			cacheDir := GetCacheDirectory(tt.code, tt.lang)
			_ = os.RemoveAll(cacheDir)

			compileResult := compileCodeCached(tt.code, tt.lang)
			if !compileResult.Success {
				t.Fatalf("compileCodeCached() failed: %+v", compileResult)
			}

			runResult := runCode(compileResult.Program.Dir, "", tt.lang, 2, 256, nil)
			if !runResult.Success {
				t.Fatalf("runCode() failed: %+v", runResult)
			}
			if got := util.CleanStdout(runResult.Stdout, "no"); got != "OJ BOJ" {
				t.Fatalf("runCode() stdout = %q, want %q", got, "OJ BOJ")
			}
		})
	}
}

func TestCompileCodeCachedCanUseBoostPlanarityHeaders(t *testing.T) {
	requireCommands(t, "g++")
	requirePaths(t, "/opt/boost/boost/graph/boyer_myrvold_planar_test.hpp")

	code := `#include <boost/graph/adjacency_list.hpp>
#include <boost/graph/boyer_myrvold_planar_test.hpp>
#include <iostream>

int main() {
    using Graph = boost::adjacency_list<boost::vecS, boost::vecS, boost::undirectedS>;
    Graph graph(6);
    int edges[][2] = {
        {0, 3}, {0, 4}, {0, 5},
        {1, 3}, {1, 4}, {1, 5},
        {2, 3}, {2, 4}, {2, 5},
    };
    for (auto edge : edges) {
        boost::add_edge(edge[0], edge[1], graph);
    }
    std::cout << boost::boyer_myrvold_planarity_test(graph) << "\n";
}
`

	cacheDir := GetCacheDirectory(code, contracts.LanguageCpp23)
	_ = os.RemoveAll(cacheDir)

	compileResult := compileCodeCached(code, contracts.LanguageCpp23)
	if !compileResult.Success {
		t.Fatalf("compileCodeCached() failed: %+v", compileResult)
	}

	runResult := runCode(compileResult.Program.Dir, "", contracts.LanguageCpp23, 2, 256, nil)
	if !runResult.Success {
		t.Fatalf("runCode() failed: %+v", runResult)
	}
	if got := util.CleanStdout(runResult.Stdout, "no"); got != "0" {
		t.Fatalf("runCode() stdout = %q, want %q", got, "0")
	}
}

func TestRunCodeRuntimeErrorVerdict(t *testing.T) {
	requireCommands(t, Python313Command)

	pythonCode := `raise RuntimeError("boom")`

	compileResult := compileCodeCached(pythonCode, "python3")
	if !compileResult.Success {
		t.Fatalf("compileCodeCached() failed: %+v", compileResult)
	}

	runResult := runCode(compileResult.Program.Dir, "", "python3", 2, 256, nil)
	if runResult.Success {
		t.Fatalf("runCode() unexpectedly succeeded: %+v", runResult)
	}
	if runResult.Verdict != contracts.VerdictRuntimeError {
		t.Fatalf("runCode() verdict = %q, want %q", runResult.Verdict, "RTE")
	}
	if runResult.ReturnCode == 0 {
		t.Fatalf("runCode() return code = 0 for runtime error")
	}
	if runResult.Stderr == "" {
		t.Fatalf("runCode() stderr was empty for runtime error")
	}
}

func TestRunCodeTimeoutVerdict(t *testing.T) {
	requireCommands(t, Python313Command)

	pythonCode := `while True:
    pass
`

	compileResult := compileCodeCached(pythonCode, "python3")
	if !compileResult.Success {
		t.Fatalf("compileCodeCached() failed: %+v", compileResult)
	}

	runResult := runCode(compileResult.Program.Dir, "", "python3", 1, 256, nil)
	if runResult.Success {
		t.Fatalf("runCode() unexpectedly succeeded: %+v", runResult)
	}
	if runResult.Verdict != contracts.VerdictTimeLimit {
		t.Fatalf("runCode() verdict = %q, want %q", runResult.Verdict, "TLE")
	}
	if runResult.ReturnCode != -101 {
		t.Fatalf("runCode() return code = %d, want -101", runResult.ReturnCode)
	}
	if runResult.Time < 1.0 {
		t.Fatalf("runCode() time = %.3f, want >= 1.0", runResult.Time)
	}
}

func TestRunCodeOutputLimitVerdict(t *testing.T) {
	requireCommands(t, Python313Command)

	const stdoutLimit = 16
	pythonCode := `import sys
sys.stdout.write("x" * 17)
`

	compileResult := compileCodeCached(pythonCode, "python3")
	if !compileResult.Success {
		t.Fatalf("compileCodeCached() failed: %+v", compileResult)
	}

	runResult := Run(context.Background(), *compileResult.Program, "", nil, Limits{TimeSeconds: 2, MemoryMB: 256, StdoutBytes: stdoutLimit, StderrBytes: MaxRunStderrBytes})
	if runResult.Success {
		t.Fatalf("runCode() unexpectedly succeeded: %+v", runResult)
	}
	if runResult.Verdict != contracts.VerdictOutputLimit {
		t.Fatalf("runCode() verdict = %q, want %q", runResult.Verdict, contracts.VerdictOutputLimit)
	}
	if runResult.ReturnCode != OutputLimitReturnCode {
		t.Fatalf("runCode() return code = %d, want %d", runResult.ReturnCode, OutputLimitReturnCode)
	}
	if len(runResult.Stdout) < stdoutLimit {
		t.Fatalf("runCode() stdout length = %d, want at least %d", len(runResult.Stdout), stdoutLimit)
	}
	if !strings.Contains(runResult.Stdout, "output limit exceeded") {
		t.Fatalf("runCode() stdout did not include output limit message")
	}
}

func TestRunCodeAbortsImmediatelyOnStdoutOutputLimit(t *testing.T) {
	tests := []struct {
		name               string
		lang               contracts.Language
		requiredExecutable string
		code               string
	}{
		{
			name:               "shell_wrapped_python3",
			lang:               contracts.LanguagePython3,
			requiredExecutable: Python313Command,
			code: `import sys
while True:
    sys.stdout.write("x" * 1024)
    sys.stdout.flush()
`,
		},
		{
			name:               "run_directly_golang",
			lang:               contracts.LanguageGolang,
			requiredExecutable: "go",
			code: `package main

import (
	"os"
	"strings"
)

func main() {
	chunk := []byte(strings.Repeat("x", 1024))
	for {
		_, _ = os.Stdout.Write(chunk)
	}
}
`,
		},
	}

	const stdoutLimit = 1024
	for _, tc := range tests {
		t.Run(tc.name, func(t *testing.T) {
			requireCommands(t, tc.requiredExecutable)

			compileResult := compileCodeCached(tc.code, tc.lang)
			if !compileResult.Success {
				t.Fatalf("compileCodeCached() failed: %+v", compileResult)
			}

			parentCtx, parentCancel := context.WithCancel(context.Background())
			defer parentCancel()

			start := time.Now()
			runResult := Run(parentCtx, *compileResult.Program, "", nil, Limits{
				TimeSeconds: 5,
				MemoryMB:    256,
				StdoutBytes: stdoutLimit,
				StderrBytes: MaxRunStderrBytes,
			})
			elapsed := time.Since(start)

			if runResult.Success {
				t.Fatalf("Run() unexpectedly succeeded: %+v", runResult)
			}
			if runResult.Verdict != contracts.VerdictOutputLimit {
				t.Fatalf("Run() verdict = %q, want %q; full result: %+v", runResult.Verdict, contracts.VerdictOutputLimit, runResult)
			}
			if runResult.ReturnCode != OutputLimitReturnCode {
				t.Fatalf("Run() return code = %d, want %d", runResult.ReturnCode, OutputLimitReturnCode)
			}
			if !strings.Contains(runResult.Stdout, fmt.Sprintf("[output limit exceeded: stdout exceeded %d bytes]", stdoutLimit)) {
				t.Fatalf("Run() stdout missing output limit message: %q", runResult.Stdout)
			}
			if elapsed >= time.Second {
				t.Fatalf("Run() took %v, want abort well under 1s (time limit 5s)", elapsed)
			}
			if parentCtx.Err() != nil {
				t.Fatalf("parent context unexpectedly canceled: %v", parentCtx.Err())
			}
		})
	}
}

func TestRunCodeStderrLimitDoesNotAbortProcess(t *testing.T) {
	requireCommands(t, Python313Command)

	const stderrLimit = 16
	pythonCode := `import sys, time
sys.stderr.write("e" * 2048)
sys.stderr.flush()
time.sleep(0.05)
sys.stdout.write("ok\n")
`

	compileResult := compileCodeCached(pythonCode, contracts.LanguagePython3)
	if !compileResult.Success {
		t.Fatalf("compileCodeCached() failed: %+v", compileResult)
	}

	runResult := Run(context.Background(), *compileResult.Program, "", nil, Limits{
		TimeSeconds: 2,
		MemoryMB:    256,
		StdoutBytes: 1024,
		StderrBytes: stderrLimit,
	})
	if !runResult.Success {
		t.Fatalf("Run() failed despite stderr-only limit: %+v", runResult)
	}
	if runResult.Verdict != contracts.VerdictAccepted {
		t.Fatalf("Run() verdict = %q, want %q", runResult.Verdict, contracts.VerdictAccepted)
	}
	if got := util.CleanStdout(runResult.Stdout, "no"); got != "ok" {
		t.Fatalf("Run() stdout = %q, want %q", got, "ok")
	}
	if !strings.Contains(runResult.Stderr, fmt.Sprintf("[output limit exceeded: stderr exceeded %d bytes]", stderrLimit)) {
		t.Fatalf("Run() stderr missing output limit message: %q", runResult.Stderr)
	}
}

func TestBoundedBufferOnExceedInvokedOnceAndDrainsWrites(t *testing.T) {
	var calls atomic.Int32
	var buf *boundedBuffer
	buf = newBoundedBufferWithOnExceed(4, func() {
		calls.Add(1)
		if !buf.Exceeded() || buf.String() != "abcd" {
			t.Errorf("onExceed observed exceeded=%v string=%q, want true %q", buf.Exceeded(), buf.String(), "abcd")
		}
	})

	if n, err := buf.Write([]byte("abcd")); err != nil || n != 4 {
		t.Fatalf("Write exact limit = (%d, %v), want (4, nil)", n, err)
	}
	if buf.Exceeded() || calls.Load() != 0 {
		t.Fatalf("exact limit should not exceed: exceeded=%v calls=%d", buf.Exceeded(), calls.Load())
	}

	if n, err := buf.Write([]byte("ef")); err != nil || n != 2 {
		t.Fatalf("Write over limit = (%d, %v), want (2, nil)", n, err)
	}
	if n, err := buf.Write([]byte("ghij")); err != nil || n != 4 {
		t.Fatalf("Write after exceed = (%d, %v), want (4, nil)", n, err)
	}
	if !buf.Exceeded() || calls.Load() != 1 || buf.String() != "abcd" {
		t.Fatalf("after exceed: exceeded=%v calls=%d string=%q, want true 1 %q", buf.Exceeded(), calls.Load(), buf.String(), "abcd")
	}
}

func TestClassifyRunResultTrimsStderrWithoutFailingAcceptedRun(t *testing.T) {
	runResult := classifyRunResult(contracts.LanguagePython3, nil, false, 0.01, Limits{TimeSeconds: 2, MemoryMB: 256, StdoutBytes: 16, StderrBytes: 4}, processOutput{
		Stdout:         "ok",
		Stderr:         "eeee",
		StderrExceeded: true,
	})
	if !runResult.Success {
		t.Fatalf("classifyRunResult() failed despite stderr-only output limit: %+v", runResult)
	}
	if runResult.Verdict != contracts.VerdictAccepted {
		t.Fatalf("classifyRunResult() verdict = %q, want %q", runResult.Verdict, contracts.VerdictAccepted)
	}
	if got := util.CleanStdout(runResult.Stdout, "no"); got != "ok" {
		t.Fatalf("classifyRunResult() stdout = %q, want %q", got, "ok")
	}
	if !strings.Contains(runResult.Stderr, "output limit exceeded") {
		t.Fatalf("classifyRunResult() stderr did not include output limit message")
	}
}

func TestRunCodeMemoryLimitVerdict(t *testing.T) {
	requireCommands(t, "g++")
	requireVirtualMemoryLimitSupport(t)

	cppCode := `#include <vector>

int main() {
    std::vector<char> buf(1024ULL * 1024ULL * 1024ULL, 1);
    return buf[0];
}
`

	compileResult := compileCodeCached(cppCode, "cpp23")
	if !compileResult.Success {
		t.Fatalf("compileCodeCached() failed: %+v", compileResult)
	}

	runResult := runCode(compileResult.Program.Dir, "", "cpp23", 5, 64, nil)
	if runResult.Success {
		t.Fatalf("runCode() unexpectedly succeeded: %+v", runResult)
	}
	if runResult.Verdict != contracts.VerdictMemoryLimit {
		t.Fatalf("runCode() verdict = %q, want %q; full result: %+v", runResult.Verdict, "MLE", runResult)
	}
}

func TestRunCodeLowNativeMemoryLimitStillStartsBinary(t *testing.T) {
	requireCommands(t, "g++")
	requireVirtualMemoryLimitSupport(t)

	cppCode := `#include <iostream>

int main() {
    int a, b;
    std::cin >> a >> b;
    std::cout << a + b << "\n";
    return 0;
}
`

	compileResult := compileCodeCached(cppCode, "cpp23")
	if !compileResult.Success {
		t.Fatalf("compileCodeCached() failed: %+v", compileResult)
	}

	runResult := runCode(compileResult.Program.Dir, "1 2\n", "cpp23", 2, 4, nil)
	if !runResult.Success {
		t.Fatalf("runCode() failed under low native memory limit: %+v", runResult)
	}
	if got := util.CleanStdout(runResult.Stdout, "no"); got != "3" {
		t.Fatalf("runCode() stdout = %q, want %q", got, "3")
	}
}

func TestRunCodeAllowsNativeStackWithinMemoryLimit(t *testing.T) {
	requireCommands(t, "g++")
	requireVirtualMemoryLimitSupport(t)

	cppCode := `#include <iostream>

int main() {
    volatile char buf[48 * 1024 * 1024];
    buf[0] = 1;
    buf[sizeof(buf) - 1] = 2;
    std::cout << int(buf[0] + buf[sizeof(buf) - 1]) << "\n";
    return 0;
}
`

	compileResult := compileCodeCached(cppCode, "cpp23")
	if !compileResult.Success {
		t.Fatalf("compileCodeCached() failed: %+v", compileResult)
	}

	runResult := runCode(compileResult.Program.Dir, "", "cpp23", 2, 512, nil)
	if !runResult.Success {
		t.Fatalf("runCode() failed with stack allocation inside memory limit: %+v", runResult)
	}
	if got := util.CleanStdout(runResult.Stdout, "no"); got != "3" {
		t.Fatalf("runCode() stdout = %q, want %q", got, "3")
	}
}

func TestRunCodeJavaMatchesBOJStackAndProperties(t *testing.T) {
	requireCommands(t, "javac", "java")

	javaCode := `public class Main {
    static long dfs(int depth) {
        return depth == 0 ? 1 : 1 + dfs(depth - 1);
    }

    public static void main(String[] args) {
        System.out.println(
            dfs(100000) + " " +
            System.getProperty("ONLINE_JUDGE") + " " +
            System.getProperty("BOJ")
        );
    }
}
`

	compileResult := compileCodeCached(javaCode, contracts.LanguageJava)
	if !compileResult.Success {
		t.Fatalf("compileCodeCached() failed: %+v", compileResult)
	}

	// Use a tiny requested memoryLimit (1 MB) to ensure Java uses static BOJ-style
	// JVM sizing rather than dynamic -Xmx1m (which fails JVM startup).
	runResult := runCode(compileResult.Program.Dir, "", contracts.LanguageJava, 3, 1, nil)
	if !runResult.Success {
		t.Fatalf("runCode() failed with deep Java recursion: %+v", runResult)
	}
	if got := util.CleanStdout(runResult.Stdout, "no"); got != "100001 1 1" {
		t.Fatalf("runCode() stdout = %q, want %q", got, "100001 1 1")
	}
}

func TestRunCodeSimpleAPlusBSupportedLanguages(t *testing.T) {
	for _, tc := range supportedLanguageSmokeCases() {
		t.Run(tc.Name, func(t *testing.T) {
			requireCommands(t, tc.RequiredExecutables...)
			requirePaths(t, tc.RequiredPaths...)

			compileResult := compileCodeCached(tc.Program, tc.Lang)
			if !compileResult.Success {
				t.Fatalf("compileCodeCached() failed: %+v", compileResult)
			}

			timeLimit := 2.0
			memoryLimit := 256
			switch tc.Lang {
			case contracts.LanguageNodeJS:
				timeLimit = 5.0
			case contracts.LanguagePyPy3:
				// PyPy sizes its startup nursery from the runner's CPU cache.
				memoryLimit = DefaultRunLimits().MemoryMB
			}
			runResult := runCode(compileResult.Program.Dir, tc.Input, tc.Lang, timeLimit, memoryLimit, nil)
			if !runResult.Success {
				t.Fatalf("runCode() failed: %+v", runResult)
			}
			if runResult.Verdict != contracts.VerdictAccepted {
				t.Fatalf("runCode() verdict = %q, want %q", runResult.Verdict, "AC")
			}
			if runResult.ReturnCode != 0 {
				t.Fatalf("runCode() return code = %d, want 0", runResult.ReturnCode)
			}
			if got := util.CleanStdout(runResult.Stdout, "no"); got != tc.Want {
				t.Fatalf("runCode() stdout = %q, want %q", got, tc.Want)
			}
		})
	}
}

func TestRunCheckerMapsAcceptedAndWrongAnswer(t *testing.T) {
	requireCommands(t, "g++")

	checkerCode := `#include "testlib.h"

int main(int argc, char* argv[]) {
    registerTestlibCmd(argc, argv);

    int participant = ouf.readInt();
    int jury = ans.readInt();
    if (participant == jury) {
        quitf(_ok, "accepted");
    }
    quitf(_wa, "expected %d got %d", jury, participant);
}
`

	compileResult := compileCodeCached(checkerCode, contracts.LanguageCpp23)
	if !compileResult.Success {
		t.Fatalf("compileCodeCached() failed: %+v", compileResult)
	}
	checker := CompiledProgram{Dir: compileResult.Program.Dir, Language: contracts.LanguageCpp23}
	checkerLimits := Limits{TimeSeconds: 2, MemoryMB: 1024}

	acceptedResult := RunChecker(context.Background(), checker, "1 2\n", "3\n", "3\n", checkerLimits)
	if !acceptedResult.Success {
		t.Fatalf("RunChecker() accepted case failed: %+v", acceptedResult)
	}
	if acceptedResult.Verdict != contracts.VerdictAccepted {
		t.Fatalf("RunChecker() accepted verdict = %q, want %q", acceptedResult.Verdict, contracts.VerdictAccepted)
	}

	wrongResult := RunChecker(context.Background(), checker, "1 2\n", "4\n", "3\n", checkerLimits)
	if !wrongResult.Success {
		t.Fatalf("RunChecker() wrong-answer case failed: %+v", wrongResult)
	}
	if wrongResult.Verdict != contracts.VerdictWrongAnswer {
		t.Fatalf("RunChecker() wrong-answer verdict = %q, want %q", wrongResult.Verdict, contracts.VerdictWrongAnswer)
	}
	if !strings.Contains(wrongResult.Stdout, "expected 3 got 4") {
		t.Fatalf("RunChecker() stdout = %q, want checker result message", wrongResult.Stdout)
	}
}

func TestCsharpTemplateUsesRuntimeNuGetRoot(t *testing.T) {
	requirePaths(t, "/var/task/CsharpApp/obj/project.assets.json")

	data, err := os.ReadFile("/var/task/CsharpApp/obj/project.assets.json")
	if err != nil {
		t.Fatalf("failed to read C# template assets: %v", err)
	}
	text := string(data)
	if !strings.Contains(text, "/tmp/dotnet/.nuget/packages/") {
		t.Fatalf("project.assets.json did not reference runtime NuGet root: %s", truncateText(text, 500, 20))
	}
	if strings.Contains(text, "/var/task/dotnet/.nuget/packages/") {
		t.Fatalf("project.assets.json still referenced read-only NuGet root: %s", truncateText(text, 500, 20))
	}
}

func TestSanitizedCppCatchesMemoryUBAndAssertionBugs(t *testing.T) {
	requireCommands(t, "g++")

	limits := Limits{TimeSeconds: 5, MemoryMB: 256}

	t.Run("clean program runs under ASan with isolated cache and non-C++ stays unsanitized", func(t *testing.T) {
		code := `#include <iostream>
#include <vector>
int main() {
    int a, b;
    std::cin >> a >> b;
    std::vector<int> v = {a, b};
    std::cout << v[0] + v[1] << "\n";
    return 0;
}
`
		normal := Compile(context.Background(), Source{Code: code, Language: contracts.LanguageCpp23})
		if !normal.Success || normal.Program.Sanitized {
			t.Fatalf("Compile(Sanitize=false) = %+v, want success with Sanitized=false", normal)
		}
		compiled := Compile(context.Background(), Source{Code: code, Language: contracts.LanguageCpp23, Sanitize: true})
		if !compiled.Success || !compiled.Program.Sanitized {
			t.Fatalf("Compile(Sanitize=true) = %+v, want success with Sanitized=true", compiled)
		}
		if compiled.Program.Dir == normal.Program.Dir {
			t.Fatalf("sanitized cache dir %q collides with normal cache dir", compiled.Program.Dir)
		}
		res := Run(context.Background(), *compiled.Program, "20 22\n", nil, limits)
		if !res.Success || res.Verdict != contracts.VerdictAccepted || util.CleanStdout(res.Stdout, "no") != "42" {
			t.Fatalf("Run() = %+v, want AC with stdout 42", res)
		}

		py := Compile(context.Background(), Source{Code: "print(42)\n", Language: contracts.LanguagePython3, Sanitize: true})
		if !py.Success || py.Program.Sanitized {
			t.Fatalf("Compile(python3, Sanitize=true) = %+v, want success with Sanitized=false", py)
		}
	})

	t.Run("catches heap buffer overflow with ASan", func(t *testing.T) {
		code := `#include <iostream>
int main() {
    int n, idx;
    std::cin >> n >> idx;
    int* p = new int[n]();
    volatile int x = p[idx];
    std::cout << x << "\n";
    delete[] p;
    return 0;
}
`
		compiled := Compile(context.Background(), Source{Code: code, Language: contracts.LanguageCpp23, Sanitize: true})
		if !compiled.Success {
			t.Fatalf("Compile(Sanitize=true) failed: %+v", compiled)
		}
		res := Run(context.Background(), *compiled.Program, "2 3\n", nil, limits)
		if res.Success || res.Verdict != contracts.VerdictRuntimeError || res.ReturnCode != 77 {
			t.Fatalf("Run() = %+v, want RTE with return code 77", res)
		}
		if !strings.Contains(res.Stderr, "AddressSanitizer") {
			t.Fatalf("stderr = %q, want AddressSanitizer diagnostic", res.Stderr)
		}
	})

	t.Run("catches signed integer overflow with UBSan", func(t *testing.T) {
		code := `#include <climits>
#include <iostream>
int main() {
    int x;
    std::cin >> x;
    std::cout << (x + 1) << "\n";
    return 0;
}
`
		compiled := Compile(context.Background(), Source{Code: code, Language: contracts.LanguageCpp23, Sanitize: true})
		if !compiled.Success {
			t.Fatalf("Compile(Sanitize=true) failed: %+v", compiled)
		}
		res := Run(context.Background(), *compiled.Program, "2147483647\n", nil, limits)
		if res.Success || res.Verdict != contracts.VerdictRuntimeError || res.ReturnCode != 77 {
			t.Fatalf("Run() = %+v, want RTE with return code 77", res)
		}
		if !strings.Contains(res.Stderr, "signed integer overflow") {
			t.Fatalf("stderr = %q, want UBSan overflow diagnostic", res.Stderr)
		}
	})

	t.Run("catches vector OOB inside reserved capacity via _GLIBCXX_ASSERTIONS with exit 77", func(t *testing.T) {
		code := `#include <iostream>
#include <vector>
int main() {
    std::vector<int> v;
    v.reserve(16);
    v.push_back(7);
    int idx;
    std::cin >> idx;
    std::cout << v[idx] << "\n";
    return 0;
}
`
		compiled := Compile(context.Background(), Source{Code: code, Language: contracts.LanguageCpp23, Sanitize: true})
		if !compiled.Success {
			t.Fatalf("Compile(Sanitize=true) failed: %+v", compiled)
		}
		res := Run(context.Background(), *compiled.Program, "1\n", nil, limits)
		if res.Success || res.Verdict != contracts.VerdictRuntimeError || res.ReturnCode != 77 {
			t.Fatalf("Run() = %+v, want RTE (77) from _GLIBCXX_ASSERTIONS + handle_abort=1", res)
		}
	})

	t.Run("checker sanitizer crash maps to RTE instead of WA", func(t *testing.T) {
		checkerCode := `#include "testlib.h"
#include <vector>
int main(int argc, char* argv[]) {
    registerTestlibCmd(argc, argv);
    int* p = new int[1]{ouf.readInt()};
    volatile int bad = p[5];
    delete[] p;
    if (bad == ans.readInt()) quitf(_ok, "ok");
    quitf(_ok, "ok");
}
`
		compiled := Compile(context.Background(), Source{Code: checkerCode, Language: contracts.LanguageCpp23, Sanitize: true})
		if !compiled.Success {
			t.Fatalf("Compile(Sanitize=true) failed: %+v", compiled)
		}
		res := RunChecker(context.Background(), *compiled.Program, "1\n", "1\n", "1\n", limits)
		if res.Success || res.Verdict != contracts.VerdictRuntimeError || res.ReturnCode != 77 {
			t.Fatalf("RunChecker() = %+v, want RTE (77), not WA", res)
		}
	})

	t.Run("sanitized run scales timeout while unsanitized run does not", func(t *testing.T) {
		code := `#include <chrono>
#include <iostream>
#include <thread>
int main() {
    std::this_thread::sleep_for(std::chrono::milliseconds(350));
    std::cout << "ok\n";
    return 0;
}
`
		tightLimits := Limits{TimeSeconds: 0.2, MemoryMB: 256}
		normal := Compile(context.Background(), Source{Code: code, Language: contracts.LanguageCpp23})
		sanitized := Compile(context.Background(), Source{Code: code, Language: contracts.LanguageCpp23, Sanitize: true})
		if !normal.Success || !sanitized.Success {
			t.Fatalf("compile failed: normal=%+v sanitized=%+v", normal, sanitized)
		}
		if res := Run(context.Background(), *normal.Program, "", nil, tightLimits); res.Verdict != contracts.VerdictTimeLimit {
			t.Fatalf("unsanitized Run() = %+v, want TLE", res)
		}
		if res := Run(context.Background(), *sanitized.Program, "", nil, tightLimits); !res.Success || res.Verdict != contracts.VerdictAccepted {
			t.Fatalf("sanitized Run() = %+v, want AC under scaled timeout", res)
		}
	})

	t.Run("HelperLimitsFor grants extra headroom only to sanitized helpers", func(t *testing.T) {
		normal := CompiledProgram{Language: contracts.LanguageCpp23, Sanitized: false}
		sanitized := CompiledProgram{Language: contracts.LanguageCpp23, Sanitized: true}

		if got := EffectiveLimits(normal, HelperLimitsFor(normal)); got.TimeSeconds != HelperLimits().TimeSeconds {
			t.Fatalf("normal EffectiveLimits(HelperLimitsFor) = %v, want %v", got.TimeSeconds, HelperLimits().TimeSeconds)
		}
		if got := EffectiveLimits(sanitized, HelperLimitsFor(sanitized)); got.TimeSeconds != sanitizedHelperEffectiveSeconds {
			t.Fatalf("sanitized EffectiveLimits(HelperLimitsFor) = %v, want %v", got.TimeSeconds, float64(sanitizedHelperEffectiveSeconds))
		}
	})
}
