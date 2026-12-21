struct PriceWalk{
 int hits[506][506],prev[505][24],count[505],out[505][24],num[505];
 int penalty(int a,int b)const{return hits[a+1][b+1];}
 void solve(State&s,RNG&r,double end){
  if(s.cost>B||N<4)return;
  edgePrices(1./max(1.,Qsum+s.G));makeCandidates();
  for(int i=0;i<N;i++){
   int q[505],nc=0;
   for(int j=0;j<N;j++)if(weight[j][i]>-100)q[nc++]=j;
   int k=min(24,nc);
   partial_sort(q,q+k,q+nc,[&](int x,int y){return weight[x][i]-res[x]>weight[y][i]-res[y];});
   count[i]=k;copy(q,q+k,prev[i]);
   num[i]=int(preferred[i].size());copy(preferred[i].begin(),preferred[i].end(),out[i]);
  }
  const double unit=.002+100./max(1.,Qsum+s.G);
  double toll=unit*atof(envs("GUIDE",".075"));
  unsigned fourRate=atoi(envs("FOUR","115"));
  int length=atoi(envs("LENGTH","7"));
  int patience=atoi(envs("DELAY","1800"));
  int batch=atoi(envs("BATCH","12"));
  int pressureCount=0,accept=0;
  int weak[505],weakN=0;
  int stale=0,wait=0;
  long it=0;
  auto pick=[&](int n){return r.range(r.range(n)+1);};
  auto expose=[&](){
   pair<double,int>score[505];
   for(int i=0;i+1<N;i++){
    int a=s.p[i],b=s.p[i+1];
    double loss=.15*unit+res[a]+bid[b]-sv(a,b)*s.invQG+.002*rv(a,b)+.05*tax[a][b];
    score[i]={-loss*(.86+.28*r.uni())/(1.+penalty(a,b)),a};
   }
   weakN=min(batch,N-1);
   nth_element(score,score+weakN-1,score+N-1);
   for(int j=0;j<weakN;j++){
    int a=score[j].second,b=s.p[s.pos[a]+1];
    weak[j]=a;hits[a+1][b+1]++;
   }
  };
  int window[505]={};
  bool hard=getenv("STRICT");
  int violation=0;
  double wmul=unit*.018;
  while(true){
   if(!(++it&4095)&&elapsed()>=end)break;
   if(++stale>=patience){
    stale=0;pressureCount++;expose();
    if(pressureCount%90==0){
     for(int i=0;i<=N;i++)for(int j=0;j<=N;j++)hits[i][j]=hits[i][j]*3/4;
    }
    if(++wait>160){
     s=BEST;violation=0;fill_n(window,N,0);wait=0;weakN=0;wmul=unit*.018;
    }
    if(violation)wmul=min(wmul*1.25,unit);
    else wmul=max(unit*.018,wmul*.92);
   }
   unsigned bits=r.next();
   int u=(weakN&&(bits&3)==0)?weak[r.range(weakN)]:r.range(N);
   if(!num[u])continue;
   int i=s.pos[u]+1,j;
   if((bits&28)==0)j=r.range(N);
   else j=s.pos[out[u][pick(num[u])]];
   if(i==j||i==j+1)continue;
   if(((bits>>11)&255)<fourRate){
    int a=min(i,j),c=max(i,j),k=c-a;
    if(k<2)continue;
    int l=1+r.range(1+r.range(length)),m=(bits&256)?l:1+r.range(1+r.range(length));
    int b=a+l,d=c+m;
    if(bits&64)b=a,d=c,a-=l,c-=m;
    if(a<0||b>=c||d>N)continue;
    int st=s.p[a],en=s.p[c];
    if(a+d-b>hi[st]+6||a<lo[en]-6)continue;
    Move move;move.type=2;move.a=a;move.b=b;move.j=c;move.c=d-1;
    auto cross=[&](int h,int k){
     int x=s.at(h-1),y=s.at(k-1),v=s.at(h),w=s.at(k);
     uint32_t old1=sr(x,v),old2=sr(y,w),r1=sr(x,w),r2=sr(y,v);
     move.dGi+=int((r1&131071)+(r2&131071))-int((old1&131071)+(old2&131071));
     move.dEi+=int((r1>>17)+(r2>>17))-int((old1>>17)+(old2>>17));
     return penalty(x,v)+penalty(y,w)-penalty(x,w)-penalty(y,v);
    };
    int h=cross(a,c)+cross(b,d);
    move.dC=(s.PO[d]-s.PO[b])*(s.PP[c]-s.PP[a])-(s.PP[d]-s.PP[b])*(s.PO[c]-s.PO[a]);
    if(s.cost+move.dC>B)continue;
    double plus=deltaF(s,move,1)+toll*h;
    if(plus+wmul*violation<=1.e-11)continue;
    int diff=0;
    auto valid=[&](int start,int finish,int dx){
     for(int q=start;q<finish;q++){
      int v=s.p[q],at=q+dx;
      int miss=max(0,max(lo[v]-at,at-hi[v]));
      if(miss>(hard?0:6))return false;
      diff+=miss-window[v];
     }
     return true;
    };
    if(!valid(a,b,d-b)||!valid(c,d,a-c)||(m!=l&&!valid(b,c,m-l))||plus-wmul*diff<=1.e-11||!fourPrec(s,move))continue;
    applyMove(s,move);
    violation+=diff;
    if(diff||violation)for(int q=a;q<d;q++){int v=s.p[q];window[v]=max(0,max(lo[v]-q,q-hi[v]));}
    stale=0;accept++;
    if(!violation&&s.F()>BEST_F+1e-12){offerBest(s);wait=0;}
    continue;
   }
   int t;
   if((bits&32)&&i<N&&count[s.p[i]]&&(bits&128)){
    int v=s.p[i];t=s.pos[prev[v][pick(count[v])]]+1;
   }else if((bits&32)&&j>0&&num[s.p[j-1]]){
    int v=s.p[j-1];t=s.pos[out[v][pick(num[v])]];
   }else{
    int len=(bits&256)?1:(bits&512)?2+r.range(5):1+r.range(min(N,30));
    if(i<j)t=(bits&64)?j+len:i-len;
    else t=(bits&64)?i-len:j+len;
   }
   if(t<0||t>N)continue;
   Move m;
   if(i<j){
    if(t>j){m.a=i;m.b=j;m.c=t-1;}
    else if(t<i){m.a=t;m.b=i;m.c=j-1;}
    else continue;
   }else{
    if(t<=j||t>=i)continue;
    m.a=j;m.b=t;m.c=i-1;
   }
   int a=m.a,b=m.b,c=m.c;
   int x=s.p[a],y=s.p[b];
   if(a+c-b+1>hi[x]+6||a<lo[y]-6)continue;
   deltaBlock(s,m);
   if(s.cost+m.dC>B)continue;
   int p=s.at(a-1),q=s.p[b-1],v=s.p[c],z=s.at(c+1);
   int change=penalty(p,x)+penalty(q,y)+penalty(v,z)-penalty(p,y)-penalty(q,z)-penalty(v,x);
   double gain=deltaF(s,m,1)+toll*change;
   if(gain+wmul*violation<=1e-11)continue;
   int dw=0;bool ok=true;
   for(int k=a;k<=c;k++){
    int w=s.p[k],to=k+(k<b?c-b+1:a-b);
    int miss=max(0,max(lo[w]-to,to-hi[w]));
    if(miss>(hard?0:6)){ok=false;break;}
    dw+=miss-window[w];
   }
   if(!ok||gain-wmul*dw<=1e-11||!precedenceBlock(s,m))continue;
   applyBlock(s,m);s.cost+=m.dC;s.Gi+=m.dGi;s.Ei+=m.dEi;s.syncGE();
   violation+=dw;
   if(dw||violation)for(int k=a;k<=c;k++){int w=s.p[k];window[w]=max(0,max(lo[w]-k,k-hi[w]));}
   else for(int k=a;k<=c;k++)window[s.p[k]]=0;
   stale=0;accept++;
   if(!violation&&s.F()>BEST_F+1e-12){offerBest(s);wait=0;}
  }
  fprintf(stderr,"passes %d changes %d moves %ld\n",pressureCount,accept,it);
 }
};
