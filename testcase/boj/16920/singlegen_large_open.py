# Targets O(rounds * (N * M)^2) / repeated full-grid BFS solutions that do not
# maintain a per-player frontier queue across expansion rounds.
N = 300
M = 300
P = 2
S = [1, 1]

print(f"{N} {M} {P}")
print(" ".join(map(str, S)))

empty_row = "." * M
for r in range(N):
    if r == 0:
        print("1" + "." * (M - 1))
    elif r == N - 1:
        print("." * (M - 1) + "2")
    else:
        print(empty_row)
