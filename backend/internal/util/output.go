package util

import "strings"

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

// CompareOutput applies BOJ-style no-checker judging.
// - "space" and "newline" are treated equally
// - "newline" and "space + newline" are treated equally
// - but "space" and "space + newline" are NOT treated equally.
func CompareOutput(a, b string) bool {
	a = strings.TrimRight(a, "\n\r\t ")
	b = strings.TrimRight(b, "\n\r\t ")
	if strings.ReplaceAll(a, "\n", " ") == strings.ReplaceAll(b, "\n", " ") {
		return true
	}
	return strings.ReplaceAll(a, " \n", "\n") == strings.ReplaceAll(b, " \n", "\n")
}
