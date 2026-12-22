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
#define Zi ;for(
#define Zj uint32_t
#define Zk State&s
#define Zl junction
#define Zm push_back(
#define Zn uint64_t
#define Zo elapsed()
#define Zp WindowPenalty
#define Zq State
#define Zr ;if(
#define Zs (size_t
#define Zt false;
#define Zu shortlist
#define Zv rng.range
#define Zw size_t
#define Zx deadline
#define Zy pressure
#define Zz price
#define Z0 unsigned
#define Z1 best
#define Z2 range
#define Z3 auto
#define Z4 v=0;v<N;
#define Z5 s.p
#define Z6 Zg<Zc
#define Z7 Ze inline
#define Z8 numeric_limits<Za>::infinity()
#define Z9 ){Zc
#define Ya Zb i=0;i
#define Yb Zd Zt
#define Yc Ze void
#define Yd Zb u=0;u<N;u++)
#define Ye Zb u=0;u<N;u++
#define Yf Zk,Zh Move&m
#define Yg s.pos
#define Yh s.invQG
#define Yi Zb k=0;k
#define Yj .size()
#define Yk [505]
#define Yl begin()
#define Ym offerBest(s);
#define Yn s.PO
#define Yo Zb u=0;u<N;
#define Yp Zd true;
#define Yq struct
#define Yr void
#define Ys bool
#define Yt Zh Zk
#define Yu s.PP
#define Yv ;Zb
#define Yw offerBest
#define Yx width
#define Yy min(
#define Yz BEST.p.empty()
#define Y0 ){if(
#define Y1 else
#define Y2 count
#define Y3 precedenceBlock(s
#define Y4 next
#define Y5 (Zc a,Zc b
#define Y6 prefix
#define Y7 while(IN[IP]>='0'&&IN[IP]<=
#define Y8 while(
#define Y9 sizeof(Zc)
#define Xa ;Zc
#define Xb cost
#define Xc weight
#define Xd __builtin_ctzll
#define Xe distance
#define Xf right
#define Xg max(
#define Xh break;
#define Xi Z9 a=m.a,b=m.b,c
#define Xj recent
#define Xk impossible
#define Xl 524287)
#define Xm INV_B
#define Xn value
#define Xo diff
#define Xp fraction
#define Xq mainPass
#define Xr Zb j=0;j
#define Xs readInt()
#define Xt )Zf Zc
#define Xu second
#define Xv m.type
#define Xw [&](Zc
#define Xx start
#define Xy front
#define Xz last
#define X0 left
#define X1 Z5[k]
#define X2 validOrder
#define X3 side
#define X4 Zh Za
#define X5 preferred
#define X6 forbidden
#define X7 RNG&rng
#define X8 Ze Zc
#define X9 rng.Y4()
#define Va rng
#define Vb 1.0/Xg 1.0,Qsum+
#define Vc total
#define Vd iters
#define Ve __builtin_ctz
#define Vf Ze Za
#define Vg Y1 if(
#define Vh int16_t
#define Vi 131071)
#define Vj }if(
#define Vk scale
#define Vl hi[v]
#define Vm ;Za
#define Vn delta
#define Vo netEdgeTotal
#define Vp &65535
#define Vq lo[v]
#define Vr applyMove(s,m)
#define Vs mask
#define Vt >>17)
#define Vu smithRatio
#define Vv before
#define Vw PIN[v]
#define Vx slope
#define Vy Zb Z4
#define Vz Yg[v]
#define V0 pred[v]
#define V1 fullCost(p)
#define V2 Zh Zc
#define V3 Zg<char>
#define V4 -0.002*rv
#define V5 pred
#define V6 coalFwd
#define V7 Zb k
#define V8 constexpr Zc
#define V9 m.c
#define Ua x=Z5[a],y=Z5
#define Ub m.a
#define Uc Ya<N;i++
#define Ud Yv a=0;a<N;
#define Ue Move
#define Uf empty()
#define Ug )Zf Za
#define Uh a=0;a
#define Ui deltaF(s,m
#define Uj (IN[IP++]-'0')
#define Uk frac
#define Ul clamp(
#define Um considerRoute(s,p)
#define Un dGi;s.Ei+=m.dEi;s.syncGE(
#define Uo coalBwd
#define Up units
#define Uq chain
#define Ur Za Zz,Za Zy
#define Us Yn[b]-Yn[a]
#define Ut .001+38*Yy.01,Yh)
#define Uu s.at
#define Uv Z5[i
#define Uw prepareIncoming()
#define Ux Yu[b]-Yu[a]
#define Uy 1.0
#define Uz accepted
#define U0 makeCandidates()
#define U1 r.Z2
#define U2 IN[IP]==
#define U3 v:succ[u]
#define U4 Ya<N;++i
#define U5 Vy v++)if(rem[v]
#define U6 (Zc)
#define U7 ;Yi<N;k++
#define U8 resize
#define U9 bits
#define Wa BEST_F
#define Wb invT
#define Wc freeAll
#define Wd multiplier
#define We reject
#define Wf memory0
#define Wg tokens
#define Wh offset
#define Wi fill_n
#define Wj bestSeedCost
#define Wk u][v]
#define Wl 1e-12
#define Wm order
#define Wn cur
#define Wo key
#define Wp carry
#define Wq feasibleSamples
#define Wr Z7 Ys
#define Ws ;}Zc
#define Wt V7=a;k<b;k++
#define Wu deltaBlock(s,m)
#define Wv Vw+O[v]*POUT[v]
#define Ww len
#define Wx pos
#define Wy depth
#define Wz BADN
#define W0 cells
#define W1 first
#define W2 size
#define W3 __builtin_popcountll
#define W4 init(
#define W5 >>32)
#define W6 assign(N
#define W7 Zp::Xe
#define W8 k+1]
#define W9 s,m)
#define Qa Zc v){Zd
#define Qb Xb+=m.dC;s.Gi+=m.Un)
#define Qc Vx=Vb(Yz?s.G:BEST.G)
#define Qd rebuild
#define Qe prevDepth
#define Qf costPrice
#define Qg incumbent
#define Qh candidate
#define Qi 1ULL<<
#define Qj .jobs
#define Qk Va.uni()
#define Ql rank
#define Qm row
#define Qn swap
#define Qo prev
#define Qp ){Za
#define Qq hi[u]
#define Qr end()
#define Qs a,b)
#define Qt memcpy
#define Qu coverBound
#define Qw win
#define Qx val
#define Qy parent
#define Qz Z9 u
#define Q0 Zh Z6>
#define Q1 ;memmove(p
#define Q2 atoi(envs(
#define Q3 =0;Zb
#define Q4 cutoff=Xg 0.,ans.Wo-noise)-center
#define Q5 solveLinear(Vx,Zz)Zr p.Uf)Xh ll c
#define Q6 repairToward
#define Q7 seeds
#define Q8 alpha
#define Q9 prior
#define Ja feasibleMove
#define Jb from
#define Jc shift
#define Jd dueOrder
#define Je layer
#define Jf selected
#define Jg m.dGi
#define Jh Zc((
#define Ji m.dEi
#define Jj m.b
#define Jk Xj.Y2
#define Jl Yv Z4++v
#define Jm )Zh{Zd
#define Jn u,v)
#define Jo need[v]
#define Jp solveLinear=[&](Za Vx,Za Zz)->Z6
#define Jq >>19)
#define Jr alternatives(s);U0;initQ(Zu);Uw
#define Js pass
#define Jt edgeScale
#define Ju coin
#define Jv span
#define Jw available
#define Jx mustFresh
#define Jy nxtL
#define Jz Z9 v
#define J0 Y5){Zd
#define J1 Z5.data()
#define J2 s,Va,m
#define J3 Zo>=Zx)Zd
#define J4 refreshValues(s);refreshBad(s)
#define J5 v=0;Y7'9')v=v*10
#define J6 x=Z5[p1],y=Z5[p2
#define J7 Yf Xi=m.j,d=V9+1
#define J8 bestV
#define J9 PREFN
#define Ka nth_element
#define Kb short
#define Kc netEdgeFreq
#define Kd netStrength
#define Ke job
#define Kf Ze Z6
#define Kg Ze Ys
#define Kh Vy++v
#define Ki lo[u]
#define Kj r.Y4()
#define Kk Zi Zw i=0;i
#define Kl ;Zh Zj M=0x1FFFFu;Jg=Jh n1&M)
#define Km 56&15)<activeP&&na)u=active[(
#define Kn .001
#define Ko BEST
#define Kp Mask
#define Kq m.dC
#define Kr p[k]
#define Ks O[v]
#define Kt Yg[u]
#define Ku Wn,Yy TL*
#define Kv y==x||y==x+1)Yb
#define Kw changed
#define Kx .000002
#define Ky ranking
#define Kz choices
#define K0 scheduleBy(
#define K1 Zm v)
#define K2 N-1
#define K3 Zk,Zp&w
#define K4 Xj.Y4[u][
#define K5 Zz=Yy 1e6,Zz*2.5+0.5);Vg Zz
#define K6 succ
#define K7 flow
#define K8 remCount
#define K9 lambda
#define Ha precedenceSwap
#define Hb edgePrices
#define Hc credit
#define Hd gain
#define He trace
#define Hf high
#define Hg unit
#define Hh generation
#define Hi minbin
#define Hj improved
#define Hk costWeight
#define Hl frontierSearch
#define Hm true;
#define Hn Za Zx
#define Ho ~0ULL
#define Hp (Zj)
#define Hq back()
#define Hr template<class
#define Hs net.n
#define Ht Xq&&Zu
#define Hu Qw.Vc
#define Hv N;++k
#define Hw crossed[u]
#define Hx bitOf[k]
#define Hy pair<Zc,Zc
#define Hz b=0;b
#define H0 temp+(b-a)
#define H1 Z9 p1=Ub,p2=V9
#define H2 Ue m Zr!propose(J2)Ug d=Ui
#define H3 Za)Gi*0.001;E=(Za)Ei*0.001
#define H4 ;Ji=Jh n1 Vt+(n2 Vt+(n3 Vt
#define H5 Ji+=Jh t Vt+(z Vt)-Jh l Vt
#define H6 Wp>=0?Wp:coins[X9&4095]/Wb
#define H7 )Zr
#define H8 )if(
#define H9 ){Z3
#define La &&Zo<Zx
#define Lb (branch?Xu:Z1)
#define Lc Zh Yf Xi=V9,lenA=b-a,lenB
#define Ld seen
#define Le exactWindowDP
#define Lf ==0
#define Lg (Za
#define Lh >>16
#define Li Xg 0
#define Lj s.Xb
#define Lk ]Zr v<0)Yb
#define Ll Yt,RNG&r,Ue&m
#define Lm ;Zj e=Zl[x][y]
#define Ln DPCAP
#define Lo ctx
#define Lp ANC_W
#define Lq indeg
#define Lr place
#define Ls fresh
#define Lt merit
#define Lu extension
#define Lv chainStep
#define Lw Z7 Za
#define Lx Yb Zc
#define Ly dest]
#define Lz Z9 w=Li,Xg LOK[j]-sh,HIK
#define L1 Zg<Za
#define L2 std::move
#define L3 ;}Y1
#define L4 refresh(s
#define L5 Z5.Yl
#define L6 Zz,Zy
#define L7 tableQ[u]
#define L8 [i])
#define L9 i][j]
#define Ta Xw i,Zc j
#define Tb -Jh o1 Vt+(o2 Vt+(o3 Vt
#define Tc Zr t>Zx)Xh Za Uk=(t-Xx)
#define Td Uy)Zz=Xg Uy,0.5*(Uy+Zz)
#define Te PIN
#define Tf ANC_BS
#define Tg DESC_BS
#define Th placed
#define Ti listSchedule
#define Tj QG_EST
#define Tk feasibleSwap
#define Tl gammaX
#define Tm old
#define Tn update
#define To reverse
#define Tp origin
#define Tq retried
#define Tr stop
#define Ts target
#define Tt soft
#define Tu closeWindows
#define Tv stride
#define Tw Zc(Te L8,Vh(lo L8,Vh(hi L8
#define Tx MAX_ST
#define Ty touched
#define Tz attempt
#define T1 logq(G
#define T2 0;Za
#define T3 V9+1
#define T4 tax[Wk
#define T5 .002*rv
#define T6 minv[j]
#define T7 )Zf if(
#define T8 invQ[v]
#define T9 a<0||b
#define Ba Ub=a;Jj
#define Bb Uq[1]Qj
#define Bc w[Zs)a*n+nxt
#define Bd ;mx=Xg mx,w);sum+=w*Xc
#define Be V2 W2=1<<N;Zg<ll>Lo(W2
#define Bf rev
#define Bg bid
#define Bh gap
#define Bi -Yn
#define Bj i+1
#define Bk Wx=__builtin_popcount
#define Bl (1<<v)
#define Bm BADA[U1(Wz)]
#define Bn p+x,Y9*y)
#define Bo s.Qd(Ub,V9);
#define Bp SR[Zs)a*N+b]
#define Bq Jg+=Jh t&Vi+(z&Vi)-Jh
#define Br Qsum
#define Bs 0.0
#define Bt Jj-Ub,y=T3-Jj,t Yk Zr x
#define Bu mirrored
#define Bv canBeAdj
#define Bw priority
#define Bx incoming
#define By smithWithin
#define Bz base
#define B1 copy
#define B2 cheapest
#define B3 crossVal
#define B4 shock
#define B5 scal
#define B6 timeoutR
#define B7 bound
#define B8 ratio
#define B9 begin
#define Ca earliest
#define Cb bestLast
#define Cc mustBitMask
#define Cd }Yc
#define Ce Zb v
#define Cf -Yu
#define Cg Yk Yk
#define Ch readMilli()
#define Ci 0;Zc
#define Cj Yt,X7
#define Ck -1;Za
#define Cl BESTV[a]
#define Cm Yv m=1;m
#define Cn (e&Xl*Kn*Yh
#define Co w=0;w<W;w++
#define Cp data0[i]={Zc(O L8,Tw
#define Cq i=K2;i>=0;i--Qz=topo
#define Cr Kk<q Yj;i++)for(Z3&e
#define Cs 7)<oldP&&Jk>=4){v=K4
#define Ct t,Y9*x)L3{Qt(t,Bn Q1
#define Cu add
#define Cv ans
#define Cw }Zd
#define Cx ++Z9
#define Cy skipWs()
#define Cz (Vd&8191)Lf
#define C0 Zg<pair<string,Z6>>
#define C1 ++Js){U4 Qp Z1=-1e6
#define C2 e.cap>Wl&&lvl[e.to]
#define C3 Jl)Zb u:V0)Jo|=1<<u
#define C4 Jh o1&M)+(o2&M)+(o3
#define C5 [i]-res[j]:Xc[L9-Bg
#define C6 Yb Xv=2;Ba=b;V9=d-1
#define C7 ;Bq l&Vi+(h&Vi);H5+
#define C8 anchorCost
#define C9 PREF
#define Pa bias
#define Pb estimateT0
#define Pc backup
#define Pd center
#define Pe counts
#define Pf Zc k
#define Pg propagateWindows()
#define Ph 0;if
#define Pi };Yq
#define Pj 1;if
#define Pk w.Y6
#define Pl =U6 Xs
#define Pm Xz,v)
#define Pn Q7.Zm{
#define Po t-1]
#define Pp Uv-1]
#define Pq atof(envs(
#define Pr w.Vn(s
#define Ps (k<64?a:b)
#define Pt ready.push({Vl,v})
#define Pu *Xm,-0.5*Vk,2.0*Vk
#define Pv Yv X3=0;X3<2;X3 Cx
#define Pw J0(T9<0)?Bs:Lg)(Bp
#define Px Y0!(k&3)&&Zo>Tr)Xh
#define Py V7=K2;k>=0;--k){Kr
#define Pz p=J1+Ub,x=Bt<y){Qt
#define P0 x=Js%2?Bg[i]:res[i
#define P1 ;Zj l=sr(x,v),h=sr
#define P3 ,z=sr(y,v)C7(h Vt)
#define P4 j++Lz[j]+sh))Bd[j]
#define P5 Kk<Zs)N*N;i++)SR[i
Yq RNG{Zn s;explicit RNG(Zn x):s(x?x:88172645463325252ULL){}Zn Y4(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Za uni(){Zd(Y4()>>11)*(Uy/9007199254740992.0)Ws Z2(Zc n){Zd U6(((Y4()W5*(Zn)Hp n)W5;}};Ze Zh char*envs(Zh char*k,Zh char*d){Zh char*v=getenv(k);Zd v?v:d;}Ze V3 IN;Ze Zw IP=0;Yc readAll(){IN.U8(1<<22);Zw Ww=0 Zi;;Y0 Ww==IN Yj)IN.U8(IN Yj*2);Zw r=fread(IN.data()+Ww,1,IN Yj-Ww,stdin)Zr r==0)Xh Ww+=r;}IN.U8(Ww);IN.Zm 0);Cd Cy{Y8 IN[IP]&&(U2' '||U2'\n'||U2'\r'||U2'\t'||U2'\v'||U2'\f'))IP++;}Ze ll Xs{Cy;ll J5+Uj;Zd v;}Ze Zj Ch{Cy;Zj J5+Hp Uj;v*=1000;if(U2'.'){IP++;Zj Vk=100;Y7'9'){v+=Vk*Hp Uj;Vk/=10;}Cw v;}Vf readReal(){Cy Vm J5+Uj Zr U2'.'){IP++Vm f=0.1;Y7'9'){v+=Uj*f;f*=0.1;}Cw v;}X8 N;Ze ll L0,B;Ze L1>Qv;Ze Zg<ll>O,Te,POUT;Ze Zg<Zj>SR;Ze Zg<Z6>>K6,V5;Kf>lo,hi;Vf Br,U;Z7 Zj sr J0(T9<0)?0u:Bp;}Lw sv Pw&0x1FFFFu)*0.001;}Lw rv Pw Vt*0.001;}Lw logq(Za G){Zd U==0?Bs:log(Xg Br+G,Wl));}Vf Xm=Uy;X8 Ln=40,DPIT=8,DPBEAM=60000,POSTDP=1,DPSWEEP=3;Vf DPT=0.35,DPSLK=0.9;Lw dlogqFast(Za G,Za invQG,Za dG Y0 U==0)Zd Bs;if(invQG>Uy||Br+G+dG<Uy)Zd T1+dG)-T1)Vm x=dG*invQG;if(x>=0.05||x<=-0.05)Zd T1+dG)-T1);Zd x*(Uy-x*(0.5-x*(Uy/3.0-x*0.25)));}Lw fastAccept(Za z Qp zc=z>-20.0?z:-20.0;zc=zc<Bs?zc:Bs;int32_t U9=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Qt(&r,&U9,sizeof r)Vm v=z>-20.0?Lg)r:Bs;Zd z>=Bs?Uy:v;}Kg Bu;Ze ll C8;Ze ll fullCost(Q0&p){ll Lo=0,c=C8;Zb a:p){c+=Te[a]*Lo;Lo+=O[a];Cw c;Cd fullGEi(Q0&p,ll&Gi,ll&Ei){Gi=Ei=0;Yi+1<N;k++){Zj v=SR[Zs)Kr*N+p[W8];Gi+=v&0x1FFFFu;Ei+=v>>17;}Cd fullGE(Q0&p,Za&G,Za&E){ll Gi,Ei;fullGEi(p,Gi,Ei);G=(H3;}Vf scoreF(Q0&p Qp G,E;fullGE(p,G,E);Zd T1)-Lg)V1/Lg)B-0.002*E;}Kg X2(Q0&p Y0(Zc)p Yj!=N)Yb Z6>Wx(N,-1)U7 Y0 Kr<0||Kr>=N||Wx[Kr]!=-1)Yb Wx[Kr]=k;}Yd{if(Wx[u]<Ki||Wx[u]>Qq)Yb Zb U3)if(Wx[u]>=Wx[v])Yb}Yp}Yq Data{Zc o,p;Vh e,l;};Ze Data data0 Yk;Kf>topo;X8 Lp=0;Ze Zg<Zn>Tf,Tg;Wr isAnc J0(Tf[Zs)a*Lp+(b>>6)]>>(b&63))&1ULL;}Wr hasInter Y5){Zh Zn*da=&Tg[Zs)a*Lp],*ab=&Tf[Zs)b*Lp]Yv w=0;w<Lp;++w)if(da[w]&ab[w])Yp Yb}Wr Bv J0 a!=b&&!isAnc(Qs&&Xg lo[a]+1,lo[b])<=Yy hi[a]+1,hi[b])&&!hasInter(Qs;Cd Pg{Z6>Lq(N,0);Yd Zb U3)Lq[v]++;topo.clear();Z6>st;Yd if(!Lq[u])st.Zm u);Y8!st.Uf Qz=st.Hq;st.pop_back();topo.Zm u)Yv U3 H8--Lq[v]Lf)st.K1 Ws W=(N+63)/64;Lp=W;Zg<Zn>desc(Zs)N*W,0),anc(Zs)N*W,0)Yv Cq[i]Yv U3){desc[Zs)u*W+v/64]|=Qi(v%64)Yv Co)desc[Zs)u*W+w]|=desc[Zs)v*W+w];}}Uc Jz=topo[i]Yv u:V0){anc[Zs)v*W+u/64]|=Qi(u%64)Yv Co)anc[Zs)v*W+w]|=anc[Zs)u*W+w];}}Tf=anc;Tg=desc;Z3 members=[&](Zh Zg<Zn>&bs,Zc u){Z6>out;Zb Co){Zn x=bs[Zs)u*W+w];Y8 x Z9 b=Xd(x);out.Zm w*64+b);x&=x-1;}Cw out;}Yv round=0;round<4;round++){Ys Kw=Zt Zb Cq[i];Z6>d=members(desc,u)Zr d.Uf)Zf Z6>hs;Ce:d)hs.Zm Vl);sort(hs.Yl,hs.Qr)Xa Z1=Qq Zi Zw k=0;k<hs Yj;k++)Z1=Yy Z1,hs[k]-U6(k+1)H7 Z1<Qq){Qq=Z1;Kw=Hm}}Uc Jz=topo[i];Z6>a=members(anc,v)Zr a.Uf)Zf Z6>ls;Zb u:a)ls.Zm Ki);sort(ls.rbegin(),ls.rend())Xa Z1=Vq Zi Zw k=0;k<ls Yj;k++)Z1=Xg Z1,ls[k]+U6(k+1)H7 Z1>Vq){Vq=Z1;Kw=Hm}Vj!Kw)Xh}}Kg edfFrom(Zh V3&Th,Zc Xx,Z6>*out=nullptr){Z6>Lq(N,0);Yd if(!Th[u])Zb U3)Lq[v]++;Zg<Z6>>bucket(N+1);priority_queue<Hy>,Zg<Hy>>,greater<Hy>>>ready;Z3 release=Xw v,Pf Y0 Vq<=k)Pt;Y1 bucket[Vq].K1;};Yd if(!Th[u]&&Lq[u]Lf)release(u,Xx)Yv k=Xx;k<N;k++){Ce:bucket[k])Pt;bucket[k].clear(H7 ready.Uf)Yb Z3[h,v]=ready.top();ready.pop(H7 h<k)Yb if(out)out->K1 Yv w:K6[v]H8--Lq[w]Lf)release(w,k+1);}Yp}Hr Priority,class OnPick>Kf>Ti(Priority Bw,OnPick onPick){Z6>Bx(N),due(N),Wm;V3 Th(N)Jl){Bx[v]=V0 Yj;++due[Vl];}Yi
<Hv Z9 Y2=0,cut=k Zi;cut<N;++cut){Y2+=due[cut]Zr Y2>=cut-k+1)Xh}Zc Z1=-1,Xz=k?Wm.Hq:Ck Xn=-Z8 Jl Y0 Th[v]||Bx[v]||Vq>k||Vl>cut||Vl<k Ug x=Bw(Pm Zr x>Xn){Z1=v;Xn=x;}Vj Z1<0)Zd{};Wm.Zm Z1);Th[Z1]=1;--due[hi[Z1]]Yv v:K6[Z1])--Bx[v];onPick(Z1);Cw Wm;}Kf>K0 Zh function<Za(Zc,Zc)>&Bw){Zd Ti(Bw,[]U6{});}Kf>Q6(Q0&desired){Z6>Ql(N)U7)Ql[desired[k]]=k;Zd K0 Xw,Qa-Lg)Ql[v];});}Vf Tj=Uy;Lw wEdge J0 sv(Qs-0.002*Tj*rv(Qs;}Vf Vu(Qa Ks==0?1e18:Lg)Vw/Lg)Ks;}Yq Dinic{Yq E{Zc to;Za cap;Zc Bf;};Zg<Zg<E>>g;Z6>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Yr Cu Y5,Za c){g[a].Zm{b,c,U6 g[b]Yj});g[b].Zm{a,0,U6 g[a]Yj-1});}Ys bfs(Zc s,Zc t){fill(lvl.Yl,lvl.Qr,-1);lvl[s]=0;Z6>q{s}Cr:g[q[i]]H8 C2<0){lvl[e.to]=lvl[q[i]]+1;q.Zm e.to);Cw lvl[t]>=0;}Za dfs(Zc v,Zc t,Za f Y0 v==t)Zd f;Zb&i=it[v];i<U6 g[v]Yj;i++){E&e=g[v][i]Zr C2==lvl[v]+1 Qp d=dfs(e.to,t,Yy f,e.cap)H7 d>Wl){e.cap-=d;g[e.to][e.Bf].cap+=d;Zd d;}}Cw 0;}Za K7(Zc s,Zc t Qp f=0;Y8 bfs(s,t)){fill(it.Yl,it.Qr,0);Y8 Za d=dfs(s,t,1e300))f+=d;Cw f;}V3 sourceSide(Zc s){V3 Ld(g Yj,0);Z6>q{s};Ld[s]=1 Cr:g[q[i]]H8 e.cap>Wl&&!Ld[e.to]){Ld[e.to]=1;q.Zm e.to);Cw Ld;}};Kf>By(Zh V3&inSet){Z6>X0(N,0)Yv Z4 v++H8 inSet[v])Zb u:V0)if(inSet[u])X0[v]++;priority_queue<pair<Za,Zc>>pq;Vy v++H8 inSet[v]&&!X0[v])pq.push({Vu(v),-v});Z6>out;Y8!pq.Uf Jz=-pq.top().Xu;pq.pop();out.K1 Yv w:K6[v]H8 inSet[w]&&--X0[w]Lf)pq.push({Vu(w),-w});Cw out;}Kf>sidneyOrder(Hn){V3 rem(N,1)Xa K8=N;Z6>out;Y8 K8>0 La){Z6>avail;U5){Ys ok=Hm Zb u:V0)if(rem[u]){ok=Zt Xh}if(ok)avail.K1 Ws zero=-1;Ce:avail)if(Ks==0){zero=v;Xh}if(zero>=0){out.Zm zero);rem[zero]=0;K8--;Zf}Zc J8=avail[0]Yv v:avail)if(Vu(v)>Vu(J8))J8=v;V3 A(N,0);A[J8]=1;Za K9=Vu(J8),Vk=1;U5)Vk+=Vw+K9*Ks Yv iter=0;iter<40;iter Cx s=N,t=N+1;Dinic d(N+2)Vm Wx=0;U5 Qp w=Vw-K9*Ks Zr w>0){d.Cu(s,v,w);Wx+=w;}Vg w<0)d.Cu(v,t,-w)Yv u:V0)if(rem[u])d.Cu(v,u,1e300);}Za f=d.K7(s,t)Zr Wx-f<=1e-9*Vk)Xh V3 X3=d.sourceSide(s),C(N,0)Vm sp=0,so=Ci cnt=0;U5&&X3[v]){C[v]=1;sp+=Vw;so+=Ks;cnt++;Vj!cnt||so<=0)Xh Za nl=sp/so;if(nl<=K9*(1+Wl))Xh K9=nl;A=C;}Z6>part=By(A)Yv v:part){out.K1;rem[v]=0;K8--;}Vj K8>0)Ce:By(rem))out.K1;Zd out;Cd jointSeeds(C0>&Q7,X7,Hn){Zg<ll>extra(N*N),initial(N);Yo++u)Kh){ll inversion=Xg 0LL,Ks*Te[u]-O[u]*Vw);extra[u*N+v]=inversion;initial[v]+=inversion;}X4 prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zi Za Zz:prices Y0 Zo>Zx)Xh Z3 loss=initial;Z3 Xn=Xw Xz,Qa wEdge(Pm/Tj-Zz*Za(loss[v])/B+0.04*Qk/N;};Z3 picked=Xw u){Kh)loss[v]-=extra[u*N+v];};Z3 Wm=Ti(Xn,picked)Zr X2(Wm))Pn"joint",L2(Wm)});}}Kf>assignment(Zh L1>&w,Zc n,Za sign){X4 INF=Z8;L1>u(n+1,0),v(n+1,0),minv(n+1);Z6>p(n+1,0),way(n+1,0);V3 used(n+1)Yv i=1;i<=n;i++){p[0]=i;Zc j0=0;fill(minv.Yl,minv.Qr,INF);fill(used.Yl,used.Qr,0);do{used[j0]=1;Zc i0=p[j0],j1=T2 Vn=INF;X4*Qm=&w[Zs)(i0-1)*n]Yv j=1;j<=n;j++H8!used[j]Qp Wn=sign*Qm[j-1]-u[i0]-v[j]Zr Wn<T6){T6=Wn;way[j]=j0;Vj T6<Vn){Vn=T6;j1=j;}}Xr<=n;j++H8 used[j]){u[p[j]]+=Vn;v[j]-=Vn L3 T6-=Vn;j0=j1;}Y8 p[j0]!=0);do{Zc j1=way[j0];p[j0]=p[j1];j0=j1;}Y8 j0);Cw p;}Kf>cycleCoverPath(Za&Qu Z9 n=N+1;X4 FORBID=-1e7;L1>w(Zs)n*n,FORBID)Ud a++)Zb Hz<N;b++Y0!Bv(Qs)Zf w[Zs)a*n+b]=wEdge(Qs;}Vy v++Y0 Vq==0)w[Zs)N*n+v]=Ph(Vl==K2)w[Zs)v*n+N]=0;}Z3 p=assignment(w,n,-1);Z6>nxt(n)Yv j=1;j<=n;j++)nxt[p[j]-1]=j-1;Qu Q3 Uh<n;a++)Qu+=Bc[a]];Z6>cyc(n,-1);Z3 label=[&](){fill(cyc.Yl,cyc.Qr,-1)Xa c Q3 s=0;s<n;s++H8 cyc[s]<0 Z9 x=s;Y8 cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;Cw c;}Xa ncyc=label();Y8 ncyc>1 Qp Z1=-Z8;Zc ba=-1,bb=-
1;Zb Uh<n;a++Qp wa=Bc[a]]Yv b=a+1;b<n;b++H8 cyc[a]!=cyc[b]Qp g=Bc[b]]+w[Zs)b*n+nxt[a]]-wa-w[Zs)b*n+nxt[b]]Zr g>Z1){Z1=g;ba=a;bb=b;}}}Qn(nxt[ba],nxt[bb]);ncyc=label();}Z6>path;Zb x=nxt[N];x!=N;x=nxt[x])path.Zm x);Zd path;}Yq Zq{Z6>p,Wx;Zg<ll>PO,PP;ll Xb=0,Gi=0,Ei=T2 G=0,E=0,invQG=Uy;Yr syncGE(){G=(H3;invQG=(Br+G>=Uy)?(Uy/(Br+G)):2.0;}Yr W4 Q0&perm){p=perm;Wx.W6,0);PO.W6+1,0);PP.W6+1,0);Qd(0,K2);Xb=V1;fullGEi(p,Gi,Ei);syncGE();}Yr Qd(Zc a,Zc c){V7=a;k<=c;k++){Wx[Kr]=k;PO[W8=PO[k]+O[Kr];PP[W8=PP[k]+Te[Kr];}}Za F(Jm T1)-Lg)Xb*Xm-0.002*E Ws at(Pf Jm(k<0||k>=N)?-1:Kr;}Pi Ue{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z7 Yr deltaBlock(Yt,Ue&m Xi=V9;Zc pa=Uu(a-1),x1=Z5[a],xb=Z5[b-1],y1=Z5[b],yc=Z5[c],nc=Uu(c+1);Zj o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Kl+(n2&M)+(n3&M))-C4&M))H4)Tb);ll OA=Us,PA=Ux,OB=Yn[c+1]Bi[b],PB=Yu[c+1]Cf[b];Kq=OB*PA-OA*PB;}Wr precedenceBlock(Lc=c-b+Pj(lenA<=lenB){Wt)Zb y:K6[X1]Z9 q=Yg[y]Zr q>=b&&q<=c)Yb}}Y1{V7=b;k<=c;k++)Zb x:V5[X1]Z9 q=Yg[x]Zr q>=a&&q<b)Yb}}Yp}Wr feasibleBlock(Lc=c-b+1;Wt)if(k+lenB>hi[X1])Yb V7=b;k<=c;k++H8 k-lenA<lo[X1])Yb Zd Y3,m);}Z7 Yr applyBlock(Yf Z9*Pz(t,p,Y9*x)Q1,Bn;Qt(p+y,Ct+y,p,Y9*x);Qt(p,t,Y9*y);}Bo}Z7 Yr deltaSwap(Yt,Ue&m H1;Zc J6],a=Uu(p1-1),b=Z5[p1+1],c=Z5[p2-1],d=Uu(p2+1);Zj o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Kl+(n2&M)+(n3&M)+(n4&M))-C4&M)+(o4&M))H4+(n4 Vt)Tb+(o4 Vt);ll OM=Yn[p2]Bi[p1+1],PM=Yu[p2]Cf[p1+1];Kq=(O[y]-O[x])*PM+O[y]*Te[x]+OM*Te[x]-O[x]*Te[y]-OM*Te[y];}Wr Ha(Zh Yf H1,J6]Yv z:K6[x]Z9 q=Yg[z]Zr q>p1&&q<=p2)Yb}Zb z:V5[y]Z9 q=Yg[z]Zr q>=p1&&q<p2)Yb}Yp}Wr Tk(Zh Yf H1,J6]Zr hi[x]<p2||lo[y]>p1)Yb Zd Ha(W9;}Z7 Yr applySwap(Yf){Qn(Z5[Ub],Z5[V9]);Bo}Z7 Zc pickDist(X7 Y0 N<=1)Zd 1;Zn r=X9;Zj hi32=Hp(r W5,lo32=Hp r;Zc lim=(lo32<3435973837u)?Yy K2,12):(K2);Zd 1+U6(((Zn)hi32*Hp lim)W5;}Ze Zg<Z6>>X5;Kf>C9,J9;Vf res Yk,Bg Yk,Xc Cg,Q8,bPrice,Tl;X8 Wy;Vf tax Cg,toll;Ze ll prof Cg;X8 lowP Yk,highP Yk;Yc slotPrices(){Ye Z9 l=0,n=0;ll a Yk Yv Z4 v++H8 u!=v Y0 isAnc(Jn||Vl<=Ki)++l;Vg!isAnc(v,u)&&Vq<Qq)a[n++]=Ks*Te[u]-O[u]*Vw;}sort(a,a+n);ll*p=prof[u];p[l]=0;Yi<n;++k)p[l+W8=p[l+k]+a[k]Xa x=lowP[u]=Xg l,Ki),y=highP[u]=Yy l+n,Qq);ll Bz=*min_element(p+x,p+y+1)Yv k=x;k<=y;k++)Kr-=Bz;}Yd Vy v Cx l=Xg lowP[u],lowP[v]-1),r=Yy highP[u],highP[v]-1)Zr l>r){T4=1e5;Zf}Z3 f=Xw k){Zd prof[u][k]+prof[v][W8;};Y8 l<r Z9 m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Y1 r=m;}T4=Xm*f(l);}Cd Hb(Za t){Q8=.72;bPrice=.55;Tl=.48;Wy=4;Yo++u)Kh)Xc[Wk=Bv(Jn?sv(Jn*t-T5(Jn-toll*T4:-1e9;Zb Js=0;Js<Wy;C1,Xu=Z1;Xr<N;++j Qp q=Js%2?Xc[j]C5[j]Zr q>Z1)Xu=Z1,Z1=q;Vg q>Xu)Xu=q;Vj Xu<-10)Xu=Z1<-10?0:Z1;Za&P0];x=.55*x+.45*(bPrice*Xu+(1-bPrice)*Z1);}}Cd alternatives(Yt){Zb Js=0;Js<2;C1;Xr<N;++j Y0 Yg[Js%2?i:j]==1+Yg[Js%2?j:i]Ug q=Js%2?Xc[j]C5[j];Z1=Xg q,Z1);Vj Z1<-10 Ug&P0];x=(x+Z1)*.5;}}Cd U0{X5.W6,{})Ud++a H9&Qm=X5[a]Yv Hz<N;++b)if(Bv(Qs)Qm.Zm b)Xa Y2=Yy 24,Zc(Qm Yj));partial_sort(Qm.Yl,Qm.Yl+Y2,Qm.Qr,Xw x,Zc y){Zd Xc[a][x]-Q8*Bg[x]>Xc[a][y]-Q8*Bg[y];});Qm.U8(Y2);}C9.assign(Zs)N*24,0);J9.W6,0)Ud++a){J9[a]=U6 X5[a]Yj;B1(X5[a].Yl,X5[a].Qr,C9.Yl+Zs)a*24);}}Yq LinkHistory{Zc Y4 Yk[16]Xa Y2=0,slot=0;Yr save(Yt){U4)Y4[Uv]][slot]=Uu(Bj);slot=(slot+1)&15;Y2=Yy Y2+1,16);}};Ze LinkHistory Xj;X8 V6 Yk,Uo Yk;X8 trust Yk,active Yk,na;X8 rare,activeP;Vf conf,Q9;Yc updateCoalitions(Cj Y0 N<4)Zd;Vf ev Yk,tmp Yk;Ya+1<N;++i Z9 a=Uv],b=Uv+1];ev[i]=sv(Qs*Yh V4(Qs Xa freq=0;Xr<Jk;j++)freq
+=Xj.Y4[a][j]==b;trust[a]=freq;ev[i]+=conf*(Kn+40*Yh)*freq/16.;tmp[i]=ev[i];}na=0;trust[Z5.Hq]=0;Xr<N;j++H8 trust[j]<rare)active[na++]=j;Zc qidx=((K2)*58)/100;Ka(tmp,tmp+qidx,tmp+(K2))Vm thr=tmp[qidx]Xa Xx=0;U4 Y0 Bj==N||ev[i]<thr||i-Xx+1>=16||!Zv(16)){V7=Xx;k<=i;++k){V6[X1]=i-k+1;Uo[X1]=k-Xx+1;}Xx=Bj;}}}X8 BADA Yk,Wz=0;Vf BESTV Yk;Yc refreshBad(Yt){Ze pair<Za,Zc>Wo Yk;Zc n=0;Yi+1<Hv Z9 a=X1,b=Z5[W8 Vm v=sv(Qs*Yh V4(Qs;Wo[n++]={v-Xg v,Cl)-Tl*Bg[b],a};}Wz=Xg 1,Yy n,N/10));Ka(Wo,Wo+Wz-1,Wo+n);Ya<Wz;++i)BADA[i]=Wo[i].Xu;}Kg propose(Cj,Ue&m,Z0 Zu=0){Zn r0=X9;Zj b0=Hp(r0 W5,b1=Hp r0;if(N>=5&&b0<(Zu?3650722201u:2018634629u)Z9 x=U6(((Zn)b1*Hp N)W5,y;{V2 xb=Yg[BADA[((b1 Lh)*Hp Wz)Lh]],msk=-U6((Wz!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}V2 px=Z5[x];Zh Zj cs=Yy Zu?Zu:24u,Hp J9[px]);Zn r1=X9 Xa prefDir=Ph(Zu&&Jk>=4&&(r1 W5<1073741824u Jz=Xj.Y4[px][Zv(Jk)Lk y=Vz;}Vg!cs||Hp(r1 W5<687194767u)y=U6(((Zn)Hp r1*Hp N)W5;Y1{Zj k1=1u+Hp(((Zn)Hp r1*cs)W5 Xa entry=C9[Zs)px*24+Zv(U6 k1)];y=Yg[entry&0xFFFF];prefDir=entry Lh;Vj Kv Zn r2=X9 Xa glim=(Zu||Hp(r2 W5<2576980378u)?Yy 6,N):N;Zc Bh=1+U6(((Zn)Hp r2*Hp glim)W5;Zh Ys lt=x<y;Ys sd=(r2&1ULL)!=Ph(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zr Zu&&((r2>>42)&7ULL)<3ULL Z9 clen=sd?V6[Z5[y]]:Uo[px];Bh=clen Ws a1=sd?x+1:Li,x-Bh+1),b1p=sd?y:x+1,c1=sd?Yy K2,y+Bh-1):y-1;Zc b2=sd?Yy x,y+Bh):Xg y+1,x-Bh+1);Xv=0;Ub=lt?a1:y;Jj=lt?b1p:b2;V9=lt?c1:x;Wu;Yp}if(N>=3&&b1<1073741824u Z9 p1=Zv(N),d=1+pickDist(Va),p2=p1+d;if(p2>=N)Yb Xv=1;Ub=p1;V9=p2;Jj=-1;deltaSwap(W9;Yp}Zj rl=Hp(X9 W5 Xa Ww=1+(rl>=2362232013u)+(rl>=3435973837u)Zr rl>=3951369912u)Ww=4+Zv(5)Xa d=pickDist(Va),i=Zv(N);Zh Ys fw=(X9&1ULL)!=0;Xv=0;Ub=fw?i:i-d;Jj=fw?i+Ww:i;V9=fw?i+Ww+d-1:i+Ww-Pj(Ub<0||Jj<=Ub||V9<Jj||V9>=N)Yb Wu;Yp}Wr four(Cj,Ue&m,Zc Yx,Zc Pa){Zn r=X9 Xa x=Zv(N),y Zr(r&7)<2&&Wz)x=Yg[BADA[Zv(Wz)]]Xa u=Z5[x]Zr(r&24)&&J9[u])y=Yg[C9[24*u+Zv(1+Zv(Yy 12,J9[u])))]Vp];Vg(r&32)&&Jk>=4 Jz=K4 Zv(Jk)Lk y=Vz L3 y=Zv(N)Zr Kv Zc a=Yy x+1,y),c=Xg x+1,y)Xa p=1+Zv(Yx),q=1+Zv(Yx)Zr(r&192)Lf)p=V6[Z5[y]],q=Uo[u]Zr((r>>12)&15)<(Z0)Pa)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q L3 b=a+p,d=c+q;if(T9>=c||d>N)C6;m.j=c;Z3 cross=Ta Z9 x=Uu(i-1),y=Uu(j-1),v=Uu(i),w=Uu(j)P1(y,w),t=sr(x,w)P3;};cross(a,c);cross(b,d);Kq=(Yn[d]Bi[b])*(Yu[c]Cf[a])-(Yu[d]Cf[b])*(Yn[c]Bi[a]);Yp}Wr fourPrec(Zh J7;Wt)Ce:K6[X1]H8 Vz>=b&&Vz<d)Yb V7=c;k<d;k++)Ce:V5[X1]H8 Vz>=b&&Vz<c)Yb Yp}Wr fourFeas(Zh J7;Wt)if(k+d-b>hi[X1])Yb V7=c;k<d;k++H8 k+a-c<lo[X1])Lx step=d-c-(b-a)Zr step)V7=b;k<c;k++H8 k+step<lo[X1]||k+step>hi[X1])Yb Zd fourPrec(W9;Cd fourApply(J7;Zc temp Yk;Z3 p=J1;B1(p+a,p+b,temp);B1(p+c,p+d,H0)Q1+a+(d-c),p+b,(c-b)*Y9);B1(temp,H0,p+d-(b-a));B1(H0,H0+(d-c),p+a);s.Qd(a,d-1);}Wr Ja(Zh Yf){Zd Xv==2?fourFeas(W9:Xv==0?feasibleBlock(W9:Tk(W9;}Z7 Yr applyMove(Yf Y0 Xv==2)fourApply(W9;Vg Xv==0)applyBlock(W9;Y1 applySwap(W9;s.Qb;}Lw deltaF(Zh Yf,Zc phase,Za Zz=Uy Y0 phase==0)Zd-Lg)Kq*Xm;X4 v=dlogqFast(s.G,Yh,Lg)Jg*0.001)-Zz*Lg)Kq*Xm-Lg)Ji*2e-6;Zd(Lj+Kq>B&&Kq>0)?-Z8:v;}Vf Pb(Cj,Zc phase Qp sum=Ci cnt Q3 it=0;it<4000&&cnt<600;it++){H2,phase)Zr d<0&&isfinite(d)){sum+=-d;cnt++;}Cw cnt?(sum/cnt)/0.9:1e-6;}Ze Zq Ko;Vf Wa=-Z8;Yc Yw(Yt Y0 Lj>B)Zd;Za f=s.F(H7 f>Wa){Wa=f;Ko=s;}Cd budgetPhase(Zk,X7,Hn){Zq B2=s;Za T0=Pb(s,Va,0),T=T0,Wb=Uy/T,Xx=Zo Zi long it=0;Lj>B;it++Y0(it&255)Lf Qp t=Zo Tc/Xg 1e-9,Zx-Xx);T=T0*pow(1e-4,Uk);Wb=Uy/T;}H2,0)Zr d<0&&Qk>=fastAccept(d*Wb)T7!Ja(W9)Zf Vr Zr Lj<B2.Xb)B2=s;}s=L2(B2);}Yq Zp{Ze V8 X6=1000000
;Ys Wc=Zt Zc Vc=0,Y6 Yk={},D Yk,Wd Yk;alignas(32)Vh LOK[528],HIK[528],Xc[528];Yr adjust(Yt){Yi<Hv Z9&w=Wd[X1];w=Ul w+(D[k]?2:-1),4,20);}W4 s);Yi<Hv)Y6[W8=Y6[k]+D[k];Vc=Y6[N];}X8 Xe(Zc v,Pf){Zd Xg{0,Vq-k,k-Vl});}Yr refresh(Yt,Pf Jz=X1;LOK[k]=Vq-k;HIK[k]=k-Vl;Xc[k]=Wd[v];D[k]=Xc[k]*Xe(v,k);}Yr W4 Yt){Yi<Hv)L4,k)Ws Vv(Zh Ue&m Jm Vc?Y6[T3]-Y6[Ub]:0;}Hr Reject>Ys run(Zc Jb,Zc to,Zc sh,Zc&Xo,Reject&We)Zh{Zb j0=Jb;j0<=to;j0+=16 Z9 mx=0,sum=Ph(j0+15<=to){Zb j=j0;j<j0+16;P4;}}Y1{Zb j=j0;j<=to;P4;}Vj mx>8)Yb Xo+=sum;if(We(Xo))Yb}Yp}Hr Reject>Zc Vn(Zh Yf,Zc Tm,Reject We)Zh{if(Wc)Zd 0;V2 a=Ub,b=Jj,c=V9;if(Xv==2 Z9 j=m.j,d=c+1,z=-Tm Zr!run(a,b-1,d-b,z,We)||!run(j,c,a-j,z,We)||!run(b,j-1,d-j-b+a,z,We))Zd X6;Zd z;Vj Xv Z9 Ua[c],u=Xe(x,c),v=Xe(y,a)Zr Xg Jn>8)Zd X6;Zd Xc[a]*u+Xc[c]*v-D[a]-D[c]Ws Xo=-Tm;if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)Zd X6 Zr!run(a,b-1,c-b+1,Xo,We)||!run(b,c,a-b,Xo,We))Zd X6;Zd Xo;}Yr Tn(Zh Yf,Zc Xo Y0 Wc)Zd;V2 was=Vc;Vc+=Xo;V2 a=Ub,c=V9;if(Xv==1){L4,a);L4,c)L3 V7=a;k<=c;++k)L4,k)Zr Vc){V7=was?a:0;k<=(was?c:K2);++k)Y6[W8=Y6[k]+D[k]Zr was&&Xo)V7=c+2;k<=N;k++)Y6[k]+=Xo;}}};Vf rent;Ze X4 blend=0.253,alive=1.29,valuePrice=1.16;Ze X4 drop=2.4;Yc rerank(Yt,Zc u Z9 i=Kt,Y2=T2 r=1./(Ut)Vm Wo[24],Vk=0.002+100.0*Yh;Zc*Qm=C9.data()+24*u;Ce:X5[u]Z9 j=Vz,p=Uu(j-1)Vm join=sv(Jn*Yh V4(Jn,lost=sv(p,v)*Yh V4(p,v)Xa dv=W7(v,i+(i<j)),du=W7(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yn[j]Bi[Bj],pm=Yu[j]Cf[Bj];dCv=Ks*pm-Vw*om;dCu=om*Te[u]-pm*O[u]L3{ll om1=Yn[Bj]Bi[j+1],pm1=Yu[Bj]Cf[j+1],om2=Yn[i]Bi[j],pm2=Yu[i]Cf[j];dCv=om1*Vw-pm1*Ks;dCu=O[u]*pm2-Te[u]*om2;}Za penV=Vk*Yy 0.5,0.06*dv)+Ul 0.65*Za(dCv)Pu)Vm penU=Vk*Yy 0.5,0.06*du)+Ul 0.65*Za(dCu)Pu)Xa entry=((penV<=penU?2:1)<<16)|v;Za forgone=p<0?0:lost-res[p]Vm Xn=join-rent*T4-Tl*forgone-(1-Tl)*Bg[v]*Q8-Yy penV,penU)-Vk*(0.25*abs(i-j)/N)Zr p>=0)Xn-=Q9*Vk*(trust[p]/16.0)Zr v==X5[u].Xy())Xn+=.35*Vk;Za z=join*r,reg=z-(Bg[v]+res[u])*r,di=abs(Bj-j),fee=r*T4 Vm pu=dCu*(r*Xm),pv=dCv*(r*Xm)Vm Lr=Ul Yy pu+.1*du,pv+.1*dv),-1.,3.)Vm Qw=.29*Yy 8.,.2*Yy du,dv))-.74*Yy 1.,.2*du)-.54*Yy 1.,.2*dv)Vm Ls=1.9*z+3.02*reg-1.16*Xg 0.,reg)-1.18*forgone*r-1.37*Yy 1.,fee);Ls+=Qw-.4*Yy 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X5[u].Xy());Ls-=alive*(p>=0?trust[p]/16.:0.);Ls-=valuePrice*(.39*Ul pu,-1.,3.)+.25*Ul pv,-1.,3.)-.24*Ul Yy pu,pv),-1.,2.)+.71*Lr+.51*Ul Lr,0.,2.));Xn=(1.-blend)*Xn*(r*4.9)+blend*Ls-drop*(Bj==j)Xa k=Y2++;Y8 k&&Wo[k-1]<Xn){Wo[k]=Wo[k-1];Qm[k]=Qm[k-1];--k;}Wo[k]=Xn;Qm[k]=entry;}}Vf initialExtraPrice(Yt Qp sum=Bs;Kh)sum+=abs(Za(Ks)*Yu[N]-Za(Vw)*Yn[N])*Xm;Zd Ul 0.003*N/(sum+0.1),0.45,4.0);}X8 tableQ Yk[32],slotsQ[25][32];Ze Zj Zl Cg;Yc fillQ(Zc u,Z0 sh Z9 cs=Yy sh,(Z0)J9[u]);Ya<32;++i Z9 h=slotsQ[cs][i];L7[i]=cs?C9[u*24+h]:u;}Cd initQ(Z0 sh){Ya<=N;i++)Zl[i][N]=Zl[N][i]=0;V7=1;k<=24;++k Qp prob=0,g=Ci j Q3 i=1;i<=k;++i)g+=Uy/i;Ya<k;++i){prob+=g/k;g-=Uy/(Bj);Y8 j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Yo++u){fillQ(u,sh)Jl)Zl[Wk=(sr(Jn&Vi+((sr(Jn Vt<<19);}}X8 oldP=2,GAP=6,coalP=3;Wr quick(Cj,Ue&m){Zn r=X9 Xa u=Jh Zn(Zj(r))*N)W5 Zr Zc(r>>Km(r Lh Vp)*na)Lh];Vg(r&3)Lf&&Wz)u=BADA[((r Lh Vp)*Wz)Lh]Xa x=Kt,e=L7[(r>>35)&31]Xa v=e Vp;if(Jh r>>47)&Cs((r>>56)*Jk)>>8 Lk e=v Ws y=Vz Zr Kv Ys X0=x<y;Ys X3=((e Lh)&&((r>>40)&3))?Ys(e Vt:Ys(r>>42&1)Xa Bh=1+Jh(r>>50 Vp)*GAP)>>14)Zr Jh r>>43)&7)<coalP)Bh=X3?V6[v]:Uo[u];{if(X3?(x+Zc(X0)<Vq-8||x+Zc(X0)>Vl+8):(y-Zc(X0)<Ki-8||y-Zc(X0)>Qq+8))Yb}Zc z=X3?y+Bh:x+1-Bh;Zc a=Ub=X0?Yy x+1,Li,z)):y;Zc b=Jj=X0?(X3
?y:x+1):Yy x,Xg y+1,z))Xa c=X0?Xg y,Yy N,z)):x+1;V9=c-1;Zc i=a?Z5[a-1]:N,j=Z5[b-1],k=Z5[c-1],A=Z5[a],D=Z5[b],C=c==N?N:Z5[c];Zj g=Zl[i][D]+Zl[j][C]+Zl[k][A],h=Zl[i][A]+Zl[j][D]+Zl[k][C];Jg=Zc(g&Xl-Zc(h&Xl;Ji=Zc(g Jq-Zc(h Jq;Kq=(Yn[c]Bi[b])*(Ux)-(Yu[c]Cf[b])*(Us);Yp}X8 crossed Yk[6],xc Yk,scan;Vf term,Jt;Ze Vh Lt Cg;Z7 Zc B3(Yt,Zc a,Zc c Qz=Z5[a-1],v=Z5[c-1],Ua[c];Zd Lt[u][y]+Lt[v][x]-Lt[u][x]-Lt[v][y];Cd pairCuts(Yt,Zc u Z9 a=Kt+1,n=0,k[6]Zr a<N)Zb z=0;z<J9[u];z Cx b=Yg[C9[24*u+z]Vp]Xa d=abs(b-a)Zr!b||d<2 Xt v=Z5[b-1],Ua[b]Xa A=W7(x,b)+W7(y,a)Xa B=W7(u,b-1)+W7(v,a-1)Xa g=B3(s,Qs-Zc(term*28000*Lg(d)/N+.16*Yy 9,Yy A,B)))H7 n>=6&&g<=k[5]Xt t=Yy n,5);Y8 t&&k[Po<g)k[t]=k[Po,Hw[t]=Hw[Po,--t;k[t]=g;Hw[t]=y;n=Yy 6,n+1);}xc[u]=n;}Wr braid(Ll,Zc Yx,Zc Pa Qz=U1(N),x=Kt+1 Zr!xc[u]||x>=N)Lx y=Yg[Hw[U1(1+U1(xc[u]))]]Zr x>y)Qn(x,y)Zr!x||x+1>=y)Lx a=0,b=0,c=0,d=T2 Z1=-1e99;Xr<scan;j++){Zn w=Kj Xa i=1+Jh(w W5*Yx)W5 Xa k=(w&15)<(Z0)Pa?i:1+Jh(w>>8 Vp)*Yx)Lh)Xa A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zr!A||A<0||B>=C||D>=N Xt f=w&16?B3(s,A,C):B3(s,B,D);ll Xb=(Yn[D]Bi[B])*(Yu[C]Cf[A])-(Yu[D]Cf[B])*(Yn[C]Bi[A])Vm q=f-Xb*Jt;if(q>Z1)Z1=q,a=A,b=B,c=C,d=D,Kq=Xb;Vj!a)C6;m.j=c;Z3 Cu=Ta Z9 x=Pp,y=Z5[j-1],v=Uv],w=Z5[j]P1(y,w),t=sr(x,w)P3;};Cu(a,c);Cu(b,d);Yp}Vf coins[4096];X8 multiK,nShift;Wr fan(Ll,Za Wb,Za Zz,Za slack,Za&Wp){Zn a=Kj,b=Kj Xa u=Jh Zn(Zj(a))*N)W5 Zr Zc(a>>Km(a Lh Vp)*na)Lh];Vg!(a&3)&&Wz)u=BADA[((a Lh Vp)*Wz)Lh]Xa i=Kt+1,e=L7[a>>35&31],v=e Vp;if(Zc(a>>46&Cs(a>>56)*Jk>>8 Lk e=v Ws j=Vz Zr i==j||i-1==j)Yb Ys X3=e Lh&&(a>>40&3)?Ys(e Vt:Ys(a>>42&1)Zr X3?W7(v,i-(i>j))>8:W7(u,j-(i<=j))>8)Lx x=i==N?N:Uv],y=!j?N:Z5[j-1];ll q=Yn[j]Bi[i],p=Yu[j]Cf[i]Vm P=Xm*Zz*p,Q=Xm*Zz*q;Zc Bh=Zc(a>>43&7)<coalP?(X3?V6[v]:Uo[u]):1+Jh(a>>50)*nShift)>>14)Xa mn=i<j?(X3?j+1:0):j+1,mx=i<j?(X3?N:i-1):i-Pj(mn>mx)Lx k=X3?Yy mx,j+Bh):Xg mn,i-Bh);Zj l=Zl[Wk,h=Zl[u][x]+Zl[y][v];X4 Vk=Yh*Kn;Za th=1/Wb,Z1=Ci kept=-1;Zb t=0;t<multiK;t Cx w=k+(X3?t:-t)Zr w>mx||w<mn)w=X3?mn+t-1:mx-t+Pj(w<mn||w>mx)Xh Zc o=w?Z5[w-1]:N,d=w<N?Z5[w]:N;Zj ge=l+Zl[y][d]+Zl[o][x],Tm=h+Zl[o][d]Xa dg=Zc(ge&Xl-Zc(Tm&Xl,dr=Zc(ge Jq-Zc(Tm Jq Vm Ju=coins[b&4095]*th;Za z=slack+dg*Vk-dr*2e-6-(Yn[w]Bi L8*P+(Yu[w]Cf L8*Q+Ju;if(z>Z1){Z1=z;Wp=Ju;kept=w;Jg=dg;Ji=dr;Xh}b>>=12;Vj kept<0)Yb k=kept;Ub=Yy{i,j,k});V9=Xg{i,j,k})-1;Jj=i+j+k-Ub-V9-1;Kq=(Yn[k]Bi L8*p-(Yu[k]Cf L8*q;Yp}X8 maxBlock,extendC;Kg lift(Yf,Zp&w,Za Ju,Ur,RNG&r Xi=T3;Ys Xf=b-a<c-b;if(Yy b-a,c-b)>4||c-a<3)Yb Zn keep[8]={};Z3&Qm=Xf?Tg:Tf;Z3 Cu=Xw v H9*p=&Qm[Lp*v]Yv z=0;z<Lp;z++)keep[z]|=p[z];}Xa l=Xf?b:a,h=Xf?c:b;V7=Xf?a:b;k<(Xf?b:c);k++)Cu(X1)Xa p Yk,t Yk,n=0,f=0;Ys spread=extendC&&U1(16)<extendC;Zc Qo=-1;Zb d=0;d<h-l;d Cx k=Xf?l+d:h-d-1,x=X1;Ys force=keep[x>>6]>>(x&63)&1 Zr!force&&spread&&k==Qo){force=Hm Cu(x);Vj force Y0 n>=maxBlock)Yb t[n++]=x;if(spread&&((Xf?V6[x]:Uo[x])>1))Qo=k+(Xf?1:-1)L3 p[a+f++]=x;Vj!n||!f)Yb if(Xf){B1(L5+a,L5+b,p+a+f);B1(t,t+n,p+c-n)L3{To(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);B1(L5+b,L5+c,p+a+n)Ws dg=0,de=0,Vn=-w.Vv(m),u=Uu(a-1),v=u;ll po=Yn[a],dc Q3 i=a;i<=c;i Cx x=i==c?Uu(c):p[i],y=Uu(i);Zj j=sr(u,x),k=sr(v,y);dg+=Zc(j&Vi-Zc(k&Vi;de+=Zc(j Vt-Zc(k Vt;u=x;v=y;if(i==c)Xh Zc d=W7(x,i)Zr d>8)Yb Vn+=d*w.Wd[x];dc+=(po-Yn[Yg[x]])*Te[x];po+=O[x];Vj Lj+dc>B||dg*Kn*Yh-de*2e-6-Zz*dc*Xm+Ju<=Zy*Vn)Yb B1(p+a,p+c,L5+a);s.Qd(a,c-1);Lj+=dc;s.Gi+=dg;s.Ei+=de;s.syncGE();w.Tn(s,m,Vn);Yp}Vf B4[65536],therm,baseNoise;X8 lenG,keepG;Kg heatBath
(Ll,Za Wb,Ur,Za&Wp Z9 a=(Wz&&U1(4)Lf)?(Yg[Bm]+1)%N:U1(N)Xa Ww=Yy N-a,U1(16)<keepG?V6[Z5[a]]:1+U1(lenG))Xa b=a+Ww,Ua[b-1],lo0=0,hi0=N-Ww;Zb i=a;i<b;i++Qz=Uv];lo0=Xg lo0,Ki-i+a);hi0=Yy hi0,Qq-i+a)Yv v:V5[u]H8 Vz<a)lo0=Xg lo0,Vz+1)Yv U3)if(Vz>=b)hi0=Yy hi0,Vz-Ww);Vj lo0>hi0)Lx l=Uu(a-1),h=Uu(b);Z3 Xn=Ta){Zj z=sr(i,j);Zd Zc(z&Vi*Yh*Kn-Zc(z Vt*2.e-6;}Vm Q8=Zz*Xm*(Ux),beta0=Zz*Xm*(Us)Vm c0=Xn(l,x)+Xn(y,h)-Xn(l,h)-Q8*Yn[a]+beta0*Yu[a];Z0 Vs=Kj Vp;Za T=therm/Wb,ss=Ci Wx=Ck Z1=c0+T*baseNoise*B4[Kj Vp]-Yy 2.e-3,Zy*8)Yv k=lo0;k<=hi0+Ww;k++Y0(k>=a&&k<=b)||(k<a?k:k-Ww)<lo0||(k<a?k:k-Ww)>hi0 Xt i=Uu(k-1),j=Uu(k)Vm z=Xn(i,x)+Xn(y,j)-Xn(i,j)-Q8*Yn[k]+beta0*Yu[k]Vm nx=B4[(Vs+k)Vp]*T;if(z+nx>Z1)Z1=z+nx,Wx=k,ss=nx;Vj Wx<0)Yb Ub=Yy a,Wx);V9=Xg b,Wx)-1;Jj=Wx<a?a:b;Wu;Wp=Xg 0.,ss);Yp}X8 invK,invQ Yk[12],nr Yk;Yc Uw{Vy v Cx n=T2 Ql[12];Yd{if(Xc[Wk<-1e6 Ug x=Xc[Wk-Q8*res[u]Xa t=Yy 11,n)Zr n==12&&x<=Ql[11])Zf Y8 t&&x>Ql[Po)Ql[t]=Ql[Po,T8[t]=T8[Po,t--;Ql[t]=x;T8[t]=u;n=Yy 12,n+1);}nr[v]=n;}}X8 layers;Vf Tp,Lu,recovery;Vf weightR,limitR,pruneR,B5;Ze array<ll,3>oldKey[24];X8 Qe;X8 tick,B6;Vf caution;X8 dead Cg;X8 nextK,stepK;Z7 Yr turn(K3,Zh Ue&m,Zc Xo Y0 w.Wc){Vr;Zd Ws*Pz(t,p,Y9*x)Q1,Bn;Qt(p+y,Ct+y,p,Y9*x);Qt(p,t,Y9*y)Ws was=w.Vc;w.Vc+=Xo;Zc Xx=was?Pk[Ub]:0;ll o=Yn[Ub],r=Yu[Ub]Yv k=Ub;k<=V9;k++Jz=X1;Z3&z=data0[v];Vz=k;Yn[W8=o+=z.o;Yu[W8=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Xc[k]=w.Wd[v];w.D[k]=b*Li,Xg l,h));Pk[W8=Xx+=w.D[k];Vj w.Vc Y0!was)fill(Pk+1,Pk+Ub+1,0)Zr!was)fill(Pk+V9+2,Pk+N+1,Xx);Vg Xo)V7=V9+2;k<=N;k++)Pk[k]+=Xo;}s.Qb;}Kg Tq;Kg Lv(K3,Zh Ue&m,Za room,Ur,Zc Wy Y0 Wy==Qe)Tq=Zt Zc Tm=w.Vv(m);oldKey[Wy]={Lj,s.Gi,s.Ei};Z3 no=[]U6{Yb}Xa v=Pr,m,Tm,no)Zr v==w.X6)Yb turn(s,w,m,v);room-=v*Zy;Zc cuts[3]={Ub,Ub+T3-Jj,T3}Xa g=Ck low=1e5;V7:cuts)if(k&&k<N Z9 x=Z5[k-1],y=X1 Lm Vm z=Cn-.002*((e Jq*Kn)-res[x]-Bg[y]Zr z<low)g=k,low=z;Vj g>0 Qz=Z5[g-1],v=Z5[g]Xa limit=Yy J9[u],stepK)Xa n=Yy invK,nr[v])Vm Z1=Wy?-Lu:0.,remain=T2 B7=Wy?-Lu-limitR*B5:0.;Za ceiling=Wy?pruneR*B5:0.;Ue more,Pc;Zc arg1=N,arg2=N;Zh Ys branch=Wy&&!Tq;Za Xu=Z1,Hc=0.;Zc Jv=limit+n;Zc trials=Jv?nextK:Ci z0=0,Ww=1;Zc a0=Z5[g-1],b0=Z5[g];Zj Tm=Zl[a0][b0]Yv t=0;t<trials;t+=2 Z9 z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;Zc i=g,j=g;if(z<limit)j=Yg[C9[u*24+z]Vp];Y1 i=Yg[T8[z-limit]]+1;Zc Bh=Ww Zr++z0==Jv)z0=0,++Ww;if(i==j||i==j+1 Xt a=Yy i,j),b=Xg i,j)Xa xi=i==g?a0:Pp,yi=i==g?b0:i==N?N:Uv],xj=j==g?a0:j?Z5[j-1]:N,yj=j==g?b0:Z5[j];Zj one=Zl[xi][yj],two=Tm+(i==g?Zl[xj][yj]:Zl[xi][yi]);ll po=Yn[i],pp=Yu[i],O2=Yn[j]-po,P2=Yu[j]-pp;Zc k0=i>j?Xg a+1,b-Bh):Li,a-Bh),k1=i>j?Yy b-1,a+Bh):Yy N,b+Bh)Pv k=X3?k1:k0;if(k==a||k==b)Zf Ue h;Zc L=h.a=Yy a,k),D=Xg b,k),C=h.b=a+b+k-L-D;h.c=D-Pj(L==Ub&&D-1==V9&&C==cuts[1]T7!w.Wc&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8)Xt xk=k?Z5[k-1]:N,yk=k<N?X1:N;Zj A=one+Zl[xj][yk]+Zl[xk][yi],Z=two+Zl[xk][yk];h.dGi=Zc(A&Xl-Zc(Z&Xl;h.dEi=Zc(A Jq-Zc(Z Jq;h.dC=(Yn[k]-po)*P2-(Yu[k]-pp)*O2;Za rem=room+h.dGi*Kn*Yh-Kx*h.dEi-h.dC*Zz*Xm;Zc d=w.Vv(h)Zr rem+Zy*d<=B7 Xt p=Pr,h,d,Xw z){Zd rem<=Zy*z+B7;}H7 p==w.X6||rem<=Zy*p+B7 Ug Qx=room+deltaF(s,h,1,Zz)Vm Hd=Qx-Zy*p;if(Hd<=B7)Zf array<ll,3>Wo{Lj+h.dC,s.Gi+h.dGi,s.Ei+h.dEi}Xa ix=Wy;Y8 ix<=Qe&&oldKey[ix]!=Wo)ix++Zr ix<=Qe T7 Hd>0 Y0!Y3,h))Zf turn(s,w,h,p);Yp}{Z3 weak=Xw x,Zc y Y0 x==N||y==N)Zd 0.;Za q=res[x]+Bg[y]Lm;Zd q-Cn+.002*((e Jq*Kn);}Vm opt=Xg{weak(xi,yj),weak(xj,yk),weak(xk,yi)});Hd+=Yy ceiling,weightR*opt)Zr Hd<=Lb Xt x=Z5[L],y=Z5[D-1]Zr tick-dead[x][y]
<B6)Hd-=caution*B5;if(Hd<=Lb||!Y3,h)T7 Hd>Z1 Y0 branch)Pc=more,Xu=Z1,Hc=remain;Z1=Hd;more=h;remain=Qx;arg1=x;arg2=y;}Vg h.a!=more.a||h.b!=more.b||h.c!=more.c){Pc=h;Xu=Hd;Hc=Qx;}B7=Xg B7,Lb-ceiling);}}Vj more.b Y0 Lv(s,w,more,remain,L6,Wy-1))Yp dead[arg1][arg2]=tick;if(Pc.b&&!Tq){Tq=Hm if(Lv(s,w,Pc,Hc,L6,Wy-1))Yp}}}Ue inv;inv.a=Ub;inv.c=V9;inv.b=cuts[1];inv.dC=-Kq;inv.dGi=-Jg;inv.dEi=-Ji;turn(s,w,inv,-v);Yb}Yq Survival{Zc Ld=0,n Yk,Xz Yk;Yr Tn(Yt){++Ld U7 Qz=X1,v=Uu(k+1)Zr n[u]&&Xz[u]==v)n[u]++;Y1 n[u]=1,Xz[u]=v;}}Za strength Y5 Jm n[a]&&Xz[a]==b?Yy 1.,Za(n[a])/Xg Ld,1)):0.;}}Wf;Yq Trellis{using U64=Zn;Ze V8 M=3841,H=8192,K=12288,J=4096;Yq Arc{Kb v,Qo;Pi Front{Zc tail,Y4;Za score;Pi Set{U64 Wo;Zc head;ll Wg;U64 sig;Pi Map{Set W0[M+1]Xa Y2=Ci Qm[H]={};Vh W1[4][J],Y4[4][M+1];Yr W4){Y2=0;memset(Qm,0,sizeof(Qm));memset(W1,0,sizeof W1)Ws slot(U64 x){Z0 g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Y8 Qm[g]&&W0[Qm[g]].Wo!=x)g=(g+1)&(H-1);Zd g Ws Cu(U64 x,U64 sig=0 Z9&i=Qm[slot(x)]Zr!i){i=++Y2;W0[i]={x,-1,0,sig}Yv Hz<4;b++H9&w=W1[b][(sig>>(b*12))&(J-1)];Y4[b][i]=w;w=i;}Cw i;}}tables[2];Front line[2][K];Arc choice Yk[K];Vh p[M]Yk;U64 Wo[512],U9[M],tag Yk,He[M]Xa n=Ci W2=3840;Za Xx=0.283,Y4=Xx;Trellis(){RNG r(93979)Yv z=0;z<512;z++){Wo[z]=(Kj&~511ull)|z;if(z<505)tag[z]=Kj&~(U64(J-1)<<((z&3)*12));}}Yr save(Yt,Za Uk Y0 Uk<Y4||n>=W2||n>=M-1)Zd;copy_n(J1,N,p[n++]);Y4+=(.985-Xx)/W2;}Yr solve(Zk,Za Tr,Zc Wh=0,Za Zz=1.){copy_n(J1,N,p[n])Xa r=n+1-Wh;Wi(U9,r,0);Wi(He,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->W4);x->W0[x->Cu(0)].head=0;u[0]={N,-1,0}Vm Vx=Yh*Kn;Za Z1=Wl;Zc end=-1,idx=Ck Wp=0;Z3 w=[&]Y5){Zj h=Zl[a][b];Zd(h&Xl*Vx-(h Jq*Kx;}Xa by[M]U7 Px y->W4)Yv j=0;j<r;j++Jz=p[j+Wh][k];U9[j]^=Wo[v];He[j]^=tag[v];by[j]=y->Cu(U9[j],He[j])Ws q=Ci ref=X1,Q9=k?Z5[k-1]:N;Wp+=w(Q9,ref)Bi[k]*Te[ref]*Xm*Zz;Zb h=1;h<=x->Y2;h++){Set&Jb=x->W0[h]Zr Jb.head<0)Zf Zb Hz<4;b++)Zb t=y->W1[b][(Jb.sig>>(12*b))&(J-1)];t;t=y->Y4[b][t]){U64 Xo=Jb.Wo^y->W0[t].Wo;Zc z=Xo&511 Zr(z&3)!=b||z>=N||Xo!=Wo[z]||lo[z]>k||hi[z]<k Ug Qx=-1e30;Zc arg Q3 i=Jb.head;i>=0;i=u[i].Y4 Qp f=u[i].score+w(u[i].tail,z)Zr f>Qx)Qx=f,arg=i;}Qx-=Jb.Wg*Te[z]*Xm*Zz;Set&to=y->W0[t];to.Wg=Jb.Wg+O[z]Zr q>=K)Zf choice[k][q]={(Kb)z,(Kb)arg};v[q]={z,to.head,Qx};to.head=q;if(t==by[r-1]Z9 Xz=k+1<N?Z5[W8:N;Za f=Qx-Wp+w(z,Xz)-w(ref,Xz)Zr f>Z1)Z1=f,end=k,idx=q;}++q;}Vj!q)Xh Qn(Jn;Qn(x,y);Vj end<0)Zd;Z3 Cv=Z5;V7=end;k>=0;k--H9 a=choice[k][idx];idx=a.Qo;Cv[k]=a.v;Vj X2(Cv)&&scoreF(Cv)>s.F()+Wl Y0 fullCost(Cv)<=B)s.W4 Cv),Ym Vg Zz<2.5&&Zo<Tr)solve(s,Tr,Wh,Zz==1.?1.5:2.5);}}};Ze Trellis net;Yq Flow{Zn known Yk[8]={};Vh Qo Yk={},Lr Yk={}Xa periods=T2 turn=1.,nov=1.,response=1.,switched=-1.;Yr observe(Yt,Za Xp Z9 dif=0,Cu=0,dist=0 U7 Qz=X1,v=k==K2?N:Z5[W8;Zn&Qm=known[u][v/64],h=Qi(v&63);dif+=v!=Qo[u];Cu+=!(Qm&h);Qm|=h;dist+=Yy 12,abs(Lr[u]-k));Lr[u]=k;Qo[u]=v;Vj++periods==1)Zd;Za z=dif+.03*N;turn+=.2*Lg(dif)/N-turn);nov+=.2*(Cu/z-nov)Vm movement=Ul dist/(9.*z)-(1.23-.46*Xp),-.55,.55);response=exp(0.5625*movement)Vm detect=nov;if(switched<0&&Xp<Tp&&Xp>=.18&&detect<0.07){switched=Xp;Tp=Xp;}}}K7;Yq Pivot{Zc mode=1,extent=12,outer=5;Zc every=2048,Pa=5;Za heat=.35,Xx=.28;Yq Option{ll Xb;Za Wo;Zc cut,Hd,risk,Xo;Pi List{Option a[16]Xa n,edge;Yr put(Option q Z9 j=n++;Y8 j&&a[j-1].Wo<q.Wo)a[j]=a[j-1],--j;a[j]=q;}Pi Pick{Ue m;Zc mid=0,Xo=T2 Xn=0,Wo=0;};Vf jitter(Za amp,Z0 seed,Zc u,Qa amp*B4[((seed^Z0(u*509+v))*0x9e3779b9u)Lh];}Ys choose
(Yt,Zh Zp&w,Zc h,Ur,Za Ju,Za scatter,Z0 seed,Pick&Cv){List X0[41],Xf[41]Xa sizes[2]={};X4 Vx=Yh*Kn;Zh Ys clean=Br+s.G>=1.;V2 f=Z5[h-1],t=Z5[h];Z0 Bz=Zl[f][t]Pv n=X3?N-h:h;Z3 groups=X3?Xf:X0;Zb Jc=0;Jc<=Yy n-1,extent);Jc Cx i=X3?h+Jc:h-Jc;Zc u=X3?Uv]:Pp Zr W7(u,h-1+X3)>8||(!Jc&&mode==2))Zf Z3&q=groups[sizes[X3]];q.n=0;q.edge=u Zr!Jc)q.put({0,0,h,0,0,0});Y1 Zb Ww=1;Ww<=Yy n-Jc,outer);Ww Cx c=X3?i+Ww:i-Ww;Ue m;Ub=X3?h:c;Jj=i;V9=(X3?c:h)-1 Zr!Y3,m))Xh Zc Xo=Pr,m,w.Vv(m),[]U6{Yb}H7 Xo==w.X6 Xt p=c?Z5[c-1]:N,d=c<N?Z5[c]:N;Z0 Tm=Zl[p][d]+Zl[Pp][Uv]];Z0 Ls=X3?Zl[p][t]+Zl[Pp][d]:Zl[p][Uv]]+Zl[f][d]Xa g=Zc(Ls&Xl-Zc(Tm&Xl,r=Zc(Ls Jq-Zc(Tm Jq;ll money=(Yn[T3]Bi L8*(Yu[i]Cf[Ub])-(Yu[T3]Cf L8*(Yn[i]Bi[Ub]);q.put({money,g*Vx-r*Kx-money*Zz*Xm-Xo*Zy,c,g,r,Xo});Vj q.n)++sizes[X3];}}Zb Uh<sizes[0];a++)Zb Hz<sizes[1];b++H9&x=X0[a];Z3&y=Xf[b]Xa u=x.edge,v=y.edge Zr(u==f&&v==t)||(mode==3&&u!=f&&v!=t))Zf Z0 e=Zl[Wk Xa g=Zc(e&Xl-Zc(Bz&Xl,r=Zc(e Jq-Zc(Bz Jq Vm Pd=g*Vx-r*Kx+Ju;Za noise=jitter(scatter,seed,Jn Vm Q4-1.e-12;Ya<x.n;i++H9&l=x.a[i]Zr clean&&l.Wo+y.a[0].Wo<cutoff)Xh Xr<y.n;j++H9&z=y.a[j]Zr clean&&l.Wo+z.Wo<cutoff)Xh Ue m;Ub=l.cut;V9=z.cut-1;Jj=Kt+1;m.j=Vz;Jg=g+l.Hd+z.Hd;Ji=r+l.risk+z.risk;Kq=l.Xb+z.Xb;Zc Xo=l.Xo+z.Xo;Za d=Ui,1,Zz)-Zy*Xo;if(d+Ju<=0 Ug Vc=d+Ju+noise;if(Vc>Cv.Wo)Cv={m,h,Xo,d,Vc},Q4-1.e-12;}}Cw Cv.mid!=0;Cd apply(K3,Zh Pick&Cv H9&m=Cv.m;Zc h=Cv.mid;Z3 b=L5 Zr Jj<h)rotate(b+Ub,b+Jj,b+h)Zr m.j>h)rotate(b+h,b+m.j,b+T3);Bo s.Qb;w.Tn(s,m,Cv.Xo);}Ys drive(K3,RNG&r,Za Wb,Ur Z9 h=1+U1(K2)Zr Wz&&U1(8)<Pa)h=Yy K2,Yg[Bm]+1);Pick a;Z0 seed=Kj Zr!choose(s,w,h,L6,coins[seed&4095]/Wb,heat/Wb,seed,a))Yb apply(s,w,a)Zr!w.Vc)Ym Yp}};Yc refreshValues(Yt){Zb Uh<N;++a){Cl=-1e9;Zb c:X5[a])Cl=Xg Cl,sv(a,c)*Yh V4(a,c)-Tl*Bg[c]);}Cd mirror(K3,Z0 Zu){Bu=!Bu;Qn(O,Te);Qn(V5,K6);Qn(Tf,Tg);To(topo.Yl,topo.Qr);Uc Z9 l=lo[i];lo[i]=K2-hi[i];hi[i]=K2-l;Cp};Qn(res[i],Bg L8;xc[i]=0;Xr<i;j++){Qn(SR[i*N+j],SR[j*N+i]);Qn(Lt[L9,Lt[j]L8;Qn(tax[L9,tax[j]L8;Qn(Xc[L9,Xc[j]L8;Qn(dead[L9,dead[j]L8;}}Zb t=0;t<Jk;t Cx a Yk;Wi(a,N,-1);Ye Jz=K4 t]Zr v>=0)a[v]=u;}Yd K4 t]=a[u];}Z3 flip=[&](Zq&x){To(x.p.Yl,x.p.Qr);x.Qd(0,K2);};Qn(V6,Uo)Zr Wf.Ld){Survival tmp{};tmp.Ld=Wf.Ld;Wi(tmp.Xz,N,-1)Ud a Cx b=Wf.Xz[a]Zr b>=0)tmp.Xz[b]=a,tmp.n[b]=Wf.n[a];}Wf=tmp;Vj K7.periods Z9 Tm Yk;Wi(Tm,N,N)Ud a++){Tm[K7.Qo[a]]=a;K7.Lr[a]=K2-K7.Lr[a];}copy_n(Tm,N,K7.Qo)Ud a++){K7.known[a][N/64]&=~(Qi(N%64))Yv Hz<a;b++H9&x=K7.known[a][b/64];Z3&y=K7.known[b][a/64]Zr((x>>(b%64))^(y>>(a%64)))&1)x^=Qi(b%64),y^=Qi(a%64);}}}flip(s);flip(Ko);w.W4 s)U7)Pk[W8=Pk[k]+w.D[k];Ya<Hs;i++)To(net.p[i],net.p[i]+N)Xa lower Yk,upper Yk;Ye Z9 a=Ki,b=Qq Yv v:V5[u])a=Xg a,Vz+1)Yv U3)b=Yy b,Vz-1);lower[u]=a;upper[u]=b;}X4 local=.47,dis=.65,Xb=.72;Yd Vy v++H8 Xc[Wk>-100. Z9 i=Kt,j=Vz;Z3 penalty=Xw a,Pf,Zc d Z9 Wx=k-(d<k)Vm charge=Za((Yn[k]Bi[d])*Te[a]-(Yu[k]Cf[d])*O[a])*Xm;Zc Bh=Li,Xg lower[a]-Wx,Wx-upper[a]));Zd Xb*Ul charge,-.4*B5,2.*B5)+dis*B5*Yy 1.,.24*Bh);}Vm fee=Yy penalty(u,j,i),penalty(v,Bj,j));Xc[Wk=sv(Jn*Yh-T5(Jn-.075*T4-local*(fee+B5*.55*abs(i-j)/N);}Jr;J4;}Ze V8 archEvery=32,archLen=5;Ze constexpr Za archStart=.29,archHeat=1.3;Kg arch(K3,RNG&r,Za Wb,Ur Qz=U1(N)Zr Wz&&U1(3)Lf)u=Bm Xa v=L7[U1(32)]Vp;if(U1(3)Lf&&nr[u]){v=u;u=T8[U1(Yy nr[v],5))]Ws b=Kt+1,c=Vz Zr b+2>c)Lx l=Yy b,1+U1(archLen)),q=Yy N-c,1+U1(archLen)H7 U1(2))l=Uo[u]Zr U1(2))q=V6[v]Xa a=b-l,d=c+q;if(a<0||d>N)Lx lo0=Xg{b+1,Ki-4,Vq-5}),hi0=Yy{c-1,Qq+6,Vl+5}H7 hi0<lo0)Yb ll L
=Us,R=Yn[d]Bi[c],P=Ux,Q=Yu[d]Cf[c]Xa Ua[d-1],i=a?Z5[a-1]:N,j=d==N?N:Z5[d],f=Z5[b],t=Z5[c-1];Z0 Cu=Zl[i][f]+Zl[t][j]+Zl[Wk;Z0 sub=Zl[i][x]+Zl[u][f]+Zl[t][v]+Zl[y][j]Vm temp=archHeat/Wb;Za Z1=0;Pivot::Pick Cv;Zb h=lo0;h<=hi0;h Cx k=Z5[h-1],z=Z5[h];Z0 A=Cu+Zl[k][x]+Zl[y][z],B0=sub+Zl[k][z];Ue m;Ba=b;m.j=c;V9=d-1;Jg=Zc(A&Xl-Zc(B0&Xl;Ji=Zc(A Jq-Zc(B0 Jq;Kq=(Yn[h]Bi[b])*P-(Yu[h]Cf[b])*L+(Yu[c]Cf[h])*R-(Yn[c]Bi[h])*Q;Za Hc=coins[Kj&4095]*temp;Za raw=Jg*Yh*Kn-Ji*2.e-6-Kq*Zz*Xm+Hc;if(raw+Zy*w.Vv(m)<=Z1)Zf Ue p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;Z3 no=[]U6{Yb}Xa X0=Pr,p,w.Vv(p),no)Zr X0==w.X6 Xt Xf=Pr,p2,w.Vv(p2),no)Zr Xf==w.X6 Ug Xo=Ui,1,Zz)+Hc-Zy*(X0+Xf)Zr Xo<=Z1||!Y3,p)||!Y3,p2))Zf Z1=Xo;Cv={m,h,X0+Xf,Xo,Xo};Vj!Cv.mid)Yb Pivot::apply(s,w,Cv)Zr!w.Vc)Ym Yp}Yq Drift{Kb lag[32]Yk;Zc at=T2 ema=Ck observe(Yt,Zc n,Za goal,Zc Kw,Za Ts,Za Q8 Z9 different=0,index=at++%n;Uc Qz=Uv],v=Uu(Bj);different+=lag[index][u]!=v;lag[index][u]=v;Vj at<=n)Zd 1.;Za B8=(different+.05*N)/(Kw+.05*N)Vm ref=(N*(1.-exp(-Ts*8192*n*.46/N))+.05*N)/(goal+.05*N)Vm rel=Ul B8/ref,.35,2.5)Zr ema<0)ema=rel;ema+=.17*(rel-ema);Zd pow(ema,Q8);}}drift;Yc anneal(Zk,X7,Hn,Za heat=Uy,Za mu0=Bs Y0 heat>.5&&N>=50)Hb(Vb s.G));X4 curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;V2 mode=1,Yx=4,Pa=6;X4 factor=2.09,initprice=0.71,pEnd=0.747;scan=2;term=.6;Za qq=1./Tj;Jt=29000/(qq*100+.002);U4){xc[i]=0;Xr<N;++j)Lt[L9=Zc(Jt*(qq*sv(i,j)-T5(i,j)));}Jt*=Xm;X4 live=0.874,kept=1.4,rho=.27,K9=.05;Za ema=-1;Zc hist Yk;Uc)hist[Uv]]=Uu(Bj);V2 chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Za&d:B4 Qp u=(Zv(1048576)+.5)/1048576.;d=-log(-log(u));}weightR=.9;limitR=.5;pruneR=.7;B5=Ut;layers=7;recovery=2.18;nextK=30;stepK=5;Tp=.34;X4 grantW=0.76,gateW=1,radiusW=1.5;V2 freq=8;caution=.6;B6=17;X4 lose=2.52;invK=stepK;if(invK&&N>=50)Uw Vm Xp=0;X4 ramp=lose*1.875,pivot=.018;V2 liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Ya<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP=5;conf=1.5;Q9=.06;rent=.05;Zh Ys adapt=N>=20,Xq=heat>0.5;if(Xq){Jk=Xj.slot=0;Wi(V6,N,1);Wi(Uo,N,1);}Za Vk=0.001+38.0*Yy 0.01,Yh)Vm T0=adapt?Vk*(Xq?0.38:0.135):heat*Pb(s,Va,1)Vm Tend=adapt?Vk*0.055:T0*1e-4;Za Wb=Uy/T0,adj=Bs;long Xz=T2 Xx=Zo,invDur=Uy/Xg 1e-9,Zx-Xx);Ym long Uz=0,Vd=0;Zp Qw;Zq peak;Za Hf=-Z8;Zc arcs=0 Zi Zh Z3&Qm:K6)arcs+=Zc(Qm Yj);Zh Z0 Zu=N<50?0u:(4*arcs<N?6:13);V2 fq=15-mode;if(Zu)initQ(Zu);Ys Tt=Ht&&Lj<=B;if(Tt){Wi(Qw.Wd,N,4);Qw.W4 s);Qw.Wc=Hm Yd if(Ki||Qq!=K2)Qw.Wc=Zt}Za control=Uy;Zc Wq=0;X4 extra=(Ht)?initialExtraPrice(s):Bs;Za Zy=Bs,Zz=Uy;Z3 Tu=[&](){Tt=false Zr!Hu)Zd;Z3 p=Q6(Z5)Zr X2(p)&&V1<=B)s.W4 p);Y1 s=Ko;Hu=0;Ym}Vm nextMerge=.625;Za reflect=.45;constexpr Za sens=.92,goalTune=1.1,startLag=.28;V8 tau=15;Ze Pivot dual;RNG pivotRng(Va.s^0xabb195c18ULL)Zi;;Vd++Y0(Vd&255)Lf Qp t=Zo;tick=1+B6+Zc(Vd>>10)Tc*invDur;Xp=Uk;if(Tt&&Uk>=reflect&&Uk<.956&&!(Vd&16383)){reflect+=.25;mirror(s,Qw,Zu);Hf=-1e20;Z3 invert=[](Z3 Qm Z9 Qo Yk;Wi(Qo,N,-1);Uc)if(Qm[i]>=0)Qo[Qm[i]]=i;copy_n(Qo,N,Qm);};invert(hist);Yi<Yy tau,drift.at);k++)invert(drift.lag[k]);Vj Tt&&Uk>=archStart&&!(Vd&(archEvery-1)))Xr<Xg 1,256/archEvery);j++)Uz+=arch(s,Qw,Va,Wb,L6)Zr Tt&&dual.mode&&Uk>=dual.Xx&&Uk<.982&&!(Vd&(dual.every-1))&&dual.drive(s,Qw,pivotRng,Wb,L6))++Uz;if(Ht&&Uk>=.08+Wf.Ld*.15)Wf.Tn(s)Zr Ht&&!(Vd&16383))K7.observe(s,Uk)Zr Ht Y0!Hs&&Uk>=net.Y4){Hb(Yh);Jr;}net.save(s,Uk);Vj Ht&&Uk>=nextMerge&&Uk<.975&&!Yz){nextMerge
+=.085;Zq b=Ko;Za f=Wa;net.solve(b,Zx,Li,Hs-960)H7 Wa>f+Wl&&Wa-s.F()+Zy*Hu>(Zz-1)*(Ko.Xb-Lj)*Xm){s=Ko;if(Tt){Hu=0;Qw.W4 s);}}Vj N>=20&&(Vd&16383)Lf Y0!Vd||(Vd&Vi==0)J4;Vj Zu Y0 Cz)updateCoalitions(s,Va)Zr Xq&&(Vd&4095)Lf Qp f=s.F(H7 f>Hf){peak=s;Hf=f;Vj(Vd&Vi==0){Xj.save(peak);Hf=-Z8;}Vj(Vd&511)Lf Qz=Jh Vd>>8)%N);rerank(s,u);rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,Zu);fillQ((u+1)%N,Zu);Vj Xq)Zz=Uy+initprice*extra*Xg Bs,Uy-Uk/pEnd);Vg mu0>Bs)Zz=Uy+mu0*Xg Bs,Uy-1.2*Uk);Vj Tt Qp u=Uk/stopsoft;if(u>=Uy)Tu();Y1{if(Vd&&!Hu)++Wq;if(Vd&&Cz){control=Ul control*exp(.10*(CH*.18-Wq/32.0)),.04,4.0);Wq=0 Zr!Qw.Wc&&(Vd Vp)Lf)Qw.adjust(s);}Zy=Vk*.075*.25*control*pow(2.0/.075,u*u);}Vj adapt&&Vd&&Cz Qp rate=(Uz-Xz)/8192.0;Za decay=Zu&&Xq?fade:0.01;Za Ts=factor*(Zu?1.2:Uy)*(Xq?0.019:0.003)*pow(decay,Uk*(1+curve*(1-Uk))*cooldown)Xa changes=0;Uc Z9&h=hist[Uv]],v=Uu(Bj);changes+=h!=v;h=v;}Za goal=N*(1-exp(-kept*Ts*8192/N))Vm B8=changes/(goal+.02)Zr Ht){B8*=K7.response;if(Uk>=startLag)B8*=goalTune*drift.observe(s,tau,goal,changes,Ts,sens);Vj ema<0)ema=B8;ema+=(B8-ema)*rho;Za step=Ul-K9*log(.025+live*ema+(1-live)*rate/(Ts+1e-6)),-.06,.06);adj=Ul adj+step,-1.8,Uy);Xz=Uz;}Wb=Uy/(T0*pow(Tend/T0,Uk)*exp(adj));}Lu=recovery/Wb;Ue m;Za Wp=-Pj(Zu&&Vd%GRate==0 Y0!heatBath(J2,Wb,Zz,Tt?Zy:0,Wp))Zf}Vg Zu&&(Va.s>>60)<(Z0)mode Y0!((Va.s&7)?braid(J2,Yx,Pa):four(J2,Yx,Pa)))Zf}Vg Zu&&Jh Va.s>>60))<mode+fq Y0 U6(Va.s>>48&15)<chance Y0!fan(J2,Wb,L6*Yy 10,Hu),Wp))Zf}Vg!quick(J2))Zf}Vg!propose(J2,Zu)Ug d=Ui,1,Zz)Zr Tt Z9 Tm=Qw.Vv(m)Vm Ju=H6;Z3 rescue=[&]Lg bump Y0 Xv||Xp<pivot)Zd;Za grant=Ju*(lose+Xp*Xp*ramp)Zr Xp>=Tp+.01&&d+grant<=bump&&Jh Va.s>>34)&15)<freq Y0 d+grant+radiusW*B5<=bump)Zd;Z3 loss=[&]Y5 Y0 T9>=N)Zd 0.;Zc Ua[b]Lm;Zd res[x]+Bg[y]-Cn+(e Jq*Kx;}Vm opt=Xg{loss(Ub-1,Jj),loss(V9,Ub),loss(Jj-1,T3)});grant=gateW*grant+grantW*opt;Vj d+grant>bump&&Y3,m)){Qe=Xp>=Tp?layers:Ph(Lv(s,Qw,m,d+Ju,L6,Qe)){++Uz Zr!Hu)Ym}}}Zr d+Ju+Zy*Tm<=0){rescue(0);Zf}Z3 We=Xw x){Zd d+Ju<=Zy*x;}Xa Xo=Qw.Vn(s,m,Tm,We)Zr Xo==Zp::X6||We(Xo)Y0!Xv&&Xp>=pivot Z9 z0=Z5[Ub],z1=Z5[Jj]Xa pay=Qw.Wc?0:Qw.Xc[Ub]*Qw.Xe(z0,Ub+T3-Jj)+Qw.Xc[Jj]*Qw.Xe(z1,Ub);rescue(Zy*(pay-Tm));}Zf Vj!(Xv==2?fourPrec(W9:Xv?Ha(W9:Y3,m))Y0!Xv&&Zc(Va.s>>50&15)<liftR&&lift(s,m,Qw,Ju,L6,Va)){Uz++Zr!Hu)Ym}Zf Vj!Xv)turn(s,Qw,m,Xo);Y1{Vr;Qw.Tn(s,m,Xo);}}Y1{if(d<0&&d+(H6)<=0 T7!Ja(W9)Zf Vr;}Uz++Zr!Hu&&(d>0||Tt||Zz!=Uy)&&Lj<=B)Ym}Tu();Ym Wz=0;}Ze uint16_t Kc Cg;X8 Vo=0;Yc buildNetEdges(Y0!Hs){Vo=0;Zd;}U4)memset(Kc[i],0,sizeof(uint16_t)*N)Yv r=0;r<Hs;++r){Zh Vh*Qm=net.p[r];Yi+1<Hv)Kc[Qm[k]][Qm[W8]++;}Vo=Hs;}Lw Kd Y5 Y0 T9<0||a>=N||b>=N||!Vo)Zd Bs;Zd Yy Uy,Za(Kc[a][b])/Vo);}Yq Band{using U64=Zn;Yq Kp{U64 a,b;Kp operator&(Kp x Jm{a&x.a,b&x.b};}Kp operator|(Kp x Jm{a|x.a,b|x.b};}Yr mark(Pf){Ps|=Qi(k&63);}Yr del(Pf){Ps&=~(Qi(k&63))Ws W1(Jm a?Xd(a):64+Xd(b)Ws pop(Y0 a Z9 i=Xd(a);a&=a-1;Zd i Ws i=Xd(b)+64;b&=b-1;Zd i;}Ys has(Pf Jm(Ps>>(k&63))&1 Ws Y2(Jm W3(a)+W3(b);}operator Ys(Jm a||b;}};Ze Kp Y6(Zc i){Zd{i<64?(Qi i)-1:Ho,i<=64?0ULL:(Qi(i-64))-1};}Ze V8 M=128,H=1<<16,W=1024,K=24;Yq Job{Zc at,to,early,late,Jb,Xz,Ww,Zx;ll o,p;Kp V5,pref;Pi Line{Kp rem,due;Zc tm,Xz;Z0 hash;Za Xn;Pi Ed{Za raw,f;Z0 code;Zc src;Kb Ke;Pi Back{Kb father,Ke;}Xa Yx=244,degree=15,Jv=112,cap=6;Za Qf=1.;Za fee=0.188,noise=.044,alpha0=.24,disp=.12;Zc cutbin[W*(K+8)]Vm margin=.11,bins=126;Za noise0[4096]Vm wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Yk={}Xa tries=
5,land=2;Za breadth=1.04,capRange=.6,wide=1.4;Hy>select(Cj Z9 n=Yy{N,126,Jv/2+Zv(Jv)}H7 Qk>=chance Z9 Xx=Zv(N-n+1)Zr Zv(5)Lf)Xx=Zv(2)?0:N-n;Wi(brk,N,1);Zd{Xx,Xx+n}Ws Y2=Yy land,(n+10)/11)Vm Hg=Ut,cash Yk,Qx Yk;Zc Ky Yk,Pd[2]Xa X0=N,Xf Q3 i=1;i<N;i Cx a=Pp,b=Uv]Vm ev=sv(Qs*Yh-T5(Qs;cash[i]=(ev-grip*(res[a]+Bg[b]))/Hg+mix*(Vo?Kd(Qs:Wf.strength(Qs);Ky[i-1]=i;}cash[0]=.5;Za g=1.e6;Zc W1=Zv(N),Xu=Zv(N)Yv r=0;r<tries;r Cx i=1+Zv(K2),a=Pp Xa num=Yy J9[a],14)Zr!num Xt u=X5[a][Zv(num)]Xa j=Kt Zr!j||abs(j-i)<n/6||abs(j-i)>capRange*N Ug b=cash[i]+cash[j]+(res[a]+Bg[u]-sv(a,u)*Yh+T5(a,u))/Hg;if(b<g)W1=i,Xu=j,g=b;}Pd[0]=W1;Pd[1]=Xu;Za fuzz=wobble*(.5+Qk)Vm w=wide*Yy N,Xg n,Zc(n*(1+Qk))))Yv i=1;i<N;++i Z9 d=N;Xr<Y2;j++)d=Yy d,abs(i-Pd[j]))Vm z=(d*Y2-.42*n)/w;Za near=z;Qx[i]=near+breadth*cash[i]-fuzz*B4[X9 Vp];brk[i-1]=0;}Ka(Ky,Ky+n-1,Ky+K2,[&]J0 Qx[a]<Qx[b];});Yi<n-1;k Cx i=Ky[k];X0=Yy i,X0);Xf=Xg i,Xf);brk[i-1]=1;}X0=Li,X0-1);Xf=Yy N,Xf+1)Zr X0<n/6)X0=Ph(N-Xf<n/6)Xf=N;Zd{X0,Xf}Ws Hh=0,tab[H]={},loc[H],own Yk,Jd[M],Up;Z0 Wo[M]Vm Xn[M][M],share[M],Q9[M],Vx,Hg;ll po[M],pp[M]Xa pi[M];Job Ke[M];Ed pool[W*(K+8)];Line Xy[W],after[W];Back route[M][W];Band(){RNG gen(212733)Zi Z3&x:Wo)x=gen.Y4();}Za w Y5)Zh{Zj e=Zl[a][b];Zd(e&Xl*Vx-(e Jq*Kx;}Yr prepare(Cj,Zc l,Zc r,Ys Bf){Hg=Ut;Vx=Yh*Kn;Zc m=0;Wi(own,N,-1)Yv i=l;i<r;Z9 j=Bj;Y8 j<r&&!brk[j-1])++j;Job&z=Ke[m++];z.at=i;z.to=j;i=j;}Up=m;if(Bf)To(Ke,Ke+m);po[0]=pp[0]=pi[0]=0;Ya<m;i++H9&z=Ke[i]Xa a=z.at,b=z.to;Zc low=0,Hf=N;Wt Qz=X1;own[u]=i;low=Xg low,Ki-k+a);Hf=Yy Hf,Qq-k+a);}z.Ww=b-a;z.early=Bf?r-Hf-z.Ww:low-l;z.late=Bf?r-low-z.Ww:Hf-l;z.o=Us;z.p=Ux Zr Bf)Qn(z.o,z.p);z.Jb=Z5[Bf?b-1:a];z.Xz=Z5[Bf?a:b-1];po[Bj]=po[i]+z.o;pp[Bj]=pp[i]+z.p;pi[Bj]=pi[i]+z.Ww;Jd[i]=i;}sort(Jd,Jd+m,Ta){Zd Ke[i].late<Ke[j].late;});Ya<m;i++)Ke[Jd[i]].Zx=i;Zc Vv=l?Z5[l-1]:N,Y4=r<N?Z5[r]:N;Ke[m].Xz=Bf?Y4:Vv;Ke[m].Jb=Bf?Vv:Y4;Z3 arc=[&]J0 Bf?w(b,a):w(Qs;}Yv Uh<=m;a++Qz=Ke[a].Xz,b=a==m?0:a+1,v=Ke[b].Jb;Za z=arc(Jn;Q9[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(Bf?Bg[u]-res[v]:res[u]-Bg[v]))+alpha0*(Bf?Bg[u]:res[u]));}Ya<=m;i++){Job&d=Ke[i];d.pref={};d.V5={}Zr i<m)V7=d.at;k<d.to;k++Jz=X1 Yv a:(Bf?K6[v]:V0)H8 own[a]>=0&&own[a]!=i)d.V5.mark(own[a]);}Za Ql[K]Xa nn=0,ind[K]Xa k=i==m?0:Bj;Xr<=m;j++Qp Vn=arc(d.Xz,Ke[j].Jb)-Q9[j]+share[j?j-1:m]-share[i];Xn[L9=Vn/Hg;if(Vo&&j!=m&&j!=i&&j!=k Qp ns=Bf?Kd(Ke[j].Jb,d.Xz):Kd(d.Xz,Ke[j].Jb)Zr ns>0.01)Vn+=0.12*Hg*ns;Vj j==m||j==i||j==k Ug z=Vn-disp*Hg*(.014*abs(pi[k]-pi[j])+.2*Yy 4,Xg{0,Ke[j].early-pi[k],pi[k]-Ke[j].late}))H7 nn==degree&&Ql[nn-1]>=z Xt t=Yy nn,degree-1);Y8 t&&Ql[Po<z)Ql[t]=Ql[Po,ind[t]=ind[Po,--t;Ql[t]=z;ind[t]=j;nn=Yy nn+1,degree);}Xr<nn;j++)d.pref.mark(ind[j]);}}Yr scan(Zk,X7,Zc l,Zc r,Ys Bf,Za Tr){prepare(s,Va,l,r,Bf)Xa m=Up;Line*x=Xy,*y=after;x[0]={Y6(m),Y6(m),0,m,0,0}Xa n=1,Z1=-1,ix=T2 Hf=1.e-12,low=-1.;Zc owner=0,id0=Ck ev=fee*Hg*(.4+1.2*Qk),eta=noise*Hg*1.7*Qk Vm inv=Qf*Xm/Hg;ev/=Hg;eta/=Hg;Ya<4096;i++)noise0[i]=eta*B4[X9 Vp];Yi<m&&n;k++Px Zc num=0;Hh++Xa Pe[256]={}Vm floor=low-margin;Kp suffix={~Y6(k+1).a&Y6(m).a,~Y6(k+1).b&Y6(m).b}Yv j=0;j<n;j++H9&t=x[j];Kp a=t.rem;Zc w=Jd[t.due.W1()],expires=Ke[w].late,at=t.tm;if(expires<at Xt v=t.Xz;Kp heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Xa gaps=heads.Y2();Kp Kz=(heads|Ke[v].pref)&a;Zc Bz=heads.W1(H7 Bz+1<m&&a.has(Bz+1))Kz.mark(Bz+1)Zr expires==at)Kz={},Kz.mark(w);Y8 Kz Z9 i=Kz.pop();Z3&z=Ke[i]Zr z.early>at||z.late<at||(i!=w&&expires
<at+z.Ww)||(z.V5&a)Xt g=gaps+Zc(i&&a.has(i-1))+Zc(a.has(Bj))-Pj(g>cap)Zf ll C=Ph(i!=Bz){Kp b=a&Y6(i);Y8 b Qz=b.W1()Xa e;if(u<64){U64 U9=(~b.a)&(Ho<<u)Zr U9){e=Xd(U9);b.a&=(Ho<<e)L3{e=64;b.a=0;}}Y1{U64 U9=(~b.b)&(Ho<<(u-64));e=64+Xd(U9);b.b&=(Ho<<(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Za d=t.Xn+Xn[v][i]-C*inv;Kp tail=a;tail.del(i)Zr tail.a==suffix.a&&tail.b==suffix.b Qp Xb=d+Xn[i][W8 Zr Xb>Hf)Hf=Xb,Z1=k,owner=j,id0=i;}Z0 h=t.hash^Wo[i]Xa b=(h+Wo[i]*13585u)Lh;Za fit=d-ev*g+noise0[X9&4095]Zr fit<floor&&n>Yx/2&&h!=0 Xt e;if(tab[b]==Hh&&pool[loc[b]].code==h&&pool[loc[b]].Ke==i){e=loc[b]Zr d<=pool[e].raw)Zf Pe[cutbin[e]]--L3 tab[b]=Hh,loc[b]=e=num++Xa bin=84+Zc(Ul(fit-low)*bins,-84.,171.));Pe[bin]++;cutbin[e]=bin;pool[e]={d,fit,h,j,(Kb)i};}}Zc cap=Yx,Hi=255;Y8 Hi>0&&cap>Pe[Hi])cap-=Pe[Hi--]Zr num>=Yx)low+=(Hi-84)/bins;Y1 low=Xg-2.5,low-.2);n Q3 Uh<num&&n<Yx;a Cx b=cutbin[a]Zr b<Hi||(b==Hi&&--cap<0)Xt j=n++;Z3&c=pool[a]Xa i=c.Ke;Z3&z=Ke[i];Z3&t=y[j];t=x[c.src];route[k][j]={(Kb)c.src,(Kb)i};t.Xn=c.raw;t.rem.del(i);t.due.del(z.Zx);t.tm+=z.Ww;t.Xz=i;t.hash=c.code;}Qn(x,y);Vj Z1>=0 Z9 ids[M];ids[Z1]=id0;ix=owner;V7=Z1-1;k>=0;k--H9 z=route[k][ix];ids[k]=z.Ke;ix=z.father;}Z3 p=Z5;Zc a=Bf?r-pi[Z1+1]:l;Yi<=Z1;k++H9&z=Ke[ids[Bf?Z1-k:k]]Yv j=z.at;j<z.to;j++)p[a++]=Z5[j];Vj!X2(p))Zd;if(V1>B)Qf=Yy 32.,Qf*1.35);Y1{Qf=Xg 1.,Qf*.91)Zr scoreF(p)>s.F()+1.e-12)s.W4 p),Ym}}}Yr apply(Zk,X7,Za Tr){Y8 Zo<Tr H9[l,r]=select(s,Va)Xa a=r-l;scan(s,Va,l,l+a,Zv(2),Tr);}}};Yc polish(Zk,Hn){Z6>firstSucc(N),lastPred(N);Ys Hj=Hm Y8 Hj La){Hj=Zt Zb Uh<N La;a++)Zb Ww=1;Ww<=4;Ww++)Zb dir=0;dir<2;dir++)Zb d=1;d<N;d++){Ue m;Xv=Ph(dir==0){Ba=a+Ww;V9=Jj+d-1 L3{Jj=a;V9=a+Ww-1;Ub=a-d;Vj Ub<0||V9>=N||Jj>V9)Xh Wu Zr Ui,1)>Wl&&Ja(W9){Vr;Hj=Hm}Vj Zo>=Zx)Xh U4 Z9 fs=N,lp=-1;Ce:K6[Uv]])fs=Yy fs,Vz)Yv u:V5[Uv]])lp=Xg lp,Kt);firstSucc[i]=fs;lastPred[i]=lp;}Zb Uh+2<N La;++a Z9 x=Z5[a],cMax=Yy{K2,hi[x],firstSucc[a]-1})Yv c=a+2;c<=cMax;++c Z9 y=Z5[c]Zr lo[y]>a||lastPred[c]>=a)Zf Ue m{};Xv=1;Ba=-1;V9=c;deltaSwap(W9 Zr Ui,1)>Wl&&Tk(W9){Vr;Hj=Hm Xh}}}}Ym}Yc considerRoute(Zq&Qg,Q0&Wm){Zq Qh;Qh.W4 Wm);Ys improves=Qg.Xb>B?Qh.Xb<Qg.Xb:Qh.Xb<=B&&Qh.F()>Qg.F()+Wl;if(improves&&X2(Wm)){Qg=L2(Qh);Yw(Qg);}Cd mergeChains(Zk,X7,Zc X0,Zc Xf,Za Hk){Yq Chain{Z6>jobs,required;Zg<ll>Wg{0};}Uq[2];Z6>color(N,-1),Ql(N,0)Xa X3=0;V2 run=1+Zv(6)Yv k=X0;k<Xf;Z9 Tr=Yy Xf,k+1+Zv(run))Zi;k<Tr;++k Jz=X1;Chain&c=Uq[X3];color[v]=X3;c Qj.K1;Ql[v]=Zc(c Qj Yj);c.Wg.Zm c.Wg.Hq+Ks);}X3^=1;Vj Bb.Uf)Zd;Zb d=0;d<2;++d)Ce:Uq[d]Qj Z9 need Q3 u:V0)if(color[u]==1-d)need=Xg need,Ql[u]);Uq[d].required.Zm need);}V2 n0=Uq[0]Qj Yj,n1=Bb Yj,Tv=2*(n1+1);X4 Xk=-1e100;L1>dp((n0+1)*Tv,Xk);Zg<Z0 char>Qy(dp Yj,0);V2 Vv=Uu(X0-1),after=Uu(Xf);X4 gainWeight=Vb s.G);Z3 arc=Xw u,Qa gainWeight*sv(Jn V4(Jn;};dp[0]=dp[1]=0;Ya<=n0;++i)Xr<=n1;++j Z9 Wh=i*Tv+2*j,k=X0+i+j;if(dp[Wh]==Xk&&dp[Wh+1]==Xk Xt prev0=i?Uq[0]Qj[i-1]:Vv,prev1=j?Bb[j-1]:Vv;ll Lo=L0+Yn[X0]+Uq[0].Wg[i]+Uq[1].Wg[j]Yv d=0;d<2;++d Z9 h=d?j:i,other=d?i:j;Zh Chain&c=Uq[d]Zr h==Zc(c Qj Yj)||c.required[h]>other Xt v=c Qj[h]Zr k<Vq||k>Vl Ug f0=dp[Wh]+arc(prev0,v),f1=dp[Wh+1]+arc(prev1,v)Xa dest=d?Wh+3:Wh+Tv;dp[Ly=Xg f0,f1)-Hk*Za(Lo*Vw)/B;Qy[Ly=f1>f0;}}Zc i=n0,j=n1,off=i*Tv+2*j;Zc d=dp[off+1]+arc(Bb.Hq,after)>dp[off]+arc(Uq[0]Qj.Hq,after);Z6>p=Z5;V7=Xf-1;k>=X0;--k Z9 Qo=Qy[i*Tv+2*j+d];Kr=d?Bb[--j]:Uq[0]Qj[--i];d=Qo;}Um;Cd Hl(Zk,X7,Zc Yx,Zc maxRun,Za Hk,Hn){Yq Unit{Zc B9,end,Ca,latest;ll Wg,Zz;}
;Zg<Unit>Up;Z6>owner(N)Ud Z9 b=Yy N,a+1+Zv(maxRun));Unit u{a,b,0,N,Us,Ux}Yv h=a;h<b;++h Jz=Z5[h];owner[v]=Up Yj;u.Ca=Xg u.Ca,Vq-(h-a));u.latest=Yy u.latest,Vl-(h-a));}Up.Zm u);a=b;}V2 n=Up Yj;Yx=Yy Yx,n);V2 masks=1<<(Yx-1),Jv=2*Yx,W0=masks*Jv;X4 Xk=-1e100;Z6>needed(n*Yx,0)Yv Xy=0;Xy<n;++Xy)Zb t=0;t<Yx&&Xy+t<n;++t){Zh Unit&u=Up[Xy+t]Yv h=u.B9;h<u.end;++h)Zb p:V5[Z5[h]]Z9 idx=owner[p]Zr idx>=Xy&&idx!=Xy+t)needed[Xy*Yx+t]|=1<<(idx-Xy);}}X4 Vx=Vb s.G);L1>link(n*(4*Yx+1))Yv Uh<n;++a)Zb b=Li,a-2*Yx);b<Yy n,a+2*Yx+1);++b Z9 x=Z5[Up[a].end-1],y=Z5[Up[b].B9];link[a*(4*Yx+1)+2*Yx+b-a]=Vx*sv(x,y)V4(x,y);}L1>dp(W0,Xk),Y4(W0);Zg<Z0 Kb>back((n+1)*W0);Z6>Y2(masks),advance(1<<Yx)Cm<masks;++m)Y2[m]=Y2[m>>1]+(m&1)Cm<(1<<Yx);++m)advance[m]=(m&1)?1+advance[m>>1]:0;dp[Yx-1]Q3 Je=0;Je<n;++Je Y0(Je&7)Lf&&J3;fill(Y4.Yl,Y4.Qr,Xk)Yv m=0;m<masks;++m Z9 Xy=Je-Y2[m]Zr Xy<0||Xy>=n Xt Jf=m<<Pj(n-Xy<Yx&&(Jf>>(n-Xy))Xt Wx=Up[Xy].B9;ll Lo=L0+Yn[Wx]Yv U9=Jf;U9;U9&=U9-1){Zh Z3&u=Up[Xy+Ve(U9)];Wx+=u.end-u.B9;Lo+=u.Wg Ws Jw=((1<<Yy Yx,n-Xy))-1)&~Jf Zi;Jw;Jw&=Jw-1 Z9 t=Ve(Jw),b=Xy+t Zr(needed[Xy*Yx+t]&~Jf)||Wx<Up[b].Ca||Wx>Up[b].latest Xt combined=Jf|(1<<t),Jc=advance[combined],dest=(combined>>(Jc+1))*Jv+Yx+t-Jc;Za Z1=Xk;Zc Q9 Q3 z=0;z<Jv;++z Qp Qx=dp[m*Jv+z]Zr Qx==Xk Xt a=Xy+z-Yx;if(a>=0)Qx+=link[a*(4*Yx+1)+2*Yx+b-a]Zr Qx>Z1){Z1=Qx;Q9=m*Jv+z;}Vj Z1==Xk)Zf Z1-=Hk*Za(Lo*Up[b].Zz)/B;if(Z1>Y4[Ly){Y4[Ly=Z1;back[(Je+1)*W0+Ly=Q9;}}}dp.Qn(Y4)Ws z=max_element(dp.Yl,dp.Yl+Jv)-dp.Yl Zr dp[z]==Xk)Zd;Z6>p(N)Xa end=N;Zb Je=n;Je>0;--Je Z9 Xy=Je-Y2[z/Jv],idx=Xy+z%Jv-Yx;Zh Z3&u=Up[idx];end-=u.end-u.B9;B1(L5+u.B9,L5+u.end,p.Yl+end);z=back[Je*W0+z];}Um;Cd exactBudget(Zk Y0 N>18||Lj<=B)Zd;Be,L0),Z1(W2,B+1);Zg<Z0 char>Qy(W2);Z6>need(N,0)Jl)Zb p:V0)Jo|=1<<p;Z1[0]Q3 Vs=0;Vs<W2;++Vs Y0 Vs)Lo[Vs]=Lo[Vs&(Vs-1)]+O[Ve(Vs)]Zr Z1[Vs]>B Xt Bk(Vs)Yv X0=(W2-1)^Vs;X0;X0&=X0-1 Jz=Ve(X0)Zr(Jo&~Vs)||Wx<Vq||Wx>Vl)Zf ll Xb=Z1[Vs]+Lo[Vs]*Wv Xa dest=Vs|Bl Zr Xb<Z1[Ly){Z1[Ly=Xb;Qy[Ly=v;}}Vj Z1.Hq<=B){Z6>p(N)Xa Vs=W2-1;Py=Qy[Vs];Vs^=1<<Kr;}s.W4 p);Ym}Cd exactBitmaskDP(Zk,Hn Y0 N<2||N>15||J3;Be,L0)Cm<W2;++m)Lo[m]=Lo[m&(m-1)]+O[Ve(m)];Z6>need(N,0)C3;Z3 Jp>{X4 NEG=-1e100;L1>dp(Zs)W2*N,NEG);Zg<uint8_t>par(Zs)W2*N,255)Vm cw=Zz*Xm;Kh H8!Jo&&Vq==0)dp[Zs)Bl*N+v]=-cw*Lg)(L0*Wv)Cm<W2;++m Y0(m&1023)Lf&&J3{}Xa Bk(m)Zr Wx>=N)Zf ll c=Lo[m];X4*Qm=&dp[Zs)m*N]Yv U9=((W2-1)^m);U9;U9&=U9-1 Jz=Ve(U9)Zr(Jo&~m)||Wx<Vq||Wx>Vl Ug costTerm=cw*Lg)(c*Wv),J8=NEG;Zc bestU=-1;Zb ub=m;ub;ub&=ub-1 Qz=Ve(ub)Vm Qx=Qm[u]Zr Qx<=-1e90 Ug nv=Qx+Vx*sv(Jn V4(Jn-costTerm;if(nv>J8){J8=nv;bestU=u;}Vj bestU>=0){Zw idx=Zs)(m|Bl)*N+v;if(J8>dp[idx]){dp[idx]=J8;par[idx]=(uint8_t)bestU;}}}}Zc Cb=Ck bestVal=NEG;Kh Qp Qx=dp[Zs)(W2-1)*N+v]Zr Qx>bestVal){bestVal=Qx;Cb=v;}Vj Cb<0)Zd{};Z6>p(N)Xa m=W2-1,Wn=Cb;Py=Wn;Zc Qo=par[Zs)m*N+Wn];m^=(1<<Wn);Wn=Qo;Cw p;}Vm Zz=Uy;Zb iter=0;iter<5 La;++iter Qp Qc);Z3 p=Q5=V1;Um Zr c>B)K5>Td);}}Kg smallSearch(Zk,Hn){Z6>Wm(N),need(N)C3;Z0 visits=0;Ys stopped=Zt Z3 dfs=[&](Z3&&self,Pf,Zc Vs,ll Lo,ll Xb,Za g,Za e)->Yr{if((++visits&4095)Lf&&Zo>=Zx)stopped=Hm if(stopped||Xb>B)Zd;if(k==N Qp f=logq(g)-Za(Xb)/B-0.002*e;if(f>Wa){s.W4 Wm);Ym}Zd;}Kh H8!(Vs&Bl)&&Vl<k)Zd;Kh Y0(Vs&Bl)||(Jo&~Vs)||Vq>k Xt Xz=k?Wm[k-1]:-1;Wm[k]=v;self(self,k+1,Vs|Bl,Lo+Ks,Xb+Vw*Lo+POUT[v]*Ks,g+sv(Pm,e+rv(Pm);}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;}X8 maxOverlap(){Z6>d(N+2,0)Yv Z4 v Cx a=Li,Vq),b=Yy K2,Vl);d[a]++;d[b+1]--Ws run=0,mx=0 U7){run+=d[k];mx=Xg mx,run);Cw mx;Cd Le(Zk
,Hn Y0 N<=15||J3;Zg<Z6>>C(N+1);Zg<ll>forcedO(N+1,L0)Xa maxC=0;Yi<=Hv){Kh Y0 Vl<k)forcedO[k]+=Ks;Vg Vq<k&&Vl>=k)C[k].K1;}maxC=Xg maxC,U6 C[k]Yj)Zr maxC>Ln)Zd;}Zg<Z6>>bitOf(N+1,Z6>(N,-1));Yi<=Hv)Zb Hz<U6 C[k]Yj;++b)Hx[C[k][b]]=b;Z3 Jp>{Yq St{Zn Vs;Vh Xz;Za Qx;Zc Qy;};Zg<Zg<pair<Vh,Zc>>>He(N+1);Zg<Zg<St>>lay(2);lay[0].Zm{0ull,-1,Bs,-1});V8 HSIZE=1<<20;Zc Tx=Yy DPBEAM,U6(18000000/Xg 1,N))H7 Tx<8000)Tx=8000;Zg<Zn>hkey(HSIZE,Ho);Z6>hval(HSIZE,-1),Ty;Ty.reserve(16384);Yi<Hv Y0(k&7)Lf&&J3{};Zn Cc=Ci Jx=-1;Z6>elig;Kh)if(Vq<=k&&Vl>=k){elig.K1 Zr Vl==k Y0 Hx[v]>=0)Cc|=1ull<<Hx[v];Y1 Jx=v;}}Zc szK=U6 C[k]Yj,nextBit[64]Yv Hz<szK;++b)nextBit[b]=bitOf[W8[C[k][b]];Yq EI{Zc v,ob,nb;Zn preq;};Zg<EI>einf;Ce:elig){Ys blk=Zt Zn preq Q3 u:V0 Y0 Qq<k Xt bu=Hx[u]Zr bu>=0)preq|=1ull<<bu;Y1{blk=Hm Xh}Vj!blk)einf.Zm{v,Hx[v],bitOf[W8[v],preq});}Z3&curL=lay[k&1];Z3&Jy=lay[!(k&1)];Jy.clear()Yv Wx:Ty){hkey[Wx]=Ho;hval[Wx]=-1;}Ty.clear()Yv si=0;si<U6 curL Yj;++si){Zh St&st=curL[si];Zn missM=Cc&~st.Vs;Zc nMiss=W3(missM)+(Jx>=0?1:0)Zr nMiss>1)Zf ll Lo=forcedO[k];Zn mm=st.Vs,proj=0;Y8 mm Z9 b=Xd(mm);mm&=mm-1;Lo+=O[C[k][b]]Xa nb=nextBit[b]Zr nb>=0)proj|=1ull<<nb;}for(Zh Z3&ei:einf Jz=ei.v;if(ei.ob>=0&&((st.Vs>>ei.ob)&1ull)T7 nMiss==1 Y0 Jx>=0 Y0 v!=Jx)Zf}Vg ei.ob<0||!((missM>>ei.ob)&1ull))Zf Vj(ei.preq&~st.Vs)!=0)Zf Zn nm=proj|(ei.nb>=0?(1ull<<ei.nb):0ull)Vm lk=st.Xz>=0?(Vx*sv(st.Pm V4(st.Pm):Bs;Za nv=st.Qx+lk-Zz*Za(Lo*Wv)*Xm;Zn Wo=((Zn)nm<<10)|(Zn)(v+1)Xa h=Jh Wo*0x9e3779b97f4a7c15ULL)>>(64-20));Y8 hkey[h]!=Ho&&hkey[h]!=Wo)h=(h+1)&(HSIZE-1)Zr hkey[h]==Ho){hkey[h]=Wo;hval[h]=U6 Jy Yj;Ty.Zm h);Jy.Zm{nm,(Vh)v,nv,si})L3{Zc ix=hval[h]Zr nv>Jy[ix].Qx){Jy[ix].Qx=nv;Jy[ix].Qy=si;}}}Vj Jy.Uf)Zd{}Zr Jy Yj>Tx){Ka(Jy.Yl,Jy.Yl+Tx,Jy.Qr,[](Zh St&a,Zh St&b){Zd a.Qx>b.Qx;});Jy.U8(Tx);}He[W8.reserve(Jy Yj)Zi Z3&v:Jy)He[W8.emplace_back(v.Xz,v.Qy);}Z3&fin=lay[N&1]Zr fin.Uf)Zd{}Xa bi Q3 i=1;i<U6 fin Yj;++i)if(fin[i].Qx>fin[bi].Qx)bi=i;Z6>ord(N)Xa ci=bi;V7=N;k>=1;--k){ord[k-1]=He[k][ci].W1;ci=He[k][ci].Xu;Cw ord;};Ze X4 MUL[6]={Uy,0.8,1.25,0.65,1.5,0.5}Yv sw=0;sw<DPSWEEP&&sw<6 La;++sw Qp Zz=Uy;Za Qc)*MUL[sw]Yv it=0;it<DPIT La;++it H9 p=Q5=V1 Vm prevBest=Wa;Um Zr sw==0)Qc)Zr c>B)K5>Td);Vg it>=1&&fabs(Wa-prevBest)<Wl)Xh}}}Zc main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;X4 TL=Pq"ROUTE_TL","4.75"));Ln=Q2"ROUTE_DPCAP","40")H7 Ln<1)Ln=Pj(Ln>40)Ln=40;DPIT=Q2"ROUTE_DPIT","8"));DPBEAM=Q2"ROUTE_DPBEAM","60000"));DPT=Pq"ROUTE_DPT","0.35"));DPSLK=Pq"ROUTE_DPSLK","0.9"));POSTDP=Q2"ROUTE_POSTDP","1"));DPSWEEP=Q2"ROUTE_DPSWEEP","3"));RNG Va(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);readAll();N Pl;L0=Xs;B=Xs;Qv.U8(N);O.U8(N);Te.U8(N);POUT.U8(N);Br=0;Uc){Qv[i]=readReal();O[i]=Xs;Te[i]=Xs;POUT[i]=Xs;Br+=Qv[i];C8+=Te[i]*L0+O[i]*POUT[i];}SR.assign(Zs)N*N,0)P5]=Yy Ch,100000u)P5]|=Yy Ch,1000u)<<17;Zc M Pl;K6.W6,{});V5.W6,{})Yv e=0;e<M;e++Qz Pl-1,v Pl-1;K6[u].K1;V0.Zm u);}lo.U8(N);hi.U8(N);Uc){lo[i]Pl-1;hi[i]Pl-1;}U=Br+100.0*(K2);Xm=Uy/Lg)B;Pg;Uc)Cp}Vm maxRowS Q3 Uh<N;a++Qp m Q3 Hz<N;b++)m=Xg m,sv(Qs);maxRowS+=m;}Tj=Xg Uy,Br+0.7*maxRowS);toll=.15;slotPrices();Hb(Uy/Tj);U0;C0>Q7;Z6>edf=K0[](Zc,Qa Vu(v);}H7 edf.Uf||!X2(edf)){V3 none(N,0);edf.clear();edfFrom(none,0,&edf);}Pn"edf",edf}H7 N>1)Pn"sidney",Q6(sidneyOrder(Yy TL*0.14,Zo+0.55)))}H7 N>1)Pn"nn",K0[](Zc Xz,Qa Xz<0?1e-9*Vu(v):wEdge(Pm;})})Vm Qu=Ph(N>1&&N<=600)Pn"cc",Q6(cycleCoverPath(Qu))}
H7 N>10)jointSeeds(Q7,Va,TL*0.13);Zq Wn;Ys have=Zt Za bestSeedF=-Z8;ll Wj=numeric_limits<ll>::Xg)Zi Z3&[name,p]:Q7 Y0!X2(p))Zf ll c=V1 Vm f=scoreF(p);Ys better=!have||(c<=B&&(Wj>B||f>bestSeedF))||(c>B&&Wj>B&&c<Wj)Zr better){Wn.W4 p);have=Hm bestSeedF=f;Wj=c;}Vj!have Y0!X2(edf))Zd 1;Wn.W4 edf);}Yw(Wn);Ys exact=N<=10&&smallSearch(Wn,TL*0.8)Zr N>=2&&!exact){exactBudget(Wn)Zr N<=15)exactBitmaskDP(Ku 0.30,Zo+0.6));Y1 Le(Ku DPT,Zo+DPSLK)H7 Wn.Xb>B){Hl(Wn,Va,7,1,1e10,TL*0.2)Yv Js=0;Js<8&&Wn.Xb>B&&Zo<TL*0.18;++Js)mergeChains(Wn,Va,0,N,1e6)Yv restart=0;Wn.Xb>B&&Zo<TL*0.96;++restart){Zq Tz=Wn;if(restart%3==1){Zh Z3&p=Q7[Zv(Q7 Yj)].Xu;if(X2(p))Tz.W4 p);}budgetPhase(Tz,Va,Yy TL*0.96,Zo+TL*0.065)H7 Tz.Xb<Wn.Xb)Wn=L2(Tz)Zr Wn.Xb>B)Hl(Wn,Va,7,1+Zv(5),1e10,TL*0.96);}}Yw(Wn);{Zc mobility=0;U4)mobility+=hi[i]-lo[i]Vm cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;anneal(Wn,Va,TL*(N<50?.962:cutoff),.7);Wn=Yz?Wn:Ko;if(N>=50&&!Yz Y0 POSTDP&&N>=150&&maxOverlap()<=Ln){Wn=Ko;Le(Ku.985,Zo+TL*0.45));Wn=Yz?Wn:Ko L3{Za tm=Zo Zr Hs)net.solve(Ku.945,tm+TL*0.05));buildNetEdges()Vm preBF=Wa;Ze Band w;w.apply(Wn,Va,TL*.98)Zr Hs&&Wa>preBF+Wl&&Zo<TL*.990){Wn=Ko;net.solve(Ku.992,Zo+TL*0.015),Li,Hs-960));}}}}Zq s=Yz?Wn:Ko;polish(s,TL*0.994)Zr!Yz&&Zo<TL){s=Ko;polish(s,TL);}}Q0&out=Yz?Wn.p:Ko.p;string buf U7){buf+=to_string(out[Bu?K2-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;}
