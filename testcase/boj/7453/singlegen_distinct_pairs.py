# Generate a max-scale case where all n^2 pairwise sums in A+B and in C+D
# are distinct across a wide range within [-2^28, 2^28], catching solutions
# that materialize two full hash maps / Counter dicts of all n^2 sums (MLE).
# C+D is kept strictly increasing and matches -(A+B) so O(n^2 log n) sort +
# binary search reference solutions stay well within 20% of the time limit.
n = 4000
step = 131072
print(n)
for i in range(n):
    a = (i - 2000) * step
    b = i * 31 + 1
    r = n - 1 - i
    c = -(r - 2000) * step
    d = -(r * 31 + 1)
    print(f"{a} {b} {c} {d}")
