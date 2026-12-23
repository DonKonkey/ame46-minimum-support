from pathlib import Path
import subprocess, tempfile, concurrent.futures
p=Path(__file__).resolve().parent
rows=(p/'subset.txt').read_text().splitlines()
with tempfile.TemporaryDirectory() as d:
 def compile_cpp(name):
  exe=str(Path(d)/name)
  subprocess.run(['c++','-std=c++17','-O3',str(p/(name+'.cpp')),'-o',exe],check=True)
  return exe
 color=compile_cpp('color')
 boolean=compile_cpp('boolean')
 def check(ix):
  r=subprocess.run([color],text=True,input='\n'.join(rows[ix::4])+'\n',capture_output=True,check=True)
  st=[list(map(int,l.split())) for l in r.stderr.splitlines()]
  assert len(st)==len(rows[ix::4]) and sum(x[-1] for x in st)==len(r.stdout.splitlines())
  v=subprocess.run([boolean],input=r.stdout,capture_output=True,text=True,check=True)
  assert not v.stdout and v.stderr.split()[-2]=='0'
  return st,v.stderr.strip()
 with concurrent.futures.ThreadPoolExecutor(max_workers=4) as pool:
  res=list(pool.map(check,range(4)))
 stats=[z for k in res for z in k[0]]
 print('graphs',len(stats),'colorings, profiles, propagated, pairs, no CD clash, domains')
 print(*[sum(z[j] for z in stats) for j in range(2,8)])
 for _,msg in res:print(msg)
