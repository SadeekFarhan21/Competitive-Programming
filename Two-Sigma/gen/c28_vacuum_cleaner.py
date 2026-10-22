import json, random

random.seed(489)


def fmt(rooms):
    out = [str(len(rooms))]
    for grid, r, c in rooms:
        out.append(f"{len(grid)} {len(grid[0])} {r} {c}")
        out += grid
    return "\n".join(out) + "\n"


def rand_room(R, C, wall_pct):
    g = []
    for _ in range(R):
        row = ""
        for _ in range(C):
            x = random.randrange(100)
            row += "X" if x < wall_pct else ("C" if x < wall_pct + 10 else ".")
        g.append(row)
    r, c = random.randrange(R), random.randrange(C)
    g[r] = g[r][:c] + "." + g[r][c + 1:]
    return g, r, c


def snake(R, C):
    g = []
    for i in range(R):
        if i % 2 == 0:
            g.append("." * C)
        elif i % 4 == 1:
            g.append("X" * (C - 1) + ".")
        else:
            g.append("." + "X" * (C - 1))
    return g


tests = [
    fmt([(["....", "....", "...."], 1, 2)]),
    fmt([(["."], 0, 0), (["C"], 0, 0)]),
    fmt([(["....", "....", "...."], 2, 3)]),
    fmt([(["..X..", ".XX.C", "...X.", "XC..."], 0, 0)]),
    fmt([([".........", "XXXXXXXX.", "........X", ".XXXXXX..", "......X.X"], 4, 0)]),
    fmt([(["..X..", "..X..", "XXX.."], 0, 0)]),
    fmt([([".........."], 0, 5), ([".", ".", ".", ".", "."], 2, 0)]),
    fmt([(["X.X", "X.X", "XXX"], 1, 1)]),
    fmt([rand_room(random.randint(1, 5), random.randint(1, 5), random.randrange(45)) for _ in range(300)]),
    fmt([rand_room(random.randint(1, 12), random.randint(1, 12), random.randrange(45)) for _ in range(300)]),
    fmt([rand_room(random.randint(20, 40), random.randint(20, 40), random.randrange(40)) for _ in range(20)]),
    fmt([(["." * 120] * 120, 60, 60)]),
    fmt([rand_room(120, 120, 15)]),
    fmt([(snake(120, 120), 0, 0)]),
    fmt([(snake(119, 120), 118, 119)]),
]
print(json.dumps(tests))
