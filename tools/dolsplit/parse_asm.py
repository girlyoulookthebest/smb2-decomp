#!/usr/bin/env python3
"""Parse dtk asm output of main.dol into objects + references (pickle)."""
import glob, re, sys, pickle

asm_dir = sys.argv[1]
out = sys.argv[2]
hdr = re.compile(r'^# (\S+):0x[0-9A-Fa-f]+ \| 0x([0-9A-Fa-f]+) \| size: 0x([0-9A-Fa-f]+)')
start = re.compile(r'^\.(fn|obj|sym) (\S+?),')
ref = re.compile(r'("[^"]+"|[A-Za-z_.$@?][\w.$@?]*)(?:[+-]0x[0-9A-Fa-f]+)?@(ha|h|l|sda21|sda2)\b')
br = re.compile(r'\s(?:bl|b|bne|beq|blt|bgt|ble|bge|bdnz|bdz|bns|bso|bnl|bng)[+-]?\s+([A-Za-z_][\w.$@?]*)\s*$')
word = re.compile(r'^\s*\.4byte\s+("[^"]+"|[A-Za-z_.$@?][\w.$@?]*)')
objs = {}  # name -> dict(sec, addr, size, refs:set)
order = []
for path in sorted(glob.glob(asm_dir + '/*.s')):
    cur = None
    pend = None
    for line in open(path, errors='replace'):
        m = hdr.match(line)
        if m:
            pend = (m.group(1), int(m.group(2), 16), int(m.group(3), 16))
            continue
        m = start.match(line)
        if m and pend:
            name = m.group(2)
            cur = {'name': name, 'sec': pend[0], 'addr': pend[1], 'size': pend[2], 'refs': set(), 'file': path.split('/')[-1]}
            objs[name] = cur
            order.append(name)
            pend = None
            continue
        if cur is None:
            continue
        if line.startswith('.endfn') or line.startswith('.endobj') or line.startswith('.endsym'):
            continue
        for r in ref.findall(line):
            cur['refs'].add(r[0])
        m = br.search(line)
        if m and not m.group(1).startswith('.L_'):
            cur['refs'].add(m.group(1))
        m = word.match(line)
        if m:
            cur['refs'].add(m.group(1))
pickle.dump(objs, open(out, 'wb'))
print(len(objs), 'objects')
