st = input()
ls = [str(st.find(chr(ord('a')+i))) for i in range(26)]
print(' '.join(ls))
