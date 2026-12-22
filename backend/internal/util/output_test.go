package util

import (
	"runtime"
	"strings"
	"testing"
)

func TestCleanStdout(t *testing.T) {
	t.Run("basic trailing newline modes", func(t *testing.T) {
		tests := []struct {
			name            string
			input           string
			trailingNewline string
			want            string
		}{
			{
				name:            "no trailing newline default",
				input:           "hello\nworld",
				trailingNewline: "no",
				want:            "hello\nworld",
			},
			{
				name:            "one trailing newline default",
				input:           "hello\nworld\n",
				trailingNewline: "no",
				want:            "hello\nworld",
			},
			{
				name:            "multiple trailing newlines default",
				input:           "hello\nworld\n\n",
				trailingNewline: "no",
				want:            "hello\nworld",
			},
			{
				name:            "always adds newline",
				input:           "hello\nworld",
				trailingNewline: "always",
				want:            "hello\nworld\n",
			},
			{
				name:            "always normalizes to one newline",
				input:           "hello\nworld\n\n",
				trailingNewline: "always",
				want:            "hello\nworld\n",
			},
		}

		for _, tt := range tests {
			t.Run(tt.name, func(t *testing.T) {
				got := CleanStdout(tt.input, tt.trailingNewline)
				if got != tt.want {
					t.Fatalf("CleanStdout(%q, %q) = %q, want %q", tt.input, tt.trailingNewline, got, tt.want)
				}
			})
		}
	})

	t.Run("edge cases", func(t *testing.T) {
		tests := []struct {
			name            string
			input           string
			trailingNewline string
			want            string
		}{
			{
				name:            "empty default",
				input:           "",
				trailingNewline: "no",
				want:            "",
			},
			{
				name:            "empty always",
				input:           "",
				trailingNewline: "always",
				want:            "\n",
			},
			{
				name:            "single newline default",
				input:           "\n",
				trailingNewline: "no",
				want:            "",
			},
			{
				name:            "single newline always",
				input:           "\n",
				trailingNewline: "always",
				want:            "\n",
			},
			{
				name:            "multiple internal newlines",
				input:           "hello\n\nworld\n\n",
				trailingNewline: "no",
				want:            "hello\n\nworld",
			},
			{
				name:            "multiple internal newlines always",
				input:           "hello\n\nworld\n\n",
				trailingNewline: "always",
				want:            "hello\n\nworld\n",
			},
			{
				name:            "trim trailing spaces per line",
				input:           "  hello  \n  world  \n",
				trailingNewline: "no",
				want:            "  hello\n  world",
			},
			{
				name:            "trim trailing spaces per line always",
				input:           "  hello  \n  world  \n",
				trailingNewline: "always",
				want:            "  hello\n  world\n",
			},
			{
				name:            "whitespace only default",
				input:           " \t\r\n\n ",
				trailingNewline: "no",
				want:            "",
			},
			{
				name:            "whitespace only always",
				input:           " \t\r\n\n ",
				trailingNewline: "always",
				want:            "\n",
			},
			{
				name:            "trim tabs and carriage returns per line",
				input:           "a \t\r\nb\t \r\n",
				trailingNewline: "no",
				want:            "a\nb",
			},
			{
				name:            "whitespace-only internal line",
				input:           "a\n  \t\r\nb\n",
				trailingNewline: "no",
				want:            "a\n\nb",
			},
			{
				name:            "leading empty and whitespace lines",
				input:           "  \n\nhello",
				trailingNewline: "no",
				want:            "\n\nhello",
			},
			{
				name:            "multi-byte UTF-8 with trailing whitespace",
				input:           "한글 \t\n세계\r\n",
				trailingNewline: "no",
				want:            "한글\n세계",
			},
			{
				name:            "non-ASCII space preserved",
				input:           "a\u00a0\nb",
				trailingNewline: "no",
				want:            "a\u00a0\nb",
			},
			{
				name:            "trailing space before newline always",
				input:           "hello \n",
				trailingNewline: "always",
				want:            "hello\n",
			},
		}

		for _, tt := range tests {
			t.Run(tt.name, func(t *testing.T) {
				got := CleanStdout(tt.input, tt.trailingNewline)
				if got != tt.want {
					t.Fatalf("CleanStdout(%q, %q) = %q, want %q", tt.input, tt.trailingNewline, got, tt.want)
				}
			})
		}
	})
}

func TestCleanStdoutAvoidsSplitAllocations(t *testing.T) {
	cleanInput := strings.Repeat("1\n", 50_000)
	if allocs := testing.AllocsPerRun(5, func() {
		got := CleanStdout(cleanInput, "no")
		if len(got) != len(cleanInput)-1 {
			t.Fatalf("len = %d, want %d", len(got), len(cleanInput)-1)
		}
	}); allocs != 0 {
		t.Fatalf("CleanStdout(clean, no) allocs = %v, want 0", allocs)
	}

	if allocs := testing.AllocsPerRun(5, func() {
		got := CleanStdout(cleanInput, "always")
		if len(got) != len(cleanInput) {
			t.Fatalf("len = %d, want %d", len(got), len(cleanInput))
		}
	}); allocs != 0 {
		t.Fatalf("CleanStdout(clean, always) allocs = %v, want 0", allocs)
	}

	// Dirty input: strings.Split on 50,000 lines allocates ~800 KB for the slice
	// alone; CleanStdout should allocate only the ~100 KB cleaned output.
	dirtyInput := strings.Repeat("1 \n", 50_000)
	const wantDirtyLen = 100_000 - 1
	var before, after runtime.MemStats
	runtime.GC()
	runtime.ReadMemStats(&before)
	got := CleanStdout(dirtyInput, "no")
	runtime.ReadMemStats(&after)
	if len(got) != wantDirtyLen {
		t.Fatalf("len = %d, want %d", len(got), wantDirtyLen)
	}
	if delta := after.TotalAlloc - before.TotalAlloc; delta > wantDirtyLen+(64<<10) {
		t.Fatalf("CleanStdout(dirty, no) allocated %d bytes (> %d)", delta, wantDirtyLen+(64<<10))
	}

	// Adversarial padding on a line must not over-allocate to len(trimmed).
	paddedInput := "a" + strings.Repeat(" ", 200_000) + "\nb"
	runtime.GC()
	runtime.ReadMemStats(&before)
	got = CleanStdout(paddedInput, "no")
	runtime.ReadMemStats(&after)
	if got != "a\nb" {
		t.Fatalf("CleanStdout(padded, no) = %q, want %q", got, "a\nb")
	}
	if delta := after.TotalAlloc - before.TotalAlloc; delta > 64<<10 {
		t.Fatalf("CleanStdout(padded, no) allocated %d bytes (> %d)", delta, 64<<10)
	}
}

func TestCompareOutput(t *testing.T) {
	// Compare outputs in BOJ style:
	// - "space" and "newline" are equal
	// - "newline" and "space + newline" are equal
	// - but "space" and "space + newline" are not equal
	t.Run("one line cases", func(t *testing.T) {
		sample := "1 2"
		equalCases := []string{
			"1 2",
			"1 2\n",
			"1\n2\n",
		}
		unequalCases := []string{
			"1  2",
			"1 \n2\n",
		}

		for _, candidate := range equalCases {
			t.Run("equal "+candidate, func(t *testing.T) {
				if !CompareOutput(sample, candidate) {
					t.Fatalf("CompareOutput(%q, %q) = false, want true", sample, candidate)
				}
				if !CompareOutput(candidate, sample) {
					t.Fatalf("CompareOutput(%q, %q) = false, want true", candidate, sample)
				}
			})
		}

		for _, candidate := range unequalCases {
			t.Run("unequal "+candidate, func(t *testing.T) {
				if CompareOutput(sample, candidate) {
					t.Fatalf("CompareOutput(%q, %q) = true, want false", sample, candidate)
				}
				if CompareOutput(candidate, sample) {
					t.Fatalf("CompareOutput(%q, %q) = true, want false", candidate, sample)
				}
			})
		}
	})

	t.Run("multiple line cases", func(t *testing.T) {
		sample := "1 2\n1 2 "
		equalCases := []string{
			"1 2\n1 2",
			"1 2\n1 2 ",
			"1 2 1 2",
			"1\n2 1\n2\n",
			"1 2 \n1 2 ",
		}
		unequalCases := []string{
			"1  2\n1 2 ",
			"1 \n2\n1 2",
			"1 2  \n1 2",
		}

		for _, candidate := range equalCases {
			t.Run("equal "+candidate, func(t *testing.T) {
				if !CompareOutput(sample, candidate) {
					t.Fatalf("CompareOutput(%q, %q) = false, want true", sample, candidate)
				}
				if !CompareOutput(candidate, sample) {
					t.Fatalf("CompareOutput(%q, %q) = false, want true", candidate, sample)
				}
			})
		}

		for _, candidate := range unequalCases {
			t.Run("unequal "+candidate, func(t *testing.T) {
				if CompareOutput(sample, candidate) {
					t.Fatalf("CompareOutput(%q, %q) = true, want false", sample, candidate)
				}
				if CompareOutput(candidate, sample) {
					t.Fatalf("CompareOutput(%q, %q) = true, want false", candidate, sample)
				}
			})
		}
	})
}
