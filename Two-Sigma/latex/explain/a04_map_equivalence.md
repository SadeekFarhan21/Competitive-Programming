## A04 Map Equivalence (Image Matching)
**Problem in one line:** Two same-size 0/1 grids; count land regions that are exactly the same set of cells in both.

**Key idea:** Flood-fill both grids so every land cell gets a region id. A region r of A matches if all its cells fall in one region s of B and both have the same size. Equal size means s has no extra cells outside r. Use an explicit stack, because a 700 × 700 region would overflow the recursion stack.

**Step by step:**
1. `labelRegions(grid)` gives each cell a region id, or −1 for water, using an iterative DFS that labels a cell when it is pushed.
2. One pass over the cells:
   - count `sizeB[regionB]`;
   - for an A-land cell in region r: `sizeA[r]++`;
   - record `partner[r] = regionB` on the first cell; if a later cell disagrees (another B region, or water = −1), set it to MIXED.
3. Count the r with `partner[r] ≥ 0` and `sizeA[r] == sizeB[partner[r]]`.

**Worked example:** grid1 = `[111, 100, 100]`, grid2 = `[111, 100, 101]`.
- A has one region r0 = {(0,0),(0,1),(0,2),(1,0),(2,0)}, size 5.
- B has s0 = the same 5 cells, plus s1 = {(2,2)}.
- Every cell of r0 is in s0 → partner = s0; sizes 5 = 5 → match.
- Answer **1** (s1 has no partner).

With grid1 = `[111, 101, 100]`, A's region also contains (1,2), which is water in B → MIXED → answer **0**.

**Complexity:** O(n · m) time and space.

**Edge cases / traps:**
- A region of A that is only part of a bigger B region does not match: the size check catches it.
- A B region that is part of a bigger A region doesn't match either: that A region touches water or another region in B, so it's MIXED.
- 4-directional connectivity only.
- Empty grids → 0.
- Recursive DFS can overflow on big grids.

**If the interviewer asks:**
- *Without labelling B?* Flood-fill A's region and check each cell is 1 in B, then flood-fill B from one of those cells and compare sizes. It's the same complexity, but more code.
- *Union-find instead?* Yes: label with a DSU per grid, then compare the same way.
- *Shape match anywhere (translation allowed)?* Normalise each region's cells relative to its top-left cell and compare the sets with hashing.
