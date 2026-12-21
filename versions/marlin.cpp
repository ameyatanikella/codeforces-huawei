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
#define Zi ;for(
#define Zj uint32_t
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
#define Zz range
#define Z0 deadline
#define Z1 price
#define Z2 s.p
#define Z3 [505]
#define Z4 auto
#define Z5 best
#define Z6 Ze inline
#define Z7 Zb i=0;i
#define Z8 Zg<Zc
#define Z9 numeric_limits<Za>::infinity()
#define Ya Zb v=0;v<N;
#define Yb ){Zc
#define Yc Zd Zp
#define Yd Ze void
#define Ye Zb u=0;u<N;u++)
#define Yf s.invQG
#define Yg Zb u=0;u<N;u++
#define Yh Zk,Zh Move&m
#define Yi offerBest(s);
#define Yj s.pos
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
#define Yy Zb j=0;j
#define Yz width
#define Y0 Zb k
#define Y1 min(
#define Y2 precedenceBlock(s
#define Y3 (Zc a,Zc b)
#define Y4 recent
#define Y5 while(
#define Y6 else
#define Y7 prefix
#define Y8 ){if(
#define Y9 sizeof(Zc)
#define Xa Zb a=0;a
#define Xb cost
#define Xc ;Zc
#define Xd distance
#define Xe IN[IP]>='0'&&IN[IP]<='9')
#define Xf weight
#define Xg right
#define Xh Yb a=m.a,b=m.b,c
#define Xi break;
#define Xj impossible
#define Xk max(
#define Xl 524287)
#define Xm __builtin_ctzll
#define Xn value
#define Xo diff
#define Xp fraction
#define Xq mainPass
#define Xr empty()
#define Xs readInt()
#define Xt )Zf Zc
#define Xu Z2[k]
#define Xv second
#define Xw m.type
#define Xx [&](Zc
#define Xy INV_B
#define Xz start
#define X0 front
#define X1 last
#define X2 left
#define X3 side
#define X4 Z7<N;i++
#define X5 validOrder
#define X6 int16_t
#define X7 preferred
#define X8 forbidden
#define X9 RNG&rng
#define Va total
#define Vb rng.Yt()
#define Vc rng
#define Vd frac
#define Ve iters
#define Vf Ze Za
#define Vg 131071)
#define Vh }if(
#define Vi scale
#define Vj Ze Zc
#define Vk Zh Za
#define Vl Y6 if(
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
#define Vy Yj[v]
#define Vz Zg<char>
#define V0 coalFwd
#define V1 constexpr Zc
#define V2 m.c
#define V3 lo[v]
#define V4 x=Z2[a],y=Z2
#define V5 clamp(
#define V6 m.a
#define V7 Ya v++)if
#define V8 Move
#define V9 Zh Zc
#define Ua PIN[v]
#define Ub deltaF(s,m
#define Uc Zb b=0;b
#define Ud (IN[IP++]-'0')
#define Ue ;Zb
#define Uf s.at
#define Ug dGi;s.Ei+=m.dEi;s.syncGE(
#define Uh 1.0
#define Ui coalBwd
#define Uj units
#define Uk chain
#define Ul i][j]
#define Um Za Z1,Za Zw
#define Un Yn[b]-Yn[a]
#define Uo .001+38*Y1.01,Yf)
#define Up fill_n
#define Uq __builtin_ctz
#define Ur Z2[i
#define Us prepareIncoming()
#define Ut -0.002*rv
#define Uu Yx[b]-Yx[a]
#define Uv fullCost(p)
#define Uw invT
#define Ux accepted
#define Uy makeCandidates()
#define Uz r.Zz
#define U0 IN[IP]==
#define U1 BEST.p.Xr
#define U2 resize
#define U3 BEST_F
#define U4 freeAll
#define U5 multiplier
#define U6 reject
#define U7 memory0
#define U8 tokens
#define U9 offset
#define Wa bestSeedCost
#define Wb u][v]
#define Wc 1e-12
#define Wd order
#define We key
#define Wf carry
#define Wg slope
#define Wh feasibleSamples
#define Wi Z6 Yq
#define Wj (Zc)
#define Wk )Zf Za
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
#define Wv ){Za
#define Ww Ya++v
#define Wx assign(N
#define Wy Zn::Xd
#define Wz win.Va
#define W0 k+1]
#define W1 a,b)
#define W2 s,m)
#define W3 Zc v){Zd
#define W4 Z7<N;++i
#define W5 Xb+=m.dC;s.Gi+=m.Ug)
#define W6 rebuild
#define W7 prevDepth
#define W8 costPrice
#define W9 incumbent
#define Qa candidate
#define Qb 1ULL<<
#define Qc .jobs
#define Qd Vc.uni()
#define Qe ;Yk<N;k++
#define Qf pred
#define Qg rank
#define Qh swap
#define Qi hi[u]
#define Qj considerRoute
#define Qk end()
#define Ql Y4.Yv
#define Qm Uh/Xk Uh,Qsum
#define Qn memcpy
#define Qo pos
#define Qp row
#define Qq coverBound
#define Qr parent
#define Qs Zh Z8>
#define Qt ;memmove(p
#define Qu v=Y4.Yt[u]
#define Qw cutoff=Xk 0.,ans.We-noise)-center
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
#define Ja Ze Yq
#define Jb Yb u
#define Jc m.dGi
#define Jd Zc((
#define Je m.dEi
#define Jf m.b
#define Jg O[v]
#define Jh cur
#define Ji >>19)
#define Jj alternatives(s);Uy;initQ(Zs);Us
#define Jk .001
#define Jl gap
#define Jm edgeScale
#define Jn coin
#define Jo span
#define Jp nextMerge
#define Jq available
#define Jr mustFresh
#define Js nxtL
#define Jt Z2.data()
#define Ju s,Vc,m
#define Jv refreshValues(s);refreshBad(s)
#define Jw v=0;Y5 Xe v=v*10
#define Jx x=Z2[p1],y=Z2[p2
#define Jy Yh Xh=m.j,d=V2+1
#define Jz PREFN
#define J0 nth_element
#define J1 short
#define J2 netEdgeFreq
#define J3 netStrength
#define J4 job
#define J5 Ze Z8
#define J6 Zh Yh
#define J7 Zh{Zd
#define J8 lo[u]
#define J9 u,v)
#define Ka r.Yt()
#define Kb Zi Zy i=0;i
#define Kc ;Zh Zj M=0x1FFFFu;Jc=Jd n1&M)
#define Kd 56&15)<activeP&&na)u=active[(
#define Ke val
#define Kf Mask
#define Kg true;
#define Kh m.dC
#define Ki Yj[u]
#define Kj y==x||y==x+1)Yc
#define Kk Y3{Zd(a<0||b<0)
#define Kl changed
#define Km .000002
#define Kn ranking
#define Ko choices
#define Kp scheduleBy(
#define Kq (Zj)
#define Kr Zm v)
#define Ks .002*rv
#define Kt [i])
#define Ku Zk,Zn&w
#define Kv ;Xa<N;a++
#define Kw flow
#define Kx remCount
#define Ky lambda
#define Kz precedenceSwap
#define K0 edgePrices
#define K1 BEST
#define K2 credit
#define K3 gain
#define K4 trace
#define K5 high
#define K6 unit
#define K7 Zc(PIN Kt,X6(lo Kt,X6(hi Kt
#define K8 generation
#define K9 minbin
#define Ha improved
#define Hb costWeight
#define Hc frontierSearch
#define Hd ~0ULL
#define He back()
#define Hf template<class
#define Hg net.n
#define Hh Xq&&Zs
#define Hi p[k]
#define Hj N;++k
#define Hk crossed[u]
#define Hl bitOf[k]
#define Hm pair<Zc,Zc
#define Hn temp+(b-a)
#define Ho Yb p1=V6,p2=V2
#define Hp V8 m Zr!propose(Ju)Wk d=Ub
#define Hq Za)Gi*0.001;E=(Za)Ei*0.001
#define Hr ;Je=Jd n1 Vu+(n2 Vu+(n3 Vu
#define Hs Je+=Jd t Vu+(z Vu)-Jd l Vu
#define Ht Wf>=0?Wf:coins[Vb&4095]/Uw
#define Hu win
#define Hv )Zr
#define Hw ++Yb
#define Hx >>16
#define Hy N-1
#define Hz syncGE()
#define H0 Yy<N;j++
#define H1 (branch?Xv:Z5)
#define H2 seen
#define H3 soft
#define H4 ){Z4
#define H5 s.Xb
#define H6 ]Zr v<0)Yc
#define H7 Yw,RNG&r,V8&m
#define H8 ;Zj e=Zl[x][y]
#define H9 J6 Xh=V2,lenA=b-a,lenB=c
#define La j Hw w=Xk 0,Xk LOK[j]-sh
#define Lb ANC_W
#define Lc indeg
#define Ld place
#define Le fresh
#define Lf merit
#define Lg extension
#define Lh chainStep
#define Li ==0
#define Lj Z6 Za
#define Lk Za Z0
#define Ll Z3 Z3
#define Lm Yc Zc
#define Ln dest]
#define Lo )if(
#define Lp std::move
#define Lq ;}Y6
#define Lr refresh(s
#define Ls Z2.Ym
#define Lt Z1,Zw
#define Lu tableQ[u]
#define Lv Xx i,Zc j
#define Lw -Jd o1 Vu+(o2 Vu+(o3 Vu
#define Lx Zr t>Z0)Xi Za Vd=(t-Xz)
#define Ly fullGEi(Z2,s.Gi,s.Ei);s
#define Lz ANC_BS
#define L1 DESC_BS
#define L2 placed
#define L3 listSchedule
#define L4 QG_EST
#define L5 feasibleSwap
#define L6 bid
#define L7 gammaX
#define L8 pass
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
#define To V2+1
#define Tp tax[Wb
#define Tq minv[j]
#define Tr )Zf if(
#define Ts invQ[v]
#define Tt V6=a;Jf
#define Tu Uk[1]Qc
#define Tv V7(rem[v]
#define Tw Jf-V6,y=To-Jf,t Z3 Zr x
#define Tx w[Zx)a*n+nxt
#define Ty ;mx=Xk mx,w);sum+=w*Xf
#define Tz rev
#define T1 -Yn
#define T2 i+1
#define T3 =0;Zb
#define T4 BADA[Uz(Wq)]
#define T5 p+x,Y9*y)
#define T6 s.W6(V6,V2);
#define T7 SR[Zx)a*N+b]
#define T8 Hy;i>=0;i--Jb=topo[i]
#define T9 Jc+=Jd t&Vg+(z&Vg)-Jd
#define Ba PIN
#define Bb succ
#define Bc Qsum
#define Bd 0.0
#define Be mirrored
#define Bf canBeAdj
#define Bg priority
#define Bh incoming
Ys RNG{Zu s;explicit RNG(Zu x):s(x?x:88172645463325252ULL){}Zu Yt(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Za uni(){Zd(Yt()>>11)*(Uh/9007199254740992.0)Wm Zz(Zc n){Zd Wj(((Yt()Wu*(Zu)Kq n)Wu;}};Ze Zh char*envs(Zh char*k,Zh char*d){Zh char*v=getenv(k);Zd v?v:d;}Ze Vz IN;Ze Zy IP=0;Yd readAll(){IN.U2(1<<22);Zy Wo=0 Zi;;Y8 Wo==IN Yl)IN.U2(IN Yl*2);Zy r=fread(IN.data()+Wo,1,IN Yl-Wo,stdin)Zr r==0)Xi Wo+=r;}IN.U2(Wo);IN.Zm 0);}Yd skipWs(){Y5 IN[IP]&&(U0' '||U0'\n'||U0'\r'||U0'\t'||U0'\v'||U0'\f'))IP++;}Ze ll Xs{skipWs();ll Jw+Ud;Zd v;}Ze Zj readMilli(){skipWs();Zj Jw+Kq Ud;v*=1000;if(U0'.'){IP++;Zj Vi=100;Y5 Xe{v+=Vi*Kq Ud;Vi/=10;}}Zd v;}Vf readReal(){skipWs()Vp Jw+Ud Zr U0'.'){IP++Vp f=0.1;Y5 Xe{v+=Ud*f;f*=0.1;}}Zd v;}Vj N;Ze ll L0,B;Ze Zg<Za>Qv;Ze Zg<ll>O,Ba,POUT;Ze Zg<Zj>SR;Ze Zg<Z8>>Bb,Qf;J5>lo,hi;Vf Bc,U;Z6 Zj sr Kk?0u:T7;}Lj sv Kk?Bd:(Za)(T7&0x1FFFFu)*0.001;}Lj rv Kk?Bd:(Za)(T7 Vu*0.001;}Lj logq(Za G){Zd U==0?Bd:log(Xk Bc+G,Wc));}Vf Xy=Uh;Lj dlogqFast(Za G,Za invQG,Za dG Y8 U==0)Zd Bd;if(invQG>Uh||Bc+G+dG<Uh)Zd Tm+dG)-Tm)Vp x=dG*invQG;if(x>=0.05||x<=-0.05)Zd Tm+dG)-Tm);Zd x*(Uh-x*(0.5-x*(Uh/3.0-x*0.25)));}Lj fastAccept(Za z Wv zc=z>-20.0?z:-20.0;zc=zc<Bd?zc:Bd;int32_t Qx=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Qn(&r,&Qx,sizeof r)Vp v=z>-20.0?(Za)r:Bd;Zd z>=Bd?Uh:v;}Ja Be;Ze ll anchorCost;Ze ll fullCost(Qs&p){ll ctx=0,c=anchorCost;Zb a:p){c+=Ba[a]*ctx;ctx+=O[a];}Zd c;}Yd fullGEi(Qs&p,ll&Gi,ll&Ei){Gi=Ei=0;Yk+1<N;k++){Zj v=SR[Zx)Hi*N+p[W0];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Yd fullGE(Qs&p,Za&G,Za&E){ll Gi,Ei;fullGEi(p,Gi,Ei);G=(Hq;}Vf scoreF(Qs&p Wv G,E;fullGE(p,G,E);Zd Tm)-(Za)Uv/(Za)B-0.002*E;}Ja X5(Qs&p Y8(Zc)p Yl!=N)Yc Z8>Qo(N,-1)Qe Y8 Hi<0||Hi>=N||Qo[Hi]!=-1)Yc Qo[Hi]=k;}Ye{if(Qo[u]<J8||Qo[u]>Qi)Yc Vm[u]Lo Qo[u]>=Qo[v])Yc}Yr}Ys Data{Zc o,p;X6 e,l;};Ze Data data0 Z3;J5>topo;Vj Lb=0;Ze Zg<Zu>Lz,L1;Wi isAnc Y3{Zd(Lz[Zx)a*Lb+(b>>6)]>>(b&63))&1ULL;}Wi hasInter Y3{Zh Zu*da=&L1[Zx)a*Lb],*ab=&Lz[Zx)b*Lb]Ue w=0;w<Lb;++w)if(da[w]&ab[w])Yr Yc}Wi Bf Y3{Zd a!=b&&!isAnc(W1&&Xk lo[a]+1,lo[b])<=Y1 hi[a]+1,hi[b])&&!hasInter(W1;}Yd propagateWindows(){Z8>Lc(N,0);Ye Vm[u])Lc[v]++;topo.clear();Z8>st;Ye if(!Lc[u])st.Zm u);Y5!st.Xr Jb=st.He;st.pop_back();topo.Zm u);Vm[u]Lo--Lc[v]Li)st.Kr Wm W=(N+63)/64;Lb=W;Zg<Zu>desc(Zx)N*W,0),anc(Zx)N*W,0)Ue i=T8;Vm[u]){desc[Zx)u*W+v/64]|=Qb(v%64)Ue w=0;w<W;w++)desc[Zx)u*W+w]|=desc[Zx)v*W+w];}}X4 Yb v=topo[i];Vs){anc[Zx)v*W+u/64]|=Qb(u%64)Ue w=0;w<W;w++)anc[Zx)v*W+w]|=anc[Zx)u*W+w];}}Lz=anc;L1=desc;Z4 members=[&](Zh Zg<Zu>&bs,Zc u){Z8>out;Zb w=0;w<W;w++){Zu x=bs[Zx)u*W+w];Y5 x Yb b=Xm(x);out.Zm w*64+b);x&=x-1;}}Zd out;}Ue round=0;round<4;round++){Yq Kl=Zp Zb i=T8;Z8>d=members(desc,u)Zr d.Xr)Zf Z8>hs;Zb v:d)hs.Zm Vv);sort(hs.Ym,hs.Qk)Xc Z5=Qi Zi Zy k=0;k<hs Yl;k++)Z5=Y1 Z5,hs[k]-Wj(k+1)Hv Z5<Qi){Qi=Z5;Kl=Kg}}X4 Yb v=topo[i];Z8>a=members(anc,v)Zr a.Xr)Zf Z8>ls;Zb u:a)ls.Zm J8);sort(ls.rbegin(),ls.rend())Xc Z5=V3 Zi Zy k=0;k<ls Yl;k++)Z5=Xk Z5,ls[k]+Wj(k+1)Hv Z5>V3){V3=Z5;Kl=Kg}Vh!Kl)Xi}}Ja edfFrom(Zh Vz&L2,Zc Xz,Z8>*out=nullptr){Z8>Lc(N,0);Ye if(!L2[u])Vm[u])Lc[v]++;Zg<Z8>>bucket(N+1);priority_queue<Hm>,Zg<Hm>>,greater<Hm>>>ready;Z4 release=Xx v,Zc k Y8 V3<=k)ready.push({Vv,v});Y6 bucket[V3].Kr;};Ye if(!L2[u]&&Lc[u]Li)release(u,Xz);Y0=Xz;k<N;k++){Zb v:bucket[k])ready.push({Vv,v});bucket[k].clear(Hv ready.Xr)Yc Z4[h,v]=ready.top();ready.pop(Hv h<k)Yc if(out)out->Kr Ue w:Bb[v]Lo--Lc[w]Li)release(w,k+1);}Yr}Hf Priority,class OnPick
>J5>L3(Priority Bg,OnPick onPick){Z8>Bh(N),due(N),Wd;Vz L2(N);Ww){Bh[v]=Qf[v]Yl;++due[Vv];}Yk<Hj Yb Yv=0,cut=k Zi;cut<N;++cut){Yv+=due[cut]Zr Yv>=cut-k+1)Xi}Zc Z5=-1,X1=k?Wd.He:-1;Za Xn=-Z9;Ww Y8 L2[v]||Bh[v]||V3>k||Vv>cut||Vv<k Wk x=Bg(X1,v)Zr x>Xn){Z5=v;Xn=x;}Vh Z5<0)Zd{};Wd.Zm Z5);L2[Z5]=1;--due[hi[Z5]];Vm[Z5])--Bh[v];onPick(Z5);}Zd Wd;}J5>Kp Zh function<Za(Zc,Zc)>&Bg){Zd L3(Bg,[]Wj{});}J5>Qy(Qs&desired){Z8>Qg(N)Qe)Qg[desired[k]]=k;Zd Kp Xx,W3-(Za)Qg[v];});}Vf L4=Uh;Lj wEdge Y3{Zd sv(W1-0.002*L4*rv(W1;}Vf Vw(W3 Jg==0?1e18:(Za)Ua/(Za)Jg;}Ys Dinic{Ys E{Zc to;Za cap;Zc Tz;};Zg<Zg<E>>g;Z8>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Yu add(Zc a,Zc b,Za c){g[a].Zm{b,c,Wj g[b]Yl});g[b].Zm{a,0,Wj g[a]Yl-1});}Yq bfs(Zc s,Zc t){fill(lvl.Ym,lvl.Qk,-1);lvl[s]=0;Z8>q{s}Kb<q Yl;i++)for(Z4&e:g[q[i]]Lo e.cap>Wc&&lvl[e.to]<0){lvl[e.to]=lvl[q[i]]+1;q.Zm e.to);}Zd lvl[t]>=0;}Za dfs(Zc v,Zc t,Za f Y8 v==t)Zd f;Zb&i=it[v];i<Wj g[v]Yl;i++){E&e=g[v][i]Zr e.cap>Wc&&lvl[e.to]==lvl[v]+1 Wv d=dfs(e.to,t,Y1 f,e.cap)Hv d>Wc){e.cap-=d;g[e.to][e.Tz].cap+=d;Zd d;}}}Zd 0;}Za Kw(Zc s,Zc t Wv f=0;Y5 bfs(s,t)){fill(it.Ym,it.Qk,0);Y5 Za d=dfs(s,t,1e300))f+=d;}Zd f;}Vz sourceSide(Zc s){Vz H2(g Yl,0);Z8>q{s};H2[s]=1 Kb<q Yl;i++)for(Z4&e:g[q[i]]Lo e.cap>Wc&&!H2[e.to]){H2[e.to]=1;q.Zm e.to);}Zd H2;}};J5>smithWithin(Zh Vz&inSet){Z8>X2(N,0);V7(inSet[v])Vs)if(inSet[u])X2[v]++;priority_queue<pair<Za,Zc>>pq;V7(inSet[v]&&!X2[v])pq.push({Vw(v),-v});Z8>out;Y5!pq.Xr Yb v=-pq.top().Xv;pq.pop();out.Kr Ue w:Bb[v]Lo inSet[w]&&--X2[w]Li)pq.push({Vw(w),-w});}Zd out;}J5>sidneyOrder(Lk){Vz rem(N,1)Xc Kx=N;Z8>out;Y5 Kx>0&&Zv<Z0){Z8>avail;Tv){Yq ok=Kg Vs)if(rem[u]){ok=Zp Xi}if(ok)avail.Kr Wm zero=-1;Zb v:avail)if(Jg==0){zero=v;Xi}if(zero>=0){out.Zm zero);rem[zero]=0;Kx--;Zf}Zc bestV=avail[0]Ue v:avail)if(Vw(v)>Vw(bestV))bestV=v;Vz A(N,0);A[bestV]=1;Za Ky=Vw(bestV),Vi=1;Tv)Vi+=Ua+Ky*Jg Ue iter=0;iter<40;iter Hw s=N,t=N+1;Dinic d(N+2)Vp Qo=0;Tv Wv w=Ua-Ky*Jg Zr w>0){d.add(s,v,w);Qo+=w;}Vl w<0)d.add(v,t,-w);Vs)if(rem[u])d.add(v,u,1e300);}Za f=d.Kw(s,t)Zr Qo-f<=1e-9*Vi)Xi Vz X3=d.sourceSide(s),C(N,0)Vp sp=0,so=0;Zc cnt=0;Tv&&X3[v]){C[v]=1;sp+=Ua;so+=Jg;cnt++;Vh!cnt||so<=0)Xi Za nl=sp/so;if(nl<=Ky*(1+Wc))Xi Ky=nl;A=C;}Z8>part=smithWithin(A)Ue v:part){out.Kr;rem[v]=0;Kx--;}Vh Kx>0)Zb v:smithWithin(rem))out.Kr;Zd out;}Yd jointSeeds(Zg<pair<string,Z8>>>&Qz,X9,Lk){Zg<ll>extra(N*N),initial(N);Yo++u)Ww){ll inversion=Xk 0LL,Jg*Ba[u]-O[u]*Ua);extra[u*N+v]=inversion;initial[v]+=inversion;}Vk prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zi Za Z1:prices Y8 Zv>Z0)Xi Z4 loss=initial;Z4 Xn=Xx X1,W3 wEdge(X1,v)/L4-Z1*Za(loss[v])/B+0.04*Qd/N;};Z4 picked=Xx u){Ww)loss[v]-=extra[u*N+v];};Z4 Wd=L3(Xn,picked)Zr X5(Wd))Qz.Zm{"joint",Lp(Wd)});}}J5>assignment(Zh Zg<Za>&w,Zc n,Za sign){Vk INF=Z9;Zg<Za>u(n+1,0),v(n+1,0),minv(n+1);Z8>p(n+1,0),way(n+1,0);Vz used(n+1)Ue i=1;i<=n;i++){p[0]=i;Zc j0=0;fill(minv.Ym,minv.Qk,INF);fill(used.Ym,used.Qk,0);do{used[j0]=1;Zc i0=p[j0],j1=Tn Vn=INF;Vk*Qp=&w[Zx)(i0-1)*n]Ue j=1;j<=n;j++Lo!used[j]Wv Jh=sign*Qp[j-1]-u[i0]-v[j]Zr Jh<Tq){Tq=Jh;way[j]=j0;Vh Tq<Vn){Vn=Tq;j1=j;}}Yy<=n;j++Lo used[j]){u[p[j]]+=Vn;v[j]-=Vn Lq Tq-=Vn;j0=j1;}Y5 p[j0]!=0);do{Zc j1=way[j0];p[j0]=p[j1];j0=j1;}Y5 j0);}Zd p;}J5>cycleCoverPath(Za&Qq Yb n=N+1;Vk FORBID=-1e7;Zg<Za>w(Zx)n*n,FORBID)Kv)Uc<N;b++Y8!Bf(W1)Zf w[Zx)a*n+b]=wEdge(W1;}Ya v++Y8 V3==0)w[Zx)N*n+v]=0;if(Vv==Hy)w[Zx)v*n+N]=0;}Z4 p=assignment(w,n,-1);Z8>
nxt(n)Ue j=1;j<=n;j++)nxt[p[j]-1]=j-1;Qq=0;Xa<n;a++)Qq+=Tx[a]];Z8>cyc(n,-1);Z4 label=[&](){fill(cyc.Ym,cyc.Qk,-1)Xc c T3 s=0;s<n;s++Lo cyc[s]<0 Yb x=s;Y5 cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;}Zd c;}Xc ncyc=label();Y5 ncyc>1 Wv Z5=-Z9;Zc ba=-1,bb=-1;Xa<n;a++Wv wa=Tx[a]]Ue b=a+1;b<n;b++Lo cyc[a]!=cyc[b]Wv g=Tx[b]]+w[Zx)b*n+nxt[a]]-wa-w[Zx)b*n+nxt[b]]Zr g>Z5){Z5=g;ba=a;bb=b;}}}Qh(nxt[ba],nxt[bb]);ncyc=label();}Z8>path;Zb x=nxt[N];x!=N;x=nxt[x])path.Zm x);Zd path;}Ys Zo{Z8>p,Qo;Zg<ll>PO,PP;ll Xb=0,Gi=0,Ei=Tn G=0,E=0,invQG=Uh;Yu Hz{G=(Hq;invQG=(Bc+G>=Uh)?(Uh/(Bc+G)):2.0;}Yu Wt Qs&perm){p=perm;Qo.Wx,0);PO.Wx+1,0);PP.Wx+1,0);W6(0,Hy);Xb=Uv;fullGEi(p,Gi,Ei);Hz;}Yu W6(Zc a,Zc c){Y0=a;k<=c;k++){Qo[Hi]=k;PO[W0=PO[k]+O[Hi];PP[W0=PP[k]+Ba[Hi];}}Za F()J7 Tm)-(Za)Xb*Xy-0.002*E Wm at(Zc k)J7(k<0||k>=N)?-1:Hi;}};Ys V8{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z6 Yu deltaBlock(Yw,V8&m Xh=V2;Zc pa=Uf(a-1),x1=Z2[a],xb=Z2[b-1],y1=Z2[b],yc=Z2[c],nc=Uf(c+1);Zj o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Kc+(n2&M)+(n3&M))-Jd o1&M)+(o2&M)+(o3&M))Hr)Lw);ll OA=Un,PA=Uu,OB=Yn[c+1]T1[b],PB=Yx[c+1]-Yx[b];Kh=OB*PA-OA*PB;}Wi precedenceBlock(H9-b+1;if(lenA<=lenB){Wl)Zb y:Bb[Xu]Yb q=Yj[y]Zr q>=b&&q<=c)Yc}}Y6{Y0=b;k<=c;k++)Zb x:Qf[Xu]Yb q=Yj[x]Zr q>=a&&q<b)Yc}}Yr}Wi feasibleBlock(H9-b+1;Wl)if(k+lenB>hi[Xu])Yc Y0=b;k<=c;k++Lo k-lenA<lo[Xu])Yc Zd Y2,m);}Z6 Yu applyBlock(Yh Yb*p=Jt+V6,x=Tw<y){Qn(t,p,Y9*x)Qt,T5;Qn(p+y,t,Y9*x)Lq{Qn(t,T5 Qt+y,p,Y9*x);Qn(p,t,Y9*y);}T6}Z6 Yu deltaSwap(Yw,V8&m Ho;Zc Jx],a=Uf(p1-1),b=Z2[p1+1],c=Z2[p2-1],d=Uf(p2+1);Zj o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Kc+(n2&M)+(n3&M)+(n4&M))-Jd o1&M)+(o2&M)+(o3&M)+(o4&M))Hr+(n4 Vu)Lw+(o4 Vu);ll OM=Yn[p2]T1[p1+1],PM=Yx[p2]-Yx[p1+1];Kh=(O[y]-O[x])*PM+O[y]*Ba[x]+OM*Ba[x]-O[x]*Ba[y]-OM*Ba[y];}Wi Kz(J6 Ho,Jx]Ue z:Bb[x]Yb q=Yj[z]Zr q>p1&&q<=p2)Yc}Zb z:Qf[y]Yb q=Yj[z]Zr q>=p1&&q<p2)Yc}Yr}Wi L5(J6 Ho,Jx]Zr hi[x]<p2||lo[y]>p1)Yc Zd Kz(W2;}Z6 Yu applySwap(Yh){Qh(Z2[V6],Z2[V2]);T6}Z6 Zc pickDist(X9 Y8 N<=1)Zd 1;Zu r=Vb;Zj hi32=Kq(r Wu,lo32=Kq r;Zc lim=(lo32<3435973837u)?Y1 Hy,12):(Hy);Zd 1+Wj(((Zu)hi32*Kq lim)Wu;}Ze Zg<Z8>>X7;J5>PREF,Jz;Vf res Z3,L6 Z3,Xf Ll,Q0,bPrice,L7;Vj Wp;Vf tax Ll,toll;Ze ll prof Ll;Vj lowP Z3,highP Z3;Yd slotPrices(){Yg Yb l=0,n=0;ll a Z3;V7(u!=v Y8 isAnc(J9||Vv<=J8)++l;Vl!isAnc(v,u)&&V3<Qi)a[n++]=Jg*Ba[u]-O[u]*Ua;}sort(a,a+n);ll*p=prof[u];p[l]=0;Yk<n;++k)p[l+W0=p[l+k]+a[k]Xc x=lowP[u]=Xk l,J8),y=highP[u]=Y1 l+n,Qi);ll base=*min_element(p+x,p+y+1);Y0=x;k<=y;k++)Hi-=base;}Ye Ya v Hw l=Xk lowP[u],lowP[v]-1),r=Y1 highP[u],highP[v]-1)Zr l>r){Tp=1e5;Zf}Z4 f=Xx k){Zd prof[u][k]+prof[v][W0;};Y5 l<r Yb m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Y6 r=m;}Tp=Xy*f(l);}}Yd K0(Za t){Q0=.72;bPrice=.55;L7=.48;Wp=4;Yo++u)Ww)Xf[Wb=Bf(J9?sv(J9*t-Ks(J9-toll*Tp:-1e9;Zb L8=0;L8<Wp;++L8){W4 Wv Z5=-1e6,Xv=Z5;Yy<N;++j Wv q=L8%2?Xf[j][i]-res[j]:Xf[Ul-L6[j]Zr q>Z5)Xv=Z5,Z5=q;Vl q>Xv)Xv=q;Vh Xv<-10)Xv=Z5<-10?0:Z5;Za&x=L8%2?L6[i]:res[i];x=.55*x+.45*(bPrice*Xv+(1-bPrice)*Z5);}}}Yd alternatives(Yw){Vf kernel Ll;Za T=(Jk+38*Yf)*.12,l Z3,r Z3,sum Z3;X4){r[i]=1;H0 Wv x=(Xf[Ul-res[i]-L6[j])/T;kernel[Ul=x<-24?0:exp(Y1 x,16.));}}Zb L8=0;L8<14;L8++){Up(sum,N,.003);X4 Wv z=.003;H0)z+=kernel[Ul*r[j];l[i]=1/z;H0)sum[j]+=l[i]*kernel[Ul;}H0)r[j]=1/sum[j];}X4){res[i]-=.72*T*log(l Kt;L6[i]-=.72*T*log(r Kt;}}Yd Uy{X7.Wx,{});Xa<N;++a H4&Qp=X7[a];Uc<N;++b)if(Bf(W1)Qp.Zm b)Xc Yv
=Y1 24,Zc(Qp Yl));partial_sort(Qp.Ym,Qp.Ym+Yv,Qp.Qk,Xx x,Zc y){Zd Xf[a][x]-Q0*L6[x]>Xf[a][y]-Q0*L6[y];});Qp.U2(Yv);}PREF.assign(Zx)N*24,0);Jz.Wx,0);Xa<N;++a){Jz[a]=Wj X7[a]Yl;copy(X7[a].Ym,X7[a].Qk,PREF.Ym+Zx)a*24);}}Ys LinkHistory{Zc Yt Z3[16];Zq char pool Z3[16][16],options Z3[16];Yu indexRows(){X4)Yy<Yv;j Hw n=0;Yk<Yv;k++Lo Yt[i][k]>=0&&Yt[i][k]!=Yt[Ul)pool[Ul[n++]=k;options[Ul=n;}}Zc alternative(Zc i,Zc j,Zq seed Yb n=options[Ul;Zd n?pool[Ul[(seed*n)>>8]:j Wm Yv=0,slot=0;Yu save(Yw){W4)Yt[Ur]][slot]=Uf(T2);slot=(slot+1)&15;Yv=Y1 Yv+1,16);indexRows();}};Ze LinkHistory Y4;Vj V0 Z3,Ui Z3;Vj trust Z3,active Z3,na;Vj rare,activeP;Vf conf,Q1;Yd updateCoalitions(Yw,X9 Y8 N<4)Zd;Vf ev Z3,tmp Z3;Z7+1<N;++i Yb a=Ur],b=Ur+1];ev[i]=sv(W1*Yf Ut(W1 Xc freq=0;Yy<Ql;j++)freq+=Y4.Yt[a][j]==b;trust[a]=freq;ev[i]+=conf*(Jk+40*Yf)*freq/16.;tmp[i]=ev[i];}na=0;trust[Z2.He]=0;H0)if(trust[j]<rare)active[na++]=j;Zc qidx=((Hy)*58)/100;J0(tmp,tmp+qidx,tmp+(Hy))Vp thr=tmp[qidx]Xc Xz=0;W4 Y8 T2==N||ev[i]<thr||i-Xz+1>=16||!Zt(16)){Y0=Xz;k<=i;++k){V0[Xu]=i-k+1;Ui[Xu]=k-Xz+1;}Xz=T2;}}}Vj BADA Z3,Wq=0;Vf BESTV Z3;Yd refreshBad(Yw){Ze pair<Za,Zc>We Z3;Zc n=0;Yk+1<Hj Yb a=Xu,b=Z2[W0 Vp v=sv(W1*Yf Ut(W1;We[n++]={v-Xk v,BESTV[a])-L7*L6[b],a};}Wq=Xk 1,Y1 n,N/10));J0(We,We+Wq-1,We+n);Z7<Wq;++i)BADA[i]=We[i].Xv;}Ja propose(Yw,X9,V8&m,Zq Zs=0){Zu r0=Vb;Zj b0=Kq(r0 Wu,b1=Kq r0;if(N>=5&&b0<(Zs?3650722201u:2018634629u)Yb x=Wj(((Zu)b1*Kq N)Wu,y;{V9 xb=Yj[BADA[((b1 Hx)*Kq Wq)Hx]],msk=-Wj((Wq!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}V9 px=Z2[x];Zh Zj cs=Y1 Zs?Zs:24u,Kq Jz[px]);Zu r1=Vb Xc prefDir=0;if(Zs&&Ql>=4&&(r1 Wu<1073741824u Yb v=Y4.Yt[px][Zt(Ql)H6 y=Vy;}Vl!cs||Kq(r1 Wu<687194767u)y=Wj(((Zu)Kq r1*Kq N)Wu;Y6{Zj k1=1u+Kq(((Zu)Kq r1*cs)Wu Xc entry=PREF[Zx)px*24+Zt(Wj k1)];y=Yj[entry&0xFFFF];prefDir=entry Hx;Vh Kj Zu r2=Vb Xc glim=(Zs||Kq(r2 Wu<2576980378u)?Y1 6,N):N;Zc Jl=1+Wj(((Zu)Kq r2*Kq glim)Wu;Zh Yq lt=x<y;Yq sd=(r2&1ULL)!=0;if(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zr Zs&&((r2>>42)&7ULL)<3ULL Yb clen=sd?V0[Z2[y]]:Ui[px];Jl=clen Wm a1=sd?x+1:Xk 0,x-Jl+1),b1p=sd?y:x+1,c1=sd?Y1 Hy,y+Jl-1):y-1;Zc b2=sd?Y1 x,y+Jl):Xk y+1,x-Jl+1);Xw=0;V6=lt?a1:y;Jf=lt?b1p:b2;V2=lt?c1:x;Wn;Yr}if(N>=3&&b1<1073741824u Yb p1=Zt(N),d=1+pickDist(Vc),p2=p1+d;if(p2>=N)Yc Xw=1;V6=p1;V2=p2;Jf=-1;deltaSwap(W2;Yr}Zj rl=Kq(Vb Wu Xc Wo=1+(rl>=2362232013u)+(rl>=3435973837u)Zr rl>=3951369912u)Wo=4+Zt(5)Xc d=pickDist(Vc),i=Zt(N);Zh Yq fw=(Vb&1ULL)!=0;Xw=0;V6=fw?i:i-d;Jf=fw?i+Wo:i;V2=fw?i+Wo+d-1:i+Wo-1;if(V6<0||Jf<=V6||V2<Jf||V2>=N)Yc Wn;Yr}Wi four(Yw,X9,V8&m,Zc Yz,Zc bias){Zu r=Vb Xc x=Zt(N),y Zr(r&7)<2&&Wq)x=Yj[BADA[Zt(Wq)]]Xc u=Z2[x]Zr(r&24)&&Jz[u])y=Yj[PREF[24*u+Zt(1+Zt(Y1 12,Jz[u])))]Vq];Vl(r&32)&&Ql>=4 Yb Qu[Zt(Ql)H6 y=Vy Lq y=Zt(N)Zr Kj Zc a=Y1 x+1,y),c=Xk x+1,y)Xc p=1+Zt(Yz),q=1+Zt(Yz)Zr(r&192)Li)p=V0[Z2[y]],q=Ui[u]Zr((r>>12)&15)<(Zq)bias)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q Lq b=a+p,d=c+q;if(a<0||b>=c||d>N)Yc Xw=2;Tt=b;V2=d-1;m.j=c;Z4 cross=Lv Yb x=Uf(i-1),y=Uf(j-1),v=Uf(i),w=Uf(j);Zj l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);T9 l&Vg+(h&Vg);Hs+(h Vu);};cross(a,c);cross(b,d);Kh=(Yn[d]T1[b])*(Yx[c]-Yx[a])-(Yx[d]-Yx[b])*(Yn[c]T1[a]);Yr}Wi fourPrec(Zh Jy;Wl)Vm[Xu]Lo Vy>=b&&Vy<d)Yc Y0=c;k<d;k++)Zb v:Qf[Xu]Lo Vy>=b&&Vy<c)Yc Yr}Wi fourFeas(Zh Jy;Wl)if(k+d-b>hi[Xu])Yc Y0=c;k<d;k++Lo k+a-c<lo[Xu])Lm step=d-c-(b-a)Zr step)Y0=b;k<c;k++Lo k+step<lo[Xu]||k+step>hi[Xu])Yc Zd fourPrec(W2;}Yd fourApply(Jy;Zc temp
Z3;Z4 p=Jt;copy(p+a,p+b,temp);copy(p+c,p+d,Hn)Qt+a+(d-c),p+b,(c-b)*Y9);copy(temp,Hn,p+d-(b-a));copy(Hn,Hn+(d-c),p+a);s.W6(a,d-1);}Wi Q2(J6){Zd Xw==2?fourFeas(W2:Xw==0?feasibleBlock(W2:L5(W2;}Z6 Yu applyMove(Yh Y8 Xw==2)fourApply(W2;Vl Xw==0)applyBlock(W2;Y6 applySwap(W2;s.W5;}Lj deltaF(J6,Zc phase,Za Z1=Uh Y8 phase==0)Zd-(Za)Kh*Xy;Vk v=dlogqFast(s.G,Yf,(Za)Jc*0.001)-Z1*(Za)Kh*Xy-(Za)Je*2e-6;Zd(H5+Kh>B&&Kh>0)?-Z9:v;}Vf estimateT0(Yw,X9,Zc phase Wv sum=0;Zc cnt T3 it=0;it<4000&&cnt<600;it++){Hp,phase)Zr d<0&&isfinite(d)){sum+=-d;cnt++;}}Zd cnt?(sum/cnt)/0.9:1e-6;}Ze Zo K1;Vf U3=-Z9;Ja Q3;Yd Yp(Yw Y8 Q3)Zd;if(H5>B)Zd;Za f=s.F(Hv f>U3){U3=f;K1=s;}}Yd budgetPhase(Zk,X9,Lk){Zo cheapest=s;Za T0=estimateT0(s,Vc,0),T=T0,Uw=Uh/T,Xz=Zv Zi long it=0;H5>B;it++Y8(it&255)Li Wv t=Zv Lx/Xk 1e-9,Z0-Xz);T=T0*pow(1e-4,Vd);Uw=Uh/T;}Hp,0)Zr d<0&&Qd>=fastAccept(d*Uw)Tr!Q2(W2)Zf Vr Zr H5<cheapest.Xb)cheapest=s;}s=Lp(cheapest);}Ys Zn{Ze V1 X8=1000000;Yq U4=Zp Zc Va=0,Y7 Z3={},D Z3,U5 Z3;alignas(32)X6 LOK[528],HIK[528],Xf[528];Yu adjust(Yw){Yk<Hj Yb&w=U5[Xu];w=V5 w+(D[k]?2:-1),4,20);}Wt s);Yk<Hj)Y7[W0=Y7[k]+D[k];Va=Y7[N];}Vj Xd(Zc v,Zc k){Zd Xk{0,V3-k,k-Vv});}Yu refresh(Yw,Zc k Yb v=Xu;LOK[k]=V3-k;HIK[k]=k-Vv;Xf[k]=U5[v];D[k]=Xf[k]*Xd(v,k);}Yu Wt Yw){Yk<Hj)Lr,k)Wm Vx(Zh V8&m)J7 Va?Y7[To]-Y7[V6]:0;}Hf Reject>Yq run(Zc Q4,Zc to,Zc sh,Zc&Xo,Reject&U6)Zh{Zb j0=Q4;j0<=to;j0+=16 Yb mx=0,sum=0;if(j0+15<=to){Zb j=j0;j<j0+16;La,HIK[j]+sh))Ty[j];}}Y6{Zb j=j0;j<=to;La,HIK[j]+sh))Ty[j];}Vh mx>8)Yc Xo+=sum;if(U6(Xo))Yc}Yr}Hf Reject>Zc Vn(J6,Zc L9,Reject U6)Zh{if(U4)Zd 0;V9 a=V6,b=Jf,c=V2;if(Xw==2 Yb j=m.j,d=c+1,z=-L9 Zr!run(a,b-1,d-b,z,U6)||!run(j,c,a-j,z,U6)||!run(b,j-1,d-j-b+a,z,U6))Zd X8;Zd z;Vh Xw Yb V4[c],u=Xd(x,c),v=Xd(y,a)Zr Xk J9>8)Zd X8;Zd Xf[a]*u+Xf[c]*v-D[a]-D[c]Wm Xo=-L9;if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)Zd X8 Zr!run(a,b-1,c-b+1,Xo,U6)||!run(b,c,a-b,Xo,U6))Zd X8;Zd Xo;}Yu Ta(J6,Zc Xo Y8 U4)Zd;V9 was=Va;Va+=Xo;V9 a=V6,c=V2;if(Xw==1){Lr,a);Lr,c)Lq Y0=a;k<=c;++k)Lr,k)Zr Va){Y0=was?a:0;k<=(was?c:Hy);++k)Y7[W0=Y7[k]+D[k]Zr was&&Xo)Y0=c+2;k<=N;k++)Y7[k]+=Xo;}}};Vf rent;Ze Vk blend=0.253,alive=1.29,valuePrice=1.16;Ze Vk drop=2.4;Yd rerank(Yw,Zc u Yb i=Ki,Yv=Tn r=1./(Uo)Vp We[24],Vi=0.002+100.0*Yf;Zc*Qp=PREF.data()+24*u;Zb v:X7[u]Yb j=Vy,p=Uf(j-1)Vp join=sv(J9*Yf Ut(J9,lost=sv(p,v)*Yf Ut(p,v)Xc dv=Wy(v,i+(i<j)),du=Wy(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yn[j]T1[T2],pm=Yx[j]-Yx[T2];dCv=Jg*pm-Ua*om;dCu=om*Ba[u]-pm*O[u]Lq{ll om1=Yn[T2]T1[j+1],pm1=Yx[T2]-Yx[j+1],om2=Yn[i]T1[j],pm2=Yx[i]-Yx[j];dCv=om1*Ua-pm1*Jg;dCu=O[u]*pm2-Ba[u]*om2;}Za penV=Vi*Y1 0.5,0.06*dv)+V5 0.65*Za(dCv)*Xy,-0.5*Vi,2.0*Vi)Vp penU=Vi*Y1 0.5,0.06*du)+V5 0.65*Za(dCu)*Xy,-0.5*Vi,2.0*Vi)Xc entry=((penV<=penU?2:1)<<16)|v;Za forgone=p<0?0:lost-res[p]Vp Xn=join-rent*Tp-L7*forgone-(1-L7)*L6[v]*Q0-Y1 penV,penU)-Vi*(0.25*abs(i-j)/N)Zr p>=0)Xn-=Q1*Vi*(trust[p]/16.0)Zr v==X7[u].X0())Xn+=.35*Vi;Za z=join*r,reg=z-(L6[v]+res[u])*r,di=abs(T2-j),fee=r*Tp Vp pu=dCu*(r*Xy),pv=dCv*(r*Xy)Vp Ld=V5 Y1 pu+.1*du,pv+.1*dv),-1.,3.)Vp Hu=.29*Y1 8.,.2*Y1 du,dv))-.74*Y1 1.,.2*du)-.54*Y1 1.,.2*dv)Vp Le=1.9*z+3.02*reg-1.16*Xk 0.,reg)-1.18*forgone*r-1.37*Y1 1.,fee);Le+=Hu-.4*Y1 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X7[u].X0());Le-=alive*(p>=0?trust[p]/16.:0.);Le-=valuePrice*(.39*V5 pu,-1.,3.)+.25*V5 pv,-1.,3.)-.24*V5 Y1 pu,pv),-1.,2.)+.71*Ld+.51*V5 Ld,0.,2.));Xn=(1.-blend)*Xn*(r*4.9)+blend*Le-drop*(T2==j)Xc k=Yv++;Y5 k&&We[k-1]<Xn){We[k]=We
[k-1];Qp[k]=Qp[k-1];--k;}We[k]=Xn;Qp[k]=entry;}}Vf initialExtraPrice(Yw Wv sum=Bd;Ww)sum+=abs(Za(Jg)*Yx[N]-Za(Ua)*Yn[N])*Xy;Zd V5 0.003*N/(sum+0.1),0.45,4.0);}Vj tableQ Z3[32],slotsQ[25][32];Ze Zj Zl Ll;Yd fillQ(Zc u,Zq sh Yb cs=Y1 sh,(Zq)Jz[u]);Z7<32;++i Yb h=slotsQ[cs][i];Lu[i]=cs?PREF[u*24+h]:u;}}Yd initQ(Zq sh){Z7<=N;i++)Zl[i][N]=Zl[N][i]=0;Y0=1;k<=24;++k Wv prob=0,g=0;Zc j T3 i=1;i<=k;++i)g+=Uh/i;Z7<k;++i){prob+=g/k;g-=Uh/(T2);Y5 j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Yo++u){fillQ(u,sh);Ww)Zl[Wb=(sr(J9&Vg+((sr(J9 Vu<<19);}}Vj oldP=2,GAP=6,coalP=3;Wi quick(Yw,X9,V8&m){Zu r=Vb Xc u=Jd Zu(Zj(r))*N)Wu Zr Zc(r>>Kd(r Hx Vq)*na)Hx];Vl(r&3)Li&&Wq)u=BADA[((r Hx Vq)*Wq)Hx]Xc id=0,x=Ki,e=Lu[(r>>35)&31]Xc v=e Vq;if(Jd r>>47)&7)<oldP&&Ql>=4){id=((r>>56)*Ql)>>8;Qu[id]Zr v<0||Uf(x+1)==v){id=Y4.alternative(u,id,(r>>4)&255);Qu[id H6}e=v Wm y=Vy Zr Kj Yq X2=x<y;Yq X3=((e Hx)&&((r>>40)&3))?Yq(e Vu:Yq(r>>42&1)Xc Jl=1+Jd(r>>50 Vq)*GAP)>>14)Zr Jd r>>43)&7)<coalP)Jl=X3?V0[v]:Ui[u];{if(X3?(x+Zc(X2)<V3-8||x+Zc(X2)>Vv+8):(y-Zc(X2)<J8-8||y-Zc(X2)>Qi+8))Yc Vh!(e Hx)&&oldP>Zc(r>>47&7)&&Ql>=4 Yb ref=id;Jl=1;if(X3){Y5 y+Jl<N&&Y4.Yt[Z2[y+Jl-1]][ref]==Z2[y+Jl])++Jl Lq{Y5 x>=Jl&&Y4.Yt[Z2[x-Jl]][ref]==Z2[x+1-Jl])++Jl;}}Zc z=X3?y+Jl:x+1-Jl;Zc a=V6=X2?Y1 x+1,Xk 0,z)):y;Zc b=Jf=X2?(X3?y:x+1):Y1 x,Xk y+1,z))Xc c=X2?Xk y,Y1 N,z)):x+1;V2=c-1;Zc i=a?Z2[a-1]:N,j=Z2[b-1],k=Z2[c-1],A=Z2[a],D=Z2[b],C=c==N?N:Z2[c];Zj g=Zl[i][D]+Zl[j][C]+Zl[k][A],h=Zl[i][A]+Zl[j][D]+Zl[k][C];Jc=Zc(g&Xl-Zc(h&Xl;Je=Zc(g Ji-Zc(h Ji;Kh=(Yn[c]T1[b])*(Uu)-(Yx[c]-Yx[b])*(Un);Yr}Vj crossed Z3[6],xc Z3,scan;Vf term,Jm;Ze X6 Lf Ll;Z6 Zc crossVal(Yw,Zc a,Zc c Jb=Z2[a-1],v=Z2[c-1],V4[c];Zd Lf[u][y]+Lf[v][x]-Lf[u][x]-Lf[v][y];}Yd pairCuts(Yw,Zc u Yb a=Ki+1,n=0,k[6]Zr a<N)Zb z=0;z<Jz[u];z Hw b=Yj[PREF[24*u+z]Vq]Xc d=abs(b-a)Zr!b||d<2 Xt v=Z2[b-1],V4[b]Xc A=Wy(x,b)+Wy(y,a)Xc B=Wy(u,b-1)+Wy(v,a-1)Xc g=crossVal(s,W1-Zc(term*28000*(Za(d)/N+.16*Y1 9,Y1 A,B)))Hv n>=6&&g<=k[5]Xt t=Y1 n,5);Y5 t&&k[t-1]<g)k[t]=k[t-1],Hk[t]=Hk[t-1],--t;k[t]=g;Hk[t]=y;n=Y1 6,n+1);}xc[u]=n;}Wi braid(H7,Zc Yz,Zc bias Jb=Uz(N),x=Ki+1 Zr!xc[u]||x>=N)Lm y=Yj[Hk[Uz(1+Uz(xc[u]))]]Zr x>y)Qh(x,y)Zr!x||x+1>=y)Lm a=0,b=0,c=0,d=Tn Z5=-1e99;Yy<scan;j++){Zu w=Ka Xc i=1+Jd(w Wu*Yz)Wu Xc k=(w&15)<(Zq)bias?i:1+Jd(w>>8 Vq)*Yz)Hx)Xc A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zr!A||A<0||B>=C||D>=N Xt f=w&16?crossVal(s,A,C):crossVal(s,B,D);ll Xb=(Yn[D]T1[B])*(Yx[C]-Yx[A])-(Yx[D]-Yx[B])*(Yn[C]T1[A])Vp q=f-Xb*Jm;if(q>Z5)Z5=q,a=A,b=B,c=C,d=D,Kh=Xb;Vh!a)Yc Xw=2;Tt=b;V2=d-1;m.j=c;Z4 add=Lv Yb x=Ur-1],y=Z2[j-1],v=Ur],w=Z2[j];Zj l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);T9 l&Vg+(h&Vg);Hs+(h Vu);};add(a,c);add(b,d);Yr}Vf coins[4096];Vj multiK,nShift;Wi fan(H7,Za Uw,Za Z1,Za slack,Za&Wf){Zu a=Ka,b=Ka Xc u=Jd Zu(Zj(a))*N)Wu Zr Zc(a>>Kd(a Hx Vq)*na)Hx];Vl!(a&3)&&Wq)u=BADA[((a Hx Vq)*Wq)Hx]Xc i=Ki+1,e=Lu[a>>35&31],v=e Vq;if(Zc(a>>46&7)<oldP&&Ql>=4){Qu[(a>>56)*Ql>>8 H6 e=v Wm j=Vy Zr i==j||i-1==j)Yc Yq X3=e Hx&&(a>>40&3)?Yq(e Vu:Yq(a>>42&1)Zr X3?Wy(v,i-(i>j))>8:Wy(u,j-(i<=j))>8)Lm x=i==N?N:Ur],y=!j?N:Z2[j-1];ll q=Yn[j]T1[i],p=Yx[j]-Yx[i]Vp P=Xy*Z1*p,Q=Xy*Z1*q;Zc Jl=Zc(a>>43&7)<coalP?(X3?V0[v]:Ui[u]):1+Jd(a>>50)*nShift)>>14)Xc mn=i<j?(X3?j+1:0):j+1,mx=i<j?(X3?N:i-1):i-1;if(mn>mx)Lm k=X3?Y1 mx,j+Jl):Xk mn,i-Jl);Zj l=Zl[Wb,h=Zl[u][x]+Zl[y][v];Vk Vi=Yf*Jk;Za th=1/Uw,Z5=0;Zc kept=-1;Zb t=0;t<multiK;t Hw w=k+(X3?t:-t)Zr w>mx||w<mn)w=X3?mn+t-1:mx-t+1;if(w<mn||w>mx)Xi Zc o=w?Z2[w-1]
:N,d=w<N?Z2[w]:N;Zj ge=l+Zl[y][d]+Zl[o][x],L9=h+Zl[o][d]Xc dg=Zc(ge&Xl-Zc(L9&Xl,dr=Zc(ge Ji-Zc(L9 Ji Vp Jn=coins[b&4095]*th;Za z=slack+dg*Vi-dr*2e-6-(Yn[w]T1 Kt*P+(Yx[w]-Yx Kt*Q+Jn;if(z>Z5){Z5=z;Wf=Jn;kept=w;Jc=dg;Je=dr;Xi}b>>=12;Vh kept<0)Yc k=kept;V6=Y1{i,j,k});V2=Xk{i,j,k})-1;Jf=i+j+k-V6-V2-1;Kh=(Yn[k]T1 Kt*p-(Yx[k]-Yx Kt*q;Yr}Vj maxBlock,extendC;Ja lift(Yh,Zn&w,Za Jn,Um,RNG&r Xh=To;Yq Xg=b-a<c-b;if(Y1 b-a,c-b)>4||c-a<3)Yc Zu keep[8]={};Z4&Qp=Xg?L1:Lz;Z4 add=Xx v H4*p=&Qp[Lb*v]Ue z=0;z<Lb;z++)keep[z]|=p[z];}Xc l=Xg?b:a,h=Xg?c:b;Y0=Xg?a:b;k<(Xg?b:c);k++)add(Xu)Xc p Z3,t Z3,n=0,f=0;Yq spread=extendC&&Uz(16)<extendC;Zc Q5=-1;Zb d=0;d<h-l;d Hw k=Xg?l+d:h-d-1,x=Xu;Yq force=keep[x>>6]>>(x&63)&1 Zr!force&&spread&&k==Q5){force=Kg add(x);Vh force Y8 n>=maxBlock)Yc t[n++]=x;if(spread&&((Xg?V0[x]:Ui[x])>1))Q5=k+(Xg?1:-1)Lq p[a+f++]=x;Vh!n||!f)Yc if(Xg){copy(Ls+a,Ls+b,p+a+f);copy(t,t+n,p+c-n)Lq{Tb(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);copy(Ls+b,Ls+c,p+a+n)Wm dg=0,de=0,Vn=-w.Vx(m),u=Uf(a-1),v=u;ll po=Yn[a],dc T3 i=a;i<=c;i Hw x=i==c?Uf(c):p[i],y=Uf(i);Zj j=sr(u,x),k=sr(v,y);dg+=Zc(j&Vg-Zc(k&Vg;de+=Zc(j Vu-Zc(k Vu;u=x;v=y;if(i==c)Xi Zc d=Wy(x,i)Zr d>8)Yc Vn+=d*w.U5[x];dc+=(po-Yn[Yj[x]])*Ba[x];po+=O[x];Vh H5+dc>B||dg*Jk*Yf-de*2e-6-Z1*dc*Xy+Jn<=Zw*Vn)Yc copy(p+a,p+c,Ls+a);s.W6(a,c-1);H5+=dc;s.Gi+=dg;s.Ei+=de;s.Hz;w.Ta(s,m,Vn);Yr}Vf shock[65536],therm,baseNoise;Vj lenG,keepG;Ja heatBath(H7,Za Uw,Um,Za&Wf Yb a=(Wq&&Uz(4)Li)?(Yj[T4]+1)%N:Uz(N)Xc Wo=Y1 N-a,Uz(16)<keepG?V0[Z2[a]]:1+Uz(lenG))Xc b=a+Wo,V4[b-1],lo0=0,hi0=N-Wo;Zb i=a;i<b;i++Jb=Ur];lo0=Xk lo0,J8-i+a);hi0=Y1 hi0,Qi-i+a)Ue v:Qf[u]Lo Vy<a)lo0=Xk lo0,Vy+1);Vm[u]Lo Vy>=b)hi0=Y1 hi0,Vy-Wo);Vh lo0>hi0)Lm l=Uf(a-1),h=Uf(b);Z4 Xn=Lv){Zj z=sr(i,j);Zd Zc(z&Vg*Yf*Jk-Zc(z Vu*2.e-6;}Vp Q0=Z1*Xy*(Uu),beta0=Z1*Xy*(Un)Vp c0=Xn(l,x)+Xn(y,h)-Xn(l,h)-Q0*Yn[a]+beta0*Yx[a];Zq Vt=Ka Vq;Za T=therm/Uw,ss=0;Zc Qo=-1;Za Z5=c0+T*baseNoise*shock[Ka Vq]-Y1 2.e-3,Zw*8);Y0=lo0;k<=hi0+Wo;k++Y8(k>=a&&k<=b)||(k<a?k:k-Wo)<lo0||(k<a?k:k-Wo)>hi0 Xt i=Uf(k-1),j=Uf(k)Vp z=Xn(i,x)+Xn(y,j)-Xn(i,j)-Q0*Yn[k]+beta0*Yx[k]Vp nx=shock[(Vt+k)Vq]*T;if(z+nx>Z5)Z5=z+nx,Qo=k,ss=nx;Vh Qo<0)Yc V6=Y1 a,Qo);V2=Xk b,Qo)-1;Jf=Qo<a?a:b;Wn;Wf=Xk 0.,ss);Yr}Vj invK,invQ Z3[12],nr Z3;Yd Us{Ya v Hw n=Tn Qg[12];Ye{if(Xf[Wb<-1e6 Wk x=Xf[Wb-Q0*res[u]Xc t=Y1 11,n)Zr n==12&&x<=Qg[11])Zf Y5 t&&x>Qg[t-1])Qg[t]=Qg[t-1],Ts[t]=Ts[t-1],t--;Qg[t]=x;Ts[t]=u;n=Y1 12,n+1);}nr[v]=n;}}Vj layers;Vf Tc,Lg,recovery;Vf weightR,limitR,pruneR,Td;Ze array<ll,3>oldKey[24];Vj W7;Vj tick,timeoutR;Vf caution;Vj dead Ll;Vj nextK,stepK;Z6 Yu turn(Ku,Zh V8&m,Zc Xo Y8 w.U4){Vr;Zd Wm*p=Jt+V6,x=Tw<y){Qn(t,p,Y9*x)Qt,T5;Qn(p+y,t,Y9*x)Lq{Qn(t,T5 Qt+y,p,Y9*x);Qn(p,t,Y9*y)Wm was=w.Va;w.Va+=Xo;Zc Xz=was?w.Y7[V6]:0;ll o=Yn[V6],r=Yx[V6];Y0=V6;k<=V2;k Hw v=Xu;Z4&z=data0[v];Vy=k;Yn[W0=o+=z.o;Yx[W0=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Xf[k]=w.U5[v];w.D[k]=b*Xk 0,Xk l,h));w.Y7[W0=Xz+=w.D[k];Vh w.Va Y8!was)fill(w.Y7+1,w.Y7+V6+1,0)Zr!was)fill(w.Y7+V2+2,w.Y7+N+1,Xz);Vl Xo)Y0=V2+2;k<=N;k++)w.Y7[k]+=Xo;}s.W5;}Ja Te;Ja Lh(Ku,Zh V8&m,Za room,Um,Zc Wp Y8 Wp==W7)Te=Zp Zc L9=w.Vx(m);oldKey[Wp]={H5,s.Gi,s.Ei};Z4 no=[]Wj{Yc}Xc v=w.Vn(s,m,L9,no)Zr v==w.X8)Yc turn(s,w,m,v);room-=v*Zw;Zc cuts[3]={V6,V6+To-Jf,To}Xc g=-1;Za low=1e5;Y0:cuts)if(k&&k<N Yb x=Z2[k-1],y=Xu H8 Vp z=(e&Xl*Jk*Yf-.002*((e Ji*Jk)-res[x]-L6[y]Zr z<low)g=k,low=z;Vh g>0 Jb=Z2[g-1],v=Z2[g]Xc limit=Y1 Jz[u],stepK)Xc n
=Y1 invK,nr[v])Vp Z5=Wp?-Lg:0.,remain=Tn bound=Wp?-Lg-limitR*Td:0.;Za ceiling=Wp?pruneR*Td:0.;V8 more,backup;Zc arg1=N,arg2=N;Zh Yq branch=Wp&&!Te;Za Xv=Z5,K2=0.;Zc Jo=limit+n;Zc trials=Jo?nextK:0;Zc z0=0,Wo=1;Zc a0=Z2[g-1],b0=Z2[g];Zj L9=Zl[a0][b0]Ue t=0;t<trials;t+=2 Yb z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;Zc i=g,j=g;if(z<limit)j=Yj[PREF[u*24+z]Vq];Y6 i=Yj[Ts[z-limit]]+1;Zc Jl=Wo Zr++z0==Jo)z0=0,++Wo;if(i==j||i==j+1 Xt a=Y1 i,j),b=Xk i,j)Xc xi=i==g?a0:Ur-1],yi=i==g?b0:i==N?N:Ur],xj=j==g?a0:j?Z2[j-1]:N,yj=j==g?b0:Z2[j];Zj one=Zl[xi][yj],two=L9+(i==g?Zl[xj][yj]:Zl[xi][yi]);ll po=Yn[i],pp=Yx[i],O2=Yn[j]-po,P2=Yx[j]-pp;Zc k0=i>j?Xk a+1,b-Jl):Xk 0,a-Jl),k1=i>j?Y1 b-1,a+Jl):Y1 N,b+Jl)Ue X3=0;X3<2;X3 Hw k=X3?k1:k0;if(k==a||k==b)Zf V8 h;Zc L=h.a=Y1 a,k),D=Xk b,k),C=h.b=a+b+k-L-D;h.c=D-1;if(L==V6&&D-1==V2&&C==cuts[1]Tr!w.U4&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8)Xt xk=k?Z2[k-1]:N,yk=k<N?Xu:N;Zj A=one+Zl[xj][yk]+Zl[xk][yi],Z=two+Zl[xk][yk];h.dGi=Zc(A&Xl-Zc(Z&Xl;h.dEi=Zc(A Ji-Zc(Z Ji;h.dC=(Yn[k]-po)*P2-(Yx[k]-pp)*O2;Za rem=room+h.dGi*Jk*Yf-Km*h.dEi-h.dC*Z1*Xy;Zc d=w.Vx(h)Zr rem+Zw*d<=bound Xt p=w.Vn(s,h,d,Xx z){Zd rem<=Zw*z+bound;}Hv p==w.X8||rem<=Zw*p+bound Wk Ke=room+deltaF(s,h,1,Z1)Vp K3=Ke-Zw*p;if(K3<=bound)Zf array<ll,3>We{H5+h.dC,s.Gi+h.dGi,s.Ei+h.dEi}Xc ix=Wp;Y5 ix<=W7&&oldKey[ix]!=We)ix++Zr ix<=W7 Tr K3>0 Y8!Y2,h))Zf turn(s,w,h,p);Yr}{Z4 weak=Xx x,Zc y Y8 x==N||y==N)Zd 0.;Za q=res[x]+L6[y]H8;Zd q-(e&Xl*Jk*Yf+.002*((e Ji*Jk);}Vp opt=Xk{weak(xi,yj),weak(xj,yk),weak(xk,yi)});K3+=Y1 ceiling,weightR*opt)Zr K3<=H1 Xt x=Z2[L],y=Z2[D-1]Zr tick-dead[x][y]<timeoutR)K3-=caution*Td;if(K3<=H1||!Y2,h)Tr K3>Z5 Y8 branch)backup=more,Xv=Z5,K2=remain;Z5=K3;more=h;remain=Ke;arg1=x;arg2=y;}Vl h.a!=more.a||h.b!=more.b||h.c!=more.c){backup=h;Xv=K3;K2=Ke;}bound=Xk bound,H1-ceiling);}}Vh more.b Y8 Lh(s,w,more,remain,Lt,Wp-1))Yr dead[arg1][arg2]=tick;if(backup.b&&!Te){Te=Kg if(Lh(s,w,backup,K2,Lt,Wp-1))Yr}}}V8 inv;inv.a=V6;inv.c=V2;inv.b=cuts[1];inv.dC=-Kh;inv.dGi=-Jc;inv.dEi=-Je;turn(s,w,inv,-v);Yc}Ys Survival{Zc H2=0,n Z3,X1 Z3;Yu Ta(Yw){++H2 Qe Jb=Xu,v=Uf(k+1)Zr n[u]&&X1[u]==v)n[u]++;Y6 n[u]=1,X1[u]=v;}}Za strength Y3 J7 n[a]&&X1[a]==b?Y1 1.,Za(n[a])/Xk H2,1)):0.;}}U7;Ys Trellis{using U64=Zu;Ze V1 M=3841,H=8192,K=12288,J=4096;Ys Arc{J1 v,Q5;};Ys Front{Zc tail,Yt;Za score;};Ys Set{U64 We;Zc head;ll U8;U64 sig;};Ys Map{Set Wr[M+1]Xc Yv=0;Zc Qp[H]={};X6 Ws[4][J],Yt[4][M+1];Yu Wt){Yv=0;memset(Qp,0,sizeof(Qp));memset(Ws,0,sizeof Ws)Wm slot(U64 x){Zq g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Y5 Qp[g]&&Wr[Qp[g]].We!=x)g=(g+1)&(H-1);Zd g Wm add(U64 x,U64 sig=0 Yb&i=Qp[slot(x)]Zr!i){i=++Yv;Wr[i]={x,-1,0,sig};Uc<4;b++H4&w=Ws[b][(sig>>(b*12))&(J-1)];Yt[b][i]=w;w=i;}}Zd i;}}tables[2];Front line[2][K];Arc choice Z3[K];X6 p[M]Z3;U64 We[512],Qx[M],tag Z3,K4[M]Xc n=0;Zc size=3840;Za Xz=0.283,Yt=Xz;Trellis(){RNG r(93979)Ue z=0;z<512;z++){We[z]=(Ka&~511ull)|z;if(z<505)tag[z]=Ka&~(U64(J-1)<<((z&3)*12));}}Yu save(Yw,Za Vd Y8 Vd<Yt||n>=size||n>=M-1)Zd;copy_n(Jt,N,p[n++]);Yt+=(.985-Xz)/size;}Yu solve(Zk,Za Tf,Zc U9=0,Za Z1=1.){copy_n(Jt,N,p[n])Xc r=n+1-U9;Up(Qx,r,0);Up(K4,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->Wt);x->Wr[x->add(0)].head=0;u[0]={N,-1,0}Vp Wg=Yf*Jk;Za Z5=Wc;Zc end=-1,idx=-1;Za Wf=0;Z4 w=[&]Y3{Zj h=Zl[a][b];Zd(h&Xl*Wg-(h Ji*Km;}Xc by[M]Qe Y8!(k&3)&&Zv>Tf)Xi y->Wt);Yy<r;j Hw v=p[j+U9][k];Qx[j]^=We[v];K4[j]^=tag[v];by[j]=y->add(Qx[j],K4[j])Wm q=0;Zc ref=Xu,Q1=k
?Z2[k-1]:N;Wf+=w(Q1,ref)T1[k]*Ba[ref]*Xy*Z1;Zb h=1;h<=x->Yv;h++){Set&Q4=x->Wr[h]Zr Q4.head<0)Zf Uc<4;b++)Zb t=y->Ws[b][(Q4.sig>>(12*b))&(J-1)];t;t=y->Yt[b][t]){U64 Xo=Q4.We^y->Wr[t].We;Zc z=Xo&511 Zr(z&3)!=b||z>=N||Xo!=We[z]||lo[z]>k||hi[z]<k Wk Ke=-1e30;Zc arg T3 i=Q4.head;i>=0;i=u[i].Yt Wv f=u[i].score+w(u[i].tail,z)Zr f>Ke)Ke=f,arg=i;}Ke-=Q4.U8*Ba[z]*Xy*Z1;Set&to=y->Wr[t];to.U8=Q4.U8+O[z]Zr q>=K)Zf choice[k][q]={(J1)z,(J1)arg};v[q]={z,to.head,Ke};to.head=q;if(t==by[r-1]Yb X1=k+1<N?Z2[W0:N;Za f=Ke-Wf+w(z,X1)-w(ref,X1)Zr f>Z5)Z5=f,end=k,idx=q;}++q;}Vh!q)Xi Qh(J9;Qh(x,y);Vh end<0)Zd;Z4 ans=Z2;Y0=end;k>=0;k--H4 a=choice[k][idx];idx=a.Q5;ans[k]=a.v;Vh X5(ans)&&scoreF(ans)>s.F()+Wc Y8 fullCost(ans)<=B)s.Wt ans),Yi Vl Z1<2.5&&Zv<Tf)solve(s,Tf,U9,Z1==1.?1.5:2.5);}}};Ze Trellis net;Ys Flow{Zu known Z3[8]={};X6 Q5 Z3={},Ld Z3={}Xc periods=Tn turn=1.,nov=1.,response=1.,switched=-1.;Yu observe(Yw,Za Xp Yb dif=0,add=0,dist=0 Qe Jb=Xu,v=k==Hy?N:Z2[W0;Zu&Qp=known[u][v/64],h=Qb(v&63);dif+=v!=Q5[u];add+=!(Qp&h);Qp|=h;dist+=Y1 12,abs(Ld[u]-k));Ld[u]=k;Q5[u]=v;Vh++periods==1)Zd;Za z=dif+.03*N;turn+=.2*(Za(dif)/N-turn);nov+=.2*(add/z-nov)Vp movement=V5 dist/(9.*z)-(1.23-.46*Xp),-.55,.55);response=exp(0.5625*movement)Vp detect=nov;if(switched<0&&Xp<Tc&&Xp>=.18&&detect<0.07){switched=Xp;Tc=Xp;}}}Kw;Ys Pivot{Zc mode=1,extent=12,outer=5;Zc every=2048,bias=5;Za heat=.35,Xz=.28;Ys Option{ll Xb;Za We;Zc cut,K3,risk,Xo;};Ys List{Option a[16]Xc n,edge;Yu put(Option q Yb j=n++;Y5 j&&a[j-1].We<q.We)a[j]=a[j-1],--j;a[j]=q;}};Ys Pick{V8 m;Zc mid=0,Xo=Tn Xn=0,We=0;};Vf jitter(Za amp,Zq seed,Zc u,W3 amp*shock[((seed^Zq(u*509+v))*0x9e3779b9u)Hx];}Yq choose(Yw,Zh Zn&w,Zc h,Um,Za Jn,Za scatter,Zq seed,Pick&ans){List X2[41],Xg[41]Xc sizes[2]={};Vk Wg=Yf*Jk;Zh Yq clean=Bc+s.G>=1.;V9 f=Z2[h-1],t=Z2[h];Zq base=Zl[f][t]Ue X3=0;X3<2;X3 Hw n=X3?N-h:h;Z4 groups=X3?Xg:X2;Zb Q6=0;Q6<=Y1 n-1,extent);Q6 Hw i=X3?h+Q6:h-Q6;Zc u=X3?Ur]:Ur-1]Zr Wy(u,h-1+X3)>8||(!Q6&&mode==2))Zf Z4&q=groups[sizes[X3]];q.n=0;q.edge=u Zr!Q6)q.put({0,0,h,0,0,0});Y6 Zb Wo=1;Wo<=Y1 n-Q6,outer);Wo Hw c=X3?i+Wo:i-Wo;V8 m;V6=X3?h:c;Jf=i;V2=(X3?c:h)-1 Zr!Y2,m))Xi Zc Xo=w.Vn(s,m,w.Vx(m),[]Wj{Yc}Hv Xo==w.X8 Xt p=c?Z2[c-1]:N,d=c<N?Z2[c]:N;Zq L9=Zl[p][d]+Zl[Ur-1]][Ur]];Zq Le=X3?Zl[p][t]+Zl[Ur-1]][d]:Zl[p][Ur]]+Zl[f][d]Xc g=Zc(Le&Xl-Zc(L9&Xl,r=Zc(Le Ji-Zc(L9 Ji;ll money=(Yn[To]T1 Kt*(Yx[i]-Yx[V6])-(Yx[To]-Yx Kt*(Yn[i]T1[V6]);q.put({money,g*Wg-r*Km-money*Z1*Xy-Xo*Zw,c,g,r,Xo});Vh q.n)++sizes[X3];}}Xa<sizes[0];a++)Uc<sizes[1];b++H4&x=X2[a];Z4&y=Xg[b]Xc u=x.edge,v=y.edge Zr(u==f&&v==t)||(mode==3&&u!=f&&v!=t))Zf Zq e=Zl[Wb Xc g=Zc(e&Xl-Zc(base&Xl,r=Zc(e Ji-Zc(base Ji Vp center=g*Wg-r*Km+Jn;Za noise=jitter(scatter,seed,J9 Vp Qw-1.e-12;Z7<x.n;i++H4&l=x.a[i]Zr clean&&l.We+y.a[0].We<cutoff)Xi Yy<y.n;j++H4&z=y.a[j]Zr clean&&l.We+z.We<cutoff)Xi V8 m;V6=l.cut;V2=z.cut-1;Jf=Ki+1;m.j=Vy;Jc=g+l.K3+z.K3;Je=r+l.risk+z.risk;Kh=l.Xb+z.Xb;Zc Xo=l.Xo+z.Xo;Za d=Ub,1,Z1)-Zw*Xo;if(d+Jn<=0 Wk Va=d+Jn+noise;if(Va>ans.We)ans={m,h,Xo,d,Va},Qw-1.e-12;}}}Zd ans.mid!=0;}Yd apply(Ku,Zh Pick&ans H4&m=ans.m;Zc h=ans.mid;Z4 b=Ls Zr Jf<h)rotate(b+V6,b+Jf,b+h)Zr m.j>h)rotate(b+h,b+m.j,b+To);T6 s.W5;w.Ta(s,m,ans.Xo);}Yq drive(Ku,RNG&r,Za Uw,Um Yb h=1+Uz(Hy)Zr Wq&&Uz(8)<bias)h=Y1 Hy,Yj[T4]+1);Pick a;Zq seed=Ka Zr!choose(s,w,h,Lt,coins[seed&4095]/Uw,heat/Uw,seed,a))Yc apply(s,w,a)Zr!w.Va)Yi Yr}};Yd refreshValues(Yw){Xa<N;++a){BESTV[a]=-1e9;Zb c:X7[a])BESTV[a]
=Xk BESTV[a],sv(a,c)*Yf Ut(a,c)-L7*L6[c]);}}Yd mirror(Ku,Zq Zs){Be=!Be;Qh(O,Ba);Qh(Qf,Bb);Qh(Lz,L1);Tb(topo.Ym,topo.Qk);X4 Yb l=lo[i];lo[i]=Hy-hi[i];hi[i]=Hy-l;data0[i]={Zc(O Kt,K7};Qh(res[i],L6 Kt;xc[i]=0;Yy<i;j++){Qh(SR[i*N+j],SR[j*N+i]);Qh(Lf[Ul,Lf[j]Kt;Qh(tax[Ul,tax[j]Kt;Qh(Xf[Ul,Xf[j]Kt;Qh(dead[Ul,dead[j]Kt;}}Zb t=0;t<Ql;t Hw a Z3;Up(a,N,-1);Yg Yb Qu[t]Zr v>=0)a[v]=u;}Ye Y4.Yt[u][t]=a[u];}Y4.indexRows();Z4 flip=[&](Zo&x){Tb(x.p.Ym,x.p.Qk);x.W6(0,Hy);};Qh(V0,Ui)Zr U7.H2){Survival tmp{};tmp.H2=U7.H2;Up(tmp.X1,N,-1)Kv Yb b=U7.X1[a]Zr b>=0)tmp.X1[b]=a,tmp.n[b]=U7.n[a];}U7=tmp;Vh Kw.periods Yb L9 Z3;Up(L9,N,N)Kv){L9[Kw.Q5[a]]=a;Kw.Ld[a]=Hy-Kw.Ld[a];}copy_n(L9,N,Kw.Q5)Kv){Kw.known[a][N/64]&=~(Qb(N%64));Uc<a;b++H4&x=Kw.known[a][b/64];Z4&y=Kw.known[b][a/64]Zr((x>>(b%64))^(y>>(a%64)))&1)x^=Qb(b%64),y^=Qb(a%64);}}}flip(s);flip(K1);w.Wt s)Qe)w.Y7[W0=w.Y7[k]+w.D[k];Z7<Hg;i++)Tb(net.p[i],net.p[i]+N)Xc lower Z3,upper Z3;Yg Yb a=J8,b=Qi Ue v:Qf[u])a=Xk a,Vy+1);Vm[u])b=Y1 b,Vy-1);lower[u]=a;upper[u]=b;}Vk local=.47,dis=.65,Xb=.72;Ye V7(Xf[Wb>-100. Yb i=Ki,j=Vy;Z4 penalty=Xx a,Zc k,Zc d Yb Qo=k-(d<k)Vp charge=Za((Yn[k]T1[d])*Ba[a]-(Yx[k]-Yx[d])*O[a])*Xy;Zc Jl=Xk 0,Xk lower[a]-Qo,Qo-upper[a]));Zd Xb*V5 charge,-.4*Td,2.*Td)+dis*Td*Y1 1.,.24*Jl);}Vp fee=Y1 penalty(u,j,i),penalty(v,T2,j));Xf[Wb=sv(J9*Yf-Ks(J9-.075*Tp-local*(fee+Td*.55*abs(i-j)/N);}Jj;Jv;}Ze V1 archEvery=32,archLen=5;Ze constexpr Za archStart=.29,archHeat=1.3;Ja arch(Ku,RNG&r,Za Uw,Um Jb=Uz(N)Zr Wq&&Uz(3)Li)u=T4 Xc v=Lu[Uz(32)]Vq;if(Uz(3)Li&&nr[u]){v=u;u=Ts[Uz(Y1 nr[v],5))]Wm b=Ki+1,c=Vy Zr b+2>c)Lm l=Y1 b,1+Uz(archLen)),q=Y1 N-c,1+Uz(archLen)Hv Uz(2))l=Ui[u]Zr Uz(2))q=V0[v]Xc a=b-l,d=c+q;if(a<0||d>N)Lm lo0=Xk{b+1,J8-4,V3-5}),hi0=Y1{c-1,Qi+6,Vv+5}Hv hi0<lo0)Yc ll L=Un,R=Yn[d]T1[c],P=Uu,Q=Yx[d]-Yx[c]Xc V4[d-1],i=a?Z2[a-1]:N,j=d==N?N:Z2[d],f=Z2[b],t=Z2[c-1];Zq add=Zl[i][f]+Zl[t][j]+Zl[Wb;Zq sub=Zl[i][x]+Zl[u][f]+Zl[t][v]+Zl[y][j]Vp temp=archHeat/Uw;Za Z5=0;Pivot::Pick ans;Zb h=lo0;h<=hi0;h Hw k=Z2[h-1],z=Z2[h];Zq A=add+Zl[k][x]+Zl[y][z],B0=sub+Zl[k][z];V8 m;Tt=b;m.j=c;V2=d-1;Jc=Zc(A&Xl-Zc(B0&Xl;Je=Zc(A Ji-Zc(B0 Ji;Kh=(Yn[h]T1[b])*P-(Yx[h]-Yx[b])*L+(Yx[c]-Yx[h])*R-(Yn[c]T1[h])*Q;Za K2=coins[Ka&4095]*temp;Za raw=Jc*Yf*Jk-Je*2.e-6-Kh*Z1*Xy+K2;if(raw+Zw*w.Vx(m)<=Z5)Zf V8 p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;Z4 no=[]Wj{Yc}Xc X2=w.Vn(s,p,w.Vx(p),no)Zr X2==w.X8 Xt Xg=w.Vn(s,p2,w.Vx(p2),no)Zr Xg==w.X8 Wk Xo=Ub,1,Z1)+K2-Zw*(X2+Xg)Zr Xo<=Z5||!Y2,p)||!Y2,p2))Zf Z5=Xo;ans={m,h,X2+Xg,Xo,Xo};Vh!ans.mid)Yc Pivot::apply(s,w,ans)Zr!w.Va)Yi Yr}Ys Drift{J1 lag[32]Z3;Zc at=Tn ema=-1;Za observe(Yw,Zc n,Za goal,Zc Kl,Za Tg,Za Q0 Yb different=0,index=at++%n;X4 Jb=Ur],v=Uf(T2);different+=lag[index][u]!=v;lag[index][u]=v;Vh at<=n)Zd 1.;Za ratio=(different+.05*N)/(Kl+.05*N)Vp ref=(N*(1.-exp(-Tg*8192*n*.46/N))+.05*N)/(goal+.05*N)Vp rel=V5 ratio/ref,.35,2.5)Zr ema<0)ema=rel;ema+=.17*(rel-ema);Zd pow(ema,Q0);}}drift;Yd anneal(Zk,X9,Lk,Za heat=Uh,Za mu0=Bd Y8 heat>.5&&N>=50)K0(Qm+s.G));Vk curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;V9 mode=1,Yz=4,bias=6;Vk factor=2.09,initprice=0.71,pEnd=0.747;scan=2;term=.6;Za qq=1./L4;Jm=29000/(qq*100+.002);W4){xc[i]=0;Yy<N;++j)Lf[Ul=Zc(Jm*(qq*sv(i,j)-Ks(i,j)));}Jm*=Xy;Vk live=0.874,kept=1.4,rho=.27,Ky=.05;Za ema=-1;Zc hist Z3;X4)hist[Ur]]=Uf(T2);V9 chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Za&d:shock Wv u=(Zt(1048576)+.5)/1048576.;d=-log(-log(u));}weightR
=.9;limitR=.5;pruneR=.7;Td=Uo;layers=7;recovery=2.18;nextK=30;stepK=5;Tc=.34;Vk grantW=0.76,gateW=1,radiusW=1.5;V9 freq=8;caution=.6;timeoutR=17;Vk lose=2.52;invK=stepK;if(invK&&N>=50)Us Vp Xp=0;Vk ramp=lose*1.875,pivot=.018;V9 liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Z7<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP=5;conf=1.5;Q1=.06;rent=.05;Zh Yq adapt=N>=20,Xq=heat>0.5;if(Xq){Ql=Y4.slot=0;Up(V0,N,1);Up(Ui,N,1);}Za Vi=0.001+38.0*Y1 0.01,Yf)Vp T0=adapt?Vi*(Xq?0.38:0.135):heat*estimateT0(s,Vc,1)Vp Tend=adapt?Vi*0.055:T0*1e-4;Za Uw=Uh/T0,adj=Bd;long X1=Tn Xz=Zv,invDur=Uh/Xk 1e-9,Z0-Xz);Yi long Ux=0,Ve=0;Zn Hu;Zo peak;Za K5=-Z9;Zc arcs=0 Zi Zh Z4&Qp:Bb)arcs+=Zc(Qp Yl);Zh Zq Zs=N<50?0u:(4*arcs<N?6:13);V9 fq=15-mode;if(Zs)initQ(Zs);Yq H3=Hh&&H5<=B;if(H3){Up(Hu.U5,N,4);Hu.Wt s);Hu.U4=Kg Ye if(J8||Qi!=Hy)Hu.U4=Zp}Za control=Uh;Zc Wh=0;Vk extra=(Hh)?initialExtraPrice(s):Bd;Za Zw=Bd,Z1=Uh;Z4 Th=[&](){H3=Zp if(!Wz)Zd;Z4 p=Qy(Z2)Zr X5(p)&&Uv<=B)s.Wt p);Y6 s=K1;Wz=0;Yi}Vp Jp=.625;Za Ti=.45;Za wave=.34,wake=0;Zc pairA Z3,pairB Z3,paid Z3,np=0;Z4 clearWave=[&](Y8!Q3)Zd;Z7<np;i Hw a=pairA[i],b=pairB[i];SR[a*N+b]-=Zq(paid Kt<<17;Zl[a][b]-=Zq(paid Kt<<19;}Q3=Zp np=0;Ly.syncGE(Hv!Wz)Yi};constexpr Za sens=.92,goalTune=1.1,startLag=.28;V1 tau=15;Ze Pivot dual;RNG pivotRng(Vc.s^0xabb195c18ULL)Zi;;Ve++Y8(Ve&255)Li Wv t=Zv;tick=1+timeoutR+Zc(Ve>>10)Lx*invDur;Xp=Vd;if(Q3&&(Vd>=wake||Vd>=Ti||Vd>=Jp||Vd>=.965))clearWave(Hv H3&&!Q3&&Vd>=wave&&Vd<.925&&Vd+.01<Ti&&Vd+.009<Jp){wave=Vd+.036;wake=Vd+.007;Zc amount=V5 Zc(1.8e6/Uw),60,520);Y0=1;k<N;k Hw a=Z2[k-1],b=Xu Zr trust[a]<8||pivotRng.Zz(10)Wk loss=res[a]+L6[b]-sv(W1*Yf+Ks(W1 Zr loss<-.55*Td)Zf pairA[np]=a;pairB[np]=b;paid[np++]=amount;SR[a*N+b]+=Zq(amount)<<17;Zl[a][b]+=Zq(amount)<<19;}Q3=Kg Ly.Hz;Vh H3&&Vd>=Ti&&Vd<.956&&!(Ve&16383)){Ti+=.25;mirror(s,Hu,Zs);K5=-1e20;Z4 invert=[](Z4 Qp Yb Q5 Z3;Up(Q5,N,-1);X4)if(Qp[i]>=0)Q5[Qp[i]]=i;copy_n(Q5,N,Qp);};invert(hist);Yk<Y1 tau,drift.at);k++)invert(drift.lag[k]);Vh H3&&Vd>=archStart&&!(Ve&(archEvery-1)))Yy<Xk 1,256/archEvery);j++)Ux+=arch(s,Hu,Vc,Uw,Lt)Zr H3&&dual.mode&&Vd>=dual.Xz&&Vd<.982&&!(Ve&(dual.every-1))&&dual.drive(s,Hu,pivotRng,Uw,Lt))++Ux;if(Hh&&Vd>=.08+U7.H2*.15)U7.Ta(s)Zr Hh&&!(Ve&16383))Kw.observe(s,Vd)Zr Hh Y8!Hg&&Vd>=net.Yt){K0(Yf);Jj;}net.save(s,Vd);Vh Hh&&Vd>=Jp&&Vd<.975&&!U1){Jp+=.085;Zo b=K1;Za f=U3;net.solve(b,Z0,Xk 0,Hg-960)Hv U3>f+Wc&&U3-s.F()+Zw*Wz>(Z1-1)*(K1.Xb-H5)*Xy){s=K1;if(H3){Wz=0;Hu.Wt s);}}Vh N>=20&&(Ve&16383)Li Y8!Ve||(Ve&Vg==0)Jv;Vh Zs Y8(Ve&8191)Li)updateCoalitions(s,Vc)Zr Xq&&(Ve&4095)Li Wv f=s.F(Hv f>K5){peak=s;K5=f;Vh(Ve&Vg==0){Y4.save(peak);K5=-Z9;}Vh(Ve&511)Li Jb=Jd Ve>>8)%N);rerank(s,u);rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,Zs);fillQ((u+1)%N,Zs);Vh Xq)Z1=Uh+initprice*extra*Xk Bd,Uh-Vd/pEnd);Vl mu0>Bd)Z1=Uh+mu0*Xk Bd,Uh-1.2*Vd);Vh H3 Wv u=Vd/stopsoft;if(u>=Uh)Th();Y6{if(Ve&&!Wz)++Wh;if(Ve&&(Ve&8191)Li){control=V5 control*exp(.10*(CH*.18-Wh/32.0)),.04,4.0);Wh=0 Zr!Hu.U4&&(Ve Vq)Li)Hu.adjust(s);}Zw=Vi*.075*.25*control*pow(2.0/.075,u*u);}Vh adapt&&Ve&&(Ve&8191)Li Wv rate=(Ux-X1)/8192.0;Za decay=Zs&&Xq?fade:0.01;Za Tg=factor*(Zs?1.2:Uh)*(Xq?0.019:0.003)*pow(decay,Vd*(1+curve*(1-Vd))*cooldown)Xc changes=0;X4 Yb&h=hist[Ur]],v=Uf(T2);changes+=h!=v;h=v;}Za goal=N*(1-exp(-kept*Tg*8192/N))Vp ratio=changes/(goal+.02)Zr Hh){ratio*=Kw.response;if(Vd>=startLag)ratio*=goalTune*drift.observe
(s,tau,goal,changes,Tg,sens);Vh ema<0)ema=ratio;ema+=(ratio-ema)*rho;Za step=V5-Ky*log(.025+live*ema+(1-live)*rate/(Tg+1e-6)),-.06,.06);adj=V5 adj+step,-1.8,Uh);X1=Ux;}Uw=Uh/(T0*pow(Tend/T0,Vd)*exp(adj));}Lg=recovery/Uw;V8 m;Za Wf=-1;if(Zs&&Ve%GRate==0 Y8!heatBath(Ju,Uw,Z1,H3?Zw:0,Wf))Zf}Vl Zs&&(Vc.s>>60)<(Zq)mode Y8!((Vc.s&7)?braid(Ju,Yz,bias):four(Ju,Yz,bias)))Zf}Vl Zs&&Jd Vc.s>>60))<mode+fq Y8 Wj(Vc.s>>48&15)<chance Y8!fan(Ju,Uw,Lt*Y1 10,Wz),Wf))Zf}Vl!quick(Ju))Zf}Vl!propose(Ju,Zs)Wk d=Ub,1,Z1)Zr H3 Yb L9=Hu.Vx(m)Vp Jn=Ht;Z4 rescue=[&](Za bump Y8 Xw||Xp<pivot)Zd;Za grant=Jn*(lose+Xp*Xp*ramp)Zr Xp>=Tc+.01&&d+grant<=bump&&Jd Vc.s>>34)&15)<freq Y8 d+grant+radiusW*Td<=bump)Zd;Z4 loss=[&]Y3{if(a<0||b>=N)Zd 0.;Zc V4[b]H8;Zd res[x]+L6[y]-(e&Xl*Jk*Yf+(e Ji*Km;}Vp opt=Xk{loss(V6-1,Jf),loss(V2,V6),loss(Jf-1,To)});grant=gateW*grant+grantW*opt;Vh d+grant>bump&&Y2,m)){W7=Xp>=Tc?layers:0;if(Lh(s,Hu,m,d+Jn,Lt,W7)){++Ux Zr!Wz)Yi}}}Zr d+Jn+Zw*L9<=0){rescue(0);Zf}Z4 U6=Xx x){Zd d+Jn<=Zw*x;}Xc Xo=Hu.Vn(s,m,L9,U6)Zr Xo==Zn::X8||U6(Xo)Y8!Xw&&Xp>=pivot Yb z0=Z2[V6],z1=Z2[Jf]Xc pay=Hu.U4?0:Hu.Xf[V6]*Hu.Xd(z0,V6+To-Jf)+Hu.Xf[Jf]*Hu.Xd(z1,V6);rescue(Zw*(pay-L9));}Zf Vh!(Xw==2?fourPrec(W2:Xw?Kz(W2:Y2,m))Y8!Xw&&Zc(Vc.s>>50&15)<liftR&&lift(s,m,Hu,Jn,Lt,Vc)){Ux++Zr!Wz)Yi}Zf Vh!Xw)turn(s,Hu,m,Xo);Y6{Vr;Hu.Ta(s,m,Xo);}}Y6{if(d<0&&d+(Ht)<=0 Tr!Q2(W2)Zf Vr;}Ux++Zr!Wz&&(d>0||H3||Z1!=Uh)&&H5<=B)Yi}clearWave();Th();Yi Wq=0;}Ze uint16_t J2 Ll;Vj Vo=0;Yd buildNetEdges(Y8!Hg){Vo=0;Zd;}W4)memset(J2[i],0,sizeof(uint16_t)*N)Ue r=0;r<Hg;++r){Zh X6*Qp=net.p[r];Yk+1<Hj)J2[Qp[k]][Qp[W0]++;}Vo=Hg;}Lj J3 Y3{if(a<0||b<0||a>=N||b>=N||!Vo)Zd Bd;Zd Y1 Uh,Za(J2[a][b])/Vo);}Ys Band{using U64=Zu;Ys Kf{U64 a,b;Kf operator&(Kf x)J7{a&x.a,b&x.b};}Kf operator|(Kf x)J7{a|x.a,b|x.b};}Yu mark(Zc k){(k<64?a:b)|=Qb(k&63);}Yu del(Zc k){(k<64?a:b)&=~(Qb(k&63))Wm Ws()J7 a?Xm(a):64+Xm(b)Wm pop(Y8 a Yb i=Xm(a);a&=a-1;Zd i Wm i=Xm(b)+64;b&=b-1;Zd i;}Yq has(Zc k)J7((k<64?a:b)>>(k&63))&1 Wm Yv()J7 __builtin_popcountll(a)+__builtin_popcountll(b);}operator Yq()J7 a||b;}};Ze Kf Y7(Zc i){Zd{i<64?(Qb i)-1:Hd,i<=64?0ULL:(Qb(i-64))-1};}Ze V1 M=128,H=1<<16,W=1024,K=24;Ys Job{Zc at,to,early,late,Q4,X1,Wo,Z0;ll o,p;Kf Qf,pref;};Ys Line{Kf rem,due;Zc tm,X1;Zq hash;Za Xn;};Ys Ed{Za raw,f;Zq code;Zc src;J1 J4;};Ys Back{J1 father,J4;}Xc Yz=244,degree=15,Jo=112,cap=6;Za W8=1.;Za fee=0.188,noise=.044,alpha0=.24,disp=.12;Zc cutbin[W*(K+8)]Vp margin=.11,bins=126;Za noise0[4096]Vp wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Z3={}Xc tries=5,land=2;Za breadth=1.04,capRange=.6,wide=1.4;Hm>select(Yw,X9 Yb n=Y1{N,126,Jo/2+Zt(Jo)}Hv Qd>=chance Yb Xz=Zt(N-n+1)Zr Zt(5)Li)Xz=Zt(2)?0:N-n;Up(brk,N,1);Zd{Xz,Xz+n}Wm Yv=Y1 land,(n+10)/11)Vp K6=Uo,cash Z3,Ke Z3;Zc Kn Z3,center[2]Xc X2=N,Xg T3 i=1;i<N;i Hw a=Ur-1],b=Ur]Vp ev=sv(W1*Yf-Ks(W1;cash[i]=(ev-grip*(res[a]+L6[b]))/K6+mix*(Vo?J3(W1:U7.strength(W1);Kn[i-1]=i;}cash[0]=.5;Za g=1.e6;Zc Ws=Zt(N),Xv=Zt(N)Ue r=0;r<tries;r Hw i=1+Zt(Hy),a=Ur-1]Xc num=Y1 Jz[a],14)Zr!num Xt u=X7[a][Zt(num)]Xc j=Ki Zr!j||abs(j-i)<n/6||abs(j-i)>capRange*N Wk b=cash[i]+cash[j]+(res[a]+L6[u]-sv(a,u)*Yf+Ks(a,u))/K6;if(b<g)Ws=i,Xv=j,g=b;}center[0]=Ws;center[1]=Xv;Za fuzz=wobble*(.5+Qd)Vp w=wide*Y1 N,Xk n,Zc(n*(1+Qd))))Ue i=1;i<N;++i Yb d=N;Yy<Yv;j++)d=Y1 d,abs(i-center[j]))Vp z=(d*Yv-.42*n)/w;Za near=z;Ke[i]=near+breadth*cash[i]-fuzz*shock[Vb Vq];brk[i-1]=0;}J0(Kn,Kn+n-1,Kn+Hy,[&]Y3{Zd Ke[a]<Ke[b];});Yk<n-1;k Hw i=Kn
[k];X2=Y1 i,X2);Xg=Xk i,Xg);brk[i-1]=1;}X2=Xk 0,X2-1);Xg=Y1 N,Xg+1)Zr X2<n/6)X2=0;if(N-Xg<n/6)Xg=N;Zd{X2,Xg}Wm K8=0,tab[H]={},loc[H],own Z3,Q7[M],Uj;Zq We[M]Vp Xn[M][M],share[M],Q1[M],Wg,K6;ll po[M],pp[M]Xc pi[M];Job J4[M];Ed pool[W*(K+8)];Line X0[W],after[W];Back route[M][W];Band(){RNG gen(212733)Zi Z4&x:We)x=gen.Yt();}Za w Y3 Zh{Zj e=Zl[a][b];Zd(e&Xl*Wg-(e Ji*Km;}Yu prepare(Yw,X9,Zc l,Zc r,Yq Tz){K6=Uo;Wg=Yf*Jk;Zc m=0;Up(own,N,-1)Ue i=l;i<r;Yb j=T2;Y5 j<r&&!brk[j-1])++j;Job&z=J4[m++];z.at=i;z.to=j;i=j;}Uj=m;if(Tz)Tb(J4,J4+m);po[0]=pp[0]=pi[0]=0;Z7<m;i++H4&z=J4[i]Xc a=z.at,b=z.to;Zc low=0,K5=N;Wl Jb=Xu;own[u]=i;low=Xk low,J8-k+a);K5=Y1 K5,Qi-k+a);}z.Wo=b-a;z.early=Tz?r-K5-z.Wo:low-l;z.late=Tz?r-low-z.Wo:K5-l;z.o=Un;z.p=Uu Zr Tz)Qh(z.o,z.p);z.Q4=Z2[Tz?b-1:a];z.X1=Z2[Tz?a:b-1];po[T2]=po[i]+z.o;pp[T2]=pp[i]+z.p;pi[T2]=pi[i]+z.Wo;Q7[i]=i;}sort(Q7,Q7+m,Lv){Zd J4[i].late<J4[j].late;});Z7<m;i++)J4[Q7[i]].Z0=i;Zc Vx=l?Z2[l-1]:N,Yt=r<N?Z2[r]:N;J4[m].X1=Tz?Yt:Vx;J4[m].Q4=Tz?Vx:Yt;Z4 arc=[&]Y3{Zd Tz?w(b,a):w(W1;};Xa<=m;a++Jb=J4[a].X1,b=a==m?0:a+1,v=J4[b].Q4;Za z=arc(J9;Q1[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(Tz?L6[u]-res[v]:res[u]-L6[v]))+alpha0*(Tz?L6[u]:res[u]));}Z7<=m;i++){Job&d=J4[i];d.pref={};d.Qf={}Zr i<m)Y0=d.at;k<d.to;k Hw v=Xu;Zb a:(Tz?Bb[v]:Qf[v])Lo own[a]>=0&&own[a]!=i)d.Qf.mark(own[a]);}Za Qg[K]Xc nn=0,ind[K]Xc k=i==m?0:T2;Yy<=m;j++Wv Vn=arc(d.X1,J4[j].Q4)-Q1[j]+share[j?j-1:m]-share[i];Xn[Ul=Vn/K6;if(Vo&&j!=m&&j!=i&&j!=k Wv ns=Tz?J3(J4[j].Q4,d.X1):J3(d.X1,J4[j].Q4)Zr ns>0.01)Vn+=0.12*K6*ns;Vh j==m||j==i||j==k Wk z=Vn-disp*K6*(.014*abs(pi[k]-pi[j])+.2*Y1 4,Xk{0,J4[j].early-pi[k],pi[k]-J4[j].late}))Hv nn==degree&&Qg[nn-1]>=z Xt t=Y1 nn,degree-1);Y5 t&&Qg[t-1]<z)Qg[t]=Qg[t-1],ind[t]=ind[t-1],--t;Qg[t]=z;ind[t]=j;nn=Y1 nn+1,degree);}Yy<nn;j++)d.pref.mark(ind[j]);}}Yu scan(Zk,X9,Zc l,Zc r,Yq Tz,Za Tf){prepare(s,Vc,l,r,Tz)Xc m=Uj;Line*x=X0,*y=after;x[0]={Y7(m),Y7(m),0,m,0,0}Xc n=1,Z5=-1,ix=Tn K5=1.e-12,low=-1.;Zc owner=0,id0=-1;Za ev=fee*K6*(.4+1.2*Qd),eta=noise*K6*1.7*Qd Vp inv=W8*Xy/K6;ev/=K6;eta/=K6;Z7<4096;i++)noise0[i]=eta*shock[Vb Vq];Yk<m&&n;k++Y8!(k&3)&&Zv>Tf)Xi Zc num=0;K8++Xc counts[256]={}Vp floor=low-margin;Kf suffix={~Y7(k+1).a&Y7(m).a,~Y7(k+1).b&Y7(m).b};Yy<n;j++H4&t=x[j];Kf a=t.rem;Zc w=Q7[t.due.Ws()],expires=J4[w].late,at=t.tm;if(expires<at Xt v=t.X1;Kf heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Xc gaps=heads.Yv();Kf Ko=(heads|J4[v].pref)&a;Zc base=heads.Ws(Hv base+1<m&&a.has(base+1))Ko.mark(base+1)Zr expires==at)Ko={},Ko.mark(w);Y5 Ko Yb i=Ko.pop();Z4&z=J4[i]Zr z.early>at||z.late<at||(i!=w&&expires<at+z.Wo)||(z.Qf&a)Xt g=gaps+Zc(i&&a.has(i-1))+Zc(a.has(T2))-1;if(g>cap)Zf ll C=0;if(i!=base){Kf b=a&Y7(i);Y5 b Jb=b.Ws()Xc e;if(u<64){U64 Qx=(~b.a)&(Hd<<u)Zr Qx){e=Xm(Qx);b.a&=(Hd<<e)Lq{e=64;b.a=0;}}Y6{U64 Qx=(~b.b)&(Hd<<(u-64));e=64+Xm(Qx);b.b&=(Hd<<(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Za d=t.Xn+Xn[v][i]-C*inv;Kf tail=a;tail.del(i)Zr tail.a==suffix.a&&tail.b==suffix.b Wv Xb=d+Xn[i][W0 Zr Xb>K5)K5=Xb,Z5=k,owner=j,id0=i;}Zq h=t.hash^We[i]Xc b=(h+We[i]*13585u)Hx;Za fit=d-ev*g+noise0[Vb&4095]Zr fit<floor&&n>Yz/2&&h!=0 Xt e;if(tab[b]==K8&&pool[loc[b]].code==h&&pool[loc[b]].J4==i){e=loc[b]Zr d<=pool[e].raw)Zf counts[cutbin[e]]--Lq tab[b]=K8,loc[b]=e=num++Xc bin=84+Zc(V5(fit-low)*bins,-84.,171.));counts[bin]++;cutbin[e]=bin;pool[e]={d,fit,h,j,(J1)i};}}Zc cap=Yz,K9=255;Y5 K9>0&&cap>counts[K9])cap-=counts[K9--
]Zr num>=Yz)low+=(K9-84)/bins;Y6 low=Xk-2.5,low-.2);n=0;Xa<num&&n<Yz;a Hw b=cutbin[a]Zr b<K9||(b==K9&&--cap<0)Xt j=n++;Z4&c=pool[a]Xc i=c.J4;Z4&z=J4[i];Z4&t=y[j];t=x[c.src];route[k][j]={(J1)c.src,(J1)i};t.Xn=c.raw;t.rem.del(i);t.due.del(z.Z0);t.tm+=z.Wo;t.X1=i;t.hash=c.code;}Qh(x,y);Vh Z5>=0 Yb ids[M];ids[Z5]=id0;ix=owner;Y0=Z5-1;k>=0;k--H4 z=route[k][ix];ids[k]=z.J4;ix=z.father;}Z4 p=Z2;Zc a=Tz?r-pi[Z5+1]:l;Yk<=Z5;k++H4&z=J4[ids[Tz?Z5-k:k]]Ue j=z.at;j<z.to;j++)p[a++]=Z2[j];Vh!X5(p))Zd;if(Uv>B)W8=Y1 32.,W8*1.35);Y6{W8=Xk 1.,W8*.91)Zr scoreF(p)>s.F()+1.e-12)s.Wt p),Yi}}}Yu apply(Zk,X9,Za Tf){Y5 Zv<Tf H4[l,r]=select(s,Vc)Xc a=r-l;scan(s,Vc,l,l+a,Zt(2),Tf);}}};Yd polish(Zk,Lk){Z8>firstSucc(N),lastPred(N);Yq Ha=Kg Y5 Ha&&Zv<Z0){Ha=Zp Xa<N&&Zv<Z0;a++)Zb Wo=1;Wo<=4;Wo++)Zb dir=0;dir<2;dir++)Zb d=1;d<N;d++){V8 m;Xw=0;if(dir==0){Tt=a+Wo;V2=Jf+d-1 Lq{Jf=a;V2=a+Wo-1;V6=a-d;Vh V6<0||V2>=N||Jf>V2)Xi Wn Zr Ub,1)>Wc&&Q2(W2){Vr;Ha=Kg}Vh Zv>=Z0)Xi W4 Yb fs=N,lp=-1;Vm[Ur]])fs=Y1 fs,Vy)Ue u:Qf[Ur]])lp=Xk lp,Ki);firstSucc[i]=fs;lastPred[i]=lp;}Xa+2<N&&Zv<Z0;++a Yb x=Z2[a],cMax=Y1{Hy,hi[x],firstSucc[a]-1})Ue c=a+2;c<=cMax;++c Yb y=Z2[c]Zr lo[y]>a||lastPred[c]>=a)Zf V8 m{};Xw=1;Tt=-1;V2=c;deltaSwap(W2 Zr Ub,1)>Wc&&L5(W2){Vr;Ha=Kg Xi}}}}Yi}Yd Qj(Zo&W9,Qs&Wd){Zo Qa;Qa.Wt Wd);Yq improves=W9.Xb>B?Qa.Xb<W9.Xb:Qa.Xb<=B&&Qa.F()>W9.F()+Wc;if(improves&&X5(Wd)){W9=Lp(Qa);Yp(W9);}}Yd mergeChains(Zk,X9,Zc X2,Zc Xg,Za Hb){Ys Chain{Z8>jobs,required;Zg<ll>U8{0};}Uk[2];Z8>color(N,-1),Qg(N,0)Xc X3=0;V9 run=1+Zt(6);Y0=X2;k<Xg;Yb Tf=Y1 Xg,k+1+Zt(run))Zi;k<Tf;++k Yb v=Xu;Chain&c=Uk[X3];color[v]=X3;c Qc.Kr;Qg[v]=Zc(c Qc Yl);c.U8.Zm c.U8.He+Jg);}X3^=1;Vh Tu.Xr)Zd;Zb d=0;d<2;++d)Zb v:Uk[d]Qc Yb need=0;Vs)if(color[u]==1-d)need=Xk need,Qg[u]);Uk[d].required.Zm need);}V9 n0=Uk[0]Qc Yl,n1=Tu Yl,Tj=2*(n1+1);Vk Xj=-1e100;Zg<Za>dp((n0+1)*Tj,Xj);Zg<Zq char>Qr(dp Yl,0);V9 Vx=Uf(X2-1),after=Uf(Xg);Vk gainWeight=Qm+s.G);Z4 arc=Xx u,W3 gainWeight*sv(J9 Ut(J9;};dp[0]=dp[1]=0;Z7<=n0;++i)Yy<=n1;++j Yb U9=i*Tj+2*j,k=X2+i+j;if(dp[U9]==Xj&&dp[U9+1]==Xj Xt prev0=i?Uk[0]Qc[i-1]:Vx,prev1=j?Tu[j-1]:Vx;ll ctx=L0+Yn[X2]+Uk[0].U8[i]+Uk[1].U8[j]Ue d=0;d<2;++d Yb h=d?j:i,other=d?i:j;Zh Chain&c=Uk[d]Zr h==Zc(c Qc Yl)||c.required[h]>other Xt v=c Qc[h]Zr k<V3||k>Vv Wk f0=dp[U9]+arc(prev0,v),f1=dp[U9+1]+arc(prev1,v)Xc dest=d?U9+3:U9+Tj;dp[Ln=Xk f0,f1)-Hb*Za(ctx*Ua)/B;Qr[Ln=f1>f0;}}Zc i=n0,j=n1,off=i*Tj+2*j;Zc d=dp[off+1]+arc(Tu.He,after)>dp[off]+arc(Uk[0]Qc.He,after);Z8>p=Z2;Y0=Xg-1;k>=X2;--k Yb Q5=Qr[i*Tj+2*j+d];Hi=d?Tu[--j]:Uk[0]Qc[--i];d=Q5;}Qj(s,p);}Yd Hc(Zk,X9,Zc Yz,Zc maxRun,Za Hb,Lk){Ys Unit{Zc begin,end,earliest,latest;ll U8,Z1;};Zg<Unit>Uj;Z8>owner(N);Xa<N;Yb b=Y1 N,a+1+Zt(maxRun));Unit u{a,b,0,N,Un,Uu}Ue h=a;h<b;++h Yb v=Z2[h];owner[v]=Uj Yl;u.earliest=Xk u.earliest,V3-(h-a));u.latest=Y1 u.latest,Vv-(h-a));}Uj.Zm u);a=b;}V9 n=Uj Yl;Yz=Y1 Yz,n);V9 masks=1<<(Yz-1),Jo=2*Yz,Wr=masks*Jo;Vk Xj=-1e100;Z8>needed(n*Yz,0)Ue X0=0;X0<n;++X0)Zb t=0;t<Yz&&X0+t<n;++t){Zh Unit&u=Uj[X0+t]Ue h=u.begin;h<u.end;++h)Zb p:Qf[Z2[h]]Yb idx=owner[p]Zr idx>=X0&&idx!=X0+t)needed[X0*Yz+t]|=1<<(idx-X0);}}Vk Wg=Qm+s.G);Zg<Za>link(n*(4*Yz+1));Xa<n;++a)Zb b=Xk 0,a-2*Yz);b<Y1 n,a+2*Yz+1);++b Yb x=Z2[Uj[a].end-1],y=Z2[Uj[b].begin];link[a*(4*Yz+1)+2*Yz+b-a]=Wg*sv(x,y)Ut(x,y);}Zg<Za>dp(Wr,Xj),Yt(Wr);Zg<Zq J1>back((n+1)*Wr);Z8>Yv(masks),advance(1<<Yz)Ue m=1;m<masks;++m)Yv[m]=Yv[m>>1]+(m&1)Ue m=1;m<(1<<Yz);++m)advance[m]=(m&1)?1+advance[m>>
1]:0;dp[Yz-1]T3 Q8=0;Q8<n;++Q8 Y8(Q8&7)Li&&Zv>=Z0)Zd;fill(Yt.Ym,Yt.Qk,Xj)Ue m=0;m<masks;++m Yb X0=Q8-Yv[m]Zr X0<0||X0>=n Xt Q9=m<<1;if(n-X0<Yz&&(Q9>>(n-X0))Xt Qo=Uj[X0].begin;ll ctx=L0+Yn[Qo]Ue Qx=Q9;Qx;Qx&=Qx-1){Zh Z4&u=Uj[X0+Uq(Qx)];Qo+=u.end-u.begin;ctx+=u.U8 Wm Jq=((1<<Y1 Yz,n-X0))-1)&~Q9 Zi;Jq;Jq&=Jq-1 Yb t=Uq(Jq),b=X0+t Zr(needed[X0*Yz+t]&~Q9)||Qo<Uj[b].earliest||Qo>Uj[b].latest Xt combined=Q9|(1<<t),Q6=advance[combined],dest=(combined>>(Q6+1))*Jo+Yz+t-Q6;Za Z5=Xj;Zc Q1 T3 z=0;z<Jo;++z Wv Ke=dp[m*Jo+z]Zr Ke==Xj Xt a=X0+z-Yz;if(a>=0)Ke+=link[a*(4*Yz+1)+2*Yz+b-a]Zr Ke>Z5){Z5=Ke;Q1=m*Jo+z;}Vh Z5==Xj)Zf Z5-=Hb*Za(ctx*Uj[b].Z1)/B;if(Z5>Yt[Ln){Yt[Ln=Z5;back[(Q8+1)*Wr+Ln=Q1;}}}dp.Qh(Yt)Wm z=max_element(dp.Ym,dp.Ym+Jo)-dp.Ym Zr dp[z]==Xj)Zd;Z8>p(N)Xc end=N;Zb Q8=n;Q8>0;--Q8 Yb X0=Q8-Yv[z/Jo],idx=X0+z%Jo-Yz;Zh Z4&u=Uj[idx];end-=u.end-u.begin;copy(Ls+u.begin,Ls+u.end,p.Ym+end);z=back[Q8*Wr+z];}Qj(s,p);}Yd exactBudget(Zk Y8 N>18||H5<=B)Zd;V9 size=1<<N;Zg<ll>ctx(size,L0),Z5(size,B+1);Zg<Zq char>Qr(size);Z8>need(N,0);Ww)Zb p:Qf[v])need[v]|=1<<p;Z5[0]T3 Vt=0;Vt<size;++Vt Y8 Vt)ctx[Vt]=ctx[Vt&(Vt-1)]+O[Uq(Vt)]Zr Z5[Vt]>B Xt Qo=__builtin_popcount(Vt)Ue X2=(size-1)^Vt;X2;X2&=X2-1 Yb v=Uq(X2)Zr(need[v]&~Vt)||Qo<V3||Qo>Vv)Zf ll Xb=Z5[Vt]+ctx[Vt]*Ua+Jg*POUT[v]Xc dest=Vt|(1<<v)Zr Xb<Z5[Ln){Z5[Ln=Xb;Qr[Ln=v;}}Vh Z5.He<=B){Z8>p(N)Xc Vt=size-1;Y0=Hy;k>=0;--k){Hi=Qr[Vt];Vt^=1<<Hi;}s.Wt p);Yi}}Ja smallSearch(Zk,Lk){Z8>Wd(N),need(N);Ww)Vs)need[v]|=1<<u;Zq visits=0;Yq stopped=Zp Z4 dfs=[&](Z4&&self,Zc k,Zc Vt,ll ctx,ll Xb,Za g,Za e)->Yu{if((++visits&4095)Li&&Zv>=Z0)stopped=Kg if(stopped||Xb>B)Zd;if(k==N Wv f=logq(g)-Za(Xb)/B-0.002*e;if(f>U3){s.Wt Wd);Yi}Zd;}Ww Lo!(Vt&(1<<v))&&Vv<k)Zd;Ww Y8(Vt&(1<<v))||(need[v]&~Vt)||V3>k Xt X1=k?Wd[k-1]:-1;Wd[k]=v;self(self,k+1,Vt|(1<<v),ctx+Jg,Xb+Ua*ctx+POUT[v]*Jg,g+sv(X1,v),e+rv(X1,v));}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;}Yd exactWindowDP(Zk,Lk Y8 Zv>=Z0)Zd;Zg<Z8>>C(N+1);Zg<ll>forcedO(N+1,L0)Xc maxC=0;Yk<=Hj){Ww Y8 Vv<k)forcedO[k]+=Jg;Vl V3<k&&Vv>=k)C[k].Kr;}maxC=Xk maxC,Wj C[k]Yl)Zr maxC>20)Zd;}Zg<Z8>>bitOf(N+1,Z8>(N,-1));Yk<=Hj)Uc<Wj C[k]Yl;++b)Hl[C[k][b]]=b;Z4 solveLinear=[&](Za Wg,Za Z1)->Z8>{Ys St{Zj Vt;X6 X1;Za Ke;Zc Qr;};Zg<Zg<pair<X6,X6>>>K4(N+1);Zg<Zg<St>>lay(2);lay[0].Zm{0u,-1,Bd,-1});V1 HSIZE=1<<20,MAX_ST=24000;Zg<Zu>hkey(HSIZE,Hd);Z8>hval(HSIZE,-1),Tk;Tk.reserve(16384);Yk<Hj Y8(k&7)Li&&Zv>=Z0)Zd{}Xc mustBitMask=0,Jr=-1;Z8>elig;Ww)if(V3<=k&&Vv>=k){elig.Kr Zr Vv==k Y8 Hl[v]>=0)mustBitMask|=1<<Hl[v];Y6 Jr=v;}}Zc szK=Wj C[k]Yl,nextBit[22];Uc<szK;++b)nextBit[b]=bitOf[W0[C[k][b]];Ys EI{Zc v,ob,nb;Zj preq;};Zg<EI>einf;Zb v:elig){Yq blk=Zp Zj preq=0;Vs Y8 Qi<k Xt bu=Hl[u]Zr bu>=0)preq|=1u<<bu;Y6{blk=Kg Xi}Vh!blk)einf.Zm{v,Hl[v],bitOf[W0[v],preq});}Z4&curL=lay[k&1];Z4&Js=lay[!(k&1)];Js.clear()Ue Qo:Tk){hkey[Qo]=Hd;hval[Qo]=-1;}Tk.clear()Ue si=0;si<Wj curL Yl;++si){Zh St&st=curL[si];Zj missM=Kq mustBitMask&~st.Vt;Zc nMiss=__builtin_popcount(missM)+(Jr>=0?1:0)Zr nMiss>1)Zf ll ctx=forcedO[k];Zj mm=st.Vt,proj=0;Y5 mm Yb b=Uq(mm);mm&=mm-1;ctx+=O[C[k][b]]Xc nb=nextBit[b]Zr nb>=0)proj|=1u<<nb;}for(Zh Z4&ei:einf Yb v=ei.v;if(ei.ob>=0&&((st.Vt>>ei.ob)&1u)Tr nMiss==1 Y8 Jr>=0 Y8 v!=Jr)Zf}Vl ei.ob<0||!((missM>>ei.ob)&1u))Zf Vh(ei.preq&~st.Vt)!=0)Zf Zj nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Vp lk=st.X1>=0?(Wg*sv(st.X1,v)Ut(st.X1,v)):Bd;Za nv=st.Ke+lk-Z1*Za(ctx*Ua+Jg*POUT[v])*Xy;Zu We=((Zu)nm<<10)|(Zu)(v+1)Xc h=Jd We*0x9e3779b97f4a7c15ULL)>>
(64-20));Y5 hkey[h]!=Hd&&hkey[h]!=We)h=(h+1)&(HSIZE-1)Zr hkey[h]==Hd){hkey[h]=We;hval[h]=Wj Js Yl;Tk.Zm h);Js.Zm{nm,(X6)v,nv,si})Lq{Zc ix=hval[h]Zr nv>Js[ix].Ke){Js[ix].Ke=nv;Js[ix].Qr=si;}}}Vh Js.Xr)Zd{}Zr Js Yl>MAX_ST){J0(Js.Ym,Js.Ym+MAX_ST,Js.Qk,[](Zh St&a,Zh St&b){Zd a.Ke>b.Ke;});Js.U2(MAX_ST);}K4[W0.reserve(Js Yl)Zi Z4&v:Js)K4[W0.emplace_back(v.X1,v.Qr);}Z4&fin=lay[N&1]Zr fin.Xr)Zd{}Xc bi T3 i=1;i<Wj fin Yl;++i)if(fin[i].Ke>fin[bi].Ke)bi=i;Z8>ord(N)Xc ci=bi;Y0=N;k>=1;--k){ord[k-1]=K4[k][ci].Ws;ci=K4[k][ci].Xv;}Zd ord;}Vp Z1=Uh;Zb it=0;it<5&&Zv<Z0;++it Wv Wg=Qm+(U1?s.G:K1.G));Z4 p=solveLinear(Wg,Z1)Zr p.Xr)Xi ll c=Uv Vp prevBest=U3;Qj(s,p)Zr c>B)Z1=Y1 1e6,Z1*2.5+0.5);Vl Z1>Uh)Z1=Xk Uh,0.5*(Uh+Z1));Vl it>=1&&fabs(U3-prevBest)<Wc)Xi}}Zc main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Vk TL=atof(envs("ROUTE_TL","4.75"));RNG Vc(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);readAll();N=Wj Xs;L0=Xs;B=Xs;Qv.U2(N);O.U2(N);Ba.U2(N);POUT.U2(N);Bc=0;X4){Qv[i]=readReal();O[i]=Xs;Ba[i]=Xs;POUT[i]=Xs;Bc+=Qv[i];anchorCost+=Ba[i]*L0+O[i]*POUT[i];}SR.assign(Zx)N*N,0)Kb<Zx)N*N;i++)SR[i]=Y1 readMilli(),100000u)Kb<Zx)N*N;i++)SR[i]|=Y1 readMilli(),1000u)<<17;Zc M=Wj Xs;Bb.Wx,{});Qf.Wx,{})Ue e=0;e<M;e++Jb=Wj Xs-1,v=Wj Xs-1;Bb[u].Kr;Qf[v].Zm u);}lo.U2(N);hi.U2(N);X4){lo[i]=Wj Xs-1;hi[i]=Wj Xs-1;}U=Bc+100.0*(Hy);Xy=Uh/(Za)B;propagateWindows();X4)data0[i]={Zc(O Kt,K7}Vp maxRowS=0 Kv Wv m=0;Uc<N;b++)m=Xk m,sv(W1);maxRowS+=m;}L4=Xk Uh,Bc+0.7*maxRowS);toll=.15;slotPrices();K0(Uh/L4);Uy;Zg<pair<string,Z8>>>Qz;Z8>edf=Kp[](Zc,W3 Vw(v);}Hv edf.Xr||!X5(edf)){Vz none(N,0);edf.clear();edfFrom(none,0,&edf);}Qz.Zm{"edf",edf}Hv N>1)Qz.Zm{"sidney",Qy(sidneyOrder(Y1 TL*0.14,Zv+0.55)))}Hv N>1)Qz.Zm{"nn",Kp[](Zc X1,W3 X1<0?1e-9*Vw(v):wEdge(X1,v);})})Vp Qq=0;if(N>1&&N<=600)Qz.Zm{"cc",Qy(cycleCoverPath(Qq))}Hv N>10)jointSeeds(Qz,Vc,TL*0.13);Zo Jh;Yq have=Zp Za bestSeedF=-Z9;ll Wa=numeric_limits<ll>::Xk)Zi Z4&[name,p]:Qz Y8!X5(p))Zf ll c=Uv Vp f=scoreF(p);Yq better=!have||(c<=B&&(Wa>B||f>bestSeedF))||(c>B&&Wa>B&&c<Wa)Zr better){Jh.Wt p);have=Kg bestSeedF=f;Wa=c;}Vh!have Y8!X5(edf))Zd 1;Jh.Wt edf);}Yp(Jh);Yq exact=N<=10&&smallSearch(Jh,TL*0.8)Zr N>=2&&!exact){exactBudget(Jh);exactWindowDP(Jh,Y1 TL*0.25,Zv+0.45)Hv Jh.Xb>B){Hc(Jh,Vc,7,1,1e10,TL*0.2)Ue L8=0;L8<8&&Jh.Xb>B&&Zv<TL*0.18;++L8)mergeChains(Jh,Vc,0,N,1e6)Ue restart=0;Jh.Xb>B&&Zv<TL*0.96;++restart){Zo Tl=Jh;if(restart%3==1){Zh Z4&p=Qz[Zt(Qz Yl)].Xv;if(X5(p))Tl.Wt p);}budgetPhase(Tl,Vc,Y1 TL*0.96,Zv+TL*0.065)Hv Tl.Xb<Jh.Xb)Jh=Lp(Tl)Zr Jh.Xb>B)Hc(Jh,Vc,7,1+Zt(5),1e10,TL*0.96);}}Yp(Jh);{Zc mobility=0;W4)mobility+=hi[i]-lo[i]Vp cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;anneal(Jh,Vc,TL*(N<50?.962:cutoff),.7);Jh=U1?Jh:K1;if(N>=50&&!U1 Wv tm=Zv Zr Hg)net.solve(Jh,Y1 TL*.945,tm+TL*0.05));buildNetEdges()Vp preBF=U3;Ze Band w;w.apply(Jh,Vc,TL*.98)Zr Hg&&U3>preBF+Wc&&Zv<TL*.990){Jh=K1;net.solve(Jh,Y1 TL*.992,Zv+TL*0.015),Xk 0,Hg-960));}}}Zo s=U1?Jh:K1;polish(s,TL*0.994)Zr!U1&&Zv<TL){s=K1;polish(s,TL);}}Qs&out=U1?Jh.p:K1.p;string buf Qe){buf+=to_string(out[Be?Hy-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;}
