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
#define Zo WindowPenalty
#define Zp State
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
#define Z1 range
#define Z2 best
#define Z3 s.p
#define Z4 auto
#define Z5 v=0;v<N;
#define Z6 Ze inline
#define Z7 Zg<Zc
#define Z8 numeric_limits<Za>::infinity()
#define Z9 Zb i=0;i
#define Ya ){Zc
#define Yb Ze void
#define Yc Zd Zs
#define Yd Zb u=0;u<N;u++)
#define Ye Zb u=0;u<N;u++
#define Yf s.invQG
#define Yg Zk,Zh Move&m
#define Yh s.pos
#define Yi offerBest(s);
#define Yj .size()
#define Yk [505]
#define Yl begin()
#define Ym Zb k=0;k
#define Yn s.PO
#define Yo Zb u=0;u<N;
#define Yp void
#define Yq precedenceBlock(s
#define Yr offerBest
#define Ys Zd true;
#define Yt struct
#define Yu bool
#define Yv Zh Zk
#define Yw s.PP
#define Yx else if(
#define Yy width
#define Yz ;Zb
#define Y0 min(
#define Y1 ){if(
#define Y2 count
#define Y3 next
#define Y4 (Zc a,Zc b
#define Y5 prefix
#define Y6 while(IN[IP]>='0'&&IN[IP]<=
#define Y7 while(
#define Y8 ;Zc
#define Y9 sizeof(Zc)
#define Xa BEST.p.empty()
#define Xb cost
#define Xc empty()
#define Xd weight
#define Xe distance
#define Xf break;
#define Xg right
#define Xh Ya a=m.a,b=m.b,c
#define Xi max(
#define Xj validOrder
#define Xk recent
#define Xl impossible
#define Xm 524287)
#define Xn INV_B
#define Xo __builtin_ctzll
#define Xp value
#define Xq diff
#define Xr fraction
#define Xs mainPass
#define Xt Zb j=0;j
#define Xu __builtin_ctz
#define Xv readInt()
#define Xw )Zf Zc
#define Xx second
#define Xy m.type
#define Xz start
#define X0 front
#define X1 last
#define X2 left
#define X3 Z3[k]
#define X4 side
#define X5 applyMove(s,m)
#define X6 int16_t
#define X7 preferred
#define X8 forbidden
#define X9 RNG&rng
#define Va total
#define Vb Zh Za
#define Vc rng
#define Vd iters
#define Ve 131071)
#define Vf }if(
#define Vg ;Za
#define Vh scale
#define Vi Ze Za
#define Vj Ze Zc
#define Vk else
#define Vl delta
#define Vm netEdgeTotal
#define Vn hi[v]
#define Vo [&](Zc
#define Vp .001+38*Y0.01,Yf)
#define Vq &65535
#define Vr mask
#define Vs >>17)
#define Vt smithRatio
#define Vu before
#define Vv lo[v]
#define Vw PIN[v]
#define Vx deltaF(s,m
#define Vy Zb Z5
#define Vz Yh[v]
#define V0 Vc.Y3()
#define V1 pred[v]
#define V2 1.0/Xi 1.0,Qsum+
#define V3 )Zf Za
#define V4 m.c
#define V5 fullCost(p)
#define V6 1.0
#define V7 slope
#define V8 Zh Zc
#define V9 m.a
#define Ua Zg<char>
#define Ub -0.002*rv
#define Uc pred
#define Ud Move
#define Ue coalFwd
#define Uf Zb k
#define Ug constexpr Zc
#define Uh x=Z3[a],y=Z3
#define Ui prevDepth
#define Uj Z9<N;i++
#define Uk Yz a=0;a<N;
#define Ul multiplier
#define Um a=0;a
#define Un (IN[IP++]-'0')
#define Uo frac
#define Up clamp(
#define Uq r.Z1
#define Ur considerRoute(s,p)
#define Us dGi;s.Ei+=m.dEi;s.syncGE(
#define Ut coalBwd
#define Uu units
#define Uv chain
#define Uw Za Zy,Za Zx
#define Ux Yn[b]-Yn[a]
#define Uy fill_n
#define Uz s.at
#define U0 Z3[i
#define U1 prepareIncoming()
#define U2 Yw[b]-Yw[a]
#define U3 accepted
#define U4 init(
#define U5 makeCandidates()
#define U6 IN[IP]==
#define U7 v:succ[u]
#define U8 Z9<N;++i
#define U9 Vy v++)if(rem[v]
#define Wa resize
#define Wb bits
#define Wc BEST_F
#define Wd invT
#define We freeAll
#define Wf reject
#define Wg memory0
#define Wh tokens
#define Wi offset
#define Wj bestSeedCost
#define Wk u][v]
#define Wl len
#define Wm 1e-12
#define Wn order
#define Wo key
#define Wp carry
#define Wq feasibleSamples
#define Wr Z6 Yu
#define Ws (Zc)
#define Wt Uf=a;k<b;k++
#define Wu s,m)
#define Wv Vw+O[v]*POUT[v]
#define Ww ;}Zc
#define Wx pos
#define Wy cur
#define Wz depth
#define W0 BADN
#define W1 cells
#define W2 first
#define W3 size
#define W4 >>32)
#define W5 assign(N
#define W6 Zo::Xe
#define W7 k+1]
#define W8 Zc v){Zd
#define W9 Xb+=m.dC;s.Gi+=m.Us)
#define Qa rebuild
#define Qb extension
#define Qc costPrice
#define Qd incumbent
#define Qe candidate
#define Qf 1ULL<<
#define Qg .jobs
#define Qh ){Za
#define Qi Vc.uni()
#define Qj ;Ym<N;k++
#define Qk rank
#define Ql row
#define Qm swap
#define Qn prev
#define Qo hi[u]
#define Qp end()
#define Qq deltaBlock(Wu
#define Qr a,b)
#define Qs memcpy
#define Qt coverBound
#define Qu win
#define Qw val
#define Qx parent
#define Qy __builtin_popcount
#define Qz Ya u
#define Q0 Zh Z7>
#define Q1 ;memmove(p
#define Q2 =0;Zb
#define Q3 cutoff=Xi 0.,ans.Wo-noise)-center
#define Q4 solveLinear(V7,Zy)Zr p.Xc)Xf ll c
#define Q5 repairToward
#define Q6 seeds
#define Q7 alpha
#define Q8 prior
#define Q9 feasibleMove
#define Ja BEST
#define Jb from
#define Jc shift
#define Jd dueOrder
#define Je layer
#define Jf selected
#define Jg m.dGi
#define Jh Zc((
#define Ji m.dEi
#define Jj m.b
#define Jk Xk.Y2
#define Jl Yz Z5++v
#define Jm )Zh{Zd
#define Jn u,v)
#define Jo need[v]
#define Jp solveLinear=[&](Za V7,Za Zy)->Z7
#define Jq >>19)
#define Jr alternatives(s);U5;initQ(Zt);U1
#define Js pass
#define Jt edgeScale
#define Ju coin
#define Jv chainStep
#define Jw span
#define Jx unit
#define Jy available
#define Jz mustFresh
#define J0 nxtL
#define J1 Ya v
#define J2 Y4){Zd
#define J3 )Zf if(
#define J4 Z3.data()
#define J5 s,Vc,m
#define J6 Zn>=Zz)Zd
#define J7 refreshValues(s);refreshBad(s)
#define J8 v=0;Y6'9')v=v*10
#define J9 x=Z3[p1],y=Z3[p2
#define Ka Yg Xh=m.j,d=V4+1
#define Kb bestV
#define Kc PREFN
#define Kd nth_element
#define Ke short
#define Kf netEdgeFreq
#define Kg netStrength
#define Kh job
#define Ki Ze Z7
#define Kj Ze Yu
#define Kk Vy++v
#define Kl net.n
#define Km lo[u]
#define Kn r.Y3()
#define Ko Zi Zw i=0;i
#define Kp ;Zh Zj M=0x1FFFFu;Jg=Jh n1&M)
#define Kq 56&15)<activeP&&na)u=active[(
#define Kr .001
#define Ks stop
#define Kt Mask
#define Ku m.dC
#define Kv p[k]
#define Kw O[v]
#define Kx Yh[u]
#define Ky y==x||y==x+1)Yc
#define Kz changed
#define K0 .000002
#define K1 ranking
#define K2 choices
#define K3 scheduleBy(
#define K4 (Zj)
#define K5 Zm v)
#define K6 Zk,Zo&w
#define K7 Xk.Y3[u][
#define K8 Zy=Y0 1e6,Zy*2.5+0.5);Yx Zy
#define K9 succ
#define Ha flow
#define Hb remCount
#define Hc lambda
#define Hd precedenceSwap
#define He edgePrices
#define Hf credit
#define Hg gain
#define Hh trace
#define Hi high
#define Hj generation
#define Hk minbin
#define Hl improved
#define Hm costWeight
#define Hn frontierSearch
#define Ho true;
#define Hp Za Zz
#define Hq ~0ULL
#define Hr back()
#define Hs N-1
#define Ht template<class
#define Hu Xs&&Zt
#define Hv Qu.Va
#define Hw N;++k
#define Hx crossed[u]
#define Hy bitOf[k]
#define Hz pair<Zc,Zc
#define H0 b=0;b
#define H1 temp+(b-a)
#define H2 Ya p1=V9,p2=V4
#define H3 Ud m Zr!propose(J5)V3 d=Vx
#define H4 Za)Gi*0.001;E=(Za)Ei*0.001
#define H5 ;Ji=Jh n1 Vs+(n2 Vs+(n3 Vs
#define H6 Ji+=Jh t Vs+(z Vs)-Jh l Vs
#define H7 Wp>=0?Wp:coins[V0&4095]/Wd
#define H8 )if(
#define H9 (branch?Xx:Z2)
#define La Zh Yg Xh=V4,lenA=b-a,lenB
#define Lb seen
#define Lc feasibleBlock
#define Ld ==0
#define Le (Za
#define Lf >>16
#define Lg ){Z4
#define Lh s.Xb
#define Li ]Zr v<0)Yc
#define Lj Yv,RNG&r,Ud&m
#define Lk ;Zj e=Zl[x][y]
#define Ll Ur Zr c>B)K8>V6)Zy=Xi V6
#define Lm ctx
#define Ln ANC_W
#define Lo indeg
#define Lp place
#define Lq fresh
#define Lr merit
#define Ls )Zr
#define Lt Z6 Za
#define Lu Yc Zc
#define Lv dest]
#define Lw Zg<Za
#define Lx std::move
#define Ly refresh(s
#define Lz Z3.Yl
#define L1 Zy,Zx
#define L2 tableQ[u]
#define L3 [i])
#define L4 i][j]
#define L5 Vo i,Zc j
#define L6 -Jh o1 Vs+(o2 Vs+(o3 Vs
#define L7 Zr t>Zz)Xf Za Uo=(t-Xz)
#define L8 w=Xi 0,Xi LOK[j]-sh,HIK
#define L9 PIN
#define Ta ANC_BS
#define Tb DESC_BS
#define Tc placed
#define Td listSchedule
#define Te QG_EST
#define Tf feasibleSwap
#define Tg gammaX
#define Th old
#define Ti update
#define Tj reverse
#define Tk origin
#define Tl retried
#define Tm target
#define Tn soft
#define To closeWindows
#define Tp stride
#define Tq touched
#define Tr attempt
#define Ts }Yb
#define Tt Xi 0
#define Tu logq(G
#define Tv 0;Za
#define Tw Zc(L9 L3,X6(lo L3,X6(hi L3
#define Tx ;}Vk
#define Ty V4+1
#define Tz tax[Wk
#define T1 .002*rv
#define T2 minv[j]
#define T3 invQ[v]
#define T4 a<0||b
#define T5 V9=a;Jj
#define T6 Uv[1]Qg
#define T7 w[Zq)a*n+nxt
#define T8 Ya L8[j]+sh));mx=Xi mx
#define T9 V8 W3=1<<N;Zg<ll>Lm(W3
#define Ba rev
#define Bb bid
#define Bc gap
#define Bd -Yn
#define Be i+1
#define Bf &&Zn<Zz
#define Bg (1<<v)
#define Bh Wy,Y0 TL*
#define Bi BADA[Uq(W0)]
#define Bj p+x,Y9*y)
#define Bk s.Qa(V9,V4);
#define Bl SR[Zq)a*N+b]
#define Bm Jg+=Jh t&Ve+(z&Ve)-Jh
#define Bn Qsum
#define Bo 0.0
#define Bp mirrored
#define Bq canBeAdj
#define Br priority
#define Bs incoming
#define Bt Jj-V9,y=Ty-Jj,t Yk Zr x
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
#define Ca Zb v
#define Cb -Yw
#define Cc Yk Yk
#define Cd readMilli()
#define Ce Yv,X9
#define Cf -1;Za
#define Cg BESTV[a]
#define Ch Yz m=1;m
#define Ci (e&Xm*Kr*Yf
#define Cj w=0;w<W;w++
#define Ck data0[i]={Zc(O L3,Tw
#define Cl i=Hs;i>=0;i--Qz=topo
#define Cm Ko<q Yj;i++)for(Z4&e
#define Cn 7)<oldP&&Jk>=4){v=K7
#define Co t,Y9*x)Tx{Qs(t,Bj Q1
#define Cp j++T8,w);sum+=w*Xd[j
#define Cq Qh V7=V2(Xa?s.G:Ja.G
#define Cr add
#define Cs ans
#define Ct skipWs()
#define Cu (Vd&8191)Ld
#define Cv Zg<pair<string,Z7>>
#define Cw ++Js){U8 Qh Z2=-1e6
#define Cx e.cap>Wm&&lvl[e.to]
#define Cy Yz X4=0;X4<2;X4++Ya
#define Cz Jl)Zb u:V1)Jo|=1<<u
#define C0 Jh o1&M)+(o2&M)+(o3
#define C1 [i]-res[j]:Xd[L4-Bb
#define C2 Yc Xy=2;T5=b;V4=d-1
#define C3 ;Bm l&Ve+(h&Ve);H6+
#define C4 anchorCost
#define C5 PREF
#define C6 bias
#define C7 estimateT0
#define C8 backup
#define C9 center
#define Pa counts
#define Pb }Zd
#define Pc Zc k
#define Pd propagateWindows()
#define Pe 0;Zc
#define Pf 0;if
#define Pg };Yt
#define Ph Z3[a
#define Pi w.Y5
#define Pj =Ws Xv
#define Pk X1,v)
#define Pl Q6.Zm{
#define Pm t-1]
#define Pn U0-1]
#define Po w.Vl(s
#define Pp (k<64?a:b)
#define Pq ready.push({Vn,v})
#define Pr *Xn,-0.5*Vh,2.0*Vh
#define Ps J2(T4<0)?Bo:Le)(Bl
#define Pt Y1!(k&3)&&Zn>Ks)Xf
#define Pu Uf=Hs;k>=0;--k){Kv
#define Pv p=J4+V9,x=Bt<y){Qs
#define Pw x=Js%2?Bb[i]:res[i
#define Px ;Zj l=sr(x,v),h=sr
#define Py ,z=sr(y,v)C3(h Vs)
#define Pz Ko<Zq)N*N;i++)SR[i
Yt RNG{Zv s;explicit RNG(Zv x):s(x?x:88172645463325252ULL){}Zv Y3(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Za uni(){Zd(Y3()>>11)*(V6/9007199254740992.0)Ww Z1(Zc n){Zd Ws(((Y3()W4*(Zv)K4 n)W4;}};Ze Zh char*envs(Zh char*k,Zh char*d){Zh char*v=getenv(k);Zd v?v:d;}Ze Ua IN;Ze Zw IP=0;Yb readAll(){IN.Wa(1<<22);Zw Wl=0 Zi;;Y1 Wl==IN Yj)IN.Wa(IN Yj*2);Zw r=fread(IN.data()+Wl,1,IN Yj-Wl,stdin)Zr r==0)Xf Wl+=r;}IN.Wa(Wl);IN.Zm 0);Ts Ct{Y7 IN[IP]&&(U6' '||U6'\n'||U6'\r'||U6'\t'||U6'\v'||U6'\f'))IP++;}Ze ll Xv{Ct;ll J8+Un;Zd v;}Ze Zj Cd{Ct;Zj J8+K4 Un;v*=1000;if(U6'.'){IP++;Zj Vh=100;Y6'9'){v+=Vh*K4 Un;Vh/=10;}Pb v;}Vi readReal(){Ct Vg J8+Un Zr U6'.'){IP++Vg f=0.1;Y6'9'){v+=Un*f;f*=0.1;}Pb v;}Vj N;Ze ll L0,B;Ze Lw>Qv;Ze Zg<ll>O,L9,POUT;Ze Zg<Zj>SR;Ze Zg<Z7>>K9,Uc;Ki>lo,hi;Vi Bn,U;Z6 Zj sr J2(T4<0)?0u:Bl;}Lt sv Ps&0x1FFFFu)*0.001;}Lt rv Ps Vs*0.001;}Lt logq(Za G){Zd U==0?Bo:log(Xi Bn+G,Wm));}Vi Xn=V6;Lt dlogqFast(Za G,Za invQG,Za dG Y1 U==0)Zd Bo;if(invQG>V6||Bn+G+dG<V6)Zd Tu+dG)-Tu)Vg x=dG*invQG;if(x>=0.05||x<=-0.05)Zd Tu+dG)-Tu);Zd x*(V6-x*(0.5-x*(V6/3.0-x*0.25)));}Lt fastAccept(Za z Qh zc=z>-20.0?z:-20.0;zc=zc<Bo?zc:Bo;int32_t Wb=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Qs(&r,&Wb,sizeof r)Vg v=z>-20.0?Le)r:Bo;Zd z>=Bo?V6:v;}Kj Bp;Ze ll C4;Ze ll fullCost(Q0&p){ll Lm=0,c=C4;Zb a:p){c+=L9[a]*Lm;Lm+=O[a];Pb c;Ts fullGEi(Q0&p,ll&Gi,ll&Ei){Gi=Ei=0;Ym+1<N;k++){Zj v=SR[Zq)Kv*N+p[W7];Gi+=v&0x1FFFFu;Ei+=v>>17;}Ts fullGE(Q0&p,Za&G,Za&E){ll Gi,Ei;fullGEi(p,Gi,Ei);G=(H4;}Vi scoreF(Q0&p Qh G,E;fullGE(p,G,E);Zd Tu)-Le)V5/Le)B-0.002*E;}Kj Xj(Q0&p Y1(Zc)p Yj!=N)Yc Z7>Wx(N,-1)Qj Y1 Kv<0||Kv>=N||Wx[Kv]!=-1)Yc Wx[Kv]=k;}Yd{if(Wx[u]<Km||Wx[u]>Qo)Yc Zb U7)if(Wx[u]>=Wx[v])Yc}Ys}Yt Data{Zc o,p;X6 e,l;};Ze Data data0 Yk;Ki>topo;Vj Ln=0;Ze Zg<Zv>Ta,Tb;Wr isAnc J2(Ta[Zq)a*Ln+(b>>6)]>>(b&63))&1ULL;}Wr hasInter Y4){Zh Zv*da=&Tb[Zq)a*Ln],*ab=&Ta[Zq)b*Ln]Yz w=0;w<Ln;++w)if(da[w]&ab[w])Ys Yc}Wr Bq J2 a!=b&&!isAnc(Qr&&Xi lo[a]+1,lo[b])<=Y0 hi[a]+1,hi[b])&&!hasInter(Qr;Ts Pd{Z7>Lo(N,0);Yd Zb U7)Lo[v]++;topo.clear();Z7>st;Yd if(!Lo[u])st.Zm u);Y7!st.Xc Qz=st.Hr;st.pop_back();topo.Zm u)Yz U7 H8--Lo[v]Ld)st.K5 Ww W=(N+63)/64;Ln=W;Zg<Zv>desc(Zq)N*W,0),anc(Zq)N*W,0)Yz Cl[i]Yz U7){desc[Zq)u*W+v/64]|=Qf(v%64)Yz Cj)desc[Zq)u*W+w]|=desc[Zq)v*W+w];}}Uj J1=topo[i]Yz u:V1){anc[Zq)v*W+u/64]|=Qf(u%64)Yz Cj)anc[Zq)v*W+w]|=anc[Zq)u*W+w];}}Ta=anc;Tb=desc;Z4 members=[&](Zh Zg<Zv>&bs,Zc u){Z7>out;Zb Cj){Zv x=bs[Zq)u*W+w];Y7 x Ya b=Xo(x);out.Zm w*64+b);x&=x-1;}Pb out;}Yz round=0;round<4;round++){Yu Kz=Zs Zb Cl[i];Z7>d=members(desc,u)Zr d.Xc)Zf Z7>hs;Ca:d)hs.Zm Vn);sort(hs.Yl,hs.Qp)Y8 Z2=Qo Zi Zw k=0;k<hs Yj;k++)Z2=Y0 Z2,hs[k]-Ws(k+1)Ls Z2<Qo){Qo=Z2;Kz=Ho}}Uj J1=topo[i];Z7>a=members(anc,v)Zr a.Xc)Zf Z7>ls;Zb u:a)ls.Zm Km);sort(ls.rbegin(),ls.rend())Y8 Z2=Vv Zi Zw k=0;k<ls Yj;k++)Z2=Xi Z2,ls[k]+Ws(k+1)Ls Z2>Vv){Vv=Z2;Kz=Ho}Vf!Kz)Xf}}Kj edfFrom(Zh Ua&Tc,Zc Xz,Z7>*out=nullptr){Z7>Lo(N,0);Yd if(!Tc[u])Zb U7)Lo[v]++;Zg<Z7>>bucket(N+1);priority_queue<Hz>,Zg<Hz>>,greater<Hz>>>ready;Z4 release=Vo v,Pc Y1 Vv<=k)Pq;Vk bucket[Vv].K5;};Yd if(!Tc[u]&&Lo[u]Ld)release(u,Xz)Yz k=Xz;k<N;k++){Ca:bucket[k])Pq;bucket[k].clear(Ls ready.Xc)Yc Z4[h,v]=ready.top();ready.pop(Ls h<k)Yc if(out)out->K5 Yz w:K9[v]H8--Lo[w]Ld)release(w,k+1);}Ys}Ht Priority,class OnPick>Ki>Td(Priority Br,OnPick onPick){Z7>Bs(N),due(N),Wn;Ua Tc(N)Jl){Bs[v]=V1 Yj;++due[Vn];}Ym<Hw Ya Y2=0,cut=k Zi;cut<N;++cut){Y2+=due[cut]Zr Y2>=cut-k+1)Xf}Zc Z2
=-1,X1=k?Wn.Hr:Cf Xp=-Z8 Jl Y1 Tc[v]||Bs[v]||Vv>k||Vn>cut||Vn<k V3 x=Br(Pk Zr x>Xp){Z2=v;Xp=x;}Vf Z2<0)Zd{};Wn.Zm Z2);Tc[Z2]=1;--due[hi[Z2]]Yz v:K9[Z2])--Bs[v];onPick(Z2);Pb Wn;}Ki>K3 Zh function<Za(Zc,Zc)>&Br){Zd Td(Br,[]Ws{});}Ki>Q5(Q0&desired){Z7>Qk(N)Qj)Qk[desired[k]]=k;Zd K3 Vo,W8-Le)Qk[v];});}Vi Te=V6;Lt wEdge J2 sv(Qr-0.002*Te*rv(Qr;}Vi Vt(W8 Kw==0?1e18:Le)Vw/Le)Kw;}Yt Dinic{Yt E{Zc to;Za cap;Zc Ba;};Zg<Zg<E>>g;Z7>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Yp Cr Y4,Za c){g[a].Zm{b,c,Ws g[b]Yj});g[b].Zm{a,0,Ws g[a]Yj-1});}Yu bfs(Zc s,Zc t){fill(lvl.Yl,lvl.Qp,-1);lvl[s]=0;Z7>q{s}Cm:g[q[i]]H8 Cx<0){lvl[e.to]=lvl[q[i]]+1;q.Zm e.to);Pb lvl[t]>=0;}Za dfs(Zc v,Zc t,Za f Y1 v==t)Zd f;Zb&i=it[v];i<Ws g[v]Yj;i++){E&e=g[v][i]Zr Cx==lvl[v]+1 Qh d=dfs(e.to,t,Y0 f,e.cap)Ls d>Wm){e.cap-=d;g[e.to][e.Ba].cap+=d;Zd d;}}Pb 0;}Za Ha(Zc s,Zc t Qh f=0;Y7 bfs(s,t)){fill(it.Yl,it.Qp,0);Y7 Za d=dfs(s,t,1e300))f+=d;Pb f;}Ua sourceSide(Zc s){Ua Lb(g Yj,0);Z7>q{s};Lb[s]=1 Cm:g[q[i]]H8 e.cap>Wm&&!Lb[e.to]){Lb[e.to]=1;q.Zm e.to);Pb Lb;}};Ki>Bu(Zh Ua&inSet){Z7>X2(N,0)Yz Z5 v++H8 inSet[v])Zb u:V1)if(inSet[u])X2[v]++;priority_queue<pair<Za,Zc>>pq;Vy v++H8 inSet[v]&&!X2[v])pq.push({Vt(v),-v});Z7>out;Y7!pq.Xc J1=-pq.top().Xx;pq.pop();out.K5 Yz w:K9[v]H8 inSet[w]&&--X2[w]Ld)pq.push({Vt(w),-w});Pb out;}Ki>sidneyOrder(Hp){Ua rem(N,1)Y8 Hb=N;Z7>out;Y7 Hb>0 Bf){Z7>avail;U9){Yu ok=Ho Zb u:V1)if(rem[u]){ok=Zs Xf}if(ok)avail.K5 Ww zero=-1;Ca:avail)if(Kw==0){zero=v;Xf}if(zero>=0){out.Zm zero);rem[zero]=0;Hb--;Zf}Zc Kb=avail[0]Yz v:avail)if(Vt(v)>Vt(Kb))Kb=v;Ua A(N,0);A[Kb]=1;Za Hc=Vt(Kb),Vh=1;U9)Vh+=Vw+Hc*Kw Yz iter=0;iter<40;iter++Ya s=N,t=N+1;Dinic d(N+2)Vg Wx=0;U9 Qh w=Vw-Hc*Kw Zr w>0){d.Cr(s,v,w);Wx+=w;}Yx w<0)d.Cr(v,t,-w)Yz u:V1)if(rem[u])d.Cr(v,u,1e300);}Za f=d.Ha(s,t)Zr Wx-f<=1e-9*Vh)Xf Ua X4=d.sourceSide(s),C(N,0)Vg sp=0,so=Pe cnt=0;U9&&X4[v]){C[v]=1;sp+=Vw;so+=Kw;cnt++;Vf!cnt||so<=0)Xf Za nl=sp/so;if(nl<=Hc*(1+Wm))Xf Hc=nl;A=C;}Z7>part=Bu(A)Yz v:part){out.K5;rem[v]=0;Hb--;}Vf Hb>0)Ca:Bu(rem))out.K5;Zd out;Ts jointSeeds(Cv>&Q6,X9,Hp){Zg<ll>extra(N*N),initial(N);Yo++u)Kk){ll inversion=Xi 0LL,Kw*L9[u]-O[u]*Vw);extra[u*N+v]=inversion;initial[v]+=inversion;}Vb prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zi Za Zy:prices Y1 Zn>Zz)Xf Z4 loss=initial;Z4 Xp=Vo X1,W8 wEdge(Pk/Te-Zy*Za(loss[v])/B+0.04*Qi/N;};Z4 picked=Vo u){Kk)loss[v]-=extra[u*N+v];};Z4 Wn=Td(Xp,picked)Zr Xj(Wn))Pl"joint",Lx(Wn)});}}Ki>assignment(Zh Lw>&w,Zc n,Za sign){Vb INF=Z8;Lw>u(n+1,0),v(n+1,0),minv(n+1);Z7>p(n+1,0),way(n+1,0);Ua used(n+1)Yz i=1;i<=n;i++){p[0]=i;Zc j0=0;fill(minv.Yl,minv.Qp,INF);fill(used.Yl,used.Qp,0);do{used[j0]=1;Zc i0=p[j0],j1=Tv Vl=INF;Vb*Ql=&w[Zq)(i0-1)*n]Yz j=1;j<=n;j++H8!used[j]Qh Wy=sign*Ql[j-1]-u[i0]-v[j]Zr Wy<T2){T2=Wy;way[j]=j0;Vf T2<Vl){Vl=T2;j1=j;}}Xt<=n;j++H8 used[j]){u[p[j]]+=Vl;v[j]-=Vl Tx T2-=Vl;j0=j1;}Y7 p[j0]!=0);do{Zc j1=way[j0];p[j0]=p[j1];j0=j1;}Y7 j0);Pb p;}Ki>cycleCoverPath(Za&Qt Ya n=N+1;Vb FORBID=-1e7;Lw>w(Zq)n*n,FORBID)Uk a++)Zb H0<N;b++Y1!Bq(Qr)Zf w[Zq)a*n+b]=wEdge(Qr;}Vy v++Y1 Vv==0)w[Zq)N*n+v]=Pf(Vn==Hs)w[Zq)v*n+N]=0;}Z4 p=assignment(w,n,-1);Z7>nxt(n)Yz j=1;j<=n;j++)nxt[p[j]-1]=j-1;Qt Q2 Um<n;a++)Qt+=T7[a]];Z7>cyc(n,-1);Z4 label=[&](){fill(cyc.Yl,cyc.Qp,-1)Y8 c Q2 s=0;s<n;s++H8 cyc[s]<0 Ya x=s;Y7 cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;Pb c;}Y8 ncyc=label();Y7 ncyc>1 Qh Z2=-Z8;Zc ba=-1,bb=-1;Zb Um<n;a++Qh wa=T7[a]]Yz b=a+1;b<n;b++H8 cyc[a]!=cyc[b]Qh g=T7[b]
]+w[Zq)b*n+nxt[a]]-wa-w[Zq)b*n+nxt[b]]Zr g>Z2){Z2=g;ba=a;bb=b;}}}Qm(nxt[ba],nxt[bb]);ncyc=label();}Z7>path;Zb x=nxt[N];x!=N;x=nxt[x])path.Zm x);Zd path;}Yt Zp{Z7>p,Wx;Zg<ll>PO,PP;ll Xb=0,Gi=0,Ei=Tv G=0,E=0,invQG=V6;Yp syncGE(){G=(H4;invQG=(Bn+G>=V6)?(V6/(Bn+G)):2.0;}Yp U4 Q0&perm){p=perm;Wx.W5,0);PO.W5+1,0);PP.W5+1,0);Qa(0,Hs);Xb=V5;fullGEi(p,Gi,Ei);syncGE();}Yp Qa(Zc a,Zc c){Uf=a;k<=c;k++){Wx[Kv]=k;PO[W7=PO[k]+O[Kv];PP[W7=PP[k]+L9[Kv];}}Za F(Jm Tu)-Le)Xb*Xn-0.002*E Ww at(Pc Jm(k<0||k>=N)?-1:Kv;}Pg Ud{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z6 Yp deltaBlock(Yv,Ud&m Xh=V4;Zc pa=Uz(a-1),x1=Ph],xb=Z3[b-1],y1=Z3[b],yc=Z3[c],nc=Uz(c+1);Zj o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Kp+(n2&M)+(n3&M))-C0&M))H5)L6);ll OA=Ux,PA=U2,OB=Yn[c+1]Bd[b],PB=Yw[c+1]Cb[b];Ku=OB*PA-OA*PB;}Wr precedenceBlock(La=c-b+1;if(lenA<=lenB){Wt)Zb y:K9[X3]Ya q=Yh[y]Zr q>=b&&q<=c)Yc}}Vk{Uf=b;k<=c;k++)Zb x:Uc[X3]Ya q=Yh[x]Zr q>=a&&q<b)Yc}}Ys}Wr Lc(La=c-b+1;Wt)if(k+lenB>hi[X3])Yc Uf=b;k<=c;k++H8 k-lenA<lo[X3])Yc Zd Yq,m);}Z6 Yp applyBlock(Yg Ya*Pv(t,p,Y9*x)Q1,Bj;Qs(p+y,Co+y,p,Y9*x);Qs(p,t,Y9*y);}Bk}Z6 Yp deltaSwap(Yv,Ud&m H2;Zc J9],a=Uz(p1-1),b=Z3[p1+1],c=Z3[p2-1],d=Uz(p2+1);Zj o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Kp+(n2&M)+(n3&M)+(n4&M))-C0&M)+(o4&M))H5+(n4 Vs)L6+(o4 Vs);ll OM=Yn[p2]Bd[p1+1],PM=Yw[p2]Cb[p1+1];Ku=(O[y]-O[x])*PM+O[y]*L9[x]+OM*L9[x]-O[x]*L9[y]-OM*L9[y];}Wr Hd(Zh Yg H2,J9]Yz z:K9[x]Ya q=Yh[z]Zr q>p1&&q<=p2)Yc}Zb z:Uc[y]Ya q=Yh[z]Zr q>=p1&&q<p2)Yc}Ys}Wr Tf(Zh Yg H2,J9]Zr hi[x]<p2||lo[y]>p1)Yc Zd Hd(Wu;}Z6 Yp applySwap(Yg){Qm(Z3[V9],Z3[V4]);Bk}Z6 Zc pickDist(X9 Y1 N<=1)Zd 1;Zv r=V0;Zj hi32=K4(r W4,lo32=K4 r;Zc lim=(lo32<3435973837u)?Y0 Hs,12):(Hs);Zd 1+Ws(((Zv)hi32*K4 lim)W4;}Ze Zg<Z7>>X7;Ki>C5,Kc;Vi res Yk,Bb Yk,Xd Cc,Q7,bPrice,Tg;Vj Wz;Vi tax Cc,toll;Ze ll prof Cc;Vj lowP Yk,highP Yk;Yb slotPrices(){Ye Ya l=0,n=0;ll a Yk Yz Z5 v++H8 u!=v Y1 isAnc(Jn||Vn<=Km)++l;Yx!isAnc(v,u)&&Vv<Qo)a[n++]=Kw*L9[u]-O[u]*Vw;}sort(a,a+n);ll*p=prof[u];p[l]=0;Ym<n;++k)p[l+W7=p[l+k]+a[k]Y8 x=lowP[u]=Xi l,Km),y=highP[u]=Y0 l+n,Qo);ll Bv=*min_element(p+x,p+y+1)Yz k=x;k<=y;k++)Kv-=Bv;}Yd Vy v++Ya l=Xi lowP[u],lowP[v]-1),r=Y0 highP[u],highP[v]-1)Zr l>r){Tz=1e5;Zf}Z4 f=Vo k){Zd prof[u][k]+prof[v][W7;};Y7 l<r Ya m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Vk r=m;}Tz=Xn*f(l);}Ts He(Za t){Q7=.72;bPrice=.55;Tg=.48;Wz=4;Yo++u)Kk)Xd[Wk=Bq(Jn?sv(Jn*t-T1(Jn-toll*Tz:-1e9;Zb Js=0;Js<Wz;Cw,Xx=Z2;Xt<N;++j Qh q=Js%2?Xd[j]C1[j]Zr q>Z2)Xx=Z2,Z2=q;Yx q>Xx)Xx=q;Vf Xx<-10)Xx=Z2<-10?0:Z2;Za&Pw];x=.55*x+.45*(bPrice*Xx+(1-bPrice)*Z2);}}Ts alternatives(Yv){Zb Js=0;Js<2;Cw;Xt<N;++j Y1 Yh[Js%2?i:j]==1+Yh[Js%2?j:i]V3 q=Js%2?Xd[j]C1[j];Z2=Xi q,Z2);Vf Z2<-10 V3&Pw];x=(x+Z2)*.5;}}Ts U5{X7.W5,{})Uk++a Lg&Ql=X7[a]Yz H0<N;++b)if(Bq(Qr)Ql.Zm b)Y8 Y2=Y0 24,Zc(Ql Yj));partial_sort(Ql.Yl,Ql.Yl+Y2,Ql.Qp,Vo x,Zc y){Zd Xd[a][x]-Q7*Bb[x]>Xd[a][y]-Q7*Bb[y];});Ql.Wa(Y2);}C5.assign(Zq)N*24,0);Kc.W5,0)Uk++a){Kc[a]=Ws X7[a]Yj;Bw(X7[a].Yl,X7[a].Qp,C5.Yl+Zq)a*24);}}Yt LinkHistory{Zc Y3 Yk[16]Y8 Y2=0,slot=0;Yp save(Yv){U8)Y3[U0]][slot]=Uz(Be);slot=(slot+1)&15;Y2=Y0 Y2+1,16);}};Ze LinkHistory Xk;Vj Ue Yk,Ut Yk;Vj trust Yk,active Yk,na;Vj rare,activeP;Vi conf,Q8;Yb updateCoalitions(Ce Y1 N<4)Zd;Vi ev Yk,tmp Yk;Z9+1<N;++i Ya a=U0],b=U0+1];ev[i]=sv(Qr*Yf Ub(Qr Y8 freq=0;Xt<Jk;j++)freq+=Xk.Y3[a][j]==b;trust[a]=freq;ev[i]+=conf*(Kr+40*Yf)*freq/16.;tmp[i]=ev[i];}
na=0;trust[Z3.Hr]=0;Xt<N;j++H8 trust[j]<rare)active[na++]=j;Zc qidx=((Hs)*58)/100;Kd(tmp,tmp+qidx,tmp+(Hs))Vg thr=tmp[qidx]Y8 Xz=0;U8 Y1 Be==N||ev[i]<thr||i-Xz+1>=16||!Zu(16)){Uf=Xz;k<=i;++k){Ue[X3]=i-k+1;Ut[X3]=k-Xz+1;}Xz=Be;}}}Vj BADA Yk,W0=0;Vi BESTV Yk;Yb refreshBad(Yv){Ze pair<Za,Zc>Wo Yk;Zc n=0;Ym+1<Hw Ya a=X3,b=Z3[W7 Vg v=sv(Qr*Yf Ub(Qr;Wo[n++]={v-Xi v,Cg)-Tg*Bb[b],a};}W0=Xi 1,Y0 n,N/10));Kd(Wo,Wo+W0-1,Wo+n);Z9<W0;++i)BADA[i]=Wo[i].Xx;}Kj propose(Ce,Ud&m,Z0 Zt=0){Zv r0=V0;Zj b0=K4(r0 W4,b1=K4 r0;if(N>=5&&b0<(Zt?3650722201u:2018634629u)Ya x=Ws(((Zv)b1*K4 N)W4,y;{V8 xb=Yh[BADA[((b1 Lf)*K4 W0)Lf]],msk=-Ws((W0!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}V8 px=Z3[x];Zh Zj cs=Y0 Zt?Zt:24u,K4 Kc[px]);Zv r1=V0 Y8 prefDir=Pf(Zt&&Jk>=4&&(r1 W4<1073741824u J1=Xk.Y3[px][Zu(Jk)Li y=Vz;}Yx!cs||K4(r1 W4<687194767u)y=Ws(((Zv)K4 r1*K4 N)W4;Vk{Zj k1=1u+K4(((Zv)K4 r1*cs)W4 Y8 entry=C5[Zq)px*24+Zu(Ws k1)];y=Yh[entry&0xFFFF];prefDir=entry Lf;Vf Ky Zv r2=V0 Y8 glim=(Zt||K4(r2 W4<2576980378u)?Y0 6,N):N;Zc Bc=1+Ws(((Zv)K4 r2*K4 glim)W4;Zh Yu lt=x<y;Yu sd=(r2&1ULL)!=Pf(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zr Zt&&((r2>>42)&7ULL)<3ULL Ya clen=sd?Ue[Z3[y]]:Ut[px];Bc=clen Ww a1=sd?x+1:Tt,x-Bc+1),b1p=sd?y:x+1,c1=sd?Y0 Hs,y+Bc-1):y-1;Zc b2=sd?Y0 x,y+Bc):Xi y+1,x-Bc+1);Xy=0;V9=lt?a1:y;Jj=lt?b1p:b2;V4=lt?c1:x;Qq;Ys}if(N>=3&&b1<1073741824u Ya p1=Zu(N),d=1+pickDist(Vc),p2=p1+d;if(p2>=N)Yc Xy=1;V9=p1;V4=p2;Jj=-1;deltaSwap(Wu;Ys}Zj rl=K4(V0 W4 Y8 Wl=1+(rl>=2362232013u)+(rl>=3435973837u)Zr rl>=3951369912u)Wl=4+Zu(5)Y8 d=pickDist(Vc),i=Zu(N);Zh Yu fw=(V0&1ULL)!=0;Xy=0;V9=fw?i:i-d;Jj=fw?i+Wl:i;V4=fw?i+Wl+d-1:i+Wl-1;if(V9<0||Jj<=V9||V4<Jj||V4>=N)Yc Qq;Ys}Wr four(Ce,Ud&m,Zc Yy,Zc C6){Zv r=V0 Y8 x=Zu(N),y Zr(r&7)<2&&W0)x=Yh[BADA[Zu(W0)]]Y8 u=Z3[x]Zr(r&24)&&Kc[u])y=Yh[C5[24*u+Zu(1+Zu(Y0 12,Kc[u])))]Vq];Yx(r&32)&&Jk>=4 J1=K7 Zu(Jk)Li y=Vz Tx y=Zu(N)Zr Ky Zc a=Y0 x+1,y),c=Xi x+1,y)Y8 p=1+Zu(Yy),q=1+Zu(Yy)Zr(r&192)Ld)p=Ue[Z3[y]],q=Ut[u]Zr((r>>12)&15)<(Z0)C6)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q Tx b=a+p,d=c+q;if(T4>=c||d>N)C2;m.j=c;Z4 cross=L5 Ya x=Uz(i-1),y=Uz(j-1),v=Uz(i),w=Uz(j)Px(y,w),t=sr(x,w)Py;};cross(a,c);cross(b,d);Ku=(Yn[d]Bd[b])*(Yw[c]Cb[a])-(Yw[d]Cb[b])*(Yn[c]Bd[a]);Ys}Wr fourPrec(Zh Ka;Wt)Ca:K9[X3]H8 Vz>=b&&Vz<d)Yc Uf=c;k<d;k++)Ca:Uc[X3]H8 Vz>=b&&Vz<c)Yc Ys}Wr fourFeas(Zh Ka;Wt)if(k+d-b>hi[X3])Yc Uf=c;k<d;k++H8 k+a-c<lo[X3])Lu step=d-c-(b-a)Zr step)Uf=b;k<c;k++H8 k+step<lo[X3]||k+step>hi[X3])Yc Zd fourPrec(Wu;Ts fourApply(Ka;Zc temp Yk;Z4 p=J4;Bw(p+a,p+b,temp);Bw(p+c,p+d,H1)Q1+a+(d-c),p+b,(c-b)*Y9);Bw(temp,H1,p+d-(b-a));Bw(H1,H1+(d-c),p+a);s.Qa(a,d-1);}Wr Q9(Zh Yg){Zd Xy==2?fourFeas(Wu:Xy==0?Lc(Wu:Tf(Wu;}Z6 Yp applyMove(Yg Y1 Xy==2)fourApply(Wu;Yx Xy==0)applyBlock(Wu;Vk applySwap(Wu;s.W9;}Lt deltaF(Zh Yg,Zc phase,Za Zy=V6 Y1 phase==0)Zd-Le)Ku*Xn;Vb v=dlogqFast(s.G,Yf,Le)Jg*0.001)-Zy*Le)Ku*Xn-Le)Ji*2e-6;Zd(Lh+Ku>B&&Ku>0)?-Z8:v;}Vi C7(Ce,Zc phase Qh sum=Pe cnt Q2 it=0;it<4000&&cnt<600;it++){H3,phase)Zr d<0&&isfinite(d)){sum+=-d;cnt++;}Pb cnt?(sum/cnt)/0.9:1e-6;}Ze Zp Ja;Vi Wc=-Z8;Yb Yr(Yv Y1 Lh>B)Zd;Za f=s.F(Ls f>Wc){Wc=f;Ja=s;}Ts budgetPhase(Zk,X9,Hp){Zp Bx=s;Za T0=C7(s,Vc,0),T=T0,Wd=V6/T,Xz=Zn Zi long it=0;Lh>B;it++Y1(it&255)Ld Qh t=Zn L7/Xi 1e-9,Zz-Xz);T=T0*pow(1e-4,Uo);Wd=V6/T;}H3,0)Zr d<0&&Qi>=fastAccept(d*Wd)J3!Q9(Wu)Zf X5 Zr Lh<Bx.Xb)Bx=s;}s=Lx(Bx);}Yt Zo{Ze Ug X8=1000000;Yu We=Zs Zc Va=0,Y5 Yk={},D Yk,Ul Yk;alignas(32)X6 LOK[528],HIK[528],Xd[528];Yp adjust
(Yv){Ym<Hw Ya&w=Ul[X3];w=Up w+(D[k]?2:-1),4,20);}U4 s);Ym<Hw)Y5[W7=Y5[k]+D[k];Va=Y5[N];}Vj Xe(Zc v,Pc){Zd Xi{0,Vv-k,k-Vn});}Yp refresh(Yv,Pc J1=X3;LOK[k]=Vv-k;HIK[k]=k-Vn;Xd[k]=Ul[v];D[k]=Xd[k]*Xe(v,k);}Yp U4 Yv){Ym<Hw)Ly,k)Ww Vu(Zh Ud&m Jm Va?Y5[Ty]-Y5[V9]:0;}Ht Reject>Yu run(Zc Jb,Zc to,Zc sh,Zc&Xq,Reject&Wf)Zh{Zb j0=Jb;j0<=to;j0+=16 Ya mx=0,sum=Pf(j0+15<=to){Zb j=j0;j<j0+16;Cp];}}Vk{Zb j=j0;j<=to;Cp];}Vf mx>8)Yc Xq+=sum;if(Wf(Xq))Yc}Ys}Ht Reject>Zc Vl(Zh Yg,Zc Th,Reject Wf)Zh{if(We)Zd 0;V8 a=V9,b=Jj,c=V4;if(Xy==2 Ya j=m.j,d=c+1,z=-Th Zr!run(a,b-1,d-b,z,Wf)||!run(j,c,a-j,z,Wf)||!run(b,j-1,d-j-b+a,z,Wf))Zd X8;Zd z;Vf Xy Ya Uh[c],u=Xe(x,c),v=Xe(y,a)Zr Xi Jn>8)Zd X8;Zd Xd[a]*u+Xd[c]*v-D[a]-D[c]Ww Xq=-Th;if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)Zd X8 Zr!run(a,b-1,c-b+1,Xq,Wf)||!run(b,c,a-b,Xq,Wf))Zd X8;Zd Xq;}Yp Ti(Zh Yg,Zc Xq Y1 We)Zd;V8 was=Va;Va+=Xq;V8 a=V9,c=V4;if(Xy==1){Ly,a);Ly,c)Tx Uf=a;k<=c;++k)Ly,k)Zr Va){Uf=was?a:0;k<=(was?c:Hs);++k)Y5[W7=Y5[k]+D[k]Zr was&&Xq)Uf=c+2;k<=N;k++)Y5[k]+=Xq;}}};Vi rent;Ze Vb blend=0.253,alive=1.29,valuePrice=1.16;Ze Vb drop=2.4;Yb rerank(Yv,Zc u Ya i=Kx,Y2=Tv r=1./(Vp)Vg Wo[24],Vh=0.002+100.0*Yf;Zc*Ql=C5.data()+24*u;Ca:X7[u]Ya j=Vz,p=Uz(j-1)Vg join=sv(Jn*Yf Ub(Jn,lost=sv(p,v)*Yf Ub(p,v)Y8 dv=W6(v,i+(i<j)),du=W6(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yn[j]Bd[Be],pm=Yw[j]Cb[Be];dCv=Kw*pm-Vw*om;dCu=om*L9[u]-pm*O[u]Tx{ll om1=Yn[Be]Bd[j+1],pm1=Yw[Be]Cb[j+1],om2=Yn[i]Bd[j],pm2=Yw[i]Cb[j];dCv=om1*Vw-pm1*Kw;dCu=O[u]*pm2-L9[u]*om2;}Za penV=Vh*Y0 0.5,0.06*dv)+Up 0.65*Za(dCv)Pr)Vg penU=Vh*Y0 0.5,0.06*du)+Up 0.65*Za(dCu)Pr)Y8 entry=((penV<=penU?2:1)<<16)|v;Za forgone=p<0?0:lost-res[p]Vg Xp=join-rent*Tz-Tg*forgone-(1-Tg)*Bb[v]*Q7-Y0 penV,penU)-Vh*(0.25*abs(i-j)/N)Zr p>=0)Xp-=Q8*Vh*(trust[p]/16.0)Zr v==X7[u].X0())Xp+=.35*Vh;Za z=join*r,reg=z-(Bb[v]+res[u])*r,di=abs(Be-j),fee=r*Tz Vg pu=dCu*(r*Xn),pv=dCv*(r*Xn)Vg Lp=Up Y0 pu+.1*du,pv+.1*dv),-1.,3.)Vg Qu=.29*Y0 8.,.2*Y0 du,dv))-.74*Y0 1.,.2*du)-.54*Y0 1.,.2*dv)Vg Lq=1.9*z+3.02*reg-1.16*Xi 0.,reg)-1.18*forgone*r-1.37*Y0 1.,fee);Lq+=Qu-.4*Y0 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X7[u].X0());Lq-=alive*(p>=0?trust[p]/16.:0.);Lq-=valuePrice*(.39*Up pu,-1.,3.)+.25*Up pv,-1.,3.)-.24*Up Y0 pu,pv),-1.,2.)+.71*Lp+.51*Up Lp,0.,2.));Xp=(1.-blend)*Xp*(r*4.9)+blend*Lq-drop*(Be==j)Y8 k=Y2++;Y7 k&&Wo[k-1]<Xp){Wo[k]=Wo[k-1];Ql[k]=Ql[k-1];--k;}Wo[k]=Xp;Ql[k]=entry;}}Vi initialExtraPrice(Yv Qh sum=Bo;Kk)sum+=abs(Za(Kw)*Yw[N]-Za(Vw)*Yn[N])*Xn;Zd Up 0.003*N/(sum+0.1),0.45,4.0);}Vj tableQ Yk[32],slotsQ[25][32];Ze Zj Zl Cc;Yb fillQ(Zc u,Z0 sh Ya cs=Y0 sh,(Z0)Kc[u]);Z9<32;++i Ya h=slotsQ[cs][i];L2[i]=cs?C5[u*24+h]:u;}Ts initQ(Z0 sh){Z9<=N;i++)Zl[i][N]=Zl[N][i]=0;Uf=1;k<=24;++k Qh prob=0,g=Pe j Q2 i=1;i<=k;++i)g+=V6/i;Z9<k;++i){prob+=g/k;g-=V6/(Be);Y7 j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Yo++u){fillQ(u,sh)Jl)Zl[Wk=(sr(Jn&Ve+((sr(Jn Vs<<19);}}Vj oldP=2,GAP=6,coalP=3;Wr quick(Ce,Ud&m){Zv r=V0 Y8 u=Jh Zv(Zj(r))*N)W4 Zr Zc(r>>Kq(r Lf Vq)*na)Lf];Yx(r&3)Ld&&W0)u=BADA[((r Lf Vq)*W0)Lf]Y8 x=Kx,e=L2[(r>>35)&31]Y8 v=e Vq;if(Jh r>>47)&Cn((r>>56)*Jk)>>8 Li e=v Ww y=Vz Zr Ky Yu X2=x<y;Yu X4=((e Lf)&&((r>>40)&3))?Yu(e Vs:Yu(r>>42&1)Y8 Bc=1+Jh(r>>50 Vq)*GAP)>>14)Zr Jh r>>43)&7)<coalP)Bc=X4?Ue[v]:Ut[u];{if(X4?(x+Zc(X2)<Vv-8||x+Zc(X2)>Vn+8):(y-Zc(X2)<Km-8||y-Zc(X2)>Qo+8))Yc}Zc z=X4?y+Bc:x+1-Bc;Zc a=V9=X2?Y0 x+1,Tt,z)):y;Zc b=Jj=X2?(X4?y:x+1):Y0 x,Xi y+1,z))Y8 c=X2?Xi y,Y0 N,z)):x+1;V4=c-1;Zc i=a?Ph-1]:N,j=Z3[b-1],k=Z3
[c-1],A=Ph],D=Z3[b],C=c==N?N:Z3[c];Zj g=Zl[i][D]+Zl[j][C]+Zl[k][A],h=Zl[i][A]+Zl[j][D]+Zl[k][C];Jg=Zc(g&Xm-Zc(h&Xm;Ji=Zc(g Jq-Zc(h Jq;Ku=(Yn[c]Bd[b])*(U2)-(Yw[c]Cb[b])*(Ux);Ys}Vj crossed Yk[6],xc Yk,scan;Vi term,Jt;Ze X6 Lr Cc;Z6 Zc By(Yv,Zc a,Zc c Qz=Ph-1],v=Z3[c-1],Uh[c];Zd Lr[u][y]+Lr[v][x]-Lr[u][x]-Lr[v][y];Ts pairCuts(Yv,Zc u Ya a=Kx+1,n=0,k[6]Zr a<N)Zb z=0;z<Kc[u];z++Ya b=Yh[C5[24*u+z]Vq]Y8 d=abs(b-a)Zr!b||d<2 Xw v=Z3[b-1],Uh[b]Y8 A=W6(x,b)+W6(y,a)Y8 B=W6(u,b-1)+W6(v,a-1)Y8 g=By(s,Qr-Zc(term*28000*Le(d)/N+.16*Y0 9,Y0 A,B)))Ls n>=6&&g<=k[5]Xw t=Y0 n,5);Y7 t&&k[Pm<g)k[t]=k[Pm,Hx[t]=Hx[Pm,--t;k[t]=g;Hx[t]=y;n=Y0 6,n+1);}xc[u]=n;}Wr braid(Lj,Zc Yy,Zc C6 Qz=Uq(N),x=Kx+1 Zr!xc[u]||x>=N)Lu y=Yh[Hx[Uq(1+Uq(xc[u]))]]Zr x>y)Qm(x,y)Zr!x||x+1>=y)Lu a=0,b=0,c=0,d=Tv Z2=-1e99;Xt<scan;j++){Zv w=Kn Y8 i=1+Jh(w W4*Yy)W4 Y8 k=(w&15)<(Z0)C6?i:1+Jh(w>>8 Vq)*Yy)Lf)Y8 A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zr!A||A<0||B>=C||D>=N Xw f=w&16?By(s,A,C):By(s,B,D);ll Xb=(Yn[D]Bd[B])*(Yw[C]Cb[A])-(Yw[D]Cb[B])*(Yn[C]Bd[A])Vg q=f-Xb*Jt;if(q>Z2)Z2=q,a=A,b=B,c=C,d=D,Ku=Xb;Vf!a)C2;m.j=c;Z4 Cr=L5 Ya x=Pn,y=Z3[j-1],v=U0],w=Z3[j]Px(y,w),t=sr(x,w)Py;};Cr(a,c);Cr(b,d);Ys}Vi coins[4096];Vj multiK,nShift;Wr fan(Lj,Za Wd,Za Zy,Za slack,Za&Wp){Zv a=Kn,b=Kn Y8 u=Jh Zv(Zj(a))*N)W4 Zr Zc(a>>Kq(a Lf Vq)*na)Lf];Yx!(a&3)&&W0)u=BADA[((a Lf Vq)*W0)Lf]Y8 i=Kx+1,e=L2[a>>35&31],v=e Vq;if(Zc(a>>46&Cn(a>>56)*Jk>>8 Li e=v Ww j=Vz Zr i==j||i-1==j)Yc Yu X4=e Lf&&(a>>40&3)?Yu(e Vs:Yu(a>>42&1)Zr X4?W6(v,i-(i>j))>8:W6(u,j-(i<=j))>8)Lu x=i==N?N:U0],y=!j?N:Z3[j-1];ll q=Yn[j]Bd[i],p=Yw[j]Cb[i]Vg P=Xn*Zy*p,Q=Xn*Zy*q;Zc Bc=Zc(a>>43&7)<coalP?(X4?Ue[v]:Ut[u]):1+Jh(a>>50)*nShift)>>14)Y8 mn=i<j?(X4?j+1:0):j+1,mx=i<j?(X4?N:i-1):i-1;if(mn>mx)Lu k=X4?Y0 mx,j+Bc):Xi mn,i-Bc);Zj l=Zl[Wk,h=Zl[u][x]+Zl[y][v];Vb Vh=Yf*Kr;Za th=1/Wd,Z2=Pe kept=-1;Zb t=0;t<multiK;t++Ya w=k+(X4?t:-t)Zr w>mx||w<mn)w=X4?mn+t-1:mx-t+1;if(w<mn||w>mx)Xf Zc o=w?Z3[w-1]:N,d=w<N?Z3[w]:N;Zj ge=l+Zl[y][d]+Zl[o][x],Th=h+Zl[o][d]Y8 dg=Zc(ge&Xm-Zc(Th&Xm,dr=Zc(ge Jq-Zc(Th Jq Vg Ju=coins[b&4095]*th;Za z=slack+dg*Vh-dr*2e-6-(Yn[w]Bd L3*P+(Yw[w]Cb L3*Q+Ju;if(z>Z2){Z2=z;Wp=Ju;kept=w;Jg=dg;Ji=dr;Xf}b>>=12;Vf kept<0)Yc k=kept;V9=Y0{i,j,k});V4=Xi{i,j,k})-1;Jj=i+j+k-V9-V4-1;Ku=(Yn[k]Bd L3*p-(Yw[k]Cb L3*q;Ys}Vj maxBlock,extendC;Kj lift(Yg,Zo&w,Za Ju,Uw,RNG&r Xh=Ty;Yu Xg=b-a<c-b;if(Y0 b-a,c-b)>4||c-a<3)Yc Zv keep[8]={};Z4&Ql=Xg?Tb:Ta;Z4 Cr=Vo v Lg*p=&Ql[Ln*v]Yz z=0;z<Ln;z++)keep[z]|=p[z];}Y8 l=Xg?b:a,h=Xg?c:b;Uf=Xg?a:b;k<(Xg?b:c);k++)Cr(X3)Y8 p Yk,t Yk,n=0,f=0;Yu spread=extendC&&Uq(16)<extendC;Zc Qn=-1;Zb d=0;d<h-l;d++Ya k=Xg?l+d:h-d-1,x=X3;Yu force=keep[x>>6]>>(x&63)&1 Zr!force&&spread&&k==Qn){force=Ho Cr(x);Vf force Y1 n>=maxBlock)Yc t[n++]=x;if(spread&&((Xg?Ue[x]:Ut[x])>1))Qn=k+(Xg?1:-1)Tx p[a+f++]=x;Vf!n||!f)Yc if(Xg){Bw(Lz+a,Lz+b,p+a+f);Bw(t,t+n,p+c-n)Tx{Tj(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Bw(Lz+b,Lz+c,p+a+n)Ww dg=0,de=0,Vl=-w.Vu(m),u=Uz(a-1),v=u;ll po=Yn[a],dc Q2 i=a;i<=c;i++Ya x=i==c?Uz(c):p[i],y=Uz(i);Zj j=sr(u,x),k=sr(v,y);dg+=Zc(j&Ve-Zc(k&Ve;de+=Zc(j Vs-Zc(k Vs;u=x;v=y;if(i==c)Xf Zc d=W6(x,i)Zr d>8)Yc Vl+=d*w.Ul[x];dc+=(po-Yn[Yh[x]])*L9[x];po+=O[x];Vf Lh+dc>B||dg*Kr*Yf-de*2e-6-Zy*dc*Xn+Ju<=Zx*Vl)Yc Bw(p+a,p+c,Lz+a);s.Qa(a,c-1);Lh+=dc;s.Gi+=dg;s.Ei+=de;s.syncGE();w.Ti(s,m,Vl);Ys}Vi Bz[65536],therm,baseNoise;Vj lenG,keepG;Kj heatBath(Lj,Za Wd,Uw,Za&Wp Ya a=(W0&&Uq(4)Ld)?(Yh[Bi]+1)%N:Uq(N)Y8 Wl=Y0 N-a,Uq(16)<keepG?
Ue[Ph]]:1+Uq(lenG))Y8 b=a+Wl,Uh[b-1],lo0=0,hi0=N-Wl;Zb i=a;i<b;i++Qz=U0];lo0=Xi lo0,Km-i+a);hi0=Y0 hi0,Qo-i+a)Yz v:Uc[u]H8 Vz<a)lo0=Xi lo0,Vz+1)Yz U7)if(Vz>=b)hi0=Y0 hi0,Vz-Wl);Vf lo0>hi0)Lu l=Uz(a-1),h=Uz(b);Z4 Xp=L5){Zj z=sr(i,j);Zd Zc(z&Ve*Yf*Kr-Zc(z Vs*2.e-6;}Vg Q7=Zy*Xn*(U2),beta0=Zy*Xn*(Ux)Vg c0=Xp(l,x)+Xp(y,h)-Xp(l,h)-Q7*Yn[a]+beta0*Yw[a];Z0 Vr=Kn Vq;Za T=therm/Wd,ss=Pe Wx=Cf Z2=c0+T*baseNoise*Bz[Kn Vq]-Y0 2.e-3,Zx*8)Yz k=lo0;k<=hi0+Wl;k++Y1(k>=a&&k<=b)||(k<a?k:k-Wl)<lo0||(k<a?k:k-Wl)>hi0 Xw i=Uz(k-1),j=Uz(k)Vg z=Xp(i,x)+Xp(y,j)-Xp(i,j)-Q7*Yn[k]+beta0*Yw[k]Vg nx=Bz[(Vr+k)Vq]*T;if(z+nx>Z2)Z2=z+nx,Wx=k,ss=nx;Vf Wx<0)Yc V9=Y0 a,Wx);V4=Xi b,Wx)-1;Jj=Wx<a?a:b;Qq;Wp=Xi 0.,ss);Ys}Vj invK,invQ Yk[12],nr Yk;Yb U1{Vy v++Ya n=Tv Qk[12];Yd{if(Xd[Wk<-1e6 V3 x=Xd[Wk-Q7*res[u]Y8 t=Y0 11,n)Zr n==12&&x<=Qk[11])Zf Y7 t&&x>Qk[Pm)Qk[t]=Qk[Pm,T3[t]=T3[Pm,t--;Qk[t]=x;T3[t]=u;n=Y0 12,n+1);}nr[v]=n;}}Vj layers;Vi Tk,Qb,recovery;Vi weightR,limitR,pruneR,B1;Ze array<ll,3>oldKey[24];Vj Ui;Vj tick,B2;Vi caution;Vj dead Cc;Vj nextK,stepK;Z6 Yp turn(K6,Zh Ud&m,Zc Xq Y1 w.We){X5;Zd Ww*Pv(t,p,Y9*x)Q1,Bj;Qs(p+y,Co+y,p,Y9*x);Qs(p,t,Y9*y)Ww was=w.Va;w.Va+=Xq;Zc Xz=was?Pi[V9]:0;ll o=Yn[V9],r=Yw[V9]Yz k=V9;k<=V4;k++J1=X3;Z4&z=data0[v];Vz=k;Yn[W7=o+=z.o;Yw[W7=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Xd[k]=w.Ul[v];w.D[k]=b*Tt,Xi l,h));Pi[W7=Xz+=w.D[k];Vf w.Va Y1!was)fill(Pi+1,Pi+V9+1,0)Zr!was)fill(Pi+V4+2,Pi+N+1,Xz);Yx Xq)Uf=V4+2;k<=N;k++)Pi[k]+=Xq;}s.W9;}Kj Tl;Kj Jv(K6,Zh Ud&m,Za room,Uw,Zc Wz Y1 Wz==Ui)Tl=Zs Zc Th=w.Vu(m);oldKey[Wz]={Lh,s.Gi,s.Ei};Z4 no=[]Ws{Yc}Y8 v=Po,m,Th,no)Zr v==w.X8)Yc turn(s,w,m,v);room-=v*Zx;Zc cuts[3]={V9,V9+Ty-Jj,Ty}Y8 g=Cf low=1e5;Uf:cuts)if(k&&k<N Ya x=Z3[k-1],y=X3 Lk Vg z=Ci-.002*((e Jq*Kr)-res[x]-Bb[y]Zr z<low)g=k,low=z;Vf g>0 Qz=Z3[g-1],v=Z3[g]Y8 limit=Y0 Kc[u],stepK)Y8 n=Y0 invK,nr[v])Vg Z2=Wz?-Qb:0.,remain=Tv B3=Wz?-Qb-limitR*B1:0.;Za ceiling=Wz?pruneR*B1:0.;Ud more,C8;Zc arg1=N,arg2=N;Zh Yu branch=Wz&&!Tl;Za Xx=Z2,Hf=0.;Zc Jw=limit+n;Zc trials=Jw?nextK:Pe z0=0,Wl=1;Zc a0=Z3[g-1],b0=Z3[g];Zj Th=Zl[a0][b0]Yz t=0;t<trials;t+=2 Ya z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;Zc i=g,j=g;if(z<limit)j=Yh[C5[u*24+z]Vq];Vk i=Yh[T3[z-limit]]+1;Zc Bc=Wl Zr++z0==Jw)z0=0,++Wl;if(i==j||i==j+1 Xw a=Y0 i,j),b=Xi i,j)Y8 xi=i==g?a0:Pn,yi=i==g?b0:i==N?N:U0],xj=j==g?a0:j?Z3[j-1]:N,yj=j==g?b0:Z3[j];Zj one=Zl[xi][yj],two=Th+(i==g?Zl[xj][yj]:Zl[xi][yi]);ll po=Yn[i],pp=Yw[i],O2=Yn[j]-po,P2=Yw[j]-pp;Zc k0=i>j?Xi a+1,b-Bc):Tt,a-Bc),k1=i>j?Y0 b-1,a+Bc):Y0 N,b+Bc)Cy k=X4?k1:k0;if(k==a||k==b)Zf Ud h;Zc L=h.a=Y0 a,k),D=Xi b,k),C=h.b=a+b+k-L-D;h.c=D-1;if(L==V9&&D-1==V4&&C==cuts[1]J3!w.We&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8)Xw xk=k?Z3[k-1]:N,yk=k<N?X3:N;Zj A=one+Zl[xj][yk]+Zl[xk][yi],Z=two+Zl[xk][yk];h.dGi=Zc(A&Xm-Zc(Z&Xm;h.dEi=Zc(A Jq-Zc(Z Jq;h.dC=(Yn[k]-po)*P2-(Yw[k]-pp)*O2;Za rem=room+h.dGi*Kr*Yf-K0*h.dEi-h.dC*Zy*Xn;Zc d=w.Vu(h)Zr rem+Zx*d<=B3 Xw p=Po,h,d,Vo z){Zd rem<=Zx*z+B3;}Ls p==w.X8||rem<=Zx*p+B3 V3 Qw=room+deltaF(s,h,1,Zy)Vg Hg=Qw-Zx*p;if(Hg<=B3)Zf array<ll,3>Wo{Lh+h.dC,s.Gi+h.dGi,s.Ei+h.dEi}Y8 ix=Wz;Y7 ix<=Ui&&oldKey[ix]!=Wo)ix++Zr ix<=Ui J3 Hg>0 Y1!Yq,h))Zf turn(s,w,h,p);Ys}{Z4 weak=Vo x,Zc y Y1 x==N||y==N)Zd 0.;Za q=res[x]+Bb[y]Lk;Zd q-Ci+.002*((e Jq*Kr);}Vg opt=Xi{weak(xi,yj),weak(xj,yk),weak(xk,yi)});Hg+=Y0 ceiling,weightR*opt)Zr Hg<=H9 Xw x=Z3[L],y=Z3[D-1]Zr tick-dead[x][y]<B2)Hg-=caution*B1;if(Hg<=H9||!Yq,h)J3 Hg>Z2 Y1 branch)C8=more,Xx=Z2,Hf=remain;Z2
=Hg;more=h;remain=Qw;arg1=x;arg2=y;}Yx h.a!=more.a||h.b!=more.b||h.c!=more.c){C8=h;Xx=Hg;Hf=Qw;}B3=Xi B3,H9-ceiling);}}Vf more.b Y1 Jv(s,w,more,remain,L1,Wz-1))Ys dead[arg1][arg2]=tick;if(C8.b&&!Tl){Tl=Ho if(Jv(s,w,C8,Hf,L1,Wz-1))Ys}}}Ud inv;inv.a=V9;inv.c=V4;inv.b=cuts[1];inv.dC=-Ku;inv.dGi=-Jg;inv.dEi=-Ji;turn(s,w,inv,-v);Yc}Yt Survival{Zc Lb=0,n Yk,X1 Yk;Yp Ti(Yv){++Lb Qj Qz=X3,v=Uz(k+1)Zr n[u]&&X1[u]==v)n[u]++;Vk n[u]=1,X1[u]=v;}}Za strength Y4 Jm n[a]&&X1[a]==b?Y0 1.,Za(n[a])/Xi Lb,1)):0.;}}Wg;Yt Trellis{using U64=Zv;Ze Ug M=3841,H=8192,K=12288,J=4096;Yt Arc{Ke v,Qn;Pg Front{Zc tail,Y3;Za score;Pg Set{U64 Wo;Zc head;ll Wh;U64 sig;Pg Map{Set W1[M+1]Y8 Y2=Pe Ql[H]={};X6 W2[4][J],Y3[4][M+1];Yp U4){Y2=0;memset(Ql,0,sizeof(Ql));memset(W2,0,sizeof W2)Ww slot(U64 x){Z0 g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Y7 Ql[g]&&W1[Ql[g]].Wo!=x)g=(g+1)&(H-1);Zd g Ww Cr(U64 x,U64 sig=0 Ya&i=Ql[slot(x)]Zr!i){i=++Y2;W1[i]={x,-1,0,sig}Yz H0<4;b++Lg&w=W2[b][(sig>>(b*12))&(J-1)];Y3[b][i]=w;w=i;}Pb i;}}tables[2];Front line[2][K];Arc choice Yk[K];X6 p[M]Yk;U64 Wo[512],Wb[M],tag Yk,Hh[M]Y8 n=Pe W3=3840;Za Xz=0.283,Y3=Xz;Trellis(){RNG r(93979)Yz z=0;z<512;z++){Wo[z]=(Kn&~511ull)|z;if(z<505)tag[z]=Kn&~(U64(J-1)<<((z&3)*12));}}Yp save(Yv,Za Uo Y1 Uo<Y3||n>=W3||n>=M-1)Zd;copy_n(J4,N,p[n++]);Y3+=(.985-Xz)/W3;}Yp solve(Zk,Za Ks,Zc Wi=0,Za Zy=1.){copy_n(J4,N,p[n])Y8 r=n+1-Wi;Uy(Wb,r,0);Uy(Hh,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->U4);x->W1[x->Cr(0)].head=0;u[0]={N,-1,0}Vg V7=Yf*Kr;Za Z2=Wm;Zc end=-1,idx=Cf Wp=0;Z4 w=[&]Y4){Zj h=Zl[a][b];Zd(h&Xm*V7-(h Jq*K0;}Y8 by[M]Qj Pt y->U4)Yz j=0;j<r;j++J1=p[j+Wi][k];Wb[j]^=Wo[v];Hh[j]^=tag[v];by[j]=y->Cr(Wb[j],Hh[j])Ww q=Pe ref=X3,Q8=k?Z3[k-1]:N;Wp+=w(Q8,ref)Bd[k]*L9[ref]*Xn*Zy;Zb h=1;h<=x->Y2;h++){Set&Jb=x->W1[h]Zr Jb.head<0)Zf Zb H0<4;b++)Zb t=y->W2[b][(Jb.sig>>(12*b))&(J-1)];t;t=y->Y3[b][t]){U64 Xq=Jb.Wo^y->W1[t].Wo;Zc z=Xq&511 Zr(z&3)!=b||z>=N||Xq!=Wo[z]||lo[z]>k||hi[z]<k V3 Qw=-1e30;Zc arg Q2 i=Jb.head;i>=0;i=u[i].Y3 Qh f=u[i].score+w(u[i].tail,z)Zr f>Qw)Qw=f,arg=i;}Qw-=Jb.Wh*L9[z]*Xn*Zy;Set&to=y->W1[t];to.Wh=Jb.Wh+O[z]Zr q>=K)Zf choice[k][q]={(Ke)z,(Ke)arg};v[q]={z,to.head,Qw};to.head=q;if(t==by[r-1]Ya X1=k+1<N?Z3[W7:N;Za f=Qw-Wp+w(z,X1)-w(ref,X1)Zr f>Z2)Z2=f,end=k,idx=q;}++q;}Vf!q)Xf Qm(Jn;Qm(x,y);Vf end<0)Zd;Z4 Cs=Z3;Uf=end;k>=0;k--Lg a=choice[k][idx];idx=a.Qn;Cs[k]=a.v;Vf Xj(Cs)&&scoreF(Cs)>s.F()+Wm Y1 fullCost(Cs)<=B)s.U4 Cs),Yi Yx Zy<2.5&&Zn<Ks)solve(s,Ks,Wi,Zy==1.?1.5:2.5);}}};Ze Trellis net;Yt Flow{Zv known Yk[8]={};X6 Qn Yk={},Lp Yk={}Y8 periods=Tv turn=1.,nov=1.,response=1.,switched=-1.;Yp observe(Yv,Za Xr Ya dif=0,Cr=0,dist=0 Qj Qz=X3,v=k==Hs?N:Z3[W7;Zv&Ql=known[u][v/64],h=Qf(v&63);dif+=v!=Qn[u];Cr+=!(Ql&h);Ql|=h;dist+=Y0 12,abs(Lp[u]-k));Lp[u]=k;Qn[u]=v;Vf++periods==1)Zd;Za z=dif+.03*N;turn+=.2*Le(dif)/N-turn);nov+=.2*(Cr/z-nov)Vg movement=Up dist/(9.*z)-(1.23-.46*Xr),-.55,.55);response=exp(0.5625*movement)Vg detect=nov;if(switched<0&&Xr<Tk&&Xr>=.18&&detect<0.07){switched=Xr;Tk=Xr;}}}Ha;Yt Pivot{Zc mode=1,extent=12,outer=5;Zc every=2048,C6=5;Za heat=.35,Xz=.28;Yt Option{ll Xb;Za Wo;Zc cut,Hg,risk,Xq;Pg List{Option a[16]Y8 n,edge;Yp put(Option q Ya j=n++;Y7 j&&a[j-1].Wo<q.Wo)a[j]=a[j-1],--j;a[j]=q;}Pg Pick{Ud m;Zc mid=0,Xq=Tv Xp=0,Wo=0;};Vi jitter(Za amp,Z0 seed,Zc u,W8 amp*Bz[((seed^Z0(u*509+v))*0x9e3779b9u)Lf];}Yu choose(Yv,Zh Zo&w,Zc h,Uw,Za Ju,Za scatter,Z0 seed,Pick&Cs){List X2[41],Xg[41]Y8 sizes
[2]={};Vb V7=Yf*Kr;Zh Yu clean=Bn+s.G>=1.;V8 f=Z3[h-1],t=Z3[h];Z0 Bv=Zl[f][t]Cy n=X4?N-h:h;Z4 groups=X4?Xg:X2;Zb Jc=0;Jc<=Y0 n-1,extent);Jc++Ya i=X4?h+Jc:h-Jc;Zc u=X4?U0]:Pn Zr W6(u,h-1+X4)>8||(!Jc&&mode==2))Zf Z4&q=groups[sizes[X4]];q.n=0;q.edge=u Zr!Jc)q.put({0,0,h,0,0,0});Vk Zb Wl=1;Wl<=Y0 n-Jc,outer);Wl++Ya c=X4?i+Wl:i-Wl;Ud m;V9=X4?h:c;Jj=i;V4=(X4?c:h)-1 Zr!Yq,m))Xf Zc Xq=Po,m,w.Vu(m),[]Ws{Yc}Ls Xq==w.X8 Xw p=c?Z3[c-1]:N,d=c<N?Z3[c]:N;Z0 Th=Zl[p][d]+Zl[Pn][U0]];Z0 Lq=X4?Zl[p][t]+Zl[Pn][d]:Zl[p][U0]]+Zl[f][d]Y8 g=Zc(Lq&Xm-Zc(Th&Xm,r=Zc(Lq Jq-Zc(Th Jq;ll money=(Yn[Ty]Bd L3*(Yw[i]Cb[V9])-(Yw[Ty]Cb L3*(Yn[i]Bd[V9]);q.put({money,g*V7-r*K0-money*Zy*Xn-Xq*Zx,c,g,r,Xq});Vf q.n)++sizes[X4];}}Zb Um<sizes[0];a++)Zb H0<sizes[1];b++Lg&x=X2[a];Z4&y=Xg[b]Y8 u=x.edge,v=y.edge Zr(u==f&&v==t)||(mode==3&&u!=f&&v!=t))Zf Z0 e=Zl[Wk Y8 g=Zc(e&Xm-Zc(Bv&Xm,r=Zc(e Jq-Zc(Bv Jq Vg C9=g*V7-r*K0+Ju;Za noise=jitter(scatter,seed,Jn Vg Q3-1.e-12;Z9<x.n;i++Lg&l=x.a[i]Zr clean&&l.Wo+y.a[0].Wo<cutoff)Xf Xt<y.n;j++Lg&z=y.a[j]Zr clean&&l.Wo+z.Wo<cutoff)Xf Ud m;V9=l.cut;V4=z.cut-1;Jj=Kx+1;m.j=Vz;Jg=g+l.Hg+z.Hg;Ji=r+l.risk+z.risk;Ku=l.Xb+z.Xb;Zc Xq=l.Xq+z.Xq;Za d=Vx,1,Zy)-Zx*Xq;if(d+Ju<=0 V3 Va=d+Ju+noise;if(Va>Cs.Wo)Cs={m,h,Xq,d,Va},Q3-1.e-12;}}Pb Cs.mid!=0;Ts apply(K6,Zh Pick&Cs Lg&m=Cs.m;Zc h=Cs.mid;Z4 b=Lz Zr Jj<h)rotate(b+V9,b+Jj,b+h)Zr m.j>h)rotate(b+h,b+m.j,b+Ty);Bk s.W9;w.Ti(s,m,Cs.Xq);}Yu drive(K6,RNG&r,Za Wd,Uw Ya h=1+Uq(Hs)Zr W0&&Uq(8)<C6)h=Y0 Hs,Yh[Bi]+1);Pick a;Z0 seed=Kn Zr!choose(s,w,h,L1,coins[seed&4095]/Wd,heat/Wd,seed,a))Yc apply(s,w,a)Zr!w.Va)Yi Ys}};Yb refreshValues(Yv){Zb Um<N;++a){Cg=-1e9;Zb c:X7[a])Cg=Xi Cg,sv(a,c)*Yf Ub(a,c)-Tg*Bb[c]);}Ts mirror(K6,Z0 Zt){Bp=!Bp;Qm(O,L9);Qm(Uc,K9);Qm(Ta,Tb);Tj(topo.Yl,topo.Qp);Uj Ya l=lo[i];lo[i]=Hs-hi[i];hi[i]=Hs-l;Ck};Qm(res[i],Bb L3;xc[i]=0;Xt<i;j++){Qm(SR[i*N+j],SR[j*N+i]);Qm(Lr[L4,Lr[j]L3;Qm(tax[L4,tax[j]L3;Qm(Xd[L4,Xd[j]L3;Qm(dead[L4,dead[j]L3;}}Zb t=0;t<Jk;t++Ya a Yk;Uy(a,N,-1);Ye J1=K7 t]Zr v>=0)a[v]=u;}Yd K7 t]=a[u];}Z4 flip=[&](Zp&x){Tj(x.p.Yl,x.p.Qp);x.Qa(0,Hs);};Qm(Ue,Ut)Zr Wg.Lb){Survival tmp{};tmp.Lb=Wg.Lb;Uy(tmp.X1,N,-1)Uk a++Ya b=Wg.X1[a]Zr b>=0)tmp.X1[b]=a,tmp.n[b]=Wg.n[a];}Wg=tmp;Vf Ha.periods Ya Th Yk;Uy(Th,N,N)Uk a++){Th[Ha.Qn[a]]=a;Ha.Lp[a]=Hs-Ha.Lp[a];}copy_n(Th,N,Ha.Qn)Uk a++){Ha.known[a][N/64]&=~(Qf(N%64))Yz H0<a;b++Lg&x=Ha.known[a][b/64];Z4&y=Ha.known[b][a/64]Zr((x>>(b%64))^(y>>(a%64)))&1)x^=Qf(b%64),y^=Qf(a%64);}}}flip(s);flip(Ja);w.U4 s)Qj)Pi[W7=Pi[k]+w.D[k];Z9<Kl;i++)Tj(net.p[i],net.p[i]+N)Y8 lower Yk,upper Yk;Ye Ya a=Km,b=Qo Yz v:Uc[u])a=Xi a,Vz+1)Yz U7)b=Y0 b,Vz-1);lower[u]=a;upper[u]=b;}Vb local=.47,dis=.65,Xb=.72;Yd Vy v++H8 Xd[Wk>-100. Ya i=Kx,j=Vz;Z4 penalty=Vo a,Pc,Zc d Ya Wx=k-(d<k)Vg charge=Za((Yn[k]Bd[d])*L9[a]-(Yw[k]Cb[d])*O[a])*Xn;Zc Bc=Tt,Xi lower[a]-Wx,Wx-upper[a]));Zd Xb*Up charge,-.4*B1,2.*B1)+dis*B1*Y0 1.,.24*Bc);}Vg fee=Y0 penalty(u,j,i),penalty(v,Be,j));Xd[Wk=sv(Jn*Yf-T1(Jn-.075*Tz-local*(fee+B1*.55*abs(i-j)/N);}Jr;J7;}Ze Ug archEvery=32,archLen=5;Ze constexpr Za archStart=.29,archHeat=1.3;Kj arch(K6,RNG&r,Za Wd,Uw Qz=Uq(N)Zr W0&&Uq(3)Ld)u=Bi Y8 v=L2[Uq(32)]Vq;if(Uq(3)Ld&&nr[u]){v=u;u=T3[Uq(Y0 nr[v],5))]Ww b=Kx+1,c=Vz Zr b+2>c)Lu l=Y0 b,1+Uq(archLen)),q=Y0 N-c,1+Uq(archLen)Ls Uq(2))l=Ut[u]Zr Uq(2))q=Ue[v]Y8 a=b-l,d=c+q;if(a<0||d>N)Lu lo0=Xi{b+1,Km-4,Vv-5}),hi0=Y0{c-1,Qo+6,Vn+5}Ls hi0<lo0)Yc ll L=Ux,R=Yn[d]Bd[c],P=U2,Q=Yw[d]Cb[c]Y8 Uh[d-1],i=a?Ph-1]:N,j=d==N?N:Z3[d],f=Z3
[b],t=Z3[c-1];Z0 Cr=Zl[i][f]+Zl[t][j]+Zl[Wk;Z0 sub=Zl[i][x]+Zl[u][f]+Zl[t][v]+Zl[y][j]Vg temp=archHeat/Wd;Za Z2=0;Pivot::Pick Cs;Zb h=lo0;h<=hi0;h++Ya k=Z3[h-1],z=Z3[h];Z0 A=Cr+Zl[k][x]+Zl[y][z],B0=sub+Zl[k][z];Ud m;T5=b;m.j=c;V4=d-1;Jg=Zc(A&Xm-Zc(B0&Xm;Ji=Zc(A Jq-Zc(B0 Jq;Ku=(Yn[h]Bd[b])*P-(Yw[h]Cb[b])*L+(Yw[c]Cb[h])*R-(Yn[c]Bd[h])*Q;Za Hf=coins[Kn&4095]*temp;Za raw=Jg*Yf*Kr-Ji*2.e-6-Ku*Zy*Xn+Hf;if(raw+Zx*w.Vu(m)<=Z2)Zf Ud p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;Z4 no=[]Ws{Yc}Y8 X2=Po,p,w.Vu(p),no)Zr X2==w.X8 Xw Xg=Po,p2,w.Vu(p2),no)Zr Xg==w.X8 V3 Xq=Vx,1,Zy)+Hf-Zx*(X2+Xg)Zr Xq<=Z2||!Yq,p)||!Yq,p2))Zf Z2=Xq;Cs={m,h,X2+Xg,Xq,Xq};Vf!Cs.mid)Yc Pivot::apply(s,w,Cs)Zr!w.Va)Yi Ys}Yt Drift{Ke lag[32]Yk;Zc at=Tv ema=Cf observe(Yv,Zc n,Za goal,Zc Kz,Za Tm,Za Q7 Ya different=0,index=at++%n;Uj Qz=U0],v=Uz(Be);different+=lag[index][u]!=v;lag[index][u]=v;Vf at<=n)Zd 1.;Za B4=(different+.05*N)/(Kz+.05*N)Vg ref=(N*(1.-exp(-Tm*8192*n*.46/N))+.05*N)/(goal+.05*N)Vg rel=Up B4/ref,.35,2.5)Zr ema<0)ema=rel;ema+=.17*(rel-ema);Zd pow(ema,Q7);}}drift;Yb anneal(Zk,X9,Hp,Za heat=V6,Za mu0=Bo Y1 heat>.5&&N>=50)He(V2 s.G));Vb curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;V8 mode=1,Yy=4,C6=6;Vb factor=2.09,initprice=0.71,pEnd=0.747;scan=2;term=.6;Za qq=1./Te;Jt=29000/(qq*100+.002);U8){xc[i]=0;Xt<N;++j)Lr[L4=Zc(Jt*(qq*sv(i,j)-T1(i,j)));}Jt*=Xn;Vb live=0.874,kept=1.4,rho=.27,Hc=.05;Za ema=-1;Zc hist Yk;Uj)hist[U0]]=Uz(Be);V8 chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Za&d:Bz Qh u=(Zu(1048576)+.5)/1048576.;d=-log(-log(u));}weightR=.9;limitR=.5;pruneR=.7;B1=Vp;layers=7;recovery=2.18;nextK=30;stepK=5;Tk=.34;Vb grantW=0.76,gateW=1,radiusW=1.5;V8 freq=8;caution=.6;B2=17;Vb lose=2.52;invK=stepK;if(invK&&N>=50)U1 Vg Xr=0;Vb ramp=lose*1.875,pivot=.018;V8 liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Z9<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP=5;conf=1.5;Q8=.06;rent=.05;Zh Yu adapt=N>=20,Xs=heat>0.5;if(Xs){Jk=Xk.slot=0;Uy(Ue,N,1);Uy(Ut,N,1);}Za Vh=0.001+38.0*Y0 0.01,Yf)Vg T0=adapt?Vh*(Xs?0.38:0.135):heat*C7(s,Vc,1)Vg Tend=adapt?Vh*0.055:T0*1e-4;Za Wd=V6/T0,adj=Bo;long X1=Tv Xz=Zn,invDur=V6/Xi 1e-9,Zz-Xz);Yi long U3=0,Vd=0;Zo Qu;Zp peak;Za Hi=-Z8;Zc arcs=0 Zi Zh Z4&Ql:K9)arcs+=Zc(Ql Yj);Zh Z0 Zt=N<50?0u:(4*arcs<N?6:13);V8 fq=15-mode;if(Zt)initQ(Zt);Yu Tn=Hu&&Lh<=B;if(Tn){Uy(Qu.Ul,N,4);Qu.U4 s);Qu.We=Ho Yd if(Km||Qo!=Hs)Qu.We=Zs}Za control=V6;Zc Wq=0;Vb extra=(Hu)?initialExtraPrice(s):Bo;Za Zx=Bo,Zy=V6;Z4 To=[&](){Tn=false Zr!Hv)Zd;Z4 p=Q5(Z3)Zr Xj(p)&&V5<=B)s.U4 p);Vk s=Ja;Hv=0;Yi}Vg nextMerge=.625;Za reflect=.45;constexpr Za sens=.92,goalTune=1.1,startLag=.28;Ug tau=15;Ze Pivot dual;RNG pivotRng(Vc.s^0xabb195c18ULL)Zi;;Vd++Y1(Vd&255)Ld Qh t=Zn;tick=1+B2+Zc(Vd>>10)L7*invDur;Xr=Uo;if(Tn&&Uo>=reflect&&Uo<.956&&!(Vd&16383)){reflect+=.25;mirror(s,Qu,Zt);Hi=-1e20;Z4 invert=[](Z4 Ql Ya Qn Yk;Uy(Qn,N,-1);Uj)if(Ql[i]>=0)Qn[Ql[i]]=i;copy_n(Qn,N,Ql);};invert(hist);Ym<Y0 tau,drift.at);k++)invert(drift.lag[k]);Vf Tn&&Uo>=archStart&&!(Vd&(archEvery-1)))Xt<Xi 1,256/archEvery);j++)U3+=arch(s,Qu,Vc,Wd,L1)Zr Tn&&dual.mode&&Uo>=dual.Xz&&Uo<.982&&!(Vd&(dual.every-1))&&dual.drive(s,Qu,pivotRng,Wd,L1))++U3;if(Hu&&Uo>=.08+Wg.Lb*.15)Wg.Ti(s)Zr Hu&&!(Vd&16383))Ha.observe(s,Uo)Zr Hu Y1!Kl&&Uo>=net.Y3){He(Yf);Jr;}net.save(s,Uo);Vf Hu&&Uo>=nextMerge&&Uo<.975&&!Xa){nextMerge+=.085;Zp b=Ja;Za f=Wc;net.solve(b,Zz,Tt,Kl-960)Ls Wc>f+Wm&&Wc-s.F()+Zx
*Hv>(Zy-1)*(Ja.Xb-Lh)*Xn){s=Ja;if(Tn){Hv=0;Qu.U4 s);}}Vf N>=20&&(Vd&16383)Ld Y1!Vd||(Vd&Ve==0)J7;Vf Zt Y1 Cu)updateCoalitions(s,Vc)Zr Xs&&(Vd&4095)Ld Qh f=s.F(Ls f>Hi){peak=s;Hi=f;Vf(Vd&Ve==0){Xk.save(peak);Hi=-Z8;}Vf(Vd&511)Ld Qz=Jh Vd>>8)%N);rerank(s,u);rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,Zt);fillQ((u+1)%N,Zt);Vf Xs)Zy=V6+initprice*extra*Xi Bo,V6-Uo/pEnd);Yx mu0>Bo)Zy=V6+mu0*Xi Bo,V6-1.2*Uo);Vf Tn Qh u=Uo/stopsoft;if(u>=V6)To();Vk{if(Vd&&!Hv)++Wq;if(Vd&&Cu){control=Up control*exp(.10*(CH*.18-Wq/32.0)),.04,4.0);Wq=0 Zr!Qu.We&&(Vd Vq)Ld)Qu.adjust(s);}Zx=Vh*.075*.25*control*pow(2.0/.075,u*u);}Vf adapt&&Vd&&Cu Qh rate=(U3-X1)/8192.0;Za decay=Zt&&Xs?fade:0.01;Za Tm=factor*(Zt?1.2:V6)*(Xs?0.019:0.003)*pow(decay,Uo*(1+curve*(1-Uo))*cooldown)Y8 changes=0;Uj Ya&h=hist[U0]],v=Uz(Be);changes+=h!=v;h=v;}Za goal=N*(1-exp(-kept*Tm*8192/N))Vg B4=changes/(goal+.02)Zr Hu){B4*=Ha.response;if(Uo>=startLag)B4*=goalTune*drift.observe(s,tau,goal,changes,Tm,sens);Vf ema<0)ema=B4;ema+=(B4-ema)*rho;Za step=Up-Hc*log(.025+live*ema+(1-live)*rate/(Tm+1e-6)),-.06,.06);adj=Up adj+step,-1.8,V6);X1=U3;}Wd=V6/(T0*pow(Tend/T0,Uo)*exp(adj));}Qb=recovery/Wd;Ud m;Za Wp=-1;if(Zt&&Vd%GRate==0 Y1!heatBath(J5,Wd,Zy,Tn?Zx:0,Wp))Zf}Yx Zt&&(Vc.s>>60)<(Z0)mode Y1!((Vc.s&7)?braid(J5,Yy,C6):four(J5,Yy,C6)))Zf}Yx Zt&&Jh Vc.s>>60))<mode+fq Y1 Ws(Vc.s>>48&15)<chance Y1!fan(J5,Wd,L1*Y0 10,Hv),Wp))Zf}Yx!quick(J5))Zf}Yx!propose(J5,Zt)V3 d=Vx,1,Zy)Zr Tn Ya Th=Qu.Vu(m)Vg Ju=H7;Z4 rescue=[&]Le bump Y1 Xy||Xr<pivot)Zd;Za grant=Ju*(lose+Xr*Xr*ramp)Zr Xr>=Tk+.01&&d+grant<=bump&&Jh Vc.s>>34)&15)<freq Y1 d+grant+radiusW*B1<=bump)Zd;Z4 loss=[&]Y4 Y1 T4>=N)Zd 0.;Zc Uh[b]Lk;Zd res[x]+Bb[y]-Ci+(e Jq*K0;}Vg opt=Xi{loss(V9-1,Jj),loss(V4,V9),loss(Jj-1,Ty)});grant=gateW*grant+grantW*opt;Vf d+grant>bump&&Yq,m)){Ui=Xr>=Tk?layers:Pf(Jv(s,Qu,m,d+Ju,L1,Ui)){++U3 Zr!Hv)Yi}}}Zr d+Ju+Zx*Th<=0){rescue(0);Zf}Z4 Wf=Vo x){Zd d+Ju<=Zx*x;}Y8 Xq=Qu.Vl(s,m,Th,Wf)Zr Xq==Zo::X8||Wf(Xq)Y1!Xy&&Xr>=pivot Ya z0=Z3[V9],z1=Z3[Jj]Y8 pay=Qu.We?0:Qu.Xd[V9]*Qu.Xe(z0,V9+Ty-Jj)+Qu.Xd[Jj]*Qu.Xe(z1,V9);rescue(Zx*(pay-Th));}Zf Vf!(Xy==2?fourPrec(Wu:Xy?Hd(Wu:Yq,m))Y1!Xy&&Zc(Vc.s>>50&15)<liftR&&lift(s,m,Qu,Ju,L1,Vc)){U3++Zr!Hv)Yi}Zf Vf!Xy)turn(s,Qu,m,Xq);Vk{X5;Qu.Ti(s,m,Xq);}}Vk{if(d<0&&d+(H7)<=0 J3!Q9(Wu)Zf X5;}U3++Zr!Hv&&(d>0||Tn||Zy!=V6)&&Lh<=B)Yi}To();Yi W0=0;}Ze uint16_t Kf Cc;Vj Vm=0;Yb buildNetEdges(Y1!Kl){Vm=0;Zd;}U8)memset(Kf[i],0,sizeof(uint16_t)*N)Yz r=0;r<Kl;++r){Zh X6*Ql=net.p[r];Ym+1<Hw)Kf[Ql[k]][Ql[W7]++;}Vm=Kl;}Lt Kg Y4 Y1 T4<0||a>=N||b>=N||!Vm)Zd Bo;Zd Y0 V6,Za(Kf[a][b])/Vm);}Yt Band{using U64=Zv;Yt Kt{U64 a,b;Kt operator&(Kt x Jm{a&x.a,b&x.b};}Kt operator|(Kt x Jm{a|x.a,b|x.b};}Yp mark(Pc){Pp|=Qf(k&63);}Yp del(Pc){Pp&=~(Qf(k&63))Ww W2(Jm a?Xo(a):64+Xo(b)Ww pop(Y1 a Ya i=Xo(a);a&=a-1;Zd i Ww i=Xo(b)+64;b&=b-1;Zd i;}Yu has(Pc Jm(Pp>>(k&63))&1 Ww Y2(Jm B5(a)+B5(b);}operator Yu(Jm a||b;}};Ze Kt Y5(Zc i){Zd{i<64?(Qf i)-1:Hq,i<=64?0ULL:(Qf(i-64))-1};}Ze Ug M=128,H=1<<16,W=1024,K=24;Yt Job{Zc at,to,early,late,Jb,X1,Wl,Zz;ll o,p;Kt Uc,pref;Pg Line{Kt rem,due;Zc tm,X1;Z0 hash;Za Xp;Pg Ed{Za raw,f;Z0 code;Zc src;Ke Kh;Pg Back{Ke father,Kh;}Y8 Yy=244,degree=15,Jw=112,cap=6;Za Qc=1.;Za fee=0.188,noise=.044,alpha0=.24,disp=.12;Zc cutbin[W*(K+8)]Vg margin=.11,bins=126;Za noise0[4096]Vg wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Yk={}Y8 tries=5,land=2;Za breadth=1.04,capRange=.6,wide=1.4;Hz>select(Ce Ya n=Y0{N,
126,Jw/2+Zu(Jw)}Ls Qi>=chance Ya Xz=Zu(N-n+1)Zr Zu(5)Ld)Xz=Zu(2)?0:N-n;Uy(brk,N,1);Zd{Xz,Xz+n}Ww Y2=Y0 land,(n+10)/11)Vg Jx=Vp,cash Yk,Qw Yk;Zc K1 Yk,C9[2]Y8 X2=N,Xg Q2 i=1;i<N;i++Ya a=Pn,b=U0]Vg ev=sv(Qr*Yf-T1(Qr;cash[i]=(ev-grip*(res[a]+Bb[b]))/Jx+mix*(Vm?Kg(Qr:Wg.strength(Qr);K1[i-1]=i;}cash[0]=.5;Za g=1.e6;Zc W2=Zu(N),Xx=Zu(N)Yz r=0;r<tries;r++Ya i=1+Zu(Hs),a=Pn Y8 num=Y0 Kc[a],14)Zr!num Xw u=X7[a][Zu(num)]Y8 j=Kx Zr!j||abs(j-i)<n/6||abs(j-i)>capRange*N V3 b=cash[i]+cash[j]+(res[a]+Bb[u]-sv(a,u)*Yf+T1(a,u))/Jx;if(b<g)W2=i,Xx=j,g=b;}C9[0]=W2;C9[1]=Xx;Za fuzz=wobble*(.5+Qi)Vg w=wide*Y0 N,Xi n,Zc(n*(1+Qi))))Yz i=1;i<N;++i Ya d=N;Xt<Y2;j++)d=Y0 d,abs(i-C9[j]))Vg z=(d*Y2-.42*n)/w;Za near=z;Qw[i]=near+breadth*cash[i]-fuzz*Bz[V0 Vq];brk[i-1]=0;}Kd(K1,K1+n-1,K1+Hs,[&]J2 Qw[a]<Qw[b];});Ym<n-1;k++Ya i=K1[k];X2=Y0 i,X2);Xg=Xi i,Xg);brk[i-1]=1;}X2=Tt,X2-1);Xg=Y0 N,Xg+1)Zr X2<n/6)X2=Pf(N-Xg<n/6)Xg=N;Zd{X2,Xg}Ww Hj=0,tab[H]={},loc[H],own Yk,Jd[M],Uu;Z0 Wo[M]Vg Xp[M][M],share[M],Q8[M],V7,Jx;ll po[M],pp[M]Y8 pi[M];Job Kh[M];Ed pool[W*(K+8)];Line X0[W],after[W];Back route[M][W];Band(){RNG gen(212733)Zi Z4&x:Wo)x=gen.Y3();}Za w Y4)Zh{Zj e=Zl[a][b];Zd(e&Xm*V7-(e Jq*K0;}Yp prepare(Ce,Zc l,Zc r,Yu Ba){Jx=Vp;V7=Yf*Kr;Zc m=0;Uy(own,N,-1)Yz i=l;i<r;Ya j=Be;Y7 j<r&&!brk[j-1])++j;Job&z=Kh[m++];z.at=i;z.to=j;i=j;}Uu=m;if(Ba)Tj(Kh,Kh+m);po[0]=pp[0]=pi[0]=0;Z9<m;i++Lg&z=Kh[i]Y8 a=z.at,b=z.to;Zc low=0,Hi=N;Wt Qz=X3;own[u]=i;low=Xi low,Km-k+a);Hi=Y0 Hi,Qo-k+a);}z.Wl=b-a;z.early=Ba?r-Hi-z.Wl:low-l;z.late=Ba?r-low-z.Wl:Hi-l;z.o=Ux;z.p=U2 Zr Ba)Qm(z.o,z.p);z.Jb=Z3[Ba?b-1:a];z.X1=Z3[Ba?a:b-1];po[Be]=po[i]+z.o;pp[Be]=pp[i]+z.p;pi[Be]=pi[i]+z.Wl;Jd[i]=i;}sort(Jd,Jd+m,L5){Zd Kh[i].late<Kh[j].late;});Z9<m;i++)Kh[Jd[i]].Zz=i;Zc Vu=l?Z3[l-1]:N,Y3=r<N?Z3[r]:N;Kh[m].X1=Ba?Y3:Vu;Kh[m].Jb=Ba?Vu:Y3;Z4 arc=[&]J2 Ba?w(b,a):w(Qr;}Yz Um<=m;a++Qz=Kh[a].X1,b=a==m?0:a+1,v=Kh[b].Jb;Za z=arc(Jn;Q8[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(Ba?Bb[u]-res[v]:res[u]-Bb[v]))+alpha0*(Ba?Bb[u]:res[u]));}Z9<=m;i++){Job&d=Kh[i];d.pref={};d.Uc={}Zr i<m)Uf=d.at;k<d.to;k++J1=X3 Yz a:(Ba?K9[v]:V1)H8 own[a]>=0&&own[a]!=i)d.Uc.mark(own[a]);}Za Qk[K]Y8 nn=0,ind[K]Y8 k=i==m?0:Be;Xt<=m;j++Qh Vl=arc(d.X1,Kh[j].Jb)-Q8[j]+share[j?j-1:m]-share[i];Xp[L4=Vl/Jx;if(Vm&&j!=m&&j!=i&&j!=k Qh ns=Ba?Kg(Kh[j].Jb,d.X1):Kg(d.X1,Kh[j].Jb)Zr ns>0.01)Vl+=0.12*Jx*ns;Vf j==m||j==i||j==k V3 z=Vl-disp*Jx*(.014*abs(pi[k]-pi[j])+.2*Y0 4,Xi{0,Kh[j].early-pi[k],pi[k]-Kh[j].late}))Ls nn==degree&&Qk[nn-1]>=z Xw t=Y0 nn,degree-1);Y7 t&&Qk[Pm<z)Qk[t]=Qk[Pm,ind[t]=ind[Pm,--t;Qk[t]=z;ind[t]=j;nn=Y0 nn+1,degree);}Xt<nn;j++)d.pref.mark(ind[j]);}}Yp scan(Zk,X9,Zc l,Zc r,Yu Ba,Za Ks){prepare(s,Vc,l,r,Ba)Y8 m=Uu;Line*x=X0,*y=after;x[0]={Y5(m),Y5(m),0,m,0,0}Y8 n=1,Z2=-1,ix=Tv Hi=1.e-12,low=-1.;Zc owner=0,id0=Cf ev=fee*Jx*(.4+1.2*Qi),eta=noise*Jx*1.7*Qi Vg inv=Qc*Xn/Jx;ev/=Jx;eta/=Jx;Z9<4096;i++)noise0[i]=eta*Bz[V0 Vq];Ym<m&&n;k++Pt Zc num=0;Hj++Y8 Pa[256]={}Vg floor=low-margin;Kt suffix={~Y5(k+1).a&Y5(m).a,~Y5(k+1).b&Y5(m).b}Yz j=0;j<n;j++Lg&t=x[j];Kt a=t.rem;Zc w=Jd[t.due.W2()],expires=Kh[w].late,at=t.tm;if(expires<at Xw v=t.X1;Kt heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Y8 gaps=heads.Y2();Kt K2=(heads|Kh[v].pref)&a;Zc Bv=heads.W2(Ls Bv+1<m&&a.has(Bv+1))K2.mark(Bv+1)Zr expires==at)K2={},K2.mark(w);Y7 K2 Ya i=K2.pop();Z4&z=Kh[i]Zr z.early>at||z.late<at||(i!=w&&expires<at+z.Wl)||(z.Uc&a)Xw g=gaps+Zc(i&&a.has(i-1))+Zc(a.has(Be))-1;if
(g>cap)Zf ll C=Pf(i!=Bv){Kt b=a&Y5(i);Y7 b Qz=b.W2()Y8 e;if(u<64){U64 Wb=(~b.a)&(Hq<<u)Zr Wb){e=Xo(Wb);b.a&=(Hq<<e)Tx{e=64;b.a=0;}}Vk{U64 Wb=(~b.b)&(Hq<<(u-64));e=64+Xo(Wb);b.b&=(Hq<<(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Za d=t.Xp+Xp[v][i]-C*inv;Kt tail=a;tail.del(i)Zr tail.a==suffix.a&&tail.b==suffix.b Qh Xb=d+Xp[i][W7 Zr Xb>Hi)Hi=Xb,Z2=k,owner=j,id0=i;}Z0 h=t.hash^Wo[i]Y8 b=(h+Wo[i]*13585u)Lf;Za fit=d-ev*g+noise0[V0&4095]Zr fit<floor&&n>Yy/2&&h!=0 Xw e;if(tab[b]==Hj&&pool[loc[b]].code==h&&pool[loc[b]].Kh==i){e=loc[b]Zr d<=pool[e].raw)Zf Pa[cutbin[e]]--Tx tab[b]=Hj,loc[b]=e=num++Y8 bin=84+Zc(Up(fit-low)*bins,-84.,171.));Pa[bin]++;cutbin[e]=bin;pool[e]={d,fit,h,j,(Ke)i};}}Zc cap=Yy,Hk=255;Y7 Hk>0&&cap>Pa[Hk])cap-=Pa[Hk--]Zr num>=Yy)low+=(Hk-84)/bins;Vk low=Xi-2.5,low-.2);n Q2 Um<num&&n<Yy;a++Ya b=cutbin[a]Zr b<Hk||(b==Hk&&--cap<0)Xw j=n++;Z4&c=pool[a]Y8 i=c.Kh;Z4&z=Kh[i];Z4&t=y[j];t=x[c.src];route[k][j]={(Ke)c.src,(Ke)i};t.Xp=c.raw;t.rem.del(i);t.due.del(z.Zz);t.tm+=z.Wl;t.X1=i;t.hash=c.code;}Qm(x,y);Vf Z2>=0 Ya ids[M];ids[Z2]=id0;ix=owner;Uf=Z2-1;k>=0;k--Lg z=route[k][ix];ids[k]=z.Kh;ix=z.father;}Z4 p=Z3;Zc a=Ba?r-pi[Z2+1]:l;Ym<=Z2;k++Lg&z=Kh[ids[Ba?Z2-k:k]]Yz j=z.at;j<z.to;j++)p[a++]=Z3[j];Vf!Xj(p))Zd;if(V5>B)Qc=Y0 32.,Qc*1.35);Vk{Qc=Xi 1.,Qc*.91)Zr scoreF(p)>s.F()+1.e-12)s.U4 p),Yi}}}Yp apply(Zk,X9,Za Ks){Y7 Zn<Ks Lg[l,r]=select(s,Vc)Y8 a=r-l;scan(s,Vc,l,l+a,Zu(2),Ks);}}};Yb polish(Zk,Hp){Z7>firstSucc(N),lastPred(N);Yu Hl=Ho Y7 Hl Bf){Hl=Zs Zb Um<N Bf;a++)Zb Wl=1;Wl<=4;Wl++)Zb dir=0;dir<2;dir++)Zb d=1;d<N;d++){Ud m;Xy=Pf(dir==0){T5=a+Wl;V4=Jj+d-1 Tx{Jj=a;V4=a+Wl-1;V9=a-d;Vf V9<0||V4>=N||Jj>V4)Xf if(dir==0?(hi[Ph]]<a+d||lo[Z3[V4]]>V4-Wl):(lo[Ph]]>a-d||hi[Z3[V9]]<V9+Wl))Xf Qq Zr Vx,1)>Wm&&Q9(Wu){X5;Hl=Ho}Vf Zn>=Zz)Xf U8 Ya fs=N,lp=-1;Ca:K9[U0]])fs=Y0 fs,Vz)Yz u:Uc[U0]])lp=Xi lp,Kx);firstSucc[i]=fs;lastPred[i]=lp;}Zb Um+2<N Bf;++a Ya x=Ph],cMax=Y0{Hs,hi[x],firstSucc[a]-1})Yz c=a+2;c<=cMax;++c Ya y=Z3[c]Zr lo[y]>a||lastPred[c]>=a)Zf Ud m{};Xy=1;T5=-1;V4=c;deltaSwap(Wu Zr Vx,1)>Wm&&Tf(Wu){X5;Hl=Ho Xf}}}}Yi}Yb considerRoute(Zp&Qd,Q0&Wn){Zp Qe;Qe.U4 Wn);Yu improves=Qd.Xb>B?Qe.Xb<Qd.Xb:Qe.Xb<=B&&Qe.F()>Qd.F()+Wm;if(improves&&Xj(Wn)){Qd=Lx(Qe);Yr(Qd);}Ts mergeChains(Zk,X9,Zc X2,Zc Xg,Za Hm){Yt Chain{Z7>jobs,required;Zg<ll>Wh{0};}Uv[2];Z7>color(N,-1),Qk(N,0)Y8 X4=0;V8 run=1+Zu(6)Yz k=X2;k<Xg;Ya Ks=Y0 Xg,k+1+Zu(run))Zi;k<Ks;++k J1=X3;Chain&c=Uv[X4];color[v]=X4;c Qg.K5;Qk[v]=Zc(c Qg Yj);c.Wh.Zm c.Wh.Hr+Kw);}X4^=1;Vf T6.Xc)Zd;Zb d=0;d<2;++d)Ca:Uv[d]Qg Ya need Q2 u:V1)if(color[u]==1-d)need=Xi need,Qk[u]);Uv[d].required.Zm need);}V8 n0=Uv[0]Qg Yj,n1=T6 Yj,Tp=2*(n1+1);Vb Xl=-1e100;Lw>dp((n0+1)*Tp,Xl);Zg<Z0 char>Qx(dp Yj,0);V8 Vu=Uz(X2-1),after=Uz(Xg);Vb gainWeight=V2 s.G);Z4 arc=Vo u,W8 gainWeight*sv(Jn Ub(Jn;};dp[0]=dp[1]=0;Z9<=n0;++i)Xt<=n1;++j Ya Wi=i*Tp+2*j,k=X2+i+j;if(dp[Wi]==Xl&&dp[Wi+1]==Xl Xw prev0=i?Uv[0]Qg[i-1]:Vu,prev1=j?T6[j-1]:Vu;ll Lm=L0+Yn[X2]+Uv[0].Wh[i]+Uv[1].Wh[j]Yz d=0;d<2;++d Ya h=d?j:i,other=d?i:j;Zh Chain&c=Uv[d]Zr h==Zc(c Qg Yj)||c.required[h]>other Xw v=c Qg[h]Zr k<Vv||k>Vn V3 f0=dp[Wi]+arc(prev0,v),f1=dp[Wi+1]+arc(prev1,v)Y8 dest=d?Wi+3:Wi+Tp;dp[Lv=Xi f0,f1)-Hm*Za(Lm*Vw)/B;Qx[Lv=f1>f0;}}Zc i=n0,j=n1,off=i*Tp+2*j;Zc d=dp[off+1]+arc(T6.Hr,after)>dp[off]+arc(Uv[0]Qg.Hr,after);Z7>p=Z3;Uf=Xg-1;k>=X2;--k Ya Qn=Qx[i*Tp+2*j+d];Kv=d?T6[--j]:Uv[0]Qg[--i];d=Qn;}Ur;Ts Hn(Zk,X9,Zc Yy,Zc maxRun,Za Hm,Hp){Yt Unit{Zc B6,end,B7,latest
;ll Wh,Zy;};Zg<Unit>Uu;Z7>owner(N)Uk Ya b=Y0 N,a+1+Zu(maxRun));Unit u{a,b,0,N,Ux,U2}Yz h=a;h<b;++h J1=Z3[h];owner[v]=Uu Yj;u.B7=Xi u.B7,Vv-(h-a));u.latest=Y0 u.latest,Vn-(h-a));}Uu.Zm u);a=b;}V8 n=Uu Yj;Yy=Y0 Yy,n);V8 masks=1<<(Yy-1),Jw=2*Yy,W1=masks*Jw;Vb Xl=-1e100;Z7>needed(n*Yy,0)Yz X0=0;X0<n;++X0)Zb t=0;t<Yy&&X0+t<n;++t){Zh Unit&u=Uu[X0+t]Yz h=u.B6;h<u.end;++h)Zb p:Uc[Z3[h]]Ya idx=owner[p]Zr idx>=X0&&idx!=X0+t)needed[X0*Yy+t]|=1<<(idx-X0);}}Vb V7=V2 s.G);Lw>link(n*(4*Yy+1))Yz Um<n;++a)Zb b=Tt,a-2*Yy);b<Y0 n,a+2*Yy+1);++b Ya x=Z3[Uu[a].end-1],y=Z3[Uu[b].B6];link[a*(4*Yy+1)+2*Yy+b-a]=V7*sv(x,y)Ub(x,y);}Lw>dp(W1,Xl),Y3(W1);Zg<Z0 Ke>back((n+1)*W1);Z7>Y2(masks),advance(1<<Yy)Ch<masks;++m)Y2[m]=Y2[m>>1]+(m&1)Ch<(1<<Yy);++m)advance[m]=(m&1)?1+advance[m>>1]:0;dp[Yy-1]Q2 Je=0;Je<n;++Je Y1(Je&7)Ld&&J6;fill(Y3.Yl,Y3.Qp,Xl)Yz m=0;m<masks;++m Ya X0=Je-Y2[m]Zr X0<0||X0>=n Xw Jf=m<<1;if(n-X0<Yy&&(Jf>>(n-X0))Xw Wx=Uu[X0].B6;ll Lm=L0+Yn[Wx]Yz Wb=Jf;Wb;Wb&=Wb-1){Zh Z4&u=Uu[X0+Xu(Wb)];Wx+=u.end-u.B6;Lm+=u.Wh Ww Jy=((1<<Y0 Yy,n-X0))-1)&~Jf Zi;Jy;Jy&=Jy-1 Ya t=Xu(Jy),b=X0+t Zr(needed[X0*Yy+t]&~Jf)||Wx<Uu[b].B7||Wx>Uu[b].latest Xw combined=Jf|(1<<t),Jc=advance[combined],dest=(combined>>(Jc+1))*Jw+Yy+t-Jc;Za Z2=Xl;Zc Q8 Q2 z=0;z<Jw;++z Qh Qw=dp[m*Jw+z]Zr Qw==Xl Xw a=X0+z-Yy;if(a>=0)Qw+=link[a*(4*Yy+1)+2*Yy+b-a]Zr Qw>Z2){Z2=Qw;Q8=m*Jw+z;}Vf Z2==Xl)Zf Z2-=Hm*Za(Lm*Uu[b].Zy)/B;if(Z2>Y3[Lv){Y3[Lv=Z2;back[(Je+1)*W1+Lv=Q8;}}}dp.Qm(Y3)Ww z=max_element(dp.Yl,dp.Yl+Jw)-dp.Yl Zr dp[z]==Xl)Zd;Z7>p(N)Y8 end=N;Zb Je=n;Je>0;--Je Ya X0=Je-Y2[z/Jw],idx=X0+z%Jw-Yy;Zh Z4&u=Uu[idx];end-=u.end-u.B6;Bw(Lz+u.B6,Lz+u.end,p.Yl+end);z=back[Je*W1+z];}Ur;Ts exactBudget(Zk Y1 N>18||Lh<=B)Zd;T9,L0),Z2(W3,B+1);Zg<Z0 char>Qx(W3);Z7>need(N,0)Jl)Zb p:V1)Jo|=1<<p;Z2[0]Q2 Vr=0;Vr<W3;++Vr Y1 Vr)Lm[Vr]=Lm[Vr&(Vr-1)]+O[Xu(Vr)]Zr Z2[Vr]>B Xw Wx=Qy(Vr)Yz X2=(W3-1)^Vr;X2;X2&=X2-1 J1=Xu(X2)Zr(Jo&~Vr)||Wx<Vv||Wx>Vn)Zf ll Xb=Z2[Vr]+Lm[Vr]*Wv Y8 dest=Vr|Bg Zr Xb<Z2[Lv){Z2[Lv=Xb;Qx[Lv=v;}}Vf Z2.Hr<=B){Z7>p(N)Y8 Vr=W3-1;Pu=Qx[Vr];Vr^=1<<Kv;}s.U4 p);Yi}Ts exactBitmaskDP(Zk,Hp Y1 N<2||N>15||J6;T9,L0)Ch<W3;++m)Lm[m]=Lm[m&(m-1)]+O[Xu(m)];Z7>need(N,0)Cz;Z4 Jp>{Vb NEG=-1e100;Lw>dp(Zq)W3*N,NEG);Zg<uint8_t>par(Zq)W3*N,255)Vg cw=Zy*Xn;Kk H8!Jo&&Vv==0)dp[Zq)Bg*N+v]=-cw*Le)(L0*Wv)Ch<W3;++m Y1(m&1023)Ld&&J6{}Y8 Wx=Qy(m)Zr Wx>=N)Zf ll c=Lm[m];Vb*Ql=&dp[Zq)m*N]Yz Wb=((W3-1)^m);Wb;Wb&=Wb-1 J1=Xu(Wb)Zr(Jo&~m)||Wx<Vv||Wx>Vn V3 costTerm=cw*Le)(c*Wv),Kb=NEG;Zc bestU=-1;Zb ub=m;ub;ub&=ub-1 Qz=Xu(ub)Vg Qw=Ql[u]Zr Qw<=-1e90 V3 nv=Qw+V7*sv(Jn Ub(Jn-costTerm;if(nv>Kb){Kb=nv;bestU=u;}Vf bestU>=0){Zw idx=Zq)(m|Bg)*N+v;if(Kb>dp[idx]){dp[idx]=Kb;par[idx]=(uint8_t)bestU;}}}}Zc B8=Cf bestVal=NEG;Kk Qh Qw=dp[Zq)(W3-1)*N+v]Zr Qw>bestVal){bestVal=Qw;B8=v;}Vf B8<0)Zd{};Z7>p(N)Y8 m=W3-1,Wy=B8;Pu=Wy;Zc Qn=par[Zq)m*N+Wy];m^=(1<<Wy);Wy=Qn;Pb p;}Vg Zy=V6;Zb iter=0;iter<5 Bf;++iter Cq));Z4 p=Q4=V5;Ll,0.5*(V6+Zy));}}Kj smallSearch(Zk,Hp){Z7>Wn(N),need(N)Cz;Z0 visits=0;Yu stopped=Zs Z4 dfs=[&](Z4&&self,Pc,Zc Vr,ll Lm,ll Xb,Za g,Za e)->Yp{if((++visits&4095)Ld&&Zn>=Zz)stopped=Ho if(stopped||Xb>B)Zd;if(k==N Qh f=logq(g)-Za(Xb)/B-0.002*e;if(f>Wc){s.U4 Wn);Yi}Zd;}Kk H8!(Vr&Bg)&&Vn<k)Zd;Kk Y1(Vr&Bg)||(Jo&~Vr)||Vv>k Xw X1=k?Wn[k-1]:-1;Wn[k]=v;self(self,k+1,Vr|Bg,Lm+Kw,Xb+Vw*Lm+POUT[v]*Kw,g+sv(Pk,e+rv(Pk);}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;Ts exactWindowDP(Zk,Hp Y1 N<=15||J6;Zg<Z7>>C(N+1);Zg<ll>forcedO(N+1,L0)Y8 maxC=0;Ym<=Hw){Kk Y1 Vn<k)forcedO[k]+=Kw
;Yx Vv<k&&Vn>=k)C[k].K5;}maxC=Xi maxC,Ws C[k]Yj)Zr maxC>20)Zd;}Zg<Z7>>bitOf(N+1,Z7>(N,-1));Ym<=Hw)Zb H0<Ws C[k]Yj;++b)Hy[C[k][b]]=b;Z4 Jp>{Yt St{Zj Vr;X6 X1;Za Qw;Zc Qx;};Zg<Zg<pair<X6,X6>>>Hh(N+1);Zg<Zg<St>>lay(2);lay[0].Zm{0u,-1,Bo,-1});Ug HSIZE=1<<20,MAX_ST=24000;Zg<Zv>hkey(HSIZE,Hq);Z7>hval(HSIZE,-1),Tq;Tq.reserve(16384);Ym<Hw Y1(k&7)Ld&&J6{}Y8 B9=0,Jz=-1;Z7>elig;Kk)if(Vv<=k&&Vn>=k){elig.K5 Zr Vn==k Y1 Hy[v]>=0)B9|=1<<Hy[v];Vk Jz=v;}}Zc szK=Ws C[k]Yj,nextBit[22]Yz H0<szK;++b)nextBit[b]=bitOf[W7[C[k][b]];Yt EI{Zc v,ob,nb;Zj preq;};Zg<EI>einf;Ca:elig){Yu blk=Zs Zj preq Q2 u:V1 Y1 Qo<k Xw bu=Hy[u]Zr bu>=0)preq|=1u<<bu;Vk{blk=Ho Xf}Vf!blk)einf.Zm{v,Hy[v],bitOf[W7[v],preq});}Z4&curL=lay[k&1];Z4&J0=lay[!(k&1)];J0.clear()Yz Wx:Tq){hkey[Wx]=Hq;hval[Wx]=-1;}Tq.clear()Yz si=0;si<Ws curL Yj;++si){Zh St&st=curL[si];Zj missM=K4 B9&~st.Vr;Zc nMiss=Qy(missM)+(Jz>=0?1:0)Zr nMiss>1)Zf ll Lm=forcedO[k];Zj mm=st.Vr,proj=0;Y7 mm Ya b=Xu(mm);mm&=mm-1;Lm+=O[C[k][b]]Y8 nb=nextBit[b]Zr nb>=0)proj|=1u<<nb;}for(Zh Z4&ei:einf J1=ei.v;if(ei.ob>=0&&((st.Vr>>ei.ob)&1u)J3 nMiss==1 Y1 Jz>=0 Y1 v!=Jz)Zf}Yx ei.ob<0||!((missM>>ei.ob)&1u))Zf Vf(ei.preq&~st.Vr)!=0)Zf Zj nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Vg lk=st.X1>=0?(V7*sv(st.Pk Ub(st.Pk):Bo;Za nv=st.Qw+lk-Zy*Za(Lm*Wv)*Xn;Zv Wo=((Zv)nm<<10)|(Zv)(v+1)Y8 h=Jh Wo*0x9e3779b97f4a7c15ULL)>>(64-20));Y7 hkey[h]!=Hq&&hkey[h]!=Wo)h=(h+1)&(HSIZE-1)Zr hkey[h]==Hq){hkey[h]=Wo;hval[h]=Ws J0 Yj;Tq.Zm h);J0.Zm{nm,(X6)v,nv,si})Tx{Zc ix=hval[h]Zr nv>J0[ix].Qw){J0[ix].Qw=nv;J0[ix].Qx=si;}}}Vf J0.Xc)Zd{}Zr J0 Yj>MAX_ST){Kd(J0.Yl,J0.Yl+MAX_ST,J0.Qp,[](Zh St&a,Zh St&b){Zd a.Qw>b.Qw;});J0.Wa(MAX_ST);}Hh[W7.reserve(J0 Yj)Zi Z4&v:J0)Hh[W7.emplace_back(v.X1,v.Qx);}Z4&fin=lay[N&1]Zr fin.Xc)Zd{}Y8 bi Q2 i=1;i<Ws fin Yj;++i)if(fin[i].Qw>fin[bi].Qw)bi=i;Z7>ord(N)Y8 ci=bi;Uf=N;k>=1;--k){ord[k-1]=Hh[k][ci].W2;ci=Hh[k][ci].Xx;Pb ord;}Vg Zy=V6;Zb it=0;it<5 Bf;++it Cq));Z4 p=Q4=V5 Vg prevBest=Wc;Ll,0.5*(V6+Zy));Yx it>=1&&fabs(Wc-prevBest)<Wm)Xf}Ts ice(Zp&,RNG&,Za)Y8 main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Vb TL=atof(envs("ROUTE_TL","4.75"));RNG Vc(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);readAll();N Pj;L0=Xv;B=Xv;Qv.Wa(N);O.Wa(N);L9.Wa(N);POUT.Wa(N);Bn=0;Uj){Qv[i]=readReal();O[i]=Xv;L9[i]=Xv;POUT[i]=Xv;Bn+=Qv[i];C4+=L9[i]*L0+O[i]*POUT[i];}SR.assign(Zq)N*N,0)Pz]=Y0 Cd,100000u)Pz]|=Y0 Cd,1000u)<<17;Zc M Pj;K9.W5,{});Uc.W5,{})Yz e=0;e<M;e++Qz Pj-1,v Pj-1;K9[u].K5;V1.Zm u);}lo.Wa(N);hi.Wa(N);Uj){lo[i]Pj-1;hi[i]Pj-1;}U=Bn+100.0*(Hs);Xn=V6/Le)B;Pd;Uj)Ck}Vg maxRowS Q2 Um<N;a++Qh m Q2 H0<N;b++)m=Xi m,sv(Qr);maxRowS+=m;}Te=Xi V6,Bn+0.7*maxRowS);toll=.15;slotPrices();He(V6/Te);U5;Cv>Q6;Z7>edf=K3[](Zc,W8 Vt(v);}Ls edf.Xc||!Xj(edf)){Ua none(N,0);edf.clear();edfFrom(none,0,&edf);}Pl"edf",edf}Ls N>1)Pl"sidney",Q5(sidneyOrder(Y0 TL*0.14,Zn+0.55)))}Ls N>1)Pl"nn",K3[](Zc X1,W8 X1<0?1e-9*Vt(v):wEdge(Pk;})})Vg Qt=Pf(N>1&&N<=600)Pl"cc",Q5(cycleCoverPath(Qt))}Ls N>10)jointSeeds(Q6,Vc,TL*0.13);Zp Wy;Yu have=Zs Za bestSeedF=-Z8;ll Wj=numeric_limits<ll>::Xi)Zi Z4&[name,p]:Q6 Y1!Xj(p))Zf ll c=V5 Vg f=scoreF(p);Yu better=!have||(c<=B&&(Wj>B||f>bestSeedF))||(c>B&&Wj>B&&c<Wj)Zr better){Wy.U4 p);have=Ho bestSeedF=f;Wj=c;}Vf!have Y1!Xj(edf))Zd 1;Wy.U4 edf);}Yr(Wy);Yu exact=N<=10&&smallSearch(Wy,TL*0.8)Zr N>=2&&!exact){exactBudget(Wy)Zr N<=15)exactBitmaskDP(Bh 0.30,Zn+0.6));Vk exactWindowDP(Bh 0.25,Zn+0.45
)Ls Wy.Xb>B){Hn(Wy,Vc,7,1,1e10,TL*0.2)Yz Js=0;Js<8&&Wy.Xb>B&&Zn<TL*0.18;++Js)mergeChains(Wy,Vc,0,N,1e6)Yz restart=0;Wy.Xb>B&&Zn<TL*0.96;++restart){Zp Tr=Wy;if(restart%3==1){Zh Z4&p=Q6[Zu(Q6 Yj)].Xx;if(Xj(p))Tr.U4 p);}budgetPhase(Tr,Vc,Y0 TL*0.96,Zn+TL*0.065)Ls Tr.Xb<Wy.Xb)Wy=Lx(Tr)Zr Wy.Xb>B)Hn(Wy,Vc,7,1+Zu(5),1e10,TL*0.96);}}Yr(Wy);{Zc mobility=0;U8)mobility+=hi[i]-lo[i]Vg cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;anneal(Wy,Vc,TL*(N<50?.962:cutoff),.7);Wy=Xa?Wy:Ja;if(N>=50&&!Xa Qh tm=Zn Zr Kl)net.solve(Bh.945,tm+TL*0.05));buildNetEdges()Vg preBF=Wc;Ze Band w;w.apply(Wy,Vc,TL*.98)Zr Kl&&Wc>preBF+Wm&&Zn<TL*.990){Wy=Ja;net.solve(Bh.992,Zn+TL*0.015),Tt,Kl-960));}}}Zp s=Xa?Wy:Ja;polish(s,TL*0.994)Zr!Xa&&Zn>=TL*.994&&Zn<TL){s=Ja;polish(s,TL);}}ice(Wy,Vc,TL);Q0&out=Xa?Wy.p:Ja.p;string buf Qj){buf+=to_string(out[Bp?Hs-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;Ts ice(Zk,RNG&r,Za Ks Y1!Kl||Xa||Zn>=Ks)Zd;s=Ja;Zo w;Uy(w.Ul,N,4);w.U4 s)Vg Jx=Vp;Qb=3*Jx;Ui=layers;Zb reps=0;Zn<Ks;reps++){stepK=invK=1+Uq(12);nextK=4*stepK*(1+Uq(GAP))Yz it=0;it<64;it++){Ud m Zr!quick(s,r,m)V3 x=Vx,1)Zr x<=-Qb||!Yq,m)J3 x>0&&Lc(Wu){X5;}Yx!Jv(s,w,m,x,1.,1.,Ui)J3 Xj(Z3)){s.U4 Z3);Yi}s=Ja;w.Va=0;w.U4 s);}tick++;}}
