package main

import (
	"bufio"
	"fmt"
	"os"
)

var reader *bufio.Reader = bufio.NewReader(os.Stdin)
var writer *bufio.Writer = bufio.NewWriter(os.Stdout)

func solve(N int, firstCars, lastCars []string) int {
	ans := 0
	lastRankMap := make(map[string]int)

	for i := 0; i < N; i++ {
		lastRankMap[lastCars[i]] = i
	}

	for i := 0; i < N; i++ {
		// check if i violated
		for j := 0; j < i; j++ {
			if lastRankMap[firstCars[j]] > lastRankMap[firstCars[i]] {
				ans++
				break
			}
		}
	}

	return ans
}

func main() {
	defer writer.Flush()

	var N int
	fmt.Fscan(reader, &N)
	firstCars := make([]string, N)
	lastCars := make([]string, N)

	for i := 0; i < N; i++ {
		fmt.Fscan(reader, &firstCars[i])
	}

	for i := 0; i < N; i++ {
		fmt.Fscan(reader, &lastCars[i])
	}

	fmt.Fprintln(writer, solve(N, firstCars, lastCars))
}
