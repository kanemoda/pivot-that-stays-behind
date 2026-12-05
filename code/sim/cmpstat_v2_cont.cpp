// cmpstat_v2_cont: continuation of cmpstat_v2 (Table 4). Same base seed, same per-run seeding, same inputs,
// same two sorts and the same counting as code/sim/cmpstat_v2.cpp; the differences are
//   (1) the runs are r = first, ..., first+count-1 (cmpstat_v2 always starts at r = 0), so that new runs continue
//       the run indices of earlier calls, and
//   (2) the two counts of every run are written to a per-run CSV file (argument 4; columns run,std_sort,variant),
//       so that runs from several calls can be pooled and standard errors computed afterwards.
// usage: ./cmpstat_v2_cont n first count per_run.csv
// Seeding (as cmpstat_v2): run r shuffles std::iota(0..n-1) with std::shuffle and std::mt19937_64 seeded with
//   unit_seed(BASE_SEED, n*2^32 + r),   unit_seed(b, i) = output number i+1 of splitmix64 started at b.
// Output does not depend on the number of threads (counts stored per run, written in run order).
// stdout: base seed line, then the summary line of cmpstat_v2 for these runs; stderr: "#time" line.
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
int main(int argc,char**argv){ if(argc<5){ fprintf(stderr,"usage: cmpstat_v2_cont n first count per_run.csv\n"); return 1; }
  long n=atol(argv[1]); long first=atol(argv[2]); long runs=atol(argv[3]);
  if(n<2 || n>=(1L<<31) || first<0 || runs<2 || first+runs>=(1L<<32)){ fprintf(stderr,"need 2 <= n < 2^31, first >= 0, count >= 2, first+count < 2^32\n"); return 1; }
  FILE* out=fopen(argv[4],"w"); if(!out){ fprintf(stderr,"cannot open %s\n",argv[4]); return 1; }
  printf("cmpstat_v2_cont base_seed=%llu\n",(unsigned long long)BASE_SEED);
  double t0=omp_get_wtime();
  std::vector<long> C1(runs),C2(runs);
  #pragma omp parallel
  { std::mt19937_64 g; std::vector<T> a(n),b;
    #pragma omp for schedule(dynamic,1)
    for(long k=0;k<runs;k++){ long r=first+k; g.seed(unit_seed(BASE_SEED,((uint64_t)n<<32)|(uint64_t)r));
      std::iota(a.begin(),a.end(),0); std::shuffle(a.begin(),a.end(),g); b=a;
      long c1=0; std::sort(a.begin(),a.end(),Cnt{&c1}); V v; v.sort(b);
      if(!std::is_sorted(a.begin(),a.end()) || !std::is_sorted(b.begin(),b.end())){ fprintf(stderr,"NOT SORTED run %ld\n",r); abort(); }
      C1[k]=c1; C2[k]=v.cmp; } }
  fprintf(out,"# cmpstat_v2_cont base_seed=%llu n=%ld first=%ld count=%ld\nrun,std_sort,variant\n",(unsigned long long)BASE_SEED,n,first,runs);
  for(long k=0;k<runs;k++) fprintf(out,"%ld,%ld,%ld\n",first+k,C1[k],C2[k]);
  fclose(out);
  double s1=0,q1=0,s2=0,q2=0,sr=0,qr=0;
  for(long k=0;k<runs;k++){ double x=(double)C1[k]/n, y=(double)C2[k]/n; s1+=x; q1+=x*x; s2+=y; q2+=y*y; sr+=x-y; qr+=(x-y)*(x-y); }
  auto se=[&](double s,double q){ double m=s/runs; return sqrt((q/runs-m*m)/runs); };
  printf("n=%ld first=%ld runs=%ld  std::sort %.4f (se %.4f)  variant %.4f (se %.4f)  difference %.4f (se %.4f)  ratio %.5f\n",n,first,runs,s1/runs,se(s1,q1),s2/runs,se(s2,q2),sr/runs,se(sr,qr),(s1/runs)/(s2/runs));
  fprintf(stderr,"#time n=%ld first=%ld runs=%ld threads=%d seconds=%.2f\n",n,first,runs,omp_get_max_threads(),omp_get_wtime()-t0);
}
