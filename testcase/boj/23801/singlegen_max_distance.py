"""Max-distance chain graph for BOJ 23801.

Bug classes targeted:
- Insufficient infinity sentinel (e.g., 1e9, INT_MAX, 1e10, 1e11) when total
  shortest walk distance X -> Y -> Z approaches 2 * (N - 1) * max(w) ~= 2e11.
- 32-bit integer overflow in shortest-path distance accumulation.
"""

import sys


def main() -> None:
    n = 100000
    w = 1000000
    out = [f"{n} {n - 1}"]
    out.extend(f"{i} {i + 1} {w}" for i in range(1, n))
    # X=1, Z=2, Y=n forces X -> n -> 2 with total distance 199,997,000,000.
    out.append("1 2")
    out.append("1")
    out.append(str(n))
    sys.stdout.write("\n".join(out) + "\n")


if __name__ == "__main__":
    main()
