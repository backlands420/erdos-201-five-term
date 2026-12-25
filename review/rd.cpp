// Exact f5 of every contiguous window of a sorted set, by length. No external tables.
#include <bits/stdc++.h>
using namespace std;
typedef unsigned __int128 u128;
static inline int pc(u128 x){return __builtin_popcountll((uint64_t)x)+__builtin_popcountll((uint64_t)(x>>64));}
static inline int ctz128(u128 x){uint64_t l=(uint64_t)x;return l?__builtin_ctzll(l):64+__builtin_ctzll((uint64_t)(x>>64));}
#define BIT(i) (((u128)1)<<(i))
int n; vector<long long> S; vector<u128> AP[128]; int M[129][129];
int lo_,hi_,target; u128 found; long long nodes;
// include x: returns updated availability
static inline u128 incl(int x,u128 ch,u128 av){
  for(u128 m:AP[x]){u128 r=m&~ch; if(r && !(r&(r-1))) av&=~r;} return av;}
bool dfs(int p,u128 ch,u128 av,int cnt){
  // cnt = chosen among positions <p ; ch includes forced right endpoint
  nodes++;
  while(p<=hi_ && !(av&BIT(p))) p++;
  if(cnt>=target){found=ch;return true;}
  if(p>hi_) return false;
  int B[130]; B[hi_+1]=0; int need=target-cnt;
  for(int q=hi_;q>=p;q--){
    int b=B[q+1]+(int)((av>>q)&1);
    for(int r=q+1;r<=hi_;r++){int v=M[q][r]+B[r+1]; b=v<b?v:b;}
    B[q]=b;
  }
  if(B[p]<need) return false;
  if(ch&BIT(p)) return dfs(p+1,ch,av,cnt+1);   // forced endpoint
  u128 ch2=ch|BIT(p);
  if(dfs(p+1,ch2,incl(p,ch2,av),cnt+1)) return true;
  return dfs(p+1,ch,av&~BIT(p),cnt);
}
map<vector<long long>,int> memo;
int main(){
  int k; 
  while(cin>>k){
    int a,label; cin>>a>>label; S.assign(k,0); for(auto&v:S)cin>>v; sort(S.begin(),S.end()); n=k; assert(n<=127);
    set<long long> s(S.begin(),S.end()); map<long long,int> idx; for(int i=0;i<n;i++)idx[S[i]]=i; assert((int)s.size()==n);
    vector<u128> all;
    for(int i=0;i<n;i++)for(int j=i+1;j<n;j++){long long d=S[j]-S[i]; u128 m=BIT(i)|BIT(j); bool ok=1;
      for(int t=2;t<5;t++){auto it=idx.find(S[i]+t*d); if(it==idx.end()){ok=0;break;} m|=BIT(it->second);} if(ok)all.push_back(m);}
    time_t t0=time(0); long long tot=0; memset(M,0,sizeof M);
    for(int len=1;len<=n;len++){
      for(int i=0;i+len<=n;i++){int j=i+len-1;
        if(len<5){M[i][j]=len;continue;}
        vector<long long> key; for(int t=i+1;t<=j;t++)key.push_back(S[t]-S[t-1]);
        auto it=memo.find(key); if(it!=memo.end()){M[i][j]=it->second;continue;}
        int A=M[i][j-1],Bv=M[i+1][j], base=max(A,Bv), val=base;
        if(A==Bv){
          // a larger set must use both endpoints
          u128 win=(len==128?~(u128)0:(BIT(len)-1))<<i;
          for(int x=0;x<n;x++)AP[x].clear();
          for(u128 m:all) if((m&win)==m){u128 r=m; while(r){int x=ctz128(r); AP[x].push_back(m); r&=r-1;}}
          lo_=i;hi_=j;target=base+1;M[i][j]=base+1; nodes=0;
          u128 ch=BIT(j), av=incl(j,ch,win); ch|=BIT(i); av=incl(i,ch,av);
          if((av&BIT(i))&&(av&BIT(j)) && dfs(i+1,ch,av,1)){
            val=base+1; assert(pc(found)>=base+1);
            for(u128 m:all) assert((m&found)!=m);
            assert((found&win)==found);
          }
          tot+=nodes;
        }
        M[i][j]=val; memo[key]=val; reverse(key.begin(),key.end()); memo[key]=val;
      }
      if(len>=40 && len%5==0){fprintf(stderr,"label %d len %d M[0]=%d nodes %lld t=%lds\n",label,len,M[0][len-1],tot,(long)(time(0)-t0));}
    }
    printf("N=%d |set|=%d exact f5=%d claimed<=%d %s nodes=%lld t=%lds\n",label,n,M[0][n-1],a,M[0][n-1]<=a?"VERIFIED":"REFUTED",tot,(long)(time(0)-t0)); fflush(stdout);
  }
}
