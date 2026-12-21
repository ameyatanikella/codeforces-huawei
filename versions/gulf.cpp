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
#define Ux r.Z0
#define Uy IN[IP]==
#define Uz BEST.p.Xr
#define U0 v:succ[u]
#define U1 Z8<N;++i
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
#define Wv Ya++v
#define Ww assign(N
#define Wx Zn::Xd
#define Wy win.X9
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
#define Qc Vb.uni()
#define Qd ;Yk<N;k++
#define Qe rank
#define Qf swap
#define Qg ){Za
#define Qh hi[u]
#define Qi considerRoute
#define Qj end()
#define Qk Y4.Yv
#define Ql Uh/Xj Uh,Qsum
#define Qm memcpy
#define Qn pos
#define Qo row
#define Qp coverBound
#define Qq parent
#define Qr Zh Z7>
#define Qs ;memmove(p
#define Qt v=Y4.Yt[u]
#define Qu =0;Zb
#define Qw Zb u:V7[v]
#define Qx cutoff=Xj 0.,ans.Wf-noise)-center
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
#define Kn Y3{Zd(a<0||b<0)
#define Ko changed
#define Kp .000002
#define Kq ranking
#define Kr choices
#define Ks scheduleBy(
#define Kt (Zi)
#define Ku Zm v)
#define Kv .002*rv
#define Kw Zk,Zn&w
#define Kx succ
#define Ky flow
#define Kz remCount
#define K0 lambda
#define K1 precedenceSwap
#define K2 edgePrices
#define K3 BEST
#define K4 credit
#define K5 gain
#define K6 trace
#define K7 high
#define K8 unit
#define K9 generation
#define Ha minbin
#define Hb improved
#define Hc costWeight
#define Hd frontierSearch
#define He ++Yb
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
#define Hp b=0;b
#define Hq temp+(b-a)
#define Hr Yb p1=V4,p2=V1
#define Hs V8 m Zq!propose(Jw)Ue d=Uc
#define Ht Za)Gi*0.001;E=(Za)Ei*0.001
#define Hu ;Jg=Jf n1 Vr+(n2 Vr+(n3 Vr
#define Hv Jg+=Jf t Vr+(z Vr)-Jf l Vr
#define Hw Wg>=0?Wg:coins[Va&4095]/Uu
#define Hx win
#define Hy )Zq
#define Hz >>16
#define H0 N-1
#define H1 syncGE()
#define H2 [i])
#define H3 Zc(PIN H2,X5(lo H2,X5(hi H2
#define H4 (branch?Xu:Zz)
#define H5 seen
#define H6 soft
#define H7 0;Za
#define H8 ){Z4
#define H9 s.Xa
#define La ]Zq v<0)Yc
#define Lb Yw,RNG&r,V8&m
#define Lc ;Zi e=Zl[x][y]
#define Ld J8 Xh=V1,lenA=b-a,lenB=c
#define Le j He w=Xj 0,Xj LOK[j]-sh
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
#define Lz -Jf o1 Vr+(o2 Vr+(o3 Vr
#define L1 Zq t>Z1)Xi Za Vc=(t-Xz)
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
#define Te origin
#define Tf scal
#define Tg retried
#define Th stop
#define Ti target
#define Tj closeWindows
#define Tk reflect
#define Tl stride
#define Tm touched
#define Tn attempt
#define To logq(G
#define Tp V1+1
#define Tq tax[Wc
#define Tr minv[j]
#define Ts )Zf if(
#define Tt invQ[v]
#define Tu V4=a;Jh
#define Tv Uk[1]Qb
#define Tw Jh-V4,y=Tp-Jh,t Yg Zq x
#define Tx V5(rem[v]
#define Ty w[Zx)a*n+nxt
#define Tz ;mx=Xj mx,w);sum+=w*Xc
#define T1 rev
#define T2 -Yn
#define T3 i+1
#define T4 BADA[Ux(Wq)]
#define T5 p+x,Y9*y)
#define T6 s.W5(V4,V1);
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
#define Bh base
#define Bi copy
#define Bj trust
#define Bk cheapest
#define Bl crossVal
#define Bm shock
#define Bn timeoutR
#define Bo bound
#define Bp size
#define Bq ratio
#define Br __builtin_popcountll
#define Bs need
#define Bt begin
#define Bu earliest
#define Bv mustBitMask
#define Bw Zb v
#define Bx -Yx
#define By Yg Yg
#define Bz readMilli()
#define B1 Zg<Za
#define B2 indexRows()
#define B3 Yw,X8
#define B4 BESTV[a]
#define B5 sv(W0*Yh
#define B6 Zl[a][b]
#define B7 (e&Xl*Kg*Yh
#define B8 w=0;w<W;w++
#define B9 data0[i]={Zc(O H2,H3
Ys RNG{Zu s;explicit RNG(Zu x):s(x?x:88172645463325252ULL){}Zu Yt(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Za uni(){Zd(Yt()>>11)*(Uh/9007199254740992.0)Wm Z0(Zc n){Zd Wk(((Yt()Wu*(Zu)Kt n)Wu;}};Ze Zh char*envs(Zh char*k,Zh char*d){Zh char*v=getenv(k);Zd v?v:d;}Ze Vy IN;Ze Zy IP=0;Yd readAll(){IN.U2(1<<22);Zy Wo=0 Zj;;Y7 Wo==IN Yl)IN.U2(IN Yl*2);Zy r=fread(IN.data()+Wo,1,IN Yl-Wo,stdin)Zq r==0)Xi Wo+=r;}IN.U2(Wo);IN.Zm 0);}Yd skipWs(){Y5 IN[IP]&&(Uy' '||Uy'\n'||Uy'\r'||Uy'\t'||Uy'\v'||Uy'\f'))IP++;}Ze ll Xs{skipWs();ll Jy+Ud;Zd v;}Ze Zi Bz{skipWs();Zi Jy+Kt Ud;v*=1000;if(Uy'.'){IP++;Zi Vg=100;Y5 Xe{v+=Vg*Kt Ud;Vg/=10;}}Zd v;}Vh readReal(){skipWs()Vn Jy+Ud Zq Uy'.'){IP++Vn f=0.1;Y5 Xe{v+=Ud*f;f*=0.1;}}Zd v;}Vi N;Ze ll L0,B;Ze B1>Qv;Ze Zg<ll>O,T9,POUT;Ze Zg<Zi>SR;Ze Zg<Z7>>Kx,V7;J7>lo,hi;Vh Ba,U;Z6 Zi sr Kn?0u:T7;}Ln sv Kn?Bb:(Za)(T7&0x1FFFFu)*0.001;}Ln rv Kn?Bb:(Za)(T7 Vr*0.001;}Ln logq(Za G){Zd U==0?Bb:log(Xj Ba+G,Wd));}Vh Xy=Uh;Ln dlogqFast(Za G,Za invQG,Za dG Y7 U==0)Zd Bb;if(invQG>Uh||Ba+G+dG<Uh)Zd To+dG)-To)Vn x=dG*invQG;if(x>=0.05||x<=-0.05)Zd To+dG)-To);Zd x*(Uh-x*(0.5-x*(Uh/3.0-x*0.25)));}Ln fastAccept(Za z Qg zc=z>-20.0?z:-20.0;zc=zc<Bb?zc:Bb;int32_t Qy=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Qm(&r,&Qy,sizeof r)Vn v=z>-20.0?(Za)r:Bb;Zd z>=Bb?Uh:v;}Jc Bc;Ze ll anchorCost;Ze ll fullCost(Qr&p){ll ctx=0,c=anchorCost;Zb a:p){c+=T9[a]*ctx;ctx+=O[a];}Zd c;}Yd fullGEi(Qr&p,ll&Gi,ll&Ei){Gi=Ei=0;Yk+1<N;k++){Zi v=SR[Zx)Hk*N+p[Wz];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Yd fullGE(Qr&p,Za&G,Za&E){ll Gi,Ei;fullGEi(p,Gi,Ei);G=(Ht;}Vh scoreF(Qr&p Qg G,E;fullGE(p,G,E);Zd To)-(Za)Ut/(Za)B-0.002*E;}Jc X4(Qr&p Y7(Zc)p Yl!=N)Yc Z7>Qn(N,-1)Qd Y7 Hk<0||Hk>=N||Qn[Hk]!=-1)Yc Qn[Hk]=k;}Ye{if(Qn[u]<Ka||Qn[u]>Qh)Yc Zb U0)if(Qn[u]>=Qn[v])Yc}Yr}Ys Data{Zc o,p;X5 e,l;};Ze Data data0 Yg;J7>topo;Vi Lf=0;Ze Zg<Zu>L3,L4;Wj isAnc Y3{Zd(L3[Zx)a*Lf+(b>>6)]>>(b&63))&1ULL;}Wj hasInter Y3{Zh Zu*da=&L4[Zx)a*Lf],*ab=&L3[Zx)b*Lf]Yz w=0;w<Lf;++w)if(da[w]&ab[w])Yr Yc}Wj Bd Y3{Zd a!=b&&!isAnc(W0&&Xj lo[a]+1,lo[b])<=Y1 hi[a]+1,hi[b])&&!hasInter(W0;}Yd propagateWindows(){Z7>Lg(N,0);Ye Zb U0)Lg[v]++;topo.clear();Z7>st;Ye if(!Lg[u])st.Zm u);Y5!st.Xr Jd=st.Hg;st.pop_back();topo.Zm u)Yz U0 Lr--Lg[v]Lm)st.Ku Wm W=(N+63)/64;Lf=W;Zg<Zu>desc(Zx)N*W,0),anc(Zx)N*W,0)Yz i=H0;i>=0;i--Jd=topo[i]Yz U0){desc[Zx)u*W+v/64]|=Qa(v%64)Yz B8)desc[Zx)u*W+w]|=desc[Zx)v*W+w];}}Vv Yb v=topo[i]Yz u:V7[v]){anc[Zx)v*W+u/64]|=Qa(u%64)Yz B8)anc[Zx)v*W+w]|=anc[Zx)u*W+w];}}L3=anc;L4=desc;Z4 members=[&](Zh Zg<Zu>&bs,Zc u){Z7>out;Zb B8){Zu x=bs[Zx)u*W+w];Y5 x Yb b=Xm(x);out.Zm w*64+b);x&=x-1;}}Zd out;}Yz round=0;round<4;round++){Yq Ko=Zp Zb i=H0;i>=0;i--Jd=topo[i];Z7>d=members(desc,u)Zq d.Xr)Zf Z7>hs;Bw:d)hs.Zm Vs);sort(hs.Ym,hs.Qj)Xb Zz=Qh Zj Zy k=0;k<hs Yl;k++)Zz=Y1 Zz,hs[k]-Wk(k+1)Hy Zz<Qh){Qh=Zz;Ko=Kj}}Vv Yb v=topo[i];Z7>a=members(anc,v)Zq a.Xr)Zf Z7>ls;Zb u:a)ls.Zm Ka);sort(ls.rbegin(),ls.rend())Xb Zz=V2 Zj Zy k=0;k<ls Yl;k++)Zz=Xj Zz,ls[k]+Wk(k+1)Hy Zz>V2){V2=Zz;Ko=Kj}Vf!Ko)Xi}}Jc edfFrom(Zh Vy&L5,Zc Xz,Z7>*out=nullptr){Z7>Lg(N,0);Ye if(!L5[u])Zb U0)Lg[v]++;Zg<Z7>>bucket(N+1);priority_queue<Ho>,Zg<Ho>>,greater<Ho>>>ready;Z4 release=Xx v,Zc k Y7 V2<=k)ready.push({Vs,v});Y6 bucket[V2].Ku;};Ye if(!L5[u]&&Lg[u]Lm)release(u,Xz)Yz k=Xz;k<N;k++){Bw:bucket[k])ready.push({Vs,v});bucket[k].clear(Hy ready.Xr)Yc Z4[h,v]=ready.top();ready.pop(Hy h<k)Yc if(out)out->Ku Yz w:Kx[v]Lr--Lg[w]Lm)release(w,k+1);}Yr}Hh Priority,class OnPick
>J7>L6(Priority Be,OnPick onPick){Z7>Bf(N),due(N),We;Vy L5(N);Wv){Bf[v]=V7[v]Yl;++due[Vs];}Yk<Hl Yb Yv=0,cut=k Zj;cut<N;++cut){Yv+=due[cut]Zq Yv>=cut-k+1)Xi}Zc Zz=-1,X1=k?We.Hg:-1;Za Xn=-Z9;Wv Y7 L5[v]||Bf[v]||V2>k||Vs>cut||Vs<k Ue x=Be(X1,v)Zq x>Xn){Zz=v;Xn=x;}Vf Zz<0)Zd{};We.Zm Zz);L5[Zz]=1;--due[hi[Zz]]Yz v:Kx[Zz])--Bf[v];onPick(Zz);}Zd We;}J7>Ks Zh function<Za(Zc,Zc)>&Be){Zd L6(Be,[]Wk{});}J7>Qz(Qr&desired){Z7>Qe(N)Qd)Qe[desired[k]]=k;Zd Ks Xx,W2-(Za)Qe[v];});}Vh L7=Uh;Ln wEdge Y3{Zd sv(W0-0.002*L7*rv(W0;}Vh Vt(W2 Ji==0?1e18:(Za)Ua/(Za)Ji;}Ys Dinic{Ys E{Zc to;Za cap;Zc T1;};Zg<Zg<E>>g;Z7>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Yu add(Zc a,Zc b,Za c){g[a].Zm{b,c,Wk g[b]Yl});g[b].Zm{a,0,Wk g[a]Yl-1});}Yq bfs(Zc s,Zc t){fill(lvl.Ym,lvl.Qj,-1);lvl[s]=0;Z7>q{s}Kd<q Yl;i++)for(Z4&e:g[q[i]]Lr e.cap>Wd&&lvl[e.to]<0){lvl[e.to]=lvl[q[i]]+1;q.Zm e.to);}Zd lvl[t]>=0;}Za dfs(Zc v,Zc t,Za f Y7 v==t)Zd f;Zb&i=it[v];i<Wk g[v]Yl;i++){E&e=g[v][i]Zq e.cap>Wd&&lvl[e.to]==lvl[v]+1 Qg d=dfs(e.to,t,Y1 f,e.cap)Hy d>Wd){e.cap-=d;g[e.to][e.T1].cap+=d;Zd d;}}}Zd 0;}Za Ky(Zc s,Zc t Qg f=0;Y5 bfs(s,t)){fill(it.Ym,it.Qj,0);Y5 Za d=dfs(s,t,1e300))f+=d;}Zd f;}Vy sourceSide(Zc s){Vy H5(g Yl,0);Z7>q{s};H5[s]=1 Kd<q Yl;i++)for(Z4&e:g[q[i]]Lr e.cap>Wd&&!H5[e.to]){H5[e.to]=1;q.Zm e.to);}Zd H5;}};J7>Bg(Zh Vy&inSet){Z7>X2(N,0);V5(inSet[v])Qw)if(inSet[u])X2[v]++;priority_queue<pair<Za,Zc>>pq;V5(inSet[v]&&!X2[v])pq.push({Vt(v),-v});Z7>out;Y5!pq.Xr Yb v=-pq.top().Xu;pq.pop();out.Ku Yz w:Kx[v]Lr inSet[w]&&--X2[w]Lm)pq.push({Vt(w),-w});}Zd out;}J7>sidneyOrder(Lo){Vy rem(N,1)Xb Kz=N;Z7>out;Y5 Kz>0&&Zv<Z1){Z7>avail;Tx){Yq ok=Kj Qw)if(rem[u]){ok=Zp Xi}if(ok)avail.Ku Wm zero=-1;Bw:avail)if(Ji==0){zero=v;Xi}if(zero>=0){out.Zm zero);rem[zero]=0;Kz--;Zf}Zc bestV=avail[0]Yz v:avail)if(Vt(v)>Vt(bestV))bestV=v;Vy A(N,0);A[bestV]=1;Za K0=Vt(bestV),Vg=1;Tx)Vg+=Ua+K0*Ji Yz iter=0;iter<40;iter He s=N,t=N+1;Dinic d(N+2)Vn Qn=0;Tx Qg w=Ua-K0*Ji Zq w>0){d.add(s,v,w);Qn+=w;}Vk w<0)d.add(v,t,-w)Yz u:V7[v]Lr rem[u])d.add(v,u,1e300);}Za f=d.Ky(s,t)Zq Qn-f<=1e-9*Vg)Xi Vy X3=d.sourceSide(s),C(N,0)Vn sp=0,so=0;Zc cnt=0;Tx&&X3[v]){C[v]=1;sp+=Ua;so+=Ji;cnt++;Vf!cnt||so<=0)Xi Za nl=sp/so;if(nl<=K0*(1+Wd))Xi K0=nl;A=C;}Z7>part=Bg(A)Yz v:part){out.Ku;rem[v]=0;Kz--;}Vf Kz>0)Bw:Bg(rem))out.Ku;Zd out;}Yd jointSeeds(Zg<pair<string,Z7>>>&Q0,X8,Lo){Zg<ll>extra(N*N),initial(N);Yo++u)Wv){ll inversion=Xj 0LL,Ji*T9[u]-O[u]*Ua);extra[u*N+v]=inversion;initial[v]+=inversion;}Vj prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zj Za Z2:prices Y7 Zv>Z1)Xi Z4 loss=initial;Z4 Xn=Xx X1,W2 wEdge(X1,v)/L7-Z2*Za(loss[v])/B+0.04*Qc/N;};Z4 picked=Xx u){Wv)loss[v]-=extra[u*N+v];};Z4 We=L6(Xn,picked)Zq X4(We))Q0.Zm{"joint",Ls(We)});}}J7>assignment(Zh B1>&w,Zc n,Za sign){Vj INF=Z9;B1>u(n+1,0),v(n+1,0),minv(n+1);Z7>p(n+1,0),way(n+1,0);Vy used(n+1)Yz i=1;i<=n;i++){p[0]=i;Zc j0=0;fill(minv.Ym,minv.Qj,INF);fill(used.Ym,used.Qj,0);do{used[j0]=1;Zc i0=p[j0],j1=H7 Vl=INF;Vj*Qo=&w[Zx)(i0-1)*n]Yz j=1;j<=n;j++Lr!used[j]Qg Jj=sign*Qo[j-1]-u[i0]-v[j]Zq Jj<Tr){Tr=Jj;way[j]=j0;Vf Tr<Vl){Vl=Tr;j1=j;}}Xg<=n;j++Lr used[j]){u[p[j]]+=Vl;v[j]-=Vl Lt Tr-=Vl;j0=j1;}Y5 p[j0]!=0);do{Zc j1=way[j0];p[j0]=p[j1];j0=j1;}Y5 j0);}Zd p;}J7>cycleCoverPath(Za&Qp Yb n=N+1;Vj FORBID=-1e7;B1>w(Zx)n*n,FORBID)V6 a++)Zb Hp<N;b++Y7!Bd(W0)Zf w[Zx)a*n+b]=wEdge(W0;}Ya v++Y7 V2==0)w[Zx)N*n+v]=0;if(Vs==H0)w[Zx)v*n+N]=0;}Z4 p=assignment(w,n,-1);Z7>nxt(n)Yz j=1;j<=n;j++)nxt
[p[j]-1]=j-1;Qp Qu Ub<n;a++)Qp+=Ty[a]];Z7>cyc(n,-1);Z4 label=[&](){fill(cyc.Ym,cyc.Qj,-1)Xb c Qu s=0;s<n;s++Lr cyc[s]<0 Yb x=s;Y5 cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;}Zd c;}Xb ncyc=label();Y5 ncyc>1 Qg Zz=-Z9;Zc ba=-1,bb=-1;Zb Ub<n;a++Qg wa=Ty[a]]Yz b=a+1;b<n;b++Lr cyc[a]!=cyc[b]Qg g=Ty[b]]+w[Zx)b*n+nxt[a]]-wa-w[Zx)b*n+nxt[b]]Zq g>Zz){Zz=g;ba=a;bb=b;}}}Qf(nxt[ba],nxt[bb]);ncyc=label();}Z7>path;Zb x=nxt[N];x!=N;x=nxt[x])path.Zm x);Zd path;}Ys Zo{Z7>p,Qn;Zg<ll>PO,PP;ll Xa=0,Gi=0,Ei=H7 G=0,E=0,invQG=Uh;Yu H1{G=(Ht;invQG=(Ba+G>=Uh)?(Uh/(Ba+G)):2.0;}Yu Wt Qr&perm){p=perm;Qn.Ww,0);PO.Ww+1,0);PP.Ww+1,0);W5(0,H0);Xa=Ut;fullGEi(p,Gi,Ei);H1;}Yu W5(Zc a,Zc c){Y0=a;k<=c;k++){Qn[Hk]=k;PO[Wz=PO[k]+O[Hk];PP[Wz=PP[k]+T9[Hk];}}Za F()J9 To)-(Za)Xa*Xy-0.002*E Wm at(Zc k)J9(k<0||k>=N)?-1:Hk;}};Ys V8{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z6 Yu deltaBlock(Yw,V8&m Xh=V1;Zc pa=Uf(a-1),x1=Z3[a],xb=Z3[b-1],y1=Z3[b],yc=Z3[c],nc=Uf(c+1);Zi o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Ke+(n2&M)+(n3&M))-Jf o1&M)+(o2&M)+(o3&M))Hu)Lz);ll OA=Um,PA=Us,OB=Yn[c+1]T2[b],PB=Yx[c+1]Bx[b];Kk=OB*PA-OA*PB;}Wj precedenceBlock(Ld-b+1;if(lenA<=lenB){Wl)Zb y:Kx[Xw]Yb q=Z5[y]Zq q>=b&&q<=c)Yc}}Y6{Y0=b;k<=c;k++)Zb x:V7[Xw]Yb q=Z5[x]Zq q>=a&&q<b)Yc}}Yr}Wj feasibleBlock(Ld-b+1;Wl)if(k+lenB>hi[Xw])Yc Y0=b;k<=c;k++Lr k-lenA<lo[Xw])Yc Zd Y2,m);}Z6 Yu applyBlock(Yi Yb*p=Jv+V4,x=Tw<y){Qm(t,p,Y9*x)Qs,T5;Qm(p+y,t,Y9*x)Lt{Qm(t,T5 Qs+y,p,Y9*x);Qm(p,t,Y9*y);}T6}Z6 Yu deltaSwap(Yw,V8&m Hr;Zc Jz],a=Uf(p1-1),b=Z3[p1+1],c=Z3[p2-1],d=Uf(p2+1);Zi o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Ke+(n2&M)+(n3&M)+(n4&M))-Jf o1&M)+(o2&M)+(o3&M)+(o4&M))Hu+(n4 Vr)Lz+(o4 Vr);ll OM=Yn[p2]T2[p1+1],PM=Yx[p2]Bx[p1+1];Kk=(O[y]-O[x])*PM+O[y]*T9[x]+OM*T9[x]-O[x]*T9[y]-OM*T9[y];}Wj K1(J8 Hr,Jz]Yz z:Kx[x]Yb q=Z5[z]Zq q>p1&&q<=p2)Yc}Zb z:V7[y]Yb q=Z5[z]Zq q>=p1&&q<p2)Yc}Yr}Wj L8(J8 Hr,Jz]Zq hi[x]<p2||lo[y]>p1)Yc Zd K1(W1;}Z6 Yu applySwap(Yi){Qf(Z3[V4],Z3[V1]);T6}Z6 Zc pickDist(X8 Y7 N<=1)Zd 1;Zu r=Va;Zi hi32=Kt(r Wu,lo32=Kt r;Zc lim=(lo32<3435973837u)?Y1 H0,12):(H0);Zd 1+Wk(((Zu)hi32*Kt lim)Wu;}Ze Zg<Z7>>X6;J7>PREF,J1;Vh res Yg,L9 Yg,Xc By,Q1,bPrice,Ta;Vi Wp;Vh tax By,toll;Ze ll prof By;Vi lowP Yg,highP Yg;Yd slotPrices(){Yf Yb l=0,n=0;ll a Yg;V5(u!=v Y7 isAnc(Kb||Vs<=Ka)++l;Vk!isAnc(v,u)&&V2<Qh)a[n++]=Ji*T9[u]-O[u]*Ua;}sort(a,a+n);ll*p=prof[u];p[l]=0;Yk<n;++k)p[l+Wz=p[l+k]+a[k]Xb x=lowP[u]=Xj l,Ka),y=highP[u]=Y1 l+n,Qh);ll Bh=*min_element(p+x,p+y+1)Yz k=x;k<=y;k++)Hk-=Bh;}Ye Ya v He l=Xj lowP[u],lowP[v]-1),r=Y1 highP[u],highP[v]-1)Zq l>r){Tq=1e5;Zf}Z4 f=Xx k){Zd prof[u][k]+prof[v][Wz;};Y5 l<r Yb m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Y6 r=m;}Tq=Xy*f(l);}}Yd K2(Za t){Q1=.72;bPrice=.55;Ta=.48;Wp=4;Yo++u)Wv)Xc[Wc=Bd(Kb?sv(Kb*t-Kv(Kb-toll*Tq:-1e9;Zb Jm=0;Jm<Wp;++Jm){U1 Qg Zz=-1e6,Xu=Zz;Xg<N;++j Qg q=Jm%2?Xc[j][i]-res[j]:Xc[W3-L9[j]Zq q>Zz)Xu=Zz,Zz=q;Vk q>Xu)Xu=q;Vf Xu<-10)Xu=Zz<-10?0:Zz;Za&x=Jm%2?L9[i]:res[i];x=.55*x+.45*(bPrice*Xu+(1-bPrice)*Zz);}}}Yd alternatives(Yw){Zb Jm=0;Jm<2;++Jm){U1 Qg Zz=-1e6;Xg<N;++j Y7 Z5[Jm%2?i:j]==1+Z5[Jm%2?j:i]Ue q=Jm%2?Xc[j][i]-res[j]:Xc[W3-L9[j];Zz=Xj q,Zz);Vf Zz<-10 Ue&x=Jm%2?L9[i]:res[i];x=(x+Zz)*.5;}}}Yd Uw{X6.Ww,{})V6++a H8&Qo=X6[a]Yz Hp<N;++b)if(Bd(W0)Qo.Zm b)Xb Yv=Y1 24,Zc(Qo Yl));partial_sort(Qo.Ym,Qo.Ym+Yv,Qo.Qj,Xx x,Zc y){Zd Xc[a][x]-Q1*L9[x]>Xc[a][y]-Q1*L9[y];});Qo.U2(Yv);}PREF.assign(Zx)N*24,0);J1.Ww,0)V6++a){J1[
a]=Wk X6[a]Yl;Bi(X6[a].Ym,X6[a].Qj,PREF.Ym+Zx)a*24);}}Ys LinkHistory{Zc Yt Yg[16];Zr char pool Yg[16][16],options Yg[16];Yu B2{Vv)Xg<Yv;j He n=0;Yk<Yv;k++Lr Yt[i][k]>=0&&Yt[i][k]!=Yt[W3)pool[W3[n++]=k;options[W3=n;}}Zc alternative(Zc i,Zc j,Zr seed Yb n=options[W3;Zd n?pool[W3[(seed*n)>>8]:j Wm Yv=0,slot=0;Yu save(Yw){U1)Yt[Up]][slot]=Uf(T3);slot=(slot+1)&15;Yv=Y1 Yv+1,16);B2;}};Ze LinkHistory Y4;Vi Vz Yg,Ui Yg;Vi Bj Yg,active Yg,na;Vi rare,activeP;Vh conf,Q2;Yd updateCoalitions(B3 Y7 N<4)Zd;Vh ev Yg,tmp Yg;Z8+1<N;++i Yb a=Up],b=Up+1];ev[i]=B5 Ur(W0 Xb freq=0;Xg<Qk;j++)freq+=Y4.Yt[a][j]==b;Bj[a]=freq;ev[i]+=conf*(Kg+40*Yh)*freq/16.;tmp[i]=ev[i];}na=0;Bj[Z3.Hg]=0;Xg<N;j++Lr Bj[j]<rare)active[na++]=j;Zc qidx=((H0)*58)/100;J2(tmp,tmp+qidx,tmp+(H0))Vn thr=tmp[qidx]Xb Xz=0;U1 Y7 T3==N||ev[i]<thr||i-Xz+1>=16||!Zt(16)){Y0=Xz;k<=i;++k){Vz[Xw]=i-k+1;Ui[Xw]=k-Xz+1;}Xz=T3;}}}Vi BADA Yg,Wq=0;Vh BESTV Yg;Yd refreshBad(Yw){Ze pair<Za,Zc>Wf Yg;Zc n=0;Yk+1<Hl Yb a=Xw,b=Z3[Wz Vn v=B5 Ur(W0;Wf[n++]={v-Xj v,B4)-Ta*L9[b],a};}Wq=Xj 1,Y1 n,N/10));J2(Wf,Wf+Wq-1,Wf+n);Z8<Wq;++i)BADA[i]=Wf[i].Xu;}Jc propose(B3,V8&m,Zr Zs=0){Zu r0=Va;Zi b0=Kt(r0 Wu,b1=Kt r0;if(N>=5&&b0<(Zs?3650722201u:2018634629u)Yb x=Wk(((Zu)b1*Kt N)Wu,y;{V9 xb=Z5[BADA[((b1 Hz)*Kt Wq)Hz]],msk=-Wk((Wq!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}V9 px=Z3[x];Zh Zi cs=Y1 Zs?Zs:24u,Kt J1[px]);Zu r1=Va Xb prefDir=0;if(Zs&&Qk>=4&&(r1 Wu<1073741824u Yb v=Y4.Yt[px][Zt(Qk)La y=Vw;}Vk!cs||Kt(r1 Wu<687194767u)y=Wk(((Zu)Kt r1*Kt N)Wu;Y6{Zi k1=1u+Kt(((Zu)Kt r1*cs)Wu Xb entry=PREF[Zx)px*24+Zt(Wk k1)];y=Z5[entry&0xFFFF];prefDir=entry Hz;Vf Km Zu r2=Va Xb glim=(Zs||Kt(r2 Wu<2576980378u)?Y1 6,N):N;Zc Jn=1+Wk(((Zu)Kt r2*Kt glim)Wu;Zh Yq lt=x<y;Yq sd=(r2&1ULL)!=0;if(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zq Zs&&((r2>>42)&7ULL)<3ULL Yb clen=sd?Vz[Z3[y]]:Ui[px];Jn=clen Wm a1=sd?x+1:Xj 0,x-Jn+1),b1p=sd?y:x+1,c1=sd?Y1 H0,y+Jn-1):y-1;Zc b2=sd?Y1 x,y+Jn):Xj y+1,x-Jn+1);Xv=0;V4=lt?a1:y;Jh=lt?b1p:b2;V1=lt?c1:x;Wn;Yr}if(N>=3&&b1<1073741824u Yb p1=Zt(N),d=1+pickDist(Vb),p2=p1+d;if(p2>=N)Yc Xv=1;V4=p1;V1=p2;Jh=-1;deltaSwap(W1;Yr}Zi rl=Kt(Va Wu Xb Wo=1+(rl>=2362232013u)+(rl>=3435973837u)Zq rl>=3951369912u)Wo=4+Zt(5)Xb d=pickDist(Vb),i=Zt(N);Zh Yq fw=(Va&1ULL)!=0;Xv=0;V4=fw?i:i-d;Jh=fw?i+Wo:i;V1=fw?i+Wo+d-1:i+Wo-1;if(V4<0||Jh<=V4||V1<Jh||V1>=N)Yc Wn;Yr}Wj four(B3,V8&m,Zc Yy,Zc bias){Zu r=Va Xb x=Zt(N),y Zq(r&7)<2&&Wq)x=Z5[BADA[Zt(Wq)]]Xb u=Z3[x]Zq(r&24)&&J1[u])y=Z5[PREF[24*u+Zt(1+Zt(Y1 12,J1[u])))]Vo];Vk(r&32)&&Qk>=4 Yb Qt[Zt(Qk)La y=Vw Lt y=Zt(N)Zq Km Zc a=Y1 x+1,y),c=Xj x+1,y)Xb p=1+Zt(Yy),q=1+Zt(Yy)Zq(r&192)Lm)p=Vz[Z3[y]],q=Ui[u]Zq((r>>12)&15)<(Zr)bias)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q Lt b=a+p,d=c+q;if(a<0||b>=c||d>N)Yc Xv=2;Tu=b;V1=d-1;m.j=c;Z4 cross=Ly Yb x=Uf(i-1),y=Uf(j-1),v=Uf(i),w=Uf(j);Zi l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);T8 l&Ve+(h&Ve);Hv+(h Vr);};cross(a,c);cross(b,d);Kk=(Yn[d]T2[b])*(Yx[c]Bx[a])-(Yx[d]Bx[b])*(Yn[c]T2[a]);Yr}Wj fourPrec(Zh J0;Wl)Bw:Kx[Xw]Lr Vw>=b&&Vw<d)Yc Y0=c;k<d;k++)Bw:V7[Xw]Lr Vw>=b&&Vw<c)Yc Yr}Wj fourFeas(Zh J0;Wl)if(k+d-b>hi[Xw])Yc Y0=c;k<d;k++Lr k+a-c<lo[Xw])Lp step=d-c-(b-a)Zq step)Y0=b;k<c;k++Lr k+step<lo[Xw]||k+step>hi[Xw])Yc Zd fourPrec(W1;}Yd fourApply(J0;Zc temp Yg;Z4 p=Jv;Bi(p+a,p+b,temp);Bi(p+c,p+d,Hq)Qs+a+(d-c),p+b,(c-b)*Y9);Bi(temp,Hq,p+d-(b-a));Bi(Hq,Hq+(d-c),p+a);s.W5(a,d-1);}Wj Q3(J8){Zd Xv==2?fourFeas(W1:Xv==0?feasibleBlock(W1:L8(W1;}Z6 Yu applyMove(Yi Y7 Xv==2)fourApply
(W1;Vk Xv==0)applyBlock(W1;Y6 applySwap(W1;s.W4;}Ln deltaF(J8,Zc phase,Za Z2=Uh Y7 phase==0)Zd-(Za)Kk*Xy;Vj v=dlogqFast(s.G,Yh,(Za)Je*0.001)-Z2*(Za)Kk*Xy-(Za)Jg*2e-6;Zd(H9+Kk>B&&Kk>0)?-Z9:v;}Vh estimateT0(B3,Zc phase Qg sum=0;Zc cnt Qu it=0;it<4000&&cnt<600;it++){Hs,phase)Zq d<0&&isfinite(d)){sum+=-d;cnt++;}}Zd cnt?(sum/cnt)/0.9:1e-6;}Ze Zo K3;Vh U3=-Z9;Jc Q4;Yd Yp(Yw Y7 Q4)Zd;if(H9>B)Zd;Za f=s.F(Hy f>U3){U3=f;K3=s;}}Yd budgetPhase(Zk,X8,Lo){Zo Bk=s;Za T0=estimateT0(s,Vb,0),T=T0,Uu=Uh/T,Xz=Zv Zj long it=0;H9>B;it++Y7(it&255)Lm Qg t=Zv L1/Xj 1e-9,Z1-Xz);T=T0*pow(1e-4,Vc);Uu=Uh/T;}Hs,0)Zq d<0&&Qc>=fastAccept(d*Uu)Ts!Q3(W1)Zf Vp Zq H9<Bk.Xa)Bk=s;}s=Ls(Bk);}Ys Zn{Ze V0 X7=1000000;Yq U4=Zp Zc X9=0,Y8 Yg={},D Yg,U5 Yg;alignas(32)X5 LOK[528],HIK[528],Xc[528];Yu adjust(Yw){Yk<Hl Yb&w=U5[Xw];w=Vx w+(D[k]?2:-1),4,20);}Wt s);Yk<Hl)Y8[Wz=Y8[k]+D[k];X9=Y8[N];}Vi Xd(Zc v,Zc k){Zd Xj{0,V2-k,k-Vs});}Yu refresh(Yw,Zc k Yb v=Xw;LOK[k]=V2-k;HIK[k]=k-Vs;Xc[k]=U5[v];D[k]=Xc[k]*Xd(v,k);}Yu Wt Yw){Yk<Hl)Lu,k)Wm Vu(Zh V8&m)J9 X9?Y8[Tp]-Y8[V4]:0;}Hh Reject>Yq run(Zc Q5,Zc to,Zc sh,Zc&Xo,Reject&U6)Zh{Zb j0=Q5;j0<=to;j0+=16 Yb mx=0,sum=0;if(j0+15<=to){Zb j=j0;j<j0+16;Le,HIK[j]+sh))Tz[j];}}Y6{Zb j=j0;j<=to;Le,HIK[j]+sh))Tz[j];}Vf mx>8)Yc Xo+=sum;if(U6(Xo))Yc}Yr}Hh Reject>Zc Vl(J8,Zc Tb,Reject U6)Zh{if(U4)Zd 0;V9 a=V4,b=Jh,c=V1;if(Xv==2 Yb j=m.j,d=c+1,z=-Tb Zq!run(a,b-1,d-b,z,U6)||!run(j,c,a-j,z,U6)||!run(b,j-1,d-j-b+a,z,U6))Zd X7;Zd z;Vf Xv Yb V3[c],u=Xd(x,c),v=Xd(y,a)Zq Xj Kb>8)Zd X7;Zd Xc[a]*u+Xc[c]*v-D[a]-D[c]Wm Xo=-Tb;if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)Zd X7 Zq!run(a,b-1,c-b+1,Xo,U6)||!run(b,c,a-b,Xo,U6))Zd X7;Zd Xo;}Yu Tc(J8,Zc Xo Y7 U4)Zd;V9 was=X9;X9+=Xo;V9 a=V4,c=V1;if(Xv==1){Lu,a);Lu,c)Lt Y0=a;k<=c;++k)Lu,k)Zq X9){Y0=was?a:0;k<=(was?c:H0);++k)Y8[Wz=Y8[k]+D[k]Zq was&&Xo)Y0=c+2;k<=N;k++)Y8[k]+=Xo;}}};Vh rent;Ze Vj blend=0.253,alive=1.29,valuePrice=1.16;Ze Vj drop=2.4;Yd rerank(Yw,Zc u Yb i=Kl,Yv=H7 r=1./(Un)Vn Wf[24],Vg=0.002+100.0*Yh;Zc*Qo=PREF.data()+24*u;Bw:X6[u]Yb j=Vw,p=Uf(j-1)Vn join=sv(Kb*Yh Ur(Kb,lost=sv(p,v)*Yh Ur(p,v)Xb dv=Wx(v,i+(i<j)),du=Wx(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yn[j]T2[T3],pm=Yx[j]Bx[T3];dCv=Ji*pm-Ua*om;dCu=om*T9[u]-pm*O[u]Lt{ll om1=Yn[T3]T2[j+1],pm1=Yx[T3]Bx[j+1],om2=Yn[i]T2[j],pm2=Yx[i]Bx[j];dCv=om1*Ua-pm1*Ji;dCu=O[u]*pm2-T9[u]*om2;}Za penV=Vg*Y1 0.5,0.06*dv)+Vx 0.65*Za(dCv)*Xy,-0.5*Vg,2.0*Vg)Vn penU=Vg*Y1 0.5,0.06*du)+Vx 0.65*Za(dCu)*Xy,-0.5*Vg,2.0*Vg)Xb entry=((penV<=penU?2:1)<<16)|v;Za forgone=p<0?0:lost-res[p]Vn Xn=join-rent*Tq-Ta*forgone-(1-Ta)*L9[v]*Q1-Y1 penV,penU)-Vg*(0.25*abs(i-j)/N)Zq p>=0)Xn-=Q2*Vg*(Bj[p]/16.0)Zq v==X6[u].X0())Xn+=.35*Vg;Za z=join*r,reg=z-(L9[v]+res[u])*r,di=abs(T3-j),fee=r*Tq Vn pu=dCu*(r*Xy),pv=dCv*(r*Xy)Vn Lh=Vx Y1 pu+.1*du,pv+.1*dv),-1.,3.)Vn Hx=.29*Y1 8.,.2*Y1 du,dv))-.74*Y1 1.,.2*du)-.54*Y1 1.,.2*dv)Vn Li=1.9*z+3.02*reg-1.16*Xj 0.,reg)-1.18*forgone*r-1.37*Y1 1.,fee);Li+=Hx-.4*Y1 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X6[u].X0());Li-=alive*(p>=0?Bj[p]/16.:0.);Li-=valuePrice*(.39*Vx pu,-1.,3.)+.25*Vx pv,-1.,3.)-.24*Vx Y1 pu,pv),-1.,2.)+.71*Lh+.51*Vx Lh,0.,2.));Xn=(1.-blend)*Xn*(r*4.9)+blend*Li-drop*(T3==j)Xb k=Yv++;Y5 k&&Wf[k-1]<Xn){Wf[k]=Wf[k-1];Qo[k]=Qo[k-1];--k;}Wf[k]=Xn;Qo[k]=entry;}}Vh initialExtraPrice(Yw Qg sum=Bb;Wv)sum+=abs(Za(Ji)*Yx[N]-Za(Ua)*Yn[N])*Xy;Zd Vx 0.003*N/(sum+0.1),0.45,4.0);}Vi tableQ Yg[32],slotsQ[25][32];Ze Zi Zl By;Yd fillQ(Zc u,Zr sh Yb cs=Y1 sh,(Zr)J1[u]);Z8<32;++i Yb h=slotsQ
[cs][i];Lx[i]=cs?PREF[u*24+h]:u;}}Yd initQ(Zr sh){Z8<=N;i++)Zl[i][N]=Zl[N][i]=0;Y0=1;k<=24;++k Qg prob=0,g=0;Zc j Qu i=1;i<=k;++i)g+=Uh/i;Z8<k;++i){prob+=g/k;g-=Uh/(T3);Y5 j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Yo++u){fillQ(u,sh);Wv)Zl[Wc=(sr(Kb&Ve+((sr(Kb Vr<<19);}}Vi oldP=2,GAP=6,coalP=3;Wj quick(B3,V8&m){Zu r=Va Xb u=Jf Zu(Zi(r))*N)Wu Zq Zc(r>>Kf(r Hz Vo)*na)Hz];Vk(r&3)Lm&&Wq)u=BADA[((r Hz Vo)*Wq)Hz]Xb id=0,x=Kl,e=Lx[(r>>35)&31]Xb v=e Vo;if(Jf r>>47)&7)<oldP&&Qk>=4){id=((r>>56)*Qk)>>8;Qt[id]Zq v<0||Uf(x+1)==v){id=Y4.alternative(u,id,(r>>4)&255);Qt[id La}e=v Wm y=Vw Zq Km Yq X2=x<y;Yq X3=((e Hz)&&((r>>40)&3))?Yq(e Vr:Yq(r>>42&1)Xb Jn=1+Jf(r>>50 Vo)*GAP)>>14)Zq Jf r>>43)&7)<coalP)Jn=X3?Vz[v]:Ui[u];{if(X3?(x+Zc(X2)<V2-8||x+Zc(X2)>Vs+8):(y-Zc(X2)<Ka-8||y-Zc(X2)>Qh+8))Yc Vf!(e Hz)&&oldP>Zc(r>>47&7)&&Qk>=4 Yb ref=id;Jn=1;if(X3){Y5 y+Jn<N&&Y4.Yt[Z3[y+Jn-1]][ref]==Z3[y+Jn])++Jn Lt{Y5 x>=Jn&&Y4.Yt[Z3[x-Jn]][ref]==Z3[x+1-Jn])++Jn;}}Zc z=X3?y+Jn:x+1-Jn;Zc a=V4=X2?Y1 x+1,Xj 0,z)):y;Zc b=Jh=X2?(X3?y:x+1):Y1 x,Xj y+1,z))Xb c=X2?Xj y,Y1 N,z)):x+1;V1=c-1;Zc i=a?Z3[a-1]:N,j=Z3[b-1],k=Z3[c-1],A=Z3[a],D=Z3[b],C=c==N?N:Z3[c];Zi g=Zl[i][D]+Zl[j][C]+Zl[k][A],h=Zl[i][A]+Zl[j][D]+Zl[k][C];Je=Zc(g&Xl-Zc(h&Xl;Jg=Zc(g Jk-Zc(h Jk;Kk=(Yn[c]T2[b])*(Us)-(Yx[c]Bx[b])*(Um);Yr}Vi crossed Yg[6],xc Yg,scan;Vh term,Jo;Ze X5 Lj By;Z6 Zc Bl(Yw,Zc a,Zc c Jd=Z3[a-1],v=Z3[c-1],V3[c];Zd Lj[u][y]+Lj[v][x]-Lj[u][x]-Lj[v][y];}Yd pairCuts(Yw,Zc u Yb a=Kl+1,n=0,k[6]Zq a<N)Zb z=0;z<J1[u];z He b=Z5[PREF[24*u+z]Vo]Xb d=abs(b-a)Zq!b||d<2 Xt v=Z3[b-1],V3[b]Xb A=Wx(x,b)+Wx(y,a)Xb B=Wx(u,b-1)+Wx(v,a-1)Xb g=Bl(s,W0-Zc(term*28000*(Za(d)/N+.16*Y1 9,Y1 A,B)))Hy n>=6&&g<=k[5]Xt t=Y1 n,5);Y5 t&&k[t-1]<g)k[t]=k[t-1],Hm[t]=Hm[t-1],--t;k[t]=g;Hm[t]=y;n=Y1 6,n+1);}xc[u]=n;}Wj braid(Lb,Zc Yy,Zc bias Jd=Ux(N),x=Kl+1 Zq!xc[u]||x>=N)Lp y=Z5[Hm[Ux(1+Ux(xc[u]))]]Zq x>y)Qf(x,y)Zq!x||x+1>=y)Lp a=0,b=0,c=0,d=H7 Zz=-1e99;Xg<scan;j++){Zu w=Kc Xb i=1+Jf(w Wu*Yy)Wu Xb k=(w&15)<(Zr)bias?i:1+Jf(w>>8 Vo)*Yy)Hz)Xb A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zq!A||A<0||B>=C||D>=N Xt f=w&16?Bl(s,A,C):Bl(s,B,D);ll Xa=(Yn[D]T2[B])*(Yx[C]Bx[A])-(Yx[D]Bx[B])*(Yn[C]T2[A])Vn q=f-Xa*Jo;if(q>Zz)Zz=q,a=A,b=B,c=C,d=D,Kk=Xa;Vf!a)Yc Xv=2;Tu=b;V1=d-1;m.j=c;Z4 add=Ly Yb x=Up-1],y=Z3[j-1],v=Up],w=Z3[j];Zi l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);T8 l&Ve+(h&Ve);Hv+(h Vr);};add(a,c);add(b,d);Yr}Vh coins[4096];Vi multiK,nShift;Wj fan(Lb,Za Uu,Za Z2,Za slack,Za&Wg){Zu a=Kc,b=Kc Xb u=Jf Zu(Zi(a))*N)Wu Zq Zc(a>>Kf(a Hz Vo)*na)Hz];Vk!(a&3)&&Wq)u=BADA[((a Hz Vo)*Wq)Hz]Xb i=Kl+1,e=Lx[a>>35&31],v=e Vo;if(Zc(a>>46&7)<oldP&&Qk>=4){Qt[(a>>56)*Qk>>8 La e=v Wm j=Vw Zq i==j||i-1==j)Yc Yq X3=e Hz&&(a>>40&3)?Yq(e Vr:Yq(a>>42&1)Zq X3?Wx(v,i-(i>j))>8:Wx(u,j-(i<=j))>8)Lp x=i==N?N:Up],y=!j?N:Z3[j-1];ll q=Yn[j]T2[i],p=Yx[j]Bx[i]Vn P=Xy*Z2*p,Q=Xy*Z2*q;Zc Jn=Zc(a>>43&7)<coalP?(X3?Vz[v]:Ui[u]):1+Jf(a>>50)*nShift)>>14)Xb mn=i<j?(X3?j+1:0):j+1,mx=i<j?(X3?N:i-1):i-1;if(mn>mx)Lp k=X3?Y1 mx,j+Jn):Xj mn,i-Jn);Zi l=Zl[Wc,h=Zl[u][x]+Zl[y][v];Vj Vg=Yh*Kg;Za th=1/Uu,Zz=0;Zc kept=-1;Zb t=0;t<multiK;t He w=k+(X3?t:-t)Zq w>mx||w<mn)w=X3?mn+t-1:mx-t+1;if(w<mn||w>mx)Xi Zc o=w?Z3[w-1]:N,d=w<N?Z3[w]:N;Zi ge=l+Zl[y][d]+Zl[o][x],Tb=h+Zl[o][d]Xb dg=Zc(ge&Xl-Zc(Tb&Xl,dr=Zc(ge Jk-Zc(Tb Jk Vn Jp=coins[b&4095]*th;Za z=slack+dg*Vg-dr*2e-6-(Yn[w]T2 H2*P+(Yx[w]Bx H2*Q+Jp;if(z>Zz){Zz=z;Wg=Jp;kept=w;Je=dg;Jg=dr;Xi}b>>=12;Vf kept<0)Yc k=kept;V4=Y1{i,j,k});V1=Xj{i,j,k})-1;Jh=i+j+k-V4-V1-1;Kk
=(Yn[k]T2 H2*p-(Yx[k]Bx H2*q;Yr}Vi maxBlock,extendC;Jc lift(Yi,Zn&w,Za Jp,Ul,RNG&r Xh=Tp;Yq Xf=b-a<c-b;if(Y1 b-a,c-b)>4||c-a<3)Yc Zu keep[8]={};Z4&Qo=Xf?L4:L3;Z4 add=Xx v H8*p=&Qo[Lf*v]Yz z=0;z<Lf;z++)keep[z]|=p[z];}Xb l=Xf?b:a,h=Xf?c:b;Y0=Xf?a:b;k<(Xf?b:c);k++)add(Xw)Xb p Yg,t Yg,n=0,f=0;Yq spread=extendC&&Ux(16)<extendC;Zc Q6=-1;Zb d=0;d<h-l;d He k=Xf?l+d:h-d-1,x=Xw;Yq force=keep[x>>6]>>(x&63)&1 Zq!force&&spread&&k==Q6){force=Kj add(x);Vf force Y7 n>=maxBlock)Yc t[n++]=x;if(spread&&((Xf?Vz[x]:Ui[x])>1))Q6=k+(Xf?1:-1)Lt p[a+f++]=x;Vf!n||!f)Yc if(Xf){Bi(Lv+a,Lv+b,p+a+f);Bi(t,t+n,p+c-n)Lt{Td(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Bi(Lv+b,Lv+c,p+a+n)Wm dg=0,de=0,Vl=-w.Vu(m),u=Uf(a-1),v=u;ll po=Yn[a],dc Qu i=a;i<=c;i He x=i==c?Uf(c):p[i],y=Uf(i);Zi j=sr(u,x),k=sr(v,y);dg+=Zc(j&Ve-Zc(k&Ve;de+=Zc(j Vr-Zc(k Vr;u=x;v=y;if(i==c)Xi Zc d=Wx(x,i)Zq d>8)Yc Vl+=d*w.U5[x];dc+=(po-Yn[Z5[x]])*T9[x];po+=O[x];Vf H9+dc>B||dg*Kg*Yh-de*2e-6-Z2*dc*Xy+Jp<=Zw*Vl)Yc Bi(p+a,p+c,Lv+a);s.W5(a,c-1);H9+=dc;s.Gi+=dg;s.Ei+=de;s.H1;w.Tc(s,m,Vl);Yr}Vh Bm[65536],therm,baseNoise;Vi lenG,keepG;Jc heatBath(Lb,Za Uu,Ul,Za&Wg Yb a=(Wq&&Ux(4)Lm)?(Z5[T4]+1)%N:Ux(N)Xb Wo=Y1 N-a,Ux(16)<keepG?Vz[Z3[a]]:1+Ux(lenG))Xb b=a+Wo,V3[b-1],lo0=0,hi0=N-Wo;Zb i=a;i<b;i++Jd=Up];lo0=Xj lo0,Ka-i+a);hi0=Y1 hi0,Qh-i+a)Yz v:V7[u]Lr Vw<a)lo0=Xj lo0,Vw+1)Yz U0)if(Vw>=b)hi0=Y1 hi0,Vw-Wo);Vf lo0>hi0)Lp l=Uf(a-1),h=Uf(b);Z4 Xn=Ly){Zi z=sr(i,j);Zd Zc(z&Ve*Yh*Kg-Zc(z Vr*2.e-6;}Vn Q1=Z2*Xy*(Us),beta0=Z2*Xy*(Um)Vn c0=Xn(l,x)+Xn(y,h)-Xn(l,h)-Q1*Yn[a]+beta0*Yx[a];Zr Vq=Kc Vo;Za T=therm/Uu,ss=0;Zc Qn=-1;Za Zz=c0+T*baseNoise*Bm[Kc Vo]-Y1 2.e-3,Zw*8)Yz k=lo0;k<=hi0+Wo;k++Y7(k>=a&&k<=b)||(k<a?k:k-Wo)<lo0||(k<a?k:k-Wo)>hi0 Xt i=Uf(k-1),j=Uf(k)Vn z=Xn(i,x)+Xn(y,j)-Xn(i,j)-Q1*Yn[k]+beta0*Yx[k]Vn nx=Bm[(Vq+k)Vo]*T;if(z+nx>Zz)Zz=z+nx,Qn=k,ss=nx;Vf Qn<0)Yc V4=Y1 a,Qn);V1=Xj b,Qn)-1;Jh=Qn<a?a:b;Wn;Wg=Xj 0.,ss);Yr}Vi invK,invQ Yg[12],nr Yg;Yd Uq{Ya v He n=H7 Qe[12];Ye{if(Xc[Wc<-1e6 Ue x=Xc[Wc-Q1*res[u]Xb t=Y1 11,n)Zq n==12&&x<=Qe[11])Zf Y5 t&&x>Qe[t-1])Qe[t]=Qe[t-1],Tt[t]=Tt[t-1],t--;Qe[t]=x;Tt[t]=u;n=Y1 12,n+1);}nr[v]=n;}}Vi layers;Vh Te,Lk,recovery;Vh weightR,limitR,pruneR,Tf;Ze array<ll,3>oldKey[24];Vi W6;Vi tick,Bn;Vh caution;Vi dead By;Vi nextK,stepK;Z6 Yu turn(Kw,Zh V8&m,Zc Xo Y7 w.U4){Vp;Zd Wm*p=Jv+V4,x=Tw<y){Qm(t,p,Y9*x)Qs,T5;Qm(p+y,t,Y9*x)Lt{Qm(t,T5 Qs+y,p,Y9*x);Qm(p,t,Y9*y)Wm was=w.X9;w.X9+=Xo;Zc Xz=was?w.Y8[V4]:0;ll o=Yn[V4],r=Yx[V4]Yz k=V4;k<=V1;k He v=Xw;Z4&z=data0[v];Vw=k;Yn[Wz=o+=z.o;Yx[Wz=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Xc[k]=w.U5[v];w.D[k]=b*Xj 0,Xj l,h));w.Y8[Wz=Xz+=w.D[k];Vf w.X9 Y7!was)fill(w.Y8+1,w.Y8+V4+1,0)Zq!was)fill(w.Y8+V1+2,w.Y8+N+1,Xz);Vk Xo)Y0=V1+2;k<=N;k++)w.Y8[k]+=Xo;}s.W4;}Jc Tg;Jc Ll(Kw,Zh V8&m,Za room,Ul,Zc Wp Y7 Wp==W6)Tg=Zp Zc Tb=w.Vu(m);oldKey[Wp]={H9,s.Gi,s.Ei};Z4 no=[]Wk{Yc}Xb v=w.Vl(s,m,Tb,no)Zq v==w.X7)Yc turn(s,w,m,v);room-=v*Zw;Zc cuts[3]={V4,V4+Tp-Jh,Tp}Xb g=-1;Za low=1e5;Y0:cuts)if(k&&k<N Yb x=Z3[k-1],y=Xw Lc Vn z=B7-.002*((e Jk*Kg)-res[x]-L9[y]Zq z<low)g=k,low=z;Vf g>0 Jd=Z3[g-1],v=Z3[g]Xb limit=Y1 J1[u],stepK)Xb n=Y1 invK,nr[v])Vn Zz=Wp?-Lk:0.,remain=H7 Bo=Wp?-Lk-limitR*Tf:0.;Za ceiling=Wp?pruneR*Tf:0.;V8 more,backup;Zc arg1=N,arg2=N;Zh Yq branch=Wp&&!Tg;Za Xu=Zz,K4=0.;Zc Jq=limit+n;Zc trials=Jq?nextK:0;Zc z0=0,Wo=1;Zc a0=Z3[g-1],b0=Z3[g];Zi Tb=Zl[a0][b0]Yz t=0;t<trials;t+=2 Yb z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;Zc i=g,j=g;if(z<limit
)j=Z5[PREF[u*24+z]Vo];Y6 i=Z5[Tt[z-limit]]+1;Zc Jn=Wo Zq++z0==Jq)z0=0,++Wo;if(i==j||i==j+1 Xt a=Y1 i,j),b=Xj i,j)Xb xi=i==g?a0:Up-1],yi=i==g?b0:i==N?N:Up],xj=j==g?a0:j?Z3[j-1]:N,yj=j==g?b0:Z3[j];Zi one=Zl[xi][yj],two=Tb+(i==g?Zl[xj][yj]:Zl[xi][yi]);ll po=Yn[i],pp=Yx[i],O2=Yn[j]-po,P2=Yx[j]-pp;Zc k0=i>j?Xj a+1,b-Jn):Xj 0,a-Jn),k1=i>j?Y1 b-1,a+Jn):Y1 N,b+Jn)Yz X3=0;X3<2;X3 He k=X3?k1:k0;if(k==a||k==b)Zf V8 h;Zc L=h.a=Y1 a,k),D=Xj b,k),C=h.b=a+b+k-L-D;h.c=D-1;if(L==V4&&D-1==V1&&C==cuts[1]Ts!w.U4&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8)Xt xk=k?Z3[k-1]:N,yk=k<N?Xw:N;Zi A=one+Zl[xj][yk]+Zl[xk][yi],Z=two+Zl[xk][yk];h.dGi=Zc(A&Xl-Zc(Z&Xl;h.dEi=Zc(A Jk-Zc(Z Jk;h.dC=(Yn[k]-po)*P2-(Yx[k]-pp)*O2;Za rem=room+h.dGi*Kg*Yh-Kp*h.dEi-h.dC*Z2*Xy;Zc d=w.Vu(h)Zq rem+Zw*d<=Bo Xt p=w.Vl(s,h,d,Xx z){Zd rem<=Zw*z+Bo;}Hy p==w.X7||rem<=Zw*p+Bo Ue Kh=room+deltaF(s,h,1,Z2)Vn K5=Kh-Zw*p;if(K5<=Bo)Zf array<ll,3>Wf{H9+h.dC,s.Gi+h.dGi,s.Ei+h.dEi}Xb ix=Wp;Y5 ix<=W6&&oldKey[ix]!=Wf)ix++Zq ix<=W6 Ts K5>0 Y7!Y2,h))Zf turn(s,w,h,p);Yr}{Z4 weak=Xx x,Zc y Y7 x==N||y==N)Zd 0.;Za q=res[x]+L9[y]Lc;Zd q-B7+.002*((e Jk*Kg);}Vn opt=Xj{weak(xi,yj),weak(xj,yk),weak(xk,yi)});K5+=Y1 ceiling,weightR*opt)Zq K5<=H4 Xt x=Z3[L],y=Z3[D-1]Zq tick-dead[x][y]<Bn)K5-=caution*Tf;if(K5<=H4||!Y2,h)Ts K5>Zz Y7 branch)backup=more,Xu=Zz,K4=remain;Zz=K5;more=h;remain=Kh;arg1=x;arg2=y;}Vk h.a!=more.a||h.b!=more.b||h.c!=more.c){backup=h;Xu=K5;K4=Kh;}Bo=Xj Bo,H4-ceiling);}}Vf more.b Y7 Ll(s,w,more,remain,Lw,Wp-1))Yr dead[arg1][arg2]=tick;if(backup.b&&!Tg){Tg=Kj if(Ll(s,w,backup,K4,Lw,Wp-1))Yr}}}V8 inv;inv.a=V4;inv.c=V1;inv.b=cuts[1];inv.dC=-Kk;inv.dGi=-Je;inv.dEi=-Jg;turn(s,w,inv,-v);Yc}Ys Survival{Zc H5=0,n Yg,X1 Yg;Yu Tc(Yw){++H5 Qd Jd=Xw,v=Uf(k+1)Zq n[u]&&X1[u]==v)n[u]++;Y6 n[u]=1,X1[u]=v;}}Za Q7 Y3 J9 n[a]&&X1[a]==b?Y1 1.,Za(n[a])/Xj H5,1)):0.;}}U7;Ys Trellis{using U64=Zu;Ze V0 M=3841,H=8192,K=12288,J=4096;Ys Arc{J3 v,Q6;};Ys Front{Zc tail,Yt;Za score;};Ys Set{U64 Wf;Zc head;ll U8;U64 sig;};Ys Map{Set Wr[M+1]Xb Yv=0;Zc Qo[H]={};X5 Ws[4][J],Yt[4][M+1];Yu Wt){Yv=0;memset(Qo,0,sizeof(Qo));memset(Ws,0,sizeof Ws)Wm slot(U64 x){Zr g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Y5 Qo[g]&&Wr[Qo[g]].Wf!=x)g=(g+1)&(H-1);Zd g Wm add(U64 x,U64 sig=0 Yb&i=Qo[slot(x)]Zq!i){i=++Yv;Wr[i]={x,-1,0,sig}Yz Hp<4;b++H8&w=Ws[b][(sig>>(b*12))&(J-1)];Yt[b][i]=w;w=i;}}Zd i;}}tables[2];Front line[2][K];Arc choice Yg[K];X5 p[M]Yg;U64 Wf[512],Qy[M],tag Yg,K6[M]Xb n=0;Zc Bp=3840;Za Xz=0.283,Yt=Xz;Trellis(){RNG r(93979)Yz z=0;z<512;z++){Wf[z]=(Kc&~511ull)|z;if(z<505)tag[z]=Kc&~(U64(J-1)<<((z&3)*12));}}Yu save(Yw,Za Vc Y7 Vc<Yt||n>=Bp||n>=M-1)Zd;copy_n(Jv,N,p[n++]);Yt+=(.985-Xz)/Bp;}Yu solve(Zk,Za Th,Zc U9=0,Za Z2=1.){copy_n(Jv,N,p[n])Xb r=n+1-U9;Wa(Qy,r,0);Wa(K6,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->Wt);x->Wr[x->add(0)].head=0;u[0]={N,-1,0}Vn Wh=Yh*Kg;Za Zz=Wd;Zc end=-1,idx=-1;Za Wg=0;Z4 w=[&]Y3{Zi h=B6;Zd(h&Xl*Wh-(h Jk*Kp;}Xb by[M]Qd Y7!(k&3)&&Zv>Th)Xi y->Wt)Yz j=0;j<r;j He v=p[j+U9][k];Qy[j]^=Wf[v];K6[j]^=tag[v];by[j]=y->add(Qy[j],K6[j])Wm q=0;Zc ref=Xw,Q2=k?Z3[k-1]:N;Wg+=w(Q2,ref)T2[k]*T9[ref]*Xy*Z2;Zb h=1;h<=x->Yv;h++){Set&Q5=x->Wr[h]Zq Q5.head<0)Zf Zb Hp<4;b++)Zb t=y->Ws[b][(Q5.sig>>(12*b))&(J-1)];t;t=y->Yt[b][t]){U64 Xo=Q5.Wf^y->Wr[t].Wf;Zc z=Xo&511 Zq(z&3)!=b||z>=N||Xo!=Wf[z]||lo[z]>k||hi[z]<k Ue Kh=-1e30;Zc arg Qu i=Q5.head;i>=0;i=u[i].Yt Qg f=u[i].score+w(u[i].tail,z)Zq f>Kh)Kh=f,arg=i;}Kh-=Q5.U8*T9[z]*Xy*Z2;Set&to=y->Wr
[t];to.U8=Q5.U8+O[z]Zq q>=K)Zf choice[k][q]={(J3)z,(J3)arg};v[q]={z,to.head,Kh};to.head=q;if(t==by[r-1]Yb X1=k+1<N?Z3[Wz:N;Za f=Kh-Wg+w(z,X1)-w(ref,X1)Zq f>Zz)Zz=f,end=k,idx=q;}++q;}Vf!q)Xi Qf(Kb;Qf(x,y);Vf end<0)Zd;Z4 ans=Z3;Y0=end;k>=0;k--H8 a=choice[k][idx];idx=a.Q6;ans[k]=a.v;Vf X4(ans)&&scoreF(ans)>s.F()+Wd Y7 fullCost(ans)<=B)s.Wt ans),Yj Vk Z2<2.5&&Zv<Th)solve(s,Th,U9,Z2==1.?1.5:2.5);}}};Ze Trellis net;Ys Flow{Zu known Yg[8]={};X5 Q6 Yg={},Lh Yg={}Xb periods=H7 turn=1.,nov=1.,response=1.,switched=-1.;Yu observe(Yw,Za Xp Yb dif=0,add=0,dist=0 Qd Jd=Xw,v=k==H0?N:Z3[Wz;Zu&Qo=known[u][v/64],h=Qa(v&63);dif+=v!=Q6[u];add+=!(Qo&h);Qo|=h;dist+=Y1 12,abs(Lh[u]-k));Lh[u]=k;Q6[u]=v;Vf++periods==1)Zd;Za z=dif+.03*N;turn+=.2*(Za(dif)/N-turn);nov+=.2*(add/z-nov)Vn movement=Vx dist/(9.*z)-(1.23-.46*Xp),-.55,.55);response=exp(0.5625*movement)Vn detect=nov;if(switched<0&&Xp<Te&&Xp>=.18&&detect<0.07){switched=Xp;Te=Xp;}}}Ky;Ys Pivot{Zc mode=1,extent=12,outer=5;Zc every=2048,bias=5;Za heat=.35,Xz=.28;Ys Option{ll Xa;Za Wf;Zc cut,K5,risk,Xo;};Ys List{Option a[16]Xb n,edge;Yu put(Option q Yb j=n++;Y5 j&&a[j-1].Wf<q.Wf)a[j]=a[j-1],--j;a[j]=q;}};Ys Pick{V8 m;Zc mid=0,Xo=H7 Xn=0,Wf=0;};Vh jitter(Za amp,Zr seed,Zc u,W2 amp*Bm[((seed^Zr(u*509+v))*0x9e3779b9u)Hz];}Yq choose(Yw,Zh Zn&w,Zc h,Ul,Za Jp,Za scatter,Zr seed,Pick&ans){List X2[41],Xf[41]Xb sizes[2]={};Vj Wh=Yh*Kg;Zh Yq clean=Ba+s.G>=1.;V9 f=Z3[h-1],t=Z3[h];Zr Bh=Zl[f][t]Yz X3=0;X3<2;X3 He n=X3?N-h:h;Z4 groups=X3?Xf:X2;Zb Q8=0;Q8<=Y1 n-1,extent);Q8 He i=X3?h+Q8:h-Q8;Zc u=X3?Up]:Up-1]Zq Wx(u,h-1+X3)>8||(!Q8&&mode==2))Zf Z4&q=groups[sizes[X3]];q.n=0;q.edge=u Zq!Q8)q.put({0,0,h,0,0,0});Y6 Zb Wo=1;Wo<=Y1 n-Q8,outer);Wo He c=X3?i+Wo:i-Wo;V8 m;V4=X3?h:c;Jh=i;V1=(X3?c:h)-1 Zq!Y2,m))Xi Zc Xo=w.Vl(s,m,w.Vu(m),[]Wk{Yc}Hy Xo==w.X7 Xt p=c?Z3[c-1]:N,d=c<N?Z3[c]:N;Zr Tb=Zl[p][d]+Zl[Up-1]][Up]];Zr Li=X3?Zl[p][t]+Zl[Up-1]][d]:Zl[p][Up]]+Zl[f][d]Xb g=Zc(Li&Xl-Zc(Tb&Xl,r=Zc(Li Jk-Zc(Tb Jk;ll money=(Yn[Tp]T2 H2*(Yx[i]Bx[V4])-(Yx[Tp]Bx H2*(Yn[i]T2[V4]);q.put({money,g*Wh-r*Kp-money*Z2*Xy-Xo*Zw,c,g,r,Xo});Vf q.n)++sizes[X3];}}Zb Ub<sizes[0];a++)Zb Hp<sizes[1];b++H8&x=X2[a];Z4&y=Xf[b]Xb u=x.edge,v=y.edge Zq(u==f&&v==t)||(mode==3&&u!=f&&v!=t))Zf Zr e=Zl[Wc Xb g=Zc(e&Xl-Zc(Bh&Xl,r=Zc(e Jk-Zc(Bh Jk Vn center=g*Wh-r*Kp+Jp;Za noise=jitter(scatter,seed,Kb Vn Qx-1.e-12;Z8<x.n;i++H8&l=x.a[i]Zq clean&&l.Wf+y.a[0].Wf<cutoff)Xi Xg<y.n;j++H8&z=y.a[j]Zq clean&&l.Wf+z.Wf<cutoff)Xi V8 m;V4=l.cut;V1=z.cut-1;Jh=Kl+1;m.j=Vw;Je=g+l.K5+z.K5;Jg=r+l.risk+z.risk;Kk=l.Xa+z.Xa;Zc Xo=l.Xo+z.Xo;Za d=Uc,1,Z2)-Zw*Xo;if(d+Jp<=0 Ue X9=d+Jp+noise;if(X9>ans.Wf)ans={m,h,Xo,d,X9},Qx-1.e-12;}}}Zd ans.mid!=0;}Yd apply(Kw,Zh Pick&ans H8&m=ans.m;Zc h=ans.mid;Z4 b=Lv Zq Jh<h)rotate(b+V4,b+Jh,b+h)Zq m.j>h)rotate(b+h,b+m.j,b+Tp);T6 s.W4;w.Tc(s,m,ans.Xo);}Yq drive(Kw,RNG&r,Za Uu,Ul Yb h=1+Ux(H0)Zq Wq&&Ux(8)<bias)h=Y1 H0,Z5[T4]+1);Pick a;Zr seed=Kc Zq!choose(s,w,h,Lw,coins[seed&4095]/Uu,heat/Uu,seed,a))Yc apply(s,w,a)Zq!w.X9)Yj Yr}};Yd refreshValues(Yw){Zb Ub<N;++a){B4=-1e9;Zb c:X6[a])B4=Xj B4,sv(a,c)*Yh Ur(a,c)-Ta*L9[c]);}}Yd mirror(Kw,Zr Zs){Bc=!Bc;Qf(O,T9);Qf(V7,Kx);Qf(L3,L4);Td(topo.Ym,topo.Qj);Vv Yb l=lo[i];lo[i]=H0-hi[i];hi[i]=H0-l;B9};Qf(res[i],L9 H2;xc[i]=0;Xg<i;j++){Qf(SR[i*N+j],SR[j*N+i]);Qf(Lj[W3,Lj[j]H2;Qf(tax[W3,tax[j]H2;Qf(Xc[W3,Xc[j]H2;Qf(dead[W3,dead[j]H2;}}Zb t=0;t<Qk;t He a Yg;Wa(a,N,-1);Yf Yb Qt[t]Zq v>=0)a[v]=u;}Ye Y4.Yt[u][t]=a[u];}Y4.B2;Z4 flip=[
&](Zo&x){Td(x.p.Ym,x.p.Qj);x.W5(0,H0);};Qf(Vz,Ui)Zq U7.H5){Survival tmp{};tmp.H5=U7.H5;Wa(tmp.X1,N,-1)V6 a He b=U7.X1[a]Zq b>=0)tmp.X1[b]=a,tmp.n[b]=U7.n[a];}U7=tmp;Vf Ky.periods Yb Tb Yg;Wa(Tb,N,N)V6 a++){Tb[Ky.Q6[a]]=a;Ky.Lh[a]=H0-Ky.Lh[a];}copy_n(Tb,N,Ky.Q6)V6 a++){Ky.known[a][N/64]&=~(Qa(N%64))Yz Hp<a;b++H8&x=Ky.known[a][b/64];Z4&y=Ky.known[b][a/64]Zq((x>>(b%64))^(y>>(a%64)))&1)x^=Qa(b%64),y^=Qa(a%64);}}}flip(s);flip(K3);w.Wt s)Qd)w.Y8[Wz=w.Y8[k]+w.D[k];Z8<Hi;i++)Td(net.p[i],net.p[i]+N)Xb lower Yg,upper Yg;Yf Yb a=Ka,b=Qh Yz v:V7[u])a=Xj a,Vw+1)Yz U0)b=Y1 b,Vw-1);lower[u]=a;upper[u]=b;}Vj local=.47,dis=.65,Xa=.72;Ye V5(Xc[Wc>-100. Yb i=Kl,j=Vw;Z4 penalty=Xx a,Zc k,Zc d Yb Qn=k-(d<k)Vn charge=Za((Yn[k]T2[d])*T9[a]-(Yx[k]Bx[d])*O[a])*Xy;Zc Jn=Xj 0,Xj lower[a]-Qn,Qn-upper[a]));Zd Xa*Vx charge,-.4*Tf,2.*Tf)+dis*Tf*Y1 1.,.24*Jn);}Vn fee=Y1 penalty(u,j,i),penalty(v,T3,j));Xc[Wc=sv(Kb*Yh-Kv(Kb-.075*Tq-local*(fee+Tf*.55*abs(i-j)/N);}Jl;Jx;}Ze V0 archEvery=32,archLen=5;Ze constexpr Za archStart=.29,archHeat=1.3;Jc arch(Kw,RNG&r,Za Uu,Ul Jd=Ux(N)Zq Wq&&Ux(3)Lm)u=T4 Xb v=Lx[Ux(32)]Vo;if(Ux(3)Lm&&nr[u]){v=u;u=Tt[Ux(Y1 nr[v],5))]Wm b=Kl+1,c=Vw Zq b+2>c)Lp l=Y1 b,1+Ux(archLen)),q=Y1 N-c,1+Ux(archLen)Hy Ux(2))l=Ui[u]Zq Ux(2))q=Vz[v]Xb a=b-l,d=c+q;if(a<0||d>N)Lp lo0=Xj{b+1,Ka-4,V2-5}),hi0=Y1{c-1,Qh+6,Vs+5}Hy hi0<lo0)Yc ll L=Um,R=Yn[d]T2[c],P=Us,Q=Yx[d]Bx[c]Xb V3[d-1],i=a?Z3[a-1]:N,j=d==N?N:Z3[d],f=Z3[b],t=Z3[c-1];Zr add=Zl[i][f]+Zl[t][j]+Zl[Wc;Zr sub=Zl[i][x]+Zl[u][f]+Zl[t][v]+Zl[y][j]Vn temp=archHeat/Uu;Za Zz=0;Pivot::Pick ans;Zb h=lo0;h<=hi0;h He k=Z3[h-1],z=Z3[h];Zr A=add+Zl[k][x]+Zl[y][z],B0=sub+Zl[k][z];V8 m;Tu=b;m.j=c;V1=d-1;Je=Zc(A&Xl-Zc(B0&Xl;Jg=Zc(A Jk-Zc(B0 Jk;Kk=(Yn[h]T2[b])*P-(Yx[h]Bx[b])*L+(Yx[c]Bx[h])*R-(Yn[c]T2[h])*Q;Za K4=coins[Kc&4095]*temp;Za raw=Je*Yh*Kg-Jg*2.e-6-Kk*Z2*Xy+K4;if(raw+Zw*w.Vu(m)<=Zz)Zf V8 p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;Z4 no=[]Wk{Yc}Xb X2=w.Vl(s,p,w.Vu(p),no)Zq X2==w.X7 Xt Xf=w.Vl(s,p2,w.Vu(p2),no)Zq Xf==w.X7 Ue Xo=Uc,1,Z2)+K4-Zw*(X2+Xf)Zq Xo<=Zz||!Y2,p)||!Y2,p2))Zf Zz=Xo;ans={m,h,X2+Xf,Xo,Xo};Vf!ans.mid)Yc Pivot::apply(s,w,ans)Zq!w.X9)Yj Yr}Ys Drift{J3 lag[32]Yg;Zc at=H7 ema=-1;Za observe(Yw,Zc n,Za goal,Zc Ko,Za Ti,Za Q1 Yb different=0,index=at++%n;Vv Jd=Up],v=Uf(T3);different+=lag[index][u]!=v;lag[index][u]=v;Vf at<=n)Zd 1.;Za Bq=(different+.05*N)/(Ko+.05*N)Vn ref=(N*(1.-exp(-Ti*8192*n*.46/N))+.05*N)/(goal+.05*N)Vn rel=Vx Bq/ref,.35,2.5)Zq ema<0)ema=rel;ema+=.17*(rel-ema);Zd pow(ema,Q1);}}drift;Yd anneal(Zk,X8,Lo,Za heat=Uh,Za mu0=Bb Y7 heat>.5&&N>=50)K2(Ql+s.G));Vj curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;V9 mode=1,Yy=4,bias=6;Vj factor=2.09,initprice=0.71,pEnd=0.747;scan=2;term=.6;Za qq=1./L7;Jo=29000/(qq*100+.002);U1){xc[i]=0;Xg<N;++j)Lj[W3=Zc(Jo*(qq*sv(i,j)-Kv(i,j)));}Jo*=Xy;Vj live=0.874,kept=1.4,rho=.27,K0=.05;Za ema=-1;Zc hist Yg;Vv)hist[Up]]=Uf(T3);V9 chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Za&d:Bm Qg u=(Zt(1048576)+.5)/1048576.;d=-log(-log(u));}weightR=.9;limitR=.5;pruneR=.7;Tf=Un;layers=7;recovery=2.18;nextK=30;stepK=5;Te=.34;Vj grantW=0.76,gateW=1,radiusW=1.5;V9 freq=8;caution=.6;Bn=17;Vj lose=2.52;invK=stepK;if(invK&&N>=50)Uq Vn Xp=0;Vj ramp=lose*1.875,pivot=.018;V9 liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Z8<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP=5;conf=1.5;Q2=.06;rent=.05;Zh Yq adapt=N>=20,Xq=heat>0.5;if(Xq){Qk=Y4.slot
=0;Wa(Vz,N,1);Wa(Ui,N,1);}Za Vg=0.001+38.0*Y1 0.01,Yh)Vn T0=adapt?Vg*(Xq?0.38:0.135):heat*estimateT0(s,Vb,1)Vn Tend=adapt?Vg*0.055:T0*1e-4;Za Uu=Uh/T0,adj=Bb;long X1=H7 Xz=Zv,invDur=Uh/Xj 1e-9,Z1-Xz);Yj long Uv=0,Vd=0;Zn Hx;Zo peak;Za K7=-Z9;Zc arcs=0 Zj Zh Z4&Qo:Kx)arcs+=Zc(Qo Yl);Zh Zr Zs=N<50?0u:(4*arcs<N?6:13);V9 fq=15-mode;if(Zs)initQ(Zs);Yq H6=Hj&&H9<=B;if(H6){Wa(Hx.U5,N,4);Hx.Wt s);Hx.U4=Kj Ye if(Ka||Qh!=H0)Hx.U4=Zp}Za control=Uh;Zc Wi=0;Vj extra=(Hj)?initialExtraPrice(s):Bb;Za Zw=Bb,Z2=Uh;Z4 Tj=[&](){H6=Zp if(!Wy)Zd;Z4 p=Qz(Z3)Zq X4(p)&&Ut<=B)s.Wt p);Y6 s=K3;Wy=0;Yj}Vn Jr=.625;Za Tk=.45;Za wave=.32,wake=H7 Q7=1.;Zc pairA Yg,pairB Yg,paid Yg,np=0;Z4 clearWave=[&](Y7!Q4)Zd;Z8<np;i He a=pairA[i],b=pairB[i];SR[a*N+b]-=Zr(paid H2<<17;B6-=Zr(paid H2<<19;}Q4=Zp L2.syncGE(Hy!Wy)Yj Zc broken=0;Z8<np;i++)broken+=Z5[pairA[i]]+1!=Z5[pairB[i]]Zq np)Q7=Vx Q7*exp(.45*(.45-Za(broken)/np)),.4,3.);np=0;};constexpr Za sens=.92,goalTune=1.1,startLag=.28;V0 tau=15;Ze Pivot dual;RNG pivotRng(Vb.s^0xabb195c18ULL)Zj;;Vd++Y7(Vd&255)Lm Qg t=Zv;tick=1+Bn+Zc(Vd>>10)L1*invDur;Xp=Vc;if(Q4&&(Vc>=wake||Vc>=Tk||Vc>=Jr||Vc>=.965))clearWave(Hy H6&&!Q4&&Vc>=wave&&Vc<.925&&Vc+.01<Tk&&Vc+.009<Jr){wave=Vc+.026;wake=Vc+.005;Zc amount=Vx Zc(Q7*1.8e6/Uu),60,520)Yz k=1;k<N;k He a=Z3[k-1],b=Xw Zq Bj[a]<7||pivotRng.Z0(6)Ue loss=res[a]+L9[b]-B5+Kv(W0 Zq loss<-.55*Tf)Zf pairA[np]=a;pairB[np]=b;paid[np++]=amount;SR[a*N+b]+=Zr(amount)<<17;B6+=Zr(amount)<<19;}Q4=Kj L2.H1;Vf H6&&Vc>=Tk&&Vc<.956&&!(Vd&16383)){Tk+=.25;mirror(s,Hx,Zs);K7=-1e20;Z4 invert=[](Z4 Qo Yb Q6 Yg;Wa(Q6,N,-1);Vv)if(Qo[i]>=0)Q6[Qo[i]]=i;copy_n(Q6,N,Qo);};invert(hist);Yk<Y1 tau,drift.at);k++)invert(drift.lag[k]);Vf H6&&Vc>=archStart&&!(Vd&(archEvery-1)))Xg<Xj 1,256/archEvery);j++)Uv+=arch(s,Hx,Vb,Uu,Lw)Zq H6&&dual.mode&&Vc>=dual.Xz&&Vc<.982&&!(Vd&(dual.every-1))&&dual.drive(s,Hx,pivotRng,Uu,Lw))++Uv;if(Hj&&Vc>=.08+U7.H5*.15)U7.Tc(s)Zq Hj&&!(Vd&16383))Ky.observe(s,Vc)Zq Hj Y7!Hi&&Vc>=net.Yt){K2(Yh);Jl;}net.save(s,Vc);Vf Hj&&Vc>=Jr&&Vc<.975&&!Uz){Jr+=.085;Zo b=K3;Za f=U3;net.solve(b,Z1,Xj 0,Hi-960)Hy U3>f+Wd&&U3-s.F()+Zw*Wy>(Z2-1)*(K3.Xa-H9)*Xy){s=K3;if(H6){Wy=0;Hx.Wt s);}}Vf N>=20&&(Vd&16383)Lm Y7!Vd||(Vd&Ve==0)Jx;Vf Zs Y7(Vd&8191)Lm)updateCoalitions(s,Vb)Zq Xq&&(Vd&4095)Lm Qg f=s.F(Hy f>K7){peak=s;K7=f;Vf(Vd&Ve==0){Y4.save(peak);K7=-Z9;}Vf(Vd&511)Lm Jd=Jf Vd>>8)%N);rerank(s,u);rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,Zs);fillQ((u+1)%N,Zs);Vf Xq)Z2=Uh+initprice*extra*Xj Bb,Uh-Vc/pEnd);Vk mu0>Bb)Z2=Uh+mu0*Xj Bb,Uh-1.2*Vc);Vf H6 Qg u=Vc/stopsoft;if(u>=Uh)Tj();Y6{if(Vd&&!Wy)++Wi;if(Vd&&(Vd&8191)Lm){control=Vx control*exp(.10*(CH*.18-Wi/32.0)),.04,4.0);Wi=0 Zq!Hx.U4&&(Vd Vo)Lm)Hx.adjust(s);}Zw=Vg*.075*.25*control*pow(2.0/.075,u*u);}Vf adapt&&Vd&&(Vd&8191)Lm Qg rate=(Uv-X1)/8192.0;Za decay=Zs&&Xq?fade:0.01;Za Ti=factor*(Zs?1.2:Uh)*(Xq?0.019:0.003)*pow(decay,Vc*(1+curve*(1-Vc))*cooldown)Xb changes=0;Vv Yb&h=hist[Up]],v=Uf(T3);changes+=h!=v;h=v;}Za goal=N*(1-exp(-kept*Ti*8192/N))Vn Bq=changes/(goal+.02)Zq Hj){Bq*=Ky.response;if(Vc>=startLag)Bq*=goalTune*drift.observe(s,tau,goal,changes,Ti,sens);Vf ema<0)ema=Bq;ema+=(Bq-ema)*rho;Za step=Vx-K0*log(.025+live*ema+(1-live)*rate/(Ti+1e-6)),-.06,.06);adj=Vx adj+step,-1.8,Uh);X1=Uv;}Uu=Uh/(T0*pow(Tend/T0,Vc)*exp(adj));}Lk=recovery/Uu;V8 m;Za Wg=-1;if(Zs&&Vd%GRate==0 Y7!heatBath(Jw,Uu,Z2,H6?Zw:0,Wg))Zf}Vk Zs&&(Vb.s>>60)<(Zr)mode Y7!((Vb.s&7)?braid(Jw,Yy,bias):four
(Jw,Yy,bias)))Zf}Vk Zs&&Jf Vb.s>>60))<mode+fq Y7 Wk(Vb.s>>48&15)<chance Y7!fan(Jw,Uu,Lw*Y1 10,Wy),Wg))Zf}Vk!quick(Jw))Zf}Vk!propose(Jw,Zs)Ue d=Uc,1,Z2)Zq H6 Yb Tb=Hx.Vu(m)Vn Jp=Hw;Z4 rescue=[&](Za bump Y7 Xv||Xp<pivot)Zd;Za grant=Jp*(lose+Xp*Xp*ramp)Zq Xp>=Te+.01&&d+grant<=bump&&Jf Vb.s>>34)&15)<freq Y7 d+grant+radiusW*Tf<=bump)Zd;Z4 loss=[&]Y3{if(a<0||b>=N)Zd 0.;Zc V3[b]Lc;Zd res[x]+L9[y]-B7+(e Jk*Kp;}Vn opt=Xj{loss(V4-1,Jh),loss(V1,V4),loss(Jh-1,Tp)});grant=gateW*grant+grantW*opt;Vf d+grant>bump&&Y2,m)){W6=Xp>=Te?layers:0;if(Ll(s,Hx,m,d+Jp,Lw,W6)){++Uv Zq!Wy)Yj}}}Zq d+Jp+Zw*Tb<=0){rescue(0);Zf}Z4 U6=Xx x){Zd d+Jp<=Zw*x;}Xb Xo=Hx.Vl(s,m,Tb,U6)Zq Xo==Zn::X7||U6(Xo)Y7!Xv&&Xp>=pivot Yb z0=Z3[V4],z1=Z3[Jh]Xb pay=Hx.U4?0:Hx.Xc[V4]*Hx.Xd(z0,V4+Tp-Jh)+Hx.Xc[Jh]*Hx.Xd(z1,V4);rescue(Zw*(pay-Tb));}Zf Vf!(Xv==2?fourPrec(W1:Xv?K1(W1:Y2,m))Y7!Xv&&Zc(Vb.s>>50&15)<liftR&&lift(s,m,Hx,Jp,Lw,Vb)){Uv++Zq!Wy)Yj}Zf Vf!Xv)turn(s,Hx,m,Xo);Y6{Vp;Hx.Tc(s,m,Xo);}}Y6{if(d<0&&d+(Hw)<=0 Ts!Q3(W1)Zf Vp;}Uv++Zq!Wy&&(d>0||H6||Z2!=Uh)&&H9<=B)Yj}clearWave();Tj();Yj Wq=0;}Ze uint16_t J4 By;Vi Vm=0;Yd buildNetEdges(Y7!Hi){Vm=0;Zd;}U1)memset(J4[i],0,sizeof(uint16_t)*N)Yz r=0;r<Hi;++r){Zh X5*Qo=net.p[r];Yk+1<Hl)J4[Qo[k]][Qo[Wz]++;}Vm=Hi;}Ln J5 Y3{if(a<0||b<0||a>=N||b>=N||!Vm)Zd Bb;Zd Y1 Uh,Za(J4[a][b])/Vm);}Ys Band{using U64=Zu;Ys Ki{U64 a,b;Ki operator&(Ki x)J9{a&x.a,b&x.b};}Ki operator|(Ki x)J9{a|x.a,b|x.b};}Yu mark(Zc k){(k<64?a:b)|=Qa(k&63);}Yu del(Zc k){(k<64?a:b)&=~(Qa(k&63))Wm Ws()J9 a?Xm(a):64+Xm(b)Wm pop(Y7 a Yb i=Xm(a);a&=a-1;Zd i Wm i=Xm(b)+64;b&=b-1;Zd i;}Yq has(Zc k)J9((k<64?a:b)>>(k&63))&1 Wm Yv()J9 Br(a)+Br(b);}operator Yq()J9 a||b;}};Ze Ki Y8(Zc i){Zd{i<64?(Qa i)-1:Hf,i<=64?0ULL:(Qa(i-64))-1};}Ze V0 M=128,H=1<<16,W=1024,K=24;Ys Job{Zc at,to,early,late,Q5,X1,Wo,Z1;ll o,p;Ki V7,pref;};Ys Line{Ki rem,due;Zc tm,X1;Zr hash;Za Xn;};Ys Ed{Za raw,f;Zr code;Zc src;J3 J6;};Ys Back{J3 father,J6;}Xb Yy=244,degree=15,Jq=112,cap=6;Za W7=1.;Za fee=0.188,noise=.044,alpha0=.24,disp=.12;Zc cutbin[W*(K+8)]Vn margin=.11,bins=126;Za noise0[4096]Vn wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Yg={}Xb tries=5,land=2;Za breadth=1.04,capRange=.6,wide=1.4;Ho>select(B3 Yb n=Y1{N,126,Jq/2+Zt(Jq)}Hy Qc>=chance Yb Xz=Zt(N-n+1)Zq Zt(5)Lm)Xz=Zt(2)?0:N-n;Wa(brk,N,1);Zd{Xz,Xz+n}Wm Yv=Y1 land,(n+10)/11)Vn K8=Un,cash Yg,Kh Yg;Zc Kq Yg,center[2]Xb X2=N,Xf Qu i=1;i<N;i He a=Up-1],b=Up]Vn ev=B5-Kv(W0;cash[i]=(ev-grip*(res[a]+L9[b]))/K8+mix*(Vm?J5(W0:U7.Q7(W0);Kq[i-1]=i;}cash[0]=.5;Za g=1.e6;Zc Ws=Zt(N),Xu=Zt(N)Yz r=0;r<tries;r He i=1+Zt(H0),a=Up-1]Xb num=Y1 J1[a],14)Zq!num Xt u=X6[a][Zt(num)]Xb j=Kl Zq!j||abs(j-i)<n/6||abs(j-i)>capRange*N Ue b=cash[i]+cash[j]+(res[a]+L9[u]-sv(a,u)*Yh+Kv(a,u))/K8;if(b<g)Ws=i,Xu=j,g=b;}center[0]=Ws;center[1]=Xu;Za fuzz=wobble*(.5+Qc)Vn w=wide*Y1 N,Xj n,Zc(n*(1+Qc))))Yz i=1;i<N;++i Yb d=N;Xg<Yv;j++)d=Y1 d,abs(i-center[j]))Vn z=(d*Yv-.42*n)/w;Za near=z;Kh[i]=near+breadth*cash[i]-fuzz*Bm[Va Vo];brk[i-1]=0;}J2(Kq,Kq+n-1,Kq+H0,[&]Y3{Zd Kh[a]<Kh[b];});Yk<n-1;k He i=Kq[k];X2=Y1 i,X2);Xf=Xj i,Xf);brk[i-1]=1;}X2=Xj 0,X2-1);Xf=Y1 N,Xf+1)Zq X2<n/6)X2=0;if(N-Xf<n/6)Xf=N;Zd{X2,Xf}Wm K9=0,tab[H]={},loc[H],own Yg,Q9[M],Uj;Zr Wf[M]Vn Xn[M][M],share[M],Q2[M],Wh,K8;ll po[M],pp[M]Xb pi[M];Job J6[M];Ed pool[W*(K+8)];Line X0[W],after[W];Back route[M][W];Band(){RNG gen(212733)Zj Z4&x:Wf)x=gen.Yt();}Za w Y3 Zh{Zi e=B6;Zd(e&Xl*Wh-(e Jk*Kp;}Yu prepare(B3,Zc l,Zc r,Yq T1){K8=Un;Wh=Yh*Kg;Zc m=
0;Wa(own,N,-1)Yz i=l;i<r;Yb j=T3;Y5 j<r&&!brk[j-1])++j;Job&z=J6[m++];z.at=i;z.to=j;i=j;}Uj=m;if(T1)Td(J6,J6+m);po[0]=pp[0]=pi[0]=0;Z8<m;i++H8&z=J6[i]Xb a=z.at,b=z.to;Zc low=0,K7=N;Wl Jd=Xw;own[u]=i;low=Xj low,Ka-k+a);K7=Y1 K7,Qh-k+a);}z.Wo=b-a;z.early=T1?r-K7-z.Wo:low-l;z.late=T1?r-low-z.Wo:K7-l;z.o=Um;z.p=Us Zq T1)Qf(z.o,z.p);z.Q5=Z3[T1?b-1:a];z.X1=Z3[T1?a:b-1];po[T3]=po[i]+z.o;pp[T3]=pp[i]+z.p;pi[T3]=pi[i]+z.Wo;Q9[i]=i;}sort(Q9,Q9+m,Ly){Zd J6[i].late<J6[j].late;});Z8<m;i++)J6[Q9[i]].Z1=i;Zc Vu=l?Z3[l-1]:N,Yt=r<N?Z3[r]:N;J6[m].X1=T1?Yt:Vu;J6[m].Q5=T1?Vu:Yt;Z4 arc=[&]Y3{Zd T1?w(b,a):w(W0;}Yz Ub<=m;a++Jd=J6[a].X1,b=a==m?0:a+1,v=J6[b].Q5;Za z=arc(Kb;Q2[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(T1?L9[u]-res[v]:res[u]-L9[v]))+alpha0*(T1?L9[u]:res[u]));}Z8<=m;i++){Job&d=J6[i];d.pref={};d.V7={}Zq i<m)Y0=d.at;k<d.to;k He v=Xw Yz a:(T1?Kx[v]:V7[v])Lr own[a]>=0&&own[a]!=i)d.V7.mark(own[a]);}Za Qe[K]Xb nn=0,ind[K]Xb k=i==m?0:T3;Xg<=m;j++Qg Vl=arc(d.X1,J6[j].Q5)-Q2[j]+share[j?j-1:m]-share[i];Xn[W3=Vl/K8;if(Vm&&j!=m&&j!=i&&j!=k Qg ns=T1?J5(J6[j].Q5,d.X1):J5(d.X1,J6[j].Q5)Zq ns>0.01)Vl+=0.12*K8*ns;Vf j==m||j==i||j==k Ue z=Vl-disp*K8*(.014*abs(pi[k]-pi[j])+.2*Y1 4,Xj{0,J6[j].early-pi[k],pi[k]-J6[j].late}))Hy nn==degree&&Qe[nn-1]>=z Xt t=Y1 nn,degree-1);Y5 t&&Qe[t-1]<z)Qe[t]=Qe[t-1],ind[t]=ind[t-1],--t;Qe[t]=z;ind[t]=j;nn=Y1 nn+1,degree);}Xg<nn;j++)d.pref.mark(ind[j]);}}Yu scan(Zk,X8,Zc l,Zc r,Yq T1,Za Th){prepare(s,Vb,l,r,T1)Xb m=Uj;Line*x=X0,*y=after;x[0]={Y8(m),Y8(m),0,m,0,0}Xb n=1,Zz=-1,ix=H7 K7=1.e-12,low=-1.;Zc owner=0,id0=-1;Za ev=fee*K8*(.4+1.2*Qc),eta=noise*K8*1.7*Qc Vn inv=W7*Xy/K8;ev/=K8;eta/=K8;Z8<4096;i++)noise0[i]=eta*Bm[Va Vo];Yk<m&&n;k++Y7!(k&3)&&Zv>Th)Xi Zc num=0;K9++Xb counts[256]={}Vn floor=low-margin;Ki suffix={~Y8(k+1).a&Y8(m).a,~Y8(k+1).b&Y8(m).b}Yz j=0;j<n;j++H8&t=x[j];Ki a=t.rem;Zc w=Q9[t.due.Ws()],expires=J6[w].late,at=t.tm;if(expires<at Xt v=t.X1;Ki heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Xb gaps=heads.Yv();Ki Kr=(heads|J6[v].pref)&a;Zc Bh=heads.Ws(Hy Bh+1<m&&a.has(Bh+1))Kr.mark(Bh+1)Zq expires==at)Kr={},Kr.mark(w);Y5 Kr Yb i=Kr.pop();Z4&z=J6[i]Zq z.early>at||z.late<at||(i!=w&&expires<at+z.Wo)||(z.V7&a)Xt g=gaps+Zc(i&&a.has(i-1))+Zc(a.has(T3))-1;if(g>cap)Zf ll C=0;if(i!=Bh){Ki b=a&Y8(i);Y5 b Jd=b.Ws()Xb e;if(u<64){U64 Qy=(~b.a)&(Hf<<u)Zq Qy){e=Xm(Qy);b.a&=(Hf<<e)Lt{e=64;b.a=0;}}Y6{U64 Qy=(~b.b)&(Hf<<(u-64));e=64+Xm(Qy);b.b&=(Hf<<(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Za d=t.Xn+Xn[v][i]-C*inv;Ki tail=a;tail.del(i)Zq tail.a==suffix.a&&tail.b==suffix.b Qg Xa=d+Xn[i][Wz Zq Xa>K7)K7=Xa,Zz=k,owner=j,id0=i;}Zr h=t.hash^Wf[i]Xb b=(h+Wf[i]*13585u)Hz;Za fit=d-ev*g+noise0[Va&4095]Zq fit<floor&&n>Yy/2&&h!=0 Xt e;if(tab[b]==K9&&pool[loc[b]].code==h&&pool[loc[b]].J6==i){e=loc[b]Zq d<=pool[e].raw)Zf counts[cutbin[e]]--Lt tab[b]=K9,loc[b]=e=num++Xb bin=84+Zc(Vx(fit-low)*bins,-84.,171.));counts[bin]++;cutbin[e]=bin;pool[e]={d,fit,h,j,(J3)i};}}Zc cap=Yy,Ha=255;Y5 Ha>0&&cap>counts[Ha])cap-=counts[Ha--]Zq num>=Yy)low+=(Ha-84)/bins;Y6 low=Xj-2.5,low-.2);n Qu Ub<num&&n<Yy;a He b=cutbin[a]Zq b<Ha||(b==Ha&&--cap<0)Xt j=n++;Z4&c=pool[a]Xb i=c.J6;Z4&z=J6[i];Z4&t=y[j];t=x[c.src];route[k][j]={(J3)c.src,(J3)i};t.Xn=c.raw;t.rem.del(i);t.due.del(z.Z1);t.tm+=z.Wo;t.X1=i;t.hash=c.code;}Qf(x,y);Vf Zz>=0 Yb ids[M];ids[Zz]=id0;ix=owner;Y0=Zz-1;k>=0;k--H8 z=route[k][ix];ids[k]=z.J6;ix=z.father;}Z4 p=Z3;Zc a=T1?r-pi[Zz+1]:l;Yk<=Zz;k++H8&z=
J6[ids[T1?Zz-k:k]]Yz j=z.at;j<z.to;j++)p[a++]=Z3[j];Vf!X4(p))Zd;if(Ut>B)W7=Y1 32.,W7*1.35);Y6{W7=Xj 1.,W7*.91)Zq scoreF(p)>s.F()+1.e-12)s.Wt p),Yj}}}Yu apply(Zk,X8,Za Th){Y5 Zv<Th H8[l,r]=select(s,Vb)Xb a=r-l;scan(s,Vb,l,l+a,Zt(2),Th);}}};Yd polish(Zk,Lo){Z7>firstSucc(N),lastPred(N);Yq Hb=Kj Y5 Hb&&Zv<Z1){Hb=Zp Zb Ub<N&&Zv<Z1;a++)Zb Wo=1;Wo<=4;Wo++)Zb dir=0;dir<2;dir++)Zb d=1;d<N;d++){V8 m;Xv=0;if(dir==0){Tu=a+Wo;V1=Jh+d-1 Lt{Jh=a;V1=a+Wo-1;V4=a-d;Vf V4<0||V1>=N||Jh>V1)Xi Wn Zq Uc,1)>Wd&&Q3(W1){Vp;Hb=Kj}Vf Zv>=Z1)Xi U1 Yb fs=N,lp=-1;Bw:Kx[Up]])fs=Y1 fs,Vw)Yz u:V7[Up]])lp=Xj lp,Kl);firstSucc[i]=fs;lastPred[i]=lp;}Zb Ub+2<N&&Zv<Z1;++a Yb x=Z3[a],cMax=Y1{H0,hi[x],firstSucc[a]-1})Yz c=a+2;c<=cMax;++c Yb y=Z3[c]Zq lo[y]>a||lastPred[c]>=a)Zf V8 m{};Xv=1;Tu=-1;V1=c;deltaSwap(W1 Zq Uc,1)>Wd&&L8(W1){Vp;Hb=Kj Xi}}}}Yj}Yd Qi(Zo&W8,Qr&We){Zo W9;W9.Wt We);Yq improves=W8.Xa>B?W9.Xa<W8.Xa:W9.Xa<=B&&W9.F()>W8.F()+Wd;if(improves&&X4(We)){W8=Ls(W9);Yp(W8);}}Yd mergeChains(Zk,X8,Zc X2,Zc Xf,Za Hc){Ys Chain{Z7>jobs,required;Zg<ll>U8{0};}Uk[2];Z7>color(N,-1),Qe(N,0)Xb X3=0;V9 run=1+Zt(6)Yz k=X2;k<Xf;Yb Th=Y1 Xf,k+1+Zt(run))Zj;k<Th;++k Yb v=Xw;Chain&c=Uk[X3];color[v]=X3;c Qb.Ku;Qe[v]=Zc(c Qb Yl);c.U8.Zm c.U8.Hg+Ji);}X3^=1;Vf Tv.Xr)Zd;Zb d=0;d<2;++d)Bw:Uk[d]Qb Yb Bs Qu u:V7[v]Lr color[u]==1-d)Bs=Xj Bs,Qe[u]);Uk[d].required.Zm Bs);}V9 n0=Uk[0]Qb Yl,n1=Tv Yl,Tl=2*(n1+1);Vj Xk=-1e100;B1>dp((n0+1)*Tl,Xk);Zg<Zr char>Qq(dp Yl,0);V9 Vu=Uf(X2-1),after=Uf(Xf);Vj gainWeight=Ql+s.G);Z4 arc=Xx u,W2 gainWeight*sv(Kb Ur(Kb;};dp[0]=dp[1]=0;Z8<=n0;++i)Xg<=n1;++j Yb U9=i*Tl+2*j,k=X2+i+j;if(dp[U9]==Xk&&dp[U9+1]==Xk Xt prev0=i?Uk[0]Qb[i-1]:Vu,prev1=j?Tv[j-1]:Vu;ll ctx=L0+Yn[X2]+Uk[0].U8[i]+Uk[1].U8[j]Yz d=0;d<2;++d Yb h=d?j:i,other=d?i:j;Zh Chain&c=Uk[d]Zq h==Zc(c Qb Yl)||c.required[h]>other Xt v=c Qb[h]Zq k<V2||k>Vs Ue f0=dp[U9]+arc(prev0,v),f1=dp[U9+1]+arc(prev1,v)Xb dest=d?U9+3:U9+Tl;dp[Lq=Xj f0,f1)-Hc*Za(ctx*Ua)/B;Qq[Lq=f1>f0;}}Zc i=n0,j=n1,off=i*Tl+2*j;Zc d=dp[off+1]+arc(Tv.Hg,after)>dp[off]+arc(Uk[0]Qb.Hg,after);Z7>p=Z3;Y0=Xf-1;k>=X2;--k Yb Q6=Qq[i*Tl+2*j+d];Hk=d?Tv[--j]:Uk[0]Qb[--i];d=Q6;}Qi(s,p);}Yd Hd(Zk,X8,Zc Yy,Zc maxRun,Za Hc,Lo){Ys Unit{Zc Bt,end,Bu,latest;ll U8,Z2;};Zg<Unit>Uj;Z7>owner(N)V6 Yb b=Y1 N,a+1+Zt(maxRun));Unit u{a,b,0,N,Um,Us}Yz h=a;h<b;++h Yb v=Z3[h];owner[v]=Uj Yl;u.Bu=Xj u.Bu,V2-(h-a));u.latest=Y1 u.latest,Vs-(h-a));}Uj.Zm u);a=b;}V9 n=Uj Yl;Yy=Y1 Yy,n);V9 masks=1<<(Yy-1),Jq=2*Yy,Wr=masks*Jq;Vj Xk=-1e100;Z7>needed(n*Yy,0)Yz X0=0;X0<n;++X0)Zb t=0;t<Yy&&X0+t<n;++t){Zh Unit&u=Uj[X0+t]Yz h=u.Bt;h<u.end;++h)Zb p:V7[Z3[h]]Yb idx=owner[p]Zq idx>=X0&&idx!=X0+t)needed[X0*Yy+t]|=1<<(idx-X0);}}Vj Wh=Ql+s.G);B1>link(n*(4*Yy+1))Yz Ub<n;++a)Zb b=Xj 0,a-2*Yy);b<Y1 n,a+2*Yy+1);++b Yb x=Z3[Uj[a].end-1],y=Z3[Uj[b].Bt];link[a*(4*Yy+1)+2*Yy+b-a]=Wh*sv(x,y)Ur(x,y);}B1>dp(Wr,Xk),Yt(Wr);Zg<Zr J3>back((n+1)*Wr);Z7>Yv(masks),advance(1<<Yy)Yz m=1;m<masks;++m)Yv[m]=Yv[m>>1]+(m&1)Yz m=1;m<(1<<Yy);++m)advance[m]=(m&1)?1+advance[m>>1]:0;dp[Yy-1]Qu Ja=0;Ja<n;++Ja Y7(Ja&7)Lm&&Zv>=Z1)Zd;fill(Yt.Ym,Yt.Qj,Xk)Yz m=0;m<masks;++m Yb X0=Ja-Yv[m]Zq X0<0||X0>=n Xt Jb=m<<1;if(n-X0<Yy&&(Jb>>(n-X0))Xt Qn=Uj[X0].Bt;ll ctx=L0+Yn[Qn]Yz Qy=Jb;Qy;Qy&=Qy-1){Zh Z4&u=Uj[X0+Uo(Qy)];Qn+=u.end-u.Bt;ctx+=u.U8 Wm Js=((1<<Y1 Yy,n-X0))-1)&~Jb Zj;Js;Js&=Js-1 Yb t=Uo(Js),b=X0+t Zq(needed[X0*Yy+t]&~Jb)||Qn<Uj[b].Bu||Qn>Uj[b].latest Xt combined=Jb|(1<<t),Q8=advance[combined],dest=(combined>>(Q8+1))*Jq+Yy+t-Q8;Za Zz
=Xk;Zc Q2 Qu z=0;z<Jq;++z Qg Kh=dp[m*Jq+z]Zq Kh==Xk Xt a=X0+z-Yy;if(a>=0)Kh+=link[a*(4*Yy+1)+2*Yy+b-a]Zq Kh>Zz){Zz=Kh;Q2=m*Jq+z;}Vf Zz==Xk)Zf Zz-=Hc*Za(ctx*Uj[b].Z2)/B;if(Zz>Yt[Lq){Yt[Lq=Zz;back[(Ja+1)*Wr+Lq=Q2;}}}dp.Qf(Yt)Wm z=max_element(dp.Ym,dp.Ym+Jq)-dp.Ym Zq dp[z]==Xk)Zd;Z7>p(N)Xb end=N;Zb Ja=n;Ja>0;--Ja Yb X0=Ja-Yv[z/Jq],idx=X0+z%Jq-Yy;Zh Z4&u=Uj[idx];end-=u.end-u.Bt;Bi(Lv+u.Bt,Lv+u.end,p.Ym+end);z=back[Ja*Wr+z];}Qi(s,p);}Yd exactBudget(Zk Y7 N>18||H9<=B)Zd;V9 Bp=1<<N;Zg<ll>ctx(Bp,L0),Zz(Bp,B+1);Zg<Zr char>Qq(Bp);Z7>Bs(N,0);Wv)Zb p:V7[v])Bs[v]|=1<<p;Zz[0]Qu Vq=0;Vq<Bp;++Vq Y7 Vq)ctx[Vq]=ctx[Vq&(Vq-1)]+O[Uo(Vq)]Zq Zz[Vq]>B Xt Qn=__builtin_popcount(Vq)Yz X2=(Bp-1)^Vq;X2;X2&=X2-1 Yb v=Uo(X2)Zq(Bs[v]&~Vq)||Qn<V2||Qn>Vs)Zf ll Xa=Zz[Vq]+ctx[Vq]*Ua+Ji*POUT[v]Xb dest=Vq|(1<<v)Zq Xa<Zz[Lq){Zz[Lq=Xa;Qq[Lq=v;}}Vf Zz.Hg<=B){Z7>p(N)Xb Vq=Bp-1;Y0=H0;k>=0;--k){Hk=Qq[Vq];Vq^=1<<Hk;}s.Wt p);Yj}}Jc smallSearch(Zk,Lo){Z7>We(N),Bs(N);Wv)Qw)Bs[v]|=1<<u;Zr visits=0;Yq stopped=Zp Z4 dfs=[&](Z4&&self,Zc k,Zc Vq,ll ctx,ll Xa,Za g,Za e)->Yu{if((++visits&4095)Lm&&Zv>=Z1)stopped=Kj if(stopped||Xa>B)Zd;if(k==N Qg f=logq(g)-Za(Xa)/B-0.002*e;if(f>U3){s.Wt We);Yj}Zd;}Wv Lr!(Vq&(1<<v))&&Vs<k)Zd;Wv Y7(Vq&(1<<v))||(Bs[v]&~Vq)||V2>k Xt X1=k?We[k-1]:-1;We[k]=v;self(self,k+1,Vq|(1<<v),ctx+Ji,Xa+Ua*ctx+POUT[v]*Ji,g+sv(X1,v),e+rv(X1,v));}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;}Yd exactWindowDP(Zk,Lo Y7 Zv>=Z1)Zd;Zg<Z7>>C(N+1);Zg<ll>forcedO(N+1,L0)Xb maxC=0;Yk<=Hl){Wv Y7 Vs<k)forcedO[k]+=Ji;Vk V2<k&&Vs>=k)C[k].Ku;}maxC=Xj maxC,Wk C[k]Yl)Zq maxC>20)Zd;}Zg<Z7>>bitOf(N+1,Z7>(N,-1));Yk<=Hl)Zb Hp<Wk C[k]Yl;++b)Hn[C[k][b]]=b;Z4 solveLinear=[&](Za Wh,Za Z2)->Z7>{Ys St{Zi Vq;X5 X1;Za Kh;Zc Qq;};Zg<Zg<pair<X5,X5>>>K6(N+1);Zg<Zg<St>>lay(2);lay[0].Zm{0u,-1,Bb,-1});V0 HSIZE=1<<20,MAX_ST=24000;Zg<Zu>hkey(HSIZE,Hf);Z7>hval(HSIZE,-1),Tm;Tm.reserve(16384);Yk<Hl Y7(k&7)Lm&&Zv>=Z1)Zd{}Xb Bv=0,Jt=-1;Z7>elig;Wv)if(V2<=k&&Vs>=k){elig.Ku Zq Vs==k Y7 Hn[v]>=0)Bv|=1<<Hn[v];Y6 Jt=v;}}Zc szK=Wk C[k]Yl,nextBit[22]Yz Hp<szK;++b)nextBit[b]=bitOf[Wz[C[k][b]];Ys EI{Zc v,ob,nb;Zi preq;};Zg<EI>einf;Bw:elig){Yq blk=Zp Zi preq Qu u:V7[v]Y7 Qh<k Xt bu=Hn[u]Zq bu>=0)preq|=1u<<bu;Y6{blk=Kj Xi}Vf!blk)einf.Zm{v,Hn[v],bitOf[Wz[v],preq});}Z4&curL=lay[k&1];Z4&Ju=lay[!(k&1)];Ju.clear()Yz Qn:Tm){hkey[Qn]=Hf;hval[Qn]=-1;}Tm.clear()Yz si=0;si<Wk curL Yl;++si){Zh St&st=curL[si];Zi missM=Kt Bv&~st.Vq;Zc nMiss=__builtin_popcount(missM)+(Jt>=0?1:0)Zq nMiss>1)Zf ll ctx=forcedO[k];Zi mm=st.Vq,proj=0;Y5 mm Yb b=Uo(mm);mm&=mm-1;ctx+=O[C[k][b]]Xb nb=nextBit[b]Zq nb>=0)proj|=1u<<nb;}for(Zh Z4&ei:einf Yb v=ei.v;if(ei.ob>=0&&((st.Vq>>ei.ob)&1u)Ts nMiss==1 Y7 Jt>=0 Y7 v!=Jt)Zf}Vk ei.ob<0||!((missM>>ei.ob)&1u))Zf Vf(ei.preq&~st.Vq)!=0)Zf Zi nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Vn lk=st.X1>=0?(Wh*sv(st.X1,v)Ur(st.X1,v)):Bb;Za nv=st.Kh+lk-Z2*Za(ctx*Ua+Ji*POUT[v])*Xy;Zu Wf=((Zu)nm<<10)|(Zu)(v+1)Xb h=Jf Wf*0x9e3779b97f4a7c15ULL)>>(64-20));Y5 hkey[h]!=Hf&&hkey[h]!=Wf)h=(h+1)&(HSIZE-1)Zq hkey[h]==Hf){hkey[h]=Wf;hval[h]=Wk Ju Yl;Tm.Zm h);Ju.Zm{nm,(X5)v,nv,si})Lt{Zc ix=hval[h]Zq nv>Ju[ix].Kh){Ju[ix].Kh=nv;Ju[ix].Qq=si;}}}Vf Ju.Xr)Zd{}Zq Ju Yl>MAX_ST){J2(Ju.Ym,Ju.Ym+MAX_ST,Ju.Qj,[](Zh St&a,Zh St&b){Zd a.Kh>b.Kh;});Ju.U2(MAX_ST);}K6[Wz.reserve(Ju Yl)Zj Z4&v:Ju)K6[Wz.emplace_back(v.X1,v.Qq);}Z4&fin=lay[N&1]Zq fin.Xr)Zd{}Xb bi Qu i=1;i<Wk fin Yl;++i)if(fin[i].Kh>fin[bi].Kh)bi=i;Z7>ord(N)Xb ci=bi;Y0=N;k>=1;--k){ord[k-1]=K6[k][ci].Ws;ci=K6[k][ci].Xu;}Zd ord
;}Vn Z2=Uh;Zb it=0;it<5&&Zv<Z1;++it Qg Wh=Ql+(Uz?s.G:K3.G));Z4 p=solveLinear(Wh,Z2)Zq p.Xr)Xi ll c=Ut Vn prevBest=U3;Qi(s,p)Zq c>B)Z2=Y1 1e6,Z2*2.5+0.5);Vk Z2>Uh)Z2=Xj Uh,0.5*(Uh+Z2));Vk it>=1&&fabs(U3-prevBest)<Wd)Xi}}Zc main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Vj TL=atof(envs("ROUTE_TL","4.75"));RNG Vb(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);readAll();N=Wk Xs;L0=Xs;B=Xs;Qv.U2(N);O.U2(N);T9.U2(N);POUT.U2(N);Ba=0;Vv){Qv[i]=readReal();O[i]=Xs;T9[i]=Xs;POUT[i]=Xs;Ba+=Qv[i];anchorCost+=T9[i]*L0+O[i]*POUT[i];}SR.assign(Zx)N*N,0)Kd<Zx)N*N;i++)SR[i]=Y1 Bz,100000u)Kd<Zx)N*N;i++)SR[i]|=Y1 Bz,1000u)<<17;Zc M=Wk Xs;Kx.Ww,{});V7.Ww,{})Yz e=0;e<M;e++Jd=Wk Xs-1,v=Wk Xs-1;Kx[u].Ku;V7[v].Zm u);}lo.U2(N);hi.U2(N);Vv){lo[i]=Wk Xs-1;hi[i]=Wk Xs-1;}U=Ba+100.0*(H0);Xy=Uh/(Za)B;propagateWindows();Vv)B9}Vn maxRowS Qu Ub<N;a++Qg m Qu Hp<N;b++)m=Xj m,sv(W0);maxRowS+=m;}L7=Xj Uh,Ba+0.7*maxRowS);toll=.15;slotPrices();K2(Uh/L7);Uw;Zg<pair<string,Z7>>>Q0;Z7>edf=Ks[](Zc,W2 Vt(v);}Hy edf.Xr||!X4(edf)){Vy none(N,0);edf.clear();edfFrom(none,0,&edf);}Q0.Zm{"edf",edf}Hy N>1)Q0.Zm{"sidney",Qz(sidneyOrder(Y1 TL*0.14,Zv+0.55)))}Hy N>1)Q0.Zm{"nn",Ks[](Zc X1,W2 X1<0?1e-9*Vt(v):wEdge(X1,v);})})Vn Qp=0;if(N>1&&N<=600)Q0.Zm{"cc",Qz(cycleCoverPath(Qp))}Hy N>10)jointSeeds(Q0,Vb,TL*0.13);Zo Jj;Yq have=Zp Za bestSeedF=-Z9;ll Wb=numeric_limits<ll>::Xj)Zj Z4&[name,p]:Q0 Y7!X4(p))Zf ll c=Ut Vn f=scoreF(p);Yq better=!have||(c<=B&&(Wb>B||f>bestSeedF))||(c>B&&Wb>B&&c<Wb)Zq better){Jj.Wt p);have=Kj bestSeedF=f;Wb=c;}Vf!have Y7!X4(edf))Zd 1;Jj.Wt edf);}Yp(Jj);Yq exact=N<=10&&smallSearch(Jj,TL*0.8)Zq N>=2&&!exact){exactBudget(Jj);exactWindowDP(Jj,Y1 TL*0.25,Zv+0.45)Hy Jj.Xa>B){Hd(Jj,Vb,7,1,1e10,TL*0.2)Yz Jm=0;Jm<8&&Jj.Xa>B&&Zv<TL*0.18;++Jm)mergeChains(Jj,Vb,0,N,1e6)Yz restart=0;Jj.Xa>B&&Zv<TL*0.96;++restart){Zo Tn=Jj;if(restart%3==1){Zh Z4&p=Q0[Zt(Q0 Yl)].Xu;if(X4(p))Tn.Wt p);}budgetPhase(Tn,Vb,Y1 TL*0.96,Zv+TL*0.065)Hy Tn.Xa<Jj.Xa)Jj=Ls(Tn)Zq Jj.Xa>B)Hd(Jj,Vb,7,1+Zt(5),1e10,TL*0.96);}}Yp(Jj);{Zc mobility=0;U1)mobility+=hi[i]-lo[i]Vn cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;anneal(Jj,Vb,TL*(N<50?.962:cutoff),.7);Jj=Uz?Jj:K3;if(N>=50&&!Uz Qg tm=Zv Zq Hi)net.solve(Jj,Y1 TL*.945,tm+TL*0.05));buildNetEdges()Vn preBF=U3;Ze Band w;w.apply(Jj,Vb,TL*.98)Zq Hi&&U3>preBF+Wd&&Zv<TL*.990){Jj=K3;net.solve(Jj,Y1 TL*.992,Zv+TL*0.015),Xj 0,Hi-960));}}}Zo s=Uz?Jj:K3;polish(s,TL*0.994)Zq!Uz&&Zv<TL){s=K3;polish(s,TL);}}Qr&out=Uz?Jj.p:K3.p;string buf Qd){buf+=to_string(out[Bc?H0-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;}
