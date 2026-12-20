ls = [int(i) for i in input().split()]
if ls == list(range(1, 9)):
    print("ascending")
elif ls == list(range(8,0,-1)):
    print("descending")
else:
    print("mixed")
