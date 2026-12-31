"""Independent check of propagate.c: start from the data of a SHORT run, recompute the bounds in Python
(simple, slow, straight from the two rules), and compare them with the true records of a LONG run."""
import sys
def load(p):
    L=open(p).read().split('\n'); h=L[0]; N=int(h.split('N=')[1].split()[0]); M=int(h.split('M=')[1].split(';')[0])
    R=[tuple(map(int,l.split())) for l in L[1:] if l]; return N,M,[r[1] for r in R],[r[2] for r in R],[r[3] for r in R]
N,M,t,b,u=load(sys.argv[1]); N2,M2,T,B2,U=load(sys.argv[2])
assert t==T[:M+1] and b==B2[:M+1]
mu=min(k for k in range(len(u)) if u[k]>=N-M*M-4*M-4)
ups=[]; m=0
for k in range(mu+1): m=max(m,u[k]); ups.append(m)
tau=t[:]; bad_t=bad_u=0; checked=0
while tau[-1]<N2 and len(tau)<=M2:
    K=len(tau)-1; nt=max(tau[K],N)+1
    while True:
        while True:
            w=ups[-1]
            if nt-(K+1)**2<=w: break
            # last z < nt with z-K(z)^2 <= w, by going down over the levels
            q=K
            while tau[q]-q*q>w: q-=1
            z=w+q*q if q==K else min(w+q*q,tau[q+1]-1)
            if z+1>=nt-1: break
            ups.append(z+1)
        low=next((i for i in range(len(ups)) if ups[i]>=nt-1),len(ups))
        n2=tau[K]+1+low*low
        if n2<=nt: break
        nt=n2
    assert nt-(K+1)**2>tau[K]-K*K
    tau.append(nt)
true_u=[]; m=0
for x in U: m=max(m,x); true_u.append(m)
win=min(k for k in range(len(U)) if U[k]>=N2-M2*M2-4*M2-4)   # u is final below this value
print("records compared:",len(tau)-M-1," violations tau_k<=t_k:",sum(tau[k]>T[k] for k in range(min(len(tau),M2+1))))
r=range(mu+1,min(len(ups),win)); print("last indices compared:",len(r)," violations ups_b>=u_b:",sum(ups[k]<true_u[k] for k in r))
