// Join any directed pair at a gap in between, including when the two
// endpoints must pass each other. From L X Y R the two possible orders
// are X L R Y and X R L Y. Inside each piece the order stays unchanged.
struct Bow{
 int mask=0;
 ll tries[2]{},choices[2]{},scan[2]{},wins[2]{},checks[2]{},newBest[2]{},seen=0;
 void init(){mask=atoi(envs("MODE","0"));}
 void show(long it,long ac){
  for(int i=0;i<2;i++)
   fprintf(stderr,"bow %d %ld %ld %d %lld %lld %lld %lld %lld %lld\n",mask,it,ac,i,tries[i],choices[i],scan[i],wins[i],checks[i],newBest[i]);
 }
 int select(const State&s,int i,int j,bool end,int n,double price){
  auto edge=[&](int a,int b){
   if(a==N||b==N)return 0.;
   unsigned z=junction[a][b];
   return (z&524287)*s.invQG*.001-(z>>19)*.000002-res[a]-bid[b];
  };
  int k=end?i:j;
  int goal=(i+j)/2;
  int other=end?(i==N?N:s.p[i]):(j?s.p[j-1]:N);
  double best=-1.e80;int h=1;
  for(int w=1;w<=n;w++){
   int p=k+(end?-w:w);
   int a=p?s.p[p-1]:N,b=p<N?s.p[p]:N;
   ll x=(s.PO[goal]-s.PO[k])*(s.PP[p]-s.PP[k])-(s.PP[goal]-s.PP[k])*(s.PO[p]-s.PO[k]);
   double raw=(end?edge(a,other):edge(other,b))-edge(a,b)+(end?1.:-1.)*price*INV_B*x;
   if(raw>best)best=raw,h=w;
  }
  return h;
 }
 bool go(State&s,WindowPenalty&w,RNG&r,double invT,double price,double pressure){
  int u=r.range(N);
  if(BADN&&r.range(3)==0)u=BADA[r.range(BADN)];
  int v=tableQ[u][r.range(32)]&65535;
  if(r.range(3)==0&&nr[u]){v=u;u=invQ[v][r.range(min(nr[v],5))];}
  if((mask&16)&&recent.count&&r.range(3)){
   int t=r.range(recent.count);v=recent.next[u][t];
   if(v<0||s.at(s.pos[u]+1)==v)v=recent.next[u][recent.alternative(u,t,r.range(256))];
   if(v<0)return false;
  }
  int i=s.pos[u]+1,j=s.pos[v];
  bool rev=i>j;
  tries[rev]++;
  if((rev&&!(mask&1))||(!rev&&(mask&2)))return false;
  if(rev?i-j<4:j-i<2)return false;
  int bound=mask&4?2:mask&8?10:archLen;
  int l=min(i,1+r.range(bound)),q=min(N-j,1+r.range(bound));
  if(r.range(2))l=coalBwd[u];
  if(r.range(2))q=coalFwd[v];
  int cap=rev?i-j-3:N;
  if(mask&32){
   if(!(mask&64)||r.range(2))l=select(s,i,j,true,min({i,bound,cap}),price);
   if(!(mask&64)||r.range(2))q=select(s,i,j,false,min({N-j,bound,cap}),price);
  }
  int a=rev?j:i-l,b=rev?j+q:i,c=rev?i-l:j,d=rev?i:j+q;
  if(a<0||d>N||b+2>c)return false;
  int shift=rev?l-q:0;
  int pad=mask&128?0:mask&256?8:5;
  int lo0=max({b+1,lo[u]+1-pad-shift,lo[v]-pad-shift}),hi0=min({c-1,hi[u]+1+pad-shift,hi[v]+pad-shift});
  if(hi0<lo0)return false;
  choices[rev]++;
  ll L=s.PO[b]-s.PO[a],R=s.PO[d]-s.PO[c],P=s.PP[b]-s.PP[a],Q=s.PP[d]-s.PP[c];
  int x=s.p[a],y=s.p[d-1],m0=a?s.p[a-1]:N,n0=d==N?N:s.p[d],f=s.p[b],t=s.p[c-1];
  int to=rev?s.p[c]:x,from=rev?s.p[b-1]:y;
  unsigned add=junction[m0][f]+junction[t][n0]+junction[u][v];
  unsigned sub=junction[m0][x]+junction[s.p[b-1]][f]+junction[t][s.p[c]]+junction[y][n0];
  double temp=(mask&512?.68:mask&1024?2.1:archHeat)/invT;
  double best=0;
  Pivot::Pick ans;
  double ticket=mask&2048?coins[r.next()&4095]*temp:0.;
  auto no=[](int){return false;};
  for(int h=lo0;h<=hi0;h++){
   int k=s.p[h-1],z=s.p[h];
   unsigned A=add+junction[k][to]+junction[from][z],C=sub+junction[k][z];
   Move m;m.a=a;m.b=b;m.j=c;m.c=d-1;
   m.dGi=int(A&524287)-int(C&524287);m.dEi=int(A>>19)-int(C>>19);
   m.dC=(s.PO[h]-s.PO[b])*P-(s.PP[h]-s.PP[b])*L+(s.PP[c]-s.PP[h])*R-(s.PO[c]-s.PO[h])*Q+(rev?R*P-L*Q:0);
   double credit=ticket>0?ticket:coins[r.next()&4095]*temp;
   double raw=m.dGi*s.invQG*.001-m.dEi*2.e-6-m.dC*price*INV_B+credit;
   int change=-w.before(m);
   scan[rev]++;
   bool audit=(mask&65536)&&((++seen&127)==0);
   if(!audit&&raw-pressure*change<=best)continue;
   bool ok=w.freeAll||(w.run(a,b-1,h-b+(rev?d-c:0),change,no)&&w.run(c,d-1,h-c-(rev?b-a:0),change,no)&&
                       w.run(b,h-1,a-b,change,no)&&w.run(h,c-1,d-c,change,no));
   if(!audit&&!ok)continue;
   double diff=deltaF(s,m,1,price)+credit-pressure*change;
   if(!audit&&diff<=best)continue;
   Move p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;
   bool legal=precedenceBlock(s,p)&&precedenceBlock(s,p2);
   if(rev&&legal)for(int t0=a;t0<b;t0++)for(int y0:succ[s.p[t0]])if(s.pos[y0]>=c&&s.pos[y0]<d)legal=false;
   if(audit){
    vector<int> perm;
    auto append=[&](int lo,int hi){perm.insert(perm.end(),s.p.begin()+lo,s.p.begin()+hi);};
    append(0,a);append(b,h);
    if(rev){append(c,d);append(a,b);}else{append(a,b);append(c,d);}
    append(h,c);append(d,N);
    State e;e.init(perm);
    if(e.Gi!=s.Gi+m.dGi||e.Ei!=s.Ei+m.dEi||e.cost!=s.cost+m.dC||e.pos[v]!=e.pos[u]+1)abort();
    int bill=0;bool inside=true,order=true;
    for(int x0=0;x0<N;x0++){
     int pos=e.pos[x0],dist=w.distance(x0,pos);bill+=w.multiplier[x0]*dist;
     if(dist>8)inside=false;
     for(int next:succ[x0])if(pos>=e.pos[next])order=false;
    }
    if(legal!=order||inside!=ok||(ok&&bill!=w.total+change))abort();
    checks[rev]++;
   }
   if(!ok||!legal||diff<=best)continue;
   best=diff;ans={m,h,change,diff,diff};
  }
  if(!ans.mid)return false;
  Pivot::apply(s,w,ans,rev);
  wins[rev]++;
  if(!w.total){
   if(s.F()>BEST_F)newBest[rev]++;
   offerBest(s);
  }
  return true;
 }
} bow;
