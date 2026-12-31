"""The open steps of the published reductions, tested on the exact records (k, t_k, b_k=a(t_k-1))."""
import sys
R=[tuple(map(int,l.split())) for l in open(sys.argv[1]) if l[0]!='#']; M=len(R)-1; b=[r[2] for r in R]; t=[r[1] for r in R]
print("records:",M," last index:",t[-1])
print("largest k with b_k < k/2 (a failure of a(n)^2<=2n needs many such k):",max(k for k in range(1,M+1) if 2*b[k]<k))
for j in (3,5,10): print(f"largest k with k-b_k > {j}:",max((k for k in range(1,M+1) if k-b[k]>j),default=None))
J=max(range(1,M+1),key=lambda k:k-b[k]); print("largest record jump k-b_k:",J-b[J],"at k =",J)
for K in (2,5,20):   # Qwert-ly's H2: #{records below (KM)^3 with jump > M} <= M
    f=[]                          # jumps are <= J0, so only M <= J0 can fail
    J0=max(k-b[k] for k in range(1,M+1))
    for m in range(1,min(M//K,J0+1)):
        if sum(1 for k in range(1,M+1) if t[k]<=(K*m)**3 and k-b[k]>m)>m: f.append(m)
    print(f"H2 with K={K}: fails for M in",f)
s=0; out=[]
for k in range(1,M+1):
    s+=k-b[k]
    if k in (10,100,1000,2000,M): out.append(f"{k}:{s/k**2:.5f}")
print("average deficit  sum(k-b_k)/K^2  at K =",'  '.join(out))
