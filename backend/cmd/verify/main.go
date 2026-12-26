package main

import (
	"cmp"
	"context"
	"encoding/json"
	"flag"
	"fmt"
	"maps"
	"os"
	"path/filepath"
	"slices"
	"strings"

	"github.com/testcase-ac/testcase-ac/backend/internal/loader"
	"github.com/testcase-ac/testcase-ac/backend/internal/verify"
)

func main() {
	problemPath := flag.String("problem", "", "path to testcase/<type>/<id> problem directory")
	jsonOutput := flag.Bool("json", false, "print JSON report")
	validateInputs := flag.Bool("validate-inputs", false, "run case providers and validate produced inputs without output judging")
	sanitize := flag.Bool("sanitize", false, "compile and run C/C++ code with ASan, UBSan, and libstdc++ assertions")
	flag.Parse()

	problemPaths := flag.Args()
	if strings.TrimSpace(*problemPath) != "" {
		problemPaths = append([]string{*problemPath}, problemPaths...)
	}
	if len(problemPaths) == 0 {
		fmt.Fprintln(os.Stderr, "--problem or at least one problem path argument is required")
		os.Exit(2)
	}

	reports := make([]verify.VerifyReport, 0, len(problemPaths))
	exitCode := 0
	for _, path := range problemPaths {
		report := verifyProblem(path, verifyOptions(*validateInputs, *sanitize))
		if report.HasErrorFinding {
			exitCode = 1
		}
		reports = append(reports, report)
	}

	writeReports(reports, *jsonOutput)
	os.Exit(exitCode)
}

func verifyOptions(validateInputs, sanitize bool) verify.VerifyOptions {
	options := verify.VerifyOptions{Sanitize: sanitize}
	if validateInputs {
		options.Mode = verify.VerifyModeValidateInputs
	}
	return options
}

func verifyProblem(problemPath string, options verify.VerifyOptions) verify.VerifyReport {
	testcaseRoot, problemType, externalID, hasIdentity := loader.ResolveProblemIdentity(problemPath)
	cleaned := filepath.Clean(problemPath)
	typePath := filepath.Dir(cleaned)
	if hasIdentity {
		typePath = filepath.Join(testcaseRoot, problemType)
	} else {
		problemType = filepath.Base(typePath)
		externalID = filepath.Base(cleaned)
	}

	registry, err := loader.LoadUnsupportedProblems(typePath)
	if err != nil {
		report := verify.VerifyReport{
			ProblemPath: problemPath,
			ProblemType: problemType,
			ExternalID:  externalID,
		}
		report.AddFinding(verify.SeverityError, verify.StageStatic, "", nil, fmt.Sprintf("load unsupported problems: %v", err), "", "")
		return report
	}
	if unsupportedReasons := registry.Reasons(externalID); len(unsupportedReasons) > 0 {
		reasons := make([]string, 0, len(unsupportedReasons))
		for _, reason := range unsupportedReasons {
			reasons = append(reasons, string(reason))
		}
		report := verify.VerifyReport{
			ProblemPath: problemPath,
			ProblemType: problemType,
			ExternalID:  externalID,
		}
		report.AddFinding(
			verify.SeverityError,
			verify.StageStatic,
			"",
			nil,
			fmt.Sprintf("problem %s/%s is listed as unsupported (%s)", problemType, externalID, strings.Join(reasons, ", ")),
			"",
			"",
		)
		return report
	}

	loadOptions := loader.Options{AllowUnknownFiles: true}
	if hasIdentity {
		loadOptions.ProblemType = problemType
		loadOptions.ExternalID = externalID
	}
	problem, err := loader.LoadProblem(problemPath, loadOptions)
	if err != nil {
		report := verify.VerifyReport{
			ProblemPath: problemPath,
			ProblemType: problemType,
			ExternalID:  externalID,
		}
		report.AddFinding(verify.SeverityError, verify.StageStatic, "", nil, fmt.Sprintf("load problem: %v", err), "", "")
		return report
	}

	report := verify.VerifyProblemWithOptions(context.Background(), problem, options)
	report.ProblemPath = problemPath
	return report
}

func writeReports(reports []verify.VerifyReport, jsonOutput bool) {
	if jsonOutput {
		encoder := json.NewEncoder(os.Stdout)
		encoder.SetIndent("", "  ")
		var payload any = reports
		if len(reports) == 1 {
			payload = reports[0]
		}
		if err := encoder.Encode(payload); err != nil {
			fmt.Fprintf(os.Stderr, "encode report: %v\n", err)
			os.Exit(1)
		}
		return
	}
	for i, report := range reports {
		if i > 0 {
			fmt.Println()
		}
		printTextReport(report)
	}
}

func printTextReport(report verify.VerifyReport) {
	if report.ProblemPath != "" {
		fmt.Printf("Path: %s\n", report.ProblemPath)
	}
	fmt.Printf("Problem: %s/%s\n", report.ProblemType, report.ExternalID)
	fmt.Printf("Status: %s\n", reportStatus(report))
	fmt.Printf("Sampled cases: %d\n", report.SampledCasesCount)
	fmt.Printf("Runtime: %.3fs\n", report.RuntimeSeconds)
	printSlowestTimings(report.ReferenceTimings)
	if len(report.Findings) == 0 {
		fmt.Println("Findings: none")
		return
	}
	fmt.Println("Findings:")
	for _, finding := range report.Findings {
		location := findingLocation(finding)
		fmt.Printf("- [%s] %s %s: %s\n", finding.Severity, finding.Stage, location, finding.Message)
		if finding.Stderr != "" {
			fmt.Printf("  stderr: %s\n", oneLine(finding.Stderr))
		}
		if finding.Stdout != "" {
			fmt.Printf("  stdout: %s\n", oneLine(finding.Stdout))
		}
	}
}

func printSlowestTimings(timings []verify.ReferenceTiming) {
	bySource := make(map[string][]verify.ReferenceTiming)
	for _, timing := range timings {
		bySource[timing.ReferenceFilename] = append(bySource[timing.ReferenceFilename], timing)
	}
	for _, source := range slices.Sorted(maps.Keys(bySource)) {
		cases := bySource[source]
		slices.SortStableFunc(cases, func(a, b verify.ReferenceTiming) int {
			return cmp.Compare(b.RuntimeSeconds, a.RuntimeSeconds)
		})
		fmt.Printf("Slowest cases for %s:\n", source)
		for _, timing := range cases[:min(3, len(cases))] {
			fmt.Printf("  %s", timing.InputFilename)
			if timing.Seed != nil {
				fmt.Printf(" seed=%d", *timing.Seed)
			}
			fmt.Printf(" %.3fs / %.3fs\n", timing.RuntimeSeconds, timing.TimeLimitSeconds)
		}
	}
}

func findingLocation(finding verify.Finding) string {
	parts := []string{}
	if finding.Filename != "" {
		parts = append(parts, finding.Filename)
	}
	if finding.InputFilename != "" {
		parts = append(parts, "input="+finding.InputFilename)
	}
	if finding.Seed != nil {
		parts = append(parts, fmt.Sprintf("seed=%d", *finding.Seed))
	}
	if len(parts) == 0 {
		return "(problem)"
	}
	return strings.Join(parts, " ")
}

func reportStatus(report verify.VerifyReport) string {
	if report.HasErrorFinding {
		return "failed"
	}
	return "ok"
}

func oneLine(value string) string {
	value = strings.ReplaceAll(strings.TrimSpace(value), "\n", `\n`)
	if len(value) > 300 {
		return value[:300] + "...(truncated)"
	}
	return value
}
