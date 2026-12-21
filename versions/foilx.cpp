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
#define Zn unsigned
#define Zo WindowPenalty
#define Zp State
#define Zq false;
#define Zr ;if(
#define Zs shortlist
#define Zt rng.range
#define Zu uint64_t
#define Zv elapsed()
#define Zw pressure
#define Zx (size_t
#define Zy size_t
#define Zz s.p
#define Z0 best
#define Z1 range
#define Z2 deadline
#define Z3 price
#define Z4 auto
#define Z5 [505]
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
#define Yg s.invQG
#define Yh Zk,Zh Move&m
#define Yi s.pos
#define Yj offerBest(s);
#define Yk Zb k=0;k
#define Yl .size()
#define Ym begin()
#define Yn s.PO
#define Yo Zb u=0;u<N;
#define Yp struct
#define Yq offerBest
#define Yr bool
#define Ys Zd true;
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
#define Y3 else
#define Y4 recent
#define Y5 while(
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
#define Xu Zz[k]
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
#define Vk Y3 if(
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
#define Vy accepted
#define Vz Yi[v]
#define V0 m.c
#define V1 Zg<char>
#define V2 coalFwd
#define V3 constexpr Zc
#define V4 m.a
#define V5 lo[v]
#define V6 x=Zz[a],y=Zz
#define V7 clamp(
#define V8 Z9 v++)if
#define V9 Move
#define Ua Zh Zc
#define Ub PIN[v]
#define Uc deltaF(s,m
#define Ud Zb b=0;b
#define Ue key
#define Uf )Zf Za
#define Ug (IN[IP++]-'0')
#define Uh ;Zb
#define Ui s.at
#define Uj dGi;s.Ei+=m.dEi;s.syncGE(
#define Uk 1.0
#define Ul coalBwd
#define Um units
#define Un chain
#define Uo Za Z3,Za Zw
#define Up Yn[b]-Yn[a]
#define Uq .001+38*Y0.01,Yg)
#define Ur invT
#define Us __builtin_ctz
#define Ut Zz[i
#define Uu prepareIncoming()
#define Uv -0.002*rv
#define Uw Yx[b]-Yx[a]
#define Ux fullCost(p)
#define Uy makeCandidates()
#define Uz r.Z1
#define U0 IN[IP]==
#define U1 BEST.p.Xr
#define U2 Ya<N;++i
#define U3 resize
#define U4 BEST_F
#define U5 freeAll
#define U6 multiplier
#define U7 reject
#define U8 memory0
#define U9 tokens
#define Wa offset
#define Wb fill_n
#define Wc bestSeedCost
#define Wd u][v]
#define We 1e-12
#define Wf order
#define Wg carry
#define Wh slope
#define Wi feasibleSamples
#define Wj Z6 Yr
#define Wk (Zc)
#define Wl Yz=a;k<b;k++
#define Wm ;}Zc
#define Wn deltaBlock(s,m)
#define Wo len
#define Wp depth
#define Wq BADN
#define Wr coin
#define Ws cells
#define Wt first
#define Wu init(
#define Wv >>32)
#define Ww Z9++v
#define Wx assign(N
#define Wy Zo::Xe
#define Wz win.X9
#define W0 k+1]
#define W1 a,b)
#define W2 s,m)
#define W3 Zc v){Zd
#define W4 i][j]
#define W5 Xb+=m.dC;s.Gi+=m.Uj)
#define W6 rebuild
#define W7 prevDepth
#define W8 costPrice
#define W9 incumbent
#define Qa candidate
#define Qb 1ULL<<
#define Qc .jobs
#define Qd Vb.uni()
#define Qe ;Yk<N;k++
#define Qf pred
#define Qg rank
#define Qh swap
#define Qi ){Za
#define Qj hi[u]
#define Qk considerRoute
#define Ql end()
#define Qm Y4.Yv
#define Qn Uk/Xj Uk,Qsum
#define Qo memcpy
#define Qp pos
#define Qq row
#define Qr coverBound
#define Qs parent
#define Qt Zh Z7>
#define Qu m.b
#define Qw ;memmove(p
#define Qx v=Y4.Yt[u]
#define Qy cutoff=Xj 0.,ans.Ue-noise)-center
#define Qz bits
#define Q0 repairToward
#define Q1 seeds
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
#define Jc Ze Yr
#define Jd Yb u
#define Je m.dGi
#define Jf Zc((
#define Jg m.dEi
#define Jh O[v]
#define Ji cur
#define Jj >>19)
#define Jk alternatives(s);Uy;initQ(Zs);Uu
#define Jl pass
#define Jm gap
#define Jn edgeScale
#define Jo span
#define Jp nextMerge
#define Jq available
#define Jr mustFresh
#define Js nxtL
#define Jt Zz.data()
#define Ju s,Vb,m
#define Jv refreshValues(s);refreshBad(s)
#define Jw v=0;Y5 Xf v=v*10
#define Jx x=Zz[p1],y=Zz[p2
#define Jy Yh Xh=m.j,d=V0+1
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
#define Kc ;Zh Zi M=0x1FFFFu;Je=Jf n1&M)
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
#define Ku Zk,Zo&w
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
#define Hn Yb p1=V4,p2=V0
#define Ho V9 m Zr!propose(Ju)Uf d=Uc
#define Hp Za)Gi*0.001;E=(Za)Ei*0.001
#define Hq ;Jg=Jf n1 Vt+(n2 Vt+(n3 Vt
#define Hr Jg+=Jf t Vt+(z Vt)-Jf l Vt
#define Hs Wg>=0?Wg:coins[Va&4095]/Ur
#define Ht win
#define Hu )Zr
#define Hv ++Yb
#define Hw >>16
#define Hx N-1
#define Hy syncGE()
#define Hz [i])
#define H0 (branch?Xv:Z0)
#define H1 seen
#define H2 soft
#define H3 Zc(PIN Hz,X5(lo Hz,X5(hi Hz
#define H4 )if(
#define H5 ){Z4
#define H6 s.Xb
#define H7 ]Zr v<0)Yc
#define H8 Yw,RNG&r,V9&m
#define H9 ;Zi e=Zl[x][y]
#define La J6 Xh=V0,lenA=b-a,lenB=c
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
#define Ll Za Z2
#define Lm Yc Zc
#define Ln dest]
#define Lo std::move
#define Lp ;}Y3
#define Lq refresh(s
#define Lr Zz.Ym
#define Ls Z3,Zw
#define Lt tableQ[u]
#define Lu Xx i,Zc j
#define Lv -Jf o1 Vt+(o2 Vt+(o3 Vt
#define Lw Zr t>Z2)Xi Za Vc=(t-Xz)
#define Lx fullGEi(Zz,s.Gi,s.Ei);s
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
#define Ti stride
#define Tj touched
#define Tk attempt
#define Tl logq(G
#define Tm 0;Za
#define Tn V0+1
#define To tax[Wd
#define Tp minv[j]
#define Tq )Zf if(
#define Tr invQ[v]
#define Ts V4=a;Qu
#define Tt Un[1]Qc
#define Tu V8(rem[v]
#define Tv w[Zx)a*n+nxt
#define Tw Qu-V4,y=Tn-Qu,t Z5 Zr x
#define Tx ;mx=Xj mx,w);sum+=w*Xd
#define Ty rev
#define Tz -Yn
#define T1 i+1
#define T2 =0;Zb
#define T3 BADA[Uz(Wq)]
#define T4 p+x,Y8*y)
#define T5 s.W6(V4,V0);
#define T6 SR[Zx)a*N+b]
#define T7 Hx;i>=0;i--Jd=topo[i]
#define T8 Je+=Jf t&Ve+(z&Ve)-Jf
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
#define Bw -Yx
#define Bx Z5 Z5
#define By readMilli()
#define Bz Zg<Za
Yp RNG{Zu s;explicit RNG(Zu x):s(x?x:88172645463325252ULL){}Zu Yt(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Za uni(){Zd(Yt()>>11)*(Uk/9007199254740992.0)Wm Z1(Zc n){Zd Wk(((Yt()Wv*(Zu)Kr n)Wv;}};Ze Zh char*envs(Zh char*k,Zh char*d){Zh char*v=getenv(k);Zd v?v:d;}Ze V1 IN;Ze Zy IP=0;Yd readAll(){IN.U3(1<<22);Zy Wo=0 Zj;;Y6 Wo==IN Yl)IN.U3(IN Yl*2);Zy r=fread(IN.data()+Wo,1,IN Yl-Wo,stdin)Zr r==0)Xi Wo+=r;}IN.U3(Wo);IN.Zm 0);}Yd skipWs(){Y5 IN[IP]&&(U0' '||U0'\n'||U0'\r'||U0'\t'||U0'\v'||U0'\f'))IP++;}Ze ll Xs{skipWs();ll Jw+Ug;Zd v;}Ze Zi By{skipWs();Zi Jw+Kr Ug;v*=1000;if(U0'.'){IP++;Zi Vg=100;Y5 Xf{v+=Vg*Kr Ug;Vg/=10;}}Zd v;}Vh readReal(){skipWs()Vo Jw+Ug Zr U0'.'){IP++Vo f=0.1;Y5 Xf{v+=Ug*f;f*=0.1;}}Zd v;}Vi N;Ze ll L0,B;Ze Bz>Qv;Ze Zg<ll>O,Ly,POUT;Ze Zg<Zi>SR;Ze Zg<Z7>>T9,Qf;J5>lo,hi;Vh Ba,U;Z6 Zi sr Kl?0u:T6;}Lk sv Kl?Bb:(Za)(T6&0x1FFFFu)*0.001;}Lk rv Kl?Bb:(Za)(T6 Vt*0.001;}Lk logq(Za G){Zd U==0?Bb:log(Xj Ba+G,We));}Vh Xy=Uk;Lk dlogqFast(Za G,Za invQG,Za dG Y6 U==0)Zd Bb;if(invQG>Uk||Ba+G+dG<Uk)Zd Tl+dG)-Tl)Vo x=dG*invQG;if(x>=0.05||x<=-0.05)Zd Tl+dG)-Tl);Zd x*(Uk-x*(0.5-x*(Uk/3.0-x*0.25)));}Lk fastAccept(Za z Qi zc=z>-20.0?z:-20.0;zc=zc<Bb?zc:Bb;int32_t Qz=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Qo(&r,&Qz,sizeof r)Vo v=z>-20.0?(Za)r:Bb;Zd z>=Bb?Uk:v;}Jc Bc;Ze ll anchorCost;Ze ll fullCost(Qt&p){ll ctx=0,c=anchorCost;Zb a:p){c+=Ly[a]*ctx;ctx+=O[a];}Zd c;}Yd fullGEi(Qt&p,ll&Gi,ll&Ei){Gi=Ei=0;Yk+1<N;k++){Zi v=SR[Zx)Hh*N+p[W0];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Yd fullGE(Qt&p,Za&G,Za&E){ll Gi,Ei;fullGEi(p,Gi,Ei);G=(Hp;}Vh scoreF(Qt&p Qi G,E;fullGE(p,G,E);Zd Tl)-(Za)Ux/(Za)B-0.002*E;}Jc X4(Qt&p Y6(Zc)p Yl!=N)Yc Z7>Qp(N,-1)Qe Y6 Hh<0||Hh>=N||Qp[Hh]!=-1)Yc Qp[Hh]=k;}Ye{if(Qp[u]<J8||Qp[u]>Qj)Yc Vl[u]H4 Qp[u]>=Qp[v])Yc}Ys}Yp Data{Zc o,p;X5 e,l;};Ze Data data0 Z5;J5>topo;Vi Lc=0;Ze Zg<Zu>Lz,L1;Wj isAnc Y2{Zd(Lz[Zx)a*Lc+(b>>6)]>>(b&63))&1ULL;}Wj hasInter Y2{Zh Zu*da=&L1[Zx)a*Lc],*ab=&Lz[Zx)b*Lc]Uh w=0;w<Lc;++w)if(da[w]&ab[w])Ys Yc}Wj Bd Y2{Zd a!=b&&!isAnc(W1&&Xj lo[a]+1,lo[b])<=Y0 hi[a]+1,hi[b])&&!hasInter(W1;}Yd propagateWindows(){Z7>Ld(N,0);Ye Vl[u])Ld[v]++;topo.clear();Z7>st;Ye if(!Ld[u])st.Zm u);Y5!st.Xr Jd=st.Hd;st.pop_back();topo.Zm u);Vl[u]H4--Ld[v]Lj)st.Ks Wm W=(N+63)/64;Lc=W;Zg<Zu>desc(Zx)N*W,0),anc(Zx)N*W,0)Uh i=T7;Vl[u]){desc[Zx)u*W+v/64]|=Qb(v%64)Uh w=0;w<W;w++)desc[Zx)u*W+w]|=desc[Zx)v*W+w];}}Vx Yb v=topo[i];Vr){anc[Zx)v*W+u/64]|=Qb(u%64)Uh w=0;w<W;w++)anc[Zx)v*W+w]|=anc[Zx)u*W+w];}}Lz=anc;L1=desc;Z4 members=[&](Zh Zg<Zu>&bs,Zc u){Z7>out;Zb w=0;w<W;w++){Zu x=bs[Zx)u*W+w];Y5 x Yb b=Xm(x);out.Zm w*64+b);x&=x-1;}}Zd out;}Uh round=0;round<4;round++){Yr Km=Zq Zb i=T7;Z7>d=members(desc,u)Zr d.Xr)Zf Z7>hs;Zb v:d)hs.Zm Vu);sort(hs.Ym,hs.Ql)Xc Z0=Qj Zj Zy k=0;k<hs Yl;k++)Z0=Y0 Z0,hs[k]-Wk(k+1)Hu Z0<Qj){Qj=Z0;Km=Kh}}Vx Yb v=topo[i];Z7>a=members(anc,v)Zr a.Xr)Zf Z7>ls;Zb u:a)ls.Zm J8);sort(ls.rbegin(),ls.rend())Xc Z0=V5 Zj Zy k=0;k<ls Yl;k++)Z0=Xj Z0,ls[k]+Wk(k+1)Hu Z0>V5){V5=Z0;Km=Kh}Vf!Km)Xi}}Jc edfFrom(Zh V1&L2,Zc Xz,Z7>*out=nullptr){Z7>Ld(N,0);Ye if(!L2[u])Vl[u])Ld[v]++;Zg<Z7>>bucket(N+1);priority_queue<Hl>,Zg<Hl>>,greater<Hl>>>ready;Z4 release=Xx v,Zc k Y6 V5<=k)ready.push({Vu,v});Y3 bucket[V5].Ks;};Ye if(!L2[u]&&Ld[u]Lj)release(u,Xz);Yz=Xz;k<N;k++){Zb v:bucket[k])ready.push({Vu,v});bucket[k].clear(Hu ready.Xr)Yc Z4[h,v]=ready.top();ready.pop(Hu h<k)Yc if(out)out->Ks Uh w:T9[v]H4--Ld[w]Lj)release(w,k+1);}Ys}He Priority,class OnPick>J5>L3(Priority
Be,OnPick onPick){Z7>Bf(N),due(N),Wf;V1 L2(N);Ww){Bf[v]=Qf[v]Yl;++due[Vu];}Yk<Hi Yb Yv=0,cut=k Zj;cut<N;++cut){Yv+=due[cut]Zr Yv>=cut-k+1)Xi}Zc Z0=-1,X1=k?Wf.Hd:-1;Za Xn=-Z8;Ww Y6 L2[v]||Bf[v]||V5>k||Vu>cut||Vu<k Uf x=Be(X1,v)Zr x>Xn){Z0=v;Xn=x;}Vf Z0<0)Zd{};Wf.Zm Z0);L2[Z0]=1;--due[hi[Z0]];Vl[Z0])--Bf[v];onPick(Z0);}Zd Wf;}J5>Kq Zh function<Za(Zc,Zc)>&Be){Zd L3(Be,[]Wk{});}J5>Q0(Qt&desired){Z7>Qg(N)Qe)Qg[desired[k]]=k;Zd Kq Xx,W3-(Za)Qg[v];});}Vh L4=Uk;Lk wEdge Y2{Zd sv(W1-0.002*L4*rv(W1;}Vh Vv(W3 Jh==0?1e18:(Za)Ub/(Za)Jh;}Yp Dinic{Yp E{Zc to;Za cap;Zc Ty;};Zg<Zg<E>>g;Z7>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Yu add(Zc a,Zc b,Za c){g[a].Zm{b,c,Wk g[b]Yl});g[b].Zm{a,0,Wk g[a]Yl-1});}Yr bfs(Zc s,Zc t){fill(lvl.Ym,lvl.Ql,-1);lvl[s]=0;Z7>q{s}Kb<q Yl;i++)for(Z4&e:g[q[i]]H4 e.cap>We&&lvl[e.to]<0){lvl[e.to]=lvl[q[i]]+1;q.Zm e.to);}Zd lvl[t]>=0;}Za dfs(Zc v,Zc t,Za f Y6 v==t)Zd f;Zb&i=it[v];i<Wk g[v]Yl;i++){E&e=g[v][i]Zr e.cap>We&&lvl[e.to]==lvl[v]+1 Qi d=dfs(e.to,t,Y0 f,e.cap)Hu d>We){e.cap-=d;g[e.to][e.Ty].cap+=d;Zd d;}}}Zd 0;}Za Kw(Zc s,Zc t Qi f=0;Y5 bfs(s,t)){fill(it.Ym,it.Ql,0);Y5 Za d=dfs(s,t,1e300))f+=d;}Zd f;}V1 sourceSide(Zc s){V1 H1(g Yl,0);Z7>q{s};H1[s]=1 Kb<q Yl;i++)for(Z4&e:g[q[i]]H4 e.cap>We&&!H1[e.to]){H1[e.to]=1;q.Zm e.to);}Zd H1;}};J5>Bg(Zh V1&inSet){Z7>X2(N,0);V8(inSet[v])Vr)if(inSet[u])X2[v]++;priority_queue<pair<Za,Zc>>pq;V8(inSet[v]&&!X2[v])pq.push({Vv(v),-v});Z7>out;Y5!pq.Xr Yb v=-pq.top().Xv;pq.pop();out.Ks Uh w:T9[v]H4 inSet[w]&&--X2[w]Lj)pq.push({Vv(w),-w});}Zd out;}J5>sidneyOrder(Ll){V1 rem(N,1)Xc Kx=N;Z7>out;Y5 Kx>0&&Zv<Z2){Z7>avail;Tu){Yr ok=Kh Vr)if(rem[u]){ok=Zq Xi}if(ok)avail.Ks Wm zero=-1;Zb v:avail)if(Jh==0){zero=v;Xi}if(zero>=0){out.Zm zero);rem[zero]=0;Kx--;Zf}Zc bestV=avail[0]Uh v:avail)if(Vv(v)>Vv(bestV))bestV=v;V1 A(N,0);A[bestV]=1;Za Ky=Vv(bestV),Vg=1;Tu)Vg+=Ub+Ky*Jh Uh iter=0;iter<40;iter Hv s=N,t=N+1;Dinic d(N+2)Vo Qp=0;Tu Qi w=Ub-Ky*Jh Zr w>0){d.add(s,v,w);Qp+=w;}Vk w<0)d.add(v,t,-w);Vr)if(rem[u])d.add(v,u,1e300);}Za f=d.Kw(s,t)Zr Qp-f<=1e-9*Vg)Xi V1 X3=d.sourceSide(s),C(N,0)Vo sp=0,so=0;Zc cnt=0;Tu&&X3[v]){C[v]=1;sp+=Ub;so+=Jh;cnt++;Vf!cnt||so<=0)Xi Za nl=sp/so;if(nl<=Ky*(1+We))Xi Ky=nl;A=C;}Z7>part=Bg(A)Uh v:part){out.Ks;rem[v]=0;Kx--;}Vf Kx>0)Zb v:Bg(rem))out.Ks;Zd out;}Yd jointSeeds(Zg<pair<string,Z7>>>&Q1,X8,Ll){Zg<ll>extra(N*N),initial(N);Yo++u)Ww){ll inversion=Xj 0LL,Jh*Ly[u]-O[u]*Ub);extra[u*N+v]=inversion;initial[v]+=inversion;}Vj prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zj Za Z3:prices Y6 Zv>Z2)Xi Z4 loss=initial;Z4 Xn=Xx X1,W3 wEdge(X1,v)/L4-Z3*Za(loss[v])/B+0.04*Qd/N;};Z4 picked=Xx u){Ww)loss[v]-=extra[u*N+v];};Z4 Wf=L3(Xn,picked)Zr X4(Wf))Q1.Zm{"joint",Lo(Wf)});}}J5>assignment(Zh Bz>&w,Zc n,Za sign){Vj INF=Z8;Bz>u(n+1,0),v(n+1,0),minv(n+1);Z7>p(n+1,0),way(n+1,0);V1 used(n+1)Uh i=1;i<=n;i++){p[0]=i;Zc j0=0;fill(minv.Ym,minv.Ql,INF);fill(used.Ym,used.Ql,0);do{used[j0]=1;Zc i0=p[j0],j1=Tm Vm=INF;Vj*Qq=&w[Zx)(i0-1)*n]Uh j=1;j<=n;j++H4!used[j]Qi Ji=sign*Qq[j-1]-u[i0]-v[j]Zr Ji<Tp){Tp=Ji;way[j]=j0;Vf Tp<Vm){Vm=Tp;j1=j;}}Y9<=n;j++H4 used[j]){u[p[j]]+=Vm;v[j]-=Vm Lp Tp-=Vm;j0=j1;}Y5 p[j0]!=0);do{Zc j1=way[j0];p[j0]=p[j1];j0=j1;}Y5 j0);}Zd p;}J5>cycleCoverPath(Za&Qr Yb n=N+1;Vj FORBID=-1e7;Bz>w(Zx)n*n,FORBID)Kv)Ud<N;b++Y6!Bd(W1)Zf w[Zx)a*n+b]=wEdge(W1;}Z9 v++Y6 V5==0)w[Zx)N*n+v]=0;if(Vu==Hx)w[Zx)v*n+N]=0;}Z4 p=assignment(w,n,-1);Z7>nxt(n)Uh j=1;j<=n;j++)nxt[p[j]-1]=j-1;Qr=0;Xa<n;a++)
Qr+=Tv[a]];Z7>cyc(n,-1);Z4 label=[&](){fill(cyc.Ym,cyc.Ql,-1)Xc c T2 s=0;s<n;s++H4 cyc[s]<0 Yb x=s;Y5 cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;}Zd c;}Xc ncyc=label();Y5 ncyc>1 Qi Z0=-Z8;Zc ba=-1,bb=-1;Xa<n;a++Qi wa=Tv[a]]Uh b=a+1;b<n;b++H4 cyc[a]!=cyc[b]Qi g=Tv[b]]+w[Zx)b*n+nxt[a]]-wa-w[Zx)b*n+nxt[b]]Zr g>Z0){Z0=g;ba=a;bb=b;}}}Qh(nxt[ba],nxt[bb]);ncyc=label();}Z7>path;Zb x=nxt[N];x!=N;x=nxt[x])path.Zm x);Zd path;}Yp Zp{Z7>p,Qp;Zg<ll>PO,PP;ll Xb=0,Gi=0,Ei=Tm G=0,E=0,invQG=Uk;Yu Hy{G=(Hp;invQG=(Ba+G>=Uk)?(Uk/(Ba+G)):2.0;}Yu Wu Qt&perm){p=perm;Qp.Wx,0);PO.Wx+1,0);PP.Wx+1,0);W6(0,Hx);Xb=Ux;fullGEi(p,Gi,Ei);Hy;}Yu W6(Zc a,Zc c){Yz=a;k<=c;k++){Qp[Hh]=k;PO[W0=PO[k]+O[Hh];PP[W0=PP[k]+Ly[Hh];}}Za F()J7 Tl)-(Za)Xb*Xy-0.002*E Wm at(Zc k)J7(k<0||k>=N)?-1:Hh;}};Yp V9{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z6 Yu deltaBlock(Yw,V9&m Xh=V0;Zc pa=Ui(a-1),x1=Zz[a],xb=Zz[b-1],y1=Zz[b],yc=Zz[c],nc=Ui(c+1);Zi o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Kc+(n2&M)+(n3&M))-Jf o1&M)+(o2&M)+(o3&M))Hq)Lv);ll OA=Up,PA=Uw,OB=Yn[c+1]Tz[b],PB=Yx[c+1]Bw[b];Ki=OB*PA-OA*PB;}Wj precedenceBlock(La-b+1;if(lenA<=lenB){Wl)Zb y:T9[Xu]Yb q=Yi[y]Zr q>=b&&q<=c)Yc}}Y3{Yz=b;k<=c;k++)Zb x:Qf[Xu]Yb q=Yi[x]Zr q>=a&&q<b)Yc}}Ys}Wj feasibleBlock(La-b+1;Wl)if(k+lenB>hi[Xu])Yc Yz=b;k<=c;k++H4 k-lenA<lo[Xu])Yc Zd Y1,m);}Z6 Yu applyBlock(Yh Yb*p=Jt+V4,x=Tw<y){Qo(t,p,Y8*x)Qw,T4;Qo(p+y,t,Y8*x)Lp{Qo(t,T4 Qw+y,p,Y8*x);Qo(p,t,Y8*y);}T5}Z6 Yu deltaSwap(Yw,V9&m Hn;Zc Jx],a=Ui(p1-1),b=Zz[p1+1],c=Zz[p2-1],d=Ui(p2+1);Zi o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Kc+(n2&M)+(n3&M)+(n4&M))-Jf o1&M)+(o2&M)+(o3&M)+(o4&M))Hq+(n4 Vt)Lv+(o4 Vt);ll OM=Yn[p2]Tz[p1+1],PM=Yx[p2]Bw[p1+1];Ki=(O[y]-O[x])*PM+O[y]*Ly[x]+OM*Ly[x]-O[x]*Ly[y]-OM*Ly[y];}Wj Kz(J6 Hn,Jx]Uh z:T9[x]Yb q=Yi[z]Zr q>p1&&q<=p2)Yc}Zb z:Qf[y]Yb q=Yi[z]Zr q>=p1&&q<p2)Yc}Ys}Wj L5(J6 Hn,Jx]Zr hi[x]<p2||lo[y]>p1)Yc Zd Kz(W2;}Z6 Yu applySwap(Yh){Qh(Zz[V4],Zz[V0]);T5}Z6 Zc pickDist(X8 Y6 N<=1)Zd 1;Zu r=Va;Zi hi32=Kr(r Wv,lo32=Kr r;Zc lim=(lo32<3435973837u)?Y0 Hx,12):(Hx);Zd 1+Wk(((Zu)hi32*Kr lim)Wv;}Ze Zg<Z7>>X6;J5>PREF,Jz;Vh res Z5,L6 Z5,Xd Bx,Q2,bPrice,L7;Vi Wp;Vh tax Bx,toll;Ze ll prof Bx;Vi lowP Z5,highP Z5;Yd slotPrices(){Yf Yb l=0,n=0;ll a Z5;V8(u!=v Y6 isAnc(J9||Vu<=J8)++l;Vk!isAnc(v,u)&&V5<Qj)a[n++]=Jh*Ly[u]-O[u]*Ub;}sort(a,a+n);ll*p=prof[u];p[l]=0;Yk<n;++k)p[l+W0=p[l+k]+a[k]Xc x=lowP[u]=Xj l,J8),y=highP[u]=Y0 l+n,Qj);ll Bh=*min_element(p+x,p+y+1);Yz=x;k<=y;k++)Hh-=Bh;}Ye Z9 v Hv l=Xj lowP[u],lowP[v]-1),r=Y0 highP[u],highP[v]-1)Zr l>r){To=1e5;Zf}Z4 f=Xx k){Zd prof[u][k]+prof[v][W0;};Y5 l<r Yb m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Y3 r=m;}To=Xy*f(l);}}Yd K0(Za t){Q2=.72;bPrice=.55;L7=.48;Wp=4;Yo++u)Ww)Xd[Wd=Bd(J9?sv(J9*t-Kt(J9-toll*To:-1e9;Zb Jl=0;Jl<Wp;++Jl){U2 Qi Z0=-1e6,Xv=Z0;Y9<N;++j Qi q=Jl%2?Xd[j][i]-res[j]:Xd[W4-L6[j]Zr q>Z0)Xv=Z0,Z0=q;Vk q>Xv)Xv=q;Vf Xv<-10)Xv=Z0<-10?0:Z0;Za&x=Jl%2?L6[i]:res[i];x=.55*x+.45*(bPrice*Xv+(1-bPrice)*Z0);}}}Yd alternatives(Yw){Zb Jl=0;Jl<2;++Jl){U2 Qi Z0=-1e6;Y9<N;++j Y6 Yi[Jl%2?i:j]==1+Yi[Jl%2?j:i]Uf q=Jl%2?Xd[j][i]-res[j]:Xd[W4-L6[j];Z0=Xj q,Z0);Vf Z0<-10 Uf&x=Jl%2?L6[i]:res[i];x=(x+Z0)*.5;}}}Yd Uy{X6.Wx,{});Xa<N;++a H5&Qq=X6[a];Ud<N;++b)if(Bd(W1)Qq.Zm b)Xc Yv=Y0 24,Zc(Qq Yl));partial_sort(Qq.Ym,Qq.Ym+Yv,Qq.Ql,Xx x,Zc y){Zd Xd[a][x]-Q2*L6[x]>Xd[a][y]-Q2*L6[y];});Qq.U3(Yv);}PREF.assign(Zx)N*24,0);Jz.Wx,0);Xa<N;++a){Jz[a]=Wk X6[a]Yl;Bi(X6[a].Ym,
X6[a].Ql,PREF.Ym+Zx)a*24);}}Yp LinkHistory{Zc Yt Z5[16];Zn char pool Z5[16][16],options Z5[16];Yu indexRows(){Vx)Y9<Yv;j Hv n=0;Yk<Yv;k++H4 Yt[i][k]>=0&&Yt[i][k]!=Yt[W4)pool[W4[n++]=k;options[W4=n;}}Zc alternative(Zc i,Zc j,Zn seed Yb n=options[W4;Zd n?pool[W4[(seed*n)>>8]:j Wm Yv=0,slot=0;Yu save(Yw){U2)Yt[Ut]][slot]=Ui(T1);slot=(slot+1)&15;Yv=Y0 Yv+1,16);indexRows();}};Ze LinkHistory Y4;Vi V2 Z5,Ul Z5;Vi Bj Z5,active Z5,na;Vi rare,activeP;Vh conf,Q3;Yd updateCoalitions(Yw,X8 Y6 N<4)Zd;Vh ev Z5,tmp Z5;Ya+1<N;++i Yb a=Ut],b=Ut+1];ev[i]=sv(W1*Yg Uv(W1 Xc freq=0;Y9<Qm;j++)freq+=Y4.Yt[a][j]==b;Bj[a]=freq;ev[i]+=conf*(Ke+40*Yg)*freq/16.;tmp[i]=ev[i];}na=0;Bj[Zz.Hd]=0;Y9<N;j++H4 Bj[j]<rare)active[na++]=j;Zc qidx=((Hx)*58)/100;J0(tmp,tmp+qidx,tmp+(Hx))Vo thr=tmp[qidx]Xc Xz=0;U2 Y6 T1==N||ev[i]<thr||i-Xz+1>=16||!Zt(16)){Yz=Xz;k<=i;++k){V2[Xu]=i-k+1;Ul[Xu]=k-Xz+1;}Xz=T1;}}}Vi BADA Z5,Wq=0;Vh BESTV Z5;Yd refreshBad(Yw){Ze pair<Za,Zc>Ue Z5;Zc n=0;Yk+1<Hi Yb a=Xu,b=Zz[W0 Vo v=sv(W1*Yg Uv(W1;Ue[n++]={v-Xj v,BESTV[a])-L7*L6[b],a};}Wq=Xj 1,Y0 n,N/10));J0(Ue,Ue+Wq-1,Ue+n);Ya<Wq;++i)BADA[i]=Ue[i].Xv;}Jc propose(Yw,X8,V9&m,Zn Zs=0){Zu r0=Va;Zi b0=Kr(r0 Wv,b1=Kr r0;if(N>=5&&b0<(Zs?3650722201u:2018634629u)Yb x=Wk(((Zu)b1*Kr N)Wv,y;{Ua xb=Yi[BADA[((b1 Hw)*Kr Wq)Hw]],msk=-Wk((Wq!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}Ua px=Zz[x];Zh Zi cs=Y0 Zs?Zs:24u,Kr Jz[px]);Zu r1=Va Xc prefDir=0;if(Zs&&Qm>=4&&(r1 Wv<1073741824u Yb v=Y4.Yt[px][Zt(Qm)H7 y=Vz;}Vk!cs||Kr(r1 Wv<687194767u)y=Wk(((Zu)Kr r1*Kr N)Wv;Y3{Zi k1=1u+Kr(((Zu)Kr r1*cs)Wv Xc entry=PREF[Zx)px*24+Zt(Wk k1)];y=Yi[entry&0xFFFF];prefDir=entry Hw;Vf Kk Zu r2=Va Xc glim=(Zs||Kr(r2 Wv<2576980378u)?Y0 6,N):N;Zc Jm=1+Wk(((Zu)Kr r2*Kr glim)Wv;Zh Yr lt=x<y;Yr sd=(r2&1ULL)!=0;if(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zr Zs&&((r2>>42)&7ULL)<3ULL Yb clen=sd?V2[Zz[y]]:Ul[px];Jm=clen Wm a1=sd?x+1:Xj 0,x-Jm+1),b1p=sd?y:x+1,c1=sd?Y0 Hx,y+Jm-1):y-1;Zc b2=sd?Y0 x,y+Jm):Xj y+1,x-Jm+1);Xw=0;V4=lt?a1:y;Qu=lt?b1p:b2;V0=lt?c1:x;Wn;Ys}if(N>=3&&b1<1073741824u Yb p1=Zt(N),d=1+pickDist(Vb),p2=p1+d;if(p2>=N)Yc Xw=1;V4=p1;V0=p2;Qu=-1;deltaSwap(W2;Ys}Zi rl=Kr(Va Wv Xc Wo=1+(rl>=2362232013u)+(rl>=3435973837u)Zr rl>=3951369912u)Wo=4+Zt(5)Xc d=pickDist(Vb),i=Zt(N);Zh Yr fw=(Va&1ULL)!=0;Xw=0;V4=fw?i:i-d;Qu=fw?i+Wo:i;V0=fw?i+Wo+d-1:i+Wo-1;if(V4<0||Qu<=V4||V0<Qu||V0>=N)Yc Wn;Ys}Wj four(Yw,X8,V9&m,Zc Yy,Zc bias){Zu r=Va Xc x=Zt(N),y Zr(r&7)<2&&Wq)x=Yi[BADA[Zt(Wq)]]Xc u=Zz[x]Zr(r&24)&&Jz[u])y=Yi[PREF[24*u+Zt(1+Zt(Y0 12,Jz[u])))]Vp];Vk(r&32)&&Qm>=4 Yb Qx[Zt(Qm)H7 y=Vz Lp y=Zt(N)Zr Kk Zc a=Y0 x+1,y),c=Xj x+1,y)Xc p=1+Zt(Yy),q=1+Zt(Yy)Zr(r&192)Lj)p=V2[Zz[y]],q=Ul[u]Zr((r>>12)&15)<(Zn)bias)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q Lp b=a+p,d=c+q;if(a<0||b>=c||d>N)Yc Xw=2;Ts=b;V0=d-1;m.j=c;Z4 cross=Lu Yb x=Ui(i-1),y=Ui(j-1),v=Ui(i),w=Ui(j);Zi l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);T8 l&Ve+(h&Ve);Hr+(h Vt);};cross(a,c);cross(b,d);Ki=(Yn[d]Tz[b])*(Yx[c]Bw[a])-(Yx[d]Bw[b])*(Yn[c]Tz[a]);Ys}Wj fourPrec(Zh Jy;Wl)Vl[Xu]H4 Vz>=b&&Vz<d)Yc Yz=c;k<d;k++)Zb v:Qf[Xu]H4 Vz>=b&&Vz<c)Yc Ys}Wj fourFeas(Zh Jy;Wl)if(k+d-b>hi[Xu])Yc Yz=c;k<d;k++H4 k+a-c<lo[Xu])Lm step=d-c-(b-a)Zr step)Yz=b;k<c;k++H4 k+step<lo[Xu]||k+step>hi[Xu])Yc Zd fourPrec(W2;}Yd fourApply(Jy;Zc temp Z5;Z4 p=Jt;Bi(p+a,p+b,temp);Bi(p+c,p+d,Hm)Qw+a+(d-c),p+b,(c-b)*Y8);Bi(temp,Hm,p+d-(b-a));Bi(Hm,Hm+(d-c),p+a);s.W6(a,d-1);}Wj Q4(J6){Zd Xw==2?fourFeas(W2:Xw==0?feasibleBlock(W2:L5(W2;}Z6 Yu applyMove
(Yh Y6 Xw==2)fourApply(W2;Vk Xw==0)applyBlock(W2;Y3 applySwap(W2;s.W5;}Lk deltaF(J6,Zc phase,Za Z3=Uk Y6 phase==0)Zd-(Za)Ki*Xy;Vj v=dlogqFast(s.G,Yg,(Za)Je*0.001)-Z3*(Za)Ki*Xy-(Za)Jg*2e-6;Zd(H6+Ki>B&&Ki>0)?-Z8:v;}Vh estimateT0(Yw,X8,Zc phase Qi sum=0;Zc cnt T2 it=0;it<4000&&cnt<600;it++){Ho,phase)Zr d<0&&isfinite(d)){sum+=-d;cnt++;}}Zd cnt?(sum/cnt)/0.9:1e-6;}Ze Zp K1;Vh U4=-Z8;Jc Q5;Yd Yq(Yw Y6 Q5)Zd;if(H6>B)Zd;Za f=s.F(Hu f>U4){U4=f;K1=s;}}Yd budgetPhase(Zk,X8,Ll){Zp Bk=s;Za T0=estimateT0(s,Vb,0),T=T0,Ur=Uk/T,Xz=Zv Zj long it=0;H6>B;it++Y6(it&255)Lj Qi t=Zv Lw/Xj 1e-9,Z2-Xz);T=T0*pow(1e-4,Vc);Ur=Uk/T;}Ho,0)Zr d<0&&Qd>=fastAccept(d*Ur)Tq!Q4(W2)Zf Vq Zr H6<Bk.Xb)Bk=s;}s=Lo(Bk);}Yp Zo{Ze V3 X7=1000000;Yr U5=Zq Zc X9=0,Y7 Z5={},D Z5,U6 Z5;alignas(32)X5 LOK[528],HIK[528],Xd[528];Yu adjust(Yw){Yk<Hi Yb&w=U6[Xu];w=V7 w+(D[k]?2:-1),4,20);}Wu s);Yk<Hi)Y7[W0=Y7[k]+D[k];X9=Y7[N];}Vi Xe(Zc v,Zc k){Zd Xj{0,V5-k,k-Vu});}Yu refresh(Yw,Zc k Yb v=Xu;LOK[k]=V5-k;HIK[k]=k-Vu;Xd[k]=U6[v];D[k]=Xd[k]*Xe(v,k);}Yu Wu Yw){Yk<Hi)Lq,k)Wm Vw(Zh V9&m)J7 X9?Y7[Tn]-Y7[V4]:0;}He Reject>Yr run(Zc Q6,Zc to,Zc sh,Zc&Xo,Reject&U7)Zh{Zb j0=Q6;j0<=to;j0+=16 Yb mx=0,sum=0;if(j0+15<=to){Zb j=j0;j<j0+16;Lb,HIK[j]+sh))Tx[j];}}Y3{Zb j=j0;j<=to;Lb,HIK[j]+sh))Tx[j];}Vf mx>8)Yc Xo+=sum;if(U7(Xo))Yc}Ys}He Reject>Zc Vm(J6,Zc L8,Reject U7)Zh{if(U5)Zd 0;Ua a=V4,b=Qu,c=V0;if(Xw==2 Yb j=m.j,d=c+1,z=-L8 Zr!run(a,b-1,d-b,z,U7)||!run(j,c,a-j,z,U7)||!run(b,j-1,d-j-b+a,z,U7))Zd X7;Zd z;Vf Xw Yb V6[c],u=Xe(x,c),v=Xe(y,a)Zr Xj J9>8)Zd X7;Zd Xd[a]*u+Xd[c]*v-D[a]-D[c]Wm Xo=-L8;if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)Zd X7 Zr!run(a,b-1,c-b+1,Xo,U7)||!run(b,c,a-b,Xo,U7))Zd X7;Zd Xo;}Yu L9(J6,Zc Xo Y6 U5)Zd;Ua was=X9;X9+=Xo;Ua a=V4,c=V0;if(Xw==1){Lq,a);Lq,c)Lp Yz=a;k<=c;++k)Lq,k)Zr X9){Yz=was?a:0;k<=(was?c:Hx);++k)Y7[W0=Y7[k]+D[k]Zr was&&Xo)Yz=c+2;k<=N;k++)Y7[k]+=Xo;}}};Vh rent;Ze Vj blend=0.253,alive=1.29,valuePrice=1.16;Ze Vj drop=2.4;Yd rerank(Yw,Zc u Yb i=Kj,Yv=Tm r=1./(Uq)Vo Ue[24],Vg=0.002+100.0*Yg;Zc*Qq=PREF.data()+24*u;Zb v:X6[u]Yb j=Vz,p=Ui(j-1)Vo join=sv(J9*Yg Uv(J9,lost=sv(p,v)*Yg Uv(p,v)Xc dv=Wy(v,i+(i<j)),du=Wy(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yn[j]Tz[T1],pm=Yx[j]Bw[T1];dCv=Jh*pm-Ub*om;dCu=om*Ly[u]-pm*O[u]Lp{ll om1=Yn[T1]Tz[j+1],pm1=Yx[T1]Bw[j+1],om2=Yn[i]Tz[j],pm2=Yx[i]Bw[j];dCv=om1*Ub-pm1*Jh;dCu=O[u]*pm2-Ly[u]*om2;}Za penV=Vg*Y0 0.5,0.06*dv)+V7 0.65*Za(dCv)*Xy,-0.5*Vg,2.0*Vg)Vo penU=Vg*Y0 0.5,0.06*du)+V7 0.65*Za(dCu)*Xy,-0.5*Vg,2.0*Vg)Xc entry=((penV<=penU?2:1)<<16)|v;Za forgone=p<0?0:lost-res[p]Vo Xn=join-rent*To-L7*forgone-(1-L7)*L6[v]*Q2-Y0 penV,penU)-Vg*(0.25*abs(i-j)/N)Zr p>=0)Xn-=Q3*Vg*(Bj[p]/16.0)Zr v==X6[u].X0())Xn+=.35*Vg;Za z=join*r,reg=z-(L6[v]+res[u])*r,di=abs(T1-j),fee=r*To Vo pu=dCu*(r*Xy),pv=dCv*(r*Xy)Vo Le=V7 Y0 pu+.1*du,pv+.1*dv),-1.,3.)Vo Ht=.29*Y0 8.,.2*Y0 du,dv))-.74*Y0 1.,.2*du)-.54*Y0 1.,.2*dv)Vo Lf=1.9*z+3.02*reg-1.16*Xj 0.,reg)-1.18*forgone*r-1.37*Y0 1.,fee);Lf+=Ht-.4*Y0 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X6[u].X0());Lf-=alive*(p>=0?Bj[p]/16.:0.);Lf-=valuePrice*(.39*V7 pu,-1.,3.)+.25*V7 pv,-1.,3.)-.24*V7 Y0 pu,pv),-1.,2.)+.71*Le+.51*V7 Le,0.,2.));Xn=(1.-blend)*Xn*(r*4.9)+blend*Lf-drop*(T1==j)Xc k=Yv++;Y5 k&&Ue[k-1]<Xn){Ue[k]=Ue[k-1];Qq[k]=Qq[k-1];--k;}Ue[k]=Xn;Qq[k]=entry;}}Vh initialExtraPrice(Yw Qi sum=Bb;Ww)sum+=abs(Za(Jh)*Yx[N]-Za(Ub)*Yn[N])*Xy;Zd V7 0.003*N/(sum+0.1),0.45,4.0);}Vi tableQ Z5[32],slotsQ[25][32];Ze Zi Zl Bx;Yd fillQ(Zc u,Zn sh Yb cs=Y0 sh,(Zn)
Jz[u]);Ya<32;++i Yb h=slotsQ[cs][i];Lt[i]=cs?PREF[u*24+h]:u;}}Yd initQ(Zn sh){Ya<=N;i++)Zl[i][N]=Zl[N][i]=0;Yz=1;k<=24;++k Qi prob=0,g=0;Zc j T2 i=1;i<=k;++i)g+=Uk/i;Ya<k;++i){prob+=g/k;g-=Uk/(T1);Y5 j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Yo++u){fillQ(u,sh);Ww)Zl[Wd=(sr(J9&Ve+((sr(J9 Vt<<19);}}Vi oldP=2,GAP=6,coalP=3;Wj quick(Yw,X8,V9&m){Zu r=Va Xc u=Jf Zu(Zi(r))*N)Wv Zr Zc(r>>Kd(r Hw Vp)*na)Hw];Vk(r&3)Lj&&Wq)u=BADA[((r Hw Vp)*Wq)Hw]Xc id=0,x=Kj,e=Lt[(r>>35)&31]Xc v=e Vp;if(Jf r>>47)&7)<oldP&&Qm>=4){id=((r>>56)*Qm)>>8;Qx[id]Zr v<0||Ui(x+1)==v){id=Y4.alternative(u,id,(r>>4)&255);Qx[id H7}e=v Wm y=Vz Zr Kk Yr X2=x<y;Yr X3=((e Hw)&&((r>>40)&3))?Yr(e Vt:Yr(r>>42&1)Xc Jm=1+Jf(r>>50 Vp)*GAP)>>14)Zr Jf r>>43)&7)<coalP)Jm=X3?V2[v]:Ul[u];{if(X3?(x+Zc(X2)<V5-8||x+Zc(X2)>Vu+8):(y-Zc(X2)<J8-8||y-Zc(X2)>Qj+8))Yc Vf!(e Hw)&&oldP>Zc(r>>47&7)&&Qm>=4 Yb ref=id;Jm=1;if(X3){Y5 y+Jm<N&&Y4.Yt[Zz[y+Jm-1]][ref]==Zz[y+Jm])++Jm Lp{Y5 x>=Jm&&Y4.Yt[Zz[x-Jm]][ref]==Zz[x+1-Jm])++Jm;}}Zc z=X3?y+Jm:x+1-Jm;Zc a=V4=X2?Y0 x+1,Xj 0,z)):y;Zc b=Qu=X2?(X3?y:x+1):Y0 x,Xj y+1,z))Xc c=X2?Xj y,Y0 N,z)):x+1;V0=c-1;Zc i=a?Zz[a-1]:N,j=Zz[b-1],k=Zz[c-1],A=Zz[a],D=Zz[b],C=c==N?N:Zz[c];Zi g=Zl[i][D]+Zl[j][C]+Zl[k][A],h=Zl[i][A]+Zl[j][D]+Zl[k][C];Je=Zc(g&Xl-Zc(h&Xl;Jg=Zc(g Jj-Zc(h Jj;Ki=(Yn[c]Tz[b])*(Uw)-(Yx[c]Bw[b])*(Up);Ys}Vi crossed Z5[6],xc Z5,scan;Vh term,Jn;Ze X5 Lg Bx;Z6 Zc Bl(Yw,Zc a,Zc c Jd=Zz[a-1],v=Zz[c-1],V6[c];Zd Lg[u][y]+Lg[v][x]-Lg[u][x]-Lg[v][y];}Yd pairCuts(Yw,Zc u Yb a=Kj+1,n=0,k[6]Zr a<N)Zb z=0;z<Jz[u];z Hv b=Yi[PREF[24*u+z]Vp]Xc d=abs(b-a)Zr!b||d<2 Xt v=Zz[b-1],V6[b]Xc A=Wy(x,b)+Wy(y,a)Xc B=Wy(u,b-1)+Wy(v,a-1)Xc g=Bl(s,W1-Zc(term*28000*(Za(d)/N+.16*Y0 9,Y0 A,B)))Hu n>=6&&g<=k[5]Xt t=Y0 n,5);Y5 t&&k[t-1]<g)k[t]=k[t-1],Hj[t]=Hj[t-1],--t;k[t]=g;Hj[t]=y;n=Y0 6,n+1);}xc[u]=n;}Wj braid(H8,Zc Yy,Zc bias Jd=Uz(N),x=Kj+1 Zr!xc[u]||x>=N)Lm y=Yi[Hj[Uz(1+Uz(xc[u]))]]Zr x>y)Qh(x,y)Zr!x||x+1>=y)Lm a=0,b=0,c=0,d=Tm Z0=-1e99;Y9<scan;j++){Zu w=Ka Xc i=1+Jf(w Wv*Yy)Wv Xc k=(w&15)<(Zn)bias?i:1+Jf(w>>8 Vp)*Yy)Hw)Xc A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zr!A||A<0||B>=C||D>=N Xt f=w&16?Bl(s,A,C):Bl(s,B,D);ll Xb=(Yn[D]Tz[B])*(Yx[C]Bw[A])-(Yx[D]Bw[B])*(Yn[C]Tz[A])Vo q=f-Xb*Jn;if(q>Z0)Z0=q,a=A,b=B,c=C,d=D,Ki=Xb;Vf!a)Yc Xw=2;Ts=b;V0=d-1;m.j=c;Z4 add=Lu Yb x=Ut-1],y=Zz[j-1],v=Ut],w=Zz[j];Zi l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);T8 l&Ve+(h&Ve);Hr+(h Vt);};add(a,c);add(b,d);Ys}Vh coins[4096];Vi multiK,nShift;Wj fan(H8,Za Ur,Za Z3,Za slack,Za&Wg){Zu a=Ka,b=Ka Xc u=Jf Zu(Zi(a))*N)Wv Zr Zc(a>>Kd(a Hw Vp)*na)Hw];Vk!(a&3)&&Wq)u=BADA[((a Hw Vp)*Wq)Hw]Xc i=Kj+1,e=Lt[a>>35&31],v=e Vp;if(Zc(a>>46&7)<oldP&&Qm>=4){Qx[(a>>56)*Qm>>8 H7 e=v Wm j=Vz Zr i==j||i-1==j)Yc Yr X3=e Hw&&(a>>40&3)?Yr(e Vt:Yr(a>>42&1)Zr X3?Wy(v,i-(i>j))>8:Wy(u,j-(i<=j))>8)Lm x=i==N?N:Ut],y=!j?N:Zz[j-1];ll q=Yn[j]Tz[i],p=Yx[j]Bw[i]Vo P=Xy*Z3*p,Q=Xy*Z3*q;Zc Jm=Zc(a>>43&7)<coalP?(X3?V2[v]:Ul[u]):1+Jf(a>>50)*nShift)>>14)Xc mn=i<j?(X3?j+1:0):j+1,mx=i<j?(X3?N:i-1):i-1;if(mn>mx)Lm k=X3?Y0 mx,j+Jm):Xj mn,i-Jm);Zi l=Zl[Wd,h=Zl[u][x]+Zl[y][v];Vj Vg=Yg*Ke;Za th=1/Ur,Z0=0;Zc kept=-1;Zb t=0;t<multiK;t Hv w=k+(X3?t:-t)Zr w>mx||w<mn)w=X3?mn+t-1:mx-t+1;if(w<mn||w>mx)Xi Zc o=w?Zz[w-1]:N,d=w<N?Zz[w]:N;Zi ge=l+Zl[y][d]+Zl[o][x],L8=h+Zl[o][d]Xc dg=Zc(ge&Xl-Zc(L8&Xl,dr=Zc(ge Jj-Zc(L8 Jj Vo Wr=coins[b&4095]*th;Za z=slack+dg*Vg-dr*2e-6-(Yn[w]Tz Hz*P+(Yx[w]Bw Hz*Q+Wr;if(z>Z0){Z0=z;Wg=Wr;kept=w;Je=dg;Jg=dr;Xi}b>>=12;Vf kept<0)Yc k=kept;V4=Y0{i,j,k});V0=Xj
{i,j,k})-1;Qu=i+j+k-V4-V0-1;Ki=(Yn[k]Tz Hz*p-(Yx[k]Bw Hz*q;Ys}Vi maxBlock,extendC;Jc lift(Yh,Zo&w,Za Wr,Uo,RNG&r Xh=Tn;Yr Xg=b-a<c-b;if(Y0 b-a,c-b)>4||c-a<3)Yc Zu keep[8]={};Z4&Qq=Xg?L1:Lz;Z4 add=Xx v H5*p=&Qq[Lc*v]Uh z=0;z<Lc;z++)keep[z]|=p[z];}Xc l=Xg?b:a,h=Xg?c:b;Yz=Xg?a:b;k<(Xg?b:c);k++)add(Xu)Xc p Z5,t Z5,n=0,f=0;Yr spread=extendC&&Uz(16)<extendC;Zc Q7=-1;Zb d=0;d<h-l;d Hv k=Xg?l+d:h-d-1,x=Xu;Yr force=keep[x>>6]>>(x&63)&1 Zr!force&&spread&&k==Q7){force=Kh add(x);Vf force Y6 n>=maxBlock)Yc t[n++]=x;if(spread&&((Xg?V2[x]:Ul[x])>1))Q7=k+(Xg?1:-1)Lp p[a+f++]=x;Vf!n||!f)Yc if(Xg){Bi(Lr+a,Lr+b,p+a+f);Bi(t,t+n,p+c-n)Lp{Ta(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Bi(Lr+b,Lr+c,p+a+n)Wm dg=0,de=0,Vm=-w.Vw(m),u=Ui(a-1),v=u;ll po=Yn[a],dc T2 i=a;i<=c;i Hv x=i==c?Ui(c):p[i],y=Ui(i);Zi j=sr(u,x),k=sr(v,y);dg+=Zc(j&Ve-Zc(k&Ve;de+=Zc(j Vt-Zc(k Vt;u=x;v=y;if(i==c)Xi Zc d=Wy(x,i)Zr d>8)Yc Vm+=d*w.U6[x];dc+=(po-Yn[Yi[x]])*Ly[x];po+=O[x];Vf H6+dc>B||dg*Ke*Yg-de*2e-6-Z3*dc*Xy+Wr<=Zw*Vm)Yc Bi(p+a,p+c,Lr+a);s.W6(a,c-1);H6+=dc;s.Gi+=dg;s.Ei+=de;s.Hy;w.L9(s,m,Vm);Ys}Vh Bm[65536],therm,baseNoise;Vi lenG,keepG;Jc heatBath(H8,Za Ur,Uo,Za&Wg Yb a=(Wq&&Uz(4)Lj)?(Yi[T3]+1)%N:Uz(N)Xc Wo=Y0 N-a,Uz(16)<keepG?V2[Zz[a]]:1+Uz(lenG))Xc b=a+Wo,V6[b-1],lo0=0,hi0=N-Wo;Zb i=a;i<b;i++Jd=Ut];lo0=Xj lo0,J8-i+a);hi0=Y0 hi0,Qj-i+a)Uh v:Qf[u]H4 Vz<a)lo0=Xj lo0,Vz+1);Vl[u]H4 Vz>=b)hi0=Y0 hi0,Vz-Wo);Vf lo0>hi0)Lm l=Ui(a-1),h=Ui(b);Z4 Xn=Lu){Zi z=sr(i,j);Zd Zc(z&Ve*Yg*Ke-Zc(z Vt*2.e-6;}Vo Q2=Z3*Xy*(Uw),beta0=Z3*Xy*(Up)Vo c0=Xn(l,x)+Xn(y,h)-Xn(l,h)-Q2*Yn[a]+beta0*Yx[a];Zn Vs=Ka Vp;Za T=therm/Ur,ss=0;Zc Qp=-1;Za Z0=c0+T*baseNoise*Bm[Ka Vp]-Y0 2.e-3,Zw*8);Yz=lo0;k<=hi0+Wo;k++Y6(k>=a&&k<=b)||(k<a?k:k-Wo)<lo0||(k<a?k:k-Wo)>hi0 Xt i=Ui(k-1),j=Ui(k)Vo z=Xn(i,x)+Xn(y,j)-Xn(i,j)-Q2*Yn[k]+beta0*Yx[k]Vo nx=Bm[(Vs+k)Vp]*T;if(z+nx>Z0)Z0=z+nx,Qp=k,ss=nx;Vf Qp<0)Yc V4=Y0 a,Qp);V0=Xj b,Qp)-1;Qu=Qp<a?a:b;Wn;Wg=Xj 0.,ss);Ys}Vi invK,invQ Z5[12],nr Z5;Yd Uu{Z9 v Hv n=Tm Qg[12];Ye{if(Xd[Wd<-1e6 Uf x=Xd[Wd-Q2*res[u]Xc t=Y0 11,n)Zr n==12&&x<=Qg[11])Zf Y5 t&&x>Qg[t-1])Qg[t]=Qg[t-1],Tr[t]=Tr[t-1],t--;Qg[t]=x;Tr[t]=u;n=Y0 12,n+1);}nr[v]=n;}}Vi layers;Vh Tb,Lh,recovery;Vh weightR,limitR,pruneR,Tc;Ze array<ll,3>oldKey[24];Vi W7;Vi tick,Bn;Vh caution;Vi dead Bx;Vi nextK,stepK;Z6 Yu turn(Ku,Zh V9&m,Zc Xo Y6 w.U5){Vq;Zd Wm*p=Jt+V4,x=Tw<y){Qo(t,p,Y8*x)Qw,T4;Qo(p+y,t,Y8*x)Lp{Qo(t,T4 Qw+y,p,Y8*x);Qo(p,t,Y8*y)Wm was=w.X9;w.X9+=Xo;Zc Xz=was?w.Y7[V4]:0;ll o=Yn[V4],r=Yx[V4];Yz=V4;k<=V0;k Hv v=Xu;Z4&z=data0[v];Vz=k;Yn[W0=o+=z.o;Yx[W0=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Xd[k]=w.U6[v];w.D[k]=b*Xj 0,Xj l,h));w.Y7[W0=Xz+=w.D[k];Vf w.X9 Y6!was)fill(w.Y7+1,w.Y7+V4+1,0)Zr!was)fill(w.Y7+V0+2,w.Y7+N+1,Xz);Vk Xo)Yz=V0+2;k<=N;k++)w.Y7[k]+=Xo;}s.W5;}Jc Td;Jc Li(Ku,Zh V9&m,Za room,Uo,Zc Wp Y6 Wp==W7)Td=Zq Zc L8=w.Vw(m);oldKey[Wp]={H6,s.Gi,s.Ei};Z4 no=[]Wk{Yc}Xc v=w.Vm(s,m,L8,no)Zr v==w.X7)Yc room-=v*Zw;turn(s,w,m,v)Xc cuts[3]={V4,V4+Tn-Qu,Tn}Xc g=-1;Za low=1e5;Yz:cuts)if(k&&k<N Yb x=Zz[k-1],y=Xu H9 Vo z=(e&Xl*Ke*Yg-.002*((e Jj*Ke)-res[x]-L6[y]Zr z<low)g=k,low=z;Vf g>0 Jd=Zz[g-1],v=Zz[g]Xc limit=Y0 Jz[u],stepK)Xc n=Y0 invK,nr[v])Vo Z0=Wp?-Lh:0.,remain=Tm Bo=Wp?-Lh-limitR*Tc:0.;Za ceiling=Wp?pruneR*Tc:0.;V9 more,backup;Zc arg1=N,arg2=N;Zh Yr branch=Wp&&!Td;Za Xv=Z0,K2=0.;Zc Jo=limit+n;Zc trials=Jo?nextK:0;Zc z0=0,Wo=1;Zc a0=Zz[g-1],b0=Zz[g];Zi L8=Zl[a0][b0]Uh t=0;t<trials;t+=2 Yb z=limit==n?(z0>>1)+((z0
&1)?limit:0):z0;Zc i=g,j=g;if(z<limit)j=Yi[PREF[u*24+z]Vp];Y3 i=Yi[Tr[z-limit]]+1;Zc Jm=Wo Zr++z0==Jo)z0=0,++Wo;if(i==j||i==j+1 Xt a=Y0 i,j),b=Xj i,j)Xc xi=i==g?a0:Ut-1],yi=i==g?b0:i==N?N:Ut],xj=j==g?a0:j?Zz[j-1]:N,yj=j==g?b0:Zz[j];Zi one=Zl[xi][yj],two=L8+(i==g?Zl[xj][yj]:Zl[xi][yi]);ll po=Yn[i],pp=Yx[i],O2=Yn[j]-po,P2=Yx[j]-pp;Zc k0=i>j?Xj a+1,b-Jm):Xj 0,a-Jm),k1=i>j?Y0 b-1,a+Jm):Y0 N,b+Jm)Uh X3=0;X3<2;X3 Hv k=X3?k1:k0;if(k==a||k==b)Zf V9 h;Zc L=h.a=Y0 a,k),D=Xj b,k),C=h.b=a+b+k-L-D;h.c=D-1;if(L==V4&&D-1==V0&&C==cuts[1]Tq!w.U5&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8)Xt xk=k?Zz[k-1]:N,yk=k<N?Xu:N;Zi A=one+Zl[xj][yk]+Zl[xk][yi],Z=two+Zl[xk][yk];h.dGi=Zc(A&Xl-Zc(Z&Xl;h.dEi=Zc(A Jj-Zc(Z Jj;h.dC=(Yn[k]-po)*P2-(Yx[k]-pp)*O2;Za rem=room+h.dGi*Ke*Yg-Kn*h.dEi-h.dC*Z3*Xy;Zc d=w.Vw(h)Zr rem+Zw*d<=Bo Xt p=w.Vm(s,h,d,Xx z){Zd rem<=Zw*z+Bo;}Hu p==w.X7||rem<=Zw*p+Bo Uf Kf=room+deltaF(s,h,1,Z3)Vo K3=Kf-Zw*p;if(K3<=Bo)Zf array<ll,3>Ue{H6+h.dC,s.Gi+h.dGi,s.Ei+h.dEi}Xc ix=Wp;Y5 ix<=W7&&oldKey[ix]!=Ue)ix++Zr ix<=W7 Tq K3>0 Y6!Y1,h))Zf turn(s,w,h,p);Ys}{Z4 weak=Xx x,Zc y Y6 x==N||y==N)Zd 0.;Za q=res[x]+L6[y]H9;Zd q-(e&Xl*Ke*Yg+.002*((e Jj*Ke);}Vo opt=Xj{weak(xi,yj),weak(xj,yk),weak(xk,yi)});K3+=Y0 ceiling,weightR*opt)Zr K3<=H0 Xt x=Zz[L],y=Zz[D-1]Zr tick-dead[x][y]<Bn)K3-=caution*Tc;if(K3<=H0||!Y1,h)Tq K3>Z0 Y6 branch)backup=more,Xv=Z0,K2=remain;Z0=K3;more=h;remain=Kf;arg1=x;arg2=y;}Vk h.a!=more.a||h.b!=more.b||h.c!=more.c){backup=h;Xv=K3;K2=Kf;}Bo=Xj Bo,H0-ceiling);}}Vf more.b Y6 Li(s,w,more,remain,Ls,Wp-1))Ys dead[arg1][arg2]=tick;if(backup.b&&!Td){Td=Kh if(Li(s,w,backup,K2,Ls,Wp-1))Ys}}}V9 inv;inv.a=V4;inv.c=V0;inv.b=cuts[1];inv.dC=-Ki;inv.dGi=-Je;inv.dEi=-Jg;turn(s,w,inv,-v);Yc}Yp Survival{Zc H1=0,n Z5,X1 Z5;Yu L9(Yw){++H1 Qe Jd=Xu,v=Ui(k+1)Zr n[u]&&X1[u]==v)n[u]++;Y3 n[u]=1,X1[u]=v;}}Za strength Y2 J7 n[a]&&X1[a]==b?Y0 1.,Za(n[a])/Xj H1,1)):0.;}}U8;Yp Trellis{using U64=Zu;Ze V3 M=3841,H=8192,K=12288,J=4096;Yp Arc{J1 v,Q7;};Yp Front{Zc tail,Yt;Za score;};Yp Set{U64 Ue;Zc head;ll U9;U64 sig;};Yp Map{Set Ws[M+1]Xc Yv=0;Zc Qq[H]={};X5 Wt[4][J],Yt[4][M+1];Yu Wu){Yv=0;memset(Qq,0,sizeof(Qq));memset(Wt,0,sizeof Wt)Wm slot(U64 x){Zn g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Y5 Qq[g]&&Ws[Qq[g]].Ue!=x)g=(g+1)&(H-1);Zd g Wm add(U64 x,U64 sig=0 Yb&i=Qq[slot(x)]Zr!i){i=++Yv;Ws[i]={x,-1,0,sig};Ud<4;b++H5&w=Wt[b][(sig>>(b*12))&(J-1)];Yt[b][i]=w;w=i;}}Zd i;}}tables[2];Front line[2][K];Arc choice Z5[K];X5 p[M]Z5;U64 Ue[512],Qz[M],tag Z5,K4[M]Xc n=0;Zc Bp=3840;Za Xz=0.283,Yt=Xz;Trellis(){RNG r(93979)Uh z=0;z<512;z++){Ue[z]=(Ka&~511ull)|z;if(z<505)tag[z]=Ka&~(U64(J-1)<<((z&3)*12));}}Yu save(Yw,Za Vc Y6 Vc<Yt||n>=Bp||n>=M-1)Zd;copy_n(Jt,N,p[n++]);Yt+=(.985-Xz)/Bp;}Yu solve(Zk,Za Te,Zc Wa=0,Za Z3=1.){copy_n(Jt,N,p[n])Xc r=n+1-Wa;Wb(Qz,r,0);Wb(K4,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->Wu);x->Ws[x->add(0)].head=0;u[0]={N,-1,0}Vo Wh=Yg*Ke;Za Z0=We;Zc end=-1,idx=-1;Za Wg=0;Z4 w=[&]Y2{Zi h=Zl[a][b];Zd(h&Xl*Wh-(h Jj*Kn;}Xc by[M]Qe Y6!(k&3)&&Zv>Te)Xi y->Wu);Y9<r;j Hv v=p[j+Wa][k];Qz[j]^=Ue[v];K4[j]^=tag[v];by[j]=y->add(Qz[j],K4[j])Wm q=0;Zc ref=Xu,Q3=k?Zz[k-1]:N;Wg+=w(Q3,ref)Tz[k]*Ly[ref]*Xy*Z3;Zb h=1;h<=x->Yv;h++){Set&Q6=x->Ws[h]Zr Q6.head<0)Zf Ud<4;b++)Zb t=y->Wt[b][(Q6.sig>>(12*b))&(J-1)];t;t=y->Yt[b][t]){U64 Xo=Q6.Ue^y->Ws[t].Ue;Zc z=Xo&511 Zr(z&3)!=b||z>=N||Xo!=Ue[z]||lo[z]>k||hi[z]<k Uf Kf=-1e30;Zc arg T2 i=Q6.head;i>=0;i=u[i].Yt Qi f=u[i].score+w(u[i].tail,z)Zr f>Kf
)Kf=f,arg=i;}Kf-=Q6.U9*Ly[z]*Xy*Z3;Set&to=y->Ws[t];to.U9=Q6.U9+O[z]Zr q>=K)Zf choice[k][q]={(J1)z,(J1)arg};v[q]={z,to.head,Kf};to.head=q;if(t==by[r-1]Yb X1=k+1<N?Zz[W0:N;Za f=Kf-Wg+w(z,X1)-w(ref,X1)Zr f>Z0)Z0=f,end=k,idx=q;}++q;}Vf!q)Xi Qh(J9;Qh(x,y);Vf end<0)Zd;Z4 ans=Zz;Yz=end;k>=0;k--H5 a=choice[k][idx];idx=a.Q7;ans[k]=a.v;Vf X4(ans)&&scoreF(ans)>s.F()+We Y6 fullCost(ans)<=B)s.Wu ans),Yj Vk Z3<2.5&&Zv<Te)solve(s,Te,Wa,Z3==1.?1.5:2.5);}}};Ze Trellis net;Yp Flow{Zu known Z5[8]={};X5 Q7 Z5={},Le Z5={}Xc periods=Tm turn=1.,nov=1.,response=1.,switched=-1.;Yu observe(Yw,Za Xp Yb dif=0,add=0,dist=0 Qe Jd=Xu,v=k==Hx?N:Zz[W0;Zu&Qq=known[u][v/64],h=Qb(v&63);dif+=v!=Q7[u];add+=!(Qq&h);Qq|=h;dist+=Y0 12,abs(Le[u]-k));Le[u]=k;Q7[u]=v;Vf++periods==1)Zd;Za z=dif+.03*N;turn+=.2*(Za(dif)/N-turn);nov+=.2*(add/z-nov)Vo movement=V7 dist/(9.*z)-(1.23-.46*Xp),-.55,.55);response=exp(0.5625*movement)Vo detect=nov;if(switched<0&&Xp<Tb&&Xp>=.18&&detect<0.07){switched=Xp;Tb=Xp;}}}Kw;Yp Pivot{Zc mode=1,extent=12,outer=5;Zc every=2048,bias=5;Za heat=.35,Xz=.28;Yp Option{ll Xb;Za Ue;Zc cut,K3,risk,Xo;};Yp List{Option a[16]Xc n,edge;Yu put(Option q Yb j=n++;Y5 j&&a[j-1].Ue<q.Ue)a[j]=a[j-1],--j;a[j]=q;}};Yp Pick{V9 m;Zc mid=0,Xo=Tm Xn=0,Ue=0;};Vh jitter(Za amp,Zn seed,Zc u,W3 amp*Bm[((seed^Zn(u*509+v))*0x9e3779b9u)Hw];}Yr choose(Yw,Zh Zo&w,Zc h,Uo,Za Wr,Za scatter,Zn seed,Pick&ans){List X2[41],Xg[41]Xc sizes[2]={};Vj Wh=Yg*Ke;Zh Yr clean=Ba+s.G>=1.;Ua f=Zz[h-1],t=Zz[h];Zn Bh=Zl[f][t]Uh X3=0;X3<2;X3 Hv n=X3?N-h:h;Z4 groups=X3?Xg:X2;Zb Q8=0;Q8<=Y0 n-1,extent);Q8 Hv i=X3?h+Q8:h-Q8;Zc u=X3?Ut]:Ut-1]Zr Wy(u,h-1+X3)>8||(!Q8&&mode==2))Zf Z4&q=groups[sizes[X3]];q.n=0;q.edge=u Zr!Q8)q.put({0,0,h,0,0,0});Y3 Zb Wo=1;Wo<=Y0 n-Q8,outer);Wo Hv c=X3?i+Wo:i-Wo;V9 m;V4=X3?h:c;Qu=i;V0=(X3?c:h)-1 Zr!Y1,m))Xi Zc Xo=w.Vm(s,m,w.Vw(m),[]Wk{Yc}Hu Xo==w.X7 Xt p=c?Zz[c-1]:N,d=c<N?Zz[c]:N;Zn L8=Zl[p][d]+Zl[Ut-1]][Ut]];Zn Lf=X3?Zl[p][t]+Zl[Ut-1]][d]:Zl[p][Ut]]+Zl[f][d]Xc g=Zc(Lf&Xl-Zc(L8&Xl,r=Zc(Lf Jj-Zc(L8 Jj;ll money=(Yn[Tn]Tz Hz*(Yx[i]Bw[V4])-(Yx[Tn]Bw Hz*(Yn[i]Tz[V4]);q.put({money,g*Wh-r*Kn-money*Z3*Xy-Xo*Zw,c,g,r,Xo});Vf q.n)++sizes[X3];}}Xa<sizes[0];a++)Ud<sizes[1];b++H5&x=X2[a];Z4&y=Xg[b]Xc u=x.edge,v=y.edge Zr(u==f&&v==t)||(mode==3&&u!=f&&v!=t))Zf Zn e=Zl[Wd Xc g=Zc(e&Xl-Zc(Bh&Xl,r=Zc(e Jj-Zc(Bh Jj Vo center=g*Wh-r*Kn+Wr;Za noise=jitter(scatter,seed,J9 Vo Qy-1.e-12;Ya<x.n;i++H5&l=x.a[i]Zr clean&&l.Ue+y.a[0].Ue<cutoff)Xi Y9<y.n;j++H5&z=y.a[j]Zr clean&&l.Ue+z.Ue<cutoff)Xi V9 m;V4=l.cut;V0=z.cut-1;Qu=Kj+1;m.j=Vz;Je=g+l.K3+z.K3;Jg=r+l.risk+z.risk;Ki=l.Xb+z.Xb;Zc Xo=l.Xo+z.Xo;Za d=Uc,1,Z3)-Zw*Xo;if(d+Wr<=0 Uf X9=d+Wr+noise;if(X9>ans.Ue)ans={m,h,Xo,d,X9},Qy-1.e-12;}}}Zd ans.mid!=0;}Yd apply(Ku,Zh Pick&ans H5&m=ans.m;Zc h=ans.mid;Z4 b=Lr Zr Qu<h)rotate(b+V4,b+Qu,b+h)Zr m.j>h)rotate(b+h,b+m.j,b+Tn);T5 s.W5;w.L9(s,m,ans.Xo);}Yr drive(Ku,RNG&r,Za Ur,Uo Yb h=1+Uz(Hx)Zr Wq&&Uz(8)<bias)h=Y0 Hx,Yi[T3]+1);Pick a;Zn seed=Ka Zr!choose(s,w,h,Ls,coins[seed&4095]/Ur,heat/Ur,seed,a))Yc apply(s,w,a)Zr!w.X9)Yj Ys}};Yd refreshValues(Yw){Xa<N;++a){BESTV[a]=-1e9;Zb c:X6[a])BESTV[a]=Xj BESTV[a],sv(a,c)*Yg Uv(a,c)-L7*L6[c]);}}Yd mirror(Ku,Zn Zs){Bc=!Bc;Qh(O,Ly);Qh(Qf,T9);Qh(Lz,L1);Ta(topo.Ym,topo.Ql);Vx Yb l=lo[i];lo[i]=Hx-hi[i];hi[i]=Hx-l;data0[i]={Zc(O Hz,H3};Qh(res[i],L6 Hz;xc[i]=0;Y9<i;j++){Qh(SR[i*N+j],SR[j*N+i]);Qh(Lg[W4,Lg[j]Hz;Qh(tax[W4,tax[j]Hz;Qh(Xd[W4,Xd[j]Hz;Qh(dead[W4,dead[j]Hz;}}Zb t=0;t<Qm;t Hv a Z5;
Wb(a,N,-1);Yf Yb Qx[t]Zr v>=0)a[v]=u;}Ye Y4.Yt[u][t]=a[u];}Y4.indexRows();Z4 flip=[&](Zp&x){Ta(x.p.Ym,x.p.Ql);x.W6(0,Hx);};Qh(V2,Ul)Zr U8.H1){Survival tmp{};tmp.H1=U8.H1;Wb(tmp.X1,N,-1)Kv Yb b=U8.X1[a]Zr b>=0)tmp.X1[b]=a,tmp.n[b]=U8.n[a];}U8=tmp;Vf Kw.periods Yb L8 Z5;Wb(L8,N,N)Kv){L8[Kw.Q7[a]]=a;Kw.Le[a]=Hx-Kw.Le[a];}copy_n(L8,N,Kw.Q7)Kv){Kw.known[a][N/64]&=~(Qb(N%64));Ud<a;b++H5&x=Kw.known[a][b/64];Z4&y=Kw.known[b][a/64]Zr((x>>(b%64))^(y>>(a%64)))&1)x^=Qb(b%64),y^=Qb(a%64);}}}flip(s);flip(K1);w.Wu s)Qe)w.Y7[W0=w.Y7[k]+w.D[k];Ya<Hf;i++)Ta(net.p[i],net.p[i]+N)Xc lower Z5,upper Z5;Yf Yb a=J8,b=Qj Uh v:Qf[u])a=Xj a,Vz+1);Vl[u])b=Y0 b,Vz-1);lower[u]=a;upper[u]=b;}Vj local=.47,dis=.65,Xb=.72;Ye V8(Xd[Wd>-100. Yb i=Kj,j=Vz;Z4 penalty=Xx a,Zc k,Zc d Yb Qp=k-(d<k)Vo charge=Za((Yn[k]Tz[d])*Ly[a]-(Yx[k]Bw[d])*O[a])*Xy;Zc Jm=Xj 0,Xj lower[a]-Qp,Qp-upper[a]));Zd Xb*V7 charge,-.4*Tc,2.*Tc)+dis*Tc*Y0 1.,.24*Jm);}Vo fee=Y0 penalty(u,j,i),penalty(v,T1,j));Xd[Wd=sv(J9*Yg-Kt(J9-.075*To-local*(fee+Tc*.55*abs(i-j)/N);}Jk;Jv;}Ze V3 archEvery=32,archLen=5;Ze constexpr Za archStart=.29,archHeat=1.3;Jc arch(Ku,RNG&r,Za Ur,Uo Jd=Uz(N)Zr Wq&&Uz(3)Lj)u=T3 Xc v=Lt[Uz(32)]Vp;if(Uz(3)Lj&&nr[u]){v=u;u=Tr[Uz(Y0 nr[v],5))]Wm b=Kj+1,c=Vz Zr b+2>c)Lm l=Y0 b,1+Uz(archLen)),q=Y0 N-c,1+Uz(archLen)Hu Uz(2))l=Ul[u]Zr Uz(2))q=V2[v]Xc a=b-l,d=c+q;if(a<0||d>N)Lm lo0=Xj{b+1,J8-4,V5-5}),hi0=Y0{c-1,Qj+6,Vu+5}Hu hi0<lo0)Yc ll L=Up,R=Yn[d]Tz[c],P=Uw,Q=Yx[d]Bw[c]Xc V6[d-1],i=a?Zz[a-1]:N,j=d==N?N:Zz[d],f=Zz[b],t=Zz[c-1];Zn add=Zl[i][f]+Zl[t][j]+Zl[Wd;Zn sub=Zl[i][x]+Zl[u][f]+Zl[t][v]+Zl[y][j]Vo temp=archHeat/Ur;Za Z0=0;Pivot::Pick ans;Zb h=lo0;h<=hi0;h Hv k=Zz[h-1],z=Zz[h];Zn A=add+Zl[k][x]+Zl[y][z],B0=sub+Zl[k][z];V9 m;Ts=b;m.j=c;V0=d-1;Je=Zc(A&Xl-Zc(B0&Xl;Jg=Zc(A Jj-Zc(B0 Jj;Ki=(Yn[h]Tz[b])*P-(Yx[h]Bw[b])*L+(Yx[c]Bw[h])*R-(Yn[c]Tz[h])*Q;Za K2=coins[Ka&4095]*temp;Za raw=Je*Yg*Ke-Jg*2.e-6-Ki*Z3*Xy+K2;if(raw+Zw*w.Vw(m)<=Z0)Zf V9 p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;Z4 no=[]Wk{Yc}Xc X2=w.Vm(s,p,w.Vw(p),no)Zr X2==w.X7 Xt Xg=w.Vm(s,p2,w.Vw(p2),no)Zr Xg==w.X7 Uf Xo=Uc,1,Z3)+K2-Zw*(X2+Xg)Zr Xo<=Z0||!Y1,p)||!Y1,p2))Zf Z0=Xo;ans={m,h,X2+Xg,Xo,Xo};Vf!ans.mid)Yc Pivot::apply(s,w,ans)Zr!w.X9)Yj Ys}Yp Drift{J1 lag[32]Z5;Zc at=Tm ema=-1;Za observe(Yw,Zc n,Za goal,Zc Km,Za Tf,Za Q2 Yb different=0,index=at++%n;Vx Jd=Ut],v=Ui(T1);different+=lag[index][u]!=v;lag[index][u]=v;Vf at<=n)Zd 1.;Za Bq=(different+.05*N)/(Km+.05*N)Vo ref=(N*(1.-exp(-Tf*8192*n*.46/N))+.05*N)/(goal+.05*N)Vo rel=V7 Bq/ref,.35,2.5)Zr ema<0)ema=rel;ema+=.17*(rel-ema);Zd pow(ema,Q2);}}drift;Yd anneal(Zk,X8,Ll,Za heat=Uk,Za mu0=Bb Y6 heat>.5&&N>=50)K0(Qn+s.G));Vj curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;Ua mode=1,Yy=4,bias=6;Vj factor=2.09,initprice=0.71,pEnd=0.747;scan=2;term=.6;Za qq=1./L4;Jn=29000/(qq*100+.002);U2){xc[i]=0;Y9<N;++j)Lg[W4=Zc(Jn*(qq*sv(i,j)-Kt(i,j)));}Jn*=Xy;Vj live=0.874,kept=1.4,rho=.27,Ky=.05;Za ema=-1;Zc hist Z5;Vx)hist[Ut]]=Ui(T1);Ua chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Za&d:Bm Qi u=(Zt(1048576)+.5)/1048576.;d=-log(-log(u));}weightR=.9;limitR=.5;pruneR=.7;Tc=Uq;layers=7;recovery=2.18;nextK=30;stepK=5;Tb=.34;Vj grantW=0.76,gateW=1,radiusW=1.5;Ua freq=8;caution=.6;Bn=17;Vj lose=2.52;invK=stepK;if(invK&&N>=50)Uu Vo Xp=0;Vj ramp=lose*1.875,pivot=.018;Ua liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Ya<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP
=5;conf=1.5;Q3=.06;rent=.05;Zh Yr adapt=N>=20,Xq=heat>0.5;if(Xq){Qm=Y4.slot=0;Wb(V2,N,1);Wb(Ul,N,1);}Za Vg=0.001+38.0*Y0 0.01,Yg)Vo T0=adapt?Vg*(Xq?0.38:0.135):heat*estimateT0(s,Vb,1)Vo Tend=adapt?Vg*0.055:T0*1e-4;Za Ur=Uk/T0,adj=Bb;long X1=Tm Xz=Zv,invDur=Uk/Xj 1e-9,Z2-Xz);Yj long Vy=0,Vd=0;Zo Ht;Zp peak;Za K5=-Z8;Zc arcs=0 Zj Zh Z4&Qq:T9)arcs+=Zc(Qq Yl);Zh Zn Zs=N<50?0u:(4*arcs<N?6:13);Ua fq=15-mode;if(Zs)initQ(Zs);Yr H2=Hg&&H6<=B;if(H2){Wb(Ht.U6,N,4);Ht.Wu s);Ht.U5=Kh Ye if(J8||Qj!=Hx)Ht.U5=Zq}Za control=Uk;Zc Wi=0;Vj extra=(Hg)?initialExtraPrice(s):Bb;Za Zw=Bb,Z3=Uk;Z4 Tg=[&](){H2=Zq if(!Wz)Zd;Z4 p=Q0(Zz)Zr X4(p)&&Ux<=B)s.Wu p);Y3 s=K1;Wz=0;Yj}Vo Jp=.625;Za Th=.45;Za wave=.34,wake=0;Zc pairA Z5,pairB Z5,paid Z5,np=0;Z4 clearWave=[&](Y6!Q5)Zd;Ya<np;i Hv a=pairA[i],b=pairB[i];SR[a*N+b]-=Zn(paid Hz<<17;Zl[a][b]-=Zn(paid Hz<<19;}Q5=Zq np=0;Lx.syncGE(Hu!Wz)Yj};constexpr Za sens=.92,goalTune=1.1,startLag=.28;V3 tau=15;Ze Pivot dual;RNG pivotRng(Vb.s^0xabb195c18ULL)Zj;;Vd++Y6(Vd&255)Lj Qi t=Zv;tick=1+Bn+Zc(Vd>>10)Lw*invDur;Xp=Vc;if(Q5&&(Vc>=wake||Vc>=Th||Vc>=Jp||Vc>=.965))clearWave(Hu H2&&!Q5&&Vc>=wave&&Vc<.925&&Vc+.01<Th&&Vc+.009<Jp){wave=Vc+.036;wake=Vc+.007;Zc amount=V7 Zc(1.8e6/Ur),60,520);Yz=1;k<N;k Hv a=Zz[k-1],b=Xu Zr Bj[a]<8||pivotRng.Z1(10)Uf loss=res[a]+L6[b]-sv(W1*Yg+Kt(W1 Zr loss<-.55*Tc)Zf pairA[np]=a;pairB[np]=b;paid[np++]=amount;SR[a*N+b]+=Zn(amount)<<17;Zl[a][b]+=Zn(amount)<<19;}Q5=Kh Lx.Hy;Vf H2&&Vc>=Th&&Vc<.956&&!(Vd&16383)){Th+=.25;mirror(s,Ht,Zs);K5=-1e20;Z4 invert=[](Z4 Qq Yb Q7 Z5;Wb(Q7,N,-1);Vx)if(Qq[i]>=0)Q7[Qq[i]]=i;copy_n(Q7,N,Qq);};invert(hist);Yk<Y0 tau,drift.at);k++)invert(drift.lag[k]);Vf H2&&Vc>=archStart&&!(Vd&(archEvery-1)))Y9<Xj 1,256/archEvery);j++)Vy+=arch(s,Ht,Vb,Ur,Ls)Zr H2&&dual.mode&&Vc>=dual.Xz&&Vc<.982&&!(Vd&(dual.every-1))&&dual.drive(s,Ht,pivotRng,Ur,Ls))++Vy;if(Hg&&Vc>=.08+U8.H1*.15)U8.L9(s)Zr Hg&&!(Vd&16383))Kw.observe(s,Vc)Zr Hg Y6!Hf&&Vc>=net.Yt){K0(Yg);Jk;}net.save(s,Vc);Vf Hg&&Vc>=Jp&&Vc<.975&&!U1){Jp+=.085;Zp b=K1;Za f=U4;net.solve(b,Z2,Xj 0,Hf-960)Hu U4>f+We&&U4-s.F()+Zw*Wz>(Z3-1)*(K1.Xb-H6)*Xy){s=K1;if(H2){Wz=0;Ht.Wu s);}}Vf N>=20&&(Vd&16383)Lj Y6!Vd||(Vd&Ve==0)Jv;Vf Zs Y6(Vd&8191)Lj)updateCoalitions(s,Vb)Zr Xq&&(Vd&4095)Lj Qi f=s.F(Hu f>K5){peak=s;K5=f;Vf(Vd&Ve==0){Y4.save(peak);K5=-Z8;}Vf(Vd&511)Lj Jd=Jf Vd>>8)%N);rerank(s,u);rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,Zs);fillQ((u+1)%N,Zs);Vf Xq)Z3=Uk+initprice*extra*Xj Bb,Uk-Vc/pEnd);Vk mu0>Bb)Z3=Uk+mu0*Xj Bb,Uk-1.2*Vc);Vf H2 Qi u=Vc/stopsoft;if(u>=Uk)Tg();Y3{if(Vd&&!Wz)++Wi;if(Vd&&(Vd&8191)Lj){control=V7 control*exp(.10*(CH*.18-Wi/32.0)),.04,4.0);Wi=0 Zr!Ht.U5&&(Vd Vp)Lj)Ht.adjust(s);}Zw=Vg*.075*.25*control*pow(2.0/.075,u*u);}Vf adapt&&Vd&&(Vd&8191)Lj Qi rate=(Vy-X1)/8192.0;Za decay=Zs&&Xq?fade:0.01;Za Tf=factor*(Zs?1.2:Uk)*(Xq?0.019:0.003)*pow(decay,Vc*(1+curve*(1-Vc))*cooldown)Xc changes=0;Vx Yb&h=hist[Ut]],v=Ui(T1);changes+=h!=v;h=v;}Za goal=N*(1-exp(-kept*Tf*8192/N))Vo Bq=changes/(goal+.02)Zr Hg){Bq*=Kw.response;if(Vc>=startLag)Bq*=goalTune*drift.observe(s,tau,goal,changes,Tf,sens);Vf ema<0)ema=Bq;ema+=(Bq-ema)*rho;Za step=V7-Ky*log(.025+live*ema+(1-live)*rate/(Tf+1e-6)),-.06,.06);adj=V7 adj+step,-1.8,Uk);X1=Vy;}Ur=Uk/(T0*pow(Tend/T0,Vc)*exp(adj));}Lh=recovery/Ur;V9 m;Za Wg=-1;if(Zs&&Vd%GRate==0 Y6!heatBath(Ju,Ur,Z3,H2?Zw:0,Wg))Zf}Vk Zs&&(Vb.s>>60)<(Zn)mode Y6!((Vb.s&7)?braid(Ju,Yy,bias):four(Ju,Yy,bias)))Zf}Vk Zs&&
Jf Vb.s>>60))<mode+fq Y6 Wk(Vb.s>>48&15)<chance Y6!fan(Ju,Ur,Ls*Y0 10,Wz),Wg))Zf}Vk!quick(Ju))Zf}Vk!propose(Ju,Zs)Uf d=Uc,1,Z3)Zr H2 Yb L8=Ht.Vw(m)Vo Wr=Hs;Z4 rescue=[&](Za bump Y6 Xw||Xp<pivot)Zd;Za grant=Wr*(lose+Xp*Xp*ramp)Zr Xp>=Tb+.01&&d+grant<=bump&&Jf Vb.s>>34)&15)<freq Y6 d+grant+radiusW*Tc<=bump)Zd;Z4 loss=[&]Y2{if(a<0||b>=N)Zd 0.;Zc V6[b]H9;Zd res[x]+L6[y]-(e&Xl*Ke*Yg+(e Jj*Kn;}Vo opt=Xj{loss(V4-1,Qu),loss(V0,V4),loss(Qu-1,Tn)});grant=gateW*grant+grantW*opt;Vf d+grant>bump&&Y1,m)){Yp Hit{Zn Ue;Zc when;Za Wr;};Ze Hit table[32768];Zn Ue=(Zz[V4]*509u+Zz[Qu])*509u+Zz[V0];Ue=Ue*509u+Zz[Qu-1];Hit&e=table[(Ue*2654435761u)>>17]Zr e.Ue==Ue&&Vy-e.when<680&&Wr<e.Wr+.6/Ur)Zd;W7=Xp>=Tb?layers:0;if(Li(s,Ht,m,d+Wr,Ls,W7)){++Vy Zr!Wz)Yj}Y3 e={Ue,Zc(Vy),Wr};}}Zr d+Wr+Zw*L8<=0){rescue(0);Zf}Z4 U7=Xx x){Zd d+Wr<=Zw*x;}Xc Xo=Ht.Vm(s,m,L8,U7)Zr Xo==Zo::X7||U7(Xo)Y6!Xw&&Xp>=pivot Yb z0=Zz[V4],z1=Zz[Qu]Xc pay=Ht.U5?0:Ht.Xd[V4]*Ht.Xe(z0,V4+Tn-Qu)+Ht.Xd[Qu]*Ht.Xe(z1,V4);rescue(Zw*(pay-L8));}Zf Vf!(Xw==2?fourPrec(W2:Xw?Kz(W2:Y1,m))Y6!Xw&&Zc(Vb.s>>50&15)<liftR&&lift(s,m,Ht,Wr,Ls,Vb)){Vy++Zr!Wz)Yj}Zf Vf!Xw)turn(s,Ht,m,Xo);Y3{Vq;Ht.L9(s,m,Xo);}}Y3{if(d<0&&d+(Hs)<=0 Tq!Q4(W2)Zf Vq;}Vy++Zr!Wz&&(d>0||H2||Z3!=Uk)&&H6<=B)Yj}clearWave();Tg();Yj Wq=0;}Ze uint16_t J2 Bx;Vi Vn=0;Yd buildNetEdges(Y6!Hf){Vn=0;Zd;}U2)memset(J2[i],0,sizeof(uint16_t)*N)Uh r=0;r<Hf;++r){Zh X5*Qq=net.p[r];Yk+1<Hi)J2[Qq[k]][Qq[W0]++;}Vn=Hf;}Lk J3 Y2{if(a<0||b<0||a>=N||b>=N||!Vn)Zd Bb;Zd Y0 Uk,Za(J2[a][b])/Vn);}Yp Band{using U64=Zu;Yp Kg{U64 a,b;Kg operator&(Kg x)J7{a&x.a,b&x.b};}Kg operator|(Kg x)J7{a|x.a,b|x.b};}Yu mark(Zc k){(k<64?a:b)|=Qb(k&63);}Yu del(Zc k){(k<64?a:b)&=~(Qb(k&63))Wm Wt()J7 a?Xm(a):64+Xm(b)Wm pop(Y6 a Yb i=Xm(a);a&=a-1;Zd i Wm i=Xm(b)+64;b&=b-1;Zd i;}Yr has(Zc k)J7((k<64?a:b)>>(k&63))&1 Wm Yv()J7 Br(a)+Br(b);}operator Yr()J7 a||b;}};Ze Kg Y7(Zc i){Zd{i<64?(Qb i)-1:Hc,i<=64?0ULL:(Qb(i-64))-1};}Ze V3 M=128,H=1<<16,W=1024,K=24;Yp Job{Zc at,to,early,late,Q6,X1,Wo,Z2;ll o,p;Kg Qf,pref;};Yp Line{Kg rem,due;Zc tm,X1;Zn hash;Za Xn;};Yp Ed{Za raw,f;Zn code;Zc src;J1 J4;};Yp Back{J1 father,J4;}Xc Yy=244,degree=15,Jo=112,cap=6;Za W8=1.;Za fee=0.188,noise=.044,alpha0=.24,disp=.12;Zc cutbin[W*(K+8)]Vo margin=.11,bins=126;Za noise0[4096]Vo wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Z5={}Xc tries=5,land=2;Za breadth=1.04,capRange=.6,wide=1.4;Hl>select(Yw,X8 Yb n=Y0{N,126,Jo/2+Zt(Jo)}Hu Qd>=chance Yb Xz=Zt(N-n+1)Zr Zt(5)Lj)Xz=Zt(2)?0:N-n;Wb(brk,N,1);Zd{Xz,Xz+n}Wm Yv=Y0 land,(n+10)/11)Vo K6=Uq,cash Z5,Kf Z5;Zc Ko Z5,center[2]Xc X2=N,Xg T2 i=1;i<N;i Hv a=Ut-1],b=Ut]Vo ev=sv(W1*Yg-Kt(W1;cash[i]=(ev-grip*(res[a]+L6[b]))/K6+mix*(Vn?J3(W1:U8.strength(W1);Ko[i-1]=i;}cash[0]=.5;Za g=1.e6;Zc Wt=Zt(N),Xv=Zt(N)Uh r=0;r<tries;r Hv i=1+Zt(Hx),a=Ut-1]Xc num=Y0 Jz[a],14)Zr!num Xt u=X6[a][Zt(num)]Xc j=Kj Zr!j||abs(j-i)<n/6||abs(j-i)>capRange*N Uf b=cash[i]+cash[j]+(res[a]+L6[u]-sv(a,u)*Yg+Kt(a,u))/K6;if(b<g)Wt=i,Xv=j,g=b;}center[0]=Wt;center[1]=Xv;Za fuzz=wobble*(.5+Qd)Vo w=wide*Y0 N,Xj n,Zc(n*(1+Qd))))Uh i=1;i<N;++i Yb d=N;Y9<Yv;j++)d=Y0 d,abs(i-center[j]))Vo z=(d*Yv-.42*n)/w;Za near=z;Kf[i]=near+breadth*cash[i]-fuzz*Bm[Va Vp];brk[i-1]=0;}J0(Ko,Ko+n-1,Ko+Hx,[&]Y2{Zd Kf[a]<Kf[b];});Yk<n-1;k Hv i=Ko[k];X2=Y0 i,X2);Xg=Xj i,Xg);brk[i-1]=1;}X2=Xj 0,X2-1);Xg=Y0 N,Xg+1)Zr X2<n/6)X2=0;if(N-Xg<n/6)Xg=N;Zd{X2,Xg}Wm K7=0,tab[H]={},loc[H],own Z5,Q9[M],Um;Zn Ue[M]Vo Xn[M][M],share[M],Q3[M],Wh,K6;ll po[M],pp[M]Xc pi
[M];Job J4[M];Ed pool[W*(K+8)];Line X0[W],after[W];Back route[M][W];Band(){RNG gen(212733)Zj Z4&x:Ue)x=gen.Yt();}Za w Y2 Zh{Zi e=Zl[a][b];Zd(e&Xl*Wh-(e Jj*Kn;}Yu prepare(Yw,X8,Zc l,Zc r,Yr Ty){K6=Uq;Wh=Yg*Ke;Zc m=0;Wb(own,N,-1)Uh i=l;i<r;Yb j=T1;Y5 j<r&&!brk[j-1])++j;Job&z=J4[m++];z.at=i;z.to=j;i=j;}Um=m;if(Ty)Ta(J4,J4+m);po[0]=pp[0]=pi[0]=0;Ya<m;i++H5&z=J4[i]Xc a=z.at,b=z.to;Zc low=0,K5=N;Wl Jd=Xu;own[u]=i;low=Xj low,J8-k+a);K5=Y0 K5,Qj-k+a);}z.Wo=b-a;z.early=Ty?r-K5-z.Wo:low-l;z.late=Ty?r-low-z.Wo:K5-l;z.o=Up;z.p=Uw Zr Ty)Qh(z.o,z.p);z.Q6=Zz[Ty?b-1:a];z.X1=Zz[Ty?a:b-1];po[T1]=po[i]+z.o;pp[T1]=pp[i]+z.p;pi[T1]=pi[i]+z.Wo;Q9[i]=i;}sort(Q9,Q9+m,Lu){Zd J4[i].late<J4[j].late;});Ya<m;i++)J4[Q9[i]].Z2=i;Zc Vw=l?Zz[l-1]:N,Yt=r<N?Zz[r]:N;J4[m].X1=Ty?Yt:Vw;J4[m].Q6=Ty?Vw:Yt;Z4 arc=[&]Y2{Zd Ty?w(b,a):w(W1;};Xa<=m;a++Jd=J4[a].X1,b=a==m?0:a+1,v=J4[b].Q6;Za z=arc(J9;Q3[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(Ty?L6[u]-res[v]:res[u]-L6[v]))+alpha0*(Ty?L6[u]:res[u]));}Ya<=m;i++){Job&d=J4[i];d.pref={};d.Qf={}Zr i<m)Yz=d.at;k<d.to;k Hv v=Xu;Zb a:(Ty?T9[v]:Qf[v])H4 own[a]>=0&&own[a]!=i)d.Qf.mark(own[a]);}Za Qg[K]Xc nn=0,ind[K]Xc k=i==m?0:T1;Y9<=m;j++Qi Vm=arc(d.X1,J4[j].Q6)-Q3[j]+share[j?j-1:m]-share[i];Xn[W4=Vm/K6;if(Vn&&j!=m&&j!=i&&j!=k Qi ns=Ty?J3(J4[j].Q6,d.X1):J3(d.X1,J4[j].Q6)Zr ns>0.01)Vm+=0.12*K6*ns;Vf j==m||j==i||j==k Uf z=Vm-disp*K6*(.014*abs(pi[k]-pi[j])+.2*Y0 4,Xj{0,J4[j].early-pi[k],pi[k]-J4[j].late}))Hu nn==degree&&Qg[nn-1]>=z Xt t=Y0 nn,degree-1);Y5 t&&Qg[t-1]<z)Qg[t]=Qg[t-1],ind[t]=ind[t-1],--t;Qg[t]=z;ind[t]=j;nn=Y0 nn+1,degree);}Y9<nn;j++)d.pref.mark(ind[j]);}}Yu scan(Zk,X8,Zc l,Zc r,Yr Ty,Za Te){prepare(s,Vb,l,r,Ty)Xc m=Um;Line*x=X0,*y=after;x[0]={Y7(m),Y7(m),0,m,0,0}Xc n=1,Z0=-1,ix=Tm K5=1.e-12,low=-1.;Zc owner=0,id0=-1;Za ev=fee*K6*(.4+1.2*Qd),eta=noise*K6*1.7*Qd Vo inv=W8*Xy/K6;ev/=K6;eta/=K6;Ya<4096;i++)noise0[i]=eta*Bm[Va Vp];Yk<m&&n;k++Y6!(k&3)&&Zv>Te)Xi Zc num=0;K7++Xc counts[256]={}Vo floor=low-margin;Kg suffix={~Y7(k+1).a&Y7(m).a,~Y7(k+1).b&Y7(m).b};Y9<n;j++H5&t=x[j];Kg a=t.rem;Zc w=Q9[t.due.Wt()],expires=J4[w].late,at=t.tm;if(expires<at Xt v=t.X1;Kg heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Xc gaps=heads.Yv();Kg Kp=(heads|J4[v].pref)&a;Zc Bh=heads.Wt(Hu Bh+1<m&&a.has(Bh+1))Kp.mark(Bh+1)Zr expires==at)Kp={},Kp.mark(w);Y5 Kp Yb i=Kp.pop();Z4&z=J4[i]Zr z.early>at||z.late<at||(i!=w&&expires<at+z.Wo)||(z.Qf&a)Xt g=gaps+Zc(i&&a.has(i-1))+Zc(a.has(T1))-1;if(g>cap)Zf ll C=0;if(i!=Bh){Kg b=a&Y7(i);Y5 b Jd=b.Wt()Xc e;if(u<64){U64 Qz=(~b.a)&(Hc<<u)Zr Qz){e=Xm(Qz);b.a&=(Hc<<e)Lp{e=64;b.a=0;}}Y3{U64 Qz=(~b.b)&(Hc<<(u-64));e=64+Xm(Qz);b.b&=(Hc<<(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Za d=t.Xn+Xn[v][i]-C*inv;Kg tail=a;tail.del(i)Zr tail.a==suffix.a&&tail.b==suffix.b Qi Xb=d+Xn[i][W0 Zr Xb>K5)K5=Xb,Z0=k,owner=j,id0=i;}Zn h=t.hash^Ue[i]Xc b=(h+Ue[i]*13585u)Hw;Za fit=d-ev*g+noise0[Va&4095]Zr fit<floor&&n>Yy/2&&h!=0 Xt e;if(tab[b]==K7&&pool[loc[b]].code==h&&pool[loc[b]].J4==i){e=loc[b]Zr d<=pool[e].raw)Zf counts[cutbin[e]]--Lp tab[b]=K7,loc[b]=e=num++Xc bin=84+Zc(V7(fit-low)*bins,-84.,171.));counts[bin]++;cutbin[e]=bin;pool[e]={d,fit,h,j,(J1)i};}}Zc cap=Yy,K8=255;Y5 K8>0&&cap>counts[K8])cap-=counts[K8--]Zr num>=Yy)low+=(K8-84)/bins;Y3 low=Xj-2.5,low-.2);n=0;Xa<num&&n<Yy;a Hv b=cutbin[a]Zr b<K8||(b==K8&&--cap<0)Xt j=n++;Z4&c=pool[a]Xc i=c.J4;Z4&z=J4[i];Z4&t=y[j];t=x[c.src];route[k][j]={(J1)c.src,(J1)i};t.Xn=c.raw;t.rem.del
(i);t.due.del(z.Z2);t.tm+=z.Wo;t.X1=i;t.hash=c.code;}Qh(x,y);Vf Z0>=0 Yb ids[M];ids[Z0]=id0;ix=owner;Yz=Z0-1;k>=0;k--H5 z=route[k][ix];ids[k]=z.J4;ix=z.father;}Z4 p=Zz;Zc a=Ty?r-pi[Z0+1]:l;Yk<=Z0;k++H5&z=J4[ids[Ty?Z0-k:k]]Uh j=z.at;j<z.to;j++)p[a++]=Zz[j];Vf!X4(p))Zd;if(Ux>B)W8=Y0 32.,W8*1.35);Y3{W8=Xj 1.,W8*.91)Zr scoreF(p)>s.F()+1.e-12)s.Wu p),Yj}}}Yu apply(Zk,X8,Za Te){Y5 Zv<Te H5[l,r]=select(s,Vb)Xc a=r-l;scan(s,Vb,l,l+a,Zt(2),Te);}}};Yd polish(Zk,Ll){Z7>firstSucc(N),lastPred(N);Yr K9=Kh Y5 K9&&Zv<Z2){K9=Zq Xa<N&&Zv<Z2;a++)Zb Wo=1;Wo<=4;Wo++)Zb dir=0;dir<2;dir++)Zb d=1;d<N;d++){V9 m;Xw=0;if(dir==0){Ts=a+Wo;V0=Qu+d-1 Lp{Qu=a;V0=a+Wo-1;V4=a-d;Vf V4<0||V0>=N||Qu>V0)Xi Wn Zr Uc,1)>We&&Q4(W2){Vq;K9=Kh}Vf Zv>=Z2)Xi U2 Yb fs=N,lp=-1;Vl[Ut]])fs=Y0 fs,Vz)Uh u:Qf[Ut]])lp=Xj lp,Kj);firstSucc[i]=fs;lastPred[i]=lp;}Xa+2<N&&Zv<Z2;++a Yb x=Zz[a],cMax=Y0{Hx,hi[x],firstSucc[a]-1})Uh c=a+2;c<=cMax;++c Yb y=Zz[c]Zr lo[y]>a||lastPred[c]>=a)Zf V9 m{};Xw=1;Ts=-1;V0=c;deltaSwap(W2 Zr Uc,1)>We&&L5(W2){Vq;K9=Kh Xi}}}}Yj}Yd Qk(Zp&W9,Qt&Wf){Zp Qa;Qa.Wu Wf);Yr improves=W9.Xb>B?Qa.Xb<W9.Xb:Qa.Xb<=B&&Qa.F()>W9.F()+We;if(improves&&X4(Wf)){W9=Lo(Qa);Yq(W9);}}Yd mergeChains(Zk,X8,Zc X2,Zc Xg,Za Ha){Yp Chain{Z7>jobs,required;Zg<ll>U9{0};}Un[2];Z7>color(N,-1),Qg(N,0)Xc X3=0;Ua run=1+Zt(6);Yz=X2;k<Xg;Yb Te=Y0 Xg,k+1+Zt(run))Zj;k<Te;++k Yb v=Xu;Chain&c=Un[X3];color[v]=X3;c Qc.Ks;Qg[v]=Zc(c Qc Yl);c.U9.Zm c.U9.Hd+Jh);}X3^=1;Vf Tt.Xr)Zd;Zb d=0;d<2;++d)Zb v:Un[d]Qc Yb Bs=0;Vr)if(color[u]==1-d)Bs=Xj Bs,Qg[u]);Un[d].required.Zm Bs);}Ua n0=Un[0]Qc Yl,n1=Tt Yl,Ti=2*(n1+1);Vj Xk=-1e100;Bz>dp((n0+1)*Ti,Xk);Zg<Zn char>Qs(dp Yl,0);Ua Vw=Ui(X2-1),after=Ui(Xg);Vj gainWeight=Qn+s.G);Z4 arc=Xx u,W3 gainWeight*sv(J9 Uv(J9;};dp[0]=dp[1]=0;Ya<=n0;++i)Y9<=n1;++j Yb Wa=i*Ti+2*j,k=X2+i+j;if(dp[Wa]==Xk&&dp[Wa+1]==Xk Xt prev0=i?Un[0]Qc[i-1]:Vw,prev1=j?Tt[j-1]:Vw;ll ctx=L0+Yn[X2]+Un[0].U9[i]+Un[1].U9[j]Uh d=0;d<2;++d Yb h=d?j:i,other=d?i:j;Zh Chain&c=Un[d]Zr h==Zc(c Qc Yl)||c.required[h]>other Xt v=c Qc[h]Zr k<V5||k>Vu Uf f0=dp[Wa]+arc(prev0,v),f1=dp[Wa+1]+arc(prev1,v)Xc dest=d?Wa+3:Wa+Ti;dp[Ln=Xj f0,f1)-Ha*Za(ctx*Ub)/B;Qs[Ln=f1>f0;}}Zc i=n0,j=n1,off=i*Ti+2*j;Zc d=dp[off+1]+arc(Tt.Hd,after)>dp[off]+arc(Un[0]Qc.Hd,after);Z7>p=Zz;Yz=Xg-1;k>=X2;--k Yb Q7=Qs[i*Ti+2*j+d];Hh=d?Tt[--j]:Un[0]Qc[--i];d=Q7;}Qk(s,p);}Yd Hb(Zk,X8,Zc Yy,Zc maxRun,Za Ha,Ll){Yp Unit{Zc Bt,end,Bu,latest;ll U9,Z3;};Zg<Unit>Um;Z7>owner(N);Xa<N;Yb b=Y0 N,a+1+Zt(maxRun));Unit u{a,b,0,N,Up,Uw}Uh h=a;h<b;++h Yb v=Zz[h];owner[v]=Um Yl;u.Bu=Xj u.Bu,V5-(h-a));u.latest=Y0 u.latest,Vu-(h-a));}Um.Zm u);a=b;}Ua n=Um Yl;Yy=Y0 Yy,n);Ua masks=1<<(Yy-1),Jo=2*Yy,Ws=masks*Jo;Vj Xk=-1e100;Z7>needed(n*Yy,0)Uh X0=0;X0<n;++X0)Zb t=0;t<Yy&&X0+t<n;++t){Zh Unit&u=Um[X0+t]Uh h=u.Bt;h<u.end;++h)Zb p:Qf[Zz[h]]Yb idx=owner[p]Zr idx>=X0&&idx!=X0+t)needed[X0*Yy+t]|=1<<(idx-X0);}}Vj Wh=Qn+s.G);Bz>link(n*(4*Yy+1));Xa<n;++a)Zb b=Xj 0,a-2*Yy);b<Y0 n,a+2*Yy+1);++b Yb x=Zz[Um[a].end-1],y=Zz[Um[b].Bt];link[a*(4*Yy+1)+2*Yy+b-a]=Wh*sv(x,y)Uv(x,y);}Bz>dp(Ws,Xk),Yt(Ws);Zg<Zn J1>back((n+1)*Ws);Z7>Yv(masks),advance(1<<Yy)Uh m=1;m<masks;++m)Yv[m]=Yv[m>>1]+(m&1)Uh m=1;m<(1<<Yy);++m)advance[m]=(m&1)?1+advance[m>>1]:0;dp[Yy-1]T2 Ja=0;Ja<n;++Ja Y6(Ja&7)Lj&&Zv>=Z2)Zd;fill(Yt.Ym,Yt.Ql,Xk)Uh m=0;m<masks;++m Yb X0=Ja-Yv[m]Zr X0<0||X0>=n Xt Jb=m<<1;if(n-X0<Yy&&(Jb>>(n-X0))Xt Qp=Um[X0].Bt;ll ctx=L0+Yn[Qp]Uh Qz=Jb;Qz;Qz&=Qz-1){Zh Z4&u=Um[X0+Us(Qz)];Qp+=u.end-u.Bt;ctx+=u.U9 Wm Jq=((1<<
Y0 Yy,n-X0))-1)&~Jb Zj;Jq;Jq&=Jq-1 Yb t=Us(Jq),b=X0+t Zr(needed[X0*Yy+t]&~Jb)||Qp<Um[b].Bu||Qp>Um[b].latest Xt combined=Jb|(1<<t),Q8=advance[combined],dest=(combined>>(Q8+1))*Jo+Yy+t-Q8;Za Z0=Xk;Zc Q3 T2 z=0;z<Jo;++z Qi Kf=dp[m*Jo+z]Zr Kf==Xk Xt a=X0+z-Yy;if(a>=0)Kf+=link[a*(4*Yy+1)+2*Yy+b-a]Zr Kf>Z0){Z0=Kf;Q3=m*Jo+z;}Vf Z0==Xk)Zf Z0-=Ha*Za(ctx*Um[b].Z3)/B;if(Z0>Yt[Ln){Yt[Ln=Z0;back[(Ja+1)*Ws+Ln=Q3;}}}dp.Qh(Yt)Wm z=max_element(dp.Ym,dp.Ym+Jo)-dp.Ym Zr dp[z]==Xk)Zd;Z7>p(N)Xc end=N;Zb Ja=n;Ja>0;--Ja Yb X0=Ja-Yv[z/Jo],idx=X0+z%Jo-Yy;Zh Z4&u=Um[idx];end-=u.end-u.Bt;Bi(Lr+u.Bt,Lr+u.end,p.Ym+end);z=back[Ja*Ws+z];}Qk(s,p);}Yd exactBudget(Zk Y6 N>18||H6<=B)Zd;Ua Bp=1<<N;Zg<ll>ctx(Bp,L0),Z0(Bp,B+1);Zg<Zn char>Qs(Bp);Z7>Bs(N,0);Ww)Zb p:Qf[v])Bs[v]|=1<<p;Z0[0]T2 Vs=0;Vs<Bp;++Vs Y6 Vs)ctx[Vs]=ctx[Vs&(Vs-1)]+O[Us(Vs)]Zr Z0[Vs]>B Xt Qp=__builtin_popcount(Vs)Uh X2=(Bp-1)^Vs;X2;X2&=X2-1 Yb v=Us(X2)Zr(Bs[v]&~Vs)||Qp<V5||Qp>Vu)Zf ll Xb=Z0[Vs]+ctx[Vs]*Ub+Jh*POUT[v]Xc dest=Vs|(1<<v)Zr Xb<Z0[Ln){Z0[Ln=Xb;Qs[Ln=v;}}Vf Z0.Hd<=B){Z7>p(N)Xc Vs=Bp-1;Yz=Hx;k>=0;--k){Hh=Qs[Vs];Vs^=1<<Hh;}s.Wu p);Yj}}Jc smallSearch(Zk,Ll){Z7>Wf(N),Bs(N);Ww)Vr)Bs[v]|=1<<u;Zn visits=0;Yr stopped=Zq Z4 dfs=[&](Z4&&self,Zc k,Zc Vs,ll ctx,ll Xb,Za g,Za e)->Yu{if((++visits&4095)Lj&&Zv>=Z2)stopped=Kh if(stopped||Xb>B)Zd;if(k==N Qi f=logq(g)-Za(Xb)/B-0.002*e;if(f>U4){s.Wu Wf);Yj}Zd;}Ww H4!(Vs&(1<<v))&&Vu<k)Zd;Ww Y6(Vs&(1<<v))||(Bs[v]&~Vs)||V5>k Xt X1=k?Wf[k-1]:-1;Wf[k]=v;self(self,k+1,Vs|(1<<v),ctx+Jh,Xb+Ub*ctx+POUT[v]*Jh,g+sv(X1,v),e+rv(X1,v));}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;}Yd exactWindowDP(Zk,Ll Y6 Zv>=Z2)Zd;Zg<Z7>>C(N+1);Zg<ll>forcedO(N+1,L0)Xc maxC=0;Yk<=Hi){Ww Y6 Vu<k)forcedO[k]+=Jh;Vk V5<k&&Vu>=k)C[k].Ks;}maxC=Xj maxC,Wk C[k]Yl)Zr maxC>20)Zd;}Zg<Z7>>bitOf(N+1,Z7>(N,-1));Yk<=Hi)Ud<Wk C[k]Yl;++b)Hk[C[k][b]]=b;Z4 solveLinear=[&](Za Wh,Za Z3)->Z7>{Yp St{Zi Vs;X5 X1;Za Kf;Zc Qs;};Zg<Zg<pair<X5,X5>>>K4(N+1);Zg<Zg<St>>lay(2);lay[0].Zm{0u,-1,Bb,-1});V3 HSIZE=1<<20,MAX_ST=24000;Zg<Zu>hkey(HSIZE,Hc);Z7>hval(HSIZE,-1),Tj;Tj.reserve(16384);Yk<Hi Y6(k&7)Lj&&Zv>=Z2)Zd{}Xc Bv=0,Jr=-1;Z7>elig;Ww)if(V5<=k&&Vu>=k){elig.Ks Zr Vu==k Y6 Hk[v]>=0)Bv|=1<<Hk[v];Y3 Jr=v;}}Zc szK=Wk C[k]Yl,nextBit[22];Ud<szK;++b)nextBit[b]=bitOf[W0[C[k][b]];Yp EI{Zc v,ob,nb;Zi preq;};Zg<EI>einf;Zb v:elig){Yr blk=Zq Zi preq=0;Vr Y6 Qj<k Xt bu=Hk[u]Zr bu>=0)preq|=1u<<bu;Y3{blk=Kh Xi}Vf!blk)einf.Zm{v,Hk[v],bitOf[W0[v],preq});}Z4&curL=lay[k&1];Z4&Js=lay[!(k&1)];Js.clear()Uh Qp:Tj){hkey[Qp]=Hc;hval[Qp]=-1;}Tj.clear()Uh si=0;si<Wk curL Yl;++si){Zh St&st=curL[si];Zi missM=Kr Bv&~st.Vs;Zc nMiss=__builtin_popcount(missM)+(Jr>=0?1:0)Zr nMiss>1)Zf ll ctx=forcedO[k];Zi mm=st.Vs,proj=0;Y5 mm Yb b=Us(mm);mm&=mm-1;ctx+=O[C[k][b]]Xc nb=nextBit[b]Zr nb>=0)proj|=1u<<nb;}for(Zh Z4&ei:einf Yb v=ei.v;if(ei.ob>=0&&((st.Vs>>ei.ob)&1u)Tq nMiss==1 Y6 Jr>=0 Y6 v!=Jr)Zf}Vk ei.ob<0||!((missM>>ei.ob)&1u))Zf Vf(ei.preq&~st.Vs)!=0)Zf Zi nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Vo lk=st.X1>=0?(Wh*sv(st.X1,v)Uv(st.X1,v)):Bb;Za nv=st.Kf+lk-Z3*Za(ctx*Ub+Jh*POUT[v])*Xy;Zu Ue=((Zu)nm<<10)|(Zu)(v+1)Xc h=Jf Ue*0x9e3779b97f4a7c15ULL)>>(64-20));Y5 hkey[h]!=Hc&&hkey[h]!=Ue)h=(h+1)&(HSIZE-1)Zr hkey[h]==Hc){hkey[h]=Ue;hval[h]=Wk Js Yl;Tj.Zm h);Js.Zm{nm,(X5)v,nv,si})Lp{Zc ix=hval[h]Zr nv>Js[ix].Kf){Js[ix].Kf=nv;Js[ix].Qs=si;}}}Vf Js.Xr)Zd{}Zr Js Yl>MAX_ST){J0(Js.Ym,Js.Ym+MAX_ST,Js.Ql,[](Zh St&a,Zh St&b){Zd a.Kf>b.Kf;});Js.U3(MAX_ST);}K4[W0.reserve(Js Yl)Zj Z4&v:Js)K4[W0.emplace_back
(v.X1,v.Qs);}Z4&fin=lay[N&1]Zr fin.Xr)Zd{}Xc bi T2 i=1;i<Wk fin Yl;++i)if(fin[i].Kf>fin[bi].Kf)bi=i;Z7>ord(N)Xc ci=bi;Yz=N;k>=1;--k){ord[k-1]=K4[k][ci].Wt;ci=K4[k][ci].Xv;}Zd ord;}Vo Z3=Uk;Zb it=0;it<5&&Zv<Z2;++it Qi Wh=Qn+(U1?s.G:K1.G));Z4 p=solveLinear(Wh,Z3)Zr p.Xr)Xi ll c=Ux Vo prevBest=U4;Qk(s,p)Zr c>B)Z3=Y0 1e6,Z3*2.5+0.5);Vk Z3>Uk)Z3=Xj Uk,0.5*(Uk+Z3));Vk it>=1&&fabs(U4-prevBest)<We)Xi}}Zc main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Vj TL=atof(envs("ROUTE_TL","4.75"));RNG Vb(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);readAll();N=Wk Xs;L0=Xs;B=Xs;Qv.U3(N);O.U3(N);Ly.U3(N);POUT.U3(N);Ba=0;Vx){Qv[i]=readReal();O[i]=Xs;Ly[i]=Xs;POUT[i]=Xs;Ba+=Qv[i];anchorCost+=Ly[i]*L0+O[i]*POUT[i];}SR.assign(Zx)N*N,0)Kb<Zx)N*N;i++)SR[i]=Y0 By,100000u)Kb<Zx)N*N;i++)SR[i]|=Y0 By,1000u)<<17;Zc M=Wk Xs;T9.Wx,{});Qf.Wx,{})Uh e=0;e<M;e++Jd=Wk Xs-1,v=Wk Xs-1;T9[u].Ks;Qf[v].Zm u);}lo.U3(N);hi.U3(N);Vx){lo[i]=Wk Xs-1;hi[i]=Wk Xs-1;}U=Ba+100.0*(Hx);Xy=Uk/(Za)B;propagateWindows();Vx)data0[i]={Zc(O Hz,H3}Vo maxRowS=0 Kv Qi m=0;Ud<N;b++)m=Xj m,sv(W1);maxRowS+=m;}L4=Xj Uk,Ba+0.7*maxRowS);toll=.15;slotPrices();K0(Uk/L4);Uy;Zg<pair<string,Z7>>>Q1;Z7>edf=Kq[](Zc,W3 Vv(v);}Hu edf.Xr||!X4(edf)){V1 none(N,0);edf.clear();edfFrom(none,0,&edf);}Q1.Zm{"edf",edf}Hu N>1)Q1.Zm{"sidney",Q0(sidneyOrder(Y0 TL*0.14,Zv+0.55)))}Hu N>1)Q1.Zm{"nn",Kq[](Zc X1,W3 X1<0?1e-9*Vv(v):wEdge(X1,v);})})Vo Qr=0;if(N>1&&N<=600)Q1.Zm{"cc",Q0(cycleCoverPath(Qr))}Hu N>10)jointSeeds(Q1,Vb,TL*0.13);Zp Ji;Yr have=Zq Za bestSeedF=-Z8;ll Wc=numeric_limits<ll>::Xj)Zj Z4&[name,p]:Q1 Y6!X4(p))Zf ll c=Ux Vo f=scoreF(p);Yr better=!have||(c<=B&&(Wc>B||f>bestSeedF))||(c>B&&Wc>B&&c<Wc)Zr better){Ji.Wu p);have=Kh bestSeedF=f;Wc=c;}Vf!have Y6!X4(edf))Zd 1;Ji.Wu edf);}Yq(Ji);Yr exact=N<=10&&smallSearch(Ji,TL*0.8)Zr N>=2&&!exact){exactBudget(Ji);exactWindowDP(Ji,Y0 TL*0.25,Zv+0.45)Hu Ji.Xb>B){Hb(Ji,Vb,7,1,1e10,TL*0.2)Uh Jl=0;Jl<8&&Ji.Xb>B&&Zv<TL*0.18;++Jl)mergeChains(Ji,Vb,0,N,1e6)Uh restart=0;Ji.Xb>B&&Zv<TL*0.96;++restart){Zp Tk=Ji;if(restart%3==1){Zh Z4&p=Q1[Zt(Q1 Yl)].Xv;if(X4(p))Tk.Wu p);}budgetPhase(Tk,Vb,Y0 TL*0.96,Zv+TL*0.065)Hu Tk.Xb<Ji.Xb)Ji=Lo(Tk)Zr Ji.Xb>B)Hb(Ji,Vb,7,1+Zt(5),1e10,TL*0.96);}}Yq(Ji);{Zc mobility=0;U2)mobility+=hi[i]-lo[i]Vo cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;anneal(Ji,Vb,TL*(N<50?.962:cutoff),.7);Ji=U1?Ji:K1;if(N>=50&&!U1 Qi tm=Zv Zr Hf)net.solve(Ji,Y0 TL*.945,tm+TL*0.05));buildNetEdges()Vo preBF=U4;Ze Band w;w.apply(Ji,Vb,TL*.98)Zr Hf&&U4>preBF+We&&Zv<TL*.990){Ji=K1;net.solve(Ji,Y0 TL*.992,Zv+TL*0.015),Xj 0,Hf-960));}}}Zp s=U1?Ji:K1;polish(s,TL*0.994)Zr!U1&&Zv<TL){s=K1;polish(s,TL);}}Qt&out=U1?Ji.p:K1.p;string buf Qe){buf+=to_string(out[Bc?Hx-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;}
