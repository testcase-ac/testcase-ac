rows = 10
columns = 100
print(rows, columns, rows * columns)
for row in range(1, rows + 1):
    for column in range(1, columns + 1):
        print(row, column)
