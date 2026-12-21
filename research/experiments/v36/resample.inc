 // Draw through the graph of previously reached prefixes. The score of
 // a state aggregates all path weights. Its parent is a conditional
 // draw, so noise used to draw this parent cannot influence later scores.
 double nextDraw=atof(envs("OPEN",".357"));
 double drawSpan=atof(envs("EACH",".026")),heat=atof(envs("SOAK","1.1"));
 int lines=atoi(envs("RECENT","99")),step=atoi(envs("LAG","1"));
 int rounds=0,edits=0;ll pushed=0,support=0;
 double gain=0.,seconds=0.;
 void draw(State&s,WindowPenalty&w,RNG&rng,double temp,double price,double fine,double stop){
  if(n<12)return;
  ++rounds;
  double h=heat*temp;
  int from[M],layer[M],last[M];int m=0;
  for(int i=n-1;i>=0&&m<lines;i-=step)from[m++]=i;
  copy_n(s.p.data(),N,p[n]);from[m++]=n;
  fill_n(last,m,1);fill_n(bits,m,0);
  static int seen[65536],pairs[65536],tick;
  Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];
  x->init();x->cells[x->add(0)].head=0;u[0]={N,-1,0};
  double slope=.001*s.invQG,rate=price*INV_B;
  int idx=-1;
  for(int k=0;k<N;k++){
   if(!(k&15)&&elapsed()>stop)return;
   y->init();++tick;
   int q=0;
   for(int a=m-1;a>=0;--a){
    int z=p[from[a]][k];int f=last[a];
    last[a]=layer[a]=y->add(bits[a]^=key[z]);
    Set&src=x->cells[f];
    if(src.head<0)continue;
    int loss=w.distance(z,k);if(loss>8)continue;
    unsigned id=(f<<10)+z,b=(id*2654435769u)>>16;
    if(seen[b]==tick&&pairs[b]==int(id))continue;
    seen[b]=tick;pairs[b]=id;
    double val=-1.e30,high=-1.e30;int parent=-1;
    for(int j=src.head;j>=0;j=u[j].next){
     uint32_t d=junction[u[j].tail][z];
     double a=u[j].score+(d&524287)*slope-(d>>19)*.000002;
     if(u[src.head].next<0){val=a;parent=j;break;}
     double f=a+h*shock[rng.next()&65535];
     if(f>high)high=f,parent=j;
     double t=abs(a-val)/h;
     val=max(a,val);
     if(t<22.)val+=h*log1p(exp(-t));
    }
    val-=src.tokens*PIN[z]*rate+loss*w.multiplier[z]*fine;
    Set&dst=y->cells[layer[a]];dst.tokens=src.tokens+O[z];
    choice[k][q]={(short)z,(short)parent};
    v[q]={z,dst.head,val};dst.head=q++;
   }
   if(q==0)return;
   support+=q;
   if(k==N-1){
    double high=-1.e30;
    for(int j=0;j<q;j++){
     double z=v[j].score+h*shock[rng.next()&65535];
     if(z>high)high=z,idx=j;
    }
   }
   swap(x,y);swap(u,v);
  }
  if(idx<0)return;
  auto path=s.p;
  int rank[505],sum=0,difference=0;
  fill_n(rank,N,-1);
  for(int i=N-1;i>=0;i--){
   auto link=choice[i][idx];idx=link.prev;
   int a=path[i]=link.v;
   if(rank[a]>=0)return;
   rank[a]=i;
   for(int v:succ[a])if(rank[v]<0)return;
   int dev=w.distance(a,i);if(dev>8)return;
   sum+=dev*w.multiplier[a];difference+=path[i]!=s.p[i];
  }
  if(!difference)return;
  ll cost=fullCost(path);if(cost>B)return;
  edits++;pushed+=difference;
  gain+=scoreF(path)-s.F()-(cost-s.cost)*(price-1.)*INV_B-fine*(sum-w.total);
  s.init(path);w.init(s);w.total=sum;
  if(sum)for(int k=0;k<N;k++)w.prefix[k+1]=w.prefix[k]+w.D[k];
  if(!sum)offerBest(s);
 }
