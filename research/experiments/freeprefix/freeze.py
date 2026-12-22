from pathlib import Path
import re
D=Path(__file__).parent
s=Path('research/sources/former_names/solver_finitecredit.cpp').read_text()
def drop(a,b,token=''):
 global s
 i=s.index(a);j=s.index(b,i)
 s=s[:i]+token+s[j:]
drop('static int maxBlock,extendC;', 'static int invK,','static double shock[65536];\n')
drop('struct Flow{','// An improvement deposits credit.')
s=s.replace('therm=1.18;baseNoise=1;lenG=7;keepG=5;', '').replace('maxBlock=4;extendC=6;','')
drop(' int cells=clamp(', ' for(int i=0;i<cells;i++)', ''' constexpr int cells=64;
 double balance[cells],leak=.014;
''')
s=s.replace('unit*atof(envs("CAP","1.6"))','unit*1.6')
drop(' bool share=getenv',' int arcs=0;',''' timeoutR=17;caution=.6;
''')
s=s.replace('atof(envs("PRICE",".71"))','.71')
drop('  if(restart&&balance', '  double credit=balance')
s=s.replace('  if(local){id=s.p[m.a]%cells;credit=balance[id];}\n','').replace('rate*max(.32*unit,3.8*scale)','1.45*max(.32*unit,3.8*scale)').replace('  if(share){','  {')
s=s.replace(' int steps=0,success=0;','').replace(';steps++;',';').replace('  success++;','')
drop(' fprintf(stderr,"passes','\n}')
s=s.replace('   net.save(s,fraction);','   net.save(s,fraction);')
s=s.replace('    static Band w;', '''    for(double&z:shock)z=-log(-log((rng.range(1048576)+.5)/1048576.));
    static Band w;''')
dp=(D/'window28.inc').read_text()
s=s.replace('int main(){',dp+'int main(){')
s=s.replace('  if(cur.cost>B){\n   frontierSearch', '  else exactWindowDP(cur,min(TL*.25,elapsed()+.45));\n  if(cur.cost>B){\n   frontierSearch')
s=s.replace(' for(int i=0;i<cells;i++)balance[i]=unit*.18;', ' for(int i=0;i<cells;i++)balance[i]=unit*.18;')
s=s.replace(' // The widening gate',' // The widening gate')
s=s.replace('    int keep=4096;', '    int keep=4096;')
assert 'else exactWindowDP' in s and 'anneal(' not in s and 'if(share)' not in s
Path('research/sources/former_names/solver_reservoir.cpp').write_text(s)
