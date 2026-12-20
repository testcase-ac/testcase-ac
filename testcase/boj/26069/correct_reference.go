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

	var mp = make(map[string]bool)
	mp["ChongChong"] = true
	for i := 0; i < N; i++ {
		var a, b string
		fmt.Fscan(reader, &a, &b)
		_, is_a := mp[a]
		_, is_b := mp[b]
		if is_a && !is_b {
			mp[b] = true
		}
		if is_b && !is_a {
			mp[a] = true
		}
	}
	fmt.Fprintln(writer, len(mp))
}
