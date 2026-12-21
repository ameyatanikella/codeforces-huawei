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
#define Zn unsigned
#define Zo WindowPenalty
#define Zp false;
#define Zq State
#define Zr ;if(
#define Zs shortlist
#define Zt rng.range
#define Zu uint64_t
#define Zv pressure
#define Zw elapsed()
#define Zx (size_t
#define Zy size_t
#define Zz s.p
#define Z0 best
#define Z1 range
#define Z2 deadline
#define Z3 price
#define Z4 auto
#define Z5 s.invQG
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
#define Yg [505]
#define Yh Zk,Zh Move&m
#define Yi s.pos
#define Yj offerBest(s);
#define Yk Zb k=0;k
#define Yl .size()
#define Ym begin()
#define Yn s.PO
#define Yo Zb u=0;u<N;
#define Yp struct
#define Yq offerBest
#define Yr bool
#define Ys Zd true;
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
#define Y4 else
#define Y5 recent
#define Y6 while(
#define Y7 ){if(
#define Y8 prefix
#define Y9 sizeof(Zc)
#define Xa cost
#define Xb ;Zc
#define Xc weight
#define Xd distance
#define Xe IN[IP]>='0'&&IN[IP]<='9')
#define Xf right
#define Xg max(
#define Xh 524287)
#define Xi Zb j=0;j
#define Xj Yb a=m.a,b=m.b,c
#define Xk break;
#define Xl impossible
#define Xm [&](Zc
#define Xn __builtin_ctzll
#define Xo value
#define Xp diff
#define Xq fraction
#define Xr mainPass
#define Xs empty()
#define Xt readInt()
#define Xu )Zf Zc
#define Xv second
#define Xw m.type
#define Xx Zz[k]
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
#define Vk Y4 if(
#define Vl ;Za
#define Vm delta
#define Vn netEdgeTotal
#define Vo &65535
#define Vp applyMove(s,m)
#define Vq mask
#define Vr >>17)
#define Vs hi[v]
#define Vt smithRatio
#define Vu before
#define Vv Ya<N;i++
#define Vw accepted
#define Vx Yi[v]
#define Vy m.c
#define Vz m.a
#define V0 Zg<char>
#define V1 coalFwd
#define V2 constexpr Zc
#define V3 s.at
#define V4 lo[v]
#define V5 x=Zz[a],y=Zz
#define V6 clamp(
#define V7 Z9 v++)if
#define V8 Yz a=0;a<N;
#define V9 pred
#define Ua Move
#define Ub Zh Zc
#define Uc PIN[v]
#define Ud a=0;a
#define Ue deltaF(s,m
#define Uf key
#define Ug (IN[IP++]-'0')
#define Uh )Zf Za
#define Ui dGi;s.Ei+=m.dEi;s.syncGE(
#define Uj 1.0
#define Uk coalBwd
#define Ul units
#define Um chain
#define Un Za Z3,Za Zv
#define Uo Yn[b]-Yn[a]
#define Up .001+38*Y1.01,Z5)
#define Uq invT
#define Ur __builtin_ctz
#define Us Zz[i
#define Ut prepareIncoming()
#define Uu -0.002*rv
#define Uv Yx[b]-Yx[a]
#define Uw fullCost(p)
#define Ux prevDepth
#define Uy makeCandidates()
#define Uz r.Z1
#define U0 IN[IP]==
#define U1 BEST.p.Xs
#define U2 v:succ[u]
#define U3 Ya<N;++i
#define U4 resize
#define U5 BEST_F
#define U6 freeAll
#define U7 multiplier
#define U8 reject
#define U9 memory0
#define Wa tokens
#define Wb offset
#define Wc fill_n
#define Wd bestSeedCost
#define We u][v]
#define Wf 1e-12
#define Wg order
#define Wh depth
#define Wi carry
#define Wj slope
#define Wk feasibleSamples
#define Wl Z6 Yr
#define Wm (Zc)
#define Wn Y0=a;k<b;k++
#define Wo ;}Zc
#define Wp deltaBlock(s,m)
#define Wq len
#define Wr BADN
#define Ws coin
#define Wt cells
#define Wu first
#define Wv init(
#define Ww >>32)
#define Wx Z9++v
#define Wy assign(N
#define Wz Zo::Xd
#define W0 win.X9
#define W1 k+1]
#define W2 a,b)
#define W3 s,m)
#define W4 Zc v){Zd
#define W5 i][j]
#define W6 Xa+=m.dC;s.Gi+=m.Ui)
#define W7 rebuild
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
#define Qi m.b
#define Qj hi[u]
#define Qk considerRoute
#define Ql end()
#define Qm Y5.Yv
#define Qn Uj/Xg Uj,Qsum
#define Qo (e&Xh*.001*Z5
#define Qp ;Zi e=Zl[x][y]
#define Qq memcpy
#define Qr pos
#define Qs row
#define Qt coverBound
#define Qu credit
#define Qw parent
#define Qx Zh Z7>
#define Qy ;memmove(p
#define Qz >>19)*.000002;
#define Q0 v=Y5.Yt[u]
#define Q1 >>19)
#define Q2 =0;Zb
#define Q3 Zb u:V9[v]
#define Q4 cutoff=Xg 0.,ans.Uf-noise)-center
#define Q5 bits
#define Q6 repairToward
#define Q7 seeds
#define Q8 alpha
#define Q9 prior
#define Ja feasibleMove
#define Jb altered
#define Jc from
#define Jd prev
#define Je shift
#define Jf dueOrder
#define Jg layer
#define Jh selected
#define Ji Ze Yr
#define Jj Yb u
#define Jk m.dGi
#define Jl Zc((
#define Jm m.dEi
#define Jn O[v]
#define Jo cur
#define Jp alternatives(s);Uy;initQ(Zs);Ut
#define Jq pass
#define Jr gap
#define Js edgeScale
#define Jt extension
#define Ju span
#define Jv nextMerge
#define Jw available
#define Jx mustFresh
#define Jy nxtL
#define Jz Vy+1
#define J0 Zz.data()
#define J1 Xm i,Zc j
#define J2 s,Vb,m
#define J3 refreshValues(s);refreshBad(s)
#define J4 v=0;Y6 Xe v=v*10
#define J5 x=Zz[p1],y=Zz[p2
#define J6 PREFN
#define J7 nth_element
#define J8 short
#define J9 netEdgeFreq
#define Ka netStrength
#define Kb job
#define Kc Ze Z7
#define Kd Zh Yh
#define Ke Zh{Zd
#define Kf lo[u]
#define Kg u,v)
#define Kh r.Yt()
#define Ki Zj Zy i=0;i
#define Kj ;Zh Zi M=0x1FFFFu;Jk=Jl n1&M)
#define Kk 56&15)<activeP&&na)u=active[(
#define Kl val
#define Km Mask
#define Kn true;
#define Ko m.dC
#define Kp Yi[u]
#define Kq y==x||y==x+1)Yc
#define Kr Y3{Zd(a<0||b<0)
#define Ks changed
#define Kt ranking
#define Ku choices
#define Kv scheduleBy(
#define Kw (Zi)
#define Kx Zm v)
#define Ky .002*rv
#define Kz Z5*.001
#define K0 Zk,Zo&w
#define K1 succ
#define K2 flow
#define K3 remCount
#define K4 lambda
#define K5 precedenceSwap
#define K6 edgePrices
#define K7 BEST
#define K8 scal
#define K9 gain
#define Ha trace
#define Hb high
#define Hc unit
#define Hd generation
#define He minbin
#define Hf improved
#define Hg costWeight
#define Hh frontierSearch
#define Hi ++Yb
#define Hj ~0ULL
#define Hk back()
#define Hl template<class
#define Hm net.n
#define Hn Xr&&Zs
#define Ho p[k]
#define Hp N;++k
#define Hq crossed[u]
#define Hr bitOf[k]
#define Hs pair<Zc,Zc
#define Ht b=0;b
#define Hu temp+(b-a)
#define Hv Yb p1=Vz,p2=Vy
#define Hw Ua m Zr!propose(J2)Uh d=Ue
#define Hx Za)Gi*0.001;E=(Za)Ei*0.001
#define Hy ;Jm=Jl n1 Vr+(n2 Vr+(n3 Vr
#define Hz Jm+=Jl t Vr+(z Vr)-Jl l Vr
#define H0 Wi>=0?Wi:coins[Va&4095]/Uq
#define H1 win
#define H2 )Zr
#define H3 >>16
#define H4 N-1
#define H5 ){Z4
#define H6 [i])
#define H7 (branch?Xv:Z0)
#define H8 seen
#define H9 soft
#define La Xg 0
#define Lb s.Xa
#define Lc ]Zr v<0)Yc
#define Ld Yw,RNG&r,Ua&m
#define Le Kd Xj=Vy,lenA=b-a,lenB=c
#define Lf ANC_W
#define Lg indeg
#define Lh bid
#define Li place
#define Lj fresh
#define Lk merit
#define Ll chainStep
#define Lm ==0
#define Ln Z6 Za
#define Lo Za Z2
#define Lp Yc Zc
#define Lq dest]
#define Lr )if(
#define Ls std::move
#define Lt ;}Y4
#define Lu refresh(s
#define Lv Zz.Ym
#define Lw Z3,Zv
#define Lx tableQ[u]
#define Ly -Jl o1 Vr+(o2 Vr+(o3 Vr
#define Lz Zc(PIN H6,X5(lo H6,X5(hi H6
#define L1 Hi w=La,Xg LOK[j]-sh,HIK
#define L2 Qi-Vz,y=Jz-Qi,t Yg Zr x
#define L3 Zr t>Z2)Xk Za Vc=(t-Xz)
#define L4 fullGEi(Zz,s.Gi,s.Ei);s
#define L5 PIN
#define L6 ANC_BS
#define L7 DESC_BS
#define L8 placed
#define L9 listSchedule
#define Ta QG_EST
#define Tb feasibleSwap
#define Tc gammaX
#define Td old
#define Te update
#define Tf reverse
#define Tg origin
#define Th retried
#define Ti stop
#define Tj target
#define Tk closeWindows
#define Tl reflect
#define Tm stride
#define Tn touched
#define To attempt
#define Tp logq(G
#define Tq 0;Za
#define Tr tax[We
#define Ts minv[j]
#define Tt )Zf if(
#define Tu invQ[v]
#define Tv Vz=a;Qi
#define Tw Um[1]Qc
#define Tx V7(rem[v]
#define Ty w[Zx)a*n+nxt
#define Tz ;mx=Xg mx,w);sum+=w*Xc
#define T1 rev
#define T2 syncGE(
#define T3 -Yn
#define T4 i+1
#define T5 BADA[Uz(Wr)]
#define T6 p+x,Y9*y)
#define T7 s.W7(Vz,Vy);
#define T8 res[x]+Lh[y]
#define T9 SR[Zx)a*N+b]
#define Ba Jk+=Jl t&Ve+(z&Ve)-Jl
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
#define Bo timeoutR
#define Bp bound
#define Bq size
#define Br ratio
#define Bs __builtin_popcountll
#define Bt need
#define Bu begin
#define Bv earliest
#define Bw mustBitMask
#define Bx Zb v
#define By -Yx
#define Bz Yg Yg
#define B1 readMilli()
#define B2 Zg<Za
#define B3 0;Zc
#define B4 indexRows()
#define B5 Yw,X8
#define B6 BESTV[a]
#define B7 sv(W2*Z5
#define B8 Zl[a][b]
#define B9 Xj=m.j,d=Jz
#define Ca w=0;w<W;w++
#define Cb Qp;Zd T8-Qo+(e Qz}Vl
#define Cc data0[i]={Zc(O H6,Lz
#define Cd i=H4;i>=0;i--Jj=topo
#define Ce Ki<q Yl;i++)for(Z4&e
#define Cf t,Y9*x)Lt{Qq(t,T6 Qy
#define Cg ctx
#define Ch add
#define Ci ans
#define Cj }Yd
#define Ck (Za
#define Cl skipWs()
#define Cm V9[v]
#define Cn &&Qm>=4
#define Co (Vd&8191)Lm
#define Cp Zg<pair<string,Z7>>
#define Cq net.solve(Jo,Y1 TL*
#define Cr ++Jq){U3 Qh Z0=-1e6
#define Cs e.cap>Wf&&lvl[e.to]
#define Ct Jl o1&M)+(o2&M)+(o3
#define Cu [i]-res[j]:Xc[W5-Lh
#define Cv Yc Xw=2;Tv=b;Vy=d-1
#define Cw ;Ba l&Ve+(h&Ve);Hz+
#define Cx anchorCost
#define Cy loss
#define Cz PREF
#define C0 pool
#define C1 seed
#define C2 bias
#define C3 estimateT0
#define C4 backup
#define C5 center
#define C6 counts
#define C7 __builtin_popcount
#define C8 Yb v
#define C9 Zc k
#define Pa ;Vf
#define Pb propagateWindows()
#define Pc 0;if
#define Pd };Yp
#define Pe 1;if
#define Pf w.Y8
#define Pg Zw>=Z2
#define Ph =Wm Xt
#define Pi X1,v)
#define Pj Q7.Zm{
#define Pk k-1]
#define Pl t-1]
#define Pm Us-1]
#define Pn w.Vm(s
#define Po (k<64?a:b)
#define Pp ready.push({Vs,v})
#define Pq *Xy,-0.5*Vg,2.0*Vg
#define Pr Yz X3=0;X3<2;X3 Hi
#define Ps Y7!(k&3)&&Zw>Ti)Xk
#define Pt p=J0+Vz,x=L2<y){Qq
#define Pu x=Jq%2?Lh[i]:res[i
#define Pv ;Zi l=sr(x,v),h=sr
#define Pw ,z=sr(y,v)Cw(h Vr)
#define Px j L1[j]+sh))Tz[j];
#define Py Ki<Zx)N*N;i++)SR[i
Yp RNG{Zu s;explicit RNG(Zu x):s(x?x:88172645463325252ULL){}Zu Yt(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Za uni(){Zd(Yt()>>11)*(Uj/9007199254740992.0)Wo Z1(Zc n){Zd Wm(((Yt()Ww*(Zu)Kw n)Ww;}};Ze Zh char*envs(Zh char*k,Zh char*d){Zh char*v=getenv(k);Zd v?v:d;}Ze V0 IN;Ze Zy IP=0;Yd readAll(){IN.U4(1<<22);Zy Wq=0 Zj;;Y7 Wq==IN Yl)IN.U4(IN Yl*2);Zy r=fread(IN.data()+Wq,1,IN Yl-Wq,stdin)Zr r==0)Xk Wq+=r;}IN.U4(Wq);IN.Zm 0);Cj Cl{Y6 IN[IP]&&(U0' '||U0'\n'||U0'\r'||U0'\t'||U0'\v'||U0'\f'))IP++;}Ze ll Xt{Cl;ll J4+Ug;Zd v;}Ze Zi B1{Cl;Zi J4+Kw Ug;v*=1000;if(U0'.'){IP++;Zi Vg=100;Y6 Xe{v+=Vg*Kw Ug;Vg/=10;}}Zd v;}Vh readReal(){Cl Vl J4+Ug Zr U0'.'){IP++Vl f=0.1;Y6 Xe{v+=Ug*f;f*=0.1;}}Zd v;}Vi N;Ze ll L0,B;Ze B2>Qv;Ze Zg<ll>O,L5,POUT;Ze Zg<Zi>SR;Ze Zg<Z7>>K1,V9;Kc>lo,hi;Vh Bb,U;Z6 Zi sr Kr?0u:T9;}Ln sv Kr?Bc:Ck)(T9&0x1FFFFu)*0.001;}Ln rv Kr?Bc:Ck)(T9 Vr*0.001;}Ln logq(Za G){Zd U==0?Bc:log(Xg Bb+G,Wf));}Vh Xy=Uj;Ln dlogqFast(Za G,Za invQG,Za dG Y7 U==0)Zd Bc;if(invQG>Uj||Bb+G+dG<Uj)Zd Tp+dG)-Tp)Vl x=dG*invQG;if(x>=0.05||x<=-0.05)Zd Tp+dG)-Tp);Zd x*(Uj-x*(0.5-x*(Uj/3.0-x*0.25)));}Ln fastAccept(Za z Qh zc=z>-20.0?z:-20.0;zc=zc<Bc?zc:Bc;int32_t Q5=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Qq(&r,&Q5,sizeof r)Vl v=z>-20.0?Ck)r:Bc;Zd z>=Bc?Uj:v;}Ji Bd;Ze ll Cx;Ze ll fullCost(Qx&p){ll Cg=0,c=Cx;Zb a:p){c+=L5[a]*Cg;Cg+=O[a];}Zd c;Cj fullGEi(Qx&p,ll&Gi,ll&Ei){Gi=Ei=0;Yk+1<N;k++){Zi v=SR[Zx)Ho*N+p[W1];Gi+=v&0x1FFFFu;Ei+=v>>17;}Cj fullGE(Qx&p,Za&G,Za&E){ll Gi,Ei;fullGEi(p,Gi,Ei);G=(Hx;}Vh scoreF(Qx&p Qh G,E;fullGE(p,G,E);Zd Tp)-Ck)Uw/Ck)B-0.002*E;}Ji X4(Qx&p Y7(Zc)p Yl!=N)Yc Z7>Qr(N,-1)Qe Y7 Ho<0||Ho>=N||Qr[Ho]!=-1)Yc Qr[Ho]=k;}Ye{if(Qr[u]<Kf||Qr[u]>Qj)Yc Zb U2)if(Qr[u]>=Qr[v])Yc}Ys}Yp Data{Zc o,p;X5 e,l;};Ze Data data0 Yg;Kc>topo;Vi Lf=0;Ze Zg<Zu>L6,L7;Wl isAnc Y3{Zd(L6[Zx)a*Lf+(b>>6)]>>(b&63))&1ULL;}Wl hasInter Y3{Zh Zu*da=&L7[Zx)a*Lf],*ab=&L6[Zx)b*Lf]Yz w=0;w<Lf;++w)if(da[w]&ab[w])Ys Yc}Wl Be Y3{Zd a!=b&&!isAnc(W2&&Xg lo[a]+1,lo[b])<=Y1 hi[a]+1,hi[b])&&!hasInter(W2;Cj Pb{Z7>Lg(N,0);Ye Zb U2)Lg[v]++;topo.clear();Z7>st;Ye if(!Lg[u])st.Zm u);Y6!st.Xs Jj=st.Hk;st.pop_back();topo.Zm u)Yz U2 Lr--Lg[v]Lm)st.Kx Wo W=(N+63)/64;Lf=W;Zg<Zu>desc(Zx)N*W,0),anc(Zx)N*W,0)Yz Cd[i]Yz U2){desc[Zx)u*W+v/64]|=Qb(v%64)Yz Ca)desc[Zx)u*W+w]|=desc[Zx)v*W+w];}}Vv C8=topo[i]Yz u:Cm){anc[Zx)v*W+u/64]|=Qb(u%64)Yz Ca)anc[Zx)v*W+w]|=anc[Zx)u*W+w];}}L6=anc;L7=desc;Z4 members=[&](Zh Zg<Zu>&bs,Zc u){Z7>out;Zb Ca){Zu x=bs[Zx)u*W+w];Y6 x Yb b=Xn(x);out.Zm w*64+b);x&=x-1;}}Zd out;}Yz round=0;round<4;round++){Yr Ks=Zp Zb Cd[i];Z7>d=members(desc,u)Zr d.Xs)Zf Z7>hs;Bx:d)hs.Zm Vs);sort(hs.Ym,hs.Ql)Xb Z0=Qj Zj Zy k=0;k<hs Yl;k++)Z0=Y1 Z0,hs[k]-Wm(k+1)H2 Z0<Qj){Qj=Z0;Ks=Kn}}Vv C8=topo[i];Z7>a=members(anc,v)Zr a.Xs)Zf Z7>ls;Zb u:a)ls.Zm Kf);sort(ls.rbegin(),ls.rend())Xb Z0=V4 Zj Zy k=0;k<ls Yl;k++)Z0=Xg Z0,ls[k]+Wm(k+1)H2 Z0>V4){V4=Z0;Ks=Kn}Vf!Ks)Xk}}Ji edfFrom(Zh V0&L8,Zc Xz,Z7>*out=nullptr){Z7>Lg(N,0);Ye if(!L8[u])Zb U2)Lg[v]++;Zg<Z7>>bucket(N+1);priority_queue<Hs>,Zg<Hs>>,greater<Hs>>>ready;Z4 release=Xm v,C9 Y7 V4<=k)Pp;Y4 bucket[V4].Kx;};Ye if(!L8[u]&&Lg[u]Lm)release(u,Xz)Yz k=Xz;k<N;k++){Bx:bucket[k])Pp;bucket[k].clear(H2 ready.Xs)Yc Z4[h,v]=ready.top();ready.pop(H2 h<k)Yc if(out)out->Kx Yz w:K1[v]Lr--Lg[w]Lm)release(w,k+1);}Ys}Hl Priority,class OnPick>Kc>L9(Priority Bf,OnPick onPick){Z7>Bg(N),due(N),Wg;V0 L8(N);Wx){Bg[v]=Cm Yl;++due[Vs];}Yk<Hp Yb Yv=0,cut=k Zj;cut<N;++cut){Yv+=due[cut]Zr
Yv>=cut-k+1)Xk}Zc Z0=-1,X1=k?Wg.Hk:-1;Za Xo=-Z8;Wx Y7 L8[v]||Bg[v]||V4>k||Vs>cut||Vs<k Uh x=Bf(Pi Zr x>Xo){Z0=v;Xo=x;}Vf Z0<0)Zd{};Wg.Zm Z0);L8[Z0]=1;--due[hi[Z0]]Yz v:K1[Z0])--Bg[v];onPick(Z0);}Zd Wg;}Kc>Kv Zh function<Za(Zc,Zc)>&Bf){Zd L9(Bf,[]Wm{});}Kc>Q6(Qx&desired){Z7>Qf(N)Qe)Qf[desired[k]]=k;Zd Kv Xm,W4-Ck)Qf[v];});}Vh Ta=Uj;Ln wEdge Y3{Zd sv(W2-0.002*Ta*rv(W2;}Vh Vt(W4 Jn==0?1e18:Ck)Uc/Ck)Jn;}Yp Dinic{Yp E{Zc to;Za cap;Zc T1;};Zg<Zg<E>>g;Z7>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Yu Ch(Zc a,Zc b,Za c){g[a].Zm{b,c,Wm g[b]Yl});g[b].Zm{a,0,Wm g[a]Yl-1});}Yr bfs(Zc s,Zc t){fill(lvl.Ym,lvl.Ql,-1);lvl[s]=0;Z7>q{s}Ce:g[q[i]]Lr Cs<0){lvl[e.to]=lvl[q[i]]+1;q.Zm e.to);}Zd lvl[t]>=0;}Za dfs(Zc v,Zc t,Za f Y7 v==t)Zd f;Zb&i=it[v];i<Wm g[v]Yl;i++){E&e=g[v][i]Zr Cs==lvl[v]+1 Qh d=dfs(e.to,t,Y1 f,e.cap)H2 d>Wf){e.cap-=d;g[e.to][e.T1].cap+=d;Zd d;}}}Zd 0;}Za K2(Zc s,Zc t Qh f=0;Y6 bfs(s,t)){fill(it.Ym,it.Ql,0);Y6 Za d=dfs(s,t,1e300))f+=d;}Zd f;}V0 sourceSide(Zc s){V0 H8(g Yl,0);Z7>q{s};H8[s]=1 Ce:g[q[i]]Lr e.cap>Wf&&!H8[e.to]){H8[e.to]=1;q.Zm e.to);}Zd H8;}};Kc>Bh(Zh V0&inSet){Z7>X2(N,0);V7(inSet[v])Q3)if(inSet[u])X2[v]++;priority_queue<pair<Za,Zc>>pq;V7(inSet[v]&&!X2[v])pq.push({Vt(v),-v});Z7>out;Y6!pq.Xs C8=-pq.top().Xv;pq.pop();out.Kx Yz w:K1[v]Lr inSet[w]&&--X2[w]Lm)pq.push({Vt(w),-w});}Zd out;}Kc>sidneyOrder(Lo){V0 rem(N,1)Xb K3=N;Z7>out;Y6 K3>0&&Zw<Z2){Z7>avail;Tx){Yr ok=Kn Q3)if(rem[u]){ok=Zp Xk}if(ok)avail.Kx Wo zero=-1;Bx:avail)if(Jn==0){zero=v;Xk}if(zero>=0){out.Zm zero);rem[zero]=0;K3--;Zf}Zc bestV=avail[0]Yz v:avail)if(Vt(v)>Vt(bestV))bestV=v;V0 A(N,0);A[bestV]=1;Za K4=Vt(bestV),Vg=1;Tx)Vg+=Uc+K4*Jn Yz iter=0;iter<40;iter Hi s=N,t=N+1;Dinic d(N+2)Vl Qr=0;Tx Qh w=Uc-K4*Jn Zr w>0){d.Ch(s,v,w);Qr+=w;}Vk w<0)d.Ch(v,t,-w)Yz u:Cm Lr rem[u])d.Ch(v,u,1e300);}Za f=d.K2(s,t)Zr Qr-f<=1e-9*Vg)Xk V0 X3=d.sourceSide(s),C(N,0)Vl sp=0,so=B3 cnt=0;Tx&&X3[v]){C[v]=1;sp+=Uc;so+=Jn;cnt++Pa!cnt||so<=0)Xk Za nl=sp/so;if(nl<=K4*(1+Wf))Xk K4=nl;A=C;}Z7>part=Bh(A)Yz v:part){out.Kx;rem[v]=0;K3--;}Vf K3>0)Bx:Bh(rem))out.Kx;Zd out;Cj jointSeeds(Cp>&Q7,X8,Lo){Zg<ll>extra(N*N),initial(N);Yo++u)Wx){ll inversion=Xg 0LL,Jn*L5[u]-O[u]*Uc);extra[u*N+v]=inversion;initial[v]+=inversion;}Vj prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zj Za Z3:prices Y7 Zw>Z2)Xk Z4 Cy=initial;Z4 Xo=Xm X1,W4 wEdge(Pi/Ta-Z3*Za(Cy[v])/B+0.04*Qd/N;};Z4 picked=Xm u){Wx)Cy[v]-=extra[u*N+v];};Z4 Wg=L9(Xo,picked)Zr X4(Wg))Pj"joint",Ls(Wg)});}}Kc>assignment(Zh B2>&w,Zc n,Za sign){Vj INF=Z8;B2>u(n+1,0),v(n+1,0),minv(n+1);Z7>p(n+1,0),way(n+1,0);V0 used(n+1)Yz i=1;i<=n;i++){p[0]=i;Zc j0=0;fill(minv.Ym,minv.Ql,INF);fill(used.Ym,used.Ql,0);do{used[j0]=1;Zc i0=p[j0],j1=Tq Vm=INF;Vj*Qs=&w[Zx)(i0-1)*n]Yz j=1;j<=n;j++Lr!used[j]Qh Jo=sign*Qs[j-1]-u[i0]-v[j]Zr Jo<Ts){Ts=Jo;way[j]=j0;Vf Ts<Vm){Vm=Ts;j1=j;}}Xi<=n;j++Lr used[j]){u[p[j]]+=Vm;v[j]-=Vm Lt Ts-=Vm;j0=j1;}Y6 p[j0]!=0);do{Zc j1=way[j0];p[j0]=p[j1];j0=j1;}Y6 j0);}Zd p;}Kc>cycleCoverPath(Za&Qt Yb n=N+1;Vj FORBID=-1e7;B2>w(Zx)n*n,FORBID)V8 a++)Zb Ht<N;b++Y7!Be(W2)Zf w[Zx)a*n+b]=wEdge(W2;}Z9 v++Y7 V4==0)w[Zx)N*n+v]=Pc(Vs==H4)w[Zx)v*n+N]=0;}Z4 p=assignment(w,n,-1);Z7>nxt(n)Yz j=1;j<=n;j++)nxt[p[j]-1]=j-1;Qt Q2 Ud<n;a++)Qt+=Ty[a]];Z7>cyc(n,-1);Z4 label=[&](){fill(cyc.Ym,cyc.Ql,-1)Xb c Q2 s=0;s<n;s++Lr cyc[s]<0 Yb x=s;Y6 cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;}Zd c;}Xb ncyc=label();Y6 ncyc>1 Qh Z0=-Z8;Zc ba=-1,bb=-1;Zb Ud<n;a++Qh wa=Ty[a]]Yz b=a+1;b<n;b++
Lr cyc[a]!=cyc[b]Qh g=Ty[b]]+w[Zx)b*n+nxt[a]]-wa-w[Zx)b*n+nxt[b]]Zr g>Z0){Z0=g;ba=a;bb=b;}}}Qg(nxt[ba],nxt[bb]);ncyc=label();}Z7>path;Zb x=nxt[N];x!=N;x=nxt[x])path.Zm x);Zd path;}Yp Zq{Z7>p,Qr;Zg<ll>PO,PP;ll Xa=0,Gi=0,Ei=Tq G=0,E=0,invQG=Uj;Yu T2){G=(Hx;invQG=(Bb+G>=Uj)?(Uj/(Bb+G)):2.0;}Yu Wv Qx&perm){p=perm;Qr.Wy,0);PO.Wy+1,0);PP.Wy+1,0);W7(0,H4);Xa=Uw;fullGEi(p,Gi,Ei);T2);}Yu W7(Zc a,Zc c){Y0=a;k<=c;k++){Qr[Ho]=k;PO[W1=PO[k]+O[Ho];PP[W1=PP[k]+L5[Ho];}}Za F()Ke Tp)-Ck)Xa*Xy-0.002*E Wo at(C9)Ke(k<0||k>=N)?-1:Ho;}Pd Ua{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z6 Yu deltaBlock(Yw,Ua&m Xj=Vy;Zc pa=V3(a-1),x1=Zz[a],xb=Zz[b-1],y1=Zz[b],yc=Zz[c],nc=V3(c+1);Zi o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Kj+(n2&M)+(n3&M))-Ct&M))Hy)Ly);ll OA=Uo,PA=Uv,OB=Yn[c+1]T3[b],PB=Yx[c+1]By[b];Ko=OB*PA-OA*PB;}Wl precedenceBlock(Le-b+Pe(lenA<=lenB){Wn)Zb y:K1[Xx]Yb q=Yi[y]Zr q>=b&&q<=c)Yc}}Y4{Y0=b;k<=c;k++)Zb x:V9[Xx]Yb q=Yi[x]Zr q>=a&&q<b)Yc}}Ys}Wl feasibleBlock(Le-b+1;Wn)if(k+lenB>hi[Xx])Yc Y0=b;k<=c;k++Lr k-lenA<lo[Xx])Yc Zd Y2,m);}Z6 Yu applyBlock(Yh Yb*Pt(t,p,Y9*x)Qy,T6;Qq(p+y,Cf+y,p,Y9*x);Qq(p,t,Y9*y);}T7}Z6 Yu deltaSwap(Yw,Ua&m Hv;Zc J5],a=V3(p1-1),b=Zz[p1+1],c=Zz[p2-1],d=V3(p2+1);Zi o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Kj+(n2&M)+(n3&M)+(n4&M))-Ct&M)+(o4&M))Hy+(n4 Vr)Ly+(o4 Vr);ll OM=Yn[p2]T3[p1+1],PM=Yx[p2]By[p1+1];Ko=(O[y]-O[x])*PM+O[y]*L5[x]+OM*L5[x]-O[x]*L5[y]-OM*L5[y];}Wl K5(Kd Hv,J5]Yz z:K1[x]Yb q=Yi[z]Zr q>p1&&q<=p2)Yc}Zb z:V9[y]Yb q=Yi[z]Zr q>=p1&&q<p2)Yc}Ys}Wl Tb(Kd Hv,J5]Zr hi[x]<p2||lo[y]>p1)Yc Zd K5(W3;}Z6 Yu applySwap(Yh){Qg(Zz[Vz],Zz[Vy]);T7}Z6 Zc pickDist(X8 Y7 N<=1)Zd 1;Zu r=Va;Zi hi32=Kw(r Ww,lo32=Kw r;Zc lim=(lo32<3435973837u)?Y1 H4,12):(H4);Zd 1+Wm(((Zu)hi32*Kw lim)Ww;}Ze Zg<Z7>>X6;Kc>Cz,J6;Vh res Yg,Lh Yg,Xc Bz,Q8,bPrice,Tc;Vi Wh;Vh tax Bz,toll;Ze ll prof Bz;Vi lowP Yg,highP Yg;Yd slotPrices(){Yf Yb l=0,n=0;ll a Yg;V7(u!=v Y7 isAnc(Kg||Vs<=Kf)++l;Vk!isAnc(v,u)&&V4<Qj)a[n++]=Jn*L5[u]-O[u]*Uc;}sort(a,a+n);ll*p=prof[u];p[l]=0;Yk<n;++k)p[l+W1=p[l+k]+a[k]Xb x=lowP[u]=Xg l,Kf),y=highP[u]=Y1 l+n,Qj);ll Bi=*min_element(p+x,p+y+1)Yz k=x;k<=y;k++)Ho-=Bi;}Ye Z9 v Hi l=Xg lowP[u],lowP[v]-1),r=Y1 highP[u],highP[v]-1)Zr l>r){Tr=1e5;Zf}Z4 f=Xm k){Zd prof[u][k]+prof[v][W1;};Y6 l<r Yb m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Y4 r=m;}Tr=Xy*f(l);}Cj K6(Za t){Q8=.72;bPrice=.55;Tc=.48;Wh=4;Yo++u)Wx)Xc[We=Be(Kg?sv(Kg*t-Ky(Kg-toll*Tr:-1e9;Zb Jq=0;Jq<Wh;Cr,Xv=Z0;Xi<N;++j Qh q=Jq%2?Xc[j]Cu[j]Zr q>Z0)Xv=Z0,Z0=q;Vk q>Xv)Xv=q;Vf Xv<-10)Xv=Z0<-10?0:Z0;Za&Pu];x=.55*x+.45*(bPrice*Xv+(1-bPrice)*Z0);}}Cj alternatives(Yw){Zb Jq=0;Jq<2;Cr;Xi<N;++j Y7 Yi[Jq%2?i:j]==1+Yi[Jq%2?j:i]Uh q=Jq%2?Xc[j]Cu[j];Z0=Xg q,Z0)Pa Z0<-10 Uh&Pu];x=(x+Z0)*.5;}}Cj Uy{X6.Wy,{})V8++a H5&Qs=X6[a]Yz Ht<N;++b)if(Be(W2)Qs.Zm b)Xb Yv=Y1 24,Zc(Qs Yl));partial_sort(Qs.Ym,Qs.Ym+Yv,Qs.Ql,Xm x,Zc y){Zd Xc[a][x]-Q8*Lh[x]>Xc[a][y]-Q8*Lh[y];});Qs.U4(Yv);}Cz.assign(Zx)N*24,0);J6.Wy,0)V8++a){J6[a]=Wm X6[a]Yl;Bj(X6[a].Ym,X6[a].Ql,Cz.Ym+Zx)a*24);}}Yp LinkHistory{Zc Yt Yg[16];Zn char C0 Yg[16][16],options Yg[16];Yu B4{Vv)Xi<Yv;j Hi n=0;Yk<Yv;k++Lr Yt[i][k]>=0&&Yt[i][k]!=Yt[W5)C0[W5[n++]=k;options[W5=n;}}Zc alternative(Zc i,Zc j,Zn C1 Yb n=options[W5;Zd n?C0[W5[(C1*n)>>8]:j Wo Yv=0,slot=0;Yu save(Yw){U3)Yt[Us]][slot]=V3(T4);slot=(slot+1)&15;Yv=Y1 Yv+1,16);B4;}};Ze LinkHistory Y5;Vi V1 Yg,Uk Yg;Vi Bk Yg,active Yg,na;Vi rare,activeP;
Vh conf,Q9;Yd updateCoalitions(B5 Y7 N<4)Zd;Vh ev Yg,tmp Yg;Ya+1<N;++i Yb a=Us],b=Us+1];ev[i]=B7 Uu(W2 Xb freq=0;Xi<Qm;j++)freq+=Y5.Yt[a][j]==b;Bk[a]=freq;ev[i]+=conf*(.001+40*Z5)*freq/16.;tmp[i]=ev[i];}na=0;Bk[Zz.Hk]=0;Xi<N;j++Lr Bk[j]<rare)active[na++]=j;Zc qidx=((H4)*58)/100;J7(tmp,tmp+qidx,tmp+(H4))Vl thr=tmp[qidx]Xb Xz=0;U3 Y7 T4==N||ev[i]<thr||i-Xz+1>=16||!Zt(16)){Y0=Xz;k<=i;++k){V1[Xx]=i-k+1;Uk[Xx]=k-Xz+1;}Xz=T4;}}}Vi BADA Yg,Wr=0;Vh BESTV Yg;Yd refreshBad(Yw){Ze pair<Za,Zc>Uf Yg;Zc n=0;Yk+1<Hp Yb a=Xx,b=Zz[W1 Vl v=B7 Uu(W2;Uf[n++]={v-Xg v,B6)-Tc*Lh[b],a};}Wr=Xg 1,Y1 n,N/10));J7(Uf,Uf+Wr-1,Uf+n);Ya<Wr;++i)BADA[i]=Uf[i].Xv;}Ji propose(B5,Ua&m,Zn Zs=0){Zu r0=Va;Zi b0=Kw(r0 Ww,b1=Kw r0;if(N>=5&&b0<(Zs?3650722201u:2018634629u)Yb x=Wm(((Zu)b1*Kw N)Ww,y;{Ub xb=Yi[BADA[((b1 H3)*Kw Wr)H3]],msk=-Wm((Wr!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}Ub px=Zz[x];Zh Zi cs=Y1 Zs?Zs:24u,Kw J6[px]);Zu r1=Va Xb prefDir=Pc(Zs Cn&&(r1 Ww<1073741824u C8=Y5.Yt[px][Zt(Qm)Lc y=Vx;}Vk!cs||Kw(r1 Ww<687194767u)y=Wm(((Zu)Kw r1*Kw N)Ww;Y4{Zi k1=1u+Kw(((Zu)Kw r1*cs)Ww Xb entry=Cz[Zx)px*24+Zt(Wm k1)];y=Yi[entry&0xFFFF];prefDir=entry H3;Vf Kq Zu r2=Va Xb glim=(Zs||Kw(r2 Ww<2576980378u)?Y1 6,N):N;Zc Jr=1+Wm(((Zu)Kw r2*Kw glim)Ww;Zh Yr lt=x<y;Yr sd=(r2&1ULL)!=Pc(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zr Zs&&((r2>>42)&7ULL)<3ULL Yb clen=sd?V1[Zz[y]]:Uk[px];Jr=clen Wo a1=sd?x+1:La,x-Jr+1),b1p=sd?y:x+1,c1=sd?Y1 H4,y+Jr-1):y-1;Zc b2=sd?Y1 x,y+Jr):Xg y+1,x-Jr+1);Xw=0;Vz=lt?a1:y;Qi=lt?b1p:b2;Vy=lt?c1:x;Wp;Ys}if(N>=3&&b1<1073741824u Yb p1=Zt(N),d=1+pickDist(Vb),p2=p1+d;if(p2>=N)Yc Xw=1;Vz=p1;Vy=p2;Qi=-1;deltaSwap(W3;Ys}Zi rl=Kw(Va Ww Xb Wq=1+(rl>=2362232013u)+(rl>=3435973837u)Zr rl>=3951369912u)Wq=4+Zt(5)Xb d=pickDist(Vb),i=Zt(N);Zh Yr fw=(Va&1ULL)!=0;Xw=0;Vz=fw?i:i-d;Qi=fw?i+Wq:i;Vy=fw?i+Wq+d-1:i+Wq-Pe(Vz<0||Qi<=Vz||Vy<Qi||Vy>=N)Yc Wp;Ys}Wl four(B5,Ua&m,Zc Yy,Zc C2){Zu r=Va Xb x=Zt(N),y Zr(r&7)<2&&Wr)x=Yi[BADA[Zt(Wr)]]Xb u=Zz[x]Zr(r&24)&&J6[u])y=Yi[Cz[24*u+Zt(1+Zt(Y1 12,J6[u])))]Vo];Vk(r&32)Cn Yb Q0[Zt(Qm)Lc y=Vx Lt y=Zt(N)Zr Kq Zc a=Y1 x+1,y),c=Xg x+1,y)Xb p=1+Zt(Yy),q=1+Zt(Yy)Zr(r&192)Lm)p=V1[Zz[y]],q=Uk[u]Zr((r>>12)&15)<(Zn)C2)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q Lt b=a+p,d=c+q;if(a<0||b>=c||d>N)Cv;m.j=c;Z4 cross=J1 Yb x=V3(i-1),y=V3(j-1),v=V3(i),w=V3(j)Pv(y,w),t=sr(x,w)Pw;};cross(a,c);cross(b,d);Ko=(Yn[d]T3[b])*(Yx[c]By[a])-(Yx[d]By[b])*(Yn[c]T3[a]);Ys}Wl fourPrec(Kd B9;Wn)Bx:K1[Xx]Lr Vx>=b&&Vx<d)Yc Y0=c;k<d;k++)Bx:V9[Xx]Lr Vx>=b&&Vx<c)Yc Ys}Wl fourFeas(Kd B9;Wn)if(k+d-b>hi[Xx])Yc Y0=c;k<d;k++Lr k+a-c<lo[Xx])Lp step=d-c-(b-a)Zr step)Y0=b;k<c;k++Lr k+step<lo[Xx]||k+step>hi[Xx])Yc Zd fourPrec(W3;Cj fourApply(Yh B9;Zc temp Yg;Z4 p=J0;Bj(p+a,p+b,temp);Bj(p+c,p+d,Hu)Qy+a+(d-c),p+b,(c-b)*Y9);Bj(temp,Hu,p+d-(b-a));Bj(Hu,Hu+(d-c),p+a);s.W7(a,d-1);}Wl Ja(Kd){Zd Xw==2?fourFeas(W3:Xw==0?feasibleBlock(W3:Tb(W3;}Z6 Yu applyMove(Yh Y7 Xw==2)fourApply(W3;Vk Xw==0)applyBlock(W3;Y4 applySwap(W3;s.W6;}Ln deltaF(Kd,Zc phase,Za Z3=Uj Y7 phase==0)Zd-Ck)Ko*Xy;Vj v=dlogqFast(s.G,Z5,Ck)Jk*0.001)-Z3*Ck)Ko*Xy-Ck)Jm*2e-6;Zd(Lb+Ko>B&&Ko>0)?-Z8:v;}Vh C3(B5,Zc phase Qh sum=B3 cnt Q2 it=0;it<4000&&cnt<600;it++){Hw,phase)Zr d<0&&isfinite(d)){sum+=-d;cnt++;}}Zd cnt?(sum/cnt)/0.9:1e-6;}Ze Zq K7;Vh U5=-Z8;Ji Jb;Yd Yq(Yw Y7 Jb)Zd;if(Lb>B)Zd;Za f=s.F(H2 f>U5){U5=f;K7=s;}Cj budgetPhase(Zk,X8,Lo){Zq Bl=s;Za T0=C3(s,Vb,0),T=T0,Uq=Uj/T,Xz=Zw Zj long it=0;Lb>B;it++Y7(it&255)Lm Qh t=Zw L3/Xg 1e-9,Z2-Xz);
T=T0*pow(1e-4,Vc);Uq=Uj/T;}Hw,0)Zr d<0&&Qd>=fastAccept(d*Uq)Tt!Ja(W3)Zf Vp Zr Lb<Bl.Xa)Bl=s;}s=Ls(Bl);}Yp Zo{Ze V2 X7=1000000;Yr U6=Zp Zc X9=0,Y8 Yg={},D Yg,U7 Yg;alignas(32)X5 LOK[528],HIK[528],Xc[528];Yu adjust(Yw){Yk<Hp Yb&w=U7[Xx];w=V6 w+(D[k]?2:-1),4,20);}Wv s);Yk<Hp)Y8[W1=Y8[k]+D[k];X9=Y8[N];}Vi Xd(Zc v,C9){Zd Xg{0,V4-k,k-Vs});}Yu refresh(Yw,C9 C8=Xx;LOK[k]=V4-k;HIK[k]=k-Vs;Xc[k]=U7[v];D[k]=Xc[k]*Xd(v,k);}Yu Wv Yw){Yk<Hp)Lu,k)Wo Vu(Zh Ua&m)Ke X9?Y8[Jz]-Y8[Vz]:0;}Hl Reject>Yr run(Zc Jc,Zc to,Zc sh,Zc&Xp,Reject&U8)Zh{Zb j0=Jc;j0<=to;j0+=16 Yb mx=0,sum=Pc(j0+15<=to){Zb j=j0;j<j0+16;Px}}Y4{Zb j=j0;j<=to;Px}Vf mx>8)Yc Xp+=sum;if(U8(Xp))Yc}Ys}Hl Reject>Zc Vm(Kd,Zc Td,Reject U8)Zh{if(U6)Zd 0;Ub a=Vz,b=Qi,c=Vy;if(Xw==2 Yb j=m.j,d=c+1,z=-Td Zr!run(a,b-1,d-b,z,U8)||!run(j,c,a-j,z,U8)||!run(b,j-1,d-j-b+a,z,U8))Zd X7;Zd z;Vf Xw Yb V5[c],u=Xd(x,c),v=Xd(y,a)Zr Xg Kg>8)Zd X7;Zd Xc[a]*u+Xc[c]*v-D[a]-D[c]Wo Xp=-Td;if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)Zd X7 Zr!run(a,b-1,c-b+1,Xp,U8)||!run(b,c,a-b,Xp,U8))Zd X7;Zd Xp;}Yu Te(Kd,Zc Xp Y7 U6)Zd;Ub was=X9;X9+=Xp;Ub a=Vz,c=Vy;if(Xw==1){Lu,a);Lu,c)Lt Y0=a;k<=c;++k)Lu,k)Zr X9){Y0=was?a:0;k<=(was?c:H4);++k)Y8[W1=Y8[k]+D[k]Zr was&&Xp)Y0=c+2;k<=N;k++)Y8[k]+=Xp;}}};Vh rent;Ze Vj blend=0.253,alive=1.29,valuePrice=1.16;Ze Vj drop=2.4;Yd rerank(Yw,Zc u Yb i=Kp,Yv=Tq r=1./(Up)Vl Uf[24],Vg=0.002+100.0*Z5;Zc*Qs=Cz.data()+24*u;Bx:X6[u]Yb j=Vx,p=V3(j-1)Vl join=sv(Kg*Z5 Uu(Kg,lost=sv(p,v)*Z5 Uu(p,v)Xb dv=Wz(v,i+(i<j)),du=Wz(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yn[j]T3[T4],pm=Yx[j]By[T4];dCv=Jn*pm-Uc*om;dCu=om*L5[u]-pm*O[u]Lt{ll om1=Yn[T4]T3[j+1],pm1=Yx[T4]By[j+1],om2=Yn[i]T3[j],pm2=Yx[i]By[j];dCv=om1*Uc-pm1*Jn;dCu=O[u]*pm2-L5[u]*om2;}Za penV=Vg*Y1 0.5,0.06*dv)+V6 0.65*Za(dCv)Pq)Vl penU=Vg*Y1 0.5,0.06*du)+V6 0.65*Za(dCu)Pq)Xb entry=((penV<=penU?2:1)<<16)|v;Za forgone=p<0?0:lost-res[p]Vl Xo=join-rent*Tr-Tc*forgone-(1-Tc)*Lh[v]*Q8-Y1 penV,penU)-Vg*(0.25*abs(i-j)/N)Zr p>=0)Xo-=Q9*Vg*(Bk[p]/16.0)Zr v==X6[u].X0())Xo+=.35*Vg;Za z=join*r,reg=z-(Lh[v]+res[u])*r,di=abs(T4-j),fee=r*Tr Vl pu=dCu*(r*Xy),pv=dCv*(r*Xy)Vl Li=V6 Y1 pu+.1*du,pv+.1*dv),-1.,3.)Vl H1=.29*Y1 8.,.2*Y1 du,dv))-.74*Y1 1.,.2*du)-.54*Y1 1.,.2*dv)Vl Lj=1.9*z+3.02*reg-1.16*Xg 0.,reg)-1.18*forgone*r-1.37*Y1 1.,fee);Lj+=H1-.4*Y1 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X6[u].X0());Lj-=alive*(p>=0?Bk[p]/16.:0.);Lj-=valuePrice*(.39*V6 pu,-1.,3.)+.25*V6 pv,-1.,3.)-.24*V6 Y1 pu,pv),-1.,2.)+.71*Li+.51*V6 Li,0.,2.));Xo=(1.-blend)*Xo*(r*4.9)+blend*Lj-drop*(T4==j)Xb k=Yv++;Y6 k&&Uf[Pk<Xo){Uf[k]=Uf[Pk;Qs[k]=Qs[Pk;--k;}Uf[k]=Xo;Qs[k]=entry;}}Vh initialExtraPrice(Yw Qh sum=Bc;Wx)sum+=abs(Za(Jn)*Yx[N]-Za(Uc)*Yn[N])*Xy;Zd V6 0.003*N/(sum+0.1),0.45,4.0);}Vi tableQ Yg[32],slotsQ[25][32];Ze Zi Zl Bz;Yd fillQ(Zc u,Zn sh Yb cs=Y1 sh,(Zn)J6[u]);Ya<32;++i Yb h=slotsQ[cs][i];Lx[i]=cs?Cz[u*24+h]:u;}Cj initQ(Zn sh){Ya<=N;i++)Zl[i][N]=Zl[N][i]=0;Y0=1;k<=24;++k Qh prob=0,g=B3 j Q2 i=1;i<=k;++i)g+=Uj/i;Ya<k;++i){prob+=g/k;g-=Uj/(T4);Y6 j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Yo++u){fillQ(u,sh);Wx)Zl[We=(sr(Kg&Ve+((sr(Kg Vr<<19);}}Vi oldP=2,GAP=6,coalP=3;Wl quick(B5,Ua&m){Zu r=Va Xb u=Jl Zu(Zi(r))*N)Ww Zr Zc(r>>Kk(r H3 Vo)*na)H3];Vk(r&3)Lm&&Wr)u=BADA[((r H3 Vo)*Wr)H3]Xb id=0,x=Kp,e=Lx[(r>>35)&31]Xb v=e Vo;if(Jl r>>47)&7)<oldP Cn){id=((r>>56)*Qm)>>8;Q0[id]Zr v<0||V3(x+1)==v){id=Y5.alternative(u,id,(r>>4)&255);Q0[id Lc}e=v Wo y=Vx Zr Kq Yr X2=x<y;Yr X3=((e H3)&&((r>>40)&3))?Yr(e Vr:Yr(r>>42&1)Xb Jr=1+Jl(r
>>50 Vo)*GAP)>>14)Zr Jl r>>43)&7)<coalP)Jr=X3?V1[v]:Uk[u];{if(X3?(x+Zc(X2)<V4-8||x+Zc(X2)>Vs+8):(y-Zc(X2)<Kf-8||y-Zc(X2)>Qj+8))Yc Vf!(e H3)&&oldP>Zc(r>>47&7)Cn Yb ref=id;Jr=Pe(X3){Y6 y+Jr<N&&Y5.Yt[Zz[y+Jr-1]][ref]==Zz[y+Jr])++Jr Lt{Y6 x>=Jr&&Y5.Yt[Zz[x-Jr]][ref]==Zz[x+1-Jr])++Jr;}}Zc z=X3?y+Jr:x+1-Jr;Zc a=Vz=X2?Y1 x+1,La,z)):y;Zc b=Qi=X2?(X3?y:x+1):Y1 x,Xg y+1,z))Xb c=X2?Xg y,Y1 N,z)):x+1;Vy=c-1;Zc i=a?Zz[a-1]:N,j=Zz[b-1],k=Zz[c-1],A=Zz[a],D=Zz[b],C=c==N?N:Zz[c];Zi g=Zl[i][D]+Zl[j][C]+Zl[k][A],h=Zl[i][A]+Zl[j][D]+Zl[k][C];Jk=Zc(g&Xh-Zc(h&Xh;Jm=Zc(g Q1-Zc(h Q1;Ko=(Yn[c]T3[b])*(Uv)-(Yx[c]By[b])*(Uo);Ys}Vi crossed Yg[6],xc Yg,scan;Vh term,Js;Ze X5 Lk Bz;Z6 Zc Bm(Yw,Zc a,Zc c Jj=Zz[a-1],v=Zz[c-1],V5[c];Zd Lk[u][y]+Lk[v][x]-Lk[u][x]-Lk[v][y];Cj pairCuts(Yw,Zc u Yb a=Kp+1,n=0,k[6]Zr a<N)Zb z=0;z<J6[u];z Hi b=Yi[Cz[24*u+z]Vo]Xb d=abs(b-a)Zr!b||d<2 Xu v=Zz[b-1],V5[b]Xb A=Wz(x,b)+Wz(y,a)Xb B=Wz(u,b-1)+Wz(v,a-1)Xb g=Bm(s,W2-Zc(term*28000*Ck(d)/N+.16*Y1 9,Y1 A,B)))H2 n>=6&&g<=k[5]Xu t=Y1 n,5);Y6 t&&k[Pl<g)k[t]=k[Pl,Hq[t]=Hq[Pl,--t;k[t]=g;Hq[t]=y;n=Y1 6,n+1);}xc[u]=n;}Wl braid(Ld,Zc Yy,Zc C2 Jj=Uz(N),x=Kp+1 Zr!xc[u]||x>=N)Lp y=Yi[Hq[Uz(1+Uz(xc[u]))]]Zr x>y)Qg(x,y)Zr!x||x+1>=y)Lp a=0,b=0,c=0,d=Tq Z0=-1e99;Xi<scan;j++){Zu w=Kh Xb i=1+Jl(w Ww*Yy)Ww Xb k=(w&15)<(Zn)C2?i:1+Jl(w>>8 Vo)*Yy)H3)Xb A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zr!A||A<0||B>=C||D>=N Xu f=w&16?Bm(s,A,C):Bm(s,B,D);ll Xa=(Yn[D]T3[B])*(Yx[C]By[A])-(Yx[D]By[B])*(Yn[C]T3[A])Vl q=f-Xa*Js;if(q>Z0)Z0=q,a=A,b=B,c=C,d=D,Ko=Xa;Vf!a)Cv;m.j=c;Z4 Ch=J1 Yb x=Pm,y=Zz[j-1],v=Us],w=Zz[j]Pv(y,w),t=sr(x,w)Pw;};Ch(a,c);Ch(b,d);Ys}Vh coins[4096];Vi multiK,nShift;Wl fan(Ld,Za Uq,Za Z3,Za slack,Za&Wi){Zu a=Kh,b=Kh Xb u=Jl Zu(Zi(a))*N)Ww Zr Zc(a>>Kk(a H3 Vo)*na)H3];Vk!(a&3)&&Wr)u=BADA[((a H3 Vo)*Wr)H3]Xb i=Kp+1,e=Lx[a>>35&31],v=e Vo;if(Zc(a>>46&7)<oldP Cn){Q0[(a>>56)*Qm>>8 Lc e=v Wo j=Vx Zr i==j||i-1==j)Yc Yr X3=e H3&&(a>>40&3)?Yr(e Vr:Yr(a>>42&1)Zr X3?Wz(v,i-(i>j))>8:Wz(u,j-(i<=j))>8)Lp x=i==N?N:Us],y=!j?N:Zz[j-1];ll q=Yn[j]T3[i],p=Yx[j]By[i]Vl P=Xy*Z3*p,Q=Xy*Z3*q;Zc Jr=Zc(a>>43&7)<coalP?(X3?V1[v]:Uk[u]):1+Jl(a>>50)*nShift)>>14)Xb mn=i<j?(X3?j+1:0):j+1,mx=i<j?(X3?N:i-1):i-Pe(mn>mx)Lp k=X3?Y1 mx,j+Jr):Xg mn,i-Jr);Zi l=Zl[We,h=Zl[u][x]+Zl[y][v];Vj Vg=Kz;Za th=1/Uq,Z0=B3 kept=-1;Zb t=0;t<multiK;t Hi w=k+(X3?t:-t)Zr w>mx||w<mn)w=X3?mn+t-1:mx-t+Pe(w<mn||w>mx)Xk Zc o=w?Zz[w-1]:N,d=w<N?Zz[w]:N;Zi ge=l+Zl[y][d]+Zl[o][x],Td=h+Zl[o][d]Xb dg=Zc(ge&Xh-Zc(Td&Xh,dr=Zc(ge Q1-Zc(Td Q1 Vl Ws=coins[b&4095]*th;Za z=slack+dg*Vg-dr*2e-6-(Yn[w]T3 H6*P+(Yx[w]By H6*Q+Ws;if(z>Z0){Z0=z;Wi=Ws;kept=w;Jk=dg;Jm=dr;Xk}b>>=12;Vf kept<0)Yc k=kept;Vz=Y1{i,j,k});Vy=Xg{i,j,k})-1;Qi=i+j+k-Vz-Vy-1;Ko=(Yn[k]T3 H6*p-(Yx[k]By H6*q;Ys}Vi maxBlock,extendC;Ji lift(Yh,Zo&w,Za Ws,Un,RNG&r Xj=Jz;Yr Xf=b-a<c-b;if(Y1 b-a,c-b)>4||c-a<3)Yc Zu keep[8]={};Z4&Qs=Xf?L7:L6;Z4 Ch=Xm v H5*p=&Qs[Lf*v]Yz z=0;z<Lf;z++)keep[z]|=p[z];}Xb l=Xf?b:a,h=Xf?c:b;Y0=Xf?a:b;k<(Xf?b:c);k++)Ch(Xx)Xb p Yg,t Yg,n=0,f=0;Yr spread=extendC&&Uz(16)<extendC;Zc Jd=-1;Zb d=0;d<h-l;d Hi k=Xf?l+d:h-d-1,x=Xx;Yr force=keep[x>>6]>>(x&63)&1 Zr!force&&spread&&k==Jd){force=Kn Ch(x)Pa force Y7 n>=maxBlock)Yc t[n++]=x;if(spread&&((Xf?V1[x]:Uk[x])>1))Jd=k+(Xf?1:-1)Lt p[a+f++]=x;Vf!n||!f)Yc if(Xf){Bj(Lv+a,Lv+b,p+a+f);Bj(t,t+n,p+c-n)Lt{Tf(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Bj(Lv+b,Lv+c,p+a+n)Wo dg=0,de=0,Vm=-w.Vu(m),u=V3(a-1),v=u;ll po=Yn[a],dc Q2 i=a;i<=c;i Hi x=i==c?V3(c
):p[i],y=V3(i);Zi j=sr(u,x),k=sr(v,y);dg+=Zc(j&Ve-Zc(k&Ve;de+=Zc(j Vr-Zc(k Vr;u=x;v=y;if(i==c)Xk Zc d=Wz(x,i)Zr d>8)Yc Vm+=d*w.U7[x];dc+=(po-Yn[Yi[x]])*L5[x];po+=O[x]Pa Lb+dc>B||dg*.001*Z5-de*2e-6-Z3*dc*Xy+Ws<=Zv*Vm)Yc Bj(p+a,p+c,Lv+a);s.W7(a,c-1);Lb+=dc;s.Gi+=dg;s.Ei+=de;s.T2);w.Te(s,m,Vm);Ys}Vh Bn[65536],therm,baseNoise;Vi lenG,keepG;Ji heatBath(Ld,Za Uq,Un,Za&Wi Yb a=(Wr&&Uz(4)Lm)?(Yi[T5]+1)%N:Uz(N)Xb Wq=Y1 N-a,Uz(16)<keepG?V1[Zz[a]]:1+Uz(lenG))Xb b=a+Wq,V5[b-1],lo0=0,hi0=N-Wq;Zb i=a;i<b;i++Jj=Us];lo0=Xg lo0,Kf-i+a);hi0=Y1 hi0,Qj-i+a)Yz v:V9[u]Lr Vx<a)lo0=Xg lo0,Vx+1)Yz U2)if(Vx>=b)hi0=Y1 hi0,Vx-Wq)Pa lo0>hi0)Lp l=V3(a-1),h=V3(b);Z4 Xo=J1){Zi z=sr(i,j);Zd Zc(z&Ve*Kz-Zc(z Vr*2.e-6;}Vl Q8=Z3*Xy*(Uv),beta0=Z3*Xy*(Uo)Vl c0=Xo(l,x)+Xo(y,h)-Xo(l,h)-Q8*Yn[a]+beta0*Yx[a];Zn Vq=Kh Vo;Za T=therm/Uq,ss=B3 Qr=-1;Za Z0=c0+T*baseNoise*Bn[Kh Vo]-Y1 2.e-3,Zv*8)Yz k=lo0;k<=hi0+Wq;k++Y7(k>=a&&k<=b)||(k<a?k:k-Wq)<lo0||(k<a?k:k-Wq)>hi0 Xu i=V3(k-1),j=V3(k)Vl z=Xo(i,x)+Xo(y,j)-Xo(i,j)-Q8*Yn[k]+beta0*Yx[k]Vl nx=Bn[(Vq+k)Vo]*T;if(z+nx>Z0)Z0=z+nx,Qr=k,ss=nx;Vf Qr<0)Yc Vz=Y1 a,Qr);Vy=Xg b,Qr)-1;Qi=Qr<a?a:b;Wp;Wi=Xg 0.,ss);Ys}Vi invK,invQ Yg[12],nr Yg;Yd Ut{Z9 v Hi n=Tq Qf[12];Ye{if(Xc[We<-1e6 Uh x=Xc[We-Q8*res[u]Xb t=Y1 11,n)Zr n==12&&x<=Qf[11])Zf Y6 t&&x>Qf[Pl)Qf[t]=Qf[Pl,Tu[t]=Tu[Pl,t--;Qf[t]=x;Tu[t]=u;n=Y1 12,n+1);}nr[v]=n;}}Vi layers;Vh Tg,Jt,recovery;Vh weightR,limitR,pruneR,K8;Ze array<ll,3>oldKey[24];Vi Ux;Vi tick,Bo;Vh caution;Vi dead Bz;Vi nextK,stepK;Z6 Yu turn(K0,Zh Ua&m,Zc Xp Y7 w.U6){Vp;Zd Wo*Pt(t,p,Y9*x)Qy,T6;Qq(p+y,Cf+y,p,Y9*x);Qq(p,t,Y9*y)Wo was=w.X9;w.X9+=Xp;Zc Xz=was?Pf[Vz]:0;ll o=Yn[Vz],r=Yx[Vz]Yz k=Vz;k<=Vy;k Hi v=Xx;Z4&z=data0[v];Vx=k;Yn[W1=o+=z.o;Yx[W1=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Xc[k]=w.U7[v];w.D[k]=b*La,Xg l,h));Pf[W1=Xz+=w.D[k]Pa w.X9 Y7!was)fill(Pf+1,Pf+Vz+1,0)Zr!was)fill(Pf+Vy+2,Pf+N+1,Xz);Vk Xp)Y0=Vy+2;k<=N;k++)Pf[k]+=Xp;}s.W6;}Ji Th;Ji Ll(K0,Zh Ua&m,Za room,Un,Zc Wh Y7 Wh==Ux)Th=Zp Zc Td=w.Vu(m);oldKey[Wh]={Lb,s.Gi,s.Ei};Z4 no=[]Wm{Yc}Xb v=Pn,m,Td,no)Zr v==w.X7)Yc room-=v*Zv;if(Wh==Ux H5 fee=J1 Yb x=V3(i),y=V3(j)Zr x<0||y<0)Zd 0. Cb Qu=Xg{fee(Vz-1,Qi),fee(Vy,Vz),fee(Qi-1,Jz)})Vl held=Zv*La,v)Zr room+Y1 held,.38*K8)+Xg Qu,0.)<-(.025*K8+.26*Jt))Yc}turn(s,w,m,v)Xb cuts[3]={Vz,Vz+Jz-Qi,Jz}Xb g=-1;Za low=1e5;Y0:cuts)if(k&&k<N Yb x=Zz[Pk,y=Xx Qp Vl z=Qo-.002*((e Q1*.001)-res[x]-Lh[y]Zr z<low)g=k,low=z;Vf g>0 Jj=Zz[g-1],v=Zz[g]Xb limit=Y1 J6[u],stepK)Xb n=Y1 invK,nr[v])Vl Z0=Wh?-Jt:0.,remain=Tq Bp=Wh?-Jt-limitR*K8:0.;Za ceiling=Wh?pruneR*K8:0.;Ua more,C4;Zc arg1=N,arg2=N;Zh Yr branch=Wh&&!Th;Za Xv=Z0,Qu=0.;Zc Ju=limit+n;Zc trials=Ju?nextK:B3 z0=0,Wq=1;Zc a0=Zz[g-1],b0=Zz[g];Zi Td=Zl[a0][b0]Yz t=0;t<trials;t+=2 Yb z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;Zc i=g,j=g;if(z<limit)j=Yi[Cz[u*24+z]Vo];Y4 i=Yi[Tu[z-limit]]+1;Zc Jr=Wq Zr++z0==Ju)z0=0,++Wq;if(i==j||i==j+1 Xu a=Y1 i,j),b=Xg i,j)Xb xi=i==g?a0:Pm,yi=i==g?b0:i==N?N:Us],xj=j==g?a0:j?Zz[j-1]:N,yj=j==g?b0:Zz[j];Zi one=Zl[xi][yj],two=Td+(i==g?Zl[xj][yj]:Zl[xi][yi]);ll po=Yn[i],pp=Yx[i],O2=Yn[j]-po,P2=Yx[j]-pp;Zc k0=i>j?Xg a+1,b-Jr):La,a-Jr),k1=i>j?Y1 b-1,a+Jr):Y1 N,b+Jr)Pr k=X3?k1:k0;if(k==a||k==b)Zf Ua h;Zc L=h.a=Y1 a,k),D=Xg b,k),C=h.b=a+b+k-L-D;h.c=D-Pe(L==Vz&&D-1==Vy&&C==cuts[1]Tt!w.U6&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8)Xu xk=k?Zz[Pk:N,yk=k<N?Xx:N;Zi A=one+Zl[xj][yk]+Zl[xk][yi],Z=two+Zl[xk][yk];h.dGi=Zc(A&Xh-Zc(Z&Xh;h.dEi=Zc(A Q1-Zc(Z Q1;h.dC=(Yn[k]-po)*P2-(Yx[k]-pp)*O2;Za
rem=room+h.dGi*.001*Z5-.000002*h.dEi-h.dC*Z3*Xy;Zc d=w.Vu(h)Zr rem+Zv*d<=Bp Xu p=Pn,h,d,Xm z){Zd rem<=Zv*z+Bp;}H2 p==w.X7||rem<=Zv*p+Bp Uh Kl=room+deltaF(s,h,1,Z3)Vl K9=Kl-Zv*p;if(K9<=Bp)Zf array<ll,3>Uf{Lb+h.dC,s.Gi+h.dGi,s.Ei+h.dEi}Xb ix=Wh;Y6 ix<=Ux&&oldKey[ix]!=Uf)ix++Zr ix<=Ux Tt K9>0 Y7!Y2,h))Zf turn(s,w,h,p);Ys}{Z4 weak=Xm x,Zc y Y7 x==N||y==N)Zd 0.;Za q=T8 Qp;Zd q-Qo+.002*((e Q1*.001);}Vl opt=Xg{weak(xi,yj),weak(xj,yk),weak(xk,yi)});K9+=Y1 ceiling,weightR*opt)Zr K9<=H7 Xu x=Zz[L],y=Zz[D-1]Zr tick-dead[x][y]<Bo)K9-=caution*K8;if(K9<=H7||!Y2,h)Tt K9>Z0 Y7 branch)C4=more,Xv=Z0,Qu=remain;Z0=K9;more=h;remain=Kl;arg1=x;arg2=y;}Vk h.a!=more.a||h.b!=more.b||h.c!=more.c){C4=h;Xv=K9;Qu=Kl;}Bp=Xg Bp,H7-ceiling);}}Vf more.b Y7 Ll(s,w,more,remain,Lw,Wh-1))Ys dead[arg1][arg2]=tick;if(C4.b&&!Th){Th=Kn if(Ll(s,w,C4,Qu,Lw,Wh-1))Ys}}}Ua inv;inv.a=Vz;inv.c=Vy;inv.b=cuts[1];inv.dC=-Ko;inv.dGi=-Jk;inv.dEi=-Jm;turn(s,w,inv,-v);Yc}Yp Survival{Zc H8=0,n Yg,X1 Yg;Yu Te(Yw){++H8 Qe Jj=Xx,v=V3(k+1)Zr n[u]&&X1[u]==v)n[u]++;Y4 n[u]=1,X1[u]=v;}}Za strength Y3 Ke n[a]&&X1[a]==b?Y1 1.,Za(n[a])/Xg H8,1)):0.;}}U9;Yp Trellis{using U64=Zu;Ze V2 M=3841,H=8192,K=12288,J=4096;Yp Arc{J8 v,Jd;Pd Front{Zc tail,Yt;Za score;Pd Set{U64 Uf;Zc head;ll Wa;U64 sig;Pd Map{Set Wt[M+1]Xb Yv=B3 Qs[H]={};X5 Wu[4][J],Yt[4][M+1];Yu Wv){Yv=0;memset(Qs,0,sizeof(Qs));memset(Wu,0,sizeof Wu)Wo slot(U64 x){Zn g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Y6 Qs[g]&&Wt[Qs[g]].Uf!=x)g=(g+1)&(H-1);Zd g Wo Ch(U64 x,U64 sig=0 Yb&i=Qs[slot(x)]Zr!i){i=++Yv;Wt[i]={x,-1,0,sig}Yz Ht<4;b++H5&w=Wu[b][(sig>>(b*12))&(J-1)];Yt[b][i]=w;w=i;}}Zd i;}}tables[2];Front line[2][K];Arc choice Yg[K];X5 p[M]Yg;U64 Uf[512],Q5[M],tag Yg,Ha[M]Xb n=B3 Bq=3840;Za Xz=0.283,Yt=Xz;Trellis(){RNG r(93979)Yz z=0;z<512;z++){Uf[z]=(Kh&~511ull)|z;if(z<505)tag[z]=Kh&~(U64(J-1)<<((z&3)*12));}}Yu save(Yw,Za Vc Y7 Vc<Yt||n>=Bq||n>=M-1)Zd;copy_n(J0,N,p[n++]);Yt+=(.985-Xz)/Bq;}Yu solve(Zk,Za Ti,Zc Wb=0,Za Z3=1.){copy_n(J0,N,p[n])Xb r=n+1-Wb;Wc(Q5,r,0);Wc(Ha,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->Wv);x->Wt[x->Ch(0)].head=0;u[0]={N,-1,0}Vl Wj=Kz;Za Z0=Wf;Zc end=-1,idx=-1;Za Wi=0;Z4 w=[&]Y3{Zi h=B8;Zd(h&Xh*Wj-(h Qz}Xb by[M]Qe Ps y->Wv)Yz j=0;j<r;j Hi v=p[j+Wb][k];Q5[j]^=Uf[v];Ha[j]^=tag[v];by[j]=y->Ch(Q5[j],Ha[j])Wo q=B3 ref=Xx,Q9=k?Zz[Pk:N;Wi+=w(Q9,ref)T3[k]*L5[ref]*Xy*Z3;Zb h=1;h<=x->Yv;h++){Set&Jc=x->Wt[h]Zr Jc.head<0)Zf Zb Ht<4;b++)Zb t=y->Wu[b][(Jc.sig>>(12*b))&(J-1)];t;t=y->Yt[b][t]){U64 Xp=Jc.Uf^y->Wt[t].Uf;Zc z=Xp&511 Zr(z&3)!=b||z>=N||Xp!=Uf[z]||lo[z]>k||hi[z]<k Uh Kl=-1e30;Zc arg Q2 i=Jc.head;i>=0;i=u[i].Yt Qh f=u[i].score+w(u[i].tail,z)Zr f>Kl)Kl=f,arg=i;}Kl-=Jc.Wa*L5[z]*Xy*Z3;Set&to=y->Wt[t];to.Wa=Jc.Wa+O[z]Zr q>=K)Zf choice[k][q]={(J8)z,(J8)arg};v[q]={z,to.head,Kl};to.head=q;if(t==by[r-1]Yb X1=k+1<N?Zz[W1:N;Za f=Kl-Wi+w(z,X1)-w(ref,X1)Zr f>Z0)Z0=f,end=k,idx=q;}++q;}Vf!q)Xk Qg(Kg;Qg(x,y)Pa end<0)Zd;Z4 Ci=Zz;Y0=end;k>=0;k--H5 a=choice[k][idx];idx=a.Jd;Ci[k]=a.v;Vf X4(Ci)&&scoreF(Ci)>s.F()+Wf Y7 fullCost(Ci)<=B)s.Wv Ci),Yj Vk Z3<2.5&&Zw<Ti)solve(s,Ti,Wb,Z3==1.?1.5:2.5);}}};Ze Trellis net;Yp Flow{Zu known Yg[8]={};X5 Jd Yg={},Li Yg={}Xb periods=Tq turn=1.,nov=1.,response=1.,switched=-1.;Yu observe(Yw,Za Xq Yb dif=0,Ch=0,dist=0 Qe Jj=Xx,v=k==H4?N:Zz[W1;Zu&Qs=known[u][v/64],h=Qb(v&63);dif+=v!=Jd[u];Ch+=!(Qs&h);Qs|=h;dist+=Y1 12,abs(Li[u]-k));Li[u]=k;Jd[u]=v;Vf++periods==1)Zd;Za z=dif+.03*N;turn+=.2*Ck(dif)/N-turn);nov+=.2
*(Ch/z-nov)Vl movement=V6 dist/(9.*z)-(1.23-.46*Xq),-.55,.55);response=exp(0.5625*movement)Vl detect=nov;if(switched<0&&Xq<Tg&&Xq>=.18&&detect<0.07){switched=Xq;Tg=Xq;}}}K2;Yp Pivot{Zc mode=1,extent=12,outer=5;Zc every=2048,C2=5;Za heat=.35,Xz=.28;Yp Option{ll Xa;Za Uf;Zc cut,K9,risk,Xp;Pd List{Option a[16]Xb n,edge;Yu put(Option q Yb j=n++;Y6 j&&a[j-1].Uf<q.Uf)a[j]=a[j-1],--j;a[j]=q;}Pd Pick{Ua m;Zc mid=0,Xp=Tq Xo=0,Uf=0;};Vh jitter(Za amp,Zn C1,Zc u,W4 amp*Bn[((C1^Zn(u*509+v))*0x9e3779b9u)H3];}Yr choose(Yw,Zh Zo&w,Zc h,Un,Za Ws,Za scatter,Zn C1,Pick&Ci){List X2[41],Xf[41]Xb sizes[2]={};Vj Wj=Kz;Zh Yr clean=Bb+s.G>=1.;Ub f=Zz[h-1],t=Zz[h];Zn Bi=Zl[f][t]Pr n=X3?N-h:h;Z4 groups=X3?Xf:X2;Zb Je=0;Je<=Y1 n-1,extent);Je Hi i=X3?h+Je:h-Je;Zc u=X3?Us]:Pm Zr Wz(u,h-1+X3)>8||(!Je&&mode==2))Zf Z4&q=groups[sizes[X3]];q.n=0;q.edge=u Zr!Je)q.put({0,0,h,0,0,0});Y4 Zb Wq=1;Wq<=Y1 n-Je,outer);Wq Hi c=X3?i+Wq:i-Wq;Ua m;Vz=X3?h:c;Qi=i;Vy=(X3?c:h)-1 Zr!Y2,m))Xk Zc Xp=Pn,m,w.Vu(m),[]Wm{Yc}H2 Xp==w.X7 Xu p=c?Zz[c-1]:N,d=c<N?Zz[c]:N;Zn Td=Zl[p][d]+Zl[Pm][Us]];Zn Lj=X3?Zl[p][t]+Zl[Pm][d]:Zl[p][Us]]+Zl[f][d]Xb g=Zc(Lj&Xh-Zc(Td&Xh,r=Zc(Lj Q1-Zc(Td Q1;ll money=(Yn[Jz]T3 H6*(Yx[i]By[Vz])-(Yx[Jz]By H6*(Yn[i]T3[Vz]);q.put({money,g*Wj-r*.000002-money*Z3*Xy-Xp*Zv,c,g,r,Xp})Pa q.n)++sizes[X3];}}Zb Ud<sizes[0];a++)Zb Ht<sizes[1];b++H5&x=X2[a];Z4&y=Xf[b]Xb u=x.edge,v=y.edge Zr(u==f&&v==t)||(mode==3&&u!=f&&v!=t))Zf Zn e=Zl[We Xb g=Zc(e&Xh-Zc(Bi&Xh,r=Zc(e Q1-Zc(Bi Q1 Vl C5=g*Wj-r*.000002+Ws;Za noise=jitter(scatter,C1,Kg Vl Q4-1.e-12;Ya<x.n;i++H5&l=x.a[i]Zr clean&&l.Uf+y.a[0].Uf<cutoff)Xk Xi<y.n;j++H5&z=y.a[j]Zr clean&&l.Uf+z.Uf<cutoff)Xk Ua m;Vz=l.cut;Vy=z.cut-1;Qi=Kp+1;m.j=Vx;Jk=g+l.K9+z.K9;Jm=r+l.risk+z.risk;Ko=l.Xa+z.Xa;Zc Xp=l.Xp+z.Xp;Za d=Ue,1,Z3)-Zv*Xp;if(d+Ws<=0 Uh X9=d+Ws+noise;if(X9>Ci.Uf)Ci={m,h,Xp,d,X9},Q4-1.e-12;}}}Zd Ci.mid!=0;Cj apply(K0,Zh Pick&Ci H5&m=Ci.m;Zc h=Ci.mid;Z4 b=Lv Zr Qi<h)rotate(b+Vz,b+Qi,b+h)Zr m.j>h)rotate(b+h,b+m.j,b+Jz);T7 s.W6;w.Te(s,m,Ci.Xp);}Yr drive(K0,RNG&r,Za Uq,Un Yb h=1+Uz(H4)Zr Wr&&Uz(8)<C2)h=Y1 H4,Yi[T5]+1);Pick a;Zn C1=Kh Zr!choose(s,w,h,Lw,coins[C1&4095]/Uq,heat/Uq,C1,a))Yc apply(s,w,a)Zr!w.X9)Yj Ys}};Yd refreshValues(Yw){Zb Ud<N;++a){B6=-1e9;Zb c:X6[a])B6=Xg B6,sv(a,c)*Z5 Uu(a,c)-Tc*Lh[c]);}Cj mirror(K0,Zn Zs){Bd=!Bd;Qg(O,L5);Qg(V9,K1);Qg(L6,L7);Tf(topo.Ym,topo.Ql);Vv Yb l=lo[i];lo[i]=H4-hi[i];hi[i]=H4-l;Cc};Qg(res[i],Lh H6;xc[i]=0;Xi<i;j++){Qg(SR[i*N+j],SR[j*N+i]);Qg(Lk[W5,Lk[j]H6;Qg(tax[W5,tax[j]H6;Qg(Xc[W5,Xc[j]H6;Qg(dead[W5,dead[j]H6;}}Zb t=0;t<Qm;t Hi a Yg;Wc(a,N,-1);Yf Yb Q0[t]Zr v>=0)a[v]=u;}Ye Y5.Yt[u][t]=a[u];}Y5.B4;Z4 flip=[&](Zq&x){Tf(x.p.Ym,x.p.Ql);x.W7(0,H4);};Qg(V1,Uk)Zr U9.H8){Survival tmp{};tmp.H8=U9.H8;Wc(tmp.X1,N,-1)V8 a Hi b=U9.X1[a]Zr b>=0)tmp.X1[b]=a,tmp.n[b]=U9.n[a];}U9=tmp;Vf K2.periods Yb Td Yg;Wc(Td,N,N)V8 a++){Td[K2.Jd[a]]=a;K2.Li[a]=H4-K2.Li[a];}copy_n(Td,N,K2.Jd)V8 a++){K2.known[a][N/64]&=~(Qb(N%64))Yz Ht<a;b++H5&x=K2.known[a][b/64];Z4&y=K2.known[b][a/64]Zr((x>>(b%64))^(y>>(a%64)))&1)x^=Qb(b%64),y^=Qb(a%64);}}}flip(s);flip(K7);w.Wv s)Qe)Pf[W1=Pf[k]+w.D[k];Ya<Hm;i++)Tf(net.p[i],net.p[i]+N)Xb lower Yg,upper Yg;Yf Yb a=Kf,b=Qj Yz v:V9[u])a=Xg a,Vx+1)Yz U2)b=Y1 b,Vx-1);lower[u]=a;upper[u]=b;}Vj local=.47,dis=.65,Xa=.72;Ye V7(Xc[We>-100. Yb i=Kp,j=Vx;Z4 penalty=Xm a,C9,Zc d Yb Qr=k-(d<k)Vl charge=Za((Yn[k]T3[d])*L5[a]-(Yx[k]By[d])*O[a])*Xy;Zc Jr=La,Xg lower[a]-Qr,Qr-upper[a]));Zd Xa*V6 charge,-.4*K8,2.*K8)+dis
*K8*Y1 1.,.24*Jr);}Vl fee=Y1 penalty(u,j,i),penalty(v,T4,j));Xc[We=sv(Kg*Z5-Ky(Kg-.075*Tr-local*(fee+K8*.55*abs(i-j)/N);}Jp;J3;}Ze V2 archEvery=32,archLen=5;Ze constexpr Za archStart=.29,archHeat=1.3;Ji arch(K0,RNG&r,Za Uq,Un Jj=Uz(N)Zr Wr&&Uz(3)Lm)u=T5 Xb v=Lx[Uz(32)]Vo;if(Uz(3)Lm&&nr[u]){v=u;u=Tu[Uz(Y1 nr[v],5))]Wo b=Kp+1,c=Vx Zr b+2>c)Lp l=Y1 b,1+Uz(archLen)),q=Y1 N-c,1+Uz(archLen)H2 Uz(2))l=Uk[u]Zr Uz(2))q=V1[v]Xb a=b-l,d=c+q;if(a<0||d>N)Lp lo0=Xg{b+1,Kf-4,V4-5}),hi0=Y1{c-1,Qj+6,Vs+5}H2 hi0<lo0)Yc ll L=Uo,R=Yn[d]T3[c],P=Uv,Q=Yx[d]By[c]Xb V5[d-1],i=a?Zz[a-1]:N,j=d==N?N:Zz[d],f=Zz[b],t=Zz[c-1];Zn Ch=Zl[i][f]+Zl[t][j]+Zl[We;Zn sub=Zl[i][x]+Zl[u][f]+Zl[t][v]+Zl[y][j]Vl temp=archHeat/Uq;Za Z0=0;Pivot::Pick Ci;Zb h=lo0;h<=hi0;h Hi k=Zz[h-1],z=Zz[h];Zn A=Ch+Zl[k][x]+Zl[y][z],B0=sub+Zl[k][z];Ua m;Tv=b;m.j=c;Vy=d-1;Jk=Zc(A&Xh-Zc(B0&Xh;Jm=Zc(A Q1-Zc(B0 Q1;Ko=(Yn[h]T3[b])*P-(Yx[h]By[b])*L+(Yx[c]By[h])*R-(Yn[c]T3[h])*Q;Za Qu=coins[Kh&4095]*temp;Za raw=Jk*Kz-Jm*2.e-6-Ko*Z3*Xy+Qu;if(raw+Zv*w.Vu(m)<=Z0)Zf Ua p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;Z4 no=[]Wm{Yc}Xb X2=Pn,p,w.Vu(p),no)Zr X2==w.X7 Xu Xf=Pn,p2,w.Vu(p2),no)Zr Xf==w.X7 Uh Xp=Ue,1,Z3)+Qu-Zv*(X2+Xf)Zr Xp<=Z0||!Y2,p)||!Y2,p2))Zf Z0=Xp;Ci={m,h,X2+Xf,Xp,Xp}Pa!Ci.mid)Yc Pivot::apply(s,w,Ci)Zr!w.X9)Yj Ys}Yp Drift{J8 lag[32]Yg;Zc at=Tq ema=-1;Za observe(Yw,Zc n,Za goal,Zc Ks,Za Tj,Za Q8 Yb different=0,index=at++%n;Vv Jj=Us],v=V3(T4);different+=lag[index][u]!=v;lag[index][u]=v;Vf at<=n)Zd 1.;Za Br=(different+.05*N)/(Ks+.05*N)Vl ref=(N*(1.-exp(-Tj*8192*n*.46/N))+.05*N)/(goal+.05*N)Vl rel=V6 Br/ref,.35,2.5)Zr ema<0)ema=rel;ema+=.17*(rel-ema);Zd pow(ema,Q8);}}drift;Yd anneal(Zk,X8,Lo,Za heat=Uj,Za mu0=Bc Y7 heat>.5&&N>=50)K6(Qn+s.G));Vj curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;Ub mode=1,Yy=4,C2=6;Vj factor=2.09,initprice=0.71,pEnd=0.747;scan=2;term=.6;Za qq=1./Ta;Js=29000/(qq*100+.002);U3){xc[i]=0;Xi<N;++j)Lk[W5=Zc(Js*(qq*sv(i,j)-Ky(i,j)));}Js*=Xy;Vj live=0.874,kept=1.4,rho=.27,K4=.05;Za ema=-1;Zc hist Yg;Vv)hist[Us]]=V3(T4);Ub chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Za&d:Bn Qh u=(Zt(1048576)+.5)/1048576.;d=-log(-log(u));}weightR=.9;limitR=.5;pruneR=.7;K8=Up;layers=7;recovery=2.18;nextK=24;stepK=4;Tg=.34;Vj grantW=0.76,gateW=1,radiusW=1.5;Ub freq=8;caution=.6;Bo=17;Vj lose=2.52;invK=stepK;if(invK&&N>=50)Ut Vl Xq=0;Vj ramp=lose*1.875,pivot=.018;Ub liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Ya<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP=5;conf=1.5;Q9=.06;rent=.05;Zh Yr adapt=N>=20,Xr=heat>0.5;if(Xr){Qm=Y5.slot=0;Wc(V1,N,1);Wc(Uk,N,1);}Za Vg=0.001+38.0*Y1 0.01,Z5)Vl T0=adapt?Vg*(Xr?0.38:0.135):heat*C3(s,Vb,1)Vl Tend=adapt?Vg*0.055:T0*1e-4;Za Uq=Uj/T0,adj=Bc;long X1=Tq Xz=Zw,invDur=Uj/Xg 1e-9,Z2-Xz);Yj long Vw=0,Vd=0;Zo H1;Zq peak;Za Hb=-Z8;Zc arcs=0 Zj Zh Z4&Qs:K1)arcs+=Zc(Qs Yl);Zh Zn Zs=N<50?0u:(4*arcs<N?6:13);Ub fq=15-mode;if(Zs)initQ(Zs);Yr H9=Hn&&Lb<=B;if(H9){Wc(H1.U7,N,4);H1.Wv s);H1.U6=Kn Ye if(Kf||Qj!=H4)H1.U6=Zp}Za control=Uj;Zc Wk=0;Vj extra=(Hn)?initialExtraPrice(s):Bc;Za Zv=Bc,Z3=Uj;Z4 Tk=[&](){H9=Zp if(!W0)Zd;Z4 p=Q6(Zz)Zr X4(p)&&Uw<=B)s.Wv p);Y4 s=K7;W0=0;Yj}Vl Jv=.625;Za Tl=.45;Za wave=.34,wake=B3 pairA Yg,pairB Yg,paid Yg,np=0;Z4 clearWave=[&](Y7!Jb)Zd;Ya<np;i Hi a=pairA[i],b=pairB[i];SR[a*N+b]-=Zn(paid H6<<17;B8-=Zn(paid H6<<19;}Jb=Zp np=0;L4.T2 H2!W0)Yj};constexpr Za sens=.92,goalTune=1.1,startLag=.28;V2 tau=15;Ze Pivot
dual;RNG pivotRng(Vb.s^0xabb195c18ULL)Zj;;Vd++Y7(Vd&255)Lm Qh t=Zw;tick=1+Bo+Zc(Vd>>10)L3*invDur;Xq=Vc;if(Jb&&(Vc>=wake||Vc>=Tl||Vc>=Jv||Vc>=.965))clearWave(H2 H9&&!Jb&&Vc>=wave&&Vc<.925&&Vc+.01<Tl&&Vc+.009<Jv){wave=Vc+.036;wake=Vc+.007;Zc amount=V6 Zc(1.8e6/Uq),60,520)Yz k=1;k<N;k Hi a=Zz[Pk,b=Xx Zr Bk[a]<8||pivotRng.Z1(10)Uh Cy=res[a]+Lh[b]-B7+Ky(W2 Zr Cy<-.55*K8)Zf pairA[np]=a;pairB[np]=b;paid[np++]=amount;SR[a*N+b]+=Zn(amount)<<17;B8+=Zn(amount)<<19;}Jb=Kn L4.T2)Pa H9&&Vc>=Tl&&Vc<.956&&!(Vd&16383)){Tl+=.25;mirror(s,H1,Zs);Hb=-1e20;Z4 invert=[](Z4 Qs Yb Jd Yg;Wc(Jd,N,-1);Vv)if(Qs[i]>=0)Jd[Qs[i]]=i;copy_n(Jd,N,Qs);};invert(hist);Yk<Y1 tau,drift.at);k++)invert(drift.lag[k])Pa H9&&Vc>=archStart&&!(Vd&(archEvery-1)))Xi<Xg 1,256/archEvery);j++)Vw+=arch(s,H1,Vb,Uq,Lw)Zr H9&&dual.mode&&Vc>=dual.Xz&&Vc<.982&&!(Vd&(dual.every-1))&&dual.drive(s,H1,pivotRng,Uq,Lw))++Vw;if(Hn&&Vc>=.08+U9.H8*.15)U9.Te(s)Zr Hn&&!(Vd&16383))K2.observe(s,Vc)Zr Hn Y7!Hm&&Vc>=net.Yt){K6(Z5);Jp;}net.save(s,Vc)Pa Hn&&Vc>=Jv&&Vc<.975&&!U1){Jv+=.085;Zq b=K7;Za f=U5;net.solve(b,Z2,La,Hm-960)H2 U5>f+Wf&&U5-s.F()+Zv*W0>(Z3-1)*(K7.Xa-Lb)*Xy){s=K7;if(H9){W0=0;H1.Wv s);}}Vf N>=20&&(Vd&16383)Lm Y7!Vd||(Vd&Ve==0)J3;Vf Zs Y7 Co)updateCoalitions(s,Vb)Zr Xr&&(Vd&4095)Lm Qh f=s.F(H2 f>Hb){peak=s;Hb=f;Vf(Vd&Ve==0){Y5.save(peak);Hb=-Z8;}Vf(Vd&511)Lm Jj=Jl Vd>>8)%N);rerank(s,u);rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,Zs);fillQ((u+1)%N,Zs)Pa Xr)Z3=Uj+initprice*extra*Xg Bc,Uj-Vc/pEnd);Vk mu0>Bc)Z3=Uj+mu0*Xg Bc,Uj-1.2*Vc)Pa H9 Qh u=Vc/stopsoft;if(u>=Uj)Tk();Y4{if(Vd&&!W0)++Wk;if(Vd&&Co){control=V6 control*exp(.10*(CH*.18-Wk/32.0)),.04,4.0);Wk=0 Zr!H1.U6&&(Vd Vo)Lm)H1.adjust(s);}Zv=Vg*.075*.25*control*pow(2.0/.075,u*u);}Vf adapt&&Vd&&Co Qh rate=(Vw-X1)/8192.0;Za decay=Zs&&Xr?fade:0.01;Za Tj=factor*(Zs?1.2:Uj)*(Xr?0.019:0.003)*pow(decay,Vc*(1+curve*(1-Vc))*cooldown)Xb changes=0;Vv Yb&h=hist[Us]],v=V3(T4);changes+=h!=v;h=v;}Za goal=N*(1-exp(-kept*Tj*8192/N))Vl Br=changes/(goal+.02)Zr Hn){Br*=K2.response;if(Vc>=startLag)Br*=goalTune*drift.observe(s,tau,goal,changes,Tj,sens)Pa ema<0)ema=Br;ema+=(Br-ema)*rho;Za step=V6-K4*log(.025+live*ema+(1-live)*rate/(Tj+1e-6)),-.06,.06);adj=V6 adj+step,-1.8,Uj);X1=Vw;}Uq=Uj/(T0*pow(Tend/T0,Vc)*exp(adj));}Jt=recovery/Uq;Ua m;Za Wi=-Pe(Zs&&Vd%GRate==0 Y7!heatBath(J2,Uq,Z3,H9?Zv:0,Wi))Zf}Vk Zs&&(Vb.s>>60)<(Zn)mode Y7!((Vb.s&7)?braid(J2,Yy,C2):four(J2,Yy,C2)))Zf}Vk Zs&&Jl Vb.s>>60))<mode+fq Y7 Wm(Vb.s>>48&15)<chance Y7!fan(J2,Uq,Lw*Y1 10,W0),Wi))Zf}Vk!quick(J2))Zf}Vk!propose(J2,Zs)Uh d=Ue,1,Z3)Zr H9 Yb Td=H1.Vu(m)Vl Ws=H0;Z4 rescue=[&]Ck bump Y7 Xw||Xq<pivot)Zd;Za grant=Ws*(lose+Xq*Xq*ramp)Zr Xq>=Tg+.01&&d+grant<=bump&&Jl Vb.s>>34)&15)<freq Y7 d+grant+radiusW*K8<=bump)Zd;Z4 Cy=[&]Y3{if(a<0||b>=N)Zd 0.;Zc V5[b]Cb opt=Xg{Cy(Vz-1,Qi),Cy(Vy,Vz),Cy(Qi-1,Jz)});grant=gateW*grant+grantW*opt;Vf d+grant>bump&&Y2,m)){Yp Hit{Zn Uf;Zc when;Za Ws;};Ze Hit table[32768];Zn Uf=(Zz[Vz]*509u+Zz[Qi])*509u+Zz[Vy];Uf=Uf*509u+Zz[Qi-1];Hit&e=table[(Uf*2654435761u)>>17]Zr e.Uf==Uf&&Vw-e.when<425&&Ws<e.Ws+.15/Uq)Zd;Ux=Xq>=Tg?layers:Pc(Ll(s,H1,m,d+Ws,Lw,Ux)){++Vw Zr!W0)Yj}Y4 e={Uf,Zc(Vw),Ws};}}Zr d+Ws+Zv*Td<=0){rescue(0);Zf}Z4 U8=Xm x){Zd d+Ws<=Zv*x;}Xb Xp=H1.Vm(s,m,Td,U8)Zr Xp==Zo::X7||U8(Xp)Y7!Xw&&Xq>=pivot Yb z0=Zz[Vz],z1=Zz[Qi]Xb pay=H1.U6?0:H1.Xc[Vz]*H1.Xd(z0,Vz+Jz-Qi)+H1.Xc[Qi]*H1.Xd(z1,Vz);rescue(Zv*(pay-Td));}Zf Vf!(Xw==2?fourPrec(W3:Xw?K5(W3:Y2,m))Y7!Xw&&Zc(Vb.s>>
50&15)<liftR&&lift(s,m,H1,Ws,Lw,Vb)){Vw++Zr!W0)Yj}Zf Vf!Xw)turn(s,H1,m,Xp);Y4{Vp;H1.Te(s,m,Xp);}}Y4{if(d<0&&d+(H0)<=0 Tt!Ja(W3)Zf Vp;}Vw++Zr!W0&&(d>0||H9||Z3!=Uj)&&Lb<=B)Yj}clearWave();Tk();Yj Wr=0;}Ze uint16_t J9 Bz;Vi Vn=0;Yd buildNetEdges(Y7!Hm){Vn=0;Zd;}U3)memset(J9[i],0,sizeof(uint16_t)*N)Yz r=0;r<Hm;++r){Zh X5*Qs=net.p[r];Yk+1<Hp)J9[Qs[k]][Qs[W1]++;}Vn=Hm;}Ln Ka Y3{if(a<0||b<0||a>=N||b>=N||!Vn)Zd Bc;Zd Y1 Uj,Za(J9[a][b])/Vn);}Yp Band{using U64=Zu;Yp Km{U64 a,b;Km operator&(Km x)Ke{a&x.a,b&x.b};}Km operator|(Km x)Ke{a|x.a,b|x.b};}Yu mark(C9){Po|=Qb(k&63);}Yu del(C9){Po&=~(Qb(k&63))Wo Wu()Ke a?Xn(a):64+Xn(b)Wo pop(Y7 a Yb i=Xn(a);a&=a-1;Zd i Wo i=Xn(b)+64;b&=b-1;Zd i;}Yr has(C9)Ke(Po>>(k&63))&1 Wo Yv()Ke Bs(a)+Bs(b);}operator Yr()Ke a||b;}};Ze Km Y8(Zc i){Zd{i<64?(Qb i)-1:Hj,i<=64?0ULL:(Qb(i-64))-1};}Ze V2 M=128,H=1<<16,W=1024,K=24;Yp Job{Zc at,to,early,late,Jc,X1,Wq,Z2;ll o,p;Km V9,pref;Pd Line{Km rem,due;Zc tm,X1;Zn hash;Za Xo;Pd Ed{Za raw,f;Zn code;Zc src;J8 Kb;Pd Back{J8 father,Kb;}Xb Yy=244,degree=15,Ju=112,cap=6;Za W8=1.;Za fee=0.188,noise=.044,alpha0=.24,disp=.12;Zc cutbin[W*(K+8)]Vl margin=.11,bins=126;Za noise0[4096]Vl wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Yg={}Xb tries=5,land=2;Za breadth=1.04,capRange=.6,wide=1.4;Hs>select(B5 Yb n=Y1{N,126,Ju/2+Zt(Ju)}H2 Qd>=chance Yb Xz=Zt(N-n+1)Zr Zt(5)Lm)Xz=Zt(2)?0:N-n;Wc(brk,N,1);Zd{Xz,Xz+n}Wo Yv=Y1 land,(n+10)/11)Vl Hc=Up,cash Yg,Kl Yg;Zc Kt Yg,C5[2]Xb X2=N,Xf Q2 i=1;i<N;i Hi a=Pm,b=Us]Vl ev=B7-Ky(W2;cash[i]=(ev-grip*(res[a]+Lh[b]))/Hc+mix*(Vn?Ka(W2:U9.strength(W2);Kt[i-1]=i;}cash[0]=.5;Za g=1.e6;Zc Wu=Zt(N),Xv=Zt(N)Yz r=0;r<tries;r Hi i=1+Zt(H4),a=Pm Xb num=Y1 J6[a],14)Zr!num Xu u=X6[a][Zt(num)]Xb j=Kp Zr!j||abs(j-i)<n/6||abs(j-i)>capRange*N Uh b=cash[i]+cash[j]+(res[a]+Lh[u]-sv(a,u)*Z5+Ky(a,u))/Hc;if(b<g)Wu=i,Xv=j,g=b;}C5[0]=Wu;C5[1]=Xv;Za fuzz=wobble*(.5+Qd)Vl w=wide*Y1 N,Xg n,Zc(n*(1+Qd))))Yz i=1;i<N;++i Yb d=N;Xi<Yv;j++)d=Y1 d,abs(i-C5[j]))Vl z=(d*Yv-.42*n)/w;Za near=z;Kl[i]=near+breadth*cash[i]-fuzz*Bn[Va Vo];brk[i-1]=0;}J7(Kt,Kt+n-1,Kt+H4,[&]Y3{Zd Kl[a]<Kl[b];});Yk<n-1;k Hi i=Kt[k];X2=Y1 i,X2);Xf=Xg i,Xf);brk[i-1]=1;}X2=La,X2-1);Xf=Y1 N,Xf+1)Zr X2<n/6)X2=Pc(N-Xf<n/6)Xf=N;Zd{X2,Xf}Wo Hd=0,tab[H]={},loc[H],own Yg,Jf[M],Ul;Zn Uf[M]Vl Xo[M][M],share[M],Q9[M],Wj,Hc;ll po[M],pp[M]Xb pi[M];Job Kb[M];Ed C0[W*(K+8)];Line X0[W],after[W];Back route[M][W];Band(){RNG gen(212733)Zj Z4&x:Uf)x=gen.Yt();}Za w Y3 Zh{Zi e=B8;Zd(e&Xh*Wj-(e Qz}Yu prepare(B5,Zc l,Zc r,Yr T1){Hc=Up;Wj=Kz;Zc m=0;Wc(own,N,-1)Yz i=l;i<r;Yb j=T4;Y6 j<r&&!brk[j-1])++j;Job&z=Kb[m++];z.at=i;z.to=j;i=j;}Ul=m;if(T1)Tf(Kb,Kb+m);po[0]=pp[0]=pi[0]=0;Ya<m;i++H5&z=Kb[i]Xb a=z.at,b=z.to;Zc low=0,Hb=N;Wn Jj=Xx;own[u]=i;low=Xg low,Kf-k+a);Hb=Y1 Hb,Qj-k+a);}z.Wq=b-a;z.early=T1?r-Hb-z.Wq:low-l;z.late=T1?r-low-z.Wq:Hb-l;z.o=Uo;z.p=Uv Zr T1)Qg(z.o,z.p);z.Jc=Zz[T1?b-1:a];z.X1=Zz[T1?a:b-1];po[T4]=po[i]+z.o;pp[T4]=pp[i]+z.p;pi[T4]=pi[i]+z.Wq;Jf[i]=i;}sort(Jf,Jf+m,J1){Zd Kb[i].late<Kb[j].late;});Ya<m;i++)Kb[Jf[i]].Z2=i;Zc Vu=l?Zz[l-1]:N,Yt=r<N?Zz[r]:N;Kb[m].X1=T1?Yt:Vu;Kb[m].Jc=T1?Vu:Yt;Z4 arc=[&]Y3{Zd T1?w(b,a):w(W2;}Yz Ud<=m;a++Jj=Kb[a].X1,b=a==m?0:a+1,v=Kb[b].Jc;Za z=arc(Kg;Q9[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(T1?Lh[u]-res[v]:res[u]-Lh[v]))+alpha0*(T1?Lh[u]:res[u]));}Ya<=m;i++){Job&d=Kb[i];d.pref={};d.V9={}Zr i<m)Y0=d.at;k<d.to;k Hi v=Xx Yz a:(T1?K1[v]:Cm)Lr own[a]>=0&&own[a]!=i)d.V9.mark(own[a]);}Za Qf[K]Xb nn=0,ind
[K]Xb k=i==m?0:T4;Xi<=m;j++Qh Vm=arc(d.X1,Kb[j].Jc)-Q9[j]+share[j?j-1:m]-share[i];Xo[W5=Vm/Hc;if(Vn&&j!=m&&j!=i&&j!=k Qh ns=T1?Ka(Kb[j].Jc,d.X1):Ka(d.X1,Kb[j].Jc)Zr ns>0.01)Vm+=0.12*Hc*ns;Vf j==m||j==i||j==k Uh z=Vm-disp*Hc*(.014*abs(pi[k]-pi[j])+.2*Y1 4,Xg{0,Kb[j].early-pi[k],pi[k]-Kb[j].late}))H2 nn==degree&&Qf[nn-1]>=z Xu t=Y1 nn,degree-1);Y6 t&&Qf[Pl<z)Qf[t]=Qf[Pl,ind[t]=ind[Pl,--t;Qf[t]=z;ind[t]=j;nn=Y1 nn+1,degree);}Xi<nn;j++)d.pref.mark(ind[j]);}}Yu scan(Zk,X8,Zc l,Zc r,Yr T1,Za Ti){prepare(s,Vb,l,r,T1)Xb m=Ul;Line*x=X0,*y=after;x[0]={Y8(m),Y8(m),0,m,0,0}Xb n=1,Z0=-1,ix=Tq Hb=1.e-12,low=-1.;Zc owner=0,id0=-1;Za ev=fee*Hc*(.4+1.2*Qd),eta=noise*Hc*1.7*Qd Vl inv=W8*Xy/Hc;ev/=Hc;eta/=Hc;Ya<4096;i++)noise0[i]=eta*Bn[Va Vo];Yk<m&&n;k++Ps Zc num=0;Hd++Xb C6[256]={}Vl floor=low-margin;Km suffix={~Y8(k+1).a&Y8(m).a,~Y8(k+1).b&Y8(m).b}Yz j=0;j<n;j++H5&t=x[j];Km a=t.rem;Zc w=Jf[t.due.Wu()],expires=Kb[w].late,at=t.tm;if(expires<at Xu v=t.X1;Km heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Xb gaps=heads.Yv();Km Ku=(heads|Kb[v].pref)&a;Zc Bi=heads.Wu(H2 Bi+1<m&&a.has(Bi+1))Ku.mark(Bi+1)Zr expires==at)Ku={},Ku.mark(w);Y6 Ku Yb i=Ku.pop();Z4&z=Kb[i]Zr z.early>at||z.late<at||(i!=w&&expires<at+z.Wq)||(z.V9&a)Xu g=gaps+Zc(i&&a.has(i-1))+Zc(a.has(T4))-Pe(g>cap)Zf ll C=Pc(i!=Bi){Km b=a&Y8(i);Y6 b Jj=b.Wu()Xb e;if(u<64){U64 Q5=(~b.a)&(Hj<<u)Zr Q5){e=Xn(Q5);b.a&=(Hj<<e)Lt{e=64;b.a=0;}}Y4{U64 Q5=(~b.b)&(Hj<<(u-64));e=64+Xn(Q5);b.b&=(Hj<<(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Za d=t.Xo+Xo[v][i]-C*inv;Km tail=a;tail.del(i)Zr tail.a==suffix.a&&tail.b==suffix.b Qh Xa=d+Xo[i][W1 Zr Xa>Hb)Hb=Xa,Z0=k,owner=j,id0=i;}Zn h=t.hash^Uf[i]Xb b=(h+Uf[i]*13585u)H3;Za fit=d-ev*g+noise0[Va&4095]Zr fit<floor&&n>Yy/2&&h!=0 Xu e;if(tab[b]==Hd&&C0[loc[b]].code==h&&C0[loc[b]].Kb==i){e=loc[b]Zr d<=C0[e].raw)Zf C6[cutbin[e]]--Lt tab[b]=Hd,loc[b]=e=num++Xb bin=84+Zc(V6(fit-low)*bins,-84.,171.));C6[bin]++;cutbin[e]=bin;C0[e]={d,fit,h,j,(J8)i};}}Zc cap=Yy,He=255;Y6 He>0&&cap>C6[He])cap-=C6[He--]Zr num>=Yy)low+=(He-84)/bins;Y4 low=Xg-2.5,low-.2);n Q2 Ud<num&&n<Yy;a Hi b=cutbin[a]Zr b<He||(b==He&&--cap<0)Xu j=n++;Z4&c=C0[a]Xb i=c.Kb;Z4&z=Kb[i];Z4&t=y[j];t=x[c.src];route[k][j]={(J8)c.src,(J8)i};t.Xo=c.raw;t.rem.del(i);t.due.del(z.Z2);t.tm+=z.Wq;t.X1=i;t.hash=c.code;}Qg(x,y)Pa Z0>=0 Yb ids[M];ids[Z0]=id0;ix=owner;Y0=Z0-1;k>=0;k--H5 z=route[k][ix];ids[k]=z.Kb;ix=z.father;}Z4 p=Zz;Zc a=T1?r-pi[Z0+1]:l;Yk<=Z0;k++H5&z=Kb[ids[T1?Z0-k:k]]Yz j=z.at;j<z.to;j++)p[a++]=Zz[j]Pa!X4(p))Zd;if(Uw>B)W8=Y1 32.,W8*1.35);Y4{W8=Xg 1.,W8*.91)Zr scoreF(p)>s.F()+1.e-12)s.Wv p),Yj}}}Yu apply(Zk,X8,Za Ti){Y6 Zw<Ti H5[l,r]=select(s,Vb)Xb a=r-l;scan(s,Vb,l,l+a,Zt(2),Ti);}}};Yd polish(Zk,Lo){Z7>firstSucc(N),lastPred(N);Yr Hf=Kn Y6 Hf&&Zw<Z2){Hf=Zp Zb Ud<N&&Zw<Z2;a++)Zb Wq=1;Wq<=4;Wq++)Zb dir=0;dir<2;dir++)Zb d=1;d<N;d++){Ua m;Xw=Pc(dir==0){Tv=a+Wq;Vy=Qi+d-1 Lt{Qi=a;Vy=a+Wq-1;Vz=a-d;Vf Vz<0||Vy>=N||Qi>Vy)Xk Wp Zr Ue,1)>Wf&&Ja(W3){Vp;Hf=Kn}Vf Pg)Xk U3 Yb fs=N,lp=-1;Bx:K1[Us]])fs=Y1 fs,Vx)Yz u:V9[Us]])lp=Xg lp,Kp);firstSucc[i]=fs;lastPred[i]=lp;}Zb Ud+2<N&&Zw<Z2;++a Yb x=Zz[a],cMax=Y1{H4,hi[x],firstSucc[a]-1})Yz c=a+2;c<=cMax;++c Yb y=Zz[c]Zr lo[y]>a||lastPred[c]>=a)Zf Ua m{};Xw=1;Tv=-1;Vy=c;deltaSwap(W3 Zr Ue,1)>Wf&&Tb(W3){Vp;Hf=Kn Xk}}}}Yj}Yd Qk(Zq&W9,Qx&Wg){Zq Qa;Qa.Wv Wg);Yr improves=W9.Xa>B?Qa.Xa<W9.Xa:Qa.Xa<=B&&Qa.F()>W9.F()+Wf;if(improves&&X4(Wg)){W9=Ls(Qa);Yq(W9);}Cj mergeChains(Zk,X8,Zc X2,Zc Xf,Za
Hg){Yp Chain{Z7>jobs,required;Zg<ll>Wa{0};}Um[2];Z7>color(N,-1),Qf(N,0)Xb X3=0;Ub run=1+Zt(6)Yz k=X2;k<Xf;Yb Ti=Y1 Xf,k+1+Zt(run))Zj;k<Ti;++k C8=Xx;Chain&c=Um[X3];color[v]=X3;c Qc.Kx;Qf[v]=Zc(c Qc Yl);c.Wa.Zm c.Wa.Hk+Jn);}X3^=1;Vf Tw.Xs)Zd;Zb d=0;d<2;++d)Bx:Um[d]Qc Yb Bt Q2 u:Cm Lr color[u]==1-d)Bt=Xg Bt,Qf[u]);Um[d].required.Zm Bt);}Ub n0=Um[0]Qc Yl,n1=Tw Yl,Tm=2*(n1+1);Vj Xl=-1e100;B2>dp((n0+1)*Tm,Xl);Zg<Zn char>Qw(dp Yl,0);Ub Vu=V3(X2-1),after=V3(Xf);Vj gainWeight=Qn+s.G);Z4 arc=Xm u,W4 gainWeight*sv(Kg Uu(Kg;};dp[0]=dp[1]=0;Ya<=n0;++i)Xi<=n1;++j Yb Wb=i*Tm+2*j,k=X2+i+j;if(dp[Wb]==Xl&&dp[Wb+1]==Xl Xu prev0=i?Um[0]Qc[i-1]:Vu,prev1=j?Tw[j-1]:Vu;ll Cg=L0+Yn[X2]+Um[0].Wa[i]+Um[1].Wa[j]Yz d=0;d<2;++d Yb h=d?j:i,other=d?i:j;Zh Chain&c=Um[d]Zr h==Zc(c Qc Yl)||c.required[h]>other Xu v=c Qc[h]Zr k<V4||k>Vs Uh f0=dp[Wb]+arc(prev0,v),f1=dp[Wb+1]+arc(prev1,v)Xb dest=d?Wb+3:Wb+Tm;dp[Lq=Xg f0,f1)-Hg*Za(Cg*Uc)/B;Qw[Lq=f1>f0;}}Zc i=n0,j=n1,off=i*Tm+2*j;Zc d=dp[off+1]+arc(Tw.Hk,after)>dp[off]+arc(Um[0]Qc.Hk,after);Z7>p=Zz;Y0=Xf-1;k>=X2;--k Yb Jd=Qw[i*Tm+2*j+d];Ho=d?Tw[--j]:Um[0]Qc[--i];d=Jd;}Qk(s,p);Cj Hh(Zk,X8,Zc Yy,Zc maxRun,Za Hg,Lo){Yp Unit{Zc Bu,end,Bv,latest;ll Wa,Z3;};Zg<Unit>Ul;Z7>owner(N)V8 Yb b=Y1 N,a+1+Zt(maxRun));Unit u{a,b,0,N,Uo,Uv}Yz h=a;h<b;++h C8=Zz[h];owner[v]=Ul Yl;u.Bv=Xg u.Bv,V4-(h-a));u.latest=Y1 u.latest,Vs-(h-a));}Ul.Zm u);a=b;}Ub n=Ul Yl;Yy=Y1 Yy,n);Ub masks=1<<(Yy-1),Ju=2*Yy,Wt=masks*Ju;Vj Xl=-1e100;Z7>needed(n*Yy,0)Yz X0=0;X0<n;++X0)Zb t=0;t<Yy&&X0+t<n;++t){Zh Unit&u=Ul[X0+t]Yz h=u.Bu;h<u.end;++h)Zb p:V9[Zz[h]]Yb idx=owner[p]Zr idx>=X0&&idx!=X0+t)needed[X0*Yy+t]|=1<<(idx-X0);}}Vj Wj=Qn+s.G);B2>link(n*(4*Yy+1))Yz Ud<n;++a)Zb b=La,a-2*Yy);b<Y1 n,a+2*Yy+1);++b Yb x=Zz[Ul[a].end-1],y=Zz[Ul[b].Bu];link[a*(4*Yy+1)+2*Yy+b-a]=Wj*sv(x,y)Uu(x,y);}B2>dp(Wt,Xl),Yt(Wt);Zg<Zn J8>back((n+1)*Wt);Z7>Yv(masks),advance(1<<Yy)Yz m=1;m<masks;++m)Yv[m]=Yv[m>>1]+(m&1)Yz m=1;m<(1<<Yy);++m)advance[m]=(m&1)?1+advance[m>>1]:0;dp[Yy-1]Q2 Jg=0;Jg<n;++Jg Y7(Jg&7)Lm&&Pg)Zd;fill(Yt.Ym,Yt.Ql,Xl)Yz m=0;m<masks;++m Yb X0=Jg-Yv[m]Zr X0<0||X0>=n Xu Jh=m<<Pe(n-X0<Yy&&(Jh>>(n-X0))Xu Qr=Ul[X0].Bu;ll Cg=L0+Yn[Qr]Yz Q5=Jh;Q5;Q5&=Q5-1){Zh Z4&u=Ul[X0+Ur(Q5)];Qr+=u.end-u.Bu;Cg+=u.Wa Wo Jw=((1<<Y1 Yy,n-X0))-1)&~Jh Zj;Jw;Jw&=Jw-1 Yb t=Ur(Jw),b=X0+t Zr(needed[X0*Yy+t]&~Jh)||Qr<Ul[b].Bv||Qr>Ul[b].latest Xu combined=Jh|(1<<t),Je=advance[combined],dest=(combined>>(Je+1))*Ju+Yy+t-Je;Za Z0=Xl;Zc Q9 Q2 z=0;z<Ju;++z Qh Kl=dp[m*Ju+z]Zr Kl==Xl Xu a=X0+z-Yy;if(a>=0)Kl+=link[a*(4*Yy+1)+2*Yy+b-a]Zr Kl>Z0){Z0=Kl;Q9=m*Ju+z;}Vf Z0==Xl)Zf Z0-=Hg*Za(Cg*Ul[b].Z3)/B;if(Z0>Yt[Lq){Yt[Lq=Z0;back[(Jg+1)*Wt+Lq=Q9;}}}dp.Qg(Yt)Wo z=max_element(dp.Ym,dp.Ym+Ju)-dp.Ym Zr dp[z]==Xl)Zd;Z7>p(N)Xb end=N;Zb Jg=n;Jg>0;--Jg Yb X0=Jg-Yv[z/Ju],idx=X0+z%Ju-Yy;Zh Z4&u=Ul[idx];end-=u.end-u.Bu;Bj(Lv+u.Bu,Lv+u.end,p.Ym+end);z=back[Jg*Wt+z];}Qk(s,p);Cj exactBudget(Zk Y7 N>18||Lb<=B)Zd;Ub Bq=1<<N;Zg<ll>Cg(Bq,L0),Z0(Bq,B+1);Zg<Zn char>Qw(Bq);Z7>Bt(N,0);Wx)Zb p:Cm)Bt[v]|=1<<p;Z0[0]Q2 Vq=0;Vq<Bq;++Vq Y7 Vq)Cg[Vq]=Cg[Vq&(Vq-1)]+O[Ur(Vq)]Zr Z0[Vq]>B Xu Qr=C7(Vq)Yz X2=(Bq-1)^Vq;X2;X2&=X2-1 C8=Ur(X2)Zr(Bt[v]&~Vq)||Qr<V4||Qr>Vs)Zf ll Xa=Z0[Vq]+Cg[Vq]*Uc+Jn*POUT[v]Xb dest=Vq|(1<<v)Zr Xa<Z0[Lq){Z0[Lq=Xa;Qw[Lq=v;}}Vf Z0.Hk<=B){Z7>p(N)Xb Vq=Bq-1;Y0=H4;k>=0;--k){Ho=Qw[Vq];Vq^=1<<Ho;}s.Wv p);Yj}}Ji smallSearch(Zk,Lo){Z7>Wg(N),Bt(N);Wx)Q3)Bt[v]|=1<<u;Zn visits=0;Yr stopped=Zp Z4 dfs=[&](Z4&&self,C9,Zc Vq,ll Cg,ll Xa,Za g,Za e)->Yu{if
((++visits&4095)Lm&&Pg)stopped=Kn if(stopped||Xa>B)Zd;if(k==N Qh f=logq(g)-Za(Xa)/B-0.002*e;if(f>U5){s.Wv Wg);Yj}Zd;}Wx Lr!(Vq&(1<<v))&&Vs<k)Zd;Wx Y7(Vq&(1<<v))||(Bt[v]&~Vq)||V4>k Xu X1=k?Wg[Pk:-1;Wg[k]=v;self(self,k+1,Vq|(1<<v),Cg+Jn,Xa+Uc*Cg+POUT[v]*Jn,g+sv(Pi,e+rv(Pi);}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;Cj exactWindowDP(Zk,Lo Y7 Pg)Zd;Zg<Z7>>C(N+1);Zg<ll>forcedO(N+1,L0)Xb maxC=0;Yk<=Hp){Wx Y7 Vs<k)forcedO[k]+=Jn;Vk V4<k&&Vs>=k)C[k].Kx;}maxC=Xg maxC,Wm C[k]Yl)Zr maxC>20)Zd;}Zg<Z7>>bitOf(N+1,Z7>(N,-1));Yk<=Hp)Zb Ht<Wm C[k]Yl;++b)Hr[C[k][b]]=b;Z4 solveLinear=[&]Ck Wj,Za Z3)->Z7>{Yp St{Zi Vq;X5 X1;Za Kl;Zc Qw;};Zg<Zg<pair<X5,X5>>>Ha(N+1);Zg<Zg<St>>lay(2);lay[0].Zm{0u,-1,Bc,-1});V2 HSIZE=1<<20,MAX_ST=24000;Zg<Zu>hkey(HSIZE,Hj);Z7>hval(HSIZE,-1),Tn;Tn.reserve(16384);Yk<Hp Y7(k&7)Lm&&Pg)Zd{}Xb Bw=0,Jx=-1;Z7>elig;Wx)if(V4<=k&&Vs>=k){elig.Kx Zr Vs==k Y7 Hr[v]>=0)Bw|=1<<Hr[v];Y4 Jx=v;}}Zc szK=Wm C[k]Yl,nextBit[22]Yz Ht<szK;++b)nextBit[b]=bitOf[W1[C[k][b]];Yp EI{Zc v,ob,nb;Zi preq;};Zg<EI>einf;Bx:elig){Yr blk=Zp Zi preq Q2 u:Cm Y7 Qj<k Xu bu=Hr[u]Zr bu>=0)preq|=1u<<bu;Y4{blk=Kn Xk}Vf!blk)einf.Zm{v,Hr[v],bitOf[W1[v],preq});}Z4&curL=lay[k&1];Z4&Jy=lay[!(k&1)];Jy.clear()Yz Qr:Tn){hkey[Qr]=Hj;hval[Qr]=-1;}Tn.clear()Yz si=0;si<Wm curL Yl;++si){Zh St&st=curL[si];Zi missM=Kw Bw&~st.Vq;Zc nMiss=C7(missM)+(Jx>=0?1:0)Zr nMiss>1)Zf ll Cg=forcedO[k];Zi mm=st.Vq,proj=0;Y6 mm Yb b=Ur(mm);mm&=mm-1;Cg+=O[C[k][b]]Xb nb=nextBit[b]Zr nb>=0)proj|=1u<<nb;}for(Zh Z4&ei:einf C8=ei.v;if(ei.ob>=0&&((st.Vq>>ei.ob)&1u)Tt nMiss==1 Y7 Jx>=0 Y7 v!=Jx)Zf}Vk ei.ob<0||!((missM>>ei.ob)&1u))Zf Vf(ei.preq&~st.Vq)!=0)Zf Zi nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Vl lk=st.X1>=0?(Wj*sv(st.Pi Uu(st.Pi):Bc;Za nv=st.Kl+lk-Z3*Za(Cg*Uc+Jn*POUT[v])*Xy;Zu Uf=((Zu)nm<<10)|(Zu)(v+1)Xb h=Jl Uf*0x9e3779b97f4a7c15ULL)>>(64-20));Y6 hkey[h]!=Hj&&hkey[h]!=Uf)h=(h+1)&(HSIZE-1)Zr hkey[h]==Hj){hkey[h]=Uf;hval[h]=Wm Jy Yl;Tn.Zm h);Jy.Zm{nm,(X5)v,nv,si})Lt{Zc ix=hval[h]Zr nv>Jy[ix].Kl){Jy[ix].Kl=nv;Jy[ix].Qw=si;}}}Vf Jy.Xs)Zd{}Zr Jy Yl>MAX_ST){J7(Jy.Ym,Jy.Ym+MAX_ST,Jy.Ql,[](Zh St&a,Zh St&b){Zd a.Kl>b.Kl;});Jy.U4(MAX_ST);}Ha[W1.reserve(Jy Yl)Zj Z4&v:Jy)Ha[W1.emplace_back(v.X1,v.Qw);}Z4&fin=lay[N&1]Zr fin.Xs)Zd{}Xb bi Q2 i=1;i<Wm fin Yl;++i)if(fin[i].Kl>fin[bi].Kl)bi=i;Z7>ord(N)Xb ci=bi;Y0=N;k>=1;--k){ord[Pk=Ha[k][ci].Wu;ci=Ha[k][ci].Xv;}Zd ord;}Vl Z3=Uj;Zb it=0;it<5&&Zw<Z2;++it Qh Wj=Qn+(U1?s.G:K7.G));Z4 p=solveLinear(Wj,Z3)Zr p.Xs)Xk ll c=Uw Vl prevBest=U5;Qk(s,p)Zr c>B)Z3=Y1 1e6,Z3*2.5+0.5);Vk Z3>Uj)Z3=Xg Uj,0.5*(Uj+Z3));Vk it>=1&&fabs(U5-prevBest)<Wf)Xk}}Zc main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Vj TL=atof(envs("ROUTE_TL","4.75"));RNG Vb(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);readAll();N Ph;L0=Xt;B=Xt;Qv.U4(N);O.U4(N);L5.U4(N);POUT.U4(N);Bb=0;Vv){Qv[i]=readReal();O[i]=Xt;L5[i]=Xt;POUT[i]=Xt;Bb+=Qv[i];Cx+=L5[i]*L0+O[i]*POUT[i];}SR.assign(Zx)N*N,0)Py]=Y1 B1,100000u)Py]|=Y1 B1,1000u)<<17;Zc M Ph;K1.Wy,{});V9.Wy,{})Yz e=0;e<M;e++Jj Ph-1,v Ph-1;K1[u].Kx;Cm.Zm u);}lo.U4(N);hi.U4(N);Vv){lo[i]Ph-1;hi[i]Ph-1;}U=Bb+100.0*(H4);Xy=Uj/Ck)B;Pb;Vv)Cc}Vl maxRowS Q2 Ud<N;a++Qh m Q2 Ht<N;b++)m=Xg m,sv(W2);maxRowS+=m;}Ta=Xg Uj,Bb+0.7*maxRowS);toll=.15;slotPrices();K6(Uj/Ta);Uy;Cp>Q7;Z7>edf=Kv[](Zc,W4 Vt(v);}H2 edf.Xs||!X4(edf)){V0 none(N,0);edf.clear();edfFrom(none,0,&edf);}Pj"edf",edf}H2 N>1)Pj"sidney",Q6(sidneyOrder(Y1 TL*0.14,Zw+0.55)))}H2 N
>1)Pj"nn",Kv[](Zc X1,W4 X1<0?1e-9*Vt(v):wEdge(Pi;})})Vl Qt=Pc(N>1&&N<=600)Pj"cc",Q6(cycleCoverPath(Qt))}H2 N>10)jointSeeds(Q7,Vb,TL*0.13);Zq Jo;Yr have=Zp Za bestSeedF=-Z8;ll Wd=numeric_limits<ll>::Xg)Zj Z4&[name,p]:Q7 Y7!X4(p))Zf ll c=Uw Vl f=scoreF(p);Yr better=!have||(c<=B&&(Wd>B||f>bestSeedF))||(c>B&&Wd>B&&c<Wd)Zr better){Jo.Wv p);have=Kn bestSeedF=f;Wd=c;}Vf!have Y7!X4(edf))Zd 1;Jo.Wv edf);}Yq(Jo);Yr exact=N<=10&&smallSearch(Jo,TL*0.8)Zr N>=2&&!exact){exactBudget(Jo);exactWindowDP(Jo,Y1 TL*0.25,Zw+0.45)H2 Jo.Xa>B){Hh(Jo,Vb,7,1,1e10,TL*0.2)Yz Jq=0;Jq<8&&Jo.Xa>B&&Zw<TL*0.18;++Jq)mergeChains(Jo,Vb,0,N,1e6)Yz restart=0;Jo.Xa>B&&Zw<TL*0.96;++restart){Zq To=Jo;if(restart%3==1){Zh Z4&p=Q7[Zt(Q7 Yl)].Xv;if(X4(p))To.Wv p);}budgetPhase(To,Vb,Y1 TL*0.96,Zw+TL*0.065)H2 To.Xa<Jo.Xa)Jo=Ls(To)Zr Jo.Xa>B)Hh(Jo,Vb,7,1+Zt(5),1e10,TL*0.96);}}Yq(Jo);{Zc mobility=0;U3)mobility+=hi[i]-lo[i]Vl cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;anneal(Jo,Vb,TL*(N<50?.962:cutoff),.7);Jo=U1?Jo:K7;if(N>=50&&!U1 Qh tm=Zw Zr Hm)Cq.945,tm+TL*0.05));buildNetEdges()Vl preBF=U5;Ze Band w;w.apply(Jo,Vb,TL*.98)Zr Hm&&U5>preBF+Wf&&Zw<TL*.990){Jo=K7;Cq.992,Zw+TL*0.015),La,Hm-960));}}}Zq s=U1?Jo:K7;polish(s,TL*0.994)Zr!U1&&Zw<TL){s=K7;polish(s,TL);}}Qx&out=U1?Jo.p:K7.p;string buf Qe){buf+=to_string(out[Bd?H4-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;}
