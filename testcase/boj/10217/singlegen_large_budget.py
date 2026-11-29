budget = 10000
choices = 10
fanout = 128

print(1)
print(6, budget, 3 * choices + fanout)

# Three legs give airport 4 a distinct cost and time for each of 1,000 routes.
# A faster route always costs more, so none of these routes dominates another.
for airport, base_cost, step in ((1, 8900, 100), (2, 1, 10), (3, 1, 1)):
    for choice in range(choices):
        print(airport, airport + 1, base_cost + step * choice, 1 + step * (choices - 1 - choice))

# Every route can afford any of these tickets. Airport 6 has no incoming tickets.
for duration in range(1, fanout + 1):
    print(4, 5, 1, duration)
