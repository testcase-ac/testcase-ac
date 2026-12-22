package main

import (
	"encoding/json"
	"fmt"
	"log/slog"
	"os"
	"path/filepath"
	"strconv"
	"strings"
	"syscall"
	"unicode/utf8"

	"github.com/testcase-ac/testcase-ac/backend/contracts"
)

const diskCleanupThresholdPercent = 60.0

type ResponseError struct {
	errorType contracts.ErrorType
	details   map[string]any
}

func NewResponseError(errorType contracts.ErrorType, details map[string]any) *ResponseError {
	if details == nil {
		details = map[string]any{}
	}
	return &ResponseError{errorType: errorType, details: details}
}

func (e *ResponseError) Error() string {
	payload, _ := json.Marshal(e.details)
	return fmt.Sprintf("%s: %s", e.errorType, string(payload))
}

func (e *ResponseError) ToResponse(requestID string) contracts.StressResult {
	return contracts.StressResult{
		RequestID: requestID,
		Error:     true,
		ErrorType: e.errorType,
		Message:   truncateTestcase(mustJSON(e.details), 4000, 40),
	}
}

func intInFirstLine(s string) []int {
	if s == "" {
		return nil
	}
	if newline := strings.IndexByte(s, '\n'); newline >= 0 {
		s = s[:newline]
	}
	out := []int{}
	for field := range strings.FieldsSeq(s) {
		if n, err := strconv.Atoi(field); err == nil {
			out = append(out, n)
		}
	}
	return out
}

func truncateTestcase(testcase string, maxLength int, maxLine int) string {
	rawLineCount := strings.Count(testcase, "\n") + 1
	totalRunes := utf8.RuneCountInString(testcase)
	lineTruncated := rawLineCount > maxLine
	charTruncated := totalRunes > maxLength
	if !lineTruncated && !charTruncated {
		return testcase
	}

	_, _, cutByte := findTruncationPoint(testcase, lineTruncated, maxLine, charTruncated, maxLength)
	testcaseLen := totalRunes
	lineLen := rawLineCount
	if strings.HasSuffix(testcase, "\n") {
		testcaseLen--
		lineLen--
	}
	return fmt.Sprintf("%s(...truncated, total %d characters, %d lines)", testcase[:cutByte], testcaseLen, lineLen)
}

func textWithMetadata(s string, maxLength int, maxLine int) contracts.TextWithMetadata {
	totalLength := utf8.RuneCountInString(s)
	totalLines := countOutputLines(s)
	metadata := contracts.OutputTextMetadata{
		CharacterCount: totalLength,
		LineCount:      totalLines,
	}

	needLineCut := maxLine >= 0 && totalLines > maxLine
	needCharCut := maxLength >= 0 && totalLength > maxLength
	if !needLineCut && !needCharCut {
		return contracts.TextWithMetadata{Text: strings.Clone(s), Metadata: metadata}
	}

	byLine, truncatedAt, cutByte := findTruncationPoint(s, needLineCut, maxLine, needCharCut, maxLength)
	truncatedBy := contracts.TruncationKindCharacter
	truncatedAtLine := (*int)(nil)
	if byLine {
		truncatedBy = contracts.TruncationKindLine
		truncatedAtLine = new(maxLine)
	}
	metadata.Truncated = true
	metadata.TruncatedBy = new(truncatedBy)
	metadata.TruncatedAtCharacter = new(truncatedAt)
	metadata.TruncatedAtLine = truncatedAtLine

	return contracts.TextWithMetadata{
		Text:     strings.Clone(s[:cutByte]),
		Metadata: metadata,
	}
}

func countOutputLines(s string) int {
	if s == "" {
		return 0
	}
	lineCount := strings.Count(s, "\n")
	if !strings.HasSuffix(s, "\n") {
		lineCount++
	}
	return lineCount
}

// findTruncationPoint scans s once to locate the earliest cut required by line
// or character limits. Callers must only set needLineCut when s contains at
// least maxLine newlines (or maxLine <= 0) and needCharCut when s has more than
// maxLength runes. On ties (lineCut == charCut), line truncation wins.
func findTruncationPoint(s string, needLineCut bool, maxLine int, needCharCut bool, maxLength int) (byLine bool, runeOffset int, byteOffset int) {
	if needLineCut && maxLine <= 0 {
		return true, 0, 0
	}
	if needCharCut && maxLength < 0 {
		return false, 0, 0
	}
	newlines := 0
	runeIdx := 0
	for i, r := range s {
		if r == '\n' {
			newlines++
			if needLineCut && newlines == maxLine {
				return true, runeIdx, i
			}
		}
		if needCharCut && runeIdx == maxLength {
			return false, runeIdx, i
		}
		runeIdx++
	}
	return false, runeIdx, len(s)
}

func checkAndCleanTmp() error {
	var stat syscall.Statfs_t
	if err := syscall.Statfs("/tmp", &stat); err != nil {
		return err
	}
	total := float64(stat.Blocks) * float64(stat.Bsize)
	available := float64(stat.Bavail) * float64(stat.Bsize)
	used := total - available
	usagePercent := (used / total) * 100
	if usagePercent <= diskCleanupThresholdPercent {
		slog.Info("tmp_disk_usage", "usage_percent", usagePercent)
		return nil
	}

	slog.Warn("tmp_disk_cleanup_start", "usage_percent", usagePercent, "threshold_percent", diskCleanupThresholdPercent)
	entries, err := os.ReadDir("/tmp")
	if err != nil {
		return err
	}
	for _, entry := range entries {
		path := filepath.Join("/tmp", entry.Name())
		if err := os.RemoveAll(path); err != nil {
			slog.Warn("tmp_remove_failed", "path", path, "err", err)
		}
	}
	var after syscall.Statfs_t
	if err := syscall.Statfs("/tmp", &after); err == nil {
		usedAfter := (float64(after.Blocks) - float64(after.Bavail)) * float64(after.Bsize)
		freedMB := (used - usedAfter) / (1024 * 1024)
		slog.Info("tmp_disk_cleanup_done", "freed_mb", freedMB)
	}
	return nil
}

func logTmpUsage() {
	var stat syscall.Statfs_t
	if err := syscall.Statfs("/tmp", &stat); err != nil {
		slog.Warn("tmp_disk_usage_failed", "err", err)
		return
	}
	total := float64(stat.Blocks) * float64(stat.Bsize)
	available := float64(stat.Bavail) * float64(stat.Bsize)
	used := total - available
	usagePercent := (used / total) * 100
	slog.Info("tmp_disk_usage", "usage_percent", usagePercent)
}

func mustJSON(value any) string {
	data, err := json.Marshal(value)
	if err != nil {
		return "{}"
	}
	return string(data)
}

func firstNRunes(s string, n int) string {
	if n <= 0 {
		return ""
	}
	runeCount := 0
	for i := range s {
		if runeCount == n {
			return s[:i]
		}
		runeCount++
	}
	return s
}
