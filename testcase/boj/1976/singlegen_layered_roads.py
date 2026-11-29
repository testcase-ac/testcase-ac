# Start at the lone last city. Each earlier layer triples duplicate BFS visits.
layers = [layer for layer in range(16) for _ in range(3)] + [16]
print(len(layers))
print(2)
for layer in layers:
    print(*(int(abs(layer - other) == 1) for other in layers))
print(len(layers), 1)
