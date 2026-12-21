    // Compare the crossing interval with direct reconstruction.
    State mid=a;applyMove(mid,m);
    int xMin=N,xMax=-1,yMin=N,yMax=-1;
    for(int u=0;u<N;u++)for(int v:succ[u])if(mid.pos[u]>mid.pos[v]){
     xMin=min(xMin,mid.pos[u]);xMax=max(xMax,mid.pos[u]);
     yMin=min(yMin,mid.pos[v]);yMax=max(yMax,mid.pos[v]);
    }
    if(xMax>=0)for(int x=0;x<N;x++)for(int y=x+1;y<N;y++)for(int z=y+1;z<=N;z++){
     Move h{0,x,y,z-1};
     bool predicted=x<=yMin&&yMin<=yMax&&yMax<y&&y<=xMin&&xMax<z&&precedenceBlock(mid,h);
     auto r=mid.p;rotate(r.begin()+x,r.begin()+y,r.begin()+z);
     int pos[10];for(int n=0;n<N;n++)pos[r[n]]=n;
     bool ok=true;for(int u=0;u<N;u++)for(int v:succ[u])if(pos[u]>=pos[v])ok=false;
     assert(predicted==ok);repairs++;legalRepairs+=ok;
    }
