"""Positive and negative controls on permutations and supersets of the known support."""
import itertools, random, runpy, sys, subprocess
from pathlib import Path
top=Path(sys.argv[1])
b=runpy.run_path(str(top/('prior/'*6)/'audit/verify.py'))
W=list(itertools.product(range(6),repeat=4))
R=[x for x,(a,c) in b['T'].items() if a]
P=list(itertools.combinations(range(4),2))
H=[{(x[i],x[j]) for x in R} for i,j in P]
assert len(R)==48 and all(len(q)==24 for q in H) and b['check'](b['T'])==[]
extra=[x for x in W if x not in R and all((x[i],x[j]) in q for (i,j),q in zip(P,H))]
print('Additional words permitted by the free lines',len(extra))
random.seed(791)
data=[]
for order in itertools.permutations(range(4)):
    for k in sorted({0,min(8,len(extra)),min(32,len(extra)),min(60,len(extra))}):
        relabel=[random.sample(range(6),6) for _ in range(4)]
        domain=R+random.sample(extra,k)
        random.shuffle(domain)
        data.append([W.index(tuple(relabel[i][x[i]] for i in order)) for x in domain])
def test(a):
    raw=''.join(' '.join(map(str,r))+'\n' for r in a)
    p=subprocess.run([sys.argv[2],'24','48'],input=raw,capture_output=True,text=True,check=True)
    print(p.stderr.strip())
    return len(p.stdout.splitlines())
assert test(data)==len(data)
assert test([[W.index(x) for x in R if x!=v] for v in R])==0
