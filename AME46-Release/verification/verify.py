"""Reproduce the Section 9 checks. Only Python standard library and a C++17 compiler."""
from pathlib import Path
import argparse, os, subprocess as sp, sys, tempfile, re, zipfile
from concurrent.futures import ThreadPoolExecutor
from collections import Counter
from compare import readtab, require, match, collect
here=Path(__file__).resolve().parent
supp=here.parent/'supplement'
def build(src,exe):
    sp.run([os.environ.get('CXX','c++'),'-O3','-std=c++17',str(src),'-o',str(exe)],check=True)
def readtest(f):
    r=f.read_text().strip()
    m=re.fullmatch(r'lines=17 target=40 read=(\d+) visited=(\d+) survivors=0',r)
    require(m is not None, str(f)+' failed '+r[:400])
    return tuple(map(int,m.groups()))
def controls():
    sp.run(['./tester','--self-test'],check=True)
    left=[43,50,80,85,223,230,253,258,290,300,440,445,470,480,505,510,777,778]
    right=[826,827,855,856,857,1005,1006,1007,1036,1037,1065,1066,1067,1215,1216,1217,1245,1246,1247,1293,1295]
    for j, (m,answer) in enumerate([(left+[825]+right,1),(left+[825]+right+[779,1035,1294],1),(left+[813]+right,0)]):
        r=sp.run(['./tester'],input=' '.join(map(str,[j+1,len(m)]+m))+'\n',text=True,capture_output=True)
        require(r.returncode==answer and ('survivors='+str(answer)) in r.stdout,'test '+str(j)+r.stderr)
        print('synthetic',j+1,r.stdout.splitlines()[0],flush=True)
def newjob(i):
    name=Path('run')/str(i)
    with open(name.with_suffix('.tsv'),'w') as tab, open(name.with_suffix('.err'),'w') as err:
        sp.run(['./generate',str(i),'6',str(name.with_suffix('.dom'))],stdout=tab,stderr=err,check=True)
    with open(name.with_suffix('.dom')) as f,open(name.with_suffix('.test'),'w') as log:
        r=sp.run(['./tester'],stdin=f,stdout=log,stderr=sp.STDOUT)
    require(r.returncode==0,name.with_suffix('.test').read_text()[:500])
    print('completed reconstruction shard',i,flush=True)
def summary(root,which,save=False):
    old=collect(here)
    if which=='new':
        out=[];nr=nv=0
        for i in range(6):
            n=root/'run'/str(i)
            rows=list(readtab(n.with_suffix('.tsv'),12))
            require([r[0] for r in rows]==list(range(i,3618,6)),'shard IDs')
            require(n.with_suffix('.err').read_text().strip()=='boards 3618 labelled 1845939420','board totals')
            counts=Counter()
            with open(n.with_suffix('.dom'),'rb') as f:
                for line in f: counts[int(line.split(b' ',1)[0])]+=1
            a,b=readtest(n.with_suffix('.test'))
            require(counts==Counter({r[0]:r[-1] for r in rows if r[-1]}) and sum(counts.values())==a,'stream length')
            nr+=a;nv+=b;out.extend(rows)
        out.sort()
        match(old,out);dest='regenerated.tsv'
    else:
        out=[None]*3618;nr=nv=0
        orig=list(readtab(here/'primary-comparison.tsv',12))
        extras=[]
        for i in range(36):
            n=root/'directrun'/str(i)
            rows=list(readtab(n.with_suffix('.tsv'),12))
            require([r[:6] for r in rows]==[r[:6] for r in orig[i::36]],'board order')
            out[i::36]=rows
            m=sum(r[-1] for r in rows)
            data=n.with_suffix('.dat').read_text().splitlines()
            require(len(data)==m,'cellwise stream length')
            off=0
            for j,row in enumerate(rows):
                idx=i+36*j
                if orig[idx][-1]==0:
                    extras.extend((idx,*map(int,line.split())) for line in data[off:off+row[-1]])
                off+=row[-1]
            if m:
                a,b=readtest(n.with_suffix('.test'))
                require(a==m,'cellwise count')
                nr+=a;nv+=b
        saved=[tuple(map(int,line.split())) for line in (here/'extra.txt').read_text().splitlines()]
        require(len(saved)==7 and sorted(extras)==sorted(saved),'unexpected additional domains')
        witnesses=sp.check_output([sys.executable,'-B',str(here/'forced.py')],text=True)
        require(witnesses==(here/'forced.log').read_text(),'forced-pair witnesses')
        print('cellwise',len(out),'boards',*map(sum,zip(*(r[6:] for r in out))))
        dest='cellwise.tsv'
    print(which,'nonempty',sum(r[-1]>0 for r in out),'read',nr,'visited',nv,'survivors 0')
    keys=['.test','.err'] if which=='new' else ['.test']
    folder=root/('run' if which=='new' else 'directrun')
    reports=''.join(f'{p.stem} {p.read_text().strip()}\n' for p in sorted(folder.iterdir()) if p.suffix in keys)
    text=''.join(' '.join(map(str,r))+'\n' for r in out)
    for f,value in [(here/dest,text),(here/(which+'-reports.txt'),reports)]:
        if save:f.write_text(value)
        else:require(f.read_text()==value,'differing results '+str(f))
def main():
    ap=argparse.ArgumentParser()
    ap.add_argument('check',choices=['controls','new','cellwise','primary','all'])
    ap.add_argument('--jobs',type=int,default=4,choices=range(1,7))
    opt=ap.parse_args()
    with tempfile.TemporaryDirectory() as folder:
        os.chdir(folder)
        build(here/'tester.cpp','tester')
        controls()
        if opt.check in ('new','all'):
            build(here/'regenerate.cpp','generate')
            Path('run').mkdir()
            with ThreadPoolExecutor(opt.jobs) as pool:list(pool.map(newjob,range(6)))
            summary(Path('.'),'new')
        if opt.check in ('cellwise','all','primary'):
            orig=list(readtab(here/'primary-comparison.tsv',12))
            lines=[' '.join(map(str,r[:6])) for r in orig]
            Path('original-graphs.tsv').write_text('\n'.join(lines)+'\n')
        if opt.check in ('cellwise','all'):
            build(supp/'color.cpp','direct')
            sp.run([sys.executable,'-B',str(here/'direct.py'),str(opt.jobs)],check=True)
            summary(Path('.'),'cellwise')
        if opt.check in ('primary','all'):
            with zipfile.ZipFile(supp/'AME46-Bound-60.zip') as z:z.extractall()
            src=Path('AME46-Bound-60/six')
            build(src/'graph.cpp','graph'); build(src/'match.cpp','match')
            got=[tuple(map(int,s.split())) for s in sp.check_output(['./graph'],text=True).splitlines()]
            require(sorted(got)==sorted(r[:6] for r in orig),'primary board set')
            def check(i):
                p=sp.run(['./match'],input='\n'.join(lines[i::6])+'\n',stdout=sp.DEVNULL,stderr=sp.PIPE,check=True,text=True)
                t=[tuple(map(int,x.split())) for x in p.stderr.splitlines()]
                require([a[2:] for a in t]==[r[6:] for r in orig[i::6]],'primary counts')
            with ThreadPoolExecutor(opt.jobs) as pool:list(pool.map(check,range(6)))
            print('primary table reproduced')
        print('requested checks passed')
if __name__=='__main__': main()
