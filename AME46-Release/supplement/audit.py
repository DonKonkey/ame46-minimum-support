"""Replay the tests from the archived proof. No third-party modules required."""
from pathlib import Path
import tempfile, sys, os, argparse, subprocess, hashlib, zipfile, concurrent.futures
here=Path(__file__).resolve().parent
def invoke(args,**kw):
    return subprocess.run(args,cwd=here,check=True,**kw)
def compare(name,got,expected):
    if got!=expected:
        print('New transcript for',name)
        print(got.decode())
        raise RuntimeError('Output changed at '+name)
    print(name,'matches',flush=True)
def compile_cpp(src,tmp):
    out=tmp/src.stem
    invoke([os.environ.get('CXX','c++'),'-O3','-std=c++17',str(src),'-o',str(out)])
    return str(out)
def full_domains(b,solver,work,k):
    graph=compile_cpp(b/'six/graph.cpp',work)
    match=compile_cpp(b/'six/match.cpp',work)
    rows=invoke([graph],capture_output=True).stdout.splitlines()
    assert len(rows)==len(set(rows))==3618
    def check(i):
        script=rows[i::k]
        with tempfile.TemporaryFile() as f:
            r=invoke([match],input=b'\n'.join(script)+b'\n',stdout=f,stderr=subprocess.PIPE)
            st=[list(map(int,l.split())) for l in r.stderr.splitlines()]
            assert len(st)==len(script)
            f.seek(0)
            q=invoke([solver],stdin=f,capture_output=True)
            print(q.stderr.decode().strip(),flush=True)
            v=q.stderr.split()
            assert not q.stdout and int(v[4])==0
            assert sum(s[-1] for s in st)==int(v[0])
            return int(v[0]),int(v[2]),dict(zip(script,st))
    with concurrent.futures.ThreadPoolExecutor(k) as pool:
        runs=list(pool.map(check,range(k)))
    assert sum(x for x,_,d in runs)==618171 and sum(y for _,y,d in runs)==2271861
    allrows={r:z for _,_,d in runs for r,z in d.items()}
    subset=(here/'subset.txt').read_bytes().splitlines()
    assert len(set(subset))==64
    assert {r for r,z in allrows.items() if z[-1]}==set(subset[:54])
    assert all(allrows[r][-1]==0 for r in subset[54:])
    assert min(allrows[r][-3] for r in subset[54:])>=max(z[-3] for r,z in allrows.items() if r not in subset)
    print('Reconstructed the complete terminal set and checked the sample selection.')
def chain(b):
    folders={n:b/('prior/'*i) for i,n in enumerate((60,59,58,57,56,54,53))}
    runs=[('53',53,'audit/run.py'),('53extra',53,'check.py'),('54',54,'check54.py'),
          ('55',56,'check55.py'),('56',56,'extension/check56.py'),('57',57,'check57.py'),
          ('58',58,'check58.py'),('59',59,'check59.py')]
    runs+=[('60'+n,60,'check60.py --only '+f) for n,f in
           [('ctl','controls'),('five','five'),('two','two'),('six','six --jobs 5')]]
    for label,layer,what in runs:
        s,*flags=what.split()
        print('Testing',label,flush=True)
        result=invoke([sys.executable,'-B',str(folders[layer]/s),*flags],stdout=subprocess.PIPE)
        compare(label,result.stdout,(here/'logs'/(label+'.out')).read_bytes())
def main():
    if not __debug__:raise RuntimeError('Enable assertions')
    a=argparse.ArgumentParser()
    for key in ('ordinary','domains','chain','subset','all'):
        a.add_argument('--'+key,action='store_true')
    a.add_argument('--jobs',type=int,choices=range(1,9),default=4)
    opt=a.parse_args()
    path=here/'AME46-Bound-60.zip'
    assert hashlib.sha256(path.read_bytes()).hexdigest()=='1bc7c004a829131be9be693641f8087967c38066e856f605467d6780a180e327'
    with tempfile.TemporaryDirectory() as d:
        work=Path(d)
        with zipfile.ZipFile(path) as z:z.extractall(work)
        b=work/'AME46-Bound-60'
        solver=compile_cpp(here/'boolean.cpp',work)
        invoke([sys.executable,'-B','high.py'])
        invoke([sys.executable,"-B","burnside.py"])
        invoke([sys.executable,'-B','controls.py',str(b),solver])
        if opt.ordinary or opt.all:
            invoke([sys.executable,'-B','ordinary/check_ordinary.py',str(b/'prior')])
        if opt.subset or opt.all:
            invoke([sys.executable,'-B','alternate.py'])
        if opt.domains or opt.all:full_domains(b,solver,work,opt.jobs)
        if opt.chain or opt.all:chain(b)
if __name__=='__main__':main()
