import sys


def main():
    # TLE case for O(k^2) deletion (e.g., Java PriorityQueue.remove(Object),
    # linear-scan min/max search, or sorted-array front insert/erase).
    # Inserting M..1 descending keeps a binary max-heap in exact descending
    # order, so deleting the min forces remove(min) to scan the full heap.
    # Alternating D 1 and D -1 also keeps both heaps/vectors busy and leaves
    # a single non-empty element (M // 2).
    m = 300_000
    k = 2 * m - 1

    out = [f"1\n{k}\n"]
    out.extend(f"I {i}\n" for i in range(m, 0, -1))
    out.extend("D 1\n" if i % 2 == 0 else "D -1\n" for i in range(m - 1))
    sys.stdout.write("".join(out))


if __name__ == "__main__":
    main()
