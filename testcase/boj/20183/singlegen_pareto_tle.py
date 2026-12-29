# Targets Pareto-front Dijkstra ordered by (max_edge, total_cost) without
# binary search on the bottleneck weight.
#
# Graph (K = 25000, N = K + 2 = 25002, M = 2*K = 50000, A = 1, B = N, C = 2*K + 1):
# - Fan edges (1, j + 2) with weight j + 3 for j = 0..K-1.
# - Chain edges (j + 2, j + 3) with weight 2 for j = 0..K-2.
# - Final edge (K + 1, N) with weight K - 1.
#
# Each wave j starts at vertex j + 2 with max_edge = j + 3 and total = j + 3,
# strictly beating wave j - 1's cost (j + 4) at j + 2 and every later vertex
# along the chain. Wave 0 reaches K + 1 with total 2*K + 1 == C, while only
# wave K - 1 can cross (K + 1, N) within budget C (answer = K + 2 = 25002).
# Thus even with early exit on B, Pareto-Dijkstra performs K*(K + 1)/2 + 2 =
# 312,512,502 heap pops and pushes (TLE even in C++ -O2 under the 5s TL),
# while binary-search Dijkstra runs in O(M log N log W) (~0.1s in C++).

import sys


def main() -> None:
    K = 25000
    N = K + 2
    M = 2 * K
    A = 1
    B = N
    C = 2 * K + 1

    out = [f"{N} {M} {A} {B} {C}"]
    out.extend(f"1 {j + 2} {j + 3}" for j in range(K))
    out.extend(f"{j + 2} {j + 3} 2" for j in range(K - 1))
    out.append(f"{K + 1} {N} {K - 1}")
    sys.stdout.write("\n".join(out) + "\n")


if __name__ == "__main__":
    main()
