from goshawk import *
def island(z):
 z=z.replace('static bool validOrder(const vector<int>&p){','static bool validOrder(const vector<int>&p,int radius=0){')
 z=z.replace('if(pos[u]<lo[u]||pos[u]>hi[u])return false;', 'if(pos[u]<lo[u]-radius||pos[u]>hi[u]+radius)return false;')
 z=z.replace(' void solve(State&s,double stop,int offset=0,double price=1.){',''' void solve(State&s,double stop,int offset=0,double price=1.,int16_t (*input)[505]=nullptr,int amount=0){
  int16_t (*p)[505]=input?input:this->p;
  int n=input?amount:this->n;''')
 z=z.replace('solve(s,stop,offset,price==1.?1.5:2.5);','solve(s,stop,offset,price==1.?1.5:2.5,input,amount);')
 z=z.replace('static Trellis net;', 'static Trellis net;\n'+(d/'island.inc').read_text())
 z=z.replace(' const double curve=0.11,',' island.init();RNG subStream(rng.s^82137933123ULL);\n const double curve=0.11,')
 z=z.replace('   if(mainPass&&shortlist&&frac>=nextMerge','''   if(soft&&frac>=island.next&&frac<.957&&net.n&&!BEST.p.empty()){
    double lastBest=BEST_F;
    island.run(s,subStream,frac,deadline);
    if(BEST_F>lastBest+1e-12&&BEST_F-s.F()+pressure*win.total>(price-1)*(BEST.cost-s.cost)*INV_B){
     s=BEST;win.total=0;win.init(s);
    }
   }
   if(!(island.mode&4194304)&&mainPass&&shortlist&&frac>=nextMerge''')
 z=z.replace(' purse.reset();closeWindows();',' island.show();purse.reset();closeWindows();')
 assert 'island.run' in z and 'island.init()' in z and 'input?amount:' in z and 'input,amount);' in z
 return z
if __name__=='__main__':(b/'island.cpp').write_text(island(goshawk()))
