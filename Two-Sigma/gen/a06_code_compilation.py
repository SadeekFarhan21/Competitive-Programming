import json, random

random.seed(12)


def fmt(cases):
    out = [str(len(cases))]
    for time, deps in cases:
        out.append(str(len(time)))
        out += [f"{k} {v}" for k, v in time.items()]
        out.append(str(len(deps)))
        out += [f"{k} {len(ds)}" + "".join(" " + d for d in ds) for k, ds in deps.items()]
    return "\n".join(out) + "\n"


def rand_case(n, p, cycle):
    names = [f"m{i}" for i in range(n)]
    random.shuffle(names)
    time = {nm: random.randint(1, 5) for nm in names}
    deps = {}
    for i in range(1, n):
        ds = [names[j] for j in range(i) if random.random() < p]
        if ds:
            deps[names[i]] = ds
    if cycle and n >= 1:
        i, j = sorted(random.sample(range(n), 2)) if n >= 2 else (0, 0)
        deps.setdefault(names[i], []).append(names[j])
        deps[names[i]] = sorted(set(deps[names[i]]))
    return time, deps


tests = [
    fmt([({"A": 1, "B": 3, "C": 2, "D": 2, "E": 4},
          {"B": ["A"], "C": ["A"], "D": ["B", "C"], "E": ["A", "C"]})]),
    fmt([({}, {})]),
    fmt([({"z": 5, "a": 2, "m": 1}, {})]),
    fmt([({"a": 2, "b": 3, "c": 4}, {"b": ["a"], "c": ["b"]})]),
    fmt([({"fast": 1, "slow": 10, "x": 1}, {"x": ["fast", "slow"]})]),
    fmt([({"a": 1, "b": 1, "c": 5, "d": 1}, {"b": ["a"], "c": ["a"], "d": ["b", "c"]})]),
    fmt([({"a": 3, "b": 3}, {}), ({"a": 2}, {"a": []}), ({"a": 4}, {})]),
    fmt([({"a": 1, "b": 1}, {"a": ["b"], "b": ["a"]}),
         ({"a": 1}, {"a": ["a"]}),
         ({"a": 1, "b": 1, "c": 1, "d": 1}, {"b": ["a"], "c": ["b", "d"], "d": ["c"]}),
         ({"a": 2, "b": 2}, {"a": ["b"], "b": ["a"]})]),
    fmt([rand_case(random.randint(1, 9), 0.35, False) for _ in range(200)]),
    fmt([rand_case(random.randint(1, 9), 0.35, random.random() < 0.4) for _ in range(200)]),
    fmt([rand_case(random.randint(20, 60), 0.1, random.random() < 0.3) for _ in range(30)]),
]
n = 1000
names = [f"n{i}" for i in range(n)]
deps = {names[i]: sorted({names[random.randrange(i)] for _ in range(5)}) for i in range(1, n)}
tests.append(fmt([({nm: random.randint(1, 100) for nm in names}, deps)]))
tests.append(fmt([({nm: 10000 for nm in names}, {names[i]: [names[i - 1]] for i in range(1, n)})]))
layers = {names[i]: [names[i - 50 + j] for j in range(0, 50, 7)] for i in range(50, n)}
tests.append(fmt([({nm: random.randint(1, 3) for nm in names}, layers)]))
cyc = dict(deps)
cyc[names[0]] = [names[n - 1]]
tests.append(fmt([({nm: random.randint(1, 100) for nm in names}, cyc)]))
print(json.dumps(tests))
