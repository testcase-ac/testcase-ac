vertices = 1_001
print(vertices, vertices)

# Close the first cycle by joining the ends of the path.
for vertex in range(vertices - 1):
    print(vertex, vertex + 1)
print(0, vertices - 1)
