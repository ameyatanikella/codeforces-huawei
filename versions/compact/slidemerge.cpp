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
#define Zn elapsed()
#define Zo State
#define Zp WindowPenalty
#define Zq (size_t
#define Zr ;if(
#define Zs false;
#define Zt shortlist
#define Zu rng.range
#define Zv uint64_t
#define Zw size_t
#define Zx pressure
#define Zy price
#define Zz deadline
#define Z0 unsigned
#define Z1 best
#define Z2 range
#define Z3 auto
#define Z4 s.p
#define Z5 v=0;v<N;
#define Z6 Zg<Zc
#define Z7 Ze inline
#define Z8 numeric_limits<Za>::infinity()
#define Z9 Zb i=0;i
#define Ya ){Zc
#define Yb Zd Zs
#define Yc Ze void
#define Yd Zb u=0;u<N;u++)
#define Ye Zb u=0;u<N;u++
#define Yf s.invQG
#define Yg Zk,Zh Move&m
#define Yh s.pos
#define Yi .size()
#define Yj [505]
#define Yk begin()
#define Yl offerBest(s);
#define Ym Zb k=0;k
#define Yn s.PO
#define Yo Zb u=0;u<N;
#define Yp offerBest
#define Yq void
#define Yr Zd true;
#define Ys struct
#define Yt bool
#define Yu Zh Zk
#define Yv s.PP
#define Yw ;Zb
#define Yx ){if(
#define Yy width
#define Yz min(
#define Y0 BEST.p.empty()
#define Y1 else if(
#define Y2 count
#define Y3 precedenceBlock(s
#define Y4 next
#define Y5 (Zc a,Zc b
#define Y6 prefix
#define Y7 while(IN[IP]>='0'&&IN[IP]<=
#define Y8 while(
#define Y9 ;Zc
#define Xa sizeof(Zc)
#define Xb cost
#define Xc weight
#define Xd distance
#define Xe break;
#define Xf right
#define Xg )Zf Zc
#define Xh Ya a=m.a,b=m.b,c
#define Xi max(
#define Xj INV_B
#define Xk recent
#define Xl impossible
#define Xm 524287)
#define Xn __builtin_ctzll
#define Xo value
#define Xp diff
#define Xq fraction
#define Xr mainPass
#define Xs Zb j=0;j
#define Xt __builtin_ctz
#define Xu readInt()
#define Xv second
#define Xw m.type
#define Xx [&](Zc
#define Xy start
#define Xz front
#define X0 last
#define X1 left
#define X2 Z4[k]
#define X3 validOrder
#define X4 side
#define X5 int16_t
#define X6 preferred
#define X7 forbidden
#define X8 RNG&rng
#define X9 Zh Za
#define Va rng
#define Vb }if(
#define Vc total
#define Vd iters
#define Ve Ze Za
#define Vf Ze Zc
#define Vg 131071)
#define Vh scale
#define Vi ;Za
#define Vj else
#define Vk delta
#define Vl netEdgeTotal
#define Vm hi[v]
#define Vn &65535
#define Vo applyMove(s,m)
#define Vp mask
#define Vq -0.002*rv
#define Vr >>17)
#define Vs smithRatio
#define Vt before
#define Vu lo[v]
#define Vv PIN[v]
#define Vw considerRoute
#define Vx Zb Z5
#define Vy Zh Zc
#define Vz Yh[v]
#define V0 Va.Y4()
#define V1 Yw a=0;a
#define V2 pred[v]
#define V3 1.0/Xi 1.0,Qsum+
#define V4 1.0
#define V5 )Zf Za
#define V6 fullCost(p)
#define V7 slope
#define V8 Zg<char>
#define V9 a=0;a
#define Ua pred
#define Ub coalFwd
#define Uc Zb k
#define Ud constexpr Zc
#define Ue m.c
#define Uf x=Z4[a],y=Z4
#define Ug m.a
#define Uh Z9<N;i++
#define Ui Move
#define Uj __builtin_popcount
#define Uk empty()
#define Ul deltaF(s,m
#define Um (IN[IP++]-'0')
#define Un frac
#define Uo clamp(
#define Up dGi;s.Ei+=m.dEi;s.syncGE(
#define Uq coalBwd
#define Ur units
#define Us chain
#define Ut Za Zy,Za Zx
#define Uu Yn[b]-Yn[a]
#define Uv .001+38*Yz.01,Yf)
#define Uw s.at
#define Ux Z4[i
#define Uy prepareIncoming()
#define Uz Yv[b]-Yv[a]
#define U0 accepted
#define U1 makeCandidates()
#define U2 r.Z2
#define U3 IN[IP]==
#define U4 v:succ[u]
#define U5 Z9<N;++i
#define U6 Vx v++)if(rem[v]
#define U7 (Zc)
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
#define Wn key
#define Wo carry
#define Wp feasibleSamples
#define Wq Z7 Yt
#define Wr ;}Zc
#define Ws Uc=a;k<b;k++
#define Wt deltaBlock(s,m)
#define Wu Vv+O[v]*POUT[v]
#define Wv len
#define Ww =0;Zb
#define Wx pos
#define Wy cur
#define Wz depth
#define W0 BADN
#define W1 cells
#define W2 first
#define W3 size
#define W4 init(
#define W5 >>32)
#define W6 assign(N
#define W7 Zp::Xd
#define W8 k+1]
#define W9 s,m)
#define Qa Zc v){Zd
#define Qb Xb+=m.dC;s.Gi+=m.Up)
#define Qc rebuild
#define Qd prevDepth
#define Qe costPrice
#define Qf incumbent
#define Qg candidate
#define Qh 1ULL<<
#define Qi .jobs
#define Qj ){Za
#define Qk Va.uni()
#define Ql ;Ym<N;k++
#define Qm rank
#define Qn row
#define Qo swap
#define Qp prev
#define Qq hi[u]
#define Qr end()
#define Qs a,b)
#define Qt memcpy
#define Qu coverBound
#define Qw win
#define Qx val
#define Qy parent
#define Qz Ya u
#define Q0 Zh Z6>
#define Q1 ;memmove(p
#define Q2 cutoff=Xi 0.,ans.Wn-noise)-center
#define Q3 solveLinear(V7,Zy)Zr p.Uk)Xe ll c
#define Q4 repairToward
#define Q5 seeds
#define Q6 alpha
#define Q7 prior
#define Q8 feasibleMove
#define Q9 BEST
#define Ja from
#define Jb shift
#define Jc dueOrder
#define Jd layer
#define Je selected
#define Jf m.dGi
#define Jg Zc((
#define Jh m.dEi
#define Ji m.b
#define Jj Xk.Y2
#define Jk Yw Z5++v
#define Jl )Zh{Zd
#define Jm u,v)
#define Jn need[v]
#define Jo solveLinear=[&](Za V7,Za Zy)->Z6
#define Jp >>19)
#define Jq alternatives(s);U1;initQ(Zt);Uy
#define Jr pass
#define Js edgeScale
#define Jt coin
#define Ju span
#define Jv available
#define Jw mustFresh
#define Jx nxtL
#define Jy Ya v
#define Jz Y5){Zd
#define J0 Z4.data()
#define J1 s,Va,m
#define J2 Zn>=Zz)Zd
#define J3 refreshValues(s);refreshBad(s)
#define J4 v=0;Y7'9')v=v*10
#define J5 x=Z4[p1],y=Z4[p2
#define J6 Yg Xh=m.j,d=Ue+1
#define J7 bestV
#define J8 PREFN
#define J9 nth_element
#define Ka short
#define Kb netEdgeFreq
#define Kc netStrength
#define Kd job
#define Ke Ze Z6
#define Kf Ze Yt
#define Kg Vx++v
#define Kh lo[u]
#define Ki b=0;b
#define Kj r.Y4()
#define Kk Zi Zw i=0;i
#define Kl ;Zh Zj M=0x1FFFFu;Jf=Jg n1&M)
#define Km 56&15)<activeP&&na)u=active[(
#define Kn .001
#define Ko Mask
#define Kp m.dC
#define Kq p[k]
#define Kr O[v]
#define Ks Yh[u]
#define Kt w=0;w<W;w++
#define Ku y==x||y==x+1)Yb
#define Kv changed
#define Kw .000002
#define Kx ranking
#define Ky choices
#define Kz scheduleBy(
#define K0 (Zj)
#define K1 Zm v)
#define K2 Zk,Zp&w
#define K3 Xk.Y4[u][
#define K4 Zy=Yz 1e6,Zy*2.5+0.5);Y1 Zy
#define K5 succ
#define K6 flow
#define K7 remCount
#define K8 lambda
#define K9 precedenceSwap
#define Ha edgePrices
#define Hb credit
#define Hc gain
#define Hd trace
#define He high
#define Hf unit
#define Hg generation
#define Hh minbin
#define Hi improved
#define Hj costWeight
#define Hk frontierSearch
#define Hl (Za
#define Hm true;
#define Hn Za Zz
#define Ho ~0ULL
#define Hp )if(
#define Hq back()
#define Hr N-1
#define Hs template<class
#define Ht net.n
#define Hu Xr&&Zt
#define Hv Qw.Vc
#define Hw N;++k
#define Hx crossed[u]
#define Hy bitOf[k]
#define Hz pair<Zc,Zc
#define H0 temp+(b-a)
#define H1 Ya p1=Ug,p2=Ue
#define H2 Ui m Zr!propose(J1)V5 d=Ul
#define H3 ;Jh=Jg n1 Vr+(n2 Vr+(n3 Vr
#define H4 Jh+=Jg t Vr+(z Vr)-Jg l Vr
#define H5 Wo>=0?Wo:coins[V0&4095]/Wb
#define H6 (branch?Xv:Z1)
#define H7 Hl)Gi*0.001;E=Hl)Ei*0.001
#define H8 Zh Yg Xh=Ue,lenA=b-a,lenB
#define H9 seen
#define La ==0
#define Lb >>16
#define Lc ){Z3
#define Ld s.Xb
#define Le ]Zr v<0)Yb
#define Lf Yu,RNG&r,Ui&m
#define Lg ;Zj e=Zl[x][y]
#define Lh PIN
#define Li ctx
#define Lj ANC_W
#define Lk indeg
#define Ll place
#define Lm fresh
#define Ln merit
#define Lo extension
#define Lp chainStep
#define Lq )Zr
#define Lr Z7 Za
#define Ls Yb Zc
#define Lt dest]
#define Lu Zg<Za
#define Lv std::move
#define Lw refresh(s
#define Lx Z4.Yk
#define Ly Zy,Zx
#define Lz -1;Za
#define L1 tableQ[u]
#define L2 [i])
#define L3 i][j]
#define L4 Xx i,Zc j
#define L5 -Jg o1 Vr+(o2 Vr+(o3 Vr
#define L6 Zr t>Zz)Xe Za Un=(t-Xy)
#define L7 w=Xi 0,Xi LOK[j]-sh,HIK
#define L8 V4)Zy=Xi V4,0.5*(V4+Zy)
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
#define Ts Xi 0
#define Tt logq(G
#define Tu 0;Za
#define Tv ;}Vj
#define Tw Zc(Lh L2,X5(lo L2,X5(hi L2
#define Tx Ue+1
#define Ty tax[Wk
#define Tz .002*rv
#define T1 minv[j]
#define T2 )Zf if(
#define T3 invQ[v]
#define T4 a<0||b
#define T5 Ug=a;Ji
#define T6 Us[1]Qi
#define T7 w[Zq)a*n+nxt
#define T8 Ya L7[j]+sh));mx=Xi mx
#define T9 Vy W3=1<<N;Zg<ll>Li(W3
#define Ba rev
#define Bb bid
#define Bc gap
#define Bd }Yc
#define Be -Yn
#define Bf i+1
#define Bg Yz TL*
#define Bh &&Zn<Zz
#define Bi (1<<v)
#define Bj BADA[U2(W0)]
#define Bk p+x,Xa*y)
#define Bl s.Qc(Ug,Ue);
#define Bm SR[Zq)a*N+b]
#define Bn Jf+=Jg t&Vg+(z&Vg)-Jg
#define Bo Qsum
#define Bp 0.0
#define Bq mirrored
#define Br canBeAdj
#define Bs priority
#define Bt Ji-Ug,y=Tx-Ji,t Yj Zr x
#define Bu incoming
#define Bv smithWithin
#define Bw base
#define Bx copy
#define By cheapest
#define Bz crossVal
#define B1 shock
#define B2 scal
#define B3 timeoutR
#define B4 bound
#define B5 ratio
#define B6 __builtin_popcountll
#define B7 mergeChains
#define B8 begin
#define B9 earliest
#define Ca bestLast
#define Cb mustBitMask
#define Cc Zb v
#define Cd -Yv
#define Ce Yj Yj
#define Cf readMilli()
#define Cg Yu,X8
#define Ch BESTV[a]
#define Ci Yw m=1;m
#define Cj (e&Xm*Kn*Yf
#define Ck data0[i]={Zc(O L2,Tw
#define Cl i=Hr;i>=0;i--Qz=topo
#define Cm Kk<q Yi;i++)for(Z3&e
#define Cn 7)<oldP&&Jj>=4){v=K3
#define Co t,Xa*x)Tv{Qt(t,Bk Q1
#define Cp j++T8,w);sum+=w*Xc[j
#define Cq Qj V7=V3(Y0?s.G:Q9.G
#define Cr add
#define Cs ans
#define Ct skipWs()
#define Cu V1<N;a++
#define Cv (Vd&8191)La
#define Cw Zg<pair<string,Z6>>
#define Cx ++Jr){U5 Qj Z1=-1e6
#define Cy e.cap>Wl&&lvl[e.to]
#define Cz Yw X4=0;X4<2;X4++Ya
#define C0 Jk)Zb u:V2)Jn|=1<<u
#define C1 Jg o1&M)+(o2&M)+(o3
#define C2 [i]-res[j]:Xc[L3-Bb
#define C3 Yb Xw=2;T5=b;Ue=d-1
#define C4 ;Bn l&Vg+(h&Vg);H4+
#define C5 Vw(s,p)Zr c>B)K4>L8
#define C6 anchorCost
#define C7 PREF
#define C8 bias
#define C9 estimateT0
#define Pa backup
#define Pb center
#define Pc counts
#define Pd }Zd
#define Pe Zc k
#define Pf propagateWindows()
#define Pg 0;Zc
#define Ph 0;if
#define Pi };Ys
#define Pj w.Y6
#define Pk =U7 Xu
#define Pl X0,v)
#define Pm Q5.Zm{
#define Pn t-1]
#define Po Ux-1]
#define Pp w.Vk(s
#define Pq (k<64?a:b)
#define Pr ready.push({Vm,v})
#define Ps *Xj,-0.5*Vh,2.0*Vh
#define Pt Jz(T4<0)?Bp:Hl)(Bm
#define Pu Yx!(k&3)&&Zn>Tl)Xe
#define Pv Uc=Hr;k>=0;--k){Kq
#define Pw p=J0+Ug,x=Bt<y){Qt
#define Px x=Jr%2?Bb[i]:res[i
#define Py ;Zj l=sr(x,v),h=sr
#define Pz ,z=sr(y,v)C4(h Vr)
#define P0 Kk<Zq)N*N;i++)SR[i
Ys RNG{Zv s;explicit RNG(Zv x):s(x?x:88172645463325252ULL){}Zv Y4(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Za uni(){Zd(Y4()>>11)*(V4/9007199254740992.0)Wr Z2(Zc n){Zd U7(((Y4()W5*(Zv)K0 n)W5;}};Ze Zh char*envs(Zh char*k,Zh char*d){Zh char*v=getenv(k);Zd v?v:d;}Ze V8 IN;Ze Zw IP=0;Yc readAll(){IN.U8(1<<22);Zw Wv=0 Zi;;Yx Wv==IN Yi)IN.U8(IN Yi*2);Zw r=fread(IN.data()+Wv,1,IN Yi-Wv,stdin)Zr r==0)Xe Wv+=r;}IN.U8(Wv);IN.Zm 0);Bd Ct{Y8 IN[IP]&&(U3' '||U3'\n'||U3'\r'||U3'\t'||U3'\v'||U3'\f'))IP++;}Ze ll Xu{Ct;ll J4+Um;Zd v;}Ze Zj Cf{Ct;Zj J4+K0 Um;v*=1000;if(U3'.'){IP++;Zj Vh=100;Y7'9'){v+=Vh*K0 Um;Vh/=10;}Pd v;}Ve readReal(){Ct Vi J4+Um Zr U3'.'){IP++Vi f=0.1;Y7'9'){v+=Um*f;f*=0.1;}Pd v;}Vf N;Ze ll L0,B;Ze Lu>Qv;Ze Zg<ll>O,Lh,POUT;Ze Zg<Zj>SR;Ze Zg<Z6>>K5,Ua;Ke>lo,hi;Ve Bo,U;Z7 Zj sr Jz(T4<0)?0u:Bm;}Lr sv Pt&0x1FFFFu)*0.001;}Lr rv Pt Vr*0.001;}Lr logq(Za G){Zd U==0?Bp:log(Xi Bo+G,Wl));}Ve Xj=V4;Lr dlogqFast(Za G,Za invQG,Za dG Yx U==0)Zd Bp;if(invQG>V4||Bo+G+dG<V4)Zd Tt+dG)-Tt)Vi x=dG*invQG;if(x>=0.05||x<=-0.05)Zd Tt+dG)-Tt);Zd x*(V4-x*(0.5-x*(V4/3.0-x*0.25)));}Lr fastAccept(Za z Qj zc=z>-20.0?z:-20.0;zc=zc<Bp?zc:Bp;int32_t U9=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Qt(&r,&U9,sizeof r)Vi v=z>-20.0?Hl)r:Bp;Zd z>=Bp?V4:v;}Kf Bq;Ze ll C6;Ze ll fullCost(Q0&p){ll Li=0,c=C6;Zb a:p){c+=Lh[a]*Li;Li+=O[a];Pd c;Bd fullGEi(Q0&p,ll&Gi,ll&Ei){Gi=Ei=0;Ym+1<N;k++){Zj v=SR[Zq)Kq*N+p[W8];Gi+=v&0x1FFFFu;Ei+=v>>17;}Bd fullGE(Q0&p,Za&G,Za&E){ll Gi,Ei;fullGEi(p,Gi,Ei);G=H7;}Ve scoreF(Q0&p Qj G,E;fullGE(p,G,E);Zd Tt)-Hl)V6/Hl)B-0.002*E;}Kf X3(Q0&p Yx(Zc)p Yi!=N)Yb Z6>Wx(N,-1)Ql Yx Kq<0||Kq>=N||Wx[Kq]!=-1)Yb Wx[Kq]=k;}Yd{if(Wx[u]<Kh||Wx[u]>Qq)Yb Zb U4)if(Wx[u]>=Wx[v])Yb}Yr}Ys Data{Zc o,p;X5 e,l;};Ze Data data0 Yj;Ke>topo;Vf Lj=0;Ze Zg<Zv>L9,Ta;Wq isAnc Jz(L9[Zq)a*Lj+(b>>6)]>>(b&63))&1ULL;}Wq hasInter Y5){Zh Zv*da=&Ta[Zq)a*Lj],*ab=&L9[Zq)b*Lj]Yw w=0;w<Lj;++w)if(da[w]&ab[w])Yr Yb}Wq Br Jz a!=b&&!isAnc(Qs&&Xi lo[a]+1,lo[b])<=Yz hi[a]+1,hi[b])&&!hasInter(Qs;Bd Pf{Z6>Lk(N,0);Yd Zb U4)Lk[v]++;topo.clear();Z6>st;Yd if(!Lk[u])st.Zm u);Y8!st.Uk Qz=st.Hq;st.pop_back();topo.Zm u)Yw U4 Hp--Lk[v]La)st.K1 Wr W=(N+63)/64;Lj=W;Zg<Zv>desc(Zq)N*W,0),anc(Zq)N*W,0)Yw Cl[i]Yw U4){desc[Zq)u*W+v/64]|=Qh(v%64)Yw Kt)desc[Zq)u*W+w]|=desc[Zq)v*W+w];}}Uh Jy=topo[i]Yw u:V2){anc[Zq)v*W+u/64]|=Qh(u%64)Yw Kt)anc[Zq)v*W+w]|=anc[Zq)u*W+w];}}L9=anc;Ta=desc;Z3 members=[&](Zh Zg<Zv>&bs,Zc u){Z6>out;Zb Kt){Zv x=bs[Zq)u*W+w];Y8 x Ya b=Xn(x);out.Zm w*64+b);x&=x-1;}Pd out;}Yw round=0;round<4;round++){Yt Kv=Zs Zb Cl[i];Z6>d=members(desc,u)Zr d.Uk)Zf Z6>hs;Cc:d)hs.Zm Vm);sort(hs.Yk,hs.Qr)Y9 Z1=Qq Zi Zw k=0;k<hs Yi;k++)Z1=Yz Z1,hs[k]-U7(k+1)Lq Z1<Qq){Qq=Z1;Kv=Hm}}Uh Jy=topo[i];Z6>a=members(anc,v)Zr a.Uk)Zf Z6>ls;Zb u:a)ls.Zm Kh);sort(ls.rbegin(),ls.rend())Y9 Z1=Vu Zi Zw k=0;k<ls Yi;k++)Z1=Xi Z1,ls[k]+U7(k+1)Lq Z1>Vu){Vu=Z1;Kv=Hm}Vb!Kv)Xe}}Kf edfFrom(Zh V8&Tb,Zc Xy,Z6>*out=nullptr){Z6>Lk(N,0);Yd if(!Tb[u])Zb U4)Lk[v]++;Zg<Z6>>bucket(N+1);priority_queue<Hz>,Zg<Hz>>,greater<Hz>>>ready;Z3 release=Xx v,Pe Yx Vu<=k)Pr;Vj bucket[Vu].K1;};Yd if(!Tb[u]&&Lk[u]La)release(u,Xy)Yw k=Xy;k<N;k++){Cc:bucket[k])Pr;bucket[k].clear(Lq ready.Uk)Yb Z3[h,v]=ready.top();ready.pop(Lq h<k)Yb if(out)out->K1 Yw w:K5[v]Hp--Lk[w]La)release(w,k+1);}Yr}Hs Priority,class OnPick>Ke>Tc(Priority Bs,OnPick onPick){Z6>Bu(N),due(N),Wm;V8 Tb(N)Jk){Bu[v]=V2 Yi;++due[Vm];}Ym<Hw Ya Y2=0,cut=k Zi;cut<N;++cut){Y2+=due[cut]Zr Y2>=cut-k+1)Xe}Zc Z1=
-1,X0=k?Wm.Hq:Lz Xo=-Z8 Jk Yx Tb[v]||Bu[v]||Vu>k||Vm>cut||Vm<k V5 x=Bs(Pl Zr x>Xo){Z1=v;Xo=x;}Vb Z1<0)Zd{};Wm.Zm Z1);Tb[Z1]=1;--due[hi[Z1]]Yw v:K5[Z1])--Bu[v];onPick(Z1);Pd Wm;}Ke>Kz Zh function<Za(Zc,Zc)>&Bs){Zd Tc(Bs,[]U7{});}Ke>Q4(Q0&desired){Z6>Qm(N)Ql)Qm[desired[k]]=k;Zd Kz Xx,Qa-Hl)Qm[v];});}Ve Td=V4;Lr wEdge Jz sv(Qs-0.002*Td*rv(Qs;}Ve Vs(Qa Kr==0?1e18:Hl)Vv/Hl)Kr;}Ys Dinic{Ys E{Zc to;Za cap;Zc Ba;};Zg<Zg<E>>g;Z6>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Yq Cr Y5,Za c){g[a].Zm{b,c,U7 g[b]Yi});g[b].Zm{a,0,U7 g[a]Yi-1});}Yt bfs(Zc s,Zc t){fill(lvl.Yk,lvl.Qr,-1);lvl[s]=0;Z6>q{s}Cm:g[q[i]]Hp Cy<0){lvl[e.to]=lvl[q[i]]+1;q.Zm e.to);Pd lvl[t]>=0;}Za dfs(Zc v,Zc t,Za f Yx v==t)Zd f;Zb&i=it[v];i<U7 g[v]Yi;i++){E&e=g[v][i]Zr Cy==lvl[v]+1 Qj d=dfs(e.to,t,Yz f,e.cap)Lq d>Wl){e.cap-=d;g[e.to][e.Ba].cap+=d;Zd d;}}Pd 0;}Za K6(Zc s,Zc t Qj f=0;Y8 bfs(s,t)){fill(it.Yk,it.Qr,0);Y8 Za d=dfs(s,t,1e300))f+=d;Pd f;}V8 sourceSide(Zc s){V8 H9(g Yi,0);Z6>q{s};H9[s]=1 Cm:g[q[i]]Hp e.cap>Wl&&!H9[e.to]){H9[e.to]=1;q.Zm e.to);Pd H9;}};Ke>Bv(Zh V8&inSet){Z6>X1(N,0)Yw Z5 v++Hp inSet[v])Zb u:V2)if(inSet[u])X1[v]++;priority_queue<pair<Za,Zc>>pq;Vx v++Hp inSet[v]&&!X1[v])pq.push({Vs(v),-v});Z6>out;Y8!pq.Uk Jy=-pq.top().Xv;pq.pop();out.K1 Yw w:K5[v]Hp inSet[w]&&--X1[w]La)pq.push({Vs(w),-w});Pd out;}Ke>sidneyOrder(Hn){V8 rem(N,1)Y9 K7=N;Z6>out;Y8 K7>0 Bh){Z6>avail;U6){Yt ok=Hm Zb u:V2)if(rem[u]){ok=Zs Xe}if(ok)avail.K1 Wr zero=-1;Cc:avail)if(Kr==0){zero=v;Xe}if(zero>=0){out.Zm zero);rem[zero]=0;K7--;Zf}Zc J7=avail[0]Yw v:avail)if(Vs(v)>Vs(J7))J7=v;V8 A(N,0);A[J7]=1;Za K8=Vs(J7),Vh=1;U6)Vh+=Vv+K8*Kr Yw iter=0;iter<40;iter++Ya s=N,t=N+1;Dinic d(N+2)Vi Wx=0;U6 Qj w=Vv-K8*Kr Zr w>0){d.Cr(s,v,w);Wx+=w;}Y1 w<0)d.Cr(v,t,-w)Yw u:V2)if(rem[u])d.Cr(v,u,1e300);}Za f=d.K6(s,t)Zr Wx-f<=1e-9*Vh)Xe V8 X4=d.sourceSide(s),C(N,0)Vi sp=0,so=Pg cnt=0;U6&&X4[v]){C[v]=1;sp+=Vv;so+=Kr;cnt++;Vb!cnt||so<=0)Xe Za nl=sp/so;if(nl<=K8*(1+Wl))Xe K8=nl;A=C;}Z6>part=Bv(A)Yw v:part){out.K1;rem[v]=0;K7--;}Vb K7>0)Cc:Bv(rem))out.K1;Zd out;Bd jointSeeds(Cw>&Q5,X8,Hn){Zg<ll>extra(N*N),initial(N);Yo++u)Kg){ll inversion=Xi 0LL,Kr*Lh[u]-O[u]*Vv);extra[u*N+v]=inversion;initial[v]+=inversion;}X9 prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zi Za Zy:prices Yx Zn>Zz)Xe Z3 loss=initial;Z3 Xo=Xx X0,Qa wEdge(Pl/Td-Zy*Za(loss[v])/B+0.04*Qk/N;};Z3 picked=Xx u){Kg)loss[v]-=extra[u*N+v];};Z3 Wm=Tc(Xo,picked)Zr X3(Wm))Pm"joint",Lv(Wm)});}}Ke>assignment(Zh Lu>&w,Zc n,Za sign){X9 INF=Z8;Lu>u(n+1,0),v(n+1,0),minv(n+1);Z6>p(n+1,0),way(n+1,0);V8 used(n+1)Yw i=1;i<=n;i++){p[0]=i;Zc j0=0;fill(minv.Yk,minv.Qr,INF);fill(used.Yk,used.Qr,0);do{used[j0]=1;Zc i0=p[j0],j1=Tu Vk=INF;X9*Qn=&w[Zq)(i0-1)*n]Yw j=1;j<=n;j++Hp!used[j]Qj Wy=sign*Qn[j-1]-u[i0]-v[j]Zr Wy<T1){T1=Wy;way[j]=j0;Vb T1<Vk){Vk=T1;j1=j;}}Xs<=n;j++Hp used[j]){u[p[j]]+=Vk;v[j]-=Vk Tv T1-=Vk;j0=j1;}Y8 p[j0]!=0);do{Zc j1=way[j0];p[j0]=p[j1];j0=j1;}Y8 j0);Pd p;}Ke>cycleCoverPath(Za&Qu Ya n=N+1;X9 FORBID=-1e7;Lu>w(Zq)n*n,FORBID)Cu)Zb Ki<N;b++Yx!Br(Qs)Zf w[Zq)a*n+b]=wEdge(Qs;}Vx v++Yx Vu==0)w[Zq)N*n+v]=Ph(Vm==Hr)w[Zq)v*n+N]=0;}Z3 p=assignment(w,n,-1);Z6>nxt(n)Yw j=1;j<=n;j++)nxt[p[j]-1]=j-1;Qu Ww V9<n;a++)Qu+=T7[a]];Z6>cyc(n,-1);Z3 label=[&](){fill(cyc.Yk,cyc.Qr,-1)Y9 c Ww s=0;s<n;s++Hp cyc[s]<0 Ya x=s;Y8 cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;Pd c;}Y9 ncyc=label();Y8 ncyc>1 Qj Z1=-Z8;Zc ba=-1,bb=-1;Zb V9<n;a++Qj wa=T7[a]]Yw b=a+1;b<n;b++Hp cyc[a]!=cyc[b]Qj g=T7[b]]+w[Zq
)b*n+nxt[a]]-wa-w[Zq)b*n+nxt[b]]Zr g>Z1){Z1=g;ba=a;bb=b;}}}Qo(nxt[ba],nxt[bb]);ncyc=label();}Z6>path;Zb x=nxt[N];x!=N;x=nxt[x])path.Zm x);Zd path;}Ys Zo{Z6>p,Wx;Zg<ll>PO,PP;ll Xb=0,Gi=0,Ei=Tu G=0,E=0,invQG=V4;Yq syncGE(){G=H7;invQG=(Bo+G>=V4)?(V4/(Bo+G)):2.0;}Yq W4 Q0&perm){p=perm;Wx.W6,0);PO.W6+1,0);PP.W6+1,0);Qc(0,Hr);Xb=V6;fullGEi(p,Gi,Ei);syncGE();}Yq Qc(Zc a,Zc c){Uc=a;k<=c;k++){Wx[Kq]=k;PO[W8=PO[k]+O[Kq];PP[W8=PP[k]+Lh[Kq];}}Za F(Jl Tt)-Hl)Xb*Xj-0.002*E Wr at(Pe Jl(k<0||k>=N)?-1:Kq;}Pi Ui{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z7 Yq deltaBlock(Yu,Ui&m Xh=Ue;Zc pa=Uw(a-1),x1=Z4[a],xb=Z4[b-1],y1=Z4[b],yc=Z4[c],nc=Uw(c+1);Zj o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Kl+(n2&M)+(n3&M))-C1&M))H3)L5);ll OA=Uu,PA=Uz,OB=Yn[c+1]Be[b],PB=Yv[c+1]Cd[b];Kp=OB*PA-OA*PB;}Wq precedenceBlock(H8=c-b+1;if(lenA<=lenB){Ws)Zb y:K5[X2]Ya q=Yh[y]Zr q>=b&&q<=c)Yb}}Vj{Uc=b;k<=c;k++)Zb x:Ua[X2]Ya q=Yh[x]Zr q>=a&&q<b)Yb}}Yr}Wq feasibleBlock(H8=c-b+1;Ws)if(k+lenB>hi[X2])Yb Uc=b;k<=c;k++Hp k-lenA<lo[X2])Yb Zd Y3,m);}Z7 Yq applyBlock(Yg Ya*Pw(t,p,Xa*x)Q1,Bk;Qt(p+y,Co+y,p,Xa*x);Qt(p,t,Xa*y);}Bl}Z7 Yq deltaSwap(Yu,Ui&m H1;Zc J5],a=Uw(p1-1),b=Z4[p1+1],c=Z4[p2-1],d=Uw(p2+1);Zj o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Kl+(n2&M)+(n3&M)+(n4&M))-C1&M)+(o4&M))H3+(n4 Vr)L5+(o4 Vr);ll OM=Yn[p2]Be[p1+1],PM=Yv[p2]Cd[p1+1];Kp=(O[y]-O[x])*PM+O[y]*Lh[x]+OM*Lh[x]-O[x]*Lh[y]-OM*Lh[y];}Wq K9(Zh Yg H1,J5]Yw z:K5[x]Ya q=Yh[z]Zr q>p1&&q<=p2)Yb}Zb z:Ua[y]Ya q=Yh[z]Zr q>=p1&&q<p2)Yb}Yr}Wq Te(Zh Yg H1,J5]Zr hi[x]<p2||lo[y]>p1)Yb Zd K9(W9;}Z7 Yq applySwap(Yg){Qo(Z4[Ug],Z4[Ue]);Bl}Z7 Zc pickDist(X8 Yx N<=1)Zd 1;Zv r=V0;Zj hi32=K0(r W5,lo32=K0 r;Zc lim=(lo32<3435973837u)?Yz Hr,12):(Hr);Zd 1+U7(((Zv)hi32*K0 lim)W5;}Ze Zg<Z6>>X6;Ke>C7,J8;Ve res Yj,Bb Yj,Xc Ce,Q6,bPrice,Tf;Vf Wz;Ve tax Ce,toll;Ze ll prof Ce;Vf lowP Yj,highP Yj;Yc slotPrices(){Ye Ya l=0,n=0;ll a Yj Yw Z5 v++Hp u!=v Yx isAnc(Jm||Vm<=Kh)++l;Y1!isAnc(v,u)&&Vu<Qq)a[n++]=Kr*Lh[u]-O[u]*Vv;}sort(a,a+n);ll*p=prof[u];p[l]=0;Ym<n;++k)p[l+W8=p[l+k]+a[k]Y9 x=lowP[u]=Xi l,Kh),y=highP[u]=Yz l+n,Qq);ll Bw=*min_element(p+x,p+y+1)Yw k=x;k<=y;k++)Kq-=Bw;}Yd Vx v++Ya l=Xi lowP[u],lowP[v]-1),r=Yz highP[u],highP[v]-1)Zr l>r){Ty=1e5;Zf}Z3 f=Xx k){Zd prof[u][k]+prof[v][W8;};Y8 l<r Ya m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Vj r=m;}Ty=Xj*f(l);}Bd Ha(Za t){Q6=.72;bPrice=.55;Tf=.48;Wz=4;Yo++u)Kg)Xc[Wk=Br(Jm?sv(Jm*t-Tz(Jm-toll*Ty:-1e9;Zb Jr=0;Jr<Wz;Cx,Xv=Z1;Xs<N;++j Qj q=Jr%2?Xc[j]C2[j]Zr q>Z1)Xv=Z1,Z1=q;Y1 q>Xv)Xv=q;Vb Xv<-10)Xv=Z1<-10?0:Z1;Za&Px];x=.55*x+.45*(bPrice*Xv+(1-bPrice)*Z1);}}Bd alternatives(Yu){Zb Jr=0;Jr<2;Cx;Xs<N;++j Yx Yh[Jr%2?i:j]==1+Yh[Jr%2?j:i]V5 q=Jr%2?Xc[j]C2[j];Z1=Xi q,Z1);Vb Z1<-10 V5&Px];x=(x+Z1)*.5;}}Bd U1{X6.W6,{})V1<N;++a Lc&Qn=X6[a]Yw Ki<N;++b)if(Br(Qs)Qn.Zm b)Y9 Y2=Yz 24,Zc(Qn Yi));partial_sort(Qn.Yk,Qn.Yk+Y2,Qn.Qr,Xx x,Zc y){Zd Xc[a][x]-Q6*Bb[x]>Xc[a][y]-Q6*Bb[y];});Qn.U8(Y2);}C7.assign(Zq)N*24,0);J8.W6,0)V1<N;++a){J8[a]=U7 X6[a]Yi;Bx(X6[a].Yk,X6[a].Qr,C7.Yk+Zq)a*24);}}Ys LinkHistory{Zc Y4 Yj[16]Y9 Y2=0,slot=0;Yq save(Yu){U5)Y4[Ux]][slot]=Uw(Bf);slot=(slot+1)&15;Y2=Yz Y2+1,16);}};Ze LinkHistory Xk;Vf Ub Yj,Uq Yj;Vf trust Yj,active Yj,na;Vf rare,activeP;Ve conf,Q7;Yc updateCoalitions(Cg Yx N<4)Zd;Ve ev Yj,tmp Yj;Z9+1<N;++i Ya a=Ux],b=Ux+1];ev[i]=sv(Qs*Yf Vq(Qs Y9 freq=0;Xs<Jj;j++)freq+=Xk.Y4[a][j]==b;trust[a]=freq;ev[i]+=conf*(Kn+40*Yf)*freq/16.;tmp
[i]=ev[i];}na=0;trust[Z4.Hq]=0;Xs<N;j++Hp trust[j]<rare)active[na++]=j;Zc qidx=((Hr)*58)/100;J9(tmp,tmp+qidx,tmp+(Hr))Vi thr=tmp[qidx]Y9 Xy=0;U5 Yx Bf==N||ev[i]<thr||i-Xy+1>=16||!Zu(16)){Uc=Xy;k<=i;++k){Ub[X2]=i-k+1;Uq[X2]=k-Xy+1;}Xy=Bf;}}}Vf BADA Yj,W0=0;Ve BESTV Yj;Yc refreshBad(Yu){Ze pair<Za,Zc>Wn Yj;Zc n=0;Ym+1<Hw Ya a=X2,b=Z4[W8 Vi v=sv(Qs*Yf Vq(Qs;Wn[n++]={v-Xi v,Ch)-Tf*Bb[b],a};}W0=Xi 1,Yz n,N/10));J9(Wn,Wn+W0-1,Wn+n);Z9<W0;++i)BADA[i]=Wn[i].Xv;}Kf propose(Cg,Ui&m,Z0 Zt=0){Zv r0=V0;Zj b0=K0(r0 W5,b1=K0 r0;if(N>=5&&b0<(Zt?3650722201u:2018634629u)Ya x=U7(((Zv)b1*K0 N)W5,y;{Vy xb=Yh[BADA[((b1 Lb)*K0 W0)Lb]],msk=-U7((W0!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}Vy px=Z4[x];Zh Zj cs=Yz Zt?Zt:24u,K0 J8[px]);Zv r1=V0 Y9 prefDir=Ph(Zt&&Jj>=4&&(r1 W5<1073741824u Jy=Xk.Y4[px][Zu(Jj)Le y=Vz;}Y1!cs||K0(r1 W5<687194767u)y=U7(((Zv)K0 r1*K0 N)W5;Vj{Zj k1=1u+K0(((Zv)K0 r1*cs)W5 Y9 entry=C7[Zq)px*24+Zu(U7 k1)];y=Yh[entry&0xFFFF];prefDir=entry Lb;Vb Ku Zv r2=V0 Y9 glim=(Zt||K0(r2 W5<2576980378u)?Yz 6,N):N;Zc Bc=1+U7(((Zv)K0 r2*K0 glim)W5;Zh Yt lt=x<y;Yt sd=(r2&1ULL)!=Ph(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zr Zt&&((r2>>42)&7ULL)<3ULL Ya clen=sd?Ub[Z4[y]]:Uq[px];Bc=clen Wr a1=sd?x+1:Ts,x-Bc+1),b1p=sd?y:x+1,c1=sd?Yz Hr,y+Bc-1):y-1;Zc b2=sd?Yz x,y+Bc):Xi y+1,x-Bc+1);Xw=0;Ug=lt?a1:y;Ji=lt?b1p:b2;Ue=lt?c1:x;Wt;Yr}if(N>=3&&b1<1073741824u Ya p1=Zu(N),d=1+pickDist(Va),p2=p1+d;if(p2>=N)Yb Xw=1;Ug=p1;Ue=p2;Ji=-1;deltaSwap(W9;Yr}Zj rl=K0(V0 W5 Y9 Wv=1+(rl>=2362232013u)+(rl>=3435973837u)Zr rl>=3951369912u)Wv=4+Zu(5)Y9 d=pickDist(Va),i=Zu(N);Zh Yt fw=(V0&1ULL)!=0;Xw=0;Ug=fw?i:i-d;Ji=fw?i+Wv:i;Ue=fw?i+Wv+d-1:i+Wv-1;if(Ug<0||Ji<=Ug||Ue<Ji||Ue>=N)Yb Wt;Yr}Wq four(Cg,Ui&m,Zc Yy,Zc C8){Zv r=V0 Y9 x=Zu(N),y Zr(r&7)<2&&W0)x=Yh[BADA[Zu(W0)]]Y9 u=Z4[x]Zr(r&24)&&J8[u])y=Yh[C7[24*u+Zu(1+Zu(Yz 12,J8[u])))]Vn];Y1(r&32)&&Jj>=4 Jy=K3 Zu(Jj)Le y=Vz Tv y=Zu(N)Zr Ku Zc a=Yz x+1,y),c=Xi x+1,y)Y9 p=1+Zu(Yy),q=1+Zu(Yy)Zr(r&192)La)p=Ub[Z4[y]],q=Uq[u]Zr((r>>12)&15)<(Z0)C8)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q Tv b=a+p,d=c+q;if(T4>=c||d>N)C3;m.j=c;Z3 cross=L4 Ya x=Uw(i-1),y=Uw(j-1),v=Uw(i),w=Uw(j)Py(y,w),t=sr(x,w)Pz;};cross(a,c);cross(b,d);Kp=(Yn[d]Be[b])*(Yv[c]Cd[a])-(Yv[d]Cd[b])*(Yn[c]Be[a]);Yr}Wq fourPrec(Zh J6;Ws)Cc:K5[X2]Hp Vz>=b&&Vz<d)Yb Uc=c;k<d;k++)Cc:Ua[X2]Hp Vz>=b&&Vz<c)Yb Yr}Wq fourFeas(Zh J6;Ws)if(k+d-b>hi[X2])Yb Uc=c;k<d;k++Hp k+a-c<lo[X2])Ls step=d-c-(b-a)Zr step)Uc=b;k<c;k++Hp k+step<lo[X2]||k+step>hi[X2])Yb Zd fourPrec(W9;Bd fourApply(J6;Zc temp Yj;Z3 p=J0;Bx(p+a,p+b,temp);Bx(p+c,p+d,H0)Q1+a+(d-c),p+b,(c-b)*Xa);Bx(temp,H0,p+d-(b-a));Bx(H0,H0+(d-c),p+a);s.Qc(a,d-1);}Wq Q8(Zh Yg){Zd Xw==2?fourFeas(W9:Xw==0?feasibleBlock(W9:Te(W9;}Z7 Yq applyMove(Yg Yx Xw==2)fourApply(W9;Y1 Xw==0)applyBlock(W9;Vj applySwap(W9;s.Qb;}Lr deltaF(Zh Yg,Zc phase,Za Zy=V4 Yx phase==0)Zd-Hl)Kp*Xj;X9 v=dlogqFast(s.G,Yf,Hl)Jf*0.001)-Zy*Hl)Kp*Xj-Hl)Jh*2e-6;Zd(Ld+Kp>B&&Kp>0)?-Z8:v;}Ve C9(Cg,Zc phase Qj sum=Pg cnt Ww it=0;it<4000&&cnt<600;it++){H2,phase)Zr d<0&&isfinite(d)){sum+=-d;cnt++;}Pd cnt?(sum/cnt)/0.9:1e-6;}Ze Zo Q9;Ve Wa=-Z8;Yc Yp(Yu Yx Ld>B)Zd;Za f=s.F(Lq f>Wa){Wa=f;Q9=s;}Bd budgetPhase(Zk,X8,Hn){Zo By=s;Za T0=C9(s,Va,0),T=T0,Wb=V4/T,Xy=Zn Zi long it=0;Ld>B;it++Yx(it&255)La Qj t=Zn L6/Xi 1e-9,Zz-Xy);T=T0*pow(1e-4,Un);Wb=V4/T;}H2,0)Zr d<0&&Qk>=fastAccept(d*Wb)T2!Q8(W9)Zf Vo Zr Ld<By.Xb)By=s;}s=Lv(By);}Ys Zp{Ze Ud X7=1000000;Yt Wc=Zs Zc Vc=0,Y6 Yj={},D Yj,Wd Yj;alignas(32)X5 LOK[528],
HIK[528],Xc[528];Yq adjust(Yu){Ym<Hw Ya&w=Wd[X2];w=Uo w+(D[k]?2:-1),4,20);}W4 s);Ym<Hw)Y6[W8=Y6[k]+D[k];Vc=Y6[N];}Vf Xd(Zc v,Pe){Zd Xi{0,Vu-k,k-Vm});}Yq refresh(Yu,Pe Jy=X2;LOK[k]=Vu-k;HIK[k]=k-Vm;Xc[k]=Wd[v];D[k]=Xc[k]*Xd(v,k);}Yq W4 Yu){Ym<Hw)Lw,k)Wr Vt(Zh Ui&m Jl Vc?Y6[Tx]-Y6[Ug]:0;}Hs Reject>Yt run(Zc Ja,Zc to,Zc sh,Zc&Xp,Reject&We)Zh{Zb j0=Ja;j0<=to;j0+=16 Ya mx=0,sum=Ph(j0+15<=to){Zb j=j0;j<j0+16;Cp];}}Vj{Zb j=j0;j<=to;Cp];}Vb mx>8)Yb Xp+=sum;if(We(Xp))Yb}Yr}Hs Reject>Zc Vk(Zh Yg,Zc Tg,Reject We)Zh{if(Wc)Zd 0;Vy a=Ug,b=Ji,c=Ue;if(Xw==2 Ya j=m.j,d=c+1,z=-Tg Zr!run(a,b-1,d-b,z,We)||!run(j,c,a-j,z,We)||!run(b,j-1,d-j-b+a,z,We))Zd X7;Zd z;Vb Xw Ya Uf[c],u=Xd(x,c),v=Xd(y,a)Zr Xi Jm>8)Zd X7;Zd Xc[a]*u+Xc[c]*v-D[a]-D[c]Wr Xp=-Tg;if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)Zd X7 Zr!run(a,b-1,c-b+1,Xp,We)||!run(b,c,a-b,Xp,We))Zd X7;Zd Xp;}Yq Th(Zh Yg,Zc Xp Yx Wc)Zd;Vy was=Vc;Vc+=Xp;Vy a=Ug,c=Ue;if(Xw==1){Lw,a);Lw,c)Tv Uc=a;k<=c;++k)Lw,k)Zr Vc){Uc=was?a:0;k<=(was?c:Hr);++k)Y6[W8=Y6[k]+D[k]Zr was&&Xp)Uc=c+2;k<=N;k++)Y6[k]+=Xp;}}};Ve rent;Ze X9 blend=0.253,alive=1.29,valuePrice=1.16;Ze X9 drop=2.4;Yc rerank(Yu,Zc u Ya i=Ks,Y2=Tu r=1./(Uv)Vi Wn[24],Vh=0.002+100.0*Yf;Zc*Qn=C7.data()+24*u;Cc:X6[u]Ya j=Vz,p=Uw(j-1)Vi join=sv(Jm*Yf Vq(Jm,lost=sv(p,v)*Yf Vq(p,v)Y9 dv=W7(v,i+(i<j)),du=W7(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yn[j]Be[Bf],pm=Yv[j]Cd[Bf];dCv=Kr*pm-Vv*om;dCu=om*Lh[u]-pm*O[u]Tv{ll om1=Yn[Bf]Be[j+1],pm1=Yv[Bf]Cd[j+1],om2=Yn[i]Be[j],pm2=Yv[i]Cd[j];dCv=om1*Vv-pm1*Kr;dCu=O[u]*pm2-Lh[u]*om2;}Za penV=Vh*Yz 0.5,0.06*dv)+Uo 0.65*Za(dCv)Ps)Vi penU=Vh*Yz 0.5,0.06*du)+Uo 0.65*Za(dCu)Ps)Y9 entry=((penV<=penU?2:1)<<16)|v;Za forgone=p<0?0:lost-res[p]Vi Xo=join-rent*Ty-Tf*forgone-(1-Tf)*Bb[v]*Q6-Yz penV,penU)-Vh*(0.25*abs(i-j)/N)Zr p>=0)Xo-=Q7*Vh*(trust[p]/16.0)Zr v==X6[u].Xz())Xo+=.35*Vh;Za z=join*r,reg=z-(Bb[v]+res[u])*r,di=abs(Bf-j),fee=r*Ty Vi pu=dCu*(r*Xj),pv=dCv*(r*Xj)Vi Ll=Uo Yz pu+.1*du,pv+.1*dv),-1.,3.)Vi Qw=.29*Yz 8.,.2*Yz du,dv))-.74*Yz 1.,.2*du)-.54*Yz 1.,.2*dv)Vi Lm=1.9*z+3.02*reg-1.16*Xi 0.,reg)-1.18*forgone*r-1.37*Yz 1.,fee);Lm+=Qw-.4*Yz 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X6[u].Xz());Lm-=alive*(p>=0?trust[p]/16.:0.);Lm-=valuePrice*(.39*Uo pu,-1.,3.)+.25*Uo pv,-1.,3.)-.24*Uo Yz pu,pv),-1.,2.)+.71*Ll+.51*Uo Ll,0.,2.));Xo=(1.-blend)*Xo*(r*4.9)+blend*Lm-drop*(Bf==j)Y9 k=Y2++;Y8 k&&Wn[k-1]<Xo){Wn[k]=Wn[k-1];Qn[k]=Qn[k-1];--k;}Wn[k]=Xo;Qn[k]=entry;}}Ve initialExtraPrice(Yu Qj sum=Bp;Kg)sum+=abs(Za(Kr)*Yv[N]-Za(Vv)*Yn[N])*Xj;Zd Uo 0.003*N/(sum+0.1),0.45,4.0);}Vf tableQ Yj[32],slotsQ[25][32];Ze Zj Zl Ce;Yc fillQ(Zc u,Z0 sh Ya cs=Yz sh,(Z0)J8[u]);Z9<32;++i Ya h=slotsQ[cs][i];L1[i]=cs?C7[u*24+h]:u;}Bd initQ(Z0 sh){Z9<=N;i++)Zl[i][N]=Zl[N][i]=0;Uc=1;k<=24;++k Qj prob=0,g=Pg j Ww i=1;i<=k;++i)g+=V4/i;Z9<k;++i){prob+=g/k;g-=V4/(Bf);Y8 j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Yo++u){fillQ(u,sh)Jk)Zl[Wk=(sr(Jm&Vg+((sr(Jm Vr<<19);}}Vf oldP=2,GAP=6,coalP=3;Wq quick(Cg,Ui&m){Zv r=V0 Y9 u=Jg Zv(Zj(r))*N)W5 Zr Zc(r>>Km(r Lb Vn)*na)Lb];Y1(r&3)La&&W0)u=BADA[((r Lb Vn)*W0)Lb]Y9 x=Ks,e=L1[(r>>35)&31]Y9 v=e Vn;if(Jg r>>47)&Cn((r>>56)*Jj)>>8 Le e=v Wr y=Vz Zr Ku Yt X1=x<y;Yt X4=((e Lb)&&((r>>40)&3))?Yt(e Vr:Yt(r>>42&1)Y9 Bc=1+Jg(r>>50 Vn)*GAP)>>14)Zr Jg r>>43)&7)<coalP)Bc=X4?Ub[v]:Uq[u];{if(X4?(x+Zc(X1)<Vu-8||x+Zc(X1)>Vm+8):(y-Zc(X1)<Kh-8||y-Zc(X1)>Qq+8))Yb}Zc z=X4?y+Bc:x+1-Bc;Zc a=Ug=X1?Yz x+1,Ts,z)):y;Zc b=Ji=X1?(X4?y:x+1):Yz x,Xi y+1,z))Y9 c=X1?Xi y,Yz N,z)):x+1;Ue=c-1;Zc i
=a?Z4[a-1]:N,j=Z4[b-1],k=Z4[c-1],A=Z4[a],D=Z4[b],C=c==N?N:Z4[c];Zj g=Zl[i][D]+Zl[j][C]+Zl[k][A],h=Zl[i][A]+Zl[j][D]+Zl[k][C];Jf=Zc(g&Xm-Zc(h&Xm;Jh=Zc(g Jp-Zc(h Jp;Kp=(Yn[c]Be[b])*(Uz)-(Yv[c]Cd[b])*(Uu);Yr}Vf crossed Yj[6],xc Yj,scan;Ve term,Js;Ze X5 Ln Ce;Z7 Zc Bz(Yu,Zc a,Zc c Qz=Z4[a-1],v=Z4[c-1],Uf[c];Zd Ln[u][y]+Ln[v][x]-Ln[u][x]-Ln[v][y];Bd pairCuts(Yu,Zc u Ya a=Ks+1,n=0,k[6]Zr a<N)Zb z=0;z<J8[u];z++Ya b=Yh[C7[24*u+z]Vn]Y9 d=abs(b-a)Zr!b||d<2 Xg v=Z4[b-1],Uf[b]Y9 A=W7(x,b)+W7(y,a)Y9 B=W7(u,b-1)+W7(v,a-1)Y9 g=Bz(s,Qs-Zc(term*28000*Hl(d)/N+.16*Yz 9,Yz A,B)))Lq n>=6&&g<=k[5]Xg t=Yz n,5);Y8 t&&k[Pn<g)k[t]=k[Pn,Hx[t]=Hx[Pn,--t;k[t]=g;Hx[t]=y;n=Yz 6,n+1);}xc[u]=n;}Wq braid(Lf,Zc Yy,Zc C8 Qz=U2(N),x=Ks+1 Zr!xc[u]||x>=N)Ls y=Yh[Hx[U2(1+U2(xc[u]))]]Zr x>y)Qo(x,y)Zr!x||x+1>=y)Ls a=0,b=0,c=0,d=Tu Z1=-1e99;Xs<scan;j++){Zv w=Kj Y9 i=1+Jg(w W5*Yy)W5 Y9 k=(w&15)<(Z0)C8?i:1+Jg(w>>8 Vn)*Yy)Lb)Y9 A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zr!A||A<0||B>=C||D>=N Xg f=w&16?Bz(s,A,C):Bz(s,B,D);ll Xb=(Yn[D]Be[B])*(Yv[C]Cd[A])-(Yv[D]Cd[B])*(Yn[C]Be[A])Vi q=f-Xb*Js;if(q>Z1)Z1=q,a=A,b=B,c=C,d=D,Kp=Xb;Vb!a)C3;m.j=c;Z3 Cr=L4 Ya x=Po,y=Z4[j-1],v=Ux],w=Z4[j]Py(y,w),t=sr(x,w)Pz;};Cr(a,c);Cr(b,d);Yr}Ve coins[4096];Vf multiK,nShift;Wq fan(Lf,Za Wb,Za Zy,Za slack,Za&Wo){Zv a=Kj,b=Kj Y9 u=Jg Zv(Zj(a))*N)W5 Zr Zc(a>>Km(a Lb Vn)*na)Lb];Y1!(a&3)&&W0)u=BADA[((a Lb Vn)*W0)Lb]Y9 i=Ks+1,e=L1[a>>35&31],v=e Vn;if(Zc(a>>46&Cn(a>>56)*Jj>>8 Le e=v Wr j=Vz Zr i==j||i-1==j)Yb Yt X4=e Lb&&(a>>40&3)?Yt(e Vr:Yt(a>>42&1)Zr X4?W7(v,i-(i>j))>8:W7(u,j-(i<=j))>8)Ls x=i==N?N:Ux],y=!j?N:Z4[j-1];ll q=Yn[j]Be[i],p=Yv[j]Cd[i]Vi P=Xj*Zy*p,Q=Xj*Zy*q;Zc Bc=Zc(a>>43&7)<coalP?(X4?Ub[v]:Uq[u]):1+Jg(a>>50)*nShift)>>14)Y9 mn=i<j?(X4?j+1:0):j+1,mx=i<j?(X4?N:i-1):i-1;if(mn>mx)Ls k=X4?Yz mx,j+Bc):Xi mn,i-Bc);Zj l=Zl[Wk,h=Zl[u][x]+Zl[y][v];X9 Vh=Yf*Kn;Za th=1/Wb,Z1=Pg kept=-1;Zb t=0;t<multiK;t++Ya w=k+(X4?t:-t)Zr w>mx||w<mn)w=X4?mn+t-1:mx-t+1;if(w<mn||w>mx)Xe Zc o=w?Z4[w-1]:N,d=w<N?Z4[w]:N;Zj ge=l+Zl[y][d]+Zl[o][x],Tg=h+Zl[o][d]Y9 dg=Zc(ge&Xm-Zc(Tg&Xm,dr=Zc(ge Jp-Zc(Tg Jp Vi Jt=coins[b&4095]*th;Za z=slack+dg*Vh-dr*2e-6-(Yn[w]Be L2*P+(Yv[w]Cd L2*Q+Jt;if(z>Z1){Z1=z;Wo=Jt;kept=w;Jf=dg;Jh=dr;Xe}b>>=12;Vb kept<0)Yb k=kept;Ug=Yz{i,j,k});Ue=Xi{i,j,k})-1;Ji=i+j+k-Ug-Ue-1;Kp=(Yn[k]Be L2*p-(Yv[k]Cd L2*q;Yr}Vf maxBlock,extendC;Kf lift(Yg,Zp&w,Za Jt,Ut,RNG&r Xh=Tx;Yt Xf=b-a<c-b;if(Yz b-a,c-b)>4||c-a<3)Yb Zv keep[8]={};Z3&Qn=Xf?Ta:L9;Z3 Cr=Xx v Lc*p=&Qn[Lj*v]Yw z=0;z<Lj;z++)keep[z]|=p[z];}Y9 l=Xf?b:a,h=Xf?c:b;Uc=Xf?a:b;k<(Xf?b:c);k++)Cr(X2)Y9 p Yj,t Yj,n=0,f=0;Yt spread=extendC&&U2(16)<extendC;Zc Qp=-1;Zb d=0;d<h-l;d++Ya k=Xf?l+d:h-d-1,x=X2;Yt force=keep[x>>6]>>(x&63)&1 Zr!force&&spread&&k==Qp){force=Hm Cr(x);Vb force Yx n>=maxBlock)Yb t[n++]=x;if(spread&&((Xf?Ub[x]:Uq[x])>1))Qp=k+(Xf?1:-1)Tv p[a+f++]=x;Vb!n||!f)Yb if(Xf){Bx(Lx+a,Lx+b,p+a+f);Bx(t,t+n,p+c-n)Tv{Ti(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Bx(Lx+b,Lx+c,p+a+n)Wr dg=0,de=0,Vk=-w.Vt(m),u=Uw(a-1),v=u;ll po=Yn[a],dc Ww i=a;i<=c;i++Ya x=i==c?Uw(c):p[i],y=Uw(i);Zj j=sr(u,x),k=sr(v,y);dg+=Zc(j&Vg-Zc(k&Vg;de+=Zc(j Vr-Zc(k Vr;u=x;v=y;if(i==c)Xe Zc d=W7(x,i)Zr d>8)Yb Vk+=d*w.Wd[x];dc+=(po-Yn[Yh[x]])*Lh[x];po+=O[x];Vb Ld+dc>B||dg*Kn*Yf-de*2e-6-Zy*dc*Xj+Jt<=Zx*Vk)Yb Bx(p+a,p+c,Lx+a);s.Qc(a,c-1);Ld+=dc;s.Gi+=dg;s.Ei+=de;s.syncGE();w.Th(s,m,Vk);Yr}Ve B1[65536],therm,baseNoise;Vf lenG,keepG;Kf heatBath(Lf,Za Wb,Ut,Za&Wo Ya a=(W0&&U2(4)La)?(Yh[Bj]+1)%N:
U2(N)Y9 Wv=Yz N-a,U2(16)<keepG?Ub[Z4[a]]:1+U2(lenG))Y9 b=a+Wv,Uf[b-1],lo0=0,hi0=N-Wv;Zb i=a;i<b;i++Qz=Ux];lo0=Xi lo0,Kh-i+a);hi0=Yz hi0,Qq-i+a)Yw v:Ua[u]Hp Vz<a)lo0=Xi lo0,Vz+1)Yw U4)if(Vz>=b)hi0=Yz hi0,Vz-Wv);Vb lo0>hi0)Ls l=Uw(a-1),h=Uw(b);Z3 Xo=L4){Zj z=sr(i,j);Zd Zc(z&Vg*Yf*Kn-Zc(z Vr*2.e-6;}Vi Q6=Zy*Xj*(Uz),beta0=Zy*Xj*(Uu)Vi c0=Xo(l,x)+Xo(y,h)-Xo(l,h)-Q6*Yn[a]+beta0*Yv[a];Z0 Vp=Kj Vn;Za T=therm/Wb,ss=Pg Wx=Lz Z1=c0+T*baseNoise*B1[Kj Vn]-Yz 2.e-3,Zx*8)Yw k=lo0;k<=hi0+Wv;k++Yx(k>=a&&k<=b)||(k<a?k:k-Wv)<lo0||(k<a?k:k-Wv)>hi0 Xg i=Uw(k-1),j=Uw(k)Vi z=Xo(i,x)+Xo(y,j)-Xo(i,j)-Q6*Yn[k]+beta0*Yv[k]Vi nx=B1[(Vp+k)Vn]*T;if(z+nx>Z1)Z1=z+nx,Wx=k,ss=nx;Vb Wx<0)Yb Ug=Yz a,Wx);Ue=Xi b,Wx)-1;Ji=Wx<a?a:b;Wt;Wo=Xi 0.,ss);Yr}Vf invK,invQ Yj[12],nr Yj;Yc Uy{Vx v++Ya n=Tu Qm[12];Yd{if(Xc[Wk<-1e6 V5 x=Xc[Wk-Q6*res[u]Y9 t=Yz 11,n)Zr n==12&&x<=Qm[11])Zf Y8 t&&x>Qm[Pn)Qm[t]=Qm[Pn,T3[t]=T3[Pn,t--;Qm[t]=x;T3[t]=u;n=Yz 12,n+1);}nr[v]=n;}}Vf layers;Ve Tj,Lo,recovery;Ve weightR,limitR,pruneR,B2;Ze array<ll,3>oldKey[24];Vf Qd;Vf tick,B3;Ve caution;Vf dead Ce;Vf nextK,stepK;Z7 Yq turn(K2,Zh Ui&m,Zc Xp Yx w.Wc){Vo;Zd Wr*Pw(t,p,Xa*x)Q1,Bk;Qt(p+y,Co+y,p,Xa*x);Qt(p,t,Xa*y)Wr was=w.Vc;w.Vc+=Xp;Zc Xy=was?Pj[Ug]:0;ll o=Yn[Ug],r=Yv[Ug]Yw k=Ug;k<=Ue;k++Jy=X2;Z3&z=data0[v];Vz=k;Yn[W8=o+=z.o;Yv[W8=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Xc[k]=w.Wd[v];w.D[k]=b*Ts,Xi l,h));Pj[W8=Xy+=w.D[k];Vb w.Vc Yx!was)fill(Pj+1,Pj+Ug+1,0)Zr!was)fill(Pj+Ue+2,Pj+N+1,Xy);Y1 Xp)Uc=Ue+2;k<=N;k++)Pj[k]+=Xp;}s.Qb;}Kf Tk;Kf Lp(K2,Zh Ui&m,Za room,Ut,Zc Wz Yx Wz==Qd)Tk=Zs Zc Tg=w.Vt(m);oldKey[Wz]={Ld,s.Gi,s.Ei};Z3 no=[]U7{Yb}Y9 v=Pp,m,Tg,no)Zr v==w.X7)Yb turn(s,w,m,v);room-=v*Zx;Zc cuts[3]={Ug,Ug+Tx-Ji,Tx}Y9 g=Lz low=1e5;Uc:cuts)if(k&&k<N Ya x=Z4[k-1],y=X2 Lg Vi z=Cj-.002*((e Jp*Kn)-res[x]-Bb[y]Zr z<low)g=k,low=z;Vb g>0 Qz=Z4[g-1],v=Z4[g]Y9 limit=Yz J8[u],stepK)Y9 n=Yz invK,nr[v])Vi Z1=Wz?-Lo:0.,remain=Tu B4=Wz?-Lo-limitR*B2:0.;Za ceiling=Wz?pruneR*B2:0.;Ui more,Pa;Zc arg1=N,arg2=N;Zh Yt branch=Wz&&!Tk;Za Xv=Z1,Hb=0.;Zc Ju=limit+n;Zc trials=Ju?nextK:Pg z0=0,Wv=1;Zc a0=Z4[g-1],b0=Z4[g];Zj Tg=Zl[a0][b0]Yw t=0;t<trials;t+=2 Ya z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;Zc i=g,j=g;if(z<limit)j=Yh[C7[u*24+z]Vn];Vj i=Yh[T3[z-limit]]+1;Zc Bc=Wv Zr++z0==Ju)z0=0,++Wv;if(i==j||i==j+1 Xg a=Yz i,j),b=Xi i,j)Y9 xi=i==g?a0:Po,yi=i==g?b0:i==N?N:Ux],xj=j==g?a0:j?Z4[j-1]:N,yj=j==g?b0:Z4[j];Zj one=Zl[xi][yj],two=Tg+(i==g?Zl[xj][yj]:Zl[xi][yi]);ll po=Yn[i],pp=Yv[i],O2=Yn[j]-po,P2=Yv[j]-pp;Zc k0=i>j?Xi a+1,b-Bc):Ts,a-Bc),k1=i>j?Yz b-1,a+Bc):Yz N,b+Bc)Cz k=X4?k1:k0;if(k==a||k==b)Zf Ui h;Zc L=h.a=Yz a,k),D=Xi b,k),C=h.b=a+b+k-L-D;h.c=D-1;if(L==Ug&&D-1==Ue&&C==cuts[1]T2!w.Wc&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8)Xg xk=k?Z4[k-1]:N,yk=k<N?X2:N;Zj A=one+Zl[xj][yk]+Zl[xk][yi],Z=two+Zl[xk][yk];h.dGi=Zc(A&Xm-Zc(Z&Xm;h.dEi=Zc(A Jp-Zc(Z Jp;h.dC=(Yn[k]-po)*P2-(Yv[k]-pp)*O2;Za rem=room+h.dGi*Kn*Yf-Kw*h.dEi-h.dC*Zy*Xj;Zc d=w.Vt(h)Zr rem+Zx*d<=B4 Xg p=Pp,h,d,Xx z){Zd rem<=Zx*z+B4;}Lq p==w.X7||rem<=Zx*p+B4 V5 Qx=room+deltaF(s,h,1,Zy)Vi Hc=Qx-Zx*p;if(Hc<=B4)Zf array<ll,3>Wn{Ld+h.dC,s.Gi+h.dGi,s.Ei+h.dEi}Y9 ix=Wz;Y8 ix<=Qd&&oldKey[ix]!=Wn)ix++Zr ix<=Qd T2 Hc>0 Yx!Y3,h))Zf turn(s,w,h,p);Yr}{Z3 weak=Xx x,Zc y Yx x==N||y==N)Zd 0.;Za q=res[x]+Bb[y]Lg;Zd q-Cj+.002*((e Jp*Kn);}Vi opt=Xi{weak(xi,yj),weak(xj,yk),weak(xk,yi)});Hc+=Yz ceiling,weightR*opt)Zr Hc<=H6 Xg x=Z4[L],y=Z4[D-1]Zr tick-dead[x][y]<B3)Hc-=caution*B2;if(Hc<=H6||!Y3,h)T2 Hc>Z1 Yx branch
)Pa=more,Xv=Z1,Hb=remain;Z1=Hc;more=h;remain=Qx;arg1=x;arg2=y;}Y1 h.a!=more.a||h.b!=more.b||h.c!=more.c){Pa=h;Xv=Hc;Hb=Qx;}B4=Xi B4,H6-ceiling);}}Vb more.b Yx Lp(s,w,more,remain,Ly,Wz-1))Yr dead[arg1][arg2]=tick;if(Pa.b&&!Tk){Tk=Hm if(Lp(s,w,Pa,Hb,Ly,Wz-1))Yr}}}Ui inv;inv.a=Ug;inv.c=Ue;inv.b=cuts[1];inv.dC=-Kp;inv.dGi=-Jf;inv.dEi=-Jh;turn(s,w,inv,-v);Yb}Ys Survival{Zc H9=0,n Yj,X0 Yj;Yq Th(Yu){++H9 Ql Qz=X2,v=Uw(k+1)Zr n[u]&&X0[u]==v)n[u]++;Vj n[u]=1,X0[u]=v;}}Za strength Y5 Jl n[a]&&X0[a]==b?Yz 1.,Za(n[a])/Xi H9,1)):0.;}}Wf;Ys Trellis{using U64=Zv;Ze Ud M=3841,H=8192,K=12288,J=4096;Ys Arc{Ka v,Qp;Pi Front{Zc tail,Y4;Za score;Pi Set{U64 Wn;Zc head;ll Wg;U64 sig;Pi Map{Set W1[M+1]Y9 Y2=Pg Qn[H]={};X5 W2[4][J],Y4[4][M+1];Yq W4){Y2=0;memset(Qn,0,sizeof(Qn));memset(W2,0,sizeof W2)Wr slot(U64 x){Z0 g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Y8 Qn[g]&&W1[Qn[g]].Wn!=x)g=(g+1)&(H-1);Zd g Wr Cr(U64 x,U64 sig=0 Ya&i=Qn[slot(x)]Zr!i){i=++Y2;W1[i]={x,-1,0,sig}Yw Ki<4;b++Lc&w=W2[b][(sig>>(b*12))&(J-1)];Y4[b][i]=w;w=i;}Pd i;}}tables[2];Front line[2][K];Arc choice Yj[K];X5 p[M]Yj;U64 Wn[512],U9[M],tag Yj,Hd[M]Y9 n=Pg W3=3840;Za Xy=0.283,Y4=Xy;Trellis(){RNG r(93979)Yw z=0;z<512;z++){Wn[z]=(Kj&~511ull)|z;if(z<505)tag[z]=Kj&~(U64(J-1)<<((z&3)*12));}}Yq save(Yu,Za Un Yx Un<Y4||n>=W3||n>=M-1)Zd;copy_n(J0,N,p[n++]);Y4+=(.985-Xy)/W3;}Yq solve(Zk,Za Tl,Zc Wh=0,Za Zy=1.){copy_n(J0,N,p[n])Y9 r=n+1-Wh;Wi(U9,r,0);Wi(Hd,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->W4);x->W1[x->Cr(0)].head=0;u[0]={N,-1,0}Vi V7=Yf*Kn;Za Z1=Wl;Zc end=-1,idx=Lz Wo=0;Z3 w=[&]Y5){Zj h=Zl[a][b];Zd(h&Xm*V7-(h Jp*Kw;}Y9 by[M]Ql Pu y->W4)Yw j=0;j<r;j++Jy=p[j+Wh][k];U9[j]^=Wn[v];Hd[j]^=tag[v];by[j]=y->Cr(U9[j],Hd[j])Wr q=Pg ref=X2,Q7=k?Z4[k-1]:N;Wo+=w(Q7,ref)Be[k]*Lh[ref]*Xj*Zy;Zb h=1;h<=x->Y2;h++){Set&Ja=x->W1[h]Zr Ja.head<0)Zf Zb Ki<4;b++)Zb t=y->W2[b][(Ja.sig>>(12*b))&(J-1)];t;t=y->Y4[b][t]){U64 Xp=Ja.Wn^y->W1[t].Wn;Zc z=Xp&511 Zr(z&3)!=b||z>=N||Xp!=Wn[z]||lo[z]>k||hi[z]<k V5 Qx=-1e30;Zc arg Ww i=Ja.head;i>=0;i=u[i].Y4 Qj f=u[i].score+w(u[i].tail,z)Zr f>Qx)Qx=f,arg=i;}Qx-=Ja.Wg*Lh[z]*Xj*Zy;Set&to=y->W1[t];to.Wg=Ja.Wg+O[z]Zr q>=K)Zf choice[k][q]={(Ka)z,(Ka)arg};v[q]={z,to.head,Qx};to.head=q;if(t==by[r-1]Ya X0=k+1<N?Z4[W8:N;Za f=Qx-Wo+w(z,X0)-w(ref,X0)Zr f>Z1)Z1=f,end=k,idx=q;}++q;}Vb!q)Xe Qo(Jm;Qo(x,y);Vb end<0)Zd;Z3 Cs=Z4;Uc=end;k>=0;k--Lc a=choice[k][idx];idx=a.Qp;Cs[k]=a.v;Vb X3(Cs)&&scoreF(Cs)>s.F()+Wl Yx fullCost(Cs)<=B)s.W4 Cs),Yl Y1 Zy<2.5&&Zn<Tl)solve(s,Tl,Wh,Zy==1.?1.5:2.5);}}};Ze Trellis net;Ys Flow{Zv known Yj[8]={};X5 Qp Yj={},Ll Yj={}Y9 periods=Tu turn=1.,nov=1.,response=1.,switched=-1.;Yq observe(Yu,Za Xq Ya dif=0,Cr=0,dist=0 Ql Qz=X2,v=k==Hr?N:Z4[W8;Zv&Qn=known[u][v/64],h=Qh(v&63);dif+=v!=Qp[u];Cr+=!(Qn&h);Qn|=h;dist+=Yz 12,abs(Ll[u]-k));Ll[u]=k;Qp[u]=v;Vb++periods==1)Zd;Za z=dif+.03*N;turn+=.2*Hl(dif)/N-turn);nov+=.2*(Cr/z-nov)Vi movement=Uo dist/(9.*z)-(1.23-.46*Xq),-.55,.55);response=exp(0.5625*movement)Vi detect=nov;if(switched<0&&Xq<Tj&&Xq>=.18&&detect<0.07){switched=Xq;Tj=Xq;}}}K6;Ys Pivot{Zc mode=1,extent=12,outer=5;Zc every=2048,C8=5;Za heat=.35,Xy=.28;Ys Option{ll Xb;Za Wn;Zc cut,Hc,risk,Xp;Pi List{Option a[16]Y9 n,edge;Yq put(Option q Ya j=n++;Y8 j&&a[j-1].Wn<q.Wn)a[j]=a[j-1],--j;a[j]=q;}Pi Pick{Ui m;Zc mid=0,Xp=Tu Xo=0,Wn=0;};Ve jitter(Za amp,Z0 seed,Zc u,Qa amp*B1[((seed^Z0(u*509+v))*0x9e3779b9u)Lb];}Yt choose(Yu,Zh Zp&w,Zc h,Ut,Za Jt,Za scatter,Z0 seed,Pick
&Cs){List X1[41],Xf[41]Y9 sizes[2]={};X9 V7=Yf*Kn;Zh Yt clean=Bo+s.G>=1.;Vy f=Z4[h-1],t=Z4[h];Z0 Bw=Zl[f][t]Cz n=X4?N-h:h;Z3 groups=X4?Xf:X1;Zb Jb=0;Jb<=Yz n-1,extent);Jb++Ya i=X4?h+Jb:h-Jb;Zc u=X4?Ux]:Po Zr W7(u,h-1+X4)>8||(!Jb&&mode==2))Zf Z3&q=groups[sizes[X4]];q.n=0;q.edge=u Zr!Jb)q.put({0,0,h,0,0,0});Vj Zb Wv=1;Wv<=Yz n-Jb,outer);Wv++Ya c=X4?i+Wv:i-Wv;Ui m;Ug=X4?h:c;Ji=i;Ue=(X4?c:h)-1 Zr!Y3,m))Xe Zc Xp=Pp,m,w.Vt(m),[]U7{Yb}Lq Xp==w.X7 Xg p=c?Z4[c-1]:N,d=c<N?Z4[c]:N;Z0 Tg=Zl[p][d]+Zl[Po][Ux]];Z0 Lm=X4?Zl[p][t]+Zl[Po][d]:Zl[p][Ux]]+Zl[f][d]Y9 g=Zc(Lm&Xm-Zc(Tg&Xm,r=Zc(Lm Jp-Zc(Tg Jp;ll money=(Yn[Tx]Be L2*(Yv[i]Cd[Ug])-(Yv[Tx]Cd L2*(Yn[i]Be[Ug]);q.put({money,g*V7-r*Kw-money*Zy*Xj-Xp*Zx,c,g,r,Xp});Vb q.n)++sizes[X4];}}Zb V9<sizes[0];a++)Zb Ki<sizes[1];b++Lc&x=X1[a];Z3&y=Xf[b]Y9 u=x.edge,v=y.edge Zr(u==f&&v==t)||(mode==3&&u!=f&&v!=t))Zf Z0 e=Zl[Wk Y9 g=Zc(e&Xm-Zc(Bw&Xm,r=Zc(e Jp-Zc(Bw Jp Vi Pb=g*V7-r*Kw+Jt;Za noise=jitter(scatter,seed,Jm Vi Q2-1.e-12;Z9<x.n;i++Lc&l=x.a[i]Zr clean&&l.Wn+y.a[0].Wn<cutoff)Xe Xs<y.n;j++Lc&z=y.a[j]Zr clean&&l.Wn+z.Wn<cutoff)Xe Ui m;Ug=l.cut;Ue=z.cut-1;Ji=Ks+1;m.j=Vz;Jf=g+l.Hc+z.Hc;Jh=r+l.risk+z.risk;Kp=l.Xb+z.Xb;Zc Xp=l.Xp+z.Xp;Za d=Ul,1,Zy)-Zx*Xp;if(d+Jt<=0 V5 Vc=d+Jt+noise;if(Vc>Cs.Wn)Cs={m,h,Xp,d,Vc},Q2-1.e-12;}}Pd Cs.mid!=0;Bd apply(K2,Zh Pick&Cs Lc&m=Cs.m;Zc h=Cs.mid;Z3 b=Lx Zr Ji<h)rotate(b+Ug,b+Ji,b+h)Zr m.j>h)rotate(b+h,b+m.j,b+Tx);Bl s.Qb;w.Th(s,m,Cs.Xp);}Yt drive(K2,RNG&r,Za Wb,Ut Ya h=1+U2(Hr)Zr W0&&U2(8)<C8)h=Yz Hr,Yh[Bj]+1);Pick a;Z0 seed=Kj Zr!choose(s,w,h,Ly,coins[seed&4095]/Wb,heat/Wb,seed,a))Yb apply(s,w,a)Zr!w.Vc)Yl Yr}};Yc refreshValues(Yu){Zb V9<N;++a){Ch=-1e9;Zb c:X6[a])Ch=Xi Ch,sv(a,c)*Yf Vq(a,c)-Tf*Bb[c]);}Bd mirror(K2,Z0 Zt){Bq=!Bq;Qo(O,Lh);Qo(Ua,K5);Qo(L9,Ta);Ti(topo.Yk,topo.Qr);Uh Ya l=lo[i];lo[i]=Hr-hi[i];hi[i]=Hr-l;Ck};Qo(res[i],Bb L2;xc[i]=0;Xs<i;j++){Qo(SR[i*N+j],SR[j*N+i]);Qo(Ln[L3,Ln[j]L2;Qo(tax[L3,tax[j]L2;Qo(Xc[L3,Xc[j]L2;Qo(dead[L3,dead[j]L2;}}Zb t=0;t<Jj;t++Ya a Yj;Wi(a,N,-1);Ye Jy=K3 t]Zr v>=0)a[v]=u;}Yd K3 t]=a[u];}Z3 flip=[&](Zo&x){Ti(x.p.Yk,x.p.Qr);x.Qc(0,Hr);};Qo(Ub,Uq)Zr Wf.H9){Survival tmp{};tmp.H9=Wf.H9;Wi(tmp.X0,N,-1)Cu Ya b=Wf.X0[a]Zr b>=0)tmp.X0[b]=a,tmp.n[b]=Wf.n[a];}Wf=tmp;Vb K6.periods Ya Tg Yj;Wi(Tg,N,N)Cu){Tg[K6.Qp[a]]=a;K6.Ll[a]=Hr-K6.Ll[a];}copy_n(Tg,N,K6.Qp)Cu){K6.known[a][N/64]&=~(Qh(N%64))Yw Ki<a;b++Lc&x=K6.known[a][b/64];Z3&y=K6.known[b][a/64]Zr((x>>(b%64))^(y>>(a%64)))&1)x^=Qh(b%64),y^=Qh(a%64);}}}flip(s);flip(Q9);w.W4 s)Ql)Pj[W8=Pj[k]+w.D[k];Z9<Ht;i++)Ti(net.p[i],net.p[i]+N)Y9 lower Yj,upper Yj;Ye Ya a=Kh,b=Qq Yw v:Ua[u])a=Xi a,Vz+1)Yw U4)b=Yz b,Vz-1);lower[u]=a;upper[u]=b;}X9 local=.47,dis=.65,Xb=.72;Yd Vx v++Hp Xc[Wk>-100. Ya i=Ks,j=Vz;Z3 penalty=Xx a,Pe,Zc d Ya Wx=k-(d<k)Vi charge=Za((Yn[k]Be[d])*Lh[a]-(Yv[k]Cd[d])*O[a])*Xj;Zc Bc=Ts,Xi lower[a]-Wx,Wx-upper[a]));Zd Xb*Uo charge,-.4*B2,2.*B2)+dis*B2*Yz 1.,.24*Bc);}Vi fee=Yz penalty(u,j,i),penalty(v,Bf,j));Xc[Wk=sv(Jm*Yf-Tz(Jm-.075*Ty-local*(fee+B2*.55*abs(i-j)/N);}Jq;J3;}Ze Ud archEvery=32,archLen=5;Ze constexpr Za archStart=.29,archHeat=1.3;Kf arch(K2,RNG&r,Za Wb,Ut Qz=U2(N)Zr W0&&U2(3)La)u=Bj Y9 v=L1[U2(32)]Vn;if(U2(3)La&&nr[u]){v=u;u=T3[U2(Yz nr[v],5))]Wr b=Ks+1,c=Vz Zr b+2>c)Ls l=Yz b,1+U2(archLen)),q=Yz N-c,1+U2(archLen)Lq U2(2))l=Uq[u]Zr U2(2))q=Ub[v]Y9 a=b-l,d=c+q;if(a<0||d>N)Ls lo0=Xi{b+1,Kh-4,Vu-5}),hi0=Yz{c-1,Qq+6,Vm+5}Lq hi0<lo0)Yb ll L=Uu,R=Yn[d]Be[c],P=Uz,Q=Yv[d]Cd[c]Y9 Uf[d-1],i=a?Z4[a-1]
:N,j=d==N?N:Z4[d],f=Z4[b],t=Z4[c-1];Z0 Cr=Zl[i][f]+Zl[t][j]+Zl[Wk;Z0 sub=Zl[i][x]+Zl[u][f]+Zl[t][v]+Zl[y][j]Vi temp=archHeat/Wb;Za Z1=0;Pivot::Pick Cs;Zb h=lo0;h<=hi0;h++Ya k=Z4[h-1],z=Z4[h];Z0 A=Cr+Zl[k][x]+Zl[y][z],B0=sub+Zl[k][z];Ui m;T5=b;m.j=c;Ue=d-1;Jf=Zc(A&Xm-Zc(B0&Xm;Jh=Zc(A Jp-Zc(B0 Jp;Kp=(Yn[h]Be[b])*P-(Yv[h]Cd[b])*L+(Yv[c]Cd[h])*R-(Yn[c]Be[h])*Q;Za Hb=coins[Kj&4095]*temp;Za raw=Jf*Yf*Kn-Jh*2.e-6-Kp*Zy*Xj+Hb;if(raw+Zx*w.Vt(m)<=Z1)Zf Ui p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;Z3 no=[]U7{Yb}Y9 X1=Pp,p,w.Vt(p),no)Zr X1==w.X7 Xg Xf=Pp,p2,w.Vt(p2),no)Zr Xf==w.X7 V5 Xp=Ul,1,Zy)+Hb-Zx*(X1+Xf)Zr Xp<=Z1||!Y3,p)||!Y3,p2))Zf Z1=Xp;Cs={m,h,X1+Xf,Xp,Xp};Vb!Cs.mid)Yb Pivot::apply(s,w,Cs)Zr!w.Vc)Yl Yr}Ys Drift{Ka lag[32]Yj;Zc at=Tu ema=Lz observe(Yu,Zc n,Za goal,Zc Kv,Za Tm,Za Q6 Ya different=0,index=at++%n;Uh Qz=Ux],v=Uw(Bf);different+=lag[index][u]!=v;lag[index][u]=v;Vb at<=n)Zd 1.;Za B5=(different+.05*N)/(Kv+.05*N)Vi ref=(N*(1.-exp(-Tm*8192*n*.46/N))+.05*N)/(goal+.05*N)Vi rel=Uo B5/ref,.35,2.5)Zr ema<0)ema=rel;ema+=.17*(rel-ema);Zd pow(ema,Q6);}}drift;Yc anneal(Zk,X8,Hn,Za heat=V4,Za mu0=Bp Yx heat>.5&&N>=50)Ha(V3 s.G));X9 curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;Vy mode=1,Yy=4,C8=6;X9 factor=2.09,initprice=0.71,pEnd=0.747;scan=2;term=.6;Za qq=1./Td;Js=29000/(qq*100+.002);U5){xc[i]=0;Xs<N;++j)Ln[L3=Zc(Js*(qq*sv(i,j)-Tz(i,j)));}Js*=Xj;X9 live=0.874,kept=1.4,rho=.27,K8=.05;Za ema=-1;Zc hist Yj;Uh)hist[Ux]]=Uw(Bf);Vy chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Za&d:B1 Qj u=(Zu(1048576)+.5)/1048576.;d=-log(-log(u));}weightR=.9;limitR=.5;pruneR=.7;B2=Uv;layers=7;recovery=2.18;nextK=30;stepK=5;Tj=.34;X9 grantW=0.76,gateW=1,radiusW=1.5;Vy freq=8;caution=.6;B3=17;X9 lose=2.52;invK=stepK;if(invK&&N>=50)Uy Vi Xq=0;X9 ramp=lose*1.875,pivot=.018;Vy liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Z9<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP=5;conf=1.5;Q7=.06;rent=.05;Zh Yt adapt=N>=20,Xr=heat>0.5;if(Xr){Jj=Xk.slot=0;Wi(Ub,N,1);Wi(Uq,N,1);}Za Vh=0.001+38.0*Yz 0.01,Yf)Vi T0=adapt?Vh*(Xr?0.38:0.135):heat*C9(s,Va,1)Vi Tend=adapt?Vh*0.055:T0*1e-4;Za Wb=V4/T0,adj=Bp;long X0=Tu Xy=Zn,invDur=V4/Xi 1e-9,Zz-Xy);Yl long U0=0,Vd=0;Zp Qw;Zo peak;Za He=-Z8;Zc arcs=0 Zi Zh Z3&Qn:K5)arcs+=Zc(Qn Yi);Zh Z0 Zt=N<50?0u:(4*arcs<N?6:13);Vy fq=15-mode;if(Zt)initQ(Zt);Yt Tn=Hu&&Ld<=B;if(Tn){Wi(Qw.Wd,N,4);Qw.W4 s);Qw.Wc=Hm Yd if(Kh||Qq!=Hr)Qw.Wc=Zs}Za control=V4;Zc Wp=0;X9 extra=(Hu)?initialExtraPrice(s):Bp;Za Zx=Bp,Zy=V4;Z3 To=[&](){Tn=false Zr!Hv)Zd;Z3 p=Q4(Z4)Zr X3(p)&&V6<=B)s.W4 p);Vj s=Q9;Hv=0;Yl}Vi nextMerge=.625;Za reflect=.45;constexpr Za sens=.92,goalTune=1.1,startLag=.28;Ud tau=15;Ze Pivot dual;RNG pivotRng(Va.s^0xabb195c18ULL)Zi;;Vd++Yx(Vd&255)La Qj t=Zn;tick=1+B3+Zc(Vd>>10)L6*invDur;Xq=Un;if(Tn&&Un>=reflect&&Un<.956&&!(Vd&16383)){reflect+=.25;mirror(s,Qw,Zt);He=-1e20;Z3 invert=[](Z3 Qn Ya Qp Yj;Wi(Qp,N,-1);Uh)if(Qn[i]>=0)Qp[Qn[i]]=i;copy_n(Qp,N,Qn);};invert(hist);Ym<Yz tau,drift.at);k++)invert(drift.lag[k]);Vb Tn&&Un>=archStart&&!(Vd&(archEvery-1)))Xs<Xi 1,256/archEvery);j++)U0+=arch(s,Qw,Va,Wb,Ly)Zr Tn&&dual.mode&&Un>=dual.Xy&&Un<.982&&!(Vd&(dual.every-1))&&dual.drive(s,Qw,pivotRng,Wb,Ly))++U0;if(Hu&&Un>=.08+Wf.H9*.15)Wf.Th(s)Zr Hu&&!(Vd&16383))K6.observe(s,Un)Zr Hu Yx!Ht&&Un>=net.Y4){Ha(Yf);Jq;}net.save(s,Un);Vb Hu&&Un>=nextMerge&&Un<.975&&!Y0){nextMerge+=.085;Zo b=Q9;Za f=Wa;net.solve(b,Zz,Ts,Ht-960)
Lq Wa>f+Wl&&Wa-s.F()+Zx*Hv>(Zy-1)*(Q9.Xb-Ld)*Xj){s=Q9;if(Tn){Hv=0;Qw.W4 s);}}Vb N>=20&&(Vd&16383)La Yx!Vd||(Vd&Vg==0)J3;Vb Zt Yx Cv)updateCoalitions(s,Va)Zr Xr&&(Vd&4095)La Qj f=s.F(Lq f>He){peak=s;He=f;Vb(Vd&Vg==0){Xk.save(peak);He=-Z8;}Vb(Vd&511)La Qz=Jg Vd>>8)%N);rerank(s,u);rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,Zt);fillQ((u+1)%N,Zt);Vb Xr)Zy=V4+initprice*extra*Xi Bp,V4-Un/pEnd);Y1 mu0>Bp)Zy=V4+mu0*Xi Bp,V4-1.2*Un);Vb Tn Qj u=Un/stopsoft;if(u>=V4)To();Vj{if(Vd&&!Hv)++Wp;if(Vd&&Cv){control=Uo control*exp(.10*(CH*.18-Wp/32.0)),.04,4.0);Wp=0 Zr!Qw.Wc&&(Vd Vn)La)Qw.adjust(s);}Zx=Vh*.075*.25*control*pow(2.0/.075,u*u);}Vb adapt&&Vd&&Cv Qj rate=(U0-X0)/8192.0;Za decay=Zt&&Xr?fade:0.01;Za Tm=factor*(Zt?1.2:V4)*(Xr?0.019:0.003)*pow(decay,Un*(1+curve*(1-Un))*cooldown)Y9 changes=0;Uh Ya&h=hist[Ux]],v=Uw(Bf);changes+=h!=v;h=v;}Za goal=N*(1-exp(-kept*Tm*8192/N))Vi B5=changes/(goal+.02)Zr Hu){B5*=K6.response;if(Un>=startLag)B5*=goalTune*drift.observe(s,tau,goal,changes,Tm,sens);Vb ema<0)ema=B5;ema+=(B5-ema)*rho;Za step=Uo-K8*log(.025+live*ema+(1-live)*rate/(Tm+1e-6)),-.06,.06);adj=Uo adj+step,-1.8,V4);X0=U0;}Wb=V4/(T0*pow(Tend/T0,Un)*exp(adj));}Lo=recovery/Wb;Ui m;Za Wo=-1;if(Zt&&Vd%GRate==0 Yx!heatBath(J1,Wb,Zy,Tn?Zx:0,Wo))Zf}Y1 Zt&&(Va.s>>60)<(Z0)mode Yx!((Va.s&7)?braid(J1,Yy,C8):four(J1,Yy,C8)))Zf}Y1 Zt&&Jg Va.s>>60))<mode+fq Yx U7(Va.s>>48&15)<chance Yx!fan(J1,Wb,Ly*Yz 10,Hv),Wo))Zf}Y1!quick(J1))Zf}Y1!propose(J1,Zt)V5 d=Ul,1,Zy)Zr Tn Ya Tg=Qw.Vt(m)Vi Jt=H5;Z3 rescue=[&]Hl bump Yx Xw||Xq<pivot)Zd;Za grant=Jt*(lose+Xq*Xq*ramp)Zr Xq>=Tj+.01&&d+grant<=bump&&Jg Va.s>>34)&15)<freq Yx d+grant+radiusW*B2<=bump)Zd;Z3 loss=[&]Y5 Yx T4>=N)Zd 0.;Zc Uf[b]Lg;Zd res[x]+Bb[y]-Cj+(e Jp*Kw;}Vi opt=Xi{loss(Ug-1,Ji),loss(Ue,Ug),loss(Ji-1,Tx)});grant=gateW*grant+grantW*opt;Vb d+grant>bump&&Y3,m)){Qd=Xq>=Tj?layers:Ph(Lp(s,Qw,m,d+Jt,Ly,Qd)){++U0 Zr!Hv)Yl}}}Zr d+Jt+Zx*Tg<=0){rescue(0);Zf}Z3 We=Xx x){Zd d+Jt<=Zx*x;}Y9 Xp=Qw.Vk(s,m,Tg,We)Zr Xp==Zp::X7||We(Xp)Yx!Xw&&Xq>=pivot Ya z0=Z4[Ug],z1=Z4[Ji]Y9 pay=Qw.Wc?0:Qw.Xc[Ug]*Qw.Xd(z0,Ug+Tx-Ji)+Qw.Xc[Ji]*Qw.Xd(z1,Ug);rescue(Zx*(pay-Tg));}Zf Vb!(Xw==2?fourPrec(W9:Xw?K9(W9:Y3,m))Yx!Xw&&Zc(Va.s>>50&15)<liftR&&lift(s,m,Qw,Jt,Ly,Va)){U0++Zr!Hv)Yl}Zf Vb!Xw)turn(s,Qw,m,Xp);Vj{Vo;Qw.Th(s,m,Xp);}}Vj{if(d<0&&d+(H5)<=0 T2!Q8(W9)Zf Vo;}U0++Zr!Hv&&(d>0||Tn||Zy!=V4)&&Ld<=B)Yl}To();Yl W0=0;}Ze uint16_t Kb Ce;Vf Vl=0;Yc buildNetEdges(Yx!Ht){Vl=0;Zd;}U5)memset(Kb[i],0,sizeof(uint16_t)*N)Yw r=0;r<Ht;++r){Zh X5*Qn=net.p[r];Ym+1<Hw)Kb[Qn[k]][Qn[W8]++;}Vl=Ht;}Lr Kc Y5 Yx T4<0||a>=N||b>=N||!Vl)Zd Bp;Zd Yz V4,Za(Kb[a][b])/Vl);}Ys Band{using U64=Zv;Ys Ko{U64 a,b;Ko operator&(Ko x Jl{a&x.a,b&x.b};}Ko operator|(Ko x Jl{a|x.a,b|x.b};}Yq mark(Pe){Pq|=Qh(k&63);}Yq del(Pe){Pq&=~(Qh(k&63))Wr W2(Jl a?Xn(a):64+Xn(b)Wr pop(Yx a Ya i=Xn(a);a&=a-1;Zd i Wr i=Xn(b)+64;b&=b-1;Zd i;}Yt has(Pe Jl(Pq>>(k&63))&1 Wr Y2(Jl B6(a)+B6(b);}operator Yt(Jl a||b;}};Ze Ko Y6(Zc i){Zd{i<64?(Qh i)-1:Ho,i<=64?0ULL:(Qh(i-64))-1};}Ze Ud M=128,H=1<<16,W=1024,K=24;Ys Job{Zc at,to,early,late,Ja,X0,Wv,Zz;ll o,p;Ko Ua,pref;Pi Line{Ko rem,due;Zc tm,X0;Z0 hash;Za Xo;Pi Ed{Za raw,f;Z0 code;Zc src;Ka Kd;Pi Back{Ka father,Kd;}Y9 Yy=244,degree=15,Ju=112,cap=6;Za Qe=1.;Za fee=0.188,noise=.044,alpha0=.24,disp=.12;Zc cutbin[W*(K+8)]Vi margin=.11,bins=126;Za noise0[4096]Vi wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Yj={}Y9 tries=5,land=2;Za breadth=1.04,capRange=.6,wide=1.4;
Hz>select(Cg Ya n=Yz{N,126,Ju/2+Zu(Ju)}Lq Qk>=chance Ya Xy=Zu(N-n+1)Zr Zu(5)La)Xy=Zu(2)?0:N-n;Wi(brk,N,1);Zd{Xy,Xy+n}Wr Y2=Yz land,(n+10)/11)Vi Hf=Uv,cash Yj,Qx Yj;Zc Kx Yj,Pb[2]Y9 X1=N,Xf Ww i=1;i<N;i++Ya a=Po,b=Ux]Vi ev=sv(Qs*Yf-Tz(Qs;cash[i]=(ev-grip*(res[a]+Bb[b]))/Hf+mix*(Vl?Kc(Qs:Wf.strength(Qs);Kx[i-1]=i;}cash[0]=.5;Za g=1.e6;Zc W2=Zu(N),Xv=Zu(N)Yw r=0;r<tries;r++Ya i=1+Zu(Hr),a=Po Y9 num=Yz J8[a],14)Zr!num Xg u=X6[a][Zu(num)]Y9 j=Ks Zr!j||abs(j-i)<n/6||abs(j-i)>capRange*N V5 b=cash[i]+cash[j]+(res[a]+Bb[u]-sv(a,u)*Yf+Tz(a,u))/Hf;if(b<g)W2=i,Xv=j,g=b;}Pb[0]=W2;Pb[1]=Xv;Za fuzz=wobble*(.5+Qk)Vi w=wide*Yz N,Xi n,Zc(n*(1+Qk))))Yw i=1;i<N;++i Ya d=N;Xs<Y2;j++)d=Yz d,abs(i-Pb[j]))Vi z=(d*Y2-.42*n)/w;Za near=z;Qx[i]=near+breadth*cash[i]-fuzz*B1[V0 Vn];brk[i-1]=0;}J9(Kx,Kx+n-1,Kx+Hr,[&]Jz Qx[a]<Qx[b];});Ym<n-1;k++Ya i=Kx[k];X1=Yz i,X1);Xf=Xi i,Xf);brk[i-1]=1;}X1=Ts,X1-1);Xf=Yz N,Xf+1)Zr X1<n/6)X1=Ph(N-Xf<n/6)Xf=N;Zd{X1,Xf}Wr Hg=0,tab[H]={},loc[H],own Yj,Jc[M],Ur;Z0 Wn[M]Vi Xo[M][M],share[M],Q7[M],V7,Hf;ll po[M],pp[M]Y9 pi[M];Job Kd[M];Ed pool[W*(K+8)];Line Xz[W],after[W];Back route[M][W];Band(){RNG gen(212733)Zi Z3&x:Wn)x=gen.Y4();}Za w Y5)Zh{Zj e=Zl[a][b];Zd(e&Xm*V7-(e Jp*Kw;}Yq prepare(Cg,Zc l,Zc r,Yt Ba){Hf=Uv;V7=Yf*Kn;Zc m=0;Wi(own,N,-1)Yw i=l;i<r;Ya j=Bf;Y8 j<r&&!brk[j-1])++j;Job&z=Kd[m++];z.at=i;z.to=j;i=j;}Ur=m;if(Ba)Ti(Kd,Kd+m);po[0]=pp[0]=pi[0]=0;Z9<m;i++Lc&z=Kd[i]Y9 a=z.at,b=z.to;Zc low=0,He=N;Ws Qz=X2;own[u]=i;low=Xi low,Kh-k+a);He=Yz He,Qq-k+a);}z.Wv=b-a;z.early=Ba?r-He-z.Wv:low-l;z.late=Ba?r-low-z.Wv:He-l;z.o=Uu;z.p=Uz Zr Ba)Qo(z.o,z.p);z.Ja=Z4[Ba?b-1:a];z.X0=Z4[Ba?a:b-1];po[Bf]=po[i]+z.o;pp[Bf]=pp[i]+z.p;pi[Bf]=pi[i]+z.Wv;Jc[i]=i;}sort(Jc,Jc+m,L4){Zd Kd[i].late<Kd[j].late;});Z9<m;i++)Kd[Jc[i]].Zz=i;Zc Vt=l?Z4[l-1]:N,Y4=r<N?Z4[r]:N;Kd[m].X0=Ba?Y4:Vt;Kd[m].Ja=Ba?Vt:Y4;Z3 arc=[&]Jz Ba?w(b,a):w(Qs;}V1<=m;a++Qz=Kd[a].X0,b=a==m?0:a+1,v=Kd[b].Ja;Za z=arc(Jm;Q7[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(Ba?Bb[u]-res[v]:res[u]-Bb[v]))+alpha0*(Ba?Bb[u]:res[u]));}Z9<=m;i++){Job&d=Kd[i];d.pref={};d.Ua={}Zr i<m)Uc=d.at;k<d.to;k++Jy=X2 Yw a:(Ba?K5[v]:V2)Hp own[a]>=0&&own[a]!=i)d.Ua.mark(own[a]);}Za Qm[K]Y9 nn=0,ind[K]Y9 k=i==m?0:Bf;Xs<=m;j++Qj Vk=arc(d.X0,Kd[j].Ja)-Q7[j]+share[j?j-1:m]-share[i];Xo[L3=Vk/Hf;if(Vl&&j!=m&&j!=i&&j!=k Qj ns=Ba?Kc(Kd[j].Ja,d.X0):Kc(d.X0,Kd[j].Ja)Zr ns>0.01)Vk+=0.12*Hf*ns;Vb j==m||j==i||j==k V5 z=Vk-disp*Hf*(.014*abs(pi[k]-pi[j])+.2*Yz 4,Xi{0,Kd[j].early-pi[k],pi[k]-Kd[j].late}))Lq nn==degree&&Qm[nn-1]>=z Xg t=Yz nn,degree-1);Y8 t&&Qm[Pn<z)Qm[t]=Qm[Pn,ind[t]=ind[Pn,--t;Qm[t]=z;ind[t]=j;nn=Yz nn+1,degree);}Xs<nn;j++)d.pref.mark(ind[j]);}}Yq scan(Zk,X8,Zc l,Zc r,Yt Ba,Za Tl){prepare(s,Va,l,r,Ba)Y9 m=Ur;Line*x=Xz,*y=after;x[0]={Y6(m),Y6(m),0,m,0,0}Y9 n=1,Z1=-1,ix=Tu He=1.e-12,low=-1.;Zc owner=0,id0=Lz ev=fee*Hf*(.4+1.2*Qk),eta=noise*Hf*1.7*Qk Vi inv=Qe*Xj/Hf;ev/=Hf;eta/=Hf;Z9<4096;i++)noise0[i]=eta*B1[V0 Vn];Ym<m&&n;k++Pu Zc num=0;Hg++Y9 Pc[256]={}Vi floor=low-margin;Ko suffix={~Y6(k+1).a&Y6(m).a,~Y6(k+1).b&Y6(m).b}Yw j=0;j<n;j++Lc&t=x[j];Ko a=t.rem;Zc w=Jc[t.due.W2()],expires=Kd[w].late,at=t.tm;if(expires<at Xg v=t.X0;Ko heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Y9 gaps=heads.Y2();Ko Ky=(heads|Kd[v].pref)&a;Zc Bw=heads.W2(Lq Bw+1<m&&a.has(Bw+1))Ky.mark(Bw+1)Zr expires==at)Ky={},Ky.mark(w);Y8 Ky Ya i=Ky.pop();Z3&z=Kd[i]Zr z.early>at||z.late<at||(i!=w&&expires<at+z.Wv)||(z.Ua&a)Xg g=gaps+Zc(i&&a.has(i-1)
)+Zc(a.has(Bf))-1;if(g>cap)Zf ll C=Ph(i!=Bw){Ko b=a&Y6(i);Y8 b Qz=b.W2()Y9 e;if(u<64){U64 U9=(~b.a)&(Ho<<u)Zr U9){e=Xn(U9);b.a&=(Ho<<e)Tv{e=64;b.a=0;}}Vj{U64 U9=(~b.b)&(Ho<<(u-64));e=64+Xn(U9);b.b&=(Ho<<(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Za d=t.Xo+Xo[v][i]-C*inv;Ko tail=a;tail.del(i)Zr tail.a==suffix.a&&tail.b==suffix.b Qj Xb=d+Xo[i][W8 Zr Xb>He)He=Xb,Z1=k,owner=j,id0=i;}Z0 h=t.hash^Wn[i]Y9 b=(h+Wn[i]*13585u)Lb;Za fit=d-ev*g+noise0[V0&4095]Zr fit<floor&&n>Yy/2&&h!=0 Xg e;if(tab[b]==Hg&&pool[loc[b]].code==h&&pool[loc[b]].Kd==i){e=loc[b]Zr d<=pool[e].raw)Zf Pc[cutbin[e]]--Tv tab[b]=Hg,loc[b]=e=num++Y9 bin=84+Zc(Uo(fit-low)*bins,-84.,171.));Pc[bin]++;cutbin[e]=bin;pool[e]={d,fit,h,j,(Ka)i};}}Zc cap=Yy,Hh=255;Y8 Hh>0&&cap>Pc[Hh])cap-=Pc[Hh--]Zr num>=Yy)low+=(Hh-84)/bins;Vj low=Xi-2.5,low-.2);n Ww V9<num&&n<Yy;a++Ya b=cutbin[a]Zr b<Hh||(b==Hh&&--cap<0)Xg j=n++;Z3&c=pool[a]Y9 i=c.Kd;Z3&z=Kd[i];Z3&t=y[j];t=x[c.src];route[k][j]={(Ka)c.src,(Ka)i};t.Xo=c.raw;t.rem.del(i);t.due.del(z.Zz);t.tm+=z.Wv;t.X0=i;t.hash=c.code;}Qo(x,y);Vb Z1>=0 Ya ids[M];ids[Z1]=id0;ix=owner;Uc=Z1-1;k>=0;k--Lc z=route[k][ix];ids[k]=z.Kd;ix=z.father;}Z3 p=Z4;Zc a=Ba?r-pi[Z1+1]:l;Ym<=Z1;k++Lc&z=Kd[ids[Ba?Z1-k:k]]Yw j=z.at;j<z.to;j++)p[a++]=Z4[j];Vb!X3(p))Zd;if(V6>B)Qe=Yz 32.,Qe*1.35);Vj{Qe=Xi 1.,Qe*.91)Zr scoreF(p)>s.F()+1.e-12)s.W4 p),Yl}}}Yq apply(Zk,X8,Za Tl){Y8 Zn<Tl Lc[l,r]=select(s,Va)Y9 a=r-l;scan(s,Va,l,l+a,Zu(2),Tl);}}};Yc polish(Zk,Hn){Z6>firstSucc(N),lastPred(N);Yt Hi=Hm Y8 Hi Bh){Hi=Zs Zb V9<N Bh;a++)Zb Wv=1;Wv<=4;Wv++)Zb dir=0;dir<2;dir++)Zb d=1;d<N;d++){Ui m;Xw=Ph(dir==0){T5=a+Wv;Ue=Ji+d-1 Tv{Ji=a;Ue=a+Wv-1;Ug=a-d;Vb Ug<0||Ue>=N||Ji>Ue)Xe Wt Zr Ul,1)>Wl&&Q8(W9){Vo;Hi=Hm}Vb Zn>=Zz)Xe U5 Ya fs=N,lp=-1;Cc:K5[Ux]])fs=Yz fs,Vz)Yw u:Ua[Ux]])lp=Xi lp,Ks);firstSucc[i]=fs;lastPred[i]=lp;}Zb V9+2<N Bh;++a Ya x=Z4[a],cMax=Yz{Hr,hi[x],firstSucc[a]-1})Yw c=a+2;c<=cMax;++c Ya y=Z4[c]Zr lo[y]>a||lastPred[c]>=a)Zf Ui m{};Xw=1;T5=-1;Ue=c;deltaSwap(W9 Zr Ul,1)>Wl&&Te(W9){Vo;Hi=Hm Xe}}}}Yl}Yc Vw(Zo&Qf,Q0&Wm){Zo Qg;Qg.W4 Wm);Yt improves=Qf.Xb>B?Qg.Xb<Qf.Xb:Qg.Xb<=B&&Qg.F()>Qf.F()+Wl;if(improves&&X3(Wm)){Qf=Lv(Qg);Yp(Qf);}Bd B7(Zk,X8,Zc X1,Zc Xf,Za Hj){Ys Chain{Z6>jobs,required;Zg<ll>Wg{0};}Us[2];Z6>color(N,-1),Qm(N,0)Y9 X4=0;Vy run=1+Zu(6)Yw k=X1;k<Xf;Ya Tl=Yz Xf,k+1+Zu(run))Zi;k<Tl;++k Jy=X2;Chain&c=Us[X4];color[v]=X4;c Qi.K1;Qm[v]=Zc(c Qi Yi);c.Wg.Zm c.Wg.Hq+Kr);}X4^=1;Vb T6.Uk)Zd;Zb d=0;d<2;++d)Cc:Us[d]Qi Ya need Ww u:V2)if(color[u]==1-d)need=Xi need,Qm[u]);Us[d].required.Zm need);}Vy n0=Us[0]Qi Yi,n1=T6 Yi,Tp=2*(n1+1);X9 Xl=-1e100;Lu>dp((n0+1)*Tp,Xl);Zg<Z0 char>Qy(dp Yi,0);Vy Vt=Uw(X1-1),after=Uw(Xf);X9 gainWeight=V3 s.G);Z3 arc=Xx u,Qa gainWeight*sv(Jm Vq(Jm;};dp[0]=dp[1]=0;Z9<=n0;++i)Xs<=n1;++j Ya Wh=i*Tp+2*j,k=X1+i+j;if(dp[Wh]==Xl&&dp[Wh+1]==Xl Xg prev0=i?Us[0]Qi[i-1]:Vt,prev1=j?T6[j-1]:Vt;ll Li=L0+Yn[X1]+Us[0].Wg[i]+Us[1].Wg[j]Yw d=0;d<2;++d Ya h=d?j:i,other=d?i:j;Zh Chain&c=Us[d]Zr h==Zc(c Qi Yi)||c.required[h]>other Xg v=c Qi[h]Zr k<Vu||k>Vm V5 f0=dp[Wh]+arc(prev0,v),f1=dp[Wh+1]+arc(prev1,v)Y9 dest=d?Wh+3:Wh+Tp;dp[Lt=Xi f0,f1)-Hj*Za(Li*Vv)/B;Qy[Lt=f1>f0;}}Zc i=n0,j=n1,off=i*Tp+2*j;Zc d=dp[off+1]+arc(T6.Hq,after)>dp[off]+arc(Us[0]Qi.Hq,after);Z6>p=Z4;Uc=Xf-1;k>=X1;--k Ya Qp=Qy[i*Tp+2*j+d];Kq=d?T6[--j]:Us[0]Qi[--i];d=Qp;}Vw(s,p);Bd Hk(Zk,X8,Zc Yy,Zc maxRun,Za Hj,Hn){Ys Unit{Zc B8,end,B9,latest;ll Wg,Zy;};Zg<Unit>Ur;Z6>owner(N)V1<N;Ya b=Yz N,a+1+Zu(maxRun));Unit
u{a,b,0,N,Uu,Uz}Yw h=a;h<b;++h Jy=Z4[h];owner[v]=Ur Yi;u.B9=Xi u.B9,Vu-(h-a));u.latest=Yz u.latest,Vm-(h-a));}Ur.Zm u);a=b;}Vy n=Ur Yi;Yy=Yz Yy,n);Vy masks=1<<(Yy-1),Ju=2*Yy,W1=masks*Ju;X9 Xl=-1e100;Z6>needed(n*Yy,0)Yw Xz=0;Xz<n;++Xz)Zb t=0;t<Yy&&Xz+t<n;++t){Zh Unit&u=Ur[Xz+t]Yw h=u.B8;h<u.end;++h)Zb p:Ua[Z4[h]]Ya idx=owner[p]Zr idx>=Xz&&idx!=Xz+t)needed[Xz*Yy+t]|=1<<(idx-Xz);}}X9 V7=V3 s.G);Lu>link(n*(4*Yy+1))V1<n;++a)Zb b=Ts,a-2*Yy);b<Yz n,a+2*Yy+1);++b Ya x=Z4[Ur[a].end-1],y=Z4[Ur[b].B8];link[a*(4*Yy+1)+2*Yy+b-a]=V7*sv(x,y)Vq(x,y);}Lu>dp(W1,Xl),Y4(W1);Zg<Z0 Ka>back((n+1)*W1);Z6>Y2(masks),advance(1<<Yy)Ci<masks;++m)Y2[m]=Y2[m>>1]+(m&1)Ci<(1<<Yy);++m)advance[m]=(m&1)?1+advance[m>>1]:0;dp[Yy-1]Ww Jd=0;Jd<n;++Jd Yx(Jd&7)La&&J2;fill(Y4.Yk,Y4.Qr,Xl)Yw m=0;m<masks;++m Ya Xz=Jd-Y2[m]Zr Xz<0||Xz>=n Xg Je=m<<1;if(n-Xz<Yy&&(Je>>(n-Xz))Xg Wx=Ur[Xz].B8;ll Li=L0+Yn[Wx]Yw U9=Je;U9;U9&=U9-1){Zh Z3&u=Ur[Xz+Xt(U9)];Wx+=u.end-u.B8;Li+=u.Wg Wr Jv=((1<<Yz Yy,n-Xz))-1)&~Je Zi;Jv;Jv&=Jv-1 Ya t=Xt(Jv),b=Xz+t Zr(needed[Xz*Yy+t]&~Je)||Wx<Ur[b].B9||Wx>Ur[b].latest Xg combined=Je|(1<<t),Jb=advance[combined],dest=(combined>>(Jb+1))*Ju+Yy+t-Jb;Za Z1=Xl;Zc Q7 Ww z=0;z<Ju;++z Qj Qx=dp[m*Ju+z]Zr Qx==Xl Xg a=Xz+z-Yy;if(a>=0)Qx+=link[a*(4*Yy+1)+2*Yy+b-a]Zr Qx>Z1){Z1=Qx;Q7=m*Ju+z;}Vb Z1==Xl)Zf Z1-=Hj*Za(Li*Ur[b].Zy)/B;if(Z1>Y4[Lt){Y4[Lt=Z1;back[(Jd+1)*W1+Lt=Q7;}}}dp.Qo(Y4)Wr z=max_element(dp.Yk,dp.Yk+Ju)-dp.Yk Zr dp[z]==Xl)Zd;Z6>p(N)Y9 end=N;Zb Jd=n;Jd>0;--Jd Ya Xz=Jd-Y2[z/Ju],idx=Xz+z%Ju-Yy;Zh Z3&u=Ur[idx];end-=u.end-u.B8;Bx(Lx+u.B8,Lx+u.end,p.Yk+end);z=back[Jd*W1+z];}Vw(s,p);Bd exactBudget(Zk Yx N>18||Ld<=B)Zd;T9,L0),Z1(W3,B+1);Zg<Z0 char>Qy(W3);Z6>need(N,0)Jk)Zb p:V2)Jn|=1<<p;Z1[0]Ww Vp=0;Vp<W3;++Vp Yx Vp)Li[Vp]=Li[Vp&(Vp-1)]+O[Xt(Vp)]Zr Z1[Vp]>B Xg Wx=Uj(Vp)Yw X1=(W3-1)^Vp;X1;X1&=X1-1 Jy=Xt(X1)Zr(Jn&~Vp)||Wx<Vu||Wx>Vm)Zf ll Xb=Z1[Vp]+Li[Vp]*Wu Y9 dest=Vp|Bi Zr Xb<Z1[Lt){Z1[Lt=Xb;Qy[Lt=v;}}Vb Z1.Hq<=B){Z6>p(N)Y9 Vp=W3-1;Pv=Qy[Vp];Vp^=1<<Kq;}s.W4 p);Yl}Bd exactBitmaskDP(Zk,Hn Yx N<2||N>15||J2;T9,L0)Ci<W3;++m)Li[m]=Li[m&(m-1)]+O[Xt(m)];Z6>need(N,0)C0;Z3 Jo>{X9 NEG=-1e100;Lu>dp(Zq)W3*N,NEG);Zg<uint8_t>par(Zq)W3*N,255)Vi cw=Zy*Xj;Kg Hp!Jn&&Vu==0)dp[Zq)Bi*N+v]=-cw*Hl)(L0*Wu)Ci<W3;++m Yx(m&1023)La&&J2{}Y9 Wx=Uj(m)Zr Wx>=N)Zf ll c=Li[m];X9*Qn=&dp[Zq)m*N]Yw U9=((W3-1)^m);U9;U9&=U9-1 Jy=Xt(U9)Zr(Jn&~m)||Wx<Vu||Wx>Vm V5 costTerm=cw*Hl)(c*Wu),J7=NEG;Zc bestU=-1;Zb ub=m;ub;ub&=ub-1 Qz=Xt(ub)Vi Qx=Qn[u]Zr Qx<=-1e90 V5 nv=Qx+V7*sv(Jm Vq(Jm-costTerm;if(nv>J7){J7=nv;bestU=u;}Vb bestU>=0){Zw idx=Zq)(m|Bi)*N+v;if(J7>dp[idx]){dp[idx]=J7;par[idx]=(uint8_t)bestU;}}}}Zc Ca=Lz bestVal=NEG;Kg Qj Qx=dp[Zq)(W3-1)*N+v]Zr Qx>bestVal){bestVal=Qx;Ca=v;}Vb Ca<0)Zd{};Z6>p(N)Y9 m=W3-1,Wy=Ca;Pv=Wy;Zc Qp=par[Zq)m*N+Wy];m^=(1<<Wy);Wy=Qp;Pd p;}Vi Zy=V4;Zb iter=0;iter<5 Bh;++iter Cq));Z3 p=Q3=V6;C5);}}Kf smallSearch(Zk,Hn){Z6>Wm(N),need(N)C0;Z0 visits=0;Yt stopped=Zs Z3 dfs=[&](Z3&&self,Pe,Zc Vp,ll Li,ll Xb,Za g,Za e)->Yq{if((++visits&4095)La&&Zn>=Zz)stopped=Hm if(stopped||Xb>B)Zd;if(k==N Qj f=logq(g)-Za(Xb)/B-0.002*e;if(f>Wa){s.W4 Wm);Yl}Zd;}Kg Hp!(Vp&Bi)&&Vm<k)Zd;Kg Yx(Vp&Bi)||(Jn&~Vp)||Vu>k Xg X0=k?Wm[k-1]:-1;Wm[k]=v;self(self,k+1,Vp|Bi,Li+Kr,Xb+Vv*Li+POUT[v]*Kr,g+sv(Pl,e+rv(Pl);}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;Bd exactWindowDP(Zk,Hn Yx N<=15||J2;Zg<Z6>>C(N+1);Zg<ll>forcedO(N+1,L0)Y9 maxC=0;Ym<=Hw){Kg Yx Vm<k)forcedO[k]+=Kr;Y1 Vu<k&&Vm>=k)C[k].K1;}maxC=Xi maxC,U7 C[k]Yi)Zr maxC>20)Zd;}Zg<Z6>>bitOf(N+
1,Z6>(N,-1));Ym<=Hw)Zb Ki<U7 C[k]Yi;++b)Hy[C[k][b]]=b;Z3 Jo>{Ys St{Zj Vp;X5 X0;Za Qx;Zc Qy;};Zg<Zg<pair<X5,X5>>>Hd(N+1);Zg<Zg<St>>lay(2);lay[0].Zm{0u,-1,Bp,-1});Ud HSIZE=1<<20,MAX_ST=24000;Zg<Zv>hkey(HSIZE,Ho);Z6>hval(HSIZE,-1),Tq;Tq.reserve(16384);Ym<Hw Yx(k&7)La&&J2{}Y9 Cb=0,Jw=-1;Z6>elig;Kg)if(Vu<=k&&Vm>=k){elig.K1 Zr Vm==k Yx Hy[v]>=0)Cb|=1<<Hy[v];Vj Jw=v;}}Zc szK=U7 C[k]Yi,nextBit[22]Yw Ki<szK;++b)nextBit[b]=bitOf[W8[C[k][b]];Ys EI{Zc v,ob,nb;Zj preq;};Zg<EI>einf;Cc:elig){Yt blk=Zs Zj preq Ww u:V2 Yx Qq<k Xg bu=Hy[u]Zr bu>=0)preq|=1u<<bu;Vj{blk=Hm Xe}Vb!blk)einf.Zm{v,Hy[v],bitOf[W8[v],preq});}Z3&curL=lay[k&1];Z3&Jx=lay[!(k&1)];Jx.clear()Yw Wx:Tq){hkey[Wx]=Ho;hval[Wx]=-1;}Tq.clear()Yw si=0;si<U7 curL Yi;++si){Zh St&st=curL[si];Zj missM=K0 Cb&~st.Vp;Zc nMiss=Uj(missM)+(Jw>=0?1:0)Zr nMiss>1)Zf ll Li=forcedO[k];Zj mm=st.Vp,proj=0;Y8 mm Ya b=Xt(mm);mm&=mm-1;Li+=O[C[k][b]]Y9 nb=nextBit[b]Zr nb>=0)proj|=1u<<nb;}for(Zh Z3&ei:einf Jy=ei.v;if(ei.ob>=0&&((st.Vp>>ei.ob)&1u)T2 nMiss==1 Yx Jw>=0 Yx v!=Jw)Zf}Y1 ei.ob<0||!((missM>>ei.ob)&1u))Zf Vb(ei.preq&~st.Vp)!=0)Zf Zj nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Vi lk=st.X0>=0?(V7*sv(st.Pl Vq(st.Pl):Bp;Za nv=st.Qx+lk-Zy*Za(Li*Wu)*Xj;Zv Wn=((Zv)nm<<10)|(Zv)(v+1)Y9 h=Jg Wn*0x9e3779b97f4a7c15ULL)>>(64-20));Y8 hkey[h]!=Ho&&hkey[h]!=Wn)h=(h+1)&(HSIZE-1)Zr hkey[h]==Ho){hkey[h]=Wn;hval[h]=U7 Jx Yi;Tq.Zm h);Jx.Zm{nm,(X5)v,nv,si})Tv{Zc ix=hval[h]Zr nv>Jx[ix].Qx){Jx[ix].Qx=nv;Jx[ix].Qy=si;}}}Vb Jx.Uk)Zd{}Zr Jx Yi>MAX_ST){J9(Jx.Yk,Jx.Yk+MAX_ST,Jx.Qr,[](Zh St&a,Zh St&b){Zd a.Qx>b.Qx;});Jx.U8(MAX_ST);}Hd[W8.reserve(Jx Yi)Zi Z3&v:Jx)Hd[W8.emplace_back(v.X0,v.Qy);}Z3&fin=lay[N&1]Zr fin.Uk)Zd{}Y9 bi Ww i=1;i<U7 fin Yi;++i)if(fin[i].Qx>fin[bi].Qx)bi=i;Z6>ord(N)Y9 ci=bi;Uc=N;k>=1;--k){ord[k-1]=Hd[k][ci].W2;ci=Hd[k][ci].Xv;Pd ord;}Vi Zy=V4;Zb it=0;it<5 Bh;++it Cq));Z3 p=Q3=V6 Vi prevBest=Wa;C5);Y1 it>=1&&fabs(Wa-prevBest)<Wl)Xe}Bd slideDP(Zk,Za dl Ya n=N;if(n<=10)Zd;Vy W=10,F=1023;Ve dp[1024];Vf ls[1024],sl[1024];Ze signed char pr[1024];Z6>o=Z4;Zc X=0;Z9+W<=n;i++Yx Zn>dl)Xe Zc g[10]Yw t=0;t<W;t++)g[t]=o[i+t]Y9 bf=i?o[i-1]:Lz sp=Yf;Zc pm[10]V1<W;a++){pm[a]Ww Ki<W;b++Hp a!=b&&isAnc(g[b],g[a]))pm[a]|=1<<b;}Zb m=0;m<=F;m++)dp[m]=-1e30;dp[0]=0;ls[0]=bf;sl[0]Ww m=0;m<F;m++Yx dp[m]<=-1e29 Xg p=i+Uj(m),pv=ls[m],cx=X+sl[m]Yw Kt Yx(m&(1<<w))||(pm[w]&~m)Xg a=g[w]Zr p<lo[a]||p>hi[a]V5 c=dp[m]+sp*sv(pv,a)Vq(pv,a)-(Hl)cx*Lh[a]+Hl)O[a]*POUT[a])*Xj;Zc nm=m|(1<<w)Zr c>dp[nm]){dp[nm]=c;ls[nm]=a;sl[nm]=sl[m]+U7 O[a];pr[nm]=(signed char)w;}}Vb dp[F]>-1e29 Ya m=F;Zb t=W-1;t>=0;t--Ya w=pr[m];o[i+t]=g[w];m&=~(1<<w);}}X+=U7 O[o[i]];}Vw(s,o)Wr main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;X9 TL=atof(envs("ROUTE_TL","4.75"));RNG Va(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);readAll();N Pk;L0=Xu;B=Xu;Qv.U8(N);O.U8(N);Lh.U8(N);POUT.U8(N);Bo=0;Uh){Qv[i]=readReal();O[i]=Xu;Lh[i]=Xu;POUT[i]=Xu;Bo+=Qv[i];C6+=Lh[i]*L0+O[i]*POUT[i];}SR.assign(Zq)N*N,0)P0]=Yz Cf,100000u)P0]|=Yz Cf,1000u)<<17;Zc M Pk;K5.W6,{});Ua.W6,{})Yw e=0;e<M;e++Qz Pk-1,v Pk-1;K5[u].K1;V2.Zm u);}lo.U8(N);hi.U8(N);Uh){lo[i]Pk-1;hi[i]Pk-1;}U=Bo+100.0*(Hr);Xj=V4/Hl)B;Pf;Uh)Ck}Vi maxRowS Ww V9<N;a++Qj m Ww Ki<N;b++)m=Xi m,sv(Qs);maxRowS+=m;}Td=Xi V4,Bo+0.7*maxRowS);toll=.15;slotPrices();Ha(V4/Td);U1;Cw>Q5;Z6>edf=Kz[](Zc,Qa Vs(v);}Lq edf.Uk||!X3(edf)){V8 none(N,0);edf.clear();edfFrom(none,0,&edf);}Pm"edf",edf}Lq N>1)Pm"sidney"
,Q4(sidneyOrder(Bg 0.14,Zn+0.55)))}Lq N>1)Pm"nn",Kz[](Zc X0,Qa X0<0?1e-9*Vs(v):wEdge(Pl;})})Vi Qu=Ph(N>1&&N<=600)Pm"cc",Q4(cycleCoverPath(Qu))}Lq N>10)jointSeeds(Q5,Va,TL*0.13);Zo Wy;Yt have=Zs Za bestSeedF=-Z8;ll Wj=numeric_limits<ll>::Xi)Zi Z3&[name,p]:Q5 Yx!X3(p))Zf ll c=V6 Vi f=scoreF(p);Yt better=!have||(c<=B&&(Wj>B||f>bestSeedF))||(c>B&&Wj>B&&c<Wj)Zr better){Wy.W4 p);have=Hm bestSeedF=f;Wj=c;}Vb!have Yx!X3(edf))Zd 1;Wy.W4 edf);}Yp(Wy);Yt exact=N<=10&&smallSearch(Wy,TL*0.8)Zr N>=2&&!exact){exactBudget(Wy)Zr N<=15)exactBitmaskDP(Wy,Bg 0.30,Zn+0.6));Vj exactWindowDP(Wy,Bg 0.25,Zn+0.45)Lq Wy.Xb>B){Hk(Wy,Va,7,1,1e10,TL*0.2)Yw Jr=0;Jr<8&&Wy.Xb>B&&Zn<TL*0.18;++Jr)B7(Wy,Va,0,N,1e6)Yw restart=0;Wy.Xb>B&&Zn<TL*0.96;++restart){Zo Tr=Wy;if(restart%3==1){Zh Z3&p=Q5[Zu(Q5 Yi)].Xv;if(X3(p))Tr.W4 p);}budgetPhase(Tr,Va,Bg 0.96,Zn+TL*0.065)Lq Tr.Xb<Wy.Xb)Wy=Lv(Tr)Zr Wy.Xb>B)Hk(Wy,Va,7,1+Zu(5),1e10,TL*0.96);}}Yp(Wy);{Zc mobility=0;U5)mobility+=hi[i]-lo[i]Vi cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;anneal(Wy,Va,TL*(N<50?.962:cutoff),.7);Wy=Y0?Wy:Q9;if(N>=50&&!Y0 Qj tm=Zn Zr Ht)net.solve(Wy,Bg.945,tm+TL*0.05));buildNetEdges()Vi preBF=Wa;Ze Band w;w.apply(Wy,Va,TL*.98)Zr Ht&&Wa>preBF+Wl&&Zn<TL*.990){Wy=Q9;net.solve(Wy,Bg.992,Zn+TL*0.015),Ts,Ht-960));}}Vb!Y0){Zo mc=Q9;B7(mc,Va,0,N,V4);Yp(mc);}{Zo sd=Y0?Wy:Q9;slideDP(sd,Bg 0.97,Zn+TL*0.1));}Zo s=Y0?Wy:Q9;polish(s,TL*0.994)Zr!Y0&&Zn<TL){s=Q9;polish(s,TL);}}Q0&out=Y0?Wy.p:Q9.p;string buf Ql){buf+=to_string(out[Bq?Hr-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;}
