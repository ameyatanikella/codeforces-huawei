from pathlib import Path
s=Path('release.cpp').read_text()
s=s[:s.index('int main(')]+Path('joint.inc').read_text()+'\nint main(int argc,char**argv){\n'+s[s.index(' readAll();\n N=(int)readInt();'):s.index(' double maxRowS=0;')]
s+='''
 commonPrefix();
 vector<int> route;FILE* in=fopen(argv[1],"r");int z;
 while(fscanf(in,"%d",&z)==1)route.push_back(z-1);
 fclose(in);
 if(!validOrder(route))return 3;
 ll cost=fullCost(route);ll G0,E0;fullGEi(route,G0,E0);
 ll sum=firstTax[route[0]]+lastTax[route.back()];
 for(int i=1;i<N;i++)sum+=common[route[i-1]][route[i]];
 if(4*(cost-jointMin)<sum)return 5;
 double y=Qsum+.001*G0,actual=100*y/U*exp(-cost*INV_B-.000002*E0);
 if(y<=0||U<=0)return 6;
 auto cap=[&](double charge){
  int n=N+1;vector<double>w(n*n,-1e7);
  for(int u=0;u<N;u++){
   if(!lo[u])w[N*n+u]=-charge*firstTax[u]*INV_B;
   if(hi[u]==N-1)w[u*n+N]=-charge*lastTax[u]*INV_B;
   for(int v=0;v<N;v++)if(canBeAdj(u,v))
    w[u*n+v]=sv(u,v)/y-.002*rv(u,v)-charge*common[u][v]*INV_B;
  }
  auto p=assignment(w,n,-1);
  double a=0;
  for(int j=1;j<=n;j++)a+=w[(p[j]-1)*n+j-1];
  return 100*y/U*exp(a-G0*.001/y-jointMin*INV_B);
 };
 double freeCap=cap(0),joinedCap=cap(.25);
 if(joinedCap+1e-8<actual||joinedCap>freeCap+1e-8)return 7;
 printf("%d,%.10f,%.10f,%.10f,%lld,%lld,%lld,%lld\\n",N,actual,freeCap,joinedCap,cost,B,jointMin,sum);
}
'''
Path('/tmp/ic27/bounds.cpp').write_text(s)
