s = input()
time = 0
for c in s:
    if 'A' <= c <='C':
        time += 3
    elif 'D' <= c <='F':
        time += 4
    elif 'G' <= c <='I':
        time += 5
    elif 'J' <= c <='L':
        time += 6
    elif 'M' <= c <='O':
        time += 7
    elif 'P' <= c <='S':
        time += 8
    elif 'T' <= c <='V':
        time += 9
    else:
        time += 10
print(time)
