import json,time,sys
from ortools.sat.python import cp_model
exec(open('basic.py').read().split('for e in E:')[0])
memo={}; T0=time.time()
def run(N,a,S):
    n=len(S); M={}; A=aps(S); pos={v:i for i,v in enumerate(S)}
    A=[tuple(pos[v] for v in p) for p in A]
    cuts=[]   # (i,j,bound), only the non-redundant window bounds
    solves=0
    for L in range(1,n+1):
        for i in range(n-L+1):
            j=i+L-1
            if L<5: M[i,j]=L; continue
            key=tuple(S[t]-S[i] for t in range(i,j+1))
            l,r=M[i,j-1],M[i+1,j]; base=max(l,r)
            if key in memo: v=memo[key]
            elif l!=r: v=base
            else:
                m=cp_model.CpModel(); x=[m.NewBoolVar('') for _ in range(L)]
                for p in A:
                    if p[0]>=i and p[-1]<=j: m.AddBoolOr([x[t-i].Not() for t in p])
                for q,s_,b in cuts:
                    if q>=i and s_<=j: m.Add(sum(x[q-i:s_-i+1])<=b)
                m.Add(x[0]==1); m.Add(x[-1]==1); m.Add(sum(x)>=base+1)
                s=cp_model.CpSolver(); s.parameters.num_workers=3 if L>45 else 1
                res=s.Solve(m); solves+=1
                if res==cp_model.INFEASIBLE: v=base
                else:
                    assert res in (cp_model.OPTIMAL,cp_model.FEASIBLE)
                    v=base+1
            M[i,j]=v; memo[key]=v
            if v<L and v<min(M[i,j-1]+1,M[i+1,j]+1): cuts.append((i,j,v))
        if L%5==0: print('  N',N,'len',L,'M0',M[0,L-1],'solves',solves,'t',int(time.time()-T0),flush=True)
    print('RESULT N=%d f5=%d claimed<=%d'%(N,M[0,n-1],a),'VERIFIED' if M[0,n-1]<=a else 'REFUTED',flush=True)
seen=set()
for e in E:
    S=tuple(sorted(e['set']))
    if S in seen: continue
    seen.add(S); run(e['N'],e['f_at_most'],list(S))
