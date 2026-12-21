exec((d/'envelope.py').read_text())
a=s.index('  struct Block{ll o,w;int n;};',s.index('struct Envelope{'))
b=s.index('  for(int u=0;u<N;u++)for(int v=0;v<N;v++){',a)
s=s[:a]+'''  int cheap[505];double depth=atof(envs("VALUE",".65"));
  // Project each job's marginal insertion cost onto a convex function
  // on its own window. Fixed-order pairs do not affect that job's price.
  for(int u=0;u<N;u++){
   auto*q=charge[u];int stack[505],h=0;
   ll val=0;int start=lo[u];q[start]=0;stack[h++]=start;
   for(int j=start+1;j<=hi[u];j++){
    int v=p[j-1];
    if(!isAnc(u,v)&&!isAnc(v,u))val+=O[v]*PIN[u]-O[u]*PIN[v];
    q[j]=val*INV_B;
    while(h>=2){
     int a=stack[h-2],b=stack[h-1];
     if((q[b]-q[a])*(j-b)<=(q[j]-q[b])*(b-a))break;
     --h;
    }
    stack[h++]=j;
   }
   for(int j=1;j<h;j++){
    int a=stack[j-1],b=stack[j];
    double m=(q[b]-q[a])/(b-a);
    for(int z=a+1;z<b;z++)q[z]=q[a]+(z-a)*m;
   }
   for(int j=start;j<=hi[u];j++)q[j]=depth*q[j]+(1.-depth)*prof[u][j]*INV_B;
   cheap[u]=int(min_element(q+lo[u],q+hi[u]+1)-q);
   double low=q[cheap[u]];
   for(int j=lo[u];j<=hi[u];j++)q[j]-=low;
  }
''' + s[b:]
s=s.replace('for(int j=start;j<=hi[u];j++)q[j]=depth*q[j]+(1.-depth)*prof[u][j]*INV_B;', 'for(int j=start;j<=hi[u];j++)q[j]=depth*q[j]+(1.-depth)*prof[u][clamp(j,lowP[u],highP[u])]*INV_B;')
s=s.replace('envs("UPDATES","0")','envs("UPDATES","3")').replace('envs("POT",".7")','envs("POT",".45")')
