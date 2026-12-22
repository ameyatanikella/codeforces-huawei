"""Instrument a copy of the unmodified Dunlin search, leaving its controls intact."""
from lab import *
def add(z):
 def sub(a,v):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,v)
 h='''struct Trace{
 struct Row{
  long steps=0,accepted=0,visited=0,cached=0,tested=0,charged=0,last=0,retry=0,won=0;
  long available=0,from=0,freeTicks=0,ticks=0,returned=0;
  int call[6]={},tried[6]={},ok[6]={},source[6]={};
  double delta[6]={},turn[6]={},gain=0,earn=0,effort=0,level=0;
  double direct=0,taken=0,high=0,hold=0,weight=0;
 } row[10];
 int phase=0,kind=0,closed=0;
 Row& at(){return row[phase];}
 double point(double a){return exp(a)*100/U;}
 double value,start;
 void mark(State&s,int k){
  auto&r=at();
  double d=s.F()-value;
  r.ok[k]++;r.delta[k]+=d;r.turn[k]+=abs(d);
  if(BEST_F>start){
   r.source[k]++;
   r.gain+=point(BEST_F)-point(start);
  }
 }
 void show(){
  for(int i=0;i<10;i++){
   auto&q=row[i];
   fprintf(stderr,"P %d %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %.7f %.7f %.7f %.7f %.7f %.7f %.7f %.7f %.7f %.7f\\n",i,q.steps,q.accepted,q.visited,q.cached,q.tested,q.charged,q.last,q.retry,q.won,q.available,q.from,q.freeTicks,q.ticks,q.returned,q.gain,q.earn,q.effort,q.level,q.direct,q.taken,q.high,q.hold,q.weight,0.);
   for(int j=0;j<6;j++)fprintf(stderr,"M %d %d %d %d %d %d %.9f %.9f\\n",i,j,q.call[j],q.tried[j],q.ok[j],q.source[j],q.delta[j],q.turn[j]);
  }
 }
} trace;
'''
 sub('static bool retried;',h+'static bool retried;')
 sub(' if(depth==prevDepth)retried=false;', ' ++trace.at().visited;\n if(depth==prevDepth)retried=false;')
 sub('room<=cell.room+.024*scal)return false;','room<=cell.room+.024*scal){++trace.at().cached;return false;}')
 sub('    if(k==a||k==b)continue;', '    if(k==a||k==b)continue;\n    ++trace.at().tested;')
 sub('   double val=room+deltaF(s,h,1,price)+bonus;','   ++trace.at().charged;double val=room+deltaF(s,h,1,price)+bonus;')
 sub('    reply.write(reply.record(s,h,g));','    trace.closed=1+prevDepth-depth;trace.at().last+=trace.closed;\n    reply.write(reply.record(s,h,g));')
 sub('   if(backup.b&&!retried){','   if(backup.b&&!retried){++trace.at().retry;')
 a='   double frac=(t-start)*invDur;fraction=frac;'
 sub(a,a+'''
   trace.phase=clamp(int(frac*10),0,9);
   auto &curRow=trace.at();
   ++curRow.ticks;curRow.freeTicks+=!win.total;
   curRow.level+=1/(scal*invT);curRow.weight+=win.total;
   curRow.taken=trace.point(s.F());curRow.high=trace.point(BEST_F);curRow.hold=price;
   if(!(iters&16383)&&!BEST.p.empty()){
    for(int h=0;h<N-1;h++){curRow.available++;curRow.from+=s.at(s.pos[BEST.p[h]]+1)==BEST.p[h+1];}
   }''')
 sub('  extension=recovery/invT;', '''  ++trace.at().steps;
  auto label=[&](int k){trace.kind=k;++trace.at().call[k];};
  extension=recovery/invT;''')
 for i,fn in enumerate(['heatBath(s,rng','((rng.s&7)?braid(s,rng','fan(s,rng','quick(s,rng','propose(s,rng']):
  old='if(!'+fn
  pos=z.index(old,z.index('  extension=recovery/invT;'))
  z=z[:pos]+'label('+str(i)+');'+z[pos:]
 a='   d+=relief.add(s,m);'
 sub(a,'''   trace.at().tried[trace.kind]++;
   trace.value=s.F();trace.start=BEST_F;
'''+a)
 sub('    if(m.type||fraction<pivot)return;','    if(m.type||fraction<pivot)return;\n    trace.at().call[5]++;')
 sub('     prevDepth=fraction>=origin?layers:0;','''     trace.at().tried[5]++;trace.closed=0;
     bool measure=!(trace.at().tried[5]&63);
     double t0=measure?elapsed():0.;
     prevDepth=fraction>=origin?layers:0;''')
 a='      tide.record(s);++accepted;if(!win.total)offerBest(s);\n     }'
 sub(a,a[:-6]+'''      trace.at().won+=retried;trace.mark(s,5);
      trace.at().returned+=trace.closed>1;
     }
     if(measure)trace.at().effort+=64*(elapsed()-t0);''')
 sub('     accepted++;if(!win.total)offerBest(s);','     accepted++;if(!win.total)offerBest(s);trace.mark(s,trace.kind);')
 a='  if(!win.total&&(d>0||soft||price!=1.0)&&s.cost<=B)offerBest(s);'
 sub(a,a+'\n  if(soft)trace.mark(s,trace.kind);')
 sub('purse.reset();closeWindows();','purse.reset();closeWindows();trace.show();')
 return z
if __name__=='__main__':
 new('observe',add(base()));compile_all('observe')
 trial('pilot','one',0,['base','observe'],tl=2.2)
 report(['pilot'])
