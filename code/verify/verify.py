# Brute-force check over all inputs, m = 4..9 (Section 9.1): Theorem 1 (uniform product law of the children
# inside every class c, resp. (c, p')), Proposition 1 (law of c), Proposition 2 (h_m(p) = P(p' = s-1), and its
# independence of c for p = 0), Remark 4 (p = 1 given c). Also prints height constants inf_{s>1} s/(-ln rho(s))
# (uniform pivot, textbook median of three, three-type model; Section 7), the check pi M(1) = pi with
# pi = (8/15, 3/15, 4/15) (Section 5.1), and the cost constants 12/7, 30/17 and their ratio 35/34.
# No arguments, no randomness. step(A): one partition step of libstdc++'s std::sort (median of A[1], A[m/2],
# A[m-1] swapped to index 0, then the unguarded scans); returns the array after the step and the cut c.
import itertools, math
from fractions import Fraction as Fr
from collections import Counter, defaultdict

def step(A):
    A = list(A); m = len(A); M = m // 2
    a, b, c = 1, M, m - 1
    if A[a] < A[b]:
        q = b if A[b] < A[c] else (c if A[a] < A[c] else a)
    elif A[a] < A[c]: q = a
    elif A[b] < A[c]: q = c
    else: q = b
    A[0], A[q] = A[q], A[0]
    i, j = 1, m
    while True:
        while A[i] < A[0]: i += 1
        j -= 1
        while A[0] < A[j]: j -= 1
        if not (i < j): return A, i
        A[i], A[j] = A[j], A[i]; i += 1

def pat(x):
    s = sorted(x); return tuple(s.index(v) for v in x)

def h_formula(m, p):
    M = m // 2
    if p == 0: return Fr(1, 2)
    if p == 1: return Fr(5, 6)
    if p == m - 1: return Fr(1)
    if p == M: return Fr(2, M + 1)
    if p < M: return Fr(2, (p + 1) * (p + 2))
    return Fr(0)

ok = True
for m in range(4, 10):
    M = m // 2
    for t in [None] + list(range(m)):
        if t is None: inputs = itertools.permutations(range(m))
        else:
            rest = [v for v in range(m - 1)]
            inputs = (pp[:t] + (m - 1,) + pp[t:] for pp in itertools.permutations(rest))
        cls = defaultdict(Counter); cl = Counter(); hit = Counter(); tot = 0
        for A in inputs:
            B, c = step(A); tot += 1
            L, R = B[:c], B[c:]
            assert max(L) == L[0] and all(x < L[0] for x in L[1:]) and all(x > L[0] for x in R)
            pprime = R.index(max(R)); s = m - c
            key = (c,) if t is None else (c, pprime)
            cls[key][(pat(L), pat(R))] += 1
            cl[c] += 1
            if pprime == s - 1: hit[c] += 1
        # Theorem 1: uniform product law inside every class
        for key, cnt in cls.items():
            c = key[0]; s = m - c
            nR = math.factorial(s) if t is None else math.factorial(s - 1)
            expect = math.factorial(c - 1) * nR
            if len(cnt) != expect or len(set(cnt.values())) != 1:
                ok = False; print("UNIFORMITY FAILS", m, t, key, len(cnt), expect)
        # Proposition 1: law of c
        for r in range(1, m + 1):
            if t is None: f = Fr((r - 1) * (m - r), math.comb(m, 3))
            elif t in (1, M, m - 1): f = Fr(r - 1, math.comb(m - 1, 2)) if r <= m - 1 else Fr(0)
            else: f = Fr((r - 1) * (m - 1 - r), math.comb(m - 1, 3)) if r <= m - 1 else Fr(0)
            if Fr(cl[r], tot) != f: ok = False; print("LAW OF c FAILS", m, t, r, Fr(cl[r], tot), f)
        # Proposition 2: transition to the last index
        if t is not None:
            if Fr(sum(hit.values()), tot) != h_formula(m, t):
                ok = False; print("END TRANSITION FAILS", m, t, Fr(sum(hit.values()), tot), h_formula(m, t))
            if t == 0:
                for c in cl:
                    if Fr(hit[c], cl[c]) != Fr(1, 2): ok = False; print("p=0 not 1/2 given c", m, c)
        else:  # t = None: p' uniform given c (Remark 1) is covered by the uniformity check
            pass
    print("m =", m, "checked")
print("ALL OK" if ok else "SOMETHING FAILED")

# height constants: c = inf_{s>1} s / (-ln rho(s)), in ln n and in log2 n
import numpy as np
def rho_typed(s):
    g = 6/((s+2)*(s+3)); h1 = 2/(s+2); h2 = 2/((s+1)*(s+2))
    Mx = np.array([[g, g/2, g/2],[h1, h2, 0],[g, 0, g]]); return max(abs(np.linalg.eigvals(Mx)))
def const(rho):
    ss = np.linspace(1.0001, 60, 600000); best = min((s/(-math.log(rho(s))), s) for s in ss[::50])
    lo, hi = best[1]-0.02, best[1]+0.02
    for _ in range(200):
        a = lo + (hi-lo)/3; b = hi - (hi-lo)/3
        if a/(-math.log(rho(a))) < b/(-math.log(rho(b))): hi = b
        else: lo = a
    s = (lo+hi)/2; return s/(-math.log(rho(s))), s
for name, rho in [("uniform pivot", lambda s: 2/(s+1)), ("textbook median-of-3", lambda s: 12/((s+2)*(s+3))), ("typed model", rho_typed)]:
    c, s = const(rho); print(f"{name:22s} c = {c:.4f} (ln n)  = {c*math.log(2):.4f} (log2 n)   at s = {s:.4f}")
print("pi M(1) check:", np.array([8/15,3/15,4/15]) @ np.array([[1/2,1/4,1/4],[2/3,1/3,0],[1/2,0,1/2]]))
print("cost constants:", 12/7, 30/17, (30/17)/(12/7), 35/34)

# Remark 4: for p = 1, P(p' = s-1 | c = r) = 1/2 + (r-2)/(2(m-3))
okr = True
for m in range(4, 10):
    cl = Counter(); hit = Counter()
    for pp in itertools.permutations(range(m - 1)):
        A = pp[:1] + (m - 1,) + pp[1:]; B, c = step(A); R = B[c:]
        cl[c] += 1; hit[c] += (R.index(max(R)) == len(R) - 1)
    for r in cl:
        if Fr(hit[r], cl[r]) != Fr(1, 2) + Fr(r - 2, 2 * (m - 3)): okr = False; print("REMARK FAILS", m, r)
print("remark (p = 1 given c):", "OK" if okr else "FAILED")
