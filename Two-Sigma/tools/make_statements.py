#!/usr/bin/env python3
"""Build printable, Codeforces-style problem statements (no solutions or hints).

  statements/src/<name>.md   statement source (format below)
  statements/pdf/<name>.pdf  one PDF per problem
  statements/Two_Sigma_Statements.pdf  every problem, in study-plan order

Example outputs are never written by hand: each ```input block is run through the
reference solution (solutions/ + the canonical driver), and its stdout is printed.

Source format:
  # A01. Maximum Drawdown
  ## Statement / ## Input / ## Output / ## Constraints / ## Examples / ## Note
  Markdown subset: paragraphs, "- " lists, pipe tables, ``` blocks, `code`, **bold**, *italic*.
  In ## Examples, every ```input block becomes one example.

Needs Google Chrome (used headless to print the PDFs).

  python3 tools/make_statements.py          # all problems
  python3 tools/make_statements.py a01 c2   # only names starting with these prefixes
"""
import html
import os
import re
import subprocess
import sys

KIT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(KIT, "statements", "src")
PDF = os.path.join(KIT, "statements", "pdf")
BUILD = os.path.join(KIT, "build", "statements")
CHROME = "/Applications/Google Chrome.app/Contents/MacOS/Google Chrome"
GROUPS = {"a": "Most asked", "b": "Also reported", "c": "Rest of the kit"}

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from make_cph import build_reference  # noqa: E402


def study_order(names):
    """a, then b, then c; inside a group alternate lowest and highest number left."""
    out = []
    for g in "abc":
        group = sorted(n for n in names if n[0] == g)
        lo, hi = 0, len(group) - 1
        while lo <= hi:
            out.append(group[lo])
            if lo != hi:
                out.append(group[hi])
            lo, hi = lo + 1, hi - 1
    return out


def read_stars():
    stars = {}
    for line in open(os.path.join(KIT, "STUDY_PLAN.md")):
        m = re.search(r"\*\*([abc]\d{2}) [^|]*\| (★+) \|", line)
        if m:
            stars[m.group(1)] = m.group(2)
    return stars


# ---------- markdown subset -> HTML
MATH_SYMBOLS = {r"\le": "≤", r"\ge": "≥", r"\ne": "≠", r"\cdot": "·", r"\times": "×", r"\ldots": "…",
                r"\dots": "…", r"\to": "→", r"\rightarrow": "→", r"\leftarrow": "←", r"\pm": "±",
                r"\sum": "Σ", r"\max": "max", r"\tau": "τ", r"\gets": "←", r"\alpha": "α", r"\lt": "<", r"\gt": ">", r"\min": "min", r"\log": "log", r"\infty": "∞", r"\lfloor": "⌊", r"\rfloor": "⌋", r"\lceil": "⌈",
                r"\rceil": "⌉", r"\oplus": "⊕", r"\in": "∈", r"\{": "{", r"\}": "}", r"\,": " ",
                r"\%": "%", r"\_": "_"}


def math(s):
    """Small TeX subset: symbols above, _x / _{..} subscripts, ^x / ^{..} superscripts,
    \\text{..}, \\texttt{..}, \\bmod. Latin letters are italic."""
    s = re.sub(r"\\text\{([^}]*)\}", lambda m: "\x00" + m.group(1) + "\x01", s)
    s = re.sub(r"\\mathit\{([^}]*)\}", r"\1", s)
    s = re.sub(r"\\texttt\{([^}]*)\}", lambda m: "\x02" + m.group(1) + "\x03", s)
    s = s.replace(r"\bmod", "\x00 mod \x01")
    for k in sorted(MATH_SYMBOLS, key=len, reverse=True):
        s = re.sub(re.escape(k) + r"(?![A-Za-z])", MATH_SYMBOLS[k], s)
    s = html.escape(s).replace("-", "−")
    s = re.sub(r"(?<![A-Za-z0-9\x00\x02])([A-Za-z])(?![A-Za-z0-9\x01\x03])", r"<i>\1</i>", s)
    for op, tag in (("_", "sub"), (r"\^", "sup")):
        s = re.sub(op + r"\{([^}]*)\}", rf"<{tag}>\1</{tag}>", s)
        s = re.sub(op + r"(<i>.</i>|[^\s<])", rf"<{tag}>\1</{tag}>", s)
    s = s.replace("\x00", "<span class='mtext'>").replace("\x01", "</span>")
    s = s.replace("\x02", "<code>").replace("\x03", "</code>")
    return f"<span class='math'>{s}</span>"


def inline(s):
    out = []
    for part in re.split(r"(`[^`]*`|(?<!\\)\$[^$]+\$)", s):
        if len(part) >= 2 and part[0] == part[-1] == "`":
            out.append("<code>" + html.escape(part[1:-1]) + "</code>")
        elif len(part) >= 2 and part[0] == part[-1] == "$":
            out.append(math(part[1:-1]))
        else:
            part = part.replace(r"\$", "$")
            t = html.escape(part)
            t = re.sub(r"\*\*(.+?)\*\*", r"<b>\1</b>", t)
            t = re.sub(r"(?<!\w)\*(?!\s)(.+?)(?<!\s)\*(?!\w)", r"<i>\1</i>", t)
            out.append(t)
    return "".join(out)


LIST_ITEM = r"^\s*([-*]|\d+\.) "


def list_html(items, i=0):
    """Nested <ul>/<ol> from (indent, ordered, text) items; deeper indent = sublist."""
    indent, ordered = items[i][0], items[i][1]
    tag = "ol" if ordered else "ul"
    out = [f"<{tag}>"]
    while i < len(items) and items[i][0] == indent:
        out.append("<li>" + inline(items[i][2]))
        i += 1
        if i < len(items) and items[i][0] > indent:
            sub, i = list_html(items, i)
            out.append(sub)
        out.append("</li>")
    out.append(f"</{tag}>")
    return "".join(out), i


def blocks(text):
    """Yield ('p'|'ul'|'table'|'pre', payload, fence_info) from a markdown section."""
    lines = text.split("\n")
    i = 0
    while i < len(lines):
        line = lines[i]
        if line.startswith("```"):
            info = line[3:].strip()
            body = []
            i += 1
            while i < len(lines) and not lines[i].startswith("```"):
                body.append(lines[i])
                i += 1
            i += 1
            yield "pre", "\n".join(body), info
        elif re.match(LIST_ITEM, line):
            items = []  # (indent, ordered, text); unmarked lines continue the previous item
            while i < len(lines) and lines[i].strip():
                m = re.match(LIST_ITEM, lines[i])
                if m:
                    indent = len(lines[i]) - len(lines[i].lstrip())
                    items.append([indent, m.group(1)[0].isdigit(), lines[i][m.end():]])
                else:
                    items[-1][2] += " " + lines[i].strip()
                i += 1
            yield "list", items, ""
        elif line.startswith("|"):
            rows = []
            while i < len(lines) and lines[i].startswith("|"):
                cells = [c.strip() for c in lines[i].strip().strip("|").split("|")]
                if not all(re.fullmatch(r":?-+:?", c) for c in cells):
                    rows.append(cells)
                i += 1
            yield "table", rows, ""
        elif line.strip():
            para = []
            while i < len(lines) and lines[i].strip() and not (lines[i].startswith(("```", "|"))
                                                               or re.match(LIST_ITEM, lines[i])):
                para.append(lines[i].strip())
                i += 1
            yield "p", " ".join(para), ""
        else:
            i += 1


def render(text, examples=None, heading=""):
    """heading (if any) is kept on the same page as the first block after it."""
    out = []
    for kind, payload, info in blocks(text):
        if kind == "p":
            out.append(f"<p>{inline(payload)}</p>")
        elif kind == "list":
            out.append(list_html(payload)[0])
        elif kind == "table":
            head, *body = payload
            out.append("<table><tr>" + "".join(f"<th>{inline(c)}</th>" for c in head) + "</tr>"
                       + "".join("<tr>" + "".join(f"<td>{inline(c)}</td>" for c in r) + "</tr>" for r in body)
                       + "</table>")
        elif kind == "pre" and info == "input" and examples is not None:
            examples.append(payload)
        else:
            out.append(f"<pre class='block'>{html.escape(payload)}</pre>")
    if heading:
        first = out.pop(0) if out else ""
        out.insert(0, f"<div class='keep'>{heading}{first}</div>")
    return "\n".join(out)


def parse(name):
    text = open(os.path.join(SRC, name + ".md")).read()
    title = re.search(r"^# (.+)$", text, re.M).group(1).strip()
    sections = {}
    for m in re.finditer(r"^## (.+?)\n(.*?)(?=^## |\Z)", text, re.M | re.S):
        sections[m.group(1).strip()] = m.group(2).strip()
    return title, sections


def run_reference(name, exe_cache, stdin):
    if name not in exe_cache:
        exe_cache[name] = build_reference(name)
    if not stdin.endswith("\n"):
        stdin += "\n"
    r = subprocess.run([exe_cache[name]], input=stdin, capture_output=True, text=True, timeout=60)
    if r.returncode != 0:
        sys.exit(f"{name}: reference crashed on an example:\n{stdin}\n{r.stderr[:500]}")
    return r.stdout.rstrip("\n")


def problem_html(name, stars, exe_cache):
    title, sec = parse(name)
    meta = f"{GROUPS[name[0]]} &nbsp;·&nbsp; difficulty {stars.get(name[:3], '')} &nbsp;·&nbsp; practice file <code>problems/{name}.cpp</code>"
    parts = [f"<section class='problem'><div class='header'><div class='title'>{html.escape(title)}</div>"
             f"<div class='meta'>{meta}</div></div>"]
    for key in ("Statement", "Input", "Output", "Constraints", "Interaction"):
        if key in sec:
            heading = "" if key == "Statement" else f"<div class='section-title'>{key}</div>"
            parts.append(f"<div class='section'>{render(sec[key], heading=heading)}</div>")
    if "Examples" in sec:
        inputs = []
        extra = render(sec["Examples"], inputs)
        if not inputs:
            sys.exit(f"{name}: ## Examples has no ```input block")
        ex = []
        for k, stdin in enumerate(inputs):
            stdout = run_reference(name, exe_cache, stdin)
            # the heading travels with the first example so it is never stranded at a page bottom
            heading = f"<div class='section-title'>{'Examples' if len(inputs) > 1 else 'Example'}</div>" if k == 0 else ""
            ex.append(f"<div class='keep'>{heading}<div class='example'>"
                      f"<div class='io-title'>input</div><pre>{html.escape(stdin.rstrip())}</pre>"
                      f"<div class='io-title'>output</div><pre>{html.escape(stdout)}</pre></div></div>")
        parts.append("<div class='section'>" + "".join(ex) + extra + "</div>")
    if "Note" in sec:
        parts.append(f"<div class='section'>{render(sec['Note'], heading="<div class='section-title'>Note</div>")}</div>")
    parts.append("</section>")
    return title, "\n".join(parts)


CSS = """
@page { size: letter; margin: 0.7in 0.75in 0.8in;
        @bottom-center { content: counter(page); font: 9pt "CMU Bright", Helvetica, Arial, sans-serif; color: #777; } }
*, *::before, *::after { box-sizing: border-box; }
:root { color-scheme: light; }
body { font-family: "CMU Bright", Helvetica, Arial, sans-serif; font-size: 12.5pt; line-height: 1.42;
       color: #111; background: #fff; margin: 0; }
.problem { break-after: page; padding-right: 6px; }
.problem:last-child { break-after: auto; }
.header { text-align: center; margin-bottom: 18px; padding-bottom: 10px; border-bottom: 1px solid #bbb; }
.title { font-family: "CMU Bright", Helvetica, Arial, sans-serif; font-size: 19pt; font-weight: 600; }
.meta { font-family: "CMU Bright", Helvetica, Arial, sans-serif; font-size: 9.5pt; color: #555; margin-top: 4px; }
.section { margin-top: 14px; }
.section-title { font-family: "CMU Bright", Helvetica, Arial, sans-serif; font-size: 12.5pt; font-weight: 600; margin-bottom: 4px; }
p { margin: 0 0 8px; }
ul, ol { margin: 0 0 8px; padding-left: 24px; }
li > ul, li > ol { margin: 3px 0 0; }
li { margin-bottom: 3px; }
code, pre { font-family: "Geist Mono", Menlo, Consolas, monospace; font-size: 9.5pt; }
code { background: #f0f0f0; padding: 0 3px; border-radius: 2px; }
.math { font-family: "CMU Bright", Helvetica, Arial, sans-serif; white-space: nowrap; }
.math i { font-style: italic; }
.math .mtext, .math code { font-style: normal; }
sub, sup { font-size: 75%; line-height: 0; }
b, strong { font-weight: 600; }
pre { margin: 0; white-space: pre-wrap; word-break: break-all; }
pre.block { background: #f7f7f7; border: 1px solid #ddd; padding: 6px 8px; margin: 4px 0 10px; }
.keep { break-inside: avoid; }
.example { border: 1px solid #999; margin: 6px 0 12px; break-inside: avoid; width: 100%; }
.example .io-title { font-family: "CMU Bright", Helvetica, Arial, sans-serif; font-size: 9.5pt; font-weight: 600;
                     background: #eee; border-bottom: 1px solid #999; padding: 2px 8px; }
.example pre { padding: 5px 8px; }
.example pre + .io-title { border-top: 1px solid #999; }
table { border-collapse: collapse; margin: 4px 0 10px; font-size: 11pt; }
th, td { border: 1px solid #aaa; padding: 2px 8px; text-align: left; vertical-align: top; }
th { background: #eee; font-family: "CMU Bright", Helvetica, Arial, sans-serif; font-size: 10pt; }
.blank { break-after: page; height: 1px; }
.cover { break-after: page; }
.cover h1 { font-family: "CMU Bright", Helvetica, Arial, sans-serif; font-size: 26pt; text-align: center; margin: 0.3in 0 4px; }
.cover .sub { text-align: center; color: #555; font-family: "CMU Bright", Helvetica, Arial, sans-serif; margin-bottom: 18px; }
.cover table { width: 100%; font-size: 10.5pt; }
.cover td, .cover th { padding: 1px 8px; }
.cover td.pg { text-align: right; width: 60px; }
.cover tr.group td { background: #eee; font-family: "CMU Bright", Helvetica, Arial, sans-serif; font-weight: 600; }
"""


FONTS = os.path.join(KIT, "statements", "fonts")
FONT_FACES = "".join(
    f"@font-face {{ font-family: 'CMU Bright'; src: url('file://{FONTS}/{f}.otf'); "
    f"font-weight: {w}; font-style: {st}; }}\n"
    for f, w, st in (("cmunbmr", 400, "normal"), ("cmunbmo", 400, "italic"),
                     ("cmunbsr", 600, "normal"), ("cmunbso", 600, "italic")))


def page(title, body):
    return (f"<!doctype html><html><head><meta charset='utf-8'><title>{html.escape(title)}</title>"
            f"<style>{FONT_FACES}{CSS}</style></head><body>{body}</body></html>")


def to_pdf(html_path, pdf_path):
    r = subprocess.run([CHROME, "--headless=new", "--disable-gpu", "--no-pdf-header-footer",
                        f"--print-to-pdf={pdf_path}", "file://" + html_path],
                       capture_output=True, text=True, timeout=120)
    if r.returncode != 0 or not os.path.exists(pdf_path):
        sys.exit(f"Chrome failed on {html_path}:\n{r.stderr[-800:]}")


def pdf_pages(path):
    return len(re.findall(rb"/Type\s*/Page(?![s\w])", open(path, "rb").read()))


def book(order, titles, bodies, stars):
    """Cover + contents on page 1; every problem starts on an even page (a blank page
    follows any problem with an odd page count)."""
    page_no, starts, parts = 2, {}, []
    for n in order:
        starts[n] = page_no
        k = pdf_pages(os.path.join(PDF, n + ".pdf"))
        parts.append(bodies[n])
        if k % 2:
            parts.append("<div class='blank'></div>")
            k += 1
        page_no += k
    rows, group = [], None
    for n in order:
        if n[0] != group:
            group = n[0]
            rows.append(f"<tr class='group'><td colspan='3'>{GROUPS[group]}</td></tr>")
        rows.append(f"<tr><td>{html.escape(titles[n])}</td><td>{stars.get(n[:3], '')}</td>"
                    f"<td class='pg'>{starts[n]}</td></tr>")
    cover = ("<section class='cover'><h1>Two Sigma Problems</h1>"
             f"<div class='sub'>{len(order)} problems, in study-plan order</div>"
             "<table><tr><th>Problem</th><th>Difficulty</th><th class='pg'>Page</th></tr>"
             + "".join(rows) + "</table></section>")
    return cover + "\n".join(parts), page_no - 1


def main():
    if not os.path.exists(CHROME):
        sys.exit(f"Google Chrome not found at {CHROME}")
    os.makedirs(PDF, exist_ok=True)
    os.makedirs(BUILD, exist_ok=True)
    names = sorted(f[:-3] for f in os.listdir(SRC) if f.endswith(".md"))
    prefixes = sys.argv[1:]
    chosen = [n for n in names if not prefixes or any(n.startswith(p) for p in prefixes)]
    stars, cache, bodies, titles = read_stars(), {}, {}, {}
    for n in chosen:
        title, body = problem_html(n, stars, cache)
        bodies[n], titles[n] = body, title
        h = os.path.join(BUILD, n + ".html")
        open(h, "w").write(page(title, body))
        to_pdf(h, os.path.join(PDF, n + ".pdf"))
        print(f"{n}: statements/pdf/{n}.pdf")
    if not prefixes:
        h = os.path.join(BUILD, "all.html")
        body, expected = book(study_order(names), titles, bodies, stars)
        open(h, "w").write(page("Two Sigma Problems", body))
        out = os.path.join(KIT, "statements", "Two_Sigma_Statements.pdf")
        to_pdf(h, out)
        if pdf_pages(out) != expected:  # e.g. the contents spilled onto page 2: starts would be odd
            sys.exit(f"book has {pdf_pages(out)} pages, expected {expected}: problem starts are off")
        print(f"all {len(names)}: statements/Two_Sigma_Statements.pdf")


if __name__ == "__main__":
    main()
