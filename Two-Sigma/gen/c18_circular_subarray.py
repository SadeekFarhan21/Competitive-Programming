import json, random

random.seed(918)
INT_MAX, INT_MIN = 2**31 - 1, -2**31


def fmt(cases):
    out = [str(len(cases))]
    for a in cases:
        out.append(str(len(a)))
        out.append(" ".join(map(str, a)))
    return "\n".join(out) + "\n"


def rand_case(n, lo, hi):
    return [random.randint(lo, hi) for _ in range(n)]


tests = [
    fmt([[5, -3, 5]]),
    fmt([[1, -2, 3, -2], [-3, -2, -3]]),
    fmt([[7], [-7], [0]]),
    fmt([[-1, -1, -1], [-5, -1, -8, -2]]),
    fmt([[1, 2, 3, 4]]),
    fmt([[8, -1, -100, 3, 4], [3, -1, 2, -1], [2, -2, 2, 7, 8, 0]]),
    fmt([[-2, 4, 5, -9, -1]]),
    fmt([[0, -1, 0], [0, 0, 0]]),
    fmt([[INT_MAX, INT_MAX, INT_MIN, INT_MAX], [INT_MIN, INT_MIN], [INT_MAX] * 5]),
    fmt([rand_case(random.randint(1, 8), -5, 5) for _ in range(500)]),
    fmt([rand_case(random.randint(1, 30), -100, 100) for _ in range(500)]),
    fmt([rand_case(random.randint(1, 30), -100, 20) for _ in range(300)]),
    fmt([rand_case(1000, INT_MIN, INT_MAX) for _ in range(20)]),
    fmt([rand_case(150000, -5, 5), rand_case(150000, 0, 3)]),
    fmt([rand_case(300000, -10000, 10000)]),
    fmt([[-1] * 300000]),
]
print(json.dumps(tests))
