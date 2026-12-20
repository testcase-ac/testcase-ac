package main

import (
	"slices"
	"strings"

	"github.com/testcase-ac/testcase-ac/backend/internal/loader"
)

type CodeFile = loader.CodeFile
type TestcaseFile = loader.TestcaseFile
type Problem = loader.Problem
type TypeMetadata = loader.TypeMetadata
type TypeMetadataSegment = loader.TypeMetadataSegment
type TypeMetadataSegmentLabel = loader.TypeMetadataSegmentLabel

type indexedProblem struct {
	summary  ProblemSummary
	haystack string
}

func BuildCatalog(testcaseRoot string, authorByRelPath map[string]string) (map[[2]string]Problem, error) {
	return loader.BuildCatalog(testcaseRoot, authorByRelPath)
}

func BuildTypeMetadata(testcaseRoot string) (map[string]TypeMetadata, error) {
	return loader.BuildTypeMetadata(testcaseRoot)
}

func buildProblemIndex(catalog map[[2]string]Problem, typeMetadata map[string]TypeMetadata) ([]indexedProblem, []ProblemTypeSummary) {
	entries := make([]indexedProblem, 0, len(catalog))
	counts := make(map[string]int)
	runnableCounts := make(map[string]int)

	for _, problem := range catalog {
		entries = append(entries, indexedProblem{
			summary: ProblemSummary{
				ProblemType:  problem.ProblemType,
				ExternalID:   problem.ExternalID,
				Title:        nilIfEmpty(problem.Title),
				Runnable:     problem.Runnable,
				HasGenerator: len(problem.Generators) > 0,
				OutputOnly:   problem.OutputOnly,
			},
			haystack: strings.ToLower(problem.ProblemType + "/" + problem.ExternalID + " " + problem.Title),
		})
		counts[problem.ProblemType]++
		if problem.Runnable {
			runnableCounts[problem.ProblemType]++
		}
	}

	slices.SortFunc(entries, func(a, b indexedProblem) int {
		if a.summary.ProblemType != b.summary.ProblemType {
			return strings.Compare(a.summary.ProblemType, b.summary.ProblemType)
		}
		return loader.CompareExternalID(a.summary.ExternalID, b.summary.ExternalID)
	})

	types := make([]ProblemTypeSummary, 0, len(counts))
	for problemType, total := range counts {
		types = append(types, ProblemTypeSummary{
			ProblemType: problemType,
			Label:       nilIfEmpty(typeMetadata[problemType].Label),
			Total:       total,
			Runnable:    runnableCounts[problemType],
		})
	}
	slices.SortFunc(types, func(a, b ProblemTypeSummary) int {
		aLabel := a.ProblemType
		if a.Label != nil {
			aLabel = *a.Label
		}
		bLabel := b.ProblemType
		if b.Label != nil {
			bLabel = *b.Label
		}
		if compared := strings.Compare(aLabel, bLabel); compared != 0 {
			return compared
		}
		return strings.Compare(a.ProblemType, b.ProblemType)
	})

	return entries, types
}
