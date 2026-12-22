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
#define Zs elapsed()
#define Zt rng.range
#define Zu uint64_t
#define Zv unsigned
#define Zw pressure
#define Zx (size_t
#define Zy size_t
#define Zz best
#define Z0 auto
#define Z1 deadline
#define Z2 price
#define Z3 s.p
#define Z4 range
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
#define Yh s.invQG
#define Yi [505]
#define Yj Zb k=0;k
#define Yk .size()
#define Yl begin()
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
#define Xc distance
#define Xd Zb j=0;j
#define Xe IN[IP]>='0'&&IN[IP]<='9')
#define Xf right
#define Xg Yb a=m.a,b=m.b,c
#define Xh break;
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
#define X2 Z3[k]
#define X3 validOrder
#define X4 int16_t
#define X5 preferred
#define X6 forbidden
#define X7 RNG&rng
#define X8 rng.Yr()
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
#define Vm &65535
#define Vn applyMove(s,m)
#define Vo mask
#define Vp >>17)
#define Vq hi[v]
#define Vr smithRatio
#define Vs before
#define Vt copy_n(Z3.data()
#define Vu Ya<N;i++
#define Vv Z5[v]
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
#define V7 Zb k
#define V8 Zh Zc
#define V9 PIN[v]
#define Ua a=0;a
#define Ub deltaF(s,m
#define Uc (IN[IP++]-'0')
#define Ud frac
#define Ue clamp(
#define Uf s.at
#define Ug dGi;s.Ei+=m.dEi;s.syncGE(
#define Uh 1.0
#define Ui coalBwd
#define Uj units
#define Uk chain
#define Ul Za Z2,Za Zw
#define Um Yn[b]-Yn[a]
#define Un .001+38*Yz.01,Yh)
#define Uo __builtin_ctz
#define Up Z3[i
#define Uq prepareIncoming()
#define Ur -0.002*rv
#define Us Yw[b]-Yw[a]
#define Ut fullCost(p)
#define Uu len
#define Uv accepted
#define Uw )Zf Za
#define Ux makeCandidates()
#define Uy r.Z4
#define Uz IN[IP]==
#define U0 BEST.p.Xq
#define U1 v:succ[u]
#define U2 Ya<N;++i
#define U3 resize
#define U4 invT
#define U5 freeAll
#define U6 multiplier
#define U7 reject
#define U8 memory0
#define U9 tokens
#define Wa offset
#define Wb fill_n
#define Wc bestSeedCost
#define Wd u][v]
#define We pos
#define Wf order
#define Wg key
#define Wh carry
#define Wi slope
#define Wj feasibleSamples
#define Wk Z6 Yt
#define Wl (Zc)
#define Wm V7=a;k<b;k++
#define Wn ;}Zc
#define Wo deltaBlock(s,m)
#define Wp 1e-12
#define Wq depth
#define Wr BADN
#define Ws cells
#define Wt first
#define Wu init(
#define Wv >>32)
#define Ww Z9++v
#define Wx assign(N
#define Wy Zn::Xc
#define Wz net.n
#define W0 k+1]
#define W1 s,m)
#define W2 Zc v){Zd
#define W3 i][j]
#define W4 Y9+=m.dC;s.Gi+=m.Ug)
#define W5 rebuild
#define W6 prevDepth
#define W7 costPrice
#define W8 incumbent
#define W9 candidate
#define Qa 1ULL<<
#define Qb .jobs
#define Qc X9.uni()
#define Qd ;Yj<N;k++
#define Qe rank
#define Qf swap
#define Qg ){Za
#define Qh hi[u]
#define Qi considerRoute
#define Qj end()
#define Qk Y3.Yu
#define Ql a,b)
#define Qm Uh/Xi Uh,Qsum
#define Qn memcpy
#define Qo row
#define Qp coverBound
#define Qq BEST_F
#define Qr win
#define Qs parent
#define Qt Zh Z7>
#define Qu ;memmove(p
#define Qw v=Y3.Yr[u]
#define Qx =0;Zb
#define Qy Zb u:V5[v]
#define Qz cutoff=Xi 0.,ans.Wg-noise)-center
#define Q0 bits
#define Q1 repairToward
#define Q2 seeds
#define Q3 alpha
#define Q4 prior
#define Q5 feasibleMove
#define Q6 from
#define Q7 prev
#define Q8 shift
#define Q9 job
#define Ja dueOrder
#define Jb layer
#define Jc selected
#define Jd Yb u
#define Je m.dGi
#define Jf Zc((
#define Jg m.dEi
#define Jh m.b
#define Ji O[v]
#define Jj cur
#define Jk >>19)
#define Jl alternatives(s);Ux;initQ(Zr);Uq
#define Jm pass
#define Jn gap
#define Jo edgeScale
#define Jp coin
#define Jq span
#define Jr available
#define Js mustFresh
#define Jt nxtL
#define Ju s,X9,m
#define Jv refreshValues(s);refreshBad(s)
#define Jw v=0;Y4 Xe v=v*10
#define Jx x=Z3[p1],y=Z3[p2
#define Jy Yg Xg=m.j,d=Vz+1
#define Jz PREFN
#define J0 nth_element
#define J1 short
#define J2 netEdgeFreq
#define J3 netStrength
#define J4 Ze Z7
#define J5 Ze Yt
#define J6 Zh Yg
#define J7 Zh{Zd
#define J8 lo[u]
#define J9 u,v)
#define Ka b=0;b
#define Kb r.Yr()
#define Kc Zj Zy i=0;i
#define Kd ;Zh Zi M=0x1FFFFu;Je=Jf n1&M)
#define Ke 56&15)<activeP&&na)u=active[(
#define Kf .001
#define Kg val
#define Kh Mask
#define Ki m.dC
#define Kj ){Z0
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
#define Kw rev
#define Kx flow
#define Ky remCount
#define Kz lambda
#define K0 precedenceSwap
#define K1 edgePrices
#define K2 BEST
#define K3 credit
#define K4 gain
#define K5 trace
#define K6 stop
#define K7 high
#define K8 unit
#define K9 generation
#define Ha minbin
#define Hb improved
#define Hc costWeight
#define Hd frontierSearch
#define He true;
#define Hf ++Yb
#define Hg ~0ULL
#define Hh back()
#define Hi template<class
#define Hj Xp&&Zr
#define Hk Qr.Va
#define Hl p[k]
#define Hm N;++k
#define Hn crossed[u]
#define Ho bitOf[k]
#define Hp pair<Zc,Zc
#define Hq temp+(b-a)
#define Hr Yb p1=V2,p2=Vz
#define Hs V6 m Zp!propose(Ju)Uw d=Ub
#define Ht Za)Gi*0.001;E=(Za)Ei*0.001
#define Hu ;Jg=Jf n1 Vp+(n2 Vp+(n3 Vp
#define Hv Jg+=Jf t Vp+(z Vp)-Jf l Vp
#define Hw Wh>=0?Wh:coins[X8&4095]/U4
#define Hx >>16
#define Hy N-1
#define Hz (branch?Xt:Zz)
#define H0 seen
#define H1 Yb v
#define H2 Xi 0
#define H3 s.Y9
#define H4 ]Zp v<0)Yc
#define H5 Yv,RNG&r,V6&m
#define H6 ;Zi e=Zl[x][y]
#define H7 J6 Xg=Vz,lenA=b-a,lenB=c
#define H8 Hf w=H2,Xi LOK[j]-sh,HIK
#define H9 ANC_W
#define La indeg
#define Lb place
#define Lc fresh
#define Ld merit
#define Le extension
#define Lf chainStep
#define Lg )Zp
#define Lh ==0
#define Li Z6 Za
#define Lj Za Z1
#define Lk Yc Zc
#define Ll dest]
#define Lm )if(
#define Ln std::move
#define Lo ;}Y5
#define Lp refresh(s
Yq RNG{Zu s;explicit RNG(Zu x):s(x?x:88172645463325252ULL){}Zu Yr(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Za uni(){Zd(Yr()>>11)*(Uh/9007199254740992.0)Wn Z4(Zc n){Zd Wl(((Yr()Wv*(Zu)Ks n)Wv;}};Ze Zh char*envs(Zh char*k,Zh char*d){Zh char*v=getenv(k);Zd v?v:d;}Ze Vw IN;Ze Zy IP=0;Yd readAll(){IN.U3(1<<22);Zy Uu=0 Zj;;Y7 Uu==IN Yk)IN.U3(IN Yk*2);Zy r=fread(IN.data()+Uu,1,IN Yk-Uu,stdin)Zp r==0)Xh Uu+=r;}IN.U3(Uu);IN.Zm 0);}Yd skipWs(){Y4 IN[IP]&&(Uz' '||Uz'\n'||Uz'\r'||Uz'\t'||Uz'\v'||Uz'\f'))IP++;}Ze ll Xr{skipWs();ll Jw+Uc;Zd v;}Ze Zi readMilli(){skipWs();Zi Jw+Ks Uc;v*=1000;if(Uz'.'){IP++;Zi Ve=100;Y4 Xe{v+=Ve*Ks Uc;Ve/=10;}}Zd v;}Vf readReal(){skipWs()Vl Jw+Uc Zp Uz'.'){IP++Vl f=0.1;Y4 Xe{v+=Uc*f;f*=0.1;}}Zd v;}Vg N;Ze ll L0,B;Ze Zg<Za>Qv;Ze Zg<ll>O,PIN,POUT;Ze Zg<Zi>SR;Ze Zg<Z7>>Kv,V5;J4>lo,hi;Vf Qsum,U;Z6 Zi sr Km?0u:SR[Zx)a*N+b];}Li sv Km?0.0:(Za)(SR[Zx)a*N+b]&0x1FFFFu)*0.001;}Li rv Km?0.0:(Za)(SR[Zx)a*N+b]Vp*0.001;}Li logq(Za G){Zd U==0?0.0:log(Xi Qsum+G,Wp));}Vf Xw=Uh;Li dlogqFast(Za G,Za invQG,Za dG Y7 U==0)Zd 0.0;if(invQG>Uh||Qsum+G+dG<Uh)Zd logq(G+dG)-logq(G)Vl x=dG*invQG;if(x>=0.05||x<=-0.05)Zd logq(G+dG)-logq(G);Zd x*(Uh-x*(0.5-x*(Uh/3.0-x*0.25)));}Li fastAccept(Za z Qg zc=z>-20.0?z:-20.0;zc=zc<0.0?zc:0.0;int32_t Q0=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Qn(&r,&Q0,sizeof r)Vl v=z>-20.0?(Za)r:0.0;Zd z>=0.0?Uh:v;}J5 mirrored;Ze ll anchorCost;Ze ll fullCost(Qt&p){ll ctx=0,c=anchorCost;Zb a:p){c+=PIN[a]*ctx;ctx+=O[a];}Zd c;}Yd fullGEi(Qt&p,ll&Gi,ll&Ei){Gi=Ei=0;Yj+1<N;k++){Zi v=SR[Zx)Hl*N+p[W0];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Yd fullGE(Qt&p,Za&G,Za&E){ll Gi,Ei;fullGEi(p,Gi,Ei);G=(Ht;}Vf scoreF(Qt&p Qg G,E;fullGE(p,G,E);Zd logq(G)-(Za)Ut/(Za)B-0.002*E;}J5 X3(Qt&p Y7(Zc)p Yk!=N)Yc Z7>We(N,-1)Qd Y7 Hl<0||Hl>=N||We[Hl]!=-1)Yc We[Hl]=k;}Ye{if(We[u]<J8||We[u]>Qh)Yc Zb U1)if(We[u]>=We[v])Yc}Yp}Yq Data{Zc o,p;X4 e,l;};Ze Data data0 Yi;J4>topo;Vg H9=0;Ze Zg<Zu>ANC_BS,DESC_BS;Wk isAnc Y2{Zd(ANC_BS[Zx)a*H9+(b>>6)]>>(b&63))&1ULL;}Wk hasInter Y2{Zh Zu*da=&DESC_BS[Zx)a*H9],*ab=&ANC_BS[Zx)b*H9]Y0 w=0;w<H9;++w)if(da[w]&ab[w])Yp Yc}Wk canBeAdj Y2{Zd a!=b&&!isAnc(Ql&&Xi lo[a]+1,lo[b])<=Yz hi[a]+1,hi[b])&&!hasInter(Ql;}Yd propagateWindows(){Z7>La(N,0);Ye Zb U1)La[v]++;topo.clear();Z7>st;Ye if(!La[u])st.Zm u);Y4!st.Xq Jd=st.Hh;st.pop_back();topo.Zm u)Y0 U1 Lm--La[v]Lh)st.Kt Wn W=(N+63)/64;H9=W;Zg<Zu>desc(Zx)N*W,0),anc(Zx)N*W,0)Y0 i=Hy;i>=0;i--Jd=topo[i]Y0 U1){desc[Zx)u*W+v/64]|=Qa(v%64)Y0 w=0;w<W;w++)desc[Zx)u*W+w]|=desc[Zx)v*W+w];}}Vu H1=topo[i]Y0 u:V5[v]){anc[Zx)v*W+u/64]|=Qa(u%64)Y0 w=0;w<W;w++)anc[Zx)v*W+w]|=anc[Zx)u*W+w];}}ANC_BS=anc;DESC_BS=desc;Z0 members=[&](Zh Zg<Zu>&bs,Zc u){Z7>out;Zb w=0;w<W;w++){Zu x=bs[Zx)u*W+w];Y4 x Yb b=Xl(x);out.Zm w*64+b);x&=x-1;}}Zd out;}Y0 round=0;round<4;round++){Yt Kn=Zq Zb i=Hy;i>=0;i--Jd=topo[i];Z7>d=members(desc,u)Zp d.Xq)Zf Z7>hs;Zb v:d)hs.Zm Vq);sort(hs.Yl,hs.Qj)Xa Zz=Qh Zj Zy k=0;k<hs Yk;k++)Zz=Yz Zz,hs[k]-Wl(k+1)Lg Zz<Qh){Qh=Zz;Kn=He}}Vu H1=topo[i];Z7>a=members(anc,v)Zp a.Xq)Zf Z7>ls;Zb u:a)ls.Zm J8);sort(ls.rbegin(),ls.rend())Xa Zz=V0 Zj Zy k=0;k<ls Yk;k++)Zz=Xi Zz,ls[k]+Wl(k+1)Lg Zz>V0){V0=Zz;Kn=He}Vd!Kn)Xh}}J5 edfFrom(Zh Vw&placed,Zc Xx,Z7>*out=nullptr){Z7>La(N,0);Ye if(!placed[u])Zb U1)La[v]++;Zg<Z7>>bucket(N+1);priority_queue<Hp>,Zg<Hp>>,greater<Hp>>>ready;Z0 release=Xv v,Zc k Y7 V0<=k)ready.push({Vq,v});Y5 bucket[V0].Kt;};Ye if(!placed[u]&&La[u]Lh)release(u,Xx)Y0 k=Xx;k<N;k++){Zb v:bucket[k])ready
.push({Vq,v});bucket[k].clear(Lg ready.Xq)Yc Z0[h,v]=ready.top();ready.pop(Lg h<k)Yc if(out)out->Kt Y0 w:Kv[v]Lm--La[w]Lh)release(w,k+1);}Yp}Hi Priority,class OnPick>J4>listSchedule(Priority priority,OnPick onPick){Z7>incoming(N),due(N),Wf;Vw placed(N);Ww){incoming[v]=V5[v]Yk;++due[Vq];}Yj<Hm Yb Yu=0,cut=k Zj;cut<N;++cut){Yu+=due[cut]Zp Yu>=cut-k+1)Xh}Zc Zz=-1,Xz=k?Wf.Hh:-1;Za Xm=-Z8;Ww Y7 placed[v]||incoming[v]||V0>k||Vq>cut||Vq<k Uw x=priority(Xz,v)Zp x>Xm){Zz=v;Xm=x;}Vd Zz<0)Zd{};Wf.Zm Zz);placed[Zz]=1;--due[hi[Zz]]Y0 v:Kv[Zz])--incoming[v];onPick(Zz);}Zd Wf;}J4>Kr Zh function<Za(Zc,Zc)>&priority){Zd listSchedule(priority,[]Wl{});}J4>Q1(Qt&desired){Z7>Qe(N)Qd)Qe[desired[k]]=k;Zd Kr Xv,W2-(Za)Qe[v];});}Vf QG_EST=Uh;Li wEdge Y2{Zd sv(Ql-0.002*QG_EST*rv(Ql;}Vf Vr(W2 Ji==0?1e18:(Za)V9/(Za)Ji;}Yq Dinic{Yq E{Zc to;Za cap;Zc Kw;};Zg<Zg<E>>g;Z7>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Ys add(Zc a,Zc b,Za c){g[a].Zm{b,c,Wl g[b]Yk});g[b].Zm{a,0,Wl g[a]Yk-1});}Yt bfs(Zc s,Zc t){fill(lvl.Yl,lvl.Qj,-1);lvl[s]=0;Z7>q{s}Kc<q Yk;i++)for(Z0&e:g[q[i]]Lm e.cap>Wp&&lvl[e.to]<0){lvl[e.to]=lvl[q[i]]+1;q.Zm e.to);}Zd lvl[t]>=0;}Za dfs(Zc v,Zc t,Za f Y7 v==t)Zd f;Zb&i=it[v];i<Wl g[v]Yk;i++){E&e=g[v][i]Zp e.cap>Wp&&lvl[e.to]==lvl[v]+1 Qg d=dfs(e.to,t,Yz f,e.cap)Lg d>Wp){e.cap-=d;g[e.to][e.Kw].cap+=d;Zd d;}}}Zd 0;}Za Kx(Zc s,Zc t Qg f=0;Y4 bfs(s,t)){fill(it.Yl,it.Qj,0);Y4 Za d=dfs(s,t,1e300))f+=d;}Zd f;}Vw sourceSide(Zc s){Vw H0(g Yk,0);Z7>q{s};H0[s]=1 Kc<q Yk;i++)for(Z0&e:g[q[i]]Lm e.cap>Wp&&!H0[e.to]){H0[e.to]=1;q.Zm e.to);}Zd H0;}};J4>smithWithin(Zh Vw&inSet){Z7>X0(N,0);V3(inSet[v])Qy)if(inSet[u])X0[v]++;priority_queue<pair<Za,Zc>>pq;V3(inSet[v]&&!X0[v])pq.push({Vr(v),-v});Z7>out;Y4!pq.Xq H1=-pq.top().Xt;pq.pop();out.Kt Y0 w:Kv[v]Lm inSet[w]&&--X0[w]Lh)pq.push({Vr(w),-w});}Zd out;}J4>sidneyOrder(Lj){Vw rem(N,1)Xa Ky=N;Z7>out;Y4 Ky>0&&Zs<Z1){Z7>avail;V3(rem[v]){Yt ok=He Qy)if(rem[u]){ok=Zq Xh}if(ok)avail.Kt Wn zero=-1;Zb v:avail)if(Ji==0){zero=v;Xh}if(zero>=0){out.Zm zero);rem[zero]=0;Ky--;Zf}Zc bestV=avail[0]Y0 v:avail)if(Vr(v)>Vr(bestV))bestV=v;Vw A(N,0);A[bestV]=1;Za Kz=Vr(bestV),Ve=1;V3(rem[v])Ve+=V9+Kz*Ji Y0 iter=0;iter<40;iter Hf s=N,t=N+1;Dinic d(N+2)Vl We=0;V3(rem[v]Qg w=V9-Kz*Ji Zp w>0){d.add(s,v,w);We+=w;}Vi w<0)d.add(v,t,-w)Y0 u:V5[v]Lm rem[u])d.add(v,u,1e300);}Za f=d.Kx(s,t)Zp We-f<=1e-9*Ve)Xh Vw X1=d.sourceSide(s),C(N,0)Vl sp=0,so=0;Zc cnt=0;V3(rem[v]&&X1[v]){C[v]=1;sp+=V9;so+=Ji;cnt++;Vd!cnt||so<=0)Xh Za nl=sp/so;if(nl<=Kz*(1+Wp))Xh Kz=nl;A=C;}Z7>part=smithWithin(A)Y0 v:part){out.Kt;rem[v]=0;Ky--;}Vd Ky>0)Zb v:smithWithin(rem))out.Kt;Zd out;}Yd jointSeeds(Zg<pair<string,Z7>>>&Q2,X7,Lj){Zg<ll>extra(N*N),initial(N);Yo++u)Ww){ll inversion=Xi 0LL,Ji*PIN[u]-O[u]*V9);extra[u*N+v]=inversion;initial[v]+=inversion;}Vh prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zj Za Z2:prices Y7 Zs>Z1)Xh Z0 loss=initial;Z0 Xm=Xv Xz,W2 wEdge(Xz,v)/QG_EST-Z2*Za(loss[v])/B+0.04*Qc/N;};Z0 picked=Xv u){Ww)loss[v]-=extra[u*N+v];};Z0 Wf=listSchedule(Xm,picked)Zp X3(Wf))Q2.Zm{"joint",Ln(Wf)});}}J4>assignment(Zh Zg<Za>&w,Zc n,Za sign){Vh INF=Z8;Zg<Za>u(n+1,0),v(n+1,0),minv(n+1);Z7>p(n+1,0),way(n+1,0);Vw used(n+1)Y0 i=1;i<=n;i++){p[0]=i;Zc j0=0;fill(minv.Yl,minv.Qj,INF);fill(used.Yl,used.Qj,0);do{used[j0]=1;Zc i0=p[j0],j1=0;Za Vj=INF;Vh*Qo=&w[Zx)(i0-1)*n]Y0 j=1;j<=n;j++Lm!used[j]Qg Jj=sign*Qo[j-1]-u[i0]-v[j]Zp Jj<minv[j]){minv[j]=Jj;way[j]=j0;Vd minv[j]<Vj){Vj=minv[j];
j1=j;}}Xd<=n;j++Lm used[j]){u[p[j]]+=Vj;v[j]-=Vj Lo minv[j]-=Vj;j0=j1;}Y4 p[j0]!=0);do{Zc j1=way[j0];p[j0]=p[j1];j0=j1;}Y4 j0);}Zd p;}J4>cycleCoverPath(Za&Qp Yb n=N+1;Vh FORBID=-1e7;Zg<Za>w(Zx)n*n,FORBID)V4 a++)Zb Ka<N;b++Y7!canBeAdj(Ql)Zf w[Zx)a*n+b]=wEdge(Ql;}Z9 v++Y7 V0==0)w[Zx)N*n+v]=0;if(Vq==Hy)w[Zx)v*n+N]=0;}Z0 p=assignment(w,n,-1);Z7>nxt(n)Y0 j=1;j<=n;j++)nxt[p[j]-1]=j-1;Qp Qx Ua<n;a++)Qp+=w[Zx)a*n+nxt[a]];Z7>cyc(n,-1);Z0 label=[&](){fill(cyc.Yl,cyc.Qj,-1)Xa c Qx s=0;s<n;s++Lm cyc[s]<0 Yb x=s;Y4 cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;}Zd c;}Xa ncyc=label();Y4 ncyc>1 Qg Zz=-Z8;Zc ba=-1,bb=-1;Zb Ua<n;a++Qg wa=w[Zx)a*n+nxt[a]]Y0 b=a+1;b<n;b++Lm cyc[a]!=cyc[b]Qg g=w[Zx)a*n+nxt[b]]+w[Zx)b*n+nxt[a]]-wa-w[Zx)b*n+nxt[b]]Zp g>Zz){Zz=g;ba=a;bb=b;}}}Qf(nxt[ba],nxt[bb]);ncyc=label();}Z7>path;Zb x=nxt[N];x!=N;x=nxt[x])path.Zm x);Zd path;}Yq Zo{Z7>p,We;Zg<ll>PO,PP;ll Y9=0,Gi=0,Ei=0;Za G=0,E=0,invQG=Uh;Ys syncGE(){G=(Ht;invQG=(Qsum+G>=Uh)?(Uh/(Qsum+G)):2.0;}Ys Wu Qt&perm){p=perm;We.Wx,0);PO.Wx+1,0);PP.Wx+1,0);W5(0,Hy);Y9=Ut;fullGEi(p,Gi,Ei);syncGE();}Ys W5(Zc a,Zc c){V7=a;k<=c;k++){We[Hl]=k;PO[W0=PO[k]+O[Hl];PP[W0=PP[k]+PIN[Hl];}}Za F()J7 logq(G)-(Za)Y9*Xw-0.002*E Wn at(Zc k)J7(k<0||k>=N)?-1:Hl;}};Yq V6{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z6 Ys deltaBlock(Yv,V6&m Xg=Vz;Zc pa=Uf(a-1),x1=Z3[a],xb=Z3[b-1],y1=Z3[b],yc=Z3[c],nc=Uf(c+1);Zi o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Kd+(n2&M)+(n3&M))-Jf o1&M)+(o2&M)+(o3&M))Hu)-Jf o1 Vp+(o2 Vp+(o3 Vp);ll OA=Um,PA=Us,OB=Yn[c+1]-Yn[b],PB=Yw[c+1]-Yw[b];Ki=OB*PA-OA*PB;}Wk precedenceBlock(H7-b+1;if(lenA<=lenB){Wm)Zb y:Kv[X2]Yb q=Z5[y]Zp q>=b&&q<=c)Yc}}Y5{V7=b;k<=c;k++)Zb x:V5[X2]Yb q=Z5[x]Zp q>=a&&q<b)Yc}}Yp}Wk feasibleBlock(H7-b+1;Wm)if(k+lenB>hi[X2])Yc V7=b;k<=c;k++Lm k-lenA<lo[X2])Yc Zd Y1,m);}Z6 Ys applyBlock(Yg Yb*p=Z3.data()+V2,x=Jh-V2,y=Vz+1-Jh,t Yi Zp x<y){Qn(t,p,Y8*x)Qu,p+x,Y8*y);Qn(p+y,t,Y8*x)Lo{Qn(t,p+x,Y8*y)Qu+y,p,Y8*x);Qn(p,t,Y8*y);}s.W5(V2,Vz);}Z6 Ys deltaSwap(Yv,V6&m Hr;Zc Jx],a=Uf(p1-1),b=Z3[p1+1],c=Z3[p2-1],d=Uf(p2+1);Zi o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Kd+(n2&M)+(n3&M)+(n4&M))-Jf o1&M)+(o2&M)+(o3&M)+(o4&M))Hu+(n4 Vp)-Jf o1 Vp+(o2 Vp+(o3 Vp+(o4 Vp);ll OM=Yn[p2]-Yn[p1+1],PM=Yw[p2]-Yw[p1+1];Ki=(O[y]-O[x])*PM+O[y]*PIN[x]+OM*PIN[x]-O[x]*PIN[y]-OM*PIN[y];}Wk K0(J6 Hr,Jx]Y0 z:Kv[x]Yb q=Z5[z]Zp q>p1&&q<=p2)Yc}Zb z:V5[y]Yb q=Z5[z]Zp q>=p1&&q<p2)Yc}Yp}Wk feasibleSwap(J6 Hr,Jx]Zp hi[x]<p2||lo[y]>p1)Yc Zd K0(W1;}Z6 Ys applySwap(Yg){Qf(Z3[V2],Z3[Vz]);s.W5(V2,Vz);}Z6 Zc pickDist(X7 Y7 N<=1)Zd 1;Zu r=X8;Zi hi32=Ks(r Wv,lo32=Ks r;Zc lim=(lo32<3435973837u)?Yz Hy,12):(Hy);Zd 1+Wl(((Zu)hi32*Ks lim)Wv;}Ze Zg<Z7>>X5;J4>PREF,Jz;Vf res Yi,bid Yi,Xb Yi Yi,Q3,bPrice,gammaX;Vg Wq;Vf tax Yi Yi,toll;Ze ll prof Yi Yi;Vg lowP Yi,highP Yi;Yd slotPrices(){Yf Yb l=0,n=0;ll a Yi;V3(u!=v Y7 isAnc(J9||Vq<=J8)++l;Vi!isAnc(v,u)&&V0<Qh)a[n++]=Ji*PIN[u]-O[u]*V9;}sort(a,a+n);ll*p=prof[u];p[l]=0;Yj<n;++k)p[l+W0=p[l+k]+a[k]Xa x=lowP[u]=Xi l,J8),y=highP[u]=Yz l+n,Qh);ll base=*min_element(p+x,p+y+1)Y0 k=x;k<=y;k++)Hl-=base;}Ye Z9 v Hf l=Xi lowP[u],lowP[v]-1),r=Yz highP[u],highP[v]-1)Zp l>r){tax[Wd=1e5;Zf}Z0 f=Xv k){Zd prof[u][k]+prof[v][W0;};Y4 l<r Yb m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Y5 r=m;}tax[Wd=Xw*f(l);}}Yd K1(Za t){Q3=.72;bPrice=.55;gammaX=.48;Wq=4;Yo++u)Ww)Xb[Wd=canBeAdj(J9?sv(J9*t-.002*rv(J9-toll*tax[Wd:-1e9;Zb Jm=0;Jm<Wq;++Jm){U2 Qg Zz=-1e6
,Xt=Zz;Xd<N;++j Qg q=Jm%2?Xb[j][i]-res[j]:Xb[W3-bid[j]Zp q>Zz)Xt=Zz,Zz=q;Vi q>Xt)Xt=q;Vd Xt<-10)Xt=Zz<-10?0:Zz;Za&x=Jm%2?bid[i]:res[i];x=.55*x+.45*(bPrice*Xt+(1-bPrice)*Zz);}}}Yd alternatives(Yv){Zb Jm=0;Jm<2;++Jm){U2 Qg Zz=-1e6;Xd<N;++j Y7 Z5[Jm%2?i:j]==1+Z5[Jm%2?j:i]Uw q=Jm%2?Xb[j][i]-res[j]:Xb[W3-bid[j];Zz=Xi q,Zz);Vd Zz<-10 Uw&x=Jm%2?bid[i]:res[i];x=(x+Zz)*.5;}}}Yd Ux{X5.Wx,{})V4++a Kj&Qo=X5[a]Y0 Ka<N;++b)if(canBeAdj(Ql)Qo.Zm b)Xa Yu=Yz 24,Zc(Qo Yk));partial_sort(Qo.Yl,Qo.Yl+Yu,Qo.Qj,Xv x,Zc y){Zd Xb[a][x]-Q3*bid[x]>Xb[a][y]-Q3*bid[y];});Qo.U3(Yu);}PREF.assign(Zx)N*24,0);Jz.Wx,0)V4++a){Jz[a]=Wl X5[a]Yk;copy(X5[a].Yl,X5[a].Qj,PREF.Yl+Zx)a*24);}}Yq LinkHistory{Zc Yr Yi[16];Zv char pool Yi[16][16],options Yi[16];Ys indexRows(){Vu)Xd<Yu;j Hf n=0;Yj<Yu;k++Lm Yr[i][k]>=0&&Yr[i][k]!=Yr[W3)pool[W3[n++]=k;options[W3=n;}}Zc alternative(Zc i,Zc j,Zv seed Yb n=options[W3;Zd n?pool[W3[(seed*n)>>8]:j Wn Yu=0,slot=0;Ys save(Yv){U2)Yr[Up]][slot]=Uf(i+1);slot=(slot+1)&15;Yu=Yz Yu+1,16);indexRows();}};Ze LinkHistory Y3;Vg Vx Yi,Ui Yi;Vg trust Yi,active Yi,na;Vg rare,activeP;Vf conf,Q4;Yd updateCoalitions(Yv,X7 Y7 N<4)Zd;Vf ev Yi,tmp Yi;Ya+1<N;++i Yb a=Up],b=Up+1];ev[i]=sv(Ql*Yh Ur(Ql Xa freq=0;Xd<Qk;j++)freq+=Y3.Yr[a][j]==b;trust[a]=freq;ev[i]+=conf*(Kf+40*Yh)*freq/16.;tmp[i]=ev[i];}na=0;trust[Z3.Hh]=0;Xd<N;j++Lm trust[j]<rare)active[na++]=j;Zc qidx=((Hy)*58)/100;J0(tmp,tmp+qidx,tmp+(Hy))Vl thr=tmp[qidx]Xa Xx=0;U2 Y7 i+1==N||ev[i]<thr||i-Xx+1>=16||!Zt(16)){V7=Xx;k<=i;++k){Vx[X2]=i-k+1;Ui[X2]=k-Xx+1;}Xx=i+1;}}}Vg BADA Yi,Wr=0;Vf BESTV Yi;Yd refreshBad(Yv){Ze pair<Za,Zc>Wg Yi;Zc n=0;Yj+1<Hm Yb a=X2,b=Z3[W0 Vl v=sv(Ql*Yh Ur(Ql;Wg[n++]={v-Xi v,BESTV[a])-gammaX*bid[b],a};}Wr=Xi 1,Yz n,N/10));J0(Wg,Wg+Wr-1,Wg+n);Ya<Wr;++i)BADA[i]=Wg[i].Xt;}J5 propose(Yv,X7,V6&m,Zv Zr=0){Zu r0=X8;Zi b0=Ks(r0 Wv,b1=Ks r0;if(N>=5&&b0<(Zr?3650722201u:2018634629u)Yb x=Wl(((Zu)b1*Ks N)Wv,y;{V8 xb=Z5[BADA[((b1 Hx)*Ks Wr)Hx]],msk=-Wl((Wr!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}V8 px=Z3[x];Zh Zi cs=Yz Zr?Zr:24u,Ks Jz[px]);Zu r1=X8 Xa prefDir=0;if(Zr&&Qk>=4&&(r1 Wv<1073741824u H1=Y3.Yr[px][Zt(Qk)H4 y=Vv;}Vi!cs||Ks(r1 Wv<687194767u)y=Wl(((Zu)Ks r1*Ks N)Wv;Y5{Zi k1=1u+Ks(((Zu)Ks r1*cs)Wv Xa entry=PREF[Zx)px*24+Zt(Wl k1)];y=Z5[entry&0xFFFF];prefDir=entry Hx;Vd Kl Zu r2=X8 Xa glim=(Zr||Ks(r2 Wv<2576980378u)?Yz 6,N):N;Zc Jn=1+Wl(((Zu)Ks r2*Ks glim)Wv;Zh Yt lt=x<y;Yt sd=(r2&1ULL)!=0;if(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zp Zr&&((r2>>42)&7ULL)<3ULL Yb clen=sd?Vx[Z3[y]]:Ui[px];Jn=clen Wn a1=sd?x+1:H2,x-Jn+1),b1p=sd?y:x+1,c1=sd?Yz Hy,y+Jn-1):y-1;Zc b2=sd?Yz x,y+Jn):Xi y+1,x-Jn+1);Xu=0;V2=lt?a1:y;Jh=lt?b1p:b2;Vz=lt?c1:x;Wo;Yp}if(N>=3&&b1<1073741824u Yb p1=Zt(N),d=1+pickDist(X9),p2=p1+d;if(p2>=N)Yc Xu=1;V2=p1;Vz=p2;Jh=-1;deltaSwap(W1;Yp}Zi rl=Ks(X8 Wv Xa Uu=1+(rl>=2362232013u)+(rl>=3435973837u)Zp rl>=3951369912u)Uu=4+Zt(5)Xa d=pickDist(X9),i=Zt(N);Zh Yt fw=(X8&1ULL)!=0;Xu=0;V2=fw?i:i-d;Jh=fw?i+Uu:i;Vz=fw?i+Uu+d-1:i+Uu-1;if(V2<0||Jh<=V2||Vz<Jh||Vz>=N)Yc Wo;Yp}Wk four(Yv,X7,V6&m,Zc Yy,Zc bias){Zu r=X8 Xa x=Zt(N),y Zp(r&7)<2&&Wr)x=Z5[BADA[Zt(Wr)]]Xa u=Z3[x]Zp(r&24)&&Jz[u])y=Z5[PREF[24*u+Zt(1+Zt(Yz 12,Jz[u])))]Vm];Vi(r&32)&&Qk>=4 Yb Qw[Zt(Qk)H4 y=Vv Lo y=Zt(N)Zp Kl Zc a=Yz x+1,y),c=Xi x+1,y)Xa p=1+Zt(Yy),q=1+Zt(Yy)Zp(r&192)Lh)p=Vx[Z3[y]],q=Ui[u]Zp((r>>12)&15)<(Zv)bias)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q Lo b=a+p,d=c+q;if(a<0||b>=c||d>N)Yc Xu=2;V2=a;Jh=b;Vz=d-1;m.j=c;Z0 cross=Xv i,Zc j
Yb x=Uf(i-1),y=Uf(j-1),v=Uf(i),w=Uf(j);Zi l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);Je+=Jf t&Vc+(z&Vc)-Jf l&Vc+(h&Vc);Hv+(h Vp);};cross(a,c);cross(b,d);Ki=(Yn[d]-Yn[b])*(Yw[c]-Yw[a])-(Yw[d]-Yw[b])*(Yn[c]-Yn[a]);Yp}Wk fourPrec(Zh Jy;Wm)Zb v:Kv[X2]Lm Vv>=b&&Vv<d)Yc V7=c;k<d;k++)Zb v:V5[X2]Lm Vv>=b&&Vv<c)Yc Yp}Wk fourFeas(Zh Jy;Wm)if(k+d-b>hi[X2])Yc V7=c;k<d;k++Lm k+a-c<lo[X2])Lk step=d-c-(b-a)Zp step)V7=b;k<c;k++Lm k+step<lo[X2]||k+step>hi[X2])Yc Zd fourPrec(W1;}Yd fourApply(Jy;Zc temp Yi;Z0 p=Z3.data();copy(p+a,p+b,temp);copy(p+c,p+d,Hq)Qu+a+(d-c),p+b,(c-b)*Y8);copy(temp,Hq,p+d-(b-a));copy(Hq,Hq+(d-c),p+a);s.W5(a,d-1);}Wk Q5(J6){Zd Xu==2?fourFeas(W1:Xu==0?feasibleBlock(W1:feasibleSwap(W1;}Z6 Ys applyMove(Yg Y7 Xu==2)fourApply(W1;Vi Xu==0)applyBlock(W1;Y5 applySwap(W1;s.W4;}Li deltaF(J6,Zc phase,Za Z2=Uh Y7 phase==0)Zd-(Za)Ki*Xw;Vh v=dlogqFast(s.G,Yh,(Za)Je*0.001)-Z2*(Za)Ki*Xw-(Za)Jg*2e-6;Zd(H3+Ki>B&&Ki>0)?-Z8:v;}Vf estimateT0(Yv,X7,Zc phase Qg sum=0;Zc cnt Qx it=0;it<4000&&cnt<600;it++){Hs,phase)Zp d<0&&isfinite(d)){sum+=-d;cnt++;}}Zd cnt?(sum/cnt)/0.9:1e-6;}Ze Zo K2;Vf Qq=-Z8;Yd Yx(Yv Y7 H3>B)Zd;Za f=s.F(Lg f>Qq){Qq=f;K2=s;}}Yd budgetPhase(Zk,X7,Lj){Zo cheapest=s;Za T0=estimateT0(s,X9,0),T=T0,U4=Uh/T,Xx=Zs Zj long it=0;H3>B;it++Y7(it&255)Lh Qg t=Zs Zp t>Z1)Xh Za Ud=(t-Xx)/Xi 1e-9,Z1-Xx);T=T0*pow(1e-4,Ud);U4=Uh/T;}Hs,0)Zp d<0&&Qc>=fastAccept(d*U4))Zf if(!Q5(W1)Zf Vn Zp H3<cheapest.Y9)cheapest=s;}s=Ln(cheapest);}Yq Zn{Ze Vy X6=1000000;Yt U5=Zq Zc Va=0,Y6 Yi={},D Yi,U6 Yi;alignas(32)X4 LOK[528],HIK[528],Xb[528];Ys adjust(Yv){Yj<Hm Yb&w=U6[X2];w=Ue w+(D[k]?2:-1),4,20);}Wu s);Yj<Hm)Y6[W0=Y6[k]+D[k];Va=Y6[N];}Vg Xc(Zc v,Zc k){Zd Xi{0,V0-k,k-Vq});}Ys refresh(Yv,Zc k H1=X2;LOK[k]=V0-k;HIK[k]=k-Vq;Xb[k]=U6[v];D[k]=Xb[k]*Xc(v,k);}Ys Wu Yv){Yj<Hm)Lp,k)Wn Vs(Zh V6&m)J7 Va?Y6[Vz+1]-Y6[V2]:0;}Hi Reject>Yt run(Zc Q6,Zc to,Zc sh,Zc&Xn,Reject&U7)Zh{Zb j0=Q6;j0<=to;j0+=16 Yb mx=0,sum=0;if(j0+15<=to){Zb j=j0;j<j0+16;j H8[j]+sh));mx=Xi mx,w);sum+=w*Xb[j];}}Y5{Zb j=j0;j<=to;j H8[j]+sh));mx=Xi mx,w);sum+=w*Xb[j];}Vd mx>8)Yc Xn+=sum;if(U7(Xn))Yc}Yp}Hi Reject>Zc Vj(J6,Zc old,Reject U7)Zh{if(U5)Zd 0;V8 a=V2,b=Jh,c=Vz;if(Xu==2 Yb j=m.j,d=c+1,z=-old Zp!run(a,b-1,d-b,z,U7)||!run(j,c,a-j,z,U7)||!run(b,j-1,d-j-b+a,z,U7))Zd X6;Zd z;Vd Xu Yb V1[c],u=Xc(x,c),v=Xc(y,a)Zp Xi J9>8)Zd X6;Zd Xb[a]*u+Xb[c]*v-D[a]-D[c]Wn Xn=-old;if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)Zd X6 Zp!run(a,b-1,c-b+1,Xn,U7)||!run(b,c,a-b,Xn,U7))Zd X6;Zd Xn;}Ys update(J6,Zc Xn Y7 U5)Zd;V8 was=Va;Va+=Xn;V8 a=V2,c=Vz;if(Xu==1){Lp,a);Lp,c)Lo V7=a;k<=c;++k)Lp,k)Zp Va){V7=was?a:0;k<=(was?c:Hy);++k)Y6[W0=Y6[k]+D[k]Zp was&&Xn)V7=c+2;k<=N;k++)Y6[k]+=Xn;}}};Vf rent;Ze Vh blend=0.253,alive=1.29,valuePrice=1.16;Ze Vh drop=2.4;Yd rerank(Yv,Zc u Yb i=Kk,Yu=0;Za r=1./(Un)Vl Wg[24],Ve=0.002+100.0*Yh;Zc*Qo=PREF.data()+24*u;Zb v:X5[u]Yb j=Vv,p=Uf(j-1)Vl join=sv(J9*Yh Ur(J9,lost=sv(p,v)*Yh Ur(p,v)Xa dv=Wy(v,i+(i<j)),du=Wy(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yn[j]-Yn[i+1],pm=Yw[j]-Yw[i+1];dCv=Ji*pm-V9*om;dCu=om*PIN[u]-pm*O[u]Lo{ll om1=Yn[i+1]-Yn[j+1],pm1=Yw[i+1]-Yw[j+1],om2=Yn[i]-Yn[j],pm2=Yw[i]-Yw[j];dCv=om1*V9-pm1*Ji;dCu=O[u]*pm2-PIN[u]*om2;}Za penV=Ve*Yz 0.5,0.06*dv)+Ue 0.65*Za(dCv)*Xw,-0.5*Ve,2.0*Ve)Vl penU=Ve*Yz 0.5,0.06*du)+Ue 0.65*Za(dCu)*Xw,-0.5*Ve,2.0*Ve)Xa entry=((penV<=penU?2:1)<<16)|v;Za forgone=p<0?0:lost-res[p]Vl Xm=join-rent*tax[Wd-gammaX*forgone-(1-gammaX)*bid[v]*Q3-Yz penV,penU)-Ve*(0.25*abs(i-j)/N)Zp p>=0)Xm-=Q4*Ve
*(trust[p]/16.0)Zp v==X5[u].Xy())Xm+=.35*Ve;Za z=join*r,reg=z-(bid[v]+res[u])*r,di=abs(i+1-j),fee=r*tax[Wd Vl pu=dCu*(r*Xw),pv=dCv*(r*Xw)Vl Lb=Ue Yz pu+.1*du,pv+.1*dv),-1.,3.)Vl Qr=.29*Yz 8.,.2*Yz du,dv))-.74*Yz 1.,.2*du)-.54*Yz 1.,.2*dv)Vl Lc=1.9*z+3.02*reg-1.16*Xi 0.,reg)-1.18*forgone*r-1.37*Yz 1.,fee);Lc+=Qr-.4*Yz 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X5[u].Xy());Lc-=alive*(p>=0?trust[p]/16.:0.);Lc-=valuePrice*(.39*Ue pu,-1.,3.)+.25*Ue pv,-1.,3.)-.24*Ue Yz pu,pv),-1.,2.)+.71*Lb+.51*Ue Lb,0.,2.));Xm=(1.-blend)*Xm*(r*4.9)+blend*Lc-drop*(i+1==j)Xa k=Yu++;Y4 k&&Wg[k-1]<Xm){Wg[k]=Wg[k-1];Qo[k]=Qo[k-1];--k;}Wg[k]=Xm;Qo[k]=entry;}}Vf initialExtraPrice(Yv Qg sum=0.0;Ww)sum+=abs(Za(Ji)*Yw[N]-Za(V9)*Yn[N])*Xw;Zd Ue 0.003*N/(sum+0.1),0.45,4.0);}Vg tableQ Yi[32],slotsQ[25][32];Ze Zi Zl Yi Yi;Yd fillQ(Zc u,Zv sh Yb cs=Yz sh,(Zv)Jz[u]);Ya<32;++i Yb h=slotsQ[cs][i];tableQ[u][i]=cs?PREF[u*24+h]:u;}}Yd initQ(Zv sh){Ya<=N;i++)Zl[i][N]=Zl[N][i]=0;V7=1;k<=24;++k Qg prob=0,g=0;Zc j Qx i=1;i<=k;++i)g+=Uh/i;Ya<k;++i){prob+=g/k;g-=Uh/(i+1);Y4 j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Yo++u){fillQ(u,sh);Ww)Zl[Wd=(sr(J9&Vc+((sr(J9 Vp<<19);}}Vg oldP=2,GAP=6,coalP=3;Wk quick(Yv,X7,V6&m){Zu r=X8 Xa u=Jf Zu(Zi(r))*N)Wv Zp Zc(r>>Ke(r Hx Vm)*na)Hx];Vi(r&3)Lh&&Wr)u=BADA[((r Hx Vm)*Wr)Hx]Xa id=0,x=Kk,e=tableQ[u][(r>>35)&31]Xa v=e Vm;if(Jf r>>47)&7)<oldP&&Qk>=4){id=((r>>56)*Qk)>>8;Qw[id]Zp v<0||Uf(x+1)==v){id=Y3.alternative(u,id,(r>>4)&255);Qw[id H4}e=v Wn y=Vv Zp Kl Yt X0=x<y;Yt X1=((e Hx)&&((r>>40)&3))?Yt(e Vp:Yt(r>>42&1)Xa Jn=1+Jf(r>>50 Vm)*GAP)>>14)Zp Jf r>>43)&7)<coalP)Jn=X1?Vx[v]:Ui[u];{if(X1?(x+Zc(X0)<V0-8||x+Zc(X0)>Vq+8):(y-Zc(X0)<J8-8||y-Zc(X0)>Qh+8))Yc Vd!(e Hx)&&oldP>Zc(r>>47&7)&&Qk>=4 Yb ref=id;Jn=1;if(X1){Y4 y+Jn<N&&Y3.Yr[Z3[y+Jn-1]][ref]==Z3[y+Jn])++Jn Lo{Y4 x>=Jn&&Y3.Yr[Z3[x-Jn]][ref]==Z3[x+1-Jn])++Jn;}}Zc z=X1?y+Jn:x+1-Jn;Zc a=V2=X0?Yz x+1,H2,z)):y;Zc b=Jh=X0?(X1?y:x+1):Yz x,Xi y+1,z))Xa c=X0?Xi y,Yz N,z)):x+1;Vz=c-1;Zc i=a?Z3[a-1]:N,j=Z3[b-1],k=Z3[c-1],A=Z3[a],D=Z3[b],C=c==N?N:Z3[c];Zi g=Zl[i][D]+Zl[j][C]+Zl[k][A],h=Zl[i][A]+Zl[j][D]+Zl[k][C];Je=Zc(g&Xk-Zc(h&Xk;Jg=Zc(g Jk-Zc(h Jk;Ki=(Yn[c]-Yn[b])*(Us)-(Yw[c]-Yw[b])*(Um);Yp}Vg crossed Yi[6],xc Yi,scan;Vf term,Jo;Ze X4 Ld Yi Yi;Z6 Zc crossVal(Yv,Zc a,Zc c Jd=Z3[a-1],v=Z3[c-1],V1[c];Zd Ld[u][y]+Ld[v][x]-Ld[u][x]-Ld[v][y];}Yd pairCuts(Yv,Zc u Yb a=Kk+1,n=0,k[6]Zp a<N)Zb z=0;z<Jz[u];z Hf b=Z5[PREF[24*u+z]Vm]Xa d=abs(b-a)Zp!b||d<2 Xs v=Z3[b-1],V1[b]Xa A=Wy(x,b)+Wy(y,a)Xa B=Wy(u,b-1)+Wy(v,a-1)Xa g=crossVal(s,Ql-Zc(term*28000*(Za(d)/N+.16*Yz 9,Yz A,B)))Lg n>=6&&g<=k[5]Xs t=Yz n,5);Y4 t&&k[t-1]<g)k[t]=k[t-1],Hn[t]=Hn[t-1],--t;k[t]=g;Hn[t]=y;n=Yz 6,n+1);}xc[u]=n;}Wk braid(H5,Zc Yy,Zc bias Jd=Uy(N),x=Kk+1 Zp!xc[u]||x>=N)Lk y=Z5[Hn[Uy(1+Uy(xc[u]))]]Zp x>y)Qf(x,y)Zp!x||x+1>=y)Lk a=0,b=0,c=0,d=0;Za Zz=-1e99;Xd<scan;j++){Zu w=Kb Xa i=1+Jf(w Wv*Yy)Wv Xa k=(w&15)<(Zv)bias?i:1+Jf(w>>8 Vm)*Yy)Hx)Xa A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zp!A||A<0||B>=C||D>=N Xs f=w&16?crossVal(s,A,C):crossVal(s,B,D);ll Y9=(Yn[D]-Yn[B])*(Yw[C]-Yw[A])-(Yw[D]-Yw[B])*(Yn[C]-Yn[A])Vl q=f-Y9*Jo;if(q>Zz)Zz=q,a=A,b=B,c=C,d=D,Ki=Y9;Vd!a)Yc Xu=2;V2=a;Jh=b;Vz=d-1;m.j=c;Z0 add=Xv i,Zc j Yb x=Up-1],y=Z3[j-1],v=Up],w=Z3[j];Zi l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);Je+=Jf t&Vc+(z&Vc)-Jf l&Vc+(h&Vc);Hv+(h Vp);};add(a,c);add(b,d);Yp}Vf coins[4096];Vg multiK,nShift;Wk fan(H5,Za U4,Za Z2,Za slack,Za&Wh){Zu a=Kb,b=Kb Xa u=Jf Zu(Zi(a))*N)Wv Zp Zc(a>>Ke(a Hx
Vm)*na)Hx];Vi!(a&3)&&Wr)u=BADA[((a Hx Vm)*Wr)Hx]Xa i=Kk+1,e=tableQ[u][a>>35&31],v=e Vm;if(Zc(a>>46&7)<oldP&&Qk>=4){Qw[(a>>56)*Qk>>8 H4 e=v Wn j=Vv Zp i==j||i-1==j)Yc Yt X1=e Hx&&(a>>40&3)?Yt(e Vp:Yt(a>>42&1)Zp X1?Wy(v,i-(i>j))>8:Wy(u,j-(i<=j))>8)Lk x=i==N?N:Up],y=!j?N:Z3[j-1];ll q=Yn[j]-Yn[i],p=Yw[j]-Yw[i]Vl P=Xw*Z2*p,Q=Xw*Z2*q;Zc Jn=Zc(a>>43&7)<coalP?(X1?Vx[v]:Ui[u]):1+Jf(a>>50)*nShift)>>14)Xa mn=i<j?(X1?j+1:0):j+1,mx=i<j?(X1?N:i-1):i-1;if(mn>mx)Lk k=X1?Yz mx,j+Jn):Xi mn,i-Jn);Zi l=Zl[Wd,h=Zl[u][x]+Zl[y][v];Vh Ve=Yh*Kf;Za th=1/U4,Zz=0;Zc kept=-1;Zb t=0;t<multiK;t Hf w=k+(X1?t:-t)Zp w>mx||w<mn)w=X1?mn+t-1:mx-t+1;if(w<mn||w>mx)Xh Zc o=w?Z3[w-1]:N,d=w<N?Z3[w]:N;Zi ge=l+Zl[y][d]+Zl[o][x],old=h+Zl[o][d]Xa dg=Zc(ge&Xk-Zc(old&Xk,dr=Zc(ge Jk-Zc(old Jk Vl Jp=coins[b&4095]*th;Za z=slack+dg*Ve-dr*2e-6-(Yn[w]-Yn[i])*P+(Yw[w]-Yw[i])*Q+Jp;if(z>Zz){Zz=z;Wh=Jp;kept=w;Je=dg;Jg=dr;Xh}b>>=12;Vd kept<0)Yc k=kept;V2=Yz{i,j,k});Vz=Xi{i,j,k})-1;Jh=i+j+k-V2-Vz-1;Ki=(Yn[k]-Yn[i])*p-(Yw[k]-Yw[i])*q;Yp}Vg maxBlock,extendC;J5 lift(Yg,Zn&w,Za Jp,Ul,RNG&r Xg=Vz+1;Yt Xf=b-a<c-b;if(Yz b-a,c-b)>4||c-a<3)Yc Zu keep[8]={};Z0&Qo=Xf?DESC_BS:ANC_BS;Z0 add=Xv v Kj*p=&Qo[H9*v]Y0 z=0;z<H9;z++)keep[z]|=p[z];}Xa l=Xf?b:a,h=Xf?c:b;V7=Xf?a:b;k<(Xf?b:c);k++)add(X2)Xa p Yi,t Yi,n=0,f=0;Yt spread=extendC&&Uy(16)<extendC;Zc Q7=-1;Zb d=0;d<h-l;d Hf k=Xf?l+d:h-d-1,x=X2;Yt force=keep[x>>6]>>(x&63)&1 Zp!force&&spread&&k==Q7){force=He add(x);Vd force Y7 n>=maxBlock)Yc t[n++]=x;if(spread&&((Xf?Vx[x]:Ui[x])>1))Q7=k+(Xf?1:-1)Lo p[a+f++]=x;Vd!n||!f)Yc if(Xf){copy(Z3.Yl+a,Z3.Yl+b,p+a+f);copy(t,t+n,p+c-n)Lo{reverse(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);copy(Z3.Yl+b,Z3.Yl+c,p+a+n)Wn dg=0,de=0,Vj=-w.Vs(m),u=Uf(a-1),v=u;ll po=Yn[a],dc Qx i=a;i<=c;i Hf x=i==c?Uf(c):p[i],y=Uf(i);Zi j=sr(u,x),k=sr(v,y);dg+=Zc(j&Vc-Zc(k&Vc;de+=Zc(j Vp-Zc(k Vp;u=x;v=y;if(i==c)Xh Zc d=Wy(x,i)Zp d>8)Yc Vj+=d*w.U6[x];dc+=(po-Yn[Z5[x]])*PIN[x];po+=O[x];Vd H3+dc>B||dg*Kf*Yh-de*2e-6-Z2*dc*Xw+Jp<=Zw*Vj)Yc copy(p+a,p+c,Z3.Yl+a);s.W5(a,c-1);H3+=dc;s.Gi+=dg;s.Ei+=de;s.syncGE();w.update(s,m,Vj);Yp}Vf shock[65536],therm,baseNoise;Vg lenG,keepG;J5 heatBath(H5,Za U4,Ul,Za&Wh Yb a=(Wr&&Uy(4)Lh)?(Z5[BADA[Uy(Wr)]]+1)%N:Uy(N)Xa Uu=Yz N-a,Uy(16)<keepG?Vx[Z3[a]]:1+Uy(lenG))Xa b=a+Uu,V1[b-1],lo0=0,hi0=N-Uu;Zb i=a;i<b;i++Jd=Up];lo0=Xi lo0,J8-i+a);hi0=Yz hi0,Qh-i+a)Y0 v:V5[u]Lm Vv<a)lo0=Xi lo0,Vv+1)Y0 U1)if(Vv>=b)hi0=Yz hi0,Vv-Uu);Vd lo0>hi0)Lk l=Uf(a-1),h=Uf(b);Z0 Xm=Xv i,Zc j){Zi z=sr(i,j);Zd Zc(z&Vc*Yh*Kf-Zc(z Vp*2.e-6;}Vl Q3=Z2*Xw*(Us),beta0=Z2*Xw*(Um)Vl c0=Xm(l,x)+Xm(y,h)-Xm(l,h)-Q3*Yn[a]+beta0*Yw[a];Zv Vo=Kb Vm;Za T=therm/U4,ss=0;Zc We=-1;Za Zz=c0+T*baseNoise*shock[Kb Vm]-Yz 2.e-3,Zw*8)Y0 k=lo0;k<=hi0+Uu;k++Y7(k>=a&&k<=b)||(k<a?k:k-Uu)<lo0||(k<a?k:k-Uu)>hi0 Xs i=Uf(k-1),j=Uf(k)Vl z=Xm(i,x)+Xm(y,j)-Xm(i,j)-Q3*Yn[k]+beta0*Yw[k]Vl nx=shock[(Vo+k)Vm]*T;if(z+nx>Zz)Zz=z+nx,We=k,ss=nx;Vd We<0)Yc V2=Yz a,We);Vz=Xi b,We)-1;Jh=We<a?a:b;Wo;Wh=Xi 0.,ss);Yp}Vg invK,invQ Yi[12],nr Yi;Yd Uq{Z9 v Hf n=0;Za Qe[12];Ye{if(Xb[Wd<-1e6 Uw x=Xb[Wd-Q3*res[u]Xa t=Yz 11,n)Zp n==12&&x<=Qe[11])Zf Y4 t&&x>Qe[t-1])Qe[t]=Qe[t-1],invQ[v][t]=invQ[v][t-1],t--;Qe[t]=x;invQ[v][t]=u;n=Yz 12,n+1);}nr[v]=n;}}Vg layers;Vf origin,Le,recovery;Vf weightR,limitR,pruneR,scal;Ze array<ll,3>oldKey[24];Vg W6;Vg tick,timeoutR;Vf caution;Vg dead Yi Yi;Vg nextK,stepK;Z6 Ys turn(Ku,Zh V6&m,Zc Xn Y7 w.U5){Vn;Zd Wn*p=Z3.data()+V2,x=Jh-V2,y=Vz+1-Jh,t Yi Zp x<y){Qn(t,
p,Y8*x)Qu,p+x,Y8*y);Qn(p+y,t,Y8*x)Lo{Qn(t,p+x,Y8*y)Qu+y,p,Y8*x);Qn(p,t,Y8*y)Wn was=w.Va;w.Va+=Xn;Zc Xx=was?w.Y6[V2]:0;ll o=Yn[V2],r=Yw[V2]Y0 k=V2;k<=Vz;k Hf v=X2;Z0&z=data0[v];Vv=k;Yn[W0=o+=z.o;Yw[W0=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Xb[k]=w.U6[v];w.D[k]=b*H2,Xi l,h));w.Y6[W0=Xx+=w.D[k];Vd w.Va Y7!was)fill(w.Y6+1,w.Y6+V2+1,0)Zp!was)fill(w.Y6+Vz+2,w.Y6+N+1,Xx);Vi Xn)V7=Vz+2;k<=N;k++)w.Y6[k]+=Xn;}s.W4;}J5 retried;J5 Lf(Ku,Zh V6&m,Za room,Ul,Zc Wq Y7 Wq==W6)retried=Zq Zc old=w.Vs(m);oldKey[Wq]={H3,s.Gi,s.Ei};Z0 no=[]Wl{Yc}Xa v=w.Vj(s,m,old,no)Zp v==w.X6)Yc turn(s,w,m,v);room-=v*Zw;Zc cuts[3]={V2,V2+Vz+1-Jh,Vz+1}Xa g=-1;Za low=1e5;V7:cuts)if(k&&k<N Yb x=Z3[k-1],y=X2 H6 Vl z=(e&Xk*Kf*Yh-.002*((e Jk*Kf)-res[x]-bid[y]Zp z<low)g=k,low=z;Vd g>0 Jd=Z3[g-1],v=Z3[g]Xa limit=Yz Jz[u],stepK)Xa n=Yz invK,nr[v])Vl Zz=Wq?-Le:0.,remain=0;Za bound=Wq?-Le-limitR*scal:0.;Za ceiling=Wq?pruneR*scal:0.;V6 more,backup;Zc arg1=N,arg2=N;Zh Yt branch=Wq&&!retried;Za Xt=Zz,K3=0.;Zc Jq=limit+n;Zc trials=Jq?nextK:0;Zc z0=0,Uu=1;Zc a0=Z3[g-1],b0=Z3[g];Zi old=Zl[a0][b0]Y0 t=0;t<trials;t+=2 Yb z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;Zc i=g,j=g;if(z<limit)j=Z5[PREF[u*24+z]Vm];Y5 i=Z5[invQ[v][z-limit]]+1;Zc Jn=Uu Zp++z0==Jq)z0=0,++Uu;if(i==j||i==j+1 Xs a=Yz i,j),b=Xi i,j)Xa xi=i==g?a0:Up-1],yi=i==g?b0:i==N?N:Up],xj=j==g?a0:j?Z3[j-1]:N,yj=j==g?b0:Z3[j];Zi one=Zl[xi][yj],two=old+(i==g?Zl[xj][yj]:Zl[xi][yi]);ll po=Yn[i],pp=Yw[i],O2=Yn[j]-po,P2=Yw[j]-pp;Zc k0=i>j?Xi a+1,b-Jn):H2,a-Jn),k1=i>j?Yz b-1,a+Jn):Yz N,b+Jn)Y0 X1=0;X1<2;X1 Hf k=X1?k1:k0;if(k==a||k==b)Zf V6 h;Zc L=h.a=Yz a,k),D=Xi b,k),C=h.b=a+b+k-L-D;h.c=D-1;if(L==V2&&D-1==Vz&&C==cuts[1])Zf if(!w.U5&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8)Xs xk=k?Z3[k-1]:N,yk=k<N?X2:N;Zi A=one+Zl[xj][yk]+Zl[xk][yi],Z=two+Zl[xk][yk];h.dGi=Zc(A&Xk-Zc(Z&Xk;h.dEi=Zc(A Jk-Zc(Z Jk;h.dC=(Yn[k]-po)*P2-(Yw[k]-pp)*O2;Za rem=room+h.dGi*Kf*Yh-Ko*h.dEi-h.dC*Z2*Xw;Zc d=w.Vs(h)Zp rem+Zw*d<=bound Xs p=w.Vj(s,h,d,Xv z){Zd rem<=Zw*z+bound;}Lg p==w.X6||rem<=Zw*p+bound Uw Kg=room+deltaF(s,h,1,Z2)Vl K4=Kg-Zw*p;if(K4<=bound)Zf array<ll,3>Wg{H3+h.dC,s.Gi+h.dGi,s.Ei+h.dEi}Xa ix=Wq;Y4 ix<=W6&&oldKey[ix]!=Wg)ix++Zp ix<=W6)Zf if(K4>0 Y7!Y1,h))Zf turn(s,w,h,p);Yp}{Z0 weak=Xv x,Zc y Y7 x==N||y==N)Zd 0.;Za q=res[x]+bid[y]H6;Zd q-(e&Xk*Kf*Yh+.002*((e Jk*Kf);}Vl opt=Xi{weak(xi,yj),weak(xj,yk),weak(xk,yi)});K4+=Yz ceiling,weightR*opt)Zp K4<=Hz Xs x=Z3[L],y=Z3[D-1]Zp tick-dead[x][y]<timeoutR)K4-=caution*scal;if(K4<=Hz||!Y1,h))Zf if(K4>Zz Y7 branch)backup=more,Xt=Zz,K3=remain;Zz=K4;more=h;remain=Kg;arg1=x;arg2=y;}Vi h.a!=more.a||h.b!=more.b||h.c!=more.c){backup=h;Xt=K4;K3=Kg;}bound=Xi bound,Hz-ceiling);}}Vd more.b Y7 Lf(s,w,more,remain,Z2,Zw,Wq-1))Yp dead[arg1][arg2]=tick;if(backup.b&&!retried){retried=He if(Lf(s,w,backup,K3,Z2,Zw,Wq-1))Yp}}}V6 inv;inv.a=V2;inv.c=Vz;inv.b=cuts[1];inv.dC=-Ki;inv.dGi=-Je;inv.dEi=-Jg;turn(s,w,inv,-v);Yc}Yq Survival{Zc H0=0,n Yi,Xz Yi;Ys update(Yv){++H0 Qd Jd=X2,v=Uf(k+1)Zp n[u]&&Xz[u]==v)n[u]++;Y5 n[u]=1,Xz[u]=v;}}Za strength Y2 J7 n[a]&&Xz[a]==b?Yz 1.,Za(n[a])/Xi H0,1)):0.;}}U8;Yq Trellis{using U64=Zu;Ze Vy M=3841,H=8192,K=12288,J=4096;Yq Arc{J1 v,Q7;};Yq Front{Zc tail,Yr;Za score;};Yq Set{U64 Wg;Zc head;ll U9;U64 sig;};Yq Map{Set Ws[M+1]Xa Yu=0;Zc Qo[H]={};X4 Wt[4][J],Yr[4][M+1];Ys Wu){Yu=0;memset(Qo,0,sizeof(Qo));memset(Wt,0,sizeof Wt)Wn slot(U64 x){Zv g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Y4 Qo[g]&&Ws[Qo[g]].Wg!=x)g=(g+1)&(H-1);Zd g Wn
add(U64 x,U64 sig=0 Yb&i=Qo[slot(x)]Zp!i){i=++Yu;Ws[i]={x,-1,0,sig}Y0 Ka<4;b++Kj&w=Wt[b][(sig>>(b*12))&(J-1)];Yr[b][i]=w;w=i;}}Zd i;}}tables[2];Front line[2][K];Arc choice Yi[K];X4 p[M]Yi;U64 Wg[512],Q0[M],tag Yi,K5[M]Xa n=0;Zc size=3840;Za Xx=0.283,Yr=Xx;Trellis(){RNG r(93979)Y0 z=0;z<512;z++){Wg[z]=(Kb&~511ull)|z;if(z<505)tag[z]=Kb&~(U64(J-1)<<((z&3)*12));}}Ys save(Yv,Za Ud Y7 Ud<Yr||n>=size||n>=M-1)Zd;Vt,N,p[n++]);Yr+=(.985-Xx)/size;}Ys solve(Zk,Za K6,Zc Wa=0,Za Z2=1.){Vt,N,p[n])Xa r=n+1-Wa;Wb(Q0,r,0);Wb(K5,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->Wu);x->Ws[x->add(0)].head=0;u[0]={N,-1,0}Vl Wi=Yh*Kf;Za Zz=Wp;Zc end=-1,idx=-1;Za Wh=0;Z0 w=[&]Y2{Zi h=Zl[a][b];Zd(h&Xk*Wi-(h Jk*Ko;}Xa by[M]Qd Y7!(k&3)&&Zs>K6)Xh y->Wu)Y0 j=0;j<r;j Hf v=p[j+Wa][k];Q0[j]^=Wg[v];K5[j]^=tag[v];by[j]=y->add(Q0[j],K5[j])Wn q=0;Zc ref=X2,Q4=k?Z3[k-1]:N;Wh+=w(Q4,ref)-Yn[k]*PIN[ref]*Xw*Z2;Zb h=1;h<=x->Yu;h++){Set&Q6=x->Ws[h]Zp Q6.head<0)Zf Zb Ka<4;b++)Zb t=y->Wt[b][(Q6.sig>>(12*b))&(J-1)];t;t=y->Yr[b][t]){U64 Xn=Q6.Wg^y->Ws[t].Wg;Zc z=Xn&511 Zp(z&3)!=b||z>=N||Xn!=Wg[z]||lo[z]>k||hi[z]<k Uw Kg=-1e30;Zc arg Qx i=Q6.head;i>=0;i=u[i].Yr Qg f=u[i].score+w(u[i].tail,z)Zp f>Kg)Kg=f,arg=i;}Kg-=Q6.U9*PIN[z]*Xw*Z2;Set&to=y->Ws[t];to.U9=Q6.U9+O[z]Zp q>=K)Zf choice[k][q]={(J1)z,(J1)arg};v[q]={z,to.head,Kg};to.head=q;if(t==by[r-1]Yb Xz=k+1<N?Z3[W0:N;Za f=Kg-Wh+w(z,Xz)-w(ref,Xz)Zp f>Zz)Zz=f,end=k,idx=q;}++q;}Vd!q)Xh Qf(J9;Qf(x,y);Vd end<0)Zd;Z0 ans=Z3;V7=end;k>=0;k--Kj a=choice[k][idx];idx=a.Q7;ans[k]=a.v;Vd X3(ans)&&scoreF(ans)>s.F()+Wp Y7 fullCost(ans)<=B)s.Wu ans),Ym Vi Z2<2.5&&Zs<K6)solve(s,K6,Wa,Z2==1.?1.5:2.5);}}};Ze Trellis net;Yq Flow{Zu known Yi[8]={};X4 Q7 Yi={},Lb Yi={}Xa periods=0;Za turn=1.,nov=1.,response=1.,switched=-1.;Ys observe(Yv,Za Xo Yb dif=0,add=0,dist=0 Qd Jd=X2,v=k==Hy?N:Z3[W0;Zu&Qo=known[u][v/64],h=Qa(v&63);dif+=v!=Q7[u];add+=!(Qo&h);Qo|=h;dist+=Yz 12,abs(Lb[u]-k));Lb[u]=k;Q7[u]=v;Vd++periods==1)Zd;Za z=dif+.03*N;turn+=.2*(Za(dif)/N-turn);nov+=.2*(add/z-nov)Vl movement=Ue dist/(9.*z)-(1.23-.46*Xo),-.55,.55);response=exp(0.5625*movement)Vl detect=nov;if(switched<0&&Xo<origin&&Xo>=.18&&detect<0.07){switched=Xo;origin=Xo;}}}Kx;Yq Pivot{Zc mode=1,extent=12,outer=5;Zc every=2048,bias=5;Za heat=.35,Xx=.28;Yq Option{ll Y9;Za Wg;Zc cut,K4,risk,Xn;};Yq List{Option a[16]Xa n,edge;Ys put(Option q Yb j=n++;Y4 j&&a[j-1].Wg<q.Wg)a[j]=a[j-1],--j;a[j]=q;}};Yq Pick{V6 m;Zc mid=0,Xn=0;Za Xm=0,Wg=0;};Vf jitter(Za amp,Zv seed,Zc u,W2 amp*shock[((seed^Zv(u*509+v))*0x9e3779b9u)Hx];}Yt choose(Yv,Zh Zn&w,Zc h,Ul,Za Jp,Za scatter,Zv seed,Pick&ans){List X0[41],Xf[41]Xa sizes[2]={};Vh Wi=Yh*Kf;Zh Yt clean=Qsum+s.G>=1.;V8 f=Z3[h-1],t=Z3[h];Zv base=Zl[f][t]Y0 X1=0;X1<2;X1 Hf n=X1?N-h:h;Z0 groups=X1?Xf:X0;Zb Q8=0;Q8<=Yz n-1,extent);Q8 Hf i=X1?h+Q8:h-Q8;Zc u=X1?Up]:Up-1]Zp Wy(u,h-1+X1)>8||(!Q8&&mode==2))Zf Z0&q=groups[sizes[X1]];q.n=0;q.edge=u Zp!Q8)q.put({0,0,h,0,0,0});Y5 Zb Uu=1;Uu<=Yz n-Q8,outer);Uu Hf c=X1?i+Uu:i-Uu;V6 m;V2=X1?h:c;Jh=i;Vz=(X1?c:h)-1 Zp!Y1,m))Xh Zc Xn=w.Vj(s,m,w.Vs(m),[]Wl{Yc}Lg Xn==w.X6 Xs p=c?Z3[c-1]:N,d=c<N?Z3[c]:N;Zv old=Zl[p][d]+Zl[Up-1]][Up]];Zv Lc=X1?Zl[p][t]+Zl[Up-1]][d]:Zl[p][Up]]+Zl[f][d]Xa g=Zc(Lc&Xk-Zc(old&Xk,r=Zc(Lc Jk-Zc(old Jk;ll money=(Yn[Vz+1]-Yn[i])*(Yw[i]-Yw[V2])-(Yw[Vz+1]-Yw[i])*(Yn[i]-Yn[V2]);q.put({money,g*Wi-r*Ko-money*Z2*Xw-Xn*Zw,c,g,r,Xn});Vd q.n)++sizes[X1];}}Zb Ua<sizes[0];a++)Zb Ka<sizes[1];b++Kj&x=X0[a];Z0&y=Xf[b]Xa u=x
.edge,v=y.edge Zp(u==f&&v==t)||(mode==3&&u!=f&&v!=t))Zf Zv e=Zl[Wd Xa g=Zc(e&Xk-Zc(base&Xk,r=Zc(e Jk-Zc(base Jk Vl center=g*Wi-r*Ko+Jp;Za noise=jitter(scatter,seed,J9 Vl Qz-1.e-12;Ya<x.n;i++Kj&l=x.a[i]Zp clean&&l.Wg+y.a[0].Wg<cutoff)Xh Xd<y.n;j++Kj&z=y.a[j]Zp clean&&l.Wg+z.Wg<cutoff)Xh V6 m;V2=l.cut;Vz=z.cut-1;Jh=Kk+1;m.j=Vv;Je=g+l.K4+z.K4;Jg=r+l.risk+z.risk;Ki=l.Y9+z.Y9;Zc Xn=l.Xn+z.Xn;Za d=Ub,1,Z2)-Zw*Xn;if(d+Jp<=0 Uw Va=d+Jp+noise;if(Va>ans.Wg)ans={m,h,Xn,d,Va},Qz-1.e-12;}}}Zd ans.mid!=0;}Yd apply(Ku,Zh Pick&ans Kj&m=ans.m;Zc h=ans.mid;Z0 b=Z3.Yl Zp Jh<h)rotate(b+V2,b+Jh,b+h)Zp m.j>h)rotate(b+h,b+m.j,b+Vz+1);s.W5(V2,Vz);s.W4;w.update(s,m,ans.Xn);}Yt drive(Ku,RNG&r,Za U4,Ul Yb h=1+Uy(Hy)Zp Wr&&Uy(8)<bias)h=Yz Hy,Z5[BADA[Uy(Wr)]]+1);Pick a;Zv seed=Kb Zp!choose(s,w,h,Z2,Zw,coins[seed&4095]/U4,heat/U4,seed,a))Yc apply(s,w,a)Zp!w.Va)Ym Yp}};Yd refreshValues(Yv){Zb Ua<N;++a){BESTV[a]=-1e9;Zb c:X5[a])BESTV[a]=Xi BESTV[a],sv(a,c)*Yh Ur(a,c)-gammaX*bid[c]);}}Yd mirror(Ku,Zv Zr){mirrored=!mirrored;Qf(O,PIN);Qf(V5,Kv);Qf(ANC_BS,DESC_BS);reverse(topo.Yl,topo.Qj);Vu Yb l=lo[i];lo[i]=Hy-hi[i];hi[i]=Hy-l;data0[i]={Zc(O[i]),Zc(PIN[i]),X4(lo[i]),X4(hi[i])};Qf(res[i],bid[i]);xc[i]=0;Xd<i;j++){Qf(SR[i*N+j],SR[j*N+i]);Qf(Ld[W3,Ld[j][i]);Qf(tax[W3,tax[j][i]);Qf(Xb[W3,Xb[j][i]);Qf(dead[W3,dead[j][i]);}}Zb t=0;t<Qk;t Hf a Yi;Wb(a,N,-1);Yf Yb Qw[t]Zp v>=0)a[v]=u;}Ye Y3.Yr[u][t]=a[u];}Y3.indexRows();Z0 flip=[&](Zo&x){reverse(x.p.Yl,x.p.Qj);x.W5(0,Hy);};Qf(Vx,Ui)Zp U8.H0){Survival tmp{};tmp.H0=U8.H0;Wb(tmp.Xz,N,-1)V4 a Hf b=U8.Xz[a]Zp b>=0)tmp.Xz[b]=a,tmp.n[b]=U8.n[a];}U8=tmp;Vd Kx.periods Yb old Yi;Wb(old,N,N)V4 a++){old[Kx.Q7[a]]=a;Kx.Lb[a]=Hy-Kx.Lb[a];}copy_n(old,N,Kx.Q7)V4 a++){Kx.known[a][N/64]&=~(Qa(N%64))Y0 Ka<a;b++Kj&x=Kx.known[a][b/64];Z0&y=Kx.known[b][a/64]Zp((x>>(b%64))^(y>>(a%64)))&1)x^=Qa(b%64),y^=Qa(a%64);}}}flip(s);flip(K2);w.Wu s)Qd)w.Y6[W0=w.Y6[k]+w.D[k];Ya<Wz;i++)reverse(net.p[i],net.p[i]+N)Xa lower Yi,upper Yi;Yf Yb a=J8,b=Qh Y0 v:V5[u])a=Xi a,Vv+1)Y0 U1)b=Yz b,Vv-1);lower[u]=a;upper[u]=b;}Vh local=.47,dis=.65,Y9=.72;Ye V3(Xb[Wd>-100. Yb i=Kk,j=Vv;Z0 penalty=Xv a,Zc k,Zc d Yb We=k-(d<k)Vl charge=Za((Yn[k]-Yn[d])*PIN[a]-(Yw[k]-Yw[d])*O[a])*Xw;Zc Jn=H2,Xi lower[a]-We,We-upper[a]));Zd Y9*Ue charge,-.4*scal,2.*scal)+dis*scal*Yz 1.,.24*Jn);}Vl fee=Yz penalty(u,j,i),penalty(v,i+1,j));Xb[Wd=sv(J9*Yh-.002*rv(J9-.075*tax[Wd-local*(fee+scal*.55*abs(i-j)/N);}Jl;Jv;}Ze Vy archEvery=32,archLen=5;Ze constexpr Za archStart=.29,archHeat=1.3;J5 arch(Ku,RNG&r,Za U4,Ul Jd=Uy(N)Zp Wr&&Uy(3)Lh)u=BADA[Uy(Wr)]Xa v=tableQ[u][Uy(32)]Vm;if(Uy(3)Lh&&nr[u]){v=u;u=invQ[v][Uy(Yz nr[v],5))]Wn b=Kk+1,c=Vv Zp b+2>c)Lk l=Yz b,1+Uy(archLen)),q=Yz N-c,1+Uy(archLen)Lg Uy(2))l=Ui[u]Zp Uy(2))q=Vx[v]Xa a=b-l,d=c+q;if(a<0||d>N)Lk lo0=Xi{b+1,J8-4,V0-5}),hi0=Yz{c-1,Qh+6,Vq+5}Lg hi0<lo0)Yc ll L=Um,R=Yn[d]-Yn[c],P=Us,Q=Yw[d]-Yw[c]Xa V1[d-1],i=a?Z3[a-1]:N,j=d==N?N:Z3[d],f=Z3[b],t=Z3[c-1];Zv add=Zl[i][f]+Zl[t][j]+Zl[Wd;Zv sub=Zl[i][x]+Zl[u][f]+Zl[t][v]+Zl[y][j]Vl temp=archHeat/U4;Za Zz=0;Pivot::Pick ans;Zb h=lo0;h<=hi0;h Hf k=Z3[h-1],z=Z3[h];Zv A=add+Zl[k][x]+Zl[y][z],B0=sub+Zl[k][z];V6 m;V2=a;Jh=b;m.j=c;Vz=d-1;Je=Zc(A&Xk-Zc(B0&Xk;Jg=Zc(A Jk-Zc(B0 Jk;Ki=(Yn[h]-Yn[b])*P-(Yw[h]-Yw[b])*L+(Yw[c]-Yw[h])*R-(Yn[c]-Yn[h])*Q;Za K3=coins[Kb&4095]*temp;Za raw=Je*Yh*Kf-Jg*2.e-6-Ki*Z2*Xw+K3;if(raw+Zw*w.Vs(m)<=Zz)Zf V6 p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;Z0 no=[]Wl{Yc}Xa X0=w.Vj(s,p,w.Vs(p),no)Zp X0==w.X6 Xs
Xf=w.Vj(s,p2,w.Vs(p2),no)Zp Xf==w.X6 Uw Xn=Ub,1,Z2)+K3-Zw*(X0+Xf)Zp Xn<=Zz||!Y1,p)||!Y1,p2))Zf Zz=Xn;ans={m,h,X0+Xf,Xn,Xn};Vd!ans.mid)Yc Pivot::apply(s,w,ans)Zp!w.Va)Ym Yp}Yq Drift{J1 lag[32]Yi;Zc at=0;Za ema=-1;Za observe(Yv,Zc n,Za goal,Zc Kn,Za target,Za Q3 Yb different=0,index=at++%n;Vu Jd=Up],v=Uf(i+1);different+=lag[index][u]!=v;lag[index][u]=v;Vd at<=n)Zd 1.;Za ratio=(different+.05*N)/(Kn+.05*N)Vl ref=(N*(1.-exp(-target*8192*n*.46/N))+.05*N)/(goal+.05*N)Vl rel=Ue ratio/ref,.35,2.5)Zp ema<0)ema=rel;ema+=.17*(rel-ema);Zd pow(ema,Q3);}}drift;Yd anneal(Zk,X7,Lj,Za heat=Uh,Za mu0=0.0 Y7 heat>.5&&N>=50)K1(Qm+s.G));Vh curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;V8 mode=1,Yy=4,bias=6;Vh factor=2.09,initprice=0.71,pEnd=0.747;scan=2;term=.6;Za qq=1./QG_EST;Jo=29000/(qq*100+.002);U2){xc[i]=0;Xd<N;++j)Ld[W3=Zc(Jo*(qq*sv(i,j)-.002*rv(i,j)));}Jo*=Xw;Vh live=0.874,kept=1.4,rho=.27,Kz=.05;Za ema=-1;Zc hist Yi;Vu)hist[Up]]=Uf(i+1);V8 chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Za&d:shock Qg u=(Zt(1048576)+.5)/1048576.;d=-log(-log(u));}weightR=.9;limitR=.5;pruneR=.7;scal=Un;layers=7;recovery=2.18;nextK=30;stepK=5;origin=.34;Vh grantW=0.76,gateW=1,radiusW=1.5;V8 freq=8;caution=.6;timeoutR=17;Vh lose=2.52;invK=stepK;if(invK&&N>=50)Uq Vl Xo=0;Vh ramp=lose*1.875,pivot=.018;V8 liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Ya<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP=5;conf=1.5;Q4=.06;rent=.05;Zh Yt adapt=N>=20,Xp=heat>0.5;if(Xp){Qk=Y3.slot=0;Wb(Vx,N,1);Wb(Ui,N,1);}Za Ve=0.001+38.0*Yz 0.01,Yh)Vl T0=adapt?Ve*(Xp?0.38:0.135):heat*estimateT0(s,X9,1)Vl Tend=adapt?Ve*0.055:T0*1e-4;Za U4=Uh/T0,adj=0.0;long Xz=0;Za Xx=Zs,invDur=Uh/Xi 1e-9,Z1-Xx);Ym long Uv=0,Vb=0;Zn Qr;Zo peak;Za K7=-Z8;Zc arcs=0 Zj Zh Z0&Qo:Kv)arcs+=Zc(Qo Yk);Zh Zv Zr=N<50?0u:(4*arcs<N?6:13);V8 fq=15-mode;if(Zr)initQ(Zr);Yt soft=Hj&&H3<=B;if(soft){Wb(Qr.U6,N,4);Qr.Wu s);Qr.U5=He Ye if(J8||Qh!=Hy)Qr.U5=Zq}Za control=Uh;Zc Wj=0;Vh extra=(Hj)?initialExtraPrice(s):0.0;Za Zw=0.0,Z2=Uh;Z0 closeWindows=[&](){soft=false Zp!Hk)Zd;Z0 p=Q1(Z3)Zp X3(p)&&Ut<=B)s.Wu p);Y5 s=K2;Hk=0;Ym}Vl nextMerge=.625;Za reflect=.45;constexpr Za sens=.92,goalTune=1.1,startLag=.28;Vy tau=15;Ze Pivot dual;RNG pivotRng(X9.s^0xabb195c18ULL)Zj;;Vb++Y7(Vb&255)Lh Qg t=Zs;tick=1+timeoutR+Zc(Vb>>10)Zp t>Z1)Xh Za Ud=(t-Xx)*invDur;Xo=Ud;if(soft&&Ud>=reflect&&Ud<.956&&!(Vb&16383)){reflect+=.25;mirror(s,Qr,Zr);K7=-1e20;Z0 invert=[](Z0 Qo Yb Q7 Yi;Wb(Q7,N,-1);Vu)if(Qo[i]>=0)Q7[Qo[i]]=i;copy_n(Q7,N,Qo);};invert(hist);Yj<Yz tau,drift.at);k++)invert(drift.lag[k]);Vd soft&&Ud>=archStart&&!(Vb&(archEvery-1)))Xd<Xi 1,256/archEvery);j++)Uv+=arch(s,Qr,X9,U4,Z2,Zw)Zp soft&&dual.mode&&Ud>=dual.Xx&&Ud<.982&&!(Vb&(dual.every-1))&&dual.drive(s,Qr,pivotRng,U4,Z2,Zw))++Uv;if(Hj&&Ud>=.08+U8.H0*.15)U8.update(s)Zp Hj&&!(Vb&16383))Kx.observe(s,Ud)Zp Hj Y7!Wz&&Ud>=net.Yr){K1(Yh);Jl;}net.save(s,Ud);Vd Hj&&Ud>=nextMerge&&Ud<.975&&!U0){nextMerge+=.085;Zo b=K2;Za f=Qq;net.solve(b,Z1,H2,Wz-960)Lg Qq>f+Wp&&Qq-s.F()+Zw*Hk>(Z2-1)*(K2.Y9-H3)*Xw){s=K2;if(soft){Hk=0;Qr.Wu s);}}Vd N>=20&&(Vb&16383)Lh Y7!Vb||(Vb&Vc==0)Jv;Vd Zr Y7(Vb&8191)Lh)updateCoalitions(s,X9)Zp Xp&&(Vb&4095)Lh Qg f=s.F(Lg f>K7){peak=s;K7=f;Vd(Vb&Vc==0){Y3.save(peak);K7=-Z8;}Vd(Vb&511)Lh Jd=Jf Vb>>8)%N);rerank(s,u);rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,Zr);fillQ((u+1)%N,Zr);Vd Xp)Z2=Uh+initprice*extra*Xi 0.0
,Uh-Ud/pEnd);Vi mu0>0.0)Z2=Uh+mu0*Xi 0.0,Uh-1.2*Ud);Vd soft Qg u=Ud/stopsoft;if(u>=Uh)closeWindows();Y5{if(Vb&&!Hk)++Wj;if(Vb&&(Vb&8191)Lh){control=Ue control*exp(.10*(CH*.18-Wj/32.0)),.04,4.0);Wj=0 Zp!Qr.U5&&(Vb Vm)Lh)Qr.adjust(s);}Zw=Ve*.075*.25*control*pow(2.0/.075,u*u);}Vd adapt&&Vb&&(Vb&8191)Lh Qg rate=(Uv-Xz)/8192.0;Za decay=Zr&&Xp?fade:0.01;Za target=factor*(Zr?1.2:Uh)*(Xp?0.019:0.003)*pow(decay,Ud*(1+curve*(1-Ud))*cooldown)Xa changes=0;Vu Yb&h=hist[Up]],v=Uf(i+1);changes+=h!=v;h=v;}Za goal=N*(1-exp(-kept*target*8192/N))Vl ratio=changes/(goal+.02)Zp Hj){ratio*=Kx.response;if(Ud>=startLag)ratio*=goalTune*drift.observe(s,tau,goal,changes,target,sens);Vd ema<0)ema=ratio;ema+=(ratio-ema)*rho;Za step=Ue-Kz*log(.025+live*ema+(1-live)*rate/(target+1e-6)),-.06,.06);adj=Ue adj+step,-1.8,Uh);Xz=Uv;}U4=Uh/(T0*pow(Tend/T0,Ud)*exp(adj));}Le=recovery/U4;V6 m;Za Wh=-1;if(Zr&&Vb%GRate==0 Y7!heatBath(Ju,U4,Z2,soft?Zw:0,Wh))Zf}Vi Zr&&(X9.s>>60)<(Zv)mode Y7!((X9.s&7)?braid(Ju,Yy,bias):four(Ju,Yy,bias)))Zf}Vi Zr&&Jf X9.s>>60))<mode+fq Y7 Wl(X9.s>>48&15)<chance Y7!fan(Ju,U4,Z2,Zw*Yz 10,Hk),Wh))Zf}Vi!quick(Ju))Zf}Vi!propose(Ju,Zr)Uw d=Ub,1,Z2)Zp soft Yb old=Qr.Vs(m)Vl Jp=Hw;Z0 rescue=[&](Za bump Y7 Xu||Xo<pivot)Zd;Za grant=Jp*(lose+Xo*Xo*ramp)Zp Xo>=origin+.01&&d+grant<=bump&&Jf X9.s>>34)&15)<freq Y7 d+grant+radiusW*scal<=bump)Zd;Z0 loss=[&]Y2{if(a<0||b>=N)Zd 0.;Zc V1[b]H6;Zd res[x]+bid[y]-(e&Xk*Kf*Yh+(e Jk*Ko;}Vl opt=Xi{loss(V2-1,Jh),loss(Vz,V2),loss(Jh-1,Vz+1)});grant=gateW*grant+grantW*opt;Vd d+grant>bump&&Y1,m)){W6=Xo>=origin?layers:0;if(Lf(s,Qr,m,d+Jp,Z2,Zw,W6)){++Uv Zp!Hk)Ym}}}Zp d+Jp+Zw*old<=0){rescue(0);Zf}Z0 U7=Xv x){Zd d+Jp<=Zw*x;}Xa Xn=Qr.Vj(s,m,old,U7)Zp Xn==Zn::X6||U7(Xn)Y7!Xu&&Xo>=pivot Yb z0=Z3[V2],z1=Z3[Jh]Xa pay=Qr.U5?0:Qr.Xb[V2]*Qr.Xc(z0,V2+Vz+1-Jh)+Qr.Xb[Jh]*Qr.Xc(z1,V2);rescue(Zw*(pay-old));}Zf Vd!(Xu==2?fourPrec(W1:Xu?K0(W1:Y1,m))Y7!Xu&&Zc(X9.s>>50&15)<liftR&&lift(s,m,Qr,Jp,Z2,Zw,X9)){Uv++Zp!Hk)Ym}Zf Vd!Xu)turn(s,Qr,m,Xn);Y5{Vn;Qr.update(s,m,Xn);}}Y5{if(d<0&&d+(Hw)<=0)Zf if(!Q5(W1)Zf Vn;}Uv++Zp!Hk&&(d>0||soft||Z2!=Uh)&&H3<=B)Ym}closeWindows();Ym Wr=0;}Ze uint16_t J2 Yi Yi;Vg Vk=0;Yd buildNetEdges(Y7!Wz){Vk=0;Zd;}U2)memset(J2[i],0,sizeof(uint16_t)*N)Y0 r=0;r<Wz;++r){Zh X4*Qo=net.p[r];Yj+1<Hm)J2[Qo[k]][Qo[W0]++;}Vk=Wz;}Li J3 Y2{if(a<0||b<0||a>=N||b>=N||!Vk)Zd 0.0;Zd Yz Uh,Za(J2[a][b])/Vk);}Yq Band{using U64=Zu;Yq Kh{U64 a,b;Kh operator&(Kh x)J7{a&x.a,b&x.b};}Kh operator|(Kh x)J7{a|x.a,b|x.b};}Ys mark(Zc k){(k<64?a:b)|=Qa(k&63);}Ys del(Zc k){(k<64?a:b)&=~(Qa(k&63))Wn Wt()J7 a?Xl(a):64+Xl(b)Wn pop(Y7 a Yb i=Xl(a);a&=a-1;Zd i Wn i=Xl(b)+64;b&=b-1;Zd i;}Yt has(Zc k)J7((k<64?a:b)>>(k&63))&1 Wn Yu()J7 __builtin_popcountll(a)+__builtin_popcountll(b);}operator Yt()J7 a||b;}};Ze Kh Y6(Zc i){Zd{i<64?(Qa i)-1:Hg,i<=64?0ULL:(Qa(i-64))-1};}Ze Vy M=128,H=1<<16,W=1024,K=24;Yq Job{Zc at,to,early,late,Q6,Xz,Uu,Z1;ll o,p;Kh V5,pref;};Yq Line{Kh rem,due;Zc tm,Xz;Zv hash;Za Xm;};Yq Ed{Za raw,f;Zv code;Zc src;J1 Q9;};Yq Back{J1 father,Q9;}Xa Yy=244,degree=15,Jq=112,cap=6;Za W7=1.;Za fee=0.188,noise=.044,alpha0=.24,disp=.12;Zc cutbin[W*(K+8)]Vl margin=.11,bins=126;Za noise0[4096]Vl wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Yi={}Xa tries=5,land=2;Za breadth=1.04,capRange=.6,wide=1.4;Hp>select(Yv,X7 Yb n=Yz{N,126,Jq/2+Zt(Jq)}Lg Qc>=chance Yb Xx=Zt(N-n+1)Zp Zt(5)Lh)Xx=Zt(2)?0:N-n;Wb(brk,N,1);Zd{Xx,Xx+n}Wn Yu=Yz land,(n+10)/11)Vl K8=Un,cash Yi,Kg Yi;Zc Kp Yi
,center[2]Xa X0=N,Xf Qx i=1;i<N;i Hf a=Up-1],b=Up]Vl ev=sv(Ql*Yh-.002*rv(Ql;cash[i]=(ev-grip*(res[a]+bid[b]))/K8+mix*(Vk?J3(Ql:U8.strength(Ql);Kp[i-1]=i;}cash[0]=.5;Za g=1.e6;Zc Wt=Zt(N),Xt=Zt(N)Y0 r=0;r<tries;r Hf i=1+Zt(Hy),a=Up-1]Xa num=Yz Jz[a],14)Zp!num Xs u=X5[a][Zt(num)]Xa j=Kk Zp!j||abs(j-i)<n/6||abs(j-i)>capRange*N Uw b=cash[i]+cash[j]+(res[a]+bid[u]-sv(a,u)*Yh+.002*rv(a,u))/K8;if(b<g)Wt=i,Xt=j,g=b;}center[0]=Wt;center[1]=Xt;Za fuzz=wobble*(.5+Qc)Vl w=wide*Yz N,Xi n,Zc(n*(1+Qc))))Y0 i=1;i<N;++i Yb d=N;Xd<Yu;j++)d=Yz d,abs(i-center[j]))Vl z=(d*Yu-.42*n)/w;Za near=z;Kg[i]=near+breadth*cash[i]-fuzz*shock[X8 Vm];brk[i-1]=0;}J0(Kp,Kp+n-1,Kp+Hy,[&]Y2{Zd Kg[a]<Kg[b];});Yj<n-1;k Hf i=Kp[k];X0=Yz i,X0);Xf=Xi i,Xf);brk[i-1]=1;}X0=H2,X0-1);Xf=Yz N,Xf+1)Zp X0<n/6)X0=0;if(N-Xf<n/6)Xf=N;Zd{X0,Xf}Wn saved=0;Zc K9=0,tab[H]={},loc[H],own Yi,Ja[M],Uj;Zv Wg[M]Vl Xm[M][M],share[M],Q4[M],Wi,K8;ll po[M],pp[M]Xa pi[M];Job Q9[M];Ed pool[W*(K+8)];Line Xy[W],after[W];Back route[M][W];Band(){RNG gen(212733)Zj Z0&x:Wg)x=gen.Yr();}Za w Y2 Zh{Zi e=Zl[a][b];Zd(e&Xk*Wi-(e Jk*Ko;}Ys prepare(Yv,X7,Zc l,Zc r,Yt Kw){K8=Un;Wi=Yh*Kf;Zc m=0;Wb(own,N,-1)Y0 i=l;i<r;Yb j=i+1;Y4 j<r&&!brk[j-1])++j;Job&z=Q9[m++];z.at=i;z.to=j;i=j;}Uj=m;if(Kw)reverse(Q9,Q9+m);po[0]=pp[0]=pi[0]=0;Ya<m;i++Kj&z=Q9[i]Xa a=z.at,b=z.to;Zc low=0,K7=N;Wm Jd=X2;own[u]=i;low=Xi low,J8-k+a);K7=Yz K7,Qh-k+a);}z.Uu=b-a;z.early=Kw?r-K7-z.Uu:low-l;z.late=Kw?r-low-z.Uu:K7-l;z.o=Um;z.p=Us Zp Kw)Qf(z.o,z.p);z.Q6=Z3[Kw?b-1:a];z.Xz=Z3[Kw?a:b-1];po[i+1]=po[i]+z.o;pp[i+1]=pp[i]+z.p;pi[i+1]=pi[i]+z.Uu;Ja[i]=i;}sort(Ja,Ja+m,Xv i,Zc j){Zd Q9[i].late<Q9[j].late;});Ya<m;i++)Q9[Ja[i]].Z1=i;Zc Vs=l?Z3[l-1]:N,Yr=r<N?Z3[r]:N;Q9[m].Xz=Kw?Yr:Vs;Q9[m].Q6=Kw?Vs:Yr;Z0 arc=[&]Y2{Zd Kw?w(b,a):w(Ql;}Y0 Ua<=m;a++Jd=Q9[a].Xz,b=a==m?0:a+1,v=Q9[b].Q6;Za z=arc(J9;Q4[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(Kw?bid[u]-res[v]:res[u]-bid[v]))+alpha0*(Kw?bid[u]:res[u]));}Ya<=m;i++){Job&d=Q9[i];d.pref={};d.V5={}Zp i<m)V7=d.at;k<d.to;k Hf v=X2 Y0 a:(Kw?Kv[v]:V5[v])Lm own[a]>=0&&own[a]!=i)d.V5.mark(own[a]);}Za Qe[K]Xa nn=0,ind[K]Xa k=i==m?0:i+1;Xd<=m;j++Qg Vj=arc(d.Xz,Q9[j].Q6)-Q4[j]+share[j?j-1:m]-share[i];Xm[W3=Vj/K8;if(Vk&&j!=m&&j!=i&&j!=k Qg ns=Kw?J3(Q9[j].Q6,d.Xz):J3(d.Xz,Q9[j].Q6)Zp ns>0.01)Vj+=0.12*K8*ns;Vd j==m||j==i||j==k Uw z=Vj-disp*K8*(.014*abs(pi[k]-pi[j])+.2*Yz 4,Xi{0,Q9[j].early-pi[k],pi[k]-Q9[j].late}))Lg nn==degree&&Qe[nn-1]>=z Xs t=Yz nn,degree-1);Y4 t&&Qe[t-1]<z)Qe[t]=Qe[t-1],ind[t]=ind[t-1],--t;Qe[t]=z;ind[t]=j;nn=Yz nn+1,degree);}Xd<nn;j++)d.pref.mark(ind[j]);}}Ys scan(Zk,X7,Zc l,Zc r,Yt Kw,Za K6){prepare(s,X9,l,r,Kw)Xa m=Uj;Line*x=Xy,*y=after;x[0]={Y6(m),Y6(m),0,m,0,0}Xa n=1,Zz=-1,ix=0;Za K7=1.e-12,low=-1.;Zc owner=0,id0=-1;Za ev=fee*K8*(.4+1.2*Qc),eta=noise*K8*1.7*Qc Vl inv=W7*Xw/K8;ev/=K8;eta/=K8;Ya<4096;i++)noise0[i]=eta*shock[X8 Vm];Yj<m&&n;k++Y7!(k&3)&&Zs>K6)Xh Zc num=0;K9++Xa counts[256]={}Vl floor=low-margin;Kh suffix={~Y6(k+1).a&Y6(m).a,~Y6(k+1).b&Y6(m).b}Y0 j=0;j<n;j++Kj&t=x[j];Kh a=t.rem;Zc w=Ja[t.due.Wt()],expires=Q9[w].late,at=t.tm;if(expires<at Xs v=t.Xz;Kh heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Xa gaps=heads.Yu();Kh Kq=(heads|Q9[v].pref)&a;Zc base=heads.Wt(Lg base+1<m&&a.has(base+1))Kq.mark(base+1)Zp expires==at)Kq={},Kq.mark(w);Y4 Kq Yb i=Kq.pop();Z0&z=Q9[i]Zp z.early>at||z.late<at||(i!=w&&expires<at+z.Uu)||(z.V5&a)Xs g=gaps+Zc(i&&a.has(i-1))+Zc(a.has(i+1))-1;if(g>cap)Zf ll C=0;if(i!=base
){Kh b=a&Y6(i);Y4 b Jd=b.Wt()Xa e;if(u<64){U64 Q0=(~b.a)&(Hg<<u)Zp Q0){e=Xl(Q0);b.a&=(Hg<<e)Lo{e=64;b.a=0;}}Y5{U64 Q0=(~b.b)&(Hg<<(u-64));e=64+Xl(Q0);b.b&=(Hg<<(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Za d=t.Xm+Xm[v][i]-C*inv;Kh tail=a;tail.del(i)Zp tail.a==suffix.a&&tail.b==suffix.b Qg Y9=d+Xm[i][W0 Zp Y9>K7)K7=Y9,Zz=k,owner=j,id0=i;}Zv h=t.hash^Wg[i]Xa b=(h+Wg[i]*13585u)Hx;Za fit=d-ev*g+noise0[X8&4095]Zp fit<floor&&n>Yy/2&&h!=0 Xs e;if(tab[b]==K9&&pool[loc[b]].code==h&&pool[loc[b]].Q9==i){e=loc[b]Zp d<=pool[e].raw)Zf counts[cutbin[e]]--Lo tab[b]=K9,loc[b]=e=num++Xa bin=84+Zc(Ue(fit-low)*bins,-84.,171.));counts[bin]++;cutbin[e]=bin;pool[e]={d,fit,h,j,(J1)i};}}Zc cap=Yy,Ha=255;Y4 Ha>0&&cap>counts[Ha])cap-=counts[Ha--]Zp num>=Yy)low+=(Ha-84)/bins;Y5 low=Xi-2.5,low-.2);n Qx Ua<num&&n<Yy;a Hf b=cutbin[a]Zp b<Ha||(b==Ha&&--cap<0)Xs j=n++;Z0&c=pool[a]Xa i=c.Q9;Z0&z=Q9[i];Z0&t=y[j];t=x[c.src];route[k][j]={(J1)c.src,(J1)i};t.Xm=c.raw;t.rem.del(i);t.due.del(z.Z1);t.tm+=z.Uu;t.Xz=i;t.hash=c.code;}Qf(x,y)Zp Wz&&n&&k%13==9){Xd<Yz n,6);j Hf h=(j*n+n/2)/Yz n,6);Z0&t=x[h]Zp t.rem.a==suffix.a&&t.rem.b==suffix.b)Zf Z0*p=net.p[Wz-1-(saved++%Yz Wz,1536))];Vt,N,p)Xa We=Kw?r-t.tm:l+t.tm;Zb b=k;b>=0;b--Kj z=route[b][h];Z0&c=Q9[z.Q9];h=z.father Zp!Kw)We-=c.Uu;Vt+c.at,c.Uu,p+We)Zp Kw)We+=c.Uu;}We=Kw?l:l+t.tm;Zb Ka<m;b Hf a=Kw?m-1-b:b;if(t.rem.has(a)Kj&c=Q9[a];Vt+c.at,c.Uu,p+We);We+=c.Uu;}}}}Vd Zz>=0 Yb ids[M];ids[Zz]=id0;ix=owner;V7=Zz-1;k>=0;k--Kj z=route[k][ix];ids[k]=z.Q9;ix=z.father;}Z0 p=Z3;Zc a=Kw?r-pi[Zz+1]:l;Yj<=Zz;k++Kj&z=Q9[ids[Kw?Zz-k:k]]Y0 j=z.at;j<z.to;j++)p[a++]=Z3[j];Vd!X3(p))Zd;if(Ut>B)W7=Yz 32.,W7*1.35);Y5{W7=Xi 1.,W7*.91)Zp scoreF(p)>s.F()+1.e-12)s.Wu p),Ym}}}Ys apply(Zk,X7,Za K6){Y4 Zs<K6 Kj[l,r]=select(s,X9)Xa a=r-l;scan(s,X9,l,l+a,Zt(2),K6)Zp saved>=768&&Zs<K6){net.solve(s,K6,H2,Wz-1536));saved=0;}}}};Yd polish(Zk,Lj){Z7>firstSucc(N),lastPred(N);Yt Hb=He Y4 Hb&&Zs<Z1){Hb=Zq Zb Ua<N&&Zs<Z1;a++)Zb Uu=1;Uu<=4;Uu++)Zb dir=0;dir<2;dir++)Zb d=1;d<N;d++){V6 m;Xu=0;if(dir==0){V2=a;Jh=a+Uu;Vz=Jh+d-1 Lo{Jh=a;Vz=a+Uu-1;V2=a-d;Vd V2<0||Vz>=N||Jh>Vz)Xh Wo Zp Ub,1)>Wp&&Q5(W1){Vn;Hb=He}Vd Zs>=Z1)Xh U2 Yb fs=N,lp=-1;Zb v:Kv[Up]])fs=Yz fs,Vv)Y0 u:V5[Up]])lp=Xi lp,Kk);firstSucc[i]=fs;lastPred[i]=lp;}Zb Ua+2<N&&Zs<Z1;++a Yb x=Z3[a],cMax=Yz{Hy,hi[x],firstSucc[a]-1})Y0 c=a+2;c<=cMax;++c Yb y=Z3[c]Zp lo[y]>a||lastPred[c]>=a)Zf V6 m{};Xu=1;V2=a;Jh=-1;Vz=c;deltaSwap(W1 Zp Ub,1)>Wp&&feasibleSwap(W1){Vn;Hb=He Xh}}}}Ym}Yd Qi(Zo&W8,Qt&Wf){Zo W9;W9.Wu Wf);Yt improves=W8.Y9>B?W9.Y9<W8.Y9:W9.Y9<=B&&W9.F()>W8.F()+Wp;if(improves&&X3(Wf)){W8=Ln(W9);Yx(W8);}}Yd mergeChains(Zk,X7,Zc X0,Zc Xf,Za Hc){Yq Chain{Z7>jobs,required;Zg<ll>U9{0};}Uk[2];Z7>color(N,-1),Qe(N,0)Xa X1=0;V8 run=1+Zt(6)Y0 k=X0;k<Xf;Yb K6=Yz Xf,k+1+Zt(run))Zj;k<K6;++k H1=X2;Chain&c=Uk[X1];color[v]=X1;c Qb.Kt;Qe[v]=Zc(c Qb Yk);c.U9.Zm c.U9.Hh+Ji);}X1^=1;Vd Uk[1]Qb.Xq)Zd;Zb d=0;d<2;++d)Zb v:Uk[d]Qb Yb need Qx u:V5[v]Lm color[u]==1-d)need=Xi need,Qe[u]);Uk[d].required.Zm need);}V8 n0=Uk[0]Qb Yk,n1=Uk[1]Qb Yk,stride=2*(n1+1);Vh Xj=-1e100;Zg<Za>dp((n0+1)*stride,Xj);Zg<Zv char>Qs(dp Yk,0);V8 Vs=Uf(X0-1),after=Uf(Xf);Vh gainWeight=Qm+s.G);Z0 arc=Xv u,W2 gainWeight*sv(J9 Ur(J9;};dp[0]=dp[1]=0;Ya<=n0;++i)Xd<=n1;++j Yb Wa=i*stride+2*j,k=X0+i+j;if(dp[Wa]==Xj&&dp[Wa+1]==Xj Xs prev0=i?Uk[0]Qb[i-1]:Vs,prev1=j?Uk[1]Qb[j-1]:Vs;ll ctx=L0+Yn[X0]+Uk[0].U9[i]+Uk[1].U9[j]Y0 d=0;d<2;++d Yb h=d?j:i,other=d?i:j;Zh Chain&c=Uk[
d]Zp h==Zc(c Qb Yk)||c.required[h]>other Xs v=c Qb[h]Zp k<V0||k>Vq Uw f0=dp[Wa]+arc(prev0,v),f1=dp[Wa+1]+arc(prev1,v)Xa dest=d?Wa+3:Wa+stride;dp[Ll=Xi f0,f1)-Hc*Za(ctx*V9)/B;Qs[Ll=f1>f0;}}Zc i=n0,j=n1,off=i*stride+2*j;Zc d=dp[off+1]+arc(Uk[1]Qb.Hh,after)>dp[off]+arc(Uk[0]Qb.Hh,after);Z7>p=Z3;V7=Xf-1;k>=X0;--k Yb Q7=Qs[i*stride+2*j+d];Hl=d?Uk[1]Qb[--j]:Uk[0]Qb[--i];d=Q7;}Qi(s,p);}Yd Hd(Zk,X7,Zc Yy,Zc maxRun,Za Hc,Lj){Yq Unit{Zc begin,end,earliest,latest;ll U9,Z2;};Zg<Unit>Uj;Z7>owner(N)V4 Yb b=Yz N,a+1+Zt(maxRun));Unit u{a,b,0,N,Um,Us}Y0 h=a;h<b;++h H1=Z3[h];owner[v]=Uj Yk;u.earliest=Xi u.earliest,V0-(h-a));u.latest=Yz u.latest,Vq-(h-a));}Uj.Zm u);a=b;}V8 n=Uj Yk;Yy=Yz Yy,n);V8 masks=1<<(Yy-1),Jq=2*Yy,Ws=masks*Jq;Vh Xj=-1e100;Z7>needed(n*Yy,0)Y0 Xy=0;Xy<n;++Xy)Zb t=0;t<Yy&&Xy+t<n;++t){Zh Unit&u=Uj[Xy+t]Y0 h=u.begin;h<u.end;++h)Zb p:V5[Z3[h]]Yb idx=owner[p]Zp idx>=Xy&&idx!=Xy+t)needed[Xy*Yy+t]|=1<<(idx-Xy);}}Vh Wi=Qm+s.G);Zg<Za>link(n*(4*Yy+1))Y0 Ua<n;++a)Zb b=H2,a-2*Yy);b<Yz n,a+2*Yy+1);++b Yb x=Z3[Uj[a].end-1],y=Z3[Uj[b].begin];link[a*(4*Yy+1)+2*Yy+b-a]=Wi*sv(x,y)Ur(x,y);}Zg<Za>dp(Ws,Xj),Yr(Ws);Zg<Zv J1>back((n+1)*Ws);Z7>Yu(masks),advance(1<<Yy)Y0 m=1;m<masks;++m)Yu[m]=Yu[m>>1]+(m&1)Y0 m=1;m<(1<<Yy);++m)advance[m]=(m&1)?1+advance[m>>1]:0;dp[Yy-1]Qx Jb=0;Jb<n;++Jb Y7(Jb&7)Lh&&Zs>=Z1)Zd;fill(Yr.Yl,Yr.Qj,Xj)Y0 m=0;m<masks;++m Yb Xy=Jb-Yu[m]Zp Xy<0||Xy>=n Xs Jc=m<<1;if(n-Xy<Yy&&(Jc>>(n-Xy))Xs We=Uj[Xy].begin;ll ctx=L0+Yn[We]Y0 Q0=Jc;Q0;Q0&=Q0-1){Zh Z0&u=Uj[Xy+Uo(Q0)];We+=u.end-u.begin;ctx+=u.U9 Wn Jr=((1<<Yz Yy,n-Xy))-1)&~Jc Zj;Jr;Jr&=Jr-1 Yb t=Uo(Jr),b=Xy+t Zp(needed[Xy*Yy+t]&~Jc)||We<Uj[b].earliest||We>Uj[b].latest Xs combined=Jc|(1<<t),Q8=advance[combined],dest=(combined>>(Q8+1))*Jq+Yy+t-Q8;Za Zz=Xj;Zc Q4 Qx z=0;z<Jq;++z Qg Kg=dp[m*Jq+z]Zp Kg==Xj Xs a=Xy+z-Yy;if(a>=0)Kg+=link[a*(4*Yy+1)+2*Yy+b-a]Zp Kg>Zz){Zz=Kg;Q4=m*Jq+z;}Vd Zz==Xj)Zf Zz-=Hc*Za(ctx*Uj[b].Z2)/B;if(Zz>Yr[Ll){Yr[Ll=Zz;back[(Jb+1)*Ws+Ll=Q4;}}}dp.Qf(Yr)Wn z=max_element(dp.Yl,dp.Yl+Jq)-dp.Yl Zp dp[z]==Xj)Zd;Z7>p(N)Xa end=N;Zb Jb=n;Jb>0;--Jb Yb Xy=Jb-Yu[z/Jq],idx=Xy+z%Jq-Yy;Zh Z0&u=Uj[idx];end-=u.end-u.begin;copy(Z3.Yl+u.begin,Z3.Yl+u.end,p.Yl+end);z=back[Jb*Ws+z];}Qi(s,p);}Yd exactBudget(Zk Y7 N>18||H3<=B)Zd;V8 size=1<<N;Zg<ll>ctx(size,L0),Zz(size,B+1);Zg<Zv char>Qs(size);Z7>need(N,0);Ww)Zb p:V5[v])need[v]|=1<<p;Zz[0]Qx Vo=0;Vo<size;++Vo Y7 Vo)ctx[Vo]=ctx[Vo&(Vo-1)]+O[Uo(Vo)]Zp Zz[Vo]>B Xs We=__builtin_popcount(Vo)Y0 X0=(size-1)^Vo;X0;X0&=X0-1 H1=Uo(X0)Zp(need[v]&~Vo)||We<V0||We>Vq)Zf ll Y9=Zz[Vo]+ctx[Vo]*V9+Ji*POUT[v]Xa dest=Vo|(1<<v)Zp Y9<Zz[Ll){Zz[Ll=Y9;Qs[Ll=v;}}Vd Zz.Hh<=B){Z7>p(N)Xa Vo=size-1;V7=Hy;k>=0;--k){Hl=Qs[Vo];Vo^=1<<Hl;}s.Wu p);Ym}}J5 smallSearch(Zk,Lj){Z7>Wf(N),need(N);Ww)Qy)need[v]|=1<<u;Zv visits=0;Yt stopped=Zq Z0 dfs=[&](Z0&&self,Zc k,Zc Vo,ll ctx,ll Y9,Za g,Za e)->Ys{if((++visits&4095)Lh&&Zs>=Z1)stopped=He if(stopped||Y9>B)Zd;if(k==N Qg f=logq(g)-Za(Y9)/B-0.002*e;if(f>Qq){s.Wu Wf);Ym}Zd;}Ww Lm!(Vo&(1<<v))&&Vq<k)Zd;Ww Y7(Vo&(1<<v))||(need[v]&~Vo)||V0>k Xs Xz=k?Wf[k-1]:-1;Wf[k]=v;self(self,k+1,Vo|(1<<v),ctx+Ji,Y9+V9*ctx+POUT[v]*Ji,g+sv(Xz,v),e+rv(Xz,v));}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;}Yd exactWindowDP(Zk,Lj Y7 Zs>=Z1)Zd;Zg<Z7>>C(N+1);Zg<ll>forcedO(N+1,L0)Xa maxC=0;Yj<=Hm){Ww Y7 Vq<k)forcedO[k]+=Ji;Vi V0<k&&Vq>=k)C[k].Kt;}maxC=Xi maxC,Wl C[k]Yk)Zp maxC>20)Zd;}Zg<Z7>>bitOf(N+1,Z7>(N,-1));Yj<=Hm)Zb Ka<Wl C[k]Yk;++b)Ho[C[k][b]]=b;Z0 solveLinear=[&](Za Wi,Za Z2
)->Z7>{Yq St{Zi Vo;X4 Xz;Za Kg;Zc Qs;};Zg<Zg<pair<X4,X4>>>K5(N+1);Zg<Zg<St>>lay(2);lay[0].Zm{0u,-1,0.0,-1});Vy HSIZE=1<<20,MAX_ST=24000;Zg<Zu>hkey(HSIZE,Hg);Z7>hval(HSIZE,-1),touched;touched.reserve(16384);Yj<Hm Y7(k&7)Lh&&Zs>=Z1)Zd{}Xa mustBitMask=0,Js=-1;Z7>elig;Ww)if(V0<=k&&Vq>=k){elig.Kt Zp Vq==k Y7 Ho[v]>=0)mustBitMask|=1<<Ho[v];Y5 Js=v;}}Zc szK=Wl C[k]Yk,nextBit[22]Y0 Ka<szK;++b)nextBit[b]=bitOf[W0[C[k][b]];Yq EI{Zc v,ob,nb;Zi preq;};Zg<EI>einf;Zb v:elig){Yt blk=Zq Zi preq Qx u:V5[v]Y7 Qh<k Xs bu=Ho[u]Zp bu>=0)preq|=1u<<bu;Y5{blk=He Xh}Vd!blk)einf.Zm{v,Ho[v],bitOf[W0[v],preq});}Z0&curL=lay[k&1];Z0&Jt=lay[!(k&1)];Jt.clear()Y0 We:touched){hkey[We]=Hg;hval[We]=-1;}touched.clear()Y0 si=0;si<Wl curL Yk;++si){Zh St&st=curL[si];Zi missM=Ks mustBitMask&~st.Vo;Zc nMiss=__builtin_popcount(missM)+(Js>=0?1:0)Zp nMiss>1)Zf ll ctx=forcedO[k];Zi mm=st.Vo,proj=0;Y4 mm Yb b=Uo(mm);mm&=mm-1;ctx+=O[C[k][b]]Xa nb=nextBit[b]Zp nb>=0)proj|=1u<<nb;}for(Zh Z0&ei:einf H1=ei.v;if(ei.ob>=0&&((st.Vo>>ei.ob)&1u))Zf if(nMiss==1 Y7 Js>=0 Y7 v!=Js)Zf}Vi ei.ob<0||!((missM>>ei.ob)&1u))Zf Vd(ei.preq&~st.Vo)!=0)Zf Zi nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Vl lk=st.Xz>=0?(Wi*sv(st.Xz,v)Ur(st.Xz,v)):0.0;Za nv=st.Kg+lk-Z2*Za(ctx*V9+Ji*POUT[v])*Xw;Zu Wg=((Zu)nm<<10)|(Zu)(v+1)Xa h=Jf Wg*0x9e3779b97f4a7c15ULL)>>(64-20));Y4 hkey[h]!=Hg&&hkey[h]!=Wg)h=(h+1)&(HSIZE-1)Zp hkey[h]==Hg){hkey[h]=Wg;hval[h]=Wl Jt Yk;touched.Zm h);Jt.Zm{nm,(X4)v,nv,si})Lo{Zc ix=hval[h]Zp nv>Jt[ix].Kg){Jt[ix].Kg=nv;Jt[ix].Qs=si;}}}Vd Jt.Xq)Zd{}Zp Jt Yk>MAX_ST){J0(Jt.Yl,Jt.Yl+MAX_ST,Jt.Qj,[](Zh St&a,Zh St&b){Zd a.Kg>b.Kg;});Jt.U3(MAX_ST);}K5[W0.reserve(Jt Yk)Zj Z0&v:Jt)K5[W0.emplace_back(v.Xz,v.Qs);}Z0&fin=lay[N&1]Zp fin.Xq)Zd{}Xa bi Qx i=1;i<Wl fin Yk;++i)if(fin[i].Kg>fin[bi].Kg)bi=i;Z7>ord(N)Xa ci=bi;V7=N;k>=1;--k){ord[k-1]=K5[k][ci].Wt;ci=K5[k][ci].Xt;}Zd ord;}Vl Z2=Uh;Zb it=0;it<5&&Zs<Z1;++it Qg Wi=Qm+(U0?s.G:K2.G));Z0 p=solveLinear(Wi,Z2)Zp p.Xq)Xh ll c=Ut Vl prevBest=Qq;Qi(s,p)Zp c>B)Z2=Yz 1e6,Z2*2.5+0.5);Vi Z2>Uh)Z2=Xi Uh,0.5*(Uh+Z2));Vi it>=1&&fabs(Qq-prevBest)<Wp)Xh}}Zc main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Vh TL=atof(envs("ROUTE_TL","4.75"));RNG X9(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);readAll();N=Wl Xr;L0=Xr;B=Xr;Qv.U3(N);O.U3(N);PIN.U3(N);POUT.U3(N);Qsum=0;Vu){Qv[i]=readReal();O[i]=Xr;PIN[i]=Xr;POUT[i]=Xr;Qsum+=Qv[i];anchorCost+=PIN[i]*L0+O[i]*POUT[i];}SR.assign(Zx)N*N,0)Kc<Zx)N*N;i++)SR[i]=Yz readMilli(),100000u)Kc<Zx)N*N;i++)SR[i]|=Yz readMilli(),1000u)<<17;Zc M=Wl Xr;Kv.Wx,{});V5.Wx,{})Y0 e=0;e<M;e++Jd=Wl Xr-1,v=Wl Xr-1;Kv[u].Kt;V5[v].Zm u);}lo.U3(N);hi.U3(N);Vu){lo[i]=Wl Xr-1;hi[i]=Wl Xr-1;}U=Qsum+100.0*(Hy);Xw=Uh/(Za)B;propagateWindows();Vu)data0[i]={Zc(O[i]),Zc(PIN[i]),X4(lo[i]),X4(hi[i])}Vl maxRowS Qx Ua<N;a++Qg m Qx Ka<N;b++)m=Xi m,sv(Ql);maxRowS+=m;}QG_EST=Xi Uh,Qsum+0.7*maxRowS);toll=.15;slotPrices();K1(Uh/QG_EST);Ux;Zg<pair<string,Z7>>>Q2;Z7>edf=Kr[](Zc,W2 Vr(v);}Lg edf.Xq||!X3(edf)){Vw none(N,0);edf.clear();edfFrom(none,0,&edf);}Q2.Zm{"edf",edf}Lg N>1)Q2.Zm{"sidney",Q1(sidneyOrder(Yz TL*0.14,Zs+0.55)))}Lg N>1)Q2.Zm{"nn",Kr[](Zc Xz,W2 Xz<0?1e-9*Vr(v):wEdge(Xz,v);})})Vl Qp=0;if(N>1&&N<=600)Q2.Zm{"cc",Q1(cycleCoverPath(Qp))}Lg N>10)jointSeeds(Q2,X9,TL*0.13);Zo Jj;Yt have=Zq Za bestSeedF=-Z8;ll Wc=numeric_limits<ll>::Xi)Zj Z0&[name,p]:Q2 Y7!X3(p))Zf ll c=Ut Vl f=scoreF(p);Yt better=!have||(c<=B&&(Wc>B||
f>bestSeedF))||(c>B&&Wc>B&&c<Wc)Zp better){Jj.Wu p);have=He bestSeedF=f;Wc=c;}Vd!have Y7!X3(edf))Zd 1;Jj.Wu edf);}Yx(Jj);Yt exact=N<=10&&smallSearch(Jj,TL*0.8)Zp N>=2&&!exact){exactBudget(Jj);exactWindowDP(Jj,Yz TL*0.25,Zs+0.45)Lg Jj.Y9>B){Hd(Jj,X9,7,1,1e10,TL*0.2)Y0 Jm=0;Jm<8&&Jj.Y9>B&&Zs<TL*0.18;++Jm)mergeChains(Jj,X9,0,N,1e6)Y0 restart=0;Jj.Y9>B&&Zs<TL*0.96;++restart){Zo attempt=Jj;if(restart%3==1){Zh Z0&p=Q2[Zt(Q2 Yk)].Xt;if(X3(p))attempt.Wu p);}budgetPhase(attempt,X9,Yz TL*0.96,Zs+TL*0.065)Lg attempt.Y9<Jj.Y9)Jj=Ln(attempt)Zp Jj.Y9>B)Hd(Jj,X9,7,1+Zt(5),1e10,TL*0.96);}}Yx(Jj);{Zc mobility=0;U2)mobility+=hi[i]-lo[i]Vl cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;anneal(Jj,X9,TL*(N<50?.962:cutoff),.7);Jj=U0?Jj:K2;if(N>=50&&!U0 Qg tm=Zs Zp Wz)net.solve(Jj,Yz TL*.945,tm+TL*0.05));buildNetEdges();Ze Band w;w.apply(Jj,X9,TL*.971)Zp Wz&&w.saved&&Zs<TL*.990){Jj=K2;net.solve(Jj,Yz TL*.992,Zs+TL*0.021),H2,Wz-1536));}}}Zo s=U0?Jj:K2;polish(s,TL*0.994)Zp!U0&&Zs<TL){s=K2;polish(s,TL);}}Qt&out=U0?Jj.p:K2.p;string buf Qd){buf+=to_string(out[mirrored?Hy-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;}
