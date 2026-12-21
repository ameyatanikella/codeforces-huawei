from swift import *
def spliceit(z):
 z=z.replace('static Trellis net;', 'static Trellis net;\n'+(d/'splice.inc').read_text())
 z=z.replace(' auto ans=s.p;', ' auto ans=s.p;')
 z=z.replace('   double cutoff=N>=150', '   double cutoff=N>=150')
 return z
def post(z):
 z=spliceit(z)
 t=z.index(' const vector<int>&out=')
 z=z[:t]+''' if(!BEST.p.empty()&&net.n){
  double mark=elapsed(),old=BEST_F;
  State save=BEST;
  splice.solve(save,rng,atoi(envs("MODE","0")),mark+TL*.25);
  fprintf(stderr,"%.8g %.8g %.8g ",old,BEST_F-old,elapsed()-mark);splice.print();
 }
 '''+z[t:]
 return z
if __name__=='__main__':(b/'splice.cpp').write_text(post(swift(rook())))
