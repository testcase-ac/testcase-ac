from itertools import chain

# The increasing prefix is an LIS. The descending suffix is smaller than
# every prefix value and forces a backward linear search to scan all tails.
half = 75_000
print(2 * half)
print(*chain(range(half + 1, 2 * half + 1), range(half, 0, -1)))
