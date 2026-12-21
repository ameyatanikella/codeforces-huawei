exec(open("adjusted.py").read())
rep('int main(){','int main(int argc,char**argv){')
add(' vector<pair<string,vector<int>>>seeds;',r''' if(argc>1){
  FILE*f=fopen(argv[1],"r");if(!f)return 2;
  vector<int>q(N);for(int&v:q){if(fscanf(f,"%d",&v)!=1)return 3;--v;}fclose(f);
  if(!validOrder(q)||fullCost(q)>B)return 4;
  State st;st.init(q);offerBest(st);
  auto val=[](const State&x){return exp(x.F())*100/U;};
  initQ(12);edgePrices(st.invQG);
  for(double&d:shock){double u=(rng.range(1048576)+.5)/1048576.;d=-log(-log(u));}
  double t=elapsed(),z=val(st);
  if(getenv("BATCHFILE")){
   FILE*archiveFile=fopen(getenv("BATCHFILE"),"rb");
   if(!archiveFile||fread(&net.n,sizeof(int),1,archiveFile)!=1||net.n<1||net.n>=net.M)return 4;
   if(fread(net.p,sizeof(net.p[0]),net.n,archiveFile)!=(unsigned)net.n)return 5;
   fclose(archiveFile);
   if(net.n>=7)for(int i=net.n/12;i<net.n;i+=net.n/7){
    State p;p.init(vector<int>(net.p[i],net.p[i]+N));memory0.update(p);
   }
  }
  t=elapsed();
  static Band w;w.apply(st,rng,t+TL);printf("%lld %lld %lld %lld %lld",w.calls,w.objects,w.length,w.joined,w.won);
  printf(" %.10f %.10f %.8f\n",z,val(BEST),elapsed()-t);
  string p=envs("SAVE","");if(p.size()){
   FILE*f=fopen(p.c_str(),"w");for(int v:BEST.p)fprintf(f,"%d ",v+1);fclose(f);
  }
  return 0;
 }''')
rep(' int width=244,degree=15,span=112,cap=6,group=1;', ''' int width=atoi(envs("WIDTH","244")),degree=atoi(envs("DEG","15")),span=atoi(envs("SPAN","112")),cap=atoi(envs("CAP","6")),group=1;''')
rep(' double fee=0.188,noise=.044,',' double fee=atof(envs("FEE",".188")),noise=atof(envs("NOISE",".044")),')
rep('chance=0.81,grip=1;', 'chance=atof(envs("SCATTER",".81")),grip=1;')
rep('int bin=clamp(84+int((fit-low)*bins),0,255);','int bin=clamp(84+int(clamp((fit-low)*bins,-300.,300.)),0,255);')
