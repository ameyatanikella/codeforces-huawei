# Compare the untrimmed recurrence to exhaustive permutations on arbitrary
# contiguous subproblems of real routes, including precedence and windows.
from chart import *
test=r'''
 static Chart op;
 int ncase=0,ntotal=0,nfeas=0;
 for(int step=0;step<rep;step++){
  int m=min(7,N);
  if(m<2)break;
  int width=1+rng.range(max(1,min(6,N/m)));
  int l=rng.range(N-m*width+1);
  op.t[0]=l;
  for(int i=1;i<=m;i++)op.t[i]=op.t[i-1]+1+rng.range(width);
  int a=op.t[m];
  int j=0;int q[9];for(int i=0;i<m;i++)q[i]=i;
  auto sep=[](auto&&self,const int*q,int n,int low)->bool{
   if(n==1)return true;
   int u=200,v=-1;
   for(int i=0;i<n-1;i++){
    u=min(u,q[i]);v=max(v,q[i]);if(v-u!=i)continue;
    if((u==low||v==low+n-1)&&self(self,q,i+1,u)&&self(self,q+i+1,n-i-1,u==low?low+i+1:low))return true;
   }
   return false;
  };
  double best=0,price=.55+rng.uni();
  auto p=s.p;
  // Compare exact score differences to avoid floating-point approximation
  // in the implementation's cost recurrence.
  auto benefit=[&](){
   ll gi,ei;fullGEi(p,gi,ei);
   return (gi-s.Gi)*.001*s.invQG-(ei-s.Ei)*.000002-(fullCost(p)-s.cost)*price*INV_B;
  };
  do{
   if(!sep(sep,q,m,0))continue;
   ntotal++;j=l;
   for(int i=0;i<m;i++)for(int k=op.t[q[i]];k<op.t[q[i]+1];k++)p[j++]=s.p[k];
   if(!validOrder(p))continue;
   nfeas++;
   best=max(best,benefit());
  }while(next_permutation(q,q+m));
  int x,y,out[505];double f;
  op.go(s,m,2048,price,0.,0,0,0.,out,x,y,f);
  p=s.p;if(y)copy(out+x,out+y,p.begin()+x);
  if(!validOrder(p)||abs(benefit()-best)>1e-10||abs(f*(.001+38*min(.01,s.invQG))-best)>1e-10){
   fprintf(stderr,"bad %d %d %d %.10f %.10f %.10f\n",m,l,a,best,benefit(),f*(.001+38*min(.01,s.invQG)));abort();
  }
  ncase++;
  if(!(step%3)){
   int root=rng.range(max(1,net.n));vector<int>o(net.p[root],net.p[root]+N);
   if(validOrder(o))s.init(o);else s.init(post);
  }
 }
 fprintf(stderr,"enumerated %d %d %d\n",ncase,ntotal,nfeas);
'''
if __name__=='__main__':
 build(core.replace('M=42,W=16','M=10,W=2048'),'chartExact',test)
