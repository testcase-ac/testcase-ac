import sys
from math import factorial
sys.set_int_max_str_digits(0)
s = str(factorial(int(input())))[::-1]
for i in s:
	if i != '0':
		print(i)
		exit(0)
