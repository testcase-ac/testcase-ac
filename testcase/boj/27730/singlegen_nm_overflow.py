# Targets 32-bit signed/unsigned integer overflow in the cross-tree term N * M.
# Star trees keep recursion depth at 2 while making N * M = 2^32 (overflows both int32 and uint32).
import sys


def write_star(n: int) -> None:
    lines = [str(n)]
    lines.extend(f"1 {v} 1" for v in range(2, n + 1))
    sys.stdout.write("\n".join(lines) + "\n")


def main() -> None:
    n = 65536
    m = 65536
    write_star(n)
    write_star(m)


if __name__ == "__main__":
    main()
