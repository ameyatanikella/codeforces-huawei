int main(){
 T_START=chrono::steady_clock::now();CPU_START=clock();
 int orders=0,tight=0,cert=0,gaps=0,real=0;
 for(int run=0;run<205;run++){
  int n=run<180?3+run%6:180+randomBits.range(320);
  ordinal.relax=run%5?1.:0.;ordinal.position=run%7?1.:0.;
  auto a=generateCase(n,run,false);
  if(run%13==2){
   for(int i=0;i<n;i++)O[i]=run%3==1?0LL:(i==0?50000LL:0LL);
   slotPrices();
  }
  auto&z=ordinal;
  assert(z.lower+1.e-9>=z.first);
  tight+=z.lower>z.first+1.e-6;
  for(int i=0;i<n;i++){
   for(int k=lowP[i];k<=highP[i];k++){
    assert(prof[i][k]>=0);
    if(k>lowP[i] && k<highP[i])assert(prof[i][k-1]+prof[i][k+1]>=2*prof[i][k]);
   }
   for(int j=0;j<n;j++)if(canBeAdj(i,j)){
    int l=max(lowP[i],lowP[j]-1),r=min(highP[i],highP[j]-1);
    double cost=1e5;
    for(int k=l;k<=r;k++)cost=min(cost,(prof[i][k]+prof[j][k+1])*INV_B);
    assert(abs(cost-tax[i][j])<1e-9);cert++;
   }
  }
  auto p=a.p;double denom=max(1.,double(accumulate(PIN.begin(),PIN.end(),0LL))/n);
  do{
   if(!validOrder(p))continue;
   int at[505];double st[505];double b=0,extra=0,tot=0;
   for(int k=0;k<n;k++){
    int u=p[k];at[u]=k;st[u]=tot;
    tot+=z.o[u];b+=st[u]*PIN[u]/denom;
    extra+=z.h[u]*((z.h[u]>=0?hi[u]:lo[u])-k);
    for(int h=0;h<k;h++){
     int v=p[h];int r=z.edge[v][u];
     assert(r>=0);
     if(!r)extra+=max(0.,z.delta(v,u));
    }
   }
   for(auto e:z.dag){
    double wait=st[e.b]-st[e.a]-z.o[e.a];assert(wait>=-1e-8);
    assert(e.val>=0);extra+=e.val*wait;
   }
   assert(b>=z.lower-1e-7 && abs(b-z.lower-extra)<1e-7*(1.+b));
   if(b>z.lower+1.e-7)gaps++;
   if(n<10)++orders;else ++real;
  }while(n<10&&next_permutation(p.begin(),p.end()));
 }
 assert(tight>10 && gaps && orders>5000);
 cout<<"Verified "<<orders<<" schedules, "<<cert<<" adjacency minima, "<<tight<<" stronger bounds, "<<real<<" larger instances.\n";
}
