"""Match the new graphs to the primary ones using a third representation.
Report every disagreement, including boards with no final domains.
The primary comparison file contains six row masks then six stage counts.
"""
from pathlib import Path
from itertools import permutations,product,groupby
from functools import lru_cache
from collections import Counter
import os,sys
def require(ok,msg):
    if not ok:raise RuntimeError(msg)
def readtab(path,width):
    for line in Path(path).read_text().splitlines():
        row=tuple(map(int,line.split()))
        require(len(row)==width and min(row)>=0,'bad row in '+str(path))
        yield row
@lru_cache(None)
def row_order(degrees):
    pieces=[list(permutations(k for k,v in g)) for d,g in groupby(enumerate(degrees),lambda iv:iv[1])]
    return [sum(p,()) for p in product(*pieces)]
def sig(m):
    # Both conventions give identical keys after sorting columns. Keep A,B oriented.
    require(len(m)==6 and all(0<=v<64 for v in m),'mask')
    deg=tuple(bin(i).count('1') for i in m)
    require(deg==tuple(sorted(deg)) and sum(deg)==17 and 1 not in deg,'row profile')
    cols=[tuple((v>>b)&1 for v in m) for b in range(6)]
    d2=sorted(map(sum,cols))
    require(1 not in d2 and list(deg)<=d2,'column profile')
    return min(tuple(sorted(tuple(col[a] for a in order) for col in cols)) for order in row_order(deg))
def collect(path):
    data=list(readtab(path/'primary-comparison.tsv',12))
    old={sig(r[:6]):r for r in data}
    require(len(data)==len(old)==3618,'primary coverage')
    print('primary',len(data),'boards',*map(sum,zip(*(r[6:] for r in data))),flush=True)
    return old
def match(old,rows,partial=False):
    seen=set();total=[0]*5
    for r in rows:
        k=sig(r[1:7]);require(k not in seen and k in old,'board missing or repeated')
        seen.add(k)
        require(old[k][-4:]==r[-4:],'graph disagreement '+str(old[k])+' / '+str(r))
        total=[i+j for i,j in zip(total,r[7:])]
    print('new matched boards',len(seen),'profile then propagated, pairs, distinct, domains',*total)
    if not partial:require(seen==set(old),'incomplete')
if __name__=='__main__':
    home=Path(__file__).resolve().parent
    old=collect(home)
    if '--partial' in sys.argv:
        match(old,[r for p in Path('run').glob('*.tsv') for r in readtab(p,12)],True)
    else:
        rows=list(readtab(home/'regenerated.tsv',12))
        require([r[0] for r in rows]==list(range(len(old))),'bad ID')
        match(old,rows)
        alt=list(readtab(home/'cellwise.tsv',12))
        original=list(readtab(home/'primary-comparison.tsv',12))
        require([r[:6] for r in alt]==[r[:6] for r in original],'cellwise graph set')
        print('cellwise',len(alt),'boards',*map(sum,zip(*(r[6:] for r in alt))))
