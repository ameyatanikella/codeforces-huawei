from pathlib import Path
import sys
d=Path(__file__).parent
b=Path('bin/sparrow')
s=(d/'base.cpp').read_text()
def probe(s,code,hook):
 s=s.replace('int main(){',code+'\nint main(){')
 s=s.replace(' offerBest(cur);\n bool exact=', ''' if(const char *fn=getenv("START")){
  FILE *fp=fopen(fn,"r");if(!fp)abort();
  auto p=cur.p;
  for(int &x:p){if(fscanf(fp,"%d",&x)!=1)abort();--x;}
  fclose(fp);if(!validOrder(p)||fullCost(p)>B)abort();
  cur.init(p);offerBest(cur);
  edgePrices(cur.invQG);alternatives(cur);makeCandidates();initQ(13);prepareIncoming();
  for(double &x:shock){double u=(rng.range(1048576)+.5)/1048576.;x=-log(-log(u));}
  for(int i=0;i<4096;i++)coins[i]=-log((i+.5)/4096.);
  '''+hook+'''
  for(int v:BEST.p)printf("%d ",v+1);
  return 0;
 }
 offerBest(cur);
 bool exact=''')
 return s
if __name__=='__main__':
 (b/'worm.cpp').write_text(probe(s,(d/'worm.inc').read_text(),'static GapWalk z;z.run(cur,rng,elapsed()+TL);'))
