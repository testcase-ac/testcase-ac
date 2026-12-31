import random as __otac_random
import sys as __otac_sys
if len(__otac_sys.argv) > 1:
    __otac_random.seed(int(__otac_sys.argv[1]))

from random import randint, random, choice

# Mode targeting duplicate-element bugs (e.g., list-based `add` or `all`+`add`
# without deduplication, paired with `toggle` or `remove` deleting only one copy).
if random() < 0.35:
    target = choice([1, 20]) if randint(0, 4) == 0 else randint(1, 20)
    pool = [target]
    extra_pool = randint(0, 2)
    while len(pool) < 1 + extra_pool:
        y = randint(1, 20)
        if y not in pool:
            pool.append(y)

    ls = []
    copies = randint(2, 4)
    if randint(0, 1) == 0:
        ls.append('all')
        ls.extend([f'add {target}'] * (copies - 1))
    else:
        if randint(0, 2) == 0:
            ls.append('empty')
        ls.extend([f'add {target}'] * copies)

    if len(pool) > 1:
        for _ in range(randint(0, 2)):
            y = choice(pool[1:])
            op = choice(['add', 'remove', 'check', 'toggle'])
            ls.insert(randint(1, len(ls)), f'{op} {y}')

    if randint(0, 3) != 0:
        toggles = 3 if (copies >= 4 and randint(0, 1) == 0) else 1
        ls.extend([f'toggle {target}'] * toggles)
    else:
        ls.append(f'remove {target}')
    ls.append(f'check {target}')

    for _ in range(randint(0, 2)):
        op = choice(['add', 'remove', 'check', 'toggle'])
        ls.append(f'{op} {choice(pool)}')

    print(len(ls))
    for l in ls:
        print(l)
    __otac_sys.exit(0)

# 1 4 2 1
N = randint(1, 10)
op_ls = ['add', 'remove', 'check', 'toggle', 'all', 'empty']
weights = [random() for _ in range(6)]
weight_acc = [sum(weights[:i+1]) for i in range(6)]
ls = []
has_out = False
num_lb = 1
num_ub = randint(1, 20)
sticky_prob = random()
used_num = []
for _ in range(N):
    w = random() * weight_acc[-1]
    op = op_ls[next(i for i in range(6) if w < weight_acc[i])]
    if op in ['add', 'remove', 'check', 'toggle']:
        num = randint(num_lb, num_ub) if (random() < sticky_prob or not used_num) else choice(used_num)
        ls.append(f'{op} {num}')
        used_num.append(num)
    else:
        ls.append(op)
    if op in ['check']:
        has_out = True

if not has_out:
    ls.append(f'check {randint(num_lb, num_ub)}')
    
print(len(ls))
for l in ls:
    print(l)
