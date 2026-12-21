def analyze(op):
 rep('int main(){','int main(int argc,char**argv){')
 add(' vector<pair<string,vector<int>>>seeds;', ''' if(argc>1){
  FILE*f=fopen(argv[1],"r");if(!f)return 2;
  vector<int>q(N);for(int&v:q){if(fscanf(f,"%d",&v)!=1)return 3;--v;}fclose(f);
  if(!validOrder(q)||fullCost(q)>B)return 4;
  State st;st.init(q);offerBest(st);
  auto val=[](const State&x){return exp(x.F())*100/U;};
  initQ(12);edgePrices(st.invQG);
  for(double&d:shock){double u=(rng.range(1048576)+.5)/1048576.;d=-log(-log(u));}
  double t=elapsed(),z=val(st);
  '''+op+'''
  printf(" %.10f %.10f %.8f\\n",z,val(BEST),elapsed()-t);
  string p=envs("SAVE","");if(p.size()){
   FILE*f=fopen(p.c_str(),"w");for(int v:BEST.p)fprintf(f,"%d ",v+1);fclose(f);
  }
  return 0;
 }''')
