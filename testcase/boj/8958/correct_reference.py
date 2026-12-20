n = int(input())
for _ in range(n):
    st = input()
    assert(len(st) < 80)
    totalsc = 0
    currsc = 1
    for c in st:
        if c == 'O':
            totalsc += currsc
            currsc += 1
        else:
            currsc = 1
    print(totalsc)
