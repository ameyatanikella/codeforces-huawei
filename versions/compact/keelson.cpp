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
#define Zr unsigned
#define Zs shortlist
#define Zt rng.range
#define Zu uint64_t
#define Zv pressure
#define Zw elapsed()
#define Zx (size_t
#define Zy range
#define Zz size_t
#define Z0 price
#define Z1 best
#define Z2 deadline
#define Z3 s.p
#define Z4 auto
#define Z5 s.pos
#define Z6 Ze inline
#define Z7 Zb i=0;i
#define Z8 Zg<Zc
#define Z9 numeric_limits<Za>::infinity()
#define Ya Zb v=0;v<N;
#define Yb ){Zc
#define Yc Zd Zp
#define Yd Ze void
#define Ye Zb u=0;u<N;u++)
#define Yf Zb u=0;u<N;u++
#define Yg [505]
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
#define Yz prefix
#define Y0 ;Zb
#define Y1 Zb k
#define Y2 min(
#define Y3 precedenceBlock(s
#define Y4 (Zc a,Zc b)
#define Y5 recent
#define Y6 while(
#define Y7 else
#define Y8 ){if(
#define Y9 cost
#define Xa distance
#define Xb sizeof(Zc)
#define Xc ;Zc
#define Xd weight
#define Xe IN[IP]>='0'&&IN[IP]<='9')
#define Xf right
#define Xg Zb j=0;j
#define Xh Yb a=m.a,b=m.b,c
#define Xi break;
#define Xj max(
#define Xk impossible
#define Xl 524287)
#define Xm INV_B
#define Xn __builtin_ctzll
#define Xo value
#define Xp diff
#define Xq fraction
#define Xr mainPass
#define Xs empty()
#define Xt readInt()
#define Xu )Zf Zc
#define Xv win.total
#define Xw second
#define Xx m.type
#define Xy Z3[k]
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
#define X9 rng.Yt()
#define Va rng
#define Vb Z7<N;i++
#define Vc frac
#define Vd iters
#define Ve }if(
#define Vf 131071)
#define Vg scale
#define Vh Ze Za
#define Vi Ze Zc
#define Vj Zh Za
#define Vk Y7 if(
#define Vl delta
#define Vm netEdgeTotal
#define Vn ;Za
#define Vo [&](Zc
#define Vp &65535
#define Vq applyMove(s,m)
#define Vr mask
#define Vs >>17)
#define Vt hi[v]
#define Vu smithRatio
#define Vv before
#define Vw Z5[v]
#define Vx clamp(
#define Vy Zg<char>
#define Vz coalFwd
#define V0 constexpr Zc
#define V1 m.c
#define V2 lo[v]
#define V3 x=Z3[a],y=Z3
#define V4 m.a
#define V5 Ya v++)if
#define V6 Y0 a=0;a<N;
#define V7 pred
#define V8 Move
#define V9 multiplier
#define Ua Zh Zc
#define Ub PIN[v]
#define Uc a=0;a
#define Ud deltaF(s,m
#define Ue (IN[IP++]-'0')
#define Uf )Zf Za
#define Ug s.at
#define Uh dGi;s.Ei+=m.dEi;s.syncGE(
#define Ui 1.0
#define Uj coalBwd
#define Uk units
#define Ul chain
#define Um Za Z0,Za Zv
#define Un Yn[b]-Yn[a]
#define Uo .001+38*Y2.01,Yh)
#define Up invT
#define Uq __builtin_ctz
#define Ur Z3[i
#define Us prepareIncoming()
#define Ut -0.002*rv
#define Uu Yx[b]-Yx[a]
#define Uv fullCost(p)
#define Uw accepted
#define Ux makeCandidates()
#define Uy r.Zy
#define Uz IN[IP]==
#define U0 BEST.p.Xs
#define U1 v:succ[u]
#define U2 Z7<N;++i
#define U3 resize
#define U4 BADN
#define U5 BEST_F
#define U6 freeAll
#define U7 reject
#define U8 memory0
#define U9 tokens
#define Wa offset
#define Wb fill_n
#define Wc bestSeedCost
#define Wd u][v]
#define We 1e-12
#define Wf order
#define Wg key
#define Wh total
#define Wi carry
#define Wj slope
#define Wk feasibleSamples
#define Wl Z6 Yq
#define Wm (Zc)
#define Wn Y1=a;k<b;k++
#define Wo init(
#define Wp ;}Zc
#define Wq deltaBlock(s,m)
#define Wr len
#define Ws depth
#define Wt cells
#define Wu first
#define Wv center
#define Ww >>32)
#define Wx Ya++v
#define Wy assign(N
#define Wz Zn::Xa
#define W0 k+1]
#define W1 a,b)
#define W2 s,m)
#define W3 Zc v){Zd
#define W4 i][j]
#define W5 Y9+=m.dC;s.Gi+=m.Uh)
#define W6 rebuild
#define W7 prevDepth
#define W8 costPrice
#define W9 incumbent
#define Qa candidate
#define Qb 1ULL<<
#define Qc .jobs
#define Qd Va.uni()
#define Qe ;Yk<N;k++
#define Qf rank
#define Qg swap
#define Qh ){Za
#define Qi hi[u]
#define Qj considerRoute
#define Qk end()
#define Ql Y5.Yv
#define Qm Ui/Xj Ui,Qsum
#define Qn memcpy
#define Qo pos
#define Qp row
#define Qq coverBound
#define Qr parent
#define Qs Zh Z8>
#define Qt ;memmove(p
#define Qu v=Y5.Yt[u]
#define Qw =0;Zb
#define Qx Zb u:V7[v]
#define Qy bits
#define Qz repairToward
#define Q0 seeds
#define Q1 alpha
#define Q2 prior
#define Q3 feasibleMove
#define Q4 altered
#define Q5 from
#define Q6 prev
#define Q7 strength
#define Q8 shift
#define Q9 dueOrder
#define Ja layer
#define Jb selected
#define Jc Ze Yq
#define Jd Yb u
#define Je m.dGi
#define Jf Zc((
#define Jg m.dEi
#define Jh m.b
#define Ji O[v]
#define Jj cur
#define Jk win
#define Jl >>19)
#define Jm alternatives(s);Ux;initQ(Zs);Us
#define Jn pass
#define Jo gap
#define Jp edgeScale
#define Jq coin
#define Jr span
#define Js nextMerge
#define Jt available
#define Ju mustFresh
#define Jv nxtL
#define Jw Z3.data()
#define Jx s,Va,m
#define Jy refreshValues(s);refreshBad(s)
#define Jz v=0;Y6 Xe v=v*10
#define J0 x=Z3[p1],y=Z3[p2
#define J1 Yi Xh=m.j,d=V1+1
#define J2 PREFN
#define J3 nth_element
#define J4 short
#define J5 netEdgeFreq
#define J6 netStrength
#define J7 job
#define J8 Ze Z8
#define J9 Zh Yi
#define Ka Zh{Zd
#define Kb lo[u]
#define Kc u,v)
#define Kd r.Yt()
#define Ke Zj Zz i=0;i
#define Kf cutoff=Xj 0.,ans.Wg-noise)-Wv
#define Kg ;Zh Zi M=0x1FFFFu;Je=Jf n1&M)
#define Kh 56&15)<activeP&&na)u=active[(
#define Ki .001
#define Kj val
#define Kk Mask
#define Kl true;
#define Km m.dC
#define Kn Z5[u]
#define Ko y==x||y==x+1)Yc
#define Kp Y4{Zd(a<0||b<0)
#define Kq changed
#define Kr .000002
#define Ks ranking
#define Kt choices
#define Ku scheduleBy(
#define Kv (Zi)
#define Kw Zm v)
#define Kx .002*rv
#define Ky Zk,Zn&w
#define Kz succ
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
#define Ha pivotRng
#define Hb unit
#define Hc generation
#define Hd minbin
#define He improved
#define Hf costWeight
#define Hg frontierSearch
#define Hh ++Yb
#define Hi ~0ULL
#define Hj back()
#define Hk template<class
#define Hl s.Y9
#define Hm net.n
#define Hn Xr&&Zs
#define Ho p[k]
#define Hp N;++k
#define Hq crossed[u]
#define Hr bitOf[k]
#define Hs pair<Zc,Zc
#define Ht b=0;b
#define Hu temp+(b-a)
#define Hv Yb p1=V4,p2=V1
#define Hw V8 m Zq!propose(Jx)Uf d=Ud
#define Hx Za)Gi*0.001;E=(Za)Ei*0.001
#define Hy ;Jg=Jf n1 Vs+(n2 Vs+(n3 Vs
#define Hz Jg+=Jf t Vs+(z Vs)-Jf l Vs
#define H0 Wi>=0?Wi:coins[X9&4095]/Up
#define H1 )Zq
#define H2 >>16
#define H3 N-1
#define H4 [i])
#define H5 (branch?Xw:Z1)
#define H6 seen
#define H7 soft
#define H8 0;Za
#define H9 ){Z4
#define La ]Zq v<0)Yc
#define Lb Yw,RNG&r,V8&m
#define Lc ;Zi e=Zl[x][y]
#define Ld J9 Xh=V1,lenA=b-a,lenB=c
#define Le j Hh w=Xj 0,Xj LOK[j]-sh
#define Lf ANC_W
#define Lg indeg
#define Lh place
#define Li fresh
#define Lj merit
#define Lk extension
#define Ll chainStep
#define Lm ==0
#define Ln Z6 Za
#define Lo Za Z2
#define Lp Yc Zc
#define Lq dest]
#define Lr )if(
#define Ls std::move
#define Lt ;}Y7
#define Lu refresh(s
#define Lv Z3.Ym
#define Lw Z0,Zv
#define Lx tableQ[u]
#define Ly Vo i,Zc j
#define Lz Zc(PIN H4,X5(lo H4,X5(hi H4
#define L1 -Jf o1 Vs+(o2 Vs+(o3 Vs
#define L2 Zq t>Z2)Xi Za Vc=(t-Xz)
#define L3 fullGEi(Z3,s.Gi,s.Ei);s
#define L4 PIN
#define L5 ANC_BS
#define L6 DESC_BS
#define L7 placed
#define L8 listSchedule
#define L9 QG_EST
#define Ta feasibleSwap
#define Tb bid
#define Tc gammaX
#define Td save
#define Te old
#define Tf update
#define Tg reverse
#define Th origin
#define Ti scal
#define Tj retried
#define Tk stop
#define Tl target
#define Tm closeWindows
#define Tn reflect
#define To stride
#define Tp touched
#define Tq attempt
#define Tr logq(G
#define Ts V1+1
#define Tt tax[Wd
#define Tu i+1
#define Tv Z5[BADA
#define Tw Jh-V4,y=Ts-Jh,t Yg Zq x
#define Tx minv[j]
#define Ty )Zf if(
#define Tz invQ[v]
#define T1 V4=a;Jh
#define T2 Ul[1]Qc
#define T3 V5(rem[v]
#define T4 w[Zx)a*n+nxt
#define T5 ;mx=Xj mx,w);sum+=w*Xd
#define T6 rev
#define T7 syncGE(
#define T8 -Yn
#define T9 p+x,Xb*y)
#define Ba s.W6(V4,V1);
#define Bb SR[Zx)a*N+b]
#define Bc Je+=Jf t&Vf+(z&Vf)-Jf
#define Bd Qsum
#define Be 0.0
#define Bf mirrored
#define Bg canBeAdj
#define Bh priority
#define Bi incoming
#define Bj smithWithin
#define Bk base
#define Bl copy
#define Bm trust
#define Bn cheapest
#define Bo crossVal
#define Bp shock
#define Bq timeoutR
#define Br bound
#define Bs size
#define Bt ratio
#define Bu __builtin_popcountll
#define Bv need
#define Bw begin
#define Bx earliest
#define By mustBitMask
#define Bz Zb v
#define B1 -Yx
#define B2 Yg Yg
#define B3 readMilli()
#define B4 Zg<Za
#define B5 0;Zc
#define B6 indexRows()
#define B7 Yw,X8
#define B8 BESTV[a]
#define B9 sv(W1*Yh
#define Ca Zl[a][b]
#define Cb (e&Xl*Ki*Yh
#define Cc w=0;w<W;w++
#define Cd data0[i]={Zc(O H4,Lz
#define Ce i=H3;i>=0;i--Jd=topo
#define Cf Ke<q Yl;i++)for(Z4&e
#define Cg t,Xb*x)Lt{Qn(t,T9 Qt
#define Ch ctx
#define Ci add
#define Cj res
#define Ck ans
#define Cl }Yd
#define Cm (Za
#define Cn ;Ve
#define Co skipWs()
#define Cp V7[v]
#define Cq &&Ql>=4
#define Cr (Vd&8191)Lm
#define Cs Zg<pair<string,Z8>>
#define Ct net.solve(Jj,Y2 TL*
#define Cu ++Jn){U2 Qh Z1=-1e6
#define Cv e.cap>We&&lvl[e.to]
#define Cw Jf o1&M)+(o2&M)+(o3
#define Cx Yc Xx=2;T1=b;V1=d-1
#define Cy ;Bc l&Vf+(h&Vf);Hz+
#define Cz Le,HIK[j]+sh))T5[j]
#define C0 anchorCost
#define C1 loss
#define C2 PREF
#define C3 pool
#define C4 seed
#define C5 bias
#define C6 estimateT0
#define C7 backup
#define C8 counts
#define C9 __builtin_popcount
#define Pa Yb v
#define Pb Zc k
#define Pc Xj 0
#define Pd propagateWindows()
#define Pe 0;if
#define Pf };Ys
#define Pg 1;if
#define Ph w.Yz
#define Pi Zw>=Z2
#define Pj =Wm Xt
#define Pk X1,v)
#define Pl Q0.Zm{
#define Pm k-1]
#define Pn t-1]
#define Po Ur-1]
#define Pp w.Vl(s
#define Pq (k<64?a:b)
#define Pr ready.push({Vt,v})
#define Ps *Xm,-0.5*Vg,2.0*Vg
#define Pt Y0 X3=0;X3<2;X3 Hh
#define Pu Y8!(k&3)&&Zw>Tk)Xi
#define Pv p=Jw+V4,x=Tw<y){Qn
#define Pw [i]-Cj[j]:Xd[W4-Tb
#define Px ;Zi l=sr(x,v),h=sr
#define Py ,z=sr(y,v)Cy(h Vs)
#define Pz Ke<Zx)N*N;i++)SR[i
Ys RNG{Zu s;explicit RNG(Zu x):s(x?x:88172645463325252ULL){}Zu Yt(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Za uni(){Zd(Yt()>>11)*(Ui/9007199254740992.0)Wp Zy(Zc n){Zd Wm(((Yt()Ww*(Zu)Kv n)Ww;}};Ze Zh char*envs(Zh char*k,Zh char*d){Zh char*v=getenv(k);Zd v?v:d;}Ze Vy IN;Ze Zz IP=0;Yd readAll(){IN.U3(1<<22);Zz Wr=0 Zj;;Y8 Wr==IN Yl)IN.U3(IN Yl*2);Zz r=fread(IN.data()+Wr,1,IN Yl-Wr,stdin)Zq r==0)Xi Wr+=r;}IN.U3(Wr);IN.Zm 0);Cl Co{Y6 IN[IP]&&(Uz' '||Uz'\n'||Uz'\r'||Uz'\t'||Uz'\v'||Uz'\f'))IP++;}Ze ll Xt{Co;ll Jz+Ue;Zd v;}Ze Zi B3{Co;Zi Jz+Kv Ue;v*=1000;if(Uz'.'){IP++;Zi Vg=100;Y6 Xe{v+=Vg*Kv Ue;Vg/=10;}}Zd v;}Vh readReal(){Co Vn Jz+Ue Zq Uz'.'){IP++Vn f=0.1;Y6 Xe{v+=Ue*f;f*=0.1;}}Zd v;}Vi N;Ze ll L0,B;Ze B4>Qv;Ze Zg<ll>O,L4,POUT;Ze Zg<Zi>SR;Ze Zg<Z8>>Kz,V7;J8>lo,hi;Vh Bd,U;Z6 Zi sr Kp?0u:Bb;}Ln sv Kp?Be:Cm)(Bb&0x1FFFFu)*0.001;}Ln rv Kp?Be:Cm)(Bb Vs*0.001;}Ln logq(Za G){Zd U==0?Be:log(Xj Bd+G,We));}Vh Xm=Ui;Ln dlogqFast(Za G,Za invQG,Za dG Y8 U==0)Zd Be;if(invQG>Ui||Bd+G+dG<Ui)Zd Tr+dG)-Tr)Vn x=dG*invQG;if(x>=0.05||x<=-0.05)Zd Tr+dG)-Tr);Zd x*(Ui-x*(0.5-x*(Ui/3.0-x*0.25)));}Ln fastAccept(Za z Qh zc=z>-20.0?z:-20.0;zc=zc<Be?zc:Be;int32_t Qy=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Qn(&r,&Qy,sizeof r)Vn v=z>-20.0?Cm)r:Be;Zd z>=Be?Ui:v;}Jc Bf;Ze ll C0;Ze ll fullCost(Qs&p){ll Ch=0,c=C0;Zb a:p){c+=L4[a]*Ch;Ch+=O[a];}Zd c;Cl fullGEi(Qs&p,ll&Gi,ll&Ei){Gi=Ei=0;Yk+1<N;k++){Zi v=SR[Zx)Ho*N+p[W0];Gi+=v&0x1FFFFu;Ei+=v>>17;}Cl fullGE(Qs&p,Za&G,Za&E){ll Gi,Ei;fullGEi(p,Gi,Ei);G=(Hx;}Vh scoreF(Qs&p Qh G,E;fullGE(p,G,E);Zd Tr)-Cm)Uv/Cm)B-0.002*E;}Jc X4(Qs&p Y8(Zc)p Yl!=N)Yc Z8>Qo(N,-1)Qe Y8 Ho<0||Ho>=N||Qo[Ho]!=-1)Yc Qo[Ho]=k;}Ye{if(Qo[u]<Kb||Qo[u]>Qi)Yc Zb U1)if(Qo[u]>=Qo[v])Yc}Yr}Ys Data{Zc o,p;X5 e,l;};Ze Data data0 Yg;J8>topo;Vi Lf=0;Ze Zg<Zu>L5,L6;Wl isAnc Y4{Zd(L5[Zx)a*Lf+(b>>6)]>>(b&63))&1ULL;}Wl hasInter Y4{Zh Zu*da=&L6[Zx)a*Lf],*ab=&L5[Zx)b*Lf]Y0 w=0;w<Lf;++w)if(da[w]&ab[w])Yr Yc}Wl Bg Y4{Zd a!=b&&!isAnc(W1&&Xj lo[a]+1,lo[b])<=Y2 hi[a]+1,hi[b])&&!hasInter(W1;Cl Pd{Z8>Lg(N,0);Ye Zb U1)Lg[v]++;topo.clear();Z8>st;Ye if(!Lg[u])st.Zm u);Y6!st.Xs Jd=st.Hj;st.pop_back();topo.Zm u)Y0 U1 Lr--Lg[v]Lm)st.Kw Wp W=(N+63)/64;Lf=W;Zg<Zu>desc(Zx)N*W,0),anc(Zx)N*W,0)Y0 Ce[i]Y0 U1){desc[Zx)u*W+v/64]|=Qb(v%64)Y0 Cc)desc[Zx)u*W+w]|=desc[Zx)v*W+w];}}Vb Pa=topo[i]Y0 u:Cp){anc[Zx)v*W+u/64]|=Qb(u%64)Y0 Cc)anc[Zx)v*W+w]|=anc[Zx)u*W+w];}}L5=anc;L6=desc;Z4 members=[&](Zh Zg<Zu>&bs,Zc u){Z8>out;Zb Cc){Zu x=bs[Zx)u*W+w];Y6 x Yb b=Xn(x);out.Zm w*64+b);x&=x-1;}}Zd out;}Y0 round=0;round<4;round++){Yq Kq=Zp Zb Ce[i];Z8>d=members(desc,u)Zq d.Xs)Zf Z8>hs;Bz:d)hs.Zm Vt);sort(hs.Ym,hs.Qk)Xc Z1=Qi Zj Zz k=0;k<hs Yl;k++)Z1=Y2 Z1,hs[k]-Wm(k+1)H1 Z1<Qi){Qi=Z1;Kq=Kl}}Vb Pa=topo[i];Z8>a=members(anc,v)Zq a.Xs)Zf Z8>ls;Zb u:a)ls.Zm Kb);sort(ls.rbegin(),ls.rend())Xc Z1=V2 Zj Zz k=0;k<ls Yl;k++)Z1=Xj Z1,ls[k]+Wm(k+1)H1 Z1>V2){V2=Z1;Kq=Kl}Ve!Kq)Xi}}Jc edfFrom(Zh Vy&L7,Zc Xz,Z8>*out=nullptr){Z8>Lg(N,0);Ye if(!L7[u])Zb U1)Lg[v]++;Zg<Z8>>bucket(N+1);priority_queue<Hs>,Zg<Hs>>,greater<Hs>>>ready;Z4 release=Vo v,Pb Y8 V2<=k)Pr;Y7 bucket[V2].Kw;};Ye if(!L7[u]&&Lg[u]Lm)release(u,Xz)Y0 k=Xz;k<N;k++){Bz:bucket[k])Pr;bucket[k].clear(H1 ready.Xs)Yc Z4[h,v]=ready.top();ready.pop(H1 h<k)Yc if(out)out->Kw Y0 w:Kz[v]Lr--Lg[w]Lm)release(w,k+1);}Yr}Hk Priority,class OnPick>J8>L8(Priority Bh,OnPick onPick){Z8>Bi(N),due(N),Wf;Vy L7(N);Wx){Bi[v]=Cp Yl;++due[Vt];}Yk<Hp Yb Yv=0,cut=k Zj;cut<N;++cut){Yv+=due[cut]Zq
Yv>=cut-k+1)Xi}Zc Z1=-1,X1=k?Wf.Hj:-1;Za Xo=-Z9;Wx Y8 L7[v]||Bi[v]||V2>k||Vt>cut||Vt<k Uf x=Bh(Pk Zq x>Xo){Z1=v;Xo=x;}Ve Z1<0)Zd{};Wf.Zm Z1);L7[Z1]=1;--due[hi[Z1]]Y0 v:Kz[Z1])--Bi[v];onPick(Z1);}Zd Wf;}J8>Ku Zh function<Za(Zc,Zc)>&Bh){Zd L8(Bh,[]Wm{});}J8>Qz(Qs&desired){Z8>Qf(N)Qe)Qf[desired[k]]=k;Zd Ku Vo,W3-Cm)Qf[v];});}Vh L9=Ui;Ln wEdge Y4{Zd sv(W1-0.002*L9*rv(W1;}Vh Vu(W3 Ji==0?1e18:Cm)Ub/Cm)Ji;}Ys Dinic{Ys E{Zc to;Za cap;Zc T6;};Zg<Zg<E>>g;Z8>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Yu Ci(Zc a,Zc b,Za c){g[a].Zm{b,c,Wm g[b]Yl});g[b].Zm{a,0,Wm g[a]Yl-1});}Yq bfs(Zc s,Zc t){fill(lvl.Ym,lvl.Qk,-1);lvl[s]=0;Z8>q{s}Cf:g[q[i]]Lr Cv<0){lvl[e.to]=lvl[q[i]]+1;q.Zm e.to);}Zd lvl[t]>=0;}Za dfs(Zc v,Zc t,Za f Y8 v==t)Zd f;Zb&i=it[v];i<Wm g[v]Yl;i++){E&e=g[v][i]Zq Cv==lvl[v]+1 Qh d=dfs(e.to,t,Y2 f,e.cap)H1 d>We){e.cap-=d;g[e.to][e.T6].cap+=d;Zd d;}}}Zd 0;}Za K0(Zc s,Zc t Qh f=0;Y6 bfs(s,t)){fill(it.Ym,it.Qk,0);Y6 Za d=dfs(s,t,1e300))f+=d;}Zd f;}Vy sourceSide(Zc s){Vy H6(g Yl,0);Z8>q{s};H6[s]=1 Cf:g[q[i]]Lr e.cap>We&&!H6[e.to]){H6[e.to]=1;q.Zm e.to);}Zd H6;}};J8>Bj(Zh Vy&inSet){Z8>X2(N,0);V5(inSet[v])Qx)if(inSet[u])X2[v]++;priority_queue<pair<Za,Zc>>pq;V5(inSet[v]&&!X2[v])pq.push({Vu(v),-v});Z8>out;Y6!pq.Xs Pa=-pq.top().Xw;pq.pop();out.Kw Y0 w:Kz[v]Lr inSet[w]&&--X2[w]Lm)pq.push({Vu(w),-w});}Zd out;}J8>sidneyOrder(Lo){Vy rem(N,1)Xc K1=N;Z8>out;Y6 K1>0&&Zw<Z2){Z8>avail;T3){Yq ok=Kl Qx)if(rem[u]){ok=Zp Xi}if(ok)avail.Kw Wp zero=-1;Bz:avail)if(Ji==0){zero=v;Xi}if(zero>=0){out.Zm zero);rem[zero]=0;K1--;Zf}Zc bestV=avail[0]Y0 v:avail)if(Vu(v)>Vu(bestV))bestV=v;Vy A(N,0);A[bestV]=1;Za K2=Vu(bestV),Vg=1;T3)Vg+=Ub+K2*Ji Y0 iter=0;iter<40;iter Hh s=N,t=N+1;Dinic d(N+2)Vn Qo=0;T3 Qh w=Ub-K2*Ji Zq w>0){d.Ci(s,v,w);Qo+=w;}Vk w<0)d.Ci(v,t,-w)Y0 u:Cp Lr rem[u])d.Ci(v,u,1e300);}Za f=d.K0(s,t)Zq Qo-f<=1e-9*Vg)Xi Vy X3=d.sourceSide(s),C(N,0)Vn sp=0,so=B5 cnt=0;T3&&X3[v]){C[v]=1;sp+=Ub;so+=Ji;cnt++Cn!cnt||so<=0)Xi Za nl=sp/so;if(nl<=K2*(1+We))Xi K2=nl;A=C;}Z8>part=Bj(A)Y0 v:part){out.Kw;rem[v]=0;K1--;}Ve K1>0)Bz:Bj(rem))out.Kw;Zd out;Cl jointSeeds(Cs>&Q0,X8,Lo){Zg<ll>extra(N*N),initial(N);Yo++u)Wx){ll inversion=Xj 0LL,Ji*L4[u]-O[u]*Ub);extra[u*N+v]=inversion;initial[v]+=inversion;}Vj prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zj Za Z0:prices Y8 Zw>Z2)Xi Z4 C1=initial;Z4 Xo=Vo X1,W3 wEdge(Pk/L9-Z0*Za(C1[v])/B+0.04*Qd/N;};Z4 picked=Vo u){Wx)C1[v]-=extra[u*N+v];};Z4 Wf=L8(Xo,picked)Zq X4(Wf))Pl"joint",Ls(Wf)});}}J8>assignment(Zh B4>&w,Zc n,Za sign){Vj INF=Z9;B4>u(n+1,0),v(n+1,0),minv(n+1);Z8>p(n+1,0),way(n+1,0);Vy used(n+1)Y0 i=1;i<=n;i++){p[0]=i;Zc j0=0;fill(minv.Ym,minv.Qk,INF);fill(used.Ym,used.Qk,0);do{used[j0]=1;Zc i0=p[j0],j1=H8 Vl=INF;Vj*Qp=&w[Zx)(i0-1)*n]Y0 j=1;j<=n;j++Lr!used[j]Qh Jj=sign*Qp[j-1]-u[i0]-v[j]Zq Jj<Tx){Tx=Jj;way[j]=j0;Ve Tx<Vl){Vl=Tx;j1=j;}}Xg<=n;j++Lr used[j]){u[p[j]]+=Vl;v[j]-=Vl Lt Tx-=Vl;j0=j1;}Y6 p[j0]!=0);do{Zc j1=way[j0];p[j0]=p[j1];j0=j1;}Y6 j0);}Zd p;}J8>cycleCoverPath(Za&Qq Yb n=N+1;Vj FORBID=-1e7;B4>w(Zx)n*n,FORBID)V6 a++)Zb Ht<N;b++Y8!Bg(W1)Zf w[Zx)a*n+b]=wEdge(W1;}Ya v++Y8 V2==0)w[Zx)N*n+v]=Pe(Vt==H3)w[Zx)v*n+N]=0;}Z4 p=assignment(w,n,-1);Z8>nxt(n)Y0 j=1;j<=n;j++)nxt[p[j]-1]=j-1;Qq Qw Uc<n;a++)Qq+=T4[a]];Z8>cyc(n,-1);Z4 label=[&](){fill(cyc.Ym,cyc.Qk,-1)Xc c Qw s=0;s<n;s++Lr cyc[s]<0 Yb x=s;Y6 cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;}Zd c;}Xc ncyc=label();Y6 ncyc>1 Qh Z1=-Z9;Zc ba=-1,bb=-1;Zb Uc<n;a++Qh wa=T4[a]]Y0 b=a+1;b<n;b++
Lr cyc[a]!=cyc[b]Qh g=T4[b]]+w[Zx)b*n+nxt[a]]-wa-w[Zx)b*n+nxt[b]]Zq g>Z1){Z1=g;ba=a;bb=b;}}}Qg(nxt[ba],nxt[bb]);ncyc=label();}Z8>path;Zb x=nxt[N];x!=N;x=nxt[x])path.Zm x);Zd path;}Ys Zo{Z8>p,Qo;Zg<ll>PO,PP;ll Y9=0,Gi=0,Ei=H8 G=0,E=0,invQG=Ui;Yu T7){G=(Hx;invQG=(Bd+G>=Ui)?(Ui/(Bd+G)):2.0;}Yu Wo Qs&perm){p=perm;Qo.Wy,0);PO.Wy+1,0);PP.Wy+1,0);W6(0,H3);Y9=Uv;fullGEi(p,Gi,Ei);T7);}Yu W6(Zc a,Zc c){Y1=a;k<=c;k++){Qo[Ho]=k;PO[W0=PO[k]+O[Ho];PP[W0=PP[k]+L4[Ho];}}Za F()Ka Tr)-Cm)Y9*Xm-0.002*E Wp at(Pb)Ka(k<0||k>=N)?-1:Ho;}Pf V8{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z6 Yu deltaBlock(Yw,V8&m Xh=V1;Zc pa=Ug(a-1),x1=Z3[a],xb=Z3[b-1],y1=Z3[b],yc=Z3[c],nc=Ug(c+1);Zi o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Kg+(n2&M)+(n3&M))-Cw&M))Hy)L1);ll OA=Un,PA=Uu,OB=Yn[c+1]T8[b],PB=Yx[c+1]B1[b];Km=OB*PA-OA*PB;}Wl precedenceBlock(Ld-b+Pg(lenA<=lenB){Wn)Zb y:Kz[Xy]Yb q=Z5[y]Zq q>=b&&q<=c)Yc}}Y7{Y1=b;k<=c;k++)Zb x:V7[Xy]Yb q=Z5[x]Zq q>=a&&q<b)Yc}}Yr}Wl feasibleBlock(Ld-b+1;Wn)if(k+lenB>hi[Xy])Yc Y1=b;k<=c;k++Lr k-lenA<lo[Xy])Yc Zd Y3,m);}Z6 Yu applyBlock(Yi Yb*Pv(t,p,Xb*x)Qt,T9;Qn(p+y,Cg+y,p,Xb*x);Qn(p,t,Xb*y);}Ba}Z6 Yu deltaSwap(Yw,V8&m Hv;Zc J0],a=Ug(p1-1),b=Z3[p1+1],c=Z3[p2-1],d=Ug(p2+1);Zi o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Kg+(n2&M)+(n3&M)+(n4&M))-Cw&M)+(o4&M))Hy+(n4 Vs)L1+(o4 Vs);ll OM=Yn[p2]T8[p1+1],PM=Yx[p2]B1[p1+1];Km=(O[y]-O[x])*PM+O[y]*L4[x]+OM*L4[x]-O[x]*L4[y]-OM*L4[y];}Wl K3(J9 Hv,J0]Y0 z:Kz[x]Yb q=Z5[z]Zq q>p1&&q<=p2)Yc}Zb z:V7[y]Yb q=Z5[z]Zq q>=p1&&q<p2)Yc}Yr}Wl Ta(J9 Hv,J0]Zq hi[x]<p2||lo[y]>p1)Yc Zd K3(W2;}Z6 Yu applySwap(Yi){Qg(Z3[V4],Z3[V1]);Ba}Z6 Zc pickDist(X8 Y8 N<=1)Zd 1;Zu r=X9;Zi hi32=Kv(r Ww,lo32=Kv r;Zc lim=(lo32<3435973837u)?Y2 H3,12):(H3);Zd 1+Wm(((Zu)hi32*Kv lim)Ww;}Ze Zg<Z8>>X6;J8>C2,J2;Vh Cj Yg,Tb Yg,Xd B2,Q1,bPrice,Tc;Vi Ws;Vh tax B2,toll;Ze ll prof B2;Vi lowP Yg,highP Yg;Yd slotPrices(){Yf Yb l=0,n=0;ll a Yg;V5(u!=v Y8 isAnc(Kc||Vt<=Kb)++l;Vk!isAnc(v,u)&&V2<Qi)a[n++]=Ji*L4[u]-O[u]*Ub;}sort(a,a+n);ll*p=prof[u];p[l]=0;Yk<n;++k)p[l+W0=p[l+k]+a[k]Xc x=lowP[u]=Xj l,Kb),y=highP[u]=Y2 l+n,Qi);ll Bk=*min_element(p+x,p+y+1)Y0 k=x;k<=y;k++)Ho-=Bk;}Ye Ya v Hh l=Xj lowP[u],lowP[v]-1),r=Y2 highP[u],highP[v]-1)Zq l>r){Tt=1e5;Zf}Z4 f=Vo k){Zd prof[u][k]+prof[v][W0;};Y6 l<r Yb m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Y7 r=m;}Tt=Xm*f(l);}Cl K4(Za t){Q1=.72;bPrice=.55;Tc=.48;Ws=4;Yo++u)Wx)Xd[Wd=Bg(Kc?sv(Kc*t-Kx(Kc-toll*Tt:-1e9;Zb Jn=0;Jn<Ws;Cu,Xw=Z1;Xg<N;++j Qh q=Jn%2?Xd[j]Pw[j]Zq q>Z1)Xw=Z1,Z1=q;Vk q>Xw)Xw=q;Ve Xw<-10)Xw=Z1<-10?0:Z1;Za&x=Jn%2?Tb[i]:Cj[i];x=.55*x+.45*(bPrice*Xw+(1-bPrice)*Z1);}}Cl alternatives(Yw){Zb Jn=0;Jn<2;Cu;Xg<N;++j Y8 Z5[Jn%2?i:j]==1+Z5[Jn%2?j:i]Uf q=Jn%2?Xd[j]Pw[j];Z1=Xj q,Z1)Cn Z1<-10 Uf&x=Jn%2?Tb[i]:Cj[i];x=(x+Z1)*.5;}}Cl Ux{X6.Wy,{})V6++a H9&Qp=X6[a]Y0 Ht<N;++b)if(Bg(W1)Qp.Zm b)Xc Yv=Y2 24,Zc(Qp Yl));partial_sort(Qp.Ym,Qp.Ym+Yv,Qp.Qk,Vo x,Zc y){Zd Xd[a][x]-Q1*Tb[x]>Xd[a][y]-Q1*Tb[y];});Qp.U3(Yv);}C2.assign(Zx)N*24,0);J2.Wy,0)V6++a){J2[a]=Wm X6[a]Yl;Bl(X6[a].Ym,X6[a].Qk,C2.Ym+Zx)a*24);}}Ys LinkHistory{Zc Yt Yg[16];Zr char C3 Yg[16][16],options Yg[16];Yu B6{Vb)Xg<Yv;j Hh n=0;Yk<Yv;k++Lr Yt[i][k]>=0&&Yt[i][k]!=Yt[W4)C3[W4[n++]=k;options[W4=n;}}Zc alternative(Zc i,Zc j,Zr C4 Yb n=options[W4;Zd n?C3[W4[(C4*n)>>8]:j Wp Yv=0,slot=0;Yu Td(Yw){U2)Yt[Ur]][slot]=Ug(Tu);slot=(slot+1)&15;Yv=Y2 Yv+1,16);B6;}};Ze LinkHistory Y5;Vi Vz Yg,Uj Yg;Vi Bm Yg,active
Yg,na;Vi rare,activeP;Vh conf,Q2;Yd updateCoalitions(B7 Y8 N<4)Zd;Vh ev Yg,tmp Yg;Z7+1<N;++i Yb a=Ur],b=Ur+1];ev[i]=B9 Ut(W1 Xc freq=0;Xg<Ql;j++)freq+=Y5.Yt[a][j]==b;Bm[a]=freq;ev[i]+=conf*(Ki+40*Yh)*freq/16.;tmp[i]=ev[i];}na=0;Bm[Z3.Hj]=0;Xg<N;j++Lr Bm[j]<rare)active[na++]=j;Zc qidx=((H3)*58)/100;J3(tmp,tmp+qidx,tmp+(H3))Vn thr=tmp[qidx]Xc Xz=0;U2 Y8 Tu==N||ev[i]<thr||i-Xz+1>=16||!Zt(16)){Y1=Xz;k<=i;++k){Vz[Xy]=i-k+1;Uj[Xy]=k-Xz+1;}Xz=Tu;}}}Vi BADA Yg,U4=0;Vh BESTV Yg;Yd refreshBad(Yw){Ze pair<Za,Zc>Wg Yg;Zc n=0;Yk+1<Hp Yb a=Xy,b=Z3[W0 Vn v=B9 Ut(W1;Wg[n++]={v-Xj v,B8)-Tc*Tb[b],a};}U4=Xj 1,Y2 n,N/10));J3(Wg,Wg+U4-1,Wg+n);Z7<U4;++i)BADA[i]=Wg[i].Xw;}Jc propose(B7,V8&m,Zr Zs=0){Zu r0=X9;Zi b0=Kv(r0 Ww,b1=Kv r0;if(N>=5&&b0<(Zs?3650722201u:2018634629u)Yb x=Wm(((Zu)b1*Kv N)Ww,y;{Ua xb=Tv[((b1 H2)*Kv U4)H2]],msk=-Wm((U4!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}Ua px=Z3[x];Zh Zi cs=Y2 Zs?Zs:24u,Kv J2[px]);Zu r1=X9 Xc prefDir=Pe(Zs Cq&&(r1 Ww<1073741824u Pa=Y5.Yt[px][Zt(Ql)La y=Vw;}Vk!cs||Kv(r1 Ww<687194767u)y=Wm(((Zu)Kv r1*Kv N)Ww;Y7{Zi k1=1u+Kv(((Zu)Kv r1*cs)Ww Xc entry=C2[Zx)px*24+Zt(Wm k1)];y=Z5[entry&0xFFFF];prefDir=entry H2;Ve Ko Zu r2=X9 Xc glim=(Zs||Kv(r2 Ww<2576980378u)?Y2 6,N):N;Zc Jo=1+Wm(((Zu)Kv r2*Kv glim)Ww;Zh Yq lt=x<y;Yq sd=(r2&1ULL)!=Pe(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zq Zs&&((r2>>42)&7ULL)<3ULL Yb clen=sd?Vz[Z3[y]]:Uj[px];Jo=clen Wp a1=sd?x+1:Pc,x-Jo+1),b1p=sd?y:x+1,c1=sd?Y2 H3,y+Jo-1):y-1;Zc b2=sd?Y2 x,y+Jo):Xj y+1,x-Jo+1);Xx=0;V4=lt?a1:y;Jh=lt?b1p:b2;V1=lt?c1:x;Wq;Yr}if(N>=3&&b1<1073741824u Yb p1=Zt(N),d=1+pickDist(Va),p2=p1+d;if(p2>=N)Yc Xx=1;V4=p1;V1=p2;Jh=-1;deltaSwap(W2;Yr}Zi rl=Kv(X9 Ww Xc Wr=1+(rl>=2362232013u)+(rl>=3435973837u)Zq rl>=3951369912u)Wr=4+Zt(5)Xc d=pickDist(Va),i=Zt(N);Zh Yq fw=(X9&1ULL)!=0;Xx=0;V4=fw?i:i-d;Jh=fw?i+Wr:i;V1=fw?i+Wr+d-1:i+Wr-Pg(V4<0||Jh<=V4||V1<Jh||V1>=N)Yc Wq;Yr}Wl four(B7,V8&m,Zc Yy,Zc C5){Zu r=X9 Xc x=Zt(N),y Zq(r&7)<2&&U4)x=Tv[Zt(U4)]]Xc u=Z3[x]Zq(r&24)&&J2[u])y=Z5[C2[24*u+Zt(1+Zt(Y2 12,J2[u])))]Vp];Vk(r&32)Cq Yb Qu[Zt(Ql)La y=Vw Lt y=Zt(N)Zq Ko Zc a=Y2 x+1,y),c=Xj x+1,y)Xc p=1+Zt(Yy),q=1+Zt(Yy)Zq(r&192)Lm)p=Vz[Z3[y]],q=Uj[u]Zq((r>>12)&15)<(Zr)C5)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q Lt b=a+p,d=c+q;if(a<0||b>=c||d>N)Cx;m.j=c;Z4 cross=Ly Yb x=Ug(i-1),y=Ug(j-1),v=Ug(i),w=Ug(j)Px(y,w),t=sr(x,w)Py;};cross(a,c);cross(b,d);Km=(Yn[d]T8[b])*(Yx[c]B1[a])-(Yx[d]B1[b])*(Yn[c]T8[a]);Yr}Wl fourPrec(Zh J1;Wn)Bz:Kz[Xy]Lr Vw>=b&&Vw<d)Yc Y1=c;k<d;k++)Bz:V7[Xy]Lr Vw>=b&&Vw<c)Yc Yr}Wl fourFeas(Zh J1;Wn)if(k+d-b>hi[Xy])Yc Y1=c;k<d;k++Lr k+a-c<lo[Xy])Lp step=d-c-(b-a)Zq step)Y1=b;k<c;k++Lr k+step<lo[Xy]||k+step>hi[Xy])Yc Zd fourPrec(W2;Cl fourApply(J1;Zc temp Yg;Z4 p=Jw;Bl(p+a,p+b,temp);Bl(p+c,p+d,Hu)Qt+a+(d-c),p+b,(c-b)*Xb);Bl(temp,Hu,p+d-(b-a));Bl(Hu,Hu+(d-c),p+a);s.W6(a,d-1);}Wl Q3(J9){Zd Xx==2?fourFeas(W2:Xx==0?feasibleBlock(W2:Ta(W2;}Z6 Yu applyMove(Yi Y8 Xx==2)fourApply(W2;Vk Xx==0)applyBlock(W2;Y7 applySwap(W2;s.W5;}Ln deltaF(J9,Zc phase,Za Z0=Ui Y8 phase==0)Zd-Cm)Km*Xm;Vj v=dlogqFast(s.G,Yh,Cm)Je*0.001)-Z0*Cm)Km*Xm-Cm)Jg*2e-6;Zd(Hl+Km>B&&Km>0)?-Z9:v;}Vh C6(B7,Zc phase Qh sum=B5 cnt Qw it=0;it<4000&&cnt<600;it++){Hw,phase)Zq d<0&&isfinite(d)){sum+=-d;cnt++;}}Zd cnt?(sum/cnt)/0.9:1e-6;}Ze Zo K5;Vh U5=-Z9;Jc Q4;Yd Yp(Yw Y8 Q4)Zd;if(Hl>B)Zd;Za f=s.F(H1 f>U5){U5=f;K5=s;}Cl budgetPhase(Zk,X8,Lo){Zo Bn=s;Za T0=C6(s,Va,0),T=T0,Up=Ui/T,Xz=Zw Zj long it=0;Hl>B;it++Y8(it&255)Lm Qh t=Zw L2/Xj 1e-9,
Z2-Xz);T=T0*pow(1e-4,Vc);Up=Ui/T;}Hw,0)Zq d<0&&Qd>=fastAccept(d*Up)Ty!Q3(W2)Zf Vq Zq Hl<Bn.Y9)Bn=s;}s=Ls(Bn);}Ys Zn{Ze V0 X7=1000000;Yq U6=Zp Zc Wh=0,Yz Yg={},D Yg,V9 Yg;alignas(32)X5 LOK[528],HIK[528],Xd[528];Yu adjust(Yw){Yk<Hp Yb&w=V9[Xy];w=Vx w+(D[k]?2:-1),4,20);}Wo s);Yk<Hp)Yz[W0=Yz[k]+D[k];Wh=Yz[N];}Vi Xa(Zc v,Pb){Zd Xj{0,V2-k,k-Vt});}Yu refresh(Yw,Pb Pa=Xy;LOK[k]=V2-k;HIK[k]=k-Vt;Xd[k]=V9[v];D[k]=Xd[k]*Xa(v,k);}Yu Wo Yw){Yk<Hp)Lu,k)Wp Vv(Zh V8&m)Ka Wh?Yz[Ts]-Yz[V4]:0;}Hk Reject>Yq run(Zc Q5,Zc to,Zc sh,Zc&Xp,Reject&U7)Zh{Zb j0=Q5;j0<=to;j0+=16 Yb mx=0,sum=Pe(j0+15<=to){Zb j=j0;j<j0+16;Cz;}}Y7{Zb j=j0;j<=to;Cz;}Ve mx>8)Yc Xp+=sum;if(U7(Xp))Yc}Yr}Hk Reject>Zc Vl(J9,Zc Te,Reject U7)Zh{if(U6)Zd 0;Ua a=V4,b=Jh,c=V1;if(Xx==2 Yb j=m.j,d=c+1,z=-Te Zq!run(a,b-1,d-b,z,U7)||!run(j,c,a-j,z,U7)||!run(b,j-1,d-j-b+a,z,U7))Zd X7;Zd z;Ve Xx Yb V3[c],u=Xa(x,c),v=Xa(y,a)Zq Xj Kc>8)Zd X7;Zd Xd[a]*u+Xd[c]*v-D[a]-D[c]Wp Xp=-Te;if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)Zd X7 Zq!run(a,b-1,c-b+1,Xp,U7)||!run(b,c,a-b,Xp,U7))Zd X7;Zd Xp;}Yu Tf(J9,Zc Xp Y8 U6)Zd;Ua was=Wh;Wh+=Xp;Ua a=V4,c=V1;if(Xx==1){Lu,a);Lu,c)Lt Y1=a;k<=c;++k)Lu,k)Zq Wh){Y1=was?a:0;k<=(was?c:H3);++k)Yz[W0=Yz[k]+D[k]Zq was&&Xp)Y1=c+2;k<=N;k++)Yz[k]+=Xp;}}};Vh rent;Ze Vj blend=0.253,alive=1.29,valuePrice=1.16;Ze Vj drop=2.4;Yd rerank(Yw,Zc u Yb i=Kn,Yv=H8 r=1./(Uo)Vn Wg[24],Vg=0.002+100.0*Yh;Zc*Qp=C2.data()+24*u;Bz:X6[u]Yb j=Vw,p=Ug(j-1)Vn join=sv(Kc*Yh Ut(Kc,lost=sv(p,v)*Yh Ut(p,v)Xc dv=Wz(v,i+(i<j)),du=Wz(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yn[j]T8[Tu],pm=Yx[j]B1[Tu];dCv=Ji*pm-Ub*om;dCu=om*L4[u]-pm*O[u]Lt{ll om1=Yn[Tu]T8[j+1],pm1=Yx[Tu]B1[j+1],om2=Yn[i]T8[j],pm2=Yx[i]B1[j];dCv=om1*Ub-pm1*Ji;dCu=O[u]*pm2-L4[u]*om2;}Za penV=Vg*Y2 0.5,0.06*dv)+Vx 0.65*Za(dCv)Ps)Vn penU=Vg*Y2 0.5,0.06*du)+Vx 0.65*Za(dCu)Ps)Xc entry=((penV<=penU?2:1)<<16)|v;Za forgone=p<0?0:lost-Cj[p]Vn Xo=join-rent*Tt-Tc*forgone-(1-Tc)*Tb[v]*Q1-Y2 penV,penU)-Vg*(0.25*abs(i-j)/N)Zq p>=0)Xo-=Q2*Vg*(Bm[p]/16.0)Zq v==X6[u].X0())Xo+=.35*Vg;Za z=join*r,reg=z-(Tb[v]+Cj[u])*r,di=abs(Tu-j),fee=r*Tt Vn pu=dCu*(r*Xm),pv=dCv*(r*Xm)Vn Lh=Vx Y2 pu+.1*du,pv+.1*dv),-1.,3.)Vn Jk=.29*Y2 8.,.2*Y2 du,dv))-.74*Y2 1.,.2*du)-.54*Y2 1.,.2*dv)Vn Li=1.9*z+3.02*reg-1.16*Xj 0.,reg)-1.18*forgone*r-1.37*Y2 1.,fee);Li+=Jk-.4*Y2 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X6[u].X0());Li-=alive*(p>=0?Bm[p]/16.:0.);Li-=valuePrice*(.39*Vx pu,-1.,3.)+.25*Vx pv,-1.,3.)-.24*Vx Y2 pu,pv),-1.,2.)+.71*Lh+.51*Vx Lh,0.,2.));Xo=(1.-blend)*Xo*(r*4.9)+blend*Li-drop*(Tu==j)Xc k=Yv++;Y6 k&&Wg[Pm<Xo){Wg[k]=Wg[Pm;Qp[k]=Qp[Pm;--k;}Wg[k]=Xo;Qp[k]=entry;}}Vh initialExtraPrice(Yw Qh sum=Be;Wx)sum+=abs(Za(Ji)*Yx[N]-Za(Ub)*Yn[N])*Xm;Zd Vx 0.003*N/(sum+0.1),0.45,4.0);}Vi tableQ Yg[32],slotsQ[25][32];Ze Zi Zl B2;Yd fillQ(Zc u,Zr sh Yb cs=Y2 sh,(Zr)J2[u]);Z7<32;++i Yb h=slotsQ[cs][i];Lx[i]=cs?C2[u*24+h]:u;}Cl initQ(Zr sh){Z7<=N;i++)Zl[i][N]=Zl[N][i]=0;Y1=1;k<=24;++k Qh prob=0,g=B5 j Qw i=1;i<=k;++i)g+=Ui/i;Z7<k;++i){prob+=g/k;g-=Ui/(Tu);Y6 j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Yo++u){fillQ(u,sh);Wx)Zl[Wd=(sr(Kc&Vf+((sr(Kc Vs<<19);}}Vi oldP=2,GAP=6,coalP=3;Wl quick(B7,V8&m){Zu r=X9 Xc u=Jf Zu(Zi(r))*N)Ww Zq Zc(r>>Kh(r H2 Vp)*na)H2];Vk(r&3)Lm&&U4)u=BADA[((r H2 Vp)*U4)H2]Xc id=0,x=Kn,e=Lx[(r>>35)&31]Xc v=e Vp;if(Jf r>>47)&7)<oldP Cq){id=((r>>56)*Ql)>>8;Qu[id]Zq v<0||Ug(x+1)==v){id=Y5.alternative(u,id,(r>>4)&255);Qu[id La}e=v Wp y=Vw Zq Ko Yq X2=x<y;Yq X3=((e H2)&&((r>>40)&3))?Yq(e Vs:Yq(r>>42&1)Xc Jo
=1+Jf(r>>50 Vp)*GAP)>>14)Zq Jf r>>43)&7)<coalP)Jo=X3?Vz[v]:Uj[u];{if(X3?(x+Zc(X2)<V2-8||x+Zc(X2)>Vt+8):(y-Zc(X2)<Kb-8||y-Zc(X2)>Qi+8))Yc Ve!(e H2)&&oldP>Zc(r>>47&7)Cq Yb ref=id;Jo=Pg(X3){Y6 y+Jo<N&&Y5.Yt[Z3[y+Jo-1]][ref]==Z3[y+Jo])++Jo Lt{Y6 x>=Jo&&Y5.Yt[Z3[x-Jo]][ref]==Z3[x+1-Jo])++Jo;}}Zc z=X3?y+Jo:x+1-Jo;Zc a=V4=X2?Y2 x+1,Pc,z)):y;Zc b=Jh=X2?(X3?y:x+1):Y2 x,Xj y+1,z))Xc c=X2?Xj y,Y2 N,z)):x+1;V1=c-1;Zc i=a?Z3[a-1]:N,j=Z3[b-1],k=Z3[c-1],A=Z3[a],D=Z3[b],C=c==N?N:Z3[c];Zi g=Zl[i][D]+Zl[j][C]+Zl[k][A],h=Zl[i][A]+Zl[j][D]+Zl[k][C];Je=Zc(g&Xl-Zc(h&Xl;Jg=Zc(g Jl-Zc(h Jl;Km=(Yn[c]T8[b])*(Uu)-(Yx[c]B1[b])*(Un);Yr}Vi crossed Yg[6],xc Yg,scan;Vh term,Jp;Ze X5 Lj B2;Z6 Zc Bo(Yw,Zc a,Zc c Jd=Z3[a-1],v=Z3[c-1],V3[c];Zd Lj[u][y]+Lj[v][x]-Lj[u][x]-Lj[v][y];Cl pairCuts(Yw,Zc u Yb a=Kn+1,n=0,k[6]Zq a<N)Zb z=0;z<J2[u];z Hh b=Z5[C2[24*u+z]Vp]Xc d=abs(b-a)Zq!b||d<2 Xu v=Z3[b-1],V3[b]Xc A=Wz(x,b)+Wz(y,a)Xc B=Wz(u,b-1)+Wz(v,a-1)Xc g=Bo(s,W1-Zc(term*28000*Cm(d)/N+.16*Y2 9,Y2 A,B)))H1 n>=6&&g<=k[5]Xu t=Y2 n,5);Y6 t&&k[Pn<g)k[t]=k[Pn,Hq[t]=Hq[Pn,--t;k[t]=g;Hq[t]=y;n=Y2 6,n+1);}xc[u]=n;}Wl braid(Lb,Zc Yy,Zc C5 Jd=Uy(N),x=Kn+1 Zq!xc[u]||x>=N)Lp y=Z5[Hq[Uy(1+Uy(xc[u]))]]Zq x>y)Qg(x,y)Zq!x||x+1>=y)Lp a=0,b=0,c=0,d=H8 Z1=-1e99;Xg<scan;j++){Zu w=Kd Xc i=1+Jf(w Ww*Yy)Ww Xc k=(w&15)<(Zr)C5?i:1+Jf(w>>8 Vp)*Yy)H2)Xc A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zq!A||A<0||B>=C||D>=N Xu f=w&16?Bo(s,A,C):Bo(s,B,D);ll Y9=(Yn[D]T8[B])*(Yx[C]B1[A])-(Yx[D]B1[B])*(Yn[C]T8[A])Vn q=f-Y9*Jp;if(q>Z1)Z1=q,a=A,b=B,c=C,d=D,Km=Y9;Ve!a)Cx;m.j=c;Z4 Ci=Ly Yb x=Po,y=Z3[j-1],v=Ur],w=Z3[j]Px(y,w),t=sr(x,w)Py;};Ci(a,c);Ci(b,d);Yr}Vh coins[4096];Vi multiK,nShift;Wl fan(Lb,Za Up,Za Z0,Za slack,Za&Wi){Zu a=Kd,b=Kd Xc u=Jf Zu(Zi(a))*N)Ww Zq Zc(a>>Kh(a H2 Vp)*na)H2];Vk!(a&3)&&U4)u=BADA[((a H2 Vp)*U4)H2]Xc i=Kn+1,e=Lx[a>>35&31],v=e Vp;if(Zc(a>>46&7)<oldP Cq){Qu[(a>>56)*Ql>>8 La e=v Wp j=Vw Zq i==j||i-1==j)Yc Yq X3=e H2&&(a>>40&3)?Yq(e Vs:Yq(a>>42&1)Zq X3?Wz(v,i-(i>j))>8:Wz(u,j-(i<=j))>8)Lp x=i==N?N:Ur],y=!j?N:Z3[j-1];ll q=Yn[j]T8[i],p=Yx[j]B1[i]Vn P=Xm*Z0*p,Q=Xm*Z0*q;Zc Jo=Zc(a>>43&7)<coalP?(X3?Vz[v]:Uj[u]):1+Jf(a>>50)*nShift)>>14)Xc mn=i<j?(X3?j+1:0):j+1,mx=i<j?(X3?N:i-1):i-Pg(mn>mx)Lp k=X3?Y2 mx,j+Jo):Xj mn,i-Jo);Zi l=Zl[Wd,h=Zl[u][x]+Zl[y][v];Vj Vg=Yh*Ki;Za th=1/Up,Z1=B5 kept=-1;Zb t=0;t<multiK;t Hh w=k+(X3?t:-t)Zq w>mx||w<mn)w=X3?mn+t-1:mx-t+Pg(w<mn||w>mx)Xi Zc o=w?Z3[w-1]:N,d=w<N?Z3[w]:N;Zi ge=l+Zl[y][d]+Zl[o][x],Te=h+Zl[o][d]Xc dg=Zc(ge&Xl-Zc(Te&Xl,dr=Zc(ge Jl-Zc(Te Jl Vn Jq=coins[b&4095]*th;Za z=slack+dg*Vg-dr*2e-6-(Yn[w]T8 H4*P+(Yx[w]B1 H4*Q+Jq;if(z>Z1){Z1=z;Wi=Jq;kept=w;Je=dg;Jg=dr;Xi}b>>=12;Ve kept<0)Yc k=kept;V4=Y2{i,j,k});V1=Xj{i,j,k})-1;Jh=i+j+k-V4-V1-1;Km=(Yn[k]T8 H4*p-(Yx[k]B1 H4*q;Yr}Vi maxBlock,extendC;Jc lift(Yi,Zn&w,Za Jq,Um,RNG&r Xh=Ts;Yq Xf=b-a<c-b;if(Y2 b-a,c-b)>4||c-a<3)Yc Zu keep[8]={};Z4&Qp=Xf?L6:L5;Z4 Ci=Vo v H9*p=&Qp[Lf*v]Y0 z=0;z<Lf;z++)keep[z]|=p[z];}Xc l=Xf?b:a,h=Xf?c:b;Y1=Xf?a:b;k<(Xf?b:c);k++)Ci(Xy)Xc p Yg,t Yg,n=0,f=0;Yq spread=extendC&&Uy(16)<extendC;Zc Q6=-1;Zb d=0;d<h-l;d Hh k=Xf?l+d:h-d-1,x=Xy;Yq force=keep[x>>6]>>(x&63)&1 Zq!force&&spread&&k==Q6){force=Kl Ci(x)Cn force Y8 n>=maxBlock)Yc t[n++]=x;if(spread&&((Xf?Vz[x]:Uj[x])>1))Q6=k+(Xf?1:-1)Lt p[a+f++]=x;Ve!n||!f)Yc if(Xf){Bl(Lv+a,Lv+b,p+a+f);Bl(t,t+n,p+c-n)Lt{Tg(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Bl(Lv+b,Lv+c,p+a+n)Wp dg=0,de=0,Vl=-w.Vv(m),u=Ug(a-1),v=u;ll po=Yn[a],dc Qw i=a;i<=c;i Hh x
=i==c?Ug(c):p[i],y=Ug(i);Zi j=sr(u,x),k=sr(v,y);dg+=Zc(j&Vf-Zc(k&Vf;de+=Zc(j Vs-Zc(k Vs;u=x;v=y;if(i==c)Xi Zc d=Wz(x,i)Zq d>8)Yc Vl+=d*w.V9[x];dc+=(po-Yn[Z5[x]])*L4[x];po+=O[x]Cn Hl+dc>B||dg*Ki*Yh-de*2e-6-Z0*dc*Xm+Jq<=Zv*Vl)Yc Bl(p+a,p+c,Lv+a);s.W6(a,c-1);Hl+=dc;s.Gi+=dg;s.Ei+=de;s.T7);w.Tf(s,m,Vl);Yr}Vh Bp[65536],therm,baseNoise;Vi lenG,keepG;Jc heatBath(Lb,Za Up,Um,Za&Wi Yb a=(U4&&Uy(4)Lm)?(Tv[Uy(U4)]]+1)%N:Uy(N)Xc Wr=Y2 N-a,Uy(16)<keepG?Vz[Z3[a]]:1+Uy(lenG))Xc b=a+Wr,V3[b-1],lo0=0,hi0=N-Wr;Zb i=a;i<b;i++Jd=Ur];lo0=Xj lo0,Kb-i+a);hi0=Y2 hi0,Qi-i+a)Y0 v:V7[u]Lr Vw<a)lo0=Xj lo0,Vw+1)Y0 U1)if(Vw>=b)hi0=Y2 hi0,Vw-Wr)Cn lo0>hi0)Lp l=Ug(a-1),h=Ug(b);Z4 Xo=Ly){Zi z=sr(i,j);Zd Zc(z&Vf*Yh*Ki-Zc(z Vs*2.e-6;}Vn Q1=Z0*Xm*(Uu),beta0=Z0*Xm*(Un)Vn c0=Xo(l,x)+Xo(y,h)-Xo(l,h)-Q1*Yn[a]+beta0*Yx[a];Zr Vr=Kd Vp;Za T=therm/Up,ss=B5 Qo=-1;Za Z1=c0+T*baseNoise*Bp[Kd Vp]-Y2 2.e-3,Zv*8)Y0 k=lo0;k<=hi0+Wr;k++Y8(k>=a&&k<=b)||(k<a?k:k-Wr)<lo0||(k<a?k:k-Wr)>hi0 Xu i=Ug(k-1),j=Ug(k)Vn z=Xo(i,x)+Xo(y,j)-Xo(i,j)-Q1*Yn[k]+beta0*Yx[k]Vn nx=Bp[(Vr+k)Vp]*T;if(z+nx>Z1)Z1=z+nx,Qo=k,ss=nx;Ve Qo<0)Yc V4=Y2 a,Qo);V1=Xj b,Qo)-1;Jh=Qo<a?a:b;Wq;Wi=Xj 0.,ss);Yr}Vi invK,invQ Yg[12],nr Yg;Yd Us{Ya v Hh n=H8 Qf[12];Ye{if(Xd[Wd<-1e6 Uf x=Xd[Wd-Q1*Cj[u]Xc t=Y2 11,n)Zq n==12&&x<=Qf[11])Zf Y6 t&&x>Qf[Pn)Qf[t]=Qf[Pn,Tz[t]=Tz[Pn,t--;Qf[t]=x;Tz[t]=u;n=Y2 12,n+1);}nr[v]=n;}}Vi layers;Vh Th,Lk,recovery;Vh weightR,limitR,pruneR,Ti;Ze array<ll,3>oldKey[24];Vi W7;Vi tick,Bq;Vh caution;Vi dead B2;Vi nextK,stepK;Z6 Yu turn(Ky,Zh V8&m,Zc Xp Y8 w.U6){Vq;Zd Wp*Pv(t,p,Xb*x)Qt,T9;Qn(p+y,Cg+y,p,Xb*x);Qn(p,t,Xb*y)Wp was=w.Wh;w.Wh+=Xp;Zc Xz=was?Ph[V4]:0;ll o=Yn[V4],r=Yx[V4]Y0 k=V4;k<=V1;k Hh v=Xy;Z4&z=data0[v];Vw=k;Yn[W0=o+=z.o;Yx[W0=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Xd[k]=w.V9[v];w.D[k]=b*Pc,Xj l,h));Ph[W0=Xz+=w.D[k]Cn w.Wh Y8!was)fill(Ph+1,Ph+V4+1,0)Zq!was)fill(Ph+V1+2,Ph+N+1,Xz);Vk Xp)Y1=V1+2;k<=N;k++)Ph[k]+=Xp;}s.W5;}Jc Tj;Jc Ll(Ky,Zh V8&m,Za room,Um,Zc Ws Y8 Ws==W7)Tj=Zp Zc Te=w.Vv(m);oldKey[Ws]={Hl,s.Gi,s.Ei};Z4 no=[]Wm{Yc}Xc v=Pp,m,Te,no)Zq v==w.X7)Yc turn(s,w,m,v);room-=v*Zv;Zc cuts[3]={V4,V4+Ts-Jh,Ts}Xc g=-1;Za low=1e5;Y1:cuts)if(k&&k<N Yb x=Z3[Pm,y=Xy Lc Vn z=Cb-.002*((e Jl*Ki)-Cj[x]-Tb[y]Zq z<low)g=k,low=z;Ve g>0 Jd=Z3[g-1],v=Z3[g]Xc limit=Y2 J2[u],stepK)Xc n=Y2 invK,nr[v])Vn Z1=Ws?-Lk:0.,remain=H8 Br=Ws?-Lk-limitR*Ti:0.;Za ceiling=Ws?pruneR*Ti:0.;V8 more,C7;Zc arg1=N,arg2=N;Zh Yq branch=Ws&&!Tj;Za Xw=Z1,K6=0.;Zc Jr=limit+n;Zc trials=Jr?nextK:B5 z0=0,Wr=1;Zc a0=Z3[g-1],b0=Z3[g];Zi Te=Zl[a0][b0]Y0 t=0;t<trials;t+=2 Yb z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;Zc i=g,j=g;if(z<limit)j=Z5[C2[u*24+z]Vp];Y7 i=Z5[Tz[z-limit]]+1;Zc Jo=Wr Zq++z0==Jr)z0=0,++Wr;if(i==j||i==j+1 Xu a=Y2 i,j),b=Xj i,j)Xc xi=i==g?a0:Po,yi=i==g?b0:i==N?N:Ur],xj=j==g?a0:j?Z3[j-1]:N,yj=j==g?b0:Z3[j];Zi one=Zl[xi][yj],two=Te+(i==g?Zl[xj][yj]:Zl[xi][yi]);ll po=Yn[i],pp=Yx[i],O2=Yn[j]-po,P2=Yx[j]-pp;Zc k0=i>j?Xj a+1,b-Jo):Pc,a-Jo),k1=i>j?Y2 b-1,a+Jo):Y2 N,b+Jo)Pt k=X3?k1:k0;if(k==a||k==b)Zf V8 h;Zc L=h.a=Y2 a,k),D=Xj b,k),C=h.b=a+b+k-L-D;h.c=D-Pg(L==V4&&D-1==V1&&C==cuts[1]Ty!w.U6&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8)Xu xk=k?Z3[Pm:N,yk=k<N?Xy:N;Zi A=one+Zl[xj][yk]+Zl[xk][yi],Z=two+Zl[xk][yk];h.dGi=Zc(A&Xl-Zc(Z&Xl;h.dEi=Zc(A Jl-Zc(Z Jl;h.dC=(Yn[k]-po)*P2-(Yx[k]-pp)*O2;Za rem=room+h.dGi*Ki*Yh-Kr*h.dEi-h.dC*Z0*Xm;Zc d=w.Vv(h)Zq rem+Zv*d<=Br Xu p=Pp,h,d,Vo z){Zd rem<=Zv*z+Br;}H1 p==w.X7||rem<=Zv*p+Br Uf Kj=room+deltaF(s,h,1,Z0)Vn K7
=Kj-Zv*p;if(K7<=Br)Zf array<ll,3>Wg{Hl+h.dC,s.Gi+h.dGi,s.Ei+h.dEi}Xc ix=Ws;Y6 ix<=W7&&oldKey[ix]!=Wg)ix++Zq ix<=W7 Ty K7>0 Y8!Y3,h))Zf turn(s,w,h,p);Yr}{Z4 weak=Vo x,Zc y Y8 x==N||y==N)Zd 0.;Za q=Cj[x]+Tb[y]Lc;Zd q-Cb+.002*((e Jl*Ki);}Vn opt=Xj{weak(xi,yj),weak(xj,yk),weak(xk,yi)});K7+=Y2 ceiling,weightR*opt)Zq K7<=H5 Xu x=Z3[L],y=Z3[D-1]Zq tick-dead[x][y]<Bq)K7-=caution*Ti;if(K7<=H5||!Y3,h)Ty K7>Z1 Y8 branch)C7=more,Xw=Z1,K6=remain;Z1=K7;more=h;remain=Kj;arg1=x;arg2=y;}Vk h.a!=more.a||h.b!=more.b||h.c!=more.c){C7=h;Xw=K7;K6=Kj;}Br=Xj Br,H5-ceiling);}}Ve more.b Y8 Ll(s,w,more,remain,Lw,Ws-1))Yr dead[arg1][arg2]=tick;if(C7.b&&!Tj){Tj=Kl if(Ll(s,w,C7,K6,Lw,Ws-1))Yr}}}V8 inv;inv.a=V4;inv.c=V1;inv.b=cuts[1];inv.dC=-Km;inv.dGi=-Je;inv.dEi=-Jg;turn(s,w,inv,-v);Yc}Ys Survival{Zc H6=0,n Yg,X1 Yg;Yu Tf(Yw){++H6 Qe Jd=Xy,v=Ug(k+1)Zq n[u]&&X1[u]==v)n[u]++;Y7 n[u]=1,X1[u]=v;}}Za Q7 Y4 Ka n[a]&&X1[a]==b?Y2 1.,Za(n[a])/Xj H6,1)):0.;}}U8;Ys Trellis{using U64=Zu;Ze V0 M=3841,H=8192,K=12288,J=4096;Ys Arc{J4 v,Q6;Pf Front{Zc tail,Yt;Za score;Pf Set{U64 Wg;Zc head;ll U9;U64 sig;Pf Map{Set Wt[M+1]Xc Yv=B5 Qp[H]={};X5 Wu[4][J],Yt[4][M+1];Yu Wo){Yv=0;memset(Qp,0,sizeof(Qp));memset(Wu,0,sizeof Wu)Wp slot(U64 x){Zr g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Y6 Qp[g]&&Wt[Qp[g]].Wg!=x)g=(g+1)&(H-1);Zd g Wp Ci(U64 x,U64 sig=0 Yb&i=Qp[slot(x)]Zq!i){i=++Yv;Wt[i]={x,-1,0,sig}Y0 Ht<4;b++H9&w=Wu[b][(sig>>(b*12))&(J-1)];Yt[b][i]=w;w=i;}}Zd i;}}tables[2];Front line[2][K];Arc choice Yg[K];X5 p[M]Yg;U64 Wg[512],Qy[M],tag Yg,K8[M]Xc n=B5 Bs=3840;Za Xz=0.283,Yt=Xz;Trellis(){RNG r(93979)Y0 z=0;z<512;z++){Wg[z]=(Kd&~511ull)|z;if(z<505)tag[z]=Kd&~(U64(J-1)<<((z&3)*12));}}Yu Td(Yw,Za Vc Y8 Vc<Yt||n>=Bs||n>=M-1)Zd;copy_n(Jw,N,p[n++]);Yt+=(.985-Xz)/Bs;}Yu solve(Zk,Za Tk,Zc Wa=0,Za Z0=1.){copy_n(Jw,N,p[n])Xc r=n+1-Wa;Wb(Qy,r,0);Wb(K8,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->Wo);x->Wt[x->Ci(0)].head=0;u[0]={N,-1,0}Vn Wj=Yh*Ki;Za Z1=We;Zc end=-1,idx=-1;Za Wi=0;Z4 w=[&]Y4{Zi h=Ca;Zd(h&Xl*Wj-(h Jl*Kr;}Xc by[M]Qe Pu y->Wo)Y0 j=0;j<r;j Hh v=p[j+Wa][k];Qy[j]^=Wg[v];K8[j]^=tag[v];by[j]=y->Ci(Qy[j],K8[j])Wp q=B5 ref=Xy,Q2=k?Z3[Pm:N;Wi+=w(Q2,ref)T8[k]*L4[ref]*Xm*Z0;Zb h=1;h<=x->Yv;h++){Set&Q5=x->Wt[h]Zq Q5.head<0)Zf Zb Ht<4;b++)Zb t=y->Wu[b][(Q5.sig>>(12*b))&(J-1)];t;t=y->Yt[b][t]){U64 Xp=Q5.Wg^y->Wt[t].Wg;Zc z=Xp&511 Zq(z&3)!=b||z>=N||Xp!=Wg[z]||lo[z]>k||hi[z]<k Uf Kj=-1e30;Zc arg Qw i=Q5.head;i>=0;i=u[i].Yt Qh f=u[i].score+w(u[i].tail,z)Zq f>Kj)Kj=f,arg=i;}Kj-=Q5.U9*L4[z]*Xm*Z0;Set&to=y->Wt[t];to.U9=Q5.U9+O[z]Zq q>=K)Zf choice[k][q]={(J4)z,(J4)arg};v[q]={z,to.head,Kj};to.head=q;if(t==by[r-1]Yb X1=k+1<N?Z3[W0:N;Za f=Kj-Wi+w(z,X1)-w(ref,X1)Zq f>Z1)Z1=f,end=k,idx=q;}++q;}Ve!q)Xi Qg(Kc;Qg(x,y)Cn end<0)Zd;Z4 Ck=Z3;Y1=end;k>=0;k--H9 a=choice[k][idx];idx=a.Q6;Ck[k]=a.v;Ve X4(Ck)&&scoreF(Ck)>s.F()+We Y8 fullCost(Ck)<=B)s.Wo Ck),Yj Vk Z0<2.5&&Zw<Tk)solve(s,Tk,Wa,Z0==1.?1.5:2.5);}}};Ze Trellis net;Ys Flow{Zu known Yg[8]={};X5 Q6 Yg={},Lh Yg={}Xc periods=H8 turn=1.,nov=1.,response=1.,switched=-1.;Yu observe(Yw,Za Xq Yb dif=0,Ci=0,dist=0 Qe Jd=Xy,v=k==H3?N:Z3[W0;Zu&Qp=known[u][v/64],h=Qb(v&63);dif+=v!=Q6[u];Ci+=!(Qp&h);Qp|=h;dist+=Y2 12,abs(Lh[u]-k));Lh[u]=k;Q6[u]=v;Ve++periods==1)Zd;Za z=dif+.03*N;turn+=.2*Cm(dif)/N-turn);nov+=.2*(Ci/z-nov)Vn movement=Vx dist/(9.*z)-(1.23-.46*Xq),-.55,.55);response=exp(0.5625*movement)Vn detect=nov;if(switched<0&&Xq<Th&&Xq>=.18&&detect<0.07){switched=Xq;Th
=Xq;}}}K0;Ys Pivot{Zc mode=1,extent=12,outer=5;Zc every=2048,C5=5;Za heat=.35,Xz=.28;Ys Option{ll Y9;Za Wg;Zc cut,K7,risk,Xp;Pf List{Option a[16]Xc n,edge;Yu put(Option q Yb j=n++;Y6 j&&a[j-1].Wg<q.Wg)a[j]=a[j-1],--j;a[j]=q;}Pf Pick{V8 m;Zc mid=0,Xp=H8 Xo=0,Wg=0;};Vh jitter(Za amp,Zr C4,Zc u,W3 amp*Bp[((C4^Zr(u*509+v))*0x9e3779b9u)H2];}Yq choose(Yw,Zh Zn&w,Zc h,Um,Za Jq,Za scatter,Zr C4,Pick&Ck){List X2[41],Xf[41]Xc sizes[2]={};Vj Wj=Yh*Ki;Zh Yq clean=Bd+s.G>=1.;Ua f=Z3[h-1],t=Z3[h];Zr Bk=Zl[f][t]Pt n=X3?N-h:h;Z4 groups=X3?Xf:X2;Zb Q8=0;Q8<=Y2 n-1,extent);Q8 Hh i=X3?h+Q8:h-Q8;Zc u=X3?Ur]:Po Zq Wz(u,h-1+X3)>8||(!Q8&&mode==2))Zf Z4&q=groups[sizes[X3]];q.n=0;q.edge=u Zq!Q8)q.put({0,0,h,0,0,0});Y7 Zb Wr=1;Wr<=Y2 n-Q8,outer);Wr Hh c=X3?i+Wr:i-Wr;V8 m;V4=X3?h:c;Jh=i;V1=(X3?c:h)-1 Zq!Y3,m))Xi Zc Xp=Pp,m,w.Vv(m),[]Wm{Yc}H1 Xp==w.X7 Xu p=c?Z3[c-1]:N,d=c<N?Z3[c]:N;Zr Te=Zl[p][d]+Zl[Po][Ur]];Zr Li=X3?Zl[p][t]+Zl[Po][d]:Zl[p][Ur]]+Zl[f][d]Xc g=Zc(Li&Xl-Zc(Te&Xl,r=Zc(Li Jl-Zc(Te Jl;ll money=(Yn[Ts]T8 H4*(Yx[i]B1[V4])-(Yx[Ts]B1 H4*(Yn[i]T8[V4]);q.put({money,g*Wj-r*Kr-money*Z0*Xm-Xp*Zv,c,g,r,Xp})Cn q.n)++sizes[X3];}}Zb Uc<sizes[0];a++)Zb Ht<sizes[1];b++H9&x=X2[a];Z4&y=Xf[b]Xc u=x.edge,v=y.edge Zq(u==f&&v==t)||(mode==3&&u!=f&&v!=t))Zf Zr e=Zl[Wd Xc g=Zc(e&Xl-Zc(Bk&Xl,r=Zc(e Jl-Zc(Bk Jl Vn Wv=g*Wj-r*Kr+Jq;Za noise=jitter(scatter,C4,Kc Vn Kf-1.e-12;Z7<x.n;i++H9&l=x.a[i]Zq clean&&l.Wg+y.a[0].Wg<cutoff)Xi Xg<y.n;j++H9&z=y.a[j]Zq clean&&l.Wg+z.Wg<cutoff)Xi V8 m;V4=l.cut;V1=z.cut-1;Jh=Kn+1;m.j=Vw;Je=g+l.K7+z.K7;Jg=r+l.risk+z.risk;Km=l.Y9+z.Y9;Zc Xp=l.Xp+z.Xp;Za d=Ud,1,Z0)-Zv*Xp;if(d+Jq<=0 Uf Wh=d+Jq+noise;if(Wh>Ck.Wg)Ck={m,h,Xp,d,Wh},Kf-1.e-12;}}}Zd Ck.mid!=0;Cl apply(Ky,Zh Pick&Ck H9&m=Ck.m;Zc h=Ck.mid;Z4 b=Lv Zq Jh<h)rotate(b+V4,b+Jh,b+h)Zq m.j>h)rotate(b+h,b+m.j,b+Ts);Ba s.W5;w.Tf(s,m,Ck.Xp);}Yq drive(Ky,RNG&r,Za Up,Um Yb h=1+Uy(H3)Zq U4&&Uy(8)<C5)h=Y2 H3,Tv[Uy(U4)]]+1);Pick a;Zr C4=Kd Zq!choose(s,w,h,Lw,coins[C4&4095]/Up,heat/Up,C4,a))Yc apply(s,w,a)Zq!w.Wh)Yj Yr}};Yd refreshValues(Yw){Zb Uc<N;++a){B8=-1e9;Zb c:X6[a])B8=Xj B8,sv(a,c)*Yh Ut(a,c)-Tc*Tb[c]);}Cl mirror(Ky,Zr Zs){Bf=!Bf;Qg(O,L4);Qg(V7,Kz);Qg(L5,L6);Tg(topo.Ym,topo.Qk);Vb Yb l=lo[i];lo[i]=H3-hi[i];hi[i]=H3-l;Cd};Qg(Cj[i],Tb H4;xc[i]=0;Xg<i;j++){Qg(SR[i*N+j],SR[j*N+i]);Qg(Lj[W4,Lj[j]H4;Qg(tax[W4,tax[j]H4;Qg(Xd[W4,Xd[j]H4;Qg(dead[W4,dead[j]H4;}}Zb t=0;t<Ql;t Hh a Yg;Wb(a,N,-1);Yf Yb Qu[t]Zq v>=0)a[v]=u;}Ye Y5.Yt[u][t]=a[u];}Y5.B6;Z4 flip=[&](Zo&x){Tg(x.p.Ym,x.p.Qk);x.W6(0,H3);};Qg(Vz,Uj)Zq U8.H6){Survival tmp{};tmp.H6=U8.H6;Wb(tmp.X1,N,-1)V6 a Hh b=U8.X1[a]Zq b>=0)tmp.X1[b]=a,tmp.n[b]=U8.n[a];}U8=tmp;Ve K0.periods Yb Te Yg;Wb(Te,N,N)V6 a++){Te[K0.Q6[a]]=a;K0.Lh[a]=H3-K0.Lh[a];}copy_n(Te,N,K0.Q6)V6 a++){K0.known[a][N/64]&=~(Qb(N%64))Y0 Ht<a;b++H9&x=K0.known[a][b/64];Z4&y=K0.known[b][a/64]Zq((x>>(b%64))^(y>>(a%64)))&1)x^=Qb(b%64),y^=Qb(a%64);}}}flip(s);flip(K5);w.Wo s)Qe)Ph[W0=Ph[k]+w.D[k];Z7<Hm;i++)Tg(net.p[i],net.p[i]+N)Xc lower Yg,upper Yg;Yf Yb a=Kb,b=Qi Y0 v:V7[u])a=Xj a,Vw+1)Y0 U1)b=Y2 b,Vw-1);lower[u]=a;upper[u]=b;}Vj local=.47,dis=.65,Y9=.72;Ye V5(Xd[Wd>-100. Yb i=Kn,j=Vw;Z4 penalty=Vo a,Pb,Zc d Yb Qo=k-(d<k)Vn charge=Za((Yn[k]T8[d])*L4[a]-(Yx[k]B1[d])*O[a])*Xm;Zc Jo=Pc,Xj lower[a]-Qo,Qo-upper[a]));Zd Y9*Vx charge,-.4*Ti,2.*Ti)+dis*Ti*Y2 1.,.24*Jo);}Vn fee=Y2 penalty(u,j,i),penalty(v,Tu,j));Xd[Wd=sv(Kc*Yh-Kx(Kc-.075*Tt-local*(fee+Ti*.55*abs(i-j)/N);}Jm;Jy;}Ze V0 archEvery=32,archLen=5;Ze constexpr
Za archStart=.29,archHeat=1.3;Jc arch(Ky,RNG&r,Za Up,Um Jd=Uy(N)Zq U4&&Uy(3)Lm)u=BADA[Uy(U4)]Xc v=Lx[Uy(32)]Vp;if(Uy(3)Lm&&nr[u]){v=u;u=Tz[Uy(Y2 nr[v],5))]Wp b=Kn+1,c=Vw Zq b+2>c)Lp l=Y2 b,1+Uy(archLen)),q=Y2 N-c,1+Uy(archLen)H1 Uy(2))l=Uj[u]Zq Uy(2))q=Vz[v]Xc a=b-l,d=c+q;if(a<0||d>N)Lp lo0=Xj{b+1,Kb-4,V2-5}),hi0=Y2{c-1,Qi+6,Vt+5}H1 hi0<lo0)Yc ll L=Un,R=Yn[d]T8[c],P=Uu,Q=Yx[d]B1[c]Xc V3[d-1],i=a?Z3[a-1]:N,j=d==N?N:Z3[d],f=Z3[b],t=Z3[c-1];Zr Ci=Zl[i][f]+Zl[t][j]+Zl[Wd;Zr sub=Zl[i][x]+Zl[u][f]+Zl[t][v]+Zl[y][j]Vn temp=archHeat/Up;Za Z1=0;Pivot::Pick Ck;Zb h=lo0;h<=hi0;h Hh k=Z3[h-1],z=Z3[h];Zr A=Ci+Zl[k][x]+Zl[y][z],B0=sub+Zl[k][z];V8 m;T1=b;m.j=c;V1=d-1;Je=Zc(A&Xl-Zc(B0&Xl;Jg=Zc(A Jl-Zc(B0 Jl;Km=(Yn[h]T8[b])*P-(Yx[h]B1[b])*L+(Yx[c]B1[h])*R-(Yn[c]T8[h])*Q;Za K6=coins[Kd&4095]*temp;Za raw=Je*Yh*Ki-Jg*2.e-6-Km*Z0*Xm+K6;if(raw+Zv*w.Vv(m)<=Z1)Zf V8 p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;Z4 no=[]Wm{Yc}Xc X2=Pp,p,w.Vv(p),no)Zq X2==w.X7 Xu Xf=Pp,p2,w.Vv(p2),no)Zq Xf==w.X7 Uf Xp=Ud,1,Z0)+K6-Zv*(X2+Xf)Zq Xp<=Z1||!Y3,p)||!Y3,p2))Zf Z1=Xp;Ck={m,h,X2+Xf,Xp,Xp}Cn!Ck.mid)Yc Pivot::apply(s,w,Ck)Zq!w.Wh)Yj Yr}Ys Drift{J4 lag[32]Yg;Zc at=H8 ema=-1;Za observe(Yw,Zc n,Za goal,Zc Kq,Za Tl,Za Q1 Yb different=0,index=at++%n;Vb Jd=Ur],v=Ug(Tu);different+=lag[index][u]!=v;lag[index][u]=v;Ve at<=n)Zd 1.;Za Bt=(different+.05*N)/(Kq+.05*N)Vn ref=(N*(1.-exp(-Tl*8192*n*.46/N))+.05*N)/(goal+.05*N)Vn rel=Vx Bt/ref,.35,2.5)Zq ema<0)ema=rel;ema+=.17*(rel-ema);Zd pow(ema,Q1);}}drift;Yd anneal(Zk,X8,Lo,Za heat=Ui,Za mu0=Be Y8 heat>.5&&N>=50)K4(Qm+s.G));Vj curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;Ua mode=1,Yy=4,C5=6;Vj factor=2.09,initprice=0.71,pEnd=0.747;scan=2;term=.6;Za qq=1./L9;Jp=29000/(qq*100+.002);U2){xc[i]=0;Xg<N;++j)Lj[W4=Zc(Jp*(qq*sv(i,j)-Kx(i,j)));}Jp*=Xm;Vj live=0.874,kept=1.4,rho=.27,K2=.05;Za ema=-1;Zc hist Yg;Vb)hist[Ur]]=Ug(Tu);Ua chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Za&d:Bp Qh u=(Zt(1048576)+.5)/1048576.;d=-log(-log(u));}weightR=.9;limitR=.5;pruneR=.7;Ti=Uo;layers=7;recovery=2.18;nextK=30;stepK=5;Th=.34;Vj grantW=0.76,gateW=1,radiusW=1.5;Ua freq=8;caution=.6;Bq=17;Vj lose=2.52;invK=stepK;if(invK&&N>=50)Us Vn Xq=0;Vj ramp=lose*1.875,pivot=.018;Ua liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Z7<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP=5;conf=1.5;Q2=.06;rent=.05;Zh Yq adapt=N>=20,Xr=heat>0.5;if(Xr){Ql=Y5.slot=0;Wb(Vz,N,1);Wb(Uj,N,1);}Za Vg=0.001+38.0*Y2 0.01,Yh)Vn T0=adapt?Vg*(Xr?0.38:0.135):heat*C6(s,Va,1)Vn Tend=adapt?Vg*0.055:T0*1e-4;Za Up=Ui/T0,adj=Be;long X1=H8 Xz=Zw,invDur=Ui/Xj 1e-9,Z2-Xz);Yj long Uw=0,Vd=0;Zn Jk;Zo peak;Za K9=-Z9;Zc arcs=0 Zj Zh Z4&Qp:Kz)arcs+=Zc(Qp Yl);Zh Zr Zs=N<50?0u:(4*arcs<N?6:13);Ua fq=15-mode;if(Zs)initQ(Zs);Yq H7=Hn&&Hl<=B;if(H7){Wb(Jk.V9,N,4);Jk.Wo s);Jk.U6=Kl Ye if(Kb||Qi!=H3)Jk.U6=Zp}Za control=Ui;Zc Wk=0;Vj extra=(Hn)?initialExtraPrice(s):Be;Za Zv=Be,Z0=Ui;Z4 Tm=[&](){H7=Zp if(!Xv)Zd;Z4 p=Qz(Z3)Zq X4(p)&&Uv<=B)s.Wo p);Y7 s=K5;Xv=0;Yj}Vn Js=.625;Za Tn=.45;Za wave=.32,wake=H8 Q7=1.;Zo Td;Zc Wv=B5 pairA Yg,pairB Yg,paid Yg,np=0;Z4 clearWave=[&](Y8!Q4)Zd;Z7<np;i Hh a=pairA[i],b=pairB[i];SR[a*N+b]-=Zr(paid H4<<17;Ca-=Zr(paid H4<<19;}Q4=Zp L3.T7 H1!Xv)Yj Zc broken=0;Z7<np;i++)broken+=Z5[pairA[i]]+1!=Z5[pairB[i]]Xc due=0;Vb)due+=Jk.V9[Td.p[i]]*Jk.Xa(Td.p[i],i)Zq s.F()-Td.F()-(Z0-1)*(Hl-Td.Y9)*Xm+Zv*(due-Xv)<-3/Up){s=Td;Jk.Wo s);Xv=due;Vb)Jk.Yz[Tu]=Jk.Yz[i]+
Jk.D[i]Cn np)Q7=Vx Q7*exp(.45*(.45-Za(broken)/np)),.4,3.);np=0;};constexpr Za sens=.92,goalTune=1.1,startLag=.28;V0 tau=15;Ze Pivot dual;RNG Ha(Va.s^0xabb195c18ULL)Zj;;Vd++Y8(Vd&255)Lm Qh t=Zw;tick=1+Bq+Zc(Vd>>10)L2*invDur;Xq=Vc;if(Q4&&(Vc>=wake||Vc>=Tn||Vc>=Js||Vc>=.965))clearWave(H1 H7&&!Q4&&Vc>=wave&&Vc<.925&&Vc+.01<Tn&&Vc+.009<Js){wave=Vc+.026;wake=Vc+.005;Td=s;Wv=U4?Tv[Ha.Zy(U4)]]:Ha.Zy(N)Xc amount=Vx Zc(Q7*1.8e6/Up),60,520)Y0 k=1;k<N;k Hh a=Z3[Pm,b=Xy Zq Bm[a]<7||Ha.Zy(3+Y2 24,abs(Wv-k)*30/N))Uf C1=Cj[a]+Tb[b]-B9+Kx(W1 Zq C1<-.55*Ti)Zf pairA[np]=a;pairB[np]=b;paid[np++]=amount;SR[a*N+b]+=Zr(amount)<<17;Ca+=Zr(amount)<<19;}Q4=Kl L3.T7)Cn H7&&Vc>=Tn&&Vc<.956&&!(Vd&16383)){Tn+=.25;mirror(s,Jk,Zs);K9=-1e20;Z4 invert=[](Z4 Qp Yb Q6 Yg;Wb(Q6,N,-1);Vb)if(Qp[i]>=0)Q6[Qp[i]]=i;copy_n(Q6,N,Qp);};invert(hist);Yk<Y2 tau,drift.at);k++)invert(drift.lag[k])Cn H7&&Vc>=archStart&&!(Vd&(archEvery-1)))Xg<Xj 1,256/archEvery);j++)Uw+=arch(s,Jk,Va,Up,Lw)Zq H7&&dual.mode&&Vc>=dual.Xz&&Vc<.982&&!(Vd&(dual.every-1))&&dual.drive(s,Jk,Ha,Up,Lw))++Uw;if(Hn&&Vc>=.08+U8.H6*.15)U8.Tf(s)Zq Hn&&!(Vd&16383))K0.observe(s,Vc)Zq Hn Y8!Hm&&Vc>=net.Yt){K4(Yh);Jm;}net.Td(s,Vc)Cn Hn&&Vc>=Js&&Vc<.975&&!U0){Js+=.085;Zo b=K5;Za f=U5;net.solve(b,Z2,Pc,Hm-960)H1 U5>f+We&&U5-s.F()+Zv*Xv>(Z0-1)*(K5.Y9-Hl)*Xm){s=K5;if(H7){Xv=0;Jk.Wo s);}}Ve N>=20&&(Vd&16383)Lm Y8!Vd||(Vd&Vf==0)Jy;Ve Zs Y8 Cr)updateCoalitions(s,Va)Zq Xr&&(Vd&4095)Lm Qh f=s.F(H1 f>K9){peak=s;K9=f;Ve(Vd&Vf==0){Y5.Td(peak);K9=-Z9;}Ve(Vd&511)Lm Jd=Jf Vd>>8)%N);rerank(s,u);rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,Zs);fillQ((u+1)%N,Zs)Cn Xr)Z0=Ui+initprice*extra*Xj Be,Ui-Vc/pEnd);Vk mu0>Be)Z0=Ui+mu0*Xj Be,Ui-1.2*Vc)Cn H7 Qh u=Vc/stopsoft;if(u>=Ui)Tm();Y7{if(Vd&&!Xv)++Wk;if(Vd&&Cr){control=Vx control*exp(.10*(CH*.18-Wk/32.0)),.04,4.0);Wk=0 Zq!Jk.U6&&(Vd Vp)Lm)Jk.adjust(s);}Zv=Vg*.075*.25*control*pow(2.0/.075,u*u);}Ve adapt&&Vd&&Cr Qh rate=(Uw-X1)/8192.0;Za decay=Zs&&Xr?fade:0.01;Za Tl=factor*(Zs?1.2:Ui)*(Xr?0.019:0.003)*pow(decay,Vc*(1+curve*(1-Vc))*cooldown)Xc changes=0;Vb Yb&h=hist[Ur]],v=Ug(Tu);changes+=h!=v;h=v;}Za goal=N*(1-exp(-kept*Tl*8192/N))Vn Bt=changes/(goal+.02)Zq Hn){Bt*=K0.response;if(Vc>=startLag)Bt*=goalTune*drift.observe(s,tau,goal,changes,Tl,sens)Cn ema<0)ema=Bt;ema+=(Bt-ema)*rho;Za step=Vx-K2*log(.025+live*ema+(1-live)*rate/(Tl+1e-6)),-.06,.06);adj=Vx adj+step,-1.8,Ui);X1=Uw;}Up=Ui/(T0*pow(Tend/T0,Vc)*exp(adj));}Lk=recovery/Up;V8 m;Za Wi=-Pg(Zs&&Vd%GRate==0 Y8!heatBath(Jx,Up,Z0,H7?Zv:0,Wi))Zf}Vk Zs&&(Va.s>>60)<(Zr)mode Y8!((Va.s&7)?braid(Jx,Yy,C5):four(Jx,Yy,C5)))Zf}Vk Zs&&Jf Va.s>>60))<mode+fq Y8 Wm(Va.s>>48&15)<chance Y8!fan(Jx,Up,Lw*Y2 10,Xv),Wi))Zf}Vk!quick(Jx))Zf}Vk!propose(Jx,Zs)Uf d=Ud,1,Z0)Zq H7 Yb Te=Jk.Vv(m)Vn Jq=H0;Z4 rescue=[&]Cm bump Y8 Xx||Xq<pivot)Zd;Za grant=Jq*(lose+Xq*Xq*ramp)Zq Xq>=Th+.01&&d+grant<=bump&&Jf Va.s>>34)&15)<freq Y8 d+grant+radiusW*Ti<=bump)Zd;Z4 C1=[&]Y4{if(a<0||b>=N)Zd 0.;Zc V3[b]Lc;Zd Cj[x]+Tb[y]-Cb+(e Jl*Kr;}Vn opt=Xj{C1(V4-1,Jh),C1(V1,V4),C1(Jh-1,Ts)});grant=gateW*grant+grantW*opt;Ve d+grant>bump&&Y3,m)){W7=Xq>=Th?layers:Pe(Ll(s,Jk,m,d+Jq,Lw,W7)){++Uw Zq!Xv)Yj}}}Zq d+Jq+Zv*Te<=0){rescue(0);Zf}Z4 U7=Vo x){Zd d+Jq<=Zv*x;}Xc Xp=Jk.Vl(s,m,Te,U7)Zq Xp==Zn::X7||U7(Xp)Y8!Xx&&Xq>=pivot Yb z0=Z3[V4],z1=Z3[Jh]Xc pay=Jk.U6?0:Jk.Xd[V4]*Jk.Xa(z0,V4+Ts-Jh)+Jk.Xd[Jh]*Jk.Xa(z1,V4);rescue(Zv*(pay-Te));}Zf Ve!(Xx==2?fourPrec(W2:Xx?K3(W2:Y3,m))Y8!Xx&&Zc(Va.s>>50&15)<liftR
&&lift(s,m,Jk,Jq,Lw,Va)){Uw++Zq!Xv)Yj}Zf Ve!Xx)turn(s,Jk,m,Xp);Y7{Vq;Jk.Tf(s,m,Xp);}}Y7{if(d<0&&d+(H0)<=0 Ty!Q3(W2)Zf Vq;}Uw++Zq!Xv&&(d>0||H7||Z0!=Ui)&&Hl<=B)Yj}clearWave();Tm();Yj U4=0;}Ze uint16_t J5 B2;Vi Vm=0;Yd buildNetEdges(Y8!Hm){Vm=0;Zd;}U2)memset(J5[i],0,sizeof(uint16_t)*N)Y0 r=0;r<Hm;++r){Zh X5*Qp=net.p[r];Yk+1<Hp)J5[Qp[k]][Qp[W0]++;}Vm=Hm;}Ln J6 Y4{if(a<0||b<0||a>=N||b>=N||!Vm)Zd Be;Zd Y2 Ui,Za(J5[a][b])/Vm);}Ys Band{using U64=Zu;Ys Kk{U64 a,b;Kk operator&(Kk x)Ka{a&x.a,b&x.b};}Kk operator|(Kk x)Ka{a|x.a,b|x.b};}Yu mark(Pb){Pq|=Qb(k&63);}Yu del(Pb){Pq&=~(Qb(k&63))Wp Wu()Ka a?Xn(a):64+Xn(b)Wp pop(Y8 a Yb i=Xn(a);a&=a-1;Zd i Wp i=Xn(b)+64;b&=b-1;Zd i;}Yq has(Pb)Ka(Pq>>(k&63))&1 Wp Yv()Ka Bu(a)+Bu(b);}operator Yq()Ka a||b;}};Ze Kk Yz(Zc i){Zd{i<64?(Qb i)-1:Hi,i<=64?0ULL:(Qb(i-64))-1};}Ze V0 M=128,H=1<<16,W=1024,K=24;Ys Job{Zc at,to,early,late,Q5,X1,Wr,Z2;ll o,p;Kk V7,pref;Pf Line{Kk rem,due;Zc tm,X1;Zr hash;Za Xo;Pf Ed{Za raw,f;Zr code;Zc src;J4 J7;Pf Back{J4 father,J7;}Xc Yy=244,degree=15,Jr=112,cap=6;Za W8=1.;Za fee=0.188,noise=.044,alpha0=.24,disp=.12;Zc cutbin[W*(K+8)]Vn margin=.11,bins=126;Za noise0[4096]Vn wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Yg={}Xc tries=5,land=2;Za breadth=1.04,capRange=.6,wide=1.4;Hs>select(B7 Yb n=Y2{N,126,Jr/2+Zt(Jr)}H1 Qd>=chance Yb Xz=Zt(N-n+1)Zq Zt(5)Lm)Xz=Zt(2)?0:N-n;Wb(brk,N,1);Zd{Xz,Xz+n}Wp Yv=Y2 land,(n+10)/11)Vn Hb=Uo,cash Yg,Kj Yg;Zc Ks Yg,Wv[2]Xc X2=N,Xf Qw i=1;i<N;i Hh a=Po,b=Ur]Vn ev=B9-Kx(W1;cash[i]=(ev-grip*(Cj[a]+Tb[b]))/Hb+mix*(Vm?J6(W1:U8.Q7(W1);Ks[i-1]=i;}cash[0]=.5;Za g=1.e6;Zc Wu=Zt(N),Xw=Zt(N)Y0 r=0;r<tries;r Hh i=1+Zt(H3),a=Po Xc num=Y2 J2[a],14)Zq!num Xu u=X6[a][Zt(num)]Xc j=Kn Zq!j||abs(j-i)<n/6||abs(j-i)>capRange*N Uf b=cash[i]+cash[j]+(Cj[a]+Tb[u]-sv(a,u)*Yh+Kx(a,u))/Hb;if(b<g)Wu=i,Xw=j,g=b;}Wv[0]=Wu;Wv[1]=Xw;Za fuzz=wobble*(.5+Qd)Vn w=wide*Y2 N,Xj n,Zc(n*(1+Qd))))Y0 i=1;i<N;++i Yb d=N;Xg<Yv;j++)d=Y2 d,abs(i-Wv[j]))Vn z=(d*Yv-.42*n)/w;Za near=z;Kj[i]=near+breadth*cash[i]-fuzz*Bp[X9 Vp];brk[i-1]=0;}J3(Ks,Ks+n-1,Ks+H3,[&]Y4{Zd Kj[a]<Kj[b];});Yk<n-1;k Hh i=Ks[k];X2=Y2 i,X2);Xf=Xj i,Xf);brk[i-1]=1;}X2=Pc,X2-1);Xf=Y2 N,Xf+1)Zq X2<n/6)X2=Pe(N-Xf<n/6)Xf=N;Zd{X2,Xf}Wp Hc=0,tab[H]={},loc[H],own Yg,Q9[M],Uk;Zr Wg[M]Vn Xo[M][M],share[M],Q2[M],Wj,Hb;ll po[M],pp[M]Xc pi[M];Job J7[M];Ed C3[W*(K+8)];Line X0[W],after[W];Back route[M][W];Band(){RNG gen(212733)Zj Z4&x:Wg)x=gen.Yt();}Za w Y4 Zh{Zi e=Ca;Zd(e&Xl*Wj-(e Jl*Kr;}Yu prepare(B7,Zc l,Zc r,Yq T6){Hb=Uo;Wj=Yh*Ki;Zc m=0;Wb(own,N,-1)Y0 i=l;i<r;Yb j=Tu;Y6 j<r&&!brk[j-1])++j;Job&z=J7[m++];z.at=i;z.to=j;i=j;}Uk=m;if(T6)Tg(J7,J7+m);po[0]=pp[0]=pi[0]=0;Z7<m;i++H9&z=J7[i]Xc a=z.at,b=z.to;Zc low=0,K9=N;Wn Jd=Xy;own[u]=i;low=Xj low,Kb-k+a);K9=Y2 K9,Qi-k+a);}z.Wr=b-a;z.early=T6?r-K9-z.Wr:low-l;z.late=T6?r-low-z.Wr:K9-l;z.o=Un;z.p=Uu Zq T6)Qg(z.o,z.p);z.Q5=Z3[T6?b-1:a];z.X1=Z3[T6?a:b-1];po[Tu]=po[i]+z.o;pp[Tu]=pp[i]+z.p;pi[Tu]=pi[i]+z.Wr;Q9[i]=i;}sort(Q9,Q9+m,Ly){Zd J7[i].late<J7[j].late;});Z7<m;i++)J7[Q9[i]].Z2=i;Zc Vv=l?Z3[l-1]:N,Yt=r<N?Z3[r]:N;J7[m].X1=T6?Yt:Vv;J7[m].Q5=T6?Vv:Yt;Z4 arc=[&]Y4{Zd T6?w(b,a):w(W1;}Y0 Uc<=m;a++Jd=J7[a].X1,b=a==m?0:a+1,v=J7[b].Q5;Za z=arc(Kc;Q2[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(T6?Tb[u]-Cj[v]:Cj[u]-Tb[v]))+alpha0*(T6?Tb[u]:Cj[u]));}Z7<=m;i++){Job&d=J7[i];d.pref={};d.V7={}Zq i<m)Y1=d.at;k<d.to;k Hh v=Xy Y0 a:(T6?Kz[v]:Cp)Lr own[a]>=0&&own[a]!=i)d.V7.mark(own[a]);}Za Qf[K]Xc nn=0,ind[K]Xc k=i==m?0:Tu
;Xg<=m;j++Qh Vl=arc(d.X1,J7[j].Q5)-Q2[j]+share[j?j-1:m]-share[i];Xo[W4=Vl/Hb;if(Vm&&j!=m&&j!=i&&j!=k Qh ns=T6?J6(J7[j].Q5,d.X1):J6(d.X1,J7[j].Q5)Zq ns>0.01)Vl+=0.12*Hb*ns;Ve j==m||j==i||j==k Uf z=Vl-disp*Hb*(.014*abs(pi[k]-pi[j])+.2*Y2 4,Xj{0,J7[j].early-pi[k],pi[k]-J7[j].late}))H1 nn==degree&&Qf[nn-1]>=z Xu t=Y2 nn,degree-1);Y6 t&&Qf[Pn<z)Qf[t]=Qf[Pn,ind[t]=ind[Pn,--t;Qf[t]=z;ind[t]=j;nn=Y2 nn+1,degree);}Xg<nn;j++)d.pref.mark(ind[j]);}}Yu scan(Zk,X8,Zc l,Zc r,Yq T6,Za Tk){prepare(s,Va,l,r,T6)Xc m=Uk;Line*x=X0,*y=after;x[0]={Yz(m),Yz(m),0,m,0,0}Xc n=1,Z1=-1,ix=H8 K9=1.e-12,low=-1.;Zc owner=0,id0=-1;Za ev=fee*Hb*(.4+1.2*Qd),eta=noise*Hb*1.7*Qd Vn inv=W8*Xm/Hb;ev/=Hb;eta/=Hb;Z7<4096;i++)noise0[i]=eta*Bp[X9 Vp];Yk<m&&n;k++Pu Zc num=0;Hc++Xc C8[256]={}Vn floor=low-margin;Kk suffix={~Yz(k+1).a&Yz(m).a,~Yz(k+1).b&Yz(m).b}Y0 j=0;j<n;j++H9&t=x[j];Kk a=t.rem;Zc w=Q9[t.due.Wu()],expires=J7[w].late,at=t.tm;if(expires<at Xu v=t.X1;Kk heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Xc gaps=heads.Yv();Kk Kt=(heads|J7[v].pref)&a;Zc Bk=heads.Wu(H1 Bk+1<m&&a.has(Bk+1))Kt.mark(Bk+1)Zq expires==at)Kt={},Kt.mark(w);Y6 Kt Yb i=Kt.pop();Z4&z=J7[i]Zq z.early>at||z.late<at||(i!=w&&expires<at+z.Wr)||(z.V7&a)Xu g=gaps+Zc(i&&a.has(i-1))+Zc(a.has(Tu))-Pg(g>cap)Zf ll C=Pe(i!=Bk){Kk b=a&Yz(i);Y6 b Jd=b.Wu()Xc e;if(u<64){U64 Qy=(~b.a)&(Hi<<u)Zq Qy){e=Xn(Qy);b.a&=(Hi<<e)Lt{e=64;b.a=0;}}Y7{U64 Qy=(~b.b)&(Hi<<(u-64));e=64+Xn(Qy);b.b&=(Hi<<(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Za d=t.Xo+Xo[v][i]-C*inv;Kk tail=a;tail.del(i)Zq tail.a==suffix.a&&tail.b==suffix.b Qh Y9=d+Xo[i][W0 Zq Y9>K9)K9=Y9,Z1=k,owner=j,id0=i;}Zr h=t.hash^Wg[i]Xc b=(h+Wg[i]*13585u)H2;Za fit=d-ev*g+noise0[X9&4095]Zq fit<floor&&n>Yy/2&&h!=0 Xu e;if(tab[b]==Hc&&C3[loc[b]].code==h&&C3[loc[b]].J7==i){e=loc[b]Zq d<=C3[e].raw)Zf C8[cutbin[e]]--Lt tab[b]=Hc,loc[b]=e=num++Xc bin=84+Zc(Vx(fit-low)*bins,-84.,171.));C8[bin]++;cutbin[e]=bin;C3[e]={d,fit,h,j,(J4)i};}}Zc cap=Yy,Hd=255;Y6 Hd>0&&cap>C8[Hd])cap-=C8[Hd--]Zq num>=Yy)low+=(Hd-84)/bins;Y7 low=Xj-2.5,low-.2);n Qw Uc<num&&n<Yy;a Hh b=cutbin[a]Zq b<Hd||(b==Hd&&--cap<0)Xu j=n++;Z4&c=C3[a]Xc i=c.J7;Z4&z=J7[i];Z4&t=y[j];t=x[c.src];route[k][j]={(J4)c.src,(J4)i};t.Xo=c.raw;t.rem.del(i);t.due.del(z.Z2);t.tm+=z.Wr;t.X1=i;t.hash=c.code;}Qg(x,y)Cn Z1>=0 Yb ids[M];ids[Z1]=id0;ix=owner;Y1=Z1-1;k>=0;k--H9 z=route[k][ix];ids[k]=z.J7;ix=z.father;}Z4 p=Z3;Zc a=T6?r-pi[Z1+1]:l;Yk<=Z1;k++H9&z=J7[ids[T6?Z1-k:k]]Y0 j=z.at;j<z.to;j++)p[a++]=Z3[j]Cn!X4(p))Zd;if(Uv>B)W8=Y2 32.,W8*1.35);Y7{W8=Xj 1.,W8*.91)Zq scoreF(p)>s.F()+1.e-12)s.Wo p),Yj}}}Yu apply(Zk,X8,Za Tk){Y6 Zw<Tk H9[l,r]=select(s,Va)Xc a=r-l;scan(s,Va,l,l+a,Zt(2),Tk);}}};Yd polish(Zk,Lo){Z8>firstSucc(N),lastPred(N);Yq He=Kl Y6 He&&Zw<Z2){He=Zp Zb Uc<N&&Zw<Z2;a++)Zb Wr=1;Wr<=4;Wr++)Zb dir=0;dir<2;dir++)Zb d=1;d<N;d++){V8 m;Xx=Pe(dir==0){T1=a+Wr;V1=Jh+d-1 Lt{Jh=a;V1=a+Wr-1;V4=a-d;Ve V4<0||V1>=N||Jh>V1)Xi Wq Zq Ud,1)>We&&Q3(W2){Vq;He=Kl}Ve Pi)Xi U2 Yb fs=N,lp=-1;Bz:Kz[Ur]])fs=Y2 fs,Vw)Y0 u:V7[Ur]])lp=Xj lp,Kn);firstSucc[i]=fs;lastPred[i]=lp;}Zb Uc+2<N&&Zw<Z2;++a Yb x=Z3[a],cMax=Y2{H3,hi[x],firstSucc[a]-1})Y0 c=a+2;c<=cMax;++c Yb y=Z3[c]Zq lo[y]>a||lastPred[c]>=a)Zf V8 m{};Xx=1;T1=-1;V1=c;deltaSwap(W2 Zq Ud,1)>We&&Ta(W2){Vq;He=Kl Xi}}}}Yj}Yd Qj(Zo&W9,Qs&Wf){Zo Qa;Qa.Wo Wf);Yq improves=W9.Y9>B?Qa.Y9<W9.Y9:Qa.Y9<=B&&Qa.F()>W9.F()+We;if(improves&&X4(Wf)){W9=Ls(Qa);Yp(W9);}Cl mergeChains(Zk,X8,Zc X2,Zc Xf,Za Hf){Ys Chain{Z8
>jobs,required;Zg<ll>U9{0};}Ul[2];Z8>color(N,-1),Qf(N,0)Xc X3=0;Ua run=1+Zt(6)Y0 k=X2;k<Xf;Yb Tk=Y2 Xf,k+1+Zt(run))Zj;k<Tk;++k Pa=Xy;Chain&c=Ul[X3];color[v]=X3;c Qc.Kw;Qf[v]=Zc(c Qc Yl);c.U9.Zm c.U9.Hj+Ji);}X3^=1;Ve T2.Xs)Zd;Zb d=0;d<2;++d)Bz:Ul[d]Qc Yb Bv Qw u:Cp Lr color[u]==1-d)Bv=Xj Bv,Qf[u]);Ul[d].required.Zm Bv);}Ua n0=Ul[0]Qc Yl,n1=T2 Yl,To=2*(n1+1);Vj Xk=-1e100;B4>dp((n0+1)*To,Xk);Zg<Zr char>Qr(dp Yl,0);Ua Vv=Ug(X2-1),after=Ug(Xf);Vj gainWeight=Qm+s.G);Z4 arc=Vo u,W3 gainWeight*sv(Kc Ut(Kc;};dp[0]=dp[1]=0;Z7<=n0;++i)Xg<=n1;++j Yb Wa=i*To+2*j,k=X2+i+j;if(dp[Wa]==Xk&&dp[Wa+1]==Xk Xu prev0=i?Ul[0]Qc[i-1]:Vv,prev1=j?T2[j-1]:Vv;ll Ch=L0+Yn[X2]+Ul[0].U9[i]+Ul[1].U9[j]Y0 d=0;d<2;++d Yb h=d?j:i,other=d?i:j;Zh Chain&c=Ul[d]Zq h==Zc(c Qc Yl)||c.required[h]>other Xu v=c Qc[h]Zq k<V2||k>Vt Uf f0=dp[Wa]+arc(prev0,v),f1=dp[Wa+1]+arc(prev1,v)Xc dest=d?Wa+3:Wa+To;dp[Lq=Xj f0,f1)-Hf*Za(Ch*Ub)/B;Qr[Lq=f1>f0;}}Zc i=n0,j=n1,off=i*To+2*j;Zc d=dp[off+1]+arc(T2.Hj,after)>dp[off]+arc(Ul[0]Qc.Hj,after);Z8>p=Z3;Y1=Xf-1;k>=X2;--k Yb Q6=Qr[i*To+2*j+d];Ho=d?T2[--j]:Ul[0]Qc[--i];d=Q6;}Qj(s,p);Cl Hg(Zk,X8,Zc Yy,Zc maxRun,Za Hf,Lo){Ys Unit{Zc Bw,end,Bx,latest;ll U9,Z0;};Zg<Unit>Uk;Z8>owner(N)V6 Yb b=Y2 N,a+1+Zt(maxRun));Unit u{a,b,0,N,Un,Uu}Y0 h=a;h<b;++h Pa=Z3[h];owner[v]=Uk Yl;u.Bx=Xj u.Bx,V2-(h-a));u.latest=Y2 u.latest,Vt-(h-a));}Uk.Zm u);a=b;}Ua n=Uk Yl;Yy=Y2 Yy,n);Ua masks=1<<(Yy-1),Jr=2*Yy,Wt=masks*Jr;Vj Xk=-1e100;Z8>needed(n*Yy,0)Y0 X0=0;X0<n;++X0)Zb t=0;t<Yy&&X0+t<n;++t){Zh Unit&u=Uk[X0+t]Y0 h=u.Bw;h<u.end;++h)Zb p:V7[Z3[h]]Yb idx=owner[p]Zq idx>=X0&&idx!=X0+t)needed[X0*Yy+t]|=1<<(idx-X0);}}Vj Wj=Qm+s.G);B4>link(n*(4*Yy+1))Y0 Uc<n;++a)Zb b=Pc,a-2*Yy);b<Y2 n,a+2*Yy+1);++b Yb x=Z3[Uk[a].end-1],y=Z3[Uk[b].Bw];link[a*(4*Yy+1)+2*Yy+b-a]=Wj*sv(x,y)Ut(x,y);}B4>dp(Wt,Xk),Yt(Wt);Zg<Zr J4>back((n+1)*Wt);Z8>Yv(masks),advance(1<<Yy)Y0 m=1;m<masks;++m)Yv[m]=Yv[m>>1]+(m&1)Y0 m=1;m<(1<<Yy);++m)advance[m]=(m&1)?1+advance[m>>1]:0;dp[Yy-1]Qw Ja=0;Ja<n;++Ja Y8(Ja&7)Lm&&Pi)Zd;fill(Yt.Ym,Yt.Qk,Xk)Y0 m=0;m<masks;++m Yb X0=Ja-Yv[m]Zq X0<0||X0>=n Xu Jb=m<<Pg(n-X0<Yy&&(Jb>>(n-X0))Xu Qo=Uk[X0].Bw;ll Ch=L0+Yn[Qo]Y0 Qy=Jb;Qy;Qy&=Qy-1){Zh Z4&u=Uk[X0+Uq(Qy)];Qo+=u.end-u.Bw;Ch+=u.U9 Wp Jt=((1<<Y2 Yy,n-X0))-1)&~Jb Zj;Jt;Jt&=Jt-1 Yb t=Uq(Jt),b=X0+t Zq(needed[X0*Yy+t]&~Jb)||Qo<Uk[b].Bx||Qo>Uk[b].latest Xu combined=Jb|(1<<t),Q8=advance[combined],dest=(combined>>(Q8+1))*Jr+Yy+t-Q8;Za Z1=Xk;Zc Q2 Qw z=0;z<Jr;++z Qh Kj=dp[m*Jr+z]Zq Kj==Xk Xu a=X0+z-Yy;if(a>=0)Kj+=link[a*(4*Yy+1)+2*Yy+b-a]Zq Kj>Z1){Z1=Kj;Q2=m*Jr+z;}Ve Z1==Xk)Zf Z1-=Hf*Za(Ch*Uk[b].Z0)/B;if(Z1>Yt[Lq){Yt[Lq=Z1;back[(Ja+1)*Wt+Lq=Q2;}}}dp.Qg(Yt)Wp z=max_element(dp.Ym,dp.Ym+Jr)-dp.Ym Zq dp[z]==Xk)Zd;Z8>p(N)Xc end=N;Zb Ja=n;Ja>0;--Ja Yb X0=Ja-Yv[z/Jr],idx=X0+z%Jr-Yy;Zh Z4&u=Uk[idx];end-=u.end-u.Bw;Bl(Lv+u.Bw,Lv+u.end,p.Ym+end);z=back[Ja*Wt+z];}Qj(s,p);Cl exactBudget(Zk Y8 N>18||Hl<=B)Zd;Ua Bs=1<<N;Zg<ll>Ch(Bs,L0),Z1(Bs,B+1);Zg<Zr char>Qr(Bs);Z8>Bv(N,0);Wx)Zb p:Cp)Bv[v]|=1<<p;Z1[0]Qw Vr=0;Vr<Bs;++Vr Y8 Vr)Ch[Vr]=Ch[Vr&(Vr-1)]+O[Uq(Vr)]Zq Z1[Vr]>B Xu Qo=C9(Vr)Y0 X2=(Bs-1)^Vr;X2;X2&=X2-1 Pa=Uq(X2)Zq(Bv[v]&~Vr)||Qo<V2||Qo>Vt)Zf ll Y9=Z1[Vr]+Ch[Vr]*Ub+Ji*POUT[v]Xc dest=Vr|(1<<v)Zq Y9<Z1[Lq){Z1[Lq=Y9;Qr[Lq=v;}}Ve Z1.Hj<=B){Z8>p(N)Xc Vr=Bs-1;Y1=H3;k>=0;--k){Ho=Qr[Vr];Vr^=1<<Ho;}s.Wo p);Yj}}Jc smallSearch(Zk,Lo){Z8>Wf(N),Bv(N);Wx)Qx)Bv[v]|=1<<u;Zr visits=0;Yq stopped=Zp Z4 dfs=[&](Z4&&self,Pb,Zc Vr,ll Ch,ll Y9,Za g,Za e)->Yu{if((++visits&4095
)Lm&&Pi)stopped=Kl if(stopped||Y9>B)Zd;if(k==N Qh f=logq(g)-Za(Y9)/B-0.002*e;if(f>U5){s.Wo Wf);Yj}Zd;}Wx Lr!(Vr&(1<<v))&&Vt<k)Zd;Wx Y8(Vr&(1<<v))||(Bv[v]&~Vr)||V2>k Xu X1=k?Wf[Pm:-1;Wf[k]=v;self(self,k+1,Vr|(1<<v),Ch+Ji,Y9+Ub*Ch+POUT[v]*Ji,g+sv(Pk,e+rv(Pk);}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;Cl exactWindowDP(Zk,Lo Y8 Pi)Zd;Zg<Z8>>C(N+1);Zg<ll>forcedO(N+1,L0)Xc maxC=0;Yk<=Hp){Wx Y8 Vt<k)forcedO[k]+=Ji;Vk V2<k&&Vt>=k)C[k].Kw;}maxC=Xj maxC,Wm C[k]Yl)Zq maxC>20)Zd;}Zg<Z8>>bitOf(N+1,Z8>(N,-1));Yk<=Hp)Zb Ht<Wm C[k]Yl;++b)Hr[C[k][b]]=b;Z4 solveLinear=[&]Cm Wj,Za Z0)->Z8>{Ys St{Zi Vr;X5 X1;Za Kj;Zc Qr;};Zg<Zg<pair<X5,X5>>>K8(N+1);Zg<Zg<St>>lay(2);lay[0].Zm{0u,-1,Be,-1});V0 HSIZE=1<<20,MAX_ST=24000;Zg<Zu>hkey(HSIZE,Hi);Z8>hval(HSIZE,-1),Tp;Tp.reserve(16384);Yk<Hp Y8(k&7)Lm&&Pi)Zd{}Xc By=0,Ju=-1;Z8>elig;Wx)if(V2<=k&&Vt>=k){elig.Kw Zq Vt==k Y8 Hr[v]>=0)By|=1<<Hr[v];Y7 Ju=v;}}Zc szK=Wm C[k]Yl,nextBit[22]Y0 Ht<szK;++b)nextBit[b]=bitOf[W0[C[k][b]];Ys EI{Zc v,ob,nb;Zi preq;};Zg<EI>einf;Bz:elig){Yq blk=Zp Zi preq Qw u:Cp Y8 Qi<k Xu bu=Hr[u]Zq bu>=0)preq|=1u<<bu;Y7{blk=Kl Xi}Ve!blk)einf.Zm{v,Hr[v],bitOf[W0[v],preq});}Z4&curL=lay[k&1];Z4&Jv=lay[!(k&1)];Jv.clear()Y0 Qo:Tp){hkey[Qo]=Hi;hval[Qo]=-1;}Tp.clear()Y0 si=0;si<Wm curL Yl;++si){Zh St&st=curL[si];Zi missM=Kv By&~st.Vr;Zc nMiss=C9(missM)+(Ju>=0?1:0)Zq nMiss>1)Zf ll Ch=forcedO[k];Zi mm=st.Vr,proj=0;Y6 mm Yb b=Uq(mm);mm&=mm-1;Ch+=O[C[k][b]]Xc nb=nextBit[b]Zq nb>=0)proj|=1u<<nb;}for(Zh Z4&ei:einf Pa=ei.v;if(ei.ob>=0&&((st.Vr>>ei.ob)&1u)Ty nMiss==1 Y8 Ju>=0 Y8 v!=Ju)Zf}Vk ei.ob<0||!((missM>>ei.ob)&1u))Zf Ve(ei.preq&~st.Vr)!=0)Zf Zi nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Vn lk=st.X1>=0?(Wj*sv(st.Pk Ut(st.Pk):Be;Za nv=st.Kj+lk-Z0*Za(Ch*Ub+Ji*POUT[v])*Xm;Zu Wg=((Zu)nm<<10)|(Zu)(v+1)Xc h=Jf Wg*0x9e3779b97f4a7c15ULL)>>(64-20));Y6 hkey[h]!=Hi&&hkey[h]!=Wg)h=(h+1)&(HSIZE-1)Zq hkey[h]==Hi){hkey[h]=Wg;hval[h]=Wm Jv Yl;Tp.Zm h);Jv.Zm{nm,(X5)v,nv,si})Lt{Zc ix=hval[h]Zq nv>Jv[ix].Kj){Jv[ix].Kj=nv;Jv[ix].Qr=si;}}}Ve Jv.Xs)Zd{}Zq Jv Yl>MAX_ST){J3(Jv.Ym,Jv.Ym+MAX_ST,Jv.Qk,[](Zh St&a,Zh St&b){Zd a.Kj>b.Kj;});Jv.U3(MAX_ST);}K8[W0.reserve(Jv Yl)Zj Z4&v:Jv)K8[W0.emplace_back(v.X1,v.Qr);}Z4&fin=lay[N&1]Zq fin.Xs)Zd{}Xc bi Qw i=1;i<Wm fin Yl;++i)if(fin[i].Kj>fin[bi].Kj)bi=i;Z8>ord(N)Xc ci=bi;Y1=N;k>=1;--k){ord[Pm=K8[k][ci].Wu;ci=K8[k][ci].Xw;}Zd ord;}Vn Z0=Ui;Zb it=0;it<5&&Zw<Z2;++it Qh Wj=Qm+(U0?s.G:K5.G));Z4 p=solveLinear(Wj,Z0)Zq p.Xs)Xi ll c=Uv Vn prevBest=U5;Qj(s,p)Zq c>B)Z0=Y2 1e6,Z0*2.5+0.5);Vk Z0>Ui)Z0=Xj Ui,0.5*(Ui+Z0));Vk it>=1&&fabs(U5-prevBest)<We)Xi}}Zc main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Vj TL=atof(envs("ROUTE_TL","4.75"));RNG Va(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);readAll();N Pj;L0=Xt;B=Xt;Qv.U3(N);O.U3(N);L4.U3(N);POUT.U3(N);Bd=0;Vb){Qv[i]=readReal();O[i]=Xt;L4[i]=Xt;POUT[i]=Xt;Bd+=Qv[i];C0+=L4[i]*L0+O[i]*POUT[i];}SR.assign(Zx)N*N,0)Pz]=Y2 B3,100000u)Pz]|=Y2 B3,1000u)<<17;Zc M Pj;Kz.Wy,{});V7.Wy,{})Y0 e=0;e<M;e++Jd Pj-1,v Pj-1;Kz[u].Kw;Cp.Zm u);}lo.U3(N);hi.U3(N);Vb){lo[i]Pj-1;hi[i]Pj-1;}U=Bd+100.0*(H3);Xm=Ui/Cm)B;Pd;Vb)Cd}Vn maxRowS Qw Uc<N;a++Qh m Qw Ht<N;b++)m=Xj m,sv(W1);maxRowS+=m;}L9=Xj Ui,Bd+0.7*maxRowS);toll=.15;slotPrices();K4(Ui/L9);Ux;Cs>Q0;Z8>edf=Ku[](Zc,W3 Vu(v);}H1 edf.Xs||!X4(edf)){Vy none(N,0);edf.clear();edfFrom(none,0,&edf);}Pl"edf",edf}H1 N>1)Pl"sidney",Qz(sidneyOrder(Y2 TL*0.14,Zw+0.55)))}H1 N>1)Pl"nn",Ku[](
Zc X1,W3 X1<0?1e-9*Vu(v):wEdge(Pk;})})Vn Qq=Pe(N>1&&N<=600)Pl"cc",Qz(cycleCoverPath(Qq))}H1 N>10)jointSeeds(Q0,Va,TL*0.13);Zo Jj;Yq have=Zp Za bestSeedF=-Z9;ll Wc=numeric_limits<ll>::Xj)Zj Z4&[name,p]:Q0 Y8!X4(p))Zf ll c=Uv Vn f=scoreF(p);Yq better=!have||(c<=B&&(Wc>B||f>bestSeedF))||(c>B&&Wc>B&&c<Wc)Zq better){Jj.Wo p);have=Kl bestSeedF=f;Wc=c;}Ve!have Y8!X4(edf))Zd 1;Jj.Wo edf);}Yp(Jj);Yq exact=N<=10&&smallSearch(Jj,TL*0.8)Zq N>=2&&!exact){exactBudget(Jj);exactWindowDP(Jj,Y2 TL*0.25,Zw+0.45)H1 Jj.Y9>B){Hg(Jj,Va,7,1,1e10,TL*0.2)Y0 Jn=0;Jn<8&&Jj.Y9>B&&Zw<TL*0.18;++Jn)mergeChains(Jj,Va,0,N,1e6)Y0 restart=0;Jj.Y9>B&&Zw<TL*0.96;++restart){Zo Tq=Jj;if(restart%3==1){Zh Z4&p=Q0[Zt(Q0 Yl)].Xw;if(X4(p))Tq.Wo p);}budgetPhase(Tq,Va,Y2 TL*0.96,Zw+TL*0.065)H1 Tq.Y9<Jj.Y9)Jj=Ls(Tq)Zq Jj.Y9>B)Hg(Jj,Va,7,1+Zt(5),1e10,TL*0.96);}}Yp(Jj);{Zc mobility=0;U2)mobility+=hi[i]-lo[i]Vn cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;anneal(Jj,Va,TL*(N<50?.962:cutoff),.7);Jj=U0?Jj:K5;if(N>=50&&!U0 Qh tm=Zw Zq Hm)Ct.945,tm+TL*0.05));buildNetEdges()Vn preBF=U5;Ze Band w;w.apply(Jj,Va,TL*.98)Zq Hm&&U5>preBF+We&&Zw<TL*.990){Jj=K5;Ct.992,Zw+TL*0.015),Pc,Hm-960));}}}Zo s=U0?Jj:K5;polish(s,TL*0.994)Zq!U0&&Zw<TL){s=K5;polish(s,TL);}}Qs&out=U0?Jj.p:K5.p;string buf Qe){buf+=to_string(out[Bf?H3-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;}
