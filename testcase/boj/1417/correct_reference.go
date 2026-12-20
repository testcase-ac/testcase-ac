package main

import (
	"bufio"
	"fmt"
	"os"
	"slices"
)

var reader *bufio.Reader = bufio.NewReader(os.Stdin)
var writer *bufio.Writer = bufio.NewWriter(os.Stdout)

func solve(arr []int) int {
	var me = arr[0]
	if len(arr) == 1 {
		return 0
	}

	arr = arr[1:]
	var ans = 0
	for {
		slices.Sort(arr)
		if arr[len(arr)-1] >= me {
			ans++
			arr[len(arr)-1]--
			me++
		} else {
			break
		}
	}
	return ans
}

func main() {
	defer writer.Flush()

	var N int
	fmt.Fscan(reader, &N)
	var arr = make([]int, N)
	for i := 0; i < N; i++ {
		fmt.Fscan(reader, &arr[i])
	}
	fmt.Fprintln(writer, solve(arr))
}
