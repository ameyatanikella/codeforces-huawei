from ideas import *
def thin(z=None,keep=False):
 z=z or light(core())
 z=rep(z,' // Try the most recent prefix sets',' // Reorient the walk',' int stamp0=0,mid0=0,late0=0;\n')
 z=rep(z,'   if(mainPass&&shortlist&&frac>=nextMerge','   if(N>=20&&(iters&16383)==0)')
 z=rep(z,'    double tm=elapsed();\n    if(net.n)net.solve','    buildNetEdges();')
 z=rep(z,'    double preBF=BEST_F;','    static Band w;')
 z=rep(z,'    if(net.n&&BEST_F>preBF','   }\n  }\n  State s=')
 z=rep(z,'// A trellis of order ideals','static Trellis net;', '''// Route samples provide the frequencies used to coarsen the final beam.
struct Trellis{
 static constexpr int M=3840;
 int16_t p[M][505];int n=0;
 double next=.283;
 void save(const State&s,double f){
  if(f<next||n>=M)return;
  copy_n(s.p.data(),N,p[n++]);
  next+=(.985-.283)/M;
 }
};
''')
 z=z.replace('mobility>.22*N*N&&M<3*N?.91:.82','mobility>.25*N*N&&M<2*N?.97:.90')
 return z
if __name__=='__main__':build('thin',trial(thin()))
