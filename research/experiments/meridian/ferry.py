from release7 import *
def virtual(z):
 z=replace(z,' if(cell.when&&cell.key==index',' if(m.type!=3&&cell.when&&cell.key==index')
 z=replace(z,' oldKey[depth]={s.cost,s.Gi,s.Ei};',' if(m.type!=3)oldKey[depth]={s.cost,s.Gi,s.Ei};')
 z=replace(z,' int v=w.delta(s,m,old,no);\n if(v==w.forbidden)return false;\n turn(s,w,m,v);room-=v*pressure;',''' int v=0;
 if(m.type!=3){
  v=w.delta(s,m,old,no);
  if(v==w.forbidden)return false;
  turn(s,w,m,v);room-=v*pressure;
 }''')
 z=replace(z,' int cuts[3]={m.a,m.a+m.c+1-m.b,m.c+1};',''' int cuts[3]={m.a,m.a+m.c+1-m.b,m.c+1};
 if(m.type==3)cuts[0]=m.j,cuts[1]=cuts[2]=-1;''')
 z=replace(z,' Move inv;inv.a=m.a;', ' if(m.type==3)return false;\n Move inv;inv.a=m.a;')
 return z
def ferry(z,m=None,check=False):
 z=virtual(z)
 a=(D/'ferry.inc').read_text()
 if check:
  a=replace(a,' int code=0;',r''' long calls=0,open=0,installed=0,passed=0,won=0;
 ~Ferry(){if(calls)fprintf(stderr,"ferry %ld %ld %ld %ld %ld\n",calls,open,installed,passed,won);}
 int code=0;''')
  a=replace(a,'  bool flip=', '  ++calls;bool flip=')
  a=replace(a,'  int temp[505]', '  ++open;int temp[505]')
  a=replace(a,'  if(best<=0){','''  ++installed;
  int debt=0;
  for(int k=0;k<N;k++){
   int x=s.p[k];if(s.pos[x]!=k||w.distance(x,k)>8)abort();
   debt+=w.multiplier[x]*w.distance(x,k);
   for(int y:succ[x])if(s.pos[y]<=k)abort();
  }
  ll gr,er;fullGEi(s.p,gr,er);
  if(s.cost!=fullCost(s.p)||s.Gi!=gr||s.Ei!=er||w.total!=debt)abort();
  if(best<=0){''')
  a=replace(a,'  tide.record(s);','  ++passed;won+=s.F()>old.F();tide.record(s);')
 z=replace(z,'struct Survival{',a+'\nstruct Survival{')
 if m is None:z=replace(z,' propagateWindows();',' ferry.code=atoi(envs("TRIAL","0"));propagateWindows();')
 else:z=replace(z,' int code=0;',f' static constexpr int code={m};')
 z=replace(z,'    if(!m.type&&int(rng.s>>50&15)<liftR&&lift(', '''    if(!m.type&&!(ferry.code&32)&&int(rng.s>>38&15)<(ferry.code&64?16:5)&&ferry.place(s,win,m,coin,price,pressure)){
     ++accepted;continue;
    }
    if(!m.type&&int(rng.s>>50&15)<liftR&&lift(''')
 z=replace(z,'pressure)&&precedenceBlock(s,m)){\n     prevDepth=', '''pressure)){
     if(!precedenceBlock(s,m)){
      if((ferry.code&16)&&int(rng.s>>38&15)<(ferry.code&64?16:3))
       accepted+=ferry.place(s,win,m,coin,price,pressure);
      return;
     }
     prevDepth=''')
 return z
if __name__=='__main__':
 from crossing import audit
 from cpu import cpu
 z=ferry(route())
 n=ferry(route(True))
 a=audit(replace(ferry(route(),check=True),'struct Filter{','static int debt=0;\nstruct Filter{'))
 if 'build'in sys.argv:many({'cpu_ferry':cpu(z),'cpu_ferryN':cpu(n),'ferryAud':a})
 else:print(len(z),len(n))
