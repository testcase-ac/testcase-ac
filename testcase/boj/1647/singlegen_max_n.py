import random
import sys


def main():
    # Maximum stated N (100,000) with a sparse connected simple graph and cycles.
    # Catches DSU/graph array bounds sized below N (e.g., 10,001 or 1-indexed 100,000)
    # without making M unnecessarily huge.
    rng = random.Random(1647)
    n = 100_000
    extra_edges = 5_001

    edges = []
    edge_set = set()

    # Random spanning tree guarantees connectivity and shallow expected depth.
    for v in range(2, n + 1):
        u = rng.randint(1, v - 1)
        a, b = (u, v) if u < v else (v, u)
        edge_set.add((a, b))
        edges.append((a, b, rng.randint(1, 1000)))

    # Add distinct non-tree edges so cycles are present.
    while len(edge_set) < n - 1 + extra_edges:
        u = rng.randint(1, n)
        v = rng.randint(1, n)
        if u == v:
            continue
        a, b = (u, v) if u < v else (v, u)
        if (a, b) in edge_set:
            continue
        edge_set.add((a, b))
        edges.append((a, b, rng.randint(1, 1000)))

    # Relabel vertices randomly and shuffle edge order.
    perm = list(range(1, n + 1))
    rng.shuffle(perm)
    rng.shuffle(edges)

    lines = [f"{n} {len(edges)}\n"]
    lines.extend(f"{perm[u - 1]} {perm[v - 1]} {w}\n" for u, v, w in edges)
    sys.stdout.write("".join(lines))


if __name__ == "__main__":
    main()
