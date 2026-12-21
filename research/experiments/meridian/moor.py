from compass import *
def moor(z,mode=None,check=False):
 a=(D/'moor.inc').read_text()
 z=replace(z,' if(cell.when&&cell.key==index', ' if(m.type!=3&&cell.when&&cell.key==index')
 z=replace(z,' oldKey[depth]={s.cost,s.Gi,s.Ei};', ' if(m.type!=3)oldKey[depth]={s.cost,s.Gi,s.Ei};')
 z=replace(z,' int v=w.delta(s,m,old,no);\n if(v==w.forbidden)return false;\n turn(s,w,m,v);room-=v*pressure;', ''' int v=0;
 if(m.type!=3){
  v=w.delta(s,m,old,no);
  if(v==w.forbidden)return false;
  turn(s,w,m,v);room-=v*pressure;
 }''')
 z=replace(z,' int cuts[3]={m.a,m.a+m.c+1-m.b,m.c+1};',''' int cuts[3]={m.a,m.a+m.c+1-m.b,m.c+1};
 if(m.type==3)cuts[0]=m.j,cuts[1]=cuts[2]=-1;''')
 z=replace(z,' Move inv;inv.a=m.a;',' if(m.type==3)return false;\n Move inv;inv.a=m.a;')
 if check:
  a=replace(a,' int code=0;',r''' long calls=0,trials=0,open=0,ok=0,improved=0;
 ~Moor(){if(calls)fprintf(stderr,"moor %ld %ld %ld %ld %ld\n",calls,trials,open,ok,improved);}
 int code=0;''')
  a=replace(a,'  int u=(BADN','  ++calls;int u=(BADN')
  a=replace(a,'   if(over||s.cost+d.dC>B)return;','''   if(++trials%481==1){
    auto q=s.p;copy(p+l,p+r+1,q.begin()+l);
    ll g,e;fullGEi(q,g,e);
    if(g!=s.Gi+d.dGi||e!=s.Ei+d.dEi||s.cost+d.dC!=fullCost(q))abort();
    int z=0,over0=0;int where[505];
    for(int k=0;k<N;k++){
     int t=q[k],amt=w.distance(t,k);z+=w.multiplier[t]*amt;
     over0+=amt>8;where[t]=k;
    }
    if(over0!=over||z!=w.total+charge||where[u]+1!=where[v])abort();
    for(int t=0;t<N;t++)for(int child:succ[t])if(where[t]>=where[child])abort();
   }
   if(over||s.cost+d.dC>B)return;''')
  a=replace(a,'  State saved=s;', '  ++open;State saved=s;')
  a=replace(a,'  tide.record(s);','  ++ok;improved+=saved.F()<s.F();tide.record(s);')
 z=replace(z,'struct Survival{',a+'\nstruct Survival{')
 z=replace(z,' if(shortlist)initQ(shortlist);',' if(shortlist)initQ(shortlist);\n moor.code='+(str(mode)if mode is not None else 'atoi(envs("TRIAL","0"))')+';')
 z=replace(z,'   if(soft&&frac>=archStart', '''   if(soft&&frac>=(moor.code&256?.52:.08)&&frac<.976&&!(iters&(moor.code&64?255:moor.code&128?4095:1023))){
    extension=recovery/invT;
    accepted+=moor.place(s,win,pivotRng,invT,price,pressure);
   }
   if(soft&&frac>=archStart''')
 return z
if __name__=='__main__':
 from crossing import audit
 z={'moor':moor(baseline()),'moorN':moor(rank(corrected(source(),1),128))}
 if len(sys.argv)>1:
  many({'moorAud':audit(replace(moor(baseline(),check=True),'struct Filter{','static int debt=0;\nstruct Filter{'))})
  cpumany(z)
 else:print({k:len(v)for k,v in z.items()})
