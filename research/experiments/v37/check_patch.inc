// Independently construct every order obtained by reconnecting two cycles.
// Compare with the exact score and verify the chosen state after commitment.
int main(){
 T_START=chrono::steady_clock::now();CPU_START=clock();
 auto &p=patchArcs;
 int cases=0,linked=0,orders=0,feasible=0,used=0,changed=0,openings=0,wide=0;
 for(int rep=0;rep<464;rep++){
  int n=3+randomBits.range(18);State s=generateCase(n,rep,rep%13==0);
  if(rep%3==0&&rep%4)for(int j=0;j+1<n;j+=2)swap(s.p[j],s.p[j+1]);
  s.init(s.p);
  WindowPenalty w;
  for(int i=0;i<n;i++)w.multiplier[i]=4+randomBits.range(17);
  w.init(s);w.freeAll=rep%12==0;
  for(int i=0;i<n;i++)w.prefix[i+1]=w.prefix[i]+w.D[i];
  w.total=w.prefix[n];
  vector<int> c(n+1);iota(c.begin(),c.end(),0);
  for(int r=0;r<45;r++){
   int h=2+2*randomBits.range(min((n+1)/2,6));shuffle(c.begin(),c.end(),shuffler);
   if(r<12)h=2;
   vector<int> next(n+1),seen(n+1);
   iota(next.begin(),next.end(),1);next[n]=0;
   for(int j=0;j<h;j++)next[(c[j]+n)%(n+1)]=c[(j+1)%h];
   vector<vector<int>>all;
   for(int t=n;t>=0;t--)if(!seen[t]){
    vector<int>a;
    for(int k=t;!seen[k];k=next[k]){
     seen[k]=1;if(k<n)a.push_back(s.p[k]);
    }
    all.push_back(a);
   }
   cases++;
   bool have=p.divide(s,h,c.data());
   assert(have==(all.size()==2));
   if(!have)continue;
   linked++;
   auto a=all[0],b=all[1];
   int m=b.size(),l=a.size();
   B=s.cost+(r%2?randomBits.range(100000000):0LL);INV_B=1./B;
   double rate=.4+randomBits.uni()*2,price=(r%3?randomBits.uni()*.00005:0.),coin=r%4?.015*randomBits.uni():0;
   double opt=0;
   vector<int> solution;
   for(int i=0;i<=l;i++)for(int z=0;z<m;z++){
    vector<int> q=a;
    rotate(b.begin(),b.begin()+1,b.end());q.insert(q.begin()+i,b.begin(),b.end());
    ++orders;
    int d=0,where[505];bool bad=false;
    for(int k=0;k<n;k++){
     int x=q[k],cost=max({0,lo[x]-k,k-hi[x]});
     where[x]=k;
     d+=w.multiplier[x]*cost;bad|=cost>8;
    }
    for(int k=0;k<n&& !bad;k++)for(int x:succ[k])if(where[k]>=where[x])bad=true;
    if(bad)continue;
    long long g,e,money=fullCost(q);
    fullGEi(q,g,e);
    if(money>B||(money==s.cost&&g==s.Gi&&e==s.Ei))continue;
    feasible++;
    double f=dlogqFast(s.G,s.invQG,(g-s.Gi)*.001)-rate*double(money-s.cost)/B-.000002*(e-s.Ei)+coin-price*(d-w.total);
    if(f>opt)opt=f,solution=q;
   }
   bool take=p.optimize(s,w,rate,price,coin);
   assert(abs((take?p.best:0.)-opt)<1e-10);
   if(take){
    State q=s;WindowPenalty u=w;p.commit(q,u);
    assert(q.Gi==s.Gi+p.proposal.dGi&&q.Ei==s.Ei+p.proposal.dEi&&q.cost==s.cost+p.proposal.dC);
    assert(q.cost<=B&&u.total-w.total==p.diff);
    int delta=0;
    for(int i=0;i<n;i++){
     int v=q.p[i];assert(q.pos[v]==i);
     int d=WindowPenalty::distance(v,i);assert(d<=8);delta+=d*w.multiplier[v];
     assert(u.prefix[i+1]==delta);
     for(int x:succ[v])assert(i<q.pos[x]);
    }
    assert(delta==u.total);
    if(!delta)assert(validOrder(q.p));
    assert(abs(dlogqFast(s.G,s.invQG,(q.Gi-s.Gi)*.001)-rate*(q.cost-s.cost)/B-.000002*(q.Ei-s.Ei)+coin-price*(delta-w.total)-opt)<1e-10);
    int k=0;for(int i=0;i<n;i++)k+=(s.at(s.pos[q.p[i]]+1)!=q.at(i+1));
    wide+=(k>=5);openings+=(m>1&&p.rot);used++;
   }
  }
 }
 assert(wide&&openings&&used>100);
 {
  auto s=generateCase(10,0,false);
  fill_n(SR.begin(),N*N,0);
  fill_n(Qv.begin(),N,50.);Qsum=500.;U=1400.;
  fill_n(PIN.begin(),N,2);fill_n(O.begin(),N,10);fill_n(POUT.begin(),N,3);
  L0=100;B=100000;INV_B=1./B;
  lo[9]=hi[9]=9;lo[0]=hi[0]=0;
  vector<int> q={0,7,8,5,3,4,1,2,6,9};int cuts[]={1,7,9,5};
  for(int k=0;k+1<N;k++)SR[q[k]*N+q[k+1]]=64000;
  for(int k=0;k+1<N;k++)SR[k*N+k+1]=60000;
  initQ(12);s.init(s.p);BEST=s;BEST_F=s.F();
  WindowPenalty w;fill_n(w.multiplier,N,4);w.init(s);
  assert(p.divide(s,4,cuts));
  assert(p.optimize(s,w,1.,1.,0.)&&p.gap==4&&p.rot==2);
  p.commit(s,w);assert(s.p==q&&s.Gi==564000&&w.total==0);
  cout<<"Exact six-link witness passed.\n";
 }
 for(int k=0;k<120;k++){
  int n=50+randomBits.range(451);
  auto s=generateCase(n,k,false);
  WindowPenalty w;fill_n(w.multiplier,n,4);w.init(s);w.freeAll=k%12==0;
  for(int j=0;j<20;j++){
   p.kind=j%3;p.pairs=1+j%5;
   if(p.drive(s,w,randomBits,1.,.00003,.0006))changed++;
   assert(fullCost(s.p)==s.cost&&s.cost<=B);
   long long g,e;fullGEi(s.p,g,e);assert(s.Gi==g&&s.Ei==e);
   for(int u=0;u<n;u++){
    assert(WindowPenalty::distance(u,s.pos[u])<=8);
    for(int v:succ[u])assert(s.pos[u]<s.pos[v]);
   }
  }
 }
 cout<<"Verified "<<cases<<" proposals, "<<linked<<" two-cycle covers, "<<orders<<" openings, "<<feasible<<" feasible changes, "<<used<<" selected, "<<openings<<" rotated, "<<wide<<" with at least five changes. Also 2400 large tests with "<<changed<<" changes.\n";
}
