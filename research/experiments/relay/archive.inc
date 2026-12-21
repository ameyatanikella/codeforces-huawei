struct Archive{
 static constexpr int S=5504,A=18000,B=4096,H=16384;
 struct Vertex{U hash;int sum,head;I tokens;};
 struct Label{double value;short last,next;};
 struct Step{short prev,x,y;};
 struct Layer{
  int count,labels;short table[H],first[3][B],next[3][S];
  Vertex cells[S];Label states[A];
  void clear(){
   count=labels=0;memset(table,0,sizeof table);memset(first,0,sizeof first);
  }
  static int bucket(U h,int j){return (h>>(j*12))&(B-1);}
  int get(U h,int sum){
   unsigned slot=(h*0x9e3779b97f4a7c15ULL)>>50;
   while(table[slot]){
    int q=table[slot];if(cells[q].hash==h&&cells[q].sum==sum)return q;
    slot=(slot+1)&(H-1);
   }
   int q=table[slot]=++count;
   cells[q]={h,sum,-1,0};
   for(int j=0;j<3;j++){
    auto &v=first[j][bucket(h,j)];next[j][q]=v;v=q;
   }
   return q;
  }
 } layer[3];
 Step path[M][A];
 struct Path{U key;int sum,latest;};
 Path active[S];
 unsigned short keyAt[M][S],due[M][S];
 int count=0,limit=clamp(int(knob("SAVES",3100)),0,S-3);
 double next=knob("BEGIN",.27),step=(.986-next)/max(limit,1);
 U tag[M];int pairs[1024][1024];
 void init(){
  Random r;r.a=137391;
  for(int u=1;u<=n;u++){
   U noise=r.bits();
   // Differences involving two jobs leave one of three fields intact.
   tag[u]=(U(u)<<55)|((noise>>12&524287ULL)<<36)|((noise&4095ULL)<<(12*(u%3)));
   for(int v=1;v<u;v++)pairs[u+v][(tag[u]^tag[v])>>36&1023]=u;
  }
 }
 void save(int j,const int*p){
  int end=n;
  for(int k=n-1;k>=0;k--){
   int a=p[k];keyAt[k][j]=a;due[k][j]=end;end=min(end,job[a].hi);
  }
 }
 void push(double f){
  if(count<limit&&f>=next){save(count++,route.id);next+=step;}
 }
 long long hits=0,two=0,steps=0;
 void solve(double stop){
  if(count==0||elapsed()>=stop)return;
  double t0=elapsed();init();save(count,answer.p);
  bool bridge=knob("GAPS",1)>0;
  int num=count+1;fill_n(active,num,Path{0,0,-1});
  auto &root=layer[0];root.clear();root.get(0,0);root.cells[1].head=0;
  root.states[0]={0,0,-1};root.labels=1;
  double rate=1.e6/max(1.,fixedQ+answer.g);
  double ref=0,high=1e-6;I tok=0;int last=0,at=-1;
  double baseline=answer.score;
  for(int k=1;k<=n;k++){
   if(elapsed()>=stop)break;
   auto&to=layer[k%3];to.clear();
   int target=0;
   for(int i=0;i<num;i++){
    int a=keyAt[k-1][i];auto&h=active[i];h.key^=tag[a];h.sum+=a;
    h.latest=max(h.latest,job[a].lo);
    if(h.latest>=k||due[k-1][i]<k)continue;
    target=to.get(h.key,h.sum);
   }
   for(int skip=1;skip<=1+int(bridge&&k>=2);skip++){
    auto&src=layer[(k-skip)%3];
    for(int i=1;i<=src.count;i++){
     auto&old=src.cells[i];if(old.head<0)continue;
     auto visit=[&](int q,int x,int y){
      int a=k-skip;
      if(a<job[x].lo||a>job[x].hi)return;
      if(y&&(k-1<job[y].lo||k-1>job[y].hi||job[x].prev[y]))return;
      double best=-1.e100;int from=-1;
      for(int s=old.head;s>=0;s=src.states[s].next){
       auto&w=src.states[s];double e=w.value+cash(edge[w.last][x],rate);
       if(e>best){best=e;from=s;}
      }
      I tokens=old.tokens+job[x].len;
      best-=old.tokens*job[x].rate*mu;
      if(y){best+=cash(edge[x][y],rate)-tokens*job[y].rate*mu;tokens+=job[y].len;two++;}
      ++hits;
      int v=y?y:x;auto&dest=to.cells[q];dest.tokens=tokens;
      int z=dest.head;while(z!=-1&&to.states[z].last!=v)z=to.states[z].next;
      if(z<0){
       if(to.labels>=A)return;
       z=to.labels++;to.states[z]={(double)-1e110,(short)v,(short)dest.head};dest.head=z;
      }
      if(best>to.states[z].value){
       to.states[z].value=best;path[k][z]={(short)from,(short)x,(short)y};
      }
     };
     for(int j=0;j<(skip==1?2:3);j++){
      int b=Layer::bucket(old.hash,j);
      for(int q=to.first[j][b];q;q=to.next[j][q]){
       auto&v=to.cells[q];U h=old.hash^v.hash;
       if(j&&((h&4095U)==0||(j==2&&!(h&0xfff000U))))continue;
       int sum=v.sum-old.sum;
       if(skip==1){
        if(sum<=0||sum>n||tag[sum]!=h)continue;
        visit(q,sum,0);
       }else{
        if(sum<3||sum>=2*n)continue;
        int x=pairs[sum][(h>>36)&1023],y=sum-x;if(!x||(tag[x]^tag[y])!=h)continue;
        visit(q,x,y);visit(q,y,x);
       }
      }
     }
    }
   }
   steps+=to.labels;
   int u=answer.p[k-1],w=k<n?answer.p[k]:0;
   ref+=cash(edge[k>1?answer.p[k-2]:0][u],rate)-tok*job[u].rate*mu;tok+=job[u].len;
   for(int i=to.cells[target].head;i>=0;i=to.states[i].next){
    auto&z=to.states[i];
    double improvement=z.value-ref+cash(edge[z.last][w],rate)-cash(edge[u][w],rate);
    if(improvement>high){high=improvement;last=i;at=k;}
   }
  }
  if(at>0){
   int seq[M];copy_n(answer.p,n,seq);int k=at;
   while(k>0){auto x=path[k][last];last=x.prev;if(x.y)seq[--k]=x.y;seq[--k]=x.x;}
   answer.evaluate(seq);
  }
  if(trace)fprintf(stderr,"dp %.5f samples %d reached %lld pairs %lld labels %lld improvement %.9f\n",elapsed()-t0,count,hits,two,steps,points(answer.score)-points(baseline));
 }
} library;
