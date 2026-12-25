// free M K maxsol timelimit holes... : K-subsets of [0,M)\holes with no 5-term AP. exit code line "DONE complete=1" if search exhausted
#include <cstdio>
#include <cstdlib>
#include <ctime>
typedef unsigned __int128 u128; typedef unsigned long long u64;
static int R[256],M,K,maxsol,nsol=0; static u64 nodes=0; static time_t t0; static int tl, aborted=0;
static inline int pc(u128 x){return __builtin_popcountll((u64)x)+__builtin_popcountll((u64)(x>>64));}
static inline int ctz(u128 x){u64 l=(u64)x;return l?__builtin_ctzll(l):64+__builtin_ctzll((u64)(x>>64));}
#define B(i) (((u128)1)<<(i))
static int el[130];
static int rec(u128 chosen,u128 cand,int d){
  if(d==K){ for(int i=0;i<K;i++)printf("%d ",el[i]); printf("\n"); return ++nsol>=maxsol; }
  if((++nodes&0xfffff)==0 && time(0)-t0>tl){aborted=1;return 1;}
  int need=K-d;
  while(cand){
    if(pc(cand)<need) return 0; int x=ctz(cand); if(R[M-x]<need) return 0; cand&=cand-1;
    u128 nc=cand; u128 ch=chosen|B(x);
    // forbid x+s where x+s is 5th term of AP containing x as 4th
    for(int s=1;3*s<=x && x+s<M;s++) if(((ch>>(x-s))&1)&&((ch>>(x-2*s))&1)&&((ch>>(x-3*s))&1)) nc&=~B(x+s);
    el[d]=x; if(rec(ch,nc,d+1)) return 1;
  }
  return 0;
}
int main(int c,char**v){
  FILE*f=fopen("../b3004.txt","r"); int n,a; while(fscanf(f,"%d %d",&n,&a)==2)R[n]=a; fclose(f); for(int i=116;i<256;i++) R[i]=R[115]+R[i-115]; /* beyond the OEIS table: subadditive upper bound */
  M=atoi(v[1]);K=atoi(v[2]);maxsol=atoi(v[3]);tl=atoi(v[4]);
  u128 cand=0; for(int i=0;i<M;i++)cand|=B(i); for(int i=5;i<c;i++)cand&=~B(atoi(v[i]));
  t0=time(0); rec(0,cand,0);
  printf("DONE nsol=%d complete=%d nodes=%llu\n",nsol,(!aborted && nsol<maxsol),(unsigned long long)nodes);
}
