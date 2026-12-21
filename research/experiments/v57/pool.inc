static void reinsert(State&s,RNG&r,double stop,int K,int mode){
 const int R=1<<K,F=R-1;
 vector<double>d(R*(K+1));
 vector<signed char>back((N+1)*R*(K+1));
 vector<ll>len(R);
 int ix[505],p[505],a[15],pre[15],ear[15],need[505];
 ll sum[505];
 auto edge=[&](int x,int y){return sv(x,y)*s.invQG-.002*rv(x,y);};
 int trials=0,wins=0;
 while(elapsed()<stop){
  ++trials;
  int l=r.range(N),h=l+1;
  for(int j=0;j<4;j++){
   int i=r.range(N-1);
   if(edge(s.p[i],s.p[i+1])<edge(s.p[l],s.at(l+1)))l=i;
  }
  int span=min(N,mode==1?24:mode==2?56:112);
  l=clamp(l-r.range(span),0,N-span);h=l+span;
  fill_n(ix,N,-1);
  for(int j=0;j<K;){
   int t=l+r.range(span);
   if(j&&r.range(3)){
    int u=a[r.range(j)];
    if(r.range(2)&&PREFN[u])t=s.pos[preferred[u][r.range(min(5,PREFN[u]))]];
    else t=s.pos[u]+r.range(5)-2;
   }
   if(t<l||t>=h||ix[s.p[t]]>=0)continue;
   ix[s.p[t]]=j;a[j++]=s.p[t];
  }
  int n=0;sum[0]=s.PO[l];fill_n(pre,K,0);fill_n(ear,K,0);
  for(int i=l;i<h;i++)if(ix[s.p[i]]<0){
   int u=p[n]=s.p[i];need[n]=0;
   for(int v:pred[u])if(ix[v]>=0)need[n]|=1<<ix[v];
   for(int v:succ[u])if(ix[v]>=0)ear[ix[v]]=n+1;
   sum[n+1]=sum[n]+O[u];n++;
  }
  for(int i=0;i<K;i++)for(int v:pred[a[i]])if(ix[v]>=0)pre[i]|=1<<ix[v];
  for(int m=1;m<R;m++)len[m]=len[m&(m-1)]+O[a[__builtin_ctz(m)]];
  // Each layer holds the best prefix ending in the last fixed job or one pool job.
  fill(d.begin(),d.end(),-1e30);d[0]=0;
  double best=-1e30;int tail=-1;
  for(int i=0;i<=n;i++){
   if(!(i&15)&&elapsed()>stop)return;
   for(int m=0;m<R;m++){
    int k=l+i+__builtin_popcount(m),base=m*(K+1);
    double*row=&d[base];
    int x=i?p[i-1]:s.at(l-1);
    auto step=[&](int u,int target,int next){
     if(k<lo[u]||k>hi[u])return -1e30;
     double top=row[0]+edge(x,u);int arg=0;
     for(int w=m;w;w&=w-1){
      int j=__builtin_ctz(w);double v=row[j+1]+edge(a[j],u);
      if(v>top)top=v,arg=j+1;
     }
     back[next*R*(K+1)+target]=arg;
     return top-(sum[i]+len[m])*PIN[u]*INV_B;
    };
    for(int w=F^m;w;w&=w-1){
     int j=__builtin_ctz(w),t=(m|(1<<j))*(K+1)+j+1;
     d[t]=(i>=ear[j]&&!(pre[j]&~m))?step(a[j],t,i):-1e30;
    }
    if(i==n&&m==F){
     for(int z=0;z<=K;z++){
      double f=row[z]+edge(z?a[z-1]:x,s.at(h));
      if(f>best)best=f,tail=z;
     }
    }
    if(i<n)row[0]=(need[i]&~m)?-1e30:step(p[i],base,i+1);
   }
  }
  if(tail<0)continue;
  auto q=s.p;int m=F,i=n;
  for(int k=h-1;k>=l;k--){
   int z=tail;tail=back[(i*R+m)*(K+1)+z];
   if(z)q[k]=a[z-1],m^=1<<(z-1);else q[k]=p[--i];
  }
  if(q!=s.p&&validOrder(q)&&fullCost(q)<=B&&scoreF(q)>s.F()+1e-12){s.init(q);offerBest(s);wins++;}
 }
}
