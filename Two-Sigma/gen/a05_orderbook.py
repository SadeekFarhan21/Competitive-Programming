import json, random

random.seed(1801)


def fmt(cases):
    out = [str(len(cases))]
    for orders in cases:
        out.append(str(len(orders)))
        out += [f"{p} {a} {t}" for p, a, t in orders]
    return "\n".join(out) + "\n"


def rand_case(n, maxp, maxa):
    return [(random.randint(1, maxp), random.randint(1, maxa), random.randint(0, 1)) for _ in range(n)]


tests = [
    fmt([[(10, 5, 0), (15, 2, 1), (25, 1, 1), (30, 4, 0)]]),
    fmt([[(7, 1000000000, 1), (15, 3, 0), (5, 999999995, 0), (5, 1, 1)]]),
    fmt([[]]),
    fmt([[(5, 3, 0)], [(5, 3, 1)]]),
    fmt([[(5, 3, 0), (5, 3, 1)], [(5, 3, 1), (5, 2, 0)]]),
    fmt([[(4, 3, 0), (5, 3, 1)]]),
    fmt([[(30, 5, 1), (20, 1, 1), (10, 1, 1), (25, 3, 0)],
         [(30, 5, 1), (20, 1, 1), (10, 1, 1), (25, 3, 0), (25, 1, 1)]]),
    fmt([[(10, 2, 0), (20, 2, 0), (15, 3, 1)], [(10, 2, 0), (20, 2, 0), (15, 3, 1), (16, 1, 0)]]),
    fmt([[(1, 10**9, 0), (2, 10**9, 0), (3, 10**9, 0)]]),
    fmt([rand_case(random.randint(0, 20), 8, 6) for _ in range(400)]),
    fmt([rand_case(random.randint(0, 20), 8, 10**9) for _ in range(200)]),
    fmt([rand_case(random.randint(1, 300), 100, 1000) for _ in range(50)]),
    fmt([rand_case(100000, 1000, 10**9)]),
    fmt([[(i + 1, 10**9, 1) for i in range(50000)] + [(10**9, 10**9, 0) for _ in range(50000)]]),
]
print(json.dumps(tests))
