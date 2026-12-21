from aim import *
from build import probe

def zipper(z):
 z=z.replace('static void anneal(', (d/'zipper.inc').read_text()+'\nstatic void anneal(')
 z=z.replace(' const double curve=0.11,', ''' zipper.init();
 int zm=zipper.mode;
 double due=zm&2048?.79:zm&4096?.39:.56;
 RNG zr(rng.s+99005517);
 const double curve=0.11,''')
 z=z.replace('   if(mainPass&&shortlist&&frac>=nextMerge', '''   if(mainPass&&shortlist&&net.n&&frac>=due&&frac<.975&&!BEST.p.empty()&&!(zm&65536)){
    due+=zm&8192?.004:zm&16384?.055:.015;
    double till=min(deadline,t+.0017);int count=zm&131072?3:1;
    for(int z=0;z<count&&elapsed()<till;z++){
     int at=zr.range(net.n);
     if(zm&262144)at=net.n-1-zr.range(min(net.n,190));
     if(zm&524288)at=net.n-1-zr.range(min(net.n,710));
     State mix=BEST;
     bool up=zipper.solve(mix,(zm&1048576)?s.p.data():nullptr,zr,zipper.width(),till);
     if(up&&!(zm&2097152)&&mix.F()-s.F()+pressure*win.total>(price-1)*(mix.cost-s.cost)*INV_B){
      s=mix;zipper.replaced++;
      if(soft){win.total=0;win.init(s);}
     }
    }
   }
   if(mainPass&&shortlist&&frac>=nextMerge'''.replace('zipper.solve(mix,(zm&1048576)?s.p.data():nullptr,zr,zipper.width(),till)','(zm&1048576)?zipper.solve(mix,s.p.data(),zr,zipper.width(),till):zipper.solve(mix,net.p[at],zr,zipper.width(),till)'))
 z=z.replace('    State b=BEST;\n    double f=BEST_F;', '    State b=BEST;\n    double f=BEST_F;')
 z=z.replace('    buildNetEdges();', '''    if((zipper.mode&4194304)&&net.n){
     cur=BEST;
     double end=min(TL*.974,elapsed()+TL*(zipper.mode&8388608?.057:.020));
     while(elapsed()<end){
      int at=rng.range(net.n);
      zipper.solve(cur,net.p[at],rng,zipper.width(),end);
     }
    }
    buildNetEdges();''')
 z=z.replace(' const vector<int>&out=', ' zipper.show();\n const vector<int>&out=')
 assert 'double due=zm' in z and 'zipper.replaced++' in z and 'zipper.show()'in z and 'int at=rng.range(net.n)' in z
 return z

def bank(z):
 code=(d/'zipper.inc').read_text()
 return probe(z,code,'''zipper.init();int mode=zipper.mode;
  auto file=fopen(getenv("PARENTS"),"r");if(!file)abort();
  int count;if(fscanf(file,"%d",&count)!=1)abort();
  vector<vector<int>> parents(count,vector<int>(N));
  for(auto&v:parents){
   for(int&i:v){if(fscanf(file,"%d",&i)!=1)abort();--i;}
   if(!validOrder(v)||fullCost(v)>B)abort();
  }
  fclose(file);
  double start=elapsed();
  auto original=cur;int wins=0;
  for(int round=0;round<(mode&2048?4:1);round++){
   for(auto&v:parents){
    if(mode&4096)cur=original;
    bool ok=zipper.solve(cur,v.data(),rng,zipper.width(),start+TL);
    wins+=ok;
    if(mode&8192){
     auto a=cur;cur.init(v);
     zipper.solve(cur,a.p.data(),rng,zipper.width(),start+TL);
     cur=BEST;
    }
   }
  }
  fprintf(stderr,"elapsed %.8f %d\\n",elapsed()-start,wins);
  zipper.show();''')
if __name__=='__main__':
 z=direct(linnet(),7)
 (b/'zipper.cpp').write_text(zipper(z))
 (b/'ziptest.cpp').write_text(bank(z))
