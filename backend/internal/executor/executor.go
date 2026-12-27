package executor

import (
	"bytes"
	"context"
	"crypto/sha256"
	"encoding/hex"
	"errors"
	"fmt"
	"log/slog"
	"os"
	"os/exec"
	"path/filepath"
	"regexp"
	"runtime"
	"strings"
	"sync"
	"syscall"
	"time"

	"github.com/testcase-ac/testcase-ac/backend/contracts"
	"github.com/testcase-ac/testcase-ac/backend/internal/util"
)

const (
	Python313Command = "python3.13"
	// Executor-level compile and run output limits are defined here.
	// Callers may define lower limits when consuming executor results,
	// for example in backend/internal/verify/verify.go.
	MaxCompileStdoutBytes = 256 << 10
	MaxCompileStderrBytes = 1 << 20
	// BOJ 1616 can validly print 10,000,000 integers; the max reference output is 78,888,890 bytes.
	MaxRunStdoutBytes     = 80 << 20
	MaxRunStderrBytes     = 1 << 20
	OutputLimitReturnCode = -103
	// Very low BOJ memory limits are below the virtual memory needed to start
	// dynamically linked native binaries in the runtime image.
	// There seems to be no good way of enforcing low memory limit in docker + lamdba
	// (ex. 4MB for https://www.acmicpc.net/problem/2293)
	minNativeVirtualMemoryMB = 64
	// Bounds waiting on stdout/stderr pipes after process exit or cancellation
	// (if an escaped descendant keeps pipes open, exec.ErrWaitDelay maps to RTE).
	processWaitDelay                = 500 * time.Millisecond
	sanitizeTimeMultiplier          = 10
	sanitizedHelperEffectiveSeconds = 60
	sanitizeMinStackMB              = 256
)

var (
	cppCommonFlags = []string{"-O2", "-Wall", "-lm", "-I/opt/testlib", "-I/opt/boost", "-DONLINE_JUDGE", "-DBOJ"}
	cCommonFlags   = []string{"-O2", "-Wall", "-lm", "-DONLINE_JUDGE", "-DBOJ"}
	// Compile-time sanitizer flags for C/C++ verification passes (-D_GLIBCXX_ASSERTIONS is a no-op in C).
	// Use exit code 77 (plus handle_abort=1 for _GLIBCXX_ASSERTIONS) so checker aborts never
	// collide with testlib WA/PE (1/2) or SIGKILL (137).
	sanitizeFlags = []string{
		"-fsanitize=address,undefined",
		"-fno-sanitize-recover=all",
		"-D_GLIBCXX_ASSERTIONS",
		"-fno-omit-frame-pointer",
		"-g1",
	}
	sanitizerRunEnv = []string{
		"ASAN_OPTIONS=detect_leaks=0:halt_on_error=1:handle_abort=1:allocator_may_return_null=1:malloc_context_size=5:quarantine_size_mb=16:exitcode=77",
		"UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1:exitcode=77",
	}
)

type Source struct {
	Code     string
	Language contracts.Language
	Sanitize bool
}

type Limits struct {
	TimeSeconds float64
	MemoryMB    int
	StdoutBytes int
	StderrBytes int
}

type CompiledProgram struct {
	Dir       string
	Language  contracts.Language
	Sanitized bool
}

type CompileResult struct {
	Success    bool
	Program    *CompiledProgram
	Stderr     string
	Stdout     string
	ReturnCode int
	Command    []string
	StepIndex  int
}

type ExecutionResult struct {
	Success    bool
	Verdict    contracts.Verdict
	ReturnCode int
	Stdout     string
	Stderr     string
	Time       float64
}

type processOutput struct {
	Stdout         string
	Stderr         string
	StdoutExceeded bool
	StderrExceeded bool
}

type languageSpec struct {
	SourceExt   string
	CompileCmds [][]string
	RunCmd      []string
	BuildRunCmd func(memoryLimit int) []string
	BuildRunEnv func(memoryLimit int) []string
	RunDirectly bool
}

var languages = map[contracts.Language]languageSpec{
	contracts.LanguageCpp23: {
		SourceExt:   "cpp",
		CompileCmds: [][]string{append([]string{"g++", "-std=gnu++23", "Main.cpp", "-o", "a.out"}, cppCommonFlags...)},
		RunCmd:      []string{"./a.out"},
	},
	contracts.LanguageCpp20: {
		SourceExt:   "cpp",
		CompileCmds: [][]string{append([]string{"g++", "-std=gnu++20", "Main.cpp", "-o", "a.out"}, cppCommonFlags...)},
		RunCmd:      []string{"./a.out"},
	},
	contracts.LanguageCpp17: {
		SourceExt:   "cpp",
		CompileCmds: [][]string{append([]string{"g++", "-std=gnu++17", "Main.cpp", "-o", "a.out"}, cppCommonFlags...)},
		RunCmd:      []string{"./a.out"},
	},
	contracts.LanguageCpp14: {
		SourceExt:   "cpp",
		CompileCmds: [][]string{append([]string{"g++", "-std=gnu++14", "Main.cpp", "-o", "a.out"}, cppCommonFlags...)},
		RunCmd:      []string{"./a.out"},
	},
	contracts.LanguageC11: {
		SourceExt:   "c",
		CompileCmds: [][]string{append([]string{"gcc", "Main.c", "-o", "Main", "-std=gnu11"}, cCommonFlags...)},
		RunCmd:      []string{"./Main"},
	},
	contracts.LanguageC99: {
		SourceExt:   "c",
		CompileCmds: [][]string{append([]string{"gcc", "Main.c", "-o", "Main", "-std=gnu99"}, cCommonFlags...)},
		RunCmd:      []string{"./Main"},
	},
	contracts.LanguagePython3: {
		SourceExt:   "py",
		CompileCmds: [][]string{{Python313Command, "-W", "ignore", "-c", "import py_compile; py_compile.compile(r'Main.py')"}},
		RunCmd:      []string{Python313Command, "-W", "ignore", "Main.py"},
	},
	contracts.LanguageJava: {
		SourceExt:   "java",
		CompileCmds: [][]string{{"javac", "--release", "11", "-encoding", "UTF-8", "Main.java"}},
		BuildRunCmd: func(memoryLimit int) []string {
			return []string{"java", fmt.Sprintf("-Xmx%dm", memoryLimit), "-Dfile.encoding=UTF-8", "Main"}
		},
		RunDirectly: true,
	},
	contracts.LanguageNodeJS: {
		SourceExt:   "js",
		RunCmd:      []string{"node", "--stack-size=65536", "Main.js"},
		RunDirectly: true,
	},
	contracts.LanguagePyPy3: {
		SourceExt:   "py",
		CompileCmds: [][]string{{"pypy3", "-W", "ignore", "-c", "import py_compile; py_compile.compile(r'Main.py')"}},
		RunCmd:      []string{"pypy3", "-W", "ignore", "Main.py"},
	},
	contracts.LanguageGolang: {
		SourceExt:   "go",
		CompileCmds: [][]string{{"go", "build", "-o", "Main", "Main.go"}},
		RunCmd:      []string{"./Main"},
		RunDirectly: true,
		BuildRunEnv: func(memoryLimit int) []string {
			return []string{fmt.Sprintf("GOMEMLIMIT=%dMiB", atLeast(memoryLimit, 32))}
		},
	},
	contracts.LanguageKotlin: {
		SourceExt:   "kt",
		CompileCmds: [][]string{{"kotlinc-jvm", "-J-Xms1024M", "-J-Xmx1600M", "-J-Xss512M", "-include-runtime", "-d", "Main.jar", "Main.kt"}},
		RunCmd: []string{
			"java", "-Xms1024M", "-Xmx1600M", "-Xss512M", "-Dfile.encoding=UTF-8",
			"-XX:+UseSerialGC", "-DONLINE_JUDGE=1", "-DBOJ=1", "-jar", "Main.jar",
		},
		RunDirectly: true,
	},
	contracts.LanguageRust2021: {
		SourceExt:   "rs",
		CompileCmds: [][]string{{"rustc", "--edition", "2021", "-O", "-o", "Main", "Main.rs"}},
		RunCmd:      []string{"./Main"},
	},
	contracts.LanguageCSharp: {
		SourceExt: "cs",
		CompileCmds: [][]string{
			{"rm", "-rf", "./CsharpApp"},
			{"cp", "-r", "/var/task/CsharpApp", "./CsharpApp"},
			{"mv", "./Main.cs", "./CsharpApp/Program.cs"},
			{"dotnet", "publish", "CsharpApp", "--configuration", "Release", "--self-contained", "true", "--runtime", dotnetRuntimeIdentifier(), "--no-restore"},
		},
		RunCmd:      []string{dotnetPublishedBinaryPath()},
		RunDirectly: true,
	},
}

func DefaultRunLimits() Limits {
	return Limits{TimeSeconds: 2, MemoryMB: 1024, StdoutBytes: MaxRunStdoutBytes, StderrBytes: MaxRunStderrBytes}
}

// HelperLimits returns the shared limits for validators and checkers.
// BOJ 25687's max case checks two 30,890,896-byte outputs and measured about 3s in the Docker runtime.
func HelperLimits() Limits {
	return Limits{TimeSeconds: 5, MemoryMB: 1024}
}

// HelperLimitsFor returns helper limits for a compiled validator or checker.
// Standard testlib per-byte stream reads incur ~10-14x overhead under ASan/UBSan/_GLIBCXX_ASSERTIONS
// (e.g. BOJ 1616's 79 MB x 2 outputs take ~2s under -O2 vs ~26s sanitized), so sanitized C/C++
// helpers receive extra time headroom (60s effective) while normal -O2 stays strictly at 5s.
func HelperLimitsFor(program CompiledProgram) Limits {
	limits := HelperLimits()
	if program.Sanitized {
		limits.TimeSeconds = sanitizedHelperEffectiveSeconds / sanitizeTimeMultiplier
	}
	return limits
}

func Compile(ctx context.Context, source Source) CompileResult {
	spec, ok := languages[source.Language]
	if !ok {
		return CompileResult{Success: false, Stderr: fmt.Sprintf("Invalid language: %s", source.Language)}
	}
	sanitized := source.Sanitize && isSanitizableLanguage(source.Language)
	directory := cacheDirectoryForSource(source.Code, source.Language, sanitized)
	if _, err := os.Stat(directory); err == nil {
		return compileSuccess(source, directory, sanitized)
	}
	return compileCode(ctx, source, directory, spec, sanitized)
}

func GetCacheDirectory(code string, lang contracts.Language) string {
	return cacheDirectoryForSource(code, lang, false)
}

func cacheDirectoryForSource(code string, lang contracts.Language, sanitized bool) string {
	key := fmt.Sprintf("%q:%q", code, lang)
	if sanitized {
		key = "sanitize:" + key
	}
	sum := sha256.Sum256([]byte(key))
	return filepath.Join("/tmp/compile", hex.EncodeToString(sum[:]))
}

func isSanitizableLanguage(lang contracts.Language) bool {
	switch lang {
	case contracts.LanguageCpp23, contracts.LanguageCpp20, contracts.LanguageCpp17, contracts.LanguageCpp14,
		contracts.LanguageC11, contracts.LanguageC99:
		return true
	default:
		return false
	}
}

func compileCode(ctx context.Context, source Source, workDir string, spec languageSpec, sanitized bool) CompileResult {
	if err := os.MkdirAll(workDir, 0o755); err != nil {
		return CompileResult{Success: false, Stderr: err.Error()}
	}
	sourcePath := filepath.Join(workDir, fmt.Sprintf("Main.%s", spec.SourceExt))
	if err := os.WriteFile(sourcePath, []byte(source.Code), 0o644); err != nil {
		return CompileResult{Success: false, Stderr: err.Error()}
	}
	for i, baseArgs := range spec.CompileCmds {
		cmdArgs := append([]string{}, baseArgs...)
		if sanitized {
			cmdArgs = append(cmdArgs, sanitizeFlags...)
		}
		cmd := exec.CommandContext(ctx, cmdArgs[0], cmdArgs[1:]...)
		cmd.Dir = workDir
		cmd.Env = cleanChildEnv(nil)
		stdout := newBoundedBuffer(MaxCompileStdoutBytes)
		stderr := newBoundedBuffer(MaxCompileStderrBytes)
		cmd.Stdout = stdout
		cmd.Stderr = stderr
		err := cmd.Run()
		if result, failed := classifyCompileStep(i, cmdArgs, err, outputFromBuffers(stdout, stderr)); failed {
			slog.Warn("compile_step_failed", "step", i, "command", strings.Join(cmdArgs, " "), "exit_code", result.ReturnCode, "stderr", result.Stderr, "stdout", result.Stdout)
			_ = os.RemoveAll(workDir)
			return result
		}
	}
	return compileSuccess(source, workDir, sanitized)
}

func classifyCompileStep(stepIndex int, cmdArgs []string, err error, output processOutput) (CompileResult, bool) {
	stdoutText := ShortenPathsToFilenames(output.Stdout)
	stderrText := ShortenPathsToFilenames(output.Stderr)
	if output.StdoutExceeded {
		stdoutText = appendOutputLimitMessage(stdoutText, "compiler stdout", MaxCompileStdoutBytes)
	}
	if output.StderrExceeded {
		stderrText = appendOutputLimitMessage(stderrText, "compiler stderr", MaxCompileStderrBytes)
	}
	if err == nil {
		return CompileResult{}, false
	}
	return CompileResult{
		Success:    false,
		Stdout:     stdoutText,
		Stderr:     stderrText,
		ReturnCode: exitCodeOf(err),
		Command:    append([]string{}, cmdArgs...),
		StepIndex:  stepIndex,
	}, true
}

func compileSuccess(source Source, directory string, sanitized bool) CompileResult {
	program := &CompiledProgram{Dir: directory, Language: source.Language, Sanitized: sanitized}
	return CompileResult{Success: true, Program: program}
}

func EffectiveLimits(program CompiledProgram, requested Limits) Limits {
	limits := normalizeLimits(requested)
	if program.Sanitized {
		limits.TimeSeconds *= sanitizeTimeMultiplier
		limits.MemoryMB = max(limits.MemoryMB*2, sanitizeMinStackMB)
	}
	return limits
}

func Run(ctx context.Context, program CompiledProgram, inputData string, args []string, limits Limits) ExecutionResult {
	spec, ok := languages[program.Language]
	if !ok {
		return ExecutionResult{Success: false, Verdict: contracts.VerdictInternalError, ReturnCode: -100}
	}
	if _, err := os.Stat(program.Dir); err != nil {
		slog.Error("work_directory_missing", "work_dir", program.Dir, "err", err)
		return ExecutionResult{Success: false, Verdict: contracts.VerdictInternalError, ReturnCode: -100}
	}
	limits = EffectiveLimits(program, limits)

	inputFilePath := ""
	var stdinFile *os.File
	if inputData != "" {
		var err error
		stdinFile, err = os.CreateTemp(program.Dir, "input-*.txt")
		if err != nil {
			return ExecutionResult{Success: false, Verdict: contracts.VerdictInternalError, ReturnCode: -102, Stderr: ShortenPathsToFilenames(err.Error())}
		}
		inputFilePath = stdinFile.Name()
		if _, err := stdinFile.WriteString(inputData); err != nil {
			_ = stdinFile.Close()
			_ = os.Remove(inputFilePath)
			return ExecutionResult{Success: false, Verdict: contracts.VerdictInternalError, ReturnCode: -102, Stderr: ShortenPathsToFilenames(err.Error())}
		}
		if _, err := stdinFile.Seek(0, 0); err != nil {
			_ = stdinFile.Close()
			_ = os.Remove(inputFilePath)
			return ExecutionResult{Success: false, Verdict: contracts.VerdictInternalError, ReturnCode: -102, Stderr: ShortenPathsToFilenames(err.Error())}
		}
	}
	defer func() {
		if stdinFile != nil {
			_ = stdinFile.Close()
		}
		if inputFilePath != "" {
			_ = os.Remove(inputFilePath)
		}
	}()

	timeout := time.Duration(limits.TimeSeconds * float64(time.Second))
	start := time.Now()
	runCtx, cancel := context.WithTimeout(ctx, timeout)
	defer cancel()

	command := append(spec.resolvedRunCmd(limits.MemoryMB), args...)
	if len(command) == 0 {
		return ExecutionResult{Success: false, Verdict: contracts.VerdictInternalError, ReturnCode: -100}
	}
	var cmd *exec.Cmd
	if spec.RunDirectly {
		cmd = exec.CommandContext(runCtx, command[0], command[1:]...)
		if stdinFile != nil {
			cmd.Stdin = stdinFile
		}
	} else {
		stdinPath := "/dev/null"
		if inputFilePath != "" {
			stdinPath = inputFilePath
		}
		stackKB := fmt.Sprintf("%d", virtualMemoryLimitMB(program.Language, limits.MemoryMB)*1024)
		// ASan reserves multi-terabyte virtual shadow memory, so skip RLIMIT_AS (`ulimit -v`)
		// for sanitized binaries while keeping core/stack/nproc caps and container RSS limits.
		vmemKB := stackKB
		if program.Sanitized {
			vmemKB = "unlimited"
		}
		script := `vmem="$1"; stack="$2"; stdin_path="$3"; shift 3; ulimit -c 0; ulimit -v "$vmem"; ulimit -s "$stack"; ulimit -u 0; exec "$@" < "$stdin_path"`
		shellArgs := []string{"-lc", script, "bash", vmemKB, stackKB, stdinPath}
		shellArgs = append(shellArgs, command...)
		cmd = exec.CommandContext(runCtx, "bash", shellArgs...)
	}
	cmd.Dir = program.Dir
	runEnv := spec.resolvedRunEnv(limits.MemoryMB)
	if program.Sanitized {
		runEnv = append(runEnv, sanitizerRunEnv...)
	}
	cmd.Env = cleanChildEnv(runEnv)
	// Run in its own process group so runCtx cancellation kills descendants too.
	cmd.SysProcAttr = &syscall.SysProcAttr{Setpgid: true}
	cmd.Cancel = func() error {
		if cmd.Process == nil || cmd.Process.Pid <= 0 {
			return os.ErrProcessDone
		}
		err := syscall.Kill(-cmd.Process.Pid, syscall.SIGKILL)
		if errors.Is(err, syscall.ESRCH) {
			// Fall back to direct PID kill if the child moved to another pgrp;
			// returns os.ErrProcessDone if the process already exited.
			return cmd.Process.Kill()
		}
		return err
	}
	cmd.WaitDelay = processWaitDelay
	stdout := newBoundedBufferWithOnExceed(limits.StdoutBytes, cancel)
	stderr := newBoundedBuffer(limits.StderrBytes)
	cmd.Stdout = stdout
	cmd.Stderr = stderr
	err := cmd.Run()
	timeSpent := util.RoundSeconds(time.Since(start))

	return classifyRunResult(program.Language, err, runCtx.Err() == context.DeadlineExceeded, timeSpent, limits, outputFromBuffers(stdout, stderr))
}

func classifyRunResult(language contracts.Language, err error, timedOut bool, timeSpent float64, limits Limits, output processOutput) ExecutionResult {
	stdoutText := output.Stdout
	stderrText := ShortenPathsToFilenames(output.Stderr)
	if output.StdoutExceeded {
		stdoutText = appendOutputLimitMessage(stdoutText, "stdout", limits.StdoutBytes)
		return ExecutionResult{Success: false, Verdict: contracts.VerdictOutputLimit, ReturnCode: OutputLimitReturnCode, Stdout: stdoutText, Stderr: stderrText, Time: timeSpent}
	}
	if output.StderrExceeded {
		stderrText = appendOutputLimitMessage(stderrText, "stderr", limits.StderrBytes)
	}
	if timedOut {
		return ExecutionResult{Success: false, Verdict: contracts.VerdictTimeLimit, ReturnCode: -101, Stdout: stdoutText, Stderr: stderrText, Time: timeSpent}
	}
	if err != nil {
		exitCode := exitCodeOf(err)
		if exitCode == 137 || exitCode == -9 {
			verdict := contracts.VerdictMemoryLimit
			if timeSpent >= limits.TimeSeconds*0.99 {
				verdict = contracts.VerdictTimeLimit
			}
			return ExecutionResult{Success: false, Verdict: verdict, ReturnCode: exitCode, Stdout: stdoutText, Stderr: stderrText, Time: timeSpent}
		}
		if isMemoryLimitExceeded(language, stderrText) {
			return ExecutionResult{Success: false, Verdict: contracts.VerdictMemoryLimit, ReturnCode: exitCode, Stdout: stdoutText, Stderr: stderrText, Time: timeSpent}
		}
		return ExecutionResult{Success: false, Verdict: contracts.VerdictRuntimeError, ReturnCode: exitCode, Stdout: stdoutText, Stderr: stderrText, Time: timeSpent}
	}
	return ExecutionResult{Success: true, Verdict: contracts.VerdictAccepted, ReturnCode: 0, Stdout: stdoutText, Stderr: stderrText, Time: timeSpent}
}

func RunChecker(ctx context.Context, checker CompiledProgram, testdata, participantOutput, juryOutput string, limits Limits) ExecutionResult {
	testFilePath, err := writeTempFile(checker.Dir, "input-*.txt", testdata)
	if err != nil {
		return ExecutionResult{Success: false, Verdict: contracts.VerdictInternalError, ReturnCode: -102, Stderr: err.Error()}
	}
	participantPath, err := writeTempFile(checker.Dir, "participant-*.txt", participantOutput)
	if err != nil {
		_ = os.Remove(testFilePath)
		return ExecutionResult{Success: false, Verdict: contracts.VerdictInternalError, ReturnCode: -102, Stderr: err.Error()}
	}
	juryPath, err := writeTempFile(checker.Dir, "jury-*.txt", juryOutput)
	if err != nil {
		_ = os.Remove(testFilePath)
		_ = os.Remove(participantPath)
		return ExecutionResult{Success: false, Verdict: contracts.VerdictInternalError, ReturnCode: -102, Stderr: err.Error()}
	}
	resultFile, err := os.CreateTemp(checker.Dir, "result-*.txt")
	if err != nil {
		for _, path := range []string{testFilePath, participantPath, juryPath} {
			_ = os.Remove(path)
		}
		return ExecutionResult{Success: false, Verdict: contracts.VerdictInternalError, ReturnCode: -102, Stderr: err.Error()}
	}
	resultPath := resultFile.Name()
	_ = resultFile.Close()
	defer func() {
		for _, path := range []string{testFilePath, participantPath, juryPath, resultPath} {
			_ = os.Remove(path)
		}
	}()
	result := Run(ctx, checker, "", []string{testFilePath, participantPath, juryPath, resultPath}, limits)
	if data, err := os.ReadFile(resultPath); err == nil {
		result.Stdout = string(data)
	}
	if result.ReturnCode == 1 || result.ReturnCode == 2 {
		result.Success = true
		result.Verdict = contracts.VerdictWrongAnswer
	}
	return result
}

func writeTempFile(dir, pattern, content string) (string, error) {
	file, err := os.CreateTemp(dir, pattern)
	if err != nil {
		return "", err
	}
	path := file.Name()
	if _, err := file.WriteString(content); err != nil {
		_ = file.Close()
		_ = os.Remove(path)
		return "", err
	}
	if err := file.Close(); err != nil {
		_ = os.Remove(path)
		return "", err
	}
	return path, nil
}

func ShortenPathsToFilenames(s string) string {
	if s == "" {
		return ""
	}
	return tmpPathRegex.ReplaceAllString(s, `$1`)
}

var tmpPathRegex = regexp.MustCompile(`/tmp/.*/([A-Za-z]+\.[a-z]{1,3})`)

type boundedBuffer struct {
	mu       sync.Mutex
	buffer   bytes.Buffer
	limit    int
	exceeded bool
	onExceed func()
}

func newBoundedBuffer(limit int) *boundedBuffer {
	return newBoundedBufferWithOnExceed(limit, nil)
}

func newBoundedBufferWithOnExceed(limit int, onExceed func()) *boundedBuffer {
	return &boundedBuffer{
		limit:    limit,
		exceeded: limit < 0,
		onExceed: onExceed,
	}
}

func outputFromBuffers(stdout, stderr *boundedBuffer) processOutput {
	return processOutput{
		Stdout:         stdout.String(),
		Stderr:         stderr.String(),
		StdoutExceeded: stdout.Exceeded(),
		StderrExceeded: stderr.Exceeded(),
	}
}

func (b *boundedBuffer) Write(p []byte) (int, error) {
	var onExceed func()
	b.mu.Lock()
	if !b.exceeded {
		remaining := b.limit - b.buffer.Len()
		if len(p) > remaining {
			if remaining > 0 {
				_, _ = b.buffer.Write(p[:remaining])
			}
			b.exceeded = true
		} else if len(p) > 0 {
			_, _ = b.buffer.Write(p)
		}
	}
	if b.exceeded && b.onExceed != nil {
		onExceed = b.onExceed
		b.onExceed = nil
	}
	b.mu.Unlock()
	if onExceed != nil {
		onExceed()
	}
	return len(p), nil
}

func (b *boundedBuffer) String() string {
	b.mu.Lock()
	defer b.mu.Unlock()
	return b.buffer.String()
}

func (b *boundedBuffer) Exceeded() bool {
	b.mu.Lock()
	defer b.mu.Unlock()
	return b.exceeded
}

func appendOutputLimitMessage(text, streamName string, limitBytes int) string {
	message := fmt.Sprintf("\n[output limit exceeded: %s exceeded %d bytes]", streamName, limitBytes)
	if text == "" {
		return strings.TrimPrefix(message, "\n")
	}
	return text + message
}

func normalizeLimits(requested Limits) Limits {
	defaults := DefaultRunLimits()
	if requested.TimeSeconds == 0 {
		requested.TimeSeconds = defaults.TimeSeconds
	}
	if requested.MemoryMB == 0 {
		requested.MemoryMB = defaults.MemoryMB
	}
	if requested.StdoutBytes == 0 {
		requested.StdoutBytes = defaults.StdoutBytes
	}
	if requested.StderrBytes == 0 {
		requested.StderrBytes = defaults.StderrBytes
	}
	return requested
}

func virtualMemoryLimitMB(language contracts.Language, requestedMB int) int {
	switch language {
	case contracts.LanguageCpp23, contracts.LanguageCpp20, contracts.LanguageCpp17, contracts.LanguageCpp14, contracts.LanguageC11, contracts.LanguageC99, contracts.LanguageRust2021:
		return atLeast(requestedMB, minNativeVirtualMemoryMB)
	default:
		return requestedMB
	}
}

func exitCodeOf(err error) int {
	if err == nil {
		return 0
	}
	if exitErr, ok := err.(*exec.ExitError); ok {
		return exitErr.ExitCode()
	}
	return -1
}

func (spec languageSpec) resolvedRunCmd(memoryLimit int) []string {
	if spec.BuildRunCmd != nil {
		return append([]string{}, spec.BuildRunCmd(memoryLimit)...)
	}
	return append([]string{}, spec.RunCmd...)
}

func (spec languageSpec) resolvedRunEnv(memoryLimit int) []string {
	if spec.BuildRunEnv != nil {
		return append([]string{}, spec.BuildRunEnv(memoryLimit)...)
	}
	return nil
}

func isMemoryLimitExceeded(language contracts.Language, stderr string) bool {
	switch language {
	case contracts.LanguageCpp23, contracts.LanguageCpp20, contracts.LanguageCpp17, contracts.LanguageCpp14, contracts.LanguageC11, contracts.LanguageC99:
		return strings.Contains(stderr, "std::bad_alloc")
	case contracts.LanguagePython3, contracts.LanguagePyPy3:
		return strings.Contains(stderr, "MemoryError")
	case contracts.LanguageJava, contracts.LanguageKotlin:
		return strings.Contains(stderr, "OutOfMemoryError")
	case contracts.LanguageNodeJS:
		return strings.Contains(stderr, "heap out of memory")
	case contracts.LanguageGolang:
		return strings.Contains(strings.ToLower(stderr), "out of memory")
	default:
		return false
	}
}

func cleanChildEnv(extra []string) []string {
	env := []string{
		"PATH=/usr/local/go/bin:/opt/kotlinc/bin:/usr/local/sbin:/usr/local/bin:/usr/sbin:/usr/bin:/sbin:/bin",
		"HOME=/tmp",
		"TMPDIR=/tmp",
		"LANG=C.UTF-8",
		"LC_ALL=C.UTF-8",
		"GOCACHE=/tmp/.cache/go-build",
		"DOTNET_ROOT=/usr/share/dotnet",
		"DOTNET_CLI_HOME=/tmp/dotnet",
		"DOTNET_NUGET_SIGNATURE_VERIFICATION=false",
		"DOTNET_SKIP_FIRST_TIME_EXPERIENCE=1",
		"DOTNET_NOLOGO=1",
		"NUGET_PACKAGES=/tmp/dotnet/.nuget/packages",
	}
	return append(env, extra...)
}

func atLeast(value, minimum int) int {
	if value < minimum {
		return minimum
	}
	return value
}

func dotnetRuntimeIdentifier() string {
	switch runtime.GOARCH {
	case "amd64":
		return "linux-x64"
	case "arm64":
		return "linux-arm64"
	default:
		return "linux-" + runtime.GOARCH
	}
}

func dotnetPublishedBinaryPath() string {
	return filepath.Join(".", "CsharpApp", "bin", "Release", "net8.0", dotnetRuntimeIdentifier(), "publish", "CsharpApp")
}
