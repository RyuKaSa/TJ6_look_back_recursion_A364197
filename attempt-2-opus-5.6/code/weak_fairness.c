/* How unfair are the neighbours of the extreme terms? c = 1: typical, c = 0: worst possible.
 * top:    records t_k (first k),  neighbours a(t_k-1),  worst = lowest e nearby
 * bottom: last occurrences u_b,   neighbours a(u_b-1),  worst = highest e nearby */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>
int main(int c,char**v){ long N=atol(v[1]); uint16_t*a=malloc(2*(N+2)); if(!a)return 1; static long t[65536],u[65536]; int M=0; a[0]=0;
 for(long n=0;n<N;n++){ long x=n-(long)a[n]*a[n]; if(x<0)x=-x; int w=a[n+1]=a[x]+1; if(w>M){M=w;t[w]=n+1;} u[w]=n+1; }
 #define E(n) (a[n]-cbrt(3.0*(n)))
 printf("k in block     typical   top   its nbrs  c_top | bottom  its nbrs  c_bottom\n");
 for(int lo=64;2*lo<=M-20;lo*=2){ double T=0,Tn=0,B=0,Bn=0,m=0; long cnt=0; int hi=2*lo<M-20?2*lo:M-20,w=hi-lo;
  for(int k=lo;k<hi;k++){ T+=E(t[k]);Tn+=E(t[k]-1);B+=E(u[k]);Bn+=E(u[k]-1); } T/=w;Tn/=w;B/=w;Bn/=w;
  long st=(t[hi]-t[lo])/2000000+1; for(long n=t[lo];n<t[hi];n+=st){m+=E(n);cnt++;} m/=cnt;
  printf("%5d-%-5d  %8.3f %6.3f %8.3f  %.3f | %6.3f %8.3f  %.3f\n",lo,hi,m,T,Tn,(Tn-B)/(m-B),B,Bn,(T-Bn)/(T-m)); } return 0; }
