#!/usr/bin/env python3
# kernel_analyze: exact checks, in fractions, on the one-step kernel of the real partition step (Section 9.1).
# Input: data/kernel.csv (m,p,c,pp,count; pp = p', p = -1 is "none", a uniform input without a planted
# maximum), written by bin/kernel (code/sim/kernel.cpp); the run for the paper (m = 4..12) is
# data/v2/reruns/kernel.csv, with this script's output in data/v2/reruns/kernel_output.txt. No randomness.
# Output on stdout. Section "1b": the law of c against Proposition 1 (med3(m), med3(m-1), max2(m-1));
# P(p' = last-1) for p = 0 and p = m-1, overall and for every c; for "none", p' uniform given c (Remark 1).
# Section "1c": for p = 1..m-2, P(p' = 0, 1, mid, last-1); P(p' = last-1) against Proposition 2;
# P(last-1 | p = 1, c) = 1/2 + (c-2)/(2(m-3)) (Remark 4); a closed form, fitted to the counts and not proved,
# for the joint law of (c, p') when mid < p <= m-2, checked cell by cell.
# s = m - c is the right child's size; its positions: 0, 1, mid = s//2, last-1 = s-1.
#   usage: python3 code/sim/kernel_analyze.py
import csv
from collections import defaultdict
from fractions import Fraction as F
from math import comb
from pathlib import Path
DATA = Path(__file__).resolve().parents[2] / 'data'

K = defaultdict(lambda: defaultdict(int))
for r in csv.DictReader(open(DATA / 'kernel.csv')):
    m, p, c, pp, n = (int(r[k]) for k in ('m', 'p', 'c', 'pp', 'count'))
    K[(m, p)][(c, pp)] += n
MS = sorted({m for m, p in K})

def total(m, p): return sum(K[(m, p)].values())
def law_c(m, p):
    d = defaultdict(int)
    for (c, pp), n in K[(m, p)].items(): d[c] += n
    T = total(m, p); return {c: F(n, T) for c, n in d.items()}
def med3(k): return {r: F((r - 1) * (k - r), comb(k, 3)) for r in range(2, k)}      # median of 3 of 1..k
def max2(k): return {r: F(r - 1, comb(k, 2)) for r in range(2, k + 1)}               # max of 2 of 1..k
def prob(m, p, ev, c=None):
    sel = {(cc, pp): n for (cc, pp), n in K[(m, p)].items() if c is None or cc == c}
    return F(sum(n for (cc, pp), n in sel.items() if ev(m - cc, pp)), sum(sel.values()))
LAST = lambda s, pp: pp == s - 1
EVENTS = (('0', lambda s, pp: pp == 0), ('1', lambda s, pp: pp == 1), ('mid', lambda s, pp: pp == s // 2), ('last-1', LAST))

print('1b. Law of c (left child size = pivot rank), exact:')
bad = 0
for m in MS:
    mid = m // 2; cls = {}
    for p in [-1] + list(range(m)):
        if p == -1: want, name = med3(m), 'med3(m)'
        elif p in (1, mid, m - 1): want, name = max2(m - 1), 'max2(m-1)'
        else: want, name = med3(m - 1), 'med3(m-1)'
        ok = law_c(m, p) == {c: x for c, x in want.items() if x}
        bad += not ok; cls.setdefault(name, []).append(p if ok else 'FAIL p=%d' % p)
    print('  m=%2d  ' % m + '   '.join('%s: p in %s' % (k, v) for k, v in cls.items()))
print('  mismatches: %d' % bad)

print('\n1b. P(p\' = last-1 of right child), overall and for every c:')
for m in MS:
    out = []
    for p in (0, m - 1):
        per_c = {prob(m, p, LAST, c) for c in law_c(m, p)}
        out.append('p=%d: %s (per c: %s)' % (p, prob(m, p, LAST), ', '.join(str(x) for x in sorted(per_c))))
    print('  m=%2d  ' % m + '   '.join(out))

print('\n    "none": p\' uniform on 0..s-1 for every c:', all(
    len({n for (cc, pp), n in K[(m, -1)].items() if cc == c}) == 1 and
    len([1 for (cc, pp) in K[(m, -1)] if cc == c]) == m - c for m in MS for c in law_c(m, -1)))

def guess_last(m, p):          # closed form for P(p' = last-1), p = 1..m-2 (Proposition 2)
    mid = m // 2
    if p == 1: return F(5, 6)
    if p == mid: return F(2, mid + 1)
    if p < mid: return F(2, (p + 1) * (p + 2))
    return F(0)

print('\n1c. p = 1..m-2 ("S" = sampled: 1 or mid). P(p\' = 0), P(p\' = 1), P(p\' = mid), P(p\' = last-1).')
print('    Events overlap when s <= 3 (s=1: 0=mid=last-1; s=2: 1=mid=last-1; s=3: 1=mid).')
gbad = 0
for m in MS:
    print('  m=%d (mid=%d)' % (m, m // 2))
    for p in range(1, m - 1):
        v = [prob(m, p, ev) for _, ev in EVENTS]
        g = guess_last(m, p) == v[3]; gbad += not g
        print('    p=%2d%s  ' % (p, 'S' if p in (1, m // 2) else ' ') + '  '.join('%-6s %-10s' % (nm, x) for (nm, _), x in zip(EVENTS, v)) + ('' if g else '  <- last-1 guess FAILS'))
print('  guess for P(last-1) [5/6 if p=1; 2/(mid+1) if p=mid; 2/((p+1)(p+2)) if 2<=p<mid; 0 if mid<p<=m-2]: %d failures' % gbad)

print('\n    per-c guess P(last-1 | p=1, c) = 1/2 + (c-2)/(2(m-3)):', all(
    prob(m, 1, LAST, c) == F(1, 2) + F(c - 2, 2 * (m - 3)) for m in MS for c in law_c(m, 1)))

def ff(x, k):                  # falling factorial x(x-1)...(x-k+1)
    r = 1
    for i in range(k): r *= x - i
    return r
def guess_hi(m, p, c, j):      # fitted closed form, mid < p <= m-2: P(c, p' = j) = med3(m-1)(c) * this
    s = m - c
    if c <= p: return F(int(j == p - c))
    if j == s - 1: return F(0)
    return F(comb(c - p - 1 + j, j) * ff(c - 2, c - p) * ff(m - c - 2, j), ff(m - 4, c - p + j))
cells = bad = 0
for m in MS:
    for p in range(m // 2 + 1, m - 1):
        T = total(m, p)
        for c in range(2, m - 1):
            for j in range(m - c):
                cells += 1; bad += F(K[(m, p)].get((c, j), 0), T) != med3(m - 1)[c] * guess_hi(m, p, c, j)
print('    joint-law guess for mid < p <= m-2 (c <= p: p\' = p-c; c > p: C(c-p-1+j,j)(c-2)_(c-p)(m-c-2)_j/(m-4)_(c-p+j) for j < s-1, 0 for j = s-1):'
      ' %d cells, %d failures' % (cells, bad))
