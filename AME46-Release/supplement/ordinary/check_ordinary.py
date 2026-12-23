"""Consolidated ordinary-component cross-check. Pass the original support-58 layer as argv[1]."""
import hashlib
import os
from pathlib import Path
import subprocess
import sys
import tempfile

BASE = Path(sys.argv[1]).resolve() if len(sys.argv) > 1 else Path(__file__).resolve().parents[1] / "b59"
CXX = os.environ.get("CXX", "c++")

def replace_once(src, old, new):
    if src.count(old) != 1:
        raise RuntimeError("Input source differs at " + repr(old))
    return src.replace(old, new)

def scan(src):
    src = replace_once(src, "if(len==44){", "if(len==36 || len==40 || len==44){")
    return replace_once(src, "classical completions at size 44", "classical completions at sizes 36, 40, 44 combined")

def twin(src):
    src = replace_once(src, "if(s.n==44){", "if(s.n==36 || s.n==40 || s.n==44){")
    return replace_once(src, "i!=44 ?", "i<36 ?")

# Each remaining classical word must cover one free line per group.
# Search for a cover on the free AB x CD submatrix, checking the other four projections as well.
COVER = r"""
using Free = array<Mask,6>;
bool classical_cover(Free free_lines) {
    if (!free_lines[0]) return free_lines==Free{};
    int ab=low(free_lines[0]);
    for (Mask q=free_lines[1]; q; q&=q-1) {
        int w=word[ab][low(q)];
        Free next=free_lines;
        bool valid=true;
        for(int g=0;g<6;g++) {
            Mask bit=1ULL<<(id[w][g]%36);
            if (!(next[g]&bit)) {valid=false;break;}
            next[g]^=bit;
        }
        if (valid && classical_cover(next)) return true;
    }
    return false;
}
void positive_control(){
    Free f{};
    auto add=[&](int w){
        for(int g=0;g<6;g++){
            Mask bit=1ULL<<(id[w][g]%36);
            if(f[g]&bit)abort();
            f[g]|=bit;
        }
    };
    for(int a=0;a<3;a++)for(int b=0;b<3;b++)add(coord(a,b,(a+b)%3,(a+2*b)%3));
    for(int x=3;x<6;x++)add(coord(x,x,x,x));
    if(!classical_cover(f))abort();
    f[5]^=1ULL;
    if(classical_cover(f))abort();
    cout<<"Classical cover controls passed"<<endl;
}
long long checked[45]={};
void test_completion(){
    Free f{};
    for(int r=0;r<216;r++)if(!lines[r]&&!excluded[r])f[r/36]|=1ULL<<(r%36);
    for(Mask x:f)if(__builtin_popcountll(x)!=36-len/2-6)abort();
    checked[len]++;
    if(classical_cover(f)){
        cerr<<"Unexpected classical completion at "<<len<<endl;
        for(int i=0;i<len;i++)cerr<<trail[i]<<" ";
        cerr<<endl;
        exit(2);
    }
}
"""

def slices(src):
    src = replace_once(src, "void search(){", COVER+"\nvoid search(){")
    src = replace_once(src, "setup();twenty();generate();", "setup();positive_control();generate();")
    src = replace_once(src, "totals[len]++;", "totals[len]++; if(len==36 || len==40 || len==44)test_completion();")
    src = replace_once(src, "if(totals[44])abort();", """for(int n:{36,40,44}){
   if(checked[n]!=totals[n])abort();
   cout<<"size "<<n<<" cover tests "<<checked[n]<<" successes 0"<<endl;
   checked[n]=0;
 }""")
    return src

def main():
    with tempfile.TemporaryDirectory() as t:
        for name, patch in (("slices/slices.cpp", slices), ("k2/scan.cpp", scan), ("k2/twin.cpp", twin)):
            data = (BASE / name).read_bytes()
            print(name, "input sha256", hashlib.sha256(data).hexdigest(), flush=True)
            src = patch(data.decode("utf-8"))
            out = Path(t) / Path(name).name
            out.write_text(src)
            exe = out.with_suffix("")
            subprocess.run([CXX, "-std=c++17", "-O3", str(out), "-o", str(exe)], check=True)
            subprocess.run([str(exe)], check=True)
    print("All three ordinary-component checks passed.")

if __name__ == "__main__":
    main()
