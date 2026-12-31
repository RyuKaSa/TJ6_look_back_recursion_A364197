"""Exact range of e(n)=a(n)-(3n)^(1/3) over n0 < n <= N. For a fixed value, e decreases with n, so over a value's occurrences the maximum of e is
at the first and the minimum at the last. Values first seen before n0 are handled by listing the terms up to 200000 directly."""
import sys
from decimal import Decimal as D, getcontext
getcontext().prec=40
f=lambda n:float((D(3*n))**(D(1)/3))
L=open(sys.argv[1]).read().split('\n'); N=int(L[0].split('N=')[1].split()[0]); R=[tuple(map(int,l.split())) for l in L[1:] if l]
n1=200000; a=[0]
for n in range(n1): a.append(a[abs(n-a[n]**2)]+1)
for n0 in (1000,100000):
    lo=min((a[n]-f(n),n) for n in range(n0+1,n1+1)); hi=max((a[n]-f(n),n) for n in range(n0+1,n1+1))
    lo=min([lo]+[(k-f(u),u) for k,t,b,u in R if u>n1]); hi=max([hi]+[(k-f(t),t) for k,t,b,u in R if t>n1])
    print(f"{n0} < n <= {N:.4g}:  min e = {lo[0]:.3f} at n = {lo[1]},  max e = {hi[0]:.3f} at n = {hi[1]}")
