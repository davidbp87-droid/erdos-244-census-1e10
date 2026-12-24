#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
int main(int argc,char**argv){
 long long X=atoll(argv[1]);
 // shifts floor(3^k/2^k) exact via __int128 (k<=60: 3^60<2^96, 2^60 fits)
 long long shifts[128]; int ns=0;
 unsigned __int128 p3=1,p2=1;
 for(int k=0;;k++){unsigned __int128 v=p3/p2; if(v>(unsigned __int128)X)break;
  long long s=(long long)v; int dup=0; for(int i=0;i<ns;i++)if(shifts[i]==s)dup=1;
  if(!dup)shifts[ns++]=s; p3*=3;p2*=2;}
 printf("shifts=%d max=%lld\n",ns,shifts[ns-1]);
 // prime bitset over [0,X], bit n
 size_t words=(X+64)/64;
 uint64_t *prime=calloc(words,8), *rep=calloc(words,8);
 // odd sieve into prime bits
 long long lim=sqrt((double)X)+1;
 char *comp=calloc(lim+1,1); long long *pr=malloc((lim+1)*8); int np=0;
 for(long long i=2;i<=lim;i++)if(!comp[i]){pr[np++]=i; if(i*i<=lim)for(long long j=i*i;j<=lim;j+=i)comp[j]=1;}
 const long long SEG=1<<20; unsigned char *seg=malloc(SEG);
 prime[2>>6]|=1ULL<<(2&63);
 long long pi=1;
 for(long long low=3;low<=X;low+=2*SEG){
  long long high=low+2*SEG-2; if(high>X)high=X; long long cnt=(high-low)/2+1;
  memset(seg,1,cnt);
  for(int i=1;i<np;i++){long long p=pr[i]; if(p*p>high)break;
   long long start=(low+p-1)/p*p; if(start<p*p)start=p*p; if((start&1)==0)start+=p;
   for(long long j=start;j<=high;j+=2*p)seg[(j-low)/2]=0;}
  for(long long i=0;i<cnt;i++)if(seg[i]){long long n=low+2*i;prime[n>>6]|=1ULL<<(n&63);pi++;}
 }
 printf("pi=%lld\n",pi);fflush(stdout);
 for(int i=0;i<ns;i++){long long s=shifts[i]; size_t wsh=s>>6; int bsh=s&63;
  for(size_t w=words;w-->0;){uint64_t v=0;
   if(w>=wsh){v=prime[w-wsh]<<bsh; if(bsh&&w>wsh)v|=prime[w-wsh-1]>>(64-bsh);}
   rep[w]|=v;}
  printf("shift %lld done\n",s);fflush(stdout);}
 // mask bits > X and bit0
 for(long long n=X+1;n<(long long)words*64;n++)rep[n>>6]&=~(1ULL<<(n&63));
 rep[0]&=~1ULL;
 long long ck=1000;
 long long cum=0; size_t wi=0;
 // counts at powers of 10 and X: iterate words once
 long long targets[16];int nt=0; for(long long t=1000;t<X;t*=10)targets[nt++]=t; targets[nt++]=X;
 int ti=0;
 for(size_t w=0;w<words;w++){
  while(ti<nt && targets[ti]<(long long)(w+1)*64){
   long long t=targets[ti]; uint64_t mask=(t%64==63)?~0ULL:((1ULL<<((t%64)+1))-1);
   long long c=cum+__builtin_popcountll(rep[w]&mask);
   printf("CKPT X=%lld count=%lld\n",t,c);ti++;}
  cum+=__builtin_popcountll(rep[w]);
 }
 while(ti<nt){printf("CKPT X=%lld count=%lld\n",targets[ti],cum);ti++;}
 printf("DONE X=%lld count=%lld\n",X,cum);
 return 0;
}
