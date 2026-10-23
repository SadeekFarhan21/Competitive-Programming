# C25. Top Events

## Statement

A monitoring system receives a stream of event counters from many services. Each message reports the current total count of one event key. The dashboard must show, at any moment, the $K$ keys with the largest counts.

Each message is a pair `(key, count)`, where `count` is the key's **new absolute count**, not an increment. For a given key, counts never decrease, but the same count may be reported again.

`getTopK()` returns the $\min(K, d)$ keys with the largest current counts, where $d$ is the number of distinct keys seen so far. The keys are ordered by count in decreasing order. Keys with equal counts are ordered by key in increasing order, using `std::string` comparison (byte-wise, so uppercase letters come before lowercase ones).

Implement the class below. $K$ is fixed when the object is created.

```
class TopKEvents {
public:
    explicit TopKEvents(int k);
    void consume(const string& key, long long count);
    vector<string> getTopK() const;
};
```

## Input

The first line contains the integer $K$. Then the input contains one command per line, until the end of input:

- `CONSUME key count`: call `consume(key, count)`.
- `TOP`: call `getTopK()`.

A key is a non-empty string of letters and digits.

## Output

For each `TOP` command, print one line with the returned keys separated by single spaces. If no key has been consumed yet, print `EMPTY`.

## Constraints

- $2 \le K \le 100$
- At most $1.2 \cdot 10^5$ `CONSUME` commands and at most $2 \cdot 10^4$ `TOP` commands.
- At most $10^5$ distinct keys.
- $0 \le \text{count} \le 10^{18}$, and the counts reported for one key never decrease.

## Examples

```input
2
TOP
CONSUME a 5
TOP
CONSUME b 3
CONSUME c 4
TOP
CONSUME b 10
TOP
CONSUME c 5
TOP
CONSUME A 10
CONSUME A 10
TOP
```

## Note

Here $K = 2$.

1. No key has been consumed, so the first `TOP` prints `EMPTY`.
2. Only `a` (count $5$) exists, so `TOP` prints one key: `a`.
3. Counts are $a = 5$, $b = 3$, $c = 4$. The top two are `a c`.
4. The count of `b` becomes $10$ (it replaces $3$; it is not added to it). Now the top two are `b a`.
5. The count of `c` becomes $5$, tied with `a`. The tie is broken by key, and `a` $<$ `c`, so the answer is still `b a`.
6. `A` gets count $10$ (reported twice; the repeat changes nothing). It ties with `b`, and `A` $<$ `b` because uppercase letters come first, so the answer is `A b`.
