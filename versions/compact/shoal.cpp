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
#define Zx pressure
#define Zy price
#define Zz deadline
#define Z0 unsigned
#define Z1 best
#define Z2 range
#define Z3 auto
#define Z4 s.p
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
#define Yi .size()
#define Yj [505]
#define Yk begin()
#define Yl offerBest(s);
#define Ym Zb k=0;k
#define Yn s.PO
#define Yo Zb u=0;u<N;
#define Yp Zd true;
#define Yq struct
#define Yr void
#define Ys bool
#define Yt Zh Zk
#define Yu s.PP
#define Yv offerBest
#define Yw width
#define Yx ;Zb
#define Yy min(
#define Yz else if(
#define Y0 count
#define Y1 precedenceBlock(s
#define Y2 (Zc a,Zc b)
#define Y3 next
#define Y4 ){if(
#define Y5 prefix
#define Y6 while(IN[IP]>='0'&&IN[IP]<=
#define Y7 while(
#define Y8 ;Zc
#define Y9 sizeof(Zc)
#define Xa cost
#define Xb weight
#define Xc distance
#define Xd empty()
#define Xe right
#define Xf break;
#define Xg max(
#define Xh Ya a=m.a,b=m.b,c
#define Xi recent
#define Xj impossible
#define Xk 524287)
#define Xl INV_B
#define Xm __builtin_ctzll
#define Xn value
#define Xo diff
#define Xp fraction
#define Xq mainPass
#define Xr Zb j=0;j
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
#define X2 Z4[k]
#define X3 validOrder
#define X4 side
#define X5 int16_t
#define X6 preferred
#define X7 forbidden
#define X8 RNG&rng
#define X9 Zh Za
#define Va rng.Y3()
#define Vb rng
#define Vc total
#define Vd iters
#define Ve Ze Za
#define Vf Ze Zc
#define Vg 131071)
#define Vh }if(
#define Vi scale
#define Vj ;Za
#define Vk else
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
#define Vw Zb Z5
#define Vx Yg[v]
#define Vy pred[v]
#define Vz 1.0/Xg 1.0,Qsum+
#define V0 fullCost(p)
#define V1 1.0
#define V2 slope
#define V3 Zh Zc
#define V4 Zg<char>
#define V5 -0.002*rv
#define V6 pred
#define V7 coalFwd
#define V8 Zb k
#define V9 constexpr Zc
#define Ua m.c
#define Ub x=Z4[a],y=Z4
#define Uc m.a
#define Ud BEST.p.Xd
#define Ue Z9<N;i++
#define Uf Yx a=0;a<N;
#define Ug Move
#define Uh )Zf Za
#define Ui a=0;a
#define Uj deltaF(s,m
#define Uk (IN[IP++]-'0')
#define Ul frac
#define Um clamp(
#define Un considerRoute(s,p)
#define Uo dGi;s.Ei+=m.dEi;s.syncGE(
#define Up coalBwd
#define Uq units
#define Ur chain
#define Us Za Zy,Za Zx
#define Ut Yn[b]-Yn[a]
#define Uu .001+38*Yy.01,Yh)
#define Uv s.at
#define Uw Z4[i
#define Ux prepareIncoming()
#define Uy Yu[b]-Yu[a]
#define Uz accepted
#define U0 makeCandidates()
#define U1 r.Z2
#define U2 IN[IP]==
#define U3 v:succ[u]
#define U4 Z9<N;++i
#define U5 Vw v++)if(rem[v]
#define U6 (Zc)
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
#define Wp Z6 Ys
#define Wq V8=a;k<b;k++
#define Wr deltaBlock(s,m)
#define Ws Vv+O[v]*POUT[v]
#define Wt len
#define Wu ;}Zc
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
#define W8 Xa+=m.dC;s.Gi+=m.Uo)
#define W9 cur
#define Qa rebuild
#define Qb prevDepth
#define Qc costPrice
#define Qd incumbent
#define Qe candidate
#define Qf 1ULL<<
#define Qg .jobs
#define Qh ){Za
#define Qi Vb.uni()
#define Qj ;Ym<N;k++
#define Qk rank
#define Ql row
#define Qm swap
#define Qn prev
#define Qo hi[u]
#define Qp end()
#define Qq a,b)
#define Qr memcpy
#define Qs coverBound
#define Qt win
#define Qu val
#define Qw parent
#define Qx __builtin_popcount
#define Qy Ya u
#define Qz Zh Z7>
#define Q0 ;memmove(p
#define Q1 =0;Zb
#define Q2 cutoff=Xg 0.,ans.Wm-noise)-center
#define Q3 solveLinear(V2,Zy)Zr p.Xd)Xf ll c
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
#define Ji Xi.Y0
#define Jj Yx Z5++v
#define Jk u,v)
#define Jl need[v]
#define Jm solveLinear=[&](Za V2,Za Zy)->Z7
#define Jn >>19)
#define Jo alternatives(s);U0;initQ(Zt);Ux
#define Jp pass
#define Jq edgeScale
#define Jr coin
#define Js span
#define Jt available
#define Ju mustFresh
#define Jv nxtL
#define Jw Ya v
#define Jx Z4.data()
#define Jy s,Vb,m
#define Jz Zo>=Zz)Zd
#define J0 refreshValues(s);refreshBad(s)
#define J1 v=0;Y6'9')v=v*10
#define J2 x=Z4[p1],y=Z4[p2
#define J3 Yf Xh=m.j,d=Ua+1
#define J4 bestV
#define J5 PREFN
#define J6 nth_element
#define J7 short
#define J8 netEdgeFreq
#define J9 netStrength
#define Ka job
#define Kb Ze Z7
#define Kc Ze Ys
#define Kd Vw++v
#define Ke Zh{Zd
#define Kf lo[u]
#define Kg r.Y3()
#define Kh Zi Zw i=0;i
#define Ki ;Zh Zj M=0x1FFFFu;Je=Jf n1&M)
#define Kj 56&15)<activeP&&na)u=active[(
#define Kk .001
#define Kl BEST
#define Km Mask
#define Kn m.dC
#define Ko p[k]
#define Kp O[v]
#define Kq Yg[u]
#define Kr y==x||y==x+1)Yb
#define Ks Y2{Zd(a<0||b<0)
#define Kt changed
#define Ku .000002
#define Kv ranking
#define Kw choices
#define Kx scheduleBy(
#define Ky (Zj)
#define Kz Zm v)
#define K0 Zk,Zn&w
#define K1 Xi.Y3[u][
#define K2 Zy=Yy 1e6,Zy*2.5+0.5);Yz Zy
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
#define Hj true;
#define Hk Za Zz
#define Hl ~0ULL
#define Hm back()
#define Hn N-1
#define Ho template<class
#define Hp net.n
#define Hq Xq&&Zt
#define Hr Qt.Vc
#define Hs N;++k
#define Ht crossed[u]
#define Hu bitOf[k]
#define Hv pair<Zc,Zc
#define Hw b=0;b
#define Hx temp+(b-a)
#define Hy Ya p1=Uc,p2=Ua
#define Hz Ug m Zr!propose(Jy)Uh d=Uj
#define H0 Za)Gi*0.001;E=(Za)Ei*0.001
#define H1 ;Jg=Jf n1 Vr+(n2 Vr+(n3 Vr
#define H2 Jg+=Jf t Vr+(z Vr)-Jf l Vr
#define H3 Wn>=0?Wn:coins[Va&4095]/Wa
#define H4 )if(
#define H5 (branch?Xv:Z1)
#define H6 Zh Yf Xh=Ua,lenA=b-a,lenB
#define H7 seen
#define H8 )Zr
#define H9 ==0
#define La >>16
#define Lb ){Z3
#define Lc s.Xa
#define Ld ]Zr v<0)Yb
#define Le Yt,RNG&r,Ug&m
#define Lf ;Zj e=Zl[x][y]
#define Lg Un Zr c>B)K2>V1)Zy=Xg V1
#define Lh ctx
#define Li ANC_W
#define Lj indeg
#define Lk place
#define Ll fresh
#define Lm merit
#define Ln extension
#define Lo chainStep
#define Lp Z6 Za
#define Lq Yb Zc
#define Lr dest]
#define Ls Zg<Za
#define Lt std::move
#define Lu refresh(s
#define Lv Z4.Yk
#define Lw Zy,Zx
#define Lx tableQ[u]
#define Ly [i])
#define Lz Zc(PIN Ly,X5(lo Ly,X5(hi Ly
#define L1 i][j]
#define L2 Xx i,Zc j
#define L3 -Jf o1 Vr+(o2 Vr+(o3 Vr
#define L4 Zr t>Zz)Xf Za Ul=(t-Xy)
#define L5 w=Xg 0,Xg LOK[j]-sh,HIK
#define L6 PIN
#define L7 ANC_BS
#define L8 DESC_BS
#define L9 placed
#define Ta listSchedule
#define Tb QG_EST
#define Tc feasibleSwap
#define Td gammaX
#define Te old
#define Tf update
#define Tg reverse
#define Th origin
#define Ti retried
#define Tj stop
#define Tk target
#define Tl soft
#define Tm closeWindows
#define Tn stride
#define To MAX_ST
#define Tp touched
#define Tq attempt
#define Tr envs(
#define Ts Xg 0
#define Tt logq(G
#define Tu 0;Za
#define Tv ;}Vk
#define Tw Ua+1
#define Tx tax[Wj
#define Ty .002*rv
#define Tz minv[j]
#define T1 )Zf if(
#define T2 invQ[v]
#define T3 Uc=a;Jh
#define T4 Ur[1]Qg
#define T5 w[Zq)a*n+nxt
#define T6 Ya L5[j]+sh));mx=Xg mx
#define T7 V3 W0=1<<N;Zg<ll>Lh(W0
#define T8 rev
#define T9 bid
#define Ba gap
#define Bb -Yn
#define Bc i+1
#define Bd &&Zo<Zz
#define Be (1<<v)
#define Bf W9,Yy TL*
#define Bg BADA[U1(Wx)]
#define Bh p+x,Y9*y)
#define Bi s.Qa(Uc,Ua);
#define Bj SR[Zq)a*N+b]
#define Bk Je+=Jf t&Vg+(z&Vg)-Jf
#define Bl Qsum
#define Bm 0.0
#define Bn mirrored
#define Bo canBeAdj
#define Bp priority
#define Bq incoming
#define Br smithWithin
#define Bs base
#define Bt Jh-Uc,y=Tw-Jh,t Yj Zr x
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
#define B9 (Za
#define Ca Zb v
#define Cb -Yu
#define Cc Yj Yj
#define Cd readMilli()
#define Ce Yt,X8
#define Cf -1;Za
#define Cg BESTV[a]
#define Ch Yx m=1;m
#define Ci (e&Xk*Kk*Yh
#define Cj w=0;w<W;w++
#define Ck data0[i]={Zc(O Ly,Lz
#define Cl i=Hn;i>=0;i--Qy=topo
#define Cm Kh<q Yi;i++)for(Z3&e
#define Cn 7)<oldP&&Ji>=4){v=K1
#define Co t,Y9*x)Tv{Qr(t,Bh Q0
#define Cp j++T6,w);sum+=w*Xb[j
#define Cq Qh V2=Vz(Ud?s.G:Kl.G
#define Cr add
#define Cs ans
#define Ct skipWs()
#define Cu (Vd&8191)H9
#define Cv Zg<pair<string,Z7>>
#define Cw ++Jp){U4 Qh Z1=-1e6
#define Cx e.cap>Wk&&lvl[e.to]
#define Cy Yx X4=0;X4<2;X4++Ya
#define Cz Jj)Zb u:Vy)Jl|=1<<u
#define C0 Jf o1&M)+(o2&M)+(o3
#define C1 [i]-res[j]:Xb[L1-T9
#define C2 Yb Xw=2;T3=b;Ua=d-1
#define C3 ;Bk l&Vg+(h&Vg);H2+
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
#define Pg };Yq
#define Ph w.Y5
#define Pi =U6 Xt
#define Pj X0,v)
#define Pk Q5.Zm{
#define Pl t-1]
#define Pm Uw-1]
#define Pn w.Vl(s
#define Po (k<64?a:b)
#define Pp ready.push({Vn,v})
#define Pq *Xl,-0.5*Vi,2.0*Vi
#define Pr Y4!(k&3)&&Zo>Tj)Xf
#define Ps V8=Hn;k>=0;--k){Ko
#define Pt p=Jx+Uc,x=Bt<y){Qr
#define Pu x=Jp%2?T9[i]:res[i
#define Pv ;Zj l=sr(x,v),h=sr
#define Pw ,z=sr(y,v)C3(h Vr)
#define Px Kh<Zq)N*N;i++)SR[i
Yq RNG{Zv s;explicit RNG(Zv x):s(x?x:88172645463325252ULL){}Zv Y3(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Za uni(){Zd(Y3()>>11)*(V1/9007199254740992.0)Wu Z2(Zc n){Zd U6(((Y3()W2*(Zv)Ky n)W2;}};Ze Zh char*Tr Zh char*k,Zh char*d){Zh char*v=getenv(k);Zd v?v:d;}Ze V4 IN;Ze Zw IP=0;Yc readAll(){IN.U7(1<<22);Zw Wt=0 Zi;;Y4 Wt==IN Yi)IN.U7(IN Yi*2);Zw r=fread(IN.data()+Wt,1,IN Yi-Wt,stdin)Zr r==0)Xf Wt+=r;}IN.U7(Wt);IN.Zm 0);B8 Ct{Y7 IN[IP]&&(U2' '||U2'\n'||U2'\r'||U2'\t'||U2'\v'||U2'\f'))IP++;}Ze ll Xt{Ct;ll J1+Uk;Zd v;}Ze Zj Cd{Ct;Zj J1+Ky Uk;v*=1000;if(U2'.'){IP++;Zj Vi=100;Y6'9'){v+=Vi*Ky Uk;Vi/=10;}Pb v;}Ve readReal(){Ct Vj J1+Uk Zr U2'.'){IP++Vj f=0.1;Y6'9'){v+=Uk*f;f*=0.1;}Pb v;}Vf N;Ze ll L0,B;Ze Ls>Qv;Ze Zg<ll>O,L6,POUT;Ze Zg<Zj>SR;Ze Zg<Z7>>K3,V6;Kb>lo,hi;Ve Bl,U;Z6 Zj sr Ks?0u:Bj;}Lp sv Ks?Bm:B9)(Bj&0x1FFFFu)*0.001;}Lp rv Ks?Bm:B9)(Bj Vr*0.001;}Lp logq(Za G){Zd U==0?Bm:log(Xg Bl+G,Wk));}Ve Xl=V1;Vf DPCAP=28,DPIT=8,DPBEAM=60000;Ve DPT=0.35,DPSLK=0.9;Lp dlogqFast(Za G,Za invQG,Za dG Y4 U==0)Zd Bm;if(invQG>V1||Bl+G+dG<V1)Zd Tt+dG)-Tt)Vj x=dG*invQG;if(x>=0.05||x<=-0.05)Zd Tt+dG)-Tt);Zd x*(V1-x*(0.5-x*(V1/3.0-x*0.25)));}Lp fastAccept(Za z Qh zc=z>-20.0?z:-20.0;zc=zc<Bm?zc:Bm;int32_t U8=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Qr(&r,&U8,sizeof r)Vj v=z>-20.0?B9)r:Bm;Zd z>=Bm?V1:v;}Kc Bn;Ze ll C4;Ze ll fullCost(Qz&p){ll Lh=0,c=C4;Zb a:p){c+=L6[a]*Lh;Lh+=O[a];Pb c;B8 fullGEi(Qz&p,ll&Gi,ll&Ei){Gi=Ei=0;Ym+1<N;k++){Zj v=SR[Zq)Ko*N+p[W5];Gi+=v&0x1FFFFu;Ei+=v>>17;}B8 fullGE(Qz&p,Za&G,Za&E){ll Gi,Ei;fullGEi(p,Gi,Ei);G=(H0;}Ve scoreF(Qz&p Qh G,E;fullGE(p,G,E);Zd Tt)-B9)V0/B9)B-0.002*E;}Kc X3(Qz&p Y4(Zc)p Yi!=N)Yb Z7>Wv(N,-1)Qj Y4 Ko<0||Ko>=N||Wv[Ko]!=-1)Yb Wv[Ko]=k;}Yd{if(Wv[u]<Kf||Wv[u]>Qo)Yb Zb U3)if(Wv[u]>=Wv[v])Yb}Yp}Yq Data{Zc o,p;X5 e,l;};Ze Data data0 Yj;Kb>topo;Vf Li=0;Ze Zg<Zv>L7,L8;Wp isAnc Y2{Zd(L7[Zq)a*Li+(b>>6)]>>(b&63))&1ULL;}Wp hasInter Y2{Zh Zv*da=&L8[Zq)a*Li],*ab=&L7[Zq)b*Li]Yx w=0;w<Li;++w)if(da[w]&ab[w])Yp Yb}Wp Bo Y2{Zd a!=b&&!isAnc(Qq&&Xg lo[a]+1,lo[b])<=Yy hi[a]+1,hi[b])&&!hasInter(Qq;B8 Pd{Z7>Lj(N,0);Yd Zb U3)Lj[v]++;topo.clear();Z7>st;Yd if(!Lj[u])st.Zm u);Y7!st.Xd Qy=st.Hm;st.pop_back();topo.Zm u)Yx U3 H4--Lj[v]H9)st.Kz Wu W=(N+63)/64;Li=W;Zg<Zv>desc(Zq)N*W,0),anc(Zq)N*W,0)Yx Cl[i]Yx U3){desc[Zq)u*W+v/64]|=Qf(v%64)Yx Cj)desc[Zq)u*W+w]|=desc[Zq)v*W+w];}}Ue Jw=topo[i]Yx u:Vy){anc[Zq)v*W+u/64]|=Qf(u%64)Yx Cj)anc[Zq)v*W+w]|=anc[Zq)u*W+w];}}L7=anc;L8=desc;Z3 members=[&](Zh Zg<Zv>&bs,Zc u){Z7>out;Zb Cj){Zv x=bs[Zq)u*W+w];Y7 x Ya b=Xm(x);out.Zm w*64+b);x&=x-1;}Pb out;}Yx round=0;round<4;round++){Ys Kt=Zs Zb Cl[i];Z7>d=members(desc,u)Zr d.Xd)Zf Z7>hs;Ca:d)hs.Zm Vn);sort(hs.Yk,hs.Qp)Y8 Z1=Qo Zi Zw k=0;k<hs Yi;k++)Z1=Yy Z1,hs[k]-U6(k+1)H8 Z1<Qo){Qo=Z1;Kt=Hj}}Ue Jw=topo[i];Z7>a=members(anc,v)Zr a.Xd)Zf Z7>ls;Zb u:a)ls.Zm Kf);sort(ls.rbegin(),ls.rend())Y8 Z1=Vu Zi Zw k=0;k<ls Yi;k++)Z1=Xg Z1,ls[k]+U6(k+1)H8 Z1>Vu){Vu=Z1;Kt=Hj}Vh!Kt)Xf}}Kc edfFrom(Zh V4&L9,Zc Xy,Z7>*out=nullptr){Z7>Lj(N,0);Yd if(!L9[u])Zb U3)Lj[v]++;Zg<Z7>>bucket(N+1);priority_queue<Hv>,Zg<Hv>>,greater<Hv>>>ready;Z3 release=Xx v,Pc Y4 Vu<=k)Pp;Vk bucket[Vu].Kz;};Yd if(!L9[u]&&Lj[u]H9)release(u,Xy)Yx k=Xy;k<N;k++){Ca:bucket[k])Pp;bucket[k].clear(H8 ready.Xd)Yb Z3[h,v]=ready.top();ready.pop(H8 h<k)Yb if(out)out->Kz Yx w:K3[v]H4--Lj[w]H9)release(w,k+1);}Yp}Ho Priority,class OnPick>Kb>Ta(Priority Bp,OnPick onPick){Z7>Bq(N),due(N),Wl;V4 L9(N)Jj){Bq[v]=Vy Yi;++due[Vn];}
Ym<Hs Ya Y0=0,cut=k Zi;cut<N;++cut){Y0+=due[cut]Zr Y0>=cut-k+1)Xf}Zc Z1=-1,X0=k?Wl.Hm:Cf Xn=-Z8 Jj Y4 L9[v]||Bq[v]||Vu>k||Vn>cut||Vn<k Uh x=Bp(Pj Zr x>Xn){Z1=v;Xn=x;}Vh Z1<0)Zd{};Wl.Zm Z1);L9[Z1]=1;--due[hi[Z1]]Yx v:K3[Z1])--Bq[v];onPick(Z1);Pb Wl;}Kb>Kx Zh function<Za(Zc,Zc)>&Bp){Zd Ta(Bp,[]U6{});}Kb>Q4(Qz&desired){Z7>Qk(N)Qj)Qk[desired[k]]=k;Zd Kx Xx,W7-B9)Qk[v];});}Ve Tb=V1;Lp wEdge Y2{Zd sv(Qq-0.002*Tb*rv(Qq;}Ve Vs(W7 Kp==0?1e18:B9)Vv/B9)Kp;}Yq Dinic{Yq E{Zc to;Za cap;Zc T8;};Zg<Zg<E>>g;Z7>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Yr Cr(Zc a,Zc b,Za c){g[a].Zm{b,c,U6 g[b]Yi});g[b].Zm{a,0,U6 g[a]Yi-1});}Ys bfs(Zc s,Zc t){fill(lvl.Yk,lvl.Qp,-1);lvl[s]=0;Z7>q{s}Cm:g[q[i]]H4 Cx<0){lvl[e.to]=lvl[q[i]]+1;q.Zm e.to);Pb lvl[t]>=0;}Za dfs(Zc v,Zc t,Za f Y4 v==t)Zd f;Zb&i=it[v];i<U6 g[v]Yi;i++){E&e=g[v][i]Zr Cx==lvl[v]+1 Qh d=dfs(e.to,t,Yy f,e.cap)H8 d>Wk){e.cap-=d;g[e.to][e.T8].cap+=d;Zd d;}}Pb 0;}Za K4(Zc s,Zc t Qh f=0;Y7 bfs(s,t)){fill(it.Yk,it.Qp,0);Y7 Za d=dfs(s,t,1e300))f+=d;Pb f;}V4 sourceSide(Zc s){V4 H7(g Yi,0);Z7>q{s};H7[s]=1 Cm:g[q[i]]H4 e.cap>Wk&&!H7[e.to]){H7[e.to]=1;q.Zm e.to);Pb H7;}};Kb>Br(Zh V4&inSet){Z7>X1(N,0)Yx Z5 v++H4 inSet[v])Zb u:Vy)if(inSet[u])X1[v]++;priority_queue<pair<Za,Zc>>pq;Vw v++H4 inSet[v]&&!X1[v])pq.push({Vs(v),-v});Z7>out;Y7!pq.Xd Jw=-pq.top().Xv;pq.pop();out.Kz Yx w:K3[v]H4 inSet[w]&&--X1[w]H9)pq.push({Vs(w),-w});Pb out;}Kb>sidneyOrder(Hk){V4 rem(N,1)Y8 K5=N;Z7>out;Y7 K5>0 Bd){Z7>avail;U5){Ys ok=Hj Zb u:Vy)if(rem[u]){ok=Zs Xf}if(ok)avail.Kz Wu zero=-1;Ca:avail)if(Kp==0){zero=v;Xf}if(zero>=0){out.Zm zero);rem[zero]=0;K5--;Zf}Zc J4=avail[0]Yx v:avail)if(Vs(v)>Vs(J4))J4=v;V4 A(N,0);A[J4]=1;Za K6=Vs(J4),Vi=1;U5)Vi+=Vv+K6*Kp Yx iter=0;iter<40;iter++Ya s=N,t=N+1;Dinic d(N+2)Vj Wv=0;U5 Qh w=Vv-K6*Kp Zr w>0){d.Cr(s,v,w);Wv+=w;}Yz w<0)d.Cr(v,t,-w)Yx u:Vy)if(rem[u])d.Cr(v,u,1e300);}Za f=d.K4(s,t)Zr Wv-f<=1e-9*Vi)Xf V4 X4=d.sourceSide(s),C(N,0)Vj sp=0,so=Pe cnt=0;U5&&X4[v]){C[v]=1;sp+=Vv;so+=Kp;cnt++;Vh!cnt||so<=0)Xf Za nl=sp/so;if(nl<=K6*(1+Wk))Xf K6=nl;A=C;}Z7>part=Br(A)Yx v:part){out.Kz;rem[v]=0;K5--;}Vh K5>0)Ca:Br(rem))out.Kz;Zd out;B8 jointSeeds(Cv>&Q5,X8,Hk){Zg<ll>extra(N*N),initial(N);Yo++u)Kd){ll inversion=Xg 0LL,Kp*L6[u]-O[u]*Vv);extra[u*N+v]=inversion;initial[v]+=inversion;}X9 prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zi Za Zy:prices Y4 Zo>Zz)Xf Z3 loss=initial;Z3 Xn=Xx X0,W7 wEdge(Pj/Tb-Zy*Za(loss[v])/B+0.04*Qi/N;};Z3 picked=Xx u){Kd)loss[v]-=extra[u*N+v];};Z3 Wl=Ta(Xn,picked)Zr X3(Wl))Pk"joint",Lt(Wl)});}}Kb>assignment(Zh Ls>&w,Zc n,Za sign){X9 INF=Z8;Ls>u(n+1,0),v(n+1,0),minv(n+1);Z7>p(n+1,0),way(n+1,0);V4 used(n+1)Yx i=1;i<=n;i++){p[0]=i;Zc j0=0;fill(minv.Yk,minv.Qp,INF);fill(used.Yk,used.Qp,0);do{used[j0]=1;Zc i0=p[j0],j1=Tu Vl=INF;X9*Ql=&w[Zq)(i0-1)*n]Yx j=1;j<=n;j++H4!used[j]Qh W9=sign*Ql[j-1]-u[i0]-v[j]Zr W9<Tz){Tz=W9;way[j]=j0;Vh Tz<Vl){Vl=Tz;j1=j;}}Xr<=n;j++H4 used[j]){u[p[j]]+=Vl;v[j]-=Vl Tv Tz-=Vl;j0=j1;}Y7 p[j0]!=0);do{Zc j1=way[j0];p[j0]=p[j1];j0=j1;}Y7 j0);Pb p;}Kb>cycleCoverPath(Za&Qs Ya n=N+1;X9 FORBID=-1e7;Ls>w(Zq)n*n,FORBID)Uf a++)Zb Hw<N;b++Y4!Bo(Qq)Zf w[Zq)a*n+b]=wEdge(Qq;}Vw v++Y4 Vu==0)w[Zq)N*n+v]=Pf(Vn==Hn)w[Zq)v*n+N]=0;}Z3 p=assignment(w,n,-1);Z7>nxt(n)Yx j=1;j<=n;j++)nxt[p[j]-1]=j-1;Qs Q1 Ui<n;a++)Qs+=T5[a]];Z7>cyc(n,-1);Z3 label=[&](){fill(cyc.Yk,cyc.Qp,-1)Y8 c Q1 s=0;s<n;s++H4 cyc[s]<0 Ya x=s;Y7 cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;Pb c;}Y8 ncyc=label();Y7 ncyc>1 Qh Z1=-Z8;
Zc ba=-1,bb=-1;Zb Ui<n;a++Qh wa=T5[a]]Yx b=a+1;b<n;b++H4 cyc[a]!=cyc[b]Qh g=T5[b]]+w[Zq)b*n+nxt[a]]-wa-w[Zq)b*n+nxt[b]]Zr g>Z1){Z1=g;ba=a;bb=b;}}}Qm(nxt[ba],nxt[bb]);ncyc=label();}Z7>path;Zb x=nxt[N];x!=N;x=nxt[x])path.Zm x);Zd path;}Yq Zp{Z7>p,Wv;Zg<ll>PO,PP;ll Xa=0,Gi=0,Ei=Tu G=0,E=0,invQG=V1;Yr syncGE(){G=(H0;invQG=(Bl+G>=V1)?(V1/(Bl+G)):2.0;}Yr W1 Qz&perm){p=perm;Wv.W3,0);PO.W3+1,0);PP.W3+1,0);Qa(0,Hn);Xa=V0;fullGEi(p,Gi,Ei);syncGE();}Yr Qa(Zc a,Zc c){V8=a;k<=c;k++){Wv[Ko]=k;PO[W5=PO[k]+O[Ko];PP[W5=PP[k]+L6[Ko];}}Za F()Ke Tt)-B9)Xa*Xl-0.002*E Wu at(Pc)Ke(k<0||k>=N)?-1:Ko;}Pg Ug{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z6 Yr deltaBlock(Yt,Ug&m Xh=Ua;Zc pa=Uv(a-1),x1=Z4[a],xb=Z4[b-1],y1=Z4[b],yc=Z4[c],nc=Uv(c+1);Zj o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Ki+(n2&M)+(n3&M))-C0&M))H1)L3);ll OA=Ut,PA=Uy,OB=Yn[c+1]Bb[b],PB=Yu[c+1]Cb[b];Kn=OB*PA-OA*PB;}Wp precedenceBlock(H6=c-b+1;if(lenA<=lenB){Wq)Zb y:K3[X2]Ya q=Yg[y]Zr q>=b&&q<=c)Yb}}Vk{V8=b;k<=c;k++)Zb x:V6[X2]Ya q=Yg[x]Zr q>=a&&q<b)Yb}}Yp}Wp feasibleBlock(H6=c-b+1;Wq)if(k+lenB>hi[X2])Yb V8=b;k<=c;k++H4 k-lenA<lo[X2])Yb Zd Y1,m);}Z6 Yr applyBlock(Yf Ya*Pt(t,p,Y9*x)Q0,Bh;Qr(p+y,Co+y,p,Y9*x);Qr(p,t,Y9*y);}Bi}Z6 Yr deltaSwap(Yt,Ug&m Hy;Zc J2],a=Uv(p1-1),b=Z4[p1+1],c=Z4[p2-1],d=Uv(p2+1);Zj o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Ki+(n2&M)+(n3&M)+(n4&M))-C0&M)+(o4&M))H1+(n4 Vr)L3+(o4 Vr);ll OM=Yn[p2]Bb[p1+1],PM=Yu[p2]Cb[p1+1];Kn=(O[y]-O[x])*PM+O[y]*L6[x]+OM*L6[x]-O[x]*L6[y]-OM*L6[y];}Wp K7(Zh Yf Hy,J2]Yx z:K3[x]Ya q=Yg[z]Zr q>p1&&q<=p2)Yb}Zb z:V6[y]Ya q=Yg[z]Zr q>=p1&&q<p2)Yb}Yp}Wp Tc(Zh Yf Hy,J2]Zr hi[x]<p2||lo[y]>p1)Yb Zd K7(W6;}Z6 Yr applySwap(Yf){Qm(Z4[Uc],Z4[Ua]);Bi}Z6 Zc pickDist(X8 Y4 N<=1)Zd 1;Zv r=Va;Zj hi32=Ky(r W2,lo32=Ky r;Zc lim=(lo32<3435973837u)?Yy Hn,12):(Hn);Zd 1+U6(((Zv)hi32*Ky lim)W2;}Ze Zg<Z7>>X6;Kb>C5,J5;Ve res Yj,T9 Yj,Xb Cc,Q6,bPrice,Td;Vf Ww;Ve tax Cc,toll;Ze ll prof Cc;Vf lowP Yj,highP Yj;Yc slotPrices(){Ye Ya l=0,n=0;ll a Yj Yx Z5 v++H4 u!=v Y4 isAnc(Jk||Vn<=Kf)++l;Yz!isAnc(v,u)&&Vu<Qo)a[n++]=Kp*L6[u]-O[u]*Vv;}sort(a,a+n);ll*p=prof[u];p[l]=0;Ym<n;++k)p[l+W5=p[l+k]+a[k]Y8 x=lowP[u]=Xg l,Kf),y=highP[u]=Yy l+n,Qo);ll Bs=*min_element(p+x,p+y+1)Yx k=x;k<=y;k++)Ko-=Bs;}Yd Vw v++Ya l=Xg lowP[u],lowP[v]-1),r=Yy highP[u],highP[v]-1)Zr l>r){Tx=1e5;Zf}Z3 f=Xx k){Zd prof[u][k]+prof[v][W5;};Y7 l<r Ya m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Vk r=m;}Tx=Xl*f(l);}B8 K8(Za t){Q6=.72;bPrice=.55;Td=.48;Ww=4;Yo++u)Kd)Xb[Wj=Bo(Jk?sv(Jk*t-Ty(Jk-toll*Tx:-1e9;Zb Jp=0;Jp<Ww;Cw,Xv=Z1;Xr<N;++j Qh q=Jp%2?Xb[j]C1[j]Zr q>Z1)Xv=Z1,Z1=q;Yz q>Xv)Xv=q;Vh Xv<-10)Xv=Z1<-10?0:Z1;Za&Pu];x=.55*x+.45*(bPrice*Xv+(1-bPrice)*Z1);}}B8 alternatives(Yt){Zb Jp=0;Jp<2;Cw;Xr<N;++j Y4 Yg[Jp%2?i:j]==1+Yg[Jp%2?j:i]Uh q=Jp%2?Xb[j]C1[j];Z1=Xg q,Z1);Vh Z1<-10 Uh&Pu];x=(x+Z1)*.5;}}B8 U0{X6.W3,{})Uf++a Lb&Ql=X6[a]Yx Hw<N;++b)if(Bo(Qq)Ql.Zm b)Y8 Y0=Yy 24,Zc(Ql Yi));partial_sort(Ql.Yk,Ql.Yk+Y0,Ql.Qp,Xx x,Zc y){Zd Xb[a][x]-Q6*T9[x]>Xb[a][y]-Q6*T9[y];});Ql.U7(Y0);}C5.assign(Zq)N*24,0);J5.W3,0)Uf++a){J5[a]=U6 X6[a]Yi;Bu(X6[a].Yk,X6[a].Qp,C5.Yk+Zq)a*24);}}Yq LinkHistory{Zc Y3 Yj[16]Y8 Y0=0,slot=0;Yr save(Yt){U4)Y3[Uw]][slot]=Uv(Bc);slot=(slot+1)&15;Y0=Yy Y0+1,16);}};Ze LinkHistory Xi;Vf V7 Yj,Up Yj;Vf trust Yj,active Yj,na;Vf rare,activeP;Ve conf,Q7;Yc updateCoalitions(Ce Y4 N<4)Zd;Ve ev Yj,tmp Yj;Z9+1<N;++i Ya a=Uw],b=Uw+1];ev[i]=sv(Qq*Yh V5(Qq Y8 freq
=0;Xr<Ji;j++)freq+=Xi.Y3[a][j]==b;trust[a]=freq;ev[i]+=conf*(Kk+40*Yh)*freq/16.;tmp[i]=ev[i];}na=0;trust[Z4.Hm]=0;Xr<N;j++H4 trust[j]<rare)active[na++]=j;Zc qidx=((Hn)*58)/100;J6(tmp,tmp+qidx,tmp+(Hn))Vj thr=tmp[qidx]Y8 Xy=0;U4 Y4 Bc==N||ev[i]<thr||i-Xy+1>=16||!Zu(16)){V8=Xy;k<=i;++k){V7[X2]=i-k+1;Up[X2]=k-Xy+1;}Xy=Bc;}}}Vf BADA Yj,Wx=0;Ve BESTV Yj;Yc refreshBad(Yt){Ze pair<Za,Zc>Wm Yj;Zc n=0;Ym+1<Hs Ya a=X2,b=Z4[W5 Vj v=sv(Qq*Yh V5(Qq;Wm[n++]={v-Xg v,Cg)-Td*T9[b],a};}Wx=Xg 1,Yy n,N/10));J6(Wm,Wm+Wx-1,Wm+n);Z9<Wx;++i)BADA[i]=Wm[i].Xv;}Kc propose(Ce,Ug&m,Z0 Zt=0){Zv r0=Va;Zj b0=Ky(r0 W2,b1=Ky r0;if(N>=5&&b0<(Zt?3650722201u:2018634629u)Ya x=U6(((Zv)b1*Ky N)W2,y;{V3 xb=Yg[BADA[((b1 La)*Ky Wx)La]],msk=-U6((Wx!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}V3 px=Z4[x];Zh Zj cs=Yy Zt?Zt:24u,Ky J5[px]);Zv r1=Va Y8 prefDir=Pf(Zt&&Ji>=4&&(r1 W2<1073741824u Jw=Xi.Y3[px][Zu(Ji)Ld y=Vx;}Yz!cs||Ky(r1 W2<687194767u)y=U6(((Zv)Ky r1*Ky N)W2;Vk{Zj k1=1u+Ky(((Zv)Ky r1*cs)W2 Y8 entry=C5[Zq)px*24+Zu(U6 k1)];y=Yg[entry&0xFFFF];prefDir=entry La;Vh Kr Zv r2=Va Y8 glim=(Zt||Ky(r2 W2<2576980378u)?Yy 6,N):N;Zc Ba=1+U6(((Zv)Ky r2*Ky glim)W2;Zh Ys lt=x<y;Ys sd=(r2&1ULL)!=Pf(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zr Zt&&((r2>>42)&7ULL)<3ULL Ya clen=sd?V7[Z4[y]]:Up[px];Ba=clen Wu a1=sd?x+1:Ts,x-Ba+1),b1p=sd?y:x+1,c1=sd?Yy Hn,y+Ba-1):y-1;Zc b2=sd?Yy x,y+Ba):Xg y+1,x-Ba+1);Xw=0;Uc=lt?a1:y;Jh=lt?b1p:b2;Ua=lt?c1:x;Wr;Yp}if(N>=3&&b1<1073741824u Ya p1=Zu(N),d=1+pickDist(Vb),p2=p1+d;if(p2>=N)Yb Xw=1;Uc=p1;Ua=p2;Jh=-1;deltaSwap(W6;Yp}Zj rl=Ky(Va W2 Y8 Wt=1+(rl>=2362232013u)+(rl>=3435973837u)Zr rl>=3951369912u)Wt=4+Zu(5)Y8 d=pickDist(Vb),i=Zu(N);Zh Ys fw=(Va&1ULL)!=0;Xw=0;Uc=fw?i:i-d;Jh=fw?i+Wt:i;Ua=fw?i+Wt+d-1:i+Wt-1;if(Uc<0||Jh<=Uc||Ua<Jh||Ua>=N)Yb Wr;Yp}Wp four(Ce,Ug&m,Zc Yw,Zc C6){Zv r=Va Y8 x=Zu(N),y Zr(r&7)<2&&Wx)x=Yg[BADA[Zu(Wx)]]Y8 u=Z4[x]Zr(r&24)&&J5[u])y=Yg[C5[24*u+Zu(1+Zu(Yy 12,J5[u])))]Vo];Yz(r&32)&&Ji>=4 Jw=K1 Zu(Ji)Ld y=Vx Tv y=Zu(N)Zr Kr Zc a=Yy x+1,y),c=Xg x+1,y)Y8 p=1+Zu(Yw),q=1+Zu(Yw)Zr(r&192)H9)p=V7[Z4[y]],q=Up[u]Zr((r>>12)&15)<(Z0)C6)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q Tv b=a+p,d=c+q;if(a<0||b>=c||d>N)C2;m.j=c;Z3 cross=L2 Ya x=Uv(i-1),y=Uv(j-1),v=Uv(i),w=Uv(j)Pv(y,w),t=sr(x,w)Pw;};cross(a,c);cross(b,d);Kn=(Yn[d]Bb[b])*(Yu[c]Cb[a])-(Yu[d]Cb[b])*(Yn[c]Bb[a]);Yp}Wp fourPrec(Zh J3;Wq)Ca:K3[X2]H4 Vx>=b&&Vx<d)Yb V8=c;k<d;k++)Ca:V6[X2]H4 Vx>=b&&Vx<c)Yb Yp}Wp fourFeas(Zh J3;Wq)if(k+d-b>hi[X2])Yb V8=c;k<d;k++H4 k+a-c<lo[X2])Lq step=d-c-(b-a)Zr step)V8=b;k<c;k++H4 k+step<lo[X2]||k+step>hi[X2])Yb Zd fourPrec(W6;B8 fourApply(J3;Zc temp Yj;Z3 p=Jx;Bu(p+a,p+b,temp);Bu(p+c,p+d,Hx)Q0+a+(d-c),p+b,(c-b)*Y9);Bu(temp,Hx,p+d-(b-a));Bu(Hx,Hx+(d-c),p+a);s.Qa(a,d-1);}Wp Q8(Zh Yf){Zd Xw==2?fourFeas(W6:Xw==0?feasibleBlock(W6:Tc(W6;}Z6 Yr applyMove(Yf Y4 Xw==2)fourApply(W6;Yz Xw==0)applyBlock(W6;Vk applySwap(W6;s.W8;}Lp deltaF(Zh Yf,Zc phase,Za Zy=V1 Y4 phase==0)Zd-B9)Kn*Xl;X9 v=dlogqFast(s.G,Yh,B9)Je*0.001)-Zy*B9)Kn*Xl-B9)Jg*2e-6;Zd(Lc+Kn>B&&Kn>0)?-Z8:v;}Ve C7(Ce,Zc phase Qh sum=Pe cnt Q1 it=0;it<4000&&cnt<600;it++){Hz,phase)Zr d<0&&isfinite(d)){sum+=-d;cnt++;}Pb cnt?(sum/cnt)/0.9:1e-6;}Ze Zp Kl;Ve U9=-Z8;Yc Yv(Yt Y4 Lc>B)Zd;Za f=s.F(H8 f>U9){U9=f;Kl=s;}B8 budgetPhase(Zk,X8,Hk){Zp Bv=s;Za T0=C7(s,Vb,0),T=T0,Wa=V1/T,Xy=Zo Zi long it=0;Lc>B;it++Y4(it&255)H9 Qh t=Zo L4/Xg 1e-9,Zz-Xy);T=T0*pow(1e-4,Ul);Wa=V1/T;}Hz,0)Zr d<0&&Qi>=fastAccept(d*Wa)T1!Q8(W6)Zf Vp Zr Lc<Bv.Xa)Bv=s;}s=Lt(Bv
);}Yq Zn{Ze V9 X7=1000000;Ys Wb=Zs Zc Vc=0,Y5 Yj={},D Yj,Wc Yj;alignas(32)X5 LOK[528],HIK[528],Xb[528];Yr adjust(Yt){Ym<Hs Ya&w=Wc[X2];w=Um w+(D[k]?2:-1),4,20);}W1 s);Ym<Hs)Y5[W5=Y5[k]+D[k];Vc=Y5[N];}Vf Xc(Zc v,Pc){Zd Xg{0,Vu-k,k-Vn});}Yr refresh(Yt,Pc Jw=X2;LOK[k]=Vu-k;HIK[k]=k-Vn;Xb[k]=Wc[v];D[k]=Xb[k]*Xc(v,k);}Yr W1 Yt){Ym<Hs)Lu,k)Wu Vt(Zh Ug&m)Ke Vc?Y5[Tw]-Y5[Uc]:0;}Ho Reject>Ys run(Zc Q9,Zc to,Zc sh,Zc&Xo,Reject&Wd)Zh{Zb j0=Q9;j0<=to;j0+=16 Ya mx=0,sum=Pf(j0+15<=to){Zb j=j0;j<j0+16;Cp];}}Vk{Zb j=j0;j<=to;Cp];}Vh mx>8)Yb Xo+=sum;if(Wd(Xo))Yb}Yp}Ho Reject>Zc Vl(Zh Yf,Zc Te,Reject Wd)Zh{if(Wb)Zd 0;V3 a=Uc,b=Jh,c=Ua;if(Xw==2 Ya j=m.j,d=c+1,z=-Te Zr!run(a,b-1,d-b,z,Wd)||!run(j,c,a-j,z,Wd)||!run(b,j-1,d-j-b+a,z,Wd))Zd X7;Zd z;Vh Xw Ya Ub[c],u=Xc(x,c),v=Xc(y,a)Zr Xg Jk>8)Zd X7;Zd Xb[a]*u+Xb[c]*v-D[a]-D[c]Wu Xo=-Te;if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)Zd X7 Zr!run(a,b-1,c-b+1,Xo,Wd)||!run(b,c,a-b,Xo,Wd))Zd X7;Zd Xo;}Yr Tf(Zh Yf,Zc Xo Y4 Wb)Zd;V3 was=Vc;Vc+=Xo;V3 a=Uc,c=Ua;if(Xw==1){Lu,a);Lu,c)Tv V8=a;k<=c;++k)Lu,k)Zr Vc){V8=was?a:0;k<=(was?c:Hn);++k)Y5[W5=Y5[k]+D[k]Zr was&&Xo)V8=c+2;k<=N;k++)Y5[k]+=Xo;}}};Ve rent;Ze X9 blend=0.253,alive=1.29,valuePrice=1.16;Ze X9 drop=2.4;Yc rerank(Yt,Zc u Ya i=Kq,Y0=Tu r=1./(Uu)Vj Wm[24],Vi=0.002+100.0*Yh;Zc*Ql=C5.data()+24*u;Ca:X6[u]Ya j=Vx,p=Uv(j-1)Vj join=sv(Jk*Yh V5(Jk,lost=sv(p,v)*Yh V5(p,v)Y8 dv=W4(v,i+(i<j)),du=W4(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yn[j]Bb[Bc],pm=Yu[j]Cb[Bc];dCv=Kp*pm-Vv*om;dCu=om*L6[u]-pm*O[u]Tv{ll om1=Yn[Bc]Bb[j+1],pm1=Yu[Bc]Cb[j+1],om2=Yn[i]Bb[j],pm2=Yu[i]Cb[j];dCv=om1*Vv-pm1*Kp;dCu=O[u]*pm2-L6[u]*om2;}Za penV=Vi*Yy 0.5,0.06*dv)+Um 0.65*Za(dCv)Pq)Vj penU=Vi*Yy 0.5,0.06*du)+Um 0.65*Za(dCu)Pq)Y8 entry=((penV<=penU?2:1)<<16)|v;Za forgone=p<0?0:lost-res[p]Vj Xn=join-rent*Tx-Td*forgone-(1-Td)*T9[v]*Q6-Yy penV,penU)-Vi*(0.25*abs(i-j)/N)Zr p>=0)Xn-=Q7*Vi*(trust[p]/16.0)Zr v==X6[u].Xz())Xn+=.35*Vi;Za z=join*r,reg=z-(T9[v]+res[u])*r,di=abs(Bc-j),fee=r*Tx Vj pu=dCu*(r*Xl),pv=dCv*(r*Xl)Vj Lk=Um Yy pu+.1*du,pv+.1*dv),-1.,3.)Vj Qt=.29*Yy 8.,.2*Yy du,dv))-.74*Yy 1.,.2*du)-.54*Yy 1.,.2*dv)Vj Ll=1.9*z+3.02*reg-1.16*Xg 0.,reg)-1.18*forgone*r-1.37*Yy 1.,fee);Ll+=Qt-.4*Yy 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X6[u].Xz());Ll-=alive*(p>=0?trust[p]/16.:0.);Ll-=valuePrice*(.39*Um pu,-1.,3.)+.25*Um pv,-1.,3.)-.24*Um Yy pu,pv),-1.,2.)+.71*Lk+.51*Um Lk,0.,2.));Xn=(1.-blend)*Xn*(r*4.9)+blend*Ll-drop*(Bc==j)Y8 k=Y0++;Y7 k&&Wm[k-1]<Xn){Wm[k]=Wm[k-1];Ql[k]=Ql[k-1];--k;}Wm[k]=Xn;Ql[k]=entry;}}Ve initialExtraPrice(Yt Qh sum=Bm;Kd)sum+=abs(Za(Kp)*Yu[N]-Za(Vv)*Yn[N])*Xl;Zd Um 0.003*N/(sum+0.1),0.45,4.0);}Vf tableQ Yj[32],slotsQ[25][32];Ze Zj Zl Cc;Yc fillQ(Zc u,Z0 sh Ya cs=Yy sh,(Z0)J5[u]);Z9<32;++i Ya h=slotsQ[cs][i];Lx[i]=cs?C5[u*24+h]:u;}B8 initQ(Z0 sh){Z9<=N;i++)Zl[i][N]=Zl[N][i]=0;V8=1;k<=24;++k Qh prob=0,g=Pe j Q1 i=1;i<=k;++i)g+=V1/i;Z9<k;++i){prob+=g/k;g-=V1/(Bc);Y7 j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Yo++u){fillQ(u,sh)Jj)Zl[Wj=(sr(Jk&Vg+((sr(Jk Vr<<19);}}Vf oldP=2,GAP=6,coalP=3;Wp quick(Ce,Ug&m){Zv r=Va Y8 u=Jf Zv(Zj(r))*N)W2 Zr Zc(r>>Kj(r La Vo)*na)La];Yz(r&3)H9&&Wx)u=BADA[((r La Vo)*Wx)La]Y8 x=Kq,e=Lx[(r>>35)&31]Y8 v=e Vo;if(Jf r>>47)&Cn((r>>56)*Ji)>>8 Ld e=v Wu y=Vx Zr Kr Ys X1=x<y;Ys X4=((e La)&&((r>>40)&3))?Ys(e Vr:Ys(r>>42&1)Y8 Ba=1+Jf(r>>50 Vo)*GAP)>>14)Zr Jf r>>43)&7)<coalP)Ba=X4?V7[v]:Up[u];{if(X4?(x+Zc(X1)<Vu-8||x+Zc(X1)>Vn+8):(y-Zc(X1)<Kf-8||y-Zc(X1)>Qo+8))Yb}Zc z=X4?y+Ba:x+1-Ba;Zc a=Uc=X1?Yy x
+1,Ts,z)):y;Zc b=Jh=X1?(X4?y:x+1):Yy x,Xg y+1,z))Y8 c=X1?Xg y,Yy N,z)):x+1;Ua=c-1;Zc i=a?Z4[a-1]:N,j=Z4[b-1],k=Z4[c-1],A=Z4[a],D=Z4[b],C=c==N?N:Z4[c];Zj g=Zl[i][D]+Zl[j][C]+Zl[k][A],h=Zl[i][A]+Zl[j][D]+Zl[k][C];Je=Zc(g&Xk-Zc(h&Xk;Jg=Zc(g Jn-Zc(h Jn;Kn=(Yn[c]Bb[b])*(Uy)-(Yu[c]Cb[b])*(Ut);Yp}Vf crossed Yj[6],xc Yj,scan;Ve term,Jq;Ze X5 Lm Cc;Z6 Zc Bw(Yt,Zc a,Zc c Qy=Z4[a-1],v=Z4[c-1],Ub[c];Zd Lm[u][y]+Lm[v][x]-Lm[u][x]-Lm[v][y];B8 pairCuts(Yt,Zc u Ya a=Kq+1,n=0,k[6]Zr a<N)Zb z=0;z<J5[u];z++Ya b=Yg[C5[24*u+z]Vo]Y8 d=abs(b-a)Zr!b||d<2 Xu v=Z4[b-1],Ub[b]Y8 A=W4(x,b)+W4(y,a)Y8 B=W4(u,b-1)+W4(v,a-1)Y8 g=Bw(s,Qq-Zc(term*28000*B9(d)/N+.16*Yy 9,Yy A,B)))H8 n>=6&&g<=k[5]Xu t=Yy n,5);Y7 t&&k[Pl<g)k[t]=k[Pl,Ht[t]=Ht[Pl,--t;k[t]=g;Ht[t]=y;n=Yy 6,n+1);}xc[u]=n;}Wp braid(Le,Zc Yw,Zc C6 Qy=U1(N),x=Kq+1 Zr!xc[u]||x>=N)Lq y=Yg[Ht[U1(1+U1(xc[u]))]]Zr x>y)Qm(x,y)Zr!x||x+1>=y)Lq a=0,b=0,c=0,d=Tu Z1=-1e99;Xr<scan;j++){Zv w=Kg Y8 i=1+Jf(w W2*Yw)W2 Y8 k=(w&15)<(Z0)C6?i:1+Jf(w>>8 Vo)*Yw)La)Y8 A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zr!A||A<0||B>=C||D>=N Xu f=w&16?Bw(s,A,C):Bw(s,B,D);ll Xa=(Yn[D]Bb[B])*(Yu[C]Cb[A])-(Yu[D]Cb[B])*(Yn[C]Bb[A])Vj q=f-Xa*Jq;if(q>Z1)Z1=q,a=A,b=B,c=C,d=D,Kn=Xa;Vh!a)C2;m.j=c;Z3 Cr=L2 Ya x=Pm,y=Z4[j-1],v=Uw],w=Z4[j]Pv(y,w),t=sr(x,w)Pw;};Cr(a,c);Cr(b,d);Yp}Ve coins[4096];Vf multiK,nShift;Wp fan(Le,Za Wa,Za Zy,Za slack,Za&Wn){Zv a=Kg,b=Kg Y8 u=Jf Zv(Zj(a))*N)W2 Zr Zc(a>>Kj(a La Vo)*na)La];Yz!(a&3)&&Wx)u=BADA[((a La Vo)*Wx)La]Y8 i=Kq+1,e=Lx[a>>35&31],v=e Vo;if(Zc(a>>46&Cn(a>>56)*Ji>>8 Ld e=v Wu j=Vx Zr i==j||i-1==j)Yb Ys X4=e La&&(a>>40&3)?Ys(e Vr:Ys(a>>42&1)Zr X4?W4(v,i-(i>j))>8:W4(u,j-(i<=j))>8)Lq x=i==N?N:Uw],y=!j?N:Z4[j-1];ll q=Yn[j]Bb[i],p=Yu[j]Cb[i]Vj P=Xl*Zy*p,Q=Xl*Zy*q;Zc Ba=Zc(a>>43&7)<coalP?(X4?V7[v]:Up[u]):1+Jf(a>>50)*nShift)>>14)Y8 mn=i<j?(X4?j+1:0):j+1,mx=i<j?(X4?N:i-1):i-1;if(mn>mx)Lq k=X4?Yy mx,j+Ba):Xg mn,i-Ba);Zj l=Zl[Wj,h=Zl[u][x]+Zl[y][v];X9 Vi=Yh*Kk;Za th=1/Wa,Z1=Pe kept=-1;Zb t=0;t<multiK;t++Ya w=k+(X4?t:-t)Zr w>mx||w<mn)w=X4?mn+t-1:mx-t+1;if(w<mn||w>mx)Xf Zc o=w?Z4[w-1]:N,d=w<N?Z4[w]:N;Zj ge=l+Zl[y][d]+Zl[o][x],Te=h+Zl[o][d]Y8 dg=Zc(ge&Xk-Zc(Te&Xk,dr=Zc(ge Jn-Zc(Te Jn Vj Jr=coins[b&4095]*th;Za z=slack+dg*Vi-dr*2e-6-(Yn[w]Bb Ly*P+(Yu[w]Cb Ly*Q+Jr;if(z>Z1){Z1=z;Wn=Jr;kept=w;Je=dg;Jg=dr;Xf}b>>=12;Vh kept<0)Yb k=kept;Uc=Yy{i,j,k});Ua=Xg{i,j,k})-1;Jh=i+j+k-Uc-Ua-1;Kn=(Yn[k]Bb Ly*p-(Yu[k]Cb Ly*q;Yp}Vf maxBlock,extendC;Kc lift(Yf,Zn&w,Za Jr,Us,RNG&r Xh=Tw;Ys Xe=b-a<c-b;if(Yy b-a,c-b)>4||c-a<3)Yb Zv keep[8]={};Z3&Ql=Xe?L8:L7;Z3 Cr=Xx v Lb*p=&Ql[Li*v]Yx z=0;z<Li;z++)keep[z]|=p[z];}Y8 l=Xe?b:a,h=Xe?c:b;V8=Xe?a:b;k<(Xe?b:c);k++)Cr(X2)Y8 p Yj,t Yj,n=0,f=0;Ys spread=extendC&&U1(16)<extendC;Zc Qn=-1;Zb d=0;d<h-l;d++Ya k=Xe?l+d:h-d-1,x=X2;Ys force=keep[x>>6]>>(x&63)&1 Zr!force&&spread&&k==Qn){force=Hj Cr(x);Vh force Y4 n>=maxBlock)Yb t[n++]=x;if(spread&&((Xe?V7[x]:Up[x])>1))Qn=k+(Xe?1:-1)Tv p[a+f++]=x;Vh!n||!f)Yb if(Xe){Bu(Lv+a,Lv+b,p+a+f);Bu(t,t+n,p+c-n)Tv{Tg(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Bu(Lv+b,Lv+c,p+a+n)Wu dg=0,de=0,Vl=-w.Vt(m),u=Uv(a-1),v=u;ll po=Yn[a],dc Q1 i=a;i<=c;i++Ya x=i==c?Uv(c):p[i],y=Uv(i);Zj j=sr(u,x),k=sr(v,y);dg+=Zc(j&Vg-Zc(k&Vg;de+=Zc(j Vr-Zc(k Vr;u=x;v=y;if(i==c)Xf Zc d=W4(x,i)Zr d>8)Yb Vl+=d*w.Wc[x];dc+=(po-Yn[Yg[x]])*L6[x];po+=O[x];Vh Lc+dc>B||dg*Kk*Yh-de*2e-6-Zy*dc*Xl+Jr<=Zx*Vl)Yb Bu(p+a,p+c,Lv+a);s.Qa(a,c-1);Lc+=dc;s.Gi+=dg;s.Ei+=de;s.syncGE();w.Tf(s,m,Vl);Yp}Ve Bx[65536],therm,
baseNoise;Vf lenG,keepG;Kc heatBath(Le,Za Wa,Us,Za&Wn Ya a=(Wx&&U1(4)H9)?(Yg[Bg]+1)%N:U1(N)Y8 Wt=Yy N-a,U1(16)<keepG?V7[Z4[a]]:1+U1(lenG))Y8 b=a+Wt,Ub[b-1],lo0=0,hi0=N-Wt;Zb i=a;i<b;i++Qy=Uw];lo0=Xg lo0,Kf-i+a);hi0=Yy hi0,Qo-i+a)Yx v:V6[u]H4 Vx<a)lo0=Xg lo0,Vx+1)Yx U3)if(Vx>=b)hi0=Yy hi0,Vx-Wt);Vh lo0>hi0)Lq l=Uv(a-1),h=Uv(b);Z3 Xn=L2){Zj z=sr(i,j);Zd Zc(z&Vg*Yh*Kk-Zc(z Vr*2.e-6;}Vj Q6=Zy*Xl*(Uy),beta0=Zy*Xl*(Ut)Vj c0=Xn(l,x)+Xn(y,h)-Xn(l,h)-Q6*Yn[a]+beta0*Yu[a];Z0 Vq=Kg Vo;Za T=therm/Wa,ss=Pe Wv=Cf Z1=c0+T*baseNoise*Bx[Kg Vo]-Yy 2.e-3,Zx*8)Yx k=lo0;k<=hi0+Wt;k++Y4(k>=a&&k<=b)||(k<a?k:k-Wt)<lo0||(k<a?k:k-Wt)>hi0 Xu i=Uv(k-1),j=Uv(k)Vj z=Xn(i,x)+Xn(y,j)-Xn(i,j)-Q6*Yn[k]+beta0*Yu[k]Vj nx=Bx[(Vq+k)Vo]*T;if(z+nx>Z1)Z1=z+nx,Wv=k,ss=nx;Vh Wv<0)Yb Uc=Yy a,Wv);Ua=Xg b,Wv)-1;Jh=Wv<a?a:b;Wr;Wn=Xg 0.,ss);Yp}Vf invK,invQ Yj[12],nr Yj;Yc Ux{Vw v++Ya n=Tu Qk[12];Yd{if(Xb[Wj<-1e6 Uh x=Xb[Wj-Q6*res[u]Y8 t=Yy 11,n)Zr n==12&&x<=Qk[11])Zf Y7 t&&x>Qk[Pl)Qk[t]=Qk[Pl,T2[t]=T2[Pl,t--;Qk[t]=x;T2[t]=u;n=Yy 12,n+1);}nr[v]=n;}}Vf layers;Ve Th,Ln,recovery;Ve weightR,limitR,pruneR,By;Ze array<ll,3>oldKey[24];Vf Qb;Vf tick,Bz;Ve caution;Vf dead Cc;Vf nextK,stepK;Z6 Yr turn(K0,Zh Ug&m,Zc Xo Y4 w.Wb){Vp;Zd Wu*Pt(t,p,Y9*x)Q0,Bh;Qr(p+y,Co+y,p,Y9*x);Qr(p,t,Y9*y)Wu was=w.Vc;w.Vc+=Xo;Zc Xy=was?Ph[Uc]:0;ll o=Yn[Uc],r=Yu[Uc]Yx k=Uc;k<=Ua;k++Jw=X2;Z3&z=data0[v];Vx=k;Yn[W5=o+=z.o;Yu[W5=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Xb[k]=w.Wc[v];w.D[k]=b*Ts,Xg l,h));Ph[W5=Xy+=w.D[k];Vh w.Vc Y4!was)fill(Ph+1,Ph+Uc+1,0)Zr!was)fill(Ph+Ua+2,Ph+N+1,Xy);Yz Xo)V8=Ua+2;k<=N;k++)Ph[k]+=Xo;}s.W8;}Kc Ti;Kc Lo(K0,Zh Ug&m,Za room,Us,Zc Ww Y4 Ww==Qb)Ti=Zs Zc Te=w.Vt(m);oldKey[Ww]={Lc,s.Gi,s.Ei};Z3 no=[]U6{Yb}Y8 v=Pn,m,Te,no)Zr v==w.X7)Yb turn(s,w,m,v);room-=v*Zx;Zc cuts[3]={Uc,Uc+Tw-Jh,Tw}Y8 g=Cf low=1e5;V8:cuts)if(k&&k<N Ya x=Z4[k-1],y=X2 Lf Vj z=Ci-.002*((e Jn*Kk)-res[x]-T9[y]Zr z<low)g=k,low=z;Vh g>0 Qy=Z4[g-1],v=Z4[g]Y8 limit=Yy J5[u],stepK)Y8 n=Yy invK,nr[v])Vj Z1=Ww?-Ln:0.,remain=Tu B1=Ww?-Ln-limitR*By:0.;Za ceiling=Ww?pruneR*By:0.;Ug more,C8;Zc arg1=N,arg2=N;Zh Ys branch=Ww&&!Ti;Za Xv=Z1,K9=0.;Zc Js=limit+n;Zc trials=Js?nextK:Pe z0=0,Wt=1;Zc a0=Z4[g-1],b0=Z4[g];Zj Te=Zl[a0][b0]Yx t=0;t<trials;t+=2 Ya z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;Zc i=g,j=g;if(z<limit)j=Yg[C5[u*24+z]Vo];Vk i=Yg[T2[z-limit]]+1;Zc Ba=Wt Zr++z0==Js)z0=0,++Wt;if(i==j||i==j+1 Xu a=Yy i,j),b=Xg i,j)Y8 xi=i==g?a0:Pm,yi=i==g?b0:i==N?N:Uw],xj=j==g?a0:j?Z4[j-1]:N,yj=j==g?b0:Z4[j];Zj one=Zl[xi][yj],two=Te+(i==g?Zl[xj][yj]:Zl[xi][yi]);ll po=Yn[i],pp=Yu[i],O2=Yn[j]-po,P2=Yu[j]-pp;Zc k0=i>j?Xg a+1,b-Ba):Ts,a-Ba),k1=i>j?Yy b-1,a+Ba):Yy N,b+Ba)Cy k=X4?k1:k0;if(k==a||k==b)Zf Ug h;Zc L=h.a=Yy a,k),D=Xg b,k),C=h.b=a+b+k-L-D;h.c=D-1;if(L==Uc&&D-1==Ua&&C==cuts[1]T1!w.Wb&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8)Xu xk=k?Z4[k-1]:N,yk=k<N?X2:N;Zj A=one+Zl[xj][yk]+Zl[xk][yi],Z=two+Zl[xk][yk];h.dGi=Zc(A&Xk-Zc(Z&Xk;h.dEi=Zc(A Jn-Zc(Z Jn;h.dC=(Yn[k]-po)*P2-(Yu[k]-pp)*O2;Za rem=room+h.dGi*Kk*Yh-Ku*h.dEi-h.dC*Zy*Xl;Zc d=w.Vt(h)Zr rem+Zx*d<=B1 Xu p=Pn,h,d,Xx z){Zd rem<=Zx*z+B1;}H8 p==w.X7||rem<=Zx*p+B1 Uh Qu=room+deltaF(s,h,1,Zy)Vj Ha=Qu-Zx*p;if(Ha<=B1)Zf array<ll,3>Wm{Lc+h.dC,s.Gi+h.dGi,s.Ei+h.dEi}Y8 ix=Ww;Y7 ix<=Qb&&oldKey[ix]!=Wm)ix++Zr ix<=Qb T1 Ha>0 Y4!Y1,h))Zf turn(s,w,h,p);Yp}{Z3 weak=Xx x,Zc y Y4 x==N||y==N)Zd 0.;Za q=res[x]+T9[y]Lf;Zd q-Ci+.002*((e Jn*Kk);}Vj opt=Xg{weak(xi,yj),weak(xj,yk),weak(xk,yi)});Ha+=Yy ceiling,weightR*opt)Zr Ha<=H5 Xu
x=Z4[L],y=Z4[D-1]Zr tick-dead[x][y]<Bz)Ha-=caution*By;if(Ha<=H5||!Y1,h)T1 Ha>Z1 Y4 branch)C8=more,Xv=Z1,K9=remain;Z1=Ha;more=h;remain=Qu;arg1=x;arg2=y;}Yz h.a!=more.a||h.b!=more.b||h.c!=more.c){C8=h;Xv=Ha;K9=Qu;}B1=Xg B1,H5-ceiling);}}Vh more.b Y4 Lo(s,w,more,remain,Lw,Ww-1))Yp dead[arg1][arg2]=tick;if(C8.b&&!Ti){Ti=Hj if(Lo(s,w,C8,K9,Lw,Ww-1))Yp}}}Ug inv;inv.a=Uc;inv.c=Ua;inv.b=cuts[1];inv.dC=-Kn;inv.dGi=-Je;inv.dEi=-Jg;turn(s,w,inv,-v);Yb}Yq Survival{Zc H7=0,n Yj,X0 Yj;Yr Tf(Yt){++H7 Qj Qy=X2,v=Uv(k+1)Zr n[u]&&X0[u]==v)n[u]++;Vk n[u]=1,X0[u]=v;}}Za strength Y2 Ke n[a]&&X0[a]==b?Yy 1.,Za(n[a])/Xg H7,1)):0.;}}We;Yq Trellis{using U64=Zv;Ze V9 M=3841,H=8192,K=12288,J=4096;Yq Arc{J7 v,Qn;Pg Front{Zc tail,Y3;Za score;Pg Set{U64 Wm;Zc head;ll Wf;U64 sig;Pg Map{Set Wy[M+1]Y8 Y0=Pe Ql[H]={};X5 Wz[4][J],Y3[4][M+1];Yr W1){Y0=0;memset(Ql,0,sizeof(Ql));memset(Wz,0,sizeof Wz)Wu slot(U64 x){Z0 g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Y7 Ql[g]&&Wy[Ql[g]].Wm!=x)g=(g+1)&(H-1);Zd g Wu Cr(U64 x,U64 sig=0 Ya&i=Ql[slot(x)]Zr!i){i=++Y0;Wy[i]={x,-1,0,sig}Yx Hw<4;b++Lb&w=Wz[b][(sig>>(b*12))&(J-1)];Y3[b][i]=w;w=i;}Pb i;}}tables[2];Front line[2][K];Arc choice Yj[K];X5 p[M]Yj;U64 Wm[512],U8[M],tag Yj,Hb[M]Y8 n=Pe W0=3840;Za Xy=0.283,Y3=Xy;Trellis(){RNG r(93979)Yx z=0;z<512;z++){Wm[z]=(Kg&~511ull)|z;if(z<505)tag[z]=Kg&~(U64(J-1)<<((z&3)*12));}}Yr save(Yt,Za Ul Y4 Ul<Y3||n>=W0||n>=M-1)Zd;copy_n(Jx,N,p[n++]);Y3+=(.985-Xy)/W0;}Yr solve(Zk,Za Tj,Zc Wg=0,Za Zy=1.){copy_n(Jx,N,p[n])Y8 r=n+1-Wg;Wh(U8,r,0);Wh(Hb,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->W1);x->Wy[x->Cr(0)].head=0;u[0]={N,-1,0}Vj V2=Yh*Kk;Za Z1=Wk;Zc end=-1,idx=Cf Wn=0;Z3 w=[&]Y2{Zj h=Zl[a][b];Zd(h&Xk*V2-(h Jn*Ku;}Y8 by[M]Qj Pr y->W1)Yx j=0;j<r;j++Jw=p[j+Wg][k];U8[j]^=Wm[v];Hb[j]^=tag[v];by[j]=y->Cr(U8[j],Hb[j])Wu q=Pe ref=X2,Q7=k?Z4[k-1]:N;Wn+=w(Q7,ref)Bb[k]*L6[ref]*Xl*Zy;Zb h=1;h<=x->Y0;h++){Set&Q9=x->Wy[h]Zr Q9.head<0)Zf Zb Hw<4;b++)Zb t=y->Wz[b][(Q9.sig>>(12*b))&(J-1)];t;t=y->Y3[b][t]){U64 Xo=Q9.Wm^y->Wy[t].Wm;Zc z=Xo&511 Zr(z&3)!=b||z>=N||Xo!=Wm[z]||lo[z]>k||hi[z]<k Uh Qu=-1e30;Zc arg Q1 i=Q9.head;i>=0;i=u[i].Y3 Qh f=u[i].score+w(u[i].tail,z)Zr f>Qu)Qu=f,arg=i;}Qu-=Q9.Wf*L6[z]*Xl*Zy;Set&to=y->Wy[t];to.Wf=Q9.Wf+O[z]Zr q>=K)Zf choice[k][q]={(J7)z,(J7)arg};v[q]={z,to.head,Qu};to.head=q;if(t==by[r-1]Ya X0=k+1<N?Z4[W5:N;Za f=Qu-Wn+w(z,X0)-w(ref,X0)Zr f>Z1)Z1=f,end=k,idx=q;}++q;}Vh!q)Xf Qm(Jk;Qm(x,y);Vh end<0)Zd;Z3 Cs=Z4;V8=end;k>=0;k--Lb a=choice[k][idx];idx=a.Qn;Cs[k]=a.v;Vh X3(Cs)&&scoreF(Cs)>s.F()+Wk Y4 fullCost(Cs)<=B)s.W1 Cs),Yl Yz Zy<2.5&&Zo<Tj)solve(s,Tj,Wg,Zy==1.?1.5:2.5);}}};Ze Trellis net;Yq Flow{Zv known Yj[8]={};X5 Qn Yj={},Lk Yj={}Y8 periods=Tu turn=1.,nov=1.,response=1.,switched=-1.;Yr observe(Yt,Za Xp Ya dif=0,Cr=0,dist=0 Qj Qy=X2,v=k==Hn?N:Z4[W5;Zv&Ql=known[u][v/64],h=Qf(v&63);dif+=v!=Qn[u];Cr+=!(Ql&h);Ql|=h;dist+=Yy 12,abs(Lk[u]-k));Lk[u]=k;Qn[u]=v;Vh++periods==1)Zd;Za z=dif+.03*N;turn+=.2*B9(dif)/N-turn);nov+=.2*(Cr/z-nov)Vj movement=Um dist/(9.*z)-(1.23-.46*Xp),-.55,.55);response=exp(0.5625*movement)Vj detect=nov;if(switched<0&&Xp<Th&&Xp>=.18&&detect<0.07){switched=Xp;Th=Xp;}}}K4;Yq Pivot{Zc mode=1,extent=12,outer=5;Zc every=2048,C6=5;Za heat=.35,Xy=.28;Yq Option{ll Xa;Za Wm;Zc cut,Ha,risk,Xo;Pg List{Option a[16]Y8 n,edge;Yr put(Option q Ya j=n++;Y7 j&&a[j-1].Wm<q.Wm)a[j]=a[j-1],--j;a[j]=q;}Pg Pick{Ug m;Zc mid=0,Xo=Tu Xn=0,Wm=0;};Ve jitter(Za amp,Z0 seed,Zc u,W7 amp*Bx[((seed
^Z0(u*509+v))*0x9e3779b9u)La];}Ys choose(Yt,Zh Zn&w,Zc h,Us,Za Jr,Za scatter,Z0 seed,Pick&Cs){List X1[41],Xe[41]Y8 sizes[2]={};X9 V2=Yh*Kk;Zh Ys clean=Bl+s.G>=1.;V3 f=Z4[h-1],t=Z4[h];Z0 Bs=Zl[f][t]Cy n=X4?N-h:h;Z3 groups=X4?Xe:X1;Zb Ja=0;Ja<=Yy n-1,extent);Ja++Ya i=X4?h+Ja:h-Ja;Zc u=X4?Uw]:Pm Zr W4(u,h-1+X4)>8||(!Ja&&mode==2))Zf Z3&q=groups[sizes[X4]];q.n=0;q.edge=u Zr!Ja)q.put({0,0,h,0,0,0});Vk Zb Wt=1;Wt<=Yy n-Ja,outer);Wt++Ya c=X4?i+Wt:i-Wt;Ug m;Uc=X4?h:c;Jh=i;Ua=(X4?c:h)-1 Zr!Y1,m))Xf Zc Xo=Pn,m,w.Vt(m),[]U6{Yb}H8 Xo==w.X7 Xu p=c?Z4[c-1]:N,d=c<N?Z4[c]:N;Z0 Te=Zl[p][d]+Zl[Pm][Uw]];Z0 Ll=X4?Zl[p][t]+Zl[Pm][d]:Zl[p][Uw]]+Zl[f][d]Y8 g=Zc(Ll&Xk-Zc(Te&Xk,r=Zc(Ll Jn-Zc(Te Jn;ll money=(Yn[Tw]Bb Ly*(Yu[i]Cb[Uc])-(Yu[Tw]Cb Ly*(Yn[i]Bb[Uc]);q.put({money,g*V2-r*Ku-money*Zy*Xl-Xo*Zx,c,g,r,Xo});Vh q.n)++sizes[X4];}}Zb Ui<sizes[0];a++)Zb Hw<sizes[1];b++Lb&x=X1[a];Z3&y=Xe[b]Y8 u=x.edge,v=y.edge Zr(u==f&&v==t)||(mode==3&&u!=f&&v!=t))Zf Z0 e=Zl[Wj Y8 g=Zc(e&Xk-Zc(Bs&Xk,r=Zc(e Jn-Zc(Bs Jn Vj C9=g*V2-r*Ku+Jr;Za noise=jitter(scatter,seed,Jk Vj Q2-1.e-12;Z9<x.n;i++Lb&l=x.a[i]Zr clean&&l.Wm+y.a[0].Wm<cutoff)Xf Xr<y.n;j++Lb&z=y.a[j]Zr clean&&l.Wm+z.Wm<cutoff)Xf Ug m;Uc=l.cut;Ua=z.cut-1;Jh=Kq+1;m.j=Vx;Je=g+l.Ha+z.Ha;Jg=r+l.risk+z.risk;Kn=l.Xa+z.Xa;Zc Xo=l.Xo+z.Xo;Za d=Uj,1,Zy)-Zx*Xo;if(d+Jr<=0 Uh Vc=d+Jr+noise;if(Vc>Cs.Wm)Cs={m,h,Xo,d,Vc},Q2-1.e-12;}}Pb Cs.mid!=0;B8 apply(K0,Zh Pick&Cs Lb&m=Cs.m;Zc h=Cs.mid;Z3 b=Lv Zr Jh<h)rotate(b+Uc,b+Jh,b+h)Zr m.j>h)rotate(b+h,b+m.j,b+Tw);Bi s.W8;w.Tf(s,m,Cs.Xo);}Ys drive(K0,RNG&r,Za Wa,Us Ya h=1+U1(Hn)Zr Wx&&U1(8)<C6)h=Yy Hn,Yg[Bg]+1);Pick a;Z0 seed=Kg Zr!choose(s,w,h,Lw,coins[seed&4095]/Wa,heat/Wa,seed,a))Yb apply(s,w,a)Zr!w.Vc)Yl Yp}};Yc refreshValues(Yt){Zb Ui<N;++a){Cg=-1e9;Zb c:X6[a])Cg=Xg Cg,sv(a,c)*Yh V5(a,c)-Td*T9[c]);}B8 mirror(K0,Z0 Zt){Bn=!Bn;Qm(O,L6);Qm(V6,K3);Qm(L7,L8);Tg(topo.Yk,topo.Qp);Ue Ya l=lo[i];lo[i]=Hn-hi[i];hi[i]=Hn-l;Ck};Qm(res[i],T9 Ly;xc[i]=0;Xr<i;j++){Qm(SR[i*N+j],SR[j*N+i]);Qm(Lm[L1,Lm[j]Ly;Qm(tax[L1,tax[j]Ly;Qm(Xb[L1,Xb[j]Ly;Qm(dead[L1,dead[j]Ly;}}Zb t=0;t<Ji;t++Ya a Yj;Wh(a,N,-1);Ye Jw=K1 t]Zr v>=0)a[v]=u;}Yd K1 t]=a[u];}Z3 flip=[&](Zp&x){Tg(x.p.Yk,x.p.Qp);x.Qa(0,Hn);};Qm(V7,Up)Zr We.H7){Survival tmp{};tmp.H7=We.H7;Wh(tmp.X0,N,-1)Uf a++Ya b=We.X0[a]Zr b>=0)tmp.X0[b]=a,tmp.n[b]=We.n[a];}We=tmp;Vh K4.periods Ya Te Yj;Wh(Te,N,N)Uf a++){Te[K4.Qn[a]]=a;K4.Lk[a]=Hn-K4.Lk[a];}copy_n(Te,N,K4.Qn)Uf a++){K4.known[a][N/64]&=~(Qf(N%64))Yx Hw<a;b++Lb&x=K4.known[a][b/64];Z3&y=K4.known[b][a/64]Zr((x>>(b%64))^(y>>(a%64)))&1)x^=Qf(b%64),y^=Qf(a%64);}}}flip(s);flip(Kl);w.W1 s)Qj)Ph[W5=Ph[k]+w.D[k];Z9<Hp;i++)Tg(net.p[i],net.p[i]+N)Y8 lower Yj,upper Yj;Ye Ya a=Kf,b=Qo Yx v:V6[u])a=Xg a,Vx+1)Yx U3)b=Yy b,Vx-1);lower[u]=a;upper[u]=b;}X9 local=.47,dis=.65,Xa=.72;Yd Vw v++H4 Xb[Wj>-100. Ya i=Kq,j=Vx;Z3 penalty=Xx a,Pc,Zc d Ya Wv=k-(d<k)Vj charge=Za((Yn[k]Bb[d])*L6[a]-(Yu[k]Cb[d])*O[a])*Xl;Zc Ba=Ts,Xg lower[a]-Wv,Wv-upper[a]));Zd Xa*Um charge,-.4*By,2.*By)+dis*By*Yy 1.,.24*Ba);}Vj fee=Yy penalty(u,j,i),penalty(v,Bc,j));Xb[Wj=sv(Jk*Yh-Ty(Jk-.075*Tx-local*(fee+By*.55*abs(i-j)/N);}Jo;J0;}Ze V9 archEvery=32,archLen=5;Ze constexpr Za archStart=.29,archHeat=1.3;Kc arch(K0,RNG&r,Za Wa,Us Qy=U1(N)Zr Wx&&U1(3)H9)u=Bg Y8 v=Lx[U1(32)]Vo;if(U1(3)H9&&nr[u]){v=u;u=T2[U1(Yy nr[v],5))]Wu b=Kq+1,c=Vx Zr b+2>c)Lq l=Yy b,1+U1(archLen)),q=Yy N-c,1+U1(archLen)H8 U1(2))l=Up[u]Zr U1(2))q=V7[v]Y8 a=b-l,d=c+q;if(a<0||d>N)Lq lo0=Xg{b+1,Kf-4,Vu
-5}),hi0=Yy{c-1,Qo+6,Vn+5}H8 hi0<lo0)Yb ll L=Ut,R=Yn[d]Bb[c],P=Uy,Q=Yu[d]Cb[c]Y8 Ub[d-1],i=a?Z4[a-1]:N,j=d==N?N:Z4[d],f=Z4[b],t=Z4[c-1];Z0 Cr=Zl[i][f]+Zl[t][j]+Zl[Wj;Z0 sub=Zl[i][x]+Zl[u][f]+Zl[t][v]+Zl[y][j]Vj temp=archHeat/Wa;Za Z1=0;Pivot::Pick Cs;Zb h=lo0;h<=hi0;h++Ya k=Z4[h-1],z=Z4[h];Z0 A=Cr+Zl[k][x]+Zl[y][z],B0=sub+Zl[k][z];Ug m;T3=b;m.j=c;Ua=d-1;Je=Zc(A&Xk-Zc(B0&Xk;Jg=Zc(A Jn-Zc(B0 Jn;Kn=(Yn[h]Bb[b])*P-(Yu[h]Cb[b])*L+(Yu[c]Cb[h])*R-(Yn[c]Bb[h])*Q;Za K9=coins[Kg&4095]*temp;Za raw=Je*Yh*Kk-Jg*2.e-6-Kn*Zy*Xl+K9;if(raw+Zx*w.Vt(m)<=Z1)Zf Ug p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;Z3 no=[]U6{Yb}Y8 X1=Pn,p,w.Vt(p),no)Zr X1==w.X7 Xu Xe=Pn,p2,w.Vt(p2),no)Zr Xe==w.X7 Uh Xo=Uj,1,Zy)+K9-Zx*(X1+Xe)Zr Xo<=Z1||!Y1,p)||!Y1,p2))Zf Z1=Xo;Cs={m,h,X1+Xe,Xo,Xo};Vh!Cs.mid)Yb Pivot::apply(s,w,Cs)Zr!w.Vc)Yl Yp}Yq Drift{J7 lag[32]Yj;Zc at=Tu ema=Cf observe(Yt,Zc n,Za goal,Zc Kt,Za Tk,Za Q6 Ya different=0,index=at++%n;Ue Qy=Uw],v=Uv(Bc);different+=lag[index][u]!=v;lag[index][u]=v;Vh at<=n)Zd 1.;Za B2=(different+.05*N)/(Kt+.05*N)Vj ref=(N*(1.-exp(-Tk*8192*n*.46/N))+.05*N)/(goal+.05*N)Vj rel=Um B2/ref,.35,2.5)Zr ema<0)ema=rel;ema+=.17*(rel-ema);Zd pow(ema,Q6);}}drift;Yc anneal(Zk,X8,Hk,Za heat=V1,Za mu0=Bm Y4 heat>.5&&N>=50)K8(Vz s.G));X9 curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;V3 mode=1,Yw=4,C6=6;X9 factor=2.09,initprice=0.71,pEnd=0.747;scan=2;term=.6;Za qq=1./Tb;Jq=29000/(qq*100+.002);U4){xc[i]=0;Xr<N;++j)Lm[L1=Zc(Jq*(qq*sv(i,j)-Ty(i,j)));}Jq*=Xl;X9 live=0.874,kept=1.4,rho=.27,K6=.05;Za ema=-1;Zc hist Yj;Ue)hist[Uw]]=Uv(Bc);V3 chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Za&d:Bx Qh u=(Zu(1048576)+.5)/1048576.;d=-log(-log(u));}weightR=.9;limitR=.5;pruneR=.7;By=Uu;layers=7;recovery=2.18;nextK=30;stepK=5;Th=.34;X9 grantW=0.76,gateW=1,radiusW=1.5;V3 freq=8;caution=.6;Bz=17;X9 lose=2.52;invK=stepK;if(invK&&N>=50)Ux Vj Xp=0;X9 ramp=lose*1.875,pivot=.018;V3 liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Z9<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP=5;conf=1.5;Q7=.06;rent=.05;Zh Ys adapt=N>=20,Xq=heat>0.5;if(Xq){Ji=Xi.slot=0;Wh(V7,N,1);Wh(Up,N,1);}Za Vi=0.001+38.0*Yy 0.01,Yh)Vj T0=adapt?Vi*(Xq?0.38:0.135):heat*C7(s,Vb,1)Vj Tend=adapt?Vi*0.055:T0*1e-4;Za Wa=V1/T0,adj=Bm;long X0=Tu Xy=Zo,invDur=V1/Xg 1e-9,Zz-Xy);Yl long Uz=0,Vd=0;Zn Qt;Zp peak;Za Hc=-Z8;Zc arcs=0 Zi Zh Z3&Ql:K3)arcs+=Zc(Ql Yi);Zh Z0 Zt=N<50?0u:(4*arcs<N?6:13);V3 fq=15-mode;if(Zt)initQ(Zt);Ys Tl=Hq&&Lc<=B;if(Tl){Wh(Qt.Wc,N,4);Qt.W1 s);Qt.Wb=Hj Yd if(Kf||Qo!=Hn)Qt.Wb=Zs}Za control=V1;Zc Wo=0;X9 extra=(Hq)?initialExtraPrice(s):Bm;Za Zx=Bm,Zy=V1;Z3 Tm=[&](){Tl=false Zr!Hr)Zd;Z3 p=Q4(Z4)Zr X3(p)&&V0<=B)s.W1 p);Vk s=Kl;Hr=0;Yl}Vj nextMerge=.625;Za reflect=.45;constexpr Za sens=.92,goalTune=1.1,startLag=.28;V9 tau=15;Ze Pivot dual;RNG pivotRng(Vb.s^0xabb195c18ULL)Zi;;Vd++Y4(Vd&255)H9 Qh t=Zo;tick=1+Bz+Zc(Vd>>10)L4*invDur;Xp=Ul;if(Tl&&Ul>=reflect&&Ul<.956&&!(Vd&16383)){reflect+=.25;mirror(s,Qt,Zt);Hc=-1e20;Z3 invert=[](Z3 Ql Ya Qn Yj;Wh(Qn,N,-1);Ue)if(Ql[i]>=0)Qn[Ql[i]]=i;copy_n(Qn,N,Ql);};invert(hist);Ym<Yy tau,drift.at);k++)invert(drift.lag[k]);Vh Tl&&Ul>=archStart&&!(Vd&(archEvery-1)))Xr<Xg 1,256/archEvery);j++)Uz+=arch(s,Qt,Vb,Wa,Lw)Zr Tl&&dual.mode&&Ul>=dual.Xy&&Ul<.982&&!(Vd&(dual.every-1))&&dual.drive(s,Qt,pivotRng,Wa,Lw))++Uz;if(Hq&&Ul>=.08+We.H7*.15)We.Tf(s)Zr Hq&&!(Vd&16383))K4.observe(s,Ul)Zr Hq Y4!Hp&&Ul>=net.Y3){K8(Yh);Jo;}net.save
(s,Ul);Vh Hq&&Ul>=nextMerge&&Ul<.975&&!Ud){nextMerge+=.085;Zp b=Kl;Za f=U9;net.solve(b,Zz,Ts,Hp-960)H8 U9>f+Wk&&U9-s.F()+Zx*Hr>(Zy-1)*(Kl.Xa-Lc)*Xl){s=Kl;if(Tl){Hr=0;Qt.W1 s);}}Vh N>=20&&(Vd&16383)H9 Y4!Vd||(Vd&Vg==0)J0;Vh Zt Y4 Cu)updateCoalitions(s,Vb)Zr Xq&&(Vd&4095)H9 Qh f=s.F(H8 f>Hc){peak=s;Hc=f;Vh(Vd&Vg==0){Xi.save(peak);Hc=-Z8;}Vh(Vd&511)H9 Qy=Jf Vd>>8)%N);rerank(s,u);rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,Zt);fillQ((u+1)%N,Zt);Vh Xq)Zy=V1+initprice*extra*Xg Bm,V1-Ul/pEnd);Yz mu0>Bm)Zy=V1+mu0*Xg Bm,V1-1.2*Ul);Vh Tl Qh u=Ul/stopsoft;if(u>=V1)Tm();Vk{if(Vd&&!Hr)++Wo;if(Vd&&Cu){control=Um control*exp(.10*(CH*.18-Wo/32.0)),.04,4.0);Wo=0 Zr!Qt.Wb&&(Vd Vo)H9)Qt.adjust(s);}Zx=Vi*.075*.25*control*pow(2.0/.075,u*u);}Vh adapt&&Vd&&Cu Qh rate=(Uz-X0)/8192.0;Za decay=Zt&&Xq?fade:0.01;Za Tk=factor*(Zt?1.2:V1)*(Xq?0.019:0.003)*pow(decay,Ul*(1+curve*(1-Ul))*cooldown)Y8 changes=0;Ue Ya&h=hist[Uw]],v=Uv(Bc);changes+=h!=v;h=v;}Za goal=N*(1-exp(-kept*Tk*8192/N))Vj B2=changes/(goal+.02)Zr Hq){B2*=K4.response;if(Ul>=startLag)B2*=goalTune*drift.observe(s,tau,goal,changes,Tk,sens);Vh ema<0)ema=B2;ema+=(B2-ema)*rho;Za step=Um-K6*log(.025+live*ema+(1-live)*rate/(Tk+1e-6)),-.06,.06);adj=Um adj+step,-1.8,V1);X0=Uz;}Wa=V1/(T0*pow(Tend/T0,Ul)*exp(adj));}Ln=recovery/Wa;Ug m;Za Wn=-1;if(Zt&&Vd%GRate==0 Y4!heatBath(Jy,Wa,Zy,Tl?Zx:0,Wn))Zf}Yz Zt&&(Vb.s>>60)<(Z0)mode Y4!((Vb.s&7)?braid(Jy,Yw,C6):four(Jy,Yw,C6)))Zf}Yz Zt&&Jf Vb.s>>60))<mode+fq Y4 U6(Vb.s>>48&15)<chance Y4!fan(Jy,Wa,Lw*Yy 10,Hr),Wn))Zf}Yz!quick(Jy))Zf}Yz!propose(Jy,Zt)Uh d=Uj,1,Zy)Zr Tl Ya Te=Qt.Vt(m)Vj Jr=H3;Z3 rescue=[&]B9 bump Y4 Xw||Xp<pivot)Zd;Za grant=Jr*(lose+Xp*Xp*ramp)Zr Xp>=Th+.01&&d+grant<=bump&&Jf Vb.s>>34)&15)<freq Y4 d+grant+radiusW*By<=bump)Zd;Z3 loss=[&]Y2{if(a<0||b>=N)Zd 0.;Zc Ub[b]Lf;Zd res[x]+T9[y]-Ci+(e Jn*Ku;}Vj opt=Xg{loss(Uc-1,Jh),loss(Ua,Uc),loss(Jh-1,Tw)});grant=gateW*grant+grantW*opt;Vh d+grant>bump&&Y1,m)){Qb=Xp>=Th?layers:Pf(Lo(s,Qt,m,d+Jr,Lw,Qb)){++Uz Zr!Hr)Yl}}}Zr d+Jr+Zx*Te<=0){rescue(0);Zf}Z3 Wd=Xx x){Zd d+Jr<=Zx*x;}Y8 Xo=Qt.Vl(s,m,Te,Wd)Zr Xo==Zn::X7||Wd(Xo)Y4!Xw&&Xp>=pivot Ya z0=Z4[Uc],z1=Z4[Jh]Y8 pay=Qt.Wb?0:Qt.Xb[Uc]*Qt.Xc(z0,Uc+Tw-Jh)+Qt.Xb[Jh]*Qt.Xc(z1,Uc);rescue(Zx*(pay-Te));}Zf Vh!(Xw==2?fourPrec(W6:Xw?K7(W6:Y1,m))Y4!Xw&&Zc(Vb.s>>50&15)<liftR&&lift(s,m,Qt,Jr,Lw,Vb)){Uz++Zr!Hr)Yl}Zf Vh!Xw)turn(s,Qt,m,Xo);Vk{Vp;Qt.Tf(s,m,Xo);}}Vk{if(d<0&&d+(H3)<=0 T1!Q8(W6)Zf Vp;}Uz++Zr!Hr&&(d>0||Tl||Zy!=V1)&&Lc<=B)Yl}Tm();Yl Wx=0;}Ze uint16_t J8 Cc;Vf Vm=0;Yc buildNetEdges(Y4!Hp){Vm=0;Zd;}U4)memset(J8[i],0,sizeof(uint16_t)*N)Yx r=0;r<Hp;++r){Zh X5*Ql=net.p[r];Ym+1<Hs)J8[Ql[k]][Ql[W5]++;}Vm=Hp;}Lp J9 Y2{if(a<0||b<0||a>=N||b>=N||!Vm)Zd Bm;Zd Yy V1,Za(J8[a][b])/Vm);}Yq Band{using U64=Zv;Yq Km{U64 a,b;Km operator&(Km x)Ke{a&x.a,b&x.b};}Km operator|(Km x)Ke{a|x.a,b|x.b};}Yr mark(Pc){Po|=Qf(k&63);}Yr del(Pc){Po&=~(Qf(k&63))Wu Wz()Ke a?Xm(a):64+Xm(b)Wu pop(Y4 a Ya i=Xm(a);a&=a-1;Zd i Wu i=Xm(b)+64;b&=b-1;Zd i;}Ys has(Pc)Ke(Po>>(k&63))&1 Wu Y0()Ke B3(a)+B3(b);}operator Ys()Ke a||b;}};Ze Km Y5(Zc i){Zd{i<64?(Qf i)-1:Hl,i<=64?0ULL:(Qf(i-64))-1};}Ze V9 M=128,H=1<<16,W=1024,K=24;Yq Job{Zc at,to,early,late,Q9,X0,Wt,Zz;ll o,p;Km V6,pref;Pg Line{Km rem,due;Zc tm,X0;Z0 hash;Za Xn;Pg Ed{Za raw,f;Z0 code;Zc src;J7 Ka;Pg Back{J7 father,Ka;}Y8 Yw=244,degree=15,Js=112,cap=6;Za Qc=1.;Za fee=0.188,noise=.044,alpha0=.24,disp=.12;Zc cutbin[W*(K+8)]Vj margin=.11,bins=126;Za noise0[4096
]Vj wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Yj={}Y8 tries=5,land=2;Za breadth=1.04,capRange=.6,wide=1.4;Hv>select(Ce Ya n=Yy{N,126,Js/2+Zu(Js)}H8 Qi>=chance Ya Xy=Zu(N-n+1)Zr Zu(5)H9)Xy=Zu(2)?0:N-n;Wh(brk,N,1);Zd{Xy,Xy+n}Wu Y0=Yy land,(n+10)/11)Vj Hd=Uu,cash Yj,Qu Yj;Zc Kv Yj,C9[2]Y8 X1=N,Xe Q1 i=1;i<N;i++Ya a=Pm,b=Uw]Vj ev=sv(Qq*Yh-Ty(Qq;cash[i]=(ev-grip*(res[a]+T9[b]))/Hd+mix*(Vm?J9(Qq:We.strength(Qq);Kv[i-1]=i;}cash[0]=.5;Za g=1.e6;Zc Wz=Zu(N),Xv=Zu(N)Yx r=0;r<tries;r++Ya i=1+Zu(Hn),a=Pm Y8 num=Yy J5[a],14)Zr!num Xu u=X6[a][Zu(num)]Y8 j=Kq Zr!j||abs(j-i)<n/6||abs(j-i)>capRange*N Uh b=cash[i]+cash[j]+(res[a]+T9[u]-sv(a,u)*Yh+Ty(a,u))/Hd;if(b<g)Wz=i,Xv=j,g=b;}C9[0]=Wz;C9[1]=Xv;Za fuzz=wobble*(.5+Qi)Vj w=wide*Yy N,Xg n,Zc(n*(1+Qi))))Yx i=1;i<N;++i Ya d=N;Xr<Y0;j++)d=Yy d,abs(i-C9[j]))Vj z=(d*Y0-.42*n)/w;Za near=z;Qu[i]=near+breadth*cash[i]-fuzz*Bx[Va Vo];brk[i-1]=0;}J6(Kv,Kv+n-1,Kv+Hn,[&]Y2{Zd Qu[a]<Qu[b];});Ym<n-1;k++Ya i=Kv[k];X1=Yy i,X1);Xe=Xg i,Xe);brk[i-1]=1;}X1=Ts,X1-1);Xe=Yy N,Xe+1)Zr X1<n/6)X1=Pf(N-Xe<n/6)Xe=N;Zd{X1,Xe}Wu He=0,tab[H]={},loc[H],own Yj,Jb[M],Uq;Z0 Wm[M]Vj Xn[M][M],share[M],Q7[M],V2,Hd;ll po[M],pp[M]Y8 pi[M];Job Ka[M];Ed pool[W*(K+8)];Line Xz[W],after[W];Back route[M][W];Band(){RNG gen(212733)Zi Z3&x:Wm)x=gen.Y3();}Za w Y2 Zh{Zj e=Zl[a][b];Zd(e&Xk*V2-(e Jn*Ku;}Yr prepare(Ce,Zc l,Zc r,Ys T8){Hd=Uu;V2=Yh*Kk;Zc m=0;Wh(own,N,-1)Yx i=l;i<r;Ya j=Bc;Y7 j<r&&!brk[j-1])++j;Job&z=Ka[m++];z.at=i;z.to=j;i=j;}Uq=m;if(T8)Tg(Ka,Ka+m);po[0]=pp[0]=pi[0]=0;Z9<m;i++Lb&z=Ka[i]Y8 a=z.at,b=z.to;Zc low=0,Hc=N;Wq Qy=X2;own[u]=i;low=Xg low,Kf-k+a);Hc=Yy Hc,Qo-k+a);}z.Wt=b-a;z.early=T8?r-Hc-z.Wt:low-l;z.late=T8?r-low-z.Wt:Hc-l;z.o=Ut;z.p=Uy Zr T8)Qm(z.o,z.p);z.Q9=Z4[T8?b-1:a];z.X0=Z4[T8?a:b-1];po[Bc]=po[i]+z.o;pp[Bc]=pp[i]+z.p;pi[Bc]=pi[i]+z.Wt;Jb[i]=i;}sort(Jb,Jb+m,L2){Zd Ka[i].late<Ka[j].late;});Z9<m;i++)Ka[Jb[i]].Zz=i;Zc Vt=l?Z4[l-1]:N,Y3=r<N?Z4[r]:N;Ka[m].X0=T8?Y3:Vt;Ka[m].Q9=T8?Vt:Y3;Z3 arc=[&]Y2{Zd T8?w(b,a):w(Qq;}Yx Ui<=m;a++Qy=Ka[a].X0,b=a==m?0:a+1,v=Ka[b].Q9;Za z=arc(Jk;Q7[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(T8?T9[u]-res[v]:res[u]-T9[v]))+alpha0*(T8?T9[u]:res[u]));}Z9<=m;i++){Job&d=Ka[i];d.pref={};d.V6={}Zr i<m)V8=d.at;k<d.to;k++Jw=X2 Yx a:(T8?K3[v]:Vy)H4 own[a]>=0&&own[a]!=i)d.V6.mark(own[a]);}Za Qk[K]Y8 nn=0,ind[K]Y8 k=i==m?0:Bc;Xr<=m;j++Qh Vl=arc(d.X0,Ka[j].Q9)-Q7[j]+share[j?j-1:m]-share[i];Xn[L1=Vl/Hd;if(Vm&&j!=m&&j!=i&&j!=k Qh ns=T8?J9(Ka[j].Q9,d.X0):J9(d.X0,Ka[j].Q9)Zr ns>0.01)Vl+=0.12*Hd*ns;Vh j==m||j==i||j==k Uh z=Vl-disp*Hd*(.014*abs(pi[k]-pi[j])+.2*Yy 4,Xg{0,Ka[j].early-pi[k],pi[k]-Ka[j].late}))H8 nn==degree&&Qk[nn-1]>=z Xu t=Yy nn,degree-1);Y7 t&&Qk[Pl<z)Qk[t]=Qk[Pl,ind[t]=ind[Pl,--t;Qk[t]=z;ind[t]=j;nn=Yy nn+1,degree);}Xr<nn;j++)d.pref.mark(ind[j]);}}Yr scan(Zk,X8,Zc l,Zc r,Ys T8,Za Tj){prepare(s,Vb,l,r,T8)Y8 m=Uq;Line*x=Xz,*y=after;x[0]={Y5(m),Y5(m),0,m,0,0}Y8 n=1,Z1=-1,ix=Tu Hc=1.e-12,low=-1.;Zc owner=0,id0=Cf ev=fee*Hd*(.4+1.2*Qi),eta=noise*Hd*1.7*Qi Vj inv=Qc*Xl/Hd;ev/=Hd;eta/=Hd;Z9<4096;i++)noise0[i]=eta*Bx[Va Vo];Ym<m&&n;k++Pr Zc num=0;He++Y8 Pa[256]={}Vj floor=low-margin;Km suffix={~Y5(k+1).a&Y5(m).a,~Y5(k+1).b&Y5(m).b}Yx j=0;j<n;j++Lb&t=x[j];Km a=t.rem;Zc w=Jb[t.due.Wz()],expires=Ka[w].late,at=t.tm;if(expires<at Xu v=t.X0;Km heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Y8 gaps=heads.Y0();Km Kw=(heads|Ka[v].pref)&a;Zc Bs=heads.Wz(H8 Bs+1<m&&a.has(Bs+1))Kw.mark(Bs+1)Zr expires==at)Kw={},Kw.mark(
w);Y7 Kw Ya i=Kw.pop();Z3&z=Ka[i]Zr z.early>at||z.late<at||(i!=w&&expires<at+z.Wt)||(z.V6&a)Xu g=gaps+Zc(i&&a.has(i-1))+Zc(a.has(Bc))-1;if(g>cap)Zf ll C=Pf(i!=Bs){Km b=a&Y5(i);Y7 b Qy=b.Wz()Y8 e;if(u<64){U64 U8=(~b.a)&(Hl<<u)Zr U8){e=Xm(U8);b.a&=(Hl<<e)Tv{e=64;b.a=0;}}Vk{U64 U8=(~b.b)&(Hl<<(u-64));e=64+Xm(U8);b.b&=(Hl<<(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Za d=t.Xn+Xn[v][i]-C*inv;Km tail=a;tail.del(i)Zr tail.a==suffix.a&&tail.b==suffix.b Qh Xa=d+Xn[i][W5 Zr Xa>Hc)Hc=Xa,Z1=k,owner=j,id0=i;}Z0 h=t.hash^Wm[i]Y8 b=(h+Wm[i]*13585u)La;Za fit=d-ev*g+noise0[Va&4095]Zr fit<floor&&n>Yw/2&&h!=0 Xu e;if(tab[b]==He&&pool[loc[b]].code==h&&pool[loc[b]].Ka==i){e=loc[b]Zr d<=pool[e].raw)Zf Pa[cutbin[e]]--Tv tab[b]=He,loc[b]=e=num++Y8 bin=84+Zc(Um(fit-low)*bins,-84.,171.));Pa[bin]++;cutbin[e]=bin;pool[e]={d,fit,h,j,(J7)i};}}Zc cap=Yw,Hf=255;Y7 Hf>0&&cap>Pa[Hf])cap-=Pa[Hf--]Zr num>=Yw)low+=(Hf-84)/bins;Vk low=Xg-2.5,low-.2);n Q1 Ui<num&&n<Yw;a++Ya b=cutbin[a]Zr b<Hf||(b==Hf&&--cap<0)Xu j=n++;Z3&c=pool[a]Y8 i=c.Ka;Z3&z=Ka[i];Z3&t=y[j];t=x[c.src];route[k][j]={(J7)c.src,(J7)i};t.Xn=c.raw;t.rem.del(i);t.due.del(z.Zz);t.tm+=z.Wt;t.X0=i;t.hash=c.code;}Qm(x,y);Vh Z1>=0 Ya ids[M];ids[Z1]=id0;ix=owner;V8=Z1-1;k>=0;k--Lb z=route[k][ix];ids[k]=z.Ka;ix=z.father;}Z3 p=Z4;Zc a=T8?r-pi[Z1+1]:l;Ym<=Z1;k++Lb&z=Ka[ids[T8?Z1-k:k]]Yx j=z.at;j<z.to;j++)p[a++]=Z4[j];Vh!X3(p))Zd;if(V0>B)Qc=Yy 32.,Qc*1.35);Vk{Qc=Xg 1.,Qc*.91)Zr scoreF(p)>s.F()+1.e-12)s.W1 p),Yl}}}Yr apply(Zk,X8,Za Tj){Y7 Zo<Tj Lb[l,r]=select(s,Vb)Y8 a=r-l;scan(s,Vb,l,l+a,Zu(2),Tj);}}};Yc polish(Zk,Hk){Z7>firstSucc(N),lastPred(N);Ys Hg=Hj Y7 Hg Bd){Hg=Zs Zb Ui<N Bd;a++)Zb Wt=1;Wt<=4;Wt++)Zb dir=0;dir<2;dir++)Zb d=1;d<N;d++){Ug m;Xw=Pf(dir==0){T3=a+Wt;Ua=Jh+d-1 Tv{Jh=a;Ua=a+Wt-1;Uc=a-d;Vh Uc<0||Ua>=N||Jh>Ua)Xf Wr Zr Uj,1)>Wk&&Q8(W6){Vp;Hg=Hj}Vh Zo>=Zz)Xf U4 Ya fs=N,lp=-1;Ca:K3[Uw]])fs=Yy fs,Vx)Yx u:V6[Uw]])lp=Xg lp,Kq);firstSucc[i]=fs;lastPred[i]=lp;}Zb Ui+2<N Bd;++a Ya x=Z4[a],cMax=Yy{Hn,hi[x],firstSucc[a]-1})Yx c=a+2;c<=cMax;++c Ya y=Z4[c]Zr lo[y]>a||lastPred[c]>=a)Zf Ug m{};Xw=1;T3=-1;Ua=c;deltaSwap(W6 Zr Uj,1)>Wk&&Tc(W6){Vp;Hg=Hj Xf}}}}Yl}Yc considerRoute(Zp&Qd,Qz&Wl){Zp Qe;Qe.W1 Wl);Ys improves=Qd.Xa>B?Qe.Xa<Qd.Xa:Qe.Xa<=B&&Qe.F()>Qd.F()+Wk;if(improves&&X3(Wl)){Qd=Lt(Qe);Yv(Qd);}B8 mergeChains(Zk,X8,Zc X1,Zc Xe,Za Hh){Yq Chain{Z7>jobs,required;Zg<ll>Wf{0};}Ur[2];Z7>color(N,-1),Qk(N,0)Y8 X4=0;V3 run=1+Zu(6)Yx k=X1;k<Xe;Ya Tj=Yy Xe,k+1+Zu(run))Zi;k<Tj;++k Jw=X2;Chain&c=Ur[X4];color[v]=X4;c Qg.Kz;Qk[v]=Zc(c Qg Yi);c.Wf.Zm c.Wf.Hm+Kp);}X4^=1;Vh T4.Xd)Zd;Zb d=0;d<2;++d)Ca:Ur[d]Qg Ya need Q1 u:Vy)if(color[u]==1-d)need=Xg need,Qk[u]);Ur[d].required.Zm need);}V3 n0=Ur[0]Qg Yi,n1=T4 Yi,Tn=2*(n1+1);X9 Xj=-1e100;Ls>dp((n0+1)*Tn,Xj);Zg<Z0 char>Qw(dp Yi,0);V3 Vt=Uv(X1-1),after=Uv(Xe);X9 gainWeight=Vz s.G);Z3 arc=Xx u,W7 gainWeight*sv(Jk V5(Jk;};dp[0]=dp[1]=0;Z9<=n0;++i)Xr<=n1;++j Ya Wg=i*Tn+2*j,k=X1+i+j;if(dp[Wg]==Xj&&dp[Wg+1]==Xj Xu prev0=i?Ur[0]Qg[i-1]:Vt,prev1=j?T4[j-1]:Vt;ll Lh=L0+Yn[X1]+Ur[0].Wf[i]+Ur[1].Wf[j]Yx d=0;d<2;++d Ya h=d?j:i,other=d?i:j;Zh Chain&c=Ur[d]Zr h==Zc(c Qg Yi)||c.required[h]>other Xu v=c Qg[h]Zr k<Vu||k>Vn Uh f0=dp[Wg]+arc(prev0,v),f1=dp[Wg+1]+arc(prev1,v)Y8 dest=d?Wg+3:Wg+Tn;dp[Lr=Xg f0,f1)-Hh*Za(Lh*Vv)/B;Qw[Lr=f1>f0;}}Zc i=n0,j=n1,off=i*Tn+2*j;Zc d=dp[off+1]+arc(T4.Hm,after)>dp[off]+arc(Ur[0]Qg.Hm,after);Z7>p=Z4;V8=Xe-1;k>=X1;--k Ya Qn=Qw[i*Tn+2*j+d];Ko=d?T4[--j]:Ur[0]Qg[--i];d=Qn;}Un;
B8 Hi(Zk,X8,Zc Yw,Zc maxRun,Za Hh,Hk){Yq Unit{Zc B4,end,B5,latest;ll Wf,Zy;};Zg<Unit>Uq;Z7>owner(N)Uf Ya b=Yy N,a+1+Zu(maxRun));Unit u{a,b,0,N,Ut,Uy}Yx h=a;h<b;++h Jw=Z4[h];owner[v]=Uq Yi;u.B5=Xg u.B5,Vu-(h-a));u.latest=Yy u.latest,Vn-(h-a));}Uq.Zm u);a=b;}V3 n=Uq Yi;Yw=Yy Yw,n);V3 masks=1<<(Yw-1),Js=2*Yw,Wy=masks*Js;X9 Xj=-1e100;Z7>needed(n*Yw,0)Yx Xz=0;Xz<n;++Xz)Zb t=0;t<Yw&&Xz+t<n;++t){Zh Unit&u=Uq[Xz+t]Yx h=u.B4;h<u.end;++h)Zb p:V6[Z4[h]]Ya idx=owner[p]Zr idx>=Xz&&idx!=Xz+t)needed[Xz*Yw+t]|=1<<(idx-Xz);}}X9 V2=Vz s.G);Ls>link(n*(4*Yw+1))Yx Ui<n;++a)Zb b=Ts,a-2*Yw);b<Yy n,a+2*Yw+1);++b Ya x=Z4[Uq[a].end-1],y=Z4[Uq[b].B4];link[a*(4*Yw+1)+2*Yw+b-a]=V2*sv(x,y)V5(x,y);}Ls>dp(Wy,Xj),Y3(Wy);Zg<Z0 J7>back((n+1)*Wy);Z7>Y0(masks),advance(1<<Yw)Ch<masks;++m)Y0[m]=Y0[m>>1]+(m&1)Ch<(1<<Yw);++m)advance[m]=(m&1)?1+advance[m>>1]:0;dp[Yw-1]Q1 Jc=0;Jc<n;++Jc Y4(Jc&7)H9&&Jz;fill(Y3.Yk,Y3.Qp,Xj)Yx m=0;m<masks;++m Ya Xz=Jc-Y0[m]Zr Xz<0||Xz>=n Xu Jd=m<<1;if(n-Xz<Yw&&(Jd>>(n-Xz))Xu Wv=Uq[Xz].B4;ll Lh=L0+Yn[Wv]Yx U8=Jd;U8;U8&=U8-1){Zh Z3&u=Uq[Xz+Xs(U8)];Wv+=u.end-u.B4;Lh+=u.Wf Wu Jt=((1<<Yy Yw,n-Xz))-1)&~Jd Zi;Jt;Jt&=Jt-1 Ya t=Xs(Jt),b=Xz+t Zr(needed[Xz*Yw+t]&~Jd)||Wv<Uq[b].B5||Wv>Uq[b].latest Xu combined=Jd|(1<<t),Ja=advance[combined],dest=(combined>>(Ja+1))*Js+Yw+t-Ja;Za Z1=Xj;Zc Q7 Q1 z=0;z<Js;++z Qh Qu=dp[m*Js+z]Zr Qu==Xj Xu a=Xz+z-Yw;if(a>=0)Qu+=link[a*(4*Yw+1)+2*Yw+b-a]Zr Qu>Z1){Z1=Qu;Q7=m*Js+z;}Vh Z1==Xj)Zf Z1-=Hh*Za(Lh*Uq[b].Zy)/B;if(Z1>Y3[Lr){Y3[Lr=Z1;back[(Jc+1)*Wy+Lr=Q7;}}}dp.Qm(Y3)Wu z=max_element(dp.Yk,dp.Yk+Js)-dp.Yk Zr dp[z]==Xj)Zd;Z7>p(N)Y8 end=N;Zb Jc=n;Jc>0;--Jc Ya Xz=Jc-Y0[z/Js],idx=Xz+z%Js-Yw;Zh Z3&u=Uq[idx];end-=u.end-u.B4;Bu(Lv+u.B4,Lv+u.end,p.Yk+end);z=back[Jc*Wy+z];}Un;B8 exactBudget(Zk Y4 N>18||Lc<=B)Zd;T7,L0),Z1(W0,B+1);Zg<Z0 char>Qw(W0);Z7>need(N,0)Jj)Zb p:Vy)Jl|=1<<p;Z1[0]Q1 Vq=0;Vq<W0;++Vq Y4 Vq)Lh[Vq]=Lh[Vq&(Vq-1)]+O[Xs(Vq)]Zr Z1[Vq]>B Xu Wv=Qx(Vq)Yx X1=(W0-1)^Vq;X1;X1&=X1-1 Jw=Xs(X1)Zr(Jl&~Vq)||Wv<Vu||Wv>Vn)Zf ll Xa=Z1[Vq]+Lh[Vq]*Ws Y8 dest=Vq|Be Zr Xa<Z1[Lr){Z1[Lr=Xa;Qw[Lr=v;}}Vh Z1.Hm<=B){Z7>p(N)Y8 Vq=W0-1;Ps=Qw[Vq];Vq^=1<<Ko;}s.W1 p);Yl}B8 exactBitmaskDP(Zk,Hk Y4 N<2||N>15||Jz;T7,L0)Ch<W0;++m)Lh[m]=Lh[m&(m-1)]+O[Xs(m)];Z7>need(N,0)Cz;Z3 Jm>{X9 NEG=-1e100;Ls>dp(Zq)W0*N,NEG);Zg<uint8_t>par(Zq)W0*N,255)Vj cw=Zy*Xl;Kd H4!Jl&&Vu==0)dp[Zq)Be*N+v]=-cw*B9)(L0*Ws)Ch<W0;++m Y4(m&1023)H9&&Jz{}Y8 Wv=Qx(m)Zr Wv>=N)Zf ll c=Lh[m];X9*Ql=&dp[Zq)m*N]Yx U8=((W0-1)^m);U8;U8&=U8-1 Jw=Xs(U8)Zr(Jl&~m)||Wv<Vu||Wv>Vn Uh costTerm=cw*B9)(c*Ws),J4=NEG;Zc bestU=-1;Zb ub=m;ub;ub&=ub-1 Qy=Xs(ub)Vj Qu=Ql[u]Zr Qu<=-1e90 Uh nv=Qu+V2*sv(Jk V5(Jk-costTerm;if(nv>J4){J4=nv;bestU=u;}Vh bestU>=0){Zw idx=Zq)(m|Be)*N+v;if(J4>dp[idx]){dp[idx]=J4;par[idx]=(uint8_t)bestU;}}}}Zc B6=Cf bestVal=NEG;Kd Qh Qu=dp[Zq)(W0-1)*N+v]Zr Qu>bestVal){bestVal=Qu;B6=v;}Vh B6<0)Zd{};Z7>p(N)Y8 m=W0-1,W9=B6;Ps=W9;Zc Qn=par[Zq)m*N+W9];m^=(1<<W9);W9=Qn;Pb p;}Vj Zy=V1;Zb iter=0;iter<5 Bd;++iter Cq));Z3 p=Q3=V0;Lg,0.5*(V1+Zy));}}Kc smallSearch(Zk,Hk){Z7>Wl(N),need(N)Cz;Z0 visits=0;Ys stopped=Zs Z3 dfs=[&](Z3&&self,Pc,Zc Vq,ll Lh,ll Xa,Za g,Za e)->Yr{if((++visits&4095)H9&&Zo>=Zz)stopped=Hj if(stopped||Xa>B)Zd;if(k==N Qh f=logq(g)-Za(Xa)/B-0.002*e;if(f>U9){s.W1 Wl);Yl}Zd;}Kd H4!(Vq&Be)&&Vn<k)Zd;Kd Y4(Vq&Be)||(Jl&~Vq)||Vu>k Xu X0=k?Wl[k-1]:-1;Wl[k]=v;self(self,k+1,Vq|Be,Lh+Kp,Xa+Vv*Lh+POUT[v]*Kp,g+sv(Pj,e+rv(Pj);}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;B8 exactWindowDP(Zk,Hk Y4 N<=15||Jz;Zg<Z7>>C(N+1)
;Zg<ll>forcedO(N+1,L0)Y8 maxC=0;Ym<=Hs){Kd Y4 Vn<k)forcedO[k]+=Kp;Yz Vu<k&&Vn>=k)C[k].Kz;}maxC=Xg maxC,U6 C[k]Yi)Zr maxC>DPCAP)Zd;}Zg<Z7>>bitOf(N+1,Z7>(N,-1));Ym<=Hs)Zb Hw<U6 C[k]Yi;++b)Hu[C[k][b]]=b;Z3 Jm>{Yq St{Zj Vq;X5 X0;Za Qu;Zc Qw;};Zg<Zg<pair<X5,X5>>>Hb(N+1);Zg<Zg<St>>lay(2);lay[0].Zm{0u,-1,Bm,-1});V9 HSIZE=1<<20;Zc To=Yy DPBEAM,U6(18000000/Xg 1,N))H8 To<8000)To=8000;Zg<Zv>hkey(HSIZE,Hl);Z7>hval(HSIZE,-1),Tp;Tp.reserve(16384);Ym<Hs Y4(k&7)H9&&Jz{}Y8 B7=0,Ju=-1;Z7>elig;Kd)if(Vu<=k&&Vn>=k){elig.Kz Zr Vn==k Y4 Hu[v]>=0)B7|=1<<Hu[v];Vk Ju=v;}}Zc szK=U6 C[k]Yi,nextBit[22]Yx Hw<szK;++b)nextBit[b]=bitOf[W5[C[k][b]];Yq EI{Zc v,ob,nb;Zj preq;};Zg<EI>einf;Ca:elig){Ys blk=Zs Zj preq Q1 u:Vy Y4 Qo<k Xu bu=Hu[u]Zr bu>=0)preq|=1u<<bu;Vk{blk=Hj Xf}Vh!blk)einf.Zm{v,Hu[v],bitOf[W5[v],preq});}Z3&curL=lay[k&1];Z3&Jv=lay[!(k&1)];Jv.clear()Yx Wv:Tp){hkey[Wv]=Hl;hval[Wv]=-1;}Tp.clear()Yx si=0;si<U6 curL Yi;++si){Zh St&st=curL[si];Zj missM=Ky B7&~st.Vq;Zc nMiss=Qx(missM)+(Ju>=0?1:0)Zr nMiss>1)Zf ll Lh=forcedO[k];Zj mm=st.Vq,proj=0;Y7 mm Ya b=Xs(mm);mm&=mm-1;Lh+=O[C[k][b]]Y8 nb=nextBit[b]Zr nb>=0)proj|=1u<<nb;}for(Zh Z3&ei:einf Jw=ei.v;if(ei.ob>=0&&((st.Vq>>ei.ob)&1u)T1 nMiss==1 Y4 Ju>=0 Y4 v!=Ju)Zf}Yz ei.ob<0||!((missM>>ei.ob)&1u))Zf Vh(ei.preq&~st.Vq)!=0)Zf Zj nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Vj lk=st.X0>=0?(V2*sv(st.Pj V5(st.Pj):Bm;Za nv=st.Qu+lk-Zy*Za(Lh*Ws)*Xl;Zv Wm=((Zv)nm<<10)|(Zv)(v+1)Y8 h=Jf Wm*0x9e3779b97f4a7c15ULL)>>(64-20));Y7 hkey[h]!=Hl&&hkey[h]!=Wm)h=(h+1)&(HSIZE-1)Zr hkey[h]==Hl){hkey[h]=Wm;hval[h]=U6 Jv Yi;Tp.Zm h);Jv.Zm{nm,(X5)v,nv,si})Tv{Zc ix=hval[h]Zr nv>Jv[ix].Qu){Jv[ix].Qu=nv;Jv[ix].Qw=si;}}}Vh Jv.Xd)Zd{}Zr Jv Yi>To){J6(Jv.Yk,Jv.Yk+To,Jv.Qp,[](Zh St&a,Zh St&b){Zd a.Qu>b.Qu;});Jv.U7(To);}Hb[W5.reserve(Jv Yi)Zi Z3&v:Jv)Hb[W5.emplace_back(v.X0,v.Qw);}Z3&fin=lay[N&1]Zr fin.Xd)Zd{}Y8 bi Q1 i=1;i<U6 fin Yi;++i)if(fin[i].Qu>fin[bi].Qu)bi=i;Z7>ord(N)Y8 ci=bi;V8=N;k>=1;--k){ord[k-1]=Hb[k][ci].Wz;ci=Hb[k][ci].Xv;Pb ord;}Vj Zy=V1;Zb it=0;it<DPIT Bd;++it Cq));Z3 p=Q3=V0 Vj prevBest=U9;Lg,0.5*(V1+Zy));Yz it>=1&&fabs(U9-prevBest)<Wk)Xf}}Zc main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;X9 TL=atof(Tr"ROUTE_TL","4.75"));DPCAP=atoi(Tr"ROUTE_DPCAP","28"));DPIT=atoi(Tr"ROUTE_DPIT","8"));DPBEAM=atoi(Tr"ROUTE_DPBEAM","60000"));DPT=atof(Tr"ROUTE_DPT","0.35"));DPSLK=atof(Tr"ROUTE_DPSLK","0.9"));RNG Vb(strtoull(Tr"ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);readAll();N Pi;L0=Xt;B=Xt;Qv.U7(N);O.U7(N);L6.U7(N);POUT.U7(N);Bl=0;Ue){Qv[i]=readReal();O[i]=Xt;L6[i]=Xt;POUT[i]=Xt;Bl+=Qv[i];C4+=L6[i]*L0+O[i]*POUT[i];}SR.assign(Zq)N*N,0)Px]=Yy Cd,100000u)Px]|=Yy Cd,1000u)<<17;Zc M Pi;K3.W3,{});V6.W3,{})Yx e=0;e<M;e++Qy Pi-1,v Pi-1;K3[u].Kz;Vy.Zm u);}lo.U7(N);hi.U7(N);Ue){lo[i]Pi-1;hi[i]Pi-1;}U=Bl+100.0*(Hn);Xl=V1/B9)B;Pd;Ue)Ck}Vj maxRowS Q1 Ui<N;a++Qh m Q1 Hw<N;b++)m=Xg m,sv(Qq);maxRowS+=m;}Tb=Xg V1,Bl+0.7*maxRowS);toll=.15;slotPrices();K8(V1/Tb);U0;Cv>Q5;Z7>edf=Kx[](Zc,W7 Vs(v);}H8 edf.Xd||!X3(edf)){V4 none(N,0);edf.clear();edfFrom(none,0,&edf);}Pk"edf",edf}H8 N>1)Pk"sidney",Q4(sidneyOrder(Yy TL*0.14,Zo+0.55)))}H8 N>1)Pk"nn",Kx[](Zc X0,W7 X0<0?1e-9*Vs(v):wEdge(Pj;})})Vj Qs=Pf(N>1&&N<=600)Pk"cc",Q4(cycleCoverPath(Qs))}H8 N>10)jointSeeds(Q5,Vb,TL*0.13);Zp W9;Ys have=Zs Za bestSeedF=-Z8;ll Wi=numeric_limits<ll>::Xg)Zi Z3&[name,p]:Q5 Y4!X3(p))Zf ll c=V0 Vj f=scoreF(p);Ys better=!have||(c<=B&&(Wi>B||f>bestSeedF))||
(c>B&&Wi>B&&c<Wi)Zr better){W9.W1 p);have=Hj bestSeedF=f;Wi=c;}Vh!have Y4!X3(edf))Zd 1;W9.W1 edf);}Yv(W9);Ys exact=N<=10&&smallSearch(W9,TL*0.8)Zr N>=2&&!exact){exactBudget(W9)Zr N<=15)exactBitmaskDP(Bf 0.30,Zo+0.6));Vk exactWindowDP(Bf DPT,Zo+DPSLK)H8 W9.Xa>B){Hi(W9,Vb,7,1,1e10,TL*0.2)Yx Jp=0;Jp<8&&W9.Xa>B&&Zo<TL*0.18;++Jp)mergeChains(W9,Vb,0,N,1e6)Yx restart=0;W9.Xa>B&&Zo<TL*0.96;++restart){Zp Tq=W9;if(restart%3==1){Zh Z3&p=Q5[Zu(Q5 Yi)].Xv;if(X3(p))Tq.W1 p);}budgetPhase(Tq,Vb,Yy TL*0.96,Zo+TL*0.065)H8 Tq.Xa<W9.Xa)W9=Lt(Tq)Zr W9.Xa>B)Hi(W9,Vb,7,1+Zu(5),1e10,TL*0.96);}}Yv(W9);{Zc mobility=0;U4)mobility+=hi[i]-lo[i]Vj cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;anneal(W9,Vb,TL*(N<50?.962:cutoff),.7);W9=Ud?W9:Kl;if(N>=50&&!Ud Qh tm=Zo Zr Hp)net.solve(Bf.945,tm+TL*0.05));buildNetEdges()Vj preBF=U9;Ze Band w;w.apply(W9,Vb,TL*.98)Zr Hp&&U9>preBF+Wk&&Zo<TL*.990){W9=Kl;net.solve(Bf.992,Zo+TL*0.015),Ts,Hp-960));}}}Zp s=Ud?W9:Kl;polish(s,TL*0.994)Zr!Ud&&Zo<TL){s=Kl;polish(s,TL);}}Qz&out=Ud?W9.p:Kl.p;string buf Qj){buf+=to_string(out[Bn?Hn-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;}
