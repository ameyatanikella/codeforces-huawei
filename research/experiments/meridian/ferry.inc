// A X B F C D E -> A B C X D F E. X is a short block that
// wants to arrive immediately before D. Its successors in the way
// are inside F. Take F past the join, extending D by one job at a
// time. Use the same routine on the reverse, transposed problem.
struct Ferry{
 int code=0;
 bool place(State&s,WindowPenalty&w,const Move&m,double coin,double price,double fee){
  bool flip=m.b-m.a>m.c+1-m.b;
  int a=flip?N-1-m.c:m.a,e=flip?N-m.a:m.c+1,b=flip?N-m.b:m.b;
  if(b-a>5||e==N||b>=e)return false;
  auto at=[&](int i){return i<0||i>=N?N:s.p[flip?N-1-i:i];};
  auto pos=[&](int u){return flip?N-1-s.pos[u]:s.pos[u];};
  auto &next=flip?pred:succ;
  auto &o=flip?PIN:O;
  auto &p=flip?O:PIN;
  int c=e,d=b;
  for(int i=a;i<b;i++)for(int v:next[at(i)]){
   int j=pos(v);
   if(j>=b&&j<e)c=min(c,j),d=max(d,j+1);
  }
  if(c>=d||d-c>(code&1?5:2))return false;
  int top=min(N,e+(code&2?70:24));
  for(int i=c;i<d;i++)for(int v:next[at(i)]){
   int j=pos(v);
   if(j>=d)top=min(top,j);
  }
  if(top<=e)return false;

  int temp[505],t=a,f=d-c;
  auto append=[&](int i,int j){for(;i<j;i++)temp[t++]=at(i);};
  append(b,c);append(d,e);append(a,b);append(c,d);
  Move z,chosen;
  int charge=0,excess=0;
  double bonus=0;
  auto edge=[&](int x,int y,int sign){
   if(flip)swap(x,y);
   unsigned g=junction[x][y];
   z.dGi+=int(g&524287)*sign;
   z.dEi+=int(g>>19)*sign;
   if(relief.strength)bonus+=sign*relief.rebate[x][y];
  };
  auto penalty=[&](int x,int k,int sign){
   if(w.freeAll)return;
   int v=w.distance(x,flip?N-1-k:k);
   charge+=sign*w.multiplier[x]*v;
   excess+=sign*(v>8);
  };
  ll pa=0,pb=0,of=0,pf=0;
  int u=at(a-1),v=u;
  for(int i=a;i<=e;i++){
   int x=i==e?at(e):temp[i],y=at(i);
   edge(u,x,1);edge(v,y,-1);u=x;v=y;
   if(i==e)break;
   z.dC+=pa*p[x]-pb*p[y];pa+=o[x];pb+=o[y];
   penalty(x,i,1);penalty(y,i,-1);
   if(i>=e-f)of+=o[x],pf+=p[x];
  }
  int left=at(c),right=at(d-1),hold=0,paid=0;u=at(b-1);
  double best=code&4?0.:-(code&8?.55:.19)*scal;
  for(int j=e;j<top;j++){
   int x=at(j),h=at(j+1);
   edge(u,left,-1);edge(right,x,-1);edge(x,h,-1);
   edge(u,x,1);edge(x,left,1);edge(right,h,1);
   z.dC+=o[x]*pf-p[x]*of;
   penalty(x,j,-1);penalty(x,j-f,1);
   for(int i=c;i<d;i++){
    int q=at(i);
    penalty(q,j-f+i-c,-1);penalty(q,j-f+i-c+1,1);
   }
   u=x;
   if(excess||s.cost+z.dC>B)continue;
   double value=deltaF(s,z,1,price)+coin+bonus-fee*charge;
   if(value<=best||tide.avoid(s,z,value))continue;
   best=value;hold=j+1;chosen=z;paid=charge;
  }
  if(!hold)return false;
  State old=s;
  t=e-f;append(e,hold);append(c,d);
  for(int i=a;i<hold;i++)s.p[flip?N-1-i:i]=temp[i];
  int l=flip?N-hold:a,r=flip?N-1-a:hold-1;
  chosen.a=l;chosen.b=l+1;chosen.c=r;chosen.type=3;
  s.rebuild(l,r);s.cost+=chosen.dC;s.Gi+=chosen.dGi;s.Ei+=chosen.dEi;s.syncGE();
  w.update(s,chosen,paid);
  if(best<=0){
   int cut=0;double weak=-1.e10;
   for(int k=max(1,l);k<=min(N-1,r+1);k++){
    int x=s.p[k-1],y=s.p[k];if(old.pos[x]+1==old.pos[y])continue;
    unsigned q=junction[x][y];
    double z=res[x]+bid[y]-(q&524287)*.001*s.invQG+(q>>19)*.000002;
    if(z>weak)weak=z,cut=k;
   }
   prevDepth=layers;oldKey[prevDepth]={old.cost,old.Gi,old.Ei};
   chosen.j=cut;
   if(!cut||!chainStep(s,w,chosen,best,price,fee,prevDepth)){
    s=move(old);w.update(s,chosen,-paid);return false;
   }
  }
  tide.record(s);
  if(!w.total)offerBest(s);
  return true;
 }
} ferry;
