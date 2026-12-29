N = 500
ROUNDS = 250

# Route the reachable negative cycle through 2 <-> 3 instead of vertex 1
# so a `dist[1] < 0` guard cannot mask 32-bit signed overflow in Bellman-Ford.
# Each scan can traverse the cycle 250 times, decreasing dist by 5,000,000.
print(N, 1 + 2 * ROUNDS)
print(1, 2, 0)
for _ in range(ROUNDS):
    print(2, 3, -10000)
    print(3, 2, -10000)
