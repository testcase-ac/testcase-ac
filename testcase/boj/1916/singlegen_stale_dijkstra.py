# Targets Dijkstra implementations that omit the stale-entry check
# (e.g. `if (cur.w > dist[cur.u]) continue;`), with or without early exit.
# 50,000 decreasing-weight parallel edges 1 -> 2 push 50,000 entries for
# node 2 into the priority queue; 50,000 outgoing edges 2 -> 3 at max cost
# ensure every stale pop of node 2 precedes node 3, causing ~2.5e9 edge scans.
HALF = 50_000
print(3)
print(HALF * 2)
for w in range(HALF, 0, -1):
    print(1, 2, w)
for _ in range(HALF):
    print(2, 3, 99_999)
print(1, 3)
