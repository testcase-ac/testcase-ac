size = 1000
empty_row = "0" * size

print(size, size, 0)
# Block both neighbors of the school and leave the rest of the grid open.
print("SX" + empty_row[2:])
print("X" + empty_row[1:])
for _ in range(size - 3):
    print(empty_row)
print(empty_row[:-1] + "H")
