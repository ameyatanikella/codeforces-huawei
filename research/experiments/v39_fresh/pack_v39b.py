import re

s = open("versions/compact/v38_original.cpp").read().replace("\r\n", "\n")

# 1. Line-1 GCC -O3 pragma (guarded for GCC only!)
s = '#if defined(__GNUC__) && !defined(__clang__)\n#pragma GCC optimize("O3")\n#endif\n' + s

# 2. v39 net.p-guided Band right before `Yp Band{`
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

# 3. Exact Narrow-Window DP (`eWDP`) right before `Zc main(){` (or `int main(){`)
m_tok = "int main(){" if "int main(){" in s else "Zc main(){"
assert m_tok in s
ewdp = (
    "Yd eWDP(State&s,Za dl){if(N<=15||elapsed()>=dl)Zd;"
    "Zg<Zg<Zc>>C(N+1);Zg<ll>fO(N+1,L0);Zc mC=0;"
    "Zb k=0;k<=N;++k){Zb v=0;v<N;++v){if(hi[v]<k)fO[k]+=O[v];else if(lo[v]<k&&hi[v]>=k)C[k].push_back(v);}"
    "mC=max(mC,(Zc)C[k].size());if(mC>20)Zd;}"
    "Zg<Zg<Zc>>bO(N+1,Zg<Zc>(N,-1));"
    "Zb k=0;k<=N;++k)Zb b=0;b<(Zc)C[k].size();++b)bO[k][C[k][b]]=b;"
    "auto sL=[&](Za sl,Za pr)->Zg<Zc>{"
    "Yp St{uint32_t m;int16_t l;Za v;Zc p;};Zg<Zg<St>>ly(N+1);ly[0].push_back({0u,-1,0.0,-1});"
    "constexpr Zc HS=1<<17,MS=24000;Zg<uint64_t>hk(HS,~0ULL);Zg<Zc>hv(HS,-1),tc;tc.reserve(16384);"
    "Zb k=0;k<N;++k){if((k&7)==0&&elapsed()>=dl)Zd{};Zc mBM=0,mF=-1;Zg<Zc>el;"
    "Zb v=0;v<N;++v)if(lo[v]<=k&&hi[v]>=k){el.push_back(v);if(hi[v]==k){if(bO[k][v]>=0)mBM|=1<<bO[k][v];else mF=v;}}"
    "Zc sz=(Zc)C[k].size(),nB[22];Zb b=0;b<sz;++b)nB[b]=bO[k+1][C[k][b]];"
    "Yp EI{Zc v,o,n;uint32_t q;};Zg<EI>ei;"
    "for(Zc v:el){bool bk=false;uint32_t pq=0;for(Zc u:pred[v]){if(hi[u]<k)continue;Zc bu=bO[k][u];if(bu>=0)pq|=1u<<bu;else{bk=true;break;}}if(!bk)ei.push_back({v,bO[k][v],bO[k+1][v],pq});}"
    "auto&cL=ly[k];auto&nL=ly[k+1];for(Zc p:tc){hk[p]=~0ULL;hv[p]=-1;}tc.clear();"
    "Zb si=0;si<(Zc)cL.size();++si){Zf St&st=cL[si];uint32_t mM=(uint32_t)mBM&~st.m;"
    "Zc nM=__builtin_popcount(mM)+(mF>=0?1:0);if(nM>1)continue;ll cx=fO[k];uint32_t mm=st.m,pj=0;"
    "while(mm){Zc b=__builtin_ctz(mm);mm&=mm-1;cx+=O[C[k][b]];Zc nb=nB[b];if(nb>=0)pj|=1u<<nb;}"
    "for(Zf auto&e:ei){Zc v=e.v;if(e.o>=0&&((st.m>>e.o)&1u))continue;"
    "if(nM==1){if(mF>=0){if(v!=mF)continue;}else if(e.o<0||!((mM>>e.o)&1u))continue;}"
    "if((e.q&~st.m)!=0)continue;uint32_t nm=pj|(e.n>=0?(1u<<e.n):0u);"
    "Za lk=st.l>=0?(sl*sv(st.l,v)-0.002*rv(st.l,v)):0.0,nv=st.v+lk-pr*Za(cx*PIN[v]+O[v]*POUT[v])*INV_B;"
    "uint64_t ky=((uint64_t)nm<<10)|(uint64_t)(v+1);Zc h=Zc((ky*0x9e3779b97f4a7c15ULL)>>(64-17));"
    "while(hk[h]!=~0ULL&&hk[h]!=ky)h=(h+1)&(HS-1);"
    "if(hk[h]==~0ULL){if((Zc)nL.size()>=MS)Zd{};hk[h]=ky;hv[h]=(Zc)nL.size();tc.push_back(h);nL.push_back({nm,(int16_t)v,nv,si});}"
    "else{Zc ix=hv[h];if(nv>nL[ix].v){nL[ix].v=nv;nL[ix].p=si;}}}}"
    "if(nL.empty())Zd{};}"
    "auto&fn=ly[N];if(fn.empty())Zd{};Zc bi=0;Zb i=1;i<(Zc)fn.size();++i)if(fn[i].v>fn[bi].v)bi=i;"
    "Zg<Zc>od(N);Zc ci=bi;Zb k=N;k>=1;--k){od[k-1]=ly[k][ci].l;ci=ly[k][ci].p;}Zd od;};"
    "Za pr=1.0;Zb it=0;it<5&&elapsed()<dl;++it){Za sl=1.0/max(1.0,Qsum+(BEST.p.empty()?s.G:BEST.G));"
    "auto p=sL(sl,pr);if(p.empty())break;ll c=fullCost(p);Za pB=BEST_F;considerRoute(s,p);"
    "if(c>B)pr=min(1e6,pr*2.5+0.5);else if(pr>1.0)pr=max(1.0,0.5*(1.0+pr));else if(it>=1&&fabs(BEST_F-pB)<1e-12)break;}}"
)
s = s.replace(m_tok, ewdp + m_tok, 1)

old_edp_call = "Zt N<=15)exactBitmaskDP(cur,min(TL*0.30,Zw+0.6))"
new_edp_call = "Zt N<=15)exactBitmaskDP(cur,min(TL*0.30,Zw+0.6));else eWDP(cur,min(TL*0.25,Zw+0.45))"
assert old_edp_call in s
s = s.replace(old_edp_call, new_edp_call, 1)

old_fin = "if(N>=50&&!BEST.p.empty()){Za tm=Zw Zt net.n)net.solve(cur,min(TL*.945,tm\n+TL*0.05));Ze Band w;w.apply(cur,rng,TL*.98);}"
new_fin = "if(N>=50&&!BEST.p.empty()){Za tm=Zw Zt net.n)net.solve(cur,min(TL*.945,tm+TL*0.05));bNE();Za pBF=BEST_F;Ze Band w;w.apply(cur,rng,TL*.98);if(net.n&&BEST_F>pBF+1e-12&&Zw<TL*.990){cur=BEST;net.solve(cur,min(TL*.992,Zw+TL*0.015),max(0,net.n-960));}}"
assert old_fin in s
s = s.replace(old_fin, new_fin, 1)

# 4. Safe whole-word identifier shortening (skip #define lines so macros remain untouched!)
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

}
for old, new in renames.items():
    assert not re.search(rf'\b{new}\b', s), f"Collision on {new}!"
# Apply ONLY on non-preprocessor lines (except #define lines where old might appear in macro body — actually check if any macro body uses old!)
lines_out = []
for l in s.split("\n"):
    if l.startswith("#include") or l.startswith("#pragma") or l.startswith("#if") or l.startswith("#el") or l.startswith("#end"):
        lines_out.append(l)
    else:
        for old, new in renames.items():
            l = re.sub(rf'\b{old}\b', new, l)
        lines_out.append(l)
s = "\n".join(lines_out)

out_path = "versions/compact/v39b.cpp"
open(out_path, "w").write(s)
lf = len(s.encode()); nl = s.count("\n"); crlf = lf + nl
print(f"Packed {out_path}: {nl} lines, {lf} LF B, {crlf} CRLF B (headroom {65536 - crlf} B)")
assert crlf <= 65536, f"TOO BIG: {crlf}"
