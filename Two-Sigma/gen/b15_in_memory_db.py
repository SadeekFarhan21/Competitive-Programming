import json, random

random.seed(8)
OPS = ["=", "!=", "<", "<=", ">", ">="]


def create(t, cols):
    return f"CREATE TABLE {t} ( " + " , ".join(cols) + " )"


def insert(t, vals):
    return f"INSERT INTO {t} ( " + " , ".join(map(str, vals)) + " )"


def select(t, conds):
    if not conds:
        return f"SELECT FROM {t}"
    return f"SELECT FROM {t} WHERE ( " + " AND ".join(f"{c} {o} {v}" for c, o, v in conds) + " )"


def script(lines):
    return "\n".join(lines) + "\n"


base = [create("t", ["age", "height"]), insert("t", [30, 70]), insert("t", [20, 70]),
        insert("t", [25, 65]), insert("t", [-5, 70]), insert("t", [40, 80])]

tests = [
    script([create("t", ["age", "height"]), insert("t", [30, 70]),
            "SELECT FROM t WHERE ( height = 70 AND age >= 25 )"]),
    script(base + ["SELECT FROM t"]),
    script(base + [select("t", [("age", o, 25)]) for o in OPS] + [select("t", [("height", "=", 70)])]),
    script(base + [select("t", [("age", "<", 0)]), select("t", [("age", "=", -5)]),
                   select("t", [("age", ">", -6), ("age", "<", -4)])]),
    script(base + [select("t", [("age", ">", 10), ("age", "<", 35)]),
                   select("t", [("age", ">=", 25), ("age", "<=", 25)]),
                   select("t", [("age", ">", 30), ("age", "<", 30)]),
                   select("t", [("age", "!=", 20), ("age", "!=", 40), ("age", "!=", -5)])]),
    script(base + [select("t", [("height", "=", 70), ("age", ">", 0), ("age", "!=", 20)]),
                   select("t", [("age", ">=", 20), ("height", ">=", 70)]),
                   select("t", [("height", ">", 1000)])]),
    script(base + ["SELECT FROM nope", select("nope", [("age", "=", 30)]),
                   select("t", [("weight", "=", 3)]), select("t", [("age", "=", 30), ("weight", "=", 3)]),
                   select("t", [("weight", "!=", 3), ("age", "=", 30)]),
                   insert("nope", [1, 2]), "SELECT FROM nope"]),
    script(base + [create("u", ["x"]), "SELECT FROM u", insert("u", [1]), insert("u", [2]),
                   select("u", [("x", ">=", 2)]), "SELECT FROM u", select("t", [("x", "=", 1)]),
                   select("u", [("age", "=", 30)]), "SELECT FROM t"]),
    script([create("e", ["a", "b", "c"]), insert("e", [2147483647, -2147483648, 0]),
            insert("e", [-2147483648, 2147483647, 0]),
            select("e", [("a", "=", 2147483647)]), select("e", [("b", "<=", -2147483648)]),
            select("e", [("a", "<", 2147483647), ("c", "=", 0)]),
            select("e", [("c", o, v) for o, v in zip(OPS, [0, 1, 1, 0, -1, 0])])]),
    script([create("data", ["id", "value", "x1"]), insert("data", [1, 10, 7]), insert("data", [2, 20, 7]),
            select("data", [("value", ">=", 15), ("x1", "=", 7)]), select("data", [("id", "=", 1)])]),
]


def rand_script(ntables, steps, ncols_hi, vrange, nconds_hi, unknown_rate):
    lines, cols = [], []
    for t in range(ntables):
        cols.append([f"c{c}" for c in range(random.randint(1, ncols_hi))])
        lines.append(create(f"t{t}", cols[t]))
    for _ in range(steps):
        t = random.randrange(ntables)
        if random.random() < 0.5:
            lines.append(insert(f"t{t}", [random.randint(-vrange, vrange) for _ in cols[t]]))
        else:
            conds = []
            for _ in range(random.randint(0, nconds_hi)):
                c = random.randrange(len(cols[t]) + (1 if random.random() < unknown_rate else 0))
                conds.append((f"c{c}", random.choice(OPS), random.randint(-vrange - 1, vrange + 1)))
            lines.append(select(f"t{t}", conds))
    return script(lines)


for _ in range(4):
    tests.append(rand_script(random.randint(1, 3), 40, 4, 3, 4, 0.1))
tests.append(rand_script(3, 2000, 6, 50, 6, 0.02))

big = [create("big", list("abcdefghij"))]
for _ in range(40000):
    big.append(insert("big", [random.randint(-1000, 1000) for _ in range(10)]))
for _ in range(300):
    c = random.choice("abcdefghij")
    lo = random.randint(-1000, 900)
    conds = [(c, ">=", lo), (c, "<=", lo + 100)]
    conds += [(random.choice("abcdefghij"), random.choice(OPS), random.randint(-1000, 1000)) for _ in range(4)]
    random.shuffle(conds)
    big.append(select("big", conds))
tests.append(script(big))
print(json.dumps(tests))
