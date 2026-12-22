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
#define Zq ;if(
#define Zr (size_t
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
#define Z5 s.invQG
#define Z6 Zb v=0;v<N;
#define Z7 Zg<Zc
#define Z8 Ze inline
#define Z9 numeric_limits<Za>::infinity()
#define Ya ){Zc
#define Yb Zb i=0;i
#define Yc Zd Zs
#define Yd Ze void
#define Ye Zb u=0;u<N;u++)
#define Yf Zb u=0;u<N;u++
#define Yg Zk,Zh Move&m
#define Yh s.pos
#define Yi .size()
#define Yj [505]
#define Yk begin()
#define Yl offerBest(s);
#define Ym s.PO
#define Yn Zb k=0;k
#define Yo Zb u=0;u<N;
#define Yp void
#define Yq Zd true;
#define Yr struct
#define Ys bool
#define Yt Zh Zk
#define Yu s.PP
#define Yv ;Zb
#define Yw offerBest
#define Yx width
#define Yy ){if(
#define Yz min(
#define Y0 Zb k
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
#define Xb BEST.p.empty()
#define Xc cost
#define Xd empty()
#define Xe weight
#define Xf distance
#define Xg right
#define Xh break;
#define Xi )Zf Zc
#define Xj Ya a=m.a,b=m.b,c
#define Xk max(
#define Xl INV_B
#define Xm recent
#define Xn impossible
#define Xo 524287)
#define Xp __builtin_ctzll
#define Xq value
#define Xr diff
#define Xs fraction
#define Xt mainPass
#define Xu Zb j=0;j
#define Xv __builtin_ctz
#define Xw readInt()
#define Xx second
#define Xy m.type
#define Xz start
#define X0 front
#define X1 last
#define X2 left
#define X3 Z4[k]
#define X4 validOrder
#define X5 side
#define X6 int16_t
#define X7 preferred
#define X8 forbidden
#define X9 RNG&rng
#define Va Zh Za
#define Vb rng.Y4()
#define Vc rng
#define Vd total
#define Ve iters
#define Vf Ze Za
#define Vg Ze Zc
#define Vh }if(
#define Vi ;Za
#define Vj 131071)
#define Vk -0.002*rv
#define Vl scale
#define Vm else
#define Vn delta
#define Vo netEdgeTotal
#define Vp hi[v]
#define Vq [&](Zc
#define Vr &65535
#define Vs applyMove(s,m)
#define Vt mask
#define Vu >>17)
#define Vv smithRatio
#define Vw before
#define Vx lo[v]
#define Vy PIN[v]
#define Vz considerRoute
#define V0 Zh Zc
#define V1 Yh[v]
#define V2 Yv a=0;a
#define V3 pred[v]
#define V4 1.0/Xk 1.0,Qsum+
#define V5 )Zf Za
#define V6 fullCost(p)
#define V7 1.0
#define V8 slope
#define V9 Zg<char>
#define Ua a=0;a
#define Ub pred
#define Uc coalFwd
#define Ud constexpr Zc
#define Ue m.c
#define Uf x=Z4[a],y=Z4
#define Ug m.a
#define Uh Z6 v++)if
#define Ui Yb<N;i++
#define Uj Move
#define Uk __builtin_popcount
#define Ul deltaF(s,m
#define Um (IN[IP++]-'0')
#define Un frac
#define Uo clamp(
#define Up dGi;s.Ei+=m.dEi;s.syncGE(
#define Uq coalBwd
#define Ur units
#define Us chain
#define Ut Z6++v
#define Uu Za Zy,Za Zx
#define Uv Ym[b]-Ym[a]
#define Uw .001+38*Yz.01,Z5)
#define Ux s.at
#define Uy Z4[i
#define Uz prepareIncoming()
#define U0 Yu[b]-Yu[a]
#define U1 accepted
#define U2 makeCandidates()
#define U3 r.Z2
#define U4 IN[IP]==
#define U5 v:succ[u]
#define U6 Yb<N;++i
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
#define Wq Z8 Ys
#define Wr ;}Zc
#define Ws Y0=a;k<b;k++
#define Wt deltaBlock(s,m)
#define Wu Vy+O[v]*POUT[v]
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
#define W6 ){Za
#define W7 assign(N
#define W8 Zp::Xf
#define W9 k+1]
#define Qa s,m)
#define Qb Zc v){Zd
#define Qc Xc+=m.dC;s.Gi+=m.Up)
#define Qd rebuild
#define Qe prevDepth
#define Qf costPrice
#define Qg incumbent
#define Qh candidate
#define Qi 1ULL<<
#define Qj .jobs
#define Qk Vc.uni()
#define Ql ;Yn<N;k++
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
#define Q0 Zh Z7>
#define Q1 ;memmove(p
#define Q2 cutoff=Xk 0.,ans.Wn-noise)-center
#define Q3 solveLinear(V8,Zy)Zq p.Xd)Xh ll c
#define Q4 repairToward
#define Q5 seeds
#define Q6 alpha
#define Q7 prior
#define Q8 feasibleMove
#define Q9 from
#define Ja shift
#define Jb dueOrder
#define Jc layer
#define Jd selected
#define Je m.dGi
#define Jf Zc((
#define Jg m.dEi
#define Jh m.b
#define Ji Xm.Y2
#define Jj )Zh{Zd
#define Jk u,v)
#define Jl need[v]
#define Jm solveLinear=[&](Za V8,Za Zy)->Z7
#define Jn >>19)
#define Jo alternatives(s);U2;initQ(Zt);Uz
#define Jp pass
#define Jq BEST
#define Jr edgeScale
#define Js coin
#define Jt span
#define Ju available
#define Jv mustFresh
#define Jw nxtL
#define Jx Ya v
#define Jy Y5){Zd
#define Jz Z4.data()
#define J0 s,Vc,m
#define J1 Zn>=Zz)Zd
#define J2 refreshValues(s);refreshBad(s)
#define J3 v=0;Y7'9')v=v*10
#define J4 x=Z4[p1],y=Z4[p2
#define J5 Yg Xj=m.j,d=Ue+1
#define J6 bestV
#define J7 PREFN
#define J8 nth_element
#define J9 short
#define Ka netEdgeFreq
#define Kb netStrength
#define Kc job
#define Kd Ze Z7
#define Ke Ze Ys
#define Kf lo[u]
#define Kg b=0;b
#define Kh r.Y4()
#define Ki Zi Zw i=0;i
#define Kj ;Zh Zj M=0x1FFFFu;Je=Jf n1&M)
#define Kk 56&15)<activeP&&na)u=active[(
#define Kl .001
#define Km Mask
#define Kn m.dC
#define Ko p[k]
#define Kp O[v]
#define Kq Yh[u]
#define Kr w=0;w<W;w++
#define Ks y==x||y==x+1)Yc
#define Kt changed
#define Ku .000002
#define Kv ranking
#define Kw choices
#define Kx scheduleBy(
#define Ky (Zj)
#define Kz Zm v)
#define K0 Zk,Zp&w
#define K1 Xm.Y4[u][
#define K2 Zy=Yz 1e6,Zy*2.5+0.5);Y1 Zy
#define K3 succ
#define K4 flow
#define K5 remCount
#define K6 lambda
#define K7 precedenceSwap
#define K8 edgePrices
#define K9 credit
#define Ha gain
#define Hb trace
#define Hc high
#define Hd unit
#define He generation
#define Hf minbin
#define Hg improved
#define Hh costWeight
#define Hi frontierSearch
#define Hj (Za
#define Hk true;
#define Hl Za Zz
#define Hm ~0ULL
#define Hn back()
#define Ho N-1
#define Hp template<class
#define Hq net.n
#define Hr Xt&&Zt
#define Hs Qw.Vd
#define Ht N;++k
#define Hu crossed[u]
#define Hv bitOf[k]
#define Hw pair<Zc,Zc
#define Hx temp+(b-a)
#define Hy Ya p1=Ug,p2=Ue
#define Hz Uj m Zq!propose(J0)V5 d=Ul
#define H0 ;Jg=Jf n1 Vu+(n2 Vu+(n3 Vu
#define H1 Jg+=Jf t Vu+(z Vu)-Jf l Vu
#define H2 Wo>=0?Wo:coins[Vb&4095]/Wb
#define H3 (branch?Xx:Z1)
#define H4 Hj)Gi*0.001;E=Hj)Ei*0.001
#define H5 Zh Yg Xj=Ue,lenA=b-a,lenB
#define H6 seen
#define H7 ==0
#define H8 >>16
#define H9 ){Z3
#define La s.Xc
#define Lb ]Zq v<0)Yc
#define Lc Yt,RNG&r,Uj&m
#define Ld ;Zj e=Zl[x][y]
#define Le PIN
#define Lf ctx
#define Lg ANC_W
#define Lh indeg
#define Li place
#define Lj fresh
#define Lk merit
#define Ll extension
#define Lm chainStep
#define Ln )Zq
#define Lo Z8 Za
#define Lp Yc Zc
#define Lq dest]
#define Lr Zg<Za
#define Ls std::move
#define Lt refresh(s
#define Lu Z4.Yk
#define Lv Zy,Zx
#define Lw tableQ[u]
#define Lx [i])
#define Ly i][j]
#define Lz Zc(Le Lx,X6(lo Lx,X6(hi Lx
#define L1 Vq i,Zc j
#define L2 -Jf o1 Vu+(o2 Vu+(o3 Vu
#define L3 Zq t>Zz)Xh Za Un=(t-Xz)
#define L4 w=Xk 0,Xk LOK[j]-sh,HIK
#define L5 V7)Zy=Xk V7,0.5*(V7+Zy)
#define L6 ANC_BS
#define L7 DESC_BS
#define L8 placed
#define L9 listSchedule
#define Ta QG_EST
#define Tb feasibleSwap
#define Tc gammaX
#define Td old
#define Te update
#define Tf reverse
#define Tg origin
#define Th retried
#define Ti stop
#define Tj target
#define Tk soft
#define Tl closeWindows
#define Tm stride
#define Tn touched
#define To attempt
#define Tp Xk 0
#define Tq logq(G
#define Tr )if(
#define Ts 0;Za
#define Tt ;}Vm
#define Tu Ue+1
#define Tv tax[Wk
#define Tw Jh-Ug,y=Tu-Jh,t Yj Zq x
#define Tx .002*rv
#define Ty minv[j]
#define Tz )Zf if(
#define T1 invQ[v]
#define T2 a<0||b
#define T3 Ug=a;Jh
#define T4 Us[1]Qj
#define T5 Uh(rem[v]
#define T6 w[Zr)a*n+nxt
#define T7 Ya L4[j]+sh));mx=Xk mx
#define T8 V0 W3=1<<N;Zg<ll>Lf(W3
#define T9 rev
#define Ba bid
#define Bb gap
#define Bc }Yd
#define Bd ++Ya
#define Be -Ym
#define Bf i+1
#define Bg Yz TL*
#define Bh &&Zn<Zz
#define Bi (1<<v)
#define Bj BADA[U3(W0)]
#define Bk p+x,Xa*y)
#define Bl s.Qd(Ug,Ue);
#define Bm SR[Zr)a*N+b]
#define Bn Je+=Jf t&Vj+(z&Vj)-Jf
#define Bo Qsum
#define Bp 0.0
#define Bq mirrored
#define Br canBeAdj
#define Bs priority
#define Bt incoming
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
#define Cb -Yu
#define Cc Yj Yj
#define Cd readMilli()
#define Ce 0;if
#define Cf Yt,X9
#define Cg -1;Za
#define Ch BESTV[a]
#define Ci Yv m=1;m
#define Cj (e&Xo*Kl*Z5
#define Ck data0[i]={Zc(O Lx,Lz
#define Cl i=Ho;i>=0;i--Qz=topo
#define Cm Ki<q Yi;i++)for(Z3&e
#define Cn 7)<oldP&&Ji>=4){v=K1
#define Co ;Ut)Zb u:V3)Jl|=1<<u
#define Cp t,Xa*x)Tt{Qt(t,Bk Q1
#define Cq j++T7,w);sum+=w*Xe[j
#define Cr W6 V8=V4(Xb?s.G:Jq.G
#define Cs add
#define Ct ans
#define Cu skipWs()
#define Cv (Ve&8191)H7
#define Cw Zg<pair<string,Z7>>
#define Cx ++Jp){U6 W6 Z1=-1e6
#define Cy e.cap>Wl&&lvl[e.to]
#define Cz Jf o1&M)+(o2&M)+(o3
#define C0 [i]-res[j]:Xe[Ly-Ba
#define C1 Yc Xy=2;T3=b;Ue=d-1
#define C2 ;Bn l&Vj+(h&Vj);H1+
#define C3 Vz(s,p)Zq c>B)K2>L5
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
#define Pf };Yr
#define Pg w.Y6
#define Ph =U7 Xw
#define Pi X1,v)
#define Pj Q5.Zm{
#define Pk k-1]
#define Pl t-1]
#define Pm Uy-1]
#define Pn w.Vn(s
#define Po (k<64?a:b)
#define Pp ready.push({Vp,v})
#define Pq *Xl,-0.5*Vl,2.0*Vl
#define Pr Yv X5=0;X5<2;X5 Bd
#define Ps Jy(T2<0)?Bp:Hj)(Bm
#define Pt Yy!(k&3)&&Zn>Ti)Xh
#define Pu Y0=Ho;k>=0;--k){Ko
#define Pv p=Jz+Ug,x=Tw<y){Qt
#define Pw x=Jp%2?Ba[i]:res[i
#define Px ;Zj l=sr(x,v),h=sr
#define Py ,z=sr(y,v)C2(h Vu)
#define Pz Ki<Zr)N*N;i++)SR[i
Yr RNG{Zv s;explicit RNG(Zv x):s(x?x:88172645463325252ULL){}Zv Y4(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Za uni(){Zd(Y4()>>11)*(V7/9007199254740992.0)Wr Z2(Zc n){Zd U7(((Y4()W5*(Zv)Ky n)W5;}};Ze Zh char*envs(Zh char*k,Zh char*d){Zh char*v=getenv(k);Zd v?v:d;}Ze V9 IN;Ze Zw IP=0;Yd readAll(){IN.U8(1<<22);Zw Wv=0 Zi;;Yy Wv==IN Yi)IN.U8(IN Yi*2);Zw r=fread(IN.data()+Wv,1,IN Yi-Wv,stdin)Zq r==0)Xh Wv+=r;}IN.U8(Wv);IN.Zm 0);Bc Cu{Y8 IN[IP]&&(U4' '||U4'\n'||U4'\r'||U4'\t'||U4'\v'||U4'\f'))IP++;}Ze ll Xw{Cu;ll J3+Um;Zd v;}Ze Zj Cd{Cu;Zj J3+Ky Um;v*=1000;if(U4'.'){IP++;Zj Vl=100;Y7'9'){v+=Vl*Ky Um;Vl/=10;}Pb v;}Vf readReal(){Cu Vi J3+Um Zq U4'.'){IP++Vi f=0.1;Y7'9'){v+=Um*f;f*=0.1;}Pb v;}Vg N;Ze ll L0,B;Ze Lr>Qv;Ze Zg<ll>O,Le,POUT;Ze Zg<Zj>SR;Ze Zg<Z7>>K3,Ub;Kd>lo,hi;Vf Bo,U;Z8 Zj sr Jy(T2<0)?0u:Bm;}Lo sv Ps&0x1FFFFu)*0.001;}Lo rv Ps Vu*0.001;}Lo logq(Za G){Zd U==0?Bp:log(Xk Bo+G,Wl));}Vf Xl=V7;Lo dlogqFast(Za G,Za invQG,Za dG Yy U==0)Zd Bp;if(invQG>V7||Bo+G+dG<V7)Zd Tq+dG)-Tq)Vi x=dG*invQG;if(x>=0.05||x<=-0.05)Zd Tq+dG)-Tq);Zd x*(V7-x*(0.5-x*(V7/3.0-x*0.25)));}Lo fastAccept(Za z W6 zc=z>-20.0?z:-20.0;zc=zc<Bp?zc:Bp;int32_t U9=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Qt(&r,&U9,sizeof r)Vi v=z>-20.0?Hj)r:Bp;Zd z>=Bp?V7:v;}Ke Bq;Ze ll C4;Ze ll fullCost(Q0&p){ll Lf=0,c=C4;Zb a:p){c+=Le[a]*Lf;Lf+=O[a];Pb c;Bc fullGEi(Q0&p,ll&Gi,ll&Ei){Gi=Ei=0;Yn+1<N;k++){Zj v=SR[Zr)Ko*N+p[W9];Gi+=v&0x1FFFFu;Ei+=v>>17;}Bc fullGE(Q0&p,Za&G,Za&E){ll Gi,Ei;fullGEi(p,Gi,Ei);G=H4;}Vf scoreF(Q0&p W6 G,E;fullGE(p,G,E);Zd Tq)-Hj)V6/Hj)B-0.002*E;}Ke X4(Q0&p Yy(Zc)p Yi!=N)Yc Z7>Wx(N,-1)Ql Yy Ko<0||Ko>=N||Wx[Ko]!=-1)Yc Wx[Ko]=k;}Ye{if(Wx[u]<Kf||Wx[u]>Qq)Yc Zb U5)if(Wx[u]>=Wx[v])Yc}Yq}Yr Data{Zc o,p;X6 e,l;};Ze Data data0 Yj;Kd>topo;Vg Lg=0;Ze Zg<Zv>L6,L7;Wq isAnc Jy(L6[Zr)a*Lg+(b>>6)]>>(b&63))&1ULL;}Wq hasInter Y5){Zh Zv*da=&L7[Zr)a*Lg],*ab=&L6[Zr)b*Lg]Yv w=0;w<Lg;++w)if(da[w]&ab[w])Yq Yc}Wq Br Jy a!=b&&!isAnc(Qs&&Xk lo[a]+1,lo[b])<=Yz hi[a]+1,hi[b])&&!hasInter(Qs;Bc Pd{Z7>Lh(N,0);Ye Zb U5)Lh[v]++;topo.clear();Z7>st;Ye if(!Lh[u])st.Zm u);Y8!st.Xd Qz=st.Hn;st.pop_back();topo.Zm u)Yv U5 Tr--Lh[v]H7)st.Kz Wr W=(N+63)/64;Lg=W;Zg<Zv>desc(Zr)N*W,0),anc(Zr)N*W,0)Yv Cl[i]Yv U5){desc[Zr)u*W+v/64]|=Qi(v%64)Yv Kr)desc[Zr)u*W+w]|=desc[Zr)v*W+w];}}Ui Jx=topo[i]Yv u:V3){anc[Zr)v*W+u/64]|=Qi(u%64)Yv Kr)anc[Zr)v*W+w]|=anc[Zr)u*W+w];}}L6=anc;L7=desc;Z3 members=[&](Zh Zg<Zv>&bs,Zc u){Z7>out;Zb Kr){Zv x=bs[Zr)u*W+w];Y8 x Ya b=Xp(x);out.Zm w*64+b);x&=x-1;}Pb out;}Yv round=0;round<4;round++){Ys Kt=Zs Zb Cl[i];Z7>d=members(desc,u)Zq d.Xd)Zf Z7>hs;Ca:d)hs.Zm Vp);sort(hs.Yk,hs.Qr)Y9 Z1=Qq Zi Zw k=0;k<hs Yi;k++)Z1=Yz Z1,hs[k]-U7(k+1)Ln Z1<Qq){Qq=Z1;Kt=Hk}}Ui Jx=topo[i];Z7>a=members(anc,v)Zq a.Xd)Zf Z7>ls;Zb u:a)ls.Zm Kf);sort(ls.rbegin(),ls.rend())Y9 Z1=Vx Zi Zw k=0;k<ls Yi;k++)Z1=Xk Z1,ls[k]+U7(k+1)Ln Z1>Vx){Vx=Z1;Kt=Hk}Vh!Kt)Xh}}Ke edfFrom(Zh V9&L8,Zc Xz,Z7>*out=nullptr){Z7>Lh(N,0);Ye if(!L8[u])Zb U5)Lh[v]++;Zg<Z7>>bucket(N+1);priority_queue<Hw>,Zg<Hw>>,greater<Hw>>>ready;Z3 release=Vq v,Pc Yy Vx<=k)Pp;Vm bucket[Vx].Kz;};Ye if(!L8[u]&&Lh[u]H7)release(u,Xz)Yv k=Xz;k<N;k++){Ca:bucket[k])Pp;bucket[k].clear(Ln ready.Xd)Yc Z3[h,v]=ready.top();ready.pop(Ln h<k)Yc if(out)out->Kz Yv w:K3[v]Tr--Lh[w]H7)release(w,k+1);}Yq}Hp Priority,class OnPick>Kd>L9(Priority Bs,OnPick onPick){Z7>Bt(N),due(N),Wm;V9 L8(N);Ut){Bt[v]=V3 Yi;++due[Vp];}Yn<Ht Ya Y2=0,cut=k Zi;cut<N;++cut){Y2+=due[cut]Zq Y2>=cut-k+1)Xh}Zc Z1
=-1,X1=k?Wm.Hn:Cg Xq=-Z9;Ut Yy L8[v]||Bt[v]||Vx>k||Vp>cut||Vp<k V5 x=Bs(Pi Zq x>Xq){Z1=v;Xq=x;}Vh Z1<0)Zd{};Wm.Zm Z1);L8[Z1]=1;--due[hi[Z1]]Yv v:K3[Z1])--Bt[v];onPick(Z1);Pb Wm;}Kd>Kx Zh function<Za(Zc,Zc)>&Bs){Zd L9(Bs,[]U7{});}Kd>Q4(Q0&desired){Z7>Qm(N)Ql)Qm[desired[k]]=k;Zd Kx Vq,Qb-Hj)Qm[v];});}Vf Ta=V7;Lo wEdge Jy sv(Qs-0.002*Ta*rv(Qs;}Vf Vv(Qb Kp==0?1e18:Hj)Vy/Hj)Kp;}Yr Dinic{Yr E{Zc to;Za cap;Zc T9;};Zg<Zg<E>>g;Z7>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Yp Cs Y5,Za c){g[a].Zm{b,c,U7 g[b]Yi});g[b].Zm{a,0,U7 g[a]Yi-1});}Ys bfs(Zc s,Zc t){fill(lvl.Yk,lvl.Qr,-1);lvl[s]=0;Z7>q{s}Cm:g[q[i]]Tr Cy<0){lvl[e.to]=lvl[q[i]]+1;q.Zm e.to);Pb lvl[t]>=0;}Za dfs(Zc v,Zc t,Za f Yy v==t)Zd f;Zb&i=it[v];i<U7 g[v]Yi;i++){E&e=g[v][i]Zq Cy==lvl[v]+1 W6 d=dfs(e.to,t,Yz f,e.cap)Ln d>Wl){e.cap-=d;g[e.to][e.T9].cap+=d;Zd d;}}Pb 0;}Za K4(Zc s,Zc t W6 f=0;Y8 bfs(s,t)){fill(it.Yk,it.Qr,0);Y8 Za d=dfs(s,t,1e300))f+=d;Pb f;}V9 sourceSide(Zc s){V9 H6(g Yi,0);Z7>q{s};H6[s]=1 Cm:g[q[i]]Tr e.cap>Wl&&!H6[e.to]){H6[e.to]=1;q.Zm e.to);Pb H6;}};Kd>Bu(Zh V9&inSet){Z7>X2(N,0);Uh(inSet[v])Zb u:V3)if(inSet[u])X2[v]++;priority_queue<pair<Za,Zc>>pq;Uh(inSet[v]&&!X2[v])pq.push({Vv(v),-v});Z7>out;Y8!pq.Xd Jx=-pq.top().Xx;pq.pop();out.Kz Yv w:K3[v]Tr inSet[w]&&--X2[w]H7)pq.push({Vv(w),-w});Pb out;}Kd>sidneyOrder(Hl){V9 rem(N,1)Y9 K5=N;Z7>out;Y8 K5>0 Bh){Z7>avail;T5){Ys ok=Hk Zb u:V3)if(rem[u]){ok=Zs Xh}if(ok)avail.Kz Wr zero=-1;Ca:avail)if(Kp==0){zero=v;Xh}if(zero>=0){out.Zm zero);rem[zero]=0;K5--;Zf}Zc J6=avail[0]Yv v:avail)if(Vv(v)>Vv(J6))J6=v;V9 A(N,0);A[J6]=1;Za K6=Vv(J6),Vl=1;T5)Vl+=Vy+K6*Kp Yv iter=0;iter<40;iter Bd s=N,t=N+1;Dinic d(N+2)Vi Wx=0;T5 W6 w=Vy-K6*Kp Zq w>0){d.Cs(s,v,w);Wx+=w;}Y1 w<0)d.Cs(v,t,-w)Yv u:V3)if(rem[u])d.Cs(v,u,1e300);}Za f=d.K4(s,t)Zq Wx-f<=1e-9*Vl)Xh V9 X5=d.sourceSide(s),C(N,0)Vi sp=0,so=Pe cnt=0;T5&&X5[v]){C[v]=1;sp+=Vy;so+=Kp;cnt++;Vh!cnt||so<=0)Xh Za nl=sp/so;if(nl<=K6*(1+Wl))Xh K6=nl;A=C;}Z7>part=Bu(A)Yv v:part){out.Kz;rem[v]=0;K5--;}Vh K5>0)Ca:Bu(rem))out.Kz;Zd out;Bc jointSeeds(Cw>&Q5,X9,Hl){Zg<ll>extra(N*N),initial(N);Yo++u)Ut){ll inversion=Xk 0LL,Kp*Le[u]-O[u]*Vy);extra[u*N+v]=inversion;initial[v]+=inversion;}Va prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zi Za Zy:prices Yy Zn>Zz)Xh Z3 loss=initial;Z3 Xq=Vq X1,Qb wEdge(Pi/Ta-Zy*Za(loss[v])/B+0.04*Qk/N;};Z3 picked=Vq u){Ut)loss[v]-=extra[u*N+v];};Z3 Wm=L9(Xq,picked)Zq X4(Wm))Pj"joint",Ls(Wm)});}}Kd>assignment(Zh Lr>&w,Zc n,Za sign){Va INF=Z9;Lr>u(n+1,0),v(n+1,0),minv(n+1);Z7>p(n+1,0),way(n+1,0);V9 used(n+1)Yv i=1;i<=n;i++){p[0]=i;Zc j0=0;fill(minv.Yk,minv.Qr,INF);fill(used.Yk,used.Qr,0);do{used[j0]=1;Zc i0=p[j0],j1=Ts Vn=INF;Va*Qn=&w[Zr)(i0-1)*n]Yv j=1;j<=n;j++Tr!used[j]W6 Wy=sign*Qn[j-1]-u[i0]-v[j]Zq Wy<Ty){Ty=Wy;way[j]=j0;Vh Ty<Vn){Vn=Ty;j1=j;}}Xu<=n;j++Tr used[j]){u[p[j]]+=Vn;v[j]-=Vn Tt Ty-=Vn;j0=j1;}Y8 p[j0]!=0);do{Zc j1=way[j0];p[j0]=p[j1];j0=j1;}Y8 j0);Pb p;}Kd>cycleCoverPath(Za&Qu Ya n=N+1;Va FORBID=-1e7;Lr>w(Zr)n*n,FORBID)V2<N;a++)Zb Kg<N;b++Yy!Br(Qs)Zf w[Zr)a*n+b]=wEdge(Qs;}Z6 v++Yy Vx==0)w[Zr)N*n+v]=Ce(Vp==Ho)w[Zr)v*n+N]=0;}Z3 p=assignment(w,n,-1);Z7>nxt(n)Yv j=1;j<=n;j++)nxt[p[j]-1]=j-1;Qu Ww Ua<n;a++)Qu+=T6[a]];Z7>cyc(n,-1);Z3 label=[&](){fill(cyc.Yk,cyc.Qr,-1)Y9 c Ww s=0;s<n;s++Tr cyc[s]<0 Ya x=s;Y8 cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;Pb c;}Y9 ncyc=label();Y8 ncyc>1 W6 Z1=-Z9;Zc ba=-1,bb=-1;Zb Ua<n;a++W6 wa=T6[a]]Yv b=a+1;b<n;b++Tr cyc[a]!=cyc[b]W6 g=T6[b]]+w[Zr)b*n+nxt
[a]]-wa-w[Zr)b*n+nxt[b]]Zq g>Z1){Z1=g;ba=a;bb=b;}}}Qo(nxt[ba],nxt[bb]);ncyc=label();}Z7>path;Zb x=nxt[N];x!=N;x=nxt[x])path.Zm x);Zd path;}Yr Zo{Z7>p,Wx;Zg<ll>PO,PP;ll Xc=0,Gi=0,Ei=Ts G=0,E=0,invQG=V7;Yp syncGE(){G=H4;invQG=(Bo+G>=V7)?(V7/(Bo+G)):2.0;}Yp W4 Q0&perm){p=perm;Wx.W7,0);PO.W7+1,0);PP.W7+1,0);Qd(0,Ho);Xc=V6;fullGEi(p,Gi,Ei);syncGE();}Yp Qd(Zc a,Zc c){Y0=a;k<=c;k++){Wx[Ko]=k;PO[W9=PO[k]+O[Ko];PP[W9=PP[k]+Le[Ko];}}Za F(Jj Tq)-Hj)Xc*Xl-0.002*E Wr at(Pc Jj(k<0||k>=N)?-1:Ko;}Pf Uj{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z8 Yp deltaBlock(Yt,Uj&m Xj=Ue;Zc pa=Ux(a-1),x1=Z4[a],xb=Z4[b-1],y1=Z4[b],yc=Z4[c],nc=Ux(c+1);Zj o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Kj+(n2&M)+(n3&M))-Cz&M))H0)L2);ll OA=Uv,PA=U0,OB=Ym[c+1]Be[b],PB=Yu[c+1]Cb[b];Kn=OB*PA-OA*PB;}Wq precedenceBlock(H5=c-b+1;if(lenA<=lenB){Ws)Zb y:K3[X3]Ya q=Yh[y]Zq q>=b&&q<=c)Yc}}Vm{Y0=b;k<=c;k++)Zb x:Ub[X3]Ya q=Yh[x]Zq q>=a&&q<b)Yc}}Yq}Wq feasibleBlock(H5=c-b+1;Ws)if(k+lenB>hi[X3])Yc Y0=b;k<=c;k++Tr k-lenA<lo[X3])Yc Zd Y3,m);}Z8 Yp applyBlock(Yg Ya*Pv(t,p,Xa*x)Q1,Bk;Qt(p+y,Cp+y,p,Xa*x);Qt(p,t,Xa*y);}Bl}Z8 Yp deltaSwap(Yt,Uj&m Hy;Zc J4],a=Ux(p1-1),b=Z4[p1+1],c=Z4[p2-1],d=Ux(p2+1);Zj o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Kj+(n2&M)+(n3&M)+(n4&M))-Cz&M)+(o4&M))H0+(n4 Vu)L2+(o4 Vu);ll OM=Ym[p2]Be[p1+1],PM=Yu[p2]Cb[p1+1];Kn=(O[y]-O[x])*PM+O[y]*Le[x]+OM*Le[x]-O[x]*Le[y]-OM*Le[y];}Wq K7(Zh Yg Hy,J4]Yv z:K3[x]Ya q=Yh[z]Zq q>p1&&q<=p2)Yc}Zb z:Ub[y]Ya q=Yh[z]Zq q>=p1&&q<p2)Yc}Yq}Wq Tb(Zh Yg Hy,J4]Zq hi[x]<p2||lo[y]>p1)Yc Zd K7(Qa;}Z8 Yp applySwap(Yg){Qo(Z4[Ug],Z4[Ue]);Bl}Z8 Zc pickDist(X9 Yy N<=1)Zd 1;Zv r=Vb;Zj hi32=Ky(r W5,lo32=Ky r;Zc lim=(lo32<3435973837u)?Yz Ho,12):(Ho);Zd 1+U7(((Zv)hi32*Ky lim)W5;}Ze Zg<Z7>>X7;Kd>C5,J7;Vf res Yj,Ba Yj,Xe Cc,Q6,bPrice,Tc;Vg Wz;Vf tax Cc,toll;Ze ll prof Cc;Vg lowP Yj,highP Yj;Yd slotPrices(){Yf Ya l=0,n=0;ll a Yj;Uh(u!=v Yy isAnc(Jk||Vp<=Kf)++l;Y1!isAnc(v,u)&&Vx<Qq)a[n++]=Kp*Le[u]-O[u]*Vy;}sort(a,a+n);ll*p=prof[u];p[l]=0;Yn<n;++k)p[l+W9=p[l+k]+a[k]Y9 x=lowP[u]=Xk l,Kf),y=highP[u]=Yz l+n,Qq);ll Bv=*min_element(p+x,p+y+1)Yv k=x;k<=y;k++)Ko-=Bv;}Ye Z6 v Bd l=Xk lowP[u],lowP[v]-1),r=Yz highP[u],highP[v]-1)Zq l>r){Tv=1e5;Zf}Z3 f=Vq k){Zd prof[u][k]+prof[v][W9;};Y8 l<r Ya m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Vm r=m;}Tv=Xl*f(l);}Bc K8(Za t){Q6=.72;bPrice=.55;Tc=.48;Wz=4;Yo++u)Ut)Xe[Wk=Br(Jk?sv(Jk*t-Tx(Jk-toll*Tv:-1e9;Zb Jp=0;Jp<Wz;Cx,Xx=Z1;Xu<N;++j W6 q=Jp%2?Xe[j]C0[j]Zq q>Z1)Xx=Z1,Z1=q;Y1 q>Xx)Xx=q;Vh Xx<-10)Xx=Z1<-10?0:Z1;Za&Pw];x=.55*x+.45*(bPrice*Xx+(1-bPrice)*Z1);}}Bc alternatives(Yt){Zb Jp=0;Jp<2;Cx;Xu<N;++j Yy Yh[Jp%2?i:j]==1+Yh[Jp%2?j:i]V5 q=Jp%2?Xe[j]C0[j];Z1=Xk q,Z1);Vh Z1<-10 V5&Pw];x=(x+Z1)*.5;}}Bc U2{X7.W7,{})V2<N;++a H9&Qn=X7[a]Yv Kg<N;++b)if(Br(Qs)Qn.Zm b)Y9 Y2=Yz 24,Zc(Qn Yi));partial_sort(Qn.Yk,Qn.Yk+Y2,Qn.Qr,Vq x,Zc y){Zd Xe[a][x]-Q6*Ba[x]>Xe[a][y]-Q6*Ba[y];});Qn.U8(Y2);}C5.assign(Zr)N*24,0);J7.W7,0)V2<N;++a){J7[a]=U7 X7[a]Yi;Bw(X7[a].Yk,X7[a].Qr,C5.Yk+Zr)a*24);}}Yr LinkHistory{Zc Y4 Yj[16]Y9 Y2=0,slot=0;Yp save(Yt){U6)Y4[Uy]][slot]=Ux(Bf);slot=(slot+1)&15;Y2=Yz Y2+1,16);}};Ze LinkHistory Xm;Vg Uc Yj,Uq Yj;Vg trust Yj,active Yj,na;Vg rare,activeP;Vf conf,Q7;Yd updateCoalitions(Cf Yy N<4)Zd;Vf ev Yj,tmp Yj;Yb+1<N;++i Ya a=Uy],b=Uy+1];ev[i]=sv(Qs*Z5 Vk(Qs Y9 freq=0;Xu<Ji;j++)freq+=Xm.Y4[a][j]==b;trust[a]=freq;ev[i]+=conf*(Kl+40*Z5)*freq/16.;tmp[i]=ev[i];}na=0;trust
[Z4.Hn]=0;Xu<N;j++Tr trust[j]<rare)active[na++]=j;Zc qidx=((Ho)*58)/100;J8(tmp,tmp+qidx,tmp+(Ho))Vi thr=tmp[qidx]Y9 Xz=0;U6 Yy Bf==N||ev[i]<thr||i-Xz+1>=16||!Zu(16)){Y0=Xz;k<=i;++k){Uc[X3]=i-k+1;Uq[X3]=k-Xz+1;}Xz=Bf;}}}Vg BADA Yj,W0=0;Vf BESTV Yj;Yd refreshBad(Yt){Ze pair<Za,Zc>Wn Yj;Zc n=0;Yn+1<Ht Ya a=X3,b=Z4[W9 Vi v=sv(Qs*Z5 Vk(Qs;Wn[n++]={v-Xk v,Ch)-Tc*Ba[b],a};}W0=Xk 1,Yz n,N/10));J8(Wn,Wn+W0-1,Wn+n);Yb<W0;++i)BADA[i]=Wn[i].Xx;}Ke propose(Cf,Uj&m,Z0 Zt=0){Zv r0=Vb;Zj b0=Ky(r0 W5,b1=Ky r0;if(N>=5&&b0<(Zt?3650722201u:2018634629u)Ya x=U7(((Zv)b1*Ky N)W5,y;{V0 xb=Yh[BADA[((b1 H8)*Ky W0)H8]],msk=-U7((W0!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}V0 px=Z4[x];Zh Zj cs=Yz Zt?Zt:24u,Ky J7[px]);Zv r1=Vb Y9 prefDir=Ce(Zt&&Ji>=4&&(r1 W5<1073741824u Jx=Xm.Y4[px][Zu(Ji)Lb y=V1;}Y1!cs||Ky(r1 W5<687194767u)y=U7(((Zv)Ky r1*Ky N)W5;Vm{Zj k1=1u+Ky(((Zv)Ky r1*cs)W5 Y9 entry=C5[Zr)px*24+Zu(U7 k1)];y=Yh[entry&0xFFFF];prefDir=entry H8;Vh Ks Zv r2=Vb Y9 glim=(Zt||Ky(r2 W5<2576980378u)?Yz 6,N):N;Zc Bb=1+U7(((Zv)Ky r2*Ky glim)W5;Zh Ys lt=x<y;Ys sd=(r2&1ULL)!=Ce(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zq Zt&&((r2>>42)&7ULL)<3ULL Ya clen=sd?Uc[Z4[y]]:Uq[px];Bb=clen Wr a1=sd?x+1:Tp,x-Bb+1),b1p=sd?y:x+1,c1=sd?Yz Ho,y+Bb-1):y-1;Zc b2=sd?Yz x,y+Bb):Xk y+1,x-Bb+1);Xy=0;Ug=lt?a1:y;Jh=lt?b1p:b2;Ue=lt?c1:x;Wt;Yq}if(N>=3&&b1<1073741824u Ya p1=Zu(N),d=1+pickDist(Vc),p2=p1+d;if(p2>=N)Yc Xy=1;Ug=p1;Ue=p2;Jh=-1;deltaSwap(Qa;Yq}Zj rl=Ky(Vb W5 Y9 Wv=1+(rl>=2362232013u)+(rl>=3435973837u)Zq rl>=3951369912u)Wv=4+Zu(5)Y9 d=pickDist(Vc),i=Zu(N);Zh Ys fw=(Vb&1ULL)!=0;Xy=0;Ug=fw?i:i-d;Jh=fw?i+Wv:i;Ue=fw?i+Wv+d-1:i+Wv-1;if(Ug<0||Jh<=Ug||Ue<Jh||Ue>=N)Yc Wt;Yq}Wq four(Cf,Uj&m,Zc Yx,Zc C6){Zv r=Vb Y9 x=Zu(N),y Zq(r&7)<2&&W0)x=Yh[BADA[Zu(W0)]]Y9 u=Z4[x]Zq(r&24)&&J7[u])y=Yh[C5[24*u+Zu(1+Zu(Yz 12,J7[u])))]Vr];Y1(r&32)&&Ji>=4 Jx=K1 Zu(Ji)Lb y=V1 Tt y=Zu(N)Zq Ks Zc a=Yz x+1,y),c=Xk x+1,y)Y9 p=1+Zu(Yx),q=1+Zu(Yx)Zq(r&192)H7)p=Uc[Z4[y]],q=Uq[u]Zq((r>>12)&15)<(Z0)C6)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q Tt b=a+p,d=c+q;if(T2>=c||d>N)C1;m.j=c;Z3 cross=L1 Ya x=Ux(i-1),y=Ux(j-1),v=Ux(i),w=Ux(j)Px(y,w),t=sr(x,w)Py;};cross(a,c);cross(b,d);Kn=(Ym[d]Be[b])*(Yu[c]Cb[a])-(Yu[d]Cb[b])*(Ym[c]Be[a]);Yq}Wq fourPrec(Zh J5;Ws)Ca:K3[X3]Tr V1>=b&&V1<d)Yc Y0=c;k<d;k++)Ca:Ub[X3]Tr V1>=b&&V1<c)Yc Yq}Wq fourFeas(Zh J5;Ws)if(k+d-b>hi[X3])Yc Y0=c;k<d;k++Tr k+a-c<lo[X3])Lp step=d-c-(b-a)Zq step)Y0=b;k<c;k++Tr k+step<lo[X3]||k+step>hi[X3])Yc Zd fourPrec(Qa;Bc fourApply(J5;Zc temp Yj;Z3 p=Jz;Bw(p+a,p+b,temp);Bw(p+c,p+d,Hx)Q1+a+(d-c),p+b,(c-b)*Xa);Bw(temp,Hx,p+d-(b-a));Bw(Hx,Hx+(d-c),p+a);s.Qd(a,d-1);}Wq Q8(Zh Yg){Zd Xy==2?fourFeas(Qa:Xy==0?feasibleBlock(Qa:Tb(Qa;}Z8 Yp applyMove(Yg Yy Xy==2)fourApply(Qa;Y1 Xy==0)applyBlock(Qa;Vm applySwap(Qa;s.Qc;}Lo deltaF(Zh Yg,Zc phase,Za Zy=V7 Yy phase==0)Zd-Hj)Kn*Xl;Va v=dlogqFast(s.G,Z5,Hj)Je*0.001)-Zy*Hj)Kn*Xl-Hj)Jg*2e-6;Zd(La+Kn>B&&Kn>0)?-Z9:v;}Vf C7(Cf,Zc phase W6 sum=Pe cnt Ww it=0;it<4000&&cnt<600;it++){Hz,phase)Zq d<0&&isfinite(d)){sum+=-d;cnt++;}Pb cnt?(sum/cnt)/0.9:1e-6;}Ze Zo Jq;Vf Wa=-Z9;Yd Yw(Yt Yy La>B)Zd;Za f=s.F(Ln f>Wa){Wa=f;Jq=s;}Bc budgetPhase(Zk,X9,Hl){Zo Bx=s;Za T0=C7(s,Vc,0),T=T0,Wb=V7/T,Xz=Zn Zi long it=0;La>B;it++Yy(it&255)H7 W6 t=Zn L3/Xk 1e-9,Zz-Xz);T=T0*pow(1e-4,Un);Wb=V7/T;}Hz,0)Zq d<0&&Qk>=fastAccept(d*Wb)Tz!Q8(Qa)Zf Vs Zq La<Bx.Xc)Bx=s;}s=Ls(Bx);}Yr Zp{Ze Ud X8=1000000;Ys Wc=Zs Zc Vd=0,Y6 Yj={},D Yj,Wd Yj;alignas(32)X6 LOK[528],HIK[528],Xe[528];Yp adjust
(Yt){Yn<Ht Ya&w=Wd[X3];w=Uo w+(D[k]?2:-1),4,20);}W4 s);Yn<Ht)Y6[W9=Y6[k]+D[k];Vd=Y6[N];}Vg Xf(Zc v,Pc){Zd Xk{0,Vx-k,k-Vp});}Yp refresh(Yt,Pc Jx=X3;LOK[k]=Vx-k;HIK[k]=k-Vp;Xe[k]=Wd[v];D[k]=Xe[k]*Xf(v,k);}Yp W4 Yt){Yn<Ht)Lt,k)Wr Vw(Zh Uj&m Jj Vd?Y6[Tu]-Y6[Ug]:0;}Hp Reject>Ys run(Zc Q9,Zc to,Zc sh,Zc&Xr,Reject&We)Zh{Zb j0=Q9;j0<=to;j0+=16 Ya mx=0,sum=Ce(j0+15<=to){Zb j=j0;j<j0+16;Cq];}}Vm{Zb j=j0;j<=to;Cq];}Vh mx>8)Yc Xr+=sum;if(We(Xr))Yc}Yq}Hp Reject>Zc Vn(Zh Yg,Zc Td,Reject We)Zh{if(Wc)Zd 0;V0 a=Ug,b=Jh,c=Ue;if(Xy==2 Ya j=m.j,d=c+1,z=-Td Zq!run(a,b-1,d-b,z,We)||!run(j,c,a-j,z,We)||!run(b,j-1,d-j-b+a,z,We))Zd X8;Zd z;Vh Xy Ya Uf[c],u=Xf(x,c),v=Xf(y,a)Zq Xk Jk>8)Zd X8;Zd Xe[a]*u+Xe[c]*v-D[a]-D[c]Wr Xr=-Td;if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)Zd X8 Zq!run(a,b-1,c-b+1,Xr,We)||!run(b,c,a-b,Xr,We))Zd X8;Zd Xr;}Yp Te(Zh Yg,Zc Xr Yy Wc)Zd;V0 was=Vd;Vd+=Xr;V0 a=Ug,c=Ue;if(Xy==1){Lt,a);Lt,c)Tt Y0=a;k<=c;++k)Lt,k)Zq Vd){Y0=was?a:0;k<=(was?c:Ho);++k)Y6[W9=Y6[k]+D[k]Zq was&&Xr)Y0=c+2;k<=N;k++)Y6[k]+=Xr;}}};Vf rent;Ze Va blend=0.253,alive=1.29,valuePrice=1.16;Ze Va drop=2.4;Yd rerank(Yt,Zc u Ya i=Kq,Y2=Ts r=1./(Uw)Vi Wn[24],Vl=0.002+100.0*Z5;Zc*Qn=C5.data()+24*u;Ca:X7[u]Ya j=V1,p=Ux(j-1)Vi join=sv(Jk*Z5 Vk(Jk,lost=sv(p,v)*Z5 Vk(p,v)Y9 dv=W8(v,i+(i<j)),du=W8(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Ym[j]Be[Bf],pm=Yu[j]Cb[Bf];dCv=Kp*pm-Vy*om;dCu=om*Le[u]-pm*O[u]Tt{ll om1=Ym[Bf]Be[j+1],pm1=Yu[Bf]Cb[j+1],om2=Ym[i]Be[j],pm2=Yu[i]Cb[j];dCv=om1*Vy-pm1*Kp;dCu=O[u]*pm2-Le[u]*om2;}Za penV=Vl*Yz 0.5,0.06*dv)+Uo 0.65*Za(dCv)Pq)Vi penU=Vl*Yz 0.5,0.06*du)+Uo 0.65*Za(dCu)Pq)Y9 entry=((penV<=penU?2:1)<<16)|v;Za forgone=p<0?0:lost-res[p]Vi Xq=join-rent*Tv-Tc*forgone-(1-Tc)*Ba[v]*Q6-Yz penV,penU)-Vl*(0.25*abs(i-j)/N)Zq p>=0)Xq-=Q7*Vl*(trust[p]/16.0)Zq v==X7[u].X0())Xq+=.35*Vl;Za z=join*r,reg=z-(Ba[v]+res[u])*r,di=abs(Bf-j),fee=r*Tv Vi pu=dCu*(r*Xl),pv=dCv*(r*Xl)Vi Li=Uo Yz pu+.1*du,pv+.1*dv),-1.,3.)Vi Qw=.29*Yz 8.,.2*Yz du,dv))-.74*Yz 1.,.2*du)-.54*Yz 1.,.2*dv)Vi Lj=1.9*z+3.02*reg-1.16*Xk 0.,reg)-1.18*forgone*r-1.37*Yz 1.,fee);Lj+=Qw-.4*Yz 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X7[u].X0());Lj-=alive*(p>=0?trust[p]/16.:0.);Lj-=valuePrice*(.39*Uo pu,-1.,3.)+.25*Uo pv,-1.,3.)-.24*Uo Yz pu,pv),-1.,2.)+.71*Li+.51*Uo Li,0.,2.));Xq=(1.-blend)*Xq*(r*4.9)+blend*Lj-drop*(Bf==j)Y9 k=Y2++;Y8 k&&Wn[Pk<Xq){Wn[k]=Wn[Pk;Qn[k]=Qn[Pk;--k;}Wn[k]=Xq;Qn[k]=entry;}}Vf initialExtraPrice(Yt W6 sum=Bp;Ut)sum+=abs(Za(Kp)*Yu[N]-Za(Vy)*Ym[N])*Xl;Zd Uo 0.003*N/(sum+0.1),0.45,4.0);}Vg tableQ Yj[32],slotsQ[25][32];Ze Zj Zl Cc;Yd fillQ(Zc u,Z0 sh Ya cs=Yz sh,(Z0)J7[u]);Yb<32;++i Ya h=slotsQ[cs][i];Lw[i]=cs?C5[u*24+h]:u;}Bc initQ(Z0 sh){Yb<=N;i++)Zl[i][N]=Zl[N][i]=0;Y0=1;k<=24;++k W6 prob=0,g=Pe j Ww i=1;i<=k;++i)g+=V7/i;Yb<k;++i){prob+=g/k;g-=V7/(Bf);Y8 j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Yo++u){fillQ(u,sh);Ut)Zl[Wk=(sr(Jk&Vj+((sr(Jk Vu<<19);}}Vg oldP=2,GAP=6,coalP=3;Wq quick(Cf,Uj&m){Zv r=Vb Y9 u=Jf Zv(Zj(r))*N)W5 Zq Zc(r>>Kk(r H8 Vr)*na)H8];Y1(r&3)H7&&W0)u=BADA[((r H8 Vr)*W0)H8]Y9 x=Kq,e=Lw[(r>>35)&31]Y9 v=e Vr;if(Jf r>>47)&Cn((r>>56)*Ji)>>8 Lb e=v Wr y=V1 Zq Ks Ys X2=x<y;Ys X5=((e H8)&&((r>>40)&3))?Ys(e Vu:Ys(r>>42&1)Y9 Bb=1+Jf(r>>50 Vr)*GAP)>>14)Zq Jf r>>43)&7)<coalP)Bb=X5?Uc[v]:Uq[u];{if(X5?(x+Zc(X2)<Vx-8||x+Zc(X2)>Vp+8):(y-Zc(X2)<Kf-8||y-Zc(X2)>Qq+8))Yc}Zc z=X5?y+Bb:x+1-Bb;Zc a=Ug=X2?Yz x+1,Tp,z)):y;Zc b=Jh=X2?(X5?y:x+1):Yz x,Xk y+1,z))Y9 c=X2?Xk y,Yz N,z)):x+1;Ue=c-1;Zc i=a?Z4[a-1]:N,j=Z4[b-1],k=Z4[c-
1],A=Z4[a],D=Z4[b],C=c==N?N:Z4[c];Zj g=Zl[i][D]+Zl[j][C]+Zl[k][A],h=Zl[i][A]+Zl[j][D]+Zl[k][C];Je=Zc(g&Xo-Zc(h&Xo;Jg=Zc(g Jn-Zc(h Jn;Kn=(Ym[c]Be[b])*(U0)-(Yu[c]Cb[b])*(Uv);Yq}Vg crossed Yj[6],xc Yj,scan;Vf term,Jr;Ze X6 Lk Cc;Z8 Zc By(Yt,Zc a,Zc c Qz=Z4[a-1],v=Z4[c-1],Uf[c];Zd Lk[u][y]+Lk[v][x]-Lk[u][x]-Lk[v][y];Bc pairCuts(Yt,Zc u Ya a=Kq+1,n=0,k[6]Zq a<N)Zb z=0;z<J7[u];z Bd b=Yh[C5[24*u+z]Vr]Y9 d=abs(b-a)Zq!b||d<2 Xi v=Z4[b-1],Uf[b]Y9 A=W8(x,b)+W8(y,a)Y9 B=W8(u,b-1)+W8(v,a-1)Y9 g=By(s,Qs-Zc(term*28000*Hj(d)/N+.16*Yz 9,Yz A,B)))Ln n>=6&&g<=k[5]Xi t=Yz n,5);Y8 t&&k[Pl<g)k[t]=k[Pl,Hu[t]=Hu[Pl,--t;k[t]=g;Hu[t]=y;n=Yz 6,n+1);}xc[u]=n;}Wq braid(Lc,Zc Yx,Zc C6 Qz=U3(N),x=Kq+1 Zq!xc[u]||x>=N)Lp y=Yh[Hu[U3(1+U3(xc[u]))]]Zq x>y)Qo(x,y)Zq!x||x+1>=y)Lp a=0,b=0,c=0,d=Ts Z1=-1e99;Xu<scan;j++){Zv w=Kh Y9 i=1+Jf(w W5*Yx)W5 Y9 k=(w&15)<(Z0)C6?i:1+Jf(w>>8 Vr)*Yx)H8)Y9 A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zq!A||A<0||B>=C||D>=N Xi f=w&16?By(s,A,C):By(s,B,D);ll Xc=(Ym[D]Be[B])*(Yu[C]Cb[A])-(Yu[D]Cb[B])*(Ym[C]Be[A])Vi q=f-Xc*Jr;if(q>Z1)Z1=q,a=A,b=B,c=C,d=D,Kn=Xc;Vh!a)C1;m.j=c;Z3 Cs=L1 Ya x=Pm,y=Z4[j-1],v=Uy],w=Z4[j]Px(y,w),t=sr(x,w)Py;};Cs(a,c);Cs(b,d);Yq}Vf coins[4096];Vg multiK,nShift;Wq fan(Lc,Za Wb,Za Zy,Za slack,Za&Wo){Zv a=Kh,b=Kh Y9 u=Jf Zv(Zj(a))*N)W5 Zq Zc(a>>Kk(a H8 Vr)*na)H8];Y1!(a&3)&&W0)u=BADA[((a H8 Vr)*W0)H8]Y9 i=Kq+1,e=Lw[a>>35&31],v=e Vr;if(Zc(a>>46&Cn(a>>56)*Ji>>8 Lb e=v Wr j=V1 Zq i==j||i-1==j)Yc Ys X5=e H8&&(a>>40&3)?Ys(e Vu:Ys(a>>42&1)Zq X5?W8(v,i-(i>j))>8:W8(u,j-(i<=j))>8)Lp x=i==N?N:Uy],y=!j?N:Z4[j-1];ll q=Ym[j]Be[i],p=Yu[j]Cb[i]Vi P=Xl*Zy*p,Q=Xl*Zy*q;Zc Bb=Zc(a>>43&7)<coalP?(X5?Uc[v]:Uq[u]):1+Jf(a>>50)*nShift)>>14)Y9 mn=i<j?(X5?j+1:0):j+1,mx=i<j?(X5?N:i-1):i-1;if(mn>mx)Lp k=X5?Yz mx,j+Bb):Xk mn,i-Bb);Zj l=Zl[Wk,h=Zl[u][x]+Zl[y][v];Va Vl=Z5*Kl;Za th=1/Wb,Z1=Pe kept=-1;Zb t=0;t<multiK;t Bd w=k+(X5?t:-t)Zq w>mx||w<mn)w=X5?mn+t-1:mx-t+1;if(w<mn||w>mx)Xh Zc o=w?Z4[w-1]:N,d=w<N?Z4[w]:N;Zj ge=l+Zl[y][d]+Zl[o][x],Td=h+Zl[o][d]Y9 dg=Zc(ge&Xo-Zc(Td&Xo,dr=Zc(ge Jn-Zc(Td Jn Vi Js=coins[b&4095]*th;Za z=slack+dg*Vl-dr*2e-6-(Ym[w]Be Lx*P+(Yu[w]Cb Lx*Q+Js;if(z>Z1){Z1=z;Wo=Js;kept=w;Je=dg;Jg=dr;Xh}b>>=12;Vh kept<0)Yc k=kept;Ug=Yz{i,j,k});Ue=Xk{i,j,k})-1;Jh=i+j+k-Ug-Ue-1;Kn=(Ym[k]Be Lx*p-(Yu[k]Cb Lx*q;Yq}Vg maxBlock,extendC;Ke lift(Yg,Zp&w,Za Js,Uu,RNG&r Xj=Tu;Ys Xg=b-a<c-b;if(Yz b-a,c-b)>4||c-a<3)Yc Zv keep[8]={};Z3&Qn=Xg?L7:L6;Z3 Cs=Vq v H9*p=&Qn[Lg*v]Yv z=0;z<Lg;z++)keep[z]|=p[z];}Y9 l=Xg?b:a,h=Xg?c:b;Y0=Xg?a:b;k<(Xg?b:c);k++)Cs(X3)Y9 p Yj,t Yj,n=0,f=0;Ys spread=extendC&&U3(16)<extendC;Zc Qp=-1;Zb d=0;d<h-l;d Bd k=Xg?l+d:h-d-1,x=X3;Ys force=keep[x>>6]>>(x&63)&1 Zq!force&&spread&&k==Qp){force=Hk Cs(x);Vh force Yy n>=maxBlock)Yc t[n++]=x;if(spread&&((Xg?Uc[x]:Uq[x])>1))Qp=k+(Xg?1:-1)Tt p[a+f++]=x;Vh!n||!f)Yc if(Xg){Bw(Lu+a,Lu+b,p+a+f);Bw(t,t+n,p+c-n)Tt{Tf(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Bw(Lu+b,Lu+c,p+a+n)Wr dg=0,de=0,Vn=-w.Vw(m),u=Ux(a-1),v=u;ll po=Ym[a],dc Ww i=a;i<=c;i Bd x=i==c?Ux(c):p[i],y=Ux(i);Zj j=sr(u,x),k=sr(v,y);dg+=Zc(j&Vj-Zc(k&Vj;de+=Zc(j Vu-Zc(k Vu;u=x;v=y;if(i==c)Xh Zc d=W8(x,i)Zq d>8)Yc Vn+=d*w.Wd[x];dc+=(po-Ym[Yh[x]])*Le[x];po+=O[x];Vh La+dc>B||dg*Kl*Z5-de*2e-6-Zy*dc*Xl+Js<=Zx*Vn)Yc Bw(p+a,p+c,Lu+a);s.Qd(a,c-1);La+=dc;s.Gi+=dg;s.Ei+=de;s.syncGE();w.Te(s,m,Vn);Yq}Vf Bz[65536],therm,baseNoise;Vg lenG,keepG;Ke heatBath(Lc,Za Wb,Uu,Za&Wo Ya a=(W0&&U3(4)H7)?(Yh[Bj]+1)%N:U3(N)Y9 Wv=Yz N-a,U3(16)<keepG?Uc[
Z4[a]]:1+U3(lenG))Y9 b=a+Wv,Uf[b-1],lo0=0,hi0=N-Wv;Zb i=a;i<b;i++Qz=Uy];lo0=Xk lo0,Kf-i+a);hi0=Yz hi0,Qq-i+a)Yv v:Ub[u]Tr V1<a)lo0=Xk lo0,V1+1)Yv U5)if(V1>=b)hi0=Yz hi0,V1-Wv);Vh lo0>hi0)Lp l=Ux(a-1),h=Ux(b);Z3 Xq=L1){Zj z=sr(i,j);Zd Zc(z&Vj*Z5*Kl-Zc(z Vu*2.e-6;}Vi Q6=Zy*Xl*(U0),beta0=Zy*Xl*(Uv)Vi c0=Xq(l,x)+Xq(y,h)-Xq(l,h)-Q6*Ym[a]+beta0*Yu[a];Z0 Vt=Kh Vr;Za T=therm/Wb,ss=Pe Wx=Cg Z1=c0+T*baseNoise*Bz[Kh Vr]-Yz 2.e-3,Zx*8)Yv k=lo0;k<=hi0+Wv;k++Yy(k>=a&&k<=b)||(k<a?k:k-Wv)<lo0||(k<a?k:k-Wv)>hi0 Xi i=Ux(k-1),j=Ux(k)Vi z=Xq(i,x)+Xq(y,j)-Xq(i,j)-Q6*Ym[k]+beta0*Yu[k]Vi nx=Bz[(Vt+k)Vr]*T;if(z+nx>Z1)Z1=z+nx,Wx=k,ss=nx;Vh Wx<0)Yc Ug=Yz a,Wx);Ue=Xk b,Wx)-1;Jh=Wx<a?a:b;Wt;Wo=Xk 0.,ss);Yq}Vg invK,invQ Yj[12],nr Yj;Yd Uz{Z6 v Bd n=Ts Qm[12];Ye{if(Xe[Wk<-1e6 V5 x=Xe[Wk-Q6*res[u]Y9 t=Yz 11,n)Zq n==12&&x<=Qm[11])Zf Y8 t&&x>Qm[Pl)Qm[t]=Qm[Pl,T1[t]=T1[Pl,t--;Qm[t]=x;T1[t]=u;n=Yz 12,n+1);}nr[v]=n;}}Vg layers;Vf Tg,Ll,recovery;Vf weightR,limitR,pruneR,B1;Ze array<ll,3>oldKey[24];Vg Qe;Vg tick,B2;Vf caution;Vg dead Cc;Vg nextK,stepK;Z8 Yp turn(K0,Zh Uj&m,Zc Xr Yy w.Wc){Vs;Zd Wr*Pv(t,p,Xa*x)Q1,Bk;Qt(p+y,Cp+y,p,Xa*x);Qt(p,t,Xa*y)Wr was=w.Vd;w.Vd+=Xr;Zc Xz=was?Pg[Ug]:0;ll o=Ym[Ug],r=Yu[Ug]Yv k=Ug;k<=Ue;k++Jx=X3;Z3&z=data0[v];V1=k;Ym[W9=o+=z.o;Yu[W9=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Xe[k]=w.Wd[v];w.D[k]=b*Tp,Xk l,h));Pg[W9=Xz+=w.D[k];Vh w.Vd Yy!was)fill(Pg+1,Pg+Ug+1,0)Zq!was)fill(Pg+Ue+2,Pg+N+1,Xz);Y1 Xr)Y0=Ue+2;k<=N;k++)Pg[k]+=Xr;}s.Qc;}Ke Th;Ke Lm(K0,Zh Uj&m,Za room,Uu,Zc Wz Yy Wz==Qe)Th=Zs Zc Td=w.Vw(m);oldKey[Wz]={La,s.Gi,s.Ei};Z3 no=[]U7{Yc}Y9 v=Pn,m,Td,no)Zq v==w.X8)Yc turn(s,w,m,v);room-=v*Zx;Zc cuts[3]={Ug,Ug+Tu-Jh,Tu}Y9 g=Cg low=1e5;Y0:cuts)if(k&&k<N Ya x=Z4[Pk,y=X3 Ld Vi z=Cj-.002*((e Jn*Kl)-res[x]-Ba[y]Zq z<low)g=k,low=z;Vh g>0 Qz=Z4[g-1],v=Z4[g]Y9 limit=Yz J7[u],stepK)Y9 n=Yz invK,nr[v])Vi Z1=Wz?-Ll:0.,remain=Ts B3=Wz?-Ll-limitR*B1:0.;Za ceiling=Wz?pruneR*B1:0.;Uj more,C8;Zc arg1=N,arg2=N;Zh Ys branch=Wz&&!Th;Za Xx=Z1,K9=0.;Zc Jt=limit+n;Zc trials=Jt?nextK:Pe z0=0,Wv=1;Zc a0=Z4[g-1],b0=Z4[g];Zj Td=Zl[a0][b0]Yv t=0;t<trials;t+=2 Ya z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;Zc i=g,j=g;if(z<limit)j=Yh[C5[u*24+z]Vr];Vm i=Yh[T1[z-limit]]+1;Zc Bb=Wv Zq++z0==Jt)z0=0,++Wv;if(i==j||i==j+1 Xi a=Yz i,j),b=Xk i,j)Y9 xi=i==g?a0:Pm,yi=i==g?b0:i==N?N:Uy],xj=j==g?a0:j?Z4[j-1]:N,yj=j==g?b0:Z4[j];Zj one=Zl[xi][yj],two=Td+(i==g?Zl[xj][yj]:Zl[xi][yi]);ll po=Ym[i],pp=Yu[i],O2=Ym[j]-po,P2=Yu[j]-pp;Zc k0=i>j?Xk a+1,b-Bb):Tp,a-Bb),k1=i>j?Yz b-1,a+Bb):Yz N,b+Bb)Pr k=X5?k1:k0;if(k==a||k==b)Zf Uj h;Zc L=h.a=Yz a,k),D=Xk b,k),C=h.b=a+b+k-L-D;h.c=D-1;if(L==Ug&&D-1==Ue&&C==cuts[1]Tz!w.Wc&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8)Xi xk=k?Z4[Pk:N,yk=k<N?X3:N;Zj A=one+Zl[xj][yk]+Zl[xk][yi],Z=two+Zl[xk][yk];h.dGi=Zc(A&Xo-Zc(Z&Xo;h.dEi=Zc(A Jn-Zc(Z Jn;h.dC=(Ym[k]-po)*P2-(Yu[k]-pp)*O2;Za rem=room+h.dGi*Kl*Z5-Ku*h.dEi-h.dC*Zy*Xl;Zc d=w.Vw(h)Zq rem+Zx*d<=B3 Xi p=Pn,h,d,Vq z){Zd rem<=Zx*z+B3;}Ln p==w.X8||rem<=Zx*p+B3 V5 Qx=room+deltaF(s,h,1,Zy)Vi Ha=Qx-Zx*p;if(Ha<=B3)Zf array<ll,3>Wn{La+h.dC,s.Gi+h.dGi,s.Ei+h.dEi}Y9 ix=Wz;Y8 ix<=Qe&&oldKey[ix]!=Wn)ix++Zq ix<=Qe Tz Ha>0 Yy!Y3,h))Zf turn(s,w,h,p);Yq}{Z3 weak=Vq x,Zc y Yy x==N||y==N)Zd 0.;Za q=res[x]+Ba[y]Ld;Zd q-Cj+.002*((e Jn*Kl);}Vi opt=Xk{weak(xi,yj),weak(xj,yk),weak(xk,yi)});Ha+=Yz ceiling,weightR*opt)Zq Ha<=H3 Xi x=Z4[L],y=Z4[D-1]Zq tick-dead[x][y]<B2)Ha-=caution*B1;if(Ha<=H3||!Y3,h)Tz Ha>Z1 Yy branch)C8=more,Xx=Z1,K9=remain;Z1=Ha;more
=h;remain=Qx;arg1=x;arg2=y;}Y1 h.a!=more.a||h.b!=more.b||h.c!=more.c){C8=h;Xx=Ha;K9=Qx;}B3=Xk B3,H3-ceiling);}}Vh more.b Yy Lm(s,w,more,remain,Lv,Wz-1))Yq dead[arg1][arg2]=tick;if(C8.b&&!Th){Th=Hk if(Lm(s,w,C8,K9,Lv,Wz-1))Yq}}}Uj inv;inv.a=Ug;inv.c=Ue;inv.b=cuts[1];inv.dC=-Kn;inv.dGi=-Je;inv.dEi=-Jg;turn(s,w,inv,-v);Yc}Yr Survival{Zc H6=0,n Yj,X1 Yj;Yp Te(Yt){++H6 Ql Qz=X3,v=Ux(k+1)Zq n[u]&&X1[u]==v)n[u]++;Vm n[u]=1,X1[u]=v;}}Za strength Y5 Jj n[a]&&X1[a]==b?Yz 1.,Za(n[a])/Xk H6,1)):0.;}}Wf;Yr Trellis{using U64=Zv;Ze Ud M=3841,H=8192,K=12288,J=4096;Yr Arc{J9 v,Qp;Pf Front{Zc tail,Y4;Za score;Pf Set{U64 Wn;Zc head;ll Wg;U64 sig;Pf Map{Set W1[M+1]Y9 Y2=Pe Qn[H]={};X6 W2[4][J],Y4[4][M+1];Yp W4){Y2=0;memset(Qn,0,sizeof(Qn));memset(W2,0,sizeof W2)Wr slot(U64 x){Z0 g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Y8 Qn[g]&&W1[Qn[g]].Wn!=x)g=(g+1)&(H-1);Zd g Wr Cs(U64 x,U64 sig=0 Ya&i=Qn[slot(x)]Zq!i){i=++Y2;W1[i]={x,-1,0,sig}Yv Kg<4;b++H9&w=W2[b][(sig>>(b*12))&(J-1)];Y4[b][i]=w;w=i;}Pb i;}}tables[2];Front line[2][K];Arc choice Yj[K];X6 p[M]Yj;U64 Wn[512],U9[M],tag Yj,Hb[M]Y9 n=Pe W3=3840;Za Xz=0.283,Y4=Xz;Trellis(){RNG r(93979)Yv z=0;z<512;z++){Wn[z]=(Kh&~511ull)|z;if(z<505)tag[z]=Kh&~(U64(J-1)<<((z&3)*12));}}Yp save(Yt,Za Un Yy Un<Y4||n>=W3||n>=M-1)Zd;copy_n(Jz,N,p[n++]);Y4+=(.985-Xz)/W3;}Yp solve(Zk,Za Ti,Zc Wh=0,Za Zy=1.){copy_n(Jz,N,p[n])Y9 r=n+1-Wh;Wi(U9,r,0);Wi(Hb,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->W4);x->W1[x->Cs(0)].head=0;u[0]={N,-1,0}Vi V8=Z5*Kl;Za Z1=Wl;Zc end=-1,idx=Cg Wo=0;Z3 w=[&]Y5){Zj h=Zl[a][b];Zd(h&Xo*V8-(h Jn*Ku;}Y9 by[M]Ql Pt y->W4)Yv j=0;j<r;j++Jx=p[j+Wh][k];U9[j]^=Wn[v];Hb[j]^=tag[v];by[j]=y->Cs(U9[j],Hb[j])Wr q=Pe ref=X3,Q7=k?Z4[Pk:N;Wo+=w(Q7,ref)Be[k]*Le[ref]*Xl*Zy;Zb h=1;h<=x->Y2;h++){Set&Q9=x->W1[h]Zq Q9.head<0)Zf Zb Kg<4;b++)Zb t=y->W2[b][(Q9.sig>>(12*b))&(J-1)];t;t=y->Y4[b][t]){U64 Xr=Q9.Wn^y->W1[t].Wn;Zc z=Xr&511 Zq(z&3)!=b||z>=N||Xr!=Wn[z]||lo[z]>k||hi[z]<k V5 Qx=-1e30;Zc arg Ww i=Q9.head;i>=0;i=u[i].Y4 W6 f=u[i].score+w(u[i].tail,z)Zq f>Qx)Qx=f,arg=i;}Qx-=Q9.Wg*Le[z]*Xl*Zy;Set&to=y->W1[t];to.Wg=Q9.Wg+O[z]Zq q>=K)Zf choice[k][q]={(J9)z,(J9)arg};v[q]={z,to.head,Qx};to.head=q;if(t==by[r-1]Ya X1=k+1<N?Z4[W9:N;Za f=Qx-Wo+w(z,X1)-w(ref,X1)Zq f>Z1)Z1=f,end=k,idx=q;}++q;}Vh!q)Xh Qo(Jk;Qo(x,y);Vh end<0)Zd;Z3 Ct=Z4;Y0=end;k>=0;k--H9 a=choice[k][idx];idx=a.Qp;Ct[k]=a.v;Vh X4(Ct)&&scoreF(Ct)>s.F()+Wl Yy fullCost(Ct)<=B)s.W4 Ct),Yl Y1 Zy<2.5&&Zn<Ti)solve(s,Ti,Wh,Zy==1.?1.5:2.5);}}};Ze Trellis net;Yr Flow{Zv known Yj[8]={};X6 Qp Yj={},Li Yj={}Y9 periods=Ts turn=1.,nov=1.,response=1.,switched=-1.;Yp observe(Yt,Za Xs Ya dif=0,Cs=0,dist=0 Ql Qz=X3,v=k==Ho?N:Z4[W9;Zv&Qn=known[u][v/64],h=Qi(v&63);dif+=v!=Qp[u];Cs+=!(Qn&h);Qn|=h;dist+=Yz 12,abs(Li[u]-k));Li[u]=k;Qp[u]=v;Vh++periods==1)Zd;Za z=dif+.03*N;turn+=.2*Hj(dif)/N-turn);nov+=.2*(Cs/z-nov)Vi movement=Uo dist/(9.*z)-(1.23-.46*Xs),-.55,.55);response=exp(0.5625*movement)Vi detect=nov;if(switched<0&&Xs<Tg&&Xs>=.18&&detect<0.07){switched=Xs;Tg=Xs;}}}K4;Yr Pivot{Zc mode=1,extent=12,outer=5;Zc every=2048,C6=5;Za heat=.35,Xz=.28;Yr Option{ll Xc;Za Wn;Zc cut,Ha,risk,Xr;Pf List{Option a[16]Y9 n,edge;Yp put(Option q Ya j=n++;Y8 j&&a[j-1].Wn<q.Wn)a[j]=a[j-1],--j;a[j]=q;}Pf Pick{Uj m;Zc mid=0,Xr=Ts Xq=0,Wn=0;};Vf jitter(Za amp,Z0 seed,Zc u,Qb amp*Bz[((seed^Z0(u*509+v))*0x9e3779b9u)H8];}Ys choose(Yt,Zh Zp&w,Zc h,Uu,Za Js,Za scatter,Z0 seed,Pick&Ct){List X2[41],Xg[41]Y9 sizes[2]={
};Va V8=Z5*Kl;Zh Ys clean=Bo+s.G>=1.;V0 f=Z4[h-1],t=Z4[h];Z0 Bv=Zl[f][t]Pr n=X5?N-h:h;Z3 groups=X5?Xg:X2;Zb Ja=0;Ja<=Yz n-1,extent);Ja Bd i=X5?h+Ja:h-Ja;Zc u=X5?Uy]:Pm Zq W8(u,h-1+X5)>8||(!Ja&&mode==2))Zf Z3&q=groups[sizes[X5]];q.n=0;q.edge=u Zq!Ja)q.put({0,0,h,0,0,0});Vm Zb Wv=1;Wv<=Yz n-Ja,outer);Wv Bd c=X5?i+Wv:i-Wv;Uj m;Ug=X5?h:c;Jh=i;Ue=(X5?c:h)-1 Zq!Y3,m))Xh Zc Xr=Pn,m,w.Vw(m),[]U7{Yc}Ln Xr==w.X8 Xi p=c?Z4[c-1]:N,d=c<N?Z4[c]:N;Z0 Td=Zl[p][d]+Zl[Pm][Uy]];Z0 Lj=X5?Zl[p][t]+Zl[Pm][d]:Zl[p][Uy]]+Zl[f][d]Y9 g=Zc(Lj&Xo-Zc(Td&Xo,r=Zc(Lj Jn-Zc(Td Jn;ll money=(Ym[Tu]Be Lx*(Yu[i]Cb[Ug])-(Yu[Tu]Cb Lx*(Ym[i]Be[Ug]);q.put({money,g*V8-r*Ku-money*Zy*Xl-Xr*Zx,c,g,r,Xr});Vh q.n)++sizes[X5];}}Zb Ua<sizes[0];a++)Zb Kg<sizes[1];b++H9&x=X2[a];Z3&y=Xg[b]Y9 u=x.edge,v=y.edge Zq(u==f&&v==t)||(mode==3&&u!=f&&v!=t))Zf Z0 e=Zl[Wk Y9 g=Zc(e&Xo-Zc(Bv&Xo,r=Zc(e Jn-Zc(Bv Jn Vi C9=g*V8-r*Ku+Js;Za noise=jitter(scatter,seed,Jk Vi Q2-1.e-12;Yb<x.n;i++H9&l=x.a[i]Zq clean&&l.Wn+y.a[0].Wn<cutoff)Xh Xu<y.n;j++H9&z=y.a[j]Zq clean&&l.Wn+z.Wn<cutoff)Xh Uj m;Ug=l.cut;Ue=z.cut-1;Jh=Kq+1;m.j=V1;Je=g+l.Ha+z.Ha;Jg=r+l.risk+z.risk;Kn=l.Xc+z.Xc;Zc Xr=l.Xr+z.Xr;Za d=Ul,1,Zy)-Zx*Xr;if(d+Js<=0 V5 Vd=d+Js+noise;if(Vd>Ct.Wn)Ct={m,h,Xr,d,Vd},Q2-1.e-12;}}Pb Ct.mid!=0;Bc apply(K0,Zh Pick&Ct H9&m=Ct.m;Zc h=Ct.mid;Z3 b=Lu Zq Jh<h)rotate(b+Ug,b+Jh,b+h)Zq m.j>h)rotate(b+h,b+m.j,b+Tu);Bl s.Qc;w.Te(s,m,Ct.Xr);}Ys drive(K0,RNG&r,Za Wb,Uu Ya h=1+U3(Ho)Zq W0&&U3(8)<C6)h=Yz Ho,Yh[Bj]+1);Pick a;Z0 seed=Kh Zq!choose(s,w,h,Lv,coins[seed&4095]/Wb,heat/Wb,seed,a))Yc apply(s,w,a)Zq!w.Vd)Yl Yq}};Yd refreshValues(Yt){Zb Ua<N;++a){Ch=-1e9;Zb c:X7[a])Ch=Xk Ch,sv(a,c)*Z5 Vk(a,c)-Tc*Ba[c]);}Bc mirror(K0,Z0 Zt){Bq=!Bq;Qo(O,Le);Qo(Ub,K3);Qo(L6,L7);Tf(topo.Yk,topo.Qr);Ui Ya l=lo[i];lo[i]=Ho-hi[i];hi[i]=Ho-l;Ck};Qo(res[i],Ba Lx;xc[i]=0;Xu<i;j++){Qo(SR[i*N+j],SR[j*N+i]);Qo(Lk[Ly,Lk[j]Lx;Qo(tax[Ly,tax[j]Lx;Qo(Xe[Ly,Xe[j]Lx;Qo(dead[Ly,dead[j]Lx;}}Zb t=0;t<Ji;t Bd a Yj;Wi(a,N,-1);Yf Jx=K1 t]Zq v>=0)a[v]=u;}Ye K1 t]=a[u];}Z3 flip=[&](Zo&x){Tf(x.p.Yk,x.p.Qr);x.Qd(0,Ho);};Qo(Uc,Uq)Zq Wf.H6){Survival tmp{};tmp.H6=Wf.H6;Wi(tmp.X1,N,-1)V2<N;a Bd b=Wf.X1[a]Zq b>=0)tmp.X1[b]=a,tmp.n[b]=Wf.n[a];}Wf=tmp;Vh K4.periods Ya Td Yj;Wi(Td,N,N)V2<N;a++){Td[K4.Qp[a]]=a;K4.Li[a]=Ho-K4.Li[a];}copy_n(Td,N,K4.Qp)V2<N;a++){K4.known[a][N/64]&=~(Qi(N%64))Yv Kg<a;b++H9&x=K4.known[a][b/64];Z3&y=K4.known[b][a/64]Zq((x>>(b%64))^(y>>(a%64)))&1)x^=Qi(b%64),y^=Qi(a%64);}}}flip(s);flip(Jq);w.W4 s)Ql)Pg[W9=Pg[k]+w.D[k];Yb<Hq;i++)Tf(net.p[i],net.p[i]+N)Y9 lower Yj,upper Yj;Yf Ya a=Kf,b=Qq Yv v:Ub[u])a=Xk a,V1+1)Yv U5)b=Yz b,V1-1);lower[u]=a;upper[u]=b;}Va local=.47,dis=.65,Xc=.72;Ye Uh(Xe[Wk>-100. Ya i=Kq,j=V1;Z3 penalty=Vq a,Pc,Zc d Ya Wx=k-(d<k)Vi charge=Za((Ym[k]Be[d])*Le[a]-(Yu[k]Cb[d])*O[a])*Xl;Zc Bb=Tp,Xk lower[a]-Wx,Wx-upper[a]));Zd Xc*Uo charge,-.4*B1,2.*B1)+dis*B1*Yz 1.,.24*Bb);}Vi fee=Yz penalty(u,j,i),penalty(v,Bf,j));Xe[Wk=sv(Jk*Z5-Tx(Jk-.075*Tv-local*(fee+B1*.55*abs(i-j)/N);}Jo;J2;}Ze Ud archEvery=32,archLen=5;Ze constexpr Za archStart=.29,archHeat=1.3;Ke arch(K0,RNG&r,Za Wb,Uu Qz=U3(N)Zq W0&&U3(3)H7)u=Bj Y9 v=Lw[U3(32)]Vr;if(U3(3)H7&&nr[u]){v=u;u=T1[U3(Yz nr[v],5))]Wr b=Kq+1,c=V1 Zq b+2>c)Lp l=Yz b,1+U3(archLen)),q=Yz N-c,1+U3(archLen)Ln U3(2))l=Uq[u]Zq U3(2))q=Uc[v]Y9 a=b-l,d=c+q;if(a<0||d>N)Lp lo0=Xk{b+1,Kf-4,Vx-5}),hi0=Yz{c-1,Qq+6,Vp+5}Ln hi0<lo0)Yc ll L=Uv,R=Ym[d]Be[c],P=U0,Q=Yu[d]Cb[c]Y9 Uf[d-1],i=a?Z4[a-1]:N,j=d==N?N:Z4[d],f=Z4[b],t=Z4
[c-1];Z0 Cs=Zl[i][f]+Zl[t][j]+Zl[Wk;Z0 sub=Zl[i][x]+Zl[u][f]+Zl[t][v]+Zl[y][j]Vi temp=archHeat/Wb;Za Z1=0;Pivot::Pick Ct;Zb h=lo0;h<=hi0;h Bd k=Z4[h-1],z=Z4[h];Z0 A=Cs+Zl[k][x]+Zl[y][z],B0=sub+Zl[k][z];Uj m;T3=b;m.j=c;Ue=d-1;Je=Zc(A&Xo-Zc(B0&Xo;Jg=Zc(A Jn-Zc(B0 Jn;Kn=(Ym[h]Be[b])*P-(Yu[h]Cb[b])*L+(Yu[c]Cb[h])*R-(Ym[c]Be[h])*Q;Za K9=coins[Kh&4095]*temp;Za raw=Je*Z5*Kl-Jg*2.e-6-Kn*Zy*Xl+K9;if(raw+Zx*w.Vw(m)<=Z1)Zf Uj p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;Z3 no=[]U7{Yc}Y9 X2=Pn,p,w.Vw(p),no)Zq X2==w.X8 Xi Xg=Pn,p2,w.Vw(p2),no)Zq Xg==w.X8 V5 Xr=Ul,1,Zy)+K9-Zx*(X2+Xg)Zq Xr<=Z1||!Y3,p)||!Y3,p2))Zf Z1=Xr;Ct={m,h,X2+Xg,Xr,Xr};Vh!Ct.mid)Yc Pivot::apply(s,w,Ct)Zq!w.Vd)Yl Yq}Yr Drift{J9 lag[32]Yj;Zc at=Ts ema=Cg observe(Yt,Zc n,Za goal,Zc Kt,Za Tj,Za Q6 Ya different=0,index=at++%n;Ui Qz=Uy],v=Ux(Bf);different+=lag[index][u]!=v;lag[index][u]=v;Vh at<=n)Zd 1.;Za B4=(different+.05*N)/(Kt+.05*N)Vi ref=(N*(1.-exp(-Tj*8192*n*.46/N))+.05*N)/(goal+.05*N)Vi rel=Uo B4/ref,.35,2.5)Zq ema<0)ema=rel;ema+=.17*(rel-ema);Zd pow(ema,Q6);}}drift;Yd anneal(Zk,X9,Hl,Za heat=V7,Za mu0=Bp Yy heat>.5&&N>=50)K8(V4 s.G));Va curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;V0 mode=1,Yx=4,C6=6;Va factor=2.09,initprice=0.71,pEnd=0.747;scan=2;term=.6;Za qq=1./Ta;Jr=29000/(qq*100+.002);U6){xc[i]=0;Xu<N;++j)Lk[Ly=Zc(Jr*(qq*sv(i,j)-Tx(i,j)));}Jr*=Xl;Va live=0.874,kept=1.4,rho=.27,K6=.05;Za ema=-1;Zc hist Yj;Ui)hist[Uy]]=Ux(Bf);V0 chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Za&d:Bz W6 u=(Zu(1048576)+.5)/1048576.;d=-log(-log(u));}weightR=.9;limitR=.5;pruneR=.7;B1=Uw;layers=7;recovery=2.18;nextK=30;stepK=5;Tg=.34;Va grantW=0.76,gateW=1,radiusW=1.5;V0 freq=8;caution=.6;B2=17;Va lose=2.52;invK=stepK;if(invK&&N>=50)Uz Vi Xs=0;Va ramp=lose*1.875,pivot=.018;V0 liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Yb<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP=5;conf=1.5;Q7=.06;rent=.05;Zh Ys adapt=N>=20,Xt=heat>0.5;if(Xt){Ji=Xm.slot=0;Wi(Uc,N,1);Wi(Uq,N,1);}Za Vl=0.001+38.0*Yz 0.01,Z5)Vi T0=adapt?Vl*(Xt?0.38:0.135):heat*C7(s,Vc,1)Vi Tend=adapt?Vl*0.055:T0*1e-4;Za Wb=V7/T0,adj=Bp;long X1=Ts Xz=Zn,invDur=V7/Xk 1e-9,Zz-Xz);Yl long U1=0,Ve=0;Zp Qw;Zo peak;Za Hc=-Z9;Zc arcs=0 Zi Zh Z3&Qn:K3)arcs+=Zc(Qn Yi);Zh Z0 Zt=N<50?0u:(4*arcs<N?6:13);V0 fq=15-mode;if(Zt)initQ(Zt);Ys Tk=Hr&&La<=B;if(Tk){Wi(Qw.Wd,N,4);Qw.W4 s);Qw.Wc=Hk Ye if(Kf||Qq!=Ho)Qw.Wc=Zs}Za control=V7;Zc Wp=0;Va extra=(Hr)?initialExtraPrice(s):Bp;Za Zx=Bp,Zy=V7;Z3 Tl=[&](){Tk=false Zq!Hs)Zd;Z3 p=Q4(Z4)Zq X4(p)&&V6<=B)s.W4 p);Vm s=Jq;Hs=0;Yl}Vi nextMerge=.625;Za reflect=.45;constexpr Za sens=.92,goalTune=1.1,startLag=.28;Ud tau=15;Ze Pivot dual;RNG pivotRng(Vc.s^0xabb195c18ULL)Zi;;Ve++Yy(Ve&255)H7 W6 t=Zn;tick=1+B2+Zc(Ve>>10)L3*invDur;Xs=Un;if(Tk&&Un>=reflect&&Un<.956&&!(Ve&16383)){reflect+=.25;mirror(s,Qw,Zt);Hc=-1e20;Z3 invert=[](Z3 Qn Ya Qp Yj;Wi(Qp,N,-1);Ui)if(Qn[i]>=0)Qp[Qn[i]]=i;copy_n(Qp,N,Qn);};invert(hist);Yn<Yz tau,drift.at);k++)invert(drift.lag[k]);Vh Tk&&Un>=archStart&&!(Ve&(archEvery-1)))Xu<Xk 1,256/archEvery);j++)U1+=arch(s,Qw,Vc,Wb,Lv)Zq Tk&&dual.mode&&Un>=dual.Xz&&Un<.982&&!(Ve&(dual.every-1))&&dual.drive(s,Qw,pivotRng,Wb,Lv))++U1;if(Hr&&Un>=.08+Wf.H6*.15)Wf.Te(s)Zq Hr&&!(Ve&16383))K4.observe(s,Un)Zq Hr Yy!Hq&&Un>=net.Y4){K8(Z5);Jo;}net.save(s,Un);Vh Hr&&Un>=nextMerge&&Un<.975&&!Xb){nextMerge+=.085;Zo b=Jq;Za f=Wa;net.solve(b,Zz,Tp,Hq-960)Ln Wa>f+Wl&&Wa-s.F()+Zx*Hs>(Zy-
1)*(Jq.Xc-La)*Xl){s=Jq;if(Tk){Hs=0;Qw.W4 s);}}Vh N>=20&&(Ve&16383)H7 Yy!Ve||(Ve&Vj==0)J2;Vh Zt Yy Cv)updateCoalitions(s,Vc)Zq Xt&&(Ve&4095)H7 W6 f=s.F(Ln f>Hc){peak=s;Hc=f;Vh(Ve&Vj==0){Xm.save(peak);Hc=-Z9;}Vh(Ve&511)H7 Qz=Jf Ve>>8)%N);rerank(s,u);rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,Zt);fillQ((u+1)%N,Zt);Vh Xt)Zy=V7+initprice*extra*Xk Bp,V7-Un/pEnd);Y1 mu0>Bp)Zy=V7+mu0*Xk Bp,V7-1.2*Un);Vh Tk W6 u=Un/stopsoft;if(u>=V7)Tl();Vm{if(Ve&&!Hs)++Wp;if(Ve&&Cv){control=Uo control*exp(.10*(CH*.18-Wp/32.0)),.04,4.0);Wp=0 Zq!Qw.Wc&&(Ve Vr)H7)Qw.adjust(s);}Zx=Vl*.075*.25*control*pow(2.0/.075,u*u);}Vh adapt&&Ve&&Cv W6 rate=(U1-X1)/8192.0;Za decay=Zt&&Xt?fade:0.01;Za Tj=factor*(Zt?1.2:V7)*(Xt?0.019:0.003)*pow(decay,Un*(1+curve*(1-Un))*cooldown)Y9 changes=0;Ui Ya&h=hist[Uy]],v=Ux(Bf);changes+=h!=v;h=v;}Za goal=N*(1-exp(-kept*Tj*8192/N))Vi B4=changes/(goal+.02)Zq Hr){B4*=K4.response;if(Un>=startLag)B4*=goalTune*drift.observe(s,tau,goal,changes,Tj,sens);Vh ema<0)ema=B4;ema+=(B4-ema)*rho;Za step=Uo-K6*log(.025+live*ema+(1-live)*rate/(Tj+1e-6)),-.06,.06);adj=Uo adj+step,-1.8,V7);X1=U1;}Wb=V7/(T0*pow(Tend/T0,Un)*exp(adj));}Ll=recovery/Wb;Uj m;Za Wo=-1;if(Zt&&Ve%GRate==0 Yy!heatBath(J0,Wb,Zy,Tk?Zx:0,Wo))Zf}Y1 Zt&&(Vc.s>>60)<(Z0)mode Yy!((Vc.s&7)?braid(J0,Yx,C6):four(J0,Yx,C6)))Zf}Y1 Zt&&Jf Vc.s>>60))<mode+fq Yy U7(Vc.s>>48&15)<chance Yy!fan(J0,Wb,Lv*Yz 10,Hs),Wo))Zf}Y1!quick(J0))Zf}Y1!propose(J0,Zt)V5 d=Ul,1,Zy)Zq Tk Ya Td=Qw.Vw(m)Vi Js=H2;Z3 rescue=[&]Hj bump Yy Xy||Xs<pivot)Zd;Za grant=Js*(lose+Xs*Xs*ramp)Zq Xs>=Tg+.01&&d+grant<=bump&&Jf Vc.s>>34)&15)<freq Yy d+grant+radiusW*B1<=bump)Zd;Z3 loss=[&]Y5 Yy T2>=N)Zd 0.;Zc Uf[b]Ld;Zd res[x]+Ba[y]-Cj+(e Jn*Ku;}Vi opt=Xk{loss(Ug-1,Jh),loss(Ue,Ug),loss(Jh-1,Tu)});grant=gateW*grant+grantW*opt;Vh d+grant>bump&&Y3,m)){Qe=Xs>=Tg?layers:Ce(Lm(s,Qw,m,d+Js,Lv,Qe)){++U1 Zq!Hs)Yl}}}Zq d+Js+Zx*Td<=0){rescue(0);Zf}Z3 We=Vq x){Zd d+Js<=Zx*x;}Y9 Xr=Qw.Vn(s,m,Td,We)Zq Xr==Zp::X8||We(Xr)Yy!Xy&&Xs>=pivot Ya z0=Z4[Ug],z1=Z4[Jh]Y9 pay=Qw.Wc?0:Qw.Xe[Ug]*Qw.Xf(z0,Ug+Tu-Jh)+Qw.Xe[Jh]*Qw.Xf(z1,Ug);rescue(Zx*(pay-Td));}Zf Vh!(Xy==2?fourPrec(Qa:Xy?K7(Qa:Y3,m))Yy!Xy&&Zc(Vc.s>>50&15)<liftR&&lift(s,m,Qw,Js,Lv,Vc)){U1++Zq!Hs)Yl}Zf Vh!Xy)turn(s,Qw,m,Xr);Vm{Vs;Qw.Te(s,m,Xr);}}Vm{if(d<0&&d+(H2)<=0 Tz!Q8(Qa)Zf Vs;}U1++Zq!Hs&&(d>0||Tk||Zy!=V7)&&La<=B)Yl}Tl();Yl W0=0;}Ze uint16_t Ka Cc;Vg Vo=0;Yd buildNetEdges(Yy!Hq){Vo=0;Zd;}U6)memset(Ka[i],0,sizeof(uint16_t)*N)Yv r=0;r<Hq;++r){Zh X6*Qn=net.p[r];Yn+1<Ht)Ka[Qn[k]][Qn[W9]++;}Vo=Hq;}Lo Kb Y5 Yy T2<0||a>=N||b>=N||!Vo)Zd Bp;Zd Yz V7,Za(Ka[a][b])/Vo);}Yr Band{using U64=Zv;Yr Km{U64 a,b;Km operator&(Km x Jj{a&x.a,b&x.b};}Km operator|(Km x Jj{a|x.a,b|x.b};}Yp mark(Pc){Po|=Qi(k&63);}Yp del(Pc){Po&=~(Qi(k&63))Wr W2(Jj a?Xp(a):64+Xp(b)Wr pop(Yy a Ya i=Xp(a);a&=a-1;Zd i Wr i=Xp(b)+64;b&=b-1;Zd i;}Ys has(Pc Jj(Po>>(k&63))&1 Wr Y2(Jj B5(a)+B5(b);}operator Ys(Jj a||b;}};Ze Km Y6(Zc i){Zd{i<64?(Qi i)-1:Hm,i<=64?0ULL:(Qi(i-64))-1};}Ze Ud M=128,H=1<<16,W=1024,K=24;Yr Job{Zc at,to,early,late,Q9,X1,Wv,Zz;ll o,p;Km Ub,pref;Pf Line{Km rem,due;Zc tm,X1;Z0 hash;Za Xq;Pf Ed{Za raw,f;Z0 code;Zc src;J9 Kc;Pf Back{J9 father,Kc;}Y9 Yx=244,degree=15,Jt=112,cap=6;Za Qf=1.;Za fee=0.188,noise=.044,alpha0=.24,disp=.12;Zc cutbin[W*(K+8)]Vi margin=.11,bins=126;Za noise0[4096]Vi wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Yj={}Y9 tries=5,land=2;Za breadth=1.04,capRange=.6,wide=1.4;Hw>select(Cf Ya n=Yz{N,126,Jt/2
+Zu(Jt)}Ln Qk>=chance Ya Xz=Zu(N-n+1)Zq Zu(5)H7)Xz=Zu(2)?0:N-n;Wi(brk,N,1);Zd{Xz,Xz+n}Wr Y2=Yz land,(n+10)/11)Vi Hd=Uw,cash Yj,Qx Yj;Zc Kv Yj,C9[2]Y9 X2=N,Xg Ww i=1;i<N;i Bd a=Pm,b=Uy]Vi ev=sv(Qs*Z5-Tx(Qs;cash[i]=(ev-grip*(res[a]+Ba[b]))/Hd+mix*(Vo?Kb(Qs:Wf.strength(Qs);Kv[i-1]=i;}cash[0]=.5;Za g=1.e6;Zc W2=Zu(N),Xx=Zu(N)Yv r=0;r<tries;r Bd i=1+Zu(Ho),a=Pm Y9 num=Yz J7[a],14)Zq!num Xi u=X7[a][Zu(num)]Y9 j=Kq Zq!j||abs(j-i)<n/6||abs(j-i)>capRange*N V5 b=cash[i]+cash[j]+(res[a]+Ba[u]-sv(a,u)*Z5+Tx(a,u))/Hd;if(b<g)W2=i,Xx=j,g=b;}C9[0]=W2;C9[1]=Xx;Za fuzz=wobble*(.5+Qk)Vi w=wide*Yz N,Xk n,Zc(n*(1+Qk))))Yv i=1;i<N;++i Ya d=N;Xu<Y2;j++)d=Yz d,abs(i-C9[j]))Vi z=(d*Y2-.42*n)/w;Za near=z;Qx[i]=near+breadth*cash[i]-fuzz*Bz[Vb Vr];brk[i-1]=0;}J8(Kv,Kv+n-1,Kv+Ho,[&]Jy Qx[a]<Qx[b];});Yn<n-1;k Bd i=Kv[k];X2=Yz i,X2);Xg=Xk i,Xg);brk[i-1]=1;}X2=Tp,X2-1);Xg=Yz N,Xg+1)Zq X2<n/6)X2=Ce(N-Xg<n/6)Xg=N;Zd{X2,Xg}Wr He=0,tab[H]={},loc[H],own Yj,Jb[M],Ur;Z0 Wn[M]Vi Xq[M][M],share[M],Q7[M],V8,Hd;ll po[M],pp[M]Y9 pi[M];Job Kc[M];Ed pool[W*(K+8)];Line X0[W],after[W];Back route[M][W];Band(){RNG gen(212733)Zi Z3&x:Wn)x=gen.Y4();}Za w Y5)Zh{Zj e=Zl[a][b];Zd(e&Xo*V8-(e Jn*Ku;}Yp prepare(Cf,Zc l,Zc r,Ys T9){Hd=Uw;V8=Z5*Kl;Zc m=0;Wi(own,N,-1)Yv i=l;i<r;Ya j=Bf;Y8 j<r&&!brk[j-1])++j;Job&z=Kc[m++];z.at=i;z.to=j;i=j;}Ur=m;if(T9)Tf(Kc,Kc+m);po[0]=pp[0]=pi[0]=0;Yb<m;i++H9&z=Kc[i]Y9 a=z.at,b=z.to;Zc low=0,Hc=N;Ws Qz=X3;own[u]=i;low=Xk low,Kf-k+a);Hc=Yz Hc,Qq-k+a);}z.Wv=b-a;z.early=T9?r-Hc-z.Wv:low-l;z.late=T9?r-low-z.Wv:Hc-l;z.o=Uv;z.p=U0 Zq T9)Qo(z.o,z.p);z.Q9=Z4[T9?b-1:a];z.X1=Z4[T9?a:b-1];po[Bf]=po[i]+z.o;pp[Bf]=pp[i]+z.p;pi[Bf]=pi[i]+z.Wv;Jb[i]=i;}sort(Jb,Jb+m,L1){Zd Kc[i].late<Kc[j].late;});Yb<m;i++)Kc[Jb[i]].Zz=i;Zc Vw=l?Z4[l-1]:N,Y4=r<N?Z4[r]:N;Kc[m].X1=T9?Y4:Vw;Kc[m].Q9=T9?Vw:Y4;Z3 arc=[&]Jy T9?w(b,a):w(Qs;}V2<=m;a++Qz=Kc[a].X1,b=a==m?0:a+1,v=Kc[b].Q9;Za z=arc(Jk;Q7[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(T9?Ba[u]-res[v]:res[u]-Ba[v]))+alpha0*(T9?Ba[u]:res[u]));}Yb<=m;i++){Job&d=Kc[i];d.pref={};d.Ub={}Zq i<m)Y0=d.at;k<d.to;k++Jx=X3 Yv a:(T9?K3[v]:V3)Tr own[a]>=0&&own[a]!=i)d.Ub.mark(own[a]);}Za Qm[K]Y9 nn=0,ind[K]Y9 k=i==m?0:Bf;Xu<=m;j++W6 Vn=arc(d.X1,Kc[j].Q9)-Q7[j]+share[j?j-1:m]-share[i];Xq[Ly=Vn/Hd;if(Vo&&j!=m&&j!=i&&j!=k W6 ns=T9?Kb(Kc[j].Q9,d.X1):Kb(d.X1,Kc[j].Q9)Zq ns>0.01)Vn+=0.12*Hd*ns;Vh j==m||j==i||j==k V5 z=Vn-disp*Hd*(.014*abs(pi[k]-pi[j])+.2*Yz 4,Xk{0,Kc[j].early-pi[k],pi[k]-Kc[j].late}))Ln nn==degree&&Qm[nn-1]>=z Xi t=Yz nn,degree-1);Y8 t&&Qm[Pl<z)Qm[t]=Qm[Pl,ind[t]=ind[Pl,--t;Qm[t]=z;ind[t]=j;nn=Yz nn+1,degree);}Xu<nn;j++)d.pref.mark(ind[j]);}}Yp scan(Zk,X9,Zc l,Zc r,Ys T9,Za Ti){prepare(s,Vc,l,r,T9)Y9 m=Ur;Line*x=X0,*y=after;x[0]={Y6(m),Y6(m),0,m,0,0}Y9 n=1,Z1=-1,ix=Ts Hc=1.e-12,low=-1.;Zc owner=0,id0=Cg ev=fee*Hd*(.4+1.2*Qk),eta=noise*Hd*1.7*Qk Vi inv=Qf*Xl/Hd;ev/=Hd;eta/=Hd;Yb<4096;i++)noise0[i]=eta*Bz[Vb Vr];Yn<m&&n;k++Pt Zc num=0;He++Y9 Pa[256]={}Vi floor=low-margin;Km suffix={~Y6(k+1).a&Y6(m).a,~Y6(k+1).b&Y6(m).b}Yv j=0;j<n;j++H9&t=x[j];Km a=t.rem;Zc w=Jb[t.due.W2()],expires=Kc[w].late,at=t.tm;if(expires<at Xi v=t.X1;Km heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Y9 gaps=heads.Y2();Km Kw=(heads|Kc[v].pref)&a;Zc Bv=heads.W2(Ln Bv+1<m&&a.has(Bv+1))Kw.mark(Bv+1)Zq expires==at)Kw={},Kw.mark(w);Y8 Kw Ya i=Kw.pop();Z3&z=Kc[i]Zq z.early>at||z.late<at||(i!=w&&expires<at+z.Wv)||(z.Ub&a)Xi g=gaps+Zc(i&&a.has(i-1))+Zc(a.has(Bf))-1;if(g>cap)Zf ll C
=Ce(i!=Bv){Km b=a&Y6(i);Y8 b Qz=b.W2()Y9 e;if(u<64){U64 U9=(~b.a)&(Hm<<u)Zq U9){e=Xp(U9);b.a&=(Hm<<e)Tt{e=64;b.a=0;}}Vm{U64 U9=(~b.b)&(Hm<<(u-64));e=64+Xp(U9);b.b&=(Hm<<(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Za d=t.Xq+Xq[v][i]-C*inv;Km tail=a;tail.del(i)Zq tail.a==suffix.a&&tail.b==suffix.b W6 Xc=d+Xq[i][W9 Zq Xc>Hc)Hc=Xc,Z1=k,owner=j,id0=i;}Z0 h=t.hash^Wn[i]Y9 b=(h+Wn[i]*13585u)H8;Za fit=d-ev*g+noise0[Vb&4095]Zq fit<floor&&n>Yx/2&&h!=0 Xi e;if(tab[b]==He&&pool[loc[b]].code==h&&pool[loc[b]].Kc==i){e=loc[b]Zq d<=pool[e].raw)Zf Pa[cutbin[e]]--Tt tab[b]=He,loc[b]=e=num++Y9 bin=84+Zc(Uo(fit-low)*bins,-84.,171.));Pa[bin]++;cutbin[e]=bin;pool[e]={d,fit,h,j,(J9)i};}}Zc cap=Yx,Hf=255;Y8 Hf>0&&cap>Pa[Hf])cap-=Pa[Hf--]Zq num>=Yx)low+=(Hf-84)/bins;Vm low=Xk-2.5,low-.2);n Ww Ua<num&&n<Yx;a Bd b=cutbin[a]Zq b<Hf||(b==Hf&&--cap<0)Xi j=n++;Z3&c=pool[a]Y9 i=c.Kc;Z3&z=Kc[i];Z3&t=y[j];t=x[c.src];route[k][j]={(J9)c.src,(J9)i};t.Xq=c.raw;t.rem.del(i);t.due.del(z.Zz);t.tm+=z.Wv;t.X1=i;t.hash=c.code;}Qo(x,y);Vh Z1>=0 Ya ids[M];ids[Z1]=id0;ix=owner;Y0=Z1-1;k>=0;k--H9 z=route[k][ix];ids[k]=z.Kc;ix=z.father;}Z3 p=Z4;Zc a=T9?r-pi[Z1+1]:l;Yn<=Z1;k++H9&z=Kc[ids[T9?Z1-k:k]]Yv j=z.at;j<z.to;j++)p[a++]=Z4[j];Vh!X4(p))Zd;if(V6>B)Qf=Yz 32.,Qf*1.35);Vm{Qf=Xk 1.,Qf*.91)Zq scoreF(p)>s.F()+1.e-12)s.W4 p),Yl}}}Yp apply(Zk,X9,Za Ti){Y8 Zn<Ti H9[l,r]=select(s,Vc)Y9 a=r-l;scan(s,Vc,l,l+a,Zu(2),Ti);}}};Yd polish(Zk,Hl){Z7>firstSucc(N),lastPred(N);Ys Hg=Hk Y8 Hg Bh){Hg=Zs Zb Ua<N Bh;a++)Zb Wv=1;Wv<=4;Wv++)Zb dir=0;dir<2;dir++)Zb d=1;d<N;d++){Uj m;Xy=Ce(dir==0){T3=a+Wv;Ue=Jh+d-1 Tt{Jh=a;Ue=a+Wv-1;Ug=a-d;Vh Ug<0||Ue>=N||Jh>Ue)Xh Wt Zq Ul,1)>Wl&&Q8(Qa){Vs;Hg=Hk}Vh Zn>=Zz)Xh U6 Ya fs=N,lp=-1;Ca:K3[Uy]])fs=Yz fs,V1)Yv u:Ub[Uy]])lp=Xk lp,Kq);firstSucc[i]=fs;lastPred[i]=lp;}Zb Ua+2<N Bh;++a Ya x=Z4[a],cMax=Yz{Ho,hi[x],firstSucc[a]-1})Yv c=a+2;c<=cMax;++c Ya y=Z4[c]Zq lo[y]>a||lastPred[c]>=a)Zf Uj m{};Xy=1;T3=-1;Ue=c;deltaSwap(Qa Zq Ul,1)>Wl&&Tb(Qa){Vs;Hg=Hk Xh}}}}Yl}Yd Vz(Zo&Qg,Q0&Wm){Zo Qh;Qh.W4 Wm);Ys improves=Qg.Xc>B?Qh.Xc<Qg.Xc:Qh.Xc<=B&&Qh.F()>Qg.F()+Wl;if(improves&&X4(Wm)){Qg=Ls(Qh);Yw(Qg);}Bc mergeChains(Zk,X9,Zc X2,Zc Xg,Za Hh){Yr Chain{Z7>jobs,required;Zg<ll>Wg{0};}Us[2];Z7>color(N,-1),Qm(N,0)Y9 X5=0;V0 run=1+Zu(6)Yv k=X2;k<Xg;Ya Ti=Yz Xg,k+1+Zu(run))Zi;k<Ti;++k Jx=X3;Chain&c=Us[X5];color[v]=X5;c Qj.Kz;Qm[v]=Zc(c Qj Yi);c.Wg.Zm c.Wg.Hn+Kp);}X5^=1;Vh T4.Xd)Zd;Zb d=0;d<2;++d)Ca:Us[d]Qj Ya need Ww u:V3)if(color[u]==1-d)need=Xk need,Qm[u]);Us[d].required.Zm need);}V0 n0=Us[0]Qj Yi,n1=T4 Yi,Tm=2*(n1+1);Va Xn=-1e100;Lr>dp((n0+1)*Tm,Xn);Zg<Z0 char>Qy(dp Yi,0);V0 Vw=Ux(X2-1),after=Ux(Xg);Va gainWeight=V4 s.G);Z3 arc=Vq u,Qb gainWeight*sv(Jk Vk(Jk;};dp[0]=dp[1]=0;Yb<=n0;++i)Xu<=n1;++j Ya Wh=i*Tm+2*j,k=X2+i+j;if(dp[Wh]==Xn&&dp[Wh+1]==Xn Xi prev0=i?Us[0]Qj[i-1]:Vw,prev1=j?T4[j-1]:Vw;ll Lf=L0+Ym[X2]+Us[0].Wg[i]+Us[1].Wg[j]Yv d=0;d<2;++d Ya h=d?j:i,other=d?i:j;Zh Chain&c=Us[d]Zq h==Zc(c Qj Yi)||c.required[h]>other Xi v=c Qj[h]Zq k<Vx||k>Vp V5 f0=dp[Wh]+arc(prev0,v),f1=dp[Wh+1]+arc(prev1,v)Y9 dest=d?Wh+3:Wh+Tm;dp[Lq=Xk f0,f1)-Hh*Za(Lf*Vy)/B;Qy[Lq=f1>f0;}}Zc i=n0,j=n1,off=i*Tm+2*j;Zc d=dp[off+1]+arc(T4.Hn,after)>dp[off]+arc(Us[0]Qj.Hn,after);Z7>p=Z4;Y0=Xg-1;k>=X2;--k Ya Qp=Qy[i*Tm+2*j+d];Ko=d?T4[--j]:Us[0]Qj[--i];d=Qp;}Vz(s,p);Bc Hi(Zk,X9,Zc Yx,Zc maxRun,Za Hh,Hl){Yr Unit{Zc B6,end,B7,latest;ll Wg,Zy;};Zg<Unit>Ur;Z7>owner(N)V2<N;Ya b=Yz N,a+1+Zu(maxRun));Unit u{a,b,0,N,Uv,U0}Yv h=a;h
<b;++h Jx=Z4[h];owner[v]=Ur Yi;u.B7=Xk u.B7,Vx-(h-a));u.latest=Yz u.latest,Vp-(h-a));}Ur.Zm u);a=b;}V0 n=Ur Yi;Yx=Yz Yx,n);V0 masks=1<<(Yx-1),Jt=2*Yx,W1=masks*Jt;Va Xn=-1e100;Z7>needed(n*Yx,0)Yv X0=0;X0<n;++X0)Zb t=0;t<Yx&&X0+t<n;++t){Zh Unit&u=Ur[X0+t]Yv h=u.B6;h<u.end;++h)Zb p:Ub[Z4[h]]Ya idx=owner[p]Zq idx>=X0&&idx!=X0+t)needed[X0*Yx+t]|=1<<(idx-X0);}}Va V8=V4 s.G);Lr>link(n*(4*Yx+1))V2<n;++a)Zb b=Tp,a-2*Yx);b<Yz n,a+2*Yx+1);++b Ya x=Z4[Ur[a].end-1],y=Z4[Ur[b].B6];link[a*(4*Yx+1)+2*Yx+b-a]=V8*sv(x,y)Vk(x,y);}Lr>dp(W1,Xn),Y4(W1);Zg<Z0 J9>back((n+1)*W1);Z7>Y2(masks),advance(1<<Yx)Ci<masks;++m)Y2[m]=Y2[m>>1]+(m&1)Ci<(1<<Yx);++m)advance[m]=(m&1)?1+advance[m>>1]:0;dp[Yx-1]Ww Jc=0;Jc<n;++Jc Yy(Jc&7)H7&&J1;fill(Y4.Yk,Y4.Qr,Xn)Yv m=0;m<masks;++m Ya X0=Jc-Y2[m]Zq X0<0||X0>=n Xi Jd=m<<1;if(n-X0<Yx&&(Jd>>(n-X0))Xi Wx=Ur[X0].B6;ll Lf=L0+Ym[Wx]Yv U9=Jd;U9;U9&=U9-1){Zh Z3&u=Ur[X0+Xv(U9)];Wx+=u.end-u.B6;Lf+=u.Wg Wr Ju=((1<<Yz Yx,n-X0))-1)&~Jd Zi;Ju;Ju&=Ju-1 Ya t=Xv(Ju),b=X0+t Zq(needed[X0*Yx+t]&~Jd)||Wx<Ur[b].B7||Wx>Ur[b].latest Xi combined=Jd|(1<<t),Ja=advance[combined],dest=(combined>>(Ja+1))*Jt+Yx+t-Ja;Za Z1=Xn;Zc Q7 Ww z=0;z<Jt;++z W6 Qx=dp[m*Jt+z]Zq Qx==Xn Xi a=X0+z-Yx;if(a>=0)Qx+=link[a*(4*Yx+1)+2*Yx+b-a]Zq Qx>Z1){Z1=Qx;Q7=m*Jt+z;}Vh Z1==Xn)Zf Z1-=Hh*Za(Lf*Ur[b].Zy)/B;if(Z1>Y4[Lq){Y4[Lq=Z1;back[(Jc+1)*W1+Lq=Q7;}}}dp.Qo(Y4)Wr z=max_element(dp.Yk,dp.Yk+Jt)-dp.Yk Zq dp[z]==Xn)Zd;Z7>p(N)Y9 end=N;Zb Jc=n;Jc>0;--Jc Ya X0=Jc-Y2[z/Jt],idx=X0+z%Jt-Yx;Zh Z3&u=Ur[idx];end-=u.end-u.B6;Bw(Lu+u.B6,Lu+u.end,p.Yk+end);z=back[Jc*W1+z];}Vz(s,p);Bc exactBudget(Zk Yy N>18||La<=B)Zd;T8,L0),Z1(W3,B+1);Zg<Z0 char>Qy(W3);Z7>need(N,0);Ut)Zb p:V3)Jl|=1<<p;Z1[0]Ww Vt=0;Vt<W3;++Vt Yy Vt)Lf[Vt]=Lf[Vt&(Vt-1)]+O[Xv(Vt)]Zq Z1[Vt]>B Xi Wx=Uk(Vt)Yv X2=(W3-1)^Vt;X2;X2&=X2-1 Jx=Xv(X2)Zq(Jl&~Vt)||Wx<Vx||Wx>Vp)Zf ll Xc=Z1[Vt]+Lf[Vt]*Wu Y9 dest=Vt|Bi Zq Xc<Z1[Lq){Z1[Lq=Xc;Qy[Lq=v;}}Vh Z1.Hn<=B){Z7>p(N)Y9 Vt=W3-1;Pu=Qy[Vt];Vt^=1<<Ko;}s.W4 p);Yl}Bc exactBitmaskDP(Zk,Hl Yy N<2||N>15||J1;T8,L0)Ci<W3;++m)Lf[m]=Lf[m&(m-1)]+O[Xv(m)];Z7>need(N,0)Co;Z3 Jm>{Va NEG=-1e100;Lr>dp(Zr)W3*N,NEG);Zg<uint8_t>par(Zr)W3*N,255)Vi cw=Zy*Xl;Ut Tr!Jl&&Vx==0)dp[Zr)Bi*N+v]=-cw*Hj)(L0*Wu)Ci<W3;++m Yy(m&1023)H7&&J1{}Y9 Wx=Uk(m)Zq Wx>=N)Zf ll c=Lf[m];Va*Qn=&dp[Zr)m*N]Yv U9=((W3-1)^m);U9;U9&=U9-1 Jx=Xv(U9)Zq(Jl&~m)||Wx<Vx||Wx>Vp V5 costTerm=cw*Hj)(c*Wu),J6=NEG;Zc bestU=-1;Zb ub=m;ub;ub&=ub-1 Qz=Xv(ub)Vi Qx=Qn[u]Zq Qx<=-1e90 V5 nv=Qx+V8*sv(Jk Vk(Jk-costTerm;if(nv>J6){J6=nv;bestU=u;}Vh bestU>=0){Zw idx=Zr)(m|Bi)*N+v;if(J6>dp[idx]){dp[idx]=J6;par[idx]=(uint8_t)bestU;}}}}Zc B8=Cg bestVal=NEG;Ut W6 Qx=dp[Zr)(W3-1)*N+v]Zq Qx>bestVal){bestVal=Qx;B8=v;}Vh B8<0)Zd{};Z7>p(N)Y9 m=W3-1,Wy=B8;Pu=Wy;Zc Qp=par[Zr)m*N+Wy];m^=(1<<Wy);Wy=Qp;Pb p;}Vi Zy=V7;Zb iter=0;iter<5 Bh;++iter Cr));Z3 p=Q3=V6;C3);}}Ke smallSearch(Zk,Hl){Z7>Wm(N),need(N)Co;Z0 visits=0;Ys stopped=Zs Z3 dfs=[&](Z3&&self,Pc,Zc Vt,ll Lf,ll Xc,Za g,Za e)->Yp{if((++visits&4095)H7&&Zn>=Zz)stopped=Hk if(stopped||Xc>B)Zd;if(k==N W6 f=logq(g)-Za(Xc)/B-0.002*e;if(f>Wa){s.W4 Wm);Yl}Zd;}Ut Tr!(Vt&Bi)&&Vp<k)Zd;Ut Yy(Vt&Bi)||(Jl&~Vt)||Vx>k Xi X1=k?Wm[Pk:-1;Wm[k]=v;self(self,k+1,Vt|Bi,Lf+Kp,Xc+Vy*Lf+POUT[v]*Kp,g+sv(Pi,e+rv(Pi);}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;Bc exactWindowDP(Zk,Hl Yy N<=15||J1;Zg<Z7>>C(N+1);Zg<ll>forcedO(N+1,L0)Y9 maxC=0;Yn<=Ht){Ut Yy Vp<k)forcedO[k]+=Kp;Y1 Vx<k&&Vp>=k)C[k].Kz;}maxC=Xk maxC,U7 C[k]Yi)Zq maxC>20)Zd;}Zg<Z7>>bitOf(N+1,Z7>(N,-1));Yn<=Ht)Zb Kg
<U7 C[k]Yi;++b)Hv[C[k][b]]=b;Z3 Jm>{Yr St{Zj Vt;X6 X1;Za Qx;Zc Qy;};Zg<Zg<pair<X6,X6>>>Hb(N+1);Zg<Zg<St>>lay(2);lay[0].Zm{0u,-1,Bp,-1});Ud HSIZE=1<<20,MAX_ST=24000;Zg<Zv>hkey(HSIZE,Hm);Z7>hval(HSIZE,-1),Tn;Tn.reserve(16384);Yn<Ht Yy(k&7)H7&&J1{}Y9 B9=0,Jv=-1;Z7>elig;Ut)if(Vx<=k&&Vp>=k){elig.Kz Zq Vp==k Yy Hv[v]>=0)B9|=1<<Hv[v];Vm Jv=v;}}Zc szK=U7 C[k]Yi,nextBit[22]Yv Kg<szK;++b)nextBit[b]=bitOf[W9[C[k][b]];Yr EI{Zc v,ob,nb;Zj preq;};Zg<EI>einf;Ca:elig){Ys blk=Zs Zj preq Ww u:V3 Yy Qq<k Xi bu=Hv[u]Zq bu>=0)preq|=1u<<bu;Vm{blk=Hk Xh}Vh!blk)einf.Zm{v,Hv[v],bitOf[W9[v],preq});}Z3&curL=lay[k&1];Z3&Jw=lay[!(k&1)];Jw.clear()Yv Wx:Tn){hkey[Wx]=Hm;hval[Wx]=-1;}Tn.clear()Yv si=0;si<U7 curL Yi;++si){Zh St&st=curL[si];Zj missM=Ky B9&~st.Vt;Zc nMiss=Uk(missM)+(Jv>=0?1:0)Zq nMiss>1)Zf ll Lf=forcedO[k];Zj mm=st.Vt,proj=0;Y8 mm Ya b=Xv(mm);mm&=mm-1;Lf+=O[C[k][b]]Y9 nb=nextBit[b]Zq nb>=0)proj|=1u<<nb;}for(Zh Z3&ei:einf Jx=ei.v;if(ei.ob>=0&&((st.Vt>>ei.ob)&1u)Tz nMiss==1 Yy Jv>=0 Yy v!=Jv)Zf}Y1 ei.ob<0||!((missM>>ei.ob)&1u))Zf Vh(ei.preq&~st.Vt)!=0)Zf Zj nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Vi lk=st.X1>=0?(V8*sv(st.Pi Vk(st.Pi):Bp;Za nv=st.Qx+lk-Zy*Za(Lf*Wu)*Xl;Zv Wn=((Zv)nm<<10)|(Zv)(v+1)Y9 h=Jf Wn*0x9e3779b97f4a7c15ULL)>>(64-20));Y8 hkey[h]!=Hm&&hkey[h]!=Wn)h=(h+1)&(HSIZE-1)Zq hkey[h]==Hm){hkey[h]=Wn;hval[h]=U7 Jw Yi;Tn.Zm h);Jw.Zm{nm,(X6)v,nv,si})Tt{Zc ix=hval[h]Zq nv>Jw[ix].Qx){Jw[ix].Qx=nv;Jw[ix].Qy=si;}}}Vh Jw.Xd)Zd{}Zq Jw Yi>MAX_ST){J8(Jw.Yk,Jw.Yk+MAX_ST,Jw.Qr,[](Zh St&a,Zh St&b){Zd a.Qx>b.Qx;});Jw.U8(MAX_ST);}Hb[W9.reserve(Jw Yi)Zi Z3&v:Jw)Hb[W9.emplace_back(v.X1,v.Qy);}Z3&fin=lay[N&1]Zq fin.Xd)Zd{}Y9 bi Ww i=1;i<U7 fin Yi;++i)if(fin[i].Qx>fin[bi].Qx)bi=i;Z7>ord(N)Y9 ci=bi;Y0=N;k>=1;--k){ord[Pk=Hb[k][ci].W2;ci=Hb[k][ci].Xx;Pb ord;}Vi Zy=V7;Zb it=0;it<5 Bh;++it Cr));Z3 p=Q3=V6 Vi prevBest=Wa;C3);Y1 it>=1&&fabs(Wa-prevBest)<Wl)Xh}Bc holeDP(Zk,Za dl Ya n=N;if(n<=14||Zn>dl)Zd;V0 W=14,F=(1<<W)-1;Vf dp[16384];Vg ls[16384],sl[16384];Ze signed char pr[16384];Z7>o=Z4;Zc i0=1;Za wv=1e18;Y0=1;k<n;k Bd x=o[Pk,y=o[k]Vi v=Z5*sv(x,y)Vk(x,y)Zq v<wv){wv=v;i0=k;}}Zc i=i0-W/2;if(i<0)i=Ce(i>n-W)i=n-W;Zc g[14]Yv t=0;t<W;t++)g[t]=o[i+t]Y9 bf=i?o[i-1]:-1,X=U7 Ym[i]Vi sp=Z5;Zc pm[14]V2<W;a++){pm[a]Ww Kg<W;b++Tr a!=b&&isAnc(g[b],g[a]))pm[a]|=1<<b;}Zb m=0;m<=F;m++)dp[m]=-1e30;dp[0]=0;ls[0]=bf;sl[0]Ww m=0;m<F;m++Yy dp[m]<=-1e29 Xi p=i+Uk(m),pv=ls[m],cx=X+sl[m]Yv Kr Yy(m&(1<<w))||(pm[w]&~m)Xi a=g[w]Zq p<lo[a]||p>hi[a]V5 c=dp[m]+sp*sv(pv,a)Vk(pv,a)-(Hj)cx*Le[a]+Hj)O[a]*POUT[a])*Xl;Zc nm=m|(1<<w)Zq c>dp[nm]){dp[nm]=c;ls[nm]=a;sl[nm]=sl[m]+U7 O[a];pr[nm]=(signed char)w;}}Vh dp[F]<=-1e29)Zd;Zc m=F;Zb t=W-1;t>=0;t--Ya w=pr[m];o[i+t]=g[w];m&=~(1<<w);}Vz(s,o)Wr main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Va TL=atof(envs("ROUTE_TL","4.75"));RNG Vc(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);readAll();N Ph;L0=Xw;B=Xw;Qv.U8(N);O.U8(N);Le.U8(N);POUT.U8(N);Bo=0;Ui){Qv[i]=readReal();O[i]=Xw;Le[i]=Xw;POUT[i]=Xw;Bo+=Qv[i];C4+=Le[i]*L0+O[i]*POUT[i];}SR.assign(Zr)N*N,0)Pz]=Yz Cd,100000u)Pz]|=Yz Cd,1000u)<<17;Zc M Ph;K3.W7,{});Ub.W7,{})Yv e=0;e<M;e++Qz Ph-1,v Ph-1;K3[u].Kz;V3.Zm u);}lo.U8(N);hi.U8(N);Ui){lo[i]Ph-1;hi[i]Ph-1;}U=Bo+100.0*(Ho);Xl=V7/Hj)B;Pd;Ui)Ck}Vi maxRowS Ww Ua<N;a++W6 m Ww Kg<N;b++)m=Xk m,sv(Qs);maxRowS+=m;}Ta=Xk V7,Bo+0.7*maxRowS);toll=.15;slotPrices();K8(V7/Ta);U2;Cw>Q5;Z7>edf=Kx[](Zc,Qb Vv(v);}Ln edf.Xd||
!X4(edf)){V9 none(N,0);edf.clear();edfFrom(none,0,&edf);}Pj"edf",edf}Ln N>1)Pj"sidney",Q4(sidneyOrder(Bg 0.14,Zn+0.55)))}Ln N>1)Pj"nn",Kx[](Zc X1,Qb X1<0?1e-9*Vv(v):wEdge(Pi;})})Vi Qu=Ce(N>1&&N<=600)Pj"cc",Q4(cycleCoverPath(Qu))}Ln N>10)jointSeeds(Q5,Vc,TL*0.13);Zo Wy;Ys have=Zs Za bestSeedF=-Z9;ll Wj=numeric_limits<ll>::Xk)Zi Z3&[name,p]:Q5 Yy!X4(p))Zf ll c=V6 Vi f=scoreF(p);Ys better=!have||(c<=B&&(Wj>B||f>bestSeedF))||(c>B&&Wj>B&&c<Wj)Zq better){Wy.W4 p);have=Hk bestSeedF=f;Wj=c;}Vh!have Yy!X4(edf))Zd 1;Wy.W4 edf);}Yw(Wy);Ys exact=N<=10&&smallSearch(Wy,TL*0.8)Zq N>=2&&!exact){exactBudget(Wy)Zq N<=15)exactBitmaskDP(Wy,Bg 0.30,Zn+0.6));Vm exactWindowDP(Wy,Bg 0.25,Zn+0.45)Ln Wy.Xc>B){Hi(Wy,Vc,7,1,1e10,TL*0.2)Yv Jp=0;Jp<8&&Wy.Xc>B&&Zn<TL*0.18;++Jp)mergeChains(Wy,Vc,0,N,1e6)Yv restart=0;Wy.Xc>B&&Zn<TL*0.96;++restart){Zo To=Wy;if(restart%3==1){Zh Z3&p=Q5[Zu(Q5 Yi)].Xx;if(X4(p))To.W4 p);}budgetPhase(To,Vc,Bg 0.96,Zn+TL*0.065)Ln To.Xc<Wy.Xc)Wy=Ls(To)Zq Wy.Xc>B)Hi(Wy,Vc,7,1+Zu(5),1e10,TL*0.96);}}Yw(Wy);{Zc mobility=0;U6)mobility+=hi[i]-lo[i]Vi cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;anneal(Wy,Vc,TL*(N<50?.962:cutoff),.7);Wy=Xb?Wy:Jq;if(N>=50&&!Xb W6 tm=Zn Zq Hq)net.solve(Wy,Bg.945,tm+TL*0.05));buildNetEdges()Vi preBF=Wa;Ze Band w;w.apply(Wy,Vc,TL*.98)Zq Hq&&Wa>preBF+Wl&&Zn<TL*.990){Wy=Jq;net.solve(Wy,Bg.992,Zn+TL*0.015),Tp,Hq-960));}}}{Zo hd=Xb?Wy:Jq;holeDP(hd,Bg 0.97,Zn+TL*0.1));}Zo s=Xb?Wy:Jq;polish(s,TL*0.994)Zq!Xb&&Zn<TL){s=Jq;polish(s,TL);}}Q0&out=Xb?Wy.p:Jq.p;string buf Ql){buf+=to_string(out[Bq?Ho-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;}
