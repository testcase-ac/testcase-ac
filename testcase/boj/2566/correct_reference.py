l=[]
[l.extend(map(int,input().split())) for i in range(9)]
print(max(l))
i=l.index(max(l))
print('%d %d'%(i//9+1,i%9+1))
