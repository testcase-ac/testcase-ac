# Targets O(N * P) and O(N * P^2) solutions that do not reduce coefficients
# modulo X^(P-1) - 1 before evaluating f(1), ..., f(P-1).
import random

N = 1000000
P = 997

rng = random.Random(25025)
coeffs = rng.choices(range(1, P), k=N + 1)

print(N, P)
print(" ".join(map(str, coeffs)))
