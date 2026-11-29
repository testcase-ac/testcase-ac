rows = columns = 1_000
queries = 10_000
middle = columns // 2
print(rows, columns, queries)

# Alternating brightness makes every full-height average exactly 8.
for row in range(rows):
    print(" ".join(["7" if row % 2 == 0 else "9"] * columns))

for i in range(queries):
    left = 2 + i * 137 % (middle - 1)
    right = middle + 1 + i * 173 % (columns - middle)
    print(1, left, rows, right)
