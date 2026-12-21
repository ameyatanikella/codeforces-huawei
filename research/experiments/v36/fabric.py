exec(open('adjusted.py').read())
cut('struct Trellis{','static Trellis net;',inc('fabric'))
rep('    if(net.n)net.solve(cur,min(TL*.945,tm+TL*.028));','''    if(getenv("ARCHIVE")&&net.n){
     copy_n(cur.p.data(),N,net.p[net.n]);
     auto h=fopen(getenv("ARCHIVE"),"wb");if(!h)return 5;
     fwrite(&net.n,4,1,h);fwrite(net.p,sizeof(net.p[0]),net.n+1,h);fclose(h);
    }
    if(net.n)net.solve(cur,min(TL*.945,elapsed()+TL*atof(envs("GMAX",".103"))));''')
rep('int main(){','int main(int argc,char**argv){')
add(' vector<pair<string,vector<int>>>seeds;', ''' if(argc>1){
  FILE*f=fopen(argv[1],"rb");if(!f)return 2;
  int m=0;
  if(fread(&m,4,1,f)!=1||m<=0||m>=net.M)return 3;
  if(fread(net.p,sizeof(net.p[0]),m+1,f)!=(unsigned)m+1)return 4;fclose(f);
  vector<int>q(net.p[m],net.p[m]+N);if(!validOrder(q)||fullCost(q)>B)return 5;
  State st;st.init(q);offerBest(st);initQ(12);edgePrices(st.invQG);
  double z=BEST_F;
  int n=0;int first=atoi(envs("FROM","0"))*m/100,to=atoi(envs("TO","100"))*m/100;
  for(int j=first;j<to;j++)if(int(net.size*(j-first+1.)/(to-first))!=int(net.size*double(j-first)/(to-first))){
   if(n!=j)copy_n(net.p[j],N,net.p[n]);
   n++;
  }
  double t=elapsed();
  net.n=n;net.solve(st,t+TL);
  printf("%d %lld %lld %lld %d %.10f %.10f %.8f\\n",n,net.cells,net.links,net.steps,net.miss,100*exp(z)/U,100*exp(BEST_F)/U,elapsed()-t);
  f=fopen(getenv("SAVE"),"w");for(int v:BEST.p)fprintf(f,"%d ",v+1);fclose(f);return 0;
 }''')
