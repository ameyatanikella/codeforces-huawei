static void focus(State&s,RNG&r,double deadline){
 if(N<30||elapsed()>=deadline)return;
 int scheme=atoi(envs("MODE","1"));
 int n0=(scheme&3)==0?36:(scheme&3)==1?66:(scheme&3)==2?110:170;
 int steps=scheme&4?768:256;
 scal=.001+38*min(.01,s.invQG);
 weightR=.94;limitR=.5;pruneR=.72;
 timeoutR=11;caution=.46;invK=stepK=5;nextK=30;
 int rep=0,nwin=0;double adj=0;
 static double priceEdge[505][505];
 static int buf[505][32];
 static int marks[505];
 fill_n(marks,N,0);
 for(int u=0;u<N;u++)for(int v=0;v<N;v++)priceEdge[u][v]=(sv(u,v)*s.invQG-.002*rv(u,v)-.68*bid[v]-.075*tax[u][v])/scal;
 while(elapsed()<deadline){
  s=BEST;
  int n=min(N,n0/2+r.range(n0)),l=r.range(N-n+1);
  if(r.range(4)==0)l=r.range(2)?0:N-n;
  int h=l+n;
  double f=s.F();
  // Relative order across the cut is frozen, including any arcs spanning it.
  for(int i=l;i<h;i++){
   int u=s.p[i],len=0;
   double ks[13];int*row=PREF.data()+u*24;
   for(int j=l;j<h;j++){
    int v=s.p[j];
    if(weight[u][v]<-100)continue;
    double dis=min(WindowPenalty::distance(u,j-(i<j)),WindowPenalty::distance(v,i+(i<j)));
    double rank=priceEdge[u][v]-.12*min(5.,dis)-.16*abs(i-j)/n;
    if(len==12&&ks[11]>=rank)continue;
    int k=min(len,11);
    while(k&&ks[k-1]<rank)ks[k]=ks[k-1],row[k]=row[k-1],--k;
    ks[k]=rank;row[k]=v;if(len<12)++len;
   }
   PREFN[u]=len;
   for(int j=0;j<32;j++)buf[u][j]=len?row[slotsQ[len][j]]:u;
  }
  winL=l;winH=h;
  WindowPenalty w;
  fill_n(w.multiplier,N,1);w.init(s);
  int last[505],ctr=0;
  for(int i=l;i<h;i++)last[s.p[i]]=s.at(i+1);
  double field=scal*(scheme&16?.07:.035);
  int rounds=steps*n/1024;
  int budget=rounds*1024;
  int accepted=0;
  for(int batch=0;batch<rounds;batch++){
   if((batch&3)==0&&elapsed()>=deadline)break;
   double t=double(batch)/max(1,rounds-1);
   int changed=0;
   for(int i=l;i<h;i++){
    int u=s.p[i];changed+=s.at(i+1)!=last[u];last[u]=s.at(i+1);
   }
   if(batch){
    double target=.36*pow(.13,t);
    adj=clamp(adj+clamp(.19*log((target*n+.5)/(changed+.5)),-.19,.19),-2.,.66);
   }
   double temp=field*exp(adj)*pow(.37,t);
   extension=temp*3;
   double fee=(.024+.43*t*t)*scal;
   ++tick;
   for(int z=0;z<1024;z++){
    uint64_t b=r.next();
    int x=l+int(uint64_t(uint32_t(b))*n>>32);
    int u=s.p[x],y;
    if((b>>32&7)==0)y=l+((b>>48)*n>>16);
    else y=s.pos[buf[u][(b>>36)&31]];
    if(x==y||x+1==y)continue;
    int a=x+1,c=y,k;
    int len=1+(int((b>>43)&7)*int((b>>46)&7)>>3);
    if((b>>55)&1)k=c+len;
    else k=a-len;
    if(a<c){k=clamp(k,l,h);if(k==a||k==c)continue;}
    else k=clamp(k,c+1,a-1);
    Move m;
    m.a=min(c,min(a,k));m.c=max(c,max(a,k))-1;m.b=a+c+k-m.a-m.c-1;
    if(w.HIK[m.a]+m.c+1-m.b>6||w.LOK[m.b]+m.b-m.a>6)continue;
    deltaBlock(s,m);
    double d=deltaF(s,m,1),coin=temp*coins[(b>>51)&4095],room=d+coin;
    if(room+fee*w.before(m)<-coin*5)continue;
    if(!precedenceBlock(s,m))continue;
    int diff=w.delta(s,m,w.before(m),[](int){return false;});
    if(diff==w.forbidden)continue;
    if(room>diff*fee)turn(s,w,m,diff);
    else{
     prevDepth=5;
     if(!(scheme&8)||room+5*coin<diff*fee||!chainStep(s,w,m,room,1.,fee,prevDepth))continue;
    }
    ++accepted;if(!w.total)offerBest(s);
   }
  }
  rep++;nwin+=BEST_F>f+1e-12;
 }
 winL=0;winH=N;
 s=BEST;
 fprintf(stderr,"trials %d wins %d adjustment %.4f\n",rep,nwin,adj);
}
