# Targets O(sum(deg(u)^2)) DFS implementations that rescan adjacency lists
# from index 0 after backtracking instead of tracking a per-vertex cursor.
import sys

N = 100000
out = [f"{N} {N - 1} 1"]
out.extend(f"1 {v}" for v in range(2, N + 1))
sys.stdout.write("\n".join(out) + "\n")
