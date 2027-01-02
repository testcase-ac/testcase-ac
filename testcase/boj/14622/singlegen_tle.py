# Max-scale TLE case: 50,000 rounds of distinct large primes followed by 50,000 rounds of composites.
# Targets O(N^2) linear lookup, repeated full sorting/selection per non-prime, and unstopped trial division.
LIMIT = 5_000_000
PRIME_ROUNDS = 50_000
COMPOSITE_ROUNDS = 50_000
NEED = PRIME_ROUNDS * 2

sieve = bytearray(b"\x01") * LIMIT
sieve[0:2] = b"\x00\x00"
for i in range(2, int(LIMIT**0.5) + 1):
    if sieve[i]:
        sieve[i * i : LIMIT : i] = b"\x00" * ((LIMIT - 1 - i * i) // i + 1)

primes = []
for x in range(LIMIT - 1, 1, -1):
    if sieve[x]:
        primes.append(x)
        if len(primes) == NEED:
            break

out = [str(PRIME_ROUNDS + COMPOSITE_ROUNDS)]
for i in range(PRIME_ROUNDS):
    out.append(f"{primes[2 * i]} {primes[2 * i + 1]}")
out.extend(["4 4"] * COMPOSITE_ROUNDS)
print("\n".join(out))
