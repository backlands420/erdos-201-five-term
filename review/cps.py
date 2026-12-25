import json,time
from ortools.sat.python import cp_model
exec(open('basic.py').read().split('for e in E:')[0])
seen=set()
for e in E:
    S=sorted(e['set']); a=e['f_at_most']
    if tuple(S) in seen: continue
    seen.add(tuple(S))
    m=cp_model.CpModel(); x={v:m.NewBoolVar(str(v)) for v in S}
    for p in aps(S): m.AddBoolOr([x[v].Not() for v in p])
    m.Add(sum(x.values())>=a+1)
    s=cp_model.CpSolver(); s.parameters.num_workers=3; s.parameters.max_time_in_seconds=300
    t=time.time(); r=s.Solve(m)
    print(e['N'],a,s.StatusName(r),round(time.time()-t,1),flush=True)
