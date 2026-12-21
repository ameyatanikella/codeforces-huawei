 // Thermal search on a changing contraction of the job graph.
 // New orders are explored without expanding the original agents.
 int repeat=atoi(envs("CYCLES","370")),fanT=atoi(envs("FORK","0"));
 double initial=atof(envs("HEAT",".166")),final=atof(envs("MIN",".043"));
 double tax0=atof(envs("PEN",".042")),skew=atof(envs("CHOOSE",".61"));
 ll rounds=0,changes=0,checks=0;
 int nbr[M][K],nc[M];
 void walk(State&s,RNG&rng,int l,int r,bool rev,double stop){
  prepare(s,rng,l,r,rev);int m=units;
  int arr[M+2],*seq=arr+1,loc[M],best[M],cost0[M+1];
  seq[-1]=seq[m]=m;loc[m]=m;
  double f[M+1],bill=INV_B/unit;
  for(int j=0;j<=m;j++){
   if(j<m)seq[j]=j,loc[j]=j;
   f[j]=0;cost0[j]=0;
  }
  ++calls;
  if(m<3)return;
  double balance=0,best0=1.e-9;int missed=0;
  int count=repeat*m;
  double T=initial,charge=tax0;
  for(int z=0;z<count;z++){
   if(!(z&511)){
    if(elapsed()>stop)break;
    double frac=double(z)/count;
    T=initial*pow(final/initial,frac);
    charge=tax0*pow(18.,frac*frac);
   }
   ++visits;
   int i=rng.range(m+1),u=seq[i-1],j;
   uint64_t bits=rng.next();
   if((bits>>56)<unsigned(256*skew)&&nc[u]){
    int n=nc[u];
    j=loc[nbr[u][(bits&65535)*(1+((bits>>16&65535)*n>>16))>>16]];
   }else{
    int d=1+((bits>>16&65535)*(2+(bits>>34&15))>>16);
    j=i+((bits&1)?d:-d);
    if(j<0||j>m)continue;
   }
   if(j==i||j==i-1)continue;
   int a=min(i,j),b=max(i,j);
   // k runs over the cuts on the complementary cyclic segment.
   int len=i>j?b-a-1:m-b+a;
   if(len<=0)continue;
   int take=fanT?min(len,fanT):len;
   int kept=-1,L=0,D=0,E=0,del=0;
   double high=T*shock[rng.next()&65535],add=0;
   double base=value[u][seq[j]]-f[i]-f[j];
   ll p=pp[j]-pp[i],o=po[j]-po[i];
   int offset=(bits>>49)&1;
   for(int it=0;it<take;it++){
    int k;
    int v=it^offset;
    if(v==len)v=it;
    if(i>j)k=v&1?i-1-(v>>1):j+1+(v>>1);
    else{
     int y=v&1?len-1-(v>>1):v>>1;
     k=b+1+y;
     if(k>m)k-=m+1;
    }
    ++checked;
    ll c=(po[k]-po[i])*p-(pp[k]-pp[i])*o;
    double d=base+value[seq[j-1]][seq[k]]+value[seq[k-1]][seq[i]]-f[k]-c*bill;
    double noisy=d+T*shock[rng.next()&65535];
    if(noisy+missed*charge<=high)continue;
    ++checks;
    int x=min(a,k),y=max(b,k),t=a+b+k-x-y;
    int delta=cost0[x]-cost0[y];
    if(noisy-delta*charge<=high)continue;
    int dx=pi[y]-pi[t],dy=pi[x]-pi[t];
    Mask early={};
    bool ok=true;
    for(int q=x;q<t;q++){
     int h=seq[q];auto&J=job[h];early.mark(h);
     int w=pi[q]+dx;int z=max({0,J.early-w,w-J.late});
     if(z>8){ok=false;break;}
     delta+=z;
    }
    if(!ok||noisy-delta*charge<=high)continue;
    for(int q=t;q<y;q++){
     int h=seq[q];auto&J=job[h];
     int w=pi[q]+dy;int z=max({0,J.early-w,w-J.late});
     if(z>8||(J.pred&early)){ok=false;break;}
     delta+=z;
    }
    if(!ok||noisy-delta*charge<=high)continue;
    high=noisy-delta*charge;
    kept=k;L=x;D=t;E=y;del=delta;add=d;
   }
   if(kept<0)continue;
   ++changes;
   rotate(seq+L,seq+D,seq+E);
   for(int q=L;q<E;q++){
    int h=seq[q];loc[h]=q;auto &z=job[h];
    po[q+1]=po[q]+z.o;pp[q+1]=pp[q]+z.p;pi[q+1]=pi[q]+z.len;
    cost0[q+1]=cost0[q]+max({0,z.early-pi[q],pi[q]-z.late});
    f[q]=value[seq[q-1]][h];
   }
   f[E]=value[seq[E-1]][seq[E]];
   if(del)for(int q=E+1;q<=m;++q)cost0[q]+=del;
   missed+=del;balance+=add;
   if(!missed&&balance>best0){
    ++joined;copy_n(seq,m,best);best0=balance;
   }
  }
  if(best0<=1.e-9)return;
  auto q=s.p;int ix=l;
  for(int t=0;t<m;t++){
   auto&z=job[best[rev?m-1-t:t]];
   for(int k=z.at;k<z.to;k++)q[ix++]=s.p[k];
  }
  if(!validOrder(q))abort();
  State check;check.init(q);
  double exact=((check.Gi-s.Gi)*.001*s.invQG-(check.Ei-s.Ei)*.000002-(check.cost-s.cost)*INV_B)/unit;
  if(abs(exact-best0)>1.e-7)abort();
  if(check.cost<=B&&check.F()>s.F()+1e-12)s=check,offerBest(s),won++;
 }
