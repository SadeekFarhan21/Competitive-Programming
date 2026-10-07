import json, random

random.seed(1717)
MAXP = 10**9


def fmt(cases):
    out = [str(len(cases))]
    for a, k in cases:
        out.append(f"{len(a)} {k}")
        out.append(" ".join(map(str, a)))
    return "\n".join(out) + "\n"


def rand_case(n, lo, hi, k=None):
    return ([random.randint(lo, hi) for _ in range(n)], k or random.randint(1, n))


def walk(n, k, start, step):
    a, p = [], start
    for _ in range(n):
        p = min(MAXP, max(1, p + random.randint(-step, step)))
        a.append(p)
    return (a, k)


tests = [
    fmt([([1, 9, 6, 7, 5, 8], 3)]),
    fmt([([5, 1, 4], 1), ([7], 1)]),
    fmt([([1, 9, 6, 7, 5, 8], 6)]),
    fmt([([1, 2, 3, 4, 5], 2), ([10, 7, 4, 1], 2), ([10, 7, 4, 1], 3)]),
    fmt([([9, 1, 20, 18, 30], 4), ([100, 1, 5, 4, 3], 3)]),
    fmt([([MAXP, 1, MAXP], 2), ([MAXP] * 5, 3)]),
    fmt([rand_case(random.randint(1, 8), 1, 5) for _ in range(500)]),
    fmt([rand_case(random.randint(1, 30), 1, 1000) for _ in range(500)]),
    fmt([walk(n, random.randint(1, n), 500, 30) for n in [random.randint(1, 60) for _ in range(300)]]),
    fmt([rand_case(1000, 1, MAXP) for _ in range(20)]),
    # big tests keep prices small so the output stays under CPH-NG's size limit
    fmt([walk(100000, 50000, 500000, 1000)]),
    fmt([rand_case(100000, 1, 999999, 2)]),
    fmt([rand_case(100000, 1, 999999, 99999)]),
    fmt([(list(range(100000, 0, -1)), 777)]),
]
print(json.dumps(tests))
