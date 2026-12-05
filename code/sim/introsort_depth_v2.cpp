// introsort_depth_v2: depth of the partition tree built by libstdc++'s std::sort (introsort) on random input,
// and of the size-only models (Table 5, Section 9.3). Called by code/sim/run_depth_v2.py and
// code/sim/replicate_v2.py, which pass the base seeds.
// Uses the library's own std::__unguarded_partition_pivot, so partitioning is the real code.
// A node is a subarray of size > 16 that gets partitioned; root has depth 0.
// std::sort falls back to heapsort iff some node sits at depth L = 2*floor(log2 n).
// Seeding: trial t (0-based) of a call uses the xoshiro256** generator
//   Rng(unit_seed(base_seed, first_index + t)),  unit_seed(b, i) = output number i+1 of splitmix64 started at b,
// so a trial depends only on its index, not on how the trials are split into calls. real and cmp sort n
// independent uniform 64-bit keys from it; the models draw only the subarray sizes.
// usage:
//   real  n trials base_seed first_index mode [types [minType]]
//         mode 0 = libstdc++ scheme, 1 = pivot swapped to its final place; types = 1: node statistics by type
//         for nodes of size >= minType (default 1024)
//   model n trials base_seed first_index model
//         model 0 = textbook median-of-3, 1 = typed model of libstdc++, 2 = single type with libstdc++ sizes
//   cmp   n trials base_seed first_index
//         comparison counts: real std::sort vs. the "final place" variant (variant without the depth limit)
// Output (real, model): a line with the mean largest depth, the fallback rate (trials with a node at depth L)
// and the partition cost (sum of node sizes) / (n lg n); a line "hist: depth:count ..." of the largest depth;
// with types, node counts and transition rates by type.
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
using namespace std;
typedef uint64_t T;

struct Rng {
  uint64_t s[4];
  static uint64_t splitmix(uint64_t& x){ uint64_t z=(x+=0x9e3779b97f4a7c15ULL); z=(z^(z>>30))*0xbf58476d1ce4e5b9ULL; z=(z^(z>>27))*0x94d049bb133111ebULL; return z^(z>>31); }
  explicit Rng(uint64_t seed){ for(int i=0;i<4;i++) s[i]=splitmix(seed); }
  static inline uint64_t rotl(uint64_t x,int k){ return (x<<k)|(x>>(64-k)); }
  inline uint64_t next(){ uint64_t r=rotl(s[1]*5,7)*9, t=s[1]<<17; s[2]^=s[0]; s[3]^=s[1]; s[1]^=s[2]; s[0]^=s[3]; s[2]^=t; s[3]=rotl(s[3],45); return r; }
  inline uint64_t below(uint64_t k){ return (uint64_t)(((unsigned __int128)next()*k)>>64); }
};
static inline uint64_t unit_seed(uint64_t base,uint64_t index){ uint64_t x=base+index*0x9e3779b97f4a7c15ULL; return Rng::splitmix(x); }

static int g_maxDepth; static double g_sumSizes;
static bool g_types=false; static long g_minType=1024;
static long cntT[3]; static double fracT[3];
static long rightOfA, rightOfA_B, rightOfB, rightOfB_B, bNodes, bPivotIsMax2;
static const auto LESS = __gnu_cxx::__ops::__iter_less_iter();

static void loop_real(T* first, T* last, int depth, int parentType, bool isRight, int mode){
  while (last - first > 16){
    if (depth > g_maxDepth) g_maxDepth = depth;
    g_sumSizes += (double)(last-first);
    int type=-1;
    if (g_types && last-first >= g_minType){
      T* mx = max_element(first,last);
      type = (mx==last-1) ? 1 : ((mx==first) ? 0 : 2);   // 1: max at last-1, 0: max at front, 2: elsewhere
      if (isRight && parentType==0){ rightOfA++; if(type==1) rightOfA_B++; }
      if (isRight && parentType==1){ rightOfB++; if(type==1) rightOfB_B++; }
    }
    T* mid = first + (last-first)/2;
    T max2 = max(first[1], *mid);
    T* cut = std::__unguarded_partition_pivot(first,last,LESS);
    if (type>=0){ cntT[type]++; fracT[type] += double(cut-first)/double(last-first);
                  if (type==1){ bNodes++; if (*first==max2) bPivotIsMax2++; } }
    if (mode==0){ loop_real(cut,last,depth+1,type,true,mode); last=cut; }
    else { iter_swap(first,cut-1); loop_real(cut,last,depth+1,type,true,mode); last=cut-1; }
    ++depth; parentType=type; isRight=false;
  }
}

static inline long med3(Rng& g,long k){ long a=1+g.below(k),b,c; do b=1+g.below(k); while(b==a); do c=1+g.below(k); while(c==a||c==b);
  return max(min(a,b),min(max(a,b),c)); }
static inline long max2of(Rng& g,long k){ long a=1+g.below(k),b; do b=1+g.below(k); while(b==a); return max(a,b); }

// types in model 1: 0 = max at front (every left child), 1 = max at last-1, 2 = no planted element, 3 = planted max at a non-candidate place
static void loop_model(long m,int type,int depth,Rng& g,int model){
  while (m > 16){
    if (depth > g_maxDepth) g_maxDepth = depth;
    g_sumSizes += (double)m;
    long left,right; int rtype=2;
    if (model==0){ long r=med3(g,m); left=r-1; right=m-r; }
    else if (model==2){ long r=med3(g,m); left=r; right=m-r; }
    else if (type==0){ long r=med3(g,m-1); left=r; right=m-r; rtype=(g.next()>>63)?1:3; }
    else if (type==1){ long r=max2of(g,m-1); left=r; right=m-r; rtype=1; }
    else if (type==2){ long r=med3(g,m);   left=r; right=m-r; rtype=2; }
    else             { long r=med3(g,m-1); left=r; right=m-r; rtype=3; }
    loop_model(right,rtype,depth+1,g,model);
    m=left; if(model==1) type=0; ++depth;
  }
}

static unsigned long long g_cmp;
struct CntLess { bool operator()(const T& a,const T& b) const { ++g_cmp; return a<b; } };
template<class C> static void fixed_loop(T* first,T* last,C comp){
  while (last-first > 16){ T* cut=std::__unguarded_partition_pivot(first,last,comp); iter_swap(first,cut-1); fixed_loop(cut,last,comp); last=cut-1; } }

int main(int argc,char** argv){
  if (argc<6){ fprintf(stderr,"usage\n"); return 1; }
  long n=atol(argv[2]), trials=atol(argv[3]); uint64_t base=strtoull(argv[4],0,10), first=strtoull(argv[5],0,10);
  int L = 2*std::__lg((long)n);
  if (!strcmp(argv[1],"cmp")){
    vector<T> a(n),b(n); double s1=0,s2=0;
    for(long t=0;t<trials;t++){ Rng g(unit_seed(base,first+(uint64_t)t)); for(long i=0;i<n;i++) a[i]=g.next(); b=a;
      g_cmp=0; std::sort(a.begin(),a.end(),CntLess()); s1+=g_cmp;
      g_cmp=0; auto ic=__gnu_cxx::__ops::__iter_comp_iter(CntLess()); fixed_loop(b.data(),b.data()+n,ic); std::__final_insertion_sort(b.data(),b.data()+n,ic); s2+=g_cmp;
      if (a!=b){ printf("MISMATCH\n"); return 2; } }
    double nl=n*log2((double)n);
    printf("cmp n=%ld trials=%ld  std::sort=%.1f (%.4f n lg n)  final-place variant=%.1f (%.4f n lg n)  ratio=%.4f\n",n,trials,s1/trials,s1/trials/nl,s2/trials,s2/trials/nl,s1/s2);
    return 0; }
  vector<long> hist(400,0); double sumS=0, sumD=0;
  if (argc<7){ fprintf(stderr,"usage\n"); return 1; }
  bool real=!strcmp(argv[1],"real"); int mode=atoi(argv[6]);
  if (real){ g_types = argc>7 && atoi(argv[7]); if (argc>8) g_minType=atol(argv[8]); }
  vector<T> a(real?n:0);
  for(long t=0;t<trials;t++){
    g_maxDepth=-1; g_sumSizes=0; Rng g(unit_seed(base,first+(uint64_t)t));
    if (real){ for(long i=0;i<n;i++) a[i]=g.next(); loop_real(a.data(),a.data()+n,0,-1,false,mode); }
    else loop_model(n,2,0,g,mode);
    hist[g_maxDepth+1]++; sumS+=g_sumSizes; sumD+=g_maxDepth; }
  long ge=0; for(int d=L;d<399;d++) ge+=hist[d+1];
  printf("%s mode=%d n=%ld trials=%ld L=%d  mean_maxdepth=%.3f  P(fallback)=%ld/%ld=%.3e  partition_cost/(n lg n)=%.4f\n",argv[1],mode,n,trials,L,sumD/trials,ge,trials,(double)ge/trials,sumS/trials/(n*log2((double)n)));
  printf("hist:"); for(int d=0;d<399;d++) if(hist[d+1]) printf(" %d:%ld",d,hist[d+1]); printf("\n");
  if (real && g_types){
    const char* nm[3]={"max_at_front","max_at_last-1","other"};
    for(int k=0;k<3;k++) if(cntT[k]) printf("  nodes(size>=%ld) %-14s count=%ld  mean_left_fraction=%.4f\n",g_minType,nm[k],cntT[k],fracT[k]/cntT[k]);
    if(rightOfA) printf("  right child of a max_at_front node has max at last-1: %ld/%ld = %.4f\n",rightOfA_B,rightOfA,(double)rightOfA_B/rightOfA);
    if(rightOfB) printf("  right child of a max_at_last-1 node has max at last-1: %ld/%ld = %.4f\n",rightOfB_B,rightOfB,(double)rightOfB_B/rightOfB);
    if(bNodes)  printf("  in max_at_last-1 nodes the pivot equals max(a[first+1],a[mid]): %ld/%ld = %.4f\n",bPivotIsMax2,bNodes,(double)bPivotIsMax2/bNodes);
  }
  return 0;
}
