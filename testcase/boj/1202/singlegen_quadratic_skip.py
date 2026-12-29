# Targets O(N*K), O(N*K log N), and O(N*K log K) greedy implementations that
# repeatedly scan/pop and restore unmatchable jewels (per bag) or bags (per jewel).
# - H light jewels (weight i, value i for 1..H) fit only in the H small bags (capacity i).
# - H heavy, higher-value jewels (weight H+1, value H+i for 1..H) fit only in the
#   H large bags (capacity H+i).
# Every small bag skips all H heavy jewels; every heavy jewel skips all H small bags.
# Every value is a positive integer and every bag matches a jewel (answer = 2*H^2 + H).
import sys

H = 100_000
N = 2 * H
K = 2 * H

out = sys.stdout.write
out(f"{N} {K}\n")

# Light jewels: weight i, value i (1..H)
for i in range(1, H + 1):
    out(f"{i} {i}\n")

# Heavy, higher-value jewels: weight H+1, value H+i (1..H)
heavy_weight = H + 1
for i in range(1, H + 1):
    out(f"{heavy_weight} {H + i}\n")

# Small bags: capacity 1..H (fit only light jewels)
for i in range(1, H + 1):
    out(f"{i}\n")

# Large bags: capacity H+1..2H (fit all jewels)
for i in range(1, H + 1):
    out(f"{H + i}\n")
