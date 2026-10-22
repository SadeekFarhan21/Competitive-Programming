import json, random

random.seed(280)


def fmt(cases):
    out = [str(len(cases))]
    for pts, queries in cases:
        out.append(str(len(pts)))
        out += [f"{n} {x} {y}" for n, x, y in pts]
        out.append(str(len(queries)))
        out.append(" ".join(queries))
    return "\n".join(out) + "\n"


def rand_case(n, rng, name_len=2):
    names = set()
    while len(names) < n:
        names.add("".join(random.choice("abcdef") for _ in range(random.randint(1, name_len))))
    names = list(names)
    pts = [(nm, random.randint(-rng, rng), random.randint(-rng, rng)) for nm in names]
    q = names[:]
    random.shuffle(q)
    return pts, q


tests = [
    fmt([([("a", 1, 1), ("b", 1, 4), ("c", 5, 1)], ["a", "b", "c"])]),
    fmt([([("c1", 3, 3), ("c2", 2, 2), ("c3", 1, 3)], ["c1", "c2", "c3"])]),
    fmt([([("solo", 0, 0)], ["solo"]), ([("p", 0, 0), ("q", 1, 1)], ["p", "q"])]),
    fmt([([("q", 0, 0), ("zz", 0, 2), ("aa", 2, 0), ("mm", 0, -2)], ["q"]),
         ([("q", 5, 0), ("b", 5, 3), ("a", 5, -3)], ["q"])]),
    fmt([([("q", 0, 0), ("z", 0, 1), ("a", 0, 2)], ["q"])]),
    fmt([([("q", 4, 4), ("dup", 4, 4), ("a", 4, 5)], ["q", "dup", "a"])]),
    fmt([([("l", -10**9, 7), ("r", 10**9, 7), ("d", -10**9, -10**9)], ["l", "r", "d"])]),
    fmt([([("a", 1, 1), ("b", 1, 2)], ["a", "a", "b"])]),
    fmt([rand_case(random.randint(1, 15), 3) for _ in range(300)]),
    fmt([rand_case(random.randint(1, 30), 10) for _ in range(200)]),
    fmt([rand_case(random.randint(50, 200), 30, 3) for _ in range(30)]),
]
# max tests: n = 100000 points, 20000 queries each
n, q = 100000, 20000
names = [f"p{i}" for i in range(n)]
pts = [(names[i], random.randint(0, 49), random.randint(0, 999999)) for i in range(n)]
tests.append(fmt([(pts, random.sample(names, q))]))
pts = [(names[i], random.randint(0, 999999), random.randint(0, 49)) for i in range(n)]
tests.append(fmt([(pts, random.sample(names, q))]))
pts = [(names[i], 7, 7) for i in range(n)]
tests.append(fmt([(pts, random.sample(names, q))]))
print(json.dumps(tests))
