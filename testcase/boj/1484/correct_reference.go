package main

import (
	"bufio"
	"fmt"
	"os"
)

var reader *bufio.Reader = bufio.NewReader(os.Stdin)
var writer *bufio.Writer = bufio.NewWriter(os.Stdout)

// 1484
func main() {
	defer writer.Flush()
	var N int
	fmt.Fscan(reader, &N)

	st := make(map[int]bool)
	for i := 1; i <= 50001; i++ {
		st[i*i] = true
	}

	var ans []int
	for i := 1; i <= 50001; i++ {
		if st[i*i-N] {
			ans = append(ans, i)
		}
	}

	if len(ans) == 0 {
		fmt.Fprintln(writer, -1)
	} else {
		for _, a := range ans {
			fmt.Fprintln(writer, a)
		}
	}
}
