#!/usr/bin/env python3
"""map_addresses.py — translate USA addresses to another language build by symbol name.

Reads the USA and target imported_{symbols,data_symbols}.tsv, then for every
address given (or scraped from source files) prints:
    usa_addr  symbol  +offset  target_addr  status
Status: ok | ambiguous (duplicate static names; matched by occurrence index and
size) | missing | size-differs. Only symbol names/addresses are used.

Usage: map_addresses.py --usa DIR --target DIR [--scan FILE...] [ADDR...]
"""
import argparse, bisect, re, sys, os
from collections import defaultdict

def load(d):
    syms = []  # (addr, size, name)
    for f, sz in (("imported_symbols.tsv", None), ("imported_data_symbols.tsv", 2)):
        p = os.path.join(d, f)
        for line in open(p):
            if line.startswith("#") or not line.strip(): continue
            c = line.rstrip("\n").split("\t")
            a = int(c[0], 16)
            if sz is None: size = 0; name = c[2] if len(c) > 2 else ""
            else: size = int(c[2], 16); name = c[3]
            if name: syms.append((a, size, name))
    syms.sort()
    return syms

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--usa", required=True); ap.add_argument("--target", required=True)
    ap.add_argument("--scan", nargs="*", default=[]); ap.add_argument("addrs", nargs="*")
    a = ap.parse_args()
    usa, tgt = load(a.usa), load(a.target)
    ut = defaultdict(list)
    for s in tgt: ut[s[2]].append(s)
    un = defaultdict(list)
    for s in usa: un[s[2]].append(s)
    keys = [s[0] for s in usa]
    addrs = set(int(x, 16) for x in a.addrs)
    rx = re.compile(r"0x0[2-8][0-9A-Fa-f]{6}\b")
    for f in a.scan:
        for m in rx.finditer(open(f, errors="replace").read()): addrs.add(int(m.group(), 16))
    for ad in sorted(addrs):
        i = bisect.bisect_right(keys, ad) - 1
        if i < 0: print(f"0x{ad:08X}\t-\t-\t-\tmissing"); continue
        base, size, name = usa[i]
        off = ad - base
        if size and off >= size and not (ad >> 24) == 8:
            print(f"0x{ad:08X}\t{name}\t+0x{off:X}\t-\tmissing"); continue
        cands = ut.get(name, [])
        same = un[name]
        if not cands: st, t = "missing", None
        elif len(same) == 1 and len(cands) == 1: t = cands[0]; st = "ok"
        else:
            idx = same.index(usa[i]); 
            if len(cands) == len(same): t = cands[idx]; st = "ambiguous"
            else: t = None; st = "missing"
        if t and size and t[1] != size and (ad >> 24) != 8: st += "+size-differs"
        tstr = f"0x{t[0]+off:08X}" if t else "-"
        print(f"0x{ad:08X}\t{name}\t+0x{off:X}\t{tstr}\t{st}")

main()
