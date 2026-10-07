import json, random
from fractions import Fraction

random.seed(500)


def script(duration, lines):
    return "\n".join([str(duration)] + lines) + "\n"


class Model:
    """Tracks bar means so BAR queries near a 6-decimal rounding tie can be skipped."""

    def __init__(self, duration):
        self.duration, self.mx, self.bars = duration, {}, {}

    def tick(self, sym, price, ts):
        if sym in self.mx and ts < self.mx[sym] - 500:
            return
        self.mx[sym] = max(self.mx.get(sym, ts), ts)
        key = (sym, ts // self.duration)
        total, cnt = self.bars.get(key, (Fraction(0), 0))
        self.bars[key] = (total + Fraction(price), cnt + 1)

    def safe(self, sym, t):
        key = (sym, t // self.duration)
        if key not in self.bars:
            return True
        total, cnt = self.bars[key]
        x = total / cnt * 10**6
        frac = x - (x.numerator // x.denominator)
        return abs(frac - Fraction(1, 2)) > Fraction(1, 1000)


def rand_ticks(duration, n, syms, max_late, step, query_every):
    lines, clock, m = [], 1000, Model(duration)
    for k in range(n):
        clock += random.randint(0, step)
        s = random.choice(syms)
        ts = max(0, clock - random.randint(0, max_late))
        price = str(random.randint(1, 500)) + random.choice(["", ".25", ".5", ".75"])
        lines.append(f"TICK {s} {price} {ts}")
        m.tick(s, price, ts)
        if k % query_every == 0:
            qs, qt = random.choice(syms), random.randint(0, clock + 100)
            if m.safe(qs, qt):
                lines.append(f"BAR {qs} {qt}")
    return lines


tests = [
    script(1000, ["TICK AAPL 100 1000", "BAR AAPL 1000", "BAR AAPL 1999", "BAR AAPL 999", "BAR AAPL 2000",
                  "TICK AAPL 105 1500", "TICK AAPL 98 1999", "TICK AAPL 101 2000",
                  "BAR AAPL 1000", "BAR AAPL 2000",
                  "TICK AAPL 99 1500", "BAR AAPL 1000",
                  "TICK AAPL 200 1499", "BAR AAPL 1000", "BAR MSFT 1000"]),
    script(1000, ["BAR AAPL 0"]),
    script(1000, ["TICK MSFT 50 1200", "TICK MSFT 51 1100", "BAR MSFT 1000",
                  "TICK MSFT 60 1100", "BAR MSFT 1000",
                  "TICK MSFT 53 1999", "BAR MSFT 1000",
                  "TICK MSFT 40 1999", "BAR MSFT 1500",
                  "TICK MSFT 52 2100", "BAR MSFT 2000",
                  "TICK MSFT 7 1600", "BAR MSFT 1000",
                  "TICK MSFT 99 1599", "TICK MSFT 1 0", "BAR MSFT 1000", "BAR MSFT 0"]),
    script(1000, ["TICK A 10 10000", "TICK B 20 100", "BAR B 0", "TICK A 11 9499", "BAR A 9000",
                  "TICK A 12 9500", "BAR A 9999"]),
    script(1, ["TICK X 3 5", "TICK X 4 5", "TICK X 9 6", "BAR X 5", "BAR X 6", "BAR X 4"]),
    script(60000, ["TICK X 1.5 59999", "TICK X 2.5 60000", "TICK X 0.5 59600", "BAR X 0", "BAR X 119999"]),
    script(10, ["TICK S -2.25 3", "TICK S -1.75 4", "BAR S 0"]),
]
for dur in [7, 100, 250, 1000]:
    tests.append(script(dur, rand_ticks(dur, 80, ["A", "B", "C"], 800, 200, 1)))
for dur in [10, 1000]:
    tests.append(script(dur, rand_ticks(dur, 3000, ["A", "B", "C", "D", "E"], 700, 50, 2)))
syms = [f"S{i}" for i in range(200)]
tests.append(script(1000, rand_ticks(1000, 100000, syms, 700, 2, 100)))
tests.append(script(60000, rand_ticks(60000, 100000, ["ONE"], 700, 1, 100)))


def query_heavy():
    lines, clock, m = [], 0, Model(1000)
    for _ in range(130000):
        clock += random.randint(0, 2)
        price = str(random.randint(1, 99)) + random.choice(["", ".25", ".5", ".75"])
        ts = max(0, clock - random.randint(0, 400))
        lines.append(f"TICK A {price} {ts}")
        m.tick("A", price, ts)
    for _ in range(50000):
        t = random.randint(0, 5 * clock)
        if m.safe("A", t):
            lines.append(f"BAR A {t}")
    return script(1000, lines)


tests.append(query_heavy())
print(json.dumps(tests))
