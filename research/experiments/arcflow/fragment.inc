static void fragments(State&s){
 struct Chain{int first,last,count,mn,mx;double moment;};
 struct Conn{int a,b;double prob;};
 Chain c[505];int owner[505],next[505];
 vector<Conn> edges;
 for(auto&e:model.edges)edges.push_back({e.a,e.b,model.prob[e.a][e.b]});
 sort(edges.begin(),edges.end(),[](Conn a,Conn b){return a.prob>b.prob;});
 for(int u=0;u<N;u++){
  owner[u]=u;next[u]=-1;c[u]={u,u,1,lo[u],hi[u],model.centroid[u]-.5};
 }
 double init=s.F(),gain=0.;int keep=0,size=0;
 for(double t:{.72,.48,.3,.18,.09,.03,.0}){
  for(auto&e:edges){
   if(e.prob<t)break;
   int u=owner[e.a],v=owner[e.b];
   auto&a=c[u];auto&b=c[v];
   if(u==v||a.last!=e.a||b.first!=e.b||a.count+b.count>36)continue;
   int l=max(a.mn,b.mn-a.count),r=min(a.mx,b.mx-a.count);
   if(l>r)continue;
   bool ok=true;
   for(int i=a.first;i!=-1&&ok;i=next[i])for(int j=b.first;j!=-1;j=next[j])if(isAnc(i,j)){ok=false;break;}
   if(!ok)continue;
   for(int j=b.first;j!=-1;j=next[j])owner[j]=u;
   next[a.last]=b.first;
   a={a.first,b.last,a.count+b.count,l,r,a.moment+b.moment-b.count*a.count};
  }
  double priority[505];int num=0;
  for(int i=0;i<N;i++)if(owner[i]==i){
   auto&a=c[i];double at=clamp(a.moment/a.count,double(a.mn),double(a.mx));++num;
   for(int j=a.first;j!=-1;j=next[j])priority[j]=at+.5*a.count;
  }
  for(double urgency:{.04,.17,.75}){
   auto p=scheduleBy([&](int last,int v){
    if(last>=0&&next[last]==v)return 10000.;
    double join=last<0?0:priorLink[last][v]+.25*(sv(last,v)/QG_EST-.002*rv(last,v))/model.unit;
    return join-.3*(c[owner[v]].first!=v)-priority[v]/(N*urgency);
   });
   if(!validOrder(p)||fullCost(p)>B||scoreF(p)<=s.F())continue;
   s.init(p);size=N-num;keep=0;
   for(int j=1;j<N;j++)keep+=next[p[j-1]]==p[j];
  }
 }
 if(getenv("SEEDCHECK"))printf("%.7f %d %d %.7f\n",(exp(s.F())-exp(init))*100/U,keep,size,exp(s.F())*100/U);
}
