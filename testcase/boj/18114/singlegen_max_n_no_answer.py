# Max-N (5000) no-answer case targeting O(N^3) brute-force and unhalved O(N^2 log N) solutions.
# All weights are distinct even integers in [2, 10000] and C = 30001 is odd, so no 1/2/3-sum equals C.
# Furthermore, w[i] + 2 * w[j] <= 29998 < C for all i, j, so basic bound pruning does not trigger early.

n = 5000
c = 30001
print(n, c)
print(" ".join(str(2 * i) for i in range(1, n + 1)))
