import bisect, json, random
from fractions import Fraction

random.seed(929)
INT_MAX, INT_MIN = 2**31 - 1, -2**31


def show(v):
    # what the driver prints: 6 decimals, never -0.000000
    s = "%.6f" % v
    return "0.000000" if s == "-0.000000" else s


def exact_show(v):
    # v is a Fraction; None if it sits exactly on a rounding tie
    scaled = v * 1_000_000
    lo = scaled.numerator // scaled.denominator
    frac = scaled - lo
    if frac == Fraction(1, 2):
        return None
    units = lo + (1 if frac > Fraction(1, 2) else 0)
    sign = "-" if units < 0 else ""
    units = abs(units)
    s = "%s%d.%06d" % (sign, units // 1_000_000, units % 1_000_000)
    return "0.000000" if s == "-0.000000" else s


def double_answers(x1, y1, x2, y2, x):
    # the usual ways people write the formula with doubles
    dx, rise, run = float(x - x1), float(y2 - y1), float(x2 - x1)
    return [
        y1 + dx * rise / run,
        y1 + rise * (dx / run),
        y1 + rise / run * dx,
        (float(y1) * float(x2 - x) + float(y2) * dx) / run,
    ]


def stable(xs, ys, x):
    """True if every double formula prints the exact answer, so the expected output
    does not depend on how the solution was written."""
    i = bisect.bisect_right(xs, x) - 1
    if xs[i] == x:
        return True  # exact match: the rule says return y itself
    x1, y1, x2, y2 = xs[i], ys[i], xs[i + 1], ys[i + 1]
    want = exact_show(y1 + Fraction(x - x1) * (y2 - y1) / (x2 - x1))
    return want is not None and all(show(v) == want for v in double_answers(x1, y1, x2, y2, x))


def keep_stable(xs, ys, queries):
    return [x for x in queries if stable(xs, ys, x)]


def fmt(points, queries):
    xs = [p[0] for p in points]
    ys = [p[1] for p in points]
    queries = keep_stable(xs, ys, queries)
    out = [str(len(points))]
    out += ["%d %d" % p for p in points]
    out.append(str(len(queries)))
    out.append(" ".join(map(str, queries)))
    return "\n".join(out) + "\n"


def rand_points(n, xlo, xhi, ylo, yhi):
    xs = sorted(random.sample(range(xlo, xhi + 1), n))
    return [(x, random.randint(ylo, yhi)) for x in xs]


def rand_queries(points, q, exact_share=0.2):
    xs = [p[0] for p in points]
    out = []
    for _ in range(q):
        if random.random() < exact_share:
            out.append(random.choice(xs))
        else:
            out.append(random.randint(xs[0], xs[-1]))
    return out


tests = [
    # prompt-style example
    fmt([(0, 0), (10, 100), (20, 0)], [0, 5, 10, 15, 20]),
    # two points, both ends and the middle
    fmt([(1, 1), (3, 5)], [1, 2, 3]),
    # every query is a known x, including the last one
    fmt([(-5, 7), (0, -3), (2, 11), (9, 4)], [9, -5, 2, 0, 9, 9]),
    # negative coordinates and slopes, unsorted queries with duplicates
    fmt([(-100, 50), (-40, -70), (10, -70), (35, 30)], [30, -100, -70, -40, 0, 10, 20, -55, 30]),
    # fractional answers: thirds, sevenths, negative fractions
    fmt([(0, 0), (3, 1), (10, 2), (17, -5)], [1, 2, 4, 5, 6, 8, 11, 12, 16]),
    # results that round to zero from below must print 0.000000
    fmt([(0, -1), (3000000, 0), (3000001, 5)], [2999999, 2999998, 2700000, 3000000]),
    # products overflow int and long long
    fmt([(INT_MIN, INT_MIN), (INT_MAX, INT_MAX)], [INT_MIN, -1, 0, 1, 123456789, -987654321, INT_MAX]),
    fmt([(-2000000000, 2000000000), (2000000000, -2000000000)], [-2000000000, -1999999999, 0, 7, 1999999999, 2000000000]),
    fmt([(INT_MIN, INT_MAX), (0, INT_MIN), (INT_MAX, INT_MAX)], [INT_MIN + 1, -1, 1, INT_MAX - 1, 1000000000, -1000000000]),
    # flat segments and steep segments next to each other
    fmt([(0, 5), (1, 5), (2, 1000000000), (1000000000, 1000000000)], [0, 1, 2, 500000000, 999999999]),
]
for _ in range(4):
    pts = rand_points(random.randint(2, 8), -30, 30, -20, 20)
    tests.append(fmt(pts, rand_queries(pts, 40)))
pts = rand_points(2000, -10**6, 10**6, -10**6, 10**6)
tests.append(fmt(pts, rand_queries(pts, 5000)))
pts = rand_points(500, INT_MIN, INT_MAX, INT_MIN, INT_MAX)
tests.append(fmt(pts, rand_queries(pts, 3000)))
# max n, many queries (answer size capped at ~1 MB by the testcase format)
pts = rand_points(200000, -10**6, 10**6, -10**4, 10**4)
tests.append(fmt(pts, rand_queries(pts, 60000)))
print(json.dumps(tests))
