// Permit a single reversed precedence edge temporarily inside a repair
// chain. Only a fully ordered route may leave the chain successfully.
struct Debt {
 int u=-1,v=-1;
 bool open()const{return u>=0;}
 bool next(const State&s,const Move&m,Debt&out,bool permit)const{
  int a=m.a,b=m.b,c=m.c;
  out=*this;
  if(open()){
   int x=s.pos[u],y=s.pos[v];
   if(a<=y&&y<b&&b<=x&&x<=c)out.u=-1;
  }
  if(b-a<=c+1-b){
   for(int k=a;k<b;k++)for(int y:succ[s.p[k]]){
    int x=s.pos[y];
    if(x>=b&&x<=c){
     if(!permit||out.open())return false;
     out={s.p[k],y};
    }
   }
  }else{
   for(int k=b;k<=c;k++)for(int x:pred[s.p[k]]){
    int z=s.pos[x];
    if(z>=a&&z<b){
     if(!permit||out.open())return false;
     out={x,s.p[k]};
    }
   }
  }
  return true;
 }
 int border(const State&s,int g)const{
  if(!open())return g;
  int a=s.pos[v],b=s.pos[u];
  // Retain a newly exposed boundary if it can repair both endpoints.
  if(a<g&&g<=b)return g;
  if(b==a+1)return b;
  int x=a+1,y=b;
  auto cost=[&](int k){
   int i=s.p[k-1],j=s.p[k];
   return sv(i,j)*s.invQG-.002*rv(i,j)-res[i]-bid[j];
  };
  return cost(x)<cost(y)?x:y;
 }
 int repair(const State&s,int g,Chronicle::Trio*opt,int t)const{
  int a=s.pos[v],b=s.pos[u]+1;
  if(g<=a||g>=b)return t;
  auto add=[&](int i,int j){
   if(i>=g||g>=j||t>=60)return;
   if(i>0)opt[t++]={i,g,j};
   else if(j<N)opt[t++]={g,j,i};
  };
  for(int k=3;k>0;k--){
   add(max(0,a-k),b);add(a,min(N,b+k));
  }
  add(a,b);return t;
 }
};
static int debtMode;
static double debtFee;
