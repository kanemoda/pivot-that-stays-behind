// height_model_v2: height of the partition tree (largest depth of a node with more than 16 keys, root at depth 0,
// no depth limit) in the three-type model (model = 1) and the textbook median-of-three model (model = 0); only the
// subarray sizes are simulated (Table 8). Trial t of (n, model) uses the splitmix64 generator started at
// unit_seed(BASE_SEED, model*2^56 + n*2^20 + t), unit_seed(b, i) = output number i+1 of splitmix64 started at b;
// trials run in parallel (OpenMP) and the output does not depend on the number of threads.
// stdout: base seed; mean height, standard deviation and standard error of the mean; the distribution of the
// height as "depth:fraction". stderr: "#time" line.
// usage: ./height_model_v2 n trials model
#include <cstdio>
#include <cstdint>
#include <cstdlib>
#include <cmath>
#include <vector>
#include <omp.h>
static const uint64_t BASE_SEED = 202612049ULL;
static inline uint64_t mix64(uint64_t z){ z=(z^(z>>30))*0xBF58476D1CE4E5B9ULL; z=(z^(z>>27))*0x94D049BB133111EBULL; return z^(z>>31); }
static inline uint64_t unit_seed(uint64_t base,uint64_t index){ return mix64(base+(index+1)*0x9E3779B97F4A7C15ULL); }
struct Rng{ uint64_t s; uint64_t next(){ uint64_t z=(s+=0x9E3779B97F4A7C15ULL); z=(z^(z>>30))*0xBF58476D1CE4E5B9ULL; z=(z^(z>>27))*0x94D049BB133111EBULL; return z^(z>>31);}
  long below(long k){ return (long)((__uint128_t)next()*k>>64); } };
static inline long med3(Rng&g,long k){ long a=g.below(k),b,c; do b=g.below(k); while(b==a); do c=g.below(k); while(c==a||c==b);
  long lo=a<b?a:b, hi=a<b?b:a; long m = c<lo?lo:(c>hi?hi:c); return m+1; }
static inline long max2(Rng&g,long k){ long a=g.below(k),b; do b=g.below(k); while(b==a); return (a>b?a:b)+1; }
static void loop(long m,int type,int depth,Rng&g,int model,int&gmax){
  while(m>16){ if(depth>gmax) gmax=depth; long left,right; int rt=2;
    if(model==0){ long r=med3(g,m); left=r-1; right=m-r; }
    else if(type==0){ long r=med3(g,m-1); left=r; right=m-r; rt=(g.next()>>63)?1:3; }
    else if(type==1){ long r=max2(g,m-1); left=r; right=m-r; rt=1; }
    else if(type==2){ long r=med3(g,m); left=r; right=m-r; rt=2; }
    else { long r=med3(g,m-1); left=r; right=m-r; rt=3; }
    loop(right,rt,depth+1,g,model,gmax); m=left; if(model==1) type=0; ++depth; }
}
int main(int argc,char**argv){ if(argc<4){ fprintf(stderr,"usage: height_model_v2 n trials model\n"); return 1; }
  long n=atol(argv[1]); long T=atol(argv[2]); int model=atoi(argv[3]);
  if(n<17 || n>=(1L<<36) || T<2 || T>=(1L<<20) || (model!=0 && model!=1)){ fprintf(stderr,"need 17 <= n < 2^36, 2 <= trials < 2^20, model 0 or 1\n"); return 1; }
  printf("height_model_v2 base_seed=%llu\n",(unsigned long long)BASE_SEED);
  double t0=omp_get_wtime(); std::vector<int> H(T);
  #pragma omp parallel for schedule(dynamic,1)
  for(long t=0;t<T;t++){ Rng g{unit_seed(BASE_SEED,((uint64_t)model<<56)|((uint64_t)n<<20)|(uint64_t)t)}; int gm=0; loop(n,2,0,g,model,gm); H[t]=gm; }
  std::vector<long> h(400,0); double s=0,s2=0; for(long t=0;t<T;t++){ h[H[t]]++; s+=H[t]; s2+=(double)H[t]*H[t]; }
  double mean=s/T, sd=sqrt(s2/T-mean*mean), se=sqrt((s2/T-mean*mean)/(T-1));
  printf("n=%ld model=%d trials=%ld mean=%.4f sd=%.4f se=%.4f\n",n,model,T,mean,sd,se);
  for(int d=0;d<400;d++) if(h[d]) printf("  %d:%.4f",d,(double)h[d]/T); printf("\n");
  fprintf(stderr,"#time n=%ld model=%d trials=%ld threads=%d seconds=%.2f\n",n,model,T,omp_get_max_threads(),omp_get_wtime()-t0); }
