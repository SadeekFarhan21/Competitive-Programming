## A13 Malloc
**Problem in one line:** Simulate `malloc` and `free` over an int array, keeping all bookkeeping inside the array itself, with first-fit, splitting and coalescing, and exact addresses checked.

**Key idea:** An implicit free list. Each chunk starts with a 2-cell header `[capacity, isFree]`, and the next chunk's header is at `h + 2 + capacity`. Walking from 0 visits every chunk in address order.

**Step by step:**
1. Constructor: one free chunk, `mem[0] = n - 2`, `mem[1] = 1`.
2. `malloc(size)`: if `size <= 0` → -1. Walk the headers from 0 and take the first free chunk with `capacity >= size`.
3. If `leftover = capacity - size > 2`, split: write a new free header at `h + 2 + size` with capacity `leftover - 2`, and set `mem[h] = size`. Otherwise keep the whole chunk.
4. Mark it used and return `h + 2`.
5. `free(ptr)`: walk from 0 until `h + 2 == ptr`, remembering `prev`. Mark it free.
6. If the next chunk is free, `mem[h] += 2 + capacity(next)`. Then, if `prev` is free, `mem[prev] += 2 + capacity(h)`.

**Worked example:** n = 20

| Op | Result | Chunks (header: cap, state) |
|---|---|---|
| start | | 0: 18 free |
| malloc(5) | 2 | 0: 5 used, 7: 11 free |
| malloc(3) | 9 | 0: 5 used, 7: 3 used, 12: 6 free |
| free(2) | | 0: 5 free, 7: 3 used, 12: 6 free |
| free(9) | | 7 absorbs 12 → 7: 11 free, then 0 absorbs 7 → 0: 18 free |

**Complexity:** O(number of chunks) per malloc or free. No extra memory beyond `mem`.

**Edge cases / traps:**
- Split only when leftover > 2. A leftover of exactly 2 would be a header with 0 payload, so hand out the whole chunk.
- Merge next first, then previous, so one `free` can join three chunks into one.
- Return `-1` for `size <= 0` or when nothing fits.
- Never touch payload cells. The tests write into them and check they stay unchanged.
- Exact addresses are tested, so first fit means scanning from address 0 every time.

**If the interviewer asks:**
- *Why walk from 0 in free?* To find the previous chunk. A footer (boundary tag) at the end of each chunk would make finding the previous chunk O(1).
- *Faster malloc?* An explicit free list (linked through free payloads), or segregated lists by size class.
- *First fit vs best fit?* First fit is fast and simple. Best fit causes less fragmentation but needs a full scan or a sorted structure.
- *Alignment?* Round `size` up to the alignment, e.g. 8 bytes, before searching.
