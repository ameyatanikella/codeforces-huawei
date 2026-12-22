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
#define Za for(int
#define Zb double
#define Zc int
#define Zd return
#define Ze static
#define Zf continue;
#define Zg vector
#define Zh const
#define Zi ;for(
#define Zj uint32_t
#define Zk State&s
#define Zl push_back(
#define Zm junction
#define Zn WindowPenalty
#define Zo State
#define Zp ;if(
#define Zq false;
#define Zr shortlist
#define Zs rng.range
#define Zt uint64_t
#define Zu unsigned
#define Zv elapsed()
#define Zw pressure
#define Zx (size_t
#define Zy size_t
#define Zz deadline
#define Z0 price
#define Z1 s.p
#define Z2 best
#define Z3 auto
#define Z4 [505]
#define Z5 s.invQG
#define Z6 Ze inline
#define Z7 Za i=0;i
#define Z8 Zg<Zc
#define Z9 ){Zc
#define Ya numeric_limits<Zb>::infinity()
#define Yb Za v=0;v<N;
#define Yc Zd Zq
#define Yd Ze void
#define Ye Za u=0;u<N;u++)
#define Yf Za u=0;u<N;u++
#define Yg Zk,Zh Move&m
#define Yh offerBest(s);
#define Yi s.pos
#define Yj begin()
#define Yk Za k=0;k
#define Yl .size()
#define Ym Za u=0;u<N;
#define Yn bool
#define Yo offerBest
#define Yp next
#define Yq Zd true;
#define Yr struct
#define Ys void
#define Yt count
#define Yu Zh Zk
#define Yv prefix
#define Yw Za k
#define Yx s.PO
#define Yy width
#define Yz ;Za
#define Y0 ){if(
#define Y1 (Zc a,Zc b)
#define Y2 recent
#define Y3 while(
#define Y4 else
#define Y5 s.PP
#define Y6 min(
#define Y7 cost
#define Y8 weight
#define Y9 distance
#define Xa sizeof(Zc)
#define Xb ;Zc
#define Xc IN[IP]>='0'&&IN[IP]<='9')
#define Xd break;
#define Xe Za j=0;j
#define Xf Z9 a=m.a,b=m.b,c
#define Xg impossible
#define Xh Z1[k]
#define Xi __builtin_ctzll
#define Xj value
#define Xk precedenceBlock
#define Xl fraction
#define Xm mainPass
#define Xn max(
#define Xo empty()
#define Xp __builtin_ctz
#define Xq readInt()
#define Xr )Zf Zc
#define Xs second
#define Xt m.type
#define Xu INV_B
#define Xv start
#define Xw front
#define Xx right
#define Xy last
#define Xz side
#define X0 validOrder
#define X1 total
#define X2 int16_t
#define X3 preferred
#define X4 524287)
#define X5 RNG&rng
#define X6 diff
#define X7 }if(
#define X8 rng.Yp()
#define X9 rng
#define Va left
#define Vb frac
#define Vc iters
#define Vd 131071)
#define Ve r.range
#define Vf [&](Zc
#define Vg scale
#define Vh Ze Zb
#define Vi ;Zb
#define Vj Ze Zc
#define Vk Zh Zb
#define Vl Y4 if(
#define Vm Z7<N;i++
#define Vn netEdgeTotal
#define Vo applyMove(s,m)
#define Vp mask
#define Vq >>17)
#define Vr smithRatio
#define Vs forbidden
#define Vt &65535
#define Vu delta
#define Vv hi[v]
#define Vw Yi[v]
#define Vx Zg<char>
#define Vy pred
#define Vz freeAll
#define V0 constexpr Zc
#define V1 s.at
#define V2 clamp(
#define V3 m.c
#define V4 Yb v++)if
#define V5 Yz a=0;a<N;
#define V6 Yw=a;k<b;k++
#define V7 Zh Zc
#define V8 m.a
#define V9 PIN[v]
#define Ua a=0;a
#define Ub lo[v]
#define Uc (IN[IP++]-'0')
#define Ud dGi;s.Ei+=m.dEi;s.syncGE(
#define Ue 1.0
#define Uf coalFwd
#define Ug units
#define Uh chain
#define Ui Zb Z0,Zb Zw
#define Uj .001+38*Y6.01,Z5)
#define Uk Move
#define Ul before
#define Um )Zf Zb
#define Un Z1[i
#define Uo prepareIncoming()
#define Up s,m)
#define Uq -0.002*rv
#define Ur fullCost(p)
#define Us invT
#define Ut accepted
#define Uu makeCandidates()
#define Uv IN[IP]==
#define Uw BEST.p.Xo
#define Ux v:succ[u]
#define Uy Z7<N;++i
#define Uz resize
#define U0 changed
#define U1 coalBwd
#define U2 BEST_F
#define U3 multiplier
#define U4 reject
#define U5 memory0
#define U6 tokens
#define U7 offset
#define U8 fill_n
#define U9 bestSeedCost
#define Wa init(
#define Wb deltaF(s,m
#define Wc x=Z1[a],y=Z1
#define Wd 1e-12
#define We order
#define Wf key
#define Wg carry
#define Wh slope
#define Wi feasibleSamples
#define Wj Z6 Yn
#define Wk i][j]
#define Wl succ
#define Wm len
#define Wn ;}Zc
#define Wo (Zc)
#define Wp u][v]
#define Wq pos
#define Wr depth
#define Ws cells
#define Wt first
#define Wu >>32)
#define Wv Yb++v
#define Ww assign(N
#define Wx Zn::Y9
#define Wy win.X1
#define Wz k+1]
#define W0 a,b)
#define W1 =0;Za
#define W2 Zc v){Zd
#define W3 Yx[b]-Yx[a]
#define W4 Y7+=m.dC;s.Gi+=m.Ud)
#define W5 rebuild
#define W6 prevDepth
#define W7 costPrice
#define W8 incumbent
#define W9 candidate
#define Qa 1ULL<<
#define Qb .jobs
#define Qc .002*rv
#define Qd u,v)
#define Qe X9.uni()
#define Qf ;Yk<N;k++
#define Qg Y5[b]-Y5[a]
#define Qh rank
#define Qi swap
#define Qj ){Zb
#define Qk considerRoute
#define Ql end()
#define Qm Y2.Yt
#define Qn deltaBlock(Up
#define Qo Ue/Xn Ue,Qsum
#define Qp memcpy
#define Qq row
#define Qr coverBound
#define Qs BADN
#define Qt parent
#define Qu Z9 u
#define Qw Zh Z8>
#define Qx ;memmove(p
#define Qy v=Y2.Yp[u]
#define Qz ++Z9
#define Q0 hi[u]
#define Q1 r.Yp()
#define Q2 cutoff=Xn 0.,ans.Wf-noise)-center
#define Q3 bits
#define Q4 repairToward
#define Q5 seeds
#define Q6 alpha
#define Q7 prior
#define Q8 feasibleMove
#define Q9 altered
#define Ja from
#define Jb prev
#define Jc shift
#define Jd dueOrder
#define Je layer
#define Jf selected
#define Jg Ze Yn
#define Jh Zc((
#define Ji O[v]
#define Jj cur
#define Jk m.b
#define Jl u:Vy[v]
#define Jm alternatives(s);Uu;initQ(Zr);Uo
#define Jn cut
#define Jo pass
#define Jp gap
#define Jq edgeScale
#define Jr coin
#define Js span
#define Jt size
#define Ju nextMerge
#define Jv available
#define Jw mustFresh
#define Jx nxtL
#define Jy Z1.data()
#define Jz s,X9,m
#define J0 refreshValues(s);refreshBad(s)
#define J1 v=0;Y3 Xc v=v*10
#define J2 x=Z1[p1],y=Z1[p2
#define J3 Yg Xf=m.j,d=V3+1
#define J4 PREFN
#define J5 nth_element
#define J6 short
#define J7 netEdgeFreq
#define J8 netStrength
#define J9 job
#define Ka Ze Z8
#define Kb Zh Zj M=0x1FFFFu;m.dGi=Jh n1&M
#define Kc Zh{Zd
#define Kd Zi Zy i=0;i
#define Ke 56&15)<activeP&&na)u=active[(
#define Kf val
#define Kg Mask
#define Kh true;
#define Ki y==x||y==x+1)Yc
#define Kj Y1{Zd(a<0||b<0)
#define Kk .000002
#define Kl ranking
#define Km choices
#define Kn scheduleBy(
#define Ko (Zj)
#define Kp Zl v)
#define Kq >>19)
#define Kr Zk,Zn&w
#define Ks dEi+=Jh t Vq+(z Vq)-Jh l Vq
#define Kt flow
#define Ku remCount
#define Kv lambda
#define Kw precedenceSwap
#define Kx edgePrices
#define Ky .001
#define Kz BEST
#define K0 gain
#define K1 trace
#define K2 need
#define K3 high
#define K4 unit
#define K5 generation
#define K6 minbin
#define K7 improved
#define K8 costWeight
#define K9 frontierSearch
#define Ha ~0ULL
#define Hb back()
#define Hc template<class
#define Hd i+1
#define He net.n
#define Hf Xm&&Zr
#define Hg p[k]
#define Hh lo[u]
#define Hi N;++k
#define Hj crossed[u]
#define Hk bitOf[k]
#define Hl pair<Zc,Zc
#define Hm b=0;b
#define Hn temp+(b-a)
#define Ho Z9 p1=V8,p2=V3
#define Hp Uk m Zp!propose(Jz)Um d=Wb
#define Hq dEi=Jh n1 Vq+(n2 Vq+(n3 Vq
#define Hr Zb)Gi*0.001;E=(Zb)Ei*0.001
#define Hs Wg>=0?Wg:coins[X8&4095]/Us
#define Ht win
#define Hu >>16
#define Hv N-1
#define Hw syncGE()
#define Hx Yi[u]
#define Hy [i])
#define Hz (branch?Xs:Z2)
#define H0 Zh Yg Xf=V3,lenA=b-a,lenB
#define H1 seen
#define H2 scal
#define H3 Zc(PIN Hy,X2(lo Hy,X2(hi Hy
#define H4 soft
#define H5 m.dC
#define H6 ){Z3
#define H7 s.Y7
#define H8 w.Yv
#define H9 ;k++)
#define La ]Zp v<0)Yc
#define Lb Yu,RNG&r,Uk&m
#define Lc ;Zj e=Zm[x][y]
#define Ld j Qz w=Xn 0,Xn LOK[j]-sh
#define Le ANC_W
#define Lf indeg
#define Lg bid
#define Lh place
#define Li fresh
#define Lj merit
#define Lk extension
#define Ll chainStep
#define Lm )Zp
#define Ln Z6 Zb
#define Lo Zb Zz
#define Lp dest]
#define Lq std::move
#define Lr ;}Y4
#define Ls refresh(s
#define Lt Z1.Yj
#define Lu Z0,Zw
#define Lv Vf i,Zc j
#define Lw -Jh o1 Vq+(o2 Vq+(o3 Vq
#define Lx Zp t>Zz)Xd Zb Vb=(t-Xv)
#define Ly fullGEi(Z1,s.Gi,s.Ei);s
#define Lz ANC_BS
#define L1 DESC_BS
#define L2 placed
#define L3 listSchedule
#define L4 QG_EST
#define L5 feasibleSwap
#define L6 gammaX
#define L7 copy
#define L8 old
#define L9 update
#define Ta reverse
#define Tb origin
#define Tc retried
#define Td stop
#define Te target
#define Tf closeWindows
#define Tg reflect
#define Th stride
#define Ti touched
#define Tj attempt
#define Tk Za v
#define Tl logq(G
#define Tm 0;Zb
#define Tn V3+1
#define To tax[Wp
#define Tp minv[j]
#define Tq )Zf if(
#define Tr Uh[1]Qb
#define Ts V4(rem[v]
#define Tt w[Zx)a*n+nxt
#define Tu dGi+=Jh t&Vd+(z&Vd)-Jh
#define Tv ;mx=Xn mx,w);sum+=w*Y8
#define Tw Jk-V8,y=Tn-Jk,t Z4 Zp x
#define Tx out
#define Ty rev
#define Tz ==0
#define T1 p+x,Xa*y)
#define T2 s.W5(V8,V3);
#define T3 SR[Zx)a*N+b]
#define T4 Qc(Qd+coins[Q1&4095]*
#define T5 PIN
#define T6 Qsum
#define T7 0.0
#define T8 mirrored
#define T9 canBeAdj
#define Ba priority
#define Bb incoming
#define Bc smithWithin
#define Bd res
#define Be base
#define Bf trust
#define Bg cheapest
#define Bh crossVal
#define Bi shock
#define Bj timeoutR
#define Bk bound
#define Bl ratio
#define Bm __builtin_popcountll
#define Bn begin
#define Bo earliest
#define Bp mustBitMask
#define Bq Zc k
#define Br Z4 Z4
#define Bs readMilli()
#define Bt Zg<Zb
#define Bu 0;Zc
#define Bv indexRows()
#define Bw Yu,X5
Yr RNG{Zt s;explicit RNG(Zt x):s(x?x:88172645463325252ULL){}Zt Yp(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Zb uni(){Zd(Yp()>>11)*(Ue/9007199254740992.0)Wn range(Zc n){Zd Wo(((Yp()Wu*(Zt)Ko n)Wu;}};Ze Zh char*envs(Zh char*k,Zh char*d){Zh char*v=getenv(k);Zd v?v:d;}Ze Vx IN;Ze Zy IP=0;Yd readAll(){IN.Uz(1<<22);Zy Wm=0 Zi;;Y0 Wm==IN Yl)IN.Uz(IN Yl*2);Zy r=fread(IN.data()+Wm,1,IN Yl-Wm,stdin)Zp r==0)Xd Wm+=r;}IN.Uz(Wm);IN.Zl 0);}Yd skipWs(){Y3 IN[IP]&&(Uv' '||Uv'\n'||Uv'\r'||Uv'\t'||Uv'\v'||Uv'\f'))IP++;}Ze ll Xq{skipWs();ll J1+Uc;Zd v;}Ze Zj Bs{skipWs();Zj J1+Ko Uc;v*=1000;if(Uv'.'){IP++;Zj Vg=100;Y3 Xc{v+=Vg*Ko Uc;Vg/=10;}}Zd v;}Vh readReal(){skipWs()Vi J1+Uc Zp Uv'.'){IP++Vi f=0.1;Y3 Xc{v+=Uc*f;f*=0.1;}}Zd v;}Vj N;Ze ll L0,B;Ze Bt>Qv;Ze Zg<ll>O,T5,POUT;Ze Zg<Zj>SR;Ze Zg<Z8>>Wl,Vy;Ka>lo,hi;Vh T6,U;Z6 Zj sr Kj?0u:T3;}Ln sv Kj?T7:(Zb)(T3&0x1FFFFu)*0.001;}Ln rv Kj?T7:(Zb)(T3 Vq*0.001;}Ln logq(Zb G){Zd U==0?T7:log(Xn T6+G,Wd));}Vh Xu=Ue;Ln dlogqFast(Zb G,Zb invQG,Zb dG Y0 U==0)Zd T7;if(invQG>Ue||T6+G+dG<Ue)Zd Tl+dG)-Tl)Vi x=dG*invQG;if(x>=0.05||x<=-0.05)Zd Tl+dG)-Tl);Zd x*(Ue-x*(0.5-x*(Ue/3.0-x*0.25)));}Ln fastAccept(Zb z Qj zc=z>-20.0?z:-20.0;zc=zc<T7?zc:T7;int32_t Q3=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Qp(&r,&Q3,sizeof r)Vi v=z>-20.0?(Zb)r:T7;Zd z>=T7?Ue:v;}Jg T8;Ze ll anchorCost;Ze ll fullCost(Qw&p){ll ctx=0,c=anchorCost;Za a:p){c+=T5[a]*ctx;ctx+=O[a];}Zd c;}Yd fullGEi(Qw&p,ll&Gi,ll&Ei){Gi=Ei=0;Yk+1<N H9{Zj v=SR[Zx)Hg*N+p[Wz];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Yd fullGE(Qw&p,Zb&G,Zb&E){ll Gi,Ei;fullGEi(p,Gi,Ei);G=(Hr;}Vh scoreF(Qw&p Qj G,E;fullGE(p,G,E);Zd Tl)-(Zb)Ur/(Zb)B-0.002*E;}Jg X0(Qw&p Y0(Zc)p Yl!=N)Yc Z8>Wq(N,-1)Qf Y0 Hg<0||Hg>=N||Wq[Hg]!=-1)Yc Wq[Hg]=k;}Ye{if(Wq[u]<Hh||Wq[u]>Q0)Yc Za Ux)if(Wq[u]>=Wq[v])Yc}Yq}Yr Data{Zc o,p;X2 e,l;};Ze Data data0 Z4;Ka>topo;Vj Le=0;Ze Zg<Zt>Lz,L1;Wj isAnc Y1{Zd(Lz[Zx)a*Le+(b>>6)]>>(b&63))&1ULL;}Wj hasInter Y1{Zh Zt*da=&L1[Zx)a*Le],*ab=&Lz[Zx)b*Le]Yz w=0;w<Le;++w)if(da[w]&ab[w])Yq Yc}Wj T9 Y1{Zd a!=b&&!isAnc(W0&&Xn lo[a]+1,lo[b])<=Y6 hi[a]+1,hi[b])&&!hasInter(W0;}Yd propagateWindows(){Z8>Lf(N,0);Ye Za Ux)Lf[v]++;topo.clear();Z8>st;Ye if(!Lf[u])st.Zl u);Y3!st.Xo Qu=st.Hb;st.pop_back();topo.Zl u)Yz Ux)if(--Lf[v]Tz)st.Kp Wn W=(N+63)/64;Le=W;Zg<Zt>desc(Zx)N*W,0),anc(Zx)N*W,0)Yz i=Hv;i>=0;i--Qu=topo[i]Yz Ux){desc[Zx)u*W+v/64]|=Qa(v%64)Yz w=0;w<W;w++)desc[Zx)u*W+w]|=desc[Zx)v*W+w];}}Vm Z9 v=topo[i]Yz Jl){anc[Zx)v*W+u/64]|=Qa(u%64)Yz w=0;w<W;w++)anc[Zx)v*W+w]|=anc[Zx)u*W+w];}}Lz=anc;L1=desc;Z3 members=[&](Zh Zg<Zt>&bs,Zc u){Z8>Tx;Za w=0;w<W;w++){Zt x=bs[Zx)u*W+w];Y3 x Z9 b=Xi(x);Tx.Zl w*64+b);x&=x-1;}}Zd Tx;}Yz round=0;round<4;round++){Yn U0=Zq Za i=Hv;i>=0;i--Qu=topo[i];Z8>d=members(desc,u)Zp d.Xo)Zf Z8>hs;Tk:d)hs.Zl Vv);sort(hs.Yj,hs.Ql)Xb Z2=Q0 Zi Zy k=0;k<hs Yl H9 Z2=Y6 Z2,hs[k]-Wo(k+1)Lm Z2<Q0){Q0=Z2;U0=Kh}}Vm Z9 v=topo[i];Z8>a=members(anc,v)Zp a.Xo)Zf Z8>ls;Za u:a)ls.Zl Hh);sort(ls.rbegin(),ls.rend())Xb Z2=Ub Zi Zy k=0;k<ls Yl H9 Z2=Xn Z2,ls[k]+Wo(k+1)Lm Z2>Ub){Ub=Z2;U0=Kh}X7!U0)Xd}}Jg edfFrom(Zh Vx&L2,Zc Xv,Z8>*Tx=nullptr){Z8>Lf(N,0);Ye if(!L2[u])Za Ux)Lf[v]++;Zg<Z8>>bucket(N+1);priority_queue<Hl>,Zg<Hl>>,greater<Hl>>>ready;Z3 release=Vf v,Bq Y0 Ub<=k)ready.push({Vv,v});Y4 bucket[Ub].Kp;};Ye if(!L2[u]&&Lf[u]Tz)release(u,Xv);Yw=Xv;k<N H9{Tk:bucket[k])ready.push({Vv,v});bucket[k].clear(Lm ready.Xo)Yc Z3[h,v]=ready.top();ready.pop(Lm h<k)Yc if(Tx)Tx->Kp Yz w:Wl[v])if(--Lf[w]Tz)release(w,k+1);}Yq}Hc Priority
,class OnPick>Ka>L3(Priority Ba,OnPick onPick){Z8>Bb(N),due(N),We;Vx L2(N);Wv){Bb[v]=Vy[v]Yl;++due[Vv];}Yk<Hi Z9 Yt=0,Jn=k Zi;Jn<N;++Jn){Yt+=due[Jn]Zp Yt>=Jn-k+1)Xd}Zc Z2=-1,Xy=k?We.Hb:-1;Zb Xj=-Ya;Wv Y0 L2[v]||Bb[v]||Ub>k||Vv>Jn||Vv<k Um x=Ba(Xy,v)Zp x>Xj){Z2=v;Xj=x;}X7 Z2<0)Zd{};We.Zl Z2);L2[Z2]=1;--due[hi[Z2]]Yz v:Wl[Z2])--Bb[v];onPick(Z2);}Zd We;}Ka>Kn Zh function<Zb(Zc,Zc)>&Ba){Zd L3(Ba,[]Wo{});}Ka>Q4(Qw&desired){Z8>Qh(N)Qf)Qh[desired[k]]=k;Zd Kn Vf,W2-(Zb)Qh[v];});}Vh L4=Ue;Ln wEdge Y1{Zd sv(W0-0.002*L4*rv(W0;}Vh Vr(W2 Ji==0?1e18:(Zb)V9/(Zb)Ji;}Yr Dinic{Yr E{Zc to;Zb cap;Zc Ty;};Zg<Zg<E>>g;Z8>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Ys add(Zc a,Zc b,Zb c){g[a].Zl{b,c,Wo g[b]Yl});g[b].Zl{a,0,Wo g[a]Yl-1});}Yn bfs(Zc s,Zc t){fill(lvl.Yj,lvl.Ql,-1);lvl[s]=0;Z8>q{s}Kd<q Yl;i++)for(Z3&e:g[q[i]])if(e.cap>Wd&&lvl[e.to]<0){lvl[e.to]=lvl[q[i]]+1;q.Zl e.to);}Zd lvl[t]>=0;}Zb dfs(Zc v,Zc t,Zb f Y0 v==t)Zd f;Za&i=it[v];i<Wo g[v]Yl;i++){E&e=g[v][i]Zp e.cap>Wd&&lvl[e.to]==lvl[v]+1 Qj d=dfs(e.to,t,Y6 f,e.cap)Lm d>Wd){e.cap-=d;g[e.to][e.Ty].cap+=d;Zd d;}}}Zd 0;}Zb Kt(Zc s,Zc t Qj f=0;Y3 bfs(s,t)){fill(it.Yj,it.Ql,0);Y3 Zb d=dfs(s,t,1e300))f+=d;}Zd f;}Vx sourceSide(Zc s){Vx H1(g Yl,0);Z8>q{s};H1[s]=1 Kd<q Yl;i++)for(Z3&e:g[q[i]])if(e.cap>Wd&&!H1[e.to]){H1[e.to]=1;q.Zl e.to);}Zd H1;}};Ka>Bc(Zh Vx&inSet){Z8>Va(N,0);V4(inSet[v])Za Jl)if(inSet[u])Va[v]++;priority_queue<pair<Zb,Zc>>pq;V4(inSet[v]&&!Va[v])pq.push({Vr(v),-v});Z8>Tx;Y3!pq.Xo Z9 v=-pq.top().Xs;pq.pop();Tx.Kp Yz w:Wl[v])if(inSet[w]&&--Va[w]Tz)pq.push({Vr(w),-w});}Zd Tx;}Ka>sidneyOrder(Lo){Vx rem(N,1)Xb Ku=N;Z8>Tx;Y3 Ku>0&&Zv<Zz){Z8>avail;Ts){Yn ok=Kh Za Jl)if(rem[u]){ok=Zq Xd}if(ok)avail.Kp Wn zero=-1;Tk:avail)if(Ji==0){zero=v;Xd}if(zero>=0){Tx.Zl zero);rem[zero]=0;Ku--;Zf}Zc bestV=avail[0]Yz v:avail)if(Vr(v)>Vr(bestV))bestV=v;Vx A(N,0);A[bestV]=1;Zb Kv=Vr(bestV),Vg=1;Ts)Vg+=V9+Kv*Ji Yz iter=0;iter<40;iter Qz s=N,t=N+1;Dinic d(N+2)Vi Wq=0;Ts Qj w=V9-Kv*Ji Zp w>0){d.add(s,v,w);Wq+=w;}Vl w<0)d.add(v,t,-w)Yz Jl)if(rem[u])d.add(v,u,1e300);}Zb f=d.Kt(s,t)Zp Wq-f<=1e-9*Vg)Xd Vx Xz=d.sourceSide(s),C(N,0)Vi sp=0,so=Bu cnt=0;Ts&&Xz[v]){C[v]=1;sp+=V9;so+=Ji;cnt++;X7!cnt||so<=0)Xd Zb nl=sp/so;if(nl<=Kv*(1+Wd))Xd Kv=nl;A=C;}Z8>part=Bc(A)Yz v:part){Tx.Kp;rem[v]=0;Ku--;}X7 Ku>0)Tk:Bc(rem))Tx.Kp;Zd Tx;}Yd jointSeeds(Zg<pair<string,Z8>>>&Q5,X5,Lo){Zg<ll>extra(N*N),initial(N);Ym++u)Wv){ll inversion=Xn 0LL,Ji*T5[u]-O[u]*V9);extra[u*N+v]=inversion;initial[v]+=inversion;}Vk prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zi Zb Z0:prices Y0 Zv>Zz)Xd Z3 loss=initial;Z3 Xj=Vf Xy,W2 wEdge(Xy,v)/L4-Z0*Zb(loss[v])/B+0.04*Qe/N;};Z3 picked=Vf u){Wv)loss[v]-=extra[u*N+v];};Z3 We=L3(Xj,picked)Zp X0(We))Q5.Zl{"joint",Lq(We)});}}Ka>assignment(Zh Bt>&w,Zc n,Zb sign){Vk INF=Ya;Bt>u(n+1,0),v(n+1,0),minv(n+1);Z8>p(n+1,0),way(n+1,0);Vx used(n+1)Yz i=1;i<=n;i++){p[0]=i;Zc j0=0;fill(minv.Yj,minv.Ql,INF);fill(used.Yj,used.Ql,0);do{used[j0]=1;Zc i0=p[j0],j1=Tm Vu=INF;Vk*Qq=&w[Zx)(i0-1)*n]Yz j=1;j<=n;j++)if(!used[j]Qj Jj=sign*Qq[j-1]-u[i0]-v[j]Zp Jj<Tp){Tp=Jj;way[j]=j0;X7 Tp<Vu){Vu=Tp;j1=j;}}Xe<=n;j++)if(used[j]){u[p[j]]+=Vu;v[j]-=Vu Lr Tp-=Vu;j0=j1;}Y3 p[j0]!=0);do{Zc j1=way[j0];p[j0]=p[j1];j0=j1;}Y3 j0);}Zd p;}Ka>cycleCoverPath(Zb&Qr Z9 n=N+1;Vk FORBID=-1e7;Bt>w(Zx)n*n,FORBID)V5 a++)Za Hm<N;b++Y0!T9(W0)Zf w[Zx)a*n+b]=wEdge(W0;}Yb v++Y0 Ub==0)w[Zx)N*n+v]=0;if(Vv==Hv)w[Zx)v*n+N]=0;}Z3 p=assignment(w,n,-1);Z8>nxt(n)Yz j=1;j<=n;
j++)nxt[p[j]-1]=j-1;Qr W1 Ua<n;a++)Qr+=Tt[a]];Z8>cyc(n,-1);Z3 label=[&](){fill(cyc.Yj,cyc.Ql,-1)Xb c W1 s=0;s<n;s++)if(cyc[s]<0 Z9 x=s;Y3 cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;}Zd c;}Xb ncyc=label();Y3 ncyc>1 Qj Z2=-Ya;Zc ba=-1,bb=-1;Za Ua<n;a++Qj wa=Tt[a]]Yz b=a+1;b<n;b++)if(cyc[a]!=cyc[b]Qj g=Tt[b]]+w[Zx)b*n+nxt[a]]-wa-w[Zx)b*n+nxt[b]]Zp g>Z2){Z2=g;ba=a;bb=b;}}}Qi(nxt[ba],nxt[bb]);ncyc=label();}Z8>path;Za x=nxt[N];x!=N;x=nxt[x])path.Zl x);Zd path;}Yr Zo{Z8>p,Wq;Zg<ll>PO,PP;ll Y7=0,Gi=0,Ei=Tm G=0,E=0,invQG=Ue;Ys Hw{G=(Hr;invQG=(T6+G>=Ue)?(Ue/(T6+G)):2.0;}Ys Wa Qw&perm){p=perm;Wq.Ww,0);PO.Ww+1,0);PP.Ww+1,0);W5(0,Hv);Y7=Ur;fullGEi(p,Gi,Ei);Hw;}Ys W5(Zc a,Zc c){Yw=a;k<=c H9{Wq[Hg]=k;PO[Wz=PO[k]+O[Hg];PP[Wz=PP[k]+T5[Hg];}}Zb F()Kc Tl)-(Zb)Y7*Xu-0.002*E Wn at(Bq)Kc(k<0||k>=N)?-1:Hg;}};Yr Uk{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z6 Ys deltaBlock(Yu,Uk&m Xf=V3;Zc pa=V1(a-1),x1=Z1[a],xb=Z1[b-1],y1=Z1[b],yc=Z1[c],nc=V1(c+1);Zj o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc);Kb)+(n2&M)+(n3&M))-Jh o1&M)+(o2&M)+(o3&M));m.Hq)Lw);ll OA=W3,PA=Qg,OB=Yx[c+1]-Yx[b],PB=Y5[c+1]-Y5[b];H5=OB*PA-OA*PB;}Wj Xk(H0=c-b+1;if(lenA<=lenB){V6)Za y:Wl[Xh]Z9 q=Yi[y]Zp q>=b&&q<=c)Yc}}Y4{Yw=b;k<=c H9 Za x:Vy[Xh]Z9 q=Yi[x]Zp q>=a&&q<b)Yc}}Yq}Wj feasibleBlock(H0=c-b+1;V6)if(k+lenB>hi[Xh])Yc Yw=b;k<=c H9 if(k-lenA<lo[Xh])Yc Zd Xk(Up;}Z6 Ys applyBlock(Yg Z9*p=Jy+V8,x=Tw<y){Qp(t,p,Xa*x)Qx,T1;Qp(p+y,t,Xa*x)Lr{Qp(t,T1 Qx+y,p,Xa*x);Qp(p,t,Xa*y);}T2}Z6 Ys deltaSwap(Yu,Uk&m Ho;Zc J2],a=V1(p1-1),b=Z1[p1+1],c=Z1[p2-1],d=V1(p2+1);Zj o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d);Kb)+(n2&M)+(n3&M)+(n4&M))-Jh o1&M)+(o2&M)+(o3&M)+(o4&M));m.Hq+(n4 Vq)Lw+(o4 Vq);ll OM=Yx[p2]-Yx[p1+1],PM=Y5[p2]-Y5[p1+1];H5=(O[y]-O[x])*PM+O[y]*T5[x]+OM*T5[x]-O[x]*T5[y]-OM*T5[y];}Wj Kw(Zh Yg Ho,J2]Yz z:Wl[x]Z9 q=Yi[z]Zp q>p1&&q<=p2)Yc}Za z:Vy[y]Z9 q=Yi[z]Zp q>=p1&&q<p2)Yc}Yq}Wj L5(Zh Yg Ho,J2]Zp hi[x]<p2||lo[y]>p1)Yc Zd Kw(Up;}Z6 Ys applySwap(Yg){Qi(Z1[V8],Z1[V3]);T2}Z6 Zc pickDist(X5 Y0 N<=1)Zd 1;Zt r=X8;Zj hi32=Ko(r Wu,lo32=Ko r;Zc lim=(lo32<3435973837u)?Y6 Hv,12):(Hv);Zd 1+Wo(((Zt)hi32*Ko lim)Wu;}Ze Zg<Z8>>X3;Ka>PREF,J4;Vh Bd Z4,Lg Z4,Y8 Br,Q6,bPrice,L6;Vj Wr;Vh tax Br,toll;Ze ll prof Br;Vj lowP Z4,highP Z4;Yd slotPrices(){Yf Z9 l=0,n=0;ll a Z4;V4(u!=v Y0 isAnc(Qd||Vv<=Hh)++l;Vl!isAnc(v,u)&&Ub<Q0)a[n++]=Ji*T5[u]-O[u]*V9;}sort(a,a+n);ll*p=prof[u];p[l]=0;Yk<n;++k)p[l+Wz=p[l+k]+a[k]Xb x=lowP[u]=Xn l,Hh),y=highP[u]=Y6 l+n,Q0);ll Be=*min_element(p+x,p+y+1);Yw=x;k<=y H9 Hg-=Be;}Ye Yb v Qz l=Xn lowP[u],lowP[v]-1),r=Y6 highP[u],highP[v]-1)Zp l>r){To=1e5;Zf}Z3 f=Vf k){Zd prof[u][k]+prof[v][Wz;};Y3 l<r Z9 m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Y4 r=m;}To=Xu*f(l);}}Yd Kx(Zb t){Q6=.72;bPrice=.55;L6=.48;Wr=4;Ym++u)Wv)Y8[Wp=T9(Qd?sv(Qd*t-Qc(Qd-toll*To:-1e9;Za Jo=0;Jo<Wr;++Jo){Uy Qj Z2=-1e6,Xs=Z2;Xe<N;++j Qj q=Jo%2?Y8[j][i]-Bd[j]:Y8[Wk-Lg[j]Zp q>Z2)Xs=Z2,Z2=q;Vl q>Xs)Xs=q;X7 Xs<-10)Xs=Z2<-10?0:Z2;Zb&x=Jo%2?Lg[i]:Bd[i];x=.55*x+.45*(bPrice*Xs+(1-bPrice)*Z2);}}}Yd alternatives(Yu){Za Jo=0;Jo<2;++Jo){Uy Qj Z2=-1e6;Xe<N;++j Y0 Yi[Jo%2?i:j]==1+Yi[Jo%2?j:i]Um q=Jo%2?Y8[j][i]-Bd[j]:Y8[Wk-Lg[j];Z2=Xn q,Z2);X7 Z2<-10 Um&x=Jo%2?Lg[i]:Bd[i];x=(x+Z2)*.5;}}}Yd Uu{X3.Ww,{})V5++a H6&Qq=X3[a]Yz Hm<N;++b)if(T9(W0)Qq.Zl b)Xb Yt=Y6 24,Zc(Qq Yl));partial_sort(Qq.Yj,Qq.Yj+Yt,Qq.Ql,Vf x,Zc y){Zd Y8[a][x]-Q6*Lg[x]>Y8[a][y]-Q6*Lg[y];});Qq.Uz(Yt);}PREF.assign(Zx)N*24,0);J4.Ww,0)V5
++a){J4[a]=Wo X3[a]Yl;L7(X3[a].Yj,X3[a].Ql,PREF.Yj+Zx)a*24);}}Yr LinkHistory{Zc Yp Z4[16];Zu char pool Z4[16][16],options Z4[16];Ys Bv{Vm)Xe<Yt;j Qz n=0;Yk<Yt H9 if(Yp[i][k]>=0&&Yp[i][k]!=Yp[Wk)pool[Wk[n++]=k;options[Wk=n;}}Zc alternative(Zc i,Zc j,Zu seed Z9 n=options[Wk;Zd n?pool[Wk[(seed*n)>>8]:j Wn Yt=0,slot=0;Ys save(Yu){Uy)Yp[Un]][slot]=V1(Hd);slot=(slot+1)&15;Yt=Y6 Yt+1,16);Bv;}};Ze LinkHistory Y2;Vj Uf Z4,U1 Z4;Vj Bf Z4,active Z4,na;Vj rare,activeP;Vh conf,Q7;Yd updateCoalitions(Bw Y0 N<4)Zd;Vh ev Z4,tmp Z4;Z7+1<N;++i Z9 a=Un],b=Un+1];ev[i]=sv(W0*Z5 Uq(W0 Xb freq=0;Xe<Qm;j++)freq+=Y2.Yp[a][j]==b;Bf[a]=freq;ev[i]+=conf*(Ky+40*Z5)*freq/16.;tmp[i]=ev[i];}na=0;Bf[Z1.Hb]=0;Xe<N;j++)if(Bf[j]<rare)active[na++]=j;Zc qidx=((Hv)*58)/100;J5(tmp,tmp+qidx,tmp+(Hv))Vi thr=tmp[qidx]Xb Xv=0;Uy Y0 Hd==N||ev[i]<thr||i-Xv+1>=16||!Zs(16)){Yw=Xv;k<=i;++k){Uf[Xh]=i-k+1;U1[Xh]=k-Xv+1;}Xv=Hd;}}}Vj BADA Z4,Qs=0;Vh BESTV Z4;Yd refreshBad(Yu){Ze pair<Zb,Zc>Wf Z4;Zc n=0;Yk+1<Hi Z9 a=Xh,b=Z1[Wz Vi v=sv(W0*Z5 Uq(W0;Wf[n++]={v-Xn v,BESTV[a])-L6*Lg[b],a};}Qs=Xn 1,Y6 n,N/10));J5(Wf,Wf+Qs-1,Wf+n);Z7<Qs;++i)BADA[i]=Wf[i].Xs;}Jg propose(Bw,Uk&m,Zu Zr=0){Zt r0=X8;Zj b0=Ko(r0 Wu,b1=Ko r0;if(N>=5&&b0<(Zr?3650722201u:2018634629u)Z9 x=Wo(((Zt)b1*Ko N)Wu,y;{V7 xb=Yi[BADA[((b1 Hu)*Ko Qs)Hu]],msk=-Wo((Qs!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}V7 px=Z1[x];Zh Zj cs=Y6 Zr?Zr:24u,Ko J4[px]);Zt r1=X8 Xb prefDir=0;if(Zr&&Qm>=4&&(r1 Wu<1073741824u Z9 v=Y2.Yp[px][Zs(Qm)La y=Vw;}Vl!cs||Ko(r1 Wu<687194767u)y=Wo(((Zt)Ko r1*Ko N)Wu;Y4{Zj k1=1u+Ko(((Zt)Ko r1*cs)Wu Xb entry=PREF[Zx)px*24+Zs(Wo k1)];y=Yi[entry&0xFFFF];prefDir=entry Hu;X7 Ki Zt r2=X8 Xb glim=(Zr||Ko(r2 Wu<2576980378u)?Y6 6,N):N;Zc Jp=1+Wo(((Zt)Ko r2*Ko glim)Wu;Zh Yn lt=x<y;Yn sd=(r2&1ULL)!=0;if(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zp Zr&&((r2>>42)&7ULL)<3ULL Z9 clen=sd?Uf[Z1[y]]:U1[px];Jp=clen Wn a1=sd?x+1:Xn 0,x-Jp+1),b1p=sd?y:x+1,c1=sd?Y6 Hv,y+Jp-1):y-1;Zc b2=sd?Y6 x,y+Jp):Xn y+1,x-Jp+1);Xt=0;V8=lt?a1:y;Jk=lt?b1p:b2;V3=lt?c1:x;Qn;Yq}if(N>=3&&b1<1073741824u Z9 p1=Zs(N),d=1+pickDist(X9),p2=p1+d;if(p2>=N)Yc Xt=1;V8=p1;V3=p2;Jk=-1;deltaSwap(Up;Yq}Zj rl=Ko(X8 Wu Xb Wm=1+(rl>=2362232013u)+(rl>=3435973837u)Zp rl>=3951369912u)Wm=4+Zs(5)Xb d=pickDist(X9),i=Zs(N);Zh Yn fw=(X8&1ULL)!=0;Xt=0;V8=fw?i:i-d;Jk=fw?i+Wm:i;V3=fw?i+Wm+d-1:i+Wm-1;if(V8<0||Jk<=V8||V3<Jk||V3>=N)Yc Qn;Yq}Wj four(Bw,Uk&m,Zc Yy,Zc bias){Zt r=X8 Xb x=Zs(N),y Zp(r&7)<2&&Qs)x=Yi[BADA[Zs(Qs)]]Xb u=Z1[x]Zp(r&24)&&J4[u])y=Yi[PREF[24*u+Zs(1+Zs(Y6 12,J4[u])))]Vt];Vl(r&32)&&Qm>=4 Z9 Qy[Zs(Qm)La y=Vw Lr y=Zs(N)Zp Ki Zc a=Y6 x+1,y),c=Xn x+1,y)Xb p=1+Zs(Yy),q=1+Zs(Yy)Zp(r&192)Tz)p=Uf[Z1[y]],q=U1[u]Zp((r>>12)&15)<(Zu)bias)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q Lr b=a+p,d=c+q;if(a<0||b>=c||d>N)Yc Xt=2;V8=a;Jk=b;V3=d-1;m.j=c;Z3 cross=Lv Z9 x=V1(i-1),y=V1(j-1),v=V1(i),w=V1(j);Zj l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);m.Tu l&Vd+(h&Vd);m.Ks+(h Vq);};cross(a,c);cross(b,d);H5=(Yx[d]-Yx[b])*(Y5[c]-Y5[a])-(Y5[d]-Y5[b])*(Yx[c]-Yx[a]);Yq}Wj fourPrec(Zh J3;V6)Tk:Wl[Xh])if(Vw>=b&&Vw<d)Yc Yw=c;k<d H9 Tk:Vy[Xh])if(Vw>=b&&Vw<c)Yc Yq}Wj fourFeas(Zh J3;V6)if(k+d-b>hi[Xh])Yc Yw=c;k<d H9 if(k+a-c<lo[Xh])Yc Zc step=d-c-(b-a)Zp step)Yw=b;k<c H9 if(k+step<lo[Xh]||k+step>hi[Xh])Yc Zd fourPrec(Up;}Yd fourApply(J3;Zc temp Z4;Z3 p=Jy;L7(p+a,p+b,temp);L7(p+c,p+d,Hn)Qx+a+(d-c),p+b,(c-b)*Xa);L7(temp,Hn,p+d-(b-a));L7(Hn,Hn+(d-c),p+a);s.W5(a,d-1);}Wj Q8(Zh Yg){Zd Xt==2?fourFeas(Up:Xt==0?feasibleBlock
(Up:L5(Up;}Z6 Ys applyMove(Yg Y0 Xt==2)fourApply(Up;Vl Xt==0)applyBlock(Up;Y4 applySwap(Up;s.W4;}Ln deltaF(Zh Yg,Zc phase,Zb Z0=Ue Y0 phase==0)Zd-(Zb)H5*Xu;Vk v=dlogqFast(s.G,Z5,(Zb)m.dGi*0.001)-Z0*(Zb)H5*Xu-(Zb)m.dEi*2e-6;Zd(H7+H5>B&&H5>0)?-Ya:v;}Vh estimateT0(Bw,Zc phase Qj sum=Bu cnt W1 it=0;it<4000&&cnt<600;it++){Hp,phase)Zp d<0&&isfinite(d)){sum+=-d;cnt++;}}Zd cnt?(sum/cnt)/0.9:1e-6;}Ze Zo Kz;Vh U2=-Ya;Jg Q9;Yd Yo(Yu Y0 Q9)Zd;if(H7>B)Zd;Zb f=s.F(Lm f>U2){U2=f;Kz=s;}}Yd budgetPhase(Zk,X5,Lo){Zo Bg=s;Zb T0=estimateT0(s,X9,0),T=T0,Us=Ue/T,Xv=Zv Zi long it=0;H7>B;it++Y0(it&255)Tz Qj t=Zv Lx/Xn 1e-9,Zz-Xv);T=T0*pow(1e-4,Vb);Us=Ue/T;}Hp,0)Zp d<0&&Qe>=fastAccept(d*Us)Tq!Q8(Up)Zf Vo Zp H7<Bg.Y7)Bg=s;}s=Lq(Bg);}Yr Zn{Ze V0 Vs=1000000;Yn Vz=Zq Zc X1=0,Yv Z4={},D Z4,U3 Z4;alignas(32)X2 LOK[528],HIK[528],Y8[528];Ys adjust(Yu){Yk<Hi Z9&w=U3[Xh];w=V2 w+(D[k]?2:-1),4,20);}Wa s);Yk<Hi)Yv[Wz=Yv[k]+D[k];X1=Yv[N];}Vj Y9(Zc v,Bq){Zd Xn{0,Ub-k,k-Vv});}Ys refresh(Yu,Bq Z9 v=Xh;LOK[k]=Ub-k;HIK[k]=k-Vv;Y8[k]=U3[v];D[k]=Y8[k]*Y9(v,k);}Ys Wa Yu){Yk<Hi)Ls,k)Wn Ul(Zh Uk&m)Kc X1?Yv[Tn]-Yv[V8]:0;}Hc Reject>Yn run(Zc Ja,Zc to,Zc sh,Zc&X6,Reject&U4)Zh{Za j0=Ja;j0<=to;j0+=16 Z9 mx=0,sum=0;if(j0+15<=to){Za j=j0;j<j0+16;Ld,HIK[j]+sh))Tv[j];}}Y4{Za j=j0;j<=to;Ld,HIK[j]+sh))Tv[j];}X7 mx>8)Yc X6+=sum;if(U4(X6))Yc}Yq}Hc Reject>Zc Vu(Zh Yg,Zc L8,Reject U4)Zh{if(Vz)Zd 0;V7 a=V8,b=Jk,c=V3;if(Xt==2 Z9 j=m.j,d=c+1,z=-L8 Zp!run(a,b-1,d-b,z,U4)||!run(j,c,a-j,z,U4)||!run(b,j-1,d-j-b+a,z,U4))Zd Vs;Zd z;X7 Xt Z9 Wc[c],u=Y9(x,c),v=Y9(y,a)Zp Xn Qd>8)Zd Vs;Zd Y8[a]*u+Y8[c]*v-D[a]-D[c]Wn X6=-L8;if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)Zd Vs Zp!run(a,b-1,c-b+1,X6,U4)||!run(b,c,a-b,X6,U4))Zd Vs;Zd X6;}Ys L9(Zh Yg,Zc X6 Y0 Vz)Zd;V7 was=X1;X1+=X6;V7 a=V8,c=V3;if(Xt==1){Ls,a);Ls,c)Lr Yw=a;k<=c;++k)Ls,k)Zp X1){Yw=was?a:0;k<=(was?c:Hv);++k)Yv[Wz=Yv[k]+D[k]Zp was&&X6)Yw=c+2;k<=N H9 Yv[k]+=X6;}}};Vh rent;Ze Vk blend=0.253,alive=1.29,valuePrice=1.16;Ze Vk drop=2.4;Yd rerank(Yu,Zc u Z9 i=Hx,Yt=Tm r=1./(Uj)Vi Wf[24],Vg=0.002+100.0*Z5;Zc*Qq=PREF.data()+24*u;Tk:X3[u]Z9 j=Vw,p=V1(j-1)Vi join=sv(Qd*Z5 Uq(Qd,lost=sv(p,v)*Z5 Uq(p,v)Xb dv=Wx(v,i+(i<j)),du=Wx(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yx[j]-Yx[Hd],pm=Y5[j]-Y5[Hd];dCv=Ji*pm-V9*om;dCu=om*T5[u]-pm*O[u]Lr{ll om1=Yx[Hd]-Yx[j+1],pm1=Y5[Hd]-Y5[j+1],om2=Yx[i]-Yx[j],pm2=Y5[i]-Y5[j];dCv=om1*V9-pm1*Ji;dCu=O[u]*pm2-T5[u]*om2;}Zb penV=Vg*Y6 0.5,0.06*dv)+V2 0.65*Zb(dCv)*Xu,-0.5*Vg,2.0*Vg)Vi penU=Vg*Y6 0.5,0.06*du)+V2 0.65*Zb(dCu)*Xu,-0.5*Vg,2.0*Vg)Xb entry=((penV<=penU?2:1)<<16)|v;Zb forgone=p<0?0:lost-Bd[p]Vi Xj=join-rent*To-L6*forgone-(1-L6)*Lg[v]*Q6-Y6 penV,penU)-Vg*(0.25*abs(i-j)/N)Zp p>=0)Xj-=Q7*Vg*(Bf[p]/16.0)Zp v==X3[u].Xw())Xj+=.35*Vg;Zb z=join*r,reg=z-(Lg[v]+Bd[u])*r,di=abs(Hd-j),fee=r*To Vi pu=dCu*(r*Xu),pv=dCv*(r*Xu)Vi Lh=V2 Y6 pu+.1*du,pv+.1*dv),-1.,3.)Vi Ht=.29*Y6 8.,.2*Y6 du,dv))-.74*Y6 1.,.2*du)-.54*Y6 1.,.2*dv)Vi Li=1.9*z+3.02*reg-1.16*Xn 0.,reg)-1.18*forgone*r-1.37*Y6 1.,fee);Li+=Ht-.4*Y6 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X3[u].Xw());Li-=alive*(p>=0?Bf[p]/16.:0.);Li-=valuePrice*(.39*V2 pu,-1.,3.)+.25*V2 pv,-1.,3.)-.24*V2 Y6 pu,pv),-1.,2.)+.71*Lh+.51*V2 Lh,0.,2.));Xj=(1.-blend)*Xj*(r*4.9)+blend*Li-drop*(Hd==j)Xb k=Yt++;Y3 k&&Wf[k-1]<Xj){Wf[k]=Wf[k-1];Qq[k]=Qq[k-1];--k;}Wf[k]=Xj;Qq[k]=entry;}}Vh initialExtraPrice(Yu Qj sum=T7;Wv)sum+=abs(Zb(Ji)*Y5[N]-Zb(V9)*Yx[N])*Xu;Zd V2 0.003*N/(sum+0.1),0.45,4.0);}Vj tableQ Z4[32],slotsQ[25][32];Ze Zj Zm Br;Yd fillQ
(Zc u,Zu sh Z9 cs=Y6 sh,(Zu)J4[u]);Z7<32;++i Z9 h=slotsQ[cs][i];tableQ[u][i]=cs?PREF[u*24+h]:u;}}Yd initQ(Zu sh){Z7<=N;i++)Zm[i][N]=Zm[N][i]=0;Yw=1;k<=24;++k Qj prob=0,g=Bu j W1 i=1;i<=k;++i)g+=Ue/i;Z7<k;++i){prob+=g/k;g-=Ue/(Hd);Y3 j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Ym++u){fillQ(u,sh);Wv)Zm[Wp=(sr(Qd&Vd+((sr(Qd Vq<<19);}}Vj oldP=2,GAP=6,coalP=3;Wj quick(Bw,Uk&m){Zt r=X8 Xb u=Jh Zt(Zj(r))*N)Wu Zp Zc(r>>Ke(r Hu Vt)*na)Hu];Vl(r&3)Tz&&Qs)u=BADA[((r Hu Vt)*Qs)Hu]Xb id=0,x=Hx,e=tableQ[u][(r>>35)&31]Xb v=e Vt;if(Jh r>>47)&7)<oldP&&Qm>=4){id=((r>>56)*Qm)>>8;Qy[id]Zp v<0||V1(x+1)==v){id=Y2.alternative(u,id,(r>>4)&255);Qy[id La}e=v Wn y=Vw Zp Ki Yn Va=x<y;Yn Xz=((e Hu)&&((r>>40)&3))?Yn(e Vq:Yn(r>>42&1)Xb Jp=1+Jh(r>>50 Vt)*GAP)>>14)Zp Jh r>>43)&7)<coalP)Jp=Xz?Uf[v]:U1[u];{if(Xz?(x+Zc(Va)<Ub-8||x+Zc(Va)>Vv+8):(y-Zc(Va)<Hh-8||y-Zc(Va)>Q0+8))Yc X7!(e Hu)&&oldP>Zc(r>>47&7)&&Qm>=4 Z9 ref=id;Jp=1;if(Xz){Y3 y+Jp<N&&Y2.Yp[Z1[y+Jp-1]][ref]==Z1[y+Jp])++Jp Lr{Y3 x>=Jp&&Y2.Yp[Z1[x-Jp]][ref]==Z1[x+1-Jp])++Jp;}}Zc z=Xz?y+Jp:x+1-Jp;Zc a=V8=Va?Y6 x+1,Xn 0,z)):y;Zc b=Jk=Va?(Xz?y:x+1):Y6 x,Xn y+1,z))Xb c=Va?Xn y,Y6 N,z)):x+1;V3=c-1;Zc i=a?Z1[a-1]:N,j=Z1[b-1],k=Z1[c-1],A=Z1[a],D=Z1[b],C=c==N?N:Z1[c];Zj g=Zm[i][D]+Zm[j][C]+Zm[k][A],h=Zm[i][A]+Zm[j][D]+Zm[k][C];m.dGi=Zc(g&X4-Zc(h&X4;m.dEi=Zc(g Kq-Zc(h Kq;H5=(Yx[c]-Yx[b])*(Qg)-(Y5[c]-Y5[b])*(W3);Yq}Vj crossed Z4[6],xc Z4,scan;Vh term,Jq;Ze X2 Lj Br;Z6 Zc Bh(Yu,Zc a,Zc c Qu=Z1[a-1],v=Z1[c-1],Wc[c];Zd Lj[u][y]+Lj[v][x]-Lj[u][x]-Lj[v][y];}Yd pairCuts(Yu,Zc u Z9 a=Hx+1,n=0,k[6]Zp a<N)Za z=0;z<J4[u];z Qz b=Yi[PREF[24*u+z]Vt]Xb d=abs(b-a)Zp!b||d<2 Xr v=Z1[b-1],Wc[b]Xb A=Wx(x,b)+Wx(y,a)Xb B=Wx(u,b-1)+Wx(v,a-1)Xb g=Bh(s,W0-Zc(term*28000*(Zb(d)/N+.16*Y6 9,Y6 A,B)))Lm n>=6&&g<=k[5]Xr t=Y6 n,5);Y3 t&&k[t-1]<g)k[t]=k[t-1],Hj[t]=Hj[t-1],--t;k[t]=g;Hj[t]=y;n=Y6 6,n+1);}xc[u]=n;}Wj braid(Lb,Zc Yy,Zc bias Qu=Ve(N),x=Hx+1 Zp!xc[u]||x>=N)Yc Zc y=Yi[Hj[Ve(1+Ve(xc[u]))]]Zp x>y)Qi(x,y)Zp!x||x+1>=y)Yc Zc a=0,b=0,c=0,d=Tm Z2=-1e99;Xe<scan;j++){Zt w=Q1 Xb i=1+Jh(w Wu*Yy)Wu Xb k=(w&15)<(Zu)bias?i:1+Jh(w>>8 Vt)*Yy)Hu)Xb A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zp!A||A<0||B>=C||D>=N Xr f=w&16?Bh(s,A,C):Bh(s,B,D);ll Y7=(Yx[D]-Yx[B])*(Y5[C]-Y5[A])-(Y5[D]-Y5[B])*(Yx[C]-Yx[A])Vi q=f-Y7*Jq;if(q>Z2)Z2=q,a=A,b=B,c=C,d=D,H5=Y7;X7!a)Yc Xt=2;V8=a;Jk=b;V3=d-1;m.j=c;Z3 add=Lv Z9 x=Un-1],y=Z1[j-1],v=Un],w=Z1[j];Zj l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);m.Tu l&Vd+(h&Vd);m.Ks+(h Vq);};add(a,c);add(b,d);Yq}Vh coins[4096];Vj multiK,nShift;Wj fan(Lb,Zb Us,Zb Z0,Zb slack,Zb&Wg){Zt a=Q1,b=Q1 Xb u=Jh Zt(Zj(a))*N)Wu Zp Zc(a>>Ke(a Hu Vt)*na)Hu];Vl!(a&3)&&Qs)u=BADA[((a Hu Vt)*Qs)Hu]Xb i=Hx+1,e=tableQ[u][a>>35&31],v=e Vt;if(Zc(a>>46&7)<oldP&&Qm>=4){Qy[(a>>56)*Qm>>8 La e=v Wn j=Vw Zp i==j||i-1==j)Yc Yn Xz=e Hu&&(a>>40&3)?Yn(e Vq:Yn(a>>42&1)Zp Xz?Wx(v,i-(i>j))>8:Wx(u,j-(i<=j))>8)Yc Zc x=i==N?N:Un],y=!j?N:Z1[j-1];ll q=Yx[j]-Yx[i],p=Y5[j]-Y5[i]Vi P=Xu*Z0*p,Q=Xu*Z0*q;Zc Jp=Zc(a>>43&7)<coalP?(Xz?Uf[v]:U1[u]):1+Jh(a>>50)*nShift)>>14)Xb mn=i<j?(Xz?j+1:0):j+1,mx=i<j?(Xz?N:i-1):i-1;if(mn>mx)Yc Bq=Xz?Y6 mx,j+Jp):Xn mn,i-Jp);Zj l=Zm[Wp,h=Zm[u][x]+Zm[y][v];Vk Vg=Z5*Ky;Zb th=1/Us,Z2=Bu kept=-1;Za t=0;t<multiK;t Qz w=k+(Xz?t:-t)Zp w>mx||w<mn)w=Xz?mn+t-1:mx-t+1;if(w<mn||w>mx)Xd Zc o=w?Z1[w-1]:N,d=w<N?Z1[w]:N;Zj ge=l+Zm[y][d]+Zm[o][x],L8=h+Zm[o][d]Xb dg=Zc(ge&X4-Zc(L8&X4,dr=Zc(ge Kq-Zc(L8 Kq Vi Jr=coins[b&4095]*th;Zb z=slack+dg*Vg-dr*2e-6-(Yx[w]-Yx Hy*P+(Y5[w]-Y5 Hy*Q+Jr;if(z>Z2){Z2
=z;Wg=Jr;kept=w;m.dGi=dg;m.dEi=dr;Xd}b>>=12;X7 kept<0)Yc k=kept;V8=Y6{i,j,k});V3=Xn{i,j,k})-1;Jk=i+j+k-V8-V3-1;H5=(Yx[k]-Yx Hy*p-(Y5[k]-Y5 Hy*q;Yq}Vj maxBlock,extendC;Jg lift(Yg,Zn&w,Zb Jr,Ui,RNG&r Xf=Tn;Yn Xx=b-a<c-b;if(Y6 b-a,c-b)>4||c-a<3)Yc Zt keep[8]={};Z3&Qq=Xx?L1:Lz;Z3 add=Vf v H6*p=&Qq[Le*v]Yz z=0;z<Le;z++)keep[z]|=p[z];}Xb l=Xx?b:a,h=Xx?c:b;Yw=Xx?a:b;k<(Xx?b:c)H9 add(Xh)Xb p Z4,t Z4,n=0,f=0;Yn spread=extendC&&Ve(16)<extendC;Zc Jb=-1;Za d=0;d<h-l;d Qz k=Xx?l+d:h-d-1,x=Xh;Yn force=keep[x>>6]>>(x&63)&1 Zp!force&&spread&&k==Jb){force=Kh add(x);X7 force Y0 n>=maxBlock)Yc t[n++]=x;if(spread&&((Xx?Uf[x]:U1[x])>1))Jb=k+(Xx?1:-1)Lr p[a+f++]=x;X7!n||!f)Yc if(Xx){L7(Lt+a,Lt+b,p+a+f);L7(t,t+n,p+c-n)Lr{Ta(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);L7(Lt+b,Lt+c,p+a+n)Wn dg=0,de=0,Vu=-w.Ul(m),u=V1(a-1),v=u;ll po=Yx[a],dc W1 i=a;i<=c;i Qz x=i==c?V1(c):p[i],y=V1(i);Zj j=sr(u,x),k=sr(v,y);dg+=Zc(j&Vd-Zc(k&Vd;de+=Zc(j Vq-Zc(k Vq;u=x;v=y;if(i==c)Xd Zc d=Wx(x,i)Zp d>8)Yc Vu+=d*w.U3[x];dc+=(po-Yx[Yi[x]])*T5[x];po+=O[x];X7 H7+dc>B||dg*Ky*Z5-de*2e-6-Z0*dc*Xu+Jr<=Zw*Vu)Yc L7(p+a,p+c,Lt+a);s.W5(a,c-1);H7+=dc;s.Gi+=dg;s.Ei+=de;s.Hw;w.L9(s,m,Vu);Yq}Vh Bi[65536],therm,baseNoise;Vj lenG,keepG;Jg heatBath(Lb,Zb Us,Ui,Zb&Wg Z9 a=(Qs&&Ve(4)Tz)?(Yi[BADA[Ve(Qs)]]+1)%N:Ve(N)Xb Wm=Y6 N-a,Ve(16)<keepG?Uf[Z1[a]]:1+Ve(lenG))Xb b=a+Wm,Wc[b-1],lo0=0,hi0=N-Wm;Za i=a;i<b;i++Qu=Un];lo0=Xn lo0,Hh-i+a);hi0=Y6 hi0,Q0-i+a)Yz v:Vy[u])if(Vw<a)lo0=Xn lo0,Vw+1)Yz Ux)if(Vw>=b)hi0=Y6 hi0,Vw-Wm);X7 lo0>hi0)Yc Zc l=V1(a-1),h=V1(b);Z3 Xj=Lv){Zj z=sr(i,j);Zd Zc(z&Vd*Z5*Ky-Zc(z Vq*2.e-6;}Vi Q6=Z0*Xu*(Qg),beta0=Z0*Xu*(W3)Vi c0=Xj(l,x)+Xj(y,h)-Xj(l,h)-Q6*Yx[a]+beta0*Y5[a];Zu Vp=Q1 Vt;Zb T=therm/Us,ss=Bu Wq=-1;Zb Z2=c0+T*baseNoise*Bi[Q1 Vt]-Y6 2.e-3,Zw*8);Yw=lo0;k<=hi0+Wm;k++Y0(k>=a&&k<=b)||(k<a?k:k-Wm)<lo0||(k<a?k:k-Wm)>hi0 Xr i=V1(k-1),j=V1(k)Vi z=Xj(i,x)+Xj(y,j)-Xj(i,j)-Q6*Yx[k]+beta0*Y5[k]Vi nx=Bi[(Vp+k)Vt]*T;if(z+nx>Z2)Z2=z+nx,Wq=k,ss=nx;X7 Wq<0)Yc V8=Y6 a,Wq);V3=Xn b,Wq)-1;Jk=Wq<a?a:b;Qn;Wg=Xn 0.,ss);Yq}Vj invK,invQ Z4[12],nr Z4;Yd Uo{Yb v Qz n=Tm Qh[12];Ye{if(Y8[Wp<-1e6 Um x=Y8[Wp-Q6*Bd[u]Xb t=Y6 11,n)Zp n==12&&x<=Qh[11])Zf Y3 t&&x>Qh[t-1])Qh[t]=Qh[t-1],invQ[v][t]=invQ[v][t-1],t--;Qh[t]=x;invQ[v][t]=u;n=Y6 12,n+1);}nr[v]=n;}}Vj layers;Vh Tb,Lk,recovery;Vh weightR,limitR,pruneR,H2;Ze array<ll,3>oldKey[24];Vj W6;Vj tick,Bj;Vh caution;Vj dead Br;Vj nextK,stepK;Z6 Ys turn(Kr,Zh Uk&m,Zc X6 Y0 w.Vz){Vo;Zd Wn*p=Jy+V8,x=Tw<y){Qp(t,p,Xa*x)Qx,T1;Qp(p+y,t,Xa*x)Lr{Qp(t,T1 Qx+y,p,Xa*x);Qp(p,t,Xa*y)Wn was=w.X1;w.X1+=X6;Zc Xv=was?H8[V8]:0;ll o=Yx[V8],r=Y5[V8];Yw=V8;k<=V3;k Qz v=Xh;Z3&z=data0[v];Vw=k;Yx[Wz=o+=z.o;Y5[Wz=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Y8[k]=w.U3[v];w.D[k]=b*Xn 0,Xn l,h));H8[Wz=Xv+=w.D[k];X7 w.X1 Y0!was)fill(H8+1,H8+V8+1,0)Zp!was)fill(H8+V3+2,H8+N+1,Xv);Vl X6)Yw=V3+2;k<=N H9 H8[k]+=X6;}s.W4;}Jg Tc;Jg Ll(Kr,Zh Uk&m,Zb room,Ui,Zc Wr Y0 Wr==W6)Tc=Zq Zc L8=w.Ul(m);oldKey[Wr]={H7,s.Gi,s.Ei};Z3 no=[]Wo{Yc}Xb v=w.Vu(s,m,L8,no)Zp v==w.Vs)Yc turn(s,w,m,v);room-=v*Zw;Zc cuts[3]={V8,V8+Tn-Jk,Tn}Xb g=-1;Zb low=1e5;Yw:cuts)if(k&&k<N Z9 x=Z1[k-1],y=Xh Lc Vi z=(e&X4*Ky*Z5-.002*((e Kq*Ky)-Bd[x]-Lg[y]Zp z<low)g=k,low=z;X7 g>0 Qu=Z1[g-1],v=Z1[g]Xb limit=Y6 J4[u],stepK)Xb n=Y6 invK,nr[v])Vi Z2=Wr?-Lk:0.,remain=Tm Bk=Wr?-Lk-limitR*H2:0.;Zb ceiling=Wr?pruneR*H2:0.;Uk more,backup;Zc arg1=N,arg2=N;Zh Yn branch=Wr&&!Tc;Zb Xs=Z2,credit=0.;Zc Js=limit+n;Zc trials=Js?nextK:Bu z0
=0,Wm=1;Zc a0=Z1[g-1],b0=Z1[g];Zj L8=Zm[a0][b0]Yz t=0;t<trials;t+=2 Z9 z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;Zc i=g,j=g;if(z<limit)j=Yi[PREF[u*24+z]Vt];Y4 i=Yi[invQ[v][z-limit]]+1;Zc Jp=Wm Zp++z0==Js)z0=0,++Wm;if(i==j||i==j+1 Xr a=Y6 i,j),b=Xn i,j)Xb xi=i==g?a0:Un-1],yi=i==g?b0:i==N?N:Un],xj=j==g?a0:j?Z1[j-1]:N,yj=j==g?b0:Z1[j];Zj one=Zm[xi][yj],two=L8+(i==g?Zm[xj][yj]:Zm[xi][yi]);ll po=Yx[i],pp=Y5[i],O2=Yx[j]-po,P2=Y5[j]-pp;Zc k0=i>j?Xn a+1,b-Jp):Xn 0,a-Jp),k1=i>j?Y6 b-1,a+Jp):Y6 N,b+Jp)Yz Xz=0;Xz<2;Xz Qz k=Xz?k1:k0;if(k==a||k==b)Zf Uk h;Zc L=h.a=Y6 a,k),D=Xn b,k),C=h.b=a+b+k-L-D;h.c=D-1;if(L==V8&&D-1==V3&&C==cuts[1]Tq!w.Vz&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8)Xr xk=k?Z1[k-1]:N,yk=k<N?Xh:N;Zj A=one+Zm[xj][yk]+Zm[xk][yi],Z=two+Zm[xk][yk];h.dGi=Zc(A&X4-Zc(Z&X4;h.dEi=Zc(A Kq-Zc(Z Kq;h.dC=(Yx[k]-po)*P2-(Y5[k]-pp)*O2;Zb rem=room+h.dGi*Ky*Z5-Kk*h.dEi-h.dC*Z0*Xu;Zc d=w.Ul(h)Zp rem+Zw*d<=Bk Xr p=w.Vu(s,h,d,Vf z){Zd rem<=Zw*z+Bk;}Lm p==w.Vs||rem<=Zw*p+Bk Um Kf=room+deltaF(s,h,1,Z0)Vi K0=Kf-Zw*p;if(K0<=Bk)Zf array<ll,3>Wf{H7+h.dC,s.Gi+h.dGi,s.Ei+h.dEi}Xb ix=Wr;Y3 ix<=W6&&oldKey[ix]!=Wf)ix++Zp ix<=W6 Tq K0>0 Y0!Xk(s,h))Zf turn(s,w,h,p);Yq}{Z3 weak=Vf x,Zc y Y0 x==N||y==N)Zd 0.;Zb q=Bd[x]+Lg[y]Lc;Zd q-(e&X4*Ky*Z5+.002*((e Kq*Ky);}Vi opt=Xn{weak(xi,yj),weak(xj,yk),weak(xk,yi)});K0+=Y6 ceiling,weightR*opt)Zp K0<=Hz Xr x=Z1[L],y=Z1[D-1]Zp tick-dead[x][y]<Bj)K0-=caution*H2;if(K0<=Hz||!Xk(s,h)Tq K0>Z2 Y0 branch)backup=more,Xs=Z2,credit=remain;Z2=K0;more=h;remain=Kf;arg1=x;arg2=y;}Vl h.a!=more.a||h.b!=more.b||h.c!=more.c){backup=h;Xs=K0;credit=Kf;}Bk=Xn Bk,Hz-ceiling);}}X7 more.b Y0 Ll(s,w,more,remain,Lu,Wr-1))Yq dead[arg1][arg2]=tick;if(backup.b&&!Tc){Tc=Kh if(Ll(s,w,backup,credit,Lu,Wr-1))Yq}}}Uk inv;inv.a=V8;inv.c=V3;inv.b=cuts[1];inv.dC=-H5;inv.dGi=-m.dGi;inv.dEi=-m.dEi;turn(s,w,inv,-v);Yc}Yr Survival{Zc H1=0,n Z4,Xy Z4;Ys L9(Yu){++H1 Qf Qu=Xh,v=V1(k+1)Zp n[u]&&Xy[u]==v)n[u]++;Y4 n[u]=1,Xy[u]=v;}}Zb strength Y1 Kc n[a]&&Xy[a]==b?Y6 1.,Zb(n[a])/Xn H1,1)):0.;}}U5;Yr Trellis{using U64=Zt;Ze V0 M=3841,H=8192,K=12288,J=4096;Yr Arc{J6 v,Jb;};Yr Front{Zc tail,Yp;Zb score;};Yr Set{U64 Wf;Zc head;ll U6;U64 sig;};Yr Map{Set Ws[M+1]Xb Yt=Bu Qq[H]={};X2 Wt[4][J],Yp[4][M+1];Ys Wa){Yt=0;memset(Qq,0,sizeof(Qq));memset(Wt,0,sizeof Wt)Wn slot(U64 x){Zu g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Y3 Qq[g]&&Ws[Qq[g]].Wf!=x)g=(g+1)&(H-1);Zd g Wn add(U64 x,U64 sig=0 Z9&i=Qq[slot(x)]Zp!i){i=++Yt;Ws[i]={x,-1,0,sig}Yz Hm<4;b++H6&w=Wt[b][(sig>>(b*12))&(J-1)];Yp[b][i]=w;w=i;}}Zd i;}}tables[2];Front line[2][K];Arc choice Z4[K];X2 p[M]Z4;U64 Wf[512],Q3[M],tag Z4,K1[M]Xb n=Bu Jt=3840;Zb Xv=0.283,Yp=Xv;Trellis(){RNG r(93979)Yz z=0;z<512;z++){Wf[z]=(Q1&~511ull)|z;if(z<505)tag[z]=Q1&~(U64(J-1)<<((z&3)*12));}}Ys save(Yu,Zb Vb Y0 Vb<Yp||n>=Jt||n>=M-1)Zd;copy_n(Jy,N,p[n++]);Yp+=(.985-Xv)/Jt;}Ys solve(Zk,Zb Td,Zc U7=0,Zb Z0=1.){copy_n(Jy,N,p[n])Xb r=n+1-U7;U8(Q3,r,0);U8(K1,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->Wa);x->Ws[x->add(0)].head=0;u[0]={N,-1,0}Vi Wh=Z5*Ky;Zb Z2=Wd;Zc end=-1,idx=-1;Zb Wg=0;Z3 w=[&]Y1{Zj h=Zm[a][b];Zd(h&X4*Wh-(h Kq*Kk;}Xb by[M]Qf Y0!(k&3)&&Zv>Td)Xd y->Wa)Yz j=0;j<r;j Qz v=p[j+U7][k];Q3[j]^=Wf[v];K1[j]^=tag[v];by[j]=y->add(Q3[j],K1[j])Wn q=Bu ref=Xh,Q7=k?Z1[k-1]:N;Wg+=w(Q7,ref)-Yx[k]*T5[ref]*Xu*Z0;Za h=1;h<=x->Yt;h++){Set&Ja=x->Ws[h]Zp Ja.head<0)Zf Za Hm<4;b++)Za t=y->Wt[b][(Ja.sig>>(12*b))&(J-1)];t;t=y->Yp[b][t]){U64 X6=Ja.Wf^y->Ws[t].Wf;Zc z=X6&511 Zp(z
&3)!=b||z>=N||X6!=Wf[z]||lo[z]>k||hi[z]<k Um Kf=-1e30;Zc arg W1 i=Ja.head;i>=0;i=u[i].Yp Qj f=u[i].score+w(u[i].tail,z)Zp f>Kf)Kf=f,arg=i;}Kf-=Ja.U6*T5[z]*Xu*Z0;Set&to=y->Ws[t];to.U6=Ja.U6+O[z]Zp q>=K)Zf choice[k][q]={(J6)z,(J6)arg};v[q]={z,to.head,Kf};to.head=q;if(t==by[r-1]Z9 Xy=k+1<N?Z1[Wz:N;Zb f=Kf-Wg+w(z,Xy)-w(ref,Xy)Zp f>Z2)Z2=f,end=k,idx=q;}++q;}X7!q)Xd Qi(Qd;Qi(x,y);X7 end<0)Zd;Z3 ans=Z1;Yw=end;k>=0;k--H6 a=choice[k][idx];idx=a.Jb;ans[k]=a.v;X7 X0(ans)&&scoreF(ans)>s.F()+Wd Y0 fullCost(ans)<=B)s.Wa ans),Yh Vl Z0<2.5&&Zv<Td)solve(s,Td,U7,Z0==1.?1.5:2.5);}}};Ze Trellis net;Yr Flow{Zt known Z4[8]={};X2 Jb Z4={},Lh Z4={}Xb periods=Tm turn=1.,nov=1.,response=1.,switched=-1.;Ys observe(Yu,Zb Xl Z9 dif=0,add=0,dist=0 Qf Qu=Xh,v=k==Hv?N:Z1[Wz;Zt&Qq=known[u][v/64],h=Qa(v&63);dif+=v!=Jb[u];add+=!(Qq&h);Qq|=h;dist+=Y6 12,abs(Lh[u]-k));Lh[u]=k;Jb[u]=v;X7++periods==1)Zd;Zb z=dif+.03*N;turn+=.2*(Zb(dif)/N-turn);nov+=.2*(add/z-nov)Vi movement=V2 dist/(9.*z)-(1.23-.46*Xl),-.55,.55);response=exp(0.5625*movement)Vi detect=nov;if(switched<0&&Xl<Tb&&Xl>=.18&&detect<0.07){switched=Xl;Tb=Xl;}}}Kt;Yr Pivot{Zc mode=1,extent=12,outer=5;Zc every=2048,bias=5;Zb heat=.35,Xv=.28;Yr Option{ll Y7;Zb Wf;Zc Jn,K0,risk,X6;};Yr List{Option a[16]Xb n,edge;Ys put(Option q Z9 j=n++;Y3 j&&a[j-1].Wf<q.Wf)a[j]=a[j-1],--j;a[j]=q;}};Yr Pick{Uk m;Zc mid=0,X6=Tm Xj=0,Wf=0;};Vh jitter(Zb amp,Zu seed,Zc u,W2 amp*Bi[((seed^Zu(u*509+v))*0x9e3779b9u)Hu];}Yn choose(Yu,Zh Zn&w,Zc h,Ui,Zb Jr,Zb scatter,Zu seed,Pick&ans){List Va[41],Xx[41]Xb sizes[2]={};Vk Wh=Z5*Ky;Zh Yn clean=T6+s.G>=1.;V7 f=Z1[h-1],t=Z1[h];Zu Be=Zm[f][t]Yz Xz=0;Xz<2;Xz Qz n=Xz?N-h:h;Z3 groups=Xz?Xx:Va;Za Jc=0;Jc<=Y6 n-1,extent);Jc Qz i=Xz?h+Jc:h-Jc;Zc u=Xz?Un]:Un-1]Zp Wx(u,h-1+Xz)>8||(!Jc&&mode==2))Zf Z3&q=groups[sizes[Xz]];q.n=0;q.edge=u Zp!Jc)q.put({0,0,h,0,0,0});Y4 Za Wm=1;Wm<=Y6 n-Jc,outer);Wm Qz c=Xz?i+Wm:i-Wm;Uk m;V8=Xz?h:c;Jk=i;V3=(Xz?c:h)-1 Zp!Xk(Up)Xd Zc X6=w.Vu(s,m,w.Ul(m),[]Wo{Yc}Lm X6==w.Vs Xr p=c?Z1[c-1]:N,d=c<N?Z1[c]:N;Zu L8=Zm[p][d]+Zm[Un-1]][Un]];Zu Li=Xz?Zm[p][t]+Zm[Un-1]][d]:Zm[p][Un]]+Zm[f][d]Xb g=Zc(Li&X4-Zc(L8&X4,r=Zc(Li Kq-Zc(L8 Kq;ll money=(Yx[Tn]-Yx Hy*(Y5[i]-Y5[V8])-(Y5[Tn]-Y5 Hy*(Yx[i]-Yx[V8]);q.put({money,g*Wh-r*Kk-money*Z0*Xu-X6*Zw,c,g,r,X6});X7 q.n)++sizes[Xz];}}Za Ua<sizes[0];a++)Za Hm<sizes[1];b++H6&x=Va[a];Z3&y=Xx[b]Xb u=x.edge,v=y.edge Zp(u==f&&v==t)||(mode==3&&u!=f&&v!=t))Zf Zu e=Zm[Wp Xb g=Zc(e&X4-Zc(Be&X4,r=Zc(e Kq-Zc(Be Kq Vi center=g*Wh-r*Kk+Jr;Zb noise=jitter(scatter,seed,Qd Vi Q2-1.e-12;Z7<x.n;i++H6&l=x.a[i]Zp clean&&l.Wf+y.a[0].Wf<cutoff)Xd Xe<y.n;j++H6&z=y.a[j]Zp clean&&l.Wf+z.Wf<cutoff)Xd Uk m;V8=l.Jn;V3=z.Jn-1;Jk=Hx+1;m.j=Vw;m.dGi=g+l.K0+z.K0;m.dEi=r+l.risk+z.risk;H5=l.Y7+z.Y7;Zc X6=l.X6+z.X6;Zb d=Wb,1,Z0)-Zw*X6;if(d+Jr<=0 Um X1=d+Jr+noise;if(X1>ans.Wf)ans={m,h,X6,d,X1},Q2-1.e-12;}}}Zd ans.mid!=0;}Yd apply(Kr,Zh Pick&ans H6&m=ans.m;Zc h=ans.mid;Z3 b=Lt Zp Jk<h)rotate(b+V8,b+Jk,b+h)Zp m.j>h)rotate(b+h,b+m.j,b+Tn);T2 s.W4;w.L9(s,m,ans.X6);}Yn drive(Kr,RNG&r,Zb Us,Ui Z9 h=1+Ve(Hv)Zp Qs&&Ve(8)<bias)h=Y6 Hv,Yi[BADA[Ve(Qs)]]+1);Pick a;Zu seed=Q1 Zp!choose(s,w,h,Lu,coins[seed&4095]/Us,heat/Us,seed,a))Yc apply(s,w,a)Zp!w.X1)Yh Yq}};Yd refreshValues(Yu){Za Ua<N;++a){BESTV[a]=-1e9;Za c:X3[a])BESTV[a]=Xn BESTV[a],sv(a,c)*Z5 Uq(a,c)-L6*Lg[c]);}}Yd mirror(Kr,Zu Zr){T8=!T8;Qi(O,T5);Qi(Vy,Wl);Qi(Lz,L1);Ta(topo.Yj,topo.Ql);Vm Z9 l=lo[i];lo[i]=Hv-hi[i];hi[i]=Hv-l;data0[i]={Zc(O Hy,H3};Qi(Bd
[i],Lg Hy;xc[i]=0;Xe<i;j++){Qi(SR[i*N+j],SR[j*N+i]);Qi(Lj[Wk,Lj[j]Hy;Qi(tax[Wk,tax[j]Hy;Qi(Y8[Wk,Y8[j]Hy;Qi(dead[Wk,dead[j]Hy;}}Za t=0;t<Qm;t Qz a Z4;U8(a,N,-1);Yf Z9 Qy[t]Zp v>=0)a[v]=u;}Ye Y2.Yp[u][t]=a[u];}Y2.Bv;Z3 flip=[&](Zo&x){Ta(x.p.Yj,x.p.Ql);x.W5(0,Hv);};Qi(Uf,U1)Zp U5.H1){Survival tmp{};tmp.H1=U5.H1;U8(tmp.Xy,N,-1)V5 a Qz b=U5.Xy[a]Zp b>=0)tmp.Xy[b]=a,tmp.n[b]=U5.n[a];}U5=tmp;X7 Kt.periods Z9 L8 Z4;U8(L8,N,N)V5 a++){L8[Kt.Jb[a]]=a;Kt.Lh[a]=Hv-Kt.Lh[a];}copy_n(L8,N,Kt.Jb)V5 a++){Kt.known[a][N/64]&=~(Qa(N%64))Yz Hm<a;b++H6&x=Kt.known[a][b/64];Z3&y=Kt.known[b][a/64]Zp((x>>(b%64))^(y>>(a%64)))&1)x^=Qa(b%64),y^=Qa(a%64);}}}flip(s);flip(Kz);w.Wa s)Qf)H8[Wz=H8[k]+w.D[k];Z7<He;i++)Ta(net.p[i],net.p[i]+N)Xb lower Z4,upper Z4;Yf Z9 a=Hh,b=Q0 Yz v:Vy[u])a=Xn a,Vw+1)Yz Ux)b=Y6 b,Vw-1);lower[u]=a;upper[u]=b;}Vk local=.47,dis=.65,Y7=.72;Ye V4(Y8[Wp>-100. Z9 i=Hx,j=Vw;Z3 penalty=Vf a,Bq,Zc d Z9 Wq=k-(d<k)Vi charge=Zb((Yx[k]-Yx[d])*T5[a]-(Y5[k]-Y5[d])*O[a])*Xu;Zc Jp=Xn 0,Xn lower[a]-Wq,Wq-upper[a]));Zd Y7*V2 charge,-.4*H2,2.*H2)+dis*H2*Y6 1.,.24*Jp);}Vi fee=Y6 penalty(u,j,i),penalty(v,Hd,j));Y8[Wp=sv(Qd*Z5-Qc(Qd-.075*To-local*(fee+H2*.55*abs(i-j)/N);}Jm;J0;}Jg scramble(Kr,RNG&r,Zb Us,Ui){V0 K=6,H=1<<K;Zc Jn[K+1],tag Z4,K2[K]={}Xb Jt=Y6 N,K+Ve(86)),a=Ve(N-Jt+1),b=a+Jt;Jn[0]=a;Jn[K]=b;Yw=1;k<K;k Qz l=a+1+(Jt-1)*(k-1)/(K-1),h=a+1+(Jt-1)*k/(K-1)Vi mx=-1e30;Za j=l;j<h;j++Qu=Z1[j-1],v=Z1[j]Vi z=Bd[u]+Lg[v]-sv(Qd*Z5+T4.4*H2;if(z>mx)mx=z,Jn[k]=j;}}Z7<K;i++)Yw=Jn[i];k<Jn[Hd]H9 tag[k]=i;V6)Tk:Vy[Xh]Z9 j=Vw Zp j>=a&&tag[j]!=tag[k])K2[tag[k]]|=1<<tag[j];}Zb edge[K+1][K+1],dp[H][K+1]Xb pre[H][K];Z7<=K;i++)Xe<=K;j++Qu=V1((i==K?a:Jn[Hd])-1),v=V1(j==K?b:Jn[j]);edge[Wk=sv(Qd*Z5-T4.78/Us Wn Wq[H]={a};ll Tx[H]={};dp[0][K]W1 m=1;m<H;m Qz i=Xp(m),q=m&(m-1);Wq[m]=Wq[q]+Jn[Hd]-Jn[i];Tx[m]=Tx[q]+Yx[Jn[Hd]]-Yx[Jn[i]]Yz z=m;z;z&=z-1 Z9 j=Xp(z),p=m^(1<<j)Vi&f=dp[m][j];f=-1e30;if(K2[j]&~p Xr sum=0 Zp!w.Vz)Za t=Jn[j];t<Jn[j+1];t Qz g=w.Y9(Z1[t],t+Wq[p]-Jn[j]Lm g>8){sum=-1;Xd}sum+=g*w.Y8[t];X7 sum<0)Zf Za y=p?p:1<<K;y;y&=y-1 Z9 t=Xp(y)Vi x=dp[p][t]+edge[t][j]Zp x>f)f=x,pre[m][j]=t;}f-=Zw*sum+Zb(Tx[p])*(Y5[Jn[j+1]]-Y5[Jn[j]])*Xu*Z0;}}Zc j W1 i=1;i<K;i++)if(dp[H-1][i]+edge[i][K]>dp[H-1][j]+edge[j][K])j=i;Zc t=b,tmp Z4;Yn U0=Zq Za m=H-1;m;Z9 h=pre[m][j];U0|=t!=Jn[j+1]Yz y=Jn[j+1];y>Jn[j];)tmp[--t]=Z1[--y];m^=1<<j;j=h;X7!U0)Yc Zo q=s;L7(tmp+a,tmp+b,q.p.Yj+a);q.Wa q.p)Zp q.Y7>B)Yc s=move(q)Zp!w.Vz){w.Wa s);Vm)H8[Hd]=H8[i]+w.D[i];w.X1=H8[N];X7!w.X1)Yh Yq}Yr Drift{J6 lag[32]Z4;Zc at=Tm ema=-1;Zb observe(Yu,Zc n,Zb goal,Zc U0,Zb Te,Zb Q6 Z9 different=0,index=at++%n;Vm Qu=Un],v=V1(Hd);different+=lag[index][u]!=v;lag[index][u]=v;X7 at<=n)Zd 1.;Zb Bl=(different+.05*N)/(U0+.05*N)Vi ref=(N*(1.-exp(-Te*8192*n*.46/N))+.05*N)/(goal+.05*N)Vi rel=V2 Bl/ref,.35,2.5)Zp ema<0)ema=rel;ema+=.17*(rel-ema);Zd pow(ema,Q6);}}drift;Yd anneal(Zk,X5,Lo,Zb heat=Ue,Zb mu0=T7 Y0 heat>.5&&N>=50)Kx(Qo+s.G));Vk curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;V7 mode=1,Yy=4,bias=6;Vk factor=2.09,initprice=0.71,pEnd=0.747;scan=2;term=.6;Zb qq=1./L4;Jq=29000/(qq*100+.002);Uy){xc[i]=0;Xe<N;++j)Lj[Wk=Zc(Jq*(qq*sv(i,j)-Qc(i,j)));}Jq*=Xu;Vk live=0.874,kept=1.4,rho=.27,Kv=.05;Zb ema=-1;Zc hist Z4;Vm)hist[Un]]=V1(Hd);V7 chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Zb&d:Bi Qj u=(Zs(1048576)+.5)/1048576.;d=-log(-log(u));}weightR=.9;limitR=.5;pruneR=.7;H2=Uj;layers=7;recovery=2.18;nextK=30
;stepK=5;Tb=.34;Vk grantW=0.76,gateW=1,radiusW=1.5;V7 freq=8;caution=.6;Bj=17;Vk lose=2.52;invK=stepK;if(invK&&N>=50)Uo Vi Xl=0;Vk ramp=lose*1.875,pivot=.018;V7 liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Z7<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP=5;conf=1.5;Q7=.06;rent=.05;Zh Yn adapt=N>=20,Xm=heat>0.5;if(Xm){Qm=Y2.slot=0;U8(Uf,N,1);U8(U1,N,1);}Zb Vg=0.001+38.0*Y6 0.01,Z5)Vi T0=adapt?Vg*(Xm?0.38:0.135):heat*estimateT0(s,X9,1)Vi Tend=adapt?Vg*0.055:T0*1e-4;Zb Us=Ue/T0,adj=T7;long Xy=Tm Xv=Zv,invDur=Ue/Xn 1e-9,Zz-Xv);Yh long Ut=0,Vc=0;Zn Ht;Zo peak;Zb K3=-Ya;Zc arcs=0 Zi Zh Z3&Qq:Wl)arcs+=Zc(Qq Yl);Zh Zu Zr=N<50?0u:(4*arcs<N?6:13);V7 fq=15-mode;if(Zr)initQ(Zr);Yn H4=Hf&&H7<=B;if(H4){U8(Ht.U3,N,4);Ht.Wa s);Ht.Vz=Kh Ye if(Hh||Q0!=Hv)Ht.Vz=Zq}Zb control=Ue;Zc Wi=0;Vk extra=(Hf)?initialExtraPrice(s):T7;Zb Zw=T7,Z0=Ue;Z3 Tf=[&](){H4=false Zp!Wy)Zd;Z3 p=Q4(Z1)Zp X0(p)&&Ur<=B)s.Wa p);Y4 s=Kz;Wy=0;Yh}Vi Ju=.625;Zb Tg=.45;Zb wave=.34,wake=Bu pairA Z4,pairB Z4,paid Z4,np=0;Z3 clearWave=[&](Y0!Q9)Zd;Z7<np;i Qz a=pairA[i],b=pairB[i];SR[a*N+b]-=Zu(paid Hy<<17;Zm[a][b]-=Zu(paid Hy<<19;}Q9=Zq np=0;Ly.Hw Zp!Wy)Yh};constexpr Zb sens=.92,goalTune=1.1,startLag=.28;V0 tau=15;Ze Pivot dual;RNG pivotRng(X9.s^0xabb195c18ULL)Zi;;Vc++Y0(Vc&255)Tz Qj t=Zv;tick=1+Bj+Zc(Vc>>10)Lx*invDur;Xl=Vb;if(Q9&&(Vb>=wake||Vb>=Tg||Vb>=Ju||Vb>=.965))clearWave(Lm H4&&!Q9&&Vb>=wave&&Vb<.925&&Vb+.01<Tg&&Vb+.009<Ju){wave=Vb+.036;wake=Vb+.007;Zc amount=V2 Zc(1.8e6/Us),60,520);Yw=1;k<N;k Qz a=Z1[k-1],b=Xh Zp Bf[a]<8||pivotRng.range(10)Um loss=Bd[a]+Lg[b]-sv(W0*Z5+Qc(W0 Zp loss<-.55*H2)Zf pairA[np]=a;pairB[np]=b;paid[np++]=amount;SR[a*N+b]+=Zu(amount)<<17;Zm[a][b]+=Zu(amount)<<19;}Q9=Kh Ly.Hw;X7 H4&&Vb>=Tg&&Vb<.956&&!(Vc&16383)){Tg+=.25;mirror(s,Ht,Zr);K3=-1e20;Z3 invert=[](Z3 Qq Z9 Jb Z4;U8(Jb,N,-1);Vm)if(Qq[i]>=0)Jb[Qq[i]]=i;copy_n(Jb,N,Qq);};invert(hist);Yk<Y6 tau,drift.at)H9 invert(drift.lag[k]);X7 H4&&Vb>.25&&!(Vc&511))Ut+=scramble(s,Ht,X9,Us,Lu)Zp H4&&dual.mode&&Vb>=dual.Xv&&Vb<.982&&!(Vc&(dual.every-1))&&dual.drive(s,Ht,pivotRng,Us,Lu))++Ut;if(Hf&&Vb>=.08+U5.H1*.15)U5.L9(s)Zp Hf&&!(Vc&16383))Kt.observe(s,Vb)Zp Hf Y0!He&&Vb>=net.Yp){Kx(Z5);Jm;}net.save(s,Vb);X7 Hf&&Vb>=Ju&&Vb<.975&&!Uw){Ju+=.085;Zo b=Kz;Zb f=U2;net.solve(b,Zz,Xn 0,He-960)Lm U2>f+Wd&&U2-s.F()+Zw*Wy>(Z0-1)*(Kz.Y7-H7)*Xu){s=Kz;if(H4){Wy=0;Ht.Wa s);}}X7 N>=20&&(Vc&16383)Tz Y0!Vc||(Vc&Vd==0)J0;X7 Zr Y0(Vc&8191)Tz)updateCoalitions(s,X9)Zp Xm&&(Vc&4095)Tz Qj f=s.F(Lm f>K3){peak=s;K3=f;X7(Vc&Vd==0){Y2.save(peak);K3=-Ya;}X7(Vc&511)Tz Qu=Jh Vc>>8)%N);rerank(s,u);rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,Zr);fillQ((u+1)%N,Zr);X7 Xm)Z0=Ue+initprice*extra*Xn T7,Ue-Vb/pEnd);Vl mu0>T7)Z0=Ue+mu0*Xn T7,Ue-1.2*Vb);X7 H4 Qj u=Vb/stopsoft;if(u>=Ue)Tf();Y4{if(Vc&&!Wy)++Wi;if(Vc&&(Vc&8191)Tz){control=V2 control*exp(.10*(CH*.18-Wi/32.0)),.04,4.0);Wi=0 Zp!Ht.Vz&&(Vc Vt)Tz)Ht.adjust(s);}Zw=Vg*.075*.25*control*pow(2.0/.075,u*u);}X7 adapt&&Vc&&(Vc&8191)Tz Qj rate=(Ut-Xy)/8192.0;Zb decay=Zr&&Xm?fade:0.01;Zb Te=factor*(Zr?1.2:Ue)*(Xm?0.019:0.003)*pow(decay,Vb*(1+curve*(1-Vb))*cooldown)Xb changes=0;Vm Z9&h=hist[Un]],v=V1(Hd);changes+=h!=v;h=v;}Zb goal=N*(1-exp(-kept*Te*8192/N))Vi Bl=changes/(goal+.02)Zp Hf){Bl*=Kt.response;if(Vb>=startLag)Bl*=goalTune*drift.observe(s,tau,goal,changes,Te,sens);X7 ema<0)ema=Bl;ema+=(Bl-ema)*rho;Zb step=V2-Kv*log(.025+live*ema+(1-live)*rate/(Te+1e-6)),-.06,.06
);adj=V2 adj+step,-1.8,Ue);Xy=Ut;}Us=Ue/(T0*pow(Tend/T0,Vb)*exp(adj));}Lk=recovery/Us;Uk m;Zb Wg=-1;if(Zr&&Vc%GRate==0 Y0!heatBath(Jz,Us,Z0,H4?Zw:0,Wg))Zf}Vl Zr&&(X9.s>>60)<(Zu)mode Y0!((X9.s&7)?braid(Jz,Yy,bias):four(Jz,Yy,bias)))Zf}Vl Zr&&Jh X9.s>>60))<mode+fq Y0 Wo(X9.s>>48&15)<chance Y0!fan(Jz,Us,Lu*Y6 10,Wy),Wg))Zf}Vl!quick(Jz))Zf}Vl!propose(Jz,Zr)Um d=Wb,1,Z0)Zp H4 Z9 L8=Ht.Ul(m)Vi Jr=Hs;Z3 rescue=[&](Zb bump Y0 Xt||Xl<pivot)Zd;Zb grant=Jr*(lose+Xl*Xl*ramp)Zp Xl>=Tb+.01&&d+grant<=bump&&Jh X9.s>>34)&15)<freq Y0 d+grant+radiusW*H2<=bump)Zd;Z3 loss=Vf a,Zc b Y0 a<0||b>=N)Zd 0.;Zc Wc[b]Lc;Zd Bd[x]+Lg[y]-(e&X4*Ky*Z5+(e Kq*Kk;}Vi opt=Xn{loss(V8-1,Jk),loss(V3,V8),loss(Jk-1,Tn)});grant=gateW*grant+grantW*opt;X7 d+grant>bump&&Xk(Up){W6=Xl>=Tb?layers:0;if(Ll(s,Ht,m,d+Jr,Lu,W6)){++Ut Zp!Wy)Yh}}}Zp d+Jr+Zw*L8<=0){rescue(0);Zf}Z3 U4=Vf x){Zd d+Jr<=Zw*x;}Xb X6=Ht.Vu(s,m,L8,U4)Zp X6==Zn::Vs||U4(X6)Y0!Xt&&Xl>=pivot Z9 z0=Z1[V8],z1=Z1[Jk]Xb pay=Ht.Vz?0:Ht.Y8[V8]*Ht.Y9(z0,V8+Tn-Jk)+Ht.Y8[Jk]*Ht.Y9(z1,V8);rescue(Zw*(pay-L8));}Zf X7!(Xt==2?fourPrec(Up:Xt?Kw(Up:Xk(Up)Y0!Xt&&Zc(X9.s>>50&15)<liftR&&lift(s,m,Ht,Jr,Lu,X9)){Ut++Zp!Wy)Yh}Zf X7!Xt)turn(s,Ht,m,X6);Y4{Vo;Ht.L9(s,m,X6);}}Y4{if(d<0&&d+(Hs)<=0 Tq!Q8(Up)Zf Vo;}Ut++Zp!Wy&&(d>0||H4||Z0!=Ue)&&H7<=B)Yh}clearWave();Tf();Yh Qs=0;}Ze uint16_t J7 Br;Vj Vn=0;Yd buildNetEdges(Y0!He){Vn=0;Zd;}Uy)memset(J7[i],0,sizeof(uint16_t)*N)Yz r=0;r<He;++r){Zh X2*Qq=net.p[r];Yk+1<Hi)J7[Qq[k]][Qq[Wz]++;}Vn=He;}Ln J8(Zc a,Zc b Y0 a<0||b<0||a>=N||b>=N||!Vn)Zd T7;Zd Y6 Ue,Zb(J7[a][b])/Vn);}Yr Band{using U64=Zt;Yr Kg{U64 a,b;Kg operator&(Kg x)Kc{a&x.a,b&x.b};}Kg operator|(Kg x)Kc{a|x.a,b|x.b};}Ys mark(Bq){(k<64?a:b)|=Qa(k&63);}Ys del(Bq){(k<64?a:b)&=~(Qa(k&63))Wn Wt()Kc a?Xi(a):64+Xi(b)Wn pop(Y0 a Z9 i=Xi(a);a&=a-1;Zd i Wn i=Xi(b)+64;b&=b-1;Zd i;}Yn has(Bq)Kc((k<64?a:b)>>(k&63))&1 Wn Yt()Kc Bm(a)+Bm(b);}operator Yn()Kc a||b;}};Ze Kg Yv(Zc i){Zd{i<64?(Qa i)-1:Ha,i<=64?0ULL:(Qa(i-64))-1};}Ze V0 M=128,H=1<<16,W=1024,K=24;Yr Job{Zc at,to,early,late,Ja,Xy,Wm,Zz;ll o,p;Kg Vy,pref;};Yr Line{Kg rem,due;Zc tm,Xy;Zu hash;Zb Xj;};Yr Ed{Zb raw,f;Zu code;Zc src;J6 J9;};Yr Back{J6 father,J9;}Xb Yy=244,degree=15,Js=112,cap=6;Zb W7=1.;Zb fee=0.188,noise=.044,alpha0=.24,disp=.12;Zc cutbin[W*(K+8)]Vi margin=.11,bins=126;Zb noise0[4096]Vi wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Z4={}Xb tries=5,land=2;Zb breadth=1.04,capRange=.6,wide=1.4;Hl>select(Bw Z9 n=Y6{N,126,Js/2+Zs(Js)}Lm Qe>=chance Z9 Xv=Zs(N-n+1)Zp Zs(5)Tz)Xv=Zs(2)?0:N-n;U8(brk,N,1);Zd{Xv,Xv+n}Wn Yt=Y6 land,(n+10)/11)Vi K4=Uj,cash Z4,Kf Z4;Zc Kl Z4,center[2]Xb Va=N,Xx W1 i=1;i<N;i Qz a=Un-1],b=Un]Vi ev=sv(W0*Z5-Qc(W0;cash[i]=(ev-grip*(Bd[a]+Lg[b]))/K4+mix*(Vn?J8(W0:U5.strength(W0);Kl[i-1]=i;}cash[0]=.5;Zb g=1.e6;Zc Wt=Zs(N),Xs=Zs(N)Yz r=0;r<tries;r Qz i=1+Zs(Hv),a=Un-1]Xb num=Y6 J4[a],14)Zp!num Xr u=X3[a][Zs(num)]Xb j=Hx Zp!j||abs(j-i)<n/6||abs(j-i)>capRange*N Um b=cash[i]+cash[j]+(Bd[a]+Lg[u]-sv(a,u)*Z5+Qc(a,u))/K4;if(b<g)Wt=i,Xs=j,g=b;}center[0]=Wt;center[1]=Xs;Zb fuzz=wobble*(.5+Qe)Vi w=wide*Y6 N,Xn n,Zc(n*(1+Qe))))Yz i=1;i<N;++i Z9 d=N;Xe<Yt;j++)d=Y6 d,abs(i-center[j]))Vi z=(d*Yt-.42*n)/w;Zb near=z;Kf[i]=near+breadth*cash[i]-fuzz*Bi[X8 Vt];brk[i-1]=0;}J5(Kl,Kl+n-1,Kl+Hv,[&]Y1{Zd Kf[a]<Kf[b];});Yk<n-1;k Qz i=Kl[k];Va=Y6 i,Va);Xx=Xn i,Xx);brk[i-1]=1;}Va=Xn 0,Va-1);Xx=Y6 N,Xx+1)Zp Va<n/6)Va=0;if(N-Xx<n/6)Xx=N;Zd{Va,Xx}Wn K5=0,tab[H]={},loc[H],own Z4,Jd[M],Ug;Zu Wf[M]Vi Xj[M][M],share
[M],Q7[M],Wh,K4;ll po[M],pp[M]Xb pi[M];Job J9[M];Ed pool[W*(K+8)];Line Xw[W],after[W];Back route[M][W];Band(){RNG gen(212733)Zi Z3&x:Wf)x=gen.Yp();}Zb w Y1 Zh{Zj e=Zm[a][b];Zd(e&X4*Wh-(e Kq*Kk;}Ys prepare(Bw,Zc l,Zc r,Yn Ty){K4=Uj;Wh=Z5*Ky;Zc m=0;U8(own,N,-1)Yz i=l;i<r;Z9 j=Hd;Y3 j<r&&!brk[j-1])++j;Job&z=J9[m++];z.at=i;z.to=j;i=j;}Ug=m;if(Ty)Ta(J9,J9+m);po[0]=pp[0]=pi[0]=0;Z7<m;i++H6&z=J9[i]Xb a=z.at,b=z.to;Zc low=0,K3=N;V6 Qu=Xh;own[u]=i;low=Xn low,Hh-k+a);K3=Y6 K3,Q0-k+a);}z.Wm=b-a;z.early=Ty?r-K3-z.Wm:low-l;z.late=Ty?r-low-z.Wm:K3-l;z.o=W3;z.p=Qg Zp Ty)Qi(z.o,z.p);z.Ja=Z1[Ty?b-1:a];z.Xy=Z1[Ty?a:b-1];po[Hd]=po[i]+z.o;pp[Hd]=pp[i]+z.p;pi[Hd]=pi[i]+z.Wm;Jd[i]=i;}sort(Jd,Jd+m,Lv){Zd J9[i].late<J9[j].late;});Z7<m;i++)J9[Jd[i]].Zz=i;Zc Ul=l?Z1[l-1]:N,Yp=r<N?Z1[r]:N;J9[m].Xy=Ty?Yp:Ul;J9[m].Ja=Ty?Ul:Yp;Z3 arc=[&]Y1{Zd Ty?w(b,a):w(W0;}Yz Ua<=m;a++Qu=J9[a].Xy,b=a==m?0:a+1,v=J9[b].Ja;Zb z=arc(Qd;Q7[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(Ty?Lg[u]-Bd[v]:Bd[u]-Lg[v]))+alpha0*(Ty?Lg[u]:Bd[u]));}Z7<=m;i++){Job&d=J9[i];d.pref={};d.Vy={}Zp i<m)Yw=d.at;k<d.to;k Qz v=Xh Yz a:(Ty?Wl[v]:Vy[v]))if(own[a]>=0&&own[a]!=i)d.Vy.mark(own[a]);}Zb Qh[K]Xb nn=0,ind[K]Xb k=i==m?0:Hd;Xe<=m;j++Qj Vu=arc(d.Xy,J9[j].Ja)-Q7[j]+share[j?j-1:m]-share[i];Xj[Wk=Vu/K4;if(Vn&&j!=m&&j!=i&&j!=k Qj ns=Ty?J8(J9[j].Ja,d.Xy):J8(d.Xy,J9[j].Ja)Zp ns>0.01)Vu+=0.12*K4*ns;X7 j==m||j==i||j==k Um z=Vu-disp*K4*(.014*abs(pi[k]-pi[j])+.2*Y6 4,Xn{0,J9[j].early-pi[k],pi[k]-J9[j].late}))Lm nn==degree&&Qh[nn-1]>=z Xr t=Y6 nn,degree-1);Y3 t&&Qh[t-1]<z)Qh[t]=Qh[t-1],ind[t]=ind[t-1],--t;Qh[t]=z;ind[t]=j;nn=Y6 nn+1,degree);}Xe<nn;j++)d.pref.mark(ind[j]);}}Ys scan(Zk,X5,Zc l,Zc r,Yn Ty,Zb Td){prepare(s,X9,l,r,Ty)Xb m=Ug;Line*x=Xw,*y=after;x[0]={Yv(m),Yv(m),0,m,0,0}Xb n=1,Z2=-1,ix=Tm K3=1.e-12,low=-1.;Zc owner=0,id0=-1;Zb ev=fee*K4*(.4+1.2*Qe),eta=noise*K4*1.7*Qe Vi inv=W7*Xu/K4;ev/=K4;eta/=K4;Z7<4096;i++)noise0[i]=eta*Bi[X8 Vt];Yk<m&&n;k++Y0!(k&3)&&Zv>Td)Xd Zc num=0;K5++Xb counts[256]={}Vi floor=low-margin;Kg suffix={~Yv(k+1).a&Yv(m).a,~Yv(k+1).b&Yv(m).b}Yz j=0;j<n;j++H6&t=x[j];Kg a=t.rem;Zc w=Jd[t.due.Wt()],expires=J9[w].late,at=t.tm;if(expires<at Xr v=t.Xy;Kg heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Xb gaps=heads.Yt();Kg Km=(heads|J9[v].pref)&a;Zc Be=heads.Wt(Lm Be+1<m&&a.has(Be+1))Km.mark(Be+1)Zp expires==at)Km={},Km.mark(w);Y3 Km Z9 i=Km.pop();Z3&z=J9[i]Zp z.early>at||z.late<at||(i!=w&&expires<at+z.Wm)||(z.Vy&a)Xr g=gaps+Zc(i&&a.has(i-1))+Zc(a.has(Hd))-1;if(g>cap)Zf ll C=0;if(i!=Be){Kg b=a&Yv(i);Y3 b Qu=b.Wt()Xb e;if(u<64){U64 Q3=(~b.a)&(Ha<<u)Zp Q3){e=Xi(Q3);b.a&=(Ha<<e)Lr{e=64;b.a=0;}}Y4{U64 Q3=(~b.b)&(Ha<<(u-64));e=64+Xi(Q3);b.b&=(Ha<<(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Zb d=t.Xj+Xj[v][i]-C*inv;Kg tail=a;tail.del(i)Zp tail.a==suffix.a&&tail.b==suffix.b Qj Y7=d+Xj[i][Wz Zp Y7>K3)K3=Y7,Z2=k,owner=j,id0=i;}Zu h=t.hash^Wf[i]Xb b=(h+Wf[i]*13585u)Hu;Zb fit=d-ev*g+noise0[X8&4095]Zp fit<floor&&n>Yy/2&&h!=0 Xr e;if(tab[b]==K5&&pool[loc[b]].code==h&&pool[loc[b]].J9==i){e=loc[b]Zp d<=pool[e].raw)Zf counts[cutbin[e]]--Lr tab[b]=K5,loc[b]=e=num++Xb bin=84+Zc(V2(fit-low)*bins,-84.,171.));counts[bin]++;cutbin[e]=bin;pool[e]={d,fit,h,j,(J6)i};}}Zc cap=Yy,K6=255;Y3 K6>0&&cap>counts[K6])cap-=counts[K6--]Zp num>=Yy)low+=(K6-84)/bins;Y4 low=Xn-2.5,low-.2);n W1 Ua<num&&n<Yy;a Qz b=cutbin[a]Zp b<K6||(b==K6&&--cap<0)Xr j=n++;Z3&c=pool[a]Xb i=c.J9;Z3&z=J9[i];Z3&t=y[j];t=x[c.src];route[k][j]
={(J6)c.src,(J6)i};t.Xj=c.raw;t.rem.del(i);t.due.del(z.Zz);t.tm+=z.Wm;t.Xy=i;t.hash=c.code;}Qi(x,y);X7 Z2>=0 Z9 ids[M];ids[Z2]=id0;ix=owner;Yw=Z2-1;k>=0;k--H6 z=route[k][ix];ids[k]=z.J9;ix=z.father;}Z3 p=Z1;Zc a=Ty?r-pi[Z2+1]:l;Yk<=Z2;k++H6&z=J9[ids[Ty?Z2-k:k]]Yz j=z.at;j<z.to;j++)p[a++]=Z1[j];X7!X0(p))Zd;if(Ur>B)W7=Y6 32.,W7*1.35);Y4{W7=Xn 1.,W7*.91)Zp scoreF(p)>s.F()+1.e-12)s.Wa p),Yh}}}Ys apply(Zk,X5,Zb Td){Y3 Zv<Td H6[l,r]=select(s,X9)Xb a=r-l;scan(s,X9,l,l+a,Zs(2),Td);}}};Yd polish(Zk,Lo){Z8>firstSucc(N),lastPred(N);Yn K7=Kh Y3 K7&&Zv<Zz){K7=Zq Za Ua<N&&Zv<Zz;a++)Za Wm=1;Wm<=4;Wm++)Za dir=0;dir<2;dir++)Za d=1;d<N;d++){Uk m;Xt=0;if(dir==0){V8=a;Jk=a+Wm;V3=Jk+d-1 Lr{Jk=a;V3=a+Wm-1;V8=a-d;X7 V8<0||V3>=N||Jk>V3)Xd Qn Zp Wb,1)>Wd&&Q8(Up){Vo;K7=Kh}X7 Zv>=Zz)Xd Uy Z9 fs=N,lp=-1;Tk:Wl[Un]])fs=Y6 fs,Vw)Yz u:Vy[Un]])lp=Xn lp,Hx);firstSucc[i]=fs;lastPred[i]=lp;}Za Ua+2<N&&Zv<Zz;++a Z9 x=Z1[a],cMax=Y6{Hv,hi[x],firstSucc[a]-1})Yz c=a+2;c<=cMax;++c Z9 y=Z1[c]Zp lo[y]>a||lastPred[c]>=a)Zf Uk m{};Xt=1;V8=a;Jk=-1;V3=c;deltaSwap(Up Zp Wb,1)>Wd&&L5(Up){Vo;K7=Kh Xd}}}}Yh}Yd Qk(Zo&W8,Qw&We){Zo W9;W9.Wa We);Yn improves=W8.Y7>B?W9.Y7<W8.Y7:W9.Y7<=B&&W9.F()>W8.F()+Wd;if(improves&&X0(We)){W8=Lq(W9);Yo(W8);}}Yd mergeChains(Zk,X5,Zc Va,Zc Xx,Zb K8){Yr Chain{Z8>jobs,required;Zg<ll>U6{0};}Uh[2];Z8>color(N,-1),Qh(N,0)Xb Xz=0;V7 run=1+Zs(6);Yw=Va;k<Xx;Z9 Td=Y6 Xx,k+1+Zs(run))Zi;k<Td;++k Z9 v=Xh;Chain&c=Uh[Xz];color[v]=Xz;c Qb.Kp;Qh[v]=Zc(c Qb Yl);c.U6.Zl c.U6.Hb+Ji);}Xz^=1;X7 Tr.Xo)Zd;Za d=0;d<2;++d)Tk:Uh[d]Qb Z9 K2 W1 Jl)if(color[u]==1-d)K2=Xn K2,Qh[u]);Uh[d].required.Zl K2);}V7 n0=Uh[0]Qb Yl,n1=Tr Yl,Th=2*(n1+1);Vk Xg=-1e100;Bt>dp((n0+1)*Th,Xg);Zg<Zu char>Qt(dp Yl,0);V7 Ul=V1(Va-1),after=V1(Xx);Vk gainWeight=Qo+s.G);Z3 arc=Vf u,W2 gainWeight*sv(Qd Uq(Qd;};dp[0]=dp[1]=0;Z7<=n0;++i)Xe<=n1;++j Z9 U7=i*Th+2*j,k=Va+i+j;if(dp[U7]==Xg&&dp[U7+1]==Xg Xr prev0=i?Uh[0]Qb[i-1]:Ul,prev1=j?Tr[j-1]:Ul;ll ctx=L0+Yx[Va]+Uh[0].U6[i]+Uh[1].U6[j]Yz d=0;d<2;++d Z9 h=d?j:i,other=d?i:j;Zh Chain&c=Uh[d]Zp h==Zc(c Qb Yl)||c.required[h]>other Xr v=c Qb[h]Zp k<Ub||k>Vv Um f0=dp[U7]+arc(prev0,v),f1=dp[U7+1]+arc(prev1,v)Xb dest=d?U7+3:U7+Th;dp[Lp=Xn f0,f1)-K8*Zb(ctx*V9)/B;Qt[Lp=f1>f0;}}Zc i=n0,j=n1,off=i*Th+2*j;Zc d=dp[off+1]+arc(Tr.Hb,after)>dp[off]+arc(Uh[0]Qb.Hb,after);Z8>p=Z1;Yw=Xx-1;k>=Va;--k Z9 Jb=Qt[i*Th+2*j+d];Hg=d?Tr[--j]:Uh[0]Qb[--i];d=Jb;}Qk(s,p);}Yd K9(Zk,X5,Zc Yy,Zc maxRun,Zb K8,Lo){Yr Unit{Zc Bn,end,Bo,latest;ll U6,Z0;};Zg<Unit>Ug;Z8>owner(N)V5 Z9 b=Y6 N,a+1+Zs(maxRun));Unit u{a,b,0,N,W3,Qg}Yz h=a;h<b;++h Z9 v=Z1[h];owner[v]=Ug Yl;u.Bo=Xn u.Bo,Ub-(h-a));u.latest=Y6 u.latest,Vv-(h-a));}Ug.Zl u);a=b;}V7 n=Ug Yl;Yy=Y6 Yy,n);V7 masks=1<<(Yy-1),Js=2*Yy,Ws=masks*Js;Vk Xg=-1e100;Z8>needed(n*Yy,0)Yz Xw=0;Xw<n;++Xw)Za t=0;t<Yy&&Xw+t<n;++t){Zh Unit&u=Ug[Xw+t]Yz h=u.Bn;h<u.end;++h)Za p:Vy[Z1[h]]Z9 idx=owner[p]Zp idx>=Xw&&idx!=Xw+t)needed[Xw*Yy+t]|=1<<(idx-Xw);}}Vk Wh=Qo+s.G);Bt>link(n*(4*Yy+1))Yz Ua<n;++a)Za b=Xn 0,a-2*Yy);b<Y6 n,a+2*Yy+1);++b Z9 x=Z1[Ug[a].end-1],y=Z1[Ug[b].Bn];link[a*(4*Yy+1)+2*Yy+b-a]=Wh*sv(x,y)Uq(x,y);}Bt>dp(Ws,Xg),Yp(Ws);Zg<Zu J6>back((n+1)*Ws);Z8>Yt(masks),advance(1<<Yy)Yz m=1;m<masks;++m)Yt[m]=Yt[m>>1]+(m&1)Yz m=1;m<(1<<Yy);++m)advance[m]=(m&1)?1+advance[m>>1]:0;dp[Yy-1]W1 Je=0;Je<n;++Je Y0(Je&7)Tz&&Zv>=Zz)Zd;fill(Yp.Yj,Yp.Ql,Xg)Yz m=0;m<masks;++m Z9 Xw=Je-Yt[m]Zp Xw<0||Xw>=n Xr Jf=m<<1;if(n-Xw<Yy&&(Jf>>(n-Xw))Xr Wq=Ug[Xw].Bn;ll ctx=L0+Yx[Wq]Yz Q3=Jf;Q3;Q3&=Q3-1){Zh
Z3&u=Ug[Xw+Xp(Q3)];Wq+=u.end-u.Bn;ctx+=u.U6 Wn Jv=((1<<Y6 Yy,n-Xw))-1)&~Jf Zi;Jv;Jv&=Jv-1 Z9 t=Xp(Jv),b=Xw+t Zp(needed[Xw*Yy+t]&~Jf)||Wq<Ug[b].Bo||Wq>Ug[b].latest Xr combined=Jf|(1<<t),Jc=advance[combined],dest=(combined>>(Jc+1))*Js+Yy+t-Jc;Zb Z2=Xg;Zc Q7 W1 z=0;z<Js;++z Qj Kf=dp[m*Js+z]Zp Kf==Xg Xr a=Xw+z-Yy;if(a>=0)Kf+=link[a*(4*Yy+1)+2*Yy+b-a]Zp Kf>Z2){Z2=Kf;Q7=m*Js+z;}X7 Z2==Xg)Zf Z2-=K8*Zb(ctx*Ug[b].Z0)/B;if(Z2>Yp[Lp){Yp[Lp=Z2;back[(Je+1)*Ws+Lp=Q7;}}}dp.Qi(Yp)Wn z=max_element(dp.Yj,dp.Yj+Js)-dp.Yj Zp dp[z]==Xg)Zd;Z8>p(N)Xb end=N;Za Je=n;Je>0;--Je Z9 Xw=Je-Yt[z/Js],idx=Xw+z%Js-Yy;Zh Z3&u=Ug[idx];end-=u.end-u.Bn;L7(Lt+u.Bn,Lt+u.end,p.Yj+end);z=back[Je*Ws+z];}Qk(s,p);}Yd exactBudget(Zk Y0 N>18||H7<=B)Zd;V7 Jt=1<<N;Zg<ll>ctx(Jt,L0),Z2(Jt,B+1);Zg<Zu char>Qt(Jt);Z8>K2(N,0);Wv)Za p:Vy[v])K2[v]|=1<<p;Z2[0]W1 Vp=0;Vp<Jt;++Vp Y0 Vp)ctx[Vp]=ctx[Vp&(Vp-1)]+O[Xp(Vp)]Zp Z2[Vp]>B Xr Wq=__builtin_popcount(Vp)Yz Va=(Jt-1)^Vp;Va;Va&=Va-1 Z9 v=Xp(Va)Zp(K2[v]&~Vp)||Wq<Ub||Wq>Vv)Zf ll Y7=Z2[Vp]+ctx[Vp]*V9+Ji*POUT[v]Xb dest=Vp|(1<<v)Zp Y7<Z2[Lp){Z2[Lp=Y7;Qt[Lp=v;}}X7 Z2.Hb<=B){Z8>p(N)Xb Vp=Jt-1;Yw=Hv;k>=0;--k){Hg=Qt[Vp];Vp^=1<<Hg;}s.Wa p);Yh}}Jg smallSearch(Zk,Lo){Z8>We(N),K2(N);Wv)Za Jl)K2[v]|=1<<u;Zu visits=0;Yn stopped=Zq Z3 dfs=[&](Z3&&self,Bq,Zc Vp,ll ctx,ll Y7,Zb g,Zb e)->Ys{if((++visits&4095)Tz&&Zv>=Zz)stopped=Kh if(stopped||Y7>B)Zd;if(k==N Qj f=logq(g)-Zb(Y7)/B-0.002*e;if(f>U2){s.Wa We);Yh}Zd;}Wv)if(!(Vp&(1<<v))&&Vv<k)Zd;Wv Y0(Vp&(1<<v))||(K2[v]&~Vp)||Ub>k Xr Xy=k?We[k-1]:-1;We[k]=v;self(self,k+1,Vp|(1<<v),ctx+Ji,Y7+V9*ctx+POUT[v]*Ji,g+sv(Xy,v),e+rv(Xy,v));}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;}Yd exactWindowDP(Zk,Lo Y0 Zv>=Zz)Zd;Zg<Z8>>C(N+1);Zg<ll>forcedO(N+1,L0)Xb maxC=0;Yk<=Hi){Wv Y0 Vv<k)forcedO[k]+=Ji;Vl Ub<k&&Vv>=k)C[k].Kp;}maxC=Xn maxC,Wo C[k]Yl)Zp maxC>20)Zd;}Zg<Z8>>bitOf(N+1,Z8>(N,-1));Yk<=Hi)Za Hm<Wo C[k]Yl;++b)Hk[C[k][b]]=b;Z3 solveLinear=[&](Zb Wh,Zb Z0)->Z8>{Yr St{Zj Vp;X2 Xy;Zb Kf;Zc Qt;};Zg<Zg<pair<X2,X2>>>K1(N+1);Zg<Zg<St>>lay(2);lay[0].Zl{0u,-1,T7,-1});V0 HSIZE=1<<20,MAX_ST=24000;Zg<Zt>hkey(HSIZE,Ha);Z8>hval(HSIZE,-1),Ti;Ti.reserve(16384);Yk<Hi Y0(k&7)Tz&&Zv>=Zz)Zd{}Xb Bp=0,Jw=-1;Z8>elig;Wv)if(Ub<=k&&Vv>=k){elig.Kp Zp Vv==k Y0 Hk[v]>=0)Bp|=1<<Hk[v];Y4 Jw=v;}}Zc szK=Wo C[k]Yl,nextBit[22]Yz Hm<szK;++b)nextBit[b]=bitOf[Wz[C[k][b]];Yr EI{Zc v,ob,nb;Zj preq;};Zg<EI>einf;Tk:elig){Yn blk=Zq Zj preq W1 Jl Y0 Q0<k Xr bu=Hk[u]Zp bu>=0)preq|=1u<<bu;Y4{blk=Kh Xd}X7!blk)einf.Zl{v,Hk[v],bitOf[Wz[v],preq});}Z3&curL=lay[k&1];Z3&Jx=lay[!(k&1)];Jx.clear()Yz Wq:Ti){hkey[Wq]=Ha;hval[Wq]=-1;}Ti.clear()Yz si=0;si<Wo curL Yl;++si){Zh St&st=curL[si];Zj missM=Ko Bp&~st.Vp;Zc nMiss=__builtin_popcount(missM)+(Jw>=0?1:0)Zp nMiss>1)Zf ll ctx=forcedO[k];Zj mm=st.Vp,proj=0;Y3 mm Z9 b=Xp(mm);mm&=mm-1;ctx+=O[C[k][b]]Xb nb=nextBit[b]Zp nb>=0)proj|=1u<<nb;}for(Zh Z3&ei:einf Z9 v=ei.v;if(ei.ob>=0&&((st.Vp>>ei.ob)&1u)Tq nMiss==1 Y0 Jw>=0 Y0 v!=Jw)Zf}Vl ei.ob<0||!((missM>>ei.ob)&1u))Zf X7(ei.preq&~st.Vp)!=0)Zf Zj nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Vi lk=st.Xy>=0?(Wh*sv(st.Xy,v)Uq(st.Xy,v)):T7;Zb nv=st.Kf+lk-Z0*Zb(ctx*V9+Ji*POUT[v])*Xu;Zt Wf=((Zt)nm<<10)|(Zt)(v+1)Xb h=Jh Wf*0x9e3779b97f4a7c15ULL)>>(64-20));Y3 hkey[h]!=Ha&&hkey[h]!=Wf)h=(h+1)&(HSIZE-1)Zp hkey[h]==Ha){hkey[h]=Wf;hval[h]=Wo Jx Yl;Ti.Zl h);Jx.Zl{nm,(X2)v,nv,si})Lr{Zc ix=hval[h]Zp nv>Jx[ix].Kf){Jx[ix].Kf=nv;Jx[ix].Qt=si;}}}X7 Jx.Xo)Zd{}Zp Jx Yl>MAX_ST){J5(Jx.Yj,Jx.Yj+MAX_ST,Jx.Ql,[](Zh St&a,Zh St&b){Zd a.Kf>b.Kf
;});Jx.Uz(MAX_ST);}K1[Wz.reserve(Jx Yl)Zi Z3&v:Jx)K1[Wz.emplace_back(v.Xy,v.Qt);}Z3&fin=lay[N&1]Zp fin.Xo)Zd{}Xb bi W1 i=1;i<Wo fin Yl;++i)if(fin[i].Kf>fin[bi].Kf)bi=i;Z8>ord(N)Xb ci=bi;Yw=N;k>=1;--k){ord[k-1]=K1[k][ci].Wt;ci=K1[k][ci].Xs;}Zd ord;}Vi Z0=Ue;Za it=0;it<5&&Zv<Zz;++it Qj Wh=Qo+(Uw?s.G:Kz.G));Z3 p=solveLinear(Wh,Z0)Zp p.Xo)Xd ll c=Ur Vi prevBest=U2;Qk(s,p)Zp c>B)Z0=Y6 1e6,Z0*2.5+0.5);Vl Z0>Ue)Z0=Xn Ue,0.5*(Ue+Z0));Vl it>=1&&fabs(U2-prevBest)<Wd)Xd}}Zc main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Vk TL=atof(envs("ROUTE_TL","4.75"));RNG X9(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);readAll();N=Wo Xq;L0=Xq;B=Xq;Qv.Uz(N);O.Uz(N);T5.Uz(N);POUT.Uz(N);T6=0;Vm){Qv[i]=readReal();O[i]=Xq;T5[i]=Xq;POUT[i]=Xq;T6+=Qv[i];anchorCost+=T5[i]*L0+O[i]*POUT[i];}SR.assign(Zx)N*N,0)Kd<Zx)N*N;i++)SR[i]=Y6 Bs,100000u)Kd<Zx)N*N;i++)SR[i]|=Y6 Bs,1000u)<<17;Zc M=Wo Xq;Wl.Ww,{});Vy.Ww,{})Yz e=0;e<M;e++Qu=Wo Xq-1,v=Wo Xq-1;Wl[u].Kp;Vy[v].Zl u);}lo.Uz(N);hi.Uz(N);Vm){lo[i]=Wo Xq-1;hi[i]=Wo Xq-1;}U=T6+100.0*(Hv);Xu=Ue/(Zb)B;propagateWindows();Vm)data0[i]={Zc(O Hy,H3}Vi maxRowS W1 Ua<N;a++Qj m W1 Hm<N;b++)m=Xn m,sv(W0);maxRowS+=m;}L4=Xn Ue,T6+0.7*maxRowS);toll=.15;slotPrices();Kx(Ue/L4);Uu;Zg<pair<string,Z8>>>Q5;Z8>edf=Kn[](Zc,W2 Vr(v);}Lm edf.Xo||!X0(edf)){Vx none(N,0);edf.clear();edfFrom(none,0,&edf);}Q5.Zl{"edf",edf}Lm N>1)Q5.Zl{"sidney",Q4(sidneyOrder(Y6 TL*0.14,Zv+0.55)))}Lm N>1)Q5.Zl{"nn",Kn[](Zc Xy,W2 Xy<0?1e-9*Vr(v):wEdge(Xy,v);})})Vi Qr=0;if(N>1&&N<=600)Q5.Zl{"cc",Q4(cycleCoverPath(Qr))}Lm N>10)jointSeeds(Q5,X9,TL*0.13);Zo Jj;Yn have=Zq Zb bestSeedF=-Ya;ll U9=numeric_limits<ll>::Xn)Zi Z3&[name,p]:Q5 Y0!X0(p))Zf ll c=Ur Vi f=scoreF(p);Yn better=!have||(c<=B&&(U9>B||f>bestSeedF))||(c>B&&U9>B&&c<U9)Zp better){Jj.Wa p);have=Kh bestSeedF=f;U9=c;}X7!have Y0!X0(edf))Zd 1;Jj.Wa edf);}Yo(Jj);Yn exact=N<=10&&smallSearch(Jj,TL*0.8)Zp N>=2&&!exact){exactBudget(Jj);exactWindowDP(Jj,Y6 TL*0.25,Zv+0.45)Lm Jj.Y7>B){K9(Jj,X9,7,1,1e10,TL*0.2)Yz Jo=0;Jo<8&&Jj.Y7>B&&Zv<TL*0.18;++Jo)mergeChains(Jj,X9,0,N,1e6)Yz restart=0;Jj.Y7>B&&Zv<TL*0.96;++restart){Zo Tj=Jj;if(restart%3==1){Zh Z3&p=Q5[Zs(Q5 Yl)].Xs;if(X0(p))Tj.Wa p);}budgetPhase(Tj,X9,Y6 TL*0.96,Zv+TL*0.065)Lm Tj.Y7<Jj.Y7)Jj=Lq(Tj)Zp Jj.Y7>B)K9(Jj,X9,7,1+Zs(5),1e10,TL*0.96);}}Yo(Jj);{Zc mobility=0;Uy)mobility+=hi[i]-lo[i]Vi cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;anneal(Jj,X9,TL*(N<50?.962:cutoff),.7);Jj=Uw?Jj:Kz;if(N>=50&&!Uw Qj tm=Zv Zp He)net.solve(Jj,Y6 TL*.945,tm+TL*0.05));buildNetEdges()Vi preBF=U2;Ze Band w;w.apply(Jj,X9,TL*.98)Zp He&&U2>preBF+Wd&&Zv<TL*.990){Jj=Kz;net.solve(Jj,Y6 TL*.992,Zv+TL*0.015),Xn 0,He-960));}}}Zo s=Uw?Jj:Kz;polish(s,TL*0.994)Zp!Uw&&Zv<TL){s=Kz;polish(s,TL);}}Qw&Tx=Uw?Jj.p:Kz.p;string buf Qf){buf+=to_string(Tx[T8?Hv-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;}
