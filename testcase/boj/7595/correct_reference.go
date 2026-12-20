package main

import (
	"bufio"
	"fmt"
	"os"
	"strings"
)

var reader *bufio.Reader = bufio.NewReader(os.Stdin)
var writer *bufio.Writer = bufio.NewWriter(os.Stdout)

func solve(N int) string {
	ans := strings.Builder{}
	for i := 0; i < N; i++ {
		for j := 0; j < i+1; j++ {
			ans.WriteString("*")
		}
		ans.WriteString("\n")
	}
	return ans.String()
}

func main() {
	defer writer.Flush()

	for {
		var N int
		fmt.Fscan(reader, &N)
		if N == 0 {
			break
		}
		fmt.Fprint(writer, solve(N))
	}
}
