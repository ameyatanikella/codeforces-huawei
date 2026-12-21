from census import *
z=kagu()
i=z.index('struct Chronicle{')
legacy=z[i:z.index('} chronicle;',i)].replace('struct Chronicle{','struct Legacy{')+'} plain;'
head='''#include <bits/stdc++.h>
#include <cassert>
using namespace std;
using ll=long long;
int N,coalFwd[505],coalBwd[505];
struct State{
 int p[505],pos[505];int at(int i)const{return i<0||i>=N?-1:p[i];}
};
struct History{int count=0,next[505][16];} recent;
'''
main='''
int main(){
 mt19937 r(202621);
 int pos[505];long long matched=0,checked=0;
 plain.active=chronicle.active=true;
 for(int q=0;q<4000;q++){
  N=3+r()%498;
  State s{};
  iota(s.p,s.p+N,0);
  shuffle(s.p,s.p+N,r);
  for(int k=0;k<N;k++){
   s.pos[s.p[k]]=k;
   coalFwd[k]=1+r()%13;coalBwd[k]=1+r()%13;
  }
  recent.count=4+r()%13;
  for(int t=0;t<recent.count;t++){
   if(!t||r()%2==0)copy_n(s.p,N,pos);
   int a=1+r()%N;
   if(r()%3==0)a=3;
   for(int i=0;i<a;i++)swap(pos[r()%N],pos[r()%N]);
   for(int i=0;i<N;i++)recent.next[pos[i]][t]=i+1<N?pos[i+1]:-1;
  }
  plain.slot=chronicle.slot=r()%recent.count;
  plain.index();chronicle.index();
  for(int g=1;g<N;g++){
   Legacy::Trio x[64];Chronicle::Trio y[64],h[64];
   chronicle.mode=32768;
   int a=plain.moves(s,g,x,0),b=chronicle.moves(s,g,y,0);
   assert(a==b&&chronicle.slot==plain.slot);
   for(int j=0;j<a;j++){
    assert(x[j].i==y[j].i&&x[j].j==y[j].j&&x[j].k==y[j].k);
    ++matched;
   }
   int hold=chronicle.slot;
   chronicle.mode=32768|(r()%512);
   int c=chronicle.moves(s,g,h,0);
   assert(c<=40);
   checked+=c;chronicle.slot=hold;
  }
 }
 printf("census checked %lld legacy and %lld varied options\\n",matched,checked);
}
'''
txt=head+legacy+'\n'+(d/'census.inc').read_text()+main
if 'inspect'not in os.environ:(b/'census_audit.cpp').write_text(txt)
print(len(txt))
