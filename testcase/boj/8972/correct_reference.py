import sys
read = sys.stdin.readline

R, C = map(int, read().split())
mtx, A, I = list(), list(), list()
D = [[1, -1], [1, 0], [1, 1], [0, -1], [0, 0], [0, 1], [-1, -1], [-1, 0], [-1, 1]]
for r in range(R):
    mtx.append(list(read().rstrip()))
    for c in range(C):
        if mtx[r][c] == 'R':
            A.append([r, c])
        elif mtx[r][c] == 'I':
            I = [r, c]
move = list(map(int, read().rstrip()))
flag = 0
for idx, m in enumerate(move):
    save, dead = set(), set()
    I[0] += D[m - 1][0]
    I[1] += D[m - 1][1]
    if [I[0], I[1]] in A:
        flag = idx + 1
        break
    for a in A:
        if a[0] > I[0]:
            a[0] -= 1
        elif a[0] < I[0]:
            a[0] += 1
        if a[1] > I[1]:
            a[1] -= 1
        elif a[1] < I[1]:
            a[1] += 1
    if [I[0], I[1]] in A:
        flag = idx + 1
        break
    for a in A:
        if (a[0], a[1]) in save:
            dead.add((a[0], a[1]))
        else:
            save.add((a[0], a[1]))
    A = [list(s) for s in save if s not in dead]
if flag:
    print('kraj', flag)
else:
    mtx = [['.' for _ in range(C)] for _ in range(R)]
    for a in A:
        mtx[a[0]][a[1]] = 'R'
    mtx[I[0]][I[1]] = 'I'
    for mt in mtx:
        for m in mt:
            print(m, end='')
        print()
