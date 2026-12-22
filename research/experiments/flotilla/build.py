from pathlib import Path
s=Path('research/sources/former_names/solver_spinnaker.cpp').read_text()
s=s[:s.index('static void exactBitmaskDP')]+s[s.index('static bool smallSearch'):]
s=s.replace('if(N<=15||elapsed()>=deadline)return;', 'if(elapsed()>=deadline)return;').replace('if(N<=15)exactBitmaskDP(cur,min(TL*0.30,elapsed()+0.6));\n  else exactWindowDP','exactWindowDP')
i=s.index('static void anneal(')
s=s[:i]+'''// Price disjoint equal-length pieces against the current route.
// Hungarian assignment may move many pieces simultaneously. The full
// bill, windows and precedence are evaluated on the realized permutation.
static bool fleet(State&s,WindowPenalty&w,RNG&r,double invT,double price,double pressure){
 int m=1+r.range(4),a[36],n=0;
 bool used[505]={};
 for(int z=0;z<80&&n<36;z++){
  int i=BADN&&z<16?s.pos[BADA[r.range(BADN)]]+1-(r.range(2)?m:0):r.range(N-m+1);
  if(n&&z%3){
   int u=s.at(a[r.range(n)]-1);
   if(u>=0)i=s.pos[tableQ[u][r.range(32)]&65535];
  }
  if(i<0||i+m>N)continue;
  int j=i;while(j<=i+m&&!used[j])j++;
  if(j<=i+m)continue;
  fill(used+i,used+i+m+1,true);a[n++]=i;
 }
 vector<double>v(n*n,-1e9);
 auto f=[&](int x,int y){return sv(x,y)*s.invQG-.002*rv(x,y);};
 for(int h=0;h<n;h++){
  int i=a[h],l=0,b=N-m;
  for(int k=0;k<m;k++){
   int u=s.p[i+k];
   for(int y:succ[u])if(s.pos[y]>=i+m)b=min(b,s.pos[y]-m);
   for(int y:pred[u])if(s.pos[y]<i)l=max(l,s.pos[y]+1);
  }
  for(int t=0;t<n;t++){
   int j=a[t];if(j<l||j>b)continue;
   int z=0,k=0;
   for(;k<m;k++){
    int u=s.p[i+k],d=w.distance(u,j+k);if(d>8)break;
    z+=w.multiplier[u]*d;
   }
   if(k<m)continue;
   ll c=(s.PO[j]-s.PO[i])*(s.PP[i+m]-s.PP[i])-(s.PP[j]-s.PP[i])*(s.PO[i+m]-s.PO[i]);
   v[h*n+t]=f(s.at(j-1),s.p[i])+f(s.p[i+m-1],s.at(j+m))-price*c*INV_B-pressure*z+shock[r.range(65536)]/invT;
  }
 }
 auto p=assignment(v,n,-1);auto o=s.p;
 for(int j=0;j<n;j++)copy_n(s.p.data()+a[p[j+1]-1],m,o.data()+a[j]);
 if(o==s.p)return false;
 State t;t.init(o);if(t.cost>B)return false;
 int z=0;
 for(int i=0;i<N;i++){
  int u=o[i];for(int y:succ[u])if(t.pos[y]<=i)return false;
  z+=w.multiplier[u]*w.distance(u,i);
 }
 if(t.F()-s.F()-(price-1)*(t.cost-s.cost)*INV_B+(w.total-z)*pressure+coins[r.range(4096)]/invT<=0)return false;
 s=std::move(t);w.init(s);w.total=z;
 for(int i=0;i<N;i++)w.prefix[i+1]=w.prefix[i]+w.D[i];
 if(!z)offerBest(s);
 return true;
}

'''+s[i:]
s=s.replace('   if(soft&&frac>=archStart','   if(soft&&frac>.2&&!(iters&8191))accepted+=fleet(s,win,pivotRng,invT,price,pressure);\n   if(soft&&frac>=archStart')
Path('research/sources/former_names/solver_flotilla.cpp').write_text(s)
