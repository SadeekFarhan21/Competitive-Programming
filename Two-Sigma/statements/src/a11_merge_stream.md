# A11. Merge Stream

## Statement

A tick-data service receives quotes from many exchange feeds. Each feed is sorted by timestamp, and to save bandwidth each value is sent as the difference from the previous value of the same feed. Downstream consumers want one combined feed in time order, encoded the same way: each value as the difference from the previous value *they* received.

An element is a pair (data, timestamp). A stream is a list of elements with non-decreasing timestamps. Its data values are **delta-encoded**: the absolute value of an element is the absolute value of the previous element of the same stream plus its data. Implement the class below.

```
struct Element {
    int32_t data;
    int64_t timestamp;
};

class StreamsMerger {
public:
    void mergeStreams(const vector<vector<Element>>& streams);
    optional<Element> getNextElement();
};
```

- `mergeStreams(streams)` adds `streams[i]` to stream $i$, for every $i$. The streams must not be modified.
- Stream $i$ in a later call continues stream $i$ from earlier calls: its first delta is relative to the last absolute value of stream $i$ seen so far, or relative to $0$ if stream $i$ has never had an element. A call may pass fewer or more streams than earlier calls.
- Within a stream, timestamps never decrease, also across calls.
- Elements that have not been returned yet stay queued when `mergeStreams` is called again.
- `getNextElement()` removes and returns the queued element with the smallest timestamp. Among equal timestamps, the element from the lower stream index comes first; within one stream, the original order is kept. If nothing is queued, it returns `nullopt`.
- The returned element has the original timestamp, and its data is its absolute value minus the absolute value of the previously **returned** element. Before the first returned element, the previous absolute value is $0$. This state persists across `mergeStreams` calls.

## Input

The first line contains an integer $Q$, the number of commands. Then $Q$ commands follow.

- `MERGE k`, followed by $k$ lines. Line $i$ (0-indexed) describes stream $i$ as `m d_1 t_1 d_2 t_2 ... d_m t_m`: the number of elements $m$, then $m$ pairs of (delta data, timestamp). The program calls `mergeStreams` once with these $k$ streams. It prints nothing. $k$ may be $0$, and $m$ may be $0$.
- `NEXT` calls `getNextElement()` once.
- `DRAIN c` calls `getNextElement()` up to $c$ times, stopping early at the first `nullopt`.

## Output

- For each `NEXT`, print `data timestamp` of the returned element, or `NONE` if nothing was queued.
- For each `DRAIN`, print two integers: the number $r$ of elements returned, and a checksum $h$ of the returned sequence $(x_1, y_1), \ldots, (x_r, y_r)$ of (data, timestamp) pairs. The checksum starts at $h = 0$. For each element $j$ in order, $h$ is first replaced by $h \cdot 1000003 + x_j$, and then by $h \cdot 1000003 + y_j$. All arithmetic is on unsigned 64-bit integers (modulo $2^{64}$), with a negative $x_j$ converted to unsigned as two's complement. `DRAIN` exists so that long outputs can be checked compactly.

## Constraints

- Up to $4000$ streams, and up to $10^6$ elements in total over all `MERGE` commands
- Every absolute value, every input delta and every output delta fits in a signed 32-bit integer
- $0 \le t \le 10^{13}$ for every timestamp
- $1 \le c \le 10^{6}$ for every `DRAIN`

## Examples

```input
11
MERGE 2
3 10 1 2 4 -1 6
3 5 2 4 3 0 6
NEXT
NEXT
NEXT
NEXT
MERGE 3
1 1 8
0
2 7 5 1 9
NEXT
NEXT
NEXT
DRAIN 5
NEXT
```

## Note

The first `MERGE` gives two streams. Decoding the deltas:

| stream | deltas | absolute values | timestamps |
|---|---|---|---|
| 0 | $10, 2, -1$ | $10, 12, 11$ | $1, 4, 6$ |
| 1 | $5, 4, 0$ | $5, 9, 9$ | $2, 3, 6$ |

The first four `NEXT` commands return the absolute values $10, 5, 9, 12$ at timestamps $1, 2, 3, 4$. Their output deltas are $10 - 0 = 10$, $5 - 10 = -5$, $9 - 5 = 4$ and $12 - 9 = 3$. Still queued: $11$ at time $6$ (stream $0$) and $9$ at time $6$ (stream $1$).

The second `MERGE` call continues the streams. Stream $0$ gets delta $1$, i.e. absolute value $11 + 1 = 12$ at time $8$. Stream $1$ gets nothing. Stream $2$ is new, so its deltas $7, 1$ are relative to $0$: absolute values $7$ at time $5$ and $8$ at time $9$.

The next three `NEXT` commands return $7$ at time $5$ (delta $7 - 12 = -5$), then the two elements at time $6$. Stream $0$ has the lower index, so its $11$ comes first (delta $11 - 7 = 4$), followed by stream $1$'s $9$ (delta $9 - 11 = -2$).

`DRAIN 5` finds just two elements: $12$ at time $8$ (delta $3$) and $8$ at time $9$ (delta $-4$). It prints $r = 2$ and the checksum of the sequence $(3, 8), (-4, 9)$, which is $((3 \cdot P + 8) \cdot P - 4) \cdot P + 9$ with $P = 1000003$. The final `NEXT` finds the queue empty and prints `NONE`.
