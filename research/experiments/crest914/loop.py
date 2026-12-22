from pathlib import Path
import sys
s=Path('research/sources/former_names/solver_undertow.cpp').read_text()
s=s.replace('static bool retried;', '''static int loopMode=atoi(envs("MODE","1"));
static bool retried;''')
s=s.replace('  int trials=span?nextK:0;', '''  // A gap i->j can close with any k in cyclic order. Target both
  // ends of the third cut through the current inverse permutation.
  bool ring=depth&&(loopMode==1?depth==prevDepth:loopMode==2?true:((depth^tick)&1));
  int trials=span?(ring&&loopMode!=1?20:nextK):0;''')
s=s.replace('   for(int side=0;side<2;side++){\n    int k=side?k1:k0;', '''   int count=ring&&len<=2?(loopMode==3?8:6):2;
   int tail=xi,head=yj;
   for(int side=0;side<count;side++){
    int k=side?k1:k0;
    if(side>=2){
     int ix=(side-2)/2;
     if(side&1){
      if(yi==N||ix>=nr[yi])continue;
      k=s.pos[invQ[yi][ix]]+1;
     }else{
      if(xj==N||ix>=PREFN[xj])continue;
      k=s.pos[PREF[xj*24+ix]&65535];
     }
     if(k==k0||k==k1||((k>a&&k<b)!=(i>j)))continue;
    }'''.replace('   int tail=xi,head=yj;\n',''))
assert 'int count=ring' in s
if len(sys.argv)>1:
 name=sys.argv[1];s=s.replace('static int loopMode=atoi(envs("MODE","1"));','static constexpr int loopMode='+sys.argv[2]+';')
else:name='loop'
Path('bin/crest914/'+name+'.cpp').write_text(s)
