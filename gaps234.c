// Erdős #234 finite census: exact counts #{n<=pi(X): (p_{n+1}-p_n) < c log n}
// for c=j/10, j=1..30, and decade checkpoints. Segmented odd-only sieve.
// d_n < c log n  <=>  n >= floor(exp(d_n/c))+1 =: T(d_n,c)  (thresholds.h,
// generated at 50-digit precision, capped at 1e13 > pi(10^11)).
// Usage: gaps234 X
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
#include "thresholds.h"
static int cmp64(const void*a,const void*b){uint64_t x=*(uint64_t*)a,y=*(uint64_t*)b;return (x>y)-(x<y);}
static const uint64_t PI10[12]={0,4,25,168,1229,9592,78498,664579,5761455,50847534ULL,455052511ULL,4118054813ULL};
int main(int argc,char**argv){
  uint64_t X=strtoull(argv[1],NULL,10);
  uint64_t Xlim=X+100000;
  // collect thresholds
  uint64_t *ths=malloc(sizeof(uint64_t)*801*30); int nth=0;
  for(int d=1;d<=800;d++)for(int j=0;j<30;j++){uint64_t t=THRESH[d][j]; if(t<=5000000000ULL) ths[nth++]=t;}
  qsort(ths,nth,sizeof(uint64_t),cmp64);
  int u=0; for(int i=0;i<nth;i++) if(i==0||ths[i]!=ths[i-1]) ths[u++]=ths[i]; nth=u;
  uint64_t *snap=calloc((size_t)nth*801,sizeof(uint64_t));
  uint64_t decade[12][801]; memset(decade,0,sizeof(decade));
  uint64_t gapcount[801]={0};
  int th_idx=0;
  // thresholds T=1: prefix before n=1 is empty, snapshot zeros already
  while(th_idx<nth && ths[th_idx]<=1) th_idx++;
  uint64_t seg=1<<(argc>2?atoi(argv[2]):20);
  uint64_t lim=(uint64_t)sqrt((double)Xlim)+1;
  char *small=malloc(lim+1); memset(small,1,lim+1);
  uint64_t *primes=malloc(sizeof(uint64_t)*1000000); int np=0;
  for(uint64_t i=2;i<=lim;i++) if(small[i]){primes[np++]=i; if(i*i<=lim) for(uint64_t j=i*i;j<=lim;j+=i) small[j]=0;}
  char *buf=malloc(seg);
  uint64_t pi_=0, prev=0, maxgap=0, maxgap_at=0;
  unsigned __int128 sumd=0,sumd2=0;
  int done=0;
  // prime 2
  pi_=1; prev=2;
  for(uint64_t low=3; low<=Xlim && !done; low+=2*seg){
    uint64_t high=low+2*seg-2; if(high>Xlim)high=Xlim;
    uint64_t cnt=(high-low)/2+1; memset(buf,1,cnt);
    for(int i=1;i<np;i++){uint64_t p=primes[i]; if(p*p>high)break;
      uint64_t start=p*p; if(start<low){uint64_t r=low%p;start=low+((p-r)%p);if((start&1)==0)start+=p;}
      for(uint64_t j=start;j<=high;j+=2*p)buf[(j-low)/2]=0;}
    for(uint64_t i=0;i<cnt && !done;i++) if(buf[i]){
      uint64_t p=low+2*i;
      uint64_t n=pi_; // gap index: d_n = p-prev, n=pi_ before increment
      uint64_t d=p-prev;
      if(prev<=X){ // gap n with p_n=prev<=X counts; stop after first prev>X handled below
        if(d>800){fprintf(stderr,"gap too large %llu\n",(unsigned long long)d);return 1;}
        gapcount[d]++; sumd+=d; sumd2+=(unsigned __int128)d*d;
        if(d>maxgap){maxgap=d;maxgap_at=prev;}
        while(th_idx<nth && ths[th_idx]==n+1){
          memcpy(&snap[(size_t)th_idx*801],gapcount,sizeof(gapcount)); th_idx++;}
        for(int k=1;k<=11;k++) if(PI10[k]==n) memcpy(decade[k],gapcount,sizeof(gapcount));
      }
      pi_++; prev=p;
      if(prev>X && pi_>2){
        // we have processed gap pi(X) when prev was last prime <=X;
        // next iteration would have prev>X: stop now if p>X and previous prime <=X was handled
        // Actually gap just processed had p_n <= X iff the prime before p <= X.
        // We stop when p>X: all gaps n<=pi(X) done.
        if(p>X) done=1;
      }
    }
  }
  uint64_t N=0; for(int d=1;d<=800;d++)N+=gapcount[d];
  printf("X=%llu N=pi(X)=%llu maxgap=%llu at %llu sumd=%llu\n",(unsigned long long)X,
    (unsigned long long)N,(unsigned long long)maxgap,(unsigned long long)maxgap_at,(unsigned long long)sumd);
  // counts at decades and final
  for(int k=1;k<=11;k++){
    uint64_t Nk=PI10[k]; if(Nk>N) continue;
    printf("DECADE k=%d N=%llu counts:",k,(unsigned long long)Nk);
    for(int j=0;j<30;j++){
      uint64_t c=0;
      for(int d=1;d<=800;d++){
        uint64_t T=THRESH[d][j];
        uint64_t prefix=0;
        if(T<=1) prefix=0;
        else if(T>Nk+1) prefix=decade[k][d];
        else {
          // find snapshot for T
          uint64_t *key=&T; uint64_t *pos=bsearch(key,ths,nth,sizeof(uint64_t),cmp64);
          if(pos) prefix=snap[(size_t)(pos-ths)*801+d];
          else prefix=decade[k][d]; // T>5e9 capped, not here
        }
        c+=decade[k][d]-prefix;
      }
      printf(" %llu",(unsigned long long)c);
    }
    printf("\n");
  }
  printf("FINAL counts c=0.1..3.0:");
  for(int j=0;j<30;j++){
    uint64_t c=0;
    for(int d=1;d<=800;d++){
      uint64_t T=THRESH[d][j]; uint64_t prefix;
      if(T<=1)prefix=0; else if(T>N+1)prefix=gapcount[d];
      else {uint64_t*pos=bsearch(&T,ths,nth,sizeof(uint64_t),cmp64); prefix=pos?snap[(size_t)(pos-ths)*801+d]:gapcount[d];}
      c+=gapcount[d]-prefix;
    }
    printf(" %llu",(unsigned long long)c);
  }
  printf("\nGAPHIST");
  for(int d=1;d<=800;d++) if(gapcount[d]) printf(" %d:%llu",d,(unsigned long long)gapcount[d]);
  printf("\n");
  return 0;
}
