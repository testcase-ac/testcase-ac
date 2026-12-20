package main

import (
	"bufio"
	"fmt"
	"os"
)

var reader *bufio.Reader = bufio.NewReader(os.Stdin)
var writer *bufio.Writer = bufio.NewWriter(os.Stdout)

func main() {
	defer writer.Flush()

	var N int
	fmt.Fscan(reader, &N)

	var mp = make(map[string]int)
	ans := 0
	for i := 0; i < N; i++ {
		var s string
		fmt.Fscan(reader, &s)
		if s == "ENTER" {
			mp = make(map[string]int)
			continue
		}
		_, ok := mp[s]
		if !ok {
			ans++
		}
		mp[s] = 1
	}
	fmt.Fprintln(writer, ans)
}
