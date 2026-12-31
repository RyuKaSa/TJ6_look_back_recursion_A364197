// Tests of the "frozen error" picture. e(n)=a(n)-(3n)^(1/3).
// 1) mean of e given the phase (3n)^(1/3) mod 1;  2) drift e(n)-e(ancestor of n at scale n/8);  3) neighbour average along orbits.
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>
int main(int c,char**v){ long N=atol(v[1]); uint16_t*a=malloc(2*(N+2)); a[0]=0; for(long n=0;n<N;n++){ long x=n-(long)a[n]*a[n]; if(x<0)x=-x; a[n+1]=a[x]+1; }
 for(long lo=N/4096;lo*2<=N;lo*=8){ double s[10]={0},w[10]={0}; for(long n=lo;n<2*lo;n++){ double f=cbrt(3.0*n); int p=(int)(10*(f-floor(f))); s[p]+=a[n]-f; w[p]++; }
  printf("n~%ld mean e by phase:",lo); for(int p=0;p<10;p++)printf(" %.3f",s[p]/w[p]); printf("\n");
  // drift over one factor 8 of n (factor 2 of f), for sampled n
  double m=0,m2=0,mx=0; long cnt=0; for(long n=2*lo-1;n>lo;n-=(lo/400000)+1){ long x=n; while(x>n/8){ long y=x-1; x=y-(long)a[y]*a[y]; } double d=(a[n]-cbrt(3.0*n))-(a[x]-cbrt(3.0*x)); m+=d;m2+=d*d; if(fabs(d)>mx)mx=fabs(d); cnt++; }
  printf("   drift of e over a factor 8 in n: mean %.4f sd %.4f max|.| %.3f  sd*sqrt(f) %.2f\n",m/cnt,sqrt(m2/cnt-m*m/cnt/cnt),mx,sqrt(m2/cnt-m*m/cnt/cnt)*sqrt(cbrt(3.0*lo))); } }
