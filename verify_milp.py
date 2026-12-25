#!/usr/bin/env python3
"""Check of sets.json for Erdos #201, k = 5. Needs numpy and scipy (HiGHS).
For each entry: (1) the 5-term progressions inside A are listed from the definition;
(2) an integer program finds the largest subset of A containing none of them, and must prove optimality;
(3) the witness inside {1..N} is checked directly, so R_5(N) >= |witness| needs no table.
The claim G_5(N) < R_5(N) holds when f(A) < |witness| and |A| >= N."""
import json, sys, time
import numpy as np
from scipy.optimize import milp, LinearConstraint, Bounds
from scipy.sparse import csr_matrix

def progressions(A):
    s = set(A); out = []
    for a in A:
        for d in range(1, (max(A) - a) // 4 + 1):
            t = [a + j * d for j in range(5)]
            if all(x in s for x in t):
                out.append(t)
    return out

def f(A):
    A = sorted(A); pos = {a: i for i, a in enumerate(A)}; P = progressions(A)
    rows = np.repeat(np.arange(len(P)), 5); cols = np.array([pos[x] for t in P for x in t])
    M = csr_matrix((np.ones(len(cols)), (rows, cols)), shape=(len(P), len(A)))
    r = milp(-np.ones(len(A)), constraints=LinearConstraint(M, -np.inf, 4),
             integrality=np.ones(len(A)), bounds=Bounds(0, 1), options={'mip_rel_gap': 0})
    if r.status != 0:
        return None
    best = [a for a in A if r.x[pos[a]] > 0.5]
    assert not progressions(best)
    return len(best)

ok = True
for e in json.load(open(sys.argv[1] if len(sys.argv) > 1 else 'sets.json')):
    t = time.time(); N, A, W = e['N'], e['set'], e['witness']
    good_w = len(set(W)) == len(W) and min(W) >= 1 and max(W) <= N and not progressions(W)
    v = f(A)
    good = good_w and len(set(A)) == len(A) >= N and v is not None and v < len(W)
    ok &= good
    print(f"N={N} |A|={len(A)} f(A)={v} R_5(N)>={len(W)} {'OK' if good else 'FAIL'} ({time.time()-t:.1f}s)", flush=True)
print('ALL OK' if ok else 'FAILURE')
sys.exit(0 if ok else 1)
