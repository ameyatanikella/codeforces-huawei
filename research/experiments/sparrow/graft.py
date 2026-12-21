from cirrus import *
from bridge import special
def graft(z):
 z=cirrus(special(z))
 z=z.replace(' double raw=0;\n void init(){\n  mode=', ''' double raw=0;
 ll offered=0,tried=0,hit=0,records=0;
 void init(){
  mode=''')
 z=z.replace('  fprintf(stderr,"cirrus ', '  fprintf(stderr,"graft %lld %lld %lld %lld ",offered,tried,hit,records);\n  fprintf(stderr,"')
 z=z.replace('  int best=0,debt=0,took=0;double high=-coin;', '''  int best=0,debt=0,took=0,pin=0;
  double high=-coin,score=high;
  auto potential=[&](int u,int v){
   if(u==N||v==N)return 0.;
   unsigned e=junction[u][v];
   double regret=res[u]+bid[v]-(e&524287)*.001*s.invQG+(e>>19)*.000002;
   return min((mode&512?1.5:.83)*scal,max(0.,(mode&2048?.58:.91)*regret));
  };''')
 z=z.replace('   double gain=deltaF(s,x,1,price);', '''   double gain=deltaF(s,x,1,price);
   int seam=0;
   double credit=0.;
   for(int i=0;i<q;i++){
    int y=sites[i];
    if(dest[y]==g[y]&&!(mode&32768))continue;
    double d=potential(from[y],alt[dest[y]]);
    if(d>credit)seam=from[y],credit=d;
   }
   if(gain>-coin)credit=0.;
   gain+=credit;''')
 z=z.replace('   if(gain<=high||tide.avoid(s,x,gain))return;', '''   gain-=credit;
   if(gain>-coin)credit=0.;
   if(gain+credit<=high||tide.avoid(s,x,gain))return;''')
 z=z.replace('   best=q;high=gain;debt=w.total+diff;took=patch;', '''   if(credit>0.)offered++;
   best=q;high=gain+credit;score=gain;debt=w.total+diff;took=patch;pin=seam;''')
 z=z.replace('int bound=mode&256?48:mode&512?4:14;', 'int bound=mode&256?48:14;')
 z=z.replace('if(parts>1&&!(mode&1024)){','if(parts>1&&(mode&1024)){')
 z=z.replace('if(!(mode&2048))for(int rep=0;rep<bound;rep++){','for(int rep=0;rep<bound;rep++){')
 z=z.replace('     double rnd=shock[r.next()', '''     if(!(mode&131072))score+=potential(u,v);
     double rnd=shock[r.next()''')
 z=z.replace('   int length=mode&4096?min(lim-1,9):lim-1;', '''   int length=mode&4096?min(lim-1,9):lim-1;
   if(mode&262144)length=min(lim-1,5);''')
 a=z.index('  vector<int> p(ans,ans+N);s.init(p);w.total=debt;w.init(s);')
 y=z.index('  return true;',a)
 z=z[:a]+'''  vector<int> p(ans,ans+N);State partialOrder;partialOrder.init(p);
  auto restore=[&](State&u,int total){
   w.init(u);w.total=total;
   if(total)for(int j=0;j<N;j++)w.prefix[j+1]=w.prefix[j]+w.D[j];
  };
  int old=w.total;restore(partialOrder,debt);
  if(score+coin<=0.){
   tried++;
   Move root;root.type=3;root.a=root.b=root.c=partialOrder.pos[pin]+1;
   prevDepth=layers;
   if(!chainStep(partialOrder,w,root,score+coin,price,pressure,layers)){
    restore(s,old);return false;
   }
   hit++;
  }
  if(mode&65536){
   int sum=0;ll u,v;fullGEi(partialOrder.p,u,v);
   for(int i=0;i<N;i++){
    int x=partialOrder.p[i];sum+=WindowPenalty::distance(x,i)*w.multiplier[x];
    for(int j:succ[x])if(partialOrder.pos[j]<=i)abort();
   }
   if(fullCost(partialOrder.p)!=partialOrder.cost||partialOrder.cost>B||sum!=w.total||u!=partialOrder.Gi||v!=partialOrder.Ei)abort();
  }
  raw+=partialOrder.F()-s.F();s=std::move(partialOrder);tide.record(s);
  if(!w.total){++legit;records+=s.F()>BEST_F;offerBest(s);}
  wins++;changed+=best;partial+=took;
''' +z[y:]
 assert 'tried++' in z and 'll offered' in z and 'potential(u,v)' in z and 'restore(s,old)' in z
 return z
if __name__=='__main__':(b/'graft.cpp').write_text(graft(efficient(hawk())))
