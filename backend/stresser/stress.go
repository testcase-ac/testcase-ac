package main

import (
	"context"
	"crypto/sha256"
	"errors"
	"fmt"
	"log/slog"
	"math/rand"
	"slices"
	"strings"
	"time"

	"github.com/testcase-ac/testcase-ac/backend/contracts"
	"github.com/testcase-ac/testcase-ac/backend/internal/executor"
	"github.com/testcase-ac/testcase-ac/backend/internal/util"
)

const (
	maxWallTimeSeconds          = contracts.MaxTotalRuntimeLimitSeconds
	maxGeneratorExecutionErrors = 10
	defaultIterations           = 100
	caseLimitInResponse         = 3
)

type compiledProgram struct {
	Program executor.CompiledProgram
	Limits  executor.Limits
}

type compiledCaseProvider struct {
	contracts.CaseProvider
	Program *compiledProgram
}

type stresser struct {
	compile    func(context.Context, executor.Source) executor.CompileResult
	run        func(context.Context, executor.CompiledProgram, string, []string, executor.Limits) executor.ExecutionResult
	runChecker func(context.Context, executor.CompiledProgram, string, string, string, executor.Limits) executor.ExecutionResult
	newRandom  func() *rand.Rand
}

type targetRun struct {
	Verdict       contracts.Verdict
	TargetOutput  string
	CheckerOutput string
	Stderr        string
	Time          float64
}

type stressIteration struct {
	Testcase      string
	GeneratedBy   contracts.GeneratedBy
	CorrectOutput string
	TargetRun     targetRun
}

func newStresser() stresser {
	return stresser{
		compile:    executor.Compile,
		run:        executor.Run,
		runChecker: executor.RunChecker,
		newRandom: func() *rand.Rand {
			return rand.New(rand.NewSource(time.Now().UnixNano()))
		},
	}
}

func operationStress(event contracts.StressEvent, progress func(contracts.StressProgress)) (contracts.StressResult, error) {
	return newStresser().operationStress(event, progress)
}

func (s stresser) operationStress(event contracts.StressEvent, progress func(contracts.StressProgress)) (contracts.StressResult, error) {
	if progress == nil {
		progress = func(contracts.StressProgress) {}
	}
	normalized := normalizeStressEvent(event)
	startTime := time.Now()
	stressCtx, cancel := context.WithTimeout(context.Background(), time.Duration(normalized.TotalRuntimeLimitSeconds)*time.Second)
	defer cancel()

	if normalized.TargetCode == "" || normalized.CorrectCode == "" {
		return contracts.StressResult{}, NewResponseError(contracts.ErrorTypeMissingSourceCode, nil)
	}
	if len(normalized.CaseProviders) == 0 {
		return contracts.StressResult{}, NewResponseError(
			contracts.ErrorTypeMissingSourceCode,
			map[string]any{"message": "No case providers specified"},
		)
	}

	progress(contracts.StressProgress{Stage: contracts.StressProgressStageCompiling, Source: contracts.StressProgressSourceTarget})
	targetProgram, err := s.compileAndGetProgram(
		stressCtx,
		normalized.TargetCode,
		normalized.TargetCodeLang,
		executor.Limits{TimeSeconds: normalized.TargetTimeLimit, MemoryMB: normalized.TargetMemoryLimit},
		contracts.ErrorTypeTargetCompilationFailed,
	)
	if err != nil {
		return contracts.StressResult{}, err
	}

	progress(contracts.StressProgress{Stage: contracts.StressProgressStageCompiling, Source: contracts.StressProgressSourceCorrect})
	correctProgram, err := s.compileAndGetProgram(
		stressCtx,
		normalized.CorrectCode,
		normalized.CorrectCodeLang,
		executor.Limits{TimeSeconds: normalized.CorrectTimeLimit, MemoryMB: normalized.CorrectMemoryLimit},
		contracts.ErrorTypeCorrectCompilationFailed,
	)
	if err != nil {
		return contracts.StressResult{}, err
	}

	var checkerProgram *compiledProgram
	if normalized.CheckerCode != "" {
		progress(contracts.StressProgress{Stage: contracts.StressProgressStageCompiling, Source: contracts.StressProgressSourceChecker})
		checkerProgram, err = s.compileAndGetProgram(
			stressCtx,
			normalized.CheckerCode,
			contracts.LanguageCpp23,
			executor.HelperLimits(),
			contracts.ErrorTypeCheckerCompilationFailed,
		)
		if err != nil {
			return contracts.StressResult{}, err
		}
	}

	providers, err := s.compileCaseProviders(stressCtx, normalized.CaseProviders, progress)
	if err != nil {
		return contracts.StressResult{}, err
	}

	collected, err := s.runStressLoop(
		stressCtx,
		normalized.Iterations,
		startTime,
		normalized.TotalRuntimeLimitSeconds,
		*targetProgram,
		*correctProgram,
		checkerProgram,
		providers,
		progress,
	)
	progress(contracts.StressProgress{Stage: contracts.StressProgressStageFinalizing})
	if err != nil {
		return contracts.StressResult{}, err
	}

	response := buildStressResponse(collected)
	response.RequestID = normalized.RequestID
	return response, nil
}

func normalizeStressEvent(event contracts.StressEvent) contracts.StressEvent {
	if event.Operation == "" {
		event.Operation = contracts.OperationStress
	}
	if event.TargetCodeLang == "" {
		event.TargetCodeLang = contracts.LanguageCpp23
	}
	if event.CorrectCodeLang == "" {
		event.CorrectCodeLang = contracts.LanguageCpp23
	}
	if event.TargetTimeLimit == 0 {
		event.TargetTimeLimit = 2
	}
	if event.CorrectTimeLimit == 0 {
		event.CorrectTimeLimit = 2
	}
	if event.TargetMemoryLimit == 0 {
		event.TargetMemoryLimit = 1024
	}
	if event.CorrectMemoryLimit == 0 {
		event.CorrectMemoryLimit = 1024
	}
	if event.Iterations == 0 {
		event.Iterations = defaultIterations
	}
	if event.TotalRuntimeLimitSeconds <= 0 {
		event.TotalRuntimeLimitSeconds = contracts.DefaultTotalRuntimeLimitSeconds
	}
	if event.TotalRuntimeLimitSeconds > maxWallTimeSeconds {
		event.TotalRuntimeLimitSeconds = maxWallTimeSeconds
	}
	return event
}

func (s stresser) compileCaseProviders(ctx context.Context, caseProviders []contracts.CaseProvider, progress func(contracts.StressProgress)) ([]compiledCaseProvider, error) {
	out := make([]compiledCaseProvider, 0, len(caseProviders))
	for _, provider := range caseProviders {
		compiled := compiledCaseProvider{
			CaseProvider: provider,
		}
		switch provider.Type {
		case contracts.CaseProviderText:
		case contracts.CaseProviderGenerator, contracts.CaseProviderSinglegen:
			source := contracts.StressProgressSourceGenerator
			if provider.Type == contracts.CaseProviderSinglegen {
				source = contracts.StressProgressSourceSinglegen
			}
			progress(contracts.StressProgress{Stage: contracts.StressProgressStageCompiling, Source: source, SourceID: provider.ID})
			program, err := s.compileAndGetProgram(
				ctx,
				provider.Code,
				provider.Language,
				executor.Limits{TimeSeconds: 2, MemoryMB: 1024},
				contracts.ErrorTypeGeneratorCompilationFailed,
			)
			if err != nil {
				return nil, err
			}
			compiled.Program = program
		default:
			return nil, NewResponseError(
				contracts.ErrorTypeInternalServerError,
				map[string]any{"message": "Unknown case provider type: " + string(provider.Type)},
			)
		}
		out = append(out, compiled)
	}
	return out, nil
}

func (s stresser) generateCaseProvider(ctx context.Context, p compiledCaseProvider, randomSeed int) (string, contracts.GeneratedBy, *executionResult, error) {
	switch p.Type {
	case contracts.CaseProviderText:
		return p.Content, contracts.GeneratedBy{
			Stage: p.Type,
			ID:    p.ID,
		}, nil, nil
	case contracts.CaseProviderGenerator, contracts.CaseProviderSinglegen:
		if p.Program == nil {
			return "", contracts.GeneratedBy{}, nil, NewResponseError(contracts.ErrorTypeInternalServerError, map[string]any{"message": "Missing compiled case provider program"})
		}
		args := []string{}
		generatedBy := contracts.GeneratedBy{Stage: p.Type, ID: p.ID}
		if p.Type == contracts.CaseProviderGenerator {
			seed := itoa(randomSeed)
			args = []string{seed}
			generatedBy.Seed = new(seed)
		}
		execution := s.run(ctx, p.Program.Program, "", args, p.Program.Limits)
		if ctx.Err() != nil {
			return "", contracts.GeneratedBy{}, nil, errTotalRuntimeLimitExceeded
		}
		if !execution.Success {
			return "", contracts.GeneratedBy{}, &execution, nil
		}
		return execution.Stdout, generatedBy, nil, nil
	default:
		return "", contracts.GeneratedBy{}, nil, NewResponseError(
			contracts.ErrorTypeInternalServerError,
			map[string]any{"message": "Unknown case provider type: " + string(p.Type)},
		)
	}
}

func (s stresser) runStressLoop(
	ctx context.Context,
	iterations int,
	startTime time.Time,
	totalRuntimeLimitSeconds int,
	targetCode compiledProgram,
	correctCode compiledProgram,
	checkerCode *compiledProgram,
	caseProviders []compiledCaseProvider,
	progress func(contracts.StressProgress),
) (*stressAccumulator, error) {
	oneShotQueue := []compiledCaseProvider{}
	generators := []compiledCaseProvider{}
	for _, provider := range caseProviders {
		if provider.Type == contracts.CaseProviderGenerator {
			generators = append(generators, provider)
		} else {
			oneShotQueue = append(oneShotQueue, provider)
		}
	}
	generatorWeights := make([]float64, len(generators))
	for i := range generatorWeights {
		generatorWeights[i] = 1.0
	}

	random := s.newRandom()
	collected := newStressAccumulator(checkerCode != nil)
	generatorExecutionErrorCount := 0
	var lastGeneratorExecutionError error
	wallTimeLimit := time.Duration(totalRuntimeLimitSeconds) * time.Second
	progress(contracts.StressProgress{Stage: contracts.StressProgressStageRunning, CompletedIterations: new(0)})

	for iteration := range iterations {
		if ctx.Err() != nil || time.Since(startTime) >= wallTimeLimit {
			slog.Info("stress_loop_exit", "reason", "wall_time_limit", "iteration", iteration, "max_wall_time_seconds", totalRuntimeLimitSeconds)
			break
		}
		if iteration > 0 && iteration%10 == 0 && len(collected.correctCases) < iteration/10 {
			slog.Info("stress_loop_exit", "reason", "correct_rate_too_low", "iteration", iteration, "correct_cases", len(collected.correctCases))
			break
		}
		if generatorExecutionErrorCount >= maxGeneratorExecutionErrors {
			return nil, lastGeneratorExecutionError
		}

		selectedGeneratorIndex := -1
		var provider compiledCaseProvider
		if len(oneShotQueue) > 0 {
			provider = oneShotQueue[0]
			oneShotQueue = oneShotQueue[1:]
		} else if len(generators) > 0 {
			selectedGeneratorIndex = weightedChoice(random, generatorWeights)
			provider = generators[selectedGeneratorIndex]
		} else {
			break
		}

		randomSeed := random.Intn(1_000_000_000)
		iterationResult, err := s.stressTestIteration(ctx, targetCode, correctCode, checkerCode, provider, randomSeed)
		if err != nil {
			if errors.Is(err, errTotalRuntimeLimitExceeded) {
				slog.Info("stress_loop_exit", "reason", "wall_time_limit", "iteration", iteration, "max_wall_time_seconds", totalRuntimeLimitSeconds)
				break
			}
			if responseErr, ok := err.(*ResponseError); ok && responseErr.errorType == contracts.ErrorTypeGeneratorExecutionFailed {
				slog.Warn("generator_execution_failed", "iteration", iteration, "error_type", responseErr.errorType)
				generatorExecutionErrorCount++
				lastGeneratorExecutionError = err
				if selectedGeneratorIndex >= 0 {
					generatorWeights[selectedGeneratorIndex] *= 0.1
				}
				progress(contracts.StressProgress{Stage: contracts.StressProgressStageRunning, CompletedIterations: new(iteration + 1)})
				continue
			}
			return nil, err
		}

		verdict := iterationResult.TargetRun.Verdict
		collected.add(iterationResult)

		if selectedGeneratorIndex >= 0 {
			cur := generatorWeights[selectedGeneratorIndex]
			if verdict == contracts.VerdictAccepted {
				if 0.98*cur > 0.5 {
					generatorWeights[selectedGeneratorIndex] = 0.98 * cur
				} else {
					generatorWeights[selectedGeneratorIndex] = 0.5
				}
			} else {
				if 1.1*cur < 2.0 {
					generatorWeights[selectedGeneratorIndex] = 1.1 * cur
				} else {
					generatorWeights[selectedGeneratorIndex] = 2.0
				}
			}
		}
		progress(contracts.StressProgress{Stage: contracts.StressProgressStageRunning, CompletedIterations: new(iteration + 1)})
	}

	return collected, nil
}

type caseSortKey struct {
	score     int
	firstLine []int
	order     int
}

func (k caseSortKey) less(other caseSortKey) bool {
	if k.score != other.score {
		return k.score < other.score
	}
	if cmp := slices.Compare(k.firstLine, other.firstLine); cmp != 0 {
		return cmp < 0
	}
	return k.order < other.order
}

func caseScore(item stressIteration) int {
	return len(item.Testcase) + strings.Count(item.TargetRun.TargetOutput, "\n") + strings.Count(item.CorrectOutput, "\n")
}

type rankedCase[T any] struct {
	key   caseSortKey
	value T
}

type topCaseCollector[T any] struct {
	limit   int
	count   int
	seen    map[[sha256.Size]byte]struct{}
	entries []rankedCase[T]
}

func newTopCaseCollector[T any](limit int) *topCaseCollector[T] {
	return &topCaseCollector[T]{
		limit:   limit,
		seen:    make(map[[sha256.Size]byte]struct{}),
		entries: make([]rankedCase[T], 0, limit),
	}
}

func (c *topCaseCollector[T]) add(item stressIteration, build func(stressIteration) T) {
	c.count++
	hash := sha256.Sum256([]byte(item.Testcase))
	if _, exists := c.seen[hash]; exists {
		return
	}
	c.seen[hash] = struct{}{}

	score := caseScore(item)
	if len(c.entries) == c.limit && score > c.entries[len(c.entries)-1].key.score {
		return
	}
	key := caseSortKey{
		score:     score,
		firstLine: intInFirstLine(firstNRunes(item.Testcase, 100)),
		order:     len(c.seen),
	}
	if len(c.entries) == c.limit && !key.less(c.entries[len(c.entries)-1].key) {
		return
	}

	entry := rankedCase[T]{
		key:   key,
		value: build(item),
	}
	insertAt := len(c.entries)
	for insertAt > 0 && entry.key.less(c.entries[insertAt-1].key) {
		insertAt--
	}
	if len(c.entries) < c.limit {
		c.entries = append(c.entries, rankedCase[T]{})
	}
	copy(c.entries[insertAt+1:], c.entries[insertAt:])
	c.entries[insertAt] = entry
}

func (c *topCaseCollector[T]) values() []T {
	out := make([]T, 0, len(c.entries))
	for _, entry := range c.entries {
		out = append(out, entry.value)
	}
	return out
}

type stressAccumulator struct {
	useChecker           bool
	wrongCases           *topCaseCollector[contracts.Counterexample]
	executionFailedCases *topCaseCollector[contracts.ExecutionFailedCase]
	correctCases         []contracts.CorrectCase
}

func newStressAccumulator(useChecker bool) *stressAccumulator {
	return &stressAccumulator{
		useChecker:           useChecker,
		wrongCases:           newTopCaseCollector[contracts.Counterexample](caseLimitInResponse),
		executionFailedCases: newTopCaseCollector[contracts.ExecutionFailedCase](caseLimitInResponse),
		correctCases:         []contracts.CorrectCase{},
	}
}

func (a *stressAccumulator) add(item stressIteration) {
	switch item.TargetRun.Verdict {
	case contracts.VerdictAccepted:
		a.correctCases = append(a.correctCases, contracts.CorrectCase{GeneratedBy: item.GeneratedBy})
	case contracts.VerdictWrongAnswer:
		a.wrongCases.add(item, func(it stressIteration) contracts.Counterexample {
			return buildCounterexample(it, a.useChecker)
		})
	default:
		a.executionFailedCases.add(item, buildExecutionFailedCase)
	}
}

func buildCounterexample(item stressIteration, useChecker bool) contracts.Counterexample {
	targetOutput := util.CleanStdout(item.TargetRun.TargetOutput, "no")
	correctOutput := util.CleanStdout(item.CorrectOutput, "no")
	if !useChecker && util.CompareOutput(targetOutput, correctOutput) {
		targetOutput = strings.TrimRight(item.TargetRun.TargetOutput, "\n\r\t ")
		correctOutput = strings.TrimRight(item.CorrectOutput, "\n\r\t ")
	}
	counterexample := contracts.Counterexample{
		Testcase:      detachedTextWithMetadata(item.Testcase, 1000, 40),
		GeneratedBy:   item.GeneratedBy,
		TargetOutput:  detachedTextWithMetadata(targetOutput, 1000, 40),
		CorrectOutput: detachedTextWithMetadata(correctOutput, 1000, 40),
		Verdict:       new(item.TargetRun.Verdict),
		Stderr:        textWithMetadataPtr(item.TargetRun.Stderr),
	}
	if useChecker {
		counterexample.CheckerOutput = stdoutTextWithMetadataPtr(item.TargetRun.CheckerOutput)
	}
	return counterexample
}

func buildExecutionFailedCase(item stressIteration) contracts.ExecutionFailedCase {
	return contracts.ExecutionFailedCase{
		Testcase:      detachedTextWithMetadata(item.Testcase, 1000, 40),
		GeneratedBy:   item.GeneratedBy,
		CorrectOutput: stdoutTextWithMetadata(item.CorrectOutput),
		Reason:        item.TargetRun.Verdict,
		Stderr:        textWithMetadataPtr(item.TargetRun.Stderr),
		TimeSeconds:   item.TargetRun.Time,
	}
}

func buildStressResponse(collected *stressAccumulator) contracts.StressResult {
	wrongCount := collected.wrongCases.count
	failedCount := collected.executionFailedCases.count
	correctCount := len(collected.correctCases)

	return contracts.StressResult{
		Error:                     false,
		WrongCases:                collected.wrongCases.values(),
		ExecutionFailedCases:      collected.executionFailedCases.values(),
		CorrectCases:              collected.correctCases,
		TotalCases:                wrongCount + failedCount + correctCount,
		WrongCasesCount:           wrongCount,
		ExecutionFailedCasesCount: failedCount,
		CorrectCasesCount:         correctCount,
	}
}

func weightedChoice(random *rand.Rand, weights []float64) int {
	total := 0.0
	for _, weight := range weights {
		total += weight
	}
	target := random.Float64() * total
	running := 0.0
	for i, weight := range weights {
		running += weight
		if target <= running {
			return i
		}
	}
	return len(weights) - 1
}

func detachedTextWithMetadata(s string, maxLength int, maxLine int) contracts.TextWithMetadata {
	value := textWithMetadata(s, maxLength, maxLine)
	value.Text = strings.Clone(value.Text)
	return value
}

func textWithMetadataPtr(s string) *contracts.TextWithMetadata {
	if s == "" {
		return nil
	}
	value := detachedTextWithMetadata(s, 1000, 40)
	return &value
}

func stdoutTextWithMetadata(s string) contracts.TextWithMetadata {
	return detachedTextWithMetadata(util.CleanStdout(s, "no"), 1000, 40)
}

func stdoutTextWithMetadataPtr(s string) *contracts.TextWithMetadata {
	cleaned := util.CleanStdout(s, "no")
	if cleaned == "" {
		return nil
	}
	value := detachedTextWithMetadata(cleaned, 1000, 40)
	return &value
}

func itoa(value int) string {
	return fmt.Sprintf("%d", value)
}
