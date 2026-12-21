from pathlib import Path
s=Path('../v25/release.cpp').read_text().replace('int main(){','int main(int argc,char**argv){')
s=s[:s.index(' double maxRowS=0;')]
s+=r'''
 vector<int> p(N);
 FILE* fp=fopen(argv[1],"r");
 for(int &x:p){if(fscanf(fp,"%d",&x)!=1)return 2;--x;}
 if(!validOrder(p)||fullCost(p)>B)return 3;
 State t;t.init(p);
 const double base=t.F();
 static int A[501][501],R[501][501],L[501][501],H[501][501],F[501][501],P[501][501];
 for(int i=0;i<=N;i++){
  for(int j=0;j<=N;j++){
   int a=t.at(i-1),b=t.at(j),c=t.at(i);
   A[i][j]=int(sr(a,b)&131071)-int(sr(a,c)&131071);
   R[i][j]=int(sr(a,b)>>17)-int(sr(a,c)>>17);
  }
  L[i][i]=H[i][i]=N;F[i][i]=N;P[i][i]=-1;
  for(int j=i;j<N;j++){
   int x=p[j];
   L[i][j+1]=min(L[i][j],j-lo[x]);H[i][j+1]=min(H[i][j],hi[x]-j);
   int predmax=P[i][j],first=F[i][j];
   for(int y:pred[x])if(t.pos[y]<i)predmax=max(predmax,t.pos[y]);
   P[i][j+1]=predmax;
   F[i][j+1]=first;
  }
 }
 for(int j=1;j<=N;j++)for(int i=j-1;i>=0;i--){
  int k=F[i+1][j];
  for(int y:succ[p[i]])if(t.pos[y]>=j)k=min(k,t.pos[y]);
  F[i][j]=k;
 }
 double opt[2]={},alpha=.001/max(1e-12,Qsum+t.G);ll n[2]={},valid[2]={},cnt[2]={};
 vector<int> v[2];
 for(int i=0;i<N-1;i++)for(int k=i+1;k<N;k++){
  int l=k+1;
  while(l<=N&&L[k][l]>=k-i&&P[k][l]<i)++l;
  int last=l-1;if(last==k)continue;
  for(int j=i+1;j<=k;j++){
   int a=max(k+1,k+j-i-L[j][k]),b=min({last,j+H[i][j],F[i][j],k+j-i+H[j][k]});
   if(a>b)continue;
   int w=j<k;
   ll oo=t.PO[k]-t.PO[i],pp=t.PP[k]-t.PP[i];
   int g0=A[i][k]+(w?A[k][i]:0),r0=R[i][k]+(w?R[k][i]:0);
   n[w]+=b-a+1;
   for(int l=a;l<=b;l++){
    ll dc=(t.PO[l]-t.PO[j])*pp-(t.PP[l]-t.PP[j])*oo;
    if(t.cost+dc>B)continue;
    ++valid[w];
    int dg=g0+A[j][l]+A[l][w?j:i],dr=r0+R[j][l]+R[l][w?j:i];
    if(alpha*dg-2.e-6*dr-dc*INV_B<=opt[w])continue;
    double gain=logq(t.G+dg*.001)-logq(t.G)-2.e-6*dr-dc*INV_B;
    if(gain<=opt[w])continue;
    v[w]=p;auto &q=v[w];
    auto it=copy(p.begin()+k,p.begin()+l,q.begin()+i);
    it=copy(p.begin()+j,p.begin()+k,it);copy(p.begin()+i,p.begin()+j,it);
    if(!validOrder(q)||fullCost(q)!=t.cost+dc||fabs(scoreF(q)-base-gain)>1.e-10)return 9;
    opt[w]=gain;++cnt[w];
   }
  }
 }
 if(N<15){
  double best[2]={};ll feas[2]={};
  for(int i=0;i<N;i++)for(int j=i+1;j<N;j++)for(int k=j;k<N;k++)for(int l=k+1;l<=N;l++){
   auto q=p;auto it=copy(p.begin()+k,p.begin()+l,q.begin()+i);
   it=copy(p.begin()+j,p.begin()+k,it);copy(p.begin()+i,p.begin()+j,it);
   if(validOrder(q)&&fullCost(q)<=B)++feas[j<k],best[j<k]=max(best[j<k],scoreF(q)-base);
  }
  for(int w=0;w<=1;w++)if(fabs(opt[w]-best[w])>1.e-10||valid[w]!=feas[w])return 8;
 }
 printf("%d,%lld,%lld,%lld,%lld,%.12f,%.12f\n",N,n[0],valid[0],n[1],valid[1],100*exp(base)*expm1(opt[0])/U,100*exp(base)*expm1(opt[1])/U);
}
'''
Path('checkcuts.cpp').write_text(s)
