import json, random

random.seed(1414)
MAXP = 10**9


def fmt(cases):
    out = [str(len(cases))]
    for a in cases:
        out.append(str(len(a)))
        out.append(" ".join(map(str, a)))
    return "\n".join(out) + "\n"


def rand_case(n, lo, hi):
    return [random.randint(lo, hi) for _ in range(n)]


def walk(n, start, step):
    a, p = [], start
    for _ in range(n):
        p = min(MAXP, max(1, p + random.randint(-step, step)))
        a.append(p)
    return a


tests = [
    fmt([[1, 9, 6, 7, 5, 8]]),
    fmt([[], [5]]),
    fmt([[1, 2, 3, 4], [3, 3, 3]]),
    fmt([[10, 7, 4, 1]]),
    fmt([[1, 10], [2, 1, 10, 9]]),
    fmt([[10, 8, 20, 19, 9, 1], [100, 90, 5, 50, 1]]),
    fmt([[50, 10, 60, 55]]),
    fmt([[MAXP, 1], [1, MAXP], [MAXP] * 5]),
    fmt([rand_case(random.randint(0, 8), 1, 5) for _ in range(500)]),
    fmt([rand_case(random.randint(1, 30), 1, 1000) for _ in range(500)]),
    fmt([walk(random.randint(1, 50), 500, 20) for _ in range(300)]),
    fmt([rand_case(1000, 1, MAXP) for _ in range(20)]),
    fmt([walk(150000, MAXP // 2, 1000), list(range(1, 150001))]),
    fmt([rand_case(300000, 1, MAXP)]),
    fmt([list(range(300000, 0, -1))]),
]
print(json.dumps(tests))
