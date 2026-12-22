// At a broken edge, the remaining deficit is an observed test of how much
// a repair can recover. If an entire continuation succeeded, its value was
// above this deficit, otherwise it was below. Estimate an edge correction
// with a bounded online update. Never spend the correction on acceptance.
struct Opening {
 int mode=0;
 struct Unit{float shift;int time;};
 Unit stats[505][505]{};
 float head[505]{},tail[505]{};
 long trials=0,success=0,seen=0,sampled=0,grown=0;
 double pred=0,base=0;
 Unit& point(int a,int b){return mirrored?stats[b][a]:stats[a][b];}
 double value(int a,int b){
  if(!mode||a==N||b==N)return 0.;
  auto& m=point(a,b);
  double f=m.time&&tide.at-m.time<(mode&32?30000:mode&64?2500:10300)?m.shift:0.;
  if(mode&128)f+=mirrored?head[b]+tail[a]:head[a]+tail[b];
  return f;
 }
 double factor(){return mode&8?.42:mode&16?1.45:.88;}
 double predict(double x){return .5+.5*x/(1.+abs(x));}
 bool update(int a,int b,double loss,double room,bool closed){
  if(!mode||a<0||b<0)return closed;
  auto& m=point(a,b);
  if(tide.at-m.time>(mode&32?30000:mode&64?2500:10300))m.shift=0;
  double allowance=room/scal;
  double q=loss/scal;
  double z=(allowance+(mode&256?.92:.73)*q-(mode&512?.16:.32))*5.;
  double p=predict(z+5.*value(a,b));
  ++trials;success+=closed;
  if(m.time){++seen;pred+=(p-closed)*(p-closed);double v=predict(z);base+=(v-closed)*(v-closed);}
  double diff=(closed-p)*(mode&1024?.038:mode&2048?.19:.094);
  m.shift=clamp(.956*m.shift+diff,-.52,.52);
  m.time=tide.at;
  if(mode&128){
   if(mirrored)swap(a,b);
   head[a]=clamp(.968*head[a]+.16*diff,-.16,.16);
   tail[b]=clamp(.968*tail[b]+.16*diff,-.16,.16);
  }
  return closed;
 }
} opening;
