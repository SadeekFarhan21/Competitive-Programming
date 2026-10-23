# C20. Multiply Strings

## Statement

A pricing engine works with exact integer amounts that can be far too large for any built-in type, so it stores them as decimal strings. You need the multiplication routine.

You are given two integers $a$ and $b$ as strings. Each string is an optional minus sign followed by one or more decimal digits, and may have leading zeros (for example `007` or `-000`). Return the product $a \times b$ as a string in canonical form: no leading zeros, a minus sign only if the product is negative, and zero written as `0` (never `-0`).

Do not use any big-number library.

Implement `string multiplyStrings(string a, string b)`.

## Input

The first line contains a single integer $T$, the number of test cases.

Each of the next $T$ lines contains two strings $a$ and $b$ separated by a space.

## Output

For each test case, print one line with the product $a \times b$ in canonical form.

## Constraints

- $1 \le T$
- Each number has between $1$ and $5000$ digits, not counting the sign.

## Examples

```input
5
123 456
-12 34
-7 -8
0010 -007
-000 5
```

## Note

- $123 \times 456 = 56088$.
- $-12 \times 34 = -408$: one factor is negative, so the product is negative.
- $(-7) \times (-8) = 56$: two negative factors give a positive product.
- `0010` is $10$ and `-007` is $-7$, so the product is $-70$, printed without leading zeros.
- `-000` is zero, so the product is $0$, printed as `0` and not `-0`.
