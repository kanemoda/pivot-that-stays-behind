// Check of R. Sedgewick, "The analysis of Quicksort programs", Acta Inf. 7 (1977), Sec. 3.2, against the
// exact recurrences in quad precision, and of the linear term of the variant of code/sim/rec.cpp (Appendix F).
// Build: g++ -O2 -o sedgewick_check sedgewick_check.cpp -lquadmath ; run: ./sedgewick_check 1000000
// Argument: Nmax (default 10^6). Output on stdout: Table 1 (recurrences vs closed forms at selected N),
// Table 2 (variant, total/N - (12/7) ln N), and the values at N = Nmax.
//
// All recurrences have the median-of-three split of Sedgewick's eq. (6) and rec.cpp:
//   F_N = f_N + sum_k (N-k)(k-1)/C(N,3) (F_{k-1}+F_{N-k})            (N > M)
//   <=>  C(N,3) F_N = C(N,3) f_N + 2 sum_{0<=k<N} (N-1-k) k F_k,       F_N = leaf(N) (N <= M).
// Sequences (M = 16):
//   Cp : f_N = N+1, leaves 0             (N+1 comparisons per stage, as in Sedgewick's model)
//   Cm : f_N = N-1, leaves 0             (compared with his printed C_N)
//   A  : f_N = 1,   leaves 0             (partitioning stages)
//   E  : f_N = 0,   leaves k(k-1)/4      (inversions inside the leaves)
//   V  : f_N = N+1+8/3, leaves k(k-1)/4  (b(N) of Appendix F, the rec.cpp variant; total comparisons = V_N + N)
#include <quadmath.h>
#include <cstdio>
#include <cstdlib>
typedef __float128 Q;
static const char* s(Q x, int d = 12) { static char b[8][64]; static int i = 0; i = (i + 1) & 7;
  quadmath_snprintf(b[i], 64, "%.*Qf", d, x); return b[i]; }
static const char* e(Q x) { static char b[8][64]; static int i = 0; i = (i + 1) & 7;
  quadmath_snprintf(b[i], 64, "%.3Qe", x); return b[i]; }
struct Seq { Q S0 = 0, S1 = 0, F = 0;
  void step(long N, long M, Q toll, Q leaf) {
    if (N <= M) F = leaf;
    else { Q c3 = (Q)N * (N - 1) * (N - 2) / 6; F = toll + 2 * ((Q)(N - 1) * S0 - S1) / c3; }
    S0 += (Q)N * F; S1 += (Q)N * N * F; } };
static Q binom(long n, long k) { Q r = 1; for (long i = 1; i <= k; i++) r = r * (n - k + i) / i; return r; }

int main(int argc, char** argv) {
  long Nmax = argc > 1 ? atol(argv[1]) : 1000000; const long M = 16;
  Seq Cp, Cm, A, E, V; Q H = 0, HM2 = 0;            // H = H_{N+1}, HM2 = H_{M+2}
  for (long k = 1; k <= M + 2; k++) HM2 += (Q)1 / k;
  H = 1;                                             // H_1, before N = 0
  long marks[] = {17, 18, 20, 25, 30, 50, 100, 1000, 3162, 10000, 31623, 100000, 316230, 1000000};
  int mi = 0;
  printf("M = %ld, H_{M+2} = %s\n\n", M, s(HM2, 30));
  printf("Table 1. Sedgewick's model (f_N = N+1, cutoff M, no insertion pass) vs the closed forms\n");
  printf("  C_N(9) = (12/7)(N+1)(H_{N+1}-H_{M+2}) + (37/49)(N+1): his eq. (9) with f_N = N+1\n");
  printf("  Cm = recurrence with f_N = N-1; 'printed' = C_N, A_N, E_N as printed in Sec. 3.2\n");
  printf("%8s %22s %22s %11s %16s %11s %11s %11s %13s\n", "N", "C_N recurrence", "C_N(9)",
         "rec-C_N(9)", "rec - printed", "Cm-printed", "A-printedA", "E-printedE", "(Cm-pr)C(N,6)");
  Q lastV = 0, lastT = 0; char tab2[4096]; int t2 = 0;
  t2 += snprintf(tab2 + t2, sizeof tab2 - t2, "\nTable 2. rec.cpp variant: total/N - (12/7) ln N (rec.cpp's column 'var-k' ln n')\n%8s %20s %20s\n",
                 "N", "recurrence", "closed form");
  for (long N = 0; N <= Nmax; N++) {
    if (N >= 1) H += (Q)1 / (N + 1);
    Q leafInv = (Q)N * (N - 1) / 4;
    Cp.step(N, M, (Q)N + 1, 0); Cm.step(N, M, (Q)N - 1, 0); A.step(N, M, 1, 0);
    E.step(N, M, 0, leafInv); V.step(N, M, (Q)N + 1 + (Q)8 / 3, leafInv);
    if (mi < (int)(sizeof marks / sizeof *marks) && N == marks[mi]) {
      mi++;
      Q n1 = (Q)N + 1;
      Q Cpr = (Q)12 / 7 * n1 * (H - HM2) + (Q)37 / 49 * n1 - (Q)24 / 7 * n1 / (M + 2) + 2;  // printed C_N
      Q Apr = (Q)12 / 7 * n1 / (M + 2) - 1;                                              // printed A_N
      Q Epr = n1 * (6 * M - 17) / 35 + (Q)6 / 7 * n1 / (M + 2);                          // printed E_N
      Q C9 = (Q)12 / 7 * n1 * (H - HM2) + (Q)37 / 49 * n1;                                 // (9), f_N = N+1
      printf("%8ld %22s %22s %11s %16s %11s %11s %11s %13s\n", N, s(Cp.F, 9), s(C9, 9),
             e(Cp.F - C9), s(Cp.F - Cpr, 9), e(Cm.F - Cpr), e(A.F - Apr), e(E.F - Epr),
             N <= 100 ? s((Cm.F - Cpr) * binom(N, 6), 6) : "-");
      if (N >= 1000) {
        Q T = (Q)12 / 7 * n1 * (H - HM2) + (Q)37 / 49 * n1 + (Q)8 / 3 * Apr + Epr + N, L = (Q)12 / 7 * logq((Q)N);
        t2 += snprintf(tab2 + t2, sizeof tab2 - t2, "%8ld %20s %20s\n", N, s((V.F + N) / N - L, 12), s(T / N - L, 12));
      }
    }
    if (N == Nmax) {
      Q n1 = (Q)N + 1;
      Q Cder = (Q)12 / 7 * n1 * (H - HM2) + (Q)37 / 49 * n1;                              // f_N = N+1
      Q Apr = (Q)12 / 7 * n1 / (M + 2) - 1, Epr = n1 * (6 * M - 17) / 35 + (Q)6 / 7 * n1 / (M + 2);
      lastV = V.F + N; lastT = Cder + (Q)8 / 3 * Apr + Epr + N;
      fputs(tab2, stdout);
      printf("\nAt N = %ld:\n  Cp -(12/7)(N+1)(H_{N+1}-H_{M+2}) - (37/49)(N+1)         = %s\n", N, e(Cp.F - Cder));
      printf("  V - (Cp + (8/3) A + E)   [superposition]                    = %s\n", e(V.F - (Cp.F + (Q)8 / 3 * A.F + E.F)));
      printf("  total (V_N + N), recurrence                                 = %s\n", s(lastV, 12));
      printf("  total, closed form Cder + (8/3)A + E + N                    = %s\n", s(lastT, 12));
      printf("  difference                                                  = %s\n", e(lastV - lastT));
      // Euler's constant from H_N (Euler-Maclaurin, error ~ 1/(252 N^6))
      Q n = N, Hn = H - (Q)1 / (N + 1);
      Q g = Hn - logq(n) - 1 / (2 * n) + 1 / (12 * n * n) - 1 / (120 * n * n * n * n);
      Q K = (Q)12 / 7 * (g - HM2) + (Q)37 / 49 + (Q)38 / 7 / (M + 2) + (Q)(6 * M - 17) / 35 + 1;
      printf("  gamma (from H_N)                                            = %s\n", s(g, 25));
      printf("  K = (12/7)(gamma - H_{M+2}) + 37/49 + (38/7)/(M+2) + (6M-17)/35 + 1 = %s\n", s(K, 15));
      printf("  total/N - (12/7) ln N  (the column rec.cpp prints)          = %s\n", s(lastV / n - (Q)12 / 7 * logq(n), 15));
      printf("  same from the closed form                                   = %s\n", s(lastT / n - (Q)12 / 7 * logq(n), 15));
      printf("  K + (12/7) ln N / N                                         = %s\n", s(K + (Q)12 / 7 * logq(n) / n, 15));
      Q Kpr = (Q)12 / 7 * (g - HM2) + (Q)37 / 49 - (Q)24 / 7 / (M + 2) + (Q)8 / 3 * (Q)12 / 7 / (M + 2)
              + (Q)(6 * M - 17) / 35 + (Q)6 / 7 / (M + 2) + 1;
      printf("  same constant with the printed C_N (N-1 per stage) for Cp  = %s\n", s(Kpr, 15));
      printf("  sum of sizes (f_N = N = Cp - A): (12/7)(gamma - H_{M+2}) + 37/49 - (12/7)/(M+2) = %s\n",
             s((Q)12 / 7 * (g - HM2) + (Q)37 / 49 - (Q)12 / 7 / (M + 2), 15));
    }
  }
}
