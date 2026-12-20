package main

import (
	"bufio"
	"fmt"
	"os"
	"strconv"
)

var reader *bufio.Reader = bufio.NewReader(os.Stdin)
var writer *bufio.Writer = bufio.NewWriter(os.Stdout)

func solve(A, B, C int) []int {
	var res string = strconv.FormatInt(int64(A)*int64(B)*int64(C), 10)
	ans := make([]int, 10)
	for _, c := range res {
		ans[c-'0']++
	}
	return ans
}

func main() {
	defer writer.Flush()
	var A, B, C int
	fmt.Fscan(reader, &A, &B, &C)
	ans := solve(A, B, C)
	for i := 0; i < 10; i++ {
		fmt.Fprintln(writer, ans[i])
	}
}
