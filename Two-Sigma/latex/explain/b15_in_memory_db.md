## B15 In-Memory DB

**Problem in one line:** Execute pre-tokenized `CREATE TABLE`, `INSERT INTO` and `SELECT ... WHERE (... AND ...)` statements over integer columns and return the indices of matching rows.

**Key idea:** The statement shapes are fixed, so you don't need a real parser. Read tokens at known positions. A table is a map from column name to index plus a vector of rows. SELECT resolves each condition to `(column index, op, value)` once, then scans the rows.

**Step by step:**
1. `execute` dispatches on `tokens[0]`.
2. `readList(tokens, 4)` reads tokens 4, 6, 8, … up to `)`, which skips the `,` separators. CREATE uses it for column names and INSERT for values.
3. CREATE: `columnIndex[name] = position`, stored under `tokens[2]`.
4. INSERT: an unknown table is ignored. Otherwise push the parsed values as a new row, whose row number is its position in the vector.
5. SELECT: an unknown table → `{}`. If `tokens[3] == "WHERE"`, read the conditions at i = 5, 9, 13, …: `tokens[i]` is the column, `[i+1]` the op, `[i+2]` the value. An unknown column → `{}`.
6. Scan the rows and keep a row only if every condition holds (`holds(cell, op, value)`). Return the row indices in ascending order.

**Worked example:**
```
CREATE TABLE t ( x , y )
INSERT INTO t ( 1 , 5 )      -> row 0
INSERT INTO t ( 3 , 2 )      -> row 1
INSERT INTO t ( 3 , 9 )      -> row 2
SELECT FROM t WHERE ( x = 3 AND y > 4 )
```
| row | x = 3 | y > 4 | keep |
|---|---|---|---|
| 0 (1,5) | no | – | no |
| 1 (3,2) | yes | no | no |
| 2 (3,9) | yes | yes | **yes** |

Result: `[2]`. `SELECT FROM t` with no WHERE → `[0, 1, 2]`.

**Complexity:** CREATE/INSERT O(columns). SELECT O(rows × conditions). Memory O(total cells).

**Edge cases / traps:**
- An unknown table, or a WHERE on an unknown column → `{}`. Don't crash.
- The same column can appear in several conditions (`x > 1 AND x < 5`).
- Values can be negative. Parse them with `stoll`, not by checking for digits.
- Each table has its own row numbering, starting at 0.
- Off-by-one in the WHERE loop: the step is 4 (`col op val AND`), not 3.

**If the interviewer asks:**
- *Comma-less variant `create table t ( c1 c2 c3 )` (lowercase, no commas)?* Collect every token between `(` and `)` that isn't `,`. Lower-case the keywords before dispatching. Then both formats work.
- *Faster SELECT on `=`?* Keep an index per column (value → row list, or a sorted map for ranges). Then intersect, starting from the most selective condition.
- *OR and parentheses?* Parse into an expression tree with recursive descent (`expr := term (OR term)*`, `term := factor (AND factor)*`) and evaluate it per row.
- *Invalid values (e.g. `INSERT ... ( abc )`)?* Validate before `stoll`, then reject the statement or return an error code. Decide that up front and say it out loud.
