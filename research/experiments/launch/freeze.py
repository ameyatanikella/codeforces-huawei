from pathlib import Path
import re,sys
d=Path(__file__).parent
name=sys.argv[1]
s=Path('research/sources/former_names/solver_v38_original.cpp').read_text()
tag='plainboth'
exec((d/'forecast.py').read_text())
s=s[:s.index('struct Dinic{')]+s[s.index('struct State{'):]
s=s[:s.index('static inline double wEdge')]+s[s.index('static double smithRatio'):]
s=s[:s.index('   fprintf(stderr,"seed ')]+s[s.index('   anneal(cur,rng,'):]
s=s.replace('   double cutoff=.82;\n','   double cutoff=.82;\n\n')
s=s.replace('static constexpr int W=64;', 'static constexpr int W=12;')
s=s.replace('int width=atoi(envs("WIDTH","12")),directions=atoi(envs("DIR","2"));','constexpr int width=12,directions=1;')
s=s.replace('int rounds=atoi(envs("ENDS","1"));','constexpr int rounds=1;')
s=s.replace('double price=atof(envs("COST","1.25")),weight=atof(envs("NEXT",".60")),urg=atof(envs("URG",".08"));','constexpr double price=1.25,weight=.6,urg=.08;')
s=s.replace('  double noise=turn<2?0.:.08*r.uni();','  double noise=0.;')
s=s.replace('  double decay=turn<2?1.:.3+r.uni();','  double decay=1.;')
s=s.replace('  double cost=turn==0?1.2:turn==1?2.5:.66+1.16*r.uni();','  double cost=1.2;')
s=s.replace('  double noise=0.;\n  double decay=1.;\n','').replace('     if(noise)key+=noise*r.uni();\n','')
s=s[:s.index('   auto key=[&](int k){return first[k]')]+'''   int side=ix[0]<0?1:ix[1]<0?0:L>N-1-R;
'''+s[s.index('   int j=ix[side]'):]
s=s.replace('vector<int> schedule(RNG&r,int turn)','vector<int> schedule()').replace('twingrow.schedule(grow,j)','twingrow.schedule()')
s=s.replace('   double first[2]={-1.e80,-1.e80},second[2]={-1.e80,-1.e80};','   double first[2]={-1.e80,-1.e80};')
s=s.replace('    if(key>first[t])second[t]=first[t],first[t]=key,ix[t]=i;\n    else second[t]=max(second[t],key);','    if(key>first[t])first[t]=key,ix[t]=i;')
s=s.replace(' constexpr int rounds=1;\n','').replace(' for(int j=0;j<rounds;j++)seeds.push_back',' seeds.push_back')
s=s.replace('constexpr int width=12,directions=1;','constexpr int width=12;').replace('for(int j=0;j<directions&&elapsed()<TL*.085;j++)','if(elapsed()<TL*.085)').replace('forecast.run(width,j&1,','forecast.run(width,false,')
s=s.replace('int width,bool rev,float price','int width,float price').replace('forecast.run(width,false,','forecast.run(width,')
s=s.replace('rev?N-1-hi[i]:lo[i]','lo[i]').replace('rev?N-1-lo[i]:hi[i]','hi[i]').replace('(rev?succ[i]:pred[i])','pred[i]').replace('(rev?res[i]:bid[i])','bid[i]').replace('rev?j:i,v=rev?i:j','i,v=j').replace('rev?canBeAdj(j,i):canBeAdj(i,j)','canBeAdj(i,j)').replace('rev?pred[i]:succ[i]','succ[i]').replace('rev?N-1-k:k','k')
s=s.replace('job past all others. A reversed search exchanges releases with deadlines.','job past all others. Each proposal looks one more link ahead.')
window=Path('research/sources/former_names/solver_v39c_width26.cpp').read_text()
window=window[window.index('static void exactWindowDP'):window.index('int main(){')]
s=s.replace('int main(){',window+'int main(){')
s=s.replace('  if(N<=15)exactBitmaskDP(cur,min(TL*0.30,elapsed()+0.6));','  if(N<=15)exactBitmaskDP(cur,min(TL*0.30,elapsed()+0.6));\n  else exactWindowDP(cur,min(TL*.25,elapsed()+.45));')
if name!='helix':
 exec((d/(name+'.py')).read_text())
assert len(re.findall(r'envs\("',s))==2 and 'twingrow.setup();' in s and 'static void anneal' in s
Path('research/sources/former_names/solver_'+name+'.cpp').write_text(s)
