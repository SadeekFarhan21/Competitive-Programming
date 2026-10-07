import json, random

random.seed(1818)


def fmt(cases):
    out = [str(len(cases))]
    for n, edges in cases:
        out.append(str(n))
        out += [f"{u} {v}" for u, v in edges]
    return "\n".join(out) + "\n"


def tree(n, shape="random"):
    lab = list(range(n))
    random.shuffle(lab)
    e = []
    for k in range(1, n):
        if shape == "path":
            p = k - 1
        elif shape == "star":
            p = 0
        elif shape == "binary":
            p = (k - 1) // 2
        elif shape == "caterpillar":
            p = k - 1 if k % 2 else max(0, k - 2)
        else:
            p = random.randrange(k)
        a, b = lab[k], lab[p]
        e.append((a, b) if random.random() < 0.5 else (b, a))
    random.shuffle(e)
    return (n, e)


tests = [
    fmt([(5, [(0, 1), (0, 2), (1, 3), (1, 4)])]),
    fmt([(1, []), (2, [(1, 0)])]),
    fmt([(4, [(0, 1), (1, 2), (2, 3)]), (5, [(0, 1), (1, 2), (2, 3), (3, 4)])]),
    fmt([(6, [(0, 1), (0, 2), (0, 3), (0, 4), (0, 5)]), (4, [(3, 0), (3, 1), (3, 2)])]),
    fmt([(7, [(0, 1), (0, 2), (1, 3), (1, 4), (2, 5), (2, 6)]), (3, [(0, 1), (1, 2)])]),
    fmt([tree(random.randint(1, 8)) for _ in range(500)]),
    fmt([tree(random.randint(1, 40), random.choice(["random", "path", "star", "binary", "caterpillar"])) for _ in range(500)]),
    fmt([tree(1000) for _ in range(20)]),
    fmt([tree(100000, "path"), tree(99999, "path")]),
    fmt([tree(100000, "star"), tree(100000, "binary")]),
    fmt([tree(100000, "caterpillar"), tree(100000)]),
]
print(json.dumps(tests))
