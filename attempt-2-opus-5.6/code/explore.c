// Statistics of a(n+1)=a(|n-a(n)^2|)+1 by dyadic scale: error histogram, lag correlations, runs, children.
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>
#include <string.h>
int main(int c,char**v){ long N=atol(v[1]); uint16_t*a=malloc(2*(N+2)); a[0]=0;
 for(long n=0;n<N;n++){ long x=n-(long)a[n]*a[n]; if(x<0)x=-x; if(x>n){printf("UNDEFINED %ld\n",n);return 1;} a[n+1]=a[x]+1; }
 for(long lo=1000;lo*2<=N;lo*=8){ long hi=lo*2; long W=hi-lo; double s=0,s2=0,mn=99,mx=-99; long h[41]={0}; double cor[13]={0}; long run[64]={0},maxrun=0,r=1; long ch[8]={0};
  double *e=malloc(sizeof(double)*W); 
  for(long i=0;i<W;i++){ e[i]=a[lo+i]-cbrt(3.0*(lo+i)); s+=e[i]; s2+=e[i]*e[i]; if(e[i]<mn)mn=e[i]; if(e[i]>mx)mx=e[i]; int b=(int)floor(e[i]+20.5); if(b>=0&&b<41)h[b]++; }
  double m=s/W,var=s2/W-m*m;
  for(int L=1;L<=12;L++){ double q=0; for(long i=L;i<W;i++)q+=(e[i]-m)*(e[i-L]-m); cor[L]=q/W/var; }
  long nr=0; for(long i=1;i<W;i++){ if(a[lo+i]==a[lo+i-1])r++; else { run[r<63?r:63]++; if(r>maxrun)maxrun=r; r=1; nr++; } }
  // children count: number of j with a(q+j^2)=j
  long cnt=W/8>2000000?2000000:W/8; double sc=0,sce=0; for(long i=0;i<cnt;i++){ long q=lo+i; int k=0; double f=cbrt(3.0*q); for(int j=(int)(f*0.7);j<f*1.6+12;j++){ long y=q+(long)j*j; if(y<=N&&a[y]==j)k++; } ch[k<7?k:7]++; sc+=k; sce+=k*(e[i]-m);} 
  printf("n in [%ld,%ld) f~%.0f mean %.4f sd %.4f min %.2f max %.2f maxrun %ld\n  hist(e):",lo,hi,cbrt(3.0*lo),m,sqrt(var),mn,mx,maxrun);
  for(int b=12;b<=27;b++)printf(" %d:%.4f",b-20,(double)h[b]/W); printf("\n  lagcor:"); for(int L=1;L<=12;L++)printf(" %.4f",cor[L]); printf("\n  runs:"); for(int i=1;i<=16;i++)printf(" %.5f",(double)run[i]/nr); printf("\n  children:"); for(int i=0;i<8;i++)printf(" %.4f",(double)ch[i]/cnt); printf(" mean %.4f cov(ch,e) %.4f\n",sc/cnt,sce/cnt); free(e); fflush(stdout);} }
