"""Full row-by-row cross-check with the earlier singleton generator, extended to all boards."""
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import subprocess, sys, os
def process(block):
    i,items=block
    pre=Path('directrun')/str(i)
    rows=[' '.join(map(str,x)) for x in items]
    with open(pre.with_suffix('.log'),'w') as log,open(pre.with_suffix('.dat'),'w') as dom:
        subprocess.run(['./direct'],input='\n'.join(rows)+'\n',text=True,stdout=dom,stderr=log,check=True)
    z=[[int(v) for v in s.split()] for s in pre.with_suffix('.log').read_text().splitlines()]
    if len(z)!=len(items) or any(len(a)!=8 or a[0]!=j+1 for j,a in enumerate(z)):raise ValueError('incomplete graph log')
    words=pre.with_suffix('.dat').read_text().splitlines()
    if len(words)!=sum(k[-1] for k in z):raise ValueError('short stream')
    if words:
        payload=''.join(f'{i} {len(w.split())} {w}\n' for w in words)
        check=subprocess.run(['./tester'],input=payload,text=True,capture_output=True)
        pre.with_suffix('.test').write_text(check.stdout+check.stderr)
        check.check_returncode()
        if f'read={len(words)} ' not in check.stdout or 'survivors=0' not in check.stdout: raise ValueError('tester')
    with open(pre.with_suffix('.tsv'),'w') as f:
        for board,stats in zip(rows,z): print(board,*stats[2:],file=f)
    print('batch',i,'graphs',len(rows),'domains',len(words),flush=True)
if __name__=='__main__':
    # A deterministic spreading of rows, including boards emitting no domains.
    boards=[tuple(map(int,line.split())) for line in Path('original-graphs.tsv').read_text().splitlines()]
    if len(boards)!=len(set(boards)) or len(boards)!=3618:raise ValueError('graphs')
    Path('directrun').mkdir(exist_ok=True)
    with ThreadPoolExecutor(int(sys.argv[1])) as pool:
        list(pool.map(process,[(i,boards[i::36]) for i in range(36)]))
