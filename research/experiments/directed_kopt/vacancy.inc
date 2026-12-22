// Open one empty block. Each extension fills a selected occupied slot and
// carries its previous occupants. The remaining blocks keep their positions.
// A complete assignment moves only non-overlapping non-adjacent slots.
struct Vacancies {
 int plan=0;
 double spent=0;
 long long attempted=0,expanded=0,exact=0,passed=0,deep=0,bins[9]={},checks=0;
 int size,len,order[28],remaining;
 State*s;WindowPenalty*w;RNG*r;
 double price,press,coin,unit,temp;
 struct Sum{
  int g=0,e=0,d=0;
  ll c=0;
  double credit=0.;
 } carried;
 int pos[505],seen[505]={},epoch=0;
 int operator[](int a)const{return a<0||a>=N?N:s->p[a];}
 bool available(int a){
  if(a<0||a+len>N)return false;
  for(int i=0;i<size;i++)if(abs(order[i]-a)<=len)return false;
  return true;
 }
 bool assign(Sum&v,int a,int b){
  auto&p=s->p;
  int i=p[a],j=p[a+len-1],x=p[b],y=p[b+len-1],u=(*this)[b-1],z=(*this)[b+len];
  if(!w->freeAll){
   for(int l=0;l<len;l++){
    int k=p[a+l],d=WindowPenalty::distance(k,b+l);
    if(d>8)return false;
    v.d+=w->multiplier[k]*d-w->D[a+l];
   }
  }
  uint32_t n=junction[u][i]+junction[j][z],o=junction[u][x]+junction[y][z];
  v.g+=int(n&524287)-int(o&524287);v.e+=int(n>>19)-int(o>>19);
  v.credit+=relief.rebate[u][i]+relief.rebate[j][z]-relief.rebate[u][x]-relief.rebate[y][z];
  // Translate this block relative to its own original slot. The mutual
  // corrections of the changed slots will be charged separately.
  auto&A=s->PO;auto&B=s->PP;
  v.c+=(A[b]-A[a])*(B[a+len]-B[a])+(B[a+len]-B[b+len])*(A[a+len]-A[a]);
  return true;
 }
 ll correction(){
  ll t=0;auto&A=s->PO;auto&B=s->PP;
  ll difO[28],difP[28];
  for(int i=0;i<size;i++){
   int q=order[i],p=order[(i?i:size)-1];
   difO[i]=(A[p+len]-A[p])-(A[q+len]-A[q]);
   difP[i]=(B[p+len]-B[p])-(B[q+len]-B[q]);
   for(int j=0;j<i;j++)t+=order[i]<order[j]?difO[i]*difP[j]:difO[j]*difP[i];
  }
  return t;
 }
 bool legal(){
  ++epoch;
  auto&p=s->p;
  for(int i=0;i<size;i++)for(int j=0;j<len;j++){
   int a=p[order[i]+j];seen[a]=epoch;pos[a]=order[(i+1)%size]+j;
  }
  auto at=[&](int v){return seen[v]==epoch?pos[v]:s->pos[v];};
  for(int i=0;i<size;i++)for(int j=0;j<len;j++){
   int a=p[order[i]+j];
   for(int u:pred[a])if(at(u)>=pos[a])return false;
   for(int v:succ[a])if(at(v)<=pos[a])return false;
  }
  return true;
 }
 bool seal(const Sum&sum){
  Sum t=sum;
  if(!assign(t,order[size-1],order[0]))return false;
  t.c+=correction();
  ++exact;
  double score=dlogqFast(s->G,s->invQG,.001*t.g)-.000002*t.e-t.c*price*INV_B+t.credit-t.d*press;
  bool ok=coin+score>0&&tide.at-tide.full[tide.index(s->cost+t.c,s->Gi+t.g,s->Ei+t.e)]>32;
  if((plan&65536)||ok){
   bool good=legal();
   if(plan&65536){
    vector<int>q=s->p;
    for(int i=0;i<size;i++)copy_n(s->p.begin()+order[i],len,q.begin()+order[(i+1)%size]);
    State a;a.init(q);int cost=0;bool dag=true;
    for(int k=0;k<N;k++){
     cost+=WindowPenalty::distance(q[k],k)*w->multiplier[q[k]];
     for(int y:succ[q[k]])if(a.pos[y]<=k)dag=false;
    }
    if(a.cost!=s->cost+t.c||a.Gi!=s->Gi+t.g||a.Ei!=s->Ei+t.e||cost!=w->total+t.d||dag!=good)abort();
    ++checks;
   }
   if(!good||!ok)return false;
   int tmp[10];
   auto&p=s->p;
   copy_n(p.begin()+order[size-1],len,tmp);
   for(int i=size-1;i>0;i--)copy_n(p.begin()+order[i-1],len,p.begin()+order[i]);
   copy_n(tmp,len,p.begin()+order[0]);
   s->cost+=t.c;s->Gi+=t.g;s->Ei+=t.e;s->syncGE();s->rebuild(0,N-1);
   Move m;m.a=0;m.c=N-1;w->update(*s,m,t.d);
   tide.record(*s);if(!w->total)offerBest(*s);
   ++passed;deep=max(deep,(long long)size);++bins[min(8,size)];
   return true;
  }
  return false;
 }
 bool explore(const Sum&sum){
  --remaining;
  if(size>=(plan&8?3:2)&&seal(sum))return true;
  if(remaining<=0||size>=(plan&256?22:9))return false;
  int a=order[size-1],v=s->p[a],u=s->p[a+len-1];
  int breadth=size==1?3:size<4?2:1;
  int n=0;
  struct Way{int k;double key;Sum delta;} top[4];
  auto trySlot=[&](int b){
   if(!available(b))return;
   for(int i=0;i<n;i++)if(top[i].k==b)return;
   Sum t=sum;
   if(!assign(t,a,b))return;
   ++expanded;
   double raw=t.g*.001*s->invQG-.000002*t.e-t.c*price*INV_B+t.credit-t.d*press;
   double dual=res[s->p[b+len-1]]+bid[s->p[b]]-res[s->p[order[0]+len-1]]-bid[s->p[order[0]]];
   double key=raw+(plan&32?0:dual);
   if(key+coin<-(plan&16?1.:.48)*unit)return;
   key+=temp*r->uni();
   int i=n;
   while(i&&top[i-1].key<key)top[i]=top[i-1],i--;
   if(i<breadth)top[i]={b,key,t};
   n=min(n+1,breadth);
  };
  int scan=plan&64?12:6;
  for(int j=0;j<min(scan,PREFN[u]);j++)trySlot(s->pos[PREF[u*24+j]&65535]-len);
  for(int j=0;j<min(scan,nr[v]);j++)trySlot(s->pos[invQ[v][j]]+1);
  if(plan&4)for(int h=len+1;h<=len+4;h++)trySlot(a-h),trySlot(a+h);
  if(plan&512)for(int y=0;y<min(5,recent.count);y++){
   int l=recent.next[u][y];if(l>=0)trySlot(s->pos[l]-len);
  }
  for(int i=0;i<n&&remaining>0;i++){
   order[size++]=top[i].k;
   if(explore(top[i].delta))return true;
   --size;
  }
  return false;
 }
 int batch(State&x,WindowPenalty&y,RNG&g,double frac,double invT,double p,double pressure){
  if(!plan||frac<.06||frac>.96)return 0;
  s=&x;w=&y;r=&g;unit=scal;price=p;press=pressure;temp=.45/invT;
  int count=0;
  for(int i=0;i<(plan&128?14:3);i++){
   int a=BADN&&r->range(2)?s->pos[BADA[r->range(BADN)]]:r->range(N);
   len=plan&1?1:plan&2?1+r->range(4):clamp(coalFwd[s->p[a]],1,7);
   if(r->range(2))a+=1-len;
   if(a<0||a+len>N)continue;
   ++attempted;
   size=1;order[0]=a;remaining=plan&256?36:10;
   coin=coins[r->next()&4095]/invT*(plan&1024?.45:1.);
   count+=explore(Sum{});
  }
  return count;
 }
} vacancy;
