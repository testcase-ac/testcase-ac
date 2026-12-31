import sys


def main():
    # Trigger TLE on solutions without fast I/O (e.g., C++ omitting
    # ios::sync_with_stdio(false) and cin.tie(nullptr)), where every output
    # command is flushed on the next read within N <= 2,000,000.
    n_push = 2
    n_queries = 1_499_998
    n = n_push + n_queries

    w = sys.stdout.write
    w(f"{n}\n")
    w("push 1\n")
    w("push 2\n")

    cycle = "front\nback\nsize\nempty\n"
    cycle_len = 4
    block = cycle * 1000
    block_cmds = cycle_len * 1000

    full_blocks, rem = divmod(n_queries, block_cmds)
    for _ in range(full_blocks):
        w(block)

    full_cycles, tail = divmod(rem, cycle_len)
    if full_cycles:
        w(cycle * full_cycles)
    if tail:
        w("".join(("front\n", "back\n", "size\n", "empty\n")[:tail]))


if __name__ == "__main__":
    main()
