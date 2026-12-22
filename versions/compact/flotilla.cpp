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
#define Zo false;
#define Zp State
#define Zq ;if(
#define Zr pressure
#define Zs shortlist
#define Zt rng.range
#define Zu uint64_t
#define Zv elapsed()
#define Zw unsigned
#define Zx (size_t
#define Zy range
#define Zz price
#define Z0 size_t
#define Z1 s.p
#define Z2 best
#define Z3 deadline
#define Z4 s.pos
#define Z5 auto
#define Z6 Ze inline
#define Z7 Zg<Zc
#define Z8 Zb i=0;i
#define Z9 numeric_limits<Za>::infinity()
#define Ya Zb v=0;v<N;
#define Yb ){Zc
#define Yc Zd Zo
#define Yd Ze void
#define Ye Zb u=0;u<N;u++)
#define Yf Zb u=0;u<N;u++
#define Yg s.invQG
#define Yh Zk,Zh Move&m
#define Yi Zb k=0;k
#define Yj offerBest(s);
#define Yk [505]
#define Yl s.PO
#define Ym .size()
#define Yn begin()
#define Yo Zd true;
#define Yp s.PP
#define Yq Zb u=0;u<N;
#define Yr bool
#define Ys offerBest
#define Yt struct
#define Yu next
#define Yv void
#define Yw count
#define Yx Zh Zk
#define Yy width
#define Yz ;Zb
#define Y0 prefix
#define Y1 while(
#define Y2 min(
#define Y3 precedenceBlock(s
#define Y4 (Zc a,Zc b)
#define Y5 recent
#define Y6 else
#define Y7 distance
#define Y8 cost
#define Y9 Y1 IN[IP]>='0'&&IN[IP]<='9'
#define Xa ){if(
#define Xb sizeof(Zc)
#define Xc ;Zc
#define Xd weight
#define Xe Zb j=0;j
#define Xf right
#define Xg break;
#define Xh Yb a=m.a,b=m.b,c
#define Xi )Zf Zc
#define Xj max(
#define Xk INV_B
#define Xl impossible
#define Xm 524287)
#define Xn [&](Zc
#define Xo __builtin_ctzll
#define Xp value
#define Xq diff
#define Xr fraction
#define Xs mainPass
#define Xt empty()
#define Xu readInt()
#define Xv second
#define Xw m.type
#define Xx start
#define Xy front
#define Xz last
#define X0 left
#define X1 side
#define X2 Z1[k]
#define X3 validOrder
#define X4 total
#define X5 int16_t
#define X6 preferred
#define X7 forbidden
#define X8 RNG&rng
#define X9 iters
#define Va rng.Yu()
#define Vb rng
#define Vc }if(
#define Vd Z8<N;i++
#define Ve 131071)
#define Vf scale
#define Vg Ze Za
#define Vh Ze Zc
#define Vi Zh Za
#define Vj &65535
#define Vk Y6 if(
#define Vl delta
#define Vm netEdgeTotal
#define Vn ;Za
#define Vo applyMove(s,m)
#define Vp mask
#define Vq r.Zy
#define Vr >>17)
#define Vs hi[v]
#define Vt smithRatio
#define Vu multiplier
#define Vv before
#define Vw Za invT,Za Zz,Za
#define Vx Z4[v]
#define Vy Za Zz,Za Zr
#define Vz s.at
#define V0 Z1[i
#define V1 Zg<char>
#define V2 pred
#define V3 coalFwd
#define V4 constexpr Zc
#define V5 m.c
#define V6 lo[v]
#define V7 x=Z1[a],y=Z1
#define V8 m.a
#define V9 Ya v++)if
#define Ua Yz a=0;a<N;
#define Ub Move
#define Uc invT
#define Ud frac
#define Ue accepted
#define Uf Zb k
#define Ug Zh Zc
#define Uh PIN[v]
#define Ui a=0;a
#define Uj deltaF(s,m
#define Uk (IN[IP++]-'0')
#define Ul clamp(
#define Um dGi;s.Ei+=m.dEi;s.syncGE(
#define Un 1.0
#define Uo coalBwd
#define Up units
#define Uq chain
#define Ur succ[u]
#define Us Yl[b]-Yl[a]
#define Ut .001+38*Y2.01,Yg)
#define Uu __builtin_ctz
#define Uv prepareIncoming()
#define Uw -0.002*rv
#define Ux Yp[b]-Yp[a]
#define Uy fullCost(p)
#define Uz succ
#define U0 )Zf Za
#define U1 makeCandidates()
#define U2 IN[IP]==
#define U3 BEST.p.Xt
#define U4 Z8<N;++i
#define U5 resize
#define U6 BADN
#define U7 BEST_F
#define U8 freeAll
#define U9 reject
#define Wa memory0
#define Wb tokens
#define Wc offset
#define Wd fill_n
#define We bestSeedCost
#define Wf init(
#define Wg u][v]
#define Wh Zk,Zn&w,RNG&r,Vw Zr Yb
#define Wi 1e-12
#define Wj order
#define Wk key
#define Wl carry
#define Wm slope
#define Wn feasibleSamples
#define Wo Z6 Yr
#define Wp (Zc)
#define Wq Uf=a;k<b;k++
#define Wr ;}Zc
#define Ws deltaBlock(s,m)
#define Wt len
#define Wu depth
#define Wv cells
#define Ww first
#define Wx Yb u
#define Wy >>32)
#define Wz Ya++v
#define W0 assign(N
#define W1 Zn::Y7
#define W2 k+1]
#define W3 s,m)
#define W4 Zc v){Zd
#define W5 i][j]
#define W6 Y8+=m.dC;s.Gi+=m.Um)
#define W7 rebuild
#define W8 prevDepth
#define W9 costPrice
#define Qa incumbent
#define Qb candidate
#define Qc 1ULL<<
#define Qd .jobs
#define Qe Vb.uni()
#define Qf Z1.data()
#define Qg ;Yi<N;k++
#define Qh rank
#define Qi swap
#define Qj ){Za
#define Qk hi[u]
#define Ql pos
#define Qm win
#define Qn considerRoute
#define Qo end()
#define Qp Y5.Yw
#define Qq a,b)
#define Qr Un/Xj Un,Qsum
#define Qs memcpy
#define Qt row
#define Qu coverBound
#define Qw parent
#define Qx Zh Z7>
#define Qy ;memmove(p
#define Qz v=Y5.Yu[u]
#define Q0 Z4[BADA[Vq(U6)]]+1
#define Q1 =0;Zb
#define Q2 Zb u:V2[v]
#define Q3 cutoff=Xj 0.,ans.Wk-noise)-center
#define Q4 bits
#define Q5 repairToward
#define Q6 seeds
#define Q7 alpha
#define Q8 prior
#define Q9 feasibleMove
#define Ja from
#define Jb prev
#define Jc shift
#define Jd dueOrder
#define Je layer
#define Jf selected
#define Jg Ze Yr
#define Jh m.dGi
#define Ji Zc((
#define Jj m.dEi
#define Jk m.b
#define Jl O[v]
#define Jm cur
#define Jn >>19)
#define Jo alternatives(s);U1;initQ(Zs);Uv
#define Jp pass
#define Jq gap
#define Jr edgeScale
#define Js coin
#define Jt span
#define Ju available
#define Jv mustFresh
#define Jw nxtL
#define Jx std::move
#define Jy tableQ[u]
#define Jz s,Vb,m
#define J0 refreshValues(s);refreshBad(s)
#define J1 x=Z1[p1],y=Z1[p2
#define J2 Yh Xh=m.j,d=V5+1
#define J3 PREFN
#define J4 nth_element
#define J5 short
#define J6 netEdgeFreq
#define J7 netStrength
#define J8 job
#define J9 Ze Z7
#define Ka Zh Yh
#define Kb Yc Zc
#define Kc Zh{Zd
#define Kd lo[u]
#define Ke u,v)
#define Kf r.Yu()
#define Kg Zi Z0 i=0;i
#define Kh ;Zh Zj M=0x1FFFFu;Jh=Ji n1&M)
#define Ki 56&15)<activeP&&na)u=active[(
#define Kj .001
#define Kk val
#define Kl Mask
#define Km m.dC
#define Kn Z4[u]
#define Ko Y4{Zd(a<0||b<0)
#define Kp changed
#define Kq .000002
#define Kr ranking
#define Ks choices
#define Kt scheduleBy(
#define Ku ++Yb
#define Kv (Zj)
#define Kw Zm v)
#define Kx .002*rv
#define Ky [i])
#define Kz true
#define K0 flow
#define K1 remCount
#define K2 lambda
#define K3 precedenceSwap
#define K4 edgePrices
#define K5 BEST
#define K6 credit
#define K7 Zc(PIN Ky,X5(lo Ky,X5(hi Ky
#define K8 gain
#define K9 trace
#define Ha high
#define Hb unit
#define Hc generation
#define Hd minbin
#define He improved
#define Hf costWeight
#define Hg frontierSearch
#define Hh Zb v
#define Hi ~0ULL
#define Hj back()
#define Hk template<class
#define Hl s.Y8
#define Hm Zz,Zr
#define Hn net.n
#define Ho Xs&&Zs
#define Hp Qm.X4
#define Hq p[k]
#define Hr N;++k
#define Hs crossed[u]
#define Ht bitOf[k]
#define Hu pair<Zc,Zc
#define Hv b=0;b
#define Hw temp+(b-a)
#define Hx Yb p1=V8,p2=V5
#define Hy Ub m Zq!propose(Jz)U0 d=Uj
#define Hz Za)Gi*0.001;E=(Za)Ei*0.001
#define H0 ;Jj=Ji n1 Vr+(n2 Vr+(n3 Vr
#define H1 Jj+=Ji t Vr+(z Vr)-Ji l Vr
#define H2 Wl>=0?Wl:coins[Va&4095]/Uc
#define H3 >>16
#define H4 N-1
#define H5 (branch?Xv:Z2)
#define H6 seen
#define H7 soft
#define H8 )Zq
#define H9 )if(
#define La ){Z5
#define Lb ]Zq v<0)Yc
#define Lc Yx,RNG&r,Ub&m
#define Ld v=0;Y9)v=v*10
#define Le ;Zj e=Zl[x][y]
#define Lf Ka Xh=V5,lenA=b-a,lenB=c
#define Lg j Ku w=Xj 0,Xj LOK[j]-sh
#define Lh ANC_W
#define Li indeg
#define Lj place
#define Lk fresh
#define Ll merit
#define Lm shock
#define Ln extension
#define Lo chainStep
#define Lp ==0
#define Lq Z6 Za
#define Lr Za Z3
#define Ls -Yl
#define Lt dest]
#define Lu Zg<Za
#define Lv ;}Y6
#define Lw refresh(s
#define Lx Z1.Yn
#define Ly Xn i,Zc j
#define Lz -Ji o1 Vr+(o2 Vr+(o3 Vr
#define L1 Zq t>Z3)Xg Za Ud=(t-Xx)
#define L2 ANC_BS
#define L3 DESC_BS
#define L4 placed
#define L5 listSchedule
#define L6 QG_EST
#define L7 feasibleSwap
#define L8 gammaX
#define L9 old
#define Ta update
#define Tb reverse
#define Tc origin
#define Td retried
#define Te stop
#define Tf target
#define Tg closeWindows
#define Th stride
#define Ti touched
#define Tj attempt
#define Tk -Yp
#define Tl logq(G
#define Tm 0;Za
#define Tn V5+1
#define To tax[Wg
#define Tp i+1
#define Tq w.Y0
#define Tr minv[j]
#define Ts )Zf if(
#define Tt invQ[v]
#define Tu V8=a;Jk
#define Tv Uq[1]Qd
#define Tw Jk-V8,y=Tn-Jk,t Yk Zq x
#define Tx V9(rem[v]
#define Ty w[Zx)a*n+nxt
#define Tz y==x||y==x+1
#define T1 ;mx=Xj mx,w);sum+=w*Xd
#define T2 rev
#define T3 bid
#define T4 p+x,Xb*y)
#define T5 s.W7(V8,V5);
#define T6 SR[Zx)a*N+b]
#define T7 Jh+=Ji t&Ve+(z&Ve)-Ji
#define T8 PIN
#define T9 Qsum
#define Ba 0.0
#define Bb mirrored
#define Bc canBeAdj
#define Bd priority
#define Be incoming
#define Bf smithWithin
#define Bg used
#define Bh base
#define Bi copy
#define Bj cheapest
#define Bk crossVal
#define Bl scal
#define Bm timeoutR
#define Bn bound
#define Bo size
#define Bp ratio
#define Bq __builtin_popcountll
#define Br need
#define Bs begin
#define Bt earliest
#define Bu mustBitMask
#define Bv Yk Yk
#define Bw readMilli()
#define Bx indexRows()
#define By Yx,X8
#define Bz BESTV[a]
#define B1 Zb t=0;t
#define B2 (e&Xm*Kj*Yg
#define B3 w=0;w<W;w++
#define B4 data0[i]={Zc(O Ky,K7
#define B5 i=H4;i>=0;i--Wx=topo
#define B6 Kg<q Ym;i++)for(Z5&e
#define B7 t,Xb*x)Lv{Qs(t,T4 Qy
#define B8 ctx
#define B9 add
#define Ca ans
#define Cb }Yd
#define Cc (Za
#define Cd ;Vc
#define Ce skipWs()
#define Cf V2[v]
#define Cg &&Qp>=4
#define Ch (X9&8191
#define Ci Zg<pair<string,Z7>>
#define Cj s,Qm,pivotRng,Uc,Hm
#define Ck net.solve(Jm,Y2 TL*
#define Cl ++Jp){U4 Qj Z2=-1e6
#define Cm e.cap>Wi&&lvl[e.to]
#define Cn Ji o1&M)+(o2&M)+(o3
#define Co [i]-res[j]:Xd[W5-T3
#define Cp Yc Xw=2;Tu=b;V5=d-1
#define Cq ;T7 l&Ve+(h&Ve);H1+
#define Cr Lg,HIK[j]+sh))T1[j]
#define Cs anchorCost
#define Ct fill
#define Cu assignment
#define Cv PREF
#define Cw pool
#define Cx seed
#define Cy bias
#define Cz estimateT0
#define C0 backup
#define C1 copy_n
#define C2 center
#define C3 counts
#define C4 __builtin_popcount
#define C5 Yz v
#define C6 Yb v
#define C7 Zc k
#define C8 Xj 0
#define C9 propagateWindows()
#define Pa 0;Zc
#define Pb 0;if
#define Pc };Yt
#define Pd 1;if
#define Pe 1)Zq
#define Pf Zv>=Z3
#define Pg =Wp Xu
#define Ph Xz,v)
#define Pi Q6.Zm{
#define Pj t-1]
#define Pk V0-1]
#define Pl w.Vl(s
#define Pm Zk,Zn&w,Zh
#define Pn (k<64?a:b)
#define Po ready.push({Vs,v})
#define Pp *Xk,-0.5*Vf,2.0*Vf
#define Pq Yz X1=0;X1<2;X1 Ku
#define Pr Xa!(k&3)&&Zv>Te)Xg
#define Ps p=Qf+V8,x=Tw<y){Qs
#define Pt x=Jp%2?T3[i]:res[i
#define Pu ;Zj l=sr(x,v),h=sr
#define Pv ,z=sr(y,v)Cq(h Vr)
#define Pw Kg<Zx)N*N;i++)SR[i
Yt RNG{Zu s;explicit RNG(Zu x):s(x?x:88172645463325252ULL){}Zu Yu(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Za uni(){Zd(Yu()>>11)*(Un/9007199254740992.0)Wr Zy(Zc n){Zd Wp(((Yu()Wy*(Zu)Kv n)Wy;}};Ze Zh char*envs(Zh char*k,Zh char*d){Zh char*v=getenv(k);Zd v?v:d;}Ze V1 IN;Ze Z0 IP=0;Yd readAll(){IN.U5(1<<22);Z0 Wt=0 Zi;;Xa Wt==IN Ym)IN.U5(IN Ym*2);Z0 r=fread(IN.data()+Wt,1,IN Ym-Wt,stdin)Zq r==0)Xg Wt+=r;}IN.U5(Wt);IN.Zm 0);Cb Ce{Y1 IN[IP]&&(U2' '||U2'\n'||U2'\r'||U2'\t'||U2'\v'||U2'\f'))IP++;}Ze ll Xu{Ce;ll Ld+Uk;Zd v;}Ze Zj Bw{Ce;Zj Ld+Kv Uk;v*=1000;if(U2'.'){IP++;Zj Vf=100;Y9){v+=Vf*Kv Uk;Vf/=10;}}Zd v;}Vg readReal(){Ce Vn Ld+Uk Zq U2'.'){IP++Vn f=0.1;Y9){v+=Uk*f;f*=0.1;}}Zd v;}Vh N;Ze ll L0,B;Ze Lu>Qv;Ze Zg<ll>O,T8,POUT;Ze Zg<Zj>SR;Ze Zg<Z7>>Uz,V2;J9>lo,hi;Vg T9,U;Z6 Zj sr Ko?0u:T6;}Lq sv Ko?Ba:Cc)(T6&0x1FFFFu)*0.001;}Lq rv Ko?Ba:Cc)(T6 Vr*0.001;}Lq logq(Za G){Zd U==0?Ba:log(Xj T9+G,Wi));}Vg Xk=Un;Lq dlogqFast(Za G,Za invQG,Za dG Xa U==0)Zd Ba;if(invQG>Un||T9+G+dG<Un)Zd Tl+dG)-Tl)Vn x=dG*invQG;if(x>=0.05||x<=-0.05)Zd Tl+dG)-Tl);Zd x*(Un-x*(0.5-x*(Un/3.0-x*0.25)));}Lq fastAccept(Za z Qj zc=z>-20.0?z:-20.0;zc=zc<Ba?zc:Ba;int32_t Q4=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Qs(&r,&Q4,sizeof r)Vn v=z>-20.0?Cc)r:Ba;Zd z>=Ba?Un:v;}Jg Bb;Ze ll Cs;Ze ll fullCost(Qx&p){ll B8=0,c=Cs;Zb a:p){c+=T8[a]*B8;B8+=O[a];}Zd c;Cb fullGEi(Qx&p,ll&Gi,ll&Ei){Gi=Ei=0;Yi+1<N;k++){Zj v=SR[Zx)Hq*N+p[W2];Gi+=v&0x1FFFFu;Ei+=v>>17;}Cb fullGE(Qx&p,Za&G,Za&E){ll Gi,Ei;fullGEi(p,Gi,Ei);G=(Hz;}Vg scoreF(Qx&p Qj G,E;fullGE(p,G,E);Zd Tl)-Cc)Uy/Cc)B-0.002*E;}Jg X3(Qx&p Xa(Zc)p Ym!=N)Yc Z7>Ql(N,-1)Qg Xa Hq<0||Hq>=N||Ql[Hq]!=-1)Yc Ql[Hq]=k;}Ye{if(Ql[u]<Kd||Ql[u]>Qk)Yc Hh:Ur)if(Ql[u]>=Ql[v])Yc}Yo}Yt Data{Zc o,p;X5 e,l;};Ze Data data0 Yk;J9>topo;Vh Lh=0;Ze Zg<Zu>L2,L3;Wo isAnc Y4{Zd(L2[Zx)a*Lh+(b>>6)]>>(b&63))&1ULL;}Wo hasInter Y4{Zh Zu*da=&L3[Zx)a*Lh],*ab=&L2[Zx)b*Lh]Yz w=0;w<Lh;++w)if(da[w]&ab[w])Yo Yc}Wo Bc Y4{Zd a!=b&&!isAnc(Qq&&Xj lo[a]+1,lo[b])<=Y2 hi[a]+1,hi[b])&&!hasInter(Qq;Cb C9{Z7>Li(N,0);Ye Hh:Ur)Li[v]++;topo.clear();Z7>st;Ye if(!Li[u])st.Zm u);Y1!st.Xt Wx=st.Hj;st.pop_back();topo.Zm u)C5:Ur H9--Li[v]Lp)st.Kw Wr W=(N+63)/64;Lh=W;Zg<Zu>desc(Zx)N*W,0),anc(Zx)N*W,0)Yz B5[i]C5:Ur){desc[Zx)u*W+v/64]|=Qc(v%64)Yz B3)desc[Zx)u*W+w]|=desc[Zx)v*W+w];}}Vd C6=topo[i]Yz u:Cf){anc[Zx)v*W+u/64]|=Qc(u%64)Yz B3)anc[Zx)v*W+w]|=anc[Zx)u*W+w];}}L2=anc;L3=desc;Z5 members=[&](Zh Zg<Zu>&bs,Zc u){Z7>out;Zb B3){Zu x=bs[Zx)u*W+w];Y1 x Yb b=Xo(x);out.Zm w*64+b);x&=x-1;}}Zd out;}Yz round=0;round<4;round++){Yr Kp=Zo Zb B5[i];Z7>d=members(desc,u)Zq d.Xt)Zf Z7>hs;Hh:d)hs.Zm Vs);sort(hs.Yn,hs.Qo)Xc Z2=Qk Zi Z0 k=0;k<hs Ym;k++)Z2=Y2 Z2,hs[k]-Wp(k+1)H8 Z2<Qk){Qk=Z2;Kp=Kz;}}Vd C6=topo[i];Z7>a=members(anc,v)Zq a.Xt)Zf Z7>ls;Zb u:a)ls.Zm Kd);sort(ls.rbegin(),ls.rend())Xc Z2=V6 Zi Z0 k=0;k<ls Ym;k++)Z2=Xj Z2,ls[k]+Wp(k+1)H8 Z2>V6){V6=Z2;Kp=Kz;}Vc!Kp)Xg}}Jg edfFrom(Zh V1&L4,Zc Xx,Z7>*out=nullptr){Z7>Li(N,0);Ye if(!L4[u])Hh:Ur)Li[v]++;Zg<Z7>>bucket(N+1);priority_queue<Hu>,Zg<Hu>>,greater<Hu>>>ready;Z5 release=Xn v,C7 Xa V6<=k)Po;Y6 bucket[V6].Kw;};Ye if(!L4[u]&&Li[u]Lp)release(u,Xx)Yz k=Xx;k<N;k++){Hh:bucket[k])Po;bucket[k].clear(H8 ready.Xt)Yc Z5[h,v]=ready.top();ready.pop(H8 h<k)Yc if(out)out->Kw Yz w:Uz[v]H9--Li[w]Lp)release(w,k+1);}Yo}Hk Priority,class OnPick>J9>L5(Priority Bd,OnPick onPick){Z7>Be(N),due(N),Wj;V1 L4(N);Wz){Be[v]=Cf Ym;++due[Vs];}Yi<Hr Yb Yw=0,cut=k Zi;cut<N;++cut){Yw+=due[cut]Zq Yw
>=cut-k+1)Xg}Zc Z2=-1,Xz=k?Wj.Hj:-1;Za Xp=-Z9;Wz Xa L4[v]||Be[v]||V6>k||Vs>cut||Vs<k U0 x=Bd(Ph Zq x>Xp){Z2=v;Xp=x;}Vc Z2<0)Zd{};Wj.Zm Z2);L4[Z2]=1;--due[hi[Z2]]C5:Uz[Z2])--Be[v];onPick(Z2);}Zd Wj;}J9>Kt Zh function<Za(Zc,Zc)>&Bd){Zd L5(Bd,[]Wp{});}J9>Q5(Qx&desired){Z7>Qh(N)Qg)Qh[desired[k]]=k;Zd Kt Xn,W4-Cc)Qh[v];});}Vg L6=Un;Lq wEdge Y4{Zd sv(Qq-0.002*L6*rv(Qq;}Vg Vt(W4 Jl==0?1e18:Cc)Uh/Cc)Jl;}Yt Dinic{Yt E{Zc to;Za cap;Zc T2;};Zg<Zg<E>>g;Z7>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Yv B9(Zc a,Zc b,Za c){g[a].Zm{b,c,Wp g[b]Ym});g[b].Zm{a,0,Wp g[a]Ym-1});}Yr bfs(Zc s,Zc t){Ct(lvl.Yn,lvl.Qo,-1);lvl[s]=0;Z7>q{s}B6:g[q[i]]H9 Cm<0){lvl[e.to]=lvl[q[i]]+1;q.Zm e.to);}Zd lvl[t]>=0;}Za dfs(Zc v,Zc t,Za f Xa v==t)Zd f;Zb&i=it[v];i<Wp g[v]Ym;i++){E&e=g[v][i]Zq Cm==lvl[v]+1 Qj d=dfs(e.to,t,Y2 f,e.cap)H8 d>Wi){e.cap-=d;g[e.to][e.T2].cap+=d;Zd d;}}}Zd 0;}Za K0(Zc s,Zc t Qj f=0;Y1 bfs(s,t)){Ct(it.Yn,it.Qo,0);Y1 Za d=dfs(s,t,1e300))f+=d;}Zd f;}V1 sourceSide(Zc s){V1 H6(g Ym,0);Z7>q{s};H6[s]=1 B6:g[q[i]]H9 e.cap>Wi&&!H6[e.to]){H6[e.to]=1;q.Zm e.to);}Zd H6;}};J9>Bf(Zh V1&inSet){Z7>X0(N,0);V9(inSet[v])Q2)if(inSet[u])X0[v]++;priority_queue<pair<Za,Zc>>pq;V9(inSet[v]&&!X0[v])pq.push({Vt(v),-v});Z7>out;Y1!pq.Xt C6=-pq.top().Xv;pq.pop();out.Kw Yz w:Uz[v]H9 inSet[w]&&--X0[w]Lp)pq.push({Vt(w),-w});}Zd out;}J9>sidneyOrder(Lr){V1 rem(N,1)Xc K1=N;Z7>out;Y1 K1>0&&Zv<Z3){Z7>avail;Tx){Yr ok=Kz;Q2)if(rem[u]){ok=Zo Xg}if(ok)avail.Kw Wr zero=-1;Hh:avail)if(Jl==0){zero=v;Xg}if(zero>=0){out.Zm zero);rem[zero]=0;K1--;Zf}Zc bestV=avail[0]C5:avail)if(Vt(v)>Vt(bestV))bestV=v;V1 A(N,0);A[bestV]=1;Za K2=Vt(bestV),Vf=1;Tx)Vf+=Uh+K2*Jl Yz iter=0;iter<40;iter Ku s=N,t=N+1;Dinic d(N+2)Vn Ql=0;Tx Qj w=Uh-K2*Jl Zq w>0){d.B9(s,v,w);Ql+=w;}Vk w<0)d.B9(v,t,-w)Yz u:Cf H9 rem[u])d.B9(v,u,1e300);}Za f=d.K0(s,t)Zq Ql-f<=1e-9*Vf)Xg V1 X1=d.sourceSide(s),C(N,0)Vn sp=0,so=Pa cnt=0;Tx&&X1[v]){C[v]=1;sp+=Uh;so+=Jl;cnt++Cd!cnt||so<=0)Xg Za nl=sp/so;if(nl<=K2*(1+Wi))Xg K2=nl;A=C;}Z7>part=Bf(A)C5:part){out.Kw;rem[v]=0;K1--;}Vc K1>0)Hh:Bf(rem))out.Kw;Zd out;Cb jointSeeds(Ci>&Q6,X8,Lr){Zg<ll>extra(N*N),initial(N);Yq++u)Wz){ll inversion=Xj 0LL,Jl*T8[u]-O[u]*Uh);extra[u*N+v]=inversion;initial[v]+=inversion;}Vi prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zi Za Zz:prices Xa Zv>Z3)Xg Z5 loss=initial;Z5 Xp=Xn Xz,W4 wEdge(Ph/L6-Zz*Za(loss[v])/B+0.04*Qe/N;};Z5 picked=Xn u){Wz)loss[v]-=extra[u*N+v];};Z5 Wj=L5(Xp,picked)Zq X3(Wj))Pi"joint",Jx(Wj)});}}J9>Cu(Zh Lu>&w,Zc n,Za sign){Vi INF=Z9;Lu>u(n+1,0),v(n+1,0),minv(n+1);Z7>p(n+1,0),way(n+1,0);V1 Bg(n+1)Yz i=1;i<=n;i++){p[0]=i;Zc j0=0;Ct(minv.Yn,minv.Qo,INF);Ct(Bg.Yn,Bg.Qo,0);do{Bg[j0]=1;Zc i0=p[j0],j1=Tm Vl=INF;Vi*Qt=&w[Zx)(i0-1)*n]Yz j=1;j<=n;j++H9!Bg[j]Qj Jm=sign*Qt[j-1]-u[i0]-v[j]Zq Jm<Tr){Tr=Jm;way[j]=j0;Vc Tr<Vl){Vl=Tr;j1=j;}}Xe<=n;j++H9 Bg[j]){u[p[j]]+=Vl;v[j]-=Vl Lv Tr-=Vl;j0=j1;}Y1 p[j0]!=0);do{Zc j1=way[j0];p[j0]=p[j1];j0=j1;}Y1 j0);}Zd p;}J9>cycleCoverPath(Za&Qu Yb n=N+1;Vi FORBID=-1e7;Lu>w(Zx)n*n,FORBID)Ua a++)Zb Hv<N;b++Xa!Bc(Qq)Zf w[Zx)a*n+b]=wEdge(Qq;}Ya v++Xa V6==0)w[Zx)N*n+v]=Pb(Vs==H4)w[Zx)v*n+N]=0;}Z5 p=Cu(w,n,-1);Z7>nxt(n)Yz j=1;j<=n;j++)nxt[p[j]-1]=j-1;Qu Q1 Ui<n;a++)Qu+=Ty[a]];Z7>cyc(n,-1);Z5 label=[&](){Ct(cyc.Yn,cyc.Qo,-1)Xc c Q1 s=0;s<n;s++H9 cyc[s]<0 Yb x=s;Y1 cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;}Zd c;}Xc ncyc=label();Y1 ncyc>1 Qj Z2=-Z9;Zc ba=-1,bb=-1;Zb Ui<n;a++Qj wa=Ty[a]]Yz b=a+1;b<n;b++H9 cyc[a]!=cyc[b]Qj g=Ty[b]]+w[Zx)b*n+nxt
[a]]-wa-w[Zx)b*n+nxt[b]]Zq g>Z2){Z2=g;ba=a;bb=b;}}}Qi(nxt[ba],nxt[bb]);ncyc=label();}Z7>path;Zb x=nxt[N];x!=N;x=nxt[x])path.Zm x);Zd path;}Yt Zp{Z7>p,Ql;Zg<ll>PO,PP;ll Y8=0,Gi=0,Ei=Tm G=0,E=0,invQG=Un;Yv syncGE(){G=(Hz;invQG=(T9+G>=Un)?(Un/(T9+G)):2.0;}Yv Wf Qx&perm){p=perm;Ql.W0,0);PO.W0+1,0);PP.W0+1,0);W7(0,H4);Y8=Uy;fullGEi(p,Gi,Ei);syncGE();}Yv W7(Zc a,Zc c){Uf=a;k<=c;k++){Ql[Hq]=k;PO[W2=PO[k]+O[Hq];PP[W2=PP[k]+T8[Hq];}}Za F()Kc Tl)-Cc)Y8*Xk-0.002*E Wr at(C7)Kc(k<0||k>=N)?-1:Hq;}Pc Ub{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z6 Yv deltaBlock(Yx,Ub&m Xh=V5;Zc pa=Vz(a-1),x1=Z1[a],xb=Z1[b-1],y1=Z1[b],yc=Z1[c],nc=Vz(c+1);Zj o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Kh+(n2&M)+(n3&M))-Cn&M))H0)Lz);ll OA=Us,PA=Ux,OB=Yl[c+1]Ls[b],PB=Yp[c+1]Tk[b];Km=OB*PA-OA*PB;}Wo precedenceBlock(Lf-b+Pd(lenA<=lenB){Wq)Zb y:Uz[X2]Yb q=Z4[y]Zq q>=b&&q<=c)Yc}}Y6{Uf=b;k<=c;k++)Zb x:V2[X2]Yb q=Z4[x]Zq q>=a&&q<b)Yc}}Yo}Wo feasibleBlock(Lf-b+1;Wq)if(k+lenB>hi[X2])Yc Uf=b;k<=c;k++H9 k-lenA<lo[X2])Yc Zd Y3,m);}Z6 Yv applyBlock(Yh Yb*Ps(t,p,Xb*x)Qy,T4;Qs(p+y,B7+y,p,Xb*x);Qs(p,t,Xb*y);}T5}Z6 Yv deltaSwap(Yx,Ub&m Hx;Zc J1],a=Vz(p1-1),b=Z1[p1+1],c=Z1[p2-1],d=Vz(p2+1);Zj o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Kh+(n2&M)+(n3&M)+(n4&M))-Cn&M)+(o4&M))H0+(n4 Vr)Lz+(o4 Vr);ll OM=Yl[p2]Ls[p1+1],PM=Yp[p2]Tk[p1+1];Km=(O[y]-O[x])*PM+O[y]*T8[x]+OM*T8[x]-O[x]*T8[y]-OM*T8[y];}Wo K3(Ka Hx,J1]Yz z:Uz[x]Yb q=Z4[z]Zq q>p1&&q<=p2)Yc}Zb z:V2[y]Yb q=Z4[z]Zq q>=p1&&q<p2)Yc}Yo}Wo L7(Ka Hx,J1]Zq hi[x]<p2||lo[y]>p1)Yc Zd K3(W3;}Z6 Yv applySwap(Yh){Qi(Z1[V8],Z1[V5]);T5}Z6 Zc pickDist(X8 Xa N<=1)Zd 1;Zu r=Va;Zj hi32=Kv(r Wy,lo32=Kv r;Zc lim=(lo32<3435973837u)?Y2 H4,12):(H4);Zd 1+Wp(((Zu)hi32*Kv lim)Wy;}Ze Zg<Z7>>X6;J9>Cv,J3;Vg res Yk,T3 Yk,Xd Bv,Q7,bPrice,L8;Vh Wu;Vg tax Bv,toll;Ze ll prof Bv;Vh lowP Yk,highP Yk;Yd slotPrices(){Yf Yb l=0,n=0;ll a Yk;V9(u!=v Xa isAnc(Ke||Vs<=Kd)++l;Vk!isAnc(v,u)&&V6<Qk)a[n++]=Jl*T8[u]-O[u]*Uh;}sort(a,a+n);ll*p=prof[u];p[l]=0;Yi<n;++k)p[l+W2=p[l+k]+a[k]Xc x=lowP[u]=Xj l,Kd),y=highP[u]=Y2 l+n,Qk);ll Bh=*min_element(p+x,p+y+1)Yz k=x;k<=y;k++)Hq-=Bh;}Ye Ya v Ku l=Xj lowP[u],lowP[v]-1),r=Y2 highP[u],highP[v]-Pe l>r){To=1e5;Zf}Z5 f=Xn k){Zd prof[u][k]+prof[v][W2;};Y1 l<r Yb m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Y6 r=m;}To=Xk*f(l);}Cb K4(Za t){Q7=.72;bPrice=.55;L8=.48;Wu=4;Yq++u)Wz)Xd[Wg=Bc(Ke?sv(Ke*t-Kx(Ke-toll*To:-1e9;Zb Jp=0;Jp<Wu;Cl,Xv=Z2;Xe<N;++j Qj q=Jp%2?Xd[j]Co[j]Zq q>Z2)Xv=Z2,Z2=q;Vk q>Xv)Xv=q;Vc Xv<-10)Xv=Z2<-10?0:Z2;Za&Pt];x=.55*x+.45*(bPrice*Xv+(1-bPrice)*Z2);}}Cb alternatives(Yx){Zb Jp=0;Jp<2;Cl;Xe<N;++j Xa Z4[Jp%2?i:j]==1+Z4[Jp%2?j:i]U0 q=Jp%2?Xd[j]Co[j];Z2=Xj q,Z2)Cd Z2<-10 U0&Pt];x=(x+Z2)*.5;}}Cb U1{X6.W0,{})Ua++a La&Qt=X6[a]Yz Hv<N;++b)if(Bc(Qq)Qt.Zm b)Xc Yw=Y2 24,Zc(Qt Ym));partial_sort(Qt.Yn,Qt.Yn+Yw,Qt.Qo,Xn x,Zc y){Zd Xd[a][x]-Q7*T3[x]>Xd[a][y]-Q7*T3[y];});Qt.U5(Yw);}Cv.assign(Zx)N*24,0);J3.W0,0)Ua++a){J3[a]=Wp X6[a]Ym;Bi(X6[a].Yn,X6[a].Qo,Cv.Yn+Zx)a*24);}}Yt LinkHistory{Zc Yu Yk[16];Zw char Cw Yk[16][16],options Yk[16];Yv Bx{Vd)Xe<Yw;j Ku n=0;Yi<Yw;k++H9 Yu[i][k]>=0&&Yu[i][k]!=Yu[W5)Cw[W5[n++]=k;options[W5=n;}}Zc alternative(Zc i,Zc j,Zw Cx Yb n=options[W5;Zd n?Cw[W5[(Cx*n)>>8]:j Wr Yw=0,slot=0;Yv save(Yx){U4)Yu[V0]][slot]=Vz(Tp);slot=(slot+1)&15;Yw=Y2 Yw+1,16);Bx;}};Ze LinkHistory Y5;Vh V3 Yk,Uo Yk;Vh trust Yk,active Yk,na;Vh rare,activeP;Vg conf,Q8;Yd updateCoalitions
(By Xa N<4)Zd;Vg ev Yk,tmp Yk;Z8+1<N;++i Yb a=V0],b=V0+1];ev[i]=sv(Qq*Yg Uw(Qq Xc freq=0;Xe<Qp;j++)freq+=Y5.Yu[a][j]==b;trust[a]=freq;ev[i]+=conf*(Kj+40*Yg)*freq/16.;tmp[i]=ev[i];}na=0;trust[Z1.Hj]=0;Xe<N;j++H9 trust[j]<rare)active[na++]=j;Zc qidx=((H4)*58)/100;J4(tmp,tmp+qidx,tmp+(H4))Vn thr=tmp[qidx]Xc Xx=0;U4 Xa Tp==N||ev[i]<thr||i-Xx+1>=16||!Zt(16)){Uf=Xx;k<=i;++k){V3[X2]=i-k+1;Uo[X2]=k-Xx+1;}Xx=Tp;}}}Vh BADA Yk,U6=0;Vg BESTV Yk;Yd refreshBad(Yx){Ze pair<Za,Zc>Wk Yk;Zc n=0;Yi+1<Hr Yb a=X2,b=Z1[W2 Vn v=sv(Qq*Yg Uw(Qq;Wk[n++]={v-Xj v,Bz)-L8*T3[b],a};}U6=Xj 1,Y2 n,N/10));J4(Wk,Wk+U6-1,Wk+n);Z8<U6;++i)BADA[i]=Wk[i].Xv;}Jg propose(By,Ub&m,Zw Zs=0){Zu r0=Va;Zj b0=Kv(r0 Wy,b1=Kv r0;if(N>=5&&b0<(Zs?3650722201u:2018634629u)Yb x=Wp(((Zu)b1*Kv N)Wy,y;{Ug xb=Z4[BADA[((b1 H3)*Kv U6)H3]],msk=-Wp((U6!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}Ug px=Z1[x];Zh Zj cs=Y2 Zs?Zs:24u,Kv J3[px]);Zu r1=Va Xc prefDir=Pb(Zs Cg&&(r1 Wy<1073741824u C6=Y5.Yu[px][Zt(Qp)Lb y=Vx;}Vk!cs||Kv(r1 Wy<687194767u)y=Wp(((Zu)Kv r1*Kv N)Wy;Y6{Zj k1=1u+Kv(((Zu)Kv r1*cs)Wy Xc entry=Cv[Zx)px*24+Zt(Wp k1)];y=Z4[entry&0xFFFF];prefDir=entry H3;Vc Tz)Yc Zu r2=Va Xc glim=(Zs||Kv(r2 Wy<2576980378u)?Y2 6,N):N;Zc Jq=1+Wp(((Zu)Kv r2*Kv glim)Wy;Zh Yr lt=x<y;Yr sd=(r2&1ULL)!=Pb(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zq Zs&&((r2>>42)&7ULL)<3ULL Yb clen=sd?V3[Z1[y]]:Uo[px];Jq=clen Wr a1=sd?x+1:C8,x-Jq+1),b1p=sd?y:x+1,c1=sd?Y2 H4,y+Jq-1):y-1;Zc b2=sd?Y2 x,y+Jq):Xj y+1,x-Jq+1);Xw=0;V8=lt?a1:y;Jk=lt?b1p:b2;V5=lt?c1:x;Ws;Yo}if(N>=3&&b1<1073741824u Yb p1=Zt(N),d=1+pickDist(Vb),p2=p1+d;if(p2>=N)Yc Xw=1;V8=p1;V5=p2;Jk=-1;deltaSwap(W3;Yo}Zj rl=Kv(Va Wy Xc Wt=1+(rl>=2362232013u)+(rl>=3435973837u)Zq rl>=3951369912u)Wt=4+Zt(5)Xc d=pickDist(Vb),i=Zt(N);Zh Yr fw=(Va&1ULL)!=0;Xw=0;V8=fw?i:i-d;Jk=fw?i+Wt:i;V5=fw?i+Wt+d-1:i+Wt-Pd(V8<0||Jk<=V8||V5<Jk||V5>=N)Yc Ws;Yo}Wo four(By,Ub&m,Zc Yy,Zc Cy){Zu r=Va Xc x=Zt(N),y Zq(r&7)<2&&U6)x=Z4[BADA[Zt(U6)]]Xc u=Z1[x]Zq(r&24)&&J3[u])y=Z4[Cv[24*u+Zt(1+Zt(Y2 12,J3[u])))]Vj];Vk(r&32)Cg Yb Qz[Zt(Qp)Lb y=Vx Lv y=Zt(N)Zq Tz)Kb a=Y2 x+1,y),c=Xj x+1,y)Xc p=1+Zt(Yy),q=1+Zt(Yy)Zq(r&192)Lp)p=V3[Z1[y]],q=Uo[u]Zq((r>>12)&15)<(Zw)Cy)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q Lv b=a+p,d=c+q;if(a<0||b>=c||d>N)Cp;m.j=c;Z5 cross=Ly Yb x=Vz(i-1),y=Vz(j-1),v=Vz(i),w=Vz(j)Pu(y,w),t=sr(x,w)Pv;};cross(a,c);cross(b,d);Km=(Yl[d]Ls[b])*(Yp[c]Tk[a])-(Yp[d]Tk[b])*(Yl[c]Ls[a]);Yo}Wo fourPrec(Zh J2;Wq)Hh:Uz[X2]H9 Vx>=b&&Vx<d)Yc Uf=c;k<d;k++)Hh:V2[X2]H9 Vx>=b&&Vx<c)Yc Yo}Wo fourFeas(Zh J2;Wq)if(k+d-b>hi[X2])Yc Uf=c;k<d;k++H9 k+a-c<lo[X2])Kb step=d-c-(b-a)Zq step)Uf=b;k<c;k++H9 k+step<lo[X2]||k+step>hi[X2])Yc Zd fourPrec(W3;Cb fourApply(J2;Zc temp Yk;Z5 p=Qf;Bi(p+a,p+b,temp);Bi(p+c,p+d,Hw)Qy+a+(d-c),p+b,(c-b)*Xb);Bi(temp,Hw,p+d-(b-a));Bi(Hw,Hw+(d-c),p+a);s.W7(a,d-1);}Wo Q9(Ka){Zd Xw==2?fourFeas(W3:Xw==0?feasibleBlock(W3:L7(W3;}Z6 Yv applyMove(Yh Xa Xw==2)fourApply(W3;Vk Xw==0)applyBlock(W3;Y6 applySwap(W3;s.W6;}Lq deltaF(Ka,Zc phase,Za Zz=Un Xa phase==0)Zd-Cc)Km*Xk;Vi v=dlogqFast(s.G,Yg,Cc)Jh*0.001)-Zz*Cc)Km*Xk-Cc)Jj*2e-6;Zd(Hl+Km>B&&Km>0)?-Z9:v;}Vg Cz(By,Zc phase Qj sum=Pa cnt Q1 it=0;it<4000&&cnt<600;it++){Hy,phase)Zq d<0&&isfinite(d)){sum+=-d;cnt++;}}Zd cnt?(sum/cnt)/0.9:1e-6;}Ze Zp K5;Vg U7=-Z9;Yd Ys(Yx Xa Hl>B)Zd;Za f=s.F(H8 f>U7){U7=f;K5=s;}Cb budgetPhase(Zk,X8,Lr){Zp Bj=s;Za T0=Cz(s,Vb,0),T=T0,Uc=Un/T,Xx=Zv Zi long it=0;Hl>B;it++Xa(it&255)Lp Qj t=Zv L1/Xj 1e-9,Z3-Xx);T=T0*pow(1e-4,Ud);Uc=Un/T;
}Hy,0)Zq d<0&&Qe>=fastAccept(d*Uc)Ts!Q9(W3)Zf Vo Zq Hl<Bj.Y8)Bj=s;}s=Jx(Bj);}Yt Zn{Ze V4 X7=1000000;Yr U8=Zo Zc X4=0,Y0 Yk={},D Yk,Vu Yk;alignas(32)X5 LOK[528],HIK[528],Xd[528];Yv adjust(Yx){Yi<Hr Yb&w=Vu[X2];w=Ul w+(D[k]?2:-1),4,20);}Wf s);Yi<Hr)Y0[W2=Y0[k]+D[k];X4=Y0[N];}Vh Y7(Zc v,C7){Zd Xj{0,V6-k,k-Vs});}Yv refresh(Yx,C7 C6=X2;LOK[k]=V6-k;HIK[k]=k-Vs;Xd[k]=Vu[v];D[k]=Xd[k]*Y7(v,k);}Yv Wf Yx){Yi<Hr)Lw,k)Wr Vv(Zh Ub&m)Kc X4?Y0[Tn]-Y0[V8]:0;}Hk Reject>Yr run(Zc Ja,Zc to,Zc sh,Zc&Xq,Reject&U9)Zh{Zb j0=Ja;j0<=to;j0+=16 Yb mx=0,sum=Pb(j0+15<=to){Zb j=j0;j<j0+16;Cr;}}Y6{Zb j=j0;j<=to;Cr;}Vc mx>8)Yc Xq+=sum;if(U9(Xq))Yc}Yo}Hk Reject>Zc Vl(Ka,Zc L9,Reject U9)Zh{if(U8)Zd 0;Ug a=V8,b=Jk,c=V5;if(Xw==2 Yb j=m.j,d=c+1,z=-L9 Zq!run(a,b-1,d-b,z,U9)||!run(j,c,a-j,z,U9)||!run(b,j-1,d-j-b+a,z,U9))Zd X7;Zd z;Vc Xw Yb V7[c],u=Y7(x,c),v=Y7(y,a)Zq Xj Ke>8)Zd X7;Zd Xd[a]*u+Xd[c]*v-D[a]-D[c]Wr Xq=-L9;if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)Zd X7 Zq!run(a,b-1,c-b+1,Xq,U9)||!run(b,c,a-b,Xq,U9))Zd X7;Zd Xq;}Yv Ta(Ka,Zc Xq Xa U8)Zd;Ug was=X4;X4+=Xq;Ug a=V8,c=V5;if(Xw==1){Lw,a);Lw,c)Lv Uf=a;k<=c;++k)Lw,k)Zq X4){Uf=was?a:0;k<=(was?c:H4);++k)Y0[W2=Y0[k]+D[k]Zq was&&Xq)Uf=c+2;k<=N;k++)Y0[k]+=Xq;}}};Vg rent;Ze Vi blend=0.253,alive=1.29,valuePrice=1.16;Ze Vi drop=2.4;Yd rerank(Yx,Zc u Yb i=Kn,Yw=Tm r=1./(Ut)Vn Wk[24],Vf=0.002+100.0*Yg;Zc*Qt=Cv.data()+24*u;Hh:X6[u]Yb j=Vx,p=Vz(j-1)Vn join=sv(Ke*Yg Uw(Ke,lost=sv(p,v)*Yg Uw(p,v)Xc dv=W1(v,i+(i<j)),du=W1(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yl[j]Ls[Tp],pm=Yp[j]Tk[Tp];dCv=Jl*pm-Uh*om;dCu=om*T8[u]-pm*O[u]Lv{ll om1=Yl[Tp]Ls[j+1],pm1=Yp[Tp]Tk[j+1],om2=Yl[i]Ls[j],pm2=Yp[i]Tk[j];dCv=om1*Uh-pm1*Jl;dCu=O[u]*pm2-T8[u]*om2;}Za penV=Vf*Y2 0.5,0.06*dv)+Ul 0.65*Za(dCv)Pp)Vn penU=Vf*Y2 0.5,0.06*du)+Ul 0.65*Za(dCu)Pp)Xc entry=((penV<=penU?2:1)<<16)|v;Za forgone=p<0?0:lost-res[p]Vn Xp=join-rent*To-L8*forgone-(1-L8)*T3[v]*Q7-Y2 penV,penU)-Vf*(0.25*abs(i-j)/N)Zq p>=0)Xp-=Q8*Vf*(trust[p]/16.0)Zq v==X6[u].Xy())Xp+=.35*Vf;Za z=join*r,reg=z-(T3[v]+res[u])*r,di=abs(Tp-j),fee=r*To Vn pu=dCu*(r*Xk),pv=dCv*(r*Xk)Vn Lj=Ul Y2 pu+.1*du,pv+.1*dv),-1.,3.)Vn Qm=.29*Y2 8.,.2*Y2 du,dv))-.74*Y2 1.,.2*du)-.54*Y2 1.,.2*dv)Vn Lk=1.9*z+3.02*reg-1.16*Xj 0.,reg)-1.18*forgone*r-1.37*Y2 1.,fee);Lk+=Qm-.4*Y2 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X6[u].Xy());Lk-=alive*(p>=0?trust[p]/16.:0.);Lk-=valuePrice*(.39*Ul pu,-1.,3.)+.25*Ul pv,-1.,3.)-.24*Ul Y2 pu,pv),-1.,2.)+.71*Lj+.51*Ul Lj,0.,2.));Xp=(1.-blend)*Xp*(r*4.9)+blend*Lk-drop*(Tp==j)Xc k=Yw++;Y1 k&&Wk[k-1]<Xp){Wk[k]=Wk[k-1];Qt[k]=Qt[k-1];--k;}Wk[k]=Xp;Qt[k]=entry;}}Vg initialExtraPrice(Yx Qj sum=Ba;Wz)sum+=abs(Za(Jl)*Yp[N]-Za(Uh)*Yl[N])*Xk;Zd Ul 0.003*N/(sum+0.1),0.45,4.0);}Vh tableQ Yk[32],slotsQ[25][32];Ze Zj Zl Bv;Yd fillQ(Zc u,Zw sh Yb cs=Y2 sh,(Zw)J3[u]);Z8<32;++i Yb h=slotsQ[cs][i];Jy[i]=cs?Cv[u*24+h]:u;}Cb initQ(Zw sh){Z8<=N;i++)Zl[i][N]=Zl[N][i]=0;Uf=1;k<=24;++k Qj prob=0,g=Pa j Q1 i=1;i<=k;++i)g+=Un/i;Z8<k;++i){prob+=g/k;g-=Un/(Tp);Y1 j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Yq++u){fillQ(u,sh);Wz)Zl[Wg=(sr(Ke&Ve+((sr(Ke Vr<<19);}}Vh oldP=2,GAP=6,coalP=3;Wo quick(By,Ub&m){Zu r=Va Xc u=Ji Zu(Zj(r))*N)Wy Zq Zc(r>>Ki(r H3 Vj)*na)H3];Vk(r&3)Lp&&U6)u=BADA[((r H3 Vj)*U6)H3]Xc id=0,x=Kn,e=Jy[(r>>35)&31]Xc v=e Vj;if(Ji r>>47)&7)<oldP Cg){id=((r>>56)*Qp)>>8;Qz[id]Zq v<0||Vz(x+1)==v){id=Y5.alternative(u,id,(r>>4)&255);Qz[id Lb}e=v Wr y=Vx Zq Tz)Yc Yr X0=x<y;Yr X1=((e H3)&&((r>>40)&3))?Yr(e Vr:Yr(r>>42&1)Xc Jq=1+Ji(r>>50 Vj)*
GAP)>>14)Zq Ji r>>43)&7)<coalP)Jq=X1?V3[v]:Uo[u];{if(X1?(x+Zc(X0)<V6-8||x+Zc(X0)>Vs+8):(y-Zc(X0)<Kd-8||y-Zc(X0)>Qk+8))Yc Vc!(e H3)&&oldP>Zc(r>>47&7)Cg Yb ref=id;Jq=Pd(X1){Y1 y+Jq<N&&Y5.Yu[Z1[y+Jq-1]][ref]==Z1[y+Jq])++Jq Lv{Y1 x>=Jq&&Y5.Yu[Z1[x-Jq]][ref]==Z1[x+1-Jq])++Jq;}}Zc z=X1?y+Jq:x+1-Jq;Zc a=V8=X0?Y2 x+1,C8,z)):y;Zc b=Jk=X0?(X1?y:x+1):Y2 x,Xj y+1,z))Xc c=X0?Xj y,Y2 N,z)):x+1;V5=c-1;Zc i=a?Z1[a-1]:N,j=Z1[b-1],k=Z1[c-1],A=Z1[a],D=Z1[b],C=c==N?N:Z1[c];Zj g=Zl[i][D]+Zl[j][C]+Zl[k][A],h=Zl[i][A]+Zl[j][D]+Zl[k][C];Jh=Zc(g&Xm-Zc(h&Xm;Jj=Zc(g Jn-Zc(h Jn;Km=(Yl[c]Ls[b])*(Ux)-(Yp[c]Tk[b])*(Us);Yo}Vh crossed Yk[6],xc Yk,scan;Vg term,Jr;Ze X5 Ll Bv;Z6 Zc Bk(Yx,Zc a,Zc c Wx=Z1[a-1],v=Z1[c-1],V7[c];Zd Ll[u][y]+Ll[v][x]-Ll[u][x]-Ll[v][y];Cb pairCuts(Yx,Zc u Yb a=Kn+1,n=0,k[6]Zq a<N)Zb z=0;z<J3[u];z Ku b=Z4[Cv[24*u+z]Vj]Xc d=abs(b-a)Zq!b||d<2 Xi v=Z1[b-1],V7[b]Xc A=W1(x,b)+W1(y,a)Xc B=W1(u,b-1)+W1(v,a-1)Xc g=Bk(s,Qq-Zc(term*28000*Cc(d)/N+.16*Y2 9,Y2 A,B)))H8 n>=6&&g<=k[5]Xi t=Y2 n,5);Y1 t&&k[Pj<g)k[t]=k[Pj,Hs[t]=Hs[Pj,--t;k[t]=g;Hs[t]=y;n=Y2 6,n+1);}xc[u]=n;}Wo braid(Lc,Zc Yy,Zc Cy Wx=Vq(N),x=Kn+1 Zq!xc[u]||x>=N)Kb y=Z4[Hs[Vq(1+Vq(xc[u]))]]Zq x>y)Qi(x,y)Zq!x||x+1>=y)Kb a=0,b=0,c=0,d=Tm Z2=-1e99;Xe<scan;j++){Zu w=Kf Xc i=1+Ji(w Wy*Yy)Wy Xc k=(w&15)<(Zw)Cy?i:1+Ji(w>>8 Vj)*Yy)H3)Xc A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zq!A||A<0||B>=C||D>=N Xi f=w&16?Bk(s,A,C):Bk(s,B,D);ll Y8=(Yl[D]Ls[B])*(Yp[C]Tk[A])-(Yp[D]Tk[B])*(Yl[C]Ls[A])Vn q=f-Y8*Jr;if(q>Z2)Z2=q,a=A,b=B,c=C,d=D,Km=Y8;Vc!a)Cp;m.j=c;Z5 B9=Ly Yb x=Pk,y=Z1[j-1],v=V0],w=Z1[j]Pu(y,w),t=sr(x,w)Pv;};B9(a,c);B9(b,d);Yo}Vg coins[4096];Vh multiK,nShift;Wo fan(Lc,Vw slack,Za&Wl){Zu a=Kf,b=Kf Xc u=Ji Zu(Zj(a))*N)Wy Zq Zc(a>>Ki(a H3 Vj)*na)H3];Vk!(a&3)&&U6)u=BADA[((a H3 Vj)*U6)H3]Xc i=Kn+1,e=Jy[a>>35&31],v=e Vj;if(Zc(a>>46&7)<oldP Cg){Qz[(a>>56)*Qp>>8 Lb e=v Wr j=Vx Zq i==j||i-1==j)Yc Yr X1=e H3&&(a>>40&3)?Yr(e Vr:Yr(a>>42&Pe X1?W1(v,i-(i>j))>8:W1(u,j-(i<=j))>8)Kb x=i==N?N:V0],y=!j?N:Z1[j-1];ll q=Yl[j]Ls[i],p=Yp[j]Tk[i]Vn P=Xk*Zz*p,Q=Xk*Zz*q;Zc Jq=Zc(a>>43&7)<coalP?(X1?V3[v]:Uo[u]):1+Ji(a>>50)*nShift)>>14)Xc mn=i<j?(X1?j+1:0):j+1,mx=i<j?(X1?N:i-1):i-Pd(mn>mx)Kb k=X1?Y2 mx,j+Jq):Xj mn,i-Jq);Zj l=Zl[Wg,h=Zl[u][x]+Zl[y][v];Vi Vf=Yg*Kj;Za th=1/Uc,Z2=Pa kept=-1;B1<multiK;t Ku w=k+(X1?t:-t)Zq w>mx||w<mn)w=X1?mn+t-1:mx-t+Pd(w<mn||w>mx)Xg Zc o=w?Z1[w-1]:N,d=w<N?Z1[w]:N;Zj ge=l+Zl[y][d]+Zl[o][x],L9=h+Zl[o][d]Xc dg=Zc(ge&Xm-Zc(L9&Xm,dr=Zc(ge Jn-Zc(L9 Jn Vn Js=coins[b&4095]*th;Za z=slack+dg*Vf-dr*2e-6-(Yl[w]Ls Ky*P+(Yp[w]Tk Ky*Q+Js;if(z>Z2){Z2=z;Wl=Js;kept=w;Jh=dg;Jj=dr;Xg}b>>=12;Vc kept<0)Yc k=kept;V8=Y2{i,j,k});V5=Xj{i,j,k})-1;Jk=i+j+k-V8-V5-1;Km=(Yl[k]Ls Ky*p-(Yp[k]Tk Ky*q;Yo}Vh maxBlock,extendC;Jg lift(Yh,Zn&w,Za Js,Vy,RNG&r Xh=Tn;Yr Xf=b-a<c-b;if(Y2 b-a,c-b)>4||c-a<3)Yc Zu keep[8]={};Z5&Qt=Xf?L3:L2;Z5 B9=Xn v La*p=&Qt[Lh*v]Yz z=0;z<Lh;z++)keep[z]|=p[z];}Xc l=Xf?b:a,h=Xf?c:b;Uf=Xf?a:b;k<(Xf?b:c);k++)B9(X2)Xc p Yk,t Yk,n=0,f=0;Yr spread=extendC&&Vq(16)<extendC;Zc Jb=-1;Zb d=0;d<h-l;d Ku k=Xf?l+d:h-d-1,x=X2;Yr force=keep[x>>6]>>(x&63)&1 Zq!force&&spread&&k==Jb){force=Kz;B9(x)Cd force Xa n>=maxBlock)Yc t[n++]=x;if(spread&&((Xf?V3[x]:Uo[x])>1))Jb=k+(Xf?1:-1)Lv p[a+f++]=x;Vc!n||!f)Yc if(Xf){Bi(Lx+a,Lx+b,p+a+f);Bi(t,t+n,p+c-n)Lv{Tb(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Bi(Lx+b,Lx+c,p+a+n)Wr dg=0,de=0,Vl=-w.Vv(m),u=Vz(a-1),v=u;ll po=Yl[a],dc Q1 i=a;i<=c;i Ku x=i==c?Vz(c):p[i],y=Vz(i);Zj j=sr(u,x
),k=sr(v,y);dg+=Zc(j&Ve-Zc(k&Ve;de+=Zc(j Vr-Zc(k Vr;u=x;v=y;if(i==c)Xg Zc d=W1(x,i)Zq d>8)Yc Vl+=d*w.Vu[x];dc+=(po-Yl[Z4[x]])*T8[x];po+=O[x]Cd Hl+dc>B||dg*Kj*Yg-de*2e-6-Zz*dc*Xk+Js<=Zr*Vl)Yc Bi(p+a,p+c,Lx+a);s.W7(a,c-1);Hl+=dc;s.Gi+=dg;s.Ei+=de;s.syncGE();w.Ta(s,m,Vl);Yo}Vg Lm[65536],therm,baseNoise;Vh lenG,keepG;Jg heatBath(Lc,Vw Zr,Za&Wl Yb a=(U6&&Vq(4)Lp)?(Q0)%N:Vq(N)Xc Wt=Y2 N-a,Vq(16)<keepG?V3[Z1[a]]:1+Vq(lenG))Xc b=a+Wt,V7[b-1],lo0=0,hi0=N-Wt;Zb i=a;i<b;i++Wx=V0];lo0=Xj lo0,Kd-i+a);hi0=Y2 hi0,Qk-i+a)C5:V2[u]H9 Vx<a)lo0=Xj lo0,Vx+1)C5:Ur)if(Vx>=b)hi0=Y2 hi0,Vx-Wt)Cd lo0>hi0)Kb l=Vz(a-1),h=Vz(b);Z5 Xp=Ly){Zj z=sr(i,j);Zd Zc(z&Ve*Yg*Kj-Zc(z Vr*2.e-6;}Vn Q7=Zz*Xk*(Ux),beta0=Zz*Xk*(Us)Vn c0=Xp(l,x)+Xp(y,h)-Xp(l,h)-Q7*Yl[a]+beta0*Yp[a];Zw Vp=Kf Vj;Za T=therm/Uc,ss=Pa Ql=-1;Za Z2=c0+T*baseNoise*Lm[Kf Vj]-Y2 2.e-3,Zr*8)Yz k=lo0;k<=hi0+Wt;k++Xa(k>=a&&k<=b)||(k<a?k:k-Wt)<lo0||(k<a?k:k-Wt)>hi0 Xi i=Vz(k-1),j=Vz(k)Vn z=Xp(i,x)+Xp(y,j)-Xp(i,j)-Q7*Yl[k]+beta0*Yp[k]Vn nx=Lm[(Vp+k)Vj]*T;if(z+nx>Z2)Z2=z+nx,Ql=k,ss=nx;Vc Ql<0)Yc V8=Y2 a,Ql);V5=Xj b,Ql)-1;Jk=Ql<a?a:b;Ws;Wl=Xj 0.,ss);Yo}Vh invK,invQ Yk[12],nr Yk;Yd Uv{Ya v Ku n=Tm Qh[12];Ye{if(Xd[Wg<-1e6 U0 x=Xd[Wg-Q7*res[u]Xc t=Y2 11,n)Zq n==12&&x<=Qh[11])Zf Y1 t&&x>Qh[Pj)Qh[t]=Qh[Pj,Tt[t]=Tt[Pj,t--;Qh[t]=x;Tt[t]=u;n=Y2 12,n+1);}nr[v]=n;}}Vh layers;Vg Tc,Ln,recovery;Vg weightR,limitR,pruneR,Bl;Ze array<ll,3>oldKey[24];Vh W8;Vh tick,Bm;Vg caution;Vh dead Bv;Vh nextK,stepK;Z6 Yv turn(Pm Ub&m,Zc Xq Xa w.U8){Vo;Zd Wr*Ps(t,p,Xb*x)Qy,T4;Qs(p+y,B7+y,p,Xb*x);Qs(p,t,Xb*y)Wr was=w.X4;w.X4+=Xq;Zc Xx=was?Tq[V8]:0;ll o=Yl[V8],r=Yp[V8]Yz k=V8;k<=V5;k Ku v=X2;Z5&z=data0[v];Vx=k;Yl[W2=o+=z.o;Yp[W2=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Xd[k]=w.Vu[v];w.D[k]=b*C8,Xj l,h));Tq[W2=Xx+=w.D[k]Cd w.X4 Xa!was)Ct(Tq+1,Tq+V8+1,0)Zq!was)Ct(Tq+V5+2,Tq+N+1,Xx);Vk Xq)Uf=V5+2;k<=N;k++)Tq[k]+=Xq;}s.W6;}Jg Td;Jg Lo(Pm Ub&m,Za room,Vy,Zc Wu Xa Wu==W8)Td=Zo Zc L9=w.Vv(m);oldKey[Wu]={Hl,s.Gi,s.Ei};Z5 no=[]Wp{Yc}Xc v=Pl,m,L9,no)Zq v==w.X7)Yc turn(s,w,m,v);room-=v*Zr;Zc cuts[3]={V8,V8+Tn-Jk,Tn}Xc g=-1;Za low=1e5;Uf:cuts)if(k&&k<N Yb x=Z1[k-1],y=X2 Le Vn z=B2-.002*((e Jn*Kj)-res[x]-T3[y]Zq z<low)g=k,low=z;Vc g>0 Wx=Z1[g-1],v=Z1[g]Xc limit=Y2 J3[u],stepK)Xc n=Y2 invK,nr[v])Vn Z2=Wu?-Ln:0.,remain=Tm Bn=Wu?-Ln-limitR*Bl:0.;Za ceiling=Wu?pruneR*Bl:0.;Ub more,C0;Zc arg1=N,arg2=N;Zh Yr branch=Wu&&!Td;Za Xv=Z2,K6=0.;Zc Jt=limit+n;Zc trials=Jt?nextK:Pa z0=0,Wt=1;Zc a0=Z1[g-1],b0=Z1[g];Zj L9=Zl[a0][b0]Yz t=0;t<trials;t+=2 Yb z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;Zc i=g,j=g;if(z<limit)j=Z4[Cv[u*24+z]Vj];Y6 i=Z4[Tt[z-limit]]+1;Zc Jq=Wt Zq++z0==Jt)z0=0,++Wt;if(i==j||i==j+1 Xi a=Y2 i,j),b=Xj i,j)Xc xi=i==g?a0:Pk,yi=i==g?b0:i==N?N:V0],xj=j==g?a0:j?Z1[j-1]:N,yj=j==g?b0:Z1[j];Zj one=Zl[xi][yj],two=L9+(i==g?Zl[xj][yj]:Zl[xi][yi]);ll po=Yl[i],pp=Yp[i],O2=Yl[j]-po,P2=Yp[j]-pp;Zc k0=i>j?Xj a+1,b-Jq):C8,a-Jq),k1=i>j?Y2 b-1,a+Jq):Y2 N,b+Jq)Pq k=X1?k1:k0;if(k==a||k==b)Zf Ub h;Zc L=h.a=Y2 a,k),D=Xj b,k),C=h.b=a+b+k-L-D;h.c=D-Pd(L==V8&&D-1==V5&&C==cuts[1]Ts!w.U8&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8)Xi xk=k?Z1[k-1]:N,yk=k<N?X2:N;Zj A=one+Zl[xj][yk]+Zl[xk][yi],Z=two+Zl[xk][yk];h.dGi=Zc(A&Xm-Zc(Z&Xm;h.dEi=Zc(A Jn-Zc(Z Jn;h.dC=(Yl[k]-po)*P2-(Yp[k]-pp)*O2;Za rem=room+h.dGi*Kj*Yg-Kq*h.dEi-h.dC*Zz*Xk;Zc d=w.Vv(h)Zq rem+Zr*d<=Bn Xi p=Pl,h,d,Xn z){Zd rem<=Zr*z+Bn;}H8 p==w.X7||rem<=Zr*p+Bn U0 Kk=room+deltaF(s,h,1,Zz)Vn K8=Kk-Zr*p;if(K8<=Bn)Zf array<ll,3>Wk{Hl+h.dC,s.Gi+
h.dGi,s.Ei+h.dEi}Xc ix=Wu;Y1 ix<=W8&&oldKey[ix]!=Wk)ix++Zq ix<=W8 Ts K8>0 Xa!Y3,h))Zf turn(s,w,h,p);Yo}{Z5 weak=Xn x,Zc y Xa x==N||y==N)Zd 0.;Za q=res[x]+T3[y]Le;Zd q-B2+.002*((e Jn*Kj);}Vn opt=Xj{weak(xi,yj),weak(xj,yk),weak(xk,yi)});K8+=Y2 ceiling,weightR*opt)Zq K8<=H5 Xi x=Z1[L],y=Z1[D-1]Zq tick-dead[x][y]<Bm)K8-=caution*Bl;if(K8<=H5||!Y3,h)Ts K8>Z2 Xa branch)C0=more,Xv=Z2,K6=remain;Z2=K8;more=h;remain=Kk;arg1=x;arg2=y;}Vk h.a!=more.a||h.b!=more.b||h.c!=more.c){C0=h;Xv=K8;K6=Kk;}Bn=Xj Bn,H5-ceiling);}}Vc more.b Xa Lo(s,w,more,remain,Hm,Wu-1))Yo dead[arg1][arg2]=tick;if(C0.b&&!Td){Td=Kz;if(Lo(s,w,C0,K6,Hm,Wu-1))Yo}}}Ub inv;inv.a=V8;inv.c=V5;inv.b=cuts[1];inv.dC=-Km;inv.dGi=-Jh;inv.dEi=-Jj;turn(s,w,inv,-v);Yc}Yt Survival{Zc H6=0,n Yk,Xz Yk;Yv Ta(Yx){++H6 Qg Wx=X2,v=Vz(k+Pe n[u]&&Xz[u]==v)n[u]++;Y6 n[u]=1,Xz[u]=v;}}Za strength Y4 Kc n[a]&&Xz[a]==b?Y2 1.,Za(n[a])/Xj H6,1)):0.;}}Wa;Yt Trellis{using U64=Zu;Ze V4 M=3841,H=8192,K=12288,J=4096;Yt Arc{J5 v,Jb;Pc Front{Zc tail,Yu;Za score;Pc Set{U64 Wk;Zc head;ll Wb;U64 sig;Pc Map{Set Wv[M+1]Xc Yw=Pa Qt[H]={};X5 Ww[4][J],Yu[4][M+1];Yv Wf){Yw=0;memset(Qt,0,sizeof(Qt));memset(Ww,0,sizeof Ww)Wr slot(U64 x){Zw g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Y1 Qt[g]&&Wv[Qt[g]].Wk!=x)g=(g+1)&(H-1);Zd g Wr B9(U64 x,U64 sig=0 Yb&i=Qt[slot(x)]Zq!i){i=++Yw;Wv[i]={x,-1,0,sig}Yz Hv<4;b++La&w=Ww[b][(sig>>(b*12))&(J-1)];Yu[b][i]=w;w=i;}}Zd i;}}tables[2];Front line[2][K];Arc choice Yk[K];X5 p[M]Yk;U64 Wk[512],Q4[M],tag Yk,K9[M]Xc n=Pa Bo=3840;Za Xx=0.283,Yu=Xx;Trellis(){RNG r(93979)Yz z=0;z<512;z++){Wk[z]=(Kf&~511ull)|z;if(z<505)tag[z]=Kf&~(U64(J-1)<<((z&3)*12));}}Yv save(Yx,Za Ud Xa Ud<Yu||n>=Bo||n>=M-1)Zd;C1(Qf,N,p[n++]);Yu+=(.985-Xx)/Bo;}Yv solve(Zk,Za Te,Zc Wc=0,Za Zz=1.){C1(Qf,N,p[n])Xc r=n+1-Wc;Wd(Q4,r,0);Wd(K9,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->Wf);x->Wv[x->B9(0)].head=0;u[0]={N,-1,0}Vn Wm=Yg*Kj;Za Z2=Wi;Zc end=-1,idx=-1;Za Wl=0;Z5 w=[&]Y4{Zj h=Zl[a][b];Zd(h&Xm*Wm-(h Jn*Kq;}Xc by[M]Qg Pr y->Wf)Yz j=0;j<r;j Ku v=p[j+Wc][k];Q4[j]^=Wk[v];K9[j]^=tag[v];by[j]=y->B9(Q4[j],K9[j])Wr q=Pa ref=X2,Q8=k?Z1[k-1]:N;Wl+=w(Q8,ref)Ls[k]*T8[ref]*Xk*Zz;Zb h=1;h<=x->Yw;h++){Set&Ja=x->Wv[h]Zq Ja.head<0)Zf Zb Hv<4;b++)Zb t=y->Ww[b][(Ja.sig>>(12*b))&(J-1)];t;t=y->Yu[b][t]){U64 Xq=Ja.Wk^y->Wv[t].Wk;Zc z=Xq&511 Zq(z&3)!=b||z>=N||Xq!=Wk[z]||lo[z]>k||hi[z]<k U0 Kk=-1e30;Zc arg Q1 i=Ja.head;i>=0;i=u[i].Yu Qj f=u[i].score+w(u[i].tail,z)Zq f>Kk)Kk=f,arg=i;}Kk-=Ja.Wb*T8[z]*Xk*Zz;Set&to=y->Wv[t];to.Wb=Ja.Wb+O[z]Zq q>=K)Zf choice[k][q]={(J5)z,(J5)arg};v[q]={z,to.head,Kk};to.head=q;if(t==by[r-1]Yb Xz=k+1<N?Z1[W2:N;Za f=Kk-Wl+w(z,Xz)-w(ref,Xz)Zq f>Z2)Z2=f,end=k,idx=q;}++q;}Vc!q)Xg Qi(Ke;Qi(x,y)Cd end<0)Zd;Z5 Ca=Z1;Uf=end;k>=0;k--La a=choice[k][idx];idx=a.Jb;Ca[k]=a.v;Vc X3(Ca)&&scoreF(Ca)>s.F()+Wi Xa fullCost(Ca)<=B)s.Wf Ca),Yj Vk Zz<2.5&&Zv<Te)solve(s,Te,Wc,Zz==1.?1.5:2.5);}}};Ze Trellis net;Yt Flow{Zu known Yk[8]={};X5 Jb Yk={},Lj Yk={}Xc periods=Tm turn=1.,nov=1.,response=1.,switched=-1.;Yv observe(Yx,Za Xr Yb dif=0,B9=0,dist=0 Qg Wx=X2,v=k==H4?N:Z1[W2;Zu&Qt=known[u][v/64],h=Qc(v&63);dif+=v!=Jb[u];B9+=!(Qt&h);Qt|=h;dist+=Y2 12,abs(Lj[u]-k));Lj[u]=k;Jb[u]=v;Vc++periods==1)Zd;Za z=dif+.03*N;turn+=.2*Cc(dif)/N-turn);nov+=.2*(B9/z-nov)Vn movement=Ul dist/(9.*z)-(1.23-.46*Xr),-.55,.55);response=exp(0.5625*movement)Vn detect=nov;if(switched<0&&Xr<Tc&&Xr>=.18&&detect<0.07){switched=Xr;Tc=Xr;}}}K0;Yt Pivot{Zc mode=1,extent=12,outer
=5;Zc every=2048,Cy=5;Za heat=.35,Xx=.28;Yt Option{ll Y8;Za Wk;Zc cut,K8,risk,Xq;Pc List{Option a[16]Xc n,edge;Yv put(Option q Yb j=n++;Y1 j&&a[j-1].Wk<q.Wk)a[j]=a[j-1],--j;a[j]=q;}Pc Pick{Ub m;Zc mid=0,Xq=Tm Xp=0,Wk=0;};Vg jitter(Za amp,Zw Cx,Zc u,W4 amp*Lm[((Cx^Zw(u*509+v))*0x9e3779b9u)H3];}Yr choose(Yx,Zh Zn&w,Zc h,Vy,Za Js,Za scatter,Zw Cx,Pick&Ca){List X0[41],Xf[41]Xc sizes[2]={};Vi Wm=Yg*Kj;Zh Yr clean=T9+s.G>=1.;Ug f=Z1[h-1],t=Z1[h];Zw Bh=Zl[f][t]Pq n=X1?N-h:h;Z5 groups=X1?Xf:X0;Zb Jc=0;Jc<=Y2 n-1,extent);Jc Ku i=X1?h+Jc:h-Jc;Zc u=X1?V0]:Pk Zq W1(u,h-1+X1)>8||(!Jc&&mode==2))Zf Z5&q=groups[sizes[X1]];q.n=0;q.edge=u Zq!Jc)q.put({0,0,h,0,0,0});Y6 Zb Wt=1;Wt<=Y2 n-Jc,outer);Wt Ku c=X1?i+Wt:i-Wt;Ub m;V8=X1?h:c;Jk=i;V5=(X1?c:h)-1 Zq!Y3,m))Xg Zc Xq=Pl,m,w.Vv(m),[]Wp{Yc}H8 Xq==w.X7 Xi p=c?Z1[c-1]:N,d=c<N?Z1[c]:N;Zw L9=Zl[p][d]+Zl[Pk][V0]];Zw Lk=X1?Zl[p][t]+Zl[Pk][d]:Zl[p][V0]]+Zl[f][d]Xc g=Zc(Lk&Xm-Zc(L9&Xm,r=Zc(Lk Jn-Zc(L9 Jn;ll money=(Yl[Tn]Ls Ky*(Yp[i]Tk[V8])-(Yp[Tn]Tk Ky*(Yl[i]Ls[V8]);q.put({money,g*Wm-r*Kq-money*Zz*Xk-Xq*Zr,c,g,r,Xq})Cd q.n)++sizes[X1];}}Zb Ui<sizes[0];a++)Zb Hv<sizes[1];b++La&x=X0[a];Z5&y=Xf[b]Xc u=x.edge,v=y.edge Zq(u==f&&v==t)||(mode==3&&u!=f&&v!=t))Zf Zw e=Zl[Wg Xc g=Zc(e&Xm-Zc(Bh&Xm,r=Zc(e Jn-Zc(Bh Jn Vn C2=g*Wm-r*Kq+Js;Za noise=jitter(scatter,Cx,Ke Vn Q3-1.e-12;Z8<x.n;i++La&l=x.a[i]Zq clean&&l.Wk+y.a[0].Wk<cutoff)Xg Xe<y.n;j++La&z=y.a[j]Zq clean&&l.Wk+z.Wk<cutoff)Xg Ub m;V8=l.cut;V5=z.cut-1;Jk=Kn+1;m.j=Vx;Jh=g+l.K8+z.K8;Jj=r+l.risk+z.risk;Km=l.Y8+z.Y8;Zc Xq=l.Xq+z.Xq;Za d=Uj,1,Zz)-Zr*Xq;if(d+Js<=0 U0 X4=d+Js+noise;if(X4>Ca.Wk)Ca={m,h,Xq,d,X4},Q3-1.e-12;}}}Zd Ca.mid!=0;Cb apply(Pm Pick&Ca La&m=Ca.m;Zc h=Ca.mid;Z5 b=Lx Zq Jk<h)rotate(b+V8,b+Jk,b+h)Zq m.j>h)rotate(b+h,b+m.j,b+Tn);T5 s.W6;w.Ta(s,m,Ca.Xq);}Yr drive(Wh h=1+Vq(H4)Zq U6&&Vq(8)<Cy)h=Y2 H4,Q0);Pick a;Zw Cx=Kf Zq!choose(s,w,h,Hm,coins[Cx&4095]/Uc,heat/Uc,Cx,a))Yc apply(s,w,a)Zq!w.X4)Yj Yo}};Yd refreshValues(Yx){Zb Ui<N;++a){Bz=-1e9;Zb c:X6[a])Bz=Xj Bz,sv(a,c)*Yg Uw(a,c)-L8*T3[c]);}Cb mirror(Zk,Zn&w,Zw Zs){Bb=!Bb;Qi(O,T8);Qi(V2,Uz);Qi(L2,L3);Tb(topo.Yn,topo.Qo);Vd Yb l=lo[i];lo[i]=H4-hi[i];hi[i]=H4-l;B4};Qi(res[i],T3 Ky;xc[i]=0;Xe<i;j++){Qi(SR[i*N+j],SR[j*N+i]);Qi(Ll[W5,Ll[j]Ky;Qi(tax[W5,tax[j]Ky;Qi(Xd[W5,Xd[j]Ky;Qi(dead[W5,dead[j]Ky;}}B1<Qp;t Ku a Yk;Wd(a,N,-1);Yf Yb Qz[t]Zq v>=0)a[v]=u;}Ye Y5.Yu[u][t]=a[u];}Y5.Bx;Z5 flip=[&](Zp&x){Tb(x.p.Yn,x.p.Qo);x.W7(0,H4);};Qi(V3,Uo)Zq Wa.H6){Survival tmp{};tmp.H6=Wa.H6;Wd(tmp.Xz,N,-1)Ua a Ku b=Wa.Xz[a]Zq b>=0)tmp.Xz[b]=a,tmp.n[b]=Wa.n[a];}Wa=tmp;Vc K0.periods Yb L9 Yk;Wd(L9,N,N)Ua a++){L9[K0.Jb[a]]=a;K0.Lj[a]=H4-K0.Lj[a];}C1(L9,N,K0.Jb)Ua a++){K0.known[a][N/64]&=~(Qc(N%64))Yz Hv<a;b++La&x=K0.known[a][b/64];Z5&y=K0.known[b][a/64]Zq((x>>(b%64))^(y>>(a%64)))&1)x^=Qc(b%64),y^=Qc(a%64);}}}flip(s);flip(K5);w.Wf s)Qg)Tq[W2=Tq[k]+w.D[k];Z8<Hn;i++)Tb(net.p[i],net.p[i]+N)Xc lower Yk,upper Yk;Yf Yb a=Kd,b=Qk C5:V2[u])a=Xj a,Vx+1)C5:Ur)b=Y2 b,Vx-1);lower[u]=a;upper[u]=b;}Vi local=.47,dis=.65,Y8=.72;Ye V9(Xd[Wg>-100. Yb i=Kn,j=Vx;Z5 penalty=Xn a,C7,Zc d Yb Ql=k-(d<k)Vn charge=Za((Yl[k]Ls[d])*T8[a]-(Yp[k]Tk[d])*O[a])*Xk;Zc Jq=C8,Xj lower[a]-Ql,Ql-upper[a]));Zd Y8*Ul charge,-.4*Bl,2.*Bl)+dis*Bl*Y2 1.,.24*Jq);}Vn fee=Y2 penalty(u,j,i),penalty(v,Tp,j));Xd[Wg=sv(Ke*Yg-Kx(Ke-.075*To-local*(fee+Bl*.55*abs(i-j)/N);}Jo;J0;}Ze V4 archEvery=32,archLen=5;Ze constexpr Za archStart=.29,archHeat=1.3;Jg arch(Wh u=Vq(N)Zq U6&&Vq(3)Lp)u=BADA[Vq(U6)
]Xc v=Jy[Vq(32)]Vj;if(Vq(3)Lp&&nr[u]){v=u;u=Tt[Vq(Y2 nr[v],5))]Wr b=Kn+1,c=Vx Zq b+2>c)Kb l=Y2 b,1+Vq(archLen)),q=Y2 N-c,1+Vq(archLen)H8 Vq(2))l=Uo[u]Zq Vq(2))q=V3[v]Xc a=b-l,d=c+q;if(a<0||d>N)Kb lo0=Xj{b+1,Kd-4,V6-5}),hi0=Y2{c-1,Qk+6,Vs+5}H8 hi0<lo0)Yc ll L=Us,R=Yl[d]Ls[c],P=Ux,Q=Yp[d]Tk[c]Xc V7[d-1],i=a?Z1[a-1]:N,j=d==N?N:Z1[d],f=Z1[b],t=Z1[c-1];Zw B9=Zl[i][f]+Zl[t][j]+Zl[Wg;Zw sub=Zl[i][x]+Zl[u][f]+Zl[t][v]+Zl[y][j]Vn temp=archHeat/Uc;Za Z2=0;Pivot::Pick Ca;Zb h=lo0;h<=hi0;h Ku k=Z1[h-1],z=Z1[h];Zw A=B9+Zl[k][x]+Zl[y][z],B0=sub+Zl[k][z];Ub m;Tu=b;m.j=c;V5=d-1;Jh=Zc(A&Xm-Zc(B0&Xm;Jj=Zc(A Jn-Zc(B0 Jn;Km=(Yl[h]Ls[b])*P-(Yp[h]Tk[b])*L+(Yp[c]Tk[h])*R-(Yl[c]Ls[h])*Q;Za K6=coins[Kf&4095]*temp;Za raw=Jh*Yg*Kj-Jj*2.e-6-Km*Zz*Xk+K6;if(raw+Zr*w.Vv(m)<=Z2)Zf Ub p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;Z5 no=[]Wp{Yc}Xc X0=Pl,p,w.Vv(p),no)Zq X0==w.X7 Xi Xf=Pl,p2,w.Vv(p2),no)Zq Xf==w.X7 U0 Xq=Uj,1,Zz)+K6-Zr*(X0+Xf)Zq Xq<=Z2||!Y3,p)||!Y3,p2))Zf Z2=Xq;Ca={m,h,X0+Xf,Xq,Xq}Cd!Ca.mid)Yc Pivot::apply(s,w,Ca)Zq!w.X4)Yj Yo}Yt Drift{J5 lag[32]Yk;Zc at=Tm ema=-1;Za observe(Yx,Zc n,Za goal,Zc Kp,Za Tf,Za Q7 Yb different=0,index=at++%n;Vd Wx=V0],v=Vz(Tp);different+=lag[index][u]!=v;lag[index][u]=v;Vc at<=n)Zd 1.;Za Bp=(different+.05*N)/(Kp+.05*N)Vn ref=(N*(1.-exp(-Tf*8192*n*.46/N))+.05*N)/(goal+.05*N)Vn rel=Ul Bp/ref,.35,2.5)Zq ema<0)ema=rel;ema+=.17*(rel-ema);Zd pow(ema,Q7);}}drift;Jg fleet(Wh m=1+Vq(4),a[36],n=0;Yr Bg Yk={}Yz z=0;z<80&&n<36;z Ku i=U6&&z<16?Q0-(Vq(2)?m:0):Vq(N-m+Pe n&&z%3 Wx=Vz(a[Vq(n)]-Pe u>=0)i=Z4[Jy[Vq(32)]Vj]Cd i<0||i+m>N Xi j=i;Y1 j<=i+m&&!Bg[j])j++Zq j<=i+m)Zf Ct(Bg+i,Bg+i+m+1,Kz);a[n++]=i;}Lu>v(n*n,-1e9);Z5 f=Xn x,Zc y){Zd sv(x,y)*Yg-Kx(x,y);}Yz h=0;h<n;h Ku i=a[h],l=0,b=N-m;Yi<m;k++Wx=V0+k]Yz y:Ur)if(Z4[y]>=i+m)b=Y2 b,Z4[y]-m)Yz y:V2[u]H9 Z4[y]<i)l=Xj l,Z4[y]+1);}B1<n;t Ku j=a[t]Zq j<l||j>b Xi z=0,k=0 Zi;k<m;k++Wx=V0+k],d=w.Y7(u,j+k)Zq d>8)Xg z+=w.Vu[u]*d;Vc k<m)Zf ll c=(Yl[j]Ls Ky*(Yp[i+m]Tk Ky-(Yp[j]Tk Ky*(Yl[i+m]Ls Ky;v[h*n+t]=f(Vz(j-1),V0])+f(V0+m-1],Vz(j+m))-Zz*c*Xk-Zr*z+Lm[Vq(65536)]/Uc;}}Z5 p=Cu(v,n,-1);Z5 o=Z1;Xe<n;j++)C1(Qf+a[p[j+1]-1],m,o.data()+a[j]H8 o==Z1)Yc Zp t;t.Wf o)Zq t.Y8>B)Kb z=0;Vd Wx=o[i]Yz y:Ur)if(t.Ql[y]<=i)Yc z+=w.Vu[u]*w.Y7(u,i)Cd t.F()-s.F()-(Zz-1)*(t.Y8-Hl)*Xk+(w.X4-z)*Zr+coins[Vq(4096)]/Uc<=0)Yc s=Jx(t);w.Wf s);w.X4=z;Vd)Tq[Tp]=Tq[i]+w.D[i]Zq!z)Yj Yo}Yd anneal(Zk,X8,Lr,Za heat=Un,Za mu0=Ba Xa heat>.5&&N>=50)K4(Qr+s.G));Vi curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;Ug mode=1,Yy=4,Cy=6;Vi factor=2.09,initprice=0.71,pEnd=0.747;scan=2;term=.6;Za qq=1./L6;Jr=29000/(qq*100+.002);U4){xc[i]=0;Xe<N;++j)Ll[W5=Zc(Jr*(qq*sv(i,j)-Kx(i,j)));}Jr*=Xk;Vi live=0.874,kept=1.4,rho=.27,K2=.05;Za ema=-1;Zc hist Yk;Vd)hist[V0]]=Vz(Tp);Ug chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Za&d:Lm Qj u=(Zt(1048576)+.5)/1048576.;d=-log(-log(u));}weightR=.9;limitR=.5;pruneR=.7;Bl=Ut;layers=7;recovery=2.18;nextK=30;stepK=5;Tc=.34;Vi grantW=0.76,gateW=1,radiusW=1.5;Ug freq=8;caution=.6;Bm=17;Vi lose=2.52;invK=stepK;if(invK&&N>=50)Uv Vn Xr=0;Vi ramp=lose*1.875,pivot=.018;Ug liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Z8<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP=5;conf=1.5;Q8=.06;rent=.05;Zh Yr adapt=N>=20,Xs=heat>0.5;if(Xs){Qp=Y5.slot=0;Wd(V3,N,1);Wd(Uo,N,1);}Za Vf=0.001+38.0*Y2 0.01,Yg)Vn T0=adapt?Vf*(Xs?0.38:0.135):heat*Cz(s,Vb,1)Vn Tend=adapt?Vf*0.055:T0*1e-4;Za Uc=Un/T0,adj=Ba
;long Xz=Tm Xx=Zv,invDur=Un/Xj 1e-9,Z3-Xx);Yj long Ue=0,X9=0;Zn Qm;Zp peak;Za Ha=-Z9;Zc arcs=0 Zi Zh Z5&Qt:Uz)arcs+=Zc(Qt Ym);Zh Zw Zs=N<50?0u:(4*arcs<N?6:13);Ug fq=15-mode;if(Zs)initQ(Zs);Yr H7=Ho&&Hl<=B;if(H7){Wd(Qm.Vu,N,4);Qm.Wf s);Qm.U8=Kz;Ye if(Kd||Qk!=H4)Qm.U8=Zo}Za control=Un;Zc Wn=0;Vi extra=(Ho)?initialExtraPrice(s):Ba;Za Zr=Ba,Zz=Un;Z5 Tg=[&](){H7=Zo if(!Hp)Zd;Z5 p=Q5(Z1)Zq X3(p)&&Uy<=B)s.Wf p);Y6 s=K5;Hp=0;Yj}Vn nextMerge=.625;Za reflect=.45;constexpr Za sens=.92,goalTune=1.1,startLag=.28;V4 tau=15;Ze Pivot dual;RNG pivotRng(Vb.s^0xabb195c18ULL)Zi;;X9++Xa(X9&255)Lp Qj t=Zv;tick=1+Bm+Zc(X9>>10)L1*invDur;Xr=Ud;if(H7&&Ud>=reflect&&Ud<.956&&!(X9&16383)){reflect+=.25;mirror(s,Qm,Zs);Ha=-1e20;Z5 invert=[](Z5 Qt Yb Jb Yk;Wd(Jb,N,-1);Vd)if(Qt[i]>=0)Jb[Qt[i]]=i;C1(Jb,N,Qt);};invert(hist);Yi<Y2 tau,drift.at);k++)invert(drift.lag[k])Cd H7&&Ud>.2&&!Ch))Ue+=fleet(Cj)Zq H7&&Ud>=archStart&&!(X9&(archEvery-1)))Xe<Xj 1,256/archEvery);j++)Ue+=arch(s,Qm,Vb,Uc,Hm)Zq H7&&dual.mode&&Ud>=dual.Xx&&Ud<.982&&!(X9&(dual.every-1))&&dual.drive(Cj))++Ue;if(Ho&&Ud>=.08+Wa.H6*.15)Wa.Ta(s)Zq Ho&&!(X9&16383))K0.observe(s,Ud)Zq Ho Xa!Hn&&Ud>=net.Yu){K4(Yg);Jo;}net.save(s,Ud)Cd Ho&&Ud>=nextMerge&&Ud<.975&&!U3){nextMerge+=.085;Zp b=K5;Za f=U7;net.solve(b,Z3,C8,Hn-960)H8 U7>f+Wi&&U7-s.F()+Zr*Hp>(Zz-1)*(K5.Y8-Hl)*Xk){s=K5;if(H7){Hp=0;Qm.Wf s);}}Vc N>=20&&(X9&16383)Lp Xa!X9||(X9&Ve==0)J0;Vc Zs Xa Ch)Lp)updateCoalitions(s,Vb)Zq Xs&&(X9&4095)Lp Qj f=s.F(H8 f>Ha){peak=s;Ha=f;Vc(X9&Ve==0){Y5.save(peak);Ha=-Z9;}Vc(X9&511)Lp Wx=Ji X9>>8)%N);rerank(s,u);rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,Zs);fillQ((u+1)%N,Zs)Cd Xs)Zz=Un+initprice*extra*Xj Ba,Un-Ud/pEnd);Vk mu0>Ba)Zz=Un+mu0*Xj Ba,Un-1.2*Ud)Cd H7 Qj u=Ud/stopsoft;if(u>=Un)Tg();Y6{if(X9&&!Hp)++Wn;if(X9&&Ch)Lp){control=Ul control*exp(.10*(CH*.18-Wn/32.0)),.04,4.0);Wn=0 Zq!Qm.U8&&(X9 Vj)Lp)Qm.adjust(s);}Zr=Vf*.075*.25*control*pow(2.0/.075,u*u);}Vc adapt&&X9&&Ch)Lp Qj rate=(Ue-Xz)/8192.0;Za decay=Zs&&Xs?fade:0.01;Za Tf=factor*(Zs?1.2:Un)*(Xs?0.019:0.003)*pow(decay,Ud*(1+curve*(1-Ud))*cooldown)Xc changes=0;Vd Yb&h=hist[V0]],v=Vz(Tp);changes+=h!=v;h=v;}Za goal=N*(1-exp(-kept*Tf*8192/N))Vn Bp=changes/(goal+.02)Zq Ho){Bp*=K0.response;if(Ud>=startLag)Bp*=goalTune*drift.observe(s,tau,goal,changes,Tf,sens)Cd ema<0)ema=Bp;ema+=(Bp-ema)*rho;Za step=Ul-K2*log(.025+live*ema+(1-live)*rate/(Tf+1e-6)),-.06,.06);adj=Ul adj+step,-1.8,Un);Xz=Ue;}Uc=Un/(T0*pow(Tend/T0,Ud)*exp(adj));}Ln=recovery/Uc;Ub m;Za Wl=-Pd(Zs&&X9%GRate==0 Xa!heatBath(Jz,Uc,Zz,H7?Zr:0,Wl))Zf}Vk Zs&&(Vb.s>>60)<(Zw)mode Xa!((Vb.s&7)?braid(Jz,Yy,Cy):four(Jz,Yy,Cy)))Zf}Vk Zs&&Ji Vb.s>>60))<mode+fq Xa Wp(Vb.s>>48&15)<chance Xa!fan(Jz,Uc,Hm*Y2 10,Hp),Wl))Zf}Vk!quick(Jz))Zf}Vk!propose(Jz,Zs)U0 d=Uj,1,Zz)Zq H7 Yb L9=Qm.Vv(m)Vn Js=H2;Z5 rescue=[&]Cc bump Xa Xw||Xr<pivot)Zd;Za grant=Js*(lose+Xr*Xr*ramp)Zq Xr>=Tc+.01&&d+grant<=bump&&Ji Vb.s>>34)&15)<freq Xa d+grant+radiusW*Bl<=bump)Zd;Z5 loss=[&]Y4{if(a<0||b>=N)Zd 0.;Zc V7[b]Le;Zd res[x]+T3[y]-B2+(e Jn*Kq;}Vn opt=Xj{loss(V8-1,Jk),loss(V5,V8),loss(Jk-1,Tn)});grant=gateW*grant+grantW*opt;Vc d+grant>bump&&Y3,m)){W8=Xr>=Tc?layers:Pb(Lo(s,Qm,m,d+Js,Hm,W8)){++Ue Zq!Hp)Yj}}}Zq d+Js+Zr*L9<=0){rescue(0);Zf}Z5 U9=Xn x){Zd d+Js<=Zr*x;}Xc Xq=Qm.Vl(s,m,L9,U9)Zq Xq==Zn::X7||U9(Xq)Xa!Xw&&Xr>=pivot Yb z0=Z1[V8],z1=Z1[Jk]Xc pay=Qm.U8?0:Qm.Xd[V8]*Qm.Y7(z0,V8+Tn-Jk)+Qm.Xd[Jk]*Qm.Y7(z1,V8);rescue(Zr*(pay-L9));}Zf Vc!(Xw==2?fourPrec(
W3:Xw?K3(W3:Y3,m))Xa!Xw&&Zc(Vb.s>>50&15)<liftR&&lift(s,m,Qm,Js,Hm,Vb)){Ue++Zq!Hp)Yj}Zf Vc!Xw)turn(s,Qm,m,Xq);Y6{Vo;Qm.Ta(s,m,Xq);}}Y6{if(d<0&&d+(H2)<=0 Ts!Q9(W3)Zf Vo;}Ue++Zq!Hp&&(d>0||H7||Zz!=Un)&&Hl<=B)Yj}Tg();Yj U6=0;}Ze uint16_t J6 Bv;Vh Vm=0;Yd buildNetEdges(Xa!Hn){Vm=0;Zd;}U4)memset(J6[i],0,sizeof(uint16_t)*N)Yz r=0;r<Hn;++r){Zh X5*Qt=net.p[r];Yi+1<Hr)J6[Qt[k]][Qt[W2]++;}Vm=Hn;}Lq J7 Y4{if(a<0||b<0||a>=N||b>=N||!Vm)Zd Ba;Zd Y2 Un,Za(J6[a][b])/Vm);}Yt Band{using U64=Zu;Yt Kl{U64 a,b;Kl operator&(Kl x)Kc{a&x.a,b&x.b};}Kl operator|(Kl x)Kc{a|x.a,b|x.b};}Yv mark(C7){Pn|=Qc(k&63);}Yv del(C7){Pn&=~(Qc(k&63))Wr Ww()Kc a?Xo(a):64+Xo(b)Wr pop(Xa a Yb i=Xo(a);a&=a-1;Zd i Wr i=Xo(b)+64;b&=b-1;Zd i;}Yr has(C7)Kc(Pn>>(k&63))&1 Wr Yw()Kc Bq(a)+Bq(b);}operator Yr()Kc a||b;}};Ze Kl Y0(Zc i){Zd{i<64?(Qc i)-1:Hi,i<=64?0ULL:(Qc(i-64))-1};}Ze V4 M=128,H=1<<16,W=1024,K=24;Yt Job{Zc at,to,early,late,Ja,Xz,Wt,Z3;ll o,p;Kl V2,pref;Pc Line{Kl rem,due;Zc tm,Xz;Zw hash;Za Xp;Pc Ed{Za raw,f;Zw code;Zc src;J5 J8;Pc Back{J5 father,J8;}Xc Yy=244,degree=15,Jt=112,cap=6;Za W9=1.;Za fee=0.188,noise=.044,alpha0=.24,disp=.12;Zc cutbin[W*(K+8)]Vn margin=.11,bins=126;Za noise0[4096]Vn wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Yk={}Xc tries=5,land=2;Za breadth=1.04,capRange=.6,wide=1.4;Hu>select(By Yb n=Y2{N,126,Jt/2+Zt(Jt)}H8 Qe>=chance Yb Xx=Zt(N-n+Pe Zt(5)Lp)Xx=Zt(2)?0:N-n;Wd(brk,N,1);Zd{Xx,Xx+n}Wr Yw=Y2 land,(n+10)/11)Vn Hb=Ut,cash Yk,Kk Yk;Zc Kr Yk,C2[2]Xc X0=N,Xf Q1 i=1;i<N;i Ku a=Pk,b=V0]Vn ev=sv(Qq*Yg-Kx(Qq;cash[i]=(ev-grip*(res[a]+T3[b]))/Hb+mix*(Vm?J7(Qq:Wa.strength(Qq);Kr[i-1]=i;}cash[0]=.5;Za g=1.e6;Zc Ww=Zt(N),Xv=Zt(N)Yz r=0;r<tries;r Ku i=1+Zt(H4),a=Pk Xc num=Y2 J3[a],14)Zq!num Xi u=X6[a][Zt(num)]Xc j=Kn Zq!j||abs(j-i)<n/6||abs(j-i)>capRange*N U0 b=cash[i]+cash[j]+(res[a]+T3[u]-sv(a,u)*Yg+Kx(a,u))/Hb;if(b<g)Ww=i,Xv=j,g=b;}C2[0]=Ww;C2[1]=Xv;Za fuzz=wobble*(.5+Qe)Vn w=wide*Y2 N,Xj n,Zc(n*(1+Qe))))Yz i=1;i<N;++i Yb d=N;Xe<Yw;j++)d=Y2 d,abs(i-C2[j]))Vn z=(d*Yw-.42*n)/w;Za near=z;Kk[i]=near+breadth*cash[i]-fuzz*Lm[Va Vj];brk[i-1]=0;}J4(Kr,Kr+n-1,Kr+H4,[&]Y4{Zd Kk[a]<Kk[b];});Yi<n-1;k Ku i=Kr[k];X0=Y2 i,X0);Xf=Xj i,Xf);brk[i-1]=1;}X0=C8,X0-1);Xf=Y2 N,Xf+Pe X0<n/6)X0=Pb(N-Xf<n/6)Xf=N;Zd{X0,Xf}Wr Hc=0,tab[H]={},loc[H],own Yk,Jd[M],Up;Zw Wk[M]Vn Xp[M][M],share[M],Q8[M],Wm,Hb;ll po[M],pp[M]Xc pi[M];Job J8[M];Ed Cw[W*(K+8)];Line Xy[W],after[W];Back route[M][W];Band(){RNG gen(212733)Zi Z5&x:Wk)x=gen.Yu();}Za w Y4 Zh{Zj e=Zl[a][b];Zd(e&Xm*Wm-(e Jn*Kq;}Yv prepare(By,Zc l,Zc r,Yr T2){Hb=Ut;Wm=Yg*Kj;Zc m=0;Wd(own,N,-1)Yz i=l;i<r;Yb j=Tp;Y1 j<r&&!brk[j-1])++j;Job&z=J8[m++];z.at=i;z.to=j;i=j;}Up=m;if(T2)Tb(J8,J8+m);po[0]=pp[0]=pi[0]=0;Z8<m;i++La&z=J8[i]Xc a=z.at,b=z.to;Zc low=0,Ha=N;Wq Wx=X2;own[u]=i;low=Xj low,Kd-k+a);Ha=Y2 Ha,Qk-k+a);}z.Wt=b-a;z.early=T2?r-Ha-z.Wt:low-l;z.late=T2?r-low-z.Wt:Ha-l;z.o=Us;z.p=Ux Zq T2)Qi(z.o,z.p);z.Ja=Z1[T2?b-1:a];z.Xz=Z1[T2?a:b-1];po[Tp]=po[i]+z.o;pp[Tp]=pp[i]+z.p;pi[Tp]=pi[i]+z.Wt;Jd[i]=i;}sort(Jd,Jd+m,Ly){Zd J8[i].late<J8[j].late;});Z8<m;i++)J8[Jd[i]].Z3=i;Zc Vv=l?Z1[l-1]:N,Yu=r<N?Z1[r]:N;J8[m].Xz=T2?Yu:Vv;J8[m].Ja=T2?Vv:Yu;Z5 arc=[&]Y4{Zd T2?w(b,a):w(Qq;}Yz Ui<=m;a++Wx=J8[a].Xz,b=a==m?0:a+1,v=J8[b].Ja;Za z=arc(Ke;Q8[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(T2?T3[u]-res[v]:res[u]-T3[v]))+alpha0*(T2?T3[u]:res[u]));}Z8<=m;i++){Job&d=J8[i];d.pref={};d.V2={}Zq i<m)Uf=d.at;k<d.to;k Ku v=X2 Yz a:(T2?Uz[v]:Cf)H9 own[a]>=0&&own[a]!=i)d
.V2.mark(own[a]);}Za Qh[K]Xc nn=0,ind[K]Xc k=i==m?0:Tp;Xe<=m;j++Qj Vl=arc(d.Xz,J8[j].Ja)-Q8[j]+share[j?j-1:m]-share[i];Xp[W5=Vl/Hb;if(Vm&&j!=m&&j!=i&&j!=k Qj ns=T2?J7(J8[j].Ja,d.Xz):J7(d.Xz,J8[j].Ja)Zq ns>0.01)Vl+=0.12*Hb*ns;Vc j==m||j==i||j==k U0 z=Vl-disp*Hb*(.014*abs(pi[k]-pi[j])+.2*Y2 4,Xj{0,J8[j].early-pi[k],pi[k]-J8[j].late}))H8 nn==degree&&Qh[nn-1]>=z Xi t=Y2 nn,degree-1);Y1 t&&Qh[Pj<z)Qh[t]=Qh[Pj,ind[t]=ind[Pj,--t;Qh[t]=z;ind[t]=j;nn=Y2 nn+1,degree);}Xe<nn;j++)d.pref.mark(ind[j]);}}Yv scan(Zk,X8,Zc l,Zc r,Yr T2,Za Te){prepare(s,Vb,l,r,T2)Xc m=Up;Line*x=Xy,*y=after;x[0]={Y0(m),Y0(m),0,m,0,0}Xc n=1,Z2=-1,ix=Tm Ha=1.e-12,low=-1.;Zc owner=0,id0=-1;Za ev=fee*Hb*(.4+1.2*Qe),eta=noise*Hb*1.7*Qe Vn inv=W9*Xk/Hb;ev/=Hb;eta/=Hb;Z8<4096;i++)noise0[i]=eta*Lm[Va Vj];Yi<m&&n;k++Pr Zc num=0;Hc++Xc C3[256]={}Vn floor=low-margin;Kl suffix={~Y0(k+1).a&Y0(m).a,~Y0(k+1).b&Y0(m).b}Yz j=0;j<n;j++La&t=x[j];Kl a=t.rem;Zc w=Jd[t.due.Ww()],expires=J8[w].late,at=t.tm;if(expires<at Xi v=t.Xz;Kl heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Xc gaps=heads.Yw();Kl Ks=(heads|J8[v].pref)&a;Zc Bh=heads.Ww(H8 Bh+1<m&&a.has(Bh+1))Ks.mark(Bh+Pe expires==at)Ks={},Ks.mark(w);Y1 Ks Yb i=Ks.pop();Z5&z=J8[i]Zq z.early>at||z.late<at||(i!=w&&expires<at+z.Wt)||(z.V2&a)Xi g=gaps+Zc(i&&a.has(i-1))+Zc(a.has(Tp))-Pd(g>cap)Zf ll C=Pb(i!=Bh){Kl b=a&Y0(i);Y1 b Wx=b.Ww()Xc e;if(u<64){U64 Q4=(~b.a)&(Hi<<u)Zq Q4){e=Xo(Q4);b.a&=(Hi<<e)Lv{e=64;b.a=0;}}Y6{U64 Q4=(~b.b)&(Hi<<(u-64));e=64+Xo(Q4);b.b&=(Hi<<(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Za d=t.Xp+Xp[v][i]-C*inv;Kl tail=a;tail.del(i)Zq tail.a==suffix.a&&tail.b==suffix.b Qj Y8=d+Xp[i][W2 Zq Y8>Ha)Ha=Y8,Z2=k,owner=j,id0=i;}Zw h=t.hash^Wk[i]Xc b=(h+Wk[i]*13585u)H3;Za fit=d-ev*g+noise0[Va&4095]Zq fit<floor&&n>Yy/2&&h!=0 Xi e;if(tab[b]==Hc&&Cw[loc[b]].code==h&&Cw[loc[b]].J8==i){e=loc[b]Zq d<=Cw[e].raw)Zf C3[cutbin[e]]--Lv tab[b]=Hc,loc[b]=e=num++Xc bin=84+Zc(Ul(fit-low)*bins,-84.,171.));C3[bin]++;cutbin[e]=bin;Cw[e]={d,fit,h,j,(J5)i};}}Zc cap=Yy,Hd=255;Y1 Hd>0&&cap>C3[Hd])cap-=C3[Hd--]Zq num>=Yy)low+=(Hd-84)/bins;Y6 low=Xj-2.5,low-.2);n Q1 Ui<num&&n<Yy;a Ku b=cutbin[a]Zq b<Hd||(b==Hd&&--cap<0)Xi j=n++;Z5&c=Cw[a]Xc i=c.J8;Z5&z=J8[i];Z5&t=y[j];t=x[c.src];route[k][j]={(J5)c.src,(J5)i};t.Xp=c.raw;t.rem.del(i);t.due.del(z.Z3);t.tm+=z.Wt;t.Xz=i;t.hash=c.code;}Qi(x,y)Cd Z2>=0 Yb ids[M];ids[Z2]=id0;ix=owner;Uf=Z2-1;k>=0;k--La z=route[k][ix];ids[k]=z.J8;ix=z.father;}Z5 p=Z1;Zc a=T2?r-pi[Z2+1]:l;Yi<=Z2;k++La&z=J8[ids[T2?Z2-k:k]]Yz j=z.at;j<z.to;j++)p[a++]=Z1[j]Cd!X3(p))Zd;if(Uy>B)W9=Y2 32.,W9*1.35);Y6{W9=Xj 1.,W9*.91)Zq scoreF(p)>s.F()+1.e-12)s.Wf p),Yj}}}Yv apply(Zk,X8,Za Te){Y1 Zv<Te La[l,r]=select(s,Vb)Xc a=r-l;scan(s,Vb,l,l+a,Zt(2),Te);}}};Yd polish(Zk,Lr){Z7>firstSucc(N),lastPred(N);Yr He=Kz;Y1 He&&Zv<Z3){He=Zo Zb Ui<N&&Zv<Z3;a++)Zb Wt=1;Wt<=4;Wt++)Zb dir=0;dir<2;dir++)Zb d=1;d<N;d++){Ub m;Xw=Pb(dir==0){Tu=a+Wt;V5=Jk+d-1 Lv{Jk=a;V5=a+Wt-1;V8=a-d;Vc V8<0||V5>=N||Jk>V5)Xg Ws Zq Uj,1)>Wi&&Q9(W3){Vo;He=Kz;}Vc Pf)Xg U4 Yb fs=N,lp=-1;Hh:Uz[V0]])fs=Y2 fs,Vx)Yz u:V2[V0]])lp=Xj lp,Kn);firstSucc[i]=fs;lastPred[i]=lp;}Zb Ui+2<N&&Zv<Z3;++a Yb x=Z1[a],cMax=Y2{H4,hi[x],firstSucc[a]-1})Yz c=a+2;c<=cMax;++c Yb y=Z1[c]Zq lo[y]>a||lastPred[c]>=a)Zf Ub m{};Xw=1;Tu=-1;V5=c;deltaSwap(W3 Zq Uj,1)>Wi&&L7(W3){Vo;He=Kz;Xg}}}}Yj}Yd Qn(Zp&Qa,Qx&Wj){Zp Qb;Qb.Wf Wj);Yr improves=Qa.Y8>B?Qb.Y8<Qa.Y8:Qb.Y8<=B&&Qb.F()>Qa.F()+Wi;if(improves&&X3(Wj)){Qa=Jx(Qb);Ys(Qa)
;}Cb mergeChains(Zk,X8,Zc X0,Zc Xf,Za Hf){Yt Chain{Z7>jobs,required;Zg<ll>Wb{0};}Uq[2];Z7>color(N,-1),Qh(N,0)Xc X1=0;Ug run=1+Zt(6)Yz k=X0;k<Xf;Yb Te=Y2 Xf,k+1+Zt(run))Zi;k<Te;++k C6=X2;Chain&c=Uq[X1];color[v]=X1;c Qd.Kw;Qh[v]=Zc(c Qd Ym);c.Wb.Zm c.Wb.Hj+Jl);}X1^=1;Vc Tv.Xt)Zd;Zb d=0;d<2;++d)Hh:Uq[d]Qd Yb Br Q1 u:Cf H9 color[u]==1-d)Br=Xj Br,Qh[u]);Uq[d].required.Zm Br);}Ug n0=Uq[0]Qd Ym,n1=Tv Ym,Th=2*(n1+1);Vi Xl=-1e100;Lu>dp((n0+1)*Th,Xl);Zg<Zw char>Qw(dp Ym,0);Ug Vv=Vz(X0-1),after=Vz(Xf);Vi gainWeight=Qr+s.G);Z5 arc=Xn u,W4 gainWeight*sv(Ke Uw(Ke;};dp[0]=dp[1]=0;Z8<=n0;++i)Xe<=n1;++j Yb Wc=i*Th+2*j,k=X0+i+j;if(dp[Wc]==Xl&&dp[Wc+1]==Xl Xi prev0=i?Uq[0]Qd[i-1]:Vv,prev1=j?Tv[j-1]:Vv;ll B8=L0+Yl[X0]+Uq[0].Wb[i]+Uq[1].Wb[j]Yz d=0;d<2;++d Yb h=d?j:i,other=d?i:j;Zh Chain&c=Uq[d]Zq h==Zc(c Qd Ym)||c.required[h]>other Xi v=c Qd[h]Zq k<V6||k>Vs U0 f0=dp[Wc]+arc(prev0,v),f1=dp[Wc+1]+arc(prev1,v)Xc dest=d?Wc+3:Wc+Th;dp[Lt=Xj f0,f1)-Hf*Za(B8*Uh)/B;Qw[Lt=f1>f0;}}Zc i=n0,j=n1,off=i*Th+2*j;Zc d=dp[off+1]+arc(Tv.Hj,after)>dp[off]+arc(Uq[0]Qd.Hj,after);Z7>p=Z1;Uf=Xf-1;k>=X0;--k Yb Jb=Qw[i*Th+2*j+d];Hq=d?Tv[--j]:Uq[0]Qd[--i];d=Jb;}Qn(s,p);Cb Hg(Zk,X8,Zc Yy,Zc maxRun,Za Hf,Lr){Yt Unit{Zc Bs,end,Bt,latest;ll Wb,Zz;};Zg<Unit>Up;Z7>owner(N)Ua Yb b=Y2 N,a+1+Zt(maxRun));Unit u{a,b,0,N,Us,Ux}Yz h=a;h<b;++h C6=Z1[h];owner[v]=Up Ym;u.Bt=Xj u.Bt,V6-(h-a));u.latest=Y2 u.latest,Vs-(h-a));}Up.Zm u);a=b;}Ug n=Up Ym;Yy=Y2 Yy,n);Ug masks=1<<(Yy-1),Jt=2*Yy,Wv=masks*Jt;Vi Xl=-1e100;Z7>needed(n*Yy,0)Yz Xy=0;Xy<n;++Xy)B1<Yy&&Xy+t<n;++t){Zh Unit&u=Up[Xy+t]Yz h=u.Bs;h<u.end;++h)Zb p:V2[Z1[h]]Yb idx=owner[p]Zq idx>=Xy&&idx!=Xy+t)needed[Xy*Yy+t]|=1<<(idx-Xy);}}Vi Wm=Qr+s.G);Lu>link(n*(4*Yy+1))Yz Ui<n;++a)Zb b=C8,a-2*Yy);b<Y2 n,a+2*Yy+1);++b Yb x=Z1[Up[a].end-1],y=Z1[Up[b].Bs];link[a*(4*Yy+1)+2*Yy+b-a]=Wm*sv(x,y)Uw(x,y);}Lu>dp(Wv,Xl),Yu(Wv);Zg<Zw J5>back((n+1)*Wv);Z7>Yw(masks),advance(1<<Yy)Yz m=1;m<masks;++m)Yw[m]=Yw[m>>1]+(m&1)Yz m=1;m<(1<<Yy);++m)advance[m]=(m&1)?1+advance[m>>1]:0;dp[Yy-1]Q1 Je=0;Je<n;++Je Xa(Je&7)Lp&&Pf)Zd;Ct(Yu.Yn,Yu.Qo,Xl)Yz m=0;m<masks;++m Yb Xy=Je-Yw[m]Zq Xy<0||Xy>=n Xi Jf=m<<Pd(n-Xy<Yy&&(Jf>>(n-Xy))Xi Ql=Up[Xy].Bs;ll B8=L0+Yl[Ql]Yz Q4=Jf;Q4;Q4&=Q4-1){Zh Z5&u=Up[Xy+Uu(Q4)];Ql+=u.end-u.Bs;B8+=u.Wb Wr Ju=((1<<Y2 Yy,n-Xy))-1)&~Jf Zi;Ju;Ju&=Ju-1 Yb t=Uu(Ju),b=Xy+t Zq(needed[Xy*Yy+t]&~Jf)||Ql<Up[b].Bt||Ql>Up[b].latest Xi combined=Jf|(1<<t),Jc=advance[combined],dest=(combined>>(Jc+1))*Jt+Yy+t-Jc;Za Z2=Xl;Zc Q8 Q1 z=0;z<Jt;++z Qj Kk=dp[m*Jt+z]Zq Kk==Xl Xi a=Xy+z-Yy;if(a>=0)Kk+=link[a*(4*Yy+1)+2*Yy+b-a]Zq Kk>Z2){Z2=Kk;Q8=m*Jt+z;}Vc Z2==Xl)Zf Z2-=Hf*Za(B8*Up[b].Zz)/B;if(Z2>Yu[Lt){Yu[Lt=Z2;back[(Je+1)*Wv+Lt=Q8;}}}dp.Qi(Yu)Wr z=max_element(dp.Yn,dp.Yn+Jt)-dp.Yn Zq dp[z]==Xl)Zd;Z7>p(N)Xc end=N;Zb Je=n;Je>0;--Je Yb Xy=Je-Yw[z/Jt],idx=Xy+z%Jt-Yy;Zh Z5&u=Up[idx];end-=u.end-u.Bs;Bi(Lx+u.Bs,Lx+u.end,p.Yn+end);z=back[Je*Wv+z];}Qn(s,p);Cb exactBudget(Zk Xa N>18||Hl<=B)Zd;Ug Bo=1<<N;Zg<ll>B8(Bo,L0),Z2(Bo,B+1);Zg<Zw char>Qw(Bo);Z7>Br(N,0);Wz)Zb p:Cf)Br[v]|=1<<p;Z2[0]Q1 Vp=0;Vp<Bo;++Vp Xa Vp)B8[Vp]=B8[Vp&(Vp-1)]+O[Uu(Vp)]Zq Z2[Vp]>B Xi Ql=C4(Vp)Yz X0=(Bo-1)^Vp;X0;X0&=X0-1 C6=Uu(X0)Zq(Br[v]&~Vp)||Ql<V6||Ql>Vs)Zf ll Y8=Z2[Vp]+B8[Vp]*Uh+Jl*POUT[v]Xc dest=Vp|(1<<v)Zq Y8<Z2[Lt){Z2[Lt=Y8;Qw[Lt=v;}}Vc Z2.Hj<=B){Z7>p(N)Xc Vp=Bo-1;Uf=H4;k>=0;--k){Hq=Qw[Vp];Vp^=1<<Hq;}s.Wf p);Yj}}Jg smallSearch(Zk,Lr){Z7>Wj(N),Br(N);Wz)Q2)Br[v]|=1<<u;Zw visits=0;Yr stopped=Zo Z5 dfs=[&](Z5&&self,C7,Zc Vp
,ll B8,ll Y8,Za g,Za e)->Yv{if((++visits&4095)Lp&&Pf)stopped=Kz;if(stopped||Y8>B)Zd;if(k==N Qj f=logq(g)-Za(Y8)/B-0.002*e;if(f>U7){s.Wf Wj);Yj}Zd;}Wz H9!(Vp&(1<<v))&&Vs<k)Zd;Wz Xa(Vp&(1<<v))||(Br[v]&~Vp)||V6>k Xi Xz=k?Wj[k-1]:-1;Wj[k]=v;self(self,k+1,Vp|(1<<v),B8+Jl,Y8+Uh*B8+POUT[v]*Jl,g+sv(Ph,e+rv(Ph);}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;Cb exactWindowDP(Zk,Lr Xa Pf)Zd;Zg<Z7>>C(N+1);Zg<ll>forcedO(N+1,L0)Xc maxC=0;Yi<=Hr){Wz Xa Vs<k)forcedO[k]+=Jl;Vk V6<k&&Vs>=k)C[k].Kw;}maxC=Xj maxC,Wp C[k]Ym)Zq maxC>20)Zd;}Zg<Z7>>bitOf(N+1,Z7>(N,-1));Yi<=Hr)Zb Hv<Wp C[k]Ym;++b)Ht[C[k][b]]=b;Z5 solveLinear=[&]Cc Wm,Za Zz)->Z7>{Yt St{Zj Vp;X5 Xz;Za Kk;Zc Qw;};Zg<Zg<pair<X5,X5>>>K9(N+1);Zg<Zg<St>>lay(2);lay[0].Zm{0u,-1,Ba,-1});V4 HSIZE=1<<20,MAX_ST=24000;Zg<Zu>hkey(HSIZE,Hi);Z7>hval(HSIZE,-1),Ti;Ti.reserve(16384);Yi<Hr Xa(k&7)Lp&&Pf)Zd{}Xc Bu=0,Jv=-1;Z7>elig;Wz)if(V6<=k&&Vs>=k){elig.Kw Zq Vs==k Xa Ht[v]>=0)Bu|=1<<Ht[v];Y6 Jv=v;}}Zc szK=Wp C[k]Ym,nextBit[22]Yz Hv<szK;++b)nextBit[b]=bitOf[W2[C[k][b]];Yt EI{Zc v,ob,nb;Zj preq;};Zg<EI>einf;Hh:elig){Yr blk=Zo Zj preq Q1 u:Cf Xa Qk<k Xi bu=Ht[u]Zq bu>=0)preq|=1u<<bu;Y6{blk=Kz;Xg}Vc!blk)einf.Zm{v,Ht[v],bitOf[W2[v],preq});}Z5&curL=lay[k&1];Z5&Jw=lay[!(k&1)];Jw.clear()Yz Ql:Ti){hkey[Ql]=Hi;hval[Ql]=-1;}Ti.clear()Yz si=0;si<Wp curL Ym;++si){Zh St&st=curL[si];Zj missM=Kv Bu&~st.Vp;Zc nMiss=C4(missM)+(Jv>=0?1:0)Zq nMiss>1)Zf ll B8=forcedO[k];Zj mm=st.Vp,proj=0;Y1 mm Yb b=Uu(mm);mm&=mm-1;B8+=O[C[k][b]]Xc nb=nextBit[b]Zq nb>=0)proj|=1u<<nb;}for(Zh Z5&ei:einf C6=ei.v;if(ei.ob>=0&&((st.Vp>>ei.ob)&1u)Ts nMiss==1 Xa Jv>=0 Xa v!=Jv)Zf}Vk ei.ob<0||!((missM>>ei.ob)&1u))Zf Vc(ei.preq&~st.Vp)!=0)Zf Zj nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Vn lk=st.Xz>=0?(Wm*sv(st.Ph Uw(st.Ph):Ba;Za nv=st.Kk+lk-Zz*Za(B8*Uh+Jl*POUT[v])*Xk;Zu Wk=((Zu)nm<<10)|(Zu)(v+1)Xc h=Ji Wk*0x9e3779b97f4a7c15ULL)>>(64-20));Y1 hkey[h]!=Hi&&hkey[h]!=Wk)h=(h+1)&(HSIZE-Pe hkey[h]==Hi){hkey[h]=Wk;hval[h]=Wp Jw Ym;Ti.Zm h);Jw.Zm{nm,(X5)v,nv,si})Lv{Zc ix=hval[h]Zq nv>Jw[ix].Kk){Jw[ix].Kk=nv;Jw[ix].Qw=si;}}}Vc Jw.Xt)Zd{}Zq Jw Ym>MAX_ST){J4(Jw.Yn,Jw.Yn+MAX_ST,Jw.Qo,[](Zh St&a,Zh St&b){Zd a.Kk>b.Kk;});Jw.U5(MAX_ST);}K9[W2.reserve(Jw Ym)Zi Z5&v:Jw)K9[W2.emplace_back(v.Xz,v.Qw);}Z5&fin=lay[N&1]Zq fin.Xt)Zd{}Xc bi Q1 i=1;i<Wp fin Ym;++i)if(fin[i].Kk>fin[bi].Kk)bi=i;Z7>ord(N)Xc ci=bi;Uf=N;k>=1;--k){ord[k-1]=K9[k][ci].Ww;ci=K9[k][ci].Xv;}Zd ord;}Vn Zz=Un;Zb it=0;it<5&&Zv<Z3;++it Qj Wm=Qr+(U3?s.G:K5.G));Z5 p=solveLinear(Wm,Zz)Zq p.Xt)Xg ll c=Uy Vn prevBest=U7;Qn(s,p)Zq c>B)Zz=Y2 1e6,Zz*2.5+0.5);Vk Zz>Un)Zz=Xj Un,0.5*(Un+Zz));Vk it>=1&&fabs(U7-prevBest)<Wi)Xg}}Zc main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Vi TL=atof(envs("ROUTE_TL","4.75"));RNG Vb(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);readAll();N Pg;L0=Xu;B=Xu;Qv.U5(N);O.U5(N);T8.U5(N);POUT.U5(N);T9=0;Vd){Qv[i]=readReal();O[i]=Xu;T8[i]=Xu;POUT[i]=Xu;T9+=Qv[i];Cs+=T8[i]*L0+O[i]*POUT[i];}SR.assign(Zx)N*N,0)Pw]=Y2 Bw,100000u)Pw]|=Y2 Bw,1000u)<<17;Zc M Pg;Uz.W0,{});V2.W0,{})Yz e=0;e<M;e++Wx Pg-1,v Pg-1;Ur.Kw;Cf.Zm u);}lo.U5(N);hi.U5(N);Vd){lo[i]Pg-1;hi[i]Pg-1;}U=T9+100.0*(H4);Xk=Un/Cc)B;C9;Vd)B4}Vn maxRowS Q1 Ui<N;a++Qj m Q1 Hv<N;b++)m=Xj m,sv(Qq);maxRowS+=m;}L6=Xj Un,T9+0.7*maxRowS);toll=.15;slotPrices();K4(Un/L6);U1;Ci>Q6;Z7>edf=Kt[](Zc,W4 Vt(v);}H8 edf.Xt||!X3(edf)){V1 none(N,0);edf.clear();edfFrom(none,0,&edf);}Pi"edf",edf}H8 N>1)Pi"sidney",Q5(sidneyOrder
(Y2 TL*0.14,Zv+0.55)))}H8 N>1)Pi"nn",Kt[](Zc Xz,W4 Xz<0?1e-9*Vt(v):wEdge(Ph;})})Vn Qu=Pb(N>1&&N<=600)Pi"cc",Q5(cycleCoverPath(Qu))}H8 N>10)jointSeeds(Q6,Vb,TL*0.13);Zp Jm;Yr have=Zo Za bestSeedF=-Z9;ll We=numeric_limits<ll>::Xj)Zi Z5&[name,p]:Q6 Xa!X3(p))Zf ll c=Uy Vn f=scoreF(p);Yr better=!have||(c<=B&&(We>B||f>bestSeedF))||(c>B&&We>B&&c<We)Zq better){Jm.Wf p);have=Kz;bestSeedF=f;We=c;}Vc!have Xa!X3(edf))Zd 1;Jm.Wf edf);}Ys(Jm);Yr exact=N<=10&&smallSearch(Jm,TL*0.8)Zq N>=2&&!exact){exactBudget(Jm);exactWindowDP(Jm,Y2 TL*0.25,Zv+0.45)H8 Jm.Y8>B){Hg(Jm,Vb,7,1,1e10,TL*0.2)Yz Jp=0;Jp<8&&Jm.Y8>B&&Zv<TL*0.18;++Jp)mergeChains(Jm,Vb,0,N,1e6)Yz restart=0;Jm.Y8>B&&Zv<TL*0.96;++restart){Zp Tj=Jm;if(restart%3==1){Zh Z5&p=Q6[Zt(Q6 Ym)].Xv;if(X3(p))Tj.Wf p);}budgetPhase(Tj,Vb,Y2 TL*0.96,Zv+TL*0.065)H8 Tj.Y8<Jm.Y8)Jm=Jx(Tj)Zq Jm.Y8>B)Hg(Jm,Vb,7,1+Zt(5),1e10,TL*0.96);}}Ys(Jm);{Zc mobility=0;U4)mobility+=hi[i]-lo[i]Vn cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;anneal(Jm,Vb,TL*(N<50?.962:cutoff),.7);Jm=U3?Jm:K5;if(N>=50&&!U3 Qj tm=Zv Zq Hn)Ck.945,tm+TL*0.05));buildNetEdges()Vn preBF=U7;Ze Band w;w.apply(Jm,Vb,TL*.98)Zq Hn&&U7>preBF+Wi&&Zv<TL*.990){Jm=K5;Ck.992,Zv+TL*0.015),C8,Hn-960));}}}Zp s=U3?Jm:K5;polish(s,TL*0.994)Zq!U3&&Zv<TL){s=K5;polish(s,TL);}}Qx&out=U3?Jm.p:K5.p;string buf Qg){buf+=to_string(out[Bb?H4-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;}
