"""Time two copies of the exact Band search on identical generated data.
Compare paired blocks with random starting order to control for warm-up."""
from kagu import *
from pathlib import Path
z=kagu()
def cut(a,t):return z[z.index(a):z.index(t,z.index(a))]
head=z[:z.index("static bool edfFrom(")]
head+=cut("HX\nstruct State{","struct Move{")+cut("static vector<vector<int>>preferred;","struct LinkHistory{")
head+=cut("static State BEST;","static void budgetPhase(")+cut("struct Survival{","// A trellis of order ideals")
head+="""
static uint32_t junction[505][505];
static double shock[65536];
static int netEdgeTotal=0;
static double netStrength(int,int){return 0.;}
"""
beam=cut("struct Band{","static void polish(State&")
for flag,name in [('LX','LowBeam'),('HX','HighBeam')]:
 head+='\n'+flag+'\n'+beam.replace("Band",name)
src=Path(__file__).with_name('throughput.py').read_text()
gen=src[src.index(' int modeCF=1;'):src.index(" '''+s[s.index(' U=Qsum")]
raw=head+"""
HX
int main(){
 T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=false;
"""+gen+r"""
 INV_B=1./B;U=Qsum+100.*(N-1);propagateWindows();
 vector<int> order(N);iota(order.begin(),order.end(),0);
 State s;s.init(order);offerBest(s);
 if(!validOrder(s.p)||s.cost>B)return 1;
 toll=.15;slotPrices();edgePrices(s.invQG);alternatives(s);makeCandidates();
 for(int i=0;i<N;i++)for(int j=0;j<N;j++)
   junction[i][j]=(sr(i,j)&131071)+((sr(i,j)>>17)<<19);
 for(auto&d:shock)d=-log(-log((sim.range(1048576)+.5)/1048576.));
 static LowBeam a;static HighBeam b;
 int widths[]={244,320,360},n[3]={},win[3]={},different=0,bad=0;
 vector<double>logs[3];
 double low[3]={},high[3]={};
 for(int k=0;elapsed()<3.72;k++){
  int j=k%3;a.width=b.width=widths[j];a.costPrice=b.costPrice=1.;
  auto seed=sim.next();State x=s,y=s;
  auto run=[&](auto&search,State&v){
   RNG g(seed);double t=elapsed();
   for(int q=0;q<2;q++){
    auto [l,r]=search.select(v,g);search.scan(v,g,l,r,g.range(2),4.12);
   }
   return elapsed()-t;
  };
  double l,h;
  if(sim.range(2))l=run(a,x),h=run(b,y);
  else h=run(b,y),l=run(a,x);
  if(elapsed()>4.1)break;
  different+=(x.p!=y.p);bad+=!validOrder(x.p)||!validOrder(y.p)||x.cost>B||y.cost>B;
  s=x.F()>=y.F()?x:y;
  if(k<6||min(l,h)<=0)continue;
  n[j]++;low[j]+=l;high[j]+=h;win[j]+=h<l;
  logs[j].push_back(log(l/h));
 }
 printf("meter p%d n%d diff%d bad%d t%.3f\n",modeCF,n[0]+n[1]+n[2],different,bad,elapsed());
 for(int j=0;j<3;j++)if(n[j]){
  auto&v=logs[j];sort(v.begin(),v.end());
  printf("%d %d %.5f %.5f %.4f %.4f %d\n",widths[j],n[j],low[j],high[j],low[j]/high[j],exp(v[v.size()/2]),win[j]);
 }
}
"""
h=0
for c in ''.join(raw.split()):h=(h*31+ord(c))%2**32
print('beamMeter',len(raw.encode()),h,'CRLF',len(raw.encode())+raw.count('\n'))
assert len(raw.encode())+raw.count('\n')<=65536
p=b/'beamMeter_min.cpp'
if p.exists():assert p.read_text()==raw
else:p.open('x').write(raw)
