"""Find two mandatory words impossible together, without using either terminal solver."""
from itertools import combinations
from pathlib import Path
from collections import defaultdict
P=list(combinations(range(4),2))
def split(w):
    return (w//216,w//36%6,w//6%6,w%6)
def check(words):
    T=sorted(map(split,words))
    rows=[defaultdict(set) for _ in P]
    def key(t,p):return (t[P[p][0]],t[P[p][1]])
    for j in range(6):
        for t in T:rows[j][key(t,j)].add(key(t,5-j))
        if len(rows[j])!=17:raise ValueError('graph projection')
    forced={}
    for t in T:
        for j in range(6):
            if len(rows[j][key(t,j)])==2:
                forced[t]=j
                break
    def name(p):return ''.join('ABCD'[i] for i in P[p])
    for t,u in combinations(forced,2):
        for j in range(6):
            if key(t,j)==key(u,j):
                x,y=key(t,5-j),key(u,5-j)
                if len(rows[5-j][x]&rows[5-j][y])==1:
                    return ''.join(map(str,t)),name(forced[t]),''.join(map(str,u)),name(forced[u]),name(j)
    return None
if __name__=='__main__':
    for line in Path(__file__).with_name('extra.txt').read_text().splitlines():
        board,*words=map(int,line.split())
        found=check(words)
        if not found:raise RuntimeError('no simple obstruction')
        print(board,*found)
