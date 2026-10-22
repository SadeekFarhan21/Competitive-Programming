import json, random

random.seed(2024)


def merge(streams):
    # streams: list of lists of (delta, ts)
    lines = [f"MERGE {len(streams)}"]
    for s in streams:
        parts = [str(len(s))]
        for d, t in s:
            parts += [str(d), str(t)]
        lines.append(" ".join(parts))
    return lines


def enc(abs_ts, prev=0):
    out = []
    for v, t in abs_ts:
        out.append((v - prev, t))
        prev = v
    return out


def script(cmds):
    flat = []
    count = 0
    for c in cmds:
        if isinstance(c, list):
            flat += c
        else:
            flat.append(c)
        count += 1
    return "\n".join([str(count)] + flat) + "\n"


NEXT = "NEXT"

tests = []

# prompt-style scenario: two streams, then a second call continuing both
tests.append(script([
    merge([[(10, 1), (2, 4), (-1, 6)], [(5, 2), (4, 3), (0, 7)]]),
    *[NEXT] * 7,
    merge([[(1, 8)], [(-9, 9)]]),
    *[NEXT] * 3,
]))

# empty merger, empty calls
tests.append(script([NEXT, merge([]), NEXT, merge([[], []]), NEXT]))

# later call with fewer streams; a new stream index appears later
tests.append(script([
    merge([[(5, 1)], [(7, 2)], [(9, 3)]]),
    *[NEXT] * 3,
    merge([[(3, 20)]]),
    NEXT,
    merge([[], [(100, 30)], [(-50, 25)], [(1, 26)]]),
    *[NEXT] * 4,
]))

# equal timestamps
tests.append(script([
    merge([[(1, 5), (2, 5)], [(2, 5)], [(7, 4)]]),
    *[NEXT] * 5,
]))

# pending elements survive a new mergeStreams call
tests.append(script([
    merge([[(5, 10), (1, 11)]]),
    merge([[], [(7, 1)]]),
    NEXT, NEXT,
    merge([[(4, 12)]]),
    NEXT, NEXT, NEXT,
]))

# negative values, large timestamps
big = 4_000_000_000_000
tests.append(script([
    merge([enc([(-100, big), (-300, big + 2)]), enc([(1000000, big + 1)])]),
    *[NEXT] * 4,
]))

# single stream: output deltas equal input deltas
tests.append(script([merge([[(3, 1), (-1, 2), (0, 2), (7, 9)]]), *[NEXT] * 5]))


def random_script(ops, max_streams, max_len, vrange, ts_step):
    last_ts = [0] * max_streams
    cmds = []
    pushed = 0
    for _ in range(ops):
        if random.random() < 0.4:
            k = random.randint(0, max_streams)
            streams = []
            for i in range(k):
                s = []
                for _ in range(random.randint(0, max_len)):
                    last_ts[i] += random.randint(0, ts_step)
                    s.append((random.randint(-vrange, vrange), last_ts[i]))
                    pushed += 1
                streams.append(s)
            cmds.append(merge(streams))
        else:
            for _ in range(random.randint(1, 4)):
                cmds.append(NEXT)
    cmds += [NEXT] * (pushed + 2)  # drain everything (some already popped), then NONE
    return script(cmds)


tests.append(random_script(30, 3, 3, 5, 2))
tests.append(random_script(40, 5, 4, 100, 3))
tests.append(random_script(60, 6, 5, 1000, 1))  # many timestamp ties
tests.append(random_script(200, 20, 10, 10**6, 50))

# large: 4000 streams x 62 elements, drained in checksummed chunks
streams = []
for i in range(4000):
    ts = i
    s = []
    for _ in range(62):
        ts += random.randint(1, 1000)
        s.append((random.randint(-10, 10), ts))
    streams.append(s)
tests.append(script([merge(streams), "DRAIN 100000", "NEXT", "NEXT", "DRAIN 1000000", "NEXT"]))

print(json.dumps(tests))
