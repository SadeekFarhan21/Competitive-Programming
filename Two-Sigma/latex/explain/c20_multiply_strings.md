## C20 Multiply Strings
**Problem in one line:** Multiply two big signed integers given as strings, with no big-number library.

**Key idea:** Do grade-school multiplication into an array of `n + m` digits. `a[i] × b[j]` belongs at position `i + j + 1`, and its carry goes to `i + j`. Handle the sign separately and strip leading zeros at the end.

**Step by step:**
1. If a string starts with `-`, flip `negative` and drop the `-`. Do this for both.
2. `digits` has size `n + m`, all zeros.
3. For i from right to left, for j from right to left: `sum = digits[i+j+1] + a[i]·b[j]`; `digits[i+j+1] = sum % 10`; `digits[i+j] += sum / 10`.
4. Skip leading zeros. If nothing is left, return `"0"`. Otherwise add `-` if negative.

**Worked example:** `−123 × 456` → negative = true, multiply `123 × 456`:
- 3 × 6 = 18 → position 5 = 8, carry 1 to position 4; … continue for all 9 digit pairs.
- digits end as `[0, 5, 6, 0, 8, 8]` → strip the leading 0 → `56088`.
- Answer **`−56088`**.

**Complexity:** O(n · m) time, O(n + m) space.

**Edge cases / traps:**
- Leading zeros in the input (`"007"`, `"−000"`) are handled by the final strip.
- A zero result must be `"0"`, never `"−0"`: return before adding the sign.
- `digits[i+j]` can briefly hold more than 9; it's normalised when position i + j is processed later (or it's the top digit, which can't exceed 9).
- Inputs of up to 5000 digits → 25M digit products, fine.

**If the interviewer asks:**
- *Faster?* Karatsuba runs in O(n^1.585); FFT/NTT multiplication runs in O(n log n).
- *Why n + m digits?* The product of an n-digit and an m-digit number has at most n + m digits.
- *Addition or subtraction?* The same right-to-left carry idea; subtraction needs borrows and a comparison to pick the sign.
