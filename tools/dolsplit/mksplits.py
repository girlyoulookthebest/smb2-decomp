#!/usr/bin/env python3
"""Build DOL splits from text unit boundaries + relocation-based data attribution.

usage: mksplits.py objs.pkl bounds.txt out_splits.txt [report.txt]
"""
import pickle, sys, re, bisect
from collections import defaultdict

objs = pickle.load(open(sys.argv[1], 'rb'))
bounds_path, out_path = sys.argv[2], sys.argv[3]
rep = open(sys.argv[4], 'w') if len(sys.argv) > 4 else sys.stdout

SECT_END = {
    '.init': 0x80005570, 'extab': 0x80005D48, 'extabindex': 0x8000681C,
    '.text': 0x8007F18C, '.ctors': 0x8007F1A4, '.dtors': 0x8007F1C8,
    '.rodata': 0x80081640, '.data': 0x80144D01, '.bss': 0x80198828,
    '.sdata': 0x80198B01, '.sbss': 0x801993F5, '.sdata2': 0x80199F48,
    '.sbss2': 0x80199F84,
}
DATA_SECTS = ['extab', 'extabindex', '.ctors', '.dtors', '.rodata', '.data', '.bss',
              '.sdata', '.sbss', '.sdata2', '.sbss2']
# sections whose symbols are TU-private constants (cross-unit refs suggest bad text bounds)
CONST_SECTS = {'.sdata2', '.rodata', 'extab', 'extabindex'}

# ---- text units
tb = []  # (addr, unit, sec)
sec = '.init'
ends = {}
place = {}
ranges_force = []
dataunits = []
force = {}
for line in open(bounds_path):
    line = line.split('#')[0].strip()
    if not line:
        continue
    a, n = line.split()
    if a == 'INITEND':
        ends['.init'] = int(n, 16); sec = '.text'; continue
    if a == 'TEXTEND':
        ends['.text'] = int(n, 16); continue
    if a == 'PLACE':
        u, after = n.split('|'); place[u] = after; continue
    if a == 'DATAUNIT':
        u, after = n.split('|'); dataunits.append((u, after)); continue
    if a == 'RANGE':
        u, sc, st, en = n.split('|'); ranges_force.append((u, sc, int(st, 16), int(en, 16))); continue
    if a == 'DATA':
        addr, u = n.split('|'); force[int(addr, 16)] = u; continue
    tb.append((int(a, 16), n, sec))
order = []  # global unit order
seen = set()
# order: .text order, with .init-only units inserted before the next init+text unit
init_units = [n for a, n, s in tb if s == '.init']
text_units = [n for a, n, s in tb if s == '.text']
pending = []
for n in init_units:
    if n in text_units:
        continue
    pending.append(n)
# simple merge: walk .init order; init-only units go right before the next init unit that also has text
textpos = {n: i for i, n in enumerate(text_units)}
ins = defaultdict(list)  # text unit -> init-only units to put before it
buf = []
for n in init_units:
    if n in textpos:
        ins[n].extend(buf); buf = []
    else:
        buf.append(n)
tail = buf
for n in text_units:
    for m in ins.get(n, []):
        if m not in seen:
            order.append(m); seen.add(m)
    if n not in seen:
        order.append(n); seen.add(n)
for m in tail:
    if m not in seen:
        order.append(m); seen.add(m)
for u, after in place.items():
    order.remove(u)
    order.insert(order.index(after) + 1, u)
for u, after in dataunits:
    order.insert(order.index(after) + 1, u)
uidx = {n: i for i, n in enumerate(order)}

ranges = defaultdict(dict)  # unit -> sec -> (start,end)
for s in ('.init', '.text'):
    lst = [(a, n) for a, n, ss in tb if ss == s]
    for i, (a, n) in enumerate(lst):
        e = lst[i + 1][0] if i + 1 < len(lst) else ends[s]
        assert n not in ranges or s not in ranges[n], (n, s)
        ranges[n][s] = (a, e)

text_starts = {s: sorted((a, n) for a, n, ss in tb if ss == s) for s in ('.init', '.text')}

def text_unit(addr, s):
    lst = text_starts[s]
    i = bisect.bisect_right([a for a, _ in lst], addr) - 1
    return lst[i][1] if i >= 0 else None

# ---- symbol table
by_sec = defaultdict(list)
for v in objs.values():
    by_sec[v['sec']].append(v)
for s in by_sec:
    by_sec[s].sort(key=lambda v: (v['addr'], -v['size']))
# function lookup for .L_ labels
funcs = sorted([v for v in objs.values() if v['sec'] in ('.text', '.init')], key=lambda v: v['addr'])
faddr = [v['addr'] for v in funcs]

def resolve(r):
    if r in objs:
        return objs[r]
    m = re.match(r'\.L_([0-9A-F]{8})$', r)
    if m:
        a = int(m.group(1), 16)
        i = bisect.bisect_right(faddr, a) - 1
        if i >= 0:
            return funcs[i]
    return None

unit_of = {}
for v in objs.values():
    if v['sec'] in ('.text', '.init'):
        unit_of[v['name']] = text_unit(v['addr'], v['sec'])

# candidate weights: strong from code refs, weak from data->text refs
strong = defaultdict(lambda: defaultdict(int))
weak = defaultdict(lambda: defaultdict(int))
data_refs = defaultdict(set)  # data name -> data names it references
for v in objs.values():
    isText = v['sec'] in ('.text', '.init')
    for r in v['refs']:
        t = resolve(r)
        if t is None or t is v:
            continue
        if isText:
            if t['sec'] not in ('.text', '.init'):
                strong[t['name']][unit_of[v['name']]] += 1
        else:
            if t['sec'] in ('.text', '.init'):
                weak[v['name']][unit_of[t['name']]] += 1
            else:
                data_refs[v['name']].add(t['name'])

assigned = {}
dump = []

def assign_section(s):
    syms = by_sec.get(s, [])
    if not syms:
        return
    n = len(syms)
    U = len(order)
    # candidate sets (with inheritance from referencing data, computed iteratively outside)
    cands = []
    for v in syms:
        c = {}
        for u, k in strong[v['name']].items():
            c[u] = c.get(u, 0) + 2
        for u, k in weak[v['name']].items():
            c[u] = c.get(u, 0) + 1
        for u, k in inherit[v['name']].items():
            c[u] = c.get(u, 0) + 1
        if v['addr'] in force:
            c = {force[v['addr']]: 100}
        cands.append(c)
    # DP: cost[i][u]; non-decreasing u.  cost = 0 if u best candidate, 1 if other candidate, 2 if not candidate
    INF = float('inf')
    prev = [0.0] * U
    backs = []
    for i in range(n):
        c = cands[i]
        best = max(c.values()) if c else 0
        cur = [0.0] * U
        bk = [0] * U
        run_best = INF; run_arg = 0  # min over prev[0..u-1]
        for u in range(U):
            if u > 0 and prev[u - 1] < run_best:
                run_best = prev[u - 1]; run_arg = u - 1
            if prev[u] <= run_best + 1e-9:
                base, arg = prev[u], u
            else:
                base, arg = run_best, run_arg
            if c:
                w = c.get(order[u])
                cost = 0 if w == best else (1 if w else 3)
            else:
                cost = 0
            # tiny penalty for jumping into a unit without strong evidence: prefer stay
            jump = 0 if arg == u else 1e-4
            cur[u] = base + cost + jump
            bk[u] = arg
        backs.append(bk)
        prev = cur
    u = min(range(U), key=lambda k: prev[k])
    res = [0] * n
    for i in range(n - 1, -1, -1):
        res[i] = u
        u = backs[i][u]
    bad = 0
    for i, v in enumerate(syms):
        assigned[v['name']] = order[res[i]]
        dump.append('%s %08X %-36s %-40s %s' % (s, v['addr'], v['name'], order[res[i]], dict(cands[i])))
        c = cands[i]
        if c and order[res[i]] not in c:
            bad += 1
            print('%s %08X %-40s -> %-40s refs %s' % (s, v['addr'], v['name'], order[res[i]], dict(c)), file=rep)
    # cross-unit constant refs
    for i, v in enumerate(syms):
        c = cands[i]
        if s in CONST_SECTS and len(strong[v['name']]) > 1:
            print('XREF %s %08X %s used by %s' % (s, v['addr'], v['name'], dict(strong[v['name']])), file=rep)
    # ranges
    first = {}
    for i, v in enumerate(syms):
        un = order[res[i]]
        if un not in first:
            first[un] = v['addr']
    starts = sorted((a, un) for un, a in first.items())
    for j, (a, un) in enumerate(starts):
        e = starts[j + 1][0] if j + 1 < len(starts) else SECT_END[s]
        if j == 0 and a != syms[0]['addr']:
            pass
        ranges[un][s] = (a if j else syms[0]['addr'], e)
    print('# %s: %d syms, %d units, %d unattributed-mismatch' % (s, n, len(starts), bad), file=rep)

# inheritance: data referenced by evidenced data inherits its units (transitive, no feedback from defaults)
inherit = defaultdict(lambda: defaultdict(int))
evid = {}
for name in set(list(strong.keys()) + list(weak.keys())):
    evid[name] = set(strong[name]) | set(weak[name])
frontier = list(evid.keys())
for depth in range(4):
    nxt = []
    for name in frontier:
        for t in data_refs.get(name, ()):
            for u in evid[name]:
                if inherit[t][u] == 0:
                    inherit[t][u] = 1
                    nxt.append(t)
    for t in nxt:
        evid.setdefault(t, set()).update(inherit[t].keys())
    frontier = list(set(nxt))
for s in ['extabindex', 'extab', '.ctors', '.dtors', '.data', '.sdata', '.rodata', '.sdata2', '.bss', '.sbss', '.sbss2']:
    assign_section(s)
open('dump.txt','w').write('\n'.join(dump))
for u, sc, st, en in ranges_force:
    for uu in list(ranges):
        if sc in ranges[uu]:
            del ranges[uu][sc]
for u, sc, st, en in ranges_force:
    ranges[u][sc] = (st, en)
# ---- write splits
hdr = open('config/GM2E8P/splits.txt').read().split('\n\n')[0].rstrip('\n')
SEC_ORDER = ['.init', 'extab', 'extabindex', '.text', '.ctors', '.dtors', '.rodata', '.data', '.bss',
             '.sdata', '.sbss', '.sdata2', '.sbss2']
with open(out_path, 'w') as f:
    f.write(hdr + '\n')
    for un in order:
        f.write('\n%s:\n' % un)
        for s in SEC_ORDER:
            if s in ranges[un]:
                a, e = ranges[un][s]
                f.write('\t%-11s start:0x%08X end:0x%08X\n' % (s, a, e))
# summary to stdout
print(len(order), 'units')
