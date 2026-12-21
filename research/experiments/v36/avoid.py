add('static bool chainStep', '''struct Memory {
 int tick=1,age=atoi(envs("AGE","512")),on=0,hits=0,entered=0,leak=atoi(envs("LEAK","7"));
 int stay[32768]={};uint64_t ids[32768]={};
 bool take(ll c,ll g,ll e){
  if(!on)return true;
  uint64_t k=c*0x9e3779b97f4a7c15ull+g*0x7016dab5ac264831ull+e*0x6c62272e07bb0143ull;
  int v=k>>49;
  ++entered;
  if(k==ids[v]&&tick-stay[v]<age&&int(((uint64_t(entered)*0x877413419c11423full)>>58))>=leak){
   hits++;return false;
  }
  ids[v]=k;stay[v]=tick++;return true;
 }
 bool take(const State&s,const Move&m){
  return take(s.cost+m.dC,s.Gi+m.dGi,s.Ei+m.dEi);
 }
};
static Memory mem;''')
rep('   if(gain>0){\n    if(!precedenceBlock(s,h))continue;', '   if(gain>0){\n    if(!precedenceBlock(s,h)||!mem.take(s,h))continue;')
rep('  accepted++;\n  if(!win.total','  accepted++;\n  if(!win.total')
rep('   applyMove(s,m);\n   win.update(s,m,diff);','   if(!mem.take(s,m))continue;\n   applyMove(s,m);\n   win.update(s,m,diff);')
rep('   if(!feasibleMove(s,m))continue;\n   applyMove(s,m);','   if(!feasibleMove(s,m)||!mem.take(s,m))continue;\n   applyMove(s,m);')
rep(' double fraction=0;', ' const double from=atof(envs("FROM",".50")),to=atof(envs("TO",".951")),pen=atof(envs("PEN","0"));double fraction=0;')
rep('   if(t>deadline)break;\n   double frac=(t-start)*invDur;fraction=frac;','   if(t>deadline)break;\n   double frac=(t-start)*invDur;fraction=frac;mem.on=frac>=from&&frac<to&&shortlist;')
rep('    double rate=(accepted-last)/8192.0;','    double rate=(accepted-last+pen*mem.hits)/8192.0;mem.hits=0;')
rep('    double ratio=changes/(goal+.02);','    double ratio=(changes+pen*max(0.,rate*8192-(accepted-last)))/(goal+.02);')
rep(' BADN=0;\n}', ' fprintf(stderr,"VIS %d %d %ld\\n",mem.tick-1,mem.entered,accepted);BADN=0;\n}')
