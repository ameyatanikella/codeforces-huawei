// Force a new left and right partner for an exposed adjacency at once.
// In a three-slot cycle the third string replaces the first, and the
// missing link is attached to a different string at the second slot.
// Every job outside the slots keeps its position. The two alternating
// cycles in the arc cover have to be applied simultaneously.
struct RingFix{
 int plan=0;
 double phase=0;
 long long examined=0,screened=0,checks=0,won[6]={};
 struct Cycle{
  int a[5],n,len;
  Move m;
  int charge;
  double benefit;
  int position(int k)const{
   for(int r=0;r<n;r++)if(unsigned(k-a[r])<unsigned(len))return a[(r+1)%n]+k-a[r];
   return k;
  }
  bool quote(const State&s,const WindowPenalty&w,double price,double pressure,double room,double limit,bool proof){
   auto &p=s.p;
   auto &A=s.PO;auto &H=s.PP;
   m={};m.a=N;
   int dg=0,dr=0;
   double credit=0;
   ll out[5],rate[5],bill=0;
   int before=0;
   for(int k=0;k<n;k++){
    int i=a[k],j=a[k+1==n?0:k+1];
    m.a=min(m.a,i);m.c=max(m.c,i+len-1);
    int l=j?p[j-1]:N,r=j+len<N?p[j+len]:N;
    unsigned t=junction[l][p[i]]+junction[p[i+len-1]][r],b=junction[l][p[j]]+junction[p[j+len-1]][r];
    dg+=int(t&524287)-int(b&524287);dr+=int(t>>19)-int(b>>19);
    if(relief.strength){
     auto &v=relief.rebate;
     credit+=v[l][p[i]]+v[p[i+len-1]][r]-v[l][p[j]]-v[p[j+len-1]][r];
    }
    if(w.total)before+=w.prefix[i+len]-w.prefix[i];
    out[k]=A[i+len]-A[i];rate[k]=H[i+len]-H[i];
    bill+=(A[j]-A[i])*rate[k]-(H[j]-H[i])*out[k];
   }
   // The prefix terms move one block at a time. Replace their double
   // counting of each mobile pair by its actual order change.
   for(int i=0;i<n;i++)for(int j=0;j<i;j++){
    int x=a[i],y=a[j],u=a[i+1==n?0:i+1],v=a[j+1];
    int coef=(u>v)-(u>y)+(v>x)-(y>x);
    bill+=coef*(out[j]*rate[i]-out[i]*rate[j]);
   }
   m.dC=bill;m.dGi=dg;m.dEi=dr;
   benefit=room+deltaF(s,m,1,price)+credit;
   if(!proof&&benefit+pressure*before<=limit)return false;
   charge=-before;
   for(int t=0;t<n;t++){
    int i=a[t],j=a[(t+1==n)?0:t+1];
    for(int k=0;k<len;k++){
     int u=p[i+k],d=w.distance(u,j+k);
     if(d>8)return false;
     charge+=d*w.multiplier[u];
     if(!proof&&benefit-pressure*charge<=limit)return false;
     for(int v:pred[u])if(position(s.pos[v])>=j+k)return false;
     for(int v:succ[u])if(position(s.pos[v])<=j+k)return false;
    }
   }
   benefit-=pressure*charge;
   return true;
  }
  void apply(State&s,WindowPenalty&w)const{
   int saved[9];
   auto p=s.p.data();
   copy_n(p+a[n-1],len,saved);
   for(int i=n-1;i;i--)copy_n(p+a[i-1],len,p+a[i]);
   copy_n(saved,len,p+a[0]);
   s.rebuild(m.a,m.c);s.cost+=m.dC;s.Gi+=m.dGi;s.Ei+=m.dEi;s.syncGE();
   w.update(s,m,charge);
  }
  void verify(const State&s,const WindowPenalty&w,bool ok)const{
   vector<int>p(N);for(int i=0;i<N;i++)p[position(i)]=s.p[i];
   State v;v.init(p);int pay=0;bool valid=true;
   for(int i=0;i<N;i++){
    int u=p[i],d=w.distance(u,i);if(d>8)valid=false;
    if(v.pos[u]!=i)abort();
    for(int z:pred[u])if(v.pos[z]>=i)valid=false;
    pay+=w.multiplier[u]*d;
   }
   if(ok!=valid||s.cost+m.dC!=v.cost||s.Gi+m.dGi!=v.Gi||s.Ei+m.dEi!=v.Ei)abort();
   if(ok){
    if(w.total+charge!=pay)abort();
    State q=s;WindowPenalty h=w;apply(q,h);
    if(q.p!=v.p||q.pos!=v.pos||h.total!=pay||q.PO!=v.PO||q.PP!=v.PP)abort();
   }
  }
 };
 bool search(State&s,WindowPenalty&w,int g,double room,double price,double pressure,int depth){
  if(!plan||!depth||phase>(plan&128?.954:plan&256?.46:.718))return false;
  if((plan&16)&&depth!=prevDepth)return false;
  int u=s.p[g-1],v=s.p[g];
  int width=plan&2?1:plan&4?3:2;
  double best=0;
  Cycle trial{},pick{};
  auto check=[&](int x,int y,int z,int d){
   trial.n=d<0?3:4;
   int l=trial.len;
   if(d>=0&&(d+l>N||abs(x-d)<=l||abs(y-d)<=l||abs(z-d)<=l))return;
   trial.a[0]=x;trial.a[1]=y;trial.a[trial.n-1]=z;
   if(d>=0)trial.a[2]=d;
   ++examined;
   bool proof=(plan&65536)&&!(examined&31);
   bool ok=trial.quote(s,w,price,pressure,room,best,proof);
   if(proof){trial.verify(s,w,ok);++checks;}
   if(!ok||trial.benefit<=best||tide.avoid(s,trial.m,trial.benefit))return;
   auto&m=trial.m;
   array<ll,3> key{s.cost+m.dC,s.Gi+m.dGi,s.Ei+m.dEi};
   for(int h=depth;h<=prevDepth;h++)if(oldKey[h]==key)return;
   ++screened;best=trial.benefit;pick=trial;
  };
  for(int rev=0;rev<2;rev++){
   if((plan&512)&&int(tide.at&1)!=rev)continue;
   for(int pass=0;pass<((plan&8||plan&32)?2:1);pass++){
    int l=trial.len=pass?(plan&32?min(6,rev?coalBwd[u]:coalFwd[v]):2):1;
    if(l<1||(pass&&l==1))continue;
    int x=rev?g-l:g;
    if(x<0||x+l>N)continue;
    for(int a=0;a<min(width,nr[v]);a++){
     int i=s.pos[invQ[v][a]]+1-(rev?l:0);
     if(i<0||i+l>N||abs(x-i)<=l)continue;
     for(int b=0;b<min(width,PREFN[u]);b++){
      int j=s.pos[PREF[u*24+b]&65535]-(rev?l:0);
      if(j<0||j+l>N||abs(x-j)<=l||abs(i-j)<=l)continue;
      int y=rev?j:i,z=rev?i:j;
      if(!(plan&4096))check(x,y,z,-1);
      if(plan&64||plan&4096){
       if(z&&PREFN[s.p[z-1]]){
        int d=s.pos[PREF[s.p[z-1]*24]&65535];
        check(x,y,z,d);
       }
       if(z+l<N&&nr[s.p[z+l]]){
        int d=s.pos[invQ[s.p[z+l]][0]]+1-l;
        if(d>=0)check(x,y,z,d);
       }
      }
     }
    }
   }
   if(best>0&&!(plan&2048))break;
  }
  if(best<=0)return false;
  ++won[pick.n];pick.apply(s,w);return true;
 }
} ringFix;
