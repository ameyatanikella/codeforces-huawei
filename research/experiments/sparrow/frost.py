from vireo import *
def quick_path():
 return '''   ll u=s.PO[m.a],q=s.PP[m.a];
   for(int k=m.a;k<=m.c;k++){
    int v=s.p[k];auto&z=data0[v];s.pos[v]=k;
    s.PO[k+1]=u+=z.o;s.PP[k+1]=q+=z.p;
    w.LOK[k]=z.e-k;w.HIK[k]=k-z.l;w.weight[k]=w.multiplier[v];
   }
'''
def fuse_path(oneway):
 forward='''   ll u=s.PO[m.a],q=s.PP[m.a];
   auto put=[&](int i,int v){
    int k=m.a+i;p[i]=v;auto&z=data0[v];s.pos[v]=k;
    s.PO[k+1]=u+=z.o;s.PP[k+1]=q+=z.p;
    if(!w.freeAll){w.LOK[k]=z.e-k;w.HIK[k]=k-z.l;w.weight[k]=w.multiplier[v];}
   };
   memcpy(t,p,sizeof(int)*x);
   for(int i=0;i<y;i++)put(i,p[x+i]);
   for(int i=0;i<x;i++)put(y+i,t[i]);'''
 if oneway=='true':return forward+'\n'
 return '''  if('''+oneway+'''||x<y){
'''+forward+'''
  }else{
   ll u=s.PO[m.c+1],q=s.PP[m.c+1];
   auto put=[&](int i,int v){
    int k=m.a+i;p[i]=v;auto&z=data0[v];s.pos[v]=k;
    s.PO[k]=u-=z.o;s.PP[k]=q-=z.p;
    if(!w.freeAll){w.LOK[k]=z.e-k;w.HIK[k]=k-z.l;w.weight[k]=w.multiplier[v];}
   };
   memcpy(t,p+x,sizeof(int)*y);
   for(int i=x-1;i>=0;i--)put(y+i,p[i]);
   for(int i=y-1;i>=0;i--)put(i,t[i]);
  }
'''
def frost(z,fixed=None):
 p=z.index('static inline void turn(State&')
 end=z.index('struct Chronicle{',p)
 o=z[p:end]
 pre=o[:o.index(' if(w.freeAll)')]
 decl=o[o.index(' int *p='):o.index(' if(x<y)')]
 rotate=o[o.index(' if(x<y)'):o.index(' int was=w.total;')]
 late=o[o.index(' int was=w.total;'):o.index(' s.cost+=m.dC')]
 finish=o[o.index(' s.cost+=m.dC'):]
 dyn=fixed is None
 test='frost.method' if dyn else str(fixed)
 live=pre
 if dyn:live+=' if(frost.mode&16)frost.classify(w,m,diff);\n'
 live+=decl
 if dyn or fixed&4:
  flag='('+test+'&4)&&' if dyn else ''
  live+=' if('+flag+'!diff&&!w.before(m)){\n'+fuse_path('('+test+'&1)' if dyn else 'true' if fixed&1 else 'false')+' }else{\n'
 live+=' if(w.freeAll){applyMove(s,m);return;}\n'
 if dyn or fixed&2:
  flag='('+test+'&2)&&' if dyn else ''
  live+=''' if('''+flag+'''x==1){
  int v=*p;memmove(p,p+1,sizeof(int)*y);p[y]=v;
 }else if('''+flag+'''y==1){
  int v=p[x];memmove(p+1,p,sizeof(int)*x);*p=v;
 }else'''
 live+=rotate
 if dyn or (fixed&1 and not fixed&4):
  flag='('+test+'&1)&&' if dyn else ''
  live+=' if('+flag+'!diff&&!w.before(m)){\n'+quick_path()+' }else{\n'+late+' }\n'
 else:live+=late
 if dyn or fixed&4:live+=' }\n'
 live+=finish
 if dyn:
  live=(d/'frost.inc').read_text()+live.replace('static inline void turn(', 'static inline void stepCold(')+'''static inline void turn(State&s,WindowPenalty&w,const Move&m,int diff){
 stepCold(s,w,m,diff);
 if(frost.mode&16)frost.audit(s,w,m);
}
'''
 z=z[:p]+live+z[end:]
 if dyn:
  z=z.replace(' const double curve=0.11,',' frost.init();\n const double curve=0.11,')
  z=z.replace('   tick=1+timeoutR+', '   if((frost.mode&8)&&!(iters&2047))frost.step(iters);\n   tick=1+timeoutR+')
  z=z.replace('purse.reset();closeWindows();','frost.show(iters,accepted);purse.reset();closeWindows();')
  assert z.count('frost.step(')==1 and z.count('frost.audit(')==1
 return z
if __name__=='__main__':
 for j in range(8):
  z=frost(vireo(),j)
  assert z.count('{')==z.count('}') and z.count('frost.')==0
  print(j,len(z))
 z=frost(vireo())
 assert z.count('{')==z.count('}')
 (b/'frost.cpp').write_text(z)
