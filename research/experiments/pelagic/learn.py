from pathlib import Path
import sys
name=sys.argv[1]
s=Path('research/sources/former_names/solver_streamx.cpp').read_text()
s=s.replace(' if(depth==prevDepth){\n  auto fee=', ''' if(depth==prevDepth){
  auto fee=''')
a=s.index('  double credit=max({fee')
b=s.index(' turn(s,w,m,v);',a)
s=s[:a]+'''  double loss[3]={fee(m.a-1,m.b),fee(m.c,m.a),fee(m.b-1,m.c+1)};
  double credit=max({loss[0],loss[1],loss[2],0.});
  double held=pressure*max(0,v);
  double score=(room+min(held,.38*scal)+credit+.6*extension)/scal;
  if(score<-.11)return false;
  // Estimate the probability of closing an incomplete rotation for
  // comparable energy deficits, span and remaining window charges.
  int bucket=clamp(int(8+score*12),0,15)+16*((m.c-m.a>35)+2*(v>0)+4*(depth>0)+8*(credit>.5*scal));
  static int good[256],count[256];
  int &f=count[bucket],&g=good[bucket];
  if(f>=192)g/=2,f/=2;
  static RNG explore(337273);
  if(f>48&&g*24<f&&explore.range(4))return false;
  ++f;
  track=&g;
 }
''' +s[b:]
s=s.replace('static bool chainStep(', 'static int *track;\nstatic bool chainStep(')
s=s.replace('      ++accepted;if(!win.total)offerBest(s);\n     }else e=', '      ++*track;++accepted;if(!win.total)offerBest(s);\n     }else e=')
assert '++*track;' in s
if name=='creekx':
 s=s.replace('g*24<f&&explore.range(4)','g*12<f&&explore.range(6)').replace('score<-.11','score<-.22')
if name=='rapidx':
 s=s.replace('if(f>48&&g*24<f&&explore.range(4))return false;', '''if(f>48&&g*18<f&&explore.range(3))return false;
  nextK=(g+2)*10<f?16:34;''')
Path('research/sources/former_names/solver_'+name+'.cpp').write_text(s)
