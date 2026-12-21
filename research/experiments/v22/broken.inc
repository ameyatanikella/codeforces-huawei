// Count only those forward or backward arcs whose endpoints switch sides.
static int crossing(const State&s,const Move&m){
 int a=m.a,b=m.b,c=m.c,d=0;
 auto scan=[&](int v,int l,int h,int dir){
  for(int w:succ[v])if(s.pos[w]>=l&&s.pos[w]<=h)d+=dir;
  for(int w:pred[v])if(s.pos[w]>=l&&s.pos[w]<=h)d-=dir;
 };
 if(m.type==1){
  scan(s.p[a],a+1,c,1);scan(s.p[c],a+1,c-1,-1);
 }else if(b-a<=c+1-b){
  for(int k=a;k<b;++k)scan(s.p[k],b,c,1);
 }else for(int k=b;k<=c;++k)scan(s.p[k],a,b-1,-1);
 return d;
}
