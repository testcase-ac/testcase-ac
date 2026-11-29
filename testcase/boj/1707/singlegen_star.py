vertices = 20_000
print(2)

# Starting at leaf 1 puts the center at odd depth.
print(vertices, vertices - 1)
print(1, 2)
for leaf in range(3, vertices + 1):
    print(2, leaf)

print(2, 1)
print(1, 2)
