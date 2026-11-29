count = 2_500_000
batch = 10_000

# Stream one line without storing millions of strings at once.
for start in range(0, count, batch):
    stop = min(start + batch, count)
    print(" ".join(map(str, range(start, stop))), end=" " if stop < count else "\n")
