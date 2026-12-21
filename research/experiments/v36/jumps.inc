 int depth=atoi(envs("DEP","9")),maxlen=atoi(envs("EXT","26")),bridge=atoi(envs("BRIDGE","3")),extra=atoi(envs("EXTRA","2"));
 double ck=atof(envs("CHECK",".23")),length=atof(envs("LCOST",".005")),late=atof(envs("LATE",".02"));
 struct Arc{int from,to,prev;};
 struct StateJ{Mask rem;unsigned hash;int last,at;double g;};
 struct Proposal{
  double value,grade;unsigned hash;int src;short begin,end;
  bool operator<(const Proposal&x)const{return grade>x.grade;}
 };
 int spare[M][M],early[M][M];
 unsigned keys[M];
 Arc path[32][W];StateJ act[W],tmp[W];
 Proposal store[W*80];
 int part(Mask x,int a){
  if(a<64){U64 z=~x.a&(~0ULL<<a);if(z)return __builtin_ctzll(z);a=64;}
  return 64+__builtin_ctzll((~x.b)&(~0ull<<(a-64)));
 }
 void scan(State&s,RNG&rng,int l,int r,bool rev,double stop){
  prepare(s,rng,l,r,rev);
  int m=units;
  for(int i=0;i<m;i++){
   keys[i+1]=keys[i]^key[i];int slack=1000,end=1000;
   for(int j=i;j<m;j++){
    spare[i][j+1]=slack=min(slack,job[j].late-j);
    early[i][j+1]=end=min(end,job[j].late);
   }
  }
  int n=1,best=-1;double high=1.e-12;
  StateJ*x=act,*y=tmp;
  x[0]={prefix(m),0,m,0,0};calls++;
  double rent=fee*unit*(.45+rng.uni()*1.10),shake=noise*unit*1.8*rng.uni(),bias=length*unit,L=late*unit;
  int ix=0;Arc take{};Mask suffix{};
  for(int k=0;k<depth&&n;k++){
   int count=0;
   ++generation;
   for(int j=0;j<n;j++){
    if(!(j&15)&&elapsed()>=stop)return;
    visits++;
    auto&t=x[j];auto a=t.rem;
    int begin=t.at,last=t.last;double f=t.g;
    Mask heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))};
    int gaps=heads.count();
    Mask opt=(heads|job[last].pref)&a;
    int p0=heads.first();
    for(int j=1;j<=extra&&p0+j<m;j++)if(a.has(p0+j))opt.mark(p0+j);
    // Joining a piece to its old predecessor would just extend the previous piece.
    opt.del(last==m?0:last+1);
    ll O=0,P=0;
    int due=1000;
    Mask remain=a;
    int prev=p0;
    while(opt){
     int b=opt.pop();
     if(job[b].early>begin||job[b].late<begin)continue;
     while(prev<b){
      int end=min(b,part(remain,prev));
      O+=po[end]-po[prev];P+=pp[end]-pp[prev];due=min(due,early[prev][end]);
      remain=remain&Mask{~prefix(end).a,~prefix(end).b};
      prev=remain.first();
     }
     if(due<=begin)break;
     int bound=min({part(a,b),b+maxlen,b+due-begin});
     Mask past=a&prefix(b);
     int start=(b&&a.has(b-1))?1:0;
     double h=f+value[last][b];
     int cost=0;
     for(int e=b;e<bound;e++){
      int pos=begin+(e-b);auto&z=job[e];
      if(z.early>pos||z.late<pos||bool(z.pred&past))break;
      checked++;
      int c=e+1,at=pos+1;
      int g=gaps+start+int(a.has(c))-1;
      if(g>cap)continue;
      double x=h-((po[c]-po[b])*P-(pp[c]-pp[b])*O)*INV_B;
      if(x<-unit*(1.6+g*.55))continue;
      Mask cur=a&Mask{(~prefix(c).a)|prefix(b).a,(~prefix(c).b)|prefix(b).b};
      double close=0;bool legal=true;
      if(g<=bridge){
       int tail=e,u=at;
       for(Mask z=cur;z;){
        int aa=z.first(),bb=part(z,aa);
        close+=value[tail][aa];
        if(u-aa>spare[aa][bb]){legal=false;break;}
        u+=bb-aa;tail=bb-1;
        Mask cut=prefix(bb);z=z&Mask{~cut.a,~cut.b};
       }
       if(legal){
        close+=value[tail][m];joined++;
        if(x+close>high)high=x+close,best=k,ix=j,take={b,c,j},suffix=cur;
       }
      }
      if(!cur||k+1>=depth)continue;
      if(g==1&&cur.first()==at&&e==at-1)continue;
      double rank=x-g*rent+shake*shock[rng.next()&65535]-bias*(c-b)-L*(at-begin);
      if(ck&&g<=bridge&&legal)rank+=ck*max(-unit,min(.5*unit,close));
      if(sub)rank+=sub*min(unit,share[e]+(rev?res[job[c].from]:bid[job[c].from])-prior[c]);
      unsigned hash=t.hash^keys[c]^keys[b];int cell=(hash+key[e]*37591u)>>16;
      if(tab[cell]==generation&&store[loc[cell]].hash==hash&&store[loc[cell]].end==c){
       auto&o=store[loc[cell]];if(o.value>=x)continue;
       o={x,o.grade+x-o.value,hash,j,(short)b,(short)c};
      }else{
       tab[cell]=generation;loc[cell]=count;
       store[count++]={x,rank,hash,j,(short)b,(short)c};
       if(count==W*80)goto full;
      }
     }
    }
   }
   full:
   n=min(count,width);
   if(count>n)nth_element(store,store+n,store+count);
   for(int j=0;j<n;j++){
    auto&q=store[j];int i=q.begin,c=q.end;
    path[k][j]={i,c,q.src};
    auto&t=x[q.src];
    Mask a=t.rem&Mask{~prefix(c).a|prefix(i).a,~prefix(c).b|prefix(i).b};
    y[j]={a,q.hash,c-1,t.at+c-i,q.value};
   }
   swap(x,y);
  }
  if(best>=0){
   Arc chosen[32];chosen[best]=take;
   for(int k=best-1;k>=0;k--){auto z=path[k][ix];chosen[k]=z;ix=z.prev;}
   auto p=s.p;int a=rev?r-1:l;
   auto emit=[&](int i){p[a]=s.p[job[i].at];a+=rev?-1:1;};
   for(int k=0;k<=best;k++)for(int j=chosen[k].from;j<chosen[k].to;j++)emit(j);
   while(suffix)emit(suffix.pop());
   if(!validOrder(p))abort();
   if(fullCost(p)<=B&&scoreF(p)>s.F()+1e-12)s.init(p),offerBest(s),won++;
  }
 }
