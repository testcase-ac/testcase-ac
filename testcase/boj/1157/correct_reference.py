s = input().upper()
d = {i:0 for i in 'QWERTYUIOPASDFGHJKLZXCVBNM'}
for c in s:
    d[c] += 1
maxchar = 'a'
maxcount = 0
isdouble = False
for char, count in d.items():
    if count > maxcount:
        maxcount = count
        maxchar = char
        isdouble = False
    elif count == maxcount:
        isdouble = True
if isdouble:
    print('?')
else:
    print(maxchar)
