# Two Sigma practice kit (C++)

29 problems from the Two Sigma question bank, numbered by how often they are reported and then by difficulty:

- `a01`–`a13`: most asked (on the frequency list)
- `b14`–`b17`: also reported (single or low reports)
- `c18`–`c29`: rest of the kit

The letter is a prefix you can pass to the scripts: `./run.sh a` tests every most-asked problem, `./new_round.sh a` resets just those.

```
problems/   <- write your code here. Each file has the statement, rules, I/O format,
               constraints, a stub, and a stdin/stdout driver at the bottom (don't edit it)
solutions/  <- reference solutions (spoilers), written to be read
SOLUTIONS.md <- explanation of every solution: key idea, steps, worked example, traps
pdf/        <- Two_Sigma_Interview_Problems.pdf (all 29 in one book) + one PDF per problem
latex/      <- self-contained LaTeX sources (book.tex, problems/*.tex); rebuild with python3 tools/make_pdfs.py
statements/ <- printable Codeforces-style statements, no spoilers: pdf/<name>.pdf per problem and
               Two_Sigma_Statements.pdf (all 29, study order, each problem on an even page);
               rebuild with python3 tools/make_statements.py (sources in statements/src/)
tests/      <- extra C++ harness tests (random stress vs brute force, sanitizers)
gen/        <- testcase generators used to build the CPH-NG testcases
tools/make_cph.py  <- regenerates the CPH-NG testcases
```

## Practising with CPH-NG

Open any `problems/*.cpp` file. Its testcases are already loaded in the CPH-NG sidebar (12–18 per problem: the prompt example, edge cases, random batches and max-size inputs). Write your code in place of `// your code here` and hit Run All.

Testcases live in `../.cph-ng/Two-Sigma/problems/` (gitignored). If they are missing or you want to reset them:

```bash
python3 tools/make_cph.py          # all problems
python3 tools/make_cph.py a10     # one problem
```

Expected outputs come from the reference solutions, which are checked against brute-force implementations by the harness tests below.

## Harness tests (optional, terminal)

```bash
./run.sh a01          # thousands of randomized checks against your problems/a01_*.cpp
./run.sh a            # every most-asked problem
./run.sh b            # every also-reported problem
./run.sh --ref a10    # run against the reference instead
NOSAN=1 ./run.sh c20  # disable ASan/UBSan
```

On failure these print the exact input, your output and the expected output.

## Interpretation notes

Some original prompts were ambiguous. Each problem file lists the rules the tests assume under "Rules". Two to be aware of:

- **a03 Friend Chain** multiplies the ids (`1-2-3-4` -> 24); the original prompt's example said 12.
- **c24 Tick Aggregator** drops a tick that arrives more than 500 ms behind the newest tick seen for that symbol.

If your interviewer states a different rule, change the reference solution and rerun `tools/make_cph.py`.
