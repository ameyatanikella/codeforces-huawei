static bool reconnect(State& s,vector<int>& cuts,double stop){
 sort(cuts.begin(),cuts.end());
 cuts.erase(unique(cuts.begin(),cuts.end()),cuts.end());
 const int k=cuts.size()-1,full=(1<<k)-1;
 if(k<3||k>12)return false;
 struct Segment{int begin,end,early,late,needs;ll output,price;};
 Segment seg[12];
 int owner[505];
 for(int j=0;j<k;++j){
  int l=cuts[j],r=cuts[j+1],early=0,late=N-r+l;
  for(int i=l;i<r;++i){
   int x=s.p[i];
   owner[x]=j;
   early=max(early,lo[x]-i+l);
   late=min(late,hi[x]-i+l);
  }
  seg[j]={l,r,early,late,0,s.PO[r]-s.PO[l],s.PP[r]-s.PP[l]};
 }
 for(int j=0;j<k;++j)for(int i=seg[j].begin;i<seg[j].end;++i)
  for(int x:pred[s.p[i]])if(owner[x]!=j)seg[j].needs|=1<<owner[x];
 ll output[1<<12]={};
 short position[1<<12]={};
 for(int m=1;m<=full;++m){
  int j=__builtin_ctz(m),old=m&(m-1);
  output[m]=output[old]+seg[j].output;
  position[m]=position[old]+seg[j].end-seg[j].begin;
 }
 int allowed[505]={},due[505]={};
 for(int j=0;j<k;++j){
  int bit=1<<j;
  for(int l=seg[j].early;l<=seg[j].late;++l)allowed[l]|=bit;
  for(int l=seg[j].late+1;l<N;++l)due[l]|=bit;
 }
 double arc[12][12];
 for(int i=0;i<k;++i)for(int j=0;j<k;++j){
  int u=s.p[seg[i].end-1],v=s.p[seg[j].begin];
  arc[i][j]=s.invQG*sv(u,v)-.002*rv(u,v);
 }
 const double invalid=-1e100;
 vector<double> f((full+1)*k,invalid);
 vector<int8_t> parent((full+1)*k,-1);
 for(int j=0;j<k;++j)if((allowed[0]>>j&1)&&!seg[j].needs)f[(1<<j)*k+j]=0;
 for(int m=1;m<full;++m){
  if((m&511)==0&&elapsed()>=stop)return false;
  int at=position[m];
  if(due[at]&~m)continue;
  for(int q=allowed[at]&~m;q;q&=q-1){
   int j=__builtin_ctz(q);
   if(seg[j].needs&~m)continue;
   double best=invalid;int u=-1;
   for(int p=m;p;p&=p-1){
    int i=__builtin_ctz(p);
    if(f[m*k+i]==invalid)continue;
    double v=f[m*k+i]+arc[i][j];
    if(v>best)best=v,u=i;
   }
   if(u<0)continue;
   int cell=(m|(1<<j))*k+j;
   f[cell]=best-output[m]*seg[j].price*INV_B;
   parent[cell]=u;
  }
 }
 auto last=max_element(f.begin()+full*k,f.end());
 if(*last==invalid)return false;
 int j=last-(f.begin()+full*k);
 vector<int> order(N);
 for(int m=full;m;){
  int at=position[m];
  copy(s.p.begin()+seg[j].begin,s.p.begin()+seg[j].end,order.begin()+at-(seg[j].end-seg[j].begin));
  int prev=parent[m*k+j];m^=1<<j;j=prev;
 }
 if(!validOrder(order)||fullCost(order)>B||scoreF(order)<=s.F()+1e-12)return false;
 s.init(order);
 offerBest(s);
 return true;
}

static void sampleExchanges(State& s,RNG& rng,double stop){
 if(N<14||s.cost>B)return;
 int n=0;
 while(elapsed()<stop){
  vector<int> cuts{0,N};
  auto add=[&](int p){
   if(p>0&&p<N&&find(cuts.begin(),cuts.end(),p)==cuts.end())cuts.push_back(p);
  };
  int selected=1+rng.range(N-1);
  auto merit=[&](int i){
   int x=s.p[i-1],y=s.p[i];
   return s.invQG*sv(x,y)-.002*rv(x,y);
  };
  for(int j=0;j<4;++j){
   int i=1+rng.range(N-1);
   if(merit(i)<merit(selected))selected=i;
  }
  add(selected);
  int size=(++n&3)?10:13;
  for(int tries=0;int(cuts.size())<size&&tries<30;++tries){
   int seed=cuts[2+rng.range(cuts.size()-2)];
   int j=seed+1+rng.range(5);
   if(rng.range(2))j=seed-1-rng.range(5);
   if(tries%3==0){
    auto& row=preferred[s.p[seed-1]];
    if(!row.empty())j=s.pos[row[rng.range(min(12,int(row.size())))]];
   }else if(tries%3==2)j=1+rng.range(N-1);
   add(j);
  }
  reconnect(s,cuts,stop);
 }
}
