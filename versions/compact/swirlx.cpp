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
#ifdef _WIN32
extern "C" __declspec(dllimport)int __stdcall GetProcessTimes(void*,void*,void*,void*,void*);static double processCPU(){uint64_t c=0,e=0,k=0,u=0;if(!GetProcessTimes((void*)(intptr_t)-1,&c,&e,&k,&u))return-1.0;return(double)(k+u)*1e-7;}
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
#define Yg s.pos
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
#define Yz min(
#define Y0 Zb k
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
#define Xi max(
#define Xj break;
#define Xk impossible
#define Xl 524287)
#define Xm __builtin_ctzll
#define Xn value
#define Xo frac
#define Xp diff
#define Xq fraction
#define Xr mainPass
#define Xs empty()
#define Xt readInt()
#define Xu )Zf Zc
#define Xv Z3[k]
#define Xw second
#define Xx m.type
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
#define Vc iters
#define Vd 131071)
#define Ve }if(
#define Vf scale
#define Vg Ze Za
#define Vh Ze Zc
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
#define Vx Ya<N;i++
#define Vy Yg[v]
#define Vz m.c
#define V0 Zg<char>
#define V1 coalFwd
#define V2 constexpr Zc
#define V3 m.a
#define V4 lo[v]
#define V5 x=Z3[a],y=Z3
#define V6 clamp(
#define V7 Z9 v++)if
#define V8 Move
#define V9 Zh Zc
#define Ua PIN[v]
#define Ub deltaF(s,m
#define Uc Zb b=0;b
#define Ud (IN[IP++]-'0')
#define Ue invT
#define Uf ;Zb
#define Ug s.at
#define Uh dGi;s.Ei+=m.dEi;s.syncGE(
#define Ui 1.0
#define Uj coalBwd
#define Uk carry
#define Ul units
#define Um chain
#define Un Za Z2,Za Zw
#define Uo Yn[b]-Yn[a]
#define Up .001+38*Yz.01,Yh)
#define Uq center
#define Ur __builtin_ctz
#define Us Z3[i
#define Ut prepareIncoming()
#define Uu -0.002*rv
#define Uv Yx[b]-Yx[a]
#define Uw fullCost(p)
#define Ux accepted
#define Uy )Zf Za
#define Uz makeCandidates()
#define U0 r.Zy
#define U1 IN[IP]==
#define U2 BEST.p.Xs
#define U3 Ya<N;++i
#define U4 resize
#define U5 BADN
#define U6 BEST_F
#define U7 freeAll
#define U8 multiplier
#define U9 reject
#define Wa memory0
#define Wb tokens
#define Wc offset
#define Wd fill_n
#define We bestSeedCost
#define Wf u][v]
#define Wg 1e-12
#define Wh order
#define Wi key
#define Wj slope
#define Wk feasibleSamples
#define Wl Z6 Yq
#define Wm (Zc)
#define Wn Y0=a;k<b;k++
#define Wo ;}Zc
#define Wp deltaBlock(s,m)
#define Wq len
#define Wr depth
#define Ws cells
#define Wt first
#define Wu init(
#define Wv >>32)
#define Ww Z9++v
#define Wx assign(N
#define Wy Zn::Xe
#define Wz win.X9
#define W0 k+1]
#define W1 a,b)
#define W2 s,m)
#define W3 Zc v){Zd
#define W4 i][j]
#define W5 Xb+=m.dC;s.Gi+=m.Uh)
#define W6 rebuild
#define W7 prevDepth
#define W8 costPrice
#define W9 incumbent
#define Qa candidate
#define Qb 1ULL<<
#define Qc .jobs
#define Qd ){Za
#define Qe Vb.uni()
#define Qf ;Yk<N;k++
#define Qg pred
#define Qh rank
#define Qi swap
#define Qj hi[u]
#define Qk considerRoute
#define Ql end()
#define Qm Y3.Yv
#define Qn Ui/Xi Ui,Qsum
#define Qo memcpy
#define Qp pos
#define Qq row
#define Qr coverBound
#define Qs parent
#define Qt Zh Z7>
#define Qu ;memmove(p
#define Qw v=Y3.Yt[u]
#define Qx m.b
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
#define Jg O[v]
#define Jh cur
#define Ji >>19)
#define Jj alternatives(s);Uz;initQ(Zs);Ut
#define Jk pass
#define Jl gap
#define Jm edgeScale
#define Jn coin
#define Jo extension
#define Jp span
#define Jq soft
#define Jr nextMerge
#define Js available
#define Jt mustFresh
#define Ju nxtL
#define Jv Z3.data()
#define Jw s,Vb,m
#define Jx refreshValues(s);refreshBad(s)
#define Jy v=0;Y4 Xf v=v*10
#define Jz x=Z3[p1],y=Z3[p2
#define J0 Yi Xh=m.j,d=Vz+1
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
#define Ke cutoff=Xi 0.,ans.Wi-noise)-Uq
#define Kf ;Zh Zi M=0x1FFFFu;Jd=Je n1&M)
#define Kg 56&15)<activeP&&na)u=active[(
#define Kh .001
#define Ki val
#define Kj Mask
#define Kk true;
#define Kl m.dC
#define Km Yg[u]
#define Kn y==x||y==x+1)Yc
#define Ko Y2{Zd(a<0||b<0)
#define Kp changed
#define Kq .000002
#define Kr ranking
#define Ks choices
#define Kt )Zq
#define Ku scheduleBy(
#define Kv (Zi)
#define Kw Zm v)
#define Kx .002*rv
#define Ky Zk,Zn&w
#define Kz ;Xa<N;a++
#define K0 flow
#define K1 remCount
#define K2 lambda
#define K3 precedenceSwap
#define K4 edgePrices
#define K5 BEST
#define K6 credit
#define K7 gain
#define K8 trace
#define K9 high
#define Ha unit
#define Hb generation
#define Hc minbin
#define Hd improved
#define He costWeight
#define Hf frontierSearch
#define Hg ~0ULL
#define Hh back()
#define Hi template<class
#define Hj net.n
#define Hk Xr&&Zs
#define Hl p[k]
#define Hm N;++k
#define Hn )Zf if(
#define Ho crossed[u]
#define Hp bitOf[k]
#define Hq pair<Zc,Zc
#define Hr temp+(b-a)
#define Hs Yb p1=V3,p2=Vz
#define Ht V8 m Zq!propose(Jw)Uy d=Ub
#define Hu Za)Gi*0.001;E=(Za)Ei*0.001
#define Hv ;Jf=Je n1 Vt+(n2 Vt+(n3 Vt
#define Hw Jf+=Je t Vt+(z Vt)-Je l Vt
#define Hx Uk>=0?Uk:coins[Va&4095]/Ue
#define Hy win
#define Hz ++Yb
#define H0 >>16
#define H1 N-1
#define H2 [i])
#define H3 Zc(PIN H2,X5(lo H2,X5(hi H2
#define H4 (branch?Xw:Z0)
#define H5 seen
#define H6 )if(
#define H7 0;Za
#define H8 ){Z4
#define H9 s.Xb
#define La ]Zq v<0)Yc
#define Lb Yw,RNG&r,V8&m
#define Lc ;Zi e=Zl[x][y]
#define Ld J8 Xh=Vz,lenA=b-a,lenB=c
#define Le j Hz w=Xi 0,Xi LOK[j]-sh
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
#define Lw Vo i,Zc j
#define Lx -Je o1 Vt+(o2 Vt+(o3 Vt
#define Ly Zq t>Z1)Xj Za Xo=(t-Xz)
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
#define Th factor
#define Ti closeWindows
#define Tj reflect
#define Tk stride
#define Tl touched
#define Tm attempt
#define Tn logq(G
#define To Vz+1
#define Tp tax[Wf
#define Tq Yg[BADA
#define Tr minv[j]
#define Ts invQ[v]
#define Tt V3=a;Qx
#define Tu Um[1]Qc
#define Tv V7(rem[v]
#define Tw Qx-V3,y=To-Qx,t Z5 Zq x
#define Tx w[Zx)a*n+nxt
#define Ty ;mx=Xi mx,w);sum+=w*Xd
#define Tz rev
#define T1 syncGE(
#define T2 -Yn
#define T3 i+1
#define T4 =0;Zb
#define T5 p+x,Y8*y)
Ys RNG{Zu s;explicit RNG(Zu x):s(x?x:88172645463325252ULL){}Zu Yt(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Za uni(){Zd(Yt()>>11)*(Ui/9007199254740992.0)Wo Zy(Zc n){Zd Wm(((Yt()Wv*(Zu)Kv n)Wv;}};Ze Zh char*envs(Zh char*k,Zh char*d){Zh char*v=getenv(k);Zd v?v:d;}Ze V0 IN;Ze Zz IP=0;Yd readAll(){IN.U4(1<<22);Zz Wq=0 Zj;;Y6 Wq==IN Yl)IN.U4(IN Yl*2);Zz r=fread(IN.data()+Wq,1,IN Yl-Wq,stdin)Zq r==0)Xj Wq+=r;}IN.U4(Wq);IN.Zm 0);}Yd skipWs(){Y4 IN[IP]&&(U1' '||U1'\n'||U1'\r'||U1'\t'||U1'\v'||U1'\f'))IP++;}Ze ll Xt{skipWs();ll Jy+Ud;Zd v;}Ze Zi readMilli(){skipWs();Zi Jy+Kv Ud;v*=1000;if(U1'.'){IP++;Zi Vf=100;Y4 Xf{v+=Vf*Kv Ud;Vf/=10;}}Zd v;}Vg readReal(){skipWs()Vl Jy+Ud Zq U1'.'){IP++Vl f=0.1;Y4 Xf{v+=Ud*f;f*=0.1;}}Zd v;}Vh N;Ze ll L0,B;Ze Zg<Za>Qv;Ze Zg<ll>O,PIN,POUT;Ze Zg<Zi>SR;Ze Zg<Z7>>succ,Qg;J7>lo,hi;Vg Qsum,U;Z6 Zi sr Ko?0u:SR[Zx)a*N+b];}Lm sv Ko?0.0:(Za)(SR[Zx)a*N+b]&0x1FFFFu)*0.001;}Lm rv Ko?0.0:(Za)(SR[Zx)a*N+b]Vt*0.001;}Lm logq(Za G){Zd U==0?0.0:log(Xi Qsum+G,Wg));}Vg Xy=Ui;Lm dlogqFast(Za G,Za invQG,Za dG Y6 U==0)Zd 0.0;if(invQG>Ui||Qsum+G+dG<Ui)Zd Tn+dG)-Tn)Vl x=dG*invQG;if(x>=0.05||x<=-0.05)Zd Tn+dG)-Tn);Zd x*(Ui-x*(0.5-x*(Ui/3.0-x*0.25)));}Lm fastAccept(Za z Qd zc=z>-20.0?z:-20.0;zc=zc<0.0?zc:0.0;int32_t Qy=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Qo(&r,&Qy,sizeof r)Vl v=z>-20.0?(Za)r:0.0;Zd z>=0.0?Ui:v;}Jb mirrored;Ze ll anchorCost;Ze ll fullCost(Qt&p){ll ctx=0,c=anchorCost;Zb a:p){c+=PIN[a]*ctx;ctx+=O[a];}Zd c;}Yd fullGEi(Qt&p,ll&Gi,ll&Ei){Gi=Ei=0;Yk+1<N;k++){Zi v=SR[Zx)Hl*N+p[W0];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Yd fullGE(Qt&p,Za&G,Za&E){ll Gi,Ei;fullGEi(p,Gi,Ei);G=(Hu;}Vg scoreF(Qt&p Qd G,E;fullGE(p,G,E);Zd Tn)-(Za)Uw/(Za)B-0.002*E;}Jb X4(Qt&p Y6(Zc)p Yl!=N)Yc Z7>Qp(N,-1)Qf Y6 Hl<0||Hl>=N||Qp[Hl]!=-1)Yc Qp[Hl]=k;}Ye{if(Qp[u]<Ka||Qp[u]>Qj)Yc Vk[u]H6 Qp[u]>=Qp[v])Yc}Yr}Ys Data{Zc o,p;X5 e,l;};Ze Data data0 Z5;J7>topo;Vh Lf=0;Ze Zg<Zu>L1,L2;Wl isAnc Y2{Zd(L1[Zx)a*Lf+(b>>6)]>>(b&63))&1ULL;}Wl hasInter Y2{Zh Zu*da=&L2[Zx)a*Lf],*ab=&L1[Zx)b*Lf]Uf w=0;w<Lf;++w)if(da[w]&ab[w])Yr Yc}Wl canBeAdj Y2{Zd a!=b&&!isAnc(W1&&Xi lo[a]+1,lo[b])<=Yz hi[a]+1,hi[b])&&!hasInter(W1;}Yd propagateWindows(){Z7>Lg(N,0);Ye Vk[u])Lg[v]++;topo.clear();Z7>st;Ye if(!Lg[u])st.Zm u);Y4!st.Xs Jc=st.Hh;st.pop_back();topo.Zm u);Vk[u]H6--Lg[v]Ll)st.Kw Wo W=(N+63)/64;Lf=W;Zg<Zu>desc(Zx)N*W,0),anc(Zx)N*W,0)Uf i=H1;i>=0;i--Jc=topo[i];Vk[u]){desc[Zx)u*W+v/64]|=Qb(v%64)Uf w=0;w<W;w++)desc[Zx)u*W+w]|=desc[Zx)v*W+w];}}Vx Yb v=topo[i];Vr){anc[Zx)v*W+u/64]|=Qb(u%64)Uf w=0;w<W;w++)anc[Zx)v*W+w]|=anc[Zx)u*W+w];}}L1=anc;L2=desc;Z4 members=[&](Zh Zg<Zu>&bs,Zc u){Z7>out;Zb w=0;w<W;w++){Zu x=bs[Zx)u*W+w];Y4 x Yb b=Xm(x);out.Zm w*64+b);x&=x-1;}}Zd out;}Uf round=0;round<4;round++){Yq Kp=Zp Zb i=H1;i>=0;i--Jc=topo[i];Z7>d=members(desc,u)Zq d.Xs)Zf Z7>hs;Zb v:d)hs.Zm Vu);sort(hs.Ym,hs.Ql)Xc Z0=Qj Zj Zz k=0;k<hs Yl;k++)Z0=Yz Z0,hs[k]-Wm(k+1)Kt Z0<Qj){Qj=Z0;Kp=Kk}}Vx Yb v=topo[i];Z7>a=members(anc,v)Zq a.Xs)Zf Z7>ls;Zb u:a)ls.Zm Ka);sort(ls.rbegin(),ls.rend())Xc Z0=V4 Zj Zz k=0;k<ls Yl;k++)Z0=Xi Z0,ls[k]+Wm(k+1)Kt Z0>V4){V4=Z0;Kp=Kk}Ve!Kp)Xj}}Jb edfFrom(Zh V0&L3,Zc Xz,Z7>*out=nullptr){Z7>Lg(N,0);Ye if(!L3[u])Vk[u])Lg[v]++;Zg<Z7>>bucket(N+1);priority_queue<Hq>,Zg<Hq>>,greater<Hq>>>ready;Z4 release=Vo v,Zc k Y6 V4<=k)ready.push({Vu,v});Y5 bucket[V4].Kw;};Ye if(!L3[u]&&Lg[u]Ll)release(u,Xz);Y0=Xz;k<N;k++){Zb v:bucket[k])ready.push({Vu,v});bucket[k].clear(Kt ready.Xs)Yc Z4[h,v]=ready.top();
ready.pop(Kt h<k)Yc if(out)out->Kw Uf w:succ[v]H6--Lg[w]Ll)release(w,k+1);}Yr}Hi Priority,class OnPick>J7>L4(Priority priority,OnPick onPick){Z7>incoming(N),due(N),Wh;V0 L3(N);Ww){incoming[v]=Qg[v]Yl;++due[Vu];}Yk<Hm Yb Yv=0,cut=k Zj;cut<N;++cut){Yv+=due[cut]Zq Yv>=cut-k+1)Xj}Zc Z0=-1,X1=k?Wh.Hh:-1;Za Xn=-Z8;Ww Y6 L3[v]||incoming[v]||V4>k||Vu>cut||Vu<k Uy x=priority(X1,v)Zq x>Xn){Z0=v;Xn=x;}Ve Z0<0)Zd{};Wh.Zm Z0);L3[Z0]=1;--due[hi[Z0]];Vk[Z0])--incoming[v];onPick(Z0);}Zd Wh;}J7>Ku Zh function<Za(Zc,Zc)>&priority){Zd L4(priority,[]Wm{});}J7>Qz(Qt&desired){Z7>Qh(N)Qf)Qh[desired[k]]=k;Zd Ku Vo,W3-(Za)Qh[v];});}Vg L5=Ui;Lm wEdge Y2{Zd sv(W1-0.002*L5*rv(W1;}Vg Vv(W3 Jg==0?1e18:(Za)Ua/(Za)Jg;}Ys Dinic{Ys E{Zc to;Za cap;Zc Tz;};Zg<Zg<E>>g;Z7>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Yu add(Zc a,Zc b,Za c){g[a].Zm{b,c,Wm g[b]Yl});g[b].Zm{a,0,Wm g[a]Yl-1});}Yq bfs(Zc s,Zc t){fill(lvl.Ym,lvl.Ql,-1);lvl[s]=0;Z7>q{s}Kd<q Yl;i++)for(Z4&e:g[q[i]]H6 e.cap>Wg&&lvl[e.to]<0){lvl[e.to]=lvl[q[i]]+1;q.Zm e.to);}Zd lvl[t]>=0;}Za dfs(Zc v,Zc t,Za f Y6 v==t)Zd f;Zb&i=it[v];i<Wm g[v]Yl;i++){E&e=g[v][i]Zq e.cap>Wg&&lvl[e.to]==lvl[v]+1 Qd d=dfs(e.to,t,Yz f,e.cap)Kt d>Wg){e.cap-=d;g[e.to][e.Tz].cap+=d;Zd d;}}}Zd 0;}Za K0(Zc s,Zc t Qd f=0;Y4 bfs(s,t)){fill(it.Ym,it.Ql,0);Y4 Za d=dfs(s,t,1e300))f+=d;}Zd f;}V0 sourceSide(Zc s){V0 H5(g Yl,0);Z7>q{s};H5[s]=1 Kd<q Yl;i++)for(Z4&e:g[q[i]]H6 e.cap>Wg&&!H5[e.to]){H5[e.to]=1;q.Zm e.to);}Zd H5;}};J7>smithWithin(Zh V0&inSet){Z7>X2(N,0);V7(inSet[v])Vr)if(inSet[u])X2[v]++;priority_queue<pair<Za,Zc>>pq;V7(inSet[v]&&!X2[v])pq.push({Vv(v),-v});Z7>out;Y4!pq.Xs Yb v=-pq.top().Xw;pq.pop();out.Kw Uf w:succ[v]H6 inSet[w]&&--X2[w]Ll)pq.push({Vv(w),-w});}Zd out;}J7>sidneyOrder(Ln){V0 rem(N,1)Xc K1=N;Z7>out;Y4 K1>0&&Zv<Z1){Z7>avail;Tv){Yq ok=Kk Vr)if(rem[u]){ok=Zp Xj}if(ok)avail.Kw Wo zero=-1;Zb v:avail)if(Jg==0){zero=v;Xj}if(zero>=0){out.Zm zero);rem[zero]=0;K1--;Zf}Zc bestV=avail[0]Uf v:avail)if(Vv(v)>Vv(bestV))bestV=v;V0 A(N,0);A[bestV]=1;Za K2=Vv(bestV),Vf=1;Tv)Vf+=Ua+K2*Jg Uf iter=0;iter<40;iter Hz s=N,t=N+1;Dinic d(N+2)Vl Qp=0;Tv Qd w=Ua-K2*Jg Zq w>0){d.add(s,v,w);Qp+=w;}Vj w<0)d.add(v,t,-w);Vr)if(rem[u])d.add(v,u,1e300);}Za f=d.K0(s,t)Zq Qp-f<=1e-9*Vf)Xj V0 X3=d.sourceSide(s),C(N,0)Vl sp=0,so=0;Zc cnt=0;Tv&&X3[v]){C[v]=1;sp+=Ua;so+=Jg;cnt++;Ve!cnt||so<=0)Xj Za nl=sp/so;if(nl<=K2*(1+Wg))Xj K2=nl;A=C;}Z7>part=smithWithin(A)Uf v:part){out.Kw;rem[v]=0;K1--;}Ve K1>0)Zb v:smithWithin(rem))out.Kw;Zd out;}Yd jointSeeds(Zg<pair<string,Z7>>>&Q0,X8,Ln){Zg<ll>extra(N*N),initial(N);Yo++u)Ww){ll inversion=Xi 0LL,Jg*PIN[u]-O[u]*Ua);extra[u*N+v]=inversion;initial[v]+=inversion;}Vi prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zj Za Z2:prices Y6 Zv>Z1)Xj Z4 loss=initial;Z4 Xn=Vo X1,W3 wEdge(X1,v)/L5-Z2*Za(loss[v])/B+0.04*Qe/N;};Z4 picked=Vo u){Ww)loss[v]-=extra[u*N+v];};Z4 Wh=L4(Xn,picked)Zq X4(Wh))Q0.Zm{"joint",Lq(Wh)});}}J7>assignment(Zh Zg<Za>&w,Zc n,Za sign){Vi INF=Z8;Zg<Za>u(n+1,0),v(n+1,0),minv(n+1);Z7>p(n+1,0),way(n+1,0);V0 used(n+1)Uf i=1;i<=n;i++){p[0]=i;Zc j0=0;fill(minv.Ym,minv.Ql,INF);fill(used.Ym,used.Ql,0);do{used[j0]=1;Zc i0=p[j0],j1=H7 Vm=INF;Vi*Qq=&w[Zx)(i0-1)*n]Uf j=1;j<=n;j++H6!used[j]Qd Jh=sign*Qq[j-1]-u[i0]-v[j]Zq Jh<Tr){Tr=Jh;way[j]=j0;Ve Tr<Vm){Vm=Tr;j1=j;}}Y9<=n;j++H6 used[j]){u[p[j]]+=Vm;v[j]-=Vm Lr Tr-=Vm;j0=j1;}Y4 p[j0]!=0);do{Zc j1=way[j0];p[j0]=p[j1];j0=j1;}Y4 j0);}Zd p;}J7>cycleCoverPath(Za&Qr Yb n=N+1;Vi FORBID=
-1e7;Zg<Za>w(Zx)n*n,FORBID)Kz)Uc<N;b++Y6!canBeAdj(W1)Zf w[Zx)a*n+b]=wEdge(W1;}Z9 v++Y6 V4==0)w[Zx)N*n+v]=0;if(Vu==H1)w[Zx)v*n+N]=0;}Z4 p=assignment(w,n,-1);Z7>nxt(n)Uf j=1;j<=n;j++)nxt[p[j]-1]=j-1;Qr=0;Xa<n;a++)Qr+=Tx[a]];Z7>cyc(n,-1);Z4 label=[&](){fill(cyc.Ym,cyc.Ql,-1)Xc c T4 s=0;s<n;s++H6 cyc[s]<0 Yb x=s;Y4 cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;}Zd c;}Xc ncyc=label();Y4 ncyc>1 Qd Z0=-Z8;Zc ba=-1,bb=-1;Xa<n;a++Qd wa=Tx[a]]Uf b=a+1;b<n;b++H6 cyc[a]!=cyc[b]Qd g=Tx[b]]+w[Zx)b*n+nxt[a]]-wa-w[Zx)b*n+nxt[b]]Zq g>Z0){Z0=g;ba=a;bb=b;}}}Qi(nxt[ba],nxt[bb]);ncyc=label();}Z7>path;Zb x=nxt[N];x!=N;x=nxt[x])path.Zm x);Zd path;}Ys Zo{Z7>p,Qp;Zg<ll>PO,PP;ll Xb=0,Gi=0,Ei=H7 G=0,E=0,invQG=Ui;Yu T1){G=(Hu;invQG=(Qsum+G>=Ui)?(Ui/(Qsum+G)):2.0;}Yu Wu Qt&perm){p=perm;Qp.Wx,0);PO.Wx+1,0);PP.Wx+1,0);W6(0,H1);Xb=Uw;fullGEi(p,Gi,Ei);T1);}Yu W6(Zc a,Zc c){Y0=a;k<=c;k++){Qp[Hl]=k;PO[W0=PO[k]+O[Hl];PP[W0=PP[k]+PIN[Hl];}}Za F()J9 Tn)-(Za)Xb*Xy-0.002*E Wo at(Zc k)J9(k<0||k>=N)?-1:Hl;}};Ys V8{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z6 Yu deltaBlock(Yw,V8&m Xh=Vz;Zc pa=Ug(a-1),x1=Z3[a],xb=Z3[b-1],y1=Z3[b],yc=Z3[c],nc=Ug(c+1);Zi o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Kf+(n2&M)+(n3&M))-Je o1&M)+(o2&M)+(o3&M))Hv)Lx);ll OA=Uo,PA=Uv,OB=Yn[c+1]T2[b],PB=Yx[c+1]-Yx[b];Kl=OB*PA-OA*PB;}Wl precedenceBlock(Ld-b+1;if(lenA<=lenB){Wn)Zb y:succ[Xv]Yb q=Yg[y]Zq q>=b&&q<=c)Yc}}Y5{Y0=b;k<=c;k++)Zb x:Qg[Xv]Yb q=Yg[x]Zq q>=a&&q<b)Yc}}Yr}Wl feasibleBlock(Ld-b+1;Wn)if(k+lenB>hi[Xv])Yc Y0=b;k<=c;k++H6 k-lenA<lo[Xv])Yc Zd Y1,m);}Z6 Yu applyBlock(Yi Yb*p=Jv+V3,x=Tw<y){Qo(t,p,Y8*x)Qu,T5;Qo(p+y,t,Y8*x)Lr{Qo(t,T5 Qu+y,p,Y8*x);Qo(p,t,Y8*y);}s.W6(V3,Vz);}Z6 Yu deltaSwap(Yw,V8&m Hs;Zc Jz],a=Ug(p1-1),b=Z3[p1+1],c=Z3[p2-1],d=Ug(p2+1);Zi o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Kf+(n2&M)+(n3&M)+(n4&M))-Je o1&M)+(o2&M)+(o3&M)+(o4&M))Hv+(n4 Vt)Lx+(o4 Vt);ll OM=Yn[p2]T2[p1+1],PM=Yx[p2]-Yx[p1+1];Kl=(O[y]-O[x])*PM+O[y]*PIN[x]+OM*PIN[x]-O[x]*PIN[y]-OM*PIN[y];}Wl K3(J8 Hs,Jz]Uf z:succ[x]Yb q=Yg[z]Zq q>p1&&q<=p2)Yc}Zb z:Qg[y]Yb q=Yg[z]Zq q>=p1&&q<p2)Yc}Yr}Wl L6(J8 Hs,Jz]Zq hi[x]<p2||lo[y]>p1)Yc Zd K3(W2;}Z6 Yu applySwap(Yi){Qi(Z3[V3],Z3[Vz]);s.W6(V3,Vz);}Z6 Zc pickDist(X8 Y6 N<=1)Zd 1;Zu r=Va;Zi hi32=Kv(r Wv,lo32=Kv r;Zc lim=(lo32<3435973837u)?Yz H1,12):(H1);Zd 1+Wm(((Zu)hi32*Kv lim)Wv;}Ze Zg<Z7>>X6;J7>PREF,J1;Vg res Z5,L7 Z5,Xd Z5 Z5,Q1,bPrice,L8;Vh Wr;Vg tax Z5 Z5,toll;Ze ll prof Z5 Z5;Vh lowP Z5,highP Z5;Yd slotPrices(){Yf Yb l=0,n=0;ll a Z5;V7(u!=v Y6 isAnc(Kb||Vu<=Ka)++l;Vj!isAnc(v,u)&&V4<Qj)a[n++]=Jg*PIN[u]-O[u]*Ua;}sort(a,a+n);ll*p=prof[u];p[l]=0;Yk<n;++k)p[l+W0=p[l+k]+a[k]Xc x=lowP[u]=Xi l,Ka),y=highP[u]=Yz l+n,Qj);ll base=*min_element(p+x,p+y+1);Y0=x;k<=y;k++)Hl-=base;}Ye Z9 v Hz l=Xi lowP[u],lowP[v]-1),r=Yz highP[u],highP[v]-1)Zq l>r){Tp=1e5;Zf}Z4 f=Vo k){Zd prof[u][k]+prof[v][W0;};Y4 l<r Yb m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Y5 r=m;}Tp=Xy*f(l);}}Yd K4(Za t){Q1=.72;bPrice=.55;L8=.48;Wr=4;Yo++u)Ww)Xd[Wf=canBeAdj(Kb?sv(Kb*t-Kx(Kb-toll*Tp:-1e9;Zb Jk=0;Jk<Wr;++Jk){U3 Qd Z0=-1e6,Xw=Z0;Y9<N;++j Qd q=Jk%2?Xd[j][i]-res[j]:Xd[W4-L7[j]Zq q>Z0)Xw=Z0,Z0=q;Vj q>Xw)Xw=q;Ve Xw<-10)Xw=Z0<-10?0:Z0;Za&x=Jk%2?L7[i]:res[i];x=.55*x+.45*(bPrice*Xw+(1-bPrice)*Z0);}}}Yd alternatives(Yw){Zb Jk=0;Jk<2;++Jk){U3 Qd Z0=-1e6;Y9<N;++j Y6 Yg[Jk%2?i:j]==1+Yg[Jk%2?j:i]Uy q=Jk%2?Xd[j][i]-res[j]:Xd[W4-L7[j];Z0=Xi q,Z0);Ve Z0<-10 Uy&x=Jk%2?L7[i]:res[i];x=
(x+Z0)*.5;}}}Yd Uz{X6.Wx,{});Xa<N;++a H8&Qq=X6[a];Uc<N;++b)if(canBeAdj(W1)Qq.Zm b)Xc Yv=Yz 24,Zc(Qq Yl));partial_sort(Qq.Ym,Qq.Ym+Yv,Qq.Ql,Vo x,Zc y){Zd Xd[a][x]-Q1*L7[x]>Xd[a][y]-Q1*L7[y];});Qq.U4(Yv);}PREF.assign(Zx)N*24,0);J1.Wx,0);Xa<N;++a){J1[a]=Wm X6[a]Yl;copy(X6[a].Ym,X6[a].Ql,PREF.Ym+Zx)a*24);}}Ys LinkHistory{Zc Yt Z5[16];Zr char pool Z5[16][16],options Z5[16];Yu indexRows(){Vx)Y9<Yv;j Hz n=0;Yk<Yv;k++H6 Yt[i][k]>=0&&Yt[i][k]!=Yt[W4)pool[W4[n++]=k;options[W4=n;}}Zc alternative(Zc i,Zc j,Zr seed Yb n=options[W4;Zd n?pool[W4[(seed*n)>>8]:j Wo Yv=0,slot=0;Yu save(Yw){U3)Yt[Us]][slot]=Ug(T3);slot=(slot+1)&15;Yv=Yz Yv+1,16);indexRows();}};Ze LinkHistory Y3;Vh V1 Z5,Uj Z5;Vh trust Z5,active Z5,na;Vh rare,activeP;Vg conf,Q2;Yd updateCoalitions(Yw,X8 Y6 N<4)Zd;Vg ev Z5,tmp Z5;Ya+1<N;++i Yb a=Us],b=Us+1];ev[i]=sv(W1*Yh Uu(W1 Xc freq=0;Y9<Qm;j++)freq+=Y3.Yt[a][j]==b;trust[a]=freq;ev[i]+=conf*(Kh+40*Yh)*freq/16.;tmp[i]=ev[i];}na=0;trust[Z3.Hh]=0;Y9<N;j++H6 trust[j]<rare)active[na++]=j;Zc qidx=((H1)*58)/100;J2(tmp,tmp+qidx,tmp+(H1))Vl thr=tmp[qidx]Xc Xz=0;U3 Y6 T3==N||ev[i]<thr||i-Xz+1>=16||!Zt(16)){Y0=Xz;k<=i;++k){V1[Xv]=i-k+1;Uj[Xv]=k-Xz+1;}Xz=T3;}}}Vh BADA Z5,U5=0;Vg BESTV Z5;Yd refreshBad(Yw){Ze pair<Za,Zc>Wi Z5;Zc n=0;Yk+1<Hm Yb a=Xv,b=Z3[W0 Vl v=sv(W1*Yh Uu(W1;Wi[n++]={v-Xi v,BESTV[a])-L8*L7[b],a};}U5=Xi 1,Yz n,N/10));J2(Wi,Wi+U5-1,Wi+n);Ya<U5;++i)BADA[i]=Wi[i].Xw;}Jb propose(Yw,X8,V8&m,Zr Zs=0){Zu r0=Va;Zi b0=Kv(r0 Wv,b1=Kv r0;if(N>=5&&b0<(Zs?3650722201u:2018634629u)Yb x=Wm(((Zu)b1*Kv N)Wv,y;{V9 xb=Tq[((b1 H0)*Kv U5)H0]],msk=-Wm((U5!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}V9 px=Z3[x];Zh Zi cs=Yz Zs?Zs:24u,Kv J1[px]);Zu r1=Va Xc prefDir=0;if(Zs&&Qm>=4&&(r1 Wv<1073741824u Yb v=Y3.Yt[px][Zt(Qm)La y=Vy;}Vj!cs||Kv(r1 Wv<687194767u)y=Wm(((Zu)Kv r1*Kv N)Wv;Y5{Zi k1=1u+Kv(((Zu)Kv r1*cs)Wv Xc entry=PREF[Zx)px*24+Zt(Wm k1)];y=Yg[entry&0xFFFF];prefDir=entry H0;Ve Kn Zu r2=Va Xc glim=(Zs||Kv(r2 Wv<2576980378u)?Yz 6,N):N;Zc Jl=1+Wm(((Zu)Kv r2*Kv glim)Wv;Zh Yq lt=x<y;Yq sd=(r2&1ULL)!=0;if(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zq Zs&&((r2>>42)&7ULL)<3ULL Yb clen=sd?V1[Z3[y]]:Uj[px];Jl=clen Wo a1=sd?x+1:Xi 0,x-Jl+1),b1p=sd?y:x+1,c1=sd?Yz H1,y+Jl-1):y-1;Zc b2=sd?Yz x,y+Jl):Xi y+1,x-Jl+1);Xx=0;V3=lt?a1:y;Qx=lt?b1p:b2;Vz=lt?c1:x;Wp;Yr}if(N>=3&&b1<1073741824u Yb p1=Zt(N),d=1+pickDist(Vb),p2=p1+d;if(p2>=N)Yc Xx=1;V3=p1;Vz=p2;Qx=-1;deltaSwap(W2;Yr}Zi rl=Kv(Va Wv Xc Wq=1+(rl>=2362232013u)+(rl>=3435973837u)Zq rl>=3951369912u)Wq=4+Zt(5)Xc d=pickDist(Vb),i=Zt(N);Zh Yq fw=(Va&1ULL)!=0;Xx=0;V3=fw?i:i-d;Qx=fw?i+Wq:i;Vz=fw?i+Wq+d-1:i+Wq-1;if(V3<0||Qx<=V3||Vz<Qx||Vz>=N)Yc Wp;Yr}Wl four(Yw,X8,V8&m,Zc Yy,Zc bias){Zu r=Va Xc x=Zt(N),y Zq(r&7)<2&&U5)x=Tq[Zt(U5)]]Xc u=Z3[x]Zq(r&24)&&J1[u])y=Yg[PREF[24*u+Zt(1+Zt(Yz 12,J1[u])))]Vp];Vj(r&32)&&Qm>=4 Yb Qw[Zt(Qm)La y=Vy Lr y=Zt(N)Zq Kn Zc a=Yz x+1,y),c=Xi x+1,y)Xc p=1+Zt(Yy),q=1+Zt(Yy)Zq(r&192)Ll)p=V1[Z3[y]],q=Uj[u]Zq((r>>12)&15)<(Zr)bias)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q Lr b=a+p,d=c+q;if(a<0||b>=c||d>N)Yc Xx=2;Tt=b;Vz=d-1;m.j=c;Z4 cross=Lw Yb x=Ug(i-1),y=Ug(j-1),v=Ug(i),w=Ug(j);Zi l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);Jd+=Je t&Vd+(z&Vd)-Je l&Vd+(h&Vd);Hw+(h Vt);};cross(a,c);cross(b,d);Kl=(Yn[d]T2[b])*(Yx[c]-Yx[a])-(Yx[d]-Yx[b])*(Yn[c]T2[a]);Yr}Wl fourPrec(Zh J0;Wn)Vk[Xv]H6 Vy>=b&&Vy<d)Yc Y0=c;k<d;k++)Zb v:Qg[Xv]H6 Vy>=b&&Vy<c)Yc Yr}Wl fourFeas(Zh J0;Wn)if(k+d-b>hi[Xv])Yc Y0=c;k<d;k++H6 k+a-c<lo[Xv])Lo step=d
-c-(b-a)Zq step)Y0=b;k<c;k++H6 k+step<lo[Xv]||k+step>hi[Xv])Yc Zd fourPrec(W2;}Yd fourApply(J0;Zc temp Z5;Z4 p=Jv;copy(p+a,p+b,temp);copy(p+c,p+d,Hr)Qu+a+(d-c),p+b,(c-b)*Y8);copy(temp,Hr,p+d-(b-a));copy(Hr,Hr+(d-c),p+a);s.W6(a,d-1);}Wl Q3(J8){Zd Xx==2?fourFeas(W2:Xx==0?feasibleBlock(W2:L6(W2;}Z6 Yu applyMove(Yi Y6 Xx==2)fourApply(W2;Vj Xx==0)applyBlock(W2;Y5 applySwap(W2;s.W5;}Lm deltaF(J8,Zc phase,Za Z2=Ui Y6 phase==0)Zd-(Za)Kl*Xy;Vi v=dlogqFast(s.G,Yh,(Za)Jd*0.001)-Z2*(Za)Kl*Xy-(Za)Jf*2e-6;Zd(H9+Kl>B&&Kl>0)?-Z8:v;}Vg estimateT0(Yw,X8,Zc phase Qd sum=0;Zc cnt T4 it=0;it<4000&&cnt<600;it++){Ht,phase)Zq d<0&&isfinite(d)){sum+=-d;cnt++;}}Zd cnt?(sum/cnt)/0.9:1e-6;}Ze Zo K5;Vg U6=-Z8;Jb Q4;Yd Yp(Yw Y6 Q4)Zd;if(H9>B)Zd;Za f=s.F(Kt f>U6){U6=f;K5=s;}}Yd budgetPhase(Zk,X8,Ln){Zo cheapest=s;Za T0=estimateT0(s,Vb,0),T=T0,Ue=Ui/T,Xz=Zv Zj long it=0;H9>B;it++Y6(it&255)Ll Qd t=Zv Ly/Xi 1e-9,Z1-Xz);T=T0*pow(1e-4,Xo);Ue=Ui/T;}Ht,0)Zq d<0&&Qe>=fastAccept(d*Ue)Hn!Q3(W2)Zf Vq Zq H9<cheapest.Xb)cheapest=s;}s=Lq(cheapest);}Ys Zn{Ze V2 X7=1000000;Yq U7=Zp Zc X9=0,Y7 Z5={},D Z5,U8 Z5;alignas(32)X5 LOK[528],HIK[528],Xd[528];Yu adjust(Yw){Yk<Hm Yb&w=U8[Xv];w=V6 w+(D[k]?2:-1),4,20);}Wu s);Yk<Hm)Y7[W0=Y7[k]+D[k];X9=Y7[N];}Vh Xe(Zc v,Zc k){Zd Xi{0,V4-k,k-Vu});}Yu refresh(Yw,Zc k Yb v=Xv;LOK[k]=V4-k;HIK[k]=k-Vu;Xd[k]=U8[v];D[k]=Xd[k]*Xe(v,k);}Yu Wu Yw){Yk<Hm)Ls,k)Wo Vw(Zh V8&m)J9 X9?Y7[To]-Y7[V3]:0;}Hi Reject>Yq run(Zc Q5,Zc to,Zc sh,Zc&Xp,Reject&U9)Zh{Zb j0=Q5;j0<=to;j0+=16 Yb mx=0,sum=0;if(j0+15<=to){Zb j=j0;j<j0+16;Le,HIK[j]+sh))Ty[j];}}Y5{Zb j=j0;j<=to;Le,HIK[j]+sh))Ty[j];}Ve mx>8)Yc Xp+=sum;if(U9(Xp))Yc}Yr}Hi Reject>Zc Vm(J8,Zc L9,Reject U9)Zh{if(U7)Zd 0;V9 a=V3,b=Qx,c=Vz;if(Xx==2 Yb j=m.j,d=c+1,z=-L9 Zq!run(a,b-1,d-b,z,U9)||!run(j,c,a-j,z,U9)||!run(b,j-1,d-j-b+a,z,U9))Zd X7;Zd z;Ve Xx Yb V5[c],u=Xe(x,c),v=Xe(y,a)Zq Xi Kb>8)Zd X7;Zd Xd[a]*u+Xd[c]*v-D[a]-D[c]Wo Xp=-L9;if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)Zd X7 Zq!run(a,b-1,c-b+1,Xp,U9)||!run(b,c,a-b,Xp,U9))Zd X7;Zd Xp;}Yu Ta(J8,Zc Xp Y6 U7)Zd;V9 was=X9;X9+=Xp;V9 a=V3,c=Vz;if(Xx==1){Ls,a);Ls,c)Lr Y0=a;k<=c;++k)Ls,k)Zq X9){Y0=was?a:0;k<=(was?c:H1);++k)Y7[W0=Y7[k]+D[k]Zq was&&Xp)Y0=c+2;k<=N;k++)Y7[k]+=Xp;}}};Vg rent;Ze Vi blend=0.253,alive=1.29,valuePrice=1.16;Ze Vi drop=2.4;Yd rerank(Yw,Zc u Yb i=Km,Yv=H7 r=1./(Up)Vl Wi[24],Vf=0.002+100.0*Yh;Zc*Qq=PREF.data()+24*u;Zb v:X6[u]Yb j=Vy,p=Ug(j-1)Vl join=sv(Kb*Yh Uu(Kb,lost=sv(p,v)*Yh Uu(p,v)Xc dv=Wy(v,i+(i<j)),du=Wy(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yn[j]T2[T3],pm=Yx[j]-Yx[T3];dCv=Jg*pm-Ua*om;dCu=om*PIN[u]-pm*O[u]Lr{ll om1=Yn[T3]T2[j+1],pm1=Yx[T3]-Yx[j+1],om2=Yn[i]T2[j],pm2=Yx[i]-Yx[j];dCv=om1*Ua-pm1*Jg;dCu=O[u]*pm2-PIN[u]*om2;}Za penV=Vf*Yz 0.5,0.06*dv)+V6 0.65*Za(dCv)*Xy,-0.5*Vf,2.0*Vf)Vl penU=Vf*Yz 0.5,0.06*du)+V6 0.65*Za(dCu)*Xy,-0.5*Vf,2.0*Vf)Xc entry=((penV<=penU?2:1)<<16)|v;Za forgone=p<0?0:lost-res[p]Vl Xn=join-rent*Tp-L8*forgone-(1-L8)*L7[v]*Q1-Yz penV,penU)-Vf*(0.25*abs(i-j)/N)Zq p>=0)Xn-=Q2*Vf*(trust[p]/16.0)Zq v==X6[u].X0())Xn+=.35*Vf;Za z=join*r,reg=z-(L7[v]+res[u])*r,di=abs(T3-j),fee=r*Tp Vl pu=dCu*(r*Xy),pv=dCv*(r*Xy)Vl Lh=V6 Yz pu+.1*du,pv+.1*dv),-1.,3.)Vl Hy=.29*Yz 8.,.2*Yz du,dv))-.74*Yz 1.,.2*du)-.54*Yz 1.,.2*dv)Vl Li=1.9*z+3.02*reg-1.16*Xi 0.,reg)-1.18*forgone*r-1.37*Yz 1.,fee);Li+=Hy-.4*Yz 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X6[u].X0());Li-=alive*(p>=0?trust[p]/16.:0.);Li-=valuePrice*(.39*V6 pu,-1.,3.)+.25*V6 pv,-1.,3.)-.24*V6 Yz pu,pv),-1.,2.)+.71
*Lh+.51*V6 Lh,0.,2.));Xn=(1.-blend)*Xn*(r*4.9)+blend*Li-drop*(T3==j)Xc k=Yv++;Y4 k&&Wi[k-1]<Xn){Wi[k]=Wi[k-1];Qq[k]=Qq[k-1];--k;}Wi[k]=Xn;Qq[k]=entry;}}Vg initialExtraPrice(Yw Qd sum=0.0;Ww)sum+=abs(Za(Jg)*Yx[N]-Za(Ua)*Yn[N])*Xy;Zd V6 0.003*N/(sum+0.1),0.45,4.0);}Vh tableQ Z5[32],slotsQ[25][32];Ze Zi Zl Z5 Z5;Yd fillQ(Zc u,Zr sh Yb cs=Yz sh,(Zr)J1[u]);Ya<32;++i Yb h=slotsQ[cs][i];Lv[i]=cs?PREF[u*24+h]:u;}}Yd initQ(Zr sh){Ya<=N;i++)Zl[i][N]=Zl[N][i]=0;Y0=1;k<=24;++k Qd prob=0,g=0;Zc j T4 i=1;i<=k;++i)g+=Ui/i;Ya<k;++i){prob+=g/k;g-=Ui/(T3);Y4 j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Yo++u){fillQ(u,sh);Ww)Zl[Wf=(sr(Kb&Vd+((sr(Kb Vt<<19);}}Vh oldP=2,GAP=6,coalP=3;Wl quick(Yw,X8,V8&m){Zu r=Va Xc u=Je Zu(Zi(r))*N)Wv Zq Zc(r>>Kg(r H0 Vp)*na)H0];Vj(r&3)Ll&&U5)u=BADA[((r H0 Vp)*U5)H0]Xc id=0,x=Km,e=Lv[(r>>35)&31]Xc v=e Vp;if(Je r>>47)&7)<oldP&&Qm>=4){id=((r>>56)*Qm)>>8;Qw[id]Zq v<0||Ug(x+1)==v){id=Y3.alternative(u,id,(r>>4)&255);Qw[id La}e=v Wo y=Vy Zq Kn Yq X2=x<y;Yq X3=((e H0)&&((r>>40)&3))?Yq(e Vt:Yq(r>>42&1)Xc Jl=1+Je(r>>50 Vp)*GAP)>>14)Zq Je r>>43)&7)<coalP)Jl=X3?V1[v]:Uj[u];{if(X3?(x+Zc(X2)<V4-8||x+Zc(X2)>Vu+8):(y-Zc(X2)<Ka-8||y-Zc(X2)>Qj+8))Yc Ve!(e H0)&&oldP>Zc(r>>47&7)&&Qm>=4 Yb ref=id;Jl=1;if(X3){Y4 y+Jl<N&&Y3.Yt[Z3[y+Jl-1]][ref]==Z3[y+Jl])++Jl Lr{Y4 x>=Jl&&Y3.Yt[Z3[x-Jl]][ref]==Z3[x+1-Jl])++Jl;}}Zc z=X3?y+Jl:x+1-Jl;Zc a=V3=X2?Yz x+1,Xi 0,z)):y;Zc b=Qx=X2?(X3?y:x+1):Yz x,Xi y+1,z))Xc c=X2?Xi y,Yz N,z)):x+1;Vz=c-1;Zc i=a?Z3[a-1]:N,j=Z3[b-1],k=Z3[c-1],A=Z3[a],D=Z3[b],C=c==N?N:Z3[c];Zi g=Zl[i][D]+Zl[j][C]+Zl[k][A],h=Zl[i][A]+Zl[j][D]+Zl[k][C];Jd=Zc(g&Xl-Zc(h&Xl;Jf=Zc(g Ji-Zc(h Ji;Kl=(Yn[c]T2[b])*(Uv)-(Yx[c]-Yx[b])*(Uo);Yr}Vh crossed Z5[6],xc Z5,scan;Vg term,Jm;Ze X5 Lj Z5 Z5;Z6 Zc crossVal(Yw,Zc a,Zc c Jc=Z3[a-1],v=Z3[c-1],V5[c];Zd Lj[u][y]+Lj[v][x]-Lj[u][x]-Lj[v][y];}Yd pairCuts(Yw,Zc u Yb a=Km+1,n=0,k[6]Zq a<N)Zb z=0;z<J1[u];z Hz b=Yg[PREF[24*u+z]Vp]Xc d=abs(b-a)Zq!b||d<2 Xu v=Z3[b-1],V5[b]Xc A=Wy(x,b)+Wy(y,a)Xc B=Wy(u,b-1)+Wy(v,a-1)Xc g=crossVal(s,W1-Zc(term*28000*(Za(d)/N+.16*Yz 9,Yz A,B)))Kt n>=6&&g<=k[5]Xu t=Yz n,5);Y4 t&&k[t-1]<g)k[t]=k[t-1],Ho[t]=Ho[t-1],--t;k[t]=g;Ho[t]=y;n=Yz 6,n+1);}xc[u]=n;}Wl braid(Lb,Zc Yy,Zc bias Jc=U0(N),x=Km+1 Zq!xc[u]||x>=N)Lo y=Yg[Ho[U0(1+U0(xc[u]))]]Zq x>y)Qi(x,y)Zq!x||x+1>=y)Lo a=0,b=0,c=0,d=H7 Z0=-1e99;Y9<scan;j++){Zu w=Kc Xc i=1+Je(w Wv*Yy)Wv Xc k=(w&15)<(Zr)bias?i:1+Je(w>>8 Vp)*Yy)H0)Xc A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zq!A||A<0||B>=C||D>=N Xu f=w&16?crossVal(s,A,C):crossVal(s,B,D);ll Xb=(Yn[D]T2[B])*(Yx[C]-Yx[A])-(Yx[D]-Yx[B])*(Yn[C]T2[A])Vl q=f-Xb*Jm;if(q>Z0)Z0=q,a=A,b=B,c=C,d=D,Kl=Xb;Ve!a)Yc Xx=2;Tt=b;Vz=d-1;m.j=c;Z4 add=Lw Yb x=Us-1],y=Z3[j-1],v=Us],w=Z3[j];Zi l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);Jd+=Je t&Vd+(z&Vd)-Je l&Vd+(h&Vd);Hw+(h Vt);};add(a,c);add(b,d);Yr}Vg coins[4096];Vh multiK,nShift;Wl fan(Lb,Za Ue,Za Z2,Za slack,Za&Uk){Zu a=Kc,b=Kc Xc u=Je Zu(Zi(a))*N)Wv Zq Zc(a>>Kg(a H0 Vp)*na)H0];Vj!(a&3)&&U5)u=BADA[((a H0 Vp)*U5)H0]Xc i=Km+1,e=Lv[a>>35&31],v=e Vp;if(Zc(a>>46&7)<oldP&&Qm>=4){Qw[(a>>56)*Qm>>8 La e=v Wo j=Vy Zq i==j||i-1==j)Yc Yq X3=e H0&&(a>>40&3)?Yq(e Vt:Yq(a>>42&1)Zq X3?Wy(v,i-(i>j))>8:Wy(u,j-(i<=j))>8)Lo x=i==N?N:Us],y=!j?N:Z3[j-1];ll q=Yn[j]T2[i],p=Yx[j]-Yx[i]Vl P=Xy*Z2*p,Q=Xy*Z2*q;Zc Jl=Zc(a>>43&7)<coalP?(X3?V1[v]:Uj[u]):1+Je(a>>50)*nShift)>>14)Xc mn=i<j?(X3?j+1:0):j+1,mx=i<j?(X3?N:i-1):i-1;if(mn>mx)Lo k=X3?Yz mx,j+Jl):Xi mn,i-Jl);Zi l=Zl[Wf,h=Zl[u][x]+Zl[y][v];Vi Vf=Yh
*Kh;Za th=1/Ue,Z0=0;Zc kept=-1;Zb t=0;t<multiK;t Hz w=k+(X3?t:-t)Zq w>mx||w<mn)w=X3?mn+t-1:mx-t+1;if(w<mn||w>mx)Xj Zc o=w?Z3[w-1]:N,d=w<N?Z3[w]:N;Zi ge=l+Zl[y][d]+Zl[o][x],L9=h+Zl[o][d]Xc dg=Zc(ge&Xl-Zc(L9&Xl,dr=Zc(ge Ji-Zc(L9 Ji Vl Jn=coins[b&4095]*th;Za z=slack+dg*Vf-dr*2e-6-(Yn[w]T2 H2*P+(Yx[w]-Yx H2*Q+Jn;if(z>Z0){Z0=z;Uk=Jn;kept=w;Jd=dg;Jf=dr;Xj}b>>=12;Ve kept<0)Yc k=kept;V3=Yz{i,j,k});Vz=Xi{i,j,k})-1;Qx=i+j+k-V3-Vz-1;Kl=(Yn[k]T2 H2*p-(Yx[k]-Yx H2*q;Yr}Vh maxBlock,extendC;Jb lift(Yi,Zn&w,Za Jn,Un,RNG&r Xh=To;Yq Xg=b-a<c-b;if(Yz b-a,c-b)>4||c-a<3)Yc Zu keep[8]={};Z4&Qq=Xg?L2:L1;Z4 add=Vo v H8*p=&Qq[Lf*v]Uf z=0;z<Lf;z++)keep[z]|=p[z];}Xc l=Xg?b:a,h=Xg?c:b;Y0=Xg?a:b;k<(Xg?b:c);k++)add(Xv)Xc p Z5,t Z5,n=0,f=0;Yq spread=extendC&&U0(16)<extendC;Zc Q6=-1;Zb d=0;d<h-l;d Hz k=Xg?l+d:h-d-1,x=Xv;Yq force=keep[x>>6]>>(x&63)&1 Zq!force&&spread&&k==Q6){force=Kk add(x);Ve force Y6 n>=maxBlock)Yc t[n++]=x;if(spread&&((Xg?V1[x]:Uj[x])>1))Q6=k+(Xg?1:-1)Lr p[a+f++]=x;Ve!n||!f)Yc if(Xg){copy(Lt+a,Lt+b,p+a+f);copy(t,t+n,p+c-n)Lr{Tb(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);copy(Lt+b,Lt+c,p+a+n)Wo dg=0,de=0,Vm=-w.Vw(m),u=Ug(a-1),v=u;ll po=Yn[a],dc T4 i=a;i<=c;i Hz x=i==c?Ug(c):p[i],y=Ug(i);Zi j=sr(u,x),k=sr(v,y);dg+=Zc(j&Vd-Zc(k&Vd;de+=Zc(j Vt-Zc(k Vt;u=x;v=y;if(i==c)Xj Zc d=Wy(x,i)Zq d>8)Yc Vm+=d*w.U8[x];dc+=(po-Yn[Yg[x]])*PIN[x];po+=O[x];Ve H9+dc>B||dg*Kh*Yh-de*2e-6-Z2*dc*Xy+Jn<=Zw*Vm)Yc copy(p+a,p+c,Lt+a);s.W6(a,c-1);H9+=dc;s.Gi+=dg;s.Ei+=de;s.T1);w.Ta(s,m,Vm);Yr}Vg shock[65536],therm,baseNoise;Vh lenG,keepG;Jb heatBath(Lb,Za Ue,Un,Za&Uk Yb a=(U5&&U0(4)Ll)?(Tq[U0(U5)]]+1)%N:U0(N)Xc Wq=Yz N-a,U0(16)<keepG?V1[Z3[a]]:1+U0(lenG))Xc b=a+Wq,V5[b-1],lo0=0,hi0=N-Wq;Zb i=a;i<b;i++Jc=Us];lo0=Xi lo0,Ka-i+a);hi0=Yz hi0,Qj-i+a)Uf v:Qg[u]H6 Vy<a)lo0=Xi lo0,Vy+1);Vk[u]H6 Vy>=b)hi0=Yz hi0,Vy-Wq);Ve lo0>hi0)Lo l=Ug(a-1),h=Ug(b);Z4 Xn=Lw){Zi z=sr(i,j);Zd Zc(z&Vd*Yh*Kh-Zc(z Vt*2.e-6;}Vl Q1=Z2*Xy*(Uv),beta0=Z2*Xy*(Uo)Vl c0=Xn(l,x)+Xn(y,h)-Xn(l,h)-Q1*Yn[a]+beta0*Yx[a];Zr Vs=Kc Vp;Za T=therm/Ue,ss=0;Zc Qp=-1;Za Z0=c0+T*baseNoise*shock[Kc Vp]-Yz 2.e-3,Zw*8);Y0=lo0;k<=hi0+Wq;k++Y6(k>=a&&k<=b)||(k<a?k:k-Wq)<lo0||(k<a?k:k-Wq)>hi0 Xu i=Ug(k-1),j=Ug(k)Vl z=Xn(i,x)+Xn(y,j)-Xn(i,j)-Q1*Yn[k]+beta0*Yx[k]Vl nx=shock[(Vs+k)Vp]*T;if(z+nx>Z0)Z0=z+nx,Qp=k,ss=nx;Ve Qp<0)Yc V3=Yz a,Qp);Vz=Xi b,Qp)-1;Qx=Qp<a?a:b;Wp;Uk=Xi 0.,ss);Yr}Vh invK,invQ Z5[12],nr Z5;Yd Ut{Z9 v Hz n=H7 Qh[12];Ye{if(Xd[Wf<-1e6 Uy x=Xd[Wf-Q1*res[u]Xc t=Yz 11,n)Zq n==12&&x<=Qh[11])Zf Y4 t&&x>Qh[t-1])Qh[t]=Qh[t-1],Ts[t]=Ts[t-1],t--;Qh[t]=x;Ts[t]=u;n=Yz 12,n+1);}nr[v]=n;}}Vh layers;Vg Tc,Jo,recovery;Vg weightR,limitR,pruneR,Td;Ze array<ll,3>oldKey[24];Vh W7;Vh tick,timeoutR;Vg caution;Vh dead Z5 Z5;Vh nextK,stepK;Z6 Yu turn(Ky,Zh V8&m,Zc Xp Y6 w.U7){Vq;Zd Wo*p=Jv+V3,x=Tw<y){Qo(t,p,Y8*x)Qu,T5;Qo(p+y,t,Y8*x)Lr{Qo(t,T5 Qu+y,p,Y8*x);Qo(p,t,Y8*y)Wo was=w.X9;w.X9+=Xp;Zc Xz=was?w.Y7[V3]:0;ll o=Yn[V3],r=Yx[V3];Y0=V3;k<=Vz;k Hz v=Xv;Z4&z=data0[v];Vy=k;Yn[W0=o+=z.o;Yx[W0=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Xd[k]=w.U8[v];w.D[k]=b*Xi 0,Xi l,h));w.Y7[W0=Xz+=w.D[k];Ve w.X9 Y6!was)fill(w.Y7+1,w.Y7+V3+1,0)Zq!was)fill(w.Y7+Vz+2,w.Y7+N+1,Xz);Vj Xp)Y0=Vz+2;k<=N;k++)w.Y7[k]+=Xp;}s.W5;}Jb Te;Jb Lk(Ky,Zh V8&m,Za room,Un,Zc Wr Y6 Wr==W7)Te=Zp Zc L9=w.Vw(m);oldKey[Wr]={H9,s.Gi,s.Ei};Z4 no=[]Wm{Yc}Xc v=w.Vm(s,m,L9,no)Zq v==w.X7)Yc turn(s,w,m,v);room-=v*Zw;Zc cuts[3]={V3,V3+To-Qx,To}Xc g=-1;Za low=1e5;Y0:cuts)if(k&&k<
N Yb x=Z3[k-1],y=Xv Lc Vl z=(e&Xl*Kh*Yh-.002*((e Ji*Kh)-res[x]-L7[y]Zq z<low)g=k,low=z;Ve g>0 Jc=Z3[g-1],v=Z3[g]Xc limit=Yz J1[u],stepK)Xc n=Yz invK,nr[v])Vl Z0=Wr?-Jo:0.,remain=H7 bound=Wr?-Jo-limitR*Td:0.;Za ceiling=Wr?pruneR*Td:0.;V8 more,backup;Zc arg1=N,arg2=N;Zh Yq branch=Wr&&!Te;Za Xw=Z0,K6=0.;Zc Jp=limit+n;Zc trials=Jp?nextK:0;Zc z0=0,Wq=1;Zc a0=Z3[g-1],b0=Z3[g];Zi L9=Zl[a0][b0]Uf t=0;t<trials;t+=2 Yb z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;Zc i=g,j=g;if(z<limit)j=Yg[PREF[u*24+z]Vp];Y5 i=Yg[Ts[z-limit]]+1;Zc Jl=Wq Zq++z0==Jp)z0=0,++Wq;if(i==j||i==j+1 Xu a=Yz i,j),b=Xi i,j)Xc xi=i==g?a0:Us-1],yi=i==g?b0:i==N?N:Us],xj=j==g?a0:j?Z3[j-1]:N,yj=j==g?b0:Z3[j];Zi one=Zl[xi][yj],two=L9+(i==g?Zl[xj][yj]:Zl[xi][yi]);ll po=Yn[i],pp=Yx[i],O2=Yn[j]-po,P2=Yx[j]-pp;Zc k0=i>j?Xi a+1,b-Jl):Xi 0,a-Jl),k1=i>j?Yz b-1,a+Jl):Yz N,b+Jl)Uf X3=0;X3<2;X3 Hz k=X3?k1:k0;if(k==a||k==b)Zf V8 h;Zc L=h.a=Yz a,k),D=Xi b,k),C=h.b=a+b+k-L-D;h.c=D-1;if(L==V3&&D-1==Vz&&C==cuts[1]Hn!w.U7&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8)Xu xk=k?Z3[k-1]:N,yk=k<N?Xv:N;Zi A=one+Zl[xj][yk]+Zl[xk][yi],Z=two+Zl[xk][yk];h.dGi=Zc(A&Xl-Zc(Z&Xl;h.dEi=Zc(A Ji-Zc(Z Ji;h.dC=(Yn[k]-po)*P2-(Yx[k]-pp)*O2;Za rem=room+h.dGi*Kh*Yh-Kq*h.dEi-h.dC*Z2*Xy;Zc d=w.Vw(h)Zq rem+Zw*d<=bound Xu p=w.Vm(s,h,d,Vo z){Zd rem<=Zw*z+bound;}Kt p==w.X7||rem<=Zw*p+bound Uy Ki=room+deltaF(s,h,1,Z2)Vl K7=Ki-Zw*p;if(K7<=bound)Zf array<ll,3>Wi{H9+h.dC,s.Gi+h.dGi,s.Ei+h.dEi}Xc ix=Wr;Y4 ix<=W7&&oldKey[ix]!=Wi)ix++Zq ix<=W7 Hn K7>0 Y6!Y1,h))Zf turn(s,w,h,p);Yr}{Z4 weak=Vo x,Zc y Y6 x==N||y==N)Zd 0.;Za q=res[x]+L7[y]Lc;Zd q-(e&Xl*Kh*Yh+.002*((e Ji*Kh);}Vl opt=Xi{weak(xi,yj),weak(xj,yk),weak(xk,yi)});K7+=Yz ceiling,weightR*opt)Zq K7<=H4 Xu x=Z3[L],y=Z3[D-1]Zq tick-dead[x][y]<timeoutR)K7-=caution*Td;if(K7<=H4||!Y1,h)Hn K7>Z0 Y6 branch)backup=more,Xw=Z0,K6=remain;Z0=K7;more=h;remain=Ki;arg1=x;arg2=y;}Vj h.a!=more.a||h.b!=more.b||h.c!=more.c){backup=h;Xw=K7;K6=Ki;}bound=Xi bound,H4-ceiling);}}Ve more.b Y6 Lk(s,w,more,remain,Lu,Wr-1))Yr dead[arg1][arg2]=tick;if(backup.b&&!Te){Te=Kk if(Lk(s,w,backup,K6,Lu,Wr-1))Yr}}}V8 inv;inv.a=V3;inv.c=Vz;inv.b=cuts[1];inv.dC=-Kl;inv.dGi=-Jd;inv.dEi=-Jf;turn(s,w,inv,-v);Yc}Ys Survival{Zc H5=0,n Z5,X1 Z5;Yu Ta(Yw){++H5 Qf Jc=Xv,v=Ug(k+1)Zq n[u]&&X1[u]==v)n[u]++;Y5 n[u]=1,X1[u]=v;}}Za strength Y2 J9 n[a]&&X1[a]==b?Yz 1.,Za(n[a])/Xi H5,1)):0.;}}Wa;Ys Trellis{using U64=Zu;Ze V2 M=3841,H=8192,K=12288,J=4096;Ys Arc{J3 v,Q6;};Ys Front{Zc tail,Yt;Za score;};Ys Set{U64 Wi;Zc head;ll Wb;U64 sig;};Ys Map{Set Ws[M+1]Xc Yv=0;Zc Qq[H]={};X5 Wt[4][J],Yt[4][M+1];Yu Wu){Yv=0;memset(Qq,0,sizeof(Qq));memset(Wt,0,sizeof Wt)Wo slot(U64 x){Zr g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Y4 Qq[g]&&Ws[Qq[g]].Wi!=x)g=(g+1)&(H-1);Zd g Wo add(U64 x,U64 sig=0 Yb&i=Qq[slot(x)]Zq!i){i=++Yv;Ws[i]={x,-1,0,sig};Uc<4;b++H8&w=Wt[b][(sig>>(b*12))&(J-1)];Yt[b][i]=w;w=i;}}Zd i;}}tables[2];Front line[2][K];Arc choice Z5[K];X5 p[M]Z5;U64 Wi[512],Qy[M],tag Z5,K8[M]Xc n=0;Zc size=3840;Za Xz=0.283,Yt=Xz;Trellis(){RNG r(93979)Uf z=0;z<512;z++){Wi[z]=(Kc&~511ull)|z;if(z<505)tag[z]=Kc&~(U64(J-1)<<((z&3)*12));}}Yu save(Yw,Za Xo Y6 Xo<Yt||n>=size||n>=M-1)Zd;copy_n(Jv,N,p[n++]);Yt+=(.985-Xz)/size;}Yu solve(Zk,Za Tf,Zc Wc=0,Za Z2=1.){copy_n(Jv,N,p[n])Xc r=n+1-Wc;Wd(Qy,r,0);Wd(K8,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->Wu);x->Ws[x->add(0)].head=0;u[0]={N,-1,0}Vl Wj=Yh*Kh;Za Z0=Wg;Zc end=-1,idx=-1;Za Uk=0;Z4 w=[&]Y2{Zi h=Zl[a][b];Zd(h&Xl*Wj-(h Ji
*Kq;}Xc by[M]Qf Y6!(k&3)&&Zv>Tf)Xj y->Wu);Y9<r;j Hz v=p[j+Wc][k];Qy[j]^=Wi[v];K8[j]^=tag[v];by[j]=y->add(Qy[j],K8[j])Wo q=0;Zc ref=Xv,Q2=k?Z3[k-1]:N;Uk+=w(Q2,ref)T2[k]*PIN[ref]*Xy*Z2;Zb h=1;h<=x->Yv;h++){Set&Q5=x->Ws[h]Zq Q5.head<0)Zf Uc<4;b++)Zb t=y->Wt[b][(Q5.sig>>(12*b))&(J-1)];t;t=y->Yt[b][t]){U64 Xp=Q5.Wi^y->Ws[t].Wi;Zc z=Xp&511 Zq(z&3)!=b||z>=N||Xp!=Wi[z]||lo[z]>k||hi[z]<k Uy Ki=-1e30;Zc arg T4 i=Q5.head;i>=0;i=u[i].Yt Qd f=u[i].score+w(u[i].tail,z)Zq f>Ki)Ki=f,arg=i;}Ki-=Q5.Wb*PIN[z]*Xy*Z2;Set&to=y->Ws[t];to.Wb=Q5.Wb+O[z]Zq q>=K)Zf choice[k][q]={(J3)z,(J3)arg};v[q]={z,to.head,Ki};to.head=q;if(t==by[r-1]Yb X1=k+1<N?Z3[W0:N;Za f=Ki-Uk+w(z,X1)-w(ref,X1)Zq f>Z0)Z0=f,end=k,idx=q;}++q;}Ve!q)Xj Qi(Kb;Qi(x,y);Ve end<0)Zd;Z4 ans=Z3;Y0=end;k>=0;k--H8 a=choice[k][idx];idx=a.Q6;ans[k]=a.v;Ve X4(ans)&&scoreF(ans)>s.F()+Wg Y6 fullCost(ans)<=B)s.Wu ans),Yj Vj Z2<2.5&&Zv<Tf)solve(s,Tf,Wc,Z2==1.?1.5:2.5);}}};Ze Trellis net;Ys Flow{Zu known Z5[8]={};X5 Q6 Z5={},Lh Z5={}Xc periods=H7 turn=1.,nov=1.,response=1.,switched=-1.;Yu observe(Yw,Za Xq Yb dif=0,add=0,dist=0 Qf Jc=Xv,v=k==H1?N:Z3[W0;Zu&Qq=known[u][v/64],h=Qb(v&63);dif+=v!=Q6[u];add+=!(Qq&h);Qq|=h;dist+=Yz 12,abs(Lh[u]-k));Lh[u]=k;Q6[u]=v;Ve++periods==1)Zd;Za z=dif+.03*N;turn+=.2*(Za(dif)/N-turn);nov+=.2*(add/z-nov)Vl movement=V6 dist/(9.*z)-(1.23-.46*Xq),-.55,.55);response=exp(0.5625*movement)Vl detect=nov;if(switched<0&&Xq<Tc&&Xq>=.18&&detect<0.07){switched=Xq;Tc=Xq;}}}K0;Ys Pivot{Zc mode=1,extent=12,outer=5;Zc every=2048,bias=5;Za heat=.35,Xz=.28;Ys Option{ll Xb;Za Wi;Zc cut,K7,risk,Xp;};Ys List{Option a[16]Xc n,edge;Yu put(Option q Yb j=n++;Y4 j&&a[j-1].Wi<q.Wi)a[j]=a[j-1],--j;a[j]=q;}};Ys Pick{V8 m;Zc mid=0,Xp=H7 Xn=0,Wi=0;};Vg jitter(Za amp,Zr seed,Zc u,W3 amp*shock[((seed^Zr(u*509+v))*0x9e3779b9u)H0];}Yq choose(Yw,Zh Zn&w,Zc h,Un,Za Jn,Za scatter,Zr seed,Pick&ans){List X2[41],Xg[41]Xc sizes[2]={};Vi Wj=Yh*Kh;Zh Yq clean=Qsum+s.G>=1.;V9 f=Z3[h-1],t=Z3[h];Zr base=Zl[f][t]Uf X3=0;X3<2;X3 Hz n=X3?N-h:h;Z4 groups=X3?Xg:X2;Zb Q7=0;Q7<=Yz n-1,extent);Q7 Hz i=X3?h+Q7:h-Q7;Zc u=X3?Us]:Us-1]Zq Wy(u,h-1+X3)>8||(!Q7&&mode==2))Zf Z4&q=groups[sizes[X3]];q.n=0;q.edge=u Zq!Q7)q.put({0,0,h,0,0,0});Y5 Zb Wq=1;Wq<=Yz n-Q7,outer);Wq Hz c=X3?i+Wq:i-Wq;V8 m;V3=X3?h:c;Qx=i;Vz=(X3?c:h)-1 Zq!Y1,m))Xj Zc Xp=w.Vm(s,m,w.Vw(m),[]Wm{Yc}Kt Xp==w.X7 Xu p=c?Z3[c-1]:N,d=c<N?Z3[c]:N;Zr L9=Zl[p][d]+Zl[Us-1]][Us]];Zr Li=X3?Zl[p][t]+Zl[Us-1]][d]:Zl[p][Us]]+Zl[f][d]Xc g=Zc(Li&Xl-Zc(L9&Xl,r=Zc(Li Ji-Zc(L9 Ji;ll money=(Yn[To]T2 H2*(Yx[i]-Yx[V3])-(Yx[To]-Yx H2*(Yn[i]T2[V3]);q.put({money,g*Wj-r*Kq-money*Z2*Xy-Xp*Zw,c,g,r,Xp});Ve q.n)++sizes[X3];}}Xa<sizes[0];a++)Uc<sizes[1];b++H8&x=X2[a];Z4&y=Xg[b]Xc u=x.edge,v=y.edge Zq(u==f&&v==t)||(mode==3&&u!=f&&v!=t))Zf Zr e=Zl[Wf Xc g=Zc(e&Xl-Zc(base&Xl,r=Zc(e Ji-Zc(base Ji Vl Uq=g*Wj-r*Kq+Jn;Za noise=jitter(scatter,seed,Kb Vl Ke-1.e-12;Ya<x.n;i++H8&l=x.a[i]Zq clean&&l.Wi+y.a[0].Wi<cutoff)Xj Y9<y.n;j++H8&z=y.a[j]Zq clean&&l.Wi+z.Wi<cutoff)Xj V8 m;V3=l.cut;Vz=z.cut-1;Qx=Km+1;m.j=Vy;Jd=g+l.K7+z.K7;Jf=r+l.risk+z.risk;Kl=l.Xb+z.Xb;Zc Xp=l.Xp+z.Xp;Za d=Ub,1,Z2)-Zw*Xp;if(d+Jn<=0 Uy X9=d+Jn+noise;if(X9>ans.Wi)ans={m,h,Xp,d,X9},Ke-1.e-12;}}}Zd ans.mid!=0;}Yd apply(Ky,Zh Pick&ans H8&m=ans.m;Zc h=ans.mid;Z4 b=Lt Zq Qx<h)rotate(b+V3,b+Qx,b+h)Zq m.j>h)rotate(b+h,b+m.j,b+To);s.W6(V3,Vz);s.W5;w.Ta(s,m,ans.Xp);}Yq drive(Ky,RNG&r,Za Ue,Un Yb h=1+U0(H1)Zq U5&&U0(8)<bias)h=Yz H1,Tq[U0(U5)]]+1);Pick a;Zr seed=Kc
Zq!choose(s,w,h,Lu,coins[seed&4095]/Ue,heat/Ue,seed,a))Yc apply(s,w,a)Zq!w.X9)Yj Yr}};Yd refreshValues(Yw){Xa<N;++a){BESTV[a]=-1e9;Zb c:X6[a])BESTV[a]=Xi BESTV[a],sv(a,c)*Yh Uu(a,c)-L8*L7[c]);}}Yd mirror(Ky,Zr Zs){mirrored=!mirrored;Qi(O,PIN);Qi(Qg,succ);Qi(L1,L2);Tb(topo.Ym,topo.Ql);Vx Yb l=lo[i];lo[i]=H1-hi[i];hi[i]=H1-l;data0[i]={Zc(O H2,H3};Qi(res[i],L7 H2;xc[i]=0;Y9<i;j++){Qi(SR[i*N+j],SR[j*N+i]);Qi(Lj[W4,Lj[j]H2;Qi(tax[W4,tax[j]H2;Qi(Xd[W4,Xd[j]H2;Qi(dead[W4,dead[j]H2;}}Zb t=0;t<Qm;t Hz a Z5;Wd(a,N,-1);Yf Yb Qw[t]Zq v>=0)a[v]=u;}Ye Y3.Yt[u][t]=a[u];}Y3.indexRows();Z4 flip=[&](Zo&x){Tb(x.p.Ym,x.p.Ql);x.W6(0,H1);};Qi(V1,Uj)Zq Wa.H5){Survival tmp{};tmp.H5=Wa.H5;Wd(tmp.X1,N,-1)Kz Yb b=Wa.X1[a]Zq b>=0)tmp.X1[b]=a,tmp.n[b]=Wa.n[a];}Wa=tmp;Ve K0.periods Yb L9 Z5;Wd(L9,N,N)Kz){L9[K0.Q6[a]]=a;K0.Lh[a]=H1-K0.Lh[a];}copy_n(L9,N,K0.Q6)Kz){K0.known[a][N/64]&=~(Qb(N%64));Uc<a;b++H8&x=K0.known[a][b/64];Z4&y=K0.known[b][a/64]Zq((x>>(b%64))^(y>>(a%64)))&1)x^=Qb(b%64),y^=Qb(a%64);}}}flip(s);flip(K5);w.Wu s)Qf)w.Y7[W0=w.Y7[k]+w.D[k];Ya<Hj;i++)Tb(net.p[i],net.p[i]+N)Xc lower Z5,upper Z5;Yf Yb a=Ka,b=Qj Uf v:Qg[u])a=Xi a,Vy+1);Vk[u])b=Yz b,Vy-1);lower[u]=a;upper[u]=b;}Vi local=.47,dis=.65,Xb=.72;Ye V7(Xd[Wf>-100. Yb i=Km,j=Vy;Z4 penalty=Vo a,Zc k,Zc d Yb Qp=k-(d<k)Vl charge=Za((Yn[k]T2[d])*PIN[a]-(Yx[k]-Yx[d])*O[a])*Xy;Zc Jl=Xi 0,Xi lower[a]-Qp,Qp-upper[a]));Zd Xb*V6 charge,-.4*Td,2.*Td)+dis*Td*Yz 1.,.24*Jl);}Vl fee=Yz penalty(u,j,i),penalty(v,T3,j));Xd[Wf=sv(Kb*Yh-Kx(Kb-.075*Tp-local*(fee+Td*.55*abs(i-j)/N);}Jj;Jx;}Ze V2 archEvery=32,archLen=5;Ze constexpr Za archStart=.29,archHeat=1.3;Jb arch(Ky,RNG&r,Za Ue,Un Jc=U0(N)Zq U5&&U0(3)Ll)u=BADA[U0(U5)]Xc v=Lv[U0(32)]Vp;if(U0(3)Ll&&nr[u]){v=u;u=Ts[U0(Yz nr[v],5))]Wo b=Km+1,c=Vy Zq b+2>c)Lo l=Yz b,1+U0(archLen)),q=Yz N-c,1+U0(archLen)Kt U0(2))l=Uj[u]Zq U0(2))q=V1[v]Xc a=b-l,d=c+q;if(a<0||d>N)Lo lo0=Xi{b+1,Ka-4,V4-5}),hi0=Yz{c-1,Qj+6,Vu+5}Kt hi0<lo0)Yc ll L=Uo,R=Yn[d]T2[c],P=Uv,Q=Yx[d]-Yx[c]Xc V5[d-1],i=a?Z3[a-1]:N,j=d==N?N:Z3[d],f=Z3[b],t=Z3[c-1];Zr add=Zl[i][f]+Zl[t][j]+Zl[Wf;Zr sub=Zl[i][x]+Zl[u][f]+Zl[t][v]+Zl[y][j]Vl temp=archHeat/Ue;Za Z0=0;Pivot::Pick ans;Zb h=lo0;h<=hi0;h Hz k=Z3[h-1],z=Z3[h];Zr A=add+Zl[k][x]+Zl[y][z],B0=sub+Zl[k][z];V8 m;Tt=b;m.j=c;Vz=d-1;Jd=Zc(A&Xl-Zc(B0&Xl;Jf=Zc(A Ji-Zc(B0 Ji;Kl=(Yn[h]T2[b])*P-(Yx[h]-Yx[b])*L+(Yx[c]-Yx[h])*R-(Yn[c]T2[h])*Q;Za K6=coins[Kc&4095]*temp;Za raw=Jd*Yh*Kh-Jf*2.e-6-Kl*Z2*Xy+K6;if(raw+Zw*w.Vw(m)<=Z0)Zf V8 p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;Z4 no=[]Wm{Yc}Xc X2=w.Vm(s,p,w.Vw(p),no)Zq X2==w.X7 Xu Xg=w.Vm(s,p2,w.Vw(p2),no)Zq Xg==w.X7 Uy Xp=Ub,1,Z2)+K6-Zw*(X2+Xg)Zq Xp<=Z0||!Y1,p)||!Y1,p2))Zf Z0=Xp;ans={m,h,X2+Xg,Xp,Xp};Ve!ans.mid)Yc Pivot::apply(s,w,ans)Zq!w.X9)Yj Yr}Ys Drift{J3 lag[32]Z5;Zc at=H7 ema=-1;Za observe(Yw,Zc n,Za goal,Zc Kp,Za Tg,Za Q1 Yb different=0,index=at++%n;Vx Jc=Us],v=Ug(T3);different+=lag[index][u]!=v;lag[index][u]=v;Ve at<=n)Zd 1.;Za ratio=(different+.05*N)/(Kp+.05*N)Vl ref=(N*(1.-exp(-Tg*8192*n*.46/N))+.05*N)/(goal+.05*N)Vl rel=V6 ratio/ref,.35,2.5)Zq ema<0)ema=rel;ema+=.17*(rel-ema);Zd pow(ema,Q1);}}drift;Yd anneal(Zk,X8,Ln,Za heat=Ui,Za mu0=0.0 Y6 heat>.5&&N>=50)K4(Qn+s.G));Vi curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;V9 mode=1,Yy=4,bias=6;Vi Th=2.09,initprice=0.71,pEnd=0.747;scan=2;term=.6;Za qq=1./L5;Jm=29000/(qq*100+.002);U3){xc[i]=0;Y9<N;++j)Lj[W4=Zc(Jm*(qq*sv(i,j)-Kx(i,j)));}Jm*=Xy;Vi live=0.874,kept=1.4,rho=.27,K2=.05;Za ema
=-1;Zc hist Z5;Vx)hist[Us]]=Ug(T3);V9 chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Za&d:shock Qd u=(Zt(1048576)+.5)/1048576.;d=-log(-log(u));}weightR=.9;limitR=.5;pruneR=.7;Td=Up;layers=7;recovery=2.18;nextK=30;stepK=5;Tc=.34;Vi grantW=0.76,gateW=1,radiusW=1.5;V9 freq=8;caution=.6;timeoutR=17;Vi lose=2.52;invK=stepK;if(invK&&N>=50)Ut Vl Xq=0;Vi ramp=lose*1.875,pivot=.018;V9 liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Ya<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP=5;conf=1.5;Q2=.06;rent=.05;Zh Yq adapt=N>=20,Xr=heat>0.5;if(Xr){Qm=Y3.slot=0;Wd(V1,N,1);Wd(Uj,N,1);}Za Vf=0.001+38.0*Yz 0.01,Yh)Vl T0=adapt?Vf*(Xr?0.38:0.135):heat*estimateT0(s,Vb,1)Vl Tend=adapt?Vf*0.055:T0*1e-4;Za Ue=Ui/T0,adj=0.0;long X1=H7 Xz=Zv,invDur=Ui/Xi 1e-9,Z1-Xz);Yj long Ux=0,Vc=0;Zn Hy;Zo peak;Za K9=-Z8;Zc arcs=0 Zj Zh Z4&Qq:succ)arcs+=Zc(Qq Yl);Zh Zr Zs=N<50?0u:(4*arcs<N?6:13);V9 fq=15-mode;if(Zs)initQ(Zs);Yq Jq=Hk&&H9<=B;if(Jq){Wd(Hy.U8,N,4);Hy.Wu s);Hy.U7=Kk Ye if(Ka||Qj!=H1)Hy.U7=Zp}Za control=Ui;Zc Wk=0;Vi extra=(Hk)?initialExtraPrice(s):0.0;Za Zw=0.0,Z2=Ui;Z4 Ti=[&](){Jq=Zp if(!Wz)Zd;Z4 p=Qz(Z3)Zq X4(p)&&Uw<=B)s.Wu p);Y5 s=K5;Wz=0;Yj}Vl Jr=.625;Za Tj=.45;Zc Uq=0,radius=H7 pulse=.32,baseT=Ue,hot=1.;RNG region(291734)Vl wave=.34,wake=0;Zc pairA Z5,pairB Z5,paid Z5,np=0;Z4 clearWave=[&](Y6!Q4)Zd;Ya<np;i Hz a=pairA[i],b=pairB[i];SR[a*N+b]-=Zr(paid H2<<17;Zl[a][b]-=Zr(paid H2<<19;}Q4=Zp np=0;Lz.T1 Kt!Wz)Yj};constexpr Za sens=.92,goalTune=1.1,startLag=.28;V2 tau=15;Ze Pivot dual;RNG pivotRng(Vb.s^0xabb195c18ULL)Zj;;Vc++Y6(Vc&255)Ll Qd t=Zv;tick=1+timeoutR+Zc(Vc>>10)Ly*invDur;Xq=Xo;if(Q4&&(Xo>=wake||Xo>=Tj||Xo>=Jr||Xo>=.965))clearWave(Kt Jq&&!Q4&&Xo>=wave&&Xo<.925&&Xo+.01<Tj&&Xo+.009<Jr){wave=Xo+.036;wake=Xo+.007;Zc amount=V6 Zc(1.8e6/Ue),60,520);Y0=1;k<N;k Hz a=Z3[k-1],b=Xv Zq trust[a]<8||pivotRng.Zy(10)Uy loss=res[a]+L7[b]-sv(W1*Yh+Kx(W1 Zq loss<-.55*Td)Zf pairA[np]=a;pairB[np]=b;paid[np++]=amount;SR[a*N+b]+=Zr(amount)<<17;Zl[a][b]+=Zr(amount)<<19;}Q4=Kk Lz.T1);Ve Jq&&Xo>=Tj&&Xo<.956&&!(Vc&16383)){Tj+=.25;mirror(s,Hy,Zs);K9=-1e20;Z4 invert=[](Z4 Qq Yb Q6 Z5;Wd(Q6,N,-1);Vx)if(Qq[i]>=0)Q6[Qq[i]]=i;copy_n(Q6,N,Qq);};invert(hist);Yk<Yz tau,drift.at);k++)invert(drift.lag[k]);Ve Jq&&Xo>=archStart&&!(Vc&(archEvery-1)))Y9<Xi 1,256/archEvery);j++)Ux+=arch(s,Hy,Vb,Ue,Lu)Zq Jq&&dual.mode&&Xo>=dual.Xz&&Xo<.982&&!(Vc&(dual.every-1))&&dual.drive(s,Hy,pivotRng,Ue,Lu))++Ux;if(Hk&&Xo>=.08+Wa.H5*.15)Wa.Ta(s)Zq Hk&&!(Vc&16383))K0.observe(s,Xo)Zq Hk Y6!Hj&&Xo>=net.Yt){K4(Yh);Jj;}net.save(s,Xo);Ve Hk&&Xo>=Jr&&Xo<.975&&!U2){Jr+=.085;Zo b=K5;Za f=U6;net.solve(b,Z1,Xi 0,Hj-960)Kt U6>f+Wg&&U6-s.F()+Zw*Wz>(Z2-1)*(K5.Xb-H9)*Xy){s=K5;if(Jq){Wz=0;Hy.Wu s);}}Ve N>=20&&(Vc&16383)Ll Y6!Vc||(Vc&Vd==0)Jx;Ve Zs Y6(Vc&8191)Ll)updateCoalitions(s,Vb)Zq Xr&&(Vc&4095)Ll Qd f=s.F(Kt f>K9){peak=s;K9=f;Ve(Vc&Vd==0){Y3.save(peak);K9=-Z8;}Ve(Vc&511)Ll Jc=Je Vc>>8)%N);rerank(s,u);rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,Zs);fillQ((u+1)%N,Zs);Ve Xr)Z2=Ui+initprice*extra*Xi 0.0,Ui-Xo/pEnd);Vj mu0>0.0)Z2=Ui+mu0*Xi 0.0,Ui-1.2*Xo);Ve Jq Qd u=Xo/stopsoft;if(u>=Ui)Ti();Y5{if(Vc&&!Wz)++Wk;if(Vc&&(Vc&8191)Ll){control=V6 control*exp(.10*(CH*.18-Wk/32.0)),.04,4.0);Wk=0 Zq!Hy.U7&&(Vc Vp)Ll)Hy.adjust(s);}Zw=Vf*.075*.25*control*pow(2.0/.075,u*u);}Ve adapt&&Vc&&(Vc&8191)Ll Qd rate=(Ux-X1)/8192.0;Za decay=Zs&&Xr?fade:0.01;Za Tg=Th*(Zs?1.2:Ui)*(Xr?0.019
:0.003)*pow(decay,Xo*(1+curve*(1-Xo))*cooldown)Xc changes=0;Vx Yb&h=hist[Us]],v=Ug(T3);changes+=h!=v;h=v;}Za goal=N*(1-exp(-kept*Tg*8192/N))Vl ratio=changes/(goal+.02)Zq Hk){ratio*=K0.response;if(Xo>=startLag)ratio*=goalTune*drift.observe(s,tau,goal,changes,Tg,sens);Ve ema<0)ema=ratio;ema+=(ratio-ema)*rho;Za step=V6-K2*log(.025+live*ema+(1-live)*rate/(Tg+1e-6)),-.06,.06);adj=V6 adj+step,-1.8,Ui);X1=Ux;}baseT=Ui/(T0*pow(Tend/T0,Xo)*exp(adj)Kt Jq&&Xo>=pulse&&Xo<.94){Uq=U5&&region.Zy(3)?Tq[region.Zy(U5)]]:region.Zy(N);pulse=Xo+.021;radius=Xi 12,N/10);}hot=Jq&&Xo>.32&&Xo<.94?1.+.74*Xi 0.,(pulse-Xo)/.021):1.;}Ue=baseT;Jo=recovery/Ue;V8 m;Za Uk=-1;if(Zs&&Vc%GRate==0 Y6!heatBath(Jw,Ue,Z2,Jq?Zw:0,Uk))Zf}Vj Zs&&(Vb.s>>60)<(Zr)mode Y6!((Vb.s&7)?braid(Jw,Yy,bias):four(Jw,Yy,bias)))Zf}Vj Zs&&Je Vb.s>>60))<mode+fq Y6 Wm(Vb.s>>48&15)<chance Y6!fan(Jw,Ue,Lu*Yz 10,Wz),Uk))Zf}Vj!quick(Jw))Zf}Vj!propose(Jw,Zs)Hn Jq&&hot>1. Qd Th=Yz{abs(V3-Uq),abs(Qx-Uq),abs(Vz-Uq)})<=radius?hot:.91;Ue/=Th;Jo*=Th;if(Uk>=0)Uk*=Th;}Za d=Ub,1,Z2)Zq Jq Yb L9=Hy.Vw(m)Vl Jn=Hx;Z4 rescue=[&](Za bump Y6 Xx||Xq<pivot)Zd;Za grant=Jn*(lose+Xq*Xq*ramp)Zq Xq>=Tc+.01&&d+grant<=bump&&Je Vb.s>>34)&15)<freq Y6 d+grant+radiusW*Td<=bump)Zd;Z4 loss=[&]Y2{if(a<0||b>=N)Zd 0.;Zc V5[b]Lc;Zd res[x]+L7[y]-(e&Xl*Kh*Yh+(e Ji*Kq;}Vl opt=Xi{loss(V3-1,Qx),loss(Vz,V3),loss(Qx-1,To)});grant=gateW*grant+grantW*opt;Ve d+grant>bump&&Y1,m)){W7=Xq>=Tc?layers:0;if(Lk(s,Hy,m,d+Jn,Lu,W7)){++Ux Zq!Wz)Yj}}}Zq d+Jn+Zw*L9<=0){rescue(0);Zf}Z4 U9=Vo x){Zd d+Jn<=Zw*x;}Xc Xp=Hy.Vm(s,m,L9,U9)Zq Xp==Zn::X7||U9(Xp)Y6!Xx&&Xq>=pivot Yb z0=Z3[V3],z1=Z3[Qx]Xc pay=Hy.U7?0:Hy.Xd[V3]*Hy.Xe(z0,V3+To-Qx)+Hy.Xd[Qx]*Hy.Xe(z1,V3);rescue(Zw*(pay-L9));}Zf Ve!(Xx==2?fourPrec(W2:Xx?K3(W2:Y1,m))Y6!Xx&&Zc(Vb.s>>50&15)<liftR&&lift(s,m,Hy,Jn,Lu,Vb)){Ux++Zq!Wz)Yj}Zf Ve!Xx)turn(s,Hy,m,Xp);Y5{Vq;Hy.Ta(s,m,Xp);}}Y5{if(d<0&&d+(Hx)<=0 Hn!Q3(W2)Zf Vq;}Ux++Zq!Wz&&(d>0||Jq||Z2!=Ui)&&H9<=B)Yj}clearWave();Ti();Yj U5=0;}Ze uint16_t J4 Z5 Z5;Vh Vn=0;Yd buildNetEdges(Y6!Hj){Vn=0;Zd;}U3)memset(J4[i],0,sizeof(uint16_t)*N)Uf r=0;r<Hj;++r){Zh X5*Qq=net.p[r];Yk+1<Hm)J4[Qq[k]][Qq[W0]++;}Vn=Hj;}Lm J5 Y2{if(a<0||b<0||a>=N||b>=N||!Vn)Zd 0.0;Zd Yz Ui,Za(J4[a][b])/Vn);}Ys Band{using U64=Zu;Ys Kj{U64 a,b;Kj operator&(Kj x)J9{a&x.a,b&x.b};}Kj operator|(Kj x)J9{a|x.a,b|x.b};}Yu mark(Zc k){(k<64?a:b)|=Qb(k&63);}Yu del(Zc k){(k<64?a:b)&=~(Qb(k&63))Wo Wt()J9 a?Xm(a):64+Xm(b)Wo pop(Y6 a Yb i=Xm(a);a&=a-1;Zd i Wo i=Xm(b)+64;b&=b-1;Zd i;}Yq has(Zc k)J9((k<64?a:b)>>(k&63))&1 Wo Yv()J9 __builtin_popcountll(a)+__builtin_popcountll(b);}operator Yq()J9 a||b;}};Ze Kj Y7(Zc i){Zd{i<64?(Qb i)-1:Hg,i<=64?0ULL:(Qb(i-64))-1};}Ze V2 M=128,H=1<<16,W=1024,K=24;Ys Job{Zc at,to,early,late,Q5,X1,Wq,Z1;ll o,p;Kj Qg,pref;};Ys Line{Kj rem,due;Zc tm,X1;Zr hash;Za Xn;};Ys Ed{Za raw,f;Zr code;Zc src;J3 J6;};Ys Back{J3 father,J6;}Xc Yy=244,degree=15,Jp=112,cap=6;Za W8=1.;Za fee=0.188,noise=.044,alpha0=.24,disp=.12;Zc cutbin[W*(K+8)]Vl margin=.11,bins=126;Za noise0[4096]Vl wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Z5={}Xc tries=5,land=2;Za breadth=1.04,capRange=.6,wide=1.4;Hq>select(Yw,X8 Yb n=Yz{N,126,Jp/2+Zt(Jp)}Kt Qe>=chance Yb Xz=Zt(N-n+1)Zq Zt(5)Ll)Xz=Zt(2)?0:N-n;Wd(brk,N,1);Zd{Xz,Xz+n}Wo Yv=Yz land,(n+10)/11)Vl Ha=Up,cash Z5,Ki Z5;Zc Kr Z5,Uq[2]Xc X2=N,Xg T4 i=1;i<N;i Hz a=Us-1],b=Us]Vl ev=sv(W1*Yh-Kx(W1;cash[i]=(ev-grip*(res[a]+L7[b]))/Ha+mix*(Vn?J5(W1:Wa.strength(W1);Kr[i-1]=i;}cash[0]=.5;Za g
=1.e6;Zc Wt=Zt(N),Xw=Zt(N)Uf r=0;r<tries;r Hz i=1+Zt(H1),a=Us-1]Xc num=Yz J1[a],14)Zq!num Xu u=X6[a][Zt(num)]Xc j=Km Zq!j||abs(j-i)<n/6||abs(j-i)>capRange*N Uy b=cash[i]+cash[j]+(res[a]+L7[u]-sv(a,u)*Yh+Kx(a,u))/Ha;if(b<g)Wt=i,Xw=j,g=b;}Uq[0]=Wt;Uq[1]=Xw;Za fuzz=wobble*(.5+Qe)Vl w=wide*Yz N,Xi n,Zc(n*(1+Qe))))Uf i=1;i<N;++i Yb d=N;Y9<Yv;j++)d=Yz d,abs(i-Uq[j]))Vl z=(d*Yv-.42*n)/w;Za near=z;Ki[i]=near+breadth*cash[i]-fuzz*shock[Va Vp];brk[i-1]=0;}J2(Kr,Kr+n-1,Kr+H1,[&]Y2{Zd Ki[a]<Ki[b];});Yk<n-1;k Hz i=Kr[k];X2=Yz i,X2);Xg=Xi i,Xg);brk[i-1]=1;}X2=Xi 0,X2-1);Xg=Yz N,Xg+1)Zq X2<n/6)X2=0;if(N-Xg<n/6)Xg=N;Zd{X2,Xg}Wo Hb=0,tab[H]={},loc[H],own Z5,Q8[M],Ul;Zr Wi[M]Vl Xn[M][M],share[M],Q2[M],Wj,Ha;ll po[M],pp[M]Xc pi[M];Job J6[M];Ed pool[W*(K+8)];Line X0[W],after[W];Back route[M][W];Band(){RNG gen(212733)Zj Z4&x:Wi)x=gen.Yt();}Za w Y2 Zh{Zi e=Zl[a][b];Zd(e&Xl*Wj-(e Ji*Kq;}Yu prepare(Yw,X8,Zc l,Zc r,Yq Tz){Ha=Up;Wj=Yh*Kh;Zc m=0;Wd(own,N,-1)Uf i=l;i<r;Yb j=T3;Y4 j<r&&!brk[j-1])++j;Job&z=J6[m++];z.at=i;z.to=j;i=j;}Ul=m;if(Tz)Tb(J6,J6+m);po[0]=pp[0]=pi[0]=0;Ya<m;i++H8&z=J6[i]Xc a=z.at,b=z.to;Zc low=0,K9=N;Wn Jc=Xv;own[u]=i;low=Xi low,Ka-k+a);K9=Yz K9,Qj-k+a);}z.Wq=b-a;z.early=Tz?r-K9-z.Wq:low-l;z.late=Tz?r-low-z.Wq:K9-l;z.o=Uo;z.p=Uv Zq Tz)Qi(z.o,z.p);z.Q5=Z3[Tz?b-1:a];z.X1=Z3[Tz?a:b-1];po[T3]=po[i]+z.o;pp[T3]=pp[i]+z.p;pi[T3]=pi[i]+z.Wq;Q8[i]=i;}sort(Q8,Q8+m,Lw){Zd J6[i].late<J6[j].late;});Ya<m;i++)J6[Q8[i]].Z1=i;Zc Vw=l?Z3[l-1]:N,Yt=r<N?Z3[r]:N;J6[m].X1=Tz?Yt:Vw;J6[m].Q5=Tz?Vw:Yt;Z4 arc=[&]Y2{Zd Tz?w(b,a):w(W1;};Xa<=m;a++Jc=J6[a].X1,b=a==m?0:a+1,v=J6[b].Q5;Za z=arc(Kb;Q2[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(Tz?L7[u]-res[v]:res[u]-L7[v]))+alpha0*(Tz?L7[u]:res[u]));}Ya<=m;i++){Job&d=J6[i];d.pref={};d.Qg={}Zq i<m)Y0=d.at;k<d.to;k Hz v=Xv;Zb a:(Tz?succ[v]:Qg[v])H6 own[a]>=0&&own[a]!=i)d.Qg.mark(own[a]);}Za Qh[K]Xc nn=0,ind[K]Xc k=i==m?0:T3;Y9<=m;j++Qd Vm=arc(d.X1,J6[j].Q5)-Q2[j]+share[j?j-1:m]-share[i];Xn[W4=Vm/Ha;if(Vn&&j!=m&&j!=i&&j!=k Qd ns=Tz?J5(J6[j].Q5,d.X1):J5(d.X1,J6[j].Q5)Zq ns>0.01)Vm+=0.12*Ha*ns;Ve j==m||j==i||j==k Uy z=Vm-disp*Ha*(.014*abs(pi[k]-pi[j])+.2*Yz 4,Xi{0,J6[j].early-pi[k],pi[k]-J6[j].late}))Kt nn==degree&&Qh[nn-1]>=z Xu t=Yz nn,degree-1);Y4 t&&Qh[t-1]<z)Qh[t]=Qh[t-1],ind[t]=ind[t-1],--t;Qh[t]=z;ind[t]=j;nn=Yz nn+1,degree);}Y9<nn;j++)d.pref.mark(ind[j]);}}Yu scan(Zk,X8,Zc l,Zc r,Yq Tz,Za Tf){prepare(s,Vb,l,r,Tz)Xc m=Ul;Line*x=X0,*y=after;x[0]={Y7(m),Y7(m),0,m,0,0}Xc n=1,Z0=-1,ix=H7 K9=1.e-12,low=-1.;Zc owner=0,id0=-1;Za ev=fee*Ha*(.4+1.2*Qe),eta=noise*Ha*1.7*Qe Vl inv=W8*Xy/Ha;ev/=Ha;eta/=Ha;Ya<4096;i++)noise0[i]=eta*shock[Va Vp];Yk<m&&n;k++Y6!(k&3)&&Zv>Tf)Xj Zc num=0;Hb++Xc counts[256]={}Vl floor=low-margin;Kj suffix={~Y7(k+1).a&Y7(m).a,~Y7(k+1).b&Y7(m).b};Y9<n;j++H8&t=x[j];Kj a=t.rem;Zc w=Q8[t.due.Wt()],expires=J6[w].late,at=t.tm;if(expires<at Xu v=t.X1;Kj heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Xc gaps=heads.Yv();Kj Ks=(heads|J6[v].pref)&a;Zc base=heads.Wt(Kt base+1<m&&a.has(base+1))Ks.mark(base+1)Zq expires==at)Ks={},Ks.mark(w);Y4 Ks Yb i=Ks.pop();Z4&z=J6[i]Zq z.early>at||z.late<at||(i!=w&&expires<at+z.Wq)||(z.Qg&a)Xu g=gaps+Zc(i&&a.has(i-1))+Zc(a.has(T3))-1;if(g>cap)Zf ll C=0;if(i!=base){Kj b=a&Y7(i);Y4 b Jc=b.Wt()Xc e;if(u<64){U64 Qy=(~b.a)&(Hg<<u)Zq Qy){e=Xm(Qy);b.a&=(Hg<<e)Lr{e=64;b.a=0;}}Y5{U64 Qy=(~b.b)&(Hg<<(u-64));e=64+Xm(Qy);b.b&=(Hg<<(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Za d=t.Xn+Xn[v
][i]-C*inv;Kj tail=a;tail.del(i)Zq tail.a==suffix.a&&tail.b==suffix.b Qd Xb=d+Xn[i][W0 Zq Xb>K9)K9=Xb,Z0=k,owner=j,id0=i;}Zr h=t.hash^Wi[i]Xc b=(h+Wi[i]*13585u)H0;Za fit=d-ev*g+noise0[Va&4095]Zq fit<floor&&n>Yy/2&&h!=0 Xu e;if(tab[b]==Hb&&pool[loc[b]].code==h&&pool[loc[b]].J6==i){e=loc[b]Zq d<=pool[e].raw)Zf counts[cutbin[e]]--Lr tab[b]=Hb,loc[b]=e=num++Xc bin=84+Zc(V6(fit-low)*bins,-84.,171.));counts[bin]++;cutbin[e]=bin;pool[e]={d,fit,h,j,(J3)i};}}Zc cap=Yy,Hc=255;Y4 Hc>0&&cap>counts[Hc])cap-=counts[Hc--]Zq num>=Yy)low+=(Hc-84)/bins;Y5 low=Xi-2.5,low-.2);n=0;Xa<num&&n<Yy;a Hz b=cutbin[a]Zq b<Hc||(b==Hc&&--cap<0)Xu j=n++;Z4&c=pool[a]Xc i=c.J6;Z4&z=J6[i];Z4&t=y[j];t=x[c.src];route[k][j]={(J3)c.src,(J3)i};t.Xn=c.raw;t.rem.del(i);t.due.del(z.Z1);t.tm+=z.Wq;t.X1=i;t.hash=c.code;}Qi(x,y);Ve Z0>=0 Yb ids[M];ids[Z0]=id0;ix=owner;Y0=Z0-1;k>=0;k--H8 z=route[k][ix];ids[k]=z.J6;ix=z.father;}Z4 p=Z3;Zc a=Tz?r-pi[Z0+1]:l;Yk<=Z0;k++H8&z=J6[ids[Tz?Z0-k:k]]Uf j=z.at;j<z.to;j++)p[a++]=Z3[j];Ve!X4(p))Zd;if(Uw>B)W8=Yz 32.,W8*1.35);Y5{W8=Xi 1.,W8*.91)Zq scoreF(p)>s.F()+1.e-12)s.Wu p),Yj}}}Yu apply(Zk,X8,Za Tf){Y4 Zv<Tf H8[l,r]=select(s,Vb)Xc a=r-l;scan(s,Vb,l,l+a,Zt(2),Tf);}}};Yd polish(Zk,Ln){Z7>firstSucc(N),lastPred(N);Yq Hd=Kk Y4 Hd&&Zv<Z1){Hd=Zp Xa<N&&Zv<Z1;a++)Zb Wq=1;Wq<=4;Wq++)Zb dir=0;dir<2;dir++)Zb d=1;d<N;d++){V8 m;Xx=0;if(dir==0){Tt=a+Wq;Vz=Qx+d-1 Lr{Qx=a;Vz=a+Wq-1;V3=a-d;Ve V3<0||Vz>=N||Qx>Vz)Xj Wp Zq Ub,1)>Wg&&Q3(W2){Vq;Hd=Kk}Ve Zv>=Z1)Xj U3 Yb fs=N,lp=-1;Vk[Us]])fs=Yz fs,Vy)Uf u:Qg[Us]])lp=Xi lp,Km);firstSucc[i]=fs;lastPred[i]=lp;}Xa+2<N&&Zv<Z1;++a Yb x=Z3[a],cMax=Yz{H1,hi[x],firstSucc[a]-1})Uf c=a+2;c<=cMax;++c Yb y=Z3[c]Zq lo[y]>a||lastPred[c]>=a)Zf V8 m{};Xx=1;Tt=-1;Vz=c;deltaSwap(W2 Zq Ub,1)>Wg&&L6(W2){Vq;Hd=Kk Xj}}}}Yj}Yd Qk(Zo&W9,Qt&Wh){Zo Qa;Qa.Wu Wh);Yq improves=W9.Xb>B?Qa.Xb<W9.Xb:Qa.Xb<=B&&Qa.F()>W9.F()+Wg;if(improves&&X4(Wh)){W9=Lq(Qa);Yp(W9);}}Yd mergeChains(Zk,X8,Zc X2,Zc Xg,Za He){Ys Chain{Z7>jobs,required;Zg<ll>Wb{0};}Um[2];Z7>color(N,-1),Qh(N,0)Xc X3=0;V9 run=1+Zt(6);Y0=X2;k<Xg;Yb Tf=Yz Xg,k+1+Zt(run))Zj;k<Tf;++k Yb v=Xv;Chain&c=Um[X3];color[v]=X3;c Qc.Kw;Qh[v]=Zc(c Qc Yl);c.Wb.Zm c.Wb.Hh+Jg);}X3^=1;Ve Tu.Xs)Zd;Zb d=0;d<2;++d)Zb v:Um[d]Qc Yb need=0;Vr)if(color[u]==1-d)need=Xi need,Qh[u]);Um[d].required.Zm need);}V9 n0=Um[0]Qc Yl,n1=Tu Yl,Tk=2*(n1+1);Vi Xk=-1e100;Zg<Za>dp((n0+1)*Tk,Xk);Zg<Zr char>Qs(dp Yl,0);V9 Vw=Ug(X2-1),after=Ug(Xg);Vi gainWeight=Qn+s.G);Z4 arc=Vo u,W3 gainWeight*sv(Kb Uu(Kb;};dp[0]=dp[1]=0;Ya<=n0;++i)Y9<=n1;++j Yb Wc=i*Tk+2*j,k=X2+i+j;if(dp[Wc]==Xk&&dp[Wc+1]==Xk Xu prev0=i?Um[0]Qc[i-1]:Vw,prev1=j?Tu[j-1]:Vw;ll ctx=L0+Yn[X2]+Um[0].Wb[i]+Um[1].Wb[j]Uf d=0;d<2;++d Yb h=d?j:i,other=d?i:j;Zh Chain&c=Um[d]Zq h==Zc(c Qc Yl)||c.required[h]>other Xu v=c Qc[h]Zq k<V4||k>Vu Uy f0=dp[Wc]+arc(prev0,v),f1=dp[Wc+1]+arc(prev1,v)Xc dest=d?Wc+3:Wc+Tk;dp[Lp=Xi f0,f1)-He*Za(ctx*Ua)/B;Qs[Lp=f1>f0;}}Zc i=n0,j=n1,off=i*Tk+2*j;Zc d=dp[off+1]+arc(Tu.Hh,after)>dp[off]+arc(Um[0]Qc.Hh,after);Z7>p=Z3;Y0=Xg-1;k>=X2;--k Yb Q6=Qs[i*Tk+2*j+d];Hl=d?Tu[--j]:Um[0]Qc[--i];d=Q6;}Qk(s,p);}Yd Hf(Zk,X8,Zc Yy,Zc maxRun,Za He,Ln){Ys Unit{Zc begin,end,earliest,latest;ll Wb,Z2;};Zg<Unit>Ul;Z7>owner(N);Xa<N;Yb b=Yz N,a+1+Zt(maxRun));Unit u{a,b,0,N,Uo,Uv}Uf h=a;h<b;++h Yb v=Z3[h];owner[v]=Ul Yl;u.earliest=Xi u.earliest,V4-(h-a));u.latest=Yz u.latest,Vu-(h-a));}Ul.Zm u);a=b;}V9 n=Ul Yl;Yy=Yz Yy,n);V9 masks=1<<(Yy-1),Jp=2*Yy,Ws=masks*Jp;Vi Xk=-1e100;Z7>needed
(n*Yy,0)Uf X0=0;X0<n;++X0)Zb t=0;t<Yy&&X0+t<n;++t){Zh Unit&u=Ul[X0+t]Uf h=u.begin;h<u.end;++h)Zb p:Qg[Z3[h]]Yb idx=owner[p]Zq idx>=X0&&idx!=X0+t)needed[X0*Yy+t]|=1<<(idx-X0);}}Vi Wj=Qn+s.G);Zg<Za>link(n*(4*Yy+1));Xa<n;++a)Zb b=Xi 0,a-2*Yy);b<Yz n,a+2*Yy+1);++b Yb x=Z3[Ul[a].end-1],y=Z3[Ul[b].begin];link[a*(4*Yy+1)+2*Yy+b-a]=Wj*sv(x,y)Uu(x,y);}Zg<Za>dp(Ws,Xk),Yt(Ws);Zg<Zr J3>back((n+1)*Ws);Z7>Yv(masks),advance(1<<Yy)Uf m=1;m<masks;++m)Yv[m]=Yv[m>>1]+(m&1)Uf m=1;m<(1<<Yy);++m)advance[m]=(m&1)?1+advance[m>>1]:0;dp[Yy-1]T4 Q9=0;Q9<n;++Q9 Y6(Q9&7)Ll&&Zv>=Z1)Zd;fill(Yt.Ym,Yt.Ql,Xk)Uf m=0;m<masks;++m Yb X0=Q9-Yv[m]Zq X0<0||X0>=n Xu Ja=m<<1;if(n-X0<Yy&&(Ja>>(n-X0))Xu Qp=Ul[X0].begin;ll ctx=L0+Yn[Qp]Uf Qy=Ja;Qy;Qy&=Qy-1){Zh Z4&u=Ul[X0+Ur(Qy)];Qp+=u.end-u.begin;ctx+=u.Wb Wo Js=((1<<Yz Yy,n-X0))-1)&~Ja Zj;Js;Js&=Js-1 Yb t=Ur(Js),b=X0+t Zq(needed[X0*Yy+t]&~Ja)||Qp<Ul[b].earliest||Qp>Ul[b].latest Xu combined=Ja|(1<<t),Q7=advance[combined],dest=(combined>>(Q7+1))*Jp+Yy+t-Q7;Za Z0=Xk;Zc Q2 T4 z=0;z<Jp;++z Qd Ki=dp[m*Jp+z]Zq Ki==Xk Xu a=X0+z-Yy;if(a>=0)Ki+=link[a*(4*Yy+1)+2*Yy+b-a]Zq Ki>Z0){Z0=Ki;Q2=m*Jp+z;}Ve Z0==Xk)Zf Z0-=He*Za(ctx*Ul[b].Z2)/B;if(Z0>Yt[Lp){Yt[Lp=Z0;back[(Q9+1)*Ws+Lp=Q2;}}}dp.Qi(Yt)Wo z=max_element(dp.Ym,dp.Ym+Jp)-dp.Ym Zq dp[z]==Xk)Zd;Z7>p(N)Xc end=N;Zb Q9=n;Q9>0;--Q9 Yb X0=Q9-Yv[z/Jp],idx=X0+z%Jp-Yy;Zh Z4&u=Ul[idx];end-=u.end-u.begin;copy(Lt+u.begin,Lt+u.end,p.Ym+end);z=back[Q9*Ws+z];}Qk(s,p);}Yd exactBudget(Zk Y6 N>18||H9<=B)Zd;V9 size=1<<N;Zg<ll>ctx(size,L0),Z0(size,B+1);Zg<Zr char>Qs(size);Z7>need(N,0);Ww)Zb p:Qg[v])need[v]|=1<<p;Z0[0]T4 Vs=0;Vs<size;++Vs Y6 Vs)ctx[Vs]=ctx[Vs&(Vs-1)]+O[Ur(Vs)]Zq Z0[Vs]>B Xu Qp=__builtin_popcount(Vs)Uf X2=(size-1)^Vs;X2;X2&=X2-1 Yb v=Ur(X2)Zq(need[v]&~Vs)||Qp<V4||Qp>Vu)Zf ll Xb=Z0[Vs]+ctx[Vs]*Ua+Jg*POUT[v]Xc dest=Vs|(1<<v)Zq Xb<Z0[Lp){Z0[Lp=Xb;Qs[Lp=v;}}Ve Z0.Hh<=B){Z7>p(N)Xc Vs=size-1;Y0=H1;k>=0;--k){Hl=Qs[Vs];Vs^=1<<Hl;}s.Wu p);Yj}}Jb smallSearch(Zk,Ln){Z7>Wh(N),need(N);Ww)Vr)need[v]|=1<<u;Zr visits=0;Yq stopped=Zp Z4 dfs=[&](Z4&&self,Zc k,Zc Vs,ll ctx,ll Xb,Za g,Za e)->Yu{if((++visits&4095)Ll&&Zv>=Z1)stopped=Kk if(stopped||Xb>B)Zd;if(k==N Qd f=logq(g)-Za(Xb)/B-0.002*e;if(f>U6){s.Wu Wh);Yj}Zd;}Ww H6!(Vs&(1<<v))&&Vu<k)Zd;Ww Y6(Vs&(1<<v))||(need[v]&~Vs)||V4>k Xu X1=k?Wh[k-1]:-1;Wh[k]=v;self(self,k+1,Vs|(1<<v),ctx+Jg,Xb+Ua*ctx+POUT[v]*Jg,g+sv(X1,v),e+rv(X1,v));}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;}Yd exactWindowDP(Zk,Ln Y6 Zv>=Z1)Zd;Zg<Z7>>C(N+1);Zg<ll>forcedO(N+1,L0)Xc maxC=0;Yk<=Hm){Ww Y6 Vu<k)forcedO[k]+=Jg;Vj V4<k&&Vu>=k)C[k].Kw;}maxC=Xi maxC,Wm C[k]Yl)Zq maxC>20)Zd;}Zg<Z7>>bitOf(N+1,Z7>(N,-1));Yk<=Hm)Uc<Wm C[k]Yl;++b)Hp[C[k][b]]=b;Z4 solveLinear=[&](Za Wj,Za Z2)->Z7>{Ys St{Zi Vs;X5 X1;Za Ki;Zc Qs;};Zg<Zg<pair<X5,X5>>>K8(N+1);Zg<Zg<St>>lay(2);lay[0].Zm{0u,-1,0.0,-1});V2 HSIZE=1<<20,MAX_ST=24000;Zg<Zu>hkey(HSIZE,Hg);Z7>hval(HSIZE,-1),Tl;Tl.reserve(16384);Yk<Hm Y6(k&7)Ll&&Zv>=Z1)Zd{}Xc mustBitMask=0,Jt=-1;Z7>elig;Ww)if(V4<=k&&Vu>=k){elig.Kw Zq Vu==k Y6 Hp[v]>=0)mustBitMask|=1<<Hp[v];Y5 Jt=v;}}Zc szK=Wm C[k]Yl,nextBit[22];Uc<szK;++b)nextBit[b]=bitOf[W0[C[k][b]];Ys EI{Zc v,ob,nb;Zi preq;};Zg<EI>einf;Zb v:elig){Yq blk=Zp Zi preq=0;Vr Y6 Qj<k Xu bu=Hp[u]Zq bu>=0)preq|=1u<<bu;Y5{blk=Kk Xj}Ve!blk)einf.Zm{v,Hp[v],bitOf[W0[v],preq});}Z4&curL=lay[k&1];Z4&Ju=lay[!(k&1)];Ju.clear()Uf Qp:Tl){hkey[Qp]=Hg;hval[Qp]=-1;}Tl.clear()Uf si=0;si<Wm curL Yl;++si){Zh St&st=curL[si];Zi missM=Kv mustBitMask&~st.Vs;Zc nMiss=__builtin_popcount
(missM)+(Jt>=0?1:0)Zq nMiss>1)Zf ll ctx=forcedO[k];Zi mm=st.Vs,proj=0;Y4 mm Yb b=Ur(mm);mm&=mm-1;ctx+=O[C[k][b]]Xc nb=nextBit[b]Zq nb>=0)proj|=1u<<nb;}for(Zh Z4&ei:einf Yb v=ei.v;if(ei.ob>=0&&((st.Vs>>ei.ob)&1u)Hn nMiss==1 Y6 Jt>=0 Y6 v!=Jt)Zf}Vj ei.ob<0||!((missM>>ei.ob)&1u))Zf Ve(ei.preq&~st.Vs)!=0)Zf Zi nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Vl lk=st.X1>=0?(Wj*sv(st.X1,v)Uu(st.X1,v)):0.0;Za nv=st.Ki+lk-Z2*Za(ctx*Ua+Jg*POUT[v])*Xy;Zu Wi=((Zu)nm<<10)|(Zu)(v+1)Xc h=Je Wi*0x9e3779b97f4a7c15ULL)>>(64-20));Y4 hkey[h]!=Hg&&hkey[h]!=Wi)h=(h+1)&(HSIZE-1)Zq hkey[h]==Hg){hkey[h]=Wi;hval[h]=Wm Ju Yl;Tl.Zm h);Ju.Zm{nm,(X5)v,nv,si})Lr{Zc ix=hval[h]Zq nv>Ju[ix].Ki){Ju[ix].Ki=nv;Ju[ix].Qs=si;}}}Ve Ju.Xs)Zd{}Zq Ju Yl>MAX_ST){J2(Ju.Ym,Ju.Ym+MAX_ST,Ju.Ql,[](Zh St&a,Zh St&b){Zd a.Ki>b.Ki;});Ju.U4(MAX_ST);}K8[W0.reserve(Ju Yl)Zj Z4&v:Ju)K8[W0.emplace_back(v.X1,v.Qs);}Z4&fin=lay[N&1]Zq fin.Xs)Zd{}Xc bi T4 i=1;i<Wm fin Yl;++i)if(fin[i].Ki>fin[bi].Ki)bi=i;Z7>ord(N)Xc ci=bi;Y0=N;k>=1;--k){ord[k-1]=K8[k][ci].Wt;ci=K8[k][ci].Xw;}Zd ord;}Vl Z2=Ui;Zb it=0;it<5&&Zv<Z1;++it Qd Wj=Qn+(U2?s.G:K5.G));Z4 p=solveLinear(Wj,Z2)Zq p.Xs)Xj ll c=Uw Vl prevBest=U6;Qk(s,p)Zq c>B)Z2=Yz 1e6,Z2*2.5+0.5);Vj Z2>Ui)Z2=Xi Ui,0.5*(Ui+Z2));Vj it>=1&&fabs(U6-prevBest)<Wg)Xj}}Zc main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Vi TL=atof(envs("ROUTE_TL","4.75"));RNG Vb(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);readAll();N=Wm Xt;L0=Xt;B=Xt;Qv.U4(N);O.U4(N);PIN.U4(N);POUT.U4(N);Qsum=0;Vx){Qv[i]=readReal();O[i]=Xt;PIN[i]=Xt;POUT[i]=Xt;Qsum+=Qv[i];anchorCost+=PIN[i]*L0+O[i]*POUT[i];}SR.assign(Zx)N*N,0)Kd<Zx)N*N;i++)SR[i]=Yz readMilli(),100000u)Kd<Zx)N*N;i++)SR[i]|=Yz readMilli(),1000u)<<17;Zc M=Wm Xt;succ.Wx,{});Qg.Wx,{})Uf e=0;e<M;e++Jc=Wm Xt-1,v=Wm Xt-1;succ[u].Kw;Qg[v].Zm u);}lo.U4(N);hi.U4(N);Vx){lo[i]=Wm Xt-1;hi[i]=Wm Xt-1;}U=Qsum+100.0*(H1);Xy=Ui/(Za)B;propagateWindows();Vx)data0[i]={Zc(O H2,H3}Vl maxRowS=0 Kz Qd m=0;Uc<N;b++)m=Xi m,sv(W1);maxRowS+=m;}L5=Xi Ui,Qsum+0.7*maxRowS);toll=.15;slotPrices();K4(Ui/L5);Uz;Zg<pair<string,Z7>>>Q0;Z7>edf=Ku[](Zc,W3 Vv(v);}Kt edf.Xs||!X4(edf)){V0 none(N,0);edf.clear();edfFrom(none,0,&edf);}Q0.Zm{"edf",edf}Kt N>1)Q0.Zm{"sidney",Qz(sidneyOrder(Yz TL*0.14,Zv+0.55)))}Kt N>1)Q0.Zm{"nn",Ku[](Zc X1,W3 X1<0?1e-9*Vv(v):wEdge(X1,v);})})Vl Qr=0;if(N>1&&N<=600)Q0.Zm{"cc",Qz(cycleCoverPath(Qr))}Kt N>10)jointSeeds(Q0,Vb,TL*0.13);Zo Jh;Yq have=Zp Za bestSeedF=-Z8;ll We=numeric_limits<ll>::Xi)Zj Z4&[name,p]:Q0 Y6!X4(p))Zf ll c=Uw Vl f=scoreF(p);Yq better=!have||(c<=B&&(We>B||f>bestSeedF))||(c>B&&We>B&&c<We)Zq better){Jh.Wu p);have=Kk bestSeedF=f;We=c;}Ve!have Y6!X4(edf))Zd 1;Jh.Wu edf);}Yp(Jh);Yq exact=N<=10&&smallSearch(Jh,TL*0.8)Zq N>=2&&!exact){exactBudget(Jh);exactWindowDP(Jh,Yz TL*0.25,Zv+0.45)Kt Jh.Xb>B){Hf(Jh,Vb,7,1,1e10,TL*0.2)Uf Jk=0;Jk<8&&Jh.Xb>B&&Zv<TL*0.18;++Jk)mergeChains(Jh,Vb,0,N,1e6)Uf restart=0;Jh.Xb>B&&Zv<TL*0.96;++restart){Zo Tm=Jh;if(restart%3==1){Zh Z4&p=Q0[Zt(Q0 Yl)].Xw;if(X4(p))Tm.Wu p);}budgetPhase(Tm,Vb,Yz TL*0.96,Zv+TL*0.065)Kt Tm.Xb<Jh.Xb)Jh=Lq(Tm)Zq Jh.Xb>B)Hf(Jh,Vb,7,1+Zt(5),1e10,TL*0.96);}}Yp(Jh);{Zc mobility=0;U3)mobility+=hi[i]-lo[i]Vl cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;anneal(Jh,Vb,TL*(N<50?.962:cutoff),.7);Jh=U2?Jh:K5;if(N>=50&&!U2 Qd tm=Zv Zq Hj)net.solve(Jh,Yz TL*.945,tm+TL*0.05));buildNetEdges()Vl preBF=U6;Ze Band w;w.apply(Jh,Vb,TL*.98)Zq Hj&&U6>preBF+
Wg&&Zv<TL*.990){Jh=K5;net.solve(Jh,Yz TL*.992,Zv+TL*0.015),Xi 0,Hj-960));}}}Zo s=U2?Jh:K5;polish(s,TL*0.994)Zq!U2&&Zv<TL){s=K5;polish(s,TL);}}Qt&out=U2?Jh.p:K5.p;string buf Qf){buf+=to_string(out[mirrored?H1-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;}
