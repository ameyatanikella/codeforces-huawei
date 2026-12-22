"""Allow separated block exchanges at arbitrary depths. A four-cut move
can compete with every regular rotation, close immediately or recurse."""
from workshop import *
def make(z,m=None):
 live=m is None
 def sub(a,t):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,t)
 body=(d/'yoke.inc').read_text()
 head='''struct Yoke{
 int mode=0;
 ll calls=0,held=0,closed=0,win=0,attempted=0,checks=0,total=0;
 void audit(const State&s,const WindowPenalty&w,const Move&m,int z,int g){
  ++total;
  if(!(mode&32768)||(total&255))return;
  vector<int>p;
  for(auto [a,b]:{pair{0,m.a},pair{m.j,m.c+1},pair{m.b,m.j},pair{m.a,m.b},pair{m.c+1,N}})
   p.insert(p.end(),s.p.begin()+a,s.p.begin()+b);
  State t;t.init(p);
  bool ok=true;int cost=0;
  for(int i=0;i<N;i++){
   int u=p[i];
   for(int v:succ[u])if(t.pos[v]<=i)ok=false;
   cost+=WindowPenalty::distance(u,i)*w.multiplier[u];
  }
  if(ok!=fourPrec(s,m)||cost-w.total!=z||s.cost+m.dC!=t.cost||s.Gi+m.dGi!=t.Gi||s.Ei+m.dEi!=t.Ei||t.pos[s.p[g-1]]+1==t.pos[s.p[g]])abort();
  State u=s;applyMove(u,m);
  if(u.p!=p||u.pos!=t.pos||u.PO!=t.PO||u.PP!=t.PP)abort();
  Move h=m;h.b=m.a+m.c+1-m.j;h.j=m.a+m.c+1-m.b;
  h.dGi*=-1;h.dEi*=-1;h.dC*=-1;
  WindowPenalty r=w;
  r.update(u,m,z);
  int diff=r.delta(u,h,r.before(h),[](int){return false;});
  if(diff!=-z)abort();
  applyMove(u,h);r.update(u,h,diff);
  if(u.p!=s.p||u.pos!=s.pos||u.PO!=s.PO||u.PP!=s.PP||u.Gi!=s.Gi||u.Ei!=s.Ei||u.cost!=s.cost||r.total!=w.total)abort();
  ++checks;
 }
} yoke;
''' if live else 'struct Yoke{static constexpr int mode='+str(m)+';}yoke;\n'
 sub('static bool retried;',head+'static bool retried;')
 sub('tails[24][3],heads[24][3]', 'tails[24][4],heads[24][4]')
 sub(' unsigned index=memo.mark(s,m);',' unsigned index=memo.mark(s,m)^(m.type?unsigned(s.p[m.j]+1)*0x6d2b79f5u:0u);')
 sub(' turn(s,w,m,v);room-=v*pressure;', ''' if(m.type){COUNTapplyMove(s,m);w.update(s,m,v);}
 else turn(s,w,m,v);
 room-=v*pressure;'''.replace('COUNT','++yoke.attempted;' if live else ''))
 sub(' int cuts[3]={m.a,m.a+m.c+1-m.b,m.c+1};',''' int cuts[4]={m.a,m.a+m.c+1-m.b,m.c+1,-1};
 if(m.type){
  cuts[1]=m.a+m.c+1-m.j;
  cuts[3]=m.c+1-(m.b-m.a);
 }
 tails[depth][3]=heads[depth][3]=-1;''')
 sub(' for(int t=0;t<3;t++){\n  int k=cuts[t];',' for(int t=0;t<3+int(m.type!=0);t++){\n  int k=cuts[t];')
 sub('for(int k=depth+1;k<=prevDepth;k++)for(int j=0;j<3;j++)','for(int k=depth+1;k<=prevDepth;k++)for(int j=0;j<4;j++)')
 sub('    if(L==m.a&&D-1==m.c&&C==cuts[1])continue;', '    if(!m.type&&L==m.a&&D-1==m.c&&C==cuts[1])continue;')
 sub(' turn(s,w,inv,-v);cell={index,tide.at,budget};return false;', ''' if(m.type){inv.type=2;inv.j=cuts[3];applyMove(s,inv);w.update(s,inv,-v);}
 else turn(s,w,inv,-v);
 cell={index,tide.at,budget};return false;''')
 if live:
  sub(' propagateWindows();',' propagateWindows();yoke.mode=atoi(envs("MODE","0"));')
  sub('purse.reset();closeWindows();',''' auto&yy=yoke;
 fprintf(stderr,"yoke %ld %ld %lld %lld %lld %lld %lld %lld\\n",iters,accepted,yy.calls,yy.closed,yy.attempted,yy.win,yy.checks,yy.total);
 purse.reset();closeWindows();''')
 for k,s in [('CALLS','++yoke.calls;'),('VALIDATE','yoke.audit(s,w,h,z,g);'),('FINISH','++yoke.closed;')]:body=body.replace(k,s if live else '')
 sub('  if(more.b){\n   Reply::Trial way=reply.record(s,more,g);',body+'''  if(more.b){
   Reply::Trial way{};if(!more.type)way=reply.record(s,more,g);''')
 sub('    Reply::Trial way=reply.record(s,backup,g);','    Reply::Trial way{};if(!backup.type)way=reply.record(s,backup,g);')
 for name,val in [('more','remain'),('backup','credit')]:
  a='if(chainStep(s,w,'+name+','+val+',price,pressure,depth-1)){'
  sub(a+'reply.write(way);return true;}',a+'if(!'+name+'.type)reply.write(way);'+('else ++yoke.win;'if live else '')+'return true;}')
 assert z.count('{')==z.count('}')
 return z
if __name__=='__main__':save('yoke',safe(make(dunlin())))
