from itertools import islice

vertices = 10_000
edges = 100_000
print(vertices, edges)

# Increasing weights force Kruskal to process the chain in order.
for a in range(1, vertices - 1):
    print(a, a + 1, a)

# Cycle edges near the start of the chain require long root searches
# in a union-find without path compression or union by rank.
cycle_pairs = ((a, b) for a in range(1, 501) for b in range(a + 2, 501))
for a, b in islice(cycle_pairs, edges - (vertices - 1)):
    print(a, b, vertices)

# The heaviest edge connects the final vertex after all the cycle edges.
print(vertices - 1, vertices, vertices + 1)
