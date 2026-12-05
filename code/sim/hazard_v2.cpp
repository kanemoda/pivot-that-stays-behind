// hazard_v2: Monte Carlo on the real partition step: where does the planted maximum land? (Table 6, Section 9.3)
// usage: ./hazard_v2 m samples t1 t2 ...   (t = index of the planted maximum in the parent)
// Inputs: key m-1 at index t, keys 0..m-2 in random order (Fisher-Yates) on the other positions.
// Seeding: input number `it` (0-based) of row (m, t) uses the splitmix64 generator Rng started at
//   unit_seed(BASE_SEED, m*2^44 + t*2^22 + it),   unit_seed(b, i) = output number i+1 of splitmix64 started at b,
// so an input depends only on (m, t, it), never on the thread that draws it. The counts are integers and the
// hazard values are stored per input and summed in input order, so the output is the same for any number of
// threads. stdout: base seed, then one row per t (columns as in the header line; dual_bad counts failures of
// the landing-rule check, run on the first 4000 inputs for Y = 0, 1, 5). stderr: standard errors of the printed
// columns (one "#se" line per row) and timing ("#time").
#include <cstdio>
#include <cstdint>
#include <cstdlib>
#include <cmath>
#include <vector>
#include <algorithm>
#include <omp.h>
static const uint64_t BASE_SEED = 202612041ULL;
static inline uint64_t mix64(uint64_t z){ z=(z^(z>>30))*0xBF58476D1CE4E5B9ULL; z=(z^(z>>27))*0x94D049BB133111EBULL; return z^(z>>31); }
static inline uint64_t unit_seed(uint64_t base,uint64_t index){ return mix64(base+(index+1)*0x9E3779B97F4A7C15ULL); }
typedef uint32_t T;
struct Rng{ uint64_t s; uint64_t next(){ uint64_t z=(s+=0x9E3779B97F4A7C15ULL); z=(z^(z>>30))*0xBF58476D1CE4E5B9ULL; z=(z^(z>>27))*0x94D049BB133111EBULL; return z^(z>>31);}
  uint32_t below(uint32_t k){ return (uint32_t)(((uint64_t)(uint32_t)next()*k)>>32); } };
static double hfun(long s,long p){ long M=s/2; if(p==0) return 0.5; if(p==1) return 5.0/6; if(p==s-1) return 1; if(p==M) return 2.0/(M+1); if(p<M) return 2.0/((p+1.0)*(p+2.0)); return 0; }
int main(int argc,char**argv){ if(argc<4){ fprintf(stderr,"usage: hazard_v2 m samples t1 t2 ...\n"); return 1; }
  long m=atol(argv[1]); long S=atol(argv[2]); const long K=17; const int Ys[3]={0,1,5};
  if(m<2 || m>=(1L<<20) || S<1 || S>(1L<<22)){ fprintf(stderr,"need 2 <= m < 2^20 and 1 <= samples <= 2^22\n"); return 1; }
  printf("hazard_v2 base_seed=%llu\n",(unsigned long long)BASE_SEED);
  printf("m=%ld samples=%ld K=%ld\n",m,S,K);
  printf("%8s %9s %12s %12s %12s %12s %12s %12s %10s %8s\n","t","P(E)","m*P(p'<=1)","m*P(p'<=5)","m*P(p'=M_s)","m*hazard","m*maxpmf","argmax/m","dual_bad","P(s>=K)");
  for(int a=3;a<argc;a++){ long t=atol(argv[a]); long M=m/2;
    if(t<0 || t>=m){ fprintf(stderr,"t out of range\n"); return 1; }
    double t0=omp_get_wtime();
    long nE=0,n1=0,n5=0,nM=0,nK=0; long bad=0; std::vector<long> hist(m,0); std::vector<double> hzu(S,0.0);
    const uint64_t row=((uint64_t)m<<44)|((uint64_t)t<<22);
    #pragma omp parallel
    { Rng g{0}; std::vector<T> A(m),B(m); std::vector<long> lh(m,0);
      long lE=0,l1=0,l5=0,lM=0,lK=0; long lbad=0;
      #pragma omp for schedule(dynamic,256)
      for(long it=0;it<S;it++){
        g.s=unit_seed(BASE_SEED,row|(uint64_t)it);
        // t-uniform array: keys 0..m-2 in random order on positions != t, key m-1 at t
        for(long i=0;i<m-1;i++) B[i]=(T)i;
        for(long i=m-2;i>0;i--){ long r=g.below((uint32_t)(i+1)); std::swap(B[i],B[r]); }
        for(long i=0,u=0;i<m;i++){ if(i==t) continue; A[i]=B[u++]; }
        A[t]=m-1;
        // S1
        long q; { T a=A[1],b=A[M],c=A[m-1]; if(a<b){ q = (b<c)?M:((a<c)?m-1:1); } else if(a<c) q=1; else if(b<c) q=m-1; else q=M; }
        std::swap(A[0],A[q]); T v=A[0];
        bool chk = it<4000; long x=-1; if(chk){ B=A; for(long i=1;i<m;i++) if(B[i]==(T)(m-1)){ x=i; break; } }
        // S2
        long i=1,j=m; while(true){ while(A[i]<v) ++i; --j; while(v<A[j]) --j; if(!(i<j)) break; std::swap(A[i],A[j]); ++i; }
        long c=i, s=m-c; long pp=-1; for(long u=c;u<m;u++) if(A[u]==(T)(m-1)){ pp=u-c; break; }
        if(chk){ for(int yi=0;yi<3;yi++){ int Y=Ys[yi]; long hi=std::min(c+Y,m-1); long cntL=0; for(long u=x+1;u<=hi;u++) if(B[u]>v) cntL++; bool lhs=(c>x)&&(pp<=Y); bool rhs=(c>x)&&(cntL<=Y)&&(c+Y<=m-1 || true); if(c+Y>m-1){ rhs=(c>x)&&(pp<=Y); } if(lhs!=rhs) lbad++; } }
        if(pp==s-1){ lE+=1; continue; }
        if(s>=K){ lK+=1; if(pp<=1) l1+=1; if(pp<=5) l5+=1; if(pp==s/2) lM+=1; hzu[it]=hfun(s,pp); lh[pp]++; }
      }
      #pragma omp critical
      { nE+=lE; n1+=l1; n5+=l5; nM+=lM; nK+=lK; bad+=lbad; for(long y=0;y<m;y++) hist[y]+=lh[y]; }
    }
    double hz=0,hz2=0; for(long it=0;it<S;it++){ hz+=hzu[it]; hz2+=hzu[it]*hzu[it]; }
    double cE=nE,c1=n1,c5=n5,cM=nM,cK=nK;
    long am=0; for(long y=0;y<m;y++) if(hist[y]>hist[am]) am=y;
    printf("%8ld %9.5f %12.3f %12.3f %12.3f %12.3f %12.3f %12.4f %10ld %8.4f\n",t,cE/S,m*c1/S,m*c5/S,m*cM/S,m*hz/S,m*(double)hist[am]/S,(double)am/m,bad,cK/S);
    fflush(stdout);
    auto bse=[&](double k){ double p=k/S; return sqrt(p*(1-p)/S); };
    double hm=hz/S, hse=sqrt(std::max(0.0,hz2/S-hm*hm)/(S-1));
    fprintf(stderr,"#se m=%ld t=%ld  P(E) %.6f  m*P(p'<=1) %.4f  m*P(p'<=5) %.4f  m*P(p'=M_s) %.4f  m*hazard %.4f  m*maxpmf %.4f  P(s>=K) %.6f\n",
            m,t,bse(cE),m*bse(c1),m*bse(c5),m*bse(cM),m*hse,m*bse((double)hist[am]),bse(cK));
    fprintf(stderr,"#time m=%ld t=%ld samples=%ld threads=%d seconds=%.2f\n",m,t,S,omp_get_max_threads(),omp_get_wtime()-t0);
  }
}
