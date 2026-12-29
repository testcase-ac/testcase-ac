package main

import (
	"slices"
	"sort"
	"strings"
	"unicode"

	"github.com/testcase-ac/testcase-ac/backend/internal/loader"
)

type CodeFile = loader.CodeFile
type TestcaseFile = loader.TestcaseFile
type Problem = loader.Problem
type TypeMetadata = loader.TypeMetadata
type TypeMetadataSegment = loader.TypeMetadataSegment
type TypeMetadataSegmentLabel = loader.TypeMetadataSegmentLabel
type UnsupportedProblems = loader.UnsupportedProblems

type indexedProblem struct {
	summary      ProblemSummary
	haystack     string
	idSpaced     string
	idSegments   []string
	title        string
	titleCompact string
	titleWords   []string
	titleAlnum   string
}

func BuildCatalog(testcaseRoot string, authorByRelPath map[string]string) (map[[2]string]Problem, error) {
	return loader.BuildCatalog(testcaseRoot, authorByRelPath)
}

func BuildTypeMetadata(testcaseRoot string) (map[string]TypeMetadata, error) {
	return loader.BuildTypeMetadata(testcaseRoot)
}

func BuildUnsupportedProblems(testcaseRoot string) (map[string]*UnsupportedProblems, error) {
	return loader.BuildUnsupportedProblems(testcaseRoot)
}

func buildProblemIndex(catalog map[[2]string]Problem, typeMetadata map[string]TypeMetadata) ([]indexedProblem, []ProblemTypeSummary) {
	entries := make([]indexedProblem, 0, len(catalog))
	counts := make(map[string]int)
	runnableCounts := make(map[string]int)

	for _, problem := range catalog {
		lowerType := strings.ToLower(problem.ProblemType)
		lowerID := strings.ToLower(problem.ExternalID)
		lowerTitle := strings.ToLower(problem.Title)
		id := lowerType + "/" + lowerID
		titleWords := alnumTokens(lowerTitle)
		entries = append(entries, indexedProblem{
			summary: ProblemSummary{
				ProblemType:  problem.ProblemType,
				ExternalID:   problem.ExternalID,
				Title:        nilIfEmpty(problem.Title),
				Runnable:     problem.Runnable,
				HasGenerator: len(problem.Generators) > 0,
				OutputOnly:   problem.OutputOnly,
			},
			haystack:     id + " " + lowerTitle,
			idSpaced:     strings.ReplaceAll(id, "/", " "),
			idSegments:   strings.Split(id, "/"),
			title:        lowerTitle,
			titleCompact: stripSpaces(lowerTitle),
			titleWords:   titleWords,
			titleAlnum:   strings.Join(titleWords, ""),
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

// searchProblems filters pre-sorted catalog entries by problemTypeFilter and query.
// Caller must pass query already trimmed and lowercased.
func searchProblems(entries []indexedProblem, problemTypeFilter, query string, start, limit int) ([]ProblemSummary, int, int) {
	scoped := entriesForProblemType(entries, problemTypeFilter)
	if len(scoped) == 0 {
		return []ProblemSummary{}, 0, 0
	}

	collect := func(match func(*indexedProblem) bool) ([]ProblemSummary, int, int) {
		var page []ProblemSummary
		total := 0
		runnableTotal := 0
		for i := range scoped {
			entry := &scoped[i]
			if match != nil && !match(entry) {
				continue
			}
			if total >= start && len(page) < limit {
				if page == nil {
					page = make([]ProblemSummary, 0, min(limit, len(scoped)-i))
				}
				page = append(page, entry.summary)
			}
			total++
			if entry.summary.Runnable {
				runnableTotal++
			}
		}
		if page == nil {
			page = []ProblemSummary{}
		}
		return page, total, runnableTotal
	}

	if query == "" {
		return collect(nil)
	}

	runPass := func(tokens []string) ([]ProblemSummary, int, int) {
		if len(tokens) == 0 {
			return []ProblemSummary{}, 0, 0
		}
		collapsed := strings.Join(tokens, " ")
		compact := strings.Join(tokens, "")
		multi := len(tokens) > 1
		compactAlnum := isAlnum(compact)
		// Guard word-gluing against short ASCII queries (e.g. "dp", "a b", "sha")
		// that would otherwise match across word or punctuation boundaries.
		useCompact := !compactAlnum || allowAlnumGlue(compact)

		page, total, runnableTotal := collect(func(e *indexedProblem) bool {
			if strings.Contains(e.haystack, collapsed) || (multi && strings.Contains(e.idSpaced, collapsed)) {
				return true
			}
			if !useCompact {
				return false
			}
			if compactAlnum {
				return strings.Contains(e.titleAlnum, compact)
			}
			return strings.Contains(e.titleCompact, compact)
		})
		if total > 0 {
			return page, total, runnableTotal
		}

		if multi {
			matchers := buildTokenMatchers(tokens)
			// Prefer title-only matches so numeric title qualifiers (e.g. "a+b 9")
			// do not pick up unrelated problem IDs.
			page, total, runnableTotal = collect(func(e *indexedProblem) bool {
				return allTokenMatchersMatch(matchers, e, false)
			})
			if total > 0 {
				return page, total, runnableTotal
			}
			// Cross-field fallback: ID tokens must match the full ID or an exact '/'
			// segment so title qualifiers like "별찍기 99" do not match "10993".
			page, total, runnableTotal = collect(func(e *indexedProblem) bool {
				return allTokenMatchersMatch(matchers, e, true)
			})
			if total > 0 {
				return page, total, runnableTotal
			}
		}

		return []ProblemSummary{}, 0, 0
	}

	tokens := strings.Fields(query)
	page, total, runnableTotal := runPass(tokens)
	if total == 0 {
		// Retry once after trimming stray leading/trailing punctuation per token
		// (e.g. "2164\" -> "2164") while keeping interior operators/paths intact.
		if trimmed, ok := trimOuterPunctuation(tokens); ok {
			page, total, runnableTotal = runPass(trimmed)
		}
	}
	return page, total, runnableTotal
}

type tokenMatchMode uint8

const (
	tokenMatchCompact tokenMatchMode = iota
	tokenMatchTitleWord
	tokenMatchTitleRaw
	tokenMatchTitleAlnum
)

type tokenMatcher struct {
	token string
	mode  tokenMatchMode
}

func buildTokenMatchers(tokens []string) []tokenMatcher {
	tokens = collapseSpacedOperators(tokens)
	matchers := make([]tokenMatcher, len(tokens))
	for i, token := range tokens {
		mode := tokenMatchCompact
		if isAlnum(token) {
			switch {
			case len(token) == 1:
				// Single ASCII letter/digit must match a whole word so queries
				// like "x y" or "boj a" do not match arbitrary substrings.
				mode = tokenMatchTitleWord
			case allowAlnumGlue(token):
				mode = tokenMatchTitleAlnum
			default:
				mode = tokenMatchTitleRaw
			}
		}
		matchers[i] = tokenMatcher{token: token, mode: mode}
	}
	return matchers
}

// collapseSpacedOperators merges spaced binary operators like ["a", "-", "b", "3"]
// into ["a-b", "3"] so fallback token matching preserves operator/operand adjacency.
func collapseSpacedOperators(tokens []string) []string {
	out := make([]string, 0, len(tokens))
	for i := 0; i < len(tokens); i++ {
		if len(out) > 0 && i+1 < len(tokens) && isSpacedBinaryOp(out[len(out)-1], tokens[i], tokens[i+1]) {
			out[len(out)-1] += tokens[i] + tokens[i+1]
			i++
			continue
		}
		out = append(out, tokens[i])
	}
	return out
}

func isSpacedBinaryOp(left, op, right string) bool {
	if len(op) != 1 {
		return false
	}
	switch op[0] {
	case '+', '/', '*', '%', '^', '=':
		return isAlnum(left) && isAlnum(right)
	case '-':
		// Only bind '-' between single-char ASCII operands (e.g. "a - b"),
		// leaving title separators like "별 - 11" separate.
		return len(left) == 1 && len(right) == 1 && isAlnum(left) && isAlnum(right)
	default:
		return false
	}
}

func (m tokenMatcher) matchesTitle(e *indexedProblem) bool {
	switch m.mode {
	case tokenMatchTitleWord:
		return slices.Contains(e.titleWords, m.token)
	case tokenMatchTitleAlnum:
		return strings.Contains(e.titleAlnum, m.token)
	case tokenMatchTitleRaw:
		return strings.Contains(e.title, m.token)
	default:
		return strings.Contains(e.titleCompact, m.token)
	}
}

func allTokenMatchersMatch(matchers []tokenMatcher, e *indexedProblem, allowID bool) bool {
	segPos := 0
	for _, m := range matchers {
		if m.matchesTitle(e) {
			continue
		}
		if allowID {
			if nextPos, ok := matchIDSegments(e.idSegments, segPos, m.token); ok {
				segPos = nextPos
				continue
			}
		}
		return false
	}
	return true
}

// matchIDSegments matches token (a single segment or slash-separated consecutive
// segments) as an ordered subsequence starting at segPos, consuming matched segments.
func matchIDSegments(idSegments []string, segPos int, token string) (int, bool) {
	if !strings.Contains(token, "/") {
		if idx := slices.Index(idSegments[segPos:], token); idx >= 0 {
			return segPos + idx + 1, true
		}
		return segPos, false
	}
	parts := strings.Split(token, "/")
	for i := segPos; i+len(parts) <= len(idSegments); i++ {
		if slices.Equal(idSegments[i:i+len(parts)], parts) {
			return i + len(parts), true
		}
	}
	return segPos, false
}

// entriesForProblemType relies on entries being sorted by ProblemType in buildProblemIndex.
func entriesForProblemType(entries []indexedProblem, problemType string) []indexedProblem {
	if problemType == "" {
		return entries
	}
	start, found := slices.BinarySearchFunc(entries, problemType, func(e indexedProblem, target string) int {
		return strings.Compare(e.summary.ProblemType, target)
	})
	if !found {
		return nil
	}
	rest := entries[start:]
	endOffset := sort.Search(len(rest), func(i int) bool {
		return rest[i].summary.ProblemType > problemType
	})
	return rest[:endOffset]
}

func stripSpaces(value string) string {
	return strings.Join(strings.Fields(value), "")
}

func isNotAlnum(r rune) bool {
	return !unicode.IsLetter(r) && !unicode.IsDigit(r)
}

func isAlnum(value string) bool {
	if value == "" {
		return false
	}
	for _, r := range value {
		if isNotAlnum(r) {
			return false
		}
	}
	return true
}

func hasNonASCII(value string) bool {
	for i := range len(value) {
		if value[i] >= 0x80 {
			return true
		}
	}
	return false
}

func allowAlnumGlue(value string) bool {
	return len(value) >= 4 || hasNonASCII(value)
}

func alnumTokens(value string) []string {
	return strings.FieldsFunc(value, isNotAlnum)
}

func trimOuterPunctuation(tokens []string) ([]string, bool) {
	// Drop leading/trailing standalone punctuation tokens (e.g. "2164 \", "별찍기 ?")
	// while keeping interior operators/separators (e.g. "a + b", "별 찍기 - 1\").
	lo, hi := 0, len(tokens)
	for lo < hi && strings.TrimFunc(tokens[lo], isNotAlnum) == "" {
		lo++
	}
	for hi > lo && strings.TrimFunc(tokens[hi-1], isNotAlnum) == "" {
		hi--
	}
	if lo == hi {
		return nil, false
	}

	changed := lo > 0 || hi < len(tokens)
	core := tokens[lo:hi]
	trimmed := make([]string, 0, len(core))
	for i, token := range core {
		clean := strings.TrimFunc(token, isNotAlnum)
		if clean == "" {
			trimmed = append(trimmed, token)
			continue
		}
		tokenTrimmed := clean != token || (i == 0 && lo > 0) || (i == len(core)-1 && hi < len(tokens))
		if tokenTrimmed {
			changed = true
			// Avoid degrading symbol queries like "c#", "c #", "1\", or "1 \"
			// into a single ASCII letter or bare single digit.
			if len(clean) == 1 {
				if (clean[0] >= 'a' && clean[0] <= 'z') || len(core) == 1 {
					return nil, false
				}
			}
		}
		trimmed = append(trimmed, clean)
	}
	if !changed {
		return nil, false
	}
	return trimmed, true
}
