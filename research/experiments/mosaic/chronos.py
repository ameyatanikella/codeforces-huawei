exec((d/'sync.py').read_text())
s=s.replace('struct TimedGraph{','''struct TimedGraph{
 float belief[505][505],shift[505][505],acc[505][505];''')
a='  e.push_back({});'
assert s.count(a)==1
s=s.replace(a,'''  float frac=atof(envs("FRAC",".85")),push=atof(envs("PUSH",".40"));
  auto first=scheduleBy([](int,int u){return smithRatio(u);});
  bool ok=validOrder(first);
  e.push_back({});''')
s=s.replace('   for(int v:preferred[u])if(z++<lim)add(u,v);','''   if(ok){
    double val[505],low=1e15,x=0;
    for(int k=0;k<=highP[u];k++){
     int j=first[k];
     val[k]=x;
     if(k>=lowP[u])low=min(x,low);
     x+=(O[j]*PIN[u]-O[u]*PIN[j])*INV_B/scale;
    }
    for(int k=lowP[u];k<=highP[u];k++)cost[u][k]=(1-frac)*cost[u][k]+frac*gamma*min(25.,val[k]-low);
   }
   for(int v:preferred[u])if(z++<lim)add(u,v);''')
s=s.replace('fee[k]=cost[u][k]+rent[k];','fee[k]=cost[u][k]+rent[k]+shift[u][k];')
s=s.replace('if(value>best)best=value,arg=k;','belief[u][k]=value;if(value>best)best=value,arg=k;')
s=s.replace('    pos[u]=arg;','''    pos[u]=arg;
    for(int k=l;k<=h;k++){belief[u][k]-=best;acc[u][k]=0;}
''')
s=s.replace('   float v=0;\n   for(int k=0;k<N;k++){','''   if(push>0){
    for(int u=0;u<N;u++)for(int j:succ[u]){
     float loss=.5f;
     for(int k=lowP[u];k<highP[j];k++){
      if(k<=highP[u])loss=min(loss,-belief[u][k]);
      if(k+1>=lowP[j])acc[j][k+1]+=loss;
      if(!loss)break;
     }
     loss=.5f;
     for(int k=highP[j];k>lowP[u];k--){
      if(k>=lowP[j])loss=min(loss,-belief[j][k]);
      if(k-1<=highP[u])acc[u][k-1]+=loss;
      if(!loss)break;
     }
    }
    for(int i=0;i<N;i++)for(int k=lowP[i];k<=highP[i];k++)
     shift[i][k]=.65f*shift[i][k]+.35f*push*min(.7f,acc[i][k]);
   }
   float v=0;
   for(int k=0;k<N;k++){''')
