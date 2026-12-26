// Erdős #234 -- SECOND, separately written full-range program (follow-up
// 2026-12-26, reviewer o4vh56 did not recompute the 10^11 row).
//
// Deliberately different from gaps234.c:
//  * bit-packed odd-only segment (2^22 odds) with stored next-multiple
//    offsets per sieving prime (gaps234.c: byte array, start recomputed);
//  * counting by a difference array: a gap d at index n contributes to all
//    c=j/10 with j >= jmin(d,n); we do diff[jmin]++ (O(1) per gap) and
//    prefix-sum at checkpoints. gaps234.c snapshots the whole gap
//    histogram at every threshold and subtracts.
//  * jmin(d,n) tracked by a monotone pointer per gap size d.
//  * threshold table thresholds_alt.h regenerated independently at
//    60-digit precision (gen_thresholds_alt.py) and checked entry-by-entry
//    against the original thresholds.h by check_thresholds.py.
// Usage: gaps234_alt X     (X = 100000000000 for the published range)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
#include "thresholds_alt.h"

static const uint64_t PI10[12]={0,4,25,168,1229,9592,78498,664579,5761455,50847534ULL,455052511ULL,4118054813ULL};
static uint64_t diffarr[30];
static int ptr_[801];            // jmin(d, current n), 30 = contributes nowhere
static uint64_t gapcount[801];
static uint64_t maxgap, maxgap_at;
static unsigned __int128 sumd;

static void print_counts(const char*tag,int k,uint64_t N,uint64_t pn,uint64_t pn1){
  printf("%s k=%d N=%llu pn=%llu pn1=%llu counts:",tag,k,
    (unsigned long long)N,(unsigned long long)pn,(unsigned long long)pn1);
  uint64_t run=0;
  for(int j=0;j<30;j++){ run+=diffarr[j]; printf(" %llu",(unsigned long long)run); }
  printf("\n"); fflush(stdout);
}

int main(int argc,char**argv){
  if(argc<2){ fprintf(stderr,"usage: gaps234_alt X\n"); return 1; }
  uint64_t X=strtoull(argv[1],NULL,10);
  uint64_t Xlim=X+1000000;                    // need p_{pi(X)+1}
  uint64_t lim=(uint64_t)sqrt((double)Xlim)+2;
  char *comp=calloc(lim+1,1);
  uint32_t *primes=malloc(sizeof(uint32_t)*400000); int np=0;
  for(uint64_t i=2;i<=lim;i++) if(!comp[i]){
    primes[np++]=(uint32_t)i;
    if(i*i<=lim) for(uint64_t j=i*i;j<=lim;j+=i) comp[j]=1;
  }
  uint64_t *next_mult=malloc(sizeof(uint64_t)*np);
  for(int i=0;i<np;i++){ uint64_t p=primes[i]; next_mult[i]=p*p; }
  for(int d=0;d<=800;d++) ptr_[d]=30;
  memset(diffarr,0,sizeof(diffarr)); memset(gapcount,0,sizeof(gapcount));
  maxgap=0; maxgap_at=0; sumd=0;

  const uint64_t SEG_ODDS=1ULL<<22;
  uint8_t *bits=malloc(SEG_ODDS/8);
  uint64_t pi_count=1, prev=2;                // p_1 = 2 already seen
  int done=0;
  for(uint64_t low=3; low<=Xlim && !done; low+=2*SEG_ODDS){
    uint64_t high=low+2*SEG_ODDS-2; if(high>Xlim) high=Xlim;
    uint64_t cnt=(high-low)/2+1;
    memset(bits,0xFF,(cnt+7)/8);
    for(int i=1;i<np;i++){
      uint64_t p=primes[i]; uint64_t m=next_mult[i];
      if(m<low){
        uint64_t r=low%p; m=low+((p-r)%p); if(!(m&1)) m+=p;
        if(m<p*p) m=p*p;
      }
      for(; m<=high; m+=2*p){
        uint64_t idx=(m-low)/2;
        bits[idx>>3] &= ~(1u<<(idx&7));
      }
      next_mult[i]=m;
    }
    for(uint64_t idx=0; idx<cnt && !done; idx++){
      if(!(bits[idx>>3] & (1u<<(idx&7)))) continue;
      uint64_t p=low+2*idx;
      uint64_t n=pi_count;                    // gap d_n = p - prev
      uint64_t d=p-prev;
      if(prev<=X){
        if(d>800){ fprintf(stderr,"gap too large %llu\n",(unsigned long long)d); return 1; }
        gapcount[d]++; sumd+=d;
        if(d>maxgap){ maxgap=d; maxgap_at=prev; }
        int j=ptr_[d];
        while(j>0 && THRESH_ALT[d][j-1]<=n) j--;
        ptr_[d]=j;
        if(j<30) diffarr[j]++;
        for(int k=1;k<=11;k++)
          if(PI10[k]==n && n<=4118054813ULL)
            print_counts("DECADE",k,n,prev,p);
      }
      pi_count++; prev=p;
      if(p>X) done=1;                         // gap pi(X) has been processed
    }
  }
  uint64_t N=0; for(int d=1;d<=800;d++) N+=gapcount[d];
  printf("X=%llu N=pi(X)=%llu maxgap=%llu at %llu sumd=%llu\n",
    (unsigned long long)X,(unsigned long long)N,(unsigned long long)maxgap,
    (unsigned long long)maxgap_at,(unsigned long long)sumd);
  printf("FINAL counts c=0.1..3.0:");
  uint64_t run=0;
  for(int j=0;j<30;j++){ run+=diffarr[j]; printf(" %llu",(unsigned long long)run); }
  printf("\nGAPHIST");
  for(int d=1;d<=800;d++) if(gapcount[d]) printf(" %d:%llu",d,(unsigned long long)gapcount[d]);
  printf("\n");
  return 0;
}
