// Offline bound. A valid order gives one unit of charge to each unordered pair.
// Half of an adjacent pair can go to its own link, and a quarter to each
// other incident link. A nonadjacent pair has at most four incident links.
 const int n=N+1;
 const ll INF=1LL<<58;
 vector<ll> d(N*N,0),charge(n*n,0);
 vector<int> ok(n*n,0);
 ll base=0;
 for(int a=0;a<N;a++){
  base+=L0*PIN[a]+POUT[a]*O[a];
  for(int b=a+1;b<N;b++){
   ll x=O[a]*PIN[b],y=O[b]*PIN[a];
   bool ab=!isAnc(a,b)&&lo[a]<hi[b];
   bool ba=!isAnc(b,a)&&lo[b]<hi[a];
   ll low=min(ab?x:INF,ba?y:INF);
   if(low>=INF)return 3;
   base+=low;d[a*N+b]=ab?x-low:INF;d[b*N+a]=ba?y-low:INF;
  }
 }
 for(int a=0;a<N;a++){
  ok[N*n+a]=lo[a]==0; ok[a*n+N]=hi[a]==N-1;
  for(int b=0;b<N;b++){
   int l=max(lo[a],lo[b]-1),r=min(hi[a],hi[b]-1);
   if(a==b||d[a*N+b]>=INF||l>r)continue;
   ll z=2*d[a*N+b];bool can=true;
   for(int k=0;k<N;k++)if(k!=a && k!=b){
    ll left=lo[k]<r?d[k*N+a]+d[k*N+b]:INF;
    ll right=hi[k]>l+1?d[a*N+k]+d[b*N+k]:INF;
    if(min(left,right)>=INF){can=false;break;}
    z+=min(left,right);
   }
   if(can){ok[a*n+b]=1;charge[a*n+b]=z;}
  }
 }
 vector<int> bestp(N);iota(bestp.begin(),bestp.end(),0);
 long long tests=0,passed=0;
 if(argc==1 && N<=9){
    double best=-1e100;
    vector<int> p=bestp;
    do{
      ++tests;
      if(!validOrder(p))continue;
      ++passed;ll c=4*base;
      for(int i=1;i<N;i++){
        int x=p[i-1]*n+p[i];
        if(!ok[x])return 5;
        c+=charge[x];
      }
      if(c>4*fullCost(p))return 6;
      if(fullCost(p)<=B && scoreF(p)>best){best=scoreF(p);bestp=p;}
    }while(next_permutation(p.begin(),p.end()));
 }else{
   if(argc!=2)return 2;
   FILE* f=fopen(argv[1],"r");if(!f)return 2;
   for(int &x:bestp){if(fscanf(f,"%d",&x)!=1)return 2;--x;}
   fclose(f);
 }
 if(!validOrder(bestp)||fullCost(bestp)>B||U<=0)return 7;
 double G,E;fullGE(bestp,G,E);
 double ref=100*exp(scoreF(bestp))/U;
 double tau=max(1.e-8,Qsum+G);
 vector<int> nxt(n);int prev=N;
 for(int a:bestp){nxt[prev]=a;prev=a;}nxt[prev]=N;
 printf("%lld,%lld,%.10f",tests,passed,ref);
 for(int coupled=0;coupled<=1;++coupled){
  vector<double> w(n*n,-1.e9);
  for(int a=0;a<n;a++)for(int b=0;b<n;b++){
   int x=a*n+b;
   if(ok[x])w[x]=(a==N||b==N?0.:sv(a,b)/tau-.002*rv(a,b))-.25*coupled*charge[x]*INV_B;
  }
  vector<int> p=assignment(w,n,-1);
  double cap=log(tau)-1+Qsum/tau-base*INV_B;
  int hits=0;
  for(int j=0;j<n;j++){
    int i=p[j+1]-1;
    if(!ok[i*n+j])return 8;
    cap+=w[i*n+j];hits+=i<N&&j<N&&nxt[i]==j;
  }
  double upper=100*exp(cap)/U;
  if(upper+1.e-7<ref)return 9;
  printf(",%.10f,%.8f",upper,hits/double(N-1));
 }
 printf("\n");return 0;
}
