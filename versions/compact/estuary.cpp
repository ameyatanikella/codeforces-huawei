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
#define Zn State
#define Zo WindowPenalty
#define Zp elapsed()
#define Zq ;if(
#define Zr (size_t
#define Zs false;
#define Zt shortlist
#define Zu rng.range
#define Zv uint64_t
#define Zw size_t
#define Zx pressure
#define Zy deadline
#define Zz price
#define Z0 unsigned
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
#define Y6 cost
#define Y7 ){if(
#define Y8 prefix
#define Y9 sizeof(Zc)
#define Xa ;Zc
#define Xb weight
#define Xc distance
#define Xd IN[IP]>='0'&&IN[IP]<='9')
#define Xe empty()
#define Xf right
#define Xg break;
#define Xh Zb j=0;j
#define Xi Ya a=m.a,b=m.b,c
#define Xj max(
#define Xk INV_B
#define Xl impossible
#define Xm 524287)
#define Xn __builtin_ctzll
#define Xo value
#define Xp diff
#define Xq fraction
#define Xr mainPass
#define Xs __builtin_ctz
#define Xt readInt()
#define Xu )Zf Zc
#define Xv win.total
#define Xw second
#define Xx m.type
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
#define Vc }if(
#define Vd iters
#define Ve Y1 if(
#define Vf 131071)
#define Vg scale
#define Vh Ze Za
#define Vi ;Za
#define Vj Ze Zc
#define Vk delta
#define Vl netEdgeTotal
#define Vm hi[v]
#define Vn [&](Zc
#define Vo &65535
#define Vp applyMove(s,m)
#define Vq mask
#define Vr >>17)
#define Vs smithRatio
#define Vt before
#define Vu lo[v]
#define Vv PIN[v]
#define Vw Z9<N;i++
#define Vx frac
#define Vy Zb Z5
#define Vz Yg[v]
#define V0 pred[v]
#define V1 1.0/Xj 1.0,Qsum+
#define V2 fullCost(p)
#define V3 1.0
#define V4 slope
#define V5 Zh Zc
#define V6 Zg<char>
#define V7 -0.002*rv
#define V8 pred
#define V9 coalFwd
#define Ua Zb k
#define Ub constexpr Zc
#define Uc m.c
#define Ud x=Z3[a],y=Z3
#define Ue m.a
#define Uf BEST.p.Xe
#define Ug Yz a=0;a<N;
#define Uh Move
#define Ui frontierSearch
#define Uj )Zf Za
#define Uk a=0;a
#define Ul deltaF(s,m
#define Um (IN[IP++]-'0')
#define Un clamp(
#define Uo s.at
#define Up considerRoute(s,p)
#define Uq dGi;s.Ei+=m.dEi;s.syncGE(
#define Ur coalBwd
#define Us units
#define Ut chain
#define Uu Za Zz,Za Zx
#define Uv Yn[b]-Yn[a]
#define Uw .001+38*Y0.01,Yh)
#define Ux Z3[i
#define Uy prepareIncoming()
#define Uz Yw[b]-Yw[a]
#define U0 accepted
#define U1 makeCandidates()
#define U2 r.Z2
#define U3 IN[IP]==
#define U4 v:succ[u]
#define U5 Z9<N;++i
#define U6 Vy v++)if(rem[v]
#define U7 resize
#define U8 bits
#define U9 BEST_F
#define Wa invT
#define Wb freeAll
#define Wc multiplier
#define Wd reject
#define We memory0
#define Wf tokens
#define Wg offset
#define Wh fill_n
#define Wi bestSeedCost
#define Wj u][v]
#define Wk 1e-12
#define Wl order
#define Wm key
#define Wn total
#define Wo carry
#define Wp feasibleSamples
#define Wq Z6 Yt
#define Wr (Zc)
#define Ws Ua=a;k<b;k++
#define Wt size
#define Wu init(
#define Wv ;}Zc
#define Ww deltaBlock(s,m)
#define Wx Vv+O[v]*POUT[v]
#define Wy len
#define Wz pos
#define W0 depth
#define W1 BADN
#define W2 cells
#define W3 first
#define W4 >>32)
#define W5 assign(N
#define W6 Zo::Xc
#define W7 k+1]
#define W8 s,m)
#define W9 Zc v){Zd
#define Qa i][j]
#define Qb Y6+=m.dC;s.Gi+=m.Uq)
#define Qc cur
#define Qd rebuild
#define Qe prevDepth
#define Qf costPrice
#define Qg incumbent
#define Qh candidate
#define Qi 1ULL<<
#define Qj .jobs
#define Qk ){Za
#define Ql Vb.uni()
#define Qm ;Yj<N;k++
#define Qn rank
#define Qo row
#define Qp swap
#define Qq prev
#define Qr hi[u]
#define Qs end()
#define Qt Y4.Yu
#define Qu net.n
#define Qw a,b)
#define Qx memcpy
#define Qy coverBound
#define Qz val
#define Q0 parent
#define Q1 __builtin_popcount
#define Q2 Ya u
#define Q3 Zh Z7>
#define Q4 ;memmove(p
#define Q5 v=Y4.Ys[u]
#define Q6 =0;Zb
#define Q7 cutoff=Xj 0.,ans.Wm-noise)-center
#define Q8 solveLinear(V4,Zz)Zq p.Xe)Xg ll c
#define Q9 repairToward
#define Ja seeds
#define Jb alpha
#define Jc prior
#define Jd feasibleMove
#define Je from
#define Jf shift
#define Jg dueOrder
#define Jh layer
#define Ji selected
#define Jj m.dGi
#define Jk Zc((
#define Jl m.dEi
#define Jm m.b
#define Jn Yz Z5++v
#define Jo u,v)
#define Jp need[v]
#define Jq solveLinear=[&](Za V4,Za Zz)->Z7
#define Jr >>19)
#define Js alternatives(s);U1;initQ(Zt);Uy
#define Jt pass
#define Ju gap
#define Jv BEST
#define Jw edgeScale
#define Jx coin
#define Jy span
#define Jz available
#define J0 mustFresh
#define J1 nxtL
#define J2 data()
#define J3 s,Vb,m
#define J4 Zp>=Zy)Zd
#define J5 refreshValues(s);refreshBad(s)
#define J6 v=0;Y5 Xd v=v*10
#define J7 x=Z3[p1],y=Z3[p2
#define J8 Yf Xi=m.j,d=Uc+1
#define J9 bestV
#define Ka PREFN
#define Kb nth_element
#define Kc short
#define Kd netEdgeFreq
#define Ke netStrength
#define Kf job
#define Kg Ze Z7
#define Kh Ze Yt
#define Ki Vy++v
#define Kj Zh{Zd
#define Kk lo[u]
#define Kl r.Ys()
#define Km Zi Zw i=0;i
#define Kn ;Zh Zj M=0x1FFFFu;Jj=Jk n1&M)
#define Ko 56&15)<activeP&&na)u=active[(
#define Kp .001
#define Kq Mask
#define Kr m.dC
#define Ks p[k]
#define Kt O[v]
#define Ku Yg[u]
#define Kv y==x||y==x+1)Yb
#define Kw Y3{Zd(a<0||b<0)
#define Kx changed
#define Ky .000002
#define Kz ranking
#define K0 choices
#define K1 scheduleBy(
#define K2 (Zj)
#define K3 Zm v)
#define K4 Zk,Zo&w
#define K5 Zz=Y0 1e6,Zz*2.5+0.5);Ve Zz
#define K6 succ
#define K7 flow
#define K8 remCount
#define K9 lambda
#define Ha precedenceSwap
#define Hb edgePrices
#define Hc win
#define Hd credit
#define He gain
#define Hf trace
#define Hg high
#define Hh trial
#define Hi unit
#define Hj generation
#define Hk minbin
#define Hl improved
#define Hm costWeight
#define Hn Ya v
#define Ho true;
#define Hp Za Zy
#define Hq ~0ULL
#define Hr )if(
#define Hs back()
#define Ht N-1
#define Hu template<class
#define Hv s.Y6
#define Hw Xr&&Zt
#define Hx N;++k
#define Hy crossed[u]
#define Hz bitOf[k]
#define H0 pair<Zc,Zc
#define H1 b=0;b
#define H2 temp+(b-a)
#define H3 Ya p1=Ue,p2=Uc
#define H4 Uh m Zq!propose(J3)Uj d=Ul
#define H5 Za)Gi*0.001;E=(Za)Ei*0.001
#define H6 ;Jl=Jk n1 Vr+(n2 Vr+(n3 Vr
#define H7 Jl+=Jk t Vr+(z Vr)-Jk l Vr
#define H8 Wo>=0?Wo:coins[Va&4095]/Wa
#define H9 )Zq
#define La >>16
#define Lb (branch?Xw:Z1)
#define Lc Zh Yf Xi=Uc,lenA=b-a,lenB
#define Ld seen
#define Le soft
#define Lf ==0
#define Lg (Za
#define Lh ){Z4
#define Li ]Zq v<0)Yb
#define Lj Yv,RNG&r,Uh&m
#define Lk ;Zj e=Zl[x][y]
#define Ll Up Zq c>B)K5>V3)Zz=Xj V3
#define Lm ctx
#define Ln ANC_W
#define Lo indeg
#define Lp place
#define Lq fresh
#define Lr merit
#define Ls extension
#define Lt chainStep
#define Lu Z6 Za
#define Lv Yb Zc
#define Lw dest]
#define Lx Zg<Za
#define Ly std::move
#define Lz ;}Y1
#define L1 refresh(s
#define L2 Z3.Yl
#define L3 Zz,Zx
#define L4 tableQ[u]
#define L5 [i])
#define L6 Vn i,Zc j
#define L7 -Jk o1 Vr+(o2 Vr+(o3 Vr
#define L8 Zq t>Zy)Xg Za Vx=(t-Xy)
#define L9 w=Xj 0,Xj LOK[j]-sh,HIK
#define Ta PIN
#define Tb ANC_BS
#define Tc DESC_BS
#define Td placed
#define Te listSchedule
#define Tf QG_EST
#define Tg feasibleSwap
#define Th gammaX
#define Ti old
#define Tj update
#define Tk reverse
#define Tl origin
#define Tm retried
#define Tn stop
#define To target
#define Tp closeWindows
#define Tq stride
#define Tr touched
#define Ts attempt
#define Tt Xj 0
#define Tu logq(G
#define Tv 0;Za
#define Tw Zc(Ta L5,X5(lo L5,X5(hi L5
#define Tx Uc+1
#define Ty tax[Wj
#define Tz .002*rv
#define T1 minv[j]
#define T2 )Zf if(
#define T3 invQ[v]
#define T4 Ue=a;Jm
#define T5 Ut[1]Qj
#define T6 w[Zr)a*n+nxt
#define T7 Ya L9[j]+sh));mx=Xj mx
#define T8 V5 Wt=1<<N;Zg<ll>Lm(Wt
#define T9 rev
#define Ba bid
#define Bb ++Ya
#define Bc -Yn
#define Bd i+1
#define Be &&Zp<Zy
#define Bf (1<<v)
#define Bg Qc,Y0 TL*
#define Bh BADA[U2(W1)]
#define Bi p+x,Y9*y)
#define Bj s.Qd(Ue,Uc);
#define Bk SR[Zr)a*N+b]
#define Bl Jj+=Jk t&Vf+(z&Vf)-Jk
#define Bm Qsum
#define Bn 0.0
#define Bo mirrored
#define Bp canBeAdj
#define Bq priority
#define Br incoming
#define Bs smithWithin
#define Bt Jm-Ue,y=Tx-Jm,t Yi Zq x
#define Bu base
#define Bv copy
#define Bw cheapest
#define Bx crossVal
#define By shock
#define Bz scal
#define B1 timeoutR
#define B2 bound
#define B3 ratio
#define B4 __builtin_popcountll
#define B5 begin
#define B6 earliest
#define B7 bestLast
#define B8 mustBitMask
#define B9 }Yc
#define Ca Zb v
#define Cb -Yw
#define Cc Yi Yi
#define Cd readMilli()
#define Ce indexRows()
#define Cf Yv,X8
#define Cg -1;Za
#define Ch BESTV[a]
#define Ci Yz m=1;m
#define Cj (e&Xm*Kp*Yh
#define Ck w=0;w<W;w++
#define Cl data0[i]={Zc(O L5,Tw
#define Cm i=Ht;i>=0;i--Q2=topo
#define Cn Km<q Yk;i++)for(Z4&e
#define Co t,Y9*x)Lz{Qx(t,Bi Q4
#define Cp j++T7,w);sum+=w*Xb[j
#define Cq Qk V4=V1(Uf?s.G:Jv.G
#define Cr add
#define Cs ans
#define Ct skipWs()
#define Cu &&Qt>=4
#define Cv (Vd&8191)Lf
#define Cw Zg<pair<string,Z7>>
#define Cx ++Jt){U5 Qk Z1=-1e6
#define Cy e.cap>Wk&&lvl[e.to]
#define Cz Jn)Zb u:V0)Jp|=1<<u
#define C0 Jk o1&M)+(o2&M)+(o3
#define C1 Z3.J2+Ue,x=Bt<y){Qx
#define C2 [i]-res[j]:Xb[Qa-Ba
#define C3 Yb Xx=2;T4=b;Uc=d-1
#define C4 ;Bl l&Vf+(h&Vf);H7+
#define C5 anchorCost
#define C6 PREF
#define C7 pool
#define C8 seed
#define C9 bias
#define Pa estimateT0
#define Pb backup
#define Pc copy_n
#define Pd center
#define Pe counts
#define Pf }Zd
#define Pg Zc k
#define Ph propagateWindows()
#define Pi 0;Zc
#define Pj 0;if
#define Pk };Yr
#define Pl 1;if
#define Pm w.Y8
#define Pn =Wr Xt
#define Po X0,v)
#define Pp Ja.Zm{
#define Pq t-1]
#define Pr Ux-1]
#define Ps w.Vk(s
#define Pt (k<64?a:b)
#define Pu ready.push({Vm,v})
#define Pv *Xk,-0.5*Vg,2.0*Vg
#define Pw Yz X2=0;X2<2;X2 Bb
#define Px Y7!(k&3)&&Zp>Tn)Xg
#define Py Ua=Ht;k>=0;--k){Ks
#define Pz x=Jt%2?Ba[i]:res[i
#define P0 ;Zj l=sr(x,v),h=sr
#define P1 ,z=sr(y,v)C4(h Vr)
#define P3 Km<Zr)N*N;i++)SR[i
Yr RNG{Zv s;explicit RNG(Zv x):s(x?x:88172645463325252ULL){}Zv Ys(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Za uni(){Zd(Ys()>>11)*(V3/9007199254740992.0)Wv Z2(Zc n){Zd Wr(((Ys()W4*(Zv)K2 n)W4;}};Ze Zh char*envs(Zh char*k,Zh char*d){Zh char*v=getenv(k);Zd v?v:d;}Ze V6 IN;Ze Zw IP=0;Yc readAll(){IN.U7(1<<22);Zw Wy=0 Zi;;Y7 Wy==IN Yk)IN.U7(IN Yk*2);Zw r=fread(IN.J2+Wy,1,IN Yk-Wy,stdin)Zq r==0)Xg Wy+=r;}IN.U7(Wy);IN.Zm 0);B9 Ct{Y5 IN[IP]&&(U3' '||U3'\n'||U3'\r'||U3'\t'||U3'\v'||U3'\f'))IP++;}Ze ll Xt{Ct;ll J6+Um;Zd v;}Ze Zj Cd{Ct;Zj J6+K2 Um;v*=1000;if(U3'.'){IP++;Zj Vg=100;Y5 Xd{v+=Vg*K2 Um;Vg/=10;}Pf v;}Vh readReal(){Ct Vi J6+Um Zq U3'.'){IP++Vi f=0.1;Y5 Xd{v+=Um*f;f*=0.1;}Pf v;}Vj N;Ze ll L0,B;Ze Lx>Qv;Ze Zg<ll>O,Ta,POUT;Ze Zg<Zj>SR;Ze Zg<Z7>>K6,V8;Kg>lo,hi;Vh Bm,U;Z6 Zj sr Kw?0u:Bk;}Lu sv Kw?Bn:Lg)(Bk&0x1FFFFu)*0.001;}Lu rv Kw?Bn:Lg)(Bk Vr*0.001;}Lu logq(Za G){Zd U==0?Bn:log(Xj Bm+G,Wk));}Vh Xk=V3;Lu dlogqFast(Za G,Za invQG,Za dG Y7 U==0)Zd Bn;if(invQG>V3||Bm+G+dG<V3)Zd Tu+dG)-Tu)Vi x=dG*invQG;if(x>=0.05||x<=-0.05)Zd Tu+dG)-Tu);Zd x*(V3-x*(0.5-x*(V3/3.0-x*0.25)));}Lu fastAccept(Za z Qk zc=z>-20.0?z:-20.0;zc=zc<Bn?zc:Bn;int32_t U8=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Qx(&r,&U8,sizeof r)Vi v=z>-20.0?Lg)r:Bn;Zd z>=Bn?V3:v;}Kh Bo;Ze ll C5;Ze ll fullCost(Q3&p){ll Lm=0,c=C5;Zb a:p){c+=Ta[a]*Lm;Lm+=O[a];Pf c;B9 fullGEi(Q3&p,ll&Gi,ll&Ei){Gi=Ei=0;Yj+1<N;k++){Zj v=SR[Zr)Ks*N+p[W7];Gi+=v&0x1FFFFu;Ei+=v>>17;}B9 fullGE(Q3&p,Za&G,Za&E){ll Gi,Ei;fullGEi(p,Gi,Ei);G=(H5;}Vh scoreF(Q3&p Qk G,E;fullGE(p,G,E);Zd Tu)-Lg)V2/Lg)B-0.002*E;}Kh X4(Q3&p Y7(Zc)p Yk!=N)Yb Z7>Wz(N,-1)Qm Y7 Ks<0||Ks>=N||Wz[Ks]!=-1)Yb Wz[Ks]=k;}Yd{if(Wz[u]<Kk||Wz[u]>Qr)Yb Zb U4)if(Wz[u]>=Wz[v])Yb}Yq}Yr Data{Zc o,p;X5 e,l;};Ze Data data0 Yi;Kg>topo;Vj Ln=0;Ze Zg<Zv>Tb,Tc;Wq isAnc Y3{Zd(Tb[Zr)a*Ln+(b>>6)]>>(b&63))&1ULL;}Wq hasInter Y3{Zh Zv*da=&Tc[Zr)a*Ln],*ab=&Tb[Zr)b*Ln]Yz w=0;w<Ln;++w)if(da[w]&ab[w])Yq Yb}Wq Bp Y3{Zd a!=b&&!isAnc(Qw&&Xj lo[a]+1,lo[b])<=Y0 hi[a]+1,hi[b])&&!hasInter(Qw;B9 Ph{Z7>Lo(N,0);Yd Zb U4)Lo[v]++;topo.clear();Z7>st;Yd if(!Lo[u])st.Zm u);Y5!st.Xe Q2=st.Hs;st.pop_back();topo.Zm u)Yz U4 Hr--Lo[v]Lf)st.K3 Wv W=(N+63)/64;Ln=W;Zg<Zv>desc(Zr)N*W,0),anc(Zr)N*W,0)Yz Cm[i]Yz U4){desc[Zr)u*W+v/64]|=Qi(v%64)Yz Ck)desc[Zr)u*W+w]|=desc[Zr)v*W+w];}}Vw Hn=topo[i]Yz u:V0){anc[Zr)v*W+u/64]|=Qi(u%64)Yz Ck)anc[Zr)v*W+w]|=anc[Zr)u*W+w];}}Tb=anc;Tc=desc;Z4 members=[&](Zh Zg<Zv>&bs,Zc u){Z7>out;Zb Ck){Zv x=bs[Zr)u*W+w];Y5 x Ya b=Xn(x);out.Zm w*64+b);x&=x-1;}Pf out;}Yz round=0;round<4;round++){Yt Kx=Zs Zb Cm[i];Z7>d=members(desc,u)Zq d.Xe)Zf Z7>hs;Ca:d)hs.Zm Vm);sort(hs.Yl,hs.Qs)Xa Z1=Qr Zi Zw k=0;k<hs Yk;k++)Z1=Y0 Z1,hs[k]-Wr(k+1)H9 Z1<Qr){Qr=Z1;Kx=Ho}}Vw Hn=topo[i];Z7>a=members(anc,v)Zq a.Xe)Zf Z7>ls;Zb u:a)ls.Zm Kk);sort(ls.rbegin(),ls.rend())Xa Z1=Vu Zi Zw k=0;k<ls Yk;k++)Z1=Xj Z1,ls[k]+Wr(k+1)H9 Z1>Vu){Vu=Z1;Kx=Ho}Vc!Kx)Xg}}Kh edfFrom(Zh V6&Td,Zc Xy,Z7>*out=nullptr){Z7>Lo(N,0);Yd if(!Td[u])Zb U4)Lo[v]++;Zg<Z7>>bucket(N+1);priority_queue<H0>,Zg<H0>>,greater<H0>>>ready;Z4 release=Vn v,Pg Y7 Vu<=k)Pu;Y1 bucket[Vu].K3;};Yd if(!Td[u]&&Lo[u]Lf)release(u,Xy)Yz k=Xy;k<N;k++){Ca:bucket[k])Pu;bucket[k].clear(H9 ready.Xe)Yb Z4[h,v]=ready.top();ready.pop(H9 h<k)Yb if(out)out->K3 Yz w:K6[v]Hr--Lo[w]Lf)release(w,k+1);}Yq}Hu Priority,class OnPick>Kg>Te(Priority Bq,OnPick onPick){Z7>Br(N),due(N),Wl;V6 Td(N)Jn){Br[v]=V0 Yk;++due[Vm];}Yj<Hx Ya Yu=0,cut=k Zi;cut<N;++cut){Yu+=due[cut]Zq Yu>=cut
-k+1)Xg}Zc Z1=-1,X0=k?Wl.Hs:Cg Xo=-Z8 Jn Y7 Td[v]||Br[v]||Vu>k||Vm>cut||Vm<k Uj x=Bq(Po Zq x>Xo){Z1=v;Xo=x;}Vc Z1<0)Zd{};Wl.Zm Z1);Td[Z1]=1;--due[hi[Z1]]Yz v:K6[Z1])--Br[v];onPick(Z1);Pf Wl;}Kg>K1 Zh function<Za(Zc,Zc)>&Bq){Zd Te(Bq,[]Wr{});}Kg>Q9(Q3&desired){Z7>Qn(N)Qm)Qn[desired[k]]=k;Zd K1 Vn,W9-Lg)Qn[v];});}Vh Tf=V3;Lu wEdge Y3{Zd sv(Qw-0.002*Tf*rv(Qw;}Vh Vs(W9 Kt==0?1e18:Lg)Vv/Lg)Kt;}Yr Dinic{Yr E{Zc to;Za cap;Zc T9;};Zg<Zg<E>>g;Z7>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Yp Cr(Zc a,Zc b,Za c){g[a].Zm{b,c,Wr g[b]Yk});g[b].Zm{a,0,Wr g[a]Yk-1});}Yt bfs(Zc s,Zc t){fill(lvl.Yl,lvl.Qs,-1);lvl[s]=0;Z7>q{s}Cn:g[q[i]]Hr Cy<0){lvl[e.to]=lvl[q[i]]+1;q.Zm e.to);Pf lvl[t]>=0;}Za dfs(Zc v,Zc t,Za f Y7 v==t)Zd f;Zb&i=it[v];i<Wr g[v]Yk;i++){E&e=g[v][i]Zq Cy==lvl[v]+1 Qk d=dfs(e.to,t,Y0 f,e.cap)H9 d>Wk){e.cap-=d;g[e.to][e.T9].cap+=d;Zd d;}}Pf 0;}Za K7(Zc s,Zc t Qk f=0;Y5 bfs(s,t)){fill(it.Yl,it.Qs,0);Y5 Za d=dfs(s,t,1e300))f+=d;Pf f;}V6 sourceSide(Zc s){V6 Ld(g Yk,0);Z7>q{s};Ld[s]=1 Cn:g[q[i]]Hr e.cap>Wk&&!Ld[e.to]){Ld[e.to]=1;q.Zm e.to);Pf Ld;}};Kg>Bs(Zh V6&inSet){Z7>X1(N,0)Yz Z5 v++Hr inSet[v])Zb u:V0)if(inSet[u])X1[v]++;priority_queue<pair<Za,Zc>>pq;Vy v++Hr inSet[v]&&!X1[v])pq.push({Vs(v),-v});Z7>out;Y5!pq.Xe Hn=-pq.top().Xw;pq.pop();out.K3 Yz w:K6[v]Hr inSet[w]&&--X1[w]Lf)pq.push({Vs(w),-w});Pf out;}Kg>sidneyOrder(Hp){V6 rem(N,1)Xa K8=N;Z7>out;Y5 K8>0 Be){Z7>avail;U6){Yt ok=Ho Zb u:V0)if(rem[u]){ok=Zs Xg}if(ok)avail.K3 Wv zero=-1;Ca:avail)if(Kt==0){zero=v;Xg}if(zero>=0){out.Zm zero);rem[zero]=0;K8--;Zf}Zc J9=avail[0]Yz v:avail)if(Vs(v)>Vs(J9))J9=v;V6 A(N,0);A[J9]=1;Za K9=Vs(J9),Vg=1;U6)Vg+=Vv+K9*Kt Yz iter=0;iter<40;iter Bb s=N,t=N+1;Dinic d(N+2)Vi Wz=0;U6 Qk w=Vv-K9*Kt Zq w>0){d.Cr(s,v,w);Wz+=w;}Ve w<0)d.Cr(v,t,-w)Yz u:V0)if(rem[u])d.Cr(v,u,1e300);}Za f=d.K7(s,t)Zq Wz-f<=1e-9*Vg)Xg V6 X2=d.sourceSide(s),C(N,0)Vi sp=0,so=Pi cnt=0;U6&&X2[v]){C[v]=1;sp+=Vv;so+=Kt;cnt++;Vc!cnt||so<=0)Xg Za nl=sp/so;if(nl<=K9*(1+Wk))Xg K9=nl;A=C;}Z7>part=Bs(A)Yz v:part){out.K3;rem[v]=0;K8--;}Vc K8>0)Ca:Bs(rem))out.K3;Zd out;B9 jointSeeds(Cw>&Ja,X8,Hp){Zg<ll>extra(N*N),initial(N);Yo++u)Ki){ll inversion=Xj 0LL,Kt*Ta[u]-O[u]*Vv);extra[u*N+v]=inversion;initial[v]+=inversion;}X9 prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zi Za Zz:prices Y7 Zp>Zy)Xg Z4 loss=initial;Z4 Xo=Vn X0,W9 wEdge(Po/Tf-Zz*Za(loss[v])/B+0.04*Ql/N;};Z4 picked=Vn u){Ki)loss[v]-=extra[u*N+v];};Z4 Wl=Te(Xo,picked)Zq X4(Wl))Pp"joint",Ly(Wl)});}}Kg>assignment(Zh Lx>&w,Zc n,Za sign){X9 INF=Z8;Lx>u(n+1,0),v(n+1,0),minv(n+1);Z7>p(n+1,0),way(n+1,0);V6 used(n+1)Yz i=1;i<=n;i++){p[0]=i;Zc j0=0;fill(minv.Yl,minv.Qs,INF);fill(used.Yl,used.Qs,0);do{used[j0]=1;Zc i0=p[j0],j1=Tv Vk=INF;X9*Qo=&w[Zr)(i0-1)*n]Yz j=1;j<=n;j++Hr!used[j]Qk Qc=sign*Qo[j-1]-u[i0]-v[j]Zq Qc<T1){T1=Qc;way[j]=j0;Vc T1<Vk){Vk=T1;j1=j;}}Xh<=n;j++Hr used[j]){u[p[j]]+=Vk;v[j]-=Vk Lz T1-=Vk;j0=j1;}Y5 p[j0]!=0);do{Zc j1=way[j0];p[j0]=p[j1];j0=j1;}Y5 j0);Pf p;}Kg>cycleCoverPath(Za&Qy Ya n=N+1;X9 FORBID=-1e7;Lx>w(Zr)n*n,FORBID)Ug a++)Zb H1<N;b++Y7!Bp(Qw)Zf w[Zr)a*n+b]=wEdge(Qw;}Vy v++Y7 Vu==0)w[Zr)N*n+v]=Pj(Vm==Ht)w[Zr)v*n+N]=0;}Z4 p=assignment(w,n,-1);Z7>nxt(n)Yz j=1;j<=n;j++)nxt[p[j]-1]=j-1;Qy Q6 Uk<n;a++)Qy+=T6[a]];Z7>cyc(n,-1);Z4 label=[&](){fill(cyc.Yl,cyc.Qs,-1)Xa c Q6 s=0;s<n;s++Hr cyc[s]<0 Ya x=s;Y5 cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;Pf c;}Xa ncyc=label();Y5 ncyc>1 Qk Z1=-Z8;Zc ba=-1,bb=-1;Zb Uk<n;a++Qk wa=T6[a]]Yz b=a+1;b<n;b++Hr cyc
[a]!=cyc[b]Qk g=T6[b]]+w[Zr)b*n+nxt[a]]-wa-w[Zr)b*n+nxt[b]]Zq g>Z1){Z1=g;ba=a;bb=b;}}}Qp(nxt[ba],nxt[bb]);ncyc=label();}Z7>path;Zb x=nxt[N];x!=N;x=nxt[x])path.Zm x);Zd path;}Yr Zn{Z7>p,Wz;Zg<ll>PO,PP;ll Y6=0,Gi=0,Ei=Tv G=0,E=0,invQG=V3;Yp syncGE(){G=(H5;invQG=(Bm+G>=V3)?(V3/(Bm+G)):2.0;}Yp Wu Q3&perm){p=perm;Wz.W5,0);PO.W5+1,0);PP.W5+1,0);Qd(0,Ht);Y6=V2;fullGEi(p,Gi,Ei);syncGE();}Yp Qd(Zc a,Zc c){Ua=a;k<=c;k++){Wz[Ks]=k;PO[W7=PO[k]+O[Ks];PP[W7=PP[k]+Ta[Ks];}}Za F()Kj Tu)-Lg)Y6*Xk-0.002*E Wv at(Pg)Kj(k<0||k>=N)?-1:Ks;}Pk Uh{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z6 Yp deltaBlock(Yv,Uh&m Xi=Uc;Zc pa=Uo(a-1),x1=Z3[a],xb=Z3[b-1],y1=Z3[b],yc=Z3[c],nc=Uo(c+1);Zj o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Kn+(n2&M)+(n3&M))-C0&M))H6)L7);ll OA=Uv,PA=Uz,OB=Yn[c+1]Bc[b],PB=Yw[c+1]Cb[b];Kr=OB*PA-OA*PB;}Wq precedenceBlock(Lc=c-b+Pl(lenA<=lenB){Ws)Zb y:K6[X3]Ya q=Yg[y]Zq q>=b&&q<=c)Yb}}Y1{Ua=b;k<=c;k++)Zb x:V8[X3]Ya q=Yg[x]Zq q>=a&&q<b)Yb}}Yq}Wq feasibleBlock(Lc=c-b+1;Ws)if(k+lenB>hi[X3])Yb Ua=b;k<=c;k++Hr k-lenA<lo[X3])Yb Zd Y2,m);}Z6 Yp applyBlock(Yf Ya*p=C1(t,p,Y9*x)Q4,Bi;Qx(p+y,Co+y,p,Y9*x);Qx(p,t,Y9*y);}Bj}Z6 Yp deltaSwap(Yv,Uh&m H3;Zc J7],a=Uo(p1-1),b=Z3[p1+1],c=Z3[p2-1],d=Uo(p2+1);Zj o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Kn+(n2&M)+(n3&M)+(n4&M))-C0&M)+(o4&M))H6+(n4 Vr)L7+(o4 Vr);ll OM=Yn[p2]Bc[p1+1],PM=Yw[p2]Cb[p1+1];Kr=(O[y]-O[x])*PM+O[y]*Ta[x]+OM*Ta[x]-O[x]*Ta[y]-OM*Ta[y];}Wq Ha(Zh Yf H3,J7]Yz z:K6[x]Ya q=Yg[z]Zq q>p1&&q<=p2)Yb}Zb z:V8[y]Ya q=Yg[z]Zq q>=p1&&q<p2)Yb}Yq}Wq Tg(Zh Yf H3,J7]Zq hi[x]<p2||lo[y]>p1)Yb Zd Ha(W8;}Z6 Yp applySwap(Yf){Qp(Z3[Ue],Z3[Uc]);Bj}Z6 Zc pickDist(X8 Y7 N<=1)Zd 1;Zv r=Va;Zj hi32=K2(r W4,lo32=K2 r;Zc lim=(lo32<3435973837u)?Y0 Ht,12):(Ht);Zd 1+Wr(((Zv)hi32*K2 lim)W4;}Ze Zg<Z7>>X6;Kg>C6,Ka;Vh res Yi,Ba Yi,Xb Cc,Jb,bPrice,Th;Vj W0;Vh tax Cc,toll;Ze ll prof Cc;Vj lowP Yi,highP Yi;Yc slotPrices(){Ye Ya l=0,n=0;ll a Yi Yz Z5 v++Hr u!=v Y7 isAnc(Jo||Vm<=Kk)++l;Ve!isAnc(v,u)&&Vu<Qr)a[n++]=Kt*Ta[u]-O[u]*Vv;}sort(a,a+n);ll*p=prof[u];p[l]=0;Yj<n;++k)p[l+W7=p[l+k]+a[k]Xa x=lowP[u]=Xj l,Kk),y=highP[u]=Y0 l+n,Qr);ll Bu=*min_element(p+x,p+y+1)Yz k=x;k<=y;k++)Ks-=Bu;}Yd Vy v Bb l=Xj lowP[u],lowP[v]-1),r=Y0 highP[u],highP[v]-1)Zq l>r){Ty=1e5;Zf}Z4 f=Vn k){Zd prof[u][k]+prof[v][W7;};Y5 l<r Ya m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Y1 r=m;}Ty=Xk*f(l);}B9 Hb(Za t){Jb=.72;bPrice=.55;Th=.48;W0=4;Yo++u)Ki)Xb[Wj=Bp(Jo?sv(Jo*t-Tz(Jo-toll*Ty:-1e9;Zb Jt=0;Jt<W0;Cx,Xw=Z1;Xh<N;++j Qk q=Jt%2?Xb[j]C2[j]Zq q>Z1)Xw=Z1,Z1=q;Ve q>Xw)Xw=q;Vc Xw<-10)Xw=Z1<-10?0:Z1;Za&Pz];x=.55*x+.45*(bPrice*Xw+(1-bPrice)*Z1);}}B9 alternatives(Yv){Zb Jt=0;Jt<2;Cx;Xh<N;++j Y7 Yg[Jt%2?i:j]==1+Yg[Jt%2?j:i]Uj q=Jt%2?Xb[j]C2[j];Z1=Xj q,Z1);Vc Z1<-10 Uj&Pz];x=(x+Z1)*.5;}}B9 U1{X6.W5,{})Ug++a Lh&Qo=X6[a]Yz H1<N;++b)if(Bp(Qw)Qo.Zm b)Xa Yu=Y0 24,Zc(Qo Yk));partial_sort(Qo.Yl,Qo.Yl+Yu,Qo.Qs,Vn x,Zc y){Zd Xb[a][x]-Jb*Ba[x]>Xb[a][y]-Jb*Ba[y];});Qo.U7(Yu);}C6.assign(Zr)N*24,0);Ka.W5,0)Ug++a){Ka[a]=Wr X6[a]Yk;Bv(X6[a].Yl,X6[a].Qs,C6.Yl+Zr)a*24);}}Yr LinkHistory{Zc Ys Yi[16];Z0 char C7 Yi[16][16],options Yi[16];Yp Ce{Vw)Xh<Yu;j Bb n=0;Yj<Yu;k++Hr Ys[i][k]>=0&&Ys[i][k]!=Ys[Qa)C7[Qa[n++]=k;options[Qa=n;}}Zc alternative(Zc i,Zc j,Z0 C8 Ya n=options[Qa;Zd n?C7[Qa[(C8*n)>>8]:j Wv Yu=0,slot=0;Yp save(Yv){U5)Ys[Ux]][slot]=Uo(Bd);slot=(slot+1)&15;Yu=Y0 Yu+1,16);Ce;}};Ze LinkHistory Y4;Vj V9 Yi,Ur Yi;Vj trust Yi,
active Yi,na;Vj rare,activeP;Vh conf,Jc;Yc updateCoalitions(Cf Y7 N<4)Zd;Vh ev Yi,tmp Yi;Z9+1<N;++i Ya a=Ux],b=Ux+1];ev[i]=sv(Qw*Yh V7(Qw Xa freq=0;Xh<Qt;j++)freq+=Y4.Ys[a][j]==b;trust[a]=freq;ev[i]+=conf*(Kp+40*Yh)*freq/16.;tmp[i]=ev[i];}na=0;trust[Z3.Hs]=0;Xh<N;j++Hr trust[j]<rare)active[na++]=j;Zc qidx=((Ht)*58)/100;Kb(tmp,tmp+qidx,tmp+(Ht))Vi thr=tmp[qidx]Xa Xy=0;U5 Y7 Bd==N||ev[i]<thr||i-Xy+1>=16||!Zu(16)){Ua=Xy;k<=i;++k){V9[X3]=i-k+1;Ur[X3]=k-Xy+1;}Xy=Bd;}}}Vj BADA Yi,W1=0;Vh BESTV Yi;Yc refreshBad(Yv){Ze pair<Za,Zc>Wm Yi;Zc n=0;Yj+1<Hx Ya a=X3,b=Z3[W7 Vi v=sv(Qw*Yh V7(Qw;Wm[n++]={v-Xj v,Ch)-Th*Ba[b],a};}W1=Xj 1,Y0 n,N/10));Kb(Wm,Wm+W1-1,Wm+n);Z9<W1;++i)BADA[i]=Wm[i].Xw;}Kh propose(Cf,Uh&m,Z0 Zt=0){Zv r0=Va;Zj b0=K2(r0 W4,b1=K2 r0;if(N>=5&&b0<(Zt?3650722201u:2018634629u)Ya x=Wr(((Zv)b1*K2 N)W4,y;{V5 xb=Yg[BADA[((b1 La)*K2 W1)La]],msk=-Wr((W1!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}V5 px=Z3[x];Zh Zj cs=Y0 Zt?Zt:24u,K2 Ka[px]);Zv r1=Va Xa prefDir=Pj(Zt Cu&&(r1 W4<1073741824u Hn=Y4.Ys[px][Zu(Qt)Li y=Vz;}Ve!cs||K2(r1 W4<687194767u)y=Wr(((Zv)K2 r1*K2 N)W4;Y1{Zj k1=1u+K2(((Zv)K2 r1*cs)W4 Xa entry=C6[Zr)px*24+Zu(Wr k1)];y=Yg[entry&0xFFFF];prefDir=entry La;Vc Kv Zv r2=Va Xa glim=(Zt||K2(r2 W4<2576980378u)?Y0 6,N):N;Zc Ju=1+Wr(((Zv)K2 r2*K2 glim)W4;Zh Yt lt=x<y;Yt sd=(r2&1ULL)!=Pj(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zq Zt&&((r2>>42)&7ULL)<3ULL Ya clen=sd?V9[Z3[y]]:Ur[px];Ju=clen Wv a1=sd?x+1:Tt,x-Ju+1),b1p=sd?y:x+1,c1=sd?Y0 Ht,y+Ju-1):y-1;Zc b2=sd?Y0 x,y+Ju):Xj y+1,x-Ju+1);Xx=0;Ue=lt?a1:y;Jm=lt?b1p:b2;Uc=lt?c1:x;Ww;Yq}if(N>=3&&b1<1073741824u Ya p1=Zu(N),d=1+pickDist(Vb),p2=p1+d;if(p2>=N)Yb Xx=1;Ue=p1;Uc=p2;Jm=-1;deltaSwap(W8;Yq}Zj rl=K2(Va W4 Xa Wy=1+(rl>=2362232013u)+(rl>=3435973837u)Zq rl>=3951369912u)Wy=4+Zu(5)Xa d=pickDist(Vb),i=Zu(N);Zh Yt fw=(Va&1ULL)!=0;Xx=0;Ue=fw?i:i-d;Jm=fw?i+Wy:i;Uc=fw?i+Wy+d-1:i+Wy-Pl(Ue<0||Jm<=Ue||Uc<Jm||Uc>=N)Yb Ww;Yq}Wq four(Cf,Uh&m,Zc Yy,Zc C9){Zv r=Va Xa x=Zu(N),y Zq(r&7)<2&&W1)x=Yg[BADA[Zu(W1)]]Xa u=Z3[x]Zq(r&24)&&Ka[u])y=Yg[C6[24*u+Zu(1+Zu(Y0 12,Ka[u])))]Vo];Ve(r&32)Cu Ya Q5[Zu(Qt)Li y=Vz Lz y=Zu(N)Zq Kv Zc a=Y0 x+1,y),c=Xj x+1,y)Xa p=1+Zu(Yy),q=1+Zu(Yy)Zq(r&192)Lf)p=V9[Z3[y]],q=Ur[u]Zq((r>>12)&15)<(Z0)C9)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q Lz b=a+p,d=c+q;if(a<0||b>=c||d>N)C3;m.j=c;Z4 cross=L6 Ya x=Uo(i-1),y=Uo(j-1),v=Uo(i),w=Uo(j)P0(y,w),t=sr(x,w)P1;};cross(a,c);cross(b,d);Kr=(Yn[d]Bc[b])*(Yw[c]Cb[a])-(Yw[d]Cb[b])*(Yn[c]Bc[a]);Yq}Wq fourPrec(Zh J8;Ws)Ca:K6[X3]Hr Vz>=b&&Vz<d)Yb Ua=c;k<d;k++)Ca:V8[X3]Hr Vz>=b&&Vz<c)Yb Yq}Wq fourFeas(Zh J8;Ws)if(k+d-b>hi[X3])Yb Ua=c;k<d;k++Hr k+a-c<lo[X3])Lv step=d-c-(b-a)Zq step)Ua=b;k<c;k++Hr k+step<lo[X3]||k+step>hi[X3])Yb Zd fourPrec(W8;B9 fourApply(J8;Zc temp Yi;Z4 p=Z3.J2;Bv(p+a,p+b,temp);Bv(p+c,p+d,H2)Q4+a+(d-c),p+b,(c-b)*Y9);Bv(temp,H2,p+d-(b-a));Bv(H2,H2+(d-c),p+a);s.Qd(a,d-1);}Wq Jd(Zh Yf){Zd Xx==2?fourFeas(W8:Xx==0?feasibleBlock(W8:Tg(W8;}Z6 Yp applyMove(Yf Y7 Xx==2)fourApply(W8;Ve Xx==0)applyBlock(W8;Y1 applySwap(W8;s.Qb;}Lu deltaF(Zh Yf,Zc phase,Za Zz=V3 Y7 phase==0)Zd-Lg)Kr*Xk;X9 v=dlogqFast(s.G,Yh,Lg)Jj*0.001)-Zz*Lg)Kr*Xk-Lg)Jl*2e-6;Zd(Hv+Kr>B&&Kr>0)?-Z8:v;}Vh Pa(Cf,Zc phase Qk sum=Pi cnt Q6 it=0;it<4000&&cnt<600;it++){H4,phase)Zq d<0&&isfinite(d)){sum+=-d;cnt++;}Pf cnt?(sum/cnt)/0.9:1e-6;}Ze Zn Jv;Vh U9=-Z8;Yc Yx(Yv Y7 Hv>B)Zd;Za f=s.F(H9 f>U9){U9=f;Jv=s;}B9 budgetPhase(Zk,X8,Hp){Zn Bw=s;Za T0=Pa(s,Vb,0),T=T0,Wa=V3/T,Xy=Zp Zi long it=0;Hv>B;it++Y7
(it&255)Lf Qk t=Zp L8/Xj 1e-9,Zy-Xy);T=T0*pow(1e-4,Vx);Wa=V3/T;}H4,0)Zq d<0&&Ql>=fastAccept(d*Wa)T2!Jd(W8)Zf Vp Zq Hv<Bw.Y6)Bw=s;}s=Ly(Bw);}Yr Zo{Ze Ub X7=1000000;Yt Wb=Zs Zc Wn=0,Y8 Yi={},D Yi,Wc Yi;alignas(32)X5 LOK[528],HIK[528],Xb[528];Yp adjust(Yv){Yj<Hx Ya&w=Wc[X3];w=Un w+(D[k]?2:-1),4,20);}Wu s);Yj<Hx)Y8[W7=Y8[k]+D[k];Wn=Y8[N];}Vj Xc(Zc v,Pg){Zd Xj{0,Vu-k,k-Vm});}Yp refresh(Yv,Pg Hn=X3;LOK[k]=Vu-k;HIK[k]=k-Vm;Xb[k]=Wc[v];D[k]=Xb[k]*Xc(v,k);}Yp Wu Yv){Yj<Hx)L1,k)Wv Vt(Zh Uh&m)Kj Wn?Y8[Tx]-Y8[Ue]:0;}Hu Reject>Yt run(Zc Je,Zc to,Zc sh,Zc&Xp,Reject&Wd)Zh{Zb j0=Je;j0<=to;j0+=16 Ya mx=0,sum=Pj(j0+15<=to){Zb j=j0;j<j0+16;Cp];}}Y1{Zb j=j0;j<=to;Cp];}Vc mx>8)Yb Xp+=sum;if(Wd(Xp))Yb}Yq}Hu Reject>Zc Vk(Zh Yf,Zc Ti,Reject Wd)Zh{if(Wb)Zd 0;V5 a=Ue,b=Jm,c=Uc;if(Xx==2 Ya j=m.j,d=c+1,z=-Ti Zq!run(a,b-1,d-b,z,Wd)||!run(j,c,a-j,z,Wd)||!run(b,j-1,d-j-b+a,z,Wd))Zd X7;Zd z;Vc Xx Ya Ud[c],u=Xc(x,c),v=Xc(y,a)Zq Xj Jo>8)Zd X7;Zd Xb[a]*u+Xb[c]*v-D[a]-D[c]Wv Xp=-Ti;if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)Zd X7 Zq!run(a,b-1,c-b+1,Xp,Wd)||!run(b,c,a-b,Xp,Wd))Zd X7;Zd Xp;}Yp Tj(Zh Yf,Zc Xp Y7 Wb)Zd;V5 was=Wn;Wn+=Xp;V5 a=Ue,c=Uc;if(Xx==1){L1,a);L1,c)Lz Ua=a;k<=c;++k)L1,k)Zq Wn){Ua=was?a:0;k<=(was?c:Ht);++k)Y8[W7=Y8[k]+D[k]Zq was&&Xp)Ua=c+2;k<=N;k++)Y8[k]+=Xp;}}};Vh rent;Ze X9 blend=0.253,alive=1.29,valuePrice=1.16;Ze X9 drop=2.4;Yc rerank(Yv,Zc u Ya i=Ku,Yu=Tv r=1./(Uw)Vi Wm[24],Vg=0.002+100.0*Yh;Zc*Qo=C6.J2+24*u;Ca:X6[u]Ya j=Vz,p=Uo(j-1)Vi join=sv(Jo*Yh V7(Jo,lost=sv(p,v)*Yh V7(p,v)Xa dv=W6(v,i+(i<j)),du=W6(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yn[j]Bc[Bd],pm=Yw[j]Cb[Bd];dCv=Kt*pm-Vv*om;dCu=om*Ta[u]-pm*O[u]Lz{ll om1=Yn[Bd]Bc[j+1],pm1=Yw[Bd]Cb[j+1],om2=Yn[i]Bc[j],pm2=Yw[i]Cb[j];dCv=om1*Vv-pm1*Kt;dCu=O[u]*pm2-Ta[u]*om2;}Za penV=Vg*Y0 0.5,0.06*dv)+Un 0.65*Za(dCv)Pv)Vi penU=Vg*Y0 0.5,0.06*du)+Un 0.65*Za(dCu)Pv)Xa entry=((penV<=penU?2:1)<<16)|v;Za forgone=p<0?0:lost-res[p]Vi Xo=join-rent*Ty-Th*forgone-(1-Th)*Ba[v]*Jb-Y0 penV,penU)-Vg*(0.25*abs(i-j)/N)Zq p>=0)Xo-=Jc*Vg*(trust[p]/16.0)Zq v==X6[u].Xz())Xo+=.35*Vg;Za z=join*r,reg=z-(Ba[v]+res[u])*r,di=abs(Bd-j),fee=r*Ty Vi pu=dCu*(r*Xk),pv=dCv*(r*Xk)Vi Lp=Un Y0 pu+.1*du,pv+.1*dv),-1.,3.)Vi Hc=.29*Y0 8.,.2*Y0 du,dv))-.74*Y0 1.,.2*du)-.54*Y0 1.,.2*dv)Vi Lq=1.9*z+3.02*reg-1.16*Xj 0.,reg)-1.18*forgone*r-1.37*Y0 1.,fee);Lq+=Hc-.4*Y0 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X6[u].Xz());Lq-=alive*(p>=0?trust[p]/16.:0.);Lq-=valuePrice*(.39*Un pu,-1.,3.)+.25*Un pv,-1.,3.)-.24*Un Y0 pu,pv),-1.,2.)+.71*Lp+.51*Un Lp,0.,2.));Xo=(1.-blend)*Xo*(r*4.9)+blend*Lq-drop*(Bd==j)Xa k=Yu++;Y5 k&&Wm[k-1]<Xo){Wm[k]=Wm[k-1];Qo[k]=Qo[k-1];--k;}Wm[k]=Xo;Qo[k]=entry;}}Vh initialExtraPrice(Yv Qk sum=Bn;Ki)sum+=abs(Za(Kt)*Yw[N]-Za(Vv)*Yn[N])*Xk;Zd Un 0.003*N/(sum+0.1),0.45,4.0);}Vj tableQ Yi[32],slotsQ[25][32];Ze Zj Zl Cc;Yc fillQ(Zc u,Z0 sh Ya cs=Y0 sh,(Z0)Ka[u]);Z9<32;++i Ya h=slotsQ[cs][i];L4[i]=cs?C6[u*24+h]:u;}B9 initQ(Z0 sh){Z9<=N;i++)Zl[i][N]=Zl[N][i]=0;Ua=1;k<=24;++k Qk prob=0,g=Pi j Q6 i=1;i<=k;++i)g+=V3/i;Z9<k;++i){prob+=g/k;g-=V3/(Bd);Y5 j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Yo++u){fillQ(u,sh)Jn)Zl[Wj=(sr(Jo&Vf+((sr(Jo Vr<<19);}}Vj oldP=2,GAP=6,coalP=3;Wq quick(Cf,Uh&m){Zv r=Va Xa u=Jk Zv(Zj(r))*N)W4 Zq Zc(r>>Ko(r La Vo)*na)La];Ve(r&3)Lf&&W1)u=BADA[((r La Vo)*W1)La]Xa id=0,x=Ku,e=L4[(r>>35)&31]Xa v=e Vo;if(Jk r>>47)&7)<oldP Cu){id=((r>>56)*Qt)>>8;Q5[id]Zq v<0||Uo(x+1)==v){id=Y4.alternative(u,id,(r>>4)&255);Q5[id Li}e=v Wv y=Vz Zq Kv Yt X1=x<y;Yt X2
=((e La)&&((r>>40)&3))?Yt(e Vr:Yt(r>>42&1)Xa Ju=1+Jk(r>>50 Vo)*GAP)>>14)Zq Jk r>>43)&7)<coalP)Ju=X2?V9[v]:Ur[u];{if(X2?(x+Zc(X1)<Vu-8||x+Zc(X1)>Vm+8):(y-Zc(X1)<Kk-8||y-Zc(X1)>Qr+8))Yb Vc!(e La)&&oldP>Zc(r>>47&7)Cu Ya ref=id;Ju=Pl(X2){Y5 y+Ju<N&&Y4.Ys[Z3[y+Ju-1]][ref]==Z3[y+Ju])++Ju Lz{Y5 x>=Ju&&Y4.Ys[Z3[x-Ju]][ref]==Z3[x+1-Ju])++Ju;}}Zc z=X2?y+Ju:x+1-Ju;Zc a=Ue=X1?Y0 x+1,Tt,z)):y;Zc b=Jm=X1?(X2?y:x+1):Y0 x,Xj y+1,z))Xa c=X1?Xj y,Y0 N,z)):x+1;Uc=c-1;Zc i=a?Z3[a-1]:N,j=Z3[b-1],k=Z3[c-1],A=Z3[a],D=Z3[b],C=c==N?N:Z3[c];Zj g=Zl[i][D]+Zl[j][C]+Zl[k][A],h=Zl[i][A]+Zl[j][D]+Zl[k][C];Jj=Zc(g&Xm-Zc(h&Xm;Jl=Zc(g Jr-Zc(h Jr;Kr=(Yn[c]Bc[b])*(Uz)-(Yw[c]Cb[b])*(Uv);Yq}Vj crossed Yi[6],xc Yi,scan;Vh term,Jw;Ze X5 Lr Cc;Z6 Zc Bx(Yv,Zc a,Zc c Q2=Z3[a-1],v=Z3[c-1],Ud[c];Zd Lr[u][y]+Lr[v][x]-Lr[u][x]-Lr[v][y];B9 pairCuts(Yv,Zc u Ya a=Ku+1,n=0,k[6]Zq a<N)Zb z=0;z<Ka[u];z Bb b=Yg[C6[24*u+z]Vo]Xa d=abs(b-a)Zq!b||d<2 Xu v=Z3[b-1],Ud[b]Xa A=W6(x,b)+W6(y,a)Xa B=W6(u,b-1)+W6(v,a-1)Xa g=Bx(s,Qw-Zc(term*28000*Lg(d)/N+.16*Y0 9,Y0 A,B)))H9 n>=6&&g<=k[5]Xu t=Y0 n,5);Y5 t&&k[Pq<g)k[t]=k[Pq,Hy[t]=Hy[Pq,--t;k[t]=g;Hy[t]=y;n=Y0 6,n+1);}xc[u]=n;}Wq braid(Lj,Zc Yy,Zc C9 Q2=U2(N),x=Ku+1 Zq!xc[u]||x>=N)Lv y=Yg[Hy[U2(1+U2(xc[u]))]]Zq x>y)Qp(x,y)Zq!x||x+1>=y)Lv a=0,b=0,c=0,d=Tv Z1=-1e99;Xh<scan;j++){Zv w=Kl Xa i=1+Jk(w W4*Yy)W4 Xa k=(w&15)<(Z0)C9?i:1+Jk(w>>8 Vo)*Yy)La)Xa A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zq!A||A<0||B>=C||D>=N Xu f=w&16?Bx(s,A,C):Bx(s,B,D);ll Y6=(Yn[D]Bc[B])*(Yw[C]Cb[A])-(Yw[D]Cb[B])*(Yn[C]Bc[A])Vi q=f-Y6*Jw;if(q>Z1)Z1=q,a=A,b=B,c=C,d=D,Kr=Y6;Vc!a)C3;m.j=c;Z4 Cr=L6 Ya x=Pr,y=Z3[j-1],v=Ux],w=Z3[j]P0(y,w),t=sr(x,w)P1;};Cr(a,c);Cr(b,d);Yq}Vh coins[4096];Vj multiK,nShift;Wq fan(Lj,Za Wa,Za Zz,Za slack,Za&Wo){Zv a=Kl,b=Kl Xa u=Jk Zv(Zj(a))*N)W4 Zq Zc(a>>Ko(a La Vo)*na)La];Ve!(a&3)&&W1)u=BADA[((a La Vo)*W1)La]Xa i=Ku+1,e=L4[a>>35&31],v=e Vo;if(Zc(a>>46&7)<oldP Cu){Q5[(a>>56)*Qt>>8 Li e=v Wv j=Vz Zq i==j||i-1==j)Yb Yt X2=e La&&(a>>40&3)?Yt(e Vr:Yt(a>>42&1)Zq X2?W6(v,i-(i>j))>8:W6(u,j-(i<=j))>8)Lv x=i==N?N:Ux],y=!j?N:Z3[j-1];ll q=Yn[j]Bc[i],p=Yw[j]Cb[i]Vi P=Xk*Zz*p,Q=Xk*Zz*q;Zc Ju=Zc(a>>43&7)<coalP?(X2?V9[v]:Ur[u]):1+Jk(a>>50)*nShift)>>14)Xa mn=i<j?(X2?j+1:0):j+1,mx=i<j?(X2?N:i-1):i-Pl(mn>mx)Lv k=X2?Y0 mx,j+Ju):Xj mn,i-Ju);Zj l=Zl[Wj,h=Zl[u][x]+Zl[y][v];X9 Vg=Yh*Kp;Za th=1/Wa,Z1=Pi kept=-1;Zb t=0;t<multiK;t Bb w=k+(X2?t:-t)Zq w>mx||w<mn)w=X2?mn+t-1:mx-t+Pl(w<mn||w>mx)Xg Zc o=w?Z3[w-1]:N,d=w<N?Z3[w]:N;Zj ge=l+Zl[y][d]+Zl[o][x],Ti=h+Zl[o][d]Xa dg=Zc(ge&Xm-Zc(Ti&Xm,dr=Zc(ge Jr-Zc(Ti Jr Vi Jx=coins[b&4095]*th;Za z=slack+dg*Vg-dr*2e-6-(Yn[w]Bc L5*P+(Yw[w]Cb L5*Q+Jx;if(z>Z1){Z1=z;Wo=Jx;kept=w;Jj=dg;Jl=dr;Xg}b>>=12;Vc kept<0)Yb k=kept;Ue=Y0{i,j,k});Uc=Xj{i,j,k})-1;Jm=i+j+k-Ue-Uc-1;Kr=(Yn[k]Bc L5*p-(Yw[k]Cb L5*q;Yq}Vj maxBlock,extendC;Kh lift(Yf,Zo&w,Za Jx,Uu,RNG&r Xi=Tx;Yt Xf=b-a<c-b;if(Y0 b-a,c-b)>4||c-a<3)Yb Zv keep[8]={};Z4&Qo=Xf?Tc:Tb;Z4 Cr=Vn v Lh*p=&Qo[Ln*v]Yz z=0;z<Ln;z++)keep[z]|=p[z];}Xa l=Xf?b:a,h=Xf?c:b;Ua=Xf?a:b;k<(Xf?b:c);k++)Cr(X3)Xa p Yi,t Yi,n=0,f=0;Yt spread=extendC&&U2(16)<extendC;Zc Qq=-1;Zb d=0;d<h-l;d Bb k=Xf?l+d:h-d-1,x=X3;Yt force=keep[x>>6]>>(x&63)&1 Zq!force&&spread&&k==Qq){force=Ho Cr(x);Vc force Y7 n>=maxBlock)Yb t[n++]=x;if(spread&&((Xf?V9[x]:Ur[x])>1))Qq=k+(Xf?1:-1)Lz p[a+f++]=x;Vc!n||!f)Yb if(Xf){Bv(L2+a,L2+b,p+a+f);Bv(t,t+n,p+c-n)Lz{Tk(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Bv(L2+b,L2+c,p+a+n)Wv dg=0,de=0,Vk=-w.Vt(m)
,u=Uo(a-1),v=u;ll po=Yn[a],dc Q6 i=a;i<=c;i Bb x=i==c?Uo(c):p[i],y=Uo(i);Zj j=sr(u,x),k=sr(v,y);dg+=Zc(j&Vf-Zc(k&Vf;de+=Zc(j Vr-Zc(k Vr;u=x;v=y;if(i==c)Xg Zc d=W6(x,i)Zq d>8)Yb Vk+=d*w.Wc[x];dc+=(po-Yn[Yg[x]])*Ta[x];po+=O[x];Vc Hv+dc>B||dg*Kp*Yh-de*2e-6-Zz*dc*Xk+Jx<=Zx*Vk)Yb Bv(p+a,p+c,L2+a);s.Qd(a,c-1);Hv+=dc;s.Gi+=dg;s.Ei+=de;s.syncGE();w.Tj(s,m,Vk);Yq}Vh By[65536],therm,baseNoise;Vj lenG,keepG;Kh heatBath(Lj,Za Wa,Uu,Za&Wo Ya a=(W1&&U2(4)Lf)?(Yg[Bh]+1)%N:U2(N)Xa Wy=Y0 N-a,U2(16)<keepG?V9[Z3[a]]:1+U2(lenG))Xa b=a+Wy,Ud[b-1],lo0=0,hi0=N-Wy;Zb i=a;i<b;i++Q2=Ux];lo0=Xj lo0,Kk-i+a);hi0=Y0 hi0,Qr-i+a)Yz v:V8[u]Hr Vz<a)lo0=Xj lo0,Vz+1)Yz U4)if(Vz>=b)hi0=Y0 hi0,Vz-Wy);Vc lo0>hi0)Lv l=Uo(a-1),h=Uo(b);Z4 Xo=L6){Zj z=sr(i,j);Zd Zc(z&Vf*Yh*Kp-Zc(z Vr*2.e-6;}Vi Jb=Zz*Xk*(Uz),beta0=Zz*Xk*(Uv)Vi c0=Xo(l,x)+Xo(y,h)-Xo(l,h)-Jb*Yn[a]+beta0*Yw[a];Z0 Vq=Kl Vo;Za T=therm/Wa,ss=Pi Wz=Cg Z1=c0+T*baseNoise*By[Kl Vo]-Y0 2.e-3,Zx*8)Yz k=lo0;k<=hi0+Wy;k++Y7(k>=a&&k<=b)||(k<a?k:k-Wy)<lo0||(k<a?k:k-Wy)>hi0 Xu i=Uo(k-1),j=Uo(k)Vi z=Xo(i,x)+Xo(y,j)-Xo(i,j)-Jb*Yn[k]+beta0*Yw[k]Vi nx=By[(Vq+k)Vo]*T;if(z+nx>Z1)Z1=z+nx,Wz=k,ss=nx;Vc Wz<0)Yb Ue=Y0 a,Wz);Uc=Xj b,Wz)-1;Jm=Wz<a?a:b;Ww;Wo=Xj 0.,ss);Yq}Vj invK,invQ Yi[12],nr Yi;Yc Uy{Vy v Bb n=Tv Qn[12];Yd{if(Xb[Wj<-1e6 Uj x=Xb[Wj-Jb*res[u]Xa t=Y0 11,n)Zq n==12&&x<=Qn[11])Zf Y5 t&&x>Qn[Pq)Qn[t]=Qn[Pq,T3[t]=T3[Pq,t--;Qn[t]=x;T3[t]=u;n=Y0 12,n+1);}nr[v]=n;}}Vj layers;Vh Tl,Ls,recovery;Vh weightR,limitR,pruneR,Bz;Ze array<ll,3>oldKey[24];Vj Qe;Vj tick,B1;Vh caution;Vj dead Cc;Vj nextK,stepK;Z6 Yp turn(K4,Zh Uh&m,Zc Xp Y7 w.Wb){Vp;Zd Wv*p=C1(t,p,Y9*x)Q4,Bi;Qx(p+y,Co+y,p,Y9*x);Qx(p,t,Y9*y)Wv was=w.Wn;w.Wn+=Xp;Zc Xy=was?Pm[Ue]:0;ll o=Yn[Ue],r=Yw[Ue]Yz k=Ue;k<=Uc;k++Hn=X3;Z4&z=data0[v];Vz=k;Yn[W7=o+=z.o;Yw[W7=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Xb[k]=w.Wc[v];w.D[k]=b*Tt,Xj l,h));Pm[W7=Xy+=w.D[k];Vc w.Wn Y7!was)fill(Pm+1,Pm+Ue+1,0)Zq!was)fill(Pm+Uc+2,Pm+N+1,Xy);Ve Xp)Ua=Uc+2;k<=N;k++)Pm[k]+=Xp;}s.Qb;}Kh Tm;Kh Lt(K4,Zh Uh&m,Za room,Uu,Zc W0 Y7 W0==Qe)Tm=Zs Zc Ti=w.Vt(m);oldKey[W0]={Hv,s.Gi,s.Ei};Z4 no=[]Wr{Yb}Xa v=Ps,m,Ti,no)Zq v==w.X7)Yb turn(s,w,m,v);room-=v*Zx;Zc cuts[3]={Ue,Ue+Tx-Jm,Tx}Xa g=Cg low=1e5;Ua:cuts)if(k&&k<N Ya x=Z3[k-1],y=X3 Lk Vi z=Cj-.002*((e Jr*Kp)-res[x]-Ba[y]Zq z<low)g=k,low=z;Vc g>0 Q2=Z3[g-1],v=Z3[g]Xa limit=Y0 Ka[u],stepK)Xa n=Y0 invK,nr[v])Vi Z1=W0?-Ls:0.,remain=Tv B2=W0?-Ls-limitR*Bz:0.;Za ceiling=W0?pruneR*Bz:0.;Uh more,Pb;Zc arg1=N,arg2=N;Zh Yt branch=W0&&!Tm;Za Xw=Z1,Hd=0.;Zc Jy=limit+n;Zc trials=Jy?nextK:Pi z0=0,Wy=1;Zc a0=Z3[g-1],b0=Z3[g];Zj Ti=Zl[a0][b0]Yz t=0;t<trials;t+=2 Ya z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;Zc i=g,j=g;if(z<limit)j=Yg[C6[u*24+z]Vo];Y1 i=Yg[T3[z-limit]]+1;Zc Ju=Wy Zq++z0==Jy)z0=0,++Wy;if(i==j||i==j+1 Xu a=Y0 i,j),b=Xj i,j)Xa xi=i==g?a0:Pr,yi=i==g?b0:i==N?N:Ux],xj=j==g?a0:j?Z3[j-1]:N,yj=j==g?b0:Z3[j];Zj one=Zl[xi][yj],two=Ti+(i==g?Zl[xj][yj]:Zl[xi][yi]);ll po=Yn[i],pp=Yw[i],O2=Yn[j]-po,P2=Yw[j]-pp;Zc k0=i>j?Xj a+1,b-Ju):Tt,a-Ju),k1=i>j?Y0 b-1,a+Ju):Y0 N,b+Ju)Pw k=X2?k1:k0;if(k==a||k==b)Zf Uh h;Zc L=h.a=Y0 a,k),D=Xj b,k),C=h.b=a+b+k-L-D;h.c=D-Pl(L==Ue&&D-1==Uc&&C==cuts[1]T2!w.Wb&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8)Xu xk=k?Z3[k-1]:N,yk=k<N?X3:N;Zj A=one+Zl[xj][yk]+Zl[xk][yi],Z=two+Zl[xk][yk];h.dGi=Zc(A&Xm-Zc(Z&Xm;h.dEi=Zc(A Jr-Zc(Z Jr;h.dC=(Yn[k]-po)*P2-(Yw[k]-pp)*O2;Za rem=room+h.dGi*Kp*Yh-Ky*h.dEi-h.dC*Zz*Xk;Zc d=w.Vt(h)Zq rem+Zx*d<=B2 Xu p=Ps,h,d,Vn z){Zd rem<=Zx*z+B2;}H9 p
==w.X7||rem<=Zx*p+B2 Uj Qz=room+deltaF(s,h,1,Zz)Vi He=Qz-Zx*p;if(He<=B2)Zf array<ll,3>Wm{Hv+h.dC,s.Gi+h.dGi,s.Ei+h.dEi}Xa ix=W0;Y5 ix<=Qe&&oldKey[ix]!=Wm)ix++Zq ix<=Qe T2 He>0 Y7!Y2,h))Zf turn(s,w,h,p);Yq}{Z4 weak=Vn x,Zc y Y7 x==N||y==N)Zd 0.;Za q=res[x]+Ba[y]Lk;Zd q-Cj+.002*((e Jr*Kp);}Vi opt=Xj{weak(xi,yj),weak(xj,yk),weak(xk,yi)});He+=Y0 ceiling,weightR*opt)Zq He<=Lb Xu x=Z3[L],y=Z3[D-1]Zq tick-dead[x][y]<B1)He-=caution*Bz;if(He<=Lb||!Y2,h)T2 He>Z1 Y7 branch)Pb=more,Xw=Z1,Hd=remain;Z1=He;more=h;remain=Qz;arg1=x;arg2=y;}Ve h.a!=more.a||h.b!=more.b||h.c!=more.c){Pb=h;Xw=He;Hd=Qz;}B2=Xj B2,Lb-ceiling);}}Vc more.b Y7 Lt(s,w,more,remain,L3,W0-1))Yq dead[arg1][arg2]=tick;if(Pb.b&&!Tm){Tm=Ho if(Lt(s,w,Pb,Hd,L3,W0-1))Yq}}}Uh inv;inv.a=Ue;inv.c=Uc;inv.b=cuts[1];inv.dC=-Kr;inv.dGi=-Jj;inv.dEi=-Jl;turn(s,w,inv,-v);Yb}Yr Survival{Zc Ld=0,n Yi,X0 Yi;Yp Tj(Yv){++Ld Qm Q2=X3,v=Uo(k+1)Zq n[u]&&X0[u]==v)n[u]++;Y1 n[u]=1,X0[u]=v;}}Za strength Y3 Kj n[a]&&X0[a]==b?Y0 1.,Za(n[a])/Xj Ld,1)):0.;}}We;Yr Trellis{using U64=Zv;Ze Ub M=3841,H=8192,K=12288,J=4096;Yr Arc{Kc v,Qq;Pk Front{Zc tail,Ys;Za score;Pk Set{U64 Wm;Zc head;ll Wf;U64 sig;Pk Map{Set W2[M+1]Xa Yu=Pi Qo[H]={};X5 W3[4][J],Ys[4][M+1];Yp Wu){Yu=0;memset(Qo,0,sizeof(Qo));memset(W3,0,sizeof W3)Wv slot(U64 x){Z0 g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Y5 Qo[g]&&W2[Qo[g]].Wm!=x)g=(g+1)&(H-1);Zd g Wv Cr(U64 x,U64 sig=0 Ya&i=Qo[slot(x)]Zq!i){i=++Yu;W2[i]={x,-1,0,sig}Yz H1<4;b++Lh&w=W3[b][(sig>>(b*12))&(J-1)];Ys[b][i]=w;w=i;}Pf i;}}tables[2];Front line[2][K];Arc choice Yi[K];X5 p[M]Yi;U64 Wm[512],U8[M],tag Yi,Hf[M]Xa n=Pi Wt=3840;Za Xy=0.283,Ys=Xy;Trellis(){RNG r(93979)Yz z=0;z<512;z++){Wm[z]=(Kl&~511ull)|z;if(z<505)tag[z]=Kl&~(U64(J-1)<<((z&3)*12));}}Yp save(Yv,Za Vx Y7 Vx<Ys||n>=Wt||n>=M-1)Zd;Pc(Z3.J2,N,p[n++]);Ys+=(.985-Xy)/Wt;}Yp solve(Zk,Za Tn,Zc Wg=0,Za Zz=1.){Pc(Z3.J2,N,p[n])Xa r=n+1-Wg;Wh(U8,r,0);Wh(Hf,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->Wu);x->W2[x->Cr(0)].head=0;u[0]={N,-1,0}Vi V4=Yh*Kp;Za Z1=Wk;Zc end=-1,idx=Cg Wo=0;Z4 w=[&]Y3{Zj h=Zl[a][b];Zd(h&Xm*V4-(h Jr*Ky;}Xa by[M]Qm Px y->Wu)Yz j=0;j<r;j++Hn=p[j+Wg][k];U8[j]^=Wm[v];Hf[j]^=tag[v];by[j]=y->Cr(U8[j],Hf[j])Wv q=Pi ref=X3,Jc=k?Z3[k-1]:N;Wo+=w(Jc,ref)Bc[k]*Ta[ref]*Xk*Zz;Zb h=1;h<=x->Yu;h++){Set&Je=x->W2[h]Zq Je.head<0)Zf Zb H1<4;b++)Zb t=y->W3[b][(Je.sig>>(12*b))&(J-1)];t;t=y->Ys[b][t]){U64 Xp=Je.Wm^y->W2[t].Wm;Zc z=Xp&511 Zq(z&3)!=b||z>=N||Xp!=Wm[z]||lo[z]>k||hi[z]<k Uj Qz=-1e30;Zc arg Q6 i=Je.head;i>=0;i=u[i].Ys Qk f=u[i].score+w(u[i].tail,z)Zq f>Qz)Qz=f,arg=i;}Qz-=Je.Wf*Ta[z]*Xk*Zz;Set&to=y->W2[t];to.Wf=Je.Wf+O[z]Zq q>=K)Zf choice[k][q]={(Kc)z,(Kc)arg};v[q]={z,to.head,Qz};to.head=q;if(t==by[r-1]Ya X0=k+1<N?Z3[W7:N;Za f=Qz-Wo+w(z,X0)-w(ref,X0)Zq f>Z1)Z1=f,end=k,idx=q;}++q;}Vc!q)Xg Qp(Jo;Qp(x,y);Vc end<0)Zd;Z4 Cs=Z3;Ua=end;k>=0;k--Lh a=choice[k][idx];idx=a.Qq;Cs[k]=a.v;Vc X4(Cs)&&scoreF(Cs)>s.F()+Wk Y7 fullCost(Cs)<=B)s.Wu Cs),Ym Ve Zz<2.5&&Zp<Tn)solve(s,Tn,Wg,Zz==1.?1.5:2.5);}}};Ze Trellis net;Yr Flow{Zv known Yi[8]={};X5 Qq Yi={},Lp Yi={}Xa periods=Tv turn=1.,nov=1.,response=1.,switched=-1.;Yp observe(Yv,Za Xq Ya dif=0,Cr=0,dist=0 Qm Q2=X3,v=k==Ht?N:Z3[W7;Zv&Qo=known[u][v/64],h=Qi(v&63);dif+=v!=Qq[u];Cr+=!(Qo&h);Qo|=h;dist+=Y0 12,abs(Lp[u]-k));Lp[u]=k;Qq[u]=v;Vc++periods==1)Zd;Za z=dif+.03*N;turn+=.2*Lg(dif)/N-turn);nov+=.2*(Cr/z-nov)Vi movement=Un dist/(9.*z)-(1.23-.46*Xq),-.55,.55);response=exp(0.5625*movement)Vi detect
=nov;if(switched<0&&Xq<Tl&&Xq>=.18&&detect<0.07){switched=Xq;Tl=Xq;}}}K7;Yr Pivot{Zc mode=1,extent=12,outer=5;Zc every=2048,C9=5;Za heat=.35,Xy=.28;Yr Option{ll Y6;Za Wm;Zc cut,He,risk,Xp;Pk List{Option a[16]Xa n,edge;Yp put(Option q Ya j=n++;Y5 j&&a[j-1].Wm<q.Wm)a[j]=a[j-1],--j;a[j]=q;}Pk Pick{Uh m;Zc mid=0,Xp=Tv Xo=0,Wm=0;};Vh jitter(Za amp,Z0 C8,Zc u,W9 amp*By[((C8^Z0(u*509+v))*0x9e3779b9u)La];}Yt choose(Yv,Zh Zo&w,Zc h,Uu,Za Jx,Za scatter,Z0 C8,Pick&Cs){List X1[41],Xf[41]Xa sizes[2]={};X9 V4=Yh*Kp;Zh Yt clean=Bm+s.G>=1.;V5 f=Z3[h-1],t=Z3[h];Z0 Bu=Zl[f][t]Pw n=X2?N-h:h;Z4 groups=X2?Xf:X1;Zb Jf=0;Jf<=Y0 n-1,extent);Jf Bb i=X2?h+Jf:h-Jf;Zc u=X2?Ux]:Pr Zq W6(u,h-1+X2)>8||(!Jf&&mode==2))Zf Z4&q=groups[sizes[X2]];q.n=0;q.edge=u Zq!Jf)q.put({0,0,h,0,0,0});Y1 Zb Wy=1;Wy<=Y0 n-Jf,outer);Wy Bb c=X2?i+Wy:i-Wy;Uh m;Ue=X2?h:c;Jm=i;Uc=(X2?c:h)-1 Zq!Y2,m))Xg Zc Xp=Ps,m,w.Vt(m),[]Wr{Yb}H9 Xp==w.X7 Xu p=c?Z3[c-1]:N,d=c<N?Z3[c]:N;Z0 Ti=Zl[p][d]+Zl[Pr][Ux]];Z0 Lq=X2?Zl[p][t]+Zl[Pr][d]:Zl[p][Ux]]+Zl[f][d]Xa g=Zc(Lq&Xm-Zc(Ti&Xm,r=Zc(Lq Jr-Zc(Ti Jr;ll money=(Yn[Tx]Bc L5*(Yw[i]Cb[Ue])-(Yw[Tx]Cb L5*(Yn[i]Bc[Ue]);q.put({money,g*V4-r*Ky-money*Zz*Xk-Xp*Zx,c,g,r,Xp});Vc q.n)++sizes[X2];}}Zb Uk<sizes[0];a++)Zb H1<sizes[1];b++Lh&x=X1[a];Z4&y=Xf[b]Xa u=x.edge,v=y.edge Zq(u==f&&v==t)||(mode==3&&u!=f&&v!=t))Zf Z0 e=Zl[Wj Xa g=Zc(e&Xm-Zc(Bu&Xm,r=Zc(e Jr-Zc(Bu Jr Vi Pd=g*V4-r*Ky+Jx;Za noise=jitter(scatter,C8,Jo Vi Q7-1.e-12;Z9<x.n;i++Lh&l=x.a[i]Zq clean&&l.Wm+y.a[0].Wm<cutoff)Xg Xh<y.n;j++Lh&z=y.a[j]Zq clean&&l.Wm+z.Wm<cutoff)Xg Uh m;Ue=l.cut;Uc=z.cut-1;Jm=Ku+1;m.j=Vz;Jj=g+l.He+z.He;Jl=r+l.risk+z.risk;Kr=l.Y6+z.Y6;Zc Xp=l.Xp+z.Xp;Za d=Ul,1,Zz)-Zx*Xp;if(d+Jx<=0 Uj Wn=d+Jx+noise;if(Wn>Cs.Wm)Cs={m,h,Xp,d,Wn},Q7-1.e-12;}}Pf Cs.mid!=0;B9 apply(K4,Zh Pick&Cs Lh&m=Cs.m;Zc h=Cs.mid;Z4 b=L2 Zq Jm<h)rotate(b+Ue,b+Jm,b+h)Zq m.j>h)rotate(b+h,b+m.j,b+Tx);Bj s.Qb;w.Tj(s,m,Cs.Xp);}Yt drive(K4,RNG&r,Za Wa,Uu Ya h=1+U2(Ht)Zq W1&&U2(8)<C9)h=Y0 Ht,Yg[Bh]+1);Pick a;Z0 C8=Kl Zq!choose(s,w,h,L3,coins[C8&4095]/Wa,heat/Wa,C8,a))Yb apply(s,w,a)Zq!w.Wn)Ym Yq}};Yc refreshValues(Yv){Zb Uk<N;++a){Ch=-1e9;Zb c:X6[a])Ch=Xj Ch,sv(a,c)*Yh V7(a,c)-Th*Ba[c]);}B9 mirror(K4,Z0 Zt){Bo=!Bo;Qp(O,Ta);Qp(V8,K6);Qp(Tb,Tc);Tk(topo.Yl,topo.Qs);Vw Ya l=lo[i];lo[i]=Ht-hi[i];hi[i]=Ht-l;Cl};Qp(res[i],Ba L5;xc[i]=0;Xh<i;j++){Qp(SR[i*N+j],SR[j*N+i]);Qp(Lr[Qa,Lr[j]L5;Qp(tax[Qa,tax[j]L5;Qp(Xb[Qa,Xb[j]L5;Qp(dead[Qa,dead[j]L5;}}Zb t=0;t<Qt;t Bb a Yi;Wh(a,N,-1);Ye Ya Q5[t]Zq v>=0)a[v]=u;}Yd Y4.Ys[u][t]=a[u];}Y4.Ce;Z4 flip=[&](Zn&x){Tk(x.p.Yl,x.p.Qs);x.Qd(0,Ht);};Qp(V9,Ur)Zq We.Ld){Survival tmp{};tmp.Ld=We.Ld;Wh(tmp.X0,N,-1)Ug a Bb b=We.X0[a]Zq b>=0)tmp.X0[b]=a,tmp.n[b]=We.n[a];}We=tmp;Vc K7.periods Ya Ti Yi;Wh(Ti,N,N)Ug a++){Ti[K7.Qq[a]]=a;K7.Lp[a]=Ht-K7.Lp[a];}Pc(Ti,N,K7.Qq)Ug a++){K7.known[a][N/64]&=~(Qi(N%64))Yz H1<a;b++Lh&x=K7.known[a][b/64];Z4&y=K7.known[b][a/64]Zq((x>>(b%64))^(y>>(a%64)))&1)x^=Qi(b%64),y^=Qi(a%64);}}}flip(s);flip(Jv);w.Wu s)Qm)Pm[W7=Pm[k]+w.D[k];Z9<Qu;i++)Tk(net.p[i],net.p[i]+N)Xa lower Yi,upper Yi;Ye Ya a=Kk,b=Qr Yz v:V8[u])a=Xj a,Vz+1)Yz U4)b=Y0 b,Vz-1);lower[u]=a;upper[u]=b;}X9 local=.47,dis=.65,Y6=.72;Yd Vy v++Hr Xb[Wj>-100. Ya i=Ku,j=Vz;Z4 penalty=Vn a,Pg,Zc d Ya Wz=k-(d<k)Vi charge=Za((Yn[k]Bc[d])*Ta[a]-(Yw[k]Cb[d])*O[a])*Xk;Zc Ju=Tt,Xj lower[a]-Wz,Wz-upper[a]));Zd Y6*Un charge,-.4*Bz,2.*Bz)+dis*Bz*Y0 1.,.24*Ju);}Vi fee=Y0 penalty(u,j,i),penalty(v,Bd,j));Xb[Wj=sv(Jo*Yh-Tz(Jo-.075*Ty-local*(fee+Bz
*.55*abs(i-j)/N);}Js;J5;}Ze Ub archEvery=32,archLen=5;Ze constexpr Za archStart=.29,archHeat=1.3;Kh arch(K4,RNG&r,Za Wa,Uu Q2=U2(N)Zq W1&&U2(3)Lf)u=Bh Xa v=L4[U2(32)]Vo;if(U2(3)Lf&&nr[u]){v=u;u=T3[U2(Y0 nr[v],5))]Wv b=Ku+1,c=Vz Zq b+2>c)Lv l=Y0 b,1+U2(archLen)),q=Y0 N-c,1+U2(archLen)H9 U2(2))l=Ur[u]Zq U2(2))q=V9[v]Xa a=b-l,d=c+q;if(a<0||d>N)Lv lo0=Xj{b+1,Kk-4,Vu-5}),hi0=Y0{c-1,Qr+6,Vm+5}H9 hi0<lo0)Yb ll L=Uv,R=Yn[d]Bc[c],P=Uz,Q=Yw[d]Cb[c]Xa Ud[d-1],i=a?Z3[a-1]:N,j=d==N?N:Z3[d],f=Z3[b],t=Z3[c-1];Z0 Cr=Zl[i][f]+Zl[t][j]+Zl[Wj;Z0 sub=Zl[i][x]+Zl[u][f]+Zl[t][v]+Zl[y][j]Vi temp=archHeat/Wa;Za Z1=0;Pivot::Pick Cs;Zb h=lo0;h<=hi0;h Bb k=Z3[h-1],z=Z3[h];Z0 A=Cr+Zl[k][x]+Zl[y][z],B0=sub+Zl[k][z];Uh m;T4=b;m.j=c;Uc=d-1;Jj=Zc(A&Xm-Zc(B0&Xm;Jl=Zc(A Jr-Zc(B0 Jr;Kr=(Yn[h]Bc[b])*P-(Yw[h]Cb[b])*L+(Yw[c]Cb[h])*R-(Yn[c]Bc[h])*Q;Za Hd=coins[Kl&4095]*temp;Za raw=Jj*Yh*Kp-Jl*2.e-6-Kr*Zz*Xk+Hd;if(raw+Zx*w.Vt(m)<=Z1)Zf Uh p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;Z4 no=[]Wr{Yb}Xa X1=Ps,p,w.Vt(p),no)Zq X1==w.X7 Xu Xf=Ps,p2,w.Vt(p2),no)Zq Xf==w.X7 Uj Xp=Ul,1,Zz)+Hd-Zx*(X1+Xf)Zq Xp<=Z1||!Y2,p)||!Y2,p2))Zf Z1=Xp;Cs={m,h,X1+Xf,Xp,Xp};Vc!Cs.mid)Yb Pivot::apply(s,w,Cs)Zq!w.Wn)Ym Yq}Yr Drift{Kc lag[32]Yi;Zc at=Tv ema=Cg observe(Yv,Zc n,Za goal,Zc Kx,Za To,Za Jb Ya different=0,index=at++%n;Vw Q2=Ux],v=Uo(Bd);different+=lag[index][u]!=v;lag[index][u]=v;Vc at<=n)Zd 1.;Za B3=(different+.05*N)/(Kx+.05*N)Vi ref=(N*(1.-exp(-To*8192*n*.46/N))+.05*N)/(goal+.05*N)Vi rel=Un B3/ref,.35,2.5)Zq ema<0)ema=rel;ema+=.17*(rel-ema);Zd pow(ema,Jb);}}drift;Yc Ui(Zn&,RNG&,Zc,Zc,Za,Za);Yc anneal(Zk,X8,Hp,Za heat=V3,Za mu0=Bn Y7 heat>.5&&N>=50)Hb(V1 s.G));X9 curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;V5 mode=1,Yy=4,C9=6;X9 factor=2.09,initprice=0.71,pEnd=0.747;scan=2;term=.6;Za qq=1./Tf;Jw=29000/(qq*100+.002);U5){xc[i]=0;Xh<N;++j)Lr[Qa=Zc(Jw*(qq*sv(i,j)-Tz(i,j)));}Jw*=Xk;X9 live=0.874,kept=1.4,rho=.27,K9=.05;Za ema=-1;Zc hist Yi;Vw)hist[Ux]]=Uo(Bd);V5 chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Za&d:By Qk u=(Zu(1048576)+.5)/1048576.;d=-log(-log(u));}weightR=.9;limitR=.5;pruneR=.7;Bz=Uw;layers=7;recovery=2.18;nextK=30;stepK=5;Tl=.34;X9 grantW=0.76,gateW=1,radiusW=1.5;V5 freq=8;caution=.6;B1=17;X9 lose=2.52;invK=stepK;if(invK&&N>=50)Uy Vi Xq=0;X9 ramp=lose*1.875,pivot=.018;V5 liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Z9<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP=5;conf=1.5;Jc=.06;rent=.05;Zh Yt adapt=N>=20,Xr=heat>0.5;if(Xr){Qt=Y4.slot=0;Wh(V9,N,1);Wh(Ur,N,1);}Za Vg=0.001+38.0*Y0 0.01,Yh)Vi T0=adapt?Vg*(Xr?0.38:0.135):heat*Pa(s,Vb,1)Vi Tend=adapt?Vg*0.055:T0*1e-4;Za Wa=V3/T0,adj=Bn;long X0=Tv Xy=Zp,invDur=V3/Xj 1e-9,Zy-Xy);Ym long U0=0,Vd=0;Zo Hc;Zn peak;Za Hg=-Z8;Zc arcs=0 Zi Zh Z4&Qo:K6)arcs+=Zc(Qo Yk);Zh Z0 Zt=N<50?0u:(4*arcs<N?6:13);V5 fq=15-mode;if(Zt)initQ(Zt);Yt Le=Hw&&Hv<=B;if(Le){Wh(Hc.Wc,N,4);Hc.Wu s);Hc.Wb=Ho Yd if(Kk||Qr!=Ht)Hc.Wb=Zs}Za control=V3;Zc Wp=0;X9 extra=(Hw)?initialExtraPrice(s):Bn;Za Zx=Bn,Zz=V3;Z4 Tp=[&](){Le=false Zq!Xv)Zd;Z4 p=Q9(Z3)Zq X4(p)&&V2<=B)s.Wu p);Y1 s=Jv;Xv=0;Ym}Vi nextMerge=.625;Za reflect=.45;Za project=.18;constexpr Za sens=.92,goalTune=1.1,startLag=.28;Ub tau=15;Ze Pivot dual;RNG pivotRng(Vb.s^0xabb195c18ULL)Zi;;Vd++Y7(Vd&255)Lf Qk t=Zp;tick=1+B1+Zc(Vd>>10)L8*invDur;Xq=Vx;if(Le&&Vx>=project&&Vx<.97){project=Vx+.032;if(Xv){Zn shadow=Jv;Zn Hh=s;Hh.Y6=B+1;Ui(Hh,pivotRng,5,1,1.,Y0 Zy,t+.008)H9 Hh
.Y6<=B Y7 Qu&&Qu<net.Wt)Pc(Hh.p.J2,N,net.p[Qu++]H9 Vx>.43&&Hh.F()>shadow.F()&&Hh.F()-s.F()+Zx*Xv>(Zz-1)*(Hh.Y6-Hv)*Xk){s=Hh;Xv=0;Hc.Wu s);}}}Vc Le&&Vx>=reflect&&Vx<.956&&!(Vd&16383)){reflect+=.25;mirror(s,Hc,Zt);Hg=-1e20;Z4 invert=[](Z4 Qo Ya Qq Yi;Wh(Qq,N,-1);Vw)if(Qo[i]>=0)Qq[Qo[i]]=i;Pc(Qq,N,Qo);};invert(hist);Yj<Y0 tau,drift.at);k++)invert(drift.lag[k]);Vc Le&&Vx>=archStart&&!(Vd&(archEvery-1)))Xh<Xj 1,256/archEvery);j++)U0+=arch(s,Hc,Vb,Wa,L3)Zq Le&&dual.mode&&Vx>=dual.Xy&&Vx<.982&&!(Vd&(dual.every-1))&&dual.drive(s,Hc,pivotRng,Wa,L3))++U0;if(Hw&&Vx>=.08+We.Ld*.15)We.Tj(s)Zq Hw&&!(Vd&16383))K7.observe(s,Vx)Zq Hw Y7!Qu&&Vx>=net.Ys){Hb(Yh);Js;}net.save(s,Vx);Vc Hw&&Vx>=nextMerge&&Vx<.975&&!Uf){nextMerge+=.085;Zn b=Jv;Za f=U9;net.solve(b,Zy,Tt,Qu-960)H9 U9>f+Wk&&U9-s.F()+Zx*Xv>(Zz-1)*(Jv.Y6-Hv)*Xk){s=Jv;if(Le){Xv=0;Hc.Wu s);}}Vc N>=20&&(Vd&16383)Lf Y7!Vd||(Vd&Vf==0)J5;Vc Zt Y7 Cv)updateCoalitions(s,Vb)Zq Xr&&(Vd&4095)Lf Qk f=s.F(H9 f>Hg){peak=s;Hg=f;Vc(Vd&Vf==0){Y4.save(peak);Hg=-Z8;}Vc(Vd&511)Lf Q2=Jk Vd>>8)%N);rerank(s,u);rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,Zt);fillQ((u+1)%N,Zt);Vc Xr)Zz=V3+initprice*extra*Xj Bn,V3-Vx/pEnd);Ve mu0>Bn)Zz=V3+mu0*Xj Bn,V3-1.2*Vx);Vc Le Qk u=Vx/stopsoft;if(u>=V3)Tp();Y1{if(Vd&&!Xv)++Wp;if(Vd&&Cv){control=Un control*exp(.10*(CH*.18-Wp/32.0)),.04,4.0);Wp=0 Zq!Hc.Wb&&(Vd Vo)Lf)Hc.adjust(s);}Zx=Vg*.075*.25*control*pow(2.0/.075,u*u);}Vc adapt&&Vd&&Cv Qk rate=(U0-X0)/8192.0;Za decay=Zt&&Xr?fade:0.01;Za To=factor*(Zt?1.2:V3)*(Xr?0.019:0.003)*pow(decay,Vx*(1+curve*(1-Vx))*cooldown)Xa changes=0;Vw Ya&h=hist[Ux]],v=Uo(Bd);changes+=h!=v;h=v;}Za goal=N*(1-exp(-kept*To*8192/N))Vi B3=changes/(goal+.02)Zq Hw){B3*=K7.response;if(Vx>=startLag)B3*=goalTune*drift.observe(s,tau,goal,changes,To,sens);Vc ema<0)ema=B3;ema+=(B3-ema)*rho;Za step=Un-K9*log(.025+live*ema+(1-live)*rate/(To+1e-6)),-.06,.06);adj=Un adj+step,-1.8,V3);X0=U0;}Wa=V3/(T0*pow(Tend/T0,Vx)*exp(adj));}Ls=recovery/Wa;Uh m;Za Wo=-Pl(Zt&&Vd%GRate==0 Y7!heatBath(J3,Wa,Zz,Le?Zx:0,Wo))Zf}Ve Zt&&(Vb.s>>60)<(Z0)mode Y7!((Vb.s&7)?braid(J3,Yy,C9):four(J3,Yy,C9)))Zf}Ve Zt&&Jk Vb.s>>60))<mode+fq Y7 Wr(Vb.s>>48&15)<chance Y7!fan(J3,Wa,L3*Y0 10,Xv),Wo))Zf}Ve!quick(J3))Zf}Ve!propose(J3,Zt)Uj d=Ul,1,Zz)Zq Le Ya Ti=Hc.Vt(m)Vi Jx=H8;Z4 rescue=[&]Lg bump Y7 Xx||Xq<pivot)Zd;Za grant=Jx*(lose+Xq*Xq*ramp)Zq Xq>=Tl+.01&&d+grant<=bump&&Jk Vb.s>>34)&15)<freq Y7 d+grant+radiusW*Bz<=bump)Zd;Z4 loss=[&]Y3{if(a<0||b>=N)Zd 0.;Zc Ud[b]Lk;Zd res[x]+Ba[y]-Cj+(e Jr*Ky;}Vi opt=Xj{loss(Ue-1,Jm),loss(Uc,Ue),loss(Jm-1,Tx)});grant=gateW*grant+grantW*opt;Vc d+grant>bump&&Y2,m)){Qe=Xq>=Tl?layers:Pj(Lt(s,Hc,m,d+Jx,L3,Qe)){++U0 Zq!Xv)Ym}}}Zq d+Jx+Zx*Ti<=0){rescue(0);Zf}Z4 Wd=Vn x){Zd d+Jx<=Zx*x;}Xa Xp=Hc.Vk(s,m,Ti,Wd)Zq Xp==Zo::X7||Wd(Xp)Y7!Xx&&Xq>=pivot Ya z0=Z3[Ue],z1=Z3[Jm]Xa pay=Hc.Wb?0:Hc.Xb[Ue]*Hc.Xc(z0,Ue+Tx-Jm)+Hc.Xb[Jm]*Hc.Xc(z1,Ue);rescue(Zx*(pay-Ti));}Zf Vc!(Xx==2?fourPrec(W8:Xx?Ha(W8:Y2,m))Y7!Xx&&Zc(Vb.s>>50&15)<liftR&&lift(s,m,Hc,Jx,L3,Vb)){U0++Zq!Xv)Ym}Zf Vc!Xx)turn(s,Hc,m,Xp);Y1{Vp;Hc.Tj(s,m,Xp);}}Y1{if(d<0&&d+(H8)<=0 T2!Jd(W8)Zf Vp;}U0++Zq!Xv&&(d>0||Le||Zz!=V3)&&Hv<=B)Ym}Tp();Ym W1=0;}Ze uint16_t Kd Cc;Vj Vl=0;Yc buildNetEdges(Y7!Qu){Vl=0;Zd;}U5)memset(Kd[i],0,sizeof(uint16_t)*N)Yz r=0;r<Qu;++r){Zh X5*Qo=net.p[r];Yj+1<Hx)Kd[Qo[k]][Qo[W7]++;}Vl=Qu;}Lu Ke Y3{if(a<0||b<0||a>=N||b>=N||!Vl)Zd Bn;Zd Y0 V3,Za(Kd[a][b])/Vl);}Yr Band{using U64=Zv;Yr Kq{U64 a,b;Kq operator&
(Kq x)Kj{a&x.a,b&x.b};}Kq operator|(Kq x)Kj{a|x.a,b|x.b};}Yp mark(Pg){Pt|=Qi(k&63);}Yp del(Pg){Pt&=~(Qi(k&63))Wv W3()Kj a?Xn(a):64+Xn(b)Wv pop(Y7 a Ya i=Xn(a);a&=a-1;Zd i Wv i=Xn(b)+64;b&=b-1;Zd i;}Yt has(Pg)Kj(Pt>>(k&63))&1 Wv Yu()Kj B4(a)+B4(b);}operator Yt()Kj a||b;}};Ze Kq Y8(Zc i){Zd{i<64?(Qi i)-1:Hq,i<=64?0ULL:(Qi(i-64))-1};}Ze Ub M=128,H=1<<16,W=1024,K=24;Yr Job{Zc at,to,early,late,Je,X0,Wy,Zy;ll o,p;Kq V8,pref;Pk Line{Kq rem,due;Zc tm,X0;Z0 hash;Za Xo;Pk Ed{Za raw,f;Z0 code;Zc src;Kc Kf;Pk Back{Kc father,Kf;}Xa Yy=244,degree=15,Jy=112,cap=6;Za Qf=1.;Za fee=0.188,noise=.044,alpha0=.24,disp=.12;Zc cutbin[W*(K+8)]Vi margin=.11,bins=126;Za noise0[4096]Vi wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Yi={}Xa tries=5,land=2;Za breadth=1.04,capRange=.6,wide=1.4;H0>select(Cf Ya n=Y0{N,126,Jy/2+Zu(Jy)}H9 Ql>=chance Ya Xy=Zu(N-n+1)Zq Zu(5)Lf)Xy=Zu(2)?0:N-n;Wh(brk,N,1);Zd{Xy,Xy+n}Wv Yu=Y0 land,(n+10)/11)Vi Hi=Uw,cash Yi,Qz Yi;Zc Kz Yi,Pd[2]Xa X1=N,Xf Q6 i=1;i<N;i Bb a=Pr,b=Ux]Vi ev=sv(Qw*Yh-Tz(Qw;cash[i]=(ev-grip*(res[a]+Ba[b]))/Hi+mix*(Vl?Ke(Qw:We.strength(Qw);Kz[i-1]=i;}cash[0]=.5;Za g=1.e6;Zc W3=Zu(N),Xw=Zu(N)Yz r=0;r<tries;r Bb i=1+Zu(Ht),a=Pr Xa num=Y0 Ka[a],14)Zq!num Xu u=X6[a][Zu(num)]Xa j=Ku Zq!j||abs(j-i)<n/6||abs(j-i)>capRange*N Uj b=cash[i]+cash[j]+(res[a]+Ba[u]-sv(a,u)*Yh+Tz(a,u))/Hi;if(b<g)W3=i,Xw=j,g=b;}Pd[0]=W3;Pd[1]=Xw;Za fuzz=wobble*(.5+Ql)Vi w=wide*Y0 N,Xj n,Zc(n*(1+Ql))))Yz i=1;i<N;++i Ya d=N;Xh<Yu;j++)d=Y0 d,abs(i-Pd[j]))Vi z=(d*Yu-.42*n)/w;Za near=z;Qz[i]=near+breadth*cash[i]-fuzz*By[Va Vo];brk[i-1]=0;}Kb(Kz,Kz+n-1,Kz+Ht,[&]Y3{Zd Qz[a]<Qz[b];});Yj<n-1;k Bb i=Kz[k];X1=Y0 i,X1);Xf=Xj i,Xf);brk[i-1]=1;}X1=Tt,X1-1);Xf=Y0 N,Xf+1)Zq X1<n/6)X1=Pj(N-Xf<n/6)Xf=N;Zd{X1,Xf}Wv Hj=0,tab[H]={},loc[H],own Yi,Jg[M],Us;Z0 Wm[M]Vi Xo[M][M],share[M],Jc[M],V4,Hi;ll po[M],pp[M]Xa pi[M];Job Kf[M];Ed C7[W*(K+8)];Line Xz[W],after[W];Back route[M][W];Band(){RNG gen(212733)Zi Z4&x:Wm)x=gen.Ys();}Za w Y3 Zh{Zj e=Zl[a][b];Zd(e&Xm*V4-(e Jr*Ky;}Yp prepare(Cf,Zc l,Zc r,Yt T9){Hi=Uw;V4=Yh*Kp;Zc m=0;Wh(own,N,-1)Yz i=l;i<r;Ya j=Bd;Y5 j<r&&!brk[j-1])++j;Job&z=Kf[m++];z.at=i;z.to=j;i=j;}Us=m;if(T9)Tk(Kf,Kf+m);po[0]=pp[0]=pi[0]=0;Z9<m;i++Lh&z=Kf[i]Xa a=z.at,b=z.to;Zc low=0,Hg=N;Ws Q2=X3;own[u]=i;low=Xj low,Kk-k+a);Hg=Y0 Hg,Qr-k+a);}z.Wy=b-a;z.early=T9?r-Hg-z.Wy:low-l;z.late=T9?r-low-z.Wy:Hg-l;z.o=Uv;z.p=Uz Zq T9)Qp(z.o,z.p);z.Je=Z3[T9?b-1:a];z.X0=Z3[T9?a:b-1];po[Bd]=po[i]+z.o;pp[Bd]=pp[i]+z.p;pi[Bd]=pi[i]+z.Wy;Jg[i]=i;}sort(Jg,Jg+m,L6){Zd Kf[i].late<Kf[j].late;});Z9<m;i++)Kf[Jg[i]].Zy=i;Zc Vt=l?Z3[l-1]:N,Ys=r<N?Z3[r]:N;Kf[m].X0=T9?Ys:Vt;Kf[m].Je=T9?Vt:Ys;Z4 arc=[&]Y3{Zd T9?w(b,a):w(Qw;}Yz Uk<=m;a++Q2=Kf[a].X0,b=a==m?0:a+1,v=Kf[b].Je;Za z=arc(Jo;Jc[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(T9?Ba[u]-res[v]:res[u]-Ba[v]))+alpha0*(T9?Ba[u]:res[u]));}Z9<=m;i++){Job&d=Kf[i];d.pref={};d.V8={}Zq i<m)Ua=d.at;k<d.to;k++Hn=X3 Yz a:(T9?K6[v]:V0)Hr own[a]>=0&&own[a]!=i)d.V8.mark(own[a]);}Za Qn[K]Xa nn=0,ind[K]Xa k=i==m?0:Bd;Xh<=m;j++Qk Vk=arc(d.X0,Kf[j].Je)-Jc[j]+share[j?j-1:m]-share[i];Xo[Qa=Vk/Hi;if(Vl&&j!=m&&j!=i&&j!=k Qk ns=T9?Ke(Kf[j].Je,d.X0):Ke(d.X0,Kf[j].Je)Zq ns>0.01)Vk+=0.12*Hi*ns;Vc j==m||j==i||j==k Uj z=Vk-disp*Hi*(.014*abs(pi[k]-pi[j])+.2*Y0 4,Xj{0,Kf[j].early-pi[k],pi[k]-Kf[j].late}))H9 nn==degree&&Qn[nn-1]>=z Xu t=Y0 nn,degree-1);Y5 t&&Qn[Pq<z)Qn[t]=Qn[Pq,ind[t]=ind[Pq,--t;Qn[t]=z;ind[t]=j;nn=Y0 nn+1,degree);}Xh<nn;j++)d.pref.mark(ind[j]);}}Yp scan
(Zk,X8,Zc l,Zc r,Yt T9,Za Tn){prepare(s,Vb,l,r,T9)Xa m=Us;Line*x=Xz,*y=after;x[0]={Y8(m),Y8(m),0,m,0,0}Xa n=1,Z1=-1,ix=Tv Hg=1.e-12,low=-1.;Zc owner=0,id0=Cg ev=fee*Hi*(.4+1.2*Ql),eta=noise*Hi*1.7*Ql Vi inv=Qf*Xk/Hi;ev/=Hi;eta/=Hi;Z9<4096;i++)noise0[i]=eta*By[Va Vo];Yj<m&&n;k++Px Zc num=0;Hj++Xa Pe[256]={}Vi floor=low-margin;Kq suffix={~Y8(k+1).a&Y8(m).a,~Y8(k+1).b&Y8(m).b}Yz j=0;j<n;j++Lh&t=x[j];Kq a=t.rem;Zc w=Jg[t.due.W3()],expires=Kf[w].late,at=t.tm;if(expires<at Xu v=t.X0;Kq heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Xa gaps=heads.Yu();Kq K0=(heads|Kf[v].pref)&a;Zc Bu=heads.W3(H9 Bu+1<m&&a.has(Bu+1))K0.mark(Bu+1)Zq expires==at)K0={},K0.mark(w);Y5 K0 Ya i=K0.pop();Z4&z=Kf[i]Zq z.early>at||z.late<at||(i!=w&&expires<at+z.Wy)||(z.V8&a)Xu g=gaps+Zc(i&&a.has(i-1))+Zc(a.has(Bd))-Pl(g>cap)Zf ll C=Pj(i!=Bu){Kq b=a&Y8(i);Y5 b Q2=b.W3()Xa e;if(u<64){U64 U8=(~b.a)&(Hq<<u)Zq U8){e=Xn(U8);b.a&=(Hq<<e)Lz{e=64;b.a=0;}}Y1{U64 U8=(~b.b)&(Hq<<(u-64));e=64+Xn(U8);b.b&=(Hq<<(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Za d=t.Xo+Xo[v][i]-C*inv;Kq tail=a;tail.del(i)Zq tail.a==suffix.a&&tail.b==suffix.b Qk Y6=d+Xo[i][W7 Zq Y6>Hg)Hg=Y6,Z1=k,owner=j,id0=i;}Z0 h=t.hash^Wm[i]Xa b=(h+Wm[i]*13585u)La;Za fit=d-ev*g+noise0[Va&4095]Zq fit<floor&&n>Yy/2&&h!=0 Xu e;if(tab[b]==Hj&&C7[loc[b]].code==h&&C7[loc[b]].Kf==i){e=loc[b]Zq d<=C7[e].raw)Zf Pe[cutbin[e]]--Lz tab[b]=Hj,loc[b]=e=num++Xa bin=84+Zc(Un(fit-low)*bins,-84.,171.));Pe[bin]++;cutbin[e]=bin;C7[e]={d,fit,h,j,(Kc)i};}}Zc cap=Yy,Hk=255;Y5 Hk>0&&cap>Pe[Hk])cap-=Pe[Hk--]Zq num>=Yy)low+=(Hk-84)/bins;Y1 low=Xj-2.5,low-.2);n Q6 Uk<num&&n<Yy;a Bb b=cutbin[a]Zq b<Hk||(b==Hk&&--cap<0)Xu j=n++;Z4&c=C7[a]Xa i=c.Kf;Z4&z=Kf[i];Z4&t=y[j];t=x[c.src];route[k][j]={(Kc)c.src,(Kc)i};t.Xo=c.raw;t.rem.del(i);t.due.del(z.Zy);t.tm+=z.Wy;t.X0=i;t.hash=c.code;}Qp(x,y);Vc Z1>=0 Ya ids[M];ids[Z1]=id0;ix=owner;Ua=Z1-1;k>=0;k--Lh z=route[k][ix];ids[k]=z.Kf;ix=z.father;}Z4 p=Z3;Zc a=T9?r-pi[Z1+1]:l;Yj<=Z1;k++Lh&z=Kf[ids[T9?Z1-k:k]]Yz j=z.at;j<z.to;j++)p[a++]=Z3[j];Vc!X4(p))Zd;if(V2>B)Qf=Y0 32.,Qf*1.35);Y1{Qf=Xj 1.,Qf*.91)Zq scoreF(p)>s.F()+1.e-12)s.Wu p),Ym}}}Yp apply(Zk,X8,Za Tn){Y5 Zp<Tn Lh[l,r]=select(s,Vb)Xa a=r-l;scan(s,Vb,l,l+a,Zu(2),Tn);}}};Yc polish(Zk,Hp){Z7>firstSucc(N),lastPred(N);Yt Hl=Ho Y5 Hl Be){Hl=Zs Zb Uk<N Be;a++)Zb Wy=1;Wy<=4;Wy++)Zb dir=0;dir<2;dir++)Zb d=1;d<N;d++){Uh m;Xx=Pj(dir==0){T4=a+Wy;Uc=Jm+d-1 Lz{Jm=a;Uc=a+Wy-1;Ue=a-d;Vc Ue<0||Uc>=N||Jm>Uc)Xg Ww Zq Ul,1)>Wk&&Jd(W8){Vp;Hl=Ho}Vc Zp>=Zy)Xg U5 Ya fs=N,lp=-1;Ca:K6[Ux]])fs=Y0 fs,Vz)Yz u:V8[Ux]])lp=Xj lp,Ku);firstSucc[i]=fs;lastPred[i]=lp;}Zb Uk+2<N Be;++a Ya x=Z3[a],cMax=Y0{Ht,hi[x],firstSucc[a]-1})Yz c=a+2;c<=cMax;++c Ya y=Z3[c]Zq lo[y]>a||lastPred[c]>=a)Zf Uh m{};Xx=1;T4=-1;Uc=c;deltaSwap(W8 Zq Ul,1)>Wk&&Tg(W8){Vp;Hl=Ho Xg}}}}Ym}Yc considerRoute(Zn&Qg,Q3&Wl){Zn Qh;Qh.Wu Wl);Yt improves=Qg.Y6>B?Qh.Y6<Qg.Y6:Qh.Y6<=B&&Qh.F()>Qg.F()+Wk;if(improves&&X4(Wl)){Qg=Ly(Qh);Yx(Qg);}B9 mergeChains(Zk,X8,Zc X1,Zc Xf,Za Hm){Yr Chain{Z7>jobs,required;Zg<ll>Wf{0};}Ut[2];Z7>color(N,-1),Qn(N,0)Xa X2=0;V5 run=1+Zu(6)Yz k=X1;k<Xf;Ya Tn=Y0 Xf,k+1+Zu(run))Zi;k<Tn;++k Hn=X3;Chain&c=Ut[X2];color[v]=X2;c Qj.K3;Qn[v]=Zc(c Qj Yk);c.Wf.Zm c.Wf.Hs+Kt);}X2^=1;Vc T5.Xe)Zd;Zb d=0;d<2;++d)Ca:Ut[d]Qj Ya need Q6 u:V0)if(color[u]==1-d)need=Xj need,Qn[u]);Ut[d].required.Zm need);}V5 n0=Ut[0]Qj Yk,n1=T5 Yk,Tq=2*(n1+1);X9 Xl=-1e100;Lx>dp((n0+1)*Tq,Xl);Zg<Z0 char>Q0(dp Yk,0);V5 Vt=Uo(X1-1),after=Uo
(Xf);X9 gainWeight=V1 s.G);Z4 arc=Vn u,W9 gainWeight*sv(Jo V7(Jo;};dp[0]=dp[1]=0;Z9<=n0;++i)Xh<=n1;++j Ya Wg=i*Tq+2*j,k=X1+i+j;if(dp[Wg]==Xl&&dp[Wg+1]==Xl Xu prev0=i?Ut[0]Qj[i-1]:Vt,prev1=j?T5[j-1]:Vt;ll Lm=L0+Yn[X1]+Ut[0].Wf[i]+Ut[1].Wf[j]Yz d=0;d<2;++d Ya h=d?j:i,other=d?i:j;Zh Chain&c=Ut[d]Zq h==Zc(c Qj Yk)||c.required[h]>other Xu v=c Qj[h]Zq k<Vu||k>Vm Uj f0=dp[Wg]+arc(prev0,v),f1=dp[Wg+1]+arc(prev1,v)Xa dest=d?Wg+3:Wg+Tq;dp[Lw=Xj f0,f1)-Hm*Za(Lm*Vv)/B;Q0[Lw=f1>f0;}}Zc i=n0,j=n1,off=i*Tq+2*j;Zc d=dp[off+1]+arc(T5.Hs,after)>dp[off]+arc(Ut[0]Qj.Hs,after);Z7>p=Z3;Ua=Xf-1;k>=X1;--k Ya Qq=Q0[i*Tq+2*j+d];Ks=d?T5[--j]:Ut[0]Qj[--i];d=Qq;}Up;B9 Ui(Zk,X8,Zc Yy,Zc maxRun,Za Hm,Hp){Yr Unit{Zc B5,end,B6,latest;ll Wf,Zz;};Zg<Unit>Us;Z7>owner(N)Ug Ya b=Y0 N,a+1+Zu(maxRun));Unit u{a,b,0,N,Uv,Uz}Yz h=a;h<b;++h Hn=Z3[h];owner[v]=Us Yk;u.B6=Xj u.B6,Vu-(h-a));u.latest=Y0 u.latest,Vm-(h-a));}Us.Zm u);a=b;}V5 n=Us Yk;Yy=Y0 Yy,n);V5 masks=1<<(Yy-1),Jy=2*Yy,W2=masks*Jy;X9 Xl=-1e100;Z7>needed(n*Yy,0)Yz Xz=0;Xz<n;++Xz)Zb t=0;t<Yy&&Xz+t<n;++t){Zh Unit&u=Us[Xz+t]Yz h=u.B5;h<u.end;++h)Zb p:V8[Z3[h]]Ya idx=owner[p]Zq idx>=Xz&&idx!=Xz+t)needed[Xz*Yy+t]|=1<<(idx-Xz);}}X9 V4=V1 s.G);Lx>link(n*(4*Yy+1))Yz Uk<n;++a)Zb b=Tt,a-2*Yy);b<Y0 n,a+2*Yy+1);++b Ya x=Z3[Us[a].end-1],y=Z3[Us[b].B5];link[a*(4*Yy+1)+2*Yy+b-a]=V4*sv(x,y)V7(x,y);}Lx>dp(W2,Xl),Ys(W2);Zg<Z0 Kc>back((n+1)*W2);Z7>Yu(masks),advance(1<<Yy)Ci<masks;++m)Yu[m]=Yu[m>>1]+(m&1)Ci<(1<<Yy);++m)advance[m]=(m&1)?1+advance[m>>1]:0;dp[Yy-1]Q6 Jh=0;Jh<n;++Jh Y7(Jh&7)Lf&&J4;fill(Ys.Yl,Ys.Qs,Xl)Yz m=0;m<masks;++m Ya Xz=Jh-Yu[m]Zq Xz<0||Xz>=n Xu Ji=m<<Pl(n-Xz<Yy&&(Ji>>(n-Xz))Xu Wz=Us[Xz].B5;ll Lm=L0+Yn[Wz]Yz U8=Ji;U8;U8&=U8-1){Zh Z4&u=Us[Xz+Xs(U8)];Wz+=u.end-u.B5;Lm+=u.Wf Wv Jz=((1<<Y0 Yy,n-Xz))-1)&~Ji Zi;Jz;Jz&=Jz-1 Ya t=Xs(Jz),b=Xz+t Zq(needed[Xz*Yy+t]&~Ji)||Wz<Us[b].B6||Wz>Us[b].latest Xu combined=Ji|(1<<t),Jf=advance[combined],dest=(combined>>(Jf+1))*Jy+Yy+t-Jf;Za Z1=Xl;Zc Jc Q6 z=0;z<Jy;++z Qk Qz=dp[m*Jy+z]Zq Qz==Xl Xu a=Xz+z-Yy;if(a>=0)Qz+=link[a*(4*Yy+1)+2*Yy+b-a]Zq Qz>Z1){Z1=Qz;Jc=m*Jy+z;}Vc Z1==Xl)Zf Z1-=Hm*Za(Lm*Us[b].Zz)/B;if(Z1>Ys[Lw){Ys[Lw=Z1;back[(Jh+1)*W2+Lw=Jc;}}}dp.Qp(Ys)Wv z=max_element(dp.Yl,dp.Yl+Jy)-dp.Yl Zq dp[z]==Xl)Zd;Z7>p(N)Xa end=N;Zb Jh=n;Jh>0;--Jh Ya Xz=Jh-Yu[z/Jy],idx=Xz+z%Jy-Yy;Zh Z4&u=Us[idx];end-=u.end-u.B5;Bv(L2+u.B5,L2+u.end,p.Yl+end);z=back[Jh*W2+z];}Up;B9 exactBudget(Zk Y7 N>18||Hv<=B)Zd;T8,L0),Z1(Wt,B+1);Zg<Z0 char>Q0(Wt);Z7>need(N,0)Jn)Zb p:V0)Jp|=1<<p;Z1[0]Q6 Vq=0;Vq<Wt;++Vq Y7 Vq)Lm[Vq]=Lm[Vq&(Vq-1)]+O[Xs(Vq)]Zq Z1[Vq]>B Xu Wz=Q1(Vq)Yz X1=(Wt-1)^Vq;X1;X1&=X1-1 Hn=Xs(X1)Zq(Jp&~Vq)||Wz<Vu||Wz>Vm)Zf ll Y6=Z1[Vq]+Lm[Vq]*Wx Xa dest=Vq|Bf Zq Y6<Z1[Lw){Z1[Lw=Y6;Q0[Lw=v;}}Vc Z1.Hs<=B){Z7>p(N)Xa Vq=Wt-1;Py=Q0[Vq];Vq^=1<<Ks;}s.Wu p);Ym}B9 exactBitmaskDP(Zk,Hp Y7 N<2||N>15||J4;T8,L0)Ci<Wt;++m)Lm[m]=Lm[m&(m-1)]+O[Xs(m)];Z7>need(N,0)Cz;Z4 Jq>{X9 NEG=-1e100;Lx>dp(Zr)Wt*N,NEG);Zg<uint8_t>par(Zr)Wt*N,255)Vi cw=Zz*Xk;Ki Hr!Jp&&Vu==0)dp[Zr)Bf*N+v]=-cw*Lg)(L0*Wx)Ci<Wt;++m Y7(m&1023)Lf&&J4{}Xa Wz=Q1(m)Zq Wz>=N)Zf ll c=Lm[m];X9*Qo=&dp[Zr)m*N]Yz U8=((Wt-1)^m);U8;U8&=U8-1 Hn=Xs(U8)Zq(Jp&~m)||Wz<Vu||Wz>Vm Uj costTerm=cw*Lg)(c*Wx),J9=NEG;Zc bestU=-1;Zb ub=m;ub;ub&=ub-1 Q2=Xs(ub)Vi Qz=Qo[u]Zq Qz<=-1e90 Uj nv=Qz+V4*sv(Jo V7(Jo-costTerm;if(nv>J9){J9=nv;bestU=u;}Vc bestU>=0){Zw idx=Zr)(m|Bf)*N+v;if(J9>dp[idx]){dp[idx]=J9;par[idx]=(uint8_t)bestU;}}}}Zc B7=Cg bestVal=NEG;Ki Qk Qz=dp[Zr)(Wt-1)*N+v]Zq Qz>bestVal){bestVal
=Qz;B7=v;}Vc B7<0)Zd{};Z7>p(N)Xa m=Wt-1,Qc=B7;Py=Qc;Zc Qq=par[Zr)m*N+Qc];m^=(1<<Qc);Qc=Qq;Pf p;}Vi Zz=V3;Zb iter=0;iter<5 Be;++iter Cq));Z4 p=Q8=V2;Ll,0.5*(V3+Zz));}}Kh smallSearch(Zk,Hp){Z7>Wl(N),need(N)Cz;Z0 visits=0;Yt stopped=Zs Z4 dfs=[&](Z4&&self,Pg,Zc Vq,ll Lm,ll Y6,Za g,Za e)->Yp{if((++visits&4095)Lf&&Zp>=Zy)stopped=Ho if(stopped||Y6>B)Zd;if(k==N Qk f=logq(g)-Za(Y6)/B-0.002*e;if(f>U9){s.Wu Wl);Ym}Zd;}Ki Hr!(Vq&Bf)&&Vm<k)Zd;Ki Y7(Vq&Bf)||(Jp&~Vq)||Vu>k Xu X0=k?Wl[k-1]:-1;Wl[k]=v;self(self,k+1,Vq|Bf,Lm+Kt,Y6+Vv*Lm+POUT[v]*Kt,g+sv(Po,e+rv(Po);}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;B9 exactWindowDP(Zk,Hp Y7 N<=15||J4;Zg<Z7>>C(N+1);Zg<ll>forcedO(N+1,L0)Xa maxC=0;Yj<=Hx){Ki Y7 Vm<k)forcedO[k]+=Kt;Ve Vu<k&&Vm>=k)C[k].K3;}maxC=Xj maxC,Wr C[k]Yk)Zq maxC>20)Zd;}Zg<Z7>>bitOf(N+1,Z7>(N,-1));Yj<=Hx)Zb H1<Wr C[k]Yk;++b)Hz[C[k][b]]=b;Z4 Jq>{Yr St{Zj Vq;X5 X0;Za Qz;Zc Q0;};Zg<Zg<pair<X5,X5>>>Hf(N+1);Zg<Zg<St>>lay(2);lay[0].Zm{0u,-1,Bn,-1});Ub HSIZE=1<<20,MAX_ST=24000;Zg<Zv>hkey(HSIZE,Hq);Z7>hval(HSIZE,-1),Tr;Tr.reserve(16384);Yj<Hx Y7(k&7)Lf&&J4{}Xa B8=0,J0=-1;Z7>elig;Ki)if(Vu<=k&&Vm>=k){elig.K3 Zq Vm==k Y7 Hz[v]>=0)B8|=1<<Hz[v];Y1 J0=v;}}Zc szK=Wr C[k]Yk,nextBit[22]Yz H1<szK;++b)nextBit[b]=bitOf[W7[C[k][b]];Yr EI{Zc v,ob,nb;Zj preq;};Zg<EI>einf;Ca:elig){Yt blk=Zs Zj preq Q6 u:V0 Y7 Qr<k Xu bu=Hz[u]Zq bu>=0)preq|=1u<<bu;Y1{blk=Ho Xg}Vc!blk)einf.Zm{v,Hz[v],bitOf[W7[v],preq});}Z4&curL=lay[k&1];Z4&J1=lay[!(k&1)];J1.clear()Yz Wz:Tr){hkey[Wz]=Hq;hval[Wz]=-1;}Tr.clear()Yz si=0;si<Wr curL Yk;++si){Zh St&st=curL[si];Zj missM=K2 B8&~st.Vq;Zc nMiss=Q1(missM)+(J0>=0?1:0)Zq nMiss>1)Zf ll Lm=forcedO[k];Zj mm=st.Vq,proj=0;Y5 mm Ya b=Xs(mm);mm&=mm-1;Lm+=O[C[k][b]]Xa nb=nextBit[b]Zq nb>=0)proj|=1u<<nb;}for(Zh Z4&ei:einf Hn=ei.v;if(ei.ob>=0&&((st.Vq>>ei.ob)&1u)T2 nMiss==1 Y7 J0>=0 Y7 v!=J0)Zf}Ve ei.ob<0||!((missM>>ei.ob)&1u))Zf Vc(ei.preq&~st.Vq)!=0)Zf Zj nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Vi lk=st.X0>=0?(V4*sv(st.Po V7(st.Po):Bn;Za nv=st.Qz+lk-Zz*Za(Lm*Wx)*Xk;Zv Wm=((Zv)nm<<10)|(Zv)(v+1)Xa h=Jk Wm*0x9e3779b97f4a7c15ULL)>>(64-20));Y5 hkey[h]!=Hq&&hkey[h]!=Wm)h=(h+1)&(HSIZE-1)Zq hkey[h]==Hq){hkey[h]=Wm;hval[h]=Wr J1 Yk;Tr.Zm h);J1.Zm{nm,(X5)v,nv,si})Lz{Zc ix=hval[h]Zq nv>J1[ix].Qz){J1[ix].Qz=nv;J1[ix].Q0=si;}}}Vc J1.Xe)Zd{}Zq J1 Yk>MAX_ST){Kb(J1.Yl,J1.Yl+MAX_ST,J1.Qs,[](Zh St&a,Zh St&b){Zd a.Qz>b.Qz;});J1.U7(MAX_ST);}Hf[W7.reserve(J1 Yk)Zi Z4&v:J1)Hf[W7.emplace_back(v.X0,v.Q0);}Z4&fin=lay[N&1]Zq fin.Xe)Zd{}Xa bi Q6 i=1;i<Wr fin Yk;++i)if(fin[i].Qz>fin[bi].Qz)bi=i;Z7>ord(N)Xa ci=bi;Ua=N;k>=1;--k){ord[k-1]=Hf[k][ci].W3;ci=Hf[k][ci].Xw;Pf ord;}Vi Zz=V3;Zb it=0;it<5 Be;++it Cq));Z4 p=Q8=V2 Vi prevBest=U9;Ll,0.5*(V3+Zz));Ve it>=1&&fabs(U9-prevBest)<Wk)Xg}}Zc main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;X9 TL=atof(envs("ROUTE_TL","4.75"));RNG Vb(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);readAll();N Pn;L0=Xt;B=Xt;Qv.U7(N);O.U7(N);Ta.U7(N);POUT.U7(N);Bm=0;Vw){Qv[i]=readReal();O[i]=Xt;Ta[i]=Xt;POUT[i]=Xt;Bm+=Qv[i];C5+=Ta[i]*L0+O[i]*POUT[i];}SR.assign(Zr)N*N,0)P3]=Y0 Cd,100000u)P3]|=Y0 Cd,1000u)<<17;Zc M Pn;K6.W5,{});V8.W5,{})Yz e=0;e<M;e++Q2 Pn-1,v Pn-1;K6[u].K3;V0.Zm u);}lo.U7(N);hi.U7(N);Vw){lo[i]Pn-1;hi[i]Pn-1;}U=Bm+100.0*(Ht);Xk=V3/Lg)B;Ph;Vw)Cl}Vi maxRowS Q6 Uk<N;a++Qk m Q6 H1<N;b++)m=Xj m,sv(Qw);maxRowS+=m;}Tf=Xj V3,Bm+0.7*maxRowS);toll=.15;slotPrices();Hb(V3/Tf);U1;Cw>Ja;Z7>edf=K1[](Zc,W9 Vs(v);}
H9 edf.Xe||!X4(edf)){V6 none(N,0);edf.clear();edfFrom(none,0,&edf);}Pp"edf",edf}H9 N>1)Pp"sidney",Q9(sidneyOrder(Y0 TL*0.14,Zp+0.55)))}H9 N>1)Pp"nn",K1[](Zc X0,W9 X0<0?1e-9*Vs(v):wEdge(Po;})})Vi Qy=Pj(N>1&&N<=600)Pp"cc",Q9(cycleCoverPath(Qy))}H9 N>10)jointSeeds(Ja,Vb,TL*0.13);Zn Qc;Yt have=Zs Za bestSeedF=-Z8;ll Wi=numeric_limits<ll>::Xj)Zi Z4&[name,p]:Ja Y7!X4(p))Zf ll c=V2 Vi f=scoreF(p);Yt better=!have||(c<=B&&(Wi>B||f>bestSeedF))||(c>B&&Wi>B&&c<Wi)Zq better){Qc.Wu p);have=Ho bestSeedF=f;Wi=c;}Vc!have Y7!X4(edf))Zd 1;Qc.Wu edf);}Yx(Qc);Yt exact=N<=10&&smallSearch(Qc,TL*0.8)Zq N>=2&&!exact){exactBudget(Qc)Zq N<=15)exactBitmaskDP(Bg 0.30,Zp+0.6));Y1 exactWindowDP(Bg 0.25,Zp+0.45)H9 Qc.Y6>B){Ui(Qc,Vb,7,1,1e10,TL*0.2)Yz Jt=0;Jt<8&&Qc.Y6>B&&Zp<TL*0.18;++Jt)mergeChains(Qc,Vb,0,N,1e6)Yz restart=0;Qc.Y6>B&&Zp<TL*0.96;++restart){Zn Ts=Qc;if(restart%3==1){Zh Z4&p=Ja[Zu(Ja Yk)].Xw;if(X4(p))Ts.Wu p);}budgetPhase(Ts,Vb,Y0 TL*0.96,Zp+TL*0.065)H9 Ts.Y6<Qc.Y6)Qc=Ly(Ts)Zq Qc.Y6>B)Ui(Qc,Vb,7,1+Zu(5),1e10,TL*0.96);}}Yx(Qc);{Zc mobility=0;U5)mobility+=hi[i]-lo[i]Vi cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;anneal(Qc,Vb,TL*(N<50?.962:cutoff),.7);Qc=Uf?Qc:Jv;if(N>=50&&!Uf Qk tm=Zp Zq Qu)net.solve(Bg.945,tm+TL*0.05));buildNetEdges()Vi preBF=U9;Ze Band w;w.apply(Qc,Vb,TL*.98)Zq Qu&&U9>preBF+Wk&&Zp<TL*.990){Qc=Jv;net.solve(Bg.992,Zp+TL*0.015),Tt,Qu-960));}}}Zn s=Uf?Qc:Jv;polish(s,TL*0.994)Zq!Uf&&Zp<TL){s=Jv;polish(s,TL);}}Q3&out=Uf?Qc.p:Jv.p;string buf Qm){buf+=to_string(out[Bo?Ht-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;}
