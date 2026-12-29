import random


def main() -> None:
    rng = random.Random(23238)
    n = 100000
    q = 100000
    print(f"{n} {q}")
    print(" ".join(str(i) for i in range(1, n + 1)))
    out = []
    for _ in range(q):
        l = rng.randint(1, n)
        r = rng.randint(1, n)
        if l > r:
            l, r = r, l
        out.append(f"{l} {r}")
    print("\n".join(out))


if __name__ == "__main__":
    main()
