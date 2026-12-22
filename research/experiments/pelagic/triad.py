from pathlib import Path
import sys
name=sys.argv[1]
s=Path('research/sources/former_names/solver_undertow.cpp').read_text()
s=s.replace('  int trials=span?nextK:0;', '  int trials=span?nextK:0;')
s=s.replace('   for(int side=0;side<2;side++){\n    int k=side?k1:k0;', '''   // Also close the rotation through a second preferred edge.
   // A candidate cut must have the same cyclic order as i,j,k.
   int ends=2+(depth&&gap==1&&t<10?4:0);
   for(int side=0;side<ends;side++){
    int k=side?k1:k0;
    if(side>=2){
     int z=(side-2)/2;
     if(side&1){
      if(yi==N||z>=nr[yi])continue;
      k=s.pos[invQ[yi][z]]+1;
     }else{
      if(xj==N||z>=PREFN[xj])continue;
      k=s.pos[PREF[24*xj+z]&65535];
     }
     if(k==k0||k==k1||(i>j)!=(a<k&&k<b))continue;
    }''')
assert 'Also close' in s
if name=='spokex':
 s=s.replace('depth&&gap==1&&t<10?4:0','gap==1&&t<6?2:0').replace('nextK=30;stepK=5','nextK=24;stepK=5')
if name=='loopx':
 s=s.replace('depth&&gap==1&&t<10?4:0','depth&&gap==1?6:0').replace('nextK=30;stepK=5','nextK=16;stepK=4')
Path('research/sources/former_names/solver_'+name+'.cpp').write_text(s)
