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
#define Zp ;if(
#define Zq unsigned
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
#define Yp offerBest
#define Yq next
#define Yr bool
#define Ys Zd true;
#define Yt struct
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
#define Y8 cost
#define Y9 sizeof(Zc)
#define Xa Zb j=0;j
#define Xb Zb a=0;a
#define Xc ;Zc
#define Xd weight
#define Xe distance
#define Xf fraction
#define Xg IN[IP]>='0'&&IN[IP]<='9')
#define Xh right
#define Xi Yb a=m.a,b=m.b,c
#define Xj break;
#define Xk INV_B
#define Xl max(
#define Xm impossible
#define Xn 524287)
#define Xo __builtin_ctzll
#define Xp value
#define Xq diff
#define Xr mainPass
#define Xs empty()
#define Xt readInt()
#define Xu )Zf Zc
#define Xv Z3[k]
#define Xw second
#define Xx m.type
#define Xy start
#define Xz front
#define X0 last
#define X1 left
#define X2 side
#define X3 validOrder
#define X4 int16_t
#define X5 preferred
#define X6 forbidden
#define X7 RNG&rng
#define X8 total
#define X9 rng.Yq()
#define Va rng
#define Vb scale
#define Vc frac
#define Vd iters
#define Ve Ze Za
#define Vf Ze Zc
#define Vg 131071)
#define Vh }if(
#define Vi Zh Za
#define Vj Y5 if(
#define Vk Zb v:succ
#define Vl ;Za
#define Vm delta
#define Vn netEdgeTotal
#define Vo [&](Zc
#define Vp &65535
#define Vq applyMove(s,m)
#define Vr Zb u:pred[v]
#define Vs mask
#define Vt >>17)
#define Vu hi[v]
#define Vv smithRatio
#define Vw before
#define Vx clamp(
#define Vy Ya<N;i++
#define Vz Yi[v]
#define V0 Zg<char>
#define V1 coalFwd
#define V2 constexpr Zc
#define V3 m.c
#define V4 lo[v]
#define V5 x=Z3[a],y=Z3
#define V6 m.a
#define V7 Z9 v++)if
#define V8 Move
#define V9 Zh Zc
#define Ua PIN[v]
#define Ub deltaF(s,m
#define Uc Zb b=0;b
#define Ud )Zf Za
#define Ue (IN[IP++]-'0')
#define Uf ;Zb
#define Ug s.at
#define Uh dGi;s.Ei+=m.dEi;s.syncGE(
#define Ui coalBwd
#define Uj units
#define Uk chain
#define Ul Za Z2,Za Zw
#define Um Yn[b]-Yn[a]
#define Un .001+38*Y0.01,Yg)
#define Uo __builtin_ctz
#define Up Z3[i
#define Uq prepareIncoming()
#define Ur -0.002*rv
#define Us Yx[b]-Yx[a]
#define Ut 1.0
#define Uu fullCost(p)
#define Uv invT
#define Uw accepted
#define Ux makeCandidates()
#define Uy r.Z0
#define Uz IN[IP]==
#define U0 BEST.p.Xs
#define U1 Ya<N;++i
#define U2 resize
#define U3 BEST_F
#define U4 freeAll
#define U5 multiplier
#define U6 reject
#define U7 memory0
#define U8 tokens
#define U9 offset
#define Wa fill_n
#define Wb bestSeedCost
#define Wc u][v]
#define Wd 1e-12
#define We order
#define Wf depth
#define Wg key
#define Wh carry
#define Wi slope
#define Wj feasibleSamples
#define Wk Z6 Yr
#define Wl (Zc)
#define Wm Yz=a;k<b;k++
#define Wn ;}Zc
#define Wo deltaBlock(s,m)
#define Wp len
#define Wq BADN
#define Wr cells
#define Ws first
#define Wt init(
#define Wu >>32)
#define Wv Z9++v
#define Ww assign(N
#define Wx Zn::Xe
#define Wy win.X8
#define Wz k+1]
#define W0 a,b)
#define W1 s,m)
#define W2 Zc v){Zd
#define W3 i][j]
#define W4 Y8+=m.dC;s.Gi+=m.Uh)
#define W5 rebuild
#define W6 prevDepth
#define W7 costPrice
#define W8 incumbent
#define W9 candidate
#define Qa 1ULL<<
#define Qb .jobs
#define Qc ){Za
#define Qd Va.uni()
#define Qe ;Yk<N;k++
#define Qf pred
#define Qg rank
#define Qh swap
#define Qi hi[u]
#define Qj considerRoute
#define Qk end()
#define Ql Y3.Yv
#define Qm Ut/Xl Ut,Qsum
#define Qn memcpy
#define Qo pos
#define Qp row
#define Qq coverBound
#define Qr parent
#define Qs Zh Z7>
#define Qt ;memmove(p
#define Qu v=Y3.Yq[u]
#define Qw cutoff=Xl 0.,ans.Wg-noise)-center
#define Qx bits
#define Qy repairToward
#define Qz seeds
#define Q0 alpha
#define Q1 prior
#define Q2 feasibleMove
#define Q3 altered
#define Q4 from
#define Q5 prev
#define Q6 shift
#define Q7 dueOrder
#define Q8 layer
#define Q9 selected
#define Ja Yb u
#define Jb m.dGi
#define Jc Zc((
#define Jd m.dEi
#define Je m.b
#define Jf O[v]
#define Jg cur
#define Jh >>19)
#define Ji alternatives(s);Ux;initQ(Zs);Uq
#define Jj pass
#define Jk gap
#define Jl edgeScale
#define Jm coin
#define Jn extension
#define Jo span
#define Jp nextMerge
#define Jq available
#define Jr mustFresh
#define Js nxtL
#define Jt Z3.data()
#define Ju s,Va,m
#define Jv refreshValues(s);refreshBad(s)
#define Jw v=0;Y4 Xg v=v*10
#define Jx x=Z3[p1],y=Z3[p2
#define Jy Yh Xi=m.j,d=V3+1
#define Jz PREFN
#define J0 nth_element
#define J1 short
#define J2 netEdgeFreq
#define J3 netStrength
#define J4 job
#define J5 Ze Z7
#define J6 Ze Yr
#define J7 Zh Yh
#define J8 Zh{Zd
#define J9 lo[u]
#define Ka u,v)
#define Kb r.Yq()
#define Kc Zj Zy i=0;i
#define Kd ;Zh Zi M=0x1FFFFu;Jb=Jc n1&M)
#define Ke 56&15)<activeP&&na)u=active[(
#define Kf .001
#define Kg val
#define Kh gain
#define Ki Mask
#define Kj m.dC
#define Kk s.Y8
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
#define Kx ;Xb<N;a++
#define Ky flow
#define Kz remCount
#define K0 lambda
#define K1 precedenceSwap
#define K2 edgePrices
#define K3 BEST
#define K4 origin
#define K5 credit
#define K6 trace
#define K7 high
#define K8 unit
#define K9 generation
#define Ha minbin
#define Hb improved
#define Hc costWeight
#define Hd frontierSearch
#define He true;
#define Hf ~0ULL
#define Hg back()
#define Hh template<class
#define Hi net.n
#define Hj Xr&&Zs
#define Hk p[k]
#define Hl N;++k
#define Hm crossed[u]
#define Hn bitOf[k]
#define Ho pair<Zc,Zc
#define Hp temp+(b-a)
#define Hq Yb p1=V6,p2=V3
#define Hr V8 m Zp!propose(Ju)Ud d=Ub
#define Hs Za)Gi*0.001;E=(Za)Ei*0.001
#define Ht ;Jd=Jc n1 Vt+(n2 Vt+(n3 Vt
#define Hu Jd+=Jc t Vt+(z Vt)-Jc l Vt
#define Hv Wh>=0?Wh:coins[X9&4095]/Uv
#define Hw win
#define Hx )Zp
#define Hy ++Yb
#define Hz >>16
#define H0 N-1
#define H1 syncGE()
#define H2 [i])
#define H3 Zc(PIN H2,X4(lo H2,X4(hi H2
#define H4 (branch?Xw:Zz)
#define H5 seen
#define H6 scal
#define H7 soft
#define H8 )if(
#define H9 ){Z4
#define La ]Zp v<0)Yc
#define Lb Yw,RNG&r,V8&m
#define Lc ;Zi e=Zl[x][y]
#define Ld J7 Xi=V3,lenA=b-a,lenB=c
#define Le j Hy w=Xl 0,Xl LOK[j]-sh
#define Lf ANC_W
#define Lg indeg
#define Lh place
#define Li fresh
#define Lj merit
#define Lk chainStep
#define Ll floorCost
#define Lm extraCost
#define Ln ==0
#define Lo Z6 Za
#define Lp Za Z1
#define Lq Yc Zc
#define Lr dest]
#define Ls std::move
#define Lt ;}Y5
#define Lu refresh(s
#define Lv Z3.Ym
#define Lw Z2,Zw
#define Lx tableQ[u]
#define Ly Vo i,Zc j
#define Lz -Jc o1 Vt+(o2 Vt+(o3 Vt
#define L1 Zp t>Z1)Xj Za Vc=(t-Xy)
#define L2 fullGEi(Z3,s.Gi,s.Ei);s
#define L3 ANC_BS
#define L4 DESC_BS
#define L5 placed
#define L6 listSchedule
#define L7 QG_EST
#define L8 feasibleSwap
#define L9 bid
#define Ta gammaX
#define Tb old
#define Tc update
#define Td reverse
#define Te retries
#define Tf stop
#define Tg target
#define Th closeWindows
#define Ti reflect
#define Tj stride
#define Tk touched
#define Tl attempt
#define Tm logq(G
#define Tn 0;Za
#define To V3+1
#define Tp tax[Wc
#define Tq minv[j]
#define Tr )Zf if(
#define Ts invQ[v]
#define Tt V6=a;Je
#define Tu Uk[1]Qb
#define Tv V7(rem[v]
#define Tw Je-V6,y=To-Je,t Z5 Zp x
#define Tx w[Zx)a*n+nxt
#define Ty ;mx=Xl mx,w);sum+=w*Xd
#define Tz rev
#define T1 -Yn
#define T2 i+1
#define T3 =0;Zb
#define T4 BADA[Uy(Wq)]
#define T5 p+x,Y9*y)
#define T6 s.W5(V6,V3);
#define T7 SR[Zx)a*N+b]
#define T8 H0;i>=0;i--Ja=topo[i]
#define T9 Jb+=Jc t&Vg+(z&Vg)-Jc
#define Ba PIN
#define Bb succ
#define Bc Qsum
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
#define Bo timeoutR
#define Bp bound
#define Bq size
#define Br ratio
#define Bs late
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
#define B5 Yw,X7
#define B6 BESTV[a]
#define B7 sv(W0*Yg
#define B8 Zl[a][b]
#define B9 (e&Xn*Kf*Yg
#define Ca w=0;w<W;w++
#define Cb data0[i]={Zc(O H2,H3
#define Cc Kc<q Yl;i++)for(Z4&e
#define Cd t,Y9*x)Lt{Qn(t,T5 Qt
#define Ce 0.0
#define Cf ctx
#define Cg add
#define Ch res
#define Ci ans
#define Cj }Yd
#define Ck (Za
#define Cl skipWs()
#define Cm &&Ql>=4
#define Cn (Vd&8191)Ln
#define Co Zg<pair<string,Z7>>
#define Cp net.solve(Jg,Y0 TL*
#define Cq ++Jj){U1 Qc Zz=-1e6
#define Cr e.cap>Wd&&lvl[e.to]
#define Cs Jc o1&M)+(o2&M)+(o3
#define Ct Yc Xx=2;Tt=b;V3=d-1
#define Cu ;T9 l&Vg+(h&Vg);Hu+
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
#define C9 Xl 0
#define Pa propagateWindows()
#define Pb 0;if
#define Pc };Yt
#define Pd 1;if
#define Pe w.Y7
#define Pf Zv>=Z1
#define Pg =Wl Xt
#define Ph X0,v)
#define Pi Qz.Zm{
#define Pj k-1]
#define Pk t-1]
Yt RNG{Zu s;explicit RNG(Zu x):s(x?x:88172645463325252ULL){}Zu Yq(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Za uni(){Zd(Yq()>>11)*(Ut/9007199254740992.0)Wn Z0(Zc n){Zd Wl(((Yq()Wu*(Zu)Kt n)Wu;}};Ze Zh char*envs(Zh char*k,Zh char*d){Zh char*v=getenv(k);Zd v?v:d;}Ze V0 IN;Ze Zy IP=0;Yd readAll(){IN.U2(1<<22);Zy Wp=0 Zj;;Y6 Wp==IN Yl)IN.U2(IN Yl*2);Zy r=fread(IN.data()+Wp,1,IN Yl-Wp,stdin)Zp r==0)Xj Wp+=r;}IN.U2(Wp);IN.Zm 0);Cj Cl{Y4 IN[IP]&&(Uz' '||Uz'\n'||Uz'\r'||Uz'\t'||Uz'\v'||Uz'\f'))IP++;}Ze ll Xt{Cl;ll Jw+Ue;Zd v;}Ze Zi B1{Cl;Zi Jw+Kt Ue;v*=1000;if(Uz'.'){IP++;Zi Vb=100;Y4 Xg{v+=Vb*Kt Ue;Vb/=10;}}Zd v;}Ve readReal(){Cl Vl Jw+Ue Zp Uz'.'){IP++Vl f=0.1;Y4 Xg{v+=Ue*f;f*=0.1;}}Zd v;}Vf N;Ze ll L0,B;Ze B2>Qv;Ze Zg<ll>O,Ba,POUT;Ze Zg<Zi>SR;Ze Zg<Z7>>Bb,Qf;J5>lo,hi;Ve Bc,U;Z6 Zi sr Kn?0u:T7;}Lo sv Kn?Ce:Ck)(T7&0x1FFFFu)*0.001;}Lo rv Kn?Ce:Ck)(T7 Vt*0.001;}Lo logq(Za G){Zd U==0?Ce:log(Xl Bc+G,Wd));}Ve Xk=Ut;Lo dlogqFast(Za G,Za invQG,Za dG Y6 U==0)Zd Ce;if(invQG>Ut||Bc+G+dG<Ut)Zd Tm+dG)-Tm)Vl x=dG*invQG;if(x>=0.05||x<=-0.05)Zd Tm+dG)-Tm);Zd x*(Ut-x*(0.5-x*(Ut/3.0-x*0.25)));}Lo fastAccept(Za z Qc zc=z>-20.0?z:-20.0;zc=zc<Ce?zc:Ce;int32_t Qx=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Qn(&r,&Qx,sizeof r)Vl v=z>-20.0?Ck)r:Ce;Zd z>=Ce?Ut:v;}J6 Bd;Ze ll Cw;Ze ll fullCost(Qs&p){ll Cf=0,c=Cw;Zb a:p){c+=Ba[a]*Cf;Cf+=O[a];}Zd c;Cj fullGEi(Qs&p,ll&Gi,ll&Ei){Gi=Ei=0;Yk+1<N;k++){Zi v=SR[Zx)Hk*N+p[Wz];Gi+=v&0x1FFFFu;Ei+=v>>17;}Cj fullGE(Qs&p,Za&G,Za&E){ll Gi,Ei;fullGEi(p,Gi,Ei);G=(Hs;}Ve scoreF(Qs&p Qc G,E;fullGE(p,G,E);Zd Tm)-Ck)Uu/Ck)B-0.002*E;}J6 X3(Qs&p Y6(Zc)p Yl!=N)Yc Z7>Qo(N,-1)Qe Y6 Hk<0||Hk>=N||Qo[Hk]!=-1)Yc Qo[Hk]=k;}Ye{if(Qo[u]<J9||Qo[u]>Qi)Yc Vk[u]H8 Qo[u]>=Qo[v])Yc}Ys}Yt Data{Zc o,p;X4 e,l;};Ze Data data0 Z5;J5>topo;Vf Lf=0;Ze Zg<Zu>L3,L4;Wk isAnc Y2{Zd(L3[Zx)a*Lf+(b>>6)]>>(b&63))&1ULL;}Wk hasInter Y2{Zh Zu*da=&L4[Zx)a*Lf],*ab=&L3[Zx)b*Lf]Uf w=0;w<Lf;++w)if(da[w]&ab[w])Ys Yc}Wk Be Y2{Zd a!=b&&!isAnc(W0&&Xl lo[a]+1,lo[b])<=Y0 hi[a]+1,hi[b])&&!hasInter(W0;Cj Pa{Z7>Lg(N,0);Ye Vk[u])Lg[v]++;topo.clear();Z7>st;Ye if(!Lg[u])st.Zm u);Y4!st.Xs Ja=st.Hg;st.pop_back();topo.Zm u);Vk[u]H8--Lg[v]Ln)st.Ku Wn W=(N+63)/64;Lf=W;Zg<Zu>desc(Zx)N*W,0),anc(Zx)N*W,0)Uf i=T8;Vk[u]){desc[Zx)u*W+v/64]|=Qa(v%64)Uf Ca)desc[Zx)u*W+w]|=desc[Zx)v*W+w];}}Vy C7=topo[i];Vr){anc[Zx)v*W+u/64]|=Qa(u%64)Uf Ca)anc[Zx)v*W+w]|=anc[Zx)u*W+w];}}L3=anc;L4=desc;Z4 members=[&](Zh Zg<Zu>&bs,Zc u){Z7>out;Zb Ca){Zu x=bs[Zx)u*W+w];Y4 x Yb b=Xo(x);out.Zm w*64+b);x&=x-1;}}Zd out;}Uf round=0;round<4;round++){Yr Ko=Zr Zb i=T8;Z7>d=members(desc,u)Zp d.Xs)Zf Z7>hs;Zb v:d)hs.Zm Vu);sort(hs.Ym,hs.Qk)Xc Zz=Qi Zj Zy k=0;k<hs Yl;k++)Zz=Y0 Zz,hs[k]-Wl(k+1)Hx Zz<Qi){Qi=Zz;Ko=He}}Vy C7=topo[i];Z7>a=members(anc,v)Zp a.Xs)Zf Z7>ls;Zb u:a)ls.Zm J9);sort(ls.rbegin(),ls.rend())Xc Zz=V4 Zj Zy k=0;k<ls Yl;k++)Zz=Xl Zz,ls[k]+Wl(k+1)Hx Zz>V4){V4=Zz;Ko=He}Vh!Ko)Xj}}J6 edfFrom(Zh V0&L5,Zc Xy,Z7>*out=nullptr){Z7>Lg(N,0);Ye if(!L5[u])Vk[u])Lg[v]++;Zg<Z7>>bucket(N+1);priority_queue<Ho>,Zg<Ho>>,greater<Ho>>>ready;Z4 release=Vo v,C8 Y6 V4<=k)ready.push({Vu,v});Y5 bucket[V4].Ku;};Ye if(!L5[u]&&Lg[u]Ln)release(u,Xy);Yz=Xy;k<N;k++){Zb v:bucket[k])ready.push({Vu,v});bucket[k].clear(Hx ready.Xs)Yc Z4[h,v]=ready.top();ready.pop(Hx h<k)Yc if(out)out->Ku Uf w:Bb[v]H8--Lg[w]Ln)release(w,k+1);}Ys}Hh Priority,class OnPick>J5>L6(Priority Bf,OnPick onPick){Z7>Bg(N),due(N),We;V0 L5(N);Wv){Bg[v]=Qf[v]Yl;++due[Vu];}Yk<Hl Yb Yv=0,cut=
k Zj;cut<N;++cut){Yv+=due[cut]Zp Yv>=cut-k+1)Xj}Zc Zz=-1,X0=k?We.Hg:-1;Za Xp=-Z8;Wv Y6 L5[v]||Bg[v]||V4>k||Vu>cut||Vu<k Ud x=Bf(Ph Zp x>Xp){Zz=v;Xp=x;}Vh Zz<0)Zd{};We.Zm Zz);L5[Zz]=1;--due[hi[Zz]];Vk[Zz])--Bg[v];onPick(Zz);}Zd We;}J5>Ks Zh function<Za(Zc,Zc)>&Bf){Zd L6(Bf,[]Wl{});}J5>Qy(Qs&desired){Z7>Qg(N)Qe)Qg[desired[k]]=k;Zd Ks Vo,W2-Ck)Qg[v];});}Ve L7=Ut;Lo wEdge Y2{Zd sv(W0-0.002*L7*rv(W0;}Ve Vv(W2 Jf==0?1e18:Ck)Ua/Ck)Jf;}Yt Dinic{Yt E{Zc to;Za cap;Zc Tz;};Zg<Zg<E>>g;Z7>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Yu Cg(Zc a,Zc b,Za c){g[a].Zm{b,c,Wl g[b]Yl});g[b].Zm{a,0,Wl g[a]Yl-1});}Yr bfs(Zc s,Zc t){fill(lvl.Ym,lvl.Qk,-1);lvl[s]=0;Z7>q{s}Cc:g[q[i]]H8 Cr<0){lvl[e.to]=lvl[q[i]]+1;q.Zm e.to);}Zd lvl[t]>=0;}Za dfs(Zc v,Zc t,Za f Y6 v==t)Zd f;Zb&i=it[v];i<Wl g[v]Yl;i++){E&e=g[v][i]Zp Cr==lvl[v]+1 Qc d=dfs(e.to,t,Y0 f,e.cap)Hx d>Wd){e.cap-=d;g[e.to][e.Tz].cap+=d;Zd d;}}}Zd 0;}Za Ky(Zc s,Zc t Qc f=0;Y4 bfs(s,t)){fill(it.Ym,it.Qk,0);Y4 Za d=dfs(s,t,1e300))f+=d;}Zd f;}V0 sourceSide(Zc s){V0 H5(g Yl,0);Z7>q{s};H5[s]=1 Cc:g[q[i]]H8 e.cap>Wd&&!H5[e.to]){H5[e.to]=1;q.Zm e.to);}Zd H5;}};J5>Bh(Zh V0&inSet){Z7>X1(N,0);V7(inSet[v])Vr)if(inSet[u])X1[v]++;priority_queue<pair<Za,Zc>>pq;V7(inSet[v]&&!X1[v])pq.push({Vv(v),-v});Z7>out;Y4!pq.Xs C7=-pq.top().Xw;pq.pop();out.Ku Uf w:Bb[v]H8 inSet[w]&&--X1[w]Ln)pq.push({Vv(w),-w});}Zd out;}J5>sidneyOrder(Lp){V0 rem(N,1)Xc Kz=N;Z7>out;Y4 Kz>0&&Zv<Z1){Z7>avail;Tv){Yr ok=He Vr)if(rem[u]){ok=Zr Xj}if(ok)avail.Ku Wn zero=-1;Zb v:avail)if(Jf==0){zero=v;Xj}if(zero>=0){out.Zm zero);rem[zero]=0;Kz--;Zf}Zc bestV=avail[0]Uf v:avail)if(Vv(v)>Vv(bestV))bestV=v;V0 A(N,0);A[bestV]=1;Za K0=Vv(bestV),Vb=1;Tv)Vb+=Ua+K0*Jf Uf iter=0;iter<40;iter Hy s=N,t=N+1;Dinic d(N+2)Vl Qo=0;Tv Qc w=Ua-K0*Jf Zp w>0){d.Cg(s,v,w);Qo+=w;}Vj w<0)d.Cg(v,t,-w);Vr)if(rem[u])d.Cg(v,u,1e300);}Za f=d.Ky(s,t)Zp Qo-f<=1e-9*Vb)Xj V0 X2=d.sourceSide(s),C(N,0)Vl sp=0,so=B3 cnt=0;Tv&&X2[v]){C[v]=1;sp+=Ua;so+=Jf;cnt++;Vh!cnt||so<=0)Xj Za nl=sp/so;if(nl<=K0*(1+Wd))Xj K0=nl;A=C;}Z7>part=Bh(A)Uf v:part){out.Ku;rem[v]=0;Kz--;}Vh Kz>0)Zb v:Bh(rem))out.Ku;Zd out;Cj jointSeeds(Co>&Qz,X7,Lp){Zg<ll>extra(N*N),initial(N);Yo++u)Wv){ll inversion=Xl 0LL,Jf*Ba[u]-O[u]*Ua);extra[u*N+v]=inversion;initial[v]+=inversion;}Vi prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zj Za Z2:prices Y6 Zv>Z1)Xj Z4 Cx=initial;Z4 Xp=Vo X0,W2 wEdge(Ph/L7-Z2*Za(Cx[v])/B+0.04*Qd/N;};Z4 picked=Vo u){Wv)Cx[v]-=extra[u*N+v];};Z4 We=L6(Xp,picked)Zp X3(We))Pi"joint",Ls(We)});}}J5>assignment(Zh B2>&w,Zc n,Za sign){Vi INF=Z8;B2>u(n+1,0),v(n+1,0),minv(n+1);Z7>p(n+1,0),way(n+1,0);V0 used(n+1)Uf i=1;i<=n;i++){p[0]=i;Zc j0=0;fill(minv.Ym,minv.Qk,INF);fill(used.Ym,used.Qk,0);do{used[j0]=1;Zc i0=p[j0],j1=Tn Vm=INF;Vi*Qp=&w[Zx)(i0-1)*n]Uf j=1;j<=n;j++H8!used[j]Qc Jg=sign*Qp[j-1]-u[i0]-v[j]Zp Jg<Tq){Tq=Jg;way[j]=j0;Vh Tq<Vm){Vm=Tq;j1=j;}}Xa<=n;j++H8 used[j]){u[p[j]]+=Vm;v[j]-=Vm Lt Tq-=Vm;j0=j1;}Y4 p[j0]!=0);do{Zc j1=way[j0];p[j0]=p[j1];j0=j1;}Y4 j0);}Zd p;}J5>cycleCoverPath(Za&Qq Yb n=N+1;Vi FORBID=-1e7;B2>w(Zx)n*n,FORBID)Kx)Uc<N;b++Y6!Be(W0)Zf w[Zx)a*n+b]=wEdge(W0;}Z9 v++Y6 V4==0)w[Zx)N*n+v]=Pb(Vu==H0)w[Zx)v*n+N]=0;}Z4 p=assignment(w,n,-1);Z7>nxt(n)Uf j=1;j<=n;j++)nxt[p[j]-1]=j-1;Qq=0;Xb<n;a++)Qq+=Tx[a]];Z7>cyc(n,-1);Z4 label=[&](){fill(cyc.Ym,cyc.Qk,-1)Xc c T3 s=0;s<n;s++H8 cyc[s]<0 Yb x=s;Y4 cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;}Zd c;}Xc ncyc=label();Y4 ncyc>1 Qc Zz=-Z8;Zc ba=-1,bb=-1;Xb<n;a++Qc wa=Tx
[a]]Uf b=a+1;b<n;b++H8 cyc[a]!=cyc[b]Qc g=Tx[b]]+w[Zx)b*n+nxt[a]]-wa-w[Zx)b*n+nxt[b]]Zp g>Zz){Zz=g;ba=a;bb=b;}}}Qh(nxt[ba],nxt[bb]);ncyc=label();}Z7>path;Zb x=nxt[N];x!=N;x=nxt[x])path.Zm x);Zd path;}Yt Zo{Z7>p,Qo;Zg<ll>PO,PP;ll Y8=0,Gi=0,Ei=Tn G=0,E=0,invQG=Ut;Yu H1{G=(Hs;invQG=(Bc+G>=Ut)?(Ut/(Bc+G)):2.0;}Yu Wt Qs&perm){p=perm;Qo.Ww,0);PO.Ww+1,0);PP.Ww+1,0);W5(0,H0);Y8=Uu;fullGEi(p,Gi,Ei);H1;}Yu W5(Zc a,Zc c){Yz=a;k<=c;k++){Qo[Hk]=k;PO[Wz=PO[k]+O[Hk];PP[Wz=PP[k]+Ba[Hk];}}Za F()J8 Tm)-Ck)Y8*Xk-0.002*E Wn at(C8)J8(k<0||k>=N)?-1:Hk;}Pc V8{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z6 Yu deltaBlock(Yw,V8&m Xi=V3;Zc pa=Ug(a-1),x1=Z3[a],xb=Z3[b-1],y1=Z3[b],yc=Z3[c],nc=Ug(c+1);Zi o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Kd+(n2&M)+(n3&M))-Cs&M))Ht)Lz);ll OA=Um,PA=Us,OB=Yn[c+1]T1[b],PB=Yx[c+1]By[b];Kj=OB*PA-OA*PB;}Wk precedenceBlock(Ld-b+Pd(lenA<=lenB){Wm)Zb y:Bb[Xv]Yb q=Yi[y]Zp q>=b&&q<=c)Yc}}Y5{Yz=b;k<=c;k++)Zb x:Qf[Xv]Yb q=Yi[x]Zp q>=a&&q<b)Yc}}Ys}Wk feasibleBlock(Ld-b+1;Wm)if(k+lenB>hi[Xv])Yc Yz=b;k<=c;k++H8 k-lenA<lo[Xv])Yc Zd Y1,m);}Z6 Yu applyBlock(Yh Yb*p=Jt+V6,x=Tw<y){Qn(t,p,Y9*x)Qt,T5;Qn(p+y,Cd+y,p,Y9*x);Qn(p,t,Y9*y);}T6}Z6 Yu deltaSwap(Yw,V8&m Hq;Zc Jx],a=Ug(p1-1),b=Z3[p1+1],c=Z3[p2-1],d=Ug(p2+1);Zi o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Kd+(n2&M)+(n3&M)+(n4&M))-Cs&M)+(o4&M))Ht+(n4 Vt)Lz+(o4 Vt);ll OM=Yn[p2]T1[p1+1],PM=Yx[p2]By[p1+1];Kj=(O[y]-O[x])*PM+O[y]*Ba[x]+OM*Ba[x]-O[x]*Ba[y]-OM*Ba[y];}Wk K1(J7 Hq,Jx]Uf z:Bb[x]Yb q=Yi[z]Zp q>p1&&q<=p2)Yc}Zb z:Qf[y]Yb q=Yi[z]Zp q>=p1&&q<p2)Yc}Ys}Wk L8(J7 Hq,Jx]Zp hi[x]<p2||lo[y]>p1)Yc Zd K1(W1;}Z6 Yu applySwap(Yh){Qh(Z3[V6],Z3[V3]);T6}Z6 Zc pickDist(X7 Y6 N<=1)Zd 1;Zu r=X9;Zi hi32=Kt(r Wu,lo32=Kt r;Zc lim=(lo32<3435973837u)?Y0 H0,12):(H0);Zd 1+Wl(((Zu)hi32*Kt lim)Wu;}Ze Zg<Z7>>X5;J5>Cy,Jz;Ve Ch Z5,L9 Z5,Xd Bz,Q0,bPrice,Ta;Vf Wf;Ve tax Bz,toll;Ze ll prof Bz;Vf lowP Z5,highP Z5;Yd slotPrices(){Yf Yb l=0,n=0;ll a Z5;V7(u!=v Y6 isAnc(Ka||Vu<=J9)++l;Vj!isAnc(v,u)&&V4<Qi)a[n++]=Jf*Ba[u]-O[u]*Ua;}sort(a,a+n);ll*p=prof[u];p[l]=0;Yk<n;++k)p[l+Wz=p[l+k]+a[k]Xc x=lowP[u]=Xl l,J9),y=highP[u]=Y0 l+n,Qi);ll Bi=*min_element(p+x,p+y+1);Yz=x;k<=y;k++)Hk-=Bi;}Ye Z9 v Hy l=Xl lowP[u],lowP[v]-1),r=Y0 highP[u],highP[v]-1)Zp l>r){Tp=1e5;Zf}Z4 f=Vo k){Zd prof[u][k]+prof[v][Wz;};Y4 l<r Yb m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Y5 r=m;}Tp=Xk*f(l);}Cj K2(Za t){Q0=.72;bPrice=.55;Ta=.48;Wf=4;Yo++u)Wv)Xd[Wc=Be(Ka?sv(Ka*t-Kv(Ka-toll*Tp:-1e9;Zb Jj=0;Jj<Wf;Cq,Xw=Zz;Xa<N;++j Qc q=Jj%2?Xd[j][i]-Ch[j]:Xd[W3-L9[j]Zp q>Zz)Xw=Zz,Zz=q;Vj q>Xw)Xw=q;Vh Xw<-10)Xw=Zz<-10?0:Zz;Za&x=Jj%2?L9[i]:Ch[i];x=.55*x+.45*(bPrice*Xw+(1-bPrice)*Zz);}}Cj alternatives(Yw){Zb Jj=0;Jj<2;Cq;Xa<N;++j Y6 Yi[Jj%2?i:j]==1+Yi[Jj%2?j:i]Ud q=Jj%2?Xd[j][i]-Ch[j]:Xd[W3-L9[j];Zz=Xl q,Zz);Vh Zz<-10 Ud&x=Jj%2?L9[i]:Ch[i];x=(x+Zz)*.5;}}Cj Ux{X5.Ww,{});Xb<N;++a H9&Qp=X5[a];Uc<N;++b)if(Be(W0)Qp.Zm b)Xc Yv=Y0 24,Zc(Qp Yl));partial_sort(Qp.Ym,Qp.Ym+Yv,Qp.Qk,Vo x,Zc y){Zd Xd[a][x]-Q0*L9[x]>Xd[a][y]-Q0*L9[y];});Qp.U2(Yv);}Cy.assign(Zx)N*24,0);Jz.Ww,0);Xb<N;++a){Jz[a]=Wl X5[a]Yl;Bj(X5[a].Ym,X5[a].Qk,Cy.Ym+Zx)a*24);}}Yt LinkHistory{Zc Yq Z5[16];Zq char Cz Z5[16][16],options Z5[16];Yu B4{Vy)Xa<Yv;j Hy n=0;Yk<Yv;k++H8 Yq[i][k]>=0&&Yq[i][k]!=Yq[W3)Cz[W3[n++]=k;options[W3=n;}}Zc alternative(Zc i,Zc j,Zq C0 Yb n=options[W3;Zd n?Cz[W3[(C0*n)>>8]:j Wn Yv=0,slot=0;Yu save(Yw){U1)Yq[Up]][slot]=Ug(T2);slot=(slot
+1)&15;Yv=Y0 Yv+1,16);B4;}};Ze LinkHistory Y3;Vf V1 Z5,Ui Z5;Vf Bk Z5,active Z5,na;Vf rare,activeP;Ve conf,Q1;Yd updateCoalitions(B5 Y6 N<4)Zd;Ve ev Z5,tmp Z5;Ya+1<N;++i Yb a=Up],b=Up+1];ev[i]=B7 Ur(W0 Xc freq=0;Xa<Ql;j++)freq+=Y3.Yq[a][j]==b;Bk[a]=freq;ev[i]+=conf*(Kf+40*Yg)*freq/16.;tmp[i]=ev[i];}na=0;Bk[Z3.Hg]=0;Xa<N;j++H8 Bk[j]<rare)active[na++]=j;Zc qidx=((H0)*58)/100;J0(tmp,tmp+qidx,tmp+(H0))Vl thr=tmp[qidx]Xc Xy=0;U1 Y6 T2==N||ev[i]<thr||i-Xy+1>=16||!Zt(16)){Yz=Xy;k<=i;++k){V1[Xv]=i-k+1;Ui[Xv]=k-Xy+1;}Xy=T2;}}}Vf BADA Z5,Wq=0;Ve BESTV Z5;Yd refreshBad(Yw){Ze pair<Za,Zc>Wg Z5;Zc n=0;Yk+1<Hl Yb a=Xv,b=Z3[Wz Vl v=B7 Ur(W0;Wg[n++]={v-Xl v,B6)-Ta*L9[b],a};}Wq=Xl 1,Y0 n,N/10));J0(Wg,Wg+Wq-1,Wg+n);Ya<Wq;++i)BADA[i]=Wg[i].Xw;}J6 propose(B5,V8&m,Zq Zs=0){Zu r0=X9;Zi b0=Kt(r0 Wu,b1=Kt r0;if(N>=5&&b0<(Zs?3650722201u:2018634629u)Yb x=Wl(((Zu)b1*Kt N)Wu,y;{V9 xb=Yi[BADA[((b1 Hz)*Kt Wq)Hz]],msk=-Wl((Wq!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}V9 px=Z3[x];Zh Zi cs=Y0 Zs?Zs:24u,Kt Jz[px]);Zu r1=X9 Xc prefDir=Pb(Zs Cm&&(r1 Wu<1073741824u C7=Y3.Yq[px][Zt(Ql)La y=Vz;}Vj!cs||Kt(r1 Wu<687194767u)y=Wl(((Zu)Kt r1*Kt N)Wu;Y5{Zi k1=1u+Kt(((Zu)Kt r1*cs)Wu Xc entry=Cy[Zx)px*24+Zt(Wl k1)];y=Yi[entry&0xFFFF];prefDir=entry Hz;Vh Km Zu r2=X9 Xc glim=(Zs||Kt(r2 Wu<2576980378u)?Y0 6,N):N;Zc Jk=1+Wl(((Zu)Kt r2*Kt glim)Wu;Zh Yr lt=x<y;Yr sd=(r2&1ULL)!=Pb(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zp Zs&&((r2>>42)&7ULL)<3ULL Yb clen=sd?V1[Z3[y]]:Ui[px];Jk=clen Wn a1=sd?x+1:C9,x-Jk+1),b1p=sd?y:x+1,c1=sd?Y0 H0,y+Jk-1):y-1;Zc b2=sd?Y0 x,y+Jk):Xl y+1,x-Jk+1);Xx=0;V6=lt?a1:y;Je=lt?b1p:b2;V3=lt?c1:x;Wo;Ys}if(N>=3&&b1<1073741824u Yb p1=Zt(N),d=1+pickDist(Va),p2=p1+d;if(p2>=N)Yc Xx=1;V6=p1;V3=p2;Je=-1;deltaSwap(W1;Ys}Zi rl=Kt(X9 Wu Xc Wp=1+(rl>=2362232013u)+(rl>=3435973837u)Zp rl>=3951369912u)Wp=4+Zt(5)Xc d=pickDist(Va),i=Zt(N);Zh Yr fw=(X9&1ULL)!=0;Xx=0;V6=fw?i:i-d;Je=fw?i+Wp:i;V3=fw?i+Wp+d-1:i+Wp-Pd(V6<0||Je<=V6||V3<Je||V3>=N)Yc Wo;Ys}Wk four(B5,V8&m,Zc Yy,Zc C1){Zu r=X9 Xc x=Zt(N),y Zp(r&7)<2&&Wq)x=Yi[BADA[Zt(Wq)]]Xc u=Z3[x]Zp(r&24)&&Jz[u])y=Yi[Cy[24*u+Zt(1+Zt(Y0 12,Jz[u])))]Vp];Vj(r&32)Cm Yb Qu[Zt(Ql)La y=Vz Lt y=Zt(N)Zp Km Zc a=Y0 x+1,y),c=Xl x+1,y)Xc p=1+Zt(Yy),q=1+Zt(Yy)Zp(r&192)Ln)p=V1[Z3[y]],q=Ui[u]Zp((r>>12)&15)<(Zq)C1)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q Lt b=a+p,d=c+q;if(a<0||b>=c||d>N)Ct;m.j=c;Z4 cross=Ly Yb x=Ug(i-1),y=Ug(j-1),v=Ug(i),w=Ug(j);Zi l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v)Cu(h Vt);};cross(a,c);cross(b,d);Kj=(Yn[d]T1[b])*(Yx[c]By[a])-(Yx[d]By[b])*(Yn[c]T1[a]);Ys}Wk fourPrec(Zh Jy;Wm)Vk[Xv]H8 Vz>=b&&Vz<d)Yc Yz=c;k<d;k++)Zb v:Qf[Xv]H8 Vz>=b&&Vz<c)Yc Ys}Wk fourFeas(Zh Jy;Wm)if(k+d-b>hi[Xv])Yc Yz=c;k<d;k++H8 k+a-c<lo[Xv])Lq step=d-c-(b-a)Zp step)Yz=b;k<c;k++H8 k+step<lo[Xv]||k+step>hi[Xv])Yc Zd fourPrec(W1;Cj fourApply(Jy;Zc temp Z5;Z4 p=Jt;Bj(p+a,p+b,temp);Bj(p+c,p+d,Hp)Qt+a+(d-c),p+b,(c-b)*Y9);Bj(temp,Hp,p+d-(b-a));Bj(Hp,Hp+(d-c),p+a);s.W5(a,d-1);}Wk Q2(J7){Zd Xx==2?fourFeas(W1:Xx==0?feasibleBlock(W1:L8(W1;}Z6 Yu applyMove(Yh Y6 Xx==2)fourApply(W1;Vj Xx==0)applyBlock(W1;Y5 applySwap(W1;s.W4;}Lo deltaF(J7,Zc phase,Za Z2=Ut Y6 phase==0)Zd-Ck)Kj*Xk;Vi v=dlogqFast(s.G,Yg,Ck)Jb*0.001)-Z2*Ck)Kj*Xk-Ck)Jd*2e-6;Zd(Kk+Kj>B&&Kj>0)?-Z8:v;}Ve C2(B5,Zc phase Qc sum=B3 cnt T3 it=0;it<4000&&cnt<600;it++){Hr,phase)Zp d<0&&isfinite(d)){sum+=-d;cnt++;}}Zd cnt?(sum/cnt)/0.9:1e-6;}Ze Zo K3;Ve U3=-Z8;J6 Q3;Yd Yp(Yw Y6 Q3)Zd;if(Kk>B)Zd;Za f=s.F(Hx f>U3){U3=f;K3=s;}Cj budgetPhase
(Zk,X7,Lp){Zo Bl=s;Za T0=C2(s,Va,0),T=T0,Uv=Ut/T,Xy=Zv Zj long it=0;Kk>B;it++Y6(it&255)Ln Qc t=Zv L1/Xl 1e-9,Z1-Xy);T=T0*pow(1e-4,Vc);Uv=Ut/T;}Hr,0)Zp d<0&&Qd>=fastAccept(d*Uv)Tr!Q2(W1)Zf Vq Zp Kk<Bl.Y8)Bl=s;}s=Ls(Bl);}Yt Zn{Ze V2 X6=1000000;Yr U4=Zr Zc X8=0,Y7 Z5={},D Z5,U5 Z5;alignas(32)X4 LOK[528],HIK[528],Xd[528];Yu adjust(Yw){Yk<Hl Yb&w=U5[Xv];w=Vx w+(D[k]?2:-1),4,20);}Wt s);Yk<Hl)Y7[Wz=Y7[k]+D[k];X8=Y7[N];}Vf Xe(Zc v,C8){Zd Xl{0,V4-k,k-Vu});}Yu refresh(Yw,C8 C7=Xv;LOK[k]=V4-k;HIK[k]=k-Vu;Xd[k]=U5[v];D[k]=Xd[k]*Xe(v,k);}Yu Wt Yw){Yk<Hl)Lu,k)Wn Vw(Zh V8&m)J8 X8?Y7[To]-Y7[V6]:0;}Hh Reject>Yr run(Zc Q4,Zc to,Zc sh,Zc&Xq,Reject&U6)Zh{Zb j0=Q4;j0<=to;j0+=16 Yb mx=0,sum=Pb(j0+15<=to){Zb j=j0;j<j0+16;Cv;}}Y5{Zb j=j0;j<=to;Cv;}Vh mx>8)Yc Xq+=sum;if(U6(Xq))Yc}Ys}Hh Reject>Zc Vm(J7,Zc Tb,Reject U6)Zh{if(U4)Zd 0;V9 a=V6,b=Je,c=V3;if(Xx==2 Yb j=m.j,d=c+1,z=-Tb Zp!run(a,b-1,d-b,z,U6)||!run(j,c,a-j,z,U6)||!run(b,j-1,d-j-b+a,z,U6))Zd X6;Zd z;Vh Xx Yb V5[c],u=Xe(x,c),v=Xe(y,a)Zp Xl Ka>8)Zd X6;Zd Xd[a]*u+Xd[c]*v-D[a]-D[c]Wn Xq=-Tb;if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)Zd X6 Zp!run(a,b-1,c-b+1,Xq,U6)||!run(b,c,a-b,Xq,U6))Zd X6;Zd Xq;}Yu Tc(J7,Zc Xq Y6 U4)Zd;V9 was=X8;X8+=Xq;V9 a=V6,c=V3;if(Xx==1){Lu,a);Lu,c)Lt Yz=a;k<=c;++k)Lu,k)Zp X8){Yz=was?a:0;k<=(was?c:H0);++k)Y7[Wz=Y7[k]+D[k]Zp was&&Xq)Yz=c+2;k<=N;k++)Y7[k]+=Xq;}}};Ve rent;Ze Vi blend=0.253,alive=1.29,valuePrice=1.16;Ze Vi drop=2.4;Yd rerank(Yw,Zc u Yb i=Kl,Yv=Tn r=1./(Un)Vl Wg[24],Vb=0.002+100.0*Yg;Zc*Qp=Cy.data()+24*u;Zb v:X5[u]Yb j=Vz,p=Ug(j-1)Vl join=sv(Ka*Yg Ur(Ka,lost=sv(p,v)*Yg Ur(p,v)Xc dv=Wx(v,i+(i<j)),du=Wx(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yn[j]T1[T2],pm=Yx[j]By[T2];dCv=Jf*pm-Ua*om;dCu=om*Ba[u]-pm*O[u]Lt{ll om1=Yn[T2]T1[j+1],pm1=Yx[T2]By[j+1],om2=Yn[i]T1[j],pm2=Yx[i]By[j];dCv=om1*Ua-pm1*Jf;dCu=O[u]*pm2-Ba[u]*om2;}Za penV=Vb*Y0 0.5,0.06*dv)+Vx 0.65*Za(dCv)*Xk,-0.5*Vb,2.0*Vb)Vl penU=Vb*Y0 0.5,0.06*du)+Vx 0.65*Za(dCu)*Xk,-0.5*Vb,2.0*Vb)Xc entry=((penV<=penU?2:1)<<16)|v;Za forgone=p<0?0:lost-Ch[p]Vl Xp=join-rent*Tp-Ta*forgone-(1-Ta)*L9[v]*Q0-Y0 penV,penU)-Vb*(0.25*abs(i-j)/N)Zp p>=0)Xp-=Q1*Vb*(Bk[p]/16.0)Zp v==X5[u].Xz())Xp+=.35*Vb;Za z=join*r,reg=z-(L9[v]+Ch[u])*r,di=abs(T2-j),fee=r*Tp Vl pu=dCu*(r*Xk),pv=dCv*(r*Xk)Vl Lh=Vx Y0 pu+.1*du,pv+.1*dv),-1.,3.)Vl Hw=.29*Y0 8.,.2*Y0 du,dv))-.74*Y0 1.,.2*du)-.54*Y0 1.,.2*dv)Vl Li=1.9*z+3.02*reg-1.16*Xl 0.,reg)-1.18*forgone*r-1.37*Y0 1.,fee);Li+=Hw-.4*Y0 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X5[u].Xz());Li-=alive*(p>=0?Bk[p]/16.:0.);Li-=valuePrice*(.39*Vx pu,-1.,3.)+.25*Vx pv,-1.,3.)-.24*Vx Y0 pu,pv),-1.,2.)+.71*Lh+.51*Vx Lh,0.,2.));Xp=(1.-blend)*Xp*(r*4.9)+blend*Li-drop*(T2==j)Xc k=Yv++;Y4 k&&Wg[Pj<Xp){Wg[k]=Wg[Pj;Qp[k]=Qp[Pj;--k;}Wg[k]=Xp;Qp[k]=entry;}}Ve initialExtraPrice(Yw Qc sum=Ce;Wv)sum+=abs(Za(Jf)*Yx[N]-Za(Ua)*Yn[N])*Xk;Zd Vx 0.003*N/(sum+0.1),0.45,4.0);}Vf tableQ Z5[32],slotsQ[25][32];Ze Zi Zl Bz;Yd fillQ(Zc u,Zq sh Yb cs=Y0 sh,(Zq)Jz[u]);Ya<32;++i Yb h=slotsQ[cs][i];Lx[i]=cs?Cy[u*24+h]:u;}Cj initQ(Zq sh){Ya<=N;i++)Zl[i][N]=Zl[N][i]=0;Yz=1;k<=24;++k Qc prob=0,g=B3 j T3 i=1;i<=k;++i)g+=Ut/i;Ya<k;++i){prob+=g/k;g-=Ut/(T2);Y4 j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Yo++u){fillQ(u,sh);Wv)Zl[Wc=(sr(Ka&Vg+((sr(Ka Vt<<19);}}Vf oldP=2,GAP=6,coalP=3;Wk quick(B5,V8&m){Zu r=X9 Xc u=Jc Zu(Zi(r))*N)Wu Zp Zc(r>>Ke(r Hz Vp)*na)Hz];Vj(r&3)Ln&&Wq)u=BADA[((r Hz Vp)*Wq)Hz]Xc id=0,x=Kl,e=Lx[(r>>35)&31]Xc v=e Vp;if(Jc r>>47)&7)<oldP Cm){id=((r>>56)*Ql)>>8;Qu[id]Zp
v<0||Ug(x+1)==v){id=Y3.alternative(u,id,(r>>4)&255);Qu[id La}e=v Wn y=Vz Zp Km Yr X1=x<y;Yr X2=((e Hz)&&((r>>40)&3))?Yr(e Vt:Yr(r>>42&1)Xc Jk=1+Jc(r>>50 Vp)*GAP)>>14)Zp Jc r>>43)&7)<coalP)Jk=X2?V1[v]:Ui[u];{if(X2?(x+Zc(X1)<V4-8||x+Zc(X1)>Vu+8):(y-Zc(X1)<J9-8||y-Zc(X1)>Qi+8))Yc Vh!(e Hz)&&oldP>Zc(r>>47&7)Cm Yb ref=id;Jk=Pd(X2){Y4 y+Jk<N&&Y3.Yq[Z3[y+Jk-1]][ref]==Z3[y+Jk])++Jk Lt{Y4 x>=Jk&&Y3.Yq[Z3[x-Jk]][ref]==Z3[x+1-Jk])++Jk;}}Zc z=X2?y+Jk:x+1-Jk;Zc a=V6=X1?Y0 x+1,C9,z)):y;Zc b=Je=X1?(X2?y:x+1):Y0 x,Xl y+1,z))Xc c=X1?Xl y,Y0 N,z)):x+1;V3=c-1;Zc i=a?Z3[a-1]:N,j=Z3[b-1],k=Z3[c-1],A=Z3[a],D=Z3[b],C=c==N?N:Z3[c];Zi g=Zl[i][D]+Zl[j][C]+Zl[k][A],h=Zl[i][A]+Zl[j][D]+Zl[k][C];Jb=Zc(g&Xn-Zc(h&Xn;Jd=Zc(g Jh-Zc(h Jh;Kj=(Yn[c]T1[b])*(Us)-(Yx[c]By[b])*(Um);Ys}Vf crossed Z5[6],xc Z5,scan;Ve term,Jl;Ze X4 Lj Bz;Z6 Zc Bm(Yw,Zc a,Zc c Ja=Z3[a-1],v=Z3[c-1],V5[c];Zd Lj[u][y]+Lj[v][x]-Lj[u][x]-Lj[v][y];Cj pairCuts(Yw,Zc u Yb a=Kl+1,n=0,k[6]Zp a<N)Zb z=0;z<Jz[u];z Hy b=Yi[Cy[24*u+z]Vp]Xc d=abs(b-a)Zp!b||d<2 Xu v=Z3[b-1],V5[b]Xc A=Wx(x,b)+Wx(y,a)Xc B=Wx(u,b-1)+Wx(v,a-1)Xc g=Bm(s,W0-Zc(term*28000*Ck(d)/N+.16*Y0 9,Y0 A,B)))Hx n>=6&&g<=k[5]Xu t=Y0 n,5);Y4 t&&k[Pk<g)k[t]=k[Pk,Hm[t]=Hm[Pk,--t;k[t]=g;Hm[t]=y;n=Y0 6,n+1);}xc[u]=n;}Wk braid(Lb,Zc Yy,Zc C1 Ja=Uy(N),x=Kl+1 Zp!xc[u]||x>=N)Lq y=Yi[Hm[Uy(1+Uy(xc[u]))]]Zp x>y)Qh(x,y)Zp!x||x+1>=y)Lq a=0,b=0,c=0,d=Tn Zz=-1e99;Xa<scan;j++){Zu w=Kb Xc i=1+Jc(w Wu*Yy)Wu Xc k=(w&15)<(Zq)C1?i:1+Jc(w>>8 Vp)*Yy)Hz)Xc A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zp!A||A<0||B>=C||D>=N Xu f=w&16?Bm(s,A,C):Bm(s,B,D);ll Y8=(Yn[D]T1[B])*(Yx[C]By[A])-(Yx[D]By[B])*(Yn[C]T1[A])Vl q=f-Y8*Jl;if(q>Zz)Zz=q,a=A,b=B,c=C,d=D,Kj=Y8;Vh!a)Ct;m.j=c;Z4 Cg=Ly Yb x=Up-1],y=Z3[j-1],v=Up],w=Z3[j];Zi l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v)Cu(h Vt);};Cg(a,c);Cg(b,d);Ys}Ve coins[4096];Vf multiK,nShift;Wk fan(Lb,Za Uv,Za Z2,Za slack,Za&Wh){Zu a=Kb,b=Kb Xc u=Jc Zu(Zi(a))*N)Wu Zp Zc(a>>Ke(a Hz Vp)*na)Hz];Vj!(a&3)&&Wq)u=BADA[((a Hz Vp)*Wq)Hz]Xc i=Kl+1,e=Lx[a>>35&31],v=e Vp;if(Zc(a>>46&7)<oldP Cm){Qu[(a>>56)*Ql>>8 La e=v Wn j=Vz Zp i==j||i-1==j)Yc Yr X2=e Hz&&(a>>40&3)?Yr(e Vt:Yr(a>>42&1)Zp X2?Wx(v,i-(i>j))>8:Wx(u,j-(i<=j))>8)Lq x=i==N?N:Up],y=!j?N:Z3[j-1];ll q=Yn[j]T1[i],p=Yx[j]By[i]Vl P=Xk*Z2*p,Q=Xk*Z2*q;Zc Jk=Zc(a>>43&7)<coalP?(X2?V1[v]:Ui[u]):1+Jc(a>>50)*nShift)>>14)Xc mn=i<j?(X2?j+1:0):j+1,mx=i<j?(X2?N:i-1):i-Pd(mn>mx)Lq k=X2?Y0 mx,j+Jk):Xl mn,i-Jk);Zi l=Zl[Wc,h=Zl[u][x]+Zl[y][v];Vi Vb=Yg*Kf;Za th=1/Uv,Zz=B3 kept=-1;Zb t=0;t<multiK;t Hy w=k+(X2?t:-t)Zp w>mx||w<mn)w=X2?mn+t-1:mx-t+Pd(w<mn||w>mx)Xj Zc o=w?Z3[w-1]:N,d=w<N?Z3[w]:N;Zi ge=l+Zl[y][d]+Zl[o][x],Tb=h+Zl[o][d]Xc dg=Zc(ge&Xn-Zc(Tb&Xn,dr=Zc(ge Jh-Zc(Tb Jh Vl Jm=coins[b&4095]*th;Za z=slack+dg*Vb-dr*2e-6-(Yn[w]T1 H2*P+(Yx[w]By H2*Q+Jm;if(z>Zz){Zz=z;Wh=Jm;kept=w;Jb=dg;Jd=dr;Xj}b>>=12;Vh kept<0)Yc k=kept;V6=Y0{i,j,k});V3=Xl{i,j,k})-1;Je=i+j+k-V6-V3-1;Kj=(Yn[k]T1 H2*p-(Yx[k]By H2*q;Ys}Vf maxBlock,extendC;J6 lift(Yh,Zn&w,Za Jm,Ul,RNG&r Xi=To;Yr Xh=b-a<c-b;if(Y0 b-a,c-b)>4||c-a<3)Yc Zu keep[8]={};Z4&Qp=Xh?L4:L3;Z4 Cg=Vo v H9*p=&Qp[Lf*v]Uf z=0;z<Lf;z++)keep[z]|=p[z];}Xc l=Xh?b:a,h=Xh?c:b;Yz=Xh?a:b;k<(Xh?b:c);k++)Cg(Xv)Xc p Z5,t Z5,n=0,f=0;Yr spread=extendC&&Uy(16)<extendC;Zc Q5=-1;Zb d=0;d<h-l;d Hy k=Xh?l+d:h-d-1,x=Xv;Yr force=keep[x>>6]>>(x&63)&1 Zp!force&&spread&&k==Q5){force=He Cg(x);Vh force Y6 n>=maxBlock)Yc t[n++]=x;if(spread&&((Xh?V1[x]:Ui[x])>1))Q5=k+(Xh?1:-1)Lt p[a+f++]=x;Vh!n||!f)Yc if(Xh){Bj(Lv+a,Lv+b,p+a+f)
;Bj(t,t+n,p+c-n)Lt{Td(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Bj(Lv+b,Lv+c,p+a+n)Wn dg=0,de=0,Vm=-w.Vw(m),u=Ug(a-1),v=u;ll po=Yn[a],dc T3 i=a;i<=c;i Hy x=i==c?Ug(c):p[i],y=Ug(i);Zi j=sr(u,x),k=sr(v,y);dg+=Zc(j&Vg-Zc(k&Vg;de+=Zc(j Vt-Zc(k Vt;u=x;v=y;if(i==c)Xj Zc d=Wx(x,i)Zp d>8)Yc Vm+=d*w.U5[x];dc+=(po-Yn[Yi[x]])*Ba[x];po+=O[x];Vh Kk+dc>B||dg*Kf*Yg-de*2e-6-Z2*dc*Xk+Jm<=Zw*Vm)Yc Bj(p+a,p+c,Lv+a);s.W5(a,c-1);Kk+=dc;s.Gi+=dg;s.Ei+=de;s.H1;w.Tc(s,m,Vm);Ys}Ve Bn[65536],therm,baseNoise;Vf lenG,keepG;J6 heatBath(Lb,Za Uv,Ul,Za&Wh Yb a=(Wq&&Uy(4)Ln)?(Yi[T4]+1)%N:Uy(N)Xc Wp=Y0 N-a,Uy(16)<keepG?V1[Z3[a]]:1+Uy(lenG))Xc b=a+Wp,V5[b-1],lo0=0,hi0=N-Wp;Zb i=a;i<b;i++Ja=Up];lo0=Xl lo0,J9-i+a);hi0=Y0 hi0,Qi-i+a)Uf v:Qf[u]H8 Vz<a)lo0=Xl lo0,Vz+1);Vk[u]H8 Vz>=b)hi0=Y0 hi0,Vz-Wp);Vh lo0>hi0)Lq l=Ug(a-1),h=Ug(b);Z4 Xp=Ly){Zi z=sr(i,j);Zd Zc(z&Vg*Yg*Kf-Zc(z Vt*2.e-6;}Vl Q0=Z2*Xk*(Us),beta0=Z2*Xk*(Um)Vl c0=Xp(l,x)+Xp(y,h)-Xp(l,h)-Q0*Yn[a]+beta0*Yx[a];Zq Vs=Kb Vp;Za T=therm/Uv,ss=B3 Qo=-1;Za Zz=c0+T*baseNoise*Bn[Kb Vp]-Y0 2.e-3,Zw*8);Yz=lo0;k<=hi0+Wp;k++Y6(k>=a&&k<=b)||(k<a?k:k-Wp)<lo0||(k<a?k:k-Wp)>hi0 Xu i=Ug(k-1),j=Ug(k)Vl z=Xp(i,x)+Xp(y,j)-Xp(i,j)-Q0*Yn[k]+beta0*Yx[k]Vl nx=Bn[(Vs+k)Vp]*T;if(z+nx>Zz)Zz=z+nx,Qo=k,ss=nx;Vh Qo<0)Yc V6=Y0 a,Qo);V3=Xl b,Qo)-1;Je=Qo<a?a:b;Wo;Wh=Xl 0.,ss);Ys}Vf invK,invQ Z5[12],nr Z5;Yd Uq{Z9 v Hy n=Tn Qg[12];Ye{if(Xd[Wc<-1e6 Ud x=Xd[Wc-Q0*Ch[u]Xc t=Y0 11,n)Zp n==12&&x<=Qg[11])Zf Y4 t&&x>Qg[Pk)Qg[t]=Qg[Pk,Ts[t]=Ts[Pk,t--;Qg[t]=x;Ts[t]=u;n=Y0 12,n+1);}nr[v]=n;}}Vf layers;Ve K4,Jn,recovery;Ve weightR,limitR,pruneR,H6;Ze array<ll,3>oldKey[24];Vf W6;Vf tick,Bo;Ve caution;Vf dead Bz;Vf nextK,stepK;Z6 Yu turn(Kw,Zh V8&m,Zc Xq Y6 w.U4){Vq;Zd Wn*p=Jt+V6,x=Tw<y){Qn(t,p,Y9*x)Qt,T5;Qn(p+y,Cd+y,p,Y9*x);Qn(p,t,Y9*y)Wn was=w.X8;w.X8+=Xq;Zc Xy=was?Pe[V6]:0;ll o=Yn[V6],r=Yx[V6];Yz=V6;k<=V3;k Hy v=Xv;Z4&z=data0[v];Vz=k;Yn[Wz=o+=z.o;Yx[Wz=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Xd[k]=w.U5[v];w.D[k]=b*C9,Xl l,h));Pe[Wz=Xy+=w.D[k];Vh w.X8 Y6!was)fill(Pe+1,Pe+V6+1,0)Zp!was)fill(Pe+V3+2,Pe+N+1,Xy);Vj Xq)Yz=V3+2;k<=N;k++)Pe[k]+=Xq;}s.W4;}Vf Te;Ve jitterR;Ze RNG twist(235893);J6 Lk(Kw,Zh V8&m,Za room,Ul,Zc Wf Y6 Wf==W6)Te=3;Zc Tb=w.Vw(m);oldKey[Wf]={Kk,s.Gi,s.Ei};Z4 no=[]Wl{Yc}Xc v=w.Vm(s,m,Tb,no)Zp v==w.X6)Yc turn(s,w,m,v);room-=v*Zw;Zc cuts[3]={V6,V6+To-Je,To}Xc g=-1;Za low=1e5;Yz:cuts)if(k&&k<N Yb x=Z3[Pj,y=Xv Lc Vl z=B9-.002*((e Jh*Kf)-Ch[x]-L9[y]Zp z<low)g=k,low=z;Vh g>0 Ja=Z3[g-1],v=Z3[g]Xc limit=Y0 Jz[u],stepK)Xc n=Y0 invK,nr[v])Vl Zz=Wf?-Jn:0.,remain=Tn Bp=Wf?-Jn-limitR*H6:0.;Za ceiling=Wf?pruneR*H6:0.;V8 more,C3;Zc arg1=N,arg2=N;Zh Yr branch=Wf&&Te;Za Xw=Zz,K5=0.;Zc Jo=limit+n;Zc trials=Jo?nextK:B3 z0=0,Wp=1;Zc a0=Z3[g-1],b0=Z3[g];Zi Tb=Zl[a0][b0]Uf t=0;t<trials;t+=2 Yb z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;Zc i=g,j=g;if(z<limit)j=Yi[Cy[u*24+z]Vp];Y5 i=Yi[Ts[z-limit]]+1;Zc Jk=Wp Zp++z0==Jo)z0=0,++Wp;if(i==j||i==j+1 Xu a=Y0 i,j),b=Xl i,j)Xc xi=i==g?a0:Up-1],yi=i==g?b0:i==N?N:Up],xj=j==g?a0:j?Z3[j-1]:N,yj=j==g?b0:Z3[j];Zi one=Zl[xi][yj],two=Tb+(i==g?Zl[xj][yj]:Zl[xi][yi]);ll po=Yn[i],pp=Yx[i],O2=Yn[j]-po,P2=Yx[j]-pp;Zc k0=i>j?Xl a+1,b-Jk):C9,a-Jk),k1=i>j?Y0 b-1,a+Jk):Y0 N,b+Jk)Uf X2=0;X2<2;X2 Hy k=X2?k1:k0;if(k==a||k==b)Zf V8 h;Zc L=h.a=Y0 a,k),D=Xl b,k),C=h.b=a+b+k-L-D;h.c=D-Pd(L==V6&&D-1==V3&&C==cuts[1]Tr!w.U4&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8)Xu xk=k?Z3[Pj:N,yk=k<N?Xv:N;Zi A=one+Zl[xj][yk]+Zl[xk][yi],Z=two+Zl[xk][yk
];h.dGi=Zc(A&Xn-Zc(Z&Xn;h.dEi=Zc(A Jh-Zc(Z Jh;h.dC=(Yn[k]-po)*P2-(Yx[k]-pp)*O2;Za rem=room+h.dGi*Kf*Yg-Kp*h.dEi-h.dC*Z2*Xk;Zc d=w.Vw(h)Zp rem+Zw*d<=Bp Xu p=w.Vm(s,h,d,Vo z){Zd rem<=Zw*z+Bp;}Hx p==w.X6||rem<=Zw*p+Bp Ud Kg=room+deltaF(s,h,1,Z2)Vl Kh=Kg-Zw*p;if(Kh<=Bp)Zf array<ll,3>Wg{Kk+h.dC,s.Gi+h.dGi,s.Ei+h.dEi}Xc ix=Wf;Y4 ix<=W6&&oldKey[ix]!=Wg)ix++Zp ix<=W6 Tr Kh>0 Y6!Y1,h))Zf turn(s,w,h,p);Ys}{Z4 weak=Vo x,Zc y Y6 x==N||y==N)Zd 0.;Za q=Ch[x]+L9[y]Lc;Zd q-B9+.002*((e Jh*Kf);}Vl opt=Xl{weak(xi,yj),weak(xj,yk),weak(xk,yi)});Kh+=Y0 ceiling,weightR*opt)Zp Wf&&jitterR)Kh-=jitterR*(twist.Yq()>>48)Zp Kh<=H4 Xu x=Z3[L],y=Z3[D-1]Zp tick-dead[x][y]<Bo)Kh-=caution*H6;if(Kh<=H4||!Y1,h)Tr Kh>Zz Y6 branch)C3=more,Xw=Zz,K5=remain;Zz=Kh;more=h;remain=Kg;arg1=x;arg2=y;}Vj h.a!=more.a||h.b!=more.b||h.c!=more.c){C3=h;Xw=Kh;K5=Kg;}Bp=Xl Bp,H4-ceiling);}}Vh more.b Y6 Lk(s,w,more,remain,Lw,Wf-1))Ys dead[arg1][arg2]=tick;if(C3.b&&Te){--Te;if(Lk(s,w,C3,K5,Lw,Wf-1))Ys}}}V8 inv;inv.a=V6;inv.c=V3;inv.b=cuts[1];inv.dC=-Kj;inv.dGi=-Jb;inv.dEi=-Jd;turn(s,w,inv,-v);Yc}Yt Survival{Zc H5=0,n Z5,X0 Z5;Yu Tc(Yw){++H5 Qe Ja=Xv,v=Ug(k+1)Zp n[u]&&X0[u]==v)n[u]++;Y5 n[u]=1,X0[u]=v;}}Za strength Y2 J8 n[a]&&X0[a]==b?Y0 1.,Za(n[a])/Xl H5,1)):0.;}}U7;Yt Trellis{using U64=Zu;Ze V2 M=3841,H=8192,K=12288,J=4096;Yt Arc{J1 v,Q5;Pc Front{Zc tail,Yq;Za score;Pc Set{U64 Wg;Zc head;ll U8;U64 sig;Pc Map{Set Wr[M+1]Xc Yv=B3 Qp[H]={};X4 Ws[4][J],Yq[4][M+1];Yu Wt){Yv=0;memset(Qp,0,sizeof(Qp));memset(Ws,0,sizeof Ws)Wn slot(U64 x){Zq g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Y4 Qp[g]&&Wr[Qp[g]].Wg!=x)g=(g+1)&(H-1);Zd g Wn Cg(U64 x,U64 sig=0 Yb&i=Qp[slot(x)]Zp!i){i=++Yv;Wr[i]={x,-1,0,sig};Uc<4;b++H9&w=Ws[b][(sig>>(b*12))&(J-1)];Yq[b][i]=w;w=i;}}Zd i;}}tables[2];Front line[2][K];Arc choice Z5[K];X4 p[M]Z5;U64 Wg[512],Qx[M],tag Z5,K6[M]Xc n=B3 Bq=3840;Za Xy=0.283,Yq=Xy;Trellis(){RNG r(93979)Uf z=0;z<512;z++){Wg[z]=(Kb&~511ull)|z;if(z<505)tag[z]=Kb&~(U64(J-1)<<((z&3)*12));}}Yu save(Yw,Za Vc Y6 Vc<Yq||n>=Bq||n>=M-1)Zd;copy_n(Jt,N,p[n++]);Yq+=(.985-Xy)/Bq;}Yu solve(Zk,Za Tf,Zc U9=0,Za Z2=1.){copy_n(Jt,N,p[n])Xc r=n+1-U9;Wa(Qx,r,0);Wa(K6,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->Wt);x->Wr[x->Cg(0)].head=0;u[0]={N,-1,0}Vl Wi=Yg*Kf;Za Zz=Wd;Zc end=-1,idx=-1;Za Wh=0;Z4 w=[&]Y2{Zi h=B8;Zd(h&Xn*Wi-(h Jh*Kp;}Xc by[M]Qe Y6!(k&3)&&Zv>Tf)Xj y->Wt);Xa<r;j Hy v=p[j+U9][k];Qx[j]^=Wg[v];K6[j]^=tag[v];by[j]=y->Cg(Qx[j],K6[j])Wn q=B3 ref=Xv,Q1=k?Z3[Pj:N;Wh+=w(Q1,ref)T1[k]*Ba[ref]*Xk*Z2;Zb h=1;h<=x->Yv;h++){Set&Q4=x->Wr[h]Zp Q4.head<0)Zf Uc<4;b++)Zb t=y->Ws[b][(Q4.sig>>(12*b))&(J-1)];t;t=y->Yq[b][t]){U64 Xq=Q4.Wg^y->Wr[t].Wg;Zc z=Xq&511 Zp(z&3)!=b||z>=N||Xq!=Wg[z]||lo[z]>k||hi[z]<k Ud Kg=-1e30;Zc arg T3 i=Q4.head;i>=0;i=u[i].Yq Qc f=u[i].score+w(u[i].tail,z)Zp f>Kg)Kg=f,arg=i;}Kg-=Q4.U8*Ba[z]*Xk*Z2;Set&to=y->Wr[t];to.U8=Q4.U8+O[z]Zp q>=K)Zf choice[k][q]={(J1)z,(J1)arg};v[q]={z,to.head,Kg};to.head=q;if(t==by[r-1]Yb X0=k+1<N?Z3[Wz:N;Za f=Kg-Wh+w(z,X0)-w(ref,X0)Zp f>Zz)Zz=f,end=k,idx=q;}++q;}Vh!q)Xj Qh(Ka;Qh(x,y);Vh end<0)Zd;Z4 Ci=Z3;Yz=end;k>=0;k--H9 a=choice[k][idx];idx=a.Q5;Ci[k]=a.v;Vh X3(Ci)&&scoreF(Ci)>s.F()+Wd Y6 fullCost(Ci)<=B)s.Wt Ci),Yj Vj Z2<2.5&&Zv<Tf)solve(s,Tf,U9,Z2==1.?1.5:2.5);}}};Ze Trellis net;Yt Flow{Zu known Z5[8]={};X4 Q5 Z5={},Lh Z5={}Xc periods=Tn turn=1.,nov=1.,response=1.,switched=-1.;Yu observe(Yw,Za Xf Yb dif=0,Cg=0,dist=0 Qe Ja=Xv,v=k==H0?N:Z3[Wz;Zu&Qp=known[u][v/64],h=Qa(v&63)
;dif+=v!=Q5[u];Cg+=!(Qp&h);Qp|=h;dist+=Y0 12,abs(Lh[u]-k));Lh[u]=k;Q5[u]=v;Vh++periods==1)Zd;Za z=dif+.03*N;turn+=.2*Ck(dif)/N-turn);nov+=.2*(Cg/z-nov)Vl movement=Vx dist/(9.*z)-(1.23-.46*Xf),-.55,.55);response=exp(0.5625*movement)Vl detect=nov;if(switched<0&&Xf<K4&&Xf>=.18&&detect<0.07){switched=Xf;K4=Xf;}}}Ky;Yt Pivot{Zc mode=1,extent=12,outer=5;Zc every=2048,C1=5;Za heat=.35,Xy=.28;Yt Option{ll Y8;Za Wg;Zc cut,Kh,risk,Xq;Pc List{Option a[16]Xc n,edge;Yu put(Option q Yb j=n++;Y4 j&&a[j-1].Wg<q.Wg)a[j]=a[j-1],--j;a[j]=q;}Pc Pick{V8 m;Zc mid=0,Xq=Tn Xp=0,Wg=0;};Ve jitter(Za amp,Zq C0,Zc u,W2 amp*Bn[((C0^Zq(u*509+v))*0x9e3779b9u)Hz];}Yr choose(Yw,Zh Zn&w,Zc h,Ul,Za Jm,Za scatter,Zq C0,Pick&Ci){List X1[41],Xh[41]Xc sizes[2]={};Vi Wi=Yg*Kf;Zh Yr clean=Bc+s.G>=1.;V9 f=Z3[h-1],t=Z3[h];Zq Bi=Zl[f][t]Uf X2=0;X2<2;X2 Hy n=X2?N-h:h;Z4 groups=X2?Xh:X1;Zb Q6=0;Q6<=Y0 n-1,extent);Q6 Hy i=X2?h+Q6:h-Q6;Zc u=X2?Up]:Up-1]Zp Wx(u,h-1+X2)>8||(!Q6&&mode==2))Zf Z4&q=groups[sizes[X2]];q.n=0;q.edge=u Zp!Q6)q.put({0,0,h,0,0,0});Y5 Zb Wp=1;Wp<=Y0 n-Q6,outer);Wp Hy c=X2?i+Wp:i-Wp;V8 m;V6=X2?h:c;Je=i;V3=(X2?c:h)-1 Zp!Y1,m))Xj Zc Xq=w.Vm(s,m,w.Vw(m),[]Wl{Yc}Hx Xq==w.X6 Xu p=c?Z3[c-1]:N,d=c<N?Z3[c]:N;Zq Tb=Zl[p][d]+Zl[Up-1]][Up]];Zq Li=X2?Zl[p][t]+Zl[Up-1]][d]:Zl[p][Up]]+Zl[f][d]Xc g=Zc(Li&Xn-Zc(Tb&Xn,r=Zc(Li Jh-Zc(Tb Jh;ll money=(Yn[To]T1 H2*(Yx[i]By[V6])-(Yx[To]By H2*(Yn[i]T1[V6]);q.put({money,g*Wi-r*Kp-money*Z2*Xk-Xq*Zw,c,g,r,Xq});Vh q.n)++sizes[X2];}}Xb<sizes[0];a++)Uc<sizes[1];b++H9&x=X1[a];Z4&y=Xh[b]Xc u=x.edge,v=y.edge Zp(u==f&&v==t)||(mode==3&&u!=f&&v!=t))Zf Zq e=Zl[Wc Xc g=Zc(e&Xn-Zc(Bi&Xn,r=Zc(e Jh-Zc(Bi Jh Vl C4=g*Wi-r*Kp+Jm;Za noise=jitter(scatter,C0,Ka Vl Qw-1.e-12;Ya<x.n;i++H9&l=x.a[i]Zp clean&&l.Wg+y.a[0].Wg<cutoff)Xj Xa<y.n;j++H9&z=y.a[j]Zp clean&&l.Wg+z.Wg<cutoff)Xj V8 m;V6=l.cut;V3=z.cut-1;Je=Kl+1;m.j=Vz;Jb=g+l.Kh+z.Kh;Jd=r+l.risk+z.risk;Kj=l.Y8+z.Y8;Zc Xq=l.Xq+z.Xq;Za d=Ub,1,Z2)-Zw*Xq;if(d+Jm<=0 Ud X8=d+Jm+noise;if(X8>Ci.Wg)Ci={m,h,Xq,d,X8},Qw-1.e-12;}}}Zd Ci.mid!=0;Cj apply(Kw,Zh Pick&Ci H9&m=Ci.m;Zc h=Ci.mid;Z4 b=Lv Zp Je<h)rotate(b+V6,b+Je,b+h)Zp m.j>h)rotate(b+h,b+m.j,b+To);T6 s.W4;w.Tc(s,m,Ci.Xq);}Yr drive(Kw,RNG&r,Za Uv,Ul Yb h=1+Uy(H0)Zp Wq&&Uy(8)<C1)h=Y0 H0,Yi[T4]+1);Pick a;Zq C0=Kb Zp!choose(s,w,h,Lw,coins[C0&4095]/Uv,heat/Uv,C0,a))Yc apply(s,w,a)Zp!w.X8)Yj Ys}};Yd refreshValues(Yw){Xb<N;++a){B6=-1e9;Zb c:X5[a])B6=Xl B6,sv(a,c)*Yg Ur(a,c)-Ta*L9[c]);}Cj mirror(Kw,Zq Zs){Bd=!Bd;Qh(O,Ba);Qh(Qf,Bb);Qh(L3,L4);Td(topo.Ym,topo.Qk);Vy Yb l=lo[i];lo[i]=H0-hi[i];hi[i]=H0-l;Cb};Qh(Ch[i],L9 H2;xc[i]=0;Xa<i;j++){Qh(SR[i*N+j],SR[j*N+i]);Qh(Lj[W3,Lj[j]H2;Qh(tax[W3,tax[j]H2;Qh(Xd[W3,Xd[j]H2;Qh(dead[W3,dead[j]H2;}}Zb t=0;t<Ql;t Hy a Z5;Wa(a,N,-1);Yf Yb Qu[t]Zp v>=0)a[v]=u;}Ye Y3.Yq[u][t]=a[u];}Y3.B4;Z4 flip=[&](Zo&x){Td(x.p.Ym,x.p.Qk);x.W5(0,H0);};Qh(V1,Ui)Zp U7.H5){Survival tmp{};tmp.H5=U7.H5;Wa(tmp.X0,N,-1)Kx Yb b=U7.X0[a]Zp b>=0)tmp.X0[b]=a,tmp.n[b]=U7.n[a];}U7=tmp;Vh Ky.periods Yb Tb Z5;Wa(Tb,N,N)Kx){Tb[Ky.Q5[a]]=a;Ky.Lh[a]=H0-Ky.Lh[a];}copy_n(Tb,N,Ky.Q5)Kx){Ky.known[a][N/64]&=~(Qa(N%64));Uc<a;b++H9&x=Ky.known[a][b/64];Z4&y=Ky.known[b][a/64]Zp((x>>(b%64))^(y>>(a%64)))&1)x^=Qa(b%64),y^=Qa(a%64);}}}flip(s);flip(K3);w.Wt s)Qe)Pe[Wz=Pe[k]+w.D[k];Ya<Hi;i++)Td(net.p[i],net.p[i]+N)Xc lower Z5,upper Z5;Yf Yb a=J9,b=Qi Uf v:Qf[u])a=Xl a,Vz+1);Vk[u])b=Y0 b,Vz-1);lower[u]=a;upper[u]=b;}Vi local=.47,dis=.65,Y8=.72;Ye V7(Xd[Wc>-100. Yb i=Kl,j=Vz;Z4 penalty=Vo a,C8,
Zc d Yb Qo=k-(d<k)Vl charge=Za((Yn[k]T1[d])*Ba[a]-(Yx[k]By[d])*O[a])*Xk;Zc Jk=C9,Xl lower[a]-Qo,Qo-upper[a]));Zd Y8*Vx charge,-.4*H6,2.*H6)+dis*H6*Y0 1.,.24*Jk);}Vl fee=Y0 penalty(u,j,i),penalty(v,T2,j));Xd[Wc=sv(Ka*Yg-Kv(Ka-.075*Tp-local*(fee+H6*.55*abs(i-j)/N);}Ji;Jv;}Ze V2 archEvery=32,archLen=5;Ze constexpr Za archStart=.29,archHeat=1.3;J6 arch(Kw,RNG&r,Za Uv,Ul Ja=Uy(N)Zp Wq&&Uy(3)Ln)u=T4 Xc v=Lx[Uy(32)]Vp;if(Uy(3)Ln&&nr[u]){v=u;u=Ts[Uy(Y0 nr[v],5))]Wn b=Kl+1,c=Vz Zp b+2>c)Lq l=Y0 b,1+Uy(archLen)),q=Y0 N-c,1+Uy(archLen)Hx Uy(2))l=Ui[u]Zp Uy(2))q=V1[v]Xc a=b-l,d=c+q;if(a<0||d>N)Lq lo0=Xl{b+1,J9-4,V4-5}),hi0=Y0{c-1,Qi+6,Vu+5}Hx hi0<lo0)Yc ll L=Um,R=Yn[d]T1[c],P=Us,Q=Yx[d]By[c]Xc V5[d-1],i=a?Z3[a-1]:N,j=d==N?N:Z3[d],f=Z3[b],t=Z3[c-1];Zq Cg=Zl[i][f]+Zl[t][j]+Zl[Wc;Zq sub=Zl[i][x]+Zl[u][f]+Zl[t][v]+Zl[y][j]Vl temp=archHeat/Uv;Za Zz=0;Pivot::Pick Ci;Zb h=lo0;h<=hi0;h Hy k=Z3[h-1],z=Z3[h];Zq A=Cg+Zl[k][x]+Zl[y][z],B0=sub+Zl[k][z];V8 m;Tt=b;m.j=c;V3=d-1;Jb=Zc(A&Xn-Zc(B0&Xn;Jd=Zc(A Jh-Zc(B0 Jh;Kj=(Yn[h]T1[b])*P-(Yx[h]By[b])*L+(Yx[c]By[h])*R-(Yn[c]T1[h])*Q;Za K5=coins[Kb&4095]*temp;Za raw=Jb*Yg*Kf-Jd*2.e-6-Kj*Z2*Xk+K5;if(raw+Zw*w.Vw(m)<=Zz)Zf V8 p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;Z4 no=[]Wl{Yc}Xc X1=w.Vm(s,p,w.Vw(p),no)Zp X1==w.X6 Xu Xh=w.Vm(s,p2,w.Vw(p2),no)Zp Xh==w.X6 Ud Xq=Ub,1,Z2)+K5-Zw*(X1+Xh)Zp Xq<=Zz||!Y1,p)||!Y1,p2))Zf Zz=Xq;Ci={m,h,X1+Xh,Xq,Xq};Vh!Ci.mid)Yc Pivot::apply(s,w,Ci)Zp!w.X8)Yj Ys}Yt Drift{J1 lag[32]Z5;Zc at=Tn ema=-1;Za observe(Yw,Zc n,Za goal,Zc Ko,Za Tg,Za Q0 Yb different=0,index=at++%n;Vy Ja=Up],v=Ug(T2);different+=lag[index][u]!=v;lag[index][u]=v;Vh at<=n)Zd 1.;Za Br=(different+.05*N)/(Ko+.05*N)Vl ref=(N*(1.-exp(-Tg*8192*n*.46/N))+.05*N)/(goal+.05*N)Vl rel=Vx Br/ref,.35,2.5)Zp ema<0)ema=rel;ema+=.17*(rel-ema);Zd pow(ema,Q0);}}drift;Yd anneal(Zk,X7,Lp,Za heat=Ut,Za mu0=Ce Y6 heat>.5&&N>=50)K2(Qm+s.G));Vi curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;V9 mode=1,Yy=4,C1=6;Vi factor=2.09;Za Ll=Kk*Xk,Lm=0;scan=2;term=.6;Za qq=1./L7;Jl=29000/(qq*100+.002);U1){xc[i]=0;Xa<N;++j)Lj[W3=Zc(Jl*(qq*sv(i,j)-Kv(i,j)));}Jl*=Xk;Vi live=0.874,kept=1.4,rho=.27,K0=.05;Za ema=-1;Zc hist Z5;Vy)hist[Up]]=Ug(T2);V9 chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Za&d:Bn Qc u=(Zt(1048576)+.5)/1048576.;d=-log(-log(u));}weightR=.9;limitR=.5;pruneR=.7;H6=Un;layers=7;recovery=2.18;nextK=30;stepK=5;K4=.34;Vi grantW=0.76,gateW=1,radiusW=1.5;V9 freq=8;caution=.6;Bo=17;Vi lose=2.52;invK=stepK;if(invK&&N>=50)Uq Vl Xf=0;Vi ramp=lose*1.875,pivot=.018;V9 liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Ya<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP=5;conf=1.5;Q1=.06;rent=.05;Zh Yr adapt=N>=20,Xr=heat>0.5;if(Xr){Ql=Y3.slot=0;Wa(V1,N,1);Wa(Ui,N,1);}Za Vb=0.001+38.0*Y0 0.01,Yg)Vl T0=adapt?Vb*(Xr?0.38:0.135):heat*C2(s,Va,1)Vl Tend=adapt?Vb*0.055:T0*1e-4;Za Uv=Ut/T0,adj=Ce;long X0=Tn Xy=Zv,invDur=Ut/Xl 1e-9,Z1-Xy);Yj long Uw=0,Vd=0;Zn Hw;Zo peak;Za K7=-Z8;Zc arcs=0 Zj Zh Z4&Qp:Bb)arcs+=Zc(Qp Yl);Zh Zq Zs=N<50?0u:(4*arcs<N?6:13);V9 fq=15-mode;if(Zs)initQ(Zs);Yr H7=Hj&&Kk<=B;if(H7){Wa(Hw.U5,N,4);Hw.Wt s);Hw.U4=He Ye if(J9||Qi!=H0)Hw.U4=Zr}Za control=Ut;Zc Wj=0;Vi extra=(Hj)?initialExtraPrice(s):Ce;Za Zw=Ce,Z2=Ut;Z4 Th=[&](){H7=false Zp!Wy)Zd;Z4 p=Qy(Z3)Zp X3(p)&&Uu<=B)s.Wt p);Y5 s=K3;Wy=0;Yj}Vl Jp=.625;Za Ti=.45;Za wave=.34,wake=B3 pairA Z5,pairB Z5,paid Z5,np=0;Z4 clearWave=[&](Y6!Q3)Zd;Ya<np;i Hy a=pairA[i
],b=pairB[i];SR[a*N+b]-=Zq(paid H2<<17;B8-=Zq(paid H2<<19;}Q3=Zr np=0;L2.syncGE(Hx!Wy)Yj};constexpr Za sens=.92,goalTune=1.1,startLag=.28;V2 tau=15;Ze Pivot dual;RNG pivotRng(Va.s^0xabb195c18ULL)Zj;;Vd++Y6(Vd&255)Ln Qc t=Zv;tick=1+Bo+Zc(Vd>>10)L1*invDur;Xf=Vc;if(Q3&&(Vc>=wake||Vc>=Ti||Vc>=Jp||Vc>=.965))clearWave(Hx H7&&!Q3&&Vc>=wave&&Vc<.925&&Vc+.01<Ti&&Vc+.009<Jp){wave=Vc+.036;wake=Vc+.007;Zc amount=Vx Zc(1.8e6/Uv),60,520);Yz=1;k<N;k Hy a=Z3[Pj,b=Xv Zp Bk[a]<8||pivotRng.Z0(10)Ud Cx=Ch[a]+L9[b]-B7+Kv(W0 Zp Cx<-.55*H6)Zf pairA[np]=a;pairB[np]=b;paid[np++]=amount;SR[a*N+b]+=Zq(amount)<<17;B8+=Zq(amount)<<19;}Q3=He L2.H1;Vh H7&&Vc>=Ti&&Vc<.956&&!(Vd&16383)){Ti+=.25;mirror(s,Hw,Zs);K7=-1e20;Z4 invert=[](Z4 Qp Yb Q5 Z5;Wa(Q5,N,-1);Vy)if(Qp[i]>=0)Q5[Qp[i]]=i;copy_n(Q5,N,Qp);};invert(hist);Yk<Y0 tau,drift.at);k++)invert(drift.lag[k]);Vh H7&&Vc>=archStart&&!(Vd&(archEvery-1)))Xa<Xl 1,256/archEvery);j++)Uw+=arch(s,Hw,Va,Uv,Lw)Zp H7&&dual.mode&&Vc>=dual.Xy&&Vc<.982&&!(Vd&(dual.every-1))&&dual.drive(s,Hw,pivotRng,Uv,Lw))++Uw;if(Hj&&Vc>=.08+U7.H5*.15)U7.Tc(s)Zp Hj&&!(Vd&16383))Ky.observe(s,Vc)Zp Hj Y6!Hi&&Vc>=net.Yq){K2(Yg);Ji;}net.save(s,Vc);Vh Hj&&Vc>=Jp&&Vc<.975&&!U0){Jp+=.085;Zo b=K3;Za f=U3;net.solve(b,Z1,C9,Hi-960)Hx U3>f+Wd&&U3-s.F()+Zw*Wy>(Z2-1)*(K3.Y8-Kk)*Xk){s=K3;if(H7){Wy=0;Hw.Wt s);}}Vh N>=20&&(Vd&16383)Ln Y6!Vd||(Vd&Vg==0)Jv;Vh Zs Y6 Cn)updateCoalitions(s,Va)Zp Xr&&(Vd&4095)Ln Qc f=s.F(Hx f>K7){peak=s;K7=f;Vh(Vd&Vg==0){Y3.save(peak);K7=-Z8;}Vh(Vd&511)Ln Ja=Jc Vd>>8)%N);rerank(s,u);rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,Zs);fillQ((u+1)%N,Zs);Vh Xr Qc c=Kk*Xk;Ll=Y0 Ll,c);Lm+=.012*((c-Ll)-Lm)Vl x=Vx Lm/(Vb*N+.00001),.0,.3)Vl q=.55;Za aim=Vx q*(.34+5*x),.12,1.3);Z2=1.+aim*extra*Xl 0.,1.-Vc/.72);}Vj mu0>Ce)Z2=Ut+mu0*Xl Ce,Ut-1.2*Vc);Vh H7 Qc u=Vc/stopsoft;if(u>=Ut)Th();Y5{if(Vd&&!Wy)++Wj;if(Vd&&Cn){control=Vx control*exp(.10*(CH*.18-Wj/32.0)),.04,4.0);Wj=0 Zp!Hw.U4&&(Vd Vp)Ln)Hw.adjust(s);}Zw=Vb*.075*.25*control*pow(2.0/.075,u*u);}Vh adapt&&Vd&&Cn Qc rate=(Uw-X0)/8192.0;Za decay=Zs&&Xr?fade:0.01;Za Tg=factor*(Zs?1.2:Ut)*(Xr?0.019:0.003)*pow(decay,Vc*(1+curve*(1-Vc))*cooldown)Xc changes=0;Vy Yb&h=hist[Up]],v=Ug(T2);changes+=h!=v;h=v;}Za goal=N*(1-exp(-kept*Tg*8192/N))Vl Br=changes/(goal+.02)Zp Hj){Br*=Ky.response;if(Vc>=startLag)Br*=goalTune*drift.observe(s,tau,goal,changes,Tg,sens);Vh ema<0)ema=Br;ema+=(Br-ema)*rho;Za step=Vx-K0*log(.025+live*ema+(1-live)*rate/(Tg+1e-6)),-.06,.06);adj=Vx adj+step,-1.8,Ut);X0=Uw;}Uv=Ut/(T0*pow(Tend/T0,Vc)*exp(adj));}Jn=recovery/Uv;if(Xf>=K4){Yr Bs=Xf>.57;layers=Bs?16:8;Jn*=Bs?1.6:1.12;jitterR=.14*H6/65536;}V8 m;Za Wh=-Pd(Zs&&Vd%GRate==0 Y6!heatBath(Ju,Uv,Z2,H7?Zw:0,Wh))Zf}Vj Zs&&(Va.s>>60)<(Zq)mode Y6!((Va.s&7)?braid(Ju,Yy,C1):four(Ju,Yy,C1)))Zf}Vj Zs&&Jc Va.s>>60))<mode+fq Y6 Wl(Va.s>>48&15)<chance Y6!fan(Ju,Uv,Lw*Y0 10,Wy),Wh))Zf}Vj!quick(Ju))Zf}Vj!propose(Ju,Zs)Ud d=Ub,1,Z2)Zp H7 Yb Tb=Hw.Vw(m)Vl Jm=Hv;Z4 rescue=[&]Ck bump Y6 Xx||Xf<pivot)Zd;Za grant=Jm*(lose+Xf*Xf*ramp)Zp Xf>=K4+.01&&d+grant<=bump&&Jc Va.s>>34)&15)<freq Y6 d+grant+radiusW*H6<=bump)Zd;Z4 Cx=[&]Y2{if(a<0||b>=N)Zd 0.;Zc V5[b]Lc;Zd Ch[x]+L9[y]-B9+(e Jh*Kp;}Vl opt=Xl{Cx(V6-1,Je),Cx(V3,V6),Cx(Je-1,To)});grant=gateW*grant+grantW*opt;Vh d+grant>bump&&Y1,m)){W6=Xf>=K4?layers:Pb(Lk(s,Hw,m,d+Jm,Lw,W6)){++Uw Zp!Wy)Yj}}}Zp d+Jm+Zw*Tb<=0){rescue(0);Zf}Z4 U6=Vo x){Zd d+Jm<=Zw*x;}Xc Xq=Hw.Vm(s,m,Tb,U6)Zp Xq==Zn::X6||U6(Xq)Y6!Xx&&Xf>=pivot
Yb z0=Z3[V6],z1=Z3[Je]Xc pay=Hw.U4?0:Hw.Xd[V6]*Hw.Xe(z0,V6+To-Je)+Hw.Xd[Je]*Hw.Xe(z1,V6);rescue(Zw*(pay-Tb));}Zf Vh!(Xx==2?fourPrec(W1:Xx?K1(W1:Y1,m))Y6!Xx&&Zc(Va.s>>50&15)<liftR&&lift(s,m,Hw,Jm,Lw,Va)){Uw++Zp!Wy)Yj}Zf Vh!Xx)turn(s,Hw,m,Xq);Y5{Vq;Hw.Tc(s,m,Xq);}}Y5{if(d<0&&d+(Hv)<=0 Tr!Q2(W1)Zf Vq;}Uw++Zp!Wy&&(d>0||H7||Z2!=Ut)&&Kk<=B)Yj}clearWave();Th();Yj Wq=0;}Ze uint16_t J2 Bz;Vf Vn=0;Yd buildNetEdges(Y6!Hi){Vn=0;Zd;}U1)memset(J2[i],0,sizeof(uint16_t)*N)Uf r=0;r<Hi;++r){Zh X4*Qp=net.p[r];Yk+1<Hl)J2[Qp[k]][Qp[Wz]++;}Vn=Hi;}Lo J3 Y2{if(a<0||b<0||a>=N||b>=N||!Vn)Zd Ce;Zd Y0 Ut,Za(J2[a][b])/Vn);}Yt Band{using U64=Zu;Yt Ki{U64 a,b;Ki operator&(Ki x)J8{a&x.a,b&x.b};}Ki operator|(Ki x)J8{a|x.a,b|x.b};}Yu mark(C8){(k<64?a:b)|=Qa(k&63);}Yu del(C8){(k<64?a:b)&=~(Qa(k&63))Wn Ws()J8 a?Xo(a):64+Xo(b)Wn pop(Y6 a Yb i=Xo(a);a&=a-1;Zd i Wn i=Xo(b)+64;b&=b-1;Zd i;}Yr has(C8)J8((k<64?a:b)>>(k&63))&1 Wn Yv()J8 Bt(a)+Bt(b);}operator Yr()J8 a||b;}};Ze Ki Y7(Zc i){Zd{i<64?(Qa i)-1:Hf,i<=64?0ULL:(Qa(i-64))-1};}Ze V2 M=128,H=1<<16,W=1024,K=24;Yt Job{Zc at,to,early,Bs,Q4,X0,Wp,Z1;ll o,p;Ki Qf,pref;Pc Line{Ki rem,due;Zc tm,X0;Zq hash;Za Xp;Pc Ed{Za raw,f;Zq code;Zc src;J1 J4;Pc Back{J1 father,J4;}Xc Yy=244,degree=15,Jo=112,cap=6;Za W7=1.;Za fee=0.188,noise=.044,alpha0=.24,disp=.12;Zc cutbin[W*(K+8)]Vl margin=.11,bins=126;Za noise0[4096]Vl wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Z5={}Xc tries=5,land=2;Za breadth=1.04,capRange=.6,wide=1.4;Ho>select(B5 Yb n=Y0{N,126,Jo/2+Zt(Jo)}Hx Qd>=chance Yb Xy=Zt(N-n+1)Zp Zt(5)Ln)Xy=Zt(2)?0:N-n;Wa(brk,N,1);Zd{Xy,Xy+n}Wn Yv=Y0 land,(n+10)/11)Vl K8=Un,cash Z5,Kg Z5;Zc Kq Z5,C4[2]Xc X1=N,Xh T3 i=1;i<N;i Hy a=Up-1],b=Up]Vl ev=B7-Kv(W0;cash[i]=(ev-grip*(Ch[a]+L9[b]))/K8+mix*(Vn?J3(W0:U7.strength(W0);Kq[i-1]=i;}cash[0]=.5;Za g=1.e6;Zc Ws=Zt(N),Xw=Zt(N)Uf r=0;r<tries;r Hy i=1+Zt(H0),a=Up-1]Xc num=Y0 Jz[a],14)Zp!num Xu u=X5[a][Zt(num)]Xc j=Kl Zp!j||abs(j-i)<n/6||abs(j-i)>capRange*N Ud b=cash[i]+cash[j]+(Ch[a]+L9[u]-sv(a,u)*Yg+Kv(a,u))/K8;if(b<g)Ws=i,Xw=j,g=b;}C4[0]=Ws;C4[1]=Xw;Za fuzz=wobble*(.5+Qd)Vl w=wide*Y0 N,Xl n,Zc(n*(1+Qd))))Uf i=1;i<N;++i Yb d=N;Xa<Yv;j++)d=Y0 d,abs(i-C4[j]))Vl z=(d*Yv-.42*n)/w;Za near=z;Kg[i]=near+breadth*cash[i]-fuzz*Bn[X9 Vp];brk[i-1]=0;}J0(Kq,Kq+n-1,Kq+H0,[&]Y2{Zd Kg[a]<Kg[b];});Yk<n-1;k Hy i=Kq[k];X1=Y0 i,X1);Xh=Xl i,Xh);brk[i-1]=1;}X1=C9,X1-1);Xh=Y0 N,Xh+1)Zp X1<n/6)X1=Pb(N-Xh<n/6)Xh=N;Zd{X1,Xh}Wn K9=0,tab[H]={},loc[H],own Z5,Q7[M],Uj;Zq Wg[M]Vl Xp[M][M],share[M],Q1[M],Wi,K8;ll po[M],pp[M]Xc pi[M];Job J4[M];Ed Cz[W*(K+8)];Line Xz[W],after[W];Back route[M][W];Band(){RNG gen(212733)Zj Z4&x:Wg)x=gen.Yq();}Za w Y2 Zh{Zi e=B8;Zd(e&Xn*Wi-(e Jh*Kp;}Yu prepare(B5,Zc l,Zc r,Yr Tz){K8=Un;Wi=Yg*Kf;Zc m=0;Wa(own,N,-1)Uf i=l;i<r;Yb j=T2;Y4 j<r&&!brk[j-1])++j;Job&z=J4[m++];z.at=i;z.to=j;i=j;}Uj=m;if(Tz)Td(J4,J4+m);po[0]=pp[0]=pi[0]=0;Ya<m;i++H9&z=J4[i]Xc a=z.at,b=z.to;Zc low=0,K7=N;Wm Ja=Xv;own[u]=i;low=Xl low,J9-k+a);K7=Y0 K7,Qi-k+a);}z.Wp=b-a;z.early=Tz?r-K7-z.Wp:low-l;z.Bs=Tz?r-low-z.Wp:K7-l;z.o=Um;z.p=Us Zp Tz)Qh(z.o,z.p);z.Q4=Z3[Tz?b-1:a];z.X0=Z3[Tz?a:b-1];po[T2]=po[i]+z.o;pp[T2]=pp[i]+z.p;pi[T2]=pi[i]+z.Wp;Q7[i]=i;}sort(Q7,Q7+m,Ly){Zd J4[i].Bs<J4[j].Bs;});Ya<m;i++)J4[Q7[i]].Z1=i;Zc Vw=l?Z3[l-1]:N,Yq=r<N?Z3[r]:N;J4[m].X0=Tz?Yq:Vw;J4[m].Q4=Tz?Vw:Yq;Z4 arc=[&]Y2{Zd Tz?w(b,a):w(W0;};Xb<=m;a++Ja=J4[a].X0,b=a==m?0:a+1,v=J4[b].Q4;Za z=arc(Ka;Q1[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(Tz?L9[u]-Ch[v]:Ch[u]
-L9[v]))+alpha0*(Tz?L9[u]:Ch[u]));}Ya<=m;i++){Job&d=J4[i];d.pref={};d.Qf={}Zp i<m)Yz=d.at;k<d.to;k Hy v=Xv;Zb a:(Tz?Bb[v]:Qf[v])H8 own[a]>=0&&own[a]!=i)d.Qf.mark(own[a]);}Za Qg[K]Xc nn=0,ind[K]Xc k=i==m?0:T2;Xa<=m;j++Qc Vm=arc(d.X0,J4[j].Q4)-Q1[j]+share[j?j-1:m]-share[i];Xp[W3=Vm/K8;if(Vn&&j!=m&&j!=i&&j!=k Qc ns=Tz?J3(J4[j].Q4,d.X0):J3(d.X0,J4[j].Q4)Zp ns>0.01)Vm+=0.12*K8*ns;Vh j==m||j==i||j==k Ud z=Vm-disp*K8*(.014*abs(pi[k]-pi[j])+.2*Y0 4,Xl{0,J4[j].early-pi[k],pi[k]-J4[j].Bs}))Hx nn==degree&&Qg[nn-1]>=z Xu t=Y0 nn,degree-1);Y4 t&&Qg[Pk<z)Qg[t]=Qg[Pk,ind[t]=ind[Pk,--t;Qg[t]=z;ind[t]=j;nn=Y0 nn+1,degree);}Xa<nn;j++)d.pref.mark(ind[j]);}}Yu scan(Zk,X7,Zc l,Zc r,Yr Tz,Za Tf){prepare(s,Va,l,r,Tz)Xc m=Uj;Line*x=Xz,*y=after;x[0]={Y7(m),Y7(m),0,m,0,0}Xc n=1,Zz=-1,ix=Tn K7=1.e-12,low=-1.;Zc owner=0,id0=-1;Za ev=fee*K8*(.4+1.2*Qd),eta=noise*K8*1.7*Qd Vl inv=W7*Xk/K8;ev/=K8;eta/=K8;Ya<4096;i++)noise0[i]=eta*Bn[X9 Vp];Yk<m&&n;k++Y6!(k&3)&&Zv>Tf)Xj Zc num=0;K9++Xc C5[256]={}Vl floor=low-margin;Ki suffix={~Y7(k+1).a&Y7(m).a,~Y7(k+1).b&Y7(m).b};Xa<n;j++H9&t=x[j];Ki a=t.rem;Zc w=Q7[t.due.Ws()],expires=J4[w].Bs,at=t.tm;if(expires<at Xu v=t.X0;Ki heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Xc gaps=heads.Yv();Ki Kr=(heads|J4[v].pref)&a;Zc Bi=heads.Ws(Hx Bi+1<m&&a.has(Bi+1))Kr.mark(Bi+1)Zp expires==at)Kr={},Kr.mark(w);Y4 Kr Yb i=Kr.pop();Z4&z=J4[i]Zp z.early>at||z.Bs<at||(i!=w&&expires<at+z.Wp)||(z.Qf&a)Xu g=gaps+Zc(i&&a.has(i-1))+Zc(a.has(T2))-Pd(g>cap)Zf ll C=Pb(i!=Bi){Ki b=a&Y7(i);Y4 b Ja=b.Ws()Xc e;if(u<64){U64 Qx=(~b.a)&(Hf<<u)Zp Qx){e=Xo(Qx);b.a&=(Hf<<e)Lt{e=64;b.a=0;}}Y5{U64 Qx=(~b.b)&(Hf<<(u-64));e=64+Xo(Qx);b.b&=(Hf<<(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Za d=t.Xp+Xp[v][i]-C*inv;Ki tail=a;tail.del(i)Zp tail.a==suffix.a&&tail.b==suffix.b Qc Y8=d+Xp[i][Wz Zp Y8>K7)K7=Y8,Zz=k,owner=j,id0=i;}Zq h=t.hash^Wg[i]Xc b=(h+Wg[i]*13585u)Hz;Za fit=d-ev*g+noise0[X9&4095]Zp fit<floor&&n>Yy/2&&h!=0 Xu e;if(tab[b]==K9&&Cz[loc[b]].code==h&&Cz[loc[b]].J4==i){e=loc[b]Zp d<=Cz[e].raw)Zf C5[cutbin[e]]--Lt tab[b]=K9,loc[b]=e=num++Xc bin=84+Zc(Vx(fit-low)*bins,-84.,171.));C5[bin]++;cutbin[e]=bin;Cz[e]={d,fit,h,j,(J1)i};}}Zc cap=Yy,Ha=255;Y4 Ha>0&&cap>C5[Ha])cap-=C5[Ha--]Zp num>=Yy)low+=(Ha-84)/bins;Y5 low=Xl-2.5,low-.2);n=0;Xb<num&&n<Yy;a Hy b=cutbin[a]Zp b<Ha||(b==Ha&&--cap<0)Xu j=n++;Z4&c=Cz[a]Xc i=c.J4;Z4&z=J4[i];Z4&t=y[j];t=x[c.src];route[k][j]={(J1)c.src,(J1)i};t.Xp=c.raw;t.rem.del(i);t.due.del(z.Z1);t.tm+=z.Wp;t.X0=i;t.hash=c.code;}Qh(x,y);Vh Zz>=0 Yb ids[M];ids[Zz]=id0;ix=owner;Yz=Zz-1;k>=0;k--H9 z=route[k][ix];ids[k]=z.J4;ix=z.father;}Z4 p=Z3;Zc a=Tz?r-pi[Zz+1]:l;Yk<=Zz;k++H9&z=J4[ids[Tz?Zz-k:k]]Uf j=z.at;j<z.to;j++)p[a++]=Z3[j];Vh!X3(p))Zd;if(Uu>B)W7=Y0 32.,W7*1.35);Y5{W7=Xl 1.,W7*.91)Zp scoreF(p)>s.F()+1.e-12)s.Wt p),Yj}}}Yu apply(Zk,X7,Za Tf){Y4 Zv<Tf H9[l,r]=select(s,Va)Xc a=r-l;scan(s,Va,l,l+a,Zt(2),Tf);}}};Yd polish(Zk,Lp){Z7>firstSucc(N),lastPred(N);Yr Hb=He Y4 Hb&&Zv<Z1){Hb=Zr Xb<N&&Zv<Z1;a++)Zb Wp=1;Wp<=4;Wp++)Zb dir=0;dir<2;dir++)Zb d=1;d<N;d++){V8 m;Xx=Pb(dir==0){Tt=a+Wp;V3=Je+d-1 Lt{Je=a;V3=a+Wp-1;V6=a-d;Vh V6<0||V3>=N||Je>V3)Xj Wo Zp Ub,1)>Wd&&Q2(W1){Vq;Hb=He}Vh Pf)Xj U1 Yb fs=N,lp=-1;Vk[Up]])fs=Y0 fs,Vz)Uf u:Qf[Up]])lp=Xl lp,Kl);firstSucc[i]=fs;lastPred[i]=lp;}Xb+2<N&&Zv<Z1;++a Yb x=Z3[a],cMax=Y0{H0,hi[x],firstSucc[a]-1})Uf c=a+2;c<=cMax;++c Yb y=Z3[c]Zp lo[y]>a||lastPred[c]>=a)Zf V8 m{};Xx=1;Tt=-1;V3=c;deltaSwap(W1 Zp Ub,1)>Wd&&L8(W1
){Vq;Hb=He Xj}}}}Yj}Yd Qj(Zo&W8,Qs&We){Zo W9;W9.Wt We);Yr improves=W8.Y8>B?W9.Y8<W8.Y8:W9.Y8<=B&&W9.F()>W8.F()+Wd;if(improves&&X3(We)){W8=Ls(W9);Yp(W8);}Cj mergeChains(Zk,X7,Zc X1,Zc Xh,Za Hc){Yt Chain{Z7>jobs,required;Zg<ll>U8{0};}Uk[2];Z7>color(N,-1),Qg(N,0)Xc X2=0;V9 run=1+Zt(6);Yz=X1;k<Xh;Yb Tf=Y0 Xh,k+1+Zt(run))Zj;k<Tf;++k C7=Xv;Chain&c=Uk[X2];color[v]=X2;c Qb.Ku;Qg[v]=Zc(c Qb Yl);c.U8.Zm c.U8.Hg+Jf);}X2^=1;Vh Tu.Xs)Zd;Zb d=0;d<2;++d)Zb v:Uk[d]Qb Yb Bu=0;Vr)if(color[u]==1-d)Bu=Xl Bu,Qg[u]);Uk[d].required.Zm Bu);}V9 n0=Uk[0]Qb Yl,n1=Tu Yl,Tj=2*(n1+1);Vi Xm=-1e100;B2>dp((n0+1)*Tj,Xm);Zg<Zq char>Qr(dp Yl,0);V9 Vw=Ug(X1-1),after=Ug(Xh);Vi gainWeight=Qm+s.G);Z4 arc=Vo u,W2 gainWeight*sv(Ka Ur(Ka;};dp[0]=dp[1]=0;Ya<=n0;++i)Xa<=n1;++j Yb U9=i*Tj+2*j,k=X1+i+j;if(dp[U9]==Xm&&dp[U9+1]==Xm Xu prev0=i?Uk[0]Qb[i-1]:Vw,prev1=j?Tu[j-1]:Vw;ll Cf=L0+Yn[X1]+Uk[0].U8[i]+Uk[1].U8[j]Uf d=0;d<2;++d Yb h=d?j:i,other=d?i:j;Zh Chain&c=Uk[d]Zp h==Zc(c Qb Yl)||c.required[h]>other Xu v=c Qb[h]Zp k<V4||k>Vu Ud f0=dp[U9]+arc(prev0,v),f1=dp[U9+1]+arc(prev1,v)Xc dest=d?U9+3:U9+Tj;dp[Lr=Xl f0,f1)-Hc*Za(Cf*Ua)/B;Qr[Lr=f1>f0;}}Zc i=n0,j=n1,off=i*Tj+2*j;Zc d=dp[off+1]+arc(Tu.Hg,after)>dp[off]+arc(Uk[0]Qb.Hg,after);Z7>p=Z3;Yz=Xh-1;k>=X1;--k Yb Q5=Qr[i*Tj+2*j+d];Hk=d?Tu[--j]:Uk[0]Qb[--i];d=Q5;}Qj(s,p);Cj Hd(Zk,X7,Zc Yy,Zc maxRun,Za Hc,Lp){Yt Unit{Zc Bv,end,Bw,latest;ll U8,Z2;};Zg<Unit>Uj;Z7>owner(N);Xb<N;Yb b=Y0 N,a+1+Zt(maxRun));Unit u{a,b,0,N,Um,Us}Uf h=a;h<b;++h C7=Z3[h];owner[v]=Uj Yl;u.Bw=Xl u.Bw,V4-(h-a));u.latest=Y0 u.latest,Vu-(h-a));}Uj.Zm u);a=b;}V9 n=Uj Yl;Yy=Y0 Yy,n);V9 masks=1<<(Yy-1),Jo=2*Yy,Wr=masks*Jo;Vi Xm=-1e100;Z7>needed(n*Yy,0)Uf Xz=0;Xz<n;++Xz)Zb t=0;t<Yy&&Xz+t<n;++t){Zh Unit&u=Uj[Xz+t]Uf h=u.Bv;h<u.end;++h)Zb p:Qf[Z3[h]]Yb idx=owner[p]Zp idx>=Xz&&idx!=Xz+t)needed[Xz*Yy+t]|=1<<(idx-Xz);}}Vi Wi=Qm+s.G);B2>link(n*(4*Yy+1));Xb<n;++a)Zb b=C9,a-2*Yy);b<Y0 n,a+2*Yy+1);++b Yb x=Z3[Uj[a].end-1],y=Z3[Uj[b].Bv];link[a*(4*Yy+1)+2*Yy+b-a]=Wi*sv(x,y)Ur(x,y);}B2>dp(Wr,Xm),Yq(Wr);Zg<Zq J1>back((n+1)*Wr);Z7>Yv(masks),advance(1<<Yy)Uf m=1;m<masks;++m)Yv[m]=Yv[m>>1]+(m&1)Uf m=1;m<(1<<Yy);++m)advance[m]=(m&1)?1+advance[m>>1]:0;dp[Yy-1]T3 Q8=0;Q8<n;++Q8 Y6(Q8&7)Ln&&Pf)Zd;fill(Yq.Ym,Yq.Qk,Xm)Uf m=0;m<masks;++m Yb Xz=Q8-Yv[m]Zp Xz<0||Xz>=n Xu Q9=m<<Pd(n-Xz<Yy&&(Q9>>(n-Xz))Xu Qo=Uj[Xz].Bv;ll Cf=L0+Yn[Qo]Uf Qx=Q9;Qx;Qx&=Qx-1){Zh Z4&u=Uj[Xz+Uo(Qx)];Qo+=u.end-u.Bv;Cf+=u.U8 Wn Jq=((1<<Y0 Yy,n-Xz))-1)&~Q9 Zj;Jq;Jq&=Jq-1 Yb t=Uo(Jq),b=Xz+t Zp(needed[Xz*Yy+t]&~Q9)||Qo<Uj[b].Bw||Qo>Uj[b].latest Xu combined=Q9|(1<<t),Q6=advance[combined],dest=(combined>>(Q6+1))*Jo+Yy+t-Q6;Za Zz=Xm;Zc Q1 T3 z=0;z<Jo;++z Qc Kg=dp[m*Jo+z]Zp Kg==Xm Xu a=Xz+z-Yy;if(a>=0)Kg+=link[a*(4*Yy+1)+2*Yy+b-a]Zp Kg>Zz){Zz=Kg;Q1=m*Jo+z;}Vh Zz==Xm)Zf Zz-=Hc*Za(Cf*Uj[b].Z2)/B;if(Zz>Yq[Lr){Yq[Lr=Zz;back[(Q8+1)*Wr+Lr=Q1;}}}dp.Qh(Yq)Wn z=max_element(dp.Ym,dp.Ym+Jo)-dp.Ym Zp dp[z]==Xm)Zd;Z7>p(N)Xc end=N;Zb Q8=n;Q8>0;--Q8 Yb Xz=Q8-Yv[z/Jo],idx=Xz+z%Jo-Yy;Zh Z4&u=Uj[idx];end-=u.end-u.Bv;Bj(Lv+u.Bv,Lv+u.end,p.Ym+end);z=back[Q8*Wr+z];}Qj(s,p);Cj exactBudget(Zk Y6 N>18||Kk<=B)Zd;V9 Bq=1<<N;Zg<ll>Cf(Bq,L0),Zz(Bq,B+1);Zg<Zq char>Qr(Bq);Z7>Bu(N,0);Wv)Zb p:Qf[v])Bu[v]|=1<<p;Zz[0]T3 Vs=0;Vs<Bq;++Vs Y6 Vs)Cf[Vs]=Cf[Vs&(Vs-1)]+O[Uo(Vs)]Zp Zz[Vs]>B Xu Qo=C6(Vs)Uf X1=(Bq-1)^Vs;X1;X1&=X1-1 C7=Uo(X1)Zp(Bu[v]&~Vs)||Qo<V4||Qo>Vu)Zf ll Y8=Zz[Vs]+Cf[Vs]*Ua+Jf*POUT[v]Xc dest=Vs|(1<<v)Zp Y8<Zz[Lr){Zz[Lr=Y8;Qr[Lr=v;}}Vh Zz.Hg<=B){Z7>p(N)Xc Vs=Bq
-1;Yz=H0;k>=0;--k){Hk=Qr[Vs];Vs^=1<<Hk;}s.Wt p);Yj}}J6 smallSearch(Zk,Lp){Z7>We(N),Bu(N);Wv)Vr)Bu[v]|=1<<u;Zq visits=0;Yr stopped=Zr Z4 dfs=[&](Z4&&self,C8,Zc Vs,ll Cf,ll Y8,Za g,Za e)->Yu{if((++visits&4095)Ln&&Pf)stopped=He if(stopped||Y8>B)Zd;if(k==N Qc f=logq(g)-Za(Y8)/B-0.002*e;if(f>U3){s.Wt We);Yj}Zd;}Wv H8!(Vs&(1<<v))&&Vu<k)Zd;Wv Y6(Vs&(1<<v))||(Bu[v]&~Vs)||V4>k Xu X0=k?We[Pj:-1;We[k]=v;self(self,k+1,Vs|(1<<v),Cf+Jf,Y8+Ua*Cf+POUT[v]*Jf,g+sv(Ph,e+rv(Ph);}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;Cj exactWindowDP(Zk,Lp Y6 Pf)Zd;Zg<Z7>>C(N+1);Zg<ll>forcedO(N+1,L0)Xc maxC=0;Yk<=Hl){Wv Y6 Vu<k)forcedO[k]+=Jf;Vj V4<k&&Vu>=k)C[k].Ku;}maxC=Xl maxC,Wl C[k]Yl)Zp maxC>20)Zd;}Zg<Z7>>bitOf(N+1,Z7>(N,-1));Yk<=Hl)Uc<Wl C[k]Yl;++b)Hn[C[k][b]]=b;Z4 solveLinear=[&]Ck Wi,Za Z2)->Z7>{Yt St{Zi Vs;X4 X0;Za Kg;Zc Qr;};Zg<Zg<pair<X4,X4>>>K6(N+1);Zg<Zg<St>>lay(2);lay[0].Zm{0u,-1,Ce,-1});V2 HSIZE=1<<20,MAX_ST=24000;Zg<Zu>hkey(HSIZE,Hf);Z7>hval(HSIZE,-1),Tk;Tk.reserve(16384);Yk<Hl Y6(k&7)Ln&&Pf)Zd{}Xc Bx=0,Jr=-1;Z7>elig;Wv)if(V4<=k&&Vu>=k){elig.Ku Zp Vu==k Y6 Hn[v]>=0)Bx|=1<<Hn[v];Y5 Jr=v;}}Zc szK=Wl C[k]Yl,nextBit[22];Uc<szK;++b)nextBit[b]=bitOf[Wz[C[k][b]];Yt EI{Zc v,ob,nb;Zi preq;};Zg<EI>einf;Zb v:elig){Yr blk=Zr Zi preq=0;Vr Y6 Qi<k Xu bu=Hn[u]Zp bu>=0)preq|=1u<<bu;Y5{blk=He Xj}Vh!blk)einf.Zm{v,Hn[v],bitOf[Wz[v],preq});}Z4&curL=lay[k&1];Z4&Js=lay[!(k&1)];Js.clear()Uf Qo:Tk){hkey[Qo]=Hf;hval[Qo]=-1;}Tk.clear()Uf si=0;si<Wl curL Yl;++si){Zh St&st=curL[si];Zi missM=Kt Bx&~st.Vs;Zc nMiss=C6(missM)+(Jr>=0?1:0)Zp nMiss>1)Zf ll Cf=forcedO[k];Zi mm=st.Vs,proj=0;Y4 mm Yb b=Uo(mm);mm&=mm-1;Cf+=O[C[k][b]]Xc nb=nextBit[b]Zp nb>=0)proj|=1u<<nb;}for(Zh Z4&ei:einf C7=ei.v;if(ei.ob>=0&&((st.Vs>>ei.ob)&1u)Tr nMiss==1 Y6 Jr>=0 Y6 v!=Jr)Zf}Vj ei.ob<0||!((missM>>ei.ob)&1u))Zf Vh(ei.preq&~st.Vs)!=0)Zf Zi nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Vl lk=st.X0>=0?(Wi*sv(st.Ph Ur(st.Ph):Ce;Za nv=st.Kg+lk-Z2*Za(Cf*Ua+Jf*POUT[v])*Xk;Zu Wg=((Zu)nm<<10)|(Zu)(v+1)Xc h=Jc Wg*0x9e3779b97f4a7c15ULL)>>(64-20));Y4 hkey[h]!=Hf&&hkey[h]!=Wg)h=(h+1)&(HSIZE-1)Zp hkey[h]==Hf){hkey[h]=Wg;hval[h]=Wl Js Yl;Tk.Zm h);Js.Zm{nm,(X4)v,nv,si})Lt{Zc ix=hval[h]Zp nv>Js[ix].Kg){Js[ix].Kg=nv;Js[ix].Qr=si;}}}Vh Js.Xs)Zd{}Zp Js Yl>MAX_ST){J0(Js.Ym,Js.Ym+MAX_ST,Js.Qk,[](Zh St&a,Zh St&b){Zd a.Kg>b.Kg;});Js.U2(MAX_ST);}K6[Wz.reserve(Js Yl)Zj Z4&v:Js)K6[Wz.emplace_back(v.X0,v.Qr);}Z4&fin=lay[N&1]Zp fin.Xs)Zd{}Xc bi T3 i=1;i<Wl fin Yl;++i)if(fin[i].Kg>fin[bi].Kg)bi=i;Z7>ord(N)Xc ci=bi;Yz=N;k>=1;--k){ord[Pj=K6[k][ci].Ws;ci=K6[k][ci].Xw;}Zd ord;}Vl Z2=Ut;Zb it=0;it<5&&Zv<Z1;++it Qc Wi=Qm+(U0?s.G:K3.G));Z4 p=solveLinear(Wi,Z2)Zp p.Xs)Xj ll c=Uu Vl prevBest=U3;Qj(s,p)Zp c>B)Z2=Y0 1e6,Z2*2.5+0.5);Vj Z2>Ut)Z2=Xl Ut,0.5*(Ut+Z2));Vj it>=1&&fabs(U3-prevBest)<Wd)Xj}}Zc main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Vi TL=atof(envs("ROUTE_TL","4.75"));RNG Va(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);readAll();N Pg;L0=Xt;B=Xt;Qv.U2(N);O.U2(N);Ba.U2(N);POUT.U2(N);Bc=0;Vy){Qv[i]=readReal();O[i]=Xt;Ba[i]=Xt;POUT[i]=Xt;Bc+=Qv[i];Cw+=Ba[i]*L0+O[i]*POUT[i];}SR.assign(Zx)N*N,0)Kc<Zx)N*N;i++)SR[i]=Y0 B1,100000u)Kc<Zx)N*N;i++)SR[i]|=Y0 B1,1000u)<<17;Zc M Pg;Bb.Ww,{});Qf.Ww,{})Uf e=0;e<M;e++Ja Pg-1,v Pg-1;Bb[u].Ku;Qf[v].Zm u);}lo.U2(N);hi.U2(N);Vy){lo[i]Pg-1;hi[i]Pg-1;}U=Bc+100.0*(H0);Xk=Ut/Ck)B;Pa;Vy)Cb}Vl maxRowS=0 Kx Qc m=0;Uc<N;b++)m=Xl m,sv(W0);maxRowS+=m;}L7=Xl Ut,Bc+0.7*maxRowS
);toll=.15;slotPrices();K2(Ut/L7);Ux;Co>Qz;Z7>edf=Ks[](Zc,W2 Vv(v);}Hx edf.Xs||!X3(edf)){V0 none(N,0);edf.clear();edfFrom(none,0,&edf);}Pi"edf",edf}Hx N>1)Pi"sidney",Qy(sidneyOrder(Y0 TL*0.14,Zv+0.55)))}Hx N>1)Pi"nn",Ks[](Zc X0,W2 X0<0?1e-9*Vv(v):wEdge(Ph;})})Vl Qq=Pb(N>1&&N<=600)Pi"cc",Qy(cycleCoverPath(Qq))}Hx N>10)jointSeeds(Qz,Va,TL*0.13);Zo Jg;Yr have=Zr Za bestSeedF=-Z8;ll Wb=numeric_limits<ll>::Xl)Zj Z4&[name,p]:Qz Y6!X3(p))Zf ll c=Uu Vl f=scoreF(p);Yr better=!have||(c<=B&&(Wb>B||f>bestSeedF))||(c>B&&Wb>B&&c<Wb)Zp better){Jg.Wt p);have=He bestSeedF=f;Wb=c;}Vh!have Y6!X3(edf))Zd 1;Jg.Wt edf);}Yp(Jg);Yr exact=N<=10&&smallSearch(Jg,TL*0.8)Zp N>=2&&!exact){exactBudget(Jg);exactWindowDP(Jg,Y0 TL*0.25,Zv+0.45)Hx Jg.Y8>B){Hd(Jg,Va,7,1,1e10,TL*0.2)Uf Jj=0;Jj<8&&Jg.Y8>B&&Zv<TL*0.18;++Jj)mergeChains(Jg,Va,0,N,1e6)Uf restart=0;Jg.Y8>B&&Zv<TL*0.96;++restart){Zo Tl=Jg;if(restart%3==1){Zh Z4&p=Qz[Zt(Qz Yl)].Xw;if(X3(p))Tl.Wt p);}budgetPhase(Tl,Va,Y0 TL*0.96,Zv+TL*0.065)Hx Tl.Y8<Jg.Y8)Jg=Ls(Tl)Zp Jg.Y8>B)Hd(Jg,Va,7,1+Zt(5),1e10,TL*0.96);}}Yp(Jg);{Zc mobility=0;U1)mobility+=hi[i]-lo[i]Vl cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;anneal(Jg,Va,TL*(N<50?.962:cutoff),.7);Jg=U0?Jg:K3;if(N>=50&&!U0 Qc tm=Zv Zp Hi)Cp.945,tm+TL*0.05));buildNetEdges()Vl preBF=U3;Ze Band w;w.apply(Jg,Va,TL*.98)Zp Hi&&U3>preBF+Wd&&Zv<TL*.990){Jg=K3;Cp.992,Zv+TL*0.015),C9,Hi-960));}}}Zo s=U0?Jg:K3;polish(s,TL*0.994)Zp!U0&&Zv<TL){s=K3;polish(s,TL);}}Qs&out=U0?Jg.p:K3.p;string buf Qe){buf+=to_string(out[Bd?H0-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;}
