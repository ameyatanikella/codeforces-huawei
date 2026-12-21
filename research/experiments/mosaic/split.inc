struct Split {
 struct Piece{
  int l,r,a,b,early,late;
  ll tokens,pin;
  uint64_t pre;
 };
 struct Label{
  double val;
  ll len,price;
  uint64_t bits;
  int size,lastA,lastB,headB;
 };
 static constexpr int MAX=505*130;
 Label store[2][MAX]; int index[506][130],stamp[506][130],gen=0;
 Piece p[66]; double edges[67][67];
 double boost=0;
 int trials=0,success=0,best=0;
 bool step(State&s,RNG&r,int left,int right,int block,int mid,double shake,double fee,double price){
  int own[505],m=0;
  for(int a=left;a<right;){
   if(m>=64)return false;
   int b=min(a+block,right);
   if(a<mid)b=min(b,mid);
   int lo0=0,hi0=N;
   for(int z=a;z<b;z++){
    int v=s.p[z];own[v]=m;lo0=max(lo0,lo[v]-(z-a));hi0=min(hi0,hi[v]-(z-a));
   }
   p[m++]={a,b,s.p[a],s.p[b-1],lo0,hi0,s.PO[b]-s.PO[a],s.PP[b]-s.PP[a],0};
   a=b;
  }
  if(m<3)return false;
  for(int i=0;i<m;i++)for(int j=p[i].l;j<p[i].r;j++)for(int v:pred[s.p[j]]){
   int pos=s.pos[v];
   if(pos>=left&&pos<p[i].l)p[i].pre|=1ull<<own[v];
  }
  p[m].a=s.at(right);p[m].b=s.at(left-1);
  for(int i=0;i<=m;i++)for(int j=0;j<=m;j++){
   int u=p[i].b,v=p[j].a;
   edges[i][j]=sv(u,v)*s.invQG-.002*rv(u,v)+(shake?shake*(r.uni()+r.uni()-1):0);
  }
  Label *a=store[0],*b=store[1];int n=1;
  a[0]={0,0,0,0,0,m,m,m};
  for(int i=0;i<m;i++){
   int nb=0;gen++;auto&z=p[i];int w=z.r-z.l;
   for(int j=0;j<n;j++){
    const auto&q=a[j];
    auto push=[&](bool first,int at){
     int d=max({0,z.early-at,at-z.late});
     if(d>(fee>0?6:0))return;
     double pen=0;
     if(d)for(int k=z.l;k<z.r;k++)pen+=max({0,lo[s.p[k]]-(k+at-z.l),k+at-z.l-hi[s.p[k]]});
     double v=q.val-fee*pen;
     if(first)v+=edges[q.lastA][i]-price*(q.price*z.tokens-q.len*z.pin)*INV_B;
     else if(q.lastB!=m)v+=edges[q.lastB][i];
     int h=first?q.lastB:q.lastA+m+1;
     int pos=q.size+(first?w:0);
     int &id=index[pos][h];
     if(stamp[pos][h]!=gen){stamp[pos][h]=gen;id=nb++;}
     else if(b[id].val>=v)return;
     b[id]={v,q.len+(first?0:z.tokens),q.price+(first?0:z.pin),q.bits|(uint64_t(!first)<<i),pos,first?i:q.lastA,first?q.lastB:i,!first&&q.headB==m?i:q.headB};
    };
    if(q.size+w<=mid-left&&!(q.bits&z.pre))push(true,left+q.size);
    int start=mid+z.l-left-q.size;
    if(start+w<=right)push(false,start);
   }
   n=nb;swap(a,b);
   if(!n)return false;
  }
  uint64_t mask=0;double opt=-1e80;
  for(int j=0;j<n;j++){
   auto&q=a[j];double v=q.val+edges[q.lastA][q.headB]+edges[q.lastB][m];
   if(v>opt){opt=v;mask=q.bits;}
  }
  if(!mask||((mask+(mask&-mask))&(m==64?~0ull:(1ull<<m)-1))==0)return false;
  vector<int>ans=s.p;
  int i=left,j=mid;
  for(int z=0;z<m;z++){
   int &x=((mask>>z)&1)?j:i;
   for(int t=p[z].l;t<p[z].r;t++)ans[x++]=s.p[t];
  }
  if(i!=mid||j!=right)abort();
  if(fullCost(ans)>B)return false;
  if(!shake&&!fee&&scoreF(ans)<=s.F()+1e-12)return false;
  if(!fee&&!validOrder(ans))abort();
  s.init(ans);success++;
  if(validOrder(ans)){double old=BEST_F;offerBest(s);if(BEST_F>old+1e-12)best++;}
  return true;
 }
 void solve(State&s,RNG&r,double stop){
  if(s.cost>B||N<4)return;
  double start=elapsed(),scale=.001+38*s.invQG;
  int cap=clamp(atoi(envs("LENGTH","28")),6,60);
  double amp=atof(envs("SHAKE",".5"));bool cold=getenv("DETERMINISTIC");
  while(elapsed()<stop){
   double t=(elapsed()-start)/(stop-start);
   int k=1;
   if(r.range(4)==0)k=1+r.range(max(1,N/cap));
   int span=min(N,k*(5+r.range(cap-4)));
   int l=r.range(N-span+1),mid=l+1+r.range(span-1);
   if(r.range(3)==0){int d=1+r.range(min(4,span-1));mid=l+(r.range(2)?d:span-d);}
   double var=cold?0:scale*amp*(.08+.92*(1-t)*(1-t));
   double fee=cold?0:scale*(.025+.7*t*t*t);
   if(!cold&&trials%360==359&&t>.32)s=BEST;
   step(s,r,l,l+span,k,mid,var,fee,1.);
   trials++;
  }
  fprintf(stderr,"passes %d changes %d records %d\n",trials,success,best);
  s=BEST;
 }
};
