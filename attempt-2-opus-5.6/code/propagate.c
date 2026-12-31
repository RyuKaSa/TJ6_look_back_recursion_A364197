/* Rigorous propagation of computed data. Integers only (128 bit). See notes.md, Theorem 6.
 * tau[k] <= t_k   : lower bound for the first index with a = k
 * ups[b] >= last index with a <= b
 * K(z) = max{k : tau[k] <= z} is an upper bound for a on [0,z].
 * (R1) t_{k+1} >= t_k + 1 + a(t_{k+1}-1)^2                                (record lemma)
 * (R2) a(x) <= b, z = x-1  ==>  z - K(z)^2 <= ups[b-1]                    (parent of x has value <= b-1)
 *      on [tau_k, tau_{k+1}) this gives z <= ups[b-1] + k^2, so with k the largest index with tau_k - k^2 <= ups[b-1]:
 *      ups[b] = 1 + min(ups[b-1] + k^2, tau_{k+1} - 1).
 * The program checks that tau_k - k^2 is increasing (needed for (R2)) and stops when a/(3n)^(1/3) <= RATIO is lost. */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
typedef __int128 I; static I *tau,*ups;
static double f(I x){return cbrt(3.0*(double)x);}
int main(int c,char**v){ double RATIO=c>2?atof(v[2]):2.0; long CAP=c>3?atol(v[3]):200000000L; FILE*g=fopen(v[1],"r"); char l[256]; long long N,M; if(!fgets(l,256,g)||sscanf(l,"# N=%lld M=%lld",&N,&M)!=2)return 1;
 tau=malloc(CAP*sizeof(I)); ups=malloc(CAP*sizeof(I)); static long long u[1<<17]; for(long i=0;i<=M;i++){ long long k,a,b,d; if(fscanf(g,"%lld %lld %lld %lld",&k,&a,&b,&d)!=4||k!=i)return 1; tau[i]=a; u[i]=d; } fclose(g);
 long mu=0; while(u[mu]<N-M*M-4*M-4)mu++;             /* smallest value on [N-M^2-4M-4,N]; parents of x>N with a(x-1)<=M+1 are >= N-(M+1)^2 */
 I m=0; for(long b=0;b<=mu;b++){ if(u[b]>m)m=u[b]; ups[b]=m; }   /* for b<=mu, all later indices x>N have a(x)>=1+mu */
 long K=M,B=mu,low=mu,q=0; double next=1,rmin=9,rmax=0;   /* running extremes of the bounds for a(n)/f(n), n>=N */

 for(long k=1;k<M;k++) if(tau[k+1]-(I)(k+1)*(k+1)<=tau[k]-(I)k*k && tau[k]>100000){printf("not increasing at %ld\n",k);return 1;}
 printf("N=%.6g f(N)=%.3f max a=%ld min a on the last window=%ld\n",(double)N,f(N),(long)M,mu);
 for(;;){ if(K+2>=CAP){printf("capacity\n");break;}
  I y=tau[K]>N?tau[K]:N, nt=y+1;                       /* t_{K+1}>N and t_{K+1}>=tau_K+1 */
  for(;;){ /* nt is a valid lower bound for t_{K+1}; so K(z)<=K for z<nt. Extend ups below nt, then improve nt. */
   for(;;){ I w=ups[B]; if(q<0)q=0; while(q<K&&tau[q+1]-(I)(q+1)*(q+1)<=w)q++; if(q==K&&nt-(I)(K+1)*(K+1)<=w)break; I z=w+(I)q*q; if(q<K&&tau[q+1]-1<z)z=tau[q+1]-1; z+=1; if(z>=nt-1||B+1>=CAP)break; ups[++B]=z; }
   while(low<=B&&ups[low]<nt-1){ if(ups[low]>=N){ double z=low/f(ups[low]); if(z<rmin)rmin=z; } low++; }                  /* every index y>=nt-1 has a(y)>=low */
   I n2=tau[K]+1+(I)low*low; if(n2<=nt)break; nt=n2; }
  if(nt-(I)(K+1)*(K+1)<=tau[K]-(I)K*K){printf("STOP: tau_k-k^2 not increasing at k=%ld\n",K);break;}
  tau[++K]=nt; double F=f(nt),r=K/F,s=low/F; if(s<rmin)rmin=s; if(r>rmax)rmax=r;
  if(r>RATIO){ long lo=low; while(lo>0&&ups[lo-1]>=nt-(I)(K+1)*(K+1)-1)lo--; double z4=pow((double)lo,4)/4, h=K+1+(z4-(double)nt)/((double)lo*lo); if(z4-h*h<(double)nt){printf("end condition fails\n");break;} printf("ratio %.2f lost at n=%.4g: K=%ld, a>=%ld from n-(K+1)^2 on;  L^4/4 = %.4g\n",RATIO,(double)nt,K,lo,pow((double)lo,4)/4); break; }
  if((double)nt>=next*N){ printf("N<=n<=%.3g: %.6f <= a/f <= %.6f\n",(double)nt,rmin-5e-7,rmax+5e-7); next*=10; } }
 return 0; }
