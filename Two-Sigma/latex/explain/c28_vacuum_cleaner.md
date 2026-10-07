## C28 Vacuum Cleaner
**Problem in one line:** Using only move up/down/left/right (returns false at a wall) and `clean()`, clean every cell reachable from an unknown start in an unknown room.

**Key idea:** Backtracking DFS in invented coordinates: start is (0,0). Clean, try each direction, recurse on success, then move back the opposite way. Remember visited cells and walls.

**Step by step:**
1. `explore(row, col)`: mark known, `clean()`.
2. For d in up, right, down, left: skip the neighbour if it's known.
3. If `move(d)` succeeds: `explore(neighbour)`, then `move((d + 2) % 4)` to come back.
4. If it fails: mark the neighbour known (a wall) so you never bump it again.

**Worked example:** room `X..` / `.X.` with the start at row 0, col 1 → (0,0) in our coordinates.
- Clean (0,0). Up: wall. Right: move to (0,1), clean; its up and right are walls; down: move to (1,1), clean, dead end, move up; left = (0,0) is known; move left back.
- Down from (0,0): wall. Left: wall.
- The cell at row 1, col 0 is not reachable (walled off), so it's correctly left alone. Result: OK.

**Complexity:** O(R·C) robot calls and time (times log for the set), O(R·C) space.

**Edge cases / traps:**
- Forgetting to move back after the recursive call: the robot is then somewhere other than where your coordinates say.
- Not recording walls: you bump them again (more calls, but not more moves).
- Budget: successful moves ≤ 4 × reachable cells. DFS uses 2 per tree edge, which is fine.
- Leaving the room behaves like hitting a wall.

**If the interviewer asks:**
- *Why invent coordinates?* The robot never tells you where it is; only relative positions matter.
- *What if the robot had a facing direction with turnLeft/turnRight?* Track the heading and rotate before each move; going back = turn 180°, move, turn 180°.
- *Recursion depth?* Up to the number of cells (14,400 here), which is fine; for huge rooms use an explicit stack of (cell, next direction).
