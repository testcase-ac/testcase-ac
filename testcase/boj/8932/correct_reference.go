package main

import (
	"bufio"
	"fmt"
	"math"
	"os"
)

var reader *bufio.Reader = bufio.NewReader(os.Stdin)
var writer *bufio.Writer = bufio.NewWriter(os.Stdout)

type coef struct {
	A, B, C float64
	isTrack bool
}

var coefs = []coef{
	{9.23076, 26.7, 1.835, true},
	{1.84523, 75, 1.348, false},
	{56.0211, 1.5, 1.05, false},
	{4.99087, 42.5, 1.81, true},
	{0.188807, 210, 1.41, false},
	{15.9803, 3.8, 1.04, false},
	{0.11193, 254, 1.88, true},
}

func (c *coef) getScore(P int) int {
	if c.isTrack {
		return int(c.A * math.Pow(c.B-float64(P), c.C))
	}
	return int(c.A * math.Pow(float64(P)-c.B, c.C))
}

func solve(P []int) int {
	ans := 0
	for i := 0; i < 7; i++ {
		ans += coefs[i].getScore(P[i])
	}
	return ans
}

func main() {
	defer writer.Flush()

	var T int
	fmt.Fscan(reader, &T)
	for i := 0; i < T; i++ {
		P := make([]int, 7)
		for j := 0; j < 7; j++ {
			fmt.Fscan(reader, &P[j])
		}
		fmt.Fprintln(writer, solve(P))
	}
}
