from build import *
s=(d/'crowd.cpp').read_text()
def port(weight,kind):
 a=s.replace('static bool chainStep(','''static float portOut[505],portIn[505],portBoth[505][505];
static bool chainStep(''').replace('  if(z<low)g=k,low=z;', '''  double chance=KIND;
  z-=WEIGHT*scal*chance;
  if(z<low)g=k,low=z;'''.replace('KIND',kind).replace('WEIGHT',str(weight)))
 i=a.index('  int u=s.p[g-1],v=s.p[g];int limit=')
 j=a.index(' Move inv;inv.a=m.a',i)
 b=a[i:j].replace('return true;', 'markPort(1);return true;')
 b=b.replace('  int n=min(invK,nr[v]);','''  int n=min(invK,nr[v]);
  auto markPort=[&](float x){
   portOut[u]+=.084f*(x-portOut[u]);
   portIn[v]+=.084f*(x-portIn[v]);
   portBoth[u][v]+=.22f*(x-portBoth[u][v]);
  };''')
 return (a[:i]+b.rstrip()[:-1]+'  markPort(0);\n }\n'+a[j:]).replace(' mirrored=!mirrored;',' mirrored=!mirrored;swap(portOut,portIn);memset(portBoth,0,sizeof portBoth);')
v={'ports':port(.72,'portOut[x]+portIn[y]'),'latch':port(.84,'portBoth[x][y]'),'rareway':port(-.48,'portOut[x]+portIn[y]+portBoth[x][y]')}
compile_cases(v,sys.argv[1:])
