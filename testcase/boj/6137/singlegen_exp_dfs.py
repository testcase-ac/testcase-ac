def main():
    # Alternating outer pairs force O(2^(N/2)) branching for unmemoized DFS
    # even with run-length collapsing, and DC breaks symmetry against
    # palindrome or always-left tie-breaking shortcuts.
    s = "AB" * 25 + "DC" + "BA" * 25
    print(len(s))
    for c in s:
        print(c)


if __name__ == "__main__":
    main()
