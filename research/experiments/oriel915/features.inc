 if(auto path=getenv("START")){
  auto f=fopen(path,"r");int size=0,rev=0;double time0=0,F0=0;
  if(!f||fscanf(f,"start %d %lf %lf %d",&size,&time0,&F0,&rev)!=4)return 2;
  vector<int>p(N);
  auto scanrow=[&](auto &q){for(int i=0;i<N;i++){int a=0;if(fscanf(f,"%d",&a)!=1)exit(3);q[i]=a-1;}};
  scanrow(p);State s;
  int final1[505],final2[505],qual[505];
  auto put=[&](int*q){for(int j=0;j<N;j++)q[p[j]]=j+1<N?p[j+1]:-1;};
  put(final1);for(int k=size-1;k>=0;k-=16){scanrow(net.p[net.n]);net.n++;}
  fclose(f);
  f=fopen(envs("FINAL",""),"r");scanrow(p);fclose(f);put(final2);
  if(auto a=getenv("ALT")){f=fopen(a,"r");scanrow(p);fclose(f);}
  put(qual);
  for(int epoch:{201,91,36}){
   if(epoch>=net.n)continue;
   for(int i=0;i<N;i++)p[i]=net.p[epoch][i];
   s.init(p);edgePrices(s.invQG);alternatives(s);makeCandidates();initQ(12);
   joint.init(s);double r=joint.scale;
   for(int u=0;u<N;u++){
    int i=s.pos[u];
    int rank[505]={};
    for(int a=0;a<PREFN[u];a++)rank[PREF[u*24+a]&65535]=a+1;
    for(int v=0;v<N;v++){
     if(weight[u][v]<-1e4||s.pos[v]==i+1)continue;
     double a=(sv(u,v)*s.invQG-rv(u,v)*.002)*r;
     double gap=a-r*(res[u]+bid[v]);
     int q=(final2[u]==v),bb=(qual[u]==v),best=final1[u]==v;
     int tag=rank[v];
     double rate=tag||gap>-.29?1.:.038;
     if(!q&&!bb&&!best&&rng.uni()>rate)continue;
     auto f=joint.prices(s,u,v);
     double ox=joint.oldOut[u],ix=joint.oldIn[v];
     unsigned label=(q||bb||best);
     double tmp[]={double(epoch),double(u),double(v),double(best),double(q),double(bb),double(tag),label?1.:1./rate,1.,a,gap,max(gap,0.),clamp(ox,-1.,1.),clamp(ix,-1.,1.),min(2.,r*tax[u][v]),min(1.,r*tax[u][v]*5),clamp(f.meeting,-1.,2.),min(.25,max(0.,f.meeting)),clamp(f.cut,-1.,2.),clamp(f.avoid,-1.,2.),min(1.,f.proximity/95),min(1.,f.proximity/12),min(1.,f.hard/20),double(f.hard>0),min(1.,f.side/16),min(1.,f.far/50),f.diag,clamp(f.low,-1.,2.),clamp(f.high,-1.,2.),min(1.,f.slack/100),min(1.,f.simple/18),min(1.,f.tension/40),double(f.side>0),max(-.7,min(.7,ox+ix)),double(tag==1),min(.45,max(-.45,gap)),double(f.proximity<4)};
     float row[sizeof(tmp)/sizeof(double)];copy_n(tmp,sizeof(tmp)/sizeof(double),row);
     fwrite(row,sizeof(row),1,stdout);
    }
   }
  }
  return 0;
 }
