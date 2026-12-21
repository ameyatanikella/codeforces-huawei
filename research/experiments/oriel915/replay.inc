 if(auto path=getenv("START")){
  auto f=fopen(path,"r");int size=0,rev=0;double time0=0,F0=0;
  if(!f||fscanf(f,"start %d %lf %lf %d",&size,&time0,&F0,&rev)!=4)return 2;
  vector<int>p(N);
  auto scanrow=[&](auto &q){for(int i=0;i<N;i++){int a=0;if(fscanf(f,"%d",&a)!=1)exit(3);q[i]=a-1;}};
  scanrow(p);State s;s.init(p);offerBest(s);
  for(int k=size-1;k>=0;k-=16){scanrow(net.p[net.n]);net.n++;}
  fclose(f);
  int option=atoi(envs("MODE","0"));
  bool post=atoi(envs("POST","0"));
  if(post){f=fopen(envs("FINAL",""),"r");scanrow(p);fclose(f);s.init(p);offerBest(s);}
  if(!validOrder(p)||s.cost>B)return 4;
  if(auto alternate=getenv("ALT")){
   f=fopen(alternate,"r");scanrow(net.p[0]);fclose(f);
  }
  initQ(12);invK=6;prepareIncoming();edgePrices(s.invQG);
  alternatives(s);makeCandidates();initQ(12);buildNetEdges();
  for(double &v:shock){double u=(rng.range(1048576)+.5)/1048576.;v=-log(-log(u));}
  crossDP.width=atoi(envs("W","64"));crossDP.rad=atoi(envs("R","1"));
  crossDP.fee=atof(envs("FEE",".11"));crossDP.edge=atof(envs("EDGE",".55"));
  int span=atoi(envs("SPAN","500")),scope=atoi(envs("SCOPE","100"));
  double base=s.F(),start=elapsed(),stop=start+TL;
  if(option==-1){static Band w;w.apply(s,rng,stop);}
  else if(option==-2){anneal(s,rng,stop,.7);}
  else if(option==-3){polish(s,stop);}
  else{
   do{
    int a=0,b=N;
    if(span<N){int len=min(N,span/2+rng.range(span));a=rng.range(N-len+1);b=a+len;}
    int j=option==0?0:rng.range(max(1,min(net.n,scope)));
    if(option==2)crossDP.run(s,s.p.data(),stop,a,b);
    else crossDP.run(s,net.p[j],stop,a,b);
    if(!option)break;
   }while(elapsed()<stop);
  }
  fprintf(stderr,"done %d %d %lld %.7f %.9f %.10f\n",crossDP.runs,crossDP.wins,crossDP.count,elapsed()-start,BEST_F-base,100*exp(base)/U);
  for(int i=0;i<N;i++)printf("%d%c",BEST.p[mirrored?N-1-i:i]+1,i+1==N?'\n':' ');
  return 0;
 }
