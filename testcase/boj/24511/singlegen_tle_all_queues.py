# Maximum-size all-queues case to catch O(N * M) simulation (TLE).
import sys

N = 100000
M = 100000
STRIDE = 48271  # coprime with 100000

a = " ".join(["0"] * N)
b = " ".join(str((i * STRIDE) % N + 1) for i in range(1, N + 1))
c = " ".join(str((i * STRIDE) % M + 1 + N) for i in range(1, M + 1))

sys.stdout.write(f"{N}\n{a}\n{b}\n{M}\n{c}\n")
