# Fixed-data screen. Keep exactly one third of a trajectory, optionally using
# observed meetings with the terminal state to rank the alternatives.
exec(open('indexed.py').read())
cut('  for(int j=0;j<m;j++)if(int(net.size', '  net.n=n;net.solve',r'''  int mode=atoi(envs("ERA","0"));
  int budget=atoi(envs("HOLD","560"));
  assert(m>0&&budget<=m);
  vector<int>ids;
  if(mode<=3){
   int span=mode==0?m:budget;
   int off=mode==0?0:(mode-1)*(m-span)/2;
   for(int i=0;i<budget;i++)ids.push_back(off+((2*i+1)*span)/(2*budget));
  }else if(mode<=7){
   int span=(m+budget)/2;
   int off=mode==4?0:mode==5?m-span:mode==6?(m-span)/2:0;
   for(int i=0;i<budget;i++){
    int row=off+((2*i+1)*span)/(2*budget);
    if(mode==7&&i>=budget/2)row+=m-span;
    ids.push_back(row);
   }
  }else if(mode<=9){
   // Exponential density in pseudotime discretized into 7 strata
   // with guaranteed no duplicate samples at the practical budget.
   double power=(mode==8?-1.:1.)*atof(envs("GROWTH","1.7"));
   for(int i=0;i<budget;i++){
    double z=(i+.5)/budget;
    ids.push_back(int(m*log1p(z*expm1(power))/power));
   }
  }else{
   // Count differences exactly in O(N) for each row. Prefer low-cost
   // meetings at nonempty changes, excluding long unchanged stretches.
   int rank[505];for(int j=0;j<N;j++)rank[q[j]]=j;
   int chunk=atoi(envs("CHUNK","1"));
   for(int i=0;i<budget;i+=chunk){
    int qty=min(chunk,budget-i),a=i*m/budget,b=(i+qty)*m/budget;
    vector<pair<double,int>> score;
    for(int j=a;j<b;j++){
     int d=0,hits=0,near=0,whole=0,different=0,changes=0,used=0;
     double mass=0.;
     for(int k=0;k<N;k++){
      int v=net.p[j][k],x=rank[v];
      d+=x>=k;d-=usedPos[q[k]]==j+1||x==k;
      usedPos[v]=j+1;
      assert(d>=0&&d<=N);
      near+=d==1;whole+=!d;used+=d;
      if(x!=k){different++;changes+=d==0;}
      hits+=!d&&v!=q[k];
      mass+=d/(1.+d);
     }
     assert(!d&&changes==hits);
     double p=mode==10?double(hits):mode==11?double(different):mode==12?-mass:
        mode==13?mass:mode==14?double(near):mode==15?double(whole):-double(used);
     score.emplace_back(-p,j);
    }
    sort(score.begin(),score.end());
    for(int r=0;r<qty;r++)ids.push_back(score[r].second);
   }
  }
  sort(ids.begin(),ids.end());
  for(int j:ids){
   if(n!=j)copy_n(net.p[j],N,net.p[n]);n++;
  }
  assert(int(ids.size())==budget&&*ids.begin()>=0&&ids.back()<m&&adjacent_find(ids.begin(),ids.end())==ids.end());
'''.replace('int rank[505]','int rank[505],usedPos[505]={}'))

s='#include <cassert>\n'+s
