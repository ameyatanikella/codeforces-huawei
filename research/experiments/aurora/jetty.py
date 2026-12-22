"""Condition the repair price on the edge under consideration. The
two alternatives for each endpoint give the exact exclusion correction
for each half-step with a fixed set of opposing prices."""
from pathlib import Path
s=Path('research/sources/former_names/solver_tempo.cpp').read_text()
def change(a,b):
 global s
 assert s.count(a)==1,a
 s=s.replace(a,b)
a=s.index('static void alternatives(')
b=s.index('static void makeCandidates()',a)
s=s[:a]+'''struct Fallback{
 int top;
 double price,gap;
 double omit(int j)const{return price-(j==top?gap:0.);}
};
static Fallback rowAlt[505],colAlt[505];
static double market(int u,int v){
 return rowAlt[u].omit(v)+colAlt[v].omit(u);
}
static void alternatives(const State&s){
 for(int pass=0;pass<2;++pass){
  for(int i=0;i<N;++i){
   double best=-1e6,second=best;
   int arg=-1;
   for(int j=0;j<N;++j){
    double q=pass?weight[j][i]-res[j]:weight[i][j]-bid[j];
    if(q>best)second=best,best=q,arg=j;
    else second=max(second,q);
   }
   double &x=pass?bid[i]:res[i];
   auto& f=pass?colAlt[i]:rowAlt[i];
   if(best<-10){f={-1,x,0.};continue;}
   f={arg,(x+best)*.5,second<-10?(best-x)*.5:(best-second)*.5};
   x=f.omit(s.at(s.pos[i]+(pass?-1:1)));
  }
 }
}
'''+s[b:]
change(' if(heat>.5&&N>=50)edgePrices(1.0/max(1.0,Qsum+s.G));',''' if(heat>.5&&N>=50)edgePrices(1.0/max(1.0,Qsum+s.G));
 for(int i=0;i<N;++i)rowAlt[i]={-1,res[i],0.},colAlt[i]={-1,bid[i],0.};''')
change('-.002*((e>>19)*.001)-res[x]-bid[y];','-.002*((e>>19)*.001)-market(x,y);')
change('     double q=res[x]+bid[y];','     double q=market(x,y);')
change('return res[x]+bid[y]-(e&524287)', 'return market(x,y)-(e&524287)')
Path('bin/stride/jetty.cpp').write_text(s)
# Isolate the attachment's beam adjustment on the same pricing rules.
t=Path('research/sources/former_names/solver_tempo.cpp').read_text()
pos='    if(nn==degree&&rank[nn-1]>=z)continue;'
assert t.count(pos)==1
u=t.replace(pos,'''    z-=.5*clamp(double((pp[j]-pp[k])*job[j].o-(po[j]-po[k])*job[j].p)*INV_B,-2.*unit,4.*unit);
'''+pos)
Path('bin/stride/keel.cpp').write_text(u)
