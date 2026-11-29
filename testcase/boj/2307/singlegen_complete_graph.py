from itertools import combinations

cities = 100
print(cities, cities * (cities - 1) // 2)

# Closing the direct road forces a two-road detour.
for a, b in combinations(range(1, cities + 1), 2):
    print(a, b, 1)
