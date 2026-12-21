   // A feasible candidate assembled from A and B must use an outgoing
   // link from one parent at every vertex, including the path's endpoints.
   if(N<=8){
    auto r=p;double topBoth=max(a.F(),t.F());
    bool seen=false;
    do{
     if(r==p||r==q)continue;
     int next[12],one[12],two[12];
     auto list=[](const vector<int>&v,int*x){
      int u=N;
      for(int y:v)x[u]=y,u=y;
      x[u]=N;
     };
     list(r,next);list(p,one);list(q,two);
     bool ok=true;
     for(int x=0;x<=N;x++)if(next[x]!=one[x]&&next[x]!=two[x])ok=false;
     if(ok&&validOrder(r)){
      ++reconnections;
      topBoth=max(topBoth,scoreF(r));seen=true;
     }
    }while(next_permutation(r.begin(),r.end()));
    State now=a.F()>t.F()?a:t,other=a.F()>t.F()?t:a;
    weave(now,other,12,1e9);
    assert(validOrder(now.p)&&abs(now.F()-topBoth)<1e-11);
    ++crossChecks;withChild+=seen;
   }
