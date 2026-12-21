// Features of an unused transition u->v. Values are standardized by
// the natural scale of one gain or exposure change on this instance.
struct LinkMap{
 static constexpr int W=20,F=36;
 using Vec=array<float,F>;
 double rec=0,p=0;
 float price[505][W],raw[505][505],f[505][505];
 int lo1[505],hi1[505],first[505],last[505];
 struct Min2{
  float val=-1e6,other=-1e6;int arg=-1;
  void add(float x,int v){
   if(x>val)other=val,val=x,arg=v;
   else if(x>other)other=x;
  }
  float margin(float x,int v)const{return clamp(x-(arg==v?other:val),-.65f,.65f);}
 } row[505],col[505],alt[505],rev[505];
 void prep(const State&s){
  rec=1./(.001+38*min(.01,s.invQG));p=INV_B*rec;
  for(int u=0;u<N;u++){
   row[u]=col[u]=alt[u]=rev[u]=Min2();
   int a=lo[u],b=hi[u];
   for(int v:pred[u])a=max(a,s.pos[v]+1);
   for(int v:succ[u])b=min(b,s.pos[v]-1);
   lo1[u]=a;hi1[u]=b;
   first[u]=s.at(s.pos[u]-1);last[u]=s.at(s.pos[u]+1);
   float low=1e20;
   for(int t=0;t<W;t++){
    int i=t*N/W,j=(t+1)*N/W-1;
    int k=clamp(s.pos[u],i,j);
    int d=max({0,a-j,i-b});
    double h=(s.PO[k]*PIN[u]-s.PP[k]*O[u])*p;
    double fee=.18*min(d,7)+.19*min(11,max({0,lo[u]-j,i-hi[u]}));
    low=min(low,price[u][t]=h+fee);
   }
   for(int t=0;t<W;t++)price[u][t]-=low;
  }
  for(int u=0;u<N;u++)for(int v=0;v<N;v++){
   if(weight[u][v]<-10.)continue;
   float q=raw[u][v]=rec*(sv(u,v)*s.invQG-.002*rv(u,v));
   float g=f[u][v]=q-rec*(res[u]+bid[v]);
   row[u].add(g,v);col[v].add(g,u);
   if(last[u]!=v)alt[u].add(g,v),rev[v].add(g,u);
  }
 }
 Vec get(const State&s,int u,int v)const{
  Vec x{};
  int i=s.pos[u],j=s.pos[v],a=first[v],b=last[u];
  float g=f[u][v],z=raw[u][v],h=a<0?0:f[a][v],d=b<0?0:f[u][b];
  float di=abs(i+1-j),ds=di/N;
  int l=max(lo[u],lo[v]-1),r=min(hi[u],hi[v]-1);
  int gap=max(0,max(lo1[u],lo1[v]-1)-min(hi1[u],hi1[v]-1));
  int dv=max({0,lo[v]-i-(i<j),i+(i<j)-hi[v]}),du=max({0,lo[u]-j+(i<j),j-(i<j)-hi[u]});
  int pv=max({0,lo1[v]-i-(i<j),i+(i<j)-hi1[v]}),pu=max({0,lo1[u]-j+(i<j),j-(i<j)-hi1[u]});
  float cu=clamp((PIN[u]*(s.PO[j]-s.PO[i])-O[u]*(s.PP[j]-s.PP[i]))*p,-.6,2.);
  float cv=clamp((PIN[v]*(s.PO[i+(i<j)]-s.PO[j])-O[v]*(s.PP[i+(i<j)]-s.PP[j]))*p,-.6,2.);
  float joint=1.8;
  for(int t=0;t<W;t++)joint=min(joint,price[u][t]+price[v][t]);
  x[0]=g;x[1]=z;x[2]=max(g,0.f);x[3]=min(1.,tax[u][v]*rec);
  x[4]=h;x[5]=d;x[6]=min(h,d);x[7]=ds;
  x[8]=min(di/18,1.f);x[9]=i>j;x[10]=(di<=4);
  x[11]=min(.6,.04*du);x[12]=min(.6,.04*dv);
  x[13]=min(cu+.09*du,min(cv+.09*dv,1.));
  x[14]=cu;x[15]=cv;x[16]=min(cu,cv);
  x[17]=min(.8,.06*pu);x[18]=min(.8,.06*pv);x[19]=min(.75,.07*gap);
  x[20]=min(cu+.08*pu,min(cv+.08*pv,1.));
  x[21]=joint;x[22]=min(.2f,joint);
  x[23]=row[u].margin(g,v);x[24]=col[v].margin(g,u);
  x[25]=alt[u].margin(g,v);x[26]=rev[v].margin(g,u);
  x[27]=max(0.f,x[23]);x[28]=max(0.f,x[24]);
  x[29]=float(max(0,r-l))/N;x[30]=rv(u,v);x[31]=a==-1||b==-1;
  x[32]=min(.5,.055*min(pu,pv));x[33]=min(.35,.035*min(du,dv));
  x[34]=clamp(double(O[u]*PIN[v]-PIN[u]*O[v])*p,-.14,.14);
  x[35]=min(1.,max(0.0,(double)gap)/N*4);
  return x;
 }
} linkmap;
