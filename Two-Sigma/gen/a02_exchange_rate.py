import json, random

random.seed(3)


def fmt(cases):
    out = [str(len(cases))]
    for names, rate, src, dst in cases:
        out.append(str(len(names)))
        out.append(" ".join(names))
        for row in rate:
            out.append(" ".join(f"{x:g}" for x in row))
        out.append(f"{src} {dst}")
    return "\n".join(out) + "\n"


EX_N = ["USD", "CAD", "EUR", "CNY"]
EX_R = [[1, 1.3, 1, 6.49], [0.72, 1, 0.9, 5.5], [1.1, 1.1, 1, 7.3], [0.18, 0.2, 0.136, 1]]


def rand_case(n, p_edge=0.75, lo=0.5, hi=1.5):
    names = [f"C{i}" for i in range(n)]
    r = [[1 if i == j else (round(random.uniform(lo, hi), 3) if random.random() < p_edge else 0)
          for j in range(n)] for i in range(n)]
    return (names, r, random.choice(names), random.choice(names))


chain = [[0] * 5 for _ in range(5)]
chain[0][4] = 1.0
for i in range(4):
    chain[i][i + 1] = 1.1

tests = [
    fmt([(EX_N, EX_R, "USD", "CNY")]),
    fmt([(EX_N, EX_R, a, b) for a in EX_N for b in EX_N]),
    fmt([(EX_N, EX_R, "USD", "JPY"), (EX_N, EX_R, "GBP", "USD")]),
    fmt([(["A", "B", "C"], [[1, 2, 0], [0, 1, 0], [5, 0, 1]], "A", "C"),
         (["A", "B", "C"], [[1, 2, 0], [0, 1, 0], [5, 0, 1]], "C", "B")]),
    fmt([(["A", "B", "C"], [[1, 2, 0.5], [2, 1, 1], [0, 0, 1]], "A", "C")]),
    fmt([(list("ABCDE"), chain, "A", "E")]),
    fmt([(["A", "B", "C"], [[1, 0.5, 0.9], [0.5, 1, 0.5], [0.5, 0.5, 1]], "A", "C")]),
    fmt([(["X"], [[1]], "X", "X")]),
    fmt([rand_case(random.randint(1, 5)) for _ in range(500)]),
    fmt([rand_case(random.randint(2, 7), p_edge=0.3) for _ in range(300)]),
    fmt([rand_case(random.randint(2, 7), lo=0.01, hi=10) for _ in range(300)]),
    fmt([rand_case(8, p_edge=0.9, lo=0.8, hi=1.3) for _ in range(20)]),
    fmt([rand_case(10, p_edge=1.0, lo=0.8, hi=1.3) for _ in range(3)]),
    fmt([rand_case(10, p_edge=1.0, lo=0.9, hi=1.1) for _ in range(3)]),
]
print(json.dumps(tests))
