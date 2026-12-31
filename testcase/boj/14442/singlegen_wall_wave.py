# Large diagonal wall band targeting duplicate wall-state pushes when BFS checks
# visit[ny][nx][wall] instead of visit[ny][nx][wall + 1] before pushing (ny, nx, wall + 1).
# All cells on r + c == D are reached simultaneously at wall = 0, then enter a solid
# thickness-K wall band where parity prevents visit[ny][nx][wall] from being set.
N = 600
M = 600
K = 10
D = N - 1

print(N, M, K)
for r in range(N):
    lo = D + 1 - r
    hi = D + K - r
    row = ["0"] * M
    c_start = max(0, lo)
    c_end = min(M - 1, hi)
    if c_start <= c_end:
        row[c_start : c_end + 1] = ["1"] * (c_end - c_start + 1)
    print("".join(row))
