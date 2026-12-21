"""Compare band probability vectors against a multiplicative scaling implementation."""
from front import here,root
from pathlib import Path
import sys,subprocess as sp,re
b=root/'bin/v43_study'
source=Path(sys.argv[1]).resolve()
s=source.read_text()
a=re.search(r'double tau=([.0-9]+),damping=([.0-9]+);',s)
tau,damp=a.groups() if a else ('.20','.82')
test=(here/'price_test.cpp').read_text()
i=test.index(' for(int u:jobs)for(int v:jobs)')
j=test.index(' assert(s.cost==bill',i)
test=test[:i]+'''
 double tau=TEMP,damp=DAMP;
 double cap[16]={},scale[16],a[505][16],b[505][16];
 fill_n(scale,16,1.);
 for(int k=0;k<N;k++)cap[k*16/N]++;
 auto calc=[&](double *out,short *in){
  for(int k=0;k<16;k++)out[k]=scale[k]*exp(-double(in[k])/1024./tau);
  double sum=accumulate(out,out+16,0.);
  for(int k=0;k<16;k++)out[k]/=sum;
 };
 for(int iter=0;iter<10;iter++){
  for(int i=0;i<N;i++)calc(a[i],bandPrice.left[i]);
  for(int k=0;k<16;k++){
   double mass=0;
   for(int i=0;i<N;i++)mass+=a[i][k];
   scale[k]=clamp(scale[k]*pow((cap[k]+.01)/(mass+.01),damp),exp(-24.),exp(24.));
  }
 }
 for(int i=0;i<N;i++){calc(a[i],bandPrice.left[i]);calc(b[i],bandPrice.right[i]);}
 for(int u:jobs)for(int v:jobs){
  double h=0;
  for(int k=0;k<16;k++)h+=sqrt(a[u][k]*b[v][k]);
  double expected=-2*tau*unit*strength*log(clamp(h,.00001,1.));
  assert(abs(expected-bandPrice.charge(u,v))<1.e-9);
  ++pairs;
 }
'''.replace('TEMP',tau).replace('DAMP',damp)+test[j:]
test=test[:test.index(' assert(extreme&&')]+r''' assert(extreme&&fallback);
 printf("Compared %d independently rebilled position profiles and %d link penalties with multiplicative normalization.\n",rows,pairs);
}
'''
path=b/'transport_test.cpp'
path.write_text(test)
sp.run(['g++','-std=c++23','-O1',f'-DSOLVER="{source}"','-fsanitize=address,undefined','-fno-sanitize-recover=all',path,'-o',b/'transport_test'],check=True)
sp.run([b/'transport_test'],check=True)
