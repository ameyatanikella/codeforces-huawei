struct Meet{
 int calls=0,valid=0,applied=0;
 int span=5,tries=4;
 bool run(State&s,WindowPenalty&w,RNG&r,double invT,double price,double pressure){
  calls++;
  int u=(BADN&&r.range(3)==0)?BADA[r.range(BADN)]:r.range(N);
  int i=s.pos[u]+1;
  if(!PREFN[u])return false;
  int v=PREF[u*24+r.range(1+r.range(min(PREFN[u],16)))]&65535,j=s.pos[v];
  if(i+1>=j)return false;
  int l=max({i,lo[u]-7,lo[v]-8}),h=min({j,hi[u]+9,hi[v]+8});
  if(l>h)return false;
  valid++;
  double best=-coins[r.next()&4095]/invT;
  Pivot::Pick save;
  for(int turn=0;turn<tries;turn++){
   int k=l+r.range(h-l+1);
   if(turn==1)k=l;if(turn==2)k=h;
   int x=s.p[k-1],y=s.p[k];
   auto gain=[&](int x,int y){return int(junction[x][y]&524287);};
   auto risk=[&](int x,int y){return int(junction[x][y]>>19);};
   auto adjust=[&](auto f){return f(u,v)+f(x,y)-f(x,v)-f(u,y);};
   Move z;z.a=i;z.b=i;z.j=j;z.c=j-1;
   z.dGi=adjust(gain);z.dEi=adjust(risk);
   int miss=0;
   for(int b=0;b<2;b++){
    if(k==(b?j:i))continue;
    double high=-1e25;Move chosen;int pen=0;
    for(int t=1;t<=span+1;t++){
     int len=t<=span?t:(b?coalFwd[v]:coalBwd[u]);
     if(!len||(t>span&&len<=span))continue;
     Move m;m.a=b?k:i-len;m.b=b?j:i;m.c=b?j+len-1:k-1;
     if(m.a<0||m.c>=N)continue;
     if(!precedenceBlock(s,m))break;
     deltaBlock(s,m);
     double d=m.dGi*.001*s.invQG-m.dEi*2e-6-m.dC*INV_B*price;
     int old=w.before(m);
     if(d+old*pressure<=high)continue;
     int p=w.delta(s,m,old,[](int){return false;});
     if(p==w.forbidden)continue;
     if(d-p*pressure>high)high=d-p*pressure,chosen=m,pen=p;
    }
    if(high<-1e20){z.a=-1;break;}
    if(b)z.c=chosen.c;else z.a=chosen.a;
    miss+=pen;z.dGi+=chosen.dGi;z.dEi+=chosen.dEi;z.dC+=chosen.dC;
   }
   if(z.a<0)continue;
   double f=deltaF(s,z,1,price)-miss*pressure;
   if(f>best){best=f;save={z,k,miss,f,f};}
  }
  if(!save.mid)return false;
  Pivot::apply(s,w,save);
  ++applied;
  if(getenv("CHECK86")){
   State ref;ref.init(s.p);
   long p=0;
   for(int k=0;k<N;k++){
    int u=s.p[k];p+=WindowPenalty::distance(u,k)*w.multiplier[u];
    if(ref.PP[k]!=s.PP[k]||ref.PO[k]!=s.PO[k])abort();
    for(int v:pred[u])if(s.pos[v]>=k)abort();
   }
   if(s.cost!=ref.cost||s.Gi!=ref.Gi||s.Ei!=ref.Ei||p!=w.total)abort();
  }
  if(!w.total)offerBest(s);
  return true;
 }
};
