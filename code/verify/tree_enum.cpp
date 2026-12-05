// Partition tree of libstdc++'s std::__unguarded_partition_pivot for every order of 0..n-1, n = nmin..nmax
// (4 <= n <= 12; Section 9.1). A node is a subarray of size > 3 (threshold 3, the cutoff of __introselect);
// children [first,cut) and [cut,last) at depth+1, root at depth 0, no depth limit.
// Per order: D = maximum node depth, S = sum of node sizes. Output on stdout: CSV n,maxdepth,sum,count
// (number of orders per cell, nonzero cells only); code/verify/tree_rec.py compares it with the kernel recursion.
//   usage: tree_enum nmin nmax > data/tree_enum.csv      (OpenMP; the paper uses n = 8..12)
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <tuple>
#include <vector>
using namespace std;

static const auto LESS = __gnu_cxx::__ops::__iter_less_iter();
enum { DMAX = 16, SMAX = 128 };
static long hist[13][DMAX][SMAX];

static void tree(int* first, int* last, int depth, int& maxd, int& sum){
  while (last - first > 3){
    if (depth > maxd) maxd = depth;
    sum += int(last - first);
    int* cut = std::__unguarded_partition_pivot(first, last, LESS);
    tree(cut, last, depth + 1, maxd, sum);
    last = cut; ++depth;
  }
}

int main(int argc, char** argv){
  if (argc < 3){ fprintf(stderr, "usage: tree_enum nmin nmax\n"); return 1; }
  int nmin = atoi(argv[1]), nmax = atoi(argv[2]);
  if (nmin < 4 || nmax > 12){ fprintf(stderr, "4 <= n <= 12\n"); return 1; }
  vector<pair<int,int>> tasks;                       // (n, first value): (n-1)! orders each
  for (int n = nmin; n <= nmax; n++) for (int v = 0; v < n; v++) tasks.emplace_back(n, v);
  #pragma omp parallel for schedule(dynamic, 1)
  for (long i = 0; i < (long)tasks.size(); i++){
    auto [n, v] = tasks[i];
    static thread_local long loc[DMAX][SMAX];
    for (auto& r : loc) for (auto& x : r) x = 0;
    int perm[16], a[16];
    perm[0] = v; for (int x = 0, j = 1; x < n; x++) if (x != v) perm[j++] = x;
    do {
      copy(perm, perm + n, a);
      int maxd = -1, sum = 0;
      tree(a, a + n, 0, maxd, sum);
      if (maxd >= DMAX || sum >= SMAX){ fprintf(stderr, "table too small\n"); exit(3); }
      loc[maxd][sum]++;
    } while (next_permutation(perm + 1, perm + n));
    #pragma omp critical
    for (int d = 0; d < DMAX; d++) for (int s = 0; s < SMAX; s++) hist[n][d][s] += loc[d][s];
  }
  printf("n,maxdepth,sum,count\n");
  for (int n = nmin; n <= nmax; n++) for (int d = 0; d < DMAX; d++) for (int s = 0; s < SMAX; s++)
    if (hist[n][d][s]) printf("%d,%d,%d,%ld\n", n, d, s, hist[n][d][s]);
  return 0;
}
