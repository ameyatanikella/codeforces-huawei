// A cycle exchanges ordered, variable-length packets between disjoint slots.
// While the cycle is open, rate the outstanding packet by its two shadow
// prices. Close it by filling the first gap, then bill the entire route.
struct Exchange{
 struct Packet{int a,b;};
 Packet trail[15];
 int depth,rad,maxlen,tries,breadth;
 double tol,drift,noise;
 int stamp[505]={},now=0;
 int p[505],pos[505],m[15];
 long loops=0,closed=0,wins=0;
 void config(){
  depth=atoi(envs("DEP","6"));maxlen=atoi(envs("LEN","5"));breadth=atoi(envs("BR","6"));
  rad=atoi(envs("RAD","2"));tries=atoi(envs("TRIES","14"));
  tol=atof(envs("TOL","1.0"));noise=atof(envs("NOISE",".10"));drift=atof(envs("DRIFT",".07"));
 }
 bool propose(State&s,WindowPenalty&w,RNG&r,double invT,double price,double pressure){
  ++loops;
  auto edge=[&](int a,int b){if(a<0||b<0)return 0.;auto e=junction[a][b];return (e&524287)*.001*s.invQG-(e>>19)*.000002;};
  int a=r.range(N);
  if(BADN&&r.range(2))a=(s.pos[BADA[r.range(BADN)]]+1)%N;
  int b=min(N,a+1+r.range(maxlen));
  if(r.range(3)==0)b=min(N,a+coalFwd[s.p[a]]);
  trail[0]={a,b};
  double q=coins[r.next()&4095]/invT;
  double val=q;
  ++now;
  auto lock=[&](int l,int h){for(int k=max(0,l-1);k<=min(N-1,h);++k)stamp[k]=now;};
  lock(a,b);
  int low=a,high=b;
  for(int t=1;t<=depth;t++){
   auto [i,j]=trail[t-1];int x=s.p[i],y=s.p[j-1],len=j-i;
   auto credit=[&](int u,int v){return bid[u]+res[v];};
   auto score=[&](int l,int h){
    int u=s.at(l-1),v=s.at(h),first=s.p[l],last=s.p[h-1];
    double g=edge(u,x)+edge(y,v)-edge(u,first)-edge(last,v);
    ll dx=s.PO[j]-s.PO[i]-(s.PO[h]-s.PO[l]),dy=s.PP[j]-s.PP[i]-(s.PP[h]-s.PP[l]);
    double bill=double(dx*(s.PP[N]-s.PP[h])+dy*s.PO[l])*INV_B;
    return g-bill*price+credit(first,last)-credit(x,y);
   };
   if(t>1&&val+score(a,b)>-tol*scal){
    // Sort by original slot. Each slot receives the packet before it
    // in displacement order. The last one is assigned to the first.
    ++closed;
    for(int z=0;z<t;z++){int k=z;while(k&&trail[m[k-1]].a>trail[z].a)m[k]=m[k-1],--k;m[k]=z;}
    int h=low,l=low;
    bool ok=true;
    for(int z=0;z<t;z++){
     int k=m[z];
     for(;l<trail[k].a;l++)p[h++]=s.p[l];
     l=trail[k].b;
     auto pkt=trail[k?k-1:t-1];
     for(int f=pkt.a;f<pkt.b;++f)p[h++]=s.p[f];
    }
    int diff=0;
    ll cost=0,g=0,e=0,sum=s.PO[low];
    int left=s.at(low-1);
    for(int k=low;k<high;k++){
     int u=p[k];pos[u]=k;
     int z=WindowPenalty::distance(u,k);
     if(z>8){ok=false;break;}
     diff+=w.multiplier[u]*z-w.D[k];
     cost+=sum*PIN[u]-s.PO[k]*PIN[s.p[k]];sum+=O[u];
     if(k){uint32_t A=junction[left][u],B=junction[s.p[k-1]][s.p[k]];g+=int(A&524287)-int(B&524287);e+=int(A>>19)-int(B>>19);}
     left=u;
    }
    if(ok){
     if(high<N){uint32_t A=junction[left][s.p[high]],B=junction[s.p[high-1]][s.p[high]];g+=int(A&524287)-int(B&524287);e+=int(A>>19)-int(B>>19);}
     Move tmp;tmp.a=low;tmp.c=high-1;tmp.dGi=g;tmp.dEi=e;tmp.dC=cost;
     if(deltaF(s,tmp,1,price)+q>diff*pressure){
      for(int k=low;k<high&&ok;k++)for(int v:succ[p[k]])if(s.pos[v]<high&&pos[v]<=k){ok=false;break;}
      if(ok){
       copy(p+low,p+high,s.p.begin()+low);s.rebuild(low,high-1);
       s.Gi+=g;s.Ei+=e;s.cost+=cost;s.syncGE();
       w.update(s,tmp,diff);
       ++wins;return true;
      }
     }
    }
   }
   if(t==depth)break;
   int r1=min(nr[x],breadth),r2=min(PREFN[y],breadth);
   int l0=-1,h0=0;
   double best=-1e30,hold=0;
   for(int z=0;z<r1+r2;z++){
    int k=z<r1?s.pos[invQ[x][z]]+1:s.pos[PREF[y*24+z-r1]&65535];
    int L=max({1,len-rad,b-a-rad}),H=min({maxlen,len+rad,b-a+rad});
    for(int size=L;size<=H;size++){
     int l=z<r1?k:k-size,h=l+size;
     if(l<0||h>N||stamp[l]==now||stamp[h-1]==now)continue;
     if(WindowPenalty::distance(x,l)>rad+6||WindowPenalty::distance(y,l+len-1)>rad+6)continue;
     double v=score(l,h);
     double key=v-scal*drift*abs(size-len)+noise/invT*shock[r.next()&65535];
     if(key<=best)continue;
     bool ok=true;
     for(int f=l;f<h;f++)if(stamp[f]==now){ok=false;break;}
     if(!ok)continue;
     for(int f=i;f<j;f++)if(WindowPenalty::distance(s.p[f],l+f-i)>rad+6){ok=false;break;}
     if(ok)best=key,l0=l,h0=h,hold=v;
    }
   }
   if(l0<0||val+hold<-tol*scal)break;
   trail[t]={l0,h0};val+=hold;low=min(low,l0);high=max(high,h0);lock(l0,h0);
  }
  return false;
 }
} exchange0;
