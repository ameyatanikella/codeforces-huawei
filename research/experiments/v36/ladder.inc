 // Automaton of allowed displacements among grouped jobs. An occupied
 // slot in the mask denotes an earlier emission, not a fixed position.
 static constexpr int A=4096,H0=7;
 struct Node{
  int first,last;
  short tail[H0]; // 0 means the job just before the current window
 };
 struct Branch{int off,to;};
 Node layers[A];Branch rule[A*H0];double left[A*H0],right[A*H0];
 short back[M][A*H0];
 int fall=atoi(envs("DOWN","3")),rise=atoi(envs("UP","6")),states=0;
 double hot=atof(envs("BATH","0"));
 int period=atoi(envs("STEPS","8"));
 void setup(){
  int width=rise+fall;
  if(width>62||fall>6||fall<1||rise<1)abort();
  unsigned long long binom[64][9]={};
  for(int i=0;i<=width;i++){
   binom[i][0]=1;
   if(i)for(int k=1;k<=fall;k++)binom[i][k]=binom[i-1][k]+binom[i-1][k-1];
  }
  auto rank=[&](U64 z){
   int r=0,j=0;
   while(z){int i=__builtin_ctzll(z);r+=binom[i][++j];z&=z-1;}
   return r;
  };
  if(binom[width][fall]>A)abort();
  int k=0;
  for(U64 x=(1ULL<<fall)-1;x<(1ULL<<width);){
   int id=states++;
   if(id!=rank(x))abort();
   Node&t=layers[id];t.first=k;t.tail[0]=0;int j=0;
   for(int z=0;z<=width;z++){
    if(x>>z&1){t.tail[++j]=z+1;continue;}
    if(!(x&1)&&z)continue;
    U64 child=(x|(1ULL<<z))>>1;
    int p=z?1+__builtin_popcountll(x&((1ULL<<z)-2)):0;
    rule[k++]={z,rank(child)*H0+p};
   }
   t.last=k;
   U64 d=x&-x,b=x+d;x=b|(((x^b)>>2)/d);
  }
 }
 bool scan(State&s,RNG&rng,int l,int r,bool rev,double stop,double temp){
  if(!states)setup();
  prepare(s,rng,l,r,rev);int m=units;
  ++calls;
  double*X=left,*Y=right,inv=INV_B/unit;
  fill_n(X,states*H0,-1.e100);X[0]=0.;
  auto draw=[&](double*z,Node&t,int base,int j,double&sum){
   double high=-1.e100;sum=-1.e100;int pos=-1;
   for(int a=0;a<=fall;a++){
    if(z[a]<-1.e80)continue;
    int u=base-1+t.tail[a];
    double d=z[a]+value[u<0?m:u][j];
    if(!temp){
     if(d>sum)sum=d,pos=a;
    }else{
     double key=d+temp*shock[rng.next()&65535];
     if(key>high)high=key,pos=a;
     double t=abs(d-sum)/temp;
     sum=max(d,sum);if(t<16.)sum+=temp*log1p(exp(-t));
    }
   }
   return pos;
  };
  for(int k=0;k<m;++k){
   if(!(k&3)&&elapsed()>=stop)return false;
   int base=k-fall,left0=max(0,base);
   fill_n(Y,states*H0,-1.e100);
   for(int id=0;id<states;id++){
    Node&t=layers[id];double*src=X+id*H0;
    bool ok=false;for(int j=0;j<=fall;j++)ok|=src[j]>-1.e80;
    if(!ok)continue;
    visits++;int at=pi[left0];Mask used=prefix(left0);
    for(int h=1;h<=fall;h++){
     int i=base-1+t.tail[h];
     if(i>=0){if(i>=m)abort();at+=job[i].len;used.mark(i);}
    }
    for(int q=t.first;q<t.last;q++){
     auto b=rule[q];int j=base+b.off;if(j>=m)break;
     if(j<0)continue;
     Job&z=job[j];
     if(z.early>at||z.late<at||(z.pred.a&~used.a)||(z.pred.b&~used.b))continue;
     ++checked;
     ll o=po[j]-po[left0],p=pp[j]-pp[left0];
     for(int h=1;h<=fall;h++){
      int i=base-1+t.tail[h];if(i>=j)break;
      if(i>=0)o-=job[i].o,p-=job[i].p;
     }
     double val;int a=draw(src,t,base,j,val);
     Y[b.to]=val-(p*z.o-o*z.p)*inv;
     back[k][b.to]=id*H0+a;
    }
   }
   swap(X,Y);
  }
  double best;int fin=draw(X,layers[0],m-fall,m,best);
  if(fin<0)abort();
  if(!temp&&best<1.e-10)return false;
  int seq[M];
  for(int k=m-1;k>=0;k--){
   seq[k]=k-fall+layers[fin/H0].tail[fin%H0];fin=back[k][fin];
  }
  vector<int>p=s.p;int ix=l;
  for(int k=0;k<m;k++){
   auto&z=job[seq[rev?m-1-k:k]];
   for(int i=z.at;i<z.to;i++)p[ix++]=s.p[i];
  }
  if(!validOrder(p))abort();
  State q;q.init(p);
  if(!temp){
   double eval=((q.Gi-s.Gi)*.001*s.invQG-(q.Ei-s.Ei)*.000002-(q.cost-s.cost)*INV_B)/unit;
   if(abs(eval-best)>1.e-8)abort();
  }
  if(q.cost>B||p==s.p)return false;
  if(!temp&&q.F()<=s.F()+1.e-12)return false;
  ++joined;if(q.F()>BEST_F+1.e-12)++won;
  s=q;offerBest(s);return true;
 }
 void apply(State&s,RNG&rng,double stop){
  for(int q=0;elapsed()<stop;q++){
   int pos=q%period;
   if(!pos&&!BEST.p.empty())s=BEST;
   auto [l,r]=select(s,rng);
   double temp=pos*2>=period?0.:hot*(1.-double(pos)/period);
   scan(s,rng,l,r,rng.range(2),stop,temp);
  }
  s=BEST;
 }
