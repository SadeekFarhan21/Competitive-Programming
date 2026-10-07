import json, random

random.seed(909)
PRINTABLE = [chr(c) for c in range(33, 127)]


def fmt(strs):
    return "\n".join([str(len(strs))] + strs) + "\n"


def rand_str(n, alphabet, skew=False):
    if skew:
        w = [1.0 / (i + 1) for i in range(len(alphabet))]
        return "".join(random.choices(alphabet, weights=w, k=n))
    return "".join(random.choice(alphabet) for _ in range(n))


tests = [
    fmt(["aabbbc"]),
    fmt(["zzzz", "x"]),
    fmt(["ab", "ba", "abb", "aab"]),
    fmt(["abcd", "aabc", "abcdefgh"]),
    fmt(["hello", "mississippi", "abracadabra", "Two_Sigma!"]),
    fmt([rand_str(random.randint(1, 10), list("abc")) for _ in range(500)]),
    fmt([rand_str(random.randint(1, 40), list("abcdefgh")) for _ in range(500)]),
    fmt([rand_str(random.randint(1, 60), PRINTABLE) for _ in range(300)]),
    fmt([rand_str(1000, PRINTABLE, True) for _ in range(20)]),
    fmt([rand_str(100000, list("ab"), True)]),
    fmt([rand_str(100000, PRINTABLE, True)]),
    fmt(["q" * 100000]),
]
print(json.dumps(tests))
