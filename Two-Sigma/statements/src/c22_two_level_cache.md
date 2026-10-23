# C22. Multi-Level Cache Simulator

## Statement

A pricing service reads reference data from a slow backing store. To speed it up, the team puts two caches in front of the store: a small fast level **L1** and a larger level **L2**. You must simulate this cache exactly, including when values are written back to the store.

Both levels have a fixed capacity and use **least-recently-used (LRU)** eviction. Each level keeps its entries in order of recency. The levels are *exclusive*: a key is in at most one of L1 and L2 at any time.

The cache supports three operations.

`get(key)` handles the first case that applies:

- If `key` is in L1, it becomes the most recently used entry of L1. Return its value.
- If `key` is in L2, remove it from L2 and insert it into L1 as the most recent entry, then handle evictions. Return its value.
- If `key` is in the backing store, insert it (with the store's value) into L1 as the most recent entry, then handle evictions. Return its value.
- Otherwise return $-1$ and cache nothing.

`put(key, value)`: if `key` is in L2, remove it from L2. Write `key` with `value` into L1 as the most recent entry (replacing any old value in L1), then handle evictions.

`flush()`: write every entry of L1 and L2 into the backing store. Both levels keep their contents unchanged.

**Evictions.** If L1 holds more entries than its capacity, its least recently used entry moves to L2 as the most recent entry of L2. If L2 then holds more entries than its capacity, its least recently used entry is written into the backing store and leaves the cache.

The backing store changes **only** on an L2 eviction or on `flush()`. Writing an entry into the store sets the store's value for that key (inserting the key if needed). Reading from the store never removes the key from it.

Implement the class below. The constructor receives the backing store by reference; the driver prints that same map.

```
class TwoLevelCache {
public:
    TwoLevelCache(int l1Capacity, int l2Capacity, unordered_map<int, int>& backing);
    int get(int key);
    void put(int key, int value);
    void flush();
};
```

## Input

The first line contains three integers $c_1$, $c_2$ and $s$: the capacity of L1, the capacity of L2, and the number of entries initially in the backing store.

Each of the next $s$ lines contains two integers `key value`, an entry of the initial store. Keys are distinct.

The next line contains an integer $Q$, the number of commands. Each of the next $Q$ lines is one command:

- `GET k`: call `get(k)`.
- `PUT k v`: call `put(k, v)`.
- `FLUSH`: call `flush()`.
- `STORE`: print the current contents of the backing store.

## Output

For each `GET` command, print the returned value on its own line.

For each `STORE` command, print one line with every entry of the backing store as `k:v`, sorted by key in increasing order and separated by single spaces. If the store is empty, print `EMPTY`.

## Constraints

- $1 \le c_1, c_2 \le 10^4$
- $0 \le s \le 10^5$
- $1 \le Q \le 2 \cdot 10^5$
- Keys are 32-bit signed integers (they may be negative).
- $0 \le v \le 10^9$ for every value, in the store and in `PUT`.

## Examples

```input
2 1 2
1 10
2 20
12
PUT 5 50
PUT 6 60
GET 1
GET 5
PUT 7 70
STORE
PUT 1 11
GET 6
GET 3
STORE
FLUSH
STORE
```

## Note

Levels are listed from most to least recently used. After `PUT 5 50` and `PUT 6 60`, L1 $= [6, 5]$ and L2 is empty.

- `GET 1`: key $1$ is only in the store, so it enters L1 and `10` is printed. L1 would be $[1, 6, 5]$, so $5$ moves to L2.
- `GET 5`: an L2 hit, so `50` is printed. Key $5$ moves to L1, which pushes $6$ to L2. L1 $= [5, 1]$, L2 $= [6]$.
- `PUT 7 70`: L1 pushes $1$ to L2. L2 would be $[1, 6]$, so $6$ is evicted and written to the store. L1 $= [7, 5]$, L2 $= [1]$. The first `STORE` prints `1:10 2:20 6:60`.
- `PUT 1 11`: key $1$ leaves L2 and enters L1 with value $11$; $5$ moves to L2. L1 $= [1, 7]$, L2 $= [5]$. The store still holds the old value $10$ for key $1$.
- `GET 6`: a miss in both levels, but the store has $6$, so `60` is printed. L1 pushes $7$ to L2, and L2 evicts $5$ to the store. L1 $= [6, 1]$, L2 $= [7]$.
- `GET 3` finds key $3$ nowhere and prints `-1`. Then `FLUSH` writes $6:60$, $1:11$ and $7:70$ to the store.
