## A06 Code Compilation
**Problem in one line:** Given compile times and dependencies, with unlimited parallel workers, output the build as time slices `"<duration>,<names running>"`.

**Key idea:** A topological sort (Kahn) gives each codebase's start = latest finish of its dependencies. Then sweep the start/finish times: between two consecutive event times the running set is fixed, so each gap is one slice.

**Step by step:**
1. Count unfinished dependencies (`waitingOn`) and build `dependents[d]`.
2. Queue every codebase with 0 dependencies. Pop u: `finish = start[u] + time[u]`; for each dependent v, `start[v] = max(start[v], finish)` and decrement its count; if it hits 0, queue it.
3. If fewer than n were processed → cycle → return `{}`.
4. Collect event times (every start and finish). Walk them in order: remove whoever finishes now, add whoever starts now.
5. If something is running, emit `(nextTime - now)` plus the running names.

**Worked example:** times A1 B3 C2 D2 E4, deps B←A, C←A, D←B,C, E←A,C
- Starts: A0, B1, C1, E3 (after C ends at 3), D4 (after B ends at 4). Finishes: A1, B4, C3, E7, D6.
- Event times: 0,1,3,4,6,7.

| Gap | Running | Slice |
|---|---|---|
| 0–1 | A | `1,A` |
| 1–3 | B, C | `2,B,C` |
| 3–4 | B, E | `1,B,E` |
| 4–6 | D, E | `2,D,E` |
| 6–7 | E | `1,E` |

**Complexity:** O((n + m) log n) time with ordered maps, O(n + m) space plus output.

**Edge cases / traps:**
- Cycle (including self-dependency) → `{}`.
- Empty input → `{}` (no slices).
- Wait for the SLOWEST dependency (max of finishes), not the first.
- At an event time, one codebase can finish exactly as another starts; both changes happen before you emit the next slice.
- A key in `deps` may map to an empty set.

**If the interviewer asks:**
- *Total build time?* The max finish time (critical path length).
- *Limited to k workers?* It becomes a scheduling problem (NP-hard in general); simulate with a ready queue plus a min-heap of running finish times, using a priority rule such as longest remaining path first.
- *Why Kahn instead of DFS?* It detects cycles for free (processed < n) and naturally relaxes start times in dependency order.
