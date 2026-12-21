from release3 import *
def cascade(z,mode=None,check=False):
 a=(D/'cascade.inc').read_text().replace('if(k<3||(k&1)==0&&k<4)','if(k<3)').replace(',edge[505]{}','')
 if check:
  a=replace(a,' int code=0,',''' long trials=0,nontrivial=0,whole=0,passes=0,ok=0,win=0;
 double objective=0;
 ~Cascade(){if(trials)fprintf(stderr,"cascade %d %ld %ld %ld %ld %ld %ld %.5f\\n",used,trials,nontrivial,whole,passes,ok,win,objective);}
 int code=0,''')
  a=replace(a,'  e.n=size;','''  for(int i=0;i<size;i++){
   int n=0;
   for(int j=0;j<size;j++)n+=e.y[i]==e.z[j];
   if(n!=1)abort();
  }
  e.n=size;''')
  a=replace(a,'  const Edit&e=','  trials++;const Edit&e=')
  a=replace(a,'  Move m;','  nontrivial++;Move m;')
  a=replace(a,'  double extra=','  whole++;double extra=')
  a=replace(a,'  int buf[505]','  passes++;int buf[505]')
  a=replace(a,'  copy(buf+l','  ok++;double saved=s.F();copy(buf+l')
  a=replace(a,'  if(!w.total)offerBest(s);','''  ll g,e0;fullGEi(s.p,g,e0);if(g!=s.Gi||e0!=s.Ei||s.cost!=fullCost(s.p))abort();
  int debt=0;
  for(int u=0;u<N;u++){
   if(s.p[s.pos[u]]!=u)abort();
   for(int v:succ[u])if(s.pos[u]>=s.pos[v])abort();
   int d=w.distance(u,s.pos[u]);
   if(d>8)abort();debt+=w.multiplier[u]*d;
  }
  if(w.total!=debt)abort();
  double x0=s.F()-saved;win+=x0>0;objective+=x0/scal;
  if(!w.total)offerBest(s);''')
 z=replace(z,'struct Reply{',a+'\nstruct Reply{')
 z=replace(z,' if(shortlist)initQ(shortlist);',' if(shortlist)initQ(shortlist);\n cascade.init('+(str(mode)if mode is not None else 'atoi(envs("TRIAL","0"))')+');')
 z=replace(z,'    turn(s,w,h,p);return true;', '    cascade.save(s,h,depth);turn(s,w,h,p);return true;')
 z=replace(z,'   if(soft&&frac>=archStart','''   if(soft&&frac>=(cascade.code&512?.46:.08)){
    int count=cascade.code&1024?64:cascade.code&2048?4:16;
    for(int j=0;j<count;j++)if(cascade.apply(s,win,pivotRng,invT,price,pressure)){++accepted;break;}
   }
   if(soft&&frac>=archStart''')
 return z
if __name__=='__main__':
 from crossing import audit
 from cpu import cpumany
 a=rank(kagu(),128);b=rank(corrected(source(),1),128)
 z={'cascade':cascade(a),'cascadeN':cascade(b)}
 if len(sys.argv)>1:
  many({'cascadeAud':audit(replace(cascade(a,check=True),'struct Filter{','static int debt=0;\nstruct Filter{'))})
  cpumany(z)
 else:print({k:len(v)for k,v in z.items()})
