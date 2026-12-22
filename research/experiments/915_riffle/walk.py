from build import *
s=(d/'junctions.cpp').read_text()
def walk(s,trials,span):
 a=s.index(' int reach=min(N,88);');b=s.index(' if(n<=K)return false;',a)
 return s[:a]+''' int reach=min(N,SPAN);
 for(int h=0;h<18&&n<=K;h++){
  int a=cut[h%4?n-1:r.range(n)],b=-1;
  double value=-1e30;
  for(int t=0;t<TRIALS;t++){
   int k;
   if(a&&t%4!=3){
    int x=s.p[a-1],v=tableQ[x][r.range(32)]&65535;
    if(recent.count&&r.range(4)==0)v=recent.next[x][r.range(recent.count)];
    if(v<0)continue;k=s.pos[v];
   }else k=a+(r.range(2)?1:-1)*(1+r.range(5));
   if(k<0||k>N||abs(k-base)>reach||find(cut,cut+n,k)!=cut+n)continue;
   auto g=[&](int i,int j){
     int x=s.at(i-1),y=s.at(j);return sv(x,y)*s.invQG-.002*rv(x,y);
   };
   double score=g(a,k)-g(k,k)+shock[r.next()&65535]/invT;
   if(n>=3)score+=.65*g(k,base);
   if(score>value)value=score,b=k;
  }
  if(b>=0)cut[n++]=b;
 }'''.replace('TRIALS',str(trials)).replace('SPAN',str(span))+s[b:]
def chain(s):
 return s.replace('double pressure){\n constexpr int K=', 'double pressure,int anchor=-1){\n constexpr int K=').replace(' int base=cut[0]=s.pos[u]+1;', ' if(anchor>=0)u=anchor;int base=cut[0]=s.pos[u]+1;').replace(' tide.record(s);return true;\n}', ''' tide.record(s);
 if(anchor<0)joinDP(s,w,r,invT,price,pressure,s.p[l+r.range(h-l)]);
 return true;
}''')
v={'bids':walk(s,5,150),'whirl':chain(walk(s,3,41)),'cascade':chain(s)}
compile_cases(v,sys.argv[1:])
