// Experimental exact-cost subset repair of equal-length, separated fragments.
// cap=0 retains all nondominated labels; cap>0 is an explicitly heuristic truncation.
static long maskCalls=0,maskWins=0;
static double maskGain=0;
static bool subsetSlots(State &s,const vector<int>& slots,int len,int cap,double deadline) {
    int k=slots.size(),sz=1<<k;
    if(k<2||k>14) return false;
    vector<int> owner(N,-1),req(k),low(k),high(k),allow(k);
    vector<ll> tok(k),price(k),inside(k),gapTok(k),gapPrice(k),gapInside(k),fixedPrefix(k);
    vector<double> dg(k*k),de(k*k);
    for(int i=0;i<k;++i) for(int t=0;t<len;++t) owner[s.p[slots[i]+t]]=i;
    for(int i=0;i<k;++i) {
        low[i]=0;high[i]=N-len;ll ctx=0;
        for(int t=0;t<len;++t) {
            int v=s.p[slots[i]+t];
            low[i]=max(low[i],lo[v]-t); high[i]=min(high[i],hi[v]-t);
            inside[i]+=ctx*PIN[v]+POUT[v]*O[v];ctx+=O[v];price[i]+=PIN[v];
            for(int u:pred[v]) {
                int q=owner[u];
                if(q<0) low[i]=max(low[i],s.pos[u]+1-t);
                else if(q!=i) req[i]|=1<<q;
            }
            for(int u:succ[v]) if(owner[u]<0) high[i]=min(high[i],s.pos[u]-1-t);
        }
        tok[i]=ctx;
        for(int j=0;j<k;++j) if(slots[j]>=low[i]&&slots[j]<=high[i]) allow[j]|=1<<i;
    }
    ll prefixCost=0,ctx=L0;
    for(int t=0;t<slots[0];++t) {int v=s.p[t];prefixCost+=ctx*PIN[v]+POUT[v]*O[v];ctx+=O[v];}
    ll prefixTok=ctx;
    for(int j=0;j<k;++j) {
        int start=slots[j]+len,end=j+1<k?slots[j+1]:N;ll tctx=0;
        for(int t=start;t<end;++t) {int v=s.p[t];gapInside[j]+=tctx*PIN[v]+POUT[v]*O[v];tctx+=O[v];gapPrice[j]+=PIN[v];}
        gapTok[j]=tctx;
        if(j+1<k) fixedPrefix[j+1]=fixedPrefix[j]+gapTok[j];
        int before=s.at(slots[j]-1),after=s.at(slots[j]+len);
        double oldG=sv(before,s.p[slots[j]])+sv(s.p[slots[j]+len-1],after);
        double oldE=rv(before,s.p[slots[j]])+rv(s.p[slots[j]+len-1],after);
        for(int i=0;i<k;++i) {
            dg[j*k+i]=sv(before,s.p[slots[i]])+sv(s.p[slots[i]+len-1],after)-oldG;
            de[j*k+i]=rv(before,s.p[slots[i]])+rv(s.p[slots[i]+len-1],after)-oldE;
        }
    }
    vector<ll> sumTok(sz);for(int m=1;m<sz;++m)sumTok[m]=sumTok[m&(m-1)]+tok[__builtin_ctz((unsigned)m)];
    struct Lab{ll c;double g,e;uint64_t path;};
    vector<vector<Lab>> dp(sz);dp[0].push_back({prefixCost,0,0,0});
    const double slope=1.0/max(1.0,Qsum+s.G);
    auto rank=[&](const Lab& a){return a.g*slope-a.c*INV_B-.002*a.e;};
    auto dom=[](const Lab&a,const Lab&b){return a.c<=b.c&&a.g>=b.g-1e-10&&a.e<=b.e+1e-10;};
    for(int m=0;m<sz-1;++m) {
        if((m&63)==0&&elapsed()>deadline) return false;
        if(dp[m].empty())continue;
        int j=__builtin_popcount((unsigned)m); ll ctx=prefixTok+fixedPrefix[j]+sumTok[m];
        int avail=allow[j]&~m;
        for(;avail;avail&=avail-1) {
            int i=__builtin_ctz((unsigned)avail);if(req[i]&~m)continue;
            ll add=ctx*price[i]+inside[i]+(ctx+tok[i])*gapPrice[j]+gapInside[j];
            auto &dest=dp[m|(1<<i)];
            for(const auto &a:dp[m]) {
                Lab b{a.c+add,a.g+dg[j*k+i],a.e+de[j*k+i],a.path|(uint64_t(i)<<(4*j))};
                if(b.c>B)continue;
                bool dominated=false;for(const auto& x:dest)if(dom(x,b)){dominated=true;break;}
                if(dominated)continue;
                dest.erase(remove_if(dest.begin(),dest.end(),[&](const Lab&x){return dom(b,x);}),dest.end());dest.push_back(b);
                if(cap>0&&int(dest.size())>cap) {
                    int cheapest=min_element(dest.begin(),dest.end(),[](const Lab&a,const Lab&b){return a.c<b.c;})-dest.begin();
                    int worst=-1;for(int z=0;z<int(dest.size());++z)if(z!=cheapest&&(worst<0||rank(dest[z])<rank(dest[worst])))worst=z;
                    dest.erase(dest.begin()+worst);
                }
            }
        }
    }
    ++maskCalls;double f=s.F();const Lab*best=nullptr;
    for(const auto&a:dp.back()) {double val=logq(s.G+a.g)-a.c*INV_B-.002*(s.E+a.e);if(val>f+1e-12){f=val;best=&a;}}
    if(!best)return false;
    vector<int> order=s.p;
    for(int j=0;j<k;++j){int i=(best->path>>(4*j))&15;copy_n(s.p.begin()+slots[i],len,order.begin()+slots[j]);}
    if(!validOrder(order)||fullCost(order)!=best->c){fprintf(stderr,"BAD subset repair\n");abort();}
    double gg,ee;fullGE(order,gg,ee);
    if(abs(gg-s.G-best->g)>1e-6||abs(ee-s.E-best->e)>1e-7){fprintf(stderr,"BAD subset metrics\n");abort();}
    maskGain+=f-s.F();++maskWins;considerRoute(s,order);return true;
}
static void subsetRepair(State&s,RNG&rng,int k,double deadline) {
    int len=1+rng.range(3),range=rng.range(3)?min(N,max(35,N/3)):N;
    int begin=rng.range(max(1,N-range+1));vector<int> slots;
    vector<char> used(N,0);
    for(int t=0;t<8*k&&int(slots.size())<k;++t) {
        int a=begin+rng.range(range);if(a+len>N)continue;bool ok=true;
        for(int p=max(0,a-1);p<min(N,a+len+1);++p)if(used[p])ok=false;
        if(!ok)continue;slots.push_back(a);for(int p=a;p<a+len;++p)used[p]=1;
    }
    sort(slots.begin(),slots.end());subsetSlots(s,slots,len,6,deadline);
}
