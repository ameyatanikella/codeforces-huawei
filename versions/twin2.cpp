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
#define Wf key
#define Wg carry
#define Wh slope
#define Wi feasibleSamples
#define Wj Z6 Yq
#define Wk (Zc)
#define Wl Yz=a;k<b;k++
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
#define Qm Ui/Xj Ui,Qsum
#define Qn memcpy
#define Qo pos
#define Qp row
#define Qq coverBound
#define Qr parent
#define Qs Zh Z7>
#define Qt ;memmove(p
#define Qu v=Y3.Yt[u]
#define Qw cutoff=Xj 0.,ans.Wf-noise)-center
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
#define Jj alternatives(s);Ux;initQ(Zs);Ur
#define Jk pass
#define Jl gap
#define Jm edgeScale
#define Jn coin
#define Jo span
#define Jp nextMerge
#define Jq available
#define Jr mustFresh
#define Js nxtL
#define Jt Z3.data()
#define Ju s,Vb,m
#define Jv refreshValues(s);refreshBad(s)
#define Jw v=0;Y4 Xf v=v*10
#define Jx x=Z3[p1],y=Z3[p2
#define Jy Yh Xh=m.j,d=V2+1
#define Jz PREFN
#define J0 nth_element
#define J1 short
#define J2 netEdgeFreq
#define J3 netStrength
#define J4 job
#define J5 Ze Z7
#define J6 Zh Yh
#define J7 Zh{Zd
#define J8 lo[u]
#define J9 u,v)
#define Ka r.Yt()
#define Kb Zj Zy i=0;i
#define Kc ;Zh Zi M=0x1FFFFu;Jc=Jd n1&M)
#define Kd 56&15)<activeP&&na)u=active[(
#define Ke .001
#define Kf val
#define Kg Mask
#define Kh true;
#define Ki m.dC
#define Kj Yi[u]
#define Kk y==x||y==x+1)Yc
#define Kl Y2{Zd(a<0||b<0)
#define Km changed
#define Kn .000002
#define Ko ranking
#define Kp choices
#define Kq scheduleBy(
#define Kr (Zi)
#define Ks Zm v)
#define Kt .002*rv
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
#define K7 generation
#define K8 minbin
#define K9 improved
#define Ha costWeight
#define Hb frontierSearch
#define Hc ~0ULL
#define Hd back()
#define He template<class
#define Hf net.n
#define Hg Xq&&Zs
#define Hh p[k]
#define Hi N;++k
#define Hj crossed[u]
#define Hk bitOf[k]
#define Hl pair<Zc,Zc
#define Hm temp+(b-a)
#define Hn Yb p1=V6,p2=V2
#define Ho V8 m Zr!propose(Ju)Ud d=Ub
#define Hp Za)Gi*0.001;E=(Za)Ei*0.001
#define Hq ;Je=Jd n1 Vt+(n2 Vt+(n3 Vt
#define Hr Je+=Jd t Vt+(z Vt)-Jd l Vt
#define Hs Wg>=0?Wg:coins[Va&4095]/Uv
#define Ht win
#define Hu )Zr
#define Hv ++Yb
#define Hw >>16
#define Hx N-1
#define Hy syncGE()
#define Hz [i])
#define H0 (branch?Xv:Zz)
#define H1 seen
#define H2 soft
#define H3 Zc(PIN Hz,X5(lo Hz,X5(hi Hz
#define H4 )if(
#define H5 ){Z4
#define H6 s.Xb
#define H7 ]Zr v<0)Yc
#define H8 Yw,RNG&r,V8&m
#define H9 ;Zi e=Zl[x][y]
#define La J6 Xh=V2,lenA=b-a,lenB=c
#define Lb j Hv w=Xj 0,Xj LOK[j]-sh
#define Lc ANC_W
#define Ld indeg
#define Le place
#define Lf fresh
#define Lg merit
#define Lh extension
#define Li chainStep
#define Lj ==0
#define Lk Z6 Za
#define Ll Za Z1
#define Lm Yc Zc
#define Ln dest]
#define Lo std::move
#define Lp ;}Y5
#define Lq refresh(s
#define Lr Z3.Ym
#define Ls Z2,Zw
#define Lt tableQ[u]
#define Lu Xx i,Zc j
#define Lv -Jd o1 Vt+(o2 Vt+(o3 Vt
#define Lw Zr t>Z1)Xi Za Vc=(t-Xz)
#define Lx fullGEi(Z3,s.Gi,s.Ei);s
#define Ly PIN
#define Lz ANC_BS
#define L1 DESC_BS
#define L2 placed
#define L3 listSchedule
#define L4 QG_EST
#define L5 feasibleSwap
#define L6 bid
#define L7 gammaX
#define L8 old
#define L9 update
#define Ta reverse
#define Tb origin
#define Tc scal
#define Td retried
#define Te stop
#define Tf target
#define Tg closeWindows
#define Th reflect
Ys RNG{Zu s;explicit RNG(Zu x):s(x?x:88172645463325252ULL){}Zu Yt(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Za uni(){Zd(Yt()>>11)*(Ui/9007199254740992.0)Wm Z0(Zc n){Zd Wk(((Yt()Wu*(Zu)Kr n)Wu;}};Ze Zh char*envs(Zh char*k,Zh char*d){Zh char*v=getenv(k);Zd v?v:d;}Ze Vz IN;Ze Zy IP=0;Yd readAll(){IN.U2(1<<22);Zy Wo=0 Zj;;Y6 Wo==IN Yl)IN.U2(IN Yl*2);Zy r=fread(IN.data()+Wo,1,IN Yl-Wo,stdin)Zr r==0)Xi Wo+=r;}IN.U2(Wo);IN.Zm 0);}Yd skipWs(){Y4 IN[IP]&&(Uz' '||Uz'\n'||Uz'\r'||Uz'\t'||Uz'\v'||Uz'\f'))IP++;}Ze ll Xs{skipWs();ll Jw+Ue;Zd v;}Ze Zi readMilli(){skipWs();Zi Jw+Kr Ue;v*=1000;if(Uz'.'){IP++;Zi Vg=100;Y4 Xf{v+=Vg*Kr Ue;Vg/=10;}}Zd v;}Vh readReal(){skipWs()Vo Jw+Ue Zr Uz'.'){IP++Vo f=0.1;Y4 Xf{v+=Ue*f;f*=0.1;}}Zd v;}Vi N;Ze ll L0,B;Ze Zg<Za>Qv;Ze Zg<ll>O,Ly,POUT;Ze Zg<Zi>SR;Ze Zg<Z7>>succ,Qe;J5>lo,hi;Vh Qsum,U;Z6 Zi sr Kl?0u:SR[Zx)a*N+b];}Lk sv Kl?0.0:(Za)(SR[Zx)a*N+b]&0x1FFFFu)*0.001;}Lk rv Kl?0.0:(Za)(SR[Zx)a*N+b]Vt*0.001;}Lk logq(Za G){Zd U==0?0.0:log(Xj Qsum+G,Wd));}Vh Xy=Ui;Lk dlogqFast(Za G,Za invQG,Za dG Y6 U==0)Zd 0.0;if(invQG>Ui||Qsum+G+dG<Ui)Zd logq(G+dG)-logq(G)Vo x=dG*invQG;if(x>=0.05||x<=-0.05)Zd logq(G+dG)-logq(G);Zd x*(Ui-x*(0.5-x*(Ui/3.0-x*0.25)));}Lk fastAccept(Za z Qh zc=z>-20.0?z:-20.0;zc=zc<0.0?zc:0.0;int32_t Qx=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Qn(&r,&Qx,sizeof r)Vo v=z>-20.0?(Za)r:0.0;Zd z>=0.0?Ui:v;}Ja mirrored;Ze ll anchorCost;Ze ll fullCost(Qs&p){ll ctx=0,c=anchorCost;Zb a:p){c+=Ly[a]*ctx;ctx+=O[a];}Zd c;}Yd fullGEi(Qs&p,ll&Gi,ll&Ei){Gi=Ei=0;Yk+1<N;k++){Zi v=SR[Zx)Hh*N+p[Wz];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Yd fullGE(Qs&p,Za&G,Za&E){ll Gi,Ei;fullGEi(p,Gi,Ei);G=(Hp;}Vh scoreF(Qs&p Qh G,E;fullGE(p,G,E);Zd logq(G)-(Za)Uu/(Za)B-0.002*E;}Ja X4(Qs&p Y6(Zc)p Yl!=N)Yc Z7>Qo(N,-1)Qd Y6 Hh<0||Hh>=N||Qo[Hh]!=-1)Yc Qo[Hh]=k;}Ye{if(Qo[u]<J8||Qo[u]>Qi)Yc Vl[u]H4 Qo[u]>=Qo[v])Yc}Yr}Ys Data{Zc o,p;X5 e,l;};Ze Data data0 Z5;J5>topo;Vi Lc=0;Ze Zg<Zu>Lz,L1;Wj isAnc Y2{Zd(Lz[Zx)a*Lc+(b>>6)]>>(b&63))&1ULL;}Wj hasInter Y2{Zh Zu*da=&L1[Zx)a*Lc],*ab=&Lz[Zx)b*Lc]Uf w=0;w<Lc;++w)if(da[w]&ab[w])Yr Yc}Wj canBeAdj Y2{Zd a!=b&&!isAnc(W0&&Xj lo[a]+1,lo[b])<=Y0 hi[a]+1,hi[b])&&!hasInter(W0;}Yd propagateWindows(){Z7>Ld(N,0);Ye Vl[u])Ld[v]++;topo.clear();Z7>st;Ye if(!Ld[u])st.Zm u);Y4!st.Xr Jb=st.Hd;st.pop_back();topo.Zm u);Vl[u]H4--Ld[v]Lj)st.Ks Wm W=(N+63)/64;Lc=W;Zg<Zu>desc(Zx)N*W,0),anc(Zx)N*W,0)Uf i=Hx;i>=0;i--Jb=topo[i];Vl[u]){desc[Zx)u*W+v/64]|=Qa(v%64)Uf w=0;w<W;w++)desc[Zx)u*W+w]|=desc[Zx)v*W+w];}}Vx Yb v=topo[i];Vr){anc[Zx)v*W+u/64]|=Qa(u%64)Uf w=0;w<W;w++)anc[Zx)v*W+w]|=anc[Zx)u*W+w];}}Lz=anc;L1=desc;Z4 members=[&](Zh Zg<Zu>&bs,Zc u){Z7>out;Zb w=0;w<W;w++){Zu x=bs[Zx)u*W+w];Y4 x Yb b=Xm(x);out.Zm w*64+b);x&=x-1;}}Zd out;}Uf round=0;round<4;round++){Yq Km=Zp Zb i=Hx;i>=0;i--Jb=topo[i];Z7>d=members(desc,u)Zr d.Xr)Zf Z7>hs;Zb v:d)hs.Zm Vu);sort(hs.Ym,hs.Qk)Xc Zz=Qi Zj Zy k=0;k<hs Yl;k++)Zz=Y0 Zz,hs[k]-Wk(k+1)Hu Zz<Qi){Qi=Zz;Km=Kh}}Vx Yb v=topo[i];Z7>a=members(anc,v)Zr a.Xr)Zf Z7>ls;Zb u:a)ls.Zm J8);sort(ls.rbegin(),ls.rend())Xc Zz=V3 Zj Zy k=0;k<ls Yl;k++)Zz=Xj Zz,ls[k]+Wk(k+1)Hu Zz>V3){V3=Zz;Km=Kh}Vf!Km)Xi}}Ja edfFrom(Zh Vz&L2,Zc Xz,Z7>*out=nullptr){Z7>Ld(N,0);Ye if(!L2[u])Vl[u])Ld[v]++;Zg<Z7>>bucket(N+1);priority_queue<Hl>,Zg<Hl>>,greater<Hl>>>ready;Z4 release=Xx v,Zc k Y6 V3<=k)ready.push({Vu,v});Y5 bucket[V3].Ks;};Ye if(!L2[u]&&Ld[u]Lj)release(u,Xz);Yz=Xz;k<N;k++){Zb v:bucket[k])ready.push({Vu,v});bucket[k].clear(Hu ready.Xr)Yc Z4
[h,v]=ready.top();ready.pop(Hu h<k)Yc if(out)out->Ks Uf w:succ[v]H4--Ld[w]Lj)release(w,k+1);}Yr}He Priority,class OnPick>J5>L3(Priority priority,OnPick onPick){Z7>incoming(N),due(N),We;Vz L2(N);Wv){incoming[v]=Qe[v]Yl;++due[Vu];}Yk<Hi Yb Yv=0,cut=k Zj;cut<N;++cut){Yv+=due[cut]Zr Yv>=cut-k+1)Xi}Zc Zz=-1,X1=k?We.Hd:-1;Za Xn=-Z8;Wv Y6 L2[v]||incoming[v]||V3>k||Vu>cut||Vu<k Ud x=priority(X1,v)Zr x>Xn){Zz=v;Xn=x;}Vf Zz<0)Zd{};We.Zm Zz);L2[Zz]=1;--due[hi[Zz]];Vl[Zz])--incoming[v];onPick(Zz);}Zd We;}J5>Kq Zh function<Za(Zc,Zc)>&priority){Zd L3(priority,[]Wk{});}J5>Qy(Qs&desired){Z7>Qf(N)Qd)Qf[desired[k]]=k;Zd Kq Xx,W2-(Za)Qf[v];});}Vh L4=Ui;Lk wEdge Y2{Zd sv(W0-0.002*L4*rv(W0;}Vh Vv(W2 Jg==0?1e18:(Za)Ua/(Za)Jg;}Ys Dinic{Ys E{Zc to;Za cap;Zc rev;};Zg<Zg<E>>g;Z7>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Yu add(Zc a,Zc b,Za c){g[a].Zm{b,c,Wk g[b]Yl});g[b].Zm{a,0,Wk g[a]Yl-1});}Yq bfs(Zc s,Zc t){fill(lvl.Ym,lvl.Qk,-1);lvl[s]=0;Z7>q{s}Kb<q Yl;i++)for(Z4&e:g[q[i]]H4 e.cap>Wd&&lvl[e.to]<0){lvl[e.to]=lvl[q[i]]+1;q.Zm e.to);}Zd lvl[t]>=0;}Za dfs(Zc v,Zc t,Za f Y6 v==t)Zd f;Zb&i=it[v];i<Wk g[v]Yl;i++){E&e=g[v][i]Zr e.cap>Wd&&lvl[e.to]==lvl[v]+1 Qh d=dfs(e.to,t,Y0 f,e.cap)Hu d>Wd){e.cap-=d;g[e.to][e.rev].cap+=d;Zd d;}}}Zd 0;}Za Kw(Zc s,Zc t Qh f=0;Y4 bfs(s,t)){fill(it.Ym,it.Qk,0);Y4 Za d=dfs(s,t,1e300))f+=d;}Zd f;}Vz sourceSide(Zc s){Vz H1(g Yl,0);Z7>q{s};H1[s]=1 Kb<q Yl;i++)for(Z4&e:g[q[i]]H4 e.cap>Wd&&!H1[e.to]){H1[e.to]=1;q.Zm e.to);}Zd H1;}};J5>smithWithin(Zh Vz&inSet){Z7>X2(N,0);V7(inSet[v])Vr)if(inSet[u])X2[v]++;priority_queue<pair<Za,Zc>>pq;V7(inSet[v]&&!X2[v])pq.push({Vv(v),-v});Z7>out;Y4!pq.Xr Yb v=-pq.top().Xv;pq.pop();out.Ks Uf w:succ[v]H4 inSet[w]&&--X2[w]Lj)pq.push({Vv(w),-w});}Zd out;}J5>sidneyOrder(Ll){Vz rem(N,1)Xc Kx=N;Z7>out;Y4 Kx>0&&Zv<Z1){Z7>avail;V7(rem[v]){Yq ok=Kh Vr)if(rem[u]){ok=Zp Xi}if(ok)avail.Ks Wm zero=-1;Zb v:avail)if(Jg==0){zero=v;Xi}if(zero>=0){out.Zm zero);rem[zero]=0;Kx--;Zf}Zc bestV=avail[0]Uf v:avail)if(Vv(v)>Vv(bestV))bestV=v;Vz A(N,0);A[bestV]=1;Za Ky=Vv(bestV),Vg=1;V7(rem[v])Vg+=Ua+Ky*Jg Uf iter=0;iter<40;iter Hv s=N,t=N+1;Dinic d(N+2)Vo Qo=0;V7(rem[v]Qh w=Ua-Ky*Jg Zr w>0){d.add(s,v,w);Qo+=w;}Vk w<0)d.add(v,t,-w);Vr)if(rem[u])d.add(v,u,1e300);}Za f=d.Kw(s,t)Zr Qo-f<=1e-9*Vg)Xi Vz X3=d.sourceSide(s),C(N,0)Vo sp=0,so=0;Zc cnt=0;V7(rem[v]&&X3[v]){C[v]=1;sp+=Ua;so+=Jg;cnt++;Vf!cnt||so<=0)Xi Za nl=sp/so;if(nl<=Ky*(1+Wd))Xi Ky=nl;A=C;}Z7>part=smithWithin(A)Uf v:part){out.Ks;rem[v]=0;Kx--;}Vf Kx>0)Zb v:smithWithin(rem))out.Ks;Zd out;}Yd jointSeeds(Zg<pair<string,Z7>>>&Qz,X8,Ll){Zg<ll>extra(N*N),initial(N);Yo++u)Wv){ll inversion=Xj 0LL,Jg*Ly[u]-O[u]*Ua);extra[u*N+v]=inversion;initial[v]+=inversion;}Vj prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zj Za Z2:prices Y6 Zv>Z1)Xi Z4 loss=initial;Z4 Xn=Xx X1,W2 wEdge(X1,v)/L4-Z2*Za(loss[v])/B+0.04*Qc/N;};Z4 picked=Xx u){Wv)loss[v]-=extra[u*N+v];};Z4 We=L3(Xn,picked)Zr X4(We))Qz.Zm{"joint",Lo(We)});}}J5>assignment(Zh Zg<Za>&w,Zc n,Za sign){Vj INF=Z8;Zg<Za>u(n+1,0),v(n+1,0),minv(n+1);Z7>p(n+1,0),way(n+1,0);Vz used(n+1)Uf i=1;i<=n;i++){p[0]=i;Zc j0=0;fill(minv.Ym,minv.Qk,INF);fill(used.Ym,used.Qk,0);do{used[j0]=1;Zc i0=p[j0],j1=0;Za Vm=INF;Vj*Qp=&w[Zx)(i0-1)*n]Uf j=1;j<=n;j++H4!used[j]Qh Jh=sign*Qp[j-1]-u[i0]-v[j]Zr Jh<minv[j]){minv[j]=Jh;way[j]=j0;Vf minv[j]<Vm){Vm=minv[j];j1=j;}}Y9<=n;j++H4 used[j]){u[p[j]]+=Vm;v[j]-=Vm Lp minv[j]-=Vm;j0=j1;}Y4 p[j0]!=0);do{Zc j1=way[j0];p[j0
]=p[j1];j0=j1;}Y4 j0);}Zd p;}J5>cycleCoverPath(Za&Qq Yb n=N+1;Vj FORBID=-1e7;Zg<Za>w(Zx)n*n,FORBID)Kv)Uc<N;b++Y6!canBeAdj(W0)Zf w[Zx)a*n+b]=wEdge(W0;}Z9 v++Y6 V3==0)w[Zx)N*n+v]=0;if(Vu==Hx)w[Zx)v*n+N]=0;}Z4 p=assignment(w,n,-1);Z7>nxt(n)Uf j=1;j<=n;j++)nxt[p[j]-1]=j-1;Qq=0;Xa<n;a++)Qq+=w[Zx)a*n+nxt[a]];Z7>cyc(n,-1);Z4 label=[&](){fill(cyc.Ym,cyc.Qk,-1)Xc c=0;Zb s=0;s<n;s++H4 cyc[s]<0 Yb x=s;Y4 cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;}Zd c;}Xc ncyc=label();Y4 ncyc>1 Qh Zz=-Z8;Zc ba=-1,bb=-1;Xa<n;a++Qh wa=w[Zx)a*n+nxt[a]]Uf b=a+1;b<n;b++H4 cyc[a]!=cyc[b]Qh g=w[Zx)a*n+nxt[b]]+w[Zx)b*n+nxt[a]]-wa-w[Zx)b*n+nxt[b]]Zr g>Zz){Zz=g;ba=a;bb=b;}}}Qg(nxt[ba],nxt[bb]);ncyc=label();}Z7>path;Zb x=nxt[N];x!=N;x=nxt[x])path.Zm x);Zd path;}Ys Zo{Z7>p,Qo;Zg<ll>PO,PP;ll Xb=0,Gi=0,Ei=0;Za G=0,E=0,invQG=Ui;Yu Hy{G=(Hp;invQG=(Qsum+G>=Ui)?(Ui/(Qsum+G)):2.0;}Yu Wt Qs&perm){p=perm;Qo.Ww,0);PO.Ww+1,0);PP.Ww+1,0);W5(0,Hx);Xb=Uu;fullGEi(p,Gi,Ei);Hy;}Yu W5(Zc a,Zc c){Yz=a;k<=c;k++){Qo[Hh]=k;PO[Wz=PO[k]+O[Hh];PP[Wz=PP[k]+Ly[Hh];}}Za F()J7 logq(G)-(Za)Xb*Xy-0.002*E Wm at(Zc k)J7(k<0||k>=N)?-1:Hh;}};Ys V8{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z6 Yu deltaBlock(Yw,V8&m Xh=V2;Zc pa=Ug(a-1),x1=Z3[a],xb=Z3[b-1],y1=Z3[b],yc=Z3[c],nc=Ug(c+1);Zi o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Kc+(n2&M)+(n3&M))-Jd o1&M)+(o2&M)+(o3&M))Hq)Lv);ll OA=Un,PA=Ut,OB=Yn[c+1]-Yn[b],PB=Yx[c+1]-Yx[b];Ki=OB*PA-OA*PB;}Wj precedenceBlock(La-b+1;if(lenA<=lenB){Wl)Zb y:succ[Xu]Yb q=Yi[y]Zr q>=b&&q<=c)Yc}}Y5{Yz=b;k<=c;k++)Zb x:Qe[Xu]Yb q=Yi[x]Zr q>=a&&q<b)Yc}}Yr}Wj feasibleBlock(La-b+1;Wl)if(k+lenB>hi[Xu])Yc Yz=b;k<=c;k++H4 k-lenA<lo[Xu])Yc Zd Y1,m);}Z6 Yu applyBlock(Yh Yb*p=Jt+V6,x=Jf-V6,y=V2+1-Jf,t Z5 Zr x<y){Qn(t,p,Y8*x)Qt,p+x,Y8*y);Qn(p+y,t,Y8*x)Lp{Qn(t,p+x,Y8*y)Qt+y,p,Y8*x);Qn(p,t,Y8*y);}s.W5(V6,V2);}Z6 Yu deltaSwap(Yw,V8&m Hn;Zc Jx],a=Ug(p1-1),b=Z3[p1+1],c=Z3[p2-1],d=Ug(p2+1);Zi o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Kc+(n2&M)+(n3&M)+(n4&M))-Jd o1&M)+(o2&M)+(o3&M)+(o4&M))Hq+(n4 Vt)Lv+(o4 Vt);ll OM=Yn[p2]-Yn[p1+1],PM=Yx[p2]-Yx[p1+1];Ki=(O[y]-O[x])*PM+O[y]*Ly[x]+OM*Ly[x]-O[x]*Ly[y]-OM*Ly[y];}Wj Kz(J6 Hn,Jx]Uf z:succ[x]Yb q=Yi[z]Zr q>p1&&q<=p2)Yc}Zb z:Qe[y]Yb q=Yi[z]Zr q>=p1&&q<p2)Yc}Yr}Wj L5(J6 Hn,Jx]Zr hi[x]<p2||lo[y]>p1)Yc Zd Kz(W1;}Z6 Yu applySwap(Yh){Qg(Z3[V6],Z3[V2]);s.W5(V6,V2);}Z6 Zc pickDist(X8 Y6 N<=1)Zd 1;Zu r=Va;Zi hi32=Kr(r Wu,lo32=Kr r;Zc lim=(lo32<3435973837u)?Y0 Hx,12):(Hx);Zd 1+Wk(((Zu)hi32*Kr lim)Wu;}Ze Zg<Z7>>X6;J5>PREF,Jz;Vh res Z5,L6 Z5,Xd Z5 Z5,Q0,bPrice,L7;Vi Wp;Vh tax Z5 Z5,toll;Ze ll prof Z5 Z5;Vi lowP Z5,highP Z5;Yd slotPrices(){Yf Yb l=0,n=0;ll a Z5;V7(u!=v Y6 isAnc(J9||Vu<=J8)++l;Vk!isAnc(v,u)&&V3<Qi)a[n++]=Jg*Ly[u]-O[u]*Ua;}sort(a,a+n);ll*p=prof[u];p[l]=0;Yk<n;++k)p[l+Wz=p[l+k]+a[k]Xc x=lowP[u]=Xj l,J8),y=highP[u]=Y0 l+n,Qi);ll base=*min_element(p+x,p+y+1);Yz=x;k<=y;k++)Hh-=base;}Ye Z9 v Hv l=Xj lowP[u],lowP[v]-1),r=Y0 highP[u],highP[v]-1)Zr l>r){tax[Wc=1e5;Zf}Z4 f=Xx k){Zd prof[u][k]+prof[v][Wz;};Y4 l<r Yb m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Y5 r=m;}tax[Wc=Xy*f(l);}}Yd K0(Za t){Q0=.72;bPrice=.55;L7=.48;Wp=4;Yo++u)Wv)Xd[Wc=canBeAdj(J9?sv(J9*t-Kt(J9-toll*tax[Wc:-1e9;Zb Jk=0;Jk<Wp;++Jk){U1 Qh Zz=-1e6,Xv=Zz;Y9<N;++j Qh q=Jk%2?Xd[j][i]-res[j]:Xd[W3-L6[j]Zr q>Zz)Xv=Zz,Zz=q;Vk q>Xv)Xv=q;Vf Xv<-10)Xv=Zz<-10?0:Zz;Za&x=Jk%2?L6[i]:res[i];x=.55*x+.45*(bPrice*Xv+(1-bPrice)*Zz);}}}Yd alternatives(Yw){Zb Jk=
0;Jk<2;++Jk){U1 Qh Zz=-1e6;Y9<N;++j Y6 Yi[Jk%2?i:j]==1+Yi[Jk%2?j:i]Ud q=Jk%2?Xd[j][i]-res[j]:Xd[W3-L6[j];Zz=Xj q,Zz);Vf Zz<-10 Ud&x=Jk%2?L6[i]:res[i];x=(x+Zz)*.5;}}}Yd Ux{X6.Ww,{});Xa<N;++a H5&Qp=X6[a];Uc<N;++b)if(canBeAdj(W0)Qp.Zm b)Xc Yv=Y0 24,Zc(Qp Yl));partial_sort(Qp.Ym,Qp.Ym+Yv,Qp.Qk,Xx x,Zc y){Zd Xd[a][x]-Q0*L6[x]>Xd[a][y]-Q0*L6[y];});Qp.U2(Yv);}PREF.assign(Zx)N*24,0);Jz.Ww,0);Xa<N;++a){Jz[a]=Wk X6[a]Yl;copy(X6[a].Ym,X6[a].Qk,PREF.Ym+Zx)a*24);}}Ys LinkHistory{Zc Yt Z5[16];Zq char pool Z5[16][16],options Z5[16];Yu indexRows(){Vx)Y9<Yv;j Hv n=0;Yk<Yv;k++H4 Yt[i][k]>=0&&Yt[i][k]!=Yt[W3)pool[W3[n++]=k;options[W3=n;}}Zc alternative(Zc i,Zc j,Zq seed Yb n=options[W3;Zd n?pool[W3[(seed*n)>>8]:j Wm Yv=0,slot=0;Yu save(Yw){U1)Yt[Uq]][slot]=Ug(i+1);slot=(slot+1)&15;Yv=Y0 Yv+1,16);indexRows();}};Ze LinkHistory Y3;Vi V0 Z5,Uj Z5;Vi trust Z5,active Z5,na;Vi rare,activeP;Vh conf,Q1;Yd updateCoalitions(Yw,X8 Y6 N<4)Zd;Vh ev Z5,tmp Z5;Ya+1<N;++i Yb a=Uq],b=Uq+1];ev[i]=sv(W0*Yg Us(W0 Xc freq=0;Y9<Ql;j++)freq+=Y3.Yt[a][j]==b;trust[a]=freq;ev[i]+=conf*(Ke+40*Yg)*freq/16.;tmp[i]=ev[i];}na=0;trust[Z3.Hd]=0;Y9<N;j++H4 trust[j]<rare)active[na++]=j;Zc qidx=((Hx)*58)/100;J0(tmp,tmp+qidx,tmp+(Hx))Vo thr=tmp[qidx]Xc Xz=0;U1 Y6 i+1==N||ev[i]<thr||i-Xz+1>=16||!Zt(16)){Yz=Xz;k<=i;++k){V0[Xu]=i-k+1;Uj[Xu]=k-Xz+1;}Xz=i+1;}}}Vi BADA Z5,Wq=0;Vh BESTV Z5;Yd refreshBad(Yw){Ze pair<Za,Zc>Wf Z5;Zc n=0;Yk+1<Hi Yb a=Xu,b=Z3[Wz Vo v=sv(W0*Yg Us(W0;Wf[n++]={v-Xj v,BESTV[a])-L7*L6[b],a};}Wq=Xj 1,Y0 n,N/10));J0(Wf,Wf+Wq-1,Wf+n);Ya<Wq;++i)BADA[i]=Wf[i].Xv;}Ja propose(Yw,X8,V8&m,Zq Zs=0){Zu r0=Va;Zi b0=Kr(r0 Wu,b1=Kr r0;if(N>=5&&b0<(Zs?3650722201u:2018634629u)Yb x=Wk(((Zu)b1*Kr N)Wu,y;{V9 xb=Yi[BADA[((b1 Hw)*Kr Wq)Hw]],msk=-Wk((Wq!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}V9 px=Z3[x];Zh Zi cs=Y0 Zs?Zs:24u,Kr Jz[px]);Zu r1=Va Xc prefDir=0;if(Zs&&Ql>=4&&(r1 Wu<1073741824u Yb v=Y3.Yt[px][Zt(Ql)H7 y=Vy;}Vk!cs||Kr(r1 Wu<687194767u)y=Wk(((Zu)Kr r1*Kr N)Wu;Y5{Zi k1=1u+Kr(((Zu)Kr r1*cs)Wu Xc entry=PREF[Zx)px*24+Zt(Wk k1)];y=Yi[entry&0xFFFF];prefDir=entry Hw;Vf Kk Zu r2=Va Xc glim=(Zs||Kr(r2 Wu<2576980378u)?Y0 6,N):N;Zc Jl=1+Wk(((Zu)Kr r2*Kr glim)Wu;Zh Yq lt=x<y;Yq sd=(r2&1ULL)!=0;if(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zr Zs&&((r2>>42)&7ULL)<3ULL Yb clen=sd?V0[Z3[y]]:Uj[px];Jl=clen Wm a1=sd?x+1:Xj 0,x-Jl+1),b1p=sd?y:x+1,c1=sd?Y0 Hx,y+Jl-1):y-1;Zc b2=sd?Y0 x,y+Jl):Xj y+1,x-Jl+1);Xw=0;V6=lt?a1:y;Jf=lt?b1p:b2;V2=lt?c1:x;Wn;Yr}if(N>=3&&b1<1073741824u Yb p1=Zt(N),d=1+pickDist(Vb),p2=p1+d;if(p2>=N)Yc Xw=1;V6=p1;V2=p2;Jf=-1;deltaSwap(W1;Yr}Zi rl=Kr(Va Wu Xc Wo=1+(rl>=2362232013u)+(rl>=3435973837u)Zr rl>=3951369912u)Wo=4+Zt(5)Xc d=pickDist(Vb),i=Zt(N);Zh Yq fw=(Va&1ULL)!=0;Xw=0;V6=fw?i:i-d;Jf=fw?i+Wo:i;V2=fw?i+Wo+d-1:i+Wo-1;if(V6<0||Jf<=V6||V2<Jf||V2>=N)Yc Wn;Yr}Wj four(Yw,X8,V8&m,Zc Yy,Zc bias){Zu r=Va Xc x=Zt(N),y Zr(r&7)<2&&Wq)x=Yi[BADA[Zt(Wq)]]Xc u=Z3[x]Zr(r&24)&&Jz[u])y=Yi[PREF[24*u+Zt(1+Zt(Y0 12,Jz[u])))]Vp];Vk(r&32)&&Ql>=4 Yb Qu[Zt(Ql)H7 y=Vy Lp y=Zt(N)Zr Kk Zc a=Y0 x+1,y),c=Xj x+1,y)Xc p=1+Zt(Yy),q=1+Zt(Yy)Zr(r&192)Lj)p=V0[Z3[y]],q=Uj[u]Zr((r>>12)&15)<(Zq)bias)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q Lp b=a+p,d=c+q;if(a<0||b>=c||d>N)Yc Xw=2;V6=a;Jf=b;V2=d-1;m.j=c;Z4 cross=Lu Yb x=Ug(i-1),y=Ug(j-1),v=Ug(i),w=Ug(j);Zi l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);Jc+=Jd t&Ve+(z&Ve)-Jd l&Ve+(h&Ve);Hr+(h Vt);};cross(a,c);cross(b,d);Ki=(Yn[d]-Yn[b])*(Yx[c]-Yx[a])-(Yx[d]-Yx[b])*(Yn[c]-Yn[a]
);Yr}Wj fourPrec(Zh Jy;Wl)Vl[Xu]H4 Vy>=b&&Vy<d)Yc Yz=c;k<d;k++)Zb v:Qe[Xu]H4 Vy>=b&&Vy<c)Yc Yr}Wj fourFeas(Zh Jy;Wl)if(k+d-b>hi[Xu])Yc Yz=c;k<d;k++H4 k+a-c<lo[Xu])Lm step=d-c-(b-a)Zr step)Yz=b;k<c;k++H4 k+step<lo[Xu]||k+step>hi[Xu])Yc Zd fourPrec(W1;}Yd fourApply(Jy;Zc temp Z5;Z4 p=Jt;copy(p+a,p+b,temp);copy(p+c,p+d,Hm)Qt+a+(d-c),p+b,(c-b)*Y8);copy(temp,Hm,p+d-(b-a));copy(Hm,Hm+(d-c),p+a);s.W5(a,d-1);}Wj Q2(J6){Zd Xw==2?fourFeas(W1:Xw==0?feasibleBlock(W1:L5(W1;}Z6 Yu applyMove(Yh Y6 Xw==2)fourApply(W1;Vk Xw==0)applyBlock(W1;Y5 applySwap(W1;s.W4;}Lk deltaF(J6,Zc phase,Za Z2=Ui Y6 phase==0)Zd-(Za)Ki*Xy;Vj v=dlogqFast(s.G,Yg,(Za)Jc*0.001)-Z2*(Za)Ki*Xy-(Za)Je*2e-6;Zd(H6+Ki>B&&Ki>0)?-Z8:v;}Vh estimateT0(Yw,X8,Zc phase Qh sum=0;Zc cnt=0;Zb it=0;it<4000&&cnt<600;it++){Ho,phase)Zr d<0&&isfinite(d)){sum+=-d;cnt++;}}Zd cnt?(sum/cnt)/0.9:1e-6;}Ze Zo K1;Vh U3=-Z8;Ja Q3;Yd Yp(Yw Y6 Q3)Zd;if(H6>B)Zd;Za f=s.F(Hu f>U3){U3=f;K1=s;}}Yd budgetPhase(Zk,X8,Ll){Zo cheapest=s;Za T0=estimateT0(s,Vb,0),T=T0,Uv=Ui/T,Xz=Zv Zj long it=0;H6>B;it++Y6(it&255)Lj Qh t=Zv Lw/Xj 1e-9,Z1-Xz);T=T0*pow(1e-4,Vc);Uv=Ui/T;}Ho,0)Zr d<0&&Qc>=fastAccept(d*Uv))Zf if(!Q2(W1)Zf Vq Zr H6<cheapest.Xb)cheapest=s;}s=Lo(cheapest);}Ys Zn{Ze V1 X7=1000000;Yq U4=Zp Zc X9=0,Y7 Z5={},D Z5,U5 Z5;alignas(32)X5 LOK[528],HIK[528],Xd[528];Yu adjust(Yw){Yk<Hi Yb&w=U5[Xu];w=V5 w+(D[k]?2:-1),4,20);}Wt s);Yk<Hi)Y7[Wz=Y7[k]+D[k];X9=Y7[N];}Vi Xe(Zc v,Zc k){Zd Xj{0,V3-k,k-Vu});}Yu refresh(Yw,Zc k Yb v=Xu;LOK[k]=V3-k;HIK[k]=k-Vu;Xd[k]=U5[v];D[k]=Xd[k]*Xe(v,k);}Yu Wt Yw){Yk<Hi)Lq,k)Wm Vw(Zh V8&m)J7 X9?Y7[V2+1]-Y7[V6]:0;}He Reject>Yq run(Zc Q4,Zc to,Zc sh,Zc&Xo,Reject&U6)Zh{Zb j0=Q4;j0<=to;j0+=16 Yb mx=0,sum=0;if(j0+15<=to){Zb j=j0;j<j0+16;Lb,HIK[j]+sh));mx=Xj mx,w);sum+=w*Xd[j];}}Y5{Zb j=j0;j<=to;Lb,HIK[j]+sh));mx=Xj mx,w);sum+=w*Xd[j];}Vf mx>8)Yc Xo+=sum;if(U6(Xo))Yc}Yr}He Reject>Zc Vm(J6,Zc L8,Reject U6)Zh{if(U4)Zd 0;V9 a=V6,b=Jf,c=V2;if(Xw==2 Yb j=m.j,d=c+1,z=-L8 Zr!run(a,b-1,d-b,z,U6)||!run(j,c,a-j,z,U6)||!run(b,j-1,d-j-b+a,z,U6))Zd X7;Zd z;Vf Xw Yb V4[c],u=Xe(x,c),v=Xe(y,a)Zr Xj J9>8)Zd X7;Zd Xd[a]*u+Xd[c]*v-D[a]-D[c]Wm Xo=-L8;if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)Zd X7 Zr!run(a,b-1,c-b+1,Xo,U6)||!run(b,c,a-b,Xo,U6))Zd X7;Zd Xo;}Yu L9(J6,Zc Xo Y6 U4)Zd;V9 was=X9;X9+=Xo;V9 a=V6,c=V2;if(Xw==1){Lq,a);Lq,c)Lp Yz=a;k<=c;++k)Lq,k)Zr X9){Yz=was?a:0;k<=(was?c:Hx);++k)Y7[Wz=Y7[k]+D[k]Zr was&&Xo)Yz=c+2;k<=N;k++)Y7[k]+=Xo;}}};Vh rent;Ze Vj blend=0.253,alive=1.29,valuePrice=1.16;Ze Vj drop=2.4;Yd rerank(Yw,Zc u Yb i=Kj,Yv=0;Za r=1./(Uo)Vo Wf[24],Vg=0.002+100.0*Yg;Zc*Qp=PREF.data()+24*u;Zb v:X6[u]Yb j=Vy,p=Ug(j-1)Vo join=sv(J9*Yg Us(J9,lost=sv(p,v)*Yg Us(p,v)Xc dv=Wx(v,i+(i<j)),du=Wx(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yn[j]-Yn[i+1],pm=Yx[j]-Yx[i+1];dCv=Jg*pm-Ua*om;dCu=om*Ly[u]-pm*O[u]Lp{ll om1=Yn[i+1]-Yn[j+1],pm1=Yx[i+1]-Yx[j+1],om2=Yn[i]-Yn[j],pm2=Yx[i]-Yx[j];dCv=om1*Ua-pm1*Jg;dCu=O[u]*pm2-Ly[u]*om2;}Za penV=Vg*Y0 0.5,0.06*dv)+V5 0.65*Za(dCv)*Xy,-0.5*Vg,2.0*Vg)Vo penU=Vg*Y0 0.5,0.06*du)+V5 0.65*Za(dCu)*Xy,-0.5*Vg,2.0*Vg)Xc entry=((penV<=penU?2:1)<<16)|v;Za forgone=p<0?0:lost-res[p]Vo Xn=join-rent*tax[Wc-L7*forgone-(1-L7)*L6[v]*Q0-Y0 penV,penU)-Vg*(0.25*abs(i-j)/N)Zr p>=0)Xn-=Q1*Vg*(trust[p]/16.0)Zr v==X6[u].X0())Xn+=.35*Vg;Za z=join*r,reg=z-(L6[v]+res[u])*r,di=abs(i+1-j),fee=r*tax[Wc Vo pu=dCu*(r*Xy),pv=dCv*(r*Xy)Vo Le=V5 Y0 pu+.1*du,pv+.1*dv),-1.,3.)Vo Ht=.29*Y0 8.,.2*Y0 du,dv))-.74*Y0 1.,.2*du)-.54*Y0 1.,.2*dv)Vo Lf=1.9
*z+3.02*reg-1.16*Xj 0.,reg)-1.18*forgone*r-1.37*Y0 1.,fee);Lf+=Ht-.4*Y0 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X6[u].X0());Lf-=alive*(p>=0?trust[p]/16.:0.);Lf-=valuePrice*(.39*V5 pu,-1.,3.)+.25*V5 pv,-1.,3.)-.24*V5 Y0 pu,pv),-1.,2.)+.71*Le+.51*V5 Le,0.,2.));Xn=(1.-blend)*Xn*(r*4.9)+blend*Lf-drop*(i+1==j)Xc k=Yv++;Y4 k&&Wf[k-1]<Xn){Wf[k]=Wf[k-1];Qp[k]=Qp[k-1];--k;}Wf[k]=Xn;Qp[k]=entry;}}Vh initialExtraPrice(Yw Qh sum=0.0;Wv)sum+=abs(Za(Jg)*Yx[N]-Za(Ua)*Yn[N])*Xy;Zd V5 0.003*N/(sum+0.1),0.45,4.0);}Vi tableQ Z5[32],slotsQ[25][32];Ze Zi Zl Z5 Z5;Yd fillQ(Zc u,Zq sh Yb cs=Y0 sh,(Zq)Jz[u]);Ya<32;++i Yb h=slotsQ[cs][i];Lt[i]=cs?PREF[u*24+h]:u;}}Yd initQ(Zq sh){Ya<=N;i++)Zl[i][N]=Zl[N][i]=0;Yz=1;k<=24;++k Qh prob=0,g=0;Zc j=0;Zb i=1;i<=k;++i)g+=Ui/i;Ya<k;++i){prob+=g/k;g-=Ui/(i+1);Y4 j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Yo++u){fillQ(u,sh);Wv)Zl[Wc=(sr(J9&Ve+((sr(J9 Vt<<19);}}Vi oldP=2,GAP=6,coalP=3;Wj quick(Yw,X8,V8&m){Zu r=Va Xc u=Jd Zu(Zi(r))*N)Wu Zr Zc(r>>Kd(r Hw Vp)*na)Hw];Vk(r&3)Lj&&Wq)u=BADA[((r Hw Vp)*Wq)Hw]Xc id=0,x=Kj,e=Lt[(r>>35)&31]Xc v=e Vp;if(Jd r>>47)&7)<oldP&&Ql>=4){id=((r>>56)*Ql)>>8;Qu[id]Zr v<0||Ug(x+1)==v){id=Y3.alternative(u,id,(r>>4)&255);Qu[id H7}e=v Wm y=Vy Zr Kk Yq X2=x<y;Yq X3=((e Hw)&&((r>>40)&3))?Yq(e Vt:Yq(r>>42&1)Xc Jl=1+Jd(r>>50 Vp)*GAP)>>14)Zr Jd r>>43)&7)<coalP)Jl=X3?V0[v]:Uj[u];{if(X3?(x+Zc(X2)<V3-8||x+Zc(X2)>Vu+8):(y-Zc(X2)<J8-8||y-Zc(X2)>Qi+8))Yc Vf!(e Hw)&&oldP>Zc(r>>47&7)&&Ql>=4 Yb ref=id;Jl=1;if(X3){Y4 y+Jl<N&&Y3.Yt[Z3[y+Jl-1]][ref]==Z3[y+Jl])++Jl Lp{Y4 x>=Jl&&Y3.Yt[Z3[x-Jl]][ref]==Z3[x+1-Jl])++Jl;}}Zc z=X3?y+Jl:x+1-Jl;Zc a=V6=X2?Y0 x+1,Xj 0,z)):y;Zc b=Jf=X2?(X3?y:x+1):Y0 x,Xj y+1,z))Xc c=X2?Xj y,Y0 N,z)):x+1;V2=c-1;Zc i=a?Z3[a-1]:N,j=Z3[b-1],k=Z3[c-1],A=Z3[a],D=Z3[b],C=c==N?N:Z3[c];Zi g=Zl[i][D]+Zl[j][C]+Zl[k][A],h=Zl[i][A]+Zl[j][D]+Zl[k][C];Jc=Zc(g&Xl-Zc(h&Xl;Je=Zc(g Ji-Zc(h Ji;Ki=(Yn[c]-Yn[b])*(Ut)-(Yx[c]-Yx[b])*(Un);Yr}Vi crossed Z5[6],xc Z5,scan;Vh term,Jm;Ze X5 Lg Z5 Z5;Z6 Zc crossVal(Yw,Zc a,Zc c Jb=Z3[a-1],v=Z3[c-1],V4[c];Zd Lg[u][y]+Lg[v][x]-Lg[u][x]-Lg[v][y];}Yd pairCuts(Yw,Zc u Yb a=Kj+1,n=0,k[6]Zr a<N)Zb z=0;z<Jz[u];z Hv b=Yi[PREF[24*u+z]Vp]Xc d=abs(b-a)Zr!b||d<2 Xt v=Z3[b-1],V4[b]Xc A=Wx(x,b)+Wx(y,a)Xc B=Wx(u,b-1)+Wx(v,a-1)Xc g=crossVal(s,W0-Zc(term*28000*(Za(d)/N+.16*Y0 9,Y0 A,B)))Hu n>=6&&g<=k[5]Xt t=Y0 n,5);Y4 t&&k[t-1]<g)k[t]=k[t-1],Hj[t]=Hj[t-1],--t;k[t]=g;Hj[t]=y;n=Y0 6,n+1);}xc[u]=n;}Wj braid(H8,Zc Yy,Zc bias Jb=Uy(N),x=Kj+1 Zr!xc[u]||x>=N)Lm y=Yi[Hj[Uy(1+Uy(xc[u]))]]Zr x>y)Qg(x,y)Zr!x||x+1>=y)Lm a=0,b=0,c=0,d=0;Za Zz=-1e99;Y9<scan;j++){Zu w=Ka Xc i=1+Jd(w Wu*Yy)Wu Xc k=(w&15)<(Zq)bias?i:1+Jd(w>>8 Vp)*Yy)Hw)Xc A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zr!A||A<0||B>=C||D>=N Xt f=w&16?crossVal(s,A,C):crossVal(s,B,D);ll Xb=(Yn[D]-Yn[B])*(Yx[C]-Yx[A])-(Yx[D]-Yx[B])*(Yn[C]-Yn[A])Vo q=f-Xb*Jm;if(q>Zz)Zz=q,a=A,b=B,c=C,d=D,Ki=Xb;Vf!a)Yc Xw=2;V6=a;Jf=b;V2=d-1;m.j=c;Z4 add=Lu Yb x=Uq-1],y=Z3[j-1],v=Uq],w=Z3[j];Zi l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);Jc+=Jd t&Ve+(z&Ve)-Jd l&Ve+(h&Ve);Hr+(h Vt);};add(a,c);add(b,d);Yr}Vh coins[4096];Vi multiK,nShift;Wj fan(H8,Za Uv,Za Z2,Za slack,Za&Wg){Zu a=Ka,b=Ka Xc u=Jd Zu(Zi(a))*N)Wu Zr Zc(a>>Kd(a Hw Vp)*na)Hw];Vk!(a&3)&&Wq)u=BADA[((a Hw Vp)*Wq)Hw]Xc i=Kj+1,e=Lt[a>>35&31],v=e Vp;if(Zc(a>>46&7)<oldP&&Ql>=4){Qu[(a>>56)*Ql>>8 H7 e=v Wm j=Vy Zr i==j||i-1==j)Yc Yq X3=e Hw&&(a>>40&3)?Yq(e Vt:Yq(a>>42&1)Zr X3?Wx(v,i-(i>j))>8:Wx(u,j-(i<=j))>8)Lm x=i==N?N:Uq],y=!j?N:
Z3[j-1];ll q=Yn[j]-Yn[i],p=Yx[j]-Yx[i]Vo P=Xy*Z2*p,Q=Xy*Z2*q;Zc Jl=Zc(a>>43&7)<coalP?(X3?V0[v]:Uj[u]):1+Jd(a>>50)*nShift)>>14)Xc mn=i<j?(X3?j+1:0):j+1,mx=i<j?(X3?N:i-1):i-1;if(mn>mx)Lm k=X3?Y0 mx,j+Jl):Xj mn,i-Jl);Zi l=Zl[Wc,h=Zl[u][x]+Zl[y][v];Vj Vg=Yg*Ke;Za th=1/Uv,Zz=0;Zc kept=-1;Zb t=0;t<multiK;t Hv w=k+(X3?t:-t)Zr w>mx||w<mn)w=X3?mn+t-1:mx-t+1;if(w<mn||w>mx)Xi Zc o=w?Z3[w-1]:N,d=w<N?Z3[w]:N;Zi ge=l+Zl[y][d]+Zl[o][x],L8=h+Zl[o][d]Xc dg=Zc(ge&Xl-Zc(L8&Xl,dr=Zc(ge Ji-Zc(L8 Ji Vo Jn=coins[b&4095]*th;Za z=slack+dg*Vg-dr*2e-6-(Yn[w]-Yn Hz*P+(Yx[w]-Yx Hz*Q+Jn;if(z>Zz){Zz=z;Wg=Jn;kept=w;Jc=dg;Je=dr;Xi}b>>=12;Vf kept<0)Yc k=kept;V6=Y0{i,j,k});V2=Xj{i,j,k})-1;Jf=i+j+k-V6-V2-1;Ki=(Yn[k]-Yn Hz*p-(Yx[k]-Yx Hz*q;Yr}Vi maxBlock,extendC;Ja lift(Yh,Zn&w,Za Jn,Um,RNG&r Xh=V2+1;Yq Xg=b-a<c-b;if(Y0 b-a,c-b)>4||c-a<3)Yc Zu keep[8]={};Z4&Qp=Xg?L1:Lz;Z4 add=Xx v H5*p=&Qp[Lc*v]Uf z=0;z<Lc;z++)keep[z]|=p[z];}Xc l=Xg?b:a,h=Xg?c:b;Yz=Xg?a:b;k<(Xg?b:c);k++)add(Xu)Xc p Z5,t Z5,n=0,f=0;Yq spread=extendC&&Uy(16)<extendC;Zc Q5=-1;Zb d=0;d<h-l;d Hv k=Xg?l+d:h-d-1,x=Xu;Yq force=keep[x>>6]>>(x&63)&1 Zr!force&&spread&&k==Q5){force=Kh add(x);Vf force Y6 n>=maxBlock)Yc t[n++]=x;if(spread&&((Xg?V0[x]:Uj[x])>1))Q5=k+(Xg?1:-1)Lp p[a+f++]=x;Vf!n||!f)Yc if(Xg){copy(Lr+a,Lr+b,p+a+f);copy(t,t+n,p+c-n)Lp{Ta(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);copy(Lr+b,Lr+c,p+a+n)Wm dg=0,de=0,Vm=-w.Vw(m),u=Ug(a-1),v=u;ll po=Yn[a],dc=0;Zb i=a;i<=c;i Hv x=i==c?Ug(c):p[i],y=Ug(i);Zi j=sr(u,x),k=sr(v,y);dg+=Zc(j&Ve-Zc(k&Ve;de+=Zc(j Vt-Zc(k Vt;u=x;v=y;if(i==c)Xi Zc d=Wx(x,i)Zr d>8)Yc Vm+=d*w.U5[x];dc+=(po-Yn[Yi[x]])*Ly[x];po+=O[x];Vf H6+dc>B||dg*Ke*Yg-de*2e-6-Z2*dc*Xy+Jn<=Zw*Vm)Yc copy(p+a,p+c,Lr+a);s.W5(a,c-1);H6+=dc;s.Gi+=dg;s.Ei+=de;s.Hy;w.L9(s,m,Vm);Yr}Vh shock[65536],therm,baseNoise;Vi lenG,keepG;Ja heatBath(H8,Za Uv,Um,Za&Wg Yb a=(Wq&&Uy(4)Lj)?(Yi[BADA[Uy(Wq)]]+1)%N:Uy(N)Xc Wo=Y0 N-a,Uy(16)<keepG?V0[Z3[a]]:1+Uy(lenG))Xc b=a+Wo,V4[b-1],lo0=0,hi0=N-Wo;Zb i=a;i<b;i++Jb=Uq];lo0=Xj lo0,J8-i+a);hi0=Y0 hi0,Qi-i+a)Uf v:Qe[u]H4 Vy<a)lo0=Xj lo0,Vy+1);Vl[u]H4 Vy>=b)hi0=Y0 hi0,Vy-Wo);Vf lo0>hi0)Lm l=Ug(a-1),h=Ug(b);Z4 Xn=Lu){Zi z=sr(i,j);Zd Zc(z&Ve*Yg*Ke-Zc(z Vt*2.e-6;}Vo Q0=Z2*Xy*(Ut),beta0=Z2*Xy*(Un)Vo c0=Xn(l,x)+Xn(y,h)-Xn(l,h)-Q0*Yn[a]+beta0*Yx[a];Zq Vs=Ka Vp;Za T=therm/Uv,ss=0;Zc Qo=-1;Za Zz=c0+T*baseNoise*shock[Ka Vp]-Y0 2.e-3,Zw*8);Yz=lo0;k<=hi0+Wo;k++Y6(k>=a&&k<=b)||(k<a?k:k-Wo)<lo0||(k<a?k:k-Wo)>hi0 Xt i=Ug(k-1),j=Ug(k)Vo z=Xn(i,x)+Xn(y,j)-Xn(i,j)-Q0*Yn[k]+beta0*Yx[k]Vo nx=shock[(Vs+k)Vp]*T;if(z+nx>Zz)Zz=z+nx,Qo=k,ss=nx;Vf Qo<0)Yc V6=Y0 a,Qo);V2=Xj b,Qo)-1;Jf=Qo<a?a:b;Wn;Wg=Xj 0.,ss);Yr}Vi invK,invQ Z5[12],nr Z5;Yd Ur{Z9 v Hv n=0;Za Qf[12];Ye{if(Xd[Wc<-1e6 Ud x=Xd[Wc-Q0*res[u]Xc t=Y0 11,n)Zr n==12&&x<=Qf[11])Zf Y4 t&&x>Qf[t-1])Qf[t]=Qf[t-1],invQ[v][t]=invQ[v][t-1],t--;Qf[t]=x;invQ[v][t]=u;n=Y0 12,n+1);}nr[v]=n;}}Vi layers;Vh Tb,Lh,recovery;Vh weightR,limitR,pruneR,Tc;Ze array<ll,3>oldKey[24];Vi W6;Vi tick,timeoutR;Vh caution;Vi dead Z5 Z5;Vi nextK,stepK;Z6 Yu turn(Ku,Zh V8&m,Zc Xo Y6 w.U4){Vq;Zd Wm*p=Jt+V6,x=Jf-V6,y=V2+1-Jf,t Z5 Zr x<y){Qn(t,p,Y8*x)Qt,p+x,Y8*y);Qn(p+y,t,Y8*x)Lp{Qn(t,p+x,Y8*y)Qt+y,p,Y8*x);Qn(p,t,Y8*y)Wm was=w.X9;w.X9+=Xo;Zc Xz=was?w.Y7[V6]:0;ll o=Yn[V6],r=Yx[V6];Yz=V6;k<=V2;k Hv v=Xu;Z4&z=data0[v];Vy=k;Yn[Wz=o+=z.o;Yx[Wz=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Xd[k]=w.U5[v];w.D[k]=b*Xj 0,Xj l,h));w.Y7[Wz=Xz+=w.D[k];Vf w.X9 Y6!was)fill(w.Y7+1,w.Y7+
V6+1,0)Zr!was)fill(w.Y7+V2+2,w.Y7+N+1,Xz);Vk Xo)Yz=V2+2;k<=N;k++)w.Y7[k]+=Xo;}s.W4;}Ja Td;Ja Li(Ku,Zh V8&m,Za room,Um,Zc Wp Y6 Wp==W6)Td=Zp Zc L8=w.Vw(m);oldKey[Wp]={H6,s.Gi,s.Ei};Z4 no=[]Wk{Yc}Xc v=w.Vm(s,m,L8,no)Zr v==w.X7)Yc turn(s,w,m,v);room-=v*Zw;Zc cuts[3]={V6,V6+V2+1-Jf,V2+1}Xc g=-1;Za low=1e5;Yz:cuts)if(k&&k<N Yb x=Z3[k-1],y=Xu H9 Vo z=(e&Xl*Ke*Yg-.002*((e Ji*Ke)-res[x]-L6[y]Zr z<low)g=k,low=z;Vf g>0 Jb=Z3[g-1],v=Z3[g]Xc limit=Y0 Jz[u],stepK)Xc n=Y0 invK,nr[v])Vo Zz=Wp?-Lh:0.,remain=0;Za bound=Wp?-Lh-limitR*Tc:0.;Za ceiling=Wp?pruneR*Tc:0.;V8 more,backup;Zc arg1=N,arg2=N;Zh Yq branch=Wp&&!Td;Za Xv=Zz,K2=0.;Zc Jo=limit+n;Zc trials=Jo?nextK:0;Zc z0=0,Wo=1;Zc a0=Z3[g-1],b0=Z3[g];Zi L8=Zl[a0][b0]Uf t=0;t<trials;t+=2 Yb z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;Zc i=g,j=g;if(z<limit)j=Yi[PREF[u*24+z]Vp];Y5 i=Yi[invQ[v][z-limit]]+1;Zc Jl=Wo Zr++z0==Jo)z0=0,++Wo;if(i==j||i==j+1 Xt a=Y0 i,j),b=Xj i,j)Xc xi=i==g?a0:Uq-1],yi=i==g?b0:i==N?N:Uq],xj=j==g?a0:j?Z3[j-1]:N,yj=j==g?b0:Z3[j];Zi one=Zl[xi][yj],two=L8+(i==g?Zl[xj][yj]:Zl[xi][yi]);ll po=Yn[i],pp=Yx[i],O2=Yn[j]-po,P2=Yx[j]-pp;Zc k0=i>j?Xj a+1,b-Jl):Xj 0,a-Jl),k1=i>j?Y0 b-1,a+Jl):Y0 N,b+Jl)Uf X3=0;X3<2;X3 Hv k=X3?k1:k0;if(k==a||k==b)Zf V8 h;Zc L=h.a=Y0 a,k),D=Xj b,k),C=h.b=a+b+k-L-D;h.c=D-1;if(L==V6&&D-1==V2&&C==cuts[1])Zf if(!w.U4&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8)Xt xk=k?Z3[k-1]:N,yk=k<N?Xu:N;Zi A=one+Zl[xj][yk]+Zl[xk][yi],Z=two+Zl[xk][yk];h.dGi=Zc(A&Xl-Zc(Z&Xl;h.dEi=Zc(A Ji-Zc(Z Ji;h.dC=(Yn[k]-po)*P2-(Yx[k]-pp)*O2;Za rem=room+h.dGi*Ke*Yg-Kn*h.dEi-h.dC*Z2*Xy;Zc d=w.Vw(h)Zr rem+Zw*d<=bound Xt p=w.Vm(s,h,d,Xx z){Zd rem<=Zw*z+bound;}Hu p==w.X7||rem<=Zw*p+bound Ud Kf=room+deltaF(s,h,1,Z2)Vo K3=Kf-Zw*p;if(K3<=bound)Zf array<ll,3>Wf{H6+h.dC,s.Gi+h.dGi,s.Ei+h.dEi}Xc ix=Wp;Y4 ix<=W6&&oldKey[ix]!=Wf)ix++Zr ix<=W6)Zf if(K3>0 Y6!Y1,h))Zf turn(s,w,h,p);Yr}{Z4 weak=Xx x,Zc y Y6 x==N||y==N)Zd 0.;Za q=res[x]+L6[y]H9;Zd q-(e&Xl*Ke*Yg+.002*((e Ji*Ke);}Vo opt=Xj{weak(xi,yj),weak(xj,yk),weak(xk,yi)});K3+=Y0 ceiling,weightR*opt)Zr K3<=H0 Xt x=Z3[L],y=Z3[D-1]Zr tick-dead[x][y]<timeoutR)K3-=caution*Tc;if(K3<=H0||!Y1,h))Zf if(K3>Zz Y6 branch)backup=more,Xv=Zz,K2=remain;Zz=K3;more=h;remain=Kf;arg1=x;arg2=y;}Vk h.a!=more.a||h.b!=more.b||h.c!=more.c){backup=h;Xv=K3;K2=Kf;}bound=Xj bound,H0-ceiling);}}Vf more.b Y6 Li(s,w,more,remain,Ls,Wp-1))Yr dead[arg1][arg2]=tick;if(backup.b&&!Td){Td=Kh if(Li(s,w,backup,K2,Ls,Wp-1))Yr}}}V8 inv;inv.a=V6;inv.c=V2;inv.b=cuts[1];inv.dC=-Ki;inv.dGi=-Jc;inv.dEi=-Je;turn(s,w,inv,-v);Yc}Ys Survival{Zc H1=0,n Z5,X1 Z5;Yu L9(Yw){++H1 Qd Jb=Xu,v=Ug(k+1)Zr n[u]&&X1[u]==v)n[u]++;Y5 n[u]=1,X1[u]=v;}}Za strength Y2 J7 n[a]&&X1[a]==b?Y0 1.,Za(n[a])/Xj H1,1)):0.;}}U7;Ys Trellis{using U64=Zu;Ze V1 M=3841,H=8192,K=12288,J=4096;Ys Arc{J1 v,Q5;};Ys Front{Zc tail,Yt;Za score;};Ys Set{U64 Wf;Zc head;ll U8;U64 sig;};Ys Map{Set Wr[M+1]Xc Yv=0;Zc Qp[H]={};X5 Ws[4][J],Yt[4][M+1];Yu Wt){Yv=0;memset(Qp,0,sizeof(Qp));memset(Ws,0,sizeof Ws)Wm slot(U64 x){Zq g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Y4 Qp[g]&&Wr[Qp[g]].Wf!=x)g=(g+1)&(H-1);Zd g Wm add(U64 x,U64 sig=0 Yb&i=Qp[slot(x)]Zr!i){i=++Yv;Wr[i]={x,-1,0,sig};Uc<4;b++H5&w=Ws[b][(sig>>(b*12))&(J-1)];Yt[b][i]=w;w=i;}}Zd i;}}tables[2];Front line[2][K];Arc choice Z5[K];X5 p[M]Z5;U64 Wf[512],Qx[M],tag Z5,K4[M]Xc n=0;Zc size=3840;Za Xz=0.283,Yt=Xz;Trellis(){RNG r(93979)Uf z=0;z<512;z++){Wf[z]=(Ka&~511ull)|z;if(z<505)tag[z]=Ka&~(U64(J-1)<<((z&3)*12));}}Yu save(Yw,Za Vc
Y6 Vc<Yt||n>=size||n>=M-1)Zd;copy_n(Jt,N,p[n++]);Yt+=(.985-Xz)/size;}Yu solve(Zk,Za Te,Zc U9=0,Za Z2=1.){copy_n(Jt,N,p[n])Xc r=n+1-U9;Wa(Qx,r,0);Wa(K4,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->Wt);x->Wr[x->add(0)].head=0;u[0]={N,-1,0}Vo Wh=Yg*Ke;Za Zz=Wd;Zc end=-1,idx=-1;Za Wg=0;Z4 w=[&]Y2{Zi h=Zl[a][b];Zd(h&Xl*Wh-(h Ji*Kn;}Xc by[M]Qd Y6!(k&3)&&Zv>Te)Xi y->Wt);Y9<r;j Hv v=p[j+U9][k];Qx[j]^=Wf[v];K4[j]^=tag[v];by[j]=y->add(Qx[j],K4[j])Wm q=0;Zc ref=Xu,Q1=k?Z3[k-1]:N;Wg+=w(Q1,ref)-Yn[k]*Ly[ref]*Xy*Z2;Zb h=1;h<=x->Yv;h++){Set&Q4=x->Wr[h]Zr Q4.head<0)Zf Uc<4;b++)Zb t=y->Ws[b][(Q4.sig>>(12*b))&(J-1)];t;t=y->Yt[b][t]){U64 Xo=Q4.Wf^y->Wr[t].Wf;Zc z=Xo&511 Zr(z&3)!=b||z>=N||Xo!=Wf[z]||lo[z]>k||hi[z]<k Ud Kf=-1e30;Zc arg=0;Zb i=Q4.head;i>=0;i=u[i].Yt Qh f=u[i].score+w(u[i].tail,z)Zr f>Kf)Kf=f,arg=i;}Kf-=Q4.U8*Ly[z]*Xy*Z2;Set&to=y->Wr[t];to.U8=Q4.U8+O[z]Zr q>=K)Zf choice[k][q]={(J1)z,(J1)arg};v[q]={z,to.head,Kf};to.head=q;if(t==by[r-1]Yb X1=k+1<N?Z3[Wz:N;Za f=Kf-Wg+w(z,X1)-w(ref,X1)Zr f>Zz)Zz=f,end=k,idx=q;}++q;}Vf!q)Xi Qg(J9;Qg(x,y);Vf end<0)Zd;Z4 ans=Z3;Yz=end;k>=0;k--H5 a=choice[k][idx];idx=a.Q5;ans[k]=a.v;Vf X4(ans)&&scoreF(ans)>s.F()+Wd Y6 fullCost(ans)<=B)s.Wt ans),Yj Vk Z2<2.5&&Zv<Te)solve(s,Te,U9,Z2==1.?1.5:2.5);}}};Ze Trellis net;Ys Flow{Zu known Z5[8]={};X5 Q5 Z5={},Le Z5={}Xc periods=0;Za turn=1.,nov=1.,response=1.,switched=-1.;Yu observe(Yw,Za Xp Yb dif=0,add=0,dist=0 Qd Jb=Xu,v=k==Hx?N:Z3[Wz;Zu&Qp=known[u][v/64],h=Qa(v&63);dif+=v!=Q5[u];add+=!(Qp&h);Qp|=h;dist+=Y0 12,abs(Le[u]-k));Le[u]=k;Q5[u]=v;Vf++periods==1)Zd;Za z=dif+.03*N;turn+=.2*(Za(dif)/N-turn);nov+=.2*(add/z-nov)Vo movement=V5 dist/(9.*z)-(1.23-.46*Xp),-.55,.55);response=exp(0.5625*movement)Vo detect=nov;if(switched<0&&Xp<Tb&&Xp>=.18&&detect<0.07){switched=Xp;Tb=Xp;}}}Kw;Ys Pivot{Zc mode=1,extent=12,outer=5;Zc every=2048,bias=5;Za heat=.35,Xz=.28;Ys Option{ll Xb;Za Wf;Zc cut,K3,risk,Xo;};Ys List{Option a[16]Xc n,edge;Yu put(Option q Yb j=n++;Y4 j&&a[j-1].Wf<q.Wf)a[j]=a[j-1],--j;a[j]=q;}};Ys Pick{V8 m;Zc mid=0,Xo=0;Za Xn=0,Wf=0;};Vh jitter(Za amp,Zq seed,Zc u,W2 amp*shock[((seed^Zq(u*509+v))*0x9e3779b9u)Hw];}Yq choose(Yw,Zh Zn&w,Zc h,Um,Za Jn,Za scatter,Zq seed,Pick&ans){List X2[41],Xg[41]Xc sizes[2]={};Vj Wh=Yg*Ke;Zh Yq clean=Qsum+s.G>=1.;V9 f=Z3[h-1],t=Z3[h];Zq base=Zl[f][t]Uf X3=0;X3<2;X3 Hv n=X3?N-h:h;Z4 groups=X3?Xg:X2;Zb Q6=0;Q6<=Y0 n-1,extent);Q6 Hv i=X3?h+Q6:h-Q6;Zc u=X3?Uq]:Uq-1]Zr Wx(u,h-1+X3)>8||(!Q6&&mode==2))Zf Z4&q=groups[sizes[X3]];q.n=0;q.edge=u Zr!Q6)q.put({0,0,h,0,0,0});Y5 Zb Wo=1;Wo<=Y0 n-Q6,outer);Wo Hv c=X3?i+Wo:i-Wo;V8 m;V6=X3?h:c;Jf=i;V2=(X3?c:h)-1 Zr!Y1,m))Xi Zc Xo=w.Vm(s,m,w.Vw(m),[]Wk{Yc}Hu Xo==w.X7 Xt p=c?Z3[c-1]:N,d=c<N?Z3[c]:N;Zq L8=Zl[p][d]+Zl[Uq-1]][Uq]];Zq Lf=X3?Zl[p][t]+Zl[Uq-1]][d]:Zl[p][Uq]]+Zl[f][d]Xc g=Zc(Lf&Xl-Zc(L8&Xl,r=Zc(Lf Ji-Zc(L8 Ji;ll money=(Yn[V2+1]-Yn Hz*(Yx[i]-Yx[V6])-(Yx[V2+1]-Yx Hz*(Yn[i]-Yn[V6]);q.put({money,g*Wh-r*Kn-money*Z2*Xy-Xo*Zw,c,g,r,Xo});Vf q.n)++sizes[X3];}}Xa<sizes[0];a++)Uc<sizes[1];b++H5&x=X2[a];Z4&y=Xg[b]Xc u=x.edge,v=y.edge Zr(u==f&&v==t)||(mode==3&&u!=f&&v!=t))Zf Zq e=Zl[Wc Xc g=Zc(e&Xl-Zc(base&Xl,r=Zc(e Ji-Zc(base Ji Vo center=g*Wh-r*Kn+Jn;Za noise=jitter(scatter,seed,J9 Vo Qw-1.e-12;Ya<x.n;i++H5&l=x.a[i]Zr clean&&l.Wf+y.a[0].Wf<cutoff)Xi Y9<y.n;j++H5&z=y.a[j]Zr clean&&l.Wf+z.Wf<cutoff)Xi V8 m;V6=l.cut;V2=z.cut-1;Jf=Kj+1;m.j=Vy;Jc=g+l.K3+z.K3;Je=r+l.risk+z.risk;Ki=l.Xb+z.Xb;Zc Xo=l.Xo+z.Xo;Za
d=Ub,1,Z2)-Zw*Xo;if(d+Jn<=0 Ud X9=d+Jn+noise;if(X9>ans.Wf)ans={m,h,Xo,d,X9},Qw-1.e-12;}}}Zd ans.mid!=0;}Yd apply(Ku,Zh Pick&ans H5&m=ans.m;Zc h=ans.mid;Z4 b=Lr Zr Jf<h)rotate(b+V6,b+Jf,b+h)Zr m.j>h)rotate(b+h,b+m.j,b+V2+1);s.W5(V6,V2);s.W4;w.L9(s,m,ans.Xo);}Yq drive(Ku,RNG&r,Za Uv,Um Yb h=1+Uy(Hx)Zr Wq&&Uy(8)<bias)h=Y0 Hx,Yi[BADA[Uy(Wq)]]+1);Pick a;Zq seed=Ka Zr!choose(s,w,h,Ls,coins[seed&4095]/Uv,heat/Uv,seed,a))Yc apply(s,w,a)Zr!w.X9)Yj Yr}};Yd refreshValues(Yw){Xa<N;++a){BESTV[a]=-1e9;Zb c:X6[a])BESTV[a]=Xj BESTV[a],sv(a,c)*Yg Us(a,c)-L7*L6[c]);}}Yd mirror(Ku,Zq Zs){mirrored=!mirrored;Qg(O,Ly);Qg(Qe,succ);Qg(Lz,L1);Ta(topo.Ym,topo.Qk);Vx Yb l=lo[i];lo[i]=Hx-hi[i];hi[i]=Hx-l;data0[i]={Zc(O Hz,H3};Qg(res[i],L6 Hz;xc[i]=0;Y9<i;j++){Qg(SR[i*N+j],SR[j*N+i]);Qg(Lg[W3,Lg[j]Hz;Qg(tax[W3,tax[j]Hz;Qg(Xd[W3,Xd[j]Hz;Qg(dead[W3,dead[j]Hz;}}Zb t=0;t<Ql;t Hv a Z5;Wa(a,N,-1);Yf Yb Qu[t]Zr v>=0)a[v]=u;}Ye Y3.Yt[u][t]=a[u];}Y3.indexRows();Z4 flip=[&](Zo&x){Ta(x.p.Ym,x.p.Qk);x.W5(0,Hx);};Qg(V0,Uj)Zr U7.H1){Survival tmp{};tmp.H1=U7.H1;Wa(tmp.X1,N,-1)Kv Yb b=U7.X1[a]Zr b>=0)tmp.X1[b]=a,tmp.n[b]=U7.n[a];}U7=tmp;Vf Kw.periods Yb L8 Z5;Wa(L8,N,N)Kv){L8[Kw.Q5[a]]=a;Kw.Le[a]=Hx-Kw.Le[a];}copy_n(L8,N,Kw.Q5)Kv){Kw.known[a][N/64]&=~(Qa(N%64));Uc<a;b++H5&x=Kw.known[a][b/64];Z4&y=Kw.known[b][a/64]Zr((x>>(b%64))^(y>>(a%64)))&1)x^=Qa(b%64),y^=Qa(a%64);}}}flip(s);flip(K1);w.Wt s)Qd)w.Y7[Wz=w.Y7[k]+w.D[k];Ya<Hf;i++)Ta(net.p[i],net.p[i]+N)Xc lower Z5,upper Z5;Yf Yb a=J8,b=Qi Uf v:Qe[u])a=Xj a,Vy+1);Vl[u])b=Y0 b,Vy-1);lower[u]=a;upper[u]=b;}Vj local=.47,dis=.65,Xb=.72;Ye V7(Xd[Wc>-100. Yb i=Kj,j=Vy;Z4 penalty=Xx a,Zc k,Zc d Yb Qo=k-(d<k)Vo charge=Za((Yn[k]-Yn[d])*Ly[a]-(Yx[k]-Yx[d])*O[a])*Xy;Zc Jl=Xj 0,Xj lower[a]-Qo,Qo-upper[a]));Zd Xb*V5 charge,-.4*Tc,2.*Tc)+dis*Tc*Y0 1.,.24*Jl);}Vo fee=Y0 penalty(u,j,i),penalty(v,i+1,j));Xd[Wc=sv(J9*Yg-Kt(J9-.075*tax[Wc-local*(fee+Tc*.55*abs(i-j)/N);}Jj;Jv;}Ze V1 archEvery=32,archLen=5;Ze constexpr Za archStart=.29,archHeat=1.3;Ja arch(Ku,RNG&r,Za Uv,Um Jb=Uy(N)Zr Wq&&Uy(3)Lj)u=BADA[Uy(Wq)]Xc v=Lt[Uy(32)]Vp;if(Uy(3)Lj&&nr[u]){v=u;u=invQ[v][Uy(Y0 nr[v],5))]Wm b=Kj+1,c=Vy Zr b+2>c)Lm l=Y0 b,1+Uy(archLen)),q=Y0 N-c,1+Uy(archLen)Hu Uy(2))l=Uj[u]Zr Uy(2))q=V0[v]Xc a=b-l,d=c+q;if(a<0||d>N)Lm lo0=Xj{b+1,J8-4,V3-5}),hi0=Y0{c-1,Qi+6,Vu+5}Hu hi0<lo0)Yc ll L=Un,R=Yn[d]-Yn[c],P=Ut,Q=Yx[d]-Yx[c]Xc V4[d-1],i=a?Z3[a-1]:N,j=d==N?N:Z3[d],f=Z3[b],t=Z3[c-1];Zq add=Zl[i][f]+Zl[t][j]+Zl[Wc;Zq sub=Zl[i][x]+Zl[u][f]+Zl[t][v]+Zl[y][j]Vo temp=archHeat/Uv;Za Zz=0;Pivot::Pick ans;Zb h=lo0;h<=hi0;h Hv k=Z3[h-1],z=Z3[h];Zq A=add+Zl[k][x]+Zl[y][z],B0=sub+Zl[k][z];V8 m;V6=a;Jf=b;m.j=c;V2=d-1;Jc=Zc(A&Xl-Zc(B0&Xl;Je=Zc(A Ji-Zc(B0 Ji;Ki=(Yn[h]-Yn[b])*P-(Yx[h]-Yx[b])*L+(Yx[c]-Yx[h])*R-(Yn[c]-Yn[h])*Q;Za K2=coins[Ka&4095]*temp;Za raw=Jc*Yg*Ke-Je*2.e-6-Ki*Z2*Xy+K2;if(raw+Zw*w.Vw(m)<=Zz)Zf V8 p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;Z4 no=[]Wk{Yc}Xc X2=w.Vm(s,p,w.Vw(p),no)Zr X2==w.X7 Xt Xg=w.Vm(s,p2,w.Vw(p2),no)Zr Xg==w.X7 Ud Xo=Ub,1,Z2)+K2-Zw*(X2+Xg)Zr Xo<=Zz||!Y1,p)||!Y1,p2))Zf Zz=Xo;ans={m,h,X2+Xg,Xo,Xo};Vf!ans.mid)Yc Pivot::apply(s,w,ans)Zr!w.X9)Yj Yr}Ys Drift{J1 lag[32]Z5;Zc at=0;Za ema=-1;Za observe(Yw,Zc n,Za goal,Zc Km,Za Tf,Za Q0 Yb different=0,index=at++%n;Vx Jb=Uq],v=Ug(i+1);different+=lag[index][u]!=v;lag[index][u]=v;Vf at<=n)Zd 1.;Za ratio=(different+.05*N)/(Km+.05*N)Vo ref=(N*(1.-exp(-Tf*8192*n*.46/N))+.05*N)/(goal+.05*N)Vo rel=V5 ratio/ref,.35,2.5)Zr ema<0)ema=rel;ema+=
.17*(rel-ema);Zd pow(ema,Q0);}}drift;Yd anneal(Zk,X8,Ll,Za heat=Ui,Za mu0=0.0 Y6 heat>.5&&N>=50)K0(Qm+s.G));Vj curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;V9 mode=1,Yy=4,bias=6;Vj factor=2.09,initprice=0.71,pEnd=0.747;scan=2;term=.6;Za qq=1./L4;Jm=29000/(qq*100+.002);U1){xc[i]=0;Y9<N;++j)Lg[W3=Zc(Jm*(qq*sv(i,j)-Kt(i,j)));}Jm*=Xy;Vj live=0.874,kept=1.4,rho=.27,Ky=.05;Za ema=-1;Zc hist Z5;Vx)hist[Uq]]=Ug(i+1);V9 chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Za&d:shock Qh u=(Zt(1048576)+.5)/1048576.;d=-log(-log(u));}weightR=.9;limitR=.5;pruneR=.7;Tc=Uo;layers=7;recovery=2.18;nextK=30;stepK=5;Tb=.34;Vj grantW=0.76,gateW=1,radiusW=1.5;V9 freq=8;caution=.6;timeoutR=17;Vj lose=2.52;invK=stepK;if(invK&&N>=50)Ur Vo Xp=0;Vj ramp=lose*1.875,pivot=.018;V9 liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Ya<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP=5;conf=1.5;Q1=.06;rent=.05;Zh Yq adapt=N>=20,Xq=heat>0.5;if(Xq){Ql=Y3.slot=0;Wa(V0,N,1);Wa(Uj,N,1);}Za Vg=0.001+38.0*Y0 0.01,Yg)Vo T0=adapt?Vg*(Xq?0.38:0.135):heat*estimateT0(s,Vb,1)Vo Tend=adapt?Vg*0.055:T0*1e-4;Za Uv=Ui/T0,adj=0.0;long X1=0;Za Xz=Zv,invDur=Ui/Xj 1e-9,Z1-Xz);Yj long Uw=0,Vd=0;Zn Ht;Zo peak;Za K5=-Z8;Zc arcs=0 Zj Zh Z4&Qp:succ)arcs+=Zc(Qp Yl);Zh Zq Zs=N<50?0u:(4*arcs<N?6:13);V9 fq=15-mode;if(Zs)initQ(Zs);Yq H2=Hg&&H6<=B;if(H2){Wa(Ht.U5,N,4);Ht.Wt s);Ht.U4=Kh Ye if(J8||Qi!=Hx)Ht.U4=Zp}Za control=Ui;Zc Wi=0;Vj extra=(Hg)?initialExtraPrice(s):0.0;Za Zw=0.0,Z2=Ui;Z4 Tg=[&](){H2=Zp if(!Wy)Zd;Z4 p=Qy(Z3)Zr X4(p)&&Uu<=B)s.Wt p);Y5 s=K1;Wy=0;Yj}Vo Jp=.625;Za Th=.45;Za wave=.34,wake=0;Zc pairA Z5,pairB Z5,paid Z5,np=0;Z4 clearWave=[&](Y6!Q3)Zd;Ya<np;i Hv a=pairA[i],b=pairB[i];SR[a*N+b]-=Zq(paid Hz<<17;Zl[a][b]-=Zq(paid Hz<<19;}Q3=Zp np=0;Lx.syncGE(Hu!Wy)Yj};constexpr Za sens=.92,goalTune=1.1,startLag=.28;V1 tau=15;Ze Pivot dual;RNG pivotRng(Vb.s^0xabb195c18ULL)Zj;;Vd++Y6(Vd&255)Lj Qh t=Zv;tick=1+timeoutR+Zc(Vd>>10)Lw*invDur;Xp=Vc;if(Q3&&(Vc>=wake||Vc>=Th||Vc>=Jp||Vc>=.965))clearWave(Hu H2&&!Q3&&Vc>=wave&&Vc<.925&&Vc+.01<Th&&Vc+.009<Jp){wave=Vc+.036;wake=Vc+.007;Zc amount=V5 Zc(1.8e6/Uv),60,520);Yz=1;k<N;k Hv a=Z3[k-1],b=Xu Zr trust[a]<8||pivotRng.Z0(10)Ud loss=res[a]+L6[b]-sv(W0*Yg+Kt(W0 Zr loss<-.55*Tc)Zf pairA[np]=a;pairB[np]=b;paid[np++]=amount;SR[a*N+b]+=Zq(amount)<<17;Zl[a][b]+=Zq(amount)<<19;}Q3=Kh Lx.Hy;Vf H2&&Vc>=Th&&Vc<.956&&!(Vd&16383)){Th+=.25;mirror(s,Ht,Zs);K5=-1e20;Z4 invert=[](Z4 Qp Yb Q5 Z5;Wa(Q5,N,-1);Vx)if(Qp[i]>=0)Q5[Qp[i]]=i;copy_n(Q5,N,Qp);};invert(hist);Yk<Y0 tau,drift.at);k++)invert(drift.lag[k]);Vf H2&&Vc>=archStart&&!(Vd&(archEvery-1)))Y9<Xj 1,256/archEvery);j++)Uw+=arch(s,Ht,Vb,Uv,Ls)Zr H2&&dual.mode&&Vc>=dual.Xz&&Vc<.982&&!(Vd&(dual.every-1))&&dual.drive(s,Ht,pivotRng,Uv,Ls))++Uw;if(Hg&&Vc>=.08+U7.H1*.15)U7.L9(s)Zr Hg&&!(Vd&16383))Kw.observe(s,Vc)Zr Hg Y6!Hf&&Vc>=net.Yt){K0(Yg);Jj;}net.save(s,Vc);Vf Hg&&Vc>=Jp&&Vc<.975&&!U0){Jp+=.085;Zo b=K1;Za f=U3;net.solve(b,Z1,Xj 0,Hf-960)Hu U3>f+Wd&&U3-s.F()+Zw*Wy>(Z2-1)*(K1.Xb-H6)*Xy){s=K1;if(H2){Wy=0;Ht.Wt s);}}Vf N>=20&&(Vd&16383)Lj Y6!Vd||(Vd&Ve==0)Jv;Vf Zs Y6(Vd&8191)Lj)updateCoalitions(s,Vb)Zr Xq&&(Vd&4095)Lj Qh f=s.F(Hu f>K5){peak=s;K5=f;Vf(Vd&Ve==0){Y3.save(peak);K5=-Z8;}Vf(Vd&511)Lj Jb=Jd Vd>>8)%N);rerank(s,u);rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,Zs);fillQ((u+1)%N,Zs);Vf Xq)Z2=Ui+initprice*extra*Xj 0.0,Ui-Vc/pEnd);Vk mu0>0.0)Z2=Ui+mu0*Xj
0.0,Ui-1.2*Vc);Vf H2 Qh u=Vc/stopsoft;if(u>=Ui)Tg();Y5{if(Vd&&!Wy)++Wi;if(Vd&&(Vd&8191)Lj){control=V5 control*exp(.10*(CH*.18-Wi/32.0)),.04,4.0);Wi=0 Zr!Ht.U4&&(Vd Vp)Lj)Ht.adjust(s);}Zw=Vg*.075*.25*control*pow(2.0/.075,u*u);}Vf adapt&&Vd&&(Vd&8191)Lj Qh rate=(Uw-X1)/8192.0;Za decay=Zs&&Xq?fade:0.01;Za Tf=factor*(Zs?1.2:Ui)*(Xq?0.019:0.003)*pow(decay,Vc*(1+curve*(1-Vc))*cooldown)Xc changes=0;Vx Yb&h=hist[Uq]],v=Ug(i+1);changes+=h!=v;h=v;}Za goal=N*(1-exp(-kept*Tf*8192/N))Vo ratio=changes/(goal+.02)Zr Hg){ratio*=Kw.response;if(Vc>=startLag)ratio*=goalTune*drift.observe(s,tau,goal,changes,Tf,sens);Vf ema<0)ema=ratio;ema+=(ratio-ema)*rho;Za step=V5-Ky*log(.025+live*ema+(1-live)*rate/(Tf+1e-6)),-.06,.06);adj=V5 adj+step,-1.8,Ui);X1=Uw;}Uv=Ui/(T0*pow(Tend/T0,Vc)*exp(adj));}Lh=recovery/Uv;V8 m;Za Wg=-1;if(Zs&&Vd%GRate==0 Y6!heatBath(Ju,Uv,Z2,H2?Zw:0,Wg))Zf}Vk Zs&&(Vb.s>>60)<(Zq)mode Y6!((Vb.s&7)?braid(Ju,Yy,bias):four(Ju,Yy,bias)))Zf}Vk Zs&&Jd Vb.s>>60))<mode+fq Y6 Wk(Vb.s>>48&15)<chance Y6!fan(Ju,Uv,Ls*Y0 10,Wy),Wg))Zf}Vk!quick(Ju))Zf}Vk!propose(Ju,Zs)Ud d=Ub,1,Z2)Zr H2 Yb L8=Ht.Vw(m)Vo Jn=Hs;Z4 rescue=[&](Za bump Y6 Xw||Xp<pivot)Zd;Za grant=Jn*(lose+Xp*Xp*ramp)Zr Xp>=Tb+.01&&d+grant<=bump&&Jd Vb.s>>34)&15)<freq Y6 d+grant+radiusW*Tc<=bump)Zd;Z4 loss=[&]Y2{if(a<0||b>=N)Zd 0.;Zc V4[b]H9;Zd res[x]+L6[y]-(e&Xl*Ke*Yg+(e Ji*Kn;}Vo opt=Xj{loss(V6-1,Jf),loss(V2,V6),loss(Jf-1,V2+1)});grant=gateW*grant+grantW*opt;Vf d+grant>bump&&Y1,m)){W6=Xp>=Tb?layers:0;if(Li(s,Ht,m,d+Jn,Ls,W6)){++Uw Zr!Wy)Yj}}}Zr d+Jn+Zw*L8<=0){rescue(0);Zf}Z4 U6=Xx x){Zd d+Jn<=Zw*x;}Xc Xo=Ht.Vm(s,m,L8,U6)Zr Xo==Zn::X7||U6(Xo)Y6!Xw&&Xp>=pivot Yb z0=Z3[V6],z1=Z3[Jf]Xc pay=Ht.U4?0:Ht.Xd[V6]*Ht.Xe(z0,V6+V2+1-Jf)+Ht.Xd[Jf]*Ht.Xe(z1,V6);rescue(Zw*(pay-L8));}Zf Vf!(Xw==2?fourPrec(W1:Xw?Kz(W1:Y1,m))Y6!Xw&&Zc(Vb.s>>50&15)<liftR&&lift(s,m,Ht,Jn,Ls,Vb)){Uw++Zr!Wy)Yj}Zf Vf!Xw)turn(s,Ht,m,Xo);Y5{Vq;Ht.L9(s,m,Xo);}}Y5{if(d<0&&d+(Hs)<=0)Zf if(!Q2(W1)Zf Vq;}Uw++Zr!Wy&&(d>0||H2||Z2!=Ui)&&H6<=B)Yj}clearWave();Tg();Yj Wq=0;}Ze uint16_t J2 Z5 Z5;Vi Vn=0;Yd buildNetEdges(Y6!Hf){Vn=0;Zd;}U1)memset(J2[i],0,sizeof(uint16_t)*N)Uf r=0;r<Hf;++r){Zh X5*Qp=net.p[r];Yk+1<Hi)J2[Qp[k]][Qp[Wz]++;}Vn=Hf;}Lk J3 Y2{if(a<0||b<0||a>=N||b>=N||!Vn)Zd 0.0;Zd Y0 Ui,Za(J2[a][b])/Vn);}Ys Band{using U64=Zu;Ys Kg{U64 a,b;Kg operator&(Kg x)J7{a&x.a,b&x.b};}Kg operator|(Kg x)J7{a|x.a,b|x.b};}Yu mark(Zc k){(k<64?a:b)|=Qa(k&63);}Yu del(Zc k){(k<64?a:b)&=~(Qa(k&63))Wm Ws()J7 a?Xm(a):64+Xm(b)Wm pop(Y6 a Yb i=Xm(a);a&=a-1;Zd i Wm i=Xm(b)+64;b&=b-1;Zd i;}Yq has(Zc k)J7((k<64?a:b)>>(k&63))&1 Wm Yv()J7 __builtin_popcountll(a)+__builtin_popcountll(b);}operator Yq()J7 a||b;}};Ze Kg Y7(Zc i){Zd{i<64?(Qa i)-1:Hc,i<=64?0ULL:(Qa(i-64))-1};}Ze V1 M=128,H=1<<16,W=1024,K=24;Ys Job{Zc at,to,early,late,Q4,X1,Wo,Z1;ll o,p;Kg Qe,pref;};Ys Line{Kg rem,due;Zc tm,X1;Zq hash;Za Xn;};Ys Ed{Za raw,f;Zq code;Zc src;J1 J4;};Ys Back{J1 father,J4;}Xc Yy=244,degree=15,Jo=112,cap=6;Za W7=1.;Za fee=0.188,noise=.044,alpha0=.24,disp=.12;Zc cutbin[W*(K+8)]Vo margin=.11,bins=126;Za noise0[4096]Vo wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Z5={}Xc tries=5,land=2;Za breadth=1.04,capRange=.6,wide=1.4;Hl>select(Yw,X8 Yb n=Y0{N,126,Jo/2+Zt(Jo)}Hu Qc>=chance Yb Xz=Zt(N-n+1)Zr Zt(5)Lj)Xz=Zt(2)?0:N-n;Wa(brk,N,1);Zd{Xz,Xz+n}Wm Yv=Y0 land,(n+10)/11)Vo K6=Uo,cash Z5,Kf Z5;Zc Ko Z5,center[2]Xc X2=N,Xg=0;Zb i=1;i<N;i Hv a=Uq-1],b=Uq]Vo ev=sv(W0*Yg-Kt(W0;cash[i]=(ev-grip*(res[a]
+L6[b]))/K6+mix*(Vn?J3(W0:U7.strength(W0);Ko[i-1]=i;}cash[0]=.5;Za g=1.e6;Zc Ws=Zt(N),Xv=Zt(N)Uf r=0;r<tries;r Hv i=1+Zt(Hx),a=Uq-1]Xc num=Y0 Jz[a],14)Zr!num Xt u=X6[a][Zt(num)]Xc j=Kj Zr!j||abs(j-i)<n/6||abs(j-i)>capRange*N Ud b=cash[i]+cash[j]+(res[a]+L6[u]-sv(a,u)*Yg+Kt(a,u))/K6;if(b<g)Ws=i,Xv=j,g=b;}center[0]=Ws;center[1]=Xv;Za fuzz=wobble*(.5+Qc)Vo w=wide*Y0 N,Xj n,Zc(n*(1+Qc))))Uf i=1;i<N;++i Yb d=N;Y9<Yv;j++)d=Y0 d,abs(i-center[j]))Vo z=(d*Yv-.42*n)/w;Za near=z;Kf[i]=near+breadth*cash[i]-fuzz*shock[Va Vp];brk[i-1]=0;}J0(Ko,Ko+n-1,Ko+Hx,[&]Y2{Zd Kf[a]<Kf[b];});Yk<n-1;k Hv i=Ko[k];X2=Y0 i,X2);Xg=Xj i,Xg);brk[i-1]=1;}X2=Xj 0,X2-1);Xg=Y0 N,Xg+1)Zr X2<n/6)X2=0;if(N-Xg<n/6)Xg=N;Zd{X2,Xg}Wm K7=0,tab[H]={},loc[H],own Z5,Q7[M],Uk;Zq Wf[M]Vo Xn[M][M],share[M],Q1[M],Wh,K6;ll po[M],pp[M]Xc pi[M];Job J4[M];Ed pool[W*(K+8)];Line X0[W],after[W];Back route[M][W];Band(){RNG gen(212733)Zj Z4&x:Wf)x=gen.Yt();}Za w Y2 Zh{Zi e=Zl[a][b];Zd(e&Xl*Wh-(e Ji*Kn;}Yu prepare(Yw,X8,Zc l,Zc r,Yq rev){K6=Uo;Wh=Yg*Ke;Zc m=0;Wa(own,N,-1)Uf i=l;i<r;Yb j=i+1;Y4 j<r&&!brk[j-1])++j;Job&z=J4[m++];z.at=i;z.to=j;i=j;}Uk=m;if(rev)Ta(J4,J4+m);po[0]=pp[0]=pi[0]=0;Ya<m;i++H5&z=J4[i]Xc a=z.at,b=z.to;Zc low=0,K5=N;Wl Jb=Xu;own[u]=i;low=Xj low,J8-k+a);K5=Y0 K5,Qi-k+a);}z.Wo=b-a;z.early=rev?r-K5-z.Wo:low-l;z.late=rev?r-low-z.Wo:K5-l;z.o=Un;z.p=Ut Zr rev)Qg(z.o,z.p);z.Q4=Z3[rev?b-1:a];z.X1=Z3[rev?a:b-1];po[i+1]=po[i]+z.o;pp[i+1]=pp[i]+z.p;pi[i+1]=pi[i]+z.Wo;Q7[i]=i;}sort(Q7,Q7+m,Lu){Zd J4[i].late<J4[j].late;});Ya<m;i++)J4[Q7[i]].Z1=i;Zc Vw=l?Z3[l-1]:N,Yt=r<N?Z3[r]:N;J4[m].X1=rev?Yt:Vw;J4[m].Q4=rev?Vw:Yt;Z4 arc=[&]Y2{Zd rev?w(b,a):w(W0;};Xa<=m;a++Jb=J4[a].X1,b=a==m?0:a+1,v=J4[b].Q4;Za z=arc(J9;Q1[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(rev?L6[u]-res[v]:res[u]-L6[v]))+alpha0*(rev?L6[u]:res[u]));}Ya<=m;i++){Job&d=J4[i];d.pref={};d.Qe={}Zr i<m)Yz=d.at;k<d.to;k Hv v=Xu;Zb a:(rev?succ[v]:Qe[v])H4 own[a]>=0&&own[a]!=i)d.Qe.mark(own[a]);}Za Qf[K]Xc nn=0,ind[K]Xc k=i==m?0:i+1;Y9<=m;j++Qh Vm=arc(d.X1,J4[j].Q4)-Q1[j]+share[j?j-1:m]-share[i];Xn[W3=Vm/K6;if(Vn&&j!=m&&j!=i&&j!=k Qh ns=rev?J3(J4[j].Q4,d.X1):J3(d.X1,J4[j].Q4)Zr ns>0.01)Vm+=0.12*K6*ns;Vf j==m||j==i||j==k Ud z=Vm-disp*K6*(.014*abs(pi[k]-pi[j])+.2*Y0 4,Xj{0,J4[j].early-pi[k],pi[k]-J4[j].late}))Hu nn==degree&&Qf[nn-1]>=z Xt t=Y0 nn,degree-1);Y4 t&&Qf[t-1]<z)Qf[t]=Qf[t-1],ind[t]=ind[t-1],--t;Qf[t]=z;ind[t]=j;nn=Y0 nn+1,degree);}Y9<nn;j++)d.pref.mark(ind[j]);}}Yu scan(Zk,X8,Zc l,Zc r,Yq rev,Za Te){prepare(s,Vb,l,r,rev)Xc m=Uk;Line*x=X0,*y=after;x[0]={Y7(m),Y7(m),0,m,0,0}Xc n=1,Zz=-1,ix=0;Za K5=1.e-12,low=-1.;Zc owner=0,id0=-1;Za ev=fee*K6*(.4+1.2*Qc),eta=noise*K6*1.7*Qc Vo inv=W7*Xy/K6;ev/=K6;eta/=K6;Ya<4096;i++)noise0[i]=eta*shock[Va Vp];Yk<m&&n;k++Y6!(k&3)&&Zv>Te)Xi Zc num=0;K7++Xc counts[256]={}Vo floor=low-margin;Kg suffix={~Y7(k+1).a&Y7(m).a,~Y7(k+1).b&Y7(m).b};Y9<n;j++H5&t=x[j];Kg a=t.rem;Zc w=Q7[t.due.Ws()],expires=J4[w].late,at=t.tm;if(expires<at Xt v=t.X1;Kg heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Xc gaps=heads.Yv();Kg Kp=(heads|J4[v].pref)&a;Zc base=heads.Ws(Hu base+1<m&&a.has(base+1))Kp.mark(base+1)Zr expires==at)Kp={},Kp.mark(w);Y4 Kp Yb i=Kp.pop();Z4&z=J4[i]Zr z.early>at||z.late<at||(i!=w&&expires<at+z.Wo)||(z.Qe&a)Xt g=gaps+Zc(i&&a.has(i-1))+Zc(a.has(i+1))-1;if(g>cap)Zf ll C=0;if(i!=base){Kg b=a&Y7(i);Y4 b Jb=b.Ws()Xc e;if(u<64){U64 Qx=(~b.a)&(Hc<<u)Zr Qx){e=Xm(Qx);b.a&=(Hc<<e)Lp{e=64;b.a=0;}}Y5{U64 Qx=(~
b.b)&(Hc<<(u-64));e=64+Xm(Qx);b.b&=(Hc<<(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Za d=t.Xn+Xn[v][i]-C*inv;Kg tail=a;tail.del(i)Zr tail.a==suffix.a&&tail.b==suffix.b Qh Xb=d+Xn[i][Wz Zr Xb>K5)K5=Xb,Zz=k,owner=j,id0=i;}Zq h=t.hash^Wf[i]Xc b=(h+Wf[i]*13585u)Hw;Za fit=d-ev*g+noise0[Va&4095]Zr fit<floor&&n>Yy/2&&h!=0 Xt e;if(tab[b]==K7&&pool[loc[b]].code==h&&pool[loc[b]].J4==i){e=loc[b]Zr d<=pool[e].raw)Zf counts[cutbin[e]]--Lp tab[b]=K7,loc[b]=e=num++Xc bin=84+Zc(V5(fit-low)*bins,-84.,171.));counts[bin]++;cutbin[e]=bin;pool[e]={d,fit,h,j,(J1)i};}}Zc cap=Yy,K8=255;Y4 K8>0&&cap>counts[K8])cap-=counts[K8--]Zr num>=Yy)low+=(K8-84)/bins;Y5 low=Xj-2.5,low-.2);n=0;Xa<num&&n<Yy;a Hv b=cutbin[a]Zr b<K8||(b==K8&&--cap<0)Xt j=n++;Z4&c=pool[a]Xc i=c.J4;Z4&z=J4[i];Z4&t=y[j];t=x[c.src];route[k][j]={(J1)c.src,(J1)i};t.Xn=c.raw;t.rem.del(i);t.due.del(z.Z1);t.tm+=z.Wo;t.X1=i;t.hash=c.code;}Qg(x,y);Vf Zz>=0 Yb ids[M];ids[Zz]=id0;ix=owner;Yz=Zz-1;k>=0;k--H5 z=route[k][ix];ids[k]=z.J4;ix=z.father;}Z4 p=Z3;Zc a=rev?r-pi[Zz+1]:l;Yk<=Zz;k++H5&z=J4[ids[rev?Zz-k:k]]Uf j=z.at;j<z.to;j++)p[a++]=Z3[j];Vf!X4(p))Zd;if(Uu>B)W7=Y0 32.,W7*1.35);Y5{W7=Xj 1.,W7*.91)Zr scoreF(p)>s.F()+1.e-12)s.Wt p),Yj}}}Yu apply(Zk,X8,Za Te){Y4 Zv<Te H5[l,r]=select(s,Vb)Xc a=r-l;scan(s,Vb,l,l+a,Zt(2),Te);}}};Yd polish(Zk,Ll){Z7>firstSucc(N),lastPred(N);Yq K9=Kh Y4 K9&&Zv<Z1){K9=Zp Xa<N&&Zv<Z1;a++)Zb Wo=1;Wo<=4;Wo++)Zb dir=0;dir<2;dir++)Zb d=1;d<N;d++){V8 m;Xw=0;if(dir==0){V6=a;Jf=a+Wo;V2=Jf+d-1 Lp{Jf=a;V2=a+Wo-1;V6=a-d;Vf V6<0||V2>=N||Jf>V2)Xi Wn Zr Ub,1)>Wd&&Q2(W1){Vq;K9=Kh}Vf Zv>=Z1)Xi U1 Yb fs=N,lp=-1;Vl[Uq]])fs=Y0 fs,Vy)Uf u:Qe[Uq]])lp=Xj lp,Kj);firstSucc[i]=fs;lastPred[i]=lp;}Xa+2<N&&Zv<Z1;++a Yb x=Z3[a],cMax=Y0{Hx,hi[x],firstSucc[a]-1})Uf c=a+2;c<=cMax;++c Yb y=Z3[c]Zr lo[y]>a||lastPred[c]>=a)Zf V8 m{};Xw=1;V6=a;Jf=-1;V2=c;deltaSwap(W1 Zr Ub,1)>Wd&&L5(W1){Vq;K9=Kh Xi}}}}Yj}Yd Qj(Zo&W8,Qs&We){Zo W9;W9.Wt We);Yq improves=W8.Xb>B?W9.Xb<W8.Xb:W9.Xb<=B&&W9.F()>W8.F()+Wd;if(improves&&X4(We)){W8=Lo(W9);Yp(W8);}}Yd mergeChains(Zk,X8,Zc X2,Zc Xg,Za Ha){Ys Chain{Z7>jobs,required;Zg<ll>U8{0};}Ul[2];Z7>color(N,-1),Qf(N,0)Xc X3=0;V9 run=1+Zt(6);Yz=X2;k<Xg;Yb Te=Y0 Xg,k+1+Zt(run))Zj;k<Te;++k Yb v=Xu;Chain&c=Ul[X3];color[v]=X3;c Qb.Ks;Qf[v]=Zc(c Qb Yl);c.U8.Zm c.U8.Hd+Jg);}X3^=1;Vf Ul[1]Qb.Xr)Zd;Zb d=0;d<2;++d)Zb v:Ul[d]Qb Yb need=0;Vr)if(color[u]==1-d)need=Xj need,Qf[u]);Ul[d].required.Zm need);}V9 n0=Ul[0]Qb Yl,n1=Ul[1]Qb Yl,stride=2*(n1+1);Vj Xk=-1e100;Zg<Za>dp((n0+1)*stride,Xk);Zg<Zq char>Qr(dp Yl,0);V9 Vw=Ug(X2-1),after=Ug(Xg);Vj gainWeight=Qm+s.G);Z4 arc=Xx u,W2 gainWeight*sv(J9 Us(J9;};dp[0]=dp[1]=0;Ya<=n0;++i)Y9<=n1;++j Yb U9=i*stride+2*j,k=X2+i+j;if(dp[U9]==Xk&&dp[U9+1]==Xk Xt prev0=i?Ul[0]Qb[i-1]:Vw,prev1=j?Ul[1]Qb[j-1]:Vw;ll ctx=L0+Yn[X2]+Ul[0].U8[i]+Ul[1].U8[j]Uf d=0;d<2;++d Yb h=d?j:i,other=d?i:j;Zh Chain&c=Ul[d]Zr h==Zc(c Qb Yl)||c.required[h]>other Xt v=c Qb[h]Zr k<V3||k>Vu Ud f0=dp[U9]+arc(prev0,v),f1=dp[U9+1]+arc(prev1,v)Xc dest=d?U9+3:U9+stride;dp[Ln=Xj f0,f1)-Ha*Za(ctx*Ua)/B;Qr[Ln=f1>f0;}}Zc i=n0,j=n1,off=i*stride+2*j;Zc d=dp[off+1]+arc(Ul[1]Qb.Hd,after)>dp[off]+arc(Ul[0]Qb.Hd,after);Z7>p=Z3;Yz=Xg-1;k>=X2;--k Yb Q5=Qr[i*stride+2*j+d];Hh=d?Ul[1]Qb[--j]:Ul[0]Qb[--i];d=Q5;}Qj(s,p);}Yd Hb(Zk,X8,Zc Yy,Zc maxRun,Za Ha,Ll){Ys Unit{Zc begin,end,earliest,latest;ll U8,Z2;};Zg<Unit>Uk;Z7>owner(N);Xa<N;Yb b=Y0 N,a+1+Zt(maxRun));Unit u{a,b,0,N,Un,Ut}Uf h=a;h<b;++h Yb v=Z3[h];owner[v]=Uk Yl
;u.earliest=Xj u.earliest,V3-(h-a));u.latest=Y0 u.latest,Vu-(h-a));}Uk.Zm u);a=b;}V9 n=Uk Yl;Yy=Y0 Yy,n);V9 masks=1<<(Yy-1),Jo=2*Yy,Wr=masks*Jo;Vj Xk=-1e100;Z7>needed(n*Yy,0)Uf X0=0;X0<n;++X0)Zb t=0;t<Yy&&X0+t<n;++t){Zh Unit&u=Uk[X0+t]Uf h=u.begin;h<u.end;++h)Zb p:Qe[Z3[h]]Yb idx=owner[p]Zr idx>=X0&&idx!=X0+t)needed[X0*Yy+t]|=1<<(idx-X0);}}Vj Wh=Qm+s.G);Zg<Za>link(n*(4*Yy+1));Xa<n;++a)Zb b=Xj 0,a-2*Yy);b<Y0 n,a+2*Yy+1);++b Yb x=Z3[Uk[a].end-1],y=Z3[Uk[b].begin];link[a*(4*Yy+1)+2*Yy+b-a]=Wh*sv(x,y)Us(x,y);}Zg<Za>dp(Wr,Xk),Yt(Wr);Zg<Zq J1>back((n+1)*Wr);Z7>Yv(masks),advance(1<<Yy)Uf m=1;m<masks;++m)Yv[m]=Yv[m>>1]+(m&1)Uf m=1;m<(1<<Yy);++m)advance[m]=(m&1)?1+advance[m>>1]:0;dp[Yy-1]=0;Zb Q8=0;Q8<n;++Q8 Y6(Q8&7)Lj&&Zv>=Z1)Zd;fill(Yt.Ym,Yt.Qk,Xk)Uf m=0;m<masks;++m Yb X0=Q8-Yv[m]Zr X0<0||X0>=n Xt Q9=m<<1;if(n-X0<Yy&&(Q9>>(n-X0))Xt Qo=Uk[X0].begin;ll ctx=L0+Yn[Qo]Uf Qx=Q9;Qx;Qx&=Qx-1){Zh Z4&u=Uk[X0+Up(Qx)];Qo+=u.end-u.begin;ctx+=u.U8 Wm Jq=((1<<Y0 Yy,n-X0))-1)&~Q9 Zj;Jq;Jq&=Jq-1 Yb t=Up(Jq),b=X0+t Zr(needed[X0*Yy+t]&~Q9)||Qo<Uk[b].earliest||Qo>Uk[b].latest Xt combined=Q9|(1<<t),Q6=advance[combined],dest=(combined>>(Q6+1))*Jo+Yy+t-Q6;Za Zz=Xk;Zc Q1=0;Zb z=0;z<Jo;++z Qh Kf=dp[m*Jo+z]Zr Kf==Xk Xt a=X0+z-Yy;if(a>=0)Kf+=link[a*(4*Yy+1)+2*Yy+b-a]Zr Kf>Zz){Zz=Kf;Q1=m*Jo+z;}Vf Zz==Xk)Zf Zz-=Ha*Za(ctx*Uk[b].Z2)/B;if(Zz>Yt[Ln){Yt[Ln=Zz;back[(Q8+1)*Wr+Ln=Q1;}}}dp.Qg(Yt)Wm z=max_element(dp.Ym,dp.Ym+Jo)-dp.Ym Zr dp[z]==Xk)Zd;Z7>p(N)Xc end=N;Zb Q8=n;Q8>0;--Q8 Yb X0=Q8-Yv[z/Jo],idx=X0+z%Jo-Yy;Zh Z4&u=Uk[idx];end-=u.end-u.begin;copy(Lr+u.begin,Lr+u.end,p.Ym+end);z=back[Q8*Wr+z];}Qj(s,p);}Yd exactBudget(Zk Y6 N>18||H6<=B)Zd;V9 size=1<<N;Zg<ll>ctx(size,L0),Zz(size,B+1);Zg<Zq char>Qr(size);Z7>need(N,0);Wv)Zb p:Qe[v])need[v]|=1<<p;Zz[0]=0;Zb Vs=0;Vs<size;++Vs Y6 Vs)ctx[Vs]=ctx[Vs&(Vs-1)]+O[Up(Vs)]Zr Zz[Vs]>B Xt Qo=__builtin_popcount(Vs)Uf X2=(size-1)^Vs;X2;X2&=X2-1 Yb v=Up(X2)Zr(need[v]&~Vs)||Qo<V3||Qo>Vu)Zf ll Xb=Zz[Vs]+ctx[Vs]*Ua+Jg*POUT[v]Xc dest=Vs|(1<<v)Zr Xb<Zz[Ln){Zz[Ln=Xb;Qr[Ln=v;}}Vf Zz.Hd<=B){Z7>p(N)Xc Vs=size-1;Yz=Hx;k>=0;--k){Hh=Qr[Vs];Vs^=1<<Hh;}s.Wt p);Yj}}Ja smallSearch(Zk,Ll){Z7>We(N),need(N);Wv)Vr)need[v]|=1<<u;Zq visits=0;Yq stopped=Zp Z4 dfs=[&](Z4&&self,Zc k,Zc Vs,ll ctx,ll Xb,Za g,Za e)->Yu{if((++visits&4095)Lj&&Zv>=Z1)stopped=Kh if(stopped||Xb>B)Zd;if(k==N Qh f=logq(g)-Za(Xb)/B-0.002*e;if(f>U3){s.Wt We);Yj}Zd;}Wv H4!(Vs&(1<<v))&&Vu<k)Zd;Wv Y6(Vs&(1<<v))||(need[v]&~Vs)||V3>k Xt X1=k?We[k-1]:-1;We[k]=v;self(self,k+1,Vs|(1<<v),ctx+Jg,Xb+Ua*ctx+POUT[v]*Jg,g+sv(X1,v),e+rv(X1,v));}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;}Yd exactWindowDP(Zk,Ll Y6 Zv>=Z1)Zd;Zg<Z7>>C(N+1);Zg<ll>forcedO(N+1,L0)Xc maxC=0;Yk<=Hi){Wv Y6 Vu<k)forcedO[k]+=Jg;Vk V3<k&&Vu>=k)C[k].Ks;}maxC=Xj maxC,Wk C[k]Yl)Zr maxC>20)Zd;}Zg<Z7>>bitOf(N+1,Z7>(N,-1));Yk<=Hi)Uc<Wk C[k]Yl;++b)Hk[C[k][b]]=b;Z4 solveLinear=[&](Za Wh,Za Z2)->Z7>{Ys St{Zi Vs;X5 X1;Za Kf;Zc Qr;};Zg<Zg<pair<X5,X5>>>K4(N+1);Zg<Zg<St>>lay(2);lay[0].Zm{0u,-1,0.0,-1});V1 HSIZE=1<<20,MAX_ST=24000;Zg<Zu>hkey(HSIZE,Hc);Z7>hval(HSIZE,-1),touched;touched.reserve(16384);Yk<Hi Y6(k&7)Lj&&Zv>=Z1)Zd{}Xc mustBitMask=0,Jr=-1;Z7>elig;Wv)if(V3<=k&&Vu>=k){elig.Ks Zr Vu==k Y6 Hk[v]>=0)mustBitMask|=1<<Hk[v];Y5 Jr=v;}}Zc szK=Wk C[k]Yl,nextBit[22];Uc<szK;++b)nextBit[b]=bitOf[Wz[C[k][b]];Ys EI{Zc v,ob,nb;Zi preq;};Zg<EI>einf;Zb v:elig){Yq blk=Zp Zi preq=0;Vr Y6 Qi<k Xt bu=Hk[u]Zr bu>=0)preq|=1u<<bu;Y5{blk=Kh Xi}Vf!blk)einf.Zm{v,Hk[v],bitOf[Wz[v],preq
});}Z4&curL=lay[k&1];Z4&Js=lay[!(k&1)];Js.clear()Uf Qo:touched){hkey[Qo]=Hc;hval[Qo]=-1;}touched.clear()Uf si=0;si<Wk curL Yl;++si){Zh St&st=curL[si];Zi missM=Kr mustBitMask&~st.Vs;Zc nMiss=__builtin_popcount(missM)+(Jr>=0?1:0)Zr nMiss>1)Zf ll ctx=forcedO[k];Zi mm=st.Vs,proj=0;Y4 mm Yb b=Up(mm);mm&=mm-1;ctx+=O[C[k][b]]Xc nb=nextBit[b]Zr nb>=0)proj|=1u<<nb;}for(Zh Z4&ei:einf Yb v=ei.v;if(ei.ob>=0&&((st.Vs>>ei.ob)&1u))Zf if(nMiss==1 Y6 Jr>=0 Y6 v!=Jr)Zf}Vk ei.ob<0||!((missM>>ei.ob)&1u))Zf Vf(ei.preq&~st.Vs)!=0)Zf Zi nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Vo lk=st.X1>=0?(Wh*sv(st.X1,v)Us(st.X1,v)):0.0;Za nv=st.Kf+lk-Z2*Za(ctx*Ua+Jg*POUT[v])*Xy;Zu Wf=((Zu)nm<<10)|(Zu)(v+1)Xc h=Jd Wf*0x9e3779b97f4a7c15ULL)>>(64-20));Y4 hkey[h]!=Hc&&hkey[h]!=Wf)h=(h+1)&(HSIZE-1)Zr hkey[h]==Hc){hkey[h]=Wf;hval[h]=Wk Js Yl;touched.Zm h);Js.Zm{nm,(X5)v,nv,si})Lp{Zc ix=hval[h]Zr nv>Js[ix].Kf){Js[ix].Kf=nv;Js[ix].Qr=si;}}}Vf Js.Xr)Zd{}Zr Js Yl>MAX_ST){J0(Js.Ym,Js.Ym+MAX_ST,Js.Qk,[](Zh St&a,Zh St&b){Zd a.Kf>b.Kf;});Js.U2(MAX_ST);}K4[Wz.reserve(Js Yl)Zj Z4&v:Js)K4[Wz.emplace_back(v.X1,v.Qr);}Z4&fin=lay[N&1]Zr fin.Xr)Zd{}Xc bi=0;Zb i=1;i<Wk fin Yl;++i)if(fin[i].Kf>fin[bi].Kf)bi=i;Z7>ord(N)Xc ci=bi;Yz=N;k>=1;--k){ord[k-1]=K4[k][ci].Ws;ci=K4[k][ci].Xv;}Zd ord;}Vo Z2=Ui;Zb it=0;it<5&&Zv<Z1;++it Qh Wh=Qm+(U0?s.G:K1.G));Z4 p=solveLinear(Wh,Z2)Zr p.Xr)Xi ll c=Uu Vo prevBest=U3;Qj(s,p)Zr c>B)Z2=Y0 1e6,Z2*2.5+0.5);Vk Z2>Ui)Z2=Xj Ui,0.5*(Ui+Z2));Vk it>=1&&fabs(U3-prevBest)<Wd)Xi}}Zc main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Vj TL=atof(envs("ROUTE_TL","4.75"));RNG Vb(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);readAll();N=Wk Xs;L0=Xs;B=Xs;Qv.U2(N);O.U2(N);Ly.U2(N);POUT.U2(N);Qsum=0;Vx){Qv[i]=readReal();O[i]=Xs;Ly[i]=Xs;POUT[i]=Xs;Qsum+=Qv[i];anchorCost+=Ly[i]*L0+O[i]*POUT[i];}SR.assign(Zx)N*N,0)Kb<Zx)N*N;i++)SR[i]=Y0 readMilli(),100000u)Kb<Zx)N*N;i++)SR[i]|=Y0 readMilli(),1000u)<<17;Zc M=Wk Xs;succ.Ww,{});Qe.Ww,{})Uf e=0;e<M;e++Jb=Wk Xs-1,v=Wk Xs-1;succ[u].Ks;Qe[v].Zm u);}lo.U2(N);hi.U2(N);Vx){lo[i]=Wk Xs-1;hi[i]=Wk Xs-1;}U=Qsum+100.0*(Hx);Xy=Ui/(Za)B;propagateWindows();Vx)data0[i]={Zc(O Hz,H3}Vo maxRowS=0 Kv Qh m=0;Uc<N;b++)m=Xj m,sv(W0);maxRowS+=m;}L4=Xj Ui,Qsum+0.7*maxRowS);toll=.15;slotPrices();K0(Ui/L4);Ux;Zg<pair<string,Z7>>>Qz;Z7>edf=Kq[](Zc,W2 Vv(v);}Hu edf.Xr||!X4(edf)){Vz none(N,0);edf.clear();edfFrom(none,0,&edf);}Qz.Zm{"edf",edf}Hu N>1)Qz.Zm{"sidney",Qy(sidneyOrder(Y0 TL*0.14,Zv+0.55)))}Hu N>1)Qz.Zm{"nn",Kq[](Zc X1,W2 X1<0?1e-9*Vv(v):wEdge(X1,v);})})Vo Qq=0;if(N>1&&N<=600)Qz.Zm{"cc",Qy(cycleCoverPath(Qq))}Hu N>10)jointSeeds(Qz,Vb,TL*0.13);Zo Jh;Yq have=Zp Za bestSeedF=-Z8;ll Wb=numeric_limits<ll>::Xj)Zj Z4&[name,p]:Qz Y6!X4(p))Zf ll c=Uu Vo f=scoreF(p);Yq better=!have||(c<=B&&(Wb>B||f>bestSeedF))||(c>B&&Wb>B&&c<Wb)Zr better){Jh.Wt p);have=Kh bestSeedF=f;Wb=c;}Vf!have Y6!X4(edf))Zd 1;Jh.Wt edf);}Yp(Jh);Yq exact=N<=10&&smallSearch(Jh,TL*0.8)Zr N>=2&&!exact){exactBudget(Jh);exactWindowDP(Jh,Y0 TL*0.25,Zv+0.45)Hu Jh.Xb>B){Hb(Jh,Vb,7,1,1e10,TL*0.2)Uf Jk=0;Jk<8&&Jh.Xb>B&&Zv<TL*0.18;++Jk)mergeChains(Jh,Vb,0,N,1e6)Uf restart=0;Jh.Xb>B&&Zv<TL*0.96;++restart){Zo attempt=Jh;if(restart%3==1){Zh Z4&p=Qz[Zt(Qz Yl)].Xv;if(X4(p))attempt.Wt p);}budgetPhase(attempt,Vb,Y0 TL*0.96,Zv+TL*0.065)Hu attempt.Xb<Jh.Xb)Jh=Lo(attempt)Zr Jh.Xb>B)Hb(Jh,Vb,7,1+Zt(5),1e10,TL*0.96);}}Yp(Jh);{Zc mobility=0;U1)mobility+=hi[i]-lo[i]
Vo cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;if(N>=50&&cur.cost<=B){int laps=2;double a=elapsed(),end=TL*.935;for(int lap=0;lap<laps&&elapsed()<end;lap++){if(lap){cur=BEST;net.n=0;net.next=net.start;flow={};drift={};memory0={};}anneal(cur,rng,a+(end-a)*(lap+1)/laps,.7);if(net.n&&elapsed()<end){cur=BEST;net.solve(cur,min(end,elapsed()+TL*.012));}}}else anneal(Jh,Vb,TL*(N<50?.962:cutoff),.7);Jh=U0?Jh:K1;if(N>=50&&!U0 Qh tm=Zv Zr Hf)net.solve(Jh,Y0 TL*.945,tm+TL*0.05));buildNetEdges()Vo preBF=U3;Ze Band w;w.apply(Jh,Vb,TL*.98)Zr Hf&&U3>preBF+Wd&&Zv<TL*.990){Jh=K1;net.solve(Jh,Y0 TL*.992,Zv+TL*0.015),Xj 0,Hf-960));}}}Zo s=U0?Jh:K1;polish(s,TL*0.994)Zr!U0&&Zv<TL){s=K1;polish(s,TL);}}Qs&out=U0?Jh.p:K1.p;string buf Qd){buf+=to_string(out[mirrored?Hx-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;}
