from nightjar import *
from math import log
def fitdata(tag):
 beta=[];bounds=[]
 for line in (d/(tag+'.dat')).read_text().splitlines():
  if line.startswith('fit '):
   vals=[0.]*38
   for x in line.split('beta ')[1].split():
    a,b=x.split('=');vals[int(a)]=float(b)
   beta.append(vals);bounds.append([])
  if line.startswith('top '):
   q=max(.00002,min(.99998,float(line.split()[3])))
   bounds[-1].append(log(q/(1-q)))
 assert len(beta)==16 and len(bounds[-1])==8
 return beta,bounds
def table(name,M,N):
 x='static constexpr double '+name+'[16]['+str(len(M[0]))+']={\n'
 for a,b in zip(M,N):x+='{'+','.join(str(round((i+j)*.5,4))for i,j in zip(a,b))+'},\n'
 return x+'};\n'
def gate(z):
 a,b=fitdata('fitB');c,e=fitdata('fitX')
 code=table('gateBeta',a,c)+table('gateLevel',b,e)+(d/'gate.inc').read_text()
 z=z.replace('static void anneal(',code+'\nstatic void anneal(')
 z=z.replace(' const double curve=0.11',' filter0.tune();\n const double curve=0.11')
 z=z.replace('     if(d+grant+radiusW*scal<=bump)return;', '     if(d+grant+radiusW*scal<=bump&&d+coin+1.78*scal<=bump)return;')
 z=z.replace('    if(d+grant>bump&&precedenceBlock(s,m)){', '''    if(filter0.select(s,m,d,coin,fraction,invT,price,bump,d+grant>bump)&&precedenceBlock(s,m)){''')
 assert 'filter0.select' in z
 return z
if __name__=='__main__':(b/'gate.cpp').write_text(gate(talon(swift(rook()))))
