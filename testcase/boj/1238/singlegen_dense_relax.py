# Worst-case stress graph for O(N^2 * M) Dijkstra without stale-entry skipping
# and O(N * (N^2 + M log M)) repeated all-sources Dijkstra to X.
#
# Structure (N = 1000, M = 10000, X = 1000):
# - Tail 998 -> 999 -> 1000 with weight 100 each (and 1000 -> 1 with weight 1),
#   so every node in 1..997 has dist(u, X) >= 200 and settles the entire cluster
#   before popping X.
# - Backbone chain 1 -> 2 -> ... -> L (L = 12) with weight 1, plus 12 -> 998 (weight 1).
# - Every node u in 13..997 has edge u -> 1 (weight 1), so from almost every source
#   the backbone 1..12 is popped in order at distances 1..12.
# - First 728 nodes in 13..997 receive edges from j = 1..12 with weights 102 - 2*j,
#   strictly decreasing their tentative distance (101 - j) on every edge and filling
#   the priority queue with ~9000 stale entries per source (~8.9M pushes/pops total).
# - Remaining nodes receive edge 12 -> u (weight 1) for reachability from X, and the
#   7 leftover edges add extra decreasing relaxations onto the first remaining node.

N = 1000
M = 10000
TAIL = 2
L = 12
CLUSTER_END = N - TAIL  # 998
X = N

edges = []

# Heavy tail to X and return edge to node 1
for u in range(CLUSTER_END, N):
    edges.append((u, u + 1, 100))
edges.append((X, 1, 1))

# Backbone chain 1 -> 2 -> ... -> L and link to tail
for i in range(1, L):
    edges.append((i, i + 1, 1))
edges.append((L, CLUSTER_END, 1))

# Every cluster node in 13..997 returns directly to node 1
others = list(range(L + 1, CLUSTER_END))
for u in others:
    edges.append((u, 1, 1))

# Maximize strictly decreasing relaxations within M = 10000 edges
rem = M - len(edges)
k = (rem - len(others)) // (L - 1)
for u in others[:k]:
    for j in range(1, L + 1):
        edges.append((j, u, 102 - 2 * j))
for u in others[k:]:
    edges.append((L, u, 1))
for j in range(L - 1, 0, -1):
    if len(edges) >= M:
        break
    edges.append((j, others[k], 102 - 2 * j))

print(N, len(edges), X)
for u, v, w in edges:
    print(u, v, w)
