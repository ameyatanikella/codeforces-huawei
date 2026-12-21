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
#define Zo State
#define Zp false;
#define Zq ;if(
#define Zr unsigned
#define Zs shortlist
#define Zt rng.range
#define Zu uint64_t
#define Zv elapsed()
#define Zw pressure
#define Zx (size_t
#define Zy range
#define Zz size_t
#define Z0 best
#define Z1 deadline
#define Z2 price
#define Z3 s.p
#define Z4 auto
#define Z5 s.pos
#define Z6 Ze inline
#define Z7 Zg<Zc
#define Z8 Zb i=0;i
#define Z9 numeric_limits<Za>::infinity()
#define Ya Zb v=0;v<N;
#define Yb ){Zc
#define Yc Zd Zp
#define Yd Ze void
#define Ye Zb u=0;u<N;u++)
#define Yf Zb u=0;u<N;u++
#define Yg [505]
#define Yh s.invQG
#define Yi Zk,Zh Move&m
#define Yj offerBest(s);
#define Yk Zb k=0;k
#define Yl .size()
#define Ym begin()
#define Yn s.PO
#define Yo Zb u=0;u<N;
#define Yp offerBest
#define Yq bool
#define Yr Zd true;
#define Ys struct
#define Yt next
#define Yu void
#define Yv count
#define Yw Zh Zk
#define Yx s.PP
#define Yy width
#define Yz ;Zb
#define Y0 Zb k
#define Y1 min(
#define Y2 precedenceBlock(s
#define Y3 (Zc a,Zc b)
#define Y4 recent
#define Y5 while(
#define Y6 else
#define Y7 ){if(
#define Y8 prefix
#define Y9 sizeof(Zc)
#define Xa cost
#define Xb ;Zc
#define Xc weight
#define Xd distance
#define Xe IN[IP]>='0'&&IN[IP]<='9')
#define Xf right
#define Xg Zb j=0;j
#define Xh Yb a=m.a,b=m.b,c
#define Xi break;
#define Xj max(
#define Xk impossible
#define Xl 524287)
#define Xm __builtin_ctzll
#define Xn value
#define Xo diff
#define Xp fraction
#define Xq mainPass
#define Xr empty()
#define Xs readInt()
#define Xt )Zf Zc
#define Xu second
#define Xv m.type
#define Xw Z3[k]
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
#define Va rng.Yt()
#define Vb rng
#define Vc frac
#define Vd iters
#define Ve 131071)
#define Vf }if(
#define Vg scale
#define Vh Ze Za
#define Vi Ze Zc
#define Vj Zh Za
#define Vk Y6 if(
#define Vl delta
#define Vm netEdgeTotal
#define Vn ;Za
#define Vo &65535
#define Vp applyMove(s,m)
#define Vq mask
#define Vr >>17)
#define Vs hi[v]
#define Vt smithRatio
#define Vu before
#define Vv Z8<N;i++
#define Vw Z5[v]
#define Vx clamp(
#define Vy Zg<char>
#define Vz coalFwd
#define V0 constexpr Zc
#define V1 m.c
#define V2 lo[v]
#define V3 x=Z3[a],y=Z3
#define V4 m.a
#define V5 Ya v++)if
#define V6 Yz a=0;a<N;
#define V7 pred
#define V8 Move
#define V9 Zh Zc
#define Ua PIN[v]
#define Ub a=0;a
#define Uc deltaF(s,m
#define Ud (IN[IP++]-'0')
#define Ue )Zf Za
#define Uf s.at
#define Ug dGi;s.Ei+=m.dEi;s.syncGE(
#define Uh 1.0
#define Ui coalBwd
#define Uj units
#define Uk chain
#define Ul Za Z2,Za Zw
#define Um Yn[b]-Yn[a]
#define Un .001+38*Y1.01,Yh)
#define Uo __builtin_ctz
#define Up Z3[i
#define Uq prepareIncoming()
#define Ur -0.002*rv
#define Us Yx[b]-Yx[a]
#define Ut fullCost(p)
#define Uu invT
#define Uv accepted
#define Uw makeCandidates()
#define Ux r.Zy
#define Uy IN[IP]==
#define Uz BEST.p.Xr
#define U0 v:succ[u]
#define U1 Z8<N;++i
#define U2 resize
#define U3 BADN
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
#define Wg key
#define Wh carry
#define Wi slope
#define Wj feasibleSamples
#define Wk Z6 Yq
#define Wl (Zc)
#define Wm Y0=a;k<b;k++
#define Wn ;}Zc
#define Wo deltaBlock(s,m)
#define Wp len
#define Wq depth
#define Wr cells
#define Ws first
#define Wt center
#define Wu init(
#define Wv >>32)
#define Ww Ya++v
#define Wx assign(N
#define Wy Zn::Xd
#define Wz win.X9
#define W0 k+1]
#define W1 a,b)
#define W2 s,m)
#define W3 Zc v){Zd
#define W4 i][j]
#define W5 Xa+=m.dC;s.Gi+=m.Ug)
#define W6 rebuild
#define W7 prevDepth
#define W8 costPrice
#define W9 incumbent
#define Qa candidate
#define Qb 1ULL<<
#define Qc .jobs
#define Qd Vb.uni()
#define Qe ;Yk<N;k++
#define Qf rank
#define Qg swap
#define Qh ){Za
#define Qi hi[u]
#define Qj considerRoute
#define Qk end()
#define Ql Y4.Yv
#define Qm Uh/Xj Uh,Qsum
#define Qn memcpy
#define Qo pos
#define Qp row
#define Qq coverBound
#define Qr parent
#define Qs Zh Z7>
#define Qt ;memmove(p
#define Qu v=Y4.Yt[u]
#define Qw =0;Zb
#define Qx Zb u:V7[v]
#define Qy bits
#define Qz repairToward
#define Q0 seeds
#define Q1 alpha
#define Q2 prior
#define Q3 feasibleMove
#define Q4 altered
#define Q5 from
#define Q6 prev
#define Q7 strength
#define Q8 shift
#define Q9 dueOrder
#define Ja layer
#define Jb selected
#define Jc Ze Yq
#define Jd Yb u
#define Je m.dGi
#define Jf Zc((
#define Jg m.dEi
#define Jh m.b
#define Ji O[v]
#define Jj cur
#define Jk >>19)
#define Jl alternatives(s);Uw;initQ(Zs);Uq
#define Jm pass
#define Jn gap
#define Jo edgeScale
#define Jp coin
#define Jq span
#define Jr nextMerge
#define Js available
#define Jt mustFresh
#define Ju nxtL
#define Jv Z3.data()
#define Jw s,Vb,m
#define Jx refreshValues(s);refreshBad(s)
#define Jy v=0;Y5 Xe v=v*10
#define Jz x=Z3[p1],y=Z3[p2
#define J0 Yi Xh=m.j,d=V1+1
#define J1 PREFN
#define J2 nth_element
#define J3 short
#define J4 netEdgeFreq
#define J5 netStrength
#define J6 job
#define J7 Ze Z7
#define J8 Zh Yi
#define J9 Zh{Zd
#define Ka lo[u]
#define Kb u,v)
#define Kc r.Yt()
#define Kd Zj Zz i=0;i
#define Ke cutoff=Xj 0.,ans.Wg-noise)-Wt
#define Kf ;Zh Zi M=0x1FFFFu;Je=Jf n1&M)
#define Kg 56&15)<activeP&&na)u=active[(
#define Kh .001
#define Ki val
#define Kj Mask
#define Kk true;
#define Kl m.dC
#define Km Z5[u]
#define Kn y==x||y==x+1)Yc
#define Ko Y3{Zd(a<0||b<0)
#define Kp changed
#define Kq .000002
#define Kr ranking
#define Ks choices
#define Kt scheduleBy(
#define Ku (Zi)
#define Kv Zm v)
#define Kw .002*rv
#define Kx Zk,Zn&w
#define Ky succ
#define Kz flow
#define K0 remCount
#define K1 lambda
#define K2 precedenceSwap
#define K3 edgePrices
#define K4 BEST
#define K5 credit
#define K6 gain
#define K7 trace
#define K8 high
#define K9 pivotRng
#define Ha unit
#define Hb generation
#define Hc minbin
#define Hd improved
#define He costWeight
#define Hf frontierSearch
#define Hg ++Yb
#define Hh ~0ULL
#define Hi back()
#define Hj template<class
#define Hk net.n
#define Hl Xq&&Zs
#define Hm p[k]
#define Hn N;++k
#define Ho crossed[u]
#define Hp bitOf[k]
#define Hq pair<Zc,Zc
#define Hr b=0;b
#define Hs temp+(b-a)
#define Ht Yb p1=V4,p2=V1
#define Hu V8 m Zq!propose(Jw)Ue d=Uc
#define Hv Za)Gi*0.001;E=(Za)Ei*0.001
#define Hw ;Jg=Jf n1 Vr+(n2 Vr+(n3 Vr
#define Hx Jg+=Jf t Vr+(z Vr)-Jf l Vr
#define Hy Wh>=0?Wh:coins[Va&4095]/Uu
#define Hz win
#define H0 )Zq
#define H1 >>16
#define H2 N-1
#define H3 [i])
#define H4 (branch?Xu:Z0)
#define H5 seen
#define H6 soft
#define H7 0;Za
#define H8 ){Z4
#define H9 s.Xa
#define La ]Zq v<0)Yc
#define Lb Yw,RNG&r,V8&m
#define Lc ;Zi e=Zl[x][y]
#define Ld J8 Xh=V1,lenA=b-a,lenB=c
#define Le j Hg w=Xj 0,Xj LOK[j]-sh
#define Lf ANC_W
#define Lg indeg
#define Lh place
#define Li fresh
#define Lj merit
#define Lk extension
#define Ll chainStep
#define Lm ==0
#define Ln Z6 Za
#define Lo Za Z1
#define Lp Yc Zc
#define Lq dest]
#define Lr )if(
#define Ls std::move
#define Lt ;}Y6
#define Lu refresh(s
#define Lv Z3.Ym
#define Lw Z2,Zw
#define Lx tableQ[u]
#define Ly Xx i,Zc j
#define Lz Zc(PIN H3,X5(lo H3,X5(hi H3
#define L1 -Jf o1 Vr+(o2 Vr+(o3 Vr
#define L2 Zq t>Z1)Xi Za Vc=(t-Xz)
#define L3 fullGEi(Z3,s.Gi,s.Ei);s
#define L4 PIN
#define L5 ANC_BS
#define L6 DESC_BS
#define L7 placed
#define L8 listSchedule
#define L9 QG_EST
#define Ta feasibleSwap
#define Tb bid
#define Tc gammaX
#define Td old
#define Te update
#define Tf reverse
#define Tg origin
#define Th scal
#define Ti retried
#define Tj stop
#define Tk target
#define Tl closeWindows
#define Tm reflect
#define Tn stride
#define To touched
#define Tp attempt
#define Tq logq(G
#define Tr V1+1
#define Ts tax[Wd
#define Tt Z5[BADA
#define Tu minv[j]
#define Tv )Zf if(
#define Tw Jh-V4,y=Tr-Jh,t Yg Zq x
#define Tx invQ[v]
#define Ty V4=a;Jh
#define Tz Uk[1]Qc
#define T1 V5(rem[v]
#define T2 w[Zx)a*n+nxt
#define T3 ;mx=Xj mx,w);sum+=w*Xc
#define T4 rev
#define T5 syncGE(
#define T6 -Yn
#define T7 i+1
#define T8 p+x,Y9*y)
#define T9 s.W6(V4,V1);
#define Ba SR[Zx)a*N+b]
#define Bb Je+=Jf t&Ve+(z&Ve)-Jf
#define Bc Qsum
#define Bd 0.0
#define Be mirrored
#define Bf canBeAdj
#define Bg priority
#define Bh incoming
#define Bi smithWithin
#define Bj base
#define Bk copy
#define Bl trust
#define Bm cheapest
#define Bn crossVal
#define Bo shock
#define Bp timeoutR
#define Bq bound
#define Br size
#define Bs ratio
#define Bt __builtin_popcountll
#define Bu need
#define Bv begin
#define Bw earliest
#define Bx mustBitMask
#define By Zb v
#define Bz -Yx
#define B1 Yg Yg
#define B2 readMilli()
#define B3 Zg<Za
#define B4 0;Zc
#define B5 indexRows()
#define B6 Yw,X8
#define B7 BESTV[a]
#define B8 sv(W1*Yh
#define B9 Zl[a][b]
#define Ca (e&Xl*Kh*Yh
#define Cb w=0;w<W;w++
#define Cc data0[i]={Zc(O H3,Lz
#define Cd i=H2;i>=0;i--Jd=topo
#define Ce Kd<q Yl;i++)for(Z4&e
#define Cf t,Y9*x)Lt{Qn(t,T8 Qt
#define Cg ctx
#define Ch add
#define Ci res
#define Cj ans
#define Ck }Yd
#define Cl (Za
#define Cm skipWs()
#define Cn V7[v]
#define Co &&Ql>=4
#define Cp (Vd&8191)Lm
#define Cq Zg<pair<string,Z7>>
#define Cr net.solve(Jj,Y1 TL*
#define Cs ++Jm){U1 Qh Z0=-1e6
#define Ct e.cap>We&&lvl[e.to]
#define Cu Jf o1&M)+(o2&M)+(o3
#define Cv Yc Xv=2;Ty=b;V1=d-1
#define Cw ;Bb l&Ve+(h&Ve);Hx+
#define Cx Le,HIK[j]+sh))T3[j]
#define Cy anchorCost
#define Cz loss
#define C0 PREF
#define C1 pool
#define C2 seed
#define C3 bias
#define C4 estimateT0
#define C5 backup
#define C6 counts
Ys RNG{Zu s;explicit RNG(Zu x):s(x?x:88172645463325252ULL){}Zu Yt(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Za uni(){Zd(Yt()>>11)*(Uh/9007199254740992.0)Wn Zy(Zc n){Zd Wl(((Yt()Wv*(Zu)Ku n)Wv;}};Ze Zh char*envs(Zh char*k,Zh char*d){Zh char*v=getenv(k);Zd v?v:d;}Ze Vy IN;Ze Zz IP=0;Yd readAll(){IN.U2(1<<22);Zz Wp=0 Zj;;Y7 Wp==IN Yl)IN.U2(IN Yl*2);Zz r=fread(IN.data()+Wp,1,IN Yl-Wp,stdin)Zq r==0)Xi Wp+=r;}IN.U2(Wp);IN.Zm 0);Ck Cm{Y5 IN[IP]&&(Uy' '||Uy'\n'||Uy'\r'||Uy'\t'||Uy'\v'||Uy'\f'))IP++;}Ze ll Xs{Cm;ll Jy+Ud;Zd v;}Ze Zi B2{Cm;Zi Jy+Ku Ud;v*=1000;if(Uy'.'){IP++;Zi Vg=100;Y5 Xe{v+=Vg*Ku Ud;Vg/=10;}}Zd v;}Vh readReal(){Cm Vn Jy+Ud Zq Uy'.'){IP++Vn f=0.1;Y5 Xe{v+=Ud*f;f*=0.1;}}Zd v;}Vi N;Ze ll L0,B;Ze B3>Qv;Ze Zg<ll>O,L4,POUT;Ze Zg<Zi>SR;Ze Zg<Z7>>Ky,V7;J7>lo,hi;Vh Bc,U;Z6 Zi sr Ko?0u:Ba;}Ln sv Ko?Bd:Cl)(Ba&0x1FFFFu)*0.001;}Ln rv Ko?Bd:Cl)(Ba Vr*0.001;}Ln logq(Za G){Zd U==0?Bd:log(Xj Bc+G,We));}Vh Xy=Uh;Ln dlogqFast(Za G,Za invQG,Za dG Y7 U==0)Zd Bd;if(invQG>Uh||Bc+G+dG<Uh)Zd Tq+dG)-Tq)Vn x=dG*invQG;if(x>=0.05||x<=-0.05)Zd Tq+dG)-Tq);Zd x*(Uh-x*(0.5-x*(Uh/3.0-x*0.25)));}Ln fastAccept(Za z Qh zc=z>-20.0?z:-20.0;zc=zc<Bd?zc:Bd;int32_t Qy=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Qn(&r,&Qy,sizeof r)Vn v=z>-20.0?Cl)r:Bd;Zd z>=Bd?Uh:v;}Jc Be;Ze ll Cy;Ze ll fullCost(Qs&p){ll Cg=0,c=Cy;Zb a:p){c+=L4[a]*Cg;Cg+=O[a];}Zd c;Ck fullGEi(Qs&p,ll&Gi,ll&Ei){Gi=Ei=0;Yk+1<N;k++){Zi v=SR[Zx)Hm*N+p[W0];Gi+=v&0x1FFFFu;Ei+=v>>17;}Ck fullGE(Qs&p,Za&G,Za&E){ll Gi,Ei;fullGEi(p,Gi,Ei);G=(Hv;}Vh scoreF(Qs&p Qh G,E;fullGE(p,G,E);Zd Tq)-Cl)Ut/Cl)B-0.002*E;}Jc X4(Qs&p Y7(Zc)p Yl!=N)Yc Z7>Qo(N,-1)Qe Y7 Hm<0||Hm>=N||Qo[Hm]!=-1)Yc Qo[Hm]=k;}Ye{if(Qo[u]<Ka||Qo[u]>Qi)Yc Zb U0)if(Qo[u]>=Qo[v])Yc}Yr}Ys Data{Zc o,p;X5 e,l;};Ze Data data0 Yg;J7>topo;Vi Lf=0;Ze Zg<Zu>L5,L6;Wk isAnc Y3{Zd(L5[Zx)a*Lf+(b>>6)]>>(b&63))&1ULL;}Wk hasInter Y3{Zh Zu*da=&L6[Zx)a*Lf],*ab=&L5[Zx)b*Lf]Yz w=0;w<Lf;++w)if(da[w]&ab[w])Yr Yc}Wk Bf Y3{Zd a!=b&&!isAnc(W1&&Xj lo[a]+1,lo[b])<=Y1 hi[a]+1,hi[b])&&!hasInter(W1;Ck propagateWindows(){Z7>Lg(N,0);Ye Zb U0)Lg[v]++;topo.clear();Z7>st;Ye if(!Lg[u])st.Zm u);Y5!st.Xr Jd=st.Hi;st.pop_back();topo.Zm u)Yz U0 Lr--Lg[v]Lm)st.Kv Wn W=(N+63)/64;Lf=W;Zg<Zu>desc(Zx)N*W,0),anc(Zx)N*W,0)Yz Cd[i]Yz U0){desc[Zx)u*W+v/64]|=Qb(v%64)Yz Cb)desc[Zx)u*W+w]|=desc[Zx)v*W+w];}}Vv Yb v=topo[i]Yz u:Cn){anc[Zx)v*W+u/64]|=Qb(u%64)Yz Cb)anc[Zx)v*W+w]|=anc[Zx)u*W+w];}}L5=anc;L6=desc;Z4 members=[&](Zh Zg<Zu>&bs,Zc u){Z7>out;Zb Cb){Zu x=bs[Zx)u*W+w];Y5 x Yb b=Xm(x);out.Zm w*64+b);x&=x-1;}}Zd out;}Yz round=0;round<4;round++){Yq Kp=Zp Zb Cd[i];Z7>d=members(desc,u)Zq d.Xr)Zf Z7>hs;By:d)hs.Zm Vs);sort(hs.Ym,hs.Qk)Xb Z0=Qi Zj Zz k=0;k<hs Yl;k++)Z0=Y1 Z0,hs[k]-Wl(k+1)H0 Z0<Qi){Qi=Z0;Kp=Kk}}Vv Yb v=topo[i];Z7>a=members(anc,v)Zq a.Xr)Zf Z7>ls;Zb u:a)ls.Zm Ka);sort(ls.rbegin(),ls.rend())Xb Z0=V2 Zj Zz k=0;k<ls Yl;k++)Z0=Xj Z0,ls[k]+Wl(k+1)H0 Z0>V2){V2=Z0;Kp=Kk}Vf!Kp)Xi}}Jc edfFrom(Zh Vy&L7,Zc Xz,Z7>*out=nullptr){Z7>Lg(N,0);Ye if(!L7[u])Zb U0)Lg[v]++;Zg<Z7>>bucket(N+1);priority_queue<Hq>,Zg<Hq>>,greater<Hq>>>ready;Z4 release=Xx v,Zc k Y7 V2<=k)ready.push({Vs,v});Y6 bucket[V2].Kv;};Ye if(!L7[u]&&Lg[u]Lm)release(u,Xz)Yz k=Xz;k<N;k++){By:bucket[k])ready.push({Vs,v});bucket[k].clear(H0 ready.Xr)Yc Z4[h,v]=ready.top();ready.pop(H0 h<k)Yc if(out)out->Kv Yz w:Ky[v]Lr--Lg[w]Lm)release(w,k+1);}Yr}Hj Priority,class OnPick>J7>L8(Priority Bg,OnPick onPick){Z7>Bh(N),due(N),Wf;Vy L7(N);Ww){Bh[v]=Cn Yl;++due[
Vs];}Yk<Hn Yb Yv=0,cut=k Zj;cut<N;++cut){Yv+=due[cut]Zq Yv>=cut-k+1)Xi}Zc Z0=-1,X1=k?Wf.Hi:-1;Za Xn=-Z9;Ww Y7 L7[v]||Bh[v]||V2>k||Vs>cut||Vs<k Ue x=Bg(X1,v)Zq x>Xn){Z0=v;Xn=x;}Vf Z0<0)Zd{};Wf.Zm Z0);L7[Z0]=1;--due[hi[Z0]]Yz v:Ky[Z0])--Bh[v];onPick(Z0);}Zd Wf;}J7>Kt Zh function<Za(Zc,Zc)>&Bg){Zd L8(Bg,[]Wl{});}J7>Qz(Qs&desired){Z7>Qf(N)Qe)Qf[desired[k]]=k;Zd Kt Xx,W3-Cl)Qf[v];});}Vh L9=Uh;Ln wEdge Y3{Zd sv(W1-0.002*L9*rv(W1;}Vh Vt(W3 Ji==0?1e18:Cl)Ua/Cl)Ji;}Ys Dinic{Ys E{Zc to;Za cap;Zc T4;};Zg<Zg<E>>g;Z7>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Yu Ch(Zc a,Zc b,Za c){g[a].Zm{b,c,Wl g[b]Yl});g[b].Zm{a,0,Wl g[a]Yl-1});}Yq bfs(Zc s,Zc t){fill(lvl.Ym,lvl.Qk,-1);lvl[s]=0;Z7>q{s}Ce:g[q[i]]Lr Ct<0){lvl[e.to]=lvl[q[i]]+1;q.Zm e.to);}Zd lvl[t]>=0;}Za dfs(Zc v,Zc t,Za f Y7 v==t)Zd f;Zb&i=it[v];i<Wl g[v]Yl;i++){E&e=g[v][i]Zq Ct==lvl[v]+1 Qh d=dfs(e.to,t,Y1 f,e.cap)H0 d>We){e.cap-=d;g[e.to][e.T4].cap+=d;Zd d;}}}Zd 0;}Za Kz(Zc s,Zc t Qh f=0;Y5 bfs(s,t)){fill(it.Ym,it.Qk,0);Y5 Za d=dfs(s,t,1e300))f+=d;}Zd f;}Vy sourceSide(Zc s){Vy H5(g Yl,0);Z7>q{s};H5[s]=1 Ce:g[q[i]]Lr e.cap>We&&!H5[e.to]){H5[e.to]=1;q.Zm e.to);}Zd H5;}};J7>Bi(Zh Vy&inSet){Z7>X2(N,0);V5(inSet[v])Qx)if(inSet[u])X2[v]++;priority_queue<pair<Za,Zc>>pq;V5(inSet[v]&&!X2[v])pq.push({Vt(v),-v});Z7>out;Y5!pq.Xr Yb v=-pq.top().Xu;pq.pop();out.Kv Yz w:Ky[v]Lr inSet[w]&&--X2[w]Lm)pq.push({Vt(w),-w});}Zd out;}J7>sidneyOrder(Lo){Vy rem(N,1)Xb K0=N;Z7>out;Y5 K0>0&&Zv<Z1){Z7>avail;T1){Yq ok=Kk Qx)if(rem[u]){ok=Zp Xi}if(ok)avail.Kv Wn zero=-1;By:avail)if(Ji==0){zero=v;Xi}if(zero>=0){out.Zm zero);rem[zero]=0;K0--;Zf}Zc bestV=avail[0]Yz v:avail)if(Vt(v)>Vt(bestV))bestV=v;Vy A(N,0);A[bestV]=1;Za K1=Vt(bestV),Vg=1;T1)Vg+=Ua+K1*Ji Yz iter=0;iter<40;iter Hg s=N,t=N+1;Dinic d(N+2)Vn Qo=0;T1 Qh w=Ua-K1*Ji Zq w>0){d.Ch(s,v,w);Qo+=w;}Vk w<0)d.Ch(v,t,-w)Yz u:Cn Lr rem[u])d.Ch(v,u,1e300);}Za f=d.Kz(s,t)Zq Qo-f<=1e-9*Vg)Xi Vy X3=d.sourceSide(s),C(N,0)Vn sp=0,so=B4 cnt=0;T1&&X3[v]){C[v]=1;sp+=Ua;so+=Ji;cnt++;Vf!cnt||so<=0)Xi Za nl=sp/so;if(nl<=K1*(1+We))Xi K1=nl;A=C;}Z7>part=Bi(A)Yz v:part){out.Kv;rem[v]=0;K0--;}Vf K0>0)By:Bi(rem))out.Kv;Zd out;Ck jointSeeds(Cq>&Q0,X8,Lo){Zg<ll>extra(N*N),initial(N);Yo++u)Ww){ll inversion=Xj 0LL,Ji*L4[u]-O[u]*Ua);extra[u*N+v]=inversion;initial[v]+=inversion;}Vj prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zj Za Z2:prices Y7 Zv>Z1)Xi Z4 Cz=initial;Z4 Xn=Xx X1,W3 wEdge(X1,v)/L9-Z2*Za(Cz[v])/B+0.04*Qd/N;};Z4 picked=Xx u){Ww)Cz[v]-=extra[u*N+v];};Z4 Wf=L8(Xn,picked)Zq X4(Wf))Q0.Zm{"joint",Ls(Wf)});}}J7>assignment(Zh B3>&w,Zc n,Za sign){Vj INF=Z9;B3>u(n+1,0),v(n+1,0),minv(n+1);Z7>p(n+1,0),way(n+1,0);Vy used(n+1)Yz i=1;i<=n;i++){p[0]=i;Zc j0=0;fill(minv.Ym,minv.Qk,INF);fill(used.Ym,used.Qk,0);do{used[j0]=1;Zc i0=p[j0],j1=H7 Vl=INF;Vj*Qp=&w[Zx)(i0-1)*n]Yz j=1;j<=n;j++Lr!used[j]Qh Jj=sign*Qp[j-1]-u[i0]-v[j]Zq Jj<Tu){Tu=Jj;way[j]=j0;Vf Tu<Vl){Vl=Tu;j1=j;}}Xg<=n;j++Lr used[j]){u[p[j]]+=Vl;v[j]-=Vl Lt Tu-=Vl;j0=j1;}Y5 p[j0]!=0);do{Zc j1=way[j0];p[j0]=p[j1];j0=j1;}Y5 j0);}Zd p;}J7>cycleCoverPath(Za&Qq Yb n=N+1;Vj FORBID=-1e7;B3>w(Zx)n*n,FORBID)V6 a++)Zb Hr<N;b++Y7!Bf(W1)Zf w[Zx)a*n+b]=wEdge(W1;}Ya v++Y7 V2==0)w[Zx)N*n+v]=0;if(Vs==H2)w[Zx)v*n+N]=0;}Z4 p=assignment(w,n,-1);Z7>nxt(n)Yz j=1;j<=n;j++)nxt[p[j]-1]=j-1;Qq Qw Ub<n;a++)Qq+=T2[a]];Z7>cyc(n,-1);Z4 label=[&](){fill(cyc.Ym,cyc.Qk,-1)Xb c Qw s=0;s<n;s++Lr cyc[s]<0 Yb x=s;Y5 cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;}Zd c;}Xb ncyc=label();Y5 ncyc
>1 Qh Z0=-Z9;Zc ba=-1,bb=-1;Zb Ub<n;a++Qh wa=T2[a]]Yz b=a+1;b<n;b++Lr cyc[a]!=cyc[b]Qh g=T2[b]]+w[Zx)b*n+nxt[a]]-wa-w[Zx)b*n+nxt[b]]Zq g>Z0){Z0=g;ba=a;bb=b;}}}Qg(nxt[ba],nxt[bb]);ncyc=label();}Z7>path;Zb x=nxt[N];x!=N;x=nxt[x])path.Zm x);Zd path;}Ys Zo{Z7>p,Qo;Zg<ll>PO,PP;ll Xa=0,Gi=0,Ei=H7 G=0,E=0,invQG=Uh;Yu T5){G=(Hv;invQG=(Bc+G>=Uh)?(Uh/(Bc+G)):2.0;}Yu Wu Qs&perm){p=perm;Qo.Wx,0);PO.Wx+1,0);PP.Wx+1,0);W6(0,H2);Xa=Ut;fullGEi(p,Gi,Ei);T5);}Yu W6(Zc a,Zc c){Y0=a;k<=c;k++){Qo[Hm]=k;PO[W0=PO[k]+O[Hm];PP[W0=PP[k]+L4[Hm];}}Za F()J9 Tq)-Cl)Xa*Xy-0.002*E Wn at(Zc k)J9(k<0||k>=N)?-1:Hm;}};Ys V8{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z6 Yu deltaBlock(Yw,V8&m Xh=V1;Zc pa=Uf(a-1),x1=Z3[a],xb=Z3[b-1],y1=Z3[b],yc=Z3[c],nc=Uf(c+1);Zi o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Kf+(n2&M)+(n3&M))-Cu&M))Hw)L1);ll OA=Um,PA=Us,OB=Yn[c+1]T6[b],PB=Yx[c+1]Bz[b];Kl=OB*PA-OA*PB;}Wk precedenceBlock(Ld-b+1;if(lenA<=lenB){Wm)Zb y:Ky[Xw]Yb q=Z5[y]Zq q>=b&&q<=c)Yc}}Y6{Y0=b;k<=c;k++)Zb x:V7[Xw]Yb q=Z5[x]Zq q>=a&&q<b)Yc}}Yr}Wk feasibleBlock(Ld-b+1;Wm)if(k+lenB>hi[Xw])Yc Y0=b;k<=c;k++Lr k-lenA<lo[Xw])Yc Zd Y2,m);}Z6 Yu applyBlock(Yi Yb*p=Jv+V4,x=Tw<y){Qn(t,p,Y9*x)Qt,T8;Qn(p+y,Cf+y,p,Y9*x);Qn(p,t,Y9*y);}T9}Z6 Yu deltaSwap(Yw,V8&m Ht;Zc Jz],a=Uf(p1-1),b=Z3[p1+1],c=Z3[p2-1],d=Uf(p2+1);Zi o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Kf+(n2&M)+(n3&M)+(n4&M))-Cu&M)+(o4&M))Hw+(n4 Vr)L1+(o4 Vr);ll OM=Yn[p2]T6[p1+1],PM=Yx[p2]Bz[p1+1];Kl=(O[y]-O[x])*PM+O[y]*L4[x]+OM*L4[x]-O[x]*L4[y]-OM*L4[y];}Wk K2(J8 Ht,Jz]Yz z:Ky[x]Yb q=Z5[z]Zq q>p1&&q<=p2)Yc}Zb z:V7[y]Yb q=Z5[z]Zq q>=p1&&q<p2)Yc}Yr}Wk Ta(J8 Ht,Jz]Zq hi[x]<p2||lo[y]>p1)Yc Zd K2(W2;}Z6 Yu applySwap(Yi){Qg(Z3[V4],Z3[V1]);T9}Z6 Zc pickDist(X8 Y7 N<=1)Zd 1;Zu r=Va;Zi hi32=Ku(r Wv,lo32=Ku r;Zc lim=(lo32<3435973837u)?Y1 H2,12):(H2);Zd 1+Wl(((Zu)hi32*Ku lim)Wv;}Ze Zg<Z7>>X6;J7>C0,J1;Vh Ci Yg,Tb Yg,Xc B1,Q1,bPrice,Tc;Vi Wq;Vh tax B1,toll;Ze ll prof B1;Vi lowP Yg,highP Yg;Yd slotPrices(){Yf Yb l=0,n=0;ll a Yg;V5(u!=v Y7 isAnc(Kb||Vs<=Ka)++l;Vk!isAnc(v,u)&&V2<Qi)a[n++]=Ji*L4[u]-O[u]*Ua;}sort(a,a+n);ll*p=prof[u];p[l]=0;Yk<n;++k)p[l+W0=p[l+k]+a[k]Xb x=lowP[u]=Xj l,Ka),y=highP[u]=Y1 l+n,Qi);ll Bj=*min_element(p+x,p+y+1)Yz k=x;k<=y;k++)Hm-=Bj;}Ye Ya v Hg l=Xj lowP[u],lowP[v]-1),r=Y1 highP[u],highP[v]-1)Zq l>r){Ts=1e5;Zf}Z4 f=Xx k){Zd prof[u][k]+prof[v][W0;};Y5 l<r Yb m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Y6 r=m;}Ts=Xy*f(l);}Ck K3(Za t){Q1=.72;bPrice=.55;Tc=.48;Wq=4;Yo++u)Ww)Xc[Wd=Bf(Kb?sv(Kb*t-Kw(Kb-toll*Ts:-1e9;Zb Jm=0;Jm<Wq;Cs,Xu=Z0;Xg<N;++j Qh q=Jm%2?Xc[j][i]-Ci[j]:Xc[W4-Tb[j]Zq q>Z0)Xu=Z0,Z0=q;Vk q>Xu)Xu=q;Vf Xu<-10)Xu=Z0<-10?0:Z0;Za&x=Jm%2?Tb[i]:Ci[i];x=.55*x+.45*(bPrice*Xu+(1-bPrice)*Z0);}}Ck alternatives(Yw){Zb Jm=0;Jm<2;Cs;Xg<N;++j Y7 Z5[Jm%2?i:j]==1+Z5[Jm%2?j:i]Ue q=Jm%2?Xc[j][i]-Ci[j]:Xc[W4-Tb[j];Z0=Xj q,Z0);Vf Z0<-10 Ue&x=Jm%2?Tb[i]:Ci[i];x=(x+Z0)*.5;}}Ck Uw{X6.Wx,{})V6++a H8&Qp=X6[a]Yz Hr<N;++b)if(Bf(W1)Qp.Zm b)Xb Yv=Y1 24,Zc(Qp Yl));partial_sort(Qp.Ym,Qp.Ym+Yv,Qp.Qk,Xx x,Zc y){Zd Xc[a][x]-Q1*Tb[x]>Xc[a][y]-Q1*Tb[y];});Qp.U2(Yv);}C0.assign(Zx)N*24,0);J1.Wx,0)V6++a){J1[a]=Wl X6[a]Yl;Bk(X6[a].Ym,X6[a].Qk,C0.Ym+Zx)a*24);}}Ys LinkHistory{Zc Yt Yg[16];Zr char C1 Yg[16][16],options Yg[16];Yu B5{Vv)Xg<Yv;j Hg n=0;Yk<Yv;k++Lr Yt[i][k]>=0&&Yt[i][k]!=Yt[W4)C1[W4[n++]=k;options[W4=n;}}Zc alternative(Zc i,Zc j,Zr C2 Yb n=options[W4;Zd n?C1[W4[(C2*n)>>8]:j Wn Yv=0,slot
=0;Yu save(Yw){U1)Yt[Up]][slot]=Uf(T7);slot=(slot+1)&15;Yv=Y1 Yv+1,16);B5;}};Ze LinkHistory Y4;Vi Vz Yg,Ui Yg;Vi Bl Yg,active Yg,na;Vi rare,activeP;Vh conf,Q2;Yd updateCoalitions(B6 Y7 N<4)Zd;Vh ev Yg,tmp Yg;Z8+1<N;++i Yb a=Up],b=Up+1];ev[i]=B8 Ur(W1 Xb freq=0;Xg<Ql;j++)freq+=Y4.Yt[a][j]==b;Bl[a]=freq;ev[i]+=conf*(Kh+40*Yh)*freq/16.;tmp[i]=ev[i];}na=0;Bl[Z3.Hi]=0;Xg<N;j++Lr Bl[j]<rare)active[na++]=j;Zc qidx=((H2)*58)/100;J2(tmp,tmp+qidx,tmp+(H2))Vn thr=tmp[qidx]Xb Xz=0;U1 Y7 T7==N||ev[i]<thr||i-Xz+1>=16||!Zt(16)){Y0=Xz;k<=i;++k){Vz[Xw]=i-k+1;Ui[Xw]=k-Xz+1;}Xz=T7;}}}Vi BADA Yg,U3=0;Vh BESTV Yg;Yd refreshBad(Yw){Ze pair<Za,Zc>Wg Yg;Zc n=0;Yk+1<Hn Yb a=Xw,b=Z3[W0 Vn v=B8 Ur(W1;Wg[n++]={v-Xj v,B7)-Tc*Tb[b],a};}U3=Xj 1,Y1 n,N/10));J2(Wg,Wg+U3-1,Wg+n);Z8<U3;++i)BADA[i]=Wg[i].Xu;}Jc propose(B6,V8&m,Zr Zs=0){Zu r0=Va;Zi b0=Ku(r0 Wv,b1=Ku r0;if(N>=5&&b0<(Zs?3650722201u:2018634629u)Yb x=Wl(((Zu)b1*Ku N)Wv,y;{V9 xb=Tt[((b1 H1)*Ku U3)H1]],msk=-Wl((U3!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}V9 px=Z3[x];Zh Zi cs=Y1 Zs?Zs:24u,Ku J1[px]);Zu r1=Va Xb prefDir=0;if(Zs Co&&(r1 Wv<1073741824u Yb v=Y4.Yt[px][Zt(Ql)La y=Vw;}Vk!cs||Ku(r1 Wv<687194767u)y=Wl(((Zu)Ku r1*Ku N)Wv;Y6{Zi k1=1u+Ku(((Zu)Ku r1*cs)Wv Xb entry=C0[Zx)px*24+Zt(Wl k1)];y=Z5[entry&0xFFFF];prefDir=entry H1;Vf Kn Zu r2=Va Xb glim=(Zs||Ku(r2 Wv<2576980378u)?Y1 6,N):N;Zc Jn=1+Wl(((Zu)Ku r2*Ku glim)Wv;Zh Yq lt=x<y;Yq sd=(r2&1ULL)!=0;if(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zq Zs&&((r2>>42)&7ULL)<3ULL Yb clen=sd?Vz[Z3[y]]:Ui[px];Jn=clen Wn a1=sd?x+1:Xj 0,x-Jn+1),b1p=sd?y:x+1,c1=sd?Y1 H2,y+Jn-1):y-1;Zc b2=sd?Y1 x,y+Jn):Xj y+1,x-Jn+1);Xv=0;V4=lt?a1:y;Jh=lt?b1p:b2;V1=lt?c1:x;Wo;Yr}if(N>=3&&b1<1073741824u Yb p1=Zt(N),d=1+pickDist(Vb),p2=p1+d;if(p2>=N)Yc Xv=1;V4=p1;V1=p2;Jh=-1;deltaSwap(W2;Yr}Zi rl=Ku(Va Wv Xb Wp=1+(rl>=2362232013u)+(rl>=3435973837u)Zq rl>=3951369912u)Wp=4+Zt(5)Xb d=pickDist(Vb),i=Zt(N);Zh Yq fw=(Va&1ULL)!=0;Xv=0;V4=fw?i:i-d;Jh=fw?i+Wp:i;V1=fw?i+Wp+d-1:i+Wp-1;if(V4<0||Jh<=V4||V1<Jh||V1>=N)Yc Wo;Yr}Wk four(B6,V8&m,Zc Yy,Zc C3){Zu r=Va Xb x=Zt(N),y Zq(r&7)<2&&U3)x=Tt[Zt(U3)]]Xb u=Z3[x]Zq(r&24)&&J1[u])y=Z5[C0[24*u+Zt(1+Zt(Y1 12,J1[u])))]Vo];Vk(r&32)Co Yb Qu[Zt(Ql)La y=Vw Lt y=Zt(N)Zq Kn Zc a=Y1 x+1,y),c=Xj x+1,y)Xb p=1+Zt(Yy),q=1+Zt(Yy)Zq(r&192)Lm)p=Vz[Z3[y]],q=Ui[u]Zq((r>>12)&15)<(Zr)C3)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q Lt b=a+p,d=c+q;if(a<0||b>=c||d>N)Cv;m.j=c;Z4 cross=Ly Yb x=Uf(i-1),y=Uf(j-1),v=Uf(i),w=Uf(j);Zi l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v)Cw(h Vr);};cross(a,c);cross(b,d);Kl=(Yn[d]T6[b])*(Yx[c]Bz[a])-(Yx[d]Bz[b])*(Yn[c]T6[a]);Yr}Wk fourPrec(Zh J0;Wm)By:Ky[Xw]Lr Vw>=b&&Vw<d)Yc Y0=c;k<d;k++)By:V7[Xw]Lr Vw>=b&&Vw<c)Yc Yr}Wk fourFeas(Zh J0;Wm)if(k+d-b>hi[Xw])Yc Y0=c;k<d;k++Lr k+a-c<lo[Xw])Lp step=d-c-(b-a)Zq step)Y0=b;k<c;k++Lr k+step<lo[Xw]||k+step>hi[Xw])Yc Zd fourPrec(W2;Ck fourApply(J0;Zc temp Yg;Z4 p=Jv;Bk(p+a,p+b,temp);Bk(p+c,p+d,Hs)Qt+a+(d-c),p+b,(c-b)*Y9);Bk(temp,Hs,p+d-(b-a));Bk(Hs,Hs+(d-c),p+a);s.W6(a,d-1);}Wk Q3(J8){Zd Xv==2?fourFeas(W2:Xv==0?feasibleBlock(W2:Ta(W2;}Z6 Yu applyMove(Yi Y7 Xv==2)fourApply(W2;Vk Xv==0)applyBlock(W2;Y6 applySwap(W2;s.W5;}Ln deltaF(J8,Zc phase,Za Z2=Uh Y7 phase==0)Zd-Cl)Kl*Xy;Vj v=dlogqFast(s.G,Yh,Cl)Je*0.001)-Z2*Cl)Kl*Xy-Cl)Jg*2e-6;Zd(H9+Kl>B&&Kl>0)?-Z9:v;}Vh C4(B6,Zc phase Qh sum=B4 cnt Qw it=0;it<4000&&cnt<600;it++){Hu,phase)Zq d<0&&isfinite(d)){sum+=-d;cnt++;}}Zd cnt?(sum/cnt)/0.9:1e-6;}Ze Zo K4;Vh U4=-Z9;Jc Q4;Yd Yp(Yw Y7 Q4
)Zd;if(H9>B)Zd;Za f=s.F(H0 f>U4){U4=f;K4=s;}Ck budgetPhase(Zk,X8,Lo){Zo Bm=s;Za T0=C4(s,Vb,0),T=T0,Uu=Uh/T,Xz=Zv Zj long it=0;H9>B;it++Y7(it&255)Lm Qh t=Zv L2/Xj 1e-9,Z1-Xz);T=T0*pow(1e-4,Vc);Uu=Uh/T;}Hu,0)Zq d<0&&Qd>=fastAccept(d*Uu)Tv!Q3(W2)Zf Vp Zq H9<Bm.Xa)Bm=s;}s=Ls(Bm);}Ys Zn{Ze V0 X7=1000000;Yq U5=Zp Zc X9=0,Y8 Yg={},D Yg,U6 Yg;alignas(32)X5 LOK[528],HIK[528],Xc[528];Yu adjust(Yw){Yk<Hn Yb&w=U6[Xw];w=Vx w+(D[k]?2:-1),4,20);}Wu s);Yk<Hn)Y8[W0=Y8[k]+D[k];X9=Y8[N];}Vi Xd(Zc v,Zc k){Zd Xj{0,V2-k,k-Vs});}Yu refresh(Yw,Zc k Yb v=Xw;LOK[k]=V2-k;HIK[k]=k-Vs;Xc[k]=U6[v];D[k]=Xc[k]*Xd(v,k);}Yu Wu Yw){Yk<Hn)Lu,k)Wn Vu(Zh V8&m)J9 X9?Y8[Tr]-Y8[V4]:0;}Hj Reject>Yq run(Zc Q5,Zc to,Zc sh,Zc&Xo,Reject&U7)Zh{Zb j0=Q5;j0<=to;j0+=16 Yb mx=0,sum=0;if(j0+15<=to){Zb j=j0;j<j0+16;Cx;}}Y6{Zb j=j0;j<=to;Cx;}Vf mx>8)Yc Xo+=sum;if(U7(Xo))Yc}Yr}Hj Reject>Zc Vl(J8,Zc Td,Reject U7)Zh{if(U5)Zd 0;V9 a=V4,b=Jh,c=V1;if(Xv==2 Yb j=m.j,d=c+1,z=-Td Zq!run(a,b-1,d-b,z,U7)||!run(j,c,a-j,z,U7)||!run(b,j-1,d-j-b+a,z,U7))Zd X7;Zd z;Vf Xv Yb V3[c],u=Xd(x,c),v=Xd(y,a)Zq Xj Kb>8)Zd X7;Zd Xc[a]*u+Xc[c]*v-D[a]-D[c]Wn Xo=-Td;if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)Zd X7 Zq!run(a,b-1,c-b+1,Xo,U7)||!run(b,c,a-b,Xo,U7))Zd X7;Zd Xo;}Yu Te(J8,Zc Xo Y7 U5)Zd;V9 was=X9;X9+=Xo;V9 a=V4,c=V1;if(Xv==1){Lu,a);Lu,c)Lt Y0=a;k<=c;++k)Lu,k)Zq X9){Y0=was?a:0;k<=(was?c:H2);++k)Y8[W0=Y8[k]+D[k]Zq was&&Xo)Y0=c+2;k<=N;k++)Y8[k]+=Xo;}}};Vh rent;Ze Vj blend=0.253,alive=1.29,valuePrice=1.16;Ze Vj drop=2.4;Yd rerank(Yw,Zc u Yb i=Km,Yv=H7 r=1./(Un)Vn Wg[24],Vg=0.002+100.0*Yh;Zc*Qp=C0.data()+24*u;By:X6[u]Yb j=Vw,p=Uf(j-1)Vn join=sv(Kb*Yh Ur(Kb,lost=sv(p,v)*Yh Ur(p,v)Xb dv=Wy(v,i+(i<j)),du=Wy(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yn[j]T6[T7],pm=Yx[j]Bz[T7];dCv=Ji*pm-Ua*om;dCu=om*L4[u]-pm*O[u]Lt{ll om1=Yn[T7]T6[j+1],pm1=Yx[T7]Bz[j+1],om2=Yn[i]T6[j],pm2=Yx[i]Bz[j];dCv=om1*Ua-pm1*Ji;dCu=O[u]*pm2-L4[u]*om2;}Za penV=Vg*Y1 0.5,0.06*dv)+Vx 0.65*Za(dCv)*Xy,-0.5*Vg,2.0*Vg)Vn penU=Vg*Y1 0.5,0.06*du)+Vx 0.65*Za(dCu)*Xy,-0.5*Vg,2.0*Vg)Xb entry=((penV<=penU?2:1)<<16)|v;Za forgone=p<0?0:lost-Ci[p]Vn Xn=join-rent*Ts-Tc*forgone-(1-Tc)*Tb[v]*Q1-Y1 penV,penU)-Vg*(0.25*abs(i-j)/N)Zq p>=0)Xn-=Q2*Vg*(Bl[p]/16.0)Zq v==X6[u].X0())Xn+=.35*Vg;Za z=join*r,reg=z-(Tb[v]+Ci[u])*r,di=abs(T7-j),fee=r*Ts Vn pu=dCu*(r*Xy),pv=dCv*(r*Xy)Vn Lh=Vx Y1 pu+.1*du,pv+.1*dv),-1.,3.)Vn Hz=.29*Y1 8.,.2*Y1 du,dv))-.74*Y1 1.,.2*du)-.54*Y1 1.,.2*dv)Vn Li=1.9*z+3.02*reg-1.16*Xj 0.,reg)-1.18*forgone*r-1.37*Y1 1.,fee);Li+=Hz-.4*Y1 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X6[u].X0());Li-=alive*(p>=0?Bl[p]/16.:0.);Li-=valuePrice*(.39*Vx pu,-1.,3.)+.25*Vx pv,-1.,3.)-.24*Vx Y1 pu,pv),-1.,2.)+.71*Lh+.51*Vx Lh,0.,2.));Xn=(1.-blend)*Xn*(r*4.9)+blend*Li-drop*(T7==j)Xb k=Yv++;Y5 k&&Wg[k-1]<Xn){Wg[k]=Wg[k-1];Qp[k]=Qp[k-1];--k;}Wg[k]=Xn;Qp[k]=entry;}}Vh initialExtraPrice(Yw Qh sum=Bd;Ww)sum+=abs(Za(Ji)*Yx[N]-Za(Ua)*Yn[N])*Xy;Zd Vx 0.003*N/(sum+0.1),0.45,4.0);}Vi tableQ Yg[32],slotsQ[25][32];Ze Zi Zl B1;Yd fillQ(Zc u,Zr sh Yb cs=Y1 sh,(Zr)J1[u]);Z8<32;++i Yb h=slotsQ[cs][i];Lx[i]=cs?C0[u*24+h]:u;}Ck initQ(Zr sh){Z8<=N;i++)Zl[i][N]=Zl[N][i]=0;Y0=1;k<=24;++k Qh prob=0,g=B4 j Qw i=1;i<=k;++i)g+=Uh/i;Z8<k;++i){prob+=g/k;g-=Uh/(T7);Y5 j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Yo++u){fillQ(u,sh);Ww)Zl[Wd=(sr(Kb&Ve+((sr(Kb Vr<<19);}}Vi oldP=2,GAP=6,coalP=3;Wk quick(B6,V8&m){Zu r=Va Xb u=Jf Zu(Zi(r))*N)Wv Zq Zc(r>>Kg(r H1 Vo)*na)H1];Vk(r&3)Lm&&U3)u=BADA[((r H1 Vo)*U3)H1]Xb id=0,x=Km,e=Lx[(r
>>35)&31]Xb v=e Vo;if(Jf r>>47)&7)<oldP Co){id=((r>>56)*Ql)>>8;Qu[id]Zq v<0||Uf(x+1)==v){id=Y4.alternative(u,id,(r>>4)&255);Qu[id La}e=v Wn y=Vw Zq Kn Yq X2=x<y;Yq X3=((e H1)&&((r>>40)&3))?Yq(e Vr:Yq(r>>42&1)Xb Jn=1+Jf(r>>50 Vo)*GAP)>>14)Zq Jf r>>43)&7)<coalP)Jn=X3?Vz[v]:Ui[u];{if(X3?(x+Zc(X2)<V2-8||x+Zc(X2)>Vs+8):(y-Zc(X2)<Ka-8||y-Zc(X2)>Qi+8))Yc Vf!(e H1)&&oldP>Zc(r>>47&7)Co Yb ref=id;Jn=1;if(X3){Y5 y+Jn<N&&Y4.Yt[Z3[y+Jn-1]][ref]==Z3[y+Jn])++Jn Lt{Y5 x>=Jn&&Y4.Yt[Z3[x-Jn]][ref]==Z3[x+1-Jn])++Jn;}}Zc z=X3?y+Jn:x+1-Jn;Zc a=V4=X2?Y1 x+1,Xj 0,z)):y;Zc b=Jh=X2?(X3?y:x+1):Y1 x,Xj y+1,z))Xb c=X2?Xj y,Y1 N,z)):x+1;V1=c-1;Zc i=a?Z3[a-1]:N,j=Z3[b-1],k=Z3[c-1],A=Z3[a],D=Z3[b],C=c==N?N:Z3[c];Zi g=Zl[i][D]+Zl[j][C]+Zl[k][A],h=Zl[i][A]+Zl[j][D]+Zl[k][C];Je=Zc(g&Xl-Zc(h&Xl;Jg=Zc(g Jk-Zc(h Jk;Kl=(Yn[c]T6[b])*(Us)-(Yx[c]Bz[b])*(Um);Yr}Vi crossed Yg[6],xc Yg,scan;Vh term,Jo;Ze X5 Lj B1;Z6 Zc Bn(Yw,Zc a,Zc c Jd=Z3[a-1],v=Z3[c-1],V3[c];Zd Lj[u][y]+Lj[v][x]-Lj[u][x]-Lj[v][y];Ck pairCuts(Yw,Zc u Yb a=Km+1,n=0,k[6]Zq a<N)Zb z=0;z<J1[u];z Hg b=Z5[C0[24*u+z]Vo]Xb d=abs(b-a)Zq!b||d<2 Xt v=Z3[b-1],V3[b]Xb A=Wy(x,b)+Wy(y,a)Xb B=Wy(u,b-1)+Wy(v,a-1)Xb g=Bn(s,W1-Zc(term*28000*Cl(d)/N+.16*Y1 9,Y1 A,B)))H0 n>=6&&g<=k[5]Xt t=Y1 n,5);Y5 t&&k[t-1]<g)k[t]=k[t-1],Ho[t]=Ho[t-1],--t;k[t]=g;Ho[t]=y;n=Y1 6,n+1);}xc[u]=n;}Wk braid(Lb,Zc Yy,Zc C3 Jd=Ux(N),x=Km+1 Zq!xc[u]||x>=N)Lp y=Z5[Ho[Ux(1+Ux(xc[u]))]]Zq x>y)Qg(x,y)Zq!x||x+1>=y)Lp a=0,b=0,c=0,d=H7 Z0=-1e99;Xg<scan;j++){Zu w=Kc Xb i=1+Jf(w Wv*Yy)Wv Xb k=(w&15)<(Zr)C3?i:1+Jf(w>>8 Vo)*Yy)H1)Xb A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zq!A||A<0||B>=C||D>=N Xt f=w&16?Bn(s,A,C):Bn(s,B,D);ll Xa=(Yn[D]T6[B])*(Yx[C]Bz[A])-(Yx[D]Bz[B])*(Yn[C]T6[A])Vn q=f-Xa*Jo;if(q>Z0)Z0=q,a=A,b=B,c=C,d=D,Kl=Xa;Vf!a)Cv;m.j=c;Z4 Ch=Ly Yb x=Up-1],y=Z3[j-1],v=Up],w=Z3[j];Zi l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v)Cw(h Vr);};Ch(a,c);Ch(b,d);Yr}Vh coins[4096];Vi multiK,nShift;Wk fan(Lb,Za Uu,Za Z2,Za slack,Za&Wh){Zu a=Kc,b=Kc Xb u=Jf Zu(Zi(a))*N)Wv Zq Zc(a>>Kg(a H1 Vo)*na)H1];Vk!(a&3)&&U3)u=BADA[((a H1 Vo)*U3)H1]Xb i=Km+1,e=Lx[a>>35&31],v=e Vo;if(Zc(a>>46&7)<oldP Co){Qu[(a>>56)*Ql>>8 La e=v Wn j=Vw Zq i==j||i-1==j)Yc Yq X3=e H1&&(a>>40&3)?Yq(e Vr:Yq(a>>42&1)Zq X3?Wy(v,i-(i>j))>8:Wy(u,j-(i<=j))>8)Lp x=i==N?N:Up],y=!j?N:Z3[j-1];ll q=Yn[j]T6[i],p=Yx[j]Bz[i]Vn P=Xy*Z2*p,Q=Xy*Z2*q;Zc Jn=Zc(a>>43&7)<coalP?(X3?Vz[v]:Ui[u]):1+Jf(a>>50)*nShift)>>14)Xb mn=i<j?(X3?j+1:0):j+1,mx=i<j?(X3?N:i-1):i-1;if(mn>mx)Lp k=X3?Y1 mx,j+Jn):Xj mn,i-Jn);Zi l=Zl[Wd,h=Zl[u][x]+Zl[y][v];Vj Vg=Yh*Kh;Za th=1/Uu,Z0=B4 kept=-1;Zb t=0;t<multiK;t Hg w=k+(X3?t:-t)Zq w>mx||w<mn)w=X3?mn+t-1:mx-t+1;if(w<mn||w>mx)Xi Zc o=w?Z3[w-1]:N,d=w<N?Z3[w]:N;Zi ge=l+Zl[y][d]+Zl[o][x],Td=h+Zl[o][d]Xb dg=Zc(ge&Xl-Zc(Td&Xl,dr=Zc(ge Jk-Zc(Td Jk Vn Jp=coins[b&4095]*th;Za z=slack+dg*Vg-dr*2e-6-(Yn[w]T6 H3*P+(Yx[w]Bz H3*Q+Jp;if(z>Z0){Z0=z;Wh=Jp;kept=w;Je=dg;Jg=dr;Xi}b>>=12;Vf kept<0)Yc k=kept;V4=Y1{i,j,k});V1=Xj{i,j,k})-1;Jh=i+j+k-V4-V1-1;Kl=(Yn[k]T6 H3*p-(Yx[k]Bz H3*q;Yr}Vi maxBlock,extendC;Jc lift(Yi,Zn&w,Za Jp,Ul,RNG&r Xh=Tr;Yq Xf=b-a<c-b;if(Y1 b-a,c-b)>4||c-a<3)Yc Zu keep[8]={};Z4&Qp=Xf?L6:L5;Z4 Ch=Xx v H8*p=&Qp[Lf*v]Yz z=0;z<Lf;z++)keep[z]|=p[z];}Xb l=Xf?b:a,h=Xf?c:b;Y0=Xf?a:b;k<(Xf?b:c);k++)Ch(Xw)Xb p Yg,t Yg,n=0,f=0;Yq spread=extendC&&Ux(16)<extendC;Zc Q6=-1;Zb d=0;d<h-l;d Hg k=Xf?l+d:h-d-1,x=Xw;Yq force=keep[x>>6]>>(x&63)&1 Zq!force&&spread&&k==Q6){force=Kk Ch(x);Vf force Y7 n>=maxBlock)Yc t[n++]=x;if(spread&&(
(Xf?Vz[x]:Ui[x])>1))Q6=k+(Xf?1:-1)Lt p[a+f++]=x;Vf!n||!f)Yc if(Xf){Bk(Lv+a,Lv+b,p+a+f);Bk(t,t+n,p+c-n)Lt{Tf(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Bk(Lv+b,Lv+c,p+a+n)Wn dg=0,de=0,Vl=-w.Vu(m),u=Uf(a-1),v=u;ll po=Yn[a],dc Qw i=a;i<=c;i Hg x=i==c?Uf(c):p[i],y=Uf(i);Zi j=sr(u,x),k=sr(v,y);dg+=Zc(j&Ve-Zc(k&Ve;de+=Zc(j Vr-Zc(k Vr;u=x;v=y;if(i==c)Xi Zc d=Wy(x,i)Zq d>8)Yc Vl+=d*w.U6[x];dc+=(po-Yn[Z5[x]])*L4[x];po+=O[x];Vf H9+dc>B||dg*Kh*Yh-de*2e-6-Z2*dc*Xy+Jp<=Zw*Vl)Yc Bk(p+a,p+c,Lv+a);s.W6(a,c-1);H9+=dc;s.Gi+=dg;s.Ei+=de;s.T5);w.Te(s,m,Vl);Yr}Vh Bo[65536],therm,baseNoise;Vi lenG,keepG;Jc heatBath(Lb,Za Uu,Ul,Za&Wh Yb a=(U3&&Ux(4)Lm)?(Tt[Ux(U3)]]+1)%N:Ux(N)Xb Wp=Y1 N-a,Ux(16)<keepG?Vz[Z3[a]]:1+Ux(lenG))Xb b=a+Wp,V3[b-1],lo0=0,hi0=N-Wp;Zb i=a;i<b;i++Jd=Up];lo0=Xj lo0,Ka-i+a);hi0=Y1 hi0,Qi-i+a)Yz v:V7[u]Lr Vw<a)lo0=Xj lo0,Vw+1)Yz U0)if(Vw>=b)hi0=Y1 hi0,Vw-Wp);Vf lo0>hi0)Lp l=Uf(a-1),h=Uf(b);Z4 Xn=Ly){Zi z=sr(i,j);Zd Zc(z&Ve*Yh*Kh-Zc(z Vr*2.e-6;}Vn Q1=Z2*Xy*(Us),beta0=Z2*Xy*(Um)Vn c0=Xn(l,x)+Xn(y,h)-Xn(l,h)-Q1*Yn[a]+beta0*Yx[a];Zr Vq=Kc Vo;Za T=therm/Uu,ss=B4 Qo=-1;Za Z0=c0+T*baseNoise*Bo[Kc Vo]-Y1 2.e-3,Zw*8)Yz k=lo0;k<=hi0+Wp;k++Y7(k>=a&&k<=b)||(k<a?k:k-Wp)<lo0||(k<a?k:k-Wp)>hi0 Xt i=Uf(k-1),j=Uf(k)Vn z=Xn(i,x)+Xn(y,j)-Xn(i,j)-Q1*Yn[k]+beta0*Yx[k]Vn nx=Bo[(Vq+k)Vo]*T;if(z+nx>Z0)Z0=z+nx,Qo=k,ss=nx;Vf Qo<0)Yc V4=Y1 a,Qo);V1=Xj b,Qo)-1;Jh=Qo<a?a:b;Wo;Wh=Xj 0.,ss);Yr}Vi invK,invQ Yg[12],nr Yg;Yd Uq{Ya v Hg n=H7 Qf[12];Ye{if(Xc[Wd<-1e6 Ue x=Xc[Wd-Q1*Ci[u]Xb t=Y1 11,n)Zq n==12&&x<=Qf[11])Zf Y5 t&&x>Qf[t-1])Qf[t]=Qf[t-1],Tx[t]=Tx[t-1],t--;Qf[t]=x;Tx[t]=u;n=Y1 12,n+1);}nr[v]=n;}}Vi layers;Vh Tg,Lk,recovery;Vh weightR,limitR,pruneR,Th;Ze array<ll,3>oldKey[24];Vi W7;Vi tick,Bp;Vh caution;Vi dead B1;Vi nextK,stepK;Z6 Yu turn(Kx,Zh V8&m,Zc Xo Y7 w.U5){Vp;Zd Wn*p=Jv+V4,x=Tw<y){Qn(t,p,Y9*x)Qt,T8;Qn(p+y,Cf+y,p,Y9*x);Qn(p,t,Y9*y)Wn was=w.X9;w.X9+=Xo;Zc Xz=was?w.Y8[V4]:0;ll o=Yn[V4],r=Yx[V4]Yz k=V4;k<=V1;k Hg v=Xw;Z4&z=data0[v];Vw=k;Yn[W0=o+=z.o;Yx[W0=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Xc[k]=w.U6[v];w.D[k]=b*Xj 0,Xj l,h));w.Y8[W0=Xz+=w.D[k];Vf w.X9 Y7!was)fill(w.Y8+1,w.Y8+V4+1,0)Zq!was)fill(w.Y8+V1+2,w.Y8+N+1,Xz);Vk Xo)Y0=V1+2;k<=N;k++)w.Y8[k]+=Xo;}s.W5;}Jc Ti;Jc Ll(Kx,Zh V8&m,Za room,Ul,Zc Wq Y7 Wq==W7)Ti=Zp Zc Td=w.Vu(m);oldKey[Wq]={H9,s.Gi,s.Ei};Z4 no=[]Wl{Yc}Xb v=w.Vl(s,m,Td,no)Zq v==w.X7)Yc turn(s,w,m,v);room-=v*Zw;Zc cuts[3]={V4,V4+Tr-Jh,Tr}Xb g=-1;Za low=1e5;Y0:cuts)if(k&&k<N Yb x=Z3[k-1],y=Xw Lc Vn z=Ca-.002*((e Jk*Kh)-Ci[x]-Tb[y]Zq z<low)g=k,low=z;Vf g>0 Jd=Z3[g-1],v=Z3[g]Xb limit=Y1 J1[u],stepK)Xb n=Y1 invK,nr[v])Vn Z0=Wq?-Lk:0.,remain=H7 Bq=Wq?-Lk-limitR*Th:0.;Za ceiling=Wq?pruneR*Th:0.;V8 more,C5;Zc arg1=N,arg2=N;Zh Yq branch=Wq&&!Ti;Za Xu=Z0,K5=0.;Zc Jq=limit+n;Zc trials=Jq?nextK:B4 z0=0,Wp=1;Zc a0=Z3[g-1],b0=Z3[g];Zi Td=Zl[a0][b0]Yz t=0;t<trials;t+=2 Yb z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;Zc i=g,j=g;if(z<limit)j=Z5[C0[u*24+z]Vo];Y6 i=Z5[Tx[z-limit]]+1;Zc Jn=Wp Zq++z0==Jq)z0=0,++Wp;if(i==j||i==j+1 Xt a=Y1 i,j),b=Xj i,j)Xb xi=i==g?a0:Up-1],yi=i==g?b0:i==N?N:Up],xj=j==g?a0:j?Z3[j-1]:N,yj=j==g?b0:Z3[j];Zi one=Zl[xi][yj],two=Td+(i==g?Zl[xj][yj]:Zl[xi][yi]);ll po=Yn[i],pp=Yx[i],O2=Yn[j]-po,P2=Yx[j]-pp;Zc k0=i>j?Xj a+1,b-Jn):Xj 0,a-Jn),k1=i>j?Y1 b-1,a+Jn):Y1 N,b+Jn)Yz X3=0;X3<2;X3 Hg k=X3?k1:k0;if(k==a||k==b)Zf V8 h;Zc L=h.a=Y1 a,k),D=Xj b,k),C=h.b=a+b+k-L-D;h.c=D-1;if(L==V4&&D-1==V1&&C==cuts[1]Tv!w.U5&&(w.HIK[L]+D-C>
8||w.LOK[C]+C-L>8)Xt xk=k?Z3[k-1]:N,yk=k<N?Xw:N;Zi A=one+Zl[xj][yk]+Zl[xk][yi],Z=two+Zl[xk][yk];h.dGi=Zc(A&Xl-Zc(Z&Xl;h.dEi=Zc(A Jk-Zc(Z Jk;h.dC=(Yn[k]-po)*P2-(Yx[k]-pp)*O2;Za rem=room+h.dGi*Kh*Yh-Kq*h.dEi-h.dC*Z2*Xy;Zc d=w.Vu(h)Zq rem+Zw*d<=Bq Xt p=w.Vl(s,h,d,Xx z){Zd rem<=Zw*z+Bq;}H0 p==w.X7||rem<=Zw*p+Bq Ue Ki=room+deltaF(s,h,1,Z2)Vn K6=Ki-Zw*p;if(K6<=Bq)Zf array<ll,3>Wg{H9+h.dC,s.Gi+h.dGi,s.Ei+h.dEi}Xb ix=Wq;Y5 ix<=W7&&oldKey[ix]!=Wg)ix++Zq ix<=W7 Tv K6>0 Y7!Y2,h))Zf turn(s,w,h,p);Yr}{Z4 weak=Xx x,Zc y Y7 x==N||y==N)Zd 0.;Za q=Ci[x]+Tb[y]Lc;Zd q-Ca+.002*((e Jk*Kh);}Vn opt=Xj{weak(xi,yj),weak(xj,yk),weak(xk,yi)});K6+=Y1 ceiling,weightR*opt)Zq K6<=H4 Xt x=Z3[L],y=Z3[D-1]Zq tick-dead[x][y]<Bp)K6-=caution*Th;if(K6<=H4||!Y2,h)Tv K6>Z0 Y7 branch)C5=more,Xu=Z0,K5=remain;Z0=K6;more=h;remain=Ki;arg1=x;arg2=y;}Vk h.a!=more.a||h.b!=more.b||h.c!=more.c){C5=h;Xu=K6;K5=Ki;}Bq=Xj Bq,H4-ceiling);}}Vf more.b Y7 Ll(s,w,more,remain,Lw,Wq-1))Yr dead[arg1][arg2]=tick;if(C5.b&&!Ti){Ti=Kk if(Ll(s,w,C5,K5,Lw,Wq-1))Yr}}}V8 inv;inv.a=V4;inv.c=V1;inv.b=cuts[1];inv.dC=-Kl;inv.dGi=-Je;inv.dEi=-Jg;turn(s,w,inv,-v);Yc}Ys Survival{Zc H5=0,n Yg,X1 Yg;Yu Te(Yw){++H5 Qe Jd=Xw,v=Uf(k+1)Zq n[u]&&X1[u]==v)n[u]++;Y6 n[u]=1,X1[u]=v;}}Za Q7 Y3 J9 n[a]&&X1[a]==b?Y1 1.,Za(n[a])/Xj H5,1)):0.;}}U8;Ys Trellis{using U64=Zu;Ze V0 M=3841,H=8192,K=12288,J=4096;Ys Arc{J3 v,Q6;};Ys Front{Zc tail,Yt;Za score;};Ys Set{U64 Wg;Zc head;ll U9;U64 sig;};Ys Map{Set Wr[M+1]Xb Yv=B4 Qp[H]={};X5 Ws[4][J],Yt[4][M+1];Yu Wu){Yv=0;memset(Qp,0,sizeof(Qp));memset(Ws,0,sizeof Ws)Wn slot(U64 x){Zr g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Y5 Qp[g]&&Wr[Qp[g]].Wg!=x)g=(g+1)&(H-1);Zd g Wn Ch(U64 x,U64 sig=0 Yb&i=Qp[slot(x)]Zq!i){i=++Yv;Wr[i]={x,-1,0,sig}Yz Hr<4;b++H8&w=Ws[b][(sig>>(b*12))&(J-1)];Yt[b][i]=w;w=i;}}Zd i;}}tables[2];Front line[2][K];Arc choice Yg[K];X5 p[M]Yg;U64 Wg[512],Qy[M],tag Yg,K7[M]Xb n=B4 Br=3840;Za Xz=0.283,Yt=Xz;Trellis(){RNG r(93979)Yz z=0;z<512;z++){Wg[z]=(Kc&~511ull)|z;if(z<505)tag[z]=Kc&~(U64(J-1)<<((z&3)*12));}}Yu save(Yw,Za Vc Y7 Vc<Yt||n>=Br||n>=M-1)Zd;copy_n(Jv,N,p[n++]);Yt+=(.985-Xz)/Br;}Yu solve(Zk,Za Tj,Zc Wa=0,Za Z2=1.){copy_n(Jv,N,p[n])Xb r=n+1-Wa;Wb(Qy,r,0);Wb(K7,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->Wu);x->Wr[x->Ch(0)].head=0;u[0]={N,-1,0}Vn Wi=Yh*Kh;Za Z0=We;Zc end=-1,idx=-1;Za Wh=0;Z4 w=[&]Y3{Zi h=B9;Zd(h&Xl*Wi-(h Jk*Kq;}Xb by[M]Qe Y7!(k&3)&&Zv>Tj)Xi y->Wu)Yz j=0;j<r;j Hg v=p[j+Wa][k];Qy[j]^=Wg[v];K7[j]^=tag[v];by[j]=y->Ch(Qy[j],K7[j])Wn q=B4 ref=Xw,Q2=k?Z3[k-1]:N;Wh+=w(Q2,ref)T6[k]*L4[ref]*Xy*Z2;Zb h=1;h<=x->Yv;h++){Set&Q5=x->Wr[h]Zq Q5.head<0)Zf Zb Hr<4;b++)Zb t=y->Ws[b][(Q5.sig>>(12*b))&(J-1)];t;t=y->Yt[b][t]){U64 Xo=Q5.Wg^y->Wr[t].Wg;Zc z=Xo&511 Zq(z&3)!=b||z>=N||Xo!=Wg[z]||lo[z]>k||hi[z]<k Ue Ki=-1e30;Zc arg Qw i=Q5.head;i>=0;i=u[i].Yt Qh f=u[i].score+w(u[i].tail,z)Zq f>Ki)Ki=f,arg=i;}Ki-=Q5.U9*L4[z]*Xy*Z2;Set&to=y->Wr[t];to.U9=Q5.U9+O[z]Zq q>=K)Zf choice[k][q]={(J3)z,(J3)arg};v[q]={z,to.head,Ki};to.head=q;if(t==by[r-1]Yb X1=k+1<N?Z3[W0:N;Za f=Ki-Wh+w(z,X1)-w(ref,X1)Zq f>Z0)Z0=f,end=k,idx=q;}++q;}Vf!q)Xi Qg(Kb;Qg(x,y);Vf end<0)Zd;Z4 Cj=Z3;Y0=end;k>=0;k--H8 a=choice[k][idx];idx=a.Q6;Cj[k]=a.v;Vf X4(Cj)&&scoreF(Cj)>s.F()+We Y7 fullCost(Cj)<=B)s.Wu Cj),Yj Vk Z2<2.5&&Zv<Tj)solve(s,Tj,Wa,Z2==1.?1.5:2.5);}}};Ze Trellis net;Ys Flow{Zu known Yg[8]={};X5 Q6 Yg={},Lh Yg={}Xb periods=H7 turn=1.,nov=1.,response=1.,switched=-1.;Yu observe(Yw,Za Xp Yb dif=0,Ch=
0,dist=0 Qe Jd=Xw,v=k==H2?N:Z3[W0;Zu&Qp=known[u][v/64],h=Qb(v&63);dif+=v!=Q6[u];Ch+=!(Qp&h);Qp|=h;dist+=Y1 12,abs(Lh[u]-k));Lh[u]=k;Q6[u]=v;Vf++periods==1)Zd;Za z=dif+.03*N;turn+=.2*Cl(dif)/N-turn);nov+=.2*(Ch/z-nov)Vn movement=Vx dist/(9.*z)-(1.23-.46*Xp),-.55,.55);response=exp(0.5625*movement)Vn detect=nov;if(switched<0&&Xp<Tg&&Xp>=.18&&detect<0.07){switched=Xp;Tg=Xp;}}}Kz;Ys Pivot{Zc mode=1,extent=12,outer=5;Zc every=2048,C3=5;Za heat=.35,Xz=.28;Ys Option{ll Xa;Za Wg;Zc cut,K6,risk,Xo;};Ys List{Option a[16]Xb n,edge;Yu put(Option q Yb j=n++;Y5 j&&a[j-1].Wg<q.Wg)a[j]=a[j-1],--j;a[j]=q;}};Ys Pick{V8 m;Zc mid=0,Xo=H7 Xn=0,Wg=0;};Vh jitter(Za amp,Zr C2,Zc u,W3 amp*Bo[((C2^Zr(u*509+v))*0x9e3779b9u)H1];}Yq choose(Yw,Zh Zn&w,Zc h,Ul,Za Jp,Za scatter,Zr C2,Pick&Cj){List X2[41],Xf[41]Xb sizes[2]={};Vj Wi=Yh*Kh;Zh Yq clean=Bc+s.G>=1.;V9 f=Z3[h-1],t=Z3[h];Zr Bj=Zl[f][t]Yz X3=0;X3<2;X3 Hg n=X3?N-h:h;Z4 groups=X3?Xf:X2;Zb Q8=0;Q8<=Y1 n-1,extent);Q8 Hg i=X3?h+Q8:h-Q8;Zc u=X3?Up]:Up-1]Zq Wy(u,h-1+X3)>8||(!Q8&&mode==2))Zf Z4&q=groups[sizes[X3]];q.n=0;q.edge=u Zq!Q8)q.put({0,0,h,0,0,0});Y6 Zb Wp=1;Wp<=Y1 n-Q8,outer);Wp Hg c=X3?i+Wp:i-Wp;V8 m;V4=X3?h:c;Jh=i;V1=(X3?c:h)-1 Zq!Y2,m))Xi Zc Xo=w.Vl(s,m,w.Vu(m),[]Wl{Yc}H0 Xo==w.X7 Xt p=c?Z3[c-1]:N,d=c<N?Z3[c]:N;Zr Td=Zl[p][d]+Zl[Up-1]][Up]];Zr Li=X3?Zl[p][t]+Zl[Up-1]][d]:Zl[p][Up]]+Zl[f][d]Xb g=Zc(Li&Xl-Zc(Td&Xl,r=Zc(Li Jk-Zc(Td Jk;ll money=(Yn[Tr]T6 H3*(Yx[i]Bz[V4])-(Yx[Tr]Bz H3*(Yn[i]T6[V4]);q.put({money,g*Wi-r*Kq-money*Z2*Xy-Xo*Zw,c,g,r,Xo});Vf q.n)++sizes[X3];}}Zb Ub<sizes[0];a++)Zb Hr<sizes[1];b++H8&x=X2[a];Z4&y=Xf[b]Xb u=x.edge,v=y.edge Zq(u==f&&v==t)||(mode==3&&u!=f&&v!=t))Zf Zr e=Zl[Wd Xb g=Zc(e&Xl-Zc(Bj&Xl,r=Zc(e Jk-Zc(Bj Jk Vn Wt=g*Wi-r*Kq+Jp;Za noise=jitter(scatter,C2,Kb Vn Ke-1.e-12;Z8<x.n;i++H8&l=x.a[i]Zq clean&&l.Wg+y.a[0].Wg<cutoff)Xi Xg<y.n;j++H8&z=y.a[j]Zq clean&&l.Wg+z.Wg<cutoff)Xi V8 m;V4=l.cut;V1=z.cut-1;Jh=Km+1;m.j=Vw;Je=g+l.K6+z.K6;Jg=r+l.risk+z.risk;Kl=l.Xa+z.Xa;Zc Xo=l.Xo+z.Xo;Za d=Uc,1,Z2)-Zw*Xo;if(d+Jp<=0 Ue X9=d+Jp+noise;if(X9>Cj.Wg)Cj={m,h,Xo,d,X9},Ke-1.e-12;}}}Zd Cj.mid!=0;Ck apply(Kx,Zh Pick&Cj H8&m=Cj.m;Zc h=Cj.mid;Z4 b=Lv Zq Jh<h)rotate(b+V4,b+Jh,b+h)Zq m.j>h)rotate(b+h,b+m.j,b+Tr);T9 s.W5;w.Te(s,m,Cj.Xo);}Yq drive(Kx,RNG&r,Za Uu,Ul Yb h=1+Ux(H2)Zq U3&&Ux(8)<C3)h=Y1 H2,Tt[Ux(U3)]]+1);Pick a;Zr C2=Kc Zq!choose(s,w,h,Lw,coins[C2&4095]/Uu,heat/Uu,C2,a))Yc apply(s,w,a)Zq!w.X9)Yj Yr}};Yd refreshValues(Yw){Zb Ub<N;++a){B7=-1e9;Zb c:X6[a])B7=Xj B7,sv(a,c)*Yh Ur(a,c)-Tc*Tb[c]);}Ck mirror(Kx,Zr Zs){Be=!Be;Qg(O,L4);Qg(V7,Ky);Qg(L5,L6);Tf(topo.Ym,topo.Qk);Vv Yb l=lo[i];lo[i]=H2-hi[i];hi[i]=H2-l;Cc};Qg(Ci[i],Tb H3;xc[i]=0;Xg<i;j++){Qg(SR[i*N+j],SR[j*N+i]);Qg(Lj[W4,Lj[j]H3;Qg(tax[W4,tax[j]H3;Qg(Xc[W4,Xc[j]H3;Qg(dead[W4,dead[j]H3;}}Zb t=0;t<Ql;t Hg a Yg;Wb(a,N,-1);Yf Yb Qu[t]Zq v>=0)a[v]=u;}Ye Y4.Yt[u][t]=a[u];}Y4.B5;Z4 flip=[&](Zo&x){Tf(x.p.Ym,x.p.Qk);x.W6(0,H2);};Qg(Vz,Ui)Zq U8.H5){Survival tmp{};tmp.H5=U8.H5;Wb(tmp.X1,N,-1)V6 a Hg b=U8.X1[a]Zq b>=0)tmp.X1[b]=a,tmp.n[b]=U8.n[a];}U8=tmp;Vf Kz.periods Yb Td Yg;Wb(Td,N,N)V6 a++){Td[Kz.Q6[a]]=a;Kz.Lh[a]=H2-Kz.Lh[a];}copy_n(Td,N,Kz.Q6)V6 a++){Kz.known[a][N/64]&=~(Qb(N%64))Yz Hr<a;b++H8&x=Kz.known[a][b/64];Z4&y=Kz.known[b][a/64]Zq((x>>(b%64))^(y>>(a%64)))&1)x^=Qb(b%64),y^=Qb(a%64);}}}flip(s);flip(K4);w.Wu s)Qe)w.Y8[W0=w.Y8[k]+w.D[k];Z8<Hk;i++)Tf(net.p[i],net.p[i]+N)Xb lower Yg,upper Yg;Yf Yb a=Ka,b=Qi Yz v:V7[u])a=Xj a,Vw+1)Yz U0)b=Y1 b,Vw-1);lower
[u]=a;upper[u]=b;}Vj local=.47,dis=.65,Xa=.72;Ye V5(Xc[Wd>-100. Yb i=Km,j=Vw;Z4 penalty=Xx a,Zc k,Zc d Yb Qo=k-(d<k)Vn charge=Za((Yn[k]T6[d])*L4[a]-(Yx[k]Bz[d])*O[a])*Xy;Zc Jn=Xj 0,Xj lower[a]-Qo,Qo-upper[a]));Zd Xa*Vx charge,-.4*Th,2.*Th)+dis*Th*Y1 1.,.24*Jn);}Vn fee=Y1 penalty(u,j,i),penalty(v,T7,j));Xc[Wd=sv(Kb*Yh-Kw(Kb-.075*Ts-local*(fee+Th*.55*abs(i-j)/N);}Jl;Jx;}Ze V0 archEvery=32,archLen=5;Ze constexpr Za archStart=.29,archHeat=1.3;Jc arch(Kx,RNG&r,Za Uu,Ul Jd=Ux(N)Zq U3&&Ux(3)Lm)u=BADA[Ux(U3)]Xb v=Lx[Ux(32)]Vo;if(Ux(3)Lm&&nr[u]){v=u;u=Tx[Ux(Y1 nr[v],5))]Wn b=Km+1,c=Vw Zq b+2>c)Lp l=Y1 b,1+Ux(archLen)),q=Y1 N-c,1+Ux(archLen)H0 Ux(2))l=Ui[u]Zq Ux(2))q=Vz[v]Xb a=b-l,d=c+q;if(a<0||d>N)Lp lo0=Xj{b+1,Ka-4,V2-5}),hi0=Y1{c-1,Qi+6,Vs+5}H0 hi0<lo0)Yc ll L=Um,R=Yn[d]T6[c],P=Us,Q=Yx[d]Bz[c]Xb V3[d-1],i=a?Z3[a-1]:N,j=d==N?N:Z3[d],f=Z3[b],t=Z3[c-1];Zr Ch=Zl[i][f]+Zl[t][j]+Zl[Wd;Zr sub=Zl[i][x]+Zl[u][f]+Zl[t][v]+Zl[y][j]Vn temp=archHeat/Uu;Za Z0=0;Pivot::Pick Cj;Zb h=lo0;h<=hi0;h Hg k=Z3[h-1],z=Z3[h];Zr A=Ch+Zl[k][x]+Zl[y][z],B0=sub+Zl[k][z];V8 m;Ty=b;m.j=c;V1=d-1;Je=Zc(A&Xl-Zc(B0&Xl;Jg=Zc(A Jk-Zc(B0 Jk;Kl=(Yn[h]T6[b])*P-(Yx[h]Bz[b])*L+(Yx[c]Bz[h])*R-(Yn[c]T6[h])*Q;Za K5=coins[Kc&4095]*temp;Za raw=Je*Yh*Kh-Jg*2.e-6-Kl*Z2*Xy+K5;if(raw+Zw*w.Vu(m)<=Z0)Zf V8 p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;Z4 no=[]Wl{Yc}Xb X2=w.Vl(s,p,w.Vu(p),no)Zq X2==w.X7 Xt Xf=w.Vl(s,p2,w.Vu(p2),no)Zq Xf==w.X7 Ue Xo=Uc,1,Z2)+K5-Zw*(X2+Xf)Zq Xo<=Z0||!Y2,p)||!Y2,p2))Zf Z0=Xo;Cj={m,h,X2+Xf,Xo,Xo};Vf!Cj.mid)Yc Pivot::apply(s,w,Cj)Zq!w.X9)Yj Yr}Ys Drift{J3 lag[32]Yg;Zc at=H7 ema=-1;Za observe(Yw,Zc n,Za goal,Zc Kp,Za Tk,Za Q1 Yb different=0,index=at++%n;Vv Jd=Up],v=Uf(T7);different+=lag[index][u]!=v;lag[index][u]=v;Vf at<=n)Zd 1.;Za Bs=(different+.05*N)/(Kp+.05*N)Vn ref=(N*(1.-exp(-Tk*8192*n*.46/N))+.05*N)/(goal+.05*N)Vn rel=Vx Bs/ref,.35,2.5)Zq ema<0)ema=rel;ema+=.17*(rel-ema);Zd pow(ema,Q1);}}drift;Yd anneal(Zk,X8,Lo,Za heat=Uh,Za mu0=Bd Y7 heat>.5&&N>=50)K3(Qm+s.G));Vj curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;V9 mode=1,Yy=4,C3=6;Vj factor=2.09,initprice=0.71,pEnd=0.747;scan=2;term=.6;Za qq=1./L9;Jo=29000/(qq*100+.002);U1){xc[i]=0;Xg<N;++j)Lj[W4=Zc(Jo*(qq*sv(i,j)-Kw(i,j)));}Jo*=Xy;Vj live=0.874,kept=1.4,rho=.27,K1=.05;Za ema=-1;Zc hist Yg;Vv)hist[Up]]=Uf(T7);V9 chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Za&d:Bo Qh u=(Zt(1048576)+.5)/1048576.;d=-log(-log(u));}weightR=.9;limitR=.5;pruneR=.7;Th=Un;layers=7;recovery=2.18;nextK=30;stepK=5;Tg=.34;Vj grantW=0.76,gateW=1,radiusW=1.5;V9 freq=8;caution=.6;Bp=17;Vj lose=2.52;invK=stepK;if(invK&&N>=50)Uq Vn Xp=0;Vj ramp=lose*1.875,pivot=.018;V9 liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Z8<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP=5;conf=1.5;Q2=.06;rent=.05;Zh Yq adapt=N>=20,Xq=heat>0.5;if(Xq){Ql=Y4.slot=0;Wb(Vz,N,1);Wb(Ui,N,1);}Za Vg=0.001+38.0*Y1 0.01,Yh)Vn T0=adapt?Vg*(Xq?0.38:0.135):heat*C4(s,Vb,1)Vn Tend=adapt?Vg*0.055:T0*1e-4;Za Uu=Uh/T0,adj=Bd;long X1=H7 Xz=Zv,invDur=Uh/Xj 1e-9,Z1-Xz);Yj long Uv=0,Vd=0;Zn Hz;Zo peak;Za K8=-Z9;Zc arcs=0 Zj Zh Z4&Qp:Ky)arcs+=Zc(Qp Yl);Zh Zr Zs=N<50?0u:(4*arcs<N?6:13);V9 fq=15-mode;if(Zs)initQ(Zs);Yq H6=Hl&&H9<=B;if(H6){Wb(Hz.U6,N,4);Hz.Wu s);Hz.U5=Kk Ye if(Ka||Qi!=H2)Hz.U5=Zp}Za control=Uh;Zc Wj=0;Vj extra=(Hl)?initialExtraPrice(s):Bd;Za Zw=Bd,Z2=Uh;Z4 Tl=[&](){H6=Zp if(!Wz)Zd;Z4 p=Qz(Z3)Zq X4(p)&&Ut<=B)s.Wu p);Y6 s=K4;Wz=0;Yj}Vn
Jr=.625;Za Tm=.45;Za wave=.32,wake=H7 Q7=1.;Zc Wt=B4 pairA Yg,pairB Yg,paid Yg,np=0;Z4 clearWave=[&](Y7!Q4)Zd;Z8<np;i Hg a=pairA[i],b=pairB[i];SR[a*N+b]-=Zr(paid H3<<17;B9-=Zr(paid H3<<19;}Q4=Zp L3.T5 H0!Wz)Yj Zc broken=0;Z8<np;i++)broken+=Z5[pairA[i]]+1!=Z5[pairB[i]]Zq np)Q7=Vx Q7*exp(.45*(.45-Za(broken)/np)),.4,3.);np=0;};constexpr Za sens=.92,goalTune=1.1,startLag=.28;V0 tau=15;Ze Pivot dual;RNG K9(Vb.s^0xabb195c18ULL)Zj;;Vd++Y7(Vd&255)Lm Qh t=Zv;tick=1+Bp+Zc(Vd>>10)L2*invDur;Xp=Vc;if(Q4&&(Vc>=wake||Vc>=Tm||Vc>=Jr||Vc>=.965))clearWave(H0 H6&&!Q4&&Vc>=wave&&Vc<.925&&Vc+.01<Tm&&Vc+.009<Jr){wave=Vc+.026;wake=Vc+.005;Wt=U3?Tt[K9.Zy(U3)]]:K9.Zy(N)Xb amount=Vx Zc(Q7*1.8e6/Uu),60,520)Yz k=1;k<N;k Hg a=Z3[k-1],b=Xw Zq Bl[a]<7||K9.Zy(3+Y1 24,abs(Wt-k)*30/N))Ue Cz=Ci[a]+Tb[b]-B8+Kw(W1 Zq Cz<-.55*Th)Zf pairA[np]=a;pairB[np]=b;paid[np++]=amount;SR[a*N+b]+=Zr(amount)<<17;B9+=Zr(amount)<<19;}Q4=Kk L3.T5);Vf H6&&Vc>=Tm&&Vc<.956&&!(Vd&16383)){Tm+=.25;mirror(s,Hz,Zs);K8=-1e20;Z4 invert=[](Z4 Qp Yb Q6 Yg;Wb(Q6,N,-1);Vv)if(Qp[i]>=0)Q6[Qp[i]]=i;copy_n(Q6,N,Qp);};invert(hist);Yk<Y1 tau,drift.at);k++)invert(drift.lag[k]);Vf H6&&Vc>=archStart&&!(Vd&(archEvery-1)))Xg<Xj 1,256/archEvery);j++)Uv+=arch(s,Hz,Vb,Uu,Lw)Zq H6&&dual.mode&&Vc>=dual.Xz&&Vc<.982&&!(Vd&(dual.every-1))&&dual.drive(s,Hz,K9,Uu,Lw))++Uv;if(Hl&&Vc>=.08+U8.H5*.15)U8.Te(s)Zq Hl&&!(Vd&16383))Kz.observe(s,Vc)Zq Hl Y7!Hk&&Vc>=net.Yt){K3(Yh);Jl;}net.save(s,Vc);Vf Hl&&Vc>=Jr&&Vc<.975&&!Uz){Jr+=.085;Zo b=K4;Za f=U4;net.solve(b,Z1,Xj 0,Hk-960)H0 U4>f+We&&U4-s.F()+Zw*Wz>(Z2-1)*(K4.Xa-H9)*Xy){s=K4;if(H6){Wz=0;Hz.Wu s);}}Vf N>=20&&(Vd&16383)Lm Y7!Vd||(Vd&Ve==0)Jx;Vf Zs Y7 Cp)updateCoalitions(s,Vb)Zq Xq&&(Vd&4095)Lm Qh f=s.F(H0 f>K8){peak=s;K8=f;Vf(Vd&Ve==0){Y4.save(peak);K8=-Z9;}Vf(Vd&511)Lm Jd=Jf Vd>>8)%N);rerank(s,u);rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,Zs);fillQ((u+1)%N,Zs);Vf Xq)Z2=Uh+initprice*extra*Xj Bd,Uh-Vc/pEnd);Vk mu0>Bd)Z2=Uh+mu0*Xj Bd,Uh-1.2*Vc);Vf H6 Qh u=Vc/stopsoft;if(u>=Uh)Tl();Y6{if(Vd&&!Wz)++Wj;if(Vd&&Cp){control=Vx control*exp(.10*(CH*.18-Wj/32.0)),.04,4.0);Wj=0 Zq!Hz.U5&&(Vd Vo)Lm)Hz.adjust(s);}Zw=Vg*.075*.25*control*pow(2.0/.075,u*u);}Vf adapt&&Vd&&Cp Qh rate=(Uv-X1)/8192.0;Za decay=Zs&&Xq?fade:0.01;Za Tk=factor*(Zs?1.2:Uh)*(Xq?0.019:0.003)*pow(decay,Vc*(1+curve*(1-Vc))*cooldown)Xb changes=0;Vv Yb&h=hist[Up]],v=Uf(T7);changes+=h!=v;h=v;}Za goal=N*(1-exp(-kept*Tk*8192/N))Vn Bs=changes/(goal+.02)Zq Hl){Bs*=Kz.response;if(Vc>=startLag)Bs*=goalTune*drift.observe(s,tau,goal,changes,Tk,sens);Vf ema<0)ema=Bs;ema+=(Bs-ema)*rho;Za step=Vx-K1*log(.025+live*ema+(1-live)*rate/(Tk+1e-6)),-.06,.06);adj=Vx adj+step,-1.8,Uh);X1=Uv;}Uu=Uh/(T0*pow(Tend/T0,Vc)*exp(adj));}Lk=recovery/Uu;V8 m;Za Wh=-1;if(Zs&&Vd%GRate==0 Y7!heatBath(Jw,Uu,Z2,H6?Zw:0,Wh))Zf}Vk Zs&&(Vb.s>>60)<(Zr)mode Y7!((Vb.s&7)?braid(Jw,Yy,C3):four(Jw,Yy,C3)))Zf}Vk Zs&&Jf Vb.s>>60))<mode+fq Y7 Wl(Vb.s>>48&15)<chance Y7!fan(Jw,Uu,Lw*Y1 10,Wz),Wh))Zf}Vk!quick(Jw))Zf}Vk!propose(Jw,Zs)Ue d=Uc,1,Z2)Zq H6 Yb Td=Hz.Vu(m)Vn Jp=Hy;Z4 rescue=[&]Cl bump Y7 Xv||Xp<pivot)Zd;Za grant=Jp*(lose+Xp*Xp*ramp)Zq Xp>=Tg+.01&&d+grant<=bump&&Jf Vb.s>>34)&15)<freq Y7 d+grant+radiusW*Th<=bump)Zd;Z4 Cz=[&]Y3{if(a<0||b>=N)Zd 0.;Zc V3[b]Lc;Zd Ci[x]+Tb[y]-Ca+(e Jk*Kq;}Vn opt=Xj{Cz(V4-1,Jh),Cz(V1,V4),Cz(Jh-1,Tr)});grant=gateW*grant+grantW*opt;Vf d+grant>bump&&Y2,m)){W7=Xp>=Tg?layers:0;if(Ll(s,Hz,m,d+Jp,Lw,W7)){++Uv Zq!Wz)Yj}}}Zq d+Jp+Zw*Td<=0){
rescue(0);Zf}Z4 U7=Xx x){Zd d+Jp<=Zw*x;}Xb Xo=Hz.Vl(s,m,Td,U7)Zq Xo==Zn::X7||U7(Xo)Y7!Xv&&Xp>=pivot Yb z0=Z3[V4],z1=Z3[Jh]Xb pay=Hz.U5?0:Hz.Xc[V4]*Hz.Xd(z0,V4+Tr-Jh)+Hz.Xc[Jh]*Hz.Xd(z1,V4);rescue(Zw*(pay-Td));}Zf Vf!(Xv==2?fourPrec(W2:Xv?K2(W2:Y2,m))Y7!Xv&&Zc(Vb.s>>50&15)<liftR&&lift(s,m,Hz,Jp,Lw,Vb)){Uv++Zq!Wz)Yj}Zf Vf!Xv)turn(s,Hz,m,Xo);Y6{Vp;Hz.Te(s,m,Xo);}}Y6{if(d<0&&d+(Hy)<=0 Tv!Q3(W2)Zf Vp;}Uv++Zq!Wz&&(d>0||H6||Z2!=Uh)&&H9<=B)Yj}clearWave();Tl();Yj U3=0;}Ze uint16_t J4 B1;Vi Vm=0;Yd buildNetEdges(Y7!Hk){Vm=0;Zd;}U1)memset(J4[i],0,sizeof(uint16_t)*N)Yz r=0;r<Hk;++r){Zh X5*Qp=net.p[r];Yk+1<Hn)J4[Qp[k]][Qp[W0]++;}Vm=Hk;}Ln J5 Y3{if(a<0||b<0||a>=N||b>=N||!Vm)Zd Bd;Zd Y1 Uh,Za(J4[a][b])/Vm);}Ys Band{using U64=Zu;Ys Kj{U64 a,b;Kj operator&(Kj x)J9{a&x.a,b&x.b};}Kj operator|(Kj x)J9{a|x.a,b|x.b};}Yu mark(Zc k){(k<64?a:b)|=Qb(k&63);}Yu del(Zc k){(k<64?a:b)&=~(Qb(k&63))Wn Ws()J9 a?Xm(a):64+Xm(b)Wn pop(Y7 a Yb i=Xm(a);a&=a-1;Zd i Wn i=Xm(b)+64;b&=b-1;Zd i;}Yq has(Zc k)J9((k<64?a:b)>>(k&63))&1 Wn Yv()J9 Bt(a)+Bt(b);}operator Yq()J9 a||b;}};Ze Kj Y8(Zc i){Zd{i<64?(Qb i)-1:Hh,i<=64?0ULL:(Qb(i-64))-1};}Ze V0 M=128,H=1<<16,W=1024,K=24;Ys Job{Zc at,to,early,late,Q5,X1,Wp,Z1;ll o,p;Kj V7,pref;};Ys Line{Kj rem,due;Zc tm,X1;Zr hash;Za Xn;};Ys Ed{Za raw,f;Zr code;Zc src;J3 J6;};Ys Back{J3 father,J6;}Xb Yy=244,degree=15,Jq=112,cap=6;Za W8=1.;Za fee=0.188,noise=.044,alpha0=.24,disp=.12;Zc cutbin[W*(K+8)]Vn margin=.11,bins=126;Za noise0[4096]Vn wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Yg={}Xb tries=5,land=2;Za breadth=1.04,capRange=.6,wide=1.4;Hq>select(B6 Yb n=Y1{N,126,Jq/2+Zt(Jq)}H0 Qd>=chance Yb Xz=Zt(N-n+1)Zq Zt(5)Lm)Xz=Zt(2)?0:N-n;Wb(brk,N,1);Zd{Xz,Xz+n}Wn Yv=Y1 land,(n+10)/11)Vn Ha=Un,cash Yg,Ki Yg;Zc Kr Yg,Wt[2]Xb X2=N,Xf Qw i=1;i<N;i Hg a=Up-1],b=Up]Vn ev=B8-Kw(W1;cash[i]=(ev-grip*(Ci[a]+Tb[b]))/Ha+mix*(Vm?J5(W1:U8.Q7(W1);Kr[i-1]=i;}cash[0]=.5;Za g=1.e6;Zc Ws=Zt(N),Xu=Zt(N)Yz r=0;r<tries;r Hg i=1+Zt(H2),a=Up-1]Xb num=Y1 J1[a],14)Zq!num Xt u=X6[a][Zt(num)]Xb j=Km Zq!j||abs(j-i)<n/6||abs(j-i)>capRange*N Ue b=cash[i]+cash[j]+(Ci[a]+Tb[u]-sv(a,u)*Yh+Kw(a,u))/Ha;if(b<g)Ws=i,Xu=j,g=b;}Wt[0]=Ws;Wt[1]=Xu;Za fuzz=wobble*(.5+Qd)Vn w=wide*Y1 N,Xj n,Zc(n*(1+Qd))))Yz i=1;i<N;++i Yb d=N;Xg<Yv;j++)d=Y1 d,abs(i-Wt[j]))Vn z=(d*Yv-.42*n)/w;Za near=z;Ki[i]=near+breadth*cash[i]-fuzz*Bo[Va Vo];brk[i-1]=0;}J2(Kr,Kr+n-1,Kr+H2,[&]Y3{Zd Ki[a]<Ki[b];});Yk<n-1;k Hg i=Kr[k];X2=Y1 i,X2);Xf=Xj i,Xf);brk[i-1]=1;}X2=Xj 0,X2-1);Xf=Y1 N,Xf+1)Zq X2<n/6)X2=0;if(N-Xf<n/6)Xf=N;Zd{X2,Xf}Wn Hb=0,tab[H]={},loc[H],own Yg,Q9[M],Uj;Zr Wg[M]Vn Xn[M][M],share[M],Q2[M],Wi,Ha;ll po[M],pp[M]Xb pi[M];Job J6[M];Ed C1[W*(K+8)];Line X0[W],after[W];Back route[M][W];Band(){RNG gen(212733)Zj Z4&x:Wg)x=gen.Yt();}Za w Y3 Zh{Zi e=B9;Zd(e&Xl*Wi-(e Jk*Kq;}Yu prepare(B6,Zc l,Zc r,Yq T4){Ha=Un;Wi=Yh*Kh;Zc m=0;Wb(own,N,-1)Yz i=l;i<r;Yb j=T7;Y5 j<r&&!brk[j-1])++j;Job&z=J6[m++];z.at=i;z.to=j;i=j;}Uj=m;if(T4)Tf(J6,J6+m);po[0]=pp[0]=pi[0]=0;Z8<m;i++H8&z=J6[i]Xb a=z.at,b=z.to;Zc low=0,K8=N;Wm Jd=Xw;own[u]=i;low=Xj low,Ka-k+a);K8=Y1 K8,Qi-k+a);}z.Wp=b-a;z.early=T4?r-K8-z.Wp:low-l;z.late=T4?r-low-z.Wp:K8-l;z.o=Um;z.p=Us Zq T4)Qg(z.o,z.p);z.Q5=Z3[T4?b-1:a];z.X1=Z3[T4?a:b-1];po[T7]=po[i]+z.o;pp[T7]=pp[i]+z.p;pi[T7]=pi[i]+z.Wp;Q9[i]=i;}sort(Q9,Q9+m,Ly){Zd J6[i].late<J6[j].late;});Z8<m;i++)J6[Q9[i]].Z1=i;Zc Vu=l?Z3[l-1]:N,Yt=r<N?Z3[r]:N;J6[m].X1=T4?Yt:Vu;J6[m].Q5=T4?Vu:Yt;Z4 arc=[&]Y3{Zd T4?w(b,a):w(W1;}Yz Ub<=m;a++Jd
=J6[a].X1,b=a==m?0:a+1,v=J6[b].Q5;Za z=arc(Kb;Q2[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(T4?Tb[u]-Ci[v]:Ci[u]-Tb[v]))+alpha0*(T4?Tb[u]:Ci[u]));}Z8<=m;i++){Job&d=J6[i];d.pref={};d.V7={}Zq i<m)Y0=d.at;k<d.to;k Hg v=Xw Yz a:(T4?Ky[v]:Cn)Lr own[a]>=0&&own[a]!=i)d.V7.mark(own[a]);}Za Qf[K]Xb nn=0,ind[K]Xb k=i==m?0:T7;Xg<=m;j++Qh Vl=arc(d.X1,J6[j].Q5)-Q2[j]+share[j?j-1:m]-share[i];Xn[W4=Vl/Ha;if(Vm&&j!=m&&j!=i&&j!=k Qh ns=T4?J5(J6[j].Q5,d.X1):J5(d.X1,J6[j].Q5)Zq ns>0.01)Vl+=0.12*Ha*ns;Vf j==m||j==i||j==k Ue z=Vl-disp*Ha*(.014*abs(pi[k]-pi[j])+.2*Y1 4,Xj{0,J6[j].early-pi[k],pi[k]-J6[j].late}))H0 nn==degree&&Qf[nn-1]>=z Xt t=Y1 nn,degree-1);Y5 t&&Qf[t-1]<z)Qf[t]=Qf[t-1],ind[t]=ind[t-1],--t;Qf[t]=z;ind[t]=j;nn=Y1 nn+1,degree);}Xg<nn;j++)d.pref.mark(ind[j]);}}Yu scan(Zk,X8,Zc l,Zc r,Yq T4,Za Tj){prepare(s,Vb,l,r,T4)Xb m=Uj;Line*x=X0,*y=after;x[0]={Y8(m),Y8(m),0,m,0,0}Xb n=1,Z0=-1,ix=H7 K8=1.e-12,low=-1.;Zc owner=0,id0=-1;Za ev=fee*Ha*(.4+1.2*Qd),eta=noise*Ha*1.7*Qd Vn inv=W8*Xy/Ha;ev/=Ha;eta/=Ha;Z8<4096;i++)noise0[i]=eta*Bo[Va Vo];Yk<m&&n;k++Y7!(k&3)&&Zv>Tj)Xi Zc num=0;Hb++Xb C6[256]={}Vn floor=low-margin;Kj suffix={~Y8(k+1).a&Y8(m).a,~Y8(k+1).b&Y8(m).b}Yz j=0;j<n;j++H8&t=x[j];Kj a=t.rem;Zc w=Q9[t.due.Ws()],expires=J6[w].late,at=t.tm;if(expires<at Xt v=t.X1;Kj heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Xb gaps=heads.Yv();Kj Ks=(heads|J6[v].pref)&a;Zc Bj=heads.Ws(H0 Bj+1<m&&a.has(Bj+1))Ks.mark(Bj+1)Zq expires==at)Ks={},Ks.mark(w);Y5 Ks Yb i=Ks.pop();Z4&z=J6[i]Zq z.early>at||z.late<at||(i!=w&&expires<at+z.Wp)||(z.V7&a)Xt g=gaps+Zc(i&&a.has(i-1))+Zc(a.has(T7))-1;if(g>cap)Zf ll C=0;if(i!=Bj){Kj b=a&Y8(i);Y5 b Jd=b.Ws()Xb e;if(u<64){U64 Qy=(~b.a)&(Hh<<u)Zq Qy){e=Xm(Qy);b.a&=(Hh<<e)Lt{e=64;b.a=0;}}Y6{U64 Qy=(~b.b)&(Hh<<(u-64));e=64+Xm(Qy);b.b&=(Hh<<(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Za d=t.Xn+Xn[v][i]-C*inv;Kj tail=a;tail.del(i)Zq tail.a==suffix.a&&tail.b==suffix.b Qh Xa=d+Xn[i][W0 Zq Xa>K8)K8=Xa,Z0=k,owner=j,id0=i;}Zr h=t.hash^Wg[i]Xb b=(h+Wg[i]*13585u)H1;Za fit=d-ev*g+noise0[Va&4095]Zq fit<floor&&n>Yy/2&&h!=0 Xt e;if(tab[b]==Hb&&C1[loc[b]].code==h&&C1[loc[b]].J6==i){e=loc[b]Zq d<=C1[e].raw)Zf C6[cutbin[e]]--Lt tab[b]=Hb,loc[b]=e=num++Xb bin=84+Zc(Vx(fit-low)*bins,-84.,171.));C6[bin]++;cutbin[e]=bin;C1[e]={d,fit,h,j,(J3)i};}}Zc cap=Yy,Hc=255;Y5 Hc>0&&cap>C6[Hc])cap-=C6[Hc--]Zq num>=Yy)low+=(Hc-84)/bins;Y6 low=Xj-2.5,low-.2);n Qw Ub<num&&n<Yy;a Hg b=cutbin[a]Zq b<Hc||(b==Hc&&--cap<0)Xt j=n++;Z4&c=C1[a]Xb i=c.J6;Z4&z=J6[i];Z4&t=y[j];t=x[c.src];route[k][j]={(J3)c.src,(J3)i};t.Xn=c.raw;t.rem.del(i);t.due.del(z.Z1);t.tm+=z.Wp;t.X1=i;t.hash=c.code;}Qg(x,y);Vf Z0>=0 Yb ids[M];ids[Z0]=id0;ix=owner;Y0=Z0-1;k>=0;k--H8 z=route[k][ix];ids[k]=z.J6;ix=z.father;}Z4 p=Z3;Zc a=T4?r-pi[Z0+1]:l;Yk<=Z0;k++H8&z=J6[ids[T4?Z0-k:k]]Yz j=z.at;j<z.to;j++)p[a++]=Z3[j];Vf!X4(p))Zd;if(Ut>B)W8=Y1 32.,W8*1.35);Y6{W8=Xj 1.,W8*.91)Zq scoreF(p)>s.F()+1.e-12)s.Wu p),Yj}}}Yu apply(Zk,X8,Za Tj){Y5 Zv<Tj H8[l,r]=select(s,Vb)Xb a=r-l;scan(s,Vb,l,l+a,Zt(2),Tj);}}};Yd polish(Zk,Lo){Z7>firstSucc(N),lastPred(N);Yq Hd=Kk Y5 Hd&&Zv<Z1){Hd=Zp Zb Ub<N&&Zv<Z1;a++)Zb Wp=1;Wp<=4;Wp++)Zb dir=0;dir<2;dir++)Zb d=1;d<N;d++){V8 m;Xv=0;if(dir==0){Ty=a+Wp;V1=Jh+d-1 Lt{Jh=a;V1=a+Wp-1;V4=a-d;Vf V4<0||V1>=N||Jh>V1)Xi Wo Zq Uc,1)>We&&Q3(W2){Vp;Hd=Kk}Vf Zv>=Z1)Xi U1 Yb fs=N,lp=-1;By:Ky[Up]])fs=Y1 fs,Vw)Yz u:V7[Up]])lp=Xj lp,Km);firstSucc[i]=fs;lastPred[i]=lp;}Zb Ub+2<N&&Zv<Z1;++a Yb x=
Z3[a],cMax=Y1{H2,hi[x],firstSucc[a]-1})Yz c=a+2;c<=cMax;++c Yb y=Z3[c]Zq lo[y]>a||lastPred[c]>=a)Zf V8 m{};Xv=1;Ty=-1;V1=c;deltaSwap(W2 Zq Uc,1)>We&&Ta(W2){Vp;Hd=Kk Xi}}}}Yj}Yd Qj(Zo&W9,Qs&Wf){Zo Qa;Qa.Wu Wf);Yq improves=W9.Xa>B?Qa.Xa<W9.Xa:Qa.Xa<=B&&Qa.F()>W9.F()+We;if(improves&&X4(Wf)){W9=Ls(Qa);Yp(W9);}Ck mergeChains(Zk,X8,Zc X2,Zc Xf,Za He){Ys Chain{Z7>jobs,required;Zg<ll>U9{0};}Uk[2];Z7>color(N,-1),Qf(N,0)Xb X3=0;V9 run=1+Zt(6)Yz k=X2;k<Xf;Yb Tj=Y1 Xf,k+1+Zt(run))Zj;k<Tj;++k Yb v=Xw;Chain&c=Uk[X3];color[v]=X3;c Qc.Kv;Qf[v]=Zc(c Qc Yl);c.U9.Zm c.U9.Hi+Ji);}X3^=1;Vf Tz.Xr)Zd;Zb d=0;d<2;++d)By:Uk[d]Qc Yb Bu Qw u:Cn Lr color[u]==1-d)Bu=Xj Bu,Qf[u]);Uk[d].required.Zm Bu);}V9 n0=Uk[0]Qc Yl,n1=Tz Yl,Tn=2*(n1+1);Vj Xk=-1e100;B3>dp((n0+1)*Tn,Xk);Zg<Zr char>Qr(dp Yl,0);V9 Vu=Uf(X2-1),after=Uf(Xf);Vj gainWeight=Qm+s.G);Z4 arc=Xx u,W3 gainWeight*sv(Kb Ur(Kb;};dp[0]=dp[1]=0;Z8<=n0;++i)Xg<=n1;++j Yb Wa=i*Tn+2*j,k=X2+i+j;if(dp[Wa]==Xk&&dp[Wa+1]==Xk Xt prev0=i?Uk[0]Qc[i-1]:Vu,prev1=j?Tz[j-1]:Vu;ll Cg=L0+Yn[X2]+Uk[0].U9[i]+Uk[1].U9[j]Yz d=0;d<2;++d Yb h=d?j:i,other=d?i:j;Zh Chain&c=Uk[d]Zq h==Zc(c Qc Yl)||c.required[h]>other Xt v=c Qc[h]Zq k<V2||k>Vs Ue f0=dp[Wa]+arc(prev0,v),f1=dp[Wa+1]+arc(prev1,v)Xb dest=d?Wa+3:Wa+Tn;dp[Lq=Xj f0,f1)-He*Za(Cg*Ua)/B;Qr[Lq=f1>f0;}}Zc i=n0,j=n1,off=i*Tn+2*j;Zc d=dp[off+1]+arc(Tz.Hi,after)>dp[off]+arc(Uk[0]Qc.Hi,after);Z7>p=Z3;Y0=Xf-1;k>=X2;--k Yb Q6=Qr[i*Tn+2*j+d];Hm=d?Tz[--j]:Uk[0]Qc[--i];d=Q6;}Qj(s,p);Ck Hf(Zk,X8,Zc Yy,Zc maxRun,Za He,Lo){Ys Unit{Zc Bv,end,Bw,latest;ll U9,Z2;};Zg<Unit>Uj;Z7>owner(N)V6 Yb b=Y1 N,a+1+Zt(maxRun));Unit u{a,b,0,N,Um,Us}Yz h=a;h<b;++h Yb v=Z3[h];owner[v]=Uj Yl;u.Bw=Xj u.Bw,V2-(h-a));u.latest=Y1 u.latest,Vs-(h-a));}Uj.Zm u);a=b;}V9 n=Uj Yl;Yy=Y1 Yy,n);V9 masks=1<<(Yy-1),Jq=2*Yy,Wr=masks*Jq;Vj Xk=-1e100;Z7>needed(n*Yy,0)Yz X0=0;X0<n;++X0)Zb t=0;t<Yy&&X0+t<n;++t){Zh Unit&u=Uj[X0+t]Yz h=u.Bv;h<u.end;++h)Zb p:V7[Z3[h]]Yb idx=owner[p]Zq idx>=X0&&idx!=X0+t)needed[X0*Yy+t]|=1<<(idx-X0);}}Vj Wi=Qm+s.G);B3>link(n*(4*Yy+1))Yz Ub<n;++a)Zb b=Xj 0,a-2*Yy);b<Y1 n,a+2*Yy+1);++b Yb x=Z3[Uj[a].end-1],y=Z3[Uj[b].Bv];link[a*(4*Yy+1)+2*Yy+b-a]=Wi*sv(x,y)Ur(x,y);}B3>dp(Wr,Xk),Yt(Wr);Zg<Zr J3>back((n+1)*Wr);Z7>Yv(masks),advance(1<<Yy)Yz m=1;m<masks;++m)Yv[m]=Yv[m>>1]+(m&1)Yz m=1;m<(1<<Yy);++m)advance[m]=(m&1)?1+advance[m>>1]:0;dp[Yy-1]Qw Ja=0;Ja<n;++Ja Y7(Ja&7)Lm&&Zv>=Z1)Zd;fill(Yt.Ym,Yt.Qk,Xk)Yz m=0;m<masks;++m Yb X0=Ja-Yv[m]Zq X0<0||X0>=n Xt Jb=m<<1;if(n-X0<Yy&&(Jb>>(n-X0))Xt Qo=Uj[X0].Bv;ll Cg=L0+Yn[Qo]Yz Qy=Jb;Qy;Qy&=Qy-1){Zh Z4&u=Uj[X0+Uo(Qy)];Qo+=u.end-u.Bv;Cg+=u.U9 Wn Js=((1<<Y1 Yy,n-X0))-1)&~Jb Zj;Js;Js&=Js-1 Yb t=Uo(Js),b=X0+t Zq(needed[X0*Yy+t]&~Jb)||Qo<Uj[b].Bw||Qo>Uj[b].latest Xt combined=Jb|(1<<t),Q8=advance[combined],dest=(combined>>(Q8+1))*Jq+Yy+t-Q8;Za Z0=Xk;Zc Q2 Qw z=0;z<Jq;++z Qh Ki=dp[m*Jq+z]Zq Ki==Xk Xt a=X0+z-Yy;if(a>=0)Ki+=link[a*(4*Yy+1)+2*Yy+b-a]Zq Ki>Z0){Z0=Ki;Q2=m*Jq+z;}Vf Z0==Xk)Zf Z0-=He*Za(Cg*Uj[b].Z2)/B;if(Z0>Yt[Lq){Yt[Lq=Z0;back[(Ja+1)*Wr+Lq=Q2;}}}dp.Qg(Yt)Wn z=max_element(dp.Ym,dp.Ym+Jq)-dp.Ym Zq dp[z]==Xk)Zd;Z7>p(N)Xb end=N;Zb Ja=n;Ja>0;--Ja Yb X0=Ja-Yv[z/Jq],idx=X0+z%Jq-Yy;Zh Z4&u=Uj[idx];end-=u.end-u.Bv;Bk(Lv+u.Bv,Lv+u.end,p.Ym+end);z=back[Ja*Wr+z];}Qj(s,p);Ck exactBudget(Zk Y7 N>18||H9<=B)Zd;V9 Br=1<<N;Zg<ll>Cg(Br,L0),Z0(Br,B+1);Zg<Zr char>Qr(Br);Z7>Bu(N,0);Ww)Zb p:Cn)Bu[v]|=1<<p;Z0[0]Qw Vq=0;Vq<Br;++Vq Y7 Vq)Cg[Vq]=Cg[Vq&(Vq-1)]+O[Uo(Vq)]Zq Z0[Vq]>B Xt Qo=__builtin_popcount(
Vq)Yz X2=(Br-1)^Vq;X2;X2&=X2-1 Yb v=Uo(X2)Zq(Bu[v]&~Vq)||Qo<V2||Qo>Vs)Zf ll Xa=Z0[Vq]+Cg[Vq]*Ua+Ji*POUT[v]Xb dest=Vq|(1<<v)Zq Xa<Z0[Lq){Z0[Lq=Xa;Qr[Lq=v;}}Vf Z0.Hi<=B){Z7>p(N)Xb Vq=Br-1;Y0=H2;k>=0;--k){Hm=Qr[Vq];Vq^=1<<Hm;}s.Wu p);Yj}}Jc smallSearch(Zk,Lo){Z7>Wf(N),Bu(N);Ww)Qx)Bu[v]|=1<<u;Zr visits=0;Yq stopped=Zp Z4 dfs=[&](Z4&&self,Zc k,Zc Vq,ll Cg,ll Xa,Za g,Za e)->Yu{if((++visits&4095)Lm&&Zv>=Z1)stopped=Kk if(stopped||Xa>B)Zd;if(k==N Qh f=logq(g)-Za(Xa)/B-0.002*e;if(f>U4){s.Wu Wf);Yj}Zd;}Ww Lr!(Vq&(1<<v))&&Vs<k)Zd;Ww Y7(Vq&(1<<v))||(Bu[v]&~Vq)||V2>k Xt X1=k?Wf[k-1]:-1;Wf[k]=v;self(self,k+1,Vq|(1<<v),Cg+Ji,Xa+Ua*Cg+POUT[v]*Ji,g+sv(X1,v),e+rv(X1,v));}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;Ck exactWindowDP(Zk,Lo Y7 Zv>=Z1)Zd;Zg<Z7>>C(N+1);Zg<ll>forcedO(N+1,L0)Xb maxC=0;Yk<=Hn){Ww Y7 Vs<k)forcedO[k]+=Ji;Vk V2<k&&Vs>=k)C[k].Kv;}maxC=Xj maxC,Wl C[k]Yl)Zq maxC>20)Zd;}Zg<Z7>>bitOf(N+1,Z7>(N,-1));Yk<=Hn)Zb Hr<Wl C[k]Yl;++b)Hp[C[k][b]]=b;Z4 solveLinear=[&]Cl Wi,Za Z2)->Z7>{Ys St{Zi Vq;X5 X1;Za Ki;Zc Qr;};Zg<Zg<pair<X5,X5>>>K7(N+1);Zg<Zg<St>>lay(2);lay[0].Zm{0u,-1,Bd,-1});V0 HSIZE=1<<20,MAX_ST=24000;Zg<Zu>hkey(HSIZE,Hh);Z7>hval(HSIZE,-1),To;To.reserve(16384);Yk<Hn Y7(k&7)Lm&&Zv>=Z1)Zd{}Xb Bx=0,Jt=-1;Z7>elig;Ww)if(V2<=k&&Vs>=k){elig.Kv Zq Vs==k Y7 Hp[v]>=0)Bx|=1<<Hp[v];Y6 Jt=v;}}Zc szK=Wl C[k]Yl,nextBit[22]Yz Hr<szK;++b)nextBit[b]=bitOf[W0[C[k][b]];Ys EI{Zc v,ob,nb;Zi preq;};Zg<EI>einf;By:elig){Yq blk=Zp Zi preq Qw u:Cn Y7 Qi<k Xt bu=Hp[u]Zq bu>=0)preq|=1u<<bu;Y6{blk=Kk Xi}Vf!blk)einf.Zm{v,Hp[v],bitOf[W0[v],preq});}Z4&curL=lay[k&1];Z4&Ju=lay[!(k&1)];Ju.clear()Yz Qo:To){hkey[Qo]=Hh;hval[Qo]=-1;}To.clear()Yz si=0;si<Wl curL Yl;++si){Zh St&st=curL[si];Zi missM=Ku Bx&~st.Vq;Zc nMiss=__builtin_popcount(missM)+(Jt>=0?1:0)Zq nMiss>1)Zf ll Cg=forcedO[k];Zi mm=st.Vq,proj=0;Y5 mm Yb b=Uo(mm);mm&=mm-1;Cg+=O[C[k][b]]Xb nb=nextBit[b]Zq nb>=0)proj|=1u<<nb;}for(Zh Z4&ei:einf Yb v=ei.v;if(ei.ob>=0&&((st.Vq>>ei.ob)&1u)Tv nMiss==1 Y7 Jt>=0 Y7 v!=Jt)Zf}Vk ei.ob<0||!((missM>>ei.ob)&1u))Zf Vf(ei.preq&~st.Vq)!=0)Zf Zi nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Vn lk=st.X1>=0?(Wi*sv(st.X1,v)Ur(st.X1,v)):Bd;Za nv=st.Ki+lk-Z2*Za(Cg*Ua+Ji*POUT[v])*Xy;Zu Wg=((Zu)nm<<10)|(Zu)(v+1)Xb h=Jf Wg*0x9e3779b97f4a7c15ULL)>>(64-20));Y5 hkey[h]!=Hh&&hkey[h]!=Wg)h=(h+1)&(HSIZE-1)Zq hkey[h]==Hh){hkey[h]=Wg;hval[h]=Wl Ju Yl;To.Zm h);Ju.Zm{nm,(X5)v,nv,si})Lt{Zc ix=hval[h]Zq nv>Ju[ix].Ki){Ju[ix].Ki=nv;Ju[ix].Qr=si;}}}Vf Ju.Xr)Zd{}Zq Ju Yl>MAX_ST){J2(Ju.Ym,Ju.Ym+MAX_ST,Ju.Qk,[](Zh St&a,Zh St&b){Zd a.Ki>b.Ki;});Ju.U2(MAX_ST);}K7[W0.reserve(Ju Yl)Zj Z4&v:Ju)K7[W0.emplace_back(v.X1,v.Qr);}Z4&fin=lay[N&1]Zq fin.Xr)Zd{}Xb bi Qw i=1;i<Wl fin Yl;++i)if(fin[i].Ki>fin[bi].Ki)bi=i;Z7>ord(N)Xb ci=bi;Y0=N;k>=1;--k){ord[k-1]=K7[k][ci].Ws;ci=K7[k][ci].Xu;}Zd ord;}Vn Z2=Uh;Zb it=0;it<5&&Zv<Z1;++it Qh Wi=Qm+(Uz?s.G:K4.G));Z4 p=solveLinear(Wi,Z2)Zq p.Xr)Xi ll c=Ut Vn prevBest=U4;Qj(s,p)Zq c>B)Z2=Y1 1e6,Z2*2.5+0.5);Vk Z2>Uh)Z2=Xj Uh,0.5*(Uh+Z2));Vk it>=1&&fabs(U4-prevBest)<We)Xi}}Zc main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Vj TL=atof(envs("ROUTE_TL","4.75"));RNG Vb(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);readAll();N=Wl Xs;L0=Xs;B=Xs;Qv.U2(N);O.U2(N);L4.U2(N);POUT.U2(N);Bc=0;Vv){Qv[i]=readReal();O[i]=Xs;L4[i]=Xs;POUT[i]=Xs;Bc+=Qv[i];Cy+=L4[i]*L0+O[i]*POUT[i];}SR.assign(Zx)N*N,0)Kd<Zx)N*N;i++)SR[i]=Y1 B2,100000u)Kd<Zx)N*N;i++)SR[i]|=Y1 B2,1000u
)<<17;Zc M=Wl Xs;Ky.Wx,{});V7.Wx,{})Yz e=0;e<M;e++Jd=Wl Xs-1,v=Wl Xs-1;Ky[u].Kv;Cn.Zm u);}lo.U2(N);hi.U2(N);Vv){lo[i]=Wl Xs-1;hi[i]=Wl Xs-1;}U=Bc+100.0*(H2);Xy=Uh/Cl)B;propagateWindows();Vv)Cc}Vn maxRowS Qw Ub<N;a++Qh m Qw Hr<N;b++)m=Xj m,sv(W1);maxRowS+=m;}L9=Xj Uh,Bc+0.7*maxRowS);toll=.15;slotPrices();K3(Uh/L9);Uw;Cq>Q0;Z7>edf=Kt[](Zc,W3 Vt(v);}H0 edf.Xr||!X4(edf)){Vy none(N,0);edf.clear();edfFrom(none,0,&edf);}Q0.Zm{"edf",edf}H0 N>1)Q0.Zm{"sidney",Qz(sidneyOrder(Y1 TL*0.14,Zv+0.55)))}H0 N>1)Q0.Zm{"nn",Kt[](Zc X1,W3 X1<0?1e-9*Vt(v):wEdge(X1,v);})})Vn Qq=0;if(N>1&&N<=600)Q0.Zm{"cc",Qz(cycleCoverPath(Qq))}H0 N>10)jointSeeds(Q0,Vb,TL*0.13);Zo Jj;Yq have=Zp Za bestSeedF=-Z9;ll Wc=numeric_limits<ll>::Xj)Zj Z4&[name,p]:Q0 Y7!X4(p))Zf ll c=Ut Vn f=scoreF(p);Yq better=!have||(c<=B&&(Wc>B||f>bestSeedF))||(c>B&&Wc>B&&c<Wc)Zq better){Jj.Wu p);have=Kk bestSeedF=f;Wc=c;}Vf!have Y7!X4(edf))Zd 1;Jj.Wu edf);}Yp(Jj);Yq exact=N<=10&&smallSearch(Jj,TL*0.8)Zq N>=2&&!exact){exactBudget(Jj);exactWindowDP(Jj,Y1 TL*0.25,Zv+0.45)H0 Jj.Xa>B){Hf(Jj,Vb,7,1,1e10,TL*0.2)Yz Jm=0;Jm<8&&Jj.Xa>B&&Zv<TL*0.18;++Jm)mergeChains(Jj,Vb,0,N,1e6)Yz restart=0;Jj.Xa>B&&Zv<TL*0.96;++restart){Zo Tp=Jj;if(restart%3==1){Zh Z4&p=Q0[Zt(Q0 Yl)].Xu;if(X4(p))Tp.Wu p);}budgetPhase(Tp,Vb,Y1 TL*0.96,Zv+TL*0.065)H0 Tp.Xa<Jj.Xa)Jj=Ls(Tp)Zq Jj.Xa>B)Hf(Jj,Vb,7,1+Zt(5),1e10,TL*0.96);}}Yp(Jj);{Zc mobility=0;U1)mobility+=hi[i]-lo[i]Vn cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;anneal(Jj,Vb,TL*(N<50?.962:cutoff),.7);Jj=Uz?Jj:K4;if(N>=50&&!Uz Qh tm=Zv Zq Hk)Cr.945,tm+TL*0.05));buildNetEdges()Vn preBF=U4;Ze Band w;w.apply(Jj,Vb,TL*.98)Zq Hk&&U4>preBF+We&&Zv<TL*.990){Jj=K4;Cr.992,Zv+TL*0.015),Xj 0,Hk-960));}}}Zo s=Uz?Jj:K4;polish(s,TL*0.994)Zq!Uz&&Zv<TL){s=K4;polish(s,TL);}}Qs&out=Uz?Jj.p:K4.p;string buf Qe){buf+=to_string(out[Be?H2-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;}
