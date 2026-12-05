// realsort_v2: realsort.cpp with per-input seeding and standard errors (Table 3). Same codes, input
// classes and counts as code/sim/realsort.cpp; random input r (0-based) is std::iota(0..n-1) shuffled by
// std::shuffle with std::mt19937_64 seeded with unit_seed(BASE_SEED, n*2^32 + r), unit_seed(b, i) = output
// number i+1 of splitmix64 started at b. stdout: the base seed on the first line, then per input class and
// code the mean and its standard error (over the inputs) of cmp/n and of the largest depth, total comparisons,
// and inputs that reached the heapsort fallback. The per-input values of the random inputs
// (code,input,cmp,max_depth,fallback) go to the CSV file given as third argument.
// Usage: ./realsort_v2 n reps per_input.csv
#include <cstdio>
#include <cstdint>
#include <cstdlib>
#include <vector>
#include <algorithm>
#include <numeric>
#include <random>
#include <cmath>
#define main hist_main
#include "hist.cpp"
#undef main
#include "realsort_copies.h"

static long g_L;   // 2*floor(log2 n), the depth limit std::sort starts with
// Called by the line probe_depth(__depth_limit) that make_realsort.py adds at the top of every
// __introsort_loop iteration (subarray size > 16). Limit 0: the heapsort fallback runs. Otherwise
// a partition at depth L - limit, the depth hist.cpp records (root 0; the loop's left part and
// the recursive right part are depth + 1).
void probe_depth(long lim) { if (lim == 0) g_fb = true; else if (g_L - lim > g_max) g_max = (int)(g_L - lim); }

static const char* NAME[] = {"real gcc 4.4.7", "hist A", "real gcc 4.5.0", "real gcc 4.8.1", "hist B",
                             "real gcc 4.8.2", "hist C", "real gcc 4.8.3", "real gcc 4.9.0",
                             "real gcc 13.3.0", "hist D", "installed std::sort"};
enum { K = 12 };
static void run(int k, std::vector<T>& b) {
  T* f = b.data(); T* l = f + b.size();
  switch (k) {
    case 0: gcc_4_4_7::sort(f, l, Cnt()); break;
    case 1: mysort(b, 0); break;
    case 2: gcc_4_5_0::sort(f, l, Cnt()); break;
    case 3: gcc_4_8_1::sort(f, l, Cnt()); break;
    case 4: mysort(b, 1); break;
    case 5: gcc_4_8_2::sort(f, l, Cnt()); break;
    case 6: mysort(b, 2); break;
    case 7: gcc_4_8_3::sort(f, l, Cnt()); break;
    case 8: gcc_4_9_0::sort(f, l, Cnt()); break;
    case 9: gcc_13_3_0::sort(f, l, Cnt()); break;
    case 10: mysort(b, 3); break;
    case 11: std::sort(b.begin(), b.end(), Cnt()); break;   // g++ 13 header, no depth probe
  }
}

static const uint64_t BASE_SEED = 202612048ULL;
static inline uint64_t mix64(uint64_t z){ z=(z^(z>>30))*0xBF58476D1CE4E5B9ULL; z=(z^(z>>27))*0x94D049BB133111EBULL; return z^(z>>31); }
static inline uint64_t unit_seed(uint64_t base,uint64_t index){ return mix64(base+(index+1)*0x9E3779B97F4A7C15ULL); }

int main(int argc, char** argv) {
  if (argc < 4) { printf("usage: realsort_v2 n reps per_input.csv\n"); return 1; }
  long n = atol(argv[1]); int reps = atoi(argv[2]); std::mt19937_64 g;
  FILE* csv = fopen(argv[3], "w"); if (!csv) { printf("cannot open %s\n", argv[3]); return 1; }
  fprintf(csv, "# realsort_v2 base_seed=%llu n=%ld\ncode,input,cmp,max_depth,fallback\n", (unsigned long long)BASE_SEED, n);
  g_L = 2 * (63 - __builtin_clzl((unsigned long)n));
  printf("realsort_v2 base_seed=%llu\n", (unsigned long long)BASE_SEED);
  printf("n=%ld limit=%ld random inputs=%d (input r: mt19937_64 seeded unit_seed(base, n*2^32+r), std::shuffle)\n", n, g_L, reps);
  const char* pn[] = {"ascending", "descending", "random"};
  for (int p = 0; p < 3; p++) {
    int R = p == 2 ? reps : 1; long tot[K] = {0}; double c[K] = {0}, c2[K] = {0}, d[K] = {0}, d2[K] = {0}; int fb[K] = {0};
    for (int r = 0; r < R; r++) {
      std::vector<T> a(n); std::iota(a.begin(), a.end(), 0);
      if (p == 1) std::reverse(a.begin(), a.end());
      if (p == 2) { g.seed(unit_seed(BASE_SEED, ((uint64_t)n << 32) | (uint64_t)r)); std::shuffle(a.begin(), a.end(), g); }
      for (int k = 0; k < K; k++) {
        std::vector<T> b = a; g_cmp = 0; g_max = 0; g_fb = false; run(k, b);
        if (!std::is_sorted(b.begin(), b.end())) { printf("NOT SORTED: %s\n", NAME[k]); return 1; }
        double x = (double)g_cmp / n;
        tot[k] += g_cmp; c[k] += x; c2[k] += x * x; d[k] += g_max; d2[k] += (double)g_max * g_max; fb[k] += g_fb;
        if (p == 2) fprintf(csv, "%s,%d,%ld,%d,%d\n", NAME[k], r, (long)g_cmp, g_max, (int)g_fb);
      }
    }
    printf("%s\n   %-20s %7s %8s %16s %10s %8s %9s\n", pn[p], "code", "cmp/n", "se", "total cmp", "max depth", "se", "fallback");
    for (int k = 0; k < K; k++) {
      double mc = c[k] / R, md = d[k] / R;
      double sc = R > 1 ? sqrt(std::max(0.0, c2[k] / R - mc * mc) / (R - 1)) : 0, sd = R > 1 ? sqrt(std::max(0.0, d2[k] / R - md * md) / (R - 1)) : 0;
      if (k == 11) printf("   %-20s %7.3f %8.3f %16ld %10s %8s %9s\n", NAME[k], mc, sc, tot[k], "-", "-", "-");
      else printf("   %-20s %7.3f %8.3f %16ld %10.2f %8.2f %6d/%d\n", NAME[k], mc, sc, tot[k], md, sd, fb[k], R);
    }
  }
  fclose(csv);
}
