nodes = 50_000
queries = 10_000
print(nodes)
for node in range(1, nodes):
    print(node, node + 1)

# Query adjacent nodes near the deep end of the chain.
print(queries)
for node in range(nodes, nodes - queries, -1):
    print(node - 1, node)
