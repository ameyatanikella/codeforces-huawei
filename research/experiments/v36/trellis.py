exec(open("twins0.py").read())
add('static void anneal',inc('trellis')+'\nstatic Trellis net;')
add('   if(N>=20&&(iters&16383)==0){','   if(mainPass&&shortlist)net.save(s,frac);')
rep('    const double f=.949;', '''    double before=BEST_F,timer=elapsed();
    net.solve(cur,TL*.955);
    fprintf(stderr,"NET %d %lld %lld %lld %d %.10f %.10f %.6f\\n",net.n,net.cells,net.links,net.steps,net.miss,100*exp(before)/U,100*exp(BEST_F)/U,elapsed()-timer);
    const double f=.967;''')
add('   while(!BEST.p.empty()&&elapsed()<TL*until){','''   if(getenv("ARCHIVE")&&net.n){
    auto h=fopen(getenv("ARCHIVE"),"wb");
    if(h){fwrite(&net.n,4,1,h);fwrite(net.p,sizeof(net.p[0]),net.n+1,h);fclose(h);}
   }''')
rep('int main(){','int main(int argc,char**argv){')
add(' vector<pair<string,vector<int>>>seeds;', ''' if(argc>1){
  FILE*f=fopen(argv[1],"rb");if(!f)return 2;
  int m=0;
  if(fread(&m,4,1,f)!=1||m<=0||m>=net.M)return 3;
  if(fread(net.p,sizeof(net.p[0]),m+1,f)!=(unsigned)m+1)return 4;fclose(f);
  vector<int>q(net.p[m],net.p[m]+N);if(!validOrder(q)||fullCost(q)>B)return 5;
  State st;st.init(q);offerBest(st);initQ(12);edgePrices(st.invQG);
  double t=elapsed(),z=BEST_F;
  int n=0;
  for(int j=0;j<m;j++)if(int(net.size*(j+1.)/m)!=int(net.size*(double)j/m)){
   if(n!=j)copy_n(net.p[j],N,net.p[n]);
   n++;
  }
  net.n=n;net.solve(st,t+TL);
  printf("%d %lld %lld %lld %d %.10f %.10f %.8f\\n",n,net.cells,net.links,net.steps,net.miss,100*exp(z)/U,100*exp(BEST_F)/U,elapsed()-t);
  f=fopen(getenv("SAVE"),"w");for(int v:BEST.p)fprintf(f,"%d ",v+1);fclose(f);return 0;
 }''')
