import json, random

random.seed(43)


def fmt(cases):
    return "\n".join([str(len(cases))] + [f"{a} {b}" for a, b in cases]) + "\n"


def num(digits, neg=None, zeros=0):
    s = str(random.randint(1, 9)) + "".join(random.choice("0123456789") for _ in range(digits - 1))
    if neg is None:
        neg = random.random() < 0.5
    return ("-" if neg else "") + "0" * zeros + s


tests = [
    fmt([("-123", "456")]),
    fmt([("2", "3"), ("123", "456")]),
    fmt([("-123", "-456"), ("123", "-456"), ("-1", "1")]),
    fmt([("0", "0"), ("0", "12345"), ("-0", "5"), ("-123", "0"), ("-000", "-0")]),
    fmt([("007", "006"), ("-0010", "0010"), ("0001", "0001")]),
    fmt([("9", "9"), ("999", "999"), ("99999999999", "1"), ("9" * 50, "9" * 50)]),
    fmt([("123456789012345678901234567890", "987654321098765432109876543210"),
         ("-31415926535897932384626433832795", "-27182818284590452353602874713527")]),
    fmt([("1" + "0" * 60, "1" + "0" * 45), ("-1" + "0" * 30, "0" * 5 + "1")]),
    fmt([(num(random.randint(1, 6)), num(random.randint(1, 6))) for _ in range(300)]),
    fmt([(num(random.randint(1, 18), zeros=random.choice([0, 0, 1, 3])),
          num(random.randint(1, 18), zeros=random.choice([0, 0, 2]))) for _ in range(300)]),
    fmt([(num(random.randint(20, 200)), num(random.randint(1, 200))) for _ in range(100)]),
    fmt([(num(5000, False), num(5000, True))]),
    fmt([("9" * 5000, "-" + "9" * 5000)]),
]
print(json.dumps(tests))
