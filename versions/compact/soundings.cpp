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
#define Va rng.Yq()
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
#define Qu v=Y3.Yq[u]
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
#define Ja Yb u
#define Jb m.dGi
#define Jc Zc((
#define Jd m.dEi
#define Je m.b
#define Jf O[v]
#define Jg cur
#define Jh >>19)
#define Ji alternatives(s);Ux;initQ(Zs);Ur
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
#define Ju s,Vb,m
#define Jv refreshValues(s);refreshBad(s)
#define Jw v=0;Y4 Xg v=v*10
#define Jx x=Z3[p1],y=Z3[p2
#define Jy Yh Xi=m.j,d=V2+1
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
#define K2 BEST
#define K3 origin
#define K4 credit
#define K5 trace
#define K6 high
#define K7 unit
#define K8 generation
#define K9 minbin
#define Ha improved
#define Hb costWeight
#define Hc frontierSearch
#define Hd true;
#define He ~0ULL
#define Hf back()
#define Hg template<class
#define Hh net.n
#define Hi Xq&&Zs
#define Hj p[k]
#define Hk N;++k
#define Hl crossed[u]
#define Hm bitOf[k]
#define Hn pair<Zc,Zc
#define Ho temp+(b-a)
#define Hp Yb p1=V6,p2=V2
#define Hq V8 m Zp!propose(Ju)Ud d=Ub
#define Hr Za)Gi*0.001;E=(Za)Ei*0.001
#define Hs ;Jd=Jc n1 Vt+(n2 Vt+(n3 Vt
#define Ht Jd+=Jc t Vt+(z Vt)-Jc l Vt
#define Hu Wh>=0?Wh:coins[Va&4095]/Uv
#define Hv win
#define Hw )Zp
#define Hx ++Yb
#define Hy >>16
#define Hz N-1
#define H0 syncGE()
#define H1 [i])
#define H2 (branch?Xv:Zz)
#define H3 Zc(PIN H1,X5(lo H1,X5(hi H1
#define H4 seen
#define H5 scal
#define H6 soft
#define H7 )if(
#define H8 ){Z4
#define H9 s.Xb
#define La ]Zp v<0)Yc
#define Lb Yw,RNG&r,V8&m
#define Lc ;Zi e=Zl[x][y]
#define Ld J7 Xi=V2,lenA=b-a,lenB=c
#define Le j Hx w=Xk 0,Xk LOK[j]-sh
#define Lf ANC_W
#define Lg indeg
#define Lh place
#define Li fresh
#define Lj merit
#define Lk chainStep
#define Ll ==0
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
#define Lx -Jc o1 Vt+(o2 Vt+(o3 Vt
#define Ly Zp t>Z1)Xj Za Vc=(t-Xz)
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
#define Tc retries
#define Td stop
#define Te target
#define Tf closeWindows
#define Tg reflect
#define Th stride
#define Ti touched
#define Tj attempt
#define Tk logq(G
#define Tl 0;Za
#define Tm V2+1
#define Tn tax[Wc
#define To minv[j]
#define Tp )Zf if(
#define Tq invQ[v]
#define Tr V6=a;Je
#define Ts Ul[1]Qb
#define Tt V7(rem[v]
#define Tu w[Zx)a*n+nxt
#define Tv ;mx=Xk mx,w);sum+=w*Xd
#define Tw Je-V6,y=Tm-Je,t Z5 Zp x
#define Tx rev
#define Ty -Yn
#define Tz i+1
#define T1 =0;Zb
#define T2 BADA[Uy(Wq)]
#define T3 p+x,Y8*y)
#define T4 s.W5(V6,V2);
#define T5 SR[Zx)a*N+b]
#define T6 Hz;i>=0;i--Ja=topo[i]
#define T7 Jb+=Jc t&Vg+(z&Vg)-Jc
#define T8 PIN
#define T9 succ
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
Yt RNG{Zu s;explicit RNG(Zu x):s(x?x:88172645463325252ULL){}Zu Yq(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Za uni(){Zd(Yq()>>11)*(Ui/9007199254740992.0)Wn Z0(Zc n){Zd Wl(((Yq()Wu*(Zu)Ks n)Wu;}};Ze Zh char*envs(Zh char*k,Zh char*d){Zh char*v=getenv(k);Zd v?v:d;}Ze Vz IN;Ze Zy IP=0;Yd readAll(){IN.U2(1<<22);Zy Wp=0 Zj;;Y6 Wp==IN Yl)IN.U2(IN Yl*2);Zy r=fread(IN.data()+Wp,1,IN Yl-Wp,stdin)Zp r==0)Xj Wp+=r;}IN.U2(Wp);IN.Zm 0);}Yd skipWs(){Y4 IN[IP]&&(Uz' '||Uz'\n'||Uz'\r'||Uz'\t'||Uz'\v'||Uz'\f'))IP++;}Ze ll Xs{skipWs();ll Jw+Ue;Zd v;}Ze Zi readMilli(){skipWs();Zi Jw+Ks Ue;v*=1000;if(Uz'.'){IP++;Zi Vi=100;Y4 Xg{v+=Vi*Ks Ue;Vi/=10;}}Zd v;}Ve readReal(){skipWs()Vo Jw+Ue Zp Uz'.'){IP++Vo f=0.1;Y4 Xg{v+=Ue*f;f*=0.1;}}Zd v;}Vf N;Ze ll L0,B;Ze Zg<Za>Qv;Ze Zg<ll>O,T8,POUT;Ze Zg<Zi>SR;Ze Zg<Z7>>T9,Qe;J5>lo,hi;Ve Ba,U;Z6 Zi sr Km?0u:T5;}Lm sv Km?Bb:(Za)(T5&0x1FFFFu)*0.001;}Lm rv Km?Bb:(Za)(T5 Vt*0.001;}Lm logq(Za G){Zd U==0?Bb:log(Xk Ba+G,Wd));}Ve Xy=Ui;Lm dlogqFast(Za G,Za invQG,Za dG Y6 U==0)Zd Bb;if(invQG>Ui||Ba+G+dG<Ui)Zd Tk+dG)-Tk)Vo x=dG*invQG;if(x>=0.05||x<=-0.05)Zd Tk+dG)-Tk);Zd x*(Ui-x*(0.5-x*(Ui/3.0-x*0.25)));}Lm fastAccept(Za z Qh zc=z>-20.0?z:-20.0;zc=zc<Bb?zc:Bb;int32_t Qx=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Qn(&r,&Qx,sizeof r)Vo v=z>-20.0?(Za)r:Bb;Zd z>=Bb?Ui:v;}J6 Bc;Ze ll anchorCost;Ze ll fullCost(Qs&p){ll ctx=0,c=anchorCost;Zb a:p){c+=T8[a]*ctx;ctx+=O[a];}Zd c;}Yd fullGEi(Qs&p,ll&Gi,ll&Ei){Gi=Ei=0;Yk+1<N;k++){Zi v=SR[Zx)Hj*N+p[Wz];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Yd fullGE(Qs&p,Za&G,Za&E){ll Gi,Ei;fullGEi(p,Gi,Ei);G=(Hr;}Ve scoreF(Qs&p Qh G,E;fullGE(p,G,E);Zd Tk)-(Za)Uu/(Za)B-0.002*E;}J6 X4(Qs&p Y6(Zc)p Yl!=N)Yc Z7>Qo(N,-1)Qd Y6 Hj<0||Hj>=N||Qo[Hj]!=-1)Yc Qo[Hj]=k;}Ye{if(Qo[u]<J9||Qo[u]>Qi)Yc Vl[u]H7 Qo[u]>=Qo[v])Yc}Ys}Yt Data{Zc o,p;X5 e,l;};Ze Data data0 Z5;J5>topo;Vf Lf=0;Ze Zg<Zu>L1,L2;Wk isAnc Y2{Zd(L1[Zx)a*Lf+(b>>6)]>>(b&63))&1ULL;}Wk hasInter Y2{Zh Zu*da=&L2[Zx)a*Lf],*ab=&L1[Zx)b*Lf]Uf w=0;w<Lf;++w)if(da[w]&ab[w])Ys Yc}Wk Bd Y2{Zd a!=b&&!isAnc(W0&&Xk lo[a]+1,lo[b])<=Y0 hi[a]+1,hi[b])&&!hasInter(W0;}Yd propagateWindows(){Z7>Lg(N,0);Ye Vl[u])Lg[v]++;topo.clear();Z7>st;Ye if(!Lg[u])st.Zm u);Y4!st.Xr Ja=st.Hf;st.pop_back();topo.Zm u);Vl[u]H7--Lg[v]Ll)st.Kt Wn W=(N+63)/64;Lf=W;Zg<Zu>desc(Zx)N*W,0),anc(Zx)N*W,0)Uf i=T6;Vl[u]){desc[Zx)u*W+v/64]|=Qa(v%64)Uf w=0;w<W;w++)desc[Zx)u*W+w]|=desc[Zx)v*W+w];}}Vx Yb v=topo[i];Vr){anc[Zx)v*W+u/64]|=Qa(u%64)Uf w=0;w<W;w++)anc[Zx)v*W+w]|=anc[Zx)u*W+w];}}L1=anc;L2=desc;Z4 members=[&](Zh Zg<Zu>&bs,Zc u){Z7>out;Zb w=0;w<W;w++){Zu x=bs[Zx)u*W+w];Y4 x Yb b=Xn(x);out.Zm w*64+b);x&=x-1;}}Zd out;}Uf round=0;round<4;round++){Yr Kn=Zr Zb i=T6;Z7>d=members(desc,u)Zp d.Xr)Zf Z7>hs;Zb v:d)hs.Zm Vu);sort(hs.Ym,hs.Qk)Xc Zz=Qi Zj Zy k=0;k<hs Yl;k++)Zz=Y0 Zz,hs[k]-Wl(k+1)Hw Zz<Qi){Qi=Zz;Kn=Hd}}Vx Yb v=topo[i];Z7>a=members(anc,v)Zp a.Xr)Zf Z7>ls;Zb u:a)ls.Zm J9);sort(ls.rbegin(),ls.rend())Xc Zz=V3 Zj Zy k=0;k<ls Yl;k++)Zz=Xk Zz,ls[k]+Wl(k+1)Hw Zz>V3){V3=Zz;Kn=Hd}Vh!Kn)Xj}}J6 edfFrom(Zh Vz&L3,Zc Xz,Z7>*out=nullptr){Z7>Lg(N,0);Ye if(!L3[u])Vl[u])Lg[v]++;Zg<Z7>>bucket(N+1);priority_queue<Hn>,Zg<Hn>>,greater<Hn>>>ready;Z4 release=Xx v,Zc k Y6 V3<=k)ready.push({Vu,v});Y5 bucket[V3].Kt;};Ye if(!L3[u]&&Lg[u]Ll)release(u,Xz);Yz=Xz;k<N;k++){Zb v:bucket[k])ready.push({Vu,v});bucket[k].clear(Hw ready.Xr)Yc Z4[h,v]=ready.top();ready.pop(Hw h<k)Yc if(out)out->Kt Uf w:T9[v]H7--Lg[w]Ll)release(w,k+1);}Ys}Hg Priority,class OnPick
>J5>L4(Priority Be,OnPick onPick){Z7>Bf(N),due(N),We;Vz L3(N);Wv){Bf[v]=Qe[v]Yl;++due[Vu];}Yk<Hk Yb Yv=0,cut=k Zj;cut<N;++cut){Yv+=due[cut]Zp Yv>=cut-k+1)Xj}Zc Zz=-1,X1=k?We.Hf:-1;Za Xo=-Z8;Wv Y6 L3[v]||Bf[v]||V3>k||Vu>cut||Vu<k Ud x=Be(X1,v)Zp x>Xo){Zz=v;Xo=x;}Vh Zz<0)Zd{};We.Zm Zz);L3[Zz]=1;--due[hi[Zz]];Vl[Zz])--Bf[v];onPick(Zz);}Zd We;}J5>Kr Zh function<Za(Zc,Zc)>&Be){Zd L4(Be,[]Wl{});}J5>Qy(Qs&desired){Z7>Qf(N)Qd)Qf[desired[k]]=k;Zd Kr Xx,W2-(Za)Qf[v];});}Ve L5=Ui;Lm wEdge Y2{Zd sv(W0-0.002*L5*rv(W0;}Ve Vv(W2 Jf==0?1e18:(Za)Ua/(Za)Jf;}Yt Dinic{Yt E{Zc to;Za cap;Zc Tx;};Zg<Zg<E>>g;Z7>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Yu add(Zc a,Zc b,Za c){g[a].Zm{b,c,Wl g[b]Yl});g[b].Zm{a,0,Wl g[a]Yl-1});}Yr bfs(Zc s,Zc t){fill(lvl.Ym,lvl.Qk,-1);lvl[s]=0;Z7>q{s}Kc<q Yl;i++)for(Z4&e:g[q[i]]H7 e.cap>Wd&&lvl[e.to]<0){lvl[e.to]=lvl[q[i]]+1;q.Zm e.to);}Zd lvl[t]>=0;}Za dfs(Zc v,Zc t,Za f Y6 v==t)Zd f;Zb&i=it[v];i<Wl g[v]Yl;i++){E&e=g[v][i]Zp e.cap>Wd&&lvl[e.to]==lvl[v]+1 Qh d=dfs(e.to,t,Y0 f,e.cap)Hw d>Wd){e.cap-=d;g[e.to][e.Tx].cap+=d;Zd d;}}}Zd 0;}Za Kx(Zc s,Zc t Qh f=0;Y4 bfs(s,t)){fill(it.Ym,it.Qk,0);Y4 Za d=dfs(s,t,1e300))f+=d;}Zd f;}Vz sourceSide(Zc s){Vz H4(g Yl,0);Z7>q{s};H4[s]=1 Kc<q Yl;i++)for(Z4&e:g[q[i]]H7 e.cap>Wd&&!H4[e.to]){H4[e.to]=1;q.Zm e.to);}Zd H4;}};J5>Bg(Zh Vz&inSet){Z7>X2(N,0);V7(inSet[v])Vr)if(inSet[u])X2[v]++;priority_queue<pair<Za,Zc>>pq;V7(inSet[v]&&!X2[v])pq.push({Vv(v),-v});Z7>out;Y4!pq.Xr Yb v=-pq.top().Xv;pq.pop();out.Kt Uf w:T9[v]H7 inSet[w]&&--X2[w]Ll)pq.push({Vv(w),-w});}Zd out;}J5>sidneyOrder(Ln){Vz rem(N,1)Xc Ky=N;Z7>out;Y4 Ky>0&&Zv<Z1){Z7>avail;Tt){Yr ok=Hd Vr)if(rem[u]){ok=Zr Xj}if(ok)avail.Kt Wn zero=-1;Zb v:avail)if(Jf==0){zero=v;Xj}if(zero>=0){out.Zm zero);rem[zero]=0;Ky--;Zf}Zc bestV=avail[0]Uf v:avail)if(Vv(v)>Vv(bestV))bestV=v;Vz A(N,0);A[bestV]=1;Za Kz=Vv(bestV),Vi=1;Tt)Vi+=Ua+Kz*Jf Uf iter=0;iter<40;iter Hx s=N,t=N+1;Dinic d(N+2)Vo Qo=0;Tt Qh w=Ua-Kz*Jf Zp w>0){d.add(s,v,w);Qo+=w;}Vk w<0)d.add(v,t,-w);Vr)if(rem[u])d.add(v,u,1e300);}Za f=d.Kx(s,t)Zp Qo-f<=1e-9*Vi)Xj Vz X3=d.sourceSide(s),C(N,0)Vo sp=0,so=0;Zc cnt=0;Tt&&X3[v]){C[v]=1;sp+=Ua;so+=Jf;cnt++;Vh!cnt||so<=0)Xj Za nl=sp/so;if(nl<=Kz*(1+Wd))Xj Kz=nl;A=C;}Z7>part=Bg(A)Uf v:part){out.Kt;rem[v]=0;Ky--;}Vh Ky>0)Zb v:Bg(rem))out.Kt;Zd out;}Yd jointSeeds(Zg<pair<string,Z7>>>&Qz,X8,Ln){Zg<ll>extra(N*N),initial(N);Yo++u)Wv){ll inversion=Xk 0LL,Jf*T8[u]-O[u]*Ua);extra[u*N+v]=inversion;initial[v]+=inversion;}Vj prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zj Za Z2:prices Y6 Zv>Z1)Xj Z4 loss=initial;Z4 Xo=Xx X1,W2 wEdge(X1,v)/L5-Z2*Za(loss[v])/B+0.04*Qc/N;};Z4 picked=Xx u){Wv)loss[v]-=extra[u*N+v];};Z4 We=L4(Xo,picked)Zp X4(We))Qz.Zm{"joint",Lq(We)});}}J5>assignment(Zh Zg<Za>&w,Zc n,Za sign){Vj INF=Z8;Zg<Za>u(n+1,0),v(n+1,0),minv(n+1);Z7>p(n+1,0),way(n+1,0);Vz used(n+1)Uf i=1;i<=n;i++){p[0]=i;Zc j0=0;fill(minv.Ym,minv.Qk,INF);fill(used.Ym,used.Qk,0);do{used[j0]=1;Zc i0=p[j0],j1=Tl Vm=INF;Vj*Qp=&w[Zx)(i0-1)*n]Uf j=1;j<=n;j++H7!used[j]Qh Jg=sign*Qp[j-1]-u[i0]-v[j]Zp Jg<To){To=Jg;way[j]=j0;Vh To<Vm){Vm=To;j1=j;}}Y9<=n;j++H7 used[j]){u[p[j]]+=Vm;v[j]-=Vm Lr To-=Vm;j0=j1;}Y4 p[j0]!=0);do{Zc j1=way[j0];p[j0]=p[j1];j0=j1;}Y4 j0);}Zd p;}J5>cycleCoverPath(Za&Qq Yb n=N+1;Vj FORBID=-1e7;Zg<Za>w(Zx)n*n,FORBID)Kw)Uc<N;b++Y6!Bd(W0)Zf w[Zx)a*n+b]=wEdge(W0;}Z9 v++Y6 V3==0)w[Zx)N*n+v]=0;if(Vu==Hz)w[Zx)v*n+N]=0;}Z4 p=assignment(w,n,-1);Z7>nxt(n)Uf j=1;j<=n;j++)nxt[p
[j]-1]=j-1;Qq=0;Xa<n;a++)Qq+=Tu[a]];Z7>cyc(n,-1);Z4 label=[&](){fill(cyc.Ym,cyc.Qk,-1)Xc c T1 s=0;s<n;s++H7 cyc[s]<0 Yb x=s;Y4 cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;}Zd c;}Xc ncyc=label();Y4 ncyc>1 Qh Zz=-Z8;Zc ba=-1,bb=-1;Xa<n;a++Qh wa=Tu[a]]Uf b=a+1;b<n;b++H7 cyc[a]!=cyc[b]Qh g=Tu[b]]+w[Zx)b*n+nxt[a]]-wa-w[Zx)b*n+nxt[b]]Zp g>Zz){Zz=g;ba=a;bb=b;}}}Qg(nxt[ba],nxt[bb]);ncyc=label();}Z7>path;Zb x=nxt[N];x!=N;x=nxt[x])path.Zm x);Zd path;}Yt Zo{Z7>p,Qo;Zg<ll>PO,PP;ll Xb=0,Gi=0,Ei=Tl G=0,E=0,invQG=Ui;Yu H0{G=(Hr;invQG=(Ba+G>=Ui)?(Ui/(Ba+G)):2.0;}Yu Wt Qs&perm){p=perm;Qo.Ww,0);PO.Ww+1,0);PP.Ww+1,0);W5(0,Hz);Xb=Uu;fullGEi(p,Gi,Ei);H0;}Yu W5(Zc a,Zc c){Yz=a;k<=c;k++){Qo[Hj]=k;PO[Wz=PO[k]+O[Hj];PP[Wz=PP[k]+T8[Hj];}}Za F()J8 Tk)-(Za)Xb*Xy-0.002*E Wn at(Zc k)J8(k<0||k>=N)?-1:Hj;}};Yt V8{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z6 Yu deltaBlock(Yw,V8&m Xi=V2;Zc pa=Ug(a-1),x1=Z3[a],xb=Z3[b-1],y1=Z3[b],yc=Z3[c],nc=Ug(c+1);Zi o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Kd+(n2&M)+(n3&M))-Jc o1&M)+(o2&M)+(o3&M))Hs)Lx);ll OA=Un,PA=Ut,OB=Yn[c+1]Ty[b],PB=Yx[c+1]-Yx[b];Kj=OB*PA-OA*PB;}Wk precedenceBlock(Ld-b+1;if(lenA<=lenB){Wm)Zb y:T9[Xu]Yb q=Yi[y]Zp q>=b&&q<=c)Yc}}Y5{Yz=b;k<=c;k++)Zb x:Qe[Xu]Yb q=Yi[x]Zp q>=a&&q<b)Yc}}Ys}Wk feasibleBlock(Ld-b+1;Wm)if(k+lenB>hi[Xu])Yc Yz=b;k<=c;k++H7 k-lenA<lo[Xu])Yc Zd Y1,m);}Z6 Yu applyBlock(Yh Yb*p=Jt+V6,x=Tw<y){Qn(t,p,Y8*x)Qt,T3;Qn(p+y,t,Y8*x)Lr{Qn(t,T3 Qt+y,p,Y8*x);Qn(p,t,Y8*y);}T4}Z6 Yu deltaSwap(Yw,V8&m Hp;Zc Jx],a=Ug(p1-1),b=Z3[p1+1],c=Z3[p2-1],d=Ug(p2+1);Zi o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Kd+(n2&M)+(n3&M)+(n4&M))-Jc o1&M)+(o2&M)+(o3&M)+(o4&M))Hs+(n4 Vt)Lx+(o4 Vt);ll OM=Yn[p2]Ty[p1+1],PM=Yx[p2]-Yx[p1+1];Kj=(O[y]-O[x])*PM+O[y]*T8[x]+OM*T8[x]-O[x]*T8[y]-OM*T8[y];}Wk K0(J7 Hp,Jx]Uf z:T9[x]Yb q=Yi[z]Zp q>p1&&q<=p2)Yc}Zb z:Qe[y]Yb q=Yi[z]Zp q>=p1&&q<p2)Yc}Ys}Wk L6(J7 Hp,Jx]Zp hi[x]<p2||lo[y]>p1)Yc Zd K0(W1;}Z6 Yu applySwap(Yh){Qg(Z3[V6],Z3[V2]);T4}Z6 Zc pickDist(X8 Y6 N<=1)Zd 1;Zu r=Va;Zi hi32=Ks(r Wu,lo32=Ks r;Zc lim=(lo32<3435973837u)?Y0 Hz,12):(Hz);Zd 1+Wl(((Zu)hi32*Ks lim)Wu;}Ze Zg<Z7>>X6;J5>PREF,Jz;Ve res Z5,L7 Z5,Xd Z5 Z5,Q0,bPrice,L8;Vf Wf;Ve tax Z5 Z5,toll;Ze ll prof Z5 Z5;Vf lowP Z5,highP Z5;Yd slotPrices(){Yf Yb l=0,n=0;ll a Z5;V7(u!=v Y6 isAnc(Ka||Vu<=J9)++l;Vk!isAnc(v,u)&&V3<Qi)a[n++]=Jf*T8[u]-O[u]*Ua;}sort(a,a+n);ll*p=prof[u];p[l]=0;Yk<n;++k)p[l+Wz=p[l+k]+a[k]Xc x=lowP[u]=Xk l,J9),y=highP[u]=Y0 l+n,Qi);ll Bh=*min_element(p+x,p+y+1);Yz=x;k<=y;k++)Hj-=Bh;}Ye Z9 v Hx l=Xk lowP[u],lowP[v]-1),r=Y0 highP[u],highP[v]-1)Zp l>r){Tn=1e5;Zf}Z4 f=Xx k){Zd prof[u][k]+prof[v][Wz;};Y4 l<r Yb m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Y5 r=m;}Tn=Xy*f(l);}}Yd K1(Za t){Q0=.72;bPrice=.55;L8=.48;Wf=4;Yo++u)Wv)Xd[Wc=Bd(Ka?sv(Ka*t-Ku(Ka-toll*Tn:-1e9;Zb Jj=0;Jj<Wf;++Jj){U1 Qh Zz=-1e6,Xv=Zz;Y9<N;++j Qh q=Jj%2?Xd[j][i]-res[j]:Xd[W3-L7[j]Zp q>Zz)Xv=Zz,Zz=q;Vk q>Xv)Xv=q;Vh Xv<-10)Xv=Zz<-10?0:Zz;Za&x=Jj%2?L7[i]:res[i];x=.55*x+.45*(bPrice*Xv+(1-bPrice)*Zz);}}}Yd alternatives(Yw){Zb Jj=0;Jj<2;++Jj){U1 Qh Zz=-1e6;Y9<N;++j Y6 Yi[Jj%2?i:j]==1+Yi[Jj%2?j:i]Ud q=Jj%2?Xd[j][i]-res[j]:Xd[W3-L7[j];Zz=Xk q,Zz);Vh Zz<-10 Ud&x=Jj%2?L7[i]:res[i];x=(x+Zz)*.5;}}}Yd Ux{X6.Ww,{});Xa<N;++a H8&Qp=X6[a];Uc<N;++b)if(Bd(W0)Qp.Zm b)Xc Yv=Y0 24,Zc(Qp Yl));partial_sort(Qp.Ym,Qp.Ym+Yv,Qp.Qk,Xx x,Zc y){Zd Xd[a][x]-Q0*L7[x]>Xd[a][y]-Q0*L7[y];});Qp.U2(Yv);}PREF.assign(Zx)N*24,0);Jz.Ww,0);Xa<
N;++a){Jz[a]=Wl X6[a]Yl;Bi(X6[a].Ym,X6[a].Qk,PREF.Ym+Zx)a*24);}}Yt LinkHistory{Zc Yq Z5[16];Zq char pool Z5[16][16],options Z5[16];Yu indexRows(){Vx)Y9<Yv;j Hx n=0;Yk<Yv;k++H7 Yq[i][k]>=0&&Yq[i][k]!=Yq[W3)pool[W3[n++]=k;options[W3=n;}}Zc alternative(Zc i,Zc j,Zq seed Yb n=options[W3;Zd n?pool[W3[(seed*n)>>8]:j Wn Yv=0,slot=0;Yu save(Yw){U1)Yq[Uq]][slot]=Ug(Tz);slot=(slot+1)&15;Yv=Y0 Yv+1,16);indexRows();}};Ze LinkHistory Y3;Vf V0 Z5,Uj Z5;Vf Bj Z5,active Z5,na;Vf rare,activeP;Ve conf,Q1;Yd updateCoalitions(Yw,X8 Y6 N<4)Zd;Ve ev Z5,tmp Z5;Ya+1<N;++i Yb a=Uq],b=Uq+1];ev[i]=sv(W0*Yg Us(W0 Xc freq=0;Y9<Ql;j++)freq+=Y3.Yq[a][j]==b;Bj[a]=freq;ev[i]+=conf*(Kf+40*Yg)*freq/16.;tmp[i]=ev[i];}na=0;Bj[Z3.Hf]=0;Y9<N;j++H7 Bj[j]<rare)active[na++]=j;Zc qidx=((Hz)*58)/100;J0(tmp,tmp+qidx,tmp+(Hz))Vo thr=tmp[qidx]Xc Xz=0;U1 Y6 Tz==N||ev[i]<thr||i-Xz+1>=16||!Zt(16)){Yz=Xz;k<=i;++k){V0[Xu]=i-k+1;Uj[Xu]=k-Xz+1;}Xz=Tz;}}}Vf BADA Z5,Wq=0;Ve BESTV Z5;Yd refreshBad(Yw){Ze pair<Za,Zc>Wg Z5;Zc n=0;Yk+1<Hk Yb a=Xu,b=Z3[Wz Vo v=sv(W0*Yg Us(W0;Wg[n++]={v-Xk v,BESTV[a])-L8*L7[b],a};}Wq=Xk 1,Y0 n,N/10));J0(Wg,Wg+Wq-1,Wg+n);Ya<Wq;++i)BADA[i]=Wg[i].Xv;}J6 propose(Yw,X8,V8&m,Zq Zs=0){Zu r0=Va;Zi b0=Ks(r0 Wu,b1=Ks r0;if(N>=5&&b0<(Zs?3650722201u:2018634629u)Yb x=Wl(((Zu)b1*Ks N)Wu,y;{V9 xb=Yi[BADA[((b1 Hy)*Ks Wq)Hy]],msk=-Wl((Wq!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}V9 px=Z3[x];Zh Zi cs=Y0 Zs?Zs:24u,Ks Jz[px]);Zu r1=Va Xc prefDir=0;if(Zs&&Ql>=4&&(r1 Wu<1073741824u Yb v=Y3.Yq[px][Zt(Ql)La y=Vy;}Vk!cs||Ks(r1 Wu<687194767u)y=Wl(((Zu)Ks r1*Ks N)Wu;Y5{Zi k1=1u+Ks(((Zu)Ks r1*cs)Wu Xc entry=PREF[Zx)px*24+Zt(Wl k1)];y=Yi[entry&0xFFFF];prefDir=entry Hy;Vh Kl Zu r2=Va Xc glim=(Zs||Ks(r2 Wu<2576980378u)?Y0 6,N):N;Zc Jk=1+Wl(((Zu)Ks r2*Ks glim)Wu;Zh Yr lt=x<y;Yr sd=(r2&1ULL)!=0;if(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zp Zs&&((r2>>42)&7ULL)<3ULL Yb clen=sd?V0[Z3[y]]:Uj[px];Jk=clen Wn a1=sd?x+1:Xk 0,x-Jk+1),b1p=sd?y:x+1,c1=sd?Y0 Hz,y+Jk-1):y-1;Zc b2=sd?Y0 x,y+Jk):Xk y+1,x-Jk+1);Xw=0;V6=lt?a1:y;Je=lt?b1p:b2;V2=lt?c1:x;Wo;Ys}if(N>=3&&b1<1073741824u Yb p1=Zt(N),d=1+pickDist(Vb),p2=p1+d;if(p2>=N)Yc Xw=1;V6=p1;V2=p2;Je=-1;deltaSwap(W1;Ys}Zi rl=Ks(Va Wu Xc Wp=1+(rl>=2362232013u)+(rl>=3435973837u)Zp rl>=3951369912u)Wp=4+Zt(5)Xc d=pickDist(Vb),i=Zt(N);Zh Yr fw=(Va&1ULL)!=0;Xw=0;V6=fw?i:i-d;Je=fw?i+Wp:i;V2=fw?i+Wp+d-1:i+Wp-1;if(V6<0||Je<=V6||V2<Je||V2>=N)Yc Wo;Ys}Wk four(Yw,X8,V8&m,Zc Yy,Zc bias){Zu r=Va Xc x=Zt(N),y Zp(r&7)<2&&Wq)x=Yi[BADA[Zt(Wq)]]Xc u=Z3[x]Zp(r&24)&&Jz[u])y=Yi[PREF[24*u+Zt(1+Zt(Y0 12,Jz[u])))]Vp];Vk(r&32)&&Ql>=4 Yb Qu[Zt(Ql)La y=Vy Lr y=Zt(N)Zp Kl Zc a=Y0 x+1,y),c=Xk x+1,y)Xc p=1+Zt(Yy),q=1+Zt(Yy)Zp(r&192)Ll)p=V0[Z3[y]],q=Uj[u]Zp((r>>12)&15)<(Zq)bias)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q Lr b=a+p,d=c+q;if(a<0||b>=c||d>N)Yc Xw=2;Tr=b;V2=d-1;m.j=c;Z4 cross=Lw Yb x=Ug(i-1),y=Ug(j-1),v=Ug(i),w=Ug(j);Zi l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);T7 l&Vg+(h&Vg);Ht+(h Vt);};cross(a,c);cross(b,d);Kj=(Yn[d]Ty[b])*(Yx[c]-Yx[a])-(Yx[d]-Yx[b])*(Yn[c]Ty[a]);Ys}Wk fourPrec(Zh Jy;Wm)Vl[Xu]H7 Vy>=b&&Vy<d)Yc Yz=c;k<d;k++)Zb v:Qe[Xu]H7 Vy>=b&&Vy<c)Yc Ys}Wk fourFeas(Zh Jy;Wm)if(k+d-b>hi[Xu])Yc Yz=c;k<d;k++H7 k+a-c<lo[Xu])Lo step=d-c-(b-a)Zp step)Yz=b;k<c;k++H7 k+step<lo[Xu]||k+step>hi[Xu])Yc Zd fourPrec(W1;}Yd fourApply(Jy;Zc temp Z5;Z4 p=Jt;Bi(p+a,p+b,temp);Bi(p+c,p+d,Ho)Qt+a+(d-c),p+b,(c-b)*Y8);Bi(temp,Ho,p+d-(b-a));Bi(Ho,Ho+(d-c),p+a);s.W5(a,d-1);}Wk Q2(J7){Zd Xw==2?fourFeas(W1:Xw==0
?feasibleBlock(W1:L6(W1;}Z6 Yu applyMove(Yh Y6 Xw==2)fourApply(W1;Vk Xw==0)applyBlock(W1;Y5 applySwap(W1;s.W4;}Lm deltaF(J7,Zc phase,Za Z2=Ui Y6 phase==0)Zd-(Za)Kj*Xy;Vj v=dlogqFast(s.G,Yg,(Za)Jb*0.001)-Z2*(Za)Kj*Xy-(Za)Jd*2e-6;Zd(H9+Kj>B&&Kj>0)?-Z8:v;}Ve estimateT0(Yw,X8,Zc phase Qh sum=0;Zc cnt T1 it=0;it<4000&&cnt<600;it++){Hq,phase)Zp d<0&&isfinite(d)){sum+=-d;cnt++;}}Zd cnt?(sum/cnt)/0.9:1e-6;}Ze Zo K2;Ve U3=-Z8;J6 Q3;Yd Yp(Yw Y6 Q3)Zd;if(H9>B)Zd;Za f=s.F(Hw f>U3){U3=f;K2=s;}}Yd budgetPhase(Zk,X8,Ln){Zo cheapest=s;Za T0=estimateT0(s,Vb,0),T=T0,Uv=Ui/T,Xz=Zv Zj long it=0;H9>B;it++Y6(it&255)Ll Qh t=Zv Ly/Xk 1e-9,Z1-Xz);T=T0*pow(1e-4,Vc);Uv=Ui/T;}Hq,0)Zp d<0&&Qc>=fastAccept(d*Uv)Tp!Q2(W1)Zf Vq Zp H9<cheapest.Xb)cheapest=s;}s=Lq(cheapest);}Yt Zn{Ze V1 X7=1000000;Yr U4=Zr Zc X9=0,Y7 Z5={},D Z5,U5 Z5;alignas(32)X5 LOK[528],HIK[528],Xd[528];Yu adjust(Yw){Yk<Hk Yb&w=U5[Xu];w=V5 w+(D[k]?2:-1),4,20);}Wt s);Yk<Hk)Y7[Wz=Y7[k]+D[k];X9=Y7[N];}Vf Xe(Zc v,Zc k){Zd Xk{0,V3-k,k-Vu});}Yu refresh(Yw,Zc k Yb v=Xu;LOK[k]=V3-k;HIK[k]=k-Vu;Xd[k]=U5[v];D[k]=Xd[k]*Xe(v,k);}Yu Wt Yw){Yk<Hk)Ls,k)Wn Vw(Zh V8&m)J8 X9?Y7[Tm]-Y7[V6]:0;}Hg Reject>Yr run(Zc Q4,Zc to,Zc sh,Zc&Xp,Reject&U6)Zh{Zb j0=Q4;j0<=to;j0+=16 Yb mx=0,sum=0;if(j0+15<=to){Zb j=j0;j<j0+16;Le,HIK[j]+sh))Tv[j];}}Y5{Zb j=j0;j<=to;Le,HIK[j]+sh))Tv[j];}Vh mx>8)Yc Xp+=sum;if(U6(Xp))Yc}Ys}Hg Reject>Zc Vm(J7,Zc L9,Reject U6)Zh{if(U4)Zd 0;V9 a=V6,b=Je,c=V2;if(Xw==2 Yb j=m.j,d=c+1,z=-L9 Zp!run(a,b-1,d-b,z,U6)||!run(j,c,a-j,z,U6)||!run(b,j-1,d-j-b+a,z,U6))Zd X7;Zd z;Vh Xw Yb V4[c],u=Xe(x,c),v=Xe(y,a)Zp Xk Ka>8)Zd X7;Zd Xd[a]*u+Xd[c]*v-D[a]-D[c]Wn Xp=-L9;if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)Zd X7 Zp!run(a,b-1,c-b+1,Xp,U6)||!run(b,c,a-b,Xp,U6))Zd X7;Zd Xp;}Yu Ta(J7,Zc Xp Y6 U4)Zd;V9 was=X9;X9+=Xp;V9 a=V6,c=V2;if(Xw==1){Ls,a);Ls,c)Lr Yz=a;k<=c;++k)Ls,k)Zp X9){Yz=was?a:0;k<=(was?c:Hz);++k)Y7[Wz=Y7[k]+D[k]Zp was&&Xp)Yz=c+2;k<=N;k++)Y7[k]+=Xp;}}};Ve rent;Ze Vj blend=0.253,alive=1.29,valuePrice=1.16;Ze Vj drop=2.4;Yd rerank(Yw,Zc u Yb i=Kk,Yv=Tl r=1./(Uo)Vo Wg[24],Vi=0.002+100.0*Yg;Zc*Qp=PREF.data()+24*u;Zb v:X6[u]Yb j=Vy,p=Ug(j-1)Vo join=sv(Ka*Yg Us(Ka,lost=sv(p,v)*Yg Us(p,v)Xc dv=Wx(v,i+(i<j)),du=Wx(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yn[j]Ty[Tz],pm=Yx[j]-Yx[Tz];dCv=Jf*pm-Ua*om;dCu=om*T8[u]-pm*O[u]Lr{ll om1=Yn[Tz]Ty[j+1],pm1=Yx[Tz]-Yx[j+1],om2=Yn[i]Ty[j],pm2=Yx[i]-Yx[j];dCv=om1*Ua-pm1*Jf;dCu=O[u]*pm2-T8[u]*om2;}Za penV=Vi*Y0 0.5,0.06*dv)+V5 0.65*Za(dCv)*Xy,-0.5*Vi,2.0*Vi)Vo penU=Vi*Y0 0.5,0.06*du)+V5 0.65*Za(dCu)*Xy,-0.5*Vi,2.0*Vi)Xc entry=((penV<=penU?2:1)<<16)|v;Za forgone=p<0?0:lost-res[p]Vo Xo=join-rent*Tn-L8*forgone-(1-L8)*L7[v]*Q0-Y0 penV,penU)-Vi*(0.25*abs(i-j)/N)Zp p>=0)Xo-=Q1*Vi*(Bj[p]/16.0)Zp v==X6[u].X0())Xo+=.35*Vi;Za z=join*r,reg=z-(L7[v]+res[u])*r,di=abs(Tz-j),fee=r*Tn Vo pu=dCu*(r*Xy),pv=dCv*(r*Xy)Vo Lh=V5 Y0 pu+.1*du,pv+.1*dv),-1.,3.)Vo Hv=.29*Y0 8.,.2*Y0 du,dv))-.74*Y0 1.,.2*du)-.54*Y0 1.,.2*dv)Vo Li=1.9*z+3.02*reg-1.16*Xk 0.,reg)-1.18*forgone*r-1.37*Y0 1.,fee);Li+=Hv-.4*Y0 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X6[u].X0());Li-=alive*(p>=0?Bj[p]/16.:0.);Li-=valuePrice*(.39*V5 pu,-1.,3.)+.25*V5 pv,-1.,3.)-.24*V5 Y0 pu,pv),-1.,2.)+.71*Lh+.51*V5 Lh,0.,2.));Xo=(1.-blend)*Xo*(r*4.9)+blend*Li-drop*(Tz==j)Xc k=Yv++;Y4 k&&Wg[k-1]<Xo){Wg[k]=Wg[k-1];Qp[k]=Qp[k-1];--k;}Wg[k]=Xo;Qp[k]=entry;}}Ve initialExtraPrice(Yw Qh sum=Bb;Wv)sum+=abs(Za(Jf)*Yx[N]-Za(Ua)*Yn[N])*Xy;Zd V5 0.003*N/(sum+0.1),0.45,4.0);}Vf tableQ Z5[
32],slotsQ[25][32];Ze Zi Zl Z5 Z5;Yd fillQ(Zc u,Zq sh Yb cs=Y0 sh,(Zq)Jz[u]);Ya<32;++i Yb h=slotsQ[cs][i];Lv[i]=cs?PREF[u*24+h]:u;}}Yd initQ(Zq sh){Ya<=N;i++)Zl[i][N]=Zl[N][i]=0;Yz=1;k<=24;++k Qh prob=0,g=0;Zc j T1 i=1;i<=k;++i)g+=Ui/i;Ya<k;++i){prob+=g/k;g-=Ui/(Tz);Y4 j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Yo++u){fillQ(u,sh);Wv)Zl[Wc=(sr(Ka&Vg+((sr(Ka Vt<<19);}}Vf oldP=2,GAP=6,coalP=3;Wk quick(Yw,X8,V8&m){Zu r=Va Xc u=Jc Zu(Zi(r))*N)Wu Zp Zc(r>>Ke(r Hy Vp)*na)Hy];Vk(r&3)Ll&&Wq)u=BADA[((r Hy Vp)*Wq)Hy]Xc id=0,x=Kk,e=Lv[(r>>35)&31]Xc v=e Vp;if(Jc r>>47)&7)<oldP&&Ql>=4){id=((r>>56)*Ql)>>8;Qu[id]Zp v<0||Ug(x+1)==v){id=Y3.alternative(u,id,(r>>4)&255);Qu[id La}e=v Wn y=Vy Zp Kl Yr X2=x<y;Yr X3=((e Hy)&&((r>>40)&3))?Yr(e Vt:Yr(r>>42&1)Xc Jk=1+Jc(r>>50 Vp)*GAP)>>14)Zp Jc r>>43)&7)<coalP)Jk=X3?V0[v]:Uj[u];{if(X3?(x+Zc(X2)<V3-8||x+Zc(X2)>Vu+8):(y-Zc(X2)<J9-8||y-Zc(X2)>Qi+8))Yc Vh!(e Hy)&&oldP>Zc(r>>47&7)&&Ql>=4 Yb ref=id;Jk=1;if(X3){Y4 y+Jk<N&&Y3.Yq[Z3[y+Jk-1]][ref]==Z3[y+Jk])++Jk Lr{Y4 x>=Jk&&Y3.Yq[Z3[x-Jk]][ref]==Z3[x+1-Jk])++Jk;}}Zc z=X3?y+Jk:x+1-Jk;Zc a=V6=X2?Y0 x+1,Xk 0,z)):y;Zc b=Je=X2?(X3?y:x+1):Y0 x,Xk y+1,z))Xc c=X2?Xk y,Y0 N,z)):x+1;V2=c-1;Zc i=a?Z3[a-1]:N,j=Z3[b-1],k=Z3[c-1],A=Z3[a],D=Z3[b],C=c==N?N:Z3[c];Zi g=Zl[i][D]+Zl[j][C]+Zl[k][A],h=Zl[i][A]+Zl[j][D]+Zl[k][C];Jb=Zc(g&Xm-Zc(h&Xm;Jd=Zc(g Jh-Zc(h Jh;Kj=(Yn[c]Ty[b])*(Ut)-(Yx[c]-Yx[b])*(Un);Ys}Vf crossed Z5[6],xc Z5,scan;Ve term,Jl;Ze X5 Lj Z5 Z5;Z6 Zc crossVal(Yw,Zc a,Zc c Ja=Z3[a-1],v=Z3[c-1],V4[c];Zd Lj[u][y]+Lj[v][x]-Lj[u][x]-Lj[v][y];}Yd pairCuts(Yw,Zc u Yb a=Kk+1,n=0,k[6]Zp a<N)Zb z=0;z<Jz[u];z Hx b=Yi[PREF[24*u+z]Vp]Xc d=abs(b-a)Zp!b||d<2 Xt v=Z3[b-1],V4[b]Xc A=Wx(x,b)+Wx(y,a)Xc B=Wx(u,b-1)+Wx(v,a-1)Xc g=crossVal(s,W0-Zc(term*28000*(Za(d)/N+.16*Y0 9,Y0 A,B)))Hw n>=6&&g<=k[5]Xt t=Y0 n,5);Y4 t&&k[t-1]<g)k[t]=k[t-1],Hl[t]=Hl[t-1],--t;k[t]=g;Hl[t]=y;n=Y0 6,n+1);}xc[u]=n;}Wk braid(Lb,Zc Yy,Zc bias Ja=Uy(N),x=Kk+1 Zp!xc[u]||x>=N)Lo y=Yi[Hl[Uy(1+Uy(xc[u]))]]Zp x>y)Qg(x,y)Zp!x||x+1>=y)Lo a=0,b=0,c=0,d=Tl Zz=-1e99;Y9<scan;j++){Zu w=Kb Xc i=1+Jc(w Wu*Yy)Wu Xc k=(w&15)<(Zq)bias?i:1+Jc(w>>8 Vp)*Yy)Hy)Xc A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zp!A||A<0||B>=C||D>=N Xt f=w&16?crossVal(s,A,C):crossVal(s,B,D);ll Xb=(Yn[D]Ty[B])*(Yx[C]-Yx[A])-(Yx[D]-Yx[B])*(Yn[C]Ty[A])Vo q=f-Xb*Jl;if(q>Zz)Zz=q,a=A,b=B,c=C,d=D,Kj=Xb;Vh!a)Yc Xw=2;Tr=b;V2=d-1;m.j=c;Z4 add=Lw Yb x=Uq-1],y=Z3[j-1],v=Uq],w=Z3[j];Zi l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);T7 l&Vg+(h&Vg);Ht+(h Vt);};add(a,c);add(b,d);Ys}Ve coins[4096];Vf multiK,nShift;Wk fan(Lb,Za Uv,Za Z2,Za slack,Za&Wh){Zu a=Kb,b=Kb Xc u=Jc Zu(Zi(a))*N)Wu Zp Zc(a>>Ke(a Hy Vp)*na)Hy];Vk!(a&3)&&Wq)u=BADA[((a Hy Vp)*Wq)Hy]Xc i=Kk+1,e=Lv[a>>35&31],v=e Vp;if(Zc(a>>46&7)<oldP&&Ql>=4){Qu[(a>>56)*Ql>>8 La e=v Wn j=Vy Zp i==j||i-1==j)Yc Yr X3=e Hy&&(a>>40&3)?Yr(e Vt:Yr(a>>42&1)Zp X3?Wx(v,i-(i>j))>8:Wx(u,j-(i<=j))>8)Lo x=i==N?N:Uq],y=!j?N:Z3[j-1];ll q=Yn[j]Ty[i],p=Yx[j]-Yx[i]Vo P=Xy*Z2*p,Q=Xy*Z2*q;Zc Jk=Zc(a>>43&7)<coalP?(X3?V0[v]:Uj[u]):1+Jc(a>>50)*nShift)>>14)Xc mn=i<j?(X3?j+1:0):j+1,mx=i<j?(X3?N:i-1):i-1;if(mn>mx)Lo k=X3?Y0 mx,j+Jk):Xk mn,i-Jk);Zi l=Zl[Wc,h=Zl[u][x]+Zl[y][v];Vj Vi=Yg*Kf;Za th=1/Uv,Zz=0;Zc kept=-1;Zb t=0;t<multiK;t Hx w=k+(X3?t:-t)Zp w>mx||w<mn)w=X3?mn+t-1:mx-t+1;if(w<mn||w>mx)Xj Zc o=w?Z3[w-1]:N,d=w<N?Z3[w]:N;Zi ge=l+Zl[y][d]+Zl[o][x],L9=h+Zl[o][d]Xc dg=Zc(ge&Xm-Zc(L9&Xm,dr=Zc(ge Jh-Zc(L9 Jh Vo Jm=coins[b&4095]*th;Za z=slack+dg*Vi-dr*2e-6-(Yn[w]Ty H1*P+(Yx
[w]-Yx H1*Q+Jm;if(z>Zz){Zz=z;Wh=Jm;kept=w;Jb=dg;Jd=dr;Xj}b>>=12;Vh kept<0)Yc k=kept;V6=Y0{i,j,k});V2=Xk{i,j,k})-1;Je=i+j+k-V6-V2-1;Kj=(Yn[k]Ty H1*p-(Yx[k]-Yx H1*q;Ys}Vf maxBlock,extendC;J6 lift(Yh,Zn&w,Za Jm,Um,RNG&r Xi=Tm;Yr Xh=b-a<c-b;if(Y0 b-a,c-b)>4||c-a<3)Yc Zu keep[8]={};Z4&Qp=Xh?L2:L1;Z4 add=Xx v H8*p=&Qp[Lf*v]Uf z=0;z<Lf;z++)keep[z]|=p[z];}Xc l=Xh?b:a,h=Xh?c:b;Yz=Xh?a:b;k<(Xh?b:c);k++)add(Xu)Xc p Z5,t Z5,n=0,f=0;Yr spread=extendC&&Uy(16)<extendC;Zc Q5=-1;Zb d=0;d<h-l;d Hx k=Xh?l+d:h-d-1,x=Xu;Yr force=keep[x>>6]>>(x&63)&1 Zp!force&&spread&&k==Q5){force=Hd add(x);Vh force Y6 n>=maxBlock)Yc t[n++]=x;if(spread&&((Xh?V0[x]:Uj[x])>1))Q5=k+(Xh?1:-1)Lr p[a+f++]=x;Vh!n||!f)Yc if(Xh){Bi(Lt+a,Lt+b,p+a+f);Bi(t,t+n,p+c-n)Lr{Tb(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Bi(Lt+b,Lt+c,p+a+n)Wn dg=0,de=0,Vm=-w.Vw(m),u=Ug(a-1),v=u;ll po=Yn[a],dc T1 i=a;i<=c;i Hx x=i==c?Ug(c):p[i],y=Ug(i);Zi j=sr(u,x),k=sr(v,y);dg+=Zc(j&Vg-Zc(k&Vg;de+=Zc(j Vt-Zc(k Vt;u=x;v=y;if(i==c)Xj Zc d=Wx(x,i)Zp d>8)Yc Vm+=d*w.U5[x];dc+=(po-Yn[Yi[x]])*T8[x];po+=O[x];Vh H9+dc>B||dg*Kf*Yg-de*2e-6-Z2*dc*Xy+Jm<=Zw*Vm)Yc Bi(p+a,p+c,Lt+a);s.W5(a,c-1);H9+=dc;s.Gi+=dg;s.Ei+=de;s.H0;w.Ta(s,m,Vm);Ys}Ve shock[65536],therm,baseNoise;Vf lenG,keepG;J6 heatBath(Lb,Za Uv,Um,Za&Wh Yb a=(Wq&&Uy(4)Ll)?(Yi[T2]+1)%N:Uy(N)Xc Wp=Y0 N-a,Uy(16)<keepG?V0[Z3[a]]:1+Uy(lenG))Xc b=a+Wp,V4[b-1],lo0=0,hi0=N-Wp;Zb i=a;i<b;i++Ja=Uq];lo0=Xk lo0,J9-i+a);hi0=Y0 hi0,Qi-i+a)Uf v:Qe[u]H7 Vy<a)lo0=Xk lo0,Vy+1);Vl[u]H7 Vy>=b)hi0=Y0 hi0,Vy-Wp);Vh lo0>hi0)Lo l=Ug(a-1),h=Ug(b);Z4 Xo=Lw){Zi z=sr(i,j);Zd Zc(z&Vg*Yg*Kf-Zc(z Vt*2.e-6;}Vo Q0=Z2*Xy*(Ut),beta0=Z2*Xy*(Un)Vo c0=Xo(l,x)+Xo(y,h)-Xo(l,h)-Q0*Yn[a]+beta0*Yx[a];Zq Vs=Kb Vp;Za T=therm/Uv,ss=0;Zc Qo=-1;Za Zz=c0+T*baseNoise*shock[Kb Vp]-Y0 2.e-3,Zw*8);Yz=lo0;k<=hi0+Wp;k++Y6(k>=a&&k<=b)||(k<a?k:k-Wp)<lo0||(k<a?k:k-Wp)>hi0 Xt i=Ug(k-1),j=Ug(k)Vo z=Xo(i,x)+Xo(y,j)-Xo(i,j)-Q0*Yn[k]+beta0*Yx[k]Vo nx=shock[(Vs+k)Vp]*T;if(z+nx>Zz)Zz=z+nx,Qo=k,ss=nx;Vh Qo<0)Yc V6=Y0 a,Qo);V2=Xk b,Qo)-1;Je=Qo<a?a:b;Wo;Wh=Xk 0.,ss);Ys}Vf invK,invQ Z5[12],nr Z5;Yd Ur{Z9 v Hx n=Tl Qf[12];Ye{if(Xd[Wc<-1e6 Ud x=Xd[Wc-Q0*res[u]Xc t=Y0 11,n)Zp n==12&&x<=Qf[11])Zf Y4 t&&x>Qf[t-1])Qf[t]=Qf[t-1],Tq[t]=Tq[t-1],t--;Qf[t]=x;Tq[t]=u;n=Y0 12,n+1);}nr[v]=n;}}Vf layers;Ve K3,Jn,recovery;Ve weightR,limitR,pruneR,H5;Ze array<ll,3>oldKey[24];Vf W6;Vf tick,timeoutR;Ve caution;Vf dead Z5 Z5;Vf nextK,stepK;Z6 Yu turn(Kv,Zh V8&m,Zc Xp Y6 w.U4){Vq;Zd Wn*p=Jt+V6,x=Tw<y){Qn(t,p,Y8*x)Qt,T3;Qn(p+y,t,Y8*x)Lr{Qn(t,T3 Qt+y,p,Y8*x);Qn(p,t,Y8*y)Wn was=w.X9;w.X9+=Xp;Zc Xz=was?w.Y7[V6]:0;ll o=Yn[V6],r=Yx[V6];Yz=V6;k<=V2;k Hx v=Xu;Z4&z=data0[v];Vy=k;Yn[Wz=o+=z.o;Yx[Wz=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Xd[k]=w.U5[v];w.D[k]=b*Xk 0,Xk l,h));w.Y7[Wz=Xz+=w.D[k];Vh w.X9 Y6!was)fill(w.Y7+1,w.Y7+V6+1,0)Zp!was)fill(w.Y7+V2+2,w.Y7+N+1,Xz);Vk Xp)Yz=V2+2;k<=N;k++)w.Y7[k]+=Xp;}s.W4;}Vf Tc;Ve jitterR;Ze RNG twist(235893);J6 Lk(Kv,Zh V8&m,Za room,Um,Zc Wf Y6 Wf==W6)Tc=3;Zc L9=w.Vw(m);oldKey[Wf]={H9,s.Gi,s.Ei};Z4 no=[]Wl{Yc}Xc v=w.Vm(s,m,L9,no)Zp v==w.X7)Yc turn(s,w,m,v);room-=v*Zw;Zc cuts[3]={V6,V6+Tm-Je,Tm}Xc g=-1;Za low=1e5;Yz:cuts)if(k&&k<N Yb x=Z3[k-1],y=Xu Lc Vo z=(e&Xm*Kf*Yg-.002*((e Jh*Kf)-res[x]-L7[y]Zp z<low)g=k,low=z;Vh g>0 Ja=Z3[g-1],v=Z3[g]Xc limit=Y0 Jz[u],stepK)Xc n=Y0 invK,nr[v])Vo Zz=Wf?-Jn:0.,remain=Tl bound=Wf?-Jn-limitR*H5:0.;Za ceiling=Wf?pruneR*H5:0.;V8 more,backup;Zc arg1=N,arg2=N;Zh Yr branch=
Wf&&Tc;Za Xv=Zz,K4=0.;Zc Jo=limit+n;Zc trials=Jo?nextK:0;Zc z0=0,Wp=1;Zc a0=Z3[g-1],b0=Z3[g];Zi L9=Zl[a0][b0]Uf t=0;t<trials;t+=2 Yb z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;Zc i=g,j=g;if(z<limit)j=Yi[PREF[u*24+z]Vp];Y5 i=Yi[Tq[z-limit]]+1;Zc Jk=Wp Zp++z0==Jo)z0=0,++Wp;if(i==j||i==j+1 Xt a=Y0 i,j),b=Xk i,j)Xc xi=i==g?a0:Uq-1],yi=i==g?b0:i==N?N:Uq],xj=j==g?a0:j?Z3[j-1]:N,yj=j==g?b0:Z3[j];Zi one=Zl[xi][yj],two=L9+(i==g?Zl[xj][yj]:Zl[xi][yi]);ll po=Yn[i],pp=Yx[i],O2=Yn[j]-po,P2=Yx[j]-pp;Zc k0=i>j?Xk a+1,b-Jk):Xk 0,a-Jk),k1=i>j?Y0 b-1,a+Jk):Y0 N,b+Jk)Uf X3=0;X3<2;X3 Hx k=X3?k1:k0;if(k==a||k==b)Zf V8 h;Zc L=h.a=Y0 a,k),D=Xk b,k),C=h.b=a+b+k-L-D;h.c=D-1;if(L==V6&&D-1==V2&&C==cuts[1]Tp!w.U4&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8)Xt xk=k?Z3[k-1]:N,yk=k<N?Xu:N;Zi A=one+Zl[xj][yk]+Zl[xk][yi],Z=two+Zl[xk][yk];h.dGi=Zc(A&Xm-Zc(Z&Xm;h.dEi=Zc(A Jh-Zc(Z Jh;h.dC=(Yn[k]-po)*P2-(Yx[k]-pp)*O2;Za rem=room+h.dGi*Kf*Yg-Ko*h.dEi-h.dC*Z2*Xy;Zc d=w.Vw(h)Zp rem+Zw*d<=bound Xt p=w.Vm(s,h,d,Xx z){Zd rem<=Zw*z+bound;}Hw p==w.X7||rem<=Zw*p+bound Ud Kg=room+deltaF(s,h,1,Z2)Vo Kh=Kg-Zw*p;if(Kh<=bound)Zf array<ll,3>Wg{H9+h.dC,s.Gi+h.dGi,s.Ei+h.dEi}Xc ix=Wf;Y4 ix<=W6&&oldKey[ix]!=Wg)ix++Zp ix<=W6 Tp Kh>0 Y6!Y1,h))Zf turn(s,w,h,p);Ys}{Z4 weak=Xx x,Zc y Y6 x==N||y==N)Zd 0.;Za q=res[x]+L7[y]Lc;Zd q-(e&Xm*Kf*Yg+.002*((e Jh*Kf);}Vo opt=Xk{weak(xi,yj),weak(xj,yk),weak(xk,yi)});Kh+=Y0 ceiling,weightR*opt)Zp Wf&&jitterR)Kh-=jitterR*(twist.Yq()>>48)Zp Kh<=H2 Xt x=Z3[L],y=Z3[D-1]Zp tick-dead[x][y]<timeoutR)Kh-=caution*H5;if(Kh<=H2||!Y1,h)Tp Kh>Zz Y6 branch)backup=more,Xv=Zz,K4=remain;Zz=Kh;more=h;remain=Kg;arg1=x;arg2=y;}Vk h.a!=more.a||h.b!=more.b||h.c!=more.c){backup=h;Xv=Kh;K4=Kg;}bound=Xk bound,H2-ceiling);}}Vh more.b Y6 Lk(s,w,more,remain,Lu,Wf-1))Ys dead[arg1][arg2]=tick;if(backup.b&&Tc){--Tc;if(Lk(s,w,backup,K4,Lu,Wf-1))Ys}}}V8 inv;inv.a=V6;inv.c=V2;inv.b=cuts[1];inv.dC=-Kj;inv.dGi=-Jb;inv.dEi=-Jd;turn(s,w,inv,-v);Yc}Yt Survival{Zc H4=0,n Z5,X1 Z5;Yu Ta(Yw){++H4 Qd Ja=Xu,v=Ug(k+1)Zp n[u]&&X1[u]==v)n[u]++;Y5 n[u]=1,X1[u]=v;}}Za strength Y2 J8 n[a]&&X1[a]==b?Y0 1.,Za(n[a])/Xk H4,1)):0.;}}U7;Yt Trellis{using U64=Zu;Ze V1 M=3841,H=8192,K=12288,J=4096;Yt Arc{J1 v,Q5;};Yt Front{Zc tail,Yq;Za score;};Yt Set{U64 Wg;Zc head;ll U8;U64 sig;};Yt Map{Set Wr[M+1]Xc Yv=0;Zc Qp[H]={};X5 Ws[4][J],Yq[4][M+1];Yu Wt){Yv=0;memset(Qp,0,sizeof(Qp));memset(Ws,0,sizeof Ws)Wn slot(U64 x){Zq g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Y4 Qp[g]&&Wr[Qp[g]].Wg!=x)g=(g+1)&(H-1);Zd g Wn add(U64 x,U64 sig=0 Yb&i=Qp[slot(x)]Zp!i){i=++Yv;Wr[i]={x,-1,0,sig};Uc<4;b++H8&w=Ws[b][(sig>>(b*12))&(J-1)];Yq[b][i]=w;w=i;}}Zd i;}}tables[2];Front line[2][K];Arc choice Z5[K];X5 p[M]Z5;U64 Wg[512],Qx[M],tag Z5,K5[M]Xc n=0;Zc size=3840;Za Xz=0.283,Yq=Xz;Trellis(){RNG r(93979)Uf z=0;z<512;z++){Wg[z]=(Kb&~511ull)|z;if(z<505)tag[z]=Kb&~(U64(J-1)<<((z&3)*12));}}Yu save(Yw,Za Vc Y6 Vc<Yq||n>=size||n>=M-1)Zd;copy_n(Jt,N,p[n++]);Yq+=(.985-Xz)/size;}Yu solve(Zk,Za Td,Zc U9=0,Za Z2=1.){copy_n(Jt,N,p[n])Xc r=n+1-U9;Wa(Qx,r,0);Wa(K5,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->Wt);x->Wr[x->add(0)].head=0;u[0]={N,-1,0}Vo Wi=Yg*Kf;Za Zz=Wd;Zc end=-1,idx=-1;Za Wh=0;Z4 w=[&]Y2{Zi h=Zl[a][b];Zd(h&Xm*Wi-(h Jh*Ko;}Xc by[M]Qd Y6!(k&3)&&Zv>Td)Xj y->Wt);Y9<r;j Hx v=p[j+U9][k];Qx[j]^=Wg[v];K5[j]^=tag[v];by[j]=y->add(Qx[j],K5[j])Wn q=0;Zc ref=Xu,Q1=k?Z3[k-1]:N;Wh+=w(Q1,ref)Ty[k]*T8[ref]*Xy*Z2;Zb h=1;h<=x->Yv;h++){Set&Q4=x->Wr[h]Zp Q4.head<0)Zf Uc<
4;b++)Zb t=y->Ws[b][(Q4.sig>>(12*b))&(J-1)];t;t=y->Yq[b][t]){U64 Xp=Q4.Wg^y->Wr[t].Wg;Zc z=Xp&511 Zp(z&3)!=b||z>=N||Xp!=Wg[z]||lo[z]>k||hi[z]<k Ud Kg=-1e30;Zc arg T1 i=Q4.head;i>=0;i=u[i].Yq Qh f=u[i].score+w(u[i].tail,z)Zp f>Kg)Kg=f,arg=i;}Kg-=Q4.U8*T8[z]*Xy*Z2;Set&to=y->Wr[t];to.U8=Q4.U8+O[z]Zp q>=K)Zf choice[k][q]={(J1)z,(J1)arg};v[q]={z,to.head,Kg};to.head=q;if(t==by[r-1]Yb X1=k+1<N?Z3[Wz:N;Za f=Kg-Wh+w(z,X1)-w(ref,X1)Zp f>Zz)Zz=f,end=k,idx=q;}++q;}Vh!q)Xj Qg(Ka;Qg(x,y);Vh end<0)Zd;Z4 ans=Z3;Yz=end;k>=0;k--H8 a=choice[k][idx];idx=a.Q5;ans[k]=a.v;Vh X4(ans)&&scoreF(ans)>s.F()+Wd Y6 fullCost(ans)<=B)s.Wt ans),Yj Vk Z2<2.5&&Zv<Td)solve(s,Td,U9,Z2==1.?1.5:2.5);}}};Ze Trellis net;Yt Flow{Zu known Z5[8]={};X5 Q5 Z5={},Lh Z5={}Xc periods=Tl turn=1.,nov=1.,response=1.,switched=-1.;Yu observe(Yw,Za Xf Yb dif=0,add=0,dist=0 Qd Ja=Xu,v=k==Hz?N:Z3[Wz;Zu&Qp=known[u][v/64],h=Qa(v&63);dif+=v!=Q5[u];add+=!(Qp&h);Qp|=h;dist+=Y0 12,abs(Lh[u]-k));Lh[u]=k;Q5[u]=v;Vh++periods==1)Zd;Za z=dif+.03*N;turn+=.2*(Za(dif)/N-turn);nov+=.2*(add/z-nov)Vo movement=V5 dist/(9.*z)-(1.23-.46*Xf),-.55,.55);response=exp(0.5625*movement)Vo detect=nov;if(switched<0&&Xf<K3&&Xf>=.18&&detect<0.07){switched=Xf;K3=Xf;}}}Kx;Yt Pivot{Zc mode=1,extent=12,outer=5;Zc every=2048,bias=5;Za heat=.35,Xz=.28;Yt Option{ll Xb;Za Wg;Zc cut,Kh,risk,Xp;};Yt List{Option a[16]Xc n,edge;Yu put(Option q Yb j=n++;Y4 j&&a[j-1].Wg<q.Wg)a[j]=a[j-1],--j;a[j]=q;}};Yt Pick{V8 m;Zc mid=0,Xp=Tl Xo=0,Wg=0;};Ve jitter(Za amp,Zq seed,Zc u,W2 amp*shock[((seed^Zq(u*509+v))*0x9e3779b9u)Hy];}Yr choose(Yw,Zh Zn&w,Zc h,Um,Za Jm,Za scatter,Zq seed,Pick&ans){List X2[41],Xh[41]Xc sizes[2]={};Vj Wi=Yg*Kf;Zh Yr clean=Ba+s.G>=1.;V9 f=Z3[h-1],t=Z3[h];Zq Bh=Zl[f][t]Uf X3=0;X3<2;X3 Hx n=X3?N-h:h;Z4 groups=X3?Xh:X2;Zb Q6=0;Q6<=Y0 n-1,extent);Q6 Hx i=X3?h+Q6:h-Q6;Zc u=X3?Uq]:Uq-1]Zp Wx(u,h-1+X3)>8||(!Q6&&mode==2))Zf Z4&q=groups[sizes[X3]];q.n=0;q.edge=u Zp!Q6)q.put({0,0,h,0,0,0});Y5 Zb Wp=1;Wp<=Y0 n-Q6,outer);Wp Hx c=X3?i+Wp:i-Wp;V8 m;V6=X3?h:c;Je=i;V2=(X3?c:h)-1 Zp!Y1,m))Xj Zc Xp=w.Vm(s,m,w.Vw(m),[]Wl{Yc}Hw Xp==w.X7 Xt p=c?Z3[c-1]:N,d=c<N?Z3[c]:N;Zq L9=Zl[p][d]+Zl[Uq-1]][Uq]];Zq Li=X3?Zl[p][t]+Zl[Uq-1]][d]:Zl[p][Uq]]+Zl[f][d]Xc g=Zc(Li&Xm-Zc(L9&Xm,r=Zc(Li Jh-Zc(L9 Jh;ll money=(Yn[Tm]Ty H1*(Yx[i]-Yx[V6])-(Yx[Tm]-Yx H1*(Yn[i]Ty[V6]);q.put({money,g*Wi-r*Ko-money*Z2*Xy-Xp*Zw,c,g,r,Xp});Vh q.n)++sizes[X3];}}Xa<sizes[0];a++)Uc<sizes[1];b++H8&x=X2[a];Z4&y=Xh[b]Xc u=x.edge,v=y.edge Zp(u==f&&v==t)||(mode==3&&u!=f&&v!=t))Zf Zq e=Zl[Wc Xc g=Zc(e&Xm-Zc(Bh&Xm,r=Zc(e Jh-Zc(Bh Jh Vo center=g*Wi-r*Ko+Jm;Za noise=jitter(scatter,seed,Ka Vo Qw-1.e-12;Ya<x.n;i++H8&l=x.a[i]Zp clean&&l.Wg+y.a[0].Wg<cutoff)Xj Y9<y.n;j++H8&z=y.a[j]Zp clean&&l.Wg+z.Wg<cutoff)Xj V8 m;V6=l.cut;V2=z.cut-1;Je=Kk+1;m.j=Vy;Jb=g+l.Kh+z.Kh;Jd=r+l.risk+z.risk;Kj=l.Xb+z.Xb;Zc Xp=l.Xp+z.Xp;Za d=Ub,1,Z2)-Zw*Xp;if(d+Jm<=0 Ud X9=d+Jm+noise;if(X9>ans.Wg)ans={m,h,Xp,d,X9},Qw-1.e-12;}}}Zd ans.mid!=0;}Yd apply(Kv,Zh Pick&ans H8&m=ans.m;Zc h=ans.mid;Z4 b=Lt Zp Je<h)rotate(b+V6,b+Je,b+h)Zp m.j>h)rotate(b+h,b+m.j,b+Tm);T4 s.W4;w.Ta(s,m,ans.Xp);}Yr drive(Kv,RNG&r,Za Uv,Um Yb h=1+Uy(Hz)Zp Wq&&Uy(8)<bias)h=Y0 Hz,Yi[T2]+1);Pick a;Zq seed=Kb Zp!choose(s,w,h,Lu,coins[seed&4095]/Uv,heat/Uv,seed,a))Yc apply(s,w,a)Zp!w.X9)Yj Ys}};Yd refreshValues(Yw){Xa<N;++a){BESTV[a]=-1e9;Zb c:X6[a])BESTV[a]=Xk BESTV[a],sv(a,c)*Yg Us(a,c)-L8*L7[c]);}}Yd mirror(Kv,Zq Zs){Bc=!Bc;Qg(O,T8);Qg(Qe,T9);Qg(L1,L2);Tb(topo
.Ym,topo.Qk);Vx Yb l=lo[i];lo[i]=Hz-hi[i];hi[i]=Hz-l;data0[i]={Zc(O H1,H3};Qg(res[i],L7 H1;xc[i]=0;Y9<i;j++){Qg(SR[i*N+j],SR[j*N+i]);Qg(Lj[W3,Lj[j]H1;Qg(tax[W3,tax[j]H1;Qg(Xd[W3,Xd[j]H1;Qg(dead[W3,dead[j]H1;}}Zb t=0;t<Ql;t Hx a Z5;Wa(a,N,-1);Yf Yb Qu[t]Zp v>=0)a[v]=u;}Ye Y3.Yq[u][t]=a[u];}Y3.indexRows();Z4 flip=[&](Zo&x){Tb(x.p.Ym,x.p.Qk);x.W5(0,Hz);};Qg(V0,Uj)Zp U7.H4){Survival tmp{};tmp.H4=U7.H4;Wa(tmp.X1,N,-1)Kw Yb b=U7.X1[a]Zp b>=0)tmp.X1[b]=a,tmp.n[b]=U7.n[a];}U7=tmp;Vh Kx.periods Yb L9 Z5;Wa(L9,N,N)Kw){L9[Kx.Q5[a]]=a;Kx.Lh[a]=Hz-Kx.Lh[a];}copy_n(L9,N,Kx.Q5)Kw){Kx.known[a][N/64]&=~(Qa(N%64));Uc<a;b++H8&x=Kx.known[a][b/64];Z4&y=Kx.known[b][a/64]Zp((x>>(b%64))^(y>>(a%64)))&1)x^=Qa(b%64),y^=Qa(a%64);}}}flip(s);flip(K2);w.Wt s)Qd)w.Y7[Wz=w.Y7[k]+w.D[k];Ya<Hh;i++)Tb(net.p[i],net.p[i]+N)Xc lower Z5,upper Z5;Yf Yb a=J9,b=Qi Uf v:Qe[u])a=Xk a,Vy+1);Vl[u])b=Y0 b,Vy-1);lower[u]=a;upper[u]=b;}Vj local=.47,dis=.65,Xb=.72;Ye V7(Xd[Wc>-100. Yb i=Kk,j=Vy;Z4 penalty=Xx a,Zc k,Zc d Yb Qo=k-(d<k)Vo charge=Za((Yn[k]Ty[d])*T8[a]-(Yx[k]-Yx[d])*O[a])*Xy;Zc Jk=Xk 0,Xk lower[a]-Qo,Qo-upper[a]));Zd Xb*V5 charge,-.4*H5,2.*H5)+dis*H5*Y0 1.,.24*Jk);}Vo fee=Y0 penalty(u,j,i),penalty(v,Tz,j));Xd[Wc=sv(Ka*Yg-Ku(Ka-.075*Tn-local*(fee+H5*.55*abs(i-j)/N);}Ji;Jv;}Ze V1 archEvery=32,archLen=5;Ze constexpr Za archStart=.29,archHeat=1.3;J6 arch(Kv,RNG&r,Za Uv,Um Ja=Uy(N)Zp Wq&&Uy(3)Ll)u=T2 Xc v=Lv[Uy(32)]Vp;if(Uy(3)Ll&&nr[u]){v=u;u=Tq[Uy(Y0 nr[v],5))]Wn b=Kk+1,c=Vy Zp b+2>c)Lo l=Y0 b,1+Uy(archLen)),q=Y0 N-c,1+Uy(archLen)Hw Uy(2))l=Uj[u]Zp Uy(2))q=V0[v]Xc a=b-l,d=c+q;if(a<0||d>N)Lo lo0=Xk{b+1,J9-4,V3-5}),hi0=Y0{c-1,Qi+6,Vu+5}Hw hi0<lo0)Yc ll L=Un,R=Yn[d]Ty[c],P=Ut,Q=Yx[d]-Yx[c]Xc V4[d-1],i=a?Z3[a-1]:N,j=d==N?N:Z3[d],f=Z3[b],t=Z3[c-1];Zq add=Zl[i][f]+Zl[t][j]+Zl[Wc;Zq sub=Zl[i][x]+Zl[u][f]+Zl[t][v]+Zl[y][j]Vo temp=archHeat/Uv;Za Zz=0;Pivot::Pick ans;Zb h=lo0;h<=hi0;h Hx k=Z3[h-1],z=Z3[h];Zq A=add+Zl[k][x]+Zl[y][z],B0=sub+Zl[k][z];V8 m;Tr=b;m.j=c;V2=d-1;Jb=Zc(A&Xm-Zc(B0&Xm;Jd=Zc(A Jh-Zc(B0 Jh;Kj=(Yn[h]Ty[b])*P-(Yx[h]-Yx[b])*L+(Yx[c]-Yx[h])*R-(Yn[c]Ty[h])*Q;Za K4=coins[Kb&4095]*temp;Za raw=Jb*Yg*Kf-Jd*2.e-6-Kj*Z2*Xy+K4;if(raw+Zw*w.Vw(m)<=Zz)Zf V8 p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;Z4 no=[]Wl{Yc}Xc X2=w.Vm(s,p,w.Vw(p),no)Zp X2==w.X7 Xt Xh=w.Vm(s,p2,w.Vw(p2),no)Zp Xh==w.X7 Ud Xp=Ub,1,Z2)+K4-Zw*(X2+Xh)Zp Xp<=Zz||!Y1,p)||!Y1,p2))Zf Zz=Xp;ans={m,h,X2+Xh,Xp,Xp};Vh!ans.mid)Yc Pivot::apply(s,w,ans)Zp!w.X9)Yj Ys}Yt Drift{J1 lag[32]Z5;Zc at=Tl ema=-1;Za observe(Yw,Zc n,Za goal,Zc Kn,Za Te,Za Q0 Yb different=0,index=at++%n;Vx Ja=Uq],v=Ug(Tz);different+=lag[index][u]!=v;lag[index][u]=v;Vh at<=n)Zd 1.;Za ratio=(different+.05*N)/(Kn+.05*N)Vo ref=(N*(1.-exp(-Te*8192*n*.46/N))+.05*N)/(goal+.05*N)Vo rel=V5 ratio/ref,.35,2.5)Zp ema<0)ema=rel;ema+=.17*(rel-ema);Zd pow(ema,Q0);}}drift;Yd anneal(Zk,X8,Ln,Za heat=Ui,Za mu0=Bb Y6 heat>.5&&N>=50)K1(Qm+s.G));Vj curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;V9 mode=1,Yy=4,bias=6;Vj factor=2.09,initprice=0.71,pEnd=0.747;scan=2;term=.6;Za qq=1./L5;Jl=29000/(qq*100+.002);U1){xc[i]=0;Y9<N;++j)Lj[W3=Zc(Jl*(qq*sv(i,j)-Ku(i,j)));}Jl*=Xy;Vj live=0.874,kept=1.4,rho=.27,Kz=.05;Za ema=-1;Zc hist Z5;Vx)hist[Uq]]=Ug(Tz);V9 chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Za&d:shock Qh u=(Zt(1048576)+.5)/1048576.;d=-log(-log(u));}weightR=.9;limitR=.5;pruneR=.7;H5=Uo;layers=7;recovery=2.18;nextK=30;stepK=5;K3=.34;Vj grantW=0.76,gateW=1,radiusW
=1.5;V9 freq=8;caution=.6;timeoutR=17;Vj lose=2.52;invK=stepK;if(invK&&N>=50)Ur Vo Xf=0;Vj ramp=lose*1.875,pivot=.018;V9 liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Ya<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP=5;conf=1.5;Q1=.06;rent=.05;Zh Yr adapt=N>=20,Xq=heat>0.5;if(Xq){Ql=Y3.slot=0;Wa(V0,N,1);Wa(Uj,N,1);}Za Vi=0.001+38.0*Y0 0.01,Yg)Vo T0=adapt?Vi*(Xq?0.38:0.135):heat*estimateT0(s,Vb,1)Vo Tend=adapt?Vi*0.055:T0*1e-4;Za Uv=Ui/T0,adj=Bb;long X1=Tl Xz=Zv,invDur=Ui/Xk 1e-9,Z1-Xz);Yj long Uw=0,Vd=0;Zn Hv;Zo peak;Za K6=-Z8;Zc arcs=0 Zj Zh Z4&Qp:T9)arcs+=Zc(Qp Yl);Zh Zq Zs=N<50?0u:(4*arcs<N?6:13);V9 fq=15-mode;if(Zs)initQ(Zs);Yr H6=Hi&&H9<=B;if(H6){Wa(Hv.U5,N,4);Hv.Wt s);Hv.U4=Hd Ye if(J9||Qi!=Hz)Hv.U4=Zr}Za control=Ui;Zc Wj=0;Vj extra=(Hi)?initialExtraPrice(s):Bb;Za Zw=Bb,Z2=Ui;Z4 Tf=[&](){H6=false Zp!Wy)Zd;Z4 p=Qy(Z3)Zp X4(p)&&Uu<=B)s.Wt p);Y5 s=K2;Wy=0;Yj}Vo Jp=.625;Za Tg=.45;Za wave=.34,wake=0;Zc pairA Z5,pairB Z5,paid Z5,np=0;Z4 clearWave=[&](Y6!Q3)Zd;Ya<np;i Hx a=pairA[i],b=pairB[i];SR[a*N+b]-=Zq(paid H1<<17;Zl[a][b]-=Zq(paid H1<<19;}Q3=Zr np=0;Lz.syncGE(Hw!Wy)Yj};constexpr Za sens=.92,goalTune=1.1,startLag=.28;V1 tau=15;Ze Pivot dual;RNG pivotRng(Vb.s^0xabb195c18ULL)Zj;;Vd++Y6(Vd&255)Ll Qh t=Zv;tick=1+timeoutR+Zc(Vd>>10)Ly*invDur;Xf=Vc;if(Q3&&(Vc>=wake||Vc>=Tg||Vc>=Jp||Vc>=.965))clearWave(Hw H6&&!Q3&&Vc>=wave&&Vc<.925&&Vc+.01<Tg&&Vc+.009<Jp){wave=Vc+.036;wake=Vc+.007;Zc amount=V5 Zc(1.8e6/Uv),60,520);Yz=1;k<N;k Hx a=Z3[k-1],b=Xu Zp Bj[a]<8||pivotRng.Z0(10)Ud loss=res[a]+L7[b]-sv(W0*Yg+Ku(W0 Zp loss<-.55*H5)Zf pairA[np]=a;pairB[np]=b;paid[np++]=amount;SR[a*N+b]+=Zq(amount)<<17;Zl[a][b]+=Zq(amount)<<19;}Q3=Hd Lz.H0;Vh H6&&Vc>=Tg&&Vc<.956&&!(Vd&16383)){Tg+=.25;mirror(s,Hv,Zs);K6=-1e20;Z4 invert=[](Z4 Qp Yb Q5 Z5;Wa(Q5,N,-1);Vx)if(Qp[i]>=0)Q5[Qp[i]]=i;copy_n(Q5,N,Qp);};invert(hist);Yk<Y0 tau,drift.at);k++)invert(drift.lag[k]);Vh H6&&Vc>=archStart&&!(Vd&(archEvery-1)))Y9<Xk 1,256/archEvery);j++)Uw+=arch(s,Hv,Vb,Uv,Lu)Zp H6&&dual.mode&&Vc>=dual.Xz&&Vc<.982&&!(Vd&(dual.every-1))&&dual.drive(s,Hv,pivotRng,Uv,Lu))++Uw;if(Hi&&Vc>=.08+U7.H4*.15)U7.Ta(s)Zp Hi&&!(Vd&16383))Kx.observe(s,Vc)Zp Hi Y6!Hh&&Vc>=net.Yq){K1(Yg);Ji;}net.save(s,Vc);Vh Hi&&Vc>=Jp&&Vc<.975&&!U0){Jp+=.085;Zo b=K2;Za f=U3;net.solve(b,Z1,Xk 0,Hh-960)Hw U3>f+Wd&&U3-s.F()+Zw*Wy>(Z2-1)*(K2.Xb-H9)*Xy){s=K2;if(H6){Wy=0;Hv.Wt s);}}Vh N>=20&&(Vd&16383)Ll Y6!Vd||(Vd&Vg==0)Jv;Vh Zs Y6(Vd&8191)Ll)updateCoalitions(s,Vb)Zp Xq&&(Vd&4095)Ll Qh f=s.F(Hw f>K6){peak=s;K6=f;Vh(Vd&Vg==0){Y3.save(peak);K6=-Z8;}Vh(Vd&511)Ll Ja=Jc Vd>>8)%N);rerank(s,u);rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,Zs);fillQ((u+1)%N,Zs);Vh Xq)Z2=Ui+initprice*extra*Xk Bb,Ui-Vc/pEnd);Vk mu0>Bb)Z2=Ui+mu0*Xk Bb,Ui-1.2*Vc);Vh H6 Qh u=Vc/stopsoft;if(u>=Ui)Tf();Y5{if(Vd&&!Wy)++Wj;if(Vd&&(Vd&8191)Ll){control=V5 control*exp(.10*(CH*.18-Wj/32.0)),.04,4.0);Wj=0 Zp!Hv.U4&&(Vd Vp)Ll)Hv.adjust(s);}Zw=Vi*.075*.25*control*pow(2.0/.075,u*u);}Vh adapt&&Vd&&(Vd&8191)Ll Qh rate=(Uw-X1)/8192.0;Za decay=Zs&&Xq?fade:0.01;Za Te=factor*(Zs?1.2:Ui)*(Xq?0.019:0.003)*pow(decay,Vc*(1+curve*(1-Vc))*cooldown)Xc changes=0;Vx Yb&h=hist[Uq]],v=Ug(Tz);changes+=h!=v;h=v;}Za goal=N*(1-exp(-kept*Te*8192/N))Vo ratio=changes/(goal+.02)Zp Hi){ratio*=Kx.response;if(Vc>=startLag)ratio*=goalTune*drift.observe(s,tau,goal,changes,Te,sens);Vh ema<0)ema=ratio;ema+=(ratio-ema)*rho;Za step=V5-Kz*log(.025+live*ema+(1-live
)*rate/(Te+1e-6)),-.06,.06);adj=V5 adj+step,-1.8,Ui);X1=Uw;}Uv=Ui/(T0*pow(Tend/T0,Vc)*exp(adj));}Jn=recovery/Uv;if(Xf>=K3){Yr late=Xf>.57;layers=late?16:8;Jn*=late?1.6:1.12;jitterR=.14*H5/65536;}V8 m;Za Wh=-1;if(Zs&&Vd%GRate==0 Y6!heatBath(Ju,Uv,Z2,H6?Zw:0,Wh))Zf}Vk Zs&&(Vb.s>>60)<(Zq)mode Y6!((Vb.s&7)?braid(Ju,Yy,bias):four(Ju,Yy,bias)))Zf}Vk Zs&&Jc Vb.s>>60))<mode+fq Y6 Wl(Vb.s>>48&15)<chance Y6!fan(Ju,Uv,Lu*Y0 10,Wy),Wh))Zf}Vk!quick(Ju))Zf}Vk!propose(Ju,Zs)Ud d=Ub,1,Z2)Zp H6 Yb L9=Hv.Vw(m)Vo Jm=Hu;Z4 rescue=[&](Za bump Y6 Xw||Xf<pivot)Zd;Za grant=Jm*(lose+Xf*Xf*ramp)Zp Xf>=K3+.01&&d+grant<=bump&&Jc Vb.s>>34)&15)<freq Y6 d+grant+radiusW*H5<=bump)Zd;Z4 loss=[&]Y2{if(a<0||b>=N)Zd 0.;Zc V4[b]Lc;Zd res[x]+L7[y]-(e&Xm*Kf*Yg+(e Jh*Ko;}Vo opt=Xk{loss(V6-1,Je),loss(V2,V6),loss(Je-1,Tm)});grant=gateW*grant+grantW*opt;Vh d+grant>bump&&Y1,m)){W6=Xf>=K3?layers:0;if(Lk(s,Hv,m,d+Jm,Lu,W6)){++Uw Zp!Wy)Yj}}}Zp d+Jm+Zw*L9<=0){rescue(0);Zf}Z4 U6=Xx x){Zd d+Jm<=Zw*x;}Xc Xp=Hv.Vm(s,m,L9,U6)Zp Xp==Zn::X7||U6(Xp)Y6!Xw&&Xf>=pivot Yb z0=Z3[V6],z1=Z3[Je]Xc pay=Hv.U4?0:Hv.Xd[V6]*Hv.Xe(z0,V6+Tm-Je)+Hv.Xd[Je]*Hv.Xe(z1,V6);rescue(Zw*(pay-L9));}Zf Vh!(Xw==2?fourPrec(W1:Xw?K0(W1:Y1,m))Y6!Xw&&Zc(Vb.s>>50&15)<liftR&&lift(s,m,Hv,Jm,Lu,Vb)){Uw++Zp!Wy)Yj}Zf Vh!Xw)turn(s,Hv,m,Xp);Y5{Vq;Hv.Ta(s,m,Xp);}}Y5{if(d<0&&d+(Hu)<=0 Tp!Q2(W1)Zf Vq;}Uw++Zp!Wy&&(d>0||H6||Z2!=Ui)&&H9<=B)Yj}clearWave();Tf();Yj Wq=0;}Ze uint16_t J2 Z5 Z5;Vf Vn=0;Yd buildNetEdges(Y6!Hh){Vn=0;Zd;}U1)memset(J2[i],0,sizeof(uint16_t)*N)Uf r=0;r<Hh;++r){Zh X5*Qp=net.p[r];Yk+1<Hk)J2[Qp[k]][Qp[Wz]++;}Vn=Hh;}Lm J3 Y2{if(a<0||b<0||a>=N||b>=N||!Vn)Zd Bb;Zd Y0 Ui,Za(J2[a][b])/Vn);}Yt Band{using U64=Zu;Yt Ki{U64 a,b;Ki operator&(Ki x)J8{a&x.a,b&x.b};}Ki operator|(Ki x)J8{a|x.a,b|x.b};}Yu mark(Zc k){(k<64?a:b)|=Qa(k&63);}Yu del(Zc k){(k<64?a:b)&=~(Qa(k&63))Wn Ws()J8 a?Xn(a):64+Xn(b)Wn pop(Y6 a Yb i=Xn(a);a&=a-1;Zd i Wn i=Xn(b)+64;b&=b-1;Zd i;}Yr has(Zc k)J8((k<64?a:b)>>(k&63))&1 Wn Yv()J8 __builtin_popcountll(a)+__builtin_popcountll(b);}operator Yr()J8 a||b;}};Ze Ki Y7(Zc i){Zd{i<64?(Qa i)-1:He,i<=64?0ULL:(Qa(i-64))-1};}Ze V1 M=128,H=1<<16,W=1024,K=24;Yt Job{Zc at,to,early,late,Q4,X1,Wp,Z1;ll o,p;Ki Qe,pref;};Yt Line{Ki rem,due;Zc tm,X1;Zq hash;Za Xo;};Yt Ed{Za raw,f;Zq code;Zc src;J1 J4;};Yt Back{J1 father,J4;}Xc Yy=244,degree=15,Jo=112,cap=6;Za W7=1.;Za fee=0.188,noise=.044,alpha0=.24,disp=.12;Zc cutbin[W*(K+8)]Vo margin=.11,bins=126;Za noise0[4096]Vo wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Z5={}Xc tries=5,land=2;Za breadth=1.04,capRange=.6,wide=1.4;Hn>select(Yw,X8 Yb n=Y0{N,126,Jo/2+Zt(Jo)}Hw Qc>=chance Yb Xz=Zt(N-n+1)Zp Zt(5)Ll)Xz=Zt(2)?0:N-n;Wa(brk,N,1);Zd{Xz,Xz+n}Wn Yv=Y0 land,(n+10)/11)Vo K7=Uo,cash Z5,Kg Z5;Zc Kp Z5,center[2]Xc X2=N,Xh T1 i=1;i<N;i Hx a=Uq-1],b=Uq]Vo ev=sv(W0*Yg-Ku(W0;cash[i]=(ev-grip*(res[a]+L7[b]))/K7+mix*(Vn?J3(W0:U7.strength(W0);Kp[i-1]=i;}cash[0]=.5;Za g=1.e6;Zc Ws=Zt(N),Xv=Zt(N)Uf r=0;r<tries;r Hx i=1+Zt(Hz),a=Uq-1]Xc num=Y0 Jz[a],14)Zp!num Xt u=X6[a][Zt(num)]Xc j=Kk Zp!j||abs(j-i)<n/6||abs(j-i)>capRange*N Ud b=cash[i]+cash[j]+(res[a]+L7[u]-sv(a,u)*Yg+Ku(a,u))/K7;if(b<g)Ws=i,Xv=j,g=b;}center[0]=Ws;center[1]=Xv;Za fuzz=wobble*(.5+Qc)Vo w=wide*Y0 N,Xk n,Zc(n*(1+Qc))))Uf i=1;i<N;++i Yb d=N;Y9<Yv;j++)d=Y0 d,abs(i-center[j]))Vo z=(d*Yv-.42*n)/w;Za near=z;Kg[i]=near+breadth*cash[i]-fuzz*shock[Va Vp];brk[i-1]=0;}J0(Kp,Kp+n-1,Kp+Hz,[&]Y2{Zd Kg[a]<Kg[b];});Yk<n-1;k Hx i=Kp[k];X2=Y0 i,X2);Xh=Xk
i,Xh);brk[i-1]=1;}X2=Xk 0,X2-1);Xh=Y0 N,Xh+1)Zp X2<n/6)X2=0;if(N-Xh<n/6)Xh=N;Zd{X2,Xh}Wn K8=0,tab[H]={},loc[H],own Z5,Q7[M],Uk;Zq Wg[M]Vo Xo[M][M],share[M],Q1[M],Wi,K7;ll po[M],pp[M]Xc pi[M];Job J4[M];Ed pool[W*(K+8)];Line X0[W],after[W];Back route[M][W];Band(){RNG gen(212733)Zj Z4&x:Wg)x=gen.Yq();}Za w Y2 Zh{Zi e=Zl[a][b];Zd(e&Xm*Wi-(e Jh*Ko;}Yu prepare(Yw,X8,Zc l,Zc r,Yr Tx){K7=Uo;Wi=Yg*Kf;Zc m=0;Wa(own,N,-1)Uf i=l;i<r;Yb j=Tz;Y4 j<r&&!brk[j-1])++j;Job&z=J4[m++];z.at=i;z.to=j;i=j;}Uk=m;if(Tx)Tb(J4,J4+m);po[0]=pp[0]=pi[0]=0;Ya<m;i++H8&z=J4[i]Xc a=z.at,b=z.to;Zc low=0,K6=N;Wm Ja=Xu;own[u]=i;low=Xk low,J9-k+a);K6=Y0 K6,Qi-k+a);}z.Wp=b-a;z.early=Tx?r-K6-z.Wp:low-l;z.late=Tx?r-low-z.Wp:K6-l;z.o=Un;z.p=Ut Zp Tx)Qg(z.o,z.p);z.Q4=Z3[Tx?b-1:a];z.X1=Z3[Tx?a:b-1];po[Tz]=po[i]+z.o;pp[Tz]=pp[i]+z.p;pi[Tz]=pi[i]+z.Wp;Q7[i]=i;}sort(Q7,Q7+m,Lw){Zd J4[i].late<J4[j].late;});Ya<m;i++)J4[Q7[i]].Z1=i;Zc Vw=l?Z3[l-1]:N,Yq=r<N?Z3[r]:N;J4[m].X1=Tx?Yq:Vw;J4[m].Q4=Tx?Vw:Yq;Z4 arc=[&]Y2{Zd Tx?w(b,a):w(W0;};Xa<=m;a++Ja=J4[a].X1,b=a==m?0:a+1,v=J4[b].Q4;Za z=arc(Ka;Q1[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(Tx?L7[u]-res[v]:res[u]-L7[v]))+alpha0*(Tx?L7[u]:res[u]));}Ya<=m;i++){Job&d=J4[i];d.pref={};d.Qe={}Zp i<m)Yz=d.at;k<d.to;k Hx v=Xu;Zb a:(Tx?T9[v]:Qe[v])H7 own[a]>=0&&own[a]!=i)d.Qe.mark(own[a]);}Za Qf[K]Xc nn=0,ind[K]Xc k=i==m?0:Tz;Y9<=m;j++Qh Vm=arc(d.X1,J4[j].Q4)-Q1[j]+share[j?j-1:m]-share[i];Xo[W3=Vm/K7;if(Vn&&j!=m&&j!=i&&j!=k Qh ns=Tx?J3(J4[j].Q4,d.X1):J3(d.X1,J4[j].Q4)Zp ns>0.01)Vm+=0.12*K7*ns;Vh j==m||j==i||j==k Ud z=Vm-disp*K7*(.014*abs(pi[k]-pi[j])+.2*Y0 4,Xk{0,J4[j].early-pi[k],pi[k]-J4[j].late}))Hw nn==degree&&Qf[nn-1]>=z Xt t=Y0 nn,degree-1);Y4 t&&Qf[t-1]<z)Qf[t]=Qf[t-1],ind[t]=ind[t-1],--t;Qf[t]=z;ind[t]=j;nn=Y0 nn+1,degree);}Y9<nn;j++)d.pref.mark(ind[j]);}}Yu scan(Zk,X8,Zc l,Zc r,Yr Tx,Za Td){prepare(s,Vb,l,r,Tx)Xc m=Uk;Line*x=X0,*y=after;x[0]={Y7(m),Y7(m),0,m,0,0}Xc n=1,Zz=-1,ix=Tl K6=1.e-12,low=-1.;Zc owner=0,id0=-1;Za ev=fee*K7*(.4+1.2*Qc),eta=noise*K7*1.7*Qc Vo inv=W7*Xy/K7;ev/=K7;eta/=K7;Ya<4096;i++)noise0[i]=eta*shock[Va Vp];Yk<m&&n;k++Y6!(k&3)&&Zv>Td)Xj Zc num=0;K8++Xc counts[256]={}Vo floor=low-margin;Ki suffix={~Y7(k+1).a&Y7(m).a,~Y7(k+1).b&Y7(m).b};Y9<n;j++H8&t=x[j];Ki a=t.rem;Zc w=Q7[t.due.Ws()],expires=J4[w].late,at=t.tm;if(expires<at Xt v=t.X1;Ki heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Xc gaps=heads.Yv();Ki Kq=(heads|J4[v].pref)&a;Zc Bh=heads.Ws(Hw Bh+1<m&&a.has(Bh+1))Kq.mark(Bh+1)Zp expires==at)Kq={},Kq.mark(w);Y4 Kq Yb i=Kq.pop();Z4&z=J4[i]Zp z.early>at||z.late<at||(i!=w&&expires<at+z.Wp)||(z.Qe&a)Xt g=gaps+Zc(i&&a.has(i-1))+Zc(a.has(Tz))-1;if(g>cap)Zf ll C=0;if(i!=Bh){Ki b=a&Y7(i);Y4 b Ja=b.Ws()Xc e;if(u<64){U64 Qx=(~b.a)&(He<<u)Zp Qx){e=Xn(Qx);b.a&=(He<<e)Lr{e=64;b.a=0;}}Y5{U64 Qx=(~b.b)&(He<<(u-64));e=64+Xn(Qx);b.b&=(He<<(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Za d=t.Xo+Xo[v][i]-C*inv;Ki tail=a;tail.del(i)Zp tail.a==suffix.a&&tail.b==suffix.b Qh Xb=d+Xo[i][Wz Zp Xb>K6)K6=Xb,Zz=k,owner=j,id0=i;}Zq h=t.hash^Wg[i]Xc b=(h+Wg[i]*13585u)Hy;Za fit=d-ev*g+noise0[Va&4095]Zp fit<floor&&n>Yy/2&&h!=0 Xt e;if(tab[b]==K8&&pool[loc[b]].code==h&&pool[loc[b]].J4==i){e=loc[b]Zp d<=pool[e].raw)Zf counts[cutbin[e]]--Lr tab[b]=K8,loc[b]=e=num++Xc bin=84+Zc(V5(fit-low)*bins,-84.,171.));counts[bin]++;cutbin[e]=bin;pool[e]={d,fit,h,j,(J1)i};}}Zc cap=Yy,K9=255;Y4 K9>0&&cap>counts[K9])cap-=counts[K9--]Zp num>=Yy)low+=(K9-84)/bins;Y5
low=Xk-2.5,low-.2);n=0;Xa<num&&n<Yy;a Hx b=cutbin[a]Zp b<K9||(b==K9&&--cap<0)Xt j=n++;Z4&c=pool[a]Xc i=c.J4;Z4&z=J4[i];Z4&t=y[j];t=x[c.src];route[k][j]={(J1)c.src,(J1)i};t.Xo=c.raw;t.rem.del(i);t.due.del(z.Z1);t.tm+=z.Wp;t.X1=i;t.hash=c.code;}Qg(x,y);Vh Zz>=0 Yb ids[M];ids[Zz]=id0;ix=owner;Yz=Zz-1;k>=0;k--H8 z=route[k][ix];ids[k]=z.J4;ix=z.father;}Z4 p=Z3;Zc a=Tx?r-pi[Zz+1]:l;Yk<=Zz;k++H8&z=J4[ids[Tx?Zz-k:k]]Uf j=z.at;j<z.to;j++)p[a++]=Z3[j];Vh!X4(p))Zd;if(Uu>B)W7=Y0 32.,W7*1.35);Y5{W7=Xk 1.,W7*.91)Zp scoreF(p)>s.F()+1.e-12)s.Wt p),Yj}}}Yu apply(Zk,X8,Za Td){Y4 Zv<Td H8[l,r]=select(s,Vb)Xc a=r-l;scan(s,Vb,l,l+a,Zt(2),Td);}}};Yd polish(Zk,Ln){Z7>firstSucc(N),lastPred(N);Yr Ha=Hd Y4 Ha&&Zv<Z1){Ha=Zr Xa<N&&Zv<Z1;a++)Zb Wp=1;Wp<=4;Wp++)Zb dir=0;dir<2;dir++)Zb d=1;d<N;d++){V8 m;Xw=0;if(dir==0){Tr=a+Wp;V2=Je+d-1 Lr{Je=a;V2=a+Wp-1;V6=a-d;Vh V6<0||V2>=N||Je>V2)Xj Wo Zp Ub,1)>Wd&&Q2(W1){Vq;Ha=Hd}Vh Zv>=Z1)Xj U1 Yb fs=N,lp=-1;Vl[Uq]])fs=Y0 fs,Vy)Uf u:Qe[Uq]])lp=Xk lp,Kk);firstSucc[i]=fs;lastPred[i]=lp;}Xa+2<N&&Zv<Z1;++a Yb x=Z3[a],cMax=Y0{Hz,hi[x],firstSucc[a]-1})Uf c=a+2;c<=cMax;++c Yb y=Z3[c]Zp lo[y]>a||lastPred[c]>=a)Zf V8 m{};Xw=1;Tr=-1;V2=c;deltaSwap(W1 Zp Ub,1)>Wd&&L6(W1){Vq;Ha=Hd Xj}}}}Yj}Yd Qj(Zo&W8,Qs&We){Zo W9;W9.Wt We);Yr improves=W8.Xb>B?W9.Xb<W8.Xb:W9.Xb<=B&&W9.F()>W8.F()+Wd;if(improves&&X4(We)){W8=Lq(W9);Yp(W8);}}Yd mergeChains(Zk,X8,Zc X2,Zc Xh,Za Hb){Yt Chain{Z7>jobs,required;Zg<ll>U8{0};}Ul[2];Z7>color(N,-1),Qf(N,0)Xc X3=0;V9 run=1+Zt(6);Yz=X2;k<Xh;Yb Td=Y0 Xh,k+1+Zt(run))Zj;k<Td;++k Yb v=Xu;Chain&c=Ul[X3];color[v]=X3;c Qb.Kt;Qf[v]=Zc(c Qb Yl);c.U8.Zm c.U8.Hf+Jf);}X3^=1;Vh Ts.Xr)Zd;Zb d=0;d<2;++d)Zb v:Ul[d]Qb Yb need=0;Vr)if(color[u]==1-d)need=Xk need,Qf[u]);Ul[d].required.Zm need);}V9 n0=Ul[0]Qb Yl,n1=Ts Yl,Th=2*(n1+1);Vj Xl=-1e100;Zg<Za>dp((n0+1)*Th,Xl);Zg<Zq char>Qr(dp Yl,0);V9 Vw=Ug(X2-1),after=Ug(Xh);Vj gainWeight=Qm+s.G);Z4 arc=Xx u,W2 gainWeight*sv(Ka Us(Ka;};dp[0]=dp[1]=0;Ya<=n0;++i)Y9<=n1;++j Yb U9=i*Th+2*j,k=X2+i+j;if(dp[U9]==Xl&&dp[U9+1]==Xl Xt prev0=i?Ul[0]Qb[i-1]:Vw,prev1=j?Ts[j-1]:Vw;ll ctx=L0+Yn[X2]+Ul[0].U8[i]+Ul[1].U8[j]Uf d=0;d<2;++d Yb h=d?j:i,other=d?i:j;Zh Chain&c=Ul[d]Zp h==Zc(c Qb Yl)||c.required[h]>other Xt v=c Qb[h]Zp k<V3||k>Vu Ud f0=dp[U9]+arc(prev0,v),f1=dp[U9+1]+arc(prev1,v)Xc dest=d?U9+3:U9+Th;dp[Lp=Xk f0,f1)-Hb*Za(ctx*Ua)/B;Qr[Lp=f1>f0;}}Zc i=n0,j=n1,off=i*Th+2*j;Zc d=dp[off+1]+arc(Ts.Hf,after)>dp[off]+arc(Ul[0]Qb.Hf,after);Z7>p=Z3;Yz=Xh-1;k>=X2;--k Yb Q5=Qr[i*Th+2*j+d];Hj=d?Ts[--j]:Ul[0]Qb[--i];d=Q5;}Qj(s,p);}Yd Hc(Zk,X8,Zc Yy,Zc maxRun,Za Hb,Ln){Yt Unit{Zc begin,end,earliest,latest;ll U8,Z2;};Zg<Unit>Uk;Z7>owner(N);Xa<N;Yb b=Y0 N,a+1+Zt(maxRun));Unit u{a,b,0,N,Un,Ut}Uf h=a;h<b;++h Yb v=Z3[h];owner[v]=Uk Yl;u.earliest=Xk u.earliest,V3-(h-a));u.latest=Y0 u.latest,Vu-(h-a));}Uk.Zm u);a=b;}V9 n=Uk Yl;Yy=Y0 Yy,n);V9 masks=1<<(Yy-1),Jo=2*Yy,Wr=masks*Jo;Vj Xl=-1e100;Z7>needed(n*Yy,0)Uf X0=0;X0<n;++X0)Zb t=0;t<Yy&&X0+t<n;++t){Zh Unit&u=Uk[X0+t]Uf h=u.begin;h<u.end;++h)Zb p:Qe[Z3[h]]Yb idx=owner[p]Zp idx>=X0&&idx!=X0+t)needed[X0*Yy+t]|=1<<(idx-X0);}}Vj Wi=Qm+s.G);Zg<Za>link(n*(4*Yy+1));Xa<n;++a)Zb b=Xk 0,a-2*Yy);b<Y0 n,a+2*Yy+1);++b Yb x=Z3[Uk[a].end-1],y=Z3[Uk[b].begin];link[a*(4*Yy+1)+2*Yy+b-a]=Wi*sv(x,y)Us(x,y);}Zg<Za>dp(Wr,Xl),Yq(Wr);Zg<Zq J1>back((n+1)*Wr);Z7>Yv(masks),advance(1<<Yy)Uf m=1;m<masks;++m)Yv[m]=Yv[m>>1]+(m&1)Uf m=1;m<(1<<Yy);++m)advance[m]=(m&1)?1+advance[m>>1]:0;dp[Yy-1]T1 Q8=0;Q8<n;++Q8 Y6
(Q8&7)Ll&&Zv>=Z1)Zd;fill(Yq.Ym,Yq.Qk,Xl)Uf m=0;m<masks;++m Yb X0=Q8-Yv[m]Zp X0<0||X0>=n Xt Q9=m<<1;if(n-X0<Yy&&(Q9>>(n-X0))Xt Qo=Uk[X0].begin;ll ctx=L0+Yn[Qo]Uf Qx=Q9;Qx;Qx&=Qx-1){Zh Z4&u=Uk[X0+Up(Qx)];Qo+=u.end-u.begin;ctx+=u.U8 Wn Jq=((1<<Y0 Yy,n-X0))-1)&~Q9 Zj;Jq;Jq&=Jq-1 Yb t=Up(Jq),b=X0+t Zp(needed[X0*Yy+t]&~Q9)||Qo<Uk[b].earliest||Qo>Uk[b].latest Xt combined=Q9|(1<<t),Q6=advance[combined],dest=(combined>>(Q6+1))*Jo+Yy+t-Q6;Za Zz=Xl;Zc Q1 T1 z=0;z<Jo;++z Qh Kg=dp[m*Jo+z]Zp Kg==Xl Xt a=X0+z-Yy;if(a>=0)Kg+=link[a*(4*Yy+1)+2*Yy+b-a]Zp Kg>Zz){Zz=Kg;Q1=m*Jo+z;}Vh Zz==Xl)Zf Zz-=Hb*Za(ctx*Uk[b].Z2)/B;if(Zz>Yq[Lp){Yq[Lp=Zz;back[(Q8+1)*Wr+Lp=Q1;}}}dp.Qg(Yq)Wn z=max_element(dp.Ym,dp.Ym+Jo)-dp.Ym Zp dp[z]==Xl)Zd;Z7>p(N)Xc end=N;Zb Q8=n;Q8>0;--Q8 Yb X0=Q8-Yv[z/Jo],idx=X0+z%Jo-Yy;Zh Z4&u=Uk[idx];end-=u.end-u.begin;Bi(Lt+u.begin,Lt+u.end,p.Ym+end);z=back[Q8*Wr+z];}Qj(s,p);}Yd exactBudget(Zk Y6 N>18||H9<=B)Zd;V9 size=1<<N;Zg<ll>ctx(size,L0),Zz(size,B+1);Zg<Zq char>Qr(size);Z7>need(N,0);Wv)Zb p:Qe[v])need[v]|=1<<p;Zz[0]T1 Vs=0;Vs<size;++Vs Y6 Vs)ctx[Vs]=ctx[Vs&(Vs-1)]+O[Up(Vs)]Zp Zz[Vs]>B Xt Qo=__builtin_popcount(Vs)Uf X2=(size-1)^Vs;X2;X2&=X2-1 Yb v=Up(X2)Zp(need[v]&~Vs)||Qo<V3||Qo>Vu)Zf ll Xb=Zz[Vs]+ctx[Vs]*Ua+Jf*POUT[v]Xc dest=Vs|(1<<v)Zp Xb<Zz[Lp){Zz[Lp=Xb;Qr[Lp=v;}}Vh Zz.Hf<=B){Z7>p(N)Xc Vs=size-1;Yz=Hz;k>=0;--k){Hj=Qr[Vs];Vs^=1<<Hj;}s.Wt p);Yj}}J6 smallSearch(Zk,Ln){Z7>We(N),need(N);Wv)Vr)need[v]|=1<<u;Zq visits=0;Yr stopped=Zr Z4 dfs=[&](Z4&&self,Zc k,Zc Vs,ll ctx,ll Xb,Za g,Za e)->Yu{if((++visits&4095)Ll&&Zv>=Z1)stopped=Hd if(stopped||Xb>B)Zd;if(k==N Qh f=logq(g)-Za(Xb)/B-0.002*e;if(f>U3){s.Wt We);Yj}Zd;}Wv H7!(Vs&(1<<v))&&Vu<k)Zd;Wv Y6(Vs&(1<<v))||(need[v]&~Vs)||V3>k Xt X1=k?We[k-1]:-1;We[k]=v;self(self,k+1,Vs|(1<<v),ctx+Jf,Xb+Ua*ctx+POUT[v]*Jf,g+sv(X1,v),e+rv(X1,v));}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;}Yd exactWindowDP(Zk,Ln Y6 Zv>=Z1)Zd;Zg<Z7>>C(N+1);Zg<ll>forcedO(N+1,L0)Xc maxC=0;Yk<=Hk){Wv Y6 Vu<k)forcedO[k]+=Jf;Vk V3<k&&Vu>=k)C[k].Kt;}maxC=Xk maxC,Wl C[k]Yl)Zp maxC>20)Zd;}Zg<Z7>>bitOf(N+1,Z7>(N,-1));Yk<=Hk)Uc<Wl C[k]Yl;++b)Hm[C[k][b]]=b;Z4 solveLinear=[&](Za Wi,Za Z2)->Z7>{Yt St{Zi Vs;X5 X1;Za Kg;Zc Qr;};Zg<Zg<pair<X5,X5>>>K5(N+1);Zg<Zg<St>>lay(2);lay[0].Zm{0u,-1,Bb,-1});V1 HSIZE=1<<20,MAX_ST=24000;Zg<Zu>hkey(HSIZE,He);Z7>hval(HSIZE,-1),Ti;Ti.reserve(16384);Yk<Hk Y6(k&7)Ll&&Zv>=Z1)Zd{}Xc mustBitMask=0,Jr=-1;Z7>elig;Wv)if(V3<=k&&Vu>=k){elig.Kt Zp Vu==k Y6 Hm[v]>=0)mustBitMask|=1<<Hm[v];Y5 Jr=v;}}Zc szK=Wl C[k]Yl,nextBit[22];Uc<szK;++b)nextBit[b]=bitOf[Wz[C[k][b]];Yt EI{Zc v,ob,nb;Zi preq;};Zg<EI>einf;Zb v:elig){Yr blk=Zr Zi preq=0;Vr Y6 Qi<k Xt bu=Hm[u]Zp bu>=0)preq|=1u<<bu;Y5{blk=Hd Xj}Vh!blk)einf.Zm{v,Hm[v],bitOf[Wz[v],preq});}Z4&curL=lay[k&1];Z4&Js=lay[!(k&1)];Js.clear()Uf Qo:Ti){hkey[Qo]=He;hval[Qo]=-1;}Ti.clear()Uf si=0;si<Wl curL Yl;++si){Zh St&st=curL[si];Zi missM=Ks mustBitMask&~st.Vs;Zc nMiss=__builtin_popcount(missM)+(Jr>=0?1:0)Zp nMiss>1)Zf ll ctx=forcedO[k];Zi mm=st.Vs,proj=0;Y4 mm Yb b=Up(mm);mm&=mm-1;ctx+=O[C[k][b]]Xc nb=nextBit[b]Zp nb>=0)proj|=1u<<nb;}for(Zh Z4&ei:einf Yb v=ei.v;if(ei.ob>=0&&((st.Vs>>ei.ob)&1u)Tp nMiss==1 Y6 Jr>=0 Y6 v!=Jr)Zf}Vk ei.ob<0||!((missM>>ei.ob)&1u))Zf Vh(ei.preq&~st.Vs)!=0)Zf Zi nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Vo lk=st.X1>=0?(Wi*sv(st.X1,v)Us(st.X1,v)):Bb;Za nv=st.Kg+lk-Z2*Za(ctx*Ua+Jf*POUT[v])*Xy;Zu Wg=((Zu)nm<<10)|(Zu)(v+1)Xc h=Jc Wg*0x9e3779b97f4a7c15ULL)>>(64-20));Y4 hkey[h]!=He&&hkey[h]!=Wg
)h=(h+1)&(HSIZE-1)Zp hkey[h]==He){hkey[h]=Wg;hval[h]=Wl Js Yl;Ti.Zm h);Js.Zm{nm,(X5)v,nv,si})Lr{Zc ix=hval[h]Zp nv>Js[ix].Kg){Js[ix].Kg=nv;Js[ix].Qr=si;}}}Vh Js.Xr)Zd{}Zp Js Yl>MAX_ST){J0(Js.Ym,Js.Ym+MAX_ST,Js.Qk,[](Zh St&a,Zh St&b){Zd a.Kg>b.Kg;});Js.U2(MAX_ST);}K5[Wz.reserve(Js Yl)Zj Z4&v:Js)K5[Wz.emplace_back(v.X1,v.Qr);}Z4&fin=lay[N&1]Zp fin.Xr)Zd{}Xc bi T1 i=1;i<Wl fin Yl;++i)if(fin[i].Kg>fin[bi].Kg)bi=i;Z7>ord(N)Xc ci=bi;Yz=N;k>=1;--k){ord[k-1]=K5[k][ci].Ws;ci=K5[k][ci].Xv;}Zd ord;}Vo Z2=Ui;Zb it=0;it<5&&Zv<Z1;++it Qh Wi=Qm+(U0?s.G:K2.G));Z4 p=solveLinear(Wi,Z2)Zp p.Xr)Xj ll c=Uu Vo prevBest=U3;Qj(s,p)Zp c>B)Z2=Y0 1e6,Z2*2.5+0.5);Vk Z2>Ui)Z2=Xk Ui,0.5*(Ui+Z2));Vk it>=1&&fabs(U3-prevBest)<Wd)Xj}}Zc main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Vj TL=atof(envs("ROUTE_TL","4.75"));RNG Vb(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);readAll();N=Wl Xs;L0=Xs;B=Xs;Qv.U2(N);O.U2(N);T8.U2(N);POUT.U2(N);Ba=0;Vx){Qv[i]=readReal();O[i]=Xs;T8[i]=Xs;POUT[i]=Xs;Ba+=Qv[i];anchorCost+=T8[i]*L0+O[i]*POUT[i];}SR.assign(Zx)N*N,0)Kc<Zx)N*N;i++)SR[i]=Y0 readMilli(),100000u)Kc<Zx)N*N;i++)SR[i]|=Y0 readMilli(),1000u)<<17;Zc M=Wl Xs;T9.Ww,{});Qe.Ww,{})Uf e=0;e<M;e++Ja=Wl Xs-1,v=Wl Xs-1;T9[u].Kt;Qe[v].Zm u);}lo.U2(N);hi.U2(N);Vx){lo[i]=Wl Xs-1;hi[i]=Wl Xs-1;}U=Ba+100.0*(Hz);Xy=Ui/(Za)B;propagateWindows();Vx)data0[i]={Zc(O H1,H3}Vo maxRowS=0 Kw Qh m=0;Uc<N;b++)m=Xk m,sv(W0);maxRowS+=m;}L5=Xk Ui,Ba+0.7*maxRowS);toll=.15;slotPrices();K1(Ui/L5);Ux;Zg<pair<string,Z7>>>Qz;Z7>edf=Kr[](Zc,W2 Vv(v);}Hw edf.Xr||!X4(edf)){Vz none(N,0);edf.clear();edfFrom(none,0,&edf);}Qz.Zm{"edf",edf}Hw N>1)Qz.Zm{"sidney",Qy(sidneyOrder(Y0 TL*0.14,Zv+0.55)))}Hw N>1)Qz.Zm{"nn",Kr[](Zc X1,W2 X1<0?1e-9*Vv(v):wEdge(X1,v);})})Vo Qq=0;if(N>1&&N<=600)Qz.Zm{"cc",Qy(cycleCoverPath(Qq))}Hw N>10)jointSeeds(Qz,Vb,TL*0.13);Zo Jg;Yr have=Zr Za bestSeedF=-Z8;ll Wb=numeric_limits<ll>::Xk)Zj Z4&[name,p]:Qz Y6!X4(p))Zf ll c=Uu Vo f=scoreF(p);Yr better=!have||(c<=B&&(Wb>B||f>bestSeedF))||(c>B&&Wb>B&&c<Wb)Zp better){Jg.Wt p);have=Hd bestSeedF=f;Wb=c;}Vh!have Y6!X4(edf))Zd 1;Jg.Wt edf);}Yp(Jg);Yr exact=N<=10&&smallSearch(Jg,TL*0.8)Zp N>=2&&!exact){exactBudget(Jg);exactWindowDP(Jg,Y0 TL*0.25,Zv+0.45)Hw Jg.Xb>B){Hc(Jg,Vb,7,1,1e10,TL*0.2)Uf Jj=0;Jj<8&&Jg.Xb>B&&Zv<TL*0.18;++Jj)mergeChains(Jg,Vb,0,N,1e6)Uf restart=0;Jg.Xb>B&&Zv<TL*0.96;++restart){Zo Tj=Jg;if(restart%3==1){Zh Z4&p=Qz[Zt(Qz Yl)].Xv;if(X4(p))Tj.Wt p);}budgetPhase(Tj,Vb,Y0 TL*0.96,Zv+TL*0.065)Hw Tj.Xb<Jg.Xb)Jg=Lq(Tj)Zp Jg.Xb>B)Hc(Jg,Vb,7,1+Zt(5),1e10,TL*0.96);}}Yp(Jg);{Zc mobility=0;U1)mobility+=hi[i]-lo[i]Vo cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;anneal(Jg,Vb,TL*(N<50?.962:cutoff),.7);Jg=U0?Jg:K2;if(N>=50&&!U0 Qh tm=Zv Zp Hh)net.solve(Jg,Y0 TL*.945,tm+TL*0.05));buildNetEdges()Vo preBF=U3;Ze Band w;w.apply(Jg,Vb,TL*.98)Zp Hh&&U3>preBF+Wd&&Zv<TL*.990){Jg=K2;net.solve(Jg,Y0 TL*.992,Zv+TL*0.015),Xk 0,Hh-960));}}}Zo s=U0?Jg:K2;polish(s,TL*0.994)Zp!U0&&Zv<TL){s=K2;polish(s,TL);}}Qs&out=U0?Jg.p:K2.p;string buf Qd){buf+=to_string(out[Bc?Hz-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;}
