import re
n = int(input())
input()
print(sum(max((len(i)-1)//2-n+1, 0) for i in re.findall('I(?:OI)+', input())))
