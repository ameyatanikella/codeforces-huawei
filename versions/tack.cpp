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
#define Ye s.pos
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
#define Y0 else
#define Y1 ){if(
#define Y2 min(
#define Y3 precedenceBlock(s
#define Y4 recent
#define Y5 while(
#define Y6 (Zc a,Zc b
#define Y7 prefix
#define Y8 sizeof(Zc)
#define Y9 break;
#define Xa ;Zc
#define Xb cost
#define Xc weight
#define Xd distance
#define Xe IN[IP]>='0'&&IN[IP]<='9')
#define Xf empty()
#define Xg right
#define Xh Zb j=0;j
#define Xi Ya a=m.a,b=m.b,c
#define Xj max(
#define Xk impossible
#define Xl 524287)
#define Xm INV_B
#define Xn __builtin_ctzll
#define Xo value
#define Xp side
#define Xq diff
#define Xr fraction
#define Xs mainPass
#define Xt __builtin_ctz
#define Xu readInt()
#define Xv )Zf Zc
#define Xw second
#define Xx m.type
#define Xy start
#define Xz front
#define X0 last
#define X1 left
#define X2 Z3[k]
#define X3 validOrder
#define X4 int16_t
#define X5 preferred
#define X6 forbidden
#define X7 RNG&rng
#define X8 Zh Za
#define X9 }if(
#define Va rng.Ys()
#define Vb rng
#define Vc total
#define Vd iters
#define Ve Y0 if(
#define Vf 131071)
#define Vg scale
#define Vh Ze Za
#define Vi ;Za
#define Vj Ze Zc
#define Vk &65535
#define Vl delta
#define Vm netEdgeTotal
#define Vn hi[v]
#define Vo [&](Zc
#define Vp applyMove(s,m)
#define Vq mask
#define Vr >>17)
#define Vs smithRatio
#define Vt before
#define Vu lo[v]
#define Vv PIN[v]
#define Vw Z9<N;i++
#define Vx Zb Z5
#define Vy Ye[v]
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
#define Ue BEST.p.Xf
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
#define Uv .001+38*Y2.01,Yh)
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
#define W4 Zn::Xd
#define W5 k+1]
#define W6 s,m)
#define W7 Zc v){Zd
#define W8 i][j]
#define W9 Xb+=m.dC;s.Gi+=m.Up)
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
#define Q6 solveLinear(V3,Zz)Zr p.Xf)Y9 ll c
#define Q7 repairToward
#define Q8 seeds
#define Q9 PREFN
#define Ja alpha
#define Jb prior
#define Jc feasibleMove
#define Jd from
#define Je shift
#define Jf dueOrder
#define Jg layer
#define Jh selected
#define Ji m.dGi
#define Jj Zc((
#define Jk m.dEi
#define Jl m.b
#define Jm Yz Z5++v
#define Jn )Zh{Zd
#define Jo u,v)
#define Jp need[v]
#define Jq solveLinear=[&](Za V3,Za Zz)->Z7
#define Jr gap
#define Js >>19)
#define Jt alternatives(s);U0;initQ(Zt);Ux
#define Ju pass
#define Jv edgeScale
#define Jw coin
#define Jx span
#define Jy available
#define Jz mustFresh
#define J0 nxtL
#define J1 Y6){Zd
#define J2 Z3.data()
#define J3 s,Vb,m
#define J4 Zo>=Z0)Zd
#define J5 refreshValues(s);refreshBad(s)
#define J6 v=0;Y5 Xe v=v*10
#define J7 x=Z3[p1],y=Z3[p2
#define J8 Yg Xi=m.j,d=Ub+1
#define J9 bestV
#define Ka nth_element
#define Kb short
#define Kc netEdgeFreq
#define Kd netStrength
#define Ke job
#define Kf Ze Z7
#define Kg Ze Yt
#define Kh Vx++v
#define Ki lo[u]
#define Kj r.Ys()
#define Kk Zi Zw i=0;i
#define Kl ;Zh Zj M=0x1FFFFu;Ji=Jj n1&M)
#define Km 56&15)<activeP&&na)u=active[(
#define Kn .001
#define Ko BEST
#define Kp Mask
#define Kq m.dC
#define Kr p[k]
#define Ks O[v]
#define Kt Ye[u]
#define Ku y==x||y==x+1)Yb
#define Kv changed
#define Kw .000002
#define Kx ranking
#define Ky choices
#define Kz scheduleBy(
#define K0 (Zj)
#define K1 Zm v)
#define K2 Zk,Zn&w
#define K3 Zz=Y2 1e6,Zz*2.5+0.5);Ve Zz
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
#define Ht Xs&&Zt
#define Hu Qw.Vc
#define Hv N;++k
#define Hw crossed[u]
#define Hx bitOf[k]
#define Hy pair<Zc,Zc
#define Hz b=0;b
#define H0 temp+(b-a)
#define H1 Ya p1=Ud,p2=Ub
#define H2 Ug m Zr!propose(J3)Uh d=Uj
#define H3 Za)Gi*0.001;E=(Za)Ei*0.001
#define H4 ;Jk=Jj n1 Vr+(n2 Vr+(n3 Vr
#define H5 Jk+=Jj t Vr+(z Vr)-Jj l Vr
#define H6 Wm>=0?Wm:coins[Va&4095]/U9
#define H7 >>16
#define H8 (branch?Xw:Z1)
#define H9 Zh Yg Xi=Ub,lenA=b-a,lenB
#define La seen
#define Lb ==0
#define Lc (Za
#define Ld ;}Y0
#define Le ){Z4
#define Lf s.Xb
#define Lg ]Zr v<0)Yb
#define Lh Yv,RNG&r,Ug&m
#define Li ;Zj e=Zl[x][y]
#define Lj Uo Zr c>B)K3>V2)Zz=Xj V2
#define Lk ctx
#define Ll ANC_W
#define Lm indeg
#define Ln place
#define Lo fresh
#define Lp merit
#define Lq extension
#define Lr chainStep
#define Ls )Zr
#define Lt Z6 Za
#define Lu Yb Zc
#define Lv dest]
#define Lw Zg<Za
#define Lx std::move
#define Ly refresh(s
#define Lz Z3.Yl
#define L1 Zz,Zy
#define L2 tableQ[u]
#define L3 [i])
#define L4 Vo i,Zc j
#define L5 -Jj o1 Vr+(o2 Vr+(o3 Vr
#define L6 Zr t>Z0)Y9 Za Ul=(t-Xy)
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
#define Tw Zc(L8 L3,X4(lo L3,X4(hi L3
#define Tx Jl-Ud,y=Tv-Jl,t Yi Zr x
#define Ty tax[Wi
#define Tz .002*rv
#define T1 minv[j]
#define T2 )Zf if(
#define T3 invQ[v]
#define T4 a<0||b
#define T5 Ud=a;Jl
#define T6 Us[1]Qh
#define T7 w[Zq)a*n+nxt
#define T8 Ya L7[j]+sh));mx=Xj mx
#define T9 V4 W0=1<<N;Zg<ll>Lk(W0
#define Ba rev
#define Bb bid
#define Bc ++Ya
#define Bd -Yn
#define Be i+1
#define Bf &&Zo<Z0
#define Bg (1<<v)
#define Bh Qa,Y2 TL*
#define Bi BADA[U1(Wx)]
#define Bj p+x,Y8*y)
#define Bk s.Qb(Ud,Ub);
#define Bl SR[Zq)a*N+b]
#define Bm Ji+=Jj t&Vf+(z&Vf)-Jj
#define Bn Qsum
#define Bo 0.0
#define Bp mirrored
#define Bq canBeAdj
#define Br priority
#define Bs incoming
#define Bt smithWithin
#define Bu PREF
#define Bv base
#define Bw copy
#define Bx cheapest
#define By crossVal
#define Bz shock
#define B1 scal
#define B2 timeoutR
#define B3 bound
#define B4 ratio
#define B5 __builtin_popcountll
#define B6 begin
#define B7 earliest
#define B8 bestLast
#define B9 mustBitMask
#define Ca }Yc
#define Cb Zb v
#define Cc -Yw
#define Cd Yi Yi
#define Ce readMilli()
#define Cf indexRows()
#define Cg Yv,X7
#define Ch -1;Za
#define Ci BESTV[a]
#define Cj Yz m=1;m
#define Ck (e&Xl*Kn*Yh
#define Cl w=0;w<W;w++
#define Cm data0[i]={Zc(O L3,Tw
#define Cn i=Hq;i>=0;i--Q0=topo
#define Co Kk<q Yk;i++)for(Z4&e
#define Cp t,Y8*x)Ld{Qt(t,Bj Q2
#define Cq j++T8,w);sum+=w*Xc[j
#define Cr Qi V3=V0(Ue?s.G:Ko.G
#define Cs add
#define Ct ans
#define Cu skipWs()
#define Cv &&Qr>=4
#define Cw (Vd&8191)Lb
#define Cx Zg<pair<string,Z7>>
#define Cy ++Ju){U4 Qi Z1=-1e6
#define Cz e.cap>Wj&&lvl[e.to]
#define C0 Jm)Zb u:Vz)Jp|=1<<u
#define C1 Jj o1&M)+(o2&M)+(o3
#define C2 [i]-res[j]:Xc[W8-Bb
#define C3 Yb Xx=2;T5=b;Ub=d-1
#define C4 ;Bm l&Vf+(h&Vf);H5+
#define C5 anchorCost
#define C6 pool
#define C7 seed
#define C8 bias
#define C9 estimateT0
#define Pa backup
#define Pb center
#define Pc counts
#define Pd }Zd
#define Pe Zc k
#define Pf ;X9
#define Pg propagateWindows()
#define Ph 0;Zc
#define Pi 0;if
#define Pj };Yr
#define Pk 1;if
#define Pl w.Y7
#define Pm =Wp Xu
#define Pn X0,v)
#define Po Q8.Zm{
#define Pp t-1]
#define Pq Uw-1]
#define Pr w.Vl(s
#define Ps (k<64?a:b)
#define Pt ready.push({Vn,v})
#define Pu *Xm,-0.5*Vg,2.0*Vg
#define Pv Yz Xp=0;Xp<2;Xp Bc
#define Pw J1(T4<0)?Bo:Lc)(Bl
#define Px Y1!(k&3)&&Zo>Tl)Y9
#define Py V9=Hq;k>=0;--k){Kr
#define Pz p=J2+Ud,x=Tx<y){Qt
#define P0 x=Ju%2?Bb[i]:res[i
#define P1 ;Zj l=sr(x,v),h=sr
#define P3 ,z=sr(y,v)C4(h Vr)
#define P4 Kk<Zq)N*N;i++)SR[i
Yr RNG{Zv s;explicit RNG(Zv x):s(x?x:88172645463325252ULL){}Zv Ys(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Za uni(){Zd(Ys()>>11)*(V2/9007199254740992.0)Wr Z2(Zc n){Zd Wp(((Ys()W2*(Zv)K0 n)W2;}};Ze Zh char*envs(Zh char*k,Zh char*d){Zh char*v=getenv(k);Zd v?v:d;}Ze V5 IN;Ze Zw IP=0;Yc readAll(){IN.U6(1<<22);Zw Wu=0 Zi;;Y1 Wu==IN Yk)IN.U6(IN Yk*2);Zw r=fread(IN.data()+Wu,1,IN Yk-Wu,stdin)Zr r==0)Y9 Wu+=r;}IN.U6(Wu);IN.Zm 0);Ca Cu{Y5 IN[IP]&&(U2' '||U2'\n'||U2'\r'||U2'\t'||U2'\v'||U2'\f'))IP++;}Ze ll Xu{Cu;ll J6+Uk;Zd v;}Ze Zj Ce{Cu;Zj J6+K0 Uk;v*=1000;if(U2'.'){IP++;Zj Vg=100;Y5 Xe{v+=Vg*K0 Uk;Vg/=10;}Pd v;}Vh readReal(){Cu Vi J6+Uk Zr U2'.'){IP++Vi f=0.1;Y5 Xe{v+=Uk*f;f*=0.1;}Pd v;}Vj N;Ze ll L0,B;Ze Lw>Qv;Ze Zg<ll>O,L8,POUT;Ze Zg<Zj>SR;Ze Zg<Z7>>K4,V7;Kf>lo,hi;Vh Bn,U;Z6 Zj sr J1(T4<0)?0u:Bl;}Lt sv Pw&0x1FFFFu)*0.001;}Lt rv Pw Vr*0.001;}Lt logq(Za G){Zd U==0?Bo:log(Xj Bn+G,Wj));}Vh Xm=V2;Lt dlogqFast(Za G,Za invQG,Za dG Y1 U==0)Zd Bo;if(invQG>V2||Bn+G+dG<V2)Zd Tt+dG)-Tt)Vi x=dG*invQG;if(x>=0.05||x<=-0.05)Zd Tt+dG)-Tt);Zd x*(V2-x*(0.5-x*(V2/3.0-x*0.25)));}Lt fastAccept(Za z Qi zc=z>-20.0?z:-20.0;zc=zc<Bo?zc:Bo;int32_t U7=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Qt(&r,&U7,sizeof r)Vi v=z>-20.0?Lc)r:Bo;Zd z>=Bo?V2:v;}Kg Bp;Ze ll C5;Ze ll fullCost(Q1&p){ll Lk=0,c=C5;Zb a:p){c+=L8[a]*Lk;Lk+=O[a];Pd c;Ca fullGEi(Q1&p,ll&Gi,ll&Ei){Gi=Ei=0;Yj+1<N;k++){Zj v=SR[Zq)Kr*N+p[W5];Gi+=v&0x1FFFFu;Ei+=v>>17;}Ca fullGE(Q1&p,Za&G,Za&E){ll Gi,Ei;fullGEi(p,Gi,Ei);G=(H3;}Vh scoreF(Q1&p Qi G,E;fullGE(p,G,E);Zd Tt)-Lc)V1/Lc)B-0.002*E;}Kg X3(Q1&p Y1(Zc)p Yk!=N)Yb Z7>Wv(N,-1)Qk Y1 Kr<0||Kr>=N||Wv[Kr]!=-1)Yb Wv[Kr]=k;}Yd{if(Wv[u]<Ki||Wv[u]>Qp)Yb Zb U3)if(Wv[u]>=Wv[v])Yb}Yq}Yr Data{Zc o,p;X4 e,l;};Ze Data data0 Yi;Kf>topo;Vj Ll=0;Ze Zg<Zv>L9,Ta;Wo isAnc J1(L9[Zq)a*Ll+(b>>6)]>>(b&63))&1ULL;}Wo hasInter Y6){Zh Zv*da=&Ta[Zq)a*Ll],*ab=&L9[Zq)b*Ll]Yz w=0;w<Ll;++w)if(da[w]&ab[w])Yq Yb}Wo Bq J1 a!=b&&!isAnc(Qs&&Xj lo[a]+1,lo[b])<=Y2 hi[a]+1,hi[b])&&!hasInter(Qs;Ca Pg{Z7>Lm(N,0);Yd Zb U3)Lm[v]++;topo.clear();Z7>st;Yd if(!Lm[u])st.Zm u);Y5!st.Xf Q0=st.Hp;st.pop_back();topo.Zm u)Yz U3 Ho--Lm[v]Lb)st.K1 Wr W=(N+63)/64;Ll=W;Zg<Zv>desc(Zq)N*W,0),anc(Zq)N*W,0)Yz Cn[i]Yz U3){desc[Zq)u*W+v/64]|=Qg(v%64)Yz Cl)desc[Zq)u*W+w]|=desc[Zq)v*W+w];}}Vw Hk=topo[i]Yz u:Vz){anc[Zq)v*W+u/64]|=Qg(u%64)Yz Cl)anc[Zq)v*W+w]|=anc[Zq)u*W+w];}}L9=anc;Ta=desc;Z4 members=[&](Zh Zg<Zv>&bs,Zc u){Z7>out;Zb Cl){Zv x=bs[Zq)u*W+w];Y5 x Ya b=Xn(x);out.Zm w*64+b);x&=x-1;}Pd out;}Yz round=0;round<4;round++){Yt Kv=Zs Zb Cn[i];Z7>d=members(desc,u)Zr d.Xf)Zf Z7>hs;Cb:d)hs.Zm Vn);sort(hs.Yl,hs.Qq)Xa Z1=Qp Zi Zw k=0;k<hs Yk;k++)Z1=Y2 Z1,hs[k]-Wp(k+1)Ls Z1<Qp){Qp=Z1;Kv=Hl}}Vw Hk=topo[i];Z7>a=members(anc,v)Zr a.Xf)Zf Z7>ls;Zb u:a)ls.Zm Ki);sort(ls.rbegin(),ls.rend())Xa Z1=Vu Zi Zw k=0;k<ls Yk;k++)Z1=Xj Z1,ls[k]+Wp(k+1)Ls Z1>Vu){Vu=Z1;Kv=Hl}X9!Kv)Y9}}Kg edfFrom(Zh V5&Tb,Zc Xy,Z7>*out=nullptr){Z7>Lm(N,0);Yd if(!Tb[u])Zb U3)Lm[v]++;Zg<Z7>>bucket(N+1);priority_queue<Hy>,Zg<Hy>>,greater<Hy>>>ready;Z4 release=Vo v,Pe Y1 Vu<=k)Pt;Y0 bucket[Vu].K1;};Yd if(!Tb[u]&&Lm[u]Lb)release(u,Xy)Yz k=Xy;k<N;k++){Cb:bucket[k])Pt;bucket[k].clear(Ls ready.Xf)Yb Z4[h,v]=ready.top();ready.pop(Ls h<k)Yb if(out)out->K1 Yz w:K4[v]Ho--Lm[w]Lb)release(w,k+1);}Yq}Hr Priority,class OnPick>Kf>Tc(Priority Br,OnPick onPick){Z7>Bs(N),due(N),Wk;V5 Tb(N)Jm){Bs[v]=Vz Yk;++due[Vn];}Yj<Hv Ya Yu=0,cut=k Zi;cut<N;++cut){Yu+=due[cut]Zr Yu>=cut-k+1)Y9}Zc Z1=-
1,X0=k?Wk.Hp:Ch Xo=-Z8 Jm Y1 Tb[v]||Bs[v]||Vu>k||Vn>cut||Vn<k Uh x=Br(Pn Zr x>Xo){Z1=v;Xo=x;}X9 Z1<0)Zd{};Wk.Zm Z1);Tb[Z1]=1;--due[hi[Z1]]Yz v:K4[Z1])--Bs[v];onPick(Z1);Pd Wk;}Kf>Kz Zh function<Za(Zc,Zc)>&Br){Zd Tc(Br,[]Wp{});}Kf>Q7(Q1&desired){Z7>Ql(N)Qk)Ql[desired[k]]=k;Zd Kz Vo,W7-Lc)Ql[v];});}Vh Td=V2;Lt wEdge J1 sv(Qs-0.002*Td*rv(Qs;}Vh Vs(W7 Ks==0?1e18:Lc)Vv/Lc)Ks;}Yr Dinic{Yr E{Zc to;Za cap;Zc Ba;};Zg<Zg<E>>g;Z7>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Yp Cs Y6,Za c){g[a].Zm{b,c,Wp g[b]Yk});g[b].Zm{a,0,Wp g[a]Yk-1});}Yt bfs(Zc s,Zc t){fill(lvl.Yl,lvl.Qq,-1);lvl[s]=0;Z7>q{s}Co:g[q[i]]Ho Cz<0){lvl[e.to]=lvl[q[i]]+1;q.Zm e.to);Pd lvl[t]>=0;}Za dfs(Zc v,Zc t,Za f Y1 v==t)Zd f;Zb&i=it[v];i<Wp g[v]Yk;i++){E&e=g[v][i]Zr Cz==lvl[v]+1 Qi d=dfs(e.to,t,Y2 f,e.cap)Ls d>Wj){e.cap-=d;g[e.to][e.Ba].cap+=d;Zd d;}}Pd 0;}Za K5(Zc s,Zc t Qi f=0;Y5 bfs(s,t)){fill(it.Yl,it.Qq,0);Y5 Za d=dfs(s,t,1e300))f+=d;Pd f;}V5 sourceSide(Zc s){V5 La(g Yk,0);Z7>q{s};La[s]=1 Co:g[q[i]]Ho e.cap>Wj&&!La[e.to]){La[e.to]=1;q.Zm e.to);Pd La;}};Kf>Bt(Zh V5&inSet){Z7>X1(N,0)Yz Z5 v++Ho inSet[v])Zb u:Vz)if(inSet[u])X1[v]++;priority_queue<pair<Za,Zc>>pq;Vx v++Ho inSet[v]&&!X1[v])pq.push({Vs(v),-v});Z7>out;Y5!pq.Xf Hk=-pq.top().Xw;pq.pop();out.K1 Yz w:K4[v]Ho inSet[w]&&--X1[w]Lb)pq.push({Vs(w),-w});Pd out;}Kf>sidneyOrder(Hm){V5 rem(N,1)Xa K6=N;Z7>out;Y5 K6>0 Bf){Z7>avail;U5){Yt ok=Hl Zb u:Vz)if(rem[u]){ok=Zs Y9}if(ok)avail.K1 Wr zero=-1;Cb:avail)if(Ks==0){zero=v;Y9}if(zero>=0){out.Zm zero);rem[zero]=0;K6--;Zf}Zc J9=avail[0]Yz v:avail)if(Vs(v)>Vs(J9))J9=v;V5 A(N,0);A[J9]=1;Za K7=Vs(J9),Vg=1;U5)Vg+=Vv+K7*Ks Yz iter=0;iter<40;iter Bc s=N,t=N+1;Dinic d(N+2)Vi Wv=0;U5 Qi w=Vv-K7*Ks Zr w>0){d.Cs(s,v,w);Wv+=w;}Ve w<0)d.Cs(v,t,-w)Yz u:Vz)if(rem[u])d.Cs(v,u,1e300);}Za f=d.K5(s,t)Zr Wv-f<=1e-9*Vg)Y9 V5 Xp=d.sourceSide(s),C(N,0)Vi sp=0,so=Ph cnt=0;U5&&Xp[v]){C[v]=1;sp+=Vv;so+=Ks;cnt++Pf!cnt||so<=0)Y9 Za nl=sp/so;if(nl<=K7*(1+Wj))Y9 K7=nl;A=C;}Z7>part=Bt(A)Yz v:part){out.K1;rem[v]=0;K6--;}X9 K6>0)Cb:Bt(rem))out.K1;Zd out;Ca jointSeeds(Cx>&Q8,X7,Hm){Zg<ll>extra(N*N),initial(N);Yo++u)Kh){ll inversion=Xj 0LL,Ks*L8[u]-O[u]*Vv);extra[u*N+v]=inversion;initial[v]+=inversion;}X8 prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zi Za Zz:prices Y1 Zo>Z0)Y9 Z4 loss=initial;Z4 Xo=Vo X0,W7 wEdge(Pn/Td-Zz*Za(loss[v])/B+0.04*Qj/N;};Z4 picked=Vo u){Kh)loss[v]-=extra[u*N+v];};Z4 Wk=Tc(Xo,picked)Zr X3(Wk))Po"joint",Lx(Wk)});}}Kf>assignment(Zh Lw>&w,Zc n,Za sign){X8 INF=Z8;Lw>u(n+1,0),v(n+1,0),minv(n+1);Z7>p(n+1,0),way(n+1,0);V5 used(n+1)Yz i=1;i<=n;i++){p[0]=i;Zc j0=0;fill(minv.Yl,minv.Qq,INF);fill(used.Yl,used.Qq,0);do{used[j0]=1;Zc i0=p[j0],j1=Tu Vl=INF;X8*Qm=&w[Zq)(i0-1)*n]Yz j=1;j<=n;j++Ho!used[j]Qi Qa=sign*Qm[j-1]-u[i0]-v[j]Zr Qa<T1){T1=Qa;way[j]=j0;X9 T1<Vl){Vl=T1;j1=j;}}Xh<=n;j++Ho used[j]){u[p[j]]+=Vl;v[j]-=Vl Ld T1-=Vl;j0=j1;}Y5 p[j0]!=0);do{Zc j1=way[j0];p[j0]=p[j1];j0=j1;}Y5 j0);Pd p;}Kf>cycleCoverPath(Za&Qu Ya n=N+1;X8 FORBID=-1e7;Lw>w(Zq)n*n,FORBID)Uf a++)Zb Hz<N;b++Y1!Bq(Qs)Zf w[Zq)a*n+b]=wEdge(Qs;}Vx v++Y1 Vu==0)w[Zq)N*n+v]=Pi(Vn==Hq)w[Zq)v*n+N]=0;}Z4 p=assignment(w,n,-1);Z7>nxt(n)Yz j=1;j<=n;j++)nxt[p[j]-1]=j-1;Qu Q4 Ui<n;a++)Qu+=T7[a]];Z7>cyc(n,-1);Z4 label=[&](){fill(cyc.Yl,cyc.Qq,-1)Xa c Q4 s=0;s<n;s++Ho cyc[s]<0 Ya x=s;Y5 cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;Pd c;}Xa ncyc=label();Y5 ncyc>1 Qi Z1=-Z8;Zc ba=-1,bb=-1;Zb Ui<n;a++Qi wa=T7[a]]Yz b=a+1;b<n;b++Ho cyc[a]!=cyc[b]Qi g=T7[b]]+w[
Zq)b*n+nxt[a]]-wa-w[Zq)b*n+nxt[b]]Zr g>Z1){Z1=g;ba=a;bb=b;}}}Qn(nxt[ba],nxt[bb]);ncyc=label();}Z7>path;Zb x=nxt[N];x!=N;x=nxt[x])path.Zm x);Zd path;}Yr Zp{Z7>p,Wv;Zg<ll>PO,PP;ll Xb=0,Gi=0,Ei=Tu G=0,E=0,invQG=V2;Yp syncGE(){G=(H3;invQG=(Bn+G>=V2)?(V2/(Bn+G)):2.0;}Yp W1 Q1&perm){p=perm;Wv.W3,0);PO.W3+1,0);PP.W3+1,0);Qb(0,Hq);Xb=V1;fullGEi(p,Gi,Ei);syncGE();}Yp Qb(Zc a,Zc c){V9=a;k<=c;k++){Wv[Kr]=k;PO[W5=PO[k]+O[Kr];PP[W5=PP[k]+L8[Kr];}}Za F(Jn Tt)-Lc)Xb*Xm-0.002*E Wr at(Pe Jn(k<0||k>=N)?-1:Kr;}Pj Ug{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z6 Yp deltaBlock(Yv,Ug&m Xi=Ub;Zc pa=Un(a-1),x1=Z3[a],xb=Z3[b-1],y1=Z3[b],yc=Z3[c],nc=Un(c+1);Zj o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Kl+(n2&M)+(n3&M))-C1&M))H4)L5);ll OA=Uu,PA=Uy,OB=Yn[c+1]Bd[b],PB=Yw[c+1]Cc[b];Kq=OB*PA-OA*PB;}Wo precedenceBlock(H9=c-b+Pk(lenA<=lenB){Wq)Zb y:K4[X2]Ya q=Ye[y]Zr q>=b&&q<=c)Yb}}Y0{V9=b;k<=c;k++)Zb x:V7[X2]Ya q=Ye[x]Zr q>=a&&q<b)Yb}}Yq}Wo feasibleBlock(H9=c-b+1;Wq)if(k+lenB>hi[X2])Yb V9=b;k<=c;k++Ho k-lenA<lo[X2])Yb Zd Y3,m);}Z6 Yp applyBlock(Yg Ya*Pz(t,p,Y8*x)Q2,Bj;Qt(p+y,Cp+y,p,Y8*x);Qt(p,t,Y8*y);}Bk}Z6 Yp deltaSwap(Yv,Ug&m H1;Zc J7],a=Un(p1-1),b=Z3[p1+1],c=Z3[p2-1],d=Un(p2+1);Zj o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Kl+(n2&M)+(n3&M)+(n4&M))-C1&M)+(o4&M))H4+(n4 Vr)L5+(o4 Vr);ll OM=Yn[p2]Bd[p1+1],PM=Yw[p2]Cc[p1+1];Kq=(O[y]-O[x])*PM+O[y]*L8[x]+OM*L8[x]-O[x]*L8[y]-OM*L8[y];}Wo K8(Zh Yg H1,J7]Yz z:K4[x]Ya q=Ye[z]Zr q>p1&&q<=p2)Yb}Zb z:V7[y]Ya q=Ye[z]Zr q>=p1&&q<p2)Yb}Yq}Wo Te(Zh Yg H1,J7]Zr hi[x]<p2||lo[y]>p1)Yb Zd K8(W6;}Z6 Yp applySwap(Yg){Qn(Z3[Ud],Z3[Ub]);Bk}Z6 Zc pickDist(X7 Y1 N<=1)Zd 1;Zv r=Va;Zj hi32=K0(r W2,lo32=K0 r;Zc lim=(lo32<3435973837u)?Y2 Hq,12):(Hq);Zd 1+Wp(((Zv)hi32*K0 lim)W2;}Ze Zg<Z7>>X5;Kf>Bu,Q9;Vh res Yi,Bb Yi,Xc Cd,Ja,bPrice,Tf;Vj Ww;Vh tax Cd,toll;Ze ll prof Cd;Vj lowP Yi,highP Yi;Yc slotPrices(){Yf Ya l=0,n=0;ll a Yi Yz Z5 v++Ho u!=v Y1 isAnc(Jo||Vn<=Ki)++l;Ve!isAnc(v,u)&&Vu<Qp)a[n++]=Ks*L8[u]-O[u]*Vv;}sort(a,a+n);ll*p=prof[u];p[l]=0;Yj<n;++k)p[l+W5=p[l+k]+a[k]Xa x=lowP[u]=Xj l,Ki),y=highP[u]=Y2 l+n,Qp);ll Bv=*min_element(p+x,p+y+1)Yz k=x;k<=y;k++)Kr-=Bv;}Yd Vx v Bc l=Xj lowP[u],lowP[v]-1),r=Y2 highP[u],highP[v]-1)Zr l>r){Ty=1e5;Zf}Z4 f=Vo k){Zd prof[u][k]+prof[v][W5;};Y5 l<r Ya m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Y0 r=m;}Ty=Xm*f(l);}Ca K9(Za t){Ja=.72;bPrice=.55;Tf=.48;Ww=4;Yo++u)Kh)Xc[Wi=Bq(Jo?sv(Jo*t-Tz(Jo-toll*Ty:-1e9;Zb Ju=0;Ju<Ww;Cy,Xw=Z1;Xh<N;++j Qi q=Ju%2?Xc[j]C2[j]Zr q>Z1)Xw=Z1,Z1=q;Ve q>Xw)Xw=q;X9 Xw<-10)Xw=Z1<-10?0:Z1;Za&P0];x=.55*x+.45*(bPrice*Xw+(1-bPrice)*Z1);}}Ca alternatives(Yv){Zb Ju=0;Ju<2;Cy;Xh<N;++j Y1 Ye[Ju%2?i:j]==1+Ye[Ju%2?j:i]Uh q=Ju%2?Xc[j]C2[j];Z1=Xj q,Z1)Pf Z1<-10 Uh&P0];x=(x+Z1)*.5;}}Ca U0{X5.W3,{})Uf++a Le&Qm=X5[a]Yz Hz<N;++b)if(Bq(Qs)Qm.Zm b)Xa Yu=Y2 24,Zc(Qm Yk));partial_sort(Qm.Yl,Qm.Yl+Yu,Qm.Qq,Vo x,Zc y){Zd Xc[a][x]-Ja*Bb[x]>Xc[a][y]-Ja*Bb[y];});Qm.U6(Yu);}Bu.assign(Zq)N*24,0);Q9.W3,0)Uf++a){Q9[a]=Wp X5[a]Yk;Bw(X5[a].Yl,X5[a].Qq,Bu.Yl+Zq)a*24);}}Yr LinkHistory{Zc Ys Yi[16];Zx char C6 Yi[16][16],options Yi[16];Yp Cf{Vw)Xh<Yu;j Bc n=0;Yj<Yu;k++Ho Ys[i][k]>=0&&Ys[i][k]!=Ys[W8)C6[W8[n++]=k;options[W8=n;}}Zc alternative(Zc i,Zc j,Zx C7 Ya n=options[W8;Zd n?C6[W8[(C7*n)>>8]:j Wr Yu=0,slot=0;Yp save(Yv){U4)Ys[Uw]][slot]=Un(Be);slot=(slot+1)&15;Yu=Y2 Yu+1,16);Cf;}};Ze LinkHistory Y4;Vj V8 Yi,Uq Yi;Vj trust Yi,active Yi,na;Vj rare,activeP;
Vh conf,Jb;Yc updateCoalitions(Cg Y1 N<4)Zd;Vh ev Yi,tmp Yi;Z9+1<N;++i Ya a=Uw],b=Uw+1];ev[i]=sv(Qs*Yh V6(Qs Xa freq=0;Xh<Qr;j++)freq+=Y4.Ys[a][j]==b;trust[a]=freq;ev[i]+=conf*(Kn+40*Yh)*freq/16.;tmp[i]=ev[i];}na=0;trust[Z3.Hp]=0;Xh<N;j++Ho trust[j]<rare)active[na++]=j;Zc qidx=((Hq)*58)/100;Ka(tmp,tmp+qidx,tmp+(Hq))Vi thr=tmp[qidx]Xa Xy=0;U4 Y1 Be==N||ev[i]<thr||i-Xy+1>=16||!Zu(16)){V9=Xy;k<=i;++k){V8[X2]=i-k+1;Uq[X2]=k-Xy+1;}Xy=Be;}}}Vj BADA Yi,Wx=0;Vh BESTV Yi;Yc refreshBad(Yv){Ze pair<Za,Zc>Wl Yi;Zc n=0;Yj+1<Hv Ya a=X2,b=Z3[W5 Vi v=sv(Qs*Yh V6(Qs;Wl[n++]={v-Xj v,Ci)-Tf*Bb[b],a};}Wx=Xj 1,Y2 n,N/10));Ka(Wl,Wl+Wx-1,Wl+n);Z9<Wx;++i)BADA[i]=Wl[i].Xw;}Kg propose(Cg,Ug&m,Zx Zt=0){Zv r0=Va;Zj b0=K0(r0 W2,b1=K0 r0;if(N>=5&&b0<(Zt?3650722201u:2018634629u)Ya x=Wp(((Zv)b1*K0 N)W2,y;{V4 xb=Ye[BADA[((b1 H7)*K0 Wx)H7]],msk=-Wp((Wx!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}V4 px=Z3[x];Zh Zj cs=Y2 Zt?Zt:24u,K0 Q9[px]);Zv r1=Va Xa prefDir=Pi(Zt Cv&&(r1 W2<1073741824u Hk=Y4.Ys[px][Zu(Qr)Lg y=Vy;}Ve!cs||K0(r1 W2<687194767u)y=Wp(((Zv)K0 r1*K0 N)W2;Y0{Zj k1=1u+K0(((Zv)K0 r1*cs)W2 Xa entry=Bu[Zq)px*24+Zu(Wp k1)];y=Ye[entry&0xFFFF];prefDir=entry H7;X9 Ku Zv r2=Va Xa glim=(Zt||K0(r2 W2<2576980378u)?Y2 6,N):N;Zc Jr=1+Wp(((Zv)K0 r2*K0 glim)W2;Zh Yt lt=x<y;Yt sd=(r2&1ULL)!=Pi(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zr Zt&&((r2>>42)&7ULL)<3ULL Ya clen=sd?V8[Z3[y]]:Uq[px];Jr=clen Wr a1=sd?x+1:Ts,x-Jr+1),b1p=sd?y:x+1,c1=sd?Y2 Hq,y+Jr-1):y-1;Zc b2=sd?Y2 x,y+Jr):Xj y+1,x-Jr+1);Xx=0;Ud=lt?a1:y;Jl=lt?b1p:b2;Ub=lt?c1:x;Ws;Yq}if(N>=3&&b1<1073741824u Ya p1=Zu(N),d=1+pickDist(Vb),p2=p1+d;if(p2>=N)Yb Xx=1;Ud=p1;Ub=p2;Jl=-1;deltaSwap(W6;Yq}Zj rl=K0(Va W2 Xa Wu=1+(rl>=2362232013u)+(rl>=3435973837u)Zr rl>=3951369912u)Wu=4+Zu(5)Xa d=pickDist(Vb),i=Zu(N);Zh Yt fw=(Va&1ULL)!=0;Xx=0;Ud=fw?i:i-d;Jl=fw?i+Wu:i;Ub=fw?i+Wu+d-1:i+Wu-Pk(Ud<0||Jl<=Ud||Ub<Jl||Ub>=N)Yb Ws;Yq}Wo four(Cg,Ug&m,Zc Yy,Zc C8){Zv r=Va Xa x=Zu(N),y Zr(r&7)<2&&Wx)x=Ye[BADA[Zu(Wx)]]Xa u=Z3[x]Zr(r&24)&&Q9[u])y=Ye[Bu[24*u+Zu(1+Zu(Y2 12,Q9[u])))]Vk];Ve(r&32)Cv Ya Q3[Zu(Qr)Lg y=Vy Ld y=Zu(N)Zr Ku Zc a=Y2 x+1,y),c=Xj x+1,y)Xa p=1+Zu(Yy),q=1+Zu(Yy)Zr(r&192)Lb)p=V8[Z3[y]],q=Uq[u]Zr((r>>12)&15)<(Zx)C8)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q Ld b=a+p,d=c+q;if(T4>=c||d>N)C3;m.j=c;Z4 cross=L4 Ya x=Un(i-1),y=Un(j-1),v=Un(i),w=Un(j)P1(y,w),t=sr(x,w)P3;};cross(a,c);cross(b,d);Kq=(Yn[d]Bd[b])*(Yw[c]Cc[a])-(Yw[d]Cc[b])*(Yn[c]Bd[a]);Yq}Wo fourPrec(Zh J8;Wq)Cb:K4[X2]Ho Vy>=b&&Vy<d)Yb V9=c;k<d;k++)Cb:V7[X2]Ho Vy>=b&&Vy<c)Yb Yq}Wo fourFeas(Zh J8;Wq)if(k+d-b>hi[X2])Yb V9=c;k<d;k++Ho k+a-c<lo[X2])Lu step=d-c-(b-a)Zr step)V9=b;k<c;k++Ho k+step<lo[X2]||k+step>hi[X2])Yb Zd fourPrec(W6;Ca fourApply(J8;Zc temp Yi;Z4 p=J2;Bw(p+a,p+b,temp);Bw(p+c,p+d,H0)Q2+a+(d-c),p+b,(c-b)*Y8);Bw(temp,H0,p+d-(b-a));Bw(H0,H0+(d-c),p+a);s.Qb(a,d-1);}Wo Jc(Zh Yg){Zd Xx==2?fourFeas(W6:Xx==0?feasibleBlock(W6:Te(W6;}Z6 Yp applyMove(Yg Y1 Xx==2)fourApply(W6;Ve Xx==0)applyBlock(W6;Y0 applySwap(W6;s.W9;}Lt deltaF(Zh Yg,Zc phase,Za Zz=V2 Y1 phase==0)Zd-Lc)Kq*Xm;X8 v=dlogqFast(s.G,Yh,Lc)Ji*0.001)-Zz*Lc)Kq*Xm-Lc)Jk*2e-6;Zd(Lf+Kq>B&&Kq>0)?-Z8:v;}Vh C9(Cg,Zc phase Qi sum=Ph cnt Q4 it=0;it<4000&&cnt<600;it++){H2,phase)Zr d<0&&isfinite(d)){sum+=-d;cnt++;}Pd cnt?(sum/cnt)/0.9:1e-6;}Ze Zp Ko;Vh U8=-Z8;Yc Yx(Yv Y1 Lf>B)Zd;Za f=s.F(Ls f>U8){U8=f;Ko=s;}Ca budgetPhase(Zk,X7,Hm){Zp Bx=s;Za T0=C9(s,Vb,0),T=T0,U9=V2/T,Xy=Zo Zi long it=0;Lf>B;it++Y1(it&255)Lb Qi t=Zo L6/Xj 1e-9,Z0-Xy
);T=T0*pow(1e-4,Ul);U9=V2/T;}H2,0)Zr d<0&&Qj>=fastAccept(d*U9)T2!Jc(W6)Zf Vp Zr Lf<Bx.Xb)Bx=s;}s=Lx(Bx);}Yr Zn{Ze Ua X6=1000000;Yt Wa=Zs Zc Vc=0,Y7 Yi={},D Yi,Wb Yi;alignas(32)X4 LOK[528],HIK[528],Xc[528];Yp adjust(Yv){Yj<Hv Ya&w=Wb[X2];w=Um w+(D[k]?2:-1),4,20);}W1 s);Yj<Hv)Y7[W5=Y7[k]+D[k];Vc=Y7[N];}Vj Xd(Zc v,Pe){Zd Xj{0,Vu-k,k-Vn});}Yp refresh(Yv,Pe Hk=X2;LOK[k]=Vu-k;HIK[k]=k-Vn;Xc[k]=Wb[v];D[k]=Xc[k]*Xd(v,k);}Yp W1 Yv){Yj<Hv)Ly,k)Wr Vt(Zh Ug&m Jn Vc?Y7[Tv]-Y7[Ud]:0;}Hr Reject>Yt run(Zc Jd,Zc to,Zc sh,Zc&Xq,Reject&Wc)Zh{Zb j0=Jd;j0<=to;j0+=16 Ya mx=0,sum=Pi(j0+15<=to){Zb j=j0;j<j0+16;Cq];}}Y0{Zb j=j0;j<=to;Cq];}X9 mx>8)Yb Xq+=sum;if(Wc(Xq))Yb}Yq}Hr Reject>Zc Vl(Zh Yg,Zc Tg,Reject Wc)Zh{if(Wa)Zd 0;V4 a=Ud,b=Jl,c=Ub;if(Xx==2 Ya j=m.j,d=c+1,z=-Tg Zr!run(a,b-1,d-b,z,Wc)||!run(j,c,a-j,z,Wc)||!run(b,j-1,d-j-b+a,z,Wc))Zd X6;Zd z;X9 Xx Ya Uc[c],u=Xd(x,c),v=Xd(y,a)Zr Xj Jo>8)Zd X6;Zd Xc[a]*u+Xc[c]*v-D[a]-D[c]Wr Xq=-Tg;if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)Zd X6 Zr!run(a,b-1,c-b+1,Xq,Wc)||!run(b,c,a-b,Xq,Wc))Zd X6;Zd Xq;}Yp Th(Zh Yg,Zc Xq Y1 Wa)Zd;V4 was=Vc;Vc+=Xq;V4 a=Ud,c=Ub;if(Xx==1){Ly,a);Ly,c)Ld V9=a;k<=c;++k)Ly,k)Zr Vc){V9=was?a:0;k<=(was?c:Hq);++k)Y7[W5=Y7[k]+D[k]Zr was&&Xq)V9=c+2;k<=N;k++)Y7[k]+=Xq;}}};Vh rent;Ze X8 blend=0.253,alive=1.29,valuePrice=1.16;Ze X8 drop=2.4;Yc rerank(Yv,Zc u Ya i=Kt,Yu=Tu r=1./(Uv)Vi Wl[24],Vg=0.002+100.0*Yh;Zc*Qm=Bu.data()+24*u;Cb:X5[u]Ya j=Vy,p=Un(j-1)Vi join=sv(Jo*Yh V6(Jo,lost=sv(p,v)*Yh V6(p,v)Xa dv=W4(v,i+(i<j)),du=W4(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yn[j]Bd[Be],pm=Yw[j]Cc[Be];dCv=Ks*pm-Vv*om;dCu=om*L8[u]-pm*O[u]Ld{ll om1=Yn[Be]Bd[j+1],pm1=Yw[Be]Cc[j+1],om2=Yn[i]Bd[j],pm2=Yw[i]Cc[j];dCv=om1*Vv-pm1*Ks;dCu=O[u]*pm2-L8[u]*om2;}Za penV=Vg*Y2 0.5,0.06*dv)+Um 0.65*Za(dCv)Pu)Vi penU=Vg*Y2 0.5,0.06*du)+Um 0.65*Za(dCu)Pu)Xa entry=((penV<=penU?2:1)<<16)|v;Za forgone=p<0?0:lost-res[p]Vi Xo=join-rent*Ty-Tf*forgone-(1-Tf)*Bb[v]*Ja-Y2 penV,penU)-Vg*(0.25*abs(i-j)/N)Zr p>=0)Xo-=Jb*Vg*(trust[p]/16.0)Zr v==X5[u].Xz())Xo+=.35*Vg;Za z=join*r,reg=z-(Bb[v]+res[u])*r,di=abs(Be-j),fee=r*Ty Vi pu=dCu*(r*Xm),pv=dCv*(r*Xm)Vi Ln=Um Y2 pu+.1*du,pv+.1*dv),-1.,3.)Vi Qw=.29*Y2 8.,.2*Y2 du,dv))-.74*Y2 1.,.2*du)-.54*Y2 1.,.2*dv)Vi Lo=1.9*z+3.02*reg-1.16*Xj 0.,reg)-1.18*forgone*r-1.37*Y2 1.,fee);Lo+=Qw-.4*Y2 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X5[u].Xz());Lo-=alive*(p>=0?trust[p]/16.:0.);Lo-=valuePrice*(.39*Um pu,-1.,3.)+.25*Um pv,-1.,3.)-.24*Um Y2 pu,pv),-1.,2.)+.71*Ln+.51*Um Ln,0.,2.));Xo=(1.-blend)*Xo*(r*4.9)+blend*Lo-drop*(Be==j)Xa k=Yu++;Y5 k&&Wl[k-1]<Xo){Wl[k]=Wl[k-1];Qm[k]=Qm[k-1];--k;}Wl[k]=Xo;Qm[k]=entry;}}Vh initialExtraPrice(Yv Qi sum=Bo;Kh)sum+=abs(Za(Ks)*Yw[N]-Za(Vv)*Yn[N])*Xm;Zd Um 0.003*N/(sum+0.1),0.45,4.0);}Vj tableQ Yi[32],slotsQ[25][32];Ze Zj Zl Cd;Yc fillQ(Zc u,Zx sh Ya cs=Y2 sh,(Zx)Q9[u]);Z9<32;++i Ya h=slotsQ[cs][i];L2[i]=cs?Bu[u*24+h]:u;}Ca initQ(Zx sh){Z9<=N;i++)Zl[i][N]=Zl[N][i]=0;V9=1;k<=24;++k Qi prob=0,g=Ph j Q4 i=1;i<=k;++i)g+=V2/i;Z9<k;++i){prob+=g/k;g-=V2/(Be);Y5 j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Yo++u){fillQ(u,sh)Jm)Zl[Wi=(sr(Jo&Vf+((sr(Jo Vr<<19);}}Vj oldP=2,GAP=6,coalP=3;Wo quick(Cg,Ug&m){Zv r=Va Xa u=Jj Zv(Zj(r))*N)W2 Zr Zc(r>>Km(r H7 Vk)*na)H7];Ve(r&3)Lb&&Wx)u=BADA[((r H7 Vk)*Wx)H7]Xa id=0,x=Kt,e=L2[(r>>35)&31]Xa v=e Vk;if(Jj r>>47)&7)<oldP Cv){id=((r>>56)*Qr)>>8;Q3[id]Zr v<0||Un(x+1)==v){id=Y4.alternative(u,id,(r>>4)&255);Q3[id Lg}e=v Wr y=Vy Zr Ku Yt X1=x<y;Yt Xp=((e H7)&&((r>>40)&3))?Yt(e Vr:
Yt(r>>42&1)Xa Jr=1+Jj(r>>50 Vk)*GAP)>>14)Zr Jj r>>43)&7)<coalP)Jr=Xp?V8[v]:Uq[u];{if(Xp?(x+Zc(X1)<Vu-8||x+Zc(X1)>Vn+8):(y-Zc(X1)<Ki-8||y-Zc(X1)>Qp+8))Yb X9!(e H7)&&oldP>Zc(r>>47&7)Cv Ya ref=id;Jr=Pk(Xp){Y5 y+Jr<N&&Y4.Ys[Z3[y+Jr-1]][ref]==Z3[y+Jr])++Jr Ld{Y5 x>=Jr&&Y4.Ys[Z3[x-Jr]][ref]==Z3[x+1-Jr])++Jr;}}Zc z=Xp?y+Jr:x+1-Jr;Zc a=Ud=X1?Y2 x+1,Ts,z)):y;Zc b=Jl=X1?(Xp?y:x+1):Y2 x,Xj y+1,z))Xa c=X1?Xj y,Y2 N,z)):x+1;Ub=c-1;Zc i=a?Z3[a-1]:N,j=Z3[b-1],k=Z3[c-1],A=Z3[a],D=Z3[b],C=c==N?N:Z3[c];Zj g=Zl[i][D]+Zl[j][C]+Zl[k][A],h=Zl[i][A]+Zl[j][D]+Zl[k][C];Ji=Zc(g&Xl-Zc(h&Xl;Jk=Zc(g Js-Zc(h Js;Kq=(Yn[c]Bd[b])*(Uy)-(Yw[c]Cc[b])*(Uu);Yq}Vj crossed Yi[6],xc Yi,scan;Vh term,Jv;Ze X4 Lp Cd;Z6 Zc By(Yv,Zc a,Zc c Q0=Z3[a-1],v=Z3[c-1],Uc[c];Zd Lp[u][y]+Lp[v][x]-Lp[u][x]-Lp[v][y];Ca pairCuts(Yv,Zc u Ya a=Kt+1,n=0,k[6]Zr a<N)Zb z=0;z<Q9[u];z Bc b=Ye[Bu[24*u+z]Vk]Xa d=abs(b-a)Zr!b||d<2 Xv v=Z3[b-1],Uc[b]Xa A=W4(x,b)+W4(y,a)Xa B=W4(u,b-1)+W4(v,a-1)Xa g=By(s,Qs-Zc(term*28000*Lc(d)/N+.16*Y2 9,Y2 A,B)))Ls n>=6&&g<=k[5]Xv t=Y2 n,5);Y5 t&&k[Pp<g)k[t]=k[Pp,Hw[t]=Hw[Pp,--t;k[t]=g;Hw[t]=y;n=Y2 6,n+1);}xc[u]=n;}Wo braid(Lh,Zc Yy,Zc C8 Q0=U1(N),x=Kt+1 Zr!xc[u]||x>=N)Lu y=Ye[Hw[U1(1+U1(xc[u]))]]Zr x>y)Qn(x,y)Zr!x||x+1>=y)Lu a=0,b=0,c=0,d=Tu Z1=-1e99;Xh<scan;j++){Zv w=Kj Xa i=1+Jj(w W2*Yy)W2 Xa k=(w&15)<(Zx)C8?i:1+Jj(w>>8 Vk)*Yy)H7)Xa A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zr!A||A<0||B>=C||D>=N Xv f=w&16?By(s,A,C):By(s,B,D);ll Xb=(Yn[D]Bd[B])*(Yw[C]Cc[A])-(Yw[D]Cc[B])*(Yn[C]Bd[A])Vi q=f-Xb*Jv;if(q>Z1)Z1=q,a=A,b=B,c=C,d=D,Kq=Xb;X9!a)C3;m.j=c;Z4 Cs=L4 Ya x=Pq,y=Z3[j-1],v=Uw],w=Z3[j]P1(y,w),t=sr(x,w)P3;};Cs(a,c);Cs(b,d);Yq}Vh coins[4096];Vj multiK,nShift;Wo fan(Lh,Za U9,Za Zz,Za slack,Za&Wm){Zv a=Kj,b=Kj Xa u=Jj Zv(Zj(a))*N)W2 Zr Zc(a>>Km(a H7 Vk)*na)H7];Ve!(a&3)&&Wx)u=BADA[((a H7 Vk)*Wx)H7]Xa i=Kt+1,e=L2[a>>35&31],v=e Vk;if(Zc(a>>46&7)<oldP Cv){Q3[(a>>56)*Qr>>8 Lg e=v Wr j=Vy Zr i==j||i-1==j)Yb Yt Xp=e H7&&(a>>40&3)?Yt(e Vr:Yt(a>>42&1)Zr Xp?W4(v,i-(i>j))>8:W4(u,j-(i<=j))>8)Lu x=i==N?N:Uw],y=!j?N:Z3[j-1];ll q=Yn[j]Bd[i],p=Yw[j]Cc[i]Vi P=Xm*Zz*p,Q=Xm*Zz*q;Zc Jr=Zc(a>>43&7)<coalP?(Xp?V8[v]:Uq[u]):1+Jj(a>>50)*nShift)>>14)Xa mn=i<j?(Xp?j+1:0):j+1,mx=i<j?(Xp?N:i-1):i-Pk(mn>mx)Lu k=Xp?Y2 mx,j+Jr):Xj mn,i-Jr);Zj l=Zl[Wi,h=Zl[u][x]+Zl[y][v];X8 Vg=Yh*Kn;Za th=1/U9,Z1=Ph kept=-1;Zb t=0;t<multiK;t Bc w=k+(Xp?t:-t)Zr w>mx||w<mn)w=Xp?mn+t-1:mx-t+Pk(w<mn||w>mx)Y9 Zc o=w?Z3[w-1]:N,d=w<N?Z3[w]:N;Zj ge=l+Zl[y][d]+Zl[o][x],Tg=h+Zl[o][d]Xa dg=Zc(ge&Xl-Zc(Tg&Xl,dr=Zc(ge Js-Zc(Tg Js Vi Jw=coins[b&4095]*th;Za z=slack+dg*Vg-dr*2e-6-(Yn[w]Bd L3*P+(Yw[w]Cc L3*Q+Jw;if(z>Z1){Z1=z;Wm=Jw;kept=w;Ji=dg;Jk=dr;Y9}b>>=12;X9 kept<0)Yb k=kept;Ud=Y2{i,j,k});Ub=Xj{i,j,k})-1;Jl=i+j+k-Ud-Ub-1;Kq=(Yn[k]Bd L3*p-(Yw[k]Cc L3*q;Yq}Vj maxBlock,extendC;Kg lift(Yg,Zn&w,Za Jw,Ut,RNG&r Xi=Tv;Yt Xg=b-a<c-b;if(Y2 b-a,c-b)>4||c-a<3)Yb Zv keep[8]={};Z4&Qm=Xg?Ta:L9;Z4 Cs=Vo v Le*p=&Qm[Ll*v]Yz z=0;z<Ll;z++)keep[z]|=p[z];}Xa l=Xg?b:a,h=Xg?c:b;V9=Xg?a:b;k<(Xg?b:c);k++)Cs(X2)Xa p Yi,t Yi,n=0,f=0;Yt spread=extendC&&U1(16)<extendC;Zc Qo=-1;Zb d=0;d<h-l;d Bc k=Xg?l+d:h-d-1,x=X2;Yt force=keep[x>>6]>>(x&63)&1 Zr!force&&spread&&k==Qo){force=Hl Cs(x)Pf force Y1 n>=maxBlock)Yb t[n++]=x;if(spread&&((Xg?V8[x]:Uq[x])>1))Qo=k+(Xg?1:-1)Ld p[a+f++]=x;X9!n||!f)Yb if(Xg){Bw(Lz+a,Lz+b,p+a+f);Bw(t,t+n,p+c-n)Ld{Ti(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Bw(Lz+b,Lz+c,p+a+n)Wr dg=0,de=0,Vl=-w.Vt(m),u=Un(a-1),v=u;ll po=Yn[a],dc Q4
i=a;i<=c;i Bc x=i==c?Un(c):p[i],y=Un(i);Zj j=sr(u,x),k=sr(v,y);dg+=Zc(j&Vf-Zc(k&Vf;de+=Zc(j Vr-Zc(k Vr;u=x;v=y;if(i==c)Y9 Zc d=W4(x,i)Zr d>8)Yb Vl+=d*w.Wb[x];dc+=(po-Yn[Ye[x]])*L8[x];po+=O[x]Pf Lf+dc>B||dg*Kn*Yh-de*2e-6-Zz*dc*Xm+Jw<=Zy*Vl)Yb Bw(p+a,p+c,Lz+a);s.Qb(a,c-1);Lf+=dc;s.Gi+=dg;s.Ei+=de;s.syncGE();w.Th(s,m,Vl);Yq}Vh Bz[65536],therm,baseNoise;Vj lenG,keepG;Kg heatBath(Lh,Za U9,Ut,Za&Wm Ya a=(Wx&&U1(4)Lb)?(Ye[Bi]+1)%N:U1(N)Xa Wu=Y2 N-a,U1(16)<keepG?V8[Z3[a]]:1+U1(lenG))Xa b=a+Wu,Uc[b-1],lo0=0,hi0=N-Wu;Zb i=a;i<b;i++Q0=Uw];lo0=Xj lo0,Ki-i+a);hi0=Y2 hi0,Qp-i+a)Yz v:V7[u]Ho Vy<a)lo0=Xj lo0,Vy+1)Yz U3)if(Vy>=b)hi0=Y2 hi0,Vy-Wu)Pf lo0>hi0)Lu l=Un(a-1),h=Un(b);Z4 Xo=L4){Zj z=sr(i,j);Zd Zc(z&Vf*Yh*Kn-Zc(z Vr*2.e-6;}Vi Ja=Zz*Xm*(Uy),beta0=Zz*Xm*(Uu)Vi c0=Xo(l,x)+Xo(y,h)-Xo(l,h)-Ja*Yn[a]+beta0*Yw[a];Zx Vq=Kj Vk;Za T=therm/U9,ss=Ph Wv=Ch Z1=c0+T*baseNoise*Bz[Kj Vk]-Y2 2.e-3,Zy*8)Yz k=lo0;k<=hi0+Wu;k++Y1(k>=a&&k<=b)||(k<a?k:k-Wu)<lo0||(k<a?k:k-Wu)>hi0 Xv i=Un(k-1),j=Un(k)Vi z=Xo(i,x)+Xo(y,j)-Xo(i,j)-Ja*Yn[k]+beta0*Yw[k]Vi nx=Bz[(Vq+k)Vk]*T;if(z+nx>Z1)Z1=z+nx,Wv=k,ss=nx;X9 Wv<0)Yb Ud=Y2 a,Wv);Ub=Xj b,Wv)-1;Jl=Wv<a?a:b;Ws;Wm=Xj 0.,ss);Yq}Vj invK,invQ Yi[12],nr Yi;Yc Ux{Vx v Bc n=Tu Ql[12];Yd{if(Xc[Wi<-1e6 Uh x=Xc[Wi-Ja*res[u]Xa t=Y2 11,n)Zr n==12&&x<=Ql[11])Zf Y5 t&&x>Ql[Pp)Ql[t]=Ql[Pp,T3[t]=T3[Pp,t--;Ql[t]=x;T3[t]=u;n=Y2 12,n+1);}nr[v]=n;}}Vj layers;Vh Tj,Lq,recovery;Vh weightR,limitR,pruneR,B1;Ze array<ll,3>oldKey[24];Vj Qc;Vj tick,B2;Vh caution;Vj dead Cd;Vj nextK,stepK;Z6 Yp turn(K2,Zh Ug&m,Zc Xq Y1 w.Wa){Vp;Zd Wr*Pz(t,p,Y8*x)Q2,Bj;Qt(p+y,Cp+y,p,Y8*x);Qt(p,t,Y8*y)Wr was=w.Vc;w.Vc+=Xq;Zc Xy=was?Pl[Ud]:0;ll o=Yn[Ud],r=Yw[Ud]Yz k=Ud;k<=Ub;k++Hk=X2;Z4&z=data0[v];Vy=k;Yn[W5=o+=z.o;Yw[W5=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Xc[k]=w.Wb[v];w.D[k]=b*Ts,Xj l,h));Pl[W5=Xy+=w.D[k]Pf w.Vc Y1!was)fill(Pl+1,Pl+Ud+1,0)Zr!was)fill(Pl+Ub+2,Pl+N+1,Xy);Ve Xq)V9=Ub+2;k<=N;k++)Pl[k]+=Xq;}s.W9;}Kg Tk;Kg Lr(K2,Zh Ug&m,Za room,Ut,Zc Ww Y1 Ww==Qc)Tk=Zs Zc Tg=w.Vt(m);oldKey[Ww]={Lf,s.Gi,s.Ei};Z4 no=[]Wp{Yb}Xa v=Pr,m,Tg,no)Zr v==w.X6)Yb turn(s,w,m,v);room-=v*Zy;Zc cuts[3]={Ud,Ud+Tv-Jl,Tv}Xa g=Ch low=1e5;V9:cuts)if(k&&k<N Ya x=Z3[k-1],y=X2 Li Vi z=Ck-.002*((e Js*Kn)-res[x]-Bb[y]Zr z<low)g=k,low=z;X9 g>0 Q0=Z3[g-1],v=Z3[g]Xa limit=Y2 Q9[u],stepK)Xa n=Y2 invK,nr[v])Vi Z1=Ww?-Lq:0.,remain=Tu B3=Ww?-Lq-limitR*B1:0.;Za ceiling=Ww?pruneR*B1:0.;Ug more,Pa;Zc arg1=N,arg2=N;Zh Yt branch=Ww&&!Tk;Za Xw=Z1,Ha=0.;Zc Jx=limit+n;Zc trials=Jx?nextK:Ph z0=0,Wu=1;Zc a0=Z3[g-1],b0=Z3[g];Zj Tg=Zl[a0][b0]Yz t=0;t<trials;t+=2 Ya z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;Zc i=g,j=g;if(z<limit)j=Ye[Bu[u*24+z]Vk];Y0 i=Ye[T3[z-limit]]+1;Zc Jr=Wu Zr++z0==Jx)z0=0,++Wu;if(i==j||i==j+1 Xv a=Y2 i,j),b=Xj i,j)Xa xi=i==g?a0:Pq,yi=i==g?b0:i==N?N:Uw],xj=j==g?a0:j?Z3[j-1]:N,yj=j==g?b0:Z3[j];Zj one=Zl[xi][yj],two=Tg+(i==g?Zl[xj][yj]:Zl[xi][yi]);ll po=Yn[i],pp=Yw[i],O2=Yn[j]-po,P2=Yw[j]-pp;Zc k0=i>j?Xj a+1,b-Jr):Ts,a-Jr),k1=i>j?Y2 b-1,a+Jr):Y2 N,b+Jr)Pv k=Xp?k1:k0;if(Jr>1 Ya r=-1;Zb l=0;l<4;l++Y1 Xp Y1 yi==N||l>=nr[yi])Y9 r=Ye[invQ[yi][l]]+1 Ld{if(xj==N||l>=Q9[xj])Y9 r=Ye[Bu[24*xj+l]Vk]Pf(i>j?a<r&&r<b:r<a||r>b)&&abs(r-a)>1&&abs(r-b)>1){k=r;Y9}}X9 k==a||k==b||(Xp&&k==k0))Zf Ug h;Zc L=h.a=Y2 a,k),D=Xj b,k),C=h.b=a+b+k-L-D;h.c=D-Pk(L==Ud&&D-1==Ub&&C==cuts[1]T2!w.Wa&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8)Xv xk=k?Z3[k-1]:N,yk=k<N?X2:N;Zj A=one+Zl[xj][yk]+Zl[xk][yi],Z=two+Zl[xk][yk];h.dGi=Zc(A&Xl-Zc(Z&Xl;h.dEi=Zc
(A Js-Zc(Z Js;h.dC=(Yn[k]-po)*P2-(Yw[k]-pp)*O2;Za rem=room+h.dGi*Kn*Yh-Kw*h.dEi-h.dC*Zz*Xm;Zc d=w.Vt(h)Zr rem+Zy*d<=B3 Xv p=Pr,h,d,Vo z){Zd rem<=Zy*z+B3;}Ls p==w.X6||rem<=Zy*p+B3 Uh Qx=room+deltaF(s,h,1,Zz)Vi Hb=Qx-Zy*p;if(Hb<=B3)Zf array<ll,3>Wl{Lf+h.dC,s.Gi+h.dGi,s.Ei+h.dEi}Xa ix=Ww;Y5 ix<=Qc&&oldKey[ix]!=Wl)ix++Zr ix<=Qc T2 Hb>0 Y1!Y3,h))Zf turn(s,w,h,p);Yq}{Z4 weak=Vo x,Zc y Y1 x==N||y==N)Zd 0.;Za q=res[x]+Bb[y]Li;Zd q-Ck+.002*((e Js*Kn);}Vi opt=Xj{weak(xi,yj),weak(xj,yk),weak(xk,yi)});Hb+=Y2 ceiling,weightR*opt)Zr Hb<=H8 Xv x=Z3[L],y=Z3[D-1]Zr tick-dead[x][y]<B2)Hb-=caution*B1;if(Hb<=H8||!Y3,h)T2 Hb>Z1 Y1 branch)Pa=more,Xw=Z1,Ha=remain;Z1=Hb;more=h;remain=Qx;arg1=x;arg2=y;}Ve h.a!=more.a||h.b!=more.b||h.c!=more.c){Pa=h;Xw=Hb;Ha=Qx;}B3=Xj B3,H8-ceiling);}}X9 more.b Y1 Lr(s,w,more,remain,L1,Ww-1))Yq dead[arg1][arg2]=tick;if(Pa.b&&!Tk){Tk=Hl if(Lr(s,w,Pa,Ha,L1,Ww-1))Yq}}}Ug inv;inv.a=Ud;inv.c=Ub;inv.b=cuts[1];inv.dC=-Kq;inv.dGi=-Ji;inv.dEi=-Jk;turn(s,w,inv,-v);Yb}Yr Survival{Zc La=0,n Yi,X0 Yi;Yp Th(Yv){++La Qk Q0=X2,v=Un(k+1)Zr n[u]&&X0[u]==v)n[u]++;Y0 n[u]=1,X0[u]=v;}}Za strength Y6 Jn n[a]&&X0[a]==b?Y2 1.,Za(n[a])/Xj La,1)):0.;}}Wd;Yr Trellis{using U64=Zv;Ze Ua M=3841,H=8192,K=12288,J=4096;Yr Arc{Kb v,Qo;Pj Front{Zc tail,Ys;Za score;Pj Set{U64 Wl;Zc head;ll We;U64 sig;Pj Map{Set Wy[M+1]Xa Yu=Ph Qm[H]={};X4 Wz[4][J],Ys[4][M+1];Yp W1){Yu=0;memset(Qm,0,sizeof(Qm));memset(Wz,0,sizeof Wz)Wr slot(U64 x){Zx g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Y5 Qm[g]&&Wy[Qm[g]].Wl!=x)g=(g+1)&(H-1);Zd g Wr Cs(U64 x,U64 sig=0 Ya&i=Qm[slot(x)]Zr!i){i=++Yu;Wy[i]={x,-1,0,sig}Yz Hz<4;b++Le&w=Wz[b][(sig>>(b*12))&(J-1)];Ys[b][i]=w;w=i;}Pd i;}}tables[2];Front line[2][K];Arc choice Yi[K];X4 p[M]Yi;U64 Wl[512],U7[M],tag Yi,Hc[M]Xa n=Ph W0=3840;Za Xy=0.283,Ys=Xy;Trellis(){RNG r(93979)Yz z=0;z<512;z++){Wl[z]=(Kj&~511ull)|z;if(z<505)tag[z]=Kj&~(U64(J-1)<<((z&3)*12));}}Yp save(Yv,Za Ul Y1 Ul<Ys||n>=W0||n>=M-1)Zd;copy_n(J2,N,p[n++]);Ys+=(.985-Xy)/W0;}Yp solve(Zk,Za Tl,Zc Wf=0,Za Zz=1.){copy_n(J2,N,p[n])Xa r=n+1-Wf;Wg(U7,r,0);Wg(Hc,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->W1);x->Wy[x->Cs(0)].head=0;u[0]={N,-1,0}Vi V3=Yh*Kn;Za Z1=Wj;Zc end=-1,idx=Ch Wm=0;Z4 w=[&]Y6){Zj h=Zl[a][b];Zd(h&Xl*V3-(h Js*Kw;}Xa by[M]Qk Px y->W1)Yz j=0;j<r;j++Hk=p[j+Wf][k];U7[j]^=Wl[v];Hc[j]^=tag[v];by[j]=y->Cs(U7[j],Hc[j])Wr q=Ph ref=X2,Jb=k?Z3[k-1]:N;Wm+=w(Jb,ref)Bd[k]*L8[ref]*Xm*Zz;Zb h=1;h<=x->Yu;h++){Set&Jd=x->Wy[h]Zr Jd.head<0)Zf Zb Hz<4;b++)Zb t=y->Wz[b][(Jd.sig>>(12*b))&(J-1)];t;t=y->Ys[b][t]){U64 Xq=Jd.Wl^y->Wy[t].Wl;Zc z=Xq&511 Zr(z&3)!=b||z>=N||Xq!=Wl[z]||lo[z]>k||hi[z]<k Uh Qx=-1e30;Zc arg Q4 i=Jd.head;i>=0;i=u[i].Ys Qi f=u[i].score+w(u[i].tail,z)Zr f>Qx)Qx=f,arg=i;}Qx-=Jd.We*L8[z]*Xm*Zz;Set&to=y->Wy[t];to.We=Jd.We+O[z]Zr q>=K)Zf choice[k][q]={(Kb)z,(Kb)arg};v[q]={z,to.head,Qx};to.head=q;if(t==by[r-1]Ya X0=k+1<N?Z3[W5:N;Za f=Qx-Wm+w(z,X0)-w(ref,X0)Zr f>Z1)Z1=f,end=k,idx=q;}++q;}X9!q)Y9 Qn(Jo;Qn(x,y)Pf end<0)Zd;Z4 Ct=Z3;V9=end;k>=0;k--Le a=choice[k][idx];idx=a.Qo;Ct[k]=a.v;X9 X3(Ct)&&scoreF(Ct)>s.F()+Wj Y1 fullCost(Ct)<=B)s.W1 Ct),Ym Ve Zz<2.5&&Zo<Tl)solve(s,Tl,Wf,Zz==1.?1.5:2.5);}}};Ze Trellis net;Yr Flow{Zv known Yi[8]={};X4 Qo Yi={},Ln Yi={}Xa periods=Tu turn=1.,nov=1.,response=1.,switched=-1.;Yp observe(Yv,Za Xr Ya dif=0,Cs=0,dist=0 Qk Q0=X2,v=k==Hq?N:Z3[W5;Zv&Qm=known[u][v/64],h=Qg(v&63);dif+=v!=Qo[u];Cs+=!(Qm&h);Qm|=h;dist+=Y2 12,abs(Ln[u]-k));Ln[u]=k;Qo[u]=v;X9++
periods==1)Zd;Za z=dif+.03*N;turn+=.2*Lc(dif)/N-turn);nov+=.2*(Cs/z-nov)Vi movement=Um dist/(9.*z)-(1.23-.46*Xr),-.55,.55);response=exp(0.5625*movement)Vi detect=nov;if(switched<0&&Xr<Tj&&Xr>=.18&&detect<0.07){switched=Xr;Tj=Xr;}}}K5;Yr Pivot{Zc mode=1,extent=12,outer=5;Zc every=2048,C8=5;Za heat=.35,Xy=.28;Yr Option{ll Xb;Za Wl;Zc cut,Hb,risk,Xq;Pj List{Option a[16]Xa n,edge;Yp put(Option q Ya j=n++;Y5 j&&a[j-1].Wl<q.Wl)a[j]=a[j-1],--j;a[j]=q;}Pj Pick{Ug m;Zc mid=0,Xq=Tu Xo=0,Wl=0;};Vh jitter(Za amp,Zx C7,Zc u,W7 amp*Bz[((C7^Zx(u*509+v))*0x9e3779b9u)H7];}Yt choose(Yv,Zh Zn&w,Zc h,Ut,Za Jw,Za scatter,Zx C7,Pick&Ct){List X1[41],Xg[41]Xa sizes[2]={};X8 V3=Yh*Kn;Zh Yt clean=Bn+s.G>=1.;V4 f=Z3[h-1],t=Z3[h];Zx Bv=Zl[f][t]Pv n=Xp?N-h:h;Z4 groups=Xp?Xg:X1;Zb Je=0;Je<=Y2 n-1,extent);Je Bc i=Xp?h+Je:h-Je;Zc u=Xp?Uw]:Pq Zr W4(u,h-1+Xp)>8||(!Je&&mode==2))Zf Z4&q=groups[sizes[Xp]];q.n=0;q.edge=u Zr!Je)q.put({0,0,h,0,0,0});Y0 Zb Wu=1;Wu<=Y2 n-Je,outer);Wu Bc c=Xp?i+Wu:i-Wu;Ug m;Ud=Xp?h:c;Jl=i;Ub=(Xp?c:h)-1 Zr!Y3,m))Y9 Zc Xq=Pr,m,w.Vt(m),[]Wp{Yb}Ls Xq==w.X6 Xv p=c?Z3[c-1]:N,d=c<N?Z3[c]:N;Zx Tg=Zl[p][d]+Zl[Pq][Uw]];Zx Lo=Xp?Zl[p][t]+Zl[Pq][d]:Zl[p][Uw]]+Zl[f][d]Xa g=Zc(Lo&Xl-Zc(Tg&Xl,r=Zc(Lo Js-Zc(Tg Js;ll money=(Yn[Tv]Bd L3*(Yw[i]Cc[Ud])-(Yw[Tv]Cc L3*(Yn[i]Bd[Ud]);q.put({money,g*V3-r*Kw-money*Zz*Xm-Xq*Zy,c,g,r,Xq})Pf q.n)++sizes[Xp];}}Zb Ui<sizes[0];a++)Zb Hz<sizes[1];b++Le&x=X1[a];Z4&y=Xg[b]Xa u=x.edge,v=y.edge Zr(u==f&&v==t)||(mode==3&&u!=f&&v!=t))Zf Zx e=Zl[Wi Xa g=Zc(e&Xl-Zc(Bv&Xl,r=Zc(e Js-Zc(Bv Js Vi Pb=g*V3-r*Kw+Jw;Za noise=jitter(scatter,C7,Jo Vi Q5-1.e-12;Z9<x.n;i++Le&l=x.a[i]Zr clean&&l.Wl+y.a[0].Wl<cutoff)Y9 Xh<y.n;j++Le&z=y.a[j]Zr clean&&l.Wl+z.Wl<cutoff)Y9 Ug m;Ud=l.cut;Ub=z.cut-1;Jl=Kt+1;m.j=Vy;Ji=g+l.Hb+z.Hb;Jk=r+l.risk+z.risk;Kq=l.Xb+z.Xb;Zc Xq=l.Xq+z.Xq;Za d=Uj,1,Zz)-Zy*Xq;if(d+Jw<=0 Uh Vc=d+Jw+noise;if(Vc>Ct.Wl)Ct={m,h,Xq,d,Vc},Q5-1.e-12;}}Pd Ct.mid!=0;Ca apply(K2,Zh Pick&Ct Le&m=Ct.m;Zc h=Ct.mid;Z4 b=Lz Zr Jl<h)rotate(b+Ud,b+Jl,b+h)Zr m.j>h)rotate(b+h,b+m.j,b+Tv);Bk s.W9;w.Th(s,m,Ct.Xq);}Yt drive(K2,RNG&r,Za U9,Ut Ya h=1+U1(Hq)Zr Wx&&U1(8)<C8)h=Y2 Hq,Ye[Bi]+1);Pick a;Zx C7=Kj Zr!choose(s,w,h,L1,coins[C7&4095]/U9,heat/U9,C7,a))Yb apply(s,w,a)Zr!w.Vc)Ym Yq}};Yc refreshValues(Yv){Zb Ui<N;++a){Ci=-1e9;Zb c:X5[a])Ci=Xj Ci,sv(a,c)*Yh V6(a,c)-Tf*Bb[c]);}Ca mirror(K2,Zx Zt){Bp=!Bp;Qn(O,L8);Qn(V7,K4);Qn(L9,Ta);Ti(topo.Yl,topo.Qq);Vw Ya l=lo[i];lo[i]=Hq-hi[i];hi[i]=Hq-l;Cm};Qn(res[i],Bb L3;xc[i]=0;Xh<i;j++){Qn(SR[i*N+j],SR[j*N+i]);Qn(Lp[W8,Lp[j]L3;Qn(tax[W8,tax[j]L3;Qn(Xc[W8,Xc[j]L3;Qn(dead[W8,dead[j]L3;}}Zb t=0;t<Qr;t Bc a Yi;Wg(a,N,-1);Yf Ya Q3[t]Zr v>=0)a[v]=u;}Yd Y4.Ys[u][t]=a[u];}Y4.Cf;Z4 flip=[&](Zp&x){Ti(x.p.Yl,x.p.Qq);x.Qb(0,Hq);};Qn(V8,Uq)Zr Wd.La){Survival tmp{};tmp.La=Wd.La;Wg(tmp.X0,N,-1)Uf a Bc b=Wd.X0[a]Zr b>=0)tmp.X0[b]=a,tmp.n[b]=Wd.n[a];}Wd=tmp;X9 K5.periods Ya Tg Yi;Wg(Tg,N,N)Uf a++){Tg[K5.Qo[a]]=a;K5.Ln[a]=Hq-K5.Ln[a];}copy_n(Tg,N,K5.Qo)Uf a++){K5.known[a][N/64]&=~(Qg(N%64))Yz Hz<a;b++Le&x=K5.known[a][b/64];Z4&y=K5.known[b][a/64]Zr((x>>(b%64))^(y>>(a%64)))&1)x^=Qg(b%64),y^=Qg(a%64);}}}flip(s);flip(Ko);w.W1 s)Qk)Pl[W5=Pl[k]+w.D[k];Z9<Hs;i++)Ti(net.p[i],net.p[i]+N)Xa lower Yi,upper Yi;Yf Ya a=Ki,b=Qp Yz v:V7[u])a=Xj a,Vy+1)Yz U3)b=Y2 b,Vy-1);lower[u]=a;upper[u]=b;}X8 local=.47,dis=.65,Xb=.72;Yd Vx v++Ho Xc[Wi>-100. Ya i=Kt,j=Vy;Z4 penalty=Vo a,Pe,Zc d Ya Wv=k-(d<k)Vi charge=Za((Yn[k]Bd[d])*L8[a]-(Yw[k]Cc[d])*O[a])*Xm;Zc Jr=Ts,Xj
lower[a]-Wv,Wv-upper[a]));Zd Xb*Um charge,-.4*B1,2.*B1)+dis*B1*Y2 1.,.24*Jr);}Vi fee=Y2 penalty(u,j,i),penalty(v,Be,j));Xc[Wi=sv(Jo*Yh-Tz(Jo-.075*Ty-local*(fee+B1*.55*abs(i-j)/N);}Jt;J5;}Ze Ua archEvery=32,archLen=5;Ze constexpr Za archStart=.29,archHeat=1.3;Kg arch(K2,RNG&r,Za U9,Ut Q0=U1(N)Zr Wx&&U1(3)Lb)u=Bi Xa v=L2[U1(32)]Vk;if(U1(3)Lb&&nr[u]){v=u;u=T3[U1(Y2 nr[v],5))]Wr b=Kt+1,c=Vy Zr b+2>c)Lu l=Y2 b,1+U1(archLen)),q=Y2 N-c,1+U1(archLen)Ls U1(2))l=Uq[u]Zr U1(2))q=V8[v]Xa a=b-l,d=c+q;if(a<0||d>N)Lu lo0=Xj{b+1,Ki-4,Vu-5}),hi0=Y2{c-1,Qp+6,Vn+5}Ls hi0<lo0)Yb ll L=Uu,R=Yn[d]Bd[c],P=Uy,Q=Yw[d]Cc[c]Xa Uc[d-1],i=a?Z3[a-1]:N,j=d==N?N:Z3[d],f=Z3[b],t=Z3[c-1];Zx Cs=Zl[i][f]+Zl[t][j]+Zl[Wi;Zx sub=Zl[i][x]+Zl[u][f]+Zl[t][v]+Zl[y][j]Vi temp=archHeat/U9;Za Z1=0;Pivot::Pick Ct;Zb h=lo0;h<=hi0;h Bc k=Z3[h-1],z=Z3[h];Zx A=Cs+Zl[k][x]+Zl[y][z],B0=sub+Zl[k][z];Ug m;T5=b;m.j=c;Ub=d-1;Ji=Zc(A&Xl-Zc(B0&Xl;Jk=Zc(A Js-Zc(B0 Js;Kq=(Yn[h]Bd[b])*P-(Yw[h]Cc[b])*L+(Yw[c]Cc[h])*R-(Yn[c]Bd[h])*Q;Za Ha=coins[Kj&4095]*temp;Za raw=Ji*Yh*Kn-Jk*2.e-6-Kq*Zz*Xm+Ha;if(raw+Zy*w.Vt(m)<=Z1)Zf Ug p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;Z4 no=[]Wp{Yb}Xa X1=Pr,p,w.Vt(p),no)Zr X1==w.X6 Xv Xg=Pr,p2,w.Vt(p2),no)Zr Xg==w.X6 Uh Xq=Uj,1,Zz)+Ha-Zy*(X1+Xg)Zr Xq<=Z1||!Y3,p)||!Y3,p2))Zf Z1=Xq;Ct={m,h,X1+Xg,Xq,Xq}Pf!Ct.mid)Yb Pivot::apply(s,w,Ct)Zr!w.Vc)Ym Yq}Yr Drift{Kb lag[32]Yi;Zc at=Tu ema=Ch observe(Yv,Zc n,Za goal,Zc Kv,Za Tm,Za Ja Ya different=0,index=at++%n;Vw Q0=Uw],v=Un(Be);different+=lag[index][u]!=v;lag[index][u]=v;X9 at<=n)Zd 1.;Za B4=(different+.05*N)/(Kv+.05*N)Vi ref=(N*(1.-exp(-Tm*8192*n*.46/N))+.05*N)/(goal+.05*N)Vi rel=Um B4/ref,.35,2.5)Zr ema<0)ema=rel;ema+=.17*(rel-ema);Zd pow(ema,Ja);}}drift;Yc anneal(Zk,X7,Hm,Za heat=V2,Za mu0=Bo Y1 heat>.5&&N>=50)K9(V0 s.G));X8 curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;V4 mode=1,Yy=4,C8=6;X8 factor=2.09,initprice=0.71,pEnd=0.747;scan=2;term=.6;Za qq=1./Td;Jv=29000/(qq*100+.002);U4){xc[i]=0;Xh<N;++j)Lp[W8=Zc(Jv*(qq*sv(i,j)-Tz(i,j)));}Jv*=Xm;X8 live=0.874,kept=1.4,rho=.27,K7=.05;Za ema=-1;Zc hist Yi;Vw)hist[Uw]]=Un(Be);V4 chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Za&d:Bz Qi u=(Zu(1048576)+.5)/1048576.;d=-log(-log(u));}weightR=.9;limitR=.5;pruneR=.7;B1=Uv;layers=7;recovery=2.18;nextK=30;stepK=5;Tj=.34;X8 grantW=0.76,gateW=1,radiusW=1.5;V4 freq=8;caution=.6;B2=17;X8 lose=2.52;invK=stepK;if(invK&&N>=50)Ux Vi Xr=0;X8 ramp=lose*1.875,pivot=.018;V4 liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Z9<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP=5;conf=1.5;Jb=.06;rent=.05;Zh Yt adapt=N>=20,Xs=heat>0.5;if(Xs){Qr=Y4.slot=0;Wg(V8,N,1);Wg(Uq,N,1);}Za Vg=0.001+38.0*Y2 0.01,Yh)Vi T0=adapt?Vg*(Xs?0.38:0.135):heat*C9(s,Vb,1)Vi Tend=adapt?Vg*0.055:T0*1e-4;Za U9=V2/T0,adj=Bo;long X0=Tu Xy=Zo,invDur=V2/Xj 1e-9,Z0-Xy);Ym long Uz=0,Vd=0;Zn Qw;Zp peak;Za Hd=-Z8;Zc arcs=0 Zi Zh Z4&Qm:K4)arcs+=Zc(Qm Yk);Zh Zx Zt=N<50?0u:(4*arcs<N?6:13);V4 fq=15-mode;if(Zt)initQ(Zt);Yt Tn=Ht&&Lf<=B;if(Tn){Wg(Qw.Wb,N,4);Qw.W1 s);Qw.Wa=Hl Yd if(Ki||Qp!=Hq)Qw.Wa=Zs}Za control=V2;Zc Wn=0;X8 extra=(Ht)?initialExtraPrice(s):Bo;Za Zy=Bo,Zz=V2;Z4 To=[&](){Tn=false Zr!Hu)Zd;Z4 p=Q7(Z3)Zr X3(p)&&V1<=B)s.W1 p);Y0 s=Ko;Hu=0;Ym}Vi nextMerge=.625;Za reflect=.45;constexpr Za sens=.92,goalTune=1.1,startLag=.28;Ua tau=15;Ze Pivot dual;RNG pivotRng(Vb.s^0xabb195c18ULL)Zi;;Vd++Y1(Vd&255)Lb Qi t=Zo;tick=1+B2+Zc(Vd>>10)L6*invDur;Xr=Ul;if
(Tn&&Ul>=reflect&&Ul<.956&&!(Vd&16383)){reflect+=.25;mirror(s,Qw,Zt);Hd=-1e20;Z4 invert=[](Z4 Qm Ya Qo Yi;Wg(Qo,N,-1);Vw)if(Qm[i]>=0)Qo[Qm[i]]=i;copy_n(Qo,N,Qm);};invert(hist);Yj<Y2 tau,drift.at);k++)invert(drift.lag[k])Pf Tn&&Ul>=archStart&&!(Vd&(archEvery-1)))Xh<Xj 1,256/archEvery);j++)Uz+=arch(s,Qw,Vb,U9,L1)Zr Tn&&dual.mode&&Ul>=dual.Xy&&Ul<.982&&!(Vd&(dual.every-1))&&dual.drive(s,Qw,pivotRng,U9,L1))++Uz;if(Ht&&Ul>=.08+Wd.La*.15)Wd.Th(s)Zr Ht&&!(Vd&16383))K5.observe(s,Ul)Zr Ht Y1!Hs&&Ul>=net.Ys){K9(Yh);Jt;}net.save(s,Ul)Pf Ht&&Ul>=nextMerge&&Ul<.975&&!Ue){nextMerge+=.085;Zp b=Ko;Za f=U8;net.solve(b,Z0,Ts,Hs-960)Ls U8>f+Wj&&U8-s.F()+Zy*Hu>(Zz-1)*(Ko.Xb-Lf)*Xm){s=Ko;if(Tn){Hu=0;Qw.W1 s);}}X9 N>=20&&(Vd&16383)Lb Y1!Vd||(Vd&Vf==0)J5;X9 Zt Y1 Cw)updateCoalitions(s,Vb)Zr Xs&&(Vd&4095)Lb Qi f=s.F(Ls f>Hd){peak=s;Hd=f;X9(Vd&Vf==0){Y4.save(peak);Hd=-Z8;}X9(Vd&511)Lb Q0=Jj Vd>>8)%N);rerank(s,u);rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,Zt);fillQ((u+1)%N,Zt)Pf Xs)Zz=V2+initprice*extra*Xj Bo,V2-Ul/pEnd);Ve mu0>Bo)Zz=V2+mu0*Xj Bo,V2-1.2*Ul)Pf Tn Qi u=Ul/stopsoft;if(u>=V2)To();Y0{if(Vd&&!Hu)++Wn;if(Vd&&Cw){control=Um control*exp(.10*(CH*.18-Wn/32.0)),.04,4.0);Wn=0 Zr!Qw.Wa&&(Vd Vk)Lb)Qw.adjust(s);}Zy=Vg*.075*.25*control*pow(2.0/.075,u*u);}X9 adapt&&Vd&&Cw Qi rate=(Uz-X0)/8192.0;Za decay=Zt&&Xs?fade:0.01;Za Tm=factor*(Zt?1.2:V2)*(Xs?0.019:0.003)*pow(decay,Ul*(1+curve*(1-Ul))*cooldown)Xa changes=0;Vw Ya&h=hist[Uw]],v=Un(Be);changes+=h!=v;h=v;}Za goal=N*(1-exp(-kept*Tm*8192/N))Vi B4=changes/(goal+.02)Zr Ht){B4*=K5.response;if(Ul>=startLag)B4*=goalTune*drift.observe(s,tau,goal,changes,Tm,sens)Pf ema<0)ema=B4;ema+=(B4-ema)*rho;Za step=Um-K7*log(.025+live*ema+(1-live)*rate/(Tm+1e-6)),-.06,.06);adj=Um adj+step,-1.8,V2);X0=Uz;}U9=V2/(T0*pow(Tend/T0,Ul)*exp(adj));}Lq=recovery/U9;Ug m;Za Wm=-Pk(Zt&&Vd%GRate==0 Y1!heatBath(J3,U9,Zz,Tn?Zy:0,Wm))Zf}Ve Zt&&(Vb.s>>60)<(Zx)mode Y1!((Vb.s&7)?braid(J3,Yy,C8):four(J3,Yy,C8)))Zf}Ve Zt&&Jj Vb.s>>60))<mode+fq Y1 Wp(Vb.s>>48&15)<chance Y1!fan(J3,U9,L1*Y2 10,Hu),Wm))Zf}Ve!quick(J3))Zf}Ve!propose(J3,Zt)Uh d=Uj,1,Zz)Zr Tn Ya Tg=Qw.Vt(m)Vi Jw=H6;Z4 rescue=[&]Lc bump Y1 Xx||Xr<pivot)Zd;Za grant=Jw*(lose+Xr*Xr*ramp)Zr Xr>=Tj+.01&&d+grant<=bump&&Jj Vb.s>>34)&15)<freq Y1 d+grant+radiusW*B1<=bump)Zd;Z4 loss=[&]Y6 Y1 T4>=N)Zd 0.;Zc Uc[b]Li;Zd res[x]+Bb[y]-Ck+(e Js*Kw;}Vi opt=Xj{loss(Ud-1,Jl),loss(Ub,Ud),loss(Jl-1,Tv)});grant=gateW*grant+grantW*opt;X9 d+grant>bump&&Y3,m)){Qc=Xr>=Tj?layers:Pi(Lr(s,Qw,m,d+Jw,L1,Qc)){++Uz Zr!Hu)Ym}}}Zr d+Jw+Zy*Tg<=0){rescue(0);Zf}Z4 Wc=Vo x){Zd d+Jw<=Zy*x;}Xa Xq=Qw.Vl(s,m,Tg,Wc)Zr Xq==Zn::X6||Wc(Xq)Y1!Xx&&Xr>=pivot Ya z0=Z3[Ud],z1=Z3[Jl]Xa pay=Qw.Wa?0:Qw.Xc[Ud]*Qw.Xd(z0,Ud+Tv-Jl)+Qw.Xc[Jl]*Qw.Xd(z1,Ud);rescue(Zy*(pay-Tg));}Zf X9!(Xx==2?fourPrec(W6:Xx?K8(W6:Y3,m))Y1!Xx&&Zc(Vb.s>>50&15)<liftR&&lift(s,m,Qw,Jw,L1,Vb)){Uz++Zr!Hu)Ym}Zf X9!Xx)turn(s,Qw,m,Xq);Y0{Vp;Qw.Th(s,m,Xq);}}Y0{if(d<0&&d+(H6)<=0 T2!Jc(W6)Zf Vp;}Uz++Zr!Hu&&(d>0||Tn||Zz!=V2)&&Lf<=B)Ym}To();Ym Wx=0;}Ze uint16_t Kc Cd;Vj Vm=0;Yc buildNetEdges(Y1!Hs){Vm=0;Zd;}U4)memset(Kc[i],0,sizeof(uint16_t)*N)Yz r=0;r<Hs;++r){Zh X4*Qm=net.p[r];Yj+1<Hv)Kc[Qm[k]][Qm[W5]++;}Vm=Hs;}Lt Kd Y6 Y1 T4<0||a>=N||b>=N||!Vm)Zd Bo;Zd Y2 V2,Za(Kc[a][b])/Vm);}Yr Band{using U64=Zv;Yr Kp{U64 a,b;Kp operator&(Kp x Jn{a&x.a,b&x.b};}Kp operator|(Kp x Jn{a|x.a,b|x.b};}Yp mark(Pe){Ps|=Qg(k&63);}Yp del(Pe){Ps&=~(Qg(k&63))Wr Wz(Jn a?Xn(a):64+Xn(b)Wr pop(Y1 a Ya i=
Xn(a);a&=a-1;Zd i Wr i=Xn(b)+64;b&=b-1;Zd i;}Yt has(Pe Jn(Ps>>(k&63))&1 Wr Yu(Jn B5(a)+B5(b);}operator Yt(Jn a||b;}};Ze Kp Y7(Zc i){Zd{i<64?(Qg i)-1:Hn,i<=64?0ULL:(Qg(i-64))-1};}Ze Ua M=128,H=1<<16,W=1024,K=24;Yr Job{Zc at,to,early,late,Jd,X0,Wu,Z0;ll o,p;Kp V7,pref;Pj Line{Kp rem,due;Zc tm,X0;Zx hash;Za Xo;Pj Ed{Za raw,f;Zx code;Zc src;Kb Ke;Pj Back{Kb father,Ke;}Xa Yy=244,degree=15,Jx=112,cap=6;Za Qd=1.;Za fee=0.188,noise=.044,alpha0=.24,disp=.12;Zc cutbin[W*(K+8)]Vi margin=.11,bins=126;Za noise0[4096]Vi wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Yi={}Xa tries=5,land=2;Za breadth=1.04,capRange=.6,wide=1.4;Hy>select(Cg Ya n=Y2{N,126,Jx/2+Zu(Jx)}Ls Qj>=chance Ya Xy=Zu(N-n+1)Zr Zu(5)Lb)Xy=Zu(2)?0:N-n;Wg(brk,N,1);Zd{Xy,Xy+n}Wr Yu=Y2 land,(n+10)/11)Vi He=Uv,cash Yi,Qx Yi;Zc Kx Yi,Pb[2]Xa X1=N,Xg Q4 i=1;i<N;i Bc a=Pq,b=Uw]Vi ev=sv(Qs*Yh-Tz(Qs;cash[i]=(ev-grip*(res[a]+Bb[b]))/He+mix*(Vm?Kd(Qs:Wd.strength(Qs);Kx[i-1]=i;}cash[0]=.5;Za g=1.e6;Zc Wz=Zu(N),Xw=Zu(N)Yz r=0;r<tries;r Bc i=1+Zu(Hq),a=Pq Xa num=Y2 Q9[a],14)Zr!num Xv u=X5[a][Zu(num)]Xa j=Kt Zr!j||abs(j-i)<n/6||abs(j-i)>capRange*N Uh b=cash[i]+cash[j]+(res[a]+Bb[u]-sv(a,u)*Yh+Tz(a,u))/He;if(b<g)Wz=i,Xw=j,g=b;}Pb[0]=Wz;Pb[1]=Xw;Za fuzz=wobble*(.5+Qj)Vi w=wide*Y2 N,Xj n,Zc(n*(1+Qj))))Yz i=1;i<N;++i Ya d=N;Xh<Yu;j++)d=Y2 d,abs(i-Pb[j]))Vi z=(d*Yu-.42*n)/w;Za near=z;Qx[i]=near+breadth*cash[i]-fuzz*Bz[Va Vk];brk[i-1]=0;}Ka(Kx,Kx+n-1,Kx+Hq,[&]J1 Qx[a]<Qx[b];});Yj<n-1;k Bc i=Kx[k];X1=Y2 i,X1);Xg=Xj i,Xg);brk[i-1]=1;}X1=Ts,X1-1);Xg=Y2 N,Xg+1)Zr X1<n/6)X1=Pi(N-Xg<n/6)Xg=N;Zd{X1,Xg}Wr Hf=0,tab[H]={},loc[H],own Yi,Jf[M],Ur;Zx Wl[M]Vi Xo[M][M],share[M],Jb[M],V3,He;ll po[M],pp[M]Xa pi[M];Job Ke[M];Ed C6[W*(K+8)];Line Xz[W],after[W];Back route[M][W];Band(){RNG gen(212733)Zi Z4&x:Wl)x=gen.Ys();}Za w Y6)Zh{Zj e=Zl[a][b];Zd(e&Xl*V3-(e Js*Kw;}Yp prepare(Cg,Zc l,Zc r,Yt Ba){He=Uv;V3=Yh*Kn;Zc m=0;Wg(own,N,-1)Yz i=l;i<r;Ya j=Be;Y5 j<r&&!brk[j-1])++j;Job&z=Ke[m++];z.at=i;z.to=j;i=j;}Ur=m;if(Ba)Ti(Ke,Ke+m);po[0]=pp[0]=pi[0]=0;Z9<m;i++Le&z=Ke[i]Xa a=z.at,b=z.to;Zc low=0,Hd=N;Wq Q0=X2;own[u]=i;low=Xj low,Ki-k+a);Hd=Y2 Hd,Qp-k+a);}z.Wu=b-a;z.early=Ba?r-Hd-z.Wu:low-l;z.late=Ba?r-low-z.Wu:Hd-l;z.o=Uu;z.p=Uy Zr Ba)Qn(z.o,z.p);z.Jd=Z3[Ba?b-1:a];z.X0=Z3[Ba?a:b-1];po[Be]=po[i]+z.o;pp[Be]=pp[i]+z.p;pi[Be]=pi[i]+z.Wu;Jf[i]=i;}sort(Jf,Jf+m,L4){Zd Ke[i].late<Ke[j].late;});Z9<m;i++)Ke[Jf[i]].Z0=i;Zc Vt=l?Z3[l-1]:N,Ys=r<N?Z3[r]:N;Ke[m].X0=Ba?Ys:Vt;Ke[m].Jd=Ba?Vt:Ys;Z4 arc=[&]J1 Ba?w(b,a):w(Qs;}Yz Ui<=m;a++Q0=Ke[a].X0,b=a==m?0:a+1,v=Ke[b].Jd;Za z=arc(Jo;Jb[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(Ba?Bb[u]-res[v]:res[u]-Bb[v]))+alpha0*(Ba?Bb[u]:res[u]));}Z9<=m;i++){Job&d=Ke[i];d.pref={};d.V7={}Zr i<m)V9=d.at;k<d.to;k++Hk=X2 Yz a:(Ba?K4[v]:Vz)Ho own[a]>=0&&own[a]!=i)d.V7.mark(own[a]);}Za Ql[K]Xa nn=0,ind[K]Xa k=i==m?0:Be;Xh<=m;j++Qi Vl=arc(d.X0,Ke[j].Jd)-Jb[j]+share[j?j-1:m]-share[i];Xo[W8=Vl/He;if(Vm&&j!=m&&j!=i&&j!=k Qi ns=Ba?Kd(Ke[j].Jd,d.X0):Kd(d.X0,Ke[j].Jd)Zr ns>0.01)Vl+=0.12*He*ns;X9 j==m||j==i||j==k Uh z=Vl-disp*He*(.014*abs(pi[k]-pi[j])+.2*Y2 4,Xj{0,Ke[j].early-pi[k],pi[k]-Ke[j].late}))Ls nn==degree&&Ql[nn-1]>=z Xv t=Y2 nn,degree-1);Y5 t&&Ql[Pp<z)Ql[t]=Ql[Pp,ind[t]=ind[Pp,--t;Ql[t]=z;ind[t]=j;nn=Y2 nn+1,degree);}Xh<nn;j++)d.pref.mark(ind[j]);}}Yp scan(Zk,X7,Zc l,Zc r,Yt Ba,Za Tl){prepare(s,Vb,l,r,Ba)Xa m=Ur;Line*x=Xz,*y=after;x[0]={Y7(m),Y7(m),0,m,0,0}Xa n=1,Z1=-1,ix=Tu Hd=1.e-12,low=-1.;Zc owner=0,id0=Ch ev=
fee*He*(.4+1.2*Qj),eta=noise*He*1.7*Qj Vi inv=Qd*Xm/He;ev/=He;eta/=He;Z9<4096;i++)noise0[i]=eta*Bz[Va Vk];Yj<m&&n;k++Px Zc num=0;Hf++Xa Pc[256]={}Vi floor=low-margin;Kp suffix={~Y7(k+1).a&Y7(m).a,~Y7(k+1).b&Y7(m).b}Yz j=0;j<n;j++Le&t=x[j];Kp a=t.rem;Zc w=Jf[t.due.Wz()],expires=Ke[w].late,at=t.tm;if(expires<at Xv v=t.X0;Kp heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Xa gaps=heads.Yu();Kp Ky=(heads|Ke[v].pref)&a;Zc Bv=heads.Wz(Ls Bv+1<m&&a.has(Bv+1))Ky.mark(Bv+1)Zr expires==at)Ky={},Ky.mark(w);Y5 Ky Ya i=Ky.pop();Z4&z=Ke[i]Zr z.early>at||z.late<at||(i!=w&&expires<at+z.Wu)||(z.V7&a)Xv g=gaps+Zc(i&&a.has(i-1))+Zc(a.has(Be))-Pk(g>cap)Zf ll C=Pi(i!=Bv){Kp b=a&Y7(i);Y5 b Q0=b.Wz()Xa e;if(u<64){U64 U7=(~b.a)&(Hn<<u)Zr U7){e=Xn(U7);b.a&=(Hn<<e)Ld{e=64;b.a=0;}}Y0{U64 U7=(~b.b)&(Hn<<(u-64));e=64+Xn(U7);b.b&=(Hn<<(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Za d=t.Xo+Xo[v][i]-C*inv;Kp tail=a;tail.del(i)Zr tail.a==suffix.a&&tail.b==suffix.b Qi Xb=d+Xo[i][W5 Zr Xb>Hd)Hd=Xb,Z1=k,owner=j,id0=i;}Zx h=t.hash^Wl[i]Xa b=(h+Wl[i]*13585u)H7;Za fit=d-ev*g+noise0[Va&4095]Zr fit<floor&&n>Yy/2&&h!=0 Xv e;if(tab[b]==Hf&&C6[loc[b]].code==h&&C6[loc[b]].Ke==i){e=loc[b]Zr d<=C6[e].raw)Zf Pc[cutbin[e]]--Ld tab[b]=Hf,loc[b]=e=num++Xa bin=84+Zc(Um(fit-low)*bins,-84.,171.));Pc[bin]++;cutbin[e]=bin;C6[e]={d,fit,h,j,(Kb)i};}}Zc cap=Yy,Hg=255;Y5 Hg>0&&cap>Pc[Hg])cap-=Pc[Hg--]Zr num>=Yy)low+=(Hg-84)/bins;Y0 low=Xj-2.5,low-.2);n Q4 Ui<num&&n<Yy;a Bc b=cutbin[a]Zr b<Hg||(b==Hg&&--cap<0)Xv j=n++;Z4&c=C6[a]Xa i=c.Ke;Z4&z=Ke[i];Z4&t=y[j];t=x[c.src];route[k][j]={(Kb)c.src,(Kb)i};t.Xo=c.raw;t.rem.del(i);t.due.del(z.Z0);t.tm+=z.Wu;t.X0=i;t.hash=c.code;}Qn(x,y)Pf Z1>=0 Ya ids[M];ids[Z1]=id0;ix=owner;V9=Z1-1;k>=0;k--Le z=route[k][ix];ids[k]=z.Ke;ix=z.father;}Z4 p=Z3;Zc a=Ba?r-pi[Z1+1]:l;Yj<=Z1;k++Le&z=Ke[ids[Ba?Z1-k:k]]Yz j=z.at;j<z.to;j++)p[a++]=Z3[j]Pf!X3(p))Zd;if(V1>B)Qd=Y2 32.,Qd*1.35);Y0{Qd=Xj 1.,Qd*.91)Zr scoreF(p)>s.F()+1.e-12)s.W1 p),Ym}}}Yp apply(Zk,X7,Za Tl){Y5 Zo<Tl Le[l,r]=select(s,Vb)Xa a=r-l;scan(s,Vb,l,l+a,Zu(2),Tl);}}};Yc polish(Zk,Hm){Z7>firstSucc(N),lastPred(N);Yt Hh=Hl Y5 Hh Bf){Hh=Zs Zb Ui<N Bf;a++)Zb Wu=1;Wu<=4;Wu++)Zb dir=0;dir<2;dir++)Zb d=1;d<N;d++){Ug m;Xx=Pi(dir==0){T5=a+Wu;Ub=Jl+d-1 Ld{Jl=a;Ub=a+Wu-1;Ud=a-d;X9 Ud<0||Ub>=N||Jl>Ub)Y9 Ws Zr Uj,1)>Wj&&Jc(W6){Vp;Hh=Hl}X9 Zo>=Z0)Y9 U4 Ya fs=N,lp=-1;Cb:K4[Uw]])fs=Y2 fs,Vy)Yz u:V7[Uw]])lp=Xj lp,Kt);firstSucc[i]=fs;lastPred[i]=lp;}Zb Ui+2<N Bf;++a Ya x=Z3[a],cMax=Y2{Hq,hi[x],firstSucc[a]-1})Yz c=a+2;c<=cMax;++c Ya y=Z3[c]Zr lo[y]>a||lastPred[c]>=a)Zf Ug m{};Xx=1;T5=-1;Ub=c;deltaSwap(W6 Zr Uj,1)>Wj&&Te(W6){Vp;Hh=Hl Y9}}}}Ym}Yc considerRoute(Zp&Qe,Q1&Wk){Zp Qf;Qf.W1 Wk);Yt improves=Qe.Xb>B?Qf.Xb<Qe.Xb:Qf.Xb<=B&&Qf.F()>Qe.F()+Wj;if(improves&&X3(Wk)){Qe=Lx(Qf);Yx(Qe);}Ca mergeChains(Zk,X7,Zc X1,Zc Xg,Za Hi){Yr Chain{Z7>jobs,required;Zg<ll>We{0};}Us[2];Z7>color(N,-1),Ql(N,0)Xa Xp=0;V4 run=1+Zu(6)Yz k=X1;k<Xg;Ya Tl=Y2 Xg,k+1+Zu(run))Zi;k<Tl;++k Hk=X2;Chain&c=Us[Xp];color[v]=Xp;c Qh.K1;Ql[v]=Zc(c Qh Yk);c.We.Zm c.We.Hp+Ks);}Xp^=1;X9 T6.Xf)Zd;Zb d=0;d<2;++d)Cb:Us[d]Qh Ya need Q4 u:Vz)if(color[u]==1-d)need=Xj need,Ql[u]);Us[d].required.Zm need);}V4 n0=Us[0]Qh Yk,n1=T6 Yk,Tp=2*(n1+1);X8 Xk=-1e100;Lw>dp((n0+1)*Tp,Xk);Zg<Zx char>Qy(dp Yk,0);V4 Vt=Un(X1-1),after=Un(Xg);X8 gainWeight=V0 s.G);Z4 arc=Vo u,W7 gainWeight*sv(Jo V6(Jo;};dp[0]=dp[1]=0;Z9<=n0;++i)Xh<=n1;++j Ya Wf=i*Tp+2*j,k=X1+i+j;if(dp[Wf]==Xk&&dp[Wf+1]==Xk Xv prev0
=i?Us[0]Qh[i-1]:Vt,prev1=j?T6[j-1]:Vt;ll Lk=L0+Yn[X1]+Us[0].We[i]+Us[1].We[j]Yz d=0;d<2;++d Ya h=d?j:i,other=d?i:j;Zh Chain&c=Us[d]Zr h==Zc(c Qh Yk)||c.required[h]>other Xv v=c Qh[h]Zr k<Vu||k>Vn Uh f0=dp[Wf]+arc(prev0,v),f1=dp[Wf+1]+arc(prev1,v)Xa dest=d?Wf+3:Wf+Tp;dp[Lv=Xj f0,f1)-Hi*Za(Lk*Vv)/B;Qy[Lv=f1>f0;}}Zc i=n0,j=n1,off=i*Tp+2*j;Zc d=dp[off+1]+arc(T6.Hp,after)>dp[off]+arc(Us[0]Qh.Hp,after);Z7>p=Z3;V9=Xg-1;k>=X1;--k Ya Qo=Qy[i*Tp+2*j+d];Kr=d?T6[--j]:Us[0]Qh[--i];d=Qo;}Uo;Ca Hj(Zk,X7,Zc Yy,Zc maxRun,Za Hi,Hm){Yr Unit{Zc B6,end,B7,latest;ll We,Zz;};Zg<Unit>Ur;Z7>owner(N)Uf Ya b=Y2 N,a+1+Zu(maxRun));Unit u{a,b,0,N,Uu,Uy}Yz h=a;h<b;++h Hk=Z3[h];owner[v]=Ur Yk;u.B7=Xj u.B7,Vu-(h-a));u.latest=Y2 u.latest,Vn-(h-a));}Ur.Zm u);a=b;}V4 n=Ur Yk;Yy=Y2 Yy,n);V4 masks=1<<(Yy-1),Jx=2*Yy,Wy=masks*Jx;X8 Xk=-1e100;Z7>needed(n*Yy,0)Yz Xz=0;Xz<n;++Xz)Zb t=0;t<Yy&&Xz+t<n;++t){Zh Unit&u=Ur[Xz+t]Yz h=u.B6;h<u.end;++h)Zb p:V7[Z3[h]]Ya idx=owner[p]Zr idx>=Xz&&idx!=Xz+t)needed[Xz*Yy+t]|=1<<(idx-Xz);}}X8 V3=V0 s.G);Lw>link(n*(4*Yy+1))Yz Ui<n;++a)Zb b=Ts,a-2*Yy);b<Y2 n,a+2*Yy+1);++b Ya x=Z3[Ur[a].end-1],y=Z3[Ur[b].B6];link[a*(4*Yy+1)+2*Yy+b-a]=V3*sv(x,y)V6(x,y);}Lw>dp(Wy,Xk),Ys(Wy);Zg<Zx Kb>back((n+1)*Wy);Z7>Yu(masks),advance(1<<Yy)Cj<masks;++m)Yu[m]=Yu[m>>1]+(m&1)Cj<(1<<Yy);++m)advance[m]=(m&1)?1+advance[m>>1]:0;dp[Yy-1]Q4 Jg=0;Jg<n;++Jg Y1(Jg&7)Lb&&J4;fill(Ys.Yl,Ys.Qq,Xk)Yz m=0;m<masks;++m Ya Xz=Jg-Yu[m]Zr Xz<0||Xz>=n Xv Jh=m<<Pk(n-Xz<Yy&&(Jh>>(n-Xz))Xv Wv=Ur[Xz].B6;ll Lk=L0+Yn[Wv]Yz U7=Jh;U7;U7&=U7-1){Zh Z4&u=Ur[Xz+Xt(U7)];Wv+=u.end-u.B6;Lk+=u.We Wr Jy=((1<<Y2 Yy,n-Xz))-1)&~Jh Zi;Jy;Jy&=Jy-1 Ya t=Xt(Jy),b=Xz+t Zr(needed[Xz*Yy+t]&~Jh)||Wv<Ur[b].B7||Wv>Ur[b].latest Xv combined=Jh|(1<<t),Je=advance[combined],dest=(combined>>(Je+1))*Jx+Yy+t-Je;Za Z1=Xk;Zc Jb Q4 z=0;z<Jx;++z Qi Qx=dp[m*Jx+z]Zr Qx==Xk Xv a=Xz+z-Yy;if(a>=0)Qx+=link[a*(4*Yy+1)+2*Yy+b-a]Zr Qx>Z1){Z1=Qx;Jb=m*Jx+z;}X9 Z1==Xk)Zf Z1-=Hi*Za(Lk*Ur[b].Zz)/B;if(Z1>Ys[Lv){Ys[Lv=Z1;back[(Jg+1)*Wy+Lv=Jb;}}}dp.Qn(Ys)Wr z=max_element(dp.Yl,dp.Yl+Jx)-dp.Yl Zr dp[z]==Xk)Zd;Z7>p(N)Xa end=N;Zb Jg=n;Jg>0;--Jg Ya Xz=Jg-Yu[z/Jx],idx=Xz+z%Jx-Yy;Zh Z4&u=Ur[idx];end-=u.end-u.B6;Bw(Lz+u.B6,Lz+u.end,p.Yl+end);z=back[Jg*Wy+z];}Uo;Ca exactBudget(Zk Y1 N>18||Lf<=B)Zd;T9,L0),Z1(W0,B+1);Zg<Zx char>Qy(W0);Z7>need(N,0)Jm)Zb p:Vz)Jp|=1<<p;Z1[0]Q4 Vq=0;Vq<W0;++Vq Y1 Vq)Lk[Vq]=Lk[Vq&(Vq-1)]+O[Xt(Vq)]Zr Z1[Vq]>B Xv Wv=Qz(Vq)Yz X1=(W0-1)^Vq;X1;X1&=X1-1 Hk=Xt(X1)Zr(Jp&~Vq)||Wv<Vu||Wv>Vn)Zf ll Xb=Z1[Vq]+Lk[Vq]*Wt Xa dest=Vq|Bg Zr Xb<Z1[Lv){Z1[Lv=Xb;Qy[Lv=v;}}X9 Z1.Hp<=B){Z7>p(N)Xa Vq=W0-1;Py=Qy[Vq];Vq^=1<<Kr;}s.W1 p);Ym}Ca exactBitmaskDP(Zk,Hm Y1 N<2||N>15||J4;T9,L0)Cj<W0;++m)Lk[m]=Lk[m&(m-1)]+O[Xt(m)];Z7>need(N,0)C0;Z4 Jq>{X8 NEG=-1e100;Lw>dp(Zq)W0*N,NEG);Zg<uint8_t>par(Zq)W0*N,255)Vi cw=Zz*Xm;Kh Ho!Jp&&Vu==0)dp[Zq)Bg*N+v]=-cw*Lc)(L0*Wt)Cj<W0;++m Y1(m&1023)Lb&&J4{}Xa Wv=Qz(m)Zr Wv>=N)Zf ll c=Lk[m];X8*Qm=&dp[Zq)m*N]Yz U7=((W0-1)^m);U7;U7&=U7-1 Hk=Xt(U7)Zr(Jp&~m)||Wv<Vu||Wv>Vn Uh costTerm=cw*Lc)(c*Wt),J9=NEG;Zc bestU=-1;Zb ub=m;ub;ub&=ub-1 Q0=Xt(ub)Vi Qx=Qm[u]Zr Qx<=-1e90 Uh nv=Qx+V3*sv(Jo V6(Jo-costTerm;if(nv>J9){J9=nv;bestU=u;}X9 bestU>=0){Zw idx=Zq)(m|Bg)*N+v;if(J9>dp[idx]){dp[idx]=J9;par[idx]=(uint8_t)bestU;}}}}Zc B8=Ch bestVal=NEG;Kh Qi Qx=dp[Zq)(W0-1)*N+v]Zr Qx>bestVal){bestVal=Qx;B8=v;}X9 B8<0)Zd{};Z7>p(N)Xa m=W0-1,Qa=B8;Py=Qa;Zc Qo=par[Zq)m*N+Qa];m^=(1<<Qa);Qa=Qo;Pd p;}Vi Zz=V2;Zb iter=0;iter<5 Bf;++iter Cr));Z4 p=Q6=V1;Lj,0.5*(V2+
Zz));}}Kg smallSearch(Zk,Hm){Z7>Wk(N),need(N)C0;Zx visits=0;Yt stopped=Zs Z4 dfs=[&](Z4&&self,Pe,Zc Vq,ll Lk,ll Xb,Za g,Za e)->Yp{if((++visits&4095)Lb&&Zo>=Z0)stopped=Hl if(stopped||Xb>B)Zd;if(k==N Qi f=logq(g)-Za(Xb)/B-0.002*e;if(f>U8){s.W1 Wk);Ym}Zd;}Kh Ho!(Vq&Bg)&&Vn<k)Zd;Kh Y1(Vq&Bg)||(Jp&~Vq)||Vu>k Xv X0=k?Wk[k-1]:-1;Wk[k]=v;self(self,k+1,Vq|Bg,Lk+Ks,Xb+Vv*Lk+POUT[v]*Ks,g+sv(Pn,e+rv(Pn);}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;Ca exactWindowDP(Zk,Hm Y1 N<=15||J4;Zg<Z7>>C(N+1);Zg<ll>forcedO(N+1,L0)Xa maxC=0;Yj<=Hv){Kh Y1 Vn<k)forcedO[k]+=Ks;Ve Vu<k&&Vn>=k)C[k].K1;}maxC=Xj maxC,Wp C[k]Yk)Zr maxC>20)Zd;}Zg<Z7>>bitOf(N+1,Z7>(N,-1));Yj<=Hv)Zb Hz<Wp C[k]Yk;++b)Hx[C[k][b]]=b;Z4 Jq>{Yr St{Zj Vq;X4 X0;Za Qx;Zc Qy;};Zg<Zg<pair<X4,X4>>>Hc(N+1);Zg<Zg<St>>lay(2);lay[0].Zm{0u,-1,Bo,-1});Ua HSIZE=1<<20,MAX_ST=24000;Zg<Zv>hkey(HSIZE,Hn);Z7>hval(HSIZE,-1),Tq;Tq.reserve(16384);Yj<Hv Y1(k&7)Lb&&J4{}Xa B9=0,Jz=-1;Z7>elig;Kh)if(Vu<=k&&Vn>=k){elig.K1 Zr Vn==k Y1 Hx[v]>=0)B9|=1<<Hx[v];Y0 Jz=v;}}Zc szK=Wp C[k]Yk,nextBit[22]Yz Hz<szK;++b)nextBit[b]=bitOf[W5[C[k][b]];Yr EI{Zc v,ob,nb;Zj preq;};Zg<EI>einf;Cb:elig){Yt blk=Zs Zj preq Q4 u:Vz Y1 Qp<k Xv bu=Hx[u]Zr bu>=0)preq|=1u<<bu;Y0{blk=Hl Y9}X9!blk)einf.Zm{v,Hx[v],bitOf[W5[v],preq});}Z4&curL=lay[k&1];Z4&J0=lay[!(k&1)];J0.clear()Yz Wv:Tq){hkey[Wv]=Hn;hval[Wv]=-1;}Tq.clear()Yz si=0;si<Wp curL Yk;++si){Zh St&st=curL[si];Zj missM=K0 B9&~st.Vq;Zc nMiss=Qz(missM)+(Jz>=0?1:0)Zr nMiss>1)Zf ll Lk=forcedO[k];Zj mm=st.Vq,proj=0;Y5 mm Ya b=Xt(mm);mm&=mm-1;Lk+=O[C[k][b]]Xa nb=nextBit[b]Zr nb>=0)proj|=1u<<nb;}for(Zh Z4&ei:einf Hk=ei.v;if(ei.ob>=0&&((st.Vq>>ei.ob)&1u)T2 nMiss==1 Y1 Jz>=0 Y1 v!=Jz)Zf}Ve ei.ob<0||!((missM>>ei.ob)&1u))Zf X9(ei.preq&~st.Vq)!=0)Zf Zj nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Vi lk=st.X0>=0?(V3*sv(st.Pn V6(st.Pn):Bo;Za nv=st.Qx+lk-Zz*Za(Lk*Wt)*Xm;Zv Wl=((Zv)nm<<10)|(Zv)(v+1)Xa h=Jj Wl*0x9e3779b97f4a7c15ULL)>>(64-20));Y5 hkey[h]!=Hn&&hkey[h]!=Wl)h=(h+1)&(HSIZE-1)Zr hkey[h]==Hn){hkey[h]=Wl;hval[h]=Wp J0 Yk;Tq.Zm h);J0.Zm{nm,(X4)v,nv,si})Ld{Zc ix=hval[h]Zr nv>J0[ix].Qx){J0[ix].Qx=nv;J0[ix].Qy=si;}}}X9 J0.Xf)Zd{}Zr J0 Yk>MAX_ST){Ka(J0.Yl,J0.Yl+MAX_ST,J0.Qq,[](Zh St&a,Zh St&b){Zd a.Qx>b.Qx;});J0.U6(MAX_ST);}Hc[W5.reserve(J0 Yk)Zi Z4&v:J0)Hc[W5.emplace_back(v.X0,v.Qy);}Z4&fin=lay[N&1]Zr fin.Xf)Zd{}Xa bi Q4 i=1;i<Wp fin Yk;++i)if(fin[i].Qx>fin[bi].Qx)bi=i;Z7>ord(N)Xa ci=bi;V9=N;k>=1;--k){ord[k-1]=Hc[k][ci].Wz;ci=Hc[k][ci].Xw;Pd ord;}Vi Zz=V2;Zb it=0;it<5 Bf;++it Cr));Z4 p=Q6=V1 Vi prevBest=U8;Lj,0.5*(V2+Zz));Ve it>=1&&fabs(U8-prevBest)<Wj)Y9}}Zc main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;X8 TL=atof(envs("ROUTE_TL","4.75"));RNG Vb(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);readAll();N Pm;L0=Xu;B=Xu;Qv.U6(N);O.U6(N);L8.U6(N);POUT.U6(N);Bn=0;Vw){Qv[i]=readReal();O[i]=Xu;L8[i]=Xu;POUT[i]=Xu;Bn+=Qv[i];C5+=L8[i]*L0+O[i]*POUT[i];}SR.assign(Zq)N*N,0)P4]=Y2 Ce,100000u)P4]|=Y2 Ce,1000u)<<17;Zc M Pm;K4.W3,{});V7.W3,{})Yz e=0;e<M;e++Q0 Pm-1,v Pm-1;K4[u].K1;Vz.Zm u);}lo.U6(N);hi.U6(N);Vw){lo[i]Pm-1;hi[i]Pm-1;}U=Bn+100.0*(Hq);Xm=V2/Lc)B;Pg;Vw)Cm}Vi maxRowS Q4 Ui<N;a++Qi m Q4 Hz<N;b++)m=Xj m,sv(Qs);maxRowS+=m;}Td=Xj V2,Bn+0.7*maxRowS);toll=.15;slotPrices();K9(V2/Td);U0;Cx>Q8;Z7>edf=Kz[](Zc,W7 Vs(v);}Ls edf.Xf||!X3(edf)){V5 none(N,0);edf.clear();edfFrom(none,0,&edf);}Po"edf",edf}Ls N>1)Po"sidney",Q7(sidneyOrder(Y2 TL*0.14,Zo+0.55)))}Ls N>1)Po"nn",Kz[](Zc X0
,W7 X0<0?1e-9*Vs(v):wEdge(Pn;})})Vi Qu=Pi(N>1&&N<=600)Po"cc",Q7(cycleCoverPath(Qu))}Ls N>10)jointSeeds(Q8,Vb,TL*0.13);Zp Qa;Yt have=Zs Za bestSeedF=-Z8;ll Wh=numeric_limits<ll>::Xj)Zi Z4&[name,p]:Q8 Y1!X3(p))Zf ll c=V1 Vi f=scoreF(p);Yt better=!have||(c<=B&&(Wh>B||f>bestSeedF))||(c>B&&Wh>B&&c<Wh)Zr better){Qa.W1 p);have=Hl bestSeedF=f;Wh=c;}X9!have Y1!X3(edf))Zd 1;Qa.W1 edf);}Yx(Qa);Yt exact=N<=10&&smallSearch(Qa,TL*0.8)Zr N>=2&&!exact){exactBudget(Qa)Zr N<=15)exactBitmaskDP(Bh 0.30,Zo+0.6));Y0 exactWindowDP(Bh 0.25,Zo+0.45)Ls Qa.Xb>B){Hj(Qa,Vb,7,1,1e10,TL*0.2)Yz Ju=0;Ju<8&&Qa.Xb>B&&Zo<TL*0.18;++Ju)mergeChains(Qa,Vb,0,N,1e6)Yz restart=0;Qa.Xb>B&&Zo<TL*0.96;++restart){Zp Tr=Qa;if(restart%3==1){Zh Z4&p=Q8[Zu(Q8 Yk)].Xw;if(X3(p))Tr.W1 p);}budgetPhase(Tr,Vb,Y2 TL*0.96,Zo+TL*0.065)Ls Tr.Xb<Qa.Xb)Qa=Lx(Tr)Zr Qa.Xb>B)Hj(Qa,Vb,7,1+Zu(5),1e10,TL*0.96);}}Yx(Qa);{Zc mobility=0;U4)mobility+=hi[i]-lo[i]Vi cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;anneal(Qa,Vb,TL*(N<50?.962:cutoff),.7);Qa=Ue?Qa:Ko;if(N>=50&&!Ue Qi tm=Zo Zr Hs)net.solve(Bh.945,tm+TL*0.05));buildNetEdges()Vi preBF=U8;Ze Band w;w.apply(Qa,Vb,TL*.98)Zr Hs&&U8>preBF+Wj&&Zo<TL*.990){Qa=Ko;net.solve(Bh.992,Zo+TL*0.015),Ts,Hs-960));}}}Zp s=Ue?Qa:Ko;polish(s,TL*0.994)Zr!Ue&&Zo<TL){s=Ko;polish(s,TL);}}Q1&out=Ue?Qa.p:Ko.p;string buf Qk){buf+=to_string(out[Bp?Hq-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;}
