import json, random

random.seed(4242)
H = 2


class Model:
    """Segment list (start, total, free) used only to pick valid FREE/WRITE targets."""

    def __init__(self, n):
        self.segs = [[0, n, True]] if n > H else []

    def malloc(self, size):
        if size <= 0:
            return -1
        for i, s in enumerate(self.segs):
            if s[2] and s[1] - H >= size:
                leftover = s[1] - H - size
                if leftover > H:
                    self.segs.insert(i + 1, [s[0] + H + size, leftover, True])
                    s[1] = H + size
                s[2] = False
                return s[0] + H
        return -1

    def free(self, p):
        for i, s in enumerate(self.segs):
            if s[0] + H == p:
                s[2] = True
                if i + 1 < len(self.segs) and self.segs[i + 1][2]:
                    s[1] += self.segs[i + 1][1]
                    del self.segs[i + 1]
                if i > 0 and self.segs[i - 1][2]:
                    self.segs[i - 1][1] += s[1]
                    del self.segs[i]
                return


def script(n, cmds):
    return "\n".join([f"{n} {len(cmds)}"] + cmds) + "\n"


tests = []

# walkthrough n = 20
tests.append(script(20, [
    "MALLOC 4", "MALLOC 3", "MALLOC 5", "MALLOC 1",
    "FREE 8", "MALLOC 4", "MALLOC 1",
    "FREE 2", "FREE 8", "MALLOC 10", "MALLOC 9",
    "FREE 2", "FREE 13", "MALLOC 19", "MALLOC 18",
    "FREE 2", "MALLOC 0", "MALLOC -3", "MALLOC 18",
]))
# merge with next
tests.append(script(30, ["MALLOC 3", "MALLOC 3", "MALLOC 3", "FREE 12", "FREE 7", "MALLOC 24", "MALLOC 23"]))
# merge with both neighbours at once
tests.append(script(30, ["MALLOC 3", "MALLOC 3", "MALLOC 3", "MALLOC 3", "FREE 2", "FREE 12", "FREE 7", "MALLOC 14", "MALLOC 13"]))
# first fit, not best fit
tests.append(script(40, ["MALLOC 8", "MALLOC 1", "MALLOC 3", "MALLOC 1", "FREE 2", "FREE 15", "MALLOC 3", "MALLOC 3", "MALLOC 3"]))
# tiny arenas
tests.append(script(3, ["MALLOC 1", "MALLOC 1", "FREE 2", "MALLOC 2", "MALLOC 1"]))
tests.append(script(5, ["MALLOC 3", "MALLOC 1", "FREE 2", "MALLOC 1", "MALLOC 1"]))
# header-like values written into payloads
tests.append(script(50, [
    "MALLOC 10", "WRITE 2 10 1", "MALLOC 10", "WRITE 14 10 -1",
    "FREE 14", "MALLOC 5", "CHECK 2 10 1", "WRITE 14 5 0", "MALLOC 3", "CHECK 14 5 0", "CHECK 2 10 1",
]))


def random_script(n, ops, max_size, live_cap):
    m = Model(n)
    live = {}  # ptr -> (size, val)
    cmds = []
    for _ in range(ops):
        if not live or (len(live) < live_cap and random.random() < 0.6):
            size = random.randint(-1, max_size)
            p = m.malloc(size)
            cmds.append(f"MALLOC {size}")
            if p != -1:
                val = random.choice([0, 1, 2, -1, -2, random.randint(-10**9, 10**9)])
                live[p] = (size, val)
                cmds.append(f"WRITE {p} {size} {val}")
        else:
            p = random.choice(list(live))
            size, val = live.pop(p)
            cmds.append(f"CHECK {p} {size} {val}")
            m.free(p)
            cmds.append(f"FREE {p}")
    for p, (size, val) in live.items():
        cmds.append(f"CHECK {p} {size} {val}")
        cmds.append(f"FREE {p}")
    cmds.append(f"MALLOC {n - H}")  # everything freed: one chunk again
    return script(n, cmds)


tests.append(random_script(30, 40, 6, 100))
tests.append(random_script(64, 80, 10, 100))
tests.append(random_script(120, 150, 13, 100))
tests.append(random_script(500, 400, 40, 100))
tests.append(random_script(2000, 1500, 60, 100))

# large
tests.append(random_script(200000, 40000, 100, 1000))

print(json.dumps(tests))
