# Triggers 32-bit signed and unsigned score overflow (true score 4,294,968,499 vs 858,000).
P1, P2, P3 = 4999999, 4999963, 4999961
EXTRA_ROUNDS = 858
N = 3 + EXTRA_ROUNDS

print(N)
print(f"{P1} 4")
print(f"{P2} 4")
print(f"{P3} 4")
for _ in range(EXTRA_ROUNDS):
    print("4 4")
