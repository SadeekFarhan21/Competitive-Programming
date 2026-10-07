import json, random

random.seed(1616)
BIG = 10**9


def fmt(cases):
    out = [str(len(cases))]
    for bids, total in cases:
        out.append(f"{len(bids)} {total}")
        out.extend(" ".join(map(str, b)) for b in bids)
    return "\n".join(out) + "\n"


def case(n, total, prices, shares, times, id_hi=None):
    ids = random.sample(range(id_hi or max(n, 1) * 3), n)
    return ([[i, random.randint(*prices), random.randint(*shares), random.randint(*times)] for i in ids], total)


tests = [
    fmt([([[1, 5, 5, 0], [2, 7, 8, 1], [3, 7, 1, 5], [4, 10, 2, 2]], 3)]),
    fmt([([], 10), ([[1, 5, 1, 0], [2, 6, 1, 0]], 0)]),
    fmt([([[1, 10, 100, 0], [2, 9, 1, 0]], 50), ([[1, 10, 3, 0], [2, 9, 2, 0], [3, 8, 1, 0]], 5)]),
    fmt([([[1, 10, 3, 0], [2, 9, 2, 0]], 100)]),
    fmt([([[1, 5, 9, 3], [2, 5, 9, 1], [3, 5, 9, 2]], 2)]),
    fmt([([[1, 5, 1, 0], [2, 5, 5, 1], [3, 1, 1, 0]], 7), ([[1, 5, 1, 0], [2, 5, 5, 1], [3, 1, 1, 0]], 5)]),
    fmt([([[9, 5, 3, 7], [4, 5, 3, 7]], 1), ([[BIG, BIG, BIG, BIG], [0, BIG, 1, BIG]], 1)]),
    fmt([case(random.randint(0, 8), random.randint(0, 20), (0, 3), (1, 4), (0, 3)) for _ in range(500)]),
    fmt([case(random.randint(1, 30), random.randint(0, 200), (0, 10), (1, 20), (0, 50)) for _ in range(500)]),
    fmt([case(random.randint(1, 30), random.randint(0, 60), (5, 5), (1, 10), (0, 5)) for _ in range(300)]),
    fmt([case(1000, random.randint(0, 50000), (0, BIG), (1, 100), (0, BIG), BIG) for _ in range(20)]),
    fmt([case(100000, 1000000, (7, 7), (1, 30), (0, 1000))]),
    fmt([case(100000, 1000000, (0, 50), (1, BIG), (0, BIG), BIG)]),
    fmt([case(100000, 999999, (1, 3), (1, 20), (0, 100))]),
]
print(json.dumps(tests))
