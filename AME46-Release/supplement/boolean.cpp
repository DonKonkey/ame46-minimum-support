// Audit of terminal support domains by binary branching on individual words.
// The only input is a list of possible words per domain, encoded in base 6.
#include <algorithm>
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
using namespace std;
using Set=__uint128_t;
int pc(Set s){return __builtin_popcountll(s)+__builtin_popcountll(s>>64);}
int first(Set s){assert(s);return uint64_t(s)?__builtin_ctzll(s):64+__builtin_ctzll(s>>64);}
Set bit(int x){return Set(1)<<x;}
int pairval[1296][6],indexOf[1296],W[128],n;
Set group[216];
int coord[6]={3,5,6,9,10,12}, part[6];
int P=17,K=40;
long long nodes;
bool search(Set live,Set yes){
 ++nodes;
 int pick=-1;
 while(true){
  if((yes&~live)||pc(live)<K||pc(yes)>K)return false;
  if(pc(live)==K)yes=live;
  if(pc(yes)==K)live=yes;
  Set add=yes,del=0;
  int best=129;
  for(int i=5;i>=0;i--){
   int lower=0;
   for(int j=0;j<36;j++){
    Set domain=group[36*i+j];if(!domain)continue;
    Set D=domain&live,F=D&yes;
    if(!(D&(D-1)))return false;
    lower+=max(2,pc(F));if(lower>K)return false;
    if(pc(D)==2)add|=D;
    for(Set xs=D;xs;xs&=xs-1){
     int ix=first(xs),x=W[ix];Set a=bit(ix);
     Set options=0,common=~Set(0);
     // Each active word needs at least one full rectangle in this split.
     // Each active pair on this line also needs a common parallel mate.
     for(Set ys=D^a;ys;ys&=ys-1){
      int iy=first(ys),y=W[iy];Set b=bit(iy),joint=~Set(0);
      bool ok=false;
      Set parallel=live&group[36*(5-i)+pairval[x][5-i]]&~a;
      for(;parallel;parallel&=parallel-1){
       int iz=first(parallel);
       int iw=indexOf[W[iz]+y-x];
       if(iw<0||!(bit(iw)&live))continue;
       ok=true;
       joint&=bit(iz)|bit(iw);
      }
      if(ok){
       options|=b;common&=joint|b;
       if((a&yes)&&(b&yes))add|=joint;
      }else if(b&yes){del|=a;break;}
     }
     if(!options)del|=a;
     else if(a&yes)add|=common;
    }
    if((D^F)&&pc(D^F)<best){pick=first(D^F);best=pc(D^F);}
   }
  }
  if(add==yes&&!del)break;
  live&=~del;yes=add;
 }
 if(yes==live)return true;
 assert(pick>=0 && (bit(pick)&live) && !(yes&bit(pick)));
 return search(live^bit(pick),yes)||search(live,yes|bit(pick));
}
int main(int argc,char**argv){
 if(argc==3){P=atoi(argv[1]);K=atoi(argv[2]);}
 for(int x=0;x<1296;x++)for(int i=0;i<6;i++){
  int t=x;
  for(int j=0;j<4;j++,t/=6)if((coord[i]>>j)&1)pairval[x][i]=6*pairval[x][i]+t%6;
 }
 char row[8192];long long total=0,survive=0;
 while(fgets(row,sizeof row,stdin)){
  assert(strchr(row,'\n'));
  fill(indexOf,indexOf+1296,-1);fill(group,group+216,0);n=0;
  char* end=row;
  while(true){
   char* p=end;long x=strtol(p,&end,10);
   if(end==p)break;
   assert(n<127&&x>=0&&x<1296&&indexOf[x]<0);
   for(int i=0;i<6;i++)group[i*36+pairval[x][i]]|=bit(n);
   W[n]=x;indexOf[x]=n++;
  }
  for(int i=0;i<6;i++){
   int g=0;
   for(int j=0;j<36;j++)g+=!!group[i*36+j];
   assert(g==P);
  }
  total++;
  if(search(bit(n)-1,0)){printf("%s",row);fflush(stdout);survive++;}
 }
 fprintf(stderr,"%lld domains %lld nodes %lld survive\n",total,nodes,survive);
}
