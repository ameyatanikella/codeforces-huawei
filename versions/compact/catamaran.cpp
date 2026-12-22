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
#define Zr shortlist
#define Zs rng.range
#define Zt uint64_t
#define Zu elapsed()
#define Zv unsigned
#define Zw pressure
#define Zx (size_t
#define Zy size_t
#define Zz best
#define Z0 s.p
#define Z1 deadline
#define Z2 price
#define Z3 range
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
#define Yg Zk,Zh Move&m
#define Yh [505]
#define Yi s.invQG
#define Yj Zb k=0;k
#define Yk .size()
#define Yl begin()
#define Ym offerBest(s);
#define Yn s.PO
#define Yo Zb u=0;u<N;
#define Yp bool
#define Yq Zd true;
#define Yr struct
#define Ys next
#define Yt void
#define Yu count
#define Yv Zh Zk
#define Yw s.PP
#define Yx offerBest
#define Yy width
#define Yz min(
#define Y0 ;Zb
#define Y1 precedenceBlock(s
#define Y2 (Zc a,Zc b)
#define Y3 recent
#define Y4 while(
#define Y5 else
#define Y6 prefix
#define Y7 ){if(
#define Y8 sizeof(Zc)
#define Y9 cost
#define Xa ;Zc
#define Xb weight
#define Xc break;
#define Xd distance
#define Xe IN[IP]>='0'&&IN[IP]<='9')
#define Xf right
#define Xg Zb j=0;j
#define Xh Yb a=m.a,b=m.b,c
#define Xi max(
#define Xj impossible
#define Xk 524287)
#define Xl __builtin_ctzll
#define Xm value
#define Xn diff
#define Xo fraction
#define Xp mainPass
#define Xq empty()
#define Xr readInt()
#define Xs )Zf Zc
#define Xt second
#define Xu m.type
#define Xv [&](Zc
#define Xw INV_B
#define Xx start
#define Xy front
#define Xz last
#define X0 left
#define X1 side
#define X2 Z0[k]
#define X3 validOrder
#define X4 int16_t
#define X5 preferred
#define X6 forbidden
#define X7 RNG&rng
#define X8 rng.Ys()
#define X9 rng
#define Va total
#define Vb iters
#define Vc 131071)
#define Vd }if(
#define Ve scale
#define Vf Ze Za
#define Vg Ze Zc
#define Vh Zh Za
#define Vi Y5 if(
#define Vj delta
#define Vk netEdgeTotal
#define Vl ;Za
#define Vm Z5[v]
#define Vn Ya<N;i++
#define Vo &65535
#define Vp applyMove(s,m)
#define Vq mask
#define Vr >>17)
#define Vs hi[v]
#define Vt smithRatio
#define Vu before
#define Vv Z0[i
#define Vw Zg<char>
#define Vx pred
#define Vy coalFwd
#define Vz constexpr Zc
#define V0 m.c
#define V1 lo[v]
#define V2 x=Z0[a],y=Z0
#define V3 m.a
#define V4 Z9 v++)if
#define V5 v:succ[u]
#define V6 Y0 a=0;a<N;
#define V7 Move
#define V8 Zb k
#define V9 Zh Zc
#define Ua PIN[v]
#define Ub a=0;a
#define Uc deltaF(s,m
#define Ud (IN[IP++]-'0')
#define Ue frac
#define Uf clamp(
#define Ug s.at
#define Uh dGi;s.Ei+=m.dEi;s.syncGE(
#define Ui 1.0
#define Uj coalBwd
#define Uk units
#define Ul chain
#define Um Za Z2,Za Zw
#define Un Yn[b]-Yn[a]
#define Uo .001+38*Yz.01,Yi)
#define Up offset
#define Uq __builtin_ctz
#define Ur prepareIncoming()
#define Us -0.002*rv
#define Ut Yw[b]-Yw[a]
#define Uu fullCost(p)
#define Uv accepted
#define Uw )Zf Za
#define Ux makeCandidates()
#define Uy r.Z3
#define Uz IN[IP]==
#define U0 BEST.p.Xq
#define U1 Ya<N;++i
#define U2 key
#define U3 resize
#define U4 BEST_F
#define U5 invT
#define U6 freeAll
#define U7 multiplier
#define U8 reject
#define U9 memory0
#define Wa tokens
#define Wb fill_n
#define Wc bestSeedCost
#define Wd u][v]
#define We 1e-12
#define Wf order
#define Wg carry
#define Wh slope
#define Wi feasibleSamples
#define Wj Z6 Yp
#define Wk (Zc)
#define Wl V8=a;k<b;k++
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
#define Wy k+1]
#define Wz s,m)
#define W0 Zc v){Zd
#define W1 i][j]
#define W2 Y9+=m.dC;s.Gi+=m.Uh)
#define W3 rebuild
#define W4 prevDepth
#define W5 costPrice
#define W6 incumbent
#define W7 candidate
#define W8 1ULL<<
#define W9 .jobs
#define Qa X9.uni()
#define Qb rank
#define Qc swap
#define Qd ){Za
#define Qe hi[u]
#define Qf considerRoute
#define Qg end()
#define Qh Y3.Yu
#define Qi a,b)
#define Qj Ui/Xi Ui,Qsum
#define Qk bits
#define Ql memcpy
#define Qm pos
#define Qn row
#define Qo coverBound
#define Qp win
#define Qq parent
#define Qr Yb u
#define Qs Zh Z7>
#define Qt firstOut[i
#define Qu ;memmove(p
#define Qw Yj<N;k++
#define Qx v=Y3.Ys[u]
#define Qy =0;Zb
#define Qz Zb u:Vx[v]
#define Q0 cutoff=Xi 0.,ans.U2-noise)-center
#define Q1 repairToward
#define Q2 seeds
#define Q3 alpha
#define Q4 prior
#define Q5 feasibleMove
#define Q6 from
#define Q7 prev
#define Q8 shift
#define Q9 dueOrder
#define Ja layer
#define Jb selected
#define Jc m.dGi
#define Jd Zc((
#define Je m.dEi
#define Jf m.b
#define Jg O[v]
#define Jh cur
#define Ji >>19)
#define Jj alternatives(s);Ux;initQ(Zr);Ur
#define Jk pass
#define Jl gap
#define Jm edgeScale
#define Jn coin
#define Jo span
#define Jp available
#define Jq mustFresh
#define Jr nxtL
#define Js Z0.data()
#define Jt s,X9,m
#define Ju refreshValues(s);refreshBad(s)
#define Jv v=0;Y4 Xe v=v*10
#define Jw x=Z0[p1],y=Z0[p2
#define Jx Yg Xh=m.j,d=V0+1
#define Jy PREFN
#define Jz nth_element
#define J0 short
#define J1 trace
#define J2 netEdgeFreq
#define J3 netStrength
#define J4 job
#define J5 Ze Z7
#define J6 Ze Yp
#define J7 Zh Yg
#define J8 Zh{Zd
#define J9 lo[u]
#define Ka u,v)
#define Kb r.Ys()
#define Kc Zj Zy i=0;i
#define Kd ;Zh Zi M=0x1FFFFu;Jc=Jd n1&M)
#define Ke 56&15)<activeP&&na)u=active[(
#define Kf .001
#define Kg val
#define Kh Mask
#define Ki true;
#define Kj m.dC
#define Kk Z5[u]
#define Kl y==x||y==x+1)Yc
#define Km Y2{Zd(a<0||b<0)
#define Kn changed
#define Ko .000002
#define Kp ranking
#define Kq choices
#define Kr scheduleBy(
#define Ks (Zi)
#define Kt Zm v)
#define Ku Zk,Zn&w
#define Kv succ
#define Kw flow
#define Kx remCount
#define Ky lambda
#define Kz precedenceSwap
#define K0 edgePrices
#define K1 BEST
#define K2 credit
#define K3 gain
#define K4 high
#define K5 unit
#define K6 generation
#define K7 minbin
#define K8 improved
#define K9 costWeight
#define Ha frontierSearch
#define Hb ~0ULL
#define Hc back()
#define Hd template<class
#define He net.n
#define Hf Xp&&Zr
#define Hg Qp.Va
#define Hh p[k]
#define Hi N;++k
#define Hj crossed[u]
#define Hk bitOf[k]
#define Hl pair<Zc,Zc
#define Hm b=0;b
#define Hn temp+(b-a)
#define Ho Yb p1=V3,p2=V0
#define Hp V7 m Zq!propose(Jt)Uw d=Uc
#define Hq Za)Gi*0.001;E=(Za)Ei*0.001
#define Hr ;Je=Jd n1 Vr+(n2 Vr+(n3 Vr
#define Hs Je+=Jd t Vr+(z Vr)-Jd l Vr
#define Ht Wg>=0?Wg:coins[X8&4095]/U5
#define Hu ++Yb
#define Hv >>16
#define Hw N-1
#define Hx (branch?Xt:Zz)
#define Hy seen
#define Hz Yb v
#define H0 Xi 0
#define H1 )if(
#define H2 ){Z4
#define H3 s.Y9
#define H4 ]Zq v<0)Yc
#define H5 Yv,RNG&r,V7&m
#define H6 ;Zi e=Zl[x][y]
#define H7 J7 Xh=V0,lenA=b-a,lenB=c
#define H8 Hu w=H0,Xi LOK[j]-sh,HIK
#define H9 ANC_W
#define La indeg
#define Lb place
#define Lc fresh
#define Ld merit
#define Le extension
#define Lf chainStep
#define Lg )Zq
#define Lh ==0
#define Li Z6 Za
#define Lj Za Z1
#define Lk Yc Zc
#define Ll dest]
#define Lm std::move
#define Ln ;}Y5
#define Lo refresh(s
#define Lp Z0.Yl
#define Lq Z2,Zw
#define Lr tableQ[u]
#define Ls [i])
#define Lt Xv i,Zc j
#define Lu -Jd o1 Vr+(o2 Vr+(o3 Vr
#define Lv Zq t>Z1)Xc Za Ue=(t-Xx)
#define Lw PIN
#define Lx ANC_BS
#define Ly DESC_BS
#define Lz Zc(Lw Ls,X4(lo Ls,X4(hi Ls
Yr RNG{Zt s;explicit RNG(Zt x):s(x?x:88172645463325252ULL){}Zt Ys(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Za uni(){Zd(Ys()>>11)*(Ui/9007199254740992.0)Wm Z3(Zc n){Zd Wk(((Ys()Wu*(Zt)Ks n)Wu;}};Ze Zh char*envs(Zh char*k,Zh char*d){Zh char*v=getenv(k);Zd v?v:d;}Ze Vw IN;Ze Zy IP=0;Yd readAll(){IN.U3(1<<22);Zy Wo=0 Zj;;Y7 Wo==IN Yk)IN.U3(IN Yk*2);Zy r=fread(IN.data()+Wo,1,IN Yk-Wo,stdin)Zq r==0)Xc Wo+=r;}IN.U3(Wo);IN.Zm 0);}Yd skipWs(){Y4 IN[IP]&&(Uz' '||Uz'\n'||Uz'\r'||Uz'\t'||Uz'\v'||Uz'\f'))IP++;}Ze ll Xr{skipWs();ll Jv+Ud;Zd v;}Ze Zi readMilli(){skipWs();Zi Jv+Ks Ud;v*=1000;if(Uz'.'){IP++;Zi Ve=100;Y4 Xe{v+=Ve*Ks Ud;Ve/=10;}}Zd v;}Vf readReal(){skipWs()Vl Jv+Ud Zq Uz'.'){IP++Vl f=0.1;Y4 Xe{v+=Ud*f;f*=0.1;}}Zd v;}Vg N;Ze ll L0,B;Ze Zg<Za>Qv;Ze Zg<ll>O,Lw,POUT;Ze Zg<Zi>SR;Ze Zg<Z7>>Kv,Vx;J5>lo,hi;Vf Qsum,U;Z6 Zi sr Km?0u:SR[Zx)a*N+b];}Li sv Km?0.0:(Za)(SR[Zx)a*N+b]&0x1FFFFu)*0.001;}Li rv Km?0.0:(Za)(SR[Zx)a*N+b]Vr*0.001;}Li logq(Za G){Zd U==0?0.0:log(Xi Qsum+G,We));}Vf Xw=Ui;Li dlogqFast(Za G,Za invQG,Za dG Y7 U==0)Zd 0.0;if(invQG>Ui||Qsum+G+dG<Ui)Zd logq(G+dG)-logq(G)Vl x=dG*invQG;if(x>=0.05||x<=-0.05)Zd logq(G+dG)-logq(G);Zd x*(Ui-x*(0.5-x*(Ui/3.0-x*0.25)));}Li fastAccept(Za z Qd zc=z>-20.0?z:-20.0;zc=zc<0.0?zc:0.0;int32_t Qk=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Ql(&r,&Qk,sizeof r)Vl v=z>-20.0?(Za)r:0.0;Zd z>=0.0?Ui:v;}J6 mirrored;Ze ll anchorCost;Ze ll fullCost(Qs&p){ll ctx=0,c=anchorCost;Zb a:p){c+=Lw[a]*ctx;ctx+=O[a];}Zd c;}Yd fullGEi(Qs&p,ll&Gi,ll&Ei){Gi=Ei=0;Yj+1<N;k++){Zi v=SR[Zx)Hh*N+p[Wy];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Yd fullGE(Qs&p,Za&G,Za&E){ll Gi,Ei;fullGEi(p,Gi,Ei);G=(Hq;}Vf scoreF(Qs&p Qd G,E;fullGE(p,G,E);Zd logq(G)-(Za)Uu/(Za)B-0.002*E;}J6 X3(Qs&p Y7(Zc)p Yk!=N)Yc Z7>Qm(N,-1);Qw Y7 Hh<0||Hh>=N||Qm[Hh]!=-1)Yc Qm[Hh]=k;}Ye{if(Qm[u]<J9||Qm[u]>Qe)Yc Zb V5)if(Qm[u]>=Qm[v])Yc}Yq}Yr Data{Zc o,p;X4 e,l;};Ze Data data0 Yh;J5>topo;Vg H9=0;Ze Zg<Zt>Lx,Ly;Wj isAnc Y2{Zd(Lx[Zx)a*H9+(b>>6)]>>(b&63))&1ULL;}Wj hasInter Y2{Zh Zt*da=&Ly[Zx)a*H9],*ab=&Lx[Zx)b*H9]Y0 w=0;w<H9;++w)if(da[w]&ab[w])Yq Yc}Wj canBeAdj Y2{Zd a!=b&&!isAnc(Qi&&Xi lo[a]+1,lo[b])<=Yz hi[a]+1,hi[b])&&!hasInter(Qi;}Yd propagateWindows(){Z7>La(N,0);Ye Zb V5)La[v]++;topo.clear();Z7>st;Ye if(!La[u])st.Zm u);Y4!st.Xq Qr=st.Hc;st.pop_back();topo.Zm u)Y0 V5 H1--La[v]Lh)st.Kt Wm W=(N+63)/64;H9=W;Zg<Zt>desc(Zx)N*W,0),anc(Zx)N*W,0)Y0 i=Hw;i>=0;i--Qr=topo[i]Y0 V5){desc[Zx)u*W+v/64]|=W8(v%64)Y0 w=0;w<W;w++)desc[Zx)u*W+w]|=desc[Zx)v*W+w];}}Vn Hz=topo[i]Y0 u:Vx[v]){anc[Zx)v*W+u/64]|=W8(u%64)Y0 w=0;w<W;w++)anc[Zx)v*W+w]|=anc[Zx)u*W+w];}}Lx=anc;Ly=desc;Z4 members=[&](Zh Zg<Zt>&bs,Zc u){Z7>out;Zb w=0;w<W;w++){Zt x=bs[Zx)u*W+w];Y4 x Yb b=Xl(x);out.Zm w*64+b);x&=x-1;}}Zd out;}Y0 round=0;round<4;round++){Yp Kn=Zp Zb i=Hw;i>=0;i--Qr=topo[i];Z7>d=members(desc,u)Zq d.Xq)Zf Z7>hs;Zb v:d)hs.Zm Vs);sort(hs.Yl,hs.Qg)Xa Zz=Qe Zj Zy k=0;k<hs Yk;k++)Zz=Yz Zz,hs[k]-Wk(k+1)Lg Zz<Qe){Qe=Zz;Kn=Ki}}Vn Hz=topo[i];Z7>a=members(anc,v)Zq a.Xq)Zf Z7>ls;Zb u:a)ls.Zm J9);sort(ls.rbegin(),ls.rend())Xa Zz=V1 Zj Zy k=0;k<ls Yk;k++)Zz=Xi Zz,ls[k]+Wk(k+1)Lg Zz>V1){V1=Zz;Kn=Ki}Vd!Kn)Xc}}J6 edfFrom(Zh Vw&placed,Zc Xx,Z7>*out=nullptr){Z7>La(N,0);Ye if(!placed[u])Zb V5)La[v]++;Zg<Z7>>bucket(N+1);priority_queue<Hl>,Zg<Hl>>,greater<Hl>>>ready;Z4 release=Xv v,Zc k Y7 V1<=k)ready.push({Vs,v});Y5 bucket[V1].Kt;};Ye if(!placed[u]&&La[u]Lh)release(u,Xx)Y0 k=Xx;k<N;k++){Zb v:bucket[k])ready.push({Vs,v});bucket[k].clear(Lg
ready.Xq)Yc Z4[h,v]=ready.top();ready.pop(Lg h<k)Yc if(out)out->Kt Y0 w:Kv[v]H1--La[w]Lh)release(w,k+1);}Yq}Hd Priority,class OnPick>J5>listSchedule(Priority priority,OnPick onPick){Z7>incoming(N),due(N),Wf;Vw placed(N);Wv){incoming[v]=Vx[v]Yk;++due[Vs];}Yj<Hi Yb Yu=0,cut=k Zj;cut<N;++cut){Yu+=due[cut]Zq Yu>=cut-k+1)Xc}Zc Zz=-1,Xz=k?Wf.Hc:-1;Za Xm=-Z8;Wv Y7 placed[v]||incoming[v]||V1>k||Vs>cut||Vs<k Uw x=priority(Xz,v)Zq x>Xm){Zz=v;Xm=x;}Vd Zz<0)Zd{};Wf.Zm Zz);placed[Zz]=1;--due[hi[Zz]]Y0 v:Kv[Zz])--incoming[v];onPick(Zz);}Zd Wf;}J5>Kr Zh function<Za(Zc,Zc)>&priority){Zd listSchedule(priority,[]Wk{});}J5>Q1(Qs&desired){Z7>Qb(N);Qw)Qb[desired[k]]=k;Zd Kr Xv,W0-(Za)Qb[v];});}Vf QG_EST=Ui;Li wEdge Y2{Zd sv(Qi-0.002*QG_EST*rv(Qi;}Vf Vt(W0 Jg==0?1e18:(Za)Ua/(Za)Jg;}Yr Dinic{Yr E{Zc to;Za cap;Zc rev;};Zg<Zg<E>>g;Z7>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Yt add(Zc a,Zc b,Za c){g[a].Zm{b,c,Wk g[b]Yk});g[b].Zm{a,0,Wk g[a]Yk-1});}Yp bfs(Zc s,Zc t){fill(lvl.Yl,lvl.Qg,-1);lvl[s]=0;Z7>q{s}Kc<q Yk;i++)for(Z4&e:g[q[i]]H1 e.cap>We&&lvl[e.to]<0){lvl[e.to]=lvl[q[i]]+1;q.Zm e.to);}Zd lvl[t]>=0;}Za dfs(Zc v,Zc t,Za f Y7 v==t)Zd f;Zb&i=it[v];i<Wk g[v]Yk;i++){E&e=g[v][i]Zq e.cap>We&&lvl[e.to]==lvl[v]+1 Qd d=dfs(e.to,t,Yz f,e.cap)Lg d>We){e.cap-=d;g[e.to][e.rev].cap+=d;Zd d;}}}Zd 0;}Za Kw(Zc s,Zc t Qd f=0;Y4 bfs(s,t)){fill(it.Yl,it.Qg,0);Y4 Za d=dfs(s,t,1e300))f+=d;}Zd f;}Vw sourceSide(Zc s){Vw Hy(g Yk,0);Z7>q{s};Hy[s]=1 Kc<q Yk;i++)for(Z4&e:g[q[i]]H1 e.cap>We&&!Hy[e.to]){Hy[e.to]=1;q.Zm e.to);}Zd Hy;}};J5>smithWithin(Zh Vw&inSet){Z7>X0(N,0);V4(inSet[v])Qz)if(inSet[u])X0[v]++;priority_queue<pair<Za,Zc>>pq;V4(inSet[v]&&!X0[v])pq.push({Vt(v),-v});Z7>out;Y4!pq.Xq Hz=-pq.top().Xt;pq.pop();out.Kt Y0 w:Kv[v]H1 inSet[w]&&--X0[w]Lh)pq.push({Vt(w),-w});}Zd out;}J5>sidneyOrder(Lj){Vw rem(N,1)Xa Kx=N;Z7>out;Y4 Kx>0&&Zu<Z1){Z7>avail;V4(rem[v]){Yp ok=Ki Qz)if(rem[u]){ok=Zp Xc}if(ok)avail.Kt Wm zero=-1;Zb v:avail)if(Jg==0){zero=v;Xc}if(zero>=0){out.Zm zero);rem[zero]=0;Kx--;Zf}Zc bestV=avail[0]Y0 v:avail)if(Vt(v)>Vt(bestV))bestV=v;Vw A(N,0);A[bestV]=1;Za Ky=Vt(bestV),Ve=1;V4(rem[v])Ve+=Ua+Ky*Jg Y0 iter=0;iter<40;iter Hu s=N,t=N+1;Dinic d(N+2)Vl Qm=0;V4(rem[v]Qd w=Ua-Ky*Jg Zq w>0){d.add(s,v,w);Qm+=w;}Vi w<0)d.add(v,t,-w)Y0 u:Vx[v]H1 rem[u])d.add(v,u,1e300);}Za f=d.Kw(s,t)Zq Qm-f<=1e-9*Ve)Xc Vw X1=d.sourceSide(s),C(N,0)Vl sp=0,so=0;Zc cnt=0;V4(rem[v]&&X1[v]){C[v]=1;sp+=Ua;so+=Jg;cnt++;Vd!cnt||so<=0)Xc Za nl=sp/so;if(nl<=Ky*(1+We))Xc Ky=nl;A=C;}Z7>part=smithWithin(A)Y0 v:part){out.Kt;rem[v]=0;Kx--;}Vd Kx>0)Zb v:smithWithin(rem))out.Kt;Zd out;}Yd jointSeeds(Zg<pair<string,Z7>>>&Q2,X7,Lj){Zg<ll>extra(N*N),initial(N);Yo++u)Wv){ll inversion=Xi 0LL,Jg*Lw[u]-O[u]*Ua);extra[u*N+v]=inversion;initial[v]+=inversion;}Vh prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zj Za Z2:prices Y7 Zu>Z1)Xc Z4 loss=initial;Z4 Xm=Xv Xz,W0 wEdge(Xz,v)/QG_EST-Z2*Za(loss[v])/B+0.04*Qa/N;};Z4 picked=Xv u){Wv)loss[v]-=extra[u*N+v];};Z4 Wf=listSchedule(Xm,picked)Zq X3(Wf))Q2.Zm{"joint",Lm(Wf)});}}J5>assignment(Zh Zg<Za>&w,Zc n,Za sign){Vh INF=Z8;Zg<Za>u(n+1,0),v(n+1,0),minv(n+1);Z7>p(n+1,0),way(n+1,0);Vw used(n+1)Y0 i=1;i<=n;i++){p[0]=i;Zc j0=0;fill(minv.Yl,minv.Qg,INF);fill(used.Yl,used.Qg,0);do{used[j0]=1;Zc i0=p[j0],j1=0;Za Vj=INF;Vh*Qn=&w[Zx)(i0-1)*n]Y0 j=1;j<=n;j++H1!used[j]Qd Jh=sign*Qn[j-1]-u[i0]-v[j]Zq Jh<minv[j]){minv[j]=Jh;way[j]=j0;Vd minv[j]<Vj){Vj=minv[j];j1=j;}}Xg<=n;j++H1 used[j]){u[p
[j]]+=Vj;v[j]-=Vj Ln minv[j]-=Vj;j0=j1;}Y4 p[j0]!=0);do{Zc j1=way[j0];p[j0]=p[j1];j0=j1;}Y4 j0);}Zd p;}J5>cycleCoverPath(Za&Qo Yb n=N+1;Vh FORBID=-1e7;Zg<Za>w(Zx)n*n,FORBID)V6 a++)Zb Hm<N;b++Y7!canBeAdj(Qi)Zf w[Zx)a*n+b]=wEdge(Qi;}Z9 v++Y7 V1==0)w[Zx)N*n+v]=0;if(Vs==Hw)w[Zx)v*n+N]=0;}Z4 p=assignment(w,n,-1);Z7>nxt(n)Y0 j=1;j<=n;j++)nxt[p[j]-1]=j-1;Qo Qy Ub<n;a++)Qo+=w[Zx)a*n+nxt[a]];Z7>cyc(n,-1);Z4 label=[&](){fill(cyc.Yl,cyc.Qg,-1)Xa c Qy s=0;s<n;s++H1 cyc[s]<0 Yb x=s;Y4 cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;}Zd c;}Xa ncyc=label();Y4 ncyc>1 Qd Zz=-Z8;Zc ba=-1,bb=-1;Zb Ub<n;a++Qd wa=w[Zx)a*n+nxt[a]]Y0 b=a+1;b<n;b++H1 cyc[a]!=cyc[b]Qd g=w[Zx)a*n+nxt[b]]+w[Zx)b*n+nxt[a]]-wa-w[Zx)b*n+nxt[b]]Zq g>Zz){Zz=g;ba=a;bb=b;}}}Qc(nxt[ba],nxt[bb]);ncyc=label();}Z7>path;Zb x=nxt[N];x!=N;x=nxt[x])path.Zm x);Zd path;}Yr Zo{Z7>p,Qm;Zg<ll>PO,PP;ll Y9=0,Gi=0,Ei=0;Za G=0,E=0,invQG=Ui;Yt syncGE(){G=(Hq;invQG=(Qsum+G>=Ui)?(Ui/(Qsum+G)):2.0;}Yt Wt Qs&perm){p=perm;Qm.Ww,0);PO.Ww+1,0);PP.Ww+1,0);W3(0,Hw);Y9=Uu;fullGEi(p,Gi,Ei);syncGE();}Yt W3(Zc a,Zc c){V8=a;k<=c;k++){Qm[Hh]=k;PO[Wy=PO[k]+O[Hh];PP[Wy=PP[k]+Lw[Hh];}}Za F()J8 logq(G)-(Za)Y9*Xw-0.002*E Wm at(Zc k)J8(k<0||k>=N)?-1:Hh;}};Yr V7{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z6 Yt deltaBlock(Yv,V7&m Xh=V0;Zc pa=Ug(a-1),x1=Z0[a],xb=Z0[b-1],y1=Z0[b],yc=Z0[c],nc=Ug(c+1);Zi o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Kd+(n2&M)+(n3&M))-Jd o1&M)+(o2&M)+(o3&M))Hr)Lu);ll OA=Un,PA=Ut,OB=Yn[c+1]-Yn[b],PB=Yw[c+1]-Yw[b];Kj=OB*PA-OA*PB;}Wj precedenceBlock(H7-b+1;if(lenA<=lenB){Wl)Zb y:Kv[X2]Yb q=Z5[y]Zq q>=b&&q<=c)Yc}}Y5{V8=b;k<=c;k++)Zb x:Vx[X2]Yb q=Z5[x]Zq q>=a&&q<b)Yc}}Yq}Wj feasibleBlock(H7-b+1;Wl)if(k+lenB>hi[X2])Yc V8=b;k<=c;k++H1 k-lenA<lo[X2])Yc Zd Y1,m);}Z6 Yt applyBlock(Yg Yb*p=Js+V3,x=Jf-V3,y=V0+1-Jf,t Yh Zq x<y){Ql(t,p,Y8*x)Qu,p+x,Y8*y);Ql(p+y,t,Y8*x)Ln{Ql(t,p+x,Y8*y)Qu+y,p,Y8*x);Ql(p,t,Y8*y);}s.W3(V3,V0);}Z6 Yt deltaSwap(Yv,V7&m Ho;Zc Jw],a=Ug(p1-1),b=Z0[p1+1],c=Z0[p2-1],d=Ug(p2+1);Zi o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Kd+(n2&M)+(n3&M)+(n4&M))-Jd o1&M)+(o2&M)+(o3&M)+(o4&M))Hr+(n4 Vr)Lu+(o4 Vr);ll OM=Yn[p2]-Yn[p1+1],PM=Yw[p2]-Yw[p1+1];Kj=(O[y]-O[x])*PM+O[y]*Lw[x]+OM*Lw[x]-O[x]*Lw[y]-OM*Lw[y];}Wj Kz(J7 Ho,Jw]Y0 z:Kv[x]Yb q=Z5[z]Zq q>p1&&q<=p2)Yc}Zb z:Vx[y]Yb q=Z5[z]Zq q>=p1&&q<p2)Yc}Yq}Wj feasibleSwap(J7 Ho,Jw]Zq hi[x]<p2||lo[y]>p1)Yc Zd Kz(Wz;}Z6 Yt applySwap(Yg){Qc(Z0[V3],Z0[V0]);s.W3(V3,V0);}Z6 Zc pickDist(X7 Y7 N<=1)Zd 1;Zt r=X8;Zi hi32=Ks(r Wu,lo32=Ks r;Zc lim=(lo32<3435973837u)?Yz Hw,12):(Hw);Zd 1+Wk(((Zt)hi32*Ks lim)Wu;}Ze Zg<Z7>>X5;J5>PREF,Jy;Vf res Yh,bid Yh,Xb Yh Yh,Q3,bPrice,gammaX;Vg Wp;Vf tax Yh Yh,toll;Ze ll prof Yh Yh;Vg lowP Yh,highP Yh;Yd slotPrices(){Yf Yb l=0,n=0;ll a Yh;V4(u!=v Y7 isAnc(Ka||Vs<=J9)++l;Vi!isAnc(v,u)&&V1<Qe)a[n++]=Jg*Lw[u]-O[u]*Ua;}sort(a,a+n);ll*p=prof[u];p[l]=0;Yj<n;++k)p[l+Wy=p[l+k]+a[k]Xa x=lowP[u]=Xi l,J9),y=highP[u]=Yz l+n,Qe);ll base=*min_element(p+x,p+y+1)Y0 k=x;k<=y;k++)Hh-=base;}Ye Z9 v Hu l=Xi lowP[u],lowP[v]-1),r=Yz highP[u],highP[v]-1)Zq l>r){tax[Wd=1e5;Zf}Z4 f=Xv k){Zd prof[u][k]+prof[v][Wy;};Y4 l<r Yb m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Y5 r=m;}tax[Wd=Xw*f(l);}}Yd K0(Za t){Q3=.72;bPrice=.55;gammaX=.48;Wp=4;Yo++u)Wv)Xb[Wd=canBeAdj(Ka?sv(Ka*t-.002*rv(Ka-toll*tax[Wd:-1e9;Zb Jk=0;Jk<Wp;++Jk){U1 Qd Zz=-1e6,Xt=Zz;Xg<N;++j Qd q=Jk%2?Xb[j][i]-res[j]:Xb[W1-bid[j]Zq q>Zz)Xt=Zz,Zz=q;Vi q>Xt)Xt=
q;Vd Xt<-10)Xt=Zz<-10?0:Zz;Za&x=Jk%2?bid[i]:res[i];x=.55*x+.45*(bPrice*Xt+(1-bPrice)*Zz);}}}Yd alternatives(Yv){Zb Jk=0;Jk<2;++Jk){U1 Qd Zz=-1e6;Xg<N;++j Y7 Z5[Jk%2?i:j]==1+Z5[Jk%2?j:i]Uw q=Jk%2?Xb[j][i]-res[j]:Xb[W1-bid[j];Zz=Xi q,Zz);Vd Zz<-10 Uw&x=Jk%2?bid[i]:res[i];x=(x+Zz)*.5;}}}Yd Ux{X5.Ww,{})V6++a H2&Qn=X5[a]Y0 Hm<N;++b)if(canBeAdj(Qi)Qn.Zm b)Xa Yu=Yz 24,Zc(Qn Yk));partial_sort(Qn.Yl,Qn.Yl+Yu,Qn.Qg,Xv x,Zc y){Zd Xb[a][x]-Q3*bid[x]>Xb[a][y]-Q3*bid[y];});Qn.U3(Yu);}PREF.assign(Zx)N*24,0);Jy.Ww,0)V6++a){Jy[a]=Wk X5[a]Yk;copy(X5[a].Yl,X5[a].Qg,PREF.Yl+Zx)a*24);}}Yr LinkHistory{Zc Ys Yh[16];Zv char pool Yh[16][16],options Yh[16];Yt indexRows(){Vn)Xg<Yu;j Hu n=0;Yj<Yu;k++H1 Ys[i][k]>=0&&Ys[i][k]!=Ys[W1)pool[W1[n++]=k;options[W1=n;}}Zc alternative(Zc i,Zc j,Zv seed Yb n=options[W1;Zd n?pool[W1[(seed*n)>>8]:j Wm Yu=0,slot=0;Yt save(Yv){U1)Ys[Vv]][slot]=Ug(i+1);slot=(slot+1)&15;Yu=Yz Yu+1,16);indexRows();}};Ze LinkHistory Y3;Vg Vy Yh,Uj Yh;Vg trust Yh,active Yh,na;Vg rare,activeP;Vf conf,Q4;Yd updateCoalitions(Yv,X7 Y7 N<4)Zd;Vf ev Yh,tmp Yh;Ya+1<N;++i Yb a=Vv],b=Vv+1];ev[i]=sv(Qi*Yi Us(Qi Xa freq=0;Xg<Qh;j++)freq+=Y3.Ys[a][j]==b;trust[a]=freq;ev[i]+=conf*(Kf+40*Yi)*freq/16.;tmp[i]=ev[i];}na=0;trust[Z0.Hc]=0;Xg<N;j++H1 trust[j]<rare)active[na++]=j;Zc qidx=((Hw)*58)/100;Jz(tmp,tmp+qidx,tmp+(Hw))Vl thr=tmp[qidx]Xa Xx=0;U1 Y7 i+1==N||ev[i]<thr||i-Xx+1>=16||!Zs(16)){V8=Xx;k<=i;++k){Vy[X2]=i-k+1;Uj[X2]=k-Xx+1;}Xx=i+1;}}}Vg BADA Yh,Wq=0;Vf BESTV Yh;Yd refreshBad(Yv){Ze pair<Za,Zc>U2 Yh;Zc n=0;Yj+1<Hi Yb a=X2,b=Z0[Wy Vl v=sv(Qi*Yi Us(Qi;U2[n++]={v-Xi v,BESTV[a])-gammaX*bid[b],a};}Wq=Xi 1,Yz n,N/10));Jz(U2,U2+Wq-1,U2+n);Ya<Wq;++i)BADA[i]=U2[i].Xt;}J6 propose(Yv,X7,V7&m,Zv Zr=0){Zt r0=X8;Zi b0=Ks(r0 Wu,b1=Ks r0;if(N>=5&&b0<(Zr?3650722201u:2018634629u)Yb x=Wk(((Zt)b1*Ks N)Wu,y;{V9 xb=Z5[BADA[((b1 Hv)*Ks Wq)Hv]],msk=-Wk((Wq!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}V9 px=Z0[x];Zh Zi cs=Yz Zr?Zr:24u,Ks Jy[px]);Zt r1=X8 Xa prefDir=0;if(Zr&&Qh>=4&&(r1 Wu<1073741824u Hz=Y3.Ys[px][Zs(Qh)H4 y=Vm;}Vi!cs||Ks(r1 Wu<687194767u)y=Wk(((Zt)Ks r1*Ks N)Wu;Y5{Zi k1=1u+Ks(((Zt)Ks r1*cs)Wu Xa entry=PREF[Zx)px*24+Zs(Wk k1)];y=Z5[entry&0xFFFF];prefDir=entry Hv;Vd Kl Zt r2=X8 Xa glim=(Zr||Ks(r2 Wu<2576980378u)?Yz 6,N):N;Zc Jl=1+Wk(((Zt)Ks r2*Ks glim)Wu;Zh Yp lt=x<y;Yp sd=(r2&1ULL)!=0;if(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zq Zr&&((r2>>42)&7ULL)<3ULL Yb clen=sd?Vy[Z0[y]]:Uj[px];Jl=clen Wm a1=sd?x+1:H0,x-Jl+1),b1p=sd?y:x+1,c1=sd?Yz Hw,y+Jl-1):y-1;Zc b2=sd?Yz x,y+Jl):Xi y+1,x-Jl+1);Xu=0;V3=lt?a1:y;Jf=lt?b1p:b2;V0=lt?c1:x;Wn;Yq}if(N>=3&&b1<1073741824u Yb p1=Zs(N),d=1+pickDist(X9),p2=p1+d;if(p2>=N)Yc Xu=1;V3=p1;V0=p2;Jf=-1;deltaSwap(Wz;Yq}Zi rl=Ks(X8 Wu Xa Wo=1+(rl>=2362232013u)+(rl>=3435973837u)Zq rl>=3951369912u)Wo=4+Zs(5)Xa d=pickDist(X9),i=Zs(N);Zh Yp fw=(X8&1ULL)!=0;Xu=0;V3=fw?i:i-d;Jf=fw?i+Wo:i;V0=fw?i+Wo+d-1:i+Wo-1;if(V3<0||Jf<=V3||V0<Jf||V0>=N)Yc Wn;Yq}Wj four(Yv,X7,V7&m,Zc Yy,Zc bias){Zt r=X8 Xa x=Zs(N),y Zq(r&7)<2&&Wq)x=Z5[BADA[Zs(Wq)]]Xa u=Z0[x]Zq(r&24)&&Jy[u])y=Z5[PREF[24*u+Zs(1+Zs(Yz 12,Jy[u])))]Vo];Vi(r&32)&&Qh>=4 Yb Qx[Zs(Qh)H4 y=Vm Ln y=Zs(N)Zq Kl Zc a=Yz x+1,y),c=Xi x+1,y)Xa p=1+Zs(Yy),q=1+Zs(Yy)Zq(r&192)Lh)p=Vy[Z0[y]],q=Uj[u]Zq((r>>12)&15)<(Zv)bias)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q Ln b=a+p,d=c+q;if(a<0||b>=c||d>N)Yc Xu=2;V3=a;Jf=b;V0=d-1;m.j=c;Z4 cross=Lt Yb x=Ug(i-1),y=Ug(j-1),v=Ug(i),w=Ug(j);Zi l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);Jc+=Jd t
&Vc+(z&Vc)-Jd l&Vc+(h&Vc);Hs+(h Vr);};cross(a,c);cross(b,d);Kj=(Yn[d]-Yn[b])*(Yw[c]-Yw[a])-(Yw[d]-Yw[b])*(Yn[c]-Yn[a]);Yq}Wj fourPrec(Zh Jx;Wl)Zb v:Kv[X2]H1 Vm>=b&&Vm<d)Yc V8=c;k<d;k++)Zb v:Vx[X2]H1 Vm>=b&&Vm<c)Yc Yq}Wj fourFeas(Zh Jx;Wl)if(k+d-b>hi[X2])Yc V8=c;k<d;k++H1 k+a-c<lo[X2])Lk step=d-c-(b-a)Zq step)V8=b;k<c;k++H1 k+step<lo[X2]||k+step>hi[X2])Yc Zd fourPrec(Wz;}Yd fourApply(Jx;Zc temp Yh;Z4 p=Js;copy(p+a,p+b,temp);copy(p+c,p+d,Hn)Qu+a+(d-c),p+b,(c-b)*Y8);copy(temp,Hn,p+d-(b-a));copy(Hn,Hn+(d-c),p+a);s.W3(a,d-1);}Wj Q5(J7){Zd Xu==2?fourFeas(Wz:Xu==0?feasibleBlock(Wz:feasibleSwap(Wz;}Z6 Yt applyMove(Yg Y7 Xu==2)fourApply(Wz;Vi Xu==0)applyBlock(Wz;Y5 applySwap(Wz;s.W2;}Li deltaF(J7,Zc phase,Za Z2=Ui Y7 phase==0)Zd-(Za)Kj*Xw;Vh v=dlogqFast(s.G,Yi,(Za)Jc*0.001)-Z2*(Za)Kj*Xw-(Za)Je*2e-6;Zd(H3+Kj>B&&Kj>0)?-Z8:v;}Vf estimateT0(Yv,X7,Zc phase Qd sum=0;Zc cnt Qy it=0;it<4000&&cnt<600;it++){Hp,phase)Zq d<0&&isfinite(d)){sum+=-d;cnt++;}}Zd cnt?(sum/cnt)/0.9:1e-6;}Ze Zo K1;Vf U4=-Z8;Yd Yx(Yv Y7 H3>B)Zd;Za f=s.F(Lg f>U4){U4=f;K1=s;}}Yd budgetPhase(Zk,X7,Lj){Zo cheapest=s;Za T0=estimateT0(s,X9,0),T=T0,U5=Ui/T,Xx=Zu Zj long it=0;H3>B;it++Y7(it&255)Lh Qd t=Zu Lv/Xi 1e-9,Z1-Xx);T=T0*pow(1e-4,Ue);U5=Ui/T;}Hp,0)Zq d<0&&Qa>=fastAccept(d*U5))Zf if(!Q5(Wz)Zf Vp Zq H3<cheapest.Y9)cheapest=s;}s=Lm(cheapest);}Yr Zn{Ze Vz X6=1000000;Yp U6=Zp Zc Va=0,Y6 Yh={},D Yh,U7 Yh;alignas(32)X4 LOK[528],HIK[528],Xb[528];Yt adjust(Yv){Yj<Hi Yb&w=U7[X2];w=Uf w+(D[k]?2:-1),4,20);}Wt s);Yj<Hi)Y6[Wy=Y6[k]+D[k];Va=Y6[N];}Vg Xd(Zc v,Zc k){Zd Xi{0,V1-k,k-Vs});}Yt refresh(Yv,Zc k Hz=X2;LOK[k]=V1-k;HIK[k]=k-Vs;Xb[k]=U7[v];D[k]=Xb[k]*Xd(v,k);}Yt Wt Yv){Yj<Hi)Lo,k)Wm Vu(Zh V7&m)J8 Va?Y6[V0+1]-Y6[V3]:0;}Hd Reject>Yp run(Zc Q6,Zc to,Zc sh,Zc&Xn,Reject&U8)Zh{Zb j0=Q6;j0<=to;j0+=16 Yb mx=0,sum=0;if(j0+15<=to){Zb j=j0;j<j0+16;j H8[j]+sh));mx=Xi mx,w);sum+=w*Xb[j];}}Y5{Zb j=j0;j<=to;j H8[j]+sh));mx=Xi mx,w);sum+=w*Xb[j];}Vd mx>8)Yc Xn+=sum;if(U8(Xn))Yc}Yq}Hd Reject>Zc Vj(J7,Zc old,Reject U8)Zh{if(U6)Zd 0;V9 a=V3,b=Jf,c=V0;if(Xu==2 Yb j=m.j,d=c+1,z=-old Zq!run(a,b-1,d-b,z,U8)||!run(j,c,a-j,z,U8)||!run(b,j-1,d-j-b+a,z,U8))Zd X6;Zd z;Vd Xu Yb V2[c],u=Xd(x,c),v=Xd(y,a)Zq Xi Ka>8)Zd X6;Zd Xb[a]*u+Xb[c]*v-D[a]-D[c]Wm Xn=-old;if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)Zd X6 Zq!run(a,b-1,c-b+1,Xn,U8)||!run(b,c,a-b,Xn,U8))Zd X6;Zd Xn;}Yt update(J7,Zc Xn Y7 U6)Zd;V9 was=Va;Va+=Xn;V9 a=V3,c=V0;if(Xu==1){Lo,a);Lo,c)Ln V8=a;k<=c;++k)Lo,k)Zq Va){V8=was?a:0;k<=(was?c:Hw);++k)Y6[Wy=Y6[k]+D[k]Zq was&&Xn)V8=c+2;k<=N;k++)Y6[k]+=Xn;}}};Vf rent;Ze Vh blend=0.253,alive=1.29,valuePrice=1.16;Ze Vh drop=2.4;Yd rerank(Yv,Zc u Yb i=Kk,Yu=0;Za r=1./(Uo)Vl U2[24],Ve=0.002+100.0*Yi;Zc*Qn=PREF.data()+24*u;Zb v:X5[u]Yb j=Vm,p=Ug(j-1)Vl join=sv(Ka*Yi Us(Ka,lost=sv(p,v)*Yi Us(p,v)Xa dv=Wx(v,i+(i<j)),du=Wx(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yn[j]-Yn[i+1],pm=Yw[j]-Yw[i+1];dCv=Jg*pm-Ua*om;dCu=om*Lw[u]-pm*O[u]Ln{ll om1=Yn[i+1]-Yn[j+1],pm1=Yw[i+1]-Yw[j+1],om2=Yn[i]-Yn[j],pm2=Yw[i]-Yw[j];dCv=om1*Ua-pm1*Jg;dCu=O[u]*pm2-Lw[u]*om2;}Za penV=Ve*Yz 0.5,0.06*dv)+Uf 0.65*Za(dCv)*Xw,-0.5*Ve,2.0*Ve)Vl penU=Ve*Yz 0.5,0.06*du)+Uf 0.65*Za(dCu)*Xw,-0.5*Ve,2.0*Ve)Xa entry=((penV<=penU?2:1)<<16)|v;Za forgone=p<0?0:lost-res[p]Vl Xm=join-rent*tax[Wd-gammaX*forgone-(1-gammaX)*bid[v]*Q3-Yz penV,penU)-Ve*(0.25*abs(i-j)/N)Zq p>=0)Xm-=Q4*Ve*(trust[p]/16.0)Zq v==X5[u].Xy())Xm+=.35*Ve;Za z=join*r,reg=z-(bid[v]+res[u])*r,di=abs(i+1-j),fee=r*tax[Wd Vl pu=dCu*(r*
Xw),pv=dCv*(r*Xw)Vl Lb=Uf Yz pu+.1*du,pv+.1*dv),-1.,3.)Vl Qp=.29*Yz 8.,.2*Yz du,dv))-.74*Yz 1.,.2*du)-.54*Yz 1.,.2*dv)Vl Lc=1.9*z+3.02*reg-1.16*Xi 0.,reg)-1.18*forgone*r-1.37*Yz 1.,fee);Lc+=Qp-.4*Yz 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X5[u].Xy());Lc-=alive*(p>=0?trust[p]/16.:0.);Lc-=valuePrice*(.39*Uf pu,-1.,3.)+.25*Uf pv,-1.,3.)-.24*Uf Yz pu,pv),-1.,2.)+.71*Lb+.51*Uf Lb,0.,2.));Xm=(1.-blend)*Xm*(r*4.9)+blend*Lc-drop*(i+1==j)Xa k=Yu++;Y4 k&&U2[k-1]<Xm){U2[k]=U2[k-1];Qn[k]=Qn[k-1];--k;}U2[k]=Xm;Qn[k]=entry;}}Vf initialExtraPrice(Yv Qd sum=0.0;Wv)sum+=abs(Za(Jg)*Yw[N]-Za(Ua)*Yn[N])*Xw;Zd Uf 0.003*N/(sum+0.1),0.45,4.0);}Vg tableQ Yh[32],slotsQ[25][32];Ze Zi Zl Yh Yh;Yd fillQ(Zc u,Zv sh Yb cs=Yz sh,(Zv)Jy[u]);Ya<32;++i Yb h=slotsQ[cs][i];Lr[i]=cs?PREF[u*24+h]:u;}}Yd initQ(Zv sh){Ya<=N;i++)Zl[i][N]=Zl[N][i]=0;V8=1;k<=24;++k Qd prob=0,g=0;Zc j Qy i=1;i<=k;++i)g+=Ui/i;Ya<k;++i){prob+=g/k;g-=Ui/(i+1);Y4 j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Yo++u){fillQ(u,sh);Wv)Zl[Wd=(sr(Ka&Vc+((sr(Ka Vr<<19);}}Vg oldP=2,GAP=6,coalP=3;Wj quick(Yv,X7,V7&m){Zt r=X8 Xa u=Jd Zt(Zi(r))*N)Wu Zq Zc(r>>Ke(r Hv Vo)*na)Hv];Vi(r&3)Lh&&Wq)u=BADA[((r Hv Vo)*Wq)Hv]Xa id=0,x=Kk,e=Lr[(r>>35)&31]Xa v=e Vo;if(Jd r>>47)&7)<oldP&&Qh>=4){id=((r>>56)*Qh)>>8;Qx[id]Zq v<0||Ug(x+1)==v){id=Y3.alternative(u,id,(r>>4)&255);Qx[id H4}e=v Wm y=Vm Zq Kl Yp X0=x<y;Yp X1=((e Hv)&&((r>>40)&3))?Yp(e Vr:Yp(r>>42&1)Xa Jl=1+Jd(r>>50 Vo)*GAP)>>14)Zq Jd r>>43)&7)<coalP)Jl=X1?Vy[v]:Uj[u];{if(X1?(x+Zc(X0)<V1-8||x+Zc(X0)>Vs+8):(y-Zc(X0)<J9-8||y-Zc(X0)>Qe+8))Yc Vd!(e Hv)&&oldP>Zc(r>>47&7)&&Qh>=4 Yb ref=id;Jl=1;if(X1){Y4 y+Jl<N&&Y3.Ys[Z0[y+Jl-1]][ref]==Z0[y+Jl])++Jl Ln{Y4 x>=Jl&&Y3.Ys[Z0[x-Jl]][ref]==Z0[x+1-Jl])++Jl;}}Zc z=X1?y+Jl:x+1-Jl;Zc a=V3=X0?Yz x+1,H0,z)):y;Zc b=Jf=X0?(X1?y:x+1):Yz x,Xi y+1,z))Xa c=X0?Xi y,Yz N,z)):x+1;V0=c-1;Zc i=a?Z0[a-1]:N,j=Z0[b-1],k=Z0[c-1],A=Z0[a],D=Z0[b],C=c==N?N:Z0[c];Zi g=Zl[i][D]+Zl[j][C]+Zl[k][A],h=Zl[i][A]+Zl[j][D]+Zl[k][C];Jc=Zc(g&Xk-Zc(h&Xk;Je=Zc(g Ji-Zc(h Ji;Kj=(Yn[c]-Yn[b])*(Ut)-(Yw[c]-Yw[b])*(Un);Yq}Vg crossed Yh[6],xc Yh,scan;Vf term,Jm;Ze X4 Ld Yh Yh;Z6 Zc crossVal(Yv,Zc a,Zc c Qr=Z0[a-1],v=Z0[c-1],V2[c];Zd Ld[u][y]+Ld[v][x]-Ld[u][x]-Ld[v][y];}Yd pairCuts(Yv,Zc u Yb a=Kk+1,n=0,k[6]Zq a<N)Zb z=0;z<Jy[u];z Hu b=Z5[PREF[24*u+z]Vo]Xa d=abs(b-a)Zq!b||d<2 Xs v=Z0[b-1],V2[b]Xa A=Wx(x,b)+Wx(y,a)Xa B=Wx(u,b-1)+Wx(v,a-1)Xa g=crossVal(s,Qi-Zc(term*28000*(Za(d)/N+.16*Yz 9,Yz A,B)))Lg n>=6&&g<=k[5]Xs t=Yz n,5);Y4 t&&k[t-1]<g)k[t]=k[t-1],Hj[t]=Hj[t-1],--t;k[t]=g;Hj[t]=y;n=Yz 6,n+1);}xc[u]=n;}Wj braid(H5,Zc Yy,Zc bias Qr=Uy(N),x=Kk+1 Zq!xc[u]||x>=N)Lk y=Z5[Hj[Uy(1+Uy(xc[u]))]]Zq x>y)Qc(x,y)Zq!x||x+1>=y)Lk a=0,b=0,c=0,d=0;Za Zz=-1e99;Xg<scan;j++){Zt w=Kb Xa i=1+Jd(w Wu*Yy)Wu Xa k=(w&15)<(Zv)bias?i:1+Jd(w>>8 Vo)*Yy)Hv)Xa A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zq!A||A<0||B>=C||D>=N Xs f=w&16?crossVal(s,A,C):crossVal(s,B,D);ll Y9=(Yn[D]-Yn[B])*(Yw[C]-Yw[A])-(Yw[D]-Yw[B])*(Yn[C]-Yn[A])Vl q=f-Y9*Jm;if(q>Zz)Zz=q,a=A,b=B,c=C,d=D,Kj=Y9;Vd!a)Yc Xu=2;V3=a;Jf=b;V0=d-1;m.j=c;Z4 add=Lt Yb x=Vv-1],y=Z0[j-1],v=Vv],w=Z0[j];Zi l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);Jc+=Jd t&Vc+(z&Vc)-Jd l&Vc+(h&Vc);Hs+(h Vr);};add(a,c);add(b,d);Yq}Vf coins[4096];Vg multiK,nShift;Wj fan(H5,Za U5,Za Z2,Za slack,Za&Wg){Zt a=Kb,b=Kb Xa u=Jd Zt(Zi(a))*N)Wu Zq Zc(a>>Ke(a Hv Vo)*na)Hv];Vi!(a&3)&&Wq)u=BADA[((a Hv Vo)*Wq)Hv]Xa i=Kk+1,e=Lr[a>>35&31],v=e Vo;if(Zc(a>>46&7)<oldP&&Qh>=4){Qx[(a>>56)*Qh>>8 H4 e=v Wm j=Vm
Zq i==j||i-1==j)Yc Yp X1=e Hv&&(a>>40&3)?Yp(e Vr:Yp(a>>42&1)Zq X1?Wx(v,i-(i>j))>8:Wx(u,j-(i<=j))>8)Lk x=i==N?N:Vv],y=!j?N:Z0[j-1];ll q=Yn[j]-Yn[i],p=Yw[j]-Yw[i]Vl P=Xw*Z2*p,Q=Xw*Z2*q;Zc Jl=Zc(a>>43&7)<coalP?(X1?Vy[v]:Uj[u]):1+Jd(a>>50)*nShift)>>14)Xa mn=i<j?(X1?j+1:0):j+1,mx=i<j?(X1?N:i-1):i-1;if(mn>mx)Lk k=X1?Yz mx,j+Jl):Xi mn,i-Jl);Zi l=Zl[Wd,h=Zl[u][x]+Zl[y][v];Vh Ve=Yi*Kf;Za th=1/U5,Zz=0;Zc kept=-1;Zb t=0;t<multiK;t Hu w=k+(X1?t:-t)Zq w>mx||w<mn)w=X1?mn+t-1:mx-t+1;if(w<mn||w>mx)Xc Zc o=w?Z0[w-1]:N,d=w<N?Z0[w]:N;Zi ge=l+Zl[y][d]+Zl[o][x],old=h+Zl[o][d]Xa dg=Zc(ge&Xk-Zc(old&Xk,dr=Zc(ge Ji-Zc(old Ji Vl Jn=coins[b&4095]*th;Za z=slack+dg*Ve-dr*2e-6-(Yn[w]-Yn Ls*P+(Yw[w]-Yw Ls*Q+Jn;if(z>Zz){Zz=z;Wg=Jn;kept=w;Jc=dg;Je=dr;Xc}b>>=12;Vd kept<0)Yc k=kept;V3=Yz{i,j,k});V0=Xi{i,j,k})-1;Jf=i+j+k-V3-V0-1;Kj=(Yn[k]-Yn Ls*p-(Yw[k]-Yw Ls*q;Yq}Vg maxBlock,extendC;J6 lift(Yg,Zn&w,Za Jn,Um,RNG&r Xh=V0+1;Yp Xf=b-a<c-b;if(Yz b-a,c-b)>4||c-a<3)Yc Zt keep[8]={};Z4&Qn=Xf?Ly:Lx;Z4 add=Xv v H2*p=&Qn[H9*v]Y0 z=0;z<H9;z++)keep[z]|=p[z];}Xa l=Xf?b:a,h=Xf?c:b;V8=Xf?a:b;k<(Xf?b:c);k++)add(X2)Xa p Yh,t Yh,n=0,f=0;Yp spread=extendC&&Uy(16)<extendC;Zc Q7=-1;Zb d=0;d<h-l;d Hu k=Xf?l+d:h-d-1,x=X2;Yp force=keep[x>>6]>>(x&63)&1 Zq!force&&spread&&k==Q7){force=Ki add(x);Vd force Y7 n>=maxBlock)Yc t[n++]=x;if(spread&&((Xf?Vy[x]:Uj[x])>1))Q7=k+(Xf?1:-1)Ln p[a+f++]=x;Vd!n||!f)Yc if(Xf){copy(Lp+a,Lp+b,p+a+f);copy(t,t+n,p+c-n)Ln{reverse(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);copy(Lp+b,Lp+c,p+a+n)Wm dg=0,de=0,Vj=-w.Vu(m),u=Ug(a-1),v=u;ll po=Yn[a],dc Qy i=a;i<=c;i Hu x=i==c?Ug(c):p[i],y=Ug(i);Zi j=sr(u,x),k=sr(v,y);dg+=Zc(j&Vc-Zc(k&Vc;de+=Zc(j Vr-Zc(k Vr;u=x;v=y;if(i==c)Xc Zc d=Wx(x,i)Zq d>8)Yc Vj+=d*w.U7[x];dc+=(po-Yn[Z5[x]])*Lw[x];po+=O[x];Vd H3+dc>B||dg*Kf*Yi-de*2e-6-Z2*dc*Xw+Jn<=Zw*Vj)Yc copy(p+a,p+c,Lp+a);s.W3(a,c-1);H3+=dc;s.Gi+=dg;s.Ei+=de;s.syncGE();w.update(s,m,Vj);Yq}Vf shock[65536],therm,baseNoise;Vg lenG,keepG;J6 heatBath(H5,Za U5,Um,Za&Wg Yb a=(Wq&&Uy(4)Lh)?(Z5[BADA[Uy(Wq)]]+1)%N:Uy(N)Xa Wo=Yz N-a,Uy(16)<keepG?Vy[Z0[a]]:1+Uy(lenG))Xa b=a+Wo,V2[b-1],lo0=0,hi0=N-Wo;Zb i=a;i<b;i++Qr=Vv];lo0=Xi lo0,J9-i+a);hi0=Yz hi0,Qe-i+a)Y0 v:Vx[u]H1 Vm<a)lo0=Xi lo0,Vm+1)Y0 V5)if(Vm>=b)hi0=Yz hi0,Vm-Wo);Vd lo0>hi0)Lk l=Ug(a-1),h=Ug(b);Z4 Xm=Lt){Zi z=sr(i,j);Zd Zc(z&Vc*Yi*Kf-Zc(z Vr*2.e-6;}Vl Q3=Z2*Xw*(Ut),beta0=Z2*Xw*(Un)Vl c0=Xm(l,x)+Xm(y,h)-Xm(l,h)-Q3*Yn[a]+beta0*Yw[a];Zv Vq=Kb Vo;Za T=therm/U5,ss=0;Zc Qm=-1;Za Zz=c0+T*baseNoise*shock[Kb Vo]-Yz 2.e-3,Zw*8)Y0 k=lo0;k<=hi0+Wo;k++Y7(k>=a&&k<=b)||(k<a?k:k-Wo)<lo0||(k<a?k:k-Wo)>hi0 Xs i=Ug(k-1),j=Ug(k)Vl z=Xm(i,x)+Xm(y,j)-Xm(i,j)-Q3*Yn[k]+beta0*Yw[k]Vl nx=shock[(Vq+k)Vo]*T;if(z+nx>Zz)Zz=z+nx,Qm=k,ss=nx;Vd Qm<0)Yc V3=Yz a,Qm);V0=Xi b,Qm)-1;Jf=Qm<a?a:b;Wn;Wg=Xi 0.,ss);Yq}Vg invK,invQ Yh[12],nr Yh;Yd Ur{Z9 v Hu n=0;Za Qb[12];Ye{if(Xb[Wd<-1e6 Uw x=Xb[Wd-Q3*res[u]Xa t=Yz 11,n)Zq n==12&&x<=Qb[11])Zf Y4 t&&x>Qb[t-1])Qb[t]=Qb[t-1],invQ[v][t]=invQ[v][t-1],t--;Qb[t]=x;invQ[v][t]=u;n=Yz 12,n+1);}nr[v]=n;}}Vg layers;Vf origin,Le,recovery;Vf weightR,limitR,pruneR,scal;Ze array<ll,3>oldKey[24];Vg W4;Vg tick,timeoutR;Vf caution;Vg dead Yh Yh;Vg nextK,stepK;Z6 Yt turn(Ku,Zh V7&m,Zc Xn Y7 w.U6){Vp;Zd Wm*p=Js+V3,x=Jf-V3,y=V0+1-Jf,t Yh Zq x<y){Ql(t,p,Y8*x)Qu,p+x,Y8*y);Ql(p+y,t,Y8*x)Ln{Ql(t,p+x,Y8*y)Qu+y,p,Y8*x);Ql(p,t,Y8*y)Wm was=w.Va;w.Va+=Xn;Zc Xx=was?w.Y6[V3]:0;ll o=Yn[V3],r=Yw[V3]Y0 k=V3;k<=V0;k Hu v=X2;Z4&z=data0[v];Vm=k;Yn[Wy=o+=
z.o;Yw[Wy=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Xb[k]=w.U7[v];w.D[k]=b*H0,Xi l,h));w.Y6[Wy=Xx+=w.D[k];Vd w.Va Y7!was)fill(w.Y6+1,w.Y6+V3+1,0)Zq!was)fill(w.Y6+V0+2,w.Y6+N+1,Xx);Vi Xn)V8=V0+2;k<=N;k++)w.Y6[k]+=Xn;}s.W2;}J6 retried;J6 Lf(Ku,Zh V7&m,Za room,Um,Zc Wp Y7 Wp==W4)retried=Zp Zc old=w.Vu(m);oldKey[Wp]={H3,s.Gi,s.Ei};Z4 no=[]Wk{Yc}Xa v=w.Vj(s,m,old,no)Zq v==w.X6)Yc turn(s,w,m,v);room-=v*Zw;Zc cuts[3]={V3,V3+V0+1-Jf,V0+1}Xa g=-1;Za low=1e5;V8:cuts)if(k&&k<N Yb x=Z0[k-1],y=X2 H6 Vl z=(e&Xk*Kf*Yi-.002*((e Ji*Kf)-res[x]-bid[y]Zq z<low)g=k,low=z;Vd g>0 Qr=Z0[g-1],v=Z0[g]Xa limit=Yz Jy[u],stepK)Xa n=Yz invK,nr[v])Vl Zz=Wp?-Le:0.,remain=0;Za bound=Wp?-Le-limitR*scal:0.;Za ceiling=Wp?pruneR*scal:0.;V7 more,backup;Zc arg1=N,arg2=N;Zh Yp branch=Wp&&!retried;Za Xt=Zz,K2=0.;Zc Jo=limit+n;Zc trials=Jo?nextK:0;Zc z0=0,Wo=1;Zc a0=Z0[g-1],b0=Z0[g];Zi old=Zl[a0][b0]Y0 t=0;t<trials;t+=2 Yb z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;Zc i=g,j=g;if(z<limit)j=Z5[PREF[u*24+z]Vo];Y5 i=Z5[invQ[v][z-limit]]+1;Zc Jl=Wo Zq++z0==Jo)z0=0,++Wo;if(i==j||i==j+1 Xs a=Yz i,j),b=Xi i,j)Xa xi=i==g?a0:Vv-1],yi=i==g?b0:i==N?N:Vv],xj=j==g?a0:j?Z0[j-1]:N,yj=j==g?b0:Z0[j];Zi one=Zl[xi][yj],two=old+(i==g?Zl[xj][yj]:Zl[xi][yi]);ll po=Yn[i],pp=Yw[i],O2=Yn[j]-po,P2=Yw[j]-pp;Zc k0=i>j?Xi a+1,b-Jl):H0,a-Jl),k1=i>j?Yz b-1,a+Jl):Yz N,b+Jl)Y0 X1=0;X1<2;X1 Hu k=X1?k1:k0;if(k==a||k==b)Zf V7 h;Zc L=h.a=Yz a,k),D=Xi b,k),C=h.b=a+b+k-L-D;h.c=D-1;if(L==V3&&D-1==V0&&C==cuts[1])Zf if(!w.U6&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8)Xs xk=k?Z0[k-1]:N,yk=k<N?X2:N;Zi A=one+Zl[xj][yk]+Zl[xk][yi],Z=two+Zl[xk][yk];h.dGi=Zc(A&Xk-Zc(Z&Xk;h.dEi=Zc(A Ji-Zc(Z Ji;h.dC=(Yn[k]-po)*P2-(Yw[k]-pp)*O2;Za rem=room+h.dGi*Kf*Yi-Ko*h.dEi-h.dC*Z2*Xw;Zc d=w.Vu(h)Zq rem+Zw*d<=bound Xs p=w.Vj(s,h,d,Xv z){Zd rem<=Zw*z+bound;}Lg p==w.X6||rem<=Zw*p+bound Uw Kg=room+deltaF(s,h,1,Z2)Vl K3=Kg-Zw*p;if(K3<=bound)Zf array<ll,3>U2{H3+h.dC,s.Gi+h.dGi,s.Ei+h.dEi}Xa ix=Wp;Y4 ix<=W4&&oldKey[ix]!=U2)ix++Zq ix<=W4)Zf if(K3>0 Y7!Y1,h))Zf turn(s,w,h,p);Yq}{Z4 weak=Xv x,Zc y Y7 x==N||y==N)Zd 0.;Za q=res[x]+bid[y]H6;Zd q-(e&Xk*Kf*Yi+.002*((e Ji*Kf);}Vl opt=Xi{weak(xi,yj),weak(xj,yk),weak(xk,yi)});K3+=Yz ceiling,weightR*opt)Zq K3<=Hx Xs x=Z0[L],y=Z0[D-1]Zq tick-dead[x][y]<timeoutR)K3-=caution*scal;if(K3<=Hx||!Y1,h))Zf if(K3>Zz Y7 branch)backup=more,Xt=Zz,K2=remain;Zz=K3;more=h;remain=Kg;arg1=x;arg2=y;}Vi h.a!=more.a||h.b!=more.b||h.c!=more.c){backup=h;Xt=K3;K2=Kg;}bound=Xi bound,Hx-ceiling);}}Vd more.b Y7 Lf(s,w,more,remain,Lq,Wp-1))Yq dead[arg1][arg2]=tick;if(backup.b&&!retried){retried=Ki if(Lf(s,w,backup,K2,Lq,Wp-1))Yq}}}V7 inv;inv.a=V3;inv.c=V0;inv.b=cuts[1];inv.dC=-Kj;inv.dGi=-Jc;inv.dEi=-Je;turn(s,w,inv,-v);Yc}Yr Survival{Zc Hy=0,n Yh,Xz Yh;Yt update(Yv){++Hy;Qw Qr=X2,v=Ug(k+1)Zq n[u]&&Xz[u]==v)n[u]++;Y5 n[u]=1,Xz[u]=v;}}Za strength Y2 J8 n[a]&&Xz[a]==b?Yz 1.,Za(n[a])/Xi Hy,1)):0.;}}U9;Yr Trellis{using U64=Zt;Ze Vz M=5121,H=8192,K=12288,J=4096;Yr Arc{J0 v,Q7;};Yr Front{Zc tail,Ys;Za score;};Yr Set{U64 U2;Zc head;ll Wa;U64 sig;};Yr Map{Set Wr[M+1]Xa Yu=0;Zc Qn[H]={};X4 Ws[4][J],Ys[4][M+1];Yt Wt){Yu=0;memset(Qn,0,sizeof(Qn));memset(Ws,0,sizeof Ws)Wm slot(U64 x){Zv g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Y4 Qn[g]&&Wr[Qn[g]].U2!=x)g=(g+1)&(H-1);Zd g Wm add(U64 x,U64 sig=0 Yb&i=Qn[slot(x)]Zq!i){i=++Yu;Wr[i]={x,-1,0,sig}Y0 Hm<4;b++H2&w=Ws[b][(sig>>(b*12))&(J-1)];Ys[b][i]=w;w=i;}}Zd i;}}tables[2];Front line[2][K];Arc choice Yh[K];X4 p[M]Yh;U64 U2
[512],Qk[M],tag Yh,J1[M]Xa n=0;Zc size=3840;Za Xx=0.283,Ys=Xx;Trellis(){RNG r(93979)Y0 z=0;z<512;z++){U2[z]=(Kb&~511ull)|z;if(z<505)tag[z]=Kb&~(U64(J-1)<<((z&3)*12));}}Yt save(Yv,Za Ue Y7 Ue<Ys||n>=size||n>=M-1)Zd;copy_n(Js,N,p[n++]);Ys+=(.985-Xx)/size;}Yt solve(Zk,Za stop,Zc Up=0,Za Z2=1.){copy_n(Js,N,p[n])Xa r=n+1-Up;Wb(Qk,r,0);Wb(J1,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->Wt);x->Wr[x->add(0)].head=0;u[0]={N,-1,0}Vl Wh=Yi*Kf;Za Zz=We;Zc end=-1,idx=-1;Za Wg=0;Z4 w=[&]Y2{Zi h=Zl[a][b];Zd(h&Xk*Wh-(h Ji*Ko;}Xa by[M]Xa firstOut Yh,lastIn Yh;Vn Qr=Vv];Qt]=N;lastIn[i]=-1;Zb V5)Qt]=Yz Qt],Vm)Y0 v:Vx[u])lastIn[i]=Xi lastIn[i],Vm);}Qw Y7!(k&3)&&Zu>stop)Xc y->Wt)Y0 j=0;j<r;j Hu v=p[j+Up][k];Qk[j]^=U2[v];J1[j]^=tag[v];by[j]=y->add(Qk[j],J1[j])Wm h0=k+1,R=Up?7:15;Zb i=k;i>=H0,h0-R);i--Y7 Qt]<h0||hi[Vv]]<h0)Zf Zb j=h0;j<Yz N,h0+R);j++){U64 x=Qk[r-1],z=J1[r-1]Y0 l=0;l<Yz{5,h0-i,N-j});l Hu a=Vv+l],b=Z0[j+l]Zq Qt+l]<h0||hi[a]<h0||lastIn[j+l]>=h0||lo[b]>=h0)Xc Yp ok=Ki Zb t=0;t<=l;t++H1 isAnc(Vv+t],b)||isAnc(a,Z0[j+t]))ok=Zp if(!ok)Xc x^=U2[a]^U2[b];z^=tag[a]^tag[b]Zq!l||j==h0||i+l==k)y->add(x,z)Zq j>h0&&i+5<h0)Xc}}}Zc q=0;Zc ref=X2,Q4=k?Z0[k-1]:N;Wg+=w(Q4,ref)-Yn[k]*Lw[ref]*Xw*Z2;Zb h=1;h<=x->Yu;h++){Set&Q6=x->Wr[h]Zq Q6.head<0)Zf Zb Hm<4;b++)Zb t=y->Ws[b][(Q6.sig>>(12*b))&(J-1)];t;t=y->Ys[b][t]){U64 Xn=Q6.U2^y->Wr[t].U2;Zc z=Xn&511 Zq(z&3)!=b||z>=N||Xn!=U2[z]||lo[z]>k||hi[z]<k Uw Kg=-1e30;Zc arg Qy i=Q6.head;i>=0;i=u[i].Ys Qd f=u[i].score+w(u[i].tail,z)Zq f>Kg)Kg=f,arg=i;}Kg-=Q6.Wa*Lw[z]*Xw*Z2;Set&to=y->Wr[t];to.Wa=Q6.Wa+O[z]Zq q>=K)Zf choice[k][q]={(J0)z,(J0)arg};v[q]={z,to.head,Kg};to.head=q;if(t==by[r-1]Yb Xz=k+1<N?Z0[Wy:N;Za f=Kg-Wg+w(z,Xz)-w(ref,Xz)Zq f>Zz)Zz=f,end=k,idx=q;}++q;}Vd!q)Xc Qc(Ka;Qc(x,y);Vd end<0)Zd;Z4 ans=Z0;V8=end;k>=0;k--H2 a=choice[k][idx];idx=a.Q7;ans[k]=a.v;Vd X3(ans)&&scoreF(ans)>s.F()+We Y7 fullCost(ans)<=B)s.Wt ans),Ym Vi Z2<2.5&&Zu<stop)solve(s,stop,Up,Z2==1.?1.5:2.5);}}};Ze Trellis net;Yr Flow{Zt known Yh[8]={};X4 Q7 Yh={},Lb Yh={}Xa periods=0;Za turn=1.,nov=1.,response=1.,switched=-1.;Yt observe(Yv,Za Xo Yb dif=0,add=0,dist=0;Qw Qr=X2,v=k==Hw?N:Z0[Wy;Zt&Qn=known[u][v/64],h=W8(v&63);dif+=v!=Q7[u];add+=!(Qn&h);Qn|=h;dist+=Yz 12,abs(Lb[u]-k));Lb[u]=k;Q7[u]=v;Vd++periods==1)Zd;Za z=dif+.03*N;turn+=.2*(Za(dif)/N-turn);nov+=.2*(add/z-nov)Vl movement=Uf dist/(9.*z)-(1.23-.46*Xo),-.55,.55);response=exp(0.5625*movement)Vl detect=nov;if(switched<0&&Xo<origin&&Xo>=.18&&detect<0.07){switched=Xo;origin=Xo;}}}Kw;Yr Pivot{Zc mode=1,extent=12,outer=5;Zc every=2048,bias=5;Za heat=.35,Xx=.28;Yr Option{ll Y9;Za U2;Zc cut,K3,risk,Xn;};Yr List{Option a[16]Xa n,edge;Yt put(Option q Yb j=n++;Y4 j&&a[j-1].U2<q.U2)a[j]=a[j-1],--j;a[j]=q;}};Yr Pick{V7 m;Zc mid=0,Xn=0;Za Xm=0,U2=0;};Vf jitter(Za amp,Zv seed,Zc u,W0 amp*shock[((seed^Zv(u*509+v))*0x9e3779b9u)Hv];}Yp choose(Yv,Zh Zn&w,Zc h,Um,Za Jn,Za scatter,Zv seed,Pick&ans){List X0[41],Xf[41]Xa sizes[2]={};Vh Wh=Yi*Kf;Zh Yp clean=Qsum+s.G>=1.;V9 f=Z0[h-1],t=Z0[h];Zv base=Zl[f][t]Y0 X1=0;X1<2;X1 Hu n=X1?N-h:h;Z4 groups=X1?Xf:X0;Zb Q8=0;Q8<=Yz n-1,extent);Q8 Hu i=X1?h+Q8:h-Q8;Zc u=X1?Vv]:Vv-1]Zq Wx(u,h-1+X1)>8||(!Q8&&mode==2))Zf Z4&q=groups[sizes[X1]];q.n=0;q.edge=u Zq!Q8)q.put({0,0,h,0,0,0});Y5 Zb Wo=1;Wo<=Yz n-Q8,outer);Wo Hu c=X1?i+Wo:i-Wo;V7 m;V3=X1?h:c;Jf=i;V0=(X1?c:h)-1 Zq!Y1,m))Xc Zc Xn=w.Vj(s,m,w.Vu(m),[]Wk{Yc}Lg Xn==w.X6 Xs p=c?Z0[c-1]:N,d=c<N?Z0[c]:N;Zv old=Zl[p][d]+Zl[Vv-
1]][Vv]];Zv Lc=X1?Zl[p][t]+Zl[Vv-1]][d]:Zl[p][Vv]]+Zl[f][d]Xa g=Zc(Lc&Xk-Zc(old&Xk,r=Zc(Lc Ji-Zc(old Ji;ll money=(Yn[V0+1]-Yn Ls*(Yw[i]-Yw[V3])-(Yw[V0+1]-Yw Ls*(Yn[i]-Yn[V3]);q.put({money,g*Wh-r*Ko-money*Z2*Xw-Xn*Zw,c,g,r,Xn});Vd q.n)++sizes[X1];}}Zb Ub<sizes[0];a++)Zb Hm<sizes[1];b++H2&x=X0[a];Z4&y=Xf[b]Xa u=x.edge,v=y.edge Zq(u==f&&v==t)||(mode==3&&u!=f&&v!=t))Zf Zv e=Zl[Wd Xa g=Zc(e&Xk-Zc(base&Xk,r=Zc(e Ji-Zc(base Ji Vl center=g*Wh-r*Ko+Jn;Za noise=jitter(scatter,seed,Ka Vl Q0-1.e-12;Ya<x.n;i++H2&l=x.a[i]Zq clean&&l.U2+y.a[0].U2<cutoff)Xc Xg<y.n;j++H2&z=y.a[j]Zq clean&&l.U2+z.U2<cutoff)Xc V7 m;V3=l.cut;V0=z.cut-1;Jf=Kk+1;m.j=Vm;Jc=g+l.K3+z.K3;Je=r+l.risk+z.risk;Kj=l.Y9+z.Y9;Zc Xn=l.Xn+z.Xn;Za d=Uc,1,Z2)-Zw*Xn;if(d+Jn<=0 Uw Va=d+Jn+noise;if(Va>ans.U2)ans={m,h,Xn,d,Va},Q0-1.e-12;}}}Zd ans.mid!=0;}Yd apply(Ku,Zh Pick&ans H2&m=ans.m;Zc h=ans.mid;Z4 b=Lp Zq Jf<h)rotate(b+V3,b+Jf,b+h)Zq m.j>h)rotate(b+h,b+m.j,b+V0+1);s.W3(V3,V0);s.W2;w.update(s,m,ans.Xn);}Yp drive(Ku,RNG&r,Za U5,Um Yb h=1+Uy(Hw)Zq Wq&&Uy(8)<bias)h=Yz Hw,Z5[BADA[Uy(Wq)]]+1);Pick a;Zv seed=Kb Zq!choose(s,w,h,Lq,coins[seed&4095]/U5,heat/U5,seed,a))Yc apply(s,w,a)Zq!w.Va)Ym Yq}};Yd refreshValues(Yv){Zb Ub<N;++a){BESTV[a]=-1e9;Zb c:X5[a])BESTV[a]=Xi BESTV[a],sv(a,c)*Yi Us(a,c)-gammaX*bid[c]);}}Yd mirror(Ku,Zv Zr){mirrored=!mirrored;Qc(O,Lw);Qc(Vx,Kv);Qc(Lx,Ly);reverse(topo.Yl,topo.Qg);Vn Yb l=lo[i];lo[i]=Hw-hi[i];hi[i]=Hw-l;data0[i]={Zc(O Ls,Lz};Qc(res[i],bid Ls;xc[i]=0;Xg<i;j++){Qc(SR[i*N+j],SR[j*N+i]);Qc(Ld[W1,Ld[j]Ls;Qc(tax[W1,tax[j]Ls;Qc(Xb[W1,Xb[j]Ls;Qc(dead[W1,dead[j]Ls;}}Zb t=0;t<Qh;t Hu a Yh;Wb(a,N,-1);Yf Yb Qx[t]Zq v>=0)a[v]=u;}Ye Y3.Ys[u][t]=a[u];}Y3.indexRows();Z4 flip=[&](Zo&x){reverse(x.p.Yl,x.p.Qg);x.W3(0,Hw);};Qc(Vy,Uj)Zq U9.Hy){Survival tmp{};tmp.Hy=U9.Hy;Wb(tmp.Xz,N,-1)V6 a Hu b=U9.Xz[a]Zq b>=0)tmp.Xz[b]=a,tmp.n[b]=U9.n[a];}U9=tmp;Vd Kw.periods Yb old Yh;Wb(old,N,N)V6 a++){old[Kw.Q7[a]]=a;Kw.Lb[a]=Hw-Kw.Lb[a];}copy_n(old,N,Kw.Q7)V6 a++){Kw.known[a][N/64]&=~(W8(N%64))Y0 Hm<a;b++H2&x=Kw.known[a][b/64];Z4&y=Kw.known[b][a/64]Zq((x>>(b%64))^(y>>(a%64)))&1)x^=W8(b%64),y^=W8(a%64);}}}flip(s);flip(K1);w.Wt s);Qw)w.Y6[Wy=w.Y6[k]+w.D[k];Ya<He;i++)reverse(net.p[i],net.p[i]+N)Xa lower Yh,upper Yh;Yf Yb a=J9,b=Qe Y0 v:Vx[u])a=Xi a,Vm+1)Y0 V5)b=Yz b,Vm-1);lower[u]=a;upper[u]=b;}Vh local=.47,dis=.65,Y9=.72;Ye V4(Xb[Wd>-100. Yb i=Kk,j=Vm;Z4 penalty=Xv a,Zc k,Zc d Yb Qm=k-(d<k)Vl charge=Za((Yn[k]-Yn[d])*Lw[a]-(Yw[k]-Yw[d])*O[a])*Xw;Zc Jl=H0,Xi lower[a]-Qm,Qm-upper[a]));Zd Y9*Uf charge,-.4*scal,2.*scal)+dis*scal*Yz 1.,.24*Jl);}Vl fee=Yz penalty(u,j,i),penalty(v,i+1,j));Xb[Wd=sv(Ka*Yi-.002*rv(Ka-.075*tax[Wd-local*(fee+scal*.55*abs(i-j)/N);}Jj;Ju;}Ze Vz archEvery=32,archLen=5;Ze constexpr Za archStart=.29,archHeat=1.3;J6 arch(Ku,RNG&r,Za U5,Um Qr=Uy(N)Zq Wq&&Uy(3)Lh)u=BADA[Uy(Wq)]Xa v=Lr[Uy(32)]Vo;if(Uy(3)Lh&&nr[u]){v=u;u=invQ[v][Uy(Yz nr[v],5))]Wm b=Kk+1,c=Vm Zq b+2>c)Lk l=Yz b,1+Uy(archLen)),q=Yz N-c,1+Uy(archLen)Lg Uy(2))l=Uj[u]Zq Uy(2))q=Vy[v]Xa a=b-l,d=c+q;if(a<0||d>N)Lk lo0=Xi{b+1,J9-4,V1-5}),hi0=Yz{c-1,Qe+6,Vs+5}Lg hi0<lo0)Yc ll L=Un,R=Yn[d]-Yn[c],P=Ut,Q=Yw[d]-Yw[c]Xa V2[d-1],i=a?Z0[a-1]:N,j=d==N?N:Z0[d],f=Z0[b],t=Z0[c-1];Zv add=Zl[i][f]+Zl[t][j]+Zl[Wd;Zv sub=Zl[i][x]+Zl[u][f]+Zl[t][v]+Zl[y][j]Vl temp=archHeat/U5;Za Zz=0;Pivot::Pick ans;Zb h=lo0;h<=hi0;h Hu k=Z0[h-1],z=Z0[h];Zv A=add+Zl[k][x]+Zl[y][z],B0=sub+Zl[k][z];V7 m;V3=a;Jf=b;m.j=c;V0=d-1;Jc=Zc(A&Xk-Zc(B0&Xk;Je=Zc(A Ji-Zc
(B0 Ji;Kj=(Yn[h]-Yn[b])*P-(Yw[h]-Yw[b])*L+(Yw[c]-Yw[h])*R-(Yn[c]-Yn[h])*Q;Za K2=coins[Kb&4095]*temp;Za raw=Jc*Yi*Kf-Je*2.e-6-Kj*Z2*Xw+K2;if(raw+Zw*w.Vu(m)<=Zz)Zf V7 p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;Z4 no=[]Wk{Yc}Xa X0=w.Vj(s,p,w.Vu(p),no)Zq X0==w.X6 Xs Xf=w.Vj(s,p2,w.Vu(p2),no)Zq Xf==w.X6 Uw Xn=Uc,1,Z2)+K2-Zw*(X0+Xf)Zq Xn<=Zz||!Y1,p)||!Y1,p2))Zf Zz=Xn;ans={m,h,X0+Xf,Xn,Xn};Vd!ans.mid)Yc Pivot::apply(s,w,ans)Zq!w.Va)Ym Yq}Yr Drift{J0 lag[32]Yh;Zc at=0;Za ema=-1;Za observe(Yv,Zc n,Za goal,Zc Kn,Za target,Za Q3 Yb different=0,index=at++%n;Vn Qr=Vv],v=Ug(i+1);different+=lag[index][u]!=v;lag[index][u]=v;Vd at<=n)Zd 1.;Za ratio=(different+.05*N)/(Kn+.05*N)Vl ref=(N*(1.-exp(-target*8192*n*.46/N))+.05*N)/(goal+.05*N)Vl rel=Uf ratio/ref,.35,2.5)Zq ema<0)ema=rel;ema+=.17*(rel-ema);Zd pow(ema,Q3);}}drift;Yd anneal(Zk,X7,Lj,Za heat=Ui,Za mu0=0.0 Y7 heat>.5&&N>=50)K0(Qj+s.G));Vh curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;V9 mode=1,Yy=4,bias=6;Vh factor=2.09,initprice=0.71,pEnd=0.747;scan=2;term=.6;Za qq=1./QG_EST;Jm=29000/(qq*100+.002);U1){xc[i]=0;Xg<N;++j)Ld[W1=Zc(Jm*(qq*sv(i,j)-.002*rv(i,j)));}Jm*=Xw;Vh live=0.874,kept=1.4,rho=.27,Ky=.05;Za ema=-1;Zc hist Yh;Vn)hist[Vv]]=Ug(i+1);V9 chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Za&d:shock Qd u=(Zs(1048576)+.5)/1048576.;d=-log(-log(u));}weightR=.9;limitR=.5;pruneR=.7;scal=Uo;layers=7;recovery=2.18;nextK=30;stepK=5;origin=.34;Vh grantW=0.76,gateW=1,radiusW=1.5;V9 freq=8;caution=.6;timeoutR=17;Vh lose=2.52;invK=stepK;if(invK&&N>=50)Ur Vl Xo=0;Vh ramp=lose*1.875,pivot=.018;V9 liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Ya<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP=5;conf=1.5;Q4=.06;rent=.05;Zh Yp adapt=N>=20,Xp=heat>0.5;if(Xp){Qh=Y3.slot=0;Wb(Vy,N,1);Wb(Uj,N,1);}Za Ve=0.001+38.0*Yz 0.01,Yi)Vl T0=adapt?Ve*(Xp?0.38:0.135):heat*estimateT0(s,X9,1)Vl Tend=adapt?Ve*0.055:T0*1e-4;Za U5=Ui/T0,adj=0.0;long Xz=0;Za Xx=Zu,invDur=Ui/Xi 1e-9,Z1-Xx);Ym long Uv=0,Vb=0;Zn Qp;Zo peak;Za K4=-Z8;Zc arcs=0 Zj Zh Z4&Qn:Kv)arcs+=Zc(Qn Yk);Zh Zv Zr=N<50?0u:(4*arcs<N?6:13);V9 fq=15-mode;if(Zr)initQ(Zr);Yp soft=Hf&&H3<=B;if(soft){Wb(Qp.U7,N,4);Qp.Wt s);Qp.U6=Ki Ye if(J9||Qe!=Hw)Qp.U6=Zp}Za control=Ui;Zc Wi=0;Vh extra=(Hf)?initialExtraPrice(s):0.0;Za Zw=0.0,Z2=Ui;Z4 closeWindows=[&](){soft=Zp if(!Hg)Zd;Z4 p=Q1(Z0)Zq X3(p)&&Uu<=B)s.Wt p);Y5 s=K1;Hg=0;Ym}Vl nextMerge=.625;Za reflect=.45;constexpr Za sens=.92,goalTune=1.1,startLag=.28;Vz tau=15;Ze Pivot dual;RNG pivotRng(X9.s^0xabb195c18ULL)Zj;;Vb++Y7(Vb&255)Lh Qd t=Zu;tick=1+timeoutR+Zc(Vb>>10)Lv*invDur;Xo=Ue;if(soft&&Ue>=reflect&&Ue<.956&&!(Vb&16383)){reflect+=.25;mirror(s,Qp,Zr);K4=-1e20;Z4 invert=[](Z4 Qn Yb Q7 Yh;Wb(Q7,N,-1);Vn)if(Qn[i]>=0)Q7[Qn[i]]=i;copy_n(Q7,N,Qn);};invert(hist);Yj<Yz tau,drift.at);k++)invert(drift.lag[k]);Vd soft&&Ue>=archStart&&!(Vb&(archEvery-1)))Xg<Xi 1,256/archEvery);j++)Uv+=arch(s,Qp,X9,U5,Lq)Zq soft&&dual.mode&&Ue>=dual.Xx&&Ue<.982&&!(Vb&(dual.every-1))&&dual.drive(s,Qp,pivotRng,U5,Lq))++Uv;if(Hf&&Ue>=.08+U9.Hy*.15)U9.update(s)Zq Hf&&!(Vb&16383))Kw.observe(s,Ue)Zq Hf Y7!He&&Ue>=net.Ys){K0(Yi);Jj;}net.save(s,Ue);Vd Hf&&Ue>=nextMerge&&Ue<.975&&!U0){nextMerge+=.085;Zo b=K1;Za f=U4;net.solve(b,Z1,H0,He-960)Lg U4>f+We&&U4-s.F()+Zw*Hg>(Z2-1)*(K1.Y9-H3)*Xw){s=K1;if(soft){Hg=0;Qp.Wt s);}}Vd N>=20&&(Vb&16383)Lh Y7!Vb||(Vb&Vc==0)Ju;Vd Zr Y7(Vb&8191)Lh)updateCoalitions(s,X9)Zq Xp&&(Vb&4095)Lh Qd
f=s.F(Lg f>K4){peak=s;K4=f;Vd(Vb&Vc==0){Y3.save(peak);K4=-Z8;}Vd(Vb&511)Lh Qr=Jd Vb>>8)%N);rerank(s,u);rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,Zr);fillQ((u+1)%N,Zr);Vd Xp)Z2=Ui+initprice*extra*Xi 0.0,Ui-Ue/pEnd);Vi mu0>0.0)Z2=Ui+mu0*Xi 0.0,Ui-1.2*Ue);Vd soft Qd u=Ue/stopsoft;if(u>=Ui)closeWindows();Y5{if(Vb&&!Hg)++Wi;if(Vb&&(Vb&8191)Lh){control=Uf control*exp(.10*(CH*.18-Wi/32.0)),.04,4.0);Wi=0 Zq!Qp.U6&&(Vb Vo)Lh)Qp.adjust(s);}Zw=Ve*.075*.25*control*pow(2.0/.075,u*u);}Vd adapt&&Vb&&(Vb&8191)Lh Qd rate=(Uv-Xz)/8192.0;Za decay=Zr&&Xp?fade:0.01;Za target=factor*(Zr?1.2:Ui)*(Xp?0.019:0.003)*pow(decay,Ue*(1+curve*(1-Ue))*cooldown)Xa changes=0;Vn Yb&h=hist[Vv]],v=Ug(i+1);changes+=h!=v;h=v;}Za goal=N*(1-exp(-kept*target*8192/N))Vl ratio=changes/(goal+.02)Zq Hf){ratio*=Kw.response;if(Ue>=startLag)ratio*=goalTune*drift.observe(s,tau,goal,changes,target,sens);Vd ema<0)ema=ratio;ema+=(ratio-ema)*rho;Za step=Uf-Ky*log(.025+live*ema+(1-live)*rate/(target+1e-6)),-.06,.06);adj=Uf adj+step,-1.8,Ui);Xz=Uv;}U5=Ui/(T0*pow(Tend/T0,Ue)*exp(adj));}Le=recovery/U5;V7 m;Za Wg=-1;if(Zr&&Vb%GRate==0 Y7!heatBath(Jt,U5,Z2,soft?Zw:0,Wg))Zf}Vi Zr&&(X9.s>>60)<(Zv)mode Y7!((X9.s&7)?braid(Jt,Yy,bias):four(Jt,Yy,bias)))Zf}Vi Zr&&Jd X9.s>>60))<mode+fq Y7 Wk(X9.s>>48&15)<chance Y7!fan(Jt,U5,Lq*Yz 10,Hg),Wg))Zf}Vi!quick(Jt))Zf}Vi!propose(Jt,Zr)Uw d=Uc,1,Z2)Zq soft Yb old=Qp.Vu(m)Vl Jn=Ht;Z4 rescue=[&](Za bump Y7 Xu||Xo<pivot)Zd;Za grant=Jn*(lose+Xo*Xo*ramp)Zq Xo>=origin+.01&&d+grant<=bump&&Jd X9.s>>34)&15)<freq Y7 d+grant+radiusW*scal<=bump)Zd;Z4 loss=[&]Y2{if(a<0||b>=N)Zd 0.;Zc V2[b]H6;Zd res[x]+bid[y]-(e&Xk*Kf*Yi+(e Ji*Ko;}Vl opt=Xi{loss(V3-1,Jf),loss(V0,V3),loss(Jf-1,V0+1)});grant=gateW*grant+grantW*opt;Vd d+grant>bump&&Y1,m)){W4=Xo>=origin?layers:0;if(Lf(s,Qp,m,d+Jn,Lq,W4)){++Uv Zq!Hg)Ym}}}Zq d+Jn+Zw*old<=0){rescue(0);Zf}Z4 U8=Xv x){Zd d+Jn<=Zw*x;}Xa Xn=Qp.Vj(s,m,old,U8)Zq Xn==Zn::X6||U8(Xn)Y7!Xu&&Xo>=pivot Yb z0=Z0[V3],z1=Z0[Jf]Xa pay=Qp.U6?0:Qp.Xb[V3]*Qp.Xd(z0,V3+V0+1-Jf)+Qp.Xb[Jf]*Qp.Xd(z1,V3);rescue(Zw*(pay-old));}Zf Vd!(Xu==2?fourPrec(Wz:Xu?Kz(Wz:Y1,m))Y7!Xu&&Zc(X9.s>>50&15)<liftR&&lift(s,m,Qp,Jn,Lq,X9)){Uv++Zq!Hg)Ym}Zf Vd!Xu)turn(s,Qp,m,Xn);Y5{Vp;Qp.update(s,m,Xn);}}Y5{if(d<0&&d+(Ht)<=0)Zf if(!Q5(Wz)Zf Vp;}Uv++Zq!Hg&&(d>0||soft||Z2!=Ui)&&H3<=B)Ym}closeWindows();Ym Wq=0;}Ze uint16_t J2 Yh Yh;Vg Vk=0;Yd buildNetEdges(Y7!He){Vk=0;Zd;}U1)memset(J2[i],0,sizeof(uint16_t)*N)Y0 r=0;r<He;++r){Zh X4*Qn=net.p[r];Yj+1<Hi)J2[Qn[k]][Qn[Wy]++;}Vk=He;}Li J3 Y2{if(a<0||b<0||a>=N||b>=N||!Vk)Zd 0.0;Zd Yz Ui,Za(J2[a][b])/Vk);}Yr Band{using U64=Zt;Yr Kh{U64 a,b;Kh operator&(Kh x)J8{a&x.a,b&x.b};}Kh operator|(Kh x)J8{a|x.a,b|x.b};}Yt mark(Zc k){(k<64?a:b)|=W8(k&63);}Yt del(Zc k){(k<64?a:b)&=~(W8(k&63))Wm Ws()J8 a?Xl(a):64+Xl(b)Wm pop(Y7 a Yb i=Xl(a);a&=a-1;Zd i Wm i=Xl(b)+64;b&=b-1;Zd i;}Yp has(Zc k)J8((k<64?a:b)>>(k&63))&1 Wm Yu()J8 __builtin_popcountll(a)+__builtin_popcountll(b);}operator Yp()J8 a||b;}};Ze Kh Y6(Zc i){Zd{i<64?(W8 i)-1:Hb,i<=64?0ULL:(W8(i-64))-1};}Ze Vz M=128,H=1<<16,W=1024,K=24;Yr Job{Zc at,to,early,late,Q6,Xz,Wo,Z1;ll o,p;Kh Vx,pref;};Yr Line{Kh rem,due;Zc tm,Xz;Zv hash;Za Xm;};Yr Ed{Za raw,f;Zv code;Zc src;J0 J4;};Yr Back{J0 father,J4;}Xa Yy=244,degree=15,Jo=112,cap=6;Za W5=1.;Za fee=0.188,noise=.044,alpha0=.24,disp=.12;Zc cutbin[W*(K+8)]Vl margin=.11,bins=126;Za noise0[4096]Vl wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Yh={}Xa tries=5,land=2;Za
breadth=1.04,capRange=.6,wide=1.4;Hl>select(Yv,X7 Yb n=Yz{N,126,Jo/2+Zs(Jo)}Lg Qa>=chance Yb Xx=Zs(N-n+1)Zq Zs(5)Lh)Xx=Zs(2)?0:N-n;Wb(brk,N,1);Zd{Xx,Xx+n}Wm Yu=Yz land,(n+10)/11)Vl K5=Uo,cash Yh,Kg Yh;Zc Kp Yh,center[2]Xa X0=N,Xf Qy i=1;i<N;i Hu a=Vv-1],b=Vv]Vl ev=sv(Qi*Yi-.002*rv(Qi;cash[i]=(ev-grip*(res[a]+bid[b]))/K5+mix*(Vk?J3(Qi:U9.strength(Qi);Kp[i-1]=i;}cash[0]=.5;Za g=1.e6;Zc Ws=Zs(N),Xt=Zs(N)Y0 r=0;r<tries;r Hu i=1+Zs(Hw),a=Vv-1]Xa num=Yz Jy[a],14)Zq!num Xs u=X5[a][Zs(num)]Xa j=Kk Zq!j||abs(j-i)<n/6||abs(j-i)>capRange*N Uw b=cash[i]+cash[j]+(res[a]+bid[u]-sv(a,u)*Yi+.002*rv(a,u))/K5;if(b<g)Ws=i,Xt=j,g=b;}center[0]=Ws;center[1]=Xt;Za fuzz=wobble*(.5+Qa)Vl w=wide*Yz N,Xi n,Zc(n*(1+Qa))))Y0 i=1;i<N;++i Yb d=N;Xg<Yu;j++)d=Yz d,abs(i-center[j]))Vl z=(d*Yu-.42*n)/w;Za near=z;Kg[i]=near+breadth*cash[i]-fuzz*shock[X8 Vo];brk[i-1]=0;}Jz(Kp,Kp+n-1,Kp+Hw,[&]Y2{Zd Kg[a]<Kg[b];});Yj<n-1;k Hu i=Kp[k];X0=Yz i,X0);Xf=Xi i,Xf);brk[i-1]=1;}X0=H0,X0-1);Xf=Yz N,Xf+1)Zq X0<n/6)X0=0;if(N-Xf<n/6)Xf=N;Zd{X0,Xf}Wm K6=0,tab[H]={},loc[H],own Yh,Q9[M],Uk;Zv U2[M]Vl Xm[M][M],share[M],Q4[M],Wh,K5;ll po[M],pp[M]Xa pi[M];Job J4[M];Ed pool[W*(K+8)];Line Xy[W],after[W];Back route[M][W];Band(){RNG gen(212733)Zj Z4&x:U2)x=gen.Ys();}Za w Y2 Zh{Zi e=Zl[a][b];Zd(e&Xk*Wh-(e Ji*Ko;}Yt prepare(Yv,X7,Zc l,Zc r,Yp rev){K5=Uo;Wh=Yi*Kf;Zc m=0;Wb(own,N,-1)Y0 i=l;i<r;Yb j=i+1;Y4 j<r&&!brk[j-1])++j;Job&z=J4[m++];z.at=i;z.to=j;i=j;}Uk=m;if(rev)reverse(J4,J4+m);po[0]=pp[0]=pi[0]=0;Ya<m;i++H2&z=J4[i]Xa a=z.at,b=z.to;Zc low=0,K4=N;Wl Qr=X2;own[u]=i;low=Xi low,J9-k+a);K4=Yz K4,Qe-k+a);}z.Wo=b-a;z.early=rev?r-K4-z.Wo:low-l;z.late=rev?r-low-z.Wo:K4-l;z.o=Un;z.p=Ut Zq rev)Qc(z.o,z.p);z.Q6=Z0[rev?b-1:a];z.Xz=Z0[rev?a:b-1];po[i+1]=po[i]+z.o;pp[i+1]=pp[i]+z.p;pi[i+1]=pi[i]+z.Wo;Q9[i]=i;}sort(Q9,Q9+m,Lt){Zd J4[i].late<J4[j].late;});Ya<m;i++)J4[Q9[i]].Z1=i;Zc Vu=l?Z0[l-1]:N,Ys=r<N?Z0[r]:N;J4[m].Xz=rev?Ys:Vu;J4[m].Q6=rev?Vu:Ys;Z4 arc=[&]Y2{Zd rev?w(b,a):w(Qi;}Y0 Ub<=m;a++Qr=J4[a].Xz,b=a==m?0:a+1,v=J4[b].Q6;Za z=arc(Ka;Q4[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(rev?bid[u]-res[v]:res[u]-bid[v]))+alpha0*(rev?bid[u]:res[u]));}Ya<=m;i++){Job&d=J4[i];d.pref={};d.Vx={}Zq i<m)V8=d.at;k<d.to;k Hu v=X2 Y0 a:(rev?Kv[v]:Vx[v])H1 own[a]>=0&&own[a]!=i)d.Vx.mark(own[a]);}Za Qb[K]Xa nn=0,ind[K]Xa k=i==m?0:i+1;Xg<=m;j++Qd Vj=arc(d.Xz,J4[j].Q6)-Q4[j]+share[j?j-1:m]-share[i];Xm[W1=Vj/K5;if(Vk&&j!=m&&j!=i&&j!=k Qd ns=rev?J3(J4[j].Q6,d.Xz):J3(d.Xz,J4[j].Q6)Zq ns>0.01)Vj+=0.12*K5*ns;Vd j==m||j==i||j==k Uw z=Vj-disp*K5*(.014*abs(pi[k]-pi[j])+.2*Yz 4,Xi{0,J4[j].early-pi[k],pi[k]-J4[j].late}))Lg nn==degree&&Qb[nn-1]>=z Xs t=Yz nn,degree-1);Y4 t&&Qb[t-1]<z)Qb[t]=Qb[t-1],ind[t]=ind[t-1],--t;Qb[t]=z;ind[t]=j;nn=Yz nn+1,degree);}Xg<nn;j++)d.pref.mark(ind[j]);}}Yt scan(Zk,X7,Zc l,Zc r,Yp rev,Za stop){prepare(s,X9,l,r,rev)Xa m=Uk;Line*x=Xy,*y=after;x[0]={Y6(m),Y6(m),0,m,0,0}Xa n=1,Zz=-1,ix=0;Za K4=1.e-12,low=-1.;Zc owner=0,id0=-1;Za ev=fee*K5*(.4+1.2*Qa),eta=noise*K5*1.7*Qa Vl inv=W5*Xw/K5;ev/=K5;eta/=K5;Ya<4096;i++)noise0[i]=eta*shock[X8 Vo];Yj<m&&n;k++Y7!(k&3)&&Zu>stop)Xc Zc num=0;K6++Xa counts[256]={}Vl floor=low-margin;Kh suffix={~Y6(k+1).a&Y6(m).a,~Y6(k+1).b&Y6(m).b}Y0 j=0;j<n;j++H2&t=x[j];Kh a=t.rem;Zc w=Q9[t.due.Ws()],expires=J4[w].late,at=t.tm;if(expires<at Xs v=t.Xz;Kh heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Xa gaps=heads.Yu();Kh Kq=(heads|J4[v].pref)&a;Zc base=heads.Ws(Lg base+1<m&&a.has(base+1)
)Kq.mark(base+1)Zq expires==at)Kq={},Kq.mark(w);Y4 Kq Yb i=Kq.pop();Z4&z=J4[i]Zq z.early>at||z.late<at||(i!=w&&expires<at+z.Wo)||(z.Vx&a)Xs g=gaps+Zc(i&&a.has(i-1))+Zc(a.has(i+1))-1;if(g>cap)Zf ll C=0;if(i!=base){Kh b=a&Y6(i);Y4 b Qr=b.Ws()Xa e;if(u<64){U64 Qk=(~b.a)&(Hb<<u)Zq Qk){e=Xl(Qk);b.a&=(Hb<<e)Ln{e=64;b.a=0;}}Y5{U64 Qk=(~b.b)&(Hb<<(u-64));e=64+Xl(Qk);b.b&=(Hb<<(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Za d=t.Xm+Xm[v][i]-C*inv;Kh tail=a;tail.del(i)Zq tail.a==suffix.a&&tail.b==suffix.b Qd Y9=d+Xm[i][Wy Zq Y9>K4)K4=Y9,Zz=k,owner=j,id0=i;}Zv h=t.hash^U2[i]Xa b=(h+U2[i]*13585u)Hv;Za fit=d-ev*g+noise0[X8&4095]Zq fit<floor&&n>Yy/2&&h!=0 Xs e;if(tab[b]==K6&&pool[loc[b]].code==h&&pool[loc[b]].J4==i){e=loc[b]Zq d<=pool[e].raw)Zf counts[cutbin[e]]--Ln tab[b]=K6,loc[b]=e=num++Xa bin=84+Zc(Uf(fit-low)*bins,-84.,171.));counts[bin]++;cutbin[e]=bin;pool[e]={d,fit,h,j,(J0)i};}}Zc cap=Yy,K7=255;Y4 K7>0&&cap>counts[K7])cap-=counts[K7--]Zq num>=Yy)low+=(K7-84)/bins;Y5 low=Xi-2.5,low-.2);n Qy Ub<num&&n<Yy;a Hu b=cutbin[a]Zq b<K7||(b==K7&&--cap<0)Xs j=n++;Z4&c=pool[a]Xa i=c.J4;Z4&z=J4[i];Z4&t=y[j];t=x[c.src];route[k][j]={(J0)c.src,(J0)i};t.Xm=c.raw;t.rem.del(i);t.due.del(z.Z1);t.tm+=z.Wo;t.Xz=i;t.hash=c.code;}Qc(x,y);Vd Zz>=0 Yb ids[M];ids[Zz]=id0;ix=owner;V8=Zz-1;k>=0;k--H2 z=route[k][ix];ids[k]=z.J4;ix=z.father;}Z4 p=Z0;Zc a=rev?r-pi[Zz+1]:l;Yj<=Zz;k++H2&z=J4[ids[rev?Zz-k:k]]Y0 j=z.at;j<z.to;j++)p[a++]=Z0[j];Vd!X3(p))Zd;if(Uu>B)W5=Yz 32.,W5*1.35);Y5{W5=Xi 1.,W5*.91)Zq scoreF(p)>s.F()+1.e-12)s.Wt p),Ym}}}Yt apply(Zk,X7,Za stop){Y4 Zu<stop H2[l,r]=select(s,X9)Xa a=r-l;scan(s,X9,l,l+a,Zs(2),stop);}}};Yd polish(Zk,Lj){Z7>firstSucc(N),lastPred(N);Yp K8=Ki Y4 K8&&Zu<Z1){K8=Zp Zb Ub<N&&Zu<Z1;a++)Zb Wo=1;Wo<=4;Wo++)Zb dir=0;dir<2;dir++)Zb d=1;d<N;d++){V7 m;Xu=0;if(dir==0){V3=a;Jf=a+Wo;V0=Jf+d-1 Ln{Jf=a;V0=a+Wo-1;V3=a-d;Vd V3<0||V0>=N||Jf>V0)Xc Wn Zq Uc,1)>We&&Q5(Wz){Vp;K8=Ki}Vd Zu>=Z1)Xc U1 Yb fs=N,lp=-1;Zb v:Kv[Vv]])fs=Yz fs,Vm)Y0 u:Vx[Vv]])lp=Xi lp,Kk);firstSucc[i]=fs;lastPred[i]=lp;}Zb Ub+2<N&&Zu<Z1;++a Yb x=Z0[a],cMax=Yz{Hw,hi[x],firstSucc[a]-1})Y0 c=a+2;c<=cMax;++c Yb y=Z0[c]Zq lo[y]>a||lastPred[c]>=a)Zf V7 m{};Xu=1;V3=a;Jf=-1;V0=c;deltaSwap(Wz Zq Uc,1)>We&&feasibleSwap(Wz){Vp;K8=Ki Xc}}}}Ym}Yd Qf(Zo&W6,Qs&Wf){Zo W7;W7.Wt Wf);Yp improves=W6.Y9>B?W7.Y9<W6.Y9:W7.Y9<=B&&W7.F()>W6.F()+We;if(improves&&X3(Wf)){W6=Lm(W7);Yx(W6);}}Yd mergeChains(Zk,X7,Zc X0,Zc Xf,Za K9){Yr Chain{Z7>jobs,required;Zg<ll>Wa{0};}Ul[2];Z7>color(N,-1),Qb(N,0)Xa X1=0;V9 run=1+Zs(6)Y0 k=X0;k<Xf;Yb stop=Yz Xf,k+1+Zs(run))Zj;k<stop;++k Hz=X2;Chain&c=Ul[X1];color[v]=X1;c W9.Kt;Qb[v]=Zc(c W9 Yk);c.Wa.Zm c.Wa.Hc+Jg);}X1^=1;Vd Ul[1]W9.Xq)Zd;Zb d=0;d<2;++d)Zb v:Ul[d]W9 Yb need Qy u:Vx[v]H1 color[u]==1-d)need=Xi need,Qb[u]);Ul[d].required.Zm need);}V9 n0=Ul[0]W9 Yk,n1=Ul[1]W9 Yk,stride=2*(n1+1);Vh Xj=-1e100;Zg<Za>dp((n0+1)*stride,Xj);Zg<Zv char>Qq(dp Yk,0);V9 Vu=Ug(X0-1),after=Ug(Xf);Vh gainWeight=Qj+s.G);Z4 arc=Xv u,W0 gainWeight*sv(Ka Us(Ka;};dp[0]=dp[1]=0;Ya<=n0;++i)Xg<=n1;++j Yb Up=i*stride+2*j,k=X0+i+j;if(dp[Up]==Xj&&dp[Up+1]==Xj Xs prev0=i?Ul[0]W9[i-1]:Vu,prev1=j?Ul[1]W9[j-1]:Vu;ll ctx=L0+Yn[X0]+Ul[0].Wa[i]+Ul[1].Wa[j]Y0 d=0;d<2;++d Yb h=d?j:i,other=d?i:j;Zh Chain&c=Ul[d]Zq h==Zc(c W9 Yk)||c.required[h]>other Xs v=c W9[h]Zq k<V1||k>Vs Uw f0=dp[Up]+arc(prev0,v),f1=dp[Up+1]+arc(prev1,v)Xa dest=d?Up+3:Up+stride;dp[Ll=Xi f0,f1)-K9*Za(ctx*Ua)/B;Qq[Ll=f1>f0;}}Zc i=n0,j=n1,off=i*stride+2
*j;Zc d=dp[off+1]+arc(Ul[1]W9.Hc,after)>dp[off]+arc(Ul[0]W9.Hc,after);Z7>p=Z0;V8=Xf-1;k>=X0;--k Yb Q7=Qq[i*stride+2*j+d];Hh=d?Ul[1]W9[--j]:Ul[0]W9[--i];d=Q7;}Qf(s,p);}Yd Ha(Zk,X7,Zc Yy,Zc maxRun,Za K9,Lj){Yr Unit{Zc begin,end,earliest,latest;ll Wa,Z2;};Zg<Unit>Uk;Z7>owner(N)V6 Yb b=Yz N,a+1+Zs(maxRun));Unit u{a,b,0,N,Un,Ut}Y0 h=a;h<b;++h Hz=Z0[h];owner[v]=Uk Yk;u.earliest=Xi u.earliest,V1-(h-a));u.latest=Yz u.latest,Vs-(h-a));}Uk.Zm u);a=b;}V9 n=Uk Yk;Yy=Yz Yy,n);V9 masks=1<<(Yy-1),Jo=2*Yy,Wr=masks*Jo;Vh Xj=-1e100;Z7>needed(n*Yy,0)Y0 Xy=0;Xy<n;++Xy)Zb t=0;t<Yy&&Xy+t<n;++t){Zh Unit&u=Uk[Xy+t]Y0 h=u.begin;h<u.end;++h)Zb p:Vx[Z0[h]]Yb idx=owner[p]Zq idx>=Xy&&idx!=Xy+t)needed[Xy*Yy+t]|=1<<(idx-Xy);}}Vh Wh=Qj+s.G);Zg<Za>link(n*(4*Yy+1))Y0 Ub<n;++a)Zb b=H0,a-2*Yy);b<Yz n,a+2*Yy+1);++b Yb x=Z0[Uk[a].end-1],y=Z0[Uk[b].begin];link[a*(4*Yy+1)+2*Yy+b-a]=Wh*sv(x,y)Us(x,y);}Zg<Za>dp(Wr,Xj),Ys(Wr);Zg<Zv J0>back((n+1)*Wr);Z7>Yu(masks),advance(1<<Yy)Y0 m=1;m<masks;++m)Yu[m]=Yu[m>>1]+(m&1)Y0 m=1;m<(1<<Yy);++m)advance[m]=(m&1)?1+advance[m>>1]:0;dp[Yy-1]Qy Ja=0;Ja<n;++Ja Y7(Ja&7)Lh&&Zu>=Z1)Zd;fill(Ys.Yl,Ys.Qg,Xj)Y0 m=0;m<masks;++m Yb Xy=Ja-Yu[m]Zq Xy<0||Xy>=n Xs Jb=m<<1;if(n-Xy<Yy&&(Jb>>(n-Xy))Xs Qm=Uk[Xy].begin;ll ctx=L0+Yn[Qm]Y0 Qk=Jb;Qk;Qk&=Qk-1){Zh Z4&u=Uk[Xy+Uq(Qk)];Qm+=u.end-u.begin;ctx+=u.Wa Wm Jp=((1<<Yz Yy,n-Xy))-1)&~Jb Zj;Jp;Jp&=Jp-1 Yb t=Uq(Jp),b=Xy+t Zq(needed[Xy*Yy+t]&~Jb)||Qm<Uk[b].earliest||Qm>Uk[b].latest Xs combined=Jb|(1<<t),Q8=advance[combined],dest=(combined>>(Q8+1))*Jo+Yy+t-Q8;Za Zz=Xj;Zc Q4 Qy z=0;z<Jo;++z Qd Kg=dp[m*Jo+z]Zq Kg==Xj Xs a=Xy+z-Yy;if(a>=0)Kg+=link[a*(4*Yy+1)+2*Yy+b-a]Zq Kg>Zz){Zz=Kg;Q4=m*Jo+z;}Vd Zz==Xj)Zf Zz-=K9*Za(ctx*Uk[b].Z2)/B;if(Zz>Ys[Ll){Ys[Ll=Zz;back[(Ja+1)*Wr+Ll=Q4;}}}dp.Qc(Ys)Wm z=max_element(dp.Yl,dp.Yl+Jo)-dp.Yl Zq dp[z]==Xj)Zd;Z7>p(N)Xa end=N;Zb Ja=n;Ja>0;--Ja Yb Xy=Ja-Yu[z/Jo],idx=Xy+z%Jo-Yy;Zh Z4&u=Uk[idx];end-=u.end-u.begin;copy(Lp+u.begin,Lp+u.end,p.Yl+end);z=back[Ja*Wr+z];}Qf(s,p);}Yd exactBudget(Zk Y7 N>18||H3<=B)Zd;V9 size=1<<N;Zg<ll>ctx(size,L0),Zz(size,B+1);Zg<Zv char>Qq(size);Z7>need(N,0);Wv)Zb p:Vx[v])need[v]|=1<<p;Zz[0]Qy Vq=0;Vq<size;++Vq Y7 Vq)ctx[Vq]=ctx[Vq&(Vq-1)]+O[Uq(Vq)]Zq Zz[Vq]>B Xs Qm=__builtin_popcount(Vq)Y0 X0=(size-1)^Vq;X0;X0&=X0-1 Hz=Uq(X0)Zq(need[v]&~Vq)||Qm<V1||Qm>Vs)Zf ll Y9=Zz[Vq]+ctx[Vq]*Ua+Jg*POUT[v]Xa dest=Vq|(1<<v)Zq Y9<Zz[Ll){Zz[Ll=Y9;Qq[Ll=v;}}Vd Zz.Hc<=B){Z7>p(N)Xa Vq=size-1;V8=Hw;k>=0;--k){Hh=Qq[Vq];Vq^=1<<Hh;}s.Wt p);Ym}}J6 smallSearch(Zk,Lj){Z7>Wf(N),need(N);Wv)Qz)need[v]|=1<<u;Zv visits=0;Yp stopped=Zp Z4 dfs=[&](Z4&&self,Zc k,Zc Vq,ll ctx,ll Y9,Za g,Za e)->Yt{if((++visits&4095)Lh&&Zu>=Z1)stopped=Ki if(stopped||Y9>B)Zd;if(k==N Qd f=logq(g)-Za(Y9)/B-0.002*e;if(f>U4){s.Wt Wf);Ym}Zd;}Wv H1!(Vq&(1<<v))&&Vs<k)Zd;Wv Y7(Vq&(1<<v))||(need[v]&~Vq)||V1>k Xs Xz=k?Wf[k-1]:-1;Wf[k]=v;self(self,k+1,Vq|(1<<v),ctx+Jg,Y9+Ua*ctx+POUT[v]*Jg,g+sv(Xz,v),e+rv(Xz,v));}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;}Yd exactWindowDP(Zk,Lj Y7 Zu>=Z1)Zd;Zg<Z7>>C(N+1);Zg<ll>forcedO(N+1,L0)Xa maxC=0;Yj<=Hi){Wv Y7 Vs<k)forcedO[k]+=Jg;Vi V1<k&&Vs>=k)C[k].Kt;}maxC=Xi maxC,Wk C[k]Yk)Zq maxC>20)Zd;}Zg<Z7>>bitOf(N+1,Z7>(N,-1));Yj<=Hi)Zb Hm<Wk C[k]Yk;++b)Hk[C[k][b]]=b;Z4 solveLinear=[&](Za Wh,Za Z2)->Z7>{Yr St{Zi Vq;X4 Xz;Za Kg;Zc Qq;};Zg<Zg<pair<X4,X4>>>J1(N+1);Zg<Zg<St>>lay(2);lay[0].Zm{0u,-1,0.0,-1});Vz HSIZE=1<<20,MAX_ST=24000;Zg<Zt>hkey(HSIZE,Hb);Z7>hval(HSIZE,-1),touched;touched.reserve(16384);Yj<Hi Y7(k&7)Lh
&&Zu>=Z1)Zd{}Xa mustBitMask=0,Jq=-1;Z7>elig;Wv)if(V1<=k&&Vs>=k){elig.Kt Zq Vs==k Y7 Hk[v]>=0)mustBitMask|=1<<Hk[v];Y5 Jq=v;}}Zc szK=Wk C[k]Yk,nextBit[22]Y0 Hm<szK;++b)nextBit[b]=bitOf[Wy[C[k][b]];Yr EI{Zc v,ob,nb;Zi preq;};Zg<EI>einf;Zb v:elig){Yp blk=Zp Zi preq Qy u:Vx[v]Y7 Qe<k Xs bu=Hk[u]Zq bu>=0)preq|=1u<<bu;Y5{blk=Ki Xc}Vd!blk)einf.Zm{v,Hk[v],bitOf[Wy[v],preq});}Z4&curL=lay[k&1];Z4&Jr=lay[!(k&1)];Jr.clear()Y0 Qm:touched){hkey[Qm]=Hb;hval[Qm]=-1;}touched.clear()Y0 si=0;si<Wk curL Yk;++si){Zh St&st=curL[si];Zi missM=Ks mustBitMask&~st.Vq;Zc nMiss=__builtin_popcount(missM)+(Jq>=0?1:0)Zq nMiss>1)Zf ll ctx=forcedO[k];Zi mm=st.Vq,proj=0;Y4 mm Yb b=Uq(mm);mm&=mm-1;ctx+=O[C[k][b]]Xa nb=nextBit[b]Zq nb>=0)proj|=1u<<nb;}for(Zh Z4&ei:einf Hz=ei.v;if(ei.ob>=0&&((st.Vq>>ei.ob)&1u))Zf if(nMiss==1 Y7 Jq>=0 Y7 v!=Jq)Zf}Vi ei.ob<0||!((missM>>ei.ob)&1u))Zf Vd(ei.preq&~st.Vq)!=0)Zf Zi nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Vl lk=st.Xz>=0?(Wh*sv(st.Xz,v)Us(st.Xz,v)):0.0;Za nv=st.Kg+lk-Z2*Za(ctx*Ua+Jg*POUT[v])*Xw;Zt U2=((Zt)nm<<10)|(Zt)(v+1)Xa h=Jd U2*0x9e3779b97f4a7c15ULL)>>(64-20));Y4 hkey[h]!=Hb&&hkey[h]!=U2)h=(h+1)&(HSIZE-1)Zq hkey[h]==Hb){hkey[h]=U2;hval[h]=Wk Jr Yk;touched.Zm h);Jr.Zm{nm,(X4)v,nv,si})Ln{Zc ix=hval[h]Zq nv>Jr[ix].Kg){Jr[ix].Kg=nv;Jr[ix].Qq=si;}}}Vd Jr.Xq)Zd{}Zq Jr Yk>MAX_ST){Jz(Jr.Yl,Jr.Yl+MAX_ST,Jr.Qg,[](Zh St&a,Zh St&b){Zd a.Kg>b.Kg;});Jr.U3(MAX_ST);}J1[Wy.reserve(Jr Yk)Zj Z4&v:Jr)J1[Wy.emplace_back(v.Xz,v.Qq);}Z4&fin=lay[N&1]Zq fin.Xq)Zd{}Xa bi Qy i=1;i<Wk fin Yk;++i)if(fin[i].Kg>fin[bi].Kg)bi=i;Z7>ord(N)Xa ci=bi;V8=N;k>=1;--k){ord[k-1]=J1[k][ci].Ws;ci=J1[k][ci].Xt;}Zd ord;}Vl Z2=Ui;Zb it=0;it<5&&Zu<Z1;++it Qd Wh=Qj+(U0?s.G:K1.G));Z4 p=solveLinear(Wh,Z2)Zq p.Xq)Xc ll c=Uu Vl prevBest=U4;Qf(s,p)Zq c>B)Z2=Yz 1e6,Z2*2.5+0.5);Vi Z2>Ui)Z2=Xi Ui,0.5*(Ui+Z2));Vi it>=1&&fabs(U4-prevBest)<We)Xc}}Zc main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Vh TL=atof(envs("ROUTE_TL","4.75"));RNG X9(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);readAll();N=Wk Xr;L0=Xr;B=Xr;Qv.U3(N);O.U3(N);Lw.U3(N);POUT.U3(N);Qsum=0;Vn){Qv[i]=readReal();O[i]=Xr;Lw[i]=Xr;POUT[i]=Xr;Qsum+=Qv[i];anchorCost+=Lw[i]*L0+O[i]*POUT[i];}SR.assign(Zx)N*N,0)Kc<Zx)N*N;i++)SR[i]=Yz readMilli(),100000u)Kc<Zx)N*N;i++)SR[i]|=Yz readMilli(),1000u)<<17;Zc M=Wk Xr;Kv.Ww,{});Vx.Ww,{})Y0 e=0;e<M;e++Qr=Wk Xr-1,v=Wk Xr-1;Kv[u].Kt;Vx[v].Zm u);}lo.U3(N);hi.U3(N);Vn){lo[i]=Wk Xr-1;hi[i]=Wk Xr-1;}U=Qsum+100.0*(Hw);Xw=Ui/(Za)B;propagateWindows();Vn)data0[i]={Zc(O Ls,Lz}Vl maxRowS Qy Ub<N;a++Qd m Qy Hm<N;b++)m=Xi m,sv(Qi);maxRowS+=m;}QG_EST=Xi Ui,Qsum+0.7*maxRowS);toll=.15;slotPrices();K0(Ui/QG_EST);Ux;Zg<pair<string,Z7>>>Q2;Z7>edf=Kr[](Zc,W0 Vt(v);}Lg edf.Xq||!X3(edf)){Vw none(N,0);edf.clear();edfFrom(none,0,&edf);}Q2.Zm{"edf",edf}Lg N>1)Q2.Zm{"sidney",Q1(sidneyOrder(Yz TL*0.14,Zu+0.55)))}Lg N>1)Q2.Zm{"nn",Kr[](Zc Xz,W0 Xz<0?1e-9*Vt(v):wEdge(Xz,v);})})Vl Qo=0;if(N>1&&N<=600)Q2.Zm{"cc",Q1(cycleCoverPath(Qo))}Lg N>10)jointSeeds(Q2,X9,TL*0.13);Zo Jh;Yp have=Zp Za bestSeedF=-Z8;ll Wc=numeric_limits<ll>::Xi)Zj Z4&[name,p]:Q2 Y7!X3(p))Zf ll c=Uu Vl f=scoreF(p);Yp better=!have||(c<=B&&(Wc>B||f>bestSeedF))||(c>B&&Wc>B&&c<Wc)Zq better){Jh.Wt p);have=Ki bestSeedF=f;Wc=c;}Vd!have Y7!X3(edf))Zd 1;Jh.Wt edf);}Yx(Jh);Yp exact=N<=10&&smallSearch(Jh,TL*0.8)Zq N>=2&&!exact){exactBudget(Jh);exactWindowDP(Jh,Yz TL*0.25,Zu+0.45)Lg Jh.Y9>B){Ha(Jh,X9,7,1,
1e10,TL*0.2)Y0 Jk=0;Jk<8&&Jh.Y9>B&&Zu<TL*0.18;++Jk)mergeChains(Jh,X9,0,N,1e6)Y0 restart=0;Jh.Y9>B&&Zu<TL*0.96;++restart){Zo attempt=Jh;if(restart%3==1){Zh Z4&p=Q2[Zs(Q2 Yk)].Xt;if(X3(p))attempt.Wt p);}budgetPhase(attempt,X9,Yz TL*0.96,Zu+TL*0.065)Lg attempt.Y9<Jh.Y9)Jh=Lm(attempt)Zq Jh.Y9>B)Ha(Jh,X9,7,1+Zs(5),1e10,TL*0.96);}}Yx(Jh);{Zc mobility=0;U1)mobility+=hi[i]-lo[i]Vl cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;anneal(Jh,X9,TL*(N<50?.962:cutoff),.7);Jh=U0?Jh:K1;if(N>=50&&!U0 Qd tm=Zu Zq He)net.solve(Jh,Yz TL*.945,tm+TL*0.05));buildNetEdges()Vl preBF=U4;Ze Band w;w.apply(Jh,X9,TL*.98)Zq He&&U4>preBF+We&&Zu<TL*.990){Jh=K1;net.solve(Jh,Yz TL*.992,Zu+TL*0.015),H0,He-960));}}}Zo s=U0?Jh:K1;polish(s,TL*0.994)Zq!U0&&Zu<TL){s=K1;polish(s,TL);}}Qs&out=U0?Jh.p:K1.p;string buf;Qw){buf+=to_string(out[mirrored?Hw-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;}
