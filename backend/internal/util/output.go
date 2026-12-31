package util

import (
	"math/bits"
	"strings"
)

const cleanStdoutCloneThreshold = 64 << 10

func isLineTrailingSpace(b byte) bool {
	return b == ' ' || b == '\t' || b == '\r'
}

func trimLineEnd(s string, start, nl int) int {
	end := nl
	for end > start && isLineTrailingSpace(s[end-1]) {
		end--
	}
	return end
}

func cleanedLengthFrom(s string, pos int) int {
	total := 0
	for {
		rel := strings.IndexByte(s[pos:], '\n')
		if rel < 0 {
			return total + len(s) - pos
		}
		nl := pos + rel
		total += trimLineEnd(s, pos, nl) - pos + 1
		pos = nl + 1
	}
}

// CleanStdout normalizes program output before judging or display.
func CleanStdout(output string, trailingNewline string) string {
	trimmed := strings.TrimRight(output, "\n\r\t ")
	if trimmed == "" {
		if trailingNewline == "always" {
			return "\n"
		}
		return ""
	}

	pos := 0
	for {
		rel := strings.IndexByte(trimmed[pos:], '\n')
		if rel < 0 {
			res := trimmed
			if trailingNewline == "always" {
				if len(trimmed) < len(output) && output[len(trimmed)] == '\n' {
					res = output[:len(trimmed)+1]
				} else {
					return trimmed + "\n"
				}
			}
			if len(output) > cleanStdoutCloneThreshold && len(res) < len(output)/2 {
				return strings.Clone(res)
			}
			return res
		}
		nl := pos + rel
		lineEnd := trimLineEnd(trimmed, pos, nl)
		if lineEnd != nl {
			// Size the builder to the exact cleaned output length so no slack buffer is retained.
			extra := 0
			if trailingNewline == "always" {
				extra = 1
			}
			exactLen := lineEnd + 1 + cleanedLengthFrom(trimmed, nl+1) + extra
			var b strings.Builder
			b.Grow(exactLen)
			b.WriteString(trimmed[:pos])
			b.WriteString(trimmed[pos:lineEnd])
			b.WriteByte('\n')
			pos = nl + 1
			for {
				rel = strings.IndexByte(trimmed[pos:], '\n')
				if rel < 0 {
					break
				}
				nl = pos + rel
				b.WriteString(trimmed[pos:trimLineEnd(trimmed, pos, nl)])
				b.WriteByte('\n')
				pos = nl + 1
			}
			b.WriteString(trimmed[pos:])
			if trailingNewline == "always" {
				b.WriteByte('\n')
			}
			return b.String()
		}
		pos = nl + 1
	}
}

func loadLE64(s string) uint64 {
	_ = s[7]
	return uint64(s[0]) | uint64(s[1])<<8 | uint64(s[2])<<16 | uint64(s[3])<<24 |
		uint64(s[4])<<32 | uint64(s[5])<<40 | uint64(s[6])<<48 | uint64(s[7])<<56
}

// skipLongPrefix advances through a and b using exponential memequal jumps
// (up to 64 KB) and binary halving, stopping within 32 bytes of the first
// difference (or at min(len(a), len(b))).
func skipLongPrefix(a, b string) int {
	n := min(len(a), len(b))
	k, step := 0, 64
	for k < n {
		step = min(step, n-k)
		if a[k:k+step] != b[k:k+step] {
			break
		}
		k += step
		step = min(step<<1, 1<<16)
	}
	for k < n && step >= 32 {
		half := step >> 1
		if a[k:k+half] == b[k:k+half] {
			k += half
			step -= half
		} else {
			step = half
		}
	}
	return k
}

// commonPrefixLen returns the length of the longest identical byte prefix of a
// and b. Short runs (< 64 bytes) use 8-byte SWAR; longer runs call
// skipLongPrefix after 32 matching bytes to jump ahead with memequal before
// SWAR finishes the tail.
func commonPrefixLen(a, b string) int {
	n := min(len(a), len(b))
	a, b = a[:n], b[:n]
	k := 0
	for k+8 <= len(a) {
		if diff := loadLE64(a[k:k+8]) ^ loadLE64(b[k:k+8]); diff != 0 {
			return k + bits.TrailingZeros64(diff)>>3
		}
		k += 8
		if k == 32 && len(a)-k >= 32 {
			k += skipLongPrefix(a[k:], b[k:])
		}
	}
	for k < len(a) && a[k] == b[k] {
		k++
	}
	return k
}

// CompareOutput applies BOJ-style no-checker judging.
// After trimming trailing whitespace at EOF, compare left-to-right without
// backtracking:
//   - identical bytes match
//   - "newline" and "space + newline" are treated equally (takes precedence over
//     matching "space" with "newline")
//   - "space" and "newline" are treated equally
//   - "space" and "space + newline" are NOT treated equally
func CompareOutput(a, b string) bool {
	a = strings.TrimRight(a, "\n\r\t ")
	b = strings.TrimRight(b, "\n\r\t ")

	for len(a) > 0 && len(b) > 0 {
		m := commonPrefixLen(a, b)
		a, b = a[m:], b[m:]
		if len(a) == 0 || len(b) == 0 {
			break
		}
		switch {
		case a[0] == ' ' && b[0] == '\n' && len(a) > 1 && a[1] == '\n':
			a, b = a[2:], b[1:]
		case a[0] == '\n' && b[0] == ' ' && len(b) > 1 && b[1] == '\n':
			a, b = a[1:], b[2:]
		case (a[0] == ' ' && b[0] == '\n') || (a[0] == '\n' && b[0] == ' '):
			a, b = a[1:], b[1:]
		default:
			return false
		}
	}
	return len(a) == 0 && len(b) == 0
}
