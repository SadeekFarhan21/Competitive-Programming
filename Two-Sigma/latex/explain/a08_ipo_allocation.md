## A08 Shares (IPO Allocation)
**Problem in one line:** Allocate a limited share supply by price groups (highest first), round-robin by timestamp inside a tied group, and return the ids that got nothing.

**Key idea:** One global sort (price desc, time asc, id asc) puts each price group in a contiguous block already in round-robin order; a queue gives one share per turn.

**Step by step:**
1. Copy and sort the bids by (price desc, timestamp asc, id asc).
2. Find each block of bids with the same price (`groupEnd`), then hand it out with `allocateGroup`.
3. Queue `(index, shares wanted)` for the block. While supply > 0 and the queue isn't empty: pop the front, give 1 share, push it back if it still wants more.
4. Bidders in the block with 0 received → `gotNothing`.
5. Move to the next block; at the end, sort `gotNothing`.

**Worked example:** total 3, bids `[1,5,5,0] [2,7,8,1] [3,7,1,5] [4,10,2,2]`
- Sorted: 4 (price 10), 2 (7, t1), 3 (7, t5), 1 (5).
- Price 10: bidder 4 gets 2 → 1 share left.
- Price 7: queue [2, 3]; bidder 2 gets 1 → supply 0. Bidder 3 gets nothing.
- Price 5: no supply; bidder 1 gets nothing.
- Answer **[1, 3]**.

**Complexity:** O(n log n + totalShares) time, O(n) space.

**Edge cases / traps:**
- Sort the group by timestamp BEFORE the round-robin (the global sort does it).
- Supply can run out mid-pass: later bidders in that pass get nothing.
- Equal timestamps → order by id.
- No supply → everyone is unallocated; empty bids → empty answer.

**If the interviewer asks:**
- *Why is one global sort enough?* Groups are contiguous after sorting by price, and within a group they're already in timestamp order.
- *Supply of 1e9?* Hand out whole rounds at once: with k active and smallest remaining need m, if supply ≥ m·k give everyone m; otherwise give ⌊supply/k⌋ each and 1 more to the first (supply mod k).
- *Return each bidder's allocation instead?* Keep `received` per bidder and output it.
