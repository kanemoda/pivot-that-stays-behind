// Test of patch/introsort-pivot.diff (pivot moved to its final place) on libstdc++ master's
// std::sort, std::nth_element, ranges::sort and ranges::nth_element, using the verbatim copies in
// sort_patch_copies.h (namespace __sp_orig = master, __sp_new = master + the patch).
//   g++ -std=c++20 -O2 -Wall -Wextra sort_patch_test.cpp -o sort_patch_test
//   g++ -std=c++20 -O1 -D_GLIBCXX_DEBUG sort_patch_test.cpp -o sort_patch_test_dbg
//   ./sort_patch_test check | count | time
#include "sort_patch_copies.h"
#include <algorithm>
#include <bit>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <functional>
#include <random>
#include <vector>

struct E { uint32_t k, id; };
static long g_cmp;
struct Cmp { bool operator()(const E& a, const E& b) const { ++g_cmp; return a.k < b.k; } };
typedef std::vector<E>::iterator It;

// The drivers repeat the bodies of master's std::sort, std::nth_element,
// ranges::sort and ranges::nth_element (identity projection).
namespace o = std::__sp_orig;  namespace n = std::__sp_new;
namespace ro = std::ranges::__sp_orig;  namespace rn = std::ranges::__sp_new;
template<class I, class C> void sort_o(I f, I l, C c) { o::__sort(f, l, c); }
template<class I, class C> void sort_n(I f, I l, C c) { n::__sort(f, l, c); }
template<class I, class C> void rsort_o(I f, I l, C c)
{ if (f != l) { unsigned d = (std::bit_width(size_t(l - f)) - 1) * 2;
    ro::__introsort_loop(f, l, d, c); ro::__final_insertion_sort(f, l, c); } }
template<class I, class C> void rsort_n(I f, I l, C c)
{ if (f != l) { unsigned d = (std::bit_width(size_t(l - f)) - 1) * 2;
    rn::__introsort_loop(f, l, d, c); rn::__final_insertion_sort(f, l, c); } }
template<class I, class C> void sys_sort(I f, I l, C c) { std::sort(f, l, c); }
template<class I, class C> void nth_o(I f, I m, I l, C c)
{ if (f != l && m != l) o::__introselect(f, m, l, std::__lg(l - f) * 2, c); }
template<class I, class C> void nth_n(I f, I m, I l, C c)
{ if (f != l && m != l) n::__introselect(f, m, l, std::__lg(l - f) * 2, c); }
template<class I, class C> void rnth_o(I f, I m, I l, C c)
{ if (f != l && m != l) ro::__introselect(f, m, l, std::ptrdiff_t(std::bit_width(size_t(l - f)) * 2), c); }
template<class I, class C> void rnth_n(I f, I m, I l, C c)
{ if (f != l && m != l) rn::__introselect(f, m, l, std::ptrdiff_t(std::bit_width(size_t(l - f)) * 2), c); }

typedef void (*SortFn)(It, It, Cmp);
typedef void (*NthFn)(It, It, It, Cmp);
static const SortFn SORTS[] = { sys_sort<It, Cmp>, sort_o<It, Cmp>, sort_n<It, Cmp>,
                                rsort_o<It, Cmp>, rsort_n<It, Cmp> };
static const char* SNAME[] = { "system std::sort", "std::sort before", "std::sort after",
                               "ranges::sort before", "ranges::sort after" };
static const NthFn NTHS[] = { nth_o<It, Cmp>, nth_n<It, Cmp>, rnth_o<It, Cmp>, rnth_n<It, Cmp> };

enum { RANDOM, ASC, DESC, EQUAL, SIXTEEN, ORGAN, SORTED1, NPAT };
static const char* PNAME[] = { "random", "ascending", "descending", "all equal",
                               "16 values", "organ pipe", "sorted+1" };
static bool random_pattern(int p) { return p == RANDOM || p == SIXTEEN || p == SORTED1; }

static std::vector<E> gen(int p, size_t len, std::mt19937_64& g)
{
  std::vector<E> v(len);
  for (size_t i = 0; i < len; ++i)
    {
      uint32_t k = 0;
      switch (p)
        {
        case RANDOM:  k = uint32_t(g()); break;
        case ASC:     k = uint32_t(i); break;
        case DESC:    k = uint32_t(len - i); break;
        case EQUAL:   k = 7; break;
        case SIXTEEN: k = uint32_t(g() % 16); break;
        case ORGAN:   k = uint32_t(i < len / 2 ? i : len - 1 - i); break;
        case SORTED1: k = uint32_t(i + 1 < len ? i : g() % len); break;
        }
      v[i] = E{ k, uint32_t(i) };
    }
  return v;
}

static long g_checks, g_fail;
static void fail(const char* what, const char* algo, size_t len)
{ if (++g_fail <= 20) std::printf("FAIL %s: %s, n=%zu\n", what, algo, len); }

static bool is_perm(const std::vector<E>& v)
{
  std::vector<char> seen(v.size(), 0);
  for (const E& e : v) { if (e.id >= v.size() || seen[e.id]) return false; seen[e.id] = 1; }
  return true;
}

// Each sort must give the keys of std::stable_sort and keep every element once.
static void check_input(const std::vector<E>& in, const std::vector<E>& ref, bool nth,
                        std::mt19937_64& g)
{
  for (int a = 0; a < 5; ++a)
    {
      std::vector<E> v = in;
      SORTS[a](v.begin(), v.end(), Cmp());
      ++g_checks;
      bool ok = is_perm(v);
      for (size_t i = 0; ok && i < v.size(); ++i) ok = v[i].k == ref[i].k;
      if (!ok) fail("sort", SNAME[a], in.size());
    }
  if (!nth || in.empty()) return;
  size_t pos[4] = { 0, in.size() / 2, in.size() - 1, size_t(g() % in.size()) };
  for (size_t m : pos)
    for (int a = 0; a < 4; ++a)
      {
        std::vector<E> v = in;
        NTHS[a](v.begin(), v.begin() + m, v.end(), Cmp());
        ++g_checks;
        bool ok = is_perm(v) && v[m].k == ref[m].k;
        for (size_t i = 0; ok && i < v.size(); ++i)
          ok = i < m ? v[i].k <= v[m].k : v[i].k >= v[m].k;
        if (!ok) fail("nth_element", a < 2 ? "std::nth_element" : "ranges::nth_element", in.size());
      }
}

static std::vector<E> stable(std::vector<E> v)
{ std::stable_sort(v.begin(), v.end(), [](const E& a, const E& b) { return a.k < b.k; }); return v; }

static void check(bool large)
{
  std::mt19937_64 g(57916);
  // 1. every size 0..200, every pattern; 100 random samples where the pattern is random
  for (size_t len = 0; len <= 200; ++len)
    for (int p = 0; p < NPAT; ++p)
      for (int r = 0; r < (random_pattern(p) ? 100 : 1); ++r)
        { std::vector<E> in = gen(p, len, g); check_input(in, stable(in), true, g); }
  std::printf("sizes 0..200, 7 patterns:           %ld checks\n", g_checks);
  // 2. all permutations for n <= 8 (exercises nth_element's partition from n = 4)
  long before = g_checks;
  for (size_t len = 0; len <= 8; ++len)
    {
      std::vector<E> in(len);
      for (size_t i = 0; i < len; ++i) in[i] = E{ uint32_t(i), uint32_t(i) };
      std::vector<E> ref = in;
      do check_input(in, ref, true, g);
      while (std::next_permutation(in.begin(), in.end(), [](const E& a, const E& b) { return a.k < b.k; }));
    }
  std::printf("all permutations, n = 0..8:         %ld checks\n", g_checks - before);
  // 3. all 0/1 sequences for n = 17..20: equal keys right above the threshold 16
  before = g_checks;
  for (size_t len = 17; len <= 20; ++len)
    for (uint32_t mask = 0; mask < (1u << len); ++mask)
      {
        std::vector<E> in(len);
        for (size_t i = 0; i < len; ++i) in[i] = E{ (mask >> i) & 1u, uint32_t(i) };
        check_input(in, stable(in), (mask & 63) == 0, g);
      }
  std::printf("all 0/1 sequences, n = 17..20:      %ld checks\n", g_checks - before);
  // 4. n = 1e5 and 1e6, every pattern
  if (large)
    {
      before = g_checks;
      for (size_t len : { size_t(100000), size_t(1000000) })
        for (int p = 0; p < NPAT; ++p)
          for (int r = 0; r < (random_pattern(p) ? 2 : 1); ++r)
            { std::vector<E> in = gen(p, len, g); check_input(in, stable(in), true, g); }
      std::printf("n = 1e5 and 1e6, 7 patterns:        %ld checks\n", g_checks - before);
    }
  std::printf("TOTAL %ld checks, %ld failures\n", g_checks, g_fail);
}

static void count()
{
  std::printf("comparisons / n (mean over runs)\n%-11s %8s %5s", "pattern", "n", "runs");
  for (int a = 0; a < 5; ++a) std::printf(" %20s", SNAME[a]);
  std::printf(" %13s %16s\n", "after/before", "s.e.(after-bef.)");
  for (size_t len : { size_t(10000), size_t(100000), size_t(1000000) })
    for (int p = 0; p < NPAT; ++p)
      {
        std::mt19937_64 g(4242 + len + p);
        int runs = random_pattern(p) ? (len == 1000000 ? 40 : 400) : 1;
        double c[5] = { 0, 0, 0, 0, 0 }, d2 = 0;
        for (int r = 0; r < runs; ++r)
          {
            std::vector<E> in = gen(p, len, g);
            double x[5];
            for (int a = 0; a < 5; ++a)
              {
                std::vector<E> v = in;
                g_cmp = 0;
                SORTS[a](v.begin(), v.end(), Cmp());
                x[a] = double(g_cmp) / double(len);
                c[a] += x[a];
              }
            d2 += (x[2] - x[1]) * (x[2] - x[1]);
          }
        double md = (c[2] - c[1]) / runs;
        double se = runs > 1 ? std::sqrt((d2 / runs - md * md) / (runs - 1)) : 0;
        std::printf("%-11s %8zu %5d", PNAME[p], len, runs);
        for (int a = 0; a < 5; ++a) std::printf(" %20.3f", c[a] / runs);
        std::printf(" %13.4f %16.3f\n", c[2] / c[1], se);
      }
}

static void time_sorts()
{
  for (size_t len : { size_t(100000), size_t(1000000) })
    {
      std::mt19937_64 g(82739 + len);
      const int R = 31;
      std::vector<double> t[3];
      for (int r = 0; r < R; ++r)
        {
          std::vector<uint32_t> in(len);
          for (auto& x : in) x = uint32_t(g());
          for (int a = 0; a < 3; ++a)
            {
              std::vector<uint32_t> v = in;
              auto t0 = std::chrono::steady_clock::now();
              if (a == 0) std::sort(v.begin(), v.end());
              else if (a == 1) o::__sort(v.begin(), v.end(), std::less<uint32_t>());
              else n::__sort(v.begin(), v.end(), std::less<uint32_t>());
              auto t1 = std::chrono::steady_clock::now();
              if (!std::is_sorted(v.begin(), v.end())) { std::printf("NOT SORTED\n"); std::exit(1); }
              t[a].push_back(std::chrono::duration<double, std::nano>(t1 - t0).count() / double(len));
            }
        }
      std::printf("random uint32, n = %zu, median of %d runs, ns per element:\n", len, R);
      const char* nm[] = { "system std::sort", "std::sort before", "std::sort after" };
      for (int a = 0; a < 3; ++a)
        {
          std::sort(t[a].begin(), t[a].end());
          std::printf("  %-18s %8.3f  (quartiles %.3f .. %.3f)\n", nm[a], t[a][R / 2], t[a][R / 4], t[a][3 * R / 4]);
        }
    }
}

int main(int argc, char** argv)
{
  const char* mode = argc > 1 ? argv[1] : "check";
  if (!std::strcmp(mode, "check")) check(true);
  else if (!std::strcmp(mode, "check-small")) check(false);
  else if (!std::strcmp(mode, "count")) count();
  else if (!std::strcmp(mode, "time")) time_sorts();
  return g_fail != 0;
}
