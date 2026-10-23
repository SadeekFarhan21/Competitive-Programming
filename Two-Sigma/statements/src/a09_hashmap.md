# A09. HashMap from Scratch

## Statement

A market-data service keeps a lookup table from instrument ids to their latest quantities. The platform team has banned the standard library containers from this hot path and asks you to write the table yourself, with collisions resolved by chaining and with automatic growth.

Implement a hash map from `long long` keys to `long long` values. You may **not** use any standard hash table or tree container (`unordered_map`, `unordered_set`, `map`, `set`). Store the entries in an array of buckets, where each bucket is a linked list of (key, value) nodes.

```
class HashMap {
public:
    explicit HashMap(bool badHash = false);
    void put(long long key, long long value);
    optional<long long> get(long long key) const;
    bool remove(long long key);
    size_t size() const;
    size_t bucketCount() const;
};
```

The operations must behave as follows.

- `put(k, v)` inserts key $k$ with value $v$, or overwrites the value if $k$ is already present.
- `get(k)` returns the value stored for $k$, or `nullopt` if $k$ is absent.
- `remove(k)` deletes $k$ and returns `true` if $k$ was present; otherwise it returns `false`.
- `size()` returns the number of keys in the map. `bucketCount()` returns the current number of buckets.

The bucket count is fully specified, and the tests check it.

- A new map has $16$ buckets.
- After a `put` that **adds** a new key, if $\text{size} > 0.75 \cdot \text{buckets}$, the bucket count doubles and every entry is rehashed into the new array.
- A `put` that only updates an existing key never resizes. `remove` never shrinks the table.

`HashMap(true)` must send every key to bucket $0$ (a deliberately bad hash), so that long collision chains are tested. All operations, including resizing, must still behave correctly. `HashMap()` uses a real hash function of your choice. Keys can be negative.

## Input

The first line contains an integer $Q$, the number of commands. Each of the next $Q$ lines contains one command. Before the first command the program holds a fresh `HashMap()`.

- `NEW` replaces the current map with a fresh `HashMap()`.
- `NEWBAD` replaces the current map with a fresh `HashMap(true)`.
- `PUT k v` calls `put(k, v)`. It prints nothing.
- `GET k` calls `get(k)`.
- `DEL k` calls `remove(k)`.
- `SIZE` calls `size()`.
- `CAP` calls `bucketCount()`.

## Output

Print one line for each `GET`, `DEL`, `SIZE` and `CAP` command, in order.

- `GET`: the value, or `NONE` if the key is absent.
- `DEL`: `1` if the key was removed, otherwise `0`.
- `SIZE` and `CAP`: the returned number.

## Constraints

- $1 \le Q \le 3 \cdot 10^5$
- $|k|, |v| \le 10^{18}$
- While a map created by `NEWBAD` is in use, it holds at most $2000$ keys at any time

## Examples

```input
18
CAP
PUT 1 10
PUT -7 20
PUT 1 30
GET 1
GET 5
SIZE
DEL -7
DEL -7
SIZE
NEWBAD
PUT 3 1
PUT 4 2
PUT 5 3
DEL 4
GET 5
GET 3
SIZE
```

```input
16
PUT 0 0
PUT 1 1
PUT 2 2
PUT 3 3
PUT 4 4
PUT 5 5
PUT 6 6
PUT 7 7
PUT 8 8
PUT 9 9
PUT 10 10
PUT 11 11
CAP
PUT 12 12
CAP
GET 12
```

## Note

In the first example the new map starts with $16$ buckets. Key $1$ is inserted with value $10$ and then overwritten with $30$, so `GET 1` prints `30` and the map holds $2$ keys ($1$ and $-7$). Key $5$ was never inserted, so `GET 5` prints `NONE`. The first `DEL -7` removes the key and prints `1`. The second one finds nothing and prints `0`. After that the size is $1$.

`NEWBAD` discards the old map and creates a new one in which every key lands in bucket $0$. Keys $3$, $4$, $5$ are inserted into the same chain, and key $4$ is removed from the middle of it. Keys $5$ and $3$ must still be found, and the size is $2$.

In the second example, keys $0$ to $11$ make the size $12$. Since $12 \le 0.75 \cdot 16 = 12$, there is no resize and `CAP` prints `16`. Adding key $12$ makes the size $13 > 12$, so the table doubles to $32$ buckets, and every entry, including key $12$, is still found after rehashing.
