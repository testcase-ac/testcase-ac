package util

import (
	"runtime"
	"strings"
	"testing"

	"pgregory.net/rapid"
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

	t.Run("BOJ 2448 padded trailing spaces", func(t *testing.T) {
		// Live BOJ 2448 verdicts around jury width 2*N (shown here for N=3):
		// - 2*N   (#7881839), 2*N-1 (#94784766), 2*N+1 (#105592616): Accepted
		// - 2*N-2 (#105592615), rstrip (#105592572), 2*N+4 (#105592574): PE
		width2N := "  *   \n * *  \n***** \n"
		width2NMinus1 := "  *  \n * * \n*****\n"
		width2NPlus1 := "  *    \n * *   \n*****  \n"
		width2NMinus2 := "  * \n * *\n*****\n"
		rstripped := "  *\n * *\n*****\n"
		width2NPlus4 := "  *       \n * *      \n*****     \n"

		tests := []struct {
			name string
			a, b string
			want bool
		}{
			{name: "2N vs 2N-1", a: width2N, b: width2NMinus1, want: true},
			{name: "2N vs 2N+1", a: width2N, b: width2NPlus1, want: true},
			{name: "2N vs 2N-2", a: width2N, b: width2NMinus2, want: false},
			{name: "2N vs rstrip", a: width2N, b: rstripped, want: false},
			{name: "2N vs 2N+4", a: width2N, b: width2NPlus4, want: false},
			{name: "2N-1 vs 2N+1", a: width2NMinus1, b: width2NPlus1, want: false},
		}
		for _, tt := range tests {
			t.Run(tt.name, func(t *testing.T) {
				if got := CompareOutput(tt.a, tt.b); got != tt.want {
					t.Fatalf("CompareOutput(%q, %q) = %v, want %v", tt.a, tt.b, got, tt.want)
				}
				if got := CompareOutput(tt.b, tt.a); got != tt.want {
					t.Fatalf("CompareOutput(%q, %q) = %v, want %v", tt.b, tt.a, got, tt.want)
				}
			})
		}
	})

	t.Run("unified rule and edge cases", func(t *testing.T) {
		tests := []struct {
			name string
			a, b string
			want bool
		}{
			// BOJ 10869: 0 vs 1 trailing space (#105592620 AC) and 0 vs 2 (#105592619 PE).
			{name: "0 vs 1 trailing space per line", a: "10\n4\n21\n2\n1\n", b: "10 \n4 \n21 \n2 \n1 \n", want: true},
			{name: "0 vs 2 trailing spaces per line", a: "10\n4\n21\n2\n1\n", b: "10  \n4  \n21  \n2  \n1  \n", want: false},
			// BOJ 10871: newline for space (#105592581 AC) vs space+newline for space (#105592579 PE).
			{name: "newline for space separator", a: "1 4 2 3", b: "1\n4\n2\n3\n", want: true},
			{name: "space plus newline for space separator", a: "1 4 2 3", b: "1 \n4 \n2 \n3 \n", want: false},
			// General k vs k+1 and k vs k+2 trailing spaces.
			{name: "1 vs 2 trailing spaces", a: "a \nb", b: "a  \nb", want: true},
			{name: "1 vs 3 trailing spaces", a: "a \nb", b: "a   \nb", want: false},
			{name: "alternating extra trailing spaces across lines", a: "a \nb\nc \nd", b: "a\nb \nc\nd ", want: true},
			// Unified rule handles space<->newline and " \n"<->"\n" in the same output.
			{name: "combined space-newline and trailing-space-newline", a: "1 2 \n3 4", b: "1\n2\n3\n4", want: true},
			// Trailing space on line 1 is distinct from leading space on line 2 or a blank line.
			{name: "trailing space vs leading space on next line", a: "1 \n2", b: "1\n 2", want: false},
			{name: "trailing space vs blank line", a: "1 \n2", b: "1\n\n2", want: false},
			// Internal blank lines.
			{name: "blank line with trailing space on preceding line", a: "1\n\n2", b: "1 \n\n2", want: true},
			{name: "blank line containing single space", a: "1\n\n2", b: "1\n \n2", want: true},
			{name: "blank line containing two spaces", a: "1\n\n2", b: "1\n  \n2", want: false},
			// Empty, leading, and EOF whitespace.
			{name: "empty vs whitespace only", a: "", b: " \t\r\n\n ", want: true},
			{name: "leading newline is significant", a: "\n1", b: "1", want: false},
			{name: "leading space is significant", a: " 1", b: "1", want: false},
			{name: "trailing blank lines at EOF ignored", a: "1\n2", b: "1\n2 \n  \n", want: true},
			// Multi-byte UTF-8.
			{name: "utf8 1 vs 2 trailing spaces", a: "한글 \n세계", b: "한글  \n세계", want: true},
			{name: "utf8 0 vs 2 trailing spaces", a: "한글\n세계", b: "한글  \n세계", want: false},
		}

		for _, tt := range tests {
			t.Run(tt.name, func(t *testing.T) {
				if got := CompareOutput(tt.a, tt.b); got != tt.want {
					t.Fatalf("CompareOutput(%q, %q) = %v, want %v", tt.a, tt.b, got, tt.want)
				}
				if got := CompareOutput(tt.b, tt.a); got != tt.want {
					t.Fatalf("CompareOutput(%q, %q) = %v, want %v", tt.b, tt.a, got, tt.want)
				}
			})
		}
	})
}

func referenceCompareOutput(a, b string) bool {
	a = strings.TrimRight(a, "\n\r\t ")
	b = strings.TrimRight(b, "\n\r\t ")
	i, j := 0, 0
	for i < len(a) && j < len(b) {
		ca, cb := a[i], b[j]
		if ca == cb {
			i++
			j++
		} else if ca == ' ' && cb == '\n' && i+1 < len(a) && a[i+1] == '\n' {
			i += 2
			j++
		} else if cb == ' ' && ca == '\n' && j+1 < len(b) && b[j+1] == '\n' {
			i++
			j += 2
		} else if (ca == ' ' && cb == '\n') || (ca == '\n' && cb == ' ') {
			i++
			j++
		} else {
			return false
		}
	}
	return i == len(a) && j == len(b)
}

func TestCompareOutputMatchesReferenceWalk(t *testing.T) {
	// Exhaustively verify symmetry and exact equivalence against the direct
	// byte-by-byte left-to-right specification over all strings up to length 5
	// drawn from {'a', ' ', '\n'}.
	alphabet := []byte{'a', ' ', '\n'}
	inputs := []string{""}
	prev := []string{""}
	for length := 1; length <= 5; length++ {
		next := make([]string, 0, len(prev)*len(alphabet))
		for _, s := range prev {
			for _, c := range alphabet {
				v := s + string(c)
				next = append(next, v)
				inputs = append(inputs, v)
			}
		}
		prev = next
	}

	for _, a := range inputs {
		for _, b := range inputs {
			want := referenceCompareOutput(a, b)
			got := CompareOutput(a, b)
			if got != want {
				t.Fatalf("CompareOutput(%q, %q) = %v, want %v", a, b, got, want)
			}
			if gotRev := CompareOutput(b, a); gotRev != got {
				t.Fatalf("CompareOutput symmetry broken for (%q, %q): %v vs %v", a, b, got, gotRev)
			}
		}
	}
}

func TestCompareOutputProperties(t *testing.T) {
	eofWSGen := rapid.StringOfN(rapid.RuneFrom([]rune{' ', '\t', '\r', '\n'}), 0, 8, -1)

	assertAligned := func(t *rapid.T, a, b, eofA, eofB string) {
		want := referenceCompareOutput(a, b)
		got := CompareOutput(a, b)
		if got != want {
			t.Fatalf("CompareOutput(%q, %q) = %v, want %v", a, b, got, want)
		}
		if gotRev := CompareOutput(b, a); gotRev != got {
			t.Fatalf("CompareOutput symmetry broken for (%q, %q): %v vs %v", a, b, got, gotRev)
		}
		if !CompareOutput(a, a) {
			t.Fatalf("CompareOutput reflexivity broken for %q", a)
		}
		if !CompareOutput(b, b) {
			t.Fatalf("CompareOutput reflexivity broken for %q", b)
		}
		if gotEOF := CompareOutput(a+eofA, b+eofB); gotEOF != got {
			t.Fatalf("CompareOutput EOF whitespace invariance broken for (%q+%q, %q+%q): %v vs %v", a, eofA, b, eofB, gotEOF, got)
		}
	}

	t.Run("arbitrary whitespace-heavy strings", rapid.MakeCheck(func(t *rapid.T) {
		strGen := rapid.StringOfN(rapid.RuneFrom([]rune{'a', 'b', ' ', '\n', '\t', '\r', '한'}), 0, 64, -1)
		a := strGen.Draw(t, "a")
		b := strGen.Draw(t, "b")
		eofA := eofWSGen.Draw(t, "eofA")
		eofB := eofWSGen.Draw(t, "eofB")
		assertAligned(t, a, b, eofA, eofB)
	}))

	t.Run("structured near-equal and long-line pairs", rapid.MakeCheck(func(t *rapid.T) {
		type sepPair struct{ a, b string }
		validSeparators := []sepPair{
			{" ", " "},
			{"\n", "\n"},
			{" ", "\n"},
			{"\n", " "},
			{"\n", " \n"},
			{" \n", "\n"},
			{"  \n", "   \n"},
			{"   \n", "  \n"},
			{"  \n ", "   \n "},
			{"\n\n", " \n\n"},
			{"\n\n", "\n \n"},
			{"\t", "\t"},
		}
		invalidSeparators := []sepPair{
			{" ", " \n"},
			{"\n", "  \n"},
			{" \n", "\n "},
			{" \n", "\n\n"},
			{"  \n", "    \n"},
			{"\r\n", "\n"},
		}
		allSeparators := append(append([]sepPair(nil), validSeparators...), invalidSeparators...)

		shortTokenGen := rapid.StringOfN(rapid.RuneFrom([]rune{'a', 'b', '1', '한'}), 0, 12, -1)
		longLenGen := rapid.OneOf(
			rapid.IntRange(7, 10),
			rapid.IntRange(30, 36),
			rapid.IntRange(62, 130),
			rapid.IntRange(65530, 65540),
		)

		// Half the cases stick to valid separators so multi-segment, multi-chunk
		// inputs walk all the way to EOF; the other half mix in near-miss invalid
		// separators and byte perturbations.
		allValidSeps := rapid.Bool().Draw(t, "allValidSeps")
		sepGen := rapid.SampledFrom(allSeparators)
		if allValidSeps {
			sepGen = rapid.SampledFrom(validSeparators)
		}

		segCount := rapid.IntRange(0, 16).Draw(t, "segCount")
		var sbA, sbB strings.Builder
		for idx := range segCount {
			if idx > 0 {
				sep := sepGen.Draw(t, "sep")
				sbA.WriteString(sep.a)
				sbB.WriteString(sep.b)
			}
			var seg string
			if rapid.IntRange(0, 7).Draw(t, "isLong") == 0 {
				seg = strings.Repeat("x", longLenGen.Draw(t, "longLen"))
			} else {
				seg = shortTokenGen.Draw(t, "seg")
			}
			sbA.WriteString(seg)
			if !allValidSeps && rapid.IntRange(0, 9).Draw(t, "mutateSeg") == 0 && len(seg) > 0 {
				pos := rapid.IntRange(0, len(seg)-1).Draw(t, "mutPos")
				sbB.WriteString(seg[:pos])
				sbB.WriteByte('Z')
				sbB.WriteString(seg[pos+1:])
			} else {
				sbB.WriteString(seg)
			}
		}

		a := sbA.String()
		b := sbB.String()
		eofA := eofWSGen.Draw(t, "eofA")
		eofB := eofWSGen.Draw(t, "eofB")
		assertAligned(t, a, b, eofA, eofB)
	}))
}

func TestCompareOutputZeroAllocs(t *testing.T) {
	longLine := strings.Repeat("*", 1000)
	longA := strings.Repeat(longLine+"  \n", 1000)
	longB := strings.Repeat(longLine+"   \n", 1000)
	longExact := strings.Clone(longA)
	spaceTokens := strings.Repeat("12345 ", 20_000) + "9"
	nlTokens := strings.Repeat("12345\n", 20_000) + "9"
	earlyMismatch := "9" + strings.Repeat("12345 ", 20_000)

	cases := []struct {
		name string
		a, b string
		want bool
	}{
		{"exact", longA, longExact, true},
		{"padded_plus1_space", longA, longB, true},
		{"space_vs_newline", spaceTokens, nlTokens, true},
		{"early_mismatch", earlyMismatch, spaceTokens, false},
	}

	for _, tc := range cases {
		t.Run(tc.name, func(t *testing.T) {
			allocs := testing.AllocsPerRun(5, func() {
				if got := CompareOutput(tc.a, tc.b); got != tc.want {
					t.Fatalf("CompareOutput(%s) = %v, want %v", tc.name, got, tc.want)
				}
			})
			if allocs != 0 {
				t.Fatalf("CompareOutput(%s) allocs = %v, want 0", tc.name, allocs)
			}
		})
	}
}
