static vector<ll> edgeCostPenalty;
static void buildEdgeCostPenalty() {
    vector<int> ids(N);iota(ids.begin(),ids.end(),0);
    sort(ids.begin(),ids.end(),[](int a,int b){
        bool za=O[a]==0&&PIN[a]==0,zb=O[b]==0&&PIN[b]==0;
        if(za!=zb)return za;
        ll l=O[a]*PIN[b],r=O[b]*PIN[a];return l!=r?l<r:a<b;
    });
    vector<ll> po(N+1),pw(N+1),single(N);
    for(int i=0;i<N;++i){po[i+1]=po[i]+O[ids[i]];pw[i+1]=pw[i]+PIN[ids[i]];}
    auto interaction=[&](ll p,ll w){
        int l=0,r=N;while(l<r){int m=(l+r)/2;if(O[ids[m]]*w<=p*PIN[ids[m]])l=m+1;else r=m;}
        return po[l]*w+p*(pw[N]-pw[l]);
    };
    for(int a=0;a<N;++a)single[a]=interaction(O[a],PIN[a])-O[a]*PIN[a];
    edgeCostPenalty.assign(N*N,0);
    for(int a=0;a<N;++a)for(int b=0;b<N;++b)if(a!=b){
        ll p=O[a]+O[b],w=PIN[a]+PIN[b];
        ll paired=interaction(p,w)-min(p*PIN[a],O[a]*w)-min(p*PIN[b],O[b]*w);
        edgeCostPenalty[a*N+b]=O[a]*PIN[b]+paired-single[a]-single[b]+min(O[a]*PIN[b],O[b]*PIN[a]);
    }
}
static void costCandidates(int mode) {
    if(candidateLegal.size()!=size_t(N*N))return;
    buildEdgeCostPenalty();
    double factor=QG_EST/B*(mode==6?.25:1.0);
    for(int a=0;a<N;++a){
        vector<int> raw,ranked;vector<double> score(N);
        for(int b=0;b<N;++b)if(candidateLegal[a*N+b]){raw.push_back(b);score[b]=wEdge(a,b)-factor*edgeCostPenalty[a*N+b];}
        ranked=raw;int count=min(24,int(raw.size()));
        partial_sort(raw.begin(),raw.begin()+count,raw.end(),[&](int b,int c){return wEdge(a,b)>wEdge(a,c);});
        partial_sort(ranked.begin(),ranked.begin()+count,ranked.end(),[&](int b,int c){return score[b]>score[c];});
        raw.resize(count);ranked.resize(count);
        if(mode!=5)preferred[a]=ranked;
        else{vector<int> merged;for(int j=0;j<count&&int(merged.size())<count;++j)for(int v:{ranked[j],raw[j]})
            if(int(merged.size())<count&&find(merged.begin(),merged.end(),v)==merged.end())merged.push_back(v);
            preferred[a]=std::move(merged);}
    }
}
