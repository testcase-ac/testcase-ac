n = int(input())

s = input()
assert(len(s) == n)
print(sum(int(i) for i in s))
