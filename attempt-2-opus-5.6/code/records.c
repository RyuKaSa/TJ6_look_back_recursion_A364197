// a(n+1)=a(|n-a(n)^2|)+1 with a ring buffer: only the last max(a)^2 terms are needed.
// Output: t_k (first index with a=k), b_k=a(t_k-1), and u_b (last index <=N with a=b).
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>
#include <string.h>
int main(int c,char**v){ int64_t N=(int64_t)atof(v[1]); int lg=atoi(v[2]); int64_t R=1LL<<lg,mask=R-1; uint16_t*a=calloc(R,2);
 static int64_t t[65536],u[65536]; static int32_t b[65536]; int64_t M=0,n=0; int32_t cur=0; t[0]=0; int64_t rep=1000000;
 a[0]=0; u[0]=0;
 while(n<N){ int64_t s=(int64_t)cur*cur,x=n-s; if(__builtin_expect(x<0,0)){ x=-x; if(x>n){printf("UNDEFINED at n=%lld\n",(long long)n);return 1;} }
  if(__builtin_expect(s>=R-2,0)){printf("ring too small\n");return 1;}
  int32_t w=a[x&mask]+1; n++; a[n&mask]=w; u[w]=n; if(__builtin_expect(w>M,0)){ M=w; t[w]=n; b[w]=cur; } cur=w;
  if(__builtin_expect(n==rep,0)){ double f=cbrt(3.0*n); fprintf(stderr,"n=%.4g a=%d f=%.3f max=%lld\n",(double)n,w,f,(long long)M); rep*=2; } }
 FILE*g=fopen(v[3],"w"); fprintf(g,"# N=%lld M=%lld; columns k t_k b_k u_k(last index<=N with a=k)\n",(long long)N,(long long)M);
 for(int k=0;k<=M;k++)fprintf(g,"%d %lld %d %lld\n",k,(long long)t[k],b[k],(long long)u[k]); fclose(g); return 0; }
