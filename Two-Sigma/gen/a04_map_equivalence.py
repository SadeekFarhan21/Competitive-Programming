import json, random

random.seed(7)


def fmt(cases):
    out = [str(len(cases))]
    for a, b in cases:
        out.append(f"{len(a)} {len(a[0])}")
        out.extend("".join(map(str, r)) for r in a)
        out.extend("".join(map(str, r)) for r in b)
    return "\n".join(out) + "\n"


def g(*rows):
    return [list(map(int, r)) for r in rows]


def rand_pair(n, m, dens, flip):
    a = [[1 if random.random() < dens else 0 for _ in range(m)] for _ in range(n)]
    b = [[1 - x if random.random() < flip else x for x in r] for r in a]
    return (a, b)


checker = g("101", "010", "101")
ring, filled = g("111", "101", "111"), g("111", "111", "111")

tests = [
    fmt([(g("111", "100", "100"), g("111", "100", "101")),
         (g("111", "101", "100"), g("111", "100", "101")),
         (g("001", "011", "100"), g("001", "011", "101"))]),
    fmt([(g("110", "001"), g("110", "000"))]),
    fmt([(g("00", "00"), g("00", "00"))]),
    fmt([(checker, checker)]),
    fmt([(g("10", "00"), g("11", "00")), (g("11", "00"), g("10", "00"))]),
    fmt([(g("110"), g("011")), (g("111"), g("101"))]),
    fmt([(g("10", "01"), g("10", "00")), (g("10", "01"), g("11", "01"))]),
    fmt([(g("1101", "0001", "1011"), g("1101", "0001", "1111"))]),
    fmt([(ring, ring), (ring, filled), (g("1"), g("1")), (g("1"), g("0"))]),
    fmt([rand_pair(random.randint(1, 4), random.randint(1, 4), random.uniform(0.2, 0.8), 0.15) for _ in range(500)]),
    fmt([rand_pair(random.randint(1, 8), random.randint(1, 8), random.uniform(0.3, 0.7), 0.1) for _ in range(300)]),
    fmt([rand_pair(random.randint(10, 30), random.randint(10, 30), 0.5, 0.02) for _ in range(100)]),
    fmt([rand_pair(700, 700, 0.5, 0.02)]),
    fmt([rand_pair(700, 700, 0.4, 0.0)]),
    fmt([([[1] * 700 for _ in range(700)], [[1] * 700 for _ in range(700)])]),
    fmt([([[1 if (i % 4 != 1 or (j == 699 if i % 8 == 1 else j == 0)) else 0 for j in range(700)] for i in range(700)],)*2]),
    fmt([rand_pair(1, 700, 0.5, 0.1) for _ in range(500)]),
]
print(json.dumps(tests))
