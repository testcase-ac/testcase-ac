n = int(input())
if(n < 10):
    n*=10
n_orig = n
cnt = 1
n = ((n%10)*10) +((n%10+n//10)%10)
while n != n_orig:
    n = ((n%10)*10) +((n%10+n//10)%10)
    cnt += 1

print(cnt)
