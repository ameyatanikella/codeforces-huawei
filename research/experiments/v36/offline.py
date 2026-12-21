add('static void polish', 'static void considerRoute(State&,const vector<int>&);\n'+inc('ideals'))
rep('int main(){','int main(int argc,char**argv){')
add(' double maxRowS=0;', ''' if(argc>1){
  vector<State>states;
  for(int i=1;i<argc;i++){
   FILE*f=fopen(argv[i],"r");if(!f)return 2;
   vector<int>q(N);for(int&v:q){if(fscanf(f,"%d",&v)!=1)return 3;--v;}fclose(f);
   if(!validOrder(q)||fullCost(q)>B)return 4;
   states.emplace_back();states.back().init(q);offerBest(states.back());
  }
  int fn=atoi(envs("MODE","0")),cap=atoi(envs("CAP","512")),group=atoi(envs("GROUP","1"));
  auto val=[](const State&x){return exp(x.F())*100/U;};
  auto probe=[&](const State&l,const State&r,int i,int j){
   State a=l.F()>=r.F()?l:r;const auto&b=l.F()>=r.F()?r:l;
   double x=val(a);visits=labels=widest=compressed=pruned=0;double t=elapsed();
   reconcile(a,b,cap,1e6,group);
   printf("%d %d %.10f %.10f %.10f %d %lld %lld %d %d %.8f\\n",i,j,x,val(a),val(BEST),compressed,visits,labels,widest,pruned,elapsed()-t);
  };
  if(fn==0)for(int i=1;i<states.size();i++)for(int j=0;j<i;j++)probe(states[i],states[j],i,j);
  else for(int pass=0;pass<3;pass++)for(int i=0;i<states.size();i++)probe(BEST,states[i],pass,i);
  string p=envs("SAVE","");if(p.size()){
   FILE*f=fopen(p.c_str(),"w");for(int v:BEST.p)fprintf(f,"%d ",v+1);fclose(f);
  }
  return 0;
 }''')
