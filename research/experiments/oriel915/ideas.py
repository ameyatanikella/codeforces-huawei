from core import *
def fastband(z):
 z=one(z,'LX\nstruct Band{','HX\nstruct Band{')
 z=one(z,'static void considerRoute(','LX\nstatic void considerRoute(')
 z=one(z,'CW static void frontierSearch(','HX\nstatic void frontierSearch(')
 z=one(z,'CW static void exactBudget(','LX\nCW static void exactBudget(')
 return z
def exactband(z,check=False):
 z=one(z,'unsigned hash;double value;', 'unsigned hash;double value;ll dc=0;int gd=0,rd=0;')
 z=one(z,'int src;short job;','int src;short job;ll dc;')
 z=one(z,'  Line*x=front,*y=after;','''  auto linkChange=[&](int prev,int cur,int &gain,int &risk){
   int u=job[prev].last,v=job[cur].from,a=job[cur?cur-1:m].last;
   uint32_t h=rev?junction[v][u]:junction[u][v],p=rev?junction[v][a]:junction[a][v];
   gain+=int(h&524287)-int(p&524287);
   risk+=int(h>>19)-int(p>>19);
  };
  double ub=1e-12;
  Line*x=front,*y=after;''')
 z=one(z,'''      double cost=d+value[i][k+1];
      if(cost>high)high=cost,best=k,owner=j,id0=i;''','''      ll dc=t.dc+C;
      int gd=t.gd,rd=t.rd;
      linkChange(v,i,gd,rd);linkChange(i,k+1,gd,rd);
      double cost=logq(s.G+gd*.001)-logq(s.G)-dc*INV_B-rd*.000002;
      if(s.cost+dc<=B){
       if(cost>high)high=cost,best=k,owner=j,id0=i;
      }else ub=max(ub,cost);''')
 z=one(z,'pool[e]={d,fit,h,j,(short)i};','pool[e]={d,fit,h,j,(short)i,t.dc+C};')
 z=one(z,'t=x[c.src];\n    route','t=x[c.src];t.dc=c.dc;linkChange(t.last,i,t.gd,t.rd);\n    route')
 z=one(z,'  if(best>=0){\n   int ids', '''  costPrice=ub>high?min(32.,costPrice*1.35):max(1.,costPrice*.91);
  if(best>=0){
   int ids''')
 z=one(z,'''   if(fullCost(p)>B)costPrice=min(32.,costPrice*1.35);
   else{
    costPrice=max(1.,costPrice*.91);
    if(scoreF(p)>s.F()+1.e-12)s.init(p),offerBest(s);
   }''',('''   if(fullCost(p)>B||abs(scoreF(p)-s.F()-high)>1.e-9){fprintf(stderr,"mismatch %.14f %.14f %lld %lld\\n",high,scoreF(p)-s.F(),fullCost(p),B);abort();}
''' if check else '')+'''   if(fullCost(p)<=B&&scoreF(p)>s.F()+1.e-12)s.init(p),offerBest(s);''')
 return z
def metered_band(z,exact):
 z=one(z,'struct Band{','struct Band{\n int runs=0,wins=0,failed=0;')
 z=one(z,'   scan(s,rng,l,l+a,rng.range(2),stop);','''   ++runs;double prior=BEST_F;scan(s,rng,l,l+a,rng.range(2),stop);
   wins+=BEST_F>prior+1.e-12;''')
 if exact:z=z.replace('  costPrice=ub>high?', '  failed+=ub>high;costPrice=ub>high?')
 else:z=z.replace('if(fullCost(p)>B)costPrice=', 'if(fullCost(p)>B)failed++,costPrice=')
 return z
def tail():
 return rep(inc('replay'),'  crossDP.width=','  for(int i=0;i<N;i++)printf(','''  double base=s.F(),start=elapsed(),stop=start+TL;
  int calls=0,wins=0;long long count=0;
  if(option==0||option==1||option==2||option==6){
   static Band w;
   w.width=atoi(envs("W","244"));
   w.apply(s,rng,option==2||option==6?start+TL*.65:stop);
   calls=w.runs;wins=w.wins;count=w.failed;
   s=BEST;
  }
  if(option==3||option==2||option==6||option==7){
   frontierSearch(s,rng,atoi(envs("WID","9")),1,1.,stop);
   offerBest(s);
  }
  if(option==4||option==6||option==7)for(int i=0;i<2;i++){
   frontierSearch(s,rng,8,3,1.,stop);
   offerBest(s);
  }
  if(option==5)polish(s,stop);
  fprintf(stderr,"done %d %d %lld %.7f %.9f %.10f\\n",calls,wins,count,elapsed()-start,BEST_F-base,100*exp(base)/U);
''')
def tail_exe(name):
 z=read('kagu')
 if name!='orig1':z=fastband(z)
 if name=='be':z=exactband(z,True)
 z=metered_band(z,name=='be')
 z=one(z,' vector<pair<string,vector<int>>>seeds;', tail()+'\n vector<pair<string,vector<int>>>seeds;')
 build(name,z)
if __name__=='__main__':
 from concurrent.futures import ThreadPoolExecutor
 with ThreadPoolExecutor(4)as pool:list(pool.map(tail_exe,sys.argv[1:]))
