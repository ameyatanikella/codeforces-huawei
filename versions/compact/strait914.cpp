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
#define Yp bool
#define Yq offerBest
#define Yr next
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
#define Y8 sizeof(Zc)
#define Y9 Zb j=0;j
#define Xa Zb a=0;a
#define Xb cost
#define Xc ;Zc
#define Xd weight
#define Xe distance
#define Xf fraction
#define Xg IN[IP]>='0'&&IN[IP]<='9')
#define Xh right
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
#define Va rng.Yr()
#define Vb rng
#define Vc frac
#define Vd iters
#define Ve Ze Za
#define Vf Ze Zc
#define Vg 131071)
#define Vh }if(
#define Vi scale
#define Vj Zh Za
#define Vk Y5 if(
#define Vl Zb v:succ
#define Vm delta
#define Vn netEdgeTotal
#define Vo ;Za
#define Vp &65535
#define Vq applyMove(s,m)
#define Vr Zb u:pred[v]
#define Vs mask
#define Vt >>17)
#define Vu hi[v]
#define Vv smithRatio
#define Vw before
#define Vx Ya<N;i++
#define Vy Yi[v]
#define Vz Zg<char>
#define V0 coalFwd
#define V1 constexpr Zc
#define V2 m.c
#define V3 lo[v]
#define V4 x=Z3[a],y=Z3
#define V5 clamp(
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
#define Ui 1.0
#define Uj coalBwd
#define Uk units
#define Ul chain
#define Um Za Z2,Za Zw
#define Un Yn[b]-Yn[a]
#define Uo .001+38*Y0.01,Yg)
#define Up __builtin_ctz
#define Uq Z3[i
#define Ur prepareIncoming()
#define Us -0.002*rv
#define Ut Yx[b]-Yx[a]
#define Uu fullCost(p)
#define Uv invT
#define Uw accepted
#define Ux makeCandidates()
#define Uy r.Z0
#define Uz IN[IP]==
#define U0 BEST.p.Xr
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
#define Wk Z6 Yp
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
#define Wy win.X9
#define Wz k+1]
#define W0 a,b)
#define W1 s,m)
#define W2 Zc v){Zd
#define W3 i][j]
#define W4 Xb+=m.dC;s.Gi+=m.Uh)
#define W5 rebuild
#define W6 prevDepth
#define W7 costPrice
#define W8 incumbent
#define W9 candidate
#define Qa 1ULL<<
#define Qb .jobs
#define Qc Vb.uni()
#define Qd ;Yk<N;k++
#define Qe pred
#define Qf rank
#define Qg swap
#define Qh ){Za
#define Qi hi[u]
#define Qj considerRoute
#define Qk end()
#define Ql Y3.Yv
#define Qm Ui/Xk Ui,Qsum
#define Qn memcpy
#define Qo pos
#define Qp row
#define Qq coverBound
#define Qr parent
#define Qs Zh Z7>
#define Qt ;memmove(p
#define Qu v=Y3.Yr[u]
#define Qw cutoff=Xk 0.,ans.Wg-noise)-center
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
#define Ja Ze Yp
#define Jb Yb u
#define Jc m.dGi
#define Jd Zc((
#define Je m.dEi
#define Jf m.b
#define Jg O[v]
#define Jh cur
#define Ji >>19)
#define Jj alternatives(s);Ux;initQ(Zs);Ur
#define Jk pass
#define Jl gap
#define Jm edgeScale
#define Jn coin
#define Jo extension
#define Jp span
#define Jq nextMerge
#define Jr available
#define Js mustFresh
#define Jt nxtL
#define Ju Z3.data()
#define Jv s,Vb,m
#define Jw refreshValues(s);refreshBad(s)
#define Jx v=0;Y4 Xg v=v*10
#define Jy x=Z3[p1],y=Z3[p2
#define Jz Yh Xi=m.j,d=V2+1
#define J0 PREFN
#define J1 nth_element
#define J2 expandChain
#define J3 short
#define J4 netEdgeFreq
#define J5 netStrength
#define J6 job
#define J7 Ze Z7
#define J8 Zh Yh
#define J9 Zh{Zd
#define Ka lo[u]
#define Kb u,v)
#define Kc r.Yr()
#define Kd Zj Zy i=0;i
#define Ke ;Zh Zi M=0x1FFFFu;Jc=Jd n1&M)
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
#define K5 credit
#define K6 trace
#define K7 high
#define K8 unit
#define K9 generation
#define Ha minbin
#define Hb improved
#define Hc costWeight
#define Hd frontierSearch
#define He mobility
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
#define Hr Yb p1=V6,p2=V2
#define Hs V8 m Zp!propose(Jv)Ud d=Ub
#define Ht Za)Gi*0.001;E=(Za)Ei*0.001
#define Hu ;Je=Jd n1 Vt+(n2 Vt+(n3 Vt
#define Hv Je+=Jd t Vt+(z Vt)-Jd l Vt
#define Hw Wh>=0?Wh:coins[Va&4095]/Uv
#define Hx win
#define Hy )Zp
#define Hz ++Yb
#define H0 >>16
#define H1 N-1
#define H2 syncGE()
#define H3 [i])
#define H4 (branch?Xv:Zz)
#define H5 seen
#define H6 scal
#define H7 soft
#define H8 )if(
#define H9 ){Z4
#define La s.Xb
#define Lb ]Zp v<0)Yc
#define Lc Yw,RNG&r,V8&m
#define Ld ;Zi e=Zl[x][y]
#define Le J8 Xi=V2,lenA=b-a,lenB=c
#define Lf j Hz w=Xk 0,Xk LOK[j]-sh
#define Lg ANC_W
#define Lh indeg
#define Li place
#define Lj fresh
#define Lk merit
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
#define Ly -Jd o1 Vt+(o2 Vt+(o3 Vt
#define Lz Zc(PIN H3,X5(lo H3,X5(hi H3
#define L1 Zp t>Z1)Xj Za Vc=(t-Xz)
#define L2 fullGEi(Z3,s.Gi,s.Ei);s
#define L3 PIN
#define L4 ANC_BS
#define L5 DESC_BS
#define L6 placed
#define L7 listSchedule
#define L8 QG_EST
#define L9 feasibleSwap
#define Ta bid
#define Tb gammaX
#define Tc old
#define Td update
#define Te reverse
#define Tf retries
#define Tg stop
#define Th target
#define Ti closeWindows
#define Tj reflect
#define Tk stride
#define Tl touched
#define Tm attempt
#define Tn logq(G
#define To 0;Za
#define Tp V2+1
#define Tq tax[Wc
#define Tr minv[j]
#define Ts )Zf if(
#define Tt invQ[v]
#define Tu V6=a;Jf
#define Tv Ul[1]Qb
#define Tw Jf-V6,y=Tp-Jf,t Z5 Zp x
#define Tx V7(rem[v]
#define Ty w[Zx)a*n+nxt
#define Tz ;mx=Xk mx,w);sum+=w*Xd
#define T1 rev
#define T2 -Yn
#define T3 i+1
#define T4 =0;Zb
#define T5 BADA[Uy(Wq)]
#define T6 p+x,Y8*y)
#define T7 s.W5(V6,V2);
#define T8 SR[Zx)a*N+b]
#define T9 H1;i>=0;i--Jb=topo[i]
#define Ba Jc+=Jd t&Vg+(z&Vg)-Jd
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
#define Bt late
#define Bu __builtin_popcountll
#define Bv need
#define Bw begin
#define Bx earliest
#define By mustBitMask
#define Bz -Yx
#define B1 Z5 Z5
#define B2 readMilli()
#define B3 Zg<Za
#define B4 0;Zc
#define B5 indexRows()
#define B6 Yw,X8
#define B7 BESTV[a]
#define B8 sv(W0*Yg
#define B9 Zl[a][b]
#define Ca (e&Xm*Kg*Yg
#define Cb w=0;w<W;w++
#define Cc data0[i]={Zc(O H3,Lz
Yt RNG{Zu s;explicit RNG(Zu x):s(x?x:88172645463325252ULL){}Zu Yr(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Za uni(){Zd(Yr()>>11)*(Ui/9007199254740992.0)Wn Z0(Zc n){Zd Wl(((Yr()Wu*(Zu)Kt n)Wu;}};Ze Zh char*envs(Zh char*k,Zh char*d){Zh char*v=getenv(k);Zd v?v:d;}Ze Vz IN;Ze Zy IP=0;Yd readAll(){IN.U2(1<<22);Zy Wp=0 Zj;;Y6 Wp==IN Yl)IN.U2(IN Yl*2);Zy r=fread(IN.data()+Wp,1,IN Yl-Wp,stdin)Zp r==0)Xj Wp+=r;}IN.U2(Wp);IN.Zm 0);}Yd skipWs(){Y4 IN[IP]&&(Uz' '||Uz'\n'||Uz'\r'||Uz'\t'||Uz'\v'||Uz'\f'))IP++;}Ze ll Xs{skipWs();ll Jx+Ue;Zd v;}Ze Zi B2{skipWs();Zi Jx+Kt Ue;v*=1000;if(Uz'.'){IP++;Zi Vi=100;Y4 Xg{v+=Vi*Kt Ue;Vi/=10;}}Zd v;}Ve readReal(){skipWs()Vo Jx+Ue Zp Uz'.'){IP++Vo f=0.1;Y4 Xg{v+=Ue*f;f*=0.1;}}Zd v;}Vf N;Ze ll L0,B;Ze B3>Qv;Ze Zg<ll>O,L3,POUT;Ze Zg<Zi>SR;Ze Zg<Z7>>Bb,Qe;J7>lo,hi;Ve Bc,U;Z6 Zi sr Kn?0u:T8;}Ln sv Kn?Bd:(Za)(T8&0x1FFFFu)*0.001;}Ln rv Kn?Bd:(Za)(T8 Vt*0.001;}Ln logq(Za G){Zd U==0?Bd:log(Xk Bc+G,Wd));}Ve Xy=Ui;Ln dlogqFast(Za G,Za invQG,Za dG Y6 U==0)Zd Bd;if(invQG>Ui||Bc+G+dG<Ui)Zd Tn+dG)-Tn)Vo x=dG*invQG;if(x>=0.05||x<=-0.05)Zd Tn+dG)-Tn);Zd x*(Ui-x*(0.5-x*(Ui/3.0-x*0.25)));}Ln fastAccept(Za z Qh zc=z>-20.0?z:-20.0;zc=zc<Bd?zc:Bd;int32_t Qx=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Qn(&r,&Qx,sizeof r)Vo v=z>-20.0?(Za)r:Bd;Zd z>=Bd?Ui:v;}Ja Be;Ze ll anchorCost;Ze ll fullCost(Qs&p){ll ctx=0,c=anchorCost;Zb a:p){c+=L3[a]*ctx;ctx+=O[a];}Zd c;}Yd fullGEi(Qs&p,ll&Gi,ll&Ei){Gi=Ei=0;Yk+1<N;k++){Zi v=SR[Zx)Hl*N+p[Wz];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Yd fullGE(Qs&p,Za&G,Za&E){ll Gi,Ei;fullGEi(p,Gi,Ei);G=(Ht;}Ve scoreF(Qs&p Qh G,E;fullGE(p,G,E);Zd Tn)-(Za)Uu/(Za)B-0.002*E;}Ja X4(Qs&p Y6(Zc)p Yl!=N)Yc Z7>Qo(N,-1)Qd Y6 Hl<0||Hl>=N||Qo[Hl]!=-1)Yc Qo[Hl]=k;}Ye{if(Qo[u]<Ka||Qo[u]>Qi)Yc Vl[u]H8 Qo[u]>=Qo[v])Yc}Ys}Yt Data{Zc o,p;X5 e,l;};Ze Data data0 Z5;J7>topo;Vf Lg=0;Ze Zg<Zu>L4,L5;Wk isAnc Y2{Zd(L4[Zx)a*Lg+(b>>6)]>>(b&63))&1ULL;}Wk hasInter Y2{Zh Zu*da=&L5[Zx)a*Lg],*ab=&L4[Zx)b*Lg]Uf w=0;w<Lg;++w)if(da[w]&ab[w])Ys Yc}Wk Bf Y2{Zd a!=b&&!isAnc(W0&&Xk lo[a]+1,lo[b])<=Y0 hi[a]+1,hi[b])&&!hasInter(W0;}Yd propagateWindows(){Z7>Lh(N,0);Ye Vl[u])Lh[v]++;topo.clear();Z7>st;Ye if(!Lh[u])st.Zm u);Y4!st.Xr Jb=st.Hh;st.pop_back();topo.Zm u);Vl[u]H8--Lh[v]Lm)st.Ku Wn W=(N+63)/64;Lg=W;Zg<Zu>desc(Zx)N*W,0),anc(Zx)N*W,0)Uf i=T9;Vl[u]){desc[Zx)u*W+v/64]|=Qa(v%64)Uf Cb)desc[Zx)u*W+w]|=desc[Zx)v*W+w];}}Vx Yb v=topo[i];Vr){anc[Zx)v*W+u/64]|=Qa(u%64)Uf Cb)anc[Zx)v*W+w]|=anc[Zx)u*W+w];}}L4=anc;L5=desc;Z4 members=[&](Zh Zg<Zu>&bs,Zc u){Z7>out;Zb Cb){Zu x=bs[Zx)u*W+w];Y4 x Yb b=Xn(x);out.Zm w*64+b);x&=x-1;}}Zd out;}Uf round=0;round<4;round++){Yp Ko=Zr Zb i=T9;Z7>d=members(desc,u)Zp d.Xr)Zf Z7>hs;Zb v:d)hs.Zm Vu);sort(hs.Ym,hs.Qk)Xc Zz=Qi Zj Zy k=0;k<hs Yl;k++)Zz=Y0 Zz,hs[k]-Wl(k+1)Hy Zz<Qi){Qi=Zz;Ko=Hf}}Vx Yb v=topo[i];Z7>a=members(anc,v)Zp a.Xr)Zf Z7>ls;Zb u:a)ls.Zm Ka);sort(ls.rbegin(),ls.rend())Xc Zz=V3 Zj Zy k=0;k<ls Yl;k++)Zz=Xk Zz,ls[k]+Wl(k+1)Hy Zz>V3){V3=Zz;Ko=Hf}Vh!Ko)Xj}}Ja edfFrom(Zh Vz&L6,Zc Xz,Z7>*out=nullptr){Z7>Lh(N,0);Ye if(!L6[u])Vl[u])Lh[v]++;Zg<Z7>>bucket(N+1);priority_queue<Hp>,Zg<Hp>>,greater<Hp>>>ready;Z4 release=Xx v,Zc k Y6 V3<=k)ready.push({Vu,v});Y5 bucket[V3].Ku;};Ye if(!L6[u]&&Lh[u]Lm)release(u,Xz);Yz=Xz;k<N;k++){Zb v:bucket[k])ready.push({Vu,v});bucket[k].clear(Hy ready.Xr)Yc Z4[h,v]=ready.top();ready.pop(Hy h<k)Yc if(out)out->Ku Uf w:Bb[v]H8--Lh[w]Lm)release(w,k+1);}Ys}Hi Priority,class OnPick>J7>L7(Priority Bg,OnPick onPick){Z7
>Bh(N),due(N),We;Vz L6(N);Wv){Bh[v]=Qe[v]Yl;++due[Vu];}Yk<Hm Yb Yv=0,cut=k Zj;cut<N;++cut){Yv+=due[cut]Zp Yv>=cut-k+1)Xj}Zc Zz=-1,X1=k?We.Hh:-1;Za Xo=-Z8;Wv Y6 L6[v]||Bh[v]||V3>k||Vu>cut||Vu<k Ud x=Bg(X1,v)Zp x>Xo){Zz=v;Xo=x;}Vh Zz<0)Zd{};We.Zm Zz);L6[Zz]=1;--due[hi[Zz]];Vl[Zz])--Bh[v];onPick(Zz);}Zd We;}J7>Ks Zh function<Za(Zc,Zc)>&Bg){Zd L7(Bg,[]Wl{});}J7>Qy(Qs&desired){Z7>Qf(N)Qd)Qf[desired[k]]=k;Zd Ks Xx,W2-(Za)Qf[v];});}Ve L8=Ui;Ln wEdge Y2{Zd sv(W0-0.002*L8*rv(W0;}Ve Vv(W2 Jg==0?1e18:(Za)Ua/(Za)Jg;}Yt Dinic{Yt E{Zc to;Za cap;Zc T1;};Zg<Zg<E>>g;Z7>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Yu add(Zc a,Zc b,Za c){g[a].Zm{b,c,Wl g[b]Yl});g[b].Zm{a,0,Wl g[a]Yl-1});}Yp bfs(Zc s,Zc t){fill(lvl.Ym,lvl.Qk,-1);lvl[s]=0;Z7>q{s}Kd<q Yl;i++)for(Z4&e:g[q[i]]H8 e.cap>Wd&&lvl[e.to]<0){lvl[e.to]=lvl[q[i]]+1;q.Zm e.to);}Zd lvl[t]>=0;}Za dfs(Zc v,Zc t,Za f Y6 v==t)Zd f;Zb&i=it[v];i<Wl g[v]Yl;i++){E&e=g[v][i]Zp e.cap>Wd&&lvl[e.to]==lvl[v]+1 Qh d=dfs(e.to,t,Y0 f,e.cap)Hy d>Wd){e.cap-=d;g[e.to][e.T1].cap+=d;Zd d;}}}Zd 0;}Za Ky(Zc s,Zc t Qh f=0;Y4 bfs(s,t)){fill(it.Ym,it.Qk,0);Y4 Za d=dfs(s,t,1e300))f+=d;}Zd f;}Vz sourceSide(Zc s){Vz H5(g Yl,0);Z7>q{s};H5[s]=1 Kd<q Yl;i++)for(Z4&e:g[q[i]]H8 e.cap>Wd&&!H5[e.to]){H5[e.to]=1;q.Zm e.to);}Zd H5;}};J7>Bi(Zh Vz&inSet){Z7>X2(N,0);V7(inSet[v])Vr)if(inSet[u])X2[v]++;priority_queue<pair<Za,Zc>>pq;V7(inSet[v]&&!X2[v])pq.push({Vv(v),-v});Z7>out;Y4!pq.Xr Yb v=-pq.top().Xv;pq.pop();out.Ku Uf w:Bb[v]H8 inSet[w]&&--X2[w]Lm)pq.push({Vv(w),-w});}Zd out;}J7>sidneyOrder(Lo){Vz rem(N,1)Xc Kz=N;Z7>out;Y4 Kz>0&&Zv<Z1){Z7>avail;Tx){Yp ok=Hf Vr)if(rem[u]){ok=Zr Xj}if(ok)avail.Ku Wn zero=-1;Zb v:avail)if(Jg==0){zero=v;Xj}if(zero>=0){out.Zm zero);rem[zero]=0;Kz--;Zf}Zc bestV=avail[0]Uf v:avail)if(Vv(v)>Vv(bestV))bestV=v;Vz A(N,0);A[bestV]=1;Za K0=Vv(bestV),Vi=1;Tx)Vi+=Ua+K0*Jg Uf iter=0;iter<40;iter Hz s=N,t=N+1;Dinic d(N+2)Vo Qo=0;Tx Qh w=Ua-K0*Jg Zp w>0){d.add(s,v,w);Qo+=w;}Vk w<0)d.add(v,t,-w);Vr)if(rem[u])d.add(v,u,1e300);}Za f=d.Ky(s,t)Zp Qo-f<=1e-9*Vi)Xj Vz X3=d.sourceSide(s),C(N,0)Vo sp=0,so=B4 cnt=0;Tx&&X3[v]){C[v]=1;sp+=Ua;so+=Jg;cnt++;Vh!cnt||so<=0)Xj Za nl=sp/so;if(nl<=K0*(1+Wd))Xj K0=nl;A=C;}Z7>part=Bi(A)Uf v:part){out.Ku;rem[v]=0;Kz--;}Vh Kz>0)Zb v:Bi(rem))out.Ku;Zd out;}Yd jointSeeds(Zg<pair<string,Z7>>>&Qz,X8,Lo){Zg<ll>extra(N*N),initial(N);Yo++u)Wv){ll inversion=Xk 0LL,Jg*L3[u]-O[u]*Ua);extra[u*N+v]=inversion;initial[v]+=inversion;}Vj prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zj Za Z2:prices Y6 Zv>Z1)Xj Z4 loss=initial;Z4 Xo=Xx X1,W2 wEdge(X1,v)/L8-Z2*Za(loss[v])/B+0.04*Qc/N;};Z4 picked=Xx u){Wv)loss[v]-=extra[u*N+v];};Z4 We=L7(Xo,picked)Zp X4(We))Qz.Zm{"joint",Lr(We)});}}J7>assignment(Zh B3>&w,Zc n,Za sign){Vj INF=Z8;B3>u(n+1,0),v(n+1,0),minv(n+1);Z7>p(n+1,0),way(n+1,0);Vz used(n+1)Uf i=1;i<=n;i++){p[0]=i;Zc j0=0;fill(minv.Ym,minv.Qk,INF);fill(used.Ym,used.Qk,0);do{used[j0]=1;Zc i0=p[j0],j1=To Vm=INF;Vj*Qp=&w[Zx)(i0-1)*n]Uf j=1;j<=n;j++H8!used[j]Qh Jh=sign*Qp[j-1]-u[i0]-v[j]Zp Jh<Tr){Tr=Jh;way[j]=j0;Vh Tr<Vm){Vm=Tr;j1=j;}}Y9<=n;j++H8 used[j]){u[p[j]]+=Vm;v[j]-=Vm Ls Tr-=Vm;j0=j1;}Y4 p[j0]!=0);do{Zc j1=way[j0];p[j0]=p[j1];j0=j1;}Y4 j0);}Zd p;}J7>cycleCoverPath(Za&Qq Yb n=N+1;Vj FORBID=-1e7;B3>w(Zx)n*n,FORBID)Kx)Uc<N;b++Y6!Bf(W0)Zf w[Zx)a*n+b]=wEdge(W0;}Z9 v++Y6 V3==0)w[Zx)N*n+v]=0;if(Vu==H1)w[Zx)v*n+N]=0;}Z4 p=assignment(w,n,-1);Z7>nxt(n)Uf j=1;j<=n;j++)nxt[p[j]-1]=j-1;Qq=0;Xa<n;a++)Qq+=Ty[a]];Z7>cyc(n,-1
);Z4 label=[&](){fill(cyc.Ym,cyc.Qk,-1)Xc c T4 s=0;s<n;s++H8 cyc[s]<0 Yb x=s;Y4 cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;}Zd c;}Xc ncyc=label();Y4 ncyc>1 Qh Zz=-Z8;Zc ba=-1,bb=-1;Xa<n;a++Qh wa=Ty[a]]Uf b=a+1;b<n;b++H8 cyc[a]!=cyc[b]Qh g=Ty[b]]+w[Zx)b*n+nxt[a]]-wa-w[Zx)b*n+nxt[b]]Zp g>Zz){Zz=g;ba=a;bb=b;}}}Qg(nxt[ba],nxt[bb]);ncyc=label();}Z7>path;Zb x=nxt[N];x!=N;x=nxt[x])path.Zm x);Zd path;}Yt Zo{Z7>p,Qo;Zg<ll>PO,PP;ll Xb=0,Gi=0,Ei=To G=0,E=0,invQG=Ui;Yu H2{G=(Ht;invQG=(Bc+G>=Ui)?(Ui/(Bc+G)):2.0;}Yu Wt Qs&perm){p=perm;Qo.Ww,0);PO.Ww+1,0);PP.Ww+1,0);W5(0,H1);Xb=Uu;fullGEi(p,Gi,Ei);H2;}Yu W5(Zc a,Zc c){Yz=a;k<=c;k++){Qo[Hl]=k;PO[Wz=PO[k]+O[Hl];PP[Wz=PP[k]+L3[Hl];}}Za F()J9 Tn)-(Za)Xb*Xy-0.002*E Wn at(Zc k)J9(k<0||k>=N)?-1:Hl;}};Yt V8{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z6 Yu deltaBlock(Yw,V8&m Xi=V2;Zc pa=Ug(a-1),x1=Z3[a],xb=Z3[b-1],y1=Z3[b],yc=Z3[c],nc=Ug(c+1);Zi o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Ke+(n2&M)+(n3&M))-Jd o1&M)+(o2&M)+(o3&M))Hu)Ly);ll OA=Un,PA=Ut,OB=Yn[c+1]T2[b],PB=Yx[c+1]Bz[b];Kk=OB*PA-OA*PB;}Wk precedenceBlock(Le-b+1;if(lenA<=lenB){Wm)Zb y:Bb[Xu]Yb q=Yi[y]Zp q>=b&&q<=c)Yc}}Y5{Yz=b;k<=c;k++)Zb x:Qe[Xu]Yb q=Yi[x]Zp q>=a&&q<b)Yc}}Ys}Wk feasibleBlock(Le-b+1;Wm)if(k+lenB>hi[Xu])Yc Yz=b;k<=c;k++H8 k-lenA<lo[Xu])Yc Zd Y1,m);}Z6 Yu applyBlock(Yh Yb*p=Ju+V6,x=Tw<y){Qn(t,p,Y8*x)Qt,T6;Qn(p+y,t,Y8*x)Ls{Qn(t,T6 Qt+y,p,Y8*x);Qn(p,t,Y8*y);}T7}Z6 Yu deltaSwap(Yw,V8&m Hr;Zc Jy],a=Ug(p1-1),b=Z3[p1+1],c=Z3[p2-1],d=Ug(p2+1);Zi o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Ke+(n2&M)+(n3&M)+(n4&M))-Jd o1&M)+(o2&M)+(o3&M)+(o4&M))Hu+(n4 Vt)Ly+(o4 Vt);ll OM=Yn[p2]T2[p1+1],PM=Yx[p2]Bz[p1+1];Kk=(O[y]-O[x])*PM+O[y]*L3[x]+OM*L3[x]-O[x]*L3[y]-OM*L3[y];}Wk K1(J8 Hr,Jy]Uf z:Bb[x]Yb q=Yi[z]Zp q>p1&&q<=p2)Yc}Zb z:Qe[y]Yb q=Yi[z]Zp q>=p1&&q<p2)Yc}Ys}Wk L9(J8 Hr,Jy]Zp hi[x]<p2||lo[y]>p1)Yc Zd K1(W1;}Z6 Yu applySwap(Yh){Qg(Z3[V6],Z3[V2]);T7}Z6 Zc pickDist(X8 Y6 N<=1)Zd 1;Zu r=Va;Zi hi32=Kt(r Wu,lo32=Kt r;Zc lim=(lo32<3435973837u)?Y0 H1,12):(H1);Zd 1+Wl(((Zu)hi32*Kt lim)Wu;}Ze Zg<Z7>>X6;J7>PREF,J0;Ve res Z5,Ta Z5,Xd B1,Q0,bPrice,Tb;Vf Wf;Ve tax B1,toll;Ze ll prof B1;Vf lowP Z5,highP Z5;Yd slotPrices(){Yf Yb l=0,n=0;ll a Z5;V7(u!=v Y6 isAnc(Kb||Vu<=Ka)++l;Vk!isAnc(v,u)&&V3<Qi)a[n++]=Jg*L3[u]-O[u]*Ua;}sort(a,a+n);ll*p=prof[u];p[l]=0;Yk<n;++k)p[l+Wz=p[l+k]+a[k]Xc x=lowP[u]=Xk l,Ka),y=highP[u]=Y0 l+n,Qi);ll Bj=*min_element(p+x,p+y+1);Yz=x;k<=y;k++)Hl-=Bj;}Ye Z9 v Hz l=Xk lowP[u],lowP[v]-1),r=Y0 highP[u],highP[v]-1)Zp l>r){Tq=1e5;Zf}Z4 f=Xx k){Zd prof[u][k]+prof[v][Wz;};Y4 l<r Yb m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Y5 r=m;}Tq=Xy*f(l);}}Yd K2(Za t){Q0=.72;bPrice=.55;Tb=.48;Wf=4;Yo++u)Wv)Xd[Wc=Bf(Kb?sv(Kb*t-Kv(Kb-toll*Tq:-1e9;Zb Jk=0;Jk<Wf;++Jk){U1 Qh Zz=-1e6,Xv=Zz;Y9<N;++j Qh q=Jk%2?Xd[j][i]-res[j]:Xd[W3-Ta[j]Zp q>Zz)Xv=Zz,Zz=q;Vk q>Xv)Xv=q;Vh Xv<-10)Xv=Zz<-10?0:Zz;Za&x=Jk%2?Ta[i]:res[i];x=.55*x+.45*(bPrice*Xv+(1-bPrice)*Zz);}}}Yd alternatives(Yw){Zb Jk=0;Jk<2;++Jk){U1 Qh Zz=-1e6;Y9<N;++j Y6 Yi[Jk%2?i:j]==1+Yi[Jk%2?j:i]Ud q=Jk%2?Xd[j][i]-res[j]:Xd[W3-Ta[j];Zz=Xk q,Zz);Vh Zz<-10 Ud&x=Jk%2?Ta[i]:res[i];x=(x+Zz)*.5;}}}Yd Ux{X6.Ww,{});Xa<N;++a H9&Qp=X6[a];Uc<N;++b)if(Bf(W0)Qp.Zm b)Xc Yv=Y0 24,Zc(Qp Yl));partial_sort(Qp.Ym,Qp.Ym+Yv,Qp.Qk,Xx x,Zc y){Zd Xd[a][x]-Q0*Ta[x]>Xd[a][y]-Q0*Ta[y];});Qp.U2(Yv);}PREF.assign(Zx)N*24,0);J0.Ww,0);Xa<N;++a){J0[a]=Wl X6[a]Yl;Bk(X6[a].Ym,X6[a].Qk,PREF.Ym+Zx)a*
24);}}Yt LinkHistory{Zc Yr Z5[16];Zq char pool Z5[16][16],options Z5[16];Yu B5{Vx)Y9<Yv;j Hz n=0;Yk<Yv;k++H8 Yr[i][k]>=0&&Yr[i][k]!=Yr[W3)pool[W3[n++]=k;options[W3=n;}}Zc alternative(Zc i,Zc j,Zq seed Yb n=options[W3;Zd n?pool[W3[(seed*n)>>8]:j Wn Yv=0,slot=0;Yu save(Yw){U1)Yr[Uq]][slot]=Ug(T3);slot=(slot+1)&15;Yv=Y0 Yv+1,16);B5;}};Ze LinkHistory Y3;Vf V0 Z5,Uj Z5;Vf Bl Z5,active Z5,na;Vf rare,activeP;Ve conf,Q1;Yd updateCoalitions(B6 Y6 N<4)Zd;Ve ev Z5,tmp Z5;Ya+1<N;++i Yb a=Uq],b=Uq+1];ev[i]=B8 Us(W0 Xc freq=0;Y9<Ql;j++)freq+=Y3.Yr[a][j]==b;Bl[a]=freq;ev[i]+=conf*(Kg+40*Yg)*freq/16.;tmp[i]=ev[i];}na=0;Bl[Z3.Hh]=0;Y9<N;j++H8 Bl[j]<rare)active[na++]=j;Zc qidx=((H1)*58)/100;J1(tmp,tmp+qidx,tmp+(H1))Vo thr=tmp[qidx]Xc Xz=0;U1 Y6 T3==N||ev[i]<thr||i-Xz+1>=16||!Zt(16)){Yz=Xz;k<=i;++k){V0[Xu]=i-k+1;Uj[Xu]=k-Xz+1;}Xz=T3;}}}Vf BADA Z5,Wq=0;Ve BESTV Z5;Yd refreshBad(Yw){Ze pair<Za,Zc>Wg Z5;Zc n=0;Yk+1<Hm Yb a=Xu,b=Z3[Wz Vo v=B8 Us(W0;Wg[n++]={v-Xk v,B7)-Tb*Ta[b],a};}Wq=Xk 1,Y0 n,N/10));J1(Wg,Wg+Wq-1,Wg+n);Ya<Wq;++i)BADA[i]=Wg[i].Xv;}Ja propose(B6,V8&m,Zq Zs=0){Zu r0=Va;Zi b0=Kt(r0 Wu,b1=Kt r0;if(N>=5&&b0<(Zs?3650722201u:2018634629u)Yb x=Wl(((Zu)b1*Kt N)Wu,y;{V9 xb=Yi[BADA[((b1 H0)*Kt Wq)H0]],msk=-Wl((Wq!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}V9 px=Z3[x];Zh Zi cs=Y0 Zs?Zs:24u,Kt J0[px]);Zu r1=Va Xc prefDir=0;if(Zs&&Ql>=4&&(r1 Wu<1073741824u Yb v=Y3.Yr[px][Zt(Ql)Lb y=Vy;}Vk!cs||Kt(r1 Wu<687194767u)y=Wl(((Zu)Kt r1*Kt N)Wu;Y5{Zi k1=1u+Kt(((Zu)Kt r1*cs)Wu Xc entry=PREF[Zx)px*24+Zt(Wl k1)];y=Yi[entry&0xFFFF];prefDir=entry H0;Vh Km Zu r2=Va Xc glim=(Zs||Kt(r2 Wu<2576980378u)?Y0 6,N):N;Zc Jl=1+Wl(((Zu)Kt r2*Kt glim)Wu;Zh Yp lt=x<y;Yp sd=(r2&1ULL)!=0;if(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zp Zs&&((r2>>42)&7ULL)<3ULL Yb clen=sd?V0[Z3[y]]:Uj[px];Jl=clen Wn a1=sd?x+1:Xk 0,x-Jl+1),b1p=sd?y:x+1,c1=sd?Y0 H1,y+Jl-1):y-1;Zc b2=sd?Y0 x,y+Jl):Xk y+1,x-Jl+1);Xw=0;V6=lt?a1:y;Jf=lt?b1p:b2;V2=lt?c1:x;Wo;Ys}if(N>=3&&b1<1073741824u Yb p1=Zt(N),d=1+pickDist(Vb),p2=p1+d;if(p2>=N)Yc Xw=1;V6=p1;V2=p2;Jf=-1;deltaSwap(W1;Ys}Zi rl=Kt(Va Wu Xc Wp=1+(rl>=2362232013u)+(rl>=3435973837u)Zp rl>=3951369912u)Wp=4+Zt(5)Xc d=pickDist(Vb),i=Zt(N);Zh Yp fw=(Va&1ULL)!=0;Xw=0;V6=fw?i:i-d;Jf=fw?i+Wp:i;V2=fw?i+Wp+d-1:i+Wp-1;if(V6<0||Jf<=V6||V2<Jf||V2>=N)Yc Wo;Ys}Wk four(B6,V8&m,Zc Yy,Zc bias){Zu r=Va Xc x=Zt(N),y Zp(r&7)<2&&Wq)x=Yi[BADA[Zt(Wq)]]Xc u=Z3[x]Zp(r&24)&&J0[u])y=Yi[PREF[24*u+Zt(1+Zt(Y0 12,J0[u])))]Vp];Vk(r&32)&&Ql>=4 Yb Qu[Zt(Ql)Lb y=Vy Ls y=Zt(N)Zp Km Zc a=Y0 x+1,y),c=Xk x+1,y)Xc p=1+Zt(Yy),q=1+Zt(Yy)Zp(r&192)Lm)p=V0[Z3[y]],q=Uj[u]Zp((r>>12)&15)<(Zq)bias)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q Ls b=a+p,d=c+q;if(a<0||b>=c||d>N)Yc Xw=2;Tu=b;V2=d-1;m.j=c;Z4 cross=Lx Yb x=Ug(i-1),y=Ug(j-1),v=Ug(i),w=Ug(j);Zi l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);Ba l&Vg+(h&Vg);Hv+(h Vt);};cross(a,c);cross(b,d);Kk=(Yn[d]T2[b])*(Yx[c]Bz[a])-(Yx[d]Bz[b])*(Yn[c]T2[a]);Ys}Wk fourPrec(Zh Jz;Wm)Vl[Xu]H8 Vy>=b&&Vy<d)Yc Yz=c;k<d;k++)Zb v:Qe[Xu]H8 Vy>=b&&Vy<c)Yc Ys}Wk fourFeas(Zh Jz;Wm)if(k+d-b>hi[Xu])Yc Yz=c;k<d;k++H8 k+a-c<lo[Xu])Lp step=d-c-(b-a)Zp step)Yz=b;k<c;k++H8 k+step<lo[Xu]||k+step>hi[Xu])Yc Zd fourPrec(W1;}Yd fourApply(Jz;Zc temp Z5;Z4 p=Ju;Bk(p+a,p+b,temp);Bk(p+c,p+d,Hq)Qt+a+(d-c),p+b,(c-b)*Y8);Bk(temp,Hq,p+d-(b-a));Bk(Hq,Hq+(d-c),p+a);s.W5(a,d-1);}Wk Q2(J8){Zd Xw==2?fourFeas(W1:Xw==0?feasibleBlock(W1:L9(W1;}Z6 Yu applyMove(Yh Y6 Xw==2)fourApply(W1;Vk Xw==0)applyBlock(W1;Y5 applySwap(W1;
s.W4;}Ln deltaF(J8,Zc phase,Za Z2=Ui Y6 phase==0)Zd-(Za)Kk*Xy;Vj v=dlogqFast(s.G,Yg,(Za)Jc*0.001)-Z2*(Za)Kk*Xy-(Za)Je*2e-6;Zd(La+Kk>B&&Kk>0)?-Z8:v;}Ve estimateT0(B6,Zc phase Qh sum=B4 cnt T4 it=0;it<4000&&cnt<600;it++){Hs,phase)Zp d<0&&isfinite(d)){sum+=-d;cnt++;}}Zd cnt?(sum/cnt)/0.9:1e-6;}Ze Zo K3;Ve U3=-Z8;Ja Q3;Yd Yq(Yw Y6 Q3)Zd;if(La>B)Zd;Za f=s.F(Hy f>U3){U3=f;K3=s;}}Yd budgetPhase(Zk,X8,Lo){Zo Bm=s;Za T0=estimateT0(s,Vb,0),T=T0,Uv=Ui/T,Xz=Zv Zj long it=0;La>B;it++Y6(it&255)Lm Qh t=Zv L1/Xk 1e-9,Z1-Xz);T=T0*pow(1e-4,Vc);Uv=Ui/T;}Hs,0)Zp d<0&&Qc>=fastAccept(d*Uv)Ts!Q2(W1)Zf Vq Zp La<Bm.Xb)Bm=s;}s=Lr(Bm);}Yt Zn{Ze V1 X7=1000000;Yp U4=Zr Zc X9=0,Y7 Z5={},D Z5,U5 Z5;alignas(32)X5 LOK[528],HIK[528],Xd[528];Yu adjust(Yw){Yk<Hm Yb&w=U5[Xu];w=V5 w+(D[k]?2:-1),4,20);}Wt s);Yk<Hm)Y7[Wz=Y7[k]+D[k];X9=Y7[N];}Vf Xe(Zc v,Zc k){Zd Xk{0,V3-k,k-Vu});}Yu refresh(Yw,Zc k Yb v=Xu;LOK[k]=V3-k;HIK[k]=k-Vu;Xd[k]=U5[v];D[k]=Xd[k]*Xe(v,k);}Yu Wt Yw){Yk<Hm)Lt,k)Wn Vw(Zh V8&m)J9 X9?Y7[Tp]-Y7[V6]:0;}Hi Reject>Yp run(Zc Q4,Zc to,Zc sh,Zc&Xp,Reject&U6)Zh{Zb j0=Q4;j0<=to;j0+=16 Yb mx=0,sum=0;if(j0+15<=to){Zb j=j0;j<j0+16;Lf,HIK[j]+sh))Tz[j];}}Y5{Zb j=j0;j<=to;Lf,HIK[j]+sh))Tz[j];}Vh mx>8)Yc Xp+=sum;if(U6(Xp))Yc}Ys}Hi Reject>Zc Vm(J8,Zc Tc,Reject U6)Zh{if(U4)Zd 0;V9 a=V6,b=Jf,c=V2;if(Xw==2 Yb j=m.j,d=c+1,z=-Tc Zp!run(a,b-1,d-b,z,U6)||!run(j,c,a-j,z,U6)||!run(b,j-1,d-j-b+a,z,U6))Zd X7;Zd z;Vh Xw Yb V4[c],u=Xe(x,c),v=Xe(y,a)Zp Xk Kb>8)Zd X7;Zd Xd[a]*u+Xd[c]*v-D[a]-D[c]Wn Xp=-Tc;if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)Zd X7 Zp!run(a,b-1,c-b+1,Xp,U6)||!run(b,c,a-b,Xp,U6))Zd X7;Zd Xp;}Yu Td(J8,Zc Xp Y6 U4)Zd;V9 was=X9;X9+=Xp;V9 a=V6,c=V2;if(Xw==1){Lt,a);Lt,c)Ls Yz=a;k<=c;++k)Lt,k)Zp X9){Yz=was?a:0;k<=(was?c:H1);++k)Y7[Wz=Y7[k]+D[k]Zp was&&Xp)Yz=c+2;k<=N;k++)Y7[k]+=Xp;}}};Ve rent;Ze Vj blend=0.253,alive=1.29,valuePrice=1.16;Ze Vj drop=2.4;Yd rerank(Yw,Zc u Yb i=Kl,Yv=To r=1./(Uo)Vo Wg[24],Vi=0.002+100.0*Yg;Zc*Qp=PREF.data()+24*u;Zb v:X6[u]Yb j=Vy,p=Ug(j-1)Vo join=sv(Kb*Yg Us(Kb,lost=sv(p,v)*Yg Us(p,v)Xc dv=Wx(v,i+(i<j)),du=Wx(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yn[j]T2[T3],pm=Yx[j]Bz[T3];dCv=Jg*pm-Ua*om;dCu=om*L3[u]-pm*O[u]Ls{ll om1=Yn[T3]T2[j+1],pm1=Yx[T3]Bz[j+1],om2=Yn[i]T2[j],pm2=Yx[i]Bz[j];dCv=om1*Ua-pm1*Jg;dCu=O[u]*pm2-L3[u]*om2;}Za penV=Vi*Y0 0.5,0.06*dv)+V5 0.65*Za(dCv)*Xy,-0.5*Vi,2.0*Vi)Vo penU=Vi*Y0 0.5,0.06*du)+V5 0.65*Za(dCu)*Xy,-0.5*Vi,2.0*Vi)Xc entry=((penV<=penU?2:1)<<16)|v;Za forgone=p<0?0:lost-res[p]Vo Xo=join-rent*Tq-Tb*forgone-(1-Tb)*Ta[v]*Q0-Y0 penV,penU)-Vi*(0.25*abs(i-j)/N)Zp p>=0)Xo-=Q1*Vi*(Bl[p]/16.0)Zp v==X6[u].X0())Xo+=.35*Vi;Za z=join*r,reg=z-(Ta[v]+res[u])*r,di=abs(T3-j),fee=r*Tq Vo pu=dCu*(r*Xy),pv=dCv*(r*Xy)Vo Li=V5 Y0 pu+.1*du,pv+.1*dv),-1.,3.)Vo Hx=.29*Y0 8.,.2*Y0 du,dv))-.74*Y0 1.,.2*du)-.54*Y0 1.,.2*dv)Vo Lj=1.9*z+3.02*reg-1.16*Xk 0.,reg)-1.18*forgone*r-1.37*Y0 1.,fee);Lj+=Hx-.4*Y0 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X6[u].X0());Lj-=alive*(p>=0?Bl[p]/16.:0.);Lj-=valuePrice*(.39*V5 pu,-1.,3.)+.25*V5 pv,-1.,3.)-.24*V5 Y0 pu,pv),-1.,2.)+.71*Li+.51*V5 Li,0.,2.));Xo=(1.-blend)*Xo*(r*4.9)+blend*Lj-drop*(T3==j)Xc k=Yv++;Y4 k&&Wg[k-1]<Xo){Wg[k]=Wg[k-1];Qp[k]=Qp[k-1];--k;}Wg[k]=Xo;Qp[k]=entry;}}Ve initialExtraPrice(Yw Qh sum=Bd;Wv)sum+=abs(Za(Jg)*Yx[N]-Za(Ua)*Yn[N])*Xy;Zd V5 0.003*N/(sum+0.1),0.45,4.0);}Vf tableQ Z5[32],slotsQ[25][32];Ze Zi Zl B1;Yd fillQ(Zc u,Zq sh Yb cs=Y0 sh,(Zq)J0[u]);Ya<32;++i Yb h=slotsQ[cs][i];Lw[i]=cs?PREF[u*24+h]:u;}}Yd initQ
(Zq sh){Ya<=N;i++)Zl[i][N]=Zl[N][i]=0;Yz=1;k<=24;++k Qh prob=0,g=B4 j T4 i=1;i<=k;++i)g+=Ui/i;Ya<k;++i){prob+=g/k;g-=Ui/(T3);Y4 j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Yo++u){fillQ(u,sh);Wv)Zl[Wc=(sr(Kb&Vg+((sr(Kb Vt<<19);}}Vf oldP=2,GAP=6,coalP=3;Wk quick(B6,V8&m){Zu r=Va Xc u=Jd Zu(Zi(r))*N)Wu Zp Zc(r>>Kf(r H0 Vp)*na)H0];Vk(r&3)Lm&&Wq)u=BADA[((r H0 Vp)*Wq)H0]Xc id=0,x=Kl,e=Lw[(r>>35)&31]Xc v=e Vp;if(Jd r>>47)&7)<oldP&&Ql>=4){id=((r>>56)*Ql)>>8;Qu[id]Zp v<0||Ug(x+1)==v){id=Y3.alternative(u,id,(r>>4)&255);Qu[id Lb}e=v Wn y=Vy Zp Km Yp X2=x<y;Yp X3=((e H0)&&((r>>40)&3))?Yp(e Vt:Yp(r>>42&1)Xc Jl=1+Jd(r>>50 Vp)*GAP)>>14)Zp Jd r>>43)&7)<coalP)Jl=X3?V0[v]:Uj[u];{if(X3?(x+Zc(X2)<V3-8||x+Zc(X2)>Vu+8):(y-Zc(X2)<Ka-8||y-Zc(X2)>Qi+8))Yc Vh!(e H0)&&oldP>Zc(r>>47&7)&&Ql>=4 Yb ref=id;Jl=1;if(X3){Y4 y+Jl<N&&Y3.Yr[Z3[y+Jl-1]][ref]==Z3[y+Jl])++Jl Ls{Y4 x>=Jl&&Y3.Yr[Z3[x-Jl]][ref]==Z3[x+1-Jl])++Jl;}}Zc z=X3?y+Jl:x+1-Jl;Zc a=V6=X2?Y0 x+1,Xk 0,z)):y;Zc b=Jf=X2?(X3?y:x+1):Y0 x,Xk y+1,z))Xc c=X2?Xk y,Y0 N,z)):x+1;V2=c-1;Zc i=a?Z3[a-1]:N,j=Z3[b-1],k=Z3[c-1],A=Z3[a],D=Z3[b],C=c==N?N:Z3[c];Zi g=Zl[i][D]+Zl[j][C]+Zl[k][A],h=Zl[i][A]+Zl[j][D]+Zl[k][C];Jc=Zc(g&Xm-Zc(h&Xm;Je=Zc(g Ji-Zc(h Ji;Kk=(Yn[c]T2[b])*(Ut)-(Yx[c]Bz[b])*(Un);Ys}Vf crossed Z5[6],xc Z5,scan;Ve term,Jm;Ze X5 Lk B1;Z6 Zc Bn(Yw,Zc a,Zc c Jb=Z3[a-1],v=Z3[c-1],V4[c];Zd Lk[u][y]+Lk[v][x]-Lk[u][x]-Lk[v][y];}Yd pairCuts(Yw,Zc u Yb a=Kl+1,n=0,k[6]Zp a<N)Zb z=0;z<J0[u];z Hz b=Yi[PREF[24*u+z]Vp]Xc d=abs(b-a)Zp!b||d<2 Xt v=Z3[b-1],V4[b]Xc A=Wx(x,b)+Wx(y,a)Xc B=Wx(u,b-1)+Wx(v,a-1)Xc g=Bn(s,W0-Zc(term*28000*(Za(d)/N+.16*Y0 9,Y0 A,B)))Hy n>=6&&g<=k[5]Xt t=Y0 n,5);Y4 t&&k[t-1]<g)k[t]=k[t-1],Hn[t]=Hn[t-1],--t;k[t]=g;Hn[t]=y;n=Y0 6,n+1);}xc[u]=n;}Wk braid(Lc,Zc Yy,Zc bias Jb=Uy(N),x=Kl+1 Zp!xc[u]||x>=N)Lp y=Yi[Hn[Uy(1+Uy(xc[u]))]]Zp x>y)Qg(x,y)Zp!x||x+1>=y)Lp a=0,b=0,c=0,d=To Zz=-1e99;Y9<scan;j++){Zu w=Kc Xc i=1+Jd(w Wu*Yy)Wu Xc k=(w&15)<(Zq)bias?i:1+Jd(w>>8 Vp)*Yy)H0)Xc A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zp!A||A<0||B>=C||D>=N Xt f=w&16?Bn(s,A,C):Bn(s,B,D);ll Xb=(Yn[D]T2[B])*(Yx[C]Bz[A])-(Yx[D]Bz[B])*(Yn[C]T2[A])Vo q=f-Xb*Jm;if(q>Zz)Zz=q,a=A,b=B,c=C,d=D,Kk=Xb;Vh!a)Yc Xw=2;Tu=b;V2=d-1;m.j=c;Z4 add=Lx Yb x=Uq-1],y=Z3[j-1],v=Uq],w=Z3[j];Zi l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);Ba l&Vg+(h&Vg);Hv+(h Vt);};add(a,c);add(b,d);Ys}Ve coins[4096];Vf multiK,nShift;Wk fan(Lc,Za Uv,Za Z2,Za slack,Za&Wh){Zu a=Kc,b=Kc Xc u=Jd Zu(Zi(a))*N)Wu Zp Zc(a>>Kf(a H0 Vp)*na)H0];Vk!(a&3)&&Wq)u=BADA[((a H0 Vp)*Wq)H0]Xc i=Kl+1,e=Lw[a>>35&31],v=e Vp;if(Zc(a>>46&7)<oldP&&Ql>=4){Qu[(a>>56)*Ql>>8 Lb e=v Wn j=Vy Zp i==j||i-1==j)Yc Yp X3=e H0&&(a>>40&3)?Yp(e Vt:Yp(a>>42&1)Zp X3?Wx(v,i-(i>j))>8:Wx(u,j-(i<=j))>8)Lp x=i==N?N:Uq],y=!j?N:Z3[j-1];ll q=Yn[j]T2[i],p=Yx[j]Bz[i]Vo P=Xy*Z2*p,Q=Xy*Z2*q;Zc Jl=Zc(a>>43&7)<coalP?(X3?V0[v]:Uj[u]):1+Jd(a>>50)*nShift)>>14)Xc mn=i<j?(X3?j+1:0):j+1,mx=i<j?(X3?N:i-1):i-1;if(mn>mx)Lp k=X3?Y0 mx,j+Jl):Xk mn,i-Jl);Zi l=Zl[Wc,h=Zl[u][x]+Zl[y][v];Vj Vi=Yg*Kg;Za th=1/Uv,Zz=B4 kept=-1;Zb t=0;t<multiK;t Hz w=k+(X3?t:-t)Zp w>mx||w<mn)w=X3?mn+t-1:mx-t+1;if(w<mn||w>mx)Xj Zc o=w?Z3[w-1]:N,d=w<N?Z3[w]:N;Zi ge=l+Zl[y][d]+Zl[o][x],Tc=h+Zl[o][d]Xc dg=Zc(ge&Xm-Zc(Tc&Xm,dr=Zc(ge Ji-Zc(Tc Ji Vo Jn=coins[b&4095]*th;Za z=slack+dg*Vi-dr*2e-6-(Yn[w]T2 H3*P+(Yx[w]Bz H3*Q+Jn;if(z>Zz){Zz=z;Wh=Jn;kept=w;Jc=dg;Je=dr;Xj}b>>=12;Vh kept<0)Yc k=kept;V6=Y0{i,j,k});V2=Xk{i,j,k})-1;Jf=i+j+k-V6-V2-1;Kk=(Yn[k]T2 H3*p-(Yx[k]Bz H3*q;Ys}Vf maxBlock,extendC
;Ja lift(Yh,Zn&w,Za Jn,Um,RNG&r Xi=Tp;Yp Xh=b-a<c-b;if(Y0 b-a,c-b)>4||c-a<3)Yc Zu keep[8]={};Z4&Qp=Xh?L5:L4;Z4 add=Xx v H9*p=&Qp[Lg*v]Uf z=0;z<Lg;z++)keep[z]|=p[z];}Xc l=Xh?b:a,h=Xh?c:b;Yz=Xh?a:b;k<(Xh?b:c);k++)add(Xu)Xc p Z5,t Z5,n=0,f=0;Yp spread=extendC&&Uy(16)<extendC;Zc Q5=-1;Zb d=0;d<h-l;d Hz k=Xh?l+d:h-d-1,x=Xu;Yp force=keep[x>>6]>>(x&63)&1 Zp!force&&spread&&k==Q5){force=Hf add(x);Vh force Y6 n>=maxBlock)Yc t[n++]=x;if(spread&&((Xh?V0[x]:Uj[x])>1))Q5=k+(Xh?1:-1)Ls p[a+f++]=x;Vh!n||!f)Yc if(Xh){Bk(Lu+a,Lu+b,p+a+f);Bk(t,t+n,p+c-n)Ls{Te(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Bk(Lu+b,Lu+c,p+a+n)Wn dg=0,de=0,Vm=-w.Vw(m),u=Ug(a-1),v=u;ll po=Yn[a],dc T4 i=a;i<=c;i Hz x=i==c?Ug(c):p[i],y=Ug(i);Zi j=sr(u,x),k=sr(v,y);dg+=Zc(j&Vg-Zc(k&Vg;de+=Zc(j Vt-Zc(k Vt;u=x;v=y;if(i==c)Xj Zc d=Wx(x,i)Zp d>8)Yc Vm+=d*w.U5[x];dc+=(po-Yn[Yi[x]])*L3[x];po+=O[x];Vh La+dc>B||dg*Kg*Yg-de*2e-6-Z2*dc*Xy+Jn<=Zw*Vm)Yc Bk(p+a,p+c,Lu+a);s.W5(a,c-1);La+=dc;s.Gi+=dg;s.Ei+=de;s.H2;w.Td(s,m,Vm);Ys}Ve Bo[65536],therm,baseNoise;Vf lenG,keepG;Ja heatBath(Lc,Za Uv,Um,Za&Wh Yb a=(Wq&&Uy(4)Lm)?(Yi[T5]+1)%N:Uy(N)Xc Wp=Y0 N-a,Uy(16)<keepG?V0[Z3[a]]:1+Uy(lenG))Xc b=a+Wp,V4[b-1],lo0=0,hi0=N-Wp;Zb i=a;i<b;i++Jb=Uq];lo0=Xk lo0,Ka-i+a);hi0=Y0 hi0,Qi-i+a)Uf v:Qe[u]H8 Vy<a)lo0=Xk lo0,Vy+1);Vl[u]H8 Vy>=b)hi0=Y0 hi0,Vy-Wp);Vh lo0>hi0)Lp l=Ug(a-1),h=Ug(b);Z4 Xo=Lx){Zi z=sr(i,j);Zd Zc(z&Vg*Yg*Kg-Zc(z Vt*2.e-6;}Vo Q0=Z2*Xy*(Ut),beta0=Z2*Xy*(Un)Vo c0=Xo(l,x)+Xo(y,h)-Xo(l,h)-Q0*Yn[a]+beta0*Yx[a];Zq Vs=Kc Vp;Za T=therm/Uv,ss=B4 Qo=-1;Za Zz=c0+T*baseNoise*Bo[Kc Vp]-Y0 2.e-3,Zw*8);Yz=lo0;k<=hi0+Wp;k++Y6(k>=a&&k<=b)||(k<a?k:k-Wp)<lo0||(k<a?k:k-Wp)>hi0 Xt i=Ug(k-1),j=Ug(k)Vo z=Xo(i,x)+Xo(y,j)-Xo(i,j)-Q0*Yn[k]+beta0*Yx[k]Vo nx=Bo[(Vs+k)Vp]*T;if(z+nx>Zz)Zz=z+nx,Qo=k,ss=nx;Vh Qo<0)Yc V6=Y0 a,Qo);V2=Xk b,Qo)-1;Jf=Qo<a?a:b;Wo;Wh=Xk 0.,ss);Ys}Vf invK,invQ Z5[12],nr Z5;Yd Ur{Z9 v Hz n=To Qf[12];Ye{if(Xd[Wc<-1e6 Ud x=Xd[Wc-Q0*res[u]Xc t=Y0 11,n)Zp n==12&&x<=Qf[11])Zf Y4 t&&x>Qf[t-1])Qf[t]=Qf[t-1],Tt[t]=Tt[t-1],t--;Qf[t]=x;Tt[t]=u;n=Y0 12,n+1);}nr[v]=n;}}Vf layers;Ve K4,Jo,recovery;Ve weightR,limitR,pruneR,H6;Ze array<ll,3>oldKey[24];Vf W6;Vf tick,Bp;Ve caution;Vf dead B1;Vf nextK,stepK;Z6 Yu turn(Kw,Zh V8&m,Zc Xp Y6 w.U4){Vq;Zd Wn*p=Ju+V6,x=Tw<y){Qn(t,p,Y8*x)Qt,T6;Qn(p+y,t,Y8*x)Ls{Qn(t,T6 Qt+y,p,Y8*x);Qn(p,t,Y8*y)Wn was=w.X9;w.X9+=Xp;Zc Xz=was?w.Y7[V6]:0;ll o=Yn[V6],r=Yx[V6];Yz=V6;k<=V2;k Hz v=Xu;Z4&z=data0[v];Vy=k;Yn[Wz=o+=z.o;Yx[Wz=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Xd[k]=w.U5[v];w.D[k]=b*Xk 0,Xk l,h));w.Y7[Wz=Xz+=w.D[k];Vh w.X9 Y6!was)fill(w.Y7+1,w.Y7+V6+1,0)Zp!was)fill(w.Y7+V2+2,w.Y7+N+1,Xz);Vk Xp)Yz=V2+2;k<=N;k++)w.Y7[k]+=Xp;}s.W4;}Ja J2;Vf Tf;Ve jitterR;Ze RNG twist(235893);Ja Ll(Kw,Zh V8&m,Za room,Um,Zc Wf Y6 Wf==W6)Tf=J2?3:1;Zc Tc=w.Vw(m);oldKey[Wf]={La,s.Gi,s.Ei};Z4 no=[]Wl{Yc}Xc v=w.Vm(s,m,Tc,no)Zp v==w.X7)Yc turn(s,w,m,v);room-=v*Zw;Zc cuts[3]={V6,V6+Tp-Jf,Tp}Xc g=-1;Za low=1e5;Yz:cuts)if(k&&k<N Yb x=Z3[k-1],y=Xu Ld Vo z=Ca-.002*((e Ji*Kg)-res[x]-Ta[y]Zp z<low)g=k,low=z;Vh g>0 Jb=Z3[g-1],v=Z3[g]Xc limit=Y0 J0[u],stepK)Xc n=Y0 invK,nr[v])Vo Zz=Wf?-Jo:0.,remain=To Bq=Wf?-Jo-limitR*H6:0.;Za ceiling=Wf?pruneR*H6:0.;V8 more,backup;Zc arg1=N,arg2=N;Zh Yp branch=Wf&&Tf;Za Xv=Zz,K5=0.;Zc Jp=limit+n;Zc trials=Jp?nextK:B4 z0=0,Wp=1;Zc a0=Z3[g-1],b0=Z3[g];Zi Tc=Zl[a0][b0]Uf t=0;t<trials;t+=2 Yb z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;Zc i=g,j=g;if(z<limit)j=Yi[PREF[u*24
+z]Vp];Y5 i=Yi[Tt[z-limit]]+1;Zc Jl=Wp Zp++z0==Jp)z0=0,++Wp;if(i==j||i==j+1 Xt a=Y0 i,j),b=Xk i,j)Xc xi=i==g?a0:Uq-1],yi=i==g?b0:i==N?N:Uq],xj=j==g?a0:j?Z3[j-1]:N,yj=j==g?b0:Z3[j];Zi one=Zl[xi][yj],two=Tc+(i==g?Zl[xj][yj]:Zl[xi][yi]);ll po=Yn[i],pp=Yx[i],O2=Yn[j]-po,P2=Yx[j]-pp;Zc k0=i>j?Xk a+1,b-Jl):Xk 0,a-Jl),k1=i>j?Y0 b-1,a+Jl):Y0 N,b+Jl)Uf X3=0;X3<2;X3 Hz k=X3?k1:k0;if(k==a||k==b)Zf V8 h;Zc L=h.a=Y0 a,k),D=Xk b,k),C=h.b=a+b+k-L-D;h.c=D-1;if(L==V6&&D-1==V2&&C==cuts[1]Ts!w.U4&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8)Xt xk=k?Z3[k-1]:N,yk=k<N?Xu:N;Zi A=one+Zl[xj][yk]+Zl[xk][yi],Z=two+Zl[xk][yk];h.dGi=Zc(A&Xm-Zc(Z&Xm;h.dEi=Zc(A Ji-Zc(Z Ji;h.dC=(Yn[k]-po)*P2-(Yx[k]-pp)*O2;Za rem=room+h.dGi*Kg*Yg-Kp*h.dEi-h.dC*Z2*Xy;Zc d=w.Vw(h)Zp rem+Zw*d<=Bq Xt p=w.Vm(s,h,d,Xx z){Zd rem<=Zw*z+Bq;}Hy p==w.X7||rem<=Zw*p+Bq Ud Kh=room+deltaF(s,h,1,Z2)Vo Ki=Kh-Zw*p;if(Ki<=Bq)Zf array<ll,3>Wg{La+h.dC,s.Gi+h.dGi,s.Ei+h.dEi}Xc ix=Wf;Y4 ix<=W6&&oldKey[ix]!=Wg)ix++Zp ix<=W6 Ts Ki>0 Y6!Y1,h))Zf turn(s,w,h,p);Ys}{Z4 weak=Xx x,Zc y Y6 x==N||y==N)Zd 0.;Za q=res[x]+Ta[y]Ld;Zd q-Ca+.002*((e Ji*Kg);}Vo opt=Xk{weak(xi,yj),weak(xj,yk),weak(xk,yi)});Ki+=Y0 ceiling,weightR*opt)Zp Wf&&jitterR)Ki-=jitterR*(twist.Yr()>>48)Zp Ki<=H4 Xt x=Z3[L],y=Z3[D-1]Zp tick-dead[x][y]<Bp)Ki-=caution*H6;if(Ki<=H4||!Y1,h)Ts Ki>Zz Y6 branch)backup=more,Xv=Zz,K5=remain;Zz=Ki;more=h;remain=Kh;arg1=x;arg2=y;}Vk h.a!=more.a||h.b!=more.b||h.c!=more.c){backup=h;Xv=Ki;K5=Kh;}Bq=Xk Bq,H4-ceiling);}}Vh more.b Y6 Ll(s,w,more,remain,Lv,Wf-1))Ys dead[arg1][arg2]=tick;if(backup.b&&Tf){--Tf;if(Ll(s,w,backup,K5,Lv,Wf-1))Ys}}}V8 inv;inv.a=V6;inv.c=V2;inv.b=cuts[1];inv.dC=-Kk;inv.dGi=-Jc;inv.dEi=-Je;turn(s,w,inv,-v);Yc}Yt Survival{Zc H5=0,n Z5,X1 Z5;Yu Td(Yw){++H5 Qd Jb=Xu,v=Ug(k+1)Zp n[u]&&X1[u]==v)n[u]++;Y5 n[u]=1,X1[u]=v;}}Za strength Y2 J9 n[a]&&X1[a]==b?Y0 1.,Za(n[a])/Xk H5,1)):0.;}}U7;Yt Trellis{using U64=Zu;Ze V1 M=3841,H=8192,K=12288,J=4096;Yt Arc{J3 v,Q5;};Yt Front{Zc tail,Yr;Za score;};Yt Set{U64 Wg;Zc head;ll U8;U64 sig;};Yt Map{Set Wr[M+1]Xc Yv=B4 Qp[H]={};X5 Ws[4][J],Yr[4][M+1];Yu Wt){Yv=0;memset(Qp,0,sizeof(Qp));memset(Ws,0,sizeof Ws)Wn slot(U64 x){Zq g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Y4 Qp[g]&&Wr[Qp[g]].Wg!=x)g=(g+1)&(H-1);Zd g Wn add(U64 x,U64 sig=0 Yb&i=Qp[slot(x)]Zp!i){i=++Yv;Wr[i]={x,-1,0,sig};Uc<4;b++H9&w=Ws[b][(sig>>(b*12))&(J-1)];Yr[b][i]=w;w=i;}}Zd i;}}tables[2];Front line[2][K];Arc choice Z5[K];X5 p[M]Z5;U64 Wg[512],Qx[M],tag Z5,K6[M]Xc n=B4 Br=3840;Za Xz=0.283,Yr=Xz;Trellis(){RNG r(93979)Uf z=0;z<512;z++){Wg[z]=(Kc&~511ull)|z;if(z<505)tag[z]=Kc&~(U64(J-1)<<((z&3)*12));}}Yu save(Yw,Za Vc Y6 Vc<Yr||n>=Br||n>=M-1)Zd;copy_n(Ju,N,p[n++]);Yr+=(.985-Xz)/Br;}Yu solve(Zk,Za Tg,Zc U9=0,Za Z2=1.){copy_n(Ju,N,p[n])Xc r=n+1-U9;Wa(Qx,r,0);Wa(K6,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->Wt);x->Wr[x->add(0)].head=0;u[0]={N,-1,0}Vo Wi=Yg*Kg;Za Zz=Wd;Zc end=-1,idx=-1;Za Wh=0;Z4 w=[&]Y2{Zi h=B9;Zd(h&Xm*Wi-(h Ji*Kp;}Xc by[M]Qd Y6!(k&3)&&Zv>Tg)Xj y->Wt);Y9<r;j Hz v=p[j+U9][k];Qx[j]^=Wg[v];K6[j]^=tag[v];by[j]=y->add(Qx[j],K6[j])Wn q=B4 ref=Xu,Q1=k?Z3[k-1]:N;Wh+=w(Q1,ref)T2[k]*L3[ref]*Xy*Z2;Zb h=1;h<=x->Yv;h++){Set&Q4=x->Wr[h]Zp Q4.head<0)Zf Uc<4;b++)Zb t=y->Ws[b][(Q4.sig>>(12*b))&(J-1)];t;t=y->Yr[b][t]){U64 Xp=Q4.Wg^y->Wr[t].Wg;Zc z=Xp&511 Zp(z&3)!=b||z>=N||Xp!=Wg[z]||lo[z]>k||hi[z]<k Ud Kh=-1e30;Zc arg T4 i=Q4.head;i>=0;i=u[i].Yr Qh f=u[i].score+w(u[i].tail,z)Zp f>Kh)Kh=f,arg=i;}Kh-=Q4.U8*L3[z]*Xy
*Z2;Set&to=y->Wr[t];to.U8=Q4.U8+O[z]Zp q>=K)Zf choice[k][q]={(J3)z,(J3)arg};v[q]={z,to.head,Kh};to.head=q;if(t==by[r-1]Yb X1=k+1<N?Z3[Wz:N;Za f=Kh-Wh+w(z,X1)-w(ref,X1)Zp f>Zz)Zz=f,end=k,idx=q;}++q;}Vh!q)Xj Qg(Kb;Qg(x,y);Vh end<0)Zd;Z4 ans=Z3;Yz=end;k>=0;k--H9 a=choice[k][idx];idx=a.Q5;ans[k]=a.v;Vh X4(ans)&&scoreF(ans)>s.F()+Wd Y6 fullCost(ans)<=B)s.Wt ans),Yj Vk Z2<2.5&&Zv<Tg)solve(s,Tg,U9,Z2==1.?1.5:2.5);}}};Ze Trellis net;Yt Flow{Zu known Z5[8]={};X5 Q5 Z5={},Li Z5={}Xc periods=To turn=1.,nov=1.,response=1.,switched=-1.;Yu observe(Yw,Za Xf Yb dif=0,add=0,dist=0 Qd Jb=Xu,v=k==H1?N:Z3[Wz;Zu&Qp=known[u][v/64],h=Qa(v&63);dif+=v!=Q5[u];add+=!(Qp&h);Qp|=h;dist+=Y0 12,abs(Li[u]-k));Li[u]=k;Q5[u]=v;Vh++periods==1)Zd;Za z=dif+.03*N;turn+=.2*(Za(dif)/N-turn);nov+=.2*(add/z-nov)Vo movement=V5 dist/(9.*z)-(1.23-.46*Xf),-.55,.55);response=exp(0.5625*movement)Vo detect=nov;if(switched<0&&Xf<K4&&Xf>=.18&&detect<0.07){switched=Xf;K4=Xf;}}}Ky;Yt Pivot{Zc mode=1,extent=12,outer=5;Zc every=2048,bias=5;Za heat=.35,Xz=.28;Yt Option{ll Xb;Za Wg;Zc cut,Ki,risk,Xp;};Yt List{Option a[16]Xc n,edge;Yu put(Option q Yb j=n++;Y4 j&&a[j-1].Wg<q.Wg)a[j]=a[j-1],--j;a[j]=q;}};Yt Pick{V8 m;Zc mid=0,Xp=To Xo=0,Wg=0;};Ve jitter(Za amp,Zq seed,Zc u,W2 amp*Bo[((seed^Zq(u*509+v))*0x9e3779b9u)H0];}Yp choose(Yw,Zh Zn&w,Zc h,Um,Za Jn,Za scatter,Zq seed,Pick&ans){List X2[41],Xh[41]Xc sizes[2]={};Vj Wi=Yg*Kg;Zh Yp clean=Bc+s.G>=1.;V9 f=Z3[h-1],t=Z3[h];Zq Bj=Zl[f][t]Uf X3=0;X3<2;X3 Hz n=X3?N-h:h;Z4 groups=X3?Xh:X2;Zb Q6=0;Q6<=Y0 n-1,extent);Q6 Hz i=X3?h+Q6:h-Q6;Zc u=X3?Uq]:Uq-1]Zp Wx(u,h-1+X3)>8||(!Q6&&mode==2))Zf Z4&q=groups[sizes[X3]];q.n=0;q.edge=u Zp!Q6)q.put({0,0,h,0,0,0});Y5 Zb Wp=1;Wp<=Y0 n-Q6,outer);Wp Hz c=X3?i+Wp:i-Wp;V8 m;V6=X3?h:c;Jf=i;V2=(X3?c:h)-1 Zp!Y1,m))Xj Zc Xp=w.Vm(s,m,w.Vw(m),[]Wl{Yc}Hy Xp==w.X7 Xt p=c?Z3[c-1]:N,d=c<N?Z3[c]:N;Zq Tc=Zl[p][d]+Zl[Uq-1]][Uq]];Zq Lj=X3?Zl[p][t]+Zl[Uq-1]][d]:Zl[p][Uq]]+Zl[f][d]Xc g=Zc(Lj&Xm-Zc(Tc&Xm,r=Zc(Lj Ji-Zc(Tc Ji;ll money=(Yn[Tp]T2 H3*(Yx[i]Bz[V6])-(Yx[Tp]Bz H3*(Yn[i]T2[V6]);q.put({money,g*Wi-r*Kp-money*Z2*Xy-Xp*Zw,c,g,r,Xp});Vh q.n)++sizes[X3];}}Xa<sizes[0];a++)Uc<sizes[1];b++H9&x=X2[a];Z4&y=Xh[b]Xc u=x.edge,v=y.edge Zp(u==f&&v==t)||(mode==3&&u!=f&&v!=t))Zf Zq e=Zl[Wc Xc g=Zc(e&Xm-Zc(Bj&Xm,r=Zc(e Ji-Zc(Bj Ji Vo center=g*Wi-r*Kp+Jn;Za noise=jitter(scatter,seed,Kb Vo Qw-1.e-12;Ya<x.n;i++H9&l=x.a[i]Zp clean&&l.Wg+y.a[0].Wg<cutoff)Xj Y9<y.n;j++H9&z=y.a[j]Zp clean&&l.Wg+z.Wg<cutoff)Xj V8 m;V6=l.cut;V2=z.cut-1;Jf=Kl+1;m.j=Vy;Jc=g+l.Ki+z.Ki;Je=r+l.risk+z.risk;Kk=l.Xb+z.Xb;Zc Xp=l.Xp+z.Xp;Za d=Ub,1,Z2)-Zw*Xp;if(d+Jn<=0 Ud X9=d+Jn+noise;if(X9>ans.Wg)ans={m,h,Xp,d,X9},Qw-1.e-12;}}}Zd ans.mid!=0;}Yd apply(Kw,Zh Pick&ans H9&m=ans.m;Zc h=ans.mid;Z4 b=Lu Zp Jf<h)rotate(b+V6,b+Jf,b+h)Zp m.j>h)rotate(b+h,b+m.j,b+Tp);T7 s.W4;w.Td(s,m,ans.Xp);}Yp drive(Kw,RNG&r,Za Uv,Um Yb h=1+Uy(H1)Zp Wq&&Uy(8)<bias)h=Y0 H1,Yi[T5]+1);Pick a;Zq seed=Kc Zp!choose(s,w,h,Lv,coins[seed&4095]/Uv,heat/Uv,seed,a))Yc apply(s,w,a)Zp!w.X9)Yj Ys}};Yd refreshValues(Yw){Xa<N;++a){B7=-1e9;Zb c:X6[a])B7=Xk B7,sv(a,c)*Yg Us(a,c)-Tb*Ta[c]);}}Yd mirror(Kw,Zq Zs){Be=!Be;Qg(O,L3);Qg(Qe,Bb);Qg(L4,L5);Te(topo.Ym,topo.Qk);Vx Yb l=lo[i];lo[i]=H1-hi[i];hi[i]=H1-l;Cc};Qg(res[i],Ta H3;xc[i]=0;Y9<i;j++){Qg(SR[i*N+j],SR[j*N+i]);Qg(Lk[W3,Lk[j]H3;Qg(tax[W3,tax[j]H3;Qg(Xd[W3,Xd[j]H3;Qg(dead[W3,dead[j]H3;}}Zb t=0;t<Ql;t Hz a Z5;Wa(a,N,-1);Yf Yb Qu[t]Zp v>=0)a[v]=u;}Ye Y3.Yr[u][t]=a[u];}Y3.B5;Z4
flip=[&](Zo&x){Te(x.p.Ym,x.p.Qk);x.W5(0,H1);};Qg(V0,Uj)Zp U7.H5){Survival tmp{};tmp.H5=U7.H5;Wa(tmp.X1,N,-1)Kx Yb b=U7.X1[a]Zp b>=0)tmp.X1[b]=a,tmp.n[b]=U7.n[a];}U7=tmp;Vh Ky.periods Yb Tc Z5;Wa(Tc,N,N)Kx){Tc[Ky.Q5[a]]=a;Ky.Li[a]=H1-Ky.Li[a];}copy_n(Tc,N,Ky.Q5)Kx){Ky.known[a][N/64]&=~(Qa(N%64));Uc<a;b++H9&x=Ky.known[a][b/64];Z4&y=Ky.known[b][a/64]Zp((x>>(b%64))^(y>>(a%64)))&1)x^=Qa(b%64),y^=Qa(a%64);}}}flip(s);flip(K3);w.Wt s)Qd)w.Y7[Wz=w.Y7[k]+w.D[k];Ya<Hj;i++)Te(net.p[i],net.p[i]+N)Xc lower Z5,upper Z5;Yf Yb a=Ka,b=Qi Uf v:Qe[u])a=Xk a,Vy+1);Vl[u])b=Y0 b,Vy-1);lower[u]=a;upper[u]=b;}Vj local=.47,dis=.65,Xb=.72;Ye V7(Xd[Wc>-100. Yb i=Kl,j=Vy;Z4 penalty=Xx a,Zc k,Zc d Yb Qo=k-(d<k)Vo charge=Za((Yn[k]T2[d])*L3[a]-(Yx[k]Bz[d])*O[a])*Xy;Zc Jl=Xk 0,Xk lower[a]-Qo,Qo-upper[a]));Zd Xb*V5 charge,-.4*H6,2.*H6)+dis*H6*Y0 1.,.24*Jl);}Vo fee=Y0 penalty(u,j,i),penalty(v,T3,j));Xd[Wc=sv(Kb*Yg-Kv(Kb-.075*Tq-local*(fee+H6*.55*abs(i-j)/N);}Jj;Jw;}Ze V1 archEvery=32,archLen=5;Ze constexpr Za archStart=.29,archHeat=1.3;Ja arch(Kw,RNG&r,Za Uv,Um Jb=Uy(N)Zp Wq&&Uy(3)Lm)u=T5 Xc v=Lw[Uy(32)]Vp;if(Uy(3)Lm&&nr[u]){v=u;u=Tt[Uy(Y0 nr[v],5))]Wn b=Kl+1,c=Vy Zp b+2>c)Lp l=Y0 b,1+Uy(archLen)),q=Y0 N-c,1+Uy(archLen)Hy Uy(2))l=Uj[u]Zp Uy(2))q=V0[v]Xc a=b-l,d=c+q;if(a<0||d>N)Lp lo0=Xk{b+1,Ka-4,V3-5}),hi0=Y0{c-1,Qi+6,Vu+5}Hy hi0<lo0)Yc ll L=Un,R=Yn[d]T2[c],P=Ut,Q=Yx[d]Bz[c]Xc V4[d-1],i=a?Z3[a-1]:N,j=d==N?N:Z3[d],f=Z3[b],t=Z3[c-1];Zq add=Zl[i][f]+Zl[t][j]+Zl[Wc;Zq sub=Zl[i][x]+Zl[u][f]+Zl[t][v]+Zl[y][j]Vo temp=archHeat/Uv;Za Zz=0;Pivot::Pick ans;Zb h=lo0;h<=hi0;h Hz k=Z3[h-1],z=Z3[h];Zq A=add+Zl[k][x]+Zl[y][z],B0=sub+Zl[k][z];V8 m;Tu=b;m.j=c;V2=d-1;Jc=Zc(A&Xm-Zc(B0&Xm;Je=Zc(A Ji-Zc(B0 Ji;Kk=(Yn[h]T2[b])*P-(Yx[h]Bz[b])*L+(Yx[c]Bz[h])*R-(Yn[c]T2[h])*Q;Za K5=coins[Kc&4095]*temp;Za raw=Jc*Yg*Kg-Je*2.e-6-Kk*Z2*Xy+K5;if(raw+Zw*w.Vw(m)<=Zz)Zf V8 p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;Z4 no=[]Wl{Yc}Xc X2=w.Vm(s,p,w.Vw(p),no)Zp X2==w.X7 Xt Xh=w.Vm(s,p2,w.Vw(p2),no)Zp Xh==w.X7 Ud Xp=Ub,1,Z2)+K5-Zw*(X2+Xh)Zp Xp<=Zz||!Y1,p)||!Y1,p2))Zf Zz=Xp;ans={m,h,X2+Xh,Xp,Xp};Vh!ans.mid)Yc Pivot::apply(s,w,ans)Zp!w.X9)Yj Ys}Yt Drift{J3 lag[32]Z5;Zc at=To ema=-1;Za observe(Yw,Zc n,Za goal,Zc Ko,Za Th,Za Q0 Yb different=0,index=at++%n;Vx Jb=Uq],v=Ug(T3);different+=lag[index][u]!=v;lag[index][u]=v;Vh at<=n)Zd 1.;Za Bs=(different+.05*N)/(Ko+.05*N)Vo ref=(N*(1.-exp(-Th*8192*n*.46/N))+.05*N)/(goal+.05*N)Vo rel=V5 Bs/ref,.35,2.5)Zp ema<0)ema=rel;ema+=.17*(rel-ema);Zd pow(ema,Q0);}}drift;Yd anneal(Zk,X8,Lo,Za heat=Ui,Za mu0=Bd Y6 heat>.5&&N>=50)K2(Qm+s.G));Vj curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;V9 mode=1,Yy=4,bias=6;Vj factor=2.09,initprice=0.71,pEnd=0.747;scan=2;term=.6;Za qq=1./L8;Jm=29000/(qq*100+.002);U1){xc[i]=0;Y9<N;++j)Lk[W3=Zc(Jm*(qq*sv(i,j)-Kv(i,j)));}Jm*=Xy;Vj live=0.874,kept=1.4,rho=.27,K0=.05;Za ema=-1;Zc hist Z5;Vx)hist[Uq]]=Ug(T3);V9 chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Za&d:Bo Qh u=(Zt(1048576)+.5)/1048576.;d=-log(-log(u));}weightR=.9;limitR=.5;pruneR=.7;H6=Uo;layers=7;recovery=2.18;nextK=30;stepK=5;K4=.34;Vj grantW=0.76,gateW=1,radiusW=1.5;V9 freq=8;caution=.6;Bp=17;Vj lose=2.52;invK=stepK;if(invK&&N>=50)Ur Vo Xf=0;Vj ramp=lose*1.875,pivot=.018;V9 liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Ya<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP=5;conf=1.5;Q1=.06;rent=.05;Zh Yp adapt=N>=20,Xq=heat>0.5;if(Xq){Ql=Y3.slot=0
;Wa(V0,N,1);Wa(Uj,N,1);}Za Vi=0.001+38.0*Y0 0.01,Yg)Vo T0=adapt?Vi*(Xq?0.38:0.135):heat*estimateT0(s,Vb,1)Vo Tend=adapt?Vi*0.055:T0*1e-4;Za Uv=Ui/T0,adj=Bd;long X1=To Xz=Zv,invDur=Ui/Xk 1e-9,Z1-Xz);Yj long Uw=0,Vd=0;Zn Hx;Zo peak;Za K7=-Z8;Zc arcs=0 Zj Zh Z4&Qp:Bb)arcs+=Zc(Qp Yl);Zh Zq Zs=N<50?0u:(4*arcs<N?6:13);V9 fq=15-mode;if(Zs)initQ(Zs);Yp H7=Hk&&La<=B;if(H7){Wa(Hx.U5,N,4);Hx.Wt s);Hx.U4=Hf Ye if(Ka||Qi!=H1)Hx.U4=Zr}Za control=Ui;Zc Wj=0;Vj extra=(Hk)?initialExtraPrice(s):Bd;Za Zw=Bd,Z2=Ui;Z4 Ti=[&](){H7=false Zp!Wy)Zd;Z4 p=Qy(Z3)Zp X4(p)&&Uu<=B)s.Wt p);Y5 s=K3;Wy=0;Yj}Vo Jq=.625;Za Tj=.45;Za wave=.34,wake=B4 pairA Z5,pairB Z5,paid Z5,np=0;Z4 clearWave=[&](Y6!Q3)Zd;Ya<np;i Hz a=pairA[i],b=pairB[i];SR[a*N+b]-=Zq(paid H3<<17;B9-=Zq(paid H3<<19;}Q3=Zr np=0;L2.syncGE(Hy!Wy)Yj};constexpr Za sens=.92,goalTune=1.1,startLag=.28;V1 tau=15;Ze Pivot dual;RNG pivotRng(Vb.s^0xabb195c18ULL)Zj;;Vd++Y6(Vd&255)Lm Qh t=Zv;tick=1+Bp+Zc(Vd>>10)L1*invDur;Xf=Vc;if(Q3&&(Vc>=wake||Vc>=Tj||Vc>=Jq||Vc>=.965))clearWave(Hy H7&&!Q3&&Vc>=wave&&Vc<.925&&Vc+.01<Tj&&Vc+.009<Jq){wave=Vc+.036;wake=Vc+.007;Zc amount=V5 Zc(1.8e6/Uv),60,520);Yz=1;k<N;k Hz a=Z3[k-1],b=Xu Zp Bl[a]<8||pivotRng.Z0(10)Ud loss=res[a]+Ta[b]-B8+Kv(W0 Zp loss<-.55*H6)Zf pairA[np]=a;pairB[np]=b;paid[np++]=amount;SR[a*N+b]+=Zq(amount)<<17;B9+=Zq(amount)<<19;}Q3=Hf L2.H2;Vh H7&&Vc>=Tj&&Vc<.956&&!(Vd&16383)){Tj+=.25;mirror(s,Hx,Zs);K7=-1e20;Z4 invert=[](Z4 Qp Yb Q5 Z5;Wa(Q5,N,-1);Vx)if(Qp[i]>=0)Q5[Qp[i]]=i;copy_n(Q5,N,Qp);};invert(hist);Yk<Y0 tau,drift.at);k++)invert(drift.lag[k]);Vh H7&&Vc>=archStart&&!(Vd&(archEvery-1)))Y9<Xk 1,256/archEvery);j++)Uw+=arch(s,Hx,Vb,Uv,Lv)Zp H7&&dual.mode&&Vc>=dual.Xz&&Vc<.982&&!(Vd&(dual.every-1))&&dual.drive(s,Hx,pivotRng,Uv,Lv))++Uw;if(Hk&&Vc>=.08+U7.H5*.15)U7.Td(s)Zp Hk&&!(Vd&16383))Ky.observe(s,Vc)Zp Hk Y6!Hj&&Vc>=net.Yr){K2(Yg);Jj;}net.save(s,Vc);Vh Hk&&Vc>=Jq&&Vc<.975&&!U0){Jq+=.085;Zo b=K3;Za f=U3;net.solve(b,Z1,Xk 0,Hj-960)Hy U3>f+Wd&&U3-s.F()+Zw*Wy>(Z2-1)*(K3.Xb-La)*Xy){s=K3;if(H7){Wy=0;Hx.Wt s);}}Vh N>=20&&(Vd&16383)Lm Y6!Vd||(Vd&Vg==0)Jw;Vh Zs Y6(Vd&8191)Lm)updateCoalitions(s,Vb)Zp Xq&&(Vd&4095)Lm Qh f=s.F(Hy f>K7){peak=s;K7=f;Vh(Vd&Vg==0){Y3.save(peak);K7=-Z8;}Vh(Vd&511)Lm Jb=Jd Vd>>8)%N);rerank(s,u);rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,Zs);fillQ((u+1)%N,Zs);Vh Xq)Z2=Ui+initprice*extra*Xk Bd,Ui-Vc/pEnd);Vk mu0>Bd)Z2=Ui+mu0*Xk Bd,Ui-1.2*Vc);Vh H7 Qh u=Vc/stopsoft;if(u>=Ui)Ti();Y5{if(Vd&&!Wy)++Wj;if(Vd&&(Vd&8191)Lm){control=V5 control*exp(.10*(CH*.18-Wj/32.0)),.04,4.0);Wj=0 Zp!Hx.U4&&(Vd Vp)Lm)Hx.adjust(s);}Zw=Vi*.075*.25*control*pow(2.0/.075,u*u);}Vh adapt&&Vd&&(Vd&8191)Lm Qh rate=(Uw-X1)/8192.0;Za decay=Zs&&Xq?fade:0.01;Za Th=factor*(Zs?1.2:Ui)*(Xq?0.019:0.003)*pow(decay,Vc*(1+curve*(1-Vc))*cooldown)Xc changes=0;Vx Yb&h=hist[Uq]],v=Ug(T3);changes+=h!=v;h=v;}Za goal=N*(1-exp(-kept*Th*8192/N))Vo Bs=changes/(goal+.02)Zp Hk){Bs*=Ky.response;if(Vc>=startLag)Bs*=goalTune*drift.observe(s,tau,goal,changes,Th,sens);Vh ema<0)ema=Bs;ema+=(Bs-ema)*rho;Za step=V5-K0*log(.025+live*ema+(1-live)*rate/(Th+1e-6)),-.06,.06);adj=V5 adj+step,-1.8,Ui);X1=Uw;}Uv=Ui/(T0*pow(Tend/T0,Vc)*exp(adj));}Jo=recovery/Uv;if(J2&&Xf>=K4){Yp Bt=Xf>.57;layers=Bt?16:8;Jo*=Bt?1.6:1.12;jitterR=.14*H6/65536;}V8 m;Za Wh=-1;if(Zs&&Vd%GRate==0 Y6!heatBath(Jv,Uv,Z2,H7?Zw:0,Wh))Zf}Vk Zs&&(Vb.s>>60)<(Zq)mode Y6!((Vb.s&7)?braid(Jv,Yy,bias):four(Jv,Yy,bias)))Zf}Vk Zs&&Jd Vb.s>>60))<
mode+fq Y6 Wl(Vb.s>>48&15)<chance Y6!fan(Jv,Uv,Lv*Y0 10,Wy),Wh))Zf}Vk!quick(Jv))Zf}Vk!propose(Jv,Zs)Ud d=Ub,1,Z2)Zp H7 Yb Tc=Hx.Vw(m)Vo Jn=Hw;Z4 rescue=[&](Za bump Y6 Xw||Xf<pivot)Zd;Za grant=Jn*(lose+Xf*Xf*ramp)Zp Xf>=K4+.01&&d+grant<=bump&&Jd Vb.s>>34)&15)<freq Y6 d+grant+radiusW*H6<=bump)Zd;Z4 loss=[&]Y2{if(a<0||b>=N)Zd 0.;Zc V4[b]Ld;Zd res[x]+Ta[y]-Ca+(e Ji*Kp;}Vo opt=Xk{loss(V6-1,Jf),loss(V2,V6),loss(Jf-1,Tp)});grant=gateW*grant+grantW*opt;Vh d+grant>bump&&Y1,m)){W6=Xf>=K4?layers:0;if(Ll(s,Hx,m,d+Jn,Lv,W6)){++Uw Zp!Wy)Yj}}}Zp d+Jn+Zw*Tc<=0){rescue(0);Zf}Z4 U6=Xx x){Zd d+Jn<=Zw*x;}Xc Xp=Hx.Vm(s,m,Tc,U6)Zp Xp==Zn::X7||U6(Xp)Y6!Xw&&Xf>=pivot Yb z0=Z3[V6],z1=Z3[Jf]Xc pay=Hx.U4?0:Hx.Xd[V6]*Hx.Xe(z0,V6+Tp-Jf)+Hx.Xd[Jf]*Hx.Xe(z1,V6);rescue(Zw*(pay-Tc));}Zf Vh!(Xw==2?fourPrec(W1:Xw?K1(W1:Y1,m))Y6!Xw&&Zc(Vb.s>>50&15)<liftR&&lift(s,m,Hx,Jn,Lv,Vb)){Uw++Zp!Wy)Yj}Zf Vh!Xw)turn(s,Hx,m,Xp);Y5{Vq;Hx.Td(s,m,Xp);}}Y5{if(d<0&&d+(Hw)<=0 Ts!Q2(W1)Zf Vq;}Uw++Zp!Wy&&(d>0||H7||Z2!=Ui)&&La<=B)Yj}clearWave();Ti();Yj Wq=0;}Ze uint16_t J4 B1;Vf Vn=0;Yd buildNetEdges(Y6!Hj){Vn=0;Zd;}U1)memset(J4[i],0,sizeof(uint16_t)*N)Uf r=0;r<Hj;++r){Zh X5*Qp=net.p[r];Yk+1<Hm)J4[Qp[k]][Qp[Wz]++;}Vn=Hj;}Ln J5 Y2{if(a<0||b<0||a>=N||b>=N||!Vn)Zd Bd;Zd Y0 Ui,Za(J4[a][b])/Vn);}Yt Band{using U64=Zu;Yt Kj{U64 a,b;Kj operator&(Kj x)J9{a&x.a,b&x.b};}Kj operator|(Kj x)J9{a|x.a,b|x.b};}Yu mark(Zc k){(k<64?a:b)|=Qa(k&63);}Yu del(Zc k){(k<64?a:b)&=~(Qa(k&63))Wn Ws()J9 a?Xn(a):64+Xn(b)Wn pop(Y6 a Yb i=Xn(a);a&=a-1;Zd i Wn i=Xn(b)+64;b&=b-1;Zd i;}Yp has(Zc k)J9((k<64?a:b)>>(k&63))&1 Wn Yv()J9 Bu(a)+Bu(b);}operator Yp()J9 a||b;}};Ze Kj Y7(Zc i){Zd{i<64?(Qa i)-1:Hg,i<=64?0ULL:(Qa(i-64))-1};}Ze V1 M=128,H=1<<16,W=1024,K=24;Yt Job{Zc at,to,early,Bt,Q4,X1,Wp,Z1;ll o,p;Kj Qe,pref;};Yt Line{Kj rem,due;Zc tm,X1;Zq hash;Za Xo;};Yt Ed{Za raw,f;Zq code;Zc src;J3 J6;};Yt Back{J3 father,J6;}Xc Yy=244,degree=15,Jp=112,cap=6;Za W7=1.;Za fee=0.188,noise=.044,alpha0=.24,disp=.12;Zc cutbin[W*(K+8)]Vo margin=.11,bins=126;Za noise0[4096]Vo wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Z5={}Xc tries=5,land=2;Za breadth=1.04,capRange=.6,wide=1.4;Hp>select(B6 Yb n=Y0{N,126,Jp/2+Zt(Jp)}Hy Qc>=chance Yb Xz=Zt(N-n+1)Zp Zt(5)Lm)Xz=Zt(2)?0:N-n;Wa(brk,N,1);Zd{Xz,Xz+n}Wn Yv=Y0 land,(n+10)/11)Vo K8=Uo,cash Z5,Kh Z5;Zc Kq Z5,center[2]Xc X2=N,Xh T4 i=1;i<N;i Hz a=Uq-1],b=Uq]Vo ev=B8-Kv(W0;cash[i]=(ev-grip*(res[a]+Ta[b]))/K8+mix*(Vn?J5(W0:U7.strength(W0);Kq[i-1]=i;}cash[0]=.5;Za g=1.e6;Zc Ws=Zt(N),Xv=Zt(N)Uf r=0;r<tries;r Hz i=1+Zt(H1),a=Uq-1]Xc num=Y0 J0[a],14)Zp!num Xt u=X6[a][Zt(num)]Xc j=Kl Zp!j||abs(j-i)<n/6||abs(j-i)>capRange*N Ud b=cash[i]+cash[j]+(res[a]+Ta[u]-sv(a,u)*Yg+Kv(a,u))/K8;if(b<g)Ws=i,Xv=j,g=b;}center[0]=Ws;center[1]=Xv;Za fuzz=wobble*(.5+Qc)Vo w=wide*Y0 N,Xk n,Zc(n*(1+Qc))))Uf i=1;i<N;++i Yb d=N;Y9<Yv;j++)d=Y0 d,abs(i-center[j]))Vo z=(d*Yv-.42*n)/w;Za near=z;Kh[i]=near+breadth*cash[i]-fuzz*Bo[Va Vp];brk[i-1]=0;}J1(Kq,Kq+n-1,Kq+H1,[&]Y2{Zd Kh[a]<Kh[b];});Yk<n-1;k Hz i=Kq[k];X2=Y0 i,X2);Xh=Xk i,Xh);brk[i-1]=1;}X2=Xk 0,X2-1);Xh=Y0 N,Xh+1)Zp X2<n/6)X2=0;if(N-Xh<n/6)Xh=N;Zd{X2,Xh}Wn K9=0,tab[H]={},loc[H],own Z5,Q7[M],Uk;Zq Wg[M]Vo Xo[M][M],share[M],Q1[M],Wi,K8;ll po[M],pp[M]Xc pi[M];Job J6[M];Ed pool[W*(K+8)];Line X0[W],after[W];Back route[M][W];Band(){RNG gen(212733)Zj Z4&x:Wg)x=gen.Yr();}Za w Y2 Zh{Zi e=B9;Zd(e&Xm*Wi-(e Ji*Kp;}Yu prepare(B6,Zc l,Zc r,Yp T1){K8=Uo;Wi=Yg*Kg;Zc m=0;Wa(own,N,-1)Uf i=l;i<r;Yb j=T3;Y4
j<r&&!brk[j-1])++j;Job&z=J6[m++];z.at=i;z.to=j;i=j;}Uk=m;if(T1)Te(J6,J6+m);po[0]=pp[0]=pi[0]=0;Ya<m;i++H9&z=J6[i]Xc a=z.at,b=z.to;Zc low=0,K7=N;Wm Jb=Xu;own[u]=i;low=Xk low,Ka-k+a);K7=Y0 K7,Qi-k+a);}z.Wp=b-a;z.early=T1?r-K7-z.Wp:low-l;z.Bt=T1?r-low-z.Wp:K7-l;z.o=Un;z.p=Ut Zp T1)Qg(z.o,z.p);z.Q4=Z3[T1?b-1:a];z.X1=Z3[T1?a:b-1];po[T3]=po[i]+z.o;pp[T3]=pp[i]+z.p;pi[T3]=pi[i]+z.Wp;Q7[i]=i;}sort(Q7,Q7+m,Lx){Zd J6[i].Bt<J6[j].Bt;});Ya<m;i++)J6[Q7[i]].Z1=i;Zc Vw=l?Z3[l-1]:N,Yr=r<N?Z3[r]:N;J6[m].X1=T1?Yr:Vw;J6[m].Q4=T1?Vw:Yr;Z4 arc=[&]Y2{Zd T1?w(b,a):w(W0;};Xa<=m;a++Jb=J6[a].X1,b=a==m?0:a+1,v=J6[b].Q4;Za z=arc(Kb;Q1[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(T1?Ta[u]-res[v]:res[u]-Ta[v]))+alpha0*(T1?Ta[u]:res[u]));}Ya<=m;i++){Job&d=J6[i];d.pref={};d.Qe={}Zp i<m)Yz=d.at;k<d.to;k Hz v=Xu;Zb a:(T1?Bb[v]:Qe[v])H8 own[a]>=0&&own[a]!=i)d.Qe.mark(own[a]);}Za Qf[K]Xc nn=0,ind[K]Xc k=i==m?0:T3;Y9<=m;j++Qh Vm=arc(d.X1,J6[j].Q4)-Q1[j]+share[j?j-1:m]-share[i];Xo[W3=Vm/K8;if(Vn&&j!=m&&j!=i&&j!=k Qh ns=T1?J5(J6[j].Q4,d.X1):J5(d.X1,J6[j].Q4)Zp ns>0.01)Vm+=0.12*K8*ns;Vh j==m||j==i||j==k Ud z=Vm-disp*K8*(.014*abs(pi[k]-pi[j])+.2*Y0 4,Xk{0,J6[j].early-pi[k],pi[k]-J6[j].Bt}))Hy nn==degree&&Qf[nn-1]>=z Xt t=Y0 nn,degree-1);Y4 t&&Qf[t-1]<z)Qf[t]=Qf[t-1],ind[t]=ind[t-1],--t;Qf[t]=z;ind[t]=j;nn=Y0 nn+1,degree);}Y9<nn;j++)d.pref.mark(ind[j]);}}Yu scan(Zk,X8,Zc l,Zc r,Yp T1,Za Tg){prepare(s,Vb,l,r,T1)Xc m=Uk;Line*x=X0,*y=after;x[0]={Y7(m),Y7(m),0,m,0,0}Xc n=1,Zz=-1,ix=To K7=1.e-12,low=-1.;Zc owner=0,id0=-1;Za ev=fee*K8*(.4+1.2*Qc),eta=noise*K8*1.7*Qc Vo inv=W7*Xy/K8;ev/=K8;eta/=K8;Ya<4096;i++)noise0[i]=eta*Bo[Va Vp];Yk<m&&n;k++Y6!(k&3)&&Zv>Tg)Xj Zc num=0;K9++Xc counts[256]={}Vo floor=low-margin;Kj suffix={~Y7(k+1).a&Y7(m).a,~Y7(k+1).b&Y7(m).b};Y9<n;j++H9&t=x[j];Kj a=t.rem;Zc w=Q7[t.due.Ws()],expires=J6[w].Bt,at=t.tm;if(expires<at Xt v=t.X1;Kj heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Xc gaps=heads.Yv();Kj Kr=(heads|J6[v].pref)&a;Zc Bj=heads.Ws(Hy Bj+1<m&&a.has(Bj+1))Kr.mark(Bj+1)Zp expires==at)Kr={},Kr.mark(w);Y4 Kr Yb i=Kr.pop();Z4&z=J6[i]Zp z.early>at||z.Bt<at||(i!=w&&expires<at+z.Wp)||(z.Qe&a)Xt g=gaps+Zc(i&&a.has(i-1))+Zc(a.has(T3))-1;if(g>cap)Zf ll C=0;if(i!=Bj){Kj b=a&Y7(i);Y4 b Jb=b.Ws()Xc e;if(u<64){U64 Qx=(~b.a)&(Hg<<u)Zp Qx){e=Xn(Qx);b.a&=(Hg<<e)Ls{e=64;b.a=0;}}Y5{U64 Qx=(~b.b)&(Hg<<(u-64));e=64+Xn(Qx);b.b&=(Hg<<(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Za d=t.Xo+Xo[v][i]-C*inv;Kj tail=a;tail.del(i)Zp tail.a==suffix.a&&tail.b==suffix.b Qh Xb=d+Xo[i][Wz Zp Xb>K7)K7=Xb,Zz=k,owner=j,id0=i;}Zq h=t.hash^Wg[i]Xc b=(h+Wg[i]*13585u)H0;Za fit=d-ev*g+noise0[Va&4095]Zp fit<floor&&n>Yy/2&&h!=0 Xt e;if(tab[b]==K9&&pool[loc[b]].code==h&&pool[loc[b]].J6==i){e=loc[b]Zp d<=pool[e].raw)Zf counts[cutbin[e]]--Ls tab[b]=K9,loc[b]=e=num++Xc bin=84+Zc(V5(fit-low)*bins,-84.,171.));counts[bin]++;cutbin[e]=bin;pool[e]={d,fit,h,j,(J3)i};}}Zc cap=Yy,Ha=255;Y4 Ha>0&&cap>counts[Ha])cap-=counts[Ha--]Zp num>=Yy)low+=(Ha-84)/bins;Y5 low=Xk-2.5,low-.2);n=0;Xa<num&&n<Yy;a Hz b=cutbin[a]Zp b<Ha||(b==Ha&&--cap<0)Xt j=n++;Z4&c=pool[a]Xc i=c.J6;Z4&z=J6[i];Z4&t=y[j];t=x[c.src];route[k][j]={(J3)c.src,(J3)i};t.Xo=c.raw;t.rem.del(i);t.due.del(z.Z1);t.tm+=z.Wp;t.X1=i;t.hash=c.code;}Qg(x,y);Vh Zz>=0 Yb ids[M];ids[Zz]=id0;ix=owner;Yz=Zz-1;k>=0;k--H9 z=route[k][ix];ids[k]=z.J6;ix=z.father;}Z4 p=Z3;Zc a=T1?r-pi[Zz+1]:l;Yk<=Zz;k++H9&z=J6[ids[T1?Zz-k:k]]Uf j=z.at;j<z.to;j++)p[a++]=Z3[j];Vh!X4
(p))Zd;if(Uu>B)W7=Y0 32.,W7*1.35);Y5{W7=Xk 1.,W7*.91)Zp scoreF(p)>s.F()+1.e-12)s.Wt p),Yj}}}Yu apply(Zk,X8,Za Tg){Y4 Zv<Tg H9[l,r]=select(s,Vb)Xc a=r-l;scan(s,Vb,l,l+a,Zt(2),Tg);}}};Yd polish(Zk,Lo){Z7>firstSucc(N),lastPred(N);Yp Hb=Hf Y4 Hb&&Zv<Z1){Hb=Zr Xa<N&&Zv<Z1;a++)Zb Wp=1;Wp<=4;Wp++)Zb dir=0;dir<2;dir++)Zb d=1;d<N;d++){V8 m;Xw=0;if(dir==0){Tu=a+Wp;V2=Jf+d-1 Ls{Jf=a;V2=a+Wp-1;V6=a-d;Vh V6<0||V2>=N||Jf>V2)Xj Wo Zp Ub,1)>Wd&&Q2(W1){Vq;Hb=Hf}Vh Zv>=Z1)Xj U1 Yb fs=N,lp=-1;Vl[Uq]])fs=Y0 fs,Vy)Uf u:Qe[Uq]])lp=Xk lp,Kl);firstSucc[i]=fs;lastPred[i]=lp;}Xa+2<N&&Zv<Z1;++a Yb x=Z3[a],cMax=Y0{H1,hi[x],firstSucc[a]-1})Uf c=a+2;c<=cMax;++c Yb y=Z3[c]Zp lo[y]>a||lastPred[c]>=a)Zf V8 m{};Xw=1;Tu=-1;V2=c;deltaSwap(W1 Zp Ub,1)>Wd&&L9(W1){Vq;Hb=Hf Xj}}}}Yj}Yd Qj(Zo&W8,Qs&We){Zo W9;W9.Wt We);Yp improves=W8.Xb>B?W9.Xb<W8.Xb:W9.Xb<=B&&W9.F()>W8.F()+Wd;if(improves&&X4(We)){W8=Lr(W9);Yq(W8);}}Yd mergeChains(Zk,X8,Zc X2,Zc Xh,Za Hc){Yt Chain{Z7>jobs,required;Zg<ll>U8{0};}Ul[2];Z7>color(N,-1),Qf(N,0)Xc X3=0;V9 run=1+Zt(6);Yz=X2;k<Xh;Yb Tg=Y0 Xh,k+1+Zt(run))Zj;k<Tg;++k Yb v=Xu;Chain&c=Ul[X3];color[v]=X3;c Qb.Ku;Qf[v]=Zc(c Qb Yl);c.U8.Zm c.U8.Hh+Jg);}X3^=1;Vh Tv.Xr)Zd;Zb d=0;d<2;++d)Zb v:Ul[d]Qb Yb Bv=0;Vr)if(color[u]==1-d)Bv=Xk Bv,Qf[u]);Ul[d].required.Zm Bv);}V9 n0=Ul[0]Qb Yl,n1=Tv Yl,Tk=2*(n1+1);Vj Xl=-1e100;B3>dp((n0+1)*Tk,Xl);Zg<Zq char>Qr(dp Yl,0);V9 Vw=Ug(X2-1),after=Ug(Xh);Vj gainWeight=Qm+s.G);Z4 arc=Xx u,W2 gainWeight*sv(Kb Us(Kb;};dp[0]=dp[1]=0;Ya<=n0;++i)Y9<=n1;++j Yb U9=i*Tk+2*j,k=X2+i+j;if(dp[U9]==Xl&&dp[U9+1]==Xl Xt prev0=i?Ul[0]Qb[i-1]:Vw,prev1=j?Tv[j-1]:Vw;ll ctx=L0+Yn[X2]+Ul[0].U8[i]+Ul[1].U8[j]Uf d=0;d<2;++d Yb h=d?j:i,other=d?i:j;Zh Chain&c=Ul[d]Zp h==Zc(c Qb Yl)||c.required[h]>other Xt v=c Qb[h]Zp k<V3||k>Vu Ud f0=dp[U9]+arc(prev0,v),f1=dp[U9+1]+arc(prev1,v)Xc dest=d?U9+3:U9+Tk;dp[Lq=Xk f0,f1)-Hc*Za(ctx*Ua)/B;Qr[Lq=f1>f0;}}Zc i=n0,j=n1,off=i*Tk+2*j;Zc d=dp[off+1]+arc(Tv.Hh,after)>dp[off]+arc(Ul[0]Qb.Hh,after);Z7>p=Z3;Yz=Xh-1;k>=X2;--k Yb Q5=Qr[i*Tk+2*j+d];Hl=d?Tv[--j]:Ul[0]Qb[--i];d=Q5;}Qj(s,p);}Yd Hd(Zk,X8,Zc Yy,Zc maxRun,Za Hc,Lo){Yt Unit{Zc Bw,end,Bx,latest;ll U8,Z2;};Zg<Unit>Uk;Z7>owner(N);Xa<N;Yb b=Y0 N,a+1+Zt(maxRun));Unit u{a,b,0,N,Un,Ut}Uf h=a;h<b;++h Yb v=Z3[h];owner[v]=Uk Yl;u.Bx=Xk u.Bx,V3-(h-a));u.latest=Y0 u.latest,Vu-(h-a));}Uk.Zm u);a=b;}V9 n=Uk Yl;Yy=Y0 Yy,n);V9 masks=1<<(Yy-1),Jp=2*Yy,Wr=masks*Jp;Vj Xl=-1e100;Z7>needed(n*Yy,0)Uf X0=0;X0<n;++X0)Zb t=0;t<Yy&&X0+t<n;++t){Zh Unit&u=Uk[X0+t]Uf h=u.Bw;h<u.end;++h)Zb p:Qe[Z3[h]]Yb idx=owner[p]Zp idx>=X0&&idx!=X0+t)needed[X0*Yy+t]|=1<<(idx-X0);}}Vj Wi=Qm+s.G);B3>link(n*(4*Yy+1));Xa<n;++a)Zb b=Xk 0,a-2*Yy);b<Y0 n,a+2*Yy+1);++b Yb x=Z3[Uk[a].end-1],y=Z3[Uk[b].Bw];link[a*(4*Yy+1)+2*Yy+b-a]=Wi*sv(x,y)Us(x,y);}B3>dp(Wr,Xl),Yr(Wr);Zg<Zq J3>back((n+1)*Wr);Z7>Yv(masks),advance(1<<Yy)Uf m=1;m<masks;++m)Yv[m]=Yv[m>>1]+(m&1)Uf m=1;m<(1<<Yy);++m)advance[m]=(m&1)?1+advance[m>>1]:0;dp[Yy-1]T4 Q8=0;Q8<n;++Q8 Y6(Q8&7)Lm&&Zv>=Z1)Zd;fill(Yr.Ym,Yr.Qk,Xl)Uf m=0;m<masks;++m Yb X0=Q8-Yv[m]Zp X0<0||X0>=n Xt Q9=m<<1;if(n-X0<Yy&&(Q9>>(n-X0))Xt Qo=Uk[X0].Bw;ll ctx=L0+Yn[Qo]Uf Qx=Q9;Qx;Qx&=Qx-1){Zh Z4&u=Uk[X0+Up(Qx)];Qo+=u.end-u.Bw;ctx+=u.U8 Wn Jr=((1<<Y0 Yy,n-X0))-1)&~Q9 Zj;Jr;Jr&=Jr-1 Yb t=Up(Jr),b=X0+t Zp(needed[X0*Yy+t]&~Q9)||Qo<Uk[b].Bx||Qo>Uk[b].latest Xt combined=Q9|(1<<t),Q6=advance[combined],dest=(combined>>(Q6+1))*Jp+Yy+t-Q6;Za Zz=Xl;Zc Q1 T4 z=0;z<Jp;++z Qh Kh=dp[m*Jp+z]Zp Kh==Xl Xt a=X0+z-Yy;if(a
>=0)Kh+=link[a*(4*Yy+1)+2*Yy+b-a]Zp Kh>Zz){Zz=Kh;Q1=m*Jp+z;}Vh Zz==Xl)Zf Zz-=Hc*Za(ctx*Uk[b].Z2)/B;if(Zz>Yr[Lq){Yr[Lq=Zz;back[(Q8+1)*Wr+Lq=Q1;}}}dp.Qg(Yr)Wn z=max_element(dp.Ym,dp.Ym+Jp)-dp.Ym Zp dp[z]==Xl)Zd;Z7>p(N)Xc end=N;Zb Q8=n;Q8>0;--Q8 Yb X0=Q8-Yv[z/Jp],idx=X0+z%Jp-Yy;Zh Z4&u=Uk[idx];end-=u.end-u.Bw;Bk(Lu+u.Bw,Lu+u.end,p.Ym+end);z=back[Q8*Wr+z];}Qj(s,p);}Yd exactBudget(Zk Y6 N>18||La<=B)Zd;V9 Br=1<<N;Zg<ll>ctx(Br,L0),Zz(Br,B+1);Zg<Zq char>Qr(Br);Z7>Bv(N,0);Wv)Zb p:Qe[v])Bv[v]|=1<<p;Zz[0]T4 Vs=0;Vs<Br;++Vs Y6 Vs)ctx[Vs]=ctx[Vs&(Vs-1)]+O[Up(Vs)]Zp Zz[Vs]>B Xt Qo=__builtin_popcount(Vs)Uf X2=(Br-1)^Vs;X2;X2&=X2-1 Yb v=Up(X2)Zp(Bv[v]&~Vs)||Qo<V3||Qo>Vu)Zf ll Xb=Zz[Vs]+ctx[Vs]*Ua+Jg*POUT[v]Xc dest=Vs|(1<<v)Zp Xb<Zz[Lq){Zz[Lq=Xb;Qr[Lq=v;}}Vh Zz.Hh<=B){Z7>p(N)Xc Vs=Br-1;Yz=H1;k>=0;--k){Hl=Qr[Vs];Vs^=1<<Hl;}s.Wt p);Yj}}Ja smallSearch(Zk,Lo){Z7>We(N),Bv(N);Wv)Vr)Bv[v]|=1<<u;Zq visits=0;Yp stopped=Zr Z4 dfs=[&](Z4&&self,Zc k,Zc Vs,ll ctx,ll Xb,Za g,Za e)->Yu{if((++visits&4095)Lm&&Zv>=Z1)stopped=Hf if(stopped||Xb>B)Zd;if(k==N Qh f=logq(g)-Za(Xb)/B-0.002*e;if(f>U3){s.Wt We);Yj}Zd;}Wv H8!(Vs&(1<<v))&&Vu<k)Zd;Wv Y6(Vs&(1<<v))||(Bv[v]&~Vs)||V3>k Xt X1=k?We[k-1]:-1;We[k]=v;self(self,k+1,Vs|(1<<v),ctx+Jg,Xb+Ua*ctx+POUT[v]*Jg,g+sv(X1,v),e+rv(X1,v));}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;}Yd exactWindowDP(Zk,Lo Y6 Zv>=Z1)Zd;Zg<Z7>>C(N+1);Zg<ll>forcedO(N+1,L0)Xc maxC=0;Yk<=Hm){Wv Y6 Vu<k)forcedO[k]+=Jg;Vk V3<k&&Vu>=k)C[k].Ku;}maxC=Xk maxC,Wl C[k]Yl)Zp maxC>20)Zd;}Zg<Z7>>bitOf(N+1,Z7>(N,-1));Yk<=Hm)Uc<Wl C[k]Yl;++b)Ho[C[k][b]]=b;Z4 solveLinear=[&](Za Wi,Za Z2)->Z7>{Yt St{Zi Vs;X5 X1;Za Kh;Zc Qr;};Zg<Zg<pair<X5,X5>>>K6(N+1);Zg<Zg<St>>lay(2);lay[0].Zm{0u,-1,Bd,-1});V1 HSIZE=1<<20,MAX_ST=24000;Zg<Zu>hkey(HSIZE,Hg);Z7>hval(HSIZE,-1),Tl;Tl.reserve(16384);Yk<Hm Y6(k&7)Lm&&Zv>=Z1)Zd{}Xc By=0,Js=-1;Z7>elig;Wv)if(V3<=k&&Vu>=k){elig.Ku Zp Vu==k Y6 Ho[v]>=0)By|=1<<Ho[v];Y5 Js=v;}}Zc szK=Wl C[k]Yl,nextBit[22];Uc<szK;++b)nextBit[b]=bitOf[Wz[C[k][b]];Yt EI{Zc v,ob,nb;Zi preq;};Zg<EI>einf;Zb v:elig){Yp blk=Zr Zi preq=0;Vr Y6 Qi<k Xt bu=Ho[u]Zp bu>=0)preq|=1u<<bu;Y5{blk=Hf Xj}Vh!blk)einf.Zm{v,Ho[v],bitOf[Wz[v],preq});}Z4&curL=lay[k&1];Z4&Jt=lay[!(k&1)];Jt.clear()Uf Qo:Tl){hkey[Qo]=Hg;hval[Qo]=-1;}Tl.clear()Uf si=0;si<Wl curL Yl;++si){Zh St&st=curL[si];Zi missM=Kt By&~st.Vs;Zc nMiss=__builtin_popcount(missM)+(Js>=0?1:0)Zp nMiss>1)Zf ll ctx=forcedO[k];Zi mm=st.Vs,proj=0;Y4 mm Yb b=Up(mm);mm&=mm-1;ctx+=O[C[k][b]]Xc nb=nextBit[b]Zp nb>=0)proj|=1u<<nb;}for(Zh Z4&ei:einf Yb v=ei.v;if(ei.ob>=0&&((st.Vs>>ei.ob)&1u)Ts nMiss==1 Y6 Js>=0 Y6 v!=Js)Zf}Vk ei.ob<0||!((missM>>ei.ob)&1u))Zf Vh(ei.preq&~st.Vs)!=0)Zf Zi nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Vo lk=st.X1>=0?(Wi*sv(st.X1,v)Us(st.X1,v)):Bd;Za nv=st.Kh+lk-Z2*Za(ctx*Ua+Jg*POUT[v])*Xy;Zu Wg=((Zu)nm<<10)|(Zu)(v+1)Xc h=Jd Wg*0x9e3779b97f4a7c15ULL)>>(64-20));Y4 hkey[h]!=Hg&&hkey[h]!=Wg)h=(h+1)&(HSIZE-1)Zp hkey[h]==Hg){hkey[h]=Wg;hval[h]=Wl Jt Yl;Tl.Zm h);Jt.Zm{nm,(X5)v,nv,si})Ls{Zc ix=hval[h]Zp nv>Jt[ix].Kh){Jt[ix].Kh=nv;Jt[ix].Qr=si;}}}Vh Jt.Xr)Zd{}Zp Jt Yl>MAX_ST){J1(Jt.Ym,Jt.Ym+MAX_ST,Jt.Qk,[](Zh St&a,Zh St&b){Zd a.Kh>b.Kh;});Jt.U2(MAX_ST);}K6[Wz.reserve(Jt Yl)Zj Z4&v:Jt)K6[Wz.emplace_back(v.X1,v.Qr);}Z4&fin=lay[N&1]Zp fin.Xr)Zd{}Xc bi T4 i=1;i<Wl fin Yl;++i)if(fin[i].Kh>fin[bi].Kh)bi=i;Z7>ord(N)Xc ci=bi;Yz=N;k>=1;--k){ord[k-1]=K6[k][ci].Ws;ci=K6[k][ci].Xv;}Zd ord;}Vo Z2=Ui;Zb it=0;it<5&&Zv<Z1;++it Qh Wi=Qm+(U0?s.G:K3.G));Z4 p=solveLinear
(Wi,Z2)Zp p.Xr)Xj ll c=Uu Vo prevBest=U3;Qj(s,p)Zp c>B)Z2=Y0 1e6,Z2*2.5+0.5);Vk Z2>Ui)Z2=Xk Ui,0.5*(Ui+Z2));Vk it>=1&&fabs(U3-prevBest)<Wd)Xj}}Zc main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Vj TL=atof(envs("ROUTE_TL","4.75"));RNG Vb(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);readAll();N=Wl Xs;L0=Xs;B=Xs;Qv.U2(N);O.U2(N);L3.U2(N);POUT.U2(N);Bc=0;Vx){Qv[i]=readReal();O[i]=Xs;L3[i]=Xs;POUT[i]=Xs;Bc+=Qv[i];anchorCost+=L3[i]*L0+O[i]*POUT[i];}SR.assign(Zx)N*N,0)Kd<Zx)N*N;i++)SR[i]=Y0 B2,100000u)Kd<Zx)N*N;i++)SR[i]|=Y0 B2,1000u)<<17;Zc M=Wl Xs;Bb.Ww,{});Qe.Ww,{})Uf e=0;e<M;e++Jb=Wl Xs-1,v=Wl Xs-1;Bb[u].Ku;Qe[v].Zm u);}lo.U2(N);hi.U2(N);Vx){lo[i]=Wl Xs-1;hi[i]=Wl Xs-1;}U=Bc+100.0*(H1);Xy=Ui/(Za)B;propagateWindows();Vx)Cc}Vo maxRowS=0 Kx Qh m=0;Uc<N;b++)m=Xk m,sv(W0);maxRowS+=m;}L8=Xk Ui,Bc+0.7*maxRowS);toll=.15;slotPrices();K2(Ui/L8);Ux;Zg<pair<string,Z7>>>Qz;Z7>edf=Ks[](Zc,W2 Vv(v);}Hy edf.Xr||!X4(edf)){Vz none(N,0);edf.clear();edfFrom(none,0,&edf);}Qz.Zm{"edf",edf}Hy N>1)Qz.Zm{"sidney",Qy(sidneyOrder(Y0 TL*0.14,Zv+0.55)))}Hy N>1)Qz.Zm{"nn",Ks[](Zc X1,W2 X1<0?1e-9*Vv(v):wEdge(X1,v);})})Vo Qq=0;if(N>1&&N<=600)Qz.Zm{"cc",Qy(cycleCoverPath(Qq))}Hy N>10)jointSeeds(Qz,Vb,TL*0.13);Zo Jh;Yp have=Zr Za bestSeedF=-Z8;ll Wb=numeric_limits<ll>::Xk)Zj Z4&[name,p]:Qz Y6!X4(p))Zf ll c=Uu Vo f=scoreF(p);Yp better=!have||(c<=B&&(Wb>B||f>bestSeedF))||(c>B&&Wb>B&&c<Wb)Zp better){Jh.Wt p);have=Hf bestSeedF=f;Wb=c;}Vh!have Y6!X4(edf))Zd 1;Jh.Wt edf);}Yq(Jh);Yp exact=N<=10&&smallSearch(Jh,TL*0.8)Zp N>=2&&!exact){exactBudget(Jh);exactWindowDP(Jh,Y0 TL*0.25,Zv+0.45)Hy Jh.Xb>B){Hd(Jh,Vb,7,1,1e10,TL*0.2)Uf Jk=0;Jk<8&&Jh.Xb>B&&Zv<TL*0.18;++Jk)mergeChains(Jh,Vb,0,N,1e6)Uf restart=0;Jh.Xb>B&&Zv<TL*0.96;++restart){Zo Tm=Jh;if(restart%3==1){Zh Z4&p=Qz[Zt(Qz Yl)].Xv;if(X4(p))Tm.Wt p);}budgetPhase(Tm,Vb,Y0 TL*0.96,Zv+TL*0.065)Hy Tm.Xb<Jh.Xb)Jh=Lr(Tm)Zp Jh.Xb>B)Hd(Jh,Vb,7,1+Zt(5),1e10,TL*0.96);}}Yq(Jh);{Zc He=0;U1)He+=hi[i]-lo[i];J2=M>=3*N||(He>.12*N*N&&He<.42*N*N)Vo cutoff=N>=150&&He>.22*N*N&&M<3*N?.91:.82;anneal(Jh,Vb,TL*(N<50?.962:cutoff),.7);Jh=U0?Jh:K3;if(N>=50&&!U0 Qh tm=Zv Zp Hj)net.solve(Jh,Y0 TL*.945,tm+TL*0.05));buildNetEdges()Vo preBF=U3;Ze Band w;w.apply(Jh,Vb,TL*.98)Zp Hj&&U3>preBF+Wd&&Zv<TL*.990){Jh=K3;net.solve(Jh,Y0 TL*.992,Zv+TL*0.015),Xk 0,Hj-960));}}}Zo s=U0?Jh:K3;polish(s,TL*0.994)Zp!U0&&Zv<TL){s=K3;polish(s,TL);}}Qs&out=U0?Jh.p:K3.p;string buf Qd){buf+=to_string(out[Be?H1-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;}
