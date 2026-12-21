"""Evaluate the strong posterior ranking measured in basin_prediction.py.
The estimation code is shared with Basin. Only these C++ variants access
the projection at the point where a successor is chosen."""
from basin import *
def harbor(z):
 z=basin(z)
 def sub(a,y):
  nonlocal z
  assert z.count(a)==1,a
  z=z.replace(a,y)
 sub(' int mode=0,rounds=0,n=0;',' int mode=0,rounds=0,n=0,policy=0;double phase=0;long long affected=0;')
 sub('  mode=m;active=false;', '''  policy=m;
  mode=m&1?0:m&2?512:m&4?513:m&8?8:m&16?5:m&32?32769:1;
  if(m&64)mode|=32;
  if(m&128)mode|=16;
  active=false;''')
 a=z.index(' double belief(int i,int j)const{')
 e=z.index(' void show(long it,long accepted)',a)
 z=z[:a]+''' double belief(int i,int j)const{
  double p=reverse==mirrored?probEdge[i][j]:probEdge[j][i];
  double eps=policy&256?.001:policy&512?.0125:1.e-9;
  return log(eps+p);
 }
 double rank(int i,int j,double score,bool keep){
  if(!active||policy&1024)return score;
  ++affected;
  double hold=policy&2048?.0:policy&4096?.46:policy&8192?1.:.1;
  double q=hold*score+belief(i,j);
  if(keep&&!(policy&16384))q-=policy&32768?9.:2.15;
  if(policy&65536)q=score+.45*clamp(q-hold*score,-6.,0.);
  if(policy&131072)q=phase<.52?score:q;
  if(policy&262144)q=phase>.68?score:q;
  if(policy&524288)q=score-.21*clamp(q-hold*score,-6.,0.);
  return q;
 }
 double inward(int i,int j,double v){
  if(!active||policy&1048576)return v;
  double h=policy&2097152?.32:policy&4194304?.6:.12;
  return (policy&8388608?.18:1.)*v+unit*h*clamp(belief(i,j),-8.,0.);
 }
'''+z[e:]
 a=z.index('  if(basin.active&&!(basin.mode&131072))')
 z=z[:a]+'  value=basin.rank(u,v,value,i+1==j);\n'+z[z.index('  int k=count++;',a):]
 a=z.index('   if(basin.active&&!(basin.mode&2097152))')
 z=z[:a]+'   x=basin.inward(u,v,x);\n'+z[z.index('   int t=min(11,n);',a):]
 sub(' double nextBasin=basin.mode&8388608?.025:basin.mode&16777216?.48:.189;', ' double nextBasin=basin.policy&16777216?.05:basin.policy&33554432?.5:.218;')
 sub('   if(soft&&frac>=nextBasin&&frac<.88){','''   basin.phase=frac;
   if(soft&&frac<.91&&basin.spent<.064*deadline&&(frac>=nextBasin||(!(basin.policy&67108864)&&basin.active&&basin.reverse!=mirrored))){''')
 sub('nextBasin=frac+(basin.mode&33554432?.267:basin.mode&67108864?.13:2.);','nextBasin=frac+(basin.policy&134217728?.21:basin.policy&268435456?.081:basin.policy&536870912?.043:2.);')
 sub('fprintf(stderr,"basin %ld %ld %d %.6f %.5f %.5f\\n",it,accepted,n,spent,massError,flowError);','fprintf(stderr,"harbor %ld %ld %d %.6f %.5f %.5f %lld\\n",it,accepted,n,spent,massError,flowError,affected);')
 return z
if __name__=='__main__':(b/'harbor.cpp').write_text(harbor(falcon()))
