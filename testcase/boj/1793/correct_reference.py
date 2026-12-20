dp = [1,1,3]
while len(dp) <= 250:
	dp.append(dp[-1]+2*dp[-2])
import sys
for line in sys.stdin:
	n = int(line)
	print(dp[n])
