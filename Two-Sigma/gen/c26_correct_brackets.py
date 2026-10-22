import json, random

random.seed(2)


def fmt(cases):
    out = [str(len(cases))]
    for s in cases:
        out.append(str(len(s)) + (" " + s if s else ""))
    return "\n".join(out) + "\n"


def rand_str(n):
    return "".join(random.choice("()") for _ in range(n))


def valid(k):
    s, open_ = [], 0
    for i in range(2 * k):
        if open_ == 0 or (open_ < 2 * k - i - open_ and random.random() < 0.5):
            s.append("("); open_ += 1
        else:
            s.append(")"); open_ -= 1
    return "".join(s)


def near_valid(k):
    s = valid(k)
    i = random.randrange(len(s))
    return s[:i] + s[i + 1:]


tests = [
    fmt(["(())"]),
    fmt([""]),
    fmt(["(", ")"]),
    fmt(["(()", "((", "()("]),
    fmt(["())", ")(", "))", "()))"]),
    fmt(["(((", ")))"]),
    fmt([")()", "()())"]),
    fmt(["(()()", "()())()", "((())", "(()))", ")(()"]),
    fmt([rand_str(random.randint(0, 8)) for _ in range(500)]),
    fmt([near_valid(random.randint(1, 10)) for _ in range(500)]),
    fmt([near_valid(random.randint(1, 100)) for _ in range(300)]),
    fmt([rand_str(random.randint(1, 50)) for _ in range(300)]),
    fmt(["(" * 500000 + ")" * 499999]),
    fmt([near_valid(500000)]),
    fmt([")" + "(" * 499999 + ")" * 500000]),
    fmt([rand_str(1000000)]),
]
print(json.dumps(tests))
