import json, random

random.seed(6)


def fmt(cases):
    out = [str(len(cases))]
    for t in cases:
        out.append(str(len(t)))
        if t:
            out.append(" ".join(t))
    return "\n".join(out) + "\n"


def rand_case(n, alpha="abc", maxlen=3):
    return ["".join(random.choice(alpha) for _ in range(random.randint(1, maxlen))) for _ in range(n)]


tests = [
    fmt([["notebook", "notebook", "mouse", "keyboard", "mouse"]]),
    fmt([[]]),
    fmt([["pen"], ["a", "a", "a"]]),
    fmt([["c", "a", "b"]]),
    fmt([["z", "z", "a"]]),
    fmt([["apple", "app", "apple", "app"]]),
    fmt([["b", "B", "a"], ["item_1", "Item_1", "item-1", "item_1"]]),
    fmt([["x"] * 10 + ["y", "y"]]),
    fmt([rand_case(random.randint(0, 10)) for _ in range(500)]),
    fmt([rand_case(random.randint(1, 40), "abcAB", 4) for _ in range(300)]),
    fmt([rand_case(random.randint(1, 200), "ab", 6) for _ in range(200)]),
    fmt([[f"item{random.randint(0, 19999)}" for _ in range(300000)]]),
    fmt([[f"s{random.randint(0, 49999)}" for _ in range(200000)]]),
    fmt([["same"] * 199999 + ["other"]]),
]
print(json.dumps(tests))
