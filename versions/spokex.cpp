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
#define Zq unsigned
#define Zr ;if(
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
#define Z5 s.pos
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
#define Y1 ){if(
#define Y2 min(
#define Y3 precedenceBlock(s
#define Y4 else
#define Y5 recent
#define Y6 while(
#define Y7 (Zc a,Zc b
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
#define Xk side
#define Xl impossible
#define Xm 524287)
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
#define Xx Z3[k]
#define Xy INV_B
#define Xz start
#define X0 front
#define X1 last
#define X2 left
#define X3 validOrder
#define X4 int16_t
#define X5 preferred
#define X6 forbidden
#define X7 RNG&rng
#define X8 total
#define X9 rng.Yt()
#define Va rng
#define Vb frac
#define Vc iters
#define Vd }if(
#define Ve 131071)
#define Vf scale
#define Vg Ze Za
#define Vh Ze Zc
#define Vi Zh Za
#define Vj &65535
#define Vk Y4 if(
#define Vl delta
#define Vm netEdgeTotal
#define Vn ;Za
#define Vo [&](Zc
#define Vp applyMove(s,m)
#define Vq mask
#define Vr >>17)
#define Vs hi[v]
#define Vt smithRatio
#define Vu before
#define Vv Ya<N;i++
#define Vw Z5[v]
#define Vx Zg<char>
#define Vy coalFwd
#define Vz constexpr Zc
#define V0 m.c
#define V1 lo[v]
#define V2 x=Z3[a],y=Z3
#define V3 clamp(
#define V4 m.a
#define V5 Z9 v++)if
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
#define Un .001+38*Y2.01,Yh)
#define Uo __builtin_ctz
#define Up Z3[i
#define Uq prepareIncoming()
#define Ur -0.002*rv
#define Us Yx[b]-Yx[a]
#define Ut fullCost(p)
#define Uu invT
#define Uv accepted
#define Uw makeCandidates()
#define Ux r.Z0
#define Uy IN[IP]==
#define Uz BEST.p.Xs
#define U0 v:succ[u]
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
#define Wf key
#define Wg carry
#define Wh slope
#define Wi feasibleSamples
#define Wj Z6 Yq
#define Wk (Zc)
#define Wl Y0=a;k<b;k++
#define Wm ;}Zc
#define Wn deltaBlock(s,m)
#define Wo len
#define Wp depth
#define Wq BADN
#define Wr cells
#define Ws first
#define Wt init(
#define Wu >>32)
#define Wv Z9++v
#define Ww assign(N
#define Wx Zn::Xd
#define Wy win.X8
#define Wz k+1]
#define W0 a,b)
#define W1 s,m)
#define W2 Zc v){Zd
#define W3 i][j]
#define W4 Xa+=m.dC;s.Gi+=m.Ug)
#define W5 rebuild
#define W6 prevDepth
#define W7 costPrice
#define W8 incumbent
#define W9 candidate
#define Qa 1ULL<<
#define Qb .jobs
#define Qc Va.uni()
#define Qd ;Yk<N;k++
#define Qe rank
#define Qf swap
#define Qg ){Za
#define Qh hi[u]
#define Qi considerRoute
#define Qj end()
#define Qk Y5.Yv
#define Ql Uh/Xj Uh,Qsum
#define Qm memcpy
#define Qn pos
#define Qo row
#define Qp coverBound
#define Qq parent
#define Qr Zh Z7>
#define Qs ;memmove(p
#define Qt v=Y5.Yt[u]
#define Qu =0;Zb
#define Qw Zb u:V7[v]
#define Qx cutoff=Xj 0.,ans.Wf-noise)-center
#define Qy bits
#define Qz repairToward
#define Q0 seeds
#define Q1 PREFN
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
#define Jc Ze Yq
#define Jd Yb u
#define Je m.dGi
#define Jf Zc((
#define Jg m.dEi
#define Jh m.b
#define Ji O[v]
#define Jj )Zh{Zd
#define Jk cur
#define Jl gap
#define Jm >>19)
#define Jn alternatives(s);Uw;initQ(Zs);Uq
#define Jo pass
#define Jp edgeScale
#define Jq coin
#define Jr span
#define Js nextMerge
#define Jt available
#define Ju mustFresh
#define Jv nxtL
#define Jw Y7){Zd
#define Jx Z3.data()
#define Jy s,Va,m
#define Jz refreshValues(s);refreshBad(s)
#define J0 v=0;Y6 Xe v=v*10
#define J1 x=Z3[p1],y=Z3[p2
#define J2 Yi Xh=m.j,d=V0+1
#define J3 nth_element
#define J4 short
#define J5 netEdgeFreq
#define J6 netStrength
#define J7 job
#define J8 Ze Z7
#define J9 Zh Yi
#define Ka lo[u]
#define Kb u,v)
#define Kc r.Yt()
#define Kd Zj Zy i=0;i
#define Ke ;Zh Zi M=0x1FFFFu;Je=Jf n1&M)
#define Kf 56&15)<activeP&&na)u=active[(
#define Kg .001
#define Kh val
#define Ki Mask
#define Kj true;
#define Kk m.dC
#define Kl Z5[u]
#define Km y==x||y==x+1)Yc
#define Kn changed
#define Ko .000002
#define Kp ranking
#define Kq choices
#define Kr scheduleBy(
#define Ks (Zi)
#define Kt Zm v)
#define Ku .002*rv
#define Kv Zk,Zn&w
#define Kw succ
#define Kx flow
#define Ky remCount
#define Kz lambda
#define K0 precedenceSwap
#define K1 edgePrices
#define K2 BEST
#define K3 credit
#define K4 gain
#define K5 trace
#define K6 high
#define K7 unit
#define K8 generation
#define K9 minbin
#define Ha improved
#define Hb costWeight
#define Hc frontierSearch
#define Hd ++Yb
#define He ~0ULL
#define Hf back()
#define Hg template<class
#define Hh net.n
#define Hi Xr&&Zs
#define Hj p[k]
#define Hk N;++k
#define Hl crossed[u]
#define Hm bitOf[k]
#define Hn pair<Zc,Zc
#define Ho b=0;b
#define Hp temp+(b-a)
#define Hq Yb p1=V4,p2=V0
#define Hr V8 m Zr!propose(Jy)Ue d=Uc
#define Hs Za)Gi*0.001;E=(Za)Ei*0.001
#define Ht ;Jg=Jf n1 Vr+(n2 Vr+(n3 Vr
#define Hu Jg+=Jf t Vr+(z Vr)-Jf l Vr
#define Hv Wg>=0?Wg:coins[X9&4095]/Uu
#define Hw win
#define Hx )Zr
#define Hy >>16
#define Hz N-1
#define H0 syncGE()
#define H1 [i])
#define H2 (branch?Xv:Zz)
#define H3 Zc(PIN H1,X4(lo H1,X4(hi H1
#define H4 seen
#define H5 soft
#define H6 ;}Y4
#define H7 ){Z4
#define H8 s.Xa
#define H9 ]Zr v<0)Yc
#define La Yw,RNG&r,V8&m
#define Lb ;Zi e=Zl[x][y]
#define Lc J9 Xh=V0,lenA=b-a,lenB=c
#define Ld j Hd w=Xj 0,Xj LOK[j]-sh
#define Le ANC_W
#define Lf indeg
#define Lg place
#define Lh fresh
#define Li merit
#define Lj extension
#define Lk chainStep
#define Ll ==0
#define Lm Z6 Za
#define Ln Za Z1
#define Lo Yc Zc
#define Lp dest]
#define Lq )if(
#define Lr std::move
#define Ls refresh(s
#define Lt Z3.Ym
#define Lu Z2,Zw
#define Lv tableQ[u]
#define Lw Vo i,Zc j
#define Lx -Jf o1 Vr+(o2 Vr+(o3 Vr
#define Ly Zr t>Z1)Xi Za Vb=(t-Xz)
#define Lz fullGEi(Z3,s.Gi,s.Ei);s
#define L1 ANC_BS
#define L2 DESC_BS
#define L3 placed
#define L4 listSchedule
#define L5 QG_EST
#define L6 feasibleSwap
#define L7 bid
#define L8 gammaX
#define L9 old
#define Ta update
#define Tb reverse
#define Tc origin
#define Td scal
#define Te retried
#define Tf stop
#define Tg target
#define Th closeWindows
#define Ti reflect
#define Tj stride
#define Tk touched
#define Tl attempt
#define Tm logq(G
#define Tn 0;Za
#define To V0+1
#define Tp tax[Wc
#define Tq minv[j]
#define Tr )Zf if(
#define Ts invQ[v]
#define Tt a<0||b
#define Tu V4=a;Jh
#define Tv Uk[1]Qb
#define Tw Jh-V4,y=To-Jh,t Yg Zr x
#define Tx V5(rem[v]
#define Ty w[Zx)a*n+nxt
#define Tz ;mx=Xj mx,w);sum+=w*Xc
#define T1 rev
#define T2 -Yn
#define T3 i+1
#define T4 BADA[Ux(Wq)]
#define T5 p+x,Y9*y)
#define T6 s.W5(V4,V0);
#define T7 SR[Zx)a*N+b]
#define T8 Je+=Jf t&Ve+(z&Ve)-Jf
#define T9 PIN
#define Ba Qsum
#define Bb 0.0
#define Bc mirrored
#define Bd canBeAdj
#define Be priority
#define Bf incoming
#define Bg smithWithin
#define Bh PREF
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
#define B5 Yw,X7
#define B6 BESTV[a]
#define B7 sv(W0*Yh
#define B8 Zl[a][b]
#define B9 (e&Xm*Kg*Yh
#define Ca w=0;w<W;w++
#define Cb data0[i]={Zc(O H1,H3
#define Cc i=Hz;i>=0;i--Jd=topo
#define Cd Kd<q Yl;i++)for(Z4&e
#define Ce t,Y9*x)H6{Qm(t,T5 Qs
#define Cf ctx
#define Cg add
#define Ch res
#define Ci ans
#define Cj }Yd
#define Ck (Za
#define Cl skipWs()
#define Cm V7[v]
#define Cn &&Qk>=4
#define Co (Vc&8191)Ll
#define Cp Zg<pair<string,Z7>>
#define Cq net.solve(Jk,Y2 TL*
#define Cr ++Jo){U1 Qg Zz=-1e6
#define Cs e.cap>Wd&&lvl[e.to]
#define Ct Jf o1&M)+(o2&M)+(o3
#define Cu Yc Xw=2;Tu=b;V0=d-1
#define Cv ;T8 l&Ve+(h&Ve);Hu+
Ys RNG{Zu s;explicit RNG(Zu x):s(x?x:88172645463325252ULL){}Zu Yt(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Za uni(){Zd(Yt()>>11)*(Uh/9007199254740992.0)Wm Z0(Zc n){Zd Wk(((Yt()Wu*(Zu)Ks n)Wu;}};Ze Zh char*envs(Zh char*k,Zh char*d){Zh char*v=getenv(k);Zd v?v:d;}Ze Vx IN;Ze Zy IP=0;Yd readAll(){IN.U2(1<<22);Zy Wo=0 Zj;;Y1 Wo==IN Yl)IN.U2(IN Yl*2);Zy r=fread(IN.data()+Wo,1,IN Yl-Wo,stdin)Zr r==0)Xi Wo+=r;}IN.U2(Wo);IN.Zm 0);Cj Cl{Y6 IN[IP]&&(Uy' '||Uy'\n'||Uy'\r'||Uy'\t'||Uy'\v'||Uy'\f'))IP++;}Ze ll Xt{Cl;ll J0+Ud;Zd v;}Ze Zi B1{Cl;Zi J0+Ks Ud;v*=1000;if(Uy'.'){IP++;Zi Vf=100;Y6 Xe{v+=Vf*Ks Ud;Vf/=10;}}Zd v;}Vg readReal(){Cl Vn J0+Ud Zr Uy'.'){IP++Vn f=0.1;Y6 Xe{v+=Ud*f;f*=0.1;}}Zd v;}Vh N;Ze ll L0,B;Ze B2>Qv;Ze Zg<ll>O,T9,POUT;Ze Zg<Zi>SR;Ze Zg<Z7>>Kw,V7;J8>lo,hi;Vg Ba,U;Z6 Zi sr Jw(Tt<0)?0u:T7;}Lm sv Jw(Tt<0)?Bb:Ck)(T7&0x1FFFFu)*0.001;}Lm rv Jw(Tt<0)?Bb:Ck)(T7 Vr*0.001;}Lm logq(Za G){Zd U==0?Bb:log(Xj Ba+G,Wd));}Vg Xy=Uh;Lm dlogqFast(Za G,Za invQG,Za dG Y1 U==0)Zd Bb;if(invQG>Uh||Ba+G+dG<Uh)Zd Tm+dG)-Tm)Vn x=dG*invQG;if(x>=0.05||x<=-0.05)Zd Tm+dG)-Tm);Zd x*(Uh-x*(0.5-x*(Uh/3.0-x*0.25)));}Lm fastAccept(Za z Qg zc=z>-20.0?z:-20.0;zc=zc<Bb?zc:Bb;int32_t Qy=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Qm(&r,&Qy,sizeof r)Vn v=z>-20.0?Ck)r:Bb;Zd z>=Bb?Uh:v;}Jc Bc;Ze ll anchorCost;Ze ll fullCost(Qr&p){ll Cf=0,c=anchorCost;Zb a:p){c+=T9[a]*Cf;Cf+=O[a];}Zd c;Cj fullGEi(Qr&p,ll&Gi,ll&Ei){Gi=Ei=0;Yk+1<N;k++){Zi v=SR[Zx)Hj*N+p[Wz];Gi+=v&0x1FFFFu;Ei+=v>>17;}Cj fullGE(Qr&p,Za&G,Za&E){ll Gi,Ei;fullGEi(p,Gi,Ei);G=(Hs;}Vg scoreF(Qr&p Qg G,E;fullGE(p,G,E);Zd Tm)-Ck)Ut/Ck)B-0.002*E;}Jc X3(Qr&p Y1(Zc)p Yl!=N)Yc Z7>Qn(N,-1)Qd Y1 Hj<0||Hj>=N||Qn[Hj]!=-1)Yc Qn[Hj]=k;}Ye{if(Qn[u]<Ka||Qn[u]>Qh)Yc Zb U0)if(Qn[u]>=Qn[v])Yc}Yr}Ys Data{Zc o,p;X4 e,l;};Ze Data data0 Yg;J8>topo;Vh Le=0;Ze Zg<Zu>L1,L2;Wj isAnc Jw(L1[Zx)a*Le+(b>>6)]>>(b&63))&1ULL;}Wj hasInter Y7){Zh Zu*da=&L2[Zx)a*Le],*ab=&L1[Zx)b*Le]Yz w=0;w<Le;++w)if(da[w]&ab[w])Yr Yc}Wj Bd Jw a!=b&&!isAnc(W0&&Xj lo[a]+1,lo[b])<=Y2 hi[a]+1,hi[b])&&!hasInter(W0;Cj propagateWindows(){Z7>Lf(N,0);Ye Zb U0)Lf[v]++;topo.clear();Z7>st;Ye if(!Lf[u])st.Zm u);Y6!st.Xs Jd=st.Hf;st.pop_back();topo.Zm u)Yz U0 Lq--Lf[v]Ll)st.Kt Wm W=(N+63)/64;Le=W;Zg<Zu>desc(Zx)N*W,0),anc(Zx)N*W,0)Yz Cc[i]Yz U0){desc[Zx)u*W+v/64]|=Qa(v%64)Yz Ca)desc[Zx)u*W+w]|=desc[Zx)v*W+w];}}Vv Yb v=topo[i]Yz u:Cm){anc[Zx)v*W+u/64]|=Qa(u%64)Yz Ca)anc[Zx)v*W+w]|=anc[Zx)u*W+w];}}L1=anc;L2=desc;Z4 members=[&](Zh Zg<Zu>&bs,Zc u){Z7>out;Zb Ca){Zu x=bs[Zx)u*W+w];Y6 x Yb b=Xn(x);out.Zm w*64+b);x&=x-1;}}Zd out;}Yz round=0;round<4;round++){Yq Kn=Zp Zb Cc[i];Z7>d=members(desc,u)Zr d.Xs)Zf Z7>hs;Bx:d)hs.Zm Vs);sort(hs.Ym,hs.Qj)Xb Zz=Qh Zj Zy k=0;k<hs Yl;k++)Zz=Y2 Zz,hs[k]-Wk(k+1)Hx Zz<Qh){Qh=Zz;Kn=Kj}}Vv Yb v=topo[i];Z7>a=members(anc,v)Zr a.Xs)Zf Z7>ls;Zb u:a)ls.Zm Ka);sort(ls.rbegin(),ls.rend())Xb Zz=V1 Zj Zy k=0;k<ls Yl;k++)Zz=Xj Zz,ls[k]+Wk(k+1)Hx Zz>V1){V1=Zz;Kn=Kj}Vd!Kn)Xi}}Jc edfFrom(Zh Vx&L3,Zc Xz,Z7>*out=nullptr){Z7>Lf(N,0);Ye if(!L3[u])Zb U0)Lf[v]++;Zg<Z7>>bucket(N+1);priority_queue<Hn>,Zg<Hn>>,greater<Hn>>>ready;Z4 release=Vo v,Zc k Y1 V1<=k)ready.push({Vs,v});Y4 bucket[V1].Kt;};Ye if(!L3[u]&&Lf[u]Ll)release(u,Xz)Yz k=Xz;k<N;k++){Bx:bucket[k])ready.push({Vs,v});bucket[k].clear(Hx ready.Xs)Yc Z4[h,v]=ready.top();ready.pop(Hx h<k)Yc if(out)out->Kt Yz w:Kw[v]Lq--Lf[w]Ll)release(w,k+1);}Yr}Hg Priority,class OnPick>J8>L4(Priority Be,OnPick onPick){Z7>Bf(N),due(N),We;Vx
L3(N);Wv){Bf[v]=Cm Yl;++due[Vs];}Yk<Hk Yb Yv=0,cut=k Zj;cut<N;++cut){Yv+=due[cut]Zr Yv>=cut-k+1)Xi}Zc Zz=-1,X1=k?We.Hf:-1;Za Xo=-Z8;Wv Y1 L3[v]||Bf[v]||V1>k||Vs>cut||Vs<k Ue x=Be(X1,v)Zr x>Xo){Zz=v;Xo=x;}Vd Zz<0)Zd{};We.Zm Zz);L3[Zz]=1;--due[hi[Zz]]Yz v:Kw[Zz])--Bf[v];onPick(Zz);}Zd We;}J8>Kr Zh function<Za(Zc,Zc)>&Be){Zd L4(Be,[]Wk{});}J8>Qz(Qr&desired){Z7>Qe(N)Qd)Qe[desired[k]]=k;Zd Kr Vo,W2-Ck)Qe[v];});}Vg L5=Uh;Lm wEdge Jw sv(W0-0.002*L5*rv(W0;}Vg Vt(W2 Ji==0?1e18:Ck)Ua/Ck)Ji;}Ys Dinic{Ys E{Zc to;Za cap;Zc T1;};Zg<Zg<E>>g;Z7>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Yu Cg Y7,Za c){g[a].Zm{b,c,Wk g[b]Yl});g[b].Zm{a,0,Wk g[a]Yl-1});}Yq bfs(Zc s,Zc t){fill(lvl.Ym,lvl.Qj,-1);lvl[s]=0;Z7>q{s}Cd:g[q[i]]Lq Cs<0){lvl[e.to]=lvl[q[i]]+1;q.Zm e.to);}Zd lvl[t]>=0;}Za dfs(Zc v,Zc t,Za f Y1 v==t)Zd f;Zb&i=it[v];i<Wk g[v]Yl;i++){E&e=g[v][i]Zr Cs==lvl[v]+1 Qg d=dfs(e.to,t,Y2 f,e.cap)Hx d>Wd){e.cap-=d;g[e.to][e.T1].cap+=d;Zd d;}}}Zd 0;}Za Kx(Zc s,Zc t Qg f=0;Y6 bfs(s,t)){fill(it.Ym,it.Qj,0);Y6 Za d=dfs(s,t,1e300))f+=d;}Zd f;}Vx sourceSide(Zc s){Vx H4(g Yl,0);Z7>q{s};H4[s]=1 Cd:g[q[i]]Lq e.cap>Wd&&!H4[e.to]){H4[e.to]=1;q.Zm e.to);}Zd H4;}};J8>Bg(Zh Vx&inSet){Z7>X2(N,0);V5(inSet[v])Qw)if(inSet[u])X2[v]++;priority_queue<pair<Za,Zc>>pq;V5(inSet[v]&&!X2[v])pq.push({Vt(v),-v});Z7>out;Y6!pq.Xs Yb v=-pq.top().Xv;pq.pop();out.Kt Yz w:Kw[v]Lq inSet[w]&&--X2[w]Ll)pq.push({Vt(w),-w});}Zd out;}J8>sidneyOrder(Ln){Vx rem(N,1)Xb Ky=N;Z7>out;Y6 Ky>0&&Zv<Z1){Z7>avail;Tx){Yq ok=Kj Qw)if(rem[u]){ok=Zp Xi}if(ok)avail.Kt Wm zero=-1;Bx:avail)if(Ji==0){zero=v;Xi}if(zero>=0){out.Zm zero);rem[zero]=0;Ky--;Zf}Zc bestV=avail[0]Yz v:avail)if(Vt(v)>Vt(bestV))bestV=v;Vx A(N,0);A[bestV]=1;Za Kz=Vt(bestV),Vf=1;Tx)Vf+=Ua+Kz*Ji Yz iter=0;iter<40;iter Hd s=N,t=N+1;Dinic d(N+2)Vn Qn=0;Tx Qg w=Ua-Kz*Ji Zr w>0){d.Cg(s,v,w);Qn+=w;}Vk w<0)d.Cg(v,t,-w)Yz u:Cm Lq rem[u])d.Cg(v,u,1e300);}Za f=d.Kx(s,t)Zr Qn-f<=1e-9*Vf)Xi Vx Xk=d.sourceSide(s),C(N,0)Vn sp=0,so=B3 cnt=0;Tx&&Xk[v]){C[v]=1;sp+=Ua;so+=Ji;cnt++;Vd!cnt||so<=0)Xi Za nl=sp/so;if(nl<=Kz*(1+Wd))Xi Kz=nl;A=C;}Z7>part=Bg(A)Yz v:part){out.Kt;rem[v]=0;Ky--;}Vd Ky>0)Bx:Bg(rem))out.Kt;Zd out;Cj jointSeeds(Cp>&Q0,X7,Ln){Zg<ll>extra(N*N),initial(N);Yo++u)Wv){ll inversion=Xj 0LL,Ji*T9[u]-O[u]*Ua);extra[u*N+v]=inversion;initial[v]+=inversion;}Vi prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zj Za Z2:prices Y1 Zv>Z1)Xi Z4 loss=initial;Z4 Xo=Vo X1,W2 wEdge(X1,v)/L5-Z2*Za(loss[v])/B+0.04*Qc/N;};Z4 picked=Vo u){Wv)loss[v]-=extra[u*N+v];};Z4 We=L4(Xo,picked)Zr X3(We))Q0.Zm{"joint",Lr(We)});}}J8>assignment(Zh B2>&w,Zc n,Za sign){Vi INF=Z8;B2>u(n+1,0),v(n+1,0),minv(n+1);Z7>p(n+1,0),way(n+1,0);Vx used(n+1)Yz i=1;i<=n;i++){p[0]=i;Zc j0=0;fill(minv.Ym,minv.Qj,INF);fill(used.Ym,used.Qj,0);do{used[j0]=1;Zc i0=p[j0],j1=Tn Vl=INF;Vi*Qo=&w[Zx)(i0-1)*n]Yz j=1;j<=n;j++Lq!used[j]Qg Jk=sign*Qo[j-1]-u[i0]-v[j]Zr Jk<Tq){Tq=Jk;way[j]=j0;Vd Tq<Vl){Vl=Tq;j1=j;}}Xg<=n;j++Lq used[j]){u[p[j]]+=Vl;v[j]-=Vl H6 Tq-=Vl;j0=j1;}Y6 p[j0]!=0);do{Zc j1=way[j0];p[j0]=p[j1];j0=j1;}Y6 j0);}Zd p;}J8>cycleCoverPath(Za&Qp Yb n=N+1;Vi FORBID=-1e7;B2>w(Zx)n*n,FORBID)V6 a++)Zb Ho<N;b++Y1!Bd(W0)Zf w[Zx)a*n+b]=wEdge(W0;}Z9 v++Y1 V1==0)w[Zx)N*n+v]=0;if(Vs==Hz)w[Zx)v*n+N]=0;}Z4 p=assignment(w,n,-1);Z7>nxt(n)Yz j=1;j<=n;j++)nxt[p[j]-1]=j-1;Qp Qu Ub<n;a++)Qp+=Ty[a]];Z7>cyc(n,-1);Z4 label=[&](){fill(cyc.Ym,cyc.Qj,-1)Xb c Qu s=0;s<n;s++Lq cyc[s]<0 Yb x=s;Y6 cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;}Zd
c;}Xb ncyc=label();Y6 ncyc>1 Qg Zz=-Z8;Zc ba=-1,bb=-1;Zb Ub<n;a++Qg wa=Ty[a]]Yz b=a+1;b<n;b++Lq cyc[a]!=cyc[b]Qg g=Ty[b]]+w[Zx)b*n+nxt[a]]-wa-w[Zx)b*n+nxt[b]]Zr g>Zz){Zz=g;ba=a;bb=b;}}}Qf(nxt[ba],nxt[bb]);ncyc=label();}Z7>path;Zb x=nxt[N];x!=N;x=nxt[x])path.Zm x);Zd path;}Ys Zo{Z7>p,Qn;Zg<ll>PO,PP;ll Xa=0,Gi=0,Ei=Tn G=0,E=0,invQG=Uh;Yu H0{G=(Hs;invQG=(Ba+G>=Uh)?(Uh/(Ba+G)):2.0;}Yu Wt Qr&perm){p=perm;Qn.Ww,0);PO.Ww+1,0);PP.Ww+1,0);W5(0,Hz);Xa=Ut;fullGEi(p,Gi,Ei);H0;}Yu W5(Zc a,Zc c){Y0=a;k<=c;k++){Qn[Hj]=k;PO[Wz=PO[k]+O[Hj];PP[Wz=PP[k]+T9[Hj];}}Za F(Jj Tm)-Ck)Xa*Xy-0.002*E Wm at(Zc k Jj(k<0||k>=N)?-1:Hj;}};Ys V8{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z6 Yu deltaBlock(Yw,V8&m Xh=V0;Zc pa=Uf(a-1),x1=Z3[a],xb=Z3[b-1],y1=Z3[b],yc=Z3[c],nc=Uf(c+1);Zi o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Ke+(n2&M)+(n3&M))-Ct&M))Ht)Lx);ll OA=Um,PA=Us,OB=Yn[c+1]T2[b],PB=Yx[c+1]By[b];Kk=OB*PA-OA*PB;}Wj precedenceBlock(Lc-b+1;if(lenA<=lenB){Wl)Zb y:Kw[Xx]Yb q=Z5[y]Zr q>=b&&q<=c)Yc}}Y4{Y0=b;k<=c;k++)Zb x:V7[Xx]Yb q=Z5[x]Zr q>=a&&q<b)Yc}}Yr}Wj feasibleBlock(Lc-b+1;Wl)if(k+lenB>hi[Xx])Yc Y0=b;k<=c;k++Lq k-lenA<lo[Xx])Yc Zd Y3,m);}Z6 Yu applyBlock(Yi Yb*p=Jx+V4,x=Tw<y){Qm(t,p,Y9*x)Qs,T5;Qm(p+y,Ce+y,p,Y9*x);Qm(p,t,Y9*y);}T6}Z6 Yu deltaSwap(Yw,V8&m Hq;Zc J1],a=Uf(p1-1),b=Z3[p1+1],c=Z3[p2-1],d=Uf(p2+1);Zi o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Ke+(n2&M)+(n3&M)+(n4&M))-Ct&M)+(o4&M))Ht+(n4 Vr)Lx+(o4 Vr);ll OM=Yn[p2]T2[p1+1],PM=Yx[p2]By[p1+1];Kk=(O[y]-O[x])*PM+O[y]*T9[x]+OM*T9[x]-O[x]*T9[y]-OM*T9[y];}Wj K0(J9 Hq,J1]Yz z:Kw[x]Yb q=Z5[z]Zr q>p1&&q<=p2)Yc}Zb z:V7[y]Yb q=Z5[z]Zr q>=p1&&q<p2)Yc}Yr}Wj L6(J9 Hq,J1]Zr hi[x]<p2||lo[y]>p1)Yc Zd K0(W1;}Z6 Yu applySwap(Yi){Qf(Z3[V4],Z3[V0]);T6}Z6 Zc pickDist(X7 Y1 N<=1)Zd 1;Zu r=X9;Zi hi32=Ks(r Wu,lo32=Ks r;Zc lim=(lo32<3435973837u)?Y2 Hz,12):(Hz);Zd 1+Wk(((Zu)hi32*Ks lim)Wu;}Ze Zg<Z7>>X5;J8>Bh,Q1;Vg Ch Yg,L7 Yg,Xc Bz,Q2,bPrice,L8;Vh Wp;Vg tax Bz,toll;Ze ll prof Bz;Vh lowP Yg,highP Yg;Yd slotPrices(){Yf Yb l=0,n=0;ll a Yg;V5(u!=v Y1 isAnc(Kb||Vs<=Ka)++l;Vk!isAnc(v,u)&&V1<Qh)a[n++]=Ji*T9[u]-O[u]*Ua;}sort(a,a+n);ll*p=prof[u];p[l]=0;Yk<n;++k)p[l+Wz=p[l+k]+a[k]Xb x=lowP[u]=Xj l,Ka),y=highP[u]=Y2 l+n,Qh);ll Bi=*min_element(p+x,p+y+1)Yz k=x;k<=y;k++)Hj-=Bi;}Ye Z9 v Hd l=Xj lowP[u],lowP[v]-1),r=Y2 highP[u],highP[v]-1)Zr l>r){Tp=1e5;Zf}Z4 f=Vo k){Zd prof[u][k]+prof[v][Wz;};Y6 l<r Yb m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Y4 r=m;}Tp=Xy*f(l);}Cj K1(Za t){Q2=.72;bPrice=.55;L8=.48;Wp=4;Yo++u)Wv)Xc[Wc=Bd(Kb?sv(Kb*t-Ku(Kb-toll*Tp:-1e9;Zb Jo=0;Jo<Wp;Cr,Xv=Zz;Xg<N;++j Qg q=Jo%2?Xc[j][i]-Ch[j]:Xc[W3-L7[j]Zr q>Zz)Xv=Zz,Zz=q;Vk q>Xv)Xv=q;Vd Xv<-10)Xv=Zz<-10?0:Zz;Za&x=Jo%2?L7[i]:Ch[i];x=.55*x+.45*(bPrice*Xv+(1-bPrice)*Zz);}}Cj alternatives(Yw){Zb Jo=0;Jo<2;Cr;Xg<N;++j Y1 Z5[Jo%2?i:j]==1+Z5[Jo%2?j:i]Ue q=Jo%2?Xc[j][i]-Ch[j]:Xc[W3-L7[j];Zz=Xj q,Zz);Vd Zz<-10 Ue&x=Jo%2?L7[i]:Ch[i];x=(x+Zz)*.5;}}Cj Uw{X5.Ww,{})V6++a H7&Qo=X5[a]Yz Ho<N;++b)if(Bd(W0)Qo.Zm b)Xb Yv=Y2 24,Zc(Qo Yl));partial_sort(Qo.Ym,Qo.Ym+Yv,Qo.Qj,Vo x,Zc y){Zd Xc[a][x]-Q2*L7[x]>Xc[a][y]-Q2*L7[y];});Qo.U2(Yv);}Bh.assign(Zx)N*24,0);Q1.Ww,0)V6++a){Q1[a]=Wk X5[a]Yl;Bj(X5[a].Ym,X5[a].Qj,Bh.Ym+Zx)a*24);}}Ys LinkHistory{Zc Yt Yg[16];Zq char pool Yg[16][16],options Yg[16];Yu B4{Vv)Xg<Yv;j Hd n=0;Yk<Yv;k++Lq Yt[i][k]>=0&&Yt[i][k]!=Yt[W3)pool[W3[n++]=k;options[W3=n;}}Zc alternative(Zc i,Zc j,Zq seed Yb n=options[W3;Zd n
?pool[W3[(seed*n)>>8]:j Wm Yv=0,slot=0;Yu save(Yw){U1)Yt[Up]][slot]=Uf(T3);slot=(slot+1)&15;Yv=Y2 Yv+1,16);B4;}};Ze LinkHistory Y5;Vh Vy Yg,Ui Yg;Vh Bk Yg,active Yg,na;Vh rare,activeP;Vg conf,Q3;Yd updateCoalitions(B5 Y1 N<4)Zd;Vg ev Yg,tmp Yg;Ya+1<N;++i Yb a=Up],b=Up+1];ev[i]=B7 Ur(W0 Xb freq=0;Xg<Qk;j++)freq+=Y5.Yt[a][j]==b;Bk[a]=freq;ev[i]+=conf*(Kg+40*Yh)*freq/16.;tmp[i]=ev[i];}na=0;Bk[Z3.Hf]=0;Xg<N;j++Lq Bk[j]<rare)active[na++]=j;Zc qidx=((Hz)*58)/100;J3(tmp,tmp+qidx,tmp+(Hz))Vn thr=tmp[qidx]Xb Xz=0;U1 Y1 T3==N||ev[i]<thr||i-Xz+1>=16||!Zt(16)){Y0=Xz;k<=i;++k){Vy[Xx]=i-k+1;Ui[Xx]=k-Xz+1;}Xz=T3;}}}Vh BADA Yg,Wq=0;Vg BESTV Yg;Yd refreshBad(Yw){Ze pair<Za,Zc>Wf Yg;Zc n=0;Yk+1<Hk Yb a=Xx,b=Z3[Wz Vn v=B7 Ur(W0;Wf[n++]={v-Xj v,B6)-L8*L7[b],a};}Wq=Xj 1,Y2 n,N/10));J3(Wf,Wf+Wq-1,Wf+n);Ya<Wq;++i)BADA[i]=Wf[i].Xv;}Jc propose(B5,V8&m,Zq Zs=0){Zu r0=X9;Zi b0=Ks(r0 Wu,b1=Ks r0;if(N>=5&&b0<(Zs?3650722201u:2018634629u)Yb x=Wk(((Zu)b1*Ks N)Wu,y;{V9 xb=Z5[BADA[((b1 Hy)*Ks Wq)Hy]],msk=-Wk((Wq!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}V9 px=Z3[x];Zh Zi cs=Y2 Zs?Zs:24u,Ks Q1[px]);Zu r1=X9 Xb prefDir=0;if(Zs Cn&&(r1 Wu<1073741824u Yb v=Y5.Yt[px][Zt(Qk)H9 y=Vw;}Vk!cs||Ks(r1 Wu<687194767u)y=Wk(((Zu)Ks r1*Ks N)Wu;Y4{Zi k1=1u+Ks(((Zu)Ks r1*cs)Wu Xb entry=Bh[Zx)px*24+Zt(Wk k1)];y=Z5[entry&0xFFFF];prefDir=entry Hy;Vd Km Zu r2=X9 Xb glim=(Zs||Ks(r2 Wu<2576980378u)?Y2 6,N):N;Zc Jl=1+Wk(((Zu)Ks r2*Ks glim)Wu;Zh Yq lt=x<y;Yq sd=(r2&1ULL)!=0;if(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zr Zs&&((r2>>42)&7ULL)<3ULL Yb clen=sd?Vy[Z3[y]]:Ui[px];Jl=clen Wm a1=sd?x+1:Xj 0,x-Jl+1),b1p=sd?y:x+1,c1=sd?Y2 Hz,y+Jl-1):y-1;Zc b2=sd?Y2 x,y+Jl):Xj y+1,x-Jl+1);Xw=0;V4=lt?a1:y;Jh=lt?b1p:b2;V0=lt?c1:x;Wn;Yr}if(N>=3&&b1<1073741824u Yb p1=Zt(N),d=1+pickDist(Va),p2=p1+d;if(p2>=N)Yc Xw=1;V4=p1;V0=p2;Jh=-1;deltaSwap(W1;Yr}Zi rl=Ks(X9 Wu Xb Wo=1+(rl>=2362232013u)+(rl>=3435973837u)Zr rl>=3951369912u)Wo=4+Zt(5)Xb d=pickDist(Va),i=Zt(N);Zh Yq fw=(X9&1ULL)!=0;Xw=0;V4=fw?i:i-d;Jh=fw?i+Wo:i;V0=fw?i+Wo+d-1:i+Wo-1;if(V4<0||Jh<=V4||V0<Jh||V0>=N)Yc Wn;Yr}Wj four(B5,V8&m,Zc Yy,Zc bias){Zu r=X9 Xb x=Zt(N),y Zr(r&7)<2&&Wq)x=Z5[BADA[Zt(Wq)]]Xb u=Z3[x]Zr(r&24)&&Q1[u])y=Z5[Bh[24*u+Zt(1+Zt(Y2 12,Q1[u])))]Vj];Vk(r&32)Cn Yb Qt[Zt(Qk)H9 y=Vw H6 y=Zt(N)Zr Km Zc a=Y2 x+1,y),c=Xj x+1,y)Xb p=1+Zt(Yy),q=1+Zt(Yy)Zr(r&192)Ll)p=Vy[Z3[y]],q=Ui[u]Zr((r>>12)&15)<(Zq)bias)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q H6 b=a+p,d=c+q;if(Tt>=c||d>N)Cu;m.j=c;Z4 cross=Lw Yb x=Uf(i-1),y=Uf(j-1),v=Uf(i),w=Uf(j);Zi l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v)Cv(h Vr);};cross(a,c);cross(b,d);Kk=(Yn[d]T2[b])*(Yx[c]By[a])-(Yx[d]By[b])*(Yn[c]T2[a]);Yr}Wj fourPrec(Zh J2;Wl)Bx:Kw[Xx]Lq Vw>=b&&Vw<d)Yc Y0=c;k<d;k++)Bx:V7[Xx]Lq Vw>=b&&Vw<c)Yc Yr}Wj fourFeas(Zh J2;Wl)if(k+d-b>hi[Xx])Yc Y0=c;k<d;k++Lq k+a-c<lo[Xx])Lo step=d-c-(b-a)Zr step)Y0=b;k<c;k++Lq k+step<lo[Xx]||k+step>hi[Xx])Yc Zd fourPrec(W1;Cj fourApply(J2;Zc temp Yg;Z4 p=Jx;Bj(p+a,p+b,temp);Bj(p+c,p+d,Hp)Qs+a+(d-c),p+b,(c-b)*Y9);Bj(temp,Hp,p+d-(b-a));Bj(Hp,Hp+(d-c),p+a);s.W5(a,d-1);}Wj Q4(J9){Zd Xw==2?fourFeas(W1:Xw==0?feasibleBlock(W1:L6(W1;}Z6 Yu applyMove(Yi Y1 Xw==2)fourApply(W1;Vk Xw==0)applyBlock(W1;Y4 applySwap(W1;s.W4;}Lm deltaF(J9,Zc phase,Za Z2=Uh Y1 phase==0)Zd-Ck)Kk*Xy;Vi v=dlogqFast(s.G,Yh,Ck)Je*0.001)-Z2*Ck)Kk*Xy-Ck)Jg*2e-6;Zd(H8+Kk>B&&Kk>0)?-Z8:v;}Vg estimateT0(B5,Zc phase Qg sum=B3 cnt Qu it=0;it<4000&&cnt<600;it++){Hr,phase)Zr d<0&&isfinite(d)){sum+=-d;cnt++;}}Zd cnt?(sum
/cnt)/0.9:1e-6;}Ze Zo K2;Vg U3=-Z8;Jc Q5;Yd Yp(Yw Y1 Q5)Zd;if(H8>B)Zd;Za f=s.F(Hx f>U3){U3=f;K2=s;}Cj budgetPhase(Zk,X7,Ln){Zo Bl=s;Za T0=estimateT0(s,Va,0),T=T0,Uu=Uh/T,Xz=Zv Zj long it=0;H8>B;it++Y1(it&255)Ll Qg t=Zv Ly/Xj 1e-9,Z1-Xz);T=T0*pow(1e-4,Vb);Uu=Uh/T;}Hr,0)Zr d<0&&Qc>=fastAccept(d*Uu)Tr!Q4(W1)Zf Vp Zr H8<Bl.Xa)Bl=s;}s=Lr(Bl);}Ys Zn{Ze Vz X6=1000000;Yq U4=Zp Zc X8=0,Y8 Yg={},D Yg,U5 Yg;alignas(32)X4 LOK[528],HIK[528],Xc[528];Yu adjust(Yw){Yk<Hk Yb&w=U5[Xx];w=V3 w+(D[k]?2:-1),4,20);}Wt s);Yk<Hk)Y8[Wz=Y8[k]+D[k];X8=Y8[N];}Vh Xd(Zc v,Zc k){Zd Xj{0,V1-k,k-Vs});}Yu refresh(Yw,Zc k Yb v=Xx;LOK[k]=V1-k;HIK[k]=k-Vs;Xc[k]=U5[v];D[k]=Xc[k]*Xd(v,k);}Yu Wt Yw){Yk<Hk)Ls,k)Wm Vu(Zh V8&m Jj X8?Y8[To]-Y8[V4]:0;}Hg Reject>Yq run(Zc Q6,Zc to,Zc sh,Zc&Xp,Reject&U6)Zh{Zb j0=Q6;j0<=to;j0+=16 Yb mx=0,sum=0;if(j0+15<=to){Zb j=j0;j<j0+16;Ld,HIK[j]+sh))Tz[j];}}Y4{Zb j=j0;j<=to;Ld,HIK[j]+sh))Tz[j];}Vd mx>8)Yc Xp+=sum;if(U6(Xp))Yc}Yr}Hg Reject>Zc Vl(J9,Zc L9,Reject U6)Zh{if(U4)Zd 0;V9 a=V4,b=Jh,c=V0;if(Xw==2 Yb j=m.j,d=c+1,z=-L9 Zr!run(a,b-1,d-b,z,U6)||!run(j,c,a-j,z,U6)||!run(b,j-1,d-j-b+a,z,U6))Zd X6;Zd z;Vd Xw Yb V2[c],u=Xd(x,c),v=Xd(y,a)Zr Xj Kb>8)Zd X6;Zd Xc[a]*u+Xc[c]*v-D[a]-D[c]Wm Xp=-L9;if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)Zd X6 Zr!run(a,b-1,c-b+1,Xp,U6)||!run(b,c,a-b,Xp,U6))Zd X6;Zd Xp;}Yu Ta(J9,Zc Xp Y1 U4)Zd;V9 was=X8;X8+=Xp;V9 a=V4,c=V0;if(Xw==1){Ls,a);Ls,c)H6 Y0=a;k<=c;++k)Ls,k)Zr X8){Y0=was?a:0;k<=(was?c:Hz);++k)Y8[Wz=Y8[k]+D[k]Zr was&&Xp)Y0=c+2;k<=N;k++)Y8[k]+=Xp;}}};Vg rent;Ze Vi blend=0.253,alive=1.29,valuePrice=1.16;Ze Vi drop=2.4;Yd rerank(Yw,Zc u Yb i=Kl,Yv=Tn r=1./(Un)Vn Wf[24],Vf=0.002+100.0*Yh;Zc*Qo=Bh.data()+24*u;Bx:X5[u]Yb j=Vw,p=Uf(j-1)Vn join=sv(Kb*Yh Ur(Kb,lost=sv(p,v)*Yh Ur(p,v)Xb dv=Wx(v,i+(i<j)),du=Wx(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yn[j]T2[T3],pm=Yx[j]By[T3];dCv=Ji*pm-Ua*om;dCu=om*T9[u]-pm*O[u]H6{ll om1=Yn[T3]T2[j+1],pm1=Yx[T3]By[j+1],om2=Yn[i]T2[j],pm2=Yx[i]By[j];dCv=om1*Ua-pm1*Ji;dCu=O[u]*pm2-T9[u]*om2;}Za penV=Vf*Y2 0.5,0.06*dv)+V3 0.65*Za(dCv)*Xy,-0.5*Vf,2.0*Vf)Vn penU=Vf*Y2 0.5,0.06*du)+V3 0.65*Za(dCu)*Xy,-0.5*Vf,2.0*Vf)Xb entry=((penV<=penU?2:1)<<16)|v;Za forgone=p<0?0:lost-Ch[p]Vn Xo=join-rent*Tp-L8*forgone-(1-L8)*L7[v]*Q2-Y2 penV,penU)-Vf*(0.25*abs(i-j)/N)Zr p>=0)Xo-=Q3*Vf*(Bk[p]/16.0)Zr v==X5[u].X0())Xo+=.35*Vf;Za z=join*r,reg=z-(L7[v]+Ch[u])*r,di=abs(T3-j),fee=r*Tp Vn pu=dCu*(r*Xy),pv=dCv*(r*Xy)Vn Lg=V3 Y2 pu+.1*du,pv+.1*dv),-1.,3.)Vn Hw=.29*Y2 8.,.2*Y2 du,dv))-.74*Y2 1.,.2*du)-.54*Y2 1.,.2*dv)Vn Lh=1.9*z+3.02*reg-1.16*Xj 0.,reg)-1.18*forgone*r-1.37*Y2 1.,fee);Lh+=Hw-.4*Y2 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X5[u].X0());Lh-=alive*(p>=0?Bk[p]/16.:0.);Lh-=valuePrice*(.39*V3 pu,-1.,3.)+.25*V3 pv,-1.,3.)-.24*V3 Y2 pu,pv),-1.,2.)+.71*Lg+.51*V3 Lg,0.,2.));Xo=(1.-blend)*Xo*(r*4.9)+blend*Lh-drop*(T3==j)Xb k=Yv++;Y6 k&&Wf[k-1]<Xo){Wf[k]=Wf[k-1];Qo[k]=Qo[k-1];--k;}Wf[k]=Xo;Qo[k]=entry;}}Vg initialExtraPrice(Yw Qg sum=Bb;Wv)sum+=abs(Za(Ji)*Yx[N]-Za(Ua)*Yn[N])*Xy;Zd V3 0.003*N/(sum+0.1),0.45,4.0);}Vh tableQ Yg[32],slotsQ[25][32];Ze Zi Zl Bz;Yd fillQ(Zc u,Zq sh Yb cs=Y2 sh,(Zq)Q1[u]);Ya<32;++i Yb h=slotsQ[cs][i];Lv[i]=cs?Bh[u*24+h]:u;}Cj initQ(Zq sh){Ya<=N;i++)Zl[i][N]=Zl[N][i]=0;Y0=1;k<=24;++k Qg prob=0,g=B3 j Qu i=1;i<=k;++i)g+=Uh/i;Ya<k;++i){prob+=g/k;g-=Uh/(T3);Y6 j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Yo++u){fillQ(u,sh);Wv)Zl[Wc=(sr(Kb&Ve+((sr(Kb Vr<<19);}}Vh oldP=2,GAP=6,coalP=3;Wj quick(B5,V8&m){Zu r=X9 Xb u=Jf Zu(Zi
(r))*N)Wu Zr Zc(r>>Kf(r Hy Vj)*na)Hy];Vk(r&3)Ll&&Wq)u=BADA[((r Hy Vj)*Wq)Hy]Xb id=0,x=Kl,e=Lv[(r>>35)&31]Xb v=e Vj;if(Jf r>>47)&7)<oldP Cn){id=((r>>56)*Qk)>>8;Qt[id]Zr v<0||Uf(x+1)==v){id=Y5.alternative(u,id,(r>>4)&255);Qt[id H9}e=v Wm y=Vw Zr Km Yq X2=x<y;Yq Xk=((e Hy)&&((r>>40)&3))?Yq(e Vr:Yq(r>>42&1)Xb Jl=1+Jf(r>>50 Vj)*GAP)>>14)Zr Jf r>>43)&7)<coalP)Jl=Xk?Vy[v]:Ui[u];{if(Xk?(x+Zc(X2)<V1-8||x+Zc(X2)>Vs+8):(y-Zc(X2)<Ka-8||y-Zc(X2)>Qh+8))Yc Vd!(e Hy)&&oldP>Zc(r>>47&7)Cn Yb ref=id;Jl=1;if(Xk){Y6 y+Jl<N&&Y5.Yt[Z3[y+Jl-1]][ref]==Z3[y+Jl])++Jl H6{Y6 x>=Jl&&Y5.Yt[Z3[x-Jl]][ref]==Z3[x+1-Jl])++Jl;}}Zc z=Xk?y+Jl:x+1-Jl;Zc a=V4=X2?Y2 x+1,Xj 0,z)):y;Zc b=Jh=X2?(Xk?y:x+1):Y2 x,Xj y+1,z))Xb c=X2?Xj y,Y2 N,z)):x+1;V0=c-1;Zc i=a?Z3[a-1]:N,j=Z3[b-1],k=Z3[c-1],A=Z3[a],D=Z3[b],C=c==N?N:Z3[c];Zi g=Zl[i][D]+Zl[j][C]+Zl[k][A],h=Zl[i][A]+Zl[j][D]+Zl[k][C];Je=Zc(g&Xm-Zc(h&Xm;Jg=Zc(g Jm-Zc(h Jm;Kk=(Yn[c]T2[b])*(Us)-(Yx[c]By[b])*(Um);Yr}Vh crossed Yg[6],xc Yg,scan;Vg term,Jp;Ze X4 Li Bz;Z6 Zc Bm(Yw,Zc a,Zc c Jd=Z3[a-1],v=Z3[c-1],V2[c];Zd Li[u][y]+Li[v][x]-Li[u][x]-Li[v][y];Cj pairCuts(Yw,Zc u Yb a=Kl+1,n=0,k[6]Zr a<N)Zb z=0;z<Q1[u];z Hd b=Z5[Bh[24*u+z]Vj]Xb d=abs(b-a)Zr!b||d<2 Xu v=Z3[b-1],V2[b]Xb A=Wx(x,b)+Wx(y,a)Xb B=Wx(u,b-1)+Wx(v,a-1)Xb g=Bm(s,W0-Zc(term*28000*Ck(d)/N+.16*Y2 9,Y2 A,B)))Hx n>=6&&g<=k[5]Xu t=Y2 n,5);Y6 t&&k[t-1]<g)k[t]=k[t-1],Hl[t]=Hl[t-1],--t;k[t]=g;Hl[t]=y;n=Y2 6,n+1);}xc[u]=n;}Wj braid(La,Zc Yy,Zc bias Jd=Ux(N),x=Kl+1 Zr!xc[u]||x>=N)Lo y=Z5[Hl[Ux(1+Ux(xc[u]))]]Zr x>y)Qf(x,y)Zr!x||x+1>=y)Lo a=0,b=0,c=0,d=Tn Zz=-1e99;Xg<scan;j++){Zu w=Kc Xb i=1+Jf(w Wu*Yy)Wu Xb k=(w&15)<(Zq)bias?i:1+Jf(w>>8 Vj)*Yy)Hy)Xb A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zr!A||A<0||B>=C||D>=N Xu f=w&16?Bm(s,A,C):Bm(s,B,D);ll Xa=(Yn[D]T2[B])*(Yx[C]By[A])-(Yx[D]By[B])*(Yn[C]T2[A])Vn q=f-Xa*Jp;if(q>Zz)Zz=q,a=A,b=B,c=C,d=D,Kk=Xa;Vd!a)Cu;m.j=c;Z4 Cg=Lw Yb x=Up-1],y=Z3[j-1],v=Up],w=Z3[j];Zi l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v)Cv(h Vr);};Cg(a,c);Cg(b,d);Yr}Vg coins[4096];Vh multiK,nShift;Wj fan(La,Za Uu,Za Z2,Za slack,Za&Wg){Zu a=Kc,b=Kc Xb u=Jf Zu(Zi(a))*N)Wu Zr Zc(a>>Kf(a Hy Vj)*na)Hy];Vk!(a&3)&&Wq)u=BADA[((a Hy Vj)*Wq)Hy]Xb i=Kl+1,e=Lv[a>>35&31],v=e Vj;if(Zc(a>>46&7)<oldP Cn){Qt[(a>>56)*Qk>>8 H9 e=v Wm j=Vw Zr i==j||i-1==j)Yc Yq Xk=e Hy&&(a>>40&3)?Yq(e Vr:Yq(a>>42&1)Zr Xk?Wx(v,i-(i>j))>8:Wx(u,j-(i<=j))>8)Lo x=i==N?N:Up],y=!j?N:Z3[j-1];ll q=Yn[j]T2[i],p=Yx[j]By[i]Vn P=Xy*Z2*p,Q=Xy*Z2*q;Zc Jl=Zc(a>>43&7)<coalP?(Xk?Vy[v]:Ui[u]):1+Jf(a>>50)*nShift)>>14)Xb mn=i<j?(Xk?j+1:0):j+1,mx=i<j?(Xk?N:i-1):i-1;if(mn>mx)Lo k=Xk?Y2 mx,j+Jl):Xj mn,i-Jl);Zi l=Zl[Wc,h=Zl[u][x]+Zl[y][v];Vi Vf=Yh*Kg;Za th=1/Uu,Zz=B3 kept=-1;Zb t=0;t<multiK;t Hd w=k+(Xk?t:-t)Zr w>mx||w<mn)w=Xk?mn+t-1:mx-t+1;if(w<mn||w>mx)Xi Zc o=w?Z3[w-1]:N,d=w<N?Z3[w]:N;Zi ge=l+Zl[y][d]+Zl[o][x],L9=h+Zl[o][d]Xb dg=Zc(ge&Xm-Zc(L9&Xm,dr=Zc(ge Jm-Zc(L9 Jm Vn Jq=coins[b&4095]*th;Za z=slack+dg*Vf-dr*2e-6-(Yn[w]T2 H1*P+(Yx[w]By H1*Q+Jq;if(z>Zz){Zz=z;Wg=Jq;kept=w;Je=dg;Jg=dr;Xi}b>>=12;Vd kept<0)Yc k=kept;V4=Y2{i,j,k});V0=Xj{i,j,k})-1;Jh=i+j+k-V4-V0-1;Kk=(Yn[k]T2 H1*p-(Yx[k]By H1*q;Yr}Vh maxBlock,extendC;Jc lift(Yi,Zn&w,Za Jq,Ul,RNG&r Xh=To;Yq Xf=b-a<c-b;if(Y2 b-a,c-b)>4||c-a<3)Yc Zu keep[8]={};Z4&Qo=Xf?L2:L1;Z4 Cg=Vo v H7*p=&Qo[Le*v]Yz z=0;z<Le;z++)keep[z]|=p[z];}Xb l=Xf?b:a,h=Xf?c:b;Y0=Xf?a:b;k<(Xf?b:c);k++)Cg(Xx)Xb p Yg,t Yg,n=0,f=0;Yq spread=extendC&&Ux(16)<extendC;Zc Q7=-1;Zb d=0;d<h-l;d Hd k=Xf?l+d:h-d-1,x=Xx;Yq force=keep[x>>6
]>>(x&63)&1 Zr!force&&spread&&k==Q7){force=Kj Cg(x);Vd force Y1 n>=maxBlock)Yc t[n++]=x;if(spread&&((Xf?Vy[x]:Ui[x])>1))Q7=k+(Xf?1:-1)H6 p[a+f++]=x;Vd!n||!f)Yc if(Xf){Bj(Lt+a,Lt+b,p+a+f);Bj(t,t+n,p+c-n)H6{Tb(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Bj(Lt+b,Lt+c,p+a+n)Wm dg=0,de=0,Vl=-w.Vu(m),u=Uf(a-1),v=u;ll po=Yn[a],dc Qu i=a;i<=c;i Hd x=i==c?Uf(c):p[i],y=Uf(i);Zi j=sr(u,x),k=sr(v,y);dg+=Zc(j&Ve-Zc(k&Ve;de+=Zc(j Vr-Zc(k Vr;u=x;v=y;if(i==c)Xi Zc d=Wx(x,i)Zr d>8)Yc Vl+=d*w.U5[x];dc+=(po-Yn[Z5[x]])*T9[x];po+=O[x];Vd H8+dc>B||dg*Kg*Yh-de*2e-6-Z2*dc*Xy+Jq<=Zw*Vl)Yc Bj(p+a,p+c,Lt+a);s.W5(a,c-1);H8+=dc;s.Gi+=dg;s.Ei+=de;s.H0;w.Ta(s,m,Vl);Yr}Vg Bn[65536],therm,baseNoise;Vh lenG,keepG;Jc heatBath(La,Za Uu,Ul,Za&Wg Yb a=(Wq&&Ux(4)Ll)?(Z5[T4]+1)%N:Ux(N)Xb Wo=Y2 N-a,Ux(16)<keepG?Vy[Z3[a]]:1+Ux(lenG))Xb b=a+Wo,V2[b-1],lo0=0,hi0=N-Wo;Zb i=a;i<b;i++Jd=Up];lo0=Xj lo0,Ka-i+a);hi0=Y2 hi0,Qh-i+a)Yz v:V7[u]Lq Vw<a)lo0=Xj lo0,Vw+1)Yz U0)if(Vw>=b)hi0=Y2 hi0,Vw-Wo);Vd lo0>hi0)Lo l=Uf(a-1),h=Uf(b);Z4 Xo=Lw){Zi z=sr(i,j);Zd Zc(z&Ve*Yh*Kg-Zc(z Vr*2.e-6;}Vn Q2=Z2*Xy*(Us),beta0=Z2*Xy*(Um)Vn c0=Xo(l,x)+Xo(y,h)-Xo(l,h)-Q2*Yn[a]+beta0*Yx[a];Zq Vq=Kc Vj;Za T=therm/Uu,ss=B3 Qn=-1;Za Zz=c0+T*baseNoise*Bn[Kc Vj]-Y2 2.e-3,Zw*8)Yz k=lo0;k<=hi0+Wo;k++Y1(k>=a&&k<=b)||(k<a?k:k-Wo)<lo0||(k<a?k:k-Wo)>hi0 Xu i=Uf(k-1),j=Uf(k)Vn z=Xo(i,x)+Xo(y,j)-Xo(i,j)-Q2*Yn[k]+beta0*Yx[k]Vn nx=Bn[(Vq+k)Vj]*T;if(z+nx>Zz)Zz=z+nx,Qn=k,ss=nx;Vd Qn<0)Yc V4=Y2 a,Qn);V0=Xj b,Qn)-1;Jh=Qn<a?a:b;Wn;Wg=Xj 0.,ss);Yr}Vh invK,invQ Yg[12],nr Yg;Yd Uq{Z9 v Hd n=Tn Qe[12];Ye{if(Xc[Wc<-1e6 Ue x=Xc[Wc-Q2*Ch[u]Xb t=Y2 11,n)Zr n==12&&x<=Qe[11])Zf Y6 t&&x>Qe[t-1])Qe[t]=Qe[t-1],Ts[t]=Ts[t-1],t--;Qe[t]=x;Ts[t]=u;n=Y2 12,n+1);}nr[v]=n;}}Vh layers;Vg Tc,Lj,recovery;Vg weightR,limitR,pruneR,Td;Ze array<ll,3>oldKey[24];Vh W6;Vh tick,Bo;Vg caution;Vh dead Bz;Vh nextK,stepK;Z6 Yu turn(Kv,Zh V8&m,Zc Xp Y1 w.U4){Vp;Zd Wm*p=Jx+V4,x=Tw<y){Qm(t,p,Y9*x)Qs,T5;Qm(p+y,Ce+y,p,Y9*x);Qm(p,t,Y9*y)Wm was=w.X8;w.X8+=Xp;Zc Xz=was?w.Y8[V4]:0;ll o=Yn[V4],r=Yx[V4]Yz k=V4;k<=V0;k Hd v=Xx;Z4&z=data0[v];Vw=k;Yn[Wz=o+=z.o;Yx[Wz=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Xc[k]=w.U5[v];w.D[k]=b*Xj 0,Xj l,h));w.Y8[Wz=Xz+=w.D[k];Vd w.X8 Y1!was)fill(w.Y8+1,w.Y8+V4+1,0)Zr!was)fill(w.Y8+V0+2,w.Y8+N+1,Xz);Vk Xp)Y0=V0+2;k<=N;k++)w.Y8[k]+=Xp;}s.W4;}Jc Te;Jc Lk(Kv,Zh V8&m,Za room,Ul,Zc Wp Y1 Wp==W6)Te=Zp Zc L9=w.Vu(m);oldKey[Wp]={H8,s.Gi,s.Ei};Z4 no=[]Wk{Yc}Xb v=w.Vl(s,m,L9,no)Zr v==w.X6)Yc turn(s,w,m,v);room-=v*Zw;Zc cuts[3]={V4,V4+To-Jh,To}Xb g=-1;Za low=1e5;Y0:cuts)if(k&&k<N Yb x=Z3[k-1],y=Xx Lb Vn z=B9-.002*((e Jm*Kg)-Ch[x]-L7[y]Zr z<low)g=k,low=z;Vd g>0 Jd=Z3[g-1],v=Z3[g]Xb limit=Y2 Q1[u],stepK)Xb n=Y2 invK,nr[v])Vn Zz=Wp?-Lj:0.,remain=Tn Bp=Wp?-Lj-limitR*Td:0.;Za ceiling=Wp?pruneR*Td:0.;V8 more,backup;Zc arg1=N,arg2=N;Zh Yq branch=Wp&&!Te;Za Xv=Zz,K3=0.;Zc Jr=limit+n;Zc trials=Jr?nextK:B3 z0=0,Wo=1;Zc a0=Z3[g-1],b0=Z3[g];Zi L9=Zl[a0][b0]Yz t=0;t<trials;t+=2 Yb z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;Zc i=g,j=g;if(z<limit)j=Z5[Bh[u*24+z]Vj];Y4 i=Z5[Ts[z-limit]]+1;Zc Jl=Wo Zr++z0==Jr)z0=0,++Wo;if(i==j||i==j+1 Xu a=Y2 i,j),b=Xj i,j)Xb xi=i==g?a0:Up-1],yi=i==g?b0:i==N?N:Up],xj=j==g?a0:j?Z3[j-1]:N,yj=j==g?b0:Z3[j];Zi one=Zl[xi][yj],two=L9+(i==g?Zl[xj][yj]:Zl[xi][yi]);ll po=Yn[i],pp=Yx[i],O2=Yn[j]-po,P2=Yx[j]-pp;Zc k0=i>j?Xj a+1,b-Jl):Xj 0,a-Jl),k1=i>j?Y2 b-1,a+Jl):Y2 N,b+Jl)Xb ends=2+(Jl==1&&t<6?2:0)Yz Xk=0;Xk<ends;Xk Hd k=Xk?k1:k0
;if(Xk>=2 Yb z=(Xk-2)/2;if(Xk&1 Y1 yi==N||z>=nr[yi])Zf k=Z5[invQ[yi][z]]+1 H6{if(xj==N||z>=Q1[xj])Zf k=Z5[Bh[24*xj+z]Vj];Vd k==k0||k==k1||(i>j)!=(a<k&&k<b))Zf}if(k==a||k==b)Zf V8 h;Zc L=h.a=Y2 a,k),D=Xj b,k),C=h.b=a+b+k-L-D;h.c=D-1;if(L==V4&&D-1==V0&&C==cuts[1]Tr!w.U4&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8)Xu xk=k?Z3[k-1]:N,yk=k<N?Xx:N;Zi A=one+Zl[xj][yk]+Zl[xk][yi],Z=two+Zl[xk][yk];h.dGi=Zc(A&Xm-Zc(Z&Xm;h.dEi=Zc(A Jm-Zc(Z Jm;h.dC=(Yn[k]-po)*P2-(Yx[k]-pp)*O2;Za rem=room+h.dGi*Kg*Yh-Ko*h.dEi-h.dC*Z2*Xy;Zc d=w.Vu(h)Zr rem+Zw*d<=Bp Xu p=w.Vl(s,h,d,Vo z){Zd rem<=Zw*z+Bp;}Hx p==w.X6||rem<=Zw*p+Bp Ue Kh=room+deltaF(s,h,1,Z2)Vn K4=Kh-Zw*p;if(K4<=Bp)Zf array<ll,3>Wf{H8+h.dC,s.Gi+h.dGi,s.Ei+h.dEi}Xb ix=Wp;Y6 ix<=W6&&oldKey[ix]!=Wf)ix++Zr ix<=W6 Tr K4>0 Y1!Y3,h))Zf turn(s,w,h,p);Yr}{Z4 weak=Vo x,Zc y Y1 x==N||y==N)Zd 0.;Za q=Ch[x]+L7[y]Lb;Zd q-B9+.002*((e Jm*Kg);}Vn opt=Xj{weak(xi,yj),weak(xj,yk),weak(xk,yi)});K4+=Y2 ceiling,weightR*opt)Zr K4<=H2 Xu x=Z3[L],y=Z3[D-1]Zr tick-dead[x][y]<Bo)K4-=caution*Td;if(K4<=H2||!Y3,h)Tr K4>Zz Y1 branch)backup=more,Xv=Zz,K3=remain;Zz=K4;more=h;remain=Kh;arg1=x;arg2=y;}Vk h.a!=more.a||h.b!=more.b||h.c!=more.c){backup=h;Xv=K4;K3=Kh;}Bp=Xj Bp,H2-ceiling);}}Vd more.b Y1 Lk(s,w,more,remain,Lu,Wp-1))Yr dead[arg1][arg2]=tick;if(backup.b&&!Te){Te=Kj if(Lk(s,w,backup,K3,Lu,Wp-1))Yr}}}V8 inv;inv.a=V4;inv.c=V0;inv.b=cuts[1];inv.dC=-Kk;inv.dGi=-Je;inv.dEi=-Jg;turn(s,w,inv,-v);Yc}Ys Survival{Zc H4=0,n Yg,X1 Yg;Yu Ta(Yw){++H4 Qd Jd=Xx,v=Uf(k+1)Zr n[u]&&X1[u]==v)n[u]++;Y4 n[u]=1,X1[u]=v;}}Za strength Y7 Jj n[a]&&X1[a]==b?Y2 1.,Za(n[a])/Xj H4,1)):0.;}}U7;Ys Trellis{using U64=Zu;Ze Vz M=3841,H=8192,K=12288,J=4096;Ys Arc{J4 v,Q7;};Ys Front{Zc tail,Yt;Za score;};Ys Set{U64 Wf;Zc head;ll U8;U64 sig;};Ys Map{Set Wr[M+1]Xb Yv=B3 Qo[H]={};X4 Ws[4][J],Yt[4][M+1];Yu Wt){Yv=0;memset(Qo,0,sizeof(Qo));memset(Ws,0,sizeof Ws)Wm slot(U64 x){Zq g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Y6 Qo[g]&&Wr[Qo[g]].Wf!=x)g=(g+1)&(H-1);Zd g Wm Cg(U64 x,U64 sig=0 Yb&i=Qo[slot(x)]Zr!i){i=++Yv;Wr[i]={x,-1,0,sig}Yz Ho<4;b++H7&w=Ws[b][(sig>>(b*12))&(J-1)];Yt[b][i]=w;w=i;}}Zd i;}}tables[2];Front line[2][K];Arc choice Yg[K];X4 p[M]Yg;U64 Wf[512],Qy[M],tag Yg,K5[M]Xb n=B3 Bq=3840;Za Xz=0.283,Yt=Xz;Trellis(){RNG r(93979)Yz z=0;z<512;z++){Wf[z]=(Kc&~511ull)|z;if(z<505)tag[z]=Kc&~(U64(J-1)<<((z&3)*12));}}Yu save(Yw,Za Vb Y1 Vb<Yt||n>=Bq||n>=M-1)Zd;copy_n(Jx,N,p[n++]);Yt+=(.985-Xz)/Bq;}Yu solve(Zk,Za Tf,Zc U9=0,Za Z2=1.){copy_n(Jx,N,p[n])Xb r=n+1-U9;Wa(Qy,r,0);Wa(K5,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->Wt);x->Wr[x->Cg(0)].head=0;u[0]={N,-1,0}Vn Wh=Yh*Kg;Za Zz=Wd;Zc end=-1,idx=-1;Za Wg=0;Z4 w=[&]Y7){Zi h=B8;Zd(h&Xm*Wh-(h Jm*Ko;}Xb by[M]Qd Y1!(k&3)&&Zv>Tf)Xi y->Wt)Yz j=0;j<r;j Hd v=p[j+U9][k];Qy[j]^=Wf[v];K5[j]^=tag[v];by[j]=y->Cg(Qy[j],K5[j])Wm q=B3 ref=Xx,Q3=k?Z3[k-1]:N;Wg+=w(Q3,ref)T2[k]*T9[ref]*Xy*Z2;Zb h=1;h<=x->Yv;h++){Set&Q6=x->Wr[h]Zr Q6.head<0)Zf Zb Ho<4;b++)Zb t=y->Ws[b][(Q6.sig>>(12*b))&(J-1)];t;t=y->Yt[b][t]){U64 Xp=Q6.Wf^y->Wr[t].Wf;Zc z=Xp&511 Zr(z&3)!=b||z>=N||Xp!=Wf[z]||lo[z]>k||hi[z]<k Ue Kh=-1e30;Zc arg Qu i=Q6.head;i>=0;i=u[i].Yt Qg f=u[i].score+w(u[i].tail,z)Zr f>Kh)Kh=f,arg=i;}Kh-=Q6.U8*T9[z]*Xy*Z2;Set&to=y->Wr[t];to.U8=Q6.U8+O[z]Zr q>=K)Zf choice[k][q]={(J4)z,(J4)arg};v[q]={z,to.head,Kh};to.head=q;if(t==by[r-1]Yb X1=k+1<N?Z3[Wz:N;Za f=Kh-Wg+w(z,X1)-w(ref,X1)Zr f>Zz)Zz=f,end=k,idx=q;}++q;}Vd!q)Xi Qf(Kb;Qf(x,y);Vd end<0)Zd;Z4 Ci=Z3;Y0=end;
k>=0;k--H7 a=choice[k][idx];idx=a.Q7;Ci[k]=a.v;Vd X3(Ci)&&scoreF(Ci)>s.F()+Wd Y1 fullCost(Ci)<=B)s.Wt Ci),Yj Vk Z2<2.5&&Zv<Tf)solve(s,Tf,U9,Z2==1.?1.5:2.5);}}};Ze Trellis net;Ys Flow{Zu known Yg[8]={};X4 Q7 Yg={},Lg Yg={}Xb periods=Tn turn=1.,nov=1.,response=1.,switched=-1.;Yu observe(Yw,Za Xq Yb dif=0,Cg=0,dist=0 Qd Jd=Xx,v=k==Hz?N:Z3[Wz;Zu&Qo=known[u][v/64],h=Qa(v&63);dif+=v!=Q7[u];Cg+=!(Qo&h);Qo|=h;dist+=Y2 12,abs(Lg[u]-k));Lg[u]=k;Q7[u]=v;Vd++periods==1)Zd;Za z=dif+.03*N;turn+=.2*Ck(dif)/N-turn);nov+=.2*(Cg/z-nov)Vn movement=V3 dist/(9.*z)-(1.23-.46*Xq),-.55,.55);response=exp(0.5625*movement)Vn detect=nov;if(switched<0&&Xq<Tc&&Xq>=.18&&detect<0.07){switched=Xq;Tc=Xq;}}}Kx;Ys Pivot{Zc mode=1,extent=12,outer=5;Zc every=2048,bias=5;Za heat=.35,Xz=.28;Ys Option{ll Xa;Za Wf;Zc cut,K4,risk,Xp;};Ys List{Option a[16]Xb n,edge;Yu put(Option q Yb j=n++;Y6 j&&a[j-1].Wf<q.Wf)a[j]=a[j-1],--j;a[j]=q;}};Ys Pick{V8 m;Zc mid=0,Xp=Tn Xo=0,Wf=0;};Vg jitter(Za amp,Zq seed,Zc u,W2 amp*Bn[((seed^Zq(u*509+v))*0x9e3779b9u)Hy];}Yq choose(Yw,Zh Zn&w,Zc h,Ul,Za Jq,Za scatter,Zq seed,Pick&Ci){List X2[41],Xf[41]Xb sizes[2]={};Vi Wh=Yh*Kg;Zh Yq clean=Ba+s.G>=1.;V9 f=Z3[h-1],t=Z3[h];Zq Bi=Zl[f][t]Yz Xk=0;Xk<2;Xk Hd n=Xk?N-h:h;Z4 groups=Xk?Xf:X2;Zb Q8=0;Q8<=Y2 n-1,extent);Q8 Hd i=Xk?h+Q8:h-Q8;Zc u=Xk?Up]:Up-1]Zr Wx(u,h-1+Xk)>8||(!Q8&&mode==2))Zf Z4&q=groups[sizes[Xk]];q.n=0;q.edge=u Zr!Q8)q.put({0,0,h,0,0,0});Y4 Zb Wo=1;Wo<=Y2 n-Q8,outer);Wo Hd c=Xk?i+Wo:i-Wo;V8 m;V4=Xk?h:c;Jh=i;V0=(Xk?c:h)-1 Zr!Y3,m))Xi Zc Xp=w.Vl(s,m,w.Vu(m),[]Wk{Yc}Hx Xp==w.X6 Xu p=c?Z3[c-1]:N,d=c<N?Z3[c]:N;Zq L9=Zl[p][d]+Zl[Up-1]][Up]];Zq Lh=Xk?Zl[p][t]+Zl[Up-1]][d]:Zl[p][Up]]+Zl[f][d]Xb g=Zc(Lh&Xm-Zc(L9&Xm,r=Zc(Lh Jm-Zc(L9 Jm;ll money=(Yn[To]T2 H1*(Yx[i]By[V4])-(Yx[To]By H1*(Yn[i]T2[V4]);q.put({money,g*Wh-r*Ko-money*Z2*Xy-Xp*Zw,c,g,r,Xp});Vd q.n)++sizes[Xk];}}Zb Ub<sizes[0];a++)Zb Ho<sizes[1];b++H7&x=X2[a];Z4&y=Xf[b]Xb u=x.edge,v=y.edge Zr(u==f&&v==t)||(mode==3&&u!=f&&v!=t))Zf Zq e=Zl[Wc Xb g=Zc(e&Xm-Zc(Bi&Xm,r=Zc(e Jm-Zc(Bi Jm Vn center=g*Wh-r*Ko+Jq;Za noise=jitter(scatter,seed,Kb Vn Qx-1.e-12;Ya<x.n;i++H7&l=x.a[i]Zr clean&&l.Wf+y.a[0].Wf<cutoff)Xi Xg<y.n;j++H7&z=y.a[j]Zr clean&&l.Wf+z.Wf<cutoff)Xi V8 m;V4=l.cut;V0=z.cut-1;Jh=Kl+1;m.j=Vw;Je=g+l.K4+z.K4;Jg=r+l.risk+z.risk;Kk=l.Xa+z.Xa;Zc Xp=l.Xp+z.Xp;Za d=Uc,1,Z2)-Zw*Xp;if(d+Jq<=0 Ue X8=d+Jq+noise;if(X8>Ci.Wf)Ci={m,h,Xp,d,X8},Qx-1.e-12;}}}Zd Ci.mid!=0;Cj apply(Kv,Zh Pick&Ci H7&m=Ci.m;Zc h=Ci.mid;Z4 b=Lt Zr Jh<h)rotate(b+V4,b+Jh,b+h)Zr m.j>h)rotate(b+h,b+m.j,b+To);T6 s.W4;w.Ta(s,m,Ci.Xp);}Yq drive(Kv,RNG&r,Za Uu,Ul Yb h=1+Ux(Hz)Zr Wq&&Ux(8)<bias)h=Y2 Hz,Z5[T4]+1);Pick a;Zq seed=Kc Zr!choose(s,w,h,Lu,coins[seed&4095]/Uu,heat/Uu,seed,a))Yc apply(s,w,a)Zr!w.X8)Yj Yr}};Yd refreshValues(Yw){Zb Ub<N;++a){B6=-1e9;Zb c:X5[a])B6=Xj B6,sv(a,c)*Yh Ur(a,c)-L8*L7[c]);}Cj mirror(Kv,Zq Zs){Bc=!Bc;Qf(O,T9);Qf(V7,Kw);Qf(L1,L2);Tb(topo.Ym,topo.Qj);Vv Yb l=lo[i];lo[i]=Hz-hi[i];hi[i]=Hz-l;Cb};Qf(Ch[i],L7 H1;xc[i]=0;Xg<i;j++){Qf(SR[i*N+j],SR[j*N+i]);Qf(Li[W3,Li[j]H1;Qf(tax[W3,tax[j]H1;Qf(Xc[W3,Xc[j]H1;Qf(dead[W3,dead[j]H1;}}Zb t=0;t<Qk;t Hd a Yg;Wa(a,N,-1);Yf Yb Qt[t]Zr v>=0)a[v]=u;}Ye Y5.Yt[u][t]=a[u];}Y5.B4;Z4 flip=[&](Zo&x){Tb(x.p.Ym,x.p.Qj);x.W5(0,Hz);};Qf(Vy,Ui)Zr U7.H4){Survival tmp{};tmp.H4=U7.H4;Wa(tmp.X1,N,-1)V6 a Hd b=U7.X1[a]Zr b>=0)tmp.X1[b]=a,tmp.n[b]=U7.n[a];}U7=tmp;Vd Kx.periods Yb L9 Yg;Wa(L9,N,N)V6 a++){L9[Kx.Q7[a]]=a;Kx.Lg[a]=Hz-Kx.Lg[a];}copy_n(L9,
N,Kx.Q7)V6 a++){Kx.known[a][N/64]&=~(Qa(N%64))Yz Ho<a;b++H7&x=Kx.known[a][b/64];Z4&y=Kx.known[b][a/64]Zr((x>>(b%64))^(y>>(a%64)))&1)x^=Qa(b%64),y^=Qa(a%64);}}}flip(s);flip(K2);w.Wt s)Qd)w.Y8[Wz=w.Y8[k]+w.D[k];Ya<Hh;i++)Tb(net.p[i],net.p[i]+N)Xb lower Yg,upper Yg;Yf Yb a=Ka,b=Qh Yz v:V7[u])a=Xj a,Vw+1)Yz U0)b=Y2 b,Vw-1);lower[u]=a;upper[u]=b;}Vi local=.47,dis=.65,Xa=.72;Ye V5(Xc[Wc>-100. Yb i=Kl,j=Vw;Z4 penalty=Vo a,Zc k,Zc d Yb Qn=k-(d<k)Vn charge=Za((Yn[k]T2[d])*T9[a]-(Yx[k]By[d])*O[a])*Xy;Zc Jl=Xj 0,Xj lower[a]-Qn,Qn-upper[a]));Zd Xa*V3 charge,-.4*Td,2.*Td)+dis*Td*Y2 1.,.24*Jl);}Vn fee=Y2 penalty(u,j,i),penalty(v,T3,j));Xc[Wc=sv(Kb*Yh-Ku(Kb-.075*Tp-local*(fee+Td*.55*abs(i-j)/N);}Jn;Jz;}Ze Vz archEvery=32,archLen=5;Ze constexpr Za archStart=.29,archHeat=1.3;Jc arch(Kv,RNG&r,Za Uu,Ul Jd=Ux(N)Zr Wq&&Ux(3)Ll)u=T4 Xb v=Lv[Ux(32)]Vj;if(Ux(3)Ll&&nr[u]){v=u;u=Ts[Ux(Y2 nr[v],5))]Wm b=Kl+1,c=Vw Zr b+2>c)Lo l=Y2 b,1+Ux(archLen)),q=Y2 N-c,1+Ux(archLen)Hx Ux(2))l=Ui[u]Zr Ux(2))q=Vy[v]Xb a=b-l,d=c+q;if(a<0||d>N)Lo lo0=Xj{b+1,Ka-4,V1-5}),hi0=Y2{c-1,Qh+6,Vs+5}Hx hi0<lo0)Yc ll L=Um,R=Yn[d]T2[c],P=Us,Q=Yx[d]By[c]Xb V2[d-1],i=a?Z3[a-1]:N,j=d==N?N:Z3[d],f=Z3[b],t=Z3[c-1];Zq Cg=Zl[i][f]+Zl[t][j]+Zl[Wc;Zq sub=Zl[i][x]+Zl[u][f]+Zl[t][v]+Zl[y][j]Vn temp=archHeat/Uu;Za Zz=0;Pivot::Pick Ci;Zb h=lo0;h<=hi0;h Hd k=Z3[h-1],z=Z3[h];Zq A=Cg+Zl[k][x]+Zl[y][z],B0=sub+Zl[k][z];V8 m;Tu=b;m.j=c;V0=d-1;Je=Zc(A&Xm-Zc(B0&Xm;Jg=Zc(A Jm-Zc(B0 Jm;Kk=(Yn[h]T2[b])*P-(Yx[h]By[b])*L+(Yx[c]By[h])*R-(Yn[c]T2[h])*Q;Za K3=coins[Kc&4095]*temp;Za raw=Je*Yh*Kg-Jg*2.e-6-Kk*Z2*Xy+K3;if(raw+Zw*w.Vu(m)<=Zz)Zf V8 p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;Z4 no=[]Wk{Yc}Xb X2=w.Vl(s,p,w.Vu(p),no)Zr X2==w.X6 Xu Xf=w.Vl(s,p2,w.Vu(p2),no)Zr Xf==w.X6 Ue Xp=Uc,1,Z2)+K3-Zw*(X2+Xf)Zr Xp<=Zz||!Y3,p)||!Y3,p2))Zf Zz=Xp;Ci={m,h,X2+Xf,Xp,Xp};Vd!Ci.mid)Yc Pivot::apply(s,w,Ci)Zr!w.X8)Yj Yr}Ys Drift{J4 lag[32]Yg;Zc at=Tn ema=-1;Za observe(Yw,Zc n,Za goal,Zc Kn,Za Tg,Za Q2 Yb different=0,index=at++%n;Vv Jd=Up],v=Uf(T3);different+=lag[index][u]!=v;lag[index][u]=v;Vd at<=n)Zd 1.;Za Br=(different+.05*N)/(Kn+.05*N)Vn ref=(N*(1.-exp(-Tg*8192*n*.46/N))+.05*N)/(goal+.05*N)Vn rel=V3 Br/ref,.35,2.5)Zr ema<0)ema=rel;ema+=.17*(rel-ema);Zd pow(ema,Q2);}}drift;Yd anneal(Zk,X7,Ln,Za heat=Uh,Za mu0=Bb Y1 heat>.5&&N>=50)K1(Ql+s.G));Vi curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;V9 mode=1,Yy=4,bias=6;Vi factor=2.09,initprice=0.71,pEnd=0.747;scan=2;term=.6;Za qq=1./L5;Jp=29000/(qq*100+.002);U1){xc[i]=0;Xg<N;++j)Li[W3=Zc(Jp*(qq*sv(i,j)-Ku(i,j)));}Jp*=Xy;Vi live=0.874,kept=1.4,rho=.27,Kz=.05;Za ema=-1;Zc hist Yg;Vv)hist[Up]]=Uf(T3);V9 chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Za&d:Bn Qg u=(Zt(1048576)+.5)/1048576.;d=-log(-log(u));}weightR=.9;limitR=.5;pruneR=.7;Td=Un;layers=7;recovery=2.18;nextK=24;stepK=5;Tc=.34;Vi grantW=0.76,gateW=1,radiusW=1.5;V9 freq=8;caution=.6;Bo=17;Vi lose=2.52;invK=stepK;if(invK&&N>=50)Uq Vn Xq=0;Vi ramp=lose*1.875,pivot=.018;V9 liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Ya<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP=5;conf=1.5;Q3=.06;rent=.05;Zh Yq adapt=N>=20,Xr=heat>0.5;if(Xr){Qk=Y5.slot=0;Wa(Vy,N,1);Wa(Ui,N,1);}Za Vf=0.001+38.0*Y2 0.01,Yh)Vn T0=adapt?Vf*(Xr?0.38:0.135):heat*estimateT0(s,Va,1)Vn Tend=adapt?Vf*0.055:T0*1e-4;Za Uu=Uh/T0,adj=Bb;long X1=Tn Xz=Zv,invDur=Uh/Xj 1e-9,Z1-Xz);Yj long Uv=0,Vc=0;Zn Hw;Zo peak;Za K6=-Z8;Zc arcs=0 Zj Zh
Z4&Qo:Kw)arcs+=Zc(Qo Yl);Zh Zq Zs=N<50?0u:(4*arcs<N?6:13);V9 fq=15-mode;if(Zs)initQ(Zs);Yq H5=Hi&&H8<=B;if(H5){Wa(Hw.U5,N,4);Hw.Wt s);Hw.U4=Kj Ye if(Ka||Qh!=Hz)Hw.U4=Zp}Za control=Uh;Zc Wi=0;Vi extra=(Hi)?initialExtraPrice(s):Bb;Za Zw=Bb,Z2=Uh;Z4 Th=[&](){H5=Zp if(!Wy)Zd;Z4 p=Qz(Z3)Zr X3(p)&&Ut<=B)s.Wt p);Y4 s=K2;Wy=0;Yj}Vn Js=.625;Za Ti=.45;Za wave=.34,wake=B3 pairA Yg,pairB Yg,paid Yg,np=0;Z4 clearWave=[&](Y1!Q5)Zd;Ya<np;i Hd a=pairA[i],b=pairB[i];SR[a*N+b]-=Zq(paid H1<<17;B8-=Zq(paid H1<<19;}Q5=Zp np=0;Lz.syncGE(Hx!Wy)Yj};constexpr Za sens=.92,goalTune=1.1,startLag=.28;Vz tau=15;Ze Pivot dual;RNG pivotRng(Va.s^0xabb195c18ULL)Zj;;Vc++Y1(Vc&255)Ll Qg t=Zv;tick=1+Bo+Zc(Vc>>10)Ly*invDur;Xq=Vb;if(Q5&&(Vb>=wake||Vb>=Ti||Vb>=Js||Vb>=.965))clearWave(Hx H5&&!Q5&&Vb>=wave&&Vb<.925&&Vb+.01<Ti&&Vb+.009<Js){wave=Vb+.036;wake=Vb+.007;Zc amount=V3 Zc(1.8e6/Uu),60,520)Yz k=1;k<N;k Hd a=Z3[k-1],b=Xx Zr Bk[a]<8||pivotRng.Z0(10)Ue loss=Ch[a]+L7[b]-B7+Ku(W0 Zr loss<-.55*Td)Zf pairA[np]=a;pairB[np]=b;paid[np++]=amount;SR[a*N+b]+=Zq(amount)<<17;B8+=Zq(amount)<<19;}Q5=Kj Lz.H0;Vd H5&&Vb>=Ti&&Vb<.956&&!(Vc&16383)){Ti+=.25;mirror(s,Hw,Zs);K6=-1e20;Z4 invert=[](Z4 Qo Yb Q7 Yg;Wa(Q7,N,-1);Vv)if(Qo[i]>=0)Q7[Qo[i]]=i;copy_n(Q7,N,Qo);};invert(hist);Yk<Y2 tau,drift.at);k++)invert(drift.lag[k]);Vd H5&&Vb>=archStart&&!(Vc&(archEvery-1)))Xg<Xj 1,256/archEvery);j++)Uv+=arch(s,Hw,Va,Uu,Lu)Zr H5&&dual.mode&&Vb>=dual.Xz&&Vb<.982&&!(Vc&(dual.every-1))&&dual.drive(s,Hw,pivotRng,Uu,Lu))++Uv;if(Hi&&Vb>=.08+U7.H4*.15)U7.Ta(s)Zr Hi&&!(Vc&16383))Kx.observe(s,Vb)Zr Hi Y1!Hh&&Vb>=net.Yt){K1(Yh);Jn;}net.save(s,Vb);Vd Hi&&Vb>=Js&&Vb<.975&&!Uz){Js+=.085;Zo b=K2;Za f=U3;net.solve(b,Z1,Xj 0,Hh-960)Hx U3>f+Wd&&U3-s.F()+Zw*Wy>(Z2-1)*(K2.Xa-H8)*Xy){s=K2;if(H5){Wy=0;Hw.Wt s);}}Vd N>=20&&(Vc&16383)Ll Y1!Vc||(Vc&Ve==0)Jz;Vd Zs Y1 Co)updateCoalitions(s,Va)Zr Xr&&(Vc&4095)Ll Qg f=s.F(Hx f>K6){peak=s;K6=f;Vd(Vc&Ve==0){Y5.save(peak);K6=-Z8;}Vd(Vc&511)Ll Jd=Jf Vc>>8)%N);rerank(s,u);rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,Zs);fillQ((u+1)%N,Zs);Vd Xr)Z2=Uh+initprice*extra*Xj Bb,Uh-Vb/pEnd);Vk mu0>Bb)Z2=Uh+mu0*Xj Bb,Uh-1.2*Vb);Vd H5 Qg u=Vb/stopsoft;if(u>=Uh)Th();Y4{if(Vc&&!Wy)++Wi;if(Vc&&Co){control=V3 control*exp(.10*(CH*.18-Wi/32.0)),.04,4.0);Wi=0 Zr!Hw.U4&&(Vc Vj)Ll)Hw.adjust(s);}Zw=Vf*.075*.25*control*pow(2.0/.075,u*u);}Vd adapt&&Vc&&Co Qg rate=(Uv-X1)/8192.0;Za decay=Zs&&Xr?fade:0.01;Za Tg=factor*(Zs?1.2:Uh)*(Xr?0.019:0.003)*pow(decay,Vb*(1+curve*(1-Vb))*cooldown)Xb changes=0;Vv Yb&h=hist[Up]],v=Uf(T3);changes+=h!=v;h=v;}Za goal=N*(1-exp(-kept*Tg*8192/N))Vn Br=changes/(goal+.02)Zr Hi){Br*=Kx.response;if(Vb>=startLag)Br*=goalTune*drift.observe(s,tau,goal,changes,Tg,sens);Vd ema<0)ema=Br;ema+=(Br-ema)*rho;Za step=V3-Kz*log(.025+live*ema+(1-live)*rate/(Tg+1e-6)),-.06,.06);adj=V3 adj+step,-1.8,Uh);X1=Uv;}Uu=Uh/(T0*pow(Tend/T0,Vb)*exp(adj));}Lj=recovery/Uu;V8 m;Za Wg=-1;if(Zs&&Vc%GRate==0 Y1!heatBath(Jy,Uu,Z2,H5?Zw:0,Wg))Zf}Vk Zs&&(Va.s>>60)<(Zq)mode Y1!((Va.s&7)?braid(Jy,Yy,bias):four(Jy,Yy,bias)))Zf}Vk Zs&&Jf Va.s>>60))<mode+fq Y1 Wk(Va.s>>48&15)<chance Y1!fan(Jy,Uu,Lu*Y2 10,Wy),Wg))Zf}Vk!quick(Jy))Zf}Vk!propose(Jy,Zs)Ue d=Uc,1,Z2)Zr H5 Yb L9=Hw.Vu(m)Vn Jq=Hv;Z4 rescue=[&]Ck bump Y1 Xw||Xq<pivot)Zd;Za grant=Jq*(lose+Xq*Xq*ramp)Zr Xq>=Tc+.01&&d+grant<=bump&&Jf Va.s>>34)&15)<freq Y1 d+grant+radiusW*Td<=bump)Zd;Z4 loss=[&]Y7 Y1 Tt>=N)Zd 0.;Zc V2[b]Lb;Zd Ch[x]+L7[y]-B9+(e Jm*Ko;}Vn opt
=Xj{loss(V4-1,Jh),loss(V0,V4),loss(Jh-1,To)});grant=gateW*grant+grantW*opt;Vd d+grant>bump&&Y3,m)){W6=Xq>=Tc?layers:0;if(Lk(s,Hw,m,d+Jq,Lu,W6)){++Uv Zr!Wy)Yj}}}Zr d+Jq+Zw*L9<=0){rescue(0);Zf}Z4 U6=Vo x){Zd d+Jq<=Zw*x;}Xb Xp=Hw.Vl(s,m,L9,U6)Zr Xp==Zn::X6||U6(Xp)Y1!Xw&&Xq>=pivot Yb z0=Z3[V4],z1=Z3[Jh]Xb pay=Hw.U4?0:Hw.Xc[V4]*Hw.Xd(z0,V4+To-Jh)+Hw.Xc[Jh]*Hw.Xd(z1,V4);rescue(Zw*(pay-L9));}Zf Vd!(Xw==2?fourPrec(W1:Xw?K0(W1:Y3,m))Y1!Xw&&Zc(Va.s>>50&15)<liftR&&lift(s,m,Hw,Jq,Lu,Va)){Uv++Zr!Wy)Yj}Zf Vd!Xw)turn(s,Hw,m,Xp);Y4{Vp;Hw.Ta(s,m,Xp);}}Y4{if(d<0&&d+(Hv)<=0 Tr!Q4(W1)Zf Vp;}Uv++Zr!Wy&&(d>0||H5||Z2!=Uh)&&H8<=B)Yj}clearWave();Th();Yj Wq=0;}Ze uint16_t J5 Bz;Vh Vm=0;Yd buildNetEdges(Y1!Hh){Vm=0;Zd;}U1)memset(J5[i],0,sizeof(uint16_t)*N)Yz r=0;r<Hh;++r){Zh X4*Qo=net.p[r];Yk+1<Hk)J5[Qo[k]][Qo[Wz]++;}Vm=Hh;}Lm J6 Y7 Y1 Tt<0||a>=N||b>=N||!Vm)Zd Bb;Zd Y2 Uh,Za(J5[a][b])/Vm);}Ys Band{using U64=Zu;Ys Ki{U64 a,b;Ki operator&(Ki x Jj{a&x.a,b&x.b};}Ki operator|(Ki x Jj{a|x.a,b|x.b};}Yu mark(Zc k){(k<64?a:b)|=Qa(k&63);}Yu del(Zc k){(k<64?a:b)&=~(Qa(k&63))Wm Ws(Jj a?Xn(a):64+Xn(b)Wm pop(Y1 a Yb i=Xn(a);a&=a-1;Zd i Wm i=Xn(b)+64;b&=b-1;Zd i;}Yq has(Zc k Jj((k<64?a:b)>>(k&63))&1 Wm Yv(Jj Bs(a)+Bs(b);}operator Yq(Jj a||b;}};Ze Ki Y8(Zc i){Zd{i<64?(Qa i)-1:He,i<=64?0ULL:(Qa(i-64))-1};}Ze Vz M=128,H=1<<16,W=1024,K=24;Ys Job{Zc at,to,early,late,Q6,X1,Wo,Z1;ll o,p;Ki V7,pref;};Ys Line{Ki rem,due;Zc tm,X1;Zq hash;Za Xo;};Ys Ed{Za raw,f;Zq code;Zc src;J4 J7;};Ys Back{J4 father,J7;}Xb Yy=244,degree=15,Jr=112,cap=6;Za W7=1.;Za fee=0.188,noise=.044,alpha0=.24,disp=.12;Zc cutbin[W*(K+8)]Vn margin=.11,bins=126;Za noise0[4096]Vn wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Yg={}Xb tries=5,land=2;Za breadth=1.04,capRange=.6,wide=1.4;Hn>select(B5 Yb n=Y2{N,126,Jr/2+Zt(Jr)}Hx Qc>=chance Yb Xz=Zt(N-n+1)Zr Zt(5)Ll)Xz=Zt(2)?0:N-n;Wa(brk,N,1);Zd{Xz,Xz+n}Wm Yv=Y2 land,(n+10)/11)Vn K7=Un,cash Yg,Kh Yg;Zc Kp Yg,center[2]Xb X2=N,Xf Qu i=1;i<N;i Hd a=Up-1],b=Up]Vn ev=B7-Ku(W0;cash[i]=(ev-grip*(Ch[a]+L7[b]))/K7+mix*(Vm?J6(W0:U7.strength(W0);Kp[i-1]=i;}cash[0]=.5;Za g=1.e6;Zc Ws=Zt(N),Xv=Zt(N)Yz r=0;r<tries;r Hd i=1+Zt(Hz),a=Up-1]Xb num=Y2 Q1[a],14)Zr!num Xu u=X5[a][Zt(num)]Xb j=Kl Zr!j||abs(j-i)<n/6||abs(j-i)>capRange*N Ue b=cash[i]+cash[j]+(Ch[a]+L7[u]-sv(a,u)*Yh+Ku(a,u))/K7;if(b<g)Ws=i,Xv=j,g=b;}center[0]=Ws;center[1]=Xv;Za fuzz=wobble*(.5+Qc)Vn w=wide*Y2 N,Xj n,Zc(n*(1+Qc))))Yz i=1;i<N;++i Yb d=N;Xg<Yv;j++)d=Y2 d,abs(i-center[j]))Vn z=(d*Yv-.42*n)/w;Za near=z;Kh[i]=near+breadth*cash[i]-fuzz*Bn[X9 Vj];brk[i-1]=0;}J3(Kp,Kp+n-1,Kp+Hz,[&]Jw Kh[a]<Kh[b];});Yk<n-1;k Hd i=Kp[k];X2=Y2 i,X2);Xf=Xj i,Xf);brk[i-1]=1;}X2=Xj 0,X2-1);Xf=Y2 N,Xf+1)Zr X2<n/6)X2=0;if(N-Xf<n/6)Xf=N;Zd{X2,Xf}Wm K8=0,tab[H]={},loc[H],own Yg,Q9[M],Uj;Zq Wf[M]Vn Xo[M][M],share[M],Q3[M],Wh,K7;ll po[M],pp[M]Xb pi[M];Job J7[M];Ed pool[W*(K+8)];Line X0[W],after[W];Back route[M][W];Band(){RNG gen(212733)Zj Z4&x:Wf)x=gen.Yt();}Za w Y7)Zh{Zi e=B8;Zd(e&Xm*Wh-(e Jm*Ko;}Yu prepare(B5,Zc l,Zc r,Yq T1){K7=Un;Wh=Yh*Kg;Zc m=0;Wa(own,N,-1)Yz i=l;i<r;Yb j=T3;Y6 j<r&&!brk[j-1])++j;Job&z=J7[m++];z.at=i;z.to=j;i=j;}Uj=m;if(T1)Tb(J7,J7+m);po[0]=pp[0]=pi[0]=0;Ya<m;i++H7&z=J7[i]Xb a=z.at,b=z.to;Zc low=0,K6=N;Wl Jd=Xx;own[u]=i;low=Xj low,Ka-k+a);K6=Y2 K6,Qh-k+a);}z.Wo=b-a;z.early=T1?r-K6-z.Wo:low-l;z.late=T1?r-low-z.Wo:K6-l;z.o=Um;z.p=Us Zr T1)Qf(z.o,z.p);z.Q6=Z3[T1?b-1:a];z.X1=Z3[T1?a:b-1];po[T3]=po[i]+z.o;pp[T3]=pp[i]+z.p;pi[T3]=pi[i]+z.Wo;Q9
[i]=i;}sort(Q9,Q9+m,Lw){Zd J7[i].late<J7[j].late;});Ya<m;i++)J7[Q9[i]].Z1=i;Zc Vu=l?Z3[l-1]:N,Yt=r<N?Z3[r]:N;J7[m].X1=T1?Yt:Vu;J7[m].Q6=T1?Vu:Yt;Z4 arc=[&]Jw T1?w(b,a):w(W0;}Yz Ub<=m;a++Jd=J7[a].X1,b=a==m?0:a+1,v=J7[b].Q6;Za z=arc(Kb;Q3[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(T1?L7[u]-Ch[v]:Ch[u]-L7[v]))+alpha0*(T1?L7[u]:Ch[u]));}Ya<=m;i++){Job&d=J7[i];d.pref={};d.V7={}Zr i<m)Y0=d.at;k<d.to;k Hd v=Xx Yz a:(T1?Kw[v]:Cm)Lq own[a]>=0&&own[a]!=i)d.V7.mark(own[a]);}Za Qe[K]Xb nn=0,ind[K]Xb k=i==m?0:T3;Xg<=m;j++Qg Vl=arc(d.X1,J7[j].Q6)-Q3[j]+share[j?j-1:m]-share[i];Xo[W3=Vl/K7;if(Vm&&j!=m&&j!=i&&j!=k Qg ns=T1?J6(J7[j].Q6,d.X1):J6(d.X1,J7[j].Q6)Zr ns>0.01)Vl+=0.12*K7*ns;Vd j==m||j==i||j==k Ue z=Vl-disp*K7*(.014*abs(pi[k]-pi[j])+.2*Y2 4,Xj{0,J7[j].early-pi[k],pi[k]-J7[j].late}))Hx nn==degree&&Qe[nn-1]>=z Xu t=Y2 nn,degree-1);Y6 t&&Qe[t-1]<z)Qe[t]=Qe[t-1],ind[t]=ind[t-1],--t;Qe[t]=z;ind[t]=j;nn=Y2 nn+1,degree);}Xg<nn;j++)d.pref.mark(ind[j]);}}Yu scan(Zk,X7,Zc l,Zc r,Yq T1,Za Tf){prepare(s,Va,l,r,T1)Xb m=Uj;Line*x=X0,*y=after;x[0]={Y8(m),Y8(m),0,m,0,0}Xb n=1,Zz=-1,ix=Tn K6=1.e-12,low=-1.;Zc owner=0,id0=-1;Za ev=fee*K7*(.4+1.2*Qc),eta=noise*K7*1.7*Qc Vn inv=W7*Xy/K7;ev/=K7;eta/=K7;Ya<4096;i++)noise0[i]=eta*Bn[X9 Vj];Yk<m&&n;k++Y1!(k&3)&&Zv>Tf)Xi Zc num=0;K8++Xb counts[256]={}Vn floor=low-margin;Ki suffix={~Y8(k+1).a&Y8(m).a,~Y8(k+1).b&Y8(m).b}Yz j=0;j<n;j++H7&t=x[j];Ki a=t.rem;Zc w=Q9[t.due.Ws()],expires=J7[w].late,at=t.tm;if(expires<at Xu v=t.X1;Ki heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Xb gaps=heads.Yv();Ki Kq=(heads|J7[v].pref)&a;Zc Bi=heads.Ws(Hx Bi+1<m&&a.has(Bi+1))Kq.mark(Bi+1)Zr expires==at)Kq={},Kq.mark(w);Y6 Kq Yb i=Kq.pop();Z4&z=J7[i]Zr z.early>at||z.late<at||(i!=w&&expires<at+z.Wo)||(z.V7&a)Xu g=gaps+Zc(i&&a.has(i-1))+Zc(a.has(T3))-1;if(g>cap)Zf ll C=0;if(i!=Bi){Ki b=a&Y8(i);Y6 b Jd=b.Ws()Xb e;if(u<64){U64 Qy=(~b.a)&(He<<u)Zr Qy){e=Xn(Qy);b.a&=(He<<e)H6{e=64;b.a=0;}}Y4{U64 Qy=(~b.b)&(He<<(u-64));e=64+Xn(Qy);b.b&=(He<<(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Za d=t.Xo+Xo[v][i]-C*inv;Ki tail=a;tail.del(i)Zr tail.a==suffix.a&&tail.b==suffix.b Qg Xa=d+Xo[i][Wz Zr Xa>K6)K6=Xa,Zz=k,owner=j,id0=i;}Zq h=t.hash^Wf[i]Xb b=(h+Wf[i]*13585u)Hy;Za fit=d-ev*g+noise0[X9&4095]Zr fit<floor&&n>Yy/2&&h!=0 Xu e;if(tab[b]==K8&&pool[loc[b]].code==h&&pool[loc[b]].J7==i){e=loc[b]Zr d<=pool[e].raw)Zf counts[cutbin[e]]--H6 tab[b]=K8,loc[b]=e=num++Xb bin=84+Zc(V3(fit-low)*bins,-84.,171.));counts[bin]++;cutbin[e]=bin;pool[e]={d,fit,h,j,(J4)i};}}Zc cap=Yy,K9=255;Y6 K9>0&&cap>counts[K9])cap-=counts[K9--]Zr num>=Yy)low+=(K9-84)/bins;Y4 low=Xj-2.5,low-.2);n Qu Ub<num&&n<Yy;a Hd b=cutbin[a]Zr b<K9||(b==K9&&--cap<0)Xu j=n++;Z4&c=pool[a]Xb i=c.J7;Z4&z=J7[i];Z4&t=y[j];t=x[c.src];route[k][j]={(J4)c.src,(J4)i};t.Xo=c.raw;t.rem.del(i);t.due.del(z.Z1);t.tm+=z.Wo;t.X1=i;t.hash=c.code;}Qf(x,y);Vd Zz>=0 Yb ids[M];ids[Zz]=id0;ix=owner;Y0=Zz-1;k>=0;k--H7 z=route[k][ix];ids[k]=z.J7;ix=z.father;}Z4 p=Z3;Zc a=T1?r-pi[Zz+1]:l;Yk<=Zz;k++H7&z=J7[ids[T1?Zz-k:k]]Yz j=z.at;j<z.to;j++)p[a++]=Z3[j];Vd!X3(p))Zd;if(Ut>B)W7=Y2 32.,W7*1.35);Y4{W7=Xj 1.,W7*.91)Zr scoreF(p)>s.F()+1.e-12)s.Wt p),Yj}}}Yu apply(Zk,X7,Za Tf){Y6 Zv<Tf H7[l,r]=select(s,Va)Xb a=r-l;scan(s,Va,l,l+a,Zt(2),Tf);}}};Yd polish(Zk,Ln){Z7>firstSucc(N),lastPred(N);Yq Ha=Kj Y6 Ha&&Zv<Z1){Ha=Zp Zb Ub<N&&Zv<Z1;a++)Zb Wo=1;Wo<=4;Wo++)Zb dir=0;dir<2;dir++)Zb d=1;d<N;d++){V8 m;Xw=0;if(dir==0){Tu=a+Wo;V0=Jh+d-1 H6
{Jh=a;V0=a+Wo-1;V4=a-d;Vd V4<0||V0>=N||Jh>V0)Xi Wn Zr Uc,1)>Wd&&Q4(W1){Vp;Ha=Kj}Vd Zv>=Z1)Xi U1 Yb fs=N,lp=-1;Bx:Kw[Up]])fs=Y2 fs,Vw)Yz u:V7[Up]])lp=Xj lp,Kl);firstSucc[i]=fs;lastPred[i]=lp;}Zb Ub+2<N&&Zv<Z1;++a Yb x=Z3[a],cMax=Y2{Hz,hi[x],firstSucc[a]-1})Yz c=a+2;c<=cMax;++c Yb y=Z3[c]Zr lo[y]>a||lastPred[c]>=a)Zf V8 m{};Xw=1;Tu=-1;V0=c;deltaSwap(W1 Zr Uc,1)>Wd&&L6(W1){Vp;Ha=Kj Xi}}}}Yj}Yd Qi(Zo&W8,Qr&We){Zo W9;W9.Wt We);Yq improves=W8.Xa>B?W9.Xa<W8.Xa:W9.Xa<=B&&W9.F()>W8.F()+Wd;if(improves&&X3(We)){W8=Lr(W9);Yp(W8);}Cj mergeChains(Zk,X7,Zc X2,Zc Xf,Za Hb){Ys Chain{Z7>jobs,required;Zg<ll>U8{0};}Uk[2];Z7>color(N,-1),Qe(N,0)Xb Xk=0;V9 run=1+Zt(6)Yz k=X2;k<Xf;Yb Tf=Y2 Xf,k+1+Zt(run))Zj;k<Tf;++k Yb v=Xx;Chain&c=Uk[Xk];color[v]=Xk;c Qb.Kt;Qe[v]=Zc(c Qb Yl);c.U8.Zm c.U8.Hf+Ji);}Xk^=1;Vd Tv.Xs)Zd;Zb d=0;d<2;++d)Bx:Uk[d]Qb Yb Bt Qu u:Cm Lq color[u]==1-d)Bt=Xj Bt,Qe[u]);Uk[d].required.Zm Bt);}V9 n0=Uk[0]Qb Yl,n1=Tv Yl,Tj=2*(n1+1);Vi Xl=-1e100;B2>dp((n0+1)*Tj,Xl);Zg<Zq char>Qq(dp Yl,0);V9 Vu=Uf(X2-1),after=Uf(Xf);Vi gainWeight=Ql+s.G);Z4 arc=Vo u,W2 gainWeight*sv(Kb Ur(Kb;};dp[0]=dp[1]=0;Ya<=n0;++i)Xg<=n1;++j Yb U9=i*Tj+2*j,k=X2+i+j;if(dp[U9]==Xl&&dp[U9+1]==Xl Xu prev0=i?Uk[0]Qb[i-1]:Vu,prev1=j?Tv[j-1]:Vu;ll Cf=L0+Yn[X2]+Uk[0].U8[i]+Uk[1].U8[j]Yz d=0;d<2;++d Yb h=d?j:i,other=d?i:j;Zh Chain&c=Uk[d]Zr h==Zc(c Qb Yl)||c.required[h]>other Xu v=c Qb[h]Zr k<V1||k>Vs Ue f0=dp[U9]+arc(prev0,v),f1=dp[U9+1]+arc(prev1,v)Xb dest=d?U9+3:U9+Tj;dp[Lp=Xj f0,f1)-Hb*Za(Cf*Ua)/B;Qq[Lp=f1>f0;}}Zc i=n0,j=n1,off=i*Tj+2*j;Zc d=dp[off+1]+arc(Tv.Hf,after)>dp[off]+arc(Uk[0]Qb.Hf,after);Z7>p=Z3;Y0=Xf-1;k>=X2;--k Yb Q7=Qq[i*Tj+2*j+d];Hj=d?Tv[--j]:Uk[0]Qb[--i];d=Q7;}Qi(s,p);Cj Hc(Zk,X7,Zc Yy,Zc maxRun,Za Hb,Ln){Ys Unit{Zc Bu,end,Bv,latest;ll U8,Z2;};Zg<Unit>Uj;Z7>owner(N)V6 Yb b=Y2 N,a+1+Zt(maxRun));Unit u{a,b,0,N,Um,Us}Yz h=a;h<b;++h Yb v=Z3[h];owner[v]=Uj Yl;u.Bv=Xj u.Bv,V1-(h-a));u.latest=Y2 u.latest,Vs-(h-a));}Uj.Zm u);a=b;}V9 n=Uj Yl;Yy=Y2 Yy,n);V9 masks=1<<(Yy-1),Jr=2*Yy,Wr=masks*Jr;Vi Xl=-1e100;Z7>needed(n*Yy,0)Yz X0=0;X0<n;++X0)Zb t=0;t<Yy&&X0+t<n;++t){Zh Unit&u=Uj[X0+t]Yz h=u.Bu;h<u.end;++h)Zb p:V7[Z3[h]]Yb idx=owner[p]Zr idx>=X0&&idx!=X0+t)needed[X0*Yy+t]|=1<<(idx-X0);}}Vi Wh=Ql+s.G);B2>link(n*(4*Yy+1))Yz Ub<n;++a)Zb b=Xj 0,a-2*Yy);b<Y2 n,a+2*Yy+1);++b Yb x=Z3[Uj[a].end-1],y=Z3[Uj[b].Bu];link[a*(4*Yy+1)+2*Yy+b-a]=Wh*sv(x,y)Ur(x,y);}B2>dp(Wr,Xl),Yt(Wr);Zg<Zq J4>back((n+1)*Wr);Z7>Yv(masks),advance(1<<Yy)Yz m=1;m<masks;++m)Yv[m]=Yv[m>>1]+(m&1)Yz m=1;m<(1<<Yy);++m)advance[m]=(m&1)?1+advance[m>>1]:0;dp[Yy-1]Qu Ja=0;Ja<n;++Ja Y1(Ja&7)Ll&&Zv>=Z1)Zd;fill(Yt.Ym,Yt.Qj,Xl)Yz m=0;m<masks;++m Yb X0=Ja-Yv[m]Zr X0<0||X0>=n Xu Jb=m<<1;if(n-X0<Yy&&(Jb>>(n-X0))Xu Qn=Uj[X0].Bu;ll Cf=L0+Yn[Qn]Yz Qy=Jb;Qy;Qy&=Qy-1){Zh Z4&u=Uj[X0+Uo(Qy)];Qn+=u.end-u.Bu;Cf+=u.U8 Wm Jt=((1<<Y2 Yy,n-X0))-1)&~Jb Zj;Jt;Jt&=Jt-1 Yb t=Uo(Jt),b=X0+t Zr(needed[X0*Yy+t]&~Jb)||Qn<Uj[b].Bv||Qn>Uj[b].latest Xu combined=Jb|(1<<t),Q8=advance[combined],dest=(combined>>(Q8+1))*Jr+Yy+t-Q8;Za Zz=Xl;Zc Q3 Qu z=0;z<Jr;++z Qg Kh=dp[m*Jr+z]Zr Kh==Xl Xu a=X0+z-Yy;if(a>=0)Kh+=link[a*(4*Yy+1)+2*Yy+b-a]Zr Kh>Zz){Zz=Kh;Q3=m*Jr+z;}Vd Zz==Xl)Zf Zz-=Hb*Za(Cf*Uj[b].Z2)/B;if(Zz>Yt[Lp){Yt[Lp=Zz;back[(Ja+1)*Wr+Lp=Q3;}}}dp.Qf(Yt)Wm z=max_element(dp.Ym,dp.Ym+Jr)-dp.Ym Zr dp[z]==Xl)Zd;Z7>p(N)Xb end=N;Zb Ja=n;Ja>0;--Ja Yb X0=Ja-Yv[z/Jr],idx=X0+z%Jr-Yy;Zh Z4&u=Uj[idx];end-=u.end-u.Bu;Bj(Lt+u.Bu,Lt+u.end,p.Ym+end);z=back[Ja*Wr+z];}Qi(s,p);Cj exactBudget
(Zk Y1 N>18||H8<=B)Zd;V9 Bq=1<<N;Zg<ll>Cf(Bq,L0),Zz(Bq,B+1);Zg<Zq char>Qq(Bq);Z7>Bt(N,0);Wv)Zb p:Cm)Bt[v]|=1<<p;Zz[0]Qu Vq=0;Vq<Bq;++Vq Y1 Vq)Cf[Vq]=Cf[Vq&(Vq-1)]+O[Uo(Vq)]Zr Zz[Vq]>B Xu Qn=__builtin_popcount(Vq)Yz X2=(Bq-1)^Vq;X2;X2&=X2-1 Yb v=Uo(X2)Zr(Bt[v]&~Vq)||Qn<V1||Qn>Vs)Zf ll Xa=Zz[Vq]+Cf[Vq]*Ua+Ji*POUT[v]Xb dest=Vq|(1<<v)Zr Xa<Zz[Lp){Zz[Lp=Xa;Qq[Lp=v;}}Vd Zz.Hf<=B){Z7>p(N)Xb Vq=Bq-1;Y0=Hz;k>=0;--k){Hj=Qq[Vq];Vq^=1<<Hj;}s.Wt p);Yj}}Jc smallSearch(Zk,Ln){Z7>We(N),Bt(N);Wv)Qw)Bt[v]|=1<<u;Zq visits=0;Yq stopped=Zp Z4 dfs=[&](Z4&&self,Zc k,Zc Vq,ll Cf,ll Xa,Za g,Za e)->Yu{if((++visits&4095)Ll&&Zv>=Z1)stopped=Kj if(stopped||Xa>B)Zd;if(k==N Qg f=logq(g)-Za(Xa)/B-0.002*e;if(f>U3){s.Wt We);Yj}Zd;}Wv Lq!(Vq&(1<<v))&&Vs<k)Zd;Wv Y1(Vq&(1<<v))||(Bt[v]&~Vq)||V1>k Xu X1=k?We[k-1]:-1;We[k]=v;self(self,k+1,Vq|(1<<v),Cf+Ji,Xa+Ua*Cf+POUT[v]*Ji,g+sv(X1,v),e+rv(X1,v));}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;Cj exactWindowDP(Zk,Ln Y1 Zv>=Z1)Zd;Zg<Z7>>C(N+1);Zg<ll>forcedO(N+1,L0)Xb maxC=0;Yk<=Hk){Wv Y1 Vs<k)forcedO[k]+=Ji;Vk V1<k&&Vs>=k)C[k].Kt;}maxC=Xj maxC,Wk C[k]Yl)Zr maxC>20)Zd;}Zg<Z7>>bitOf(N+1,Z7>(N,-1));Yk<=Hk)Zb Ho<Wk C[k]Yl;++b)Hm[C[k][b]]=b;Z4 solveLinear=[&]Ck Wh,Za Z2)->Z7>{Ys St{Zi Vq;X4 X1;Za Kh;Zc Qq;};Zg<Zg<pair<X4,X4>>>K5(N+1);Zg<Zg<St>>lay(2);lay[0].Zm{0u,-1,Bb,-1});Vz HSIZE=1<<20,MAX_ST=24000;Zg<Zu>hkey(HSIZE,He);Z7>hval(HSIZE,-1),Tk;Tk.reserve(16384);Yk<Hk Y1(k&7)Ll&&Zv>=Z1)Zd{}Xb Bw=0,Ju=-1;Z7>elig;Wv)if(V1<=k&&Vs>=k){elig.Kt Zr Vs==k Y1 Hm[v]>=0)Bw|=1<<Hm[v];Y4 Ju=v;}}Zc szK=Wk C[k]Yl,nextBit[22]Yz Ho<szK;++b)nextBit[b]=bitOf[Wz[C[k][b]];Ys EI{Zc v,ob,nb;Zi preq;};Zg<EI>einf;Bx:elig){Yq blk=Zp Zi preq Qu u:Cm Y1 Qh<k Xu bu=Hm[u]Zr bu>=0)preq|=1u<<bu;Y4{blk=Kj Xi}Vd!blk)einf.Zm{v,Hm[v],bitOf[Wz[v],preq});}Z4&curL=lay[k&1];Z4&Jv=lay[!(k&1)];Jv.clear()Yz Qn:Tk){hkey[Qn]=He;hval[Qn]=-1;}Tk.clear()Yz si=0;si<Wk curL Yl;++si){Zh St&st=curL[si];Zi missM=Ks Bw&~st.Vq;Zc nMiss=__builtin_popcount(missM)+(Ju>=0?1:0)Zr nMiss>1)Zf ll Cf=forcedO[k];Zi mm=st.Vq,proj=0;Y6 mm Yb b=Uo(mm);mm&=mm-1;Cf+=O[C[k][b]]Xb nb=nextBit[b]Zr nb>=0)proj|=1u<<nb;}for(Zh Z4&ei:einf Yb v=ei.v;if(ei.ob>=0&&((st.Vq>>ei.ob)&1u)Tr nMiss==1 Y1 Ju>=0 Y1 v!=Ju)Zf}Vk ei.ob<0||!((missM>>ei.ob)&1u))Zf Vd(ei.preq&~st.Vq)!=0)Zf Zi nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Vn lk=st.X1>=0?(Wh*sv(st.X1,v)Ur(st.X1,v)):Bb;Za nv=st.Kh+lk-Z2*Za(Cf*Ua+Ji*POUT[v])*Xy;Zu Wf=((Zu)nm<<10)|(Zu)(v+1)Xb h=Jf Wf*0x9e3779b97f4a7c15ULL)>>(64-20));Y6 hkey[h]!=He&&hkey[h]!=Wf)h=(h+1)&(HSIZE-1)Zr hkey[h]==He){hkey[h]=Wf;hval[h]=Wk Jv Yl;Tk.Zm h);Jv.Zm{nm,(X4)v,nv,si})H6{Zc ix=hval[h]Zr nv>Jv[ix].Kh){Jv[ix].Kh=nv;Jv[ix].Qq=si;}}}Vd Jv.Xs)Zd{}Zr Jv Yl>MAX_ST){J3(Jv.Ym,Jv.Ym+MAX_ST,Jv.Qj,[](Zh St&a,Zh St&b){Zd a.Kh>b.Kh;});Jv.U2(MAX_ST);}K5[Wz.reserve(Jv Yl)Zj Z4&v:Jv)K5[Wz.emplace_back(v.X1,v.Qq);}Z4&fin=lay[N&1]Zr fin.Xs)Zd{}Xb bi Qu i=1;i<Wk fin Yl;++i)if(fin[i].Kh>fin[bi].Kh)bi=i;Z7>ord(N)Xb ci=bi;Y0=N;k>=1;--k){ord[k-1]=K5[k][ci].Ws;ci=K5[k][ci].Xv;}Zd ord;}Vn Z2=Uh;Zb it=0;it<5&&Zv<Z1;++it Qg Wh=Ql+(Uz?s.G:K2.G));Z4 p=solveLinear(Wh,Z2)Zr p.Xs)Xi ll c=Ut Vn prevBest=U3;Qi(s,p)Zr c>B)Z2=Y2 1e6,Z2*2.5+0.5);Vk Z2>Uh)Z2=Xj Uh,0.5*(Uh+Z2));Vk it>=1&&fabs(U3-prevBest)<Wd)Xi}}Zc main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Vi TL=atof(envs("ROUTE_TL","4.75"));RNG Va(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);readAll();N=Wk Xt;L0=Xt;B=Xt;Qv.
U2(N);O.U2(N);T9.U2(N);POUT.U2(N);Ba=0;Vv){Qv[i]=readReal();O[i]=Xt;T9[i]=Xt;POUT[i]=Xt;Ba+=Qv[i];anchorCost+=T9[i]*L0+O[i]*POUT[i];}SR.assign(Zx)N*N,0)Kd<Zx)N*N;i++)SR[i]=Y2 B1,100000u)Kd<Zx)N*N;i++)SR[i]|=Y2 B1,1000u)<<17;Zc M=Wk Xt;Kw.Ww,{});V7.Ww,{})Yz e=0;e<M;e++Jd=Wk Xt-1,v=Wk Xt-1;Kw[u].Kt;Cm.Zm u);}lo.U2(N);hi.U2(N);Vv){lo[i]=Wk Xt-1;hi[i]=Wk Xt-1;}U=Ba+100.0*(Hz);Xy=Uh/Ck)B;propagateWindows();Vv)Cb}Vn maxRowS Qu Ub<N;a++Qg m Qu Ho<N;b++)m=Xj m,sv(W0);maxRowS+=m;}L5=Xj Uh,Ba+0.7*maxRowS);toll=.15;slotPrices();K1(Uh/L5);Uw;Cp>Q0;Z7>edf=Kr[](Zc,W2 Vt(v);}Hx edf.Xs||!X3(edf)){Vx none(N,0);edf.clear();edfFrom(none,0,&edf);}Q0.Zm{"edf",edf}Hx N>1)Q0.Zm{"sidney",Qz(sidneyOrder(Y2 TL*0.14,Zv+0.55)))}Hx N>1)Q0.Zm{"nn",Kr[](Zc X1,W2 X1<0?1e-9*Vt(v):wEdge(X1,v);})})Vn Qp=0;if(N>1&&N<=600)Q0.Zm{"cc",Qz(cycleCoverPath(Qp))}Hx N>10)jointSeeds(Q0,Va,TL*0.13);Zo Jk;Yq have=Zp Za bestSeedF=-Z8;ll Wb=numeric_limits<ll>::Xj)Zj Z4&[name,p]:Q0 Y1!X3(p))Zf ll c=Ut Vn f=scoreF(p);Yq better=!have||(c<=B&&(Wb>B||f>bestSeedF))||(c>B&&Wb>B&&c<Wb)Zr better){Jk.Wt p);have=Kj bestSeedF=f;Wb=c;}Vd!have Y1!X3(edf))Zd 1;Jk.Wt edf);}Yp(Jk);Yq exact=N<=10&&smallSearch(Jk,TL*0.8)Zr N>=2&&!exact){exactBudget(Jk);exactWindowDP(Jk,Y2 TL*0.25,Zv+0.45)Hx Jk.Xa>B){Hc(Jk,Va,7,1,1e10,TL*0.2)Yz Jo=0;Jo<8&&Jk.Xa>B&&Zv<TL*0.18;++Jo)mergeChains(Jk,Va,0,N,1e6)Yz restart=0;Jk.Xa>B&&Zv<TL*0.96;++restart){Zo Tl=Jk;if(restart%3==1){Zh Z4&p=Q0[Zt(Q0 Yl)].Xv;if(X3(p))Tl.Wt p);}budgetPhase(Tl,Va,Y2 TL*0.96,Zv+TL*0.065)Hx Tl.Xa<Jk.Xa)Jk=Lr(Tl)Zr Jk.Xa>B)Hc(Jk,Va,7,1+Zt(5),1e10,TL*0.96);}}Yp(Jk);{Zc mobility=0;U1)mobility+=hi[i]-lo[i]Vn cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;anneal(Jk,Va,TL*(N<50?.962:cutoff),.7);Jk=Uz?Jk:K2;if(N>=50&&!Uz Qg tm=Zv Zr Hh)Cq.945,tm+TL*0.05));buildNetEdges()Vn preBF=U3;Ze Band w;w.apply(Jk,Va,TL*.98)Zr Hh&&U3>preBF+Wd&&Zv<TL*.990){Jk=K2;Cq.992,Zv+TL*0.015),Xj 0,Hh-960));}}}Zo s=Uz?Jk:K2;polish(s,TL*0.994)Zr!Uz&&Zv<TL){s=K2;polish(s,TL);}}Qr&out=Uz?Jk.p:K2.p;string buf Qd){buf+=to_string(out[Bc?Hz-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;}
