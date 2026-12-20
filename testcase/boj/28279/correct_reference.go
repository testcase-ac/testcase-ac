package main

import (
	"bufio"
	"fmt"
	"os"
)

var reader *bufio.Reader = bufio.NewReader(os.Stdin)
var writer *bufio.Writer = bufio.NewWriter(os.Stdout)

// Solves problem 28279
type command struct {
	a, b int
}
/*
... back[2] back[1] back[0] front[0] front[1] front[2] ...
*/
func solve(arr []command) []int {
	var ans []int
	var front_stack, back_stack []int
	for _, cmd := range arr {
		a := cmd.a
		b := cmd.b

		switch a {
		case 1: // 덱의 앞에 넣기
			front_stack = append(front_stack, b)
		case 2: // 덱의 뒤에 넣기
			back_stack = append(back_stack, b)
		case 3: // 맨 앞의 정수를 빼고 출력
			if len(front_stack) > 0 {
				ans = append(ans, front_stack[len(front_stack)-1])
				front_stack = front_stack[:len(front_stack)-1]
			} else if len(back_stack) > 0 {
				ans = append(ans, back_stack[0])
				back_stack = back_stack[1:]
			} else {
				ans = append(ans, -1)
			}
		case 4: // 맨 뒤의 정수를 빼고 출력
			if len(back_stack) > 0 {
				ans = append(ans, back_stack[len(back_stack)-1])
				back_stack = back_stack[:len(back_stack)-1]
			} else if len(front_stack) > 0 {
				ans = append(ans, front_stack[0])
				front_stack = front_stack[1:]
			} else {
				ans = append(ans, -1)
			}
		case 5: // 덱에 들어있는 정수의 개수
			ans = append(ans, len(front_stack)+len(back_stack))
		case 6: // 덱이 비어있으면 1, 아니면 0
			if len(front_stack)+len(back_stack) == 0 {
				ans = append(ans, 1)
			} else {
				ans = append(ans, 0)
			}
		case 7: // 맨 앞의 정수를 출력
			if len(front_stack) > 0 {
				ans = append(ans, front_stack[len(front_stack)-1])
			} else if len(back_stack) > 0 {
				ans = append(ans, back_stack[0])
			} else {
				ans = append(ans, -1)
			}
		case 8: // 맨 뒤의 정수를 출력
			if len(back_stack) > 0 {
				ans = append(ans, back_stack[len(back_stack)-1])
			} else if len(front_stack) > 0 {
				ans = append(ans, front_stack[0])
			} else {
				ans = append(ans, -1)
			}
		}
	}

	return ans
}

func main() {
	defer writer.Flush()
	var N int
	fmt.Fscan(reader, &N)
	var commands = make([]command, N)
	for i := 0; i < N; i++ {
		fmt.Fscan(reader, &commands[i].a)
		if commands[i].a == 1 || commands[i].a == 2 {
			fmt.Fscan(reader, &commands[i].b)
		}
	}

	ans := solve(commands)
	for _, a := range ans {
		fmt.Fprintln(writer, a)
	}
}
