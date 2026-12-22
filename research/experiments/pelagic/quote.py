from pathlib import Path
import sys
name=sys.argv[1]
s=Path('research/sources/former_names/solver_undertow.cpp').read_text()
s=s.replace('  int k=count++;','''  // Quote a complete rotation for this arc, including the two
  // replacement joints. Retain the placement in the proposal table.
  if(i+1!=j&&i!=j){
   double top=-1e25;
   int side=0,gap=0;
   for(int h=0;h<2;h++){
    if((h?dv:du)>8)continue;
    for(int n=1;n<=4;n++){
     int k=h?j+n:i+1-n;
     if(k<0||k>N||(i>j&&(k<=j||k>=i+1)))break;
     Move m;
     m.a=min(j,min(k,i+1));m.c=max(j,max(k,i+1))-1;
     m.b=i+j+k-m.a-m.c;
     deltaBlock(s,m);
     double z=m.dGi*.001*s.invQG-m.dEi*.000002-m.dC*INV_B;
     int w=WindowPenalty::distance(s.p[m.a],m.a+m.c+1-m.b)+WindowPenalty::distance(s.p[m.b],m.a);
     z=z*r-.12*w;
     if(z>top)top=z,side=h,gap=n;
    }
   }
   if(gap){
    value+=1.2*clamp(top,-1.6,.9);
    entry=v+((side+1)<<16)+(gap<<18);
   }
  }
  int k=count++;''')
s=s.replace('bool(e>>17)','bool((e>>17)&1)').replace('prefDir=entry>>16;', 'prefDir=(entry>>16)&3;')
s=s.replace(' int z=side?y+gap:x+1-gap;', ''' if((e>>18)&&(r>>40&3)&&(r>>53&1))gap=e>>18;
 int z=side?y+gap:x+1-gap;''')
s=s.replace(' int mn=i<j?', ''' if((e>>18)&&(a>>40&3)&&(a>>53&1))gap=e>>18;
 int mn=i<j?''')
if name=='chartx':s=s.replace('n<=4;n++){\n     int k=h?', 'n<=2;n++){\n     int k=h?').replace('1.2*clamp(top','.6*clamp(top')
if name=='mapx':s=s.replace('1.2*clamp(top','2.7*clamp(top').replace('&&(a>>53&1)','').replace('&&(r>>53&1)','')
assert s.count('Quote a complete')==1
Path('research/sources/former_names/solver_'+name+'.cpp').write_text(s)
