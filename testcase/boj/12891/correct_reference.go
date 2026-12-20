package main

import (
	"bufio"
	"fmt"
	"os"
)

var reader *bufio.Reader = bufio.NewReader(os.Stdin)
var writer *bufio.Writer = bufio.NewWriter(os.Stdout)

func solve(S string, P, a, c, g, t int) int {
	var ans = 0
	var acnt, ccnt, gcnt, tcnt int
	for i := 0; i < P; i++ {
		if S[i] == 'A' {
			acnt++
		} else if S[i] == 'C' {
			ccnt++
		} else if S[i] == 'G' {
			gcnt++
		} else if S[i] == 'T' {
			tcnt++
		}
	}
	if acnt >= a && ccnt >= c && gcnt >= g && tcnt >= t {
		ans++
	}

	for i := P; i < len(S); i++ {
		if S[i-P] == 'A' {
			acnt--
		} else if S[i-P] == 'C' {
			ccnt--
		} else if S[i-P] == 'G' {
			gcnt--
		} else if S[i-P] == 'T' {
			tcnt--
		}
		if S[i] == 'A' {
			acnt++
		} else if S[i] == 'C' {
			ccnt++
		} else if S[i] == 'G' {
			gcnt++
		} else if S[i] == 'T' {
			tcnt++
		}
		if acnt >= a && ccnt >= c && gcnt >= g && tcnt >= t {
			ans++
		}
	}
	return ans
}

func main() {
	defer writer.Flush()

	var S, P int
	fmt.Fscan(reader, &S, &P)

	var st string
	fmt.Fscan(reader, &st)

	var a, c, g, t int
	fmt.Fscan(reader, &a, &c, &g, &t)

	fmt.Fprintln(writer, solve(st, P, a, c, g, t))
}
