def s(n):
    if n==3:
        return ['  *  ',' * * ','*****']
    else:
        t=s(n//2)
        a=[]
        for i in range(len(t)):
            a.append(' '*(n//2)+t[i]+' '*(n//2))
        for i in range(len(t)):
            a.append(t[i]+' '+t[i])
        return a
for j in s(int(input())):
    print(j)
