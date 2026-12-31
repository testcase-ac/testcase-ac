import random


def main() -> None:
    # Target exponential O(C(N, N/2)) brute-force DFS without meet-in-the-middle.
    rng = random.Random(1044)
    n = 36
    max_score = 10**15
    a = [rng.randint(1, max_score) for _ in range(n)]
    b = [rng.randint(1, max_score) for _ in range(n)]
    print(n)
    print(" ".join(map(str, a)))
    print(" ".join(map(str, b)))


if __name__ == "__main__":
    main()
