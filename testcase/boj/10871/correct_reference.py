arr = input().split()
x = int(arr[1])

ls = map(int, input().split())
for item in ls:
    if item < x:
        print(item, end=' ')
