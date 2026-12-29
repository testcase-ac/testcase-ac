import random

N = 50
LO = 90_000_000
HI = 100_000_000

rng = random.Random(16398)
c = [[0] * N for _ in range(N)]
for i in range(N):
    for j in range(i + 1, N):
        w = rng.randint(LO, HI)
        c[i][j] = w
        c[j][i] = w

print(N)
for row in c:
    print(" ".join(map(str, row)))
