_, _ = map(int, input().split())
s = input()

to_find = 0

while True:
    cnt = 0
    found = False
    for i in range(len(s)):
        if s[i] != '*':
            continue
        if cnt < to_find:
            cnt += 1
            continue
        found = True
        break
    if not found:
        break
    else:
        to_find += 1
    # print(f'at to_find: {to_find}, s = {s}, i: {i}')
    st = i - 1
    ed = i + 1
    brac = 0
    while st >= 0:
        # print(f"st: {st}, brac: {brac}")
        if s[st] == '(':
            if brac == 0:
                break
            brac -= 1
        elif s[st] == ')':
            brac += 1
        elif (s[st] == '*' or s[st] == '+') and brac == 0:
            break
        st -= 1
    brac = 0
    while ed < len(s):
        if s[ed] == '(':

            brac += 1
        elif s[ed] == ')':
            if brac == 0:
                break
            brac -= 1
        elif (s[ed] == '*' or s[ed] == '+') and brac == 0:
            break
        ed += 1
    # print(f"st: {st}, ed: {ed}")
    s = s[:st + 1] + '(' + s[st + 1:ed] + ')' + s[ed:]

print(len(s))
print(s)
        
