from goshawk import *
from osprey import osprey
def grit(z):
 z=z.replace('struct Trellis{','''struct Audit{
 int config=0,merge=0,records=0;
 double mid=0,at=0,spent=0,y0=0,y1=0,y2=0,y3=0,y4=0,y5=0,start=0;
 void init(){config=atoi(envs("MODE","0"));}
 double value(){return 100*exp(BEST_F)/U;}
 void report(){
  fprintf(stderr,"grit %.6f %.6f %d %d %.6f %.6f %.6f %.6f %.6f %.6f %.6f\\n",
  start,spent,merge,records,mid,y1-y0,y2-y1,y3-y2,y4-y3,value()-y4,value());
 }
} audit;
struct Trellis{''')
 z=z.replace(' double nextMerge=.625;', ''' int q=audit.config;
 double nextMerge=(q&1)?1.1:q&2?.38:q&4?.78:.625;''')
 z=z.replace('    nextMerge+=.085;', '    nextMerge+=q&8?.034:q&16?.177:.085;')
 z=z.replace('    net.solve(b,deadline,max(0,net.n-960));','''    double t0=elapsed(),before=audit.value();
    net.solve(b,deadline,max(0,net.n-(q&32?380:q&64?1950:960)));
    ++audit.merge;audit.spent+=elapsed()-t0;audit.mid+=audit.value()-before;
    audit.records+=audit.value()>before+1e-8;''')
 z=z.replace('if(BEST_F>f+1e-12&&BEST_F-s.F()', 'if(!(q&128)&&((q&256)||BEST_F>f+1e-12)&&BEST_F-s.F()')
 z=z.replace('   anneal(cur,rng,TL*(N<50?.962:cutoff),.7);', '''   audit.start=elapsed();
   audit.init();int cfg=audit.config;
   if(cfg&512)cutoff=.967;
   if(cfg&1024)cutoff=.931;
   if(cfg&2048)cutoff=.868;
   if(cfg&4096)cutoff=.71;
   if(cfg&8192)cutoff=mobility>.4*N*N?.957:.901;
   anneal(cur,rng,TL*(N<50?.962:cutoff),.7);
   audit.y0=audit.value();''')
 z=z.replace('    if(net.n)net.solve(cur,min(TL*.945,tm+TL*0.05));','''    if(net.n&&!(cfg&16384))net.solve(cur,min(TL*(cfg&512?.978:.945),tm+TL*(cfg&32768?.095:0.05)));
    audit.y1=audit.value();''')
 z=z.replace('    w.apply(cur,rng,TL*.98);', '''    if(cfg&65536)w.width=94;
    if(cfg&131072)w.width=620;
    if(cfg&262144)w.span=47;
    if(cfg&524288)w.chance=.22;
    if(!(cfg&1048576))w.apply(cur,rng,TL*(cfg&2097152?.963:.98));
    audit.y2=audit.value();''')
 z=z.replace('  polish(s,TL*0.994);','  audit.y3=audit.value();polish(s,TL*0.994);audit.y4=audit.value();')
 z=z.replace(' const vector<int>&out=',' audit.report();\n const vector<int>&out=')
 assert 'audit.y0=' in z and 'audit.y1=' in z and 'audit.y2=' in z and 'audit.report' in z
 return z
if __name__=='__main__':
 (b/'grit.cpp').write_text(grit(goshawk()))
 (b/'grit2.cpp').write_text(grit(osprey()))
