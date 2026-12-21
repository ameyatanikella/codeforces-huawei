// For an attempted exchange X Y, move X to the right, appending its
// descendants in Y in their original order. Or pull Y and its prerequisites
// left. The complement of a filter is an ideal, so no edge is inverted.
static int triesC,shiftsC,maxBlock,extendC,exploreC;
static bool lift(State&s,const Move&m,WindowPenalty&w,double coin,double price,double pressure,RNG&r){
 int a=m.a,b=m.b,c=m.c+1;
 bool right=b-a<c-b;
 if(min(b-a,c-b)>4||c-a<3)return false;
 uint64_t keep[8]={};
 auto &row=right?DESC_BS:ANC_BS;
 auto add=[&](int v){
  auto *p=&row[ANC_W*v];for(int z=0;z<ANC_W;z++)keep[z]|=p[z];
 };
 int l=right?b:a,h=right?c:b;
 for(int k=right?a:b;k<(right?b:c);k++)add(s.p[k]);
 int p[505],t[505],n=0,f=0;
 bool spread=extendC&&r.range(16)<extendC,extra=exploreC&&r.range(16)<exploreC;
 int first=extra?r.range(h-l):-1;
 int prev=-1;
 for(int d=0;d<h-l;d++){
  int k=right?l+d:h-d-1,x=s.p[k];
  bool force=keep[x>>6]>>(x&63)&1;
  if(!force&&(d==first||(spread&&k==prev))){
   force=true;add(x);
  }
  if(force){
   if(n>=maxBlock)return false;
   t[n++]=x;
   if(spread&&((right?coalFwd[x]:coalBwd[x])>1))prev=k+(right?1:-1);
  }else p[a+f++]=x;
 }
 if(!n||!f)return false;
 if(right){
  copy(s.p.begin()+a,s.p.begin()+b,p+a+f);
  copy(t,t+n,p+c-n);
 }else{
  reverse(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);
  reverse_copy(t,t+n,p+a);
  copy(s.p.begin()+b,s.p.begin()+c,p+a+n);
 }
 triesC++;
 int dg=0,de=0,delta=-w.before(m),u=s.at(a-1),v=u;
 ll po=s.PO[a],dc=0;
 for(int i=a;i<=c;i++){
  int x=i==c?s.at(c):p[i],y=s.at(i);
  uint32_t j=sr(u,x),k=sr(v,y);
  dg+=int(j&131071)-int(k&131071);de+=int(j>>17)-int(k>>17);
  u=x;v=y;
  if(i==c)break;
  int d=WindowPenalty::distance(x,i);
  if(d>8)return false;
  delta+=d*w.multiplier[x];
  dc+=(po-s.PO[s.pos[x]])*PIN[x];po+=O[x];
 }
 if(s.cost+dc>B||dg*.001*s.invQG-de*2e-6-price*dc*INV_B+coin<=pressure*delta)return false;
 copy(p+a,p+c,s.p.begin()+a);
 s.rebuild(a,c-1);s.cost+=dc;s.Gi+=dg;s.Ei+=de;s.syncGE();
 w.update(s,m,delta);shiftsC++;return true;
}
