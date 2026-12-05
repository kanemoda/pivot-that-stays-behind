# Height constants of the ideal model (Section 7.1),
#   gamma = inf_{theta > 1} theta / (-ln m(theta)),  m(theta) = E[V^theta + (1-V)^theta],
# for the pivot-rank densities uniform, Beta(2,2) (median of 3), Beta(3,3) (median of 5) and the ninther
# (checked exactly to equal 27/35 Beta(4,4) + 8/35 Beta(5,5)); Devroye's constant as a check; and the number
# of partition levels that the MSVC STL's _Ideal budget allows (Section 2.2, Table 2). No randomness;
# mpmath with 40 digits. Output: stdout (saved as data/checks_libs/constants_output.txt).
#   usage: python3 code/checks_libs/constants.py      (needs mpmath and sympy)
import mpmath as mp
import sympy as sp

mp.mp.dps = 40

# ---- ninther density: normalisation and mixture identity (exact) ----
x = sp.symbols('x')
f9 = 36 * x**3 * (1 - x)**3 * (3 + 4 * x * (1 - x))
beta = lambda a, b: x**(a - 1) * (1 - x)**(b - 1) * sp.gamma(a + b) / (sp.gamma(a) * sp.gamma(b))
mix = sp.Rational(27, 35) * beta(4, 4) + sp.Rational(8, 35) * beta(5, 5)
print('ninther density: integral =', sp.integrate(f9, (x, 0, 1)),
      '| f - (27/35 Beta(4,4) + 8/35 Beta(5,5)) =', sp.simplify(sp.expand(f9 - mix)))

# m(theta) = 2 E[V^theta] for densities symmetric about 1/2; E[V^t] = B(a+t, b)/B(a, b) for Beta(a, b)
def m_beta(a):
    return lambda t: 2 * mp.beta(a + t, a) / mp.beta(a, a)

def m_ninther(t):
    return mp.mpf(27) / 35 * m_beta(4)(t) + mp.mpf(8) / 35 * m_beta(5)(t)

cases = [('Uniform (random pivot)', m_beta(1), '4.311070'),
         ('Beta(2,2) (median of 3)', m_beta(2), '3.192583'),
         ('Beta(3,3) (median of 5)', m_beta(3), '2.779643'),
         ('ninther 36x^3(1-x)^3(3+4x(1-x))', m_ninther, '2.523166')]

# numerical cross-check of the closed form for the ninther: E[V^t + (1-V)^t] by quadrature
for t in (2, 3.5):
    q = mp.quad(lambda v: (v**t + (1 - v)**t) * 36 * v**3 * (1 - v)**3 * (3 + 4 * v * (1 - v)), [0, 1])
    assert abs(q - m_ninther(t)) < mp.mpf(10)**-30, (t, q, m_ninther(t))

for name, m, expected in cases:
    g = lambda t: t / (-mp.log(m(t)))
    # g -> +inf as theta -> 1+ and as theta -> inf; minimise by solving g'(theta) = 0
    grid = [1 + 0.05 * k for k in range(1, 400)]
    t0 = min(grid, key=g)
    ts = mp.findroot(lambda t: mp.diff(g, t), t0)
    gam = g(ts)
    print(f'{name:34s} theta* = {mp.nstr(ts, 10):>12s}  gamma = {mp.nstr(gam, 12):>14s}  '
          f'(6 dp: {float(gam):.6f}, expected {expected}: {"OK" if f"{float(gam):.6f}" == expected else "DIFFERENT"})')

# random pivot: Devroye's height constant solves c ln(2e/c) = 1, c > 2
c = mp.findroot(lambda c: c * mp.log(2 * mp.e / c) - 1, 4.3)
print('check: root of c ln(2e/c) = 1 with c > 2:', mp.nstr(c, 12))

# MSVC: number of partition levels before _Ideal = (_Ideal >> 1) + (_Ideal >> 2) reaches 0
def ideal_levels(n):
    k, I = 0, n
    while I > 0:
        I, k = (I >> 1) + (I >> 2), k + 1
    return k
for n in (10**5, 10**6, 10**7):
    L = ideal_levels(n)
    print(f'MSVC n={n:>9d}: levels allowed = {L} = {float(L / mp.log(n, 2)):.3f} log2 n '
          f'(log_(4/3) n = {float(mp.log(n) / mp.log(mp.mpf(4) / 3)):.2f});  2*floor(log2 n) = {2 * (n.bit_length() - 1)}')
