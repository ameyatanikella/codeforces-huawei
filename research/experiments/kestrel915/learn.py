from adapt import *
def learn(z):
 # Keep oriented, decaying repair statistics as an adjustment to the
 # estimated slack for each pair. Store only feedback, never validity.
 z=change(z,'static bool retried;', '''struct Returns{
 struct Record{int last;float value;};
 Record a[505][505]{};
 Record&get(int u,int v){return mirrored?a[v][u]:a[u][v];}
 double estimate(int u,int v){
  auto t=get(u,v);
  return tide.at-t.last<4096?t.value:0.;
 }
 void train(int u,int v,bool success){
  auto&t=get(u,v);
  t.value=clamp(.72*estimate(u,v)+(success?.10:-.045),-.14,.16);
  t.last=tide.at;
 }
} returns0;
static bool retried;''')
 z=change(z,'  int u=s.p[g-1],v=s.p[g];int limit=', '''  int u=s.p[g-1],v=s.p[g];int limit=''')
 z=change(z,'    double opt=max({weak(xi,yj),weak(xj,yk),weak(xk,yi)});\n    gain+=min(ceiling,weightR*opt);','''    double a0=weak(xi,yj),b0=weak(xj,yk),c0=weak(xk,yi);
    double opt=max({a0,b0,c0});
    double rec=opt==a0?returns0.estimate(xi,yj):opt==b0?returns0.estimate(xj,yk):returns0.estimate(xk,yi);
    gain+=min(ceiling,weightR*opt+scal*rec);''')
 z=change(z,'    reply.write(reply.record(s,h,g));','    returns0.train(u,v,true);reply.write(reply.record(s,h,g));')
 z=z.replace('{reply.write(way);return true;}','{returns0.train(u,v,true);reply.write(way);return true;}')
 return change(z,'\n }\n Move inv;inv.a=m.a;', '\n  returns0.train(u,v,false);\n }\n Move inv;inv.a=m.a;')
def clean(z):
 # Avoid spending the last iterations undoing productive arcs after a stall.
 z=change(z,' double nextMerge=.625;', ''' double nextMerge=.625;
 double epoch=.55,lastPeak=-1e10,discount=1.,delta=0.;
 int stuck=0;''')
 z=change(z,'   if(soft&&frac>=adjustAt){','''   if(soft&&frac>=epoch&&!BEST.p.empty()){
    epoch=frac+.027;
    if(BEST_F>lastPeak+1.e-8)stuck=0;
    else ++stuck;
    lastPeak=BEST_F;
    // Measure the lost score in current temperature units.
    double drift0=max(0.,(BEST_F-s.F()+pressure*win.total)*invT);
    delta+=.4*(min(drift0/N,1.)-delta);
    if(stuck>=2&&drift0>max(4.,N*.031)){
     s=BEST;win.total=0;win.init(s);high=-1.e20;
     stuck=0;
    }
    discount=clamp(1.14-1.3*delta,.60,1.);
   }
   if(soft&&frac>=adjustAt){''')
 return change(z,'live*ema+(1-live)*rate/(target+1e-6)','(live*ema+(1-live)*rate/(target+1e-6))/discount')
if __name__=='__main__':
 for name in sys.argv[1:]:
  method,_,label=name.partition(':')
  z=base()
  for k in method.split('_'):z=globals()[k](z)
  build(label or method,z,bool(label))
