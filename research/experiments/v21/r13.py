from pathlib import Path
s=Path("candidate.cpp").read_text()
s=s.replace("const int local=2;","const int local=atoi(envs(\"LOCAL\",\"1\"));")
s=s.replace("const int mode=2,width=4,bias=6;","const int mode=3,width=4,bias=6;")
s=s.replace("const int fq=11;","const int fq=12;")
s=s.replace("initprice=.45;","initprice=.15;")
s=s.replace("static void rerank(","static int dyn,style,bypass,gate; static int pl[505],ph[505];\nstatic void rerank(")
s=s.replace("  double penV=scale",'''  if(dyn){
   int vpos=i+(i<j),upos=j-(i<j);
   dv=max({dv,pl[v]-vpos,vpos-ph[v]});
   du=max({du,pl[u]-upos,upos-ph[u]});
  }
  double penV=scale''')
s=s.replace("  int entry=((penV",'''  if(style&&i+1!=j){
   auto q=[&](int a,int b){return sv(a,b)*s.invQG-.002*rv(a,b);};
   int x=s.at(i-1),y=s.at(i+1),z=s.at(j+1);
   double k=.14*style;
   penV+=k*(q(v,z)-q(p,z)-q(v,y));
   penU+=k*(q(x,u)-q(x,y)-q(p,u));
  }
  int entry=((penV''')
s=s.replace(' if(mainPass){\n  recent.count',''' dyn=atoi(envs("DYN","0"));style=atoi(envs("STYLE","0"));bypass=atoi(envs("BYPASS","0"));gate=atoi(envs("GATE","0"));
 if(mainPass){
  recent.count''')
s=s.replace('    if((iters&8191)==0)updateCoalitions(s,rng);','''    if((iters&8191)==0){
     updateCoalitions(s,rng);
     if(dyn)for(int u=0;u<N;++u){
      int l=lo[u],h=hi[u];
      for(int x:pred[u])l=max(l,s.pos[x]+1);
      for(int x:succ[u])h=min(h,s.pos[x]-1);
      pl[u]=l;ph[u]=h;
     }
    }''')
s=s.replace(' if(extended){',''' if(gate)gap=1+int(((r>>50)*gate)>>14);
 if(bypass){
  bool fu=lo[u]-6<=y-int(left)&&hi[u]+6>=y-int(left);
  bool fv=lo[v]-6<=x+int(left)&&hi[v]+6>=x+int(left);
  if(!fu&&!fv){
   if(bypass==1)return false;
   int d=1+rng.range(min(7,N-1));
   int k=rng.range(N-d);m.a=k;m.c=k+d;
   m.b=(r&8)?k+1:k+d;deltaBlock(s,m);return true;
  }
  if(side?!fv:!fu)side=!side;
 }
 if(extended){''')
Path('lab.cpp').write_text(s)
