// The history clock advances per endpoint. A job that rarely moves can
// retain alternatives that have already left every whole-route snapshot.
struct Spindle{
 struct Run{short v;int a,b;};
 struct Row{
  Run s[8];
  void see(int v,int t){
   if(t==1||s[0].v!=v){
    for(int j=7;j;j--)s[j]=s[j-1];
    s[0]={(short)v,t,t};
   }else s[0].b=t;
  }
  int on(int t)const{
   for(auto &h:s)if(h.a<=t)return h.a?h.v:-2;
   return -2;
  }
  Run choose(int v,int shift,int keep)const{
   for(auto &h:s){
    if(!h.a)break;
    if(h.v<0||h.v==v||h.b-h.a<keep)continue;
    if(!shift--)return h;
   }
   return {-1,0,0};
  }
 } row[2][505];
 int t=0;
 RNG r{7283765931};
 LIVE
 Row&at(int u,int side=0){return row[side^int(mirrored)][u];}
 void take(const State&s){
  t++;
  for(int i=0;i<N;i++){
   int u=s.p[i];
   at(u).see(s.at(i+1),t);
   at(u,1).see(s.at(i-1),t);
   RECORD
  }
  AUDIT
 }
 Run pick(int u,int v){
  return at(u).choose(v,(mode&64)?r.range(4):(mode&128)?0:r.range(2),(mode&256)?1:0);
 }
 int len(const State&s,int i,bool back,int when){
  int d=back?-1:1,k=1;
  if(when)for(;k<=N;k++){
   int v=s.at(i+d*k);
   if(v<0||at(s.p[i+d*(k-1)],back).on(when)!=v)break;
  }
  LENGTH
  return k;
 }
} spindle;
