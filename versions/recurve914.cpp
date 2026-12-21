#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC optimize("O3")
#endif
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <functional>
#include <limits>
#include <numeric>
#include <queue>
#include <string>
#include <vector>
using namespace std;using ll=long long;static chrono::steady_clock::time_point T_START;static clock_t CPU_START;static bool CPU_BUDGET=false;
#if defined(_WIN32) || defined(MOCK_WIN)
#ifdef _WIN32
extern "C" __declspec(dllimport)int __stdcall GetProcessTimes(void*,void*,void*,void*,void*);static double processCPU(){uint64_t c=0,e=0,k=0,u=0;if(!GetProcessTimes((void*)(intptr_t)-1,&c,&e,&k,&u))return-1.0;return(double)(k+u)*1e-7;}
#else
#include <sys/resource.h>
static double processCPU(){rusage r;if(getrusage(RUSAGE_SELF,&r))return-1.0;return r.ru_utime.tv_sec+r.ru_stime.tv_sec+1e-6*(r.ru_utime.tv_usec+r.ru_stime.tv_usec);}
#endif
static double elapsed(){double wall=chrono::duration<double>(chrono::steady_clock::now()-T_START).count();if(!CPU_BUDGET)return wall;static double lastWall=-1.0,lastCPU=0.0;if(wall-lastWall>0.005){double c=processCPU();lastCPU=c>=0.0?c:wall;lastWall=wall;}static double used=0.;used=max(used,lastCPU+(wall-lastWall));return max(used,.5*wall);}
#else
static double elapsed(){double wall=chrono::duration<double>(chrono::steady_clock::now()-T_START).count();if(!CPU_BUDGET)return wall;double cpu=double(clock()-CPU_START)/CLOCKS_PER_SEC;return max(cpu,wall*(4.75/4.82));}
#endif
#define Za double
#define Zb for(int
#define Zc int
#define Zd return
#define Ze static
#define Zf continue;
#define Zg vector
#define Zh const
#define Zi uint32_t
#define Zj ;for(
#define Zk State&s
#define Zl junction
#define Zm push_back(
#define Zn WindowPenalty
#define Zo unsigned
#define Zp State
#define Zq ;if(
#define Zr false;
#define Zs shortlist
#define Zt rng.range
#define Zu uint64_t
#define Zv elapsed()
#define Zw pressure
#define Zx (size_t
#define Zy size_t
#define Zz best
#define Z0 range
#define Z1 deadline
#define Z2 price
#define Z3 s.p
#define Z4 auto
#define Z5 [505]
#define Z6 Ze inline
#define Z7 Zg<Zc
#define Z8 numeric_limits<Za>::infinity()
#define Z9 Zb v=0;v<N;
#define Ya Zb i=0;i
#define Yb ){Zc
#define Yc Zd Zr
#define Yd Ze void
#define Ye Zb u=0;u<N;u++)
#define Yf Zb u=0;u<N;u++
#define Yg s.invQG
#define Yh Zk,Zh Move&m
#define Yi s.pos
#define Yj offerBest(s);
#define Yk Zb k=0;k
#define Yl .size()
#define Ym begin()
#define Yn s.PO
#define Yo Zb u=0;u<N;
#define Yp struct
#define Yq next
#define Yr offerBest
#define Ys bool
#define Yt Zd true;
#define Yu void
#define Yv count
#define Yw Zh Zk
#define Yx s.PP
#define Yy width
#define Yz min(
#define Y0 Zb k
#define Y1 precedenceBlock(s
#define Y2 (Zc a,Zc b)
#define Y3 recent
#define Y4 while(
#define Y5 else
#define Y6 ){if(
#define Y7 prefix
#define Y8 sizeof(Zc)
#define Y9 Zb j=0;j
#define Xa Zb a=0;a
#define Xb cost
#define Xc ;Zc
#define Xd weight
#define Xe distance
#define Xf IN[IP]>='0'&&IN[IP]<='9')
#define Xg right
#define Xh fraction
#define Xi Yb a=m.a,b=m.b,c
#define Xj break;
#define Xk max(
#define Xl impossible
#define Xm 524287)
#define Xn __builtin_ctzll
#define Xo value
#define Xp diff
#define Xq mainPass
#define Xr empty()
#define Xs readInt()
#define Xt )Zf Zc
#define Xu Z3[k]
#define Xv second
#define Xw m.type
#define Xx [&](Zc
#define Xy INV_B
#define Xz start
#define X0 front
#define X1 last
#define X2 left
#define X3 side
#define X4 validOrder
#define X5 int16_t
#define X6 preferred
#define X7 forbidden
#define X8 RNG&rng
#define X9 total
#define Va rng.Yq()
#define Vb rng
#define Vc frac
#define Vd iters
#define Ve Ze Za
#define Vf Ze Zc
#define Vg 131071)
#define Vh }if(
#define Vi scale
#define Vj expandChain
#define Vk Zh Za
#define Vl Y5 if(
#define Vm Zb v:succ
#define Vn delta
#define Vo netEdgeTotal
#define Vp ;Za
#define Vq &65535
#define Vr applyMove(s,m)
#define Vs Zb u:pred[v]
#define Vt mask
#define Vu >>17)
#define Vv hi[v]
#define Vw smithRatio
#define Vx before
#define Vy Ya<N;i++
#define Vz Yi[v]
#define V0 m.c
#define V1 m.a
#define V2 Zg<char>
#define V3 coalFwd
#define V4 constexpr Zc
#define V5 lo[v]
#define V6 x=Z3[a],y=Z3
#define V7 clamp(
#define V8 Z9 v++)if
#define V9 Move
#define Ua Zh Zc
#define Ub PIN[v]
#define Uc deltaF(s,m
#define Ud Zb b=0;b
#define Ue )Zf Za
#define Uf (IN[IP++]-'0')
#define Ug ;Zb
#define Uh s.at
#define Ui dGi;s.Ei+=m.dEi;s.syncGE(
#define Uj 1.0
#define Uk coalBwd
#define Ul units
#define Um chain
#define Un Za Z2,Za Zw
#define Uo Yn[b]-Yn[a]
#define Up .001+38*Yz.01,Yg)
#define Uq invT
#define Ur __builtin_ctz
#define Us Z3[i
#define Ut prepareIncoming()
#define Uu -0.002*rv
#define Uv Yx[b]-Yx[a]
#define Uw fullCost(p)
#define Ux accepted
#define Uy makeCandidates()
#define Uz r.Z0
#define U0 IN[IP]==
#define U1 BEST.p.Xr
#define U2 Ya<N;++i
#define U3 resize
#define U4 BEST_F
#define U5 freeAll
#define U6 multiplier
#define U7 reject
#define U8 memory0
#define U9 tokens
#define Wa offset
#define Wb fill_n
#define Wc bestSeedCost
#define Wd u][v]
#define We 1e-12
#define Wf order
#define Wg depth
#define Wh key
#define Wi carry
#define Wj slope
#define Wk feasibleSamples
#define Wl Z6 Ys
#define Wm (Zc)
#define Wn Y0=a;k<b;k++
#define Wo ;}Zc
#define Wp deltaBlock(s,m)
#define Wq len
#define Wr BADN
#define Ws cells
#define Wt first
#define Wu init(
#define Wv >>32)
#define Ww Z9++v
#define Wx assign(N
#define Wy Zn::Xe
#define Wz win.X9
#define W0 k+1]
#define W1 a,b)
#define W2 s,m)
#define W3 Zc v){Zd
#define W4 i][j]
#define W5 Xb+=m.dC;s.Gi+=m.Ui)
#define W6 rebuild
#define W7 prevDepth
#define W8 costPrice
#define W9 incumbent
#define Qa candidate
#define Qb 1ULL<<
#define Qc .jobs
#define Qd Vb.uni()
#define Qe ;Yk<N;k++
#define Qf pred
#define Qg rank
#define Qh swap
#define Qi ){Za
#define Qj hi[u]
#define Qk considerRoute
#define Ql end()
#define Qm Y3.Yv
#define Qn Uj/Xk Uj,Qsum
#define Qo memcpy
#define Qp pos
#define Qq row
#define Qr coverBound
#define Qs parent
#define Qt Zh Z7>
#define Qu m.b
#define Qw ;memmove(p
#define Qx v=Y3.Yq[u]
#define Qy cutoff=Xk 0.,ans.Wh-noise)-center
#define Qz bits
#define Q0 repairToward
#define Q1 seeds
#define Q2 alpha
#define Q3 prior
#define Q4 feasibleMove
#define Q5 altered
#define Q6 from
#define Q7 prev
#define Q8 shift
#define Q9 dueOrder
#define Ja layer
#define Jb selected
#define Jc Ze Ys
#define Jd Yb u
#define Je m.dGi
#define Jf Zc((
#define Jg m.dEi
#define Jh O[v]
#define Ji cur
#define Jj >>19)
#define Jk alternatives(s);Uy;initQ(Zs);Ut
#define Jl pass
#define Jm gap
#define Jn edgeScale
#define Jo coin
#define Jp extension
#define Jq span
#define Jr nextMerge
#define Js available
#define Jt mustFresh
#define Ju nxtL
#define Jv V0+1
#define Jw Z3.data()
#define Jx s,Vb,m
#define Jy refreshValues(s);refreshBad(s)
#define Jz v=0;Y4 Xf v=v*10
#define J0 x=Z3[p1],y=Z3[p2
#define J1 PREFN
#define J2 nth_element
#define J3 short
#define J4 netEdgeFreq
#define J5 netStrength
#define J6 job
#define J7 Ze Z7
#define J8 Zh Yh
#define J9 Zh{Zd
#define Ka lo[u]
#define Kb u,v)
#define Kc r.Yq()
#define Kd Zj Zy i=0;i
#define Ke ;Zh Zi M=0x1FFFFu;Je=Jf n1&M)
#define Kf 56&15)<activeP&&na)u=active[(
#define Kg .001
#define Kh val
#define Ki gain
#define Kj Mask
#define Kk m.dC
#define Kl Yi[u]
#define Km y==x||y==x+1)Yc
#define Kn Y2{Zd(a<0||b<0)
#define Ko changed
#define Kp .000002
#define Kq ranking
#define Kr choices
#define Ks scheduleBy(
#define Kt (Zi)
#define Ku Zm v)
#define Kv .002*rv
#define Kw Zk,Zn&w
#define Kx ;Xa<N;a++
#define Ky flow
#define Kz remCount
#define K0 lambda
#define K1 precedenceSwap
#define K2 edgePrices
#define K3 BEST
#define K4 origin
#define K5 scal
#define K6 credit
#define K7 trace
#define K8 high
#define K9 unit
#define Ha generation
#define Hb minbin
#define Hc improved
#define Hd costWeight
#define He frontierSearch
#define Hf true;
#define Hg ~0ULL
#define Hh back()
#define Hi template<class
#define Hj net.n
#define Hk Xq&&Zs
#define Hl p[k]
#define Hm N;++k
#define Hn crossed[u]
#define Ho bitOf[k]
#define Hp pair<Zc,Zc
#define Hq temp+(b-a)
#define Hr Yb p1=V1,p2=V0
#define Hs V9 m Zq!propose(Jx)Ue d=Uc
#define Ht Za)Gi*0.001;E=(Za)Ei*0.001
#define Hu ;Jg=Jf n1 Vu+(n2 Vu+(n3 Vu
#define Hv Jg+=Jf t Vu+(z Vu)-Jf l Vu
#define Hw Wi>=0?Wi:coins[Va&4095]/Uq
#define Hx win
#define Hy )Zq
#define Hz ++Yb
#define H0 >>16
#define H1 N-1
#define H2 syncGE()
#define H3 [i])
#define H4 (branch?Xv:Zz)
#define H5 seen
#define H6 soft
#define H7 ==0
#define H8 )if(
#define H9 ){Z4
#define La s.Xb
#define Lb ]Zq v<0)Yc
#define Lc Yw,RNG&r,V9&m
#define Ld ;Zi e=Zl[x][y]
#define Le J8 Xi=V0,lenA=b-a,lenB=c
#define Lf j Hz w=Xk 0,Xk LOK[j]-sh
#define Lg ANC_W
#define Lh indeg
#define Li place
#define Lj fresh
#define Lk merit
#define Ll chainStep
#define Lm Z6 Za
#define Ln Za Z1
#define Lo Yc Zc
#define Lp dest]
#define Lq std::move
#define Lr ;}Y5
#define Ls refresh(s
#define Lt Z3.Ym
#define Lu Z2,Zw
#define Lv tableQ[u]
#define Lw Xx i,Zc j
#define Lx -Jf o1 Vu+(o2 Vu+(o3 Vu
#define Ly Qu-V1,y=Jv-Qu,t Z5 Zq x
#define Lz Zc(PIN H3,X5(lo H3,X5(hi H3
#define L1 Zq t>Z1)Xj Za Vc=(t-Xz)
#define L2 fullGEi(Z3,s.Gi,s.Ei);s
#define L3 PIN
#define L4 ANC_BS
#define L5 DESC_BS
#define L6 placed
#define L7 bucket
#define L8 listSchedule
#define L9 QG_EST
#define Ta feasibleSwap
#define Tb bid
#define Tc gammaX
#define Td old
#define Te update
#define Tf reverse
#define Tg retries
#define Th stop
#define Ti target
#define Tj closeWindows
#define Tk reflect
#define Tl stride
#define Tm touched
#define Tn attempt
#define To logq(G
#define Tp 0;Za
#define Tq tax[Wd
#define Tr minv[j]
#define Ts )Zf if(
#define Tt invQ[v]
#define Tu V1=a;Qu
#define Tv Um[1]Qc
#define Tw V8(rem[v]
#define Tx w[Zx)a*n+nxt
#define Ty ;mx=Xk mx,w);sum+=w*Xd
#define Tz rev
#define T1 -Yn
#define T2 i+1
#define T3 =0;Zb
#define T4 BADA[Uz(Wr)]
#define T5 p+x,Y8*y)
#define T6 s.W6(V1,V0);
#define T7 SR[Zx)a*N+b]
#define T8 H1;i>=0;i--Jd=topo[i]
#define T9 Je+=Jf t&Vg+(z&Vg)-Jf
#define Ba succ
#define Bb Qsum
#define Bc 0.0
#define Bd mirrored
#define Be canBeAdj
#define Bf priority
#define Bg incoming
#define Bh smithWithin
#define Bi base
#define Bj copy
#define Bk trust
#define Bl cheapest
#define Bm crossVal
#define Bn shock
#define Bo recovery
#define Bp timeoutR
#define Bq bound
#define Br size
#define Bs ratio
#define Bt __builtin_popcountll
#define Bu need
#define Bv begin
#define Bw earliest
#define Bx mustBitMask
#define By -Yx
#define Bz Z5 Z5
#define B1 readMilli()
#define B2 Zg<Za
#define B3 0;Zc
#define B4 indexRows()
#define B5 Yw,X8
#define B6 BESTV[a]
#define B7 sv(W1*Yg
#define B8 Zl[a][b]
#define B9 (e&Xm*Kg*Yg
#define Ca Xi=m.j,d=Jv
#define Cb w=0;w<W;w++
#define Cc data0[i]={Zc(O H3,Lz
#define Cd Kd<q Yl;i++)for(Z4&e
#define Ce t,Y8*x)Lr{Qo(t,T5 Qw
#define Cf ctx
#define Cg add
#define Ch res
#define Ci ans
#define Cj }Yd
#define Ck (Za
#define Cl skipWs()
#define Cm &&Qm>=4
#define Cn (Vd&8191)H7
#define Co Zg<pair<string,Z7>>
#define Cp net.solve(Ji,Yz TL*
#define Cq ++Jl){U2 Qi Zz=-1e6
#define Cr e.cap>We&&lvl[e.to]
#define Cs Jf o1&M)+(o2&M)+(o3
#define Ct Yc Xw=2;Tu=b;V0=d-1
#define Cu ;T9 l&Vg+(h&Vg);Hv+
#define Cv Lf,HIK[j]+sh))Ty[j]
#define Cw anchorCost
#define Cx loss
#define Cy PREF
#define Cz pool
#define C0 seed
#define C1 bias
#define C2 estimateT0
#define C3 backup
#define C4 center
#define C5 counts
#define C6 __builtin_popcount
#define C7 Yb v
#define C8 Zc k
#define C9 Xk 0
#define Pa propagateWindows()
#define Pb 0;if
#define Pc };Yp
#define Pd 1;if
#define Pe w.Y7
#define Pf Zv>=Z1
#define Pg =Wm Xs
#define Ph X1,v)
#define Pi Q1.Zm{
#define Pj k-1]
#define Pk t-1]
#define Pl Us-1]
#define Pm w.Vn(s
#define Pn (k<64?a:b)
#define Po ready.push({Vv,v})
#define Pp *Xy,-0.5*Vi,2.0*Vi
#define Pq Ug X3=0;X3<2;X3 Hz
#define Pr Y6!(k&3)&&Zv>Th)Xj
#define Ps p=Jw+V1,x=Ly<y){Qo
#define Pt [i]-Ch[j]:Xd[W4-Tb
#define Pu ;Zi l=sr(x,v),h=sr
#define Pv ,z=sr(y,v)Cu(h Vu)
#define Pw Kd<Zx)N*N;i++)SR[i
Yp RNG{Zu s;explicit RNG(Zu x):s(x?x:88172645463325252ULL){}Zu Yq(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Za uni(){Zd(Yq()>>11)*(Uj/9007199254740992.0)Wo Z0(Zc n){Zd Wm(((Yq()Wv*(Zu)Kt n)Wv;}};Ze Zh char*envs(Zh char*k,Zh char*d){Zh char*v=getenv(k);Zd v?v:d;}Ze V2 IN;Ze Zy IP=0;Yd readAll(){IN.U3(1<<22);Zy Wq=0 Zj;;Y6 Wq==IN Yl)IN.U3(IN Yl*2);Zy r=fread(IN.data()+Wq,1,IN Yl-Wq,stdin)Zq r==0)Xj Wq+=r;}IN.U3(Wq);IN.Zm 0);Cj Cl{Y4 IN[IP]&&(U0' '||U0'\n'||U0'\r'||U0'\t'||U0'\v'||U0'\f'))IP++;}Ze ll Xs{Cl;ll Jz+Uf;Zd v;}Ze Zi B1{Cl;Zi Jz+Kt Uf;v*=1000;if(U0'.'){IP++;Zi Vi=100;Y4 Xf{v+=Vi*Kt Uf;Vi/=10;}}Zd v;}Ve readReal(){Cl Vp Jz+Uf Zq U0'.'){IP++Vp f=0.1;Y4 Xf{v+=Uf*f;f*=0.1;}}Zd v;}Vf N;Ze ll L0,B;Ze B2>Qv;Ze Zg<ll>O,L3,POUT;Ze Zg<Zi>SR;Ze Zg<Z7>>Ba,Qf;J7>lo,hi;Ve Bb,U;Z6 Zi sr Kn?0u:T7;}Lm sv Kn?Bc:Ck)(T7&0x1FFFFu)*0.001;}Lm rv Kn?Bc:Ck)(T7 Vu*0.001;}Lm logq(Za G){Zd U==0?Bc:log(Xk Bb+G,We));}Ve Xy=Uj;Lm dlogqFast(Za G,Za invQG,Za dG Y6 U==0)Zd Bc;if(invQG>Uj||Bb+G+dG<Uj)Zd To+dG)-To)Vp x=dG*invQG;if(x>=0.05||x<=-0.05)Zd To+dG)-To);Zd x*(Uj-x*(0.5-x*(Uj/3.0-x*0.25)));}Lm fastAccept(Za z Qi zc=z>-20.0?z:-20.0;zc=zc<Bc?zc:Bc;int32_t Qz=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Qo(&r,&Qz,sizeof r)Vp v=z>-20.0?Ck)r:Bc;Zd z>=Bc?Uj:v;}Jc Bd;Ze ll Cw;Ze ll fullCost(Qt&p){ll Cf=0,c=Cw;Zb a:p){c+=L3[a]*Cf;Cf+=O[a];}Zd c;Cj fullGEi(Qt&p,ll&Gi,ll&Ei){Gi=Ei=0;Yk+1<N;k++){Zi v=SR[Zx)Hl*N+p[W0];Gi+=v&0x1FFFFu;Ei+=v>>17;}Cj fullGE(Qt&p,Za&G,Za&E){ll Gi,Ei;fullGEi(p,Gi,Ei);G=(Ht;}Ve scoreF(Qt&p Qi G,E;fullGE(p,G,E);Zd To)-Ck)Uw/Ck)B-0.002*E;}Jc X4(Qt&p Y6(Zc)p Yl!=N)Yc Z7>Qp(N,-1)Qe Y6 Hl<0||Hl>=N||Qp[Hl]!=-1)Yc Qp[Hl]=k;}Ye{if(Qp[u]<Ka||Qp[u]>Qj)Yc Vm[u]H8 Qp[u]>=Qp[v])Yc}Yt}Yp Data{Zc o,p;X5 e,l;};Ze Data data0 Z5;J7>topo;Vf Lg=0;Ze Zg<Zu>L4,L5;Wl isAnc Y2{Zd(L4[Zx)a*Lg+(b>>6)]>>(b&63))&1ULL;}Wl hasInter Y2{Zh Zu*da=&L5[Zx)a*Lg],*ab=&L4[Zx)b*Lg]Ug w=0;w<Lg;++w)if(da[w]&ab[w])Yt Yc}Wl Be Y2{Zd a!=b&&!isAnc(W1&&Xk lo[a]+1,lo[b])<=Yz hi[a]+1,hi[b])&&!hasInter(W1;Cj Pa{Z7>Lh(N,0);Ye Vm[u])Lh[v]++;topo.clear();Z7>st;Ye if(!Lh[u])st.Zm u);Y4!st.Xr Jd=st.Hh;st.pop_back();topo.Zm u);Vm[u]H8--Lh[v]H7)st.Ku Wo W=(N+63)/64;Lg=W;Zg<Zu>desc(Zx)N*W,0),anc(Zx)N*W,0)Ug i=T8;Vm[u]){desc[Zx)u*W+v/64]|=Qb(v%64)Ug Cb)desc[Zx)u*W+w]|=desc[Zx)v*W+w];}}Vy C7=topo[i];Vs){anc[Zx)v*W+u/64]|=Qb(u%64)Ug Cb)anc[Zx)v*W+w]|=anc[Zx)u*W+w];}}L4=anc;L5=desc;Z4 members=[&](Zh Zg<Zu>&bs,Zc u){Z7>out;Zb Cb){Zu x=bs[Zx)u*W+w];Y4 x Yb b=Xn(x);out.Zm w*64+b);x&=x-1;}}Zd out;}Ug round=0;round<4;round++){Ys Ko=Zr Zb i=T8;Z7>d=members(desc,u)Zq d.Xr)Zf Z7>hs;Zb v:d)hs.Zm Vv);sort(hs.Ym,hs.Ql)Xc Zz=Qj Zj Zy k=0;k<hs Yl;k++)Zz=Yz Zz,hs[k]-Wm(k+1)Hy Zz<Qj){Qj=Zz;Ko=Hf}}Vy C7=topo[i];Z7>a=members(anc,v)Zq a.Xr)Zf Z7>ls;Zb u:a)ls.Zm Ka);sort(ls.rbegin(),ls.rend())Xc Zz=V5 Zj Zy k=0;k<ls Yl;k++)Zz=Xk Zz,ls[k]+Wm(k+1)Hy Zz>V5){V5=Zz;Ko=Hf}Vh!Ko)Xj}}Jc edfFrom(Zh V2&L6,Zc Xz,Z7>*out=nullptr){Z7>Lh(N,0);Ye if(!L6[u])Vm[u])Lh[v]++;Zg<Z7>>L7(N+1);priority_queue<Hp>,Zg<Hp>>,greater<Hp>>>ready;Z4 release=Xx v,C8 Y6 V5<=k)Po;Y5 L7[V5].Ku;};Ye if(!L6[u]&&Lh[u]H7)release(u,Xz);Y0=Xz;k<N;k++){Zb v:L7[k])Po;L7[k].clear(Hy ready.Xr)Yc Z4[h,v]=ready.top();ready.pop(Hy h<k)Yc if(out)out->Ku Ug w:Ba[v]H8--Lh[w]H7)release(w,k+1);}Yt}Hi Priority,class OnPick>J7>L8(Priority Bf,OnPick onPick){Z7>Bg(N),due(N),Wf;V2 L6(N);Ww){Bg[v]=Qf[v]Yl;++due[Vv];}Yk<Hm Yb Yv=0,cut=k Zj;cut<N;++cut){Yv+=due[cut]Zq Yv>=cut-k+1)Xj}
Zc Zz=-1,X1=k?Wf.Hh:-1;Za Xo=-Z8;Ww Y6 L6[v]||Bg[v]||V5>k||Vv>cut||Vv<k Ue x=Bf(Ph Zq x>Xo){Zz=v;Xo=x;}Vh Zz<0)Zd{};Wf.Zm Zz);L6[Zz]=1;--due[hi[Zz]];Vm[Zz])--Bg[v];onPick(Zz);}Zd Wf;}J7>Ks Zh function<Za(Zc,Zc)>&Bf){Zd L8(Bf,[]Wm{});}J7>Q0(Qt&desired){Z7>Qg(N)Qe)Qg[desired[k]]=k;Zd Ks Xx,W3-Ck)Qg[v];});}Ve L9=Uj;Lm wEdge Y2{Zd sv(W1-0.002*L9*rv(W1;}Ve Vw(W3 Jh==0?1e18:Ck)Ub/Ck)Jh;}Yp Dinic{Yp E{Zc to;Za cap;Zc Tz;};Zg<Zg<E>>g;Z7>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Yu Cg(Zc a,Zc b,Za c){g[a].Zm{b,c,Wm g[b]Yl});g[b].Zm{a,0,Wm g[a]Yl-1});}Ys bfs(Zc s,Zc t){fill(lvl.Ym,lvl.Ql,-1);lvl[s]=0;Z7>q{s}Cd:g[q[i]]H8 Cr<0){lvl[e.to]=lvl[q[i]]+1;q.Zm e.to);}Zd lvl[t]>=0;}Za dfs(Zc v,Zc t,Za f Y6 v==t)Zd f;Zb&i=it[v];i<Wm g[v]Yl;i++){E&e=g[v][i]Zq Cr==lvl[v]+1 Qi d=dfs(e.to,t,Yz f,e.cap)Hy d>We){e.cap-=d;g[e.to][e.Tz].cap+=d;Zd d;}}}Zd 0;}Za Ky(Zc s,Zc t Qi f=0;Y4 bfs(s,t)){fill(it.Ym,it.Ql,0);Y4 Za d=dfs(s,t,1e300))f+=d;}Zd f;}V2 sourceSide(Zc s){V2 H5(g Yl,0);Z7>q{s};H5[s]=1 Cd:g[q[i]]H8 e.cap>We&&!H5[e.to]){H5[e.to]=1;q.Zm e.to);}Zd H5;}};J7>Bh(Zh V2&inSet){Z7>X2(N,0);V8(inSet[v])Vs)if(inSet[u])X2[v]++;priority_queue<pair<Za,Zc>>pq;V8(inSet[v]&&!X2[v])pq.push({Vw(v),-v});Z7>out;Y4!pq.Xr C7=-pq.top().Xv;pq.pop();out.Ku Ug w:Ba[v]H8 inSet[w]&&--X2[w]H7)pq.push({Vw(w),-w});}Zd out;}J7>sidneyOrder(Ln){V2 rem(N,1)Xc Kz=N;Z7>out;Y4 Kz>0&&Zv<Z1){Z7>avail;Tw){Ys ok=Hf Vs)if(rem[u]){ok=Zr Xj}if(ok)avail.Ku Wo zero=-1;Zb v:avail)if(Jh==0){zero=v;Xj}if(zero>=0){out.Zm zero);rem[zero]=0;Kz--;Zf}Zc bestV=avail[0]Ug v:avail)if(Vw(v)>Vw(bestV))bestV=v;V2 A(N,0);A[bestV]=1;Za K0=Vw(bestV),Vi=1;Tw)Vi+=Ub+K0*Jh Ug iter=0;iter<40;iter Hz s=N,t=N+1;Dinic d(N+2)Vp Qp=0;Tw Qi w=Ub-K0*Jh Zq w>0){d.Cg(s,v,w);Qp+=w;}Vl w<0)d.Cg(v,t,-w);Vs)if(rem[u])d.Cg(v,u,1e300);}Za f=d.Ky(s,t)Zq Qp-f<=1e-9*Vi)Xj V2 X3=d.sourceSide(s),C(N,0)Vp sp=0,so=B3 cnt=0;Tw&&X3[v]){C[v]=1;sp+=Ub;so+=Jh;cnt++;Vh!cnt||so<=0)Xj Za nl=sp/so;if(nl<=K0*(1+We))Xj K0=nl;A=C;}Z7>part=Bh(A)Ug v:part){out.Ku;rem[v]=0;Kz--;}Vh Kz>0)Zb v:Bh(rem))out.Ku;Zd out;Cj jointSeeds(Co>&Q1,X8,Ln){Zg<ll>extra(N*N),initial(N);Yo++u)Ww){ll inversion=Xk 0LL,Jh*L3[u]-O[u]*Ub);extra[u*N+v]=inversion;initial[v]+=inversion;}Vk prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zj Za Z2:prices Y6 Zv>Z1)Xj Z4 Cx=initial;Z4 Xo=Xx X1,W3 wEdge(Ph/L9-Z2*Za(Cx[v])/B+0.04*Qd/N;};Z4 picked=Xx u){Ww)Cx[v]-=extra[u*N+v];};Z4 Wf=L8(Xo,picked)Zq X4(Wf))Pi"joint",Lq(Wf)});}}J7>assignment(Zh B2>&w,Zc n,Za sign){Vk INF=Z8;B2>u(n+1,0),v(n+1,0),minv(n+1);Z7>p(n+1,0),way(n+1,0);V2 used(n+1)Ug i=1;i<=n;i++){p[0]=i;Zc j0=0;fill(minv.Ym,minv.Ql,INF);fill(used.Ym,used.Ql,0);do{used[j0]=1;Zc i0=p[j0],j1=Tp Vn=INF;Vk*Qq=&w[Zx)(i0-1)*n]Ug j=1;j<=n;j++H8!used[j]Qi Ji=sign*Qq[j-1]-u[i0]-v[j]Zq Ji<Tr){Tr=Ji;way[j]=j0;Vh Tr<Vn){Vn=Tr;j1=j;}}Y9<=n;j++H8 used[j]){u[p[j]]+=Vn;v[j]-=Vn Lr Tr-=Vn;j0=j1;}Y4 p[j0]!=0);do{Zc j1=way[j0];p[j0]=p[j1];j0=j1;}Y4 j0);}Zd p;}J7>cycleCoverPath(Za&Qr Yb n=N+1;Vk FORBID=-1e7;B2>w(Zx)n*n,FORBID)Kx)Ud<N;b++Y6!Be(W1)Zf w[Zx)a*n+b]=wEdge(W1;}Z9 v++Y6 V5==0)w[Zx)N*n+v]=Pb(Vv==H1)w[Zx)v*n+N]=0;}Z4 p=assignment(w,n,-1);Z7>nxt(n)Ug j=1;j<=n;j++)nxt[p[j]-1]=j-1;Qr=0;Xa<n;a++)Qr+=Tx[a]];Z7>cyc(n,-1);Z4 label=[&](){fill(cyc.Ym,cyc.Ql,-1)Xc c T3 s=0;s<n;s++H8 cyc[s]<0 Yb x=s;Y4 cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;}Zd c;}Xc ncyc=label();Y4 ncyc>1 Qi Zz=-Z8;Zc ba=-1,bb=-1;Xa<n;a++Qi wa=Tx[a]]Ug b=a+1;b<n;b++H8 cyc[a]!=cyc[b]Qi g=Tx[b]]
+w[Zx)b*n+nxt[a]]-wa-w[Zx)b*n+nxt[b]]Zq g>Zz){Zz=g;ba=a;bb=b;}}}Qh(nxt[ba],nxt[bb]);ncyc=label();}Z7>path;Zb x=nxt[N];x!=N;x=nxt[x])path.Zm x);Zd path;}Yp Zp{Z7>p,Qp;Zg<ll>PO,PP;ll Xb=0,Gi=0,Ei=Tp G=0,E=0,invQG=Uj;Yu H2{G=(Ht;invQG=(Bb+G>=Uj)?(Uj/(Bb+G)):2.0;}Yu Wu Qt&perm){p=perm;Qp.Wx,0);PO.Wx+1,0);PP.Wx+1,0);W6(0,H1);Xb=Uw;fullGEi(p,Gi,Ei);H2;}Yu W6(Zc a,Zc c){Y0=a;k<=c;k++){Qp[Hl]=k;PO[W0=PO[k]+O[Hl];PP[W0=PP[k]+L3[Hl];}}Za F()J9 To)-Ck)Xb*Xy-0.002*E Wo at(C8)J9(k<0||k>=N)?-1:Hl;}Pc V9{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z6 Yu deltaBlock(Yw,V9&m Xi=V0;Zc pa=Uh(a-1),x1=Z3[a],xb=Z3[b-1],y1=Z3[b],yc=Z3[c],nc=Uh(c+1);Zi o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Ke+(n2&M)+(n3&M))-Cs&M))Hu)Lx);ll OA=Uo,PA=Uv,OB=Yn[c+1]T1[b],PB=Yx[c+1]By[b];Kk=OB*PA-OA*PB;}Wl precedenceBlock(Le-b+Pd(lenA<=lenB){Wn)Zb y:Ba[Xu]Yb q=Yi[y]Zq q>=b&&q<=c)Yc}}Y5{Y0=b;k<=c;k++)Zb x:Qf[Xu]Yb q=Yi[x]Zq q>=a&&q<b)Yc}}Yt}Wl feasibleBlock(Le-b+1;Wn)if(k+lenB>hi[Xu])Yc Y0=b;k<=c;k++H8 k-lenA<lo[Xu])Yc Zd Y1,m);}Z6 Yu applyBlock(Yh Yb*Ps(t,p,Y8*x)Qw,T5;Qo(p+y,Ce+y,p,Y8*x);Qo(p,t,Y8*y);}T6}Z6 Yu deltaSwap(Yw,V9&m Hr;Zc J0],a=Uh(p1-1),b=Z3[p1+1],c=Z3[p2-1],d=Uh(p2+1);Zi o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Ke+(n2&M)+(n3&M)+(n4&M))-Cs&M)+(o4&M))Hu+(n4 Vu)Lx+(o4 Vu);ll OM=Yn[p2]T1[p1+1],PM=Yx[p2]By[p1+1];Kk=(O[y]-O[x])*PM+O[y]*L3[x]+OM*L3[x]-O[x]*L3[y]-OM*L3[y];}Wl K1(J8 Hr,J0]Ug z:Ba[x]Yb q=Yi[z]Zq q>p1&&q<=p2)Yc}Zb z:Qf[y]Yb q=Yi[z]Zq q>=p1&&q<p2)Yc}Yt}Wl Ta(J8 Hr,J0]Zq hi[x]<p2||lo[y]>p1)Yc Zd K1(W2;}Z6 Yu applySwap(Yh){Qh(Z3[V1],Z3[V0]);T6}Z6 Zc pickDist(X8 Y6 N<=1)Zd 1;Zu r=Va;Zi hi32=Kt(r Wv,lo32=Kt r;Zc lim=(lo32<3435973837u)?Yz H1,12):(H1);Zd 1+Wm(((Zu)hi32*Kt lim)Wv;}Ze Zg<Z7>>X6;J7>Cy,J1;Ve Ch Z5,Tb Z5,Xd Bz,Q2,bPrice,Tc;Vf Wg;Ve tax Bz,toll;Ze ll prof Bz;Vf lowP Z5,highP Z5;Yd slotPrices(){Yf Yb l=0,n=0;ll a Z5;V8(u!=v Y6 isAnc(Kb||Vv<=Ka)++l;Vl!isAnc(v,u)&&V5<Qj)a[n++]=Jh*L3[u]-O[u]*Ub;}sort(a,a+n);ll*p=prof[u];p[l]=0;Yk<n;++k)p[l+W0=p[l+k]+a[k]Xc x=lowP[u]=Xk l,Ka),y=highP[u]=Yz l+n,Qj);ll Bi=*min_element(p+x,p+y+1);Y0=x;k<=y;k++)Hl-=Bi;}Ye Z9 v Hz l=Xk lowP[u],lowP[v]-1),r=Yz highP[u],highP[v]-1)Zq l>r){Tq=1e5;Zf}Z4 f=Xx k){Zd prof[u][k]+prof[v][W0;};Y4 l<r Yb m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Y5 r=m;}Tq=Xy*f(l);}Cj K2(Za t){Q2=.72;bPrice=.55;Tc=.48;Wg=4;Yo++u)Ww)Xd[Wd=Be(Kb?sv(Kb*t-Kv(Kb-toll*Tq:-1e9;Zb Jl=0;Jl<Wg;Cq,Xv=Zz;Y9<N;++j Qi q=Jl%2?Xd[j]Pt[j]Zq q>Zz)Xv=Zz,Zz=q;Vl q>Xv)Xv=q;Vh Xv<-10)Xv=Zz<-10?0:Zz;Za&x=Jl%2?Tb[i]:Ch[i];x=.55*x+.45*(bPrice*Xv+(1-bPrice)*Zz);}}Cj alternatives(Yw){Zb Jl=0;Jl<2;Cq;Y9<N;++j Y6 Yi[Jl%2?i:j]==1+Yi[Jl%2?j:i]Ue q=Jl%2?Xd[j]Pt[j];Zz=Xk q,Zz);Vh Zz<-10 Ue&x=Jl%2?Tb[i]:Ch[i];x=(x+Zz)*.5;}}Cj Uy{X6.Wx,{});Xa<N;++a H9&Qq=X6[a];Ud<N;++b)if(Be(W1)Qq.Zm b)Xc Yv=Yz 24,Zc(Qq Yl));partial_sort(Qq.Ym,Qq.Ym+Yv,Qq.Ql,Xx x,Zc y){Zd Xd[a][x]-Q2*Tb[x]>Xd[a][y]-Q2*Tb[y];});Qq.U3(Yv);}Cy.assign(Zx)N*24,0);J1.Wx,0);Xa<N;++a){J1[a]=Wm X6[a]Yl;Bj(X6[a].Ym,X6[a].Ql,Cy.Ym+Zx)a*24);}}Yp LinkHistory{Zc Yq Z5[16];Zo char Cz Z5[16][16],options Z5[16];Yu B4{Vy)Y9<Yv;j Hz n=0;Yk<Yv;k++H8 Yq[i][k]>=0&&Yq[i][k]!=Yq[W4)Cz[W4[n++]=k;options[W4=n;}}Zc alternative(Zc i,Zc j,Zo C0 Yb n=options[W4;Zd n?Cz[W4[(C0*n)>>8]:j Wo Yv=0,slot=0;Yu save(Yw){U2)Yq[Us]][slot]=Uh(T2);slot=(slot+1)&15;Yv=Yz Yv+1,16);B4;}};Ze LinkHistory Y3;Vf V3 Z5,Uk Z5;Vf Bk Z5,active Z5,na;Vf rare,activeP
;Ve conf,Q3;Yd updateCoalitions(B5 Y6 N<4)Zd;Ve ev Z5,tmp Z5;Ya+1<N;++i Yb a=Us],b=Us+1];ev[i]=B7 Uu(W1 Xc freq=0;Y9<Qm;j++)freq+=Y3.Yq[a][j]==b;Bk[a]=freq;ev[i]+=conf*(Kg+40*Yg)*freq/16.;tmp[i]=ev[i];}na=0;Bk[Z3.Hh]=0;Y9<N;j++H8 Bk[j]<rare)active[na++]=j;Zc qidx=((H1)*58)/100;J2(tmp,tmp+qidx,tmp+(H1))Vp thr=tmp[qidx]Xc Xz=0;U2 Y6 T2==N||ev[i]<thr||i-Xz+1>=16||!Zt(16)){Y0=Xz;k<=i;++k){V3[Xu]=i-k+1;Uk[Xu]=k-Xz+1;}Xz=T2;}}}Vf BADA Z5,Wr=0;Ve BESTV Z5;Yd refreshBad(Yw){Ze pair<Za,Zc>Wh Z5;Zc n=0;Yk+1<Hm Yb a=Xu,b=Z3[W0 Vp v=B7 Uu(W1;Wh[n++]={v-Xk v,B6)-Tc*Tb[b],a};}Wr=Xk 1,Yz n,N/10));J2(Wh,Wh+Wr-1,Wh+n);Ya<Wr;++i)BADA[i]=Wh[i].Xv;}Jc propose(B5,V9&m,Zo Zs=0){Zu r0=Va;Zi b0=Kt(r0 Wv,b1=Kt r0;if(N>=5&&b0<(Zs?3650722201u:2018634629u)Yb x=Wm(((Zu)b1*Kt N)Wv,y;{Ua xb=Yi[BADA[((b1 H0)*Kt Wr)H0]],msk=-Wm((Wr!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}Ua px=Z3[x];Zh Zi cs=Yz Zs?Zs:24u,Kt J1[px]);Zu r1=Va Xc prefDir=Pb(Zs Cm&&(r1 Wv<1073741824u C7=Y3.Yq[px][Zt(Qm)Lb y=Vz;}Vl!cs||Kt(r1 Wv<687194767u)y=Wm(((Zu)Kt r1*Kt N)Wv;Y5{Zi k1=1u+Kt(((Zu)Kt r1*cs)Wv Xc entry=Cy[Zx)px*24+Zt(Wm k1)];y=Yi[entry&0xFFFF];prefDir=entry H0;Vh Km Zu r2=Va Xc glim=(Zs||Kt(r2 Wv<2576980378u)?Yz 6,N):N;Zc Jm=1+Wm(((Zu)Kt r2*Kt glim)Wv;Zh Ys lt=x<y;Ys sd=(r2&1ULL)!=Pb(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zq Zs&&((r2>>42)&7ULL)<3ULL Yb clen=sd?V3[Z3[y]]:Uk[px];Jm=clen Wo a1=sd?x+1:C9,x-Jm+1),b1p=sd?y:x+1,c1=sd?Yz H1,y+Jm-1):y-1;Zc b2=sd?Yz x,y+Jm):Xk y+1,x-Jm+1);Xw=0;V1=lt?a1:y;Qu=lt?b1p:b2;V0=lt?c1:x;Wp;Yt}if(N>=3&&b1<1073741824u Yb p1=Zt(N),d=1+pickDist(Vb),p2=p1+d;if(p2>=N)Yc Xw=1;V1=p1;V0=p2;Qu=-1;deltaSwap(W2;Yt}Zi rl=Kt(Va Wv Xc Wq=1+(rl>=2362232013u)+(rl>=3435973837u)Zq rl>=3951369912u)Wq=4+Zt(5)Xc d=pickDist(Vb),i=Zt(N);Zh Ys fw=(Va&1ULL)!=0;Xw=0;V1=fw?i:i-d;Qu=fw?i+Wq:i;V0=fw?i+Wq+d-1:i+Wq-Pd(V1<0||Qu<=V1||V0<Qu||V0>=N)Yc Wp;Yt}Wl four(B5,V9&m,Zc Yy,Zc C1){Zu r=Va Xc x=Zt(N),y Zq(r&7)<2&&Wr)x=Yi[BADA[Zt(Wr)]]Xc u=Z3[x]Zq(r&24)&&J1[u])y=Yi[Cy[24*u+Zt(1+Zt(Yz 12,J1[u])))]Vq];Vl(r&32)Cm Yb Qx[Zt(Qm)Lb y=Vz Lr y=Zt(N)Zq Km Zc a=Yz x+1,y),c=Xk x+1,y)Xc p=1+Zt(Yy),q=1+Zt(Yy)Zq(r&192)H7)p=V3[Z3[y]],q=Uk[u]Zq((r>>12)&15)<(Zo)C1)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q Lr b=a+p,d=c+q;if(a<0||b>=c||d>N)Ct;m.j=c;Z4 cross=Lw Yb x=Uh(i-1),y=Uh(j-1),v=Uh(i),w=Uh(j)Pu(y,w),t=sr(x,w)Pv;};cross(a,c);cross(b,d);Kk=(Yn[d]T1[b])*(Yx[c]By[a])-(Yx[d]By[b])*(Yn[c]T1[a]);Yt}Wl fourPrec(J8 Ca;Wn)Vm[Xu]H8 Vz>=b&&Vz<d)Yc Y0=c;k<d;k++)Zb v:Qf[Xu]H8 Vz>=b&&Vz<c)Yc Yt}Wl fourFeas(J8 Ca;Wn)if(k+d-b>hi[Xu])Yc Y0=c;k<d;k++H8 k+a-c<lo[Xu])Lo step=d-c-(b-a)Zq step)Y0=b;k<c;k++H8 k+step<lo[Xu]||k+step>hi[Xu])Yc Zd fourPrec(W2;Cj fourApply(Yh Ca;Zc temp Z5;Z4 p=Jw;Bj(p+a,p+b,temp);Bj(p+c,p+d,Hq)Qw+a+(d-c),p+b,(c-b)*Y8);Bj(temp,Hq,p+d-(b-a));Bj(Hq,Hq+(d-c),p+a);s.W6(a,d-1);}Wl Q4(J8){Zd Xw==2?fourFeas(W2:Xw==0?feasibleBlock(W2:Ta(W2;}Z6 Yu applyMove(Yh Y6 Xw==2)fourApply(W2;Vl Xw==0)applyBlock(W2;Y5 applySwap(W2;s.W5;}Lm deltaF(J8,Zc phase,Za Z2=Uj Y6 phase==0)Zd-Ck)Kk*Xy;Vk v=dlogqFast(s.G,Yg,Ck)Je*0.001)-Z2*Ck)Kk*Xy-Ck)Jg*2e-6;Zd(La+Kk>B&&Kk>0)?-Z8:v;}Ve C2(B5,Zc phase Qi sum=B3 cnt T3 it=0;it<4000&&cnt<600;it++){Hs,phase)Zq d<0&&isfinite(d)){sum+=-d;cnt++;}}Zd cnt?(sum/cnt)/0.9:1e-6;}Ze Zp K3;Ve U4=-Z8;Jc Q5;Yd Yr(Yw Y6 Q5)Zd;if(La>B)Zd;Za f=s.F(Hy f>U4){U4=f;K3=s;}Cj budgetPhase(Zk,X8,Ln){Zp Bl=s;Za T0=C2(s,Vb,0),T=T0,Uq=Uj/T,Xz=Zv Zj long it=0;La>B;it++Y6(it&255)H7 Qi t=Zv L1/Xk 1e-9,Z1-Xz);T=
T0*pow(1e-4,Vc);Uq=Uj/T;}Hs,0)Zq d<0&&Qd>=fastAccept(d*Uq)Ts!Q4(W2)Zf Vr Zq La<Bl.Xb)Bl=s;}s=Lq(Bl);}Yp Zn{Ze V4 X7=1000000;Ys U5=Zr Zc X9=0,Y7 Z5={},D Z5,U6 Z5;alignas(32)X5 LOK[528],HIK[528],Xd[528];Yu adjust(Yw){Yk<Hm Yb&w=U6[Xu];w=V7 w+(D[k]?2:-1),4,20);}Wu s);Yk<Hm)Y7[W0=Y7[k]+D[k];X9=Y7[N];}Vf Xe(Zc v,C8){Zd Xk{0,V5-k,k-Vv});}Yu refresh(Yw,C8 C7=Xu;LOK[k]=V5-k;HIK[k]=k-Vv;Xd[k]=U6[v];D[k]=Xd[k]*Xe(v,k);}Yu Wu Yw){Yk<Hm)Ls,k)Wo Vx(Zh V9&m)J9 X9?Y7[Jv]-Y7[V1]:0;}Hi Reject>Ys run(Zc Q6,Zc to,Zc sh,Zc&Xp,Reject&U7)Zh{Zb j0=Q6;j0<=to;j0+=16 Yb mx=0,sum=Pb(j0+15<=to){Zb j=j0;j<j0+16;Cv;}}Y5{Zb j=j0;j<=to;Cv;}Vh mx>8)Yc Xp+=sum;if(U7(Xp))Yc}Yt}Hi Reject>Zc Vn(J8,Zc Td,Reject U7)Zh{if(U5)Zd 0;Ua a=V1,b=Qu,c=V0;if(Xw==2 Yb j=m.j,d=c+1,z=-Td Zq!run(a,b-1,d-b,z,U7)||!run(j,c,a-j,z,U7)||!run(b,j-1,d-j-b+a,z,U7))Zd X7;Zd z;Vh Xw Yb V6[c],u=Xe(x,c),v=Xe(y,a)Zq Xk Kb>8)Zd X7;Zd Xd[a]*u+Xd[c]*v-D[a]-D[c]Wo Xp=-Td;if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)Zd X7 Zq!run(a,b-1,c-b+1,Xp,U7)||!run(b,c,a-b,Xp,U7))Zd X7;Zd Xp;}Yu Te(J8,Zc Xp Y6 U5)Zd;Ua was=X9;X9+=Xp;Ua a=V1,c=V0;if(Xw==1){Ls,a);Ls,c)Lr Y0=a;k<=c;++k)Ls,k)Zq X9){Y0=was?a:0;k<=(was?c:H1);++k)Y7[W0=Y7[k]+D[k]Zq was&&Xp)Y0=c+2;k<=N;k++)Y7[k]+=Xp;}}};Ve rent;Ze Vk blend=0.253,alive=1.29,valuePrice=1.16;Ze Vk drop=2.4;Yd rerank(Yw,Zc u Yb i=Kl,Yv=Tp r=1./(Up)Vp Wh[24],Vi=0.002+100.0*Yg;Zc*Qq=Cy.data()+24*u;Zb v:X6[u]Yb j=Vz,p=Uh(j-1)Vp join=sv(Kb*Yg Uu(Kb,lost=sv(p,v)*Yg Uu(p,v)Xc dv=Wy(v,i+(i<j)),du=Wy(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yn[j]T1[T2],pm=Yx[j]By[T2];dCv=Jh*pm-Ub*om;dCu=om*L3[u]-pm*O[u]Lr{ll om1=Yn[T2]T1[j+1],pm1=Yx[T2]By[j+1],om2=Yn[i]T1[j],pm2=Yx[i]By[j];dCv=om1*Ub-pm1*Jh;dCu=O[u]*pm2-L3[u]*om2;}Za penV=Vi*Yz 0.5,0.06*dv)+V7 0.65*Za(dCv)Pp)Vp penU=Vi*Yz 0.5,0.06*du)+V7 0.65*Za(dCu)Pp)Xc entry=((penV<=penU?2:1)<<16)|v;Za forgone=p<0?0:lost-Ch[p]Vp Xo=join-rent*Tq-Tc*forgone-(1-Tc)*Tb[v]*Q2-Yz penV,penU)-Vi*(0.25*abs(i-j)/N)Zq p>=0)Xo-=Q3*Vi*(Bk[p]/16.0)Zq v==X6[u].X0())Xo+=.35*Vi;Za z=join*r,reg=z-(Tb[v]+Ch[u])*r,di=abs(T2-j),fee=r*Tq Vp pu=dCu*(r*Xy),pv=dCv*(r*Xy)Vp Li=V7 Yz pu+.1*du,pv+.1*dv),-1.,3.)Vp Hx=.29*Yz 8.,.2*Yz du,dv))-.74*Yz 1.,.2*du)-.54*Yz 1.,.2*dv)Vp Lj=1.9*z+3.02*reg-1.16*Xk 0.,reg)-1.18*forgone*r-1.37*Yz 1.,fee);Lj+=Hx-.4*Yz 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X6[u].X0());Lj-=alive*(p>=0?Bk[p]/16.:0.);Lj-=valuePrice*(.39*V7 pu,-1.,3.)+.25*V7 pv,-1.,3.)-.24*V7 Yz pu,pv),-1.,2.)+.71*Li+.51*V7 Li,0.,2.));Xo=(1.-blend)*Xo*(r*4.9)+blend*Lj-drop*(T2==j)Xc k=Yv++;Y4 k&&Wh[Pj<Xo){Wh[k]=Wh[Pj;Qq[k]=Qq[Pj;--k;}Wh[k]=Xo;Qq[k]=entry;}}Ve initialExtraPrice(Yw Qi sum=Bc;Ww)sum+=abs(Za(Jh)*Yx[N]-Za(Ub)*Yn[N])*Xy;Zd V7 0.003*N/(sum+0.1),0.45,4.0);}Vf tableQ Z5[32],slotsQ[25][32];Ze Zi Zl Bz;Yd fillQ(Zc u,Zo sh Yb cs=Yz sh,(Zo)J1[u]);Ya<32;++i Yb h=slotsQ[cs][i];Lv[i]=cs?Cy[u*24+h]:u;}Cj initQ(Zo sh){Ya<=N;i++)Zl[i][N]=Zl[N][i]=0;Y0=1;k<=24;++k Qi prob=0,g=B3 j T3 i=1;i<=k;++i)g+=Uj/i;Ya<k;++i){prob+=g/k;g-=Uj/(T2);Y4 j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Yo++u){fillQ(u,sh);Ww)Zl[Wd=(sr(Kb&Vg+((sr(Kb Vu<<19);}}Vf oldP=2,GAP=6,coalP=3;Wl quick(B5,V9&m){Zu r=Va Xc u=Jf Zu(Zi(r))*N)Wv Zq Zc(r>>Kf(r H0 Vq)*na)H0];Vl(r&3)H7&&Wr)u=BADA[((r H0 Vq)*Wr)H0]Xc id=0,x=Kl,e=Lv[(r>>35)&31]Xc v=e Vq;if(Jf r>>47)&7)<oldP Cm){id=((r>>56)*Qm)>>8;Qx[id]Zq v<0||Uh(x+1)==v){id=Y3.alternative(u,id,(r>>4)&255);Qx[id Lb}e=v Wo y=Vz Zq Km Ys X2=x<y;Ys X3=((e H0)&&((r>>40)&3))?Ys(e Vu:Ys(r>>42&1)Xc Jm=1+Jf(r
>>50 Vq)*GAP)>>14)Zq Jf r>>43)&7)<coalP)Jm=X3?V3[v]:Uk[u];{if(X3?(x+Zc(X2)<V5-8||x+Zc(X2)>Vv+8):(y-Zc(X2)<Ka-8||y-Zc(X2)>Qj+8))Yc Vh!(e H0)&&oldP>Zc(r>>47&7)Cm Yb ref=id;Jm=Pd(X3){Y4 y+Jm<N&&Y3.Yq[Z3[y+Jm-1]][ref]==Z3[y+Jm])++Jm Lr{Y4 x>=Jm&&Y3.Yq[Z3[x-Jm]][ref]==Z3[x+1-Jm])++Jm;}}Zc z=X3?y+Jm:x+1-Jm;Zc a=V1=X2?Yz x+1,C9,z)):y;Zc b=Qu=X2?(X3?y:x+1):Yz x,Xk y+1,z))Xc c=X2?Xk y,Yz N,z)):x+1;V0=c-1;Zc i=a?Z3[a-1]:N,j=Z3[b-1],k=Z3[c-1],A=Z3[a],D=Z3[b],C=c==N?N:Z3[c];Zi g=Zl[i][D]+Zl[j][C]+Zl[k][A],h=Zl[i][A]+Zl[j][D]+Zl[k][C];Je=Zc(g&Xm-Zc(h&Xm;Jg=Zc(g Jj-Zc(h Jj;Kk=(Yn[c]T1[b])*(Uv)-(Yx[c]By[b])*(Uo);Yt}Vf crossed Z5[6],xc Z5,scan;Ve term,Jn;Ze X5 Lk Bz;Z6 Zc Bm(Yw,Zc a,Zc c Jd=Z3[a-1],v=Z3[c-1],V6[c];Zd Lk[u][y]+Lk[v][x]-Lk[u][x]-Lk[v][y];Cj pairCuts(Yw,Zc u Yb a=Kl+1,n=0,k[6]Zq a<N)Zb z=0;z<J1[u];z Hz b=Yi[Cy[24*u+z]Vq]Xc d=abs(b-a)Zq!b||d<2 Xt v=Z3[b-1],V6[b]Xc A=Wy(x,b)+Wy(y,a)Xc B=Wy(u,b-1)+Wy(v,a-1)Xc g=Bm(s,W1-Zc(term*28000*Ck(d)/N+.16*Yz 9,Yz A,B)))Hy n>=6&&g<=k[5]Xt t=Yz n,5);Y4 t&&k[Pk<g)k[t]=k[Pk,Hn[t]=Hn[Pk,--t;k[t]=g;Hn[t]=y;n=Yz 6,n+1);}xc[u]=n;}Wl braid(Lc,Zc Yy,Zc C1 Jd=Uz(N),x=Kl+1 Zq!xc[u]||x>=N)Lo y=Yi[Hn[Uz(1+Uz(xc[u]))]]Zq x>y)Qh(x,y)Zq!x||x+1>=y)Lo a=0,b=0,c=0,d=Tp Zz=-1e99;Y9<scan;j++){Zu w=Kc Xc i=1+Jf(w Wv*Yy)Wv Xc k=(w&15)<(Zo)C1?i:1+Jf(w>>8 Vq)*Yy)H0)Xc A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zq!A||A<0||B>=C||D>=N Xt f=w&16?Bm(s,A,C):Bm(s,B,D);ll Xb=(Yn[D]T1[B])*(Yx[C]By[A])-(Yx[D]By[B])*(Yn[C]T1[A])Vp q=f-Xb*Jn;if(q>Zz)Zz=q,a=A,b=B,c=C,d=D,Kk=Xb;Vh!a)Ct;m.j=c;Z4 Cg=Lw Yb x=Pl,y=Z3[j-1],v=Us],w=Z3[j]Pu(y,w),t=sr(x,w)Pv;};Cg(a,c);Cg(b,d);Yt}Ve coins[4096];Vf multiK,nShift;Wl fan(Lc,Za Uq,Za Z2,Za slack,Za&Wi){Zu a=Kc,b=Kc Xc u=Jf Zu(Zi(a))*N)Wv Zq Zc(a>>Kf(a H0 Vq)*na)H0];Vl!(a&3)&&Wr)u=BADA[((a H0 Vq)*Wr)H0]Xc i=Kl+1,e=Lv[a>>35&31],v=e Vq;if(Zc(a>>46&7)<oldP Cm){Qx[(a>>56)*Qm>>8 Lb e=v Wo j=Vz Zq i==j||i-1==j)Yc Ys X3=e H0&&(a>>40&3)?Ys(e Vu:Ys(a>>42&1)Zq X3?Wy(v,i-(i>j))>8:Wy(u,j-(i<=j))>8)Lo x=i==N?N:Us],y=!j?N:Z3[j-1];ll q=Yn[j]T1[i],p=Yx[j]By[i]Vp P=Xy*Z2*p,Q=Xy*Z2*q;Zc Jm=Zc(a>>43&7)<coalP?(X3?V3[v]:Uk[u]):1+Jf(a>>50)*nShift)>>14)Xc mn=i<j?(X3?j+1:0):j+1,mx=i<j?(X3?N:i-1):i-Pd(mn>mx)Lo k=X3?Yz mx,j+Jm):Xk mn,i-Jm);Zi l=Zl[Wd,h=Zl[u][x]+Zl[y][v];Vk Vi=Yg*Kg;Za th=1/Uq,Zz=B3 kept=-1;Zb t=0;t<multiK;t Hz w=k+(X3?t:-t)Zq w>mx||w<mn)w=X3?mn+t-1:mx-t+Pd(w<mn||w>mx)Xj Zc o=w?Z3[w-1]:N,d=w<N?Z3[w]:N;Zi ge=l+Zl[y][d]+Zl[o][x],Td=h+Zl[o][d]Xc dg=Zc(ge&Xm-Zc(Td&Xm,dr=Zc(ge Jj-Zc(Td Jj Vp Jo=coins[b&4095]*th;Za z=slack+dg*Vi-dr*2e-6-(Yn[w]T1 H3*P+(Yx[w]By H3*Q+Jo;if(z>Zz){Zz=z;Wi=Jo;kept=w;Je=dg;Jg=dr;Xj}b>>=12;Vh kept<0)Yc k=kept;V1=Yz{i,j,k});V0=Xk{i,j,k})-1;Qu=i+j+k-V1-V0-1;Kk=(Yn[k]T1 H3*p-(Yx[k]By H3*q;Yt}Vf maxBlock,extendC;Jc lift(Yh,Zn&w,Za Jo,Un,RNG&r Xi=Jv;Ys Xg=b-a<c-b;if(Yz b-a,c-b)>4||c-a<3)Yc Zu keep[8]={};Z4&Qq=Xg?L5:L4;Z4 Cg=Xx v H9*p=&Qq[Lg*v]Ug z=0;z<Lg;z++)keep[z]|=p[z];}Xc l=Xg?b:a,h=Xg?c:b;Y0=Xg?a:b;k<(Xg?b:c);k++)Cg(Xu)Xc p Z5,t Z5,n=0,f=0;Ys spread=extendC&&Uz(16)<extendC;Zc Q7=-1;Zb d=0;d<h-l;d Hz k=Xg?l+d:h-d-1,x=Xu;Ys force=keep[x>>6]>>(x&63)&1 Zq!force&&spread&&k==Q7){force=Hf Cg(x);Vh force Y6 n>=maxBlock)Yc t[n++]=x;if(spread&&((Xg?V3[x]:Uk[x])>1))Q7=k+(Xg?1:-1)Lr p[a+f++]=x;Vh!n||!f)Yc if(Xg){Bj(Lt+a,Lt+b,p+a+f);Bj(t,t+n,p+c-n)Lr{Tf(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Bj(Lt+b,Lt+c,p+a+n)Wo dg=0,de=0,Vn=-w.Vx(m),u=Uh(a-1),v=u;ll po=Yn[a],dc T3 i=a;i<=c;i Hz x=i==c?
Uh(c):p[i],y=Uh(i);Zi j=sr(u,x),k=sr(v,y);dg+=Zc(j&Vg-Zc(k&Vg;de+=Zc(j Vu-Zc(k Vu;u=x;v=y;if(i==c)Xj Zc d=Wy(x,i)Zq d>8)Yc Vn+=d*w.U6[x];dc+=(po-Yn[Yi[x]])*L3[x];po+=O[x];Vh La+dc>B||dg*Kg*Yg-de*2e-6-Z2*dc*Xy+Jo<=Zw*Vn)Yc Bj(p+a,p+c,Lt+a);s.W6(a,c-1);La+=dc;s.Gi+=dg;s.Ei+=de;s.H2;w.Te(s,m,Vn);Yt}Ve Bn[65536],therm,baseNoise;Vf lenG,keepG;Jc heatBath(Lc,Za Uq,Un,Za&Wi Yb a=(Wr&&Uz(4)H7)?(Yi[T4]+1)%N:Uz(N)Xc Wq=Yz N-a,Uz(16)<keepG?V3[Z3[a]]:1+Uz(lenG))Xc b=a+Wq,V6[b-1],lo0=0,hi0=N-Wq;Zb i=a;i<b;i++Jd=Us];lo0=Xk lo0,Ka-i+a);hi0=Yz hi0,Qj-i+a)Ug v:Qf[u]H8 Vz<a)lo0=Xk lo0,Vz+1);Vm[u]H8 Vz>=b)hi0=Yz hi0,Vz-Wq);Vh lo0>hi0)Lo l=Uh(a-1),h=Uh(b);Z4 Xo=Lw){Zi z=sr(i,j);Zd Zc(z&Vg*Yg*Kg-Zc(z Vu*2.e-6;}Vp Q2=Z2*Xy*(Uv),beta0=Z2*Xy*(Uo)Vp c0=Xo(l,x)+Xo(y,h)-Xo(l,h)-Q2*Yn[a]+beta0*Yx[a];Zo Vt=Kc Vq;Za T=therm/Uq,ss=B3 Qp=-1;Za Zz=c0+T*baseNoise*Bn[Kc Vq]-Yz 2.e-3,Zw*8);Y0=lo0;k<=hi0+Wq;k++Y6(k>=a&&k<=b)||(k<a?k:k-Wq)<lo0||(k<a?k:k-Wq)>hi0 Xt i=Uh(k-1),j=Uh(k)Vp z=Xo(i,x)+Xo(y,j)-Xo(i,j)-Q2*Yn[k]+beta0*Yx[k]Vp nx=Bn[(Vt+k)Vq]*T;if(z+nx>Zz)Zz=z+nx,Qp=k,ss=nx;Vh Qp<0)Yc V1=Yz a,Qp);V0=Xk b,Qp)-1;Qu=Qp<a?a:b;Wp;Wi=Xk 0.,ss);Yt}Vf invK,invQ Z5[12],nr Z5;Yd Ut{Z9 v Hz n=Tp Qg[12];Ye{if(Xd[Wd<-1e6 Ue x=Xd[Wd-Q2*Ch[u]Xc t=Yz 11,n)Zq n==12&&x<=Qg[11])Zf Y4 t&&x>Qg[Pk)Qg[t]=Qg[Pk,Tt[t]=Tt[Pk,t--;Qg[t]=x;Tt[t]=u;n=Yz 12,n+1);}nr[v]=n;}}Vf layers;Ve K4,Jp,Bo;Ve weightR,limitR,pruneR,K5;Ze array<ll,3>oldKey[24];Vf W7;Vf tick,Bp;Ve caution;Vf dead Bz;Vf nextK,stepK;Z6 Yu turn(Kw,Zh V9&m,Zc Xp Y6 w.U5){Vr;Zd Wo*Ps(t,p,Y8*x)Qw,T5;Qo(p+y,Ce+y,p,Y8*x);Qo(p,t,Y8*y)Wo was=w.X9;w.X9+=Xp;Zc Xz=was?Pe[V1]:0;ll o=Yn[V1],r=Yx[V1];Y0=V1;k<=V0;k Hz v=Xu;Z4&z=data0[v];Vz=k;Yn[W0=o+=z.o;Yx[W0=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Xd[k]=w.U6[v];w.D[k]=b*C9,Xk l,h));Pe[W0=Xz+=w.D[k];Vh w.X9 Y6!was)fill(Pe+1,Pe+V1+1,0)Zq!was)fill(Pe+V0+2,Pe+N+1,Xz);Vl Xp)Y0=V0+2;k<=N;k++)Pe[k]+=Xp;}s.W5;}Jc Vj;Yp Rate{Zc tries[2],hits[2];};Ze Rate rates[24];Vf Tg;Ve jitterR;Ze RNG twist(235893);Jc Ll(Kw,Zh V9&m,Za room,Un,Zc Wg Y6 Wg==W7)Tg=Vj?3:1;Zc Td=w.Vx(m);oldKey[Wg]={La,s.Gi,s.Ei};Z4 no=[]Wm{Yc}Xc v=Pm,m,Td,no)Zq v==w.X7)Yc turn(s,w,m,v);room-=v*Zw;Zc cuts[3]={V1,V1+Jv-Qu,Jv}Xc g=-1;Za low=1e5;Y0:cuts)if(k&&k<N Yb x=Z3[Pj,y=Xu Ld Vp z=B9-.002*((e Jj*Kg)-Ch[x]-Tb[y]Zq z<low)g=k,low=z;Vh g>0 Jd=Z3[g-1],v=Z3[g]Xc limit=Yz J1[u],stepK)Xc n=Yz invK,nr[v])Vp Zz=Wg?-Jp:0.,remain=Tp Bq=Wg?-Jp-limitR*K5:0.;Za ceiling=Wg?pruneR*K5:0.;V9 more,C3;Zc arg1=N,arg2=N;Zh Ys branch=Wg&&Tg;Za Xv=Zz,K6=0.;Zc Jq=limit+n;Zc trials=Jq?nextK:B3 z0=0,Wq=1;Zc a0=Z3[g-1],b0=Z3[g];Zi Td=Zl[a0][b0]Ug t=0;t<trials;t+=2 Yb z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;Zc i=g,j=g;if(z<limit)j=Yi[Cy[u*24+z]Vq];Y5 i=Yi[Tt[z-limit]]+1;Zc Jm=Wq Zq++z0==Jq)z0=0,++Wq;if(i==j||i==j+1 Xt a=Yz i,j),b=Xk i,j)Xc xi=i==g?a0:Pl,yi=i==g?b0:i==N?N:Us],xj=j==g?a0:j?Z3[j-1]:N,yj=j==g?b0:Z3[j];Zi one=Zl[xi][yj],two=Td+(i==g?Zl[xj][yj]:Zl[xi][yi]);ll po=Yn[i],pp=Yx[i],O2=Yn[j]-po,P2=Yx[j]-pp;Zc k0=i>j?Xk a+1,b-Jm):C9,a-Jm),k1=i>j?Yz b-1,a+Jm):Yz N,b+Jm)Pq k=X3?k1:k0;if(k==a||k==b)Zf V9 h;Zc L=h.a=Yz a,k),D=Xk b,k),C=h.b=a+b+k-L-D;h.c=D-Pd(L==V1&&D-1==V0&&C==cuts[1]Ts!w.U5&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8)Xt xk=k?Z3[Pj:N,yk=k<N?Xu:N;Zi A=one+Zl[xj][yk]+Zl[xk][yi],Z=two+Zl[xk][yk];h.dGi=Zc(A&Xm-Zc(Z&Xm;h.dEi=Zc(A Jj-Zc(Z Jj;h.dC=(Yn[k]-po)*P2-(Yx[k]-pp)*O2;Za rem=room+h.dGi*Kg*Yg-Kp*h.dEi-h.dC*Z2*Xy;Zc d=w.Vx(h)Zq rem+Zw*d<=Bq Xt p=Pm,h,d,Xx z){
Zd rem<=Zw*z+Bq;}Hy p==w.X7||rem<=Zw*p+Bq Ue Kh=room+deltaF(s,h,1,Z2)Vp Ki=Kh-Zw*p;if(Ki<=Bq)Zf array<ll,3>Wh{La+h.dC,s.Gi+h.dGi,s.Ei+h.dEi}Xc ix=Wg;Y4 ix<=W7&&oldKey[ix]!=Wh)ix++Zq ix<=W7 Ts Ki>0 Y6!Y1,h))Zf turn(s,w,h,p);Yt}{Z4 weak=Xx x,Zc y Y6 x==N||y==N)Zd 0.;Za q=Ch[x]+Tb[y]Ld;Zd q-B9+.002*((e Jj*Kg);}Vp opt=Xk{weak(xi,yj),weak(xj,yk),weak(xk,yi)});Ki+=Yz ceiling,weightR*opt)Zq Wg&&jitterR)Ki-=jitterR*(twist.Yq()>>48)Zq Ki<=H4 Xt x=Z3[L],y=Z3[D-1]Zq tick-dead[x][y]<Bp)Ki-=caution*K5;if(Ki<=H4||!Y1,h)Ts Ki>Zz Y6 branch)C3=more,Xv=Zz,K6=remain;Zz=Ki;more=h;remain=Kh;arg1=x;arg2=y;}Vl h.a!=more.a||h.b!=more.b||h.c!=more.c){C3=h;Xv=Ki;K6=Kh;}Bq=Xk Bq,H4-ceiling);}}Vh more.b Y6 Ll(s,w,more,remain,Lu,Wg-1))Yt dead[arg1][arg2]=tick;if(C3.b&&Tg){--Tg;if(Ll(s,w,C3,K6,Lu,Wg-1))Yt}}}V9 inv;inv.a=V1;inv.c=V0;inv.b=cuts[1];inv.dC=-Kk;inv.dGi=-Je;inv.dEi=-Jg;turn(s,w,inv,-v);Yc}Yp Survival{Zc H5=0,n Z5,X1 Z5;Yu Te(Yw){++H5 Qe Jd=Xu,v=Uh(k+1)Zq n[u]&&X1[u]==v)n[u]++;Y5 n[u]=1,X1[u]=v;}}Za strength Y2 J9 n[a]&&X1[a]==b?Yz 1.,Za(n[a])/Xk H5,1)):0.;}}U8;Yp Trellis{using U64=Zu;Ze V4 M=3841,H=8192,K=12288,J=4096;Yp Arc{J3 v,Q7;Pc Front{Zc tail,Yq;Za score;Pc Set{U64 Wh;Zc head;ll U9;U64 sig;Pc Map{Set Ws[M+1]Xc Yv=B3 Qq[H]={};X5 Wt[4][J],Yq[4][M+1];Yu Wu){Yv=0;memset(Qq,0,sizeof(Qq));memset(Wt,0,sizeof Wt)Wo slot(U64 x){Zo g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Y4 Qq[g]&&Ws[Qq[g]].Wh!=x)g=(g+1)&(H-1);Zd g Wo Cg(U64 x,U64 sig=0 Yb&i=Qq[slot(x)]Zq!i){i=++Yv;Ws[i]={x,-1,0,sig};Ud<4;b++H9&w=Wt[b][(sig>>(b*12))&(J-1)];Yq[b][i]=w;w=i;}}Zd i;}}tables[2];Front line[2][K];Arc choice Z5[K];X5 p[M]Z5;U64 Wh[512],Qz[M],tag Z5,K7[M]Xc n=B3 Br=3840;Za Xz=0.283,Yq=Xz;Trellis(){RNG r(93979)Ug z=0;z<512;z++){Wh[z]=(Kc&~511ull)|z;if(z<505)tag[z]=Kc&~(U64(J-1)<<((z&3)*12));}}Yu save(Yw,Za Vc Y6 Vc<Yq||n>=Br||n>=M-1)Zd;copy_n(Jw,N,p[n++]);Yq+=(.985-Xz)/Br;}Yu solve(Zk,Za Th,Zc Wa=0,Za Z2=1.){copy_n(Jw,N,p[n])Xc r=n+1-Wa;Wb(Qz,r,0);Wb(K7,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->Wu);x->Ws[x->Cg(0)].head=0;u[0]={N,-1,0}Vp Wj=Yg*Kg;Za Zz=We;Zc end=-1,idx=-1;Za Wi=0;Z4 w=[&]Y2{Zi h=B8;Zd(h&Xm*Wj-(h Jj*Kp;}Xc by[M]Qe Pr y->Wu);Y9<r;j Hz v=p[j+Wa][k];Qz[j]^=Wh[v];K7[j]^=tag[v];by[j]=y->Cg(Qz[j],K7[j])Wo q=B3 ref=Xu,Q3=k?Z3[Pj:N;Wi+=w(Q3,ref)T1[k]*L3[ref]*Xy*Z2;Zb h=1;h<=x->Yv;h++){Set&Q6=x->Ws[h]Zq Q6.head<0)Zf Ud<4;b++)Zb t=y->Wt[b][(Q6.sig>>(12*b))&(J-1)];t;t=y->Yq[b][t]){U64 Xp=Q6.Wh^y->Ws[t].Wh;Zc z=Xp&511 Zq(z&3)!=b||z>=N||Xp!=Wh[z]||lo[z]>k||hi[z]<k Ue Kh=-1e30;Zc arg T3 i=Q6.head;i>=0;i=u[i].Yq Qi f=u[i].score+w(u[i].tail,z)Zq f>Kh)Kh=f,arg=i;}Kh-=Q6.U9*L3[z]*Xy*Z2;Set&to=y->Ws[t];to.U9=Q6.U9+O[z]Zq q>=K)Zf choice[k][q]={(J3)z,(J3)arg};v[q]={z,to.head,Kh};to.head=q;if(t==by[r-1]Yb X1=k+1<N?Z3[W0:N;Za f=Kh-Wi+w(z,X1)-w(ref,X1)Zq f>Zz)Zz=f,end=k,idx=q;}++q;}Vh!q)Xj Qh(Kb;Qh(x,y);Vh end<0)Zd;Z4 Ci=Z3;Y0=end;k>=0;k--H9 a=choice[k][idx];idx=a.Q7;Ci[k]=a.v;Vh X4(Ci)&&scoreF(Ci)>s.F()+We Y6 fullCost(Ci)<=B)s.Wu Ci),Yj Vl Z2<2.5&&Zv<Th)solve(s,Th,Wa,Z2==1.?1.5:2.5);}}};Ze Trellis net;Yp Flow{Zu known Z5[8]={};X5 Q7 Z5={},Li Z5={}Xc periods=Tp turn=1.,nov=1.,response=1.,switched=-1.;Yu observe(Yw,Za Xh Yb dif=0,Cg=0,dist=0 Qe Jd=Xu,v=k==H1?N:Z3[W0;Zu&Qq=known[u][v/64],h=Qb(v&63);dif+=v!=Q7[u];Cg+=!(Qq&h);Qq|=h;dist+=Yz 12,abs(Li[u]-k));Li[u]=k;Q7[u]=v;Vh++periods==1)Zd;Za z=dif+.03*N;turn+=.2*Ck(dif)/N-turn);nov+=.2*(Cg/z-nov)Vp movement=V7 dist/(9.*z)-(1.23-.46*Xh
),-.55,.55);response=exp(0.5625*movement)Vp detect=nov;if(switched<0&&Xh<K4&&Xh>=.18&&detect<0.07){switched=Xh;K4=Xh;}}}Ky;Yp Pivot{Zc mode=1,extent=12,outer=5;Zc every=2048,C1=5;Za heat=.35,Xz=.28;Yp Option{ll Xb;Za Wh;Zc cut,Ki,risk,Xp;Pc List{Option a[16]Xc n,edge;Yu put(Option q Yb j=n++;Y4 j&&a[j-1].Wh<q.Wh)a[j]=a[j-1],--j;a[j]=q;}Pc Pick{V9 m;Zc mid=0,Xp=Tp Xo=0,Wh=0;};Ve jitter(Za amp,Zo C0,Zc u,W3 amp*Bn[((C0^Zo(u*509+v))*0x9e3779b9u)H0];}Ys choose(Yw,Zh Zn&w,Zc h,Un,Za Jo,Za scatter,Zo C0,Pick&Ci){List X2[41],Xg[41]Xc sizes[2]={};Vk Wj=Yg*Kg;Zh Ys clean=Bb+s.G>=1.;Ua f=Z3[h-1],t=Z3[h];Zo Bi=Zl[f][t]Pq n=X3?N-h:h;Z4 groups=X3?Xg:X2;Zb Q8=0;Q8<=Yz n-1,extent);Q8 Hz i=X3?h+Q8:h-Q8;Zc u=X3?Us]:Pl Zq Wy(u,h-1+X3)>8||(!Q8&&mode==2))Zf Z4&q=groups[sizes[X3]];q.n=0;q.edge=u Zq!Q8)q.put({0,0,h,0,0,0});Y5 Zb Wq=1;Wq<=Yz n-Q8,outer);Wq Hz c=X3?i+Wq:i-Wq;V9 m;V1=X3?h:c;Qu=i;V0=(X3?c:h)-1 Zq!Y1,m))Xj Zc Xp=Pm,m,w.Vx(m),[]Wm{Yc}Hy Xp==w.X7 Xt p=c?Z3[c-1]:N,d=c<N?Z3[c]:N;Zo Td=Zl[p][d]+Zl[Pl][Us]];Zo Lj=X3?Zl[p][t]+Zl[Pl][d]:Zl[p][Us]]+Zl[f][d]Xc g=Zc(Lj&Xm-Zc(Td&Xm,r=Zc(Lj Jj-Zc(Td Jj;ll money=(Yn[Jv]T1 H3*(Yx[i]By[V1])-(Yx[Jv]By H3*(Yn[i]T1[V1]);q.put({money,g*Wj-r*Kp-money*Z2*Xy-Xp*Zw,c,g,r,Xp});Vh q.n)++sizes[X3];}}Xa<sizes[0];a++)Ud<sizes[1];b++H9&x=X2[a];Z4&y=Xg[b]Xc u=x.edge,v=y.edge Zq(u==f&&v==t)||(mode==3&&u!=f&&v!=t))Zf Zo e=Zl[Wd Xc g=Zc(e&Xm-Zc(Bi&Xm,r=Zc(e Jj-Zc(Bi Jj Vp C4=g*Wj-r*Kp+Jo;Za noise=jitter(scatter,C0,Kb Vp Qy-1.e-12;Ya<x.n;i++H9&l=x.a[i]Zq clean&&l.Wh+y.a[0].Wh<cutoff)Xj Y9<y.n;j++H9&z=y.a[j]Zq clean&&l.Wh+z.Wh<cutoff)Xj V9 m;V1=l.cut;V0=z.cut-1;Qu=Kl+1;m.j=Vz;Je=g+l.Ki+z.Ki;Jg=r+l.risk+z.risk;Kk=l.Xb+z.Xb;Zc Xp=l.Xp+z.Xp;Za d=Uc,1,Z2)-Zw*Xp;if(d+Jo<=0 Ue X9=d+Jo+noise;if(X9>Ci.Wh)Ci={m,h,Xp,d,X9},Qy-1.e-12;}}}Zd Ci.mid!=0;Cj apply(Kw,Zh Pick&Ci H9&m=Ci.m;Zc h=Ci.mid;Z4 b=Lt Zq Qu<h)rotate(b+V1,b+Qu,b+h)Zq m.j>h)rotate(b+h,b+m.j,b+Jv);T6 s.W5;w.Te(s,m,Ci.Xp);}Ys drive(Kw,RNG&r,Za Uq,Un Yb h=1+Uz(H1)Zq Wr&&Uz(8)<C1)h=Yz H1,Yi[T4]+1);Pick a;Zo C0=Kc Zq!choose(s,w,h,Lu,coins[C0&4095]/Uq,heat/Uq,C0,a))Yc apply(s,w,a)Zq!w.X9)Yj Yt}};Yd refreshValues(Yw){Xa<N;++a){B6=-1e9;Zb c:X6[a])B6=Xk B6,sv(a,c)*Yg Uu(a,c)-Tc*Tb[c]);}Cj mirror(Kw,Zo Zs){Bd=!Bd;Qh(O,L3);Qh(Qf,Ba);Qh(L4,L5);Tf(topo.Ym,topo.Ql);Vy Yb l=lo[i];lo[i]=H1-hi[i];hi[i]=H1-l;Cc};Qh(Ch[i],Tb H3;xc[i]=0;Y9<i;j++){Qh(SR[i*N+j],SR[j*N+i]);Qh(Lk[W4,Lk[j]H3;Qh(tax[W4,tax[j]H3;Qh(Xd[W4,Xd[j]H3;Qh(dead[W4,dead[j]H3;}}Zb t=0;t<Qm;t Hz a Z5;Wb(a,N,-1);Yf Yb Qx[t]Zq v>=0)a[v]=u;}Ye Y3.Yq[u][t]=a[u];}Y3.B4;Z4 flip=[&](Zp&x){Tf(x.p.Ym,x.p.Ql);x.W6(0,H1);};Qh(V3,Uk)Zq U8.H5){Survival tmp{};tmp.H5=U8.H5;Wb(tmp.X1,N,-1)Kx Yb b=U8.X1[a]Zq b>=0)tmp.X1[b]=a,tmp.n[b]=U8.n[a];}U8=tmp;Vh Ky.periods Yb Td Z5;Wb(Td,N,N)Kx){Td[Ky.Q7[a]]=a;Ky.Li[a]=H1-Ky.Li[a];}copy_n(Td,N,Ky.Q7)Kx){Ky.known[a][N/64]&=~(Qb(N%64));Ud<a;b++H9&x=Ky.known[a][b/64];Z4&y=Ky.known[b][a/64]Zq((x>>(b%64))^(y>>(a%64)))&1)x^=Qb(b%64),y^=Qb(a%64);}}}flip(s);flip(K3);w.Wu s)Qe)Pe[W0=Pe[k]+w.D[k];Ya<Hj;i++)Tf(net.p[i],net.p[i]+N)Xc lower Z5,upper Z5;Yf Yb a=Ka,b=Qj Ug v:Qf[u])a=Xk a,Vz+1);Vm[u])b=Yz b,Vz-1);lower[u]=a;upper[u]=b;}Vk local=.47,dis=.65,Xb=.72;Ye V8(Xd[Wd>-100. Yb i=Kl,j=Vz;Z4 penalty=Xx a,C8,Zc d Yb Qp=k-(d<k)Vp charge=Za((Yn[k]T1[d])*L3[a]-(Yx[k]By[d])*O[a])*Xy;Zc Jm=C9,Xk lower[a]-Qp,Qp-upper[a]));Zd Xb*V7 charge,-.4*K5,2.*K5)+dis*K5*Yz 1.,.24*Jm);}Vp fee=Yz penalty(u,j,i),penalty(v,T2,j));Xd[Wd=sv(Kb*Yg
-Kv(Kb-.075*Tq-local*(fee+K5*.55*abs(i-j)/N);}Jk;Jy;}Ze V4 archEvery=32,archLen=5;Ze constexpr Za archStart=.29,archHeat=1.3;Jc arch(Kw,RNG&r,Za Uq,Un Jd=Uz(N)Zq Wr&&Uz(3)H7)u=T4 Xc v=Lv[Uz(32)]Vq;if(Uz(3)H7&&nr[u]){v=u;u=Tt[Uz(Yz nr[v],5))]Wo b=Kl+1,c=Vz Zq b+2>c)Lo l=Yz b,1+Uz(archLen)),q=Yz N-c,1+Uz(archLen)Hy Uz(2))l=Uk[u]Zq Uz(2))q=V3[v]Xc a=b-l,d=c+q;if(a<0||d>N)Lo lo0=Xk{b+1,Ka-4,V5-5}),hi0=Yz{c-1,Qj+6,Vv+5}Hy hi0<lo0)Yc ll L=Uo,R=Yn[d]T1[c],P=Uv,Q=Yx[d]By[c]Xc V6[d-1],i=a?Z3[a-1]:N,j=d==N?N:Z3[d],f=Z3[b],t=Z3[c-1];Zo Cg=Zl[i][f]+Zl[t][j]+Zl[Wd;Zo sub=Zl[i][x]+Zl[u][f]+Zl[t][v]+Zl[y][j]Vp temp=archHeat/Uq;Za Zz=0;Pivot::Pick Ci;Zb h=lo0;h<=hi0;h Hz k=Z3[h-1],z=Z3[h];Zo A=Cg+Zl[k][x]+Zl[y][z],B0=sub+Zl[k][z];V9 m;Tu=b;m.j=c;V0=d-1;Je=Zc(A&Xm-Zc(B0&Xm;Jg=Zc(A Jj-Zc(B0 Jj;Kk=(Yn[h]T1[b])*P-(Yx[h]By[b])*L+(Yx[c]By[h])*R-(Yn[c]T1[h])*Q;Za K6=coins[Kc&4095]*temp;Za raw=Je*Yg*Kg-Jg*2.e-6-Kk*Z2*Xy+K6;if(raw+Zw*w.Vx(m)<=Zz)Zf V9 p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;Z4 no=[]Wm{Yc}Xc X2=Pm,p,w.Vx(p),no)Zq X2==w.X7 Xt Xg=Pm,p2,w.Vx(p2),no)Zq Xg==w.X7 Ue Xp=Uc,1,Z2)+K6-Zw*(X2+Xg)Zq Xp<=Zz||!Y1,p)||!Y1,p2))Zf Zz=Xp;Ci={m,h,X2+Xg,Xp,Xp};Vh!Ci.mid)Yc Pivot::apply(s,w,Ci)Zq!w.X9)Yj Yt}Yp Drift{J3 lag[32]Z5;Zc at=Tp ema=-1;Za observe(Yw,Zc n,Za goal,Zc Ko,Za Ti,Za Q2 Yb different=0,index=at++%n;Vy Jd=Us],v=Uh(T2);different+=lag[index][u]!=v;lag[index][u]=v;Vh at<=n)Zd 1.;Za Bs=(different+.05*N)/(Ko+.05*N)Vp ref=(N*(1.-exp(-Ti*8192*n*.46/N))+.05*N)/(goal+.05*N)Vp rel=V7 Bs/ref,.35,2.5)Zq ema<0)ema=rel;ema+=.17*(rel-ema);Zd pow(ema,Q2);}}drift;Yd anneal(Zk,X8,Ln,Za heat=Uj,Za mu0=Bc Y6 heat>.5&&N>=50)K2(Qn+s.G));Vk curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;Ua mode=1,Yy=4,C1=6;Vk factor=2.09,initprice=0.71,pEnd=0.747;scan=2;term=.6;Za qq=1./L9;Jn=29000/(qq*100+.002);U2){xc[i]=0;Y9<N;++j)Lk[W4=Zc(Jn*(qq*sv(i,j)-Kv(i,j)));}Jn*=Xy;Vk live=0.874,kept=1.4,rho=.27,K0=.05;Za ema=-1;Zc hist Z5;Vy)hist[Us]]=Uh(T2);Ua chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Za&d:Bn Qi u=(Zt(1048576)+.5)/1048576.;d=-log(-log(u));}weightR=.9;limitR=.5;pruneR=.7;K5=Up;layers=7;Bo=2.18;nextK=30;stepK=5;K4=.34;Vk grantW=0.76,gateW=1,radiusW=1.5;Ua freq=8;caution=.6;Bp=17;Vk lose=2.52;invK=stepK;if(invK&&N>=50)Ut Vp Xh=0;Vk ramp=lose*1.875,pivot=.018;Ua liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Ya<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP=5;conf=1.5;Q3=.06;rent=.05;Zh Ys adapt=N>=20,Xq=heat>0.5;if(Xq){Qm=Y3.slot=0;Wb(V3,N,1);Wb(Uk,N,1);}Za Vi=0.001+38.0*Yz 0.01,Yg)Vp T0=adapt?Vi*(Xq?0.38:0.135):heat*C2(s,Vb,1)Vp Tend=adapt?Vi*0.055:T0*1e-4;Za Uq=Uj/T0,adj=Bc;long X1=Tp Xz=Zv,invDur=Uj/Xk 1e-9,Z1-Xz);Yj long Ux=0,Vd=0;Zn Hx;Zp peak;Za K8=-Z8;Zc arcs=0 Zj Zh Z4&Qq:Ba)arcs+=Zc(Qq Yl);Zh Zo Zs=N<50?0u:(4*arcs<N?6:13);Ua fq=15-mode;if(Zs)initQ(Zs);Ys H6=Hk&&La<=B;if(H6){Wb(Hx.U6,N,4);Hx.Wu s);Hx.U5=Hf Ye if(Ka||Qj!=H1)Hx.U5=Zr}Za control=Uj;Zc Wk=0;Vk extra=(Hk)?initialExtraPrice(s):Bc;Za Zw=Bc,Z2=Uj;Z4 Tj=[&](){H6=false Zq!Wz)Zd;Z4 p=Q0(Z3)Zq X4(p)&&Uw<=B)s.Wu p);Y5 s=K3;Wz=0;Yj}Vp Jr=.625;Za Tk=.45;Za wave=.34,wake=B3 pairA Z5,pairB Z5,paid Z5,np=0;Z4 clearWave=[&](Y6!Q5)Zd;Ya<np;i Hz a=pairA[i],b=pairB[i];SR[a*N+b]-=Zo(paid H3<<17;B8-=Zo(paid H3<<19;}Q5=Zr np=0;L2.syncGE(Hy!Wz)Yj};constexpr Za sens=.92,goalTune=1.1,startLag=.28;V4 tau=15;Ze Pivot dual;RNG pivotRng(Vb.s^0xabb195c18ULL)Zj;;Vd++Y6(Vd&255)H7 Qi t=Zv
;tick=1+Bp+Zc(Vd>>10)L1*invDur;Xh=Vc;if(Q5&&(Vc>=wake||Vc>=Tk||Vc>=Jr||Vc>=.965))clearWave(Hy H6&&!Q5&&Vc>=wave&&Vc<.925&&Vc+.01<Tk&&Vc+.009<Jr){wave=Vc+.036;wake=Vc+.007;Zc amount=V7 Zc(1.8e6/Uq),60,520);Y0=1;k<N;k Hz a=Z3[Pj,b=Xu Zq Bk[a]<8||pivotRng.Z0(10)Ue Cx=Ch[a]+Tb[b]-B7+Kv(W1 Zq Cx<-.55*K5)Zf pairA[np]=a;pairB[np]=b;paid[np++]=amount;SR[a*N+b]+=Zo(amount)<<17;B8+=Zo(amount)<<19;}Q5=Hf L2.H2;Vh H6&&Vc>=Tk&&Vc<.956&&!(Vd&16383)){Tk+=.25;mirror(s,Hx,Zs);K8=-1e20;Z4 invert=[](Z4 Qq Yb Q7 Z5;Wb(Q7,N,-1);Vy)if(Qq[i]>=0)Q7[Qq[i]]=i;copy_n(Q7,N,Qq);};invert(hist);Yk<Yz tau,drift.at);k++)invert(drift.lag[k]);Vh H6&&Vc>=archStart&&!(Vd&(archEvery-1)))Y9<Xk 1,256/archEvery);j++)Ux+=arch(s,Hx,Vb,Uq,Lu)Zq H6&&dual.mode&&Vc>=dual.Xz&&Vc<.982&&!(Vd&(dual.every-1))&&dual.drive(s,Hx,pivotRng,Uq,Lu))++Ux;if(Hk&&Vc>=.08+U8.H5*.15)U8.Te(s)Zq Hk&&!(Vd&16383))Ky.observe(s,Vc)Zq Hk Y6!Hj&&Vc>=net.Yq){K2(Yg);Jk;}net.save(s,Vc);Vh Hk&&Vc>=Jr&&Vc<.975&&!U1){Jr+=.085;Zp b=K3;Za f=U4;net.solve(b,Z1,C9,Hj-960)Hy U4>f+We&&U4-s.F()+Zw*Wz>(Z2-1)*(K3.Xb-La)*Xy){s=K3;if(H6){Wz=0;Hx.Wu s);}}Vh N>=20&&(Vd&16383)H7 Y6!Vd||(Vd&Vg==0)Jy;Vh Zs Y6 Cn)updateCoalitions(s,Vb)Zq Xq&&(Vd&4095)H7 Qi f=s.F(Hy f>K8){peak=s;K8=f;Vh(Vd&Vg==0){Y3.save(peak);K8=-Z8;}Vh(Vd&511)H7 Jd=Jf Vd>>8)%N);rerank(s,u);rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,Zs);fillQ((u+1)%N,Zs);Vh Xq)Z2=Uj+initprice*extra*Xk Bc,Uj-Vc/pEnd);Vl mu0>Bc)Z2=Uj+mu0*Xk Bc,Uj-1.2*Vc);Vh H6 Qi u=Vc/stopsoft;if(u>=Uj)Tj();Y5{if(Vd&&!Wz)++Wk;if(Vd&&Cn){control=V7 control*exp(.10*(CH*.18-Wk/32.0)),.04,4.0);Wk=0 Zq!Hx.U5&&(Vd Vq)H7)Hx.adjust(s);}Zw=Vi*.075*.25*control*pow(2.0/.075,u*u);}Vh adapt&&Vd&&Cn Qi rate=(Ux-X1)/8192.0;Za decay=Zs&&Xq?fade:0.01;Za Ti=factor*(Zs?1.2:Uj)*(Xq?0.019:0.003)*pow(decay,Vc*(1+curve*(1-Vc))*cooldown)Xc changes=0;Vy Yb&h=hist[Us]],v=Uh(T2);changes+=h!=v;h=v;}Za goal=N*(1-exp(-kept*Ti*8192/N))Vp Bs=changes/(goal+.02)Zq Hk){Bs*=Ky.response;if(Vc>=startLag)Bs*=goalTune*drift.observe(s,tau,goal,changes,Ti,sens);Vh ema<0)ema=Bs;ema+=(Bs-ema)*rho;Za step=V7-K0*log(.025+live*ema+(1-live)*rate/(Ti+1e-6)),-.06,.06);adj=V7 adj+step,-1.8,Uj);X1=Ux;}Uq=Uj/(T0*pow(Tend/T0,Vc)*exp(adj));}Jp=Bo/Uq;V9 m;Za Wi=-Pd(Zs&&Vd%GRate==0 Y6!heatBath(Jx,Uq,Z2,H6?Zw:0,Wi))Zf}Vl Zs&&(Vb.s>>60)<(Zo)mode Y6!((Vb.s&7)?braid(Jx,Yy,C1):four(Jx,Yy,C1)))Zf}Vl Zs&&Jf Vb.s>>60))<mode+fq Y6 Wm(Vb.s>>48&15)<chance Y6!fan(Jx,Uq,Lu*Yz 10,Wz),Wi))Zf}Vl!quick(Jx))Zf}Vl!propose(Jx,Zs)Ue d=Uc,1,Z2)Zq H6 Yb Td=Hx.Vx(m)Vp Jo=Hw;Z4 rescue=[&]Ck bump Y6 Xw||Xh<pivot)Zd;Za grant=Jo*(lose+Xh*Xh*ramp)Zq Xh>=K4+.01&&d+grant<=bump&&Jf Vb.s>>34)&15)<freq Y6 d+grant+radiusW*K5<=bump)Zd;Z4 Cx=[&]Y2{if(a<0||b>=N)Zd 0.;Zc V6[b]Ld;Zd Ch[x]+Tb[y]-B9+(e Jj*Kp;}Vp opt=Xk{Cx(V1-1,Qu),Cx(V0,V1),Cx(Qu-1,Jv)});grant=gateW*grant+grantW*opt;Vh d+grant>bump&&Y1,m)Yb L7=Yz 3,4*(V0-V1)/N)+4*(Qu-V1>Jv-Qu)+8*Yz 2,Zc(Xk 0.,-d/K5)*3));Z4&z=rates[L7]Xc&t=z.tries[0],&u=z.tries[1],&g=z.hits[0],&h=z.hits[1]Zq t+u>=640)t/=2,u/=2,g/=2,h/=2;Zo draw=twist.Yq()>>28;Vj=Xh>=K4&&((draw&7)H7||((draw&7)>1&&(u<10||(t>=10&&(h+1.)*(t+32)>1.24*(g+1.)*(u+32)))));++z.tries[Vj];W7=Xh<K4?0:Vj?16:layers;Jp=Bo*(Vj?1.68:1.)/Uq;jitterR=Vj?.14*K5/65536:Pb(Ll(s,Hx,m,d+Jo,Lu,W7)){++z.hits[Vj];++Ux Zq!Wz)Yj}}}Zq d+Jo+Zw*Td<=0){rescue(0);Zf}Z4 U7=Xx x){Zd d+Jo<=Zw*x;}Xc Xp=Hx.Vn(s,m,Td,U7)Zq Xp==Zn::X7||U7(Xp)Y6!Xw&&Xh>=pivot Yb z0=Z3[V1],z1=Z3[Qu]Xc pay=Hx.U5?0:Hx.Xd[V1]*Hx.Xe
(z0,V1+Jv-Qu)+Hx.Xd[Qu]*Hx.Xe(z1,V1);rescue(Zw*(pay-Td));}Zf Vh!(Xw==2?fourPrec(W2:Xw?K1(W2:Y1,m))Y6!Xw&&Zc(Vb.s>>50&15)<liftR&&lift(s,m,Hx,Jo,Lu,Vb)){Ux++Zq!Wz)Yj}Zf Vh!Xw)turn(s,Hx,m,Xp);Y5{Vr;Hx.Te(s,m,Xp);}}Y5{if(d<0&&d+(Hw)<=0 Ts!Q4(W2)Zf Vr;}Ux++Zq!Wz&&(d>0||H6||Z2!=Uj)&&La<=B)Yj}clearWave();Tj();Yj Wr=0;}Ze uint16_t J4 Bz;Vf Vo=0;Yd buildNetEdges(Y6!Hj){Vo=0;Zd;}U2)memset(J4[i],0,sizeof(uint16_t)*N)Ug r=0;r<Hj;++r){Zh X5*Qq=net.p[r];Yk+1<Hm)J4[Qq[k]][Qq[W0]++;}Vo=Hj;}Lm J5 Y2{if(a<0||b<0||a>=N||b>=N||!Vo)Zd Bc;Zd Yz Uj,Za(J4[a][b])/Vo);}Yp Band{using U64=Zu;Yp Kj{U64 a,b;Kj operator&(Kj x)J9{a&x.a,b&x.b};}Kj operator|(Kj x)J9{a|x.a,b|x.b};}Yu mark(C8){Pn|=Qb(k&63);}Yu del(C8){Pn&=~(Qb(k&63))Wo Wt()J9 a?Xn(a):64+Xn(b)Wo pop(Y6 a Yb i=Xn(a);a&=a-1;Zd i Wo i=Xn(b)+64;b&=b-1;Zd i;}Ys has(C8)J9(Pn>>(k&63))&1 Wo Yv()J9 Bt(a)+Bt(b);}operator Ys()J9 a||b;}};Ze Kj Y7(Zc i){Zd{i<64?(Qb i)-1:Hg,i<=64?0ULL:(Qb(i-64))-1};}Ze V4 M=128,H=1<<16,W=1024,K=24;Yp Job{Zc at,to,early,late,Q6,X1,Wq,Z1;ll o,p;Kj Qf,pref;Pc Line{Kj rem,due;Zc tm,X1;Zo hash;Za Xo;Pc Ed{Za raw,f;Zo code;Zc src;J3 J6;Pc Back{J3 father,J6;}Xc Yy=244,degree=15,Jq=112,cap=6;Za W8=1.;Za fee=0.188,noise=.044,alpha0=.24,disp=.12;Zc cutbin[W*(K+8)]Vp margin=.11,bins=126;Za noise0[4096]Vp wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Z5={}Xc tries=5,land=2;Za breadth=1.04,capRange=.6,wide=1.4;Hp>select(B5 Yb n=Yz{N,126,Jq/2+Zt(Jq)}Hy Qd>=chance Yb Xz=Zt(N-n+1)Zq Zt(5)H7)Xz=Zt(2)?0:N-n;Wb(brk,N,1);Zd{Xz,Xz+n}Wo Yv=Yz land,(n+10)/11)Vp K9=Up,cash Z5,Kh Z5;Zc Kq Z5,C4[2]Xc X2=N,Xg T3 i=1;i<N;i Hz a=Pl,b=Us]Vp ev=B7-Kv(W1;cash[i]=(ev-grip*(Ch[a]+Tb[b]))/K9+mix*(Vo?J5(W1:U8.strength(W1);Kq[i-1]=i;}cash[0]=.5;Za g=1.e6;Zc Wt=Zt(N),Xv=Zt(N)Ug r=0;r<tries;r Hz i=1+Zt(H1),a=Pl Xc num=Yz J1[a],14)Zq!num Xt u=X6[a][Zt(num)]Xc j=Kl Zq!j||abs(j-i)<n/6||abs(j-i)>capRange*N Ue b=cash[i]+cash[j]+(Ch[a]+Tb[u]-sv(a,u)*Yg+Kv(a,u))/K9;if(b<g)Wt=i,Xv=j,g=b;}C4[0]=Wt;C4[1]=Xv;Za fuzz=wobble*(.5+Qd)Vp w=wide*Yz N,Xk n,Zc(n*(1+Qd))))Ug i=1;i<N;++i Yb d=N;Y9<Yv;j++)d=Yz d,abs(i-C4[j]))Vp z=(d*Yv-.42*n)/w;Za near=z;Kh[i]=near+breadth*cash[i]-fuzz*Bn[Va Vq];brk[i-1]=0;}J2(Kq,Kq+n-1,Kq+H1,[&]Y2{Zd Kh[a]<Kh[b];});Yk<n-1;k Hz i=Kq[k];X2=Yz i,X2);Xg=Xk i,Xg);brk[i-1]=1;}X2=C9,X2-1);Xg=Yz N,Xg+1)Zq X2<n/6)X2=Pb(N-Xg<n/6)Xg=N;Zd{X2,Xg}Wo Ha=0,tab[H]={},loc[H],own Z5,Q9[M],Ul;Zo Wh[M]Vp Xo[M][M],share[M],Q3[M],Wj,K9;ll po[M],pp[M]Xc pi[M];Job J6[M];Ed Cz[W*(K+8)];Line X0[W],after[W];Back route[M][W];Band(){RNG gen(212733)Zj Z4&x:Wh)x=gen.Yq();}Za w Y2 Zh{Zi e=B8;Zd(e&Xm*Wj-(e Jj*Kp;}Yu prepare(B5,Zc l,Zc r,Ys Tz){K9=Up;Wj=Yg*Kg;Zc m=0;Wb(own,N,-1)Ug i=l;i<r;Yb j=T2;Y4 j<r&&!brk[j-1])++j;Job&z=J6[m++];z.at=i;z.to=j;i=j;}Ul=m;if(Tz)Tf(J6,J6+m);po[0]=pp[0]=pi[0]=0;Ya<m;i++H9&z=J6[i]Xc a=z.at,b=z.to;Zc low=0,K8=N;Wn Jd=Xu;own[u]=i;low=Xk low,Ka-k+a);K8=Yz K8,Qj-k+a);}z.Wq=b-a;z.early=Tz?r-K8-z.Wq:low-l;z.late=Tz?r-low-z.Wq:K8-l;z.o=Uo;z.p=Uv Zq Tz)Qh(z.o,z.p);z.Q6=Z3[Tz?b-1:a];z.X1=Z3[Tz?a:b-1];po[T2]=po[i]+z.o;pp[T2]=pp[i]+z.p;pi[T2]=pi[i]+z.Wq;Q9[i]=i;}sort(Q9,Q9+m,Lw){Zd J6[i].late<J6[j].late;});Ya<m;i++)J6[Q9[i]].Z1=i;Zc Vx=l?Z3[l-1]:N,Yq=r<N?Z3[r]:N;J6[m].X1=Tz?Yq:Vx;J6[m].Q6=Tz?Vx:Yq;Z4 arc=[&]Y2{Zd Tz?w(b,a):w(W1;};Xa<=m;a++Jd=J6[a].X1,b=a==m?0:a+1,v=J6[b].Q6;Za z=arc(Kb;Q3[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(Tz?Tb[u]-Ch[v]:Ch[u]-Tb[v]))+alpha0*(Tz?Tb[u]:Ch[u]));}Ya<=m;i++){Job&d=J6[i];d.pref={};d.Qf=
{}Zq i<m)Y0=d.at;k<d.to;k Hz v=Xu;Zb a:(Tz?Ba[v]:Qf[v])H8 own[a]>=0&&own[a]!=i)d.Qf.mark(own[a]);}Za Qg[K]Xc nn=0,ind[K]Xc k=i==m?0:T2;Y9<=m;j++Qi Vn=arc(d.X1,J6[j].Q6)-Q3[j]+share[j?j-1:m]-share[i];Xo[W4=Vn/K9;if(Vo&&j!=m&&j!=i&&j!=k Qi ns=Tz?J5(J6[j].Q6,d.X1):J5(d.X1,J6[j].Q6)Zq ns>0.01)Vn+=0.12*K9*ns;Vh j==m||j==i||j==k Ue z=Vn-disp*K9*(.014*abs(pi[k]-pi[j])+.2*Yz 4,Xk{0,J6[j].early-pi[k],pi[k]-J6[j].late}))Hy nn==degree&&Qg[nn-1]>=z Xt t=Yz nn,degree-1);Y4 t&&Qg[Pk<z)Qg[t]=Qg[Pk,ind[t]=ind[Pk,--t;Qg[t]=z;ind[t]=j;nn=Yz nn+1,degree);}Y9<nn;j++)d.pref.mark(ind[j]);}}Yu scan(Zk,X8,Zc l,Zc r,Ys Tz,Za Th){prepare(s,Vb,l,r,Tz)Xc m=Ul;Line*x=X0,*y=after;x[0]={Y7(m),Y7(m),0,m,0,0}Xc n=1,Zz=-1,ix=Tp K8=1.e-12,low=-1.;Zc owner=0,id0=-1;Za ev=fee*K9*(.4+1.2*Qd),eta=noise*K9*1.7*Qd Vp inv=W8*Xy/K9;ev/=K9;eta/=K9;Ya<4096;i++)noise0[i]=eta*Bn[Va Vq];Yk<m&&n;k++Pr Zc num=0;Ha++Xc C5[256]={}Vp floor=low-margin;Kj suffix={~Y7(k+1).a&Y7(m).a,~Y7(k+1).b&Y7(m).b};Y9<n;j++H9&t=x[j];Kj a=t.rem;Zc w=Q9[t.due.Wt()],expires=J6[w].late,at=t.tm;if(expires<at Xt v=t.X1;Kj heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Xc gaps=heads.Yv();Kj Kr=(heads|J6[v].pref)&a;Zc Bi=heads.Wt(Hy Bi+1<m&&a.has(Bi+1))Kr.mark(Bi+1)Zq expires==at)Kr={},Kr.mark(w);Y4 Kr Yb i=Kr.pop();Z4&z=J6[i]Zq z.early>at||z.late<at||(i!=w&&expires<at+z.Wq)||(z.Qf&a)Xt g=gaps+Zc(i&&a.has(i-1))+Zc(a.has(T2))-Pd(g>cap)Zf ll C=Pb(i!=Bi){Kj b=a&Y7(i);Y4 b Jd=b.Wt()Xc e;if(u<64){U64 Qz=(~b.a)&(Hg<<u)Zq Qz){e=Xn(Qz);b.a&=(Hg<<e)Lr{e=64;b.a=0;}}Y5{U64 Qz=(~b.b)&(Hg<<(u-64));e=64+Xn(Qz);b.b&=(Hg<<(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Za d=t.Xo+Xo[v][i]-C*inv;Kj tail=a;tail.del(i)Zq tail.a==suffix.a&&tail.b==suffix.b Qi Xb=d+Xo[i][W0 Zq Xb>K8)K8=Xb,Zz=k,owner=j,id0=i;}Zo h=t.hash^Wh[i]Xc b=(h+Wh[i]*13585u)H0;Za fit=d-ev*g+noise0[Va&4095]Zq fit<floor&&n>Yy/2&&h!=0 Xt e;if(tab[b]==Ha&&Cz[loc[b]].code==h&&Cz[loc[b]].J6==i){e=loc[b]Zq d<=Cz[e].raw)Zf C5[cutbin[e]]--Lr tab[b]=Ha,loc[b]=e=num++Xc bin=84+Zc(V7(fit-low)*bins,-84.,171.));C5[bin]++;cutbin[e]=bin;Cz[e]={d,fit,h,j,(J3)i};}}Zc cap=Yy,Hb=255;Y4 Hb>0&&cap>C5[Hb])cap-=C5[Hb--]Zq num>=Yy)low+=(Hb-84)/bins;Y5 low=Xk-2.5,low-.2);n=0;Xa<num&&n<Yy;a Hz b=cutbin[a]Zq b<Hb||(b==Hb&&--cap<0)Xt j=n++;Z4&c=Cz[a]Xc i=c.J6;Z4&z=J6[i];Z4&t=y[j];t=x[c.src];route[k][j]={(J3)c.src,(J3)i};t.Xo=c.raw;t.rem.del(i);t.due.del(z.Z1);t.tm+=z.Wq;t.X1=i;t.hash=c.code;}Qh(x,y);Vh Zz>=0 Yb ids[M];ids[Zz]=id0;ix=owner;Y0=Zz-1;k>=0;k--H9 z=route[k][ix];ids[k]=z.J6;ix=z.father;}Z4 p=Z3;Zc a=Tz?r-pi[Zz+1]:l;Yk<=Zz;k++H9&z=J6[ids[Tz?Zz-k:k]]Ug j=z.at;j<z.to;j++)p[a++]=Z3[j];Vh!X4(p))Zd;if(Uw>B)W8=Yz 32.,W8*1.35);Y5{W8=Xk 1.,W8*.91)Zq scoreF(p)>s.F()+1.e-12)s.Wu p),Yj}}}Yu apply(Zk,X8,Za Th){Y4 Zv<Th H9[l,r]=select(s,Vb)Xc a=r-l;scan(s,Vb,l,l+a,Zt(2),Th);}}};Yd polish(Zk,Ln){Z7>firstSucc(N),lastPred(N);Ys Hc=Hf Y4 Hc&&Zv<Z1){Hc=Zr Xa<N&&Zv<Z1;a++)Zb Wq=1;Wq<=4;Wq++)Zb dir=0;dir<2;dir++)Zb d=1;d<N;d++){V9 m;Xw=Pb(dir==0){Tu=a+Wq;V0=Qu+d-1 Lr{Qu=a;V0=a+Wq-1;V1=a-d;Vh V1<0||V0>=N||Qu>V0)Xj Wp Zq Uc,1)>We&&Q4(W2){Vr;Hc=Hf}Vh Pf)Xj U2 Yb fs=N,lp=-1;Vm[Us]])fs=Yz fs,Vz)Ug u:Qf[Us]])lp=Xk lp,Kl);firstSucc[i]=fs;lastPred[i]=lp;}Xa+2<N&&Zv<Z1;++a Yb x=Z3[a],cMax=Yz{H1,hi[x],firstSucc[a]-1})Ug c=a+2;c<=cMax;++c Yb y=Z3[c]Zq lo[y]>a||lastPred[c]>=a)Zf V9 m{};Xw=1;Tu=-1;V0=c;deltaSwap(W2 Zq Uc,1)>We&&Ta(W2){Vr;Hc=Hf Xj}}}}Yj}Yd Qk(Zp&W9,Qt&Wf){Zp Qa;Qa.Wu Wf);Ys improves=W9.Xb>B?Qa.Xb<W9
.Xb:Qa.Xb<=B&&Qa.F()>W9.F()+We;if(improves&&X4(Wf)){W9=Lq(Qa);Yr(W9);}Cj mergeChains(Zk,X8,Zc X2,Zc Xg,Za Hd){Yp Chain{Z7>jobs,required;Zg<ll>U9{0};}Um[2];Z7>color(N,-1),Qg(N,0)Xc X3=0;Ua run=1+Zt(6);Y0=X2;k<Xg;Yb Th=Yz Xg,k+1+Zt(run))Zj;k<Th;++k C7=Xu;Chain&c=Um[X3];color[v]=X3;c Qc.Ku;Qg[v]=Zc(c Qc Yl);c.U9.Zm c.U9.Hh+Jh);}X3^=1;Vh Tv.Xr)Zd;Zb d=0;d<2;++d)Zb v:Um[d]Qc Yb Bu=0;Vs)if(color[u]==1-d)Bu=Xk Bu,Qg[u]);Um[d].required.Zm Bu);}Ua n0=Um[0]Qc Yl,n1=Tv Yl,Tl=2*(n1+1);Vk Xl=-1e100;B2>dp((n0+1)*Tl,Xl);Zg<Zo char>Qs(dp Yl,0);Ua Vx=Uh(X2-1),after=Uh(Xg);Vk gainWeight=Qn+s.G);Z4 arc=Xx u,W3 gainWeight*sv(Kb Uu(Kb;};dp[0]=dp[1]=0;Ya<=n0;++i)Y9<=n1;++j Yb Wa=i*Tl+2*j,k=X2+i+j;if(dp[Wa]==Xl&&dp[Wa+1]==Xl Xt prev0=i?Um[0]Qc[i-1]:Vx,prev1=j?Tv[j-1]:Vx;ll Cf=L0+Yn[X2]+Um[0].U9[i]+Um[1].U9[j]Ug d=0;d<2;++d Yb h=d?j:i,other=d?i:j;Zh Chain&c=Um[d]Zq h==Zc(c Qc Yl)||c.required[h]>other Xt v=c Qc[h]Zq k<V5||k>Vv Ue f0=dp[Wa]+arc(prev0,v),f1=dp[Wa+1]+arc(prev1,v)Xc dest=d?Wa+3:Wa+Tl;dp[Lp=Xk f0,f1)-Hd*Za(Cf*Ub)/B;Qs[Lp=f1>f0;}}Zc i=n0,j=n1,off=i*Tl+2*j;Zc d=dp[off+1]+arc(Tv.Hh,after)>dp[off]+arc(Um[0]Qc.Hh,after);Z7>p=Z3;Y0=Xg-1;k>=X2;--k Yb Q7=Qs[i*Tl+2*j+d];Hl=d?Tv[--j]:Um[0]Qc[--i];d=Q7;}Qk(s,p);Cj He(Zk,X8,Zc Yy,Zc maxRun,Za Hd,Ln){Yp Unit{Zc Bv,end,Bw,latest;ll U9,Z2;};Zg<Unit>Ul;Z7>owner(N);Xa<N;Yb b=Yz N,a+1+Zt(maxRun));Unit u{a,b,0,N,Uo,Uv}Ug h=a;h<b;++h C7=Z3[h];owner[v]=Ul Yl;u.Bw=Xk u.Bw,V5-(h-a));u.latest=Yz u.latest,Vv-(h-a));}Ul.Zm u);a=b;}Ua n=Ul Yl;Yy=Yz Yy,n);Ua masks=1<<(Yy-1),Jq=2*Yy,Ws=masks*Jq;Vk Xl=-1e100;Z7>needed(n*Yy,0)Ug X0=0;X0<n;++X0)Zb t=0;t<Yy&&X0+t<n;++t){Zh Unit&u=Ul[X0+t]Ug h=u.Bv;h<u.end;++h)Zb p:Qf[Z3[h]]Yb idx=owner[p]Zq idx>=X0&&idx!=X0+t)needed[X0*Yy+t]|=1<<(idx-X0);}}Vk Wj=Qn+s.G);B2>link(n*(4*Yy+1));Xa<n;++a)Zb b=C9,a-2*Yy);b<Yz n,a+2*Yy+1);++b Yb x=Z3[Ul[a].end-1],y=Z3[Ul[b].Bv];link[a*(4*Yy+1)+2*Yy+b-a]=Wj*sv(x,y)Uu(x,y);}B2>dp(Ws,Xl),Yq(Ws);Zg<Zo J3>back((n+1)*Ws);Z7>Yv(masks),advance(1<<Yy)Ug m=1;m<masks;++m)Yv[m]=Yv[m>>1]+(m&1)Ug m=1;m<(1<<Yy);++m)advance[m]=(m&1)?1+advance[m>>1]:0;dp[Yy-1]T3 Ja=0;Ja<n;++Ja Y6(Ja&7)H7&&Pf)Zd;fill(Yq.Ym,Yq.Ql,Xl)Ug m=0;m<masks;++m Yb X0=Ja-Yv[m]Zq X0<0||X0>=n Xt Jb=m<<Pd(n-X0<Yy&&(Jb>>(n-X0))Xt Qp=Ul[X0].Bv;ll Cf=L0+Yn[Qp]Ug Qz=Jb;Qz;Qz&=Qz-1){Zh Z4&u=Ul[X0+Ur(Qz)];Qp+=u.end-u.Bv;Cf+=u.U9 Wo Js=((1<<Yz Yy,n-X0))-1)&~Jb Zj;Js;Js&=Js-1 Yb t=Ur(Js),b=X0+t Zq(needed[X0*Yy+t]&~Jb)||Qp<Ul[b].Bw||Qp>Ul[b].latest Xt combined=Jb|(1<<t),Q8=advance[combined],dest=(combined>>(Q8+1))*Jq+Yy+t-Q8;Za Zz=Xl;Zc Q3 T3 z=0;z<Jq;++z Qi Kh=dp[m*Jq+z]Zq Kh==Xl Xt a=X0+z-Yy;if(a>=0)Kh+=link[a*(4*Yy+1)+2*Yy+b-a]Zq Kh>Zz){Zz=Kh;Q3=m*Jq+z;}Vh Zz==Xl)Zf Zz-=Hd*Za(Cf*Ul[b].Z2)/B;if(Zz>Yq[Lp){Yq[Lp=Zz;back[(Ja+1)*Ws+Lp=Q3;}}}dp.Qh(Yq)Wo z=max_element(dp.Ym,dp.Ym+Jq)-dp.Ym Zq dp[z]==Xl)Zd;Z7>p(N)Xc end=N;Zb Ja=n;Ja>0;--Ja Yb X0=Ja-Yv[z/Jq],idx=X0+z%Jq-Yy;Zh Z4&u=Ul[idx];end-=u.end-u.Bv;Bj(Lt+u.Bv,Lt+u.end,p.Ym+end);z=back[Ja*Ws+z];}Qk(s,p);Cj exactBudget(Zk Y6 N>18||La<=B)Zd;Ua Br=1<<N;Zg<ll>Cf(Br,L0),Zz(Br,B+1);Zg<Zo char>Qs(Br);Z7>Bu(N,0);Ww)Zb p:Qf[v])Bu[v]|=1<<p;Zz[0]T3 Vt=0;Vt<Br;++Vt Y6 Vt)Cf[Vt]=Cf[Vt&(Vt-1)]+O[Ur(Vt)]Zq Zz[Vt]>B Xt Qp=C6(Vt)Ug X2=(Br-1)^Vt;X2;X2&=X2-1 C7=Ur(X2)Zq(Bu[v]&~Vt)||Qp<V5||Qp>Vv)Zf ll Xb=Zz[Vt]+Cf[Vt]*Ub+Jh*POUT[v]Xc dest=Vt|(1<<v)Zq Xb<Zz[Lp){Zz[Lp=Xb;Qs[Lp=v;}}Vh Zz.Hh<=B){Z7>p(N)Xc Vt=Br-1;Y0=H1;k>=0;--k){Hl=Qs[Vt];Vt^=1<<Hl;}s.Wu p);Yj}}Jc smallSearch(Zk,Ln){Z7>Wf(N)
,Bu(N);Ww)Vs)Bu[v]|=1<<u;Zo visits=0;Ys stopped=Zr Z4 dfs=[&](Z4&&self,C8,Zc Vt,ll Cf,ll Xb,Za g,Za e)->Yu{if((++visits&4095)H7&&Pf)stopped=Hf if(stopped||Xb>B)Zd;if(k==N Qi f=logq(g)-Za(Xb)/B-0.002*e;if(f>U4){s.Wu Wf);Yj}Zd;}Ww H8!(Vt&(1<<v))&&Vv<k)Zd;Ww Y6(Vt&(1<<v))||(Bu[v]&~Vt)||V5>k Xt X1=k?Wf[Pj:-1;Wf[k]=v;self(self,k+1,Vt|(1<<v),Cf+Jh,Xb+Ub*Cf+POUT[v]*Jh,g+sv(Ph,e+rv(Ph);}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;Cj exactWindowDP(Zk,Ln Y6 Pf)Zd;Zg<Z7>>C(N+1);Zg<ll>forcedO(N+1,L0)Xc maxC=0;Yk<=Hm){Ww Y6 Vv<k)forcedO[k]+=Jh;Vl V5<k&&Vv>=k)C[k].Ku;}maxC=Xk maxC,Wm C[k]Yl)Zq maxC>20)Zd;}Zg<Z7>>bitOf(N+1,Z7>(N,-1));Yk<=Hm)Ud<Wm C[k]Yl;++b)Ho[C[k][b]]=b;Z4 solveLinear=[&]Ck Wj,Za Z2)->Z7>{Yp St{Zi Vt;X5 X1;Za Kh;Zc Qs;};Zg<Zg<pair<X5,X5>>>K7(N+1);Zg<Zg<St>>lay(2);lay[0].Zm{0u,-1,Bc,-1});V4 HSIZE=1<<20,MAX_ST=24000;Zg<Zu>hkey(HSIZE,Hg);Z7>hval(HSIZE,-1),Tm;Tm.reserve(16384);Yk<Hm Y6(k&7)H7&&Pf)Zd{}Xc Bx=0,Jt=-1;Z7>elig;Ww)if(V5<=k&&Vv>=k){elig.Ku Zq Vv==k Y6 Ho[v]>=0)Bx|=1<<Ho[v];Y5 Jt=v;}}Zc szK=Wm C[k]Yl,nextBit[22];Ud<szK;++b)nextBit[b]=bitOf[W0[C[k][b]];Yp EI{Zc v,ob,nb;Zi preq;};Zg<EI>einf;Zb v:elig){Ys blk=Zr Zi preq=0;Vs Y6 Qj<k Xt bu=Ho[u]Zq bu>=0)preq|=1u<<bu;Y5{blk=Hf Xj}Vh!blk)einf.Zm{v,Ho[v],bitOf[W0[v],preq});}Z4&curL=lay[k&1];Z4&Ju=lay[!(k&1)];Ju.clear()Ug Qp:Tm){hkey[Qp]=Hg;hval[Qp]=-1;}Tm.clear()Ug si=0;si<Wm curL Yl;++si){Zh St&st=curL[si];Zi missM=Kt Bx&~st.Vt;Zc nMiss=C6(missM)+(Jt>=0?1:0)Zq nMiss>1)Zf ll Cf=forcedO[k];Zi mm=st.Vt,proj=0;Y4 mm Yb b=Ur(mm);mm&=mm-1;Cf+=O[C[k][b]]Xc nb=nextBit[b]Zq nb>=0)proj|=1u<<nb;}for(Zh Z4&ei:einf C7=ei.v;if(ei.ob>=0&&((st.Vt>>ei.ob)&1u)Ts nMiss==1 Y6 Jt>=0 Y6 v!=Jt)Zf}Vl ei.ob<0||!((missM>>ei.ob)&1u))Zf Vh(ei.preq&~st.Vt)!=0)Zf Zi nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Vp lk=st.X1>=0?(Wj*sv(st.Ph Uu(st.Ph):Bc;Za nv=st.Kh+lk-Z2*Za(Cf*Ub+Jh*POUT[v])*Xy;Zu Wh=((Zu)nm<<10)|(Zu)(v+1)Xc h=Jf Wh*0x9e3779b97f4a7c15ULL)>>(64-20));Y4 hkey[h]!=Hg&&hkey[h]!=Wh)h=(h+1)&(HSIZE-1)Zq hkey[h]==Hg){hkey[h]=Wh;hval[h]=Wm Ju Yl;Tm.Zm h);Ju.Zm{nm,(X5)v,nv,si})Lr{Zc ix=hval[h]Zq nv>Ju[ix].Kh){Ju[ix].Kh=nv;Ju[ix].Qs=si;}}}Vh Ju.Xr)Zd{}Zq Ju Yl>MAX_ST){J2(Ju.Ym,Ju.Ym+MAX_ST,Ju.Ql,[](Zh St&a,Zh St&b){Zd a.Kh>b.Kh;});Ju.U3(MAX_ST);}K7[W0.reserve(Ju Yl)Zj Z4&v:Ju)K7[W0.emplace_back(v.X1,v.Qs);}Z4&fin=lay[N&1]Zq fin.Xr)Zd{}Xc bi T3 i=1;i<Wm fin Yl;++i)if(fin[i].Kh>fin[bi].Kh)bi=i;Z7>ord(N)Xc ci=bi;Y0=N;k>=1;--k){ord[Pj=K7[k][ci].Wt;ci=K7[k][ci].Xv;}Zd ord;}Vp Z2=Uj;Zb it=0;it<5&&Zv<Z1;++it Qi Wj=Qn+(U1?s.G:K3.G));Z4 p=solveLinear(Wj,Z2)Zq p.Xr)Xj ll c=Uw Vp prevBest=U4;Qk(s,p)Zq c>B)Z2=Yz 1e6,Z2*2.5+0.5);Vl Z2>Uj)Z2=Xk Uj,0.5*(Uj+Z2));Vl it>=1&&fabs(U4-prevBest)<We)Xj}}Zc main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Vk TL=atof(envs("ROUTE_TL","4.75"));RNG Vb(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);readAll();N Pg;L0=Xs;B=Xs;Qv.U3(N);O.U3(N);L3.U3(N);POUT.U3(N);Bb=0;Vy){Qv[i]=readReal();O[i]=Xs;L3[i]=Xs;POUT[i]=Xs;Bb+=Qv[i];Cw+=L3[i]*L0+O[i]*POUT[i];}SR.assign(Zx)N*N,0)Pw]=Yz B1,100000u)Pw]|=Yz B1,1000u)<<17;Zc M Pg;Ba.Wx,{});Qf.Wx,{})Ug e=0;e<M;e++Jd Pg-1,v Pg-1;Ba[u].Ku;Qf[v].Zm u);}lo.U3(N);hi.U3(N);Vy){lo[i]Pg-1;hi[i]Pg-1;}U=Bb+100.0*(H1);Xy=Uj/Ck)B;Pa;Vy)Cc}Vp maxRowS=0 Kx Qi m=0;Ud<N;b++)m=Xk m,sv(W1);maxRowS+=m;}L9=Xk Uj,Bb+0.7*maxRowS);toll=.15;slotPrices();K2(Uj/L9);Uy;Co>Q1;Z7>edf=Ks[](Zc,W3 Vw(v);}Hy edf.Xr||!X4(edf)){V2 none(N,0);edf.clear
();edfFrom(none,0,&edf);}Pi"edf",edf}Hy N>1)Pi"sidney",Q0(sidneyOrder(Yz TL*0.14,Zv+0.55)))}Hy N>1)Pi"nn",Ks[](Zc X1,W3 X1<0?1e-9*Vw(v):wEdge(Ph;})})Vp Qr=Pb(N>1&&N<=600)Pi"cc",Q0(cycleCoverPath(Qr))}Hy N>10)jointSeeds(Q1,Vb,TL*0.13);Zp Ji;Ys have=Zr Za bestSeedF=-Z8;ll Wc=numeric_limits<ll>::Xk)Zj Z4&[name,p]:Q1 Y6!X4(p))Zf ll c=Uw Vp f=scoreF(p);Ys better=!have||(c<=B&&(Wc>B||f>bestSeedF))||(c>B&&Wc>B&&c<Wc)Zq better){Ji.Wu p);have=Hf bestSeedF=f;Wc=c;}Vh!have Y6!X4(edf))Zd 1;Ji.Wu edf);}Yr(Ji);Ys exact=N<=10&&smallSearch(Ji,TL*0.8)Zq N>=2&&!exact){exactBudget(Ji);exactWindowDP(Ji,Yz TL*0.25,Zv+0.45)Hy Ji.Xb>B){He(Ji,Vb,7,1,1e10,TL*0.2)Ug Jl=0;Jl<8&&Ji.Xb>B&&Zv<TL*0.18;++Jl)mergeChains(Ji,Vb,0,N,1e6)Ug restart=0;Ji.Xb>B&&Zv<TL*0.96;++restart){Zp Tn=Ji;if(restart%3==1){Zh Z4&p=Q1[Zt(Q1 Yl)].Xv;if(X4(p))Tn.Wu p);}budgetPhase(Tn,Vb,Yz TL*0.96,Zv+TL*0.065)Hy Tn.Xb<Ji.Xb)Ji=Lq(Tn)Zq Ji.Xb>B)He(Ji,Vb,7,1+Zt(5),1e10,TL*0.96);}}Yr(Ji);{Zc mobility=0;U2)mobility+=hi[i]-lo[i]Vp cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;anneal(Ji,Vb,TL*(N<50?.962:cutoff),.7);Ji=U1?Ji:K3;if(N>=50&&!U1 Qi tm=Zv Zq Hj)Cp.945,tm+TL*0.05));buildNetEdges()Vp preBF=U4;Ze Band w;w.apply(Ji,Vb,TL*.98)Zq Hj&&U4>preBF+We&&Zv<TL*.990){Ji=K3;Cp.992,Zv+TL*0.015),C9,Hj-960));}}}Zp s=U1?Ji:K3;polish(s,TL*0.994)Zq!U1&&Zv<TL){s=K3;polish(s,TL);}}Qt&out=U1?Ji.p:K3.p;string buf Qe){buf+=to_string(out[Bd?H1-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;}
