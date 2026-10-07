## C26 Correct Brackets
**Problem in one line:** Count the (position, bracket) pairs where inserting one `(` or `)` into `s` makes a valid bracket sequence.

**Key idea:** Use prefix balances (`+1` for `(`, `−1` for `)`). Valid = all balances ≥ 0 and final = 0. One insertion changes the final balance by ±1, so the original total must be −1 (insert `(`) or +1 (insert `)`). Inserting at p leaves the prefix alone and shifts every balance from p on by the inserted bracket, so check the prefix directly and the suffix with a suffix-minimum array.

**Step by step:**
1. `balance[i]` = balance after the first i characters (`balance[0] = 0`).
2. `total = balance[n]`; if it's not ±1, return 0. `shift = +1` if total is −1 (insert `(`), else −1 (insert `)`).
3. `minFrom[p] = min(balance[p..n])`, built right to left.
4. For p = 0..n: if `balance[p] < 0`, stop (the untouched prefix is already broken, and it stays broken for larger p). Otherwise position p works iff `minFrom[p] + shift ≥ 0`.

**Worked example:** `"(()"` → balance = `[0, 1, 2, 1]`, total = +1, so insert `)` (shift −1). minFrom = `[0, 1, 1, 1]`.

| p | prefix ok? | minFrom[p] − 1 | counts? | result |
|---|---|---|---|---|
| 0 | yes | −1 | no | `)(()` |
| 1 | yes | 0 | yes | `()()` |
| 2 | yes | 0 | yes | `(())` |
| 3 | yes | 0 | yes | `(())` |

Answer **3**. Positions 2 and 3 give the same string but count separately. The prompt example `"(())"` has total 0, so the answer is 0.

**Complexity:** O(n) time, O(n) space.

**Edge cases / traps:**
- Empty string → 0 (total is 0).
- Count positions, not distinct strings.
- n up to 1e6: no O(n²) "try every insertion and re-validate".
- The prefix check is `balance[j] ≥ 0` for j ≤ p (before the shift), and the suffix check includes `balance[p]` itself.

**If the interviewer asks:**
- *Could it be O(1) space?* Yes: compute the suffix minimum on the fly by scanning right to left and counting from the end, with a separate prefix-validity pass.
- *What about deleting one bracket instead?* Same idea, mirrored: the total must be ±1 and the shift is applied after the deleted position.
- *Several bracket types?* Balances no longer work; you'd need a stack, and counting insertions gets much harder.
