// leafstat_v2: step and leaf statistics of std::sort and of the final-place variant without the depth limit
// (Section 10, "The extra swap"; the class-I leaf data are an input of rec_v2). On random permutations it runs
//  (a) the partition loop of std::sort with the library's own step std::__unguarded_partition_pivot (installed
//      g++ 13.3 header), without the depth limit, then std::__final_insertion_sort, and records per run:
//      partition steps, the sum of (m+1) over the steps, the comparisons of the steps, the swaps of the steps,
//      the leaves (subarrays of at most 16 keys left by the loop) by class and their inversions, the comparisons
//      of the final insertion pass; and, for every leaf of class I, its size s and the index p' of its maximum;
//  (b) the variant of cmpstat_v2 (pivot swapped to its final place, excluded from both calls), also without the
//      depth limit: steps, swaps (iter_swap calls) and comparisons (in total and in the final insertion pass).
// Leaf classes: F = left child (maximum at index 0), Z = on the root's chain of right children (uniformly random),
// E = other right child with its maximum at its last index, I = other right child.
// Inputs: permutation of 0..n-1 by Fisher-Yates with splitmix64 started at unit_seed(BASE_SEED, n*2^32 + r)
// (unit_seed(b, i) = output number i+1 of splitmix64 started at b); output independent of the thread count.
// usage: ./leafstat_v2 n runs mu_out.txt      stdout: base seed, per-key means with standard errors (over runs)
//        mu_out.txt: "s mu se count" for s = 1..16 (mean index of the maximum in class-I leaves), input of rec_v2.
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <numeric>
#include <vector>
#include <omp.h>
static const uint64_t BASE_SEED = 202612052ULL;
static inline uint64_t mix64(uint64_t z){ z=(z^(z>>30))*0xBF58476D1CE4E5B9ULL; z=(z^(z>>27))*0x94D049BB133111EBULL; return z^(z>>31); }
static inline uint64_t unit_seed(uint64_t base,uint64_t index){ return mix64(base+(index+1)*0x9E3779B97F4A7C15ULL); }
struct Rng { uint64_t s; uint64_t next(){ return mix64(s+=0x9E3779B97F4A7C15ULL); }
  uint64_t below(uint64_t k){ return (uint64_t)(((unsigned __int128)next()*k)>>64); } };

struct Cnt { long cmp = 0, swp = 0; };
static thread_local Cnt* g_c;
struct K { uint32_t v; };
inline void swap(K& a, K& b) { ++g_c->swp; K t = a; a = b; b = t; }   // found by std::iter_swap (ADL)
struct Less { bool operator()(const K& a, const K& b) const { ++g_c->cmp; return a.v < b.v; } };

enum { NQ = 20 };
static const char* QN[NQ] = {"steps", "sum(m+1)", "step cmps", "S1 cmps", "step swaps", "leaf inv", "inv F", "inv E",
  "inv I", "inv Z", "leaves F", "leaves E", "leaves I", "leaves Z", "final pass cmps", "total cmps",
  "variant steps", "variant swaps", "variant total cmps", "variant final pass cmps"};
struct Run { double q[NQ]; long cntI[17]; double sumP[17], sumP2[17]; };

static void leaf(K* f, K* l, int cls, double* acc, Run& R) {   // cls: 0 = F, 2 = right child (E or I), 3 = Z
  long s = l - f; if (s <= 0) return;
  long p = std::max_element(f, l, [](const K& a, const K& b){ return a.v < b.v; }) - f;
  long inv = 0; for (long i = 0; i < s; i++) for (long j = i + 1; j < s; j++) inv += f[i].v > f[j].v;
  int c = cls == 2 ? (p == s - 1 ? 1 : 2) : cls;   // 0 F, 1 E, 2 I, 3 Z
  acc[0] += inv; acc[1 + c] += inv; acc[5 + c] += 1;
  if (c == 2) { R.cntI[s]++; R.sumP[s] += p; R.sumP2[s] += (double)p * p; }
}
static void loop_real(K* first, K* last, int cls, double* acc, Run& R) {
  while (last - first > 16) {
    acc[9] += 1; acc[10] += (double)(last - first) + 1;
    long c0 = g_c->cmp, w0 = g_c->swp;
    K* cut = std::__unguarded_partition_pivot(first, last, __gnu_cxx::__ops::__iter_comp_iter(Less()));
    acc[11] += g_c->cmp - c0; acc[12] += g_c->swp - w0;
    loop_real(cut, last, cls == 3 ? 3 : 2, acc, R);
    last = cut; cls = 0;
  }
  leaf(first, last, cls, acc, R);
}
// the variant of cmpstat_v2 (same comparisons and swaps), no depth limit
struct V { Cnt c; bool lt(const K& a, const K& b){ ++c.cmp; return a.v < b.v; } void sw(K* a, K* b){ ++c.swp; std::swap(a->v, b->v); }
  long steps = 0;
  void mmf(K*r,K*a,K*b,K*cc){ if(lt(*a,*b)){ if(lt(*b,*cc)) sw(r,b); else if(lt(*a,*cc)) sw(r,cc); else sw(r,a);} else if(lt(*a,*cc)) sw(r,a); else if(lt(*b,*cc)) sw(r,cc); else sw(r,b); }
  K* upart(K*first,K*last,K*pivot){ while(true){ while(lt(*first,*pivot)) ++first; --last; while(lt(*pivot,*last)) --last; if(!(first<last)) return first; sw(first,last); ++first; } }
  void loop(K*first,K*last){ while(last-first>16){ ++steps; K* mid=first+(last-first)/2; mmf(first,first+1,mid,last-1); K* cut=upart(first+1,last,first);
      sw(first,cut-1); loop(cut,last); last=cut-1; } }
  void ins(K*first,K*last){ auto uli=[&](K*l){ K v=*l; K*n=l; --n; while(lt(v,*n)){ *l=*n; l=n; --n; } *l=v; };
    auto isort=[&](K*f,K*l){ if(f==l) return; for(K*i=f+1;i!=l;++i){ if(lt(*i,*f)){ K v=*i; std::move_backward(f,i,i+1); *f=v; } else uli(i); } };
    if(last-first>16){ isort(first,first+16); for(K*i=first+16;i!=last;++i) uli(i); } else isort(first,last); } };

int main(int argc, char** argv) {
  if (argc < 4) { fprintf(stderr, "usage: leafstat_v2 n runs mu_out.txt\n"); return 1; }
  long n = atol(argv[1]), runs = atol(argv[2]);
  if (n < 17 || n >= (1L << 31) || runs < 2) { fprintf(stderr, "need 17 <= n < 2^31, runs >= 2\n"); return 1; }
  printf("leafstat_v2 base_seed=%llu\n", (unsigned long long)BASE_SEED);
  double t0 = omp_get_wtime();
  std::vector<Run> RS(runs);
  #pragma omp parallel
  { std::vector<K> a(n), b(n); Cnt cnt; g_c = &cnt;
    #pragma omp for schedule(dynamic, 1)
    for (long r = 0; r < runs; r++) {
      Run& R = RS[r]; for (int s = 0; s <= 16; s++) { R.cntI[s] = 0; R.sumP[s] = R.sumP2[s] = 0; }
      Rng g{unit_seed(BASE_SEED, ((uint64_t)n << 32) | (uint64_t)r)};
      for (long i = 0; i < n; i++) a[i].v = (uint32_t)i;
      for (long i = n - 1; i > 0; --i) std::swap(a[i].v, a[g.below((uint64_t)i + 1)].v);
      b = a;
      double acc[13] = {0};   // 0 inv, 1-4 inv by class, 5-8 leaves by class, 9 steps, 10 sum(m+1), 11 step cmps, 12 step swaps
      cnt = Cnt();
      loop_real(a.data(), a.data() + n, 3, acc, R);
      long cmpLoop = cnt.cmp;
      std::__final_insertion_sort(a.begin(), a.end(), __gnu_cxx::__ops::__iter_comp_iter(Less()));
      long cmpPass = cnt.cmp - cmpLoop;
      for (long i = 0; i < n; i++) if (a[i].v != (uint32_t)i) { fprintf(stderr, "NOT SORTED\n"); abort(); }
      V v; v.loop(b.data(), b.data() + n); long vLoop = v.c.cmp; v.ins(b.data(), b.data() + n);
      for (long i = 0; i < n; i++) if (b[i].v != (uint32_t)i) { fprintf(stderr, "VARIANT NOT SORTED\n"); abort(); }
      double* q = R.q; double dn = (double)n;
      q[0] = acc[9] / dn; q[1] = acc[10] / dn; q[2] = acc[11] / dn; q[3] = (acc[11] - acc[10]) / dn; q[4] = acc[12] / dn;
      q[5] = acc[0] / dn; for (int k = 0; k < 4; k++) { q[6 + k] = acc[1 + k] / dn; q[10 + k] = acc[5 + k] / dn; }
      q[14] = cmpPass / dn; q[15] = cmpLoop / dn + q[14];
      q[16] = v.steps / dn; q[17] = v.c.swp / dn; q[18] = v.c.cmp / dn; q[19] = (v.c.cmp - vLoop) / dn;
    } }
  printf("n=%ld runs=%ld (no depth limit); per key: mean (se)\n", n, runs);
  for (int k = 0; k < NQ; k++) { double s = 0, s2 = 0; for (long r = 0; r < runs; r++) { s += RS[r].q[k]; s2 += RS[r].q[k] * RS[r].q[k]; }
    double m = s / runs, se = sqrt(std::max(0.0, s2 / runs - m * m) / (runs - 1));
    printf("  %-20s %12.6f  (se %.6f)\n", QN[k], m, se); }
  { double s = 0, s2 = 0; for (long r = 0; r < runs; r++) { double d = RS[r].q[15] - RS[r].q[18]; s += d; s2 += d * d; }
    double m = s / runs; printf("  %-20s %12.6f  (se %.6f)\n", "total - variant", m, sqrt(std::max(0.0, s2 / runs - m * m) / (runs - 1))); }
  FILE* f = fopen(argv[3], "w");
  fprintf(f, "# leafstat_v2 base_seed=%llu n=%ld runs=%ld: class-I leaves, s mean_index_of_max se count\n", (unsigned long long)BASE_SEED, n, runs);
  printf("class-I leaves: s, mean index of the maximum (se), (s-1)/2, (s-2)/2, count\n");
  for (int s = 1; s <= 16; s++) { double c = 0, p = 0, p2 = 0; for (long r = 0; r < runs; r++) { c += RS[r].cntI[s]; p += RS[r].sumP[s]; p2 += RS[r].sumP2[s]; }
    double mu = c > 0 ? p / c : (s - 1) / 2.0, se = c > 1 ? sqrt(std::max(0.0, p2 / c - mu * mu) / (c - 1)) : 0;
    fprintf(f, "%d %.6f %.6f %.0f\n", s, mu, se, c);
    printf("  %2d %9.4f (%.4f) %6.1f %6.1f %12.0f\n", s, mu, se, (s - 1) / 2.0, (s - 2) / 2.0, c); }
  fclose(f);
  fprintf(stderr, "#time n=%ld runs=%ld threads=%d seconds=%.2f\n", n, runs, omp_get_max_threads(), omp_get_wtime() - t0);
  return 0;
}
