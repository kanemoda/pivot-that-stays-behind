// d1_equal_keys_check: the patched partition step and sort on equal keys (Section 10).
// Exhaustive: for every m = 4..8 and every array of length m over {0, ..., m-1} (all m^m arrays):
//  (1) one step of the patched loop: std::__sp_new::__unguarded_partition_pivot (unchanged libstdc++ master code:
//      __move_median_to_first, then __unguarded_partition; from code/patch/sort_patch_copies.h), then the swap of
//      the pivot from first to cut - 1. Recorded: how often cut - 1 == first (the left part would be empty), the
//      smallest c = cut - first, the partition invariant (no key before the placed pivot is greater than it, no key
//      after it is smaller), and whether any comparison touched a position outside the subarray (the scans are
//      unguarded; checked in every step, also in (2));
//  (2) the patched sort std::__sp_new::__sort (for m <= 16 it runs only the final insertion pass) and a copy of
//      the patched __introsort_loop with threshold 3 instead of 16, so that every subarray of more than 3 keys
//      goes through the step of (1); both outputs are checked against std::sort.
// No randomness. build: g++ -std=c++20 -O2 -Wall -Wextra -o bin/d1_equal_keys_check code/patch/d1_equal_keys_check.cpp
#include "sort_patch_copies.h"
#include <algorithm>
#include <cstdio>
#include <vector>

typedef int K;
// Bounds check, active only inside a partition step: both operands of every comparison must lie in the
// subarray [g_lo, g_hi) being partitioned (the insertion pass and heapsort compare with local temporaries).
static const K* g_lo; static const K* g_hi; static long g_oob; static bool g_check;
struct Cmp { bool operator()(const K& a, const K& b) const {
  if (g_check && (&a < g_lo || &a >= g_hi || &b < g_lo || &b >= g_hi))
    ++g_oob;
  return a < b; } };
typedef std::vector<K>::iterator It;

struct Stats { long steps = 0, branch = 0, bad_inv = 0, min_c = 1L << 40; };

// One step of the patched loop. The case pivot == first (left part empty) is counted; the swap is skipped there.
static It place_pivot(It first, It last, Cmp comp, Stats& st)
{
  g_lo = &*first; g_hi = &*first + (last - first); g_check = true;
  It pivot = std::__sp_new::__unguarded_partition_pivot(first, last, comp);
  g_check = false;
  ++st.steps; st.min_c = std::min<long>(st.min_c, pivot - first);
  --pivot;
  if (pivot == first) ++st.branch;            // left part empty
  if (pivot != first)
    std::iter_swap(first, pivot);
  for (It x = first; x < pivot; ++x) if (*pivot < *x) ++st.bad_inv;
  for (It x = pivot + 1; x < last; ++x) if (*x < *pivot) ++st.bad_inv;
  return pivot;
}

// The patched __introsort_loop with int(_S_threshold) replaced by thr.
static void loop(It first, It last, long depth_limit, Cmp comp, long thr, Stats& st)
{
  while (last - first > thr)
    {
      if (depth_limit == 0)
        { std::__sp_new::__partial_sort(first, last, last, comp); return; }
      --depth_limit;
      It pivot = place_pivot(first, last, comp, st);
      It after_pivot = pivot; ++after_pivot;
      loop(after_pivot, last, depth_limit, comp, thr, st);
      last = pivot;
    }
}

int main()
{
  std::printf("d1_equal_keys_check (exhaustive, no seed)\n");
  std::printf("%2s %10s | %-44s | %-38s | %s\n", "m", "arrays", "one step: branch / min c / bad inv / oob",
              "sort, threshold 3: steps / branch / bad", "std::__sp_new::__sort: unsorted");
  long tot_arrays = 0, tot_branch = 0, tot_bad = 0;
  for (int m = 4; m <= 8; ++m)
    {
      long N = 1; for (int i = 0; i < m; ++i) N *= m;
      std::vector<K> a(m), b, ref;
      Stats one, srt; long unsorted_full = 0, unsorted_thr = 0, oob_one = 0, oob_sort = 0;
      for (long code = 0; code < N; ++code)
        {
          long c = code; for (int i = 0; i < m; ++i) { a[i] = K(c % m); c /= m; }
          ref = a; std::sort(ref.begin(), ref.end());
          // (1) one step
          b = a; g_oob = 0;
          place_pivot(b.begin(), b.end(), Cmp(), one);
          oob_one += g_oob;
          // (2a) full patched sort, unchanged code
          b = a; g_oob = 0;
          std::__sp_new::__sort(b.begin(), b.end(), Cmp());
          if (b != ref) ++unsorted_full;
          oob_sort += g_oob;
          // (2b) patched loop with threshold 3, then the unchanged final insertion pass
          b = a; g_oob = 0;
          loop(b.begin(), b.end(), std::__lg(long(m)) * 2, Cmp(), 3, srt);
          std::__sp_new::__final_insertion_sort(b.begin(), b.end(), Cmp());
          if (b != ref) ++unsorted_thr;
          oob_sort += g_oob;
        }
      std::printf("%2d %10ld | %10ld %6ld %10ld %10ld          | %10ld %10ld %10ld        | %ld (oob in the steps of (2b): %ld)\n",
                  m, N, one.branch, one.min_c, one.bad_inv, oob_one, srt.steps, srt.branch,
                  srt.bad_inv + unsorted_thr, unsorted_full, oob_sort);
      tot_arrays += N; tot_branch += one.branch + srt.branch;
      tot_bad += one.bad_inv + oob_one + srt.bad_inv + unsorted_thr + unsorted_full + oob_sort;
    }
  std::printf("TOTAL arrays %ld, branch condition held %ld times, failures %ld\n", tot_arrays, tot_branch, tot_bad);
  return 0;
}
