/* What precedes a record? For the records k in the last part of the run, the average of e(n)=a(n)-(3n)^(1/3)
 * along the tower  t-1, t-2, t-3, ... and at the point t-1-j compared with a random point. */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>
int main(int c,char**v){ long N=atol(v[1]); uint16_t*a=malloc(2*(N+2)); a[0]=0; int M=0; static long t[65536]; for(long n=0;n<N;n++){ long x=n-(long)a[n]*a[n]; if(x<0)x=-x; a[n+1]=a[x]+1; if(a[n+1]>M){M=a[n+1];t[M]=n+1;} }
 printf("records k in [%d,%d]\n offset j   mean e(t_k-j)   sd\n",M/4,M); for(int j=-3;j<=8;j++){ double s=0,q=0; int w=0; for(int k=M/4;k<=M;k++){ long n=t[k]-j; if(n>N)continue; double e=a[n]-cbrt(3.0*n); s+=e;q+=e*e;w++; } printf("%5d %12.3f %10.3f\n",j,s/w,sqrt(q/w-s*s/w/w)); }
 double s=0,q=0; long w=0; for(long n=t[M/4];n<=N;n+=7){ double e=a[n]-cbrt(3.0*n); s+=e;q+=e*e;w++; } printf("typical %10.3f %10.3f\n",s/w,sqrt(q/w-s*s/w/w)); }
