package main

import (
	"bufio"
	"fmt"
	"os"
	"slices"
	"sort"
)

var reader *bufio.Reader = bufio.NewReader(os.Stdin)
var writer *bufio.Writer = bufio.NewWriter(os.Stdout)

type hole struct {
	st, ed int
}

func solve(holes []hole, L int) int {
	ans := 0
	cur := 0
	slices.SortFunc(holes, func(i, j hole) int {
		return i.st - j.st
	})
	for _, h := range holes {
		st_now := max(cur, h.st)
		cnt := (h.ed - st_now + L - 1) / L
		ans += cnt
		cur = st_now + cnt*L
	}
	return ans
}

func main() {
	defer writer.Flush()
	var N, L int
	fmt.Fscan(reader, &N, &L)
	holes := make([]hole, N)
	for i := 0; i < N; i++ {
		fmt.Fscan(reader, &holes[i].st, &holes[i].ed)
	}
	sort.Slice(holes, func(i, j int) bool {
		return holes[i].st < holes[j].st
	})
	ans := solve(holes, L)
	fmt.Fprintln(writer, ans)
}
