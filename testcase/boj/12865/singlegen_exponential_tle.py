import random


def main():
    # Catch unmemoized O(2^N) recursion (both unpruned and weight-pruned)
    # even in fast languages like C++, while keeping O(N * K) and
    # O(N * sum(V)) DP tiny for valid solutions.
    n = 40
    rng = random.Random(12865)
    items = [(rng.randint(1, 30), rng.randint(1, 100)) for _ in range(n)]
    total_w = sum(w for w, _ in items)
    # Capacity above half of total_w leaves most subsets feasible,
    # while staying below total_w to avoid trivial take-all shortcuts.
    k = int(total_w * 0.65)

    print(n, k)
    for w, v in items:
        print(w, v)


if __name__ == "__main__":
    main()
