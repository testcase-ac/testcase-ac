package main

import (
	"bufio"
	"fmt"
	"os"
)

var reader *bufio.Reader = bufio.NewReader(os.Stdin)
var writer *bufio.Writer = bufio.NewWriter(os.Stdout)

func solve(A, B, X int) int {
	return A*(X-1) + B
}

func main() {
	defer writer.Flush()

	var T int
	fmt.Fscan(reader, &T)
	for i := 0; i < T; i++ {
		var A, B, X int
		fmt.Fscan(reader, &A, &B, &X)
		fmt.Fprintln(writer, solve(A, B, X))
	}
}
