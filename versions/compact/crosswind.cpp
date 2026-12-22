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
#define Yc Zd Zp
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
#define Yz Zb k
#define Y0 min(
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
#define X5 total
#define X6 int16_t
#define X7 preferred
#define X8 forbidden
#define X9 RNG&rng
#define Va iters
#define Vb frac
#define Vc rng.Yt()
#define Vd rng
#define Ve 131071)
#define Vf }if(
#define Vg scale
#define Vh Ze Za
#define Vi Ze Zc
#define Vj Zh Za
#define Vk Y5 if(
#define Vl Zb v:succ
#define Vm ;Za
#define Vn delta
#define Vo netEdgeTotal
#define Vp &65535
#define Vq clamp(
#define Vr applyMove(s,m)
#define Vs Zb u:pred[v]
#define Vt mask
#define Vu >>17)
#define Vv hi[v]
#define Vw smithRatio
#define Vx before
#define Vy Ya<N;i++
#define Vz elapsedFrac
#define V0 Yi[v]
#define V1 Zg<char>
#define V2 coalFwd
#define V3 constexpr Zc
#define V4 m.c
#define V5 lo[v]
#define V6 x=Z3[a],y=Z3
#define V7 m.a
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
#define Up .001+38*Y0.01,Yg)
#define Uq __builtin_ctz
#define Ur Z3[i
#define Us prepareIncoming()
#define Ut -0.002*rv
#define Uu Yx[b]-Yx[a]
#define Uv fullCost(p)
#define Uw invT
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
#define Wd win.X5
#define We u][v]
#define Wf 1e-12
#define Wg order
#define Wh key
#define Wi carry
#define Wj slope
#define Wk feasibleSamples
#define Wl Z6 Yq
#define Wm (Zc)
#define Wn Yz=a;k<b;k++
#define Wo ;}Zc
#define Wp deltaBlock(s,m)
#define Wq len
#define Wr depth
#define Ws BADN
#define Wt cells
#define Wu first
#define Wv init(
#define Ww >>32)
#define Wx Z9++v
#define Wy assign(N
#define Wz Zn::Xe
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
#define Qd ){Za
#define Qe Vd.uni()
#define Qf ;Yk<N;k++
#define Qg pred
#define Qh rank
#define Qi swap
#define Qj hi[u]
#define Qk considerRoute
#define Ql end()
#define Qm Y3.Yv
#define Qn Uj/Xj Uj,Qsum
#define Qo memcpy
#define Qp pos
#define Qq row
#define Qr coverBound
#define Qs parent
#define Qt Zh Z7>
#define Qu ;memmove(p
#define Qw v=Y3.Yt[u]
#define Qx cutoff=Xj 0.,ans.Wh-noise)-center
#define Qy bits
#define Qz repairToward
#define Q0 seeds
#define Q1 alpha
#define Q2 prior
#define Q3 feasibleMove
#define Q4 altered
#define Q5 from
#define Q6 prev
#define Q7 shift
#define Q8 dueOrder
#define Q9 layer
#define Ja selected
#define Jb Ze Yq
#define Jc Yb u
#define Jd m.dGi
#define Je Zc((
#define Jf m.dEi
#define Jg m.b
#define Jh O[v]
#define Ji cur
#define Jj >>19)
#define Jk alternatives(s);Uy;initQ(Zs);Us
#define Jl pass
#define Jm gap
#define Jn edgeScale
#define Jo coin
#define Jp span
#define Jq nextMerge
#define Jr available
#define Js mustFresh
#define Jt nxtL
#define Ju Z3.data()
#define Jv s,Vd,m
#define Jw refreshValues(s);refreshBad(s)
#define Jx v=0;Y4 Xf v=v*10
#define Jy x=Z3[p1],y=Z3[p2
#define Jz Yh Xh=m.j,d=V4+1
#define J0 PREFN
#define J1 nth_element
#define J2 short
#define J3 netEdgeFreq
#define J4 netStrength
#define J5 job
#define J6 Ze Z7
#define J7 Zh Yh
#define J8 Zh{Zd
#define J9 lo[u]
#define Ka u,v)
#define Kb r.Yt()
#define Kc Zj Zy i=0;i
#define Kd ;Zh Zi M=0x1FFFFu;Jd=Je n1&M)
#define Ke 56&15)<activeP&&na)u=active[(
#define Kf .001
#define Kg val
#define Kh Mask
#define Ki true;
#define Kj m.dC
#define Kk Yi[u]
#define Kl y==x||y==x+1)Yc
#define Km Y2{Zd(a<0||b<0)
#define Kn changed
#define Ko .000002
#define Kp ranking
#define Kq choices
#define Kr scheduleBy(
#define Ks (Zi)
#define Kt Zm v)
#define Ku .002*rv
#define Kv Zk,Zn&w
#define Kw ;Xa<N;a++
#define Kx flow
#define Ky remCount
#define Kz lambda
#define K0 precedenceSwap
#define K1 edgePrices
#define K2 phase
#define K3 BEST
#define K4 credit
#define K5 gain
#define K6 trace
#define K7 high
#define K8 soft
#define K9 unit
#define Ha generation
#define Hb minbin
#define Hc improved
#define Hd costWeight
#define He frontierSearch
#define Hf ~0ULL
#define Hg back()
#define Hh template<class
#define Hi net.n
#define Hj Xq&&Zs
#define Hk p[k]
#define Hl N;++k
#define Hm crossed[u]
#define Hn bitOf[k]
#define Ho pair<Zc,Zc
#define Hp temp+(b-a)
#define Hq Yb p1=V7,p2=V4
#define Hr V9 m Zq!propose(Jv)Ue d=Uc
#define Hs Za)Gi*0.001;E=(Za)Ei*0.001
#define Ht ;Jf=Je n1 Vu+(n2 Vu+(n3 Vu
#define Hu Jf+=Je t Vu+(z Vu)-Je l Vu
#define Hv Wi>=0?Wi:coins[Vc&4095]/Uw
#define Hw win
#define Hx )Zq
#define Hy ++Yb
#define Hz >>16
#define H0 N-1
#define H1 syncGE()
#define H2 [i])
#define H3 Zc(PIN H2,X6(lo H2,X6(hi H2
#define H4 (branch?Xv:Zz)
#define H5 seen
#define H6 )if(
#define H7 0;Za
#define H8 ){Z4
#define H9 s.Xb
#define La ]Zq v<0)Yc
#define Lb Yw,RNG&r,V9&m
#define Lc ;Zi e=Zl[x][y]
#define Ld J7 Xh=V4,lenA=b-a,lenB=c
#define Le j Hy w=Xj 0,Xj LOK[j]-sh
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
#define Lr std::move
#define Ls ;}Y5
#define Lt refresh(s
#define Lu Z3.Ym
#define Lv Z2,Zw
#define Lw tableQ[u]
#define Lx Xx i,Zc j
#define Ly -Je o1 Vu+(o2 Vu+(o3 Vu
#define Lz fullGEi(Z3,s.Gi,s.Ei);s
#define L1 ANC_BS
#define L2 DESC_BS
#define L3 placed
#define L4 listSchedule
#define L5 desired
#define L6 QG_EST
#define L7 feasibleSwap
#define L8 bid
#define L9 gammaX
#define Ta old
#define Tb update
#define Tc reverse
#define Td origin
#define Te scal
#define Tf retried
#define Tg stop
#define Th target
#define Ti closeWindows
#define Tj reflect
#define Tk stride
#define Tl touched
#define Tm attempt
#define Tn logq(G
#define To V4+1
#define Tp tax[We
#define Tq minv[j]
#define Tr )Zf if(
#define Ts invQ[v]
#define Tt V7=a;Jg
#define Tu Um[1]Qc
#define Tv V8(rem[v]
#define Tw Jg-V7,y=To-Jg,t Z5 Zq x
#define Tx w[Zx)a*n+nxt
#define Ty ;mx=Xj mx,w);sum+=w*Xd
#define Tz rev
#define T1 -Yn
#define T2 i+1
#define T3 =0;Zb
#define T4 BADA[Uz(Ws)]
#define T5 p+x,Y8*y)
#define T6 s.W6(V7,V4);
#define T7 SR[Zx)a*N+b]
#define T8 H0;i>=0;i--Jc=topo[i]
#define T9 Jd+=Je t&Ve+(z&Ve)-Je
#define Ba PIN
#define Bb succ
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
#define By -Yx
#define Bz Z5 Z5
#define B1 readMilli()
#define B2 Zg<Za
#define B3 0;Zc
#define B4 indexRows()
#define B5 Yw,X9
#define B6 Y0 1.,
#define B7 BESTV[a]
#define B8 sv(W1*Yg
#define B9 Zl[a][b]
#define Ca (e&Xl*Kf*Yg
#define Cb w=0;w<W;w++
#define Cc data0[i]={Zc(O H2,H3
#define Cd Kc<q Yl;i++)for(Z4&e
#define Ce t,Y8*x)Ls{Qo(t,T5 Qu
#define Cf ctx
#define Cg add
#define Ch res
#define Ci ans
#define Cj }Yd
#define Ck (Za
#define Cl skipWs()
#define Cm &&Qm>=4
#define Cn (Va&8191
#define Co Zg<pair<string,Z7>>
#define Cp net.solve(Ji,Y0 TL*
#define Cq ++Jl){U2 Qd Zz=-1e6
#define Cr e.cap>Wf&&lvl[e.to]
#define Cs Je o1&M)+(o2&M)+(o3
#define Ct Yc Xw=2;Tt=b;V4=d-1
#define Cu ;T9 l&Ve+(h&Ve);Hu+
#define Cv Le,HIK[j]+sh))Ty[j]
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
#define C9 Xj 0
#define Pa propagateWindows()
#define Pb 0;if
#define Pc };Ys
#define Pd 1;if
#define Pe w.Y7
#define Pf Zv>=Z1
#define Pg =Wm Xs
#define Ph X1,v)
#define Pi Q0.Zm{
#define Pj k-1]
#define Pk t-1]
#define Pl Ur-1]
#define Pm w.Vn(s
Ys RNG{Zu s;explicit RNG(Zu x):s(x?x:88172645463325252ULL){}Zu Yt(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Za uni(){Zd(Yt()>>11)*(Uj/9007199254740992.0)Wo Z0(Zc n){Zd Wm(((Yt()Ww*(Zu)Ks n)Ww;}};Ze Zh char*envs(Zh char*k,Zh char*d){Zh char*v=getenv(k);Zd v?v:d;}Ze V1 IN;Ze Zy IP=0;Yd readAll(){IN.U3(1<<22);Zy Wq=0 Zj;;Y6 Wq==IN Yl)IN.U3(IN Yl*2);Zy r=fread(IN.data()+Wq,1,IN Yl-Wq,stdin)Zq r==0)Xi Wq+=r;}IN.U3(Wq);IN.Zm 0);Cj Cl{Y4 IN[IP]&&(U0' '||U0'\n'||U0'\r'||U0'\t'||U0'\v'||U0'\f'))IP++;}Ze ll Xs{Cl;ll Jx+Uf;Zd v;}Ze Zi B1{Cl;Zi Jx+Ks Uf;v*=1000;if(U0'.'){IP++;Zi Vg=100;Y4 Xf{v+=Vg*Ks Uf;Vg/=10;}}Zd v;}Vh readReal(){Cl Vm Jx+Uf Zq U0'.'){IP++Vm f=0.1;Y4 Xf{v+=Uf*f;f*=0.1;}}Zd v;}Vi N;Ze ll L0,B;Ze B2>Qv;Ze Zg<ll>O,Ba,POUT;Ze Zg<Zi>SR;Ze Zg<Z7>>Bb,Qg;J6>lo,hi;Vh Bc,U;Z6 Zi sr Km?0u:T7;}Ln sv Km?Bd:Ck)(T7&0x1FFFFu)*0.001;}Ln rv Km?Bd:Ck)(T7 Vu*0.001;}Ln logq(Za G){Zd U==0?Bd:log(Xj Bc+G,Wf));}Vh Xy=Uj;Ln dlogqFast(Za G,Za invQG,Za dG Y6 U==0)Zd Bd;if(invQG>Uj||Bc+G+dG<Uj)Zd Tn+dG)-Tn)Vm x=dG*invQG;if(x>=0.05||x<=-0.05)Zd Tn+dG)-Tn);Zd x*(Uj-x*(0.5-x*(Uj/3.0-x*0.25)));}Ln fastAccept(Za z Qd zc=z>-20.0?z:-20.0;zc=zc<Bd?zc:Bd;int32_t Qy=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Qo(&r,&Qy,sizeof r)Vm v=z>-20.0?Ck)r:Bd;Zd z>=Bd?Uj:v;}Jb Be;Ze ll Cw;Ze ll fullCost(Qt&p){ll Cf=0,c=Cw;Zb a:p){c+=Ba[a]*Cf;Cf+=O[a];}Zd c;Cj fullGEi(Qt&p,ll&Gi,ll&Ei){Gi=Ei=0;Yk+1<N;k++){Zi v=SR[Zx)Hk*N+p[W0];Gi+=v&0x1FFFFu;Ei+=v>>17;}Cj fullGE(Qt&p,Za&G,Za&E){ll Gi,Ei;fullGEi(p,Gi,Ei);G=(Hs;}Vh scoreF(Qt&p Qd G,E;fullGE(p,G,E);Zd Tn)-Ck)Uv/Ck)B-0.002*E;}Jb X4(Qt&p Y6(Zc)p Yl!=N)Yc Z7>Qp(N,-1)Qf Y6 Hk<0||Hk>=N||Qp[Hk]!=-1)Yc Qp[Hk]=k;}Ye{if(Qp[u]<J9||Qp[u]>Qj)Yc Vl[u]H6 Qp[u]>=Qp[v])Yc}Yr}Ys Data{Zc o,p;X6 e,l;};Ze Data data0 Z5;J6>topo;Vi Lf=0;Ze Zg<Zu>L1,L2;Wl isAnc Y2{Zd(L1[Zx)a*Lf+(b>>6)]>>(b&63))&1ULL;}Wl hasInter Y2{Zh Zu*da=&L2[Zx)a*Lf],*ab=&L1[Zx)b*Lf]Ug w=0;w<Lf;++w)if(da[w]&ab[w])Yr Yc}Wl Bf Y2{Zd a!=b&&!isAnc(W1&&Xj lo[a]+1,lo[b])<=Y0 hi[a]+1,hi[b])&&!hasInter(W1;Cj Pa{Z7>Lg(N,0);Ye Vl[u])Lg[v]++;topo.clear();Z7>st;Ye if(!Lg[u])st.Zm u);Y4!st.Xr Jc=st.Hg;st.pop_back();topo.Zm u);Vl[u]H6--Lg[v]Lm)st.Kt Wo W=(N+63)/64;Lf=W;Zg<Zu>desc(Zx)N*W,0),anc(Zx)N*W,0)Ug i=T8;Vl[u]){desc[Zx)u*W+v/64]|=Qb(v%64)Ug Cb)desc[Zx)u*W+w]|=desc[Zx)v*W+w];}}Vy C7=topo[i];Vs){anc[Zx)v*W+u/64]|=Qb(u%64)Ug Cb)anc[Zx)v*W+w]|=anc[Zx)u*W+w];}}L1=anc;L2=desc;Z4 members=[&](Zh Zg<Zu>&bs,Zc u){Z7>out;Zb Cb){Zu x=bs[Zx)u*W+w];Y4 x Yb b=Xm(x);out.Zm w*64+b);x&=x-1;}}Zd out;}Ug round=0;round<4;round++){Yq Kn=Zp Zb i=T8;Z7>d=members(desc,u)Zq d.Xr)Zf Z7>hs;Zb v:d)hs.Zm Vv);sort(hs.Ym,hs.Ql)Xc Zz=Qj Zj Zy k=0;k<hs Yl;k++)Zz=Y0 Zz,hs[k]-Wm(k+1)Hx Zz<Qj){Qj=Zz;Kn=Ki}}Vy C7=topo[i];Z7>a=members(anc,v)Zq a.Xr)Zf Z7>ls;Zb u:a)ls.Zm J9);sort(ls.rbegin(),ls.rend())Xc Zz=V5 Zj Zy k=0;k<ls Yl;k++)Zz=Xj Zz,ls[k]+Wm(k+1)Hx Zz>V5){V5=Zz;Kn=Ki}Vf!Kn)Xi}}Jb edfFrom(Zh V1&L3,Zc Xz,Z7>*out=nullptr){Z7>Lg(N,0);Ye if(!L3[u])Vl[u])Lg[v]++;Zg<Z7>>bucket(N+1);priority_queue<Ho>,Zg<Ho>>,greater<Ho>>>ready;Z4 release=Xx v,C8 Y6 V5<=k)ready.push({Vv,v});Y5 bucket[V5].Kt;};Ye if(!L3[u]&&Lg[u]Lm)release(u,Xz);Yz=Xz;k<N;k++){Zb v:bucket[k])ready.push({Vv,v});bucket[k].clear(Hx ready.Xr)Yc Z4[h,v]=ready.top();ready.pop(Hx h<k)Yc if(out)out->Kt Ug w:Bb[v]H6--Lg[w]Lm)release(w,k+1);}Yr}Hh Priority,class OnPick>J6>L4(Priority Bg,OnPick onPick){Z7>Bh(N),due(N),Wg;V1 L3(N);Wx){Bh[v]=Qg[v]Yl;++due[Vv];}Yk<Hl Yb Yv=0,cut=
k Zj;cut<N;++cut){Yv+=due[cut]Zq Yv>=cut-k+1)Xi}Zc Zz=-1,X1=k?Wg.Hg:-1;Za Xn=-Z8;Wx Y6 L3[v]||Bh[v]||V5>k||Vv>cut||Vv<k Ue x=Bg(Ph Zq x>Xn){Zz=v;Xn=x;}Vf Zz<0)Zd{};Wg.Zm Zz);L3[Zz]=1;--due[hi[Zz]];Vl[Zz])--Bh[v];onPick(Zz);}Zd Wg;}J6>Kr Zh function<Za(Zc,Zc)>&Bg){Zd L4(Bg,[]Wm{});}J6>Qz(Qt&L5){Z7>Qh(N)Qf)Qh[L5[k]]=k;Zd Kr Xx,W3-Ck)Qh[v];});}Vh L6=Uj;Ln wEdge Y2{Zd sv(W1-0.002*L6*rv(W1;}Vh Vw(W3 Jh==0?1e18:Ck)Ub/Ck)Jh;}Ys Dinic{Ys E{Zc to;Za cap;Zc Tz;};Zg<Zg<E>>g;Z7>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Yu Cg(Zc a,Zc b,Za c){g[a].Zm{b,c,Wm g[b]Yl});g[b].Zm{a,0,Wm g[a]Yl-1});}Yq bfs(Zc s,Zc t){fill(lvl.Ym,lvl.Ql,-1);lvl[s]=0;Z7>q{s}Cd:g[q[i]]H6 Cr<0){lvl[e.to]=lvl[q[i]]+1;q.Zm e.to);}Zd lvl[t]>=0;}Za dfs(Zc v,Zc t,Za f Y6 v==t)Zd f;Zb&i=it[v];i<Wm g[v]Yl;i++){E&e=g[v][i]Zq Cr==lvl[v]+1 Qd d=dfs(e.to,t,Y0 f,e.cap)Hx d>Wf){e.cap-=d;g[e.to][e.Tz].cap+=d;Zd d;}}}Zd 0;}Za Kx(Zc s,Zc t Qd f=0;Y4 bfs(s,t)){fill(it.Ym,it.Ql,0);Y4 Za d=dfs(s,t,1e300))f+=d;}Zd f;}V1 sourceSide(Zc s){V1 H5(g Yl,0);Z7>q{s};H5[s]=1 Cd:g[q[i]]H6 e.cap>Wf&&!H5[e.to]){H5[e.to]=1;q.Zm e.to);}Zd H5;}};J6>Bi(Zh V1&inSet){Z7>X2(N,0);V8(inSet[v])Vs)if(inSet[u])X2[v]++;priority_queue<pair<Za,Zc>>pq;V8(inSet[v]&&!X2[v])pq.push({Vw(v),-v});Z7>out;Y4!pq.Xr C7=-pq.top().Xv;pq.pop();out.Kt Ug w:Bb[v]H6 inSet[w]&&--X2[w]Lm)pq.push({Vw(w),-w});}Zd out;}J6>sidneyOrder(Lo){V1 rem(N,1)Xc Ky=N;Z7>out;Y4 Ky>0&&Zv<Z1){Z7>avail;Tv){Yq ok=Ki Vs)if(rem[u]){ok=Zp Xi}if(ok)avail.Kt Wo zero=-1;Zb v:avail)if(Jh==0){zero=v;Xi}if(zero>=0){out.Zm zero);rem[zero]=0;Ky--;Zf}Zc bestV=avail[0]Ug v:avail)if(Vw(v)>Vw(bestV))bestV=v;V1 A(N,0);A[bestV]=1;Za Kz=Vw(bestV),Vg=1;Tv)Vg+=Ub+Kz*Jh Ug iter=0;iter<40;iter Hy s=N,t=N+1;Dinic d(N+2)Vm Qp=0;Tv Qd w=Ub-Kz*Jh Zq w>0){d.Cg(s,v,w);Qp+=w;}Vk w<0)d.Cg(v,t,-w);Vs)if(rem[u])d.Cg(v,u,1e300);}Za f=d.Kx(s,t)Zq Qp-f<=1e-9*Vg)Xi V1 X3=d.sourceSide(s),C(N,0)Vm sp=0,so=B3 cnt=0;Tv&&X3[v]){C[v]=1;sp+=Ub;so+=Jh;cnt++;Vf!cnt||so<=0)Xi Za nl=sp/so;if(nl<=Kz*(1+Wf))Xi Kz=nl;A=C;}Z7>part=Bi(A)Ug v:part){out.Kt;rem[v]=0;Ky--;}Vf Ky>0)Zb v:Bi(rem))out.Kt;Zd out;Cj jointSeeds(Co>&Q0,X9,Lo){Zg<ll>extra(N*N),initial(N);Yo++u)Wx){ll inversion=Xj 0LL,Jh*Ba[u]-O[u]*Ub);extra[u*N+v]=inversion;initial[v]+=inversion;}Vj prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zj Za Z2:prices Y6 Zv>Z1)Xi Z4 Cx=initial;Z4 Xn=Xx X1,W3 wEdge(Ph/L6-Z2*Za(Cx[v])/B+0.04*Qe/N;};Z4 picked=Xx u){Wx)Cx[v]-=extra[u*N+v];};Z4 Wg=L4(Xn,picked)Zq X4(Wg))Pi"joint",Lr(Wg)});}}J6>assignment(Zh B2>&w,Zc n,Za sign){Vj INF=Z8;B2>u(n+1,0),v(n+1,0),minv(n+1);Z7>p(n+1,0),way(n+1,0);V1 used(n+1)Ug i=1;i<=n;i++){p[0]=i;Zc j0=0;fill(minv.Ym,minv.Ql,INF);fill(used.Ym,used.Ql,0);do{used[j0]=1;Zc i0=p[j0],j1=H7 Vn=INF;Vj*Qq=&w[Zx)(i0-1)*n]Ug j=1;j<=n;j++H6!used[j]Qd Ji=sign*Qq[j-1]-u[i0]-v[j]Zq Ji<Tq){Tq=Ji;way[j]=j0;Vf Tq<Vn){Vn=Tq;j1=j;}}Y9<=n;j++H6 used[j]){u[p[j]]+=Vn;v[j]-=Vn Ls Tq-=Vn;j0=j1;}Y4 p[j0]!=0);do{Zc j1=way[j0];p[j0]=p[j1];j0=j1;}Y4 j0);}Zd p;}J6>cycleCoverPath(Za&Qr Yb n=N+1;Vj FORBID=-1e7;B2>w(Zx)n*n,FORBID)Kw)Ud<N;b++Y6!Bf(W1)Zf w[Zx)a*n+b]=wEdge(W1;}Z9 v++Y6 V5==0)w[Zx)N*n+v]=Pb(Vv==H0)w[Zx)v*n+N]=0;}Z4 p=assignment(w,n,-1);Z7>nxt(n)Ug j=1;j<=n;j++)nxt[p[j]-1]=j-1;Qr=0;Xa<n;a++)Qr+=Tx[a]];Z7>cyc(n,-1);Z4 label=[&](){fill(cyc.Ym,cyc.Ql,-1)Xc c T3 s=0;s<n;s++H6 cyc[s]<0 Yb x=s;Y4 cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;}Zd c;}Xc ncyc=label();Y4 ncyc>1 Qd Zz=-Z8;Zc ba=-1,bb=-1;Xa<n;a++Qd wa=Tx[a]]Ug b=a
+1;b<n;b++H6 cyc[a]!=cyc[b]Qd g=Tx[b]]+w[Zx)b*n+nxt[a]]-wa-w[Zx)b*n+nxt[b]]Zq g>Zz){Zz=g;ba=a;bb=b;}}}Qi(nxt[ba],nxt[bb]);ncyc=label();}Z7>path;Zb x=nxt[N];x!=N;x=nxt[x])path.Zm x);Zd path;}Ys Zo{Z7>p,Qp;Zg<ll>PO,PP;ll Xb=0,Gi=0,Ei=H7 G=0,E=0,invQG=Uj;Yu H1{G=(Hs;invQG=(Bc+G>=Uj)?(Uj/(Bc+G)):2.0;}Yu Wv Qt&perm){p=perm;Qp.Wy,0);PO.Wy+1,0);PP.Wy+1,0);W6(0,H0);Xb=Uv;fullGEi(p,Gi,Ei);H1;}Yu W6(Zc a,Zc c){Yz=a;k<=c;k++){Qp[Hk]=k;PO[W0=PO[k]+O[Hk];PP[W0=PP[k]+Ba[Hk];}}Za F()J8 Tn)-Ck)Xb*Xy-0.002*E Wo at(C8)J8(k<0||k>=N)?-1:Hk;}Pc V9{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z6 Yu deltaBlock(Yw,V9&m Xh=V4;Zc pa=Uh(a-1),x1=Z3[a],xb=Z3[b-1],y1=Z3[b],yc=Z3[c],nc=Uh(c+1);Zi o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Kd+(n2&M)+(n3&M))-Cs&M))Ht)Ly);ll OA=Uo,PA=Uu,OB=Yn[c+1]T1[b],PB=Yx[c+1]By[b];Kj=OB*PA-OA*PB;}Wl precedenceBlock(Ld-b+Pd(lenA<=lenB){Wn)Zb y:Bb[Xu]Yb q=Yi[y]Zq q>=b&&q<=c)Yc}}Y5{Yz=b;k<=c;k++)Zb x:Qg[Xu]Yb q=Yi[x]Zq q>=a&&q<b)Yc}}Yr}Wl feasibleBlock(Ld-b+1;Wn)if(k+lenB>hi[Xu])Yc Yz=b;k<=c;k++H6 k-lenA<lo[Xu])Yc Zd Y1,m);}Z6 Yu applyBlock(Yh Yb*p=Ju+V7,x=Tw<y){Qo(t,p,Y8*x)Qu,T5;Qo(p+y,Ce+y,p,Y8*x);Qo(p,t,Y8*y);}T6}Z6 Yu deltaSwap(Yw,V9&m Hq;Zc Jy],a=Uh(p1-1),b=Z3[p1+1],c=Z3[p2-1],d=Uh(p2+1);Zi o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Kd+(n2&M)+(n3&M)+(n4&M))-Cs&M)+(o4&M))Ht+(n4 Vu)Ly+(o4 Vu);ll OM=Yn[p2]T1[p1+1],PM=Yx[p2]By[p1+1];Kj=(O[y]-O[x])*PM+O[y]*Ba[x]+OM*Ba[x]-O[x]*Ba[y]-OM*Ba[y];}Wl K0(J7 Hq,Jy]Ug z:Bb[x]Yb q=Yi[z]Zq q>p1&&q<=p2)Yc}Zb z:Qg[y]Yb q=Yi[z]Zq q>=p1&&q<p2)Yc}Yr}Wl L7(J7 Hq,Jy]Zq hi[x]<p2||lo[y]>p1)Yc Zd K0(W2;}Z6 Yu applySwap(Yh){Qi(Z3[V7],Z3[V4]);T6}Z6 Zc pickDist(X9 Y6 N<=1)Zd 1;Zu r=Vc;Zi hi32=Ks(r Ww,lo32=Ks r;Zc lim=(lo32<3435973837u)?Y0 H0,12):(H0);Zd 1+Wm(((Zu)hi32*Ks lim)Ww;}Ze Zg<Z7>>X7;J6>Cy,J0;Vh Ch Z5,L8 Z5,Xd Bz,Q1,bPrice,L9;Vi Wr;Vh tax Bz,toll;Ze ll prof Bz;Vi lowP Z5,highP Z5;Yd slotPrices(){Yf Yb l=0,n=0;ll a Z5;V8(u!=v Y6 isAnc(Ka||Vv<=J9)++l;Vk!isAnc(v,u)&&V5<Qj)a[n++]=Jh*Ba[u]-O[u]*Ub;}sort(a,a+n);ll*p=prof[u];p[l]=0;Yk<n;++k)p[l+W0=p[l+k]+a[k]Xc x=lowP[u]=Xj l,J9),y=highP[u]=Y0 l+n,Qj);ll Bj=*min_element(p+x,p+y+1);Yz=x;k<=y;k++)Hk-=Bj;}Ye Z9 v Hy l=Xj lowP[u],lowP[v]-1),r=Y0 highP[u],highP[v]-1)Zq l>r){Tp=1e5;Zf}Z4 f=Xx k){Zd prof[u][k]+prof[v][W0;};Y4 l<r Yb m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Y5 r=m;}Tp=Xy*f(l);}Cj K1(Za t){Q1=.72;bPrice=.55;L9=.48;Wr=4;Yo++u)Wx)Xd[We=Bf(Ka?sv(Ka*t-Ku(Ka-toll*Tp:-1e9;Zb Jl=0;Jl<Wr;Cq,Xv=Zz;Y9<N;++j Qd q=Jl%2?Xd[j][i]-Ch[j]:Xd[W4-L8[j]Zq q>Zz)Xv=Zz,Zz=q;Vk q>Xv)Xv=q;Vf Xv<-10)Xv=Zz<-10?0:Zz;Za&x=Jl%2?L8[i]:Ch[i];x=.55*x+.45*(bPrice*Xv+(1-bPrice)*Zz);}}Cj alternatives(Yw){Zb Jl=0;Jl<2;Cq;Y9<N;++j Y6 Yi[Jl%2?i:j]==1+Yi[Jl%2?j:i]Ue q=Jl%2?Xd[j][i]-Ch[j]:Xd[W4-L8[j];Zz=Xj q,Zz);Vf Zz<-10 Ue&x=Jl%2?L8[i]:Ch[i];x=(x+Zz)*.5;}}Cj Uy{X7.Wy,{});Xa<N;++a H8&Qq=X7[a];Ud<N;++b)if(Bf(W1)Qq.Zm b)Xc Yv=Y0 24,Zc(Qq Yl));partial_sort(Qq.Ym,Qq.Ym+Yv,Qq.Ql,Xx x,Zc y){Zd Xd[a][x]-Q1*L8[x]>Xd[a][y]-Q1*L8[y];});Qq.U3(Yv);}Cy.assign(Zx)N*24,0);J0.Wy,0);Xa<N;++a){J0[a]=Wm X7[a]Yl;Bk(X7[a].Ym,X7[a].Ql,Cy.Ym+Zx)a*24);}}Ys LinkHistory{Zc Yt Z5[16];Zr char Cz Z5[16][16],options Z5[16];Yu B4{Vy)Y9<Yv;j Hy n=0;Yk<Yv;k++H6 Yt[i][k]>=0&&Yt[i][k]!=Yt[W4)Cz[W4[n++]=k;options[W4=n;}}Zc alternative(Zc i,Zc j,Zr C0 Yb n=options[W4;Zd n?Cz[W4[(C0*n)>>8]:j Wo Yv=0,slot=0;Yu save(Yw){U2)Yt[Ur]][slot]=Uh(T2);slot=(slot+1)&15;Yv
=Y0 Yv+1,16);B4;}};Ze LinkHistory Y3;Vi V2 Z5,Uk Z5;Vi Bl Z5,active Z5,na;Vi rare,activeP;Vh conf,Q2;Yd updateCoalitions(B5 Y6 N<4)Zd;Vh ev Z5,tmp Z5;Ya+1<N;++i Yb a=Ur],b=Ur+1];ev[i]=B8 Ut(W1 Xc freq=0;Y9<Qm;j++)freq+=Y3.Yt[a][j]==b;Bl[a]=freq;ev[i]+=conf*(Kf+40*Yg)*freq/16.;tmp[i]=ev[i];}na=0;Bl[Z3.Hg]=0;Y9<N;j++H6 Bl[j]<rare)active[na++]=j;Zc qidx=((H0)*58)/100;J1(tmp,tmp+qidx,tmp+(H0))Vm thr=tmp[qidx]Xc Xz=0;U2 Y6 T2==N||ev[i]<thr||i-Xz+1>=16||!Zt(16)){Yz=Xz;k<=i;++k){V2[Xu]=i-k+1;Uk[Xu]=k-Xz+1;}Xz=T2;}}}Vi BADA Z5,Ws=0;Vh BESTV Z5;Yd refreshBad(Yw){Ze pair<Za,Zc>Wh Z5;Zc n=0;Yk+1<Hl Yb a=Xu,b=Z3[W0 Vm v=B8 Ut(W1;Wh[n++]={v-Xj v,B7)-L9*L8[b],a};}Ws=Xj 1,Y0 n,N/10));J1(Wh,Wh+Ws-1,Wh+n);Ya<Ws;++i)BADA[i]=Wh[i].Xv;}Jb propose(B5,V9&m,Zr Zs=0){Zu r0=Vc;Zi b0=Ks(r0 Ww,b1=Ks r0;if(N>=5&&b0<(Zs?3650722201u:2018634629u)Yb x=Wm(((Zu)b1*Ks N)Ww,y;{Ua xb=Yi[BADA[((b1 Hz)*Ks Ws)Hz]],msk=-Wm((Ws!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}Ua px=Z3[x];Zh Zi cs=Y0 Zs?Zs:24u,Ks J0[px]);Zu r1=Vc Xc prefDir=Pb(Zs Cm&&(r1 Ww<1073741824u C7=Y3.Yt[px][Zt(Qm)La y=V0;}Vk!cs||Ks(r1 Ww<687194767u)y=Wm(((Zu)Ks r1*Ks N)Ww;Y5{Zi k1=1u+Ks(((Zu)Ks r1*cs)Ww Xc entry=Cy[Zx)px*24+Zt(Wm k1)];y=Yi[entry&0xFFFF];prefDir=entry Hz;Vf Kl Zu r2=Vc Xc glim=(Zs||Ks(r2 Ww<2576980378u)?Y0 6,N):N;Zc Jm=1+Wm(((Zu)Ks r2*Ks glim)Ww;Zh Yq lt=x<y;Yq sd=(r2&1ULL)!=Pb(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zq Zs&&((r2>>42)&7ULL)<3ULL Yb clen=sd?V2[Z3[y]]:Uk[px];Jm=clen Wo a1=sd?x+1:C9,x-Jm+1),b1p=sd?y:x+1,c1=sd?Y0 H0,y+Jm-1):y-1;Zc b2=sd?Y0 x,y+Jm):Xj y+1,x-Jm+1);Xw=0;V7=lt?a1:y;Jg=lt?b1p:b2;V4=lt?c1:x;Wp;Yr}if(N>=3&&b1<1073741824u Yb p1=Zt(N),d=1+pickDist(Vd),p2=p1+d;if(p2>=N)Yc Xw=1;V7=p1;V4=p2;Jg=-1;deltaSwap(W2;Yr}Zi rl=Ks(Vc Ww Xc Wq=1+(rl>=2362232013u)+(rl>=3435973837u)Zq rl>=3951369912u)Wq=4+Zt(5)Xc d=pickDist(Vd),i=Zt(N);Zh Yq fw=(Vc&1ULL)!=0;Xw=0;V7=fw?i:i-d;Jg=fw?i+Wq:i;V4=fw?i+Wq+d-1:i+Wq-Pd(V7<0||Jg<=V7||V4<Jg||V4>=N)Yc Wp;Yr}Wl four(B5,V9&m,Zc Yy,Zc C1){Zu r=Vc Xc x=Zt(N),y Zq(r&7)<2&&Ws)x=Yi[BADA[Zt(Ws)]]Xc u=Z3[x]Zq(r&24)&&J0[u])y=Yi[Cy[24*u+Zt(1+Zt(Y0 12,J0[u])))]Vp];Vk(r&32)Cm Yb Qw[Zt(Qm)La y=V0 Ls y=Zt(N)Zq Kl Zc a=Y0 x+1,y),c=Xj x+1,y)Xc p=1+Zt(Yy),q=1+Zt(Yy)Zq(r&192)Lm)p=V2[Z3[y]],q=Uk[u]Zq((r>>12)&15)<(Zr)C1)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q Ls b=a+p,d=c+q;if(a<0||b>=c||d>N)Ct;m.j=c;Z4 cross=Lx Yb x=Uh(i-1),y=Uh(j-1),v=Uh(i),w=Uh(j);Zi l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v)Cu(h Vu);};cross(a,c);cross(b,d);Kj=(Yn[d]T1[b])*(Yx[c]By[a])-(Yx[d]By[b])*(Yn[c]T1[a]);Yr}Wl fourPrec(Zh Jz;Wn)Vl[Xu]H6 V0>=b&&V0<d)Yc Yz=c;k<d;k++)Zb v:Qg[Xu]H6 V0>=b&&V0<c)Yc Yr}Wl fourFeas(Zh Jz;Wn)if(k+d-b>hi[Xu])Yc Yz=c;k<d;k++H6 k+a-c<lo[Xu])Lp step=d-c-(b-a)Zq step)Yz=b;k<c;k++H6 k+step<lo[Xu]||k+step>hi[Xu])Yc Zd fourPrec(W2;Cj fourApply(Jz;Zc temp Z5;Z4 p=Ju;Bk(p+a,p+b,temp);Bk(p+c,p+d,Hp)Qu+a+(d-c),p+b,(c-b)*Y8);Bk(temp,Hp,p+d-(b-a));Bk(Hp,Hp+(d-c),p+a);s.W6(a,d-1);}Wl Q3(J7){Zd Xw==2?fourFeas(W2:Xw==0?feasibleBlock(W2:L7(W2;}Z6 Yu applyMove(Yh Y6 Xw==2)fourApply(W2;Vk Xw==0)applyBlock(W2;Y5 applySwap(W2;s.W5;}Ln deltaF(J7,Zc K2,Za Z2=Uj Y6 K2==0)Zd-Ck)Kj*Xy;Vj v=dlogqFast(s.G,Yg,Ck)Jd*0.001)-Z2*Ck)Kj*Xy-Ck)Jf*2e-6;Zd(H9+Kj>B&&Kj>0)?-Z8:v;}Vh C2(B5,Zc K2 Qd sum=B3 cnt T3 it=0;it<4000&&cnt<600;it++){Hr,K2)Zq d<0&&isfinite(d)){sum+=-d;cnt++;}}Zd cnt?(sum/cnt)/0.9:1e-6;}Ze Zo K3;Vh U4=-Z8;Jb Q4;Yd Yp(Yw Y6 Q4)Zd;if(H9>B)Zd;Za f=s.F(Hx f>U4){U4=f;K3=s;}Cj budgetPhase(Zk,X9,Lo){Zo
Bm=s;Za T0=C2(s,Vd,0),T=T0,Uw=Uj/T,Xz=Zv Zj long it=0;H9>B;it++Y6(it&255)Lm Qd t=Zv Zq t>Z1)Xi Za Vb=(t-Xz)/Xj 1e-9,Z1-Xz);T=T0*pow(1e-4,Vb);Uw=Uj/T;}Hr,0)Zq d<0&&Qe>=fastAccept(d*Uw)Tr!Q3(W2)Zf Vr Zq H9<Bm.Xb)Bm=s;}s=Lr(Bm);}Ys Zn{Ze V3 X8=1000000;Yq U5=Zp Zc X5=0,Y7 Z5={},D Z5,U6 Z5;alignas(32)X6 LOK[528],HIK[528],Xd[528];Yu adjust(Yw){Yk<Hl Yb&w=U6[Xu];w=Vq w+(D[k]?2:-1),4,20);}Wv s);Yk<Hl)Y7[W0=Y7[k]+D[k];X5=Y7[N];}Vi Xe(Zc v,C8){Zd Xj{0,V5-k,k-Vv});}Yu refresh(Yw,C8 C7=Xu;LOK[k]=V5-k;HIK[k]=k-Vv;Xd[k]=U6[v];D[k]=Xd[k]*Xe(v,k);}Yu Wv Yw){Yk<Hl)Lt,k)Wo Vx(Zh V9&m)J8 X5?Y7[To]-Y7[V7]:0;}Hh Reject>Yq run(Zc Q5,Zc to,Zc sh,Zc&Xo,Reject&U7)Zh{Zb j0=Q5;j0<=to;j0+=16 Yb mx=0,sum=Pb(j0+15<=to){Zb j=j0;j<j0+16;Cv;}}Y5{Zb j=j0;j<=to;Cv;}Vf mx>8)Yc Xo+=sum;if(U7(Xo))Yc}Yr}Hh Reject>Zc Vn(J7,Zc Ta,Reject U7)Zh{if(U5)Zd 0;Ua a=V7,b=Jg,c=V4;if(Xw==2 Yb j=m.j,d=c+1,z=-Ta Zq!run(a,b-1,d-b,z,U7)||!run(j,c,a-j,z,U7)||!run(b,j-1,d-j-b+a,z,U7))Zd X8;Zd z;Vf Xw Yb V6[c],u=Xe(x,c),v=Xe(y,a)Zq Xj Ka>8)Zd X8;Zd Xd[a]*u+Xd[c]*v-D[a]-D[c]Wo Xo=-Ta;if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)Zd X8 Zq!run(a,b-1,c-b+1,Xo,U7)||!run(b,c,a-b,Xo,U7))Zd X8;Zd Xo;}Yu Tb(J7,Zc Xo Y6 U5)Zd;Ua was=X5;X5+=Xo;Ua a=V7,c=V4;if(Xw==1){Lt,a);Lt,c)Ls Yz=a;k<=c;++k)Lt,k)Zq X5){Yz=was?a:0;k<=(was?c:H0);++k)Y7[W0=Y7[k]+D[k]Zq was&&Xo)Yz=c+2;k<=N;k++)Y7[k]+=Xo;}}};Vh rent;Ze Vj blend=0.253,alive=1.29,valuePrice=1.16;Ze Vj drop=2.4;Yd rerank(Yw,Zc u Yb i=Kk,Yv=H7 r=1./(Up)Vm Wh[24],Vg=0.002+100.0*Yg;Zc*Qq=Cy.data()+24*u;Zb v:X7[u]Yb j=V0,p=Uh(j-1)Vm join=sv(Ka*Yg Ut(Ka,lost=sv(p,v)*Yg Ut(p,v)Xc dv=Wz(v,i+(i<j)),du=Wz(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yn[j]T1[T2],pm=Yx[j]By[T2];dCv=Jh*pm-Ub*om;dCu=om*Ba[u]-pm*O[u]Ls{ll om1=Yn[T2]T1[j+1],pm1=Yx[T2]By[j+1],om2=Yn[i]T1[j],pm2=Yx[i]By[j];dCv=om1*Ub-pm1*Jh;dCu=O[u]*pm2-Ba[u]*om2;}Za penV=Vg*Y0 0.5,0.06*dv)+Vq 0.65*Za(dCv)*Xy,-0.5*Vg,2.0*Vg)Vm penU=Vg*Y0 0.5,0.06*du)+Vq 0.65*Za(dCu)*Xy,-0.5*Vg,2.0*Vg)Xc entry=((penV<=penU?2:1)<<16)|v;Za forgone=p<0?0:lost-Ch[p]Vm Xn=join-rent*Tp-L9*forgone-(1-L9)*L8[v]*Q1-Y0 penV,penU)-Vg*(0.25*abs(i-j)/N)Zq p>=0)Xn-=Q2*Vg*(Bl[p]/16.0)Zq v==X7[u].X0())Xn+=.35*Vg;Za z=join*r,reg=z-(L8[v]+Ch[u])*r,di=abs(T2-j),fee=r*Tp Vm pu=dCu*(r*Xy),pv=dCv*(r*Xy)Vm Lh=Vq Y0 pu+.1*du,pv+.1*dv),-1.,3.)Vm Hw=.29*Y0 8.,.2*Y0 du,dv))-.74*B6.2*du)-.54*B6.2*dv)Vm Li=1.9*z+3.02*reg-1.16*Xj 0.,reg)-1.18*forgone*r-1.37*B6 fee);Li+=Hw-.4*Y0 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X7[u].X0());Li-=alive*(p>=0?Bl[p]/16.:0.);Li-=valuePrice*(.39*Vq pu,-1.,3.)+.25*Vq pv,-1.,3.)-.24*Vq Y0 pu,pv),-1.,2.)+.71*Lh+.51*Vq Lh,0.,2.));Xn=(1.-blend)*Xn*(r*4.9)+blend*Li-drop*(T2==j)Xc k=Yv++;Y4 k&&Wh[Pj<Xn){Wh[k]=Wh[Pj;Qq[k]=Qq[Pj;--k;}Wh[k]=Xn;Qq[k]=entry;}}Vh initialExtraPrice(Yw Qd sum=Bd;Wx)sum+=abs(Za(Jh)*Yx[N]-Za(Ub)*Yn[N])*Xy;Zd Vq 0.003*N/(sum+0.1),0.45,4.0);}Vi tableQ Z5[32],slotsQ[25][32];Ze Zi Zl Bz;Yd fillQ(Zc u,Zr sh Yb cs=Y0 sh,(Zr)J0[u]);Ya<32;++i Yb h=slotsQ[cs][i];Lw[i]=cs?Cy[u*24+h]:u;}Cj initQ(Zr sh){Ya<=N;i++)Zl[i][N]=Zl[N][i]=0;Yz=1;k<=24;++k Qd prob=0,g=B3 j T3 i=1;i<=k;++i)g+=Uj/i;Ya<k;++i){prob+=g/k;g-=Uj/(T2);Y4 j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Yo++u){fillQ(u,sh);Wx)Zl[We=(sr(Ka&Ve+((sr(Ka Vu<<19);}}Vi oldP=2,GAP=6,coalP=3;Wl quick(B5,V9&m){Zu r=Vc Xc u=Je Zu(Zi(r))*N)Ww Zq Zc(r>>Ke(r Hz Vp)*na)Hz];Vk(r&3)Lm&&Ws)u=BADA[((r Hz Vp)*Ws)Hz]Xc id=0,x=Kk,e=Lw[(r>>35)&31]Xc v=e Vp;if(Je r>>47)&7)<oldP Cm){id=((r>>56)*Qm)>>8;Qw[id]Zq v<
0||Uh(x+1)==v){id=Y3.alternative(u,id,(r>>4)&255);Qw[id La}e=v Wo y=V0 Zq Kl Yq X2=x<y;Yq X3=((e Hz)&&((r>>40)&3))?Yq(e Vu:Yq(r>>42&1)Xc Jm=1+Je(r>>50 Vp)*GAP)>>14)Zq Je r>>43)&7)<coalP)Jm=X3?V2[v]:Uk[u];{if(X3?(x+Zc(X2)<V5-8||x+Zc(X2)>Vv+8):(y-Zc(X2)<J9-8||y-Zc(X2)>Qj+8))Yc Vf!(e Hz)&&oldP>Zc(r>>47&7)Cm Yb ref=id;Jm=Pd(X3){Y4 y+Jm<N&&Y3.Yt[Z3[y+Jm-1]][ref]==Z3[y+Jm])++Jm Ls{Y4 x>=Jm&&Y3.Yt[Z3[x-Jm]][ref]==Z3[x+1-Jm])++Jm;}}Zc z=X3?y+Jm:x+1-Jm;Zc a=V7=X2?Y0 x+1,C9,z)):y;Zc b=Jg=X2?(X3?y:x+1):Y0 x,Xj y+1,z))Xc c=X2?Xj y,Y0 N,z)):x+1;V4=c-1;Zc i=a?Z3[a-1]:N,j=Z3[b-1],k=Z3[c-1],A=Z3[a],D=Z3[b],C=c==N?N:Z3[c];Zi g=Zl[i][D]+Zl[j][C]+Zl[k][A],h=Zl[i][A]+Zl[j][D]+Zl[k][C];Jd=Zc(g&Xl-Zc(h&Xl;Jf=Zc(g Jj-Zc(h Jj;Kj=(Yn[c]T1[b])*(Uu)-(Yx[c]By[b])*(Uo);Yr}Vi crossed Z5[6],xc Z5,scan;Vh term,Jn;Ze X6 Lj Bz;Z6 Zc Bn(Yw,Zc a,Zc c Jc=Z3[a-1],v=Z3[c-1],V6[c];Zd Lj[u][y]+Lj[v][x]-Lj[u][x]-Lj[v][y];Cj pairCuts(Yw,Zc u Yb a=Kk+1,n=0,k[6]Zq a<N)Zb z=0;z<J0[u];z Hy b=Yi[Cy[24*u+z]Vp]Xc d=abs(b-a)Zq!b||d<2 Xt v=Z3[b-1],V6[b]Xc A=Wz(x,b)+Wz(y,a)Xc B=Wz(u,b-1)+Wz(v,a-1)Xc g=Bn(s,W1-Zc(term*28000*Ck(d)/N+.16*Y0 9,Y0 A,B)))Hx n>=6&&g<=k[5]Xt t=Y0 n,5);Y4 t&&k[Pk<g)k[t]=k[Pk,Hm[t]=Hm[Pk,--t;k[t]=g;Hm[t]=y;n=Y0 6,n+1);}xc[u]=n;}Wl braid(Lb,Zc Yy,Zc C1 Jc=Uz(N),x=Kk+1 Zq!xc[u]||x>=N)Lp y=Yi[Hm[Uz(1+Uz(xc[u]))]]Zq x>y)Qi(x,y)Zq!x||x+1>=y)Lp a=0,b=0,c=0,d=H7 Zz=-1e99;Y9<scan;j++){Zu w=Kb Xc i=1+Je(w Ww*Yy)Ww Xc k=(w&15)<(Zr)C1?i:1+Je(w>>8 Vp)*Yy)Hz)Xc A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zq!A||A<0||B>=C||D>=N Xt f=w&16?Bn(s,A,C):Bn(s,B,D);ll Xb=(Yn[D]T1[B])*(Yx[C]By[A])-(Yx[D]By[B])*(Yn[C]T1[A])Vm q=f-Xb*Jn;if(q>Zz)Zz=q,a=A,b=B,c=C,d=D,Kj=Xb;Vf!a)Ct;m.j=c;Z4 Cg=Lx Yb x=Pl,y=Z3[j-1],v=Ur],w=Z3[j];Zi l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v)Cu(h Vu);};Cg(a,c);Cg(b,d);Yr}Vh coins[4096];Vi multiK,nShift;Wl fan(Lb,Za Uw,Za Z2,Za slack,Za&Wi){Zu a=Kb,b=Kb Xc u=Je Zu(Zi(a))*N)Ww Zq Zc(a>>Ke(a Hz Vp)*na)Hz];Vk!(a&3)&&Ws)u=BADA[((a Hz Vp)*Ws)Hz]Xc i=Kk+1,e=Lw[a>>35&31],v=e Vp;if(Zc(a>>46&7)<oldP Cm){Qw[(a>>56)*Qm>>8 La e=v Wo j=V0 Zq i==j||i-1==j)Yc Yq X3=e Hz&&(a>>40&3)?Yq(e Vu:Yq(a>>42&1)Zq X3?Wz(v,i-(i>j))>8:Wz(u,j-(i<=j))>8)Lp x=i==N?N:Ur],y=!j?N:Z3[j-1];ll q=Yn[j]T1[i],p=Yx[j]By[i]Vm P=Xy*Z2*p,Q=Xy*Z2*q;Zc Jm=Zc(a>>43&7)<coalP?(X3?V2[v]:Uk[u]):1+Je(a>>50)*nShift)>>14)Xc mn=i<j?(X3?j+1:0):j+1,mx=i<j?(X3?N:i-1):i-Pd(mn>mx)Lp k=X3?Y0 mx,j+Jm):Xj mn,i-Jm);Zi l=Zl[We,h=Zl[u][x]+Zl[y][v];Vj Vg=Yg*Kf;Za th=1/Uw,Zz=B3 kept=-1;Zb t=0;t<multiK;t Hy w=k+(X3?t:-t)Zq w>mx||w<mn)w=X3?mn+t-1:mx-t+Pd(w<mn||w>mx)Xi Zc o=w?Z3[w-1]:N,d=w<N?Z3[w]:N;Zi ge=l+Zl[y][d]+Zl[o][x],Ta=h+Zl[o][d]Xc dg=Zc(ge&Xl-Zc(Ta&Xl,dr=Zc(ge Jj-Zc(Ta Jj Vm Jo=coins[b&4095]*th;Za z=slack+dg*Vg-dr*2e-6-(Yn[w]T1 H2*P+(Yx[w]By H2*Q+Jo;if(z>Zz){Zz=z;Wi=Jo;kept=w;Jd=dg;Jf=dr;Xi}b>>=12;Vf kept<0)Yc k=kept;V7=Y0{i,j,k});V4=Xj{i,j,k})-1;Jg=i+j+k-V7-V4-1;Kj=(Yn[k]T1 H2*p-(Yx[k]By H2*q;Yr}Vi maxBlock,extendC;Jb lift(Yh,Zn&w,Za Jo,Un,RNG&r Xh=To;Yq Xg=b-a<c-b;if(Y0 b-a,c-b)>4||c-a<3)Yc Zu keep[8]={};Z4&Qq=Xg?L2:L1;Z4 Cg=Xx v H8*p=&Qq[Lf*v]Ug z=0;z<Lf;z++)keep[z]|=p[z];}Xc l=Xg?b:a,h=Xg?c:b;Yz=Xg?a:b;k<(Xg?b:c);k++)Cg(Xu)Xc p Z5,t Z5,n=0,f=0;Yq spread=extendC&&Uz(16)<extendC;Zc Q6=-1;Zb d=0;d<h-l;d Hy k=Xg?l+d:h-d-1,x=Xu;Yq force=keep[x>>6]>>(x&63)&1 Zq!force&&spread&&k==Q6){force=Ki Cg(x);Vf force Y6 n>=maxBlock)Yc t[n++]=x;if(spread&&((Xg?V2[x]:Uk[x])>1))Q6=k+(Xg?1:-1)Ls p[a+f++]=x;Vf!n||!f)Yc if(Xg){Bk(Lu+a,Lu+b,p+a+f);Bk(t
,t+n,p+c-n)Ls{Tc(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Bk(Lu+b,Lu+c,p+a+n)Wo dg=0,de=0,Vn=-w.Vx(m),u=Uh(a-1),v=u;ll po=Yn[a],dc T3 i=a;i<=c;i Hy x=i==c?Uh(c):p[i],y=Uh(i);Zi j=sr(u,x),k=sr(v,y);dg+=Zc(j&Ve-Zc(k&Ve;de+=Zc(j Vu-Zc(k Vu;u=x;v=y;if(i==c)Xi Zc d=Wz(x,i)Zq d>8)Yc Vn+=d*w.U6[x];dc+=(po-Yn[Yi[x]])*Ba[x];po+=O[x];Vf H9+dc>B||dg*Kf*Yg-de*2e-6-Z2*dc*Xy+Jo<=Zw*Vn)Yc Bk(p+a,p+c,Lu+a);s.W6(a,c-1);H9+=dc;s.Gi+=dg;s.Ei+=de;s.H1;w.Tb(s,m,Vn);Yr}Vh Bo[65536],therm,baseNoise;Vi lenG,keepG;Jb heatBath(Lb,Za Uw,Un,Za&Wi Yb a=(Ws&&Uz(4)Lm)?(Yi[T4]+1)%N:Uz(N)Xc Wq=Y0 N-a,Uz(16)<keepG?V2[Z3[a]]:1+Uz(lenG))Xc b=a+Wq,V6[b-1],lo0=0,hi0=N-Wq;Zb i=a;i<b;i++Jc=Ur];lo0=Xj lo0,J9-i+a);hi0=Y0 hi0,Qj-i+a)Ug v:Qg[u]H6 V0<a)lo0=Xj lo0,V0+1);Vl[u]H6 V0>=b)hi0=Y0 hi0,V0-Wq);Vf lo0>hi0)Lp l=Uh(a-1),h=Uh(b);Z4 Xn=Lx){Zi z=sr(i,j);Zd Zc(z&Ve*Yg*Kf-Zc(z Vu*2.e-6;}Vm Q1=Z2*Xy*(Uu),beta0=Z2*Xy*(Uo)Vm c0=Xn(l,x)+Xn(y,h)-Xn(l,h)-Q1*Yn[a]+beta0*Yx[a];Zr Vt=Kb Vp;Za T=therm/Uw,ss=B3 Qp=-1;Za Zz=c0+T*baseNoise*Bo[Kb Vp]-Y0 2.e-3,Zw*8);Yz=lo0;k<=hi0+Wq;k++Y6(k>=a&&k<=b)||(k<a?k:k-Wq)<lo0||(k<a?k:k-Wq)>hi0 Xt i=Uh(k-1),j=Uh(k)Vm z=Xn(i,x)+Xn(y,j)-Xn(i,j)-Q1*Yn[k]+beta0*Yx[k]Vm nx=Bo[(Vt+k)Vp]*T;if(z+nx>Zz)Zz=z+nx,Qp=k,ss=nx;Vf Qp<0)Yc V7=Y0 a,Qp);V4=Xj b,Qp)-1;Jg=Qp<a?a:b;Wp;Wi=Xj 0.,ss);Yr}Vi invK,invQ Z5[12],nr Z5;Yd Us{Z9 v Hy n=H7 Qh[12];Ye{if(Xd[We<-1e6 Ue x=Xd[We-Q1*Ch[u]Xc t=Y0 11,n)Zq n==12&&x<=Qh[11])Zf Y4 t&&x>Qh[Pk)Qh[t]=Qh[Pk,Ts[t]=Ts[Pk,t--;Qh[t]=x;Ts[t]=u;n=Y0 12,n+1);}nr[v]=n;}}Vi layers;Vh Td,Lk,recovery;Vh weightR,limitR,pruneR,Te;Ze array<ll,3>oldKey[24];Vi W7;Vi tick,Bp;Vh caution;Vi dead Bz;Vi nextK,stepK;Z6 Yu turn(Kv,Zh V9&m,Zc Xo Y6 w.U5){Vr;Zd Wo*p=Ju+V7,x=Tw<y){Qo(t,p,Y8*x)Qu,T5;Qo(p+y,Ce+y,p,Y8*x);Qo(p,t,Y8*y)Wo was=w.X5;w.X5+=Xo;Zc Xz=was?Pe[V7]:0;ll o=Yn[V7],r=Yx[V7];Yz=V7;k<=V4;k Hy v=Xu;Z4&z=data0[v];V0=k;Yn[W0=o+=z.o;Yx[W0=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Xd[k]=w.U6[v];w.D[k]=b*C9,Xj l,h));Pe[W0=Xz+=w.D[k];Vf w.X5 Y6!was)fill(Pe+1,Pe+V7+1,0)Zq!was)fill(Pe+V4+2,Pe+N+1,Xz);Vk Xo)Yz=V4+2;k<=N;k++)Pe[k]+=Xo;}s.W5;}Jb Tf;Jb Ll(Kv,Zh V9&m,Za room,Un,Zc Wr Y6 Wr==W7)Tf=Zp Zc Ta=w.Vx(m);oldKey[Wr]={H9,s.Gi,s.Ei};Z4 no=[]Wm{Yc}Xc v=Pm,m,Ta,no)Zq v==w.X8)Yc turn(s,w,m,v);room-=v*Zw;Zc cuts[3]={V7,V7+To-Jg,To}Xc g=-1;Za low=1e5;Yz:cuts)if(k&&k<N Yb x=Z3[Pj,y=Xu Lc Vm z=Ca-.002*((e Jj*Kf)-Ch[x]-L8[y]Zq z<low)g=k,low=z;Vf g>0 Jc=Z3[g-1],v=Z3[g]Xc limit=Y0 J0[u],stepK)Xc n=Y0 invK,nr[v])Vm Zz=Wr?-Lk:0.,remain=H7 Bq=Wr?-Lk-limitR*Te:0.;Za ceiling=Wr?pruneR*Te:0.;V9 more,C3;Zc arg1=N,arg2=N;Zh Yq branch=Wr&&!Tf;Za Xv=Zz,K4=0.;Zc Jp=limit+n;Zc trials=Jp?nextK:B3 z0=0,Wq=1;Zc a0=Z3[g-1],b0=Z3[g];Zi Ta=Zl[a0][b0]Ug t=0;t<trials;t+=2 Yb z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;Zc i=g,j=g;if(z<limit)j=Yi[Cy[u*24+z]Vp];Y5 i=Yi[Ts[z-limit]]+1;Zc Jm=Wq Zq++z0==Jp)z0=0,++Wq;if(i==j||i==j+1 Xt a=Y0 i,j),b=Xj i,j)Xc xi=i==g?a0:Pl,yi=i==g?b0:i==N?N:Ur],xj=j==g?a0:j?Z3[j-1]:N,yj=j==g?b0:Z3[j];Zi one=Zl[xi][yj],two=Ta+(i==g?Zl[xj][yj]:Zl[xi][yi]);ll po=Yn[i],pp=Yx[i],O2=Yn[j]-po,P2=Yx[j]-pp;Zc k0=i>j?Xj a+1,b-Jm):C9,a-Jm),k1=i>j?Y0 b-1,a+Jm):Y0 N,b+Jm)Ug X3=0;X3<2;X3 Hy k=X3?k1:k0;if(k==a||k==b)Zf V9 h;Zc L=h.a=Y0 a,k),D=Xj b,k),C=h.b=a+b+k-L-D;h.c=D-Pd(L==V7&&D-1==V4&&C==cuts[1]Tr!w.U5&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8)Xt xk=k?Z3[Pj:N,yk=k<N?Xu:N;Zi A=one+Zl[xj][yk]+Zl[xk][yi],Z=two+Zl[xk][yk];h.dGi=Zc(A&Xl-Zc(Z&Xl;h.dEi=Zc(A Jj-Zc(Z
Jj;h.dC=(Yn[k]-po)*P2-(Yx[k]-pp)*O2;Za rem=room+h.dGi*Kf*Yg-Ko*h.dEi-h.dC*Z2*Xy;Zc d=w.Vx(h)Zq rem+Zw*d<=Bq Xt p=Pm,h,d,Xx z){Zd rem<=Zw*z+Bq;}Hx p==w.X8||rem<=Zw*p+Bq Ue Kg=room+deltaF(s,h,1,Z2)Vm K5=Kg-Zw*p;if(K5<=Bq)Zf array<ll,3>Wh{H9+h.dC,s.Gi+h.dGi,s.Ei+h.dEi}Xc ix=Wr;Y4 ix<=W7&&oldKey[ix]!=Wh)ix++Zq ix<=W7 Tr K5>0 Y6!Y1,h))Zf turn(s,w,h,p);Yr}{Z4 weak=Xx x,Zc y Y6 x==N||y==N)Zd 0.;Za q=Ch[x]+L8[y]Lc;Zd q-Ca+.002*((e Jj*Kf);}Vm opt=Xj{weak(xi,yj),weak(xj,yk),weak(xk,yi)});K5+=Y0 ceiling,weightR*opt)Zq K5<=H4 Xt x=Z3[L],y=Z3[D-1]Zq tick-dead[x][y]<Bp)K5-=caution*Te;if(K5<=H4||!Y1,h)Tr K5>Zz Y6 branch)C3=more,Xv=Zz,K4=remain;Zz=K5;more=h;remain=Kg;arg1=x;arg2=y;}Vk h.a!=more.a||h.b!=more.b||h.c!=more.c){C3=h;Xv=K5;K4=Kg;}Bq=Xj Bq,H4-ceiling);}}Vf more.b Y6 Ll(s,w,more,remain,Lv,Wr-1))Yr dead[arg1][arg2]=tick;if(C3.b&&!Tf){Tf=Ki if(Ll(s,w,C3,K4,Lv,Wr-1))Yr}}}V9 inv;inv.a=V7;inv.c=V4;inv.b=cuts[1];inv.dC=-Kj;inv.dGi=-Jd;inv.dEi=-Jf;turn(s,w,inv,-v);Yc}Ys Survival{Zc H5=0,n Z5,X1 Z5;Yu Tb(Yw){++H5 Qf Jc=Xu,v=Uh(k+1)Zq n[u]&&X1[u]==v)n[u]++;Y5 n[u]=1,X1[u]=v;}}Za strength Y2 J8 n[a]&&X1[a]==b?B6 Za(n[a])/Xj H5,1)):0.;}}U8;Ys Trellis{using U64=Zu;Ze V3 M=3841,H=8192,K=12288,J=4096;Ys Arc{J2 v,Q6;Pc Front{Zc tail,Yt;Za score;Pc Set{U64 Wh;Zc head;ll U9;U64 sig;Pc Map{Set Wt[M+1]Xc Yv=B3 Qq[H]={};X6 Wu[4][J],Yt[4][M+1];Yu Wv){Yv=0;memset(Qq,0,sizeof(Qq));memset(Wu,0,sizeof Wu)Wo slot(U64 x){Zr g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Y4 Qq[g]&&Wt[Qq[g]].Wh!=x)g=(g+1)&(H-1);Zd g Wo Cg(U64 x,U64 sig=0 Yb&i=Qq[slot(x)]Zq!i){i=++Yv;Wt[i]={x,-1,0,sig};Ud<4;b++H8&w=Wu[b][(sig>>(b*12))&(J-1)];Yt[b][i]=w;w=i;}}Zd i;}}tables[2];Front line[2][K];Arc choice Z5[K];X6 p[M]Z5;U64 Wh[512],Qy[M],tag Z5,K6[M]Xc n=B3 Br=3840;Za Xz=0.283,Yt=Xz;Trellis(){RNG r(93979)Ug z=0;z<512;z++){Wh[z]=(Kb&~511ull)|z;if(z<505)tag[z]=Kb&~(U64(J-1)<<((z&3)*12));}}Yu save(Yw,Za Vb Y6 Vb<Yt||n>=Br||n>=M-1)Zd;copy_n(Ju,N,p[n++]);Yt+=(.985-Xz)/Br;}Yu solve(Zk,Za Tg,Zc Wa=0,Za Z2=1.){copy_n(Ju,N,p[n])Xc r=n+1-Wa;Wb(Qy,r,0);Wb(K6,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->Wv);x->Wt[x->Cg(0)].head=0;u[0]={N,-1,0}Vm Wj=Yg*Kf;Za Zz=Wf;Zc end=-1,idx=-1;Za Wi=0;Z4 w=[&]Y2{Zi h=B9;Zd(h&Xl*Wj-(h Jj*Ko;}Xc by[M]Qf Y6!(k&3)&&Zv>Tg)Xi y->Wv);Y9<r;j Hy v=p[j+Wa][k];Qy[j]^=Wh[v];K6[j]^=tag[v];by[j]=y->Cg(Qy[j],K6[j])Wo q=B3 ref=Xu,Q2=k?Z3[Pj:N;Wi+=w(Q2,ref)T1[k]*Ba[ref]*Xy*Z2;Zb h=1;h<=x->Yv;h++){Set&Q5=x->Wt[h]Zq Q5.head<0)Zf Ud<4;b++)Zb t=y->Wu[b][(Q5.sig>>(12*b))&(J-1)];t;t=y->Yt[b][t]){U64 Xo=Q5.Wh^y->Wt[t].Wh;Zc z=Xo&511 Zq(z&3)!=b||z>=N||Xo!=Wh[z]||lo[z]>k||hi[z]<k Ue Kg=-1e30;Zc arg T3 i=Q5.head;i>=0;i=u[i].Yt Qd f=u[i].score+w(u[i].tail,z)Zq f>Kg)Kg=f,arg=i;}Kg-=Q5.U9*Ba[z]*Xy*Z2;Set&to=y->Wt[t];to.U9=Q5.U9+O[z]Zq q>=K)Zf choice[k][q]={(J2)z,(J2)arg};v[q]={z,to.head,Kg};to.head=q;if(t==by[r-1]Yb X1=k+1<N?Z3[W0:N;Za f=Kg-Wi+w(z,X1)-w(ref,X1)Zq f>Zz)Zz=f,end=k,idx=q;}++q;}Vf!q)Xi Qi(Ka;Qi(x,y);Vf end<0)Zd;Z4 Ci=Z3;Yz=end;k>=0;k--H8 a=choice[k][idx];idx=a.Q6;Ci[k]=a.v;Vf X4(Ci)&&scoreF(Ci)>s.F()+Wf Y6 fullCost(Ci)<=B)s.Wv Ci),Yj Vk Z2<2.5&&Zv<Tg)solve(s,Tg,Wa,Z2==1.?1.5:2.5);}}};Ze Trellis net;Ys Flow{Zu known Z5[8]={};X6 Q6 Z5={},Lh Z5={}Xc periods=H7 turn=1.,nov=1.,response=1.,switched=-1.;Yu observe(Yw,Za Xp Yb dif=0,Cg=0,dist=0 Qf Jc=Xu,v=k==H0?N:Z3[W0;Zu&Qq=known[u][v/64],h=Qb(v&63);dif+=v!=Q6[u];Cg+=!(Qq&h);Qq|=h;dist+=Y0 12,abs(Lh[u]-k));Lh[u]=k;Q6[u]=v;Vf++periods==1)Zd
;Za z=dif+.03*N;turn+=.2*Ck(dif)/N-turn);nov+=.2*(Cg/z-nov)Vm movement=Vq dist/(9.*z)-(1.23-.46*Xp),-.55,.55);response=exp(0.5625*movement)Vm detect=nov;if(switched<0&&Xp<Td&&Xp>=.18&&detect<0.07){switched=Xp;Td=Xp;}}}Kx;Ys Pivot{Zc mode=1,extent=12,outer=5;Zc every=2048,C1=5;Za heat=.35,Xz=.28;Ys Option{ll Xb;Za Wh;Zc cut,K5,risk,Xo;Pc List{Option a[16]Xc n,edge;Yu put(Option q Yb j=n++;Y4 j&&a[j-1].Wh<q.Wh)a[j]=a[j-1],--j;a[j]=q;}Pc Pick{V9 m;Zc mid=0,Xo=H7 Xn=0,Wh=0;};Vh jitter(Za amp,Zr C0,Zc u,W3 amp*Bo[((C0^Zr(u*509+v))*0x9e3779b9u)Hz];}Yq choose(Yw,Zh Zn&w,Zc h,Un,Za Jo,Za scatter,Zr C0,Pick&Ci){List X2[41],Xg[41]Xc sizes[2]={};Vj Wj=Yg*Kf;Zh Yq clean=Bc+s.G>=1.;Ua f=Z3[h-1],t=Z3[h];Zr Bj=Zl[f][t]Ug X3=0;X3<2;X3 Hy n=X3?N-h:h;Z4 groups=X3?Xg:X2;Zb Q7=0;Q7<=Y0 n-1,extent);Q7 Hy i=X3?h+Q7:h-Q7;Zc u=X3?Ur]:Pl Zq Wz(u,h-1+X3)>8||(!Q7&&mode==2))Zf Z4&q=groups[sizes[X3]];q.n=0;q.edge=u Zq!Q7)q.put({0,0,h,0,0,0});Y5 Zb Wq=1;Wq<=Y0 n-Q7,outer);Wq Hy c=X3?i+Wq:i-Wq;V9 m;V7=X3?h:c;Jg=i;V4=(X3?c:h)-1 Zq!Y1,m))Xi Zc Xo=Pm,m,w.Vx(m),[]Wm{Yc}Hx Xo==w.X8 Xt p=c?Z3[c-1]:N,d=c<N?Z3[c]:N;Zr Ta=Zl[p][d]+Zl[Pl][Ur]];Zr Li=X3?Zl[p][t]+Zl[Pl][d]:Zl[p][Ur]]+Zl[f][d]Xc g=Zc(Li&Xl-Zc(Ta&Xl,r=Zc(Li Jj-Zc(Ta Jj;ll money=(Yn[To]T1 H2*(Yx[i]By[V7])-(Yx[To]By H2*(Yn[i]T1[V7]);q.put({money,g*Wj-r*Ko-money*Z2*Xy-Xo*Zw,c,g,r,Xo});Vf q.n)++sizes[X3];}}Xa<sizes[0];a++)Ud<sizes[1];b++H8&x=X2[a];Z4&y=Xg[b]Xc u=x.edge,v=y.edge Zq(u==f&&v==t)||(mode==3&&u!=f&&v!=t))Zf Zr e=Zl[We Xc g=Zc(e&Xl-Zc(Bj&Xl,r=Zc(e Jj-Zc(Bj Jj Vm C4=g*Wj-r*Ko+Jo;Za noise=jitter(scatter,C0,Ka Vm Qx-1.e-12;Ya<x.n;i++H8&l=x.a[i]Zq clean&&l.Wh+y.a[0].Wh<cutoff)Xi Y9<y.n;j++H8&z=y.a[j]Zq clean&&l.Wh+z.Wh<cutoff)Xi V9 m;V7=l.cut;V4=z.cut-1;Jg=Kk+1;m.j=V0;Jd=g+l.K5+z.K5;Jf=r+l.risk+z.risk;Kj=l.Xb+z.Xb;Zc Xo=l.Xo+z.Xo;Za d=Uc,1,Z2)-Zw*Xo;if(d+Jo<=0 Ue X5=d+Jo+noise;if(X5>Ci.Wh)Ci={m,h,Xo,d,X5},Qx-1.e-12;}}}Zd Ci.mid!=0;Cj apply(Kv,Zh Pick&Ci H8&m=Ci.m;Zc h=Ci.mid;Z4 b=Lu Zq Jg<h)rotate(b+V7,b+Jg,b+h)Zq m.j>h)rotate(b+h,b+m.j,b+To);T6 s.W5;w.Tb(s,m,Ci.Xo);}Yq drive(Kv,RNG&r,Za Uw,Un Yb h=1+Uz(H0)Zq Ws&&Uz(8)<C1)h=Y0 H0,Yi[T4]+1);Pick a;Zr C0=Kb Zq!choose(s,w,h,Lv,coins[C0&4095]/Uw,heat/Uw,C0,a))Yc apply(s,w,a)Zq!w.X5)Yj Yr}};Yd refreshValues(Yw){Xa<N;++a){B7=-1e9;Zb c:X7[a])B7=Xj B7,sv(a,c)*Yg Ut(a,c)-L9*L8[c]);}Cj mirror(Kv,Zr Zs){Be=!Be;Qi(O,Ba);Qi(Qg,Bb);Qi(L1,L2);Tc(topo.Ym,topo.Ql);Vy Yb l=lo[i];lo[i]=H0-hi[i];hi[i]=H0-l;Cc};Qi(Ch[i],L8 H2;xc[i]=0;Y9<i;j++){Qi(SR[i*N+j],SR[j*N+i]);Qi(Lj[W4,Lj[j]H2;Qi(tax[W4,tax[j]H2;Qi(Xd[W4,Xd[j]H2;Qi(dead[W4,dead[j]H2;}}Zb t=0;t<Qm;t Hy a Z5;Wb(a,N,-1);Yf Yb Qw[t]Zq v>=0)a[v]=u;}Ye Y3.Yt[u][t]=a[u];}Y3.B4;Z4 flip=[&](Zo&x){Tc(x.p.Ym,x.p.Ql);x.W6(0,H0);};Qi(V2,Uk)Zq U8.H5){Survival tmp{};tmp.H5=U8.H5;Wb(tmp.X1,N,-1)Kw Yb b=U8.X1[a]Zq b>=0)tmp.X1[b]=a,tmp.n[b]=U8.n[a];}U8=tmp;Vf Kx.periods Yb Ta Z5;Wb(Ta,N,N)Kw){Ta[Kx.Q6[a]]=a;Kx.Lh[a]=H0-Kx.Lh[a];}copy_n(Ta,N,Kx.Q6)Kw){Kx.known[a][N/64]&=~(Qb(N%64));Ud<a;b++H8&x=Kx.known[a][b/64];Z4&y=Kx.known[b][a/64]Zq((x>>(b%64))^(y>>(a%64)))&1)x^=Qb(b%64),y^=Qb(a%64);}}}flip(s);flip(K3);w.Wv s)Qf)Pe[W0=Pe[k]+w.D[k];Ya<Hi;i++)Tc(net.p[i],net.p[i]+N)Xc lower Z5,upper Z5;Yf Yb a=J9,b=Qj Ug v:Qg[u])a=Xj a,V0+1);Vl[u])b=Y0 b,V0-1);lower[u]=a;upper[u]=b;}Vj local=.47,dis=.65,Xb=.72;Ye V8(Xd[We>-100. Yb i=Kk,j=V0;Z4 penalty=Xx a,C8,Zc d Yb Qp=k-(d<k)Vm charge=Za((Yn[k]T1[d])*Ba[a]-(Yx[k]By[d])*O[a])*Xy;Zc Jm=C9,Xj lower[a]-Qp,Qp-upper
[a]));Zd Xb*Vq charge,-.4*Te,2.*Te)+dis*Te*B6.24*Jm);}Vm fee=Y0 penalty(u,j,i),penalty(v,T2,j));Xd[We=sv(Ka*Yg-Ku(Ka-.075*Tp-local*(fee+Te*.55*abs(i-j)/N);}Jk;Jw;}Ze V3 archEvery=32,archLen=5;Ze constexpr Za archStart=.29,archHeat=1.3;Jb arch(Kv,RNG&r,Za Uw,Un Jc=Uz(N)Zq Ws&&Uz(3)Lm)u=T4 Xc v=Lw[Uz(32)]Vp;if(Uz(3)Lm&&nr[u]){v=u;u=Ts[Uz(Y0 nr[v],5))]Wo b=Kk+1,c=V0 Zq b+2>c)Lp l=Y0 b,1+Uz(archLen)),q=Y0 N-c,1+Uz(archLen)Hx Uz(2))l=Uk[u]Zq Uz(2))q=V2[v]Xc a=b-l,d=c+q;if(a<0||d>N)Lp lo0=Xj{b+1,J9-4,V5-5}),hi0=Y0{c-1,Qj+6,Vv+5}Hx hi0<lo0)Yc ll L=Uo,R=Yn[d]T1[c],P=Uu,Q=Yx[d]By[c]Xc V6[d-1],i=a?Z3[a-1]:N,j=d==N?N:Z3[d],f=Z3[b],t=Z3[c-1];Zr Cg=Zl[i][f]+Zl[t][j]+Zl[We;Zr sub=Zl[i][x]+Zl[u][f]+Zl[t][v]+Zl[y][j]Vm temp=archHeat/Uw;Za Zz=0;Pivot::Pick Ci;Zb h=lo0;h<=hi0;h Hy k=Z3[h-1],z=Z3[h];Zr A=Cg+Zl[k][x]+Zl[y][z],B0=sub+Zl[k][z];V9 m;Tt=b;m.j=c;V4=d-1;Jd=Zc(A&Xl-Zc(B0&Xl;Jf=Zc(A Jj-Zc(B0 Jj;Kj=(Yn[h]T1[b])*P-(Yx[h]By[b])*L+(Yx[c]By[h])*R-(Yn[c]T1[h])*Q;Za K4=coins[Kb&4095]*temp;Za raw=Jd*Yg*Kf-Jf*2.e-6-Kj*Z2*Xy+K4;if(raw+Zw*w.Vx(m)<=Zz)Zf V9 p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;Z4 no=[]Wm{Yc}Xc X2=Pm,p,w.Vx(p),no)Zq X2==w.X8 Xt Xg=Pm,p2,w.Vx(p2),no)Zq Xg==w.X8 Ue Xo=Uc,1,Z2)+K4-Zw*(X2+Xg)Zq Xo<=Zz||!Y1,p)||!Y1,p2))Zf Zz=Xo;Ci={m,h,X2+Xg,Xo,Xo};Vf!Ci.mid)Yc Pivot::apply(s,w,Ci)Zq!w.X5)Yj Yr}Ys Drift{J2 lag[32]Z5;Zc at=H7 ema=-1;Za observe(Yw,Zc n,Za goal,Zc Kn,Za Th,Za Q1 Yb different=0,index=at++%n;Vy Jc=Ur],v=Uh(T2);different+=lag[index][u]!=v;lag[index][u]=v;Vf at<=n)Zd 1.;Za Bs=(different+.05*N)/(Kn+.05*N)Vm ref=(N*(1.-exp(-Th*8192*n*.46/N))+.05*N)/(goal+.05*N)Vm rel=Vq Bs/ref,.35,2.5)Zq ema<0)ema=rel;ema+=.17*(rel-ema);Zd pow(ema,Q1);}}drift;Yd anneal(Zk,X9,Lo,Za heat=Uj,Za mu0=Bd Y6 heat>.5&&N>=50)K1(Qn+s.G));Vj curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;Ua mode=1,Yy=4,C1=6;Vj factor=2.09,initprice=0.71,pEnd=0.747;scan=2;term=.6;Za qq=1./L6;Jn=29000/(qq*100+.002);U2){xc[i]=0;Y9<N;++j)Lj[W4=Zc(Jn*(qq*sv(i,j)-Ku(i,j)));}Jn*=Xy;Vj live=0.874,kept=1.4,rho=.27,Kz=.05;Za ema=-1;Zc hist Z5;Vy)hist[Ur]]=Uh(T2);Ua chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Za&d:Bo Qd u=(Zt(1048576)+.5)/1048576.;d=-log(-log(u));}weightR=.9;limitR=.5;pruneR=.7;Te=Up;layers=7;recovery=2.18;nextK=30;stepK=5;Td=.34;Vj grantW=0.76,gateW=1,radiusW=1.5;Ua freq=8;caution=.6;Bp=17;Vj lose=2.52;invK=stepK;if(invK&&N>=50)Us Vm Xp=0;Vj ramp=lose*1.875,pivot=.018;Ua liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Ya<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP=5;conf=1.5;Q2=.06;rent=.05;Zh Yq adapt=N>=20,Xq=heat>0.5;if(Xq){Qm=Y3.slot=0;Wb(V2,N,1);Wb(Uk,N,1);}Za Vg=0.001+38.0*Y0 0.01,Yg)Vm T0=adapt?Vg*(Xq?0.38:0.135):heat*C2(s,Vd,1)Vm Tend=adapt?Vg*0.055:T0*1e-4;Za Uw=Uj/T0,adj=Bd;long X1=H7 Xz=Zv,invDur=Uj/Xj 1e-9,Z1-Xz);Yj long Ux=0,Va=0;Zn Hw;Zo peak;Za K7=-Z8;Zc arcs=0 Zj Zh Z4&Qq:Bb)arcs+=Zc(Qq Yl);Zh Zr Zs=N<50?0u:(4*arcs<N?6:13);Ua fq=15-mode;if(Zs)initQ(Zs);Yq K8=Hj&&H9<=B;if(K8){Wb(Hw.U6,N,4);Hw.Wv s);Hw.U5=Ki Ye if(J9||Qj!=H0)Hw.U5=Zp}Za control=Uj;Zc Wk=0;Vj extra=(Hj)?initialExtraPrice(s):Bd;Za Zw=Bd,Z2=Uj;Z4 Ti=[&](){K8=Zp if(!Wd)Zd;Z4 p=Qz(Z3)Zq X4(p)&&Uv<=B)s.Wv p);Y5 s=K3;Wd=0;Yj}Vm Jq=.625;Za Tj=.45;Za burden=0,K2=H7 wave=.34,wake=B3 pairA Z5,pairB Z5,paid Z5,np=0;Z4 clearWave=[&](Y6!Q4)Zd;Ya<np;i Hy a=pairA[i],b=pairB[i];SR[a*N+b]-=Zr(paid H2<<17;B9-=Zr(paid H2<<19;}Q4=Zp np=0;Lz.syncGE(Hx!Wd)Yj};constexpr
Za sens=.92,goalTune=1.1,startLag=.28;V3 tau=15;Ze Pivot dual;RNG pivotRng(Vd.s^0xabb195c18ULL)Zj;;Va++Y6(Va&255)Lm Qd t=Zv;tick=1+Bp+Zc(Va>>10)Zq t>Z1)Xi Za Vz=(t-Xz)*invDur;Za Vb=Vz;if(Zs Qd L5=Vz+.36*Vz*(1-Vz)Zq K8&&!Cn)){burden+=.14*(Wd/Za(N)-burden)Vm relative=burden/(.002+2.3*exp(-8*L5))Vm lead=Vq.044*log(.2+relative),-.05,.1);K2+=.09*(lead-K2);}Vb=Vq L5+K2*B6(1-Vz)*6),Vz,1.);}Xp=Vb;if(Q4&&(Vb>=wake||Vb>=Tj||Vb>=Jq||Vb>=.965))clearWave(Hx K8&&!Q4&&Vb>=wave&&Vb<.925&&Vb+.01<Tj&&Vb+.009<Jq){wave=Vb+.036;wake=Vb+.007;Zc amount=Vq Zc(1.8e6/Uw),60,520);Yz=1;k<N;k Hy a=Z3[Pj,b=Xu Zq Bl[a]<8||pivotRng.Z0(10)Ue Cx=Ch[a]+L8[b]-B8+Ku(W1 Zq Cx<-.55*Te)Zf pairA[np]=a;pairB[np]=b;paid[np++]=amount;SR[a*N+b]+=Zr(amount)<<17;B9+=Zr(amount)<<19;}Q4=Ki Lz.H1;Vf K8&&Vb>=Tj&&Vb<.956&&!(Va&16383)){Tj+=.25;mirror(s,Hw,Zs);K7=-1e20;Z4 invert=[](Z4 Qq Yb Q6 Z5;Wb(Q6,N,-1);Vy)if(Qq[i]>=0)Q6[Qq[i]]=i;copy_n(Q6,N,Qq);};invert(hist);Yk<Y0 tau,drift.at);k++)invert(drift.lag[k]);Vf K8&&Vb>=archStart&&!(Va&(archEvery-1)))Y9<Xj 1,256/archEvery);j++)Ux+=arch(s,Hw,Vd,Uw,Lv)Zq K8&&dual.mode&&Vb>=dual.Xz&&Vb<.982&&!(Va&(dual.every-1))&&dual.drive(s,Hw,pivotRng,Uw,Lv))++Ux;if(Hj&&Vb>=.08+U8.H5*.15)U8.Tb(s)Zq Hj&&!(Va&16383))Kx.observe(s,Vb)Zq Hj Y6!Hi&&Vb>=net.Yt){K1(Yg);Jk;}net.save(s,Vb);Vf Hj&&Vb>=Jq&&Vb<.975&&!U1){Jq+=.085;Zo b=K3;Za f=U4;net.solve(b,Z1,C9,Hi-960)Hx U4>f+Wf&&U4-s.F()+Zw*Wd>(Z2-1)*(K3.Xb-H9)*Xy){s=K3;if(K8){Wd=0;Hw.Wv s);}}Vf N>=20&&(Va&16383)Lm Y6!Va||(Va&Ve==0)Jw;Vf Zs Y6 Cn)Lm)updateCoalitions(s,Vd)Zq Xq&&(Va&4095)Lm Qd f=s.F(Hx f>K7){peak=s;K7=f;Vf(Va&Ve==0){Y3.save(peak);K7=-Z8;}Vf(Va&511)Lm Jc=Je Va>>8)%N);rerank(s,u);rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,Zs);fillQ((u+1)%N,Zs);Vf Xq)Z2=Uj+initprice*extra*Xj Bd,Uj-Vb/pEnd);Vk mu0>Bd)Z2=Uj+mu0*Xj Bd,Uj-1.2*Vb);Vf K8 Qd u=Vb/stopsoft;if(u>=Uj)Ti();Y5{if(Va&&!Wd)++Wk;if(Va&&Cn)Lm){control=Vq control*exp(.10*(CH*.18-Wk/32.0)),.04,4.0);Wk=0 Zq!Hw.U5&&(Va Vp)Lm)Hw.adjust(s);}Zw=Vg*.075*.25*control*pow(2.0/.075,u*u)*Vq 1.+K2*9,.66,1.75);}Vf adapt&&Va&&Cn)Lm Qd rate=(Ux-X1)/8192.0;Za decay=Zs&&Xq?fade:0.01;Za Th=factor*(Zs?1.2:Uj)*(Xq?0.019:0.003)*pow(decay,Vb*(1+curve*(1-Vb))*cooldown)Xc changes=0;Vy Yb&h=hist[Ur]],v=Uh(T2);changes+=h!=v;h=v;}Za goal=N*(1-exp(-kept*Th*8192/N))Vm Bs=changes/(goal+.02)Zq Hj){Bs*=Kx.response;if(Vb>=startLag)Bs*=goalTune*drift.observe(s,tau,goal,changes,Th,sens);Vf ema<0)ema=Bs;ema+=(Bs-ema)*rho;Za step=Vq-Kz*log(.025+live*ema+(1-live)*rate/(Th+1e-6)),-.06,.06);adj=Vq adj+step,-1.8,Uj);X1=Ux;}Uw=Uj/(T0*pow(Tend/T0,Vb)*exp(adj));}Lk=recovery/Uw;V9 m;Za Wi=-Pd(Zs&&Va%GRate==0 Y6!heatBath(Jv,Uw,Z2,K8?Zw:0,Wi))Zf}Vk Zs&&(Vd.s>>60)<(Zr)mode Y6!((Vd.s&7)?braid(Jv,Yy,C1):four(Jv,Yy,C1)))Zf}Vk Zs&&Je Vd.s>>60))<mode+fq Y6 Wm(Vd.s>>48&15)<chance Y6!fan(Jv,Uw,Lv*Y0 10,Wd),Wi))Zf}Vk!quick(Jv))Zf}Vk!propose(Jv,Zs)Ue d=Uc,1,Z2)Zq K8 Yb Ta=Hw.Vx(m)Vm Jo=Hv;Z4 rescue=[&]Ck bump Y6 Xw||Xp<pivot)Zd;Za grant=Jo*(lose+Xp*Xp*ramp)Zq Xp>=Td+.01&&d+grant<=bump&&Je Vd.s>>34)&15)<freq Y6 d+grant+radiusW*Te<=bump)Zd;Z4 Cx=[&]Y2{if(a<0||b>=N)Zd 0.;Zc V6[b]Lc;Zd Ch[x]+L8[y]-Ca+(e Jj*Ko;}Vm opt=Xj{Cx(V7-1,Jg),Cx(V4,V7),Cx(Jg-1,To)});grant=gateW*grant+grantW*opt;Vf d+grant>bump&&Y1,m)){W7=Xp>=Td?layers:Pb(Ll(s,Hw,m,d+Jo,Lv,W7)){++Ux Zq!Wd)Yj}}}Zq d+Jo+Zw*Ta<=0){rescue(0);Zf}Z4 U7=Xx x){Zd d+Jo<=Zw*x;}Xc Xo=Hw.Vn(s,m,Ta,U7)Zq Xo==Zn::X8||U7(Xo)Y6!Xw&&Xp>=pivot Yb z0=Z3[V7],z1=Z3[
Jg]Xc pay=Hw.U5?0:Hw.Xd[V7]*Hw.Xe(z0,V7+To-Jg)+Hw.Xd[Jg]*Hw.Xe(z1,V7);rescue(Zw*(pay-Ta));}Zf Vf!(Xw==2?fourPrec(W2:Xw?K0(W2:Y1,m))Y6!Xw&&Zc(Vd.s>>50&15)<liftR&&lift(s,m,Hw,Jo,Lv,Vd)){Ux++Zq!Wd)Yj}Zf Vf!Xw)turn(s,Hw,m,Xo);Y5{Vr;Hw.Tb(s,m,Xo);}}Y5{if(d<0&&d+(Hv)<=0 Tr!Q3(W2)Zf Vr;}Ux++Zq!Wd&&(d>0||K8||Z2!=Uj)&&H9<=B)Yj}clearWave();Ti();Yj Ws=0;}Ze uint16_t J3 Bz;Vi Vo=0;Yd buildNetEdges(Y6!Hi){Vo=0;Zd;}U2)memset(J3[i],0,sizeof(uint16_t)*N)Ug r=0;r<Hi;++r){Zh X6*Qq=net.p[r];Yk+1<Hl)J3[Qq[k]][Qq[W0]++;}Vo=Hi;}Ln J4 Y2{if(a<0||b<0||a>=N||b>=N||!Vo)Zd Bd;Zd Y0 Uj,Za(J3[a][b])/Vo);}Ys Band{using U64=Zu;Ys Kh{U64 a,b;Kh operator&(Kh x)J8{a&x.a,b&x.b};}Kh operator|(Kh x)J8{a|x.a,b|x.b};}Yu mark(C8){(k<64?a:b)|=Qb(k&63);}Yu del(C8){(k<64?a:b)&=~(Qb(k&63))Wo Wu()J8 a?Xm(a):64+Xm(b)Wo pop(Y6 a Yb i=Xm(a);a&=a-1;Zd i Wo i=Xm(b)+64;b&=b-1;Zd i;}Yq has(C8)J8((k<64?a:b)>>(k&63))&1 Wo Yv()J8 Bt(a)+Bt(b);}operator Yq()J8 a||b;}};Ze Kh Y7(Zc i){Zd{i<64?(Qb i)-1:Hf,i<=64?0ULL:(Qb(i-64))-1};}Ze V3 M=128,H=1<<16,W=1024,K=24;Ys Job{Zc at,to,early,late,Q5,X1,Wq,Z1;ll o,p;Kh Qg,pref;Pc Line{Kh rem,due;Zc tm,X1;Zr hash;Za Xn;Pc Ed{Za raw,f;Zr code;Zc src;J2 J5;Pc Back{J2 father,J5;}Xc Yy=244,degree=15,Jp=112,cap=6;Za W8=1.;Za fee=0.188,noise=.044,alpha0=.24,disp=.12;Zc cutbin[W*(K+8)]Vm margin=.11,bins=126;Za noise0[4096]Vm wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Z5={}Xc tries=5,land=2;Za breadth=1.04,capRange=.6,wide=1.4;Ho>select(B5 Yb n=Y0{N,126,Jp/2+Zt(Jp)}Hx Qe>=chance Yb Xz=Zt(N-n+1)Zq Zt(5)Lm)Xz=Zt(2)?0:N-n;Wb(brk,N,1);Zd{Xz,Xz+n}Wo Yv=Y0 land,(n+10)/11)Vm K9=Up,cash Z5,Kg Z5;Zc Kp Z5,C4[2]Xc X2=N,Xg T3 i=1;i<N;i Hy a=Pl,b=Ur]Vm ev=B8-Ku(W1;cash[i]=(ev-grip*(Ch[a]+L8[b]))/K9+mix*(Vo?J4(W1:U8.strength(W1);Kp[i-1]=i;}cash[0]=.5;Za g=1.e6;Zc Wu=Zt(N),Xv=Zt(N)Ug r=0;r<tries;r Hy i=1+Zt(H0),a=Pl Xc num=Y0 J0[a],14)Zq!num Xt u=X7[a][Zt(num)]Xc j=Kk Zq!j||abs(j-i)<n/6||abs(j-i)>capRange*N Ue b=cash[i]+cash[j]+(Ch[a]+L8[u]-sv(a,u)*Yg+Ku(a,u))/K9;if(b<g)Wu=i,Xv=j,g=b;}C4[0]=Wu;C4[1]=Xv;Za fuzz=wobble*(.5+Qe)Vm w=wide*Y0 N,Xj n,Zc(n*(1+Qe))))Ug i=1;i<N;++i Yb d=N;Y9<Yv;j++)d=Y0 d,abs(i-C4[j]))Vm z=(d*Yv-.42*n)/w;Za near=z;Kg[i]=near+breadth*cash[i]-fuzz*Bo[Vc Vp];brk[i-1]=0;}J1(Kp,Kp+n-1,Kp+H0,[&]Y2{Zd Kg[a]<Kg[b];});Yk<n-1;k Hy i=Kp[k];X2=Y0 i,X2);Xg=Xj i,Xg);brk[i-1]=1;}X2=C9,X2-1);Xg=Y0 N,Xg+1)Zq X2<n/6)X2=Pb(N-Xg<n/6)Xg=N;Zd{X2,Xg}Wo Ha=0,tab[H]={},loc[H],own Z5,Q8[M],Ul;Zr Wh[M]Vm Xn[M][M],share[M],Q2[M],Wj,K9;ll po[M],pp[M]Xc pi[M];Job J5[M];Ed Cz[W*(K+8)];Line X0[W],after[W];Back route[M][W];Band(){RNG gen(212733)Zj Z4&x:Wh)x=gen.Yt();}Za w Y2 Zh{Zi e=B9;Zd(e&Xl*Wj-(e Jj*Ko;}Yu prepare(B5,Zc l,Zc r,Yq Tz){K9=Up;Wj=Yg*Kf;Zc m=0;Wb(own,N,-1)Ug i=l;i<r;Yb j=T2;Y4 j<r&&!brk[j-1])++j;Job&z=J5[m++];z.at=i;z.to=j;i=j;}Ul=m;if(Tz)Tc(J5,J5+m);po[0]=pp[0]=pi[0]=0;Ya<m;i++H8&z=J5[i]Xc a=z.at,b=z.to;Zc low=0,K7=N;Wn Jc=Xu;own[u]=i;low=Xj low,J9-k+a);K7=Y0 K7,Qj-k+a);}z.Wq=b-a;z.early=Tz?r-K7-z.Wq:low-l;z.late=Tz?r-low-z.Wq:K7-l;z.o=Uo;z.p=Uu Zq Tz)Qi(z.o,z.p);z.Q5=Z3[Tz?b-1:a];z.X1=Z3[Tz?a:b-1];po[T2]=po[i]+z.o;pp[T2]=pp[i]+z.p;pi[T2]=pi[i]+z.Wq;Q8[i]=i;}sort(Q8,Q8+m,Lx){Zd J5[i].late<J5[j].late;});Ya<m;i++)J5[Q8[i]].Z1=i;Zc Vx=l?Z3[l-1]:N,Yt=r<N?Z3[r]:N;J5[m].X1=Tz?Yt:Vx;J5[m].Q5=Tz?Vx:Yt;Z4 arc=[&]Y2{Zd Tz?w(b,a):w(W1;};Xa<=m;a++Jc=J5[a].X1,b=a==m?0:a+1,v=J5[b].Q5;Za z=arc(Ka;Q2[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(Tz?L8[u]-Ch[v]:Ch[u]-L8[v]))+alpha0*
(Tz?L8[u]:Ch[u]));}Ya<=m;i++){Job&d=J5[i];d.pref={};d.Qg={}Zq i<m)Yz=d.at;k<d.to;k Hy v=Xu;Zb a:(Tz?Bb[v]:Qg[v])H6 own[a]>=0&&own[a]!=i)d.Qg.mark(own[a]);}Za Qh[K]Xc nn=0,ind[K]Xc k=i==m?0:T2;Y9<=m;j++Qd Vn=arc(d.X1,J5[j].Q5)-Q2[j]+share[j?j-1:m]-share[i];Xn[W4=Vn/K9;if(Vo&&j!=m&&j!=i&&j!=k Qd ns=Tz?J4(J5[j].Q5,d.X1):J4(d.X1,J5[j].Q5)Zq ns>0.01)Vn+=0.12*K9*ns;Vf j==m||j==i||j==k Ue z=Vn-disp*K9*(.014*abs(pi[k]-pi[j])+.2*Y0 4,Xj{0,J5[j].early-pi[k],pi[k]-J5[j].late}))Hx nn==degree&&Qh[nn-1]>=z Xt t=Y0 nn,degree-1);Y4 t&&Qh[Pk<z)Qh[t]=Qh[Pk,ind[t]=ind[Pk,--t;Qh[t]=z;ind[t]=j;nn=Y0 nn+1,degree);}Y9<nn;j++)d.pref.mark(ind[j]);}}Yu scan(Zk,X9,Zc l,Zc r,Yq Tz,Za Tg){prepare(s,Vd,l,r,Tz)Xc m=Ul;Line*x=X0,*y=after;x[0]={Y7(m),Y7(m),0,m,0,0}Xc n=1,Zz=-1,ix=H7 K7=1.e-12,low=-1.;Zc owner=0,id0=-1;Za ev=fee*K9*(.4+1.2*Qe),eta=noise*K9*1.7*Qe Vm inv=W8*Xy/K9;ev/=K9;eta/=K9;Ya<4096;i++)noise0[i]=eta*Bo[Vc Vp];Yk<m&&n;k++Y6!(k&3)&&Zv>Tg)Xi Zc num=0;Ha++Xc C5[256]={}Vm floor=low-margin;Kh suffix={~Y7(k+1).a&Y7(m).a,~Y7(k+1).b&Y7(m).b};Y9<n;j++H8&t=x[j];Kh a=t.rem;Zc w=Q8[t.due.Wu()],expires=J5[w].late,at=t.tm;if(expires<at Xt v=t.X1;Kh heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Xc gaps=heads.Yv();Kh Kq=(heads|J5[v].pref)&a;Zc Bj=heads.Wu(Hx Bj+1<m&&a.has(Bj+1))Kq.mark(Bj+1)Zq expires==at)Kq={},Kq.mark(w);Y4 Kq Yb i=Kq.pop();Z4&z=J5[i]Zq z.early>at||z.late<at||(i!=w&&expires<at+z.Wq)||(z.Qg&a)Xt g=gaps+Zc(i&&a.has(i-1))+Zc(a.has(T2))-Pd(g>cap)Zf ll C=Pb(i!=Bj){Kh b=a&Y7(i);Y4 b Jc=b.Wu()Xc e;if(u<64){U64 Qy=(~b.a)&(Hf<<u)Zq Qy){e=Xm(Qy);b.a&=(Hf<<e)Ls{e=64;b.a=0;}}Y5{U64 Qy=(~b.b)&(Hf<<(u-64));e=64+Xm(Qy);b.b&=(Hf<<(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Za d=t.Xn+Xn[v][i]-C*inv;Kh tail=a;tail.del(i)Zq tail.a==suffix.a&&tail.b==suffix.b Qd Xb=d+Xn[i][W0 Zq Xb>K7)K7=Xb,Zz=k,owner=j,id0=i;}Zr h=t.hash^Wh[i]Xc b=(h+Wh[i]*13585u)Hz;Za fit=d-ev*g+noise0[Vc&4095]Zq fit<floor&&n>Yy/2&&h!=0 Xt e;if(tab[b]==Ha&&Cz[loc[b]].code==h&&Cz[loc[b]].J5==i){e=loc[b]Zq d<=Cz[e].raw)Zf C5[cutbin[e]]--Ls tab[b]=Ha,loc[b]=e=num++Xc bin=84+Zc(Vq(fit-low)*bins,-84.,171.));C5[bin]++;cutbin[e]=bin;Cz[e]={d,fit,h,j,(J2)i};}}Zc cap=Yy,Hb=255;Y4 Hb>0&&cap>C5[Hb])cap-=C5[Hb--]Zq num>=Yy)low+=(Hb-84)/bins;Y5 low=Xj-2.5,low-.2);n=0;Xa<num&&n<Yy;a Hy b=cutbin[a]Zq b<Hb||(b==Hb&&--cap<0)Xt j=n++;Z4&c=Cz[a]Xc i=c.J5;Z4&z=J5[i];Z4&t=y[j];t=x[c.src];route[k][j]={(J2)c.src,(J2)i};t.Xn=c.raw;t.rem.del(i);t.due.del(z.Z1);t.tm+=z.Wq;t.X1=i;t.hash=c.code;}Qi(x,y);Vf Zz>=0 Yb ids[M];ids[Zz]=id0;ix=owner;Yz=Zz-1;k>=0;k--H8 z=route[k][ix];ids[k]=z.J5;ix=z.father;}Z4 p=Z3;Zc a=Tz?r-pi[Zz+1]:l;Yk<=Zz;k++H8&z=J5[ids[Tz?Zz-k:k]]Ug j=z.at;j<z.to;j++)p[a++]=Z3[j];Vf!X4(p))Zd;if(Uv>B)W8=Y0 32.,W8*1.35);Y5{W8=Xj 1.,W8*.91)Zq scoreF(p)>s.F()+1.e-12)s.Wv p),Yj}}}Yu apply(Zk,X9,Za Tg){Y4 Zv<Tg H8[l,r]=select(s,Vd)Xc a=r-l;scan(s,Vd,l,l+a,Zt(2),Tg);}}};Yd polish(Zk,Lo){Z7>firstSucc(N),lastPred(N);Yq Hc=Ki Y4 Hc&&Zv<Z1){Hc=Zp Xa<N&&Zv<Z1;a++)Zb Wq=1;Wq<=4;Wq++)Zb dir=0;dir<2;dir++)Zb d=1;d<N;d++){V9 m;Xw=Pb(dir==0){Tt=a+Wq;V4=Jg+d-1 Ls{Jg=a;V4=a+Wq-1;V7=a-d;Vf V7<0||V4>=N||Jg>V4)Xi Wp Zq Uc,1)>Wf&&Q3(W2){Vr;Hc=Ki}Vf Pf)Xi U2 Yb fs=N,lp=-1;Vl[Ur]])fs=Y0 fs,V0)Ug u:Qg[Ur]])lp=Xj lp,Kk);firstSucc[i]=fs;lastPred[i]=lp;}Xa+2<N&&Zv<Z1;++a Yb x=Z3[a],cMax=Y0{H0,hi[x],firstSucc[a]-1})Ug c=a+2;c<=cMax;++c Yb y=Z3[c]Zq lo[y]>a||lastPred[c]>=a)Zf V9 m{};Xw=1;Tt=-1;V4=c;deltaSwap(W2 Zq Uc,1)>Wf&&L7(W2){Vr;Hc=Ki
Xi}}}}Yj}Yd Qk(Zo&W9,Qt&Wg){Zo Qa;Qa.Wv Wg);Yq improves=W9.Xb>B?Qa.Xb<W9.Xb:Qa.Xb<=B&&Qa.F()>W9.F()+Wf;if(improves&&X4(Wg)){W9=Lr(Qa);Yp(W9);}Cj mergeChains(Zk,X9,Zc X2,Zc Xg,Za Hd){Ys Chain{Z7>jobs,required;Zg<ll>U9{0};}Um[2];Z7>color(N,-1),Qh(N,0)Xc X3=0;Ua run=1+Zt(6);Yz=X2;k<Xg;Yb Tg=Y0 Xg,k+1+Zt(run))Zj;k<Tg;++k C7=Xu;Chain&c=Um[X3];color[v]=X3;c Qc.Kt;Qh[v]=Zc(c Qc Yl);c.U9.Zm c.U9.Hg+Jh);}X3^=1;Vf Tu.Xr)Zd;Zb d=0;d<2;++d)Zb v:Um[d]Qc Yb Bu=0;Vs)if(color[u]==1-d)Bu=Xj Bu,Qh[u]);Um[d].required.Zm Bu);}Ua n0=Um[0]Qc Yl,n1=Tu Yl,Tk=2*(n1+1);Vj Xk=-1e100;B2>dp((n0+1)*Tk,Xk);Zg<Zr char>Qs(dp Yl,0);Ua Vx=Uh(X2-1),after=Uh(Xg);Vj gainWeight=Qn+s.G);Z4 arc=Xx u,W3 gainWeight*sv(Ka Ut(Ka;};dp[0]=dp[1]=0;Ya<=n0;++i)Y9<=n1;++j Yb Wa=i*Tk+2*j,k=X2+i+j;if(dp[Wa]==Xk&&dp[Wa+1]==Xk Xt prev0=i?Um[0]Qc[i-1]:Vx,prev1=j?Tu[j-1]:Vx;ll Cf=L0+Yn[X2]+Um[0].U9[i]+Um[1].U9[j]Ug d=0;d<2;++d Yb h=d?j:i,other=d?i:j;Zh Chain&c=Um[d]Zq h==Zc(c Qc Yl)||c.required[h]>other Xt v=c Qc[h]Zq k<V5||k>Vv Ue f0=dp[Wa]+arc(prev0,v),f1=dp[Wa+1]+arc(prev1,v)Xc dest=d?Wa+3:Wa+Tk;dp[Lq=Xj f0,f1)-Hd*Za(Cf*Ub)/B;Qs[Lq=f1>f0;}}Zc i=n0,j=n1,off=i*Tk+2*j;Zc d=dp[off+1]+arc(Tu.Hg,after)>dp[off]+arc(Um[0]Qc.Hg,after);Z7>p=Z3;Yz=Xg-1;k>=X2;--k Yb Q6=Qs[i*Tk+2*j+d];Hk=d?Tu[--j]:Um[0]Qc[--i];d=Q6;}Qk(s,p);Cj He(Zk,X9,Zc Yy,Zc maxRun,Za Hd,Lo){Ys Unit{Zc Bv,end,Bw,latest;ll U9,Z2;};Zg<Unit>Ul;Z7>owner(N);Xa<N;Yb b=Y0 N,a+1+Zt(maxRun));Unit u{a,b,0,N,Uo,Uu}Ug h=a;h<b;++h C7=Z3[h];owner[v]=Ul Yl;u.Bw=Xj u.Bw,V5-(h-a));u.latest=Y0 u.latest,Vv-(h-a));}Ul.Zm u);a=b;}Ua n=Ul Yl;Yy=Y0 Yy,n);Ua masks=1<<(Yy-1),Jp=2*Yy,Wt=masks*Jp;Vj Xk=-1e100;Z7>needed(n*Yy,0)Ug X0=0;X0<n;++X0)Zb t=0;t<Yy&&X0+t<n;++t){Zh Unit&u=Ul[X0+t]Ug h=u.Bv;h<u.end;++h)Zb p:Qg[Z3[h]]Yb idx=owner[p]Zq idx>=X0&&idx!=X0+t)needed[X0*Yy+t]|=1<<(idx-X0);}}Vj Wj=Qn+s.G);B2>link(n*(4*Yy+1));Xa<n;++a)Zb b=C9,a-2*Yy);b<Y0 n,a+2*Yy+1);++b Yb x=Z3[Ul[a].end-1],y=Z3[Ul[b].Bv];link[a*(4*Yy+1)+2*Yy+b-a]=Wj*sv(x,y)Ut(x,y);}B2>dp(Wt,Xk),Yt(Wt);Zg<Zr J2>back((n+1)*Wt);Z7>Yv(masks),advance(1<<Yy)Ug m=1;m<masks;++m)Yv[m]=Yv[m>>1]+(m&1)Ug m=1;m<(1<<Yy);++m)advance[m]=(m&1)?1+advance[m>>1]:0;dp[Yy-1]T3 Q9=0;Q9<n;++Q9 Y6(Q9&7)Lm&&Pf)Zd;fill(Yt.Ym,Yt.Ql,Xk)Ug m=0;m<masks;++m Yb X0=Q9-Yv[m]Zq X0<0||X0>=n Xt Ja=m<<Pd(n-X0<Yy&&(Ja>>(n-X0))Xt Qp=Ul[X0].Bv;ll Cf=L0+Yn[Qp]Ug Qy=Ja;Qy;Qy&=Qy-1){Zh Z4&u=Ul[X0+Uq(Qy)];Qp+=u.end-u.Bv;Cf+=u.U9 Wo Jr=((1<<Y0 Yy,n-X0))-1)&~Ja Zj;Jr;Jr&=Jr-1 Yb t=Uq(Jr),b=X0+t Zq(needed[X0*Yy+t]&~Ja)||Qp<Ul[b].Bw||Qp>Ul[b].latest Xt combined=Ja|(1<<t),Q7=advance[combined],dest=(combined>>(Q7+1))*Jp+Yy+t-Q7;Za Zz=Xk;Zc Q2 T3 z=0;z<Jp;++z Qd Kg=dp[m*Jp+z]Zq Kg==Xk Xt a=X0+z-Yy;if(a>=0)Kg+=link[a*(4*Yy+1)+2*Yy+b-a]Zq Kg>Zz){Zz=Kg;Q2=m*Jp+z;}Vf Zz==Xk)Zf Zz-=Hd*Za(Cf*Ul[b].Z2)/B;if(Zz>Yt[Lq){Yt[Lq=Zz;back[(Q9+1)*Wt+Lq=Q2;}}}dp.Qi(Yt)Wo z=max_element(dp.Ym,dp.Ym+Jp)-dp.Ym Zq dp[z]==Xk)Zd;Z7>p(N)Xc end=N;Zb Q9=n;Q9>0;--Q9 Yb X0=Q9-Yv[z/Jp],idx=X0+z%Jp-Yy;Zh Z4&u=Ul[idx];end-=u.end-u.Bv;Bk(Lu+u.Bv,Lu+u.end,p.Ym+end);z=back[Q9*Wt+z];}Qk(s,p);Cj exactBudget(Zk Y6 N>18||H9<=B)Zd;Ua Br=1<<N;Zg<ll>Cf(Br,L0),Zz(Br,B+1);Zg<Zr char>Qs(Br);Z7>Bu(N,0);Wx)Zb p:Qg[v])Bu[v]|=1<<p;Zz[0]T3 Vt=0;Vt<Br;++Vt Y6 Vt)Cf[Vt]=Cf[Vt&(Vt-1)]+O[Uq(Vt)]Zq Zz[Vt]>B Xt Qp=C6(Vt)Ug X2=(Br-1)^Vt;X2;X2&=X2-1 C7=Uq(X2)Zq(Bu[v]&~Vt)||Qp<V5||Qp>Vv)Zf ll Xb=Zz[Vt]+Cf[Vt]*Ub+Jh*POUT[v]Xc dest=Vt|(1<<v)Zq Xb<Zz[Lq){Zz[Lq=Xb;Qs[Lq=v;}}Vf Zz.Hg<=B){Z7>p(N)Xc Vt=Br-1;Yz=H0;k
>=0;--k){Hk=Qs[Vt];Vt^=1<<Hk;}s.Wv p);Yj}}Jb smallSearch(Zk,Lo){Z7>Wg(N),Bu(N);Wx)Vs)Bu[v]|=1<<u;Zr visits=0;Yq stopped=Zp Z4 dfs=[&](Z4&&self,C8,Zc Vt,ll Cf,ll Xb,Za g,Za e)->Yu{if((++visits&4095)Lm&&Pf)stopped=Ki if(stopped||Xb>B)Zd;if(k==N Qd f=logq(g)-Za(Xb)/B-0.002*e;if(f>U4){s.Wv Wg);Yj}Zd;}Wx H6!(Vt&(1<<v))&&Vv<k)Zd;Wx Y6(Vt&(1<<v))||(Bu[v]&~Vt)||V5>k Xt X1=k?Wg[Pj:-1;Wg[k]=v;self(self,k+1,Vt|(1<<v),Cf+Jh,Xb+Ub*Cf+POUT[v]*Jh,g+sv(Ph,e+rv(Ph);}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;Cj exactWindowDP(Zk,Lo Y6 Pf)Zd;Zg<Z7>>C(N+1);Zg<ll>forcedO(N+1,L0)Xc maxC=0;Yk<=Hl){Wx Y6 Vv<k)forcedO[k]+=Jh;Vk V5<k&&Vv>=k)C[k].Kt;}maxC=Xj maxC,Wm C[k]Yl)Zq maxC>20)Zd;}Zg<Z7>>bitOf(N+1,Z7>(N,-1));Yk<=Hl)Ud<Wm C[k]Yl;++b)Hn[C[k][b]]=b;Z4 solveLinear=[&]Ck Wj,Za Z2)->Z7>{Ys St{Zi Vt;X6 X1;Za Kg;Zc Qs;};Zg<Zg<pair<X6,X6>>>K6(N+1);Zg<Zg<St>>lay(2);lay[0].Zm{0u,-1,Bd,-1});V3 HSIZE=1<<20,MAX_ST=24000;Zg<Zu>hkey(HSIZE,Hf);Z7>hval(HSIZE,-1),Tl;Tl.reserve(16384);Yk<Hl Y6(k&7)Lm&&Pf)Zd{}Xc Bx=0,Js=-1;Z7>elig;Wx)if(V5<=k&&Vv>=k){elig.Kt Zq Vv==k Y6 Hn[v]>=0)Bx|=1<<Hn[v];Y5 Js=v;}}Zc szK=Wm C[k]Yl,nextBit[22];Ud<szK;++b)nextBit[b]=bitOf[W0[C[k][b]];Ys EI{Zc v,ob,nb;Zi preq;};Zg<EI>einf;Zb v:elig){Yq blk=Zp Zi preq=0;Vs Y6 Qj<k Xt bu=Hn[u]Zq bu>=0)preq|=1u<<bu;Y5{blk=Ki Xi}Vf!blk)einf.Zm{v,Hn[v],bitOf[W0[v],preq});}Z4&curL=lay[k&1];Z4&Jt=lay[!(k&1)];Jt.clear()Ug Qp:Tl){hkey[Qp]=Hf;hval[Qp]=-1;}Tl.clear()Ug si=0;si<Wm curL Yl;++si){Zh St&st=curL[si];Zi missM=Ks Bx&~st.Vt;Zc nMiss=C6(missM)+(Js>=0?1:0)Zq nMiss>1)Zf ll Cf=forcedO[k];Zi mm=st.Vt,proj=0;Y4 mm Yb b=Uq(mm);mm&=mm-1;Cf+=O[C[k][b]]Xc nb=nextBit[b]Zq nb>=0)proj|=1u<<nb;}for(Zh Z4&ei:einf C7=ei.v;if(ei.ob>=0&&((st.Vt>>ei.ob)&1u)Tr nMiss==1 Y6 Js>=0 Y6 v!=Js)Zf}Vk ei.ob<0||!((missM>>ei.ob)&1u))Zf Vf(ei.preq&~st.Vt)!=0)Zf Zi nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Vm lk=st.X1>=0?(Wj*sv(st.Ph Ut(st.Ph):Bd;Za nv=st.Kg+lk-Z2*Za(Cf*Ub+Jh*POUT[v])*Xy;Zu Wh=((Zu)nm<<10)|(Zu)(v+1)Xc h=Je Wh*0x9e3779b97f4a7c15ULL)>>(64-20));Y4 hkey[h]!=Hf&&hkey[h]!=Wh)h=(h+1)&(HSIZE-1)Zq hkey[h]==Hf){hkey[h]=Wh;hval[h]=Wm Jt Yl;Tl.Zm h);Jt.Zm{nm,(X6)v,nv,si})Ls{Zc ix=hval[h]Zq nv>Jt[ix].Kg){Jt[ix].Kg=nv;Jt[ix].Qs=si;}}}Vf Jt.Xr)Zd{}Zq Jt Yl>MAX_ST){J1(Jt.Ym,Jt.Ym+MAX_ST,Jt.Ql,[](Zh St&a,Zh St&b){Zd a.Kg>b.Kg;});Jt.U3(MAX_ST);}K6[W0.reserve(Jt Yl)Zj Z4&v:Jt)K6[W0.emplace_back(v.X1,v.Qs);}Z4&fin=lay[N&1]Zq fin.Xr)Zd{}Xc bi T3 i=1;i<Wm fin Yl;++i)if(fin[i].Kg>fin[bi].Kg)bi=i;Z7>ord(N)Xc ci=bi;Yz=N;k>=1;--k){ord[Pj=K6[k][ci].Wu;ci=K6[k][ci].Xv;}Zd ord;}Vm Z2=Uj;Zb it=0;it<5&&Zv<Z1;++it Qd Wj=Qn+(U1?s.G:K3.G));Z4 p=solveLinear(Wj,Z2)Zq p.Xr)Xi ll c=Uv Vm prevBest=U4;Qk(s,p)Zq c>B)Z2=Y0 1e6,Z2*2.5+0.5);Vk Z2>Uj)Z2=Xj Uj,0.5*(Uj+Z2));Vk it>=1&&fabs(U4-prevBest)<Wf)Xi}}Zc main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Vj TL=atof(envs("ROUTE_TL","4.75"));RNG Vd(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);readAll();N Pg;L0=Xs;B=Xs;Qv.U3(N);O.U3(N);Ba.U3(N);POUT.U3(N);Bc=0;Vy){Qv[i]=readReal();O[i]=Xs;Ba[i]=Xs;POUT[i]=Xs;Bc+=Qv[i];Cw+=Ba[i]*L0+O[i]*POUT[i];}SR.assign(Zx)N*N,0)Kc<Zx)N*N;i++)SR[i]=Y0 B1,100000u)Kc<Zx)N*N;i++)SR[i]|=Y0 B1,1000u)<<17;Zc M Pg;Bb.Wy,{});Qg.Wy,{})Ug e=0;e<M;e++Jc Pg-1,v Pg-1;Bb[u].Kt;Qg[v].Zm u);}lo.U3(N);hi.U3(N);Vy){lo[i]Pg-1;hi[i]Pg-1;}U=Bc+100.0*(H0);Xy=Uj/Ck)B;Pa;Vy)Cc}Vm maxRowS=0 Kw Qd m=0;Ud<N;b++)m=Xj m,sv(W1);maxRowS+=m;}L6=Xj Uj,Bc+0.7*maxRowS);toll
=.15;slotPrices();K1(Uj/L6);Uy;Co>Q0;Z7>edf=Kr[](Zc,W3 Vw(v);}Hx edf.Xr||!X4(edf)){V1 none(N,0);edf.clear();edfFrom(none,0,&edf);}Pi"edf",edf}Hx N>1)Pi"sidney",Qz(sidneyOrder(Y0 TL*0.14,Zv+0.55)))}Hx N>1)Pi"nn",Kr[](Zc X1,W3 X1<0?1e-9*Vw(v):wEdge(Ph;})})Vm Qr=Pb(N>1&&N<=600)Pi"cc",Qz(cycleCoverPath(Qr))}Hx N>10)jointSeeds(Q0,Vd,TL*0.13);Zo Ji;Yq have=Zp Za bestSeedF=-Z8;ll Wc=numeric_limits<ll>::Xj)Zj Z4&[name,p]:Q0 Y6!X4(p))Zf ll c=Uv Vm f=scoreF(p);Yq better=!have||(c<=B&&(Wc>B||f>bestSeedF))||(c>B&&Wc>B&&c<Wc)Zq better){Ji.Wv p);have=Ki bestSeedF=f;Wc=c;}Vf!have Y6!X4(edf))Zd 1;Ji.Wv edf);}Yp(Ji);Yq exact=N<=10&&smallSearch(Ji,TL*0.8)Zq N>=2&&!exact){exactBudget(Ji);exactWindowDP(Ji,Y0 TL*0.25,Zv+0.45)Hx Ji.Xb>B){He(Ji,Vd,7,1,1e10,TL*0.2)Ug Jl=0;Jl<8&&Ji.Xb>B&&Zv<TL*0.18;++Jl)mergeChains(Ji,Vd,0,N,1e6)Ug restart=0;Ji.Xb>B&&Zv<TL*0.96;++restart){Zo Tm=Ji;if(restart%3==1){Zh Z4&p=Q0[Zt(Q0 Yl)].Xv;if(X4(p))Tm.Wv p);}budgetPhase(Tm,Vd,Y0 TL*0.96,Zv+TL*0.065)Hx Tm.Xb<Ji.Xb)Ji=Lr(Tm)Zq Ji.Xb>B)He(Ji,Vd,7,1+Zt(5),1e10,TL*0.96);}}Yp(Ji);{Zc mobility=0;U2)mobility+=hi[i]-lo[i]Vm cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;anneal(Ji,Vd,TL*(N<50?.962:cutoff),.7);Ji=U1?Ji:K3;if(N>=50&&!U1 Qd tm=Zv Zq Hi)Cp.945,tm+TL*0.05));buildNetEdges()Vm preBF=U4;Ze Band w;w.apply(Ji,Vd,TL*.98)Zq Hi&&U4>preBF+Wf&&Zv<TL*.990){Ji=K3;Cp.992,Zv+TL*0.015),C9,Hi-960));}}}Zo s=U1?Ji:K3;polish(s,TL*0.994)Zq!U1&&Zv<TL){s=K3;polish(s,TL);}}Qt&out=U1?Ji.p:K3.p;string buf Qf){buf+=to_string(out[Be?H0-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;}
