/* Can chosen initial data keep the errors growing? Hill climbing over the last W terms before N0 (all within +-E of (3n)^(1/3)),
 * objective: range of e at k=2*k0. Then the best data is continued WITHOUT further choice to 4*k0 and 8*k0.
 * Range proportional to k (factor 2 per doubling) is what a counterexample must sustain; the proved worst case is about k^2 (factor 4). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdint.h>
#include <time.h>
static uint64_t s; static inline uint64_t rnd(void){ s^=s<<13; s^=s>>7; s^=s<<17; return s; }
static uint16_t *a; static float *f;
static int sim(long from,long to){ for(long n=from;n<to;n++){ long x=n-(long)a[n]*a[n]; if(x<0)x=-x; if(x>n)return 0; a[n+1]=a[x]+1; } return 1; }
static double range(long hi,double*mx,double*mn){ long w=(long)(f[hi]*f[hi]); double A=-1e9,B=1e9; for(long n=hi-w;n<=hi;n++){ double e=a[n]-f[n]; if(e>A)A=e; if(e<B)B=e; } if(mx){*mx=A;*mn=B;} return A-B; }
/* smooth objective: top 20 records' height above typical plus depth of the 20 lowest, so that partial progress counts */
static double score(long hi){ long w=(long)(f[hi]*f[hi]); double q=0; for(long n=hi-w;n<=hi;n++){ double e=a[n]-f[n]; e*=e; e*=e; q+=e*e; } return pow(q/w,0.125)+0.05*range(hi,0,0); }
int main(int c,char**v){ int k0=atoi(v[1]),E=atoi(v[2]); s=atoll(v[3])*0x9E3779B97F4A7C15ull+1; double T=atof(v[4]); long N0=(long)((double)k0*k0*k0/3),W=(long)((k0+E+2)*(k0+E+2)),N8=512*N0;
 a=malloc(2*(N8+2)); f=malloc(4*(N8+2)); for(long n=0;n<=N8;n++)f[n]=cbrt(3.0*n); for(long n=0;n<=N0;n++)a[n]=(int)(f[n]+0.5);
 uint16_t*b=malloc(2*(N0+1)); for(long n=N0-W;n<=N0;n++)a[n]=(int)(f[n]+0.5)+(int)(rnd()%(2*E+1))-E;
 long H=8*N0; if(!sim(N0,H))return 1; double r0=range(N0,0,0),first=range(H,0,0),best=score(H); long it=0,acc=0; memcpy(b,a,2*(N0+1)); clock_t t0=clock();
 while((double)(clock()-t0)/CLOCKS_PER_SEC<T){ int m=1+rnd()%4; long lo=N0; for(int i=0;i<m;i++){ long p=N0-rnd()%W; a[p]=(int)(f[p]+0.5)+(int)(rnd()%(2*E+1))-E; } (void)lo; it++;
  if(sim(N0,H)){ double q=score(H); if(q>=best){ best=q; acc++; memcpy(b,a,2*(N0+1)); continue; } } memcpy(a,b,2*(N0+1)); }
 sim(N0,N8); double x1,y1,x2,y2,x4,y4,x8,y8,R1=range(H,&x1,&y1),R2=range(64*N0,&x2,&y2),R3=range(N8,&x4,&y4); (void)x8;(void)y8;
 printf("k0=%d E=%d seed=%s tries=%ld kept=%ld | range at k0 %.1f | random 2k0 %.1f | optimised: 2k0 %.1f (x%.2f) [%.1f,%.1f], then free: 4k0 %.1f (x%.2f), 8k0 %.1f (x%.2f)\n",k0,E,v[3],it,acc,r0,first,R1,R1/r0,y1,x1,R2,R2/R1,R3,R3/R2); return 0; }
