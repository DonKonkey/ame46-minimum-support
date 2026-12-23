"""Check h=2,3 high-line incidence without fixing the three matchings at A."""
from itertools import combinations,product
from collections import Counter
P=list(combinations(range(4),2))
def project(w,i):
    return tuple(w[j] for j in P[i])
def all_tables(h):
    E=list(combinations(product(range(h),repeat=2),h))
    by={}
    for e in E:
        u,v=[tuple(t.count(a) for a in range(h)) for t in zip(*e)]
        by.setdefault((u,v),[]).append(e)
    ds=sorted(set(a for a,b in by if tuple(sorted(a,reverse=True))==a))
    for mult in product(ds,repeat=4):
        yield from product(*(by.get((mult[i],mult[j]),()) for i,j in P))
def check(h):
    counter=Counter()
    for H in all_tables(h):
        counter['tables']+=1
        S=set()
        for i in range(3):
            for u,v in product(H[i],H[5-i]):
                w=[0]*4
                for j,x in zip(P[i]+P[5-i],u+v):w[j]=x
                S.add(tuple(w))
        for i in range(6):
            cnt=Counter(project(w,i) for w in S)
            if any(v>2+(u in H[i]) for u,v in cnt.items()):break
            other={project(w,5-i) for w in S if project(w,i) in H[i]}
            if len(other)>3:break
        else:
            counter['admissible']+=1
            assert all(len(set(x))==h for e in H for x in zip(*e))
            if h==3:
                assert len(cnt)==9 and sum(cnt[u]==2 for u in cnt if u not in H[i])>=3
                counter['mass contradiction']+=1
            else:
                # Relabel B,C,D after testing the entire table.
                f=[{0:0,1:1}]+[dict((b,a) for a,b in H[j]) for j in range(3)]
                t=tuple(sum(f[P[i][0]][x]^f[P[i][1]][y] for x,y in H[i]) for i in range(3,6))
                assert t in ((0,0,0),(2,2,2))
                counter[t]+=1
    print(h,counter)
for h in [2,3]:check(h)
