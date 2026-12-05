# Exponents in the proof of Proposition 3 (the depth limit) and in Remark 8.
# The expected total size of the subarrays handed to heapsort at depth L = 2 floor(log2 n) is
# O(n^(alpha(theta) + eps)) for every theta > 1, where
#   alpha(theta) = theta + (2/ln 2) ln rho(theta),
# rho = spectral radius of M(theta) for std::sort, and rho = 2g(theta) = 12/((theta+2)(theta+3))
# for the variant (median of three, pivot in its final place).
# Output: for each, the minimum of alpha over theta > 1 and where it is attained; then alpha at theta = 2.953.
import mpmath as mp

mp.mp.dps = 30

def rho_typed(t):
    g = 6 / ((t + 2) * (t + 3)); h1 = 2 / (t + 2); h2 = 2 / ((t + 1) * (t + 2))
    M = mp.matrix([[g, g / 2, g / 2], [h1, h2, 0], [g, 0, g]])
    return max(abs(e) for e in mp.eig(M)[0])

def rho_variant(t):
    return 12 / ((t + 2) * (t + 3))

def alpha(rho):
    return lambda t: t + 2 / mp.log(2) * mp.log(rho(t))

for name, rho in (("std::sort (three-type matrix M(theta))", rho_typed),
                  ("variant (rho = 2g = 12/((theta+2)(theta+3)))", rho_variant)):
    a = alpha(rho)
    # alpha is convex here; golden-section search on [1, 10], then check the neighbours
    lo, hi = mp.mpf(1), mp.mpf(10)
    for _ in range(160):
        x1 = lo + (hi - lo) * (3 - mp.sqrt(5)) / 2
        x2 = lo + (hi - lo) * (mp.sqrt(5) - 1) / 2
        if a(x1) < a(x2): hi = x2
        else: lo = x1
    t = (lo + hi) / 2
    print(f"{name}:")
    print(f"  min_(theta>1) alpha = {mp.nstr(a(t), 10)} at theta = {mp.nstr(t, 10)};"
          f" alpha(theta -+ 0.01) = {mp.nstr(a(t - mp.mpf('0.01')), 8)}, {mp.nstr(a(t + mp.mpf('0.01')), 8)}")
    print(f"  alpha(1) = {mp.nstr(a(mp.mpf(1)), 8)}, alpha(10) = {mp.nstr(a(mp.mpf(10)), 8)}, rho(theta*) = {mp.nstr(rho(t), 8)}")
# Value used in the text of Remark 8: theta = 2.953 for std::sort.
print("alpha at theta = 2.953 (std::sort):", mp.nstr(alpha(rho_typed)(mp.mpf("2.953")), 10))
