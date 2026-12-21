# Drive the same functions on identical saved incumbents, and verify against
# complete enumeration of small windows with the exact nonlinear score.
inject(' double maxRowS=0;',r''' if(auto path=getenv("ORDER")){
  auto file=fopen(path,"r");
  vector<int> p(N);
  for(int&i:p){if(fscanf(file,"%d",&i)!=1)abort();--i;}
  fclose(file);
  if(!validOrder(p)||fullCost(p)>B)abort();
  State x;x.init(p);offerBest(x);
  double f=x.F(),t=elapsed();
  sweep(x,t+.6,10);
  int cnt=0;
  for(int k=0;k<2;k++){
   State y;y.init(p);
   int n=min(8,N),l=rng.range(N-n+1);
   ll base=B;
   if(k)B=y.cost,INV_B=1./B;
   double best=y.F();
   auto a=p;
   sort(a.begin()+l,a.begin()+l+n);
   do{
    bool ok=true;
    for(int u=l;u<l+n&&ok;u++){
     int v=a[u];if(lo[v]>u||hi[v]<u){ok=false;break;}
     for(int w:pred[v])if(y.pos[w]>=l&&find(a.begin()+l,a.begin()+u,w)==a.begin()+u){ok=false;break;}
    }
    if(ok&&fullCost(a)<=B)best=max(best,scoreF(a));
   }while(next_permutation(a.begin()+l,a.begin()+l+n));
   slide(y,l,n,elapsed()+1.);
   if(fabs(y.F()-best)>1e-10||!validOrder(y.p)||y.cost>B)abort();
   ++cnt;B=base;INV_B=1./B;
  }
  if(!validOrder(x.p)||x.cost>B||x.F()+1e-12<f)abort();
  printf("%d %.12f %.9f\n",cnt,exp(x.F()-f)-1.,elapsed()-t);
  return 0;
 }''')
