#!/usr/bin/env python3
"""Build self-contained LaTeX files and PDFs: latex/book.tex -> pdf/Two_Sigma_Interview_Problems.pdf
(all problems in one document) and latex/problems/<name>.tex -> pdf/<name>.pdf. For every problem: statement (from stubs/), explanation
(latex/explain/<name>.md), and the reference code (solutions/). Needs XeLaTeX (MacTeX).

  python3 tools/make_pdfs.py
"""
import json, os, re, sys
KIT = "/Users/farhan/Documents/Projects/Competitive-Programming/Two-Sigma"
OUT = f"{KIT}/latex"

GROUPS = {"a": "Most asked", "b": "Also reported", "c": "Rest of the kit"}
names = sorted(f[:-4] for f in os.listdir(f"{KIT}/solutions") if f.endswith(".cpp"))

stars = {}
for line in open(f"{KIT}/STUDY_PLAN.md"):
    m = re.match(r"^\| [\w+]+ \| \*\*([abc]\d{2}) [^|]*\| (★+) \|", line)
    if m: stars[m.group(1)] = len(m.group(2))

# ---------- text helpers
UNI = {"→": r"$\rightarrow$", "←": r"$\leftarrow$", "−": r"$-$", "·": r"$\cdot$", "≥": r"$\ge$",
       "≤": r"$\le$", "×": r"$\times$", "–": "--", "—": "---", "±": r"$\pm$", "Σ": r"$\Sigma$",
       "…": r"\ldots{}", "²": r"$^2$", "ő": r"\H{o}", "α": r"$\alpha$", "°": r"$^\circ$", "ⁿ": r"$^n$",
       "≈": r"$\approx$", "⌊": r"$\lfloor$", "⌋": r"$\rfloor$", "★": r"$\star$", "🔥": "", "✅": ""}
ESC = {"\\": r"\textbackslash{}", "{": r"\{", "}": r"\}", "$": r"\$", "&": r"\&", "#": r"\#",
       "^": r"\^{}", "_": r"\_", "%": r"\%", "~": r"\~{}"}
def esc(s):
    s = "".join(ESC.get(ch, ch) for ch in s)
    return "".join(UNI.get(ch, ch) for ch in s)

BREAK_AFTER = set(".,([<_-=>")
def esc_code(s):
    """Escape inline code and allow line breaks after punctuation so long tokens wrap."""
    out = []
    for ch in s:
        out.append(esc(ch))
        if ch in BREAK_AFTER:
            out.append(r"\allowbreak{}")
    return "".join(out)

def inline(s):
    """Markdown inline -> LaTeX: `code` and **bold**."""
    out = []
    for k, part in enumerate(re.split(r"(`[^`]*`)", s)):
        if part.startswith("`") and part.endswith("`") and len(part) >= 2:
            out.append(r"\code{" + esc_code(part[1:-1]) + "}")
        else:
            bits = re.split(r"(\*\*[^*]+\*\*)", part)
            for b in bits:
                if b.startswith("**") and b.endswith("**"):
                    out.append(r"\textbf{" + esc(b[2:-2]) + "}")
                else:
                    out.append(esc(b))
    return "".join(out)

def plain_block(text):
    """Verbatim-ish block for examples and I/O formats."""
    return "\\begin{lstlisting}[style=plain]\n" + text.rstrip() + "\n\\end{lstlisting}\n"

# ---------- markdown explanation -> LaTeX
LABEL = re.compile(r"^\*\*([^*]+):\*\*\s*(.*)$")
LIST = re.compile(r"^\s*(\d+\.|[-*])\s+")
def indent_of(l):
    return len(l) - len(l.lstrip())

def render_list(block):
    """Render a (possibly nested) Markdown list: deeper-indented items nest under the previous one."""
    items = []  # (indent, ordered, text)
    for l in block:
        if LIST.match(l):
            items.append([indent_of(l), bool(re.match(r"^\s*\d+\.", l)), LIST.sub("", l, count=1)])
        elif items:
            items[-1][2] += " " + l.strip()
    def build(start, level):
        env = "enumerate" if items[start][1] else "itemize"
        tex, k = [f"\\begin{{{env}}}\n"], start
        while k < len(items) and items[k][0] >= level:
            if items[k][0] > level:
                sub_tex, k = build(k, items[k][0])
                tex.append(sub_tex)
                continue
            tex.append(f"  \\item {inline(items[k][2])}\n")
            k += 1
        tex.append(f"\\end{{{env}}}\n")
        return "".join(tex), k
    out, k = [], 0
    while k < len(items):
        t, k = build(k, items[k][0])
        out.append(t)
    return "".join(out)

def md_to_tex(src):
    lines = src.split("\n")
    out, i = [], 0
    while i < len(lines):
        line = lines[i]
        if not line.strip():
            i += 1; continue
        if line.startswith("```"):
            buf = []; i += 1
            while i < len(lines) and not lines[i].startswith("```"):
                buf.append(lines[i]); i += 1
            i += 1
            out.append(plain_block("\n".join(buf))); continue
        if line.strip().startswith("|"):
            rows = []
            while i < len(lines) and lines[i].strip().startswith("|"):
                rows.append(lines[i].strip()); i += 1
            rows = [r for r in rows if not re.match(r"^\|[\s:|-]+\|$", r)]
            cells = [[c.strip() for c in r.strip("|").split("|")] for r in rows]
            ncol = max(len(c) for c in cells)
            spec = "*{%d}{>{\\raggedright\\arraybackslash}X}" % ncol
            spec = "|" + "|".join([">{\\raggedright\\arraybackslash}X"] * ncol) + "|"
            t = ["\\begin{center}" + ("\\scriptsize" if ncol >= 6 else "\\small") + "\\renewcommand{\\arraystretch}{1.1}", "\\begin{tabularx}{\\linewidth}{" + spec + "}", "\\hline"]
            t.append(" & ".join(r"\textbf{" + inline(c) + "}" for c in cells[0]) + r" \\")
            t.append("\\hline")
            for r in cells[1:]:
                r = r + [""] * (ncol - len(r))
                t.append(" & ".join(inline(c) for c in r) + r" \\")
            t += ["\\hline", "\\end{tabularx}", "\\end{center}"]
            out.append("\n".join(t) + "\n"); continue
        m = LABEL.match(line)
        if m:
            out.append("\\subsection*{" + esc(m.group(1)) + "}\n")
            rest = m.group(2).strip()
            if rest:
                lines[i] = rest
            else:
                i += 1
            continue
        if LIST.match(line):
            block = []
            while i < len(lines) and lines[i].strip() and not LABEL.match(lines[i]):
                block.append(lines[i]); i += 1
            out.append(render_list(block))
            continue
        buf = []
        while i < len(lines) and lines[i].strip() and not LABEL.match(lines[i]) and not LIST.match(lines[i]) \
                and not lines[i].startswith("```") and not lines[i].strip().startswith("|"):
            buf.append(lines[i].strip()); i += 1
        out.append(inline(" ".join(buf)) + "\n\n")
    return "".join(out)

# ---------- statement from the stub header
SLABEL = re.compile(r"^([A-Z][A-Za-z ',()/-]{0,40}?):\s*(.*)$")
PRE = {"Example", "Input", "Output", "Statement shapes"}
def statement(path):
    raw = []
    for line in open(path):
        if line.startswith("#"): break
        if line.startswith("//"):
            body = line[2:].rstrip("\n")
            raw.append(body[1:] if body.startswith(" ") else body)
    title = raw[0].strip()
    blocks, cur = [], {"label": "", "lines": []}
    for line in raw[1:]:
        m = SLABEL.match(line) if line and not line.startswith(" ") else None
        if m:
            blocks.append(cur); cur = {"label": m.group(1), "lines": [m.group(2)] if m.group(2) else []}
        else:
            cur["lines"].append(line)
    blocks.append(cur)
    tex = []
    for b in blocks:
        ls = b["lines"]
        while ls and not ls[-1].strip(): ls.pop()
        while ls and not ls[0].strip(): ls.pop(0)
        if not ls: continue
        if b["label"]:
            tex.append("\\par\\smallskip\\noindent\\textbf{" + esc(b["label"]) + ".}\\par\n")
        if any(l.lstrip().startswith("- ") for l in ls):
            intro, items = [], []
            for l in ls:
                s = l.strip()
                if s.startswith("- "): items.append(s[2:])
                elif items and s: items[-1] += " " + s
                elif s: intro.append(s)
            if intro: tex.append(esc(" ".join(intro)) + "\n")
            tex.append("\\begin{itemize}\n" + "".join(f"  \\item {esc(x)}\n" for x in items) + "\\end{itemize}\n")
        elif b["label"] in PRE or any(l.startswith("  ") for l in ls):
            ind = min((len(l) - len(l.lstrip()) for l in ls[1:] if l.strip()), default=0)
            tex.append(plain_block("\n".join([ls[0].strip()] + [l[ind:] for l in ls[1:]])))
        else:
            paras, buf = [], []
            for l in ls:
                if l.strip(): buf.append(l.strip())
                elif buf: paras.append(" ".join(buf)); buf = []
            if buf: paras.append(" ".join(buf))
            tex.append("\n\n".join(esc(p) for p in paras) + "\n\n")
    return title, "".join(tex)

EXP_LABEL = re.compile(r"^\*\*([^*]+):\*\*\s*(.*)$")
def split_explanation(src):
    """Split the explanation into [(label, markdown)] using its **Label:** lines."""
    parts, label, buf = [], None, []
    for line in src.split("\n"):
        m = EXP_LABEL.match(line)
        if m:
            if label is not None: parts.append((label, "\n".join(buf).strip()))
            label, buf = m.group(1), ([m.group(2)] if m.group(2) else [])
        else:
            buf.append(line)
    if label is not None: parts.append((label, "\n".join(buf).strip()))
    return parts

def explanation_tex(src):
    out = []
    for label, body in split_explanation(src):
        tex = md_to_tex(body).strip()
        if label.lower().startswith("key idea"):
            out.append("\\begin{keyidea}\n" + tex + "\n\\end{keyidea}\n")
        elif label.lower().startswith("worked example"):
            out.append("\\begin{example*}[Worked example]\n" + tex + "\n\\end{example*}\n")
        else:
            out.append("\\noindent\\textbf{" + esc(label) + ".} " + tex + "\n")
    return "\n".join(out)

def problem_parts(n):
    pid = n.split("_")[0]
    title, stmt = statement(f"{KIT}/stubs/{n}.cpp")
    name = re.sub(r"^[A-Z]\d{2}\.\s*", "", title)
    exp = open(f"{OUT}/explain/{n}.md").read().strip().split("\n", 1)[1]
    code = open(f"{KIT}/solutions/{n}.cpp").read().rstrip()
    st = stars.get(pid, 0)
    meta = (f"\\noindent{{\\small\\color{{gray}}{GROUPS[pid[0]]} \\quad$\\cdot$\\quad difficulty "
            f"{'$\\star$' * st} \\quad$\\cdot$\\quad practice file \\texttt{{problems/{esc(n)}.cpp}}}}\n")
    body = "\n".join([
        meta,
        "\\begin{problem*}\n" + stmt.strip() + "\n\\end{problem*}\n",
        "\\subsubsection*{How the solution works}", explanation_tex(exp),
        "\\subsubsection*{Solution}",
        f"Here is the reference solution in C++ (\\texttt{{solutions/{esc(n)}.cpp}}):",
        "\\begin{cppsolution}", code, "\\end{cppsolution}", ""])
    return pid, name, body

PREAMBLE = r"""\documentclass[11pt]{article}
\usepackage{lindrew}
% Compile with XeLaTeX.
\usepackage{fontspec}
\setsansfont{CMU Bright}[
  UprightFont = CMU Bright Roman,
  BoldFont = CMU Bright SemiBold,
  ItalicFont = CMU Bright Oblique,
  BoldItalicFont = CMU Bright SemiBoldOblique
]
\setmonofont[Scale=0.9,FakeBold=-0.1]{Geist Mono}
\usepackage{listings}
\usepackage{xcolor}
\usepackage{tabularx}
\usepackage[most]{tcolorbox}
\tcbuselibrary{listingsutf8}
\lstset{extendedchars=true}
% same look as cppcode, but allowed to break across pages for long solutions
\newtcblisting{cppsolution}{
  listing engine=listings,
  listing only,
  breakable,
  colback=gray!10,
  colframe=gray!50,
  listing options={style=cppstyle,columns=fullflexible,keepspaces=true,morekeywords={size_t,int64_t,int32_t,uint64_t,optional,nullopt,deque,priority_queue}},
  boxsep=0mm, arc=0pt, outer arc=0pt,
  left=4mm, right=4mm, top=2mm, bottom=2mm, boxrule=0pt,
}
\lstdefinestyle{plain}{basicstyle=\small\ttfamily,breaklines=true,columns=fullflexible,keepspaces=true,
  frame=none,xleftmargin=0pt,aboveskip=2pt,belowskip=2pt,extendedchars=true}
\declaretheorem[style = thmbox, name = Key idea, numbered = no]{keyidea}
\newcommand{\code}[1]{\texttt{#1}}
\tolerance=2000
\emergencystretch=3em
"""


parts = {n: problem_parts(n) for n in names}

# one standalone, self-contained file per problem
os.makedirs(f"{OUT}/problems", exist_ok=True)
for n in names:
    pid, name, body = parts[n]
    open(f"{OUT}/problems/{n}.tex", "w").write("\n".join([
        PREAMBLE,
        f"\\title{{\\textbf{{{pid.upper()}. {esc(name)}}}}}",
        "\\author{Farhan Sadeek}", "\\date{Last Updated: \\today}",
        "\\begin{document}", "\\maketitle", body, "\\end{document}", ""]))

book = [PREAMBLE,
        "\\begin{document}",
        "\\thispagestyle{empty}",
        "\\tableofcontents",
        "\\newpage"]
for g, title in GROUPS.items():
    book.append(f"\\section{{{title}}}")
    for n in names:
        if n.startswith(g):
            pid, name, body = parts[n]
            book.append(f"\\subsection*{{{pid.upper()}. {esc(name)}}}")
            book.append(f"\\addcontentsline{{toc}}{{subsection}}{{{pid.upper()}. {esc(name)}}}")
            book.append(body)
            book.append("\\newpage")
book.append("\\end{document}")
open(f"{OUT}/book.tex", "w").write("\n".join(book) + "\n")

left = {ch for ch in re.sub(r"\\begin\{(cppsolution|lstlisting)\}.*?\\end\{(cppsolution|lstlisting)\}", "",
                             open(f"{OUT}/book.tex").read(), flags=re.S) if ord(ch) > 127}
print("problems:", len(names), "leftover non-ASCII in prose:", left)

# ---------- compile
import subprocess, shutil
PDF = f"{KIT}/pdf"
os.makedirs(PDF, exist_ok=True)
def xelatex(cwd, name, runs=1):
    env = dict(os.environ, TEXINPUTS=f"{OUT}:" + os.environ.get("TEXINPUTS", ""))
    for _ in range(runs):
        r = subprocess.run(["xelatex", "-interaction=nonstopmode", "-halt-on-error", name + ".tex"],
                           cwd=cwd, capture_output=True, text=True, env=env)
        if r.returncode != 0:
            sys.exit(f"xelatex failed on {name}; see {cwd}/{name}.log")
for n in names:
    xelatex(f"{OUT}/problems", n)
    shutil.copy(f"{OUT}/problems/{n}.pdf", f"{PDF}/{n}.pdf")
xelatex(OUT, "book", runs=2)
shutil.copy(f"{OUT}/book.pdf", f"{PDF}/Two_Sigma_Interview_Problems.pdf")
for d in (OUT, f"{OUT}/problems"):
    for f in os.listdir(d):
        if f.endswith((".aux", ".log", ".out", ".toc", ".listing")):
            os.remove(os.path.join(d, f))
print("PDFs written to", PDF)
