// hist: comparison counts of five std::sort generations on patterned inputs, re-implemented with the
// libstdc++ loop (depth limit 2*floor(log2 n), heapsort fallback, subarrays > 16) and final insertion sort.
// A = GCC 4.4 (value pivot, median of first/mid/last-1)               [transcription]
// B = 2009 change (pivot swapped to first; samples first, mid, last-1) [transcription]
// C = r203035, Sept 2013 (samples first+1, mid, last-2)
// D = current (samples first+1, mid, last-1)  -- must equal std::sort exactly (checked on every input)
// E = D + pivot swapped to its final place
// Inputs: ascending and descending 0..n-1 (one each) and `reps` random permutations by std::shuffle with
// one std::mt19937_64 seeded 4242 + n.
// Output per input class: mean cmp/n of the installed std::sort, whether D made exactly as many comparisons,
// and per scheme mean cmp/n, mean largest partition depth (root 0) and inputs that reached the fallback.
// Usage: ./hist n reps
#include <cstdio>
#include <cstdint>
#include <cstdlib>
#include <vector>
#include <algorithm>
#include <numeric>
#include <random>
typedef uint32_t T;
static long g_cmp; static int g_max; static bool g_fb;
struct Cnt{ bool operator()(const T&a,const T&b) const { ++g_cmp; return a<b; } };
static inline bool lt(const T&a,const T&b){ ++g_cmp; return a<b; }
static inline T med_val(T a,T b,T c){ if(lt(a,b)){ if(lt(b,c)) return b; else if(lt(a,c)) return c; else return a; } else if(lt(a,c)) return a; else if(lt(b,c)) return c; else return b; }
static inline void mmf_old(T*a,T*b,T*c){ if(lt(*a,*b)){ if(lt(*b,*c)) std::iter_swap(a,b); else if(lt(*a,*c)) std::iter_swap(a,c); } else if(lt(*a,*c)) return; else if(lt(*b,*c)) std::iter_swap(a,c); else std::iter_swap(a,b); }
static inline void mmf_new(T*r,T*a,T*b,T*c){ if(lt(*a,*b)){ if(lt(*b,*c)) std::iter_swap(r,b); else if(lt(*a,*c)) std::iter_swap(r,c); else std::iter_swap(r,a);} else if(lt(*a,*c)) std::iter_swap(r,a); else if(lt(*b,*c)) std::iter_swap(r,c); else std::iter_swap(r,b); }
static inline T* upart_val(T*first,T*last,T pivot){ while(true){ while(lt(*first,pivot)) ++first; --last; while(lt(pivot,*last)) --last; if(!(first<last)) return first; std::iter_swap(first,last); ++first; } }
static inline T* upart(T*first,T*last,T*pivot){ while(true){ while(lt(*first,*pivot)) ++first; --last; while(lt(*pivot,*last)) --last; if(!(first<last)) return first; std::iter_swap(first,last); ++first; } }
static void loop(T*first,T*last,int lim,int depth,int S){
  while(last-first>16){
    if(lim==0){ std::partial_sort(first,last,last,Cnt()); g_fb=true; return; }
    --lim; if(depth>g_max) g_max=depth;
    T* mid=first+(last-first)/2; T* cut;
    if(S==0) cut=upart_val(first,last,med_val(*first,*mid,*(last-1)));
    else if(S==1){ mmf_old(first,mid,last-1); cut=upart(first+1,last,first); }
    else if(S==2){ mmf_new(first,first+1,mid,last-2); cut=upart(first+1,last,first); }
    else { mmf_new(first,first+1,mid,last-1); cut=upart(first+1,last,first); }
    if(S==4){ std::iter_swap(first,cut-1); loop(cut,last,lim,depth+1,S); last=cut-1; }
    else { loop(cut,last,lim,depth+1,S); last=cut; }
    ++depth; } }
static void ins(T*first,T*last){ // libstdc++ __final_insertion_sort
  auto uli=[](T*l){ T v=*l; T*n=l; --n; while(lt(v,*n)){ *l=*n; l=n; --n; } *l=v; };
  auto isort=[&](T*f,T*l){ if(f==l) return; for(T*i=f+1;i!=l;++i){ if(lt(*i,*f)){ T v=*i; std::move_backward(f,i,i+1); *f=v; } else uli(i); } };
  if(last-first>16){ isort(first,first+16); for(T*i=first+16;i!=last;++i) uli(i); } else isort(first,last); }
static void mysort(std::vector<T>&a,int S){ long n=a.size(); int L=2*(63-__builtin_clzl((unsigned long)n)); loop(a.data(),a.data()+n,L,0,S); ins(a.data(),a.data()+n); }
int main(int argc,char**argv){ long n=atol(argv[1]); int reps=atoi(argv[2]); std::mt19937_64 g(4242+n);
  const char* pn[]={"ascending","descending","random"}; const char* sn[]={"A gcc4.4","B 2009","C last-2","D current","E final-place"};
  printf("n=%ld limit=%d\n",n,2*(63-__builtin_clzl((unsigned long)n)));
  for(int p=0;p<3;p++){ int R=p==2?reps:1; double c[5]={0},d[5]={0}; int fb[5]={0}; double cs=0; bool same=true;
    for(int r=0;r<R;r++){ std::vector<T> a(n); std::iota(a.begin(),a.end(),0); if(p==1) std::reverse(a.begin(),a.end()); if(p==2) std::shuffle(a.begin(),a.end(),g);
      std::vector<T> s=a; g_cmp=0; std::sort(s.begin(),s.end(),Cnt()); long cstd=g_cmp; cs+=(double)cstd/n;
      for(int S=0;S<5;S++){ std::vector<T> b=a; g_cmp=0; g_max=0; g_fb=false; mysort(b,S); if(!std::is_sorted(b.begin(),b.end())){ printf("NOT SORTED %d\n",S); return 1; }
        c[S]+=(double)g_cmp/n; d[S]+=g_max; fb[S]+=g_fb; if(S==3&&g_cmp!=cstd) same=false; } }
    printf("%-10s std::sort %.2f  (D==std::sort exactly: %s)\n",pn[p],cs/R,same?"yes":"NO");
    for(int S=0;S<5;S++) printf("   %-14s cmp/n %6.2f  max depth %5.1f  fallback %d/%d\n",sn[S],c[S]/R,d[S]/R,fb[S],R); }
}
