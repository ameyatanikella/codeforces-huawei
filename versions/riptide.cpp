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
#define Zs shortlist
#define Zt false;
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
#define Yb Zd Zt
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
#define X9 total
#define Va iters
#define Vb Zh Za
#define Vc rng.Ys()
#define Vd rng
#define Ve }if(
#define Vf Y1 if(
#define Vg ;Za
#define Vh 131071)
#define Vi scale
#define Vj Ze Za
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
#define Vu clamp(
#define Vv lo[v]
#define Vw PIN[v]
#define Vx Z9<N;i++
#define Vy elapsedFrac
#define Vz Zb Z5
#define V0 Yg[v]
#define V1 pred[v]
#define V2 1.0/Xj 1.0,Qsum+
#define V3 fullCost(p)
#define V4 1.0
#define V5 slope
#define V6 Zh Zc
#define V7 Zg<char>
#define V8 -0.002*rv
#define V9 pred
#define Ua coalFwd
#define Ub Zb k
#define Uc constexpr Zc
#define Ud m.c
#define Ue x=Z3[a],y=Z3
#define Uf m.a
#define Ug BEST.p.Xe
#define Uh Yz a=0;a<N;
#define Ui Move
#define Uj frac
#define Uk )Zf Za
#define Ul a=0;a
#define Um deltaF(s,m
#define Un (IN[IP++]-'0')
#define Uo s.at
#define Up considerRoute(s,p)
#define Uq dGi;s.Ei+=m.dEi;s.syncGE(
#define Ur coalBwd
#define Us units
#define Ut chain
#define Uu Za Zz,Za Zy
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
#define U6 Vz v++)if(rem[v]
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
#define Wn carry
#define Wo feasibleSamples
#define Wp Z6 Yt
#define Wq (Zc)
#define Wr Ub=a;k<b;k++
#define Ws ;}Zc
#define Wt deltaBlock(s,m)
#define Wu Vw+O[v]*POUT[v]
#define Wv len
#define Ww pos
#define Wx depth
#define Wy BADN
#define Wz cells
#define W0 first
#define W1 size
#define W2 init(
#define W3 >>32)
#define W4 ){Za
#define W5 assign(N
#define W6 Zn::Xc
#define W7 win.X9
#define W8 k+1]
#define W9 s,m)
#define Qa Zc v){Zd
#define Qb i][j]
#define Qc Xa+=m.dC;s.Gi+=m.Uq)
#define Qd cur
#define Qe rebuild
#define Qf prevDepth
#define Qg costPrice
#define Qh incumbent
#define Qi candidate
#define Qj 1ULL<<
#define Qk .jobs
#define Ql Vd.uni()
#define Qm ;Yj<N;k++
#define Qn rank
#define Qo row
#define Qp swap
#define Qq prev
#define Qr hi[u]
#define Qs end()
#define Qt Y4.Yu
#define Qu a,b)
#define Qw memcpy
#define Qx coverBound
#define Qy val
#define Qz parent
#define Q0 __builtin_popcount
#define Q1 Ya u
#define Q2 Zh Z7>
#define Q3 ;memmove(p
#define Q4 v=Y4.Ys[u]
#define Q5 =0;Zb
#define Q6 cutoff=Xj 0.,ans.Wm-noise)-center
#define Q7 solveLinear(V5,Zz)Zr p.Xe)Xg ll c
#define Q8 repairToward
#define Q9 seeds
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
#define Jn u,v)
#define Jo need[v]
#define Jp solveLinear=[&](Za V5,Za Zz)->Z7
#define Jq >>19)
#define Jr alternatives(s);U1;initQ(Zs);Uy
#define Js pass
#define Jt gap
#define Ju edgeScale
#define Jv coin
#define Jw span
#define Jx available
#define Jy mustFresh
#define Jz nxtL
#define J0 Z3.data()
#define J1 s,Vd,m
#define J2 Zo>=Z0)Zd
#define J3 refreshValues(s);refreshBad(s)
#define J4 v=0;Y5 Xd v=v*10
#define J5 x=Z3[p1],y=Z3[p2
#define J6 Yf Xi=m.j,d=Ud+1
#define J7 bestV
#define J8 PREFN
#define J9 nth_element
#define Ka short
#define Kb netEdgeFreq
#define Kc netStrength
#define Kd job
#define Ke Ze Z7
#define Kf Ze Yt
#define Kg Vz++v
#define Kh Zh{Zd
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
#define Kt Yg[u]
#define Ku y==x||y==x+1)Yb
#define Kv Y3{Zd(a<0||b<0)
#define Kw changed
#define Kx .000002
#define Ky ranking
#define Kz choices
#define K0 scheduleBy(
#define K1 (Zj)
#define K2 Zm v)
#define K3 Zk,Zn&w
#define K4 Zz=Y0 1e6,Zz*2.5+0.5);Vf Zz
#define K5 succ
#define K6 flow
#define K7 remCount
#define K8 lambda
#define K9 precedenceSwap
#define Ha edgePrices
#define Hb phase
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
#define Hm Ya v
#define Hn true;
#define Ho Za Z0
#define Hp ~0ULL
#define Hq )if(
#define Hr back()
#define Hs N-1
#define Ht template<class
#define Hu net.n
#define Hv Xr&&Zs
#define Hw N;++k
#define Hx crossed[u]
#define Hy bitOf[k]
#define Hz pair<Zc,Zc
#define H0 b=0;b
#define H1 temp+(b-a)
#define H2 Ya p1=Uf,p2=Ud
#define H3 Ui m Zr!propose(J1)Uk d=Um
#define H4 Za)Gi*0.001;E=(Za)Ei*0.001
#define H5 ;Jk=Jj n1 Vr+(n2 Vr+(n3 Vr
#define H6 Jk+=Jj t Vr+(z Vr)-Jj l Vr
#define H7 Wn>=0?Wn:coins[Vc&4095]/Wa
#define H8 win
#define H9 >>16
#define La (branch?Xv:Z1)
#define Lb Zh Yf Xi=Ud,lenA=b-a,lenB
#define Lc seen
#define Ld soft
#define Le ==0
#define Lf (Za
#define Lg ){Z4
#define Lh s.Xa
#define Li ]Zr v<0)Yb
#define Lj Yv,RNG&r,Ui&m
#define Lk ;Zj e=Zl[x][y]
#define Ll Up Zr c>B)K4>V4)Zz=Xj V4
#define Lm ctx
#define Ln ANC_W
#define Lo indeg
#define Lp place
#define Lq fresh
#define Lr merit
#define Ls extension
#define Lt chainStep
#define Lu )Zr
#define Lv Z6 Za
#define Lw Yb Zc
#define Lx dest]
#define Ly Zg<Za
#define Lz std::move
#define L1 ;}Y1
#define L2 refresh(s
#define L3 Z3.Yl
#define L4 Zz,Zy
#define L5 tableQ[u]
#define L6 [i])
#define L7 Xx i,Zc j
#define L8 -Jj o1 Vr+(o2 Vr+(o3 Vr
#define L9 w=Xj 0,Xj LOK[j]-sh,HIK
#define Ta PIN
#define Tb ANC_BS
#define Tc DESC_BS
#define Td placed
#define Te listSchedule
#define Tf desired
#define Tg QG_EST
#define Th feasibleSwap
#define Ti gammaX
#define Tj old
#define Tk update
#define Tl reverse
#define Tm origin
#define Tn retried
#define To stop
#define Tp target
#define Tq closeWindows
#define Tr stride
#define Ts touched
#define Tt attempt
#define Tu Xj 0
#define Tv logq(G
#define Tw Zc(Ta L6,X5(lo L6,X5(hi L6
#define Tx 0;Za
#define Ty Ud+1
#define Tz tax[Wj
#define T1 .002*rv
#define T2 minv[j]
#define T3 )Zf if(
#define T4 invQ[v]
#define T5 Uf=a;Jl
#define T6 Ut[1]Qk
#define T7 w[Zq)a*n+nxt
#define T8 Ya L9[j]+sh));mx=Xj mx
#define T9 V6 W1=1<<N;Zg<ll>Lm(W1
#define Ba rev
#define Bb bid
#define Bc ++Ya
#define Bd -Yn
#define Be i+1
#define Bf &&Zo<Z0
#define Bg (1<<v)
#define Bh Qd,Y0 TL*
#define Bi BADA[U2(Wy)]
#define Bj p+x,Y8*y)
#define Bk s.Qe(Uf,Ud);
#define Bl SR[Zq)a*N+b]
#define Bm Ji+=Jj t&Vh+(z&Vh)-Jj
#define Bn Qsum
#define Bo 0.0
#define Bp mirrored
#define Bq canBeAdj
#define Br priority
#define Bs incoming
#define Bt Jl-Uf,y=Ty-Jl,t Yi Zr x
#define Bu smithWithin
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
#define Cg Yv,X8
#define Ch Y0 1.,
#define Ci -1;Za
#define Cj BESTV[a]
#define Ck Yz m=1;m
#define Cl (e&Xl*Kn*Yh
#define Cm w=0;w<W;w++
#define Cn data0[i]={Zc(O L6,Tw
#define Co i=Hs;i>=0;i--Q1=topo
#define Cp Kk<q Yk;i++)for(Z4&e
#define Cq t,Y8*x)L1{Qw(t,Bj Q3
#define Cr j++T8,w);sum+=w*Xb[j
#define Cs W4 V5=V2(Ug?s.G:Ko.G
#define Ct add
#define Cu ans
#define Cv skipWs()
#define Cw &&Qt>=4
#define Cx (Va&8191
#define Cy Zg<pair<string,Z7>>
#define Cz ++Js){U5 W4 Z1=-1e6
#define C0 e.cap>Wk&&lvl[e.to]
#define C1 Jm)Zb u:V1)Jo|=1<<u
#define C2 Jj o1&M)+(o2&M)+(o3
#define C3 [i]-res[j]:Xb[Qb-Bb
#define C4 Yb Xw=2;T5=b;Ud=d-1
#define C5 ;Bm l&Vh+(h&Vh);H6+
#define C6 anchorCost
#define C7 PREF
#define C8 pool
#define C9 seed
#define Pa bias
#define Pb estimateT0
#define Pc backup
#define Pd center
#define Pe counts
#define Pf }Zd
#define Pg Zc k
#define Ph propagateWindows()
#define Pi 0;Zc
#define Pj 0;if
#define Pk };Yr
#define Pl 1;if
#define Pm w.Y7
#define Pn =Wq Xt
#define Po X0,v)
#define Pp Q9.Zm{
#define Pq t-1]
#define Pr Ux-1]
#define Ps w.Vl(s
#define Pt (k<64?a:b)
#define Pu ready.push({Vn,v})
#define Pv *Xm,-0.5*Vi,2.0*Vi
#define Pw Yz X2=0;X2<2;X2 Bc
#define Px Y6!(k&3)&&Zo>To)Xg
#define Py Ub=Hs;k>=0;--k){Kr
#define Pz p=J0+Uf,x=Bt<y){Qw
#define P0 x=Js%2?Bb[i]:res[i
#define P1 ;Zj l=sr(x,v),h=sr
#define P3 ,z=sr(y,v)C5(h Vr)
#define P4 Kk<Zq)N*N;i++)SR[i
Yr RNG{Zv s;explicit RNG(Zv x):s(x?x:88172645463325252ULL){}Zv Ys(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Za uni(){Zd(Ys()>>11)*(V4/9007199254740992.0)Ws Z2(Zc n){Zd Wq(((Ys()W3*(Zv)K1 n)W3;}};Ze Zh char*envs(Zh char*k,Zh char*d){Zh char*v=getenv(k);Zd v?v:d;}Ze V7 IN;Ze Zw IP=0;Yc readAll(){IN.U7(1<<22);Zw Wv=0 Zi;;Y6 Wv==IN Yk)IN.U7(IN Yk*2);Zw r=fread(IN.data()+Wv,1,IN Yk-Wv,stdin)Zr r==0)Xg Wv+=r;}IN.U7(Wv);IN.Zm 0);Ca Cv{Y5 IN[IP]&&(U3' '||U3'\n'||U3'\r'||U3'\t'||U3'\v'||U3'\f'))IP++;}Ze ll Xt{Cv;ll J4+Un;Zd v;}Ze Zj Ce{Cv;Zj J4+K1 Un;v*=1000;if(U3'.'){IP++;Zj Vi=100;Y5 Xd{v+=Vi*K1 Un;Vi/=10;}Pf v;}Vj readReal(){Cv Vg J4+Un Zr U3'.'){IP++Vg f=0.1;Y5 Xd{v+=Un*f;f*=0.1;}Pf v;}Vk N;Ze ll L0,B;Ze Ly>Qv;Ze Zg<ll>O,Ta,POUT;Ze Zg<Zj>SR;Ze Zg<Z7>>K5,V9;Ke>lo,hi;Vj Bn,U;Z6 Zj sr Kv?0u:Bl;}Lv sv Kv?Bo:Lf)(Bl&0x1FFFFu)*0.001;}Lv rv Kv?Bo:Lf)(Bl Vr*0.001;}Lv logq(Za G){Zd U==0?Bo:log(Xj Bn+G,Wk));}Vj Xm=V4;Lv dlogqFast(Za G,Za invQG,Za dG Y6 U==0)Zd Bo;if(invQG>V4||Bn+G+dG<V4)Zd Tv+dG)-Tv)Vg x=dG*invQG;if(x>=0.05||x<=-0.05)Zd Tv+dG)-Tv);Zd x*(V4-x*(0.5-x*(V4/3.0-x*0.25)));}Lv fastAccept(Za z W4 zc=z>-20.0?z:-20.0;zc=zc<Bo?zc:Bo;int32_t U8=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Qw(&r,&U8,sizeof r)Vg v=z>-20.0?Lf)r:Bo;Zd z>=Bo?V4:v;}Kf Bp;Ze ll C6;Ze ll fullCost(Q2&p){ll Lm=0,c=C6;Zb a:p){c+=Ta[a]*Lm;Lm+=O[a];Pf c;Ca fullGEi(Q2&p,ll&Gi,ll&Ei){Gi=Ei=0;Yj+1<N;k++){Zj v=SR[Zq)Kr*N+p[W8];Gi+=v&0x1FFFFu;Ei+=v>>17;}Ca fullGE(Q2&p,Za&G,Za&E){ll Gi,Ei;fullGEi(p,Gi,Ei);G=(H4;}Vj scoreF(Q2&p W4 G,E;fullGE(p,G,E);Zd Tv)-Lf)V3/Lf)B-0.002*E;}Kf X4(Q2&p Y6(Zc)p Yk!=N)Yb Z7>Ww(N,-1)Qm Y6 Kr<0||Kr>=N||Ww[Kr]!=-1)Yb Ww[Kr]=k;}Yd{if(Ww[u]<Ki||Ww[u]>Qr)Yb Zb U4)if(Ww[u]>=Ww[v])Yb}Yq}Yr Data{Zc o,p;X5 e,l;};Ze Data data0 Yi;Ke>topo;Vk Ln=0;Ze Zg<Zv>Tb,Tc;Wp isAnc Y3{Zd(Tb[Zq)a*Ln+(b>>6)]>>(b&63))&1ULL;}Wp hasInter Y3{Zh Zv*da=&Tc[Zq)a*Ln],*ab=&Tb[Zq)b*Ln]Yz w=0;w<Ln;++w)if(da[w]&ab[w])Yq Yb}Wp Bq Y3{Zd a!=b&&!isAnc(Qu&&Xj lo[a]+1,lo[b])<=Y0 hi[a]+1,hi[b])&&!hasInter(Qu;Ca Ph{Z7>Lo(N,0);Yd Zb U4)Lo[v]++;topo.clear();Z7>st;Yd if(!Lo[u])st.Zm u);Y5!st.Xe Q1=st.Hr;st.pop_back();topo.Zm u)Yz U4 Hq--Lo[v]Le)st.K2 Ws W=(N+63)/64;Ln=W;Zg<Zv>desc(Zq)N*W,0),anc(Zq)N*W,0)Yz Co[i]Yz U4){desc[Zq)u*W+v/64]|=Qj(v%64)Yz Cm)desc[Zq)u*W+w]|=desc[Zq)v*W+w];}}Vx Hm=topo[i]Yz u:V1){anc[Zq)v*W+u/64]|=Qj(u%64)Yz Cm)anc[Zq)v*W+w]|=anc[Zq)u*W+w];}}Tb=anc;Tc=desc;Z4 members=[&](Zh Zg<Zv>&bs,Zc u){Z7>out;Zb Cm){Zv x=bs[Zq)u*W+w];Y5 x Ya b=Xn(x);out.Zm w*64+b);x&=x-1;}Pf out;}Yz round=0;round<4;round++){Yt Kw=Zt Zb Co[i];Z7>d=members(desc,u)Zr d.Xe)Zf Z7>hs;Cb:d)hs.Zm Vn);sort(hs.Yl,hs.Qs)Y9 Z1=Qr Zi Zw k=0;k<hs Yk;k++)Z1=Y0 Z1,hs[k]-Wq(k+1)Lu Z1<Qr){Qr=Z1;Kw=Hn}}Vx Hm=topo[i];Z7>a=members(anc,v)Zr a.Xe)Zf Z7>ls;Zb u:a)ls.Zm Ki);sort(ls.rbegin(),ls.rend())Y9 Z1=Vv Zi Zw k=0;k<ls Yk;k++)Z1=Xj Z1,ls[k]+Wq(k+1)Lu Z1>Vv){Vv=Z1;Kw=Hn}Ve!Kw)Xg}}Kf edfFrom(Zh V7&Td,Zc Xy,Z7>*out=nullptr){Z7>Lo(N,0);Yd if(!Td[u])Zb U4)Lo[v]++;Zg<Z7>>bucket(N+1);priority_queue<Hz>,Zg<Hz>>,greater<Hz>>>ready;Z4 release=Xx v,Pg Y6 Vv<=k)Pu;Y1 bucket[Vv].K2;};Yd if(!Td[u]&&Lo[u]Le)release(u,Xy)Yz k=Xy;k<N;k++){Cb:bucket[k])Pu;bucket[k].clear(Lu ready.Xe)Yb Z4[h,v]=ready.top();ready.pop(Lu h<k)Yb if(out)out->K2 Yz w:K5[v]Hq--Lo[w]Le)release(w,k+1);}Yq}Ht Priority,class OnPick>Ke>Te(Priority Br,OnPick onPick){Z7>Bs(N),due(N),Wl;V7 Td(N)Jm){Bs[v]=V1 Yk;++due[Vn];}Yj<Hw Ya Yu=0,cut=k Zi;cut<N;++cut){Yu+=due[cut]Zr Yu>=
cut-k+1)Xg}Zc Z1=-1,X0=k?Wl.Hr:Ci Xo=-Z8 Jm Y6 Td[v]||Bs[v]||Vv>k||Vn>cut||Vn<k Uk x=Br(Po Zr x>Xo){Z1=v;Xo=x;}Ve Z1<0)Zd{};Wl.Zm Z1);Td[Z1]=1;--due[hi[Z1]]Yz v:K5[Z1])--Bs[v];onPick(Z1);Pf Wl;}Ke>K0 Zh function<Za(Zc,Zc)>&Br){Zd Te(Br,[]Wq{});}Ke>Q8(Q2&Tf){Z7>Qn(N)Qm)Qn[Tf[k]]=k;Zd K0 Xx,Qa-Lf)Qn[v];});}Vj Tg=V4;Lv wEdge Y3{Zd sv(Qu-0.002*Tg*rv(Qu;}Vj Vs(Qa Ks==0?1e18:Lf)Vw/Lf)Ks;}Yr Dinic{Yr E{Zc to;Za cap;Zc Ba;};Zg<Zg<E>>g;Z7>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Yp Ct(Zc a,Zc b,Za c){g[a].Zm{b,c,Wq g[b]Yk});g[b].Zm{a,0,Wq g[a]Yk-1});}Yt bfs(Zc s,Zc t){fill(lvl.Yl,lvl.Qs,-1);lvl[s]=0;Z7>q{s}Cp:g[q[i]]Hq C0<0){lvl[e.to]=lvl[q[i]]+1;q.Zm e.to);Pf lvl[t]>=0;}Za dfs(Zc v,Zc t,Za f Y6 v==t)Zd f;Zb&i=it[v];i<Wq g[v]Yk;i++){E&e=g[v][i]Zr C0==lvl[v]+1 W4 d=dfs(e.to,t,Y0 f,e.cap)Lu d>Wk){e.cap-=d;g[e.to][e.Ba].cap+=d;Zd d;}}Pf 0;}Za K6(Zc s,Zc t W4 f=0;Y5 bfs(s,t)){fill(it.Yl,it.Qs,0);Y5 Za d=dfs(s,t,1e300))f+=d;Pf f;}V7 sourceSide(Zc s){V7 Lc(g Yk,0);Z7>q{s};Lc[s]=1 Cp:g[q[i]]Hq e.cap>Wk&&!Lc[e.to]){Lc[e.to]=1;q.Zm e.to);Pf Lc;}};Ke>Bu(Zh V7&inSet){Z7>X1(N,0)Yz Z5 v++Hq inSet[v])Zb u:V1)if(inSet[u])X1[v]++;priority_queue<pair<Za,Zc>>pq;Vz v++Hq inSet[v]&&!X1[v])pq.push({Vs(v),-v});Z7>out;Y5!pq.Xe Hm=-pq.top().Xv;pq.pop();out.K2 Yz w:K5[v]Hq inSet[w]&&--X1[w]Le)pq.push({Vs(w),-w});Pf out;}Ke>sidneyOrder(Ho){V7 rem(N,1)Y9 K7=N;Z7>out;Y5 K7>0 Bf){Z7>avail;U6){Yt ok=Hn Zb u:V1)if(rem[u]){ok=Zt Xg}if(ok)avail.K2 Ws zero=-1;Cb:avail)if(Ks==0){zero=v;Xg}if(zero>=0){out.Zm zero);rem[zero]=0;K7--;Zf}Zc J7=avail[0]Yz v:avail)if(Vs(v)>Vs(J7))J7=v;V7 A(N,0);A[J7]=1;Za K8=Vs(J7),Vi=1;U6)Vi+=Vw+K8*Ks Yz iter=0;iter<40;iter Bc s=N,t=N+1;Dinic d(N+2)Vg Ww=0;U6 W4 w=Vw-K8*Ks Zr w>0){d.Ct(s,v,w);Ww+=w;}Vf w<0)d.Ct(v,t,-w)Yz u:V1)if(rem[u])d.Ct(v,u,1e300);}Za f=d.K6(s,t)Zr Ww-f<=1e-9*Vi)Xg V7 X2=d.sourceSide(s),C(N,0)Vg sp=0,so=Pi cnt=0;U6&&X2[v]){C[v]=1;sp+=Vw;so+=Ks;cnt++;Ve!cnt||so<=0)Xg Za nl=sp/so;if(nl<=K8*(1+Wk))Xg K8=nl;A=C;}Z7>part=Bu(A)Yz v:part){out.K2;rem[v]=0;K7--;}Ve K7>0)Cb:Bu(rem))out.K2;Zd out;Ca jointSeeds(Cy>&Q9,X8,Ho){Zg<ll>extra(N*N),initial(N);Yo++u)Kg){ll inversion=Xj 0LL,Ks*Ta[u]-O[u]*Vw);extra[u*N+v]=inversion;initial[v]+=inversion;}Vb prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zi Za Zz:prices Y6 Zo>Z0)Xg Z4 loss=initial;Z4 Xo=Xx X0,Qa wEdge(Po/Tg-Zz*Za(loss[v])/B+0.04*Ql/N;};Z4 picked=Xx u){Kg)loss[v]-=extra[u*N+v];};Z4 Wl=Te(Xo,picked)Zr X4(Wl))Pp"joint",Lz(Wl)});}}Ke>assignment(Zh Ly>&w,Zc n,Za sign){Vb INF=Z8;Ly>u(n+1,0),v(n+1,0),minv(n+1);Z7>p(n+1,0),way(n+1,0);V7 used(n+1)Yz i=1;i<=n;i++){p[0]=i;Zc j0=0;fill(minv.Yl,minv.Qs,INF);fill(used.Yl,used.Qs,0);do{used[j0]=1;Zc i0=p[j0],j1=Tx Vl=INF;Vb*Qo=&w[Zq)(i0-1)*n]Yz j=1;j<=n;j++Hq!used[j]W4 Qd=sign*Qo[j-1]-u[i0]-v[j]Zr Qd<T2){T2=Qd;way[j]=j0;Ve T2<Vl){Vl=T2;j1=j;}}Xh<=n;j++Hq used[j]){u[p[j]]+=Vl;v[j]-=Vl L1 T2-=Vl;j0=j1;}Y5 p[j0]!=0);do{Zc j1=way[j0];p[j0]=p[j1];j0=j1;}Y5 j0);Pf p;}Ke>cycleCoverPath(Za&Qx Ya n=N+1;Vb FORBID=-1e7;Ly>w(Zq)n*n,FORBID)Uh a++)Zb H0<N;b++Y6!Bq(Qu)Zf w[Zq)a*n+b]=wEdge(Qu;}Vz v++Y6 Vv==0)w[Zq)N*n+v]=Pj(Vn==Hs)w[Zq)v*n+N]=0;}Z4 p=assignment(w,n,-1);Z7>nxt(n)Yz j=1;j<=n;j++)nxt[p[j]-1]=j-1;Qx Q5 Ul<n;a++)Qx+=T7[a]];Z7>cyc(n,-1);Z4 label=[&](){fill(cyc.Yl,cyc.Qs,-1)Y9 c Q5 s=0;s<n;s++Hq cyc[s]<0 Ya x=s;Y5 cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;Pf c;}Y9 ncyc=label();Y5 ncyc>1 W4 Z1=-Z8;Zc ba=-1,bb=-1;Zb Ul<n;a++W4 wa=T7[a]]Yz b=a+1;b<n;b++Hq cyc[a]!=cyc
[b]W4 g=T7[b]]+w[Zq)b*n+nxt[a]]-wa-w[Zq)b*n+nxt[b]]Zr g>Z1){Z1=g;ba=a;bb=b;}}}Qp(nxt[ba],nxt[bb]);ncyc=label();}Z7>path;Zb x=nxt[N];x!=N;x=nxt[x])path.Zm x);Zd path;}Yr Zp{Z7>p,Ww;Zg<ll>PO,PP;ll Xa=0,Gi=0,Ei=Tx G=0,E=0,invQG=V4;Yp syncGE(){G=(H4;invQG=(Bn+G>=V4)?(V4/(Bn+G)):2.0;}Yp W2 Q2&perm){p=perm;Ww.W5,0);PO.W5+1,0);PP.W5+1,0);Qe(0,Hs);Xa=V3;fullGEi(p,Gi,Ei);syncGE();}Yp Qe(Zc a,Zc c){Ub=a;k<=c;k++){Ww[Kr]=k;PO[W8=PO[k]+O[Kr];PP[W8=PP[k]+Ta[Kr];}}Za F()Kh Tv)-Lf)Xa*Xm-0.002*E Ws at(Pg)Kh(k<0||k>=N)?-1:Kr;}Pk Ui{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z6 Yp deltaBlock(Yv,Ui&m Xi=Ud;Zc pa=Uo(a-1),x1=Z3[a],xb=Z3[b-1],y1=Z3[b],yc=Z3[c],nc=Uo(c+1);Zj o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Kl+(n2&M)+(n3&M))-C2&M))H5)L8);ll OA=Uv,PA=Uz,OB=Yn[c+1]Bd[b],PB=Yw[c+1]Cc[b];Kq=OB*PA-OA*PB;}Wp precedenceBlock(Lb=c-b+Pl(lenA<=lenB){Wr)Zb y:K5[X3]Ya q=Yg[y]Zr q>=b&&q<=c)Yb}}Y1{Ub=b;k<=c;k++)Zb x:V9[X3]Ya q=Yg[x]Zr q>=a&&q<b)Yb}}Yq}Wp feasibleBlock(Lb=c-b+1;Wr)if(k+lenB>hi[X3])Yb Ub=b;k<=c;k++Hq k-lenA<lo[X3])Yb Zd Y2,m);}Z6 Yp applyBlock(Yf Ya*Pz(t,p,Y8*x)Q3,Bj;Qw(p+y,Cq+y,p,Y8*x);Qw(p,t,Y8*y);}Bk}Z6 Yp deltaSwap(Yv,Ui&m H2;Zc J5],a=Uo(p1-1),b=Z3[p1+1],c=Z3[p2-1],d=Uo(p2+1);Zj o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Kl+(n2&M)+(n3&M)+(n4&M))-C2&M)+(o4&M))H5+(n4 Vr)L8+(o4 Vr);ll OM=Yn[p2]Bd[p1+1],PM=Yw[p2]Cc[p1+1];Kq=(O[y]-O[x])*PM+O[y]*Ta[x]+OM*Ta[x]-O[x]*Ta[y]-OM*Ta[y];}Wp K9(Zh Yf H2,J5]Yz z:K5[x]Ya q=Yg[z]Zr q>p1&&q<=p2)Yb}Zb z:V9[y]Ya q=Yg[z]Zr q>=p1&&q<p2)Yb}Yq}Wp Th(Zh Yf H2,J5]Zr hi[x]<p2||lo[y]>p1)Yb Zd K9(W9;}Z6 Yp applySwap(Yf){Qp(Z3[Uf],Z3[Ud]);Bk}Z6 Zc pickDist(X8 Y6 N<=1)Zd 1;Zv r=Vc;Zj hi32=K1(r W3,lo32=K1 r;Zc lim=(lo32<3435973837u)?Y0 Hs,12):(Hs);Zd 1+Wq(((Zv)hi32*K1 lim)W3;}Ze Zg<Z7>>X6;Ke>C7,J8;Vj res Yi,Bb Yi,Xb Cd,Ja,bPrice,Ti;Vk Wx;Vj tax Cd,toll;Ze ll prof Cd;Vk lowP Yi,highP Yi;Yc slotPrices(){Ye Ya l=0,n=0;ll a Yi Yz Z5 v++Hq u!=v Y6 isAnc(Jn||Vn<=Ki)++l;Vf!isAnc(v,u)&&Vv<Qr)a[n++]=Ks*Ta[u]-O[u]*Vw;}sort(a,a+n);ll*p=prof[u];p[l]=0;Yj<n;++k)p[l+W8=p[l+k]+a[k]Y9 x=lowP[u]=Xj l,Ki),y=highP[u]=Y0 l+n,Qr);ll Bv=*min_element(p+x,p+y+1)Yz k=x;k<=y;k++)Kr-=Bv;}Yd Vz v Bc l=Xj lowP[u],lowP[v]-1),r=Y0 highP[u],highP[v]-1)Zr l>r){Tz=1e5;Zf}Z4 f=Xx k){Zd prof[u][k]+prof[v][W8;};Y5 l<r Ya m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Y1 r=m;}Tz=Xm*f(l);}Ca Ha(Za t){Ja=.72;bPrice=.55;Ti=.48;Wx=4;Yo++u)Kg)Xb[Wj=Bq(Jn?sv(Jn*t-T1(Jn-toll*Tz:-1e9;Zb Js=0;Js<Wx;Cz,Xv=Z1;Xh<N;++j W4 q=Js%2?Xb[j]C3[j]Zr q>Z1)Xv=Z1,Z1=q;Vf q>Xv)Xv=q;Ve Xv<-10)Xv=Z1<-10?0:Z1;Za&P0];x=.55*x+.45*(bPrice*Xv+(1-bPrice)*Z1);}}Ca alternatives(Yv){Zb Js=0;Js<2;Cz;Xh<N;++j Y6 Yg[Js%2?i:j]==1+Yg[Js%2?j:i]Uk q=Js%2?Xb[j]C3[j];Z1=Xj q,Z1);Ve Z1<-10 Uk&P0];x=(x+Z1)*.5;}}Ca U1{X6.W5,{})Uh++a Lg&Qo=X6[a]Yz H0<N;++b)if(Bq(Qu)Qo.Zm b)Y9 Yu=Y0 24,Zc(Qo Yk));partial_sort(Qo.Yl,Qo.Yl+Yu,Qo.Qs,Xx x,Zc y){Zd Xb[a][x]-Ja*Bb[x]>Xb[a][y]-Ja*Bb[y];});Qo.U7(Yu);}C7.assign(Zq)N*24,0);J8.W5,0)Uh++a){J8[a]=Wq X6[a]Yk;Bw(X6[a].Yl,X6[a].Qs,C7.Yl+Zq)a*24);}}Yr LinkHistory{Zc Ys Yi[16];Zx char C8 Yi[16][16],options Yi[16];Yp Cf{Vx)Xh<Yu;j Bc n=0;Yj<Yu;k++Hq Ys[i][k]>=0&&Ys[i][k]!=Ys[Qb)C8[Qb[n++]=k;options[Qb=n;}}Zc alternative(Zc i,Zc j,Zx C9 Ya n=options[Qb;Zd n?C8[Qb[(C9*n)>>8]:j Ws Yu=0,slot=0;Yp save(Yv){U5)Ys[Ux]][slot]=Uo(Be);slot=(slot+1)&15;Yu=Y0 Yu+1,16);Cf;}};Ze LinkHistory Y4;Vk Ua Yi,Ur Yi;Vk trust Yi,active Yi,
na;Vk rare,activeP;Vj conf,Jb;Yc updateCoalitions(Cg Y6 N<4)Zd;Vj ev Yi,tmp Yi;Z9+1<N;++i Ya a=Ux],b=Ux+1];ev[i]=sv(Qu*Yh V8(Qu Y9 freq=0;Xh<Qt;j++)freq+=Y4.Ys[a][j]==b;trust[a]=freq;ev[i]+=conf*(Kn+40*Yh)*freq/16.;tmp[i]=ev[i];}na=0;trust[Z3.Hr]=0;Xh<N;j++Hq trust[j]<rare)active[na++]=j;Zc qidx=((Hs)*58)/100;J9(tmp,tmp+qidx,tmp+(Hs))Vg thr=tmp[qidx]Y9 Xy=0;U5 Y6 Be==N||ev[i]<thr||i-Xy+1>=16||!Zu(16)){Ub=Xy;k<=i;++k){Ua[X3]=i-k+1;Ur[X3]=k-Xy+1;}Xy=Be;}}}Vk BADA Yi,Wy=0;Vj BESTV Yi;Yc refreshBad(Yv){Ze pair<Za,Zc>Wm Yi;Zc n=0;Yj+1<Hw Ya a=X3,b=Z3[W8 Vg v=sv(Qu*Yh V8(Qu;Wm[n++]={v-Xj v,Cj)-Ti*Bb[b],a};}Wy=Xj 1,Y0 n,N/10));J9(Wm,Wm+Wy-1,Wm+n);Z9<Wy;++i)BADA[i]=Wm[i].Xv;}Kf propose(Cg,Ui&m,Zx Zs=0){Zv r0=Vc;Zj b0=K1(r0 W3,b1=K1 r0;if(N>=5&&b0<(Zs?3650722201u:2018634629u)Ya x=Wq(((Zv)b1*K1 N)W3,y;{V6 xb=Yg[BADA[((b1 H9)*K1 Wy)H9]],msk=-Wq((Wy!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}V6 px=Z3[x];Zh Zj cs=Y0 Zs?Zs:24u,K1 J8[px]);Zv r1=Vc Y9 prefDir=Pj(Zs Cw&&(r1 W3<1073741824u Hm=Y4.Ys[px][Zu(Qt)Li y=V0;}Vf!cs||K1(r1 W3<687194767u)y=Wq(((Zv)K1 r1*K1 N)W3;Y1{Zj k1=1u+K1(((Zv)K1 r1*cs)W3 Y9 entry=C7[Zq)px*24+Zu(Wq k1)];y=Yg[entry&0xFFFF];prefDir=entry H9;Ve Ku Zv r2=Vc Y9 glim=(Zs||K1(r2 W3<2576980378u)?Y0 6,N):N;Zc Jt=1+Wq(((Zv)K1 r2*K1 glim)W3;Zh Yt lt=x<y;Yt sd=(r2&1ULL)!=Pj(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zr Zs&&((r2>>42)&7ULL)<3ULL Ya clen=sd?Ua[Z3[y]]:Ur[px];Jt=clen Ws a1=sd?x+1:Tu,x-Jt+1),b1p=sd?y:x+1,c1=sd?Y0 Hs,y+Jt-1):y-1;Zc b2=sd?Y0 x,y+Jt):Xj y+1,x-Jt+1);Xw=0;Uf=lt?a1:y;Jl=lt?b1p:b2;Ud=lt?c1:x;Wt;Yq}if(N>=3&&b1<1073741824u Ya p1=Zu(N),d=1+pickDist(Vd),p2=p1+d;if(p2>=N)Yb Xw=1;Uf=p1;Ud=p2;Jl=-1;deltaSwap(W9;Yq}Zj rl=K1(Vc W3 Y9 Wv=1+(rl>=2362232013u)+(rl>=3435973837u)Zr rl>=3951369912u)Wv=4+Zu(5)Y9 d=pickDist(Vd),i=Zu(N);Zh Yt fw=(Vc&1ULL)!=0;Xw=0;Uf=fw?i:i-d;Jl=fw?i+Wv:i;Ud=fw?i+Wv+d-1:i+Wv-Pl(Uf<0||Jl<=Uf||Ud<Jl||Ud>=N)Yb Wt;Yq}Wp four(Cg,Ui&m,Zc Yy,Zc Pa){Zv r=Vc Y9 x=Zu(N),y Zr(r&7)<2&&Wy)x=Yg[BADA[Zu(Wy)]]Y9 u=Z3[x]Zr(r&24)&&J8[u])y=Yg[C7[24*u+Zu(1+Zu(Y0 12,J8[u])))]Vo];Vf(r&32)Cw Ya Q4[Zu(Qt)Li y=V0 L1 y=Zu(N)Zr Ku Zc a=Y0 x+1,y),c=Xj x+1,y)Y9 p=1+Zu(Yy),q=1+Zu(Yy)Zr(r&192)Le)p=Ua[Z3[y]],q=Ur[u]Zr((r>>12)&15)<(Zx)Pa)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q L1 b=a+p,d=c+q;if(a<0||b>=c||d>N)C4;m.j=c;Z4 cross=L7 Ya x=Uo(i-1),y=Uo(j-1),v=Uo(i),w=Uo(j)P1(y,w),t=sr(x,w)P3;};cross(a,c);cross(b,d);Kq=(Yn[d]Bd[b])*(Yw[c]Cc[a])-(Yw[d]Cc[b])*(Yn[c]Bd[a]);Yq}Wp fourPrec(Zh J6;Wr)Cb:K5[X3]Hq V0>=b&&V0<d)Yb Ub=c;k<d;k++)Cb:V9[X3]Hq V0>=b&&V0<c)Yb Yq}Wp fourFeas(Zh J6;Wr)if(k+d-b>hi[X3])Yb Ub=c;k<d;k++Hq k+a-c<lo[X3])Lw step=d-c-(b-a)Zr step)Ub=b;k<c;k++Hq k+step<lo[X3]||k+step>hi[X3])Yb Zd fourPrec(W9;Ca fourApply(J6;Zc temp Yi;Z4 p=J0;Bw(p+a,p+b,temp);Bw(p+c,p+d,H1)Q3+a+(d-c),p+b,(c-b)*Y8);Bw(temp,H1,p+d-(b-a));Bw(H1,H1+(d-c),p+a);s.Qe(a,d-1);}Wp Jc(Zh Yf){Zd Xw==2?fourFeas(W9:Xw==0?feasibleBlock(W9:Th(W9;}Z6 Yp applyMove(Yf Y6 Xw==2)fourApply(W9;Vf Xw==0)applyBlock(W9;Y1 applySwap(W9;s.Qc;}Lv deltaF(Zh Yf,Zc Hb,Za Zz=V4 Y6 Hb==0)Zd-Lf)Kq*Xm;Vb v=dlogqFast(s.G,Yh,Lf)Ji*0.001)-Zz*Lf)Kq*Xm-Lf)Jk*2e-6;Zd(Lh+Kq>B&&Kq>0)?-Z8:v;}Vj Pb(Cg,Zc Hb W4 sum=Pi cnt Q5 it=0;it<4000&&cnt<600;it++){H3,Hb)Zr d<0&&isfinite(d)){sum+=-d;cnt++;}Pf cnt?(sum/cnt)/0.9:1e-6;}Ze Zp Ko;Vj U9=-Z8;Yc Yx(Yv Y6 Lh>B)Zd;Za f=s.F(Lu f>U9){U9=f;Ko=s;}Ca budgetPhase(Zk,X8,Ho){Zp Bx=s;Za T0=Pb(s,Vd,0),T=T0,Wa=V4/T,Xy=Zo Zi long it=0;Lh>B;it++Y6(it&255)Le W4 t=Zo Zr t>
Z0)Xg Za Uj=(t-Xy)/Xj 1e-9,Z0-Xy);T=T0*pow(1e-4,Uj);Wa=V4/T;}H3,0)Zr d<0&&Ql>=fastAccept(d*Wa)T3!Jc(W9)Zf Vp Zr Lh<Bx.Xa)Bx=s;}s=Lz(Bx);}Yr Zn{Ze Uc X7=1000000;Yt Wb=Zt Zc X9=0,Y7 Yi={},D Yi,Wc Yi;alignas(32)X5 LOK[528],HIK[528],Xb[528];Yp adjust(Yv){Yj<Hw Ya&w=Wc[X3];w=Vu w+(D[k]?2:-1),4,20);}W2 s);Yj<Hw)Y7[W8=Y7[k]+D[k];X9=Y7[N];}Vk Xc(Zc v,Pg){Zd Xj{0,Vv-k,k-Vn});}Yp refresh(Yv,Pg Hm=X3;LOK[k]=Vv-k;HIK[k]=k-Vn;Xb[k]=Wc[v];D[k]=Xb[k]*Xc(v,k);}Yp W2 Yv){Yj<Hw)L2,k)Ws Vt(Zh Ui&m)Kh X9?Y7[Ty]-Y7[Uf]:0;}Ht Reject>Yt run(Zc Jd,Zc to,Zc sh,Zc&Xp,Reject&Wd)Zh{Zb j0=Jd;j0<=to;j0+=16 Ya mx=0,sum=Pj(j0+15<=to){Zb j=j0;j<j0+16;Cr];}}Y1{Zb j=j0;j<=to;Cr];}Ve mx>8)Yb Xp+=sum;if(Wd(Xp))Yb}Yq}Ht Reject>Zc Vl(Zh Yf,Zc Tj,Reject Wd)Zh{if(Wb)Zd 0;V6 a=Uf,b=Jl,c=Ud;if(Xw==2 Ya j=m.j,d=c+1,z=-Tj Zr!run(a,b-1,d-b,z,Wd)||!run(j,c,a-j,z,Wd)||!run(b,j-1,d-j-b+a,z,Wd))Zd X7;Zd z;Ve Xw Ya Ue[c],u=Xc(x,c),v=Xc(y,a)Zr Xj Jn>8)Zd X7;Zd Xb[a]*u+Xb[c]*v-D[a]-D[c]Ws Xp=-Tj;if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)Zd X7 Zr!run(a,b-1,c-b+1,Xp,Wd)||!run(b,c,a-b,Xp,Wd))Zd X7;Zd Xp;}Yp Tk(Zh Yf,Zc Xp Y6 Wb)Zd;V6 was=X9;X9+=Xp;V6 a=Uf,c=Ud;if(Xw==1){L2,a);L2,c)L1 Ub=a;k<=c;++k)L2,k)Zr X9){Ub=was?a:0;k<=(was?c:Hs);++k)Y7[W8=Y7[k]+D[k]Zr was&&Xp)Ub=c+2;k<=N;k++)Y7[k]+=Xp;}}};Vj rent;Ze Vb blend=0.253,alive=1.29,valuePrice=1.16;Ze Vb drop=2.4;Yc rerank(Yv,Zc u Ya i=Kt,Yu=Tx r=1./(Uw)Vg Wm[24],Vi=0.002+100.0*Yh;Zc*Qo=C7.data()+24*u;Cb:X6[u]Ya j=V0,p=Uo(j-1)Vg join=sv(Jn*Yh V8(Jn,lost=sv(p,v)*Yh V8(p,v)Y9 dv=W6(v,i+(i<j)),du=W6(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yn[j]Bd[Be],pm=Yw[j]Cc[Be];dCv=Ks*pm-Vw*om;dCu=om*Ta[u]-pm*O[u]L1{ll om1=Yn[Be]Bd[j+1],pm1=Yw[Be]Cc[j+1],om2=Yn[i]Bd[j],pm2=Yw[i]Cc[j];dCv=om1*Vw-pm1*Ks;dCu=O[u]*pm2-Ta[u]*om2;}Za penV=Vi*Y0 0.5,0.06*dv)+Vu 0.65*Za(dCv)Pv)Vg penU=Vi*Y0 0.5,0.06*du)+Vu 0.65*Za(dCu)Pv)Y9 entry=((penV<=penU?2:1)<<16)|v;Za forgone=p<0?0:lost-res[p]Vg Xo=join-rent*Tz-Ti*forgone-(1-Ti)*Bb[v]*Ja-Y0 penV,penU)-Vi*(0.25*abs(i-j)/N)Zr p>=0)Xo-=Jb*Vi*(trust[p]/16.0)Zr v==X6[u].Xz())Xo+=.35*Vi;Za z=join*r,reg=z-(Bb[v]+res[u])*r,di=abs(Be-j),fee=r*Tz Vg pu=dCu*(r*Xm),pv=dCv*(r*Xm)Vg Lp=Vu Y0 pu+.1*du,pv+.1*dv),-1.,3.)Vg H8=.29*Y0 8.,.2*Y0 du,dv))-.74*Ch.2*du)-.54*Ch.2*dv)Vg Lq=1.9*z+3.02*reg-1.16*Xj 0.,reg)-1.18*forgone*r-1.37*Ch fee);Lq+=H8-.4*Y0 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X6[u].Xz());Lq-=alive*(p>=0?trust[p]/16.:0.);Lq-=valuePrice*(.39*Vu pu,-1.,3.)+.25*Vu pv,-1.,3.)-.24*Vu Y0 pu,pv),-1.,2.)+.71*Lp+.51*Vu Lp,0.,2.));Xo=(1.-blend)*Xo*(r*4.9)+blend*Lq-drop*(Be==j)Y9 k=Yu++;Y5 k&&Wm[k-1]<Xo){Wm[k]=Wm[k-1];Qo[k]=Qo[k-1];--k;}Wm[k]=Xo;Qo[k]=entry;}}Vj initialExtraPrice(Yv W4 sum=Bo;Kg)sum+=abs(Za(Ks)*Yw[N]-Za(Vw)*Yn[N])*Xm;Zd Vu 0.003*N/(sum+0.1),0.45,4.0);}Vk tableQ Yi[32],slotsQ[25][32];Ze Zj Zl Cd;Yc fillQ(Zc u,Zx sh Ya cs=Y0 sh,(Zx)J8[u]);Z9<32;++i Ya h=slotsQ[cs][i];L5[i]=cs?C7[u*24+h]:u;}Ca initQ(Zx sh){Z9<=N;i++)Zl[i][N]=Zl[N][i]=0;Ub=1;k<=24;++k W4 prob=0,g=Pi j Q5 i=1;i<=k;++i)g+=V4/i;Z9<k;++i){prob+=g/k;g-=V4/(Be);Y5 j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Yo++u){fillQ(u,sh)Jm)Zl[Wj=(sr(Jn&Vh+((sr(Jn Vr<<19);}}Vk oldP=2,GAP=6,coalP=3;Wp quick(Cg,Ui&m){Zv r=Vc Y9 u=Jj Zv(Zj(r))*N)W3 Zr Zc(r>>Km(r H9 Vo)*na)H9];Vf(r&3)Le&&Wy)u=BADA[((r H9 Vo)*Wy)H9]Y9 id=0,x=Kt,e=L5[(r>>35)&31]Y9 v=e Vo;if(Jj r>>47)&7)<oldP Cw){id=((r>>56)*Qt)>>8;Q4[id]Zr v<0||Uo(x+1)==v){id=Y4.alternative(u,id,(r>>4)&255);Q4[id Li}e=v Ws y=V0 Zr Ku Yt X1=x<y;Yt X2=((e H9)&&
((r>>40)&3))?Yt(e Vr:Yt(r>>42&1)Y9 Jt=1+Jj(r>>50 Vo)*GAP)>>14)Zr Jj r>>43)&7)<coalP)Jt=X2?Ua[v]:Ur[u];{if(X2?(x+Zc(X1)<Vv-8||x+Zc(X1)>Vn+8):(y-Zc(X1)<Ki-8||y-Zc(X1)>Qr+8))Yb Ve!(e H9)&&oldP>Zc(r>>47&7)Cw Ya ref=id;Jt=Pl(X2){Y5 y+Jt<N&&Y4.Ys[Z3[y+Jt-1]][ref]==Z3[y+Jt])++Jt L1{Y5 x>=Jt&&Y4.Ys[Z3[x-Jt]][ref]==Z3[x+1-Jt])++Jt;}}Zc z=X2?y+Jt:x+1-Jt;Zc a=Uf=X1?Y0 x+1,Tu,z)):y;Zc b=Jl=X1?(X2?y:x+1):Y0 x,Xj y+1,z))Y9 c=X1?Xj y,Y0 N,z)):x+1;Ud=c-1;Zc i=a?Z3[a-1]:N,j=Z3[b-1],k=Z3[c-1],A=Z3[a],D=Z3[b],C=c==N?N:Z3[c];Zj g=Zl[i][D]+Zl[j][C]+Zl[k][A],h=Zl[i][A]+Zl[j][D]+Zl[k][C];Ji=Zc(g&Xl-Zc(h&Xl;Jk=Zc(g Jq-Zc(h Jq;Kq=(Yn[c]Bd[b])*(Uz)-(Yw[c]Cc[b])*(Uv);Yq}Vk crossed Yi[6],xc Yi,scan;Vj term,Ju;Ze X5 Lr Cd;Z6 Zc By(Yv,Zc a,Zc c Q1=Z3[a-1],v=Z3[c-1],Ue[c];Zd Lr[u][y]+Lr[v][x]-Lr[u][x]-Lr[v][y];Ca pairCuts(Yv,Zc u Ya a=Kt+1,n=0,k[6]Zr a<N)Zb z=0;z<J8[u];z Bc b=Yg[C7[24*u+z]Vo]Y9 d=abs(b-a)Zr!b||d<2 Xu v=Z3[b-1],Ue[b]Y9 A=W6(x,b)+W6(y,a)Y9 B=W6(u,b-1)+W6(v,a-1)Y9 g=By(s,Qu-Zc(term*28000*Lf(d)/N+.16*Y0 9,Y0 A,B)))Lu n>=6&&g<=k[5]Xu t=Y0 n,5);Y5 t&&k[Pq<g)k[t]=k[Pq,Hx[t]=Hx[Pq,--t;k[t]=g;Hx[t]=y;n=Y0 6,n+1);}xc[u]=n;}Wp braid(Lj,Zc Yy,Zc Pa Q1=U2(N),x=Kt+1 Zr!xc[u]||x>=N)Lw y=Yg[Hx[U2(1+U2(xc[u]))]]Zr x>y)Qp(x,y)Zr!x||x+1>=y)Lw a=0,b=0,c=0,d=Tx Z1=-1e99;Xh<scan;j++){Zv w=Kj Y9 i=1+Jj(w W3*Yy)W3 Y9 k=(w&15)<(Zx)Pa?i:1+Jj(w>>8 Vo)*Yy)H9)Y9 A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zr!A||A<0||B>=C||D>=N Xu f=w&16?By(s,A,C):By(s,B,D);ll Xa=(Yn[D]Bd[B])*(Yw[C]Cc[A])-(Yw[D]Cc[B])*(Yn[C]Bd[A])Vg q=f-Xa*Ju;if(q>Z1)Z1=q,a=A,b=B,c=C,d=D,Kq=Xa;Ve!a)C4;m.j=c;Z4 Ct=L7 Ya x=Pr,y=Z3[j-1],v=Ux],w=Z3[j]P1(y,w),t=sr(x,w)P3;};Ct(a,c);Ct(b,d);Yq}Vj coins[4096];Vk multiK,nShift;Wp fan(Lj,Za Wa,Za Zz,Za slack,Za&Wn){Zv a=Kj,b=Kj Y9 u=Jj Zv(Zj(a))*N)W3 Zr Zc(a>>Km(a H9 Vo)*na)H9];Vf!(a&3)&&Wy)u=BADA[((a H9 Vo)*Wy)H9]Y9 i=Kt+1,e=L5[a>>35&31],v=e Vo;if(Zc(a>>46&7)<oldP Cw){Q4[(a>>56)*Qt>>8 Li e=v Ws j=V0 Zr i==j||i-1==j)Yb Yt X2=e H9&&(a>>40&3)?Yt(e Vr:Yt(a>>42&1)Zr X2?W6(v,i-(i>j))>8:W6(u,j-(i<=j))>8)Lw x=i==N?N:Ux],y=!j?N:Z3[j-1];ll q=Yn[j]Bd[i],p=Yw[j]Cc[i]Vg P=Xm*Zz*p,Q=Xm*Zz*q;Zc Jt=Zc(a>>43&7)<coalP?(X2?Ua[v]:Ur[u]):1+Jj(a>>50)*nShift)>>14)Y9 mn=i<j?(X2?j+1:0):j+1,mx=i<j?(X2?N:i-1):i-Pl(mn>mx)Lw k=X2?Y0 mx,j+Jt):Xj mn,i-Jt);Zj l=Zl[Wj,h=Zl[u][x]+Zl[y][v];Vb Vi=Yh*Kn;Za th=1/Wa,Z1=Pi kept=-1;Zb t=0;t<multiK;t Bc w=k+(X2?t:-t)Zr w>mx||w<mn)w=X2?mn+t-1:mx-t+Pl(w<mn||w>mx)Xg Zc o=w?Z3[w-1]:N,d=w<N?Z3[w]:N;Zj ge=l+Zl[y][d]+Zl[o][x],Tj=h+Zl[o][d]Y9 dg=Zc(ge&Xl-Zc(Tj&Xl,dr=Zc(ge Jq-Zc(Tj Jq Vg Jv=coins[b&4095]*th;Za z=slack+dg*Vi-dr*2e-6-(Yn[w]Bd L6*P+(Yw[w]Cc L6*Q+Jv;if(z>Z1){Z1=z;Wn=Jv;kept=w;Ji=dg;Jk=dr;Xg}b>>=12;Ve kept<0)Yb k=kept;Uf=Y0{i,j,k});Ud=Xj{i,j,k})-1;Jl=i+j+k-Uf-Ud-1;Kq=(Yn[k]Bd L6*p-(Yw[k]Cc L6*q;Yq}Vk maxBlock,extendC;Kf lift(Yf,Zn&w,Za Jv,Uu,RNG&r Xi=Ty;Yt Xf=b-a<c-b;if(Y0 b-a,c-b)>4||c-a<3)Yb Zv keep[8]={};Z4&Qo=Xf?Tc:Tb;Z4 Ct=Xx v Lg*p=&Qo[Ln*v]Yz z=0;z<Ln;z++)keep[z]|=p[z];}Y9 l=Xf?b:a,h=Xf?c:b;Ub=Xf?a:b;k<(Xf?b:c);k++)Ct(X3)Y9 p Yi,t Yi,n=0,f=0;Yt spread=extendC&&U2(16)<extendC;Zc Qq=-1;Zb d=0;d<h-l;d Bc k=Xf?l+d:h-d-1,x=X3;Yt force=keep[x>>6]>>(x&63)&1 Zr!force&&spread&&k==Qq){force=Hn Ct(x);Ve force Y6 n>=maxBlock)Yb t[n++]=x;if(spread&&((Xf?Ua[x]:Ur[x])>1))Qq=k+(Xf?1:-1)L1 p[a+f++]=x;Ve!n||!f)Yb if(Xf){Bw(L3+a,L3+b,p+a+f);Bw(t,t+n,p+c-n)L1{Tl(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Bw(L3+b,L3+c,p+a+n)Ws dg=0,de=0,Vl=-w.Vt(m),u=Uo(a-1)
,v=u;ll po=Yn[a],dc Q5 i=a;i<=c;i Bc x=i==c?Uo(c):p[i],y=Uo(i);Zj j=sr(u,x),k=sr(v,y);dg+=Zc(j&Vh-Zc(k&Vh;de+=Zc(j Vr-Zc(k Vr;u=x;v=y;if(i==c)Xg Zc d=W6(x,i)Zr d>8)Yb Vl+=d*w.Wc[x];dc+=(po-Yn[Yg[x]])*Ta[x];po+=O[x];Ve Lh+dc>B||dg*Kn*Yh-de*2e-6-Zz*dc*Xm+Jv<=Zy*Vl)Yb Bw(p+a,p+c,L3+a);s.Qe(a,c-1);Lh+=dc;s.Gi+=dg;s.Ei+=de;s.syncGE();w.Tk(s,m,Vl);Yq}Vj Bz[65536],therm,baseNoise;Vk lenG,keepG;Kf heatBath(Lj,Za Wa,Uu,Za&Wn Ya a=(Wy&&U2(4)Le)?(Yg[Bi]+1)%N:U2(N)Y9 Wv=Y0 N-a,U2(16)<keepG?Ua[Z3[a]]:1+U2(lenG))Y9 b=a+Wv,Ue[b-1],lo0=0,hi0=N-Wv;Zb i=a;i<b;i++Q1=Ux];lo0=Xj lo0,Ki-i+a);hi0=Y0 hi0,Qr-i+a)Yz v:V9[u]Hq V0<a)lo0=Xj lo0,V0+1)Yz U4)if(V0>=b)hi0=Y0 hi0,V0-Wv);Ve lo0>hi0)Lw l=Uo(a-1),h=Uo(b);Z4 Xo=L7){Zj z=sr(i,j);Zd Zc(z&Vh*Yh*Kn-Zc(z Vr*2.e-6;}Vg Ja=Zz*Xm*(Uz),beta0=Zz*Xm*(Uv)Vg c0=Xo(l,x)+Xo(y,h)-Xo(l,h)-Ja*Yn[a]+beta0*Yw[a];Zx Vq=Kj Vo;Za T=therm/Wa,ss=Pi Ww=Ci Z1=c0+T*baseNoise*Bz[Kj Vo]-Y0 2.e-3,Zy*8)Yz k=lo0;k<=hi0+Wv;k++Y6(k>=a&&k<=b)||(k<a?k:k-Wv)<lo0||(k<a?k:k-Wv)>hi0 Xu i=Uo(k-1),j=Uo(k)Vg z=Xo(i,x)+Xo(y,j)-Xo(i,j)-Ja*Yn[k]+beta0*Yw[k]Vg nx=Bz[(Vq+k)Vo]*T;if(z+nx>Z1)Z1=z+nx,Ww=k,ss=nx;Ve Ww<0)Yb Uf=Y0 a,Ww);Ud=Xj b,Ww)-1;Jl=Ww<a?a:b;Wt;Wn=Xj 0.,ss);Yq}Vk invK,invQ Yi[12],nr Yi;Yc Uy{Vz v Bc n=Tx Qn[12];Yd{if(Xb[Wj<-1e6 Uk x=Xb[Wj-Ja*res[u]Y9 t=Y0 11,n)Zr n==12&&x<=Qn[11])Zf Y5 t&&x>Qn[Pq)Qn[t]=Qn[Pq,T4[t]=T4[Pq,t--;Qn[t]=x;T4[t]=u;n=Y0 12,n+1);}nr[v]=n;}}Vk layers;Vj Tm,Ls,recovery;Vj weightR,limitR,pruneR,B1;Ze array<ll,3>oldKey[24];Vk Qf;Vk tick,B2;Vj caution;Vk dead Cd;Vk nextK,stepK;Z6 Yp turn(K3,Zh Ui&m,Zc Xp Y6 w.Wb){Vp;Zd Ws*Pz(t,p,Y8*x)Q3,Bj;Qw(p+y,Cq+y,p,Y8*x);Qw(p,t,Y8*y)Ws was=w.X9;w.X9+=Xp;Zc Xy=was?Pm[Uf]:0;ll o=Yn[Uf],r=Yw[Uf]Yz k=Uf;k<=Ud;k++Hm=X3;Z4&z=data0[v];V0=k;Yn[W8=o+=z.o;Yw[W8=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Xb[k]=w.Wc[v];w.D[k]=b*Tu,Xj l,h));Pm[W8=Xy+=w.D[k];Ve w.X9 Y6!was)fill(Pm+1,Pm+Uf+1,0)Zr!was)fill(Pm+Ud+2,Pm+N+1,Xy);Vf Xp)Ub=Ud+2;k<=N;k++)Pm[k]+=Xp;}s.Qc;}Kf Tn;Kf Lt(K3,Zh Ui&m,Za room,Uu,Zc Wx Y6 Wx==Qf)Tn=Zt Zc Tj=w.Vt(m);oldKey[Wx]={Lh,s.Gi,s.Ei};Z4 no=[]Wq{Yb}Y9 v=Ps,m,Tj,no)Zr v==w.X7)Yb turn(s,w,m,v);room-=v*Zy;Zc cuts[3]={Uf,Uf+Ty-Jl,Ty}Y9 g=Ci low=1e5;Ub:cuts)if(k&&k<N Ya x=Z3[k-1],y=X3 Lk Vg z=Cl-.002*((e Jq*Kn)-res[x]-Bb[y]Zr z<low)g=k,low=z;Ve g>0 Q1=Z3[g-1],v=Z3[g]Y9 limit=Y0 J8[u],stepK)Y9 n=Y0 invK,nr[v])Vg Z1=Wx?-Ls:0.,remain=Tx B3=Wx?-Ls-limitR*B1:0.;Za ceiling=Wx?pruneR*B1:0.;Ui more,Pc;Zc arg1=N,arg2=N;Zh Yt branch=Wx&&!Tn;Za Xv=Z1,Hc=0.;Zc Jw=limit+n;Zc trials=Jw?nextK:Pi z0=0,Wv=1;Zc a0=Z3[g-1],b0=Z3[g];Zj Tj=Zl[a0][b0]Yz t=0;t<trials;t+=2 Ya z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;Zc i=g,j=g;if(z<limit)j=Yg[C7[u*24+z]Vo];Y1 i=Yg[T4[z-limit]]+1;Zc Jt=Wv Zr++z0==Jw)z0=0,++Wv;if(i==j||i==j+1 Xu a=Y0 i,j),b=Xj i,j)Y9 xi=i==g?a0:Pr,yi=i==g?b0:i==N?N:Ux],xj=j==g?a0:j?Z3[j-1]:N,yj=j==g?b0:Z3[j];Zj one=Zl[xi][yj],two=Tj+(i==g?Zl[xj][yj]:Zl[xi][yi]);ll po=Yn[i],pp=Yw[i],O2=Yn[j]-po,P2=Yw[j]-pp;Zc k0=i>j?Xj a+1,b-Jt):Tu,a-Jt),k1=i>j?Y0 b-1,a+Jt):Y0 N,b+Jt)Pw k=X2?k1:k0;if(k==a||k==b)Zf Ui h;Zc L=h.a=Y0 a,k),D=Xj b,k),C=h.b=a+b+k-L-D;h.c=D-Pl(L==Uf&&D-1==Ud&&C==cuts[1]T3!w.Wb&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8)Xu xk=k?Z3[k-1]:N,yk=k<N?X3:N;Zj A=one+Zl[xj][yk]+Zl[xk][yi],Z=two+Zl[xk][yk];h.dGi=Zc(A&Xl-Zc(Z&Xl;h.dEi=Zc(A Jq-Zc(Z Jq;h.dC=(Yn[k]-po)*P2-(Yw[k]-pp)*O2;Za rem=room+h.dGi*Kn*Yh-Kx*h.dEi-h.dC*Zz*Xm;Zc d=w.Vt(h)Zr rem+Zy*d<=B3 Xu p=Ps,h,d,Xx z){Zd rem<=Zy*z+B3;}Lu p==w.X7||rem
<=Zy*p+B3 Uk Qy=room+deltaF(s,h,1,Zz)Vg Hd=Qy-Zy*p;if(Hd<=B3)Zf array<ll,3>Wm{Lh+h.dC,s.Gi+h.dGi,s.Ei+h.dEi}Y9 ix=Wx;Y5 ix<=Qf&&oldKey[ix]!=Wm)ix++Zr ix<=Qf T3 Hd>0 Y6!Y2,h))Zf turn(s,w,h,p);Yq}{Z4 weak=Xx x,Zc y Y6 x==N||y==N)Zd 0.;Za q=res[x]+Bb[y]Lk;Zd q-Cl+.002*((e Jq*Kn);}Vg opt=Xj{weak(xi,yj),weak(xj,yk),weak(xk,yi)});Hd+=Y0 ceiling,weightR*opt)Zr Hd<=La Xu x=Z3[L],y=Z3[D-1]Zr tick-dead[x][y]<B2)Hd-=caution*B1;if(Hd<=La||!Y2,h)T3 Hd>Z1 Y6 branch)Pc=more,Xv=Z1,Hc=remain;Z1=Hd;more=h;remain=Qy;arg1=x;arg2=y;}Vf h.a!=more.a||h.b!=more.b||h.c!=more.c){Pc=h;Xv=Hd;Hc=Qy;}B3=Xj B3,La-ceiling);}}Ve more.b Y6 Lt(s,w,more,remain,L4,Wx-1))Yq dead[arg1][arg2]=tick;if(Pc.b&&!Tn){Tn=Hn if(Lt(s,w,Pc,Hc,L4,Wx-1))Yq}}}Ui inv;inv.a=Uf;inv.c=Ud;inv.b=cuts[1];inv.dC=-Kq;inv.dGi=-Ji;inv.dEi=-Jk;turn(s,w,inv,-v);Yb}Yr Survival{Zc Lc=0,n Yi,X0 Yi;Yp Tk(Yv){++Lc Qm Q1=X3,v=Uo(k+1)Zr n[u]&&X0[u]==v)n[u]++;Y1 n[u]=1,X0[u]=v;}}Za strength Y3 Kh n[a]&&X0[a]==b?Ch Za(n[a])/Xj Lc,1)):0.;}}We;Yr Trellis{using U64=Zv;Ze Uc M=3841,H=8192,K=12288,J=4096;Yr Arc{Ka v,Qq;Pk Front{Zc tail,Ys;Za score;Pk Set{U64 Wm;Zc head;ll Wf;U64 sig;Pk Map{Set Wz[M+1]Y9 Yu=Pi Qo[H]={};X5 W0[4][J],Ys[4][M+1];Yp W2){Yu=0;memset(Qo,0,sizeof(Qo));memset(W0,0,sizeof W0)Ws slot(U64 x){Zx g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Y5 Qo[g]&&Wz[Qo[g]].Wm!=x)g=(g+1)&(H-1);Zd g Ws Ct(U64 x,U64 sig=0 Ya&i=Qo[slot(x)]Zr!i){i=++Yu;Wz[i]={x,-1,0,sig}Yz H0<4;b++Lg&w=W0[b][(sig>>(b*12))&(J-1)];Ys[b][i]=w;w=i;}Pf i;}}tables[2];Front line[2][K];Arc choice Yi[K];X5 p[M]Yi;U64 Wm[512],U8[M],tag Yi,He[M]Y9 n=Pi W1=3840;Za Xy=0.283,Ys=Xy;Trellis(){RNG r(93979)Yz z=0;z<512;z++){Wm[z]=(Kj&~511ull)|z;if(z<505)tag[z]=Kj&~(U64(J-1)<<((z&3)*12));}}Yp save(Yv,Za Uj Y6 Uj<Ys||n>=W1||n>=M-1)Zd;copy_n(J0,N,p[n++]);Ys+=(.985-Xy)/W1;}Yp solve(Zk,Za To,Zc Wg=0,Za Zz=1.){copy_n(J0,N,p[n])Y9 r=n+1-Wg;Wh(U8,r,0);Wh(He,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->W2);x->Wz[x->Ct(0)].head=0;u[0]={N,-1,0}Vg V5=Yh*Kn;Za Z1=Wk;Zc end=-1,idx=Ci Wn=0;Z4 w=[&]Y3{Zj h=Zl[a][b];Zd(h&Xl*V5-(h Jq*Kx;}Y9 by[M]Qm Px y->W2)Yz j=0;j<r;j++Hm=p[j+Wg][k];U8[j]^=Wm[v];He[j]^=tag[v];by[j]=y->Ct(U8[j],He[j])Ws q=Pi ref=X3,Jb=k?Z3[k-1]:N;Wn+=w(Jb,ref)Bd[k]*Ta[ref]*Xm*Zz;Zb h=1;h<=x->Yu;h++){Set&Jd=x->Wz[h]Zr Jd.head<0)Zf Zb H0<4;b++)Zb t=y->W0[b][(Jd.sig>>(12*b))&(J-1)];t;t=y->Ys[b][t]){U64 Xp=Jd.Wm^y->Wz[t].Wm;Zc z=Xp&511 Zr(z&3)!=b||z>=N||Xp!=Wm[z]||lo[z]>k||hi[z]<k Uk Qy=-1e30;Zc arg Q5 i=Jd.head;i>=0;i=u[i].Ys W4 f=u[i].score+w(u[i].tail,z)Zr f>Qy)Qy=f,arg=i;}Qy-=Jd.Wf*Ta[z]*Xm*Zz;Set&to=y->Wz[t];to.Wf=Jd.Wf+O[z]Zr q>=K)Zf choice[k][q]={(Ka)z,(Ka)arg};v[q]={z,to.head,Qy};to.head=q;if(t==by[r-1]Ya X0=k+1<N?Z3[W8:N;Za f=Qy-Wn+w(z,X0)-w(ref,X0)Zr f>Z1)Z1=f,end=k,idx=q;}++q;}Ve!q)Xg Qp(Jn;Qp(x,y);Ve end<0)Zd;Z4 Cu=Z3;Ub=end;k>=0;k--Lg a=choice[k][idx];idx=a.Qq;Cu[k]=a.v;Ve X4(Cu)&&scoreF(Cu)>s.F()+Wk Y6 fullCost(Cu)<=B)s.W2 Cu),Ym Vf Zz<2.5&&Zo<To)solve(s,To,Wg,Zz==1.?1.5:2.5);}}};Ze Trellis net;Yr Flow{Zv known Yi[8]={};X5 Qq Yi={},Lp Yi={}Y9 periods=Tx turn=1.,nov=1.,response=1.,switched=-1.;Yp observe(Yv,Za Xq Ya dif=0,Ct=0,dist=0 Qm Q1=X3,v=k==Hs?N:Z3[W8;Zv&Qo=known[u][v/64],h=Qj(v&63);dif+=v!=Qq[u];Ct+=!(Qo&h);Qo|=h;dist+=Y0 12,abs(Lp[u]-k));Lp[u]=k;Qq[u]=v;Ve++periods==1)Zd;Za z=dif+.03*N;turn+=.2*Lf(dif)/N-turn);nov+=.2*(Ct/z-nov)Vg movement=Vu dist/(9.*z)-(1.23-.46*Xq),-.55,.55);response=exp(0.5625*movement)Vg detect=nov;if(switched
<0&&Xq<Tm&&Xq>=.18&&detect<0.07){switched=Xq;Tm=Xq;}}}K6;Yr Pivot{Zc mode=1,extent=12,outer=5;Zc every=2048,Pa=5;Za heat=.35,Xy=.28;Yr Option{ll Xa;Za Wm;Zc cut,Hd,risk,Xp;Pk List{Option a[16]Y9 n,edge;Yp put(Option q Ya j=n++;Y5 j&&a[j-1].Wm<q.Wm)a[j]=a[j-1],--j;a[j]=q;}Pk Pick{Ui m;Zc mid=0,Xp=Tx Xo=0,Wm=0;};Vj jitter(Za amp,Zx C9,Zc u,Qa amp*Bz[((C9^Zx(u*509+v))*0x9e3779b9u)H9];}Yt choose(Yv,Zh Zn&w,Zc h,Uu,Za Jv,Za scatter,Zx C9,Pick&Cu){List X1[41],Xf[41]Y9 sizes[2]={};Vb V5=Yh*Kn;Zh Yt clean=Bn+s.G>=1.;V6 f=Z3[h-1],t=Z3[h];Zx Bv=Zl[f][t]Pw n=X2?N-h:h;Z4 groups=X2?Xf:X1;Zb Je=0;Je<=Y0 n-1,extent);Je Bc i=X2?h+Je:h-Je;Zc u=X2?Ux]:Pr Zr W6(u,h-1+X2)>8||(!Je&&mode==2))Zf Z4&q=groups[sizes[X2]];q.n=0;q.edge=u Zr!Je)q.put({0,0,h,0,0,0});Y1 Zb Wv=1;Wv<=Y0 n-Je,outer);Wv Bc c=X2?i+Wv:i-Wv;Ui m;Uf=X2?h:c;Jl=i;Ud=(X2?c:h)-1 Zr!Y2,m))Xg Zc Xp=Ps,m,w.Vt(m),[]Wq{Yb}Lu Xp==w.X7 Xu p=c?Z3[c-1]:N,d=c<N?Z3[c]:N;Zx Tj=Zl[p][d]+Zl[Pr][Ux]];Zx Lq=X2?Zl[p][t]+Zl[Pr][d]:Zl[p][Ux]]+Zl[f][d]Y9 g=Zc(Lq&Xl-Zc(Tj&Xl,r=Zc(Lq Jq-Zc(Tj Jq;ll money=(Yn[Ty]Bd L6*(Yw[i]Cc[Uf])-(Yw[Ty]Cc L6*(Yn[i]Bd[Uf]);q.put({money,g*V5-r*Kx-money*Zz*Xm-Xp*Zy,c,g,r,Xp});Ve q.n)++sizes[X2];}}Zb Ul<sizes[0];a++)Zb H0<sizes[1];b++Lg&x=X1[a];Z4&y=Xf[b]Y9 u=x.edge,v=y.edge Zr(u==f&&v==t)||(mode==3&&u!=f&&v!=t))Zf Zx e=Zl[Wj Y9 g=Zc(e&Xl-Zc(Bv&Xl,r=Zc(e Jq-Zc(Bv Jq Vg Pd=g*V5-r*Kx+Jv;Za noise=jitter(scatter,C9,Jn Vg Q6-1.e-12;Z9<x.n;i++Lg&l=x.a[i]Zr clean&&l.Wm+y.a[0].Wm<cutoff)Xg Xh<y.n;j++Lg&z=y.a[j]Zr clean&&l.Wm+z.Wm<cutoff)Xg Ui m;Uf=l.cut;Ud=z.cut-1;Jl=Kt+1;m.j=V0;Ji=g+l.Hd+z.Hd;Jk=r+l.risk+z.risk;Kq=l.Xa+z.Xa;Zc Xp=l.Xp+z.Xp;Za d=Um,1,Zz)-Zy*Xp;if(d+Jv<=0 Uk X9=d+Jv+noise;if(X9>Cu.Wm)Cu={m,h,Xp,d,X9},Q6-1.e-12;}}Pf Cu.mid!=0;Ca apply(K3,Zh Pick&Cu Lg&m=Cu.m;Zc h=Cu.mid;Z4 b=L3 Zr Jl<h)rotate(b+Uf,b+Jl,b+h)Zr m.j>h)rotate(b+h,b+m.j,b+Ty);Bk s.Qc;w.Tk(s,m,Cu.Xp);}Yt drive(K3,RNG&r,Za Wa,Uu Ya h=1+U2(Hs)Zr Wy&&U2(8)<Pa)h=Y0 Hs,Yg[Bi]+1);Pick a;Zx C9=Kj Zr!choose(s,w,h,L4,coins[C9&4095]/Wa,heat/Wa,C9,a))Yb apply(s,w,a)Zr!w.X9)Ym Yq}};Yc refreshValues(Yv){Zb Ul<N;++a){Cj=-1e9;Zb c:X6[a])Cj=Xj Cj,sv(a,c)*Yh V8(a,c)-Ti*Bb[c]);}Ca mirror(K3,Zx Zs){Bp=!Bp;Qp(O,Ta);Qp(V9,K5);Qp(Tb,Tc);Tl(topo.Yl,topo.Qs);Vx Ya l=lo[i];lo[i]=Hs-hi[i];hi[i]=Hs-l;Cn};Qp(res[i],Bb L6;xc[i]=0;Xh<i;j++){Qp(SR[i*N+j],SR[j*N+i]);Qp(Lr[Qb,Lr[j]L6;Qp(tax[Qb,tax[j]L6;Qp(Xb[Qb,Xb[j]L6;Qp(dead[Qb,dead[j]L6;}}Zb t=0;t<Qt;t Bc a Yi;Wh(a,N,-1);Ye Ya Q4[t]Zr v>=0)a[v]=u;}Yd Y4.Ys[u][t]=a[u];}Y4.Cf;Z4 flip=[&](Zp&x){Tl(x.p.Yl,x.p.Qs);x.Qe(0,Hs);};Qp(Ua,Ur)Zr We.Lc){Survival tmp{};tmp.Lc=We.Lc;Wh(tmp.X0,N,-1)Uh a Bc b=We.X0[a]Zr b>=0)tmp.X0[b]=a,tmp.n[b]=We.n[a];}We=tmp;Ve K6.periods Ya Tj Yi;Wh(Tj,N,N)Uh a++){Tj[K6.Qq[a]]=a;K6.Lp[a]=Hs-K6.Lp[a];}copy_n(Tj,N,K6.Qq)Uh a++){K6.known[a][N/64]&=~(Qj(N%64))Yz H0<a;b++Lg&x=K6.known[a][b/64];Z4&y=K6.known[b][a/64]Zr((x>>(b%64))^(y>>(a%64)))&1)x^=Qj(b%64),y^=Qj(a%64);}}}flip(s);flip(Ko);w.W2 s)Qm)Pm[W8=Pm[k]+w.D[k];Z9<Hu;i++)Tl(net.p[i],net.p[i]+N)Y9 lower Yi,upper Yi;Ye Ya a=Ki,b=Qr Yz v:V9[u])a=Xj a,V0+1)Yz U4)b=Y0 b,V0-1);lower[u]=a;upper[u]=b;}Vb local=.47,dis=.65,Xa=.72;Yd Vz v++Hq Xb[Wj>-100. Ya i=Kt,j=V0;Z4 penalty=Xx a,Pg,Zc d Ya Ww=k-(d<k)Vg charge=Za((Yn[k]Bd[d])*Ta[a]-(Yw[k]Cc[d])*O[a])*Xm;Zc Jt=Tu,Xj lower[a]-Ww,Ww-upper[a]));Zd Xa*Vu charge,-.4*B1,2.*B1)+dis*B1*Ch.24*Jt);}Vg fee=Y0 penalty(u,j,i),penalty(v,Be,j));Xb[Wj=sv(Jn*Yh-T1(Jn-.075*Tz-local*(fee+B1*.55*abs(i-j)/N)
;}Jr;J3;}Ze Uc archEvery=32,archLen=5;Ze constexpr Za archStart=.29,archHeat=1.3;Kf arch(K3,RNG&r,Za Wa,Uu Q1=U2(N)Zr Wy&&U2(3)Le)u=Bi Y9 v=L5[U2(32)]Vo;if(U2(3)Le&&nr[u]){v=u;u=T4[U2(Y0 nr[v],5))]Ws b=Kt+1,c=V0 Zr b+2>c)Lw l=Y0 b,1+U2(archLen)),q=Y0 N-c,1+U2(archLen)Lu U2(2))l=Ur[u]Zr U2(2))q=Ua[v]Y9 a=b-l,d=c+q;if(a<0||d>N)Lw lo0=Xj{b+1,Ki-4,Vv-5}),hi0=Y0{c-1,Qr+6,Vn+5}Lu hi0<lo0)Yb ll L=Uv,R=Yn[d]Bd[c],P=Uz,Q=Yw[d]Cc[c]Y9 Ue[d-1],i=a?Z3[a-1]:N,j=d==N?N:Z3[d],f=Z3[b],t=Z3[c-1];Zx Ct=Zl[i][f]+Zl[t][j]+Zl[Wj;Zx sub=Zl[i][x]+Zl[u][f]+Zl[t][v]+Zl[y][j]Vg temp=archHeat/Wa;Za Z1=0;Pivot::Pick Cu;Zb h=lo0;h<=hi0;h Bc k=Z3[h-1],z=Z3[h];Zx A=Ct+Zl[k][x]+Zl[y][z],B0=sub+Zl[k][z];Ui m;T5=b;m.j=c;Ud=d-1;Ji=Zc(A&Xl-Zc(B0&Xl;Jk=Zc(A Jq-Zc(B0 Jq;Kq=(Yn[h]Bd[b])*P-(Yw[h]Cc[b])*L+(Yw[c]Cc[h])*R-(Yn[c]Bd[h])*Q;Za Hc=coins[Kj&4095]*temp;Za raw=Ji*Yh*Kn-Jk*2.e-6-Kq*Zz*Xm+Hc;if(raw+Zy*w.Vt(m)<=Z1)Zf Ui p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;Z4 no=[]Wq{Yb}Y9 X1=Ps,p,w.Vt(p),no)Zr X1==w.X7 Xu Xf=Ps,p2,w.Vt(p2),no)Zr Xf==w.X7 Uk Xp=Um,1,Zz)+Hc-Zy*(X1+Xf)Zr Xp<=Z1||!Y2,p)||!Y2,p2))Zf Z1=Xp;Cu={m,h,X1+Xf,Xp,Xp};Ve!Cu.mid)Yb Pivot::apply(s,w,Cu)Zr!w.X9)Ym Yq}Yr Drift{Ka lag[32]Yi;Zc at=Tx ema=Ci observe(Yv,Zc n,Za goal,Zc Kw,Za Tp,Za Ja Ya different=0,index=at++%n;Vx Q1=Ux],v=Uo(Be);different+=lag[index][u]!=v;lag[index][u]=v;Ve at<=n)Zd 1.;Za B4=(different+.05*N)/(Kw+.05*N)Vg ref=(N*(1.-exp(-Tp*8192*n*.46/N))+.05*N)/(goal+.05*N)Vg rel=Vu B4/ref,.35,2.5)Zr ema<0)ema=rel;ema+=.17*(rel-ema);Zd pow(ema,Ja);}}drift;Yc anneal(Zk,X8,Ho,Za heat=V4,Za mu0=Bo Y6 heat>.5&&N>=50)Ha(V2 s.G));Vb curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;V6 mode=1,Yy=4,Pa=6;Vb factor=2.09,initprice=0.71,pEnd=0.747;scan=2;term=.6;Za qq=1./Tg;Ju=29000/(qq*100+.002);U5){xc[i]=0;Xh<N;++j)Lr[Qb=Zc(Ju*(qq*sv(i,j)-T1(i,j)));}Ju*=Xm;Vb live=0.874,kept=1.4,rho=.27,K8=.05;Za ema=-1;Zc hist Yi;Vx)hist[Ux]]=Uo(Be);V6 chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Za&d:Bz W4 u=(Zu(1048576)+.5)/1048576.;d=-log(-log(u));}weightR=.9;limitR=.5;pruneR=.7;B1=Uw;layers=7;recovery=2.18;nextK=30;stepK=5;Tm=.34;Vb grantW=0.76,gateW=1,radiusW=1.5;V6 freq=8;caution=.6;B2=17;Vb lose=2.52;invK=stepK;if(invK&&N>=50)Uy Vg Xq=0;Vb ramp=lose*1.875,pivot=.018;V6 liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Z9<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP=5;conf=1.5;Jb=.06;rent=.05;Zh Yt adapt=N>=20,Xr=heat>0.5;if(Xr){Qt=Y4.slot=0;Wh(Ua,N,1);Wh(Ur,N,1);}Za Vi=0.001+38.0*Y0 0.01,Yh)Vg T0=adapt?Vi*(Xr?0.38:0.135):heat*Pb(s,Vd,1)Vg Tend=adapt?Vi*0.055:T0*1e-4;Za Wa=V4/T0,adj=Bo;long X0=Tx Xy=Zo,invDur=V4/Xj 1e-9,Z0-Xy);Ym long U0=0,Va=0;Zn H8;Zp peak;Za Hf=-Z8;Zc arcs=0 Zi Zh Z4&Qo:K5)arcs+=Zc(Qo Yk);Zh Zx Zs=N<50?0u:(4*arcs<N?6:13);V6 fq=15-mode;if(Zs)initQ(Zs);Yt Ld=Hv&&Lh<=B;if(Ld){Wh(H8.Wc,N,4);H8.W2 s);H8.Wb=Hn Yd if(Ki||Qr!=Hs)H8.Wb=Zt}Za control=V4;Zc Wo=0;Vb extra=(Hv)?initialExtraPrice(s):Bo;Za Zy=Bo,Zz=V4;Z4 Tq=[&](){Ld=false Zr!W7)Zd;Z4 p=Q8(Z3)Zr X4(p)&&V3<=B)s.W2 p);Y1 s=Ko;W7=0;Ym}Vg nextMerge=.625;Za reflect=.45;Za burden=0,Hb=0;constexpr Za sens=.92,goalTune=1.1,startLag=.28;Uc tau=15;Ze Pivot dual;RNG pivotRng(Vd.s^0xabb195c18ULL)Zi;;Va++Y6(Va&255)Le W4 t=Zo;tick=1+B2+Zc(Va>>10)Zr t>Z0)Xg Za Vy=(t-Xy)*invDur;Za Uj=Vy;if(Zs W4 Tf=Vy+.36*Vy*(1-Vy)Zr Ld&&!Cx)){burden+=.14*(W7/Za(N)-burden)Vg relative=burden/(.002+2.3*exp(-8*Tf))Vg lead=Vu.044*log(.2+relative
),-.05,.1);Hb+=.09*(lead-Hb);}Uj=Vu Tf+Hb*Ch(1-Vy)*6),Vy,1.);}Xq=Uj;if(Ld&&Uj>=reflect&&Uj<.956&&!(Va&16383)){reflect+=.25;mirror(s,H8,Zs);Hf=-1e20;Z4 invert=[](Z4 Qo Ya Qq Yi;Wh(Qq,N,-1);Vx)if(Qo[i]>=0)Qq[Qo[i]]=i;copy_n(Qq,N,Qo);};invert(hist);Yj<Y0 tau,drift.at);k++)invert(drift.lag[k]);Ve Ld&&Uj>=archStart&&!(Va&(archEvery-1)))Xh<Xj 1,256/archEvery);j++)U0+=arch(s,H8,Vd,Wa,L4)Zr Ld&&dual.mode&&Uj>=dual.Xy&&Uj<.982&&!(Va&(dual.every-1))&&dual.drive(s,H8,pivotRng,Wa,L4))++U0;if(Hv&&Uj>=.08+We.Lc*.15)We.Tk(s)Zr Hv&&!(Va&16383))K6.observe(s,Uj)Zr Hv Y6!Hu&&Uj>=net.Ys){Ha(Yh);Jr;}net.save(s,Uj);Ve Hv&&Uj>=nextMerge&&Uj<.975&&!Ug){nextMerge+=.085;Zp b=Ko;Za f=U9;net.solve(b,Z0,Tu,Hu-960)Lu U9>f+Wk&&U9-s.F()+Zy*W7>(Zz-1)*(Ko.Xa-Lh)*Xm){s=Ko;if(Ld){W7=0;H8.W2 s);}}Ve N>=20&&(Va&16383)Le Y6!Va||(Va&Vh==0)J3;Ve Zs Y6 Cx)Le)updateCoalitions(s,Vd)Zr Xr&&(Va&4095)Le W4 f=s.F(Lu f>Hf){peak=s;Hf=f;Ve(Va&Vh==0){Y4.save(peak);Hf=-Z8;}Ve(Va&511)Le Q1=Jj Va>>8)%N);rerank(s,u);rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,Zs);fillQ((u+1)%N,Zs);Ve Xr)Zz=V4+initprice*extra*Xj Bo,V4-Uj/pEnd);Vf mu0>Bo)Zz=V4+mu0*Xj Bo,V4-1.2*Uj);Ve Ld W4 u=Uj/stopsoft;if(u>=V4)Tq();Y1{if(Va&&!W7)++Wo;if(Va&&Cx)Le){control=Vu control*exp(.10*(CH*.18-Wo/32.0)),.04,4.0);Wo=0 Zr!H8.Wb&&(Va Vo)Le)H8.adjust(s);}Zy=Vi*.075*.25*control*pow(2.0/.075,u*u)*Vu 1.+Hb*9,.66,1.75);}Ve adapt&&Va&&Cx)Le W4 rate=(U0-X0)/8192.0;Za decay=Zs&&Xr?fade:0.01;Za Tp=factor*(Zs?1.2:V4)*(Xr?0.019:0.003)*pow(decay,Uj*(1+curve*(1-Uj))*cooldown)Y9 changes=0;Vx Ya&h=hist[Ux]],v=Uo(Be);changes+=h!=v;h=v;}Za goal=N*(1-exp(-kept*Tp*8192/N))Vg B4=changes/(goal+.02)Zr Hv){B4*=K6.response;if(Uj>=startLag)B4*=goalTune*drift.observe(s,tau,goal,changes,Tp,sens);Ve ema<0)ema=B4;ema+=(B4-ema)*rho;Za step=Vu-K8*log(.025+live*ema+(1-live)*rate/(Tp+1e-6)),-.06,.06);adj=Vu adj+step,-1.8,V4);X0=U0;}Wa=V4/(T0*pow(Tend/T0,Uj)*exp(adj));}Ls=recovery/Wa;Ui m;Za Wn=-Pl(Zs&&Va%GRate==0 Y6!heatBath(J1,Wa,Zz,Ld?Zy:0,Wn))Zf}Vf Zs&&(Vd.s>>60)<(Zx)mode Y6!((Vd.s&7)?braid(J1,Yy,Pa):four(J1,Yy,Pa)))Zf}Vf Zs&&Jj Vd.s>>60))<mode+fq Y6 Wq(Vd.s>>48&15)<chance Y6!fan(J1,Wa,L4*Y0 10,W7),Wn))Zf}Vf!quick(J1))Zf}Vf!propose(J1,Zs)Uk d=Um,1,Zz)Zr Ld Ya Tj=H8.Vt(m)Vg Jv=H7;Z4 rescue=[&]Lf bump Y6 Xw||Xq<pivot)Zd;Za grant=Jv*(lose+Xq*Xq*ramp)Zr Xq>=Tm+.01&&d+grant<=bump&&Jj Vd.s>>34)&15)<freq Y6 d+grant+radiusW*B1<=bump)Zd;Z4 loss=[&]Y3{if(a<0||b>=N)Zd 0.;Zc Ue[b]Lk;Zd res[x]+Bb[y]-Cl+(e Jq*Kx;}Vg opt=Xj{loss(Uf-1,Jl),loss(Ud,Uf),loss(Jl-1,Ty)});grant=gateW*grant+grantW*opt;Ve d+grant>bump&&Y2,m)){Qf=Xq>=Tm?layers:Pj(Lt(s,H8,m,d+Jv,L4,Qf)){++U0 Zr!W7)Ym}}}Zr d+Jv+Zy*Tj<=0){rescue(0);Zf}Z4 Wd=Xx x){Zd d+Jv<=Zy*x;}Y9 Xp=H8.Vl(s,m,Tj,Wd)Zr Xp==Zn::X7||Wd(Xp)Y6!Xw&&Xq>=pivot Ya z0=Z3[Uf],z1=Z3[Jl]Y9 pay=H8.Wb?0:H8.Xb[Uf]*H8.Xc(z0,Uf+Ty-Jl)+H8.Xb[Jl]*H8.Xc(z1,Uf);rescue(Zy*(pay-Tj));}Zf Ve!(Xw==2?fourPrec(W9:Xw?K9(W9:Y2,m))Y6!Xw&&Zc(Vd.s>>50&15)<liftR&&lift(s,m,H8,Jv,L4,Vd)){U0++Zr!W7)Ym}Zf Ve!Xw)turn(s,H8,m,Xp);Y1{Vp;H8.Tk(s,m,Xp);}}Y1{if(d<0&&d+(H7)<=0 T3!Jc(W9)Zf Vp;}U0++Zr!W7&&(d>0||Ld||Zz!=V4)&&Lh<=B)Ym}Tq();Ym Wy=0;}Ze uint16_t Kb Cd;Vk Vm=0;Yc buildNetEdges(Y6!Hu){Vm=0;Zd;}U5)memset(Kb[i],0,sizeof(uint16_t)*N)Yz r=0;r<Hu;++r){Zh X5*Qo=net.p[r];Yj+1<Hw)Kb[Qo[k]][Qo[W8]++;}Vm=Hu;}Lv Kc Y3{if(a<0||b<0||a>=N||b>=N||!Vm)Zd Bo;Zd Y0 V4,Za(Kb[a][b])/Vm);}Yr Band{using U64=Zv;Yr Kp{U64 a,b;Kp operator&(Kp x)Kh{a&x.a,b&x.b};}Kp operator|(Kp x
)Kh{a|x.a,b|x.b};}Yp mark(Pg){Pt|=Qj(k&63);}Yp del(Pg){Pt&=~(Qj(k&63))Ws W0()Kh a?Xn(a):64+Xn(b)Ws pop(Y6 a Ya i=Xn(a);a&=a-1;Zd i Ws i=Xn(b)+64;b&=b-1;Zd i;}Yt has(Pg)Kh(Pt>>(k&63))&1 Ws Yu()Kh B5(a)+B5(b);}operator Yt()Kh a||b;}};Ze Kp Y7(Zc i){Zd{i<64?(Qj i)-1:Hp,i<=64?0ULL:(Qj(i-64))-1};}Ze Uc M=128,H=1<<16,W=1024,K=24;Yr Job{Zc at,to,early,late,Jd,X0,Wv,Z0;ll o,p;Kp V9,pref;Pk Line{Kp rem,due;Zc tm,X0;Zx hash;Za Xo;Pk Ed{Za raw,f;Zx code;Zc src;Ka Kd;Pk Back{Ka father,Kd;}Y9 Yy=244,degree=15,Jw=112,cap=6;Za Qg=1.;Za fee=0.188,noise=.044,alpha0=.24,disp=.12;Zc cutbin[W*(K+8)]Vg margin=.11,bins=126;Za noise0[4096]Vg wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Yi={}Y9 tries=5,land=2;Za breadth=1.04,capRange=.6,wide=1.4;Hz>select(Cg Ya n=Y0{N,126,Jw/2+Zu(Jw)}Lu Ql>=chance Ya Xy=Zu(N-n+1)Zr Zu(5)Le)Xy=Zu(2)?0:N-n;Wh(brk,N,1);Zd{Xy,Xy+n}Ws Yu=Y0 land,(n+10)/11)Vg Hg=Uw,cash Yi,Qy Yi;Zc Ky Yi,Pd[2]Y9 X1=N,Xf Q5 i=1;i<N;i Bc a=Pr,b=Ux]Vg ev=sv(Qu*Yh-T1(Qu;cash[i]=(ev-grip*(res[a]+Bb[b]))/Hg+mix*(Vm?Kc(Qu:We.strength(Qu);Ky[i-1]=i;}cash[0]=.5;Za g=1.e6;Zc W0=Zu(N),Xv=Zu(N)Yz r=0;r<tries;r Bc i=1+Zu(Hs),a=Pr Y9 num=Y0 J8[a],14)Zr!num Xu u=X6[a][Zu(num)]Y9 j=Kt Zr!j||abs(j-i)<n/6||abs(j-i)>capRange*N Uk b=cash[i]+cash[j]+(res[a]+Bb[u]-sv(a,u)*Yh+T1(a,u))/Hg;if(b<g)W0=i,Xv=j,g=b;}Pd[0]=W0;Pd[1]=Xv;Za fuzz=wobble*(.5+Ql)Vg w=wide*Y0 N,Xj n,Zc(n*(1+Ql))))Yz i=1;i<N;++i Ya d=N;Xh<Yu;j++)d=Y0 d,abs(i-Pd[j]))Vg z=(d*Yu-.42*n)/w;Za near=z;Qy[i]=near+breadth*cash[i]-fuzz*Bz[Vc Vo];brk[i-1]=0;}J9(Ky,Ky+n-1,Ky+Hs,[&]Y3{Zd Qy[a]<Qy[b];});Yj<n-1;k Bc i=Ky[k];X1=Y0 i,X1);Xf=Xj i,Xf);brk[i-1]=1;}X1=Tu,X1-1);Xf=Y0 N,Xf+1)Zr X1<n/6)X1=Pj(N-Xf<n/6)Xf=N;Zd{X1,Xf}Ws Hh=0,tab[H]={},loc[H],own Yi,Jf[M],Us;Zx Wm[M]Vg Xo[M][M],share[M],Jb[M],V5,Hg;ll po[M],pp[M]Y9 pi[M];Job Kd[M];Ed C8[W*(K+8)];Line Xz[W],after[W];Back route[M][W];Band(){RNG gen(212733)Zi Z4&x:Wm)x=gen.Ys();}Za w Y3 Zh{Zj e=Zl[a][b];Zd(e&Xl*V5-(e Jq*Kx;}Yp prepare(Cg,Zc l,Zc r,Yt Ba){Hg=Uw;V5=Yh*Kn;Zc m=0;Wh(own,N,-1)Yz i=l;i<r;Ya j=Be;Y5 j<r&&!brk[j-1])++j;Job&z=Kd[m++];z.at=i;z.to=j;i=j;}Us=m;if(Ba)Tl(Kd,Kd+m);po[0]=pp[0]=pi[0]=0;Z9<m;i++Lg&z=Kd[i]Y9 a=z.at,b=z.to;Zc low=0,Hf=N;Wr Q1=X3;own[u]=i;low=Xj low,Ki-k+a);Hf=Y0 Hf,Qr-k+a);}z.Wv=b-a;z.early=Ba?r-Hf-z.Wv:low-l;z.late=Ba?r-low-z.Wv:Hf-l;z.o=Uv;z.p=Uz Zr Ba)Qp(z.o,z.p);z.Jd=Z3[Ba?b-1:a];z.X0=Z3[Ba?a:b-1];po[Be]=po[i]+z.o;pp[Be]=pp[i]+z.p;pi[Be]=pi[i]+z.Wv;Jf[i]=i;}sort(Jf,Jf+m,L7){Zd Kd[i].late<Kd[j].late;});Z9<m;i++)Kd[Jf[i]].Z0=i;Zc Vt=l?Z3[l-1]:N,Ys=r<N?Z3[r]:N;Kd[m].X0=Ba?Ys:Vt;Kd[m].Jd=Ba?Vt:Ys;Z4 arc=[&]Y3{Zd Ba?w(b,a):w(Qu;}Yz Ul<=m;a++Q1=Kd[a].X0,b=a==m?0:a+1,v=Kd[b].Jd;Za z=arc(Jn;Jb[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(Ba?Bb[u]-res[v]:res[u]-Bb[v]))+alpha0*(Ba?Bb[u]:res[u]));}Z9<=m;i++){Job&d=Kd[i];d.pref={};d.V9={}Zr i<m)Ub=d.at;k<d.to;k++Hm=X3 Yz a:(Ba?K5[v]:V1)Hq own[a]>=0&&own[a]!=i)d.V9.mark(own[a]);}Za Qn[K]Y9 nn=0,ind[K]Y9 k=i==m?0:Be;Xh<=m;j++W4 Vl=arc(d.X0,Kd[j].Jd)-Jb[j]+share[j?j-1:m]-share[i];Xo[Qb=Vl/Hg;if(Vm&&j!=m&&j!=i&&j!=k W4 ns=Ba?Kc(Kd[j].Jd,d.X0):Kc(d.X0,Kd[j].Jd)Zr ns>0.01)Vl+=0.12*Hg*ns;Ve j==m||j==i||j==k Uk z=Vl-disp*Hg*(.014*abs(pi[k]-pi[j])+.2*Y0 4,Xj{0,Kd[j].early-pi[k],pi[k]-Kd[j].late}))Lu nn==degree&&Qn[nn-1]>=z Xu t=Y0 nn,degree-1);Y5 t&&Qn[Pq<z)Qn[t]=Qn[Pq,ind[t]=ind[Pq,--t;Qn[t]=z;ind[t]=j;nn=Y0 nn+1,degree);}Xh<nn;j++)d.pref.mark(ind[j]);}}Yp scan(Zk,X8,Zc l,Zc r,Yt Ba,Za To){prepare(s,
Vd,l,r,Ba)Y9 m=Us;Line*x=Xz,*y=after;x[0]={Y7(m),Y7(m),0,m,0,0}Y9 n=1,Z1=-1,ix=Tx Hf=1.e-12,low=-1.;Zc owner=0,id0=Ci ev=fee*Hg*(.4+1.2*Ql),eta=noise*Hg*1.7*Ql Vg inv=Qg*Xm/Hg;ev/=Hg;eta/=Hg;Z9<4096;i++)noise0[i]=eta*Bz[Vc Vo];Yj<m&&n;k++Px Zc num=0;Hh++Y9 Pe[256]={}Vg floor=low-margin;Kp suffix={~Y7(k+1).a&Y7(m).a,~Y7(k+1).b&Y7(m).b}Yz j=0;j<n;j++Lg&t=x[j];Kp a=t.rem;Zc w=Jf[t.due.W0()],expires=Kd[w].late,at=t.tm;if(expires<at Xu v=t.X0;Kp heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Y9 gaps=heads.Yu();Kp Kz=(heads|Kd[v].pref)&a;Zc Bv=heads.W0(Lu Bv+1<m&&a.has(Bv+1))Kz.mark(Bv+1)Zr expires==at)Kz={},Kz.mark(w);Y5 Kz Ya i=Kz.pop();Z4&z=Kd[i]Zr z.early>at||z.late<at||(i!=w&&expires<at+z.Wv)||(z.V9&a)Xu g=gaps+Zc(i&&a.has(i-1))+Zc(a.has(Be))-Pl(g>cap)Zf ll C=Pj(i!=Bv){Kp b=a&Y7(i);Y5 b Q1=b.W0()Y9 e;if(u<64){U64 U8=(~b.a)&(Hp<<u)Zr U8){e=Xn(U8);b.a&=(Hp<<e)L1{e=64;b.a=0;}}Y1{U64 U8=(~b.b)&(Hp<<(u-64));e=64+Xn(U8);b.b&=(Hp<<(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Za d=t.Xo+Xo[v][i]-C*inv;Kp tail=a;tail.del(i)Zr tail.a==suffix.a&&tail.b==suffix.b W4 Xa=d+Xo[i][W8 Zr Xa>Hf)Hf=Xa,Z1=k,owner=j,id0=i;}Zx h=t.hash^Wm[i]Y9 b=(h+Wm[i]*13585u)H9;Za fit=d-ev*g+noise0[Vc&4095]Zr fit<floor&&n>Yy/2&&h!=0 Xu e;if(tab[b]==Hh&&C8[loc[b]].code==h&&C8[loc[b]].Kd==i){e=loc[b]Zr d<=C8[e].raw)Zf Pe[cutbin[e]]--L1 tab[b]=Hh,loc[b]=e=num++Y9 bin=84+Zc(Vu(fit-low)*bins,-84.,171.));Pe[bin]++;cutbin[e]=bin;C8[e]={d,fit,h,j,(Ka)i};}}Zc cap=Yy,Hi=255;Y5 Hi>0&&cap>Pe[Hi])cap-=Pe[Hi--]Zr num>=Yy)low+=(Hi-84)/bins;Y1 low=Xj-2.5,low-.2);n Q5 Ul<num&&n<Yy;a Bc b=cutbin[a]Zr b<Hi||(b==Hi&&--cap<0)Xu j=n++;Z4&c=C8[a]Y9 i=c.Kd;Z4&z=Kd[i];Z4&t=y[j];t=x[c.src];route[k][j]={(Ka)c.src,(Ka)i};t.Xo=c.raw;t.rem.del(i);t.due.del(z.Z0);t.tm+=z.Wv;t.X0=i;t.hash=c.code;}Qp(x,y);Ve Z1>=0 Ya ids[M];ids[Z1]=id0;ix=owner;Ub=Z1-1;k>=0;k--Lg z=route[k][ix];ids[k]=z.Kd;ix=z.father;}Z4 p=Z3;Zc a=Ba?r-pi[Z1+1]:l;Yj<=Z1;k++Lg&z=Kd[ids[Ba?Z1-k:k]]Yz j=z.at;j<z.to;j++)p[a++]=Z3[j];Ve!X4(p))Zd;if(V3>B)Qg=Y0 32.,Qg*1.35);Y1{Qg=Xj 1.,Qg*.91)Zr scoreF(p)>s.F()+1.e-12)s.W2 p),Ym}}}Yp apply(Zk,X8,Za To){Y5 Zo<To Lg[l,r]=select(s,Vd)Y9 a=r-l;scan(s,Vd,l,l+a,Zu(2),To);}}};Yc polish(Zk,Ho){Z7>firstSucc(N),lastPred(N);Yt Hj=Hn Y5 Hj Bf){Hj=Zt Zb Ul<N Bf;a++)Zb Wv=1;Wv<=4;Wv++)Zb dir=0;dir<2;dir++)Zb d=1;d<N;d++){Ui m;Xw=Pj(dir==0){T5=a+Wv;Ud=Jl+d-1 L1{Jl=a;Ud=a+Wv-1;Uf=a-d;Ve Uf<0||Ud>=N||Jl>Ud)Xg Wt Zr Um,1)>Wk&&Jc(W9){Vp;Hj=Hn}Ve Zo>=Z0)Xg U5 Ya fs=N,lp=-1;Cb:K5[Ux]])fs=Y0 fs,V0)Yz u:V9[Ux]])lp=Xj lp,Kt);firstSucc[i]=fs;lastPred[i]=lp;}Zb Ul+2<N Bf;++a Ya x=Z3[a],cMax=Y0{Hs,hi[x],firstSucc[a]-1})Yz c=a+2;c<=cMax;++c Ya y=Z3[c]Zr lo[y]>a||lastPred[c]>=a)Zf Ui m{};Xw=1;T5=-1;Ud=c;deltaSwap(W9 Zr Um,1)>Wk&&Th(W9){Vp;Hj=Hn Xg}}}}Ym}Yc considerRoute(Zp&Qh,Q2&Wl){Zp Qi;Qi.W2 Wl);Yt improves=Qh.Xa>B?Qi.Xa<Qh.Xa:Qi.Xa<=B&&Qi.F()>Qh.F()+Wk;if(improves&&X4(Wl)){Qh=Lz(Qi);Yx(Qh);}Ca mergeChains(Zk,X8,Zc X1,Zc Xf,Za Hk){Yr Chain{Z7>jobs,required;Zg<ll>Wf{0};}Ut[2];Z7>color(N,-1),Qn(N,0)Y9 X2=0;V6 run=1+Zu(6)Yz k=X1;k<Xf;Ya To=Y0 Xf,k+1+Zu(run))Zi;k<To;++k Hm=X3;Chain&c=Ut[X2];color[v]=X2;c Qk.K2;Qn[v]=Zc(c Qk Yk);c.Wf.Zm c.Wf.Hr+Ks);}X2^=1;Ve T6.Xe)Zd;Zb d=0;d<2;++d)Cb:Ut[d]Qk Ya need Q5 u:V1)if(color[u]==1-d)need=Xj need,Qn[u]);Ut[d].required.Zm need);}V6 n0=Ut[0]Qk Yk,n1=T6 Yk,Tr=2*(n1+1);Vb Xk=-1e100;Ly>dp((n0+1)*Tr,Xk);Zg<Zx char>Qz(dp Yk,0);V6 Vt=Uo(X1-1),after=Uo(Xf);Vb gainWeight=V2 s.G);Z4 arc=Xx u,Qa
gainWeight*sv(Jn V8(Jn;};dp[0]=dp[1]=0;Z9<=n0;++i)Xh<=n1;++j Ya Wg=i*Tr+2*j,k=X1+i+j;if(dp[Wg]==Xk&&dp[Wg+1]==Xk Xu prev0=i?Ut[0]Qk[i-1]:Vt,prev1=j?T6[j-1]:Vt;ll Lm=L0+Yn[X1]+Ut[0].Wf[i]+Ut[1].Wf[j]Yz d=0;d<2;++d Ya h=d?j:i,other=d?i:j;Zh Chain&c=Ut[d]Zr h==Zc(c Qk Yk)||c.required[h]>other Xu v=c Qk[h]Zr k<Vv||k>Vn Uk f0=dp[Wg]+arc(prev0,v),f1=dp[Wg+1]+arc(prev1,v)Y9 dest=d?Wg+3:Wg+Tr;dp[Lx=Xj f0,f1)-Hk*Za(Lm*Vw)/B;Qz[Lx=f1>f0;}}Zc i=n0,j=n1,off=i*Tr+2*j;Zc d=dp[off+1]+arc(T6.Hr,after)>dp[off]+arc(Ut[0]Qk.Hr,after);Z7>p=Z3;Ub=Xf-1;k>=X1;--k Ya Qq=Qz[i*Tr+2*j+d];Kr=d?T6[--j]:Ut[0]Qk[--i];d=Qq;}Up;Ca Hl(Zk,X8,Zc Yy,Zc maxRun,Za Hk,Ho){Yr Unit{Zc B6,end,B7,latest;ll Wf,Zz;};Zg<Unit>Us;Z7>owner(N)Uh Ya b=Y0 N,a+1+Zu(maxRun));Unit u{a,b,0,N,Uv,Uz}Yz h=a;h<b;++h Hm=Z3[h];owner[v]=Us Yk;u.B7=Xj u.B7,Vv-(h-a));u.latest=Y0 u.latest,Vn-(h-a));}Us.Zm u);a=b;}V6 n=Us Yk;Yy=Y0 Yy,n);V6 masks=1<<(Yy-1),Jw=2*Yy,Wz=masks*Jw;Vb Xk=-1e100;Z7>needed(n*Yy,0)Yz Xz=0;Xz<n;++Xz)Zb t=0;t<Yy&&Xz+t<n;++t){Zh Unit&u=Us[Xz+t]Yz h=u.B6;h<u.end;++h)Zb p:V9[Z3[h]]Ya idx=owner[p]Zr idx>=Xz&&idx!=Xz+t)needed[Xz*Yy+t]|=1<<(idx-Xz);}}Vb V5=V2 s.G);Ly>link(n*(4*Yy+1))Yz Ul<n;++a)Zb b=Tu,a-2*Yy);b<Y0 n,a+2*Yy+1);++b Ya x=Z3[Us[a].end-1],y=Z3[Us[b].B6];link[a*(4*Yy+1)+2*Yy+b-a]=V5*sv(x,y)V8(x,y);}Ly>dp(Wz,Xk),Ys(Wz);Zg<Zx Ka>back((n+1)*Wz);Z7>Yu(masks),advance(1<<Yy)Ck<masks;++m)Yu[m]=Yu[m>>1]+(m&1)Ck<(1<<Yy);++m)advance[m]=(m&1)?1+advance[m>>1]:0;dp[Yy-1]Q5 Jg=0;Jg<n;++Jg Y6(Jg&7)Le&&J2;fill(Ys.Yl,Ys.Qs,Xk)Yz m=0;m<masks;++m Ya Xz=Jg-Yu[m]Zr Xz<0||Xz>=n Xu Jh=m<<Pl(n-Xz<Yy&&(Jh>>(n-Xz))Xu Ww=Us[Xz].B6;ll Lm=L0+Yn[Ww]Yz U8=Jh;U8;U8&=U8-1){Zh Z4&u=Us[Xz+Xs(U8)];Ww+=u.end-u.B6;Lm+=u.Wf Ws Jx=((1<<Y0 Yy,n-Xz))-1)&~Jh Zi;Jx;Jx&=Jx-1 Ya t=Xs(Jx),b=Xz+t Zr(needed[Xz*Yy+t]&~Jh)||Ww<Us[b].B7||Ww>Us[b].latest Xu combined=Jh|(1<<t),Je=advance[combined],dest=(combined>>(Je+1))*Jw+Yy+t-Je;Za Z1=Xk;Zc Jb Q5 z=0;z<Jw;++z W4 Qy=dp[m*Jw+z]Zr Qy==Xk Xu a=Xz+z-Yy;if(a>=0)Qy+=link[a*(4*Yy+1)+2*Yy+b-a]Zr Qy>Z1){Z1=Qy;Jb=m*Jw+z;}Ve Z1==Xk)Zf Z1-=Hk*Za(Lm*Us[b].Zz)/B;if(Z1>Ys[Lx){Ys[Lx=Z1;back[(Jg+1)*Wz+Lx=Jb;}}}dp.Qp(Ys)Ws z=max_element(dp.Yl,dp.Yl+Jw)-dp.Yl Zr dp[z]==Xk)Zd;Z7>p(N)Y9 end=N;Zb Jg=n;Jg>0;--Jg Ya Xz=Jg-Yu[z/Jw],idx=Xz+z%Jw-Yy;Zh Z4&u=Us[idx];end-=u.end-u.B6;Bw(L3+u.B6,L3+u.end,p.Yl+end);z=back[Jg*Wz+z];}Up;Ca exactBudget(Zk Y6 N>18||Lh<=B)Zd;T9,L0),Z1(W1,B+1);Zg<Zx char>Qz(W1);Z7>need(N,0)Jm)Zb p:V1)Jo|=1<<p;Z1[0]Q5 Vq=0;Vq<W1;++Vq Y6 Vq)Lm[Vq]=Lm[Vq&(Vq-1)]+O[Xs(Vq)]Zr Z1[Vq]>B Xu Ww=Q0(Vq)Yz X1=(W1-1)^Vq;X1;X1&=X1-1 Hm=Xs(X1)Zr(Jo&~Vq)||Ww<Vv||Ww>Vn)Zf ll Xa=Z1[Vq]+Lm[Vq]*Wu Y9 dest=Vq|Bg Zr Xa<Z1[Lx){Z1[Lx=Xa;Qz[Lx=v;}}Ve Z1.Hr<=B){Z7>p(N)Y9 Vq=W1-1;Py=Qz[Vq];Vq^=1<<Kr;}s.W2 p);Ym}Ca exactBitmaskDP(Zk,Ho Y6 N<2||N>15||J2;T9,L0)Ck<W1;++m)Lm[m]=Lm[m&(m-1)]+O[Xs(m)];Z7>need(N,0)C1;Z4 Jp>{Vb NEG=-1e100;Ly>dp(Zq)W1*N,NEG);Zg<uint8_t>par(Zq)W1*N,255)Vg cw=Zz*Xm;Kg Hq!Jo&&Vv==0)dp[Zq)Bg*N+v]=-cw*Lf)(L0*Wu)Ck<W1;++m Y6(m&1023)Le&&J2{}Y9 Ww=Q0(m)Zr Ww>=N)Zf ll c=Lm[m];Vb*Qo=&dp[Zq)m*N]Yz U8=((W1-1)^m);U8;U8&=U8-1 Hm=Xs(U8)Zr(Jo&~m)||Ww<Vv||Ww>Vn Uk costTerm=cw*Lf)(c*Wu),J7=NEG;Zc bestU=-1;Zb ub=m;ub;ub&=ub-1 Q1=Xs(ub)Vg Qy=Qo[u]Zr Qy<=-1e90 Uk nv=Qy+V5*sv(Jn V8(Jn-costTerm;if(nv>J7){J7=nv;bestU=u;}Ve bestU>=0){Zw idx=Zq)(m|Bg)*N+v;if(J7>dp[idx]){dp[idx]=J7;par[idx]=(uint8_t)bestU;}}}}Zc B8=Ci bestVal=NEG;Kg W4 Qy=dp[Zq)(W1-1)*N+v]Zr Qy>bestVal){bestVal=Qy;B8=v;}Ve B8<0)Zd{};Z7>p(N)Y9 m=W1-
1,Qd=B8;Py=Qd;Zc Qq=par[Zq)m*N+Qd];m^=(1<<Qd);Qd=Qq;Pf p;}Vg Zz=V4;Zb iter=0;iter<5 Bf;++iter Cs));Z4 p=Q7=V3;Ll,0.5*(V4+Zz));}}Kf smallSearch(Zk,Ho){Z7>Wl(N),need(N)C1;Zx visits=0;Yt stopped=Zt Z4 dfs=[&](Z4&&self,Pg,Zc Vq,ll Lm,ll Xa,Za g,Za e)->Yp{if((++visits&4095)Le&&Zo>=Z0)stopped=Hn if(stopped||Xa>B)Zd;if(k==N W4 f=logq(g)-Za(Xa)/B-0.002*e;if(f>U9){s.W2 Wl);Ym}Zd;}Kg Hq!(Vq&Bg)&&Vn<k)Zd;Kg Y6(Vq&Bg)||(Jo&~Vq)||Vv>k Xu X0=k?Wl[k-1]:-1;Wl[k]=v;self(self,k+1,Vq|Bg,Lm+Ks,Xa+Vw*Lm+POUT[v]*Ks,g+sv(Po,e+rv(Po);}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;Ca exactWindowDP(Zk,Ho Y6 N<=15||J2;Zg<Z7>>C(N+1);Zg<ll>forcedO(N+1,L0)Y9 maxC=0;Yj<=Hw){Kg Y6 Vn<k)forcedO[k]+=Ks;Vf Vv<k&&Vn>=k)C[k].K2;}maxC=Xj maxC,Wq C[k]Yk)Zr maxC>20)Zd;}Zg<Z7>>bitOf(N+1,Z7>(N,-1));Yj<=Hw)Zb H0<Wq C[k]Yk;++b)Hy[C[k][b]]=b;Z4 Jp>{Yr St{Zj Vq;X5 X0;Za Qy;Zc Qz;};Zg<Zg<pair<X5,X5>>>He(N+1);Zg<Zg<St>>lay(2);lay[0].Zm{0u,-1,Bo,-1});Uc HSIZE=1<<20,MAX_ST=24000;Zg<Zv>hkey(HSIZE,Hp);Z7>hval(HSIZE,-1),Ts;Ts.reserve(16384);Yj<Hw Y6(k&7)Le&&J2{}Y9 B9=0,Jy=-1;Z7>elig;Kg)if(Vv<=k&&Vn>=k){elig.K2 Zr Vn==k Y6 Hy[v]>=0)B9|=1<<Hy[v];Y1 Jy=v;}}Zc szK=Wq C[k]Yk,nextBit[22]Yz H0<szK;++b)nextBit[b]=bitOf[W8[C[k][b]];Yr EI{Zc v,ob,nb;Zj preq;};Zg<EI>einf;Cb:elig){Yt blk=Zt Zj preq Q5 u:V1 Y6 Qr<k Xu bu=Hy[u]Zr bu>=0)preq|=1u<<bu;Y1{blk=Hn Xg}Ve!blk)einf.Zm{v,Hy[v],bitOf[W8[v],preq});}Z4&curL=lay[k&1];Z4&Jz=lay[!(k&1)];Jz.clear()Yz Ww:Ts){hkey[Ww]=Hp;hval[Ww]=-1;}Ts.clear()Yz si=0;si<Wq curL Yk;++si){Zh St&st=curL[si];Zj missM=K1 B9&~st.Vq;Zc nMiss=Q0(missM)+(Jy>=0?1:0)Zr nMiss>1)Zf ll Lm=forcedO[k];Zj mm=st.Vq,proj=0;Y5 mm Ya b=Xs(mm);mm&=mm-1;Lm+=O[C[k][b]]Y9 nb=nextBit[b]Zr nb>=0)proj|=1u<<nb;}for(Zh Z4&ei:einf Hm=ei.v;if(ei.ob>=0&&((st.Vq>>ei.ob)&1u)T3 nMiss==1 Y6 Jy>=0 Y6 v!=Jy)Zf}Vf ei.ob<0||!((missM>>ei.ob)&1u))Zf Ve(ei.preq&~st.Vq)!=0)Zf Zj nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Vg lk=st.X0>=0?(V5*sv(st.Po V8(st.Po):Bo;Za nv=st.Qy+lk-Zz*Za(Lm*Wu)*Xm;Zv Wm=((Zv)nm<<10)|(Zv)(v+1)Y9 h=Jj Wm*0x9e3779b97f4a7c15ULL)>>(64-20));Y5 hkey[h]!=Hp&&hkey[h]!=Wm)h=(h+1)&(HSIZE-1)Zr hkey[h]==Hp){hkey[h]=Wm;hval[h]=Wq Jz Yk;Ts.Zm h);Jz.Zm{nm,(X5)v,nv,si})L1{Zc ix=hval[h]Zr nv>Jz[ix].Qy){Jz[ix].Qy=nv;Jz[ix].Qz=si;}}}Ve Jz.Xe)Zd{}Zr Jz Yk>MAX_ST){J9(Jz.Yl,Jz.Yl+MAX_ST,Jz.Qs,[](Zh St&a,Zh St&b){Zd a.Qy>b.Qy;});Jz.U7(MAX_ST);}He[W8.reserve(Jz Yk)Zi Z4&v:Jz)He[W8.emplace_back(v.X0,v.Qz);}Z4&fin=lay[N&1]Zr fin.Xe)Zd{}Y9 bi Q5 i=1;i<Wq fin Yk;++i)if(fin[i].Qy>fin[bi].Qy)bi=i;Z7>ord(N)Y9 ci=bi;Ub=N;k>=1;--k){ord[k-1]=He[k][ci].W0;ci=He[k][ci].Xv;Pf ord;}Vg Zz=V4;Zb it=0;it<5 Bf;++it Cs));Z4 p=Q7=V3 Vg prevBest=U9;Ll,0.5*(V4+Zz));Vf it>=1&&fabs(U9-prevBest)<Wk)Xg}}Zc main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Vb TL=atof(envs("ROUTE_TL","4.75"));RNG Vd(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);readAll();N Pn;L0=Xt;B=Xt;Qv.U7(N);O.U7(N);Ta.U7(N);POUT.U7(N);Bn=0;Vx){Qv[i]=readReal();O[i]=Xt;Ta[i]=Xt;POUT[i]=Xt;Bn+=Qv[i];C6+=Ta[i]*L0+O[i]*POUT[i];}SR.assign(Zq)N*N,0)P4]=Y0 Ce,100000u)P4]|=Y0 Ce,1000u)<<17;Zc M Pn;K5.W5,{});V9.W5,{})Yz e=0;e<M;e++Q1 Pn-1,v Pn-1;K5[u].K2;V1.Zm u);}lo.U7(N);hi.U7(N);Vx){lo[i]Pn-1;hi[i]Pn-1;}U=Bn+100.0*(Hs);Xm=V4/Lf)B;Ph;Vx)Cn}Vg maxRowS Q5 Ul<N;a++W4 m Q5 H0<N;b++)m=Xj m,sv(Qu);maxRowS+=m;}Tg=Xj V4,Bn+0.7*maxRowS);toll=.15;slotPrices();Ha(V4/Tg);U1;Cy>Q9;Z7>edf=K0[](Zc,Qa Vs(v);}Lu edf.Xe||!X4(edf)){V7 none(N,0);edf.
clear();edfFrom(none,0,&edf);}Pp"edf",edf}Lu N>1)Pp"sidney",Q8(sidneyOrder(Y0 TL*0.14,Zo+0.55)))}Lu N>1)Pp"nn",K0[](Zc X0,Qa X0<0?1e-9*Vs(v):wEdge(Po;})})Vg Qx=Pj(N>1&&N<=600)Pp"cc",Q8(cycleCoverPath(Qx))}Lu N>10)jointSeeds(Q9,Vd,TL*0.13);Zp Qd;Yt have=Zt Za bestSeedF=-Z8;ll Wi=numeric_limits<ll>::Xj)Zi Z4&[name,p]:Q9 Y6!X4(p))Zf ll c=V3 Vg f=scoreF(p);Yt better=!have||(c<=B&&(Wi>B||f>bestSeedF))||(c>B&&Wi>B&&c<Wi)Zr better){Qd.W2 p);have=Hn bestSeedF=f;Wi=c;}Ve!have Y6!X4(edf))Zd 1;Qd.W2 edf);}Yx(Qd);Yt exact=N<=10&&smallSearch(Qd,TL*0.8)Zr N>=2&&!exact){exactBudget(Qd)Zr N<=15)exactBitmaskDP(Bh 0.30,Zo+0.6));Y1 exactWindowDP(Bh 0.25,Zo+0.45)Lu Qd.Xa>B){Hl(Qd,Vd,7,1,1e10,TL*0.2)Yz Js=0;Js<8&&Qd.Xa>B&&Zo<TL*0.18;++Js)mergeChains(Qd,Vd,0,N,1e6)Yz restart=0;Qd.Xa>B&&Zo<TL*0.96;++restart){Zp Tt=Qd;if(restart%3==1){Zh Z4&p=Q9[Zu(Q9 Yk)].Xv;if(X4(p))Tt.W2 p);}budgetPhase(Tt,Vd,Y0 TL*0.96,Zo+TL*0.065)Lu Tt.Xa<Qd.Xa)Qd=Lz(Tt)Zr Qd.Xa>B)Hl(Qd,Vd,7,1+Zu(5),1e10,TL*0.96);}}Yx(Qd);{Zc mobility=0;U5)mobility+=hi[i]-lo[i]Vg cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;anneal(Qd,Vd,TL*(N<50?.962:cutoff),.7);Qd=Ug?Qd:Ko;if(N>=50&&!Ug W4 tm=Zo Zr Hu)net.solve(Bh.945,tm+TL*0.05));buildNetEdges()Vg preBF=U9;Ze Band w;w.apply(Qd,Vd,TL*.98)Zr Hu&&U9>preBF+Wk&&Zo<TL*.990){Qd=Ko;net.solve(Bh.992,Zo+TL*0.015),Tu,Hu-960));}}}Zp s=Ug?Qd:Ko;polish(s,TL*0.994)Zr!Ug&&Zo<TL){s=Ko;polish(s,TL);}}Q2&out=Ug?Qd.p:Ko.p;string buf Qm){buf+=to_string(out[Bp?Hs-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;}
