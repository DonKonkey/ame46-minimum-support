"""Check the Section 8 h=5 output with explicit initialization in a temporary copy."""
from pathlib import Path
import zipfile, subprocess, sys, tempfile
s=Path(__file__).resolve().parents[1]/'supplement'
with tempfile.TemporaryDirectory() as name:
    with zipfile.ZipFile(s/'AME46-Bound-60.zip') as z:z.extractall(name)
    b = Path(name)/'AME46-Bound-60'
    p=b/'five/cores.cpp'
    text=p.read_text()
    for before,after in [('int r[13],c[13],n=0;', 'int r[13]{},c[13]{},n=0;'), ('ws[41],mate', 'ws[41]{},mate')]:
        if text.count(before)!=1: raise RuntimeError('source changed')
        text=text.replace(before,after)
    p.write_text(text)
    for k,log in [('five','60five.out'),('controls','60ctl.out')]:
        r=subprocess.run([sys.executable,'-B',str(b/'check60.py'),'--only',k],stdout=subprocess.PIPE,check=True)
        print(r.stdout.decode(),end='')
        if r.stdout!=(s/'logs'/log).read_bytes():raise RuntimeError('transcript changed')
        print('Byte match:', log,flush=True)
