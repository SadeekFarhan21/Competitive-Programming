import json, random

random.seed(1010)
BIG = 10**18


def ops_case(n_ops, key_range, bad=False, put_w=5, get_w=3, del_w=2, extra=()):
    out = ["NEWBAD" if bad else "NEW"]
    for _ in range(n_ops):
        k = random.randint(-key_range, key_range)
        r = random.randrange(put_w + get_w + del_w + 2)
        if r < put_w:
            out.append(f"PUT {k} {random.randint(-BIG, BIG)}")
        elif r < put_w + get_w:
            out.append(f"GET {k}")
        elif r < put_w + get_w + del_w:
            out.append(f"DEL {k}")
        elif r == put_w + get_w + del_w:
            out.append("SIZE")
        else:
            out.append("CAP")
    out += list(extra) + ["SIZE", "CAP"]
    return out


def fmt(*blocks):
    lines = [l for b in blocks for l in b]
    return "\n".join([str(len(lines))] + lines) + "\n"


tests = [
    fmt(["NEW", "SIZE", "CAP", "GET 1", "PUT 1 10", "PUT 2 20", "GET 1", "GET 2", "GET 3", "SIZE"]),
    fmt(["NEW", "PUT 5 1", "PUT 5 2", "GET 5", "SIZE", "DEL 5", "DEL 5", "GET 5", "SIZE", "PUT 5 3", "GET 5"]),
    fmt(["NEW", "PUT -1 1", "PUT 0 2", f"PUT {-BIG} 3", f"PUT {BIG} 4", "GET -1", "GET 0", f"GET {-BIG}", f"GET {BIG}"]),
    fmt(["NEW"] + [f"PUT {i} {i}" for i in range(12)] + ["CAP", "PUT 12 12", "CAP", "PUT 12 99", "CAP"]
        + [f"GET {i}" for i in range(13)]),
    fmt(["NEW"] + [f"PUT {i * 1000003} {i}" for i in range(100)] + ["CAP"]
        + [f"DEL {i * 1000003}" for i in range(100)] + ["CAP", "SIZE"]),
    fmt(["NEWBAD"] + [f"PUT {i} {i}" for i in range(5)] + ["DEL 2", "DEL 0", "DEL 4", "GET 1", "GET 3", "GET 0", "SIZE", "CAP"]),
    fmt(*[ops_case(random.randint(1, 30), 10) for _ in range(150)]),
    fmt(*[ops_case(random.randint(1, 200), 1000, bad=random.random() < 0.3) for _ in range(100)]),
    fmt(ops_case(20000, 500, bad=True)),
    fmt(["NEW"] + [f"PUT {i << 20} {i}" for i in range(100000)] + [f"GET {i << 20}" for i in range(0, 100000, 97)] + ["SIZE", "CAP"]),
    fmt(ops_case(90000, BIG, put_w=6, get_w=3, del_w=1)),
    fmt(ops_case(200000, 50000)),
]
print(json.dumps(tests))
