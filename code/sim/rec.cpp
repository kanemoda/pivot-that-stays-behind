// rec: exact expected comparison counts from recurrences, in O(n) (Table 4, Appendix H). No randomness.
//  variant : pivot swapped to its final place (one type, exact for the real code)
//  model   : three-type model of the libstdc++ scheme (types F, E, I and the root type "none")
// per step: (m+1) comparisons in the scans + median cost; leaves (size <= 16): expected inversions;
// final insertion pass adds one comparison per element (not included below, added in the output).
// usage: ./rec n
// Output at n = 10^3, 3.16*10^3, ..., up to n: comparisons per key of the model and of the variant, their
// ratio, the same minus (30/17) ln n, resp. (12/7) ln n, and the sum of the subarray sizes of the partition
// steps per key minus the same terms.
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <vector>
typedef long double R;
struct Pre{ std::vector<R> s0,s1,s2; Pre(long n):s0(n+2,0),s1(n+2,0),s2(n+2,0){} 
  void set(long r,R f){ s0[r]=s0[r-1]+f; s1[r]=s1[r-1]+r*f; s2[r]=s2[r-1]+(R)r*r*f; }
  R S0(long a,long b){ return b<a?0:s0[b]-s0[a-1]; } R S1(long a,long b){ return b<a?0:s1[b]-s1[a-1]; } R S2(long a,long b){ return b<a?0:s2[b]-s2[a-1]; } };
int main(int argc,char**argv){ long n=atol(argv[1]); const long T=16;
  Pre B(n),F(n),E(n),I(n),Z(n),EI(n); std::vector<R> b(n+1),aF(n+1),aE(n+1),aI(n+1),aZ(n+1);
  // also plain "sum of sizes" (cost m per internal node) for the model and the variant
  Pre B_(n),F_(n),E_(n),I_(n),Z_(n),EI_(n); std::vector<R> b_(n+1),aF_(n+1),aE_(n+1),aI_(n+1),aZ_(n+1);
  for(long m=1;m<=n;m++){
    if(m<=T){ R u=(R)m*(m-1)/4; b[m]=u; aZ[m]=u; aI[m]=u; aE[m]=(R)(m-1)*(m-2)/4; aF[m]=(m-1)+(R)(m-1)*(m-2)/4;
              b_[m]=aZ_[m]=aI_[m]=aE_[m]=aF_[m]=0; }
    else {
      R c3m=(R)m*(m-1)*(m-2)/6, c3=(R)(m-1)*(m-2)*(m-3)/6, c2=(R)(m-1)*(m-2)/2;
      // variant: rank r ~ (r-1)(m-r)/C(m,3), children r-1 and m-r  -> both sums equal sum_u u(m-1-u) b(u), u=1..m-2
      { R w=(m-1)*B.S1(1,m-2)-B.S2(1,m-2); b[m]=(m+1)+(R)8/3+2*w/c3m;  R w_=(m-1)*B_.S1(1,m-2)-B_.S2(1,m-2); b_[m]=m+2*w_/c3m; }
      // law (a): c=r ~ (r-1)(m-r)/C(m,3), r=2..m-1 ; left size r, right size u=m-r in 1..m-2 with weight (m-u-1)u
      auto leftA=[&](Pre&P){ return -P.S2(2,m-1)+(m+1)*P.S1(2,m-1)-m*P.S0(2,m-1); };
      auto rightA=[&](Pre&P){ return (m-1)*P.S1(1,m-2)-P.S2(1,m-2); };
      // law (b): c=r ~ (r-1)(m-1-r)/C(m-1,3), r=2..m-2 ; right u=m-r in 2..m-2 with weight (m-u-1)(u-1)
      auto leftB=[&](Pre&P){ return -P.S2(2,m-2)+m*P.S1(2,m-2)-(m-1)*P.S0(2,m-2); };
      auto rightB=[&](Pre&P){ return -P.S2(2,m-2)+m*P.S1(2,m-2)-(m-1)*P.S0(2,m-2); };
      // law (c): c=r ~ (r-1)/C(m-1,2), r=2..m-1 ; right u=m-r in 1..m-2 with weight (m-u-1)
      auto leftC=[&](Pre&P){ return P.S1(2,m-1)-P.S0(2,m-1); };
      auto rightC=[&](Pre&P){ return (m-1)*P.S0(1,m-2)-P.S1(1,m-2); };
      aZ[m]=(m+1)+(R)8/3+(leftA(F)+rightA(Z))/c3m;
      aF[m]=(m+1)+(R)8/3+(leftB(F)+rightB(EI))/c3;
      aI[m]=(m+1)+(R)8/3+(leftB(F)+rightB(I))/c3;
      aE[m]=(m+1)+2+(leftC(F)+rightC(E))/c2;
      aZ_[m]=m+(leftA(F_)+rightA(Z_))/c3m; aF_[m]=m+(leftB(F_)+rightB(EI_))/c3; aI_[m]=m+(leftB(F_)+rightB(I_))/c3; aE_[m]=m+(leftC(F_)+rightC(E_))/c2;
    }
    B.set(m,b[m]); F.set(m,aF[m]); E.set(m,aE[m]); I.set(m,aI[m]); Z.set(m,aZ[m]); EI.set(m,(aE[m]+aI[m])/2);
    B_.set(m,b_[m]); F_.set(m,aF_[m]); E_.set(m,aE_[m]); I_.set(m,aI_[m]); Z_.set(m,aZ_[m]); EI_.set(m,(aE_[m]+aI_[m])/2);
  }
  printf("%10s %12s %12s %9s | %12s %12s | %12s %12s\n","n","model cmp/n","variant/n","ratio","model-k ln n","var-k' ln n","sizes:model","sizes:variant");
  for(long m=1000;m<=n;m*=10){ for(long q: {m, (long)(m*3.1623)}){ if(q>n) break; R ln=logl((R)q);
    R cm=(aZ[q]+q)/q, cv=(b[q]+q)/q;
    printf("%10ld %12.5Lf %12.5Lf %9.5Lf | %12.5Lf %12.5Lf | %12.5Lf %12.5Lf\n",q,cm,cv,cm/cv,cm-(R)30/17*ln,cv-(R)12/7*ln,aZ_[q]/q-(R)30/17*ln,b_[q]/q-(R)12/7*ln); } }
}
