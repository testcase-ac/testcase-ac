# A single ripe corner in an open grid stresses repeated DFS distance updates.
size = 100
print(size, size)
print(1, *([0] * (size - 1)))
for _ in range(size - 1):
    print(*([0] * size))
