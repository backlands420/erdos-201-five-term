// ls N a W seconds seed : search N-subset of [0,W) with no 5-AP-free subset of size a+1
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <chrono>
typedef unsigned __int128 u128; typedef unsigned long long u64;
static int R[256],K,W; static long long cnt,cap; static u64 nodes,nodecap;
static inline int pc(u128 x){return __builtin_popcountll((u64)x)+__builtin_popcountll((u64)(x>>64));}
static inline int ctz(u128 x){u64 l=(u64)x;return l?__builtin_ctzll(l):64+__builtin_ctzll((u64)(x>>64));}
#define B(i) (((u128)1)<<(i))
static int rec(u128 chosen,u128 cand,int d){
  if(d==K){ return ++cnt>cap; }
  if(++nodes>nodecap) return 1;
  int need=K-d;
  while(cand){
    if(pc(cand)<need) return 0; int x=ctz(cand); if(R[W-x]<need) return 0; cand&=cand-1;
    u128 nc=cand, ch=chosen|B(x);
    for(int s=1;3*s<=x && x+s<W;s++) if(((ch>>(x-s))&1)&&((ch>>(x-2*s))&1)&&((ch>>(x-3*s))&1)) nc&=~B(x+s);
    if(rec(ch,nc,d+1)) return 1;
  }
  return 0;
}
static u64 rs=88172645463325252ULL; static inline u64 rnd(){rs^=rs<<13;rs^=rs>>7;rs^=rs<<17;return rs;}
static long long eval(u128 A,long long c){cnt=0;cap=c;nodes=0; if(rec(0,A,0)) return c+1; return cnt;}
static double now(){return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();}
int main(int argc,char**v){
  FILE*f=fopen("../b3004.txt","r"); int n,x; while(fscanf(f,"%d %d",&n,&x)==2)R[n]=x; fclose(f); for(int i=116;i<256;i++) R[i]=R[115]+R[i-115]; /* beyond the OEIS table: subadditive upper bound */
  int N=atoi(v[1]),a=atoi(v[2]); W=atoi(v[3]); int secs=atoi(v[4]); rs^=(u64)atoi(v[5])*0x9E3779B97F4A7C15ULL; for(int i=0;i<20;i++)rnd();
  static int prev[130]; int np=0; for(int i=6;i<argc;i++)prev[np++]=atoi(v[i]); K=a+1; nodecap=20000000; double t0=now(); long long best=-1; long iters=0; int restarts=0;
  while(now()-t0<secs){
    // start: interval [0,N) with a few points moved outward
    u128 A=0; for(int i=0;i<N;i++)A|=B(i);
    int moves=2+rnd()%(W-N+1);
    if(np && rnd()%4){ A=0; int mx=prev[np-1]; int sh=W-1>mx?rnd()%(W-mx):0; int c=0; for(int i=0;i<np && c<N;i++) if(prev[i]+sh<W){A|=B(prev[i]+sh);c++;}
      while(c<N){int j=rnd()%W; if(!((A>>j)&1)){A|=B(j);c++;}} moves=rnd()%4; }
    for(int m=0;m<moves && W>N;m++){int i,j; do i=rnd()%W; while(!((A>>i)&1)); do j=rnd()%W; while((A>>j)&1); A^=B(i)|B(j);}
    long long cur=eval(A,200000); int stall=0; restarts++;
    while(cur>0 && stall<6000 && now()-t0<secs){
      iters++;
      u128 A2=A; int mv=1+(rnd()%8==0);
      int ends=rnd()%10<6; int E=14;
      for(int m=0;m<mv;m++){int i,j,t=0; do{ i=rnd()%W; if(ends && t++<200 && i>=E && i<W-E) {i=-1;} }while(i<0||!((A2>>i)&1)); t=0; do{ j=rnd()%W; if(ends && t++<200 && j>=E && j<W-E) j=-1; }while(j<0||((A2>>j)&1)); A2^=B(i)|B(j);}
      long long c2=eval(A2,cur);
      if(c2<=cur){ stall = c2<cur?0:stall+1; A=A2; cur=c2; } else stall++;
    }
    if(best<0||cur<best){best=cur; fprintf(stderr,"restart %d best %lld t=%.0f\n",restarts,best,now()-t0);}
    if(cur==0){ printf("FOUND N=%d a=%d W=%d set:",N,a,W); for(int i=0;i<W;i++)if((A>>i)&1)printf(" %d",i); printf("\n"); return 0;}
  }
  printf("NONE N=%d a=%d W=%d best=%lld iters=%ld restarts=%d\n",N,a,W,best,iters,restarts); return 1;
}
