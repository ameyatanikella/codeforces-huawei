from pathlib import Path
from build import build
import sys
d=Path(__file__).parent
s=(d.parent/'915_chain_throughput/reuse.cpp').read_text()
def gate(s,pad):
 s=s.replace(' float rebate[505][505];',' float rebate[505][505],estimate[505][505];')
 s=s.replace('   rebate[u][v]=float(strength*clamp(risk(u,v)-hurdle,0.,limit));','''  {
   rebate[u][v]=float(strength*clamp(risk(u,v)-hurdle,0.,limit));
   unsigned e=junction[u][v];
   estimate[u][v]=(e&524287)*slope-(e>>19)*.000002+rebate[u][v];
  }''')
 s=s.replace('  int z0=0,len=1;', '''  double margin=relief.strength?PAD:0.;
  int z0=0,len=1;'''.replace('PAD',pad))
 s=s.replace('    uint32_t A=one+junction[xj][yk]+junction[xk][yi],Z=two+junction[xk][yk];','''    h.dC=(s.PO[k]-po)*P2-(s.PP[k]-pp)*O2;
    int d=w.before(h);
    if(relief.strength){
     auto &e=relief.estimate;
     double linear=e[xi][yj]+e[xj][yk]+e[xk][yi]-e[xi][yi]-e[xj][yj]-e[xk][yk];
     if(room+linear-h.dC*price*INV_B+pressure*d+margin<=bound)continue;
    }
    uint32_t A=one+junction[xj][yk]+junction[xk][yi],Z=two+junction[xk][yk];''')
 s=s.replace('    h.dC=(s.PO[k]-po)*P2-(s.PP[k]-pp)*O2;\n   // Concavity','   // Concavity').replace('   int d=w.before(h);\n   double bonus=0;', '   double bonus=0;')
 return s
v={'gate':gate(s,'300.*abs(s.invQG-relief.slope*1000)+.00001*scal'),'tight':gate(s,'0.')}
build(v,sys.argv[1:])
for name in ['gate','memo']:
 code=(d/(name+'.cpp')).read_text().replace('static double elapsed(){','static double elapsed(){static unsigned sample=0;return ++sample*.0002;')
 (d/(name+'_fixed.cpp')).write_text(code)
