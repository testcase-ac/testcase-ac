TYPES = [
    "ENFJ", "ENFP", "ENTJ", "ENTP",
    "ESFJ", "ESFP", "ESTJ", "ESTP",
    "INFJ", "INFP", "INTJ", "INTP",
    "ISFJ", "ISFP", "ISTJ", "ISTP",
]

N = 100000

# Place 15 types twice before filling the rest with ISTP so the first
# 30 elements have no triple of distance 0 (even after sorting), defeating
# O(N^3) loops without the N > 32 pigeonhole shortcut even with early exit.
people = TYPES[:15] * 2 + ["ISTP"] * (N - 30)

print(1)
print(N)
print(" ".join(people))
