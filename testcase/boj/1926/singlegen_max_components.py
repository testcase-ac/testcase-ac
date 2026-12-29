# Max-size checkerboard (125,000 components of area 1) to catch undersized
# component-count arrays (e.g., fixed size 25001) and O(components^2) solutions.
n, m = 500, 500
print(n, m)
row_even = " ".join("1" if j % 2 == 0 else "0" for j in range(m))
row_odd = " ".join("0" if j % 2 == 0 else "1" for j in range(m))
for i in range(n):
    print(row_even if i % 2 == 0 else row_odd)
