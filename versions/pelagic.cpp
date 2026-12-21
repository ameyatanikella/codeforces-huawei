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
#define Zq false;
#define Zr shortlist
#define Zs rng.range
#define Zt uint64_t
#define Zu pressure
#define Zv elapsed()
#define Zw unsigned
#define Zx (size_t
#define Zy best
#define Zz size_t
#define Z0 price
#define Z1 deadline
#define Z2 range
#define Z3 s.p
#define Z4 auto
#define Z5 s.pos
#define Z6 Ze inline
#define Z7 Zg<Zc
#define Z8 numeric_limits<Za>::infinity()
#define Z9 Zb v=0;v<N;
#define Ya Zb i=0;i
#define Yb ){Zc
#define Yc Zd Zq
#define Yd Ze void
#define Ye Zb u=0;u<N;u++)
#define Yf Zb u=0;u<N;u++
#define Yg Zk,Zh Move&m
#define Yh Zb k=0;k
#define Yi s.invQG
#define Yj [505]
#define Yk begin()
#define Yl .size()
#define Ym offerBest(s);
#define Yn s.PO
#define Yo Zb u=0;u<N;
#define Yp Zd true;
#define Yq struct
#define Yr next
#define Ys void
#define Yt bool
#define Yu count
#define Yv Zh Zk
#define Yw s.PP
#define Yx offerBest
#define Yy prefix
#define Yz width
#define Y0 ;Zb
#define Y1 Zb j=0;j
#define Y2 else
#define Y3 min(
#define Y4 precedenceBlock(s
#define Y5 (Zc a,Zc b)
#define Y6 recent
#define Y7 while(
#define Y8 ){if(
#define Y9 cost
#define Xa distance
#define Xb sizeof(Zc)
#define Xc ;Zc
#define Xd weight
#define Xe IN[IP]>='0'&&IN[IP]<='9')
#define Xf right
#define Xg Yb a=m.a,b=m.b,c
#define Xh break;
#define Xi max(
#define Xj impossible
#define Xk 524287)
#define Xl INV_B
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
#define Xw [&](Zc
#define Xx start
#define Xy front
#define Xz last
#define X0 left
#define X1 side
#define X2 Z3[k]
#define X3 validOrder
#define X4 int16_t
#define X5 preferred
#define X6 forbidden
#define X7 RNG&rng
#define X8 total
#define X9 iters
#define Va rng
#define Vb }if(
#define Vc 131071)
#define Vd scale
#define Ve Ze Za
#define Vf Ze Zc
#define Vg Zh Za
#define Vh Y2 if(
#define Vi Ya<N;i++
#define Vj delta
#define Vk netEdgeTotal
#define Vl ;Za
#define Vm &65535
#define Vn applyMove(s,m)
#define Vo mask
#define Vp >>17)
#define Vq hi[v]
#define Vr smithRatio
#define Vs frac
#define Vt before
#define Vu Z5[v]
#define Vv Va.Yr()
#define Vw Zg<char>
#define Vx coalFwd
#define Vy constexpr Zc
#define Vz m.c
#define V0 lo[v]
#define V1 x=Z3[a],y=Z3
#define V2 m.a
#define V3 Z9 v++)if
#define V4 Y0 a=0;a<N;
#define V5 pred
#define V6 Move
#define V7 multiplier
#define V8 Zb k
#define V9 Zh Zc
#define Ua s.at
#define Ub PIN[v]
#define Uc a=0;a
#define Ud deltaF(s,m
#define Ue (IN[IP++]-'0')
#define Uf clamp(
#define Ug Z3[i
#define Uh dGi;s.Ei+=m.dEi;s.syncGE(
#define Ui 1.0
#define Uj coalBwd
#define Uk freeAll
#define Ul units
#define Um chain
#define Un Za Z0,Za Zu
#define Uo Yn[b]-Yn[a]
#define Up .001+38*Y3.01,Yi)
#define Uq fill_n
#define Ur __builtin_ctz
#define Us prepareIncoming()
#define Ut -0.002*rv
#define Uu Yw[b]-Yw[a]
#define Uv fullCost(p)
#define Uw invT
#define Ux accepted
#define Uy branches
#define Uz )Zf Za
#define U0 makeCandidates()
#define U1 r.Z2
#define U2 IN[IP]==
#define U3 BEST.p.Xr
#define U4 v:succ[u]
#define U5 Ya<N;++i
#define U6 win
#define U7 resize
#define U8 rebuild
#define U9 BEST_F
#define Wa reject
#define Wb memory0
#define Wc tokens
#define Wd offset
#define We bestSeedCost
#define Wf u][v]
#define Wg 1e-12
#define Wh order
#define Wi key
#define Wj carry
#define Wk slope
#define Wl feasibleSamples
#define Wm Z6 Yt
#define Wn (Zc)
#define Wo V8=a;k<b;k++
#define Wp init(
#define Wq ;}Zc
#define Wr Yh<N;k++
#define Ws deltaBlock(s,m)
#define Wt len
#define Wu depth
#define Wv BADN
#define Ww cells
#define Wx first
#define Wy >>32)
#define Wz end()
#define W0 Z9++v
#define W1 assign(N
#define W2 Zn::Xa
#define W3 k+1]
#define W4 s,m)
#define W5 Zc v){Zd
#define W6 i][j]
#define W7 Y9+=m.dC;s.Gi+=m.Uh)
#define W8 prevDepth
#define W9 costPrice
#define Qa incumbent
#define Qb candidate
#define Qc 1ULL<<
#define Qd .jobs
#define Qe ){Za
#define Qf Va.uni()
#define Qg rank
#define Qh swap
#define Qi hi[u]
#define Qj considerRoute
#define Qk Y6.Yu
#define Ql a,b)
#define Qm Ui/Xi Ui,Qsum
#define Qn memcpy
#define Qo pos
#define Qp row
#define Qq coverBound
#define Qr parent
#define Qs Zh Z7>
#define Qt ;memmove(p
#define Qu v=Y6.Yr[u]
#define Qw =0;Zb
#define Qx Zb u:V5[v]
#define Qy cutoff=Xi 0.,ans.Wi-noise)-center
#define Qz bits
#define Q0 repairToward
#define Q1 seeds
#define Q2 alpha
#define Q3 prior
#define Q4 feasibleMove
#define Q5 from
#define Q6 prev
#define Q7 shift
#define Q8 dueOrder
#define Q9 layer
#define Ja selected
#define Jb Yb u
#define Jc m.dGi
#define Jd Zc((
#define Je m.dEi
#define Jf m.b
#define Jg O[v]
#define Jh cur
#define Ji >>19)
#define Jj alternatives(s);U0;initQ(Zr);Us
#define Jk pass
#define Jl updateCoalitions
#define Jm gap
#define Jn edgeScale
#define Jo coin
#define Jp span
#define Jq nextRound
#define Jr values
#define Js available
#define Jt mustFresh
#define Ju nxtL
#define Jv s,Va
#define Jw p[k]
#define Jx Z3.data()
#define Jy refreshValues(s);refreshBad(s)
#define Jz v=0;Y7 Xe v=v*10
#define J0 x=Z3[p1],y=Z3[p2
#define J1 Yg Xg=m.j,d=Vz+1
#define J2 PREFN
#define J3 nth_element
#define J4 short
#define J5 netEdgeFreq
#define J6 netStrength
#define J7 job
#define J8 Ze Z7
#define J9 Ze Yt
#define Ka Zh Yg
#define Kb Zh{Zd
#define Kc U6.X8
#define Kd lo[u]
#define Ke u,v)
#define Kf r.Yr()
#define Kg Zj Zz i=0;i
#define Kh ;Zh Zi M=0x1FFFFu;Jc=Jd n1&M)
#define Ki 56&15)<activeP&&na)u=active[(
#define Kj .001
#define Kk val
#define Kl high
#define Km Mask
#define Kn m.dC
#define Ko Z5[u]
#define Kp y==x||y==x+1)Yc
#define Kq Y5{Zd(a<0||b<0)
#define Kr V6 m Zp!propose(Jv,m)Uz d=Ud
#define Ks changed
#define Kt reverse
#define Ku .000002
#define Kv current
#define Kw ranking
#define Kx choices
#define Ky scheduleBy(
#define Kz (Zi)
#define K0 Zm v)
#define K1 Zk,Zn&w
#define K2 succ
#define K3 flow
#define K4 remCount
#define K5 lambda
#define K6 precedenceSwap
#define K7 edgePrices
#define K8 BEST
#define K9 credit
#define Ha gain
#define Hb trace
#define Hc unit
#define Hd generation
#define He minbin
#define Hf improved
#define Hg costWeight
#define Hh frontierSearch
#define Hi true;
#define Hj ~0ULL
#define Hk back()
#define Hl N-1
#define Hm template<class
#define Hn 0;Za
#define Ho ;}Y2
#define Hp net.n
#define Hq Xq&&Zr
#define Hr N;++k
#define Hs crossed[u]
#define Ht bitOf[k]
#define Hu pair<Zc,Zc
#define Hv b=0;b
#define Hw temp+(b-a)
#define Hx Yb p1=V2,p2=Vz
#define Hy Za)Gi*0.001;E=(Za)Ei*0.001
#define Hz ;Je=Jd n1 Vp+(n2 Vp+(n3 Vp
#define H0 Je+=Jd t Vp+(z Vp)-Jd l Vp
#define H1 Wj>=0?Wj:coins[Vv&4095]/Uw
#define H2 )Zp
#define H3 >>16
#define H4 (branch?Xu:Zy)
#define H5 seen
#define H6 soft
#define H7 Yb v
#define H8 ++Yb
#define H9 ){Z4
#define La s.Y9
#define Lb =Ua(i+1)
#define Lc ]Zp v<0)Yc
#define Ld Yv,RNG&r,V6&m
#define Le ;Zi e=Zl[x][y]
#define Lf Ka Xg=Vz,lenA=b-a,lenB=c
#define Lg ANC_W
#define Lh indeg
#define Li place
#define Lj fresh
#define Lk merit
#define Ll extension
#define Lm chainStep
#define Ln ==0
#define Lo Z6 Za
#define Lp Za Z1
#define Lq Yc Zc
#define Lr dest]
#define Ls )if(
#define Lt std::move
#define Lu i+1
#define Lv refresh(s
#define Lw Z3.Yk
#define Lx Z0,Zu
#define Ly tableQ[u]
#define Lz j H8 w=Xi 0,Xi LOK[j]-sh
#define L1 [i])
#define L2 Xw i,Zc j
#define L3 -Jd o1 Vp+(o2 Vp+(o3 Vp
#define L4 Zp t>Z1)Xh Za Vs=(t-Xx)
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
#define Tf origin
#define Tg retried
#define Th stop
#define Ti target
#define Tj closeWindows
#define Tk stride
#define Tl touched
#define Tm attempt
#define Tn Xi 0
#define To logq(G
#define Tp Vz+1
#define Tq tax[Wf
#define Tr .002*rv
#define Ts minv[j]
#define Tt )Zf if(
#define Tu invQ[v]
#define Tv V2=a;Jf
#define Tw Zc(L5 L1,X4(lo L1,X4(hi L1
#define Tx Jf-V2,y=Tp-Jf,t Yj Zp x
#define Ty Um[1]Qd
#define Tz V3(rem[v]
#define T1 w[Zx)a*n+nxt
#define T2 ;mx=Xi mx,w);sum+=w*Xd
#define T3 rev
#define T4 bid
#define T5 -Yn
#define T6 BADA[U1(Wv)]
#define T7 p+x,Xb*y)
#define T8 s.U8(V2,Vz);
#define T9 SR[Zx)a*N+b]
#define Ba Jc+=Jd t&Vc+(z&Vc)-Jd
#define Bb Qsum
#define Bc 0.0
#define Bd mirrored
#define Be canBeAdj
#define Bf priority
#define Bg incoming
#define Bh smithWithin
#define Bi base
#define Bj copy
#define Bk cheapest
#define Bl crossVal
#define Bm shock
#define Bn scal
#define Bo timeoutR
#define Bp bound
#define Bq size
Yq RNG{Zt s;explicit RNG(Zt x):s(x?x:88172645463325252ULL){}Zt Yr(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Za uni(){Zd(Yr()>>11)*(Ui/9007199254740992.0)Wq Z2(Zc n){Zd Wn(((Yr()Wy*(Zt)Kz n)Wy;}};Ze Zh char*envs(Zh char*k,Zh char*d){Zh char*v=getenv(k);Zd v?v:d;}Ze Vw IN;Ze Zz IP=0;Yd readAll(){IN.U7(1<<22);Zz Wt=0 Zj;;Y8 Wt==IN Yl)IN.U7(IN Yl*2);Zz r=fread(IN.data()+Wt,1,IN Yl-Wt,stdin)Zp r==0)Xh Wt+=r;}IN.U7(Wt);IN.Zm 0);}Yd skipWs(){Y7 IN[IP]&&(U2' '||U2'\n'||U2'\r'||U2'\t'||U2'\v'||U2'\f'))IP++;}Ze ll Xs{skipWs();ll Jz+Ue;Zd v;}Ze Zi readMilli(){skipWs();Zi Jz+Kz Ue;v*=1000;if(U2'.'){IP++;Zi Vd=100;Y7 Xe{v+=Vd*Kz Ue;Vd/=10;}}Zd v;}Ve readReal(){skipWs()Vl Jz+Ue Zp U2'.'){IP++Vl f=0.1;Y7 Xe{v+=Ue*f;f*=0.1;}}Zd v;}Vf N;Ze ll L0,B;Ze Zg<Za>Qv;Ze Zg<ll>O,L5,POUT;Ze Zg<Zi>SR;Ze Zg<Z7>>K2,V5;J8>lo,hi;Ve Bb,U;Z6 Zi sr Kq?0u:T9;}Lo sv Kq?Bc:(Za)(T9&0x1FFFFu)*0.001;}Lo rv Kq?Bc:(Za)(T9 Vp*0.001;}Lo logq(Za G){Zd U==0?Bc:log(Xi Bb+G,Wg));}Ve Xl=Ui;Lo dlogqFast(Za G,Za invQG,Za dG Y8 U==0)Zd Bc;if(invQG>Ui||Bb+G+dG<Ui)Zd To+dG)-To)Vl x=dG*invQG;if(x>=0.05||x<=-0.05)Zd To+dG)-To);Zd x*(Ui-x*(0.5-x*(Ui/3.0-x*0.25)));}Lo fastAccept(Za z Qe zc=z>-20.0?z:-20.0;zc=zc<Bc?zc:Bc;int32_t Qz=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Qn(&r,&Qz,sizeof r)Vl v=z>-20.0?(Za)r:Bc;Zd z>=Bc?Ui:v;}J9 Bd;Ze ll anchorCost;Ze ll fullCost(Qs&p){ll ctx=0,c=anchorCost;Zb a:p){c+=L5[a]*ctx;ctx+=O[a];}Zd c;}Yd fullGEi(Qs&p,ll&Gi,ll&Ei){Gi=Ei=0;Yh+1<N;k++){Zi v=SR[Zx)Jw*N+p[W3];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Yd fullGE(Qs&p,Za&G,Za&E){ll Gi,Ei;fullGEi(p,Gi,Ei);G=(Hy;}Ve scoreF(Qs&p Qe G,E;fullGE(p,G,E);Zd To)-(Za)Uv/(Za)B-0.002*E;}J9 X3(Qs&p Y8(Zc)p Yl!=N)Yc Z7>Qo(N,-1);Wr Y8 Jw<0||Jw>=N||Qo[Jw]!=-1)Yc Qo[Jw]=k;}Ye{if(Qo[u]<Kd||Qo[u]>Qi)Yc Zb U4)if(Qo[u]>=Qo[v])Yc}Yp}Yq Data{Zc o,p;X4 e,l;};Ze Data data0 Yj;J8>topo;Vf Lg=0;Ze Zg<Zt>L6,L7;Wm isAnc Y5{Zd(L6[Zx)a*Lg+(b>>6)]>>(b&63))&1ULL;}Wm hasInter Y5{Zh Zt*da=&L7[Zx)a*Lg],*ab=&L6[Zx)b*Lg]Y0 w=0;w<Lg;++w)if(da[w]&ab[w])Yp Yc}Wm Be Y5{Zd a!=b&&!isAnc(Ql&&Xi lo[a]+1,lo[b])<=Y3 hi[a]+1,hi[b])&&!hasInter(Ql;}Yd propagateWindows(){Z7>Lh(N,0);Ye Zb U4)Lh[v]++;topo.clear();Z7>st;Ye if(!Lh[u])st.Zm u);Y7!st.Xr Jb=st.Hk;st.pop_back();topo.Zm u)Y0 U4 Ls--Lh[v]Ln)st.K0 Wq W=(N+63)/64;Lg=W;Zg<Zt>desc(Zx)N*W,0),anc(Zx)N*W,0)Y0 i=Hl;i>=0;i--Jb=topo[i]Y0 U4){desc[Zx)u*W+v/64]|=Qc(v%64)Y0 w=0;w<W;w++)desc[Zx)u*W+w]|=desc[Zx)v*W+w];}}Vi H7=topo[i]Y0 u:V5[v]){anc[Zx)v*W+u/64]|=Qc(u%64)Y0 w=0;w<W;w++)anc[Zx)v*W+w]|=anc[Zx)u*W+w];}}L6=anc;L7=desc;Z4 members=[&](Zh Zg<Zt>&bs,Zc u){Z7>out;Zb w=0;w<W;w++){Zt x=bs[Zx)u*W+w];Y7 x Yb b=Xm(x);out.Zm w*64+b);x&=x-1;}}Zd out;}Y0 round=0;round<4;round++){Yt Ks=Zq Zb i=Hl;i>=0;i--Jb=topo[i];Z7>d=members(desc,u)Zp d.Xr)Zf Z7>hs;Zb v:d)hs.Zm Vq);sort(hs.Yk,hs.Wz)Xc Zy=Qi Zj Zz k=0;k<hs Yl;k++)Zy=Y3 Zy,hs[k]-Wn(k+1)H2 Zy<Qi){Qi=Zy;Ks=Hi}}Vi H7=topo[i];Z7>a=members(anc,v)Zp a.Xr)Zf Z7>ls;Zb u:a)ls.Zm Kd);sort(ls.rbegin(),ls.rend())Xc Zy=V0 Zj Zz k=0;k<ls Yl;k++)Zy=Xi Zy,ls[k]+Wn(k+1)H2 Zy>V0){V0=Zy;Ks=Hi}Vb!Ks)Xh}}J9 edfFrom(Zh Vw&L8,Zc Xx,Z7>*out=nullptr){Z7>Lh(N,0);Ye if(!L8[u])Zb U4)Lh[v]++;Zg<Z7>>bucket(N+1);priority_queue<Hu>,Zg<Hu>>,greater<Hu>>>ready;Z4 release=Xw v,Zc k Y8 V0<=k)ready.push({Vq,v});Y2 bucket[V0].K0;};Ye if(!L8[u]&&Lh[u]Ln)release(u,Xx)Y0 k=Xx;k<N;k++){Zb v:bucket[k])ready.push({Vq,v});bucket[k].clear(H2 ready.Xr)Yc Z4[h,v]=ready.top();ready.pop(H2 h<k)Yc if(out)out->K0 Y0 w:K2[v]Ls--Lh[w]
Ln)release(w,k+1);}Yp}Hm Priority,class OnPick>J8>L9(Priority Bf,OnPick onPick){Z7>Bg(N),due(N),Wh;Vw L8(N);W0){Bg[v]=V5[v]Yl;++due[Vq];}Yh<Hr Yb Yu=0,cut=k Zj;cut<N;++cut){Yu+=due[cut]Zp Yu>=cut-k+1)Xh}Zc Zy=-1,Xz=k?Wh.Hk:-1;Za Xn=-Z8;W0 Y8 L8[v]||Bg[v]||V0>k||Vq>cut||Vq<k Uz x=Bf(Xz,v)Zp x>Xn){Zy=v;Xn=x;}Vb Zy<0)Zd{};Wh.Zm Zy);L8[Zy]=1;--due[hi[Zy]]Y0 v:K2[Zy])--Bg[v];onPick(Zy);}Zd Wh;}J8>Ky Zh function<Za(Zc,Zc)>&Bf){Zd L9(Bf,[]Wn{});}J8>Q0(Qs&desired){Z7>Qg(N);Wr)Qg[desired[k]]=k;Zd Ky Xw,W5-(Za)Qg[v];});}Ve Ta=Ui;Lo wEdge Y5{Zd sv(Ql-0.002*Ta*rv(Ql;}Ve Vr(W5 Jg==0?1e18:(Za)Ub/(Za)Jg;}Yq Dinic{Yq E{Zc to;Za cap;Zc T3;};Zg<Zg<E>>g;Z7>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Ys add(Zc a,Zc b,Za c){g[a].Zm{b,c,Wn g[b]Yl});g[b].Zm{a,0,Wn g[a]Yl-1});}Yt bfs(Zc s,Zc t){fill(lvl.Yk,lvl.Wz,-1);lvl[s]=0;Z7>q{s}Kg<q Yl;i++)for(Z4&e:g[q[i]]Ls e.cap>Wg&&lvl[e.to]<0){lvl[e.to]=lvl[q[i]]+1;q.Zm e.to);}Zd lvl[t]>=0;}Za dfs(Zc v,Zc t,Za f Y8 v==t)Zd f;Zb&i=it[v];i<Wn g[v]Yl;i++){E&e=g[v][i]Zp e.cap>Wg&&lvl[e.to]==lvl[v]+1 Qe d=dfs(e.to,t,Y3 f,e.cap)H2 d>Wg){e.cap-=d;g[e.to][e.T3].cap+=d;Zd d;}}}Zd 0;}Za K3(Zc s,Zc t Qe f=0;Y7 bfs(s,t)){fill(it.Yk,it.Wz,0);Y7 Za d=dfs(s,t,1e300))f+=d;}Zd f;}Vw sourceSide(Zc s){Vw H5(g Yl,0);Z7>q{s};H5[s]=1 Kg<q Yl;i++)for(Z4&e:g[q[i]]Ls e.cap>Wg&&!H5[e.to]){H5[e.to]=1;q.Zm e.to);}Zd H5;}};J8>Bh(Zh Vw&inSet){Z7>X0(N,0);V3(inSet[v])Qx)if(inSet[u])X0[v]++;priority_queue<pair<Za,Zc>>pq;V3(inSet[v]&&!X0[v])pq.push({Vr(v),-v});Z7>out;Y7!pq.Xr H7=-pq.top().Xu;pq.pop();out.K0 Y0 w:K2[v]Ls inSet[w]&&--X0[w]Ln)pq.push({Vr(w),-w});}Zd out;}J8>sidneyOrder(Lp){Vw rem(N,1)Xc K4=N;Z7>out;Y7 K4>0&&Zv<Z1){Z7>avail;Tz){Yt ok=Hi Qx)if(rem[u]){ok=Zq Xh}if(ok)avail.K0 Wq zero=-1;Zb v:avail)if(Jg==0){zero=v;Xh}if(zero>=0){out.Zm zero);rem[zero]=0;K4--;Zf}Zc bestV=avail[0]Y0 v:avail)if(Vr(v)>Vr(bestV))bestV=v;Vw A(N,0);A[bestV]=1;Za K5=Vr(bestV),Vd=1;Tz)Vd+=Ub+K5*Jg Y0 iter=0;iter<40;iter H8 s=N,t=N+1;Dinic d(N+2)Vl Qo=0;Tz Qe w=Ub-K5*Jg Zp w>0){d.add(s,v,w);Qo+=w;}Vh w<0)d.add(v,t,-w)Y0 u:V5[v]Ls rem[u])d.add(v,u,1e300);}Za f=d.K3(s,t)Zp Qo-f<=1e-9*Vd)Xh Vw X1=d.sourceSide(s),C(N,0)Vl sp=0,so=0;Zc cnt=0;Tz&&X1[v]){C[v]=1;sp+=Ub;so+=Jg;cnt++;Vb!cnt||so<=0)Xh Za nl=sp/so;if(nl<=K5*(1+Wg))Xh K5=nl;A=C;}Z7>part=Bh(A)Y0 v:part){out.K0;rem[v]=0;K4--;}Vb K4>0)Zb v:Bh(rem))out.K0;Zd out;}Yd jointSeeds(Zg<pair<string,Z7>>>&Q1,X7,Lp){Zg<ll>extra(N*N),initial(N);Yo++u)W0){ll inversion=Xi 0LL,Jg*L5[u]-O[u]*Ub);extra[u*N+v]=inversion;initial[v]+=inversion;}Vg prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zj Za Z0:prices Y8 Zv>Z1)Xh Z4 loss=initial;Z4 Xn=Xw Xz,W5 wEdge(Xz,v)/Ta-Z0*Za(loss[v])/B+0.04*Qf/N;};Z4 picked=Xw u){W0)loss[v]-=extra[u*N+v];};Z4 Wh=L9(Xn,picked)Zp X3(Wh))Q1.Zm{"joint",Lt(Wh)});}}J8>assignment(Zh Zg<Za>&w,Zc n,Za sign){Vg INF=Z8;Zg<Za>u(n+1,0),v(n+1,0),minv(n+1);Z7>p(n+1,0),way(n+1,0);Vw used(n+1)Y0 i=1;i<=n;i++){p[0]=i;Zc j0=0;fill(minv.Yk,minv.Wz,INF);fill(used.Yk,used.Wz,0);do{used[j0]=1;Zc i0=p[j0],j1=Hn Vj=INF;Vg*Qp=&w[Zx)(i0-1)*n]Y0 j=1;j<=n;j++Ls!used[j]Qe Jh=sign*Qp[j-1]-u[i0]-v[j]Zp Jh<Ts){Ts=Jh;way[j]=j0;Vb Ts<Vj){Vj=Ts;j1=j;}}Y1<=n;j++Ls used[j]){u[p[j]]+=Vj;v[j]-=Vj Ho Ts-=Vj;j0=j1;}Y7 p[j0]!=0);do{Zc j1=way[j0];p[j0]=p[j1];j0=j1;}Y7 j0);}Zd p;}J8>cycleCoverPath(Za&Qq Yb n=N+1;Vg FORBID=-1e7;Zg<Za>w(Zx)n*n,FORBID)V4 a++)Zb Hv<N;b++Y8!Be(Ql)Zf w[Zx)a*n+b]=wEdge(Ql;}Z9 v++Y8 V0==0)w[Zx)N*n+v]=0;if(Vq==Hl)w[Zx)v*
n+N]=0;}Z4 p=assignment(w,n,-1);Z7>nxt(n)Y0 j=1;j<=n;j++)nxt[p[j]-1]=j-1;Qq Qw Uc<n;a++)Qq+=T1[a]];Z7>cyc(n,-1);Z4 label=[&](){fill(cyc.Yk,cyc.Wz,-1)Xc c Qw s=0;s<n;s++Ls cyc[s]<0 Yb x=s;Y7 cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;}Zd c;}Xc ncyc=label();Y7 ncyc>1 Qe Zy=-Z8;Zc ba=-1,bb=-1;Zb Uc<n;a++Qe wa=T1[a]]Y0 b=a+1;b<n;b++Ls cyc[a]!=cyc[b]Qe g=T1[b]]+w[Zx)b*n+nxt[a]]-wa-w[Zx)b*n+nxt[b]]Zp g>Zy){Zy=g;ba=a;bb=b;}}}Qh(nxt[ba],nxt[bb]);ncyc=label();}Z7>path;Zb x=nxt[N];x!=N;x=nxt[x])path.Zm x);Zd path;}Yq Zo{Z7>p,Qo;Zg<ll>PO,PP;ll Y9=0,Gi=0,Ei=Hn G=0,E=0,invQG=Ui;Ys syncGE(){G=(Hy;invQG=(Bb+G>=Ui)?(Ui/(Bb+G)):2.0;}Ys Wp Qs&perm){p=perm;Qo.W1,0);PO.W1+1,0);PP.W1+1,0);U8(0,Hl);Y9=Uv;fullGEi(p,Gi,Ei);syncGE();}Ys U8(Zc a,Zc c){V8=a;k<=c;k++){Qo[Jw]=k;PO[W3=PO[k]+O[Jw];PP[W3=PP[k]+L5[Jw];}}Za F()Kb To)-(Za)Y9*Xl-0.002*E Wq at(Zc k)Kb(k<0||k>=N)?-1:Jw;}};Yq V6{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z6 Ys deltaBlock(Yv,V6&m Xg=Vz;Zc pa=Ua(a-1),x1=Z3[a],xb=Z3[b-1],y1=Z3[b],yc=Z3[c],nc=Ua(c+1);Zi o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Kh+(n2&M)+(n3&M))-Jd o1&M)+(o2&M)+(o3&M))Hz)L3);ll OA=Uo,PA=Uu,OB=Yn[c+1]T5[b],PB=Yw[c+1]-Yw[b];Kn=OB*PA-OA*PB;}Wm precedenceBlock(Lf-b+1;if(lenA<=lenB){Wo)Zb y:K2[X2]Yb q=Z5[y]Zp q>=b&&q<=c)Yc}}Y2{V8=b;k<=c;k++)Zb x:V5[X2]Yb q=Z5[x]Zp q>=a&&q<b)Yc}}Yp}Wm feasibleBlock(Lf-b+1;Wo)if(k+lenB>hi[X2])Yc V8=b;k<=c;k++Ls k-lenA<lo[X2])Yc Zd Y4,m);}Z6 Ys applyBlock(Yg Yb*p=Jx+V2,x=Tx<y){Qn(t,p,Xb*x)Qt,T7;Qn(p+y,t,Xb*x)Ho{Qn(t,T7 Qt+y,p,Xb*x);Qn(p,t,Xb*y);}T8}Z6 Ys deltaSwap(Yv,V6&m Hx;Zc J0],a=Ua(p1-1),b=Z3[p1+1],c=Z3[p2-1],d=Ua(p2+1);Zi o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Kh+(n2&M)+(n3&M)+(n4&M))-Jd o1&M)+(o2&M)+(o3&M)+(o4&M))Hz+(n4 Vp)L3+(o4 Vp);ll OM=Yn[p2]T5[p1+1],PM=Yw[p2]-Yw[p1+1];Kn=(O[y]-O[x])*PM+O[y]*L5[x]+OM*L5[x]-O[x]*L5[y]-OM*L5[y];}Wm K6(Ka Hx,J0]Y0 z:K2[x]Yb q=Z5[z]Zp q>p1&&q<=p2)Yc}Zb z:V5[y]Yb q=Z5[z]Zp q>=p1&&q<p2)Yc}Yp}Wm Tb(Ka Hx,J0]Zp hi[x]<p2||lo[y]>p1)Yc Zd K6(W4;}Z6 Ys applySwap(Yg){Qh(Z3[V2],Z3[Vz]);T8}Z6 Zc pickDist(X7 Y8 N<=1)Zd 1;Zt r=Vv;Zi hi32=Kz(r Wy,lo32=Kz r;Zc lim=(lo32<3435973837u)?Y3 Hl,12):(Hl);Zd 1+Wn(((Zt)hi32*Kz lim)Wy;}Ze Zg<Z7>>X5;J8>PREF,J2;Ve res Yj,T4 Yj,Xd Yj Yj,Q2,bPrice,Tc;Vf Wu;Ve tax Yj Yj,toll;Ze ll prof Yj Yj;Vf lowP Yj,highP Yj;Yd slotPrices(){Yf Yb l=0,n=0;ll a Yj;V3(u!=v Y8 isAnc(Ke||Vq<=Kd)++l;Vh!isAnc(v,u)&&V0<Qi)a[n++]=Jg*L5[u]-O[u]*Ub;}sort(a,a+n);ll*p=prof[u];p[l]=0;Yh<n;++k)p[l+W3=p[l+k]+a[k]Xc x=lowP[u]=Xi l,Kd),y=highP[u]=Y3 l+n,Qi);ll Bi=*min_element(p+x,p+y+1)Y0 k=x;k<=y;k++)Jw-=Bi;}Ye Z9 v H8 l=Xi lowP[u],lowP[v]-1),r=Y3 highP[u],highP[v]-1)Zp l>r){Tq=1e5;Zf}Z4 f=Xw k){Zd prof[u][k]+prof[v][W3;};Y7 l<r Yb m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Y2 r=m;}Tq=Xl*f(l);}}Yd K7(Za t){Q2=.72;bPrice=.55;Tc=.48;Wu=4;Yo++u)W0)Xd[Wf=Be(Ke?sv(Ke*t-Tr(Ke-toll*Tq:-1e9;Zb Jk=0;Jk<Wu;++Jk){U5 Qe Zy=-1e6,Xu=Zy;Y1<N;++j Qe q=Jk%2?Xd[j][i]-res[j]:Xd[W6-T4[j]Zp q>Zy)Xu=Zy,Zy=q;Vh q>Xu)Xu=q;Vb Xu<-10)Xu=Zy<-10?0:Zy;Za&x=Jk%2?T4[i]:res[i];x=.55*x+.45*(bPrice*Xu+(1-bPrice)*Zy);}}}Yd alternatives(Yv){Zb Jk=0;Jk<2;++Jk){U5 Qe Zy=-1e6;Y1<N;++j Y8 Z5[Jk%2?i:j]==1+Z5[Jk%2?j:i]Uz q=Jk%2?Xd[j][i]-res[j]:Xd[W6-T4[j];Zy=Xi q,Zy);Vb Zy<-10 Uz&x=Jk%2?T4[i]:res[i];x=(x+Zy)*.5;}}}Yd U0{X5.W1,{})V4++a H9&Qp=X5[a]Y0 Hv<N;++b)if(Be(Ql)Qp.Zm b)Xc Yu=Y3 24,Zc(Qp Yl));partial_sort(Qp.Yk,Qp.Yk+Yu,Qp.Wz,Xw x,Zc y){Zd Xd[a][x]
-Q2*T4[x]>Xd[a][y]-Q2*T4[y];});Qp.U7(Yu);}PREF.assign(Zx)N*24,0);J2.W1,0)V4++a){J2[a]=Wn X5[a]Yl;Bj(X5[a].Yk,X5[a].Wz,PREF.Yk+Zx)a*24);}}Yq LinkHistory{Zc Yr Yj[16];Zw char pool Yj[16][16],options Yj[16];Ys indexRows(){Vi)Y1<Yu;j H8 n=0;Yh<Yu;k++Ls Yr[i][k]>=0&&Yr[i][k]!=Yr[W6)pool[W6[n++]=k;options[W6=n;}}Zc alternative(Zc i,Zc j,Zw seed Yb n=options[W6;Zd n?pool[W6[(seed*n)>>8]:j Wq Yu=0,slot=0;Ys save(Yv){U5)Yr[Ug]][slot]Lb;slot=(slot+1)&15;Yu=Y3 Yu+1,16);indexRows();}};Ze LinkHistory Y6;Vf Vx Yj,Uj Yj;Vf trust Yj,active Yj,na;Vf rare,activeP;Ve conf,Q3;Yd Jl(Yv,X7 Y8 N<4)Zd;Ve ev Yj,tmp Yj;Ya+1<N;++i Yb a=Ug],b=Ug+1];ev[i]=sv(Ql*Yi Ut(Ql Xc freq=0;Y1<Qk;j++)freq+=Y6.Yr[a][j]==b;trust[a]=freq;ev[i]+=conf*(Kj+40*Yi)*freq/16.;tmp[i]=ev[i];}na=0;trust[Z3.Hk]=0;Y1<N;j++Ls trust[j]<rare)active[na++]=j;Zc qidx=((Hl)*58)/100;J3(tmp,tmp+qidx,tmp+(Hl))Vl thr=tmp[qidx]Xc Xx=0;U5 Y8 Lu==N||ev[i]<thr||i-Xx+1>=16||!Zs(16)){V8=Xx;k<=i;++k){Vx[X2]=i-k+1;Uj[X2]=k-Xx+1;}Xx=Lu;}}}Vf BADA Yj,Wv=0;Ve BESTV Yj;Yd refreshBad(Yv){Ze pair<Za,Zc>Wi Yj;Zc n=0;Yh+1<Hr Yb a=X2,b=Z3[W3 Vl v=sv(Ql*Yi Ut(Ql;Wi[n++]={v-Xi v,BESTV[a])-Tc*T4[b],a};}Wv=Xi 1,Y3 n,N/10));J3(Wi,Wi+Wv-1,Wi+n);Ya<Wv;++i)BADA[i]=Wi[i].Xu;}J9 propose(Yv,X7,V6&m,Zw Zr=0){Zt r0=Vv;Zi b0=Kz(r0 Wy,b1=Kz r0;if(N>=5&&b0<(Zr?3650722201u:2018634629u)Yb x=Wn(((Zt)b1*Kz N)Wy,y;{V9 xb=Z5[BADA[((b1 H3)*Kz Wv)H3]],msk=-Wn((Wv!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}V9 px=Z3[x];Zh Zi cs=Y3 Zr?Zr:24u,Kz J2[px]);Zt r1=Vv Xc prefDir=0;if(Zr&&Qk>=4&&(r1 Wy<1073741824u H7=Y6.Yr[px][Zs(Qk)Lc y=Vu;}Vh!cs||Kz(r1 Wy<687194767u)y=Wn(((Zt)Kz r1*Kz N)Wy;Y2{Zi k1=1u+Kz(((Zt)Kz r1*cs)Wy Xc entry=PREF[Zx)px*24+Zs(Wn k1)];y=Z5[entry&0xFFFF];prefDir=entry H3;Vb Kp Zt r2=Vv Xc glim=(Zr||Kz(r2 Wy<2576980378u)?Y3 6,N):N;Zc Jm=1+Wn(((Zt)Kz r2*Kz glim)Wy;Zh Yt lt=x<y;Yt sd=(r2&1ULL)!=0;if(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zp Zr&&((r2>>42)&7ULL)<3ULL Yb clen=sd?Vx[Z3[y]]:Uj[px];Jm=clen Wq a1=sd?x+1:Tn,x-Jm+1),b1p=sd?y:x+1,c1=sd?Y3 Hl,y+Jm-1):y-1;Zc b2=sd?Y3 x,y+Jm):Xi y+1,x-Jm+1);Xv=0;V2=lt?a1:y;Jf=lt?b1p:b2;Vz=lt?c1:x;Ws;Yp}if(N>=3&&b1<1073741824u Yb p1=Zs(N),d=1+pickDist(Va),p2=p1+d;if(p2>=N)Yc Xv=1;V2=p1;Vz=p2;Jf=-1;deltaSwap(W4;Yp}Zi rl=Kz(Vv Wy Xc Wt=1+(rl>=2362232013u)+(rl>=3435973837u)Zp rl>=3951369912u)Wt=4+Zs(5)Xc d=pickDist(Va),i=Zs(N);Zh Yt fw=(Vv&1ULL)!=0;Xv=0;V2=fw?i:i-d;Jf=fw?i+Wt:i;Vz=fw?i+Wt+d-1:i+Wt-1;if(V2<0||Jf<=V2||Vz<Jf||Vz>=N)Yc Ws;Yp}Wm four(Yv,X7,V6&m,Zc Yz,Zc bias){Zt r=Vv Xc x=Zs(N),y Zp(r&7)<2&&Wv)x=Z5[BADA[Zs(Wv)]]Xc u=Z3[x]Zp(r&24)&&J2[u])y=Z5[PREF[24*u+Zs(1+Zs(Y3 12,J2[u])))]Vm];Vh(r&32)&&Qk>=4 Yb Qu[Zs(Qk)Lc y=Vu Ho y=Zs(N)Zp Kp Zc a=Y3 x+1,y),c=Xi x+1,y)Xc p=1+Zs(Yz),q=1+Zs(Yz)Zp(r&192)Ln)p=Vx[Z3[y]],q=Uj[u]Zp((r>>12)&15)<(Zw)bias)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q Ho b=a+p,d=c+q;if(a<0||b>=c||d>N)Yc Xv=2;Tv=b;Vz=d-1;m.j=c;Z4 cross=L2 Yb x=Ua(i-1),y=Ua(j-1),v=Ua(i),w=Ua(j);Zi l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);Ba l&Vc+(h&Vc);H0+(h Vp);};cross(a,c);cross(b,d);Kn=(Yn[d]T5[b])*(Yw[c]-Yw[a])-(Yw[d]-Yw[b])*(Yn[c]T5[a]);Yp}Wm fourPrec(Zh J1;Wo)Zb v:K2[X2]Ls Vu>=b&&Vu<d)Yc V8=c;k<d;k++)Zb v:V5[X2]Ls Vu>=b&&Vu<c)Yc Yp}Wm fourFeas(Zh J1;Wo)if(k+d-b>hi[X2])Yc V8=c;k<d;k++Ls k+a-c<lo[X2])Lq step=d-c-(b-a)Zp step)V8=b;k<c;k++Ls k+step<lo[X2]||k+step>hi[X2])Yc Zd fourPrec(W4;}Yd fourApply(J1;Zc temp Yj;Z4 p=Jx;Bj(p+a,p+b,temp);Bj(p+c,p+d,Hw)Qt+a+(d-c),p+b,(c-b)*Xb);Bj(temp,Hw,p+d-(b-a));Bj
(Hw,Hw+(d-c),p+a);s.U8(a,d-1);}Wm Q4(Ka){Zd Xv==2?fourFeas(W4:Xv==0?feasibleBlock(W4:Tb(W4;}Z6 Ys applyMove(Yg Y8 Xv==2)fourApply(W4;Vh Xv==0)applyBlock(W4;Y2 applySwap(W4;s.W7;}Lo deltaF(Ka,Zc phase,Za Z0=Ui Y8 phase==0)Zd-(Za)Kn*Xl;Vg v=dlogqFast(s.G,Yi,(Za)Jc*0.001)-Z0*(Za)Kn*Xl-(Za)Je*2e-6;Zd(La+Kn>B&&Kn>0)?-Z8:v;}Ve estimateT0(Yv,X7,Zc phase Qe sum=0;Zc cnt Qw it=0;it<4000&&cnt<600;it++){Kr,phase)Zp d<0&&isfinite(d)){sum+=-d;cnt++;}}Zd cnt?(sum/cnt)/0.9:1e-6;}Ze Zo K8;Ve U9=-Z8;Yd Yx(Yv Y8 La>B)Zd;Za f=s.F(H2 f>U9){U9=f;K8=s;}}Yd budgetPhase(Zk,X7,Lp){Zo Bk=s;Za T0=estimateT0(Jv,0),T=T0,Uw=Ui/T,Xx=Zv Zj long it=0;La>B;it++Y8(it&255)Ln Qe t=Zv L4/Xi 1e-9,Z1-Xx);T=T0*pow(1e-4,Vs);Uw=Ui/T;}Kr,0)Zp d<0&&Qf>=fastAccept(d*Uw)Tt!Q4(W4)Zf Vn Zp La<Bk.Y9)Bk=s;}s=Lt(Bk);}Yq Zn{Ze Vy X6=1000000;Yt Uk=Zq Zc X8=0,Yy Yj={},D Yj,V7 Yj;alignas(32)X4 LOK[528],HIK[528],Xd[528];Ys adjust(Yv){Yh<Hr Yb&w=V7[X2];w=Uf w+(D[k]?2:-1),4,20);}Wp s);Yh<Hr)Yy[W3=Yy[k]+D[k];X8=Yy[N];}Vf Xa(Zc v,Zc k){Zd Xi{0,V0-k,k-Vq});}Ys refresh(Yv,Zc k H7=X2;LOK[k]=V0-k;HIK[k]=k-Vq;Xd[k]=V7[v];D[k]=Xd[k]*Xa(v,k);}Ys Wp Yv){Yh<Hr)Lv,k)Wq Vt(Zh V6&m)Kb X8?Yy[Tp]-Yy[V2]:0;}Hm Reject>Yt run(Zc Q5,Zc to,Zc sh,Zc&Xo,Reject&Wa)Zh{Zb j0=Q5;j0<=to;j0+=16 Yb mx=0,sum=0;if(j0+15<=to){Zb j=j0;j<j0+16;Lz,HIK[j]+sh))T2[j];}}Y2{Zb j=j0;j<=to;Lz,HIK[j]+sh))T2[j];}Vb mx>8)Yc Xo+=sum;if(Wa(Xo))Yc}Yp}Hm Reject>Zc Vj(Ka,Zc Td,Reject Wa)Zh{if(Uk)Zd 0;V9 a=V2,b=Jf,c=Vz;if(Xv==2 Yb j=m.j,d=c+1,z=-Td Zp!run(a,b-1,d-b,z,Wa)||!run(j,c,a-j,z,Wa)||!run(b,j-1,d-j-b+a,z,Wa))Zd X6;Zd z;Vb Xv Yb V1[c],u=Xa(x,c),v=Xa(y,a)Zp Xi Ke>8)Zd X6;Zd Xd[a]*u+Xd[c]*v-D[a]-D[c]Wq Xo=-Td;if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)Zd X6 Zp!run(a,b-1,c-b+1,Xo,Wa)||!run(b,c,a-b,Xo,Wa))Zd X6;Zd Xo;}Ys Te(Ka,Zc Xo Y8 Uk)Zd;V9 was=X8;X8+=Xo;V9 a=V2,c=Vz;if(Xv==1){Lv,a);Lv,c)Ho V8=a;k<=c;++k)Lv,k)Zp X8){V8=was?a:0;k<=(was?c:Hl);++k)Yy[W3=Yy[k]+D[k]Zp was&&Xo)V8=c+2;k<=N;k++)Yy[k]+=Xo;}}};Ve rent;Ze Vg blend=0.253,alive=1.29,valuePrice=1.16;Ze Vg drop=2.4;Yd rerank(Yv,Zc u Yb i=Ko,Yu=Hn r=1./(Up)Vl Wi[24],Vd=0.002+100.0*Yi;Zc*Qp=PREF.data()+24*u;Zb v:X5[u]Yb j=Vu,p=Ua(j-1)Vl join=sv(Ke*Yi Ut(Ke,lost=sv(p,v)*Yi Ut(p,v)Xc dv=W2(v,i+(i<j)),du=W2(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yn[j]T5[Lu],pm=Yw[j]-Yw[Lu];dCv=Jg*pm-Ub*om;dCu=om*L5[u]-pm*O[u]Ho{ll om1=Yn[Lu]T5[j+1],pm1=Yw[Lu]-Yw[j+1],om2=Yn[i]T5[j],pm2=Yw[i]-Yw[j];dCv=om1*Ub-pm1*Jg;dCu=O[u]*pm2-L5[u]*om2;}Za penV=Vd*Y3 0.5,0.06*dv)+Uf 0.65*Za(dCv)*Xl,-0.5*Vd,2.0*Vd)Vl penU=Vd*Y3 0.5,0.06*du)+Uf 0.65*Za(dCu)*Xl,-0.5*Vd,2.0*Vd)Xc entry=((penV<=penU?2:1)<<16)|v;Za forgone=p<0?0:lost-res[p]Vl Xn=join-rent*Tq-Tc*forgone-(1-Tc)*T4[v]*Q2-Y3 penV,penU)-Vd*(0.25*abs(i-j)/N)Zp p>=0)Xn-=Q3*Vd*(trust[p]/16.0)Zp v==X5[u].Xy())Xn+=.35*Vd;Za z=join*r,reg=z-(T4[v]+res[u])*r,di=abs(Lu-j),fee=r*Tq Vl pu=dCu*(r*Xl),pv=dCv*(r*Xl)Vl Li=Uf Y3 pu+.1*du,pv+.1*dv),-1.,3.)Vl U6=.29*Y3 8.,.2*Y3 du,dv))-.74*Y3 1.,.2*du)-.54*Y3 1.,.2*dv)Vl Lj=1.9*z+3.02*reg-1.16*Xi 0.,reg)-1.18*forgone*r-1.37*Y3 1.,fee);Lj+=U6-.4*Y3 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X5[u].Xy());Lj-=alive*(p>=0?trust[p]/16.:0.);Lj-=valuePrice*(.39*Uf pu,-1.,3.)+.25*Uf pv,-1.,3.)-.24*Uf Y3 pu,pv),-1.,2.)+.71*Li+.51*Uf Li,0.,2.));Xn=(1.-blend)*Xn*(r*4.9)+blend*Lj-drop*(Lu==j)Xc k=Yu++;Y7 k&&Wi[k-1]<Xn){Wi[k]=Wi[k-1];Qp[k]=Qp[k-1];--k;}Wi[k]=Xn;Qp[k]=entry;}}Ve initialExtraPrice(Yv Qe sum=Bc;W0)sum+=abs(Za(Jg)*Yw[N]-Za(Ub)*Yn[N])*Xl;Zd Uf 0.003*N/(sum
+0.1),0.45,4.0);}Vf tableQ Yj[32],slotsQ[25][32];Ze Zi Zl Yj Yj;Yd fillQ(Zc u,Zw sh Yb cs=Y3 sh,(Zw)J2[u]);Ya<32;++i Yb h=slotsQ[cs][i];Ly[i]=cs?PREF[u*24+h]:u;}}Yd initQ(Zw sh){Ya<=N;i++)Zl[i][N]=Zl[N][i]=0;V8=1;k<=24;++k Qe prob=0,g=0;Zc j Qw i=1;i<=k;++i)g+=Ui/i;Ya<k;++i){prob+=g/k;g-=Ui/(Lu);Y7 j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Yo++u){fillQ(u,sh);W0)Zl[Wf=(sr(Ke&Vc+((sr(Ke Vp<<19);}}Vf oldP=2,GAP=6,coalP=3;Wm quick(Yv,X7,V6&m){Zt r=Vv Xc u=Jd Zt(Zi(r))*N)Wy Zp Zc(r>>Ki(r H3 Vm)*na)H3];Vh(r&3)Ln&&Wv)u=BADA[((r H3 Vm)*Wv)H3]Xc id=0,x=Ko,e=Ly[(r>>35)&31]Xc v=e Vm;if(Jd r>>47)&7)<oldP&&Qk>=4){id=((r>>56)*Qk)>>8;Qu[id]Zp v<0||Ua(x+1)==v){id=Y6.alternative(u,id,(r>>4)&255);Qu[id Lc}e=v Wq y=Vu Zp Kp Yt X0=x<y;Yt X1=((e H3)&&((r>>40)&3))?Yt(e Vp:Yt(r>>42&1)Xc Jm=1+Jd(r>>50 Vm)*GAP)>>14)Zp Jd r>>43)&7)<coalP)Jm=X1?Vx[v]:Uj[u];{if(X1?(x+Zc(X0)<V0-8||x+Zc(X0)>Vq+8):(y-Zc(X0)<Kd-8||y-Zc(X0)>Qi+8))Yc Vb!(e H3)&&oldP>Zc(r>>47&7)&&Qk>=4 Yb ref=id;Jm=1;if(X1){Y7 y+Jm<N&&Y6.Yr[Z3[y+Jm-1]][ref]==Z3[y+Jm])++Jm Ho{Y7 x>=Jm&&Y6.Yr[Z3[x-Jm]][ref]==Z3[x+1-Jm])++Jm;}}Zc z=X1?y+Jm:x+1-Jm;Zc a=V2=X0?Y3 x+1,Tn,z)):y;Zc b=Jf=X0?(X1?y:x+1):Y3 x,Xi y+1,z))Xc c=X0?Xi y,Y3 N,z)):x+1;Vz=c-1;Zc i=a?Z3[a-1]:N,j=Z3[b-1],k=Z3[c-1],A=Z3[a],D=Z3[b],C=c==N?N:Z3[c];Zi g=Zl[i][D]+Zl[j][C]+Zl[k][A],h=Zl[i][A]+Zl[j][D]+Zl[k][C];Jc=Zc(g&Xk-Zc(h&Xk;Je=Zc(g Ji-Zc(h Ji;Kn=(Yn[c]T5[b])*(Uu)-(Yw[c]-Yw[b])*(Uo);Yp}Vf crossed Yj[6],xc Yj,scan;Ve term,Jn;Ze X4 Lk Yj Yj;Z6 Zc Bl(Yv,Zc a,Zc c Jb=Z3[a-1],v=Z3[c-1],V1[c];Zd Lk[u][y]+Lk[v][x]-Lk[u][x]-Lk[v][y];}Yd pairCuts(Yv,Zc u Yb a=Ko+1,n=0,k[6]Zp a<N)Zb z=0;z<J2[u];z H8 b=Z5[PREF[24*u+z]Vm]Xc d=abs(b-a)Zp!b||d<2 Xt v=Z3[b-1],V1[b]Xc A=W2(x,b)+W2(y,a)Xc B=W2(u,b-1)+W2(v,a-1)Xc g=Bl(s,Ql-Zc(term*28000*(Za(d)/N+.16*Y3 9,Y3 A,B)))H2 n>=6&&g<=k[5]Xt t=Y3 n,5);Y7 t&&k[t-1]<g)k[t]=k[t-1],Hs[t]=Hs[t-1],--t;k[t]=g;Hs[t]=y;n=Y3 6,n+1);}xc[u]=n;}Wm braid(Ld,Zc Yz,Zc bias Jb=U1(N),x=Ko+1 Zp!xc[u]||x>=N)Lq y=Z5[Hs[U1(1+U1(xc[u]))]]Zp x>y)Qh(x,y)Zp!x||x+1>=y)Lq a=0,b=0,c=0,d=Hn Zy=-1e99;Y1<scan;j++){Zt w=Kf Xc i=1+Jd(w Wy*Yz)Wy Xc k=(w&15)<(Zw)bias?i:1+Jd(w>>8 Vm)*Yz)H3)Xc A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zp!A||A<0||B>=C||D>=N Xt f=w&16?Bl(s,A,C):Bl(s,B,D);ll Y9=(Yn[D]T5[B])*(Yw[C]-Yw[A])-(Yw[D]-Yw[B])*(Yn[C]T5[A])Vl q=f-Y9*Jn;if(q>Zy)Zy=q,a=A,b=B,c=C,d=D,Kn=Y9;Vb!a)Yc Xv=2;Tv=b;Vz=d-1;m.j=c;Z4 add=L2 Yb x=Ug-1],y=Z3[j-1],v=Ug],w=Z3[j];Zi l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);Ba l&Vc+(h&Vc);H0+(h Vp);};add(a,c);add(b,d);Yp}Ve coins[4096];Vf multiK,nShift;Wm fan(Ld,Za Uw,Za Z0,Za slack,Za&Wj){Zt a=Kf,b=Kf Xc u=Jd Zt(Zi(a))*N)Wy Zp Zc(a>>Ki(a H3 Vm)*na)H3];Vh!(a&3)&&Wv)u=BADA[((a H3 Vm)*Wv)H3]Xc i=Ko+1,e=Ly[a>>35&31],v=e Vm;if(Zc(a>>46&7)<oldP&&Qk>=4){Qu[(a>>56)*Qk>>8 Lc e=v Wq j=Vu Zp i==j||i-1==j)Yc Yt X1=e H3&&(a>>40&3)?Yt(e Vp:Yt(a>>42&1)Zp X1?W2(v,i-(i>j))>8:W2(u,j-(i<=j))>8)Lq x=i==N?N:Ug],y=!j?N:Z3[j-1];ll q=Yn[j]T5[i],p=Yw[j]-Yw[i]Vl P=Xl*Z0*p,Q=Xl*Z0*q;Zc Jm=Zc(a>>43&7)<coalP?(X1?Vx[v]:Uj[u]):1+Jd(a>>50)*nShift)>>14)Xc mn=i<j?(X1?j+1:0):j+1,mx=i<j?(X1?N:i-1):i-1;if(mn>mx)Lq k=X1?Y3 mx,j+Jm):Xi mn,i-Jm);Zi l=Zl[Wf,h=Zl[u][x]+Zl[y][v];Vg Vd=Yi*Kj;Za th=1/Uw,Zy=0;Zc kept=-1;Zb t=0;t<multiK;t H8 w=k+(X1?t:-t)Zp w>mx||w<mn)w=X1?mn+t-1:mx-t+1;if(w<mn||w>mx)Xh Zc o=w?Z3[w-1]:N,d=w<N?Z3[w]:N;Zi ge=l+Zl[y][d]+Zl[o][x],Td=h+Zl[o][d]Xc dg=Zc(ge&Xk-Zc(Td&Xk,dr=Zc(ge Ji-Zc(Td Ji Vl Jo=coins[b&4095]*th;Za z=slack+dg*Vd-dr*2e-6-(Yn[w]T5 L1*P
+(Yw[w]-Yw L1*Q+Jo;if(z>Zy){Zy=z;Wj=Jo;kept=w;Jc=dg;Je=dr;Xh}b>>=12;Vb kept<0)Yc k=kept;V2=Y3{i,j,k});Vz=Xi{i,j,k})-1;Jf=i+j+k-V2-Vz-1;Kn=(Yn[k]T5 L1*p-(Yw[k]-Yw L1*q;Yp}Vf maxBlock,extendC;J9 lift(Yg,Zn&w,Za Jo,Un,RNG&r Xg=Tp;Yt Xf=b-a<c-b;if(Y3 b-a,c-b)>4||c-a<3)Yc Zt keep[8]={};Z4&Qp=Xf?L7:L6;Z4 add=Xw v H9*p=&Qp[Lg*v]Y0 z=0;z<Lg;z++)keep[z]|=p[z];}Xc l=Xf?b:a,h=Xf?c:b;V8=Xf?a:b;k<(Xf?b:c);k++)add(X2)Xc p Yj,t Yj,n=0,f=0;Yt spread=extendC&&U1(16)<extendC;Zc Q6=-1;Zb d=0;d<h-l;d H8 k=Xf?l+d:h-d-1,x=X2;Yt force=keep[x>>6]>>(x&63)&1 Zp!force&&spread&&k==Q6){force=Hi add(x);Vb force Y8 n>=maxBlock)Yc t[n++]=x;if(spread&&((Xf?Vx[x]:Uj[x])>1))Q6=k+(Xf?1:-1)Ho p[a+f++]=x;Vb!n||!f)Yc if(Xf){Bj(Lw+a,Lw+b,p+a+f);Bj(t,t+n,p+c-n)Ho{Kt(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Bj(Lw+b,Lw+c,p+a+n)Wq dg=0,de=0,Vj=-w.Vt(m),u=Ua(a-1),v=u;ll po=Yn[a],dc Qw i=a;i<=c;i H8 x=i==c?Ua(c):p[i],y=Ua(i);Zi j=sr(u,x),k=sr(v,y);dg+=Zc(j&Vc-Zc(k&Vc;de+=Zc(j Vp-Zc(k Vp;u=x;v=y;if(i==c)Xh Zc d=W2(x,i)Zp d>8)Yc Vj+=d*w.V7[x];dc+=(po-Yn[Z5[x]])*L5[x];po+=O[x];Vb La+dc>B||dg*Kj*Yi-de*2e-6-Z0*dc*Xl+Jo<=Zu*Vj)Yc Bj(p+a,p+c,Lw+a);s.U8(a,c-1);La+=dc;s.Gi+=dg;s.Ei+=de;s.syncGE();w.Te(s,m,Vj);Yp}Ve Bm[65536],therm,baseNoise;Vf lenG,keepG;J9 heatBath(Ld,Za Uw,Un,Za&Wj Yb a=(Wv&&U1(4)Ln)?(Z5[T6]+1)%N:U1(N)Xc Wt=Y3 N-a,U1(16)<keepG?Vx[Z3[a]]:1+U1(lenG))Xc b=a+Wt,V1[b-1],lo0=0,hi0=N-Wt;Zb i=a;i<b;i++Jb=Ug];lo0=Xi lo0,Kd-i+a);hi0=Y3 hi0,Qi-i+a)Y0 v:V5[u]Ls Vu<a)lo0=Xi lo0,Vu+1)Y0 U4)if(Vu>=b)hi0=Y3 hi0,Vu-Wt);Vb lo0>hi0)Lq l=Ua(a-1),h=Ua(b);Z4 Xn=L2){Zi z=sr(i,j);Zd Zc(z&Vc*Yi*Kj-Zc(z Vp*2.e-6;}Vl Q2=Z0*Xl*(Uu),beta0=Z0*Xl*(Uo)Vl c0=Xn(l,x)+Xn(y,h)-Xn(l,h)-Q2*Yn[a]+beta0*Yw[a];Zw Vo=Kf Vm;Za T=therm/Uw,ss=0;Zc Qo=-1;Za Zy=c0+T*baseNoise*Bm[Kf Vm]-Y3 2.e-3,Zu*8)Y0 k=lo0;k<=hi0+Wt;k++Y8(k>=a&&k<=b)||(k<a?k:k-Wt)<lo0||(k<a?k:k-Wt)>hi0 Xt i=Ua(k-1),j=Ua(k)Vl z=Xn(i,x)+Xn(y,j)-Xn(i,j)-Q2*Yn[k]+beta0*Yw[k]Vl nx=Bm[(Vo+k)Vm]*T;if(z+nx>Zy)Zy=z+nx,Qo=k,ss=nx;Vb Qo<0)Yc V2=Y3 a,Qo);Vz=Xi b,Qo)-1;Jf=Qo<a?a:b;Ws;Wj=Xi 0.,ss);Yp}Vf invK,invQ Yj[12],nr Yj;Yd Us{Z9 v H8 n=Hn Qg[12];Ye{if(Xd[Wf<-1e6 Uz x=Xd[Wf-Q2*res[u]Xc t=Y3 11,n)Zp n==12&&x<=Qg[11])Zf Y7 t&&x>Qg[t-1])Qg[t]=Qg[t-1],Tu[t]=Tu[t-1],t--;Qg[t]=x;Tu[t]=u;n=Y3 12,n+1);}nr[v]=n;}}Vf layers;Ve Tf,Ll,recovery;Ve weightR,limitR,pruneR,Bn;Ze array<ll,3>oldKey[24];Vf W8;Vf tick,Bo;Ve caution;Vf dead Yj Yj;Vf nextK,stepK;Z6 Ys turn(K1,Zh V6&m,Zc Xo Y8 w.Uk){Vn;Zd Wq*p=Jx+V2,x=Tx<y){Qn(t,p,Xb*x)Qt,T7;Qn(p+y,t,Xb*x)Ho{Qn(t,T7 Qt+y,p,Xb*x);Qn(p,t,Xb*y)Wq was=w.X8;w.X8+=Xo;Zc Xx=was?w.Yy[V2]:0;ll o=Yn[V2],r=Yw[V2]Y0 k=V2;k<=Vz;k++H7=X2;Z4&z=data0[v];Vu=k;Yn[W3=o+=z.o;Yw[W3=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Xd[k]=w.V7[v];w.D[k]=b*Tn,Xi l,h));w.Yy[W3=Xx+=w.D[k];Vb w.X8 Y8!was)fill(w.Yy+1,w.Yy+V2+1,0)Zp!was)fill(w.Yy+Vz+2,w.Yy+N+1,Xx);Vh Xo)V8=Vz+2;k<=N;k++)w.Yy[k]+=Xo;}s.W7;}J9 Tg;J9 Lm(K1,Zh V6&m,Za room,Un,Zc Wu Y8 Wu==W8)Tg=Zq Zc Td=w.Vt(m);oldKey[Wu]={La,s.Gi,s.Ei};Z4 no=[]Wn{Yc}Xc v=w.Vj(s,m,Td,no)Zp v==w.X6)Yc turn(s,w,m,v);room-=v*Zu;Zc cuts[3]={V2,V2+Tp-Jf,Tp}Xc g=-1;Za low=1e5;V8:cuts)if(k&&k<N Yb x=Z3[k-1],y=X2 Le Vl z=(e&Xk*Kj*Yi-.002*((e Ji*Kj)-res[x]-T4[y]Zp z<low)g=k,low=z;Vb g>0 Jb=Z3[g-1],v=Z3[g]Xc limit=Y3 J2[u],stepK)Xc n=Y3 invK,nr[v])Vl Zy=Wu?-Ll:0.,remain=Hn Bp=Wu?-Ll-limitR*Bn:0.;Za ceiling=Wu?pruneR*Bn:0.;V6 more,backup;Zc arg1=N,arg2=N;Zh Yt branch=Wu&&!Tg;Za Xu=Zy,K9=0.;Zc Jp=limit+n;Zc trials
=Jp?nextK:0;Zc z0=0,Wt=1;Zc a0=Z3[g-1],b0=Z3[g];Zi Td=Zl[a0][b0]Y0 t=0;t<trials;t+=2 Yb z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;Zc i=g,j=g;if(z<limit)j=Z5[PREF[u*24+z]Vm];Y2 i=Z5[Tu[z-limit]]+1;Zc Jm=Wt Zp++z0==Jp)z0=0,++Wt;if(i==j||i==j+1 Xt a=Y3 i,j),b=Xi i,j)Xc xi=i==g?a0:Ug-1],yi=i==g?b0:i==N?N:Ug],xj=j==g?a0:j?Z3[j-1]:N,yj=j==g?b0:Z3[j];Zi one=Zl[xi][yj],two=Td+(i==g?Zl[xj][yj]:Zl[xi][yi]);ll po=Yn[i],pp=Yw[i],O2=Yn[j]-po,P2=Yw[j]-pp;Zc k0=i>j?Xi a+1,b-Jm):Tn,a-Jm),k1=i>j?Y3 b-1,a+Jm):Y3 N,b+Jm)Y0 X1=0;X1<2;X1 H8 k=X1?k1:k0;if(k==a||k==b)Zf V6 h;Zc L=h.a=Y3 a,k),D=Xi b,k),C=h.b=a+b+k-L-D;h.c=D-1;if(L==V2&&D-1==Vz&&C==cuts[1]Tt!w.Uk&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8)Xt xk=k?Z3[k-1]:N,yk=k<N?X2:N;Zi A=one+Zl[xj][yk]+Zl[xk][yi],Z=two+Zl[xk][yk];h.dGi=Zc(A&Xk-Zc(Z&Xk;h.dEi=Zc(A Ji-Zc(Z Ji;h.dC=(Yn[k]-po)*P2-(Yw[k]-pp)*O2;Za rem=room+h.dGi*Kj*Yi-Ku*h.dEi-h.dC*Z0*Xl;Zc d=w.Vt(h)Zp rem+Zu*d<=Bp Xt p=w.Vj(s,h,d,Xw z){Zd rem<=Zu*z+Bp;}H2 p==w.X6||rem<=Zu*p+Bp Uz Kk=room+deltaF(s,h,1,Z0)Vl Ha=Kk-Zu*p;if(Ha<=Bp)Zf array<ll,3>Wi{La+h.dC,s.Gi+h.dGi,s.Ei+h.dEi}Xc ix=Wu;Y7 ix<=W8&&oldKey[ix]!=Wi)ix++Zp ix<=W8 Tt Ha>0 Y8!Y4,h))Zf turn(s,w,h,p);Yp}{Z4 weak=Xw x,Zc y Y8 x==N||y==N)Zd 0.;Za q=res[x]+T4[y]Le;Zd q-(e&Xk*Kj*Yi+.002*((e Ji*Kj);}Vl opt=Xi{weak(xi,yj),weak(xj,yk),weak(xk,yi)});Ha+=Y3 ceiling,weightR*opt)Zp Ha<=H4 Xt x=Z3[L],y=Z3[D-1]Zp tick-dead[x][y]<Bo)Ha-=caution*Bn;if(Ha<=H4||!Y4,h)Tt Ha>Zy Y8 branch)backup=more,Xu=Zy,K9=remain;Zy=Ha;more=h;remain=Kk;arg1=x;arg2=y;}Vh h.a!=more.a||h.b!=more.b||h.c!=more.c){backup=h;Xu=Ha;K9=Kk;}Bp=Xi Bp,H4-ceiling);}}Vb more.b Y8 Lm(s,w,more,remain,Lx,Wu-1))Yp dead[arg1][arg2]=tick;if(backup.b&&!Tg){Tg=Hi if(Lm(s,w,backup,K9,Lx,Wu-1))Yp}}}V6 inv;inv.a=V2;inv.c=Vz;inv.b=cuts[1];inv.dC=-Kn;inv.dGi=-Jc;inv.dEi=-Je;turn(s,w,inv,-v);Yc}Yq Survival{Zc H5=0,n Yj,Xz Yj;Ys Te(Yv){++H5;Wr Jb=X2,v=Ua(k+1)Zp n[u]&&Xz[u]==v)n[u]++;Y2 n[u]=1,Xz[u]=v;}}Za strength Y5 Kb n[a]&&Xz[a]==b?Y3 1.,Za(n[a])/Xi H5,1)):0.;}}Wb;Yq Trellis{using U64=Zt;Ze Vy M=3841,H=8192,K=12288,J=4096;Yq Arc{J4 v,Q6;};Yq Front{Zc tail,Yr;Za score;};Yq Set{U64 Wi;Zc head;ll Wc;U64 sig;};Yq Map{Set Ww[M+1]Xc Yu=0;Zc Qp[H]={};X4 Wx[4][J],Yr[4][M+1];Ys Wp){Yu=0;memset(Qp,0,sizeof(Qp));memset(Wx,0,sizeof Wx)Wq slot(U64 x){Zw g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Y7 Qp[g]&&Ww[Qp[g]].Wi!=x)g=(g+1)&(H-1);Zd g Wq add(U64 x,U64 sig=0 Yb&i=Qp[slot(x)]Zp!i){i=++Yu;Ww[i]={x,-1,0,sig}Y0 Hv<4;b++H9&w=Wx[b][(sig>>(b*12))&(J-1)];Yr[b][i]=w;w=i;}}Zd i;}}tables[2];Front line[2][K];Arc choice Yj[K];X4 p[M]Yj;U64 Wi[512],Qz[M],tag Yj,Hb[M]Xc n=0;Zc Bq=3840;Za Xx=0.283,Yr=Xx;Trellis(){RNG r(93979)Y0 z=0;z<512;z++){Wi[z]=(Kf&~511ull)|z;if(z<505)tag[z]=Kf&~(U64(J-1)<<((z&3)*12));}}Ys save(Yv,Za Vs Y8 Vs<Yr||n>=Bq||n>=M-1)Zd;copy_n(Jx,N,p[n++]);Yr+=(.985-Xx)/Bq;}Ys solve(Zk,Za Th,Zc Wd=0,Za Z0=1.){copy_n(Jx,N,p[n])Xc r=n+1-Wd;Uq(Qz,r,0);Uq(Hb,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->Wp);x->Ww[x->add(0)].head=0;u[0]={N,-1,0}Vl Wk=Yi*Kj;Za Zy=Wg;Zc end=-1,idx=-1;Za Wj=0;Z4 w=[&]Y5{Zi h=Zl[a][b];Zd(h&Xk*Wk-(h Ji*Ku;}Xc by[M];Wr Y8!(k&3)&&Zv>Th)Xh y->Wp)Y0 j=0;j<r;j++H7=p[j+Wd][k];Qz[j]^=Wi[v];Hb[j]^=tag[v];by[j]=y->add(Qz[j],Hb[j])Wq q=0;Zc ref=X2,Q3=k?Z3[k-1]:N;Wj+=w(Q3,ref)T5[k]*L5[ref]*Xl*Z0;Zb h=1;h<=x->Yu;h++){Set&Q5=x->Ww[h]Zp Q5.head<0)Zf Zb Hv<4;b++)Zb t=y->Wx[b][(Q5.sig>>(12*b))&(J-1)];t;t=y->Yr[b][t]){U64 Xo=Q5.Wi^y->Ww[t].Wi;Zc z=Xo&511 Zp(z&3)!=b
||z>=N||Xo!=Wi[z]||lo[z]>k||hi[z]<k Uz Kk=-1e30;Zc arg Qw i=Q5.head;i>=0;i=u[i].Yr Qe f=u[i].score+w(u[i].tail,z)Zp f>Kk)Kk=f,arg=i;}Kk-=Q5.Wc*L5[z]*Xl*Z0;Set&to=y->Ww[t];to.Wc=Q5.Wc+O[z]Zp q>=K)Zf choice[k][q]={(J4)z,(J4)arg};v[q]={z,to.head,Kk};to.head=q;if(t==by[r-1]Yb Xz=k+1<N?Z3[W3:N;Za f=Kk-Wj+w(z,Xz)-w(ref,Xz)Zp f>Zy)Zy=f,end=k,idx=q;}++q;}Vb!q)Xh Qh(Ke;Qh(x,y);Vb end<0)Zd;Z4 ans=Z3;V8=end;k>=0;k--H9 a=choice[k][idx];idx=a.Q6;ans[k]=a.v;Vb X3(ans)&&scoreF(ans)>s.F()+Wg Y8 fullCost(ans)<=B)s.Wp ans),Ym Vh Z0<2.5&&Zv<Th)solve(s,Th,Wd,Z0==1.?1.5:2.5);}}};Ze Trellis net;Yq Flow{Zt known Yj[8]={};X4 Q6 Yj={},Li Yj={}Xc periods=Hn turn=1.,nov=1.,response=1.,switched=-1.;Ys observe(Yv,Za Xp Yb dif=0,add=0,dist=0;Wr Jb=X2,v=k==Hl?N:Z3[W3;Zt&Qp=known[u][v/64],h=Qc(v&63);dif+=v!=Q6[u];add+=!(Qp&h);Qp|=h;dist+=Y3 12,abs(Li[u]-k));Li[u]=k;Q6[u]=v;Vb++periods==1)Zd;Za z=dif+.03*N;turn+=.2*(Za(dif)/N-turn);nov+=.2*(add/z-nov)Vl movement=Uf dist/(9.*z)-(1.23-.46*Xp),-.55,.55);response=exp(0.5625*movement)Vl detect=nov;if(switched<0&&Xp<Tf&&Xp>=.18&&detect<0.07){switched=Xp;Tf=Xp;}}}K3;Yq Pivot{Zc mode=1,extent=12,outer=5;Zc every=2048,bias=5;Za heat=.35,Xx=.28;Yq Option{ll Y9;Za Wi;Zc cut,Ha,risk,Xo;};Yq List{Option a[16]Xc n,edge;Ys put(Option q Yb j=n++;Y7 j&&a[j-1].Wi<q.Wi)a[j]=a[j-1],--j;a[j]=q;}};Yq Pick{V6 m;Zc mid=0,Xo=Hn Xn=0,Wi=0;};Ve jitter(Za amp,Zw seed,Zc u,W5 amp*Bm[((seed^Zw(u*509+v))*0x9e3779b9u)H3];}Yt choose(Yv,Zh Zn&w,Zc h,Un,Za Jo,Za scatter,Zw seed,Pick&ans){List X0[41],Xf[41]Xc sizes[2]={};Vg Wk=Yi*Kj;Zh Yt clean=Bb+s.G>=1.;V9 f=Z3[h-1],t=Z3[h];Zw Bi=Zl[f][t]Y0 X1=0;X1<2;X1 H8 n=X1?N-h:h;Z4 groups=X1?Xf:X0;Zb Q7=0;Q7<=Y3 n-1,extent);Q7 H8 i=X1?h+Q7:h-Q7;Zc u=X1?Ug]:Ug-1]Zp W2(u,h-1+X1)>8||(!Q7&&mode==2))Zf Z4&q=groups[sizes[X1]];q.n=0;q.edge=u Zp!Q7)q.put({0,0,h,0,0,0});Y2 Zb Wt=1;Wt<=Y3 n-Q7,outer);Wt H8 c=X1?i+Wt:i-Wt;V6 m;V2=X1?h:c;Jf=i;Vz=(X1?c:h)-1 Zp!Y4,m))Xh Zc Xo=w.Vj(s,m,w.Vt(m),[]Wn{Yc}H2 Xo==w.X6 Xt p=c?Z3[c-1]:N,d=c<N?Z3[c]:N;Zw Td=Zl[p][d]+Zl[Ug-1]][Ug]];Zw Lj=X1?Zl[p][t]+Zl[Ug-1]][d]:Zl[p][Ug]]+Zl[f][d]Xc g=Zc(Lj&Xk-Zc(Td&Xk,r=Zc(Lj Ji-Zc(Td Ji;ll money=(Yn[Tp]T5 L1*(Yw[i]-Yw[V2])-(Yw[Tp]-Yw L1*(Yn[i]T5[V2]);q.put({money,g*Wk-r*Ku-money*Z0*Xl-Xo*Zu,c,g,r,Xo});Vb q.n)++sizes[X1];}}Zb Uc<sizes[0];a++)Zb Hv<sizes[1];b++H9&x=X0[a];Z4&y=Xf[b]Xc u=x.edge,v=y.edge Zp(u==f&&v==t)||(mode==3&&u!=f&&v!=t))Zf Zw e=Zl[Wf Xc g=Zc(e&Xk-Zc(Bi&Xk,r=Zc(e Ji-Zc(Bi Ji Vl center=g*Wk-r*Ku+Jo;Za noise=jitter(scatter,seed,Ke Vl Qy-1.e-12;Ya<x.n;i++H9&l=x.a[i]Zp clean&&l.Wi+y.a[0].Wi<cutoff)Xh Y1<y.n;j++H9&z=y.a[j]Zp clean&&l.Wi+z.Wi<cutoff)Xh V6 m;V2=l.cut;Vz=z.cut-1;Jf=Ko+1;m.j=Vu;Jc=g+l.Ha+z.Ha;Je=r+l.risk+z.risk;Kn=l.Y9+z.Y9;Zc Xo=l.Xo+z.Xo;Za d=Ud,1,Z0)-Zu*Xo;if(d+Jo<=0 Uz X8=d+Jo+noise;if(X8>ans.Wi)ans={m,h,Xo,d,X8},Qy-1.e-12;}}}Zd ans.mid!=0;}Yd apply(K1,Zh Pick&ans H9&m=ans.m;Zc h=ans.mid;Z4 b=Lw Zp Jf<h)rotate(b+V2,b+Jf,b+h)Zp m.j>h)rotate(b+h,b+m.j,b+Tp);T8 s.W7;w.Te(s,m,ans.Xo);}Yt drive(K1,RNG&r,Za Uw,Un Yb h=1+U1(Hl)Zp Wv&&U1(8)<bias)h=Y3 Hl,Z5[T6]+1);Pick a;Zw seed=Kf Zp!choose(s,w,h,Lx,coins[seed&4095]/Uw,heat/Uw,seed,a))Yc apply(s,w,a)Zp!w.X8)Ym Yp}};Yd refreshValues(Yv){Zb Uc<N;++a){BESTV[a]=-1e9;Zb c:X5[a])BESTV[a]=Xi BESTV[a],sv(a,c)*Yi Ut(a,c)-Tc*T4[c]);}}Yd mirror(K1,Zw Zr){Bd=!Bd;Qh(O,L5);Qh(V5,K2);Qh(L6,L7);Kt(topo.Yk,topo.Wz);Vi Yb l=lo[i];lo[i]=Hl-hi[i];hi[i]=Hl-l;data0[i]={Zc(O L1,Tw};Qh(res[i],T4 L1;xc[i]=0;Y1
<i;j++){Qh(SR[i*N+j],SR[j*N+i]);Qh(Lk[W6,Lk[j]L1;Qh(tax[W6,tax[j]L1;Qh(Xd[W6,Xd[j]L1;Qh(dead[W6,dead[j]L1;}}Zb t=0;t<Qk;t H8 a Yj;Uq(a,N,-1);Yf Yb Qu[t]Zp v>=0)a[v]=u;}Ye Y6.Yr[u][t]=a[u];}Y6.indexRows();Z4 flip=[&](Zo&x){Kt(x.p.Yk,x.p.Wz);x.U8(0,Hl);};Qh(Vx,Uj)Zp Wb.H5){Survival tmp{};tmp.H5=Wb.H5;Uq(tmp.Xz,N,-1)V4 a H8 b=Wb.Xz[a]Zp b>=0)tmp.Xz[b]=a,tmp.n[b]=Wb.n[a];}Wb=tmp;Vb K3.periods Yb Td Yj;Uq(Td,N,N)V4 a++){Td[K3.Q6[a]]=a;K3.Li[a]=Hl-K3.Li[a];}copy_n(Td,N,K3.Q6)V4 a++){K3.known[a][N/64]&=~(Qc(N%64))Y0 Hv<a;b++H9&x=K3.known[a][b/64];Z4&y=K3.known[b][a/64]Zp((x>>(b%64))^(y>>(a%64)))&1)x^=Qc(b%64),y^=Qc(a%64);}}}flip(s);flip(K8);w.Wp s);Wr)w.Yy[W3=w.Yy[k]+w.D[k];Ya<Hp;i++)Kt(net.p[i],net.p[i]+N)Xc lower Yj,upper Yj;Yf Yb a=Kd,b=Qi Y0 v:V5[u])a=Xi a,Vu+1)Y0 U4)b=Y3 b,Vu-1);lower[u]=a;upper[u]=b;}Vg local=.47,dis=.65,Y9=.72;Ye V3(Xd[Wf>-100. Yb i=Ko,j=Vu;Z4 penalty=Xw a,Zc k,Zc d Yb Qo=k-(d<k)Vl charge=Za((Yn[k]T5[d])*L5[a]-(Yw[k]-Yw[d])*O[a])*Xl;Zc Jm=Tn,Xi lower[a]-Qo,Qo-upper[a]));Zd Y9*Uf charge,-.4*Bn,2.*Bn)+dis*Bn*Y3 1.,.24*Jm);}Vl fee=Y3 penalty(u,j,i),penalty(v,Lu,j));Xd[Wf=sv(Ke*Yi-Tr(Ke-.075*Tq-local*(fee+Bn*.55*abs(i-j)/N);}Jj;Jy;}Ze Vy archEvery=32,archLen=5;Ze constexpr Za archStart=.29,archHeat=1.3;J9 arch(K1,RNG&r,Za Uw,Un Jb=U1(N)Zp Wv&&U1(3)Ln)u=T6 Xc v=Ly[U1(32)]Vm;if(U1(3)Ln&&nr[u]){v=u;u=Tu[U1(Y3 nr[v],5))]Wq b=Ko+1,c=Vu Zp b+2>c)Lq l=Y3 b,1+U1(archLen)),q=Y3 N-c,1+U1(archLen)H2 U1(2))l=Uj[u]Zp U1(2))q=Vx[v]Xc a=b-l,d=c+q;if(a<0||d>N)Lq lo0=Xi{b+1,Kd-4,V0-5}),hi0=Y3{c-1,Qi+6,Vq+5}H2 hi0<lo0)Yc ll L=Uo,R=Yn[d]T5[c],P=Uu,Q=Yw[d]-Yw[c]Xc V1[d-1],i=a?Z3[a-1]:N,j=d==N?N:Z3[d],f=Z3[b],t=Z3[c-1];Zw add=Zl[i][f]+Zl[t][j]+Zl[Wf;Zw sub=Zl[i][x]+Zl[u][f]+Zl[t][v]+Zl[y][j]Vl temp=archHeat/Uw;Za Zy=0;Pivot::Pick ans;Zb h=lo0;h<=hi0;h H8 k=Z3[h-1],z=Z3[h];Zw A=add+Zl[k][x]+Zl[y][z],B0=sub+Zl[k][z];V6 m;Tv=b;m.j=c;Vz=d-1;Jc=Zc(A&Xk-Zc(B0&Xk;Je=Zc(A Ji-Zc(B0 Ji;Kn=(Yn[h]T5[b])*P-(Yw[h]-Yw[b])*L+(Yw[c]-Yw[h])*R-(Yn[c]T5[h])*Q;Za K9=coins[Kf&4095]*temp;Za raw=Jc*Yi*Kj-Je*2.e-6-Kn*Z0*Xl+K9;if(raw+Zu*w.Vt(m)<=Zy)Zf V6 p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;Z4 no=[]Wn{Yc}Xc X0=w.Vj(s,p,w.Vt(p),no)Zp X0==w.X6 Xt Xf=w.Vj(s,p2,w.Vt(p2),no)Zp Xf==w.X6 Uz Xo=Ud,1,Z0)+K9-Zu*(X0+Xf)Zp Xo<=Zy||!Y4,p)||!Y4,p2))Zf Zy=Xo;ans={m,h,X0+Xf,Xo,Xo};Vb!ans.mid)Yc Pivot::apply(s,w,ans)Zp!w.X8)Ym Yp}Yq Drift{J4 lag[32]Yj;Zc at=Hn ema=-1;Za observe(Yv,Zc n,Za goal,Zc Ks,Za Ti,Za Q2 Yb different=0,index=at++%n;Vi Jb=Ug],v Lb;different+=lag[index][u]!=v;lag[index][u]=v;Vb at<=n)Zd 1.;Za ratio=(different+.05*N)/(Ks+.05*N)Vl ref=(N*(1.-exp(-Ti*8192*n*.46/N))+.05*N)/(goal+.05*N)Vl rel=Uf ratio/ref,.35,2.5)Zp ema<0)ema=rel;ema+=.17*(rel-ema);Zd pow(ema,Q2);}}drift;Yd anneal(Zk,X7,Lp,Za heat=Ui,Za mu0=Bc Y8 heat>.5&&N>=50)K7(Qm+s.G));Vg curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;V9 mode=1,Yz=4,bias=6;Vg factor=2.09,initprice=0.71,pEnd=0.747;scan=2;term=.6;Za qq=1./Ta;Jn=29000/(qq*100+.002);U5){xc[i]=0;Y1<N;++j)Lk[W6=Zc(Jn*(qq*sv(i,j)-Tr(i,j)));}Jn*=Xl;Vg live=0.874,kept=1.4,rho=.27,K5=.05;Za ema=-1;Zc hist Yj;Vi)hist[Ug]]Lb;V9 chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Za&d:Bm Qe u=(Zs(1048576)+.5)/1048576.;d=-log(-log(u));}weightR=.9;limitR=.5;pruneR=.7;Bn=Up;layers=7;recovery=2.18;nextK=30;stepK=5;Tf=.34;Vg grantW=0.76,gateW=1,radiusW=1.5;V9 freq=8;caution=.6;Bo=17;Vg lose=2.52;invK=stepK;if(invK&&N>=50)Us Vl Xp=0;Vg ramp=lose*1.875
,pivot=.018;V9 liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Ya<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP=5;conf=1.5;Q3=.06;rent=.05;Zh Yt adapt=N>=20,Xq=heat>0.5;if(Xq){Qk=Y6.slot=0;Uq(Vx,N,1);Uq(Uj,N,1);}Za Vd=0.001+38.0*Y3 0.01,Yi)Vl T0=adapt?Vd*(Xq?0.38:0.135):heat*estimateT0(Jv,1)Vl Tend=adapt?Vd*0.055:T0*1e-4;Za Uw=Ui/T0,adj=Bc;long Xz=Hn Xx=Zv,invDur=Ui/Xi 1e-9,Z1-Xx);Ym long Ux=0,X9=0;Zn U6;Zo peak;Za Kl=-Z8;Zc arcs=0 Zj Zh Z4&Qp:K2)arcs+=Zc(Qp Yl);Zh Zw Zr=N<50?0u:(4*arcs<N?6:13);V9 fq=15-mode;if(Zr)initQ(Zr);Yt H6=Hq&&La<=B;if(H6){Uq(U6.V7,N,4);U6.Wp s);U6.Uk=Hi Ye if(Kd||Qi!=Hl)U6.Uk=Zq}Za control=Ui;Zc Wl=0;Vg extra=(Hq)?initialExtraPrice(s):Bc;Za Zu=Bc,Z0=Ui;Z4 Tj=[&](){H6=false Zp!Kc)Zd;Z4 p=Q0(Z3)Zp X3(p)&&Uv<=B)s.Wp p);Y2 s=K8;Kc=0;Ym}Vl nextMerge=.625;Za reflect=.45;Zo pop[4]Xc Uy=0,Kv=0,rounds=Hn Jq=.19;Z4 charge=[&](Zh Zo&x Qe f=x.F()-Za(x.Y9)*Xl*(Z0-1)Zp!U6.Uk)Wr)f-=Zu*U6.V7[x.Jw]*U6.Xa(x.Jw,k);Zd f;};Z4 loadBranch=[&](){s=pop[Kv];U6.Wp s);Vi){U6.Yy[Lu]=U6.Yy[i]+U6.D[i];hist[Ug]]Lb;}Kc=U6.Yy[N];Kl=-1e20;refreshBad(s);Jl(Jv);};constexpr Za sens=.92,goalTune=1.1,startLag=.28;Vy tau=15;Ze Pivot dual;RNG pivotRng(Va.s^0xabb195c18ULL)Zj;;X9++Y8(X9&255)Ln Qe t=Zv;tick=1+Bo+Zc(X9>>10)L4*invDur;Xp=Vs;if(H6&&Vs>=Jq&&!(X9&8191)Y8!Uy){Uy=N>200?3:2;Uq(pop,Uy,s)Ho{pop[Kv]=s Zp++Kv==Uy||Vs>=.76 Yb Zy=0,worst=Hn Jr[4]Y0 j=0;j<Uy;j++){Jr[j]=charge(pop[j]H2 Jr[j]>Jr[Zy])Zy=j;if(Jr[j]<Jr[worst])worst=j;Vb Vs>=.76){Kv=Zy;Jq=2. Ho{if(++rounds%3==0&&Jr[Zy]>Jr[worst]+2/Uw)pop[worst]=pop[Zy];Kv=0;}}loadBranch(H2 Vs>=.76)Uy=0;}Jq=Xi Jq,Vs)+.010;Vb H6&&Vs>=reflect&&Vs<.956&&!(X9&16383)){reflect+=.25;mirror(s,U6,Zr)Y0 j=0;j<Uy;j++){Kt(pop[j].p.Yk,pop[j].p.Wz);pop[j].U8(0,Hl);}Kl=-1e20;Z4 invert=[](Z4 Qp Yb Q6 Yj;Uq(Q6,N,-1);Vi)if(Qp[i]>=0)Q6[Qp[i]]=i;copy_n(Q6,N,Qp);};invert(hist);Yh<Y3 tau,drift.at);k++)invert(drift.lag[k]);Vb H6&&Vs>=archStart&&!(X9&(archEvery-1)))Y1<Xi 1,256/archEvery);j++)Ux+=arch(s,U6,Va,Uw,Lx)Zp H6&&dual.mode&&Vs>=dual.Xx&&Vs<.982&&!(X9&(dual.every-1))&&dual.drive(s,U6,pivotRng,Uw,Lx))++Ux;if(Hq&&Vs>=.08+Wb.H5*.15)Wb.Te(s)Zp Hq&&!(X9&16383))K3.observe(s,Vs)Zp Hq Y8!Hp&&Vs>=net.Yr){K7(Yi);Jj;}net.save(s,Vs);Vb Hq&&Vs>=nextMerge&&Vs<.975&&!U3){nextMerge+=.085;Zo b=K8;Za f=U9;net.solve(b,Z1,Tn,Hp-960)H2 U9>f+Wg&&U9-s.F()+Zu*Kc>(Z0-1)*(K8.Y9-La)*Xl){s=K8;if(H6){Kc=0;U6.Wp s);}}Vb N>=20&&(X9&16383)Ln Y8!X9||(X9&Vc==0)Jy;Vb Zr Y8(X9&8191)Ln)Jl(Jv)Zp Xq&&(X9&4095)Ln Qe f=s.F(H2 f>Kl){peak=s;Kl=f;Vb(X9&Vc==0){Y6.save(peak);Kl=-Z8;}Vb(X9&511)Ln Jb=Jd X9>>8)%N);rerank(s,u);rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,Zr);fillQ((u+1)%N,Zr);Vb Xq)Z0=Ui+initprice*extra*Xi Bc,Ui-Vs/pEnd);Vh mu0>Bc)Z0=Ui+mu0*Xi Bc,Ui-1.2*Vs);Vb H6 Qe u=Vs/stopsoft;if(u>=Ui)Tj();Y2{if(X9&&!Kc)++Wl;if(X9&&(X9&8191)Ln){control=Uf control*exp(.10*(CH*.18-Wl/32.0)),.04,4.0);Wl=0 Zp!U6.Uk&&(X9 Vm)Ln)U6.adjust(s);}Zu=Vd*.075*.25*control*pow(2.0/.075,u*u);}Vb adapt&&X9&&(X9&8191)Ln Qe rate=(Ux-Xz)/8192.0;Za decay=Zr&&Xq?fade:0.01;Za Ti=factor*(Zr?1.2:Ui)*(Xq?0.019:0.003)*pow(decay,Vs*(1+curve*(1-Vs))*cooldown)Xc changes=0;Vi Yb&h=hist[Ug]],v Lb;changes+=h!=v;h=v;}Za goal=N*(1-exp(-kept*Ti*8192/N))Vl ratio=changes/(goal+.02)Zp Hq){ratio*=K3.response;if(Vs>=startLag)ratio*=goalTune*drift.observe(s,tau,goal,changes,Ti,sens);Vb ema<0)ema=ratio;ema+=(ratio-ema)*rho;Za step=Uf-K5*log(.025+live*ema+(1-live)*rate/(Ti+1e-6
)),-.06,.06);adj=Uf adj+step,-1.8,Ui);Xz=Ux;}Uw=Ui/(T0*pow(Tend/T0,Vs)*exp(adj));}Ll=recovery/Uw;V6 m;Za Wj=-1;if(Zr&&X9%GRate==0 Y8!heatBath(Jv,m,Uw,Z0,H6?Zu:0,Wj))Zf}Vh Zr&&(Va.s>>60)<(Zw)mode Y8!((Va.s&7)?braid(Jv,m,Yz,bias):four(Jv,m,Yz,bias)))Zf}Vh Zr&&Jd Va.s>>60))<mode+fq Y8 Wn(Va.s>>48&15)<chance Y8!fan(Jv,m,Uw,Lx*Y3 10,Kc),Wj))Zf}Vh!quick(Jv,m))Zf}Vh!propose(Jv,m,Zr)Uz d=Ud,1,Z0)Zp H6 Yb Td=U6.Vt(m)Vl Jo=H1;Z4 rescue=[&](Za bump Y8 Xv||Xp<pivot)Zd;Za grant=Jo*(lose+Xp*Xp*ramp)Zp Xp>=Tf+.01&&d+grant<=bump&&Jd Va.s>>34)&15)<freq Y8 d+grant+radiusW*Bn<=bump)Zd;Z4 loss=[&]Y5{if(a<0||b>=N)Zd 0.;Zc V1[b]Le;Zd res[x]+T4[y]-(e&Xk*Kj*Yi+(e Ji*Ku;}Vl opt=Xi{loss(V2-1,Jf),loss(Vz,V2),loss(Jf-1,Tp)});grant=gateW*grant+grantW*opt;Vb d+grant>bump&&Y4,m)){W8=Xp>=Tf?layers:0;if(Lm(s,U6,m,d+Jo,Lx,W8)){++Ux Zp!Kc)Ym}}}Zp d+Jo+Zu*Td<=0){rescue(0);Zf}Z4 Wa=Xw x){Zd d+Jo<=Zu*x;}Xc Xo=U6.Vj(s,m,Td,Wa)Zp Xo==Zn::X6||Wa(Xo)Y8!Xv&&Xp>=pivot Yb z0=Z3[V2],z1=Z3[Jf]Xc pay=U6.Uk?0:U6.Xd[V2]*U6.Xa(z0,V2+Tp-Jf)+U6.Xd[Jf]*U6.Xa(z1,V2);rescue(Zu*(pay-Td));}Zf Vb!(Xv==2?fourPrec(W4:Xv?K6(W4:Y4,m))Y8!Xv&&Zc(Va.s>>50&15)<liftR&&lift(s,m,U6,Jo,Lx,Va)){Ux++Zp!Kc)Ym}Zf Vb!Xv)turn(s,U6,m,Xo);Y2{Vn;U6.Te(s,m,Xo);}}Y2{if(d<0&&d+(H1)<=0 Tt!Q4(W4)Zf Vn;}Ux++Zp!Kc&&(d>0||H6||Z0!=Ui)&&La<=B)Ym}Tj();Ym Wv=0;}Ze uint16_t J5 Yj Yj;Vf Vk=0;Yd buildNetEdges(Y8!Hp){Vk=0;Zd;}U5)memset(J5[i],0,sizeof(uint16_t)*N)Y0 r=0;r<Hp;++r){Zh X4*Qp=net.p[r];Yh+1<Hr)J5[Qp[k]][Qp[W3]++;}Vk=Hp;}Lo J6 Y5{if(a<0||b<0||a>=N||b>=N||!Vk)Zd Bc;Zd Y3 Ui,Za(J5[a][b])/Vk);}Yq Band{using U64=Zt;Yq Km{U64 a,b;Km operator&(Km x)Kb{a&x.a,b&x.b};}Km operator|(Km x)Kb{a|x.a,b|x.b};}Ys mark(Zc k){(k<64?a:b)|=Qc(k&63);}Ys del(Zc k){(k<64?a:b)&=~(Qc(k&63))Wq Wx()Kb a?Xm(a):64+Xm(b)Wq pop(Y8 a Yb i=Xm(a);a&=a-1;Zd i Wq i=Xm(b)+64;b&=b-1;Zd i;}Yt has(Zc k)Kb((k<64?a:b)>>(k&63))&1 Wq Yu()Kb __builtin_popcountll(a)+__builtin_popcountll(b);}operator Yt()Kb a||b;}};Ze Km Yy(Zc i){Zd{i<64?(Qc i)-1:Hj,i<=64?0ULL:(Qc(i-64))-1};}Ze Vy M=128,H=1<<16,W=1024,K=24;Yq Job{Zc at,to,early,late,Q5,Xz,Wt,Z1;ll o,p;Km V5,pref;};Yq Line{Km rem,due;Zc tm,Xz;Zw hash;Za Xn;};Yq Ed{Za raw,f;Zw code;Zc src;J4 J7;};Yq Back{J4 father,J7;}Xc Yz=244,degree=15,Jp=112,cap=6;Za W9=1.;Za fee=0.188,noise=.044,alpha0=.24,disp=.12;Zc cutbin[W*(K+8)]Vl margin=.11,bins=126;Za noise0[4096]Vl wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Yj={}Xc tries=5,land=2;Za breadth=1.04,capRange=.6,wide=1.4;Hu>select(Yv,X7 Yb n=Y3{N,126,Jp/2+Zs(Jp)}H2 Qf>=chance Yb Xx=Zs(N-n+1)Zp Zs(5)Ln)Xx=Zs(2)?0:N-n;Uq(brk,N,1);Zd{Xx,Xx+n}Wq Yu=Y3 land,(n+10)/11)Vl Hc=Up,cash Yj,Kk Yj;Zc Kw Yj,center[2]Xc X0=N,Xf Qw i=1;i<N;i H8 a=Ug-1],b=Ug]Vl ev=sv(Ql*Yi-Tr(Ql;cash[i]=(ev-grip*(res[a]+T4[b]))/Hc+mix*(Vk?J6(Ql:Wb.strength(Ql);Kw[i-1]=i;}cash[0]=.5;Za g=1.e6;Zc Wx=Zs(N),Xu=Zs(N)Y0 r=0;r<tries;r H8 i=1+Zs(Hl),a=Ug-1]Xc num=Y3 J2[a],14)Zp!num Xt u=X5[a][Zs(num)]Xc j=Ko Zp!j||abs(j-i)<n/6||abs(j-i)>capRange*N Uz b=cash[i]+cash[j]+(res[a]+T4[u]-sv(a,u)*Yi+Tr(a,u))/Hc;if(b<g)Wx=i,Xu=j,g=b;}center[0]=Wx;center[1]=Xu;Za fuzz=wobble*(.5+Qf)Vl w=wide*Y3 N,Xi n,Zc(n*(1+Qf))))Y0 i=1;i<N;++i Yb d=N;Y1<Yu;j++)d=Y3 d,abs(i-center[j]))Vl z=(d*Yu-.42*n)/w;Za near=z;Kk[i]=near+breadth*cash[i]-fuzz*Bm[Vv Vm];brk[i-1]=0;}J3(Kw,Kw+n-1,Kw+Hl,[&]Y5{Zd Kk[a]<Kk[b];});Yh<n-1;k H8 i=Kw[k];X0=Y3 i,X0);Xf=Xi i,Xf);brk[i-1]=1;}X0=Tn,X0-1);Xf=Y3 N,Xf+1)Zp X0<n/6)X0=0;if(N-Xf<n/6)Xf=N;Zd{X0,Xf}Wq Hd=0,tab[H]={
},loc[H],own Yj,Q8[M],Ul;Zw Wi[M]Vl Xn[M][M],share[M],Q3[M],Wk,Hc;ll po[M],pp[M]Xc pi[M];Job J7[M];Ed pool[W*(K+8)];Line Xy[W],after[W];Back route[M][W];Band(){RNG gen(212733)Zj Z4&x:Wi)x=gen.Yr();}Za w Y5 Zh{Zi e=Zl[a][b];Zd(e&Xk*Wk-(e Ji*Ku;}Ys prepare(Yv,X7,Zc l,Zc r,Yt T3){Hc=Up;Wk=Yi*Kj;Zc m=0;Uq(own,N,-1)Y0 i=l;i<r;Yb j=Lu;Y7 j<r&&!brk[j-1])++j;Job&z=J7[m++];z.at=i;z.to=j;i=j;}Ul=m;if(T3)Kt(J7,J7+m);po[0]=pp[0]=pi[0]=0;Ya<m;i++H9&z=J7[i]Xc a=z.at,b=z.to;Zc low=0,Kl=N;Wo Jb=X2;own[u]=i;low=Xi low,Kd-k+a);Kl=Y3 Kl,Qi-k+a);}z.Wt=b-a;z.early=T3?r-Kl-z.Wt:low-l;z.late=T3?r-low-z.Wt:Kl-l;z.o=Uo;z.p=Uu Zp T3)Qh(z.o,z.p);z.Q5=Z3[T3?b-1:a];z.Xz=Z3[T3?a:b-1];po[Lu]=po[i]+z.o;pp[Lu]=pp[i]+z.p;pi[Lu]=pi[i]+z.Wt;Q8[i]=i;}sort(Q8,Q8+m,L2){Zd J7[i].late<J7[j].late;});Ya<m;i++)J7[Q8[i]].Z1=i;Zc Vt=l?Z3[l-1]:N,Yr=r<N?Z3[r]:N;J7[m].Xz=T3?Yr:Vt;J7[m].Q5=T3?Vt:Yr;Z4 arc=[&]Y5{Zd T3?w(b,a):w(Ql;}Y0 Uc<=m;a++Jb=J7[a].Xz,b=a==m?0:a+1,v=J7[b].Q5;Za z=arc(Ke;Q3[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(T3?T4[u]-res[v]:res[u]-T4[v]))+alpha0*(T3?T4[u]:res[u]));}Ya<=m;i++){Job&d=J7[i];d.pref={};d.V5={}Zp i<m)V8=d.at;k<d.to;k++H7=X2 Y0 a:(T3?K2[v]:V5[v])Ls own[a]>=0&&own[a]!=i)d.V5.mark(own[a]);}Za Qg[K]Xc nn=0,ind[K]Xc k=i==m?0:Lu;Y1<=m;j++Qe Vj=arc(d.Xz,J7[j].Q5)-Q3[j]+share[j?j-1:m]-share[i];Xn[W6=Vj/Hc;if(Vk&&j!=m&&j!=i&&j!=k Qe ns=T3?J6(J7[j].Q5,d.Xz):J6(d.Xz,J7[j].Q5)Zp ns>0.01)Vj+=0.12*Hc*ns;Vb j==m||j==i||j==k Uz z=Vj-disp*Hc*(.014*abs(pi[k]-pi[j])+.2*Y3 4,Xi{0,J7[j].early-pi[k],pi[k]-J7[j].late}))H2 nn==degree&&Qg[nn-1]>=z Xt t=Y3 nn,degree-1);Y7 t&&Qg[t-1]<z)Qg[t]=Qg[t-1],ind[t]=ind[t-1],--t;Qg[t]=z;ind[t]=j;nn=Y3 nn+1,degree);}Y1<nn;j++)d.pref.mark(ind[j]);}}Ys scan(Zk,X7,Zc l,Zc r,Yt T3,Za Th){prepare(Jv,l,r,T3)Xc m=Ul;Line*x=Xy,*y=after;x[0]={Yy(m),Yy(m),0,m,0,0}Xc n=1,Zy=-1,ix=Hn Kl=1.e-12,low=-1.;Zc owner=0,id0=-1;Za ev=fee*Hc*(.4+1.2*Qf),eta=noise*Hc*1.7*Qf Vl inv=W9*Xl/Hc;ev/=Hc;eta/=Hc;Ya<4096;i++)noise0[i]=eta*Bm[Vv Vm];Yh<m&&n;k++Y8!(k&3)&&Zv>Th)Xh Zc num=0;Hd++Xc counts[256]={}Vl floor=low-margin;Km suffix={~Yy(k+1).a&Yy(m).a,~Yy(k+1).b&Yy(m).b}Y0 j=0;j<n;j++H9&t=x[j];Km a=t.rem;Zc w=Q8[t.due.Wx()],expires=J7[w].late,at=t.tm;if(expires<at Xt v=t.Xz;Km heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Xc gaps=heads.Yu();Km Kx=(heads|J7[v].pref)&a;Zc Bi=heads.Wx(H2 Bi+1<m&&a.has(Bi+1))Kx.mark(Bi+1)Zp expires==at)Kx={},Kx.mark(w);Y7 Kx Yb i=Kx.pop();Z4&z=J7[i]Zp z.early>at||z.late<at||(i!=w&&expires<at+z.Wt)||(z.V5&a)Xt g=gaps+Zc(i&&a.has(i-1))+Zc(a.has(Lu))-1;if(g>cap)Zf ll C=0;if(i!=Bi){Km b=a&Yy(i);Y7 b Jb=b.Wx()Xc e;if(u<64){U64 Qz=(~b.a)&(Hj<<u)Zp Qz){e=Xm(Qz);b.a&=(Hj<<e)Ho{e=64;b.a=0;}}Y2{U64 Qz=(~b.b)&(Hj<<(u-64));e=64+Xm(Qz);b.b&=(Hj<<(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Za d=t.Xn+Xn[v][i]-C*inv;Km tail=a;tail.del(i)Zp tail.a==suffix.a&&tail.b==suffix.b Qe Y9=d+Xn[i][W3 Zp Y9>Kl)Kl=Y9,Zy=k,owner=j,id0=i;}Zw h=t.hash^Wi[i]Xc b=(h+Wi[i]*13585u)H3;Za fit=d-ev*g+noise0[Vv&4095]Zp fit<floor&&n>Yz/2&&h!=0 Xt e;if(tab[b]==Hd&&pool[loc[b]].code==h&&pool[loc[b]].J7==i){e=loc[b]Zp d<=pool[e].raw)Zf counts[cutbin[e]]--Ho tab[b]=Hd,loc[b]=e=num++Xc bin=84+Zc(Uf(fit-low)*bins,-84.,171.));counts[bin]++;cutbin[e]=bin;pool[e]={d,fit,h,j,(J4)i};}}Zc cap=Yz,He=255;Y7 He>0&&cap>counts[He])cap-=counts[He--]Zp num>=Yz)low+=(He-84)/bins;Y2 low=Xi-2.5,low-.2);n Qw Uc<num&&n<Yz;a H8 b=cutbin[a]Zp b<He||(b==He&&--cap<0)Xt j=n++;Z4&c=pool[a]Xc
i=c.J7;Z4&z=J7[i];Z4&t=y[j];t=x[c.src];route[k][j]={(J4)c.src,(J4)i};t.Xn=c.raw;t.rem.del(i);t.due.del(z.Z1);t.tm+=z.Wt;t.Xz=i;t.hash=c.code;}Qh(x,y);Vb Zy>=0 Yb ids[M];ids[Zy]=id0;ix=owner;V8=Zy-1;k>=0;k--H9 z=route[k][ix];ids[k]=z.J7;ix=z.father;}Z4 p=Z3;Zc a=T3?r-pi[Zy+1]:l;Yh<=Zy;k++H9&z=J7[ids[T3?Zy-k:k]]Y0 j=z.at;j<z.to;j++)p[a++]=Z3[j];Vb!X3(p))Zd;if(Uv>B)W9=Y3 32.,W9*1.35);Y2{W9=Xi 1.,W9*.91)Zp scoreF(p)>s.F()+1.e-12)s.Wp p),Ym}}}Ys apply(Zk,X7,Za Th){Y7 Zv<Th H9[l,r]=select(Jv)Xc a=r-l;scan(Jv,l,l+a,Zs(2),Th);}}};Yd polish(Zk,Lp){Z7>firstSucc(N),lastPred(N);Yt Hf=Hi Y7 Hf&&Zv<Z1){Hf=Zq Zb Uc<N&&Zv<Z1;a++)Zb Wt=1;Wt<=4;Wt++)Zb dir=0;dir<2;dir++)Zb d=1;d<N;d++){V6 m;Xv=0;if(dir==0){Tv=a+Wt;Vz=Jf+d-1 Ho{Jf=a;Vz=a+Wt-1;V2=a-d;Vb V2<0||Vz>=N||Jf>Vz)Xh Ws Zp Ud,1)>Wg&&Q4(W4){Vn;Hf=Hi}Vb Zv>=Z1)Xh U5 Yb fs=N,lp=-1;Zb v:K2[Ug]])fs=Y3 fs,Vu)Y0 u:V5[Ug]])lp=Xi lp,Ko);firstSucc[i]=fs;lastPred[i]=lp;}Zb Uc+2<N&&Zv<Z1;++a Yb x=Z3[a],cMax=Y3{Hl,hi[x],firstSucc[a]-1})Y0 c=a+2;c<=cMax;++c Yb y=Z3[c]Zp lo[y]>a||lastPred[c]>=a)Zf V6 m{};Xv=1;Tv=-1;Vz=c;deltaSwap(W4 Zp Ud,1)>Wg&&Tb(W4){Vn;Hf=Hi Xh}}}}Ym}Yd Qj(Zo&Qa,Qs&Wh){Zo Qb;Qb.Wp Wh);Yt improves=Qa.Y9>B?Qb.Y9<Qa.Y9:Qb.Y9<=B&&Qb.F()>Qa.F()+Wg;if(improves&&X3(Wh)){Qa=Lt(Qb);Yx(Qa);}}Yd mergeChains(Zk,X7,Zc X0,Zc Xf,Za Hg){Yq Chain{Z7>jobs,required;Zg<ll>Wc{0};}Um[2];Z7>color(N,-1),Qg(N,0)Xc X1=0;V9 run=1+Zs(6)Y0 k=X0;k<Xf;Yb Th=Y3 Xf,k+1+Zs(run))Zj;k<Th;++k H7=X2;Chain&c=Um[X1];color[v]=X1;c Qd.K0;Qg[v]=Zc(c Qd Yl);c.Wc.Zm c.Wc.Hk+Jg);}X1^=1;Vb Ty.Xr)Zd;Zb d=0;d<2;++d)Zb v:Um[d]Qd Yb need Qw u:V5[v]Ls color[u]==1-d)need=Xi need,Qg[u]);Um[d].required.Zm need);}V9 n0=Um[0]Qd Yl,n1=Ty Yl,Tk=2*(n1+1);Vg Xj=-1e100;Zg<Za>dp((n0+1)*Tk,Xj);Zg<Zw char>Qr(dp Yl,0);V9 Vt=Ua(X0-1),after=Ua(Xf);Vg gainWeight=Qm+s.G);Z4 arc=Xw u,W5 gainWeight*sv(Ke Ut(Ke;};dp[0]=dp[1]=0;Ya<=n0;++i)Y1<=n1;++j Yb Wd=i*Tk+2*j,k=X0+i+j;if(dp[Wd]==Xj&&dp[Wd+1]==Xj Xt prev0=i?Um[0]Qd[i-1]:Vt,prev1=j?Ty[j-1]:Vt;ll ctx=L0+Yn[X0]+Um[0].Wc[i]+Um[1].Wc[j]Y0 d=0;d<2;++d Yb h=d?j:i,other=d?i:j;Zh Chain&c=Um[d]Zp h==Zc(c Qd Yl)||c.required[h]>other Xt v=c Qd[h]Zp k<V0||k>Vq Uz f0=dp[Wd]+arc(prev0,v),f1=dp[Wd+1]+arc(prev1,v)Xc dest=d?Wd+3:Wd+Tk;dp[Lr=Xi f0,f1)-Hg*Za(ctx*Ub)/B;Qr[Lr=f1>f0;}}Zc i=n0,j=n1,off=i*Tk+2*j;Zc d=dp[off+1]+arc(Ty.Hk,after)>dp[off]+arc(Um[0]Qd.Hk,after);Z7>p=Z3;V8=Xf-1;k>=X0;--k Yb Q6=Qr[i*Tk+2*j+d];Jw=d?Ty[--j]:Um[0]Qd[--i];d=Q6;}Qj(s,p);}Yd Hh(Zk,X7,Zc Yz,Zc maxRun,Za Hg,Lp){Yq Unit{Zc begin,end,earliest,latest;ll Wc,Z0;};Zg<Unit>Ul;Z7>owner(N)V4 Yb b=Y3 N,a+1+Zs(maxRun));Unit u{a,b,0,N,Uo,Uu}Y0 h=a;h<b;++h H7=Z3[h];owner[v]=Ul Yl;u.earliest=Xi u.earliest,V0-(h-a));u.latest=Y3 u.latest,Vq-(h-a));}Ul.Zm u);a=b;}V9 n=Ul Yl;Yz=Y3 Yz,n);V9 masks=1<<(Yz-1),Jp=2*Yz,Ww=masks*Jp;Vg Xj=-1e100;Z7>needed(n*Yz,0)Y0 Xy=0;Xy<n;++Xy)Zb t=0;t<Yz&&Xy+t<n;++t){Zh Unit&u=Ul[Xy+t]Y0 h=u.begin;h<u.end;++h)Zb p:V5[Z3[h]]Yb idx=owner[p]Zp idx>=Xy&&idx!=Xy+t)needed[Xy*Yz+t]|=1<<(idx-Xy);}}Vg Wk=Qm+s.G);Zg<Za>link(n*(4*Yz+1))Y0 Uc<n;++a)Zb b=Tn,a-2*Yz);b<Y3 n,a+2*Yz+1);++b Yb x=Z3[Ul[a].end-1],y=Z3[Ul[b].begin];link[a*(4*Yz+1)+2*Yz+b-a]=Wk*sv(x,y)Ut(x,y);}Zg<Za>dp(Ww,Xj),Yr(Ww);Zg<Zw J4>back((n+1)*Ww);Z7>Yu(masks),advance(1<<Yz)Y0 m=1;m<masks;++m)Yu[m]=Yu[m>>1]+(m&1)Y0 m=1;m<(1<<Yz);++m)advance[m]=(m&1)?1+advance[m>>1]:0;dp[Yz-1]Qw Q9=0;Q9<n;++Q9 Y8(Q9&7)Ln&&Zv>=Z1)Zd;fill(Yr.Yk,Yr.Wz,Xj)Y0 m=0;m<masks;++m Yb Xy=Q9-Yu[m]Zp Xy<0||Xy>=n Xt Ja=m
<<1;if(n-Xy<Yz&&(Ja>>(n-Xy))Xt Qo=Ul[Xy].begin;ll ctx=L0+Yn[Qo]Y0 Qz=Ja;Qz;Qz&=Qz-1){Zh Z4&u=Ul[Xy+Ur(Qz)];Qo+=u.end-u.begin;ctx+=u.Wc Wq Js=((1<<Y3 Yz,n-Xy))-1)&~Ja Zj;Js;Js&=Js-1 Yb t=Ur(Js),b=Xy+t Zp(needed[Xy*Yz+t]&~Ja)||Qo<Ul[b].earliest||Qo>Ul[b].latest Xt combined=Ja|(1<<t),Q7=advance[combined],dest=(combined>>(Q7+1))*Jp+Yz+t-Q7;Za Zy=Xj;Zc Q3 Qw z=0;z<Jp;++z Qe Kk=dp[m*Jp+z]Zp Kk==Xj Xt a=Xy+z-Yz;if(a>=0)Kk+=link[a*(4*Yz+1)+2*Yz+b-a]Zp Kk>Zy){Zy=Kk;Q3=m*Jp+z;}Vb Zy==Xj)Zf Zy-=Hg*Za(ctx*Ul[b].Z0)/B;if(Zy>Yr[Lr){Yr[Lr=Zy;back[(Q9+1)*Ww+Lr=Q3;}}}dp.Qh(Yr)Wq z=max_element(dp.Yk,dp.Yk+Jp)-dp.Yk Zp dp[z]==Xj)Zd;Z7>p(N)Xc end=N;Zb Q9=n;Q9>0;--Q9 Yb Xy=Q9-Yu[z/Jp],idx=Xy+z%Jp-Yz;Zh Z4&u=Ul[idx];end-=u.end-u.begin;Bj(Lw+u.begin,Lw+u.end,p.Yk+end);z=back[Q9*Ww+z];}Qj(s,p);}Yd exactBudget(Zk Y8 N>18||La<=B)Zd;V9 Bq=1<<N;Zg<ll>ctx(Bq,L0),Zy(Bq,B+1);Zg<Zw char>Qr(Bq);Z7>need(N,0);W0)Zb p:V5[v])need[v]|=1<<p;Zy[0]Qw Vo=0;Vo<Bq;++Vo Y8 Vo)ctx[Vo]=ctx[Vo&(Vo-1)]+O[Ur(Vo)]Zp Zy[Vo]>B Xt Qo=__builtin_popcount(Vo)Y0 X0=(Bq-1)^Vo;X0;X0&=X0-1 H7=Ur(X0)Zp(need[v]&~Vo)||Qo<V0||Qo>Vq)Zf ll Y9=Zy[Vo]+ctx[Vo]*Ub+Jg*POUT[v]Xc dest=Vo|(1<<v)Zp Y9<Zy[Lr){Zy[Lr=Y9;Qr[Lr=v;}}Vb Zy.Hk<=B){Z7>p(N)Xc Vo=Bq-1;V8=Hl;k>=0;--k){Jw=Qr[Vo];Vo^=1<<Jw;}s.Wp p);Ym}}J9 smallSearch(Zk,Lp){Z7>Wh(N),need(N);W0)Qx)need[v]|=1<<u;Zw visits=0;Yt stopped=Zq Z4 dfs=[&](Z4&&self,Zc k,Zc Vo,ll ctx,ll Y9,Za g,Za e)->Ys{if((++visits&4095)Ln&&Zv>=Z1)stopped=Hi if(stopped||Y9>B)Zd;if(k==N Qe f=logq(g)-Za(Y9)/B-0.002*e;if(f>U9){s.Wp Wh);Ym}Zd;}W0 Ls!(Vo&(1<<v))&&Vq<k)Zd;W0 Y8(Vo&(1<<v))||(need[v]&~Vo)||V0>k Xt Xz=k?Wh[k-1]:-1;Wh[k]=v;self(self,k+1,Vo|(1<<v),ctx+Jg,Y9+Ub*ctx+POUT[v]*Jg,g+sv(Xz,v),e+rv(Xz,v));}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;}Yd exactWindowDP(Zk,Lp Y8 Zv>=Z1)Zd;Zg<Z7>>C(N+1);Zg<ll>forcedO(N+1,L0)Xc maxC=0;Yh<=Hr){W0 Y8 Vq<k)forcedO[k]+=Jg;Vh V0<k&&Vq>=k)C[k].K0;}maxC=Xi maxC,Wn C[k]Yl)Zp maxC>20)Zd;}Zg<Z7>>bitOf(N+1,Z7>(N,-1));Yh<=Hr)Zb Hv<Wn C[k]Yl;++b)Ht[C[k][b]]=b;Z4 solveLinear=[&](Za Wk,Za Z0)->Z7>{Yq St{Zi Vo;X4 Xz;Za Kk;Zc Qr;};Zg<Zg<pair<X4,X4>>>Hb(N+1);Zg<Zg<St>>lay(2);lay[0].Zm{0u,-1,Bc,-1});Vy HSIZE=1<<20,MAX_ST=24000;Zg<Zt>hkey(HSIZE,Hj);Z7>hval(HSIZE,-1),Tl;Tl.reserve(16384);Yh<Hr Y8(k&7)Ln&&Zv>=Z1)Zd{}Xc mustBitMask=0,Jt=-1;Z7>elig;W0)if(V0<=k&&Vq>=k){elig.K0 Zp Vq==k Y8 Ht[v]>=0)mustBitMask|=1<<Ht[v];Y2 Jt=v;}}Zc szK=Wn C[k]Yl,nextBit[22]Y0 Hv<szK;++b)nextBit[b]=bitOf[W3[C[k][b]];Yq EI{Zc v,ob,nb;Zi preq;};Zg<EI>einf;Zb v:elig){Yt blk=Zq Zi preq Qw u:V5[v]Y8 Qi<k Xt bu=Ht[u]Zp bu>=0)preq|=1u<<bu;Y2{blk=Hi Xh}Vb!blk)einf.Zm{v,Ht[v],bitOf[W3[v],preq});}Z4&curL=lay[k&1];Z4&Ju=lay[!(k&1)];Ju.clear()Y0 Qo:Tl){hkey[Qo]=Hj;hval[Qo]=-1;}Tl.clear()Y0 si=0;si<Wn curL Yl;++si){Zh St&st=curL[si];Zi missM=Kz mustBitMask&~st.Vo;Zc nMiss=__builtin_popcount(missM)+(Jt>=0?1:0)Zp nMiss>1)Zf ll ctx=forcedO[k];Zi mm=st.Vo,proj=0;Y7 mm Yb b=Ur(mm);mm&=mm-1;ctx+=O[C[k][b]]Xc nb=nextBit[b]Zp nb>=0)proj|=1u<<nb;}for(Zh Z4&ei:einf H7=ei.v;if(ei.ob>=0&&((st.Vo>>ei.ob)&1u)Tt nMiss==1 Y8 Jt>=0 Y8 v!=Jt)Zf}Vh ei.ob<0||!((missM>>ei.ob)&1u))Zf Vb(ei.preq&~st.Vo)!=0)Zf Zi nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Vl lk=st.Xz>=0?(Wk*sv(st.Xz,v)Ut(st.Xz,v)):Bc;Za nv=st.Kk+lk-Z0*Za(ctx*Ub+Jg*POUT[v])*Xl;Zt Wi=((Zt)nm<<10)|(Zt)(v+1)Xc h=Jd Wi*0x9e3779b97f4a7c15ULL)>>(64-20));Y7 hkey[h]!=Hj&&hkey[h]!=Wi)h=(h+1)&(HSIZE-1)Zp hkey[h]==Hj){hkey[h]=Wi;hval[h]=Wn Ju Yl;Tl.Zm h);Ju.Zm{nm,(X4)v,nv,si})Ho{Zc ix=
hval[h]Zp nv>Ju[ix].Kk){Ju[ix].Kk=nv;Ju[ix].Qr=si;}}}Vb Ju.Xr)Zd{}Zp Ju Yl>MAX_ST){J3(Ju.Yk,Ju.Yk+MAX_ST,Ju.Wz,[](Zh St&a,Zh St&b){Zd a.Kk>b.Kk;});Ju.U7(MAX_ST);}Hb[W3.reserve(Ju Yl)Zj Z4&v:Ju)Hb[W3.emplace_back(v.Xz,v.Qr);}Z4&fin=lay[N&1]Zp fin.Xr)Zd{}Xc bi Qw i=1;i<Wn fin Yl;++i)if(fin[i].Kk>fin[bi].Kk)bi=i;Z7>ord(N)Xc ci=bi;V8=N;k>=1;--k){ord[k-1]=Hb[k][ci].Wx;ci=Hb[k][ci].Xu;}Zd ord;}Vl Z0=Ui;Zb it=0;it<5&&Zv<Z1;++it Qe Wk=Qm+(U3?s.G:K8.G));Z4 p=solveLinear(Wk,Z0)Zp p.Xr)Xh ll c=Uv Vl prevBest=U9;Qj(s,p)Zp c>B)Z0=Y3 1e6,Z0*2.5+0.5);Vh Z0>Ui)Z0=Xi Ui,0.5*(Ui+Z0));Vh it>=1&&fabs(U9-prevBest)<Wg)Xh}}Zc main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Vg TL=atof(envs("ROUTE_TL","4.75"));RNG Va(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);readAll();N=Wn Xs;L0=Xs;B=Xs;Qv.U7(N);O.U7(N);L5.U7(N);POUT.U7(N);Bb=0;Vi){Qv[i]=readReal();O[i]=Xs;L5[i]=Xs;POUT[i]=Xs;Bb+=Qv[i];anchorCost+=L5[i]*L0+O[i]*POUT[i];}SR.assign(Zx)N*N,0)Kg<Zx)N*N;i++)SR[i]=Y3 readMilli(),100000u)Kg<Zx)N*N;i++)SR[i]|=Y3 readMilli(),1000u)<<17;Zc M=Wn Xs;K2.W1,{});V5.W1,{})Y0 e=0;e<M;e++Jb=Wn Xs-1,v=Wn Xs-1;K2[u].K0;V5[v].Zm u);}lo.U7(N);hi.U7(N);Vi){lo[i]=Wn Xs-1;hi[i]=Wn Xs-1;}U=Bb+100.0*(Hl);Xl=Ui/(Za)B;propagateWindows();Vi)data0[i]={Zc(O L1,Tw}Vl maxRowS Qw Uc<N;a++Qe m Qw Hv<N;b++)m=Xi m,sv(Ql);maxRowS+=m;}Ta=Xi Ui,Bb+0.7*maxRowS);toll=.15;slotPrices();K7(Ui/Ta);U0;Zg<pair<string,Z7>>>Q1;Z7>edf=Ky[](Zc,W5 Vr(v);}H2 edf.Xr||!X3(edf)){Vw none(N,0);edf.clear();edfFrom(none,0,&edf);}Q1.Zm{"edf",edf}H2 N>1)Q1.Zm{"sidney",Q0(sidneyOrder(Y3 TL*0.14,Zv+0.55)))}H2 N>1)Q1.Zm{"nn",Ky[](Zc Xz,W5 Xz<0?1e-9*Vr(v):wEdge(Xz,v);})})Vl Qq=0;if(N>1&&N<=600)Q1.Zm{"cc",Q0(cycleCoverPath(Qq))}H2 N>10)jointSeeds(Q1,Va,TL*0.13);Zo Jh;Yt have=Zq Za bestSeedF=-Z8;ll We=numeric_limits<ll>::Xi)Zj Z4&[name,p]:Q1 Y8!X3(p))Zf ll c=Uv Vl f=scoreF(p);Yt better=!have||(c<=B&&(We>B||f>bestSeedF))||(c>B&&We>B&&c<We)Zp better){Jh.Wp p);have=Hi bestSeedF=f;We=c;}Vb!have Y8!X3(edf))Zd 1;Jh.Wp edf);}Yx(Jh);Yt exact=N<=10&&smallSearch(Jh,TL*0.8)Zp N>=2&&!exact){exactBudget(Jh);exactWindowDP(Jh,Y3 TL*0.25,Zv+0.45)H2 Jh.Y9>B){Hh(Jh,Va,7,1,1e10,TL*0.2)Y0 Jk=0;Jk<8&&Jh.Y9>B&&Zv<TL*0.18;++Jk)mergeChains(Jh,Va,0,N,1e6)Y0 restart=0;Jh.Y9>B&&Zv<TL*0.96;++restart){Zo Tm=Jh;if(restart%3==1){Zh Z4&p=Q1[Zs(Q1 Yl)].Xu;if(X3(p))Tm.Wp p);}budgetPhase(Tm,Va,Y3 TL*0.96,Zv+TL*0.065)H2 Tm.Y9<Jh.Y9)Jh=Lt(Tm)Zp Jh.Y9>B)Hh(Jh,Va,7,1+Zs(5),1e10,TL*0.96);}}Yx(Jh);{Zc mobility=0;U5)mobility+=hi[i]-lo[i]Vl cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;anneal(Jh,Va,TL*(N<50?.962:cutoff),.7);Jh=U3?Jh:K8;if(N>=50&&!U3 Qe tm=Zv Zp Hp)net.solve(Jh,Y3 TL*.945,tm+TL*0.05));buildNetEdges()Vl preBF=U9;Ze Band w;w.apply(Jh,Va,TL*.98)Zp Hp&&U9>preBF+Wg&&Zv<TL*.990){Jh=K8;net.solve(Jh,Y3 TL*.992,Zv+TL*0.015),Tn,Hp-960));}}}Zo s=U3?Jh:K8;polish(s,TL*0.994)Zp!U3&&Zv<TL){s=K8;polish(s,TL);}}Qs&out=U3?Jh.p:K8.p;string buf;Wr){buf+=to_string(out[Bd?Hl-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;}
