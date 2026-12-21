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
#define Zn WindowPenalty
#define Zo elapsed()
#define Zp State
#define Zq (size_t
#define Zr ;if(
#define Zs false;
#define Zt shortlist
#define Zu rng.range
#define Zv uint64_t
#define Zw size_t
#define Zx unsigned
#define Zy pressure
#define Zz price
#define Z0 deadline
#define Z1 best
#define Z2 range
#define Z3 s.p
#define Z4 auto
#define Z5 v=0;v<N;
#define Z6 Ze inline
#define Z7 Zg<Zc
#define Z8 numeric_limits<Za>::infinity()
#define Z9 Zb i=0;i
#define Ya ){Zc
#define Yb Zd Zs
#define Yc Ze void
#define Yd Zb u=0;u<N;u++)
#define Ye Zb u=0;u<N;u++
#define Yf Zk,Zh Move&m
#define Yg s.pos
#define Yh s.invQG
#define Yi [505]
#define Yj Zb k=0;k
#define Yk .size()
#define Yl begin()
#define Ym offerBest(s);
#define Yn s.PO
#define Yo Zb u=0;u<N;
#define Yp void
#define Yq Zd true;
#define Yr struct
#define Ys next
#define Yt bool
#define Yu count
#define Yv Zh Zk
#define Yw s.PP
#define Yx offerBest
#define Yy width
#define Yz ;Zb
#define Y0 min(
#define Y1 else
#define Y2 precedenceBlock(s
#define Y3 (Zc a,Zc b)
#define Y4 recent
#define Y5 while(
#define Y6 ){if(
#define Y7 prefix
#define Y8 sizeof(Zc)
#define Y9 ;Zc
#define Xa cost
#define Xb weight
#define Xc distance
#define Xd IN[IP]>='0'&&IN[IP]<='9')
#define Xe empty()
#define Xf right
#define Xg break;
#define Xh Zb j=0;j
#define Xi Ya a=m.a,b=m.b,c
#define Xj max(
#define Xk impossible
#define Xl 524287)
#define Xm INV_B
#define Xn __builtin_ctzll
#define Xo value
#define Xp diff
#define Xq fraction
#define Xr mainPass
#define Xs __builtin_ctz
#define Xt readInt()
#define Xu )Zf Zc
#define Xv second
#define Xw m.type
#define Xx [&](Zc
#define Xy start
#define Xz front
#define X0 last
#define X1 left
#define X2 side
#define X3 Z3[k]
#define X4 validOrder
#define X5 int16_t
#define X6 preferred
#define X7 forbidden
#define X8 RNG&rng
#define X9 Zh Za
#define Va rng.Ys()
#define Vb rng
#define Vc total
#define Vd iters
#define Ve }if(
#define Vf Y1 if(
#define Vg 131071)
#define Vh scale
#define Vi Ze Za
#define Vj ;Za
#define Vk Ze Zc
#define Vl delta
#define Vm netEdgeTotal
#define Vn hi[v]
#define Vo &65535
#define Vp applyMove(s,m)
#define Vq mask
#define Vr >>17)
#define Vs smithRatio
#define Vt before
#define Vu lo[v]
#define Vv PIN[v]
#define Vw Z9<N;i++
#define Vx Zb Z5
#define Vy Yg[v]
#define Vz pred[v]
#define V0 1.0/Xj 1.0,Qsum+
#define V1 fullCost(p)
#define V2 1.0
#define V3 slope
#define V4 Zh Zc
#define V5 Zg<char>
#define V6 -0.002*rv
#define V7 pred
#define V8 coalFwd
#define V9 Zb k
#define Ua constexpr Zc
#define Ub m.c
#define Uc x=Z3[a],y=Z3
#define Ud m.a
#define Ue BEST.p.Xe
#define Uf Yz a=0;a<N;
#define Ug Move
#define Uh )Zf Za
#define Ui a=0;a
#define Uj deltaF(s,m
#define Uk (IN[IP++]-'0')
#define Ul frac
#define Um clamp(
#define Un s.at
#define Uo considerRoute(s,p)
#define Up dGi;s.Ei+=m.dEi;s.syncGE(
#define Uq coalBwd
#define Ur units
#define Us chain
#define Ut Za Zz,Za Zy
#define Uu Yn[b]-Yn[a]
#define Uv .001+38*Y0.01,Yh)
#define Uw Z3[i
#define Ux prepareIncoming()
#define Uy Yw[b]-Yw[a]
#define Uz accepted
#define U0 makeCandidates()
#define U1 r.Z2
#define U2 IN[IP]==
#define U3 v:succ[u]
#define U4 Z9<N;++i
#define U5 Vx v++)if(rem[v]
#define U6 resize
#define U7 bits
#define U8 BEST_F
#define U9 invT
#define Wa freeAll
#define Wb multiplier
#define Wc reject
#define Wd memory0
#define We tokens
#define Wf offset
#define Wg fill_n
#define Wh bestSeedCost
#define Wi u][v]
#define Wj 1e-12
#define Wk order
#define Wl key
#define Wm carry
#define Wn feasibleSamples
#define Wo Z6 Yt
#define Wp (Zc)
#define Wq V9=a;k<b;k++
#define Wr ;}Zc
#define Ws deltaBlock(s,m)
#define Wt Vv+O[v]*POUT[v]
#define Wu len
#define Wv pos
#define Ww depth
#define Wx BADN
#define Wy cells
#define Wz first
#define W0 size
#define W1 init(
#define W2 >>32)
#define W3 assign(N
#define W4 Zn::Xc
#define W5 k+1]
#define W6 s,m)
#define W7 Zc v){Zd
#define W8 i][j]
#define W9 Xa+=m.dC;s.Gi+=m.Up)
#define Qa cur
#define Qb rebuild
#define Qc prevDepth
#define Qd costPrice
#define Qe incumbent
#define Qf candidate
#define Qg 1ULL<<
#define Qh .jobs
#define Qi ){Za
#define Qj Vb.uni()
#define Qk ;Yj<N;k++
#define Ql rank
#define Qm row
#define Qn swap
#define Qo prev
#define Qp hi[u]
#define Qq end()
#define Qr Y4.Yu
#define Qs a,b)
#define Qt memcpy
#define Qu coverBound
#define Qw win
#define Qx val
#define Qy parent
#define Qz __builtin_popcount
#define Q0 Ya u
#define Q1 Zh Z7>
#define Q2 ;memmove(p
#define Q3 v=Y4.Ys[u]
#define Q4 =0;Zb
#define Q5 cutoff=Xj 0.,ans.Wl-noise)-center
#define Q6 solveLinear(V3,Zz)Zr p.Xe)Xg ll c
#define Q7 repairToward
#define Q8 seeds
#define Q9 alpha
#define Ja prior
#define Jb feasibleMove
#define Jc from
#define Jd shift
#define Je dueOrder
#define Jf layer
#define Jg selected
#define Jh m.dGi
#define Ji Zc((
#define Jj m.dEi
#define Jk m.b
#define Jl Yz Z5++v
#define Jm u,v)
#define Jn need[v]
#define Jo solveLinear=[&](Za V3,Za Zz)->Z7
#define Jp >>19)
#define Jq alternatives(s);U0;initQ(Zt);Ux
#define Jr pass
#define Js gap
#define Jt edgeScale
#define Ju coin
#define Jv span
#define Jw available
#define Jx mustFresh
#define Jy nxtL
#define Jz Z3.data()
#define J0 s,Vb,m
#define J1 Zo>=Z0)Zd
#define J2 refreshValues(s);refreshBad(s)
#define J3 v=0;Y5 Xd v=v*10
#define J4 x=Z3[p1],y=Z3[p2
#define J5 Yf Xi=m.j,d=Ub+1
#define J6 bestV
#define J7 PREFN
#define J8 nth_element
#define J9 short
#define Ka netEdgeFreq
#define Kb netStrength
#define Kc job
#define Kd Ze Z7
#define Ke Ze Yt
#define Kf Vx++v
#define Kg Zh{Zd
#define Kh lo[u]
#define Ki r.Ys()
#define Kj Zi Zw i=0;i
#define Kk ;Zh Zj M=0x1FFFFu;Jh=Ji n1&M)
#define Kl 56&15)<activeP&&na)u=active[(
#define Km .001
#define Kn BEST
#define Ko Mask
#define Kp m.dC
#define Kq p[k]
#define Kr O[v]
#define Ks Yg[u]
#define Kt y==x||y==x+1)Yb
#define Ku Y3{Zd(a<0||b<0)
#define Kv changed
#define Kw .000002
#define Kx ranking
#define Ky choices
#define Kz scheduleBy(
#define K0 (Zj)
#define K1 Zm v)
#define K2 Zk,Zn&w
#define K3 Zz=Y0 1e6,Zz*2.5+0.5);Vf Zz
#define K4 succ
#define K5 flow
#define K6 remCount
#define K7 lambda
#define K8 precedenceSwap
#define K9 edgePrices
#define Ha credit
#define Hb gain
#define Hc trace
#define Hd high
#define He unit
#define Hf generation
#define Hg minbin
#define Hh improved
#define Hi costWeight
#define Hj frontierSearch
#define Hk Ya v
#define Hl true;
#define Hm Za Z0
#define Hn ~0ULL
#define Ho )if(
#define Hp back()
#define Hq N-1
#define Hr template<class
#define Hs net.n
#define Ht Xr&&Zt
#define Hu Qw.Vc
#define Hv N;++k
#define Hw crossed[u]
#define Hx bitOf[k]
#define Hy pair<Zc,Zc
#define Hz b=0;b
#define H0 temp+(b-a)
#define H1 Ya p1=Ud,p2=Ub
#define H2 Ug m Zr!propose(J0)Uh d=Uj
#define H3 Za)Gi*0.001;E=(Za)Ei*0.001
#define H4 ;Jj=Ji n1 Vr+(n2 Vr+(n3 Vr
#define H5 Jj+=Ji t Vr+(z Vr)-Ji l Vr
#define H6 Wm>=0?Wm:coins[Va&4095]/U9
#define H7 >>16
#define H8 (branch?Xv:Z1)
#define H9 Zh Yf Xi=Ub,lenA=b-a,lenB
#define La seen
#define Lb ==0
#define Lc (Za
#define Ld ){Z4
#define Le s.Xa
#define Lf ]Zr v<0)Yb
#define Lg Yv,RNG&r,Ug&m
#define Lh ;Zj e=Zl[x][y]
#define Li Uo Zr c>B)K3>V2)Zz=Xj V2
#define Lj ctx
#define Lk ANC_W
#define Ll indeg
#define Lm place
#define Ln fresh
#define Lo merit
#define Lp extension
#define Lq chainStep
#define Lr )Zr
#define Ls Z6 Za
#define Lt Yb Zc
#define Lu dest]
#define Lv Zg<Za
#define Lw std::move
#define Lx ;}Y1
#define Ly refresh(s
#define Lz Z3.Yl
#define L1 Zz,Zy
#define L2 tableQ[u]
#define L3 [i])
#define L4 Xx i,Zc j
#define L5 -Ji o1 Vr+(o2 Vr+(o3 Vr
#define L6 Zr t>Z0)Xg Za Ul=(t-Xy)
#define L7 w=Xj 0,Xj LOK[j]-sh,HIK
#define L8 PIN
#define L9 ANC_BS
#define Ta DESC_BS
#define Tb placed
#define Tc listSchedule
#define Td QG_EST
#define Te feasibleSwap
#define Tf gammaX
#define Tg old
#define Th update
#define Ti reverse
#define Tj origin
#define Tk retried
#define Tl stop
#define Tm target
#define Tn soft
#define To closeWindows
#define Tp stride
#define Tq touched
#define Tr attempt
#define Ts Xj 0
#define Tt logq(G
#define Tu 0;Za
#define Tv Ub+1
#define Tw Zc(L8 L3,X5(lo L3,X5(hi L3
#define Tx Jk-Ud,y=Tv-Jk,t Yi Zr x
#define Ty tax[Wi
#define Tz .002*rv
#define T1 minv[j]
#define T2 )Zf if(
#define T3 invQ[v]
#define T4 Ud=a;Jk
#define T5 Us[1]Qh
#define T6 w[Zq)a*n+nxt
#define T7 Ya L7[j]+sh));mx=Xj mx
#define T8 V4 W0=1<<N;Zg<ll>Lj(W0
#define T9 rev
#define Ba bid
#define Bb ++Ya
#define Bc -Yn
#define Bd i+1
#define Be &&Zo<Z0
#define Bf (1<<v)
#define Bg Qa,Y0 TL*
#define Bh BADA[U1(Wx)]
#define Bi p+x,Y8*y)
#define Bj s.Qb(Ud,Ub);
#define Bk SR[Zq)a*N+b]
#define Bl Jh+=Ji t&Vg+(z&Vg)-Ji
#define Bm Qsum
#define Bn 0.0
#define Bo mirrored
#define Bp canBeAdj
#define Bq priority
#define Br incoming
#define Bs smithWithin
#define Bt base
#define Bu copy
#define Bv cheapest
#define Bw crossVal
#define Bx shock
#define By scal
#define Bz timeoutR
#define B1 bound
#define B2 ratio
#define B3 __builtin_popcountll
#define B4 begin
#define B5 earliest
#define B6 bestLast
#define B7 mustBitMask
#define B8 }Yc
#define B9 Zb v
#define Ca -Yw
#define Cb Yi Yi
#define Cc readMilli()
#define Cd indexRows()
#define Ce Yv,X8
#define Cf -1;Za
#define Cg BESTV[a]
#define Ch Yz m=1;m
#define Ci (e&Xl*Km*Yh
#define Cj w=0;w<W;w++
#define Ck data0[i]={Zc(O L3,Tw
#define Cl i=Hq;i>=0;i--Q0=topo
#define Cm Kj<q Yk;i++)for(Z4&e
#define Cn t,Y8*x)Lx{Qt(t,Bi Q2
#define Co j++T7,w);sum+=w*Xb[j
#define Cp Qi V3=V0(Ue?s.G:Kn.G
#define Cq add
#define Cr ans
#define Cs skipWs()
#define Ct &&Qr>=4
#define Cu (Vd&8191)Lb
#define Cv Zg<pair<string,Z7>>
#define Cw ++Jr){U4 Qi Z1=-1e6
#define Cx e.cap>Wj&&lvl[e.to]
#define Cy Jl)Zb u:Vz)Jn|=1<<u
#define Cz Ji o1&M)+(o2&M)+(o3
#define C0 [i]-res[j]:Xb[W8-Ba
#define C1 Yb Xw=2;T4=b;Ub=d-1
#define C2 ;Bl l&Vg+(h&Vg);H5+
#define C3 anchorCost
#define C4 PREF
#define C5 pool
#define C6 seed
#define C7 bias
#define C8 estimateT0
#define C9 backup
#define Pa center
#define Pb counts
#define Pc }Zd
#define Pd Zc k
#define Pe propagateWindows()
#define Pf 0;Zc
#define Pg 0;if
#define Ph };Yr
#define Pi 1;if
#define Pj w.Y7
#define Pk =Wp Xt
#define Pl X0,v)
#define Pm Q8.Zm{
#define Pn t-1]
#define Po Uw-1]
#define Pp w.Vl(s
#define Pq (k<64?a:b)
#define Pr ready.push({Vn,v})
#define Ps *Xm,-0.5*Vh,2.0*Vh
#define Pt Yz X2=0;X2<2;X2 Bb
#define Pu Y6!(k&3)&&Zo>Tl)Xg
#define Pv V9=Hq;k>=0;--k){Kq
#define Pw p=Jz+Ud,x=Tx<y){Qt
#define Px x=Jr%2?Ba[i]:res[i
#define Py ;Zj l=sr(x,v),h=sr
#define Pz ,z=sr(y,v)C2(h Vr)
#define P0 Kj<Zq)N*N;i++)SR[i
Yr RNG{Zv s;explicit RNG(Zv x):s(x?x:88172645463325252ULL){}Zv Ys(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Za uni(){Zd(Ys()>>11)*(V2/9007199254740992.0)Wr Z2(Zc n){Zd Wp(((Ys()W2*(Zv)K0 n)W2;}};Ze Zh char*envs(Zh char*k,Zh char*d){Zh char*v=getenv(k);Zd v?v:d;}Ze V5 IN;Ze Zw IP=0;Yc readAll(){IN.U6(1<<22);Zw Wu=0 Zi;;Y6 Wu==IN Yk)IN.U6(IN Yk*2);Zw r=fread(IN.data()+Wu,1,IN Yk-Wu,stdin)Zr r==0)Xg Wu+=r;}IN.U6(Wu);IN.Zm 0);B8 Cs{Y5 IN[IP]&&(U2' '||U2'\n'||U2'\r'||U2'\t'||U2'\v'||U2'\f'))IP++;}Ze ll Xt{Cs;ll J3+Uk;Zd v;}Ze Zj Cc{Cs;Zj J3+K0 Uk;v*=1000;if(U2'.'){IP++;Zj Vh=100;Y5 Xd{v+=Vh*K0 Uk;Vh/=10;}Pc v;}Vi readReal(){Cs Vj J3+Uk Zr U2'.'){IP++Vj f=0.1;Y5 Xd{v+=Uk*f;f*=0.1;}Pc v;}Vk N;Ze ll L0,B;Ze Lv>Qv;Ze Zg<ll>O,L8,POUT;Ze Zg<Zj>SR;Ze Zg<Z7>>K4,V7;Kd>lo,hi;Vi Bm,U;Z6 Zj sr Ku?0u:Bk;}Ls sv Ku?Bn:Lc)(Bk&0x1FFFFu)*0.001;}Ls rv Ku?Bn:Lc)(Bk Vr*0.001;}Ls logq(Za G){Zd U==0?Bn:log(Xj Bm+G,Wj));}Vi Xm=V2;Ls dlogqFast(Za G,Za invQG,Za dG Y6 U==0)Zd Bn;if(invQG>V2||Bm+G+dG<V2)Zd Tt+dG)-Tt)Vj x=dG*invQG;if(x>=0.05||x<=-0.05)Zd Tt+dG)-Tt);Zd x*(V2-x*(0.5-x*(V2/3.0-x*0.25)));}Ls fastAccept(Za z Qi zc=z>-20.0?z:-20.0;zc=zc<Bn?zc:Bn;int32_t U7=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Qt(&r,&U7,sizeof r)Vj v=z>-20.0?Lc)r:Bn;Zd z>=Bn?V2:v;}Ke Bo;Ze ll C3;Ze ll fullCost(Q1&p){ll Lj=0,c=C3;Zb a:p){c+=L8[a]*Lj;Lj+=O[a];Pc c;B8 fullGEi(Q1&p,ll&Gi,ll&Ei){Gi=Ei=0;Yj+1<N;k++){Zj v=SR[Zq)Kq*N+p[W5];Gi+=v&0x1FFFFu;Ei+=v>>17;}B8 fullGE(Q1&p,Za&G,Za&E){ll Gi,Ei;fullGEi(p,Gi,Ei);G=(H3;}Vi scoreF(Q1&p Qi G,E;fullGE(p,G,E);Zd Tt)-Lc)V1/Lc)B-0.002*E;}Ke X4(Q1&p Y6(Zc)p Yk!=N)Yb Z7>Wv(N,-1)Qk Y6 Kq<0||Kq>=N||Wv[Kq]!=-1)Yb Wv[Kq]=k;}Yd{if(Wv[u]<Kh||Wv[u]>Qp)Yb Zb U3)if(Wv[u]>=Wv[v])Yb}Yq}Yr Data{Zc o,p;X5 e,l;};Ze Data data0 Yi;Kd>topo;Vk Lk=0;Ze Zg<Zv>L9,Ta;Wo isAnc Y3{Zd(L9[Zq)a*Lk+(b>>6)]>>(b&63))&1ULL;}Wo hasInter Y3{Zh Zv*da=&Ta[Zq)a*Lk],*ab=&L9[Zq)b*Lk]Yz w=0;w<Lk;++w)if(da[w]&ab[w])Yq Yb}Wo Bp Y3{Zd a!=b&&!isAnc(Qs&&Xj lo[a]+1,lo[b])<=Y0 hi[a]+1,hi[b])&&!hasInter(Qs;B8 Pe{Z7>Ll(N,0);Yd Zb U3)Ll[v]++;topo.clear();Z7>st;Yd if(!Ll[u])st.Zm u);Y5!st.Xe Q0=st.Hp;st.pop_back();topo.Zm u)Yz U3 Ho--Ll[v]Lb)st.K1 Wr W=(N+63)/64;Lk=W;Zg<Zv>desc(Zq)N*W,0),anc(Zq)N*W,0)Yz Cl[i]Yz U3){desc[Zq)u*W+v/64]|=Qg(v%64)Yz Cj)desc[Zq)u*W+w]|=desc[Zq)v*W+w];}}Vw Hk=topo[i]Yz u:Vz){anc[Zq)v*W+u/64]|=Qg(u%64)Yz Cj)anc[Zq)v*W+w]|=anc[Zq)u*W+w];}}L9=anc;Ta=desc;Z4 members=[&](Zh Zg<Zv>&bs,Zc u){Z7>out;Zb Cj){Zv x=bs[Zq)u*W+w];Y5 x Ya b=Xn(x);out.Zm w*64+b);x&=x-1;}Pc out;}Yz round=0;round<4;round++){Yt Kv=Zs Zb Cl[i];Z7>d=members(desc,u)Zr d.Xe)Zf Z7>hs;B9:d)hs.Zm Vn);sort(hs.Yl,hs.Qq)Y9 Z1=Qp Zi Zw k=0;k<hs Yk;k++)Z1=Y0 Z1,hs[k]-Wp(k+1)Lr Z1<Qp){Qp=Z1;Kv=Hl}}Vw Hk=topo[i];Z7>a=members(anc,v)Zr a.Xe)Zf Z7>ls;Zb u:a)ls.Zm Kh);sort(ls.rbegin(),ls.rend())Y9 Z1=Vu Zi Zw k=0;k<ls Yk;k++)Z1=Xj Z1,ls[k]+Wp(k+1)Lr Z1>Vu){Vu=Z1;Kv=Hl}Ve!Kv)Xg}}Ke edfFrom(Zh V5&Tb,Zc Xy,Z7>*out=nullptr){Z7>Ll(N,0);Yd if(!Tb[u])Zb U3)Ll[v]++;Zg<Z7>>bucket(N+1);priority_queue<Hy>,Zg<Hy>>,greater<Hy>>>ready;Z4 release=Xx v,Pd Y6 Vu<=k)Pr;Y1 bucket[Vu].K1;};Yd if(!Tb[u]&&Ll[u]Lb)release(u,Xy)Yz k=Xy;k<N;k++){B9:bucket[k])Pr;bucket[k].clear(Lr ready.Xe)Yb Z4[h,v]=ready.top();ready.pop(Lr h<k)Yb if(out)out->K1 Yz w:K4[v]Ho--Ll[w]Lb)release(w,k+1);}Yq}Hr Priority,class OnPick>Kd>Tc(Priority Bq,OnPick onPick){Z7>Br(N),due(N),Wk;V5 Tb(N)Jl){Br[v]=Vz Yk;++due[Vn];}Yj<Hv Ya Yu=0,cut=k Zi;cut<N;++cut){Yu+=due[cut]Zr Yu>=
cut-k+1)Xg}Zc Z1=-1,X0=k?Wk.Hp:Cf Xo=-Z8 Jl Y6 Tb[v]||Br[v]||Vu>k||Vn>cut||Vn<k Uh x=Bq(Pl Zr x>Xo){Z1=v;Xo=x;}Ve Z1<0)Zd{};Wk.Zm Z1);Tb[Z1]=1;--due[hi[Z1]]Yz v:K4[Z1])--Br[v];onPick(Z1);Pc Wk;}Kd>Kz Zh function<Za(Zc,Zc)>&Bq){Zd Tc(Bq,[]Wp{});}Kd>Q7(Q1&desired){Z7>Ql(N)Qk)Ql[desired[k]]=k;Zd Kz Xx,W7-Lc)Ql[v];});}Vi Td=V2;Ls wEdge Y3{Zd sv(Qs-0.002*Td*rv(Qs;}Vi Vs(W7 Kr==0?1e18:Lc)Vv/Lc)Kr;}Yr Dinic{Yr E{Zc to;Za cap;Zc T9;};Zg<Zg<E>>g;Z7>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Yp Cq(Zc a,Zc b,Za c){g[a].Zm{b,c,Wp g[b]Yk});g[b].Zm{a,0,Wp g[a]Yk-1});}Yt bfs(Zc s,Zc t){fill(lvl.Yl,lvl.Qq,-1);lvl[s]=0;Z7>q{s}Cm:g[q[i]]Ho Cx<0){lvl[e.to]=lvl[q[i]]+1;q.Zm e.to);Pc lvl[t]>=0;}Za dfs(Zc v,Zc t,Za f Y6 v==t)Zd f;Zb&i=it[v];i<Wp g[v]Yk;i++){E&e=g[v][i]Zr Cx==lvl[v]+1 Qi d=dfs(e.to,t,Y0 f,e.cap)Lr d>Wj){e.cap-=d;g[e.to][e.T9].cap+=d;Zd d;}}Pc 0;}Za K5(Zc s,Zc t Qi f=0;Y5 bfs(s,t)){fill(it.Yl,it.Qq,0);Y5 Za d=dfs(s,t,1e300))f+=d;Pc f;}V5 sourceSide(Zc s){V5 La(g Yk,0);Z7>q{s};La[s]=1 Cm:g[q[i]]Ho e.cap>Wj&&!La[e.to]){La[e.to]=1;q.Zm e.to);Pc La;}};Kd>Bs(Zh V5&inSet){Z7>X1(N,0)Yz Z5 v++Ho inSet[v])Zb u:Vz)if(inSet[u])X1[v]++;priority_queue<pair<Za,Zc>>pq;Vx v++Ho inSet[v]&&!X1[v])pq.push({Vs(v),-v});Z7>out;Y5!pq.Xe Hk=-pq.top().Xv;pq.pop();out.K1 Yz w:K4[v]Ho inSet[w]&&--X1[w]Lb)pq.push({Vs(w),-w});Pc out;}Kd>sidneyOrder(Hm){V5 rem(N,1)Y9 K6=N;Z7>out;Y5 K6>0 Be){Z7>avail;U5){Yt ok=Hl Zb u:Vz)if(rem[u]){ok=Zs Xg}if(ok)avail.K1 Wr zero=-1;B9:avail)if(Kr==0){zero=v;Xg}if(zero>=0){out.Zm zero);rem[zero]=0;K6--;Zf}Zc J6=avail[0]Yz v:avail)if(Vs(v)>Vs(J6))J6=v;V5 A(N,0);A[J6]=1;Za K7=Vs(J6),Vh=1;U5)Vh+=Vv+K7*Kr Yz iter=0;iter<40;iter Bb s=N,t=N+1;Dinic d(N+2)Vj Wv=0;U5 Qi w=Vv-K7*Kr Zr w>0){d.Cq(s,v,w);Wv+=w;}Vf w<0)d.Cq(v,t,-w)Yz u:Vz)if(rem[u])d.Cq(v,u,1e300);}Za f=d.K5(s,t)Zr Wv-f<=1e-9*Vh)Xg V5 X2=d.sourceSide(s),C(N,0)Vj sp=0,so=Pf cnt=0;U5&&X2[v]){C[v]=1;sp+=Vv;so+=Kr;cnt++;Ve!cnt||so<=0)Xg Za nl=sp/so;if(nl<=K7*(1+Wj))Xg K7=nl;A=C;}Z7>part=Bs(A)Yz v:part){out.K1;rem[v]=0;K6--;}Ve K6>0)B9:Bs(rem))out.K1;Zd out;B8 jointSeeds(Cv>&Q8,X8,Hm){Zg<ll>extra(N*N),initial(N);Yo++u)Kf){ll inversion=Xj 0LL,Kr*L8[u]-O[u]*Vv);extra[u*N+v]=inversion;initial[v]+=inversion;}X9 prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zi Za Zz:prices Y6 Zo>Z0)Xg Z4 loss=initial;Z4 Xo=Xx X0,W7 wEdge(Pl/Td-Zz*Za(loss[v])/B+0.04*Qj/N;};Z4 picked=Xx u){Kf)loss[v]-=extra[u*N+v];};Z4 Wk=Tc(Xo,picked)Zr X4(Wk))Pm"joint",Lw(Wk)});}}Kd>assignment(Zh Lv>&w,Zc n,Za sign){X9 INF=Z8;Lv>u(n+1,0),v(n+1,0),minv(n+1);Z7>p(n+1,0),way(n+1,0);V5 used(n+1)Yz i=1;i<=n;i++){p[0]=i;Zc j0=0;fill(minv.Yl,minv.Qq,INF);fill(used.Yl,used.Qq,0);do{used[j0]=1;Zc i0=p[j0],j1=Tu Vl=INF;X9*Qm=&w[Zq)(i0-1)*n]Yz j=1;j<=n;j++Ho!used[j]Qi Qa=sign*Qm[j-1]-u[i0]-v[j]Zr Qa<T1){T1=Qa;way[j]=j0;Ve T1<Vl){Vl=T1;j1=j;}}Xh<=n;j++Ho used[j]){u[p[j]]+=Vl;v[j]-=Vl Lx T1-=Vl;j0=j1;}Y5 p[j0]!=0);do{Zc j1=way[j0];p[j0]=p[j1];j0=j1;}Y5 j0);Pc p;}Kd>cycleCoverPath(Za&Qu Ya n=N+1;X9 FORBID=-1e7;Lv>w(Zq)n*n,FORBID)Uf a++)Zb Hz<N;b++Y6!Bp(Qs)Zf w[Zq)a*n+b]=wEdge(Qs;}Vx v++Y6 Vu==0)w[Zq)N*n+v]=Pg(Vn==Hq)w[Zq)v*n+N]=0;}Z4 p=assignment(w,n,-1);Z7>nxt(n)Yz j=1;j<=n;j++)nxt[p[j]-1]=j-1;Qu Q4 Ui<n;a++)Qu+=T6[a]];Z7>cyc(n,-1);Z4 label=[&](){fill(cyc.Yl,cyc.Qq,-1)Y9 c Q4 s=0;s<n;s++Ho cyc[s]<0 Ya x=s;Y5 cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;Pc c;}Y9 ncyc=label();Y5 ncyc>1 Qi Z1=-Z8;Zc ba=-1,bb=-1;Zb Ui<n;a++Qi wa=T6[a]]Yz b=a+1;b<n;b++Ho
cyc[a]!=cyc[b]Qi g=T6[b]]+w[Zq)b*n+nxt[a]]-wa-w[Zq)b*n+nxt[b]]Zr g>Z1){Z1=g;ba=a;bb=b;}}}Qn(nxt[ba],nxt[bb]);ncyc=label();}Z7>path;Zb x=nxt[N];x!=N;x=nxt[x])path.Zm x);Zd path;}Yr Zp{Z7>p,Wv;Zg<ll>PO,PP;ll Xa=0,Gi=0,Ei=Tu G=0,E=0,invQG=V2;Yp syncGE(){G=(H3;invQG=(Bm+G>=V2)?(V2/(Bm+G)):2.0;}Yp W1 Q1&perm){p=perm;Wv.W3,0);PO.W3+1,0);PP.W3+1,0);Qb(0,Hq);Xa=V1;fullGEi(p,Gi,Ei);syncGE();}Yp Qb(Zc a,Zc c){V9=a;k<=c;k++){Wv[Kq]=k;PO[W5=PO[k]+O[Kq];PP[W5=PP[k]+L8[Kq];}}Za F()Kg Tt)-Lc)Xa*Xm-0.002*E Wr at(Pd)Kg(k<0||k>=N)?-1:Kq;}Ph Ug{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z6 Yp deltaBlock(Yv,Ug&m Xi=Ub;Zc pa=Un(a-1),x1=Z3[a],xb=Z3[b-1],y1=Z3[b],yc=Z3[c],nc=Un(c+1);Zj o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Kk+(n2&M)+(n3&M))-Cz&M))H4)L5);ll OA=Uu,PA=Uy,OB=Yn[c+1]Bc[b],PB=Yw[c+1]Ca[b];Kp=OB*PA-OA*PB;}Wo precedenceBlock(H9=c-b+Pi(lenA<=lenB){Wq)Zb y:K4[X3]Ya q=Yg[y]Zr q>=b&&q<=c)Yb}}Y1{V9=b;k<=c;k++)Zb x:V7[X3]Ya q=Yg[x]Zr q>=a&&q<b)Yb}}Yq}Wo feasibleBlock(H9=c-b+1;Wq)if(k+lenB>hi[X3])Yb V9=b;k<=c;k++Ho k-lenA<lo[X3])Yb Zd Y2,m);}Z6 Yp applyBlock(Yf Ya*Pw(t,p,Y8*x)Q2,Bi;Qt(p+y,Cn+y,p,Y8*x);Qt(p,t,Y8*y);}Bj}Z6 Yp deltaSwap(Yv,Ug&m H1;Zc J4],a=Un(p1-1),b=Z3[p1+1],c=Z3[p2-1],d=Un(p2+1);Zj o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Kk+(n2&M)+(n3&M)+(n4&M))-Cz&M)+(o4&M))H4+(n4 Vr)L5+(o4 Vr);ll OM=Yn[p2]Bc[p1+1],PM=Yw[p2]Ca[p1+1];Kp=(O[y]-O[x])*PM+O[y]*L8[x]+OM*L8[x]-O[x]*L8[y]-OM*L8[y];}Wo K8(Zh Yf H1,J4]Yz z:K4[x]Ya q=Yg[z]Zr q>p1&&q<=p2)Yb}Zb z:V7[y]Ya q=Yg[z]Zr q>=p1&&q<p2)Yb}Yq}Wo Te(Zh Yf H1,J4]Zr hi[x]<p2||lo[y]>p1)Yb Zd K8(W6;}Z6 Yp applySwap(Yf){Qn(Z3[Ud],Z3[Ub]);Bj}Z6 Zc pickDist(X8 Y6 N<=1)Zd 1;Zv r=Va;Zj hi32=K0(r W2,lo32=K0 r;Zc lim=(lo32<3435973837u)?Y0 Hq,12):(Hq);Zd 1+Wp(((Zv)hi32*K0 lim)W2;}Ze Zg<Z7>>X6;Kd>C4,J7;Vi res Yi,Ba Yi,Xb Cb,Q9,bPrice,Tf;Vk Ww;Vi tax Cb,toll;Ze ll prof Cb;Vk lowP Yi,highP Yi;Yc slotPrices(){Ye Ya l=0,n=0;ll a Yi Yz Z5 v++Ho u!=v Y6 isAnc(Jm||Vn<=Kh)++l;Vf!isAnc(v,u)&&Vu<Qp)a[n++]=Kr*L8[u]-O[u]*Vv;}sort(a,a+n);ll*p=prof[u];p[l]=0;Yj<n;++k)p[l+W5=p[l+k]+a[k]Y9 x=lowP[u]=Xj l,Kh),y=highP[u]=Y0 l+n,Qp);ll Bt=*min_element(p+x,p+y+1)Yz k=x;k<=y;k++)Kq-=Bt;}Yd Vx v Bb l=Xj lowP[u],lowP[v]-1),r=Y0 highP[u],highP[v]-1)Zr l>r){Ty=1e5;Zf}Z4 f=Xx k){Zd prof[u][k]+prof[v][W5;};Y5 l<r Ya m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Y1 r=m;}Ty=Xm*f(l);}B8 K9(Za t){Q9=.72;bPrice=.55;Tf=.48;Ww=4;Yo++u)Kf)Xb[Wi=Bp(Jm?sv(Jm*t-Tz(Jm-toll*Ty:-1e9;Zb Jr=0;Jr<Ww;Cw,Xv=Z1;Xh<N;++j Qi q=Jr%2?Xb[j]C0[j]Zr q>Z1)Xv=Z1,Z1=q;Vf q>Xv)Xv=q;Ve Xv<-10)Xv=Z1<-10?0:Z1;Za&Px];x=.55*x+.45*(bPrice*Xv+(1-bPrice)*Z1);}}B8 alternatives(Yv){Zb Jr=0;Jr<2;Cw;Xh<N;++j Y6 Yg[Jr%2?i:j]==1+Yg[Jr%2?j:i]Uh q=Jr%2?Xb[j]C0[j];Z1=Xj q,Z1);Ve Z1<-10 Uh&Px];x=(x+Z1)*.5;}}B8 U0{X6.W3,{})Uf++a Ld&Qm=X6[a]Yz Hz<N;++b)if(Bp(Qs)Qm.Zm b)Y9 Yu=Y0 24,Zc(Qm Yk));partial_sort(Qm.Yl,Qm.Yl+Yu,Qm.Qq,Xx x,Zc y){Zd Xb[a][x]-Q9*Ba[x]>Xb[a][y]-Q9*Ba[y];});Qm.U6(Yu);}C4.assign(Zq)N*24,0);J7.W3,0)Uf++a){J7[a]=Wp X6[a]Yk;Bu(X6[a].Yl,X6[a].Qq,C4.Yl+Zq)a*24);}}Yr LinkHistory{Zc Ys Yi[16];Zx char C5 Yi[16][16],options Yi[16];Yp Cd{Vw)Xh<Yu;j Bb n=0;Yj<Yu;k++Ho Ys[i][k]>=0&&Ys[i][k]!=Ys[W8)C5[W8[n++]=k;options[W8=n;}}Zc alternative(Zc i,Zc j,Zx C6 Ya n=options[W8;Zd n?C5[W8[(C6*n)>>8]:j Wr Yu=0,slot=0;Yp save(Yv){U4)Ys[Uw]][slot]=Un(Bd);slot=(slot+1)&15;Yu=Y0 Yu+1,16);Cd;}};Ze LinkHistory Y4;Vk V8 Yi,Uq Yi;Vk trust Yi
,active Yi,na;Vk rare,activeP;Vi conf,Ja;Yc updateCoalitions(Ce Y6 N<4)Zd;Vi ev Yi,tmp Yi;Z9+1<N;++i Ya a=Uw],b=Uw+1];ev[i]=sv(Qs*Yh V6(Qs Y9 freq=0;Xh<Qr;j++)freq+=Y4.Ys[a][j]==b;trust[a]=freq;ev[i]+=conf*(Km+40*Yh)*freq/16.;tmp[i]=ev[i];}na=0;trust[Z3.Hp]=0;Xh<N;j++Ho trust[j]<rare)active[na++]=j;Zc qidx=((Hq)*58)/100;J8(tmp,tmp+qidx,tmp+(Hq))Vj thr=tmp[qidx]Y9 Xy=0;U4 Y6 Bd==N||ev[i]<thr||i-Xy+1>=16||!Zu(16)){V9=Xy;k<=i;++k){V8[X3]=i-k+1;Uq[X3]=k-Xy+1;}Xy=Bd;}}}Vk BADA Yi,Wx=0;Vi BESTV Yi;Yc refreshBad(Yv){Ze pair<Za,Zc>Wl Yi;Zc n=0;Yj+1<Hv Ya a=X3,b=Z3[W5 Vj v=sv(Qs*Yh V6(Qs;Wl[n++]={v-Xj v,Cg)-Tf*Ba[b],a};}Wx=Xj 1,Y0 n,N/10));J8(Wl,Wl+Wx-1,Wl+n);Z9<Wx;++i)BADA[i]=Wl[i].Xv;}Ke propose(Ce,Ug&m,Zx Zt=0){Zv r0=Va;Zj b0=K0(r0 W2,b1=K0 r0;if(N>=5&&b0<(Zt?3650722201u:2018634629u)Ya x=Wp(((Zv)b1*K0 N)W2,y;{V4 xb=Yg[BADA[((b1 H7)*K0 Wx)H7]],msk=-Wp((Wx!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}V4 px=Z3[x];Zh Zj cs=Y0 Zt?Zt:24u,K0 J7[px]);Zv r1=Va Y9 prefDir=Pg(Zt Ct&&(r1 W2<1073741824u Hk=Y4.Ys[px][Zu(Qr)Lf y=Vy;}Vf!cs||K0(r1 W2<687194767u)y=Wp(((Zv)K0 r1*K0 N)W2;Y1{Zj k1=1u+K0(((Zv)K0 r1*cs)W2 Y9 entry=C4[Zq)px*24+Zu(Wp k1)];y=Yg[entry&0xFFFF];prefDir=entry H7;Ve Kt Zv r2=Va Y9 glim=(Zt||K0(r2 W2<2576980378u)?Y0 6,N):N;Zc Js=1+Wp(((Zv)K0 r2*K0 glim)W2;Zh Yt lt=x<y;Yt sd=(r2&1ULL)!=Pg(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zr Zt&&((r2>>42)&7ULL)<3ULL Ya clen=sd?V8[Z3[y]]:Uq[px];Js=clen Wr a1=sd?x+1:Ts,x-Js+1),b1p=sd?y:x+1,c1=sd?Y0 Hq,y+Js-1):y-1;Zc b2=sd?Y0 x,y+Js):Xj y+1,x-Js+1);Xw=0;Ud=lt?a1:y;Jk=lt?b1p:b2;Ub=lt?c1:x;Ws;Yq}if(N>=3&&b1<1073741824u Ya p1=Zu(N),d=1+pickDist(Vb),p2=p1+d;if(p2>=N)Yb Xw=1;Ud=p1;Ub=p2;Jk=-1;deltaSwap(W6;Yq}Zj rl=K0(Va W2 Y9 Wu=1+(rl>=2362232013u)+(rl>=3435973837u)Zr rl>=3951369912u)Wu=4+Zu(5)Y9 d=pickDist(Vb),i=Zu(N);Zh Yt fw=(Va&1ULL)!=0;Xw=0;Ud=fw?i:i-d;Jk=fw?i+Wu:i;Ub=fw?i+Wu+d-1:i+Wu-Pi(Ud<0||Jk<=Ud||Ub<Jk||Ub>=N)Yb Ws;Yq}Wo four(Ce,Ug&m,Zc Yy,Zc C7){Zv r=Va Y9 x=Zu(N),y Zr(r&7)<2&&Wx)x=Yg[BADA[Zu(Wx)]]Y9 u=Z3[x]Zr(r&24)&&J7[u])y=Yg[C4[24*u+Zu(1+Zu(Y0 12,J7[u])))]Vo];Vf(r&32)Ct Ya Q3[Zu(Qr)Lf y=Vy Lx y=Zu(N)Zr Kt Zc a=Y0 x+1,y),c=Xj x+1,y)Y9 p=1+Zu(Yy),q=1+Zu(Yy)Zr(r&192)Lb)p=V8[Z3[y]],q=Uq[u]Zr((r>>12)&15)<(Zx)C7)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q Lx b=a+p,d=c+q;if(a<0||b>=c||d>N)C1;m.j=c;Z4 cross=L4 Ya x=Un(i-1),y=Un(j-1),v=Un(i),w=Un(j)Py(y,w),t=sr(x,w)Pz;};cross(a,c);cross(b,d);Kp=(Yn[d]Bc[b])*(Yw[c]Ca[a])-(Yw[d]Ca[b])*(Yn[c]Bc[a]);Yq}Wo fourPrec(Zh J5;Wq)B9:K4[X3]Ho Vy>=b&&Vy<d)Yb V9=c;k<d;k++)B9:V7[X3]Ho Vy>=b&&Vy<c)Yb Yq}Wo fourFeas(Zh J5;Wq)if(k+d-b>hi[X3])Yb V9=c;k<d;k++Ho k+a-c<lo[X3])Lt step=d-c-(b-a)Zr step)V9=b;k<c;k++Ho k+step<lo[X3]||k+step>hi[X3])Yb Zd fourPrec(W6;B8 fourApply(J5;Zc temp Yi;Z4 p=Jz;Bu(p+a,p+b,temp);Bu(p+c,p+d,H0)Q2+a+(d-c),p+b,(c-b)*Y8);Bu(temp,H0,p+d-(b-a));Bu(H0,H0+(d-c),p+a);s.Qb(a,d-1);}Wo Jb(Zh Yf){Zd Xw==2?fourFeas(W6:Xw==0?feasibleBlock(W6:Te(W6;}Z6 Yp applyMove(Yf Y6 Xw==2)fourApply(W6;Vf Xw==0)applyBlock(W6;Y1 applySwap(W6;s.W9;}Ls deltaF(Zh Yf,Zc phase,Za Zz=V2 Y6 phase==0)Zd-Lc)Kp*Xm;X9 v=dlogqFast(s.G,Yh,Lc)Jh*0.001)-Zz*Lc)Kp*Xm-Lc)Jj*2e-6;Zd(Le+Kp>B&&Kp>0)?-Z8:v;}Vi C8(Ce,Zc phase Qi sum=Pf cnt Q4 it=0;it<4000&&cnt<600;it++){H2,phase)Zr d<0&&isfinite(d)){sum+=-d;cnt++;}Pc cnt?(sum/cnt)/0.9:1e-6;}Ze Zp Kn;Vi U8=-Z8;Yc Yx(Yv Y6 Le>B)Zd;Za f=s.F(Lr f>U8){U8=f;Kn=s;}B8 budgetPhase(Zk,X8,Hm){Zp Bv=s;Za T0=C8(s,Vb,0),T=T0,U9=V2/T,Xy=Zo Zi long it=0;Le>B;it++Y6(
it&255)Lb Qi t=Zo L6/Xj 1e-9,Z0-Xy);T=T0*pow(1e-4,Ul);U9=V2/T;}H2,0)Zr d<0&&Qj>=fastAccept(d*U9)T2!Jb(W6)Zf Vp Zr Le<Bv.Xa)Bv=s;}s=Lw(Bv);}Yr Zn{Ze Ua X7=1000000;Yt Wa=Zs Zc Vc=0,Y7 Yi={},D Yi,Wb Yi;alignas(32)X5 LOK[528],HIK[528],Xb[528];Yp adjust(Yv){Yj<Hv Ya&w=Wb[X3];w=Um w+(D[k]?2:-1),4,20);}W1 s);Yj<Hv)Y7[W5=Y7[k]+D[k];Vc=Y7[N];}Vk Xc(Zc v,Pd){Zd Xj{0,Vu-k,k-Vn});}Yp refresh(Yv,Pd Hk=X3;LOK[k]=Vu-k;HIK[k]=k-Vn;Xb[k]=Wb[v];D[k]=Xb[k]*Xc(v,k);}Yp W1 Yv){Yj<Hv)Ly,k)Wr Vt(Zh Ug&m)Kg Vc?Y7[Tv]-Y7[Ud]:0;}Hr Reject>Yt run(Zc Jc,Zc to,Zc sh,Zc&Xp,Reject&Wc)Zh{Zb j0=Jc;j0<=to;j0+=16 Ya mx=0,sum=Pg(j0+15<=to){Zb j=j0;j<j0+16;Co];}}Y1{Zb j=j0;j<=to;Co];}Ve mx>8)Yb Xp+=sum;if(Wc(Xp))Yb}Yq}Hr Reject>Zc Vl(Zh Yf,Zc Tg,Reject Wc)Zh{if(Wa)Zd 0;V4 a=Ud,b=Jk,c=Ub;if(Xw==2 Ya j=m.j,d=c+1,z=-Tg Zr!run(a,b-1,d-b,z,Wc)||!run(j,c,a-j,z,Wc)||!run(b,j-1,d-j-b+a,z,Wc))Zd X7;Zd z;Ve Xw Ya Uc[c],u=Xc(x,c),v=Xc(y,a)Zr Xj Jm>8)Zd X7;Zd Xb[a]*u+Xb[c]*v-D[a]-D[c]Wr Xp=-Tg;if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)Zd X7 Zr!run(a,b-1,c-b+1,Xp,Wc)||!run(b,c,a-b,Xp,Wc))Zd X7;Zd Xp;}Yp Th(Zh Yf,Zc Xp Y6 Wa)Zd;V4 was=Vc;Vc+=Xp;V4 a=Ud,c=Ub;if(Xw==1){Ly,a);Ly,c)Lx V9=a;k<=c;++k)Ly,k)Zr Vc){V9=was?a:0;k<=(was?c:Hq);++k)Y7[W5=Y7[k]+D[k]Zr was&&Xp)V9=c+2;k<=N;k++)Y7[k]+=Xp;}}};Vi rent;Ze X9 blend=0.253,alive=1.29,valuePrice=1.16;Ze X9 drop=2.4;Yc rerank(Yv,Zc u Ya i=Ks,Yu=Tu r=1./(Uv)Vj Wl[24],Vh=0.002+100.0*Yh;Zc*Qm=C4.data()+24*u;B9:X6[u]Ya j=Vy,p=Un(j-1)Vj join=sv(Jm*Yh V6(Jm,lost=sv(p,v)*Yh V6(p,v)Y9 dv=W4(v,i+(i<j)),du=W4(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yn[j]Bc[Bd],pm=Yw[j]Ca[Bd];dCv=Kr*pm-Vv*om;dCu=om*L8[u]-pm*O[u]Lx{ll om1=Yn[Bd]Bc[j+1],pm1=Yw[Bd]Ca[j+1],om2=Yn[i]Bc[j],pm2=Yw[i]Ca[j];dCv=om1*Vv-pm1*Kr;dCu=O[u]*pm2-L8[u]*om2;}Za penV=Vh*Y0 0.5,0.06*dv)+Um 0.65*Za(dCv)Ps)Vj penU=Vh*Y0 0.5,0.06*du)+Um 0.65*Za(dCu)Ps)Y9 entry=((penV<=penU?2:1)<<16)|v;Za forgone=p<0?0:lost-res[p]Vj Xo=join-rent*Ty-Tf*forgone-(1-Tf)*Ba[v]*Q9-Y0 penV,penU)-Vh*(0.25*abs(i-j)/N)Zr p>=0)Xo-=Ja*Vh*(trust[p]/16.0)Zr v==X6[u].Xz())Xo+=.35*Vh;Za z=join*r,reg=z-(Ba[v]+res[u])*r,di=abs(Bd-j),fee=r*Ty Vj pu=dCu*(r*Xm),pv=dCv*(r*Xm)Vj Lm=Um Y0 pu+.1*du,pv+.1*dv),-1.,3.)Vj Qw=.29*Y0 8.,.2*Y0 du,dv))-.74*Y0 1.,.2*du)-.54*Y0 1.,.2*dv)Vj Ln=1.9*z+3.02*reg-1.16*Xj 0.,reg)-1.18*forgone*r-1.37*Y0 1.,fee);Ln+=Qw-.4*Y0 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X6[u].Xz());Ln-=alive*(p>=0?trust[p]/16.:0.);Ln-=valuePrice*(.39*Um pu,-1.,3.)+.25*Um pv,-1.,3.)-.24*Um Y0 pu,pv),-1.,2.)+.71*Lm+.51*Um Lm,0.,2.));Xo=(1.-blend)*Xo*(r*4.9)+blend*Ln-drop*(Bd==j)Y9 k=Yu++;Y5 k&&Wl[k-1]<Xo){Wl[k]=Wl[k-1];Qm[k]=Qm[k-1];--k;}Wl[k]=Xo;Qm[k]=entry;}}Vi initialExtraPrice(Yv Qi sum=Bn;Kf)sum+=abs(Za(Kr)*Yw[N]-Za(Vv)*Yn[N])*Xm;Zd Um 0.003*N/(sum+0.1),0.45,4.0);}Vk tableQ Yi[32],slotsQ[25][32];Ze Zj Zl Cb;Yc fillQ(Zc u,Zx sh Ya cs=Y0 sh,(Zx)J7[u]);Z9<32;++i Ya h=slotsQ[cs][i];L2[i]=cs?C4[u*24+h]:u;}B8 initQ(Zx sh){Z9<=N;i++)Zl[i][N]=Zl[N][i]=0;V9=1;k<=24;++k Qi prob=0,g=Pf j Q4 i=1;i<=k;++i)g+=V2/i;Z9<k;++i){prob+=g/k;g-=V2/(Bd);Y5 j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Yo++u){fillQ(u,sh)Jl)Zl[Wi=(sr(Jm&Vg+((sr(Jm Vr<<19);}}Vk oldP=2,GAP=6,coalP=3;Wo quick(Ce,Ug&m){Zv r=Va Y9 u=Ji Zv(Zj(r))*N)W2 Zr Zc(r>>Kl(r H7 Vo)*na)H7];Vf(r&3)Lb&&Wx)u=BADA[((r H7 Vo)*Wx)H7]Y9 id=0,x=Ks,e=L2[(r>>35)&31]Y9 v=e Vo;if(Ji r>>47)&7)<oldP Ct){id=((r>>56)*Qr)>>8;Q3[id]Zr v<0||Un(x+1)==v){id=Y4.alternative(u,id,(r>>4)&255);Q3[id Lf}e=v Wr y=Vy Zr Kt Yt X1=x<y;Yt
X2=((e H7)&&((r>>40)&3))?Yt(e Vr:Yt(r>>42&1)Y9 Js=1+Ji(r>>50 Vo)*GAP)>>14)Zr Ji r>>43)&7)<coalP)Js=X2?V8[v]:Uq[u];{if(X2?(x+Zc(X1)<Vu-8||x+Zc(X1)>Vn+8):(y-Zc(X1)<Kh-8||y-Zc(X1)>Qp+8))Yb Ve!(e H7)&&oldP>Zc(r>>47&7)Ct Ya ref=id;Js=Pi(X2){Y5 y+Js<N&&Y4.Ys[Z3[y+Js-1]][ref]==Z3[y+Js])++Js Lx{Y5 x>=Js&&Y4.Ys[Z3[x-Js]][ref]==Z3[x+1-Js])++Js;}}Zc z=X2?y+Js:x+1-Js;Zc a=Ud=X1?Y0 x+1,Ts,z)):y;Zc b=Jk=X1?(X2?y:x+1):Y0 x,Xj y+1,z))Y9 c=X1?Xj y,Y0 N,z)):x+1;Ub=c-1;Zc i=a?Z3[a-1]:N,j=Z3[b-1],k=Z3[c-1],A=Z3[a],D=Z3[b],C=c==N?N:Z3[c];Zj g=Zl[i][D]+Zl[j][C]+Zl[k][A],h=Zl[i][A]+Zl[j][D]+Zl[k][C];Jh=Zc(g&Xl-Zc(h&Xl;Jj=Zc(g Jp-Zc(h Jp;Kp=(Yn[c]Bc[b])*(Uy)-(Yw[c]Ca[b])*(Uu);Yq}Vk crossed Yi[6],xc Yi,scan;Vi term,Jt;Ze X5 Lo Cb;Z6 Zc Bw(Yv,Zc a,Zc c Q0=Z3[a-1],v=Z3[c-1],Uc[c];Zd Lo[u][y]+Lo[v][x]-Lo[u][x]-Lo[v][y];B8 pairCuts(Yv,Zc u Ya a=Ks+1,n=0,k[6]Zr a<N)Zb z=0;z<J7[u];z Bb b=Yg[C4[24*u+z]Vo]Y9 d=abs(b-a)Zr!b||d<2 Xu v=Z3[b-1],Uc[b]Y9 A=W4(x,b)+W4(y,a)Y9 B=W4(u,b-1)+W4(v,a-1)Y9 g=Bw(s,Qs-Zc(term*28000*Lc(d)/N+.16*Y0 9,Y0 A,B)))Lr n>=6&&g<=k[5]Xu t=Y0 n,5);Y5 t&&k[Pn<g)k[t]=k[Pn,Hw[t]=Hw[Pn,--t;k[t]=g;Hw[t]=y;n=Y0 6,n+1);}xc[u]=n;}Wo braid(Lg,Zc Yy,Zc C7 Q0=U1(N),x=Ks+1 Zr!xc[u]||x>=N)Lt y=Yg[Hw[U1(1+U1(xc[u]))]]Zr x>y)Qn(x,y)Zr!x||x+1>=y)Lt a=0,b=0,c=0,d=Tu Z1=-1e99;Xh<scan;j++){Zv w=Ki Y9 i=1+Ji(w W2*Yy)W2 Y9 k=(w&15)<(Zx)C7?i:1+Ji(w>>8 Vo)*Yy)H7)Y9 A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zr!A||A<0||B>=C||D>=N Xu f=w&16?Bw(s,A,C):Bw(s,B,D);ll Xa=(Yn[D]Bc[B])*(Yw[C]Ca[A])-(Yw[D]Ca[B])*(Yn[C]Bc[A])Vj q=f-Xa*Jt;if(q>Z1)Z1=q,a=A,b=B,c=C,d=D,Kp=Xa;Ve!a)C1;m.j=c;Z4 Cq=L4 Ya x=Po,y=Z3[j-1],v=Uw],w=Z3[j]Py(y,w),t=sr(x,w)Pz;};Cq(a,c);Cq(b,d);Yq}Vi coins[4096];Vk multiK,nShift;Wo fan(Lg,Za U9,Za Zz,Za slack,Za&Wm){Zv a=Ki,b=Ki Y9 u=Ji Zv(Zj(a))*N)W2 Zr Zc(a>>Kl(a H7 Vo)*na)H7];Vf!(a&3)&&Wx)u=BADA[((a H7 Vo)*Wx)H7]Y9 i=Ks+1,e=L2[a>>35&31],v=e Vo;if(Zc(a>>46&7)<oldP Ct){Q3[(a>>56)*Qr>>8 Lf e=v Wr j=Vy Zr i==j||i-1==j)Yb Yt X2=e H7&&(a>>40&3)?Yt(e Vr:Yt(a>>42&1)Zr X2?W4(v,i-(i>j))>8:W4(u,j-(i<=j))>8)Lt x=i==N?N:Uw],y=!j?N:Z3[j-1];ll q=Yn[j]Bc[i],p=Yw[j]Ca[i]Vj P=Xm*Zz*p,Q=Xm*Zz*q;Zc Js=Zc(a>>43&7)<coalP?(X2?V8[v]:Uq[u]):1+Ji(a>>50)*nShift)>>14)Y9 mn=i<j?(X2?j+1:0):j+1,mx=i<j?(X2?N:i-1):i-Pi(mn>mx)Lt k=X2?Y0 mx,j+Js):Xj mn,i-Js);Zj l=Zl[Wi,h=Zl[u][x]+Zl[y][v];X9 Vh=Yh*Km;Za th=1/U9,Z1=Pf kept=-1;Zb t=0;t<multiK;t Bb w=k+(X2?t:-t)Zr w>mx||w<mn)w=X2?mn+t-1:mx-t+Pi(w<mn||w>mx)Xg Zc o=w?Z3[w-1]:N,d=w<N?Z3[w]:N;Zj ge=l+Zl[y][d]+Zl[o][x],Tg=h+Zl[o][d]Y9 dg=Zc(ge&Xl-Zc(Tg&Xl,dr=Zc(ge Jp-Zc(Tg Jp Vj Ju=coins[b&4095]*th;Za z=slack+dg*Vh-dr*2e-6-(Yn[w]Bc L3*P+(Yw[w]Ca L3*Q+Ju;if(z>Z1){Z1=z;Wm=Ju;kept=w;Jh=dg;Jj=dr;Xg}b>>=12;Ve kept<0)Yb k=kept;Ud=Y0{i,j,k});Ub=Xj{i,j,k})-1;Jk=i+j+k-Ud-Ub-1;Kp=(Yn[k]Bc L3*p-(Yw[k]Ca L3*q;Yq}Vk maxBlock,extendC;Ke lift(Yf,Zn&w,Za Ju,Ut,RNG&r Xi=Tv;Yt Xf=b-a<c-b;if(Y0 b-a,c-b)>4||c-a<3)Yb Zv keep[8]={};Z4&Qm=Xf?Ta:L9;Z4 Cq=Xx v Ld*p=&Qm[Lk*v]Yz z=0;z<Lk;z++)keep[z]|=p[z];}Y9 l=Xf?b:a,h=Xf?c:b;V9=Xf?a:b;k<(Xf?b:c);k++)Cq(X3)Y9 p Yi,t Yi,n=0,f=0;Yt spread=extendC&&U1(16)<extendC;Zc Qo=-1;Zb d=0;d<h-l;d Bb k=Xf?l+d:h-d-1,x=X3;Yt force=keep[x>>6]>>(x&63)&1 Zr!force&&spread&&k==Qo){force=Hl Cq(x);Ve force Y6 n>=maxBlock)Yb t[n++]=x;if(spread&&((Xf?V8[x]:Uq[x])>1))Qo=k+(Xf?1:-1)Lx p[a+f++]=x;Ve!n||!f)Yb if(Xf){Bu(Lz+a,Lz+b,p+a+f);Bu(t,t+n,p+c-n)Lx{Ti(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Bu(Lz+b,Lz+c,p+a+n)Wr dg=0,de=0,Vl=-w.Vt(
m),u=Un(a-1),v=u;ll po=Yn[a],dc Q4 i=a;i<=c;i Bb x=i==c?Un(c):p[i],y=Un(i);Zj j=sr(u,x),k=sr(v,y);dg+=Zc(j&Vg-Zc(k&Vg;de+=Zc(j Vr-Zc(k Vr;u=x;v=y;if(i==c)Xg Zc d=W4(x,i)Zr d>8)Yb Vl+=d*w.Wb[x];dc+=(po-Yn[Yg[x]])*L8[x];po+=O[x];Ve Le+dc>B||dg*Km*Yh-de*2e-6-Zz*dc*Xm+Ju<=Zy*Vl)Yb Bu(p+a,p+c,Lz+a);s.Qb(a,c-1);Le+=dc;s.Gi+=dg;s.Ei+=de;s.syncGE();w.Th(s,m,Vl);Yq}Vi Bx[65536],therm,baseNoise;Vk lenG,keepG;Ke heatBath(Lg,Za U9,Ut,Za&Wm Ya a=(Wx&&U1(4)Lb)?(Yg[Bh]+1)%N:U1(N)Y9 Wu=Y0 N-a,U1(16)<keepG?V8[Z3[a]]:1+U1(lenG))Y9 b=a+Wu,Uc[b-1],lo0=0,hi0=N-Wu;Zb i=a;i<b;i++Q0=Uw];lo0=Xj lo0,Kh-i+a);hi0=Y0 hi0,Qp-i+a)Yz v:V7[u]Ho Vy<a)lo0=Xj lo0,Vy+1)Yz U3)if(Vy>=b)hi0=Y0 hi0,Vy-Wu);Ve lo0>hi0)Lt l=Un(a-1),h=Un(b);Z4 Xo=L4){Zj z=sr(i,j);Zd Zc(z&Vg*Yh*Km-Zc(z Vr*2.e-6;}Vj Q9=Zz*Xm*(Uy),beta0=Zz*Xm*(Uu)Vj c0=Xo(l,x)+Xo(y,h)-Xo(l,h)-Q9*Yn[a]+beta0*Yw[a];Zx Vq=Ki Vo;Za T=therm/U9,ss=Pf Wv=Cf Z1=c0+T*baseNoise*Bx[Ki Vo]-Y0 2.e-3,Zy*8)Yz k=lo0;k<=hi0+Wu;k++Y6(k>=a&&k<=b)||(k<a?k:k-Wu)<lo0||(k<a?k:k-Wu)>hi0 Xu i=Un(k-1),j=Un(k)Vj z=Xo(i,x)+Xo(y,j)-Xo(i,j)-Q9*Yn[k]+beta0*Yw[k]Vj nx=Bx[(Vq+k)Vo]*T;if(z+nx>Z1)Z1=z+nx,Wv=k,ss=nx;Ve Wv<0)Yb Ud=Y0 a,Wv);Ub=Xj b,Wv)-1;Jk=Wv<a?a:b;Ws;Wm=Xj 0.,ss);Yq}Vk invK,invQ Yi[12],nr Yi;Yc Ux{Vx v Bb n=Tu Ql[12];Yd{if(Xb[Wi<-1e6 Uh x=Xb[Wi-Q9*res[u]Y9 t=Y0 11,n)Zr n==12&&x<=Ql[11])Zf Y5 t&&x>Ql[Pn)Ql[t]=Ql[Pn,T3[t]=T3[Pn,t--;Ql[t]=x;T3[t]=u;n=Y0 12,n+1);}nr[v]=n;}}Vk layers;Vi Tj,Lp,recovery;Vi weightR,limitR,pruneR,By;Ze array<ll,3>oldKey[24];Vk Qc;Vk tick,Bz;Vi caution;Vk dead Cb;Vk nextK,stepK;Z6 Yp turn(K2,Zh Ug&m,Zc Xp Y6 w.Wa){Vp;Zd Wr*Pw(t,p,Y8*x)Q2,Bi;Qt(p+y,Cn+y,p,Y8*x);Qt(p,t,Y8*y)Wr was=w.Vc;w.Vc+=Xp;Zc Xy=was?Pj[Ud]:0;ll o=Yn[Ud],r=Yw[Ud]Yz k=Ud;k<=Ub;k++Hk=X3;Z4&z=data0[v];Vy=k;Yn[W5=o+=z.o;Yw[W5=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Xb[k]=w.Wb[v];w.D[k]=b*Ts,Xj l,h));Pj[W5=Xy+=w.D[k];Ve w.Vc Y6!was)fill(Pj+1,Pj+Ud+1,0)Zr!was)fill(Pj+Ub+2,Pj+N+1,Xy);Vf Xp)V9=Ub+2;k<=N;k++)Pj[k]+=Xp;}s.W9;}Ke Tk;Ke Lq(K2,Zh Ug&m,Za room,Ut,Zc Ww Y6 Ww==Qc)Tk=Zs Zc Tg=w.Vt(m);oldKey[Ww]={Le,s.Gi,s.Ei};Z4 no=[]Wp{Yb}Y9 v=Pp,m,Tg,no)Zr v==w.X7)Yb turn(s,w,m,v);room-=v*Zy;Zc cuts[3]={Ud,Ud+Tv-Jk,Tv}Y9 g=Cf low=1e5;V9:cuts)if(k&&k<N Ya x=Z3[k-1],y=X3 Lh Vj z=Ci-.002*((e Jp*Km)-res[x]-Ba[y]Zr z<low)g=k,low=z;Ve g>0 Q0=Z3[g-1],v=Z3[g]Y9 limit=Y0 J7[u],stepK)Y9 n=Y0 invK,nr[v])Vj Z1=Ww?-Lp:0.,remain=Tu B1=Ww?-Lp-limitR*By:0.;Za ceiling=Ww?pruneR*By:0.;Ug more,C9;Zc arg1=N,arg2=N;Zh Yt branch=Ww&&!Tk;Za Xv=Z1,Ha=0.;Zc Jv=limit+n;Zc trials=Jv?nextK:Pf z0=0,Wu=1;Zc a0=Z3[g-1],b0=Z3[g];Zj Tg=Zl[a0][b0]Yz t=0;t<trials;t+=2 Ya z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;Zc i=g,j=g;if(z<limit)j=Yg[C4[u*24+z]Vo];Y1 i=Yg[T3[z-limit]]+1;Zc Js=Wu Zr++z0==Jv)z0=0,++Wu;if(i==j||i==j+1 Xu a=Y0 i,j),b=Xj i,j)Y9 xi=i==g?a0:Po,yi=i==g?b0:i==N?N:Uw],xj=j==g?a0:j?Z3[j-1]:N,yj=j==g?b0:Z3[j];Zj one=Zl[xi][yj],two=Tg+(i==g?Zl[xj][yj]:Zl[xi][yi]);ll po=Yn[i],pp=Yw[i],O2=Yn[j]-po,P2=Yw[j]-pp;Zc k0=i>j?Xj a+1,b-Js):Ts,a-Js),k1=i>j?Y0 b-1,a+Js):Y0 N,b+Js)Pt k=X2?k1:k0;if(k==a||k==b)Zf Ug h;Zc L=h.a=Y0 a,k),D=Xj b,k),C=h.b=a+b+k-L-D;h.c=D-Pi(L==Ud&&D-1==Ub&&C==cuts[1]T2!w.Wa&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8)Xu xk=k?Z3[k-1]:N,yk=k<N?X3:N;Zj A=one+Zl[xj][yk]+Zl[xk][yi],Z=two+Zl[xk][yk];h.dGi=Zc(A&Xl-Zc(Z&Xl;h.dEi=Zc(A Jp-Zc(Z Jp;h.dC=(Yn[k]-po)*P2-(Yw[k]-pp)*O2;Za rem=room+h.dGi*Km*Yh-Kw*h.dEi-h.dC*Zz*Xm;Zc d=w.Vt(h)Zr rem+Zy*d<=B1 Xu p=Pp,h,d,Xx z){Zd rem<=Zy*z+B1;}Lr p
==w.X7||rem<=Zy*p+B1 Uh Qx=room+deltaF(s,h,1,Zz)Vj Hb=Qx-Zy*p;if(Hb<=B1)Zf array<ll,3>Wl{Le+h.dC,s.Gi+h.dGi,s.Ei+h.dEi}Y9 ix=Ww;Y5 ix<=Qc&&oldKey[ix]!=Wl)ix++Zr ix<=Qc T2 Hb>0 Y6!Y2,h))Zf turn(s,w,h,p);Yq}{Z4 weak=Xx x,Zc y Y6 x==N||y==N)Zd 0.;Za q=res[x]+Ba[y]Lh;Zd q-Ci+.002*((e Jp*Km);}Vj opt=Xj{weak(xi,yj),weak(xj,yk),weak(xk,yi)});Hb+=Y0 ceiling,weightR*opt)Zr Hb<=H8 Xu x=Z3[L],y=Z3[D-1]Zr tick-dead[x][y]<Bz)Hb-=caution*By;if(Hb<=H8||!Y2,h)T2 Hb>Z1 Y6 branch)C9=more,Xv=Z1,Ha=remain;Z1=Hb;more=h;remain=Qx;arg1=x;arg2=y;}Vf h.a!=more.a||h.b!=more.b||h.c!=more.c){C9=h;Xv=Hb;Ha=Qx;}B1=Xj B1,H8-ceiling);}}Ve more.b Y6 Lq(s,w,more,remain,L1,Ww-1))Yq dead[arg1][arg2]=tick;if(C9.b&&!Tk){Tk=Hl if(Lq(s,w,C9,Ha,L1,Ww-1))Yq}}}Ug inv;inv.a=Ud;inv.c=Ub;inv.b=cuts[1];inv.dC=-Kp;inv.dGi=-Jh;inv.dEi=-Jj;turn(s,w,inv,-v);Yb}Yr Survival{Zc La=0,n Yi,X0 Yi;Yp Th(Yv){++La Qk Q0=X3,v=Un(k+1)Zr n[u]&&X0[u]==v)n[u]++;Y1 n[u]=1,X0[u]=v;}}Za strength Y3 Kg n[a]&&X0[a]==b?Y0 1.,Za(n[a])/Xj La,1)):0.;}}Wd;Yr Trellis{using U64=Zv;Ze Ua M=3841,H=8192,K=12288,J=4096;Yr Arc{J9 v,Qo;Ph Front{Zc tail,Ys;Za score;Ph Set{U64 Wl;Zc head;ll We;U64 sig;Ph Map{Set Wy[M+1]Y9 Yu=Pf Qm[H]={};X5 Wz[4][J],Ys[4][M+1];Yp W1){Yu=0;memset(Qm,0,sizeof(Qm));memset(Wz,0,sizeof Wz)Wr slot(U64 x){Zx g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Y5 Qm[g]&&Wy[Qm[g]].Wl!=x)g=(g+1)&(H-1);Zd g Wr Cq(U64 x,U64 sig=0 Ya&i=Qm[slot(x)]Zr!i){i=++Yu;Wy[i]={x,-1,0,sig}Yz Hz<4;b++Ld&w=Wz[b][(sig>>(b*12))&(J-1)];Ys[b][i]=w;w=i;}Pc i;}}tables[2];Front line[2][K];Arc choice Yi[K];X5 p[M]Yi;U64 Wl[512],U7[M],tag Yi,Hc[M]Y9 n=Pf W0=3840;Za Xy=0.283,Ys=Xy;Trellis(){RNG r(93979)Yz z=0;z<512;z++){Wl[z]=(Ki&~511ull)|z;if(z<505)tag[z]=Ki&~(U64(J-1)<<((z&3)*12));}}Yp save(Yv,Za Ul Y6 Ul<Ys||n>=W0||n>=M-1)Zd;copy_n(Jz,N,p[n++]);Ys+=(.985-Xy)/W0;}Yp solve(Zk,Za Tl,Zc Wf=0,Za Zz=1.){copy_n(Jz,N,p[n])Y9 r=n+1-Wf;Wg(U7,r,0);Wg(Hc,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->W1);x->Wy[x->Cq(0)].head=0;u[0]={N,-1,0}Vj V3=Yh*Km;Za Z1=Wj;Zc end=-1,idx=Cf Wm=0;Z4 w=[&]Y3{Zj h=Zl[a][b];Zd(h&Xl*V3-(h Jp*Kw;}Y9 by[M]Qk Pu y->W1)Yz j=0;j<r;j++Hk=p[j+Wf][k];U7[j]^=Wl[v];Hc[j]^=tag[v];by[j]=y->Cq(U7[j],Hc[j])Wr q=Pf ref=X3,Ja=k?Z3[k-1]:N;Wm+=w(Ja,ref)Bc[k]*L8[ref]*Xm*Zz;Zb h=1;h<=x->Yu;h++){Set&Jc=x->Wy[h]Zr Jc.head<0)Zf Zb Hz<4;b++)Zb t=y->Wz[b][(Jc.sig>>(12*b))&(J-1)];t;t=y->Ys[b][t]){U64 Xp=Jc.Wl^y->Wy[t].Wl;Zc z=Xp&511 Zr(z&3)!=b||z>=N||Xp!=Wl[z]||lo[z]>k||hi[z]<k Uh Qx=-1e30;Zc arg Q4 i=Jc.head;i>=0;i=u[i].Ys Qi f=u[i].score+w(u[i].tail,z)Zr f>Qx)Qx=f,arg=i;}Qx-=Jc.We*L8[z]*Xm*Zz;Set&to=y->Wy[t];to.We=Jc.We+O[z]Zr q>=K)Zf choice[k][q]={(J9)z,(J9)arg};v[q]={z,to.head,Qx};to.head=q;if(t==by[r-1]Ya X0=k+1<N?Z3[W5:N;Za f=Qx-Wm+w(z,X0)-w(ref,X0)Zr f>Z1)Z1=f,end=k,idx=q;}++q;}Ve!q)Xg Qn(Jm;Qn(x,y);Ve end<0)Zd;Z4 Cr=Z3;V9=end;k>=0;k--Ld a=choice[k][idx];idx=a.Qo;Cr[k]=a.v;Ve X4(Cr)&&scoreF(Cr)>s.F()+Wj Y6 fullCost(Cr)<=B)s.W1 Cr),Ym Vf Zz<2.5&&Zo<Tl)solve(s,Tl,Wf,Zz==1.?1.5:2.5);}}};Ze Trellis net;Yr Flow{Zv known Yi[8]={};X5 Qo Yi={},Lm Yi={}Y9 periods=Tu turn=1.,nov=1.,response=1.,switched=-1.;Yp observe(Yv,Za Xq Ya dif=0,Cq=0,dist=0 Qk Q0=X3,v=k==Hq?N:Z3[W5;Zv&Qm=known[u][v/64],h=Qg(v&63);dif+=v!=Qo[u];Cq+=!(Qm&h);Qm|=h;dist+=Y0 12,abs(Lm[u]-k));Lm[u]=k;Qo[u]=v;Ve++periods==1)Zd;Za z=dif+.03*N;turn+=.2*Lc(dif)/N-turn);nov+=.2*(Cq/z-nov)Vj movement=Um dist/(9.*z)-(1.23-.46*Xq),-.55,.55);response=exp(0.5625*movement)Vj detect
=nov;if(switched<0&&Xq<Tj&&Xq>=.18&&detect<0.07){switched=Xq;Tj=Xq;}}}K5;Yr Pivot{Zc mode=1,extent=12,outer=5;Zc every=2048,C7=5;Za heat=.35,Xy=.28;Yr Option{ll Xa;Za Wl;Zc cut,Hb,risk,Xp;Ph List{Option a[16]Y9 n,edge;Yp put(Option q Ya j=n++;Y5 j&&a[j-1].Wl<q.Wl)a[j]=a[j-1],--j;a[j]=q;}Ph Pick{Ug m;Zc mid=0,Xp=Tu Xo=0,Wl=0;};Vi jitter(Za amp,Zx C6,Zc u,W7 amp*Bx[((C6^Zx(u*509+v))*0x9e3779b9u)H7];}Yt choose(Yv,Zh Zn&w,Zc h,Ut,Za Ju,Za scatter,Zx C6,Pick&Cr){List X1[41],Xf[41]Y9 sizes[2]={};X9 V3=Yh*Km;Zh Yt clean=Bm+s.G>=1.;V4 f=Z3[h-1],t=Z3[h];Zx Bt=Zl[f][t]Pt n=X2?N-h:h;Z4 groups=X2?Xf:X1;Zb Jd=0;Jd<=Y0 n-1,extent);Jd Bb i=X2?h+Jd:h-Jd;Zc u=X2?Uw]:Po Zr W4(u,h-1+X2)>8||(!Jd&&mode==2))Zf Z4&q=groups[sizes[X2]];q.n=0;q.edge=u Zr!Jd)q.put({0,0,h,0,0,0});Y1 Zb Wu=1;Wu<=Y0 n-Jd,outer);Wu Bb c=X2?i+Wu:i-Wu;Ug m;Ud=X2?h:c;Jk=i;Ub=(X2?c:h)-1 Zr!Y2,m))Xg Zc Xp=Pp,m,w.Vt(m),[]Wp{Yb}Lr Xp==w.X7 Xu p=c?Z3[c-1]:N,d=c<N?Z3[c]:N;Zx Tg=Zl[p][d]+Zl[Po][Uw]];Zx Ln=X2?Zl[p][t]+Zl[Po][d]:Zl[p][Uw]]+Zl[f][d]Y9 g=Zc(Ln&Xl-Zc(Tg&Xl,r=Zc(Ln Jp-Zc(Tg Jp;ll money=(Yn[Tv]Bc L3*(Yw[i]Ca[Ud])-(Yw[Tv]Ca L3*(Yn[i]Bc[Ud]);q.put({money,g*V3-r*Kw-money*Zz*Xm-Xp*Zy,c,g,r,Xp});Ve q.n)++sizes[X2];}}Zb Ui<sizes[0];a++)Zb Hz<sizes[1];b++Ld&x=X1[a];Z4&y=Xf[b]Y9 u=x.edge,v=y.edge Zr(u==f&&v==t)||(mode==3&&u!=f&&v!=t))Zf Zx e=Zl[Wi Y9 g=Zc(e&Xl-Zc(Bt&Xl,r=Zc(e Jp-Zc(Bt Jp Vj Pa=g*V3-r*Kw+Ju;Za noise=jitter(scatter,C6,Jm Vj Q5-1.e-12;Z9<x.n;i++Ld&l=x.a[i]Zr clean&&l.Wl+y.a[0].Wl<cutoff)Xg Xh<y.n;j++Ld&z=y.a[j]Zr clean&&l.Wl+z.Wl<cutoff)Xg Ug m;Ud=l.cut;Ub=z.cut-1;Jk=Ks+1;m.j=Vy;Jh=g+l.Hb+z.Hb;Jj=r+l.risk+z.risk;Kp=l.Xa+z.Xa;Zc Xp=l.Xp+z.Xp;Za d=Uj,1,Zz)-Zy*Xp;if(d+Ju<=0 Uh Vc=d+Ju+noise;if(Vc>Cr.Wl)Cr={m,h,Xp,d,Vc},Q5-1.e-12;}}Pc Cr.mid!=0;B8 apply(K2,Zh Pick&Cr Ld&m=Cr.m;Zc h=Cr.mid;Z4 b=Lz Zr Jk<h)rotate(b+Ud,b+Jk,b+h)Zr m.j>h)rotate(b+h,b+m.j,b+Tv);Bj s.W9;w.Th(s,m,Cr.Xp);}Yt drive(K2,RNG&r,Za U9,Ut Ya h=1+U1(Hq)Zr Wx&&U1(8)<C7)h=Y0 Hq,Yg[Bh]+1);Pick a;Zx C6=Ki Zr!choose(s,w,h,L1,coins[C6&4095]/U9,heat/U9,C6,a))Yb apply(s,w,a)Zr!w.Vc)Ym Yq}};Yc refreshValues(Yv){Zb Ui<N;++a){Cg=-1e9;Zb c:X6[a])Cg=Xj Cg,sv(a,c)*Yh V6(a,c)-Tf*Ba[c]);}B8 mirror(K2,Zx Zt){Bo=!Bo;Qn(O,L8);Qn(V7,K4);Qn(L9,Ta);Ti(topo.Yl,topo.Qq);Vw Ya l=lo[i];lo[i]=Hq-hi[i];hi[i]=Hq-l;Ck};Qn(res[i],Ba L3;xc[i]=0;Xh<i;j++){Qn(SR[i*N+j],SR[j*N+i]);Qn(Lo[W8,Lo[j]L3;Qn(tax[W8,tax[j]L3;Qn(Xb[W8,Xb[j]L3;Qn(dead[W8,dead[j]L3;}}Zb t=0;t<Qr;t Bb a Yi;Wg(a,N,-1);Ye Ya Q3[t]Zr v>=0)a[v]=u;}Yd Y4.Ys[u][t]=a[u];}Y4.Cd;Z4 flip=[&](Zp&x){Ti(x.p.Yl,x.p.Qq);x.Qb(0,Hq);};Qn(V8,Uq)Zr Wd.La){Survival tmp{};tmp.La=Wd.La;Wg(tmp.X0,N,-1)Uf a Bb b=Wd.X0[a]Zr b>=0)tmp.X0[b]=a,tmp.n[b]=Wd.n[a];}Wd=tmp;Ve K5.periods Ya Tg Yi;Wg(Tg,N,N)Uf a++){Tg[K5.Qo[a]]=a;K5.Lm[a]=Hq-K5.Lm[a];}copy_n(Tg,N,K5.Qo)Uf a++){K5.known[a][N/64]&=~(Qg(N%64))Yz Hz<a;b++Ld&x=K5.known[a][b/64];Z4&y=K5.known[b][a/64]Zr((x>>(b%64))^(y>>(a%64)))&1)x^=Qg(b%64),y^=Qg(a%64);}}}flip(s);flip(Kn);w.W1 s)Qk)Pj[W5=Pj[k]+w.D[k];Z9<Hs;i++)Ti(net.p[i],net.p[i]+N)Y9 lower Yi,upper Yi;Ye Ya a=Kh,b=Qp Yz v:V7[u])a=Xj a,Vy+1)Yz U3)b=Y0 b,Vy-1);lower[u]=a;upper[u]=b;}X9 local=.47,dis=.65,Xa=.72;Yd Vx v++Ho Xb[Wi>-100. Ya i=Ks,j=Vy;Z4 penalty=Xx a,Pd,Zc d Ya Wv=k-(d<k)Vj charge=Za((Yn[k]Bc[d])*L8[a]-(Yw[k]Ca[d])*O[a])*Xm;Zc Js=Ts,Xj lower[a]-Wv,Wv-upper[a]));Zd Xa*Um charge,-.4*By,2.*By)+dis*By*Y0 1.,.24*Js);}Vj fee=Y0 penalty(u,j,i),penalty(v,Bd,j));Xb[Wi=sv(Jm*Yh-Tz(Jm-.075*Ty-local*(fee
+By*.55*abs(i-j)/N);}Jq;J2;}Ze Ua archEvery=32,archLen=5;Ze constexpr Za archStart=.29,archHeat=1.3;Ke arch(K2,RNG&r,Za U9,Ut Q0=U1(N)Zr Wx&&U1(3)Lb)u=Bh Y9 v=L2[U1(32)]Vo;if(U1(3)Lb&&nr[u]){v=u;u=T3[U1(Y0 nr[v],5))]Wr b=Ks+1,c=Vy Zr b+2>c)Lt l=Y0 b,1+U1(archLen)),q=Y0 N-c,1+U1(archLen)Lr U1(2))l=Uq[u]Zr U1(2))q=V8[v]Y9 a=b-l,d=c+q;if(a<0||d>N)Lt lo0=Xj{b+1,Kh-4,Vu-5}),hi0=Y0{c-1,Qp+6,Vn+5}Lr hi0<lo0)Yb ll L=Uu,R=Yn[d]Bc[c],P=Uy,Q=Yw[d]Ca[c]Y9 Uc[d-1],i=a?Z3[a-1]:N,j=d==N?N:Z3[d],f=Z3[b],t=Z3[c-1];Zx Cq=Zl[i][f]+Zl[t][j]+Zl[Wi;Zx sub=Zl[i][x]+Zl[u][f]+Zl[t][v]+Zl[y][j]Vj temp=archHeat/U9;Za Z1=0;Pivot::Pick Cr;Zb h=lo0;h<=hi0;h Bb k=Z3[h-1],z=Z3[h];Zx A=Cq+Zl[k][x]+Zl[y][z],B0=sub+Zl[k][z];Ug m;T4=b;m.j=c;Ub=d-1;Jh=Zc(A&Xl-Zc(B0&Xl;Jj=Zc(A Jp-Zc(B0 Jp;Kp=(Yn[h]Bc[b])*P-(Yw[h]Ca[b])*L+(Yw[c]Ca[h])*R-(Yn[c]Bc[h])*Q;Za Ha=coins[Ki&4095]*temp;Za raw=Jh*Yh*Km-Jj*2.e-6-Kp*Zz*Xm+Ha;if(raw+Zy*w.Vt(m)<=Z1)Zf Ug p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;Z4 no=[]Wp{Yb}Y9 X1=Pp,p,w.Vt(p),no)Zr X1==w.X7 Xu Xf=Pp,p2,w.Vt(p2),no)Zr Xf==w.X7 Uh Xp=Uj,1,Zz)+Ha-Zy*(X1+Xf)Zr Xp<=Z1||!Y2,p)||!Y2,p2))Zf Z1=Xp;Cr={m,h,X1+Xf,Xp,Xp};Ve!Cr.mid)Yb Pivot::apply(s,w,Cr)Zr!w.Vc)Ym Yq}Yr Drift{J9 lag[32]Yi;Zc at=Tu ema=Cf observe(Yv,Zc n,Za goal,Zc Kv,Za Tm,Za Q9 Ya different=0,index=at++%n;Vw Q0=Uw],v=Un(Bd);different+=lag[index][u]!=v;lag[index][u]=v;Ve at<=n)Zd 1.;Za B2=(different+.05*N)/(Kv+.05*N)Vj ref=(N*(1.-exp(-Tm*8192*n*.46/N))+.05*N)/(goal+.05*N)Vj rel=Um B2/ref,.35,2.5)Zr ema<0)ema=rel;ema+=.17*(rel-ema);Zd pow(ema,Q9);}}drift;Yc anneal(Zk,X8,Hm,Za heat=V2,Za mu0=Bn Y6 heat>.5&&N>=50)K9(V0 s.G));X9 curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;V4 mode=1,Yy=4,C7=6;X9 factor=2.09,initprice=0.71,pEnd=0.747;scan=2;term=.6;Za qq=1./Td;Jt=29000/(qq*100+.002);U4){xc[i]=0;Xh<N;++j)Lo[W8=Zc(Jt*(qq*sv(i,j)-Tz(i,j)));}Jt*=Xm;X9 live=0.874,kept=1.4,rho=.27,K7=.05;Za ema=-1;Zc hist Yi;Vw)hist[Uw]]=Un(Bd);V4 chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Za&d:Bx Qi u=(Zu(1048576)+.5)/1048576.;d=-log(-log(u));}weightR=.9;limitR=.5;pruneR=.7;By=Uv;layers=7;recovery=2.18;nextK=30;stepK=5;Tj=.34;X9 grantW=0.76,gateW=1,radiusW=1.5;V4 freq=8;caution=.6;Bz=17;X9 lose=2.52;invK=stepK;if(invK&&N>=50)Ux Vj Xq=0;X9 ramp=lose*1.875,pivot=.018;V4 liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Z9<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP=5;conf=1.5;Ja=.06;rent=.05;Zh Yt adapt=N>=20,Xr=heat>0.5;if(Xr){Qr=Y4.slot=0;Wg(V8,N,1);Wg(Uq,N,1);}Za Vh=0.001+38.0*Y0 0.01,Yh)Vj T0=adapt?Vh*(Xr?0.38:0.135):heat*C8(s,Vb,1)Vj Tend=adapt?Vh*0.055:T0*1e-4;Za U9=V2/T0,adj=Bn;long X0=Tu Xy=Zo,invDur=V2/Xj 1e-9,Z0-Xy);Ym long Uz=0,Vd=0;Zn Qw;Zp peak;Za Hd=-Z8;Zc arcs=0 Zi Zh Z4&Qm:K4)arcs+=Zc(Qm Yk);Zh Zx Zt=N<50?0u:(4*arcs<N?6:13);V4 fq=15-mode;if(Zt)initQ(Zt);Yt Tn=Ht&&Le<=B;if(Tn){Wg(Qw.Wb,N,4);Qw.W1 s);Qw.Wa=Hl Yd if(Kh||Qp!=Hq)Qw.Wa=Zs}Za control=V2;Zc Wn=0;X9 extra=(Ht)?initialExtraPrice(s):Bn;Za Zy=Bn,Zz=V2;Z4 To=[&](){Tn=false Zr!Hu)Zd;Z4 p=Q7(Z3)Zr X4(p)&&V1<=B)s.W1 p);Y1 s=Kn;Hu=0;Ym}Vj nextMerge=.625;Za reflect=.45;constexpr Za sens=.92,goalTune=1.1,startLag=.28;Ua tau=15;Ze Pivot dual;RNG pivotRng(Vb.s^0xabb195c18ULL)Zi;;Vd++Y6(Vd&255)Lb Qi t=Zo;tick=1+Bz+Zc(Vd>>10)L6*invDur;Xq=Ul;if(Tn&&Ul>=reflect&&Ul<.956&&!(Vd&16383)){reflect+=.25;mirror(s,Qw,Zt);Hd=-1e20;Z4 invert=[](Z4 Qm Ya Qo Yi;Wg(Qo,N,-1);Vw)if(Qm[i]>=0)Qo[Qm[i]]=i;copy_n(Qo,N,Qm
);};invert(hist);Yj<Y0 tau,drift.at);k++)invert(drift.lag[k]);Ve Tn&&Ul>=archStart&&!(Vd&(archEvery-1)))Xh<Xj 1,256/archEvery);j++)Uz+=arch(s,Qw,Vb,U9,L1)Zr Tn&&dual.mode&&Ul>=dual.Xy&&Ul<.982&&!(Vd&(dual.every-1))&&dual.drive(s,Qw,pivotRng,U9,L1))++Uz;if(Ht&&Ul>=.08+Wd.La*.15)Wd.Th(s)Zr Ht&&!(Vd&16383))K5.observe(s,Ul)Zr Ht Y6!Hs&&Ul>=net.Ys){K9(Yh);Jq;}net.save(s,Ul);Ve Ht&&Ul>=nextMerge&&Ul<.975&&!Ue){nextMerge+=.085;Zp b=Kn;Za f=U8;net.solve(b,Z0,Ts,Hs-960)Lr U8>f+Wj&&U8-s.F()+Zy*Hu>(Zz-1)*(Kn.Xa-Le)*Xm){s=Kn;if(Tn){Hu=0;Qw.W1 s);}}Ve N>=20&&(Vd&16383)Lb Y6!Vd||(Vd&Vg==0)J2;Ve Zt Y6 Cu)updateCoalitions(s,Vb)Zr Xr&&(Vd&4095)Lb Qi f=s.F(Lr f>Hd){peak=s;Hd=f;Ve(Vd&Vg==0){Y4.save(peak);Hd=-Z8;}Ve(Vd&511)Lb Q0=Ji Vd>>8)%N);rerank(s,u);rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,Zt);fillQ((u+1)%N,Zt);Ve Xr)Zz=V2+initprice*extra*Xj Bn,V2-Ul/pEnd);Vf mu0>Bn)Zz=V2+mu0*Xj Bn,V2-1.2*Ul);Ve Tn Qi u=Ul/stopsoft;if(u>=V2)To();Y1{if(Vd&&!Hu)++Wn;if(Vd&&Cu){control=Um control*exp(.10*(CH*.18-Wn/32.0)),.04,4.0);Wn=0 Zr!Qw.Wa&&(Vd Vo)Lb)Qw.adjust(s);}Zy=Vh*.075*.25*control*pow(2.0/.075,u*u);}Ve adapt&&Vd&&Cu Qi rate=(Uz-X0)/8192.0;Za decay=Zt&&Xr?fade:0.01;Za Tm=factor*(Zt?1.2:V2)*(Xr?0.019:0.003)*pow(decay,Ul*(1+curve*(1-Ul))*cooldown)Y9 changes=0;Vw Ya&h=hist[Uw]],v=Un(Bd);changes+=h!=v;h=v;}Za goal=N*(1-exp(-kept*Tm*8192/N))Vj B2=changes/(goal+.02)Zr Ht){B2*=K5.response;if(Ul>=startLag)B2*=goalTune*drift.observe(s,tau,goal,changes,Tm,sens);Ve ema<0)ema=B2;ema+=(B2-ema)*rho;Za step=Um-K7*log(.025+live*ema+(1-live)*rate/(Tm+1e-6)),-.06,.06);adj=Um adj+step,-1.8,V2);X0=Uz;}U9=V2/(T0*pow(Tend/T0,Ul)*exp(adj));}Lp=recovery/U9;Ug m;Za Wm=-Pi(Zt&&Vd%GRate==0 Y6!heatBath(J0,U9,Zz,Tn?Zy:0,Wm))Zf}Vf Zt&&(Vb.s>>60)<(Zx)mode Y6!((Vb.s&7)?braid(J0,Yy,C7):four(J0,Yy,C7)))Zf}Vf Zt&&Ji Vb.s>>60))<mode+fq Y6 Wp(Vb.s>>48&15)<chance Y6!fan(J0,U9,L1*Y0 10,Hu),Wm))Zf}Vf!quick(J0))Zf}Vf!propose(J0,Zt)Uh d=Uj,1,Zz)Zr Tn Ya Tg=Qw.Vt(m)Vj Ju=H6;Z4 rescue=[&]Lc bump Y6 Xw||Xq<pivot)Zd;Za grant=Ju*(lose+Xq*Xq*ramp)Zr Xq>=Tj+.01&&d+grant<=bump&&Ji Vb.s>>34)&15)<freq Y6 d+grant+radiusW*By<=bump)Zd;Z4 loss=[&]Y3{if(a<0||b>=N)Zd 0.;Zc Uc[b]Lh;Zd res[x]+Ba[y]-Ci+(e Jp*Kw;}Vj opt=Xj{loss(Ud-1,Jk),loss(Ub,Ud),loss(Jk-1,Tv)});grant=gateW*grant+grantW*opt;Ve d+grant>bump&&Y2,m)){Qc=Xq>=Tj?layers:Pg(Lq(s,Qw,m,d+Ju,L1,Qc)){++Uz Zr!Hu)Ym}}}Zr d+Ju+Zy*Tg<=0){rescue(0);Zf}Z4 Wc=Xx x){Zd d+Ju<=Zy*x;}Y9 Xp=Qw.Vl(s,m,Tg,Wc)Zr Xp==Zn::X7||Wc(Xp)Y6!Xw&&Xq>=pivot Ya z0=Z3[Ud],z1=Z3[Jk]Y9 pay=Qw.Wa?0:Qw.Xb[Ud]*Qw.Xc(z0,Ud+Tv-Jk)+Qw.Xb[Jk]*Qw.Xc(z1,Ud);rescue(Zy*(pay-Tg));}Zf Ve!(Xw==2?fourPrec(W6:Xw?K8(W6:Y2,m))Y6!Xw&&Zc(Vb.s>>50&15)<liftR&&lift(s,m,Qw,Ju,L1,Vb)){Uz++Zr!Hu)Ym}Zf Ve!Xw)turn(s,Qw,m,Xp);Y1{Vp;Qw.Th(s,m,Xp);}}Y1{if(d<0&&d+(H6)<=0 T2!Jb(W6)Zf Vp;}Uz++Zr!Hu&&(d>0||Tn||Zz!=V2)&&Le<=B)Ym}To();Ym Wx=0;}Ze uint16_t Ka Cb;Vk Vm=0;Yc buildNetEdges(Y6!Hs){Vm=0;Zd;}U4)memset(Ka[i],0,sizeof(uint16_t)*N)Yz r=0;r<Hs;++r){Zh X5*Qm=net.p[r];Yj+1<Hv)Ka[Qm[k]][Qm[W5]++;}Vm=Hs;}Ls Kb Y3{if(a<0||b<0||a>=N||b>=N||!Vm)Zd Bn;Zd Y0 V2,Za(Ka[a][b])/Vm);}Yr Band{using U64=Zv;Yr Ko{U64 a,b;Ko operator&(Ko x)Kg{a&x.a,b&x.b};}Ko operator|(Ko x)Kg{a|x.a,b|x.b};}Yp mark(Pd){Pq|=Qg(k&63);}Yp del(Pd){Pq&=~(Qg(k&63))Wr Wz()Kg a?Xn(a):64+Xn(b)Wr pop(Y6 a Ya i=Xn(a);a&=a-1;Zd i Wr i=Xn(b)+64;b&=b-1;Zd i;}Yt has(Pd)Kg(Pq>>(k&63))&1 Wr Yu()Kg B3(a)+B3(b);}operator Yt()Kg a||b;}};Ze Ko Y7(Zc i){Zd{i<64?(Qg
i)-1:Hn,i<=64?0ULL:(Qg(i-64))-1};}Ze Ua M=128,H=1<<16,W=1024,K=24;Yr Job{Zc at,to,early,late,Jc,X0,Wu,Z0;ll o,p;Ko V7,pref;Ph Line{Ko rem,due;Zc tm,X0;Zx hash;Za Xo;Ph Ed{Za raw,f;Zx code;Zc src;J9 Kc;Ph Back{J9 father,Kc;}Y9 Yy=244,degree=15,Jv=112,cap=6;Za Qd=1.;Za fee=0.188,noise=.044,alpha0=.24,disp=.12;Zc cutbin[W*(K+8)]Vj margin=.11,bins=126;Za noise0[4096]Vj wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Yi={}Y9 tries=5,land=2;Za breadth=1.04,capRange=.6,wide=1.4;Hy>select(Ce Ya n=Y0{N,126,Jv/2+Zu(Jv)}Lr Qj>=chance Ya Xy=Zu(N-n+1)Zr Zu(5)Lb)Xy=Zu(2)?0:N-n;Wg(brk,N,1);Zd{Xy,Xy+n}Wr Yu=Y0 land,(n+10)/11)Vj He=Uv,cash Yi,Qx Yi;Zc Kx Yi,Pa[2]Y9 X1=N,Xf Q4 i=1;i<N;i Bb a=Po,b=Uw]Vj ev=sv(Qs*Yh-Tz(Qs;cash[i]=(ev-grip*(res[a]+Ba[b]))/He+mix*(Vm?Kb(Qs:Wd.strength(Qs);Kx[i-1]=i;}cash[0]=.5;Za g=1.e6;Zc Wz=Zu(N),Xv=Zu(N)Yz r=0;r<tries;r Bb i=1+Zu(Hq),a=Po Y9 num=Y0 J7[a],14)Zr!num Xu u=X6[a][Zu(num)]Y9 j=Ks Zr!j||abs(j-i)<n/6||abs(j-i)>capRange*N Uh b=cash[i]+cash[j]+(res[a]+Ba[u]-sv(a,u)*Yh+Tz(a,u))/He;if(b<g)Wz=i,Xv=j,g=b;}Pa[0]=Wz;Pa[1]=Xv;Za fuzz=wobble*(.5+Qj)Vj w=wide*Y0 N,Xj n,Zc(n*(1+Qj))))Yz i=1;i<N;++i Ya d=N;Xh<Yu;j++)d=Y0 d,abs(i-Pa[j]))Vj z=(d*Yu-.42*n)/w;Za near=z;Qx[i]=near+breadth*cash[i]-fuzz*Bx[Va Vo];brk[i-1]=0;}J8(Kx,Kx+n-1,Kx+Hq,[&]Y3{Zd Qx[a]<Qx[b];});Yj<n-1;k Bb i=Kx[k];X1=Y0 i,X1);Xf=Xj i,Xf);brk[i-1]=1;}X1=Ts,X1-1);Xf=Y0 N,Xf+1)Zr X1<n/6)X1=Pg(N-Xf<n/6)Xf=N;Zd{X1,Xf}Wr Hf=0,tab[H]={},loc[H],own Yi,Je[M],Ur;Zx Wl[M]Vj Xo[M][M],share[M],Ja[M],V3,He;ll po[M],pp[M]Y9 pi[M];Job Kc[M];Ed C5[W*(K+8)];Line Xz[W],after[W];Back route[M][W];Band(){RNG gen(212733)Zi Z4&x:Wl)x=gen.Ys();}Za w Y3 Zh{Zj e=Zl[a][b];Zd(e&Xl*V3-(e Jp*Kw;}Yp prepare(Ce,Zc l,Zc r,Yt T9){He=Uv;V3=Yh*Km;Zc m=0;Wg(own,N,-1)Yz i=l;i<r;Ya j=Bd;Y5 j<r&&!brk[j-1])++j;Job&z=Kc[m++];z.at=i;z.to=j;i=j;}Ur=m;if(T9)Ti(Kc,Kc+m);po[0]=pp[0]=pi[0]=0;Z9<m;i++Ld&z=Kc[i]Y9 a=z.at,b=z.to;Zc low=0,Hd=N;Wq Q0=X3;own[u]=i;low=Xj low,Kh-k+a);Hd=Y0 Hd,Qp-k+a);}z.Wu=b-a;z.early=T9?r-Hd-z.Wu:low-l;z.late=T9?r-low-z.Wu:Hd-l;z.o=Uu;z.p=Uy Zr T9)Qn(z.o,z.p);z.Jc=Z3[T9?b-1:a];z.X0=Z3[T9?a:b-1];po[Bd]=po[i]+z.o;pp[Bd]=pp[i]+z.p;pi[Bd]=pi[i]+z.Wu;Je[i]=i;}sort(Je,Je+m,L4){Zd Kc[i].late<Kc[j].late;});Z9<m;i++)Kc[Je[i]].Z0=i;Zc Vt=l?Z3[l-1]:N,Ys=r<N?Z3[r]:N;Kc[m].X0=T9?Ys:Vt;Kc[m].Jc=T9?Vt:Ys;Z4 arc=[&]Y3{Zd T9?w(b,a):w(Qs;}Yz Ui<=m;a++Q0=Kc[a].X0,b=a==m?0:a+1,v=Kc[b].Jc;Za z=arc(Jm;Ja[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(T9?Ba[u]-res[v]:res[u]-Ba[v]))+alpha0*(T9?Ba[u]:res[u]));}Z9<=m;i++){Job&d=Kc[i];d.pref={};d.V7={}Zr i<m)V9=d.at;k<d.to;k++Hk=X3 Yz a:(T9?K4[v]:Vz)Ho own[a]>=0&&own[a]!=i)d.V7.mark(own[a]);}Za Ql[K]Y9 nn=0,ind[K]Y9 k=i==m?0:Bd;Xh<=m;j++Qi Vl=arc(d.X0,Kc[j].Jc)-Ja[j]+share[j?j-1:m]-share[i];Xo[W8=Vl/He;if(Vm&&j!=m&&j!=i&&j!=k Qi ns=T9?Kb(Kc[j].Jc,d.X0):Kb(d.X0,Kc[j].Jc)Zr ns>0.01)Vl+=0.12*He*ns;Ve j==m||j==i||j==k Uh z=Vl-disp*He*(.014*abs(pi[k]-pi[j])+.2*Y0 4,Xj{0,Kc[j].early-pi[k],pi[k]-Kc[j].late}))Lr nn==degree&&Ql[nn-1]>=z Xu t=Y0 nn,degree-1);Y5 t&&Ql[Pn<z)Ql[t]=Ql[Pn,ind[t]=ind[Pn,--t;Ql[t]=z;ind[t]=j;nn=Y0 nn+1,degree);}Xh<nn;j++)d.pref.mark(ind[j]);}}Yp scan(Zk,X8,Zc l,Zc r,Yt T9,Za Tl){prepare(s,Vb,l,r,T9)Y9 m=Ur;Line*x=Xz,*y=after;x[0]={Y7(m),Y7(m),0,m,0,0}Y9 n=1,Z1=-1,ix=Tu Hd=1.e-12,low=-1.;Zc owner=0,id0=Cf ev=fee*He*(.4+1.2*Qj),eta=noise*He*1.7*Qj Vj inv=Qd*Xm/He;ev/=He;eta/=He;Z9<4096;i++)noise0[i]=eta*Bx[Va Vo];Yj<m&&n;k++Pu Zc num=0;Hf++Y9 Pb
[256]={}Vj floor=low-margin;Ko suffix={~Y7(k+1).a&Y7(m).a,~Y7(k+1).b&Y7(m).b}Yz j=0;j<n;j++Ld&t=x[j];Ko a=t.rem;Zc w=Je[t.due.Wz()],expires=Kc[w].late,at=t.tm;if(expires<at Xu v=t.X0;Ko heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Y9 gaps=heads.Yu();Ko Ky=(heads|Kc[v].pref)&a;Zc Bt=heads.Wz(Lr Bt+1<m&&a.has(Bt+1))Ky.mark(Bt+1)Zr expires==at)Ky={},Ky.mark(w);Y5 Ky Ya i=Ky.pop();Z4&z=Kc[i]Zr z.early>at||z.late<at||(i!=w&&expires<at+z.Wu)||(z.V7&a)Xu g=gaps+Zc(i&&a.has(i-1))+Zc(a.has(Bd))-Pi(g>cap)Zf ll C=Pg(i!=Bt){Ko b=a&Y7(i);Y5 b Q0=b.Wz()Y9 e;if(u<64){U64 U7=(~b.a)&(Hn<<u)Zr U7){e=Xn(U7);b.a&=(Hn<<e)Lx{e=64;b.a=0;}}Y1{U64 U7=(~b.b)&(Hn<<(u-64));e=64+Xn(U7);b.b&=(Hn<<(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Za d=t.Xo+Xo[v][i]-C*inv;Ko tail=a;tail.del(i)Zr tail.a==suffix.a&&tail.b==suffix.b Qi Xa=d+Xo[i][W5 Zr Xa>Hd)Hd=Xa,Z1=k,owner=j,id0=i;}Zx h=t.hash^Wl[i]Y9 b=(h+Wl[i]*13585u)H7;Za fit=d-ev*g+noise0[Va&4095]Zr fit<floor&&n>Yy/2&&h!=0 Xu e;if(tab[b]==Hf&&C5[loc[b]].code==h&&C5[loc[b]].Kc==i){e=loc[b]Zr d<=C5[e].raw)Zf Pb[cutbin[e]]--Lx tab[b]=Hf,loc[b]=e=num++Y9 bin=84+Zc(Um(fit-low)*bins,-84.,171.));Pb[bin]++;cutbin[e]=bin;C5[e]={d,fit,h,j,(J9)i};}}Zc cap=Yy,Hg=255;Y5 Hg>0&&cap>Pb[Hg])cap-=Pb[Hg--]Zr num>=Yy)low+=(Hg-84)/bins;Y1 low=Xj-2.5,low-.2);n Q4 Ui<num&&n<Yy;a Bb b=cutbin[a]Zr b<Hg||(b==Hg&&--cap<0)Xu j=n++;Z4&c=C5[a]Y9 i=c.Kc;Z4&z=Kc[i];Z4&t=y[j];t=x[c.src];route[k][j]={(J9)c.src,(J9)i};t.Xo=c.raw;t.rem.del(i);t.due.del(z.Z0);t.tm+=z.Wu;t.X0=i;t.hash=c.code;}Qn(x,y);Ve Z1>=0 Ya ids[M];ids[Z1]=id0;ix=owner;V9=Z1-1;k>=0;k--Ld z=route[k][ix];ids[k]=z.Kc;ix=z.father;}Z4 p=Z3;Zc a=T9?r-pi[Z1+1]:l;Yj<=Z1;k++Ld&z=Kc[ids[T9?Z1-k:k]]Yz j=z.at;j<z.to;j++)p[a++]=Z3[j];Ve!X4(p))Zd;if(V1>B)Qd=Y0 32.,Qd*1.35);Y1{Qd=Xj 1.,Qd*.91)Zr scoreF(p)>s.F()+1.e-12)s.W1 p),Ym}}}Yp apply(Zk,X8,Za Tl){Y5 Zo<Tl Ld[l,r]=select(s,Vb)Y9 a=r-l;scan(s,Vb,l,l+a,Zu(2),Tl);}}};Yc polish(Zk,Hm){Z7>firstSucc(N),lastPred(N);Yt Hh=Hl Y5 Hh Be){Hh=Zs Zb Ui<N Be;a++)Zb Wu=1;Wu<=4;Wu++)Zb dir=0;dir<2;dir++)Zb d=1;d<N;d++){Ug m;Xw=Pg(dir==0){T4=a+Wu;Ub=Jk+d-1 Lx{Jk=a;Ub=a+Wu-1;Ud=a-d;Ve Ud<0||Ub>=N||Jk>Ub)Xg Ws Zr Uj,1)>Wj&&Jb(W6){Vp;Hh=Hl}Ve Zo>=Z0)Xg U4 Ya fs=N,lp=-1;B9:K4[Uw]])fs=Y0 fs,Vy)Yz u:V7[Uw]])lp=Xj lp,Ks);firstSucc[i]=fs;lastPred[i]=lp;}Zb Ui+2<N Be;++a Ya x=Z3[a],cMax=Y0{Hq,hi[x],firstSucc[a]-1})Yz c=a+2;c<=cMax;++c Ya y=Z3[c]Zr lo[y]>a||lastPred[c]>=a)Zf Ug m{};Xw=1;T4=-1;Ub=c;deltaSwap(W6 Zr Uj,1)>Wj&&Te(W6){Vp;Hh=Hl Xg}}}}Ym}Yc considerRoute(Zp&Qe,Q1&Wk){Zp Qf;Qf.W1 Wk);Yt improves=Qe.Xa>B?Qf.Xa<Qe.Xa:Qf.Xa<=B&&Qf.F()>Qe.F()+Wj;if(improves&&X4(Wk)){Qe=Lw(Qf);Yx(Qe);}B8 mergeChains(Zk,X8,Zc X1,Zc Xf,Za Hi){Yr Chain{Z7>jobs,required;Zg<ll>We{0};}Us[2];Z7>color(N,-1),Ql(N,0)Y9 X2=0;V4 run=1+Zu(6)Yz k=X1;k<Xf;Ya Tl=Y0 Xf,k+1+Zu(run))Zi;k<Tl;++k Hk=X3;Chain&c=Us[X2];color[v]=X2;c Qh.K1;Ql[v]=Zc(c Qh Yk);c.We.Zm c.We.Hp+Kr);}X2^=1;Ve T5.Xe)Zd;Zb d=0;d<2;++d)B9:Us[d]Qh Ya need Q4 u:Vz)if(color[u]==1-d)need=Xj need,Ql[u]);Us[d].required.Zm need);}V4 n0=Us[0]Qh Yk,n1=T5 Yk,Tp=2*(n1+1);X9 Xk=-1e100;Lv>dp((n0+1)*Tp,Xk);Zg<Zx char>Qy(dp Yk,0);V4 Vt=Un(X1-1),after=Un(Xf);X9 gainWeight=V0 s.G);Z4 arc=Xx u,W7 gainWeight*sv(Jm V6(Jm;};dp[0]=dp[1]=0;Z9<=n0;++i)Xh<=n1;++j Ya Wf=i*Tp+2*j,k=X1+i+j;if(dp[Wf]==Xk&&dp[Wf+1]==Xk Xu prev0=i?Us[0]Qh[i-1]:Vt,prev1=j?T5[j-1]:Vt;ll Lj=L0+Yn[X1]+Us[0].We[i]+Us[1].We[j]Yz d=0;d<2;++d Ya h=d?j:i,other=d?i:j;Zh Chain&c=Us[d]Zr h==
Zc(c Qh Yk)||c.required[h]>other Xu v=c Qh[h]Zr k<Vu||k>Vn Uh f0=dp[Wf]+arc(prev0,v),f1=dp[Wf+1]+arc(prev1,v)Y9 dest=d?Wf+3:Wf+Tp;dp[Lu=Xj f0,f1)-Hi*Za(Lj*Vv)/B;Qy[Lu=f1>f0;}}Zc i=n0,j=n1,off=i*Tp+2*j;Zc d=dp[off+1]+arc(T5.Hp,after)>dp[off]+arc(Us[0]Qh.Hp,after);Z7>p=Z3;V9=Xf-1;k>=X1;--k Ya Qo=Qy[i*Tp+2*j+d];Kq=d?T5[--j]:Us[0]Qh[--i];d=Qo;}Uo;B8 Hj(Zk,X8,Zc Yy,Zc maxRun,Za Hi,Hm){Yr Unit{Zc B4,end,B5,latest;ll We,Zz;};Zg<Unit>Ur;Z7>owner(N)Uf Ya b=Y0 N,a+1+Zu(maxRun));Unit u{a,b,0,N,Uu,Uy}Yz h=a;h<b;++h Hk=Z3[h];owner[v]=Ur Yk;u.B5=Xj u.B5,Vu-(h-a));u.latest=Y0 u.latest,Vn-(h-a));}Ur.Zm u);a=b;}V4 n=Ur Yk;Yy=Y0 Yy,n);V4 masks=1<<(Yy-1),Jv=2*Yy,Wy=masks*Jv;X9 Xk=-1e100;Z7>needed(n*Yy,0)Yz Xz=0;Xz<n;++Xz)Zb t=0;t<Yy&&Xz+t<n;++t){Zh Unit&u=Ur[Xz+t]Yz h=u.B4;h<u.end;++h)Zb p:V7[Z3[h]]Ya idx=owner[p]Zr idx>=Xz&&idx!=Xz+t)needed[Xz*Yy+t]|=1<<(idx-Xz);}}X9 V3=V0 s.G);Lv>link(n*(4*Yy+1))Yz Ui<n;++a)Zb b=Ts,a-2*Yy);b<Y0 n,a+2*Yy+1);++b Ya x=Z3[Ur[a].end-1],y=Z3[Ur[b].B4];link[a*(4*Yy+1)+2*Yy+b-a]=V3*sv(x,y)V6(x,y);}Lv>dp(Wy,Xk),Ys(Wy);Zg<Zx J9>back((n+1)*Wy);Z7>Yu(masks),advance(1<<Yy)Ch<masks;++m)Yu[m]=Yu[m>>1]+(m&1)Ch<(1<<Yy);++m)advance[m]=(m&1)?1+advance[m>>1]:0;dp[Yy-1]Q4 Jf=0;Jf<n;++Jf Y6(Jf&7)Lb&&J1;fill(Ys.Yl,Ys.Qq,Xk)Yz m=0;m<masks;++m Ya Xz=Jf-Yu[m]Zr Xz<0||Xz>=n Xu Jg=m<<Pi(n-Xz<Yy&&(Jg>>(n-Xz))Xu Wv=Ur[Xz].B4;ll Lj=L0+Yn[Wv]Yz U7=Jg;U7;U7&=U7-1){Zh Z4&u=Ur[Xz+Xs(U7)];Wv+=u.end-u.B4;Lj+=u.We Wr Jw=((1<<Y0 Yy,n-Xz))-1)&~Jg Zi;Jw;Jw&=Jw-1 Ya t=Xs(Jw),b=Xz+t Zr(needed[Xz*Yy+t]&~Jg)||Wv<Ur[b].B5||Wv>Ur[b].latest Xu combined=Jg|(1<<t),Jd=advance[combined],dest=(combined>>(Jd+1))*Jv+Yy+t-Jd;Za Z1=Xk;Zc Ja Q4 z=0;z<Jv;++z Qi Qx=dp[m*Jv+z]Zr Qx==Xk Xu a=Xz+z-Yy;if(a>=0)Qx+=link[a*(4*Yy+1)+2*Yy+b-a]Zr Qx>Z1){Z1=Qx;Ja=m*Jv+z;}Ve Z1==Xk)Zf Z1-=Hi*Za(Lj*Ur[b].Zz)/B;if(Z1>Ys[Lu){Ys[Lu=Z1;back[(Jf+1)*Wy+Lu=Ja;}}}dp.Qn(Ys)Wr z=max_element(dp.Yl,dp.Yl+Jv)-dp.Yl Zr dp[z]==Xk)Zd;Z7>p(N)Y9 end=N;Zb Jf=n;Jf>0;--Jf Ya Xz=Jf-Yu[z/Jv],idx=Xz+z%Jv-Yy;Zh Z4&u=Ur[idx];end-=u.end-u.B4;Bu(Lz+u.B4,Lz+u.end,p.Yl+end);z=back[Jf*Wy+z];}Uo;B8 exactBudget(Zk Y6 N>18||Le<=B)Zd;T8,L0),Z1(W0,B+1);Zg<Zx char>Qy(W0);Z7>need(N,0)Jl)Zb p:Vz)Jn|=1<<p;Z1[0]Q4 Vq=0;Vq<W0;++Vq Y6 Vq)Lj[Vq]=Lj[Vq&(Vq-1)]+O[Xs(Vq)]Zr Z1[Vq]>B Xu Wv=Qz(Vq)Yz X1=(W0-1)^Vq;X1;X1&=X1-1 Hk=Xs(X1)Zr(Jn&~Vq)||Wv<Vu||Wv>Vn)Zf ll Xa=Z1[Vq]+Lj[Vq]*Wt Y9 dest=Vq|Bf Zr Xa<Z1[Lu){Z1[Lu=Xa;Qy[Lu=v;}}Ve Z1.Hp<=B){Z7>p(N)Y9 Vq=W0-1;Pv=Qy[Vq];Vq^=1<<Kq;}s.W1 p);Ym}B8 exactBitmaskDP(Zk,Hm Y6 N<2||N>15||J1;T8,L0)Ch<W0;++m)Lj[m]=Lj[m&(m-1)]+O[Xs(m)];Z7>need(N,0)Cy;Z4 Jo>{X9 NEG=-1e100;Lv>dp(Zq)W0*N,NEG);Zg<uint8_t>par(Zq)W0*N,255)Vj cw=Zz*Xm;Kf Ho!Jn&&Vu==0)dp[Zq)Bf*N+v]=-cw*Lc)(L0*Wt)Ch<W0;++m Y6(m&1023)Lb&&J1{}Y9 Wv=Qz(m)Zr Wv>=N)Zf ll c=Lj[m];X9*Qm=&dp[Zq)m*N]Yz U7=((W0-1)^m);U7;U7&=U7-1 Hk=Xs(U7)Zr(Jn&~m)||Wv<Vu||Wv>Vn Uh costTerm=cw*Lc)(c*Wt),J6=NEG;Zc bestU=-1;Zb ub=m;ub;ub&=ub-1 Q0=Xs(ub)Vj Qx=Qm[u]Zr Qx<=-1e90 Uh nv=Qx+V3*sv(Jm V6(Jm-costTerm;if(nv>J6){J6=nv;bestU=u;}Ve bestU>=0){Zw idx=Zq)(m|Bf)*N+v;if(J6>dp[idx]){dp[idx]=J6;par[idx]=(uint8_t)bestU;}}}}Zc B6=Cf bestVal=NEG;Kf Qi Qx=dp[Zq)(W0-1)*N+v]Zr Qx>bestVal){bestVal=Qx;B6=v;}Ve B6<0)Zd{};Z7>p(N)Y9 m=W0-1,Qa=B6;Pv=Qa;Zc Qo=par[Zq)m*N+Qa];m^=(1<<Qa);Qa=Qo;Pc p;}Vj Zz=V2;Zb iter=0;iter<5 Be;++iter Cp));Z4 p=Q6=V1;Li,0.5*(V2+Zz));}}Ke smallSearch(Zk,Hm){Z7>Wk(N),need(N)Cy;Zx visits=0;Yt stopped=Zs Z4 dfs=[&](Z4&&self,Pd,Zc Vq,ll Lj,ll Xa,Za g,Za e)->Yp{if((++visits
&4095)Lb&&Zo>=Z0)stopped=Hl if(stopped||Xa>B)Zd;if(k==N Qi f=logq(g)-Za(Xa)/B-0.002*e;if(f>U8){s.W1 Wk);Ym}Zd;}Kf Ho!(Vq&Bf)&&Vn<k)Zd;Kf Y6(Vq&Bf)||(Jn&~Vq)||Vu>k Xu X0=k?Wk[k-1]:-1;Wk[k]=v;self(self,k+1,Vq|Bf,Lj+Kr,Xa+Vv*Lj+POUT[v]*Kr,g+sv(Pl,e+rv(Pl);}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;B8 exactWindowDP(Zk,Hm Y6 N<=15||J1;Zg<Z7>>C(N+1);Zg<ll>forcedO(N+1,L0)Y9 maxC=0;Yj<=Hv){Kf Y6 Vn<k)forcedO[k]+=Kr;Vf Vu<k&&Vn>=k)C[k].K1;}maxC=Xj maxC,Wp C[k]Yk)Zr maxC>20)Zd;}Zg<Z7>>bitOf(N+1,Z7>(N,-1));Yj<=Hv)Zb Hz<Wp C[k]Yk;++b)Hx[C[k][b]]=b;Z4 Jo>{Yr St{Zj Vq;X5 X0;Za Qx;Zc Qy;};Zg<Zg<pair<X5,X5>>>Hc(N+1);Zg<Zg<St>>lay(2);lay[0].Zm{0u,-1,Bn,-1});Ua HSIZE=1<<20,MAX_ST=24000;Zg<Zv>hkey(HSIZE,Hn);Z7>hval(HSIZE,-1),Tq;Tq.reserve(16384);Yj<Hv Y6(k&7)Lb&&J1{}Y9 B7=0,Jx=-1;Z7>elig;Kf)if(Vu<=k&&Vn>=k){elig.K1 Zr Vn==k Y6 Hx[v]>=0)B7|=1<<Hx[v];Y1 Jx=v;}}Zc szK=Wp C[k]Yk,nextBit[22]Yz Hz<szK;++b)nextBit[b]=bitOf[W5[C[k][b]];Yr EI{Zc v,ob,nb;Zj preq;};Zg<EI>einf;B9:elig){Yt blk=Zs Zj preq Q4 u:Vz Y6 Qp<k Xu bu=Hx[u]Zr bu>=0)preq|=1u<<bu;Y1{blk=Hl Xg}Ve!blk)einf.Zm{v,Hx[v],bitOf[W5[v],preq});}Z4&curL=lay[k&1];Z4&Jy=lay[!(k&1)];Jy.clear()Yz Wv:Tq){hkey[Wv]=Hn;hval[Wv]=-1;}Tq.clear()Yz si=0;si<Wp curL Yk;++si){Zh St&st=curL[si];Zj missM=K0 B7&~st.Vq;Zc nMiss=Qz(missM)+(Jx>=0?1:0)Zr nMiss>1)Zf ll Lj=forcedO[k];Zj mm=st.Vq,proj=0;Y5 mm Ya b=Xs(mm);mm&=mm-1;Lj+=O[C[k][b]]Y9 nb=nextBit[b]Zr nb>=0)proj|=1u<<nb;}for(Zh Z4&ei:einf Hk=ei.v;if(ei.ob>=0&&((st.Vq>>ei.ob)&1u)T2 nMiss==1 Y6 Jx>=0 Y6 v!=Jx)Zf}Vf ei.ob<0||!((missM>>ei.ob)&1u))Zf Ve(ei.preq&~st.Vq)!=0)Zf Zj nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Vj lk=st.X0>=0?(V3*sv(st.Pl V6(st.Pl):Bn;Za nv=st.Qx+lk-Zz*Za(Lj*Wt)*Xm;Zv Wl=((Zv)nm<<10)|(Zv)(v+1)Y9 h=Ji Wl*0x9e3779b97f4a7c15ULL)>>(64-20));Y5 hkey[h]!=Hn&&hkey[h]!=Wl)h=(h+1)&(HSIZE-1)Zr hkey[h]==Hn){hkey[h]=Wl;hval[h]=Wp Jy Yk;Tq.Zm h);Jy.Zm{nm,(X5)v,nv,si})Lx{Zc ix=hval[h]Zr nv>Jy[ix].Qx){Jy[ix].Qx=nv;Jy[ix].Qy=si;}}}Ve Jy.Xe)Zd{}Zr Jy Yk>MAX_ST){J8(Jy.Yl,Jy.Yl+MAX_ST,Jy.Qq,[](Zh St&a,Zh St&b){Zd a.Qx>b.Qx;});Jy.U6(MAX_ST);}Hc[W5.reserve(Jy Yk)Zi Z4&v:Jy)Hc[W5.emplace_back(v.X0,v.Qy);}Z4&fin=lay[N&1]Zr fin.Xe)Zd{}Y9 bi Q4 i=1;i<Wp fin Yk;++i)if(fin[i].Qx>fin[bi].Qx)bi=i;Z7>ord(N)Y9 ci=bi;V9=N;k>=1;--k){ord[k-1]=Hc[k][ci].Wz;ci=Hc[k][ci].Xv;Pc ord;}Vj Zz=V2;Zb it=0;it<5 Be;++it Cp));Z4 p=Q6=V1 Vj prevBest=U8;Li,0.5*(V2+Zz));Vf it>=1&&fabs(U8-prevBest)<Wj)Xg}}Zc main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;X9 TL=atof(envs("ROUTE_TL","4.75"));RNG Vb(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);readAll();N Pk;L0=Xt;B=Xt;Qv.U6(N);O.U6(N);L8.U6(N);POUT.U6(N);Bm=0;Vw){Qv[i]=readReal();O[i]=Xt;L8[i]=Xt;POUT[i]=Xt;Bm+=Qv[i];C3+=L8[i]*L0+O[i]*POUT[i];}SR.assign(Zq)N*N,0)P0]=Y0 Cc,100000u)P0]|=Y0 Cc,1000u)<<17;Zc M Pk;K4.W3,{});V7.W3,{})Yz e=0;e<M;e++Q0 Pk-1,v Pk-1;K4[u].K1;Vz.Zm u);}lo.U6(N);hi.U6(N);Vw){lo[i]Pk-1;hi[i]Pk-1;}U=Bm+100.0*(Hq);Xm=V2/Lc)B;Pe;Vw)Ck}Vj maxRowS Q4 Ui<N;a++Qi m Q4 Hz<N;b++)m=Xj m,sv(Qs);maxRowS+=m;}Td=Xj V2,Bm+0.7*maxRowS);toll=.15;slotPrices();K9(V2/Td);U0;Cv>Q8;Z7>edf=Kz[](Zc,W7 Vs(v);}Lr edf.Xe||!X4(edf)){V5 none(N,0);edf.clear();edfFrom(none,0,&edf);}Pm"edf",edf}Lr N>1)Pm"sidney",Q7(sidneyOrder(Y0 TL*0.14,Zo+0.55)))}Lr N>1)Pm"nn",Kz[](Zc X0,W7 X0<0?1e-9*Vs(v):wEdge(Pl;})})Vj Qu=Pg(N>1&&N<=600)Pm"cc",Q7(cycleCoverPath(Qu))}Lr N>10)jointSeeds(Q8,Vb,TL*0.13);Zp Qa;Yt have=Zs Za bestSeedF
=-Z8;ll Wh=numeric_limits<ll>::Xj)Zi Z4&[name,p]:Q8 Y6!X4(p))Zf ll c=V1 Vj f=scoreF(p);Yt better=!have||(c<=B&&(Wh>B||f>bestSeedF))||(c>B&&Wh>B&&c<Wh)Zr better){Qa.W1 p);have=Hl bestSeedF=f;Wh=c;}Ve!have Y6!X4(edf))Zd 1;Qa.W1 edf);}Yx(Qa);Yt exact=N<=10&&smallSearch(Qa,TL*0.8)Zr N>=2&&!exact){exactBudget(Qa)Zr N<=15)exactBitmaskDP(Bg 0.30,Zo+0.6));Y1 exactWindowDP(Bg 0.25,Zo+0.45)Lr Qa.Xa>B){Hj(Qa,Vb,7,1,1e10,TL*0.2)Yz Jr=0;Jr<8&&Qa.Xa>B&&Zo<TL*0.18;++Jr)mergeChains(Qa,Vb,0,N,1e6)Yz restart=0;Qa.Xa>B&&Zo<TL*0.96;++restart){Zp Tr=Qa;if(restart%3==1){Zh Z4&p=Q8[Zu(Q8 Yk)].Xv;if(X4(p))Tr.W1 p);}budgetPhase(Tr,Vb,Y0 TL*0.96,Zo+TL*0.065)Lr Tr.Xa<Qa.Xa)Qa=Lw(Tr)Zr Qa.Xa>B)Hj(Qa,Vb,7,1+Zu(5),1e10,TL*0.96);}}Yx(Qa);{Zc mobility=0;U4)mobility+=hi[i]-lo[i]Vj cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;anneal(Qa,Vb,TL*(N<50?.962:cutoff),.7);Qa=Ue?Qa:Kn;if(N>=50&&!Ue Qi tm=Zo Zr Hs)net.solve(Bg.945,tm+TL*0.05));buildNetEdges()Vj preBF=U8;Ze Band w;w.apply(Qa,Vb,TL*.98)Zr Hs&&U8>preBF+Wj&&Zo<TL*.990){Qa=Kn;net.solve(Bg.992,Zo+TL*0.015),Ts,Hs-960));}}}Zp s=Ue?Qa:Kn;polish(s,TL*0.994)Zr!Ue&&Zo<TL){s=Kn;polish(s,TL);}}Q1&out=Ue?Qa.p:Kn.p;string buf Qk){buf+=to_string(out[Bo?Hq-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;}
