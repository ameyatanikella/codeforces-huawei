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
#define Zo unsigned
#define Zp ;if(
#define Zq State
#define Zr false;
#define Zs shortlist
#define Zt rng.range
#define Zu uint64_t
#define Zv elapsed()
#define Zw pressure
#define Zx (size_t
#define Zy s.p
#define Zz size_t
#define Z0 best
#define Z1 range
#define Z2 deadline
#define Z3 price
#define Z4 auto
#define Z5 s.invQG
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
#define Yg [505]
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
#define Yz Zn::distance
#define Y0 ){if(
#define Y1 ;Zb
#define Y2 min(
#define Y3 precedenceBlock(s
#define Y4 else
#define Y5 recent
#define Y6 while(
#define Y7 (Zc a,Zc b
#define Y8 prefix
#define Y9 sizeof(Zc)
#define Xa cost
#define Xb weight
#define Xc ;Zc
#define Xd IN[IP]>='0'&&IN[IP]<='9')
#define Xe right
#define Xf break;
#define Xg Zb j=0;j
#define Xh Yb a=m.a,b=m.b,c
#define Xi max(
#define Xj value
#define Xk side
#define Xl impossible
#define Xm 524287)
#define Xn INV_B
#define Xo __builtin_ctzll
#define Xp diff
#define Xq fraction
#define Xr mainPass
#define Xs empty()
#define Xt readInt()
#define Xu )Zf Zc
#define Xv second
#define Xw m.type
#define Xx Zy[k]
#define Xy start
#define Xz front
#define X0 last
#define X1 left
#define X2 validOrder
#define X3 int16_t
#define X4 preferred
#define X5 forbidden
#define X6 RNG&rng
#define X7 total
#define X8 }if(
#define X9 rng.Yt()
#define Va rng
#define Vb frac
#define Vc iters
#define Vd 131071)
#define Ve scale
#define Vf Ze Za
#define Vg Ze Zc
#define Vh Zh Za
#define Vi Y4 if(
#define Vj ;Za
#define Vk delta
#define Vl netEdgeTotal
#define Vm [&](Zc
#define Vn &65535
#define Vo applyMove(s,m)
#define Vp mask
#define Vq >>17)
#define Vr hi[v]
#define Vs smithRatio
#define Vt before
#define Vu m.a
#define Vv Ya<N;i++
#define Vw accepted
#define Vx m.c
#define Vy Yi[v]
#define Vz clamp(
#define V0 Zg<char>
#define V1 Move
#define V2 coalFwd
#define V3 constexpr Zc
#define V4 lo[v]
#define V5 deltaBlock(s,m)
#define V6 x=Zy[a],y=Zy
#define V7 Z9 v++)if
#define V8 Y1 a=0;a<N;
#define V9 pred
#define Ua Zb k
#define Ub Zh Zc
#define Uc PIN[v]
#define Ud a=0;a
#define Ue deltaF(s,m
#define Uf key
#define Ug (IN[IP++]-'0')
#define Uh )Zf Za
#define Ui s.at
#define Uj dGi;s.Ei+=m.dEi;s.syncGE(
#define Uk 1.0
#define Ul coalBwd
#define Um units
#define Un chain
#define Uo Za Z3,Za Zw
#define Up Yn[b]-Yn[a]
#define Uq .001+38*Y2.01,Z5)
#define Ur invT
#define Us __builtin_ctz
#define Ut Zy[i
#define Uu prepareIncoming()
#define Uv -0.002*rv
#define Uw Yx[b]-Yx[a]
#define Ux fullCost(p)
#define Uy makeCandidates()
#define Uz r.Z1
#define U0 IN[IP]==
#define U1 BEST.p.Xs
#define U2 v:succ[u]
#define U3 Ya<N;++i
#define U4 resize
#define U5 BEST_F
#define U6 freeAll
#define U7 multiplier
#define U8 reject
#define U9 memory0
#define Wa tokens
#define Wb offset
#define Wc fill_n
#define Wd bestSeedCost
#define We u][v]
#define Wf 1e-12
#define Wg order
#define Wh carry
#define Wi slope
#define Wj feasibleSamples
#define Wk Z6 Yr
#define Wl (Zc)
#define Wm Ua=a;k<b;k++
#define Wn ;}Zc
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
#define Wy win.X7
#define Wz k+1]
#define W0 a,b)
#define W1 Zc v){Zd
#define W2 i][j]
#define W3 Xa+=m.dC;s.Gi+=m.Uj)
#define W4 rebuild
#define W5 prevDepth
#define W6 costPrice
#define W7 incumbent
#define W8 candidate
#define W9 1ULL<<
#define Qa .jobs
#define Qb ){Za
#define Qc m.b
#define Qd Va.uni()
#define Qe ;Yk<N;k++
#define Qf rank
#define Qg swap
#define Qh gap
#define Qi hi[u]
#define Qj considerRoute
#define Qk end()
#define Ql m.dGi
#define Qm m.dEi
#define Qn Y5.Yv
#define Qo =0;Zb
#define Qp Uk/Xi Uk,Qsum
#define Qq memcpy
#define Qr pos
#define Qs row
#define Qt coverBound
#define Qu parent
#define Qw Zh Z7>
#define Qx ;memmove(p
#define Qy v=Y5.Yt[u]
#define Qz Zb u:V9[v]
#define Q0 cutoff=Xi 0.,ans.Uf-noise)-center
#define Q1 bits
#define Q2 repairToward
#define Q3 seeds
#define Q4 alpha
#define Q5 prior
#define Q6 feasibleMove
#define Q7 altered
#define Q8 distance
#define Q9 from
#define Ja .000002
#define Jb prev
#define Jc shift
#define Jd dueOrder
#define Je layer
#define Jf selected
#define Jg Ze Yr
#define Jh Yb u
#define Ji Zc((
#define Jj O[v]
#define Jk )Zh{Zd
#define Jl cur
#define Jm >>19)
#define Jn s,m)
#define Jo alternatives(s);Uy;initQ(Zs);Uu
#define Jp pass
#define Jq .001
#define Jr edgeScale
#define Js span
#define Jt nextMerge
#define Ju available
#define Jv mustFresh
#define Jw nxtL
#define Jx ++Yb
#define Jy m.dC
#define Jz Vx+1
#define J0 Y7){Zd
#define J1 Zy.data()
#define J2 s,Va,m
#define J3 refreshValues(s);refreshBad(s)
#define J4 v=0;Y6 Xd v=v*10
#define J5 x=Zy[p1],y=Zy[p2
#define J6 PREFN
#define J7 nth_element
#define J8 short
#define J9 netEdgeFreq
#define Ka netStrength
#define Kb job
#define Kc Ze Z7
#define Kd Zh Yh
#define Ke lo[u]
#define Kf u,v)
#define Kg r.Yt()
#define Kh Zj Zz i=0;i
#define Ki ;Zh Zi M=0x1FFFFu;Ql=Ji n1&M)
#define Kj 56&15)<activeP&&na)u=active[(
#define Kk val
#define Kl Mask
#define Km true;
#define Kn Yi[u]
#define Ko y==x||y==x+1)Yc
#define Kp changed
#define Kq ranking
#define Kr choices
#define Ks scheduleBy(
#define Kt (Zi)
#define Ku Zm v)
#define Kv .002*rv
#define Kw Zk,Zn&w
#define Kx succ
#define Ky flow
#define Kz remCount
#define K0 lambda
#define K1 precedenceSwap
#define K2 edgePrices
#define K3 BEST
#define K4 credit
#define K5 gain
#define K6 trace
#define K7 high
#define K8 unit
#define K9 generation
#define Ha minbin
#define Hb improved
#define Hc costWeight
#define Hd frontierSearch
#define He ~0ULL
#define Hf back()
#define Hg template<class
#define Hh i+1
#define Hi net.n
#define Hj Xr&&Zs
#define Hk p[k]
#define Hl N;++k
#define Hm crossed[u]
#define Hn bitOf[k]
#define Ho pair<Zc,Zc
#define Hp b=0;b
#define Hq temp+(b-a)
#define Hr Yb p1=Vu,p2=Vx
#define Hs V1 m Zp!propose(J2)Uh d=Ue
#define Ht Za)Gi*0.001;E=(Za)Ei*0.001
#define Hu ;Qm=Ji n1 Vq+(n2 Vq+(n3 Vq
#define Hv Qm+=Ji t Vq+(z Vq)-Ji l Vq
#define Hw Wh>=0?Wh:coins[X9&4095]/Ur
#define Hx win
#define Hy )Zp
#define Hz >>16
#define H0 N-1
#define H1 syncGE()
#define H2 [i])
#define H3 Zc(PIN H2,X3(lo H2,X3(hi H2
#define H4 (branch?Xv:Z0)
#define H5 seen
#define H6 soft
#define H7 ){Z4
#define H8 s.Xa
#define H9 ]Zp v<0)Yc
#define La Yw,RNG&r,V1&m
#define Lb ;Zi e=Zl[x][y]
#define Lc Kd Xh=Vx,lenA=b-a,lenB=c
#define Ld j Jx w=Xi 0,Xi LOK[j]-sh
#define Le ANC_W
#define Lf indeg
#define Lg place
#define Lh fresh
#define Li merit
#define Lj extension
#define Lk chainStep
#define Ll ==0
#define Lm Z6 Za
#define Ln Za Z2
#define Lo Yc Zc
#define Lp dest]
#define Lq )if(
#define Lr std::move
#define Ls ;}Y4
#define Lt refresh(s
#define Lu Zy.Ym
#define Lv Z3,Zw
#define Lw tableQ[u]
#define Lx Vm i,Zc j
#define Ly -Ji o1 Vq+(o2 Vq+(o3 Vq
#define Lz Qc-Vu,y=Jz-Qc,t Yg Zp x
#define L1 Zp t>Z2)Xf Za Vb=(t-Xy)
#define L2 fullGEi(Zy,s.Gi,s.Ei);s
#define L3 ANC_BS
#define L4 DESC_BS
#define L5 placed
#define L6 listSchedule
#define L7 QG_EST
#define L8 feasibleSwap
#define L9 bid
#define Ta gammaX
#define Tb old
#define Tc update
#define Td reverse
#define Te origin
#define Tf scal
#define Tg retried
#define Th stop
#define Ti target
#define Tj closeWindows
#define Tk reflect
#define Tl stride
#define Tm touched
#define Tn attempt
#define To logq(G
#define Tp 0;Za
#define Tq tax[We
#define Tr minv[j]
#define Ts )Zf if(
#define Tt invQ[v]
#define Tu a<0||b
#define Tv Vu=a;Qc
#define Tw Un[1]Qa
#define Tx V7(rem[v]
#define Ty w[Zx)a*n+nxt
#define Tz ;mx=Xi mx,w);sum+=w*Xb
#define T1 rev
#define T2 -Yn
#define T3 BADA[Uz(Wq)]
#define T4 p+x,Y9*y)
#define T5 s.W4(Vu,Vx);
#define T6 SR[Zx)a*N+b]
#define T7 Ql+=Ji t&Vd+(z&Vd)-Ji
#define T8 PIN
#define T9 Qsum
#define Ba 0.0
#define Bb mirrored
#define Bc canBeAdj
#define Bd priority
#define Be incoming
#define Bf smithWithin
#define Bg base
#define Bh copy
#define Bi trust
#define Bj cheapest
#define Bk crossVal
#define Bl shock
#define Bm timeoutR
#define Bn bound
#define Bo size
#define Bp ratio
#define Bq __builtin_popcountll
#define Br need
#define Bs begin
#define Bt earliest
#define Bu mustBitMask
#define Bv Zb v
#define Bw Zc k
#define Bx -Yx
#define By Yg Yg
#define Bz readMilli()
#define B1 Zg<Za
#define B2 0;Zc
#define B3 indexRows()
#define B4 Yw,X6
#define B5 BESTV[a]
#define B6 sv(W0*Z5
#define B7 Zl[a][b]
#define B8 (e&Xm*Jq*Z5
#define B9 Xh=m.j,d=Jz
#define Ca w=0;w<W;w++
#define Cb data0[i]={Zc(O H2,H3
#define Cc i=H0;i>=0;i--Jh=topo
#define Cd Kh<q Yl;i++)for(Z4&e
#define Ce t,Y9*x)Ls{Qq(t,T4 Qx
#define Cf ctx
#define Cg add
#define Ch res
#define Ci ans
#define Cj }Yd
#define Ck (Za
#define Cl skipWs()
#define Cm V9[v]
#define Cn &&Qn>=4
#define Co (Vc&8191)Ll
#define Cp Zg<pair<string,Z7>>
#define Cq net.solve(Jl,Y2 TL*
#define Cr ++Jp){U3 Qb Z0=-1e6
#define Cs e.cap>Wf&&lvl[e.to]
#define Ct Ji o1&M)+(o2&M)+(o3
#define Cu Yc Xw=2;Tv=b;Vx=d-1
#define Cv ;T7 l&Vd+(h&Vd);Hv+
#define Cw Ld,HIK[j]+sh))Tz[j]
#define Cx anchorCost
#define Cy loss
#define Cz PREF
#define C0 pool
#define C1 seed
#define C2 bias
#define C3 estimateT0
#define C4 backup
#define C5 center
#define C6 counts
#define C7 __builtin_popcount
#define C8 Yb v
#define C9 Xi 0
#define Pa propagateWindows()
#define Pb 0;if
#define Pc };Yp
#define Pd 1;if
#define Pe w.Y8
#define Pf Zv>=Z2
#define Pg =Wl Xt
#define Ph X0,v)
#define Pi Q3.Zm{
#define Pj k-1]
#define Pk t-1]
#define Pl Ut-1]
#define Pm w.Vk(s
#define Pn (k<64?a:b)
#define Po ready.push({Vr,v})
#define Pp *Xn,-0.5*Ve,2.0*Ve
#define Pq Y1 Xk=0;Xk<2;Xk Jx
#define Pr J0(Tu<0)?Ba:Ck)(T6
#define Ps Y0!(k&3)&&Zv>Th)Xf
#define Pt p=J1+Vu,x=Lz<y){Qq
#define Pu [i]-Ch[j]:Xb[W2-L9
#define Pv ;Zi l=sr(x,v),h=sr
#define Pw ,z=sr(y,v)Cv(h Vq)
#define Px Kh<Zx)N*N;i++)SR[i
Yp RNG{Zu s;explicit RNG(Zu x):s(x?x:88172645463325252ULL){}Zu Yt(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Za uni(){Zd(Yt()>>11)*(Uk/9007199254740992.0)Wn Z1(Zc n){Zd Wl(((Yt()Wv*(Zu)Kt n)Wv;}};Ze Zh char*envs(Zh char*k,Zh char*d){Zh char*v=getenv(k);Zd v?v:d;}Ze V0 IN;Ze Zz IP=0;Yd readAll(){IN.U4(1<<22);Zz Wo=0 Zj;;Y0 Wo==IN Yl)IN.U4(IN Yl*2);Zz r=fread(IN.data()+Wo,1,IN Yl-Wo,stdin)Zp r==0)Xf Wo+=r;}IN.U4(Wo);IN.Zm 0);Cj Cl{Y6 IN[IP]&&(U0' '||U0'\n'||U0'\r'||U0'\t'||U0'\v'||U0'\f'))IP++;}Ze ll Xt{Cl;ll J4+Ug;Zd v;}Ze Zi Bz{Cl;Zi J4+Kt Ug;v*=1000;if(U0'.'){IP++;Zi Ve=100;Y6 Xd{v+=Ve*Kt Ug;Ve/=10;}}Zd v;}Vf readReal(){Cl Vj J4+Ug Zp U0'.'){IP++Vj f=0.1;Y6 Xd{v+=Ug*f;f*=0.1;}}Zd v;}Vg N;Ze ll L0,B;Ze B1>Qv;Ze Zg<ll>O,T8,POUT;Ze Zg<Zi>SR;Ze Zg<Z7>>Kx,V9;Kc>lo,hi;Vf T9,U;Z6 Zi sr J0(Tu<0)?0u:T6;}Lm sv Pr&0x1FFFFu)*0.001;}Lm rv Pr Vq*0.001;}Lm logq(Za G){Zd U==0?Ba:log(Xi T9+G,Wf));}Vf Xn=Uk;Lm dlogqFast(Za G,Za invQG,Za dG Y0 U==0)Zd Ba;if(invQG>Uk||T9+G+dG<Uk)Zd To+dG)-To)Vj x=dG*invQG;if(x>=0.05||x<=-0.05)Zd To+dG)-To);Zd x*(Uk-x*(0.5-x*(Uk/3.0-x*0.25)));}Lm fastAccept(Za z Qb zc=z>-20.0?z:-20.0;zc=zc<Ba?zc:Ba;int32_t Q1=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Qq(&r,&Q1,sizeof r)Vj v=z>-20.0?Ck)r:Ba;Zd z>=Ba?Uk:v;}Jg Bb;Ze ll Cx;Ze ll fullCost(Qw&p){ll Cf=0,c=Cx;Zb a:p){c+=T8[a]*Cf;Cf+=O[a];}Zd c;Cj fullGEi(Qw&p,ll&Gi,ll&Ei){Gi=Ei=0;Yk+1<N;k++){Zi v=SR[Zx)Hk*N+p[Wz];Gi+=v&0x1FFFFu;Ei+=v>>17;}Cj fullGE(Qw&p,Za&G,Za&E){ll Gi,Ei;fullGEi(p,Gi,Ei);G=(Ht;}Vf scoreF(Qw&p Qb G,E;fullGE(p,G,E);Zd To)-Ck)Ux/Ck)B-0.002*E;}Jg X2(Qw&p Y0(Zc)p Yl!=N)Yc Z7>Qr(N,-1)Qe Y0 Hk<0||Hk>=N||Qr[Hk]!=-1)Yc Qr[Hk]=k;}Ye{if(Qr[u]<Ke||Qr[u]>Qi)Yc Zb U2)if(Qr[u]>=Qr[v])Yc}Ys}Yp Data{Zc o,p;X3 e,l;};Ze Data data0 Yg;Kc>topo;Vg Le=0;Ze Zg<Zu>L3,L4;Wk isAnc J0(L3[Zx)a*Le+(b>>6)]>>(b&63))&1ULL;}Wk hasInter Y7){Zh Zu*da=&L4[Zx)a*Le],*ab=&L3[Zx)b*Le]Y1 w=0;w<Le;++w)if(da[w]&ab[w])Ys Yc}Wk Bc J0 a!=b&&!isAnc(W0&&Xi lo[a]+1,lo[b])<=Y2 hi[a]+1,hi[b])&&!hasInter(W0;Cj Pa{Z7>Lf(N,0);Ye Zb U2)Lf[v]++;topo.clear();Z7>st;Ye if(!Lf[u])st.Zm u);Y6!st.Xs Jh=st.Hf;st.pop_back();topo.Zm u)Y1 U2 Lq--Lf[v]Ll)st.Ku Wn W=(N+63)/64;Le=W;Zg<Zu>desc(Zx)N*W,0),anc(Zx)N*W,0)Y1 Cc[i]Y1 U2){desc[Zx)u*W+v/64]|=W9(v%64)Y1 Ca)desc[Zx)u*W+w]|=desc[Zx)v*W+w];}}Vv C8=topo[i]Y1 u:Cm){anc[Zx)v*W+u/64]|=W9(u%64)Y1 Ca)anc[Zx)v*W+w]|=anc[Zx)u*W+w];}}L3=anc;L4=desc;Z4 members=[&](Zh Zg<Zu>&bs,Zc u){Z7>out;Zb Ca){Zu x=bs[Zx)u*W+w];Y6 x Yb b=Xo(x);out.Zm w*64+b);x&=x-1;}}Zd out;}Y1 round=0;round<4;round++){Yr Kp=Zr Zb Cc[i];Z7>d=members(desc,u)Zp d.Xs)Zf Z7>hs;Bv:d)hs.Zm Vr);sort(hs.Ym,hs.Qk)Xc Z0=Qi Zj Zz k=0;k<hs Yl;k++)Z0=Y2 Z0,hs[k]-Wl(k+1)Hy Z0<Qi){Qi=Z0;Kp=Km}}Vv C8=topo[i];Z7>a=members(anc,v)Zp a.Xs)Zf Z7>ls;Zb u:a)ls.Zm Ke);sort(ls.rbegin(),ls.rend())Xc Z0=V4 Zj Zz k=0;k<ls Yl;k++)Z0=Xi Z0,ls[k]+Wl(k+1)Hy Z0>V4){V4=Z0;Kp=Km}X8!Kp)Xf}}Jg edfFrom(Zh V0&L5,Zc Xy,Z7>*out=nullptr){Z7>Lf(N,0);Ye if(!L5[u])Zb U2)Lf[v]++;Zg<Z7>>bucket(N+1);priority_queue<Ho>,Zg<Ho>>,greater<Ho>>>ready;Z4 release=Vm v,Bw Y0 V4<=k)Po;Y4 bucket[V4].Ku;};Ye if(!L5[u]&&Lf[u]Ll)release(u,Xy)Y1 k=Xy;k<N;k++){Bv:bucket[k])Po;bucket[k].clear(Hy ready.Xs)Yc Z4[h,v]=ready.top();ready.pop(Hy h<k)Yc if(out)out->Ku Y1 w:Kx[v]Lq--Lf[w]Ll)release(w,k+1);}Ys}Hg Priority,class OnPick>Kc>L6(Priority Bd,OnPick onPick){Z7>Be(N),due(N),Wg;V0 L5(N);Ww){Be[v]=Cm Yl;++due[Vr];}Yk<Hl Yb Yv=0,cut=k Zj;cut<N;++cut){Yv+=due[cut]Zp Yv>=cut-k+1)Xf}Zc
Z0=-1,X0=k?Wg.Hf:-1;Za Xj=-Z8;Ww Y0 L5[v]||Be[v]||V4>k||Vr>cut||Vr<k Uh x=Bd(Ph Zp x>Xj){Z0=v;Xj=x;}X8 Z0<0)Zd{};Wg.Zm Z0);L5[Z0]=1;--due[hi[Z0]]Y1 v:Kx[Z0])--Be[v];onPick(Z0);}Zd Wg;}Kc>Ks Zh function<Za(Zc,Zc)>&Bd){Zd L6(Bd,[]Wl{});}Kc>Q2(Qw&desired){Z7>Qf(N)Qe)Qf[desired[k]]=k;Zd Ks Vm,W1-Ck)Qf[v];});}Vf L7=Uk;Lm wEdge J0 sv(W0-0.002*L7*rv(W0;}Vf Vs(W1 Jj==0?1e18:Ck)Uc/Ck)Jj;}Yp Dinic{Yp E{Zc to;Za cap;Zc T1;};Zg<Zg<E>>g;Z7>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Yu Cg Y7,Za c){g[a].Zm{b,c,Wl g[b]Yl});g[b].Zm{a,0,Wl g[a]Yl-1});}Yr bfs(Zc s,Zc t){fill(lvl.Ym,lvl.Qk,-1);lvl[s]=0;Z7>q{s}Cd:g[q[i]]Lq Cs<0){lvl[e.to]=lvl[q[i]]+1;q.Zm e.to);}Zd lvl[t]>=0;}Za dfs(Zc v,Zc t,Za f Y0 v==t)Zd f;Zb&i=it[v];i<Wl g[v]Yl;i++){E&e=g[v][i]Zp Cs==lvl[v]+1 Qb d=dfs(e.to,t,Y2 f,e.cap)Hy d>Wf){e.cap-=d;g[e.to][e.T1].cap+=d;Zd d;}}}Zd 0;}Za Ky(Zc s,Zc t Qb f=0;Y6 bfs(s,t)){fill(it.Ym,it.Qk,0);Y6 Za d=dfs(s,t,1e300))f+=d;}Zd f;}V0 sourceSide(Zc s){V0 H5(g Yl,0);Z7>q{s};H5[s]=1 Cd:g[q[i]]Lq e.cap>Wf&&!H5[e.to]){H5[e.to]=1;q.Zm e.to);}Zd H5;}};Kc>Bf(Zh V0&inSet){Z7>X1(N,0);V7(inSet[v])Qz)if(inSet[u])X1[v]++;priority_queue<pair<Za,Zc>>pq;V7(inSet[v]&&!X1[v])pq.push({Vs(v),-v});Z7>out;Y6!pq.Xs C8=-pq.top().Xv;pq.pop();out.Ku Y1 w:Kx[v]Lq inSet[w]&&--X1[w]Ll)pq.push({Vs(w),-w});}Zd out;}Kc>sidneyOrder(Ln){V0 rem(N,1)Xc Kz=N;Z7>out;Y6 Kz>0&&Zv<Z2){Z7>avail;Tx){Yr ok=Km Qz)if(rem[u]){ok=Zr Xf}if(ok)avail.Ku Wn zero=-1;Bv:avail)if(Jj==0){zero=v;Xf}if(zero>=0){out.Zm zero);rem[zero]=0;Kz--;Zf}Zc bestV=avail[0]Y1 v:avail)if(Vs(v)>Vs(bestV))bestV=v;V0 A(N,0);A[bestV]=1;Za K0=Vs(bestV),Ve=1;Tx)Ve+=Uc+K0*Jj Y1 iter=0;iter<40;iter Jx s=N,t=N+1;Dinic d(N+2)Vj Qr=0;Tx Qb w=Uc-K0*Jj Zp w>0){d.Cg(s,v,w);Qr+=w;}Vi w<0)d.Cg(v,t,-w)Y1 u:Cm Lq rem[u])d.Cg(v,u,1e300);}Za f=d.Ky(s,t)Zp Qr-f<=1e-9*Ve)Xf V0 Xk=d.sourceSide(s),C(N,0)Vj sp=0,so=B2 cnt=0;Tx&&Xk[v]){C[v]=1;sp+=Uc;so+=Jj;cnt++;X8!cnt||so<=0)Xf Za nl=sp/so;if(nl<=K0*(1+Wf))Xf K0=nl;A=C;}Z7>part=Bf(A)Y1 v:part){out.Ku;rem[v]=0;Kz--;}X8 Kz>0)Bv:Bf(rem))out.Ku;Zd out;Cj jointSeeds(Cp>&Q3,X6,Ln){Zg<ll>extra(N*N),initial(N);Yo++u)Ww){ll inversion=Xi 0LL,Jj*T8[u]-O[u]*Uc);extra[u*N+v]=inversion;initial[v]+=inversion;}Vh prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zj Za Z3:prices Y0 Zv>Z2)Xf Z4 Cy=initial;Z4 Xj=Vm X0,W1 wEdge(Ph/L7-Z3*Za(Cy[v])/B+0.04*Qd/N;};Z4 picked=Vm u){Ww)Cy[v]-=extra[u*N+v];};Z4 Wg=L6(Xj,picked)Zp X2(Wg))Pi"joint",Lr(Wg)});}}Kc>assignment(Zh B1>&w,Zc n,Za sign){Vh INF=Z8;B1>u(n+1,0),v(n+1,0),minv(n+1);Z7>p(n+1,0),way(n+1,0);V0 used(n+1)Y1 i=1;i<=n;i++){p[0]=i;Zc j0=0;fill(minv.Ym,minv.Qk,INF);fill(used.Ym,used.Qk,0);do{used[j0]=1;Zc i0=p[j0],j1=Tp Vk=INF;Vh*Qs=&w[Zx)(i0-1)*n]Y1 j=1;j<=n;j++Lq!used[j]Qb Jl=sign*Qs[j-1]-u[i0]-v[j]Zp Jl<Tr){Tr=Jl;way[j]=j0;X8 Tr<Vk){Vk=Tr;j1=j;}}Xg<=n;j++Lq used[j]){u[p[j]]+=Vk;v[j]-=Vk Ls Tr-=Vk;j0=j1;}Y6 p[j0]!=0);do{Zc j1=way[j0];p[j0]=p[j1];j0=j1;}Y6 j0);}Zd p;}Kc>cycleCoverPath(Za&Qt Yb n=N+1;Vh FORBID=-1e7;B1>w(Zx)n*n,FORBID)V8 a++)Zb Hp<N;b++Y0!Bc(W0)Zf w[Zx)a*n+b]=wEdge(W0;}Z9 v++Y0 V4==0)w[Zx)N*n+v]=Pb(Vr==H0)w[Zx)v*n+N]=0;}Z4 p=assignment(w,n,-1);Z7>nxt(n)Y1 j=1;j<=n;j++)nxt[p[j]-1]=j-1;Qt Qo Ud<n;a++)Qt+=Ty[a]];Z7>cyc(n,-1);Z4 label=[&](){fill(cyc.Ym,cyc.Qk,-1)Xc c Qo s=0;s<n;s++Lq cyc[s]<0 Yb x=s;Y6 cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;}Zd c;}Xc ncyc=label();Y6 ncyc>1 Qb Z0=-Z8;Zc ba=-1,bb=-1;Zb Ud<n;a++Qb wa=Ty[a]]Y1 b=a+1;b<n;b++Lq cyc[a]!=cyc[b]Qb g=Ty[b
]]+w[Zx)b*n+nxt[a]]-wa-w[Zx)b*n+nxt[b]]Zp g>Z0){Z0=g;ba=a;bb=b;}}}Qg(nxt[ba],nxt[bb]);ncyc=label();}Z7>path;Zb x=nxt[N];x!=N;x=nxt[x])path.Zm x);Zd path;}Yp Zq{Z7>p,Qr;Zg<ll>PO,PP;ll Xa=0,Gi=0,Ei=Tp G=0,E=0,invQG=Uk;Yu H1{G=(Ht;invQG=(T9+G>=Uk)?(Uk/(T9+G)):2.0;}Yu Wu Qw&perm){p=perm;Qr.Wx,0);PO.Wx+1,0);PP.Wx+1,0);W4(0,H0);Xa=Ux;fullGEi(p,Gi,Ei);H1;}Yu W4(Zc a,Zc c){Ua=a;k<=c;k++){Qr[Hk]=k;PO[Wz=PO[k]+O[Hk];PP[Wz=PP[k]+T8[Hk];}}Za F(Jk To)-Ck)Xa*Xn-0.002*E Wn at(Bw Jk(k<0||k>=N)?-1:Hk;}Pc V1{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z6 Yu deltaBlock(Yw,V1&m Xh=Vx;Zc pa=Ui(a-1),x1=Zy[a],xb=Zy[b-1],y1=Zy[b],yc=Zy[c],nc=Ui(c+1);Zi o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Ki+(n2&M)+(n3&M))-Ct&M))Hu)Ly);ll OA=Up,PA=Uw,OB=Yn[c+1]T2[b],PB=Yx[c+1]Bx[b];Jy=OB*PA-OA*PB;}Wk precedenceBlock(Lc-b+Pd(lenA<=lenB){Wm)Zb y:Kx[Xx]Yb q=Yi[y]Zp q>=b&&q<=c)Yc}}Y4{Ua=b;k<=c;k++)Zb x:V9[Xx]Yb q=Yi[x]Zp q>=a&&q<b)Yc}}Ys}Wk feasibleBlock(Lc-b+1;Wm)if(k+lenB>hi[Xx])Yc Ua=b;k<=c;k++Lq k-lenA<lo[Xx])Yc Zd Y3,m);}Z6 Yu applyBlock(Yh Yb*Pt(t,p,Y9*x)Qx,T4;Qq(p+y,Ce+y,p,Y9*x);Qq(p,t,Y9*y);}T5}Z6 Yu deltaSwap(Yw,V1&m Hr;Zc J5],a=Ui(p1-1),b=Zy[p1+1],c=Zy[p2-1],d=Ui(p2+1);Zi o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Ki+(n2&M)+(n3&M)+(n4&M))-Ct&M)+(o4&M))Hu+(n4 Vq)Ly+(o4 Vq);ll OM=Yn[p2]T2[p1+1],PM=Yx[p2]Bx[p1+1];Jy=(O[y]-O[x])*PM+O[y]*T8[x]+OM*T8[x]-O[x]*T8[y]-OM*T8[y];}Wk K1(Kd Hr,J5]Y1 z:Kx[x]Yb q=Yi[z]Zp q>p1&&q<=p2)Yc}Zb z:V9[y]Yb q=Yi[z]Zp q>=p1&&q<p2)Yc}Ys}Wk L8(Kd Hr,J5]Zp hi[x]<p2||lo[y]>p1)Yc Zd K1(Jn;}Z6 Yu applySwap(Yh){Qg(Zy[Vu],Zy[Vx]);T5}Z6 Zc pickDist(X6 Y0 N<=1)Zd 1;Zu r=X9;Zi hi32=Kt(r Wv,lo32=Kt r;Zc lim=(lo32<3435973837u)?Y2 H0,12):(H0);Zd 1+Wl(((Zu)hi32*Kt lim)Wv;}Ze Zg<Z7>>X4;Kc>Cz,J6;Vf Ch Yg,L9 Yg,Xb By,Q4,bPrice,Ta;Vg Wp;Vf tax By,toll;Ze ll prof By;Vg lowP Yg,highP Yg;Yd slotPrices(){Yf Yb l=0,n=0;ll a Yg;V7(u!=v Y0 isAnc(Kf||Vr<=Ke)++l;Vi!isAnc(v,u)&&V4<Qi)a[n++]=Jj*T8[u]-O[u]*Uc;}sort(a,a+n);ll*p=prof[u];p[l]=0;Yk<n;++k)p[l+Wz=p[l+k]+a[k]Xc x=lowP[u]=Xi l,Ke),y=highP[u]=Y2 l+n,Qi);ll Bg=*min_element(p+x,p+y+1)Y1 k=x;k<=y;k++)Hk-=Bg;}Ye Z9 v Jx l=Xi lowP[u],lowP[v]-1),r=Y2 highP[u],highP[v]-1)Zp l>r){Tq=1e5;Zf}Z4 f=Vm k){Zd prof[u][k]+prof[v][Wz;};Y6 l<r Yb m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Y4 r=m;}Tq=Xn*f(l);}Cj K2(Za t){Q4=.72;bPrice=.55;Ta=.48;Wp=4;Yo++u)Ww)Xb[We=Bc(Kf?sv(Kf*t-Kv(Kf-toll*Tq:-1e9;Zb Jp=0;Jp<Wp;Cr,Xv=Z0;Xg<N;++j Qb q=Jp%2?Xb[j]Pu[j]Zp q>Z0)Xv=Z0,Z0=q;Vi q>Xv)Xv=q;X8 Xv<-10)Xv=Z0<-10?0:Z0;Za&x=Jp%2?L9[i]:Ch[i];x=.55*x+.45*(bPrice*Xv+(1-bPrice)*Z0);}}Cj alternatives(Yw){Zb Jp=0;Jp<2;Cr;Xg<N;++j Y0 Yi[Jp%2?i:j]==1+Yi[Jp%2?j:i]Uh q=Jp%2?Xb[j]Pu[j];Z0=Xi q,Z0);X8 Z0<-10 Uh&x=Jp%2?L9[i]:Ch[i];x=(x+Z0)*.5;}}Cj Uy{X4.Wx,{})V8++a H7&Qs=X4[a]Y1 Hp<N;++b)if(Bc(W0)Qs.Zm b)Xc Yv=Y2 24,Zc(Qs Yl));partial_sort(Qs.Ym,Qs.Ym+Yv,Qs.Qk,Vm x,Zc y){Zd Xb[a][x]-Q4*L9[x]>Xb[a][y]-Q4*L9[y];});Qs.U4(Yv);}Cz.assign(Zx)N*24,0);J6.Wx,0)V8++a){J6[a]=Wl X4[a]Yl;Bh(X4[a].Ym,X4[a].Qk,Cz.Ym+Zx)a*24);}}Yp LinkHistory{Zc Yt Yg[16];Zo char C0 Yg[16][16],options Yg[16];Yu B3{Vv)Xg<Yv;j Jx n=0;Yk<Yv;k++Lq Yt[i][k]>=0&&Yt[i][k]!=Yt[W2)C0[W2[n++]=k;options[W2=n;}}Zc alternative(Zc i,Zc j,Zo C1 Yb n=options[W2;Zd n?C0[W2[(C1*n)>>8]:j Wn Yv=0,slot=0;Yu save(Yw){U3)Yt[Ut]][slot]=Ui(Hh);slot=(slot+1)&15;Yv=Y2 Yv+1,16);B3;}};Ze LinkHistory Y5;Vg V2 Yg,Ul Yg;Vg Bi Yg,active Yg,na;Vg rare,activeP
;Vf conf,Q5;Yd updateCoalitions(B4 Y0 N<4)Zd;Vf ev Yg,tmp Yg;Ya+1<N;++i Yb a=Ut],b=Ut+1];ev[i]=B6 Uv(W0 Xc freq=0;Xg<Qn;j++)freq+=Y5.Yt[a][j]==b;Bi[a]=freq;ev[i]+=conf*(Jq+40*Z5)*freq/16.;tmp[i]=ev[i];}na=0;Bi[Zy.Hf]=0;Xg<N;j++Lq Bi[j]<rare)active[na++]=j;Zc qidx=((H0)*58)/100;J7(tmp,tmp+qidx,tmp+(H0))Vj thr=tmp[qidx]Xc Xy=0;U3 Y0 Hh==N||ev[i]<thr||i-Xy+1>=16||!Zt(16)){Ua=Xy;k<=i;++k){V2[Xx]=i-k+1;Ul[Xx]=k-Xy+1;}Xy=Hh;}}}Vg BADA Yg,Wq=0;Vf BESTV Yg;Yd refreshBad(Yw){Ze pair<Za,Zc>Uf Yg;Zc n=0;Yk+1<Hl Yb a=Xx,b=Zy[Wz Vj v=B6 Uv(W0;Uf[n++]={v-Xi v,B5)-Ta*L9[b],a};}Wq=Xi 1,Y2 n,N/10));J7(Uf,Uf+Wq-1,Uf+n);Ya<Wq;++i)BADA[i]=Uf[i].Xv;}Jg propose(B4,V1&m,Zo Zs=0){Zu r0=X9;Zi b0=Kt(r0 Wv,b1=Kt r0;if(N>=5&&b0<(Zs?3650722201u:2018634629u)Yb x=Wl(((Zu)b1*Kt N)Wv,y;{Ub xb=Yi[BADA[((b1 Hz)*Kt Wq)Hz]],msk=-Wl((Wq!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}Ub px=Zy[x];Zh Zi cs=Y2 Zs?Zs:24u,Kt J6[px]);Zu r1=X9 Xc prefDir=Pb(Zs Cn&&(r1 Wv<1073741824u C8=Y5.Yt[px][Zt(Qn)H9 y=Vy;}Vi!cs||Kt(r1 Wv<687194767u)y=Wl(((Zu)Kt r1*Kt N)Wv;Y4{Zi k1=1u+Kt(((Zu)Kt r1*cs)Wv Xc entry=Cz[Zx)px*24+Zt(Wl k1)];y=Yi[entry&0xFFFF];prefDir=(entry Hz)&3;X8 Ko Zu r2=X9 Xc glim=(Zs||Kt(r2 Wv<2576980378u)?Y2 6,N):N;Zc Qh=1+Wl(((Zu)Kt r2*Kt glim)Wv;Zh Yr lt=x<y;Yr sd=(r2&1ULL)!=Pb(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zp Zs&&((r2>>42)&7ULL)<3ULL Yb clen=sd?V2[Zy[y]]:Ul[px];Qh=clen Wn a1=sd?x+1:C9,x-Qh+1),b1p=sd?y:x+1,c1=sd?Y2 H0,y+Qh-1):y-1;Zc b2=sd?Y2 x,y+Qh):Xi y+1,x-Qh+1);Xw=0;Vu=lt?a1:y;Qc=lt?b1p:b2;Vx=lt?c1:x;V5;Ys}if(N>=3&&b1<1073741824u Yb p1=Zt(N),d=1+pickDist(Va),p2=p1+d;if(p2>=N)Yc Xw=1;Vu=p1;Vx=p2;Qc=-1;deltaSwap(Jn;Ys}Zi rl=Kt(X9 Wv Xc Wo=1+(rl>=2362232013u)+(rl>=3435973837u)Zp rl>=3951369912u)Wo=4+Zt(5)Xc d=pickDist(Va),i=Zt(N);Zh Yr fw=(X9&1ULL)!=0;Xw=0;Vu=fw?i:i-d;Qc=fw?i+Wo:i;Vx=fw?i+Wo+d-1:i+Wo-Pd(Vu<0||Qc<=Vu||Vx<Qc||Vx>=N)Yc V5;Ys}Wk four(B4,V1&m,Zc Yy,Zc C2){Zu r=X9 Xc x=Zt(N),y Zp(r&7)<2&&Wq)x=Yi[BADA[Zt(Wq)]]Xc u=Zy[x]Zp(r&24)&&J6[u])y=Yi[Cz[24*u+Zt(1+Zt(Y2 12,J6[u])))]Vn];Vi(r&32)Cn Yb Qy[Zt(Qn)H9 y=Vy Ls y=Zt(N)Zp Ko Zc a=Y2 x+1,y),c=Xi x+1,y)Xc p=1+Zt(Yy),q=1+Zt(Yy)Zp(r&192)Ll)p=V2[Zy[y]],q=Ul[u]Zp((r>>12)&15)<(Zo)C2)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q Ls b=a+p,d=c+q;if(Tu>=c||d>N)Cu;m.j=c;Z4 cross=Lx Yb x=Ui(i-1),y=Ui(j-1),v=Ui(i),w=Ui(j)Pv(y,w),t=sr(x,w)Pw;};cross(a,c);cross(b,d);Jy=(Yn[d]T2[b])*(Yx[c]Bx[a])-(Yx[d]Bx[b])*(Yn[c]T2[a]);Ys}Wk fourPrec(Kd B9;Wm)Bv:Kx[Xx]Lq Vy>=b&&Vy<d)Yc Ua=c;k<d;k++)Bv:V9[Xx]Lq Vy>=b&&Vy<c)Yc Ys}Wk fourFeas(Kd B9;Wm)if(k+d-b>hi[Xx])Yc Ua=c;k<d;k++Lq k+a-c<lo[Xx])Lo step=d-c-(b-a)Zp step)Ua=b;k<c;k++Lq k+step<lo[Xx]||k+step>hi[Xx])Yc Zd fourPrec(Jn;Cj fourApply(Yh B9;Zc temp Yg;Z4 p=J1;Bh(p+a,p+b,temp);Bh(p+c,p+d,Hq)Qx+a+(d-c),p+b,(c-b)*Y9);Bh(temp,Hq,p+d-(b-a));Bh(Hq,Hq+(d-c),p+a);s.W4(a,d-1);}Wk Q6(Kd){Zd Xw==2?fourFeas(Jn:Xw==0?feasibleBlock(Jn:L8(Jn;}Z6 Yu applyMove(Yh Y0 Xw==2)fourApply(Jn;Vi Xw==0)applyBlock(Jn;Y4 applySwap(Jn;s.W3;}Lm deltaF(Kd,Zc phase,Za Z3=Uk Y0 phase==0)Zd-Ck)Jy*Xn;Vh v=dlogqFast(s.G,Z5,Ck)Ql*0.001)-Z3*Ck)Jy*Xn-Ck)Qm*2e-6;Zd(H8+Jy>B&&Jy>0)?-Z8:v;}Vf C3(B4,Zc phase Qb sum=B2 cnt Qo it=0;it<4000&&cnt<600;it++){Hs,phase)Zp d<0&&isfinite(d)){sum+=-d;cnt++;}}Zd cnt?(sum/cnt)/0.9:1e-6;}Ze Zq K3;Vf U5=-Z8;Jg Q7;Yd Yq(Yw Y0 Q7)Zd;if(H8>B)Zd;Za f=s.F(Hy f>U5){U5=f;K3=s;}Cj budgetPhase(Zk,X6,Ln){Zq Bj=s;Za T0=C3(s,Va,0),T=T0,Ur=Uk/T,Xy=Zv Zj long it=0;H8>B;it++Y0(it&255)Ll Qb t=Zv L1/Xi 1e-9,Z2-Xy);T
=T0*pow(1e-4,Vb);Ur=Uk/T;}Hs,0)Zp d<0&&Qd>=fastAccept(d*Ur)Ts!Q6(Jn)Zf Vo Zp H8<Bj.Xa)Bj=s;}s=Lr(Bj);}Yp Zn{Ze V3 X5=1000000;Yr U6=Zr Zc X7=0,Y8 Yg={},D Yg,U7 Yg;alignas(32)X3 LOK[528],HIK[528],Xb[528];Yu adjust(Yw){Yk<Hl Yb&w=U7[Xx];w=Vz w+(D[k]?2:-1),4,20);}Wu s);Yk<Hl)Y8[Wz=Y8[k]+D[k];X7=Y8[N];}Vg Q8(Zc v,Bw){Zd Xi{0,V4-k,k-Vr});}Yu refresh(Yw,Bw C8=Xx;LOK[k]=V4-k;HIK[k]=k-Vr;Xb[k]=U7[v];D[k]=Xb[k]*Q8(v,k);}Yu Wu Yw){Yk<Hl)Lt,k)Wn Vt(Zh V1&m Jk X7?Y8[Jz]-Y8[Vu]:0;}Hg Reject>Yr run(Zc Q9,Zc to,Zc sh,Zc&Xp,Reject&U8)Zh{Zb j0=Q9;j0<=to;j0+=16 Yb mx=0,sum=Pb(j0+15<=to){Zb j=j0;j<j0+16;Cw;}}Y4{Zb j=j0;j<=to;Cw;}X8 mx>8)Yc Xp+=sum;if(U8(Xp))Yc}Ys}Hg Reject>Zc Vk(Kd,Zc Tb,Reject U8)Zh{if(U6)Zd 0;Ub a=Vu,b=Qc,c=Vx;if(Xw==2 Yb j=m.j,d=c+1,z=-Tb Zp!run(a,b-1,d-b,z,U8)||!run(j,c,a-j,z,U8)||!run(b,j-1,d-j-b+a,z,U8))Zd X5;Zd z;X8 Xw Yb V6[c],u=Q8(x,c),v=Q8(y,a)Zp Xi Kf>8)Zd X5;Zd Xb[a]*u+Xb[c]*v-D[a]-D[c]Wn Xp=-Tb;if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)Zd X5 Zp!run(a,b-1,c-b+1,Xp,U8)||!run(b,c,a-b,Xp,U8))Zd X5;Zd Xp;}Yu Tc(Kd,Zc Xp Y0 U6)Zd;Ub was=X7;X7+=Xp;Ub a=Vu,c=Vx;if(Xw==1){Lt,a);Lt,c)Ls Ua=a;k<=c;++k)Lt,k)Zp X7){Ua=was?a:0;k<=(was?c:H0);++k)Y8[Wz=Y8[k]+D[k]Zp was&&Xp)Ua=c+2;k<=N;k++)Y8[k]+=Xp;}}};Vf rent;Ze Vh blend=0.253,alive=1.29,valuePrice=1.16;Ze Vh drop=2.4;Yd rerank(Yw,Zc u Yb i=Kn,Yv=Tp r=1./(Uq)Vj Uf[24],Ve=0.002+100.0*Z5;Zc*Qs=Cz.data()+24*u;Bv:X4[u]Yb j=Vy,p=Ui(j-1)Vj join=sv(Kf*Z5 Uv(Kf,lost=sv(p,v)*Z5 Uv(p,v)Xc dv=Yz(v,i+(i<j)),du=Yz(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yn[j]T2[Hh],pm=Yx[j]Bx[Hh];dCv=Jj*pm-Uc*om;dCu=om*T8[u]-pm*O[u]Ls{ll om1=Yn[Hh]T2[j+1],pm1=Yx[Hh]Bx[j+1],om2=Yn[i]T2[j],pm2=Yx[i]Bx[j];dCv=om1*Uc-pm1*Jj;dCu=O[u]*pm2-T8[u]*om2;}Za penV=Ve*Y2 0.5,0.06*dv)+Vz 0.65*Za(dCv)Pp)Vj penU=Ve*Y2 0.5,0.06*du)+Vz 0.65*Za(dCu)Pp)Xc entry=((penV<=penU?2:1)<<16)|v;Za forgone=p<0?0:lost-Ch[p]Vj Xj=join-rent*Tq-Ta*forgone-(1-Ta)*L9[v]*Q4-Y2 penV,penU)-Ve*(0.25*abs(i-j)/N)Zp p>=0)Xj-=Q5*Ve*(Bi[p]/16.0)Zp v==X4[u].Xz())Xj+=.35*Ve;Za z=join*r,reg=z-(L9[v]+Ch[u])*r,di=abs(Hh-j),fee=r*Tq Vj pu=dCu*(r*Xn),pv=dCv*(r*Xn)Vj Lg=Vz Y2 pu+.1*du,pv+.1*dv),-1.,3.)Vj Hx=.29*Y2 8.,.2*Y2 du,dv))-.74*Y2 1.,.2*du)-.54*Y2 1.,.2*dv)Vj Lh=1.9*z+3.02*reg-1.16*Xi 0.,reg)-1.18*forgone*r-1.37*Y2 1.,fee);Lh+=Hx-.4*Y2 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X4[u].Xz());Lh-=alive*(p>=0?Bi[p]/16.:0.);Lh-=valuePrice*(.39*Vz pu,-1.,3.)+.25*Vz pv,-1.,3.)-.24*Vz Y2 pu,pv),-1.,2.)+.71*Lg+.51*Vz Lg,0.,2.));Xj=(1.-blend)*Xj*(r*4.9)+blend*Lh-drop*(Hh==j)Zp Hh!=j&&i!=j Qb top=-1e25;Zc Xk=0,Qh Qo h=0;h<2;h++Y0(h?dv:du)>8)Zf Zb n=1;n<=4;n Jx k=h?j+n:Hh-n;if(k<0||k>N||(i>j&&(k<=j||k>=Hh)))Xf V1 m;Vu=Y2 j,Y2 k,Hh));Vx=Xi j,Xi k,Hh))-1;Qc=i+j+k-Vu-Vx;V5 Vj z=Ql*Jq*Z5-Qm*Ja-Jy*Xn;Zc w=Yz(Zy[Vu],Vu+Jz-Qc)+Yz(Zy[Qc],Vu);z=z*r-.12*w;if(z>top)top=z,Xk=h,Qh=n;}X8 Qh){Xj+=1.2*Vz top,-1.6,.9);entry=v+((Xk+1)<<16)+(Qh<<18);}}Bw=Yv++;Y6 k&&Uf[Pj<Xj){Uf[k]=Uf[Pj;Qs[k]=Qs[Pj;--k;}Uf[k]=Xj;Qs[k]=entry;}}Vf initialExtraPrice(Yw Qb sum=Ba;Ww)sum+=abs(Za(Jj)*Yx[N]-Za(Uc)*Yn[N])*Xn;Zd Vz 0.003*N/(sum+0.1),0.45,4.0);}Vg tableQ Yg[32],slotsQ[25][32];Ze Zi Zl By;Yd fillQ(Zc u,Zo sh Yb cs=Y2 sh,(Zo)J6[u]);Ya<32;++i Yb h=slotsQ[cs][i];Lw[i]=cs?Cz[u*24+h]:u;}Cj initQ(Zo sh){Ya<=N;i++)Zl[i][N]=Zl[N][i]=0;Ua=1;k<=24;++k Qb prob=0,g=B2 j Qo i=1;i<=k;++i)g+=Uk/i;Ya<k;++i){prob+=g/k;g-=Uk/(Hh);Y6 j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Yo++u){fillQ(u,sh);Ww)Zl[We=(sr(Kf&Vd+((sr(Kf Vq<<19);}}Vg oldP=2,GAP=6,coalP
=3;Wk quick(B4,V1&m){Zu r=X9 Xc u=Ji Zu(Zi(r))*N)Wv Zp Zc(r>>Kj(r Hz Vn)*na)Hz];Vi(r&3)Ll&&Wq)u=BADA[((r Hz Vn)*Wq)Hz]Xc id=0,x=Kn,e=Lw[(r>>35)&31]Xc v=e Vn;if(Ji r>>47)&7)<oldP Cn){id=((r>>56)*Qn)>>8;Qy[id]Zp v<0||Ui(x+1)==v){id=Y5.alternative(u,id,(r>>4)&255);Qy[id H9}e=v Wn y=Vy Zp Ko Yr X1=x<y;Yr Xk=((e Hz)&&((r>>40)&3))?Yr((e Vq&1):Yr(r>>42&1)Xc Qh=1+Ji(r>>50 Vn)*GAP)>>14)Zp Ji r>>43)&7)<coalP)Qh=Xk?V2[v]:Ul[u];{if(Xk?(x+Zc(X1)<V4-8||x+Zc(X1)>Vr+8):(y-Zc(X1)<Ke-8||y-Zc(X1)>Qi+8))Yc X8!(e Hz)&&oldP>Zc(r>>47&7)Cn Yb ref=id;Qh=Pd(Xk){Y6 y+Qh<N&&Y5.Yt[Zy[y+Qh-1]][ref]==Zy[y+Qh])++Qh Ls{Y6 x>=Qh&&Y5.Yt[Zy[x-Qh]][ref]==Zy[x+1-Qh])++Qh;}X8(e>>18)&&(r>>40&3)&&(r>>53&1))Qh=e>>18;Zc z=Xk?y+Qh:x+1-Qh;Zc a=Vu=X1?Y2 x+1,C9,z)):y;Zc b=Qc=X1?(Xk?y:x+1):Y2 x,Xi y+1,z))Xc c=X1?Xi y,Y2 N,z)):x+1;Vx=c-1;Zc i=a?Zy[a-1]:N,j=Zy[b-1],k=Zy[c-1],A=Zy[a],D=Zy[b],C=c==N?N:Zy[c];Zi g=Zl[i][D]+Zl[j][C]+Zl[k][A],h=Zl[i][A]+Zl[j][D]+Zl[k][C];Ql=Zc(g&Xm-Zc(h&Xm;Qm=Zc(g Jm-Zc(h Jm;Jy=(Yn[c]T2[b])*(Uw)-(Yx[c]Bx[b])*(Up);Ys}Vg crossed Yg[6],xc Yg,scan;Vf term,Jr;Ze X3 Li By;Z6 Zc Bk(Yw,Zc a,Zc c Jh=Zy[a-1],v=Zy[c-1],V6[c];Zd Li[u][y]+Li[v][x]-Li[u][x]-Li[v][y];Cj pairCuts(Yw,Zc u Yb a=Kn+1,n=0,k[6]Zp a<N)Zb z=0;z<J6[u];z Jx b=Yi[Cz[24*u+z]Vn]Xc d=abs(b-a)Zp!b||d<2 Xu v=Zy[b-1],V6[b]Xc A=Yz(x,b)+Yz(y,a)Xc B=Yz(u,b-1)+Yz(v,a-1)Xc g=Bk(s,W0-Zc(term*28000*Ck(d)/N+.16*Y2 9,Y2 A,B)))Hy n>=6&&g<=k[5]Xu t=Y2 n,5);Y6 t&&k[Pk<g)k[t]=k[Pk,Hm[t]=Hm[Pk,--t;k[t]=g;Hm[t]=y;n=Y2 6,n+1);}xc[u]=n;}Wk braid(La,Zc Yy,Zc C2 Jh=Uz(N),x=Kn+1 Zp!xc[u]||x>=N)Lo y=Yi[Hm[Uz(1+Uz(xc[u]))]]Zp x>y)Qg(x,y)Zp!x||x+1>=y)Lo a=0,b=0,c=0,d=Tp Z0=-1e99;Xg<scan;j++){Zu w=Kg Xc i=1+Ji(w Wv*Yy)Wv Xc k=(w&15)<(Zo)C2?i:1+Ji(w>>8 Vn)*Yy)Hz)Xc A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zp!A||A<0||B>=C||D>=N Xu f=w&16?Bk(s,A,C):Bk(s,B,D);ll Xa=(Yn[D]T2[B])*(Yx[C]Bx[A])-(Yx[D]Bx[B])*(Yn[C]T2[A])Vj q=f-Xa*Jr;if(q>Z0)Z0=q,a=A,b=B,c=C,d=D,Jy=Xa;X8!a)Cu;m.j=c;Z4 Cg=Lx Yb x=Pl,y=Zy[j-1],v=Ut],w=Zy[j]Pv(y,w),t=sr(x,w)Pw;};Cg(a,c);Cg(b,d);Ys}Vf coins[4096];Vg multiK,nShift;Wk fan(La,Za Ur,Za Z3,Za slack,Za&Wh){Zu a=Kg,b=Kg Xc u=Ji Zu(Zi(a))*N)Wv Zp Zc(a>>Kj(a Hz Vn)*na)Hz];Vi!(a&3)&&Wq)u=BADA[((a Hz Vn)*Wq)Hz]Xc i=Kn+1,e=Lw[a>>35&31],v=e Vn;if(Zc(a>>46&7)<oldP Cn){Qy[(a>>56)*Qn>>8 H9 e=v Wn j=Vy Zp i==j||i-1==j)Yc Yr Xk=e Hz&&(a>>40&3)?Yr((e Vq&1):Yr(a>>42&1)Zp Xk?Yz(v,i-(i>j))>8:Yz(u,j-(i<=j))>8)Lo x=i==N?N:Ut],y=!j?N:Zy[j-1];ll q=Yn[j]T2[i],p=Yx[j]Bx[i]Vj P=Xn*Z3*p,Q=Xn*Z3*q;Zc Qh=Zc(a>>43&7)<coalP?(Xk?V2[v]:Ul[u]):1+Ji(a>>50)*nShift)>>14)Zp(e>>18)&&(a>>40&3)&&(a>>53&1))Qh=e>>18;Zc mn=i<j?(Xk?j+1:0):j+1,mx=i<j?(Xk?N:i-1):i-Pd(mn>mx)Lo k=Xk?Y2 mx,j+Qh):Xi mn,i-Qh);Zi l=Zl[We,h=Zl[u][x]+Zl[y][v];Vh Ve=Z5*Jq;Za th=1/Ur,Z0=B2 kept=-1;Zb t=0;t<multiK;t Jx w=k+(Xk?t:-t)Zp w>mx||w<mn)w=Xk?mn+t-1:mx-t+Pd(w<mn||w>mx)Xf Zc o=w?Zy[w-1]:N,d=w<N?Zy[w]:N;Zi ge=l+Zl[y][d]+Zl[o][x],Tb=h+Zl[o][d]Xc dg=Zc(ge&Xm-Zc(Tb&Xm,dr=Zc(ge Jm-Zc(Tb Jm Vj Wr=coins[b&4095]*th;Za z=slack+dg*Ve-dr*2e-6-(Yn[w]T2 H2*P+(Yx[w]Bx H2*Q+Wr;if(z>Z0){Z0=z;Wh=Wr;kept=w;Ql=dg;Qm=dr;Xf}b>>=12;X8 kept<0)Yc k=kept;Vu=Y2{i,j,k});Vx=Xi{i,j,k})-1;Qc=i+j+k-Vu-Vx-1;Jy=(Yn[k]T2 H2*p-(Yx[k]Bx H2*q;Ys}Vg maxBlock,extendC;Jg lift(Yh,Zn&w,Za Wr,Uo,RNG&r Xh=Jz;Yr Xe=b-a<c-b;if(Y2 b-a,c-b)>4||c-a<3)Yc Zu keep[8]={};Z4&Qs=Xe?L4:L3;Z4 Cg=Vm v H7*p=&Qs[Le*v]Y1 z=0;z<Le;z++)keep[z]|=p[z];}Xc l=Xe?b:a,h=Xe?c:b;Ua=Xe?a:b;k<(Xe?b:c);k++)Cg(Xx)Xc p Yg,t Yg,n=0,f=0;Yr spread=extendC&&Uz
(16)<extendC;Zc Jb=-1;Zb d=0;d<h-l;d Jx k=Xe?l+d:h-d-1,x=Xx;Yr force=keep[x>>6]>>(x&63)&1 Zp!force&&spread&&k==Jb){force=Km Cg(x);X8 force Y0 n>=maxBlock)Yc t[n++]=x;if(spread&&((Xe?V2[x]:Ul[x])>1))Jb=k+(Xe?1:-1)Ls p[a+f++]=x;X8!n||!f)Yc if(Xe){Bh(Lu+a,Lu+b,p+a+f);Bh(t,t+n,p+c-n)Ls{Td(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Bh(Lu+b,Lu+c,p+a+n)Wn dg=0,de=0,Vk=-w.Vt(m),u=Ui(a-1),v=u;ll po=Yn[a],dc Qo i=a;i<=c;i Jx x=i==c?Ui(c):p[i],y=Ui(i);Zi j=sr(u,x),k=sr(v,y);dg+=Zc(j&Vd-Zc(k&Vd;de+=Zc(j Vq-Zc(k Vq;u=x;v=y;if(i==c)Xf Zc d=Yz(x,i)Zp d>8)Yc Vk+=d*w.U7[x];dc+=(po-Yn[Yi[x]])*T8[x];po+=O[x];X8 H8+dc>B||dg*Jq*Z5-de*2e-6-Z3*dc*Xn+Wr<=Zw*Vk)Yc Bh(p+a,p+c,Lu+a);s.W4(a,c-1);H8+=dc;s.Gi+=dg;s.Ei+=de;s.H1;w.Tc(s,m,Vk);Ys}Vf Bl[65536],therm,baseNoise;Vg lenG,keepG;Jg heatBath(La,Za Ur,Uo,Za&Wh Yb a=(Wq&&Uz(4)Ll)?(Yi[T3]+1)%N:Uz(N)Xc Wo=Y2 N-a,Uz(16)<keepG?V2[Zy[a]]:1+Uz(lenG))Xc b=a+Wo,V6[b-1],lo0=0,hi0=N-Wo;Zb i=a;i<b;i++Jh=Ut];lo0=Xi lo0,Ke-i+a);hi0=Y2 hi0,Qi-i+a)Y1 v:V9[u]Lq Vy<a)lo0=Xi lo0,Vy+1)Y1 U2)if(Vy>=b)hi0=Y2 hi0,Vy-Wo);X8 lo0>hi0)Lo l=Ui(a-1),h=Ui(b);Z4 Xj=Lx){Zi z=sr(i,j);Zd Zc(z&Vd*Z5*Jq-Zc(z Vq*2.e-6;}Vj Q4=Z3*Xn*(Uw),beta0=Z3*Xn*(Up)Vj c0=Xj(l,x)+Xj(y,h)-Xj(l,h)-Q4*Yn[a]+beta0*Yx[a];Zo Vp=Kg Vn;Za T=therm/Ur,ss=B2 Qr=-1;Za Z0=c0+T*baseNoise*Bl[Kg Vn]-Y2 2.e-3,Zw*8)Y1 k=lo0;k<=hi0+Wo;k++Y0(k>=a&&k<=b)||(k<a?k:k-Wo)<lo0||(k<a?k:k-Wo)>hi0 Xu i=Ui(k-1),j=Ui(k)Vj z=Xj(i,x)+Xj(y,j)-Xj(i,j)-Q4*Yn[k]+beta0*Yx[k]Vj nx=Bl[(Vp+k)Vn]*T;if(z+nx>Z0)Z0=z+nx,Qr=k,ss=nx;X8 Qr<0)Yc Vu=Y2 a,Qr);Vx=Xi b,Qr)-1;Qc=Qr<a?a:b;V5;Wh=Xi 0.,ss);Ys}Vg invK,invQ Yg[12],nr Yg;Yd Uu{Z9 v Jx n=Tp Qf[12];Ye{if(Xb[We<-1e6 Uh x=Xb[We-Q4*Ch[u]Xc t=Y2 11,n)Zp n==12&&x<=Qf[11])Zf Y6 t&&x>Qf[Pk)Qf[t]=Qf[Pk,Tt[t]=Tt[Pk,t--;Qf[t]=x;Tt[t]=u;n=Y2 12,n+1);}nr[v]=n;}}Vg layers;Vf Te,Lj,recovery;Vf weightR,limitR,pruneR,Tf;Ze array<ll,3>oldKey[24];Vg W5;Vg tick,Bm;Vf caution;Vg dead By;Vg nextK,stepK;Z6 Yu turn(Kw,Zh V1&m,Zc Xp Y0 w.U6){Vo;Zd Wn*Pt(t,p,Y9*x)Qx,T4;Qq(p+y,Ce+y,p,Y9*x);Qq(p,t,Y9*y)Wn was=w.X7;w.X7+=Xp;Zc Xy=was?Pe[Vu]:0;ll o=Yn[Vu],r=Yx[Vu]Y1 k=Vu;k<=Vx;k Jx v=Xx;Z4&z=data0[v];Vy=k;Yn[Wz=o+=z.o;Yx[Wz=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Xb[k]=w.U7[v];w.D[k]=b*C9,Xi l,h));Pe[Wz=Xy+=w.D[k];X8 w.X7 Y0!was)fill(Pe+1,Pe+Vu+1,0)Zp!was)fill(Pe+Vx+2,Pe+N+1,Xy);Vi Xp)Ua=Vx+2;k<=N;k++)Pe[k]+=Xp;}s.W3;}Jg Tg;Jg Lk(Kw,Zh V1&m,Za room,Uo,Zc Wp Y0 Wp==W5)Tg=Zr Zc Tb=w.Vt(m);oldKey[Wp]={H8,s.Gi,s.Ei};Z4 no=[]Wl{Yc}Xc v=Pm,m,Tb,no)Zp v==w.X5)Yc room-=v*Zw;turn(s,w,m,v)Xc cuts[3]={Vu,Vu+Jz-Qc,Jz}Xc g=-1;Za low=1e5;Ua:cuts)if(k&&k<N Yb x=Zy[Pj,y=Xx Lb Vj z=B8-.002*((e Jm*Jq)-Ch[x]-L9[y]Zp z<low)g=k,low=z;X8 g>0 Jh=Zy[g-1],v=Zy[g]Xc limit=Y2 J6[u],stepK)Xc n=Y2 invK,nr[v])Vj Z0=Wp?-Lj:0.,remain=Tp Bn=Wp?-Lj-limitR*Tf:0.;Za ceiling=Wp?pruneR*Tf:0.;V1 more,C4;Zc arg1=N,arg2=N;Zh Yr branch=Wp&&!Tg;Za Xv=Z0,K4=0.;Zc Js=limit+n;Zc trials=Js?nextK:B2 z0=0,Wo=1;Zc a0=Zy[g-1],b0=Zy[g];Zi Tb=Zl[a0][b0]Y1 t=0;t<trials;t+=2 Yb z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;Zc i=g,j=g;if(z<limit)j=Yi[Cz[u*24+z]Vn];Y4 i=Yi[Tt[z-limit]]+1;Zc Qh=Wo Zp++z0==Js)z0=0,++Wo;if(i==j||i==j+1 Xu a=Y2 i,j),b=Xi i,j)Xc xi=i==g?a0:Pl,yi=i==g?b0:i==N?N:Ut],xj=j==g?a0:j?Zy[j-1]:N,yj=j==g?b0:Zy[j];Zi one=Zl[xi][yj],two=Tb+(i==g?Zl[xj][yj]:Zl[xi][yi]);ll po=Yn[i],pp=Yx[i],O2=Yn[j]-po,P2=Yx[j]-pp;Zc k0=i>j?Xi a+1,b-Qh):C9,a-Qh),k1=i>j?Y2 b-1,a+Qh):Y2 N,b+Qh)Pq k=Xk?k1:k0;if(k==a||k==b)Zf V1
h;Zc L=h.a=Y2 a,k),D=Xi b,k),C=h.b=a+b+k-L-D;h.c=D-Pd(L==Vu&&D-1==Vx&&C==cuts[1]Ts!w.U6&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8)Xu xk=k?Zy[Pj:N,yk=k<N?Xx:N;Zi A=one+Zl[xj][yk]+Zl[xk][yi],Z=two+Zl[xk][yk];h.dGi=Zc(A&Xm-Zc(Z&Xm;h.dEi=Zc(A Jm-Zc(Z Jm;h.dC=(Yn[k]-po)*P2-(Yx[k]-pp)*O2;Za rem=room+h.dGi*Jq*Z5-Ja*h.dEi-h.dC*Z3*Xn;Zc d=w.Vt(h)Zp rem+Zw*d<=Bn Xu p=Pm,h,d,Vm z){Zd rem<=Zw*z+Bn;}Hy p==w.X5||rem<=Zw*p+Bn Uh Kk=room+deltaF(s,h,1,Z3)Vj K5=Kk-Zw*p;if(K5<=Bn)Zf array<ll,3>Uf{H8+h.dC,s.Gi+h.dGi,s.Ei+h.dEi}Xc ix=Wp;Y6 ix<=W5&&oldKey[ix]!=Uf)ix++Zp ix<=W5 Ts K5>0 Y0!Y3,h))Zf turn(s,w,h,p);Ys}{Z4 weak=Vm x,Zc y Y0 x==N||y==N)Zd 0.;Za q=Ch[x]+L9[y]Lb;Zd q-B8+.002*((e Jm*Jq);}Vj opt=Xi{weak(xi,yj),weak(xj,yk),weak(xk,yi)});K5+=Y2 ceiling,weightR*opt)Zp K5<=H4 Xu x=Zy[L],y=Zy[D-1]Zp tick-dead[x][y]<Bm)K5-=caution*Tf;if(K5<=H4||!Y3,h)Ts K5>Z0 Y0 branch)C4=more,Xv=Z0,K4=remain;Z0=K5;more=h;remain=Kk;arg1=x;arg2=y;}Vi h.a!=more.a||h.b!=more.b||h.c!=more.c){C4=h;Xv=K5;K4=Kk;}Bn=Xi Bn,H4-ceiling);}}X8 more.b Y0 Lk(s,w,more,remain,Lv,Wp-1))Ys dead[arg1][arg2]=tick;if(C4.b&&!Tg){Tg=Km if(Lk(s,w,C4,K4,Lv,Wp-1))Ys}}}V1 inv;inv.a=Vu;inv.c=Vx;inv.b=cuts[1];inv.dC=-Jy;inv.dGi=-Ql;inv.dEi=-Qm;turn(s,w,inv,-v);Yc}Yp Survival{Zc H5=0,n Yg,X0 Yg;Yu Tc(Yw){++H5 Qe Jh=Xx,v=Ui(k+1)Zp n[u]&&X0[u]==v)n[u]++;Y4 n[u]=1,X0[u]=v;}}Za strength Y7 Jk n[a]&&X0[a]==b?Y2 1.,Za(n[a])/Xi H5,1)):0.;}}U9;Yp Trellis{using U64=Zu;Ze V3 M=3841,H=8192,K=12288,J=4096;Yp Arc{J8 v,Jb;Pc Front{Zc tail,Yt;Za score;Pc Set{U64 Uf;Zc head;ll Wa;U64 sig;Pc Map{Set Ws[M+1]Xc Yv=B2 Qs[H]={};X3 Wt[4][J],Yt[4][M+1];Yu Wu){Yv=0;memset(Qs,0,sizeof(Qs));memset(Wt,0,sizeof Wt)Wn slot(U64 x){Zo g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Y6 Qs[g]&&Ws[Qs[g]].Uf!=x)g=(g+1)&(H-1);Zd g Wn Cg(U64 x,U64 sig=0 Yb&i=Qs[slot(x)]Zp!i){i=++Yv;Ws[i]={x,-1,0,sig}Y1 Hp<4;b++H7&w=Wt[b][(sig>>(b*12))&(J-1)];Yt[b][i]=w;w=i;}}Zd i;}}tables[2];Front line[2][K];Arc choice Yg[K];X3 p[M]Yg;U64 Uf[512],Q1[M],tag Yg,K6[M]Xc n=B2 Bo=3840;Za Xy=0.283,Yt=Xy;Trellis(){RNG r(93979)Y1 z=0;z<512;z++){Uf[z]=(Kg&~511ull)|z;if(z<505)tag[z]=Kg&~(U64(J-1)<<((z&3)*12));}}Yu save(Yw,Za Vb Y0 Vb<Yt||n>=Bo||n>=M-1)Zd;copy_n(J1,N,p[n++]);Yt+=(.985-Xy)/Bo;}Yu solve(Zk,Za Th,Zc Wb=0,Za Z3=1.){copy_n(J1,N,p[n])Xc r=n+1-Wb;Wc(Q1,r,0);Wc(K6,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->Wu);x->Ws[x->Cg(0)].head=0;u[0]={N,-1,0}Vj Wi=Z5*Jq;Za Z0=Wf;Zc end=-1,idx=-1;Za Wh=0;Z4 w=[&]Y7){Zi h=B7;Zd(h&Xm*Wi-(h Jm*Ja;}Xc by[M]Qe Ps y->Wu)Y1 j=0;j<r;j Jx v=p[j+Wb][k];Q1[j]^=Uf[v];K6[j]^=tag[v];by[j]=y->Cg(Q1[j],K6[j])Wn q=B2 ref=Xx,Q5=k?Zy[Pj:N;Wh+=w(Q5,ref)T2[k]*T8[ref]*Xn*Z3;Zb h=1;h<=x->Yv;h++){Set&Q9=x->Ws[h]Zp Q9.head<0)Zf Zb Hp<4;b++)Zb t=y->Wt[b][(Q9.sig>>(12*b))&(J-1)];t;t=y->Yt[b][t]){U64 Xp=Q9.Uf^y->Ws[t].Uf;Zc z=Xp&511 Zp(z&3)!=b||z>=N||Xp!=Uf[z]||lo[z]>k||hi[z]<k Uh Kk=-1e30;Zc arg Qo i=Q9.head;i>=0;i=u[i].Yt Qb f=u[i].score+w(u[i].tail,z)Zp f>Kk)Kk=f,arg=i;}Kk-=Q9.Wa*T8[z]*Xn*Z3;Set&to=y->Ws[t];to.Wa=Q9.Wa+O[z]Zp q>=K)Zf choice[k][q]={(J8)z,(J8)arg};v[q]={z,to.head,Kk};to.head=q;if(t==by[r-1]Yb X0=k+1<N?Zy[Wz:N;Za f=Kk-Wh+w(z,X0)-w(ref,X0)Zp f>Z0)Z0=f,end=k,idx=q;}++q;}X8!q)Xf Qg(Kf;Qg(x,y);X8 end<0)Zd;Z4 Ci=Zy;Ua=end;k>=0;k--H7 a=choice[k][idx];idx=a.Jb;Ci[k]=a.v;X8 X2(Ci)&&scoreF(Ci)>s.F()+Wf Y0 fullCost(Ci)<=B)s.Wu Ci),Yj Vi Z3<2.5&&Zv<Th)solve(s,Th,Wb,Z3==1.?1.5:2.5);}}};Ze Trellis net;Yp Flow{Zu known Yg[8]={};X3 Jb Yg={},Lg Yg={}Xc periods
=Tp turn=1.,nov=1.,response=1.,switched=-1.;Yu observe(Yw,Za Xq Yb dif=0,Cg=0,dist=0 Qe Jh=Xx,v=k==H0?N:Zy[Wz;Zu&Qs=known[u][v/64],h=W9(v&63);dif+=v!=Jb[u];Cg+=!(Qs&h);Qs|=h;dist+=Y2 12,abs(Lg[u]-k));Lg[u]=k;Jb[u]=v;X8++periods==1)Zd;Za z=dif+.03*N;turn+=.2*Ck(dif)/N-turn);nov+=.2*(Cg/z-nov)Vj movement=Vz dist/(9.*z)-(1.23-.46*Xq),-.55,.55);response=exp(0.5625*movement)Vj detect=nov;if(switched<0&&Xq<Te&&Xq>=.18&&detect<0.07){switched=Xq;Te=Xq;}}}Ky;Yp Pivot{Zc mode=1,extent=12,outer=5;Zc every=2048,C2=5;Za heat=.35,Xy=.28;Yp Option{ll Xa;Za Uf;Zc cut,K5,risk,Xp;Pc List{Option a[16]Xc n,edge;Yu put(Option q Yb j=n++;Y6 j&&a[j-1].Uf<q.Uf)a[j]=a[j-1],--j;a[j]=q;}Pc Pick{V1 m;Zc mid=0,Xp=Tp Xj=0,Uf=0;};Vf jitter(Za amp,Zo C1,Zc u,W1 amp*Bl[((C1^Zo(u*509+v))*0x9e3779b9u)Hz];}Yr choose(Yw,Zh Zn&w,Zc h,Uo,Za Wr,Za scatter,Zo C1,Pick&Ci){List X1[41],Xe[41]Xc sizes[2]={};Vh Wi=Z5*Jq;Zh Yr clean=T9+s.G>=1.;Ub f=Zy[h-1],t=Zy[h];Zo Bg=Zl[f][t]Pq n=Xk?N-h:h;Z4 groups=Xk?Xe:X1;Zb Jc=0;Jc<=Y2 n-1,extent);Jc Jx i=Xk?h+Jc:h-Jc;Zc u=Xk?Ut]:Pl Zp Yz(u,h-1+Xk)>8||(!Jc&&mode==2))Zf Z4&q=groups[sizes[Xk]];q.n=0;q.edge=u Zp!Jc)q.put({0,0,h,0,0,0});Y4 Zb Wo=1;Wo<=Y2 n-Jc,outer);Wo Jx c=Xk?i+Wo:i-Wo;V1 m;Vu=Xk?h:c;Qc=i;Vx=(Xk?c:h)-1 Zp!Y3,m))Xf Zc Xp=Pm,m,w.Vt(m),[]Wl{Yc}Hy Xp==w.X5 Xu p=c?Zy[c-1]:N,d=c<N?Zy[c]:N;Zo Tb=Zl[p][d]+Zl[Pl][Ut]];Zo Lh=Xk?Zl[p][t]+Zl[Pl][d]:Zl[p][Ut]]+Zl[f][d]Xc g=Zc(Lh&Xm-Zc(Tb&Xm,r=Zc(Lh Jm-Zc(Tb Jm;ll money=(Yn[Jz]T2 H2*(Yx[i]Bx[Vu])-(Yx[Jz]Bx H2*(Yn[i]T2[Vu]);q.put({money,g*Wi-r*Ja-money*Z3*Xn-Xp*Zw,c,g,r,Xp});X8 q.n)++sizes[Xk];}}Zb Ud<sizes[0];a++)Zb Hp<sizes[1];b++H7&x=X1[a];Z4&y=Xe[b]Xc u=x.edge,v=y.edge Zp(u==f&&v==t)||(mode==3&&u!=f&&v!=t))Zf Zo e=Zl[We Xc g=Zc(e&Xm-Zc(Bg&Xm,r=Zc(e Jm-Zc(Bg Jm Vj C5=g*Wi-r*Ja+Wr;Za noise=jitter(scatter,C1,Kf Vj Q0-1.e-12;Ya<x.n;i++H7&l=x.a[i]Zp clean&&l.Uf+y.a[0].Uf<cutoff)Xf Xg<y.n;j++H7&z=y.a[j]Zp clean&&l.Uf+z.Uf<cutoff)Xf V1 m;Vu=l.cut;Vx=z.cut-1;Qc=Kn+1;m.j=Vy;Ql=g+l.K5+z.K5;Qm=r+l.risk+z.risk;Jy=l.Xa+z.Xa;Zc Xp=l.Xp+z.Xp;Za d=Ue,1,Z3)-Zw*Xp;if(d+Wr<=0 Uh X7=d+Wr+noise;if(X7>Ci.Uf)Ci={m,h,Xp,d,X7},Q0-1.e-12;}}}Zd Ci.mid!=0;Cj apply(Kw,Zh Pick&Ci H7&m=Ci.m;Zc h=Ci.mid;Z4 b=Lu Zp Qc<h)rotate(b+Vu,b+Qc,b+h)Zp m.j>h)rotate(b+h,b+m.j,b+Jz);T5 s.W3;w.Tc(s,m,Ci.Xp);}Yr drive(Kw,RNG&r,Za Ur,Uo Yb h=1+Uz(H0)Zp Wq&&Uz(8)<C2)h=Y2 H0,Yi[T3]+1);Pick a;Zo C1=Kg Zp!choose(s,w,h,Lv,coins[C1&4095]/Ur,heat/Ur,C1,a))Yc apply(s,w,a)Zp!w.X7)Yj Ys}};Yd refreshValues(Yw){Zb Ud<N;++a){B5=-1e9;Zb c:X4[a])B5=Xi B5,sv(a,c)*Z5 Uv(a,c)-Ta*L9[c]);}Cj mirror(Kw,Zo Zs){Bb=!Bb;Qg(O,T8);Qg(V9,Kx);Qg(L3,L4);Td(topo.Ym,topo.Qk);Vv Yb l=lo[i];lo[i]=H0-hi[i];hi[i]=H0-l;Cb};Qg(Ch[i],L9 H2;xc[i]=0;Xg<i;j++){Qg(SR[i*N+j],SR[j*N+i]);Qg(Li[W2,Li[j]H2;Qg(tax[W2,tax[j]H2;Qg(Xb[W2,Xb[j]H2;Qg(dead[W2,dead[j]H2;}}Zb t=0;t<Qn;t Jx a Yg;Wc(a,N,-1);Yf Yb Qy[t]Zp v>=0)a[v]=u;}Ye Y5.Yt[u][t]=a[u];}Y5.B3;Z4 flip=[&](Zq&x){Td(x.p.Ym,x.p.Qk);x.W4(0,H0);};Qg(V2,Ul)Zp U9.H5){Survival tmp{};tmp.H5=U9.H5;Wc(tmp.X0,N,-1)V8 a Jx b=U9.X0[a]Zp b>=0)tmp.X0[b]=a,tmp.n[b]=U9.n[a];}U9=tmp;X8 Ky.periods Yb Tb Yg;Wc(Tb,N,N)V8 a++){Tb[Ky.Jb[a]]=a;Ky.Lg[a]=H0-Ky.Lg[a];}copy_n(Tb,N,Ky.Jb)V8 a++){Ky.known[a][N/64]&=~(W9(N%64))Y1 Hp<a;b++H7&x=Ky.known[a][b/64];Z4&y=Ky.known[b][a/64]Zp((x>>(b%64))^(y>>(a%64)))&1)x^=W9(b%64),y^=W9(a%64);}}}flip(s);flip(K3);w.Wu s)Qe)Pe[Wz=Pe[k]+w.D[k];Ya<Hi;i++)Td(net.p[i],net.p[i]+N)Xc lower Yg,upper Yg;Yf Yb a=Ke,b=Qi Y1 v:V9[u]
)a=Xi a,Vy+1)Y1 U2)b=Y2 b,Vy-1);lower[u]=a;upper[u]=b;}Vh local=.47,dis=.65,Xa=.72;Ye V7(Xb[We>-100. Yb i=Kn,j=Vy;Z4 penalty=Vm a,Bw,Zc d Yb Qr=k-(d<k)Vj charge=Za((Yn[k]T2[d])*T8[a]-(Yx[k]Bx[d])*O[a])*Xn;Zc Qh=C9,Xi lower[a]-Qr,Qr-upper[a]));Zd Xa*Vz charge,-.4*Tf,2.*Tf)+dis*Tf*Y2 1.,.24*Qh);}Vj fee=Y2 penalty(u,j,i),penalty(v,Hh,j));Xb[We=sv(Kf*Z5-Kv(Kf-.075*Tq-local*(fee+Tf*.55*abs(i-j)/N);}Jo;J3;}Ze V3 archEvery=32,archLen=5;Ze constexpr Za archStart=.29,archHeat=1.3;Jg arch(Kw,RNG&r,Za Ur,Uo Jh=Uz(N)Zp Wq&&Uz(3)Ll)u=T3 Xc v=Lw[Uz(32)]Vn;if(Uz(3)Ll&&nr[u]){v=u;u=Tt[Uz(Y2 nr[v],5))]Wn b=Kn+1,c=Vy Zp b+2>c)Lo l=Y2 b,1+Uz(archLen)),q=Y2 N-c,1+Uz(archLen)Hy Uz(2))l=Ul[u]Zp Uz(2))q=V2[v]Xc a=b-l,d=c+q;if(a<0||d>N)Lo lo0=Xi{b+1,Ke-4,V4-5}),hi0=Y2{c-1,Qi+6,Vr+5}Hy hi0<lo0)Yc ll L=Up,R=Yn[d]T2[c],P=Uw,Q=Yx[d]Bx[c]Xc V6[d-1],i=a?Zy[a-1]:N,j=d==N?N:Zy[d],f=Zy[b],t=Zy[c-1];Zo Cg=Zl[i][f]+Zl[t][j]+Zl[We;Zo sub=Zl[i][x]+Zl[u][f]+Zl[t][v]+Zl[y][j]Vj temp=archHeat/Ur;Za Z0=0;Pivot::Pick Ci;Zb h=lo0;h<=hi0;h Jx k=Zy[h-1],z=Zy[h];Zo A=Cg+Zl[k][x]+Zl[y][z],B0=sub+Zl[k][z];V1 m;Tv=b;m.j=c;Vx=d-1;Ql=Zc(A&Xm-Zc(B0&Xm;Qm=Zc(A Jm-Zc(B0 Jm;Jy=(Yn[h]T2[b])*P-(Yx[h]Bx[b])*L+(Yx[c]Bx[h])*R-(Yn[c]T2[h])*Q;Za K4=coins[Kg&4095]*temp;Za raw=Ql*Z5*Jq-Qm*2.e-6-Jy*Z3*Xn+K4;if(raw+Zw*w.Vt(m)<=Z0)Zf V1 p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;Z4 no=[]Wl{Yc}Xc X1=Pm,p,w.Vt(p),no)Zp X1==w.X5 Xu Xe=Pm,p2,w.Vt(p2),no)Zp Xe==w.X5 Uh Xp=Ue,1,Z3)+K4-Zw*(X1+Xe)Zp Xp<=Z0||!Y3,p)||!Y3,p2))Zf Z0=Xp;Ci={m,h,X1+Xe,Xp,Xp};X8!Ci.mid)Yc Pivot::apply(s,w,Ci)Zp!w.X7)Yj Ys}Yp Drift{J8 lag[32]Yg;Zc at=Tp ema=-1;Za observe(Yw,Zc n,Za goal,Zc Kp,Za Ti,Za Q4 Yb different=0,index=at++%n;Vv Jh=Ut],v=Ui(Hh);different+=lag[index][u]!=v;lag[index][u]=v;X8 at<=n)Zd 1.;Za Bp=(different+.05*N)/(Kp+.05*N)Vj ref=(N*(1.-exp(-Ti*8192*n*.46/N))+.05*N)/(goal+.05*N)Vj rel=Vz Bp/ref,.35,2.5)Zp ema<0)ema=rel;ema+=.17*(rel-ema);Zd pow(ema,Q4);}}drift;Yd anneal(Zk,X6,Ln,Za heat=Uk,Za mu0=Ba Y0 heat>.5&&N>=50)K2(Qp+s.G));Vh curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;Ub mode=1,Yy=4,C2=6;Vh factor=2.09,initprice=0.71,pEnd=0.747;scan=2;term=.6;Za qq=1./L7;Jr=29000/(qq*100+.002);U3){xc[i]=0;Xg<N;++j)Li[W2=Zc(Jr*(qq*sv(i,j)-Kv(i,j)));}Jr*=Xn;Vh live=0.874,kept=1.4,rho=.27,K0=.05;Za ema=-1;Zc hist Yg;Vv)hist[Ut]]=Ui(Hh);Ub chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Za&d:Bl Qb u=(Zt(1048576)+.5)/1048576.;d=-log(-log(u));}weightR=.9;limitR=.5;pruneR=.7;Tf=Uq;layers=7;recovery=2.18;nextK=30;stepK=5;Te=.34;Vh grantW=0.76,gateW=1,radiusW=1.5;Ub freq=8;caution=.6;Bm=17;Vh lose=2.52;invK=stepK;if(invK&&N>=50)Uu Vj Xq=0;Vh ramp=lose*1.875,pivot=.018;Ub liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Ya<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP=5;conf=1.5;Q5=.06;rent=.05;Zh Yr adapt=N>=20,Xr=heat>0.5;if(Xr){Qn=Y5.slot=0;Wc(V2,N,1);Wc(Ul,N,1);}Za Ve=0.001+38.0*Y2 0.01,Z5)Vj T0=adapt?Ve*(Xr?0.38:0.135):heat*C3(s,Va,1)Vj Tend=adapt?Ve*0.055:T0*1e-4;Za Ur=Uk/T0,adj=Ba;long X0=Tp Xy=Zv,invDur=Uk/Xi 1e-9,Z2-Xy);Yj long Vw=0,Vc=0;Zn Hx;Zq peak;Za K7=-Z8;Zc arcs=0 Zj Zh Z4&Qs:Kx)arcs+=Zc(Qs Yl);Zh Zo Zs=N<50?0u:(4*arcs<N?6:13);Ub fq=15-mode;if(Zs)initQ(Zs);Yr H6=Hj&&H8<=B;if(H6){Wc(Hx.U7,N,4);Hx.Wu s);Hx.U6=Km Ye if(Ke||Qi!=H0)Hx.U6=Zr}Za control=Uk;Zc Wj=0;Vh extra=(Hj)?initialExtraPrice(s):Ba;Za Zw=Ba,Z3=Uk;Z4 Tj=[&](){H6=false Zp!Wy)Zd;Z4 p=Q2(Zy)Zp X2(p)&&Ux<=B)s.Wu p);
Y4 s=K3;Wy=0;Yj}Vj Jt=.625;Za Tk=.45;Za wave=.34,wake=B2 pairA Yg,pairB Yg,paid Yg,np=0;Z4 clearWave=[&](Y0!Q7)Zd;Ya<np;i Jx a=pairA[i],b=pairB[i];SR[a*N+b]-=Zo(paid H2<<17;B7-=Zo(paid H2<<19;}Q7=Zr np=0;L2.syncGE(Hy!Wy)Yj};constexpr Za sens=.92,goalTune=1.1,startLag=.28;V3 tau=15;Ze Pivot dual;RNG pivotRng(Va.s^0xabb195c18ULL)Zj;;Vc++Y0(Vc&255)Ll Qb t=Zv;tick=1+Bm+Zc(Vc>>10)L1*invDur;Xq=Vb;if(Q7&&(Vb>=wake||Vb>=Tk||Vb>=Jt||Vb>=.965))clearWave(Hy H6&&!Q7&&Vb>=wave&&Vb<.925&&Vb+.01<Tk&&Vb+.009<Jt){wave=Vb+.036;wake=Vb+.007;Zc amount=Vz Zc(1.8e6/Ur),60,520)Y1 k=1;k<N;k Jx a=Zy[Pj,b=Xx Zp Bi[a]<8||pivotRng.Z1(10)Uh Cy=Ch[a]+L9[b]-B6+Kv(W0 Zp Cy<-.55*Tf)Zf pairA[np]=a;pairB[np]=b;paid[np++]=amount;SR[a*N+b]+=Zo(amount)<<17;B7+=Zo(amount)<<19;}Q7=Km L2.H1;X8 H6&&Vb>=Tk&&Vb<.956&&!(Vc&16383)){Tk+=.25;mirror(s,Hx,Zs);K7=-1e20;Z4 invert=[](Z4 Qs Yb Jb Yg;Wc(Jb,N,-1);Vv)if(Qs[i]>=0)Jb[Qs[i]]=i;copy_n(Jb,N,Qs);};invert(hist);Yk<Y2 tau,drift.at);k++)invert(drift.lag[k]);X8 H6&&Vb>=archStart&&!(Vc&(archEvery-1)))Xg<Xi 1,256/archEvery);j++)Vw+=arch(s,Hx,Va,Ur,Lv)Zp H6&&dual.mode&&Vb>=dual.Xy&&Vb<.982&&!(Vc&(dual.every-1))&&dual.drive(s,Hx,pivotRng,Ur,Lv))++Vw;if(Hj&&Vb>=.08+U9.H5*.15)U9.Tc(s)Zp Hj&&!(Vc&16383))Ky.observe(s,Vb)Zp Hj Y0!Hi&&Vb>=net.Yt){K2(Z5);Jo;}net.save(s,Vb);X8 Hj&&Vb>=Jt&&Vb<.975&&!U1){Jt+=.085;Zq b=K3;Za f=U5;net.solve(b,Z2,C9,Hi-960)Hy U5>f+Wf&&U5-s.F()+Zw*Wy>(Z3-1)*(K3.Xa-H8)*Xn){s=K3;if(H6){Wy=0;Hx.Wu s);}}X8 N>=20&&(Vc&16383)Ll Y0!Vc||(Vc&Vd==0)J3;X8 Zs Y0 Co)updateCoalitions(s,Va)Zp Xr&&(Vc&4095)Ll Qb f=s.F(Hy f>K7){peak=s;K7=f;X8(Vc&Vd==0){Y5.save(peak);K7=-Z8;}X8(Vc&511)Ll Jh=Ji Vc>>8)%N);rerank(s,u);rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,Zs);fillQ((u+1)%N,Zs);X8 Xr)Z3=Uk+initprice*extra*Xi Ba,Uk-Vb/pEnd);Vi mu0>Ba)Z3=Uk+mu0*Xi Ba,Uk-1.2*Vb);X8 H6 Qb u=Vb/stopsoft;if(u>=Uk)Tj();Y4{if(Vc&&!Wy)++Wj;if(Vc&&Co){control=Vz control*exp(.10*(CH*.18-Wj/32.0)),.04,4.0);Wj=0 Zp!Hx.U6&&(Vc Vn)Ll)Hx.adjust(s);}Zw=Ve*.075*.25*control*pow(2.0/.075,u*u);}X8 adapt&&Vc&&Co Qb rate=(Vw-X0)/8192.0;Za decay=Zs&&Xr?fade:0.01;Za Ti=factor*(Zs?1.2:Uk)*(Xr?0.019:0.003)*pow(decay,Vb*(1+curve*(1-Vb))*cooldown)Xc changes=0;Vv Yb&h=hist[Ut]],v=Ui(Hh);changes+=h!=v;h=v;}Za goal=N*(1-exp(-kept*Ti*8192/N))Vj Bp=changes/(goal+.02)Zp Hj){Bp*=Ky.response;if(Vb>=startLag)Bp*=goalTune*drift.observe(s,tau,goal,changes,Ti,sens);X8 ema<0)ema=Bp;ema+=(Bp-ema)*rho;Za step=Vz-K0*log(.025+live*ema+(1-live)*rate/(Ti+1e-6)),-.06,.06);adj=Vz adj+step,-1.8,Uk);X0=Vw;}Ur=Uk/(T0*pow(Tend/T0,Vb)*exp(adj));}Lj=recovery/Ur;V1 m;Za Wh=-Pd(Zs&&Vc%GRate==0 Y0!heatBath(J2,Ur,Z3,H6?Zw:0,Wh))Zf}Vi Zs&&(Va.s>>60)<(Zo)mode Y0!((Va.s&7)?braid(J2,Yy,C2):four(J2,Yy,C2)))Zf}Vi Zs&&Ji Va.s>>60))<mode+fq Y0 Wl(Va.s>>48&15)<chance Y0!fan(J2,Ur,Lv*Y2 10,Wy),Wh))Zf}Vi!quick(J2))Zf}Vi!propose(J2,Zs)Uh d=Ue,1,Z3)Zp H6 Yb Tb=Hx.Vt(m)Vj Wr=Hw;Z4 rescue=[&]Ck bump Y0 Xw||Xq<pivot)Zd;Za grant=Wr*(lose+Xq*Xq*ramp)Zp Xq>=Te+.01&&d+grant<=bump&&Ji Va.s>>34)&15)<freq Y0 d+grant+radiusW*Tf<=bump)Zd;Z4 Cy=[&]Y7 Y0 Tu>=N)Zd 0.;Zc V6[b]Lb;Zd Ch[x]+L9[y]-B8+(e Jm*Ja;}Vj opt=Xi{Cy(Vu-1,Qc),Cy(Vx,Vu),Cy(Qc-1,Jz)});grant=gateW*grant+grantW*opt;X8 d+grant>bump&&Y3,m)){Yp Hit{Zo Uf;Zc when;Za Wr;};Ze Hit table[32768];Zo Uf=(Zy[Vu]*509u+Zy[Qc])*509u+Zy[Vx];Uf=Uf*509u+Zy[Qc-1];Hit&e=table[(Uf*2654435761u)>>17]Zp e.Uf==Uf&&Vw-e.when<680&&Wr<e.Wr+.6/Ur)Zd;W5=Xq>=Te?layers:Pb(Lk(s,Hx,m,d+Wr,Lv,W5)
){++Vw Zp!Wy)Yj}Y4 e={Uf,Zc(Vw),Wr};}}Zp d+Wr+Zw*Tb<=0){rescue(0);Zf}Z4 U8=Vm x){Zd d+Wr<=Zw*x;}Xc Xp=Hx.Vk(s,m,Tb,U8)Zp Xp==Zn::X5||U8(Xp)Y0!Xw&&Xq>=pivot Yb z0=Zy[Vu],z1=Zy[Qc]Xc pay=Hx.U6?0:Hx.Xb[Vu]*Hx.Q8(z0,Vu+Jz-Qc)+Hx.Xb[Qc]*Hx.Q8(z1,Vu);rescue(Zw*(pay-Tb));}Zf X8!(Xw==2?fourPrec(Jn:Xw?K1(Jn:Y3,m))Y0!Xw&&Zc(Va.s>>50&15)<liftR&&lift(s,m,Hx,Wr,Lv,Va)){Vw++Zp!Wy)Yj}Zf X8!Xw)turn(s,Hx,m,Xp);Y4{Vo;Hx.Tc(s,m,Xp);}}Y4{if(d<0&&d+(Hw)<=0 Ts!Q6(Jn)Zf Vo;}Vw++Zp!Wy&&(d>0||H6||Z3!=Uk)&&H8<=B)Yj}clearWave();Tj();Yj Wq=0;}Ze uint16_t J9 By;Vg Vl=0;Yd buildNetEdges(Y0!Hi){Vl=0;Zd;}U3)memset(J9[i],0,sizeof(uint16_t)*N)Y1 r=0;r<Hi;++r){Zh X3*Qs=net.p[r];Yk+1<Hl)J9[Qs[k]][Qs[Wz]++;}Vl=Hi;}Lm Ka Y7 Y0 Tu<0||a>=N||b>=N||!Vl)Zd Ba;Zd Y2 Uk,Za(J9[a][b])/Vl);}Yp Band{using U64=Zu;Yp Kl{U64 a,b;Kl operator&(Kl x Jk{a&x.a,b&x.b};}Kl operator|(Kl x Jk{a|x.a,b|x.b};}Yu mark(Bw){Pn|=W9(k&63);}Yu del(Bw){Pn&=~(W9(k&63))Wn Wt(Jk a?Xo(a):64+Xo(b)Wn pop(Y0 a Yb i=Xo(a);a&=a-1;Zd i Wn i=Xo(b)+64;b&=b-1;Zd i;}Yr has(Bw Jk(Pn>>(k&63))&1 Wn Yv(Jk Bq(a)+Bq(b);}operator Yr(Jk a||b;}};Ze Kl Y8(Zc i){Zd{i<64?(W9 i)-1:He,i<=64?0ULL:(W9(i-64))-1};}Ze V3 M=128,H=1<<16,W=1024,K=24;Yp Job{Zc at,to,early,late,Q9,X0,Wo,Z2;ll o,p;Kl V9,pref;Pc Line{Kl rem,due;Zc tm,X0;Zo hash;Za Xj;Pc Ed{Za raw,f;Zo code;Zc src;J8 Kb;Pc Back{J8 father,Kb;}Xc Yy=244,degree=15,Js=112,cap=6;Za W6=1.;Za fee=0.188,noise=.044,alpha0=.24,disp=.12;Zc cutbin[W*(K+8)]Vj margin=.11,bins=126;Za noise0[4096]Vj wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Yg={}Xc tries=5,land=2;Za breadth=1.04,capRange=.6,wide=1.4;Ho>select(B4 Yb n=Y2{N,126,Js/2+Zt(Js)}Hy Qd>=chance Yb Xy=Zt(N-n+1)Zp Zt(5)Ll)Xy=Zt(2)?0:N-n;Wc(brk,N,1);Zd{Xy,Xy+n}Wn Yv=Y2 land,(n+10)/11)Vj K8=Uq,cash Yg,Kk Yg;Zc Kq Yg,C5[2]Xc X1=N,Xe Qo i=1;i<N;i Jx a=Pl,b=Ut]Vj ev=B6-Kv(W0;cash[i]=(ev-grip*(Ch[a]+L9[b]))/K8+mix*(Vl?Ka(W0:U9.strength(W0);Kq[i-1]=i;}cash[0]=.5;Za g=1.e6;Zc Wt=Zt(N),Xv=Zt(N)Y1 r=0;r<tries;r Jx i=1+Zt(H0),a=Pl Xc num=Y2 J6[a],14)Zp!num Xu u=X4[a][Zt(num)]Xc j=Kn Zp!j||abs(j-i)<n/6||abs(j-i)>capRange*N Uh b=cash[i]+cash[j]+(Ch[a]+L9[u]-sv(a,u)*Z5+Kv(a,u))/K8;if(b<g)Wt=i,Xv=j,g=b;}C5[0]=Wt;C5[1]=Xv;Za fuzz=wobble*(.5+Qd)Vj w=wide*Y2 N,Xi n,Zc(n*(1+Qd))))Y1 i=1;i<N;++i Yb d=N;Xg<Yv;j++)d=Y2 d,abs(i-C5[j]))Vj z=(d*Yv-.42*n)/w;Za near=z;Kk[i]=near+breadth*cash[i]-fuzz*Bl[X9 Vn];brk[i-1]=0;}J7(Kq,Kq+n-1,Kq+H0,[&]J0 Kk[a]<Kk[b];});Yk<n-1;k Jx i=Kq[k];X1=Y2 i,X1);Xe=Xi i,Xe);brk[i-1]=1;}X1=C9,X1-1);Xe=Y2 N,Xe+1)Zp X1<n/6)X1=Pb(N-Xe<n/6)Xe=N;Zd{X1,Xe}Wn K9=0,tab[H]={},loc[H],own Yg,Jd[M],Um;Zo Uf[M]Vj Xj[M][M],share[M],Q5[M],Wi,K8;ll po[M],pp[M]Xc pi[M];Job Kb[M];Ed C0[W*(K+8)];Line Xz[W],after[W];Back route[M][W];Band(){RNG gen(212733)Zj Z4&x:Uf)x=gen.Yt();}Za w Y7)Zh{Zi e=B7;Zd(e&Xm*Wi-(e Jm*Ja;}Yu prepare(B4,Zc l,Zc r,Yr T1){K8=Uq;Wi=Z5*Jq;Zc m=0;Wc(own,N,-1)Y1 i=l;i<r;Yb j=Hh;Y6 j<r&&!brk[j-1])++j;Job&z=Kb[m++];z.at=i;z.to=j;i=j;}Um=m;if(T1)Td(Kb,Kb+m);po[0]=pp[0]=pi[0]=0;Ya<m;i++H7&z=Kb[i]Xc a=z.at,b=z.to;Zc low=0,K7=N;Wm Jh=Xx;own[u]=i;low=Xi low,Ke-k+a);K7=Y2 K7,Qi-k+a);}z.Wo=b-a;z.early=T1?r-K7-z.Wo:low-l;z.late=T1?r-low-z.Wo:K7-l;z.o=Up;z.p=Uw Zp T1)Qg(z.o,z.p);z.Q9=Zy[T1?b-1:a];z.X0=Zy[T1?a:b-1];po[Hh]=po[i]+z.o;pp[Hh]=pp[i]+z.p;pi[Hh]=pi[i]+z.Wo;Jd[i]=i;}sort(Jd,Jd+m,Lx){Zd Kb[i].late<Kb[j].late;});Ya<m;i++)Kb[Jd[i]].Z2=i;Zc Vt=l?Zy[l-1]:N,Yt=r<N?Zy[r]:N;Kb[m].X0=T1?Yt:Vt;Kb[m].Q9=T1?Vt:Yt;Z4 arc=[&]J0 T1?w(b,a):w(W0;}Y1 Ud<=m;a
++Jh=Kb[a].X0,b=a==m?0:a+1,v=Kb[b].Q9;Za z=arc(Kf;Q5[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(T1?L9[u]-Ch[v]:Ch[u]-L9[v]))+alpha0*(T1?L9[u]:Ch[u]));}Ya<=m;i++){Job&d=Kb[i];d.pref={};d.V9={}Zp i<m)Ua=d.at;k<d.to;k Jx v=Xx Y1 a:(T1?Kx[v]:Cm)Lq own[a]>=0&&own[a]!=i)d.V9.mark(own[a]);}Za Qf[K]Xc nn=0,ind[K]Xc k=i==m?0:Hh;Xg<=m;j++Qb Vk=arc(d.X0,Kb[j].Q9)-Q5[j]+share[j?j-1:m]-share[i];Xj[W2=Vk/K8;if(Vl&&j!=m&&j!=i&&j!=k Qb ns=T1?Ka(Kb[j].Q9,d.X0):Ka(d.X0,Kb[j].Q9)Zp ns>0.01)Vk+=0.12*K8*ns;X8 j==m||j==i||j==k Uh z=Vk-disp*K8*(.014*abs(pi[k]-pi[j])+.2*Y2 4,Xi{0,Kb[j].early-pi[k],pi[k]-Kb[j].late}))Hy nn==degree&&Qf[nn-1]>=z Xu t=Y2 nn,degree-1);Y6 t&&Qf[Pk<z)Qf[t]=Qf[Pk,ind[t]=ind[Pk,--t;Qf[t]=z;ind[t]=j;nn=Y2 nn+1,degree);}Xg<nn;j++)d.pref.mark(ind[j]);}}Yu scan(Zk,X6,Zc l,Zc r,Yr T1,Za Th){prepare(s,Va,l,r,T1)Xc m=Um;Line*x=Xz,*y=after;x[0]={Y8(m),Y8(m),0,m,0,0}Xc n=1,Z0=-1,ix=Tp K7=1.e-12,low=-1.;Zc owner=0,id0=-1;Za ev=fee*K8*(.4+1.2*Qd),eta=noise*K8*1.7*Qd Vj inv=W6*Xn/K8;ev/=K8;eta/=K8;Ya<4096;i++)noise0[i]=eta*Bl[X9 Vn];Yk<m&&n;k++Ps Zc num=0;K9++Xc C6[256]={}Vj floor=low-margin;Kl suffix={~Y8(k+1).a&Y8(m).a,~Y8(k+1).b&Y8(m).b}Y1 j=0;j<n;j++H7&t=x[j];Kl a=t.rem;Zc w=Jd[t.due.Wt()],expires=Kb[w].late,at=t.tm;if(expires<at Xu v=t.X0;Kl heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Xc gaps=heads.Yv();Kl Kr=(heads|Kb[v].pref)&a;Zc Bg=heads.Wt(Hy Bg+1<m&&a.has(Bg+1))Kr.mark(Bg+1)Zp expires==at)Kr={},Kr.mark(w);Y6 Kr Yb i=Kr.pop();Z4&z=Kb[i]Zp z.early>at||z.late<at||(i!=w&&expires<at+z.Wo)||(z.V9&a)Xu g=gaps+Zc(i&&a.has(i-1))+Zc(a.has(Hh))-Pd(g>cap)Zf ll C=Pb(i!=Bg){Kl b=a&Y8(i);Y6 b Jh=b.Wt()Xc e;if(u<64){U64 Q1=(~b.a)&(He<<u)Zp Q1){e=Xo(Q1);b.a&=(He<<e)Ls{e=64;b.a=0;}}Y4{U64 Q1=(~b.b)&(He<<(u-64));e=64+Xo(Q1);b.b&=(He<<(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Za d=t.Xj+Xj[v][i]-C*inv;Kl tail=a;tail.del(i)Zp tail.a==suffix.a&&tail.b==suffix.b Qb Xa=d+Xj[i][Wz Zp Xa>K7)K7=Xa,Z0=k,owner=j,id0=i;}Zo h=t.hash^Uf[i]Xc b=(h+Uf[i]*13585u)Hz;Za fit=d-ev*g+noise0[X9&4095]Zp fit<floor&&n>Yy/2&&h!=0 Xu e;if(tab[b]==K9&&C0[loc[b]].code==h&&C0[loc[b]].Kb==i){e=loc[b]Zp d<=C0[e].raw)Zf C6[cutbin[e]]--Ls tab[b]=K9,loc[b]=e=num++Xc bin=84+Zc(Vz(fit-low)*bins,-84.,171.));C6[bin]++;cutbin[e]=bin;C0[e]={d,fit,h,j,(J8)i};}}Zc cap=Yy,Ha=255;Y6 Ha>0&&cap>C6[Ha])cap-=C6[Ha--]Zp num>=Yy)low+=(Ha-84)/bins;Y4 low=Xi-2.5,low-.2);n Qo Ud<num&&n<Yy;a Jx b=cutbin[a]Zp b<Ha||(b==Ha&&--cap<0)Xu j=n++;Z4&c=C0[a]Xc i=c.Kb;Z4&z=Kb[i];Z4&t=y[j];t=x[c.src];route[k][j]={(J8)c.src,(J8)i};t.Xj=c.raw;t.rem.del(i);t.due.del(z.Z2);t.tm+=z.Wo;t.X0=i;t.hash=c.code;}Qg(x,y);X8 Z0>=0 Yb ids[M];ids[Z0]=id0;ix=owner;Ua=Z0-1;k>=0;k--H7 z=route[k][ix];ids[k]=z.Kb;ix=z.father;}Z4 p=Zy;Zc a=T1?r-pi[Z0+1]:l;Yk<=Z0;k++H7&z=Kb[ids[T1?Z0-k:k]]Y1 j=z.at;j<z.to;j++)p[a++]=Zy[j];X8!X2(p))Zd;if(Ux>B)W6=Y2 32.,W6*1.35);Y4{W6=Xi 1.,W6*.91)Zp scoreF(p)>s.F()+1.e-12)s.Wu p),Yj}}}Yu apply(Zk,X6,Za Th){Y6 Zv<Th H7[l,r]=select(s,Va)Xc a=r-l;scan(s,Va,l,l+a,Zt(2),Th);}}};Yd polish(Zk,Ln){Z7>firstSucc(N),lastPred(N);Yr Hb=Km Y6 Hb&&Zv<Z2){Hb=Zr Zb Ud<N&&Zv<Z2;a++)Zb Wo=1;Wo<=4;Wo++)Zb dir=0;dir<2;dir++)Zb d=1;d<N;d++){V1 m;Xw=Pb(dir==0){Tv=a+Wo;Vx=Qc+d-1 Ls{Qc=a;Vx=a+Wo-1;Vu=a-d;X8 Vu<0||Vx>=N||Qc>Vx)Xf V5 Zp Ue,1)>Wf&&Q6(Jn){Vo;Hb=Km}X8 Pf)Xf U3 Yb fs=N,lp=-1;Bv:Kx[Ut]])fs=Y2 fs,Vy)Y1 u:V9[Ut]])lp=Xi lp,Kn);firstSucc[i]=fs;lastPred[i]=lp;}Zb Ud+2<N&&Zv<Z2;++a Yb x=Zy[a],cMax=Y2{H0,hi[x],firstSucc
[a]-1})Y1 c=a+2;c<=cMax;++c Yb y=Zy[c]Zp lo[y]>a||lastPred[c]>=a)Zf V1 m{};Xw=1;Tv=-1;Vx=c;deltaSwap(Jn Zp Ue,1)>Wf&&L8(Jn){Vo;Hb=Km Xf}}}}Yj}Yd Qj(Zq&W7,Qw&Wg){Zq W8;W8.Wu Wg);Yr improves=W7.Xa>B?W8.Xa<W7.Xa:W8.Xa<=B&&W8.F()>W7.F()+Wf;if(improves&&X2(Wg)){W7=Lr(W8);Yq(W7);}Cj mergeChains(Zk,X6,Zc X1,Zc Xe,Za Hc){Yp Chain{Z7>jobs,required;Zg<ll>Wa{0};}Un[2];Z7>color(N,-1),Qf(N,0)Xc Xk=0;Ub run=1+Zt(6)Y1 k=X1;k<Xe;Yb Th=Y2 Xe,k+1+Zt(run))Zj;k<Th;++k C8=Xx;Chain&c=Un[Xk];color[v]=Xk;c Qa.Ku;Qf[v]=Zc(c Qa Yl);c.Wa.Zm c.Wa.Hf+Jj);}Xk^=1;X8 Tw.Xs)Zd;Zb d=0;d<2;++d)Bv:Un[d]Qa Yb Br Qo u:Cm Lq color[u]==1-d)Br=Xi Br,Qf[u]);Un[d].required.Zm Br);}Ub n0=Un[0]Qa Yl,n1=Tw Yl,Tl=2*(n1+1);Vh Xl=-1e100;B1>dp((n0+1)*Tl,Xl);Zg<Zo char>Qu(dp Yl,0);Ub Vt=Ui(X1-1),after=Ui(Xe);Vh gainWeight=Qp+s.G);Z4 arc=Vm u,W1 gainWeight*sv(Kf Uv(Kf;};dp[0]=dp[1]=0;Ya<=n0;++i)Xg<=n1;++j Yb Wb=i*Tl+2*j,k=X1+i+j;if(dp[Wb]==Xl&&dp[Wb+1]==Xl Xu prev0=i?Un[0]Qa[i-1]:Vt,prev1=j?Tw[j-1]:Vt;ll Cf=L0+Yn[X1]+Un[0].Wa[i]+Un[1].Wa[j]Y1 d=0;d<2;++d Yb h=d?j:i,other=d?i:j;Zh Chain&c=Un[d]Zp h==Zc(c Qa Yl)||c.required[h]>other Xu v=c Qa[h]Zp k<V4||k>Vr Uh f0=dp[Wb]+arc(prev0,v),f1=dp[Wb+1]+arc(prev1,v)Xc dest=d?Wb+3:Wb+Tl;dp[Lp=Xi f0,f1)-Hc*Za(Cf*Uc)/B;Qu[Lp=f1>f0;}}Zc i=n0,j=n1,off=i*Tl+2*j;Zc d=dp[off+1]+arc(Tw.Hf,after)>dp[off]+arc(Un[0]Qa.Hf,after);Z7>p=Zy;Ua=Xe-1;k>=X1;--k Yb Jb=Qu[i*Tl+2*j+d];Hk=d?Tw[--j]:Un[0]Qa[--i];d=Jb;}Qj(s,p);Cj Hd(Zk,X6,Zc Yy,Zc maxRun,Za Hc,Ln){Yp Unit{Zc Bs,end,Bt,latest;ll Wa,Z3;};Zg<Unit>Um;Z7>owner(N)V8 Yb b=Y2 N,a+1+Zt(maxRun));Unit u{a,b,0,N,Up,Uw}Y1 h=a;h<b;++h C8=Zy[h];owner[v]=Um Yl;u.Bt=Xi u.Bt,V4-(h-a));u.latest=Y2 u.latest,Vr-(h-a));}Um.Zm u);a=b;}Ub n=Um Yl;Yy=Y2 Yy,n);Ub masks=1<<(Yy-1),Js=2*Yy,Ws=masks*Js;Vh Xl=-1e100;Z7>needed(n*Yy,0)Y1 Xz=0;Xz<n;++Xz)Zb t=0;t<Yy&&Xz+t<n;++t){Zh Unit&u=Um[Xz+t]Y1 h=u.Bs;h<u.end;++h)Zb p:V9[Zy[h]]Yb idx=owner[p]Zp idx>=Xz&&idx!=Xz+t)needed[Xz*Yy+t]|=1<<(idx-Xz);}}Vh Wi=Qp+s.G);B1>link(n*(4*Yy+1))Y1 Ud<n;++a)Zb b=C9,a-2*Yy);b<Y2 n,a+2*Yy+1);++b Yb x=Zy[Um[a].end-1],y=Zy[Um[b].Bs];link[a*(4*Yy+1)+2*Yy+b-a]=Wi*sv(x,y)Uv(x,y);}B1>dp(Ws,Xl),Yt(Ws);Zg<Zo J8>back((n+1)*Ws);Z7>Yv(masks),advance(1<<Yy)Y1 m=1;m<masks;++m)Yv[m]=Yv[m>>1]+(m&1)Y1 m=1;m<(1<<Yy);++m)advance[m]=(m&1)?1+advance[m>>1]:0;dp[Yy-1]Qo Je=0;Je<n;++Je Y0(Je&7)Ll&&Pf)Zd;fill(Yt.Ym,Yt.Qk,Xl)Y1 m=0;m<masks;++m Yb Xz=Je-Yv[m]Zp Xz<0||Xz>=n Xu Jf=m<<Pd(n-Xz<Yy&&(Jf>>(n-Xz))Xu Qr=Um[Xz].Bs;ll Cf=L0+Yn[Qr]Y1 Q1=Jf;Q1;Q1&=Q1-1){Zh Z4&u=Um[Xz+Us(Q1)];Qr+=u.end-u.Bs;Cf+=u.Wa Wn Ju=((1<<Y2 Yy,n-Xz))-1)&~Jf Zj;Ju;Ju&=Ju-1 Yb t=Us(Ju),b=Xz+t Zp(needed[Xz*Yy+t]&~Jf)||Qr<Um[b].Bt||Qr>Um[b].latest Xu combined=Jf|(1<<t),Jc=advance[combined],dest=(combined>>(Jc+1))*Js+Yy+t-Jc;Za Z0=Xl;Zc Q5 Qo z=0;z<Js;++z Qb Kk=dp[m*Js+z]Zp Kk==Xl Xu a=Xz+z-Yy;if(a>=0)Kk+=link[a*(4*Yy+1)+2*Yy+b-a]Zp Kk>Z0){Z0=Kk;Q5=m*Js+z;}X8 Z0==Xl)Zf Z0-=Hc*Za(Cf*Um[b].Z3)/B;if(Z0>Yt[Lp){Yt[Lp=Z0;back[(Je+1)*Ws+Lp=Q5;}}}dp.Qg(Yt)Wn z=max_element(dp.Ym,dp.Ym+Js)-dp.Ym Zp dp[z]==Xl)Zd;Z7>p(N)Xc end=N;Zb Je=n;Je>0;--Je Yb Xz=Je-Yv[z/Js],idx=Xz+z%Js-Yy;Zh Z4&u=Um[idx];end-=u.end-u.Bs;Bh(Lu+u.Bs,Lu+u.end,p.Ym+end);z=back[Je*Ws+z];}Qj(s,p);Cj exactBudget(Zk Y0 N>18||H8<=B)Zd;Ub Bo=1<<N;Zg<ll>Cf(Bo,L0),Z0(Bo,B+1);Zg<Zo char>Qu(Bo);Z7>Br(N,0);Ww)Zb p:Cm)Br[v]|=1<<p;Z0[0]Qo Vp=0;Vp<Bo;++Vp Y0 Vp)Cf[Vp]=Cf[Vp&(Vp-1)]+O[Us(Vp)]Zp Z0[Vp]>B Xu Qr=C7(Vp)Y1 X1=(Bo-1)^Vp;X1;X1&=X1-1 C8=Us(X1)Zp(Br[v]&~Vp)||Qr<V4
||Qr>Vr)Zf ll Xa=Z0[Vp]+Cf[Vp]*Uc+Jj*POUT[v]Xc dest=Vp|(1<<v)Zp Xa<Z0[Lp){Z0[Lp=Xa;Qu[Lp=v;}}X8 Z0.Hf<=B){Z7>p(N)Xc Vp=Bo-1;Ua=H0;k>=0;--k){Hk=Qu[Vp];Vp^=1<<Hk;}s.Wu p);Yj}}Jg smallSearch(Zk,Ln){Z7>Wg(N),Br(N);Ww)Qz)Br[v]|=1<<u;Zo visits=0;Yr stopped=Zr Z4 dfs=[&](Z4&&self,Bw,Zc Vp,ll Cf,ll Xa,Za g,Za e)->Yu{if((++visits&4095)Ll&&Pf)stopped=Km if(stopped||Xa>B)Zd;if(k==N Qb f=logq(g)-Za(Xa)/B-0.002*e;if(f>U5){s.Wu Wg);Yj}Zd;}Ww Lq!(Vp&(1<<v))&&Vr<k)Zd;Ww Y0(Vp&(1<<v))||(Br[v]&~Vp)||V4>k Xu X0=k?Wg[Pj:-1;Wg[k]=v;self(self,k+1,Vp|(1<<v),Cf+Jj,Xa+Uc*Cf+POUT[v]*Jj,g+sv(Ph,e+rv(Ph);}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;Cj exactWindowDP(Zk,Ln Y0 Pf)Zd;Zg<Z7>>C(N+1);Zg<ll>forcedO(N+1,L0)Xc maxC=0;Yk<=Hl){Ww Y0 Vr<k)forcedO[k]+=Jj;Vi V4<k&&Vr>=k)C[k].Ku;}maxC=Xi maxC,Wl C[k]Yl)Zp maxC>20)Zd;}Zg<Z7>>bitOf(N+1,Z7>(N,-1));Yk<=Hl)Zb Hp<Wl C[k]Yl;++b)Hn[C[k][b]]=b;Z4 solveLinear=[&]Ck Wi,Za Z3)->Z7>{Yp St{Zi Vp;X3 X0;Za Kk;Zc Qu;};Zg<Zg<pair<X3,X3>>>K6(N+1);Zg<Zg<St>>lay(2);lay[0].Zm{0u,-1,Ba,-1});V3 HSIZE=1<<20,MAX_ST=24000;Zg<Zu>hkey(HSIZE,He);Z7>hval(HSIZE,-1),Tm;Tm.reserve(16384);Yk<Hl Y0(k&7)Ll&&Pf)Zd{}Xc Bu=0,Jv=-1;Z7>elig;Ww)if(V4<=k&&Vr>=k){elig.Ku Zp Vr==k Y0 Hn[v]>=0)Bu|=1<<Hn[v];Y4 Jv=v;}}Zc szK=Wl C[k]Yl,nextBit[22]Y1 Hp<szK;++b)nextBit[b]=bitOf[Wz[C[k][b]];Yp EI{Zc v,ob,nb;Zi preq;};Zg<EI>einf;Bv:elig){Yr blk=Zr Zi preq Qo u:Cm Y0 Qi<k Xu bu=Hn[u]Zp bu>=0)preq|=1u<<bu;Y4{blk=Km Xf}X8!blk)einf.Zm{v,Hn[v],bitOf[Wz[v],preq});}Z4&curL=lay[k&1];Z4&Jw=lay[!(k&1)];Jw.clear()Y1 Qr:Tm){hkey[Qr]=He;hval[Qr]=-1;}Tm.clear()Y1 si=0;si<Wl curL Yl;++si){Zh St&st=curL[si];Zi missM=Kt Bu&~st.Vp;Zc nMiss=C7(missM)+(Jv>=0?1:0)Zp nMiss>1)Zf ll Cf=forcedO[k];Zi mm=st.Vp,proj=0;Y6 mm Yb b=Us(mm);mm&=mm-1;Cf+=O[C[k][b]]Xc nb=nextBit[b]Zp nb>=0)proj|=1u<<nb;}for(Zh Z4&ei:einf C8=ei.v;if(ei.ob>=0&&((st.Vp>>ei.ob)&1u)Ts nMiss==1 Y0 Jv>=0 Y0 v!=Jv)Zf}Vi ei.ob<0||!((missM>>ei.ob)&1u))Zf X8(ei.preq&~st.Vp)!=0)Zf Zi nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Vj lk=st.X0>=0?(Wi*sv(st.Ph Uv(st.Ph):Ba;Za nv=st.Kk+lk-Z3*Za(Cf*Uc+Jj*POUT[v])*Xn;Zu Uf=((Zu)nm<<10)|(Zu)(v+1)Xc h=Ji Uf*0x9e3779b97f4a7c15ULL)>>(64-20));Y6 hkey[h]!=He&&hkey[h]!=Uf)h=(h+1)&(HSIZE-1)Zp hkey[h]==He){hkey[h]=Uf;hval[h]=Wl Jw Yl;Tm.Zm h);Jw.Zm{nm,(X3)v,nv,si})Ls{Zc ix=hval[h]Zp nv>Jw[ix].Kk){Jw[ix].Kk=nv;Jw[ix].Qu=si;}}}X8 Jw.Xs)Zd{}Zp Jw Yl>MAX_ST){J7(Jw.Ym,Jw.Ym+MAX_ST,Jw.Qk,[](Zh St&a,Zh St&b){Zd a.Kk>b.Kk;});Jw.U4(MAX_ST);}K6[Wz.reserve(Jw Yl)Zj Z4&v:Jw)K6[Wz.emplace_back(v.X0,v.Qu);}Z4&fin=lay[N&1]Zp fin.Xs)Zd{}Xc bi Qo i=1;i<Wl fin Yl;++i)if(fin[i].Kk>fin[bi].Kk)bi=i;Z7>ord(N)Xc ci=bi;Ua=N;k>=1;--k){ord[Pj=K6[k][ci].Wt;ci=K6[k][ci].Xv;}Zd ord;}Vj Z3=Uk;Zb it=0;it<5&&Zv<Z2;++it Qb Wi=Qp+(U1?s.G:K3.G));Z4 p=solveLinear(Wi,Z3)Zp p.Xs)Xf ll c=Ux Vj prevBest=U5;Qj(s,p)Zp c>B)Z3=Y2 1e6,Z3*2.5+0.5);Vi Z3>Uk)Z3=Xi Uk,0.5*(Uk+Z3));Vi it>=1&&fabs(U5-prevBest)<Wf)Xf}}Zc main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Vh TL=atof(envs("ROUTE_TL","4.75"));RNG Va(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);readAll();N Pg;L0=Xt;B=Xt;Qv.U4(N);O.U4(N);T8.U4(N);POUT.U4(N);T9=0;Vv){Qv[i]=readReal();O[i]=Xt;T8[i]=Xt;POUT[i]=Xt;T9+=Qv[i];Cx+=T8[i]*L0+O[i]*POUT[i];}SR.assign(Zx)N*N,0)Px]=Y2 Bz,100000u)Px]|=Y2 Bz,1000u)<<17;Zc M Pg;Kx.Wx,{});V9.Wx,{})Y1 e=0;e<M;e++Jh Pg-1,v Pg-1;Kx[u].Ku;Cm.Zm u);}lo.U4(N);hi.U4(N);Vv){lo[i]Pg-1;hi[i]Pg-1;}U=T9+100.0*(H0);Xn=
Uk/Ck)B;Pa;Vv)Cb}Vj maxRowS Qo Ud<N;a++Qb m Qo Hp<N;b++)m=Xi m,sv(W0);maxRowS+=m;}L7=Xi Uk,T9+0.7*maxRowS);toll=.15;slotPrices();K2(Uk/L7);Uy;Cp>Q3;Z7>edf=Ks[](Zc,W1 Vs(v);}Hy edf.Xs||!X2(edf)){V0 none(N,0);edf.clear();edfFrom(none,0,&edf);}Pi"edf",edf}Hy N>1)Pi"sidney",Q2(sidneyOrder(Y2 TL*0.14,Zv+0.55)))}Hy N>1)Pi"nn",Ks[](Zc X0,W1 X0<0?1e-9*Vs(v):wEdge(Ph;})})Vj Qt=Pb(N>1&&N<=600)Pi"cc",Q2(cycleCoverPath(Qt))}Hy N>10)jointSeeds(Q3,Va,TL*0.13);Zq Jl;Yr have=Zr Za bestSeedF=-Z8;ll Wd=numeric_limits<ll>::Xi)Zj Z4&[name,p]:Q3 Y0!X2(p))Zf ll c=Ux Vj f=scoreF(p);Yr better=!have||(c<=B&&(Wd>B||f>bestSeedF))||(c>B&&Wd>B&&c<Wd)Zp better){Jl.Wu p);have=Km bestSeedF=f;Wd=c;}X8!have Y0!X2(edf))Zd 1;Jl.Wu edf);}Yq(Jl);Yr exact=N<=10&&smallSearch(Jl,TL*0.8)Zp N>=2&&!exact){exactBudget(Jl);exactWindowDP(Jl,Y2 TL*0.25,Zv+0.45)Hy Jl.Xa>B){Hd(Jl,Va,7,1,1e10,TL*0.2)Y1 Jp=0;Jp<8&&Jl.Xa>B&&Zv<TL*0.18;++Jp)mergeChains(Jl,Va,0,N,1e6)Y1 restart=0;Jl.Xa>B&&Zv<TL*0.96;++restart){Zq Tn=Jl;if(restart%3==1){Zh Z4&p=Q3[Zt(Q3 Yl)].Xv;if(X2(p))Tn.Wu p);}budgetPhase(Tn,Va,Y2 TL*0.96,Zv+TL*0.065)Hy Tn.Xa<Jl.Xa)Jl=Lr(Tn)Zp Jl.Xa>B)Hd(Jl,Va,7,1+Zt(5),1e10,TL*0.96);}}Yq(Jl);{Zc mobility=0;U3)mobility+=hi[i]-lo[i]Vj cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;anneal(Jl,Va,TL*(N<50?.962:cutoff),.7);Jl=U1?Jl:K3;if(N>=50&&!U1 Qb tm=Zv Zp Hi)Cq.945,tm+TL*0.05));buildNetEdges()Vj preBF=U5;Ze Band w;w.apply(Jl,Va,TL*.98)Zp Hi&&U5>preBF+Wf&&Zv<TL*.990){Jl=K3;Cq.992,Zv+TL*0.015),C9,Hi-960));}}}Zq s=U1?Jl:K3;polish(s,TL*0.994)Zp!U1&&Zv<TL){s=K3;polish(s,TL);}}Qw&out=U1?Jl.p:K3.p;string buf Qe){buf+=to_string(out[Bb?H0-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;}
