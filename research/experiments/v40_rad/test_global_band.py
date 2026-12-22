import os, glob, subprocess, tempfile, statistics
from concurrent.futures import ThreadPoolExecutor

# Take solver_v38_original.cpp, let v38 run its NORMAL full search (2.0s) to produce a converged BEST route,
# then run GlobalBand (l=0..N, m=60..126 weakest/regret cuts across the ENTIRE tour, width=1024, cap=12, degree=32, low/zero gap fee)
# for 1.0s AFTER v38 finishes, and print how many converged routes improve and by how much!
BASE_SRC = open("research/sources/former_names/solver_v38_original.cpp").read().replace("\r\n", "\n")

gband_code = r"""
struct GlobalBand{
 using U64=uint64_t;
 struct Mask{
  U64 a,b;
  Mask operator&(Mask x)const{return {a&x.a,b&x.b};}
  Mask operator|(Mask x)const{return {a|x.a,b|x.b};}
  void mark(int k){(k<64?a:b)|=1ULL<<(k&63);}
  void del(int k){(k<64?a:b)&=~(1ULL<<(k&63));}
  int first()const{return a?__builtin_ctzll(a):64+__builtin_ctzll(b);}
  int pop(){if(a){int i=__builtin_ctzll(a);a&=a-1;return i;}int i=__builtin_ctzll(b)+64;b&=b-1;return i;}
  bool has(int k)const{return ((k<64?a:b)>>(k&63))&1;}
  int count()const{return __builtin_popcountll(a)+__builtin_popcountll(b);}
  operator bool()const{return a||b;}
 };
 static Mask prefix(int i){return {i<64?(1ULL<<i)-1:~0ULL,i<=64?0ULL:(1ULL<<(i-64))-1};}
 static constexpr int M=128,H=1<<17,W=1024,K=36;
 struct Job{int at,to,early,late,from,last,len,deadline;ll o,p;Mask pred,pref;};
 struct Line{Mask rem,due;int tm,last;unsigned hash;double value;};
 struct Ed{double raw,f;unsigned code;int src;short job;};
 struct Back{short father,job;};
 int width=1024,degree=28,cap=12;
 int cutbin[W*(K+12)];
 double noise0[4096];
 int brk[505]={};
 int generation=0,tab[H]={},loc[H],own[505],dueOrder[M],units;
 unsigned key[M];
 double value[M][M],share[M],prior[M],slope,unit;
 ll po[M],pp[M];int pi[M];
 Job job[M];Ed pool[W*(K+12)];Line front[W],after[W];Back route[M][W];
 GlobalBand(){RNG gen(777313);for(auto&x:key)x=gen.next();}
 double w(int a,int b)const{uint32_t e=junction[a][b];return (e&524287)*slope-(e>>19)*.000002;}

 void selectGlobal(const State&s,RNG&rng,int mTarget){
  int n=min(N-1,max(10,mTarget-1));
  double un=.001+38*min(.01,s.invQG),val[505];
  int ranking[505];
  double fuzz=0.45*(0.2+rng.uni());
  int mode=rng.range(3);
  for(int i=1;i<N;++i){
   int a=s.p[i-1],b=s.p[i];
   double ev=sv(a,b)*s.invQG-.002*rv(a,b);
   double reg=(ev-(res[a]+bid[b]))/un;
   if(mode==0) val[i]=reg - fuzz*shock[rng.next()&65535];
   else if(mode==1) val[i]=ev/un - fuzz*shock[rng.next()&65535];
   else val[i]=reg - 0.5*tax[a][b]/un - 1.2*fuzz*shock[rng.next()&65535];
   ranking[i-1]=i;
   brk[i-1]=0;
  }
  nth_element(ranking,ranking+n,ranking+N-1,[&](int a,int b){return val[a]<val[b];});
  for(int k=0;k<n;++k)brk[ranking[k]-1]=1;
 }

 bool scanGlobal(State&s,RNG&rng,bool rev,double feeVal,double stop){
  int l=0,r=N;
  unit=.001+38*min(.01,s.invQG);slope=s.invQG*.001;
  int m=0;fill_n(own,N,-1);
  for(int i=l;i<r;){
   int j=i+1;while(j<r&&!brk[j-1])++j;
   Job&z=job[m++];z.at=i;z.to=j;i=j;
  }
  if(m>126)return false;
  units=m;
  if(rev)reverse(job,job+m);
  po[0]=pp[0]=pi[0]=0;
  for(int i=0;i<m;i++){
   auto&z=job[i];int a=z.at,b=z.to;
   int low=0,high=N;
   for(int k=a;k<b;k++){int u=s.p[k];own[u]=i;low=max(low,lo[u]-k+a);high=min(high,hi[u]-k+a);}
   z.len=b-a;z.early=rev?r-high-z.len:low-l;z.late=rev?r-low-z.len:high-l;
   z.o=s.PO[b]-s.PO[a];z.p=s.PP[b]-s.PP[a];if(rev)swap(z.o,z.p);
   z.from=s.p[rev?b-1:a];z.last=s.p[rev?a:b-1];
   po[i+1]=po[i]+z.o;pp[i+1]=pp[i]+z.p;pi[i+1]=pi[i]+z.len;
   dueOrder[i]=i;
  }
  sort(dueOrder,dueOrder+m,[&](int i,int j){return job[i].late<job[j].late;});
  for(int i=0;i<m;i++)job[dueOrder[i]].deadline=i;
  job[m].last=N;job[m].from=N;
  auto arc=[&](int a,int b){return rev?w(b,a):w(a,b);};
  for(int a=0;a<=m;a++){
   int u=job[a].last,b=a==m?0:a+1,v=job[b].from;
   double z=arc(u,v);prior[b]=z;
   share[a]=(u==N||v==N)?z*.5:((1-.24)*.5*(z+(rev?bid[u]-res[v]:res[u]-bid[v]))+.24*(rev?bid[u]:res[u]));
  }
  for(int i=0;i<=m;i++){
   Job&d=job[i];d.pref={};d.pred={};
   if(i<m)for(int k=d.at;k<d.to;k++){
    int v=s.p[k];for(int a:(rev?succ[v]:pred[v]))if(own[a]>=0&&own[a]!=i)d.pred.mark(own[a]);
   }
   double rank[K];int nn=0,ind[K];int k=i==m?0:i+1;
   for(int j=0;j<=m;j++){
    double delta=arc(d.last,job[j].from)-prior[j]+share[j?j-1:m]-share[i];
    value[i][j]=delta/unit;
    if(j==m||j==i||j==k)continue;
    double z=delta-0.06*unit*(.01*abs(pi[k]-pi[j])+.2*min(4,max({0,job[j].early-pi[k],pi[k]-job[j].late})));
    if(nn==degree&&rank[nn-1]>=z)continue;
    int t=min(nn,degree-1);
    while(t&&rank[t-1]<z)rank[t]=rank[t-1],ind[t]=ind[t-1],--t;
    rank[t]=z;ind[t]=j;nn=min(nn+1,degree);
   }
   for(int j=0;j<nn;j++)d.pref.mark(ind[j]);
  }
  Line*x=front,*y=after;
  x[0]={prefix(m),prefix(m),0,m,0,0};
  int n=1,best=-1,ix=0;double high=1.e-12,low=-1.;int owner=0,id0=-1;
  double ev=feeVal,eta=0.04*rng.uni();
  double inv=INV_B/unit;
  for(int i=0;i<4096;i++)noise0[i]=eta*shock[rng.next()&65535];
  for(int k=0;k<m&&n;k++){
   if(!(k&3)&&elapsed()>stop)break;
   int num=0;generation++;int counts[256]={};double floor=low-0.15;
   Mask suffix={~prefix(k+1).a&prefix(m).a,~prefix(k+1).b&prefix(m).b};
   for(int j=0;j<n;j++){
    auto&t=x[j];Mask a=t.rem;
    int w=dueOrder[t.due.first()],expires=job[w].late,at=t.tm;
    if(expires<at)continue;
    int v=t.last;
    Mask heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))};
    int gaps=heads.count();
    Mask choices=(heads|job[v].pref)&a;
    int base=heads.first();
    if(base+1<m&&a.has(base+1))choices.mark(base+1);
    if(expires==at)choices={},choices.mark(w);
    while(choices){
     int i=choices.pop();auto&z=job[i];
     if(z.early>at||z.late<at||(i!=w&&expires<at+z.len)||(z.pred&a))continue;
     int g=gaps+int(i&&a.has(i-1))+int(a.has(i+1))-1;
     if(g>cap)continue;
     ll C=0;
     if(i!=base){
      Mask b=a&prefix(i);
      while(b){
       int u=b.first();int e;
       if(u<64){U64 bits=(~b.a)&(~0ULL<<u);if(bits){e=__builtin_ctzll(bits);b.a&=(~0ULL<<e);}else{e=64;b.a=0;}}
       else{U64 bits=(~b.b)&(~0ULL<<(u-64));e=64+__builtin_ctzll(bits);b.b&=(~0ULL<<(e-64));}
       C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;
      }
     }
     double d=t.value+value[v][i]-C*inv;
     Mask tail=a;tail.del(i);
     if(tail.a==suffix.a&&tail.b==suffix.b){
      double cost=d+value[i][k+1];
      if(cost>high)high=cost,best=k,owner=j,id0=i;
     }
     unsigned h=t.hash^key[i];int b=(h+key[i]*13585u)&(H-1);
     double fit=d-ev*g+noise0[rng.next()&4095];
     if(fit<floor&&n>width/2&&h!=0)continue;
     int e;
     if(tab[b]==generation&&pool[loc[b]].code==h&&pool[loc[b]].job==i){
      e=loc[b];if(d<=pool[e].raw)continue;counts[cutbin[e]]--;
     }else{
      if(num>=W*(K+12))continue;
      tab[b]=generation,loc[b]=e=num++;
     }
     int bin=84+int(clamp((fit-low)*126.,-84.,171.));
     counts[bin]++;cutbin[e]=bin;
     pool[e]={d,fit,h,j,(short)i};
    }
   }
   int cp=width,minbin=255;
   while(minbin>0&&cp>counts[minbin])cp-=counts[minbin--];
   if(num>=width)low+=(minbin-84)/126.;else low=max(-2.5,low-.2);
   n=0;
   for(int a=0;a<num&&n<width;a++){
    int b=cutbin[a];if(b<minbin||(b==minbin&&--cp<0))continue;
    int j=n++;auto&c=pool[a];int i=c.job;auto&z=job[i];auto&t=y[j];t=x[c.src];
    route[k][j]={(short)c.src,(short)i};t.value=c.raw;
    t.rem.del(i);t.due.del(z.deadline);t.tm+=z.len;t.last=i;t.hash=c.code;
   }
   swap(x,y);
  }
  if(best>=0){
   int ids[M];ids[best]=id0;ix=owner;for(int k=best-1;k>=0;k--){auto z=route[k][ix];ids[k]=z.job;ix=z.father;}
   auto p=s.p;int a=rev?r-pi[best+1]:l;
   for(int k=0;k<=best;k++){auto&z=job[ids[rev?best-k:k]];for(int j=z.at;j<z.to;j++)p[a++]=s.p[j];}
   if(validOrder(p)&&fullCost(p)<=B&&scoreF(p)>s.F()+1e-12){s.init(p);offerBest(s);return true;}
  }
  return false;
 }
 void run(State&s,RNG&rng,double stop){
  int sweeps=0,hits=0;
  double f0=s.F();
  while(elapsed()<stop){
   int mT=40+rng.range(85);
   selectGlobal(s,rng,mT);
   double fv=(sweeps%3==0)?0.0:((sweeps%3==1)?0.05:0.15);
   if(scanGlobal(s,rng,rng.range(2),fv,stop))hits++;
   sweeps++;
  }
  fprintf(stderr,"GBAND sweeps=%d hits=%d dF=%+.6f\n",sweeps,hits,s.F()-f0);
 }
};
"""

src = BASE_SRC
src = src.replace("static void polish(", gband_code + "\nstatic void polish(", 1)
# Hook right before final output!
anchor = " const vector<int>&out=BEST.p.empty()?cur.p:BEST.p;"
assert anchor in src
hook = """
 if(N>=50&&!BEST.p.empty()){
  State gb=BEST;
  static GlobalBand gband;
  gband.run(gb,rng,elapsed()+1.0);
 }
"""
src = src.replace(anchor, hook + anchor, 1)

profs = ["p01", "p02", "p03", "p06", "p10", "p12", "p18", "p22", "p23", "p25"]
cases = [glob.glob(f"bin/cf_local/cases/s1217a/{p}_s00_*.in")[0] for p in profs]

with tempfile.TemporaryDirectory() as td:
    open(f"{td}/gb.cpp", "w").write(src)
    r = subprocess.run(["g++", "-O3", "-march=native", "-std=c++23", f"{td}/gb.cpp", "-o", f"{td}/gb"], capture_output=True, text=True)
    if r.returncode != 0:
        print("COMPILE ERROR:\n", r.stderr[:1200])
        raise SystemExit(1)
    print("Compiled GlobalBand probe OK! Running on 10 converged v38 routes (2.0s v38 + 1.0s GlobalBand)...")
    def run_c(c):
        env = dict(os.environ, ROUTE_TL="2.0")
        with open(c, "rb") as fin:
            p = subprocess.run([f"{td}/gb"], stdin=fin, capture_output=True, text=True, env=env, check=True)
        return os.path.basename(c), p.stderr.strip()
    with ThreadPoolExecutor(max_workers=5) as ex:
        for bn, err in ex.map(run_c, cases):
            print(f"  {bn:18s}: {err}")
