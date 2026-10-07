import json, random

random.seed(5)


def fmt(cases):
    out = [str(len(cases))]
    for e in cases:
        out.append(str(len(e)))
        out.extend(f"{a} {b}" for a, b in e)
    return "\n".join(out) + "\n"


def cycle(n, b): return [(b + i, b + (i + 1) % n) for i in range(n)]
def path(n, b): return [(b + i, b + i + 1) for i in range(n - 1)]
def complete(n, b): return [(b + i, b + j) for i in range(n) for j in range(i + 1, n)]
def petersen(b):
    e = []
    for i in range(5):
        e += [(b + i, b + (i + 1) % 5), (b + 5 + i, b + 5 + (i + 2) % 5), (b + i, b + 5 + i)]
    return e


def rand_graph(n, p):
    e = [(i, j) for i in range(n) for j in range(i + 1, n) if random.random() < p]
    random.shuffle(e)
    e = [(b, a) if random.random() < 0.5 else (a, b) for a, b in e]
    return e or [(0, 1)]


kab = [(i, 10 + j) for i in range(3) for j in range(5)]

tests = [
    fmt([[(1, 2), (2, 3), (3, 4)]]),
    fmt([[], [(1, 2)]]),
    fmt([[(0, 1), (0, 2), (0, 3), (0, 4)]]),
    fmt([cycle(3, 1), cycle(5, 1), cycle(6, 1), cycle(7, 1)]),
    fmt([complete(5, 1), complete(8, 1)]),
    fmt([kab]),
    fmt([petersen(0)]),
    fmt([[(1, 2), (2, 1), (1, 2), (2, 3)], [(-5, 1000000), (1000000, 42)]]),
    fmt([cycle(3, 0) + path(4, 10) + complete(4, 20)]),
    fmt([rand_graph(random.randint(2, 8), random.random()) for _ in range(500)]),
    fmt([rand_graph(random.randint(5, 15), random.uniform(0.1, 0.6)) for _ in range(300)]),
    fmt([rand_graph(random.randint(15, 22), random.uniform(0.05, 0.5)) for _ in range(100)]),
    fmt([cycle(7, 0) + petersen(100) + complete(5, 200) + path(8, 300)]),
    fmt([cycle(27, 0) + [(100, 101)]]),
    fmt([rand_graph(30, 0.1) for _ in range(5)]),
    fmt([rand_graph(30, 0.2) for _ in range(5)]),
    fmt([rand_graph(30, 0.4) for _ in range(5)]),
    fmt([complete(30, 0)]),
]
print(json.dumps(tests))
