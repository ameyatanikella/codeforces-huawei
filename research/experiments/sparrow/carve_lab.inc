 if(*envs("CARVE_IN","")){
  string path=envs("CARVE_IN","");
  FILE *file=fopen(path.c_str(),"r");if(!file)abort();
  vector<int> input(N);
  for(int&i:input){if(fscanf(file,"%d",&i)!=1)abort();--i;}
  fclose(file);
  if(!validOrder(input)||fullCost(input)>B||N<3||N>500)abort();
  initQ(13);prepareIncoming();
  int cap=atoi(envs("CARVE_CAP","2000"));
  bool audit=atoi(envs("CARVE_CHECK","0"));
  int style=atoi(envs("CARVE_MODE","0"));
  int lower=atoi(envs("CARVE_LO","6")),upper=atoi(envs("CARVE_HI","14"));
  int count=atoi(envs("CARVE_N","0"));
  double budget=atof(envs("CARVE_LIM",".12"));
  RNG select(71239713);
  carve.rr.s=4250307;
  State s;s.init(input);double f=s.F();refreshBad(s);
  double t=elapsed();int calls=0,wins=0;ll nodes=0,limits=0;
  double best=0,first=-1;
  auto once=[&](int m,int style){
   carve.pick(s,min(N,m),style);
   double delta=carve.solve(s,cap);
   ++calls;nodes+=carve.nodes;limits+=carve.nodes>cap;
   if(audit)carve.audit(s);
   if(delta>1.e-11){
    ++wins;best=max(best,delta);if(first<0)first=elapsed()-t;
    auto ans=carve.build(s,carve.choice);
    if(!validOrder(ans)||fullCost(ans)>B||abs(scoreF(ans)-s.F()-delta)>1.e-10)abort();
    if(!audit)s.init(ans);
   }
  };
  if(audit){
   for(int rep=0;rep<9;rep++)for(int m=3;m<=7;m++){
    once(m,select.range(128));
   }
  }else{
   do{
    once(lower+select.range(upper+1-lower),style);
   }while(count?calls<count:((calls&15)||elapsed()-t<budget));
  }
  double dur=elapsed()-t;
  fprintf(stderr,"carve %d %d %lld %lld %.8f %.8f %.12g %.12g %.12g %.12g %lld %lld\n",calls,wins,nodes,limits,dur,first,best,s.F()-f,100*exp(f)/U,100*exp(s.F())/U,carve.audited,carve.tested);
  for(int u:s.p)printf("%d ",u+1);
  puts("");return 0;
 }
