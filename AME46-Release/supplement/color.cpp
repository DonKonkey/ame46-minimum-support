#include <cstdio>
#include <algorithm>
#include <vector>
#include <cstring>
#include <cassert>
using namespace std;
using U=unsigned;
int pc(int x){return __builtin_popcount(x);}
int low(int x){return __builtin_ctz(x);}
int A[6],B[6],AC[6],BC[6],C[6],row[19],column[19],nFree,n;
int code[19],freeX[17],freeY[17],x[6][6];

int M[17];
long long all,second,viable;
int mode;
#include <array>
#include <cstdint>
#include <cstdlib>
using L=uint64_t;
struct Paint{
 unsigned char t[19],v[17];
 L eq[3]={};
};
vector<Paint> grp[131072];
long long hits,exam,eligible;
int satB;
array<int,6> bound;
array<int,6> degrees(int *t){
 array<int,6> d;
 for(int j=0;j<6;j++)d[j]=pc(t[j]);sort(d.begin(),d.end());return d;
}
vector<array<int,19>> trans;
void symmetries(){
 trans.clear();

#ifdef NO_EXTRA_SYMMETRY
 return;
#endif
 // For this alternative check, relabel A and B inside identical neighborhoods.
 int where[6][6]={};for(int i=0;i<19;i++)where[row[i]][column[i]]=i;
 array<int,6> a={0,1,2,3,4,5};
 do{
  bool ok=true;for(int i=0;i<6;i++)if(A[a[i]]!=A[i])ok=false;
  if(!ok)continue;
  array<int,6>b={0,1,2,3,4,5};
  do{
   bool valid=true;for(int i=0;i<6;i++)if(B[b[i]]!=B[i])valid=false;
   if(!valid)continue;
   array<int,19> u;
   for(int k=0;k<19;k++)u[k]=where[a[row[k]]][b[column[k]]];
   trans.push_back(u);
  }while(next_permutation(b.begin(),b.end()));
 }while(next_permutation(a.begin(),a.end()));
}
bool canonical(const Paint& c){
 for(const auto& u:trans){
  int t[6]={},nxt=1;
  for(int i=0;i<19;i++){
   int &v=t[c.t[u[i]]];if(!v)v=nxt++;
   if(v<c.t[i]+1)return false;
   if(v>c.t[i]+1)break;
  }
 }
 return true;
}

// For each free AB edge, M lists allowed third labels. The weights of
// its incident triples sum to one. Every AC and BC edge has the same rule.
bool check(){
 for(int a=0;a<6;a++){
   int v=0;for(int b=A[a];b;b&=b-1)v|=BC[low(b)];
   if(AC[a]&~v)return false;
 }
 for(int b=0;b<6;b++){
   int v=0;for(int a=B[b];a;a&=a-1)v|=AC[low(a)];
   if(BC[b]&~v)return false;
 }

 for(int i=0;i<17;i++)M[i]=AC[freeX[i]]&BC[freeY[i]];
 bool changed=true;
 while(changed){
  changed=false;
  for(int axis=0;axis<2;axis++)for(int j=0;j<6;j++){
   int least=0,multi=0,seen=0;
   int L=axis?B[j]:A[j];
   for(int h=L;h;h&=h-1){
    int i=axis?x[low(h)][j]:x[j][low(h)],m=M[i];
    if(!m)return false;
    if(!(m&(m-1))){if(least&m)return false;least|=m;}
    multi|=seen&m;seen|=m;
   }
   if(seen!=(axis?BC[j]:AC[j]))return false;
   for(int h=L;h;h&=h-1){
    int i=axis?x[low(h)][j]:x[j][low(h)],m=M[i];
    if(m&(m-1)){
     if(m&~multi){
      m&=~multi;
      if(m&(m-1))return false;
     }else m&=~least;
     if(m!=M[i]){M[i]=m;changed=true;}
    }
   }
  }
 }
 viable++;int req=0;
 for(int i=0;i<17;i++)if(pc(M[i])==1)req|=1<<i;
 Paint z;
 for(int j=0;j<17;j++)z.v[j]=M[j];
 int ij=0;
 for(int j=0;j<19;j++){
  z.t[j]=code[j];
  for(int h=0;h<j;h++,ij++)if(code[h]==code[j])z.eq[ij/64]|=1ULL<<(ij%64);
 }
 grp[req].push_back(z);
 return true;
}
// Color the 19 classical AB positions properly in row-major order.
// Only one previously unused color is needed at each step.
void rec(int k,int nxt){
 if(k==19){
  all++;
  int sat=0,hi=0;
  for(int i=0;i<6;i++){if(C[i]==1)return;sat+=!C[i];hi+=C[i]>3;}
  array<int,6> d;copy(C,C+6,d.begin());sort(d.begin(),d.end());if(d<bound)return;
  if(sat>satB)return;
  second++;
  check();
  return;
 }
 int a=row[k],b=column[k];
 for(int u=AC[a]&BC[b]&((1<<(nxt+1))-1);u;u&=u-1){
  int c=low(u),bit=1<<c;
  AC[a]^=bit;BC[b]^=bit;C[c]--;
  bool ok=true;
  if(k==18||row[k+1]!=a){
   int v=0;
   for(int h=A[a];h;h&=h-1)v|=BC[low(h)];
   if(AC[a]&~v)ok=false;
  }
  if(ok)for(int h=B[b]&((1<<(a+1))-1);h;h&=h-1)if(!(AC[low(h)]&BC[b])){ok=false;break;}
  if(mode){
   if(C[c]<2)ok=false;
   if(C[c]==2){int twice=0;for(int j=0;j<6;j++)twice+=C[j]==2;if(twice>count(bound.begin(),bound.end(),2))ok=false;}
   
  }
  if(ok){code[k]=c;rec(k+1,nxt+(nxt==c));}
  AC[a]|=bit;BC[b]|=bit;C[c]++;
 }
}
// A common collision in the colorings repeats a classical CD pair.
// Otherwise require at least two candidate words on every residual line.
void combine(const Paint& c,const Paint& d){
 if((c.eq[0]&d.eq[0])|(c.eq[1]&d.eq[1])|(c.eq[2]&d.eq[2]))return;
 hits++;
 int open[6]={63,63,63,63,63,63};
 for(int j=0;j<19;j++)open[c.t[j]]^=1<<d.t[j];
 int w[612],nw=0,degree[216]={};
 for(int i=0;i<17;i++){
  int start=nw;
  for(int u=c.v[i];u;u&=u-1){
   int cc=low(u);
   for(int z=d.v[i]&open[cc];z;z&=z-1){
    int dd=low(z),a=freeX[i],b=freeY[i];
    w[nw++]=216*a+36*b+6*cc+dd;
    degree[36+6*a+cc]++;degree[72+6*a+dd]++;degree[108+6*b+cc]++;degree[144+6*b+dd]++;degree[180+6*cc+dd]++;
   }
  }
  if(nw-start<2)return;
 }
 for(int j=1;j<6;j++){
  int s=0;for(int k=36*j;k<36*(j+1);k++)s+=(degree[k]>=2);
  if(s!=17)return;
 }
 eligible++;
 for(int j=0;j<nw;j++)printf("%d ",w[j]);puts("");
}
int main(){
 int index=0;
 while(scanf("%d",A)==1){
  n=0;nFree=0;
  for(int i=1;i<6;i++)if(scanf("%d",A+i)!=1)return 2;
  fill(B,B+6,0);
  for(int a=0;a<6;a++)for(int b=0;b<6;b++)if(A[a]>>b&1){
   x[a][b]=nFree;freeX[nFree]=a;freeY[nFree++]=b;B[b]|=1<<a;
  }else{row[n]=a;column[n++]=b;}
  for(int j=0;j<6;j++){AC[j]=BC[j]=63;C[j]=6;}
  assert(n==19&&nFree==17);
  satB=count(B,B+6,0);bound=degrees(B);
  mode=satB==0; symmetries();
  all=viable=second=0;
  exam=hits=eligible=0;rec(0,0);
  for(int i=0;i<131072;i++)if(!grp[i].empty()&&pc(i)<=8){
   vector<Paint> use;
   for(const auto& c:grp[i])if(canonical(c))use.push_back(c);
   if(use.empty())continue;
   int f=131071^i;
   for(int b=f;;b=(b-1)&f){
    if(!grp[b].empty()){
     exam+=(long long)grp[b].size()*use.size();
     #ifndef COUNT
     for(const auto& c:use)for(const auto& d:grp[b])combine(c,d);
#endif
    }
    if(!b)break;
   }
  }
  for(auto &g:grp)g.clear();
  fprintf(stderr,"%d %d %lld %lld %lld %lld %lld %lld\n",++index,satB,all,second,viable,exam,hits,eligible);
 }
}
