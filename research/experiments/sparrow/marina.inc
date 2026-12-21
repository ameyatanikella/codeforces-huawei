// Learn from actual repair attempts. A move earns one success only
// when its accepted continuation removed this particular bad link.
// Changes in the discount occur at snapshots, outside all repairs.
struct Marina {
 struct Cell {
  unsigned short tries=0,wins=0;
  void fade(){tries>>=1;wins>>=1;}
 };
 Cell mem[505][505];
 int mode=0;
 double rate=.24,scale=.44,prior=6;
 unsigned long long tries=0,wins=0;
 Cell& edge(int u,int v){
  return mirrored&&!(mode&128)?mem[v][u]:mem[u][v];
 }
 Cell* open(int u,int v,int depth){
  if((mode&256)&&depth!=prevDepth)return nullptr;
  if((mode&512)&&depth==prevDepth)return nullptr;
  Cell& c=edge(u,v);
  if(c.tries>=60000)c.fade();
  ++c.tries;++tries;return &c;
 }
 void done(Cell* c,const State&s,int u,int v){
  if(c&&s.at(s.pos[u]+1)!=v){++c->wins;++wins;}
 }
 void begin(){
  rate=(wins+1.)/(tries+4.);
  scale=mode&4?.22:mode&8?.74:.44;
  prior=mode&16?1:mode&32?27:6;
 }
 double weight(int i,int j){
  Cell& c=edge(i,j);
  if(!c.tries)return 1.;
  double diff=(c.wins-c.tries*rate)/((c.tries+prior)*max(.05,rate));
  if(mode&1024)diff=-c.tries/(c.tries+prior);
  if(mode&64)c.fade();
  double shift=clamp(diff,-1.,1.)*scale;
  return 1.+(mode&2?-shift:mode&1?shift:0.);
 }
} marina;
