from pathlib import Path
import sys
s=Path('research/sources/former_names/solver_undertow.cpp').read_text()
s=s.replace('static bool retried;', '''// Route signatures steer the walk away from short cycles. Equal
// triples need not identify the same permutation, so the filter is only
// used inside annealing and never overrides an incumbent improvement.
static int vetoMode=atoi(envs("MODE","1"));
struct Visited{
 struct Entry{unsigned key;int time;};
 Entry mem[8192];
 int seq=0,span=0;
 bool repeat(State&s,const Move&m){
  if(!span)return false;
  ll c=s.cost+m.dC,g=s.Gi+m.dGi,e=s.Ei+m.dEi;
  uint64_t h=(uint64_t(c)*1812433253u+g*1000003u+e)*0x9e3779b97f4a7c15ULL;
  auto &p=mem[h>>51];
  unsigned k=unsigned(h>>19);
  if(p.key==k&&p.time&&seq-p.time<span&&logq(g*.001)-c*INV_B-e*.000002<=BEST_F)return true;
  p={k,++seq};return false;
 }
} visited;
static bool retried;''')
s=s.replace('    if(!precedenceBlock(s,h))continue;', '    if(!precedenceBlock(s,h)||visited.repeat(s,h))continue;')
s=s.replace('   if(!m.type)turn(s,win,m,diff);', '''   if(visited.repeat(s,m)){
    if(vetoMode==3)rescue(pressure*diff);
    continue;
   }
   if(!m.type)turn(s,win,m,diff);''')
s=s.replace('   if(soft){\n    double u=frac/stopsoft;', '''   if(soft){
    visited.span=!altered&&frac>.24&&frac<.975?(vetoMode==1?12:vetoMode==2?384:72):0;
    double u=frac/stopsoft;''')
if len(sys.argv)>1:
 name=sys.argv[1];s=s.replace('static int vetoMode=atoi(envs("MODE","1"));','static constexpr int vetoMode='+sys.argv[2]+';')
else:name='veto'
Path('bin/crest914/'+name+'.cpp').write_text(s)
