// Choose separated slots. A bipartite matching places all movable
// pieces at once. Re-evaluate the complete path before acceptance.
static bool reassign(State&s,RNG&r,double temp,double price){
 int off[96],n=0,span=1+r.range(LENGTH);
 unsigned char mark[505]{};
 for(int h=0;h<SIZE*5&&n<SIZE;h++){
  int i=r.range(N-span+1);
  if(BADN&&h<SIZE)i=s.pos[BADA[r.range(BADN)]];
  if(i+span>N||mark[i])continue;
  off[n++]=i;fill(mark+max(0,i-span),mark+min(N,i+span+1),1);
 }
 vector<double> value(n*n,-1e5);
 for(int i=0;i<n;i++){
  int a=off[i],u=s.p[a],v=s.p[a+span-1],l=0,h=N-span;
  for(int t=0;t<span;t++){
   int x=s.p[a+t];l=max(l,lo[x]-t);h=min(h,hi[x]-t);
   for(int y:pred[x])if(s.pos[y]<a)l=max(l,s.pos[y]+1-t);
   for(int y:succ[x])if(s.pos[y]>=a+span)h=min(h,s.pos[y]-1-t);
  }
  ll o=s.PO[a+span]-s.PO[a],p=s.PP[a+span]-s.PP[a];
  for(int j=0;j<n;j++){
   int b=off[j];if(b<l||b>h)continue;
   int x=s.at(b-1),y=s.at(b+span);
   double q=(sv(x,u)+sv(v,y))*s.invQG-.002*(rv(x,u)+rv(v,y));
   ll bill=s.PO[b]*p-s.PP[b+span]*o;
   value[i*n+j]=q-price*bill*INV_B+HEAT*temp*shock[r.range(4096)];
  }
 }
 auto match=assignment(value,n,-1);
 auto path=s.p;
 for(int j=0;j<n;j++)copy_n(s.p.begin()+off[match[j+1]-1],span,path.begin()+off[j]);
 if(path==s.p||!validOrder(path))return false;
 State z;z.init(path);if(z.cost>B)return false;
 offerBest(z);
 if(z.F()-s.F()-(price-1.)*(z.cost-s.cost)*INV_B+coins[r.range(4096)]*temp<=0)return false;
 s=std::move(z);return true;
}
