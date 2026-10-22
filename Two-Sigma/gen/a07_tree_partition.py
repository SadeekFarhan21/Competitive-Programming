import json, random

random.seed(1515)
MAXV = 10**9


def fmt(cases):
    out = [str(len(cases))]
    for par, val in cases:
        out.append(str(len(par)))
        out.append(" ".join(map(str, par)))
        out.append(" ".join(map(str, val)))
    return "\n".join(out) + "\n"


def tree(n, shape="random"):
    # shuffled labels: the root can be anywhere and parents can have larger ids
    lab = list(range(n))
    random.shuffle(lab)
    par = [0] * n
    par[lab[0]] = -1
    for k in range(1, n):
        if shape == "path":
            p = k - 1
        elif shape == "star":
            p = 0
        elif shape == "caterpillar":
            p = k - 1 if k % 2 else max(0, k - 2)
        else:
            p = random.randrange(k)
        par[lab[k]] = lab[p]
    return par


def case(n, lo, hi, shape="random"):
    return (tree(n, shape), [random.randint(lo, hi) for _ in range(n)])


tests = [
    fmt([([-1, 0, 0, 1, 1, 2], [1, 2, 2, 1, 1, 1])]),
    fmt([([-1, 0], [3, 8]), ([1, -1], [4, 4])]),
    fmt([([-1, 0, 1, 2], [1, 1, 1, 1]), ([-1, 0, 1, 2], [10, 1, 1, 1])]),
    fmt([([-1, 0, 0, 0], [1, 5, 2, 2]), ([-1, 0, 0, 0], [0, 1, 1, 1])]),
    fmt([([2, 2, -1, 1], [1, 4, 3, 2])]),
    fmt([([-1, 0, 0], [-5, 5, 0]), ([-1, 0], [-3, -3]), ([-1, 0, 1], [0, -7, 2])]),
    fmt([([-1, 0, 0], [MAXV, MAXV, -MAXV]), ([-1, 0], [-MAXV, MAXV])]),
    fmt([case(random.randint(2, 8), 0, 5) for _ in range(500)]),
    fmt([case(random.randint(2, 30), -100, 100) for _ in range(500)]),
    fmt([case(random.randint(2, 30), 1, 100, random.choice(["path", "star", "caterpillar"])) for _ in range(300)]),
    fmt([case(1000, -MAXV, MAXV) for _ in range(20)]),
    fmt([case(100000, 1, 1, "path"), case(100000, -MAXV, MAXV, "path")]),
    fmt([case(100000, 1, MAXV, "star"), case(100000, -MAXV, MAXV, "caterpillar")]),
    fmt([case(100000, -MAXV, MAXV), case(100000, 0, 10)]),
]
print(json.dumps(tests))
