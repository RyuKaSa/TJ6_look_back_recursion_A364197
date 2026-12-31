/* D(q) = number of n<=N in the subtree of q (q included). Exact identities (checked below):
 *   sum_{1<=q<=N} D(q) = sum_{n<=N} a(n),    sum_{1<=q<=N} D(q)*(q-P(q)) = N(N+1)/2,   q-P(q) = 1+a(q-1)^2 without reflection.
 * "Fair sampling" = the D-weighted mean of e(q-1) equals the plain mean of e(q-1) in the same window. */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>
int main(int c,char**v){ long N=atol(v[1]); uint16_t*a=malloc(2*(N+2)); uint32_t*D=malloc(4*(N+2)); if(!a||!D)return 1; a[0]=0; long refl=0;
 for(long n=0;n<N;n++){ long x=n-(long)a[n]*a[n]; if(x<0){x=-x;refl++;} a[n+1]=a[x]+1; }
 for(long n=0;n<=N;n++)D[n]=1;
 for(long n=N;n>=1;n--){ long x=n-1-(long)a[n-1]*a[n-1]; if(x<0)x=-x; D[x]+=D[n]; }
 __int128 s1=0,s2=0,s3=0; for(long q=1;q<=N;q++){ long x=q-1-(long)a[q-1]*a[q-1]; if(x<0)x=-x; s1+=D[q]; s2+=(__int128)D[q]*(q-x); s3+=a[q]; }
 printf("N=%ld reflections=%ld  identity 1: %s  identity 2: %s\n",N,refl,s1==s3?"ok":"FAILS",s2==(__int128)N*(N+1)/2?"ok":"FAILS");
 printf("  window q in        mean D  cv(D)  frac D=1 | mean e(q-1)  D-weighted  bias   +-(1 sigma) | bias of e(q)   sd e\n");
 for(long lo=N/512;lo*2<=N/2;lo*=4){ double w=0,W=0,W2=0,m=0,M=0,mq=0,Mq=0,q2=0,one=0;
  for(long q=lo;q<2*lo;q++){ double f=cbrt(3.0*q),e1=a[q-1]-f,e0=a[q]-f,d=D[q]; w++;W+=d;W2+=d*d;m+=e1;M+=d*e1;mq+=e0;Mq+=d*e0;q2+=e1*e1;one+=(D[q]==1); }
  double sd=sqrt(q2/w-m*m/w/w),cv=sqrt(W2/w*w*w/W/W-1); printf("  [%.2e,%.2e) %9.1f %6.2f %6.3f | %9.4f %10.4f %8.4f %8.4f | %8.4f %8.3f\n",(double)lo,2.0*lo,W/w,cv,one/w,m/w,M/W,M/W-m/w,sd*sqrt(1+cv*cv)/sqrt(w),Mq/W-mq/w,sd); } return 0; }
