from thin import *
def jointcode():
 src=inc('place')
 src=rep(src,'  for(int t=0;t<512;t++){',' }\n struct Features', '''  int h[506],n=0;
  for(int k=0;k<=N;k++){
   while(n>=2){
    int i=h[n-2],j=h[n-1];
    if((s.PO[j]-s.PO[i])*(s.PP[k]-s.PP[j])<(s.PP[j]-s.PP[i])*(s.PO[k]-s.PO[j]))break;
    n--;
   }
   h[n++]=k;
  }
  int a=0;
  for(int t=0;t<512;t++){
   auto score=[&](int k){return s.PO[k]*(511-t)-s.PP[k]*t;};
   while(a+1<n&&score(h[a+1])<score(h[a]))++a;
   anchor[t]=h[a];
  }
''')
 src=one(src,'anchor[(o*511+p/2)/(o+p)]','anchor[(o*511LL+p/2)/max(1,o+p)]')
 src=one(src,'} joint;',inc('jrank')+'\n} joint;')
 src=one(src,'*norm-arg[u]-arg[v];','*norm-here;')
 src=one(src,'  auto jc=', '  double here=(s.PO[i]*PIN[u]-s.PP[i]*O[u]+s.PO[j]*PIN[v]-s.PP[j]*O[v])*norm;\n  auto jc=')
 return src
def rank(z,settings=None):
 flags,dw,freq=(settings or ('atoi(envs("MODE","0"))','atof(envs("DW",".85"))','atoi(envs("PER","16384"))'))
 z=one(z,'static double rent;',jointcode()+'\nstatic int jmode;static double jweight;\nstatic double rent;')
 z=one(z,'  int k=count++;\n  while(k&&key[k-1]<value){','''  if(jmode&1){
   double pred=joint.rank(s,u,v)+.32*(v==preferred[u].front())-.70*(p>=0?trust[p]/16.:0.);
   value+=jweight*(pred-value);
  }
  int k=count++;
  while(k&&key[k-1]<value){''')
 z=one(z,'static void prepareIncoming(){','static void prepareIncoming(){\n if(jmode&2)joint.prepare();')
 z=one(z,' if(heat>.5&&N>=50)edgePrices(',f' jmode={flags};jweight={dw};int refreshJ={freq};\n if(heat>.5&&N>=50)edgePrices(')
 z=one(z,'    if((iters&511)==0){\n     int u=', '''    if(jmode&&!(iters&(refreshJ-1)))joint.init(s);
    if((iters&511)==0){
     int u=''')
 z=one(z,'     rerank(s,u);','''     if(jmode&2){
      joint.incoming(s,u,invQ[u],nr[u]);
      int v=(u+1)%N;joint.incoming(s,v,invQ[v],nr[v]);
     }
     rerank(s,u);''')
 z=one(z,'purse.reset();mirror(s,win,shortlist);','purse.reset();mirror(s,win,shortlist);if(jmode)joint.init(s);')
 z=one(z,'  extension=recovery/invT;','  extension=recovery/invT;')
 return z
def jrank():
 return trial(rank(lean()))
def jthin():
 return trial(rank(thin()))
def jk():
 return trial(rank(read('kagu')))
if __name__=='__main__':
 from concurrent.futures import ThreadPoolExecutor
 def compile0(q):build(q,globals()[q]())
 with ThreadPoolExecutor(4)as pool:list(pool.map(compile0,sys.argv[1:]))
