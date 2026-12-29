def main():
    n = 729  # 3^6: forces full 9-ary recursion without exceeding fast I/O headroom
    print(n)
    rows = [" ".join(str((i + j) % 3 - 1) for j in range(n)) for i in range(3)]
    for i in range(n):
        print(rows[i % 3])


if __name__ == "__main__":
    main()
