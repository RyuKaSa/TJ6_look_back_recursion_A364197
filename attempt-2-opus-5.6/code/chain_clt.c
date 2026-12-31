/* Do the left neighbours of a chain behave like independent samples?
 * d(n) = e(n) - e(last ancestor <= N/8), for ALL n in (N/2,N]. For independent neighbours with standard deviation s,
 * d(n) = -2 sum (e(m_i-1)+1/2)/f(m_i) has standard deviation about 2 s sqrt(1/f(N/8) - 1/f(n)) and Gaussian tails. */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>
int main(int c,char**v){ long N=atol(v[1]),X=N/8; uint16_t*a=malloc(2*(N+2)); float*z=malloc(4*(N+2)); if(!a||!z)return 1; a[0]=0; z[0]=0;
 for(long n=0;n<N;n++){ long x=n-(long)a[n]*a[n]; if(x<0)x=-x; a[n+1]=a[x]+1; z[n+1]= n+1<=X ? (float)(a[n+1]-cbrt(3.0*(n+1))) : z[x]; }
 double w=0,m=0,m2=0,s=0,s2=0,m3=0,m4=0; for(long n=N/2+1;n<=N;n++){ double f=cbrt(3.0*n),e=a[n]-f,d=(e-z[n])/sqrt(1/cbrt(3.0*X)-1/f); w++; m+=d;m2+=d*d; s+=e;s2+=e*e; }
 m/=w; double sd=sqrt(m2/w-m*m),se=sqrt(s2/w-s*s/w/w); long T[7]={0}; double mx=0; for(long n=N/2+1;n<=N;n++){ double f=cbrt(3.0*n),e=a[n]-f,d=((e-z[n])/sqrt(1/cbrt(3.0*X)-1/f)-m)/sd; m3+=d*d*d;m4+=d*d*d*d; double q=fabs(d); if(q>mx)mx=q; for(int i=1;i<7;i++)if(q>i)T[i]++; }
 printf("N=%-11ld sd(e)=%.3f  normalised sd(d)=%.3f  independent prediction 2*sd(e)=%.3f  ratio %.3f  skew %.3f kurtosis %.3f max %.2f | tail/Gauss",N,se,sd,2*se,sd/2/se,m3/w,m4/w,mx);
 for(int i=1;i<6;i++)printf(" %d:%.3f",i,T[i]/w/erfc(i/sqrt(2))); printf("\n"); return 0; }
