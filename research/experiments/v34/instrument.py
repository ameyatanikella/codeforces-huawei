"""Additional assertions for position, prefix, risk and interrupted-mark restoration."""
from pathlib import Path
s=Path('release.cpp').read_text()
def edit(x,y):
 global s
 assert s.count(x)==1,x
 s=s.replace(x,y)
edit('static State BEST;', '''
#include <cassert>
static vector<uint32_t> originRisk;
static int episodes,walks,records,paused,checks;
static void verifyState(const State&z,bool exact){
 if(z.p.empty())return;
 ++checks;assert(z.cost==fullCost(z.p));
 ll g=0,e=0;for(int i=0;i<N;i++){
  int x=z.p[i];
  assert(z.pos[x]==i);
  assert(z.PO[i]+O[x]==z.PO[i+1]&&z.PP[i]+PIN[x]==z.PP[i+1]);
  if(i){int y=z.p[i-1];uint32_t o=originRisk[y*N+x];g+=o&131071;e+=o>>17;
   if(!exact)e+=aug[y][x];}
 }
 assert(z.Gi==g&&z.Ei==e);
 assert(abs(z.G-.001*g)<1.e-9&&abs(z.E-.001*e)<1.e-9);
 if(exact)assert(validOrder(z.p)&&z.cost<=B);
}
static State BEST;''')
edit('  BEST=s;BEST.Ei-=marked;BEST.syncGE();','''  BEST=s;BEST.Ei-=marked;BEST.syncGE();
  if(debt)records++;
  verifyState(BEST,true);assert(fabs(BEST.F()-BEST_F)<1.e-10);''')
edit('  z.Ei+=breakage(z);z.syncGE();','''  z.Ei+=breakage(z);z.syncGE();verifyState(z,false);
  episodes+=add;
  if(!add){
   assert(debt==0&&SR==originRisk);
   for(int x=0;x<N;++x)for(int y=0;y<N;y++){
    assert(!aug[x][y]);assert(junction[x][y]==((sr(x,y)&131071)+((sr(x,y)>>17)<<19)));
   }
  }''')
edit('    Stamp here{','''    if(debt)walks++;
    if((iters&4095)==0)verifyState(s,false);
    if(debt&&frac>.71&&getenv("CHECK_EARLY")){++paused;break;}
    Stamp here{''')
edit(' int M=(int)readInt();',' originRisk=SR;\n int M=(int)readInt();')
edit(' const vector<int>&out=BEST.p.empty()?cur.p:BEST.p;', ''' assert(!debt&&SR==originRisk);verifyState(BEST,true);
 const vector<int>&out=BEST.p.empty()?cur.p:BEST.p;
 assert(validOrder(out)&&fullCost(out)<=B);
 fprintf(stderr,"checks %d %d %d %d %d\\n",episodes,walks,records,paused,checks);''')
edit(' const int everyM=131072;',' const int everyM=getenv("CHECK_OFTEN")?4096:131072;')
Path('traced.cpp').write_text(s)
