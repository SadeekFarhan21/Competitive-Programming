## A11 Merge Stream
**Problem in one line:** Merge N timestamp-sorted, delta-encoded streams (fed in batches) into one stream in global timestamp order, re-delta-encoded against the previous output.

**Key idea:** Decode every element to its absolute value as it arrives and queue it per stream. A min-heap holds only each stream's head `(timestamp, stream index)`, so the smallest head pops first, ties go to the lower index, and order within a stream is automatic.

**Step by step:**
1. State:
   - `lastValueInStream[i]`: the running absolute value per stream.
   - `lastValueReturned`: the absolute value of the last element output.
   - `queuedPerStream[i]`: a `deque<Decoded{timestamp, value}>`.
   - `heads`: a min-heap of `StreamHead{timestamp, streamIndex}`.
2. `mergeStreams`: resize if this call has more streams, so new streams start at 0. For each stream, note `wasEmpty`, then for each element do `lastValueInStream[i] += data` and push `{timestamp, value}`.
3. If the queue was empty before this call, `pushHeadIfAny(i)`. If it wasn't empty, its head is already in `heads`.
4. `getNextElement`: empty `heads` → `nullopt`. Otherwise pop the head, take that stream's front `Decoded`, pop it, and `pushHeadIfAny(stream)` so its next element becomes the head.
5. Return `{value - lastValueReturned, timestamp}` (subtract in int64, cast to int32), then set `lastValueReturned = value`.
6. Comparator `PopsLater`: `a` pops after `b` if it has a later timestamp, or the same timestamp and a higher stream index. `priority_queue` puts the "largest" on top, so the comparator is written backwards.

**Worked example:** stream 0 = `[(5,t1), (3,t4)]`, stream 1 = `[(10,t2), (-4,t3)]` (data, timestamp)

| Step | What happens | State / output |
|---|---|---|
| decode s0 | 5, then 5+3 = 8 | `queuedPerStream[0] = [{1,5}, {4,8}]`, `heads` gets `{1, s0}` |
| decode s1 | 10, then 10−4 = 6 | `queuedPerStream[1] = [{2,10}, {3,6}]`, `heads` gets `{2, s1}` |
| next() | pop `(1,0)` → 5, push `(4,0)` | `5−0 = 5 @1` |
| next() | pop `(2,1)` → 10, push `(3,1)` | `10−5 = 5 @2` |
| next() | pop `(3,1)` → 6, s1 now empty | `6−10 = −4 @3` |
| next() | pop `(4,0)` → 8 | `8−6 = 2 @4` |
| next() | heap empty | `nullopt` |

**Complexity:** O(log N) per element in and out. Memory O(elements not yet returned).

**Edge cases / traps:**
- `lastValueInStream` and `lastValueReturned` persist across calls. Never reset them.
- Unreturned elements stay queued when `mergeStreams` is called again.
- A later call can have more streams. Resize, and start new streams from 0.
- Equal timestamps: the lower stream index first, then the original order within the stream. Pushing only heads gives you both for free.
- Without the `wasEmpty` check, a stream's head goes into the heap twice.
- The comparator direction: `priority_queue` is a max-heap, so return true when `a` should pop LATER. Subtract in int64 before casting to int32.

**If the interviewer asks:**
- *Why not push every element into the heap?* It costs O(log total) instead of O(log N), and ties within a stream would need a sequence number.
- *Why copy into deques?* The caller's vectors may not outlive the call, and you must not modify them.
- *Memory bound?* Only unreturned elements are stored. Streaming consumers keep it small.
- *Many streams, few elements each?* The heap is still at most N, and empty streams cost nothing.
