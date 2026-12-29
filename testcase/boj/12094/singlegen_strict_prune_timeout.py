import random
import sys

# Targets strict inequality pruning (< instead of <=) on the upper-bound cut
# (best * 2^remaining <= ans), which forces exploration of ~4x more states
# that can at best tie the already-found maximum tile.
N = 20
POOL = (0, 0, 0, 2, 4, 8, 16)
rng = random.Random(1)

write = sys.stdout.write
write(f"{N}\n")
for _ in range(N):
    row = " ".join(str(rng.choice(POOL)) for _ in range(N))
    write(row + "\n")
