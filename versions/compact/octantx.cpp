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
#define Zi uint32_t
#define Zj ;for(
#define Zk State&s
#define Zl junction
#define Zm push_back(
#define Zn WindowPenalty
#define Zo unsigned
#define Zp ;if(
#define Zq false;
#define Zr State
#define Zs shortlist
#define Zt rng.range
#define Zu uint64_t
#define Zv pressure
#define Zw elapsed()
#define Zx (size_t
#define Zy s.p
#define Zz size_t
#define Z0 best
#define Z1 range
#define Z2 deadline
#define Z3 price
#define Z4 auto
#define Z5 s.invQG
#define Z6 Ze inline
#define Z7 Zg<Zc
#define Z8 numeric_limits<Za>::infinity()
#define Z9 Zb v=0;v<N;
#define Ya Zb i=0;i
#define Yb ){Zc
#define Yc Zd Zq
#define Yd Ze void
#define Ye Zb u=0;u<N;u++)
#define Yf Zb u=0;u<N;u++
#define Yg [505]
#define Yh Zk,Zh Move&m
#define Yi s.pos
#define Yj offerBest(s);
#define Yk Zb k=0;k
#define Yl .size()
#define Ym begin()
#define Yn s.PO
#define Yo Zb u=0;u<N;
#define Yp struct
#define Yq offerBest
#define Yr bool
#define Ys Zd true;
#define Yt next
#define Yu void
#define Yv count
#define Yw Zh Zk
#define Yx s.PP
#define Yy width
#define Yz Zn::distance
#define Y0 min(
#define Y1 ){if(
#define Y2 precedenceBlock(s
#define Y3 else
#define Y4 recent
#define Y5 while(
#define Y6 (Zc a,Zc b
#define Y7 prefix
#define Y8 sizeof(Zc)
#define Y9 Zb j=0;j
#define Xa Zb a=0;a
#define Xb cost
#define Xc weight
#define Xd ;Zc
#define Xe IN[IP]>='0'&&IN[IP]<='9')
#define Xf right
#define Xg max(
#define Xh break;
#define Xi 524287)
#define Xj Yb a=m.a,b=m.b,c
#define Xk value
#define Xl side
#define Xm impossible
#define Xn [&](Zc
#define Xo INV_B
#define Xp __builtin_ctzll
#define Xq diff
#define Xr fraction
#define Xs mainPass
#define Xt empty()
#define Xu readInt()
#define Xv )Zf Zc
#define Xw Zy[k]
#define Xx second
#define Xy m.type
#define Xz start
#define X0 front
#define X1 last
#define X2 left
#define X3 validOrder
#define X4 int16_t
#define X5 preferred
#define X6 forbidden
#define X7 RNG&rng
#define X8 total
#define X9 }if(
#define Va rng.Yt()
#define Vb rng
#define Vc frac
#define Vd iters
#define Ve 131071)
#define Vf scale
#define Vg Ze Za
#define Vh ;Za
#define Vi Ze Zc
#define Vj Zh Za
#define Vk Y3 if(
#define Vl Zb v:succ
#define Vm delta
#define Vn netEdgeTotal
#define Vo Zb k
#define Vp ;Zb
#define Vq &65535
#define Vr applyMove(s,m)
#define Vs Zb u:pred[v]
#define Vt mask
#define Vu >>17)
#define Vv m.a
#define Vw hi[v]
#define Vx smithRatio
#define Vy before
#define Vz m.c
#define V0 Ya<N;i++
#define V1 accepted
#define V2 Yi[v]
#define V3 clamp(
#define V4 Zg<char>
#define V5 Move
#define V6 coalFwd
#define V7 constexpr Zc
#define V8 s.at
#define V9 lo[v]
#define Ua deltaBlock(s,m)
#define Ub x=Zy[a],y=Zy
#define Uc Z9 v++)if
#define Ud Zh Zc
#define Ue PIN[v]
#define Uf deltaF(s,m
#define Ug key
#define Uh )Zf Za
#define Ui (IN[IP++]-'0')
#define Uj dGi;s.Ei+=m.dEi;s.syncGE(
#define Uk 1.0
#define Ul coalBwd
#define Um units
#define Un chain
#define Uo Za Z3,Za Zv
#define Up Yn[b]-Yn[a]
#define Uq .001+38*Y0.01,Z5)
#define Ur invT
#define Us __builtin_ctz
#define Ut Zy[i
#define Uu prepareIncoming()
#define Uv -0.002*rv
#define Uw Yx[b]-Yx[a]
#define Ux fullCost(p)
#define Uy prevDepth
#define Uz makeCandidates()
#define U0 r.Z1
#define U1 IN[IP]==
#define U2 BEST.p.Xt
#define U3 Ya<N;++i
#define U4 resize
#define U5 BEST_F
#define U6 freeAll
#define U7 multiplier
#define U8 reject
#define U9 memory0
#define Wa tokens
#define Wb offset
#define Wc fill_n
#define Wd bestSeedCost
#define We u][v]
#define Wf 1e-12
#define Wg order
#define Wh depth
#define Wi carry
#define Wj slope
#define Wk feasibleSamples
#define Wl Z6 Yr
#define Wm (Zc)
#define Wn Vo=a;k<b;k++
#define Wo pred
#define Wp ;}Zc
#define Wq len
#define Wr m.b
#define Ws BADN
#define Wt coin
#define Wu cells
#define Wv first
#define Ww init(
#define Wx >>32)
#define Wy Z9++v
#define Wz assign(N
#define W0 win.X8
#define W1 k+1]
#define W2 a,b)
#define W3 Zc v){Zd
#define W4 i][j]
#define W5 Xb+=m.dC;s.Gi+=m.Uj)
#define W6 rebuild
#define W7 .000002
#define W8 costPrice
#define W9 incumbent
#define Qa candidate
#define Qb 1ULL<<
#define Qc .jobs
#define Qd ){Za
#define Qe Vb.uni()
#define Qf ;Yk<N;k++
#define Qg rank
#define Qh swap
#define Qi gap
#define Qj hi[u]
#define Qk considerRoute
#define Ql end()
#define Qm m.dGi
#define Qn m.dEi
#define Qo Y4.Yv
#define Qp Uk/Xg Uk,Qsum
#define Qq (e&Xi*.001*Z5
#define Qr ;Zi e=Zl[x][y]
#define Qs memcpy
#define Qt pos
#define Qu row
#define Qw coverBound
#define Qx credit
#define Qy parent
#define Qz Zh Z7>
#define Q0 ;memmove(p
#define Q1 v=Y4.Yt[u]
#define Q2 >>19)
#define Q3 cutoff=Xg 0.,ans.Ug-noise)-center
#define Q4 bits
#define Q5 repairToward
#define Q6 seeds
#define Q7 alpha
#define Q8 prior
#define Q9 .001
#define Ja feasibleMove
#define Jb altered
#define Jc distance
#define Jd from
#define Je prev
#define Jf shift
#define Jg dueOrder
#define Jh layer
#define Ji selected
#define Jj Ze Yr
#define Jk Yb u
#define Jl Zc((
#define Jm Vz+1
#define Jn O[v]
#define Jo )Zh{Zd
#define Jp cur
#define Jq s,m)
#define Jr alternatives(s);Uz;initQ(Zs);Uu
#define Js pass
#define Jt edgeScale
#define Ju extension
#define Jv span
#define Jw nextMerge
#define Jx available
#define Jy mustFresh
#define Jz nxtL
#define J0 ++Yb
#define J1 m.dC
#define J2 Y6){Zd
#define J3 Zy.data()
#define J4 Xn i,Zc j
#define J5 s,Vb,m
#define J6 refreshValues(s);refreshBad(s)
#define J7 v=0;Y5 Xe v=v*10
#define J8 x=Zy[p1],y=Zy[p2
#define J9 PREFN
#define Ka nth_element
#define Kb short
#define Kc netEdgeFreq
#define Kd netStrength
#define Ke job
#define Kf Ze Z7
#define Kg Zh Yh
#define Kh lo[u]
#define Ki u,v)
#define Kj r.Yt()
#define Kk Zj Zz i=0;i
#define Kl ;Zh Zi M=0x1FFFFu;Qm=Jl n1&M)
#define Km 56&15)<activeP&&na)u=active[(
#define Kn val
#define Ko Mask
#define Kp true;
#define Kq Yi[u]
#define Kr y==x||y==x+1)Yc
#define Ks changed
#define Kt ranking
#define Ku choices
#define Kv scheduleBy(
#define Kw (Zi)
#define Kx Zm v)
#define Ky .002*rv
#define Kz Zk,Zn&w
#define K0 flow
#define K1 remCount
#define K2 lambda
#define K3 precedenceSwap
#define K4 edgePrices
#define K5 BEST
#define K6 scal
#define K7 gain
#define K8 trace
#define K9 high
#define Ha unit
#define Hb generation
#define Hc minbin
#define Hd improved
#define He costWeight
#define Hf frontierSearch
#define Hg ~0ULL
#define Hh back()
#define Hi template<class
#define Hj i+1
#define Hk net.n
#define Hl Xs&&Zs
#define Hm p[k]
#define Hn N;++k
#define Ho crossed[u]
#define Hp bitOf[k]
#define Hq pair<Zc,Zc
#define Hr b=0;b
#define Hs temp+(b-a)
#define Ht Yb p1=Vv,p2=Vz
#define Hu V5 m Zp!propose(J5)Uh d=Uf
#define Hv Za)Gi*0.001;E=(Za)Ei*0.001
#define Hw ;Qn=Jl n1 Vu+(n2 Vu+(n3 Vu
#define Hx Qn+=Jl t Vu+(z Vu)-Jl l Vu
#define Hy Wi>=0?Wi:coins[Va&4095]/Ur
#define Hz win
#define H0 )Zp
#define H1 >>16
#define H2 )if(
#define H3 N-1
#define H4 ){Z4
#define H5 =0;Zb
#define H6 [i])
#define H7 (branch?Xx:Z0)
#define H8 seen
#define H9 soft
#define La Xg 0
#define Lb s.Xb
#define Lc ]Zp v<0)Yc
#define Ld Yw,RNG&r,V5&m
#define Le Kg Xj=Vz,lenA=b-a,lenB=c
#define Lf ANC_W
#define Lg indeg
#define Lh bid
#define Li place
#define Lj fresh
#define Lk merit
#define Ll chainStep
#define Lm ==0
#define Ln Z6 Za
#define Lo Za Z2
#define Lp Yc Zc
#define Lq dest]
#define Lr std::move
#define Ls ;}Y3
#define Lt refresh(s
#define Lu Zy.Ym
#define Lv Z3,Zv
#define Lw tableQ[u]
#define Lx ;Xa<N;
#define Ly -Jl o1 Vu+(o2 Vu+(o3 Vu
#define Lz Zc(PIN H6,X4(lo H6,X4(hi H6
#define L1 J0 w=La,Xg LOK[j]-sh,HIK
#define L2 Wr-Vv,y=Jm-Wr,t Yg Zp x
#define L3 Zp t>Z2)Xh Za Vc=(t-Xz)
#define L4 fullGEi(Zy,s.Gi,s.Ei);s
#define L5 PIN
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
#define Tk closeWindows
#define Tl reflect
#define Tm stride
#define Tn touched
#define To attempt
#define Tp logq(G
#define Tq 0;Za
#define Tr tax[We
#define Ts minv[j]
#define Tt )Zf if(
#define Tu invQ[v]
#define Tv a<0||b
#define Tw Vv=a;Wr
#define Tx Un[1]Qc
#define Ty Uc(rem[v]
#define Tz w[Zx)a*n+nxt
#define T1 ;mx=Xg mx,w);sum+=w*Xc
#define T2 rev
#define T3 syncGE(
#define T4 -Yn
#define T5 BADA[U0(Ws)]
#define T6 p+x,Y8*y)
#define T7 s.W6(Vv,Vz);
#define T8 res[x]+Lh[y]
#define T9 SR[Zx)a*N+b]
#define Ba H3;i>=0;i--Jk=topo[i]
#define Bb Qm+=Jl t&Ve+(z&Ve)-Jl
#define Bc succ
#define Bd Qsum
#define Be 0.0
#define Bf mirrored
#define Bg canBeAdj
#define Bh priority
#define Bi incoming
#define Bj smithWithin
#define Bk base
#define Bl copy
#define Bm trust
#define Bn cheapest
#define Bo crossVal
#define Bp shock
#define Bq timeoutR
#define Br bound
#define Bs size
#define Bt Qr;Zd T8-Qq+(e Q2*W7;
#define Bu ratio
#define Bv __builtin_popcountll
#define Bw need
#define Bx begin
#define By earliest
#define Bz mustBitMask
#define B1 Zc k
#define B2 -Yx
#define B3 Yg Yg
#define B4 readMilli()
#define B5 Zg<Za
#define B6 0;Zc
#define B7 indexRows()
#define B8 Yw,X7
#define B9 BESTV[a]
#define Ca sv(W2*Z5
#define Cb Zl[a][b]
#define Cc Xj=m.j,d=Jm
#define Cd w=0;w<W;w++
#define Ce data0[i]={Zc(O H6,Lz
#define Cf Kk<q Yl;i++)for(Z4&e
#define Cg t,Y8*x)Ls{Qs(t,T6 Q0
#define Ch ctx
#define Ci add
#define Cj ans
#define Ck }Yd
#define Cl (Za
#define Cm skipWs()
#define Cn &&Qo>=4
#define Co (Vd&8191)Lm
#define Cp Zg<pair<string,Z7>>
#define Cq net.solve(Jp,Y0 TL*
#define Cr ++Js){U3 Qd Z0=-1e6
#define Cs e.cap>Wf&&lvl[e.to]
#define Ct Jl o1&M)+(o2&M)+(o3
#define Cu [i]-res[j]:Xc[W4-Lh
#define Cv Yc Xy=2;Tw=b;Vz=d-1
#define Cw ;Bb l&Ve+(h&Ve);Hx+
#define Cx anchorCost
#define Cy loss
#define Cz PREF
#define C0 pool
#define C1 seed
#define C2 bias
#define C3 estimateT0
#define C4 backup
#define C5 center
#define C6 counts
#define C7 __builtin_popcount
#define C8 Yb v
#define C9 ;X9
#define Pa propagateWindows()
#define Pb 0;if
#define Pc };Yp
#define Pd 1;if
#define Pe w.Y7
#define Pf Zw>=Z2
#define Pg =Wm Xu
#define Ph X1,v)
#define Pi Q6.Zm{
#define Pj k-1]
#define Pk t-1]
#define Pl Ut-1]
#define Pm w.Vm(s
#define Pn (k<64?a:b)
#define Po ready.push({Vw,v})
#define Pp *Xo,-0.5*Vf,2.0*Vf
#define Pq Vp Xl=0;Xl<2;Xl J0
#define Pr J2(Tv<0)?Be:Cl)(T9
#define Ps Y1!(k&3)&&Zw>Ti)Xh
#define Pt p=J3+Vv,x=L2<y){Qs
#define Pu x=Js%2?Lh[i]:res[i
#define Pv ;Zi l=sr(x,v),h=sr
#define Pw ,z=sr(y,v)Cw(h Vu)
#define Px j L1[j]+sh))T1[j];
#define Py Kk<Zx)N*N;i++)SR[i
Yp RNG{Zu s;explicit RNG(Zu x):s(x?x:88172645463325252ULL){}Zu Yt(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Za uni(){Zd(Yt()>>11)*(Uk/9007199254740992.0)Wp Z1(Zc n){Zd Wm(((Yt()Wx*(Zu)Kw n)Wx;}};Ze Zh char*envs(Zh char*k,Zh char*d){Zh char*v=getenv(k);Zd v?v:d;}Ze V4 IN;Ze Zz IP=0;Yd readAll(){IN.U4(1<<22);Zz Wq=0 Zj;;Y1 Wq==IN Yl)IN.U4(IN Yl*2);Zz r=fread(IN.data()+Wq,1,IN Yl-Wq,stdin)Zp r==0)Xh Wq+=r;}IN.U4(Wq);IN.Zm 0);Ck Cm{Y5 IN[IP]&&(U1' '||U1'\n'||U1'\r'||U1'\t'||U1'\v'||U1'\f'))IP++;}Ze ll Xu{Cm;ll J7+Ui;Zd v;}Ze Zi B4{Cm;Zi J7+Kw Ui;v*=1000;if(U1'.'){IP++;Zi Vf=100;Y5 Xe{v+=Vf*Kw Ui;Vf/=10;}}Zd v;}Vg readReal(){Cm Vh J7+Ui Zp U1'.'){IP++Vh f=0.1;Y5 Xe{v+=Ui*f;f*=0.1;}}Zd v;}Vi N;Ze ll L0,B;Ze B5>Qv;Ze Zg<ll>O,L5,POUT;Ze Zg<Zi>SR;Ze Zg<Z7>>Bc,Wo;Kf>lo,hi;Vg Bd,U;Z6 Zi sr J2(Tv<0)?0u:T9;}Ln sv Pr&0x1FFFFu)*0.001;}Ln rv Pr Vu*0.001;}Ln logq(Za G){Zd U==0?Be:log(Xg Bd+G,Wf));}Vg Xo=Uk;Ln dlogqFast(Za G,Za invQG,Za dG Y1 U==0)Zd Be;if(invQG>Uk||Bd+G+dG<Uk)Zd Tp+dG)-Tp)Vh x=dG*invQG;if(x>=0.05||x<=-0.05)Zd Tp+dG)-Tp);Zd x*(Uk-x*(0.5-x*(Uk/3.0-x*0.25)));}Ln fastAccept(Za z Qd zc=z>-20.0?z:-20.0;zc=zc<Be?zc:Be;int32_t Q4=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Qs(&r,&Q4,sizeof r)Vh v=z>-20.0?Cl)r:Be;Zd z>=Be?Uk:v;}Jj Bf;Ze ll Cx;Ze ll fullCost(Qz&p){ll Ch=0,c=Cx;Zb a:p){c+=L5[a]*Ch;Ch+=O[a];}Zd c;Ck fullGEi(Qz&p,ll&Gi,ll&Ei){Gi=Ei=0;Yk+1<N;k++){Zi v=SR[Zx)Hm*N+p[W1];Gi+=v&0x1FFFFu;Ei+=v>>17;}Ck fullGE(Qz&p,Za&G,Za&E){ll Gi,Ei;fullGEi(p,Gi,Ei);G=(Hv;}Vg scoreF(Qz&p Qd G,E;fullGE(p,G,E);Zd Tp)-Cl)Ux/Cl)B-0.002*E;}Jj X3(Qz&p Y1(Zc)p Yl!=N)Yc Z7>Qt(N,-1)Qf Y1 Hm<0||Hm>=N||Qt[Hm]!=-1)Yc Qt[Hm]=k;}Ye{if(Qt[u]<Kh||Qt[u]>Qj)Yc Vl[u]H2 Qt[u]>=Qt[v])Yc}Ys}Yp Data{Zc o,p;X4 e,l;};Ze Data data0 Yg;Kf>topo;Vi Lf=0;Ze Zg<Zu>L6,L7;Wl isAnc J2(L6[Zx)a*Lf+(b>>6)]>>(b&63))&1ULL;}Wl hasInter Y6){Zh Zu*da=&L7[Zx)a*Lf],*ab=&L6[Zx)b*Lf]Vp w=0;w<Lf;++w)if(da[w]&ab[w])Ys Yc}Wl Bg J2 a!=b&&!isAnc(W2&&Xg lo[a]+1,lo[b])<=Y0 hi[a]+1,hi[b])&&!hasInter(W2;Ck Pa{Z7>Lg(N,0);Ye Vl[u])Lg[v]++;topo.clear();Z7>st;Ye if(!Lg[u])st.Zm u);Y5!st.Xt Jk=st.Hh;st.pop_back();topo.Zm u);Vl[u]H2--Lg[v]Lm)st.Kx Wp W=(N+63)/64;Lf=W;Zg<Zu>desc(Zx)N*W,0),anc(Zx)N*W,0)Vp i=Ba;Vl[u]){desc[Zx)u*W+v/64]|=Qb(v%64)Vp Cd)desc[Zx)u*W+w]|=desc[Zx)v*W+w];}}V0 C8=topo[i]Vp u:Wo[v]){anc[Zx)v*W+u/64]|=Qb(u%64)Vp Cd)anc[Zx)v*W+w]|=anc[Zx)u*W+w];}}L6=anc;L7=desc;Z4 members=[&](Zh Zg<Zu>&bs,Zc u){Z7>out;Zb Cd){Zu x=bs[Zx)u*W+w];Y5 x Yb b=Xp(x);out.Zm w*64+b);x&=x-1;}}Zd out;}Vp round=0;round<4;round++){Yr Ks=Zq Zb i=Ba;Z7>d=members(desc,u)Zp d.Xt)Zf Z7>hs;Zb v:d)hs.Zm Vw);sort(hs.Ym,hs.Ql)Xd Z0=Qj Zj Zz k=0;k<hs Yl;k++)Z0=Y0 Z0,hs[k]-Wm(k+1)H0 Z0<Qj){Qj=Z0;Ks=Kp}}V0 C8=topo[i];Z7>a=members(anc,v)Zp a.Xt)Zf Z7>ls;Zb u:a)ls.Zm Kh);sort(ls.rbegin(),ls.rend())Xd Z0=V9 Zj Zz k=0;k<ls Yl;k++)Z0=Xg Z0,ls[k]+Wm(k+1)H0 Z0>V9){V9=Z0;Ks=Kp}X9!Ks)Xh}}Jj edfFrom(Zh V4&L8,Zc Xz,Z7>*out=nullptr){Z7>Lg(N,0);Ye if(!L8[u])Vl[u])Lg[v]++;Zg<Z7>>bucket(N+1);priority_queue<Hq>,Zg<Hq>>,greater<Hq>>>ready;Z4 release=Xn v,B1 Y1 V9<=k)Po;Y3 bucket[V9].Kx;};Ye if(!L8[u]&&Lg[u]Lm)release(u,Xz);Vo=Xz;k<N;k++){Zb v:bucket[k])Po;bucket[k].clear(H0 ready.Xt)Yc Z4[h,v]=ready.top();ready.pop(H0 h<k)Yc if(out)out->Kx Vp w:Bc[v]H2--Lg[w]Lm)release(w,k+1);}Ys}Hi Priority,class OnPick>Kf>L9(Priority Bh,OnPick onPick){Z7>Bi(N),due(N),Wg;V4 L8(N);Wy){Bi[v]=Wo[v]Yl;++due[Vw];}Yk<Hn Yb Yv=0,cut=k Zj;cut<N;++cut){Yv+=due[cut]Zp Yv>=cut-k+1
)Xh}Zc Z0=-1,X1=k?Wg.Hh:-1;Za Xk=-Z8;Wy Y1 L8[v]||Bi[v]||V9>k||Vw>cut||Vw<k Uh x=Bh(Ph Zp x>Xk){Z0=v;Xk=x;}X9 Z0<0)Zd{};Wg.Zm Z0);L8[Z0]=1;--due[hi[Z0]];Vl[Z0])--Bi[v];onPick(Z0);}Zd Wg;}Kf>Kv Zh function<Za(Zc,Zc)>&Bh){Zd L9(Bh,[]Wm{});}Kf>Q5(Qz&desired){Z7>Qg(N)Qf)Qg[desired[k]]=k;Zd Kv Xn,W3-Cl)Qg[v];});}Vg Ta=Uk;Ln wEdge J2 sv(W2-0.002*Ta*rv(W2;}Vg Vx(W3 Jn==0?1e18:Cl)Ue/Cl)Jn;}Yp Dinic{Yp E{Zc to;Za cap;Zc T2;};Zg<Zg<E>>g;Z7>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Yu Ci Y6,Za c){g[a].Zm{b,c,Wm g[b]Yl});g[b].Zm{a,0,Wm g[a]Yl-1});}Yr bfs(Zc s,Zc t){fill(lvl.Ym,lvl.Ql,-1);lvl[s]=0;Z7>q{s}Cf:g[q[i]]H2 Cs<0){lvl[e.to]=lvl[q[i]]+1;q.Zm e.to);}Zd lvl[t]>=0;}Za dfs(Zc v,Zc t,Za f Y1 v==t)Zd f;Zb&i=it[v];i<Wm g[v]Yl;i++){E&e=g[v][i]Zp Cs==lvl[v]+1 Qd d=dfs(e.to,t,Y0 f,e.cap)H0 d>Wf){e.cap-=d;g[e.to][e.T2].cap+=d;Zd d;}}}Zd 0;}Za K0(Zc s,Zc t Qd f=0;Y5 bfs(s,t)){fill(it.Ym,it.Ql,0);Y5 Za d=dfs(s,t,1e300))f+=d;}Zd f;}V4 sourceSide(Zc s){V4 H8(g Yl,0);Z7>q{s};H8[s]=1 Cf:g[q[i]]H2 e.cap>Wf&&!H8[e.to]){H8[e.to]=1;q.Zm e.to);}Zd H8;}};Kf>Bj(Zh V4&inSet){Z7>X2(N,0);Uc(inSet[v])Vs)if(inSet[u])X2[v]++;priority_queue<pair<Za,Zc>>pq;Uc(inSet[v]&&!X2[v])pq.push({Vx(v),-v});Z7>out;Y5!pq.Xt C8=-pq.top().Xx;pq.pop();out.Kx Vp w:Bc[v]H2 inSet[w]&&--X2[w]Lm)pq.push({Vx(w),-w});}Zd out;}Kf>sidneyOrder(Lo){V4 rem(N,1)Xd K1=N;Z7>out;Y5 K1>0&&Zw<Z2){Z7>avail;Ty){Yr ok=Kp Vs)if(rem[u]){ok=Zq Xh}if(ok)avail.Kx Wp zero=-1;Zb v:avail)if(Jn==0){zero=v;Xh}if(zero>=0){out.Zm zero);rem[zero]=0;K1--;Zf}Zc bestV=avail[0]Vp v:avail)if(Vx(v)>Vx(bestV))bestV=v;V4 A(N,0);A[bestV]=1;Za K2=Vx(bestV),Vf=1;Ty)Vf+=Ue+K2*Jn Vp iter=0;iter<40;iter J0 s=N,t=N+1;Dinic d(N+2)Vh Qt=0;Ty Qd w=Ue-K2*Jn Zp w>0){d.Ci(s,v,w);Qt+=w;}Vk w<0)d.Ci(v,t,-w)Vp u:Wo[v]H2 rem[u])d.Ci(v,u,1e300);}Za f=d.K0(s,t)Zp Qt-f<=1e-9*Vf)Xh V4 Xl=d.sourceSide(s),C(N,0)Vh sp=0,so=B6 cnt=0;Ty&&Xl[v]){C[v]=1;sp+=Ue;so+=Jn;cnt++C9!cnt||so<=0)Xh Za nl=sp/so;if(nl<=K2*(1+Wf))Xh K2=nl;A=C;}Z7>part=Bj(A)Vp v:part){out.Kx;rem[v]=0;K1--;}X9 K1>0)Zb v:Bj(rem))out.Kx;Zd out;Ck jointSeeds(Cp>&Q6,X7,Lo){Zg<ll>extra(N*N),initial(N);Yo++u)Wy){ll inversion=Xg 0LL,Jn*L5[u]-O[u]*Ue);extra[u*N+v]=inversion;initial[v]+=inversion;}Vj prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zj Za Z3:prices Y1 Zw>Z2)Xh Z4 Cy=initial;Z4 Xk=Xn X1,W3 wEdge(Ph/Ta-Z3*Za(Cy[v])/B+0.04*Qe/N;};Z4 picked=Xn u){Wy)Cy[v]-=extra[u*N+v];};Z4 Wg=L9(Xk,picked)Zp X3(Wg))Pi"joint",Lr(Wg)});}}Kf>assignment(Zh B5>&w,Zc n,Za sign){Vj INF=Z8;B5>u(n+1,0),v(n+1,0),minv(n+1);Z7>p(n+1,0),way(n+1,0);V4 used(n+1)Vp i=1;i<=n;i++){p[0]=i;Zc j0=0;fill(minv.Ym,minv.Ql,INF);fill(used.Ym,used.Ql,0);do{used[j0]=1;Zc i0=p[j0],j1=Tq Vm=INF;Vj*Qu=&w[Zx)(i0-1)*n]Vp j=1;j<=n;j++H2!used[j]Qd Jp=sign*Qu[j-1]-u[i0]-v[j]Zp Jp<Ts){Ts=Jp;way[j]=j0;X9 Ts<Vm){Vm=Ts;j1=j;}}Y9<=n;j++H2 used[j]){u[p[j]]+=Vm;v[j]-=Vm Ls Ts-=Vm;j0=j1;}Y5 p[j0]!=0);do{Zc j1=way[j0];p[j0]=p[j1];j0=j1;}Y5 j0);}Zd p;}Kf>cycleCoverPath(Za&Qw Yb n=N+1;Vj FORBID=-1e7;B5>w(Zx)n*n,FORBID)Lx a++)Zb Hr<N;b++Y1!Bg(W2)Zf w[Zx)a*n+b]=wEdge(W2;}Z9 v++Y1 V9==0)w[Zx)N*n+v]=Pb(Vw==H3)w[Zx)v*n+N]=0;}Z4 p=assignment(w,n,-1);Z7>nxt(n)Vp j=1;j<=n;j++)nxt[p[j]-1]=j-1;Qw=0;Xa<n;a++)Qw+=Tz[a]];Z7>cyc(n,-1);Z4 label=[&](){fill(cyc.Ym,cyc.Ql,-1)Xd c H5 s=0;s<n;s++H2 cyc[s]<0 Yb x=s;Y5 cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;}Zd c;}Xd ncyc=label();Y5 ncyc>1 Qd Z0=-Z8;Zc ba=-1,bb=-1;Xa<n;a++Qd wa=Tz[a]]Vp b=a+1;b<n;b++H2 cyc[a]!=cyc[b]Qd g=
Tz[b]]+w[Zx)b*n+nxt[a]]-wa-w[Zx)b*n+nxt[b]]Zp g>Z0){Z0=g;ba=a;bb=b;}}}Qh(nxt[ba],nxt[bb]);ncyc=label();}Z7>path;Zb x=nxt[N];x!=N;x=nxt[x])path.Zm x);Zd path;}Yp Zr{Z7>p,Qt;Zg<ll>PO,PP;ll Xb=0,Gi=0,Ei=Tq G=0,E=0,invQG=Uk;Yu T3){G=(Hv;invQG=(Bd+G>=Uk)?(Uk/(Bd+G)):2.0;}Yu Ww Qz&perm){p=perm;Qt.Wz,0);PO.Wz+1,0);PP.Wz+1,0);W6(0,H3);Xb=Ux;fullGEi(p,Gi,Ei);T3);}Yu W6(Zc a,Zc c){Vo=a;k<=c;k++){Qt[Hm]=k;PO[W1=PO[k]+O[Hm];PP[W1=PP[k]+L5[Hm];}}Za F(Jo Tp)-Cl)Xb*Xo-0.002*E Wp at(B1 Jo(k<0||k>=N)?-1:Hm;}Pc V5{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z6 Yu deltaBlock(Yw,V5&m Xj=Vz;Zc pa=V8(a-1),x1=Zy[a],xb=Zy[b-1],y1=Zy[b],yc=Zy[c],nc=V8(c+1);Zi o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Kl+(n2&M)+(n3&M))-Ct&M))Hw)Ly);ll OA=Up,PA=Uw,OB=Yn[c+1]T4[b],PB=Yx[c+1]B2[b];J1=OB*PA-OA*PB;}Wl precedenceBlock(Le-b+Pd(lenA<=lenB){Wn)Zb y:Bc[Xw]Yb q=Yi[y]Zp q>=b&&q<=c)Yc}}Y3{Vo=b;k<=c;k++)Zb x:Wo[Xw]Yb q=Yi[x]Zp q>=a&&q<b)Yc}}Ys}Wl feasibleBlock(Le-b+1;Wn)if(k+lenB>hi[Xw])Yc Vo=b;k<=c;k++H2 k-lenA<lo[Xw])Yc Zd Y2,m);}Z6 Yu applyBlock(Yh Yb*Pt(t,p,Y8*x)Q0,T6;Qs(p+y,Cg+y,p,Y8*x);Qs(p,t,Y8*y);}T7}Z6 Yu deltaSwap(Yw,V5&m Ht;Zc J8],a=V8(p1-1),b=Zy[p1+1],c=Zy[p2-1],d=V8(p2+1);Zi o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Kl+(n2&M)+(n3&M)+(n4&M))-Ct&M)+(o4&M))Hw+(n4 Vu)Ly+(o4 Vu);ll OM=Yn[p2]T4[p1+1],PM=Yx[p2]B2[p1+1];J1=(O[y]-O[x])*PM+O[y]*L5[x]+OM*L5[x]-O[x]*L5[y]-OM*L5[y];}Wl K3(Kg Ht,J8]Vp z:Bc[x]Yb q=Yi[z]Zp q>p1&&q<=p2)Yc}Zb z:Wo[y]Yb q=Yi[z]Zp q>=p1&&q<p2)Yc}Ys}Wl Tb(Kg Ht,J8]Zp hi[x]<p2||lo[y]>p1)Yc Zd K3(Jq;}Z6 Yu applySwap(Yh){Qh(Zy[Vv],Zy[Vz]);T7}Z6 Zc pickDist(X7 Y1 N<=1)Zd 1;Zu r=Va;Zi hi32=Kw(r Wx,lo32=Kw r;Zc lim=(lo32<3435973837u)?Y0 H3,12):(H3);Zd 1+Wm(((Zu)hi32*Kw lim)Wx;}Ze Zg<Z7>>X5;Kf>Cz,J9;Vg res Yg,Lh Yg,Xc B3,Q7,bPrice,Tc;Vi Wh;Vg tax B3,toll;Ze ll prof B3;Vi lowP Yg,highP Yg;Yd slotPrices(){Yf Yb l=0,n=0;ll a Yg;Uc(u!=v Y1 isAnc(Ki||Vw<=Kh)++l;Vk!isAnc(v,u)&&V9<Qj)a[n++]=Jn*L5[u]-O[u]*Ue;}sort(a,a+n);ll*p=prof[u];p[l]=0;Yk<n;++k)p[l+W1=p[l+k]+a[k]Xd x=lowP[u]=Xg l,Kh),y=highP[u]=Y0 l+n,Qj);ll Bk=*min_element(p+x,p+y+1);Vo=x;k<=y;k++)Hm-=Bk;}Ye Z9 v J0 l=Xg lowP[u],lowP[v]-1),r=Y0 highP[u],highP[v]-1)Zp l>r){Tr=1e5;Zf}Z4 f=Xn k){Zd prof[u][k]+prof[v][W1;};Y5 l<r Yb m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Y3 r=m;}Tr=Xo*f(l);}Ck K4(Za t){Q7=.72;bPrice=.55;Tc=.48;Wh=4;Yo++u)Wy)Xc[We=Bg(Ki?sv(Ki*t-Ky(Ki-toll*Tr:-1e9;Zb Js=0;Js<Wh;Cr,Xx=Z0;Y9<N;++j Qd q=Js%2?Xc[j]Cu[j]Zp q>Z0)Xx=Z0,Z0=q;Vk q>Xx)Xx=q;X9 Xx<-10)Xx=Z0<-10?0:Z0;Za&Pu];x=.55*x+.45*(bPrice*Xx+(1-bPrice)*Z0);}}Ck alternatives(Yw){Zb Js=0;Js<2;Cr;Y9<N;++j Y1 Yi[Js%2?i:j]==1+Yi[Js%2?j:i]Uh q=Js%2?Xc[j]Cu[j];Z0=Xg q,Z0)C9 Z0<-10 Uh&Pu];x=(x+Z0)*.5;}}Ck Uz{X5.Wz,{})Lx++a H4&Qu=X5[a]Vp Hr<N;++b)if(Bg(W2)Qu.Zm b)Xd Yv=Y0 24,Zc(Qu Yl));partial_sort(Qu.Ym,Qu.Ym+Yv,Qu.Ql,Xn x,Zc y){Zd Xc[a][x]-Q7*Lh[x]>Xc[a][y]-Q7*Lh[y];});Qu.U4(Yv);}Cz.assign(Zx)N*24,0);J9.Wz,0)Lx++a){J9[a]=Wm X5[a]Yl;Bl(X5[a].Ym,X5[a].Ql,Cz.Ym+Zx)a*24);}}Yp LinkHistory{Zc Yt Yg[16];Zo char C0 Yg[16][16],options Yg[16];Yu B7{V0)Y9<Yv;j J0 n=0;Yk<Yv;k++H2 Yt[i][k]>=0&&Yt[i][k]!=Yt[W4)C0[W4[n++]=k;options[W4=n;}}Zc alternative(Zc i,Zc j,Zo C1 Yb n=options[W4;Zd n?C0[W4[(C1*n)>>8]:j Wp Yv=0,slot=0;Yu save(Yw){U3)Yt[Ut]][slot]=V8(Hj);slot=(slot+1)&15;Yv=Y0 Yv+1,16);B7;}};Ze LinkHistory Y4;Vi V6 Yg,Ul Yg;Vi Bm Yg,active Yg,na;Vi rare,activeP;Vg conf,Q8;Yd updateCoalitions
(B8 Y1 N<4)Zd;Vg ev Yg,tmp Yg;Ya+1<N;++i Yb a=Ut],b=Ut+1];ev[i]=Ca Uv(W2 Xd freq=0;Y9<Qo;j++)freq+=Y4.Yt[a][j]==b;Bm[a]=freq;ev[i]+=conf*(Q9+40*Z5)*freq/16.;tmp[i]=ev[i];}na=0;Bm[Zy.Hh]=0;Y9<N;j++H2 Bm[j]<rare)active[na++]=j;Zc qidx=((H3)*58)/100;Ka(tmp,tmp+qidx,tmp+(H3))Vh thr=tmp[qidx]Xd Xz=0;U3 Y1 Hj==N||ev[i]<thr||i-Xz+1>=16||!Zt(16)){Vo=Xz;k<=i;++k){V6[Xw]=i-k+1;Ul[Xw]=k-Xz+1;}Xz=Hj;}}}Vi BADA Yg,Ws=0;Vg BESTV Yg;Yd refreshBad(Yw){Ze pair<Za,Zc>Ug Yg;Zc n=0;Yk+1<Hn Yb a=Xw,b=Zy[W1 Vh v=Ca Uv(W2;Ug[n++]={v-Xg v,B9)-Tc*Lh[b],a};}Ws=Xg 1,Y0 n,N/10));Ka(Ug,Ug+Ws-1,Ug+n);Ya<Ws;++i)BADA[i]=Ug[i].Xx;}Jj propose(B8,V5&m,Zo Zs=0){Zu r0=Va;Zi b0=Kw(r0 Wx,b1=Kw r0;if(N>=5&&b0<(Zs?3650722201u:2018634629u)Yb x=Wm(((Zu)b1*Kw N)Wx,y;{Ud xb=Yi[BADA[((b1 H1)*Kw Ws)H1]],msk=-Wm((Ws!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}Ud px=Zy[x];Zh Zi cs=Y0 Zs?Zs:24u,Kw J9[px]);Zu r1=Va Xd prefDir=Pb(Zs Cn&&(r1 Wx<1073741824u C8=Y4.Yt[px][Zt(Qo)Lc y=V2;}Vk!cs||Kw(r1 Wx<687194767u)y=Wm(((Zu)Kw r1*Kw N)Wx;Y3{Zi k1=1u+Kw(((Zu)Kw r1*cs)Wx Xd entry=Cz[Zx)px*24+Zt(Wm k1)];y=Yi[entry&0xFFFF];prefDir=(entry H1)&3;X9 Kr Zu r2=Va Xd glim=(Zs||Kw(r2 Wx<2576980378u)?Y0 6,N):N;Zc Qi=1+Wm(((Zu)Kw r2*Kw glim)Wx;Zh Yr lt=x<y;Yr sd=(r2&1ULL)!=Pb(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zp Zs&&((r2>>42)&7ULL)<3ULL Yb clen=sd?V6[Zy[y]]:Ul[px];Qi=clen Wp a1=sd?x+1:La,x-Qi+1),b1p=sd?y:x+1,c1=sd?Y0 H3,y+Qi-1):y-1;Zc b2=sd?Y0 x,y+Qi):Xg y+1,x-Qi+1);Xy=0;Vv=lt?a1:y;Wr=lt?b1p:b2;Vz=lt?c1:x;Ua;Ys}if(N>=3&&b1<1073741824u Yb p1=Zt(N),d=1+pickDist(Vb),p2=p1+d;if(p2>=N)Yc Xy=1;Vv=p1;Vz=p2;Wr=-1;deltaSwap(Jq;Ys}Zi rl=Kw(Va Wx Xd Wq=1+(rl>=2362232013u)+(rl>=3435973837u)Zp rl>=3951369912u)Wq=4+Zt(5)Xd d=pickDist(Vb),i=Zt(N);Zh Yr fw=(Va&1ULL)!=0;Xy=0;Vv=fw?i:i-d;Wr=fw?i+Wq:i;Vz=fw?i+Wq+d-1:i+Wq-Pd(Vv<0||Wr<=Vv||Vz<Wr||Vz>=N)Yc Ua;Ys}Wl four(B8,V5&m,Zc Yy,Zc C2){Zu r=Va Xd x=Zt(N),y Zp(r&7)<2&&Ws)x=Yi[BADA[Zt(Ws)]]Xd u=Zy[x]Zp(r&24)&&J9[u])y=Yi[Cz[24*u+Zt(1+Zt(Y0 12,J9[u])))]Vq];Vk(r&32)Cn Yb Q1[Zt(Qo)Lc y=V2 Ls y=Zt(N)Zp Kr Zc a=Y0 x+1,y),c=Xg x+1,y)Xd p=1+Zt(Yy),q=1+Zt(Yy)Zp(r&192)Lm)p=V6[Zy[y]],q=Ul[u]Zp((r>>12)&15)<(Zo)C2)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q Ls b=a+p,d=c+q;if(Tv>=c||d>N)Cv;m.j=c;Z4 cross=J4 Yb x=V8(i-1),y=V8(j-1),v=V8(i),w=V8(j)Pv(y,w),t=sr(x,w)Pw;};cross(a,c);cross(b,d);J1=(Yn[d]T4[b])*(Yx[c]B2[a])-(Yx[d]B2[b])*(Yn[c]T4[a]);Ys}Wl fourPrec(Kg Cc;Wn)Vl[Xw]H2 V2>=b&&V2<d)Yc Vo=c;k<d;k++)Zb v:Wo[Xw]H2 V2>=b&&V2<c)Yc Ys}Wl fourFeas(Kg Cc;Wn)if(k+d-b>hi[Xw])Yc Vo=c;k<d;k++H2 k+a-c<lo[Xw])Lp step=d-c-(b-a)Zp step)Vo=b;k<c;k++H2 k+step<lo[Xw]||k+step>hi[Xw])Yc Zd fourPrec(Jq;Ck fourApply(Yh Cc;Zc temp Yg;Z4 p=J3;Bl(p+a,p+b,temp);Bl(p+c,p+d,Hs)Q0+a+(d-c),p+b,(c-b)*Y8);Bl(temp,Hs,p+d-(b-a));Bl(Hs,Hs+(d-c),p+a);s.W6(a,d-1);}Wl Ja(Kg){Zd Xy==2?fourFeas(Jq:Xy==0?feasibleBlock(Jq:Tb(Jq;}Z6 Yu applyMove(Yh Y1 Xy==2)fourApply(Jq;Vk Xy==0)applyBlock(Jq;Y3 applySwap(Jq;s.W5;}Ln deltaF(Kg,Zc phase,Za Z3=Uk Y1 phase==0)Zd-Cl)J1*Xo;Vj v=dlogqFast(s.G,Z5,Cl)Qm*0.001)-Z3*Cl)J1*Xo-Cl)Qn*2e-6;Zd(Lb+J1>B&&J1>0)?-Z8:v;}Vg C3(B8,Zc phase Qd sum=B6 cnt H5 it=0;it<4000&&cnt<600;it++){Hu,phase)Zp d<0&&isfinite(d)){sum+=-d;cnt++;}}Zd cnt?(sum/cnt)/0.9:1e-6;}Ze Zr K5;Vg U5=-Z8;Jj Jb;Yd Yq(Yw Y1 Jb)Zd;if(Lb>B)Zd;Za f=s.F(H0 f>U5){U5=f;K5=s;}Ck budgetPhase(Zk,X7,Lo){Zr Bn=s;Za T0=C3(s,Vb,0),T=T0,Ur=Uk/T,Xz=Zw Zj long it=0;Lb>B;it++Y1(it&255)Lm Qd t=Zw L3/Xg 1e-9,Z2-Xz);T=T0*pow(1e-4,Vc);Ur=Uk/T;}Hu,0)Zp
d<0&&Qe>=fastAccept(d*Ur)Tt!Ja(Jq)Zf Vr Zp Lb<Bn.Xb)Bn=s;}s=Lr(Bn);}Yp Zn{Ze V7 X6=1000000;Yr U6=Zq Zc X8=0,Y7 Yg={},D Yg,U7 Yg;alignas(32)X4 LOK[528],HIK[528],Xc[528];Yu adjust(Yw){Yk<Hn Yb&w=U7[Xw];w=V3 w+(D[k]?2:-1),4,20);}Ww s);Yk<Hn)Y7[W1=Y7[k]+D[k];X8=Y7[N];}Vi Jc(Zc v,B1){Zd Xg{0,V9-k,k-Vw});}Yu refresh(Yw,B1 C8=Xw;LOK[k]=V9-k;HIK[k]=k-Vw;Xc[k]=U7[v];D[k]=Xc[k]*Jc(v,k);}Yu Ww Yw){Yk<Hn)Lt,k)Wp Vy(Zh V5&m Jo X8?Y7[Jm]-Y7[Vv]:0;}Hi Reject>Yr run(Zc Jd,Zc to,Zc sh,Zc&Xq,Reject&U8)Zh{Zb j0=Jd;j0<=to;j0+=16 Yb mx=0,sum=Pb(j0+15<=to){Zb j=j0;j<j0+16;Px}}Y3{Zb j=j0;j<=to;Px}X9 mx>8)Yc Xq+=sum;if(U8(Xq))Yc}Ys}Hi Reject>Zc Vm(Kg,Zc Td,Reject U8)Zh{if(U6)Zd 0;Ud a=Vv,b=Wr,c=Vz;if(Xy==2 Yb j=m.j,d=c+1,z=-Td Zp!run(a,b-1,d-b,z,U8)||!run(j,c,a-j,z,U8)||!run(b,j-1,d-j-b+a,z,U8))Zd X6;Zd z;X9 Xy Yb Ub[c],u=Jc(x,c),v=Jc(y,a)Zp Xg Ki>8)Zd X6;Zd Xc[a]*u+Xc[c]*v-D[a]-D[c]Wp Xq=-Td;if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)Zd X6 Zp!run(a,b-1,c-b+1,Xq,U8)||!run(b,c,a-b,Xq,U8))Zd X6;Zd Xq;}Yu Te(Kg,Zc Xq Y1 U6)Zd;Ud was=X8;X8+=Xq;Ud a=Vv,c=Vz;if(Xy==1){Lt,a);Lt,c)Ls Vo=a;k<=c;++k)Lt,k)Zp X8){Vo=was?a:0;k<=(was?c:H3);++k)Y7[W1=Y7[k]+D[k]Zp was&&Xq)Vo=c+2;k<=N;k++)Y7[k]+=Xq;}}};Vg rent;Ze Vj blend=0.253,alive=1.29,valuePrice=1.16;Ze Vj drop=2.4;Yd rerank(Yw,Zc u Yb i=Kq,Yv=Tq r=1./(Uq)Vh Ug[24],Vf=0.002+100.0*Z5;Zc*Qu=Cz.data()+24*u;Zb v:X5[u]Yb j=V2,p=V8(j-1)Vh join=sv(Ki*Z5 Uv(Ki,lost=sv(p,v)*Z5 Uv(p,v)Xd dv=Yz(v,i+(i<j)),du=Yz(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yn[j]T4[Hj],pm=Yx[j]B2[Hj];dCv=Jn*pm-Ue*om;dCu=om*L5[u]-pm*O[u]Ls{ll om1=Yn[Hj]T4[j+1],pm1=Yx[Hj]B2[j+1],om2=Yn[i]T4[j],pm2=Yx[i]B2[j];dCv=om1*Ue-pm1*Jn;dCu=O[u]*pm2-L5[u]*om2;}Za penV=Vf*Y0 0.5,0.06*dv)+V3 0.65*Za(dCv)Pp)Vh penU=Vf*Y0 0.5,0.06*du)+V3 0.65*Za(dCu)Pp)Xd entry=((penV<=penU?2:1)<<16)|v;Za forgone=p<0?0:lost-res[p]Vh Xk=join-rent*Tr-Tc*forgone-(1-Tc)*Lh[v]*Q7-Y0 penV,penU)-Vf*(0.25*abs(i-j)/N)Zp p>=0)Xk-=Q8*Vf*(Bm[p]/16.0)Zp v==X5[u].X0())Xk+=.35*Vf;Za z=join*r,reg=z-(Lh[v]+res[u])*r,di=abs(Hj-j),fee=r*Tr Vh pu=dCu*(r*Xo),pv=dCv*(r*Xo)Vh Li=V3 Y0 pu+.1*du,pv+.1*dv),-1.,3.)Vh Hz=.29*Y0 8.,.2*Y0 du,dv))-.74*Y0 1.,.2*du)-.54*Y0 1.,.2*dv)Vh Lj=1.9*z+3.02*reg-1.16*Xg 0.,reg)-1.18*forgone*r-1.37*Y0 1.,fee);Lj+=Hz-.4*Y0 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X5[u].X0());Lj-=alive*(p>=0?Bm[p]/16.:0.);Lj-=valuePrice*(.39*V3 pu,-1.,3.)+.25*V3 pv,-1.,3.)-.24*V3 Y0 pu,pv),-1.,2.)+.71*Li+.51*V3 Li,0.,2.));Xk=(1.-blend)*Xk*(r*4.9)+blend*Lj-drop*(Hj==j)Zp Hj!=j&&i!=j Qd top=-1e25;Zc Xl=0,Qi H5 h=0;h<2;h++Y1(h?dv:du)>8)Zf Zb n=1;n<=4;n J0 k=h?j+n:Hj-n;if(k<0||k>N||(i>j&&(k<=j||k>=Hj)))Xh V5 m;Vv=Y0 j,Y0 k,Hj));Vz=Xg j,Xg k,Hj))-1;Wr=i+j+k-Vv-Vz;Ua Vh z=Qm*Q9*Z5-Qn*W7-J1*Xo;Zc w=Yz(Zy[Vv],Vv+Jm-Wr)+Yz(Zy[Wr],Vv);z=z*r-.12*w;if(z>top)top=z,Xl=h,Qi=n;}X9 Qi){Xk+=1.2*V3 top,-1.6,.9);entry=v+((Xl+1)<<16)+(Qi<<18);}}B1=Yv++;Y5 k&&Ug[Pj<Xk){Ug[k]=Ug[Pj;Qu[k]=Qu[Pj;--k;}Ug[k]=Xk;Qu[k]=entry;}}Vg initialExtraPrice(Yw Qd sum=Be;Wy)sum+=abs(Za(Jn)*Yx[N]-Za(Ue)*Yn[N])*Xo;Zd V3 0.003*N/(sum+0.1),0.45,4.0);}Vi tableQ Yg[32],slotsQ[25][32];Ze Zi Zl B3;Yd fillQ(Zc u,Zo sh Yb cs=Y0 sh,(Zo)J9[u]);Ya<32;++i Yb h=slotsQ[cs][i];Lw[i]=cs?Cz[u*24+h]:u;}Ck initQ(Zo sh){Ya<=N;i++)Zl[i][N]=Zl[N][i]=0;Vo=1;k<=24;++k Qd prob=0,g=B6 j H5 i=1;i<=k;++i)g+=Uk/i;Ya<k;++i){prob+=g/k;g-=Uk/(Hj);Y5 j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Yo++u){fillQ(u,sh);Wy)Zl[We=(sr(Ki&Ve+((sr(Ki Vu<<19);}}Vi oldP=2,GAP=6,coalP=3;Wl quick(B8,V5&m){Zu r=Va Xd
u=Jl Zu(Zi(r))*N)Wx Zp Zc(r>>Km(r H1 Vq)*na)H1];Vk(r&3)Lm&&Ws)u=BADA[((r H1 Vq)*Ws)H1]Xd id=0,x=Kq,e=Lw[(r>>35)&31]Xd v=e Vq;if(Jl r>>47)&7)<oldP Cn){id=((r>>56)*Qo)>>8;Q1[id]Zp v<0||V8(x+1)==v){id=Y4.alternative(u,id,(r>>4)&255);Q1[id Lc}e=v Wp y=V2 Zp Kr Yr X2=x<y;Yr Xl=((e H1)&&((r>>40)&3))?Yr((e Vu&1):Yr(r>>42&1)Xd Qi=1+Jl(r>>50 Vq)*GAP)>>14)Zp Jl r>>43)&7)<coalP)Qi=Xl?V6[v]:Ul[u];{if(Xl?(x+Zc(X2)<V9-8||x+Zc(X2)>Vw+8):(y-Zc(X2)<Kh-8||y-Zc(X2)>Qj+8))Yc X9!(e H1)&&oldP>Zc(r>>47&7)Cn Yb ref=id;Qi=Pd(Xl){Y5 y+Qi<N&&Y4.Yt[Zy[y+Qi-1]][ref]==Zy[y+Qi])++Qi Ls{Y5 x>=Qi&&Y4.Yt[Zy[x-Qi]][ref]==Zy[x+1-Qi])++Qi;}X9(e>>18)&&(r>>40&3)&&(r>>53&1))Qi=e>>18;Zc z=Xl?y+Qi:x+1-Qi;Zc a=Vv=X2?Y0 x+1,La,z)):y;Zc b=Wr=X2?(Xl?y:x+1):Y0 x,Xg y+1,z))Xd c=X2?Xg y,Y0 N,z)):x+1;Vz=c-1;Zc i=a?Zy[a-1]:N,j=Zy[b-1],k=Zy[c-1],A=Zy[a],D=Zy[b],C=c==N?N:Zy[c];Zi g=Zl[i][D]+Zl[j][C]+Zl[k][A],h=Zl[i][A]+Zl[j][D]+Zl[k][C];Qm=Zc(g&Xi-Zc(h&Xi;Qn=Zc(g Q2-Zc(h Q2;J1=(Yn[c]T4[b])*(Uw)-(Yx[c]B2[b])*(Up);Ys}Vi crossed Yg[6],xc Yg,scan;Vg term,Jt;Ze X4 Lk B3;Z6 Zc Bo(Yw,Zc a,Zc c Jk=Zy[a-1],v=Zy[c-1],Ub[c];Zd Lk[u][y]+Lk[v][x]-Lk[u][x]-Lk[v][y];Ck pairCuts(Yw,Zc u Yb a=Kq+1,n=0,k[6]Zp a<N)Zb z=0;z<J9[u];z J0 b=Yi[Cz[24*u+z]Vq]Xd d=abs(b-a)Zp!b||d<2 Xv v=Zy[b-1],Ub[b]Xd A=Yz(x,b)+Yz(y,a)Xd B=Yz(u,b-1)+Yz(v,a-1)Xd g=Bo(s,W2-Zc(term*28000*Cl(d)/N+.16*Y0 9,Y0 A,B)))H0 n>=6&&g<=k[5]Xv t=Y0 n,5);Y5 t&&k[Pk<g)k[t]=k[Pk,Ho[t]=Ho[Pk,--t;k[t]=g;Ho[t]=y;n=Y0 6,n+1);}xc[u]=n;}Wl braid(Ld,Zc Yy,Zc C2 Jk=U0(N),x=Kq+1 Zp!xc[u]||x>=N)Lp y=Yi[Ho[U0(1+U0(xc[u]))]]Zp x>y)Qh(x,y)Zp!x||x+1>=y)Lp a=0,b=0,c=0,d=Tq Z0=-1e99;Y9<scan;j++){Zu w=Kj Xd i=1+Jl(w Wx*Yy)Wx Xd k=(w&15)<(Zo)C2?i:1+Jl(w>>8 Vq)*Yy)H1)Xd A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zp!A||A<0||B>=C||D>=N Xv f=w&16?Bo(s,A,C):Bo(s,B,D);ll Xb=(Yn[D]T4[B])*(Yx[C]B2[A])-(Yx[D]B2[B])*(Yn[C]T4[A])Vh q=f-Xb*Jt;if(q>Z0)Z0=q,a=A,b=B,c=C,d=D,J1=Xb;X9!a)Cv;m.j=c;Z4 Ci=J4 Yb x=Pl,y=Zy[j-1],v=Ut],w=Zy[j]Pv(y,w),t=sr(x,w)Pw;};Ci(a,c);Ci(b,d);Ys}Vg coins[4096];Vi multiK,nShift;Wl fan(Ld,Za Ur,Za Z3,Za slack,Za&Wi){Zu a=Kj,b=Kj Xd u=Jl Zu(Zi(a))*N)Wx Zp Zc(a>>Km(a H1 Vq)*na)H1];Vk!(a&3)&&Ws)u=BADA[((a H1 Vq)*Ws)H1]Xd i=Kq+1,e=Lw[a>>35&31],v=e Vq;if(Zc(a>>46&7)<oldP Cn){Q1[(a>>56)*Qo>>8 Lc e=v Wp j=V2 Zp i==j||i-1==j)Yc Yr Xl=e H1&&(a>>40&3)?Yr((e Vu&1):Yr(a>>42&1)Zp Xl?Yz(v,i-(i>j))>8:Yz(u,j-(i<=j))>8)Lp x=i==N?N:Ut],y=!j?N:Zy[j-1];ll q=Yn[j]T4[i],p=Yx[j]B2[i]Vh P=Xo*Z3*p,Q=Xo*Z3*q;Zc Qi=Zc(a>>43&7)<coalP?(Xl?V6[v]:Ul[u]):1+Jl(a>>50)*nShift)>>14)Zp(e>>18)&&(a>>40&3)&&(a>>53&1))Qi=e>>18;Zc mn=i<j?(Xl?j+1:0):j+1,mx=i<j?(Xl?N:i-1):i-Pd(mn>mx)Lp k=Xl?Y0 mx,j+Qi):Xg mn,i-Qi);Zi l=Zl[We,h=Zl[u][x]+Zl[y][v];Vj Vf=Z5*Q9;Za th=1/Ur,Z0=B6 kept=-1;Zb t=0;t<multiK;t J0 w=k+(Xl?t:-t)Zp w>mx||w<mn)w=Xl?mn+t-1:mx-t+Pd(w<mn||w>mx)Xh Zc o=w?Zy[w-1]:N,d=w<N?Zy[w]:N;Zi ge=l+Zl[y][d]+Zl[o][x],Td=h+Zl[o][d]Xd dg=Zc(ge&Xi-Zc(Td&Xi,dr=Zc(ge Q2-Zc(Td Q2 Vh Wt=coins[b&4095]*th;Za z=slack+dg*Vf-dr*2e-6-(Yn[w]T4 H6*P+(Yx[w]B2 H6*Q+Wt;if(z>Z0){Z0=z;Wi=Wt;kept=w;Qm=dg;Qn=dr;Xh}b>>=12;X9 kept<0)Yc k=kept;Vv=Y0{i,j,k});Vz=Xg{i,j,k})-1;Wr=i+j+k-Vv-Vz-1;J1=(Yn[k]T4 H6*p-(Yx[k]B2 H6*q;Ys}Vi maxBlock,extendC;Jj lift(Yh,Zn&w,Za Wt,Uo,RNG&r Xj=Jm;Yr Xf=b-a<c-b;if(Y0 b-a,c-b)>4||c-a<3)Yc Zu keep[8]={};Z4&Qu=Xf?L7:L6;Z4 Ci=Xn v H4*p=&Qu[Lf*v]Vp z=0;z<Lf;z++)keep[z]|=p[z];}Xd l=Xf?b:a,h=Xf?c:b;Vo=Xf?a:b;k<(Xf?b:c);k++)Ci(Xw)Xd p Yg,t Yg,n=0,f=0;Yr spread=extendC&&U0(16)<extendC;Zc Je=-1;Zb d=0;d<h
-l;d J0 k=Xf?l+d:h-d-1,x=Xw;Yr force=keep[x>>6]>>(x&63)&1 Zp!force&&spread&&k==Je){force=Kp Ci(x)C9 force Y1 n>=maxBlock)Yc t[n++]=x;if(spread&&((Xf?V6[x]:Ul[x])>1))Je=k+(Xf?1:-1)Ls p[a+f++]=x;X9!n||!f)Yc if(Xf){Bl(Lu+a,Lu+b,p+a+f);Bl(t,t+n,p+c-n)Ls{Tf(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Bl(Lu+b,Lu+c,p+a+n)Wp dg=0,de=0,Vm=-w.Vy(m),u=V8(a-1),v=u;ll po=Yn[a],dc H5 i=a;i<=c;i J0 x=i==c?V8(c):p[i],y=V8(i);Zi j=sr(u,x),k=sr(v,y);dg+=Zc(j&Ve-Zc(k&Ve;de+=Zc(j Vu-Zc(k Vu;u=x;v=y;if(i==c)Xh Zc d=Yz(x,i)Zp d>8)Yc Vm+=d*w.U7[x];dc+=(po-Yn[Yi[x]])*L5[x];po+=O[x]C9 Lb+dc>B||dg*Q9*Z5-de*2e-6-Z3*dc*Xo+Wt<=Zv*Vm)Yc Bl(p+a,p+c,Lu+a);s.W6(a,c-1);Lb+=dc;s.Gi+=dg;s.Ei+=de;s.T3);w.Te(s,m,Vm);Ys}Vg Bp[65536],therm,baseNoise;Vi lenG,keepG;Jj heatBath(Ld,Za Ur,Uo,Za&Wi Yb a=(Ws&&U0(4)Lm)?(Yi[T5]+1)%N:U0(N)Xd Wq=Y0 N-a,U0(16)<keepG?V6[Zy[a]]:1+U0(lenG))Xd b=a+Wq,Ub[b-1],lo0=0,hi0=N-Wq;Zb i=a;i<b;i++Jk=Ut];lo0=Xg lo0,Kh-i+a);hi0=Y0 hi0,Qj-i+a)Vp v:Wo[u]H2 V2<a)lo0=Xg lo0,V2+1);Vl[u]H2 V2>=b)hi0=Y0 hi0,V2-Wq)C9 lo0>hi0)Lp l=V8(a-1),h=V8(b);Z4 Xk=J4){Zi z=sr(i,j);Zd Zc(z&Ve*Z5*Q9-Zc(z Vu*2.e-6;}Vh Q7=Z3*Xo*(Uw),beta0=Z3*Xo*(Up)Vh c0=Xk(l,x)+Xk(y,h)-Xk(l,h)-Q7*Yn[a]+beta0*Yx[a];Zo Vt=Kj Vq;Za T=therm/Ur,ss=B6 Qt=-1;Za Z0=c0+T*baseNoise*Bp[Kj Vq]-Y0 2.e-3,Zv*8);Vo=lo0;k<=hi0+Wq;k++Y1(k>=a&&k<=b)||(k<a?k:k-Wq)<lo0||(k<a?k:k-Wq)>hi0 Xv i=V8(k-1),j=V8(k)Vh z=Xk(i,x)+Xk(y,j)-Xk(i,j)-Q7*Yn[k]+beta0*Yx[k]Vh nx=Bp[(Vt+k)Vq]*T;if(z+nx>Z0)Z0=z+nx,Qt=k,ss=nx;X9 Qt<0)Yc Vv=Y0 a,Qt);Vz=Xg b,Qt)-1;Wr=Qt<a?a:b;Ua;Wi=Xg 0.,ss);Ys}Vi invK,invQ Yg[12],nr Yg;Yd Uu{Z9 v J0 n=Tq Qg[12];Ye{if(Xc[We<-1e6 Uh x=Xc[We-Q7*res[u]Xd t=Y0 11,n)Zp n==12&&x<=Qg[11])Zf Y5 t&&x>Qg[Pk)Qg[t]=Qg[Pk,Tu[t]=Tu[Pk,t--;Qg[t]=x;Tu[t]=u;n=Y0 12,n+1);}nr[v]=n;}}Vi layers;Vg Tg,Ju,recovery;Vg weightR,limitR,pruneR,K6;Ze array<ll,3>oldKey[24];Vi Uy;Vi tick,Bq;Vg caution;Vi dead B3;Vi nextK,stepK;Z6 Yu turn(Kz,Zh V5&m,Zc Xq Y1 w.U6){Vr;Zd Wp*Pt(t,p,Y8*x)Q0,T6;Qs(p+y,Cg+y,p,Y8*x);Qs(p,t,Y8*y)Wp was=w.X8;w.X8+=Xq;Zc Xz=was?Pe[Vv]:0;ll o=Yn[Vv],r=Yx[Vv];Vo=Vv;k<=Vz;k J0 v=Xw;Z4&z=data0[v];V2=k;Yn[W1=o+=z.o;Yx[W1=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Xc[k]=w.U7[v];w.D[k]=b*La,Xg l,h));Pe[W1=Xz+=w.D[k]C9 w.X8 Y1!was)fill(Pe+1,Pe+Vv+1,0)Zp!was)fill(Pe+Vz+2,Pe+N+1,Xz);Vk Xq)Vo=Vz+2;k<=N;k++)Pe[k]+=Xq;}s.W5;}Jj Th;Jj Ll(Kz,Zh V5&m,Za room,Uo,Zc Wh Y1 Wh==Uy)Th=Zq Zc Td=w.Vy(m);oldKey[Wh]={Lb,s.Gi,s.Ei};Z4 no=[]Wm{Yc}Xd v=Pm,m,Td,no)Zp v==w.X6)Yc room-=v*Zv;if(Wh==Uy H4 fee=J4 Yb x=V8(i),y=V8(j)Zp x<0||y<0)Zd 0. Bt}Vh Qx=Xg{fee(Vv-1,Wr),fee(Vz,Vv),fee(Wr-1,Jm)})Vh held=Zv*La,v)Zp room+Y0 held,.38*K6)+Xg Qx,0.)<-(.025*K6+.26*Ju))Yc}turn(s,w,m,v)Xd cuts[3]={Vv,Vv+Jm-Wr,Jm}Xd g=-1;Za low=1e5;Vo:cuts)if(k&&k<N Yb x=Zy[Pj,y=Xw Qr Vh z=Qq-.002*((e Q2*Q9)-res[x]-Lh[y]Zp z<low)g=k,low=z;X9 g>0 Jk=Zy[g-1],v=Zy[g]Xd limit=Y0 J9[u],stepK)Xd n=Y0 invK,nr[v])Vh Z0=Wh?-Ju:0.,remain=Tq Br=Wh?-Ju-limitR*K6:0.;Za ceiling=Wh?pruneR*K6:0.;V5 more,C4;Zc arg1=N,arg2=N;Zh Yr branch=Wh&&!Th;Za Xx=Z0,Qx=0.;Zc Jv=limit+n;Zc trials=Jv?nextK:B6 z0=0,Wq=1;Zc a0=Zy[g-1],b0=Zy[g];Zi Td=Zl[a0][b0]Vp t=0;t<trials;t+=2 Yb z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;Zc i=g,j=g;if(z<limit)j=Yi[Cz[u*24+z]Vq];Y3 i=Yi[Tu[z-limit]]+1;Zc Qi=Wq Zp++z0==Jv)z0=0,++Wq;if(i==j||i==j+1 Xv a=Y0 i,j),b=Xg i,j)Xd xi=i==g?a0:Pl,yi=i==g?b0:i==N?N:Ut],xj=j==g?a0:j?Zy[j-1]:N,yj=j==g?b0:Zy[j];Zi one=Zl[xi][yj],two=Td+(i==g?Zl[xj][yj]:Zl[xi][yi]
);ll po=Yn[i],pp=Yx[i],O2=Yn[j]-po,P2=Yx[j]-pp;Zc k0=i>j?Xg a+1,b-Qi):La,a-Qi),k1=i>j?Y0 b-1,a+Qi):Y0 N,b+Qi)Pq k=Xl?k1:k0;if(k==a||k==b)Zf V5 h;Zc L=h.a=Y0 a,k),D=Xg b,k),C=h.b=a+b+k-L-D;h.c=D-Pd(L==Vv&&D-1==Vz&&C==cuts[1]Tt!w.U6&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8)Xv xk=k?Zy[Pj:N,yk=k<N?Xw:N;Zi A=one+Zl[xj][yk]+Zl[xk][yi],Z=two+Zl[xk][yk];h.dGi=Zc(A&Xi-Zc(Z&Xi;h.dEi=Zc(A Q2-Zc(Z Q2;h.dC=(Yn[k]-po)*P2-(Yx[k]-pp)*O2;Za rem=room+h.dGi*Q9*Z5-W7*h.dEi-h.dC*Z3*Xo;Zc d=w.Vy(h)Zp rem+Zv*d<=Br Xv p=Pm,h,d,Xn z){Zd rem<=Zv*z+Br;}H0 p==w.X6||rem<=Zv*p+Br Uh Kn=room+deltaF(s,h,1,Z3)Vh K7=Kn-Zv*p;if(K7<=Br)Zf array<ll,3>Ug{Lb+h.dC,s.Gi+h.dGi,s.Ei+h.dEi}Xd ix=Wh;Y5 ix<=Uy&&oldKey[ix]!=Ug)ix++Zp ix<=Uy Tt K7>0 Y1!Y2,h))Zf turn(s,w,h,p);Ys}{Z4 weak=Xn x,Zc y Y1 x==N||y==N)Zd 0.;Za q=T8 Qr;Zd q-Qq+.002*((e Q2*Q9);}Vh opt=Xg{weak(xi,yj),weak(xj,yk),weak(xk,yi)});K7+=Y0 ceiling,weightR*opt)Zp K7<=H7 Xv x=Zy[L],y=Zy[D-1]Zp tick-dead[x][y]<Bq)K7-=caution*K6;if(K7<=H7||!Y2,h)Tt K7>Z0 Y1 branch)C4=more,Xx=Z0,Qx=remain;Z0=K7;more=h;remain=Kn;arg1=x;arg2=y;}Vk h.a!=more.a||h.b!=more.b||h.c!=more.c){C4=h;Xx=K7;Qx=Kn;}Br=Xg Br,H7-ceiling);}}X9 more.b Y1 Ll(s,w,more,remain,Lv,Wh-1))Ys dead[arg1][arg2]=tick;if(C4.b&&!Th){Th=Kp if(Ll(s,w,C4,Qx,Lv,Wh-1))Ys}}}V5 inv;inv.a=Vv;inv.c=Vz;inv.b=cuts[1];inv.dC=-J1;inv.dGi=-Qm;inv.dEi=-Qn;turn(s,w,inv,-v);Yc}Yp Survival{Zc H8=0,n Yg,X1 Yg;Yu Te(Yw){++H8 Qf Jk=Xw,v=V8(k+1)Zp n[u]&&X1[u]==v)n[u]++;Y3 n[u]=1,X1[u]=v;}}Za strength Y6 Jo n[a]&&X1[a]==b?Y0 1.,Za(n[a])/Xg H8,1)):0.;}}U9;Yp Trellis{using U64=Zu;Ze V7 M=3841,H=8192,K=12288,J=4096;Yp Arc{Kb v,Je;Pc Front{Zc tail,Yt;Za score;Pc Set{U64 Ug;Zc head;ll Wa;U64 sig;Pc Map{Set Wu[M+1]Xd Yv=B6 Qu[H]={};X4 Wv[4][J],Yt[4][M+1];Yu Ww){Yv=0;memset(Qu,0,sizeof(Qu));memset(Wv,0,sizeof Wv)Wp slot(U64 x){Zo g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Y5 Qu[g]&&Wu[Qu[g]].Ug!=x)g=(g+1)&(H-1);Zd g Wp Ci(U64 x,U64 sig=0 Yb&i=Qu[slot(x)]Zp!i){i=++Yv;Wu[i]={x,-1,0,sig}Vp Hr<4;b++H4&w=Wv[b][(sig>>(b*12))&(J-1)];Yt[b][i]=w;w=i;}}Zd i;}}tables[2];Front line[2][K];Arc choice Yg[K];X4 p[M]Yg;U64 Ug[512],Q4[M],tag Yg,K8[M]Xd n=B6 Bs=3840;Za Xz=0.283,Yt=Xz;Trellis(){RNG r(93979)Vp z=0;z<512;z++){Ug[z]=(Kj&~511ull)|z;if(z<505)tag[z]=Kj&~(U64(J-1)<<((z&3)*12));}}Yu save(Yw,Za Vc Y1 Vc<Yt||n>=Bs||n>=M-1)Zd;copy_n(J3,N,p[n++]);Yt+=(.985-Xz)/Bs;}Yu solve(Zk,Za Ti,Zc Wb=0,Za Z3=1.){copy_n(J3,N,p[n])Xd r=n+1-Wb;Wc(Q4,r,0);Wc(K8,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->Ww);x->Wu[x->Ci(0)].head=0;u[0]={N,-1,0}Vh Wj=Z5*Q9;Za Z0=Wf;Zc end=-1,idx=-1;Za Wi=0;Z4 w=[&]Y6){Zi h=Cb;Zd(h&Xi*Wj-(h Q2*W7;}Xd by[M]Qf Ps y->Ww);Y9<r;j J0 v=p[j+Wb][k];Q4[j]^=Ug[v];K8[j]^=tag[v];by[j]=y->Ci(Q4[j],K8[j])Wp q=B6 ref=Xw,Q8=k?Zy[Pj:N;Wi+=w(Q8,ref)T4[k]*L5[ref]*Xo*Z3;Zb h=1;h<=x->Yv;h++){Set&Jd=x->Wu[h]Zp Jd.head<0)Zf Zb Hr<4;b++)Zb t=y->Wv[b][(Jd.sig>>(12*b))&(J-1)];t;t=y->Yt[b][t]){U64 Xq=Jd.Ug^y->Wu[t].Ug;Zc z=Xq&511 Zp(z&3)!=b||z>=N||Xq!=Ug[z]||lo[z]>k||hi[z]<k Uh Kn=-1e30;Zc arg H5 i=Jd.head;i>=0;i=u[i].Yt Qd f=u[i].score+w(u[i].tail,z)Zp f>Kn)Kn=f,arg=i;}Kn-=Jd.Wa*L5[z]*Xo*Z3;Set&to=y->Wu[t];to.Wa=Jd.Wa+O[z]Zp q>=K)Zf choice[k][q]={(Kb)z,(Kb)arg};v[q]={z,to.head,Kn};to.head=q;if(t==by[r-1]Yb X1=k+1<N?Zy[W1:N;Za f=Kn-Wi+w(z,X1)-w(ref,X1)Zp f>Z0)Z0=f,end=k,idx=q;}++q;}X9!q)Xh Qh(Ki;Qh(x,y)C9 end<0)Zd;Z4 Cj=Zy;Vo=end;k>=0;k--H4 a=choice[k][idx];idx=a.Je;Cj[k]=a.v;X9 X3(Cj)&&scoreF(Cj)>s.F()+Wf Y1 fullCost(Cj)<=B)s
.Ww Cj),Yj Vk Z3<2.5&&Zw<Ti)solve(s,Ti,Wb,Z3==1.?1.5:2.5);}}};Ze Trellis net;Yp Flow{Zu known Yg[8]={};X4 Je Yg={},Li Yg={}Xd periods=Tq turn=1.,nov=1.,response=1.,switched=-1.;Yu observe(Yw,Za Xr Yb dif=0,Ci=0,dist=0 Qf Jk=Xw,v=k==H3?N:Zy[W1;Zu&Qu=known[u][v/64],h=Qb(v&63);dif+=v!=Je[u];Ci+=!(Qu&h);Qu|=h;dist+=Y0 12,abs(Li[u]-k));Li[u]=k;Je[u]=v;X9++periods==1)Zd;Za z=dif+.03*N;turn+=.2*Cl(dif)/N-turn);nov+=.2*(Ci/z-nov)Vh movement=V3 dist/(9.*z)-(1.23-.46*Xr),-.55,.55);response=exp(0.5625*movement)Vh detect=nov;if(switched<0&&Xr<Tg&&Xr>=.18&&detect<0.07){switched=Xr;Tg=Xr;}}}K0;Yp Pivot{Zc mode=1,extent=12,outer=5;Zc every=2048,C2=5;Za heat=.35,Xz=.28;Yp Option{ll Xb;Za Ug;Zc cut,K7,risk,Xq;Pc List{Option a[16]Xd n,edge;Yu put(Option q Yb j=n++;Y5 j&&a[j-1].Ug<q.Ug)a[j]=a[j-1],--j;a[j]=q;}Pc Pick{V5 m;Zc mid=0,Xq=Tq Xk=0,Ug=0;};Vg jitter(Za amp,Zo C1,Zc u,W3 amp*Bp[((C1^Zo(u*509+v))*0x9e3779b9u)H1];}Yr choose(Yw,Zh Zn&w,Zc h,Uo,Za Wt,Za scatter,Zo C1,Pick&Cj){List X2[41],Xf[41]Xd sizes[2]={};Vj Wj=Z5*Q9;Zh Yr clean=Bd+s.G>=1.;Ud f=Zy[h-1],t=Zy[h];Zo Bk=Zl[f][t]Pq n=Xl?N-h:h;Z4 groups=Xl?Xf:X2;Zb Jf=0;Jf<=Y0 n-1,extent);Jf J0 i=Xl?h+Jf:h-Jf;Zc u=Xl?Ut]:Pl Zp Yz(u,h-1+Xl)>8||(!Jf&&mode==2))Zf Z4&q=groups[sizes[Xl]];q.n=0;q.edge=u Zp!Jf)q.put({0,0,h,0,0,0});Y3 Zb Wq=1;Wq<=Y0 n-Jf,outer);Wq J0 c=Xl?i+Wq:i-Wq;V5 m;Vv=Xl?h:c;Wr=i;Vz=(Xl?c:h)-1 Zp!Y2,m))Xh Zc Xq=Pm,m,w.Vy(m),[]Wm{Yc}H0 Xq==w.X6 Xv p=c?Zy[c-1]:N,d=c<N?Zy[c]:N;Zo Td=Zl[p][d]+Zl[Pl][Ut]];Zo Lj=Xl?Zl[p][t]+Zl[Pl][d]:Zl[p][Ut]]+Zl[f][d]Xd g=Zc(Lj&Xi-Zc(Td&Xi,r=Zc(Lj Q2-Zc(Td Q2;ll money=(Yn[Jm]T4 H6*(Yx[i]B2[Vv])-(Yx[Jm]B2 H6*(Yn[i]T4[Vv]);q.put({money,g*Wj-r*W7-money*Z3*Xo-Xq*Zv,c,g,r,Xq})C9 q.n)++sizes[Xl];}}Xa<sizes[0];a++)Zb Hr<sizes[1];b++H4&x=X2[a];Z4&y=Xf[b]Xd u=x.edge,v=y.edge Zp(u==f&&v==t)||(mode==3&&u!=f&&v!=t))Zf Zo e=Zl[We Xd g=Zc(e&Xi-Zc(Bk&Xi,r=Zc(e Q2-Zc(Bk Q2 Vh C5=g*Wj-r*W7+Wt;Za noise=jitter(scatter,C1,Ki Vh Q3-1.e-12;Ya<x.n;i++H4&l=x.a[i]Zp clean&&l.Ug+y.a[0].Ug<cutoff)Xh Y9<y.n;j++H4&z=y.a[j]Zp clean&&l.Ug+z.Ug<cutoff)Xh V5 m;Vv=l.cut;Vz=z.cut-1;Wr=Kq+1;m.j=V2;Qm=g+l.K7+z.K7;Qn=r+l.risk+z.risk;J1=l.Xb+z.Xb;Zc Xq=l.Xq+z.Xq;Za d=Uf,1,Z3)-Zv*Xq;if(d+Wt<=0 Uh X8=d+Wt+noise;if(X8>Cj.Ug)Cj={m,h,Xq,d,X8},Q3-1.e-12;}}}Zd Cj.mid!=0;Ck apply(Kz,Zh Pick&Cj H4&m=Cj.m;Zc h=Cj.mid;Z4 b=Lu Zp Wr<h)rotate(b+Vv,b+Wr,b+h)Zp m.j>h)rotate(b+h,b+m.j,b+Jm);T7 s.W5;w.Te(s,m,Cj.Xq);}Yr drive(Kz,RNG&r,Za Ur,Uo Yb h=1+U0(H3)Zp Ws&&U0(8)<C2)h=Y0 H3,Yi[T5]+1);Pick a;Zo C1=Kj Zp!choose(s,w,h,Lv,coins[C1&4095]/Ur,heat/Ur,C1,a))Yc apply(s,w,a)Zp!w.X8)Yj Ys}};Yd refreshValues(Yw){Xa<N;++a){B9=-1e9;Zb c:X5[a])B9=Xg B9,sv(a,c)*Z5 Uv(a,c)-Tc*Lh[c]);}Ck mirror(Kz,Zo Zs){Bf=!Bf;Qh(O,L5);Qh(Wo,Bc);Qh(L6,L7);Tf(topo.Ym,topo.Ql);V0 Yb l=lo[i];lo[i]=H3-hi[i];hi[i]=H3-l;Ce};Qh(res[i],Lh H6;xc[i]=0;Y9<i;j++){Qh(SR[i*N+j],SR[j*N+i]);Qh(Lk[W4,Lk[j]H6;Qh(tax[W4,tax[j]H6;Qh(Xc[W4,Xc[j]H6;Qh(dead[W4,dead[j]H6;}}Zb t=0;t<Qo;t J0 a Yg;Wc(a,N,-1);Yf Yb Q1[t]Zp v>=0)a[v]=u;}Ye Y4.Yt[u][t]=a[u];}Y4.B7;Z4 flip=[&](Zr&x){Tf(x.p.Ym,x.p.Ql);x.W6(0,H3);};Qh(V6,Ul)Zp U9.H8){Survival tmp{};tmp.H8=U9.H8;Wc(tmp.X1,N,-1)Lx a J0 b=U9.X1[a]Zp b>=0)tmp.X1[b]=a,tmp.n[b]=U9.n[a];}U9=tmp;X9 K0.periods Yb Td Yg;Wc(Td,N,N)Lx a++){Td[K0.Je[a]]=a;K0.Li[a]=H3-K0.Li[a];}copy_n(Td,N,K0.Je)Lx a++){K0.known[a][N/64]&=~(Qb(N%64))Vp Hr<a;b++H4&x=K0.known[a][b/64];Z4&y=K0.known[b][a/64]Zp((x>>(b%64))^(y>>(a%64)))&1)x^=Qb(b%64),y^=Qb(a%64);}}
}flip(s);flip(K5);w.Ww s)Qf)Pe[W1=Pe[k]+w.D[k];Ya<Hk;i++)Tf(net.p[i],net.p[i]+N)Xd lower Yg,upper Yg;Yf Yb a=Kh,b=Qj Vp v:Wo[u])a=Xg a,V2+1);Vl[u])b=Y0 b,V2-1);lower[u]=a;upper[u]=b;}Vj local=.47,dis=.65,Xb=.72;Ye Uc(Xc[We>-100. Yb i=Kq,j=V2;Z4 penalty=Xn a,B1,Zc d Yb Qt=k-(d<k)Vh charge=Za((Yn[k]T4[d])*L5[a]-(Yx[k]B2[d])*O[a])*Xo;Zc Qi=La,Xg lower[a]-Qt,Qt-upper[a]));Zd Xb*V3 charge,-.4*K6,2.*K6)+dis*K6*Y0 1.,.24*Qi);}Vh fee=Y0 penalty(u,j,i),penalty(v,Hj,j));Xc[We=sv(Ki*Z5-Ky(Ki-.075*Tr-local*(fee+K6*.55*abs(i-j)/N);}Jr;J6;}Ze V7 archEvery=32,archLen=5;Ze constexpr Za archStart=.29,archHeat=1.3;Jj arch(Kz,RNG&r,Za Ur,Uo Jk=U0(N)Zp Ws&&U0(3)Lm)u=T5 Xd v=Lw[U0(32)]Vq;if(U0(3)Lm&&nr[u]){v=u;u=Tu[U0(Y0 nr[v],5))]Wp b=Kq+1,c=V2 Zp b+2>c)Lp l=Y0 b,1+U0(archLen)),q=Y0 N-c,1+U0(archLen)H0 U0(2))l=Ul[u]Zp U0(2))q=V6[v]Xd a=b-l,d=c+q;if(a<0||d>N)Lp lo0=Xg{b+1,Kh-4,V9-5}),hi0=Y0{c-1,Qj+6,Vw+5}H0 hi0<lo0)Yc ll L=Up,R=Yn[d]T4[c],P=Uw,Q=Yx[d]B2[c]Xd Ub[d-1],i=a?Zy[a-1]:N,j=d==N?N:Zy[d],f=Zy[b],t=Zy[c-1];Zo Ci=Zl[i][f]+Zl[t][j]+Zl[We;Zo sub=Zl[i][x]+Zl[u][f]+Zl[t][v]+Zl[y][j]Vh temp=archHeat/Ur;Za Z0=0;Pivot::Pick Cj;Zb h=lo0;h<=hi0;h J0 k=Zy[h-1],z=Zy[h];Zo A=Ci+Zl[k][x]+Zl[y][z],B0=sub+Zl[k][z];V5 m;Tw=b;m.j=c;Vz=d-1;Qm=Zc(A&Xi-Zc(B0&Xi;Qn=Zc(A Q2-Zc(B0 Q2;J1=(Yn[h]T4[b])*P-(Yx[h]B2[b])*L+(Yx[c]B2[h])*R-(Yn[c]T4[h])*Q;Za Qx=coins[Kj&4095]*temp;Za raw=Qm*Z5*Q9-Qn*2.e-6-J1*Z3*Xo+Qx;if(raw+Zv*w.Vy(m)<=Z0)Zf V5 p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;Z4 no=[]Wm{Yc}Xd X2=Pm,p,w.Vy(p),no)Zp X2==w.X6 Xv Xf=Pm,p2,w.Vy(p2),no)Zp Xf==w.X6 Uh Xq=Uf,1,Z3)+Qx-Zv*(X2+Xf)Zp Xq<=Z0||!Y2,p)||!Y2,p2))Zf Z0=Xq;Cj={m,h,X2+Xf,Xq,Xq}C9!Cj.mid)Yc Pivot::apply(s,w,Cj)Zp!w.X8)Yj Ys}Yp Drift{Kb lag[32]Yg;Zc at=Tq ema=-1;Za observe(Yw,Zc n,Za goal,Zc Ks,Za Tj,Za Q7 Yb different=0,index=at++%n;V0 Jk=Ut],v=V8(Hj);different+=lag[index][u]!=v;lag[index][u]=v;X9 at<=n)Zd 1.;Za Bu=(different+.05*N)/(Ks+.05*N)Vh ref=(N*(1.-exp(-Tj*8192*n*.46/N))+.05*N)/(goal+.05*N)Vh rel=V3 Bu/ref,.35,2.5)Zp ema<0)ema=rel;ema+=.17*(rel-ema);Zd pow(ema,Q7);}}drift;Yd anneal(Zk,X7,Lo,Za heat=Uk,Za mu0=Be Y1 heat>.5&&N>=50)K4(Qp+s.G));Vj curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;Ud mode=1,Yy=4,C2=6;Vj factor=2.09,initprice=0.71,pEnd=0.747;scan=2;term=.6;Za qq=1./Ta;Jt=29000/(qq*100+.002);U3){xc[i]=0;Y9<N;++j)Lk[W4=Zc(Jt*(qq*sv(i,j)-Ky(i,j)));}Jt*=Xo;Vj live=0.874,kept=1.4,rho=.27,K2=.05;Za ema=-1;Zc hist Yg;V0)hist[Ut]]=V8(Hj);Ud chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Za&d:Bp Qd u=(Zt(1048576)+.5)/1048576.;d=-log(-log(u));}weightR=.9;limitR=.5;pruneR=.7;K6=Uq;layers=7;recovery=2.18;nextK=24;stepK=4;Tg=.34;Vj grantW=0.76,gateW=1,radiusW=1.5;Ud freq=8;caution=.6;Bq=17;Vj lose=2.52;invK=stepK;if(invK&&N>=50)Uu Vh Xr=0;Vj ramp=lose*1.875,pivot=.018;Ud liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Ya<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP=5;conf=1.5;Q8=.06;rent=.05;Zh Yr adapt=N>=20,Xs=heat>0.5;if(Xs){Qo=Y4.slot=0;Wc(V6,N,1);Wc(Ul,N,1);}Za Vf=0.001+38.0*Y0 0.01,Z5)Vh T0=adapt?Vf*(Xs?0.38:0.135):heat*C3(s,Vb,1)Vh Tend=adapt?Vf*0.055:T0*1e-4;Za Ur=Uk/T0,adj=Be;long X1=Tq Xz=Zw,invDur=Uk/Xg 1e-9,Z2-Xz);Yj long V1=0,Vd=0;Zn Hz;Zr peak;Za K9=-Z8;Zc arcs=0 Zj Zh Z4&Qu:Bc)arcs+=Zc(Qu Yl);Zh Zo Zs=N<50?0u:(4*arcs<N?6:13);Ud fq=15-mode;if(Zs)initQ(Zs);Yr H9=Hl&&Lb<=B;if(H9){Wc(Hz.U7,N,4);Hz.Ww s);Hz.U6=Kp Ye if(Kh||Qj!=H3)Hz.U6=Zq}Za control=Uk
;Zc Wk=0;Vj extra=(Hl)?initialExtraPrice(s):Be;Za Zv=Be,Z3=Uk;Z4 Tk=[&](){H9=false Zp!W0)Zd;Z4 p=Q5(Zy)Zp X3(p)&&Ux<=B)s.Ww p);Y3 s=K5;W0=0;Yj}Vh Jw=.625;Za Tl=.45;Za wave=.34,wake=B6 pairA Yg,pairB Yg,paid Yg,np=0;Z4 clearWave=[&](Y1!Jb)Zd;Ya<np;i J0 a=pairA[i],b=pairB[i];SR[a*N+b]-=Zo(paid H6<<17;Cb-=Zo(paid H6<<19;}Jb=Zq np=0;L4.T3 H0!W0)Yj};constexpr Za sens=.92,goalTune=1.1,startLag=.28;V7 tau=15;Ze Pivot dual;RNG pivotRng(Vb.s^0xabb195c18ULL)Zj;;Vd++Y1(Vd&255)Lm Qd t=Zw;tick=1+Bq+Zc(Vd>>10)L3*invDur;Xr=Vc;if(Jb&&(Vc>=wake||Vc>=Tl||Vc>=Jw||Vc>=.965))clearWave(H0 H9&&!Jb&&Vc>=wave&&Vc<.925&&Vc+.01<Tl&&Vc+.009<Jw){wave=Vc+.036;wake=Vc+.007;Zc amount=V3 Zc(1.8e6/Ur),60,520);Vo=1;k<N;k J0 a=Zy[Pj,b=Xw Zp Bm[a]<8||pivotRng.Z1(10)Uh Cy=res[a]+Lh[b]-Ca+Ky(W2 Zp Cy<-.55*K6)Zf pairA[np]=a;pairB[np]=b;paid[np++]=amount;SR[a*N+b]+=Zo(amount)<<17;Cb+=Zo(amount)<<19;}Jb=Kp L4.T3)C9 H9&&Vc>=Tl&&Vc<.956&&!(Vd&16383)){Tl+=.25;mirror(s,Hz,Zs);K9=-1e20;Z4 invert=[](Z4 Qu Yb Je Yg;Wc(Je,N,-1);V0)if(Qu[i]>=0)Je[Qu[i]]=i;copy_n(Je,N,Qu);};invert(hist);Yk<Y0 tau,drift.at);k++)invert(drift.lag[k])C9 H9&&Vc>=archStart&&!(Vd&(archEvery-1)))Y9<Xg 1,256/archEvery);j++)V1+=arch(s,Hz,Vb,Ur,Lv)Zp H9&&dual.mode&&Vc>=dual.Xz&&Vc<.982&&!(Vd&(dual.every-1))&&dual.drive(s,Hz,pivotRng,Ur,Lv))++V1;if(Hl&&Vc>=.08+U9.H8*.15)U9.Te(s)Zp Hl&&!(Vd&16383))K0.observe(s,Vc)Zp Hl Y1!Hk&&Vc>=net.Yt){K4(Z5);Jr;}net.save(s,Vc)C9 Hl&&Vc>=Jw&&Vc<.975&&!U2){Jw+=.085;Zr b=K5;Za f=U5;net.solve(b,Z2,La,Hk-960)H0 U5>f+Wf&&U5-s.F()+Zv*W0>(Z3-1)*(K5.Xb-Lb)*Xo){s=K5;if(H9){W0=0;Hz.Ww s);}}X9 N>=20&&(Vd&16383)Lm Y1!Vd||(Vd&Ve==0)J6;X9 Zs Y1 Co)updateCoalitions(s,Vb)Zp Xs&&(Vd&4095)Lm Qd f=s.F(H0 f>K9){peak=s;K9=f;X9(Vd&Ve==0){Y4.save(peak);K9=-Z8;}X9(Vd&511)Lm Jk=Jl Vd>>8)%N);rerank(s,u);rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,Zs);fillQ((u+1)%N,Zs)C9 Xs)Z3=Uk+initprice*extra*Xg Be,Uk-Vc/pEnd);Vk mu0>Be)Z3=Uk+mu0*Xg Be,Uk-1.2*Vc)C9 H9 Qd u=Vc/stopsoft;if(u>=Uk)Tk();Y3{if(Vd&&!W0)++Wk;if(Vd&&Co){control=V3 control*exp(.10*(CH*.18-Wk/32.0)),.04,4.0);Wk=0 Zp!Hz.U6&&(Vd Vq)Lm)Hz.adjust(s);}Zv=Vf*.075*.25*control*pow(2.0/.075,u*u);}X9 adapt&&Vd&&Co Qd rate=(V1-X1)/8192.0;Za decay=Zs&&Xs?fade:0.01;Za Tj=factor*(Zs?1.2:Uk)*(Xs?0.019:0.003)*pow(decay,Vc*(1+curve*(1-Vc))*cooldown)Xd changes=0;V0 Yb&h=hist[Ut]],v=V8(Hj);changes+=h!=v;h=v;}Za goal=N*(1-exp(-kept*Tj*8192/N))Vh Bu=changes/(goal+.02)Zp Hl){Bu*=K0.response;if(Vc>=startLag)Bu*=goalTune*drift.observe(s,tau,goal,changes,Tj,sens)C9 ema<0)ema=Bu;ema+=(Bu-ema)*rho;Za step=V3-K2*log(.025+live*ema+(1-live)*rate/(Tj+1e-6)),-.06,.06);adj=V3 adj+step,-1.8,Uk);X1=V1;}Ur=Uk/(T0*pow(Tend/T0,Vc)*exp(adj));}Ju=recovery/Ur;V5 m;Za Wi=-Pd(Zs&&Vd%GRate==0 Y1!heatBath(J5,Ur,Z3,H9?Zv:0,Wi))Zf}Vk Zs&&(Vb.s>>60)<(Zo)mode Y1!((Vb.s&7)?braid(J5,Yy,C2):four(J5,Yy,C2)))Zf}Vk Zs&&Jl Vb.s>>60))<mode+fq Y1 Wm(Vb.s>>48&15)<chance Y1!fan(J5,Ur,Lv*Y0 10,W0),Wi))Zf}Vk!quick(J5))Zf}Vk!propose(J5,Zs)Uh d=Uf,1,Z3)Zp H9 Yb Td=Hz.Vy(m)Vh Wt=Hy;Z4 rescue=[&]Cl bump Y1 Xy||Xr<pivot)Zd;Za grant=Wt*(lose+Xr*Xr*ramp)Zp Xr>=Tg+.01&&d+grant<=bump&&Jl Vb.s>>34)&15)<freq Y1 d+grant+radiusW*K6<=bump)Zd;Z4 Cy=[&]Y6 Y1 Tv>=N)Zd 0.;Zc Ub[b]Bt}Vh opt=Xg{Cy(Vv-1,Wr),Cy(Vz,Vv),Cy(Wr-1,Jm)});grant=gateW*grant+grantW*opt;X9 d+grant>bump&&Y2,m)){Yp Hit{Zo Ug;Zc when;Za Wt;};Ze Hit table[32768];Zo Ug=(Zy[Vv]*509u+Zy[Wr])*509u+Zy[Vz];Ug=Ug*509u+Zy[Wr-1];Hit&e=table[(Ug*2654435761u)>>
17]Zp e.Ug==Ug&&V1-e.when<425&&Wt<e.Wt+.15/Ur)Zd;Uy=Xr>=Tg?layers:Pb(Ll(s,Hz,m,d+Wt,Lv,Uy)){++V1 Zp!W0)Yj}Y3 e={Ug,Zc(V1),Wt};}}Zp d+Wt+Zv*Td<=0){rescue(0);Zf}Z4 U8=Xn x){Zd d+Wt<=Zv*x;}Xd Xq=Hz.Vm(s,m,Td,U8)Zp Xq==Zn::X6||U8(Xq)Y1!Xy&&Xr>=pivot Yb z0=Zy[Vv],z1=Zy[Wr]Xd pay=Hz.U6?0:Hz.Xc[Vv]*Hz.Jc(z0,Vv+Jm-Wr)+Hz.Xc[Wr]*Hz.Jc(z1,Vv);rescue(Zv*(pay-Td));}Zf X9!(Xy==2?fourPrec(Jq:Xy?K3(Jq:Y2,m))Y1!Xy&&Zc(Vb.s>>50&15)<liftR&&lift(s,m,Hz,Wt,Lv,Vb)){V1++Zp!W0)Yj}Zf X9!Xy)turn(s,Hz,m,Xq);Y3{Vr;Hz.Te(s,m,Xq);}}Y3{if(d<0&&d+(Hy)<=0 Tt!Ja(Jq)Zf Vr;}V1++Zp!W0&&(d>0||H9||Z3!=Uk)&&Lb<=B)Yj}clearWave();Tk();Yj Ws=0;}Ze uint16_t Kc B3;Vi Vn=0;Yd buildNetEdges(Y1!Hk){Vn=0;Zd;}U3)memset(Kc[i],0,sizeof(uint16_t)*N)Vp r=0;r<Hk;++r){Zh X4*Qu=net.p[r];Yk+1<Hn)Kc[Qu[k]][Qu[W1]++;}Vn=Hk;}Ln Kd Y6 Y1 Tv<0||a>=N||b>=N||!Vn)Zd Be;Zd Y0 Uk,Za(Kc[a][b])/Vn);}Yp Band{using U64=Zu;Yp Ko{U64 a,b;Ko operator&(Ko x Jo{a&x.a,b&x.b};}Ko operator|(Ko x Jo{a|x.a,b|x.b};}Yu mark(B1){Pn|=Qb(k&63);}Yu del(B1){Pn&=~(Qb(k&63))Wp Wv(Jo a?Xp(a):64+Xp(b)Wp pop(Y1 a Yb i=Xp(a);a&=a-1;Zd i Wp i=Xp(b)+64;b&=b-1;Zd i;}Yr has(B1 Jo(Pn>>(k&63))&1 Wp Yv(Jo Bv(a)+Bv(b);}operator Yr(Jo a||b;}};Ze Ko Y7(Zc i){Zd{i<64?(Qb i)-1:Hg,i<=64?0ULL:(Qb(i-64))-1};}Ze V7 M=128,H=1<<16,W=1024,K=24;Yp Job{Zc at,to,early,late,Jd,X1,Wq,Z2;ll o,p;Ko Wo,pref;Pc Line{Ko rem,due;Zc tm,X1;Zo hash;Za Xk;Pc Ed{Za raw,f;Zo code;Zc src;Kb Ke;Pc Back{Kb father,Ke;}Xd Yy=244,degree=15,Jv=112,cap=6;Za W8=1.;Za fee=0.188,noise=.044,alpha0=.24,disp=.12;Zc cutbin[W*(K+8)]Vh margin=.11,bins=126;Za noise0[4096]Vh wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Yg={}Xd tries=5,land=2;Za breadth=1.04,capRange=.6,wide=1.4;Hq>select(B8 Yb n=Y0{N,126,Jv/2+Zt(Jv)}H0 Qe>=chance Yb Xz=Zt(N-n+1)Zp Zt(5)Lm)Xz=Zt(2)?0:N-n;Wc(brk,N,1);Zd{Xz,Xz+n}Wp Yv=Y0 land,(n+10)/11)Vh Ha=Uq,cash Yg,Kn Yg;Zc Kt Yg,C5[2]Xd X2=N,Xf H5 i=1;i<N;i J0 a=Pl,b=Ut]Vh ev=Ca-Ky(W2;cash[i]=(ev-grip*(res[a]+Lh[b]))/Ha+mix*(Vn?Kd(W2:U9.strength(W2);Kt[i-1]=i;}cash[0]=.5;Za g=1.e6;Zc Wv=Zt(N),Xx=Zt(N)Vp r=0;r<tries;r J0 i=1+Zt(H3),a=Pl Xd num=Y0 J9[a],14)Zp!num Xv u=X5[a][Zt(num)]Xd j=Kq Zp!j||abs(j-i)<n/6||abs(j-i)>capRange*N Uh b=cash[i]+cash[j]+(res[a]+Lh[u]-sv(a,u)*Z5+Ky(a,u))/Ha;if(b<g)Wv=i,Xx=j,g=b;}C5[0]=Wv;C5[1]=Xx;Za fuzz=wobble*(.5+Qe)Vh w=wide*Y0 N,Xg n,Zc(n*(1+Qe))))Vp i=1;i<N;++i Yb d=N;Y9<Yv;j++)d=Y0 d,abs(i-C5[j]))Vh z=(d*Yv-.42*n)/w;Za near=z;Kn[i]=near+breadth*cash[i]-fuzz*Bp[Va Vq];brk[i-1]=0;}Ka(Kt,Kt+n-1,Kt+H3,[&]J2 Kn[a]<Kn[b];});Yk<n-1;k J0 i=Kt[k];X2=Y0 i,X2);Xf=Xg i,Xf);brk[i-1]=1;}X2=La,X2-1);Xf=Y0 N,Xf+1)Zp X2<n/6)X2=Pb(N-Xf<n/6)Xf=N;Zd{X2,Xf}Wp Hb=0,tab[H]={},loc[H],own Yg,Jg[M],Um;Zo Ug[M]Vh Xk[M][M],share[M],Q8[M],Wj,Ha;ll po[M],pp[M]Xd pi[M];Job Ke[M];Ed C0[W*(K+8)];Line X0[W],after[W];Back route[M][W];Band(){RNG gen(212733)Zj Z4&x:Ug)x=gen.Yt();}Za w Y6)Zh{Zi e=Cb;Zd(e&Xi*Wj-(e Q2*W7;}Yu prepare(B8,Zc l,Zc r,Yr T2){Ha=Uq;Wj=Z5*Q9;Zc m=0;Wc(own,N,-1)Vp i=l;i<r;Yb j=Hj;Y5 j<r&&!brk[j-1])++j;Job&z=Ke[m++];z.at=i;z.to=j;i=j;}Um=m;if(T2)Tf(Ke,Ke+m);po[0]=pp[0]=pi[0]=0;Ya<m;i++H4&z=Ke[i]Xd a=z.at,b=z.to;Zc low=0,K9=N;Wn Jk=Xw;own[u]=i;low=Xg low,Kh-k+a);K9=Y0 K9,Qj-k+a);}z.Wq=b-a;z.early=T2?r-K9-z.Wq:low-l;z.late=T2?r-low-z.Wq:K9-l;z.o=Up;z.p=Uw Zp T2)Qh(z.o,z.p);z.Jd=Zy[T2?b-1:a];z.X1=Zy[T2?a:b-1];po[Hj]=po[i]+z.o;pp[Hj]=pp[i]+z.p;pi[Hj]=pi[i]+z.Wq;Jg[i]=i;}sort(Jg,Jg+m,J4){Zd Ke[i].late<Ke[j].late;});Ya<m;i++)Ke[Jg[i]].Z2=i;Zc Vy=l?Zy[l-1]:
N,Yt=r<N?Zy[r]:N;Ke[m].X1=T2?Yt:Vy;Ke[m].Jd=T2?Vy:Yt;Z4 arc=[&]J2 T2?w(b,a):w(W2;};Xa<=m;a++Jk=Ke[a].X1,b=a==m?0:a+1,v=Ke[b].Jd;Za z=arc(Ki;Q8[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(T2?Lh[u]-res[v]:res[u]-Lh[v]))+alpha0*(T2?Lh[u]:res[u]));}Ya<=m;i++){Job&d=Ke[i];d.pref={};d.Wo={}Zp i<m)Vo=d.at;k<d.to;k J0 v=Xw;Zb a:(T2?Bc[v]:Wo[v])H2 own[a]>=0&&own[a]!=i)d.Wo.mark(own[a]);}Za Qg[K]Xd nn=0,ind[K]Xd k=i==m?0:Hj;Y9<=m;j++Qd Vm=arc(d.X1,Ke[j].Jd)-Q8[j]+share[j?j-1:m]-share[i];Xk[W4=Vm/Ha;if(Vn&&j!=m&&j!=i&&j!=k Qd ns=T2?Kd(Ke[j].Jd,d.X1):Kd(d.X1,Ke[j].Jd)Zp ns>0.01)Vm+=0.12*Ha*ns;X9 j==m||j==i||j==k Uh z=Vm-disp*Ha*(.014*abs(pi[k]-pi[j])+.2*Y0 4,Xg{0,Ke[j].early-pi[k],pi[k]-Ke[j].late}))H0 nn==degree&&Qg[nn-1]>=z Xv t=Y0 nn,degree-1);Y5 t&&Qg[Pk<z)Qg[t]=Qg[Pk,ind[t]=ind[Pk,--t;Qg[t]=z;ind[t]=j;nn=Y0 nn+1,degree);}Y9<nn;j++)d.pref.mark(ind[j]);}}Yu scan(Zk,X7,Zc l,Zc r,Yr T2,Za Ti){prepare(s,Vb,l,r,T2)Xd m=Um;Line*x=X0,*y=after;x[0]={Y7(m),Y7(m),0,m,0,0}Xd n=1,Z0=-1,ix=Tq K9=1.e-12,low=-1.;Zc owner=0,id0=-1;Za ev=fee*Ha*(.4+1.2*Qe),eta=noise*Ha*1.7*Qe Vh inv=W8*Xo/Ha;ev/=Ha;eta/=Ha;Ya<4096;i++)noise0[i]=eta*Bp[Va Vq];Yk<m&&n;k++Ps Zc num=0;Hb++Xd C6[256]={}Vh floor=low-margin;Ko suffix={~Y7(k+1).a&Y7(m).a,~Y7(k+1).b&Y7(m).b};Y9<n;j++H4&t=x[j];Ko a=t.rem;Zc w=Jg[t.due.Wv()],expires=Ke[w].late,at=t.tm;if(expires<at Xv v=t.X1;Ko heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Xd gaps=heads.Yv();Ko Ku=(heads|Ke[v].pref)&a;Zc Bk=heads.Wv(H0 Bk+1<m&&a.has(Bk+1))Ku.mark(Bk+1)Zp expires==at)Ku={},Ku.mark(w);Y5 Ku Yb i=Ku.pop();Z4&z=Ke[i]Zp z.early>at||z.late<at||(i!=w&&expires<at+z.Wq)||(z.Wo&a)Xv g=gaps+Zc(i&&a.has(i-1))+Zc(a.has(Hj))-Pd(g>cap)Zf ll C=Pb(i!=Bk){Ko b=a&Y7(i);Y5 b Jk=b.Wv()Xd e;if(u<64){U64 Q4=(~b.a)&(Hg<<u)Zp Q4){e=Xp(Q4);b.a&=(Hg<<e)Ls{e=64;b.a=0;}}Y3{U64 Q4=(~b.b)&(Hg<<(u-64));e=64+Xp(Q4);b.b&=(Hg<<(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Za d=t.Xk+Xk[v][i]-C*inv;Ko tail=a;tail.del(i)Zp tail.a==suffix.a&&tail.b==suffix.b Qd Xb=d+Xk[i][W1 Zp Xb>K9)K9=Xb,Z0=k,owner=j,id0=i;}Zo h=t.hash^Ug[i]Xd b=(h+Ug[i]*13585u)H1;Za fit=d-ev*g+noise0[Va&4095]Zp fit<floor&&n>Yy/2&&h!=0 Xv e;if(tab[b]==Hb&&C0[loc[b]].code==h&&C0[loc[b]].Ke==i){e=loc[b]Zp d<=C0[e].raw)Zf C6[cutbin[e]]--Ls tab[b]=Hb,loc[b]=e=num++Xd bin=84+Zc(V3(fit-low)*bins,-84.,171.));C6[bin]++;cutbin[e]=bin;C0[e]={d,fit,h,j,(Kb)i};}}Zc cap=Yy,Hc=255;Y5 Hc>0&&cap>C6[Hc])cap-=C6[Hc--]Zp num>=Yy)low+=(Hc-84)/bins;Y3 low=Xg-2.5,low-.2);n=0;Xa<num&&n<Yy;a J0 b=cutbin[a]Zp b<Hc||(b==Hc&&--cap<0)Xv j=n++;Z4&c=C0[a]Xd i=c.Ke;Z4&z=Ke[i];Z4&t=y[j];t=x[c.src];route[k][j]={(Kb)c.src,(Kb)i};t.Xk=c.raw;t.rem.del(i);t.due.del(z.Z2);t.tm+=z.Wq;t.X1=i;t.hash=c.code;}Qh(x,y)C9 Z0>=0 Yb ids[M];ids[Z0]=id0;ix=owner;Vo=Z0-1;k>=0;k--H4 z=route[k][ix];ids[k]=z.Ke;ix=z.father;}Z4 p=Zy;Zc a=T2?r-pi[Z0+1]:l;Yk<=Z0;k++H4&z=Ke[ids[T2?Z0-k:k]]Vp j=z.at;j<z.to;j++)p[a++]=Zy[j]C9!X3(p))Zd;if(Ux>B)W8=Y0 32.,W8*1.35);Y3{W8=Xg 1.,W8*.91)Zp scoreF(p)>s.F()+1.e-12)s.Ww p),Yj}}}Yu apply(Zk,X7,Za Ti){Y5 Zw<Ti H4[l,r]=select(s,Vb)Xd a=r-l;scan(s,Vb,l,l+a,Zt(2),Ti);}}};Yd polish(Zk,Lo){Z7>firstSucc(N),lastPred(N);Yr Hd=Kp Y5 Hd&&Zw<Z2){Hd=Zq Xa<N&&Zw<Z2;a++)Zb Wq=1;Wq<=4;Wq++)Zb dir=0;dir<2;dir++)Zb d=1;d<N;d++){V5 m;Xy=Pb(dir==0){Tw=a+Wq;Vz=Wr+d-1 Ls{Wr=a;Vz=a+Wq-1;Vv=a-d;X9 Vv<0||Vz>=N||Wr>Vz)Xh Ua Zp Uf,1)>Wf&&Ja(Jq){Vr;Hd=Kp}X9 Pf)Xh U3 Yb fs=N,lp=-1;Vl[Ut]])fs=Y0 fs,V2)Vp u:Wo[Ut]])lp=Xg lp,Kq);firstSucc
[i]=fs;lastPred[i]=lp;}Xa+2<N&&Zw<Z2;++a Yb x=Zy[a],cMax=Y0{H3,hi[x],firstSucc[a]-1})Vp c=a+2;c<=cMax;++c Yb y=Zy[c]Zp lo[y]>a||lastPred[c]>=a)Zf V5 m{};Xy=1;Tw=-1;Vz=c;deltaSwap(Jq Zp Uf,1)>Wf&&Tb(Jq){Vr;Hd=Kp Xh}}}}Yj}Yd Qk(Zr&W9,Qz&Wg){Zr Qa;Qa.Ww Wg);Yr improves=W9.Xb>B?Qa.Xb<W9.Xb:Qa.Xb<=B&&Qa.F()>W9.F()+Wf;if(improves&&X3(Wg)){W9=Lr(Qa);Yq(W9);}Ck mergeChains(Zk,X7,Zc X2,Zc Xf,Za He){Yp Chain{Z7>jobs,required;Zg<ll>Wa{0};}Un[2];Z7>color(N,-1),Qg(N,0)Xd Xl=0;Ud run=1+Zt(6);Vo=X2;k<Xf;Yb Ti=Y0 Xf,k+1+Zt(run))Zj;k<Ti;++k C8=Xw;Chain&c=Un[Xl];color[v]=Xl;c Qc.Kx;Qg[v]=Zc(c Qc Yl);c.Wa.Zm c.Wa.Hh+Jn);}Xl^=1;X9 Tx.Xt)Zd;Zb d=0;d<2;++d)Zb v:Un[d]Qc Yb Bw=0;Vs)if(color[u]==1-d)Bw=Xg Bw,Qg[u]);Un[d].required.Zm Bw);}Ud n0=Un[0]Qc Yl,n1=Tx Yl,Tm=2*(n1+1);Vj Xm=-1e100;B5>dp((n0+1)*Tm,Xm);Zg<Zo char>Qy(dp Yl,0);Ud Vy=V8(X2-1),after=V8(Xf);Vj gainWeight=Qp+s.G);Z4 arc=Xn u,W3 gainWeight*sv(Ki Uv(Ki;};dp[0]=dp[1]=0;Ya<=n0;++i)Y9<=n1;++j Yb Wb=i*Tm+2*j,k=X2+i+j;if(dp[Wb]==Xm&&dp[Wb+1]==Xm Xv prev0=i?Un[0]Qc[i-1]:Vy,prev1=j?Tx[j-1]:Vy;ll Ch=L0+Yn[X2]+Un[0].Wa[i]+Un[1].Wa[j]Vp d=0;d<2;++d Yb h=d?j:i,other=d?i:j;Zh Chain&c=Un[d]Zp h==Zc(c Qc Yl)||c.required[h]>other Xv v=c Qc[h]Zp k<V9||k>Vw Uh f0=dp[Wb]+arc(prev0,v),f1=dp[Wb+1]+arc(prev1,v)Xd dest=d?Wb+3:Wb+Tm;dp[Lq=Xg f0,f1)-He*Za(Ch*Ue)/B;Qy[Lq=f1>f0;}}Zc i=n0,j=n1,off=i*Tm+2*j;Zc d=dp[off+1]+arc(Tx.Hh,after)>dp[off]+arc(Un[0]Qc.Hh,after);Z7>p=Zy;Vo=Xf-1;k>=X2;--k Yb Je=Qy[i*Tm+2*j+d];Hm=d?Tx[--j]:Un[0]Qc[--i];d=Je;}Qk(s,p);Ck Hf(Zk,X7,Zc Yy,Zc maxRun,Za He,Lo){Yp Unit{Zc Bx,end,By,latest;ll Wa,Z3;};Zg<Unit>Um;Z7>owner(N)Lx Yb b=Y0 N,a+1+Zt(maxRun));Unit u{a,b,0,N,Up,Uw}Vp h=a;h<b;++h C8=Zy[h];owner[v]=Um Yl;u.By=Xg u.By,V9-(h-a));u.latest=Y0 u.latest,Vw-(h-a));}Um.Zm u);a=b;}Ud n=Um Yl;Yy=Y0 Yy,n);Ud masks=1<<(Yy-1),Jv=2*Yy,Wu=masks*Jv;Vj Xm=-1e100;Z7>needed(n*Yy,0)Vp X0=0;X0<n;++X0)Zb t=0;t<Yy&&X0+t<n;++t){Zh Unit&u=Um[X0+t]Vp h=u.Bx;h<u.end;++h)Zb p:Wo[Zy[h]]Yb idx=owner[p]Zp idx>=X0&&idx!=X0+t)needed[X0*Yy+t]|=1<<(idx-X0);}}Vj Wj=Qp+s.G);B5>link(n*(4*Yy+1));Xa<n;++a)Zb b=La,a-2*Yy);b<Y0 n,a+2*Yy+1);++b Yb x=Zy[Um[a].end-1],y=Zy[Um[b].Bx];link[a*(4*Yy+1)+2*Yy+b-a]=Wj*sv(x,y)Uv(x,y);}B5>dp(Wu,Xm),Yt(Wu);Zg<Zo Kb>back((n+1)*Wu);Z7>Yv(masks),advance(1<<Yy)Vp m=1;m<masks;++m)Yv[m]=Yv[m>>1]+(m&1)Vp m=1;m<(1<<Yy);++m)advance[m]=(m&1)?1+advance[m>>1]:0;dp[Yy-1]H5 Jh=0;Jh<n;++Jh Y1(Jh&7)Lm&&Pf)Zd;fill(Yt.Ym,Yt.Ql,Xm)Vp m=0;m<masks;++m Yb X0=Jh-Yv[m]Zp X0<0||X0>=n Xv Ji=m<<Pd(n-X0<Yy&&(Ji>>(n-X0))Xv Qt=Um[X0].Bx;ll Ch=L0+Yn[Qt]Vp Q4=Ji;Q4;Q4&=Q4-1){Zh Z4&u=Um[X0+Us(Q4)];Qt+=u.end-u.Bx;Ch+=u.Wa Wp Jx=((1<<Y0 Yy,n-X0))-1)&~Ji Zj;Jx;Jx&=Jx-1 Yb t=Us(Jx),b=X0+t Zp(needed[X0*Yy+t]&~Ji)||Qt<Um[b].By||Qt>Um[b].latest Xv combined=Ji|(1<<t),Jf=advance[combined],dest=(combined>>(Jf+1))*Jv+Yy+t-Jf;Za Z0=Xm;Zc Q8 H5 z=0;z<Jv;++z Qd Kn=dp[m*Jv+z]Zp Kn==Xm Xv a=X0+z-Yy;if(a>=0)Kn+=link[a*(4*Yy+1)+2*Yy+b-a]Zp Kn>Z0){Z0=Kn;Q8=m*Jv+z;}X9 Z0==Xm)Zf Z0-=He*Za(Ch*Um[b].Z3)/B;if(Z0>Yt[Lq){Yt[Lq=Z0;back[(Jh+1)*Wu+Lq=Q8;}}}dp.Qh(Yt)Wp z=max_element(dp.Ym,dp.Ym+Jv)-dp.Ym Zp dp[z]==Xm)Zd;Z7>p(N)Xd end=N;Zb Jh=n;Jh>0;--Jh Yb X0=Jh-Yv[z/Jv],idx=X0+z%Jv-Yy;Zh Z4&u=Um[idx];end-=u.end-u.Bx;Bl(Lu+u.Bx,Lu+u.end,p.Ym+end);z=back[Jh*Wu+z];}Qk(s,p);Ck exactBudget(Zk Y1 N>18||Lb<=B)Zd;Ud Bs=1<<N;Zg<ll>Ch(Bs,L0),Z0(Bs,B+1);Zg<Zo char>Qy(Bs);Z7>Bw(N,0);Wy)Zb p:Wo[v])Bw[v]|=1<<p;Z0[0]H5 Vt=0;Vt<Bs;++Vt Y1 Vt)Ch[Vt]=Ch[Vt&(Vt-1)]+O[Us(Vt)]Zp Z0
[Vt]>B Xv Qt=C7(Vt)Vp X2=(Bs-1)^Vt;X2;X2&=X2-1 C8=Us(X2)Zp(Bw[v]&~Vt)||Qt<V9||Qt>Vw)Zf ll Xb=Z0[Vt]+Ch[Vt]*Ue+Jn*POUT[v]Xd dest=Vt|(1<<v)Zp Xb<Z0[Lq){Z0[Lq=Xb;Qy[Lq=v;}}X9 Z0.Hh<=B){Z7>p(N)Xd Vt=Bs-1;Vo=H3;k>=0;--k){Hm=Qy[Vt];Vt^=1<<Hm;}s.Ww p);Yj}}Jj smallSearch(Zk,Lo){Z7>Wg(N),Bw(N);Wy)Vs)Bw[v]|=1<<u;Zo visits=0;Yr stopped=Zq Z4 dfs=[&](Z4&&self,B1,Zc Vt,ll Ch,ll Xb,Za g,Za e)->Yu{if((++visits&4095)Lm&&Pf)stopped=Kp if(stopped||Xb>B)Zd;if(k==N Qd f=logq(g)-Za(Xb)/B-0.002*e;if(f>U5){s.Ww Wg);Yj}Zd;}Wy H2!(Vt&(1<<v))&&Vw<k)Zd;Wy Y1(Vt&(1<<v))||(Bw[v]&~Vt)||V9>k Xv X1=k?Wg[Pj:-1;Wg[k]=v;self(self,k+1,Vt|(1<<v),Ch+Jn,Xb+Ue*Ch+POUT[v]*Jn,g+sv(Ph,e+rv(Ph);}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;Ck exactWindowDP(Zk,Lo Y1 Pf)Zd;Zg<Z7>>C(N+1);Zg<ll>forcedO(N+1,L0)Xd maxC=0;Yk<=Hn){Wy Y1 Vw<k)forcedO[k]+=Jn;Vk V9<k&&Vw>=k)C[k].Kx;}maxC=Xg maxC,Wm C[k]Yl)Zp maxC>20)Zd;}Zg<Z7>>bitOf(N+1,Z7>(N,-1));Yk<=Hn)Zb Hr<Wm C[k]Yl;++b)Hp[C[k][b]]=b;Z4 solveLinear=[&]Cl Wj,Za Z3)->Z7>{Yp St{Zi Vt;X4 X1;Za Kn;Zc Qy;};Zg<Zg<pair<X4,X4>>>K8(N+1);Zg<Zg<St>>lay(2);lay[0].Zm{0u,-1,Be,-1});V7 HSIZE=1<<20,MAX_ST=24000;Zg<Zu>hkey(HSIZE,Hg);Z7>hval(HSIZE,-1),Tn;Tn.reserve(16384);Yk<Hn Y1(k&7)Lm&&Pf)Zd{}Xd Bz=0,Jy=-1;Z7>elig;Wy)if(V9<=k&&Vw>=k){elig.Kx Zp Vw==k Y1 Hp[v]>=0)Bz|=1<<Hp[v];Y3 Jy=v;}}Zc szK=Wm C[k]Yl,nextBit[22]Vp Hr<szK;++b)nextBit[b]=bitOf[W1[C[k][b]];Yp EI{Zc v,ob,nb;Zi preq;};Zg<EI>einf;Zb v:elig){Yr blk=Zq Zi preq=0;Vs Y1 Qj<k Xv bu=Hp[u]Zp bu>=0)preq|=1u<<bu;Y3{blk=Kp Xh}X9!blk)einf.Zm{v,Hp[v],bitOf[W1[v],preq});}Z4&curL=lay[k&1];Z4&Jz=lay[!(k&1)];Jz.clear()Vp Qt:Tn){hkey[Qt]=Hg;hval[Qt]=-1;}Tn.clear()Vp si=0;si<Wm curL Yl;++si){Zh St&st=curL[si];Zi missM=Kw Bz&~st.Vt;Zc nMiss=C7(missM)+(Jy>=0?1:0)Zp nMiss>1)Zf ll Ch=forcedO[k];Zi mm=st.Vt,proj=0;Y5 mm Yb b=Us(mm);mm&=mm-1;Ch+=O[C[k][b]]Xd nb=nextBit[b]Zp nb>=0)proj|=1u<<nb;}for(Zh Z4&ei:einf C8=ei.v;if(ei.ob>=0&&((st.Vt>>ei.ob)&1u)Tt nMiss==1 Y1 Jy>=0 Y1 v!=Jy)Zf}Vk ei.ob<0||!((missM>>ei.ob)&1u))Zf X9(ei.preq&~st.Vt)!=0)Zf Zi nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Vh lk=st.X1>=0?(Wj*sv(st.Ph Uv(st.Ph):Be;Za nv=st.Kn+lk-Z3*Za(Ch*Ue+Jn*POUT[v])*Xo;Zu Ug=((Zu)nm<<10)|(Zu)(v+1)Xd h=Jl Ug*0x9e3779b97f4a7c15ULL)>>(64-20));Y5 hkey[h]!=Hg&&hkey[h]!=Ug)h=(h+1)&(HSIZE-1)Zp hkey[h]==Hg){hkey[h]=Ug;hval[h]=Wm Jz Yl;Tn.Zm h);Jz.Zm{nm,(X4)v,nv,si})Ls{Zc ix=hval[h]Zp nv>Jz[ix].Kn){Jz[ix].Kn=nv;Jz[ix].Qy=si;}}}X9 Jz.Xt)Zd{}Zp Jz Yl>MAX_ST){Ka(Jz.Ym,Jz.Ym+MAX_ST,Jz.Ql,[](Zh St&a,Zh St&b){Zd a.Kn>b.Kn;});Jz.U4(MAX_ST);}K8[W1.reserve(Jz Yl)Zj Z4&v:Jz)K8[W1.emplace_back(v.X1,v.Qy);}Z4&fin=lay[N&1]Zp fin.Xt)Zd{}Xd bi H5 i=1;i<Wm fin Yl;++i)if(fin[i].Kn>fin[bi].Kn)bi=i;Z7>ord(N)Xd ci=bi;Vo=N;k>=1;--k){ord[Pj=K8[k][ci].Wv;ci=K8[k][ci].Xx;}Zd ord;}Vh Z3=Uk;Zb it=0;it<5&&Zw<Z2;++it Qd Wj=Qp+(U2?s.G:K5.G));Z4 p=solveLinear(Wj,Z3)Zp p.Xt)Xh ll c=Ux Vh prevBest=U5;Qk(s,p)Zp c>B)Z3=Y0 1e6,Z3*2.5+0.5);Vk Z3>Uk)Z3=Xg Uk,0.5*(Uk+Z3));Vk it>=1&&fabs(U5-prevBest)<Wf)Xh}}Zc main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Vj TL=atof(envs("ROUTE_TL","4.75"));RNG Vb(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);readAll();N Pg;L0=Xu;B=Xu;Qv.U4(N);O.U4(N);L5.U4(N);POUT.U4(N);Bd=0;V0){Qv[i]=readReal();O[i]=Xu;L5[i]=Xu;POUT[i]=Xu;Bd+=Qv[i];Cx+=L5[i]*L0+O[i]*POUT[i];}SR.assign(Zx)N*N,0)Py]=Y0 B4,100000u)Py]|=Y0 B4,1000u)<<17;Zc M Pg;Bc.Wz,{});Wo.Wz,{})Vp e=0;e<M;e++Jk Pg-1,v Pg-1;Bc[u].
Kx;Wo[v].Zm u);}lo.U4(N);hi.U4(N);V0){lo[i]Pg-1;hi[i]Pg-1;}U=Bd+100.0*(H3);Xo=Uk/Cl)B;Pa;V0)Ce}Vh maxRowS=0 Lx a++Qd m H5 Hr<N;b++)m=Xg m,sv(W2);maxRowS+=m;}Ta=Xg Uk,Bd+0.7*maxRowS);toll=.15;slotPrices();K4(Uk/Ta);Uz;Cp>Q6;Z7>edf=Kv[](Zc,W3 Vx(v);}H0 edf.Xt||!X3(edf)){V4 none(N,0);edf.clear();edfFrom(none,0,&edf);}Pi"edf",edf}H0 N>1)Pi"sidney",Q5(sidneyOrder(Y0 TL*0.14,Zw+0.55)))}H0 N>1)Pi"nn",Kv[](Zc X1,W3 X1<0?1e-9*Vx(v):wEdge(Ph;})})Vh Qw=Pb(N>1&&N<=600)Pi"cc",Q5(cycleCoverPath(Qw))}H0 N>10)jointSeeds(Q6,Vb,TL*0.13);Zr Jp;Yr have=Zq Za bestSeedF=-Z8;ll Wd=numeric_limits<ll>::Xg)Zj Z4&[name,p]:Q6 Y1!X3(p))Zf ll c=Ux Vh f=scoreF(p);Yr better=!have||(c<=B&&(Wd>B||f>bestSeedF))||(c>B&&Wd>B&&c<Wd)Zp better){Jp.Ww p);have=Kp bestSeedF=f;Wd=c;}X9!have Y1!X3(edf))Zd 1;Jp.Ww edf);}Yq(Jp);Yr exact=N<=10&&smallSearch(Jp,TL*0.8)Zp N>=2&&!exact){exactBudget(Jp);exactWindowDP(Jp,Y0 TL*0.25,Zw+0.45)H0 Jp.Xb>B){Hf(Jp,Vb,7,1,1e10,TL*0.2)Vp Js=0;Js<8&&Jp.Xb>B&&Zw<TL*0.18;++Js)mergeChains(Jp,Vb,0,N,1e6)Vp restart=0;Jp.Xb>B&&Zw<TL*0.96;++restart){Zr To=Jp;if(restart%3==1){Zh Z4&p=Q6[Zt(Q6 Yl)].Xx;if(X3(p))To.Ww p);}budgetPhase(To,Vb,Y0 TL*0.96,Zw+TL*0.065)H0 To.Xb<Jp.Xb)Jp=Lr(To)Zp Jp.Xb>B)Hf(Jp,Vb,7,1+Zt(5),1e10,TL*0.96);}}Yq(Jp);{Zc mobility=0;U3)mobility+=hi[i]-lo[i]Vh cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;anneal(Jp,Vb,TL*(N<50?.962:cutoff),.7);Jp=U2?Jp:K5;if(N>=50&&!U2 Qd tm=Zw Zp Hk)Cq.945,tm+TL*0.05));buildNetEdges()Vh preBF=U5;Ze Band w;w.apply(Jp,Vb,TL*.98)Zp Hk&&U5>preBF+Wf&&Zw<TL*.990){Jp=K5;Cq.992,Zw+TL*0.015),La,Hk-960));}}}Zr s=U2?Jp:K5;polish(s,TL*0.994)Zp!U2&&Zw<TL){s=K5;polish(s,TL);}}Qz&out=U2?Jp.p:K5.p;string buf Qf){buf+=to_string(out[Bf?H3-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;}
