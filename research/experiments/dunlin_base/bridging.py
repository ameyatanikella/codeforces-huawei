"""Dunlin always requires each intermediate route to be a topological order.
Here an initial failed rotation can be provisional. Its immediate successor MUST put
both sides of every inverted arc back into order. Nothing with an open arc is saved.
"""
from lab import *
def build(z,m=None):
 diag=m is None
 def sub(a,q):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,q)
 h='''struct Crossing {
 CONFIG
 int vl=999,vh=-1,ul=999,uh=-1,n=0;
 bool gather(const State&s,const Move&m){
  int a=m.a,b=m.b,c=m.c+1;
  auto visit=[&](int i,int j){
   int l=j-(b-a),r=i+(c-b);
   vl=min(vl,l);vh=max(vh,l);
   ul=min(ul,r);uh=max(uh,r);
   return ++n<=(mode&16?4:1);
  };
  if(b-a<=c-b){
   for(int k=a;k<b;k++)for(int y:succ[s.p[k]]){
    int j=s.pos[y];if(j>=b&&j<c&&!visit(k,j))return false;
   }
  }else{
   for(int j=b;j<c;j++)for(int x:pred[s.p[j]]){
    int k=s.pos[x];if(k>=a&&k<b&&!visit(k,j))return false;
   }
  }
  return true;
 }
 bool settle(int l,int mid,int end)const{
  return !n||(l<=vl&&vh<mid&&mid<=ul&&uh<end);
 }
 int focus(int gap,const Move&m)const{
  if(mode&128)return gap;
  bool shorter=m.b-m.a<=m.c+1-m.b;
  bool pull=shorter;
  if(mode&4)pull=!shorter;
  if(mode&8)pull=gap*2>vh+ul;
  return pull?ul:vh+1;
 }
};
'''
 h=h.replace('CONFIG','static inline int mode=0;static inline long long admitted=0,calls=0,solved=0,paths=0,checked=0;'if diag else f'static constexpr int mode={m};')
 sub('static bool retried;',h+'static bool retried;')
 a=' if(v==w.forbidden)return false;'
 sub(a,a+'''
 Crossing aux;
 if(Crossing::mode&&depth==prevDepth){
  if(!aux.gather(s,m))return false;
  CHECK
 }'''.replace('CHECK','if(aux.n)++aux.admitted;'if diag else ''))
 a=' if(g>0){\n  int u=s.p[g-1],v=s.p[g];'
 sub(a,''' if(aux.n)g=aux.focus(g,m);
'''+a)
 a='    if(L==m.a&&D-1==m.c&&C==cuts[1])continue;'
 sub(a,a+'''
    if(!aux.settle(L,C,D))continue;
    CHECK'''.replace('CHECK','if(aux.n)++aux.calls;'if diag else''))
 sub('bump,d+grant>bump,win,pressure)&&precedenceBlock(s,m)){','bump,d+grant>bump,win,pressure)&&((Crossing::mode&1)||((Crossing::mode&2)&&d+coin>0)||precedenceBlock(s,m))){')
 a='     accepted++;if(!win.total)offerBest(s);\n    }'
 sub(a,a+'''else if((Crossing::mode&2)&&!m.type&&fraction>=origin)rescue(0);''')
 if diag:
  sub(' propagateWindows();',' propagateWindows();Crossing::mode=atoi(envs("STUDY","0"));')
  a='     if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){'
  sub(a,'''     long long before=Crossing::admitted;
'''+a+'''
      if(before!=Crossing::admitted){
       ++Crossing::solved;
       if(Crossing::mode&32768||!(Crossing::solved&127)){
        ++Crossing::checked;State k;k.init(s.p);
        if(k.cost!=s.cost||k.Gi!=s.Gi||k.Ei!=s.Ei||k.pos!=s.pos||k.PO!=s.PO||k.PP!=s.PP)abort();
        int t=0;
        for(int i=0;i<N;i++){
         int a=s.p[i];t+=win.distance(a,i)*win.multiplier[a];
         for(int b:succ[a])if(s.pos[b]<=i)abort();
        }
        if(t!=win.total)abort();
       }
      }''')
  sub('    if(chainStep(s,w,more,remain,price,pressure,depth-1)){reply.write(way);return true;}','    if(chainStep(s,w,more,remain,price,pressure,depth-1)){Crossing::paths+=aux.n>0;reply.write(way);return true;}')
  sub('purse.reset();closeWindows();','''fprintf(stderr,"bridge %ld %ld %lld %lld %lld %lld %lld\\n",iters,accepted,Crossing::admitted,Crossing::calls,Crossing::solved,Crossing::paths,Crossing::checked);
 purse.reset();closeWindows();''')
 return z
def stats(tag):
 d=read([tag])
 for n in sorted(next(iter(d.values()))):
  if not n.startswith('bridging:'):continue
  z=[list(map(int,next(x for x in (g/k/(c+'_'+n+'.log')).read_text().splitlines()if x.startswith('bridge ')).split()[1:]))for k,c in d]
  it,ac,r,c,s,p,t=map(sum,zip(*z))
  assert t<=s<=r and p<=s
  print(n,'M steps',round(it/1e6,1),'open',r,'tried',c,'successful',s,'deep',p,'verified',t,flush=True)
if __name__=='__main__':
 new('bridging',build(base()));compile_all('bridging')
 trial('bridgeProof','five',1,['bridging:'+str(32768+n)for n in [1,2,3,7,11,19,23,27,131]],.87,55160,[2,4,5,9,10,13,19,20,22,25])
 stats('bridgeProof')
 trial('bridging_a','six',1,['bridging:'+str(i)for i in [0,1,2,3,5,6,7,11,17,18,19,23,27,131]],2.55)
 stats('bridging_a');report(['bridging_a'])
