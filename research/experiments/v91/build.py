from pathlib import Path
s=Path('research/sources/former_names/solver_v38_original.cpp').read_text()
a=s.index('static inline double deltaF')
b=s.index('// Track connections that persist')
c=s.index('struct Pivot{')
d=s.index('// A beam over arbitrary')
def reprice(m):
 return m.replace('2e-6','chargeR').replace('2.e-6','chargeR').replace('.000002','chargeR').replace('.002*((e>>19)*.001)','chargeR*(e>>19)')
s=s[:a]+'static double chargeR=2.e-6;\n'+reprice(s[a:b])+s[b:c]+reprice(s[c:d])+s[d:]
s=s.replace(' double nextMerge=.625;', ''' double ratio=atof(envs("RATIO",".16")),balance=atof(envs("BAL",".06"));
 double oldRisk=s.E*.002,oldBill=s.cost*INV_B,drift=0;
 double nextMerge=.625;''')
s=s.replace('   if(soft){\n    double u=frac/stopsoft;', '''   if(soft&&!(iters&8191)){
    double risk=s.E*.002,bill=s.cost*INV_B;
    // Positive divergence means risk rose relative to the context bill.
    double diff=(risk-oldRisk)-(bill-oldBill);
    drift+=.125*(clamp(diff/(.004+scale),-1.,1.)-drift);
    oldRisk+=.08*(risk-oldRisk);oldBill+=.08*(bill-oldBill);
    chargeR=2.e-6*(1+ratio*min(1.,price-1)+balance*drift*clamp((.92-frac)*4.,0.,1.));
   }
   if(soft){
    double u=frac/stopsoft;''')
s=s.replace(' closeWindows();\n offerBest(s);',' chargeR=2.e-6;\n closeWindows();\n offerBest(s);')
Path('research/sources/former_names/solver_v91.cpp').write_text(s)
