## A01 Maximum Drawdown
**Problem in one line:** Return the largest peak-to-trough drop `prices[i] - prices[j]` with i < j, or 0 if prices never fall.

**Key idea:** Keep the highest price seen so far; each day's drop from that peak is a candidate. One pass.

**Step by step:**
1. `peakSoFar = -inf`, `worstDrop = 0`.
2. For each price: `peakSoFar = max(peakSoFar, price)`, then `worstDrop = max(worstDrop, peakSoFar - price)`.
3. Return `worstDrop`.

**Worked example:** `[1, 9, 6, 7, 5, 8]`

| price | peakSoFar | drop | worstDrop |
|---|---|---|---|
| 1 | 1 | 0 | 0 |
| 9 | 9 | 0 | 0 |
| 6 | 9 | 3 | 3 |
| 7 | 9 | 2 | 3 |
| 5 | 9 | 4 | **4** |
| 8 | 9 | 1 | 4 |

**Complexity:** O(n) time, O(1) space.

**Edge cases / traps:**
- The peak must come before the trough: `[1, 10]` → 0, not 9.
- Empty or a single price → 0. Rising prices → 0. Equal prices are not a drop.
- Update the peak before computing the drop (or start the answer at 0); either way, today vs today is 0.

**If the interviewer asks:**
- *Return the dates too?* Track the peak's index; when the best improves, save (peakIdx, i). Use `if (p > peak) {...} else if (peak - p > best) {...}`.
- *Percentage drawdown?* `(peak - p) / peak`, same pass, but the winning pair can differ from the absolute version.
- *Streaming?* This loop is already online: it reports the answer so far after each price.
- *Every window of length k?* See B17.
