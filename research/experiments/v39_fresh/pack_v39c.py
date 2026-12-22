import re

s = open("versions/compact/v38_original.cpp").read().replace("\r\n", "\n")

# 1. Line-1 GCC -O3 pragma (strictly before includes; guarded for GCC only)
s = '#if defined(__GNUC__) && !defined(__clang__)\n#pragma GCC optimize("O3")\n#endif\n' + s

# 2. v39 net.p-guided Band
net_band = (
    "Ze uint16_t nEF[505][505];Ze Zc nET=0;"
    "Yd bNE(){if(!net.n){nET=0;Zd;}Zb i=0;i<N;++i)memset(nEF[i],0,sizeof(uint16_t)*N);"
    "Zb r=0;r<net.n;++r){Zf int16_t*w=net.p[r];Zb k=0;k+1<N;++k)nEF[w[k]][w[k+1]]++;}nET=net.n;}"
    "Ze inline Za nStr(Zc a,Zc b){Zd(a<0||b<0||a>=N||b>=N||!nET)?0.0:min(1.0,Za(nEF[a][b])/nET);}"
)
assert "Yp Band{" in s
s = s.replace("Yp Band{", net_band + "Yp Band{", 1)

old_bs = "cash[i]=(ev-grip*(res[a]+bid[b]))/unit+mix*memory0.strength(a,b);"
new_bs = "cash[i]=(ev-grip*(res[a]+bid[b]))/unit+mix*(nET?nStr(a,b):memory0.strength(a,b));"
assert old_bs in s
s = s.replace(old_bs, new_bs, 1)

old_bp = "Za delta=arc(d.last,job[j].from)-prior[j]+share[j?j-1:m]-share[i];value[i][j]=delta/unit;"
new_bp = "Za delta=arc(d.last,job[j].from)-prior[j]+share[j?j-1:m]-share[i];value[i][j]=delta/unit;if(nET&&j!=m&&j!=i&&j!=k){Za ns=rev?nStr(job[j].from,d.last):nStr(d.last,job[j].from);if(ns>0.01)delta+=0.12*unit*ns;}"
assert old_bp in s
s = s.replace(old_bp, new_bp, 1)

# 3. Upgraded Exact/Beam Narrow-Window DP (`eWDP`, exact match to solver_v39c.cpp!)
m_tok = "int main(){" if "int main(){" in s else "Zc main(){"
assert m_tok in s
ewdp = (
    "Yd eWDP(State&s,Za dl){if(N<=15||elapsed()>=dl)Zd;"
    "Zg<Zg<Zc>>C(N+1);Zg<ll>fO(N+1,L0);Zc mC=0;"
    "Zb k=0;k<=N;++k){Zb v=0;v<N;++v){if(hi[v]<k)fO[k]+=O[v];else if(lo[v]<k&&hi[v]>=k)C[k].push_back(v);}"
    "mC=max(mC,(Zc)C[k].size());if(mC>28)Zd;}"
    "Zg<Zg<Zc>>bO(N+1,Zg<Zc>(N,-1));"
    "Zb k=0;k<=N;++k)Zb b=0;b<(Zc)C[k].size();++b)bO[k][C[k][b]]=b;"
    "auto sL=[&](Za sl,Za pr)->Zg<Zc>{"
    "Yp St{Za v,e;uint32_t m;int16_t l,p;};Zg<St>cL,nL;cL.push_back({0.0,0.0,0u,-1,-1});"
    "Zg<Zg<pair<int16_t,int16_t>>>bk(N+1);"
    "constexpr Zc HS=1<<18;Zf Zc BW=min(14000,max(2000,1200000/max(1,N)));Zg<uint64_t>hk(HS,~0ULL);Zg<Zc>hv(HS,-1),tc;tc.reserve(32768);"
    "Zb k=0;k<N;++k){if((k&3)==0&&elapsed()>=dl)Zd{};uint32_t mBM=0;Zc mF=-1;Zg<Zc>el;"
    "Zb v=0;v<N;++v)if(lo[v]<=k&&hi[v]>=k){el.push_back(v);if(hi[v]==k){if(bO[k][v]>=0)mBM|=1u<<bO[k][v];else mF=v;}}"
    "Zc sz=(Zc)C[k].size(),nB[30];Zb b=0;b<sz;++b)nB[b]=bO[k+1][C[k][b]];"
    "Yp EI{Zc v,o,n;uint32_t q;};Zg<EI>ei;"
    "for(Zc v:el){bool fl=false;uint32_t pq=0;for(Zc u:pred[v]){if(hi[u]<k)continue;Zc bu=bO[k][u];if(bu>=0)pq|=1u<<bu;else{fl=true;break;}}if(!fl)ei.push_back({v,bO[k][v],bO[k+1][v],pq});}"
    "nL.clear();for(Zc p:tc){hk[p]=~0ULL;hv[p]=-1;}tc.clear();"
    "Zb si=0;si<(Zc)cL.size();++si){Zf St&st=cL[si];uint32_t mM=mBM&~st.m;"
    "Zc nM=__builtin_popcount(mM)+(mF>=0?1:0);if(nM>1)continue;ll cx=fO[k];uint32_t mm=st.m,pj=0;"
    "while(mm){Zc b=__builtin_ctz(mm);mm&=mm-1;cx+=O[C[k][b]];Zc nb=nB[b];if(nb>=0)pj|=1u<<nb;}"
    "for(Zf auto&e:ei){Zc v=e.v;if(e.o>=0&&((st.m>>e.o)&1u))continue;"
    "if(nM==1){if(mF>=0){if(v!=mF)continue;}else if(e.o<0||!((mM>>e.o)&1u))continue;}"
    "if((e.q&~st.m)!=0)continue;uint32_t nm=pj|(e.n>=0?(1u<<e.n):0u);"
    "Za lk=st.l>=0?(sl*sv(st.l,v)-0.002*rv(st.l,v)):0.0,nv=st.v+lk-pr*Za(cx*PIN[v]+O[v]*POUT[v])*INV_B;"
    "uint64_t ky=((uint64_t)nm<<10)|(uint64_t)(v+1);Zc h=Zc((ky*0x9e3779b97f4a7c15ULL)>>(64-18));"
    "while(hk[h]!=~0ULL&&hk[h]!=ky)h=(h+1)&(HS-1);"
    "if(hk[h]==~0ULL){if((Zc)tc.size()>=HS-1024)continue;hk[h]=ky;hv[h]=(Zc)nL.size();tc.push_back(h);nL.push_back({nv,nv,nm,(int16_t)v,(int16_t)si});}"
    "else{Zc ix=hv[h];if(nv>nL[ix].v){nL[ix].v=nv;nL[ix].p=(int16_t)si;}}}}"
    "if(nL.empty())Zd{};"
    "if((Zc)nL.size()>BW){Zc sN=(Zc)C[k+1].size();uint32_t fN=(sN==32)?~0u:((1u<<sN)-1u);ll fP=0;"
    "Zb v=0;v<N;++v)if(lo[v]>k)fP+=PIN[v];Za pS=pr*INV_B;"
    "for(auto&st:nL){ll nc=fO[k+1],rP=0,rF=0;Za rL=res[st.l];uint32_t m1=st.m;"
    "while(m1){Zc b=__builtin_ctz(m1);m1&=m1-1;nc+=O[C[k+1][b]];}"
    "uint32_t m0=fN&~st.m;while(m0){Zc b=__builtin_ctz(m0);m0&=m0-1;Zc u=C[k+1][b];rP+=PIN[u];rF+=O[u]*POUT[u];rL+=res[u]+bid[u];}"
    "st.e=st.v+rL-pS*(Za(nc)*(fP+rP)+Za(rF));}"
    "nth_element(nL.begin(),nL.begin()+BW,nL.end(),[](Zf St&a,Zf St&b){Zd a.e>b.e;});nL.resize(BW);}"
    "auto&bL=bk[k+1];bL.resize(nL.size());Zb i=0;i<(Zc)nL.size();++i)bL[i]={nL[i].l,nL[i].p};cL.swap(nL);}"
    "if(cL.empty())Zd{};Zc bi=0;Zb i=1;i<(Zc)cL.size();++i)if(cL[i].v>cL[bi].v)bi=i;"
    "Zg<Zc>od(N);Zc ci=bi;Zb k=N;k>=1;--k){od[k-1]=bk[k][ci].first;ci=bk[k][ci].second;}Zd od;};"
    "Za pr=1.0;Zb it=0;it<5&&elapsed()<dl;++it){Za sl=1.0/max(1.0,Qsum+(BEST.p.empty()?s.G:BEST.G));"
    "auto p=sL(sl,pr);if(p.empty())break;ll c=fullCost(p);Za pB=BEST_F;considerRoute(s,p);"
    "if(c>B)pr=min(1e6,pr*2.5+0.5);else if(pr>1.0)pr=max(1.0,0.5*(1.0+pr));else if(it>=1&&fabs(BEST_F-pB)<1e-12)break;}}"
)
s = s.replace(m_tok, ewdp + m_tok, 1)

old_edp_call = "Zt N<=15)exactBitmaskDP(cur,min(TL*0.30,Zw+0.6))"
new_edp_call = "Zt N<=15)exactBitmaskDP(cur,min(TL*0.30,Zw+0.6));else eWDP(cur,min(TL*0.28,Zw+0.65))"
assert old_edp_call in s
s = s.replace(old_edp_call, new_edp_call, 1)

old_fin = "if(N>=50&&!BEST.p.empty()){Za tm=Zw Zt net.n)net.solve(cur,min(TL*.945,tm\n+TL*0.05));Ze Band w;w.apply(cur,rng,TL*.98);}"
new_fin = "if(N>=50&&!BEST.p.empty()){Za tm=Zw Zt net.n)net.solve(cur,min(TL*.945,tm+TL*0.05));bNE();Za pBF=BEST_F;Ze Band w;w.apply(cur,rng,TL*.98);if(net.n&&BEST_F>pBF+1e-12&&Zw<TL*.990){cur=BEST;net.solve(cur,min(TL*.992,Zw+TL*0.015),max(0,net.n-960));}}"
assert old_fin in s
s = s.replace(old_fin, new_fin, 1)

# 4. Safe whole-word identifier shortening (skip #include/#pragma/#if/#el/#end lines!)
renames = {
    "WindowPenalty": "WP_",
    "precedenceBlock": "pBk",
    "precedenceSwap": "pSw",
    "propagateWindows": "pWn",
    "updateCoalitions": "uCl",
    "prepareIncoming": "pIn",
    "initialExtraPrice": "iEP",
    "cycleCoverPath": "cCP",
    "exactBitmaskDP": "eBD",
    "frontierSearch": "fSr",
    "considerRoute": "cRt",
    "validOrder": "vOr",
    "smithRatio": "sRt",
    "budgetPhase": "bPh",
    "feasibleMove": "fMv",
    "feasibleBlock": "fBk",
    "feasibleSwap": "fSw",
    "makeCandidates": "mCd",
    "refreshBad": "rBd",
    "repairToward": "rTw",
    "sidneyOrder": "sOr",
    "jointSeeds": "jSd",
    "exactBudget": "eBg",
    "smallSearch": "sSr",
    "mergeChains": "mCh",
    "closeWindows": "cWn",
    "feasibleSamples": "fSm",
    "impossible": "iMP",
    "forbidden": "fBD",
    "multiplier": "mLp",
    "mainPass": "mPs",
    "preferred": "pRf",
    "fullCost": "fCs",
    "applyMove": "aMv",
    "applyBlock": "aBk",
    "applySwap": "aSw",
    "deltaBlock": "dBk",
    "deltaSwap": "dSw",
    "freeAll": "fAl",
    "dueOrder": "dOr",
    "incumbent": "iCb",
    "candidate": "cDd",
    "accepted": "aCp",
    "fraction": "fRc",
    "shortlist": "sLt",
    "recovery": "rCv",
    "extension": "eXt",
    "cooldown": "cDn",
    "stopsoft": "sSf",
    "initprice": "iPr",
    "valuePrice": "vPr",
    "scheduleBy": "sBy",
    "listSchedule": "lSc",
    "coalFwd": "cFw",
    "coalBwd": "cBw",
    "estimateT0": "eT0",
    "canBeAdj": "cBA",
    "smithWithin": "sWi",
    "bestSeedF": "bSF",
    "bestSeedCost": "bSC",
    "rebuild": "rBl",
    "ranking": "rNk",
    "choices": "cHc",
    "selected": "sLc",
    "remCount": "rCt",
    "distance": "dSt",
    "earliest": "eRl",
    "required": "rQr",
    "generation": "gNr",
    "firstSucc": "fSc",
    "lastPred": "lPr",
    "available": "aVl",
    "combined": "cMb",
    "junction": "jNc",
    "edgeScale": "eSc",
    "edgePrices": "ePr",
    "slotPrices": "sPr",
    "pairCuts": "pCt",
    "crossVal": "cVl",
    "heatBath": "hBt",
    "chainStep": "cSt",
    "fourPrec": "fPr",
    "fourFeas": "fFs",
    "fourApply": "fAp",
    "LinkHistory": "LH_",
    "Survival": "SV_",
    "Trellis": "TR_",
    "timeoutR": "tOR",
    "prevDepth": "pDp",
    "nextMerge": "nMg",
    "pivotRng": "pRg",
    "cheapest": "cHp",
    "inversion": "iNv",
    "costWeight": "cWt",
    "gainWeight": "gWt",
    "coverBound": "cBd",
    "maxRowS": "mRS",
    "bestLast": "bLt",
    "bestVal": "bVl",
    "costTerm": "cTm",
    "solveLinear": "sLn",
    "expires": "eXp",
    "strength": "sTg",
    "memory0": "mM0",
    "response": "rSp",
    "movement": "mVm",
    "switched": "sWc",
}
for old, new in renames.items():
    assert not re.search(rf'\b{new}\b', s), f"Collision on {new}!"

lines_out = []
for l in s.split("\n"):
    if l.startswith("#include") or l.startswith("#pragma") or l.startswith("#if") or l.startswith("#el") or l.startswith("#end"):
        lines_out.append(l)
    else:
        for old, new in renames.items():
            l = re.sub(rf'\b{old}\b', new, l)
        lines_out.append(l)
s = "\n".join(lines_out)

out_path = "versions/compact/v39c.cpp"
open(out_path, "w").write(s)
lf = len(s.encode()); nl = s.count("\n"); crlf = lf + nl
print(f"Packed {out_path}: {nl} lines, {lf} LF B, {crlf} CRLF B (headroom {65536 - crlf} B)")
assert crlf <= 65536, f"TOO BIG: {crlf}"
