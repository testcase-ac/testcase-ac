# All framed students exceed count 100 (tied at 499) before eviction at R=1000.
# Targets sentinel bugs such as initializing min_rec = 100 or min_time = 100.
n = 2
recs = [100, 1] + [100, 1] * 498 + [2, 3]

print(n)
print(len(recs))
print(" ".join(map(str, recs)))
