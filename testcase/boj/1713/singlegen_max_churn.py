import random

# Full-scale N=20, R=1000 churn across all 100 student IDs (1..100).
# Targets buffer size limits (< 1000), N=20 frame bounds, and ID=100 bounds.
rng = random.Random(1713)
n = 20
r = 1000
recs = list(range(1, 101)) + [rng.randint(1, 100) for _ in range(r - 100)]
rng.shuffle(recs)

print(n)
print(r)
print(" ".join(map(str, recs)))
