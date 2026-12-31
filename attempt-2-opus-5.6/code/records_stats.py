"""D_k = k - b_k, b_k = a(t_k - 1): the conjecture holds iff D_k = o(k) for almost all k (notes.md, Theorem 3)."""
import sys, math, collections
R=[tuple(map(int,l.split())) for l in open(sys.argv[1]) if l[0]!='#']
t=[r[1] for r in R]; b=[r[2] for r in R]; M=len(R)-1; D=[k-b[k] for k in range(M+1)]
print("block of k        mean D   sd D  min max | gap=0  D_k=D_(k-1) | corr(D_k,D_(k-1)) | max a - f(t_k)")
lo=16
while lo<=M:
    I=range(lo,min(2*lo,M+1)); n=len(I); m=sum(D[k] for k in I)/n; v=sum((D[k]-m)**2 for k in I)/n
    c=sum((D[k]-m)*(D[k-1]-m) for k in I)/n/v
    g=sum(t[k]-t[k-1]-1-b[k]**2==0 for k in I)/n; s=sum(D[k]==D[k-1] for k in I)/n
    x=[k-(3*t[k])**(1/3) for k in I]
    print(f"{lo:6d}-{I[-1]:6d}  {m:8.3f} {v**.5:6.3f} {min(D[k] for k in I):4d} {max(D[k] for k in I):3d} | {g:.3f}  {s:.3f} | {c:6.3f} | {min(x):.2f}..{max(x):.2f}")
    lo*=2
I=range(M//2,M+1); print("D distribution, last block:",sorted(collections.Counter(D[k] for k in I).items()))
