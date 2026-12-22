from pathlib import Path
import sys
name=sys.argv[1]
s=Path('research/sources/former_names/solver_sargasso.cpp').read_text()
if name=='tern':
 s=s.replace(' double fee=min(penalty(u,j,i),penalty(v,i+1,j));',''' double fee=min(penalty(u,j,i),penalty(v,i+1,j));
  // Both endpoints can move towards a site between them.
  int low=max(lo[u],lo[v]-1),high=min(hi[u],hi[v]-1);
  if(low<=high){
   int x=clamp((i+j)/2,low,high);
   int y=clamp(i,low,high),z=clamp(j-1,low,high);
   auto meet=[&](int h){
    return penalty(u,h+(i<h),i)+penalty(v,h+1+(j<=h),j);
   };
   fee=min({fee,meet(x),meet(y),meet(z)});
  }''')
 s=s.replace('const double local=.47,dis=.65,cost=.72;', 'const double local=.77,dis=.9,cost=.91;')
elif name=='albatross':
 i=s.index('// Project the joint')
 j=s.index('static void makeCandidates()',i)
 s=s[:i]+'''// Max-sum matching messages. Price each edge using alternatives
// that exclude the opposite endpoint, with damped simultaneous updates.
static void alternatives(const State&s){
 struct Pair{
  int id=-1;double a=-1e5,b=-1e5;
  void add(int v,double z){
   if(z>a)b=a,a=z,id=v;else if(z>b)b=z;
  }
  double get(int v){return id==v?b:a;}
 };
 Pair left[505],right[505];
 for(int i=0;i<N;i++){
  left[i].a=left[i].b=res[i];right[i].a=right[i].b=bid[i];
 }
 for(int k=0;k<12;k++){
  Pair x[505],y[505];
  for(int i=0;i<N;i++)for(int j=0;j<N;j++){
   double q=weight[i][j];if(q<-10)continue;
   x[i].add(j,q-right[j].get(i));
   y[j].add(i,q-left[i].get(j));
  }
  auto mix=[](Pair &a,Pair b){
   if(b.a< -10)return;
   if(b.b< -10)b.b=b.a;
   b.b=.6*b.b+.4*a.get(b.id);
   b.a=max(b.b,.6*b.a+.4*a.a);a=b;
  };
  for(int i=0;i<N;i++)mix(left[i],x[i]),mix(right[i],y[i]);
 }
 for(int i=0;i<N;i++){
  res[i]=.32*res[i]+.34*(left[i].a+left[i].b);
  bid[i]=.32*bid[i]+.34*(right[i].a+right[i].b);
 }
}
'''+s[j:]
elif name=='gannetx':
 s=s.replace('for(int pass=0;pass<14;pass++)','for(int pass=0;pass<10;pass++)')
 s=s.replace('*.12,l[505]', '*.076,l[505]').replace('res[i]-=.72*T','res[i]-=.94*T').replace('bid[i]-=.72*T','bid[i]-=.94*T')
 s=s.replace('if(!net.n&&frac>=net.next){','''static double reprice=.283;
    if(frac>=reprice){
     reprice+=.29;''')
else:raise ValueError(name)
Path('research/sources/former_names/solver_'+name+'.cpp').write_text(s)
