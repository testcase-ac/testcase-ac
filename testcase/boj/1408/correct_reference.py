def t(a):
	a = [int(i) for i in a.split(':')]
	return a[0]*3600+a[1]*60+a[2]

def trev(a):
	return '%02d:%02d:%02d' % (a//3600, (a%3600)//60, a%60)

a = t(input())
b = t(input())
if b > a:
	print(trev(b-a))
else:
	print(trev(b-a+86400))
