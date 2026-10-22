import json, random

random.seed(7)


def fmt(cases):
    out = [str(len(cases))]
    for prices, days in cases:
        out += [str(len(prices)), " ".join(map(str, prices)), str(len(days)), " ".join(map(str, days))]
    return "\n".join(out) + "\n"


P = [5, 6, 8, 4, 9, 10, 8, 3, 6, 4]


def all_days(p):
    return list(range(0, len(p) + 2))


tests = [
    fmt([(P, [5])]),
    fmt([(P, list(range(1, 11)))]),
    fmt([([1, 5, 1], [2]), ([3, 1, 9, 2], [3])]),
    fmt([([4, 4, 4], [1, 2, 3]), ([4, 4, 3], [1])]),
    fmt([([2, 1, 3], [2])]),
    fmt([([7], [1])]),
    fmt([(P, [0, 11, -3])]),
    fmt([([1, 2, 8, 9, 1], [1, 2, 3, 4, 5])]),
]
r = []
for _ in range(300):
    n = random.randint(1, 15)
    p = [random.randint(0, 3) for _ in range(n)]
    r.append((p, all_days(p)))
tests.append(fmt(r))
r = []
for _ in range(200):
    n = random.randint(1, 50)
    p = [random.randint(0, 100) for _ in range(n)]
    r.append((p, all_days(p)))
tests.append(fmt(r))
n, q = 200000, 100000
tests.append(fmt([([5] * (n - 1) + [1], list(range(1, q + 1)))]))
tests.append(fmt([([1] + [5] * (n - 1), list(range(n, n - q, -1)))]))
p = [random.randint(0, 10**6) for _ in range(n)]
tests.append(fmt([(p, [random.randint(1, n) for _ in range(q)])]))
tests.append(fmt([(list(range(n, 0, -1)), list(range(1, n + 1, 4)))]))
print(json.dumps(tests))
