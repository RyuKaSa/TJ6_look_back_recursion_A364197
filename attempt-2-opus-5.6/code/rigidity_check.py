"""Closed lanes: h^2+1 = sum_{l=1..c}(1+b_l^2) with h = s*b+d, b_l = b+d_l for infinitely many b. Coefficients:
s^2=c, s*d=sum d_l, d^2+1=c+sum d_l^2. Cauchy-Schwarz: c*sum d_l^2 >= (sum d_l)^2 = c*d^2, so 1>=c. Search for exceptions:"""
from itertools import combinations_with_replacement as C
bad=0; seen=0
for s in range(1,4):
    c=s*s; R=range(-6,7) if c<=4 else range(-2,3)
    for ds in C(R,c):
        S=sum(ds)
        if S%s: continue
        d=S//s; seen+=1
        if d*d+1==c+sum(x*x for x in ds):
            if c>1: bad+=1
print("patterns tested:",seen," closed lanes with c>1:",bad)
# isolated (non-persistent) solutions do exist, so single coincidences are not excluded:
import math
iso=[(c,b,h) for c in range(2,30) for b in range(2,400) for h in [math.isqrt(c*(1+b*b)-1)] if h*h+1==c*(1+b*b)]
print("isolated solutions with equal b_l, 2<=c<30, b<400:",len(iso),iso[:6])
