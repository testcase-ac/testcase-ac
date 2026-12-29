vertices = 80_000
mid = vertices // 2

print(vertices, vertices)
# Alternate leaves around the center so min- or max-based component
# relabeling repeatedly rescans the growing star.
for dist in range(1, mid + 1):
    if mid + dist < vertices:
        print(mid, mid + dist)
    print(mid, mid - dist)
print(0, vertices - 1)
