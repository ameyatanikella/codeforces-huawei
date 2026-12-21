#define USE_DRIVER
#define PACKED_FIELDS
#include "../v36/audit36.cpp"
int main(){
 T_START=chrono::steady_clock::now();
 long long checked=0,both[2]={},hits[2]={},multi=0;
 for(int t=0;t<100;t++){
  auto s=generateCase(t<8?2+t:t%5==0?500:50+randomBits.range(201),t,false);
  State hist[16];
  recent.slot=recent.count=0;
  for(int h=0;h<23;++h){
   auto p=s.p;
   for(int i=0;i<3+h%9;i++){
    int a=randomBits.range(N-1),c=a+1+randomBits.range(N-1-a);
    int b=a+1+randomBits.range(c-a);
    rotate(p.begin()+a,p.begin()+b,p.begin()+c+1);
   }
   hist[recent.slot].init(p);recent.save(hist[recent.slot]);
  }
  for(int j=0;j<16;j++)for(int at=0;at<N;at++)for(int sign:{-1,1}){
   int i=hist[j].pos[s.p[at]],len=1;
   auto valid=[](int x){return x>=0&&x<N;};
   while(len<8&&valid(i+sign*len)&&valid(at+sign*len)&&
         hist[j].p[i+sign*len]==s.p[at+sign*len])++len;
   assert(runSpan(s,at,j,sign>0)==len);checked++;multi+=len>1;
  }
  oldP=4;GAP=nShift=6;multiK=4;coalP=5;conf=1.5;prior=.06;
  for(int i=0;i<4096;i++)coins[i]=-log((i+.5)/4096.);
  if(N>=4)updateCoalitions(s,randomBits);
  for(int k=0;k<1800;k++){
   Move m;int j=k%2;double carry=-1;
   ++both[j];
   bool ok=j?fan(s,randomBits,m,120,1.,0.,carry):quick(s,randomBits,m);
   if(!ok)continue;
   assert(m.a>=0&&m.b>m.a&&m.c>=m.b&&m.c<N);
   auto q=s.p;
   rotate(q.begin()+m.a,q.begin()+m.b,q.begin()+m.c+1);
   ll g,r;fullGEi(q,g,r);
   assert(m.dC==fullCost(q)-s.cost&&g-s.Gi==m.dGi&&r-s.Ei==m.dEi);
   ++hits[j];
  }
 }
 printf("%lld span lengths verified, %lld multi-agent. Checked %lld quick and %lld fan deltas from %lld calls.\n",checked,multi,hits[0],hits[1],both[0]+both[1]);
}
