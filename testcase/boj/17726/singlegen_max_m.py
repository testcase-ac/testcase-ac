"""Max-M simple graph covering undersized edge-answer arrays (e.g. ans[10005])."""

import random
import sys


def main() -> None:
    rng = random.Random(17726)
    n = 800
    m = 300000
    k = 350

    pairs = [(u, v) for u in range(1, n + 1) for v in range(u + 1, n + 1)]
    rng.shuffle(pairs)
    edges = pairs[:m]

    profits = list(range(1, m + 1))
    rng.shuffle(profits)

    out = [f"{n} {m} {k}"]
    for (u, v), c in zip(edges, profits):
        out.append(f"{u} {v} {c}")
    sys.stdout.write("\n".join(out) + "\n")


if __name__ == "__main__":
    main()
