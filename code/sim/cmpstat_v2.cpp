// cmpstat_v2: mean comparison counts per key of the installed std::sort (g++ 13.3) and of the final-place
// variant (pivot swapped to index c-1 and excluded from both recursive calls; same depth limit) on the same
// random permutations (Table 4, Section 9.2).
// usage: ./cmpstat_v2 n runs
// Inputs: run r (0-based) shuffles 0..n-1 by std::shuffle with std::mt19937_64 seeded with
//   unit_seed(BASE_SEED, n*2^32 + r),   unit_seed(b, i) = output number i+1 of splitmix64 started at b,
// so a run depends only on (n, r). The two counts of every run are stored and summed in run order, so the
// output is the same for any number of threads.
// stdout: base seed line, then one line with the mean cmp/n of std::sort and of the variant, their difference
// (each with standard error) and the ratio of the means. stderr: "#se" (standard error of the ratio, delta
// method) and "#time" lines.
#include <cstdio>
#include <cstdint>
#include <cstdlib>
#include <cmath>
#include <vector>
#include <algorithm>
#include <numeric>
#include <random>
#include <omp.h>
static const uint64_t BASE_SEED = 202612042ULL;
static inline uint64_t mix64(uint64_t z){ z=(z^(z>>30))*0xBF58476D1CE4E5B9ULL; z=(z^(z>>27))*0x94D049BB133111EBULL; return z^(z>>31); }
static inline uint64_t unit_seed(uint64_t base,uint64_t index){ return mix64(base+(index+1)*0x9E3779B97F4A7C15ULL); }
typedef uint32_t T;
struct Cnt{ long* c; bool operator()(const T&a,const T&b) const { ++*c; return a<b; } };
struct V{ long cmp=0; bool lt(const T&a,const T&b){ ++cmp; return a<b; }
  void mmf(T*r,T*a,T*b,T*c){ if(lt(*a,*b)){ if(lt(*b,*c)) std::iter_swap(r,b); else if(lt(*a,*c)) std::iter_swap(r,c); else std::iter_swap(r,a);} else if(lt(*a,*c)) std::iter_swap(r,a); else if(lt(*b,*c)) std::iter_swap(r,c); else std::iter_swap(r,b); }
  T* upart(T*first,T*last,T*pivot){ while(true){ while(lt(*first,*pivot)) ++first; --last; while(lt(*pivot,*last)) --last; if(!(first<last)) return first; std::iter_swap(first,last); ++first; } }
  void loop(T*first,T*last,int lim){ while(last-first>16){ if(lim==0){ std::partial_sort(first,last,last,Cnt{&cmp}); return; } --lim;
      T* mid=first+(last-first)/2; mmf(first,first+1,mid,last-1); T* cut=upart(first+1,last,first);
      std::iter_swap(first,cut-1); loop(cut,last,lim); last=cut-1; } }
  void ins(T*first,T*last){ auto uli=[&](T*l){ T v=*l; T*n=l; --n; while(lt(v,*n)){ *l=*n; l=n; --n; } *l=v; };
    auto isort=[&](T*f,T*l){ if(f==l) return; for(T*i=f+1;i!=l;++i){ if(lt(*i,*f)){ T v=*i; std::move_backward(f,i,i+1); *f=v; } else uli(i); } };
    if(last-first>16){ isort(first,first+16); for(T*i=first+16;i!=last;++i) uli(i); } else isort(first,last); }
  void sort(std::vector<T>&a){ long n=a.size(); int L=2*(63-__builtin_clzl((unsigned long)n)); loop(a.data(),a.data()+n,L); ins(a.data(),a.data()+n); } };
int main(int argc,char**argv){ if(argc<3){ fprintf(stderr,"usage: cmpstat_v2 n runs\n"); return 1; }
  long n=atol(argv[1]); long runs=atol(argv[2]);
  if(n<2 || n>=(1L<<31) || runs<2 || runs>=(1L<<32)){ fprintf(stderr,"need 2 <= n < 2^31, 2 <= runs < 2^32\n"); return 1; }
  printf("cmpstat_v2 base_seed=%llu\n",(unsigned long long)BASE_SEED);
  double t0=omp_get_wtime();
  std::vector<long> C1(runs),C2(runs);
  #pragma omp parallel
  { std::mt19937_64 g; std::vector<T> a(n),b;
    #pragma omp for schedule(dynamic,1)
    for(long r=0;r<runs;r++){ g.seed(unit_seed(BASE_SEED,((uint64_t)n<<32)|(uint64_t)r));
      std::iota(a.begin(),a.end(),0); std::shuffle(a.begin(),a.end(),g); b=a;
      long c1=0; std::sort(a.begin(),a.end(),Cnt{&c1}); V v; v.sort(b);
      C1[r]=c1; C2[r]=v.cmp; } }
  double s1=0,q1=0,s2=0,q2=0,sr=0,qr=0;
  for(long r=0;r<runs;r++){ double x=(double)C1[r]/n, y=(double)C2[r]/n; s1+=x; q1+=x*x; s2+=y; q2+=y*y; sr+=x-y; qr+=(x-y)*(x-y); }
  auto se=[&](double s,double q){ double m=s/runs; return sqrt((q/runs-m*m)/runs); };
  printf("n=%ld runs=%ld  std::sort %.4f (se %.4f)  variant %.4f (se %.4f)  difference %.4f (se %.4f)  ratio %.5f\n",n,runs,s1/runs,se(s1,q1),s2/runs,se(s2,q2),sr/runs,se(sr,qr),(s1/runs)/(s2/runs));
  double R=(s1/runs)/(s2/runs), e2=0; for(long r=0;r<runs;r++){ double d=(double)C1[r]/n-R*(double)C2[r]/n; e2+=d*d; }
  fprintf(stderr,"#se n=%ld ratio %.6f se_ratio %.6f\n",n,R,sqrt(e2/((double)runs*(runs-1)))/(s2/runs));
  fprintf(stderr,"#time n=%ld runs=%ld threads=%d seconds=%.2f\n",n,runs,omp_get_max_threads(),omp_get_wtime()-t0);
}
