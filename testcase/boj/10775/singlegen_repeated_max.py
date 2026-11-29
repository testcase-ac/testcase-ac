import sys

gates = 50_000
planes = gates
print(gates)
print(planes)

# Repeated lookups traverse a growing chain without path compression.
sys.stdout.write(f"{gates}\n" * planes)
