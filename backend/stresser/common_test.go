package main

import (
	"runtime"
	"strings"
	"testing"

	"github.com/testcase-ac/testcase-ac/backend/contracts"
)

func TestTextWithMetadata(t *testing.T) {
	t.Run("untruncated metadata", func(t *testing.T) {
		got := textWithMetadata("a\nb\n", 100, 10)
		if got.Text != "a\nb\n" {
			t.Fatalf("Text = %q, want %q", got.Text, "a\nb\n")
		}
		if got.Metadata.CharacterCount != 4 {
			t.Fatalf("CharacterCount = %d, want 4", got.Metadata.CharacterCount)
		}
		if got.Metadata.LineCount != 2 {
			t.Fatalf("LineCount = %d, want 2", got.Metadata.LineCount)
		}
		if got.Metadata.Truncated {
			t.Fatalf("Truncated = true, want false")
		}
	})

	t.Run("character truncation", func(t *testing.T) {
		got := textWithMetadata("abcdef", 3, 10)
		if got.Text != "abc" {
			t.Fatalf("Text = %q, want %q", got.Text, "abc")
		}
		if got.Metadata.CharacterCount != 6 {
			t.Fatalf("CharacterCount = %d, want 6", got.Metadata.CharacterCount)
		}
		if got.Metadata.LineCount != 1 {
			t.Fatalf("LineCount = %d, want 1", got.Metadata.LineCount)
		}
		if !got.Metadata.Truncated {
			t.Fatalf("Truncated = false, want true")
		}
		if got.Metadata.TruncatedBy == nil || *got.Metadata.TruncatedBy != contracts.TruncationKindCharacter {
			t.Fatalf("TruncatedBy = %v, want character", got.Metadata.TruncatedBy)
		}
		if got.Metadata.TruncatedAtCharacter == nil || *got.Metadata.TruncatedAtCharacter != 3 {
			t.Fatalf("TruncatedAtCharacter = %v, want 3", got.Metadata.TruncatedAtCharacter)
		}
		if got.Metadata.TruncatedAtLine != nil {
			t.Fatalf("TruncatedAtLine = %v, want nil", got.Metadata.TruncatedAtLine)
		}
	})

	t.Run("line truncation", func(t *testing.T) {
		got := textWithMetadata("a\nb\nc\n", 100, 2)
		if got.Text != "a\nb" {
			t.Fatalf("Text = %q, want %q", got.Text, "a\nb")
		}
		if got.Metadata.CharacterCount != 6 {
			t.Fatalf("CharacterCount = %d, want 6", got.Metadata.CharacterCount)
		}
		if got.Metadata.LineCount != 3 {
			t.Fatalf("LineCount = %d, want 3", got.Metadata.LineCount)
		}
		if !got.Metadata.Truncated {
			t.Fatalf("Truncated = false, want true")
		}
		if got.Metadata.TruncatedBy == nil || *got.Metadata.TruncatedBy != contracts.TruncationKindLine {
			t.Fatalf("TruncatedBy = %v, want line", got.Metadata.TruncatedBy)
		}
		if got.Metadata.TruncatedAtLine == nil || *got.Metadata.TruncatedAtLine != 2 {
			t.Fatalf("TruncatedAtLine = %v, want 2", got.Metadata.TruncatedAtLine)
		}
		if got.Metadata.TruncatedAtCharacter == nil || *got.Metadata.TruncatedAtCharacter != 3 {
			t.Fatalf("TruncatedAtCharacter = %v, want 3", got.Metadata.TruncatedAtCharacter)
		}
	})

	t.Run("edge cases", func(t *testing.T) {
		tests := []struct {
			name      string
			input     string
			maxLength int
			maxLine   int
			wantText  string
			wantMeta  contracts.OutputTextMetadata
		}{
			{
				name:      "empty string with zero limits",
				input:     "",
				maxLength: 0,
				maxLine:   0,
				wantText:  "",
				wantMeta:  contracts.OutputTextMetadata{CharacterCount: 0, LineCount: 0},
			},
			{
				name:      "single newline untruncated",
				input:     "\n",
				maxLength: 10,
				maxLine:   1,
				wantText:  "\n",
				wantMeta:  contracts.OutputTextMetadata{CharacterCount: 1, LineCount: 1},
			},
			{
				name:      "single newline truncated at zero lines",
				input:     "\n",
				maxLength: 10,
				maxLine:   0,
				wantText:  "",
				wantMeta: contracts.OutputTextMetadata{
					CharacterCount:       1,
					LineCount:            1,
					Truncated:            true,
					TruncatedBy:          new(contracts.TruncationKindLine),
					TruncatedAtCharacter: new(0),
					TruncatedAtLine:      new(0),
				},
			},
			{
				name:      "trailing newline at exact line limit stays untruncated",
				input:     "a\nb\n",
				maxLength: 10,
				maxLine:   2,
				wantText:  "a\nb\n",
				wantMeta:  contracts.OutputTextMetadata{CharacterCount: 4, LineCount: 2},
			},
			{
				name:      "no trailing newline at exact line limit stays untruncated",
				input:     "a\nb",
				maxLength: 10,
				maxLine:   2,
				wantText:  "a\nb",
				wantMeta:  contracts.OutputTextMetadata{CharacterCount: 3, LineCount: 2},
			},
			{
				name:      "consecutive empty lines",
				input:     "\n\n\n",
				maxLength: 10,
				maxLine:   2,
				wantText:  "\n",
				wantMeta: contracts.OutputTextMetadata{
					CharacterCount:       3,
					LineCount:            3,
					Truncated:            true,
					TruncatedBy:          new(contracts.TruncationKindLine),
					TruncatedAtCharacter: new(1),
					TruncatedAtLine:      new(2),
				},
			},
			{
				name:      "multi-byte UTF-8 char cut before line cut",
				input:     "한글\n세계\n끝",
				maxLength: 4,
				maxLine:   2,
				wantText:  "한글\n세",
				wantMeta: contracts.OutputTextMetadata{
					CharacterCount:       7,
					LineCount:            3,
					Truncated:            true,
					TruncatedBy:          new(contracts.TruncationKindCharacter),
					TruncatedAtCharacter: new(4),
				},
			},
			{
				name:      "multi-byte UTF-8 exact tie prefers line truncation",
				input:     "한글\n세계",
				maxLength: 2,
				maxLine:   1,
				wantText:  "한글",
				wantMeta: contracts.OutputTextMetadata{
					CharacterCount:       5,
					LineCount:            2,
					Truncated:            true,
					TruncatedBy:          new(contracts.TruncationKindLine),
					TruncatedAtCharacter: new(2),
					TruncatedAtLine:      new(1),
				},
			},
			{
				name:      "zero-offset tie with leading newline prefers line truncation",
				input:     "\nb",
				maxLength: 0,
				maxLine:   1,
				wantText:  "",
				wantMeta: contracts.OutputTextMetadata{
					CharacterCount:       2,
					LineCount:            2,
					Truncated:            true,
					TruncatedBy:          new(contracts.TruncationKindLine),
					TruncatedAtCharacter: new(0),
					TruncatedAtLine:      new(1),
				},
			},
			{
				name:      "zero maxLength cuts before first newline",
				input:     "a\nb",
				maxLength: 0,
				maxLine:   1,
				wantText:  "",
				wantMeta: contracts.OutputTextMetadata{
					CharacterCount:       3,
					LineCount:            2,
					Truncated:            true,
					TruncatedBy:          new(contracts.TruncationKindCharacter),
					TruncatedAtCharacter: new(0),
				},
			},
			{
				name:      "zero maxLine and zero maxLength prefers line truncation",
				input:     "a\nb",
				maxLength: 0,
				maxLine:   0,
				wantText:  "",
				wantMeta: contracts.OutputTextMetadata{
					CharacterCount:       3,
					LineCount:            2,
					Truncated:            true,
					TruncatedBy:          new(contracts.TruncationKindLine),
					TruncatedAtCharacter: new(0),
					TruncatedAtLine:      new(0),
				},
			},
		}

		for _, tt := range tests {
			t.Run(tt.name, func(t *testing.T) {
				got := textWithMetadata(tt.input, tt.maxLength, tt.maxLine)
				if got.Text != tt.wantText {
					t.Fatalf("Text = %q, want %q", got.Text, tt.wantText)
				}
				if got.Metadata.CharacterCount != tt.wantMeta.CharacterCount ||
					got.Metadata.LineCount != tt.wantMeta.LineCount ||
					got.Metadata.Truncated != tt.wantMeta.Truncated ||
					!equalKindPtr(got.Metadata.TruncatedBy, tt.wantMeta.TruncatedBy) ||
					!equalIntPtr(got.Metadata.TruncatedAtCharacter, tt.wantMeta.TruncatedAtCharacter) ||
					!equalIntPtr(got.Metadata.TruncatedAtLine, tt.wantMeta.TruncatedAtLine) {
					t.Fatalf("Metadata = %+v, want %+v", got.Metadata, tt.wantMeta)
				}
			})
		}
	})
}

func TestCountOutputLines(t *testing.T) {
	tests := []struct {
		input string
		want  int
	}{
		{"", 0},
		{"\n", 1},
		{"\n\n", 2},
		{"a", 1},
		{"a\n", 1},
		{"a\nb", 2},
		{"a\nb\n", 2},
		{"a\n\nb\n", 3},
	}

	for _, tt := range tests {
		if got := countOutputLines(tt.input); got != tt.want {
			t.Fatalf("countOutputLines(%q) = %d, want %d", tt.input, got, tt.want)
		}
	}
}

func TestTruncateTestcase(t *testing.T) {
	tests := []struct {
		name      string
		input     string
		maxLength int
		maxLine   int
		want      string
	}{
		{
			name:      "empty untruncated",
			input:     "",
			maxLength: 10,
			maxLine:   1,
			want:      "",
		},
		{
			name:      "empty with zero maxLine",
			input:     "",
			maxLength: 10,
			maxLine:   0,
			want:      "(...truncated, total 0 characters, 1 lines)",
		},
		{
			name:      "single newline with maxLine 1 truncates trailing newline",
			input:     "\n",
			maxLength: 10,
			maxLine:   1,
			want:      "(...truncated, total 0 characters, 1 lines)",
		},
		{
			name:      "single newline with maxLine 2 untruncated",
			input:     "\n",
			maxLength: 10,
			maxLine:   2,
			want:      "\n",
		},
		{
			name:      "trailing newline with maxLine equal to line count truncates",
			input:     "a\nb\n",
			maxLength: 10,
			maxLine:   2,
			want:      "a\nb(...truncated, total 3 characters, 2 lines)",
		},
		{
			name:      "no trailing newline at exact line limit stays untruncated",
			input:     "a\nb",
			maxLength: 10,
			maxLine:   2,
			want:      "a\nb",
		},
		{
			name:      "consecutive empty lines",
			input:     "a\n\nb",
			maxLength: 10,
			maxLine:   2,
			want:      "a\n(...truncated, total 4 characters, 3 lines)",
		},
		{
			name:      "multi-byte UTF-8 char cut before line cut",
			input:     "한글\n세계\n끝",
			maxLength: 4,
			maxLine:   2,
			want:      "한글\n세(...truncated, total 7 characters, 3 lines)",
		},
		{
			name:      "exact tie lineCut == charCut",
			input:     "ab\nc",
			maxLength: 2,
			maxLine:   1,
			want:      "ab(...truncated, total 4 characters, 2 lines)",
		},
		{
			name:      "zero maxLength",
			input:     "abc",
			maxLength: 0,
			maxLine:   10,
			want:      "(...truncated, total 3 characters, 1 lines)",
		},
		{
			name:      "char truncation trims trailing newline from total character count",
			input:     "abc\n",
			maxLength: 3,
			maxLine:   10,
			want:      "abc(...truncated, total 3 characters, 1 lines)",
		},
	}

	for _, tt := range tests {
		t.Run(tt.name, func(t *testing.T) {
			if got := truncateTestcase(tt.input, tt.maxLength, tt.maxLine); got != tt.want {
				t.Fatalf("truncateTestcase(%q, %d, %d) = %q, want %q", tt.input, tt.maxLength, tt.maxLine, got, tt.want)
			}
		})
	}
}

func TestStresserOutputHelpersAvoidSplitAllocations(t *testing.T) {
	large := strings.Repeat("1\n", 50_000)

	if allocs := testing.AllocsPerRun(5, func() {
		if got := countOutputLines(large); got != 50_000 {
			t.Fatalf("countOutputLines = %d, want 50000", got)
		}
	}); allocs != 0 {
		t.Fatalf("countOutputLines allocs = %v, want 0", allocs)
	}

	// A single strings.Split on 50,000 lines allocates ~800 KB.
	const maxAllowedBytes = 64 << 10
	var before, after runtime.MemStats

	runtime.GC()
	runtime.ReadMemStats(&before)
	meta := textWithMetadata(large, 1000, 40)
	runtime.ReadMemStats(&after)
	if !meta.Metadata.Truncated || meta.Metadata.LineCount != 50_000 || meta.Metadata.CharacterCount != 100_000 {
		t.Fatalf("unexpected textWithMetadata result: %+v", meta.Metadata)
	}
	if delta := after.TotalAlloc - before.TotalAlloc; delta > maxAllowedBytes {
		t.Fatalf("textWithMetadata allocated %d bytes (> %d)", delta, maxAllowedBytes)
	}

	runtime.GC()
	runtime.ReadMemStats(&before)
	truncated := truncateTestcase(large, 1000, 40)
	runtime.ReadMemStats(&after)
	if !strings.HasSuffix(truncated, "(...truncated, total 99999 characters, 50000 lines)") {
		t.Fatalf("unexpected truncateTestcase suffix: %q", truncated)
	}
	if delta := after.TotalAlloc - before.TotalAlloc; delta > maxAllowedBytes {
		t.Fatalf("truncateTestcase allocated %d bytes (> %d)", delta, maxAllowedBytes)
	}
}

func equalIntPtr(a, b *int) bool {
	if a == nil || b == nil {
		return a == b
	}
	return *a == *b
}

func equalKindPtr(a, b *contracts.TruncationKind) bool {
	if a == nil || b == nil {
		return a == b
	}
	return *a == *b
}
