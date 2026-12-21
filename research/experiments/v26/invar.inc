   // Exhaustively verify the determinant and the open-path sentinel.
   // Under transposition, reverse X,Y and swap both resource coordinates.
   for(int i=0;i<N;i++)for(int j=i+1;j<N;j++)for(int k=j+1;k<=N;k++){
    Move m{0,i,j,k-1};deltaBlock(a,m);
    auto q=p;rotate(q.begin()+i,q.begin()+j,q.begin()+k);
    ll f=fullCost(q)-a.cost;
    assert(f==m.dC);
    int c[3]={i,j,k};ll dc=0;
    for(int z=0;z<3;z++){
     int x=c[z],y=c[(z+1)%3];
     dc+=(a.PP[x]+3971)*(a.PO[y]-21251)-(a.PO[x]-21251)*(a.PP[y]+3971);
    }
    assert(dc==f);
    auto mirrored=[&](const vector<int>&o){
     ll z=0,tok=0;
     for(auto it=o.rbegin();it!=o.rend();it++){z+=tok*O[*it];tok+=PIN[*it];}
     return z;
    };
    assert(mirrored(q)-mirrored(p)==f);
    auto prices=[&](const vector<int>&o){
     ll t=0;
     for(int v=0;v<=N;v++){
      int x=(!v?N:o[v-1]),y=v==N?N:o[v];
      t+=(x+2)*515-(y+4)*2701;
     }
     return t;
    };
    assert(prices(q)==prices(p));
    ++geometric;
   }
