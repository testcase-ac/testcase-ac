from statistics import mean
input()
ls = [int(i) for i in input().split()]
print(mean(ls) / max(ls) * 100)
