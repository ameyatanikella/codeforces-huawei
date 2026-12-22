"""Follow the alternative's other displaced endpoint to the next gap.
A contiguous three-cycle of cuts can restore either of two paths of
length two, even when the repair centered on the opening is impossible."""
from workshop import *
def make(z,m=None):
 live=m is None
 def sub(a,t):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,t)
 code='''   auto expand=[&](){
    if(!(mode&1)||(!p&&!q))return;
    int ref=mode&2?(t+1)%recent.count:t;
    auto emit=[&](int x,int y,int k,bool incoming){
     if(x<y?(x<=k&&k<=y):(k<=y||k>=x))return;
     if(!(mode&4))for(int t=0;t<m;t++){
      auto &h=dest[t];
      if(min({x,y,k})==min({h.i,h.j,h.k})&&max({x,y,k})==max({h.i,h.j,h.k})&&x+y+k==h.i+h.j+h.k)return;
     }
     CHECK
     send(x,y,k);
    };
    if(q&&j>0&&!(mode&32)){
     int h=recent.next[s.p[j-1]][ref],k=h<0?N:s.pos[h];
     if(k!=i&&(!(mode&128)||k==N||abs(k-j)<12||abs(k-g)<12))emit(g,j,k,false);
    }
    if(p&&i<N&&!(mode&64)){
     int h=parent[s.p[i]][ref],k=h<0?0:s.pos[h]+1;
     if(k!=j&&(!(mode&128)||!k||abs(k-i)<12||abs(k-g)<12))emit(i,g,k,true);
    }
   };
   if(!(mode&8))expand();
'''
 if live:
  sub('struct Chronicle{','''struct Chronicle{
 int mode=0;ll calls=0,extra=0,hits=0,checked=0;
 int mask=0;''')
  sub('  if(!active||recent.count<4)return 0;','  mask=0;++calls;\n  if(!active||recent.count<4)return 0;')
  code=code.replace('CHECK','''++extra;
     if(m>=30)abort();
     mask|=1<<m;
     if((mode&16384)&&!(extra&127)){
      ++checked;
      int l=min({x,y,k}),h=max({x,y,k}),f=x+y+k-l-h;
      if(l<0||l>=f||f>=h||h>N||x<=0||y>=N)abort();
      auto tmp=s.p;rotate(tmp.begin()+l,tmp.begin()+f,tmp.begin()+h);
      int pos[505];for(int a=0;a<N;a++)pos[tmp[a]]=a;
      auto joined=[&](int U,int V){
       if(U<0)return pos[V]==0;
       if(V<0)return pos[U]==N-1;
       return pos[V]==pos[U]+1;
      };
      if(!joined(s.at(x-1),s.at(y)))abort();
      if(incoming){
       if(!joined(s.at(k-1),s.at(x))||(k&&recent.next[s.p[k-1]][ref]!=s.at(x)))abort();
      }else if(!joined(s.at(y-1),s.at(k))||recent.next[s.p[y-1]][ref]!=s.at(k))abort();
     }''')
  sub(' propagateWindows();',' propagateWindows();chronicle.mode=atoi(envs("MODE","0"));')
  sub('    reply.write(reply.record(s,h,g));','    if(t<0&&~t<30&&(chronicle.mask>>~t&1))++chronicle.hits;\n    reply.write(reply.record(s,h,g));')
  sub('purse.reset();closeWindows();',''' auto &v0=chronicle;
 fprintf(stderr,"recourse %ld %ld %lld %lld %lld %lld\\n",iters,accepted,v0.calls,v0.extra,v0.hits,v0.checked);
 purse.reset();closeWindows();''')
 else:
  sub('struct Chronicle{','struct Chronicle{\n static constexpr int mode='+str(m)+';')
  code=code.replace('CHECK','')
 key='   if((p||q)&&a!=-1&&b!=-1&&i!=g+1&&j+1!=g)send(g,j,i);'
 sub(key,code+key)
 sub('   if(l>=each&&r>=each)break;', '   if(mode&8)expand();\n   if(l>=each&&r>=each)break;')
 sub('  constexpr int each=2;', '  int each=mode&16?3:2;')
 sub('chronicle.active=mobility>.26*N*N&&M<2*N;', 'chronicle.active=mobility>.26*N*N&&M<2*N||(chronicle.mode&256);')
 return z
if __name__=='__main__':save('recourse',safe(make(dunlin())))
