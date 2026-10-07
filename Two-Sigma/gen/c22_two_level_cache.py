import json, random

random.seed(31337)


def script(l1, l2, store, cmds):
    lines = [f"{l1} {l2} {len(store)}"]
    lines += [f"{k} {v}" for k, v in store.items()]
    lines.append(str(len(cmds)))
    lines += cmds
    return "\n".join(lines) + "\n"


tests = []

# walkthrough L1=2, L2=2
tests.append(script(2, 2, {1: 100, 2: 200, 3: 300}, [
    "PUT 10 1", "PUT 11 2", "PUT 12 3", "PUT 13 4", "STORE",
    "PUT 14 5", "STORE",
    "GET 11", "STORE",
    "GET 1", "STORE",
    "GET 99", "GET -5", "STORE",
    "PUT 13 40", "GET 14", "GET 13", "GET 12", "STORE",
    "FLUSH", "STORE", "GET 13",
    "PUT 2 999", "GET 2", "STORE",
]))

# empty store, only misses
tests.append(script(3, 3, {}, ["GET 1", "GET 0", "STORE", "FLUSH", "STORE"]))

# capacities 1 and 1
tests.append(script(1, 1, {}, [
    "PUT 1 1", "PUT 2 2", "STORE", "PUT 3 3", "STORE",
    "GET 2", "GET 1", "STORE", "PUT 1 50", "STORE", "FLUSH", "STORE",
]))

# L1 get refreshes recency
tests.append(script(2, 5, {}, ["PUT 1 1", "PUT 2 2", "GET 1", "PUT 3 3", "GET 1", "FLUSH", "STORE"]))

# overwrite same key repeatedly (no evictions should happen)
tests.append(script(1, 1, {5: 5}, ["PUT 7 1", "PUT 7 2", "PUT 7 3", "GET 7", "STORE", "GET 5", "STORE", "FLUSH", "STORE"]))

# store value is stale while a dirty copy is cached
tests.append(script(2, 2, {1: 10}, ["GET 1", "PUT 1 11", "STORE", "PUT 2 0", "PUT 3 0", "PUT 4 0", "STORE", "PUT 5 0", "STORE", "GET 1"]))


def random_script(c1, c2, keys, ops):
    store = {k: random.randrange(1000) for k in range(keys) if random.random() < 0.5}
    cmds = []
    for _ in range(ops):
        r = random.random()
        k = random.randrange(keys)
        if r < 0.45:
            cmds.append(f"GET {k}")
        elif r < 0.85:
            cmds.append(f"PUT {k} {random.randrange(1000)}")
        elif r < 0.9:
            cmds.append("FLUSH")
        else:
            cmds.append("STORE")
    cmds.append("STORE")
    return script(c1, c2, store, cmds)


for c1, c2, keys, ops in [(1, 2, 4, 40), (2, 1, 6, 60), (3, 3, 10, 100), (2, 4, 8, 150), (4, 2, 12, 200), (5, 7, 30, 400)]:
    tests.append(random_script(c1, c2, keys, ops))

# large
store = {k: k for k in range(20000)}
cmds = []
for i in range(200000):
    k = random.randrange(20000)
    if i % 3 == 0:
        cmds.append(f"PUT {k} {i}")
    else:
        cmds.append(f"GET {k}")
cmds += ["FLUSH"] + [f"GET {k}" for k in range(0, 20000, 997)]
tests.append(script(1000, 5000, store, cmds))

print(json.dumps(tests))
