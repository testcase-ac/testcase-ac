s = input()
up, und = False, False
ls = [0]
for i, c in enumerate(s):
    if c.isupper():
        up = True
        ls.append(i)
    elif c == '_':
        und = True

if up and und:
    print('Error!')
    exit(0)

st = []
if up:
    ls.append(len(s))
    for i in range(1, len(ls)):
        st.append(s[ls[i-1]:ls[i]])
        if not st[-1] or st[0][0].isupper():
            print('Error!')
            exit(0)
else:
    st = s.split('_')
    if not all(st):
        print('Error!')
        exit(0)

if up:
    print('_'.join(i.lower() for i in st))
else:
    st = [st[0]] + [i[0].upper() + i[1:] for i in st[1:]]
    print(''.join(st))
