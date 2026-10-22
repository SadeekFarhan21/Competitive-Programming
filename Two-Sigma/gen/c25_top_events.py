import json, random

random.seed(100)


def script(k, lines):
    return "\n".join([str(k)] + lines) + "\n"


def rand_stream(k, nkeys, ops, top_every, key_fn, step):
    lines, cur = [], [0] * nkeys
    for i in range(ops):
        j = random.randrange(nkeys)
        cur[j] += random.randint(0, step)
        lines.append(f"CONSUME {key_fn(j)} {cur[j]}")
        if i % top_every == 0:
            lines.append("TOP")
    lines.append("TOP")
    return script(k, lines)


short = lambda j: chr(ord("a") + j % 5) + "x" * (j // 5)
tests = [
    script(2, ["CONSUME a 5", "TOP", "CONSUME b 3", "TOP", "CONSUME c 4", "TOP", "CONSUME b 10", "TOP",
               "CONSUME c 5", "TOP", "CONSUME b 10", "CONSUME a 5", "TOP", "CONSUME A 5", "TOP"]),
    script(3, ["TOP"]),
    script(2, ["CONSUME z 5", "CONSUME y 5", "CONSUME x 5", "TOP", "CONSUME w 5", "TOP",
               "CONSUME z 6", "TOP", "CONSUME y 6", "TOP",
               "CONSUME x 100", "CONSUME w 100", "TOP", "CONSUME z 101", "TOP", "CONSUME y 101", "TOP"]),
    script(3, ["CONSUME ab 0", "CONSUME a 0", "CONSUME abc 0", "CONSUME b 0", "TOP"]),
    script(2, ["CONSUME big 1000000000000000000", "CONSUME bigger 1000000000000000001",
               "CONSUME small 999999999999999999", "TOP"]),
    script(100, [f"CONSUME k{i} {(i * 37) % 60}" for i in range(150)] + ["TOP"]),
    script(5, ["CONSUME only 1", "TOP", "CONSUME only 1", "TOP", "CONSUME only 2", "TOP"]),
]
for k in [2, 3, 5, 7]:
    tests.append(rand_stream(k, random.randint(3, 12), 80, 1, short, 2))
tests.append(rand_stream(10, 200, 5000, 5, lambda j: f"ev{j}", 3))
tests.append(rand_stream(100, 100000, 100000, 200, lambda j: f"e{j}", 1000000))
tests.append(rand_stream(100, 1000, 100000, 200, lambda j: f"e{j}", 1))


def query_heavy():
    lines, cur = [], {}
    for i in range(60000):
        cur[i] = random.randint(0, 1000)
        lines.append(f"CONSUME e{i} {cur[i]}")
    for i in range(60000):
        j = random.randrange(60000)
        cur[j] += random.randint(0, 5)
        lines.append(f"CONSUME e{j} {cur[j]}")
        if i % 3 == 0:
            lines.append("TOP")
    return script(3, lines)


tests.append(query_heavy())
print(json.dumps(tests))
