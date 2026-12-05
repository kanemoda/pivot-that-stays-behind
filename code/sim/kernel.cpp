// kernel: exact one-step kernel of libstdc++'s std::__unguarded_partition_pivot, by enumeration (Section 9.1).
// A node of size m holds the values 0..m-1; the maximum M = m-1 is planted at index p, and the other m-1 values
// take every one of their (m-1)! orders. p = -1 is "none": all m! orders of 0..m-1.
// Each order gets one call of the library partition. Recorded: the cut c (left child [0,c), right child [c,m))
// and p' = index of M inside its child (always the right child; the program aborts otherwise).
// kernel.csv: m,p,c,pp,count   (pp = p'; p = -1 means "none"; only outcomes that occur)
// For m <= umax, every outcome also counts the joint relative order of
//   L = the left child's non-front elements (indices 1..c-1), and
//   R = the right child's elements other than M (for p = -1: all right-child elements, outcome key (m,-1,c))
// and the program checks that every joint order, every L order and every R order occurs equally often.
// At the first failing class (smallest m first) it prints it and stops.
// It also counts orders whose left child does not have its maximum at index 0.
//   usage: kernel mmin mmax umax kernel.csv        (4 <= mmin, mmax <= 12; summary and time on stdout)
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <tuple>
#include <vector>
using namespace std;

static const auto LESS = __gnu_cxx::__ops::__iter_less_iter();
static long fact(int k){ long f = 1; for (int i = 2; i <= k; i++) f *= i; return f; }
static long lrank(const int* v, int k){            // Lehmer rank of the relative order of v[0..k-1]
  long r = 0;
  for (int i = 0; i < k; i++){ int s = 0; for (int j = i + 1; j < k; j++) s += v[j] < v[i]; r = r * (k - i) + s; }
  return r;
}

typedef map<tuple<int,int,int,int>, vector<long>> Uni;
static long cnt[13][14][13][13];                    // [m][p+1][c][pp]
static long leftBad = 0;

// all orders of the free values whose first free value is v
static void chunk(int m, int p, int v, Uni* uni){
  int k = p < 0 ? m : m - 1, perm[16], a[16], L[16], R[16];
  perm[0] = v; for (int x = 0, j = 1; x < k; x++) if (x != v) perm[j++] = x;
  long loc[13][13] = {}, bad = 0;
  do {
    for (int pos = 0, j = 0; pos < m; pos++) a[pos] = pos == p ? m - 1 : perm[j++];
    int c = int(std::__unguarded_partition_pivot(a, a + m, LESS) - a);
    int pm = int(find(a, a + m, m - 1) - a);
    if (pm < c){ fprintf(stderr, "max in left child: m=%d p=%d\n", m, p); exit(3); }
    if (*max_element(a, a + c) != a[0]) bad++;
    loc[c][pm - c]++;
    if (uni){
      int nl = 0, nr = 0;
      for (int i = 1; i < c; i++) L[nl++] = a[i];
      for (int i = c; i < m; i++) if (p < 0 || i != pm) R[nr++] = a[i];
      auto key = make_tuple(m, p, c, p < 0 ? -1 : pm - c);
      auto& vec = (*uni)[key];
      if (vec.empty()) vec.assign(fact(nl) * fact(nr), 0);
      vec[lrank(L, nl) * fact(nr) + lrank(R, nr)]++;
    }
  } while (next_permutation(perm + 1, perm + k));
  #pragma omp critical
  { for (int c = 0; c < 13; c++) for (int q = 0; q < 13; q++) cnt[m][p + 1][c][q] += loc[c][q]; leftBad += bad; }
}

static bool equalAll(const vector<long>& v, long& lo, long& hi){
  lo = *min_element(v.begin(), v.end()); hi = *max_element(v.begin(), v.end()); return lo == hi;
}

// returns false at the first non-uniform class of size m
static bool checkUniform(int m, const Uni& uni){
  long nOut = 0, nJoint = 0;
  for (auto& [key, vec] : uni){
    auto [mm, p, c, pp] = key; if (mm != m) continue;
    int nl = c - 1, nr = p < 0 ? m - c : m - c - 1; long fl = fact(nl), fr = fact(nr);
    vector<long> ml(fl, 0), mr(fr, 0);
    for (long i = 0; i < fl; i++) for (long j = 0; j < fr; j++){ ml[i] += vec[i * fr + j]; mr[j] += vec[i * fr + j]; }
    long lo, hi; const char* what = nullptr; const vector<long>* bad = nullptr;
    if (!equalAll(ml, lo, hi)){ what = "left non-front order"; bad = &ml; }
    else if (!equalAll(mr, lo, hi)){ what = p < 0 ? "right order (all elements)" : "right order without max"; bad = &mr; }
    else if (!equalAll(vec, lo, hi)){ what = "joint (left, right) order"; bad = &vec; }
    if (what){
      printf("NON-UNIFORM: m=%d p=%d c=%d p'=%d  %s: %zu classes, counts from %ld to %ld\n  counts:", m, p, c, pp, what, bad->size(), lo, hi);
      for (long x : *bad) printf(" %ld", x);
      printf("\n"); return false;
    }
    nOut++; nJoint += (long)vec.size();
  }
  printf("m=%2d: uniform in all %ld outcome classes (%ld joint order classes; p=-1 keyed by (m,c))\n", m, nOut, nJoint);
  return true;
}

int main(int argc, char** argv){
  if (argc < 5){ fprintf(stderr, "usage: kernel mmin mmax umax kernel.csv\n"); return 1; }
  int mmin = atoi(argv[1]), mmax = atoi(argv[2]), umax = atoi(argv[3]);
  if (mmin < 4 || mmax > 12){ fprintf(stderr, "4 <= m <= 12\n"); return 1; }
  auto t0 = chrono::steady_clock::now();
  for (int m = mmin; m <= min(mmax, umax); m++){             // serial, with the uniformity counts
    Uni uni;
    for (int p = -1; p < m; p++) for (int v = 0; v < (p < 0 ? m : m - 1); v++) chunk(m, p, v, &uni);
    if (!checkUniform(m, uni)){ printf("stopped at the first non-uniform class\n"); return 2; }
  }
  vector<tuple<int,int,int>> tasks;                           // larger m: kernel only, in parallel
  for (int m = max(mmin, umax + 1); m <= mmax; m++) for (int p = -1; p < m; p++)
    for (int v = 0; v < (p < 0 ? m : m - 1); v++) tasks.emplace_back(m, p, v);
  #pragma omp parallel for schedule(dynamic, 1)
  for (long i = 0; i < (long)tasks.size(); i++){ auto [m, p, v] = tasks[i]; chunk(m, p, v, nullptr); }
  FILE* f = fopen(argv[4], "w"); fprintf(f, "m,p,c,pp,count\n");
  for (int m = mmin; m <= mmax; m++){
    long tot[14] = {};
    for (int p = -1; p < m; p++) for (int c = 0; c < 13; c++) for (int q = 0; q < 13; q++) if (cnt[m][p + 1][c][q]){
      fprintf(f, "%d,%d,%d,%d,%ld\n", m, p, c, q, cnt[m][p + 1][c][q]); tot[p + 1] += cnt[m][p + 1][c][q]; }
    for (int p = -1; p < m; p++) if (tot[p + 1] != fact(p < 0 ? m : m - 1)){ fprintf(stderr, "count mismatch m=%d p=%d\n", m, p); return 4; }
  }
  fclose(f);
  printf("orders whose left child does not have its maximum at index 0: %ld\n", leftBad);
  printf("time %.1f s\n", chrono::duration<double>(chrono::steady_clock::now() - t0).count());
  return 0;
}
