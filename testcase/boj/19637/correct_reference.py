import sys


def binary_search(power):
    left, right = 0, len(limits) - 1
    result = 0
    while left <= right:
        mid = (left + right) // 2
        if power <= limits[mid]:
            result = mid
            right = mid - 1
        else:
            left = mid + 1
    return result


titles = []
limits = []
n, m = map(int, sys.stdin.readline().rstrip().split())
for _ in range(n):
    name, limit = sys.stdin.readline().rstrip().split()
    titles.append(name)
    limits.append(int(limit))
    
for _ in range(m):
    power = int(sys.stdin.readline().rstrip())
    idx = binary_search(power)
    print(titles[idx])
