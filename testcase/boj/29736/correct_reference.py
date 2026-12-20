A, B = map(int, input().split())
K, X = map(int, input().split())

ans = 0
for i in range(A, B + 1):
    if abs(i - K) <= X:
        ans += 1

print(ans if ans > 0 else 'IMPOSSIBLE')
