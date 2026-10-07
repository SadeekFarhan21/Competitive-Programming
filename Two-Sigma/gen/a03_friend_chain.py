import json, random

random.seed(4)


def fmt(cases):
    out = [str(len(cases))]
    for edges in cases:
        out.append(str(len(edges)))
        out.extend(f"{a} {b} {c}" for a, b, c in edges)
    return "\n".join(out) + "\n"


def rand_small(m, ids=9, companies=3):
    return [(random.randint(1, ids), random.randint(1, ids), random.randint(0, companies - 1))
            for _ in range(m)]


def triples(m):
    # components of at most 3 people with ids up to 1e5 -> product <= 1e15
    edges = []
    while len(edges) < m:
        a, b, c = random.sample(range(1, 100001), 3)
        comp = random.randint(0, 10**9)
        edges += [(a, b, comp), (b, c, comp)]
    return edges[:m]


big_ones = [(1, 1, i % 1000) for i in range(100000)] + [(1, 2, 0), (2, 3, 0)]

tests = [
    fmt([[(1, 2, 7), (2, 3, 7), (3, 4, 7)]]),
    fmt([[]]),
    fmt([[(5, 6, 1)]]),
    fmt([[(1, 2, 1), (2, 3, 2), (3, 4, 3)], [(1, 2, 1), (2, 3, 1), (3, 4, 2)]]),
    fmt([[(1, 2, 9), (1, 3, 9), (1, 5, 9)]]),
    fmt([[(1, 2, 1), (2, 3, 1), (100, 200, 2)], [(1, 2, 1), (3, 4, 1), (2, 5, 2)]]),
    fmt([[(1, 2, 4), (3, 4, 4), (4, 5, 4)]]),
    fmt([[(1, 2, 1), (2, 1, 1), (1, 2, 1), (2, 3, 1)], [(1, 2, 1), (2, 3, 1), (3, 1, 1)]]),
    fmt([[(7, 7, 1)], [(7, 7, 1), (2, 3, 1)]]),
    fmt([[(1000, 2000, 5), (2000, 3, 5)], [(10**9, 10**9 - 1, 10**9)]]),
    fmt([rand_small(random.randint(0, 12)) for _ in range(500)]),
    fmt([rand_small(random.randint(1, 20), ids=12, companies=1) for _ in range(300)]),
    fmt([rand_small(random.randint(1, 30), ids=15, companies=5) for _ in range(300)]),
    fmt([big_ones]),
    fmt([triples(100000)]),
    fmt([[(1 + i % 2, 1 + (i + 1) % 2, 0) for i in range(50000)] +
         [(random.randint(3, 10**9), random.randint(3, 10**9), random.randint(1, 10**9)) for _ in range(50000)]]),
]
print(json.dumps(tests))
