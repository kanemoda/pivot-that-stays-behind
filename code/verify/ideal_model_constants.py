# Numbers of Section 7.1 ("Other libraries in the ideal model") and Appendix G. No arguments.
#  (a) Height constants of the ideal one-type model, gamma = inf_{theta>1} theta / (-ln m(theta)),
#      m(theta) = E[V^theta + (1-V)^theta], for the relative rank V of the pivot under four rules,
#      in ln n and in log2 n, compared with 2/ln 2 (the depth limit 2 log2 n).
#  (b) The ninther density 36 x^3 (1-x)^3 (3 + 4x(1-x)) = (27/35) Beta(4,4) + (8/35) Beta(5,5) (exact).
#  (c) Growth of the mean depth per factor 10 in n, from the means in the table of Appendix G, and the
#      same means with standard errors recomputed from data/checks_libs/depth_runs.csv
#      (written by code/checks_libs/depth.cpp).
#  (d) The MSVC level budget (depth limit of Table 2): _Ideal = n, then (I >> 1) + (I >> 2) per level,
#      stop at 0.
import math
import mpmath as mp
import sympy as sp
from pathlib import Path

mp.mp.dps = 40

# (b) ninther density, exact
x = sp.symbols('x')
f3 = 6 * x * (1 - x)                                  # median of three uniforms
F3 = sp.integrate(f3, (x, 0, x))                       # its distribution function 3x^2 - 2x^3
f9 = sp.expand(6 * F3 * (1 - F3) * f3)                 # median of three such medians
f9_note = 36 * x**3 * (1 - x)**3 * (3 + 4 * x * (1 - x))
beta = lambda a, b: x**(a - 1) * (1 - x)**(b - 1) * sp.gamma(a + b) / (sp.gamma(a) * sp.gamma(b))
mix = sp.Rational(27, 35) * beta(4, 4) + sp.Rational(8, 35) * beta(5, 5)
print("(b) ninther density: 6F(1-F)f for median of 3 = 36x^3(1-x)^3(3+4x(1-x)):",
      sp.expand(f9 - f9_note) == 0, "| = 27/35 Beta(4,4) + 8/35 Beta(5,5):",
      sp.expand(f9_note - mix) == 0, "| integral:", sp.integrate(f9_note, (x, 0, 1)))

# (a) the four constants; for a density symmetric about 1/2, m(theta) = 2 E V^theta
def m_beta(a):
    return lambda t: 2 * mp.beta(a + t, a) / mp.beta(a, a)

m_ninther = lambda t: mp.mpf(27) / 35 * m_beta(4)(t) + mp.mpf(8) / 35 * m_beta(5)(t)
rules = [("uniform pivot", m_beta(1)), ("median of 3", m_beta(2)),
         ("median of 5", m_beta(3)), ("ninther", m_ninther)]
two_over_ln2 = 2 / mp.log(2)
print(f"(a) 2/ln 2 = {mp.nstr(two_over_ln2, 7)} (the depth limit 2 log2 n in units of ln n)")
gammas = {}
for name, m in rules:
    G = lambda t: t / (-mp.log(m(t)))
    t0 = min((1 + 0.05 * k for k in range(1, 300)), key=G)       # G -> oo at 1+ and at oo
    ts = mp.findroot(lambda t: mp.diff(G, t), t0)
    g = G(ts)
    gammas[name] = g
    print(f"    {name:14s} theta* = {mp.nstr(ts, 8):>10s}  gamma = {float(g):.6f} ln n = {float(g * mp.log(2)):.6f} log2 n"
          f"  {'<' if g < two_over_ln2 else '>'} 2/ln 2")
print(f"    check: root of c ln(2e/c) = 1, c > 2: {float(mp.findroot(lambda c: c * mp.log(2 * mp.e / c) - 1, 4.3)):.6f}")

# (c) depth growth per factor 10
g9 = gammas["ninther"]
print(f"(c) ninther gamma ln 10 = {float(g9 * mp.log(10)):.4f};  depth limit 2 log2 10 = {2 * math.log2(10):.4f}")
table = {  # mean depth at n = 1e5, 1e6, 1e7, as in the table of Appendix G
    "libc++ <int> (bitset path)": (20.11, 25.99, 31.80),
    "libc++ user comparator": (19.98, 26.04, 31.75),
    "MSVC STL": (18.27, 24.00, 29.85),
    "libstdc++ 13": (25.84, 33.17, 40.35),
}
csv_name = {"libc++ <int> (bitset path)": "libc++ std::sort<int> (bitset partition)",
            "libc++ user comparator": "libc++ std::sort, user comparator",
            "MSVC STL": "MSVC STL std::sort", "libstdc++ 13": "libstdc++ 13 std::sort"}
runs = {}
with open(Path(__file__).resolve().parents[2] / "data" / "checks_libs" / "depth_runs.csv") as fh:
    next(fh)
    for line in fh:
        name, n, run, seed, limit, depth, fb = line.rstrip("\n").rsplit(",", 6)   # the name may contain a comma
        runs.setdefault((name, int(n)), []).append(int(depth))
for col, (a, b, c) in table.items():
    st = []
    for n in (10**5, 10**6, 10**7):
        d = runs[(csv_name[col], n)]
        mu = sum(d) / len(d)
        se = math.sqrt(sum((v - mu) ** 2 for v in d) / (len(d) - 1) / len(d))
        st.append((mu, se, len(d)))
    same = all(f"{s[0]:.2f}" == f"{v:.2f}" for s, v in zip(st, (a, b, c)))
    print(f"    {col:27s} {a:.2f} -> {b:.2f} -> {c:.2f}: increments {b - a:.2f}, {c - b:.2f}"
          f"  | from depth_runs.csv: means {', '.join(f'{s[0]:.2f}' for s in st)} ({'same' if same else 'DIFFERENT'}),"
          f" SE of increments {math.hypot(st[0][1], st[1][1]):.2f}, {math.hypot(st[1][1], st[2][1]):.2f}"
          f" (runs {st[0][2]}/{st[1][2]}/{st[2][2]})")

# (d) MSVC level budget
def ideal_levels(n):
    k, I = 0, n
    while I > 0:
        I, k = (I >> 1) + (I >> 2), k + 1
    return k
print("(d) MSVC levels allowed:", ", ".join(f"n=1e{e}: {ideal_levels(10**e)} = {ideal_levels(10**e) / math.log2(10**e):.3f} log2 n"
                                        for e in (5, 6, 7)))
