// rec_v2: the recurrences of code/sim/rec.cpp, evaluated in O(n) with less memory (prefix sums only, long
// double), and with the cost split into components so that each can be compared with a measurement
// (leafstat_v2). Gives Table 4's model and recurrence values at n = 10^7 (Appendix H). No randomness.
//
// The recurrences (as in rec.cpp). Types: F (maximum at index 0), E (maximum at the last index), I (maximum inside,
// treated as never sampled), Z (the root and its chain of right children, uniformly random). For a node of
// size m > 16 with split value c (left child c keys, right child m - c keys):
//   Z: c ~ (c-1)(m-c)/C(m,3), 2 <= c <= m-1;   left F, right Z;   toll (m+1) + 8/3
//   F: c ~ (c-1)(m-1-c)/C(m-1,3), 2 <= c <= m-2; left F, right E or I with probability 1/2 each; toll (m+1) + 8/3
//   I: c as for F;                               left F, right I;   toll (m+1) + 8/3
//   E: c ~ (c-1)/C(m-1,2), 2 <= c <= m-1;        left F, right E;   toll (m+1) + 2
// A(m,T) = toll + E[A(c,F) + A(m-c,T')]; leaves (m <= 16) cost their expected inversions
//   F: (m-1) + (m-1)(m-2)/4,  E: (m-1)(m-2)/4,  Z: m(m-1)/4,  I: (m-1)(m-2)/4 + (m-1) - mu_I(m)
// where mu_I(m) is the expected index of the maximum of a type-I leaf. rec.cpp uses m(m-1)/4 for type I,
// that is mu_I(m) = (m-1)/2. The expected number of comparisons is A(n,Z) + n: the final insertion pass costs
// one comparison per key plus the inversions; its O(1) term e (-121 <= e <= 14) is not included.
// Variant (pivot in its final place): b(m) = (m+1) + 8/3 + sum_c (c-1)(m-c)/C(m,3) (b(c-1) + b(m-c)),
// leaves m(m-1)/4; expected comparisons b(n) + n.
//
// usage: ./rec_v2 n [mu_file]
//   mu_file (optional): 16 lines "s mu" giving a measured mu_I(s), s = 1..16 (output of leafstat_v2).
// Output, at n = 10^3, 3.16*10^3, ..., up to n: comparisons per key and minus (30/17) ln n, resp. (12/7) ln n,
// for the model as in rec.cpp, for the model with mu_I(s) = (s-2)/2 (maximum uniform on 0..s-2), and with the
// measured mu_I(s) if given; and per key: partition steps, sum of (m+1) over steps, S1 comparisons, leaf
// inversions by type, number of leaves by type.
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <vector>
#include <functional>
typedef long double R;
static const long T = 16;
struct Pre { std::vector<R> s0, s1, s2;
  explicit Pre(long n) : s0(n + 2, 0), s1(n + 2, 0), s2(n + 2, 0) {}
  void set(long r, R f) { s0[r] = s0[r-1] + f; s1[r] = s1[r-1] + r * f; s2[r] = s2[r-1] + (R)r * r * f; }
  R S0(long a, long b) const { return b < a ? 0 : s0[b] - s0[a-1]; }
  R S1(long a, long b) const { return b < a ? 0 : s1[b] - s1[a-1]; }
  R S2(long a, long b) const { return b < a ? 0 : s2[b] - s2[a-1]; } };
enum { TF = 0, TE = 1, TI = 2, TZ = 3 };
typedef std::function<R(int, long)> Fn;   // (type, m) -> toll or leaf value

static std::vector<long> checkpoints(long n) {
  std::vector<long> q; for (long m = 1000; m <= n; m *= 10) for (long x : {m, (long)(m * 3.1623)}) if (x <= n) q.push_back(x);
  return q; }

// Model: A(q, Z) at the checkpoints q.
static std::vector<R> model(long n, Fn toll, Fn leaf) {
  Pre F(n), E(n), I(n), Z(n); std::vector<long> qs = checkpoints(n); std::vector<R> out; size_t k = 0;
  for (long m = 1; m <= n; m++) {
    R aF, aE, aI, aZ;
    if (m <= T) { aF = leaf(TF, m); aE = leaf(TE, m); aI = leaf(TI, m); aZ = leaf(TZ, m); }
    else {
      R c3m = (R)m * (m-1) * (m-2) / 6, c3 = (R)(m-1) * (m-2) * (m-3) / 6, c2 = (R)(m-1) * (m-2) / 2;
      auto leftA  = [&](const Pre& P) { return -P.S2(2, m-1) + (m+1) * P.S1(2, m-1) - m * P.S0(2, m-1); };
      auto rightA = [&](const Pre& P) { return (m-1) * P.S1(1, m-2) - P.S2(1, m-2); };
      auto leftB  = [&](const Pre& P) { return -P.S2(2, m-2) + m * P.S1(2, m-2) - (m-1) * P.S0(2, m-2); };
      auto rightB = leftB;
      auto leftC  = [&](const Pre& P) { return P.S1(2, m-1) - P.S0(2, m-1); };
      auto rightC = [&](const Pre& P) { return (m-1) * P.S0(1, m-2) - P.S1(1, m-2); };
      aZ = toll(TZ, m) + (leftA(F) + rightA(Z)) / c3m;
      aF = toll(TF, m) + (leftB(F) + (rightB(E) + rightB(I)) / 2) / c3;
      aI = toll(TI, m) + (leftB(F) + rightB(I)) / c3;
      aE = toll(TE, m) + (leftC(F) + rightC(E)) / c2;
    }
    F.set(m, aF); E.set(m, aE); I.set(m, aI); Z.set(m, aZ);
    if (k < qs.size() && qs[k] == m) { out.push_back(aZ); k++; }
  }
  return out; }

// Variant: b(q) at the checkpoints q.
static std::vector<R> variant(long n, std::function<R(long)> toll, std::function<R(long)> leaf) {
  Pre B(n); std::vector<long> qs = checkpoints(n); std::vector<R> out; size_t k = 0;
  for (long m = 1; m <= n; m++) {
    R b;
    if (m <= T) b = leaf(m);
    else { R c3m = (R)m * (m-1) * (m-2) / 6; R w = (m-1) * B.S1(1, m-2) - B.S2(1, m-2); b = toll(m) + 2 * w / c3m; }
    B.set(m, b);
    if (k < qs.size() && qs[k] == m) { out.push_back(b); k++; }
  }
  return out; }

int main(int argc, char** argv) {
  if (argc < 2) { fprintf(stderr, "usage: rec_v2 n [mu_file]\n"); return 1; }
  long n = atol(argv[1]);
  R muM[T + 1]; bool haveM = false;
  if (argc > 2) { FILE* f = fopen(argv[2], "r"); if (!f) { fprintf(stderr, "cannot open %s\n", argv[2]); return 1; }
    int s; double mu; int cnt = 0; char line[256];
    while (fgets(line, sizeof line, f)) { if (line[0] == '#') continue; if (sscanf(line, "%d %lf", &s, &mu) == 2 && s >= 1 && s <= T) { muM[s] = mu; cnt++; } }
    fclose(f); haveM = cnt == T; if (!haveM) { fprintf(stderr, "mu_file needs 16 values\n"); return 1; } }
  std::vector<long> qs = checkpoints(n);
  auto inv = [](int t, long m, R muI) -> R {
    switch (t) { case TF: return (m-1) + (R)(m-1) * (m-2) / 4; case TE: return (R)(m-1) * (m-2) / 4;
                 case TI: return (R)(m-1) * (m-2) / 4 + (m-1) - muI; default: return (R)m * (m-1) / 4; } };
  Fn tollCmp = [](int t, long m) -> R { return (m + 1) + (t == TE ? (R)2 : (R)8 / 3); };
  Fn zero = [](int, long) -> R { return 0; };
  // comparisons: rec.cpp (mu = (m-1)/2), uniform on 0..m-2 (mu = (m-2)/2), measured
  std::vector<R> cmpRec = model(n, tollCmp, [&](int t, long m) { return inv(t, m, (R)(m-1) / 2); });
  std::vector<R> cmpU   = model(n, tollCmp, [&](int t, long m) { return inv(t, m, (R)(m-2) / 2); });
  std::vector<R> cmpM;  if (haveM) cmpM = model(n, tollCmp, [&](int t, long m) { return inv(t, m, muM[m]); });
  // components of the model (rec.cpp's leaves)
  std::vector<R> steps = model(n, [](int, long) -> R { return 1; }, zero);
  std::vector<R> s2    = model(n, [](int, long m) -> R { return m + 1; }, zero);
  std::vector<R> s1    = model(n, [](int t, long) -> R { return t == TE ? (R)2 : (R)8 / 3; }, zero);
  std::vector<R> invT[4], cntT[4];
  for (int ty = 0; ty < 4; ty++) {
    invT[ty] = model(n, zero, [&](int t, long m) { return t == ty ? inv(t, m, (R)(m-1) / 2) : (R)0; });
    cntT[ty] = model(n, zero, [&](int t, long) { return t == ty ? (R)1 : (R)0; });
  }
  // variant
  std::vector<R> vCmp   = variant(n, [](long m) -> R { return (m + 1) + (R)8 / 3; }, [](long m) -> R { return (R)m * (m-1) / 4; });
  std::vector<R> vSteps = variant(n, [](long) -> R { return 1; }, [](long) -> R { return 0; });
  std::vector<R> vS2    = variant(n, [](long m) -> R { return m + 1; }, [](long) -> R { return 0; });
  std::vector<R> vInv   = variant(n, [](long) -> R { return 0; }, [](long m) -> R { return (R)m * (m-1) / 4; });

  printf("rec_v2 (no randomness): expected comparisons per key, final insertion pass counted as n + inversions (e omitted)\n");
  printf("%10s | %12s %10s | %12s %10s | %12s %10s | %12s %10s\n", "n", "model(rec)", "-k ln n", "model,unif", "-k ln n",
         "model,meas", "-k ln n", "variant", "-k' ln n");
  for (size_t i = 0; i < qs.size(); i++) { long q = qs[i]; R ln = logl((R)q);
    R a = (cmpRec[i] + q) / q, u = (cmpU[i] + q) / q, v = (vCmp[i] + q) / q;
    printf("%10ld | %12.5Lf %10.5Lf | %12.5Lf %10.5Lf | ", q, a, a - (R)30/17 * ln, u, u - (R)30/17 * ln);
    if (haveM) { R mm = (cmpM[i] + q) / q; printf("%12.5Lf %10.5Lf | ", mm, mm - (R)30/17 * ln); } else printf("%12s %10s | ", "-", "-");
    printf("%12.5Lf %10.5Lf\n", v, v - (R)12/7 * ln); }
  printf("\nper key: model (types F, E, I, Z = root chain) and variant\n");
  printf("%10s | %8s %9s %8s | %8s %8s %8s %8s %8s | %8s %8s %8s %8s | %8s %9s %8s %8s\n", "n", "steps", "sum(m+1)", "S1",
         "invF", "invE", "invI", "invZ", "inv", "leavesF", "leavesE", "leavesI", "leavesZ", "v.steps", "v.sum(m+1)", "v.S1", "v.inv");
  for (size_t i = 0; i < qs.size(); i++) { long q = qs[i];
    printf("%10ld | %8.5Lf %9.5Lf %8.5Lf | %8.5Lf %8.5Lf %8.5Lf %8.5Lf %8.5Lf | %8.5Lf %8.5Lf %8.5Lf %8.5Lf | %8.5Lf %9.5Lf %8.5Lf %8.5Lf\n",
           q, steps[i] / q, s2[i] / q, s1[i] / q, invT[0][i] / q, invT[1][i] / q, invT[2][i] / q, invT[3][i] / q,
           (invT[0][i] + invT[1][i] + invT[2][i] + invT[3][i]) / q, cntT[0][i] / q, cntT[1][i] / q, cntT[2][i] / q, cntT[3][i] / q,
           vSteps[i] / q, vS2[i] / q, (vCmp[i] - vS2[i] - vInv[i]) / q, vInv[i] / q); }
  return 0; }
