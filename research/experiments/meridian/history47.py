from axis import axis
from beacon import route
from cpu import *
from crossing import audit
def trace(z,m=None):
 a=(D/'history47.inc').read_text()
 if m is None:z=replace(z,' propagateWindows();',' lineage.mode=atoi(envs("TRIAL","0"));propagateWindows();')
 else:a=replace(a,' int mode=0,now=0,round=0;',f' static constexpr int mode={m};int now=0,round=0;')
 z=replace(z,'static inline bool quick(',a+'\nstatic inline bool quick(')
 z=replace(z,' int v=e&65535;\n if(int((r>>47)',' e=lineage.jump(s,u,r*2654435761u,e);int v=e&65535;\n if(int((r>>47)')
 z=replace(z,'e=tableQ[u][a>>35&31],v=e&65535;', 'e=lineage.jump(s,u,b>>28,tableQ[u][a>>35&31]),v=e&65535;')
 z=replace(z,'    if((iters&8191)==0)updateCoalitions(s,rng);','''    if((iters&8191)==0)updateCoalitions(s,rng);
    if(mainPass&&!(iters&(lineage.mode&32?16383:lineage.mode&64?1023:4095)))lineage.note(s);''')
 z=replace(z,'  tc=reply.entries(s,g,options,tc);','''  if(!(lineage.mode&128)&&lineage.now>=4&&(depth==prevDepth||!(lineage.mode&256))){
   unsigned dice=unsigned(++lineage.round)*2654435761u;
   auto a=lineage.links[mirrored][u].pick(v,dice,lineage.mode);
   auto b=lineage.links[!mirrored][v].pick(u,dice>>9,lineage.mode);
   int i=b?s.pos[b->v]+1:0,j=a?s.pos[a->v]:N;
   auto add=[&](int x,int y,int z){
    if(x==y||x==y+1||z<0||z>N||tc>=54)return;
    if(x<y?(z<x||z>y):(y<z&&z<x))options[tc++]={x,y,z};
   };
   if(a&&b)add(g,j,i);
   if(!(lineage.mode&512)){
    if(a){add(g,j,g-(lineage.mode&1024?a->back:coalBwd[u]));add(g,j,j+(lineage.mode&1024?a->fore:coalFwd[a->v]));}
    if(b){add(i,g,i-(lineage.mode&1024?b->fore:coalBwd[b->v]));add(i,g,g+(lineage.mode&1024?b->back:coalFwd[v]));}
   }
  }
  tc=reply.entries(s,g,options,tc);''')
 return z
if __name__=='__main__':
 a=trace(route())
 b=trace(axis(route(True),74))
 c=audit(replace(a,'struct Filter{','static int debt=0;\nstruct Filter{'))
 print(len(a),len(b))
 if 'build'in sys.argv:many({'cpu_trace':cpu(a),'cpu_traceN':cpu(b),'traceAud':c})
