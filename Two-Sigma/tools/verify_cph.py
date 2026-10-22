#!/usr/bin/env python3
"""Simulate CPH-NG: load each .cph-ng/.../<name>.cpp.bin, compile a program with
the user's CPH-NG compiler settings, run every testcase and compare output.

  python3 tools/verify_cph.py              reference solution + driver (should be all AC)
  python3 tools/verify_cph.py --mine a01  your problems/<name>.cpp, same as clicking Run All
"""
import gzip
import json
import os
import subprocess
import sys
import time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from make_cph import BUILD, KIT, REPO, driver_of  # noqa: E402

CXX = "/opt/homebrew/opt/gcc/bin/g++-16"
ARGS = ["-O2", "-std=c++23", "-Wall", "-DCPH", "-I/opt/homebrew/opt/boost/include"]


def read_io(x):
    if "data" in x:
        return x["data"]
    return open(x["path"]).read()


def same(out, ans):
    # CPH-NG compares ignoring trailing whitespace per line and trailing blank lines
    a = [l.rstrip() for l in out.rstrip().split("\n")]
    b = [l.rstrip() for l in ans.rstrip().split("\n")]
    return a == b


def verify(name, mine):
    os.makedirs(BUILD, exist_ok=True)
    if mine:
        src = os.path.join(KIT, "problems", name + ".cpp")
    else:
        src = os.path.join(BUILD, name + ".verify.cpp")
        with open(src, "w") as f:
            f.write(open(os.path.join(KIT, "solutions", name + ".cpp")).read().replace(
                '#include "../', f'#include "{KIT}/'))
            f.write("\n")
            f.write(driver_of(os.path.join(KIT, "problems", name + ".cpp")))
    exe = os.path.join(BUILD, name + ".verify")
    r = subprocess.run([CXX, *ARGS, src, "-o", exe], capture_output=True, text=True,
                       cwd=os.path.dirname(os.path.join(KIT, "problems", name + ".cpp")))
    if r.returncode != 0:
        print(f"{name}: CE\n{r.stderr[:1500]}")
        return False
    binp = os.path.join(REPO, ".cph-ng", "Two-Sigma", "problems", name + ".cpp.bin")
    prob = json.loads(gzip.decompress(open(binp, "rb").read()))
    limit = prob["overrides"]["timeLimitMs"] / 1000
    verdicts, slowest = [], 0.0
    for i, tid in enumerate(prob["testcaseOrder"], 1):
        tc = prob["testcases"][tid]
        t0 = time.time()
        try:
            r = subprocess.run([exe], input=read_io(tc["stdin"]), capture_output=True,
                               text=True, timeout=limit * 2)
            dt = time.time() - t0
        except subprocess.TimeoutExpired:
            verdicts.append(f"#{i} TLE")
            continue
        slowest = max(slowest, dt)
        if r.returncode != 0:
            verdicts.append(f"#{i} RE")
        elif dt > limit:
            verdicts.append(f"#{i} TLE")
        elif not same(r.stdout, read_io(tc["answer"])):
            verdicts.append(f"#{i} WA")
    n = len(prob["testcaseOrder"])
    status = "ALL AC" if not verdicts else " ".join(verdicts)
    print(f"{name}: {n - len(verdicts)}/{n}  slowest {slowest * 1000:.0f} ms  {status}")
    return not verdicts


def main():
    args = sys.argv[1:]
    mine = "--mine" in args
    prefixes = [a for a in args if a != "--mine"] or [""]
    names = sorted(f[:-3] for f in os.listdir(os.path.join(KIT, "gen")) if f.endswith(".py"))
    ok = True
    for n in names:
        if any(n.startswith(p) for p in prefixes):
            ok &= verify(n, mine)
    sys.exit(0 if ok else 1)


if __name__ == "__main__":
    main()
