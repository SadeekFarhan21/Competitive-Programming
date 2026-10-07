#!/usr/bin/env python3
"""Generate CPH-NG testcases for the Two-Sigma problems.

For each problem <name>:
  gen/<name>.py           prints a JSON list of stdin strings (deterministic, seeded)
  solutions/<name>.cpp    reference functions
  problems/<name>.cpp     starter; everything after IO_MARKER is the stdin/stdout driver

The reference program = solutions/<name>.cpp + driver from problems/<name>.cpp.
Its output on each input becomes the expected answer. Results are written to
<repo>/.cph-ng/Two-Sigma/problems/<name>.cpp.bin (CPH-NG 0.7.8 format), so the
testcases appear in the CPH-NG sidebar when problems/<name>.cpp is opened.

Usage: python3 tools/make_cph.py [name-prefix ...]
"""
import gzip
import json
import os
import subprocess
import sys
import time
import uuid

KIT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
REPO = os.path.dirname(KIT)
IO_MARKER = "// ===== I/O driver"
INLINE_LIMIT = 60000
MAX_INPUT = 4_000_000      # bytes per testcase input
MAX_ANSWER = 1_000_000     # bytes per expected output (CPH-NG flags OLE at 8 MB)
MAX_TOTAL = 10_000_000     # bytes per problem
CXX = os.environ.get("CXX", "/opt/homebrew/opt/gcc/bin/g++-16")
if not os.path.exists(CXX):
    CXX = "g++-15"
BUILD = os.path.join(KIT, "build", "cph")


def driver_of(problem_src):
    # canonical copy, so edits to the driver in problems/ don't affect the expected answers
    text = open(os.path.join(KIT, "gen", "drivers", os.path.basename(problem_src))).read()
    idx = text.find(IO_MARKER)
    if idx < 0:
        sys.exit(f"{problem_src}: missing '{IO_MARKER}' line")
    return text[idx:]


def build_reference(name):
    os.makedirs(BUILD, exist_ok=True)
    src = os.path.join(BUILD, name + ".ref.cpp")
    with open(src, "w") as f:
        f.write(f'#include "{os.path.join(KIT, "solutions", name + ".cpp")}"\n')
        f.write(driver_of(os.path.join(KIT, "problems", name + ".cpp")))
    exe = os.path.join(BUILD, name + ".ref")
    subprocess.run([CXX, "-std=c++20", "-O2", "-I" + KIT, src, "-o", exe], check=True)
    return exe


def check_stub_compiles(name):
    exe = os.path.join(BUILD, name + ".stub")
    r = subprocess.run([CXX, "-std=c++20", "-O2", "-I" + KIT,
                        os.path.join(KIT, "problems", name + ".cpp"), "-o", exe],
                       capture_output=True, text=True)
    if r.returncode != 0:
        print(f"  warning: problems/{name}.cpp does not compile right now (testcases still generated)")


def io(data, bin_base, tid, ext):
    if len(data) <= INLINE_LIMIT:
        return {"data": data}
    path = f"{bin_base}.{tid[:8]}.{ext}"
    with open(path, "w") as f:
        f.write(data)
    return {"path": path}


def make(name):
    gen = os.path.join(KIT, "gen", name + ".py")
    inputs = json.loads(subprocess.run([sys.executable, gen], check=True,
                                       capture_output=True, text=True).stdout)
    exe = build_reference(name)
    check_stub_compiles(name)

    src_path = os.path.join(KIT, "problems", name + ".cpp")
    bin_dir = os.path.join(REPO, ".cph-ng", os.path.relpath(os.path.dirname(src_path), REPO))
    os.makedirs(bin_dir, exist_ok=True)
    bin_base = os.path.join(bin_dir, os.path.basename(src_path))

    testcases, order, slowest, total = {}, [], 0.0, 0
    for i, stdin in enumerate(inputs):
        if len(stdin) > MAX_INPUT:
            sys.exit(f"{name}: test {i + 1} input is {len(stdin)} bytes (max {MAX_INPUT})")
        t0 = time.time()
        r = subprocess.run([exe], input=stdin, capture_output=True, text=True, timeout=60)
        slowest = max(slowest, time.time() - t0)
        if r.returncode != 0:
            sys.exit(f"{name}: reference crashed (rc={r.returncode}) on input:\n{stdin[:500]}\n{r.stderr[:500]}")
        if len(r.stdout) > MAX_ANSWER:
            sys.exit(f"{name}: test {i + 1} answer is {len(r.stdout)} bytes (max {MAX_ANSWER})")
        total += len(stdin) + len(r.stdout)
        if total > MAX_TOTAL:
            sys.exit(f"{name}: testcases exceed {MAX_TOTAL} bytes in total")
        # stable ids: regenerating rewrites the same side files, so a copy of the
        # testcase list that CPH-NG still holds in memory never points at a deleted file
        tid = str(uuid.uuid5(uuid.NAMESPACE_URL, f"two-sigma/{name}/{i}"))
        testcases[tid] = {
            "stdin": io(stdin, bin_base, tid, "in"),
            "answer": io(r.stdout, bin_base, tid, "ans"),
            "isExpand": False,
            "isDisabled": False,
            "result": None,
        }
        order.append(tid)

    problem = {
        "version": "0.7.8",
        "name": name,
        "url": None,
        "testcases": testcases,
        "testcaseOrder": order,
        "src": {"path": src_path, "hash": None},
        "checker": None,
        "interactor": None,
        "stressTest": {"generator": None, "bruteForce": None, "cnt": 0, "state": "inactive"},
        "timeElapsedMs": 0,
        "overrides": {"timeLimitMs": 3000, "memoryLimitMb": 512, "compiler": None,
                      "compilerArgs": None, "interpreter": None, "interpreterArgs": None},
    }
    with open(bin_base + ".bin", "wb") as f:
        f.write(gzip.compress(json.dumps(problem).encode()))
    print(f"{name}: {len(order)} testcases (reference slowest {slowest * 1000:.0f} ms)")


def main():
    prefixes = sys.argv[1:] or [""]
    names = sorted(f[:-3] for f in os.listdir(os.path.join(KIT, "gen")) if f.endswith(".py"))
    for n in names:
        if any(n.startswith(p) for p in prefixes):
            make(n)


if __name__ == "__main__":
    main()
