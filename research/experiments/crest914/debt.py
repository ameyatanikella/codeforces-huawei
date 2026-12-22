from pathlib import Path
import sys
s=Path('research/sources/former_names/solver_undertow.cpp').read_text()
s=s.replace('static bool retried;', '''// Unresolved joins persist when a descendant repairs a different gap.
// Store their agent IDs because rotations change the cut indices.
static int debtMode=atoi(envs("MODE","1"));
static int tails[72],heads[72],budget0;
static bool retried;''')
s=s.replace('if(depth==prevDepth)retried=false;', 'if(depth==prevDepth)retried=false,budget0=debtMode==1?0:debtMode==2?1:3;')
i=s.index(' int g=-1;double low=1e5;')
j=s.index(' if(g>0){',i)
s=s[:i]+''' int g=-1,g2=-1;double low=1e5,low2=1e5;
 int off=(prevDepth-depth)*3;
 for(int e=0;e<3;e++){
  int k=cuts[e];
  tails[off+e]=k&&k<N?s.p[k-1]:-1;
  heads[off+e]=s.at(k);
 }
 for(int z=off+2;z>=0;z--){
  int x=tails[z],y=heads[z];
  if(x<0)continue;
  int k=s.pos[x]+1;
  if(k>=N||s.p[k]!=y||g==k||g2==k)continue;
  uint32_t e=junction[x][y];
  double loss=(e&524287)*.001*s.invQG-.002*((e>>19)*.001)-res[x]-bid[y];
  if(loss<low)g2=g,low2=low,g=k,low=loss;
  else if(loss<low2)g2=k,low2=loss;
 }
 for(int pass=0;pass<2;pass++){
  if(pass){
   if(!budget0||g2<0||low2>.0||!prevDepth)break;
   --budget0;g=g2;
  }
'''+s[j:]
s=s.replace(' Move inv;inv.a=m.a;', ' }\n Move inv;inv.a=m.a;')
s=s.replace('    gain+=min(ceiling,weightR*opt);','''    // An earlier, still broken join can be repaired later.
    if(debtMode==3&&g2>0&&g2!=L&&g2!=D&&g2!=C)opt=max(opt,-low2);
    gain+=min(ceiling,weightR*opt);''')
if len(sys.argv)>1:
 name=sys.argv[1];s=s.replace('static int debtMode=atoi(envs("MODE","1"));','static constexpr int debtMode='+sys.argv[2]+';')
else:name='debt'
Path('bin/crest914/'+name+'.cpp').write_text(s)
