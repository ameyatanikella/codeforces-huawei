from north import *
def splice(z,mode=None,test=False):
 z=replace(z,' if(shortlist)initQ(shortlist);',' if(shortlist)initQ(shortlist);\n exchange0.init('+(str(mode)if mode is not None else 'atoi(envs("TRIAL","0"))')+');')
 z=replace(z,'static int tails[24][3],heads[24][3];','static int tails[24][4],heads[24][4];')
 z=replace(z,'static bool chainStep(State&', (D/'splice.inc').read_text()+'static bool chainStep(State&')
 z=replace(z,' unsigned index=memo.mark(s,m);', ''' if(depth==prevDepth)exchange0.attempts=0;
 unsigned index=memo.mark(s,m);
 if(m.type==2)index^=unsigned(s.p[m.j])*3476745551u;''')
 z=replace(z,' if(w.freeAll){applyMove(s,m);return;}', ''' if(m.type==2){applyMove(s,m);w.update(s,m,diff);return;}
 if(w.freeAll){applyMove(s,m);return;}''')
 z=replace(z,' int cuts[3]={m.a,m.a+m.c+1-m.b,m.c+1};',''' int cuts[4]={m.a,m.a+m.c+1-m.b,m.c+1,-1};
 if(m.type==2)cuts[3]=m.a+m.c+1-m.j;''')
 z=replace(z,' for(int t=0;t<3;t++){\n  int k=cuts[t];',' tails[depth][3]=-1;\n for(int t=0;t<3+(m.type==2);t++){\n  int k=cuts[t];')
 z=replace(z,'for(int k=depth+1;k<=prevDepth;k++)for(int j=0;j<3;j++){','for(int k=depth+1;k<=prevDepth;k++)for(int j=0;j<4;j++){')
 a='''  if(exchange0.attempts<(exchange0.mode&32?3:1)&&
     (depth==prevDepth||(exchange0.mode&64)||depth+2>=prevDepth)&&
     (!more.b||(exchange0.mode&128))){
   exchange0.attempts++;
   Move next;double left=0.;int delta=0;
   if(exchange0.search(s,w,g,room,price,pressure,depth,best,next,left,delta)){
    turn(s,w,next,delta);return true;
   }
   if(next.b&&depth&&!(exchange0.mode&256)){
    if(chainStep(s,w,next,left,price,pressure,depth-1))return true;
   }
  }
'''
 z=replace(z,'  if(more.b){\n   Reply::Trial',a+'  if(more.b){\n   Reply::Trial')
 z=replace(z,' turn(s,w,inv,-v);cell=', ' if(m.type==2){inv.type=2;inv.b=cuts[3];inv.j=cuts[1];}\n turn(s,w,inv,-v);cell=')
 if test:
  z=replace(z,' if(m.type==2){applyMove(s,m);w.update(s,m,diff);return;}', '''
 if(m.type==2){
  applyMove(s,m);w.update(s,m,diff);
  ll gg,ee;fullGEi(s.p,gg,ee);int fees=0;
  for(int i=0;i<N;i++){
   int u=s.p[i];if(s.pos[u]!=i)abort();
   for(int v:succ[u])if(s.pos[v]<i)abort();
   if(!w.freeAll)fees+=w.distance(u,i)*w.multiplier[u];
  }
  if(gg!=s.Gi||ee!=s.Ei||fullCost(s.p)!=s.cost||fees!=w.total)abort();
  return;
 }''')
 return z.replace('limitR=.50;','limitR=.34;')
def versions():
 return {'splice':kagu(),'spliceN':corrected(source(),1)}
if __name__=='__main__':
 from cpu import cpumany
 from crossing import audit
 z=versions()
 def checked(w):return audit(replace(splice(w,None,True),'struct Filter{','static int debt=0;\nstruct Filter{'))
 a={k+'Aud':checked(w)for k,w in z.items()}
 if len(sys.argv)>1:
  cpumany({k:splice(v)for k,v in z.items()})
  many(a)
 else:print({k:len(v)for k,v in a.items()})
