// AME(4,6), Section 9. Standalone reconstruction from the written mathematics.
// No input graph files or previously computed support masks are used.
#include <algorithm>
#include <array>
#include <cstdint>
#include <vector>
#include <cstdio>
#include <cstdlib>
#include <cassert>
#include <string>
#include <numeric>
#include <utility>
#include <fstream>
#include <iostream>
#include <stdexcept>
using namespace std;
using U=uint32_t; using W=uint64_t;
int pc(U x){return __builtin_popcount(x);}
int low(U x){assert(x);return __builtin_ctz(x);}
using Six=array<int,6>;
int fact(int k){int n=1;while(k)n*=k--;return n;}
int multiplicities(Six v){sort(v.begin(),v.end());int n=1;for(int i=0,j;i<6;i=j){j=i+1;while(j<6&&v[i]==v[j])++j;n*=fact(j-i);}return n;}
struct Boards {
 Six r{},dr{}; vector<Six> out;
 W mass=0;
 // Columns are sorted by the binary prefix read from top to bottom.
 // Choose rows in degree order. Compare lexicographically minimal
 // boards under permutations preserving degrees and column re-sorts.
 int canonical(int n){
    Six key{},ix{};iota(ix.begin(),ix.end(),0);int fix=0;
    for(int b=0;b<6;b++) for(int a=0;a<n;a++)key[b]=2*key[b]+((r[a]>>(5-b))&1);
    if(!is_sorted(key.begin(),key.end()))return 0;
    // Compare sorted column strings themselves, not a flattened row array.
    // Lex order of this key need not be prefix-compatible: thus only test on complete boards.
    assert(n==6);
    do{
      bool ok=true;for(int a=0;a<6;a++)if(dr[a]!=dr[ix[a]]){ok=false;break;}
      if(!ok)continue;
      Six cc{};
      for(int a:ix)for(int b=0;b<6;b++)cc[b]=2*cc[b]+((r[a]>>(5-b))&1);
      sort(cc.begin(),cc.end());if(cc<key)return 0;if(cc==key)fix++;
    }while(next_permutation(ix.begin(),ix.end()));
    return fix*multiplicities(key);
 }
 void build(int n=0,int left=17,int bound=0){
    if(n==6){
       if(left)return;
       Six dc{};for(int v:r)for(int b=0;b<6;b++)dc[b]+=(v>>b)&1;
       sort(dc.begin(),dc.end());if(find(dc.begin(),dc.end(),1)!=dc.end()||dc<dr)return;
       int stab=canonical(n);if(!stab)return;
       assert((720*720)%stab==0);mass+=W(720*720/stab)*(dc==dr?1:2);out.push_back(r);return;
    }
    for(int bits=0;bits<64;bits++){
       int deg=pc(bits);if(deg==1||deg<bound||deg*(6-n)>left||left-deg>6*(5-n))continue;
       bool ordered=true;
       for(int b=0;b<5;b++)if(((bits>>b)&3)==2){
          bool tied=true;for(int a=0;a<n;a++)if(((r[a]>>b)&3)%3)tied=false;
          if(tied){ordered=false;break;}
       }
       if(ordered){r[n]=bits;dr[n]=deg;build(n+1,left-deg,deg);}
    }
 }
};
const U FREE=(1u<<17)-1, FILLED=(1u<<19)-1, BAD=1u<<30;
struct Matching {U allowed=0,needed=0;};
struct Piece {
 U filled; Matching choices; int deficit;
 W collision[3]{};
};
struct Record {
 W same[3]{};
 unsigned char color[19]{}, options[17]{};
};
struct Model {
 Six board, col{}; int a[17],b[17],x[19],y[19];
 U row[6]{},column[6]{},touch[17]{};
 vector<Matching> cache;
 vector<Piece> parts;
 vector<int> bycell[19];
 vector<int> exact;
 vector<vector<Record>> groups;
 vector<int> keys;
 U minDef=0, countMin=0;
 W profile=0, selected=0, survived=0, pairs=0, orth=0, terminal=0;
 int id;
 ostream &out;
 Model(const Six& r,int i,ostream& s):board(r),cache(1<<17),exact(1<<19,-1),groups(1<<17),id(i),out(s){
    int f=0,k=0;
    for(int u=0;u<6;u++)for(int v=0;v<6;v++){
      if(r[u]&(1<<(5-v))){a[f]=u;b[f]=v;row[u]|=1u<<f;column[v]|=1u<<f;col[v]++;f++;}
      else {x[k]=u;y[k]=v;k++;}
    }
    assert(f==17&&k==19);
    for(int e=0;e<17;e++)touch[e]=row[a[e]]|column[b[e]];
    minDef=*min_element(col.begin(),col.end());
    for(int z:col){countMin+=(z==int(minDef));profile+=W(1)<<(4*(6-z));}
    // Higher histogram number means lexicographically smaller sorted profile.
    // Sum of six multiplicities cannot carry into the next base-16 digit.
 }
 // For a bit set m, take the union and intersection of perfect matchings
 // of the subgraph induced on its NONISOLATED endpoints. A branch must
 // retain all other endpoints, even if they would become isolated.
 Matching possible(U m){
    if(!m)return {};
    Matching &ans=cache[m];if(ans.allowed)return ans;
    int e=low(m);
    U any=0,all=m;
    for(U es=m&row[a[e]];es;es&=es-1){
       int t=low(es);U tail=m&~touch[t];
       U gone=(m&touch[t])&~(1u<<t);bool ok=true;
       while(gone){
         int j=low(gone);gone&=gone-1;
         if(a[j]==a[t]?!(tail&column[b[j]]):!(tail&row[a[j]])){ok=false;break;}
       }
       if(!ok)continue;
       Matching sub=possible(tail);if(sub.allowed==BAD)continue;
       any|=sub.allowed|(1u<<t);all&=sub.needed|(1u<<t);
    }
    ans=any?Matching{any,all}:Matching{BAD,0};return ans;
 }
 // Select non-attacking rooks on classical cells directly, allowing empty sets.
 void rooks(int start,U used,U ra,U cb){
    int size=pc(used);if(6-size<int(minDef))return;
    if(size!=5){
       U mask=FREE;
       for(int i=0;i<6;i++){if(ra>>i&1)mask&=~row[i];if(cb>>i&1)mask&=~column[i];}
       bool ok=true;
       for(int i=0;i<6;i++){
           if(!(ra>>i&1)&&!(mask&row[i]))ok=false;
           if(!(cb>>i&1)&&!(mask&column[i]))ok=false;
       }
       Matching mm=possible(mask);
       if(ok&&mm.allowed!=BAD){
          Piece p{used,mm,6-size};int j=0;
          for(int u=0;u<19;u++)for(int v=0;v<u;v++,j++)
            if((used>>u&1)&&(used>>v&1))p.collision[j/64]|=W(1)<<(j%64);
          assert(exact[used]==-1);exact[used]=(int)parts.size();
          if(used)bycell[low(used)].push_back(exact[used]);parts.push_back(p);
       }
    }
    for(int k=start;k<19;k++){
       if(!(ra>>x[k]&1)&&!(cb>>y[k]&1))
        rooks(k+1,used|(1u<<k),ra|(1u<<x[k]),cb|(1u<<y[k]));
    }
 }
 int ix[6]{};
 bool propagate(Matching* m,U &unique){
   for(;;){
     U two=0,one=0,owned=0;
     for(int i=0;i<6;i++){
        two|=one&m[i].allowed;one|=m[i].allowed;
        if(owned&m[i].needed)return false;
        owned|=m[i].needed;
     }
     if(one!=FREE)return false;
     unique=one^two;
     if(owned==unique)return true;
     bool changed=false;
     for(int i=0;i<6;i++){
       U keep=m[i].allowed&~(owned^m[i].needed);
       U have=unique&m[i].allowed;
       for(U f=have&~m[i].needed;f;f&=f-1)keep&=~(touch[low(f)]^ (1u<<low(f)));
       if((keep&have)!=have)return false;
       if(keep==m[i].allowed)continue;
       U removed=m[i].allowed^keep;
       while(removed){
          int z=low(removed);removed&=removed-1;
          if(!(row[a[z]]&keep)||!(column[b[z]]&keep))return false;
       }
       m[i]=possible(keep);if(m[i].allowed==BAD)return false;changed=true;
     }
     if(!changed)throw logic_error("propagation did not advance");
   }
 }
 void leaf(){
    Matching m[6]; for(int i=0;i<6;i++)m[i]=parts[ix[i]].choices;
    U key=0;if(!propagate(m,key))return;
    survived++;
    auto &g=groups[key];if(g.empty())keys.push_back(key);
    g.emplace_back();Record& rec=g.back();
    for(int i=0;i<6;i++){
       auto &p=parts[ix[i]];for(int j=0;j<3;j++)rec.same[j]|=p.collision[j];
       for(U s=p.filled;s;s&=s-1)rec.color[low(s)]=(unsigned char)i;
       for(U s=m[i].allowed;s;s&=s-1)rec.options[low(s)]|=1u<<i;
    }
 }
 void partition(U left,int step,int mins,W hist){
   if(pc(left)>(6-int(minDef))*(6-step))return;
   if(step==5){
     int j=exact[left];if(j<0)return;
     auto &p=parts[j];if(mins+(p.deficit==int(minDef))>int(countMin))return;
     if(hist+(W(1)<<(4*(6-p.deficit)))>profile)return;
     ix[step]=j;selected++;leaf();return;
   }
   if(!left){
      if(exact[0]>=0){ix[step]=exact[0];partition(0,step+1,mins+(minDef==6),hist+1);}
      return;
   }
   for(int j:bycell[low(left)]){
      auto &p=parts[j];if((p.filled&left)!=p.filled)continue;
      int nm=mins+(p.deficit==int(minDef));if(nm>int(countMin))continue;
      W h=hist+(W(1)<<(4*(6-p.deficit)));if(h>profile)continue;
      ix[step]=j;partition(left^p.filled,step+1,nm,h);
   }
 }
 // First count AB options, then check the five remaining projections.
 void combine(const Record &c,const Record &d){
    unsigned char freeD[6]={63,63,63,63,63,63};
    for(int i=0;i<19;i++)freeD[c.color[i]]&=~(1u<<d.color[i]);
    W masks[17];
    for(int j=0;j<17;j++){
       W mm=0;for(U p=c.options[j];p;p&=p-1){
         int z=low(p);mm|=W(freeD[z]&d.options[j])<<(6*z);
       }
       if(!mm||!(mm&(mm-1)))return;
       masks[j]=mm;
    }
    W one[5]{},two[5]{};
    for(int j=0;j<17;j++){
       for(W q=masks[j];q;q&=q-1){
         int cd=__builtin_ctzll(q),v=cd/6,w=cd%6;
         int idx[5]={a[j]*6+v,a[j]*6+w,b[j]*6+v,b[j]*6+w,cd};
         for(int k=0;k<5;k++){W bit=W(1)<<idx[k];two[k]|=one[k]&bit;one[k]|=bit;}
       }
    }
    for(int k=0;k<5;k++)if(__builtin_popcountll(two[k])!=17)return;
    terminal++;
    int n=0;for(W q:masks)n+=__builtin_popcountll(q);
    out<<id<<' '<<n;
    for(int j=0;j<17;j++)for(W q=masks[j];q;q&=q-1)
       out<<' '<<36*(6*a[j]+b[j])+__builtin_ctzll(q);
    out<<'\n';
 }
 void compare(int k,int l){
    const auto& g=groups[k]; const auto &h=groups[l];
    pairs+=W(g.size())*h.size();
    for(auto &c:g)for(auto &d:h){
       if((c.same[0]&d.same[0])|(c.same[1]&d.same[1])|(c.same[2]&d.same[2]))continue;
       orth++;combine(c,d);
    }
 }
 void run(){
    rooks(0,0,0,0);partition(FILLED,0,0,0);
    for(int k:keys){
       // Pair each unordered pair of different masks once: smaller popcount second, then smaller value.
       auto accept=[&](int m){
         if((k&m)||groups[m].empty())return;
         if(pc(m)<pc(k)||(pc(m)==pc(k)&&m<=k))compare(k,m);
       };
       if(keys.size()<(1u<<(17-pc(k)))){for(int m:keys)accept(m);}
       else for(U m=FREE^k;;m=(m-1)&(FREE^k)){accept(m);if(!m)break;}
    }
 }
};
int main(int argc,char **argv){
  ios::sync_with_stdio(false);
  Boards b;b.build();
  cerr<<"boards "<<b.out.size()<<" labelled "<<b.mass<<endl;
  if(argc==1)return 0;
  if(argc!=4)throw invalid_argument("usage: generate shard-index shard-count output");
  int start=stoi(argv[1]), stride=stoi(argv[2]);if(start<0||stride<=start)throw invalid_argument("shard");
  ofstream out;out.exceptions(ios::badbit|ios::failbit);out.open(argv[3]);
  for(int i=start;i<(int)b.out.size();i+=stride){
    Model m(b.out[i],i,out);m.run();
    cout<<i;for(int t:b.out[i])cout<<" "<<t;
    cout<<" "<<m.selected<<" "<<m.survived<<" "<<m.pairs<<" "<<m.orth<<" "<<m.terminal<<'\n';
    if(i/stride%10==0)cout.flush();
  }
  out.close();cout.flush();return !cout.good();
}
