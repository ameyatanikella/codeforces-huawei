#define USE_DRIVER
#include "../v36/audit36.cpp"
int main(){
 T_START=chrono::steady_clock::now();
 int choices=0;long long rotations=0;
 for(int test=0;test<180;test++){
  State s=generateCase(4+randomBits.range(36),test,test%6==1);
  B=s.cost+100;INV_B=1./B;
  auto p=s.p;shuffle(p.begin(),p.end(),shuffler);s.init(p);
  updateCoalitions(s,randomBits);
  auto &q=plan48;
  double scale=.001+38*s.invQG,price=1.17;
  for(int x=0;x<N;x++)for(int y=0;y<N;y++)if(x!=y&&x+1!=y){
   int u=p[x],v=p[y],hint=q.choose(s,u,v,price);
   double best=-1e20,actual=-1e20;
   for(int side=0;side<2;side++){
    int miss=0;
    for(int n=1;n<=q.len;n++){
     int a=x<y?(side?x+1:x+1-n):y;
     int b=side?y+(x<y?0:n):x+1-(x<y?0:n);
     int c=x<y?(side?y+n:y):x+1;
     if(a<0||c>N||b<=a||b>=c)break;
     auto t=p;rotate(t.begin()+a,t.begin()+b,t.begin()+c);
     auto distance=[&](int id){
      int i=find(t.begin(),t.end(),id)-t.begin();
      return max({0,lo[id]-i,i-hi[id]});
     };
     int end=distance(p[side?y+n-1:x+1-n]);
     miss=max(miss,end);
     if(x<y&&end>8)break;
     int w=distance(side?v:u);
     if(w>8)continue;
     auto k=find(t.begin(),t.end(),u);assert(k+1!=t.end()&&k[1]==v);
     double value=tangent(s,t)-(price-1)*(fullCost(t)-s.cost)*INV_B;
     value+=scale*(q.protect*((side?coalFwd[v]:coalBwd[u])==n)-q.fee*min(10,max(miss,w)));
     best=max(best,value);rotations++;
     if(2*n+side==hint)actual=value;
    }
   }
   assert(abs(actual-best)<1e-10);choices++;
  }
 }
 printf("Rebuilding %lld rotations matched %d chosen length and direction estimates.\n",rotations,choices);
}
