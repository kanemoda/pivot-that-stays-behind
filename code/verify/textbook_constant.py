# Textbook median-of-three height constant (Devroye's c(1); Section 7, the paragraph after Corollary 4)
#   c(1) = inf_{theta>1} theta / ln((theta+2)(theta+3)/12),
# the function f of the proof of Corollary 4 (Appendix D; its minimum is used in Remark 8),
#   f(theta) = ln 12 - ln(theta+2) - ln(theta+3) + (theta/2) ln 2,
# and Devroye's c(t) for t = 0, 1, 3, 10, 100 against the values printed in Devroye (1993).
# No arguments; output: the constants and minimisers in decimal.
import mpmath as mp

mp.mp.dps = 40

def F(t):  # theta / (-ln 2g(theta)), 2g = 12/((theta+2)(theta+3))
    return t / mp.log((t + 2) * (t + 3) / 12)

# Stationary point: F'(t) = 0  <=>  ln((t+2)(t+3)/12) = t (1/(t+2) + 1/(t+3)).
dF = lambda t: mp.log((t + 2) * (t + 3) / 12) - t * (1 / (t + 2) + 1 / (t + 3))
ts = mp.findroot(dF, 3.9)
# Independent check: golden-section search on F itself over [1.5, 10].
lo, hi = mp.mpf("1.5"), mp.mpf(10)
for _ in range(200):
    a = lo + (hi - lo) * (3 - mp.sqrt(5)) / 2
    b = lo + (hi - lo) * (mp.sqrt(5) - 1) / 2
    if F(a) < F(b): hi = b
    else: lo = a
tg = (lo + hi) / 2
print("c(1)  = inf F        =", mp.nstr(F(ts), 15), " at theta* =", mp.nstr(ts, 15))
print("golden-section check =", mp.nstr(F(tg), 15), " at theta  =", mp.nstr(tg, 12))
print("F(theta* -+ 0.01)    =", mp.nstr(F(ts - mp.mpf("0.01")), 12), mp.nstr(F(ts + mp.mpf("0.01")), 12))
print("F near 1 and at infinity:", [mp.nstr(F(1 + mp.mpf(10) ** -k), 6) for k in (2, 4, 6)],
      [mp.nstr(F(mp.mpf(10) ** k), 6) for k in (2, 4, 6)])
print("2/ln 2               =", mp.nstr(2 / mp.log(2), 10))

# Exact minimiser of f on [1, oo): f'' > 0 and f'(theta) = 0 at u = theta + 5/2 with
# (ln 2) u^2 - 4u - (ln 2)/4 = 0.
L2 = mp.log(2)
f = lambda t: mp.log(12) - mp.log(t + 2) - mp.log(t + 3) + t / 2 * L2
df = lambda t: -1 / (t + 2) - 1 / (t + 3) + L2 / 2
u = (4 + mp.sqrt(16 + L2 ** 2)) / (2 * L2)
tmin = u - mp.mpf(5) / 2
print("theta_min (closed form) =", mp.nstr(tmin, 12), " f'(theta_min) =", mp.nstr(df(tmin), 3))
print("theta_min (findroot f') =", mp.nstr(mp.findroot(df, 3), 12))
print("f(theta_min)            =", mp.nstr(f(tmin), 12),
      " closed form ln12 - ln(4u/ln2) + theta_min ln2/2 =",
      mp.nstr(mp.log(12) - mp.log(4 * u / L2) + tmin / 2 * L2, 12))
print("f(1), f(theta*)         =", mp.nstr(f(1), 8), mp.nstr(f(ts), 8))

# Same method for the other constants in the abstract of Devroye (1993): median of 2t+1,
# share V ~ Beta(t+1, t+1), rho_t(theta) = 2 E V^theta.
printed = {0: "4.31107", 1: "3.192570", 3: "2.555539", 10: "2.049289", 100: "1.623695"}
for t, pr in printed.items():
    lrho = lambda th: (mp.log(2) + mp.loggamma(2 * t + 2) + mp.loggamma(t + 1 + th)
                       - mp.loggamma(t + 1) - mp.loggamma(2 * t + 2 + th))
    G = lambda th: th / (-lrho(th))
    # G'(theta) = 0  <=>  -ln rho(theta) = theta (psi(2t+2+theta) - psi(t+1+theta))
    dG = lambda th: -lrho(th) - th * (mp.digamma(2 * t + 2 + th) - mp.digamma(t + 1 + th))
    grid = [1 + mp.mpf(k) / 4 for k in range(1, 4000)]
    k = next(i for i in range(len(grid) - 1) if dG(grid[i]) < 0 < dG(grid[i + 1]))
    th = mp.findroot(dG, (grid[k], grid[k + 1]), solver="anderson")
    # Devroye's Theorem 1: c(t) is the root > d(t) of
    #   (1)  lambda - c sum_{i=t+1}^{2t+1} log(1 + lambda/i) + c log 2 = 0,
    # where 1/c = sum_{i=t+1}^{2t+1} 1/(lambda + i). Eliminate c and solve for lambda.
    I = range(t + 1, 2 * t + 2)
    cof = lambda lam: 1 / mp.fsum(1 / (lam + i) for i in I)
    eq1 = lambda lam: lam - cof(lam) * (mp.fsum(mp.log(1 + lam / i) for i in I) - mp.log(2))
    lam = mp.findroot(eq1, th)
    print(f"c({t:3d}) inf {mp.nstr(G(th), 10):>12s} at theta = {mp.nstr(th, 8):>10s};"
          f" Devroye eq. (1) {mp.nstr(cof(lam), 10):>12s} at lambda = {mp.nstr(lam, 8):>10s};"
          f" printed in Devroye (1993): {pr}")
