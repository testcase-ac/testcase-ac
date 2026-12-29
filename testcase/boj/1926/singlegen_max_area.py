# Max-size fully filled canvas (1 component of area 250,000) to catch missing
# or insufficient recursion limits in DFS, area overflow/bounds bugs, and slow traversal.
n, m = 500, 500
print(n, m)
row = " ".join("1" for _ in range(m))
for _ in range(n):
    print(row)
