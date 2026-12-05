# Numerical checks for Appendix C (Section 9.1). No arguments; random.seed(1). Output: counts of violations.
import math, itertools, random
# (1) Bounds from Robbins' form of Stirling's formula (proof of Lemma 7), 1 <= v < u < 400:
#     sqrt(u/(9 v (u-v))) e^{uH} <= C(u,v) <= sqrt(u/(2 pi v (u-v))) e^{uH}
def H(z): return -z*math.log(z)-(1-z)*math.log(1-z)
bad=0
for u in range(2,400):
    for v in range(1,u):
        e=math.exp(u*H(v/u)); c=math.comb(u,v)
        if not (math.sqrt(u/(9*v*(u-v)))*e <= c*(1+1e-12) and c <= math.sqrt(u/(2*math.pi*v*(u-v)))*e*(1+1e-12)): bad+=1
print("Stirling bounds violated:",bad)
# (2) Lemma 7 (local bound for the hypergeometric law) on 40000 random triples (N, lam, n), N <= 600: if all
#     four expected cells are >= 2 then max_t P(X=t) <= (6/pi) sqrt(N^3/(lam (N-lam) n (N-n))); also checks
#     that the mode t* is within 1 of the mean lam n / N.
def pmf_max(N,lam,n):
    lo=max(0,n-(N-lam)); hi=min(n,lam); d=math.comb(N,n)
    return max(math.comb(lam,t)*math.comb(N-lam,n-t)/d for t in range(lo,hi+1))
random.seed(1); worst=0; viol=0; mode_bad=0; cnt=0
for _ in range(40000):
    N=random.randint(8,600); lam=random.randint(1,N-1); n=random.randint(1,N-1)
    cells=[lam*n/N, lam*(N-n)/N, (N-lam)*n/N, (N-lam)*(N-n)/N]
    if min(cells)<2: continue
    cnt+=1
    b=(6/math.pi)*math.sqrt(N**3/(lam*(N-lam)*n*(N-n))); mx=pmf_max(N,lam,n)
    worst=max(worst,mx/b); viol+= mx>b
    tstar=((n+1)*(lam+1))//(N+2)
    if abs(tstar-lam*n/N)>=1: mode_bad+=1
print("local bound: cases",cnt,"violations",viol,"largest ratio pmf/bound %.3f"%worst,"| mode further than 1 from mean:",mode_bad)
# (3) Lemma 5 (landing) by enumeration, m = 7, 8, 9, maximum at every index 0..m-2: if S2 moves the maximum
#     (x < c), then p' = number of large positions strictly between x and j, and j is the (c-x)-th small
#     position to the right of x. step_trace returns the array after S1, the array after S2, and the cut c.
def step_trace(A):
    A=list(A); m=len(A); M=m//2; a,b,c=1,M,m-1
    if A[a]<A[b]: q = b if A[b]<A[c] else (c if A[a]<A[c] else a)
    elif A[a]<A[c]: q=a
    elif A[b]<A[c]: q=c
    else: q=b
    A[0],A[q]=A[q],A[0]; B=list(A); i,j=1,m
    while True:
        while A[i]<A[0]: i+=1
        j-=1
        while A[0]<A[j]: j-=1
        if not (i<j): return B,A,i
        A[i],A[j]=A[j],A[i]; i+=1
bad=0; tot=0
for m in (7,8,9):
    for p in range(m-1):
        for pp in itertools.permutations(range(m-1)):
            A=pp[:p]+(m-1,)+pp[p:]; B,O,c=step_trace(A); v=B[0]; x=B.index(m-1); j=O.index(m-1)
            if x<c:
                tot+=1
                if j-c != sum(1 for u in range(x+1,j) if B[u]>v): bad+=1
                w=c-x; smalls=[u for u in range(x+1,m) if B[u]<v]
                if smalls[w-1]!=j: bad+=1
print("Lemma 5 identity: moved cases",tot,"violations",bad)
# The last line (fit of the p = M column) is not used by the paper.
print("fit of the p = M column:", [round(z/(mm**(1/3)-17**0.5),2) for z,mm in ((17.5,1000),(37.0,4000),(64.6,16000))])
