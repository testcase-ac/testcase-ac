chain_vertices = 3_000
hub = 1
start = chain_vertices + 1
sink = start + 1
parallel_edges = 6_000

print(sink, 2 * chain_vertices - 1 + parallel_edges)
print(start)

# The weight-1 chain runs from start down to vertex 2.
for vertex in range(start, 2, -1):
    print(vertex, vertex - 1, 1)

# A heap keyed by edge weight and then source visits these weight-2
# edges in increasing source order. Each edge then improves the hub
# distance and can queue all of its outgoing edges again.
for vertex in range(2, start + 1):
    print(vertex, hub, 2)
for _ in range(parallel_edges):
    print(hub, sink, 1)
