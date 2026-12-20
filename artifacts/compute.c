#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>
int main(int c,char**v){ long N=atol(v[1]); uint16_t*a=malloc(2*(N+2)); a[0]=0;
 double lo=9,hi=0,dlo=1e9,dhi=-1e9; long next=1000;
 for(long n=0;n<N;n++){ long x=n-(long)a[n]*a[n]; if(x<0)x=-x; a[n+1]=a[x]+1;
  double f=cbrt(3.0*(n+1)); double r=a[n+1]/f,d=a[n+1]-f; if(r<lo)lo=r; if(r>hi)hi=r; if(d<dlo)dlo=d; if(d>dhi)dhi=d;
  if(n+1==next){ printf("n=%ld a=%d f=%.2f ratio[%.4f,%.4f] diff[%.2f,%.2f]\n",n+1,a[n+1],f,lo,hi,dlo,dhi); fflush(stdout); lo=9;hi=0;dlo=1e9;dhi=-1e9; next*=2; if(next>N)next=N;}
 } }
