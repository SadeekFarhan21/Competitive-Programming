# A13. Malloc

## Statement

A low-latency trading engine cannot afford calls into the operating system's allocator on its hot path. Instead it reserves one large array at startup and manages that memory itself. You are asked to write this allocator.

Simulate a memory allocator over an `int` array `mem` of size $n$, using array indices as addresses. All bookkeeping must live inside `mem` itself: you may not use auxiliary containers whose size is proportional to $n$.

```
class Allocator {
public:
    explicit Allocator(int n) : mem(n, 0) { ... }
    int malloc(int size);
    void free(int ptr);
    int& at(int addr) { return mem[addr]; }   // provided
private:
    vector<int> mem;
};
```

Memory is divided into consecutive **chunks** that cover the whole array. Every chunk consists of a $2$-cell header followed by its payload. A chunk is either free or allocated. The *capacity* of a chunk is the number of payload cells. The layout is fully specified, because the tests check the exact addresses returned.

- Initially the whole array is one free chunk: header at $0$ and $1$, payload from $2$ to $n - 1$ (capacity $n - 2$).
- `malloc(size)` uses **first fit**: scan the chunks from address $0$ upwards and take the first free chunk whose capacity is at least `size`. It returns the address of the first payload cell, i.e. the cell right after the header.
- Let $L$ be the chosen chunk's capacity minus `size`. If $L > 2$, the chunk is split: the allocated chunk gets capacity exactly `size`, and the remaining $L$ cells right after its payload become a new free chunk (a $2$-cell header and capacity $L - 2$). Otherwise the whole chunk, with all its capacity, is allocated.
- `malloc` returns $-1$ if no free chunk is large enough, or if $\text{size} \le 0$.
- `free(ptr)` marks the chunk whose payload starts at `ptr` as free. If the next chunk is free, the two are merged into one. If the previous chunk is free, they are merged too. Adjacent free chunks therefore never stay separate. `ptr` is always a live pointer returned by `malloc`.
- Payload cells of an allocated chunk belong to the caller. The tests write arbitrary values into them through `at()`, including values that may look like headers, and expect them unchanged until the chunk is freed.

## Input

The first line contains two integers $n$ and $Q$: the array size and the number of commands. Each of the next $Q$ lines contains one command.

- `MALLOC size` calls `malloc(size)`.
- `FREE p` calls `free(p)`.
- `WRITE p len val` sets `at(p)`, $\ldots$, `at(p + len - 1)` to `val`. These cells always lie inside one live payload.
- `CHECK p len val` checks whether `at(p)`, $\ldots$, `at(p + len - 1)` all still equal `val`. These cells always lie inside one live payload.

## Output

- For each `MALLOC`, print the returned address.
- For each `CHECK`, print `OK` if all the cells still equal `val`, otherwise `CORRUPT`.

## Constraints

- $3 \le n \le 2 \cdot 10^5$
- At most about $1000$ blocks are allocated at any time
- $-10^9 \le \texttt{val} \le 10^9$

## Examples

```input
20 17
MALLOC 4
MALLOC 3
MALLOC 5
MALLOC 1
WRITE 2 4 7
FREE 8
MALLOC 4
MALLOC 1
CHECK 2 4 7
FREE 2
FREE 8
MALLOC 10
MALLOC 9
FREE 13
FREE 2
MALLOC 0
MALLOC 18
```

## Note

Here $n = 20$. In the diagrams below, `H H` marks the two header cells of a chunk.

`MALLOC 4` takes the initial free chunk, of capacity $18$. The leftover is $14 > 2$, so it is split. `MALLOC 3` takes the new free chunk (capacity $12$, leftover $9$), which is split again. `MALLOC 5` takes the last free chunk, of capacity $7$. The leftover would be $2$, which is not more than $2$; the whole chunk is allocated. Nothing is free now, and `MALLOC 1` returns $-1$.

```
addr  0 1 | 2 .. 5 | 6 7 | 8 .. 10 | 11 12 | 13 .. 19
      H H | used 4 | H H | used 3  | H  H  | used 7
```

`WRITE` fills the payload $2$–$5$ with $7$. `FREE 8` frees the middle chunk (capacity $3$). Its neighbours are allocated, so nothing merges. `MALLOC 4` finds no free chunk with capacity $\ge 4$ and returns $-1$. `MALLOC 1` takes the chunk at $8$. The leftover is $2$, so it is not split, and the caller gets all $3$ cells. `CHECK` confirms the payload at $2$ was not touched.

`FREE 2` frees the first chunk. Then `FREE 8` frees the middle chunk, which merges with the free chunk before it:

```
addr  0 1 | 2 ........ 10 | 11 12 | 13 .. 19
      H H | free, cap 9   | H  H  | used 7
```

`MALLOC 10` returns $-1$, because the only free chunk has capacity $9$. `MALLOC 9` fits exactly and returns $2$. `FREE 13` frees the last chunk, and `FREE 2` frees the first one, which merges with the free chunk after it. The array is one free chunk of capacity $18$ again. `MALLOC 0` returns $-1$ because the size is not positive, and `MALLOC 18` returns $2$.
