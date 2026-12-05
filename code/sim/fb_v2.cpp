// fb_v2: three-type model, subarray sizes only: how many keys are handed to heapsort when the depth limit
// L = 2 floor(log2 n) is met (Remark 7). Trial t uses the splitmix64 generator started at
// unit_seed(BASE_SEED, n*2^32 + t), unit_seed(b, i) = output number i+1 of splitmix64 started at b; trials run in
// parallel (OpenMP) and the output does not depend on the number of threads.
// stdout: base seed; the number and rate of trials with a fallback (rate with standard error); over those trials,
// the mean number of subarrays and of keys handed to heapsort (with standard errors) and the largest subarray seen.
// stderr: "#time" line.
// usage: ./fb_v2 n trials
#include <cstdio>
#include <cstdint>
#include <cstdlib>
#include <cmath>
#include <vector>
#include <omp.h>
static const uint64_t BASE_SEED = 202612050ULL;
static inline uint64_t mix64(uint64_t z){ z=(z^(z>>30))*0xBF58476D1CE4E5B9ULL; z=(z^(z>>27))*0x94D049BB133111EBULL; return z^(z>>31); }
static inline uint64_t unit_seed(uint64_t base,uint64_t index){ return mix64(base+(index+1)*0x9E3779B97F4A7C15ULL); }
struct Rng{ uint64_t s; uint64_t next(){ uint64_t z=(s+=0x9E3779B97F4A7C15ULL); z=(z^(z>>30))*0xBF58476D1CE4E5B9ULL; z=(z^(z>>27))*0x94D049BB133111EBULL; return z^(z>>31);}
  long below(long k){ return (long)((__uint128_t)next()*k>>64); } };
struct Acc { long heap=0, nodes=0, big=0; };
static int L;
static inline long med3(Rng&g,long k){ long a=g.below(k),b,c; do b=g.below(k); while(b==a); do c=g.below(k); while(c==a||c==b);
  long lo=a<b?a:b, hi=a<b?b:a; long m = c<lo?lo:(c>hi?hi:c); return m+1; }
static inline long max2(Rng&g,long k){ long a=g.below(k),b; do b=g.below(k); while(b==a); return (a>b?a:b)+1; }
static void loop(long m,int type,int depth,Rng&g,Acc&A){
  while(m>16){ if(depth==L){ A.heap+=m; A.nodes++; if(m>A.big) A.big=m; return; }
    long left,right; int rt=2;
    if(type==0){ long r=med3(g,m-1); left=r; right=m-r; rt=(g.next()>>63)?1:3; }
    else if(type==1){ long r=max2(g,m-1); left=r; right=m-r; rt=1; }
    else if(type==2){ long r=med3(g,m); left=r; right=m-r; rt=2; }
    else { long r=med3(g,m-1); left=r; right=m-r; rt=3; }
    loop(right,rt,depth+1,g,A); m=left; type=0; ++depth; } }
int main(int argc,char**argv){ if(argc<3){ fprintf(stderr,"usage: fb_v2 n trials\n"); return 1; }
  long n=atol(argv[1]); long T=atol(argv[2]); L=2*(63-__builtin_clzl((unsigned long)n));
  if(n<17 || n>=(1L<<31) || T<2 || T>=(1L<<32)){ fprintf(stderr,"need 17 <= n < 2^31, 2 <= trials < 2^32\n"); return 1; }
  printf("fb_v2 base_seed=%llu\n",(unsigned long long)BASE_SEED);
  double t0=omp_get_wtime(); std::vector<Acc> R(T);
  #pragma omp parallel for schedule(dynamic,64)
  for(long t=0;t<T;t++){ Rng g{unit_seed(BASE_SEED,((uint64_t)n<<32)|(uint64_t)t)}; loop(n,2,0,g,R[t]); }
  long fb=0,big=0; double sn=0,sn2=0,se=0,se2=0;
  for(long t=0;t<T;t++) if(R[t].nodes){ fb++; sn+=R[t].nodes; sn2+=(double)R[t].nodes*R[t].nodes; se+=R[t].heap; se2+=(double)R[t].heap*R[t].heap; if(R[t].big>big) big=R[t].big; }
  double p=(double)fb/T, mn=fb?sn/fb:0, me=fb?se/fb:0;
  double sen=fb>1?sqrt((sn2/fb-mn*mn)/(fb-1)):0, see=fb>1?sqrt((se2/fb-me*me)/(fb-1)):0;
  printf("n=%ld L=%d trials=%ld fallback=%ld (%.5f, se %.5f)  per fallback run: subarrays %.3f (se %.3f), elements %.2f (se %.2f), largest subarray seen %ld\n",
         n,L,T,fb,p,sqrt(p*(1-p)/T),mn,sen,me,see,big);
  fprintf(stderr,"#time n=%ld trials=%ld threads=%d seconds=%.2f\n",n,T,omp_get_max_threads(),omp_get_wtime()-t0); }
