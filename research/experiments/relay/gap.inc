 double gumbel[16384],noise;int jumps=0;
 // Draw the best insertion among every legal gap with an additive random utility.
 bool reposition(){
  int a=dice.pick(n);
  if(menu.nweak&&dice.pick(3)==0)a=route.pos[menu.weak[dice.pick(menu.nweak)]];
  int len=min(n-a,(dice.bits()&1)?menu.forward[route.id[a]]:1+dice.pick(6));
  int b=a+len,lower=0,upper=n;
  for(int k=a;k<b;k++){
   auto&u=job[route.id[k]];
   lower=max(lower,u.lo-(k-a)-dist);upper=min(upper,u.hi+(b-k)+dist);
   for(int v:u.before)if(route.pos[v]<a)lower=max(lower,route.pos[v]+1);
   for(int v:u.after)if(route.pos[v]>=b)upper=min(upper,route.pos[v]);
  }
  double sigma=temperature*noise,high=sigma*gumbel[dice.bits()&16383];
  int x=route.left(a),y=route.id[a],z=route.left(b),v=route.id[b];
  unsigned cut=edge[x][y]+edge[z][v],joined=edge[x][v];
  I O=route.tokens[b]-route.tokens[a],P=route.rates[b]-route.rates[a];
  Change chosen{};
  for(int j=lower;j<=upper;j++){
   if(j>=a&&j<=b)continue;
   int l=route.left(j),r=route.id[j];
   auto from=cut+edge[l][r],to=joined+edge[l][y]+edge[z][r];
   Change h={min(j,a),j<a?a:b,max(b,j),benefit(to)-benefit(from),risk(to)-risk(from),0,(route.tokens[j]-route.tokens[a])*P-(route.rates[j]-route.rates[a])*O};
   double t=sigma*gumbel[dice.bits()&16383];
   double score=t+route.upper(h,price);
   if(score+window(h)<=high||!route.assess(h,dist,score-high,fee))continue;
   double real=t+route.delta(h,price)-h.violation*fee;
   if(real>high){chosen=h;high=real;}
  }
  if(!chosen.b)return false;
  route.move(chosen);++jumps;return true;
 }
 int fan;
 bool sample(int i,int j,bool right,int k){
  int lo=i>j?j+1:right?j+1:0,hi=i>j?i-1:right?n:i-1;
  if(hi<lo)return false;
  U draw=dice.bits();
  for(int t=0;t<4;t++){
   if(k<lo||k>hi)break;
   int a=min({k,i,j}),c=max({k,i,j}),b=i+j+k-a-c;
   Change h=route.make(a,b,c);
   double coin=temperature*exponential[draw&4095];
   double room=coin+route.upper(h,price);
   if(room+window(h)>0&&route.assess(h,dist,room,fee)&&route.precedes(h)&&coin+route.delta(h,price)>fee*h.violation){
    route.move(h);return true;
   }
   k+=right?1:-1;draw>>=12;
  }
  return false;
 }
