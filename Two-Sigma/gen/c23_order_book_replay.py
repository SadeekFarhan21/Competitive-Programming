import bisect, json, random
from fractions import Fraction

random.seed(1801)


def script(lines):
    return "\n".join(lines) + "\n"


class Model:
    """Tracks trades so VWAP queries that land near a 6-decimal rounding tie can be skipped."""

    def __init__(self):
        self.orders = {}
        self.ts, self.pv, self.q = [], [0], [0]

    def apply(self, line):
        p = line.split()
        if p[0] == "ADD":
            self.orders[p[1]] = int(p[4])
        elif p[0] == "CANCEL":
            self.orders.pop(p[1], None)
        elif p[0] == "TRADE" and p[1] in self.orders:
            q = min(int(p[3]), self.orders[p[1]])
            self.orders[p[1]] -= q
            if self.orders[p[1]] == 0:
                del self.orders[p[1]]
            self.ts.append(int(p[4]))
            self.pv.append(self.pv[-1] + int(p[2]) * q)
            self.q.append(self.q[-1] + q)

    def safe_vwap(self, a, b):
        lo, hi = bisect.bisect_left(self.ts, a), bisect.bisect_right(self.ts, b)
        q = self.q[hi] - self.q[lo]
        if q == 0:
            return True
        frac = Fraction((self.pv[hi] - self.pv[lo]) * 10**6 % q, q)
        return abs(frac - Fraction(1, 2)) > Fraction(1, 1000)


def rand_ops(n_ops, price_lo, price_hi, qty_hi, query_every):
    lines, ts, next_id, m = [], 0, 0, Model()
    for k in range(n_ops):
        ts += random.randint(0, 2)
        r = random.random()
        if r < 0.45 or next_id < 3:
            side = random.choice(["BUY", "SELL"])
            line = f"ADD o{next_id} {side} {random.randint(price_lo, price_hi)} {random.randint(1, qty_hi)} {ts}"
            next_id += 1
        elif r < 0.65:
            line = f"CANCEL o{random.randint(0, next_id + 1)}"
        else:
            line = (f"TRADE o{random.randint(0, next_id + 1)} {random.randint(price_lo, price_hi)} "
                    f"{random.randint(1, qty_hi + 3)} {ts}")
        lines.append(line)
        m.apply(line)
        if k % query_every == 0:
            q = random.random()
            if q < 0.35:
                lines.append("BID")
            elif q < 0.7:
                lines.append("ASK")
            else:
                a = random.randint(0, ts + 1)
                b = a + random.randint(0, max(1, ts))
                if m.safe_vwap(a, b):
                    lines.append(f"VWAP {a} {b}")
    return lines


tests = [
    script([
        "ADD b1 BUY 100 10 1", "ADD b2 BUY 101 5 2", "ADD s1 SELL 105 7 3", "ADD s2 SELL 103 3 4",
        "BID", "ASK",
        "TRADE s2 103 3 5", "ASK",
        "TRADE b2 101 2 6", "BID",
        "CANCEL b2", "BID",
        "TRADE b1 99 4 8", "BID", "VWAP 0 100", "VWAP 5 5", "VWAP 6 8", "VWAP 1 4",
        "TRADE s1 105 100 9", "ASK", "VWAP 9 9", "VWAP 8 9",
    ]),
    script(["BID", "ASK", "VWAP 0 1000000"]),
    script(["ADD a BUY 50 5 1", "ADD b BUY 50 5 2", "ADD c SELL 60 1 3", "ADD d SELL 55 1 4",
            "CANCEL a", "BID", "TRADE b 50 5 6", "BID", "ASK", "CANCEL d", "ASK"]),
    script(["ADD x SELL 10 5 1", "TRADE x 10 5 2", "CANCEL x", "TRADE x 10 5 3", "CANCEL nope",
            "TRADE nope 500 5 4", "ASK", "VWAP 3 4", "VWAP 2 2", "VWAP 0 1"]),
    script(["ADD a SELL 10 100 1", "TRADE a 10 1 5", "TRADE a 20 3 5", "TRADE a 30 1 5",
            "VWAP 5 5", "VWAP 4 4", "VWAP 6 100", "VWAP 0 5", "ASK"]),
    script(["ADD a SELL 1000000 1000000 1", "TRADE a 1000000 1000000 2",
            "ADD b SELL 3 1000000 3", "TRADE b 3 1000000 4", "VWAP 0 10", "ASK", "BID"]),
    script(["ADD a BUY 7 3 1", "TRADE a 9 1 1", "TRADE a 11 1 2", "TRADE a 13 5 3",
            "BID", "VWAP 1 1", "VWAP 1 2", "VWAP 2 3", "VWAP 3 3", "VWAP 0 2"]),
]
for _ in range(4):
    tests.append(script(rand_ops(60, 95, 105, 10, 1)))
for _ in range(3):
    tests.append(script(rand_ops(2000, 1, 50, 20, 2)))
tests.append(script(rand_ops(50000, 1, 100000, 1000, 100)))


def bid_ask_heavy():
    lines, m = [], Model()
    n_add = 40000
    for i in range(n_add):
        side = "BUY" if i % 2 else "SELL"
        line = f"ADD o{i} {side} {random.randint(1, 100000)} 1000000 0"
        lines.append(line)
        m.apply(line)
    ts = 0
    for i in range(70000):
        ts += random.randint(0, 1)
        line = f"TRADE o{random.randrange(n_add)} {random.randint(1, 100000)} {random.randint(1, 9)} {ts}"
        lines.append(line)
        m.apply(line)
    for i in range(20000):
        if i % 3 == 0:
            lines.append("BID")
        elif i % 3 == 1:
            lines.append("ASK")
        else:
            a = random.randint(0, ts // 4)
            b = a + random.randint(ts // 2, ts)
            if m.safe_vwap(a, b):
                lines.append(f"VWAP {a} {b}")
    return script(lines)


def vwap_heavy():
    lines, m = [], Model()
    for i in range(10):
        line = f"ADD o{i} SELL 500 1000000000 0"
        lines.append(line)
        m.apply(line)
    ts = 0
    for i in range(140000):
        ts += random.randint(0, 1)
        line = f"TRADE o{random.randrange(10)} {random.randint(1, 999)} {random.randint(1, 9)} {ts}"
        lines.append(line)
        m.apply(line)
    for i in range(30000):
        a = random.randint(0, ts // 10)
        b = a + random.randint(ts * 8 // 10, ts)
        if m.safe_vwap(a, b):
            lines.append(f"VWAP {a} {b}")
    return script(lines)


tests.append(bid_ask_heavy())
tests.append(vwap_heavy())
print(json.dumps(tests))
