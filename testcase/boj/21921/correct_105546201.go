package main

import (
	"bufio"
	"fmt"
	"os"
)

var reader *bufio.Reader = bufio.NewReader(os.Stdin)
var writer *bufio.Writer = bufio.NewWriter(os.Stdout)

func solve(A []int, X int) string {
	ans := 0
	anscnt := 0

	cur := 0
	for i := 0; i < len(A); i++ {
		cur += A[i]
		if i >= X-1 {
 		    if cur > ans {
			    ans = cur
    			anscnt = 1
	    	} else if cur == ans {
		    	anscnt++
    		}
			cur -= A[i-X+1]
		}
	}

	if ans == 0 {
		return "SAD"
	}
	return fmt.Sprintf("%d\n%d", ans, anscnt)
}

func main() {
	defer writer.Flush()
	var X, N int
	fmt.Fscan(reader, &N, &X)
	A := make([]int, N)
	for i := 0; i < N; i++ {
		fmt.Fscan(reader, &A[i])
	}
	ans := solve(A, X)
	fmt.Fprintln(writer, ans)
}
