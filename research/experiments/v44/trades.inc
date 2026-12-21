// Exchange equal-length runs across separated regions, allowing an
// independent reinsertion point within every receiving region.
struct Trade {
 struct Arc{double value; int target,at;};
 struct Leg{int i,from,to,left,right; ll dO,dP;};
 int h,span,wide,limit,mode;
 ll o[505],p[505];
 int lo0[505],hi0[505],badL[506],badR[506];
 double joins[505],lost[505],score[505][505],sl[505],sr0[505];
 int land[505][505],degree[505],cand[505][505];
 Leg visited[12],chosen[12];
 int bestlen=0,besth=0;
 double top=0;
 long long trials[12]={},positive[12]={},success[12]={},arcs=0,checks=0;
 double gain[12]={};
 vector<int> ans;
 double scoreEdge(int a,int b,const State&s)const{return sv(a,b)*s.invQG-.002*rv(a,b);}
 void prep(const State&s){
  auto val=[&](int a,int b){return scoreEdge(s.at(a),s.at(b),s);};
  const int m=N-h+1;
  for(int i=0;i<N;i++){
   int v=s.p[i];
   badL[i+1]=badL[i]+(i-h<lo[v]);
   badR[i+1]=badR[i]+(i+h>hi[v]);
   joins[i]=val(i-1,i);
  }
  joins[N]=0;
  for(int i=0;i<m;i++){
   o[i]=s.PO[i+h]-s.PO[i];p[i]=s.PP[i+h]-s.PP[i];
   lo0[i]=0;hi0[i]=N-h;
   for(int k=0;k<h;k++){
    int v=s.p[i+k];
    lo0[i]=max(lo0[i],lo[v]-k);hi0[i]=min(hi0[i],hi[v]-k);
   }
   lost[i]=val(i-1,i+h)-joins[i]-joins[i+h];
  }
  for(int a=0;a<m;a++){
   int low=lo0[a],high=hi0[a];
   for(int g=low;g<=min(N,high+h);++g){
    sl[g]=val(g-1,a)+val(a+h-1,g)-joins[g]
          -((s.PO[g]-s.PO[a])*p[a]+(s.PP[a+h]-s.PP[g])*o[a])*INV_B;
   }
   double mx=-1e90;int nr=0;Arc row[505];
   for(int i=0;i<m;i++){
    score[a][i]=-1.e50;
    if(i<low-span||i>high+span||abs(i-a)<=h)continue;
    double best=-1.e50;int r=-1;
    if(low<=i&&i<=high){
      best=val(i-1,a)+val(a+h-1,i+h)-joins[i]-joins[i+h]
           -((s.PO[i]-s.PO[a])*p[a]+(s.PP[a+h]-s.PP[i+h])*o[a])*INV_B;
      r=i;
    }
    for(int g=max(low,i-span);g<=min(high,i-1);g++){
     if(badR[i]!=badR[g])continue;
     double z=sl[g]+lost[i]+double(p[i]*o[a])*INV_B;
     if(z>best)best=z,r=g;
    }
    for(int g=max(low,i+1);g<=min(high,i+span);g++){
     if(badL[g+h]!=badL[i+h])break;
     double z=sl[g+h]+lost[i]+double(o[i]*p[a])*INV_B;
     if(z>best)best=z,r=g;
    }
    if(r<0||min(abs(r-a),abs(i-a))<=h||(i-a)*(r-a)<0)continue;
    land[a][i]=r;score[a][i]=best;
    row[nr++]={best,i,r};mx=max(mx,best);
   }
   arcs+=nr;
   int k=degree[a]=min(wide,nr);
   partial_sort(row,row+k,row+nr,[](Arc a,Arc b){return a.value>b.value;});
   for(int t=0;t<k;t++)cand[a][t]=row[t].target;
  }
 }
 void search(const State&s,int initial,int current,int depth,double value){
  for(int index=depth?-1:0;index<(depth+1>=limit?0:degree[current]);++index){
   int i=index<0?initial:cand[current][index];
   if(index>=0&&i<=initial)continue;
   double raw=score[current][i];
   if(raw<-10)continue;
   int r=land[current][i],l=min(i,r),e=max(i,r)+h;
   if(index>=0&&l<=initial+h)continue;
   ll c=0,do0=o[current]-o[i],dp=p[current]-p[i];int k=0;
   for(;k<depth;k++){
    Leg&t=visited[k];if(t.left<=e&&t.right>=l)break;
    c+=t.left<l?t.dO*dp:do0*t.dP;
   }
   if(k!=depth)continue;
   visited[k]={i,current,r,l,e,do0,dp};
   double total=value+raw-c*INV_B;
   if(index>=0){search(s,initial,i,depth+1,total);continue;}
   int n=depth+1;
   ++trials[n];if(total<1e-11)continue;
   ++positive[n];
   auto q=s.p;
   for(int z=0;z<n;z++){
    auto &w=visited[z];
    if(w.to<w.i)copy(s.p.begin()+w.to,s.p.begin()+w.i,q.begin()+w.to+h);
    else copy(s.p.begin()+w.i+h,s.p.begin()+w.to+h,q.begin()+w.i);
    copy_n(s.p.begin()+w.from,h,q.begin()+w.to);
   }
   ++checks;
   double G,E;fullGE(q,G,E);
   double correct=(G-s.G)*s.invQG-.002*(E-s.E)-(fullCost(q)-s.cost)*INV_B;
   if(abs(correct-total)>1e-9){
    fprintf(stderr,"BUG %.12lf %.12lf h=%d n=%d\n",total,correct,h,n);abort();
   }
   if(!validOrder(q)||fullCost(q)>B)continue;
   double exact=scoreF(q)-s.F();
   if(exact<=1e-12)continue;
   ++success[n];gain[n]=max(gain[n],exact);
   if(exact>top){
    ans=q;top=exact;bestlen=n;besth=h;
    copy_n(visited,n,chosen);
   }
  }
 }
 void go(const State&s){
  span=atoi(envs("RADIUS","10"));wide=atoi(envs("WIDTH","9"));limit=atoi(envs("DEPTH","4"));
  for(h=1;h<=min(N,atoi(envs("LEN","7")));h++){
   prep(s);for(int i=0;i+h<=N;i++)search(s,i,i,0,0.);
  }
  double z=100*exp(s.F())/U;
  for(int k=2;k<=limit;k++)fprintf(stderr,"%d %lld %lld %lld %.10f\n",k,trials[k],positive[k],success[k],z*expm1(gain[k]));
  fprintf(stderr,"trades %lld %lld %d %d %.10f %.6f\n",arcs,checks,besth,bestlen,z*expm1(top),elapsed());
  for(int k=0;k<bestlen;k++)fprintf(stderr,"leg %d %d %d\n",chosen[k].i,chosen[k].from,chosen[k].to);
 }
};
