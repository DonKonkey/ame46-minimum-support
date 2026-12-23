"""Orbit count for the high pair graphs, independent of canonical search order."""
from collections import Counter
from itertools import permutations, combinations, combinations_with_replacement,product
from functools import lru_cache
from math import prod

def partitions(n,m):
    if n==0:yield ()
    for k in range(min(n,m),0,-1):
        for t in partitions(n-k,k):yield (k,)+t
def cycles(p,s):
    out=[];seen=set()
    for a in range(len(p)):
        j=a;r=0
        while j not in seen:
            seen.add(j);r+=1;j=p[j]
        if r:out.append((s[a],r))
    return tuple(sorted(out))
@lru_cache(None)
def group(s):
    rep={};weights=Counter()
    for p in permutations(range(len(s))):
        if tuple(s[i] for i in p)!=s:continue
        t=cycles(p,s)
        rep[t]=p;weights[t]+=1
    return [((s,rep[t]),w) for t,w in weights.items()]

@lru_cache(None)
def fixed(A,B):
    a,p=A;b,q=B
    n=sum(a)
    u=tuple(i for i,r in enumerate(a) for _ in range(r))
    v=tuple(i for i,r in enumerate(b) for _ in range(r))
    patterns={tuple(sorted(zip(u,w))) for w in permutations(v)}
    counts=Counter()
    for g in patterns:
        if tuple(sorted((p[i],q[j]) for i,j in g))!=g:continue
        c=Counter(g)
        if max(c.values())>2 or (n==4 and len(c)==3):continue
        counts[len(c)]+=1
    return counts

def audit(h):
    pairs=list(combinations(range(4),2))
    profiles=orbits=0
    for s in combinations_with_replacement(list(partitions(h,h)),4):
        total=order=0
        for z in product(*(group(a) for a in s)):
            choices,weights=zip(*z)
            mult=prod(weights)
            t=[fixed(choices[i],choices[j]) for i,j in pairs]
            ways=1
            for l,r in zip(t[:3],t[::-1]):
                ways*=sum(l[i]*r[j] for i in l for j in r if (i+j>=6 if h==4 else i==j))
            total+=ways*mult;order+=mult
        assert total%order==0
        orbits+=total//order
        profiles+=bool(total)
    print('excess',h,'profiles',profiles,'orbits',orbits)
    return profiles,orbits
assert audit(4)==(23,5759)
assert audit(5)==(80,1031121)
