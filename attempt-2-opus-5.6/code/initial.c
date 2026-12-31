// Same recursion, but with replaced initial data on [0,N0]. Does a(n)/(3n)^(1/3) still tend to 1?
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>
static uint64_t s=88172645463325252ULL; static double U(){s^=s<<13;s^=s>>7;s^=s<<17;return (s>>11)*(1.0/9007199254740992.0);}
int main(int c,char**v){ int mode=atoi(v[1]); long N0=atol(v[2]),N=atol(v[3]); if(c>4)s+=atol(v[4])*7919; for(int i=0;i<20;i++)U();
 int32_t*a=malloc(4*(N+2)); a[0]=0;
 for(long n=1;n<=N0;n++){ double f=cbrt(3.0*n),r; 
  switch(mode){ case 0:r=f-0.5;break;                      // smooth
   case 1:r=f*(U()<0.5?0.5:2.0);break;                      // two random types
   case 2:r=f*((n&1)?2.0:0.5);break;                        // two alternating types
   case 3:r=f*exp(1.4*(2*U()-1));break;                     // wide random
   case 4:r=f*((n%3==0)?2.0:(n%3==2)?0.7:1.2);break;        // period 3 lanes
   case 5:r=sqrt(1.9*n);break;                              // near the reflection barrier
   case 6:r=1.0+0.2*f*(U()<0.9);break;                      // very low
   default:r=f;}
  long k=lround(r); if(k<1)k=1; while(k*k>2*n)k--; if(k<1)k=1; a[n]=k; }
 long bad=0,first=0; for(long n=N0;n<N;n++){ long x=n-(long)a[n]*a[n]; if(x<0)x=-x; if(x>n){bad++; if(!first)first=n; x=n;} a[n+1]=a[x]+1; }
 printf("mode %d N0 %ld undefined look-backs %ld (first %ld)\n",mode,N0,bad,first);
 for(long lo=N0;lo*2<=N;lo*=4){ double mn=1e9,mx=-1e9,s1=0,s2=0,rl=9,rh=0; for(long n=lo;n<2*lo;n++){ double f=cbrt(3.0*n),e=a[n]-f; if(e<mn)mn=e; if(e>mx)mx=e; s1+=e;s2+=e*e; double r=a[n]/f; if(r<rl)rl=r; if(r>rh)rh=r; }
  printf("  [%ld,2x) f=%.0f e: mean %.2f sd %.2f min %.1f max %.1f | ratio %.3f..%.3f\n",lo,cbrt(3.0*lo),s1/lo,sqrt(s2/lo-s1*s1/lo/lo),mn,mx,rl,rh); } }
