static int auditRoutes(){
 vector<int> p(N);
 for(int&v:p)v=(int)readInt()-1;
 if(!validOrder(p)||fullCost(p)>B)abort();
 State s;s.init(p);
 static Cover c;c.init(s);
 int ref[505];for(int i=0;i<=N;i++)ref[c.out[i]]=c.in[i];
 RNG r(N*12217+3);long long calls=0,one=0,valid=0,changes=0,large=0;
 auto step=[&](int a,int b){c.toggle(a,b);swap(ref[c.out[a]],ref[c.out[b]]);++changes;};
 auto check=[&](){
  int ans=c.evaluate();
  ++calls;ll dg=0,de=0;
  int count=0,last=0;
  for(int a=0;a<=N;a++){
   int u=c.out[a],v=ref[u];
   if(c.in[c.to[a]]!=v||c.back[c.to[a]]!=a)abort();
   if(a==0||a==N||c.to[a]!=a){
    if(!c.has(a))abort();
    if(a&& (c.right[last]!=a||c.left[a]!=last))abort();
    ++count;last=a;
   }else if(c.has(a))abort();
   if(v!=N&&u!=N){
    unsigned z=sr(u,v);dg+=(z&131071);de+=(z>>17);
   }
  }
  if(c.edges!=count||dg!=s.Gi+c.gain||de!=s.Ei+c.risk)abort();
  vector<int> q;q.reserve(N);
  for(int x=ref[N];x!=N;x=ref[x])q.push_back(x);
  if((int)q.size()==N){
   ++one;large+=c.edges>=10;
   if(c.path()!=q)abort();
   bool legal=validOrder(q);
   ll bill=fullCost(q);
   if((ans==0)!=(legal&&bill<=B))abort();
   if(legal){
    if(c.change!=bill-s.cost||abs(c.improvement()-(scoreF(q)-s.F()))>1.e-10)abort();
    valid+=ans==0;
   }
  }else if(!ans)abort();
 };
 check();
 for(int iter=0;iter<1250;iter++){
  int d=iter%7?1+r.range(6):12+r.range(111);
  int a[128],b[128];int last=r.range(N+1);
  for(int k=0;k<d;k++){
   a[k]=iter%3==0?r.range(N+1):last;
   b[k]=last=r.range(N+1);
   if(k==0&&iter%8==0)a[k]=0;
   if(k==1&&iter%8==0)b[k]=N;
   step(a[k],b[k]);
   if(d<=6||k==d-1||k%11==0)check();
  }
  while(d--){step(a[d],b[d]);}
  if(c.edges!=2||c.gain||c.risk)abort();
  if(!(iter%8))check();
 }
 printf("%lld %lld %lld %lld %lld\n",changes,calls,one,large,valid);return 0;
}
