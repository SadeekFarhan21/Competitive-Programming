# B15. In-Memory Database

## Statement

A research team keeps small tables of integer data in memory and filters them with simple queries. You are asked to write the engine that runs their statements. Each statement arrives already split into tokens.

Implement a class `InMemoryDB` with one method, `vector<int> execute(const vector<string>& tokens)`, that runs one statement and returns its result. The statements have exactly these shapes (tokens are separated by spaces):

```
CREATE TABLE <t> ( <col> , <col> , ... )
INSERT INTO <t> ( <v> , <v> , ... )
SELECT FROM <t>
SELECT FROM <t> WHERE ( <col> <op> <v> AND <col> <op> <v> AND ... )
```

Here `<t>` is a table name, `<col>` is a column name and `<v>` is an integer, possibly negative. The rules are:

- `CREATE TABLE` creates an empty table with the given columns, in the given order. Several tables can exist at once.
- `INSERT INTO` appends a row to the table. The values are given in column order, one per column. The rows of each table are numbered $0, 1, 2, \ldots$ in insertion order, separately for each table. An `INSERT INTO` a table that does not exist has no effect.
- `CREATE TABLE` and `INSERT INTO` return an empty list.
- `SELECT FROM <t>` without `WHERE` returns the numbers of all rows of the table, in ascending order.
- `SELECT` with `WHERE` returns, in ascending order, the numbers of the rows that satisfy **all** the conditions. A condition `<col> <op> <v>` holds for a row if the row's value in column `<col>` compares to $v$ as `<op>` says. The operator `<op>` is one of `=`, `!=`, `<`, `<=`, `>`, `>=`. The same column may appear in several conditions. Only `AND` is used: there is no `OR` and no nesting.
- A `SELECT` on a table that does not exist returns an empty list. A `SELECT` whose `WHERE` mentions a column the table does not have returns an empty list, whatever the other conditions are.

## Input

The input consists of statements, one per line, until the end of input. Each line is one statement in one of the shapes above, with all tokens (including `(`, `)` and `,`) separated by spaces. Empty lines are ignored.

## Output

For each `SELECT` statement, print one line: the returned row numbers separated by single spaces, or `EMPTY` if the list is empty. `CREATE TABLE` and `INSERT INTO` print nothing.

## Constraints

- Every value fits in a 32-bit signed integer.
- A table has between $1$ and $10$ columns; an `INSERT INTO` an existing table gives exactly one value per column.
- Each table name is created at most once, and the column names of a table are distinct.
- There are at most $4 \cdot 10^4$ rows in total over all tables.
- There are at most $1000$ `SELECT` statements, each with at most $6$ conditions.

## Examples

```input
CREATE TABLE t ( age , height )
INSERT INTO t ( 30 , 70 )
INSERT INTO t ( 20 , 70 )
INSERT INTO t ( 25 , 65 )
INSERT INTO t ( -5 , 70 )
SELECT FROM t
SELECT FROM t WHERE ( height = 70 AND age >= 0 )
SELECT FROM t WHERE ( age > 10 AND age <= 25 AND age != 20 )
SELECT FROM t WHERE ( age > 30 )
SELECT FROM t WHERE ( age = 30 AND weight = 3 )
SELECT FROM nope
CREATE TABLE u ( x )
SELECT FROM u
INSERT INTO u ( 7 )
INSERT INTO u ( -1 )
SELECT FROM u WHERE ( x < 0 )
```

## Note

Table `t` gets four rows: row $0$ is (30, 70), row $1$ is (20, 70), row $2$ is (25, 65) and row $3$ is ($-5$, 70).

- `SELECT FROM t` returns every row: `0 1 2 3`.
- `height = 70 AND age >= 0` keeps rows $0$ and $1$. Row $2$ has height $65$, and row $3$ has a negative age.
- `age > 10 AND age <= 25 AND age != 20` uses one column three times. Rows $1$ and $2$ pass the first two conditions, and the third removes row $1$, so the answer is `2`.
- No row has age above $30$, so the answer is `EMPTY`.
- Table `t` has no column `weight`, so the answer is `EMPTY` even though row $0$ has age $30$.
- Table `nope` does not exist, so the answer is `EMPTY`.
- Table `u` is empty when it is first selected, so the answer is `EMPTY`. It then gets row $0$ = (7) and row $1$ = ($-1$); its numbering starts at $0$ independently of `t`. Only row $1$ has $x < 0$, so the last answer is `1`.
