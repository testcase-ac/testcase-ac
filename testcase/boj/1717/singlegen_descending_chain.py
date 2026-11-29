depth = 1000
print(depth, depth + 1)

# Linking larger roots to smaller roots builds the chain depth -> ... -> 0.
for element in range(depth, 0, -1):
    print(0, element, element - 1)

print(1, depth, 0)
