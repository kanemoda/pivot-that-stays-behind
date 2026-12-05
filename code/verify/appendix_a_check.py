# Exact checks for Appendix F (the linear term of the variant), in rational arithmetic; floating point
# only where a value is printed in decimal at the end. No arguments, no randomness.
#
# Sedgewick's recurrence (eq. (6) of Sedgewick 1977) for median-of-three quicksort with cutoff tau:
#   F_N = f_N + sum_{k=1}^{N} (N-k)(k-1)/C(N,3) * (F_{k-1} + F_{N-k})   (N > tau),
#   F_N = given initial values                                         (N <= tau).
# Checked here:
#   (1) sum_{k=1}^{N} (N-k)(k-1)[(k-1)(k-2)/4 + (N-k)(N-k-1)/4] = 3 C(N,5) + 2 C(N,4),  N = 3..200,
#       with the two halves equal and j^2 (j-1) = 6 C(j,3) + 4 C(j,2);
#   (2) fhat_N = N(N-1)/4 - (that sum)/C(N,3) = (N^2+3N-3)/10 = (N+1)(N+2)/10 - 1/2,  N = 5..200;
#   (3) for tau = 16 and N = 17..200, the closed forms of A_N, G_N, E_N (and C_N, b(N)) against the
#       recurrence solved exactly, and Ehat_N = N(N-1)/4 - E_N = G_N/10 - A_N/2;
#   (4) the constants 7307/2205, -35974021/21441420 and -2619292/105 of the closed form of b(n) + n.
# Output: one line per check (OK or FAIL), then ALL EXACT CHECKS PASSED or SOME CHECK FAILED.
from fractions import Fraction as Fr
from math import comb

NMAX = 200
TAU = 16


def solve(toll, init, nmax=NMAX, tau=TAU):
    """Exact solution of the recurrence: F[N] = init(N) for N <= tau, toll(N) + ... for N > tau."""
    F = [Fr(0)] * (nmax + 1)
    for N in range(0, nmax + 1):
        if N <= tau:
            F[N] = Fr(init(N))
        else:
            # sum_k (N-k)(k-1)(F_{k-1} + F_{N-k}) = 2 sum_k (N-k)(k-1) F_{k-1}  (symmetry k -> N+1-k)
            s = sum((N - k) * (k - 1) * F[k - 1] for k in range(1, N + 1))
            F[N] = Fr(toll(N)) + 2 * s / comb(N, 3)
    return F


def H(n):
    return sum((Fr(1, k) for k in range(1, n + 1)), Fr(0))


ok = True

# (1) the sum identity
bad = []
for N in range(3, NMAX + 1):
    half1 = sum(Fr((N - k) * (k - 1) * (k - 1) * (k - 2), 4) for k in range(1, N + 1))
    half2 = sum(Fr((N - k) * (k - 1) * (N - k) * (N - k - 1), 4) for k in range(1, N + 1))
    if half1 != half2 or half1 + half2 != 3 * comb(N, 5) + 2 * comb(N, 4):
        bad.append(N)
jbad = [j for j in range(0, NMAX + 1) if j * j * (j - 1) != 6 * comb(j, 3) + 4 * comb(j, 2)]
print(f"(1) sum identity = 3 C(N,5) + 2 C(N,4), halves equal, N = 3..{NMAX}: "
      f"{'OK' if not bad else 'FAIL at ' + str(bad[:5])};  j^2(j-1) = 6C(j,3)+4C(j,2), j = 0..{NMAX}: "
      f"{'OK' if not jbad else 'FAIL'}")
ok &= not bad and not jbad
S5 = sum(Fr((5 - k) * (k - 1), 1) * (Fr((k - 1) * (k - 2), 4) + Fr((5 - k) * (4 - k), 4)) for k in range(1, 6))
print(f"    at N = 5 the sum is {S5} (3 C(5,5) + 2 C(5,4) = {3 + 2 * 5}; 12 C(5,5) would be 12)")

# (2) the toll of Ehat
bad = []
for N in range(5, NMAX + 1):
    s = sum(Fr((N - k) * (k - 1), 1) * (Fr((k - 1) * (k - 2), 4) + Fr((N - k) * (N - k - 1), 4))
            for k in range(1, N + 1))
    fh = Fr(N * (N - 1), 4) - s / comb(N, 3)
    if not (s / comb(N, 3) == Fr(3 * N * N - 11 * N + 6, 20) and fh == Fr(N * N + 3 * N - 3, 10)
            and fh == Fr((N + 1) * (N + 2), 10) - Fr(1, 2)):
        bad.append(N)
print(f"(2) sum/C(N,3) = (3N^2-11N+6)/20 and fhat_N = (N^2+3N-3)/10 = (N+1)(N+2)/10 - 1/2, "
      f"N = 5..{NMAX}: {'OK' if not bad else 'FAIL at ' + str(bad[:5])}")
ok &= not bad

# (3) closed forms against the recurrence, tau = 16, N = 17..200
t = TAU
A = solve(lambda N: 1, lambda N: 0)
G = solve(lambda N: (N + 1) * (N + 2), lambda N: 0)
E = solve(lambda N: 0, lambda N: Fr(N * (N - 1), 4))
Ehat = solve(lambda N: Fr(N * N + 3 * N - 3, 10), lambda N: 0)
C = solve(lambda N: N + 1, lambda N: 0)
b = solve(lambda N: N + 1 + Fr(8, 3), lambda N: Fr(N * (N - 1), 4))


def A_cf(N): return Fr(12, 7) * Fr(N + 1, t + 2) - 1 + Fr(2, 7) * Fr(comb(t + 1, 6), comb(N, 6))
def G_cf(N): return (Fr(5, 2) * (N + 1) * (N + 2) - Fr(12, 7) * (N + 1) * (t + 3)
                     + 12 * Fr(comb(t + 3, 8), comb(N, 6)))
def E_cf(N): return (Fr(1, 35) * (N + 1) * (6 * t - 17) + Fr(6, 7) * Fr(N + 1, t + 2)
                     - (Fr(6, 5) * comb(t + 3, 8) - Fr(1, 7) * comb(t + 1, 6)) / comb(N, 6))
def C_cf(N): return (Fr(12, 7) * (N + 1) * (H(N + 1) - H(t + 2)) + Fr(37, 49) * (N + 1)
                     + Fr(12, 7) * Fr(comb(t + 2, 7), comb(N, 6)))


K_R = Fr(12, 7) * comb(t + 2, 7) + Fr(8, 3) * Fr(2, 7) * comb(t + 1, 6) \
    - (Fr(6, 5) * comb(t + 3, 8) - Fr(1, 7) * comb(t + 1, 6))          # numerator of the 1/C(N,6) term of b
def b_cf(N): return (Fr(12, 7) * (N + 1) * (H(N + 1) - H(t + 2)) + Fr(7307, 2205) * (N + 1) - Fr(8, 3)
                     + K_R / comb(N, 6))


rng = range(t + 1, NMAX + 1)
for name, seq, cf in (("A_N", A, A_cf), ("G_N", G, G_cf), ("E_N", E, E_cf), ("C_N", C, C_cf), ("b(N)", b, b_cf)):
    bad = [N for N in rng if seq[N] != cf(N)]
    print(f"(3) {name:5s} recurrence == closed form, tau = {t}, N = {t + 1}..{NMAX}: "
          f"{'OK' if not bad else 'FAIL at ' + str(bad[:5])}")
    ok &= not bad
bad = [N for N in range(0, NMAX + 1) if not (Fr(N * (N - 1), 4) - E[N] == Ehat[N] == G[N] / 10 - A[N] / 2)]
print(f"    Ehat_N = N(N-1)/4 - E_N = (recurrence with toll fhat, zero initial values) = G_N/10 - A_N/2, "
      f"N = 0..{NMAX}: {'OK' if not bad else 'FAIL at ' + str(bad[:5])}")
ok &= not bad
bad = [N for N in rng if b[N] != C[N] + Fr(8, 3) * A[N] + E[N]]
print(f"    b(N) = C_N + (8/3) A_N + E_N, N = {t + 1}..{NMAX}: {'OK' if not bad else 'FAIL'}")
ok &= not bad

# constants of the closed form of b
c7307 = Fr(37, 49) + Fr(8, 3) * Fr(12, 7 * (t + 2)) + Fr(6 * t - 17, 35) + Fr(6, 7 * (t + 2))
lin = -Fr(12, 7) * H(t + 2) + c7307 + 1
print(f"    37/49 + (8/3)(12/(7*18)) + 79/35 + 6/(7*18) = {c7307};  -(12/7) H_18 + {c7307} + 1 = {lin}")
print(f"    term of b(n)+n in 1/C(n,6): {K_R} = {float(K_R):.4f};  at n = 10^6 it is "
      f"{float(K_R / comb(10**6, 6)):.3e}")
ok &= c7307 == Fr(7307, 2205) and lin == Fr(-35974021, 21441420) and K_R == Fr(-2619292, 105)

gE = 0.57721566490153286060651209
print(f"    (12/7) gamma_E - 35974021/21441420 = {12 / 7 * gE - 35974021 / 21441420:.8f}")
print("ALL EXACT CHECKS PASSED" if ok else "SOME CHECK FAILED")
