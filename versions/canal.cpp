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
#define Z5 v=0;v<N;
#define Z6 Ze inline
#define Z7 Zg<Zc
#define Z8 numeric_limits<Za>::infinity()
#define Z9 ){Zc
#define Ya Zb i=0;i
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
#define Yx else if(
#define Yy ;Zb
#define Yz min(
#define Y0 else
#define Y1 count
#define Y2 precedenceBlock(s
#define Y3 (Zc a,Zc b)
#define Y4 next
#define Y5 ){if(
#define Y6 prefix
#define Y7 while(IN[IP]>='0'&&IN[IP]<=
#define Y8 while(
#define Y9 sizeof(Zc)
#define Xa ;Zc
#define Xb cost
#define Xc weight
#define Xd distance
#define Xe empty()
#define Xf right
#define Xg max(
#define Xh break;
#define Xi Z9 a=m.a,b=m.b,c
#define Xj recent
#define Xk impossible
#define Xl 524287)
#define Xm INV_B
#define Xn __builtin_ctzll
#define Xo value
#define Xp diff
#define Xq fraction
#define Xr mainPass
#define Xs Zb j=0;j
#define Xt __builtin_ctz
#define Xu readInt()
#define Xv )Zf Zc
#define Xw second
#define Xx m.type
#define Xy start
#define Xz front
#define X0 last
#define X1 side
#define X2 Z4[k]
#define X3 validOrder
#define X4 int16_t
#define X5 left
#define X6 preferred
#define X7 forbidden
#define X8 RNG&rng
#define X9 Zh Za
#define Va rng.Y4()
#define Vb rng
#define Vc total
#define Vd iters
#define Ve hi[v]
#define Vf 131071)
#define Vg }if(
#define Vh scale
#define Vi Ze Za
#define Vj ;Za
#define Vk Ze Zc
#define Vl delta
#define Vm netEdgeTotal
#define Vn [&](Zc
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
#define V0 clamp(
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
#define Uc x=Z4[a],y=Z4
#define Ud m.a
#define Ue BEST.p.Xe
#define Uf Ya<N;i++
#define Ug Yy a=0;a<N;
#define Uh Move
#define Ui )Zf Za
#define Uj a=0;a
#define Uk deltaF(s,m
#define Ul (IN[IP++]-'0')
#define Um frac
#define Un considerRoute(s,p)
#define Uo dGi;s.Ei+=m.dEi;s.syncGE(
#define Up coalBwd
#define Uq units
#define Ur chain
#define Us Za Zy,Za Zx
#define Ut Yn[b]-Yn[a]
#define Uu .001+38*Yz.01,Yh)
#define Uv s.at
#define Uw Z4[i
#define Ux prepareIncoming()
#define Uy Yu[b]-Yu[a]
#define Uz accepted
#define U0 makeCandidates()
#define U1 r.Z2
#define U2 IN[IP]==
#define U3 v:succ[u]
#define U4 Ya<N;++i
#define U5 Vw v++)if(rem[v]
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
#define Wo Z6 Ys
#define Wp ;}Zc
#define Wq (Zc)
#define Wr V9=a;k<b;k++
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
#define W8 Xb+=m.dC;s.Gi+=m.Uo)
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
#define Qq lo[u]
#define Qr a,b)
#define Qs memcpy
#define Qt coverBound
#define Qu win
#define Qw val
#define Qx parent
#define Qy __builtin_popcount
#define Qz Z9 u
#define Q0 Zh Z7>
#define Q1 ;memmove(p
#define Q2 m.b
#define Q3 =0;Zb
#define Q4 cutoff=Xg 0.,ans.Wl-noise)-center
#define Q5 solveLinear(V3,Zy)Zq p.Xe)Xh ll c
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
#define Jj Xj.Y1
#define Jk Yy Z5++v
#define Jl u,v)
#define Jm need[v]
#define Jn solveLinear=[&](Za V3,Za Zy)->Z7
#define Jo >>19)
#define Jp alternatives(s);U0;initQ(Zt);Ux
#define Jq pass
#define Jr edgeScale
#define Js coin
#define Jt span
#define Ju available
#define Jv mustFresh
#define Jw nxtL
#define Jx Z9 v
#define Jy Z4.data()
#define Jz s,Vb,m
#define J0 Zo>=Zz)Zd
#define J1 refreshValues(s);refreshBad(s)
#define J2 v=0;Y7'9')v=v*10
#define J3 x=Z4[p1],y=Z4[p2
#define J4 Yf Xi=m.j,d=Ub+1
#define J5 bestV
#define J6 PREFN
#define J7 nth_element
#define J8 short
#define J9 netEdgeFreq
#define Ka netStrength
#define Kb job
#define Kc Ze Z7
#define Kd Ze Ys
#define Ke Vw++v
#define Kf Zh{Zd
#define Kg r.Y4()
#define Kh Zi Zw i=0;i
#define Ki ;Zh Zj M=0x1FFFFu;Jg=Jh n1&M)
#define Kj 56&15)<activeP&&na)u=active[(
#define Kk .001
#define Kl BEST
#define Km Mask
#define Kn m.dC
#define Ko p[k]
#define Kp O[v]
#define Kq Yg[u]
#define Kr y==x||y==x+1)Yb
#define Ks Y3{Zd(a<0||b<0)
#define Kt changed
#define Ku .000002
#define Kv ranking
#define Kw choices
#define Kx scheduleBy(
#define Ky (Zj)
#define Kz Zm v)
#define K0 )Yb Zc
#define K1 Zk,Zn&w
#define K2 Xj.Y4[u][
#define K3 Zy=Yz 1e6,Zy*2.5+0.5);Yx Zy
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
#define Hk true;
#define Hl Za Zz
#define Hm ~0ULL
#define Hn back()
#define Ho N-1
#define Hp template<class
#define Hq net.n
#define Hr Xr&&Zt
#define Hs Qu.Vc
#define Ht N;++k
#define Hu crossed[u]
#define Hv bitOf[k]
#define Hw pair<Zc,Zc
#define Hx b=0;b
#define Hy temp+(b-a)
#define Hz Z9 p1=Ud,p2=Ub
#define H0 Uh m Zq!propose(Jz)Ui d=Uk
#define H1 Za)Gi*0.001;E=(Za)Ei*0.001
#define H2 ;Ji=Jh n1 Vr+(n2 Vr+(n3 Vr
#define H3 Ji+=Jh t Vr+(z Vr)-Jh l Vr
#define H4 Wm>=0?Wm:coins[Va&4095]/U9
#define H5 )Zq
#define H6 )if(
#define H7 (branch?Xw:Z1)
#define H8 Zh Yf Xi=Ub,lenA=b-a,lenB
#define H9 seen
#define La ==0
#define Lb >>16
#define Lc ){Z3
#define Ld s.Xb
#define Le ]Zq v<0)Yb
#define Lf Yt,RNG&r,Uh&m
#define Lg ;Zj e=Zl[x][y]
#define Lh Un Zq c>B)K3>V2)Zy=Xg V2
#define Li ctx
#define Lj ANC_W
#define Lk indeg
#define Ll place
#define Lm fresh
#define Ln merit
#define Lo extension
#define Lp chainStep
#define Lq Z6 Za
#define Lr dest]
#define Ls Zg<Za
#define Lt std::move
#define Lu refresh(s
#define Lv Z4.Yk
#define Lw Zy,Zx
#define Lx tableQ[u]
#define Ly [i])
#define Lz Zc(PIN Ly,X4(lo Ly,X4(hi Ly
#define L1 i][j]
#define L2 Vn i,Zc j
#define L3 -Jh o1 Vr+(o2 Vr+(o3 Vr
#define L4 Zq t>Zz)Xh Za Um=(t-Xy)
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
#define To touched
#define Tp attempt
#define Tq Xg 0
#define Tr logq(G
#define Ts 0;Za
#define Tt ;}Y0
#define Tu Ub+1
#define Tv tax[Wi
#define Tw Q2-Ud,y=Tu-Q2,t Yj Zq x
#define Tx .002*rv
#define Ty minv[j]
#define Tz )Zf if(
#define T1 invQ[v]
#define T2 Ud=a;Q2
#define T3 Ur[1]Qg
#define T4 w[Zr)a*n+nxt
#define T5 Z9 L5[j]+sh));mx=Xg mx
#define T6 V4 W0=1<<N;Zg<ll>Li(W0
#define T7 rev
#define T8 bid
#define T9 gap
#define Ba -Yn
#define Bb i+1
#define Bc &&Zo<Zz
#define Bd (1<<v)
#define Be W9,Yz TL*
#define Bf BADA[U1(Wx)]
#define Bg p+x,Y9*y)
#define Bh s.Qa(Ud,Ub);
#define Bi SR[Zr)a*N+b]
#define Bj Jg+=Jh t&Vf+(z&Vf)-Jh
#define Bk Qsum
#define Bl 0.0
#define Bm mirrored
#define Bn canBeAdj
#define Bo priority
#define Bp incoming
#define Bq smithWithin
#define Br base
#define Bs copy
#define Bt cheapest
#define Bu crossVal
#define Bv shock
#define Bw scal
#define Bx timeoutR
#define By bound
#define Bz ratio
#define B1 __builtin_popcountll
#define B2 begin
#define B3 earliest
#define B4 bestLast
#define B5 mustBitMask
#define B6 }Yc
#define B7 (Za
#define B8 Zb v
#define B9 -Yu
#define Ca Yj Yj
Yq RNG{Zv s;explicit RNG(Zv x):s(x?x:88172645463325252ULL){}Zv Y4(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Za uni(){Zd(Y4()>>11)*(V2/9007199254740992.0)Wp Z2(Zc n){Zd Wq(((Y4()W2*(Zv)Ky n)W2;}};Ze Zh char*envs(Zh char*k,Zh char*d){Zh char*v=getenv(k);Zd v?v:d;}Ze V5 IN;Ze Zw IP=0;Yc readAll(){IN.U6(1<<22);Zw Wu=0 Zi;;Y5 Wu==IN Yi)IN.U6(IN Yi*2);Zw r=fread(IN.data()+Wu,1,IN Yi-Wu,stdin)Zq r==0)Xh Wu+=r;}IN.U6(Wu);IN.Zm 0);B6 skipWs(){Y8 IN[IP]&&(U2' '||U2'\n'||U2'\r'||U2'\t'||U2'\v'||U2'\f'))IP++;}Ze ll Xu{skipWs();ll J2+Ul;Zd v;}Ze Zj readMilli(){skipWs();Zj J2+Ky Ul;v*=1000;if(U2'.'){IP++;Zj Vh=100;Y7'9'){v+=Vh*Ky Ul;Vh/=10;}}Zd v;}Vi readReal(){skipWs()Vj J2+Ul Zq U2'.'){IP++Vj f=0.1;Y7'9'){v+=Ul*f;f*=0.1;}}Zd v;}Vk N;Ze ll L0,B;Ze Ls>Qv;Ze Zg<ll>O,L6,POUT;Ze Zg<Zj>SR;Ze Zg<Z7>>K4,V7;Kc>lo,hi;Vi Bk,U;Z6 Zj sr Ks?0u:Bi;}Lq sv Ks?Bl:B7)(Bi&0x1FFFFu)*0.001;}Lq rv Ks?Bl:B7)(Bi Vr*0.001;}Lq logq(Za G){Zd U==0?Bl:log(Xg Bk+G,Wj));}Vi Xm=V2;Lq dlogqFast(Za G,Za invQG,Za dG Y5 U==0)Zd Bl;if(invQG>V2||Bk+G+dG<V2)Zd Tr+dG)-Tr)Vj x=dG*invQG;if(x>=0.05||x<=-0.05)Zd Tr+dG)-Tr);Zd x*(V2-x*(0.5-x*(V2/3.0-x*0.25)));}Lq fastAccept(Za z Qh zc=z>-20.0?z:-20.0;zc=zc<Bl?zc:Bl;int32_t U7=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Qs(&r,&U7,sizeof r)Vj v=z>-20.0?B7)r:Bl;Zd z>=Bl?V2:v;}Kd Bm;Ze ll anchorCost;Ze ll fullCost(Q0&p){ll Li=0,c=anchorCost;Zb a:p){c+=L6[a]*Li;Li+=O[a];}Zd c;B6 fullGEi(Q0&p,ll&Gi,ll&Ei){Gi=Ei=0;Ym+1<N;k++){Zj v=SR[Zr)Ko*N+p[W5];Gi+=v&0x1FFFFu;Ei+=v>>17;}B6 fullGE(Q0&p,Za&G,Za&E){ll Gi,Ei;fullGEi(p,Gi,Ei);G=(H1;}Vi scoreF(Q0&p Qh G,E;fullGE(p,G,E);Zd Tr)-B7)V1/B7)B-0.002*E;}Kd X3(Q0&p Y5(Zc)p Yi!=N)Yb Z7>Wv(N,-1)Qj Y5 Ko<0||Ko>=N||Wv[Ko]!=-1)Yb Wv[Ko]=k;}Yd{if(Wv[u]<Qq||Wv[u]>Qo)Yb Zb U3)if(Wv[u]>=Wv[v])Yb}Yp}Yq Data{Zc o,p;X4 e,l;};Ze Data data0 Yj;Kc>topo;Vk Lj=0;Ze Zg<Zv>L7,L8;Wo isAnc Y3{Zd(L7[Zr)a*Lj+(b>>6)]>>(b&63))&1ULL;}Wo hasInter Y3{Zh Zv*da=&L8[Zr)a*Lj],*ab=&L7[Zr)b*Lj]Yy w=0;w<Lj;++w)if(da[w]&ab[w])Yp Yb}Wo Bn Y3{Zd a!=b&&!isAnc(Qr&&Xg lo[a]+1,lo[b])<=Yz hi[a]+1,hi[b])&&!hasInter(Qr;B6 propagateWindows(){Z7>Lk(N,0);Yd Zb U3)Lk[v]++;topo.clear();Z7>st;Yd if(!Lk[u])st.Zm u);Y8!st.Xe Qz=st.Hn;st.pop_back();topo.Zm u)Yy U3 H6--Lk[v]La)st.Kz Wp W=(N+63)/64;Lj=W;Zg<Zv>desc(Zr)N*W,0),anc(Zr)N*W,0)Yy i=Ho;i>=0;i--Qz=topo[i]Yy U3){desc[Zr)u*W+v/64]|=Qf(v%64)Yy w=0;w<W;w++)desc[Zr)u*W+w]|=desc[Zr)v*W+w];}}Uf Jx=topo[i]Yy u:Vy){anc[Zr)v*W+u/64]|=Qf(u%64)Yy w=0;w<W;w++)anc[Zr)v*W+w]|=anc[Zr)u*W+w];}}L7=anc;L8=desc;Z3 members=[&](Zh Zg<Zv>&bs,Zc u){Z7>out;Zb w=0;w<W;w++){Zv x=bs[Zr)u*W+w];Y8 x Z9 b=Xn(x);out.Zm w*64+b);x&=x-1;}}Zd out;}Yy round=0;round<4;round++){Ys Kt=Zs Zb i=Ho;i>=0;i--Qz=topo[i];Z7>d=members(desc,u)Zq d.Xe)Zf Z7>hs;B8:d)hs.Zm Ve);sort(hs.Yk,hs.Qp)Xa Z1=Qo Zi Zw k=0;k<hs Yi;k++)Z1=Yz Z1,hs[k]-Wq(k+1)H5 Z1<Qo){Qo=Z1;Kt=Hk}}Uf Jx=topo[i];Z7>a=members(anc,v)Zq a.Xe)Zf Z7>ls;Zb u:a)ls.Zm Qq);sort(ls.rbegin(),ls.rend())Xa Z1=Vu Zi Zw k=0;k<ls Yi;k++)Z1=Xg Z1,ls[k]+Wq(k+1)H5 Z1>Vu){Vu=Z1;Kt=Hk}Vg!Kt)Xh}}Kd edfFrom(Zh V5&L9,Zc Xy,Z7>*out=nullptr){Z7>Lk(N,0);Yd if(!L9[u])Zb U3)Lk[v]++;Zg<Z7>>bucket(N+1);priority_queue<Hw>,Zg<Hw>>,greater<Hw>>>ready;Z3 release=Vn v,Zc k Y5 Vu<=k)ready.push({Ve,v});Y0 bucket[Vu].Kz;};Yd if(!L9[u]&&Lk[u]La)release(u,Xy)Yy k=Xy;k<N;k++){B8:bucket[k])ready.push({Ve,v});bucket[k].clear(H5 ready.Xe)Yb Z3[h,v]=ready.top();ready.pop(H5 h<k)Yb if(out)out->Kz Yy w:K4[v]H6--Lk[w]La)release(w,k+1);}Yp
}Hp Priority,class OnPick>Kc>Ta(Priority Bo,OnPick onPick){Z7>Bp(N),due(N),Wk;V5 L9(N)Jk){Bp[v]=Vy Yi;++due[Ve];}Ym<Ht Z9 Y1=0,cut=k Zi;cut<N;++cut){Y1+=due[cut]Zq Y1>=cut-k+1)Xh}Zc Z1=-1,X0=k?Wk.Hn:-1;Za Xo=-Z8 Jk Y5 L9[v]||Bp[v]||Vu>k||Ve>cut||Ve<k Ui x=Bo(X0,v)Zq x>Xo){Z1=v;Xo=x;}Vg Z1<0)Zd{};Wk.Zm Z1);L9[Z1]=1;--due[hi[Z1]]Yy v:K4[Z1])--Bp[v];onPick(Z1);}Zd Wk;}Kc>Kx Zh function<Za(Zc,Zc)>&Bo){Zd Ta(Bo,[]Wq{});}Kc>Q6(Q0&desired){Z7>Qk(N)Qj)Qk[desired[k]]=k;Zd Kx Vn,W7-B7)Qk[v];});}Vi Tb=V2;Lq wEdge Y3{Zd sv(Qr-0.002*Tb*rv(Qr;}Vi Vs(W7 Kp==0?1e18:B7)Vv/B7)Kp;}Yq Dinic{Yq E{Zc to;Za cap;Zc T7;};Zg<Zg<E>>g;Z7>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Yr add(Zc a,Zc b,Za c){g[a].Zm{b,c,Wq g[b]Yi});g[b].Zm{a,0,Wq g[a]Yi-1});}Ys bfs(Zc s,Zc t){fill(lvl.Yk,lvl.Qp,-1);lvl[s]=0;Z7>q{s}Kh<q Yi;i++)for(Z3&e:g[q[i]]H6 e.cap>Wj&&lvl[e.to]<0){lvl[e.to]=lvl[q[i]]+1;q.Zm e.to);}Zd lvl[t]>=0;}Za dfs(Zc v,Zc t,Za f Y5 v==t)Zd f;Zb&i=it[v];i<Wq g[v]Yi;i++){E&e=g[v][i]Zq e.cap>Wj&&lvl[e.to]==lvl[v]+1 Qh d=dfs(e.to,t,Yz f,e.cap)H5 d>Wj){e.cap-=d;g[e.to][e.T7].cap+=d;Zd d;}}}Zd 0;}Za K5(Zc s,Zc t Qh f=0;Y8 bfs(s,t)){fill(it.Yk,it.Qp,0);Y8 Za d=dfs(s,t,1e300))f+=d;}Zd f;}V5 sourceSide(Zc s){V5 H9(g Yi,0);Z7>q{s};H9[s]=1 Kh<q Yi;i++)for(Z3&e:g[q[i]]H6 e.cap>Wj&&!H9[e.to]){H9[e.to]=1;q.Zm e.to);}Zd H9;}};Kc>Bq(Zh V5&inSet){Z7>X5(N,0)Yy Z5 v++H6 inSet[v])Zb u:Vy)if(inSet[u])X5[v]++;priority_queue<pair<Za,Zc>>pq;Vw v++H6 inSet[v]&&!X5[v])pq.push({Vs(v),-v});Z7>out;Y8!pq.Xe Jx=-pq.top().Xw;pq.pop();out.Kz Yy w:K4[v]H6 inSet[w]&&--X5[w]La)pq.push({Vs(w),-w});}Zd out;}Kc>sidneyOrder(Hl){V5 rem(N,1)Xa K6=N;Z7>out;Y8 K6>0 Bc){Z7>avail;U5){Ys ok=Hk Zb u:Vy)if(rem[u]){ok=Zs Xh}if(ok)avail.Kz Wp zero=-1;B8:avail)if(Kp==0){zero=v;Xh}if(zero>=0){out.Zm zero);rem[zero]=0;K6--;Zf}Zc J5=avail[0]Yy v:avail)if(Vs(v)>Vs(J5))J5=v;V5 A(N,0);A[J5]=1;Za K7=Vs(J5),Vh=1;U5)Vh+=Vv+K7*Kp Yy iter=0;iter<40;iter++Z9 s=N,t=N+1;Dinic d(N+2)Vj Wv=0;U5 Qh w=Vv-K7*Kp Zq w>0){d.add(s,v,w);Wv+=w;}Yx w<0)d.add(v,t,-w)Yy u:Vy)if(rem[u])d.add(v,u,1e300);}Za f=d.K5(s,t)Zq Wv-f<=1e-9*Vh)Xh V5 X1=d.sourceSide(s),C(N,0)Vj sp=0,so=0;Zc cnt=0;U5&&X1[v]){C[v]=1;sp+=Vv;so+=Kp;cnt++;Vg!cnt||so<=0)Xh Za nl=sp/so;if(nl<=K7*(1+Wj))Xh K7=nl;A=C;}Z7>part=Bq(A)Yy v:part){out.Kz;rem[v]=0;K6--;}Vg K6>0)B8:Bq(rem))out.Kz;Zd out;B6 jointSeeds(Zg<pair<string,Z7>>>&Q7,X8,Hl){Zg<ll>extra(N*N),initial(N);Yo++u)Ke){ll inversion=Xg 0LL,Kp*L6[u]-O[u]*Vv);extra[u*N+v]=inversion;initial[v]+=inversion;}X9 prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zi Za Zy:prices Y5 Zo>Zz)Xh Z3 loss=initial;Z3 Xo=Vn X0,W7 wEdge(X0,v)/Tb-Zy*Za(loss[v])/B+0.04*Qi/N;};Z3 picked=Vn u){Ke)loss[v]-=extra[u*N+v];};Z3 Wk=Ta(Xo,picked)Zq X3(Wk))Q7.Zm{"joint",Lt(Wk)});}}Kc>assignment(Zh Ls>&w,Zc n,Za sign){X9 INF=Z8;Ls>u(n+1,0),v(n+1,0),minv(n+1);Z7>p(n+1,0),way(n+1,0);V5 used(n+1)Yy i=1;i<=n;i++){p[0]=i;Zc j0=0;fill(minv.Yk,minv.Qp,INF);fill(used.Yk,used.Qp,0);do{used[j0]=1;Zc i0=p[j0],j1=Ts Vl=INF;X9*Ql=&w[Zr)(i0-1)*n]Yy j=1;j<=n;j++H6!used[j]Qh W9=sign*Ql[j-1]-u[i0]-v[j]Zq W9<Ty){Ty=W9;way[j]=j0;Vg Ty<Vl){Vl=Ty;j1=j;}}Xs<=n;j++H6 used[j]){u[p[j]]+=Vl;v[j]-=Vl Tt Ty-=Vl;j0=j1;}Y8 p[j0]!=0);do{Zc j1=way[j0];p[j0]=p[j1];j0=j1;}Y8 j0);}Zd p;}Kc>cycleCoverPath(Za&Qt Z9 n=N+1;X9 FORBID=-1e7;Ls>w(Zr)n*n,FORBID)Ug a++)Zb Hx<N;b++Y5!Bn(Qr)Zf w[Zr)a*n+b]=wEdge(Qr;}Vw v++Y5 Vu==0)w[Zr)N*n+v]=0;if(Ve==Ho)w[Zr)v*n+N]=0;}Z3 p=assignment(w,n,-1);Z7>nxt
(n)Yy j=1;j<=n;j++)nxt[p[j]-1]=j-1;Qt Q3 Uj<n;a++)Qt+=T4[a]];Z7>cyc(n,-1);Z3 label=[&](){fill(cyc.Yk,cyc.Qp,-1)Xa c Q3 s=0;s<n;s++H6 cyc[s]<0 Z9 x=s;Y8 cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;}Zd c;}Xa ncyc=label();Y8 ncyc>1 Qh Z1=-Z8;Zc ba=-1,bb=-1;Zb Uj<n;a++Qh wa=T4[a]]Yy b=a+1;b<n;b++H6 cyc[a]!=cyc[b]Qh g=T4[b]]+w[Zr)b*n+nxt[a]]-wa-w[Zr)b*n+nxt[b]]Zq g>Z1){Z1=g;ba=a;bb=b;}}}Qm(nxt[ba],nxt[bb]);ncyc=label();}Z7>path;Zb x=nxt[N];x!=N;x=nxt[x])path.Zm x);Zd path;}Yq Zp{Z7>p,Wv;Zg<ll>PO,PP;ll Xb=0,Gi=0,Ei=Ts G=0,E=0,invQG=V2;Yr syncGE(){G=(H1;invQG=(Bk+G>=V2)?(V2/(Bk+G)):2.0;}Yr W1 Q0&perm){p=perm;Wv.W3,0);PO.W3+1,0);PP.W3+1,0);Qa(0,Ho);Xb=V1;fullGEi(p,Gi,Ei);syncGE();}Yr Qa(Zc a,Zc c){V9=a;k<=c;k++){Wv[Ko]=k;PO[W5=PO[k]+O[Ko];PP[W5=PP[k]+L6[Ko];}}Za F()Kf Tr)-B7)Xb*Xm-0.002*E Wp at(Zc k)Kf(k<0||k>=N)?-1:Ko;}};Yq Uh{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z6 Yr deltaBlock(Yt,Uh&m Xi=Ub;Zc pa=Uv(a-1),x1=Z4[a],xb=Z4[b-1],y1=Z4[b],yc=Z4[c],nc=Uv(c+1);Zj o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Ki+(n2&M)+(n3&M))-Jh o1&M)+(o2&M)+(o3&M))H2)L3);ll OA=Ut,PA=Uy,OB=Yn[c+1]Ba[b],PB=Yu[c+1]B9[b];Kn=OB*PA-OA*PB;}Wo precedenceBlock(H8=c-b+1;if(lenA<=lenB){Wr)Zb y:K4[X2]Z9 q=Yg[y]Zq q>=b&&q<=c)Yb}}Y0{V9=b;k<=c;k++)Zb x:V7[X2]Z9 q=Yg[x]Zq q>=a&&q<b)Yb}}Yp}Wo feasibleBlock(H8=c-b+1;Wr)if(k+lenB>hi[X2])Yb V9=b;k<=c;k++H6 k-lenA<lo[X2])Yb Zd Y2,m);}Z6 Yr applyBlock(Yf Z9*p=Jy+Ud,x=Tw<y){Qs(t,p,Y9*x)Q1,Bg;Qs(p+y,t,Y9*x)Tt{Qs(t,Bg Q1+y,p,Y9*x);Qs(p,t,Y9*y);}Bh}Z6 Yr deltaSwap(Yt,Uh&m Hz;Zc J3],a=Uv(p1-1),b=Z4[p1+1],c=Z4[p2-1],d=Uv(p2+1);Zj o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Ki+(n2&M)+(n3&M)+(n4&M))-Jh o1&M)+(o2&M)+(o3&M)+(o4&M))H2+(n4 Vr)L3+(o4 Vr);ll OM=Yn[p2]Ba[p1+1],PM=Yu[p2]B9[p1+1];Kn=(O[y]-O[x])*PM+O[y]*L6[x]+OM*L6[x]-O[x]*L6[y]-OM*L6[y];}Wo K8(Zh Yf Hz,J3]Yy z:K4[x]Z9 q=Yg[z]Zq q>p1&&q<=p2)Yb}Zb z:V7[y]Z9 q=Yg[z]Zq q>=p1&&q<p2)Yb}Yp}Wo Tc(Zh Yf Hz,J3]Zq hi[x]<p2||lo[y]>p1)Yb Zd K8(W6;}Z6 Yr applySwap(Yf){Qm(Z4[Ud],Z4[Ub]);Bh}Z6 Zc pickDist(X8 Y5 N<=1)Zd 1;Zv r=Va;Zj hi32=Ky(r W2,lo32=Ky r;Zc lim=(lo32<3435973837u)?Yz Ho,12):(Ho);Zd 1+Wq(((Zv)hi32*Ky lim)W2;}Ze Zg<Z7>>X6;Kc>PREF,J6;Vi res Yj,T8 Yj,Xc Ca,Q8,bPrice,Td;Vk Ww;Vi tax Ca,toll;Ze ll prof Ca;Vk lowP Yj,highP Yj;Yc slotPrices(){Ye Z9 l=0,n=0;ll a Yj Yy Z5 v++H6 u!=v Y5 isAnc(Jl||Ve<=Qq)++l;Yx!isAnc(v,u)&&Vu<Qo)a[n++]=Kp*L6[u]-O[u]*Vv;}sort(a,a+n);ll*p=prof[u];p[l]=0;Ym<n;++k)p[l+W5=p[l+k]+a[k]Xa x=lowP[u]=Xg l,Qq),y=highP[u]=Yz l+n,Qo);ll Br=*min_element(p+x,p+y+1)Yy k=x;k<=y;k++)Ko-=Br;}Yd Vw v++Z9 l=Xg lowP[u],lowP[v]-1),r=Yz highP[u],highP[v]-1)Zq l>r){Tv=1e5;Zf}Z3 f=Vn k){Zd prof[u][k]+prof[v][W5;};Y8 l<r Z9 m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Y0 r=m;}Tv=Xm*f(l);}B6 K9(Za t){Q8=.72;bPrice=.55;Td=.48;Ww=4;Yo++u)Ke)Xc[Wi=Bn(Jl?sv(Jl*t-Tx(Jl-toll*Tv:-1e9;Zb Jq=0;Jq<Ww;++Jq){U4 Qh Z1=-1e6,Xw=Z1;Xs<N;++j Qh q=Jq%2?Xc[j][i]-res[j]:Xc[L1-T8[j]Zq q>Z1)Xw=Z1,Z1=q;Yx q>Xw)Xw=q;Vg Xw<-10)Xw=Z1<-10?0:Z1;Za&x=Jq%2?T8[i]:res[i];x=.55*x+.45*(bPrice*Xw+(1-bPrice)*Z1);}}B6 alternatives(Yt){Zb Jq=0;Jq<2;++Jq){U4 Qh Z1=-1e6;Xs<N;++j Y5 Yg[Jq%2?i:j]==1+Yg[Jq%2?j:i]Ui q=Jq%2?Xc[j][i]-res[j]:Xc[L1-T8[j];Z1=Xg q,Z1);Vg Z1<-10 Ui&x=Jq%2?T8[i]:res[i];x=(x+Z1)*.5;}}B6 U0{X6.W3,{})Ug++a Lc&Ql=X6[a]Yy Hx<N;++b)if(Bn(Qr)Ql.Zm b)Xa Y1=Yz 24,Zc(Ql Yi));partial_sort(Ql.Yk,Ql.Yk+Y1,Ql.Qp,Vn x,Zc y){Zd Xc[a][x]-Q8*T8[x]>Xc[a][y]-Q8*T8[y];});Ql
.U6(Y1);}PREF.assign(Zr)N*24,0);J6.W3,0)Ug++a){J6[a]=Wq X6[a]Yi;Bs(X6[a].Yk,X6[a].Qp,PREF.Yk+Zr)a*24);}}Yq LinkHistory{Zc Y4 Yj[16]Xa Y1=0,slot=0;Yr save(Yt){U4)Y4[Uw]][slot]=Uv(Bb);slot=(slot+1)&15;Y1=Yz Y1+1,16);}};Ze LinkHistory Xj;Vk V8 Yj,Up Yj;Vk trust Yj,active Yj,na;Vk rare,activeP;Vi conf,Q9;Yc updateCoalitions(Yt,X8 Y5 N<4)Zd;Vi ev Yj,tmp Yj;Ya+1<N;++i Z9 a=Uw],b=Uw+1];ev[i]=sv(Qr*Yh V6(Qr Xa freq=0;Xs<Jj;j++)freq+=Xj.Y4[a][j]==b;trust[a]=freq;ev[i]+=conf*(Kk+40*Yh)*freq/16.;tmp[i]=ev[i];}na=0;trust[Z4.Hn]=0;Xs<N;j++H6 trust[j]<rare)active[na++]=j;Zc qidx=((Ho)*58)/100;J7(tmp,tmp+qidx,tmp+(Ho))Vj thr=tmp[qidx]Xa Xy=0;U4 Y5 Bb==N||ev[i]<thr||i-Xy+1>=16||!Zu(16)){V9=Xy;k<=i;++k){V8[X2]=i-k+1;Up[X2]=k-Xy+1;}Xy=Bb;}}}Vk BADA Yj,Wx=0;Vi BESTV Yj;Yc refreshBad(Yt){Ze pair<Za,Zc>Wl Yj;Zc n=0;Ym+1<Ht Z9 a=X2,b=Z4[W5 Vj v=sv(Qr*Yh V6(Qr;Wl[n++]={v-Xg v,BESTV[a])-Td*T8[b],a};}Wx=Xg 1,Yz n,N/10));J7(Wl,Wl+Wx-1,Wl+n);Ya<Wx;++i)BADA[i]=Wl[i].Xw;}Kd propose(Yt,X8,Uh&m,Z0 Zt=0){Zv r0=Va;Zj b0=Ky(r0 W2,b1=Ky r0;if(N>=5&&b0<(Zt?3650722201u:2018634629u)Z9 x=Wq(((Zv)b1*Ky N)W2,y;{V4 xb=Yg[BADA[((b1 Lb)*Ky Wx)Lb]],msk=-Wq((Wx!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}V4 px=Z4[x];Zh Zj cs=Yz Zt?Zt:24u,Ky J6[px]);Zv r1=Va Xa prefDir=0;if(Zt&&Jj>=4&&(r1 W2<1073741824u Jx=Xj.Y4[px][Zu(Jj)Le y=Vx;}Yx!cs||Ky(r1 W2<687194767u)y=Wq(((Zv)Ky r1*Ky N)W2;Y0{Zj k1=1u+Ky(((Zv)Ky r1*cs)W2 Xa entry=PREF[Zr)px*24+Zu(Wq k1)];y=Yg[entry&0xFFFF];prefDir=entry Lb;Vg Kr Zv r2=Va Xa glim=(Zt||Ky(r2 W2<2576980378u)?Yz 6,N):N;Zc T9=1+Wq(((Zv)Ky r2*Ky glim)W2;Zh Ys lt=x<y;Ys sd=(r2&1ULL)!=0;if(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zq Zt&&((r2>>42)&7ULL)<3ULL Z9 clen=sd?V8[Z4[y]]:Up[px];T9=clen Wp a1=sd?x+1:Tq,x-T9+1),b1p=sd?y:x+1,c1=sd?Yz Ho,y+T9-1):y-1;Zc b2=sd?Yz x,y+T9):Xg y+1,x-T9+1);Xx=0;Ud=lt?a1:y;Q2=lt?b1p:b2;Ub=lt?c1:x;Ws;Yp}if(N>=3&&b1<1073741824u Z9 p1=Zu(N),d=1+pickDist(Vb),p2=p1+d;if(p2>=N)Yb Xx=1;Ud=p1;Ub=p2;Q2=-1;deltaSwap(W6;Yp}Zj rl=Ky(Va W2 Xa Wu=1+(rl>=2362232013u)+(rl>=3435973837u)Zq rl>=3951369912u)Wu=4+Zu(5)Xa d=pickDist(Vb),i=Zu(N);Zh Ys fw=(Va&1ULL)!=0;Xx=0;Ud=fw?i:i-d;Q2=fw?i+Wu:i;Ub=fw?i+Wu+d-1:i+Wu-1;if(Ud<0||Q2<=Ud||Ub<Q2||Ub>=N)Yb Ws;Yp}Wo four(Yt,X8,Uh&m,Zc Yw,Zc bias){Zv r=Va Xa x=Zu(N),y Zq(r&7)<2&&Wx)x=Yg[BADA[Zu(Wx)]]Xa u=Z4[x]Zq(r&24)&&J6[u])y=Yg[PREF[24*u+Zu(1+Zu(Yz 12,J6[u])))]Vo];Yx(r&32)&&Jj>=4 Jx=K2 Zu(Jj)Le y=Vx Tt y=Zu(N)Zq Kr Zc a=Yz x+1,y),c=Xg x+1,y)Xa p=1+Zu(Yw),q=1+Zu(Yw)Zq(r&192)La)p=V8[Z4[y]],q=Up[u]Zq((r>>12)&15)<(Z0)bias)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q Tt b=a+p,d=c+q;if(a<0||b>=c||d>N)Yb Xx=2;T2=b;Ub=d-1;m.j=c;Z3 cross=L2 Z9 x=Uv(i-1),y=Uv(j-1),v=Uv(i),w=Uv(j);Zj l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);Bj l&Vf+(h&Vf);H3+(h Vr);};cross(a,c);cross(b,d);Kn=(Yn[d]Ba[b])*(Yu[c]B9[a])-(Yu[d]B9[b])*(Yn[c]Ba[a]);Yp}Wo fourPrec(Zh J4;Wr)B8:K4[X2]H6 Vx>=b&&Vx<d)Yb V9=c;k<d;k++)B8:V7[X2]H6 Vx>=b&&Vx<c)Yb Yp}Wo fourFeas(Zh J4;Wr)if(k+d-b>hi[X2])Yb V9=c;k<d;k++H6 k+a-c<lo[X2]K0 step=d-c-(b-a)Zq step)V9=b;k<c;k++H6 k+step<lo[X2]||k+step>hi[X2])Yb Zd fourPrec(W6;B6 fourApply(J4;Zc temp Yj;Z3 p=Jy;Bs(p+a,p+b,temp);Bs(p+c,p+d,Hy)Q1+a+(d-c),p+b,(c-b)*Y9);Bs(temp,Hy,p+d-(b-a));Bs(Hy,Hy+(d-c),p+a);s.Qa(a,d-1);}Wo Ja(Zh Yf){Zd Xx==2?fourFeas(W6:Xx==0?feasibleBlock(W6:Tc(W6;}Z6 Yr applyMove(Yf Y5 Xx==2)fourApply(W6;Yx Xx==0)applyBlock(W6;Y0 applySwap(W6;s.W8;}Lq deltaF(Zh Yf,Zc phase,Za Zy=V2 Y5 phase==0)Zd-B7)Kn*Xm;X9 v=dlogqFast(s
.G,Yh,B7)Jg*0.001)-Zy*B7)Kn*Xm-B7)Ji*2e-6;Zd(Ld+Kn>B&&Kn>0)?-Z8:v;}Vi estimateT0(Yt,X8,Zc phase Qh sum=0;Zc cnt Q3 it=0;it<4000&&cnt<600;it++){H0,phase)Zq d<0&&isfinite(d)){sum+=-d;cnt++;}}Zd cnt?(sum/cnt)/0.9:1e-6;}Ze Zp Kl;Vi U8=-Z8;Yc Yv(Yt Y5 Ld>B)Zd;Za f=s.F(H5 f>U8){U8=f;Kl=s;}B6 budgetPhase(Zk,X8,Hl){Zp Bt=s;Za T0=estimateT0(s,Vb,0),T=T0,U9=V2/T,Xy=Zo Zi long it=0;Ld>B;it++Y5(it&255)La Qh t=Zo L4/Xg 1e-9,Zz-Xy);T=T0*pow(1e-4,Um);U9=V2/T;}H0,0)Zq d<0&&Qi>=fastAccept(d*U9)Tz!Ja(W6)Zf Vp Zq Ld<Bt.Xb)Bt=s;}s=Lt(Bt);}Yq Zn{Ze Ua X7=1000000;Ys Wa=Zs Zc Vc=0,Y6 Yj={},D Yj,Wb Yj;alignas(32)X4 LOK[528],HIK[528],Xc[528];Yr adjust(Yt){Ym<Ht Z9&w=Wb[X2];w=V0 w+(D[k]?2:-1),4,20);}W1 s);Ym<Ht)Y6[W5=Y6[k]+D[k];Vc=Y6[N];}Vk Xd(Zc v,Zc k){Zd Xg{0,Vu-k,k-Ve});}Yr refresh(Yt,Zc k Jx=X2;LOK[k]=Vu-k;HIK[k]=k-Ve;Xc[k]=Wb[v];D[k]=Xc[k]*Xd(v,k);}Yr W1 Yt){Ym<Ht)Lu,k)Wp Vt(Zh Uh&m)Kf Vc?Y6[Tu]-Y6[Ud]:0;}Hp Reject>Ys run(Zc Jb,Zc to,Zc sh,Zc&Xp,Reject&Wc)Zh{Zb j0=Jb;j0<=to;j0+=16 Z9 mx=0,sum=0;if(j0+15<=to){Zb j=j0;j<j0+16;j++T5,w);sum+=w*Xc[j];}}Y0{Zb j=j0;j<=to;j++T5,w);sum+=w*Xc[j];}Vg mx>8)Yb Xp+=sum;if(Wc(Xp))Yb}Yp}Hp Reject>Zc Vl(Zh Yf,Zc Te,Reject Wc)Zh{if(Wa)Zd 0;V4 a=Ud,b=Q2,c=Ub;if(Xx==2 Z9 j=m.j,d=c+1,z=-Te Zq!run(a,b-1,d-b,z,Wc)||!run(j,c,a-j,z,Wc)||!run(b,j-1,d-j-b+a,z,Wc))Zd X7;Zd z;Vg Xx Z9 Uc[c],u=Xd(x,c),v=Xd(y,a)Zq Xg Jl>8)Zd X7;Zd Xc[a]*u+Xc[c]*v-D[a]-D[c]Wp Xp=-Te;if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)Zd X7 Zq!run(a,b-1,c-b+1,Xp,Wc)||!run(b,c,a-b,Xp,Wc))Zd X7;Zd Xp;}Yr Tf(Zh Yf,Zc Xp Y5 Wa)Zd;V4 was=Vc;Vc+=Xp;V4 a=Ud,c=Ub;if(Xx==1){Lu,a);Lu,c)Tt V9=a;k<=c;++k)Lu,k)Zq Vc){V9=was?a:0;k<=(was?c:Ho);++k)Y6[W5=Y6[k]+D[k]Zq was&&Xp)V9=c+2;k<=N;k++)Y6[k]+=Xp;}}};Vi rent;Ze X9 blend=0.253,alive=1.29,valuePrice=1.16;Ze X9 drop=2.4;Yc rerank(Yt,Zc u Z9 i=Kq,Y1=Ts r=1./(Uu)Vj Wl[24],Vh=0.002+100.0*Yh;Zc*Ql=PREF.data()+24*u;B8:X6[u]Z9 j=Vx,p=Uv(j-1)Vj join=sv(Jl*Yh V6(Jl,lost=sv(p,v)*Yh V6(p,v)Xa dv=W4(v,i+(i<j)),du=W4(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yn[j]Ba[Bb],pm=Yu[j]B9[Bb];dCv=Kp*pm-Vv*om;dCu=om*L6[u]-pm*O[u]Tt{ll om1=Yn[Bb]Ba[j+1],pm1=Yu[Bb]B9[j+1],om2=Yn[i]Ba[j],pm2=Yu[i]B9[j];dCv=om1*Vv-pm1*Kp;dCu=O[u]*pm2-L6[u]*om2;}Za penV=Vh*Yz 0.5,0.06*dv)+V0 0.65*Za(dCv)*Xm,-0.5*Vh,2.0*Vh)Vj penU=Vh*Yz 0.5,0.06*du)+V0 0.65*Za(dCu)*Xm,-0.5*Vh,2.0*Vh)Xa entry=((penV<=penU?2:1)<<16)|v;Za forgone=p<0?0:lost-res[p]Vj Xo=join-rent*Tv-Td*forgone-(1-Td)*T8[v]*Q8-Yz penV,penU)-Vh*(0.25*abs(i-j)/N)Zq p>=0)Xo-=Q9*Vh*(trust[p]/16.0)Zq v==X6[u].Xz())Xo+=.35*Vh;Za z=join*r,reg=z-(T8[v]+res[u])*r,di=abs(Bb-j),fee=r*Tv Vj pu=dCu*(r*Xm),pv=dCv*(r*Xm)Vj Ll=V0 Yz pu+.1*du,pv+.1*dv),-1.,3.)Vj Qu=.29*Yz 8.,.2*Yz du,dv))-.74*Yz 1.,.2*du)-.54*Yz 1.,.2*dv)Vj Lm=1.9*z+3.02*reg-1.16*Xg 0.,reg)-1.18*forgone*r-1.37*Yz 1.,fee);Lm+=Qu-.4*Yz 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X6[u].Xz());Lm-=alive*(p>=0?trust[p]/16.:0.);Lm-=valuePrice*(.39*V0 pu,-1.,3.)+.25*V0 pv,-1.,3.)-.24*V0 Yz pu,pv),-1.,2.)+.71*Ll+.51*V0 Ll,0.,2.));Xo=(1.-blend)*Xo*(r*4.9)+blend*Lm-drop*(Bb==j)Xa k=Y1++;Y8 k&&Wl[k-1]<Xo){Wl[k]=Wl[k-1];Ql[k]=Ql[k-1];--k;}Wl[k]=Xo;Ql[k]=entry;}}Vi initialExtraPrice(Yt Qh sum=Bl;Ke)sum+=abs(Za(Kp)*Yu[N]-Za(Vv)*Yn[N])*Xm;Zd V0 0.003*N/(sum+0.1),0.45,4.0);}Vk tableQ Yj[32],slotsQ[25][32];Ze Zj Zl Ca;Yc fillQ(Zc u,Z0 sh Z9 cs=Yz sh,(Z0)J6[u]);Ya<32;++i Z9 h=slotsQ[cs][i];Lx[i]=cs?PREF[u*24+h]:u;}B6 initQ(Z0 sh){Ya<=N;i++)Zl[i][N]=Zl[N][i]=0;V9=1;k<=24;++k Qh prob=0,g=0;Zc j Q3 i=1;i<=
k;++i)g+=V2/i;Ya<k;++i){prob+=g/k;g-=V2/(Bb);Y8 j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Yo++u){fillQ(u,sh)Jk)Zl[Wi=(sr(Jl&Vf+((sr(Jl Vr<<19);}}Vk oldP=2,GAP=6,coalP=3;Wo quick(Yt,X8,Uh&m){Zv r=Va Xa u=Jh Zv(Zj(r))*N)W2 Zq Zc(r>>Kj(r Lb Vo)*na)Lb];Yx(r&3)La&&Wx)u=BADA[((r Lb Vo)*Wx)Lb]Xa x=Kq,e=Lx[(r>>35)&31]Xa v=e Vo;if(Jh r>>47)&7)<oldP&&Jj>=4){v=K2((r>>56)*Jj)>>8 Le e=v Wp y=Vx Zq Kr Ys X5=x<y;Ys X1=((e Lb)&&((r>>40)&3))?Ys(e Vr:Ys(r>>42&1)Xa T9=1+Jh(r>>50 Vo)*GAP)>>14)Zq Jh r>>43)&7)<coalP)T9=X1?V8[v]:Up[u];{if(X5&&(X1?(x+1<Vu-8||x+1>Ve+8):(y-1<Qq-8||y-1>Qo+8)))Yb}Zc z=X1?y+T9:x+1-T9;Zc a=Ud=X5?Yz x+1,Tq,z)):y;Zc b=Q2=X5?(X1?y:x+1):Yz x,Xg y+1,z)H5!X5 Z9 l=Xg y+1,x+y-7-Ve),h=Yz x,x+y+8-Qq)Zq l>h)Yb b=Q2=V0 b,l,h)Wp c=X5?Xg y,Yz N,z)):x+1;Ub=c-1;Zc i=a?Z4[a-1]:N,j=Z4[b-1],k=Z4[c-1],A=Z4[a],D=Z4[b],C=c==N?N:Z4[c];Zj g=Zl[i][D]+Zl[j][C]+Zl[k][A],h=Zl[i][A]+Zl[j][D]+Zl[k][C];Jg=Zc(g&Xl-Zc(h&Xl;Ji=Zc(g Jo-Zc(h Jo;Kn=(Yn[c]Ba[b])*(Uy)-(Yu[c]B9[b])*(Ut);Yp}Vk crossed Yj[6],xc Yj,scan;Vi term,Jr;Ze X4 Ln Ca;Z6 Zc Bu(Yt,Zc a,Zc c Qz=Z4[a-1],v=Z4[c-1],Uc[c];Zd Ln[u][y]+Ln[v][x]-Ln[u][x]-Ln[v][y];B6 pairCuts(Yt,Zc u Z9 a=Kq+1,n=0,k[6]Zq a<N)Zb z=0;z<J6[u];z++Z9 b=Yg[PREF[24*u+z]Vo]Xa d=abs(b-a)Zq!b||d<2 Xv v=Z4[b-1],Uc[b]Xa A=W4(x,b)+W4(y,a)Xa B=W4(u,b-1)+W4(v,a-1)Xa g=Bu(s,Qr-Zc(term*28000*B7(d)/N+.16*Yz 9,Yz A,B)))H5 n>=6&&g<=k[5]Xv t=Yz n,5);Y8 t&&k[t-1]<g)k[t]=k[t-1],Hu[t]=Hu[t-1],--t;k[t]=g;Hu[t]=y;n=Yz 6,n+1);}xc[u]=n;}Wo braid(Lf,Zc Yw,Zc bias Qz=U1(N),x=Kq+1 Zq!xc[u]||x>=N K0 y=Yg[Hu[U1(1+U1(xc[u]))]]Zq x>y)Qm(x,y)Zq!x||x+1>=y K0 a=0,b=0,c=0,d=Ts Z1=-1e99;Xs<scan;j++){Zv w=Kg Xa i=1+Jh(w W2*Yw)W2 Xa k=(w&15)<(Z0)bias?i:1+Jh(w>>8 Vo)*Yw)Lb)Xa A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zq!A||A<0||B>=C||D>=N Xv f=w&16?Bu(s,A,C):Bu(s,B,D);ll Xb=(Yn[D]Ba[B])*(Yu[C]B9[A])-(Yu[D]B9[B])*(Yn[C]Ba[A])Vj q=f-Xb*Jr;if(q>Z1)Z1=q,a=A,b=B,c=C,d=D,Kn=Xb;Vg!a)Yb Xx=2;T2=b;Ub=d-1;m.j=c;Z3 add=L2 Z9 x=Uw-1],y=Z4[j-1],v=Uw],w=Z4[j];Zj l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);Bj l&Vf+(h&Vf);H3+(h Vr);};add(a,c);add(b,d);Yp}Vi coins[4096];Vk multiK,nShift;Wo fan(Lf,Za U9,Za Zy,Za slack,Za&Wm){Zv a=Kg,b=Kg Xa u=Jh Zv(Zj(a))*N)W2 Zq Zc(a>>Kj(a Lb Vo)*na)Lb];Yx!(a&3)&&Wx)u=BADA[((a Lb Vo)*Wx)Lb]Xa i=Kq+1,e=Lx[a>>35&31],v=e Vo;if(Zc(a>>46&7)<oldP&&Jj>=4){v=K2(a>>56)*Jj>>8 Le e=v Wp j=Vx Zq i==j||i-1==j)Yb Ys X1=e Lb&&(a>>40&3)?Ys(e Vr:Ys(a>>42&1)Zq i<j&&(X1?W4(v,i)>8:W4(u,j-1)>8)K0 x=i==N?N:Uw],y=!j?N:Z4[j-1];ll q=Yn[j]Ba[i],p=Yu[j]B9[i]Vj P=Xm*Zy*p,Q=Xm*Zy*q;Zc T9=Zc(a>>43&7)<coalP?(X1?V8[v]:Up[u]):1+Jh(a>>50)*nShift)>>14)Xa mn=i<j?(X1?j+1:0):j+1,mx=i<j?(X1?N:i-1):i-1;if(i>j){mn=Xg mn,i+j-8-Ve);mx=Yz mx,i+j+7-Qq);}Yx X1)mx=Yz mx,j+8+Yz hi[x]-i,hi[y]-j+1));Y0 mn=Xg mn,i-8+Xg lo[x]-i,lo[y]-j+1)H5 mn>mx K0 k=V0 X1?j+T9:i-T9,mn,mx);Zj l=Zl[Wi,h=Zl[u][x]+Zl[y][v];X9 Vh=Yh*Kk;Za th=1/U9,Z1=0;Zc kept=-1;Zb t=0;t<multiK;t++Z9 w=k+(X1?t:-t)Zq w>mx||w<mn)w=X1?mn+t-1:mx-t+1;if(w<mn||w>mx)Xh Zc o=w?Z4[w-1]:N,d=w<N?Z4[w]:N;Zj ge=l+Zl[y][d]+Zl[o][x],Te=h+Zl[o][d]Xa dg=Zc(ge&Xl-Zc(Te&Xl,dr=Zc(ge Jo-Zc(Te Jo Vj Js=coins[b&4095]*th;Za z=slack+dg*Vh-dr*2e-6-(Yn[w]Ba Ly*P+(Yu[w]B9 Ly*Q+Js;if(z>Z1){Z1=z;Wm=Js;kept=w;Jg=dg;Ji=dr;Xh}b>>=12;Vg kept<0)Yb k=kept;Ud=Yz{i,j,k});Ub=Xg{i,j,k})-1;Q2=i+j+k-Ud-Ub-1;Kn=(Yn[k]Ba Ly*p-(Yu[k]B9 Ly*q;Yp}Vk maxBlock,extendC;Kd lift(Yf,Zn&w,Za Js,Us,RNG&r Xi=Tu;Ys Xf=b-a<c-b;if(Yz b-a,c-b)>4||c-a<3)Yb Zv keep[8]={};Z3&Ql=Xf?L8:L7;Z3 add=Vn v Lc*p=&Ql[Lj*
v]Yy z=0;z<Lj;z++)keep[z]|=p[z];}Xa l=Xf?b:a,h=Xf?c:b;V9=Xf?a:b;k<(Xf?b:c);k++)add(X2)Xa p Yj,t Yj,n=0,f=0;Ys spread=extendC&&U1(16)<extendC;Zc Qn=-1;Zb d=0;d<h-l;d++Z9 k=Xf?l+d:h-d-1,x=X2;Ys force=keep[x>>6]>>(x&63)&1 Zq!force&&spread&&k==Qn){force=Hk add(x);Vg force Y5 n>=maxBlock)Yb t[n++]=x;if(spread&&((Xf?V8[x]:Up[x])>1))Qn=k+(Xf?1:-1)Tt p[a+f++]=x;Vg!n||!f)Yb if(Xf){Bs(Lv+a,Lv+b,p+a+f);Bs(t,t+n,p+c-n)Tt{Tg(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Bs(Lv+b,Lv+c,p+a+n)Wp dg=0,de=0,Vl=-w.Vt(m),u=Uv(a-1),v=u;ll po=Yn[a],dc Q3 i=a;i<=c;i++Z9 x=i==c?Uv(c):p[i],y=Uv(i);Zj j=sr(u,x),k=sr(v,y);dg+=Zc(j&Vf-Zc(k&Vf;de+=Zc(j Vr-Zc(k Vr;u=x;v=y;if(i==c)Xh Zc d=W4(x,i)Zq d>8)Yb Vl+=d*w.Wb[x];dc+=(po-Yn[Yg[x]])*L6[x];po+=O[x];Vg Ld+dc>B||dg*Kk*Yh-de*2e-6-Zy*dc*Xm+Js<=Zx*Vl)Yb Bs(p+a,p+c,Lv+a);s.Qa(a,c-1);Ld+=dc;s.Gi+=dg;s.Ei+=de;s.syncGE();w.Tf(s,m,Vl);Yp}Vi Bv[65536],therm,baseNoise;Vk lenG,keepG;Kd heatBath(Lf,Za U9,Us,Za&Wm Z9 a=(Wx&&U1(4)La)?(Yg[Bf]+1)%N:U1(N)Xa Wu=Yz N-a,U1(16)<keepG?V8[Z4[a]]:1+U1(lenG))Xa b=a+Wu,Uc[b-1],lo0=0,hi0=N-Wu;Zb i=a;i<b;i++Qz=Uw];lo0=Xg lo0,Qq-i+a);hi0=Yz hi0,Qo-i+a)Yy v:V7[u]H6 Vx<a)lo0=Xg lo0,Vx+1)Yy U3)if(Vx>=b)hi0=Yz hi0,Vx-Wu);Vg lo0>hi0 K0 l=Uv(a-1),h=Uv(b);Z3 Xo=L2){Zj z=sr(i,j);Zd Zc(z&Vf*Yh*Kk-Zc(z Vr*2.e-6;}Vj Q8=Zy*Xm*(Uy),beta0=Zy*Xm*(Ut)Vj c0=Xo(l,x)+Xo(y,h)-Xo(l,h)-Q8*Yn[a]+beta0*Yu[a];Z0 Vq=Kg Vo;Za T=therm/U9,ss=0;Zc Wv=-1;Za Z1=c0+T*baseNoise*Bv[Kg Vo]-Yz 2.e-3,Zx*8)Yy k=lo0;k<=hi0+Wu;k++Y5(k>=a&&k<=b)||(k<a?k:k-Wu)<lo0||(k<a?k:k-Wu)>hi0 Xv i=Uv(k-1),j=Uv(k)Vj z=Xo(i,x)+Xo(y,j)-Xo(i,j)-Q8*Yn[k]+beta0*Yu[k]Vj nx=Bv[(Vq+k)Vo]*T;if(z+nx>Z1)Z1=z+nx,Wv=k,ss=nx;Vg Wv<0)Yb Ud=Yz a,Wv);Ub=Xg b,Wv)-1;Q2=Wv<a?a:b;Ws;Wm=Xg 0.,ss);Yp}Vk invK,invQ Yj[12],nr Yj;Yc Ux{Vw v++Z9 n=Ts Qk[12];Yd{if(Xc[Wi<-1e6 Ui x=Xc[Wi-Q8*res[u]Xa t=Yz 11,n)Zq n==12&&x<=Qk[11])Zf Y8 t&&x>Qk[t-1])Qk[t]=Qk[t-1],T1[t]=T1[t-1],t--;Qk[t]=x;T1[t]=u;n=Yz 12,n+1);}nr[v]=n;}}Vk layers;Vi Th,Lo,recovery;Vi weightR,limitR,pruneR,Bw;Ze array<ll,3>oldKey[24];Vk Qb;Vk tick,Bx;Vi caution;Vk dead Ca;Vk nextK,stepK;Z6 Yr turn(K1,Zh Uh&m,Zc Xp Y5 w.Wa){Vp;Zd Wp*p=Jy+Ud,x=Tw<y){Qs(t,p,Y9*x)Q1,Bg;Qs(p+y,t,Y9*x)Tt{Qs(t,Bg Q1+y,p,Y9*x);Qs(p,t,Y9*y)Wp was=w.Vc;w.Vc+=Xp;Zc Xy=was?w.Y6[Ud]:0;ll o=Yn[Ud],r=Yu[Ud]Yy k=Ud;k<=Ub;k++Jx=X2;Z3&z=data0[v];Vx=k;Yn[W5=o+=z.o;Yu[W5=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Xc[k]=w.Wb[v];w.D[k]=b*Tq,Xg l,h));w.Y6[W5=Xy+=w.D[k];Vg w.Vc Y5!was)fill(w.Y6+1,w.Y6+Ud+1,0)Zq!was)fill(w.Y6+Ub+2,w.Y6+N+1,Xy);Yx Xp)V9=Ub+2;k<=N;k++)w.Y6[k]+=Xp;}s.W8;}Kd Ti;Kd Lp(K1,Zh Uh&m,Za room,Us,Zc Ww Y5 Ww==Qb)Ti=Zs Zc Te=w.Vt(m);oldKey[Ww]={Ld,s.Gi,s.Ei};Z3 no=[]Wq{Yb}Xa v=w.Vl(s,m,Te,no)Zq v==w.X7)Yb turn(s,w,m,v);room-=v*Zx;Zc cuts[3]={Ud,Ud+Tu-Q2,Tu}Xa g=-1;Za low=1e5;V9:cuts)if(k&&k<N Z9 x=Z4[k-1],y=X2 Lg Vj z=(e&Xl*Kk*Yh-.002*((e Jo*Kk)-res[x]-T8[y]Zq z<low)g=k,low=z;Vg g>0 Qz=Z4[g-1],v=Z4[g]Xa limit=Yz J6[u],stepK)Xa n=Yz invK,nr[v])Vj Z1=Ww?-Lo:0.,remain=Ts By=Ww?-Lo-limitR*Bw:0.;Za ceiling=Ww?pruneR*Bw:0.;Uh more,backup;Zc arg1=N,arg2=N;Zh Ys branch=Ww&&!Ti;Za Xw=Z1,Ha=0.;Zc Jt=limit+n;Zc trials=Jt?nextK:0;Zc z0=0,Wu=1;Zc a0=Z4[g-1],b0=Z4[g];Zj Te=Zl[a0][b0]Yy t=0;t<trials;t+=2 Z9 z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;Zc i=g,j=g;if(z<limit)j=Yg[PREF[u*24+z]Vo];Y0 i=Yg[T1[z-limit]]+1;Zc T9=Wu Zq++z0==Jt)z0=0,++Wu;if(i==j||i==j+1 Xv a=Yz i,j),b=Xg i,j)Xa xi=i==g?a0:Uw-1],yi=i==g?b0:i==N?N:Uw],xj=j==g?a0:j
?Z4[j-1]:N,yj=j==g?b0:Z4[j];Zj one=Zl[xi][yj],two=Te+(i==g?Zl[xj][yj]:Zl[xi][yi]);ll po=Yn[i],pp=Yu[i],O2=Yn[j]-po,P2=Yu[j]-pp;Zc k0=i>j?Xg a+1,b-T9):Tq,a-T9),k1=i>j?Yz b-1,a+T9):Yz N,b+T9)Yy X1=0;X1<2;X1++Z9 k=X1?k1:k0;if(k==a||k==b)Zf Uh h;Zc L=h.a=Yz a,k),D=Xg b,k),C=h.b=a+b+k-L-D;h.c=D-1;if(L==Ud&&D-1==Ub&&C==cuts[1]Tz!w.Wa&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8)Xv xk=k?Z4[k-1]:N,yk=k<N?X2:N;Zj A=one+Zl[xj][yk]+Zl[xk][yi],Z=two+Zl[xk][yk];h.dGi=Zc(A&Xl-Zc(Z&Xl;h.dEi=Zc(A Jo-Zc(Z Jo;h.dC=(Yn[k]-po)*P2-(Yu[k]-pp)*O2;Za rem=room+h.dGi*Kk*Yh-Ku*h.dEi-h.dC*Zy*Xm;Zc d=w.Vt(h)Zq rem+Zx*d<=By Xv p=w.Vl(s,h,d,Vn z){Zd rem<=Zx*z+By;}H5 p==w.X7||rem<=Zx*p+By Ui Qw=room+deltaF(s,h,1,Zy)Vj Hb=Qw-Zx*p;if(Hb<=By)Zf array<ll,3>Wl{Ld+h.dC,s.Gi+h.dGi,s.Ei+h.dEi}Xa ix=Ww;Y8 ix<=Qb&&oldKey[ix]!=Wl)ix++Zq ix<=Qb Tz Hb>0 Y5!Y2,h))Zf turn(s,w,h,p);Yp}{Z3 weak=Vn x,Zc y Y5 x==N||y==N)Zd 0.;Za q=res[x]+T8[y]Lg;Zd q-(e&Xl*Kk*Yh+.002*((e Jo*Kk);}Vj opt=Xg{weak(xi,yj),weak(xj,yk),weak(xk,yi)});Hb+=Yz ceiling,weightR*opt)Zq Hb<=H7 Xv x=Z4[L],y=Z4[D-1]Zq tick-dead[x][y]<Bx)Hb-=caution*Bw;if(Hb<=H7||!Y2,h)Tz Hb>Z1 Y5 branch)backup=more,Xw=Z1,Ha=remain;Z1=Hb;more=h;remain=Qw;arg1=x;arg2=y;}Yx h.a!=more.a||h.b!=more.b||h.c!=more.c){backup=h;Xw=Hb;Ha=Qw;}By=Xg By,H7-ceiling);}}Vg more.b Y5 Lp(s,w,more,remain,Lw,Ww-1))Yp dead[arg1][arg2]=tick;if(backup.b&&!Ti){Ti=Hk if(Lp(s,w,backup,Ha,Lw,Ww-1))Yp}}}Uh inv;inv.a=Ud;inv.c=Ub;inv.b=cuts[1];inv.dC=-Kn;inv.dGi=-Jg;inv.dEi=-Ji;turn(s,w,inv,-v);Yb}Yq Survival{Zc H9=0,n Yj,X0 Yj;Yr Tf(Yt){++H9 Qj Qz=X2,v=Uv(k+1)Zq n[u]&&X0[u]==v)n[u]++;Y0 n[u]=1,X0[u]=v;}}Za strength Y3 Kf n[a]&&X0[a]==b?Yz 1.,Za(n[a])/Xg H9,1)):0.;}}Wd;Yq Trellis{using U64=Zv;Ze Ua M=3841,H=8192,K=12288,J=4096;Yq Arc{J8 v,Qn;};Yq Front{Zc tail,Y4;Za score;};Yq Set{U64 Wl;Zc head;ll We;U64 sig;};Yq Map{Set Wy[M+1]Xa Y1=0;Zc Ql[H]={};X4 Wz[4][J],Y4[4][M+1];Yr W1){Y1=0;memset(Ql,0,sizeof(Ql));memset(Wz,0,sizeof Wz)Wp slot(U64 x){Z0 g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Y8 Ql[g]&&Wy[Ql[g]].Wl!=x)g=(g+1)&(H-1);Zd g Wp add(U64 x,U64 sig=0 Z9&i=Ql[slot(x)]Zq!i){i=++Y1;Wy[i]={x,-1,0,sig}Yy Hx<4;b++Lc&w=Wz[b][(sig>>(b*12))&(J-1)];Y4[b][i]=w;w=i;}}Zd i;}}tables[2];Front line[2][K];Arc choice Yj[K];X4 p[M]Yj;U64 Wl[512],U7[M],tag Yj,Hc[M]Xa n=0;Zc W0=3840;Za Xy=0.283,Y4=Xy;Trellis(){RNG r(93979)Yy z=0;z<512;z++){Wl[z]=(Kg&~511ull)|z;if(z<505)tag[z]=Kg&~(U64(J-1)<<((z&3)*12));}}Yr save(Yt,Za Um Y5 Um<Y4||n>=W0||n>=M-1)Zd;copy_n(Jy,N,p[n++]);Y4+=(.985-Xy)/W0;}Yr solve(Zk,Za Tj,Zc Wf=0,Za Zy=1.){copy_n(Jy,N,p[n])Xa r=n+1-Wf;Wg(U7,r,0);Wg(Hc,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->W1);x->Wy[x->add(0)].head=0;u[0]={N,-1,0}Vj V3=Yh*Kk;Za Z1=Wj;Zc end=-1,idx=-1;Za Wm=0;Z3 w=[&]Y3{Zj h=Zl[a][b];Zd(h&Xl*V3-(h Jo*Ku;}Xa by[M]Qj Y5!(k&3)&&Zo>Tj)Xh y->W1)Yy j=0;j<r;j++Jx=p[j+Wf][k];U7[j]^=Wl[v];Hc[j]^=tag[v];by[j]=y->add(U7[j],Hc[j])Wp q=0;Zc ref=X2,Q9=k?Z4[k-1]:N;Wm+=w(Q9,ref)Ba[k]*L6[ref]*Xm*Zy;Zb h=1;h<=x->Y1;h++){Set&Jb=x->Wy[h]Zq Jb.head<0)Zf Zb Hx<4;b++)Zb t=y->Wz[b][(Jb.sig>>(12*b))&(J-1)];t;t=y->Y4[b][t]){U64 Xp=Jb.Wl^y->Wy[t].Wl;Zc z=Xp&511 Zq(z&3)!=b||z>=N||Xp!=Wl[z]||lo[z]>k||hi[z]<k Ui Qw=-1e30;Zc arg Q3 i=Jb.head;i>=0;i=u[i].Y4 Qh f=u[i].score+w(u[i].tail,z)Zq f>Qw)Qw=f,arg=i;}Qw-=Jb.We*L6[z]*Xm*Zy;Set&to=y->Wy[t];to.We=Jb.We+O[z]Zq q>=K)Zf choice[k][q]={(J8)z,(J8)arg};v[q]={z,to.head,Qw};to.head=q;if(t==by[r-1]Z9 X0=k+1<N?Z4[W5:N;Za f=Qw-Wm+w(z,X0)-w(ref,
X0)Zq f>Z1)Z1=f,end=k,idx=q;}++q;}Vg!q)Xh Qm(Jl;Qm(x,y);Vg end<0)Zd;Z3 ans=Z4;V9=end;k>=0;k--Lc a=choice[k][idx];idx=a.Qn;ans[k]=a.v;Vg X3(ans)&&scoreF(ans)>s.F()+Wj Y5 fullCost(ans)<=B)s.W1 ans),Yl Yx Zy<2.5&&Zo<Tj)solve(s,Tj,Wf,Zy==1.?1.5:2.5);}}};Ze Trellis net;Yq Flow{Zv known Yj[8]={};X4 Qn Yj={},Ll Yj={}Xa periods=Ts turn=1.,nov=1.,response=1.,switched=-1.;Yr observe(Yt,Za Xq Z9 dif=0,add=0,dist=0 Qj Qz=X2,v=k==Ho?N:Z4[W5;Zv&Ql=known[u][v/64],h=Qf(v&63);dif+=v!=Qn[u];add+=!(Ql&h);Ql|=h;dist+=Yz 12,abs(Ll[u]-k));Ll[u]=k;Qn[u]=v;Vg++periods==1)Zd;Za z=dif+.03*N;turn+=.2*B7(dif)/N-turn);nov+=.2*(add/z-nov)Vj movement=V0 dist/(9.*z)-(1.23-.46*Xq),-.55,.55);response=exp(0.5625*movement)Vj detect=nov;if(switched<0&&Xq<Th&&Xq>=.18&&detect<0.07){switched=Xq;Th=Xq;}}}K5;Yq Pivot{Zc mode=1,extent=12,outer=5;Zc every=2048,bias=5;Za heat=.35,Xy=.28;Yq Option{ll Xb;Za Wl;Zc cut,Hb,risk,Xp;};Yq List{Option a[16]Xa n,edge;Yr put(Option q Z9 j=n++;Y8 j&&a[j-1].Wl<q.Wl)a[j]=a[j-1],--j;a[j]=q;}};Yq Pick{Uh m;Zc mid=0,Xp=Ts Xo=0,Wl=0;};Vi jitter(Za amp,Z0 seed,Zc u,W7 amp*Bv[((seed^Z0(u*509+v))*0x9e3779b9u)Lb];}Ys choose(Yt,Zh Zn&w,Zc h,Us,Za Js,Za scatter,Z0 seed,Pick&ans){List X5[41],Xf[41]Xa sizes[2]={};X9 V3=Yh*Kk;Zh Ys clean=Bk+s.G>=1.;V4 f=Z4[h-1],t=Z4[h];Z0 Br=Zl[f][t]Yy X1=0;X1<2;X1++Z9 n=X1?N-h:h;Z3 groups=X1?Xf:X5;Zb Jc=0;Jc<=Yz n-1,extent);Jc++Z9 i=X1?h+Jc:h-Jc;Zc u=X1?Uw]:Uw-1]Zq W4(u,h-1+X1)>8||(!Jc&&mode==2))Zf Z3&q=groups[sizes[X1]];q.n=0;q.edge=u Zq!Jc)q.put({0,0,h,0,0,0});Y0 Zb Wu=1;Wu<=Yz n-Jc,outer);Wu++Z9 c=X1?i+Wu:i-Wu;Uh m;Ud=X1?h:c;Q2=i;Ub=(X1?c:h)-1 Zq!Y2,m))Xh Zc Xp=w.Vl(s,m,w.Vt(m),[]Wq{Yb}H5 Xp==w.X7 Xv p=c?Z4[c-1]:N,d=c<N?Z4[c]:N;Z0 Te=Zl[p][d]+Zl[Uw-1]][Uw]];Z0 Lm=X1?Zl[p][t]+Zl[Uw-1]][d]:Zl[p][Uw]]+Zl[f][d]Xa g=Zc(Lm&Xl-Zc(Te&Xl,r=Zc(Lm Jo-Zc(Te Jo;ll money=(Yn[Tu]Ba Ly*(Yu[i]B9[Ud])-(Yu[Tu]B9 Ly*(Yn[i]Ba[Ud]);q.put({money,g*V3-r*Ku-money*Zy*Xm-Xp*Zx,c,g,r,Xp});Vg q.n)++sizes[X1];}}Zb Uj<sizes[0];a++)Zb Hx<sizes[1];b++Lc&x=X5[a];Z3&y=Xf[b]Xa u=x.edge,v=y.edge Zq(u==f&&v==t)||(mode==3&&u!=f&&v!=t))Zf Z0 e=Zl[Wi Xa g=Zc(e&Xl-Zc(Br&Xl,r=Zc(e Jo-Zc(Br Jo Vj center=g*V3-r*Ku+Js;Za noise=jitter(scatter,seed,Jl Vj Q4-1.e-12;Ya<x.n;i++Lc&l=x.a[i]Zq clean&&l.Wl+y.a[0].Wl<cutoff)Xh Xs<y.n;j++Lc&z=y.a[j]Zq clean&&l.Wl+z.Wl<cutoff)Xh Uh m;Ud=l.cut;Ub=z.cut-1;Q2=Kq+1;m.j=Vx;Jg=g+l.Hb+z.Hb;Ji=r+l.risk+z.risk;Kn=l.Xb+z.Xb;Zc Xp=l.Xp+z.Xp;Za d=Uk,1,Zy)-Zx*Xp;if(d+Js<=0 Ui Vc=d+Js+noise;if(Vc>ans.Wl)ans={m,h,Xp,d,Vc},Q4-1.e-12;}}}Zd ans.mid!=0;B6 apply(K1,Zh Pick&ans Lc&m=ans.m;Zc h=ans.mid;Z3 b=Lv Zq Q2<h)rotate(b+Ud,b+Q2,b+h)Zq m.j>h)rotate(b+h,b+m.j,b+Tu);Bh s.W8;w.Tf(s,m,ans.Xp);}Ys drive(K1,RNG&r,Za U9,Us Z9 h=1+U1(Ho)Zq Wx&&U1(8)<bias)h=Yz Ho,Yg[Bf]+1);Pick a;Z0 seed=Kg Zq!choose(s,w,h,Lw,coins[seed&4095]/U9,heat/U9,seed,a))Yb apply(s,w,a)Zq!w.Vc)Yl Yp}};Yc refreshValues(Yt){Zb Uj<N;++a){BESTV[a]=-1e9;Zb c:X6[a])BESTV[a]=Xg BESTV[a],sv(a,c)*Yh V6(a,c)-Td*T8[c]);}B6 mirror(K1,Z0 Zt){Bm=!Bm;Qm(O,L6);Qm(V7,K4);Qm(L7,L8);Tg(topo.Yk,topo.Qp);Uf Z9 l=lo[i];lo[i]=Ho-hi[i];hi[i]=Ho-l;data0[i]={Zc(O Ly,Lz};Qm(res[i],T8 Ly;xc[i]=0;Xs<i;j++){Qm(SR[i*N+j],SR[j*N+i]);Qm(Ln[L1,Ln[j]Ly;Qm(tax[L1,tax[j]Ly;Qm(Xc[L1,Xc[j]Ly;Qm(dead[L1,dead[j]Ly;}}Zb t=0;t<Jj;t++Z9 a Yj;Wg(a,N,-1);Ye Jx=K2 t]Zq v>=0)a[v]=u;}Yd K2 t]=a[u];}Z3 flip=[&](Zp&x){Tg(x.p.Yk,x.p.Qp);x.Qa(0,Ho);};Qm(V8,Up)Zq Wd.H9){Survival tmp{};tmp.H9=Wd.H9;Wg(tmp.X0,N,-1)Ug a++Z9 b=Wd.X0[a]Zq
b>=0)tmp.X0[b]=a,tmp.n[b]=Wd.n[a];}Wd=tmp;Vg K5.periods Z9 Te Yj;Wg(Te,N,N)Ug a++){Te[K5.Qn[a]]=a;K5.Ll[a]=Ho-K5.Ll[a];}copy_n(Te,N,K5.Qn)Ug a++){K5.known[a][N/64]&=~(Qf(N%64))Yy Hx<a;b++Lc&x=K5.known[a][b/64];Z3&y=K5.known[b][a/64]Zq((x>>(b%64))^(y>>(a%64)))&1)x^=Qf(b%64),y^=Qf(a%64);}}}flip(s);flip(Kl);w.W1 s)Qj)w.Y6[W5=w.Y6[k]+w.D[k];Ya<Hq;i++)Tg(net.p[i],net.p[i]+N)Xa lower Yj,upper Yj;Ye Z9 a=Qq,b=Qo Yy v:V7[u])a=Xg a,Vx+1)Yy U3)b=Yz b,Vx-1);lower[u]=a;upper[u]=b;}X9 local=.47,dis=.65,Xb=.72;Yd Vw v++H6 Xc[Wi>-100. Z9 i=Kq,j=Vx;Z3 penalty=Vn a,Zc k,Zc d Z9 Wv=k-(d<k)Vj charge=Za((Yn[k]Ba[d])*L6[a]-(Yu[k]B9[d])*O[a])*Xm;Zc T9=Tq,Xg lower[a]-Wv,Wv-upper[a]));Zd Xb*V0 charge,-.4*Bw,2.*Bw)+dis*Bw*Yz 1.,.24*T9);}Vj fee=Yz penalty(u,j,i),penalty(v,Bb,j));Xc[Wi=sv(Jl*Yh-Tx(Jl-.075*Tv-local*(fee+Bw*.55*abs(i-j)/N);}Jp;J1;}Ze Ua archEvery=32,archLen=5;Ze constexpr Za archStart=.29,archHeat=1.3;Kd arch(K1,RNG&r,Za U9,Us Qz=U1(N)Zq Wx&&U1(3)La)u=Bf Xa v=Lx[U1(32)]Vo;if(U1(3)La&&nr[u]){v=u;u=T1[U1(Yz nr[v],5))]Wp b=Kq+1,c=Vx Zq b+2>c K0 l=Yz b,1+U1(archLen)),q=Yz N-c,1+U1(archLen)H5 U1(2))l=Up[u]Zq U1(2))q=V8[v]Xa a=b-l,d=c+q;if(a<0||d>N K0 lo0=Xg{b+1,Qq-4,Vu-5}),hi0=Yz{c-1,Qo+6,Ve+5}H5 hi0<lo0)Yb ll L=Ut,R=Yn[d]Ba[c],P=Uy,Q=Yu[d]B9[c]Xa Uc[d-1],i=a?Z4[a-1]:N,j=d==N?N:Z4[d],f=Z4[b],t=Z4[c-1];Z0 add=Zl[i][f]+Zl[t][j]+Zl[Wi;Z0 sub=Zl[i][x]+Zl[u][f]+Zl[t][v]+Zl[y][j]Vj temp=archHeat/U9;Za Z1=0;Pivot::Pick ans;Zb h=lo0;h<=hi0;h++Z9 k=Z4[h-1],z=Z4[h];Z0 A=add+Zl[k][x]+Zl[y][z],B0=sub+Zl[k][z];Uh m;T2=b;m.j=c;Ub=d-1;Jg=Zc(A&Xl-Zc(B0&Xl;Ji=Zc(A Jo-Zc(B0 Jo;Kn=(Yn[h]Ba[b])*P-(Yu[h]B9[b])*L+(Yu[c]B9[h])*R-(Yn[c]Ba[h])*Q;Za Ha=coins[Kg&4095]*temp;Za raw=Jg*Yh*Kk-Ji*2.e-6-Kn*Zy*Xm+Ha;if(raw+Zx*w.Vt(m)<=Z1)Zf Uh p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;Z3 no=[]Wq{Yb}Xa X5=w.Vl(s,p,w.Vt(p),no)Zq X5==w.X7 Xv Xf=w.Vl(s,p2,w.Vt(p2),no)Zq Xf==w.X7 Ui Xp=Uk,1,Zy)+Ha-Zx*(X5+Xf)Zq Xp<=Z1||!Y2,p)||!Y2,p2))Zf Z1=Xp;ans={m,h,X5+Xf,Xp,Xp};Vg!ans.mid)Yb Pivot::apply(s,w,ans)Zq!w.Vc)Yl Yp}Yq Drift{J8 lag[32]Yj;Zc at=Ts ema=-1;Za observe(Yt,Zc n,Za goal,Zc Kt,Za Tk,Za Q8 Z9 different=0,index=at++%n;Uf Qz=Uw],v=Uv(Bb);different+=lag[index][u]!=v;lag[index][u]=v;Vg at<=n)Zd 1.;Za Bz=(different+.05*N)/(Kt+.05*N)Vj ref=(N*(1.-exp(-Tk*8192*n*.46/N))+.05*N)/(goal+.05*N)Vj rel=V0 Bz/ref,.35,2.5)Zq ema<0)ema=rel;ema+=.17*(rel-ema);Zd pow(ema,Q8);}}drift;Yc anneal(Zk,X8,Hl,Za heat=V2,Za mu0=Bl Y5 heat>.5&&N>=50)K9(Vz s.G));X9 curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;V4 mode=1,Yw=4,bias=6;X9 factor=2.09,initprice=0.71,pEnd=0.747;scan=2;term=.6;Za qq=1./Tb;Jr=29000/(qq*100+.002);U4){xc[i]=0;Xs<N;++j)Ln[L1=Zc(Jr*(qq*sv(i,j)-Tx(i,j)));}Jr*=Xm;X9 live=0.874,kept=1.4,rho=.27,K7=.05;Za ema=-1;Zc hist Yj;Uf)hist[Uw]]=Uv(Bb);V4 chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Za&d:Bv Qh u=(Zu(1048576)+.5)/1048576.;d=-log(-log(u));}weightR=.9;limitR=.5;pruneR=.7;Bw=Uu;layers=7;recovery=2.18;nextK=30;stepK=5;Th=.34;X9 grantW=0.76,gateW=1,radiusW=1.5;V4 freq=8;caution=.6;Bx=17;X9 lose=2.52;invK=stepK;if(invK&&N>=50)Ux Vj Xq=0;X9 ramp=lose*1.875,pivot=.018;V4 liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Ya<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP=5;conf=1.5;Q9=.06;rent=.05;Zh Ys adapt=N>=20,Xr=heat>0.5;if(Xr){Jj=Xj.slot=0;Wg(V8,N,1);Wg(Up,N,1);}Za Vh=0.001+38.0*Yz 0.01,Yh)Vj T0=adapt?Vh*(Xr?0.38:0.135):heat*estimateT0(s,Vb,1)Vj Tend
=adapt?Vh*0.055:T0*1e-4;Za U9=V2/T0,adj=Bl;long X0=Ts Xy=Zo,invDur=V2/Xg 1e-9,Zz-Xy);Yl long Uz=0,Vd=0;Zn Qu;Zp peak;Za Hd=-Z8;Zc arcs=0 Zi Zh Z3&Ql:K4)arcs+=Zc(Ql Yi);Zh Z0 Zt=N<50?0u:(4*arcs<N?6:13);V4 fq=15-mode;if(Zt)initQ(Zt);Ys Tl=Hr&&Ld<=B;if(Tl){Wg(Qu.Wb,N,4);Qu.W1 s);Qu.Wa=Hk Yd if(Qq||Qo!=Ho)Qu.Wa=Zs}Za control=V2;Zc Wn=0;X9 extra=(Hr)?initialExtraPrice(s):Bl;Za Zx=Bl,Zy=V2;Z3 Tm=[&](){Tl=false Zq!Hs)Zd;Z3 p=Q6(Z4)Zq X3(p)&&V1<=B)s.W1 p);Y0 s=Kl;Hs=0;Yl}Vj nextMerge=.625;Za reflect=.45;constexpr Za sens=.92,goalTune=1.1,startLag=.28;Ua tau=15;Ze Pivot dual;RNG pivotRng(Vb.s^0xabb195c18ULL)Zi;;Vd++Y5(Vd&255)La Qh t=Zo;tick=1+Bx+Zc(Vd>>10)L4*invDur;Xq=Um;if(Tl&&Um>=reflect&&Um<.956&&!(Vd&16383)){reflect+=.25;mirror(s,Qu,Zt);Hd=-1e20;Z3 invert=[](Z3 Ql Z9 Qn Yj;Wg(Qn,N,-1);Uf)if(Ql[i]>=0)Qn[Ql[i]]=i;copy_n(Qn,N,Ql);};invert(hist);Ym<Yz tau,drift.at);k++)invert(drift.lag[k]);Vg Tl&&Um>=archStart&&!(Vd&(archEvery-1)))Xs<Xg 1,256/archEvery);j++)Uz+=arch(s,Qu,Vb,U9,Lw)Zq Tl&&dual.mode&&Um>=dual.Xy&&Um<.982&&!(Vd&(dual.every-1))&&dual.drive(s,Qu,pivotRng,U9,Lw))++Uz;if(Hr&&Um>=.08+Wd.H9*.15)Wd.Tf(s)Zq Hr&&!(Vd&16383))K5.observe(s,Um)Zq Hr Y5!Hq&&Um>=net.Y4){K9(Yh);Jp;}net.save(s,Um);Vg Hr&&Um>=nextMerge&&Um<.975&&!Ue){nextMerge+=.085;Zp b=Kl;Za f=U8;net.solve(b,Zz,Tq,Hq-960)H5 U8>f+Wj&&U8-s.F()+Zx*Hs>(Zy-1)*(Kl.Xb-Ld)*Xm){s=Kl;if(Tl){Hs=0;Qu.W1 s);}}Vg N>=20&&(Vd&16383)La Y5!Vd||(Vd&Vf==0)J1;Vg Zt Y5(Vd&8191)La)updateCoalitions(s,Vb)Zq Xr&&(Vd&4095)La Qh f=s.F(H5 f>Hd){peak=s;Hd=f;Vg(Vd&Vf==0){Xj.save(peak);Hd=-Z8;}Vg(Vd&511)La Qz=Jh Vd>>8)%N);rerank(s,u);rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,Zt);fillQ((u+1)%N,Zt);Vg Xr)Zy=V2+initprice*extra*Xg Bl,V2-Um/pEnd);Yx mu0>Bl)Zy=V2+mu0*Xg Bl,V2-1.2*Um);Vg Tl Qh u=Um/stopsoft;if(u>=V2)Tm();Y0{if(Vd&&!Hs)++Wn;if(Vd&&(Vd&8191)La){control=V0 control*exp(.10*(CH*.18-Wn/32.0)),.04,4.0);Wn=0 Zq!Qu.Wa&&(Vd Vo)La)Qu.adjust(s);}Zx=Vh*.075*.25*control*pow(2.0/.075,u*u);}Vg adapt&&Vd&&(Vd&8191)La Qh rate=(Uz-X0)/8192.0;Za decay=Zt&&Xr?fade:0.01;Za Tk=factor*(Zt?1.2:V2)*(Xr?0.019:0.003)*pow(decay,Um*(1+curve*(1-Um))*cooldown)Xa changes=0;Uf Z9&h=hist[Uw]],v=Uv(Bb);changes+=h!=v;h=v;}Za goal=N*(1-exp(-kept*Tk*8192/N))Vj Bz=changes/(goal+.02)Zq Hr){Bz*=K5.response;if(Um>=startLag)Bz*=goalTune*drift.observe(s,tau,goal,changes,Tk,sens);Vg ema<0)ema=Bz;ema+=(Bz-ema)*rho;Za step=V0-K7*log(.025+live*ema+(1-live)*rate/(Tk+1e-6)),-.06,.06);adj=V0 adj+step,-1.8,V2);X0=Uz;}U9=V2/(T0*pow(Tend/T0,Um)*exp(adj));}Lo=recovery/U9;Uh m;Za Wm=-1;if(Zt&&Vd%GRate==0 Y5!heatBath(Jz,U9,Zy,Tl?Zx:0,Wm))Zf}Yx Zt&&(Vb.s>>60)<(Z0)mode Y5!((Vb.s&7)?braid(Jz,Yw,bias):four(Jz,Yw,bias)))Zf}Yx Zt&&Jh Vb.s>>60))<mode+fq Y5 Wq(Vb.s>>48&15)<chance Y5!fan(Jz,U9,Lw*Yz 10,Hs),Wm))Zf}Yx!quick(Jz))Zf}Yx!propose(Jz,Zt)Ui d=Uk,1,Zy)Zq Tl Z9 Te=Qu.Vt(m)Vj Js=H4;Z3 rescue=[&]B7 bump Y5 Xx||Xq<pivot)Zd;Za grant=Js*(lose+Xq*Xq*ramp)Zq Xq>=Th+.01&&d+grant<=bump&&Jh Vb.s>>34)&15)<freq Y5 d+grant+radiusW*Bw<=bump)Zd;Z3 loss=[&]Y3{if(a<0||b>=N)Zd 0.;Zc Uc[b]Lg;Zd res[x]+T8[y]-(e&Xl*Kk*Yh+(e Jo*Ku;}Vj opt=Xg{loss(Ud-1,Q2),loss(Ub,Ud),loss(Q2-1,Tu)});grant=gateW*grant+grantW*opt;Vg d+grant>bump&&Y2,m)){Qb=Xq>=Th?layers:0;if(Lp(s,Qu,m,d+Js,Lw,Qb)){++Uz Zq!Hs)Yl}}}Zq d+Js+Zx*Te<=0){rescue(0);Zf}Z3 Wc=Vn x){Zd d+Js<=Zx*x;}Xa Xp=Qu.Vl(s,m,Te,Wc)Zq Xp==Zn::X7||Wc(Xp)Y5!Xx&&Xq>=pivot Z9 z0=Z4[Ud],z1=Z4[Q2]Xa pay=Qu.Wa?0:Qu.Xc[Ud]*Qu.Xd(z0,Ud+Tu
-Q2)+Qu.Xc[Q2]*Qu.Xd(z1,Ud);rescue(Zx*(pay-Te));}Zf Vg!(Xx==2?fourPrec(W6:Xx?K8(W6:Y2,m))Y5!Xx&&Zc(Vb.s>>50&15)<liftR&&lift(s,m,Qu,Js,Lw,Vb)){Uz++Zq!Hs)Yl}Zf Vg!Xx)turn(s,Qu,m,Xp);Y0{Vp;Qu.Tf(s,m,Xp);}}Y0{if(d<0&&d+(H4)<=0 Tz!Ja(W6)Zf Vp;}Uz++Zq!Hs&&(d>0||Tl||Zy!=V2)&&Ld<=B)Yl}Tm();Yl Wx=0;}Ze uint16_t J9 Ca;Vk Vm=0;Yc buildNetEdges(Y5!Hq){Vm=0;Zd;}U4)memset(J9[i],0,sizeof(uint16_t)*N)Yy r=0;r<Hq;++r){Zh X4*Ql=net.p[r];Ym+1<Ht)J9[Ql[k]][Ql[W5]++;}Vm=Hq;}Lq Ka Y3{if(a<0||b<0||a>=N||b>=N||!Vm)Zd Bl;Zd Yz V2,Za(J9[a][b])/Vm);}Yq Band{using U64=Zv;Yq Km{U64 a,b;Km operator&(Km x)Kf{a&x.a,b&x.b};}Km operator|(Km x)Kf{a|x.a,b|x.b};}Yr mark(Zc k){(k<64?a:b)|=Qf(k&63);}Yr del(Zc k){(k<64?a:b)&=~(Qf(k&63))Wp Wz()Kf a?Xn(a):64+Xn(b)Wp pop(Y5 a Z9 i=Xn(a);a&=a-1;Zd i Wp i=Xn(b)+64;b&=b-1;Zd i;}Ys has(Zc k)Kf((k<64?a:b)>>(k&63))&1 Wp Y1()Kf B1(a)+B1(b);}operator Ys()Kf a||b;}};Ze Km Y6(Zc i){Zd{i<64?(Qf i)-1:Hm,i<=64?0ULL:(Qf(i-64))-1};}Ze Ua M=128,H=1<<16,W=1024,K=24;Yq Job{Zc at,to,early,late,Jb,X0,Wu,Zz;ll o,p;Km V7,pref;};Yq Line{Km rem,due;Zc tm,X0;Z0 hash;Za Xo;};Yq Ed{Za raw,f;Z0 code;Zc src;J8 Kb;};Yq Back{J8 father,Kb;}Xa Yw=244,degree=15,Jt=112,cap=6;Za Qc=1.;Za fee=0.188,noise=.044,alpha0=.24,disp=.12;Zc cutbin[W*(K+8)]Vj margin=.11,bins=126;Za noise0[4096]Vj wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Yj={}Xa tries=5,land=2;Za breadth=1.04,capRange=.6,wide=1.4;Hw>select(Yt,X8 Z9 n=Yz{N,126,Jt/2+Zu(Jt)}H5 Qi>=chance Z9 Xy=Zu(N-n+1)Zq Zu(5)La)Xy=Zu(2)?0:N-n;Wg(brk,N,1);Zd{Xy,Xy+n}Wp Y1=Yz land,(n+10)/11)Vj He=Uu,cash Yj,Qw Yj;Zc Kv Yj,center[2]Xa X5=N,Xf Q3 i=1;i<N;i++Z9 a=Uw-1],b=Uw]Vj ev=sv(Qr*Yh-Tx(Qr;cash[i]=(ev-grip*(res[a]+T8[b]))/He+mix*(Vm?Ka(Qr:Wd.strength(Qr);Kv[i-1]=i;}cash[0]=.5;Za g=1.e6;Zc Wz=Zu(N),Xw=Zu(N)Yy r=0;r<tries;r++Z9 i=1+Zu(Ho),a=Uw-1]Xa num=Yz J6[a],14)Zq!num Xv u=X6[a][Zu(num)]Xa j=Kq Zq!j||abs(j-i)<n/6||abs(j-i)>capRange*N Ui b=cash[i]+cash[j]+(res[a]+T8[u]-sv(a,u)*Yh+Tx(a,u))/He;if(b<g)Wz=i,Xw=j,g=b;}center[0]=Wz;center[1]=Xw;Za fuzz=wobble*(.5+Qi)Vj w=wide*Yz N,Xg n,Zc(n*(1+Qi))))Yy i=1;i<N;++i Z9 d=N;Xs<Y1;j++)d=Yz d,abs(i-center[j]))Vj z=(d*Y1-.42*n)/w;Za near=z;Qw[i]=near+breadth*cash[i]-fuzz*Bv[Va Vo];brk[i-1]=0;}J7(Kv,Kv+n-1,Kv+Ho,[&]Y3{Zd Qw[a]<Qw[b];});Ym<n-1;k++Z9 i=Kv[k];X5=Yz i,X5);Xf=Xg i,Xf);brk[i-1]=1;}X5=Tq,X5-1);Xf=Yz N,Xf+1)Zq X5<n/6)X5=0;if(N-Xf<n/6)Xf=N;Zd{X5,Xf}Wp Hf=0,tab[H]={},loc[H],own Yj,Jd[M],Uq;Z0 Wl[M]Vj Xo[M][M],share[M],Q9[M],V3,He;ll po[M],pp[M]Xa pi[M];Job Kb[M];Ed pool[W*(K+8)];Line Xz[W],after[W];Back route[M][W];Band(){RNG gen(212733)Zi Z3&x:Wl)x=gen.Y4();}Za w Y3 Zh{Zj e=Zl[a][b];Zd(e&Xl*V3-(e Jo*Ku;}Yr prepare(Yt,X8,Zc l,Zc r,Ys T7){He=Uu;V3=Yh*Kk;Zc m=0;Wg(own,N,-1)Yy i=l;i<r;Z9 j=Bb;Y8 j<r&&!brk[j-1])++j;Job&z=Kb[m++];z.at=i;z.to=j;i=j;}Uq=m;if(T7)Tg(Kb,Kb+m);po[0]=pp[0]=pi[0]=0;Ya<m;i++Lc&z=Kb[i]Xa a=z.at,b=z.to;Zc low=0,Hd=N;Wr Qz=X2;own[u]=i;low=Xg low,Qq-k+a);Hd=Yz Hd,Qo-k+a);}z.Wu=b-a;z.early=T7?r-Hd-z.Wu:low-l;z.late=T7?r-low-z.Wu:Hd-l;z.o=Ut;z.p=Uy Zq T7)Qm(z.o,z.p);z.Jb=Z4[T7?b-1:a];z.X0=Z4[T7?a:b-1];po[Bb]=po[i]+z.o;pp[Bb]=pp[i]+z.p;pi[Bb]=pi[i]+z.Wu;Jd[i]=i;}sort(Jd,Jd+m,L2){Zd Kb[i].late<Kb[j].late;});Ya<m;i++)Kb[Jd[i]].Zz=i;Zc Vt=l?Z4[l-1]:N,Y4=r<N?Z4[r]:N;Kb[m].X0=T7?Y4:Vt;Kb[m].Jb=T7?Vt:Y4;Z3 arc=[&]Y3{Zd T7?w(b,a):w(Qr;}Yy Uj<=m;a++Qz=Kb[a].X0,b=a==m?0:a+1,v=Kb[b].Jb;Za z=arc(Jl;Q9[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(T7?T8[u]-res[v]:res[u]-T8[v]
))+alpha0*(T7?T8[u]:res[u]));}Ya<=m;i++){Job&d=Kb[i];d.pref={};d.V7={}Zq i<m)V9=d.at;k<d.to;k++Jx=X2 Yy a:(T7?K4[v]:Vy)H6 own[a]>=0&&own[a]!=i)d.V7.mark(own[a]);}Za Qk[K]Xa nn=0,ind[K]Xa k=i==m?0:Bb;Xs<=m;j++Qh Vl=arc(d.X0,Kb[j].Jb)-Q9[j]+share[j?j-1:m]-share[i];Xo[L1=Vl/He;if(Vm&&j!=m&&j!=i&&j!=k Qh ns=T7?Ka(Kb[j].Jb,d.X0):Ka(d.X0,Kb[j].Jb)Zq ns>0.01)Vl+=0.12*He*ns;Vg j==m||j==i||j==k Ui z=Vl-disp*He*(.014*abs(pi[k]-pi[j])+.2*Yz 4,Xg{0,Kb[j].early-pi[k],pi[k]-Kb[j].late}))H5 nn==degree&&Qk[nn-1]>=z Xv t=Yz nn,degree-1);Y8 t&&Qk[t-1]<z)Qk[t]=Qk[t-1],ind[t]=ind[t-1],--t;Qk[t]=z;ind[t]=j;nn=Yz nn+1,degree);}Xs<nn;j++)d.pref.mark(ind[j]);}}Yr scan(Zk,X8,Zc l,Zc r,Ys T7,Za Tj){prepare(s,Vb,l,r,T7)Xa m=Uq;Line*x=Xz,*y=after;x[0]={Y6(m),Y6(m),0,m,0,0}Xa n=1,Z1=-1,ix=Ts Hd=1.e-12,low=-1.;Zc owner=0,id0=-1;Za ev=fee*He*(.4+1.2*Qi),eta=noise*He*1.7*Qi Vj inv=Qc*Xm/He;ev/=He;eta/=He;Ya<4096;i++)noise0[i]=eta*Bv[Va Vo];Ym<m&&n;k++Y5!(k&3)&&Zo>Tj)Xh Zc num=0;Hf++Xa counts[256]={}Vj floor=low-margin;Km suffix={~Y6(k+1).a&Y6(m).a,~Y6(k+1).b&Y6(m).b}Yy j=0;j<n;j++Lc&t=x[j];Km a=t.rem;Zc w=Jd[t.due.Wz()],expires=Kb[w].late,at=t.tm;if(expires<at Xv v=t.X0;Km heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Xa gaps=heads.Y1();Km Kw=(heads|Kb[v].pref)&a;Zc Br=heads.Wz(H5 Br+1<m&&a.has(Br+1))Kw.mark(Br+1)Zq expires==at)Kw={},Kw.mark(w);Y8 Kw Z9 i=Kw.pop();Z3&z=Kb[i]Zq z.early>at||z.late<at||(i!=w&&expires<at+z.Wu)||(z.V7&a)Xv g=gaps+Zc(i&&a.has(i-1))+Zc(a.has(Bb))-1;if(g>cap)Zf ll C=0;if(i!=Br){Km b=a&Y6(i);Y8 b Qz=b.Wz()Xa e;if(u<64){U64 U7=(~b.a)&(Hm<<u)Zq U7){e=Xn(U7);b.a&=(Hm<<e)Tt{e=64;b.a=0;}}Y0{U64 U7=(~b.b)&(Hm<<(u-64));e=64+Xn(U7);b.b&=(Hm<<(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Za d=t.Xo+Xo[v][i]-C*inv;Km tail=a;tail.del(i)Zq tail.a==suffix.a&&tail.b==suffix.b Qh Xb=d+Xo[i][W5 Zq Xb>Hd)Hd=Xb,Z1=k,owner=j,id0=i;}Z0 h=t.hash^Wl[i]Xa b=(h+Wl[i]*13585u)Lb;Za fit=d-ev*g+noise0[Va&4095]Zq fit<floor&&n>Yw/2&&h!=0 Xv e;if(tab[b]==Hf&&pool[loc[b]].code==h&&pool[loc[b]].Kb==i){e=loc[b]Zq d<=pool[e].raw)Zf counts[cutbin[e]]--Tt tab[b]=Hf,loc[b]=e=num++Xa bin=84+Zc(V0(fit-low)*bins,-84.,171.));counts[bin]++;cutbin[e]=bin;pool[e]={d,fit,h,j,(J8)i};}}Zc cap=Yw,Hg=255;Y8 Hg>0&&cap>counts[Hg])cap-=counts[Hg--]Zq num>=Yw)low+=(Hg-84)/bins;Y0 low=Xg-2.5,low-.2);n Q3 Uj<num&&n<Yw;a++Z9 b=cutbin[a]Zq b<Hg||(b==Hg&&--cap<0)Xv j=n++;Z3&c=pool[a]Xa i=c.Kb;Z3&z=Kb[i];Z3&t=y[j];t=x[c.src];route[k][j]={(J8)c.src,(J8)i};t.Xo=c.raw;t.rem.del(i);t.due.del(z.Zz);t.tm+=z.Wu;t.X0=i;t.hash=c.code;}Qm(x,y);Vg Z1>=0 Z9 ids[M];ids[Z1]=id0;ix=owner;V9=Z1-1;k>=0;k--Lc z=route[k][ix];ids[k]=z.Kb;ix=z.father;}Z3 p=Z4;Zc a=T7?r-pi[Z1+1]:l;Ym<=Z1;k++Lc&z=Kb[ids[T7?Z1-k:k]]Yy j=z.at;j<z.to;j++)p[a++]=Z4[j];Vg!X3(p))Zd;if(V1>B)Qc=Yz 32.,Qc*1.35);Y0{Qc=Xg 1.,Qc*.91)Zq scoreF(p)>s.F()+1.e-12)s.W1 p),Yl}}}Yr apply(Zk,X8,Za Tj){Y8 Zo<Tj Lc[l,r]=select(s,Vb)Xa a=r-l;scan(s,Vb,l,l+a,Zu(2),Tj);}}};Yc polish(Zk,Hl){Z7>firstSucc(N),lastPred(N);Ys Hh=Hk Y8 Hh Bc){Hh=Zs Zb Uj<N Bc;a++)Zb Wu=1;Wu<=4;Wu++)Zb dir=0;dir<2;dir++)Zb d=1;d<N;d++){Uh m;Xx=0;if(dir==0){T2=a+Wu;Ub=Q2+d-1 Tt{Q2=a;Ub=a+Wu-1;Ud=a-d;Vg Ud<0||Ub>=N||Q2>Ub)Xh Ws Zq Uk,1)>Wj&&Ja(W6){Vp;Hh=Hk}Vg Zo>=Zz)Xh U4 Z9 fs=N,lp=-1;B8:K4[Uw]])fs=Yz fs,Vx)Yy u:V7[Uw]])lp=Xg lp,Kq);firstSucc[i]=fs;lastPred[i]=lp;}Zb Uj+2<N Bc;++a Z9 x=Z4[a],cMax=Yz{Ho,hi[x],firstSucc[a]-1})Yy c=a+2;c<=cMax;++c Z9 y=Z4[c]Zq lo[y]>a||lastPred[c]>=a)Zf Uh m{};
Xx=1;T2=-1;Ub=c;deltaSwap(W6 Zq Uk,1)>Wj&&Tc(W6){Vp;Hh=Hk Xh}}}}Yl}Yc considerRoute(Zp&Qd,Q0&Wk){Zp Qe;Qe.W1 Wk);Ys improves=Qd.Xb>B?Qe.Xb<Qd.Xb:Qe.Xb<=B&&Qe.F()>Qd.F()+Wj;if(improves&&X3(Wk)){Qd=Lt(Qe);Yv(Qd);}B6 mergeChains(Zk,X8,Zc X5,Zc Xf,Za Hi){Yq Chain{Z7>jobs,required;Zg<ll>We{0};}Ur[2];Z7>color(N,-1),Qk(N,0)Xa X1=0;V4 run=1+Zu(6)Yy k=X5;k<Xf;Z9 Tj=Yz Xf,k+1+Zu(run))Zi;k<Tj;++k Jx=X2;Chain&c=Ur[X1];color[v]=X1;c Qg.Kz;Qk[v]=Zc(c Qg Yi);c.We.Zm c.We.Hn+Kp);}X1^=1;Vg T3.Xe)Zd;Zb d=0;d<2;++d)B8:Ur[d]Qg Z9 need Q3 u:Vy)if(color[u]==1-d)need=Xg need,Qk[u]);Ur[d].required.Zm need);}V4 n0=Ur[0]Qg Yi,n1=T3 Yi,Tn=2*(n1+1);X9 Xk=-1e100;Ls>dp((n0+1)*Tn,Xk);Zg<Z0 char>Qx(dp Yi,0);V4 Vt=Uv(X5-1),after=Uv(Xf);X9 gainWeight=Vz s.G);Z3 arc=Vn u,W7 gainWeight*sv(Jl V6(Jl;};dp[0]=dp[1]=0;Ya<=n0;++i)Xs<=n1;++j Z9 Wf=i*Tn+2*j,k=X5+i+j;if(dp[Wf]==Xk&&dp[Wf+1]==Xk Xv prev0=i?Ur[0]Qg[i-1]:Vt,prev1=j?T3[j-1]:Vt;ll Li=L0+Yn[X5]+Ur[0].We[i]+Ur[1].We[j]Yy d=0;d<2;++d Z9 h=d?j:i,other=d?i:j;Zh Chain&c=Ur[d]Zq h==Zc(c Qg Yi)||c.required[h]>other Xv v=c Qg[h]Zq k<Vu||k>Ve Ui f0=dp[Wf]+arc(prev0,v),f1=dp[Wf+1]+arc(prev1,v)Xa dest=d?Wf+3:Wf+Tn;dp[Lr=Xg f0,f1)-Hi*Za(Li*Vv)/B;Qx[Lr=f1>f0;}}Zc i=n0,j=n1,off=i*Tn+2*j;Zc d=dp[off+1]+arc(T3.Hn,after)>dp[off]+arc(Ur[0]Qg.Hn,after);Z7>p=Z4;V9=Xf-1;k>=X5;--k Z9 Qn=Qx[i*Tn+2*j+d];Ko=d?T3[--j]:Ur[0]Qg[--i];d=Qn;}Un;B6 Hj(Zk,X8,Zc Yw,Zc maxRun,Za Hi,Hl){Yq Unit{Zc B2,end,B3,latest;ll We,Zy;};Zg<Unit>Uq;Z7>owner(N)Ug Z9 b=Yz N,a+1+Zu(maxRun));Unit u{a,b,0,N,Ut,Uy}Yy h=a;h<b;++h Jx=Z4[h];owner[v]=Uq Yi;u.B3=Xg u.B3,Vu-(h-a));u.latest=Yz u.latest,Ve-(h-a));}Uq.Zm u);a=b;}V4 n=Uq Yi;Yw=Yz Yw,n);V4 masks=1<<(Yw-1),Jt=2*Yw,Wy=masks*Jt;X9 Xk=-1e100;Z7>needed(n*Yw,0)Yy Xz=0;Xz<n;++Xz)Zb t=0;t<Yw&&Xz+t<n;++t){Zh Unit&u=Uq[Xz+t]Yy h=u.B2;h<u.end;++h)Zb p:V7[Z4[h]]Z9 idx=owner[p]Zq idx>=Xz&&idx!=Xz+t)needed[Xz*Yw+t]|=1<<(idx-Xz);}}X9 V3=Vz s.G);Ls>link(n*(4*Yw+1))Yy Uj<n;++a)Zb b=Tq,a-2*Yw);b<Yz n,a+2*Yw+1);++b Z9 x=Z4[Uq[a].end-1],y=Z4[Uq[b].B2];link[a*(4*Yw+1)+2*Yw+b-a]=V3*sv(x,y)V6(x,y);}Ls>dp(Wy,Xk),Y4(Wy);Zg<Z0 J8>back((n+1)*Wy);Z7>Y1(masks),advance(1<<Yw)Yy m=1;m<masks;++m)Y1[m]=Y1[m>>1]+(m&1)Yy m=1;m<(1<<Yw);++m)advance[m]=(m&1)?1+advance[m>>1]:0;dp[Yw-1]Q3 Je=0;Je<n;++Je Y5(Je&7)La&&J0;fill(Y4.Yk,Y4.Qp,Xk)Yy m=0;m<masks;++m Z9 Xz=Je-Y1[m]Zq Xz<0||Xz>=n Xv Jf=m<<1;if(n-Xz<Yw&&(Jf>>(n-Xz))Xv Wv=Uq[Xz].B2;ll Li=L0+Yn[Wv]Yy U7=Jf;U7;U7&=U7-1){Zh Z3&u=Uq[Xz+Xt(U7)];Wv+=u.end-u.B2;Li+=u.We Wp Ju=((1<<Yz Yw,n-Xz))-1)&~Jf Zi;Ju;Ju&=Ju-1 Z9 t=Xt(Ju),b=Xz+t Zq(needed[Xz*Yw+t]&~Jf)||Wv<Uq[b].B3||Wv>Uq[b].latest Xv combined=Jf|(1<<t),Jc=advance[combined],dest=(combined>>(Jc+1))*Jt+Yw+t-Jc;Za Z1=Xk;Zc Q9 Q3 z=0;z<Jt;++z Qh Qw=dp[m*Jt+z]Zq Qw==Xk Xv a=Xz+z-Yw;if(a>=0)Qw+=link[a*(4*Yw+1)+2*Yw+b-a]Zq Qw>Z1){Z1=Qw;Q9=m*Jt+z;}Vg Z1==Xk)Zf Z1-=Hi*Za(Li*Uq[b].Zy)/B;if(Z1>Y4[Lr){Y4[Lr=Z1;back[(Je+1)*Wy+Lr=Q9;}}}dp.Qm(Y4)Wp z=max_element(dp.Yk,dp.Yk+Jt)-dp.Yk Zq dp[z]==Xk)Zd;Z7>p(N)Xa end=N;Zb Je=n;Je>0;--Je Z9 Xz=Je-Y1[z/Jt],idx=Xz+z%Jt-Yw;Zh Z3&u=Uq[idx];end-=u.end-u.B2;Bs(Lv+u.B2,Lv+u.end,p.Yk+end);z=back[Je*Wy+z];}Un;B6 exactBudget(Zk Y5 N>18||Ld<=B)Zd;T6,L0),Z1(W0,B+1);Zg<Z0 char>Qx(W0);Z7>need(N,0)Jk)Zb p:Vy)Jm|=1<<p;Z1[0]Q3 Vq=0;Vq<W0;++Vq Y5 Vq)Li[Vq]=Li[Vq&(Vq-1)]+O[Xt(Vq)]Zq Z1[Vq]>B Xv Wv=Qy(Vq)Yy X5=(W0-1)^Vq;X5;X5&=X5-1 Jx=Xt(X5)Zq(Jm&~Vq)||Wv<Vu||Wv>Ve)Zf ll Xb=Z1[Vq]+Li[Vq]*Wt Xa dest=Vq|Bd Zq Xb<Z1[Lr){Z1[Lr=Xb;Qx[Lr=v;}}Vg Z1.Hn<=B)
{Z7>p(N)Xa Vq=W0-1;V9=Ho;k>=0;--k){Ko=Qx[Vq];Vq^=1<<Ko;}s.W1 p);Yl}B6 exactBitmaskDP(Zk,Hl Y5 N<2||N>15||J0;T6,L0)Yy m=1;m<W0;++m)Li[m]=Li[m&(m-1)]+O[Xt(m)];Z7>need(N,0)Jk)Zb u:Vy)Jm|=1<<u;Z3 Jn>{X9 NEG=-1e100;Ls>dp(Zr)W0*N,NEG);Zg<uint8_t>par(Zr)W0*N,255)Vj cw=Zy*Xm;Ke H6!Jm&&Vu==0)dp[Zr)Bd*N+v]=-cw*B7)(L0*Wt)Yy m=1;m<W0;++m Y5(m&1023)La&&J0{}Xa Wv=Qy(m)Zq Wv>=N)Zf ll c=Li[m];X9*Ql=&dp[Zr)m*N]Yy U7=((W0-1)^m);U7;U7&=U7-1 Jx=Xt(U7)Zq(Jm&~m)||Wv<Vu||Wv>Ve Ui costTerm=cw*B7)(c*Wt),J5=NEG;Zc bestU=-1;Zb ub=m;ub;ub&=ub-1 Qz=Xt(ub)Vj Qw=Ql[u]Zq Qw<=-1e90 Ui nv=Qw+V3*sv(Jl V6(Jl-costTerm;if(nv>J5){J5=nv;bestU=u;}Vg bestU>=0){Zw idx=Zr)(m|Bd)*N+v;if(J5>dp[idx]){dp[idx]=J5;par[idx]=(uint8_t)bestU;}}}}Zc B4=-1;Za bestVal=NEG;Ke Qh Qw=dp[Zr)(W0-1)*N+v]Zq Qw>bestVal){bestVal=Qw;B4=v;}Vg B4<0)Zd{};Z7>p(N)Xa m=W0-1,W9=B4;V9=Ho;k>=0;--k){Ko=W9;Zc Qn=par[Zr)m*N+W9];m^=(1<<W9);W9=Qn;}Zd p;}Vj Zy=V2;Zb iter=0;iter<5 Bc;++iter Qh V3=Vz(Ue?s.G:Kl.G));Z3 p=Q5=V1;Lh,0.5*(V2+Zy));}}Kd smallSearch(Zk,Hl){Z7>Wk(N),need(N)Jk)Zb u:Vy)Jm|=1<<u;Z0 visits=0;Ys stopped=Zs Z3 dfs=[&](Z3&&self,Zc k,Zc Vq,ll Li,ll Xb,Za g,Za e)->Yr{if((++visits&4095)La&&Zo>=Zz)stopped=Hk if(stopped||Xb>B)Zd;if(k==N Qh f=logq(g)-Za(Xb)/B-0.002*e;if(f>U8){s.W1 Wk);Yl}Zd;}Ke H6!(Vq&Bd)&&Ve<k)Zd;Ke Y5(Vq&Bd)||(Jm&~Vq)||Vu>k Xv X0=k?Wk[k-1]:-1;Wk[k]=v;self(self,k+1,Vq|Bd,Li+Kp,Xb+Vv*Li+POUT[v]*Kp,g+sv(X0,v),e+rv(X0,v));}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;B6 exactWindowDP(Zk,Hl Y5 N<=15||J0;Zg<Z7>>C(N+1);Zg<ll>forcedO(N+1,L0)Xa maxC=0;Ym<=Ht){Ke Y5 Ve<k)forcedO[k]+=Kp;Yx Vu<k&&Ve>=k)C[k].Kz;}maxC=Xg maxC,Wq C[k]Yi)Zq maxC>20)Zd;}Zg<Z7>>bitOf(N+1,Z7>(N,-1));Ym<=Ht)Zb Hx<Wq C[k]Yi;++b)Hv[C[k][b]]=b;Z3 Jn>{Yq St{Zj Vq;X4 X0;Za Qw;Zc Qx;};Zg<Zg<pair<X4,X4>>>Hc(N+1);Zg<Zg<St>>lay(2);lay[0].Zm{0u,-1,Bl,-1});Ua HSIZE=1<<20,MAX_ST=24000;Zg<Zv>hkey(HSIZE,Hm);Z7>hval(HSIZE,-1),To;To.reserve(16384);Ym<Ht Y5(k&7)La&&J0{}Xa B5=0,Jv=-1;Z7>elig;Ke)if(Vu<=k&&Ve>=k){elig.Kz Zq Ve==k Y5 Hv[v]>=0)B5|=1<<Hv[v];Y0 Jv=v;}}Zc szK=Wq C[k]Yi,nextBit[22]Yy Hx<szK;++b)nextBit[b]=bitOf[W5[C[k][b]];Yq EI{Zc v,ob,nb;Zj preq;};Zg<EI>einf;B8:elig){Ys blk=Zs Zj preq Q3 u:Vy Y5 Qo<k Xv bu=Hv[u]Zq bu>=0)preq|=1u<<bu;Y0{blk=Hk Xh}Vg!blk)einf.Zm{v,Hv[v],bitOf[W5[v],preq});}Z3&curL=lay[k&1];Z3&Jw=lay[!(k&1)];Jw.clear()Yy Wv:To){hkey[Wv]=Hm;hval[Wv]=-1;}To.clear()Yy si=0;si<Wq curL Yi;++si){Zh St&st=curL[si];Zj missM=Ky B5&~st.Vq;Zc nMiss=Qy(missM)+(Jv>=0?1:0)Zq nMiss>1)Zf ll Li=forcedO[k];Zj mm=st.Vq,proj=0;Y8 mm Z9 b=Xt(mm);mm&=mm-1;Li+=O[C[k][b]]Xa nb=nextBit[b]Zq nb>=0)proj|=1u<<nb;}for(Zh Z3&ei:einf Jx=ei.v;if(ei.ob>=0&&((st.Vq>>ei.ob)&1u)Tz nMiss==1 Y5 Jv>=0 Y5 v!=Jv)Zf}Yx ei.ob<0||!((missM>>ei.ob)&1u))Zf Vg(ei.preq&~st.Vq)!=0)Zf Zj nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Vj lk=st.X0>=0?(V3*sv(st.X0,v)V6(st.X0,v)):Bl;Za nv=st.Qw+lk-Zy*Za(Li*Wt)*Xm;Zv Wl=((Zv)nm<<10)|(Zv)(v+1)Xa h=Jh Wl*0x9e3779b97f4a7c15ULL)>>(64-20));Y8 hkey[h]!=Hm&&hkey[h]!=Wl)h=(h+1)&(HSIZE-1)Zq hkey[h]==Hm){hkey[h]=Wl;hval[h]=Wq Jw Yi;To.Zm h);Jw.Zm{nm,(X4)v,nv,si})Tt{Zc ix=hval[h]Zq nv>Jw[ix].Qw){Jw[ix].Qw=nv;Jw[ix].Qx=si;}}}Vg Jw.Xe)Zd{}Zq Jw Yi>MAX_ST){J7(Jw.Yk,Jw.Yk+MAX_ST,Jw.Qp,[](Zh St&a,Zh St&b){Zd a.Qw>b.Qw;});Jw.U6(MAX_ST);}Hc[W5.reserve(Jw Yi)Zi Z3&v:Jw)Hc[W5.emplace_back(v.X0,v.Qx);}Z3&fin=lay[N&1]Zq fin.Xe)Zd{}Xa bi Q3 i=1;i<Wq fin Yi;++i)if(fin[i].Qw>fin[bi].Qw)bi=i;Z7>ord(N)Xa ci=bi;V9=N;k>=1;--k){ord[k-1]=Hc[k][ci].Wz;ci=Hc[k][ci].Xw;}Zd ord;}Vj Zy
=V2;Zb it=0;it<5 Bc;++it Qh V3=Vz(Ue?s.G:Kl.G));Z3 p=Q5=V1 Vj prevBest=U8;Lh,0.5*(V2+Zy));Yx it>=1&&fabs(U8-prevBest)<Wj)Xh}}Zc main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;X9 TL=atof(envs("ROUTE_TL","4.75"));RNG Vb(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);readAll();N=Wq Xu;L0=Xu;B=Xu;Qv.U6(N);O.U6(N);L6.U6(N);POUT.U6(N);Bk=0;Uf){Qv[i]=readReal();O[i]=Xu;L6[i]=Xu;POUT[i]=Xu;Bk+=Qv[i];anchorCost+=L6[i]*L0+O[i]*POUT[i];}SR.assign(Zr)N*N,0)Kh<Zr)N*N;i++)SR[i]=Yz readMilli(),100000u)Kh<Zr)N*N;i++)SR[i]|=Yz readMilli(),1000u)<<17;Zc M=Wq Xu;K4.W3,{});V7.W3,{})Yy e=0;e<M;e++Qz=Wq Xu-1,v=Wq Xu-1;K4[u].Kz;Vy.Zm u);}lo.U6(N);hi.U6(N);Uf){lo[i]=Wq Xu-1;hi[i]=Wq Xu-1;}U=Bk+100.0*(Ho);Xm=V2/B7)B;propagateWindows();Uf)data0[i]={Zc(O Ly,Lz}Vj maxRowS Q3 Uj<N;a++Qh m Q3 Hx<N;b++)m=Xg m,sv(Qr);maxRowS+=m;}Tb=Xg V2,Bk+0.7*maxRowS);toll=.15;slotPrices();K9(V2/Tb);U0;Zg<pair<string,Z7>>>Q7;Z7>edf=Kx[](Zc,W7 Vs(v);}H5 edf.Xe||!X3(edf)){V5 none(N,0);edf.clear();edfFrom(none,0,&edf);}Q7.Zm{"edf",edf}H5 N>1)Q7.Zm{"sidney",Q6(sidneyOrder(Yz TL*0.14,Zo+0.55)))}H5 N>1)Q7.Zm{"nn",Kx[](Zc X0,W7 X0<0?1e-9*Vs(v):wEdge(X0,v);})})Vj Qt=0;if(N>1&&N<=600)Q7.Zm{"cc",Q6(cycleCoverPath(Qt))}H5 N>10)jointSeeds(Q7,Vb,TL*0.13);Zp W9;Ys have=Zs Za bestSeedF=-Z8;ll Wh=numeric_limits<ll>::Xg)Zi Z3&[name,p]:Q7 Y5!X3(p))Zf ll c=V1 Vj f=scoreF(p);Ys better=!have||(c<=B&&(Wh>B||f>bestSeedF))||(c>B&&Wh>B&&c<Wh)Zq better){W9.W1 p);have=Hk bestSeedF=f;Wh=c;}Vg!have Y5!X3(edf))Zd 1;W9.W1 edf);}Yv(W9);Ys exact=N<=10&&smallSearch(W9,TL*0.8)Zq N>=2&&!exact){exactBudget(W9)Zq N<=15)exactBitmaskDP(Be 0.30,Zo+0.6));Y0 exactWindowDP(Be 0.25,Zo+0.45)H5 W9.Xb>B){Hj(W9,Vb,7,1,1e10,TL*0.2)Yy Jq=0;Jq<8&&W9.Xb>B&&Zo<TL*0.18;++Jq)mergeChains(W9,Vb,0,N,1e6)Yy restart=0;W9.Xb>B&&Zo<TL*0.96;++restart){Zp Tp=W9;if(restart%3==1){Zh Z3&p=Q7[Zu(Q7 Yi)].Xw;if(X3(p))Tp.W1 p);}budgetPhase(Tp,Vb,Yz TL*0.96,Zo+TL*0.065)H5 Tp.Xb<W9.Xb)W9=Lt(Tp)Zq W9.Xb>B)Hj(W9,Vb,7,1+Zu(5),1e10,TL*0.96);}}Yv(W9);{Zc mobility=0;U4)mobility+=hi[i]-lo[i]Vj cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;anneal(W9,Vb,TL*(N<50?.962:cutoff),.7);W9=Ue?W9:Kl;if(N>=50&&!Ue Qh tm=Zo Zq Hq)net.solve(Be.945,tm+TL*0.05));buildNetEdges()Vj preBF=U8;Ze Band w;w.apply(W9,Vb,TL*.98)Zq Hq&&U8>preBF+Wj&&Zo<TL*.990){W9=Kl;net.solve(Be.992,Zo+TL*0.015),Tq,Hq-960));}}}Zp s=Ue?W9:Kl;polish(s,TL*0.994)Zq!Ue&&Zo<TL){s=Kl;polish(s,TL);}}Q0&out=Ue?W9.p:Kl.p;string buf Qj){buf+=to_string(out[Bm?Ho-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;}
