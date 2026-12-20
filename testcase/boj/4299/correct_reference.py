a,b=map(int,input().split())
c = a-b
if a < b or c%2 or a-c//2<0:
    print(-1)
else:
    print(max(c//2,a-c//2),min(c//2,a-c//2))
