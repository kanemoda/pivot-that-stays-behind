#!/usr/bin/env python3
# Exact joint law of (maximum depth, sum of node sizes) of the partition tree (nodes: size > 3), n = 8..12,
# from a recursion over states (m, p) that uses only the one-step kernel data/kernel.csv (m,p,c,pp,count;
# m = 4..12, written by code/sim/kernel.cpp; a copy is data/v2/reruns/kernel.csv), compared with the enumeration
# data/tree_enum.csv (code/verify/tree_enum.cpp); Section 9.1, check of Theorem 2.
# State (m, p): size m, maximum at index p (p = -1: "none", the root), all other elements in uniformly random
# order. One partition sends (m, p) to the outcome (c, p') with the kernel's count; the children are (c, 0)
# and (m-c, p'), taken independent and uniform given (c, p') as in Theorem 2, so each pair (left order, right order)
# carries count / ((c-1)! (m-c-1)!) orders of the parent.
# Counts are integers: D[(m,p)][(d, S)] = number of orders (out of (m-1)!, or m! for p = -1); a leaf (m <= 3)
# has d = -1, S = 0. Writes data/tree_rec.csv (n,maxdepth,sum,count), prints one line per n (IDENTICAL or
# DIFFER), and exits with status 2 at the first differing cell.
import csv, sys
from collections import defaultdict
from functools import lru_cache
from math import factorial as fact
from pathlib import Path
DATA = Path(__file__).resolve().parents[2] / 'data'

K = defaultdict(list)
for r in csv.DictReader(open(DATA / 'kernel.csv')):
    K[(int(r['m']), int(r['p']))].append((int(r['c']), int(r['pp']), int(r['count'])))
remainders = 0

@lru_cache(maxsize=None)
def D(m, p):
    global remainders
    if m <= 3: return {(-1, 0): fact(m - 1)}
    out = defaultdict(int)
    for c, pp, cnt in K[(m, p)]:
        w, r = divmod(cnt, fact(c - 1) * fact(m - c - 1)); remainders += r != 0
        L, R = D(c, 0), D(m - c, pp)
        for (d1, s1), x in L.items():
            for (d2, s2), y in R.items():
                out[(max(d1, d2) + 1, s1 + s2 + m)] += w * x * y
    return dict(out)

ns = range(8, 13)
rec = {n: D(n, -1) for n in ns}
with open(DATA / 'tree_rec.csv', 'w') as f:
    f.write('n,maxdepth,sum,count\n')
    for n in ns:
        for (d, s) in sorted(rec[n]): f.write('%d,%d,%d,%d\n' % (n, d, s, rec[n][(d, s)]))
enum = defaultdict(dict)
for r in csv.DictReader(open(DATA / 'tree_enum.csv')):
    enum[int(r['n'])][(int(r['maxdepth']), int(r['sum']))] = int(r['count'])

print('kernel weights not divisible by (c-1)!(m-c-1)!: %d' % remainders)
for n in ns:
    a, b = enum[n], rec[n]
    diff = [k for k in sorted(set(a) | set(b)) if a.get(k, 0) != b.get(k, 0)]
    print('n=%2d: %d cells, enumeration total %d, recursion total %d (n! = %d), max depth %d..%d, sum %d..%d: %s'
          % (n, len(a), sum(a.values()), sum(b.values()), fact(n), min(k[0] for k in a), max(k[0] for k in a),
             min(k[1] for k in a), max(k[1] for k in a), 'IDENTICAL' if not diff else 'DIFFER'))
    if diff:
        k = diff[0]
        print('STOP: smallest n = %d, first differing cell (maxdepth, sum) = %s: enumeration %d, recursion %d'
              % (n, k, a.get(k, 0), b.get(k, 0)))
        sys.exit(2)
