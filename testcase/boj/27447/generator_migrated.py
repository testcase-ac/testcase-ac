import random
import sys

if len(sys.argv) > 1:
    random.seed(int(sys.argv[1]))

ranset = random.randint

Type = ranset(1, 10)
N, M = 0, 0

if Type <= 7:
    N = ranset(1, 7)
    M = ranset(1, 6)
    time = ranset(0, 6)
    times = []
    for _ in range(N):
        time += ranset(1, M * 2)
        times.append(time)
    sys.stdout.write(f"{N} {M}\n" + " ".join(map(str, times)) + "\n")
else:
    N = ranset(1, 1000000)
    if Type <= 9:
        M = ranset(1, 50)
    else:
        M = ranset(1, 1000000)
    if N > 500000:
        excluded = set(random.sample(range(1, 1000001), 1000000 - N))
        times = [x for x in range(1, 1000001) if x not in excluded]
    else:
        times = random.sample(range(1, 1000001), N)
        times.sort()
    sys.stdout.write(f"{N} {M}\n" + " ".join(map(str, times)) + "\n")
