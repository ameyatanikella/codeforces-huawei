from release8 import *
def parts(z,m=None):
 a=(D/'parts.inc').read_text()
 if m!=None:a=replace(a,' int mode=0,size=0,',f' static constexpr int mode={m};int size=0,')
 z=replace(z,'static inline bool quick(',a+'\nstatic inline bool quick(')
 if m is None:z=replace(z,' propagateWindows();',' parts.mode=atoi(envs("TRIAL","0"));propagateWindows();')
 z=replace(z,'   if(soft&&frac>=archStart','''   if(soft&&(frac>=parts.due||parts.face!=mirrored))parts.run(s,frac);
   if(soft&&frac>=archStart''')
 z=replace(z,' int v=e&65535;\n if(int((r>>47)', ' e=parts.offer(u,e,r);int v=e&65535;\n if(int((r>>47)')
 z=replace(z,'e=tableQ[u][a>>35&31],v=e&65535;', 'e=parts.offer(u,tableQ[u][a>>35&31],a),v=e&65535;')
 z=replace(z,'  tc=reply.entries(s,g,options,tc);','''  if(parts.ready&&parts.face==mirrored&&!(parts.mode&256)&&(!(parts.mode&512)||depth==prevDepth)){
   auto add=[&](int i,int j){
    if(i==j||i==j+1||tc>=55)return;
    int k=parts.count(s,s.p[i-1],true),l=parts.count(s,s.p[j],false);
    if((parts.mode&1024)&&k==1&&l==1)return;
    if(i<j||k<i-j)options[tc++]={i,j,i-k};
    if(i<j||l<i-j)options[tc++]={i,j,j+l};
   };
   auto &a=parts.out[u],&b=parts.in[v];
   int n=parts.mode&2048?4:2;
   for(int j=0;j<min(n,a.n);j++)add(g,s.pos[a.x[j]]);
   for(int j=0;j<min(n,b.n);j++)add(s.pos[b.x[j]]+1,g);
  }
  tc=reply.entries(s,g,options,tc);''')
 return z
if __name__=='__main__':
 from cpu import cpu
 from crossing import audit
 z=parts(route())
 n=parts(route(True))
 a=audit(replace(z,'struct Filter{','static int debt=0;\nstruct Filter{'))
 if 'build'in sys.argv:many({'cpu_parts':cpu(z),'cpu_partsN':cpu(n),'partsAud':a})
 else:print(len(z),len(n))
