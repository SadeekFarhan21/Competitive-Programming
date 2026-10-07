import json, random

random.seed(7)


def enc_text(s):
    return f"ENCODE {s}"


def enc_bytes(bs):
    return f"ENCODEB {len(bs)}\n" + " ".join(map(str, bs))


def script(strings):
    # each item: str (printable token) or list of byte values; each is encoded then decoded
    lines = []
    for x in strings:
        if isinstance(x, str):
            lines.append(enc_text(x))
        else:
            lines.append(enc_bytes(x))
        lines.append("DECODE")
    return "\n".join([str(len(lines))] + lines) + "\n"


def b(s):
    return list(s.encode("latin-1"))


tests = []
tests.append(script(["abracadabra"]))
tests.append(script([[]]))                                 # empty string
tests.append(script(["a", "aaaaaaa", "zzz"]))              # one distinct char
tests.append(script(["aaabbc", "abcd", "ab", "aaaaaaaaab"]))
tests.append(script([b("the quick brown fox jumps over the lazy dog")]))
tests.append(script(["e" * 1000 + "x" * 10 + "y" * 10 + "z"]))
tests.append(script([[0, 0, 200, 255, 10, 32, 128, 0]]))   # NUL, high bytes, whitespace
tests.append(script([list(range(256))]))                   # 256 equal frequencies
tests.append(script(["aaaaabbbc", "xyzxyzxyzq", "a", "ba", [], b("hello world")]))  # alternating alphabets

fib = []
a, c = 1, 1
for i in range(20):
    fib += [ord("a") + i] * a
    a, c = c, a + c
random.shuffle(fib)
tests.append(script([fib]))                                 # Fibonacci frequencies


def rand_bytes(n, alpha, skewed):
    out = []
    for _ in range(n):
        if skewed:
            x = 0
            while x + 1 < alpha and random.random() < 1 / 3:
                x += 1
        else:
            x = random.randrange(alpha)
        out.append(x)
    return out


tests.append(script([rand_bytes(random.randrange(60), random.randint(1, 6), False) for _ in range(50)]))
tests.append(script([rand_bytes(random.randrange(200), random.randint(1, 256), i % 2 == 1) for i in range(60)]))
tests.append(script([rand_bytes(5000, 256, True), rand_bytes(5000, 3, False)]))

# large
tests.append(script([[33 + min(60, int(random.expovariate(0.7))) for _ in range(500000)]]))

print(json.dumps(tests))
