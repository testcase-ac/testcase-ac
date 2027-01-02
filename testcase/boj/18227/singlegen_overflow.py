# Targets signed and unsigned 32-bit integer overflow in depth[A] * subtree_fills
# (max possible answer is ~4e10 with N, Q <= 200,000) on both interior and leaf nodes.
def main() -> None:
    n = 65537
    capital = 1
    fills = 65537

    out = [f"{n} {capital}"]
    for i in range(1, n):
        out.append(f"{i} {i + 1}")
    out.append(str(fills + 2))
    out.extend([f"1 {n}"] * fills)
    out.append(f"2 {n - 1}")
    out.append(f"2 {n}")
    print("\n".join(out))


if __name__ == "__main__":
    main()
