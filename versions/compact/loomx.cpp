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
#define Za for(int
#define Zb double
#define Zc int
#define Zd return
#define Ze static
#define Zf continue;
#define Zg vector
#define Zh const
#define Zi ;for(
#define Zj uint32_t
#define Zk State&s
#define Zl push_back(
#define Zm junction
#define Zn WindowPenalty
#define Zo State
#define Zp ;if(
#define Zq false;
#define Zr shortlist
#define Zs rng.range
#define Zt uint64_t
#define Zu unsigned
#define Zv elapsed()
#define Zw pressure
#define Zx (size_t
#define Zy size_t
#define Zz best
#define Z0 deadline
#define Z1 price
#define Z2 [505]
#define Z3 s.p
#define Z4 auto
#define Z5 s.invQG
#define Z6 Ze inline
#define Z7 Za i=0;i
#define Z8 Zg<Zc
#define Z9 numeric_limits<Zb>::infinity()
#define Ya Za v=0;v<N;
#define Yb ){Zc
#define Yc Zd Zq
#define Yd Ze void
#define Ye Za u=0;u<N;u++)
#define Yf Za u=0;u<N;u++
#define Yg Zk,Zh Move&m
#define Yh offerBest(s);
#define Yi s.pos
#define Yj Za k=0;k
#define Yk .size()
#define Yl begin()
#define Ym Za u=0;u<N;
#define Yn offerBest
#define Yo next
#define Yp bool
#define Yq Zd true;
#define Yr struct
#define Ys void
#define Yt count
#define Yu Zh Zk
#define Yv (Zc a,Zc b)
#define Yw prefix
#define Yx width
#define Yy ;Za
#define Yz s.PO
#define Y0 ){if(
#define Y1 Za k
#define Y2 recent
#define Y3 while(
#define Y4 else
#define Y5 distance
#define Y6 min(
#define Y7 cost
#define Y8 s.PP
#define Y9 sizeof(Zc)
#define Xa weight
#define Xb ;Zc
#define Xc )Zf Zc
#define Xd IN[IP]>='0'&&IN[IP]<='9')
#define Xe last
#define Xf Yb a=m.a,b=m.b,c
#define Xg break;
#define Xh impossible
#define Xi max(
#define Xj INV_B
#define Xk __builtin_ctzll
#define Xl value
#define Xm precedenceBlock
#define Xn fraction
#define Xo mainPass
#define Xp empty()
#define Xq Za j=0;j
#define Xr readInt()
#define Xs second
#define Xt m.type
#define Xu Z3[k]
#define Xv start
#define Xw front
#define Xx right
#define Xy side
#define Xz diff
#define X0 validOrder
#define X1 total
#define X2 int16_t
#define X3 preferred
#define X4 524287)
#define X5 RNG&rng
#define X6 r.range
#define X7 }if(
#define X8 rng.Yo()
#define X9 rng
#define Va left
#define Vb frac
#define Vc iters
#define Vd Ze Zb
#define Ve 131071)
#define Vf scale
#define Vg Ze Zc
#define Vh Zh Zb
#define Vi Y4 if(
#define Vj ;Zb
#define Vk Z7<N;i++
#define Vl netEdgeTotal
#define Vm [&](Zc
#define Vn applyMove(s,m)
#define Vo mask
#define Vp >>17)
#define Vq smithRatio
#define Vr forbidden
#define Vs multiplier
#define Vt __builtin_ctz
#define Vu delta
#define Vv s.at
#define Vw hi[v]
#define Vx &65535
#define Vy pred[v]
#define Vz PIN[v]
#define V0 Yi[v]
#define V1 Zg<char>
#define V2 pred
#define V3 constexpr Zc
#define V4 clamp(
#define V5 m.c
#define V6 Ya v++)if
#define V7 Yy a=0;a<N;
#define V8 Zh Zc
#define V9 m.a
#define Ua Z3[i
#define Ub a=0;a
#define Uc )Zf Zb
#define Ud lo[v]
#define Ue (IN[IP++]-'0')
#define Uf dGi;s.Ei+=m.dEi;s.syncGE(
#define Ug 1.0
#define Uh coalFwd
#define Ui units
#define Uj chain
#define Uk Zb Z1,Zb Zw
#define Ul .001+38*Y6.01,Z5)
#define Um Move
#define Un before
#define Uo fill_n
#define Up prepareIncoming()
#define Uq s,m)
#define Ur -0.002*rv
#define Us fullCost(p)
#define Ut invT
#define Uu accepted
#define Uv makeCandidates()
#define Uw IN[IP]==
#define Ux BEST.p.Xp
#define Uy v:succ[u]
#define Uz Z7<N;++i
#define U0 len
#define U1 resize
#define U2 coalBwd
#define U3 BEST_F
#define U4 freeAll
#define U5 reject
#define U6 memory0
#define U7 tokens
#define U8 offset
#define U9 bestSeedCost
#define Wa init(
#define Wb a,b)
#define Wc deltaF(s,m
#define Wd x=Z3[a],y=Z3
#define We 1e-12
#define Wf order
#define Wg key
#define Wh carry
#define Wi slope
#define Wj feasibleSamples
#define Wk Z6 Yp
#define Wl Y1=a;k<b;k++
#define Wm pos
#define Wn ){Zb
#define Wo (Zc)
#define Wp u][v]
#define Wq depth
#define Wr cells
#define Ws first
#define Wt ;}Zc
#define Wu >>32)
#define Wv Ya++v
#define Ww assign(N
#define Wx Zn::Y5
#define Wy win.X1
#define Wz k+1]
#define W0 Zc v){Zd
#define W1 i][j]
#define W2 Yz[b]-Yz[a]
#define W3 Y7+=m.dC;s.Gi+=m.Uf)
#define W4 rebuild
#define W5 prevDepth
#define W6 costPrice
#define W7 incumbent
#define W8 candidate
#define W9 1ULL<<
#define Qa .jobs
#define Qb X9.uni()
#define Qc ;Yj<N;k++
#define Qd Y8[b]-Y8[a]
#define Qe rank
#define Qf swap
#define Qg win
#define Qh considerRoute
#define Qi end()
#define Qj Y2.Yt
#define Qk deltaBlock(Uq
#define Ql =0;Za
#define Qm Ug/Xi Ug,Qsum
#define Qn memcpy
#define Qo row
#define Qp coverBound
#define Qq BADN
#define Qr __builtin_popcount
#define Qs parent
#define Qt Zh Z8>
#define Qu ;memmove(p
#define Qw v=Y2.Yo[u]
#define Qx hi[u]
#define Qy r.Yo()
#define Qz cutoff=Xi 0.,ans.Wg-noise)-center
#define Q0 bits
#define Q1 repairToward
#define Q2 seeds
#define Q3 alpha
#define Q4 base
#define Q5 prior
#define Q6 feasibleMove
#define Q7 altered
#define Q8 from
#define Q9 prev
#define Ja shift
#define Jb high
#define Jc dueOrder
#define Jd layer
#define Je selected
#define Jf Ze Yp
#define Jg Yb u
#define Jh ++Yb
#define Ji Zc((
#define Jj .002*rv
#define Jk O[v]
#define Jl cur
#define Jm m.b
#define Jn alternatives(s);Uv;initQ(Zr);Up
#define Jo pass
#define Jp gap
#define Jq edgeScale
#define Jr coin
#define Js span
#define Jt nextMerge
#define Ju available
#define Jv mustFresh
#define Jw nxtL
#define Jx Z3.data()
#define Jy s,X9,m
#define Jz refreshValues(s);refreshBad(s)
#define J0 v=0;Y3 Xd v=v*10
#define J1 x=Z3[p1],y=Z3[p2
#define J2 Yg Xf=m.j,d=V5+1
#define J3 PREFN
#define J4 nth_element
#define J5 short
#define J6 netEdgeFreq
#define J7 netStrength
#define J8 job
#define J9 Ze Z8
#define Ka Zh Yg
#define Kb Zh Zj M=0x1FFFFu;m.dGi=Ji n1&M
#define Kc Zh{Zd
#define Kd u,v)
#define Ke Zi Zy i=0;i
#define Kf 56&15)<activeP&&na)u=active[(
#define Kg val
#define Kh Mask
#define Ki true;
#define Kj Yi[u]
#define Kk y==x||y==x+1)Yc
#define Kl Yv{Zd(a<0||b<0)
#define Km changed
#define Kn .000002
#define Ko ranking
#define Kp choices
#define Kq scheduleBy(
#define Kr (Zj)
#define Ks Zl v)
#define Kt >>19)
#define Ku Zk,Zn&w
#define Kv dEi+=Ji t Vp+(z Vp)-Ji l Vp
#define Kw succ
#define Kx flow
#define Ky remCount
#define Kz lambda
#define K0 precedenceSwap
#define K1 edgePrices
#define K2 .001
#define K3 BEST
#define K4 gain
#define K5 trace
#define K6 unit
#define K7 generation
#define K8 minbin
#define K9 improved
#define Ha costWeight
#define Hb frontierSearch
#define Hc ~0ULL
#define Hd back()
#define He template<class
#define Hf s.Y7
#define Hg net.n
#define Hh Xo&&Zr
#define Hi p[k]
#define Hj lo[u]
#define Hk N;++k
#define Hl crossed[u]
#define Hm bitOf[k]
#define Hn pair<Zc,Zc
#define Ho b=0;b
#define Hp sv(Wb*Z5
#define Hq (Vc&16383)
#define Hr Za t=0;t
#define Hs temp+(b-a)
#define Ht Yb p1=V9,p2=V5
#define Hu Um m Zp!propose(Jy)Uc d=Wc
#define Hv dEi=Ji n1 Vp+(n2 Vp+(n3 Vp
#define Hw Zb)Gi*0.001;E=(Zb)Ei*0.001
#define Hx Wh>=0?Wh:coins[X8&4095]/Ut
#define Hy >>16
#define Hz N-1
#define H0 syncGE()
#define H1 [i])
#define H2 (branch?Xs:Zz)
#define H3 Zc(PIN H1,X2(lo H1,X2(hi H1
#define H4 seen
#define H5 scal
#define H6 soft
#define H7 m.dC
#define H8 ){Z4
#define H9 w.Yw
#define La ]Zp v<0)Yc
#define Lb Yu,RNG&r,Um&m
#define Lc ;Zj e=Zm[x][y]
#define Ld Ka Xf=V5,lenA=b-a,lenB=c
#define Le j Jh w=Xi 0,Xi LOK[j]-sh
#define Lf ANC_W
#define Lg indeg
#define Lh place
#define Li fresh
#define Lj merit
#define Lk extension
#define Ll chainStep
#define Lm )Zp
#define Ln Z6 Zb
#define Lo Zb Z0
#define Lp dest]
#define Lq std::move
#define Lr ;}Y4
#define Ls i+1
#define Lt refresh(s
#define Lu Z3.Yl
#define Lv Z1,Zw
#define Lw Vm i,Zc j
#define Lx a][b]
#define Ly -Ji o1 Vp+(o2 Vp+(o3 Vp
#define Lz Zp t>Z0)Xg Zb Vb=(t-Xv)
#define L1 fullGEi(Z3,s.Gi,s.Ei);s
#define L2 ANC_BS
#define L3 DESC_BS
#define L4 placed
#define L5 listSchedule
#define L6 QG_EST
#define L7 feasibleSwap
#define L8 bid
#define L9 gammaX
#define Ta old
#define Tb update
#define Tc reverse
#define Td origin
#define Te retried
#define Tf stop
#define Tg target
#define Th closeWindows
#define Ti reflect
#define Tj stride
#define Tk touched
#define Tl attempt
#define Tm logq(G
#define Tn 0;Zb
#define To V5+1
#define Tp tax[Wp
#define Tq minv[j]
#define Tr )Zf if(
#define Ts u:Vy)if
#define Tt Uj[1]Qa
#define Tu V6(rem[v]
#define Tv w[Zx)a*n+nxt
#define Tw Jm-V9,y=To-Jm,t Z2 Zp x
#define Tx dGi+=Ji t&Ve+(z&Ve)-Ji
#define Ty ;mx=Xi mx,w);sum+=w*Xa
#define Tz out
#define T1 rev
#define T2 )if(
#define T3 (Vc&8191)==0
#define T4 p+x,Y9*y)
#define T5 s.W4(V9,V5);
#define T6 SR[Zx)a*N+b]
#define T7 PIN
#define T8 Qsum
#define T9 0.0
#define Ba mirrored
#define Bb canBeAdj
#define Bc priority
#define Bd incoming
#define Be smithWithin
#define Bf copy
#define Bg trust
#define Bh cheapest
#define Bi crossVal
#define Bj shock
#define Bk timeoutR
#define Bl bound
#define Bm size
#define Bn ratio
#define Bo __builtin_popcountll
#define Bp need
#define Bq begin
#define Br earliest
#define Bs mustBitMask
#define Bt Za v
#define Bu Zc k
#define Bv Z2 Z2
#define Bw readMilli()
#define Bx Zg<Zb
#define By 0;Zc
#define Bz indexRows()
#define B0 Yu,X5
#define B1 BESTV[a]
#define B2 Yy j=0;j
#define B3 ==0&&Zv>=Z0
#define B4 (e&X4*K2*Z5
#define B5 w=0;w<W;w++
#define B6 data0[i]={Zc(O H1,H3
#define B7 i=Hz;i>=0;i--Jg=topo
#define B8 Ke<q Yk;i++)for(Z4&e
#define B9 t,Y9*x)Lr{Qn(t,T4 Qu
#define Ca Yc Xt=2;V9=a;Jm=b;V5
#define Cb ctx
#define Cc res
#define Cd }Yd
#define Ce (Zb
#define Cf ;X7
#define Cg skipWs()
#define Ch &&Qj>=4
#define Ci Zg<pair<string,Z8>>
#define Cj net.solve(Jl,Y6 TL*
#define Ck ++Jo){Uz Wn Zz=-1e6
#define Cl e.cap>We&&lvl[e.to]
#define Cm Yi[BADA[X6(Qq)]]+1)
#define Cn Ji o1&M)+(o2&M)+(o3
#define Co Tx l&Ve+(h&Ve);m.Kv
#define Cp Le,HIK[j]+sh))Ty[j]
#define Cq anchorCost
#define Cr loss
#define Cs PREF
#define Ct pool
#define Cu seed
#define Cv bias
#define Cw estimateT0
#define Cx backup
#define Cy center
#define Cz cash
#define C0 counts
#define C1 Yb v
#define C2 -Yz
#define C3 Xi 0
#define C4 propagateWindows()
#define C5 0;if
#define C6 };Yr
#define C7 1;if
#define C8 =Wo Xr
#define C9 Xe,v)
Yr RNG{Zt s;explicit RNG(Zt x):s(x?x:88172645463325252ULL){}Zt Yo(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Zb uni(){Zd(Yo()>>11)*(Ug/9007199254740992.0)Wt range(Zc n){Zd Wo(((Yo()Wu*(Zt)Kr n)Wu;}};Ze Zh char*envs(Zh char*k,Zh char*d){Zh char*v=getenv(k);Zd v?v:d;}Ze V1 IN;Ze Zy IP=0;Yd readAll(){IN.U1(1<<22);Zy U0=0 Zi;;Y0 U0==IN Yk)IN.U1(IN Yk*2);Zy r=fread(IN.data()+U0,1,IN Yk-U0,stdin)Zp r==0)Xg U0+=r;}IN.U1(U0);IN.Zl 0);Cd Cg{Y3 IN[IP]&&(Uw' '||Uw'\n'||Uw'\r'||Uw'\t'||Uw'\v'||Uw'\f'))IP++;}Ze ll Xr{Cg;ll J0+Ue;Zd v;}Ze Zj Bw{Cg;Zj J0+Kr Ue;v*=1000;if(Uw'.'){IP++;Zj Vf=100;Y3 Xd{v+=Vf*Kr Ue;Vf/=10;}}Zd v;}Vd readReal(){Cg Vj J0+Ue Zp Uw'.'){IP++Vj f=0.1;Y3 Xd{v+=Ue*f;f*=0.1;}}Zd v;}Vg N;Ze ll L0,B;Ze Bx>Qv;Ze Zg<ll>O,T7,POUT;Ze Zg<Zj>SR;Ze Zg<Z8>>Kw,V2;J9>lo,hi;Vd T8,U;Z6 Zj sr Kl?0u:T6;}Ln sv Kl?T9:Ce)(T6&0x1FFFFu)*0.001;}Ln rv Kl?T9:Ce)(T6 Vp*0.001;}Ln logq(Zb G){Zd U==0?T9:log(Xi T8+G,We));}Vd Xj=Ug;Ln dlogqFast(Zb G,Zb invQG,Zb dG Y0 U==0)Zd T9;if(invQG>Ug||T8+G+dG<Ug)Zd Tm+dG)-Tm)Vj x=dG*invQG;if(x>=0.05||x<=-0.05)Zd Tm+dG)-Tm);Zd x*(Ug-x*(0.5-x*(Ug/3.0-x*0.25)));}Ln fastAccept(Zb z Wn zc=z>-20.0?z:-20.0;zc=zc<T9?zc:T9;int32_t Q0=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Qn(&r,&Q0,sizeof r)Vj v=z>-20.0?Ce)r:T9;Zd z>=T9?Ug:v;}Jf Ba;Ze ll Cq;Ze ll fullCost(Qt&p){ll Cb=0,c=Cq;Za a:p){c+=T7[a]*Cb;Cb+=O[a];}Zd c;Cd fullGEi(Qt&p,ll&Gi,ll&Ei){Gi=Ei=0;Yj+1<N;k++){Zj v=SR[Zx)Hi*N+p[Wz];Gi+=v&0x1FFFFu;Ei+=v>>17;}Cd fullGE(Qt&p,Zb&G,Zb&E){ll Gi,Ei;fullGEi(p,Gi,Ei);G=(Hw;}Vd scoreF(Qt&p Wn G,E;fullGE(p,G,E);Zd Tm)-Ce)Us/Ce)B-0.002*E;}Jf X0(Qt&p Y0(Zc)p Yk!=N)Yc Z8>Wm(N,-1)Qc Y0 Hi<0||Hi>=N||Wm[Hi]!=-1)Yc Wm[Hi]=k;}Ye{if(Wm[u]<Hj||Wm[u]>Qx)Yc Za Uy)if(Wm[u]>=Wm[v])Yc}Yq}Yr Data{Zc o,p;X2 e,l;};Ze Data data0 Z2;J9>topo;Vg Lf=0;Ze Zg<Zt>L2,L3;Wk isAnc Yv{Zd(L2[Zx)a*Lf+(b>>6)]>>(b&63))&1ULL;}Wk hasInter Yv{Zh Zt*da=&L3[Zx)a*Lf],*ab=&L2[Zx)b*Lf]Yy w=0;w<Lf;++w)if(da[w]&ab[w])Yq Yc}Wk Bb Yv{Zd a!=b&&!isAnc(Wb&&Xi lo[a]+1,lo[b])<=Y6 hi[a]+1,hi[b])&&!hasInter(Wb;Cd C4{Z8>Lg(N,0);Ye Za Uy)Lg[v]++;topo.clear();Z8>st;Ye if(!Lg[u])st.Zl u);Y3!st.Xp Jg=st.Hd;st.pop_back();topo.Zl u)Yy Uy T2--Lg[v]==0)st.Ks Wt W=(N+63)/64;Lf=W;Zg<Zt>desc(Zx)N*W,0),anc(Zx)N*W,0)Yy B7[i]Yy Uy){desc[Zx)u*W+v/64]|=W9(v%64)Yy B5)desc[Zx)u*W+w]|=desc[Zx)v*W+w];}}Vk C1=topo[i]Yy u:Vy){anc[Zx)v*W+u/64]|=W9(u%64)Yy B5)anc[Zx)v*W+w]|=anc[Zx)u*W+w];}}L2=anc;L3=desc;Z4 members=[&](Zh Zg<Zt>&bs,Zc u){Z8>Tz;Za B5){Zt x=bs[Zx)u*W+w];Y3 x Yb b=Xk(x);Tz.Zl w*64+b);x&=x-1;}}Zd Tz;}Yy round=0;round<4;round++){Yp Km=Zq Za B7[i];Z8>d=members(desc,u)Zp d.Xp)Zf Z8>hs;Bt:d)hs.Zl Vw);sort(hs.Yl,hs.Qi)Xb Zz=Qx Zi Zy k=0;k<hs Yk;k++)Zz=Y6 Zz,hs[k]-Wo(k+1)Lm Zz<Qx){Qx=Zz;Km=Ki}}Vk C1=topo[i];Z8>a=members(anc,v)Zp a.Xp)Zf Z8>ls;Za u:a)ls.Zl Hj);sort(ls.rbegin(),ls.rend())Xb Zz=Ud Zi Zy k=0;k<ls Yk;k++)Zz=Xi Zz,ls[k]+Wo(k+1)Lm Zz>Ud){Ud=Zz;Km=Ki}X7!Km)Xg}}Jf edfFrom(Zh V1&L4,Zc Xv,Z8>*Tz=nullptr){Z8>Lg(N,0);Ye if(!L4[u])Za Uy)Lg[v]++;Zg<Z8>>bucket(N+1);priority_queue<Hn>,Zg<Hn>>,greater<Hn>>>ready;Z4 release=Vm v,Bu Y0 Ud<=k)ready.push({Vw,v});Y4 bucket[Ud].Ks;};Ye if(!L4[u]&&Lg[u]==0)release(u,Xv)Yy k=Xv;k<N;k++){Bt:bucket[k])ready.push({Vw,v});bucket[k].clear(Lm ready.Xp)Yc Z4[h,v]=ready.top();ready.pop(Lm h<k)Yc if(Tz)Tz->Ks Yy w:Kw[v]T2--Lg[w]==0)release(w,k+1);}Yq}He Priority,class OnPick>J9>L5(Priority Bc,OnPick onPick){Z8>Bd(N),due(N),Wf;V1 L4(N);Wv){Bd[v]=Vy Yk;++due[Vw];}Yj<Hk Yb Yt=0,cut
=k Zi;cut<N;++cut){Yt+=due[cut]Zp Yt>=cut-k+1)Xg}Zc Zz=-1,Xe=k?Wf.Hd:-1;Zb Xl=-Z9;Wv Y0 L4[v]||Bd[v]||Ud>k||Vw>cut||Vw<k Uc x=Bc(C9 Zp x>Xl){Zz=v;Xl=x;}X7 Zz<0)Zd{};Wf.Zl Zz);L4[Zz]=1;--due[hi[Zz]]Yy v:Kw[Zz])--Bd[v];onPick(Zz);}Zd Wf;}J9>Kq Zh function<Zb(Zc,Zc)>&Bc){Zd L5(Bc,[]Wo{});}J9>Q1(Qt&desired){Z8>Qe(N)Qc)Qe[desired[k]]=k;Zd Kq Vm,W0-Ce)Qe[v];});}Vd L6=Ug;Ln wEdge Yv{Zd sv(Wb-0.002*L6*rv(Wb;}Vd Vq(W0 Jk==0?1e18:Ce)Vz/Ce)Jk;}Yr Dinic{Yr E{Zc to;Zb cap;Zc T1;};Zg<Zg<E>>g;Z8>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Ys add(Zc a,Zc b,Zb c){g[a].Zl{b,c,Wo g[b]Yk});g[b].Zl{a,0,Wo g[a]Yk-1});}Yp bfs(Zc s,Zc t){fill(lvl.Yl,lvl.Qi,-1);lvl[s]=0;Z8>q{s}B8:g[q[i]]T2 Cl<0){lvl[e.to]=lvl[q[i]]+1;q.Zl e.to);}Zd lvl[t]>=0;}Zb dfs(Zc v,Zc t,Zb f Y0 v==t)Zd f;Za&i=it[v];i<Wo g[v]Yk;i++){E&e=g[v][i]Zp Cl==lvl[v]+1 Wn d=dfs(e.to,t,Y6 f,e.cap)Lm d>We){e.cap-=d;g[e.to][e.T1].cap+=d;Zd d;}}}Zd 0;}Zb Kx(Zc s,Zc t Wn f=0;Y3 bfs(s,t)){fill(it.Yl,it.Qi,0);Y3 Zb d=dfs(s,t,1e300))f+=d;}Zd f;}V1 sourceSide(Zc s){V1 H4(g Yk,0);Z8>q{s};H4[s]=1 B8:g[q[i]]T2 e.cap>We&&!H4[e.to]){H4[e.to]=1;q.Zl e.to);}Zd H4;}};J9>Be(Zh V1&inSet){Z8>Va(N,0);V6(inSet[v])Za Ts(inSet[u])Va[v]++;priority_queue<pair<Zb,Zc>>pq;V6(inSet[v]&&!Va[v])pq.push({Vq(v),-v});Z8>Tz;Y3!pq.Xp C1=-pq.top().Xs;pq.pop();Tz.Ks Yy w:Kw[v]T2 inSet[w]&&--Va[w]==0)pq.push({Vq(w),-w});}Zd Tz;}J9>sidneyOrder(Lo){V1 rem(N,1)Xb Ky=N;Z8>Tz;Y3 Ky>0&&Zv<Z0){Z8>avail;Tu){Yp ok=Ki Za Ts(rem[u]){ok=Zq Xg}if(ok)avail.Ks Wt zero=-1;Bt:avail)if(Jk==0){zero=v;Xg}if(zero>=0){Tz.Zl zero);rem[zero]=0;Ky--;Zf}Zc bestV=avail[0]Yy v:avail)if(Vq(v)>Vq(bestV))bestV=v;V1 A(N,0);A[bestV]=1;Zb Kz=Vq(bestV),Vf=1;Tu)Vf+=Vz+Kz*Jk Yy iter=0;iter<40;iter Jh s=N,t=N+1;Dinic d(N+2)Vj Wm=0;Tu Wn w=Vz-Kz*Jk Zp w>0){d.add(s,v,w);Wm+=w;}Vi w<0)d.add(v,t,-w)Yy Ts(rem[u])d.add(v,u,1e300);}Zb f=d.Kx(s,t)Zp Wm-f<=1e-9*Vf)Xg V1 Xy=d.sourceSide(s),C(N,0)Vj sp=0,so=By cnt=0;Tu&&Xy[v]){C[v]=1;sp+=Vz;so+=Jk;cnt++Cf!cnt||so<=0)Xg Zb nl=sp/so;if(nl<=Kz*(1+We))Xg Kz=nl;A=C;}Z8>part=Be(A)Yy v:part){Tz.Ks;rem[v]=0;Ky--;}X7 Ky>0)Bt:Be(rem))Tz.Ks;Zd Tz;Cd jointSeeds(Ci>&Q2,X5,Lo){Zg<ll>extra(N*N),initial(N);Ym++u)Wv){ll inversion=Xi 0LL,Jk*T7[u]-O[u]*Vz);extra[u*N+v]=inversion;initial[v]+=inversion;}Vh prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zi Zb Z1:prices Y0 Zv>Z0)Xg Z4 Cr=initial;Z4 Xl=Vm Xe,W0 wEdge(C9/L6-Z1*Zb(Cr[v])/B+0.04*Qb/N;};Z4 picked=Vm u){Wv)Cr[v]-=extra[u*N+v];};Z4 Wf=L5(Xl,picked)Zp X0(Wf))Q2.Zl{"joint",Lq(Wf)});}}J9>assignment(Zh Bx>&w,Zc n,Zb sign){Vh INF=Z9;Bx>u(n+1,0),v(n+1,0),minv(n+1);Z8>p(n+1,0),way(n+1,0);V1 used(n+1)Yy i=1;i<=n;i++){p[0]=i;Zc j0=0;fill(minv.Yl,minv.Qi,INF);fill(used.Yl,used.Qi,0);do{used[j0]=1;Zc i0=p[j0],j1=Tn Vu=INF;Vh*Qo=&w[Zx)(i0-1)*n]Yy j=1;j<=n;j++T2!used[j]Wn Jl=sign*Qo[j-1]-u[i0]-v[j]Zp Jl<Tq){Tq=Jl;way[j]=j0;X7 Tq<Vu){Vu=Tq;j1=j;}}Xq<=n;j++T2 used[j]){u[p[j]]+=Vu;v[j]-=Vu Lr Tq-=Vu;j0=j1;}Y3 p[j0]!=0);do{Zc j1=way[j0];p[j0]=p[j1];j0=j1;}Y3 j0);}Zd p;}J9>cycleCoverPath(Zb&Qp Yb n=N+1;Vh FORBID=-1e7;Bx>w(Zx)n*n,FORBID)V7 a++)Za Ho<N;b++Y0!Bb(Wb)Zf w[Zx)a*n+b]=wEdge(Wb;}Ya v++Y0 Ud==0)w[Zx)N*n+v]=C5(Vw==Hz)w[Zx)v*n+N]=0;}Z4 p=assignment(w,n,-1);Z8>nxt(n)Yy j=1;j<=n;j++)nxt[p[j]-1]=j-1;Qp Ql Ub<n;a++)Qp+=Tv[a]];Z8>cyc(n,-1);Z4 label=[&](){fill(cyc.Yl,cyc.Qi,-1)Xb c Ql s=0;s<n;s++T2 cyc[s]<0 Yb x=s;Y3 cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;}Zd c;}Xb ncyc=label();Y3 ncyc>1 Wn Zz=-Z9;Zc ba=-1,bb=-1;Za Ub<n;
a++Wn wa=Tv[a]]Yy b=a+1;b<n;b++T2 cyc[a]!=cyc[b]Wn g=Tv[b]]+w[Zx)b*n+nxt[a]]-wa-w[Zx)b*n+nxt[b]]Zp g>Zz){Zz=g;ba=a;bb=b;}}}Qf(nxt[ba],nxt[bb]);ncyc=label();}Z8>path;Za x=nxt[N];x!=N;x=nxt[x])path.Zl x);Zd path;}Yr Zo{Z8>p,Wm;Zg<ll>PO,PP;ll Y7=0,Gi=0,Ei=Tn G=0,E=0,invQG=Ug;Ys H0{G=(Hw;invQG=(T8+G>=Ug)?(Ug/(T8+G)):2.0;}Ys Wa Qt&perm){p=perm;Wm.Ww,0);PO.Ww+1,0);PP.Ww+1,0);W4(0,Hz);Y7=Us;fullGEi(p,Gi,Ei);H0;}Ys W4(Zc a,Zc c){Y1=a;k<=c;k++){Wm[Hi]=k;PO[Wz=PO[k]+O[Hi];PP[Wz=PP[k]+T7[Hi];}}Zb F()Kc Tm)-Ce)Y7*Xj-0.002*E Wt at(Bu)Kc(k<0||k>=N)?-1:Hi;}C6 Um{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z6 Ys deltaBlock(Yu,Um&m Xf=V5;Zc pa=Vv(a-1),x1=Z3[a],xb=Z3[b-1],y1=Z3[b],yc=Z3[c],nc=Vv(c+1);Zj o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc);Kb)+(n2&M)+(n3&M))-Cn&M));m.Hv)Ly);ll OA=W2,PA=Qd,OB=Yz[c+1]C2[b],PB=Y8[c+1]-Y8[b];H7=OB*PA-OA*PB;}Wk Xm(Ld-b+C7(lenA<=lenB){Wl)Za y:Kw[Xu]Yb q=Yi[y]Zp q>=b&&q<=c)Yc}}Y4{Y1=b;k<=c;k++)Za x:V2[Xu]Yb q=Yi[x]Zp q>=a&&q<b)Yc}}Yq}Wk feasibleBlock(Ld-b+1;Wl)if(k+lenB>hi[Xu])Yc Y1=b;k<=c;k++T2 k-lenA<lo[Xu])Yc Zd Xm(Uq;}Z6 Ys applyBlock(Yg Yb*p=Jx+V9,x=Tw<y){Qn(t,p,Y9*x)Qu,T4;Qn(p+y,B9+y,p,Y9*x);Qn(p,t,Y9*y);}T5}Z6 Ys deltaSwap(Yu,Um&m Ht;Zc J1],a=Vv(p1-1),b=Z3[p1+1],c=Z3[p2-1],d=Vv(p2+1);Zj o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d);Kb)+(n2&M)+(n3&M)+(n4&M))-Cn&M)+(o4&M));m.Hv+(n4 Vp)Ly+(o4 Vp);ll OM=Yz[p2]C2[p1+1],PM=Y8[p2]-Y8[p1+1];H7=(O[y]-O[x])*PM+O[y]*T7[x]+OM*T7[x]-O[x]*T7[y]-OM*T7[y];}Wk K0(Ka Ht,J1]Yy z:Kw[x]Yb q=Yi[z]Zp q>p1&&q<=p2)Yc}Za z:V2[y]Yb q=Yi[z]Zp q>=p1&&q<p2)Yc}Yq}Wk L7(Ka Ht,J1]Zp hi[x]<p2||lo[y]>p1)Yc Zd K0(Uq;}Z6 Ys applySwap(Yg){Qf(Z3[V9],Z3[V5]);T5}Z6 Zc pickDist(X5 Y0 N<=1)Zd 1;Zt r=X8;Zj hi32=Kr(r Wu,lo32=Kr r;Zc lim=(lo32<3435973837u)?Y6 Hz,12):(Hz);Zd 1+Wo(((Zt)hi32*Kr lim)Wu;}Ze Zg<Z8>>X3;J9>Cs,J3;Vd Cc Z2,L8 Z2,Xa Bv,Q3,bPrice,L9;Vg Wq;Vd tax Bv,toll;Ze ll prof Bv;Vg lowP Z2,highP Z2;Yd slotPrices(){Yf Yb l=0,n=0;ll a Z2;V6(u!=v Y0 isAnc(Kd||Vw<=Hj)++l;Vi!isAnc(v,u)&&Ud<Qx)a[n++]=Jk*T7[u]-O[u]*Vz;}sort(a,a+n);ll*p=prof[u];p[l]=0;Yj<n;++k)p[l+Wz=p[l+k]+a[k]Xb x=lowP[u]=Xi l,Hj),y=highP[u]=Y6 l+n,Qx);ll Q4=*min_element(p+x,p+y+1)Yy k=x;k<=y;k++)Hi-=Q4;}Ye Ya v Jh l=Xi lowP[u],lowP[v]-1),r=Y6 highP[u],highP[v]-1)Zp l>r){Tp=1e5;Zf}Z4 f=Vm k){Zd prof[u][k]+prof[v][Wz;};Y3 l<r Yb m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Y4 r=m;}Tp=Xj*f(l);}Cd K1(Zb t){Q3=.72;bPrice=.55;L9=.48;Wq=4;Ym++u)Wv)Xa[Wp=Bb(Kd?sv(Kd*t-Jj(Kd-toll*Tp:-1e9;Za Jo=0;Jo<Wq;Ck,Xs=Zz;Xq<N;++j Wn q=Jo%2?Xa[j][i]-Cc[j]:Xa[W1-L8[j]Zp q>Zz)Xs=Zz,Zz=q;Vi q>Xs)Xs=q;X7 Xs<-10)Xs=Zz<-10?0:Zz;Zb&x=Jo%2?L8[i]:Cc[i];x=.55*x+.45*(bPrice*Xs+(1-bPrice)*Zz);}}Cd alternatives(Yu){Za Jo=0;Jo<2;Ck;Xq<N;++j Y0 Yi[Jo%2?i:j]==1+Yi[Jo%2?j:i]Uc q=Jo%2?Xa[j][i]-Cc[j]:Xa[W1-L8[j];Zz=Xi q,Zz)Cf Zz<-10 Uc&x=Jo%2?L8[i]:Cc[i];x=(x+Zz)*.5;}}Cd Uv{X3.Ww,{})V7++a H8&Qo=X3[a]Yy Ho<N;++b)if(Bb(Wb)Qo.Zl b)Xb Yt=Y6 24,Zc(Qo Yk));partial_sort(Qo.Yl,Qo.Yl+Yt,Qo.Qi,Vm x,Zc y){Zd Xa[a][x]-Q3*L8[x]>Xa[a][y]-Q3*L8[y];});Qo.U1(Yt);}Cs.assign(Zx)N*24,0);J3.Ww,0)V7++a){J3[a]=Wo X3[a]Yk;Bf(X3[a].Yl,X3[a].Qi,Cs.Yl+Zx)a*24);}}Yr LinkHistory{Zc Yo Z2[16];Zu char Ct Z2[16][16],options Z2[16];Ys Bz{Vk)Xq<Yt;j Jh n=0;Yj<Yt;k++T2 Yo[i][k]>=0&&Yo[i][k]!=Yo[W1)Ct[W1[n++]=k;options[W1=n;}}Zc alternative(Zc i,Zc j,Zu Cu Yb n=options[W1;Zd n?Ct[W1[(Cu*n)>>8]:j Wt Yt=0,slot=0;Ys save(Yu){Uz)Yo[Ua]][slot]=Vv(Ls);slot
=(slot+1)&15;Yt=Y6 Yt+1,16);Bz;}};Ze LinkHistory Y2;Vg Uh Z2,U2 Z2;Vg Bg Z2,active Z2,na;Vg rare,activeP;Vd conf,Q5;Yd updateCoalitions(B0 Y0 N<4)Zd;Vd ev Z2,tmp Z2;Z7+1<N;++i Yb a=Ua],b=Ua+1];ev[i]=Hp Ur(Wb Xb freq=0;Xq<Qj;j++)freq+=Y2.Yo[a][j]==b;Bg[a]=freq;ev[i]+=conf*(K2+40*Z5)*freq/16.;tmp[i]=ev[i];}na=0;Bg[Z3.Hd]=0;Xq<N;j++T2 Bg[j]<rare)active[na++]=j;Zc qidx=((Hz)*58)/100;J4(tmp,tmp+qidx,tmp+(Hz))Vj thr=tmp[qidx]Xb Xv=0;Uz Y0 Ls==N||ev[i]<thr||i-Xv+1>=16||!Zs(16)){Y1=Xv;k<=i;++k){Uh[Xu]=i-k+1;U2[Xu]=k-Xv+1;}Xv=Ls;}}}Vg BADA Z2,Qq=0;Vd BESTV Z2;Yd refreshBad(Yu){Ze pair<Zb,Zc>Wg Z2;Zc n=0;Yj+1<Hk Yb a=Xu,b=Z3[Wz Vj v=Hp Ur(Wb;Wg[n++]={v-Xi v,B1)-L9*L8[b],a};}Qq=Xi 1,Y6 n,N/10));J4(Wg,Wg+Qq-1,Wg+n);Z7<Qq;++i)BADA[i]=Wg[i].Xs;}Jf propose(B0,Um&m,Zu Zr=0){Zt r0=X8;Zj b0=Kr(r0 Wu,b1=Kr r0;if(N>=5&&b0<(Zr?3650722201u:2018634629u)Yb x=Wo(((Zt)b1*Kr N)Wu,y;{V8 xb=Yi[BADA[((b1 Hy)*Kr Qq)Hy]],msk=-Wo((Qq!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}V8 px=Z3[x];Zh Zj cs=Y6 Zr?Zr:24u,Kr J3[px]);Zt r1=X8 Xb prefDir=C5(Zr Ch&&(r1 Wu<1073741824u C1=Y2.Yo[px][Zs(Qj)La y=V0;}Vi!cs||Kr(r1 Wu<687194767u)y=Wo(((Zt)Kr r1*Kr N)Wu;Y4{Zj k1=1u+Kr(((Zt)Kr r1*cs)Wu Xb entry=Cs[Zx)px*24+Zs(Wo k1)];y=Yi[entry&0xFFFF];prefDir=entry Hy;X7 Kk Zt r2=X8 Xb glim=(Zr||Kr(r2 Wu<2576980378u)?Y6 6,N):N;Zc Jp=1+Wo(((Zt)Kr r2*Kr glim)Wu;Zh Yp lt=x<y;Yp sd=(r2&1ULL)!=C5(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zp Zr&&((r2>>42)&7ULL)<3ULL Yb clen=sd?Uh[Z3[y]]:U2[px];Jp=clen Wt a1=sd?x+1:C3,x-Jp+1),b1p=sd?y:x+1,c1=sd?Y6 Hz,y+Jp-1):y-1;Zc b2=sd?Y6 x,y+Jp):Xi y+1,x-Jp+1);Xt=0;V9=lt?a1:y;Jm=lt?b1p:b2;V5=lt?c1:x;Qk;Yq}if(N>=3&&b1<1073741824u Yb p1=Zs(N),d=1+pickDist(X9),p2=p1+d;if(p2>=N)Yc Xt=1;V9=p1;V5=p2;Jm=-1;deltaSwap(Uq;Yq}Zj rl=Kr(X8 Wu Xb U0=1+(rl>=2362232013u)+(rl>=3435973837u)Zp rl>=3951369912u)U0=4+Zs(5)Xb d=pickDist(X9),i=Zs(N);Zh Yp fw=(X8&1ULL)!=0;Xt=0;V9=fw?i:i-d;Jm=fw?i+U0:i;V5=fw?i+U0+d-1:i+U0-C7(V9<0||Jm<=V9||V5<Jm||V5>=N)Yc Qk;Yq}Wk four(B0,Um&m,Zc Yx,Zc Cv){Zt r=X8 Xb x=Zs(N),y Zp(r&7)<2&&Qq)x=Yi[BADA[Zs(Qq)]]Xb u=Z3[x]Zp(r&24)&&J3[u])y=Yi[Cs[24*u+Zs(1+Zs(Y6 12,J3[u])))]Vx];Vi(r&32)Ch Yb Qw[Zs(Qj)La y=V0 Lr y=Zs(N)Zp Kk Zc a=Y6 x+1,y),c=Xi x+1,y)Xb p=1+Zs(Yx),q=1+Zs(Yx)Zp(r&192)==0)p=Uh[Z3[y]],q=U2[u]Zp((r>>12)&15)<(Zu)Cv)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q Lr b=a+p,d=c+q;if(a<0||b>=c||d>N)Ca=d-1;m.j=c;Z4 cross=Lw Yb x=Vv(i-1),y=Vv(j-1),v=Vv(i),w=Vv(j);Zj l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);m.Co+(h Vp);};cross(a,c);cross(b,d);H7=(Yz[d]C2[b])*(Y8[c]-Y8[a])-(Y8[d]-Y8[b])*(Yz[c]C2[a]);Yq}Wk fourPrec(Zh J2;Wl)Bt:Kw[Xu]T2 V0>=b&&V0<d)Yc Y1=c;k<d;k++)Bt:V2[Xu]T2 V0>=b&&V0<c)Yc Yq}Wk fourFeas(Zh J2;Wl)if(k+d-b>hi[Xu])Yc Y1=c;k<d;k++T2 k+a-c<lo[Xu])Yc Zc step=d-c-(b-a)Zp step)Y1=b;k<c;k++T2 k+step<lo[Xu]||k+step>hi[Xu])Yc Zd fourPrec(Uq;Cd fourApply(J2;Zc temp Z2;Z4 p=Jx;Bf(p+a,p+b,temp);Bf(p+c,p+d,Hs)Qu+a+(d-c),p+b,(c-b)*Y9);Bf(temp,Hs,p+d-(b-a));Bf(Hs,Hs+(d-c),p+a);s.W4(a,d-1);}Wk Q6(Ka){Zd Xt==2?fourFeas(Uq:Xt==0?feasibleBlock(Uq:L7(Uq;}Z6 Ys applyMove(Yg Y0 Xt==2)fourApply(Uq;Vi Xt==0)applyBlock(Uq;Y4 applySwap(Uq;s.W3;}Ln deltaF(Ka,Zc phase,Zb Z1=Ug Y0 phase==0)Zd-Ce)H7*Xj;Vh v=dlogqFast(s.G,Z5,Ce)m.dGi*0.001)-Z1*Ce)H7*Xj-Ce)m.dEi*2e-6;Zd(Hf+H7>B&&H7>0)?-Z9:v;}Vd Cw(B0,Zc phase Wn sum=By cnt Ql it=0;it<4000&&cnt<600;it++){Hu,phase)Zp d<0&&isfinite(d)){sum+=-d;cnt++;}}Zd cnt?(sum/cnt)/0.9:1e-6;}Ze Zo K3;Vd U3=-Z9;Jf Q7;Yd Yn(Yu Y0 Q7)Zd;if(Hf>B)Zd;Zb f=s.
F(Lm f>U3){U3=f;K3=s;}Cd budgetPhase(Zk,X5,Lo){Zo Bh=s;Zb T0=Cw(s,X9,0),T=T0,Ut=Ug/T,Xv=Zv Zi long it=0;Hf>B;it++Y0(it&255)==0 Wn t=Zv Lz/Xi 1e-9,Z0-Xv);T=T0*pow(1e-4,Vb);Ut=Ug/T;}Hu,0)Zp d<0&&Qb>=fastAccept(d*Ut)Tr!Q6(Uq)Zf Vn Zp Hf<Bh.Y7)Bh=s;}s=Lq(Bh);}Yr Zn{Ze V3 Vr=1000000;Yp U4=Zq Zc X1=0,Yw Z2={},D Z2,Vs Z2;alignas(32)X2 LOK[528],HIK[528],Xa[528];Ys adjust(Yu){Yj<Hk Yb&w=Vs[Xu];w=V4 w+(D[k]?2:-1),4,20);}Wa s);Yj<Hk)Yw[Wz=Yw[k]+D[k];X1=Yw[N];}Vg Y5(Zc v,Bu){Zd Xi{0,Ud-k,k-Vw});}Ys refresh(Yu,Bu C1=Xu;LOK[k]=Ud-k;HIK[k]=k-Vw;Xa[k]=Vs[v];D[k]=Xa[k]*Y5(v,k);}Ys Wa Yu){Yj<Hk)Lt,k)Wt Un(Zh Um&m)Kc X1?Yw[To]-Yw[V9]:0;}He Reject>Yp run(Zc Q8,Zc to,Zc sh,Zc&Xz,Reject&U5)Zh{Za j0=Q8;j0<=to;j0+=16 Yb mx=0,sum=C5(j0+15<=to){Za j=j0;j<j0+16;Cp;}}Y4{Za j=j0;j<=to;Cp;}X7 mx>8)Yc Xz+=sum;if(U5(Xz))Yc}Yq}He Reject>Zc Vu(Ka,Zc Ta,Reject U5)Zh{if(U4)Zd 0;V8 a=V9,b=Jm,c=V5;if(Xt==2 Yb j=m.j,d=c+1,z=-Ta Zp!run(a,b-1,d-b,z,U5)||!run(j,c,a-j,z,U5)||!run(b,j-1,d-j-b+a,z,U5))Zd Vr;Zd z;X7 Xt Yb Wd[c],u=Y5(x,c),v=Y5(y,a)Zp Xi Kd>8)Zd Vr;Zd Xa[a]*u+Xa[c]*v-D[a]-D[c]Wt Xz=-Ta;if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)Zd Vr Zp!run(a,b-1,c-b+1,Xz,U5)||!run(b,c,a-b,Xz,U5))Zd Vr;Zd Xz;}Ys Tb(Ka,Zc Xz Y0 U4)Zd;V8 was=X1;X1+=Xz;V8 a=V9,c=V5;if(Xt==1){Lt,a);Lt,c)Lr Y1=a;k<=c;++k)Lt,k)Zp X1){Y1=was?a:0;k<=(was?c:Hz);++k)Yw[Wz=Yw[k]+D[k]Zp was&&Xz)Y1=c+2;k<=N;k++)Yw[k]+=Xz;}}};Vd rent;Ze Vh blend=0.253,alive=1.29,valuePrice=1.16;Ze Vh drop=2.4;Yd rerank(Yu,Zc u Yb i=Kj,Yt=Tn r=1./(Ul)Vj Wg[24],Vf=0.002+100.0*Z5;Zc*Qo=Cs.data()+24*u;Bt:X3[u]Yb j=V0,p=Vv(j-1)Vj join=sv(Kd*Z5 Ur(Kd,lost=sv(p,v)*Z5 Ur(p,v)Xb dv=Wx(v,i+(i<j)),du=Wx(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yz[j]C2[Ls],pm=Y8[j]-Y8[Ls];dCv=Jk*pm-Vz*om;dCu=om*T7[u]-pm*O[u]Lr{ll om1=Yz[Ls]C2[j+1],pm1=Y8[Ls]-Y8[j+1],om2=Yz[i]C2[j],pm2=Y8[i]-Y8[j];dCv=om1*Vz-pm1*Jk;dCu=O[u]*pm2-T7[u]*om2;}Zb penV=Vf*Y6 0.5,0.06*dv)+V4 0.65*Zb(dCv)*Xj,-0.5*Vf,2.0*Vf)Vj penU=Vf*Y6 0.5,0.06*du)+V4 0.65*Zb(dCu)*Xj,-0.5*Vf,2.0*Vf)Xb entry=((penV<=penU?2:1)<<16)|v;Zb forgone=p<0?0:lost-Cc[p]Vj Xl=join-rent*Tp-L9*forgone-(1-L9)*L8[v]*Q3-Y6 penV,penU)-Vf*(0.25*abs(i-j)/N)Zp p>=0)Xl-=Q5*Vf*(Bg[p]/16.0)Zp v==X3[u].Xw())Xl+=.35*Vf;Zb z=join*r,reg=z-(L8[v]+Cc[u])*r,di=abs(Ls-j),fee=r*Tp Vj pu=dCu*(r*Xj),pv=dCv*(r*Xj)Vj Lh=V4 Y6 pu+.1*du,pv+.1*dv),-1.,3.)Vj Qg=.29*Y6 8.,.2*Y6 du,dv))-.74*Y6 1.,.2*du)-.54*Y6 1.,.2*dv)Vj Li=1.9*z+3.02*reg-1.16*Xi 0.,reg)-1.18*forgone*r-1.37*Y6 1.,fee);Li+=Qg-.4*Y6 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X3[u].Xw());Li-=alive*(p>=0?Bg[p]/16.:0.);Li-=valuePrice*(.39*V4 pu,-1.,3.)+.25*V4 pv,-1.,3.)-.24*V4 Y6 pu,pv),-1.,2.)+.71*Lh+.51*V4 Lh,0.,2.));Xl=(1.-blend)*Xl*(r*4.9)+blend*Li-drop*(Ls==j)Xb k=Yt++;Y3 k&&Wg[k-1]<Xl){Wg[k]=Wg[k-1];Qo[k]=Qo[k-1];--k;}Wg[k]=Xl;Qo[k]=entry;}}Vd initialExtraPrice(Yu Wn sum=T9;Wv)sum+=abs(Zb(Jk)*Y8[N]-Zb(Vz)*Yz[N])*Xj;Zd V4 0.003*N/(sum+0.1),0.45,4.0);}Vg tableQ Z2[32],slotsQ[25][32];Ze Zj Zm Bv;Yd fillQ(Zc u,Zu sh Yb cs=Y6 sh,(Zu)J3[u]);Z7<32;++i Yb h=slotsQ[cs][i];tableQ[u][i]=cs?Cs[u*24+h]:u;}Cd initQ(Zu sh){Z7<=N;i++)Zm[i][N]=Zm[N][i]=0;Y1=1;k<=24;++k Wn prob=0,g=By j Ql i=1;i<=k;++i)g+=Ug/i;Z7<k;++i){prob+=g/k;g-=Ug/(Ls);Y3 j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Ym++u){fillQ(u,sh);Wv)Zm[Wp=(sr(Kd&Ve+((sr(Kd Vp<<19);}}Vg oldP=2,GAP=6,coalP=3;Wk quick(B0,Um&m){Zt r=X8 Xb u=Ji Zt(Zj(r))*N)Wu Zp Zc(r>>Kf(r Hy Vx)*na)Hy];Vi(r&3)==0&&Qq)u=BADA[((r Hy Vx)*Qq)Hy]Xb id=0,x=Kj,e=tableQ[u][(r>>35)&31]Xb
v=e Vx;if(Ji r>>47)&7)<oldP Ch){id=((r>>56)*Qj)>>8;Qw[id]Zp v<0||Vv(x+1)==v){id=Y2.alternative(u,id,(r>>4)&255);Qw[id La}e=v Wt y=V0 Zp Kk Yp Va=x<y;Yp Xy=((e Hy)&&((r>>40)&3))?Yp(e Vp:Yp(r>>42&1)Xb Jp=1+Ji(r>>50 Vx)*GAP)>>14)Zp Ji r>>43)&7)<coalP)Jp=Xy?Uh[v]:U2[u];{if(Xy?(x+Zc(Va)<Ud-8||x+Zc(Va)>Vw+8):(y-Zc(Va)<Hj-8||y-Zc(Va)>Qx+8))Yc X7!(e Hy)&&oldP>Zc(r>>47&7)Ch Yb ref=id;Jp=C7(Xy){Y3 y+Jp<N&&Y2.Yo[Z3[y+Jp-1]][ref]==Z3[y+Jp])++Jp Lr{Y3 x>=Jp&&Y2.Yo[Z3[x-Jp]][ref]==Z3[x+1-Jp])++Jp;}}Zc z=Xy?y+Jp:x+1-Jp;Zc a=V9=Va?Y6 x+1,C3,z)):y;Zc b=Jm=Va?(Xy?y:x+1):Y6 x,Xi y+1,z))Xb c=Va?Xi y,Y6 N,z)):x+1;V5=c-1;Zc i=a?Z3[a-1]:N,j=Z3[b-1],k=Z3[c-1],A=Z3[a],D=Z3[b],C=c==N?N:Z3[c];Zj g=Zm[i][D]+Zm[j][C]+Zm[k][A],h=Zm[i][A]+Zm[j][D]+Zm[k][C];m.dGi=Zc(g&X4-Zc(h&X4;m.dEi=Zc(g Kt-Zc(h Kt;H7=(Yz[c]C2[b])*(Qd)-(Y8[c]-Y8[b])*(W2);Yq}Vg crossed Z2[6],xc Z2,scan;Vd term,Jq;Ze X2 Lj Bv;Z6 Zc Bi(Yu,Zc a,Zc c Jg=Z3[a-1],v=Z3[c-1],Wd[c];Zd Lj[u][y]+Lj[v][x]-Lj[u][x]-Lj[v][y];Cd pairCuts(Yu,Zc u Yb a=Kj+1,n=0,k[6]Zp a<N)Za z=0;z<J3[u];z Jh b=Yi[Cs[24*u+z]Vx]Xb d=abs(b-a)Zp!b||d<2 Xc v=Z3[b-1],Wd[b]Xb A=Wx(x,b)+Wx(y,a)Xb B=Wx(u,b-1)+Wx(v,a-1)Xb g=Bi(s,Wb-Zc(term*28000*Ce(d)/N+.16*Y6 9,Y6 A,B)))Lm n>=6&&g<=k[5]Xc t=Y6 n,5);Y3 t&&k[t-1]<g)k[t]=k[t-1],Hl[t]=Hl[t-1],--t;k[t]=g;Hl[t]=y;n=Y6 6,n+1);}xc[u]=n;}Wk braid(Lb,Zc Yx,Zc Cv Jg=X6(N),x=Kj+1 Zp!xc[u]||x>=N)Yc Zc y=Yi[Hl[X6(1+X6(xc[u]))]]Zp x>y)Qf(x,y)Zp!x||x+1>=y)Yc Zc a=0,b=0,c=0,d=Tn Zz=-1e99;Xq<scan;j++){Zt w=Qy Xb i=1+Ji(w Wu*Yx)Wu Xb k=(w&15)<(Zu)Cv?i:1+Ji(w>>8 Vx)*Yx)Hy)Xb A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zp!A||A<0||B>=C||D>=N Xc f=w&16?Bi(s,A,C):Bi(s,B,D);ll Y7=(Yz[D]C2[B])*(Y8[C]-Y8[A])-(Y8[D]-Y8[B])*(Yz[C]C2[A])Vj q=f-Y7*Jq;if(q>Zz)Zz=q,a=A,b=B,c=C,d=D,H7=Y7;X7!a)Ca=d-1;m.j=c;Z4 add=Lw Yb x=Ua-1],y=Z3[j-1],v=Ua],w=Z3[j];Zj l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);m.Co+(h Vp);};add(a,c);add(b,d);Yq}Vd coins[4096];Vg multiK,nShift;Wk fan(Lb,Zb Ut,Zb Z1,Zb slack,Zb&Wh){Zt a=Qy,b=Qy Xb u=Ji Zt(Zj(a))*N)Wu Zp Zc(a>>Kf(a Hy Vx)*na)Hy];Vi!(a&3)&&Qq)u=BADA[((a Hy Vx)*Qq)Hy]Xb i=Kj+1,e=tableQ[u][a>>35&31],v=e Vx;if(Zc(a>>46&7)<oldP Ch){Qw[(a>>56)*Qj>>8 La e=v Wt j=V0 Zp i==j||i-1==j)Yc Yp Xy=e Hy&&(a>>40&3)?Yp(e Vp:Yp(a>>42&1)Zp Xy?Wx(v,i-(i>j))>8:Wx(u,j-(i<=j))>8)Yc Zc x=i==N?N:Ua],y=!j?N:Z3[j-1];ll q=Yz[j]C2[i],p=Y8[j]-Y8[i]Vj P=Xj*Z1*p,Q=Xj*Z1*q;Zc Jp=Zc(a>>43&7)<coalP?(Xy?Uh[v]:U2[u]):1+Ji(a>>50)*nShift)>>14)Xb mn=i<j?(Xy?j+1:0):j+1,mx=i<j?(Xy?N:i-1):i-C7(mn>mx)Yc Bu=Xy?Y6 mx,j+Jp):Xi mn,i-Jp);Zj l=Zm[Wp,h=Zm[u][x]+Zm[y][v];Vh Vf=Z5*K2;Zb th=1/Ut,Zz=By kept=-1;Hr<multiK;t Jh w=k+(Xy?t:-t)Zp w>mx||w<mn)w=Xy?mn+t-1:mx-t+C7(w<mn||w>mx)Xg Zc o=w?Z3[w-1]:N,d=w<N?Z3[w]:N;Zj ge=l+Zm[y][d]+Zm[o][x],Ta=h+Zm[o][d]Xb dg=Zc(ge&X4-Zc(Ta&X4,dr=Zc(ge Kt-Zc(Ta Kt Vj Jr=coins[b&4095]*th;Zb z=slack+dg*Vf-dr*2e-6-(Yz[w]C2 H1*P+(Y8[w]-Y8 H1*Q+Jr;if(z>Zz){Zz=z;Wh=Jr;kept=w;m.dGi=dg;m.dEi=dr;Xg}b>>=12;X7 kept<0)Yc k=kept;V9=Y6{i,j,k});V5=Xi{i,j,k})-1;Jm=i+j+k-V9-V5-1;H7=(Yz[k]C2 H1*p-(Y8[k]-Y8 H1*q;Yq}Vg maxBlock,extendC;Jf lift(Yg,Zn&w,Zb Jr,Uk,RNG&r Xf=To;Yp Xx=b-a<c-b;if(Y6 b-a,c-b)>4||c-a<3)Yc Zt keep[8]={};Z4&Qo=Xx?L3:L2;Z4 add=Vm v H8*p=&Qo[Lf*v]Yy z=0;z<Lf;z++)keep[z]|=p[z];}Xb l=Xx?b:a,h=Xx?c:b;Y1=Xx?a:b;k<(Xx?b:c);k++)add(Xu)Xb p Z2,t Z2,n=0,f=0;Yp spread=extendC&&X6(16)<extendC;Zc Q9=-1;Za d=0;d<h-l;d Jh k=Xx?l+d:h-d-1,x=Xu;Yp force=keep[x>>6]>>(x&63)&1 Zp!force&&spread&&k==Q9){force=Ki add(x)Cf force Y0 n>=maxBlock)Yc
t[n++]=x;if(spread&&((Xx?Uh[x]:U2[x])>1))Q9=k+(Xx?1:-1)Lr p[a+f++]=x;X7!n||!f)Yc if(Xx){Bf(Lu+a,Lu+b,p+a+f);Bf(t,t+n,p+c-n)Lr{Tc(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Bf(Lu+b,Lu+c,p+a+n)Wt dg=0,de=0,Vu=-w.Un(m),u=Vv(a-1),v=u;ll po=Yz[a],dc Ql i=a;i<=c;i Jh x=i==c?Vv(c):p[i],y=Vv(i);Zj j=sr(u,x),k=sr(v,y);dg+=Zc(j&Ve-Zc(k&Ve;de+=Zc(j Vp-Zc(k Vp;u=x;v=y;if(i==c)Xg Zc d=Wx(x,i)Zp d>8)Yc Vu+=d*w.Vs[x];dc+=(po-Yz[Yi[x]])*T7[x];po+=O[x]Cf Hf+dc>B||dg*K2*Z5-de*2e-6-Z1*dc*Xj+Jr<=Zw*Vu)Yc Bf(p+a,p+c,Lu+a);s.W4(a,c-1);Hf+=dc;s.Gi+=dg;s.Ei+=de;s.H0;w.Tb(s,m,Vu);Yq}Vd Bj[65536],therm,baseNoise;Vg lenG,keepG;Jf heatBath(Lb,Zb Ut,Uk,Zb&Wh Yb a=(Qq&&X6(4)==0)?(Cm%N:X6(N)Xb U0=Y6 N-a,X6(16)<keepG?Uh[Z3[a]]:1+X6(lenG))Xb b=a+U0,Wd[b-1],lo0=0,hi0=N-U0;Za i=a;i<b;i++Jg=Ua];lo0=Xi lo0,Hj-i+a);hi0=Y6 hi0,Qx-i+a)Yy v:V2[u]T2 V0<a)lo0=Xi lo0,V0+1)Yy Uy)if(V0>=b)hi0=Y6 hi0,V0-U0)Cf lo0>hi0)Yc Zc l=Vv(a-1),h=Vv(b);Z4 Xl=Lw){Zj z=sr(i,j);Zd Zc(z&Ve*Z5*K2-Zc(z Vp*2.e-6;}Vj Q3=Z1*Xj*(Qd),beta0=Z1*Xj*(W2)Vj c0=Xl(l,x)+Xl(y,h)-Xl(l,h)-Q3*Yz[a]+beta0*Y8[a];Zu Vo=Qy Vx;Zb T=therm/Ut,ss=By Wm=-1;Zb Zz=c0+T*baseNoise*Bj[Qy Vx]-Y6 2.e-3,Zw*8)Yy k=lo0;k<=hi0+U0;k++Y0(k>=a&&k<=b)||(k<a?k:k-U0)<lo0||(k<a?k:k-U0)>hi0 Xc i=Vv(k-1),j=Vv(k)Vj z=Xl(i,x)+Xl(y,j)-Xl(i,j)-Q3*Yz[k]+beta0*Y8[k]Vj nx=Bj[(Vo+k)Vx]*T;if(z+nx>Zz)Zz=z+nx,Wm=k,ss=nx;X7 Wm<0)Yc V9=Y6 a,Wm);V5=Xi b,Wm)-1;Jm=Wm<a?a:b;Qk;Wh=Xi 0.,ss);Yq}Vg invK,invQ Z2[12],nr Z2;Yd Up{Ya v Jh n=Tn Qe[12];Ye{if(Xa[Wp<-1e6 Uc x=Xa[Wp-Q3*Cc[u]Xb t=Y6 11,n)Zp n==12&&x<=Qe[11])Zf Y3 t&&x>Qe[t-1])Qe[t]=Qe[t-1],invQ[v][t]=invQ[v][t-1],t--;Qe[t]=x;invQ[v][t]=u;n=Y6 12,n+1);}nr[v]=n;}}Vg layers;Vd Td,Lk,recovery;Vd weightR,limitR,pruneR,H5;Ze array<ll,3>oldKey[24];Vg W5;Vg tick,Bk;Vd caution;Vg dead Bv;Vg nextK,stepK;Z6 Ys turn(Ku,Zh Um&m,Zc Xz Y0 w.U4){Vn;Zd Wt*p=Jx+V9,x=Tw<y){Qn(t,p,Y9*x)Qu,T4;Qn(p+y,B9+y,p,Y9*x);Qn(p,t,Y9*y)Wt was=w.X1;w.X1+=Xz;Zc Xv=was?H9[V9]:0;ll o=Yz[V9],r=Y8[V9]Yy k=V9;k<=V5;k Jh v=Xu;Z4&z=data0[v];V0=k;Yz[Wz=o+=z.o;Y8[Wz=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Xa[k]=w.Vs[v];w.D[k]=b*C3,Xi l,h));H9[Wz=Xv+=w.D[k]Cf w.X1 Y0!was)fill(H9+1,H9+V9+1,0)Zp!was)fill(H9+V5+2,H9+N+1,Xv);Vi Xz)Y1=V5+2;k<=N;k++)H9[k]+=Xz;}s.W3;}Jf Te;Jf Ll(Ku,Zh Um&m,Zb room,Uk,Zc Wq Y0 Wq==W5)Te=Zq Zc Ta=w.Un(m);oldKey[Wq]={Hf,s.Gi,s.Ei};Z4 no=[]Wo{Yc}Xb v=w.Vu(s,m,Ta,no)Zp v==w.Vr)Yc turn(s,w,m,v);room-=v*Zw;Zc cuts[3]={V9,V9+To-Jm,To}Xb g=-1;Zb low=1e5;Y1:cuts)if(k&&k<N Yb x=Z3[k-1],y=Xu Lc Vj z=B4-.002*((e Kt*K2)-Cc[x]-L8[y]Zp z<low)g=k,low=z;X7 g>0 Jg=Z3[g-1],v=Z3[g]Xb limit=Y6 J3[u],stepK)Xb n=Y6 invK,nr[v])Vj Zz=Wq?-Lk:0.,remain=Tn Bl=Wq?-Lk-limitR*H5:0.;Zb ceiling=Wq?pruneR*H5:0.;Um more,Cx;Zc arg1=N,arg2=N;Zh Yp branch=Wq&&!Te;Zb Xs=Zz,credit=0.;Zc Js=limit+n;Zc trials=Js?nextK:By z0=0,U0=1;Zc a0=Z3[g-1],b0=Z3[g];Zj Ta=Zm[a0][b0]Yy t=0;t<trials;t+=2 Yb z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;Zc i=g,j=g;if(z<limit)j=Yi[Cs[u*24+z]Vx];Y4 i=Yi[invQ[v][z-limit]]+1;Zc Jp=U0 Zp++z0==Js)z0=0,++U0;if(i==j||i==j+1 Xc a=Y6 i,j),b=Xi i,j)Xb xi=i==g?a0:Ua-1],yi=i==g?b0:i==N?N:Ua],xj=j==g?a0:j?Z3[j-1]:N,yj=j==g?b0:Z3[j];Zj one=Zm[xi][yj],two=Ta+(i==g?Zm[xj][yj]:Zm[xi][yi]);ll po=Yz[i],pp=Y8[i],O2=Yz[j]-po,P2=Y8[j]-pp;Zc k0=i>j?Xi a+1,b-Jp):C3,a-Jp),k1=i>j?Y6 b-1,a+Jp):Y6 N,b+Jp)Yy Xy=0;Xy<2;Xy Jh k=Xy?k1:k0;if(k==a||k==b)Zf Um h;Zc L=h.a=Y6 a,k),D=Xi b,k),C=h.b=a+b+k-L-D;h.c=D-C7(L==V9&&D-1==V5&&C==cuts[1]Tr!w.U4&&(
w.HIK[L]+D-C>8||w.LOK[C]+C-L>8)Xc xk=k?Z3[k-1]:N,yk=k<N?Xu:N;Zj A=one+Zm[xj][yk]+Zm[xk][yi],Z=two+Zm[xk][yk];h.dGi=Zc(A&X4-Zc(Z&X4;h.dEi=Zc(A Kt-Zc(Z Kt;h.dC=(Yz[k]-po)*P2-(Y8[k]-pp)*O2;Zb rem=room+h.dGi*K2*Z5-Kn*h.dEi-h.dC*Z1*Xj;Zc d=w.Un(h)Zp rem+Zw*d<=Bl Xc p=w.Vu(s,h,d,Vm z){Zd rem<=Zw*z+Bl;}Lm p==w.Vr||rem<=Zw*p+Bl Uc Kg=room+deltaF(s,h,1,Z1)Vj K4=Kg-Zw*p;if(K4<=Bl)Zf array<ll,3>Wg{Hf+h.dC,s.Gi+h.dGi,s.Ei+h.dEi}Xb ix=Wq;Y3 ix<=W5&&oldKey[ix]!=Wg)ix++Zp ix<=W5 Tr K4>0 Y0!Xm(s,h))Zf turn(s,w,h,p);Yq}{Z4 weak=Vm x,Zc y Y0 x==N||y==N)Zd 0.;Zb q=Cc[x]+L8[y]Lc;Zd q-B4+.002*((e Kt*K2);}Vj opt=Xi{weak(xi,yj),weak(xj,yk),weak(xk,yi)});K4+=Y6 ceiling,weightR*opt)Zp K4<=H2 Xc x=Z3[L],y=Z3[D-1]Zp tick-dead[x][y]<Bk)K4-=caution*H5;if(K4<=H2||!Xm(s,h)Tr K4>Zz Y0 branch)Cx=more,Xs=Zz,credit=remain;Zz=K4;more=h;remain=Kg;arg1=x;arg2=y;}Vi h.a!=more.a||h.b!=more.b||h.c!=more.c){Cx=h;Xs=K4;credit=Kg;}Bl=Xi Bl,H2-ceiling);}}X7 more.b Y0 Ll(s,w,more,remain,Lv,Wq-1))Yq dead[arg1][arg2]=tick;if(Cx.b&&!Te){Te=Ki if(Ll(s,w,Cx,credit,Lv,Wq-1))Yq}}}Um inv;inv.a=V9;inv.c=V5;inv.b=cuts[1];inv.dC=-H7;inv.dGi=-m.dGi;inv.dEi=-m.dEi;turn(s,w,inv,-v);Yc}Yr Survival{Zc H4=0,n Z2,Xe Z2;Ys Tb(Yu){++H4 Qc Jg=Xu,v=Vv(k+1)Zp n[u]&&Xe[u]==v)n[u]++;Y4 n[u]=1,Xe[u]=v;}}Zb strength Yv Kc n[a]&&Xe[a]==b?Y6 1.,Zb(n[a])/Xi H4,1)):0.;}}U6;Yr Trellis{using U64=Zt;Ze V3 M=3841,H=8192,K=12288,J=4096;Yr Arc{J5 v,Q9;C6 Front{Zc tail,Yo;Zb score;C6 Set{U64 Wg;Zc head;ll U7;U64 sig;C6 Map{Set Wr[M+1]Xb Yt=By Qo[H]={};X2 Ws[4][J],Yo[4][M+1];Ys Wa){Yt=0;memset(Qo,0,sizeof(Qo));memset(Ws,0,sizeof Ws)Wt slot(U64 x){Zu g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Y3 Qo[g]&&Wr[Qo[g]].Wg!=x)g=(g+1)&(H-1);Zd g Wt add(U64 x,U64 sig=0 Yb&i=Qo[slot(x)]Zp!i){i=++Yt;Wr[i]={x,-1,0,sig}Yy Ho<4;b++H8&w=Ws[b][(sig>>(b*12))&(J-1)];Yo[b][i]=w;w=i;}}Zd i;}}tables[2];Front line[2][K];Arc choice Z2[K];X2 p[M]Z2;U64 Wg[512],Q0[M],tag Z2,K5[M]Xb n=By Bm=3840;Zb Xv=0.283,Yo=Xv;Trellis(){RNG r(93979)Yy z=0;z<512;z++){Wg[z]=(Qy&~511ull)|z;if(z<505)tag[z]=Qy&~(U64(J-1)<<((z&3)*12));}}Ys save(Yu,Zb Vb Y0 Vb<Yo||n>=Bm||n>=M-1)Zd;copy_n(Jx,N,p[n++]);Yo+=(.985-Xv)/Bm;}Ys solve(Zk,Zb Tf,Zc U8=0,Zb Z1=1.){copy_n(Jx,N,p[n])Xb r=n+1-U8;Uo(Q0,r,0);Uo(K5,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->Wa);x->Wr[x->add(0)].head=0;u[0]={N,-1,0}Vj Wi=Z5*K2;Zb Zz=We;Zc end=-1,idx=-1;Zb Wh=0;Z4 w=[&]Yv{Zj h=Zm[Lx;Zd(h&X4*Wi-(h Kt*Kn;}Xb by[M]Qc Y0!(k&3)&&Zv>Tf)Xg y->Wa)B2<r;j Jh v=p[j+U8][k];Q0[j]^=Wg[v];K5[j]^=tag[v];by[j]=y->add(Q0[j],K5[j])Wt q=By ref=Xu,Q5=k?Z3[k-1]:N;Wh+=w(Q5,ref)C2[k]*T7[ref]*Xj*Z1;Za h=1;h<=x->Yt;h++){Set&Q8=x->Wr[h]Zp Q8.head<0)Zf Za Ho<4;b++)Za t=y->Ws[b][(Q8.sig>>(12*b))&(J-1)];t;t=y->Yo[b][t]){U64 Xz=Q8.Wg^y->Wr[t].Wg;Zc z=Xz&511 Zp(z&3)!=b||z>=N||Xz!=Wg[z]||lo[z]>k||hi[z]<k Uc Kg=-1e30;Zc arg Ql i=Q8.head;i>=0;i=u[i].Yo Wn f=u[i].score+w(u[i].tail,z)Zp f>Kg)Kg=f,arg=i;}Kg-=Q8.U7*T7[z]*Xj*Z1;Set&to=y->Wr[t];to.U7=Q8.U7+O[z]Zp q>=K)Zf choice[k][q]={(J5)z,(J5)arg};v[q]={z,to.head,Kg};to.head=q;if(t==by[r-1]Yb Xe=k+1<N?Z3[Wz:N;Zb f=Kg-Wh+w(z,Xe)-w(ref,Xe)Zp f>Zz)Zz=f,end=k,idx=q;}++q;}X7!q)Xg Qf(Kd;Qf(x,y)Cf end<0)Zd;Z4 ans=Z3;Y1=end;k>=0;k--H8 a=choice[k][idx];idx=a.Q9;ans[k]=a.v;X7 X0(ans)&&scoreF(ans)>s.F()+We Y0 fullCost(ans)<=B)s.Wa ans),Yh Vi Z1<2.5&&Zv<Tf)solve(s,Tf,U8,Z1==1.?1.5:2.5);}}};Ze Trellis net;Yr Flow{Zt known Z2[8]={};X2 Q9 Z2={},Lh Z2={}Xb periods=Tn turn=1.,nov=1.,response=1.,switched
=-1.;Ys observe(Yu,Zb Xn Yb dif=0,add=0,dist=0 Qc Jg=Xu,v=k==Hz?N:Z3[Wz;Zt&Qo=known[u][v/64],h=W9(v&63);dif+=v!=Q9[u];add+=!(Qo&h);Qo|=h;dist+=Y6 12,abs(Lh[u]-k));Lh[u]=k;Q9[u]=v;X7++periods==1)Zd;Zb z=dif+.03*N;turn+=.2*Ce(dif)/N-turn);nov+=.2*(add/z-nov)Vj movement=V4 dist/(9.*z)-(1.23-.46*Xn),-.55,.55);response=exp(0.5625*movement)Vj detect=nov;if(switched<0&&Xn<Td&&Xn>=.18&&detect<0.07){switched=Xn;Td=Xn;}}}Kx;Yr Pivot{Zc mode=1,extent=12,outer=5;Zc every=2048,Cv=5;Zb heat=.35,Xv=.28;Yr Option{ll Y7;Zb Wg;Zc cut,K4,risk,Xz;C6 List{Option a[16]Xb n,edge;Ys put(Option q Yb j=n++;Y3 j&&a[j-1].Wg<q.Wg)a[j]=a[j-1],--j;a[j]=q;}C6 Pick{Um m;Zc mid=0,Xz=Tn Xl=0,Wg=0;};Vd jitter(Zb amp,Zu Cu,Zc u,W0 amp*Bj[((Cu^Zu(u*509+v))*0x9e3779b9u)Hy];}Yp choose(Yu,Zh Zn&w,Zc h,Uk,Zb Jr,Zb scatter,Zu Cu,Pick&ans){List Va[41],Xx[41]Xb sizes[2]={};Vh Wi=Z5*K2;Zh Yp clean=T8+s.G>=1.;V8 f=Z3[h-1],t=Z3[h];Zu Q4=Zm[f][t]Yy Xy=0;Xy<2;Xy Jh n=Xy?N-h:h;Z4 groups=Xy?Xx:Va;Za Ja=0;Ja<=Y6 n-1,extent);Ja Jh i=Xy?h+Ja:h-Ja;Zc u=Xy?Ua]:Ua-1]Zp Wx(u,h-1+Xy)>8||(!Ja&&mode==2))Zf Z4&q=groups[sizes[Xy]];q.n=0;q.edge=u Zp!Ja)q.put({0,0,h,0,0,0});Y4 Za U0=1;U0<=Y6 n-Ja,outer);U0 Jh c=Xy?i+U0:i-U0;Um m;V9=Xy?h:c;Jm=i;V5=(Xy?c:h)-1 Zp!Xm(Uq)Xg Zc Xz=w.Vu(s,m,w.Un(m),[]Wo{Yc}Lm Xz==w.Vr Xc p=c?Z3[c-1]:N,d=c<N?Z3[c]:N;Zu Ta=Zm[p][d]+Zm[Ua-1]][Ua]];Zu Li=Xy?Zm[p][t]+Zm[Ua-1]][d]:Zm[p][Ua]]+Zm[f][d]Xb g=Zc(Li&X4-Zc(Ta&X4,r=Zc(Li Kt-Zc(Ta Kt;ll money=(Yz[To]C2 H1*(Y8[i]-Y8[V9])-(Y8[To]-Y8 H1*(Yz[i]C2[V9]);q.put({money,g*Wi-r*Kn-money*Z1*Xj-Xz*Zw,c,g,r,Xz})Cf q.n)++sizes[Xy];}}Za Ub<sizes[0];a++)Za Ho<sizes[1];b++H8&x=Va[a];Z4&y=Xx[b]Xb u=x.edge,v=y.edge Zp(u==f&&v==t)||(mode==3&&u!=f&&v!=t))Zf Zu e=Zm[Wp Xb g=Zc(e&X4-Zc(Q4&X4,r=Zc(e Kt-Zc(Q4 Kt Vj Cy=g*Wi-r*Kn+Jr;Zb noise=jitter(scatter,Cu,Kd Vj Qz-1.e-12;Z7<x.n;i++H8&l=x.a[i]Zp clean&&l.Wg+y.a[0].Wg<cutoff)Xg Xq<y.n;j++H8&z=y.a[j]Zp clean&&l.Wg+z.Wg<cutoff)Xg Um m;V9=l.cut;V5=z.cut-1;Jm=Kj+1;m.j=V0;m.dGi=g+l.K4+z.K4;m.dEi=r+l.risk+z.risk;H7=l.Y7+z.Y7;Zc Xz=l.Xz+z.Xz;Zb d=Wc,1,Z1)-Zw*Xz;if(d+Jr<=0 Uc X1=d+Jr+noise;if(X1>ans.Wg)ans={m,h,Xz,d,X1},Qz-1.e-12;}}}Zd ans.mid!=0;Cd apply(Ku,Zh Pick&ans H8&m=ans.m;Zc h=ans.mid;Z4 b=Lu Zp Jm<h)rotate(b+V9,b+Jm,b+h)Zp m.j>h)rotate(b+h,b+m.j,b+To);T5 s.W3;w.Tb(s,m,ans.Xz);}Yp drive(Ku,RNG&r,Zb Ut,Uk Yb h=1+X6(Hz)Zp Qq&&X6(8)<Cv)h=Y6 Hz,Cm;Pick a;Zu Cu=Qy Zp!choose(s,w,h,Lv,coins[Cu&4095]/Ut,heat/Ut,Cu,a))Yc apply(s,w,a)Zp!w.X1)Yh Yq}};Yd refreshValues(Yu){Za Ub<N;++a){B1=-1e9;Za c:X3[a])B1=Xi B1,sv(a,c)*Z5 Ur(a,c)-L9*L8[c]);}Cd mirror(Ku,Zu Zr){Ba=!Ba;Qf(O,T7);Qf(V2,Kw);Qf(L2,L3);Tc(topo.Yl,topo.Qi);Vk Yb l=lo[i];lo[i]=Hz-hi[i];hi[i]=Hz-l;B6};Qf(Cc[i],L8 H1;xc[i]=0;Xq<i;j++){Qf(SR[i*N+j],SR[j*N+i]);Qf(Lj[W1,Lj[j]H1;Qf(tax[W1,tax[j]H1;Qf(Xa[W1,Xa[j]H1;Qf(dead[W1,dead[j]H1;}}Hr<Qj;t Jh a Z2;Uo(a,N,-1);Yf Yb Qw[t]Zp v>=0)a[v]=u;}Ye Y2.Yo[u][t]=a[u];}Y2.Bz;Z4 flip=[&](Zo&x){Tc(x.p.Yl,x.p.Qi);x.W4(0,Hz);};Qf(Uh,U2)Zp U6.H4){Survival tmp{};tmp.H4=U6.H4;Uo(tmp.Xe,N,-1)V7 a Jh b=U6.Xe[a]Zp b>=0)tmp.Xe[b]=a,tmp.n[b]=U6.n[a];}U6=tmp;X7 Kx.periods Yb Ta Z2;Uo(Ta,N,N)V7 a++){Ta[Kx.Q9[a]]=a;Kx.Lh[a]=Hz-Kx.Lh[a];}copy_n(Ta,N,Kx.Q9)V7 a++){Kx.known[a][N/64]&=~(W9(N%64))Yy Ho<a;b++H8&x=Kx.known[a][b/64];Z4&y=Kx.known[b][a/64]Zp((x>>(b%64))^(y>>(a%64)))&1)x^=W9(b%64),y^=W9(a%64);}}}flip(s);flip(K3);w.Wa s)Qc)H9[Wz=H9[k]+w.D[k];Z7<Hg;i++)Tc(net.p[i],net.p[i]+N)Xb lower Z2,upper Z2;Yf Yb a=Hj,b=Qx Yy v:V2[u])a=Xi a
,V0+1)Yy Uy)b=Y6 b,V0-1);lower[u]=a;upper[u]=b;}Vh local=.47,dis=.65,Y7=.72;Ye V6(Xa[Wp>-100. Yb i=Kj,j=V0;Z4 penalty=Vm a,Bu,Zc d Yb Wm=k-(d<k)Vj charge=Zb((Yz[k]C2[d])*T7[a]-(Y8[k]-Y8[d])*O[a])*Xj;Zc Jp=C3,Xi lower[a]-Wm,Wm-upper[a]));Zd Y7*V4 charge,-.4*H5,2.*H5)+dis*H5*Y6 1.,.24*Jp);}Vj fee=Y6 penalty(u,j,i),penalty(v,Ls,j));Xa[Wp=sv(Kd*Z5-Jj(Kd-.075*Tp-local*(fee+H5*.55*abs(i-j)/N);}Jn;Jz;}Jf threadRoute(Ku,RNG&r,Uk,Zb Ut){V3 K=5,H=1<<K;Zc U0=Y6 N,16+X6(48)),l=X6(N-U0+1),h=l+U0;Zc flag Z2={},free[K],Q4 Z2,n=0,req Z2={},Wm Z2={}B2<K;j++Wn Jb=-1e30;Zc id=-1;Hr<10;t Jh i=l+X6(U0),v=Ua]Zp flag[v]Xc x=Vv(i-1),y=Vv(Ls)Vj z=(sv(x,y)-sv(x,v)-sv(v,y))*Z5-.002*(rv(x,y)-rv(x,v)-rv(v,y));z+=coins[Qy&4095]*H5*.39;if(z>Jb)Jb=z,id=v;X7 id<0)Yc flag[id]=1<<j;free[j]=id;}ll Tz[H]={}Yy m=1;m<H;m++)Tz[m]=Tz[m&(m-1)]+O[free[Vt(m)]]Yy i=l;i<h;i Jh v=Ua]Yy Ts(Kj>=l){req[v]|=flag[u]Zp!flag[u])Wm[v]=Xi Wm[v],Wm[u])Cf!flag[v])Q4[n++]=v,Wm[v]=n;}Vd dp Z2[H][K+1];Ze char who Z2[H][K+1];Z7<=n;i++)Za m=0;m<H;m++)Uo(dp[i][m],K+1,-1e20);dp[0][0][K]=0;ll Cz=0;Z4 edge=[&]Yv{Zd Hp-Jj(Wb;}Vj Zz=-1e19;Zc Xe=-1;Z7<=n;i++Jg=i?Q4[i-1]:Vv(l-1)Yy m=0;m<H;m Jh k=l+i+Qr(m)B2<=K;j++Wn f=dp[i][m][j]Zp f<-1e18 Xc x=j==K?u:free[j]Zp k==h){f+=edge(x,Vv(h)Lm f>Zz)Zz=f,Xe=j;Zf}Hr<=K;t++Y0 t==K?i==n:m&(1<<t)Xc v=t==K?Q4[i]:free[t]Zp(req[v]&~m)||(t<K&&i<Wm[v])Xc z=w.Y5(v,k)Zp z>8 Uc g=f+edge(x,v)-(Cz+Tz[m])*Vz*Xj*Z1-z*w.Vs[v]*Zw;Zc a=i+(t==K),b=m|flag[v]Zp g>dp[Lx[t])dp[Lx[t]=g,who[Lx[t]=j;}}X7 i<n)Cz+=O[Q4[i]]Cf Xe<0)Yc Zo q=s;Zc Xz Ql i=n,m=H-1,k=h;k>l;Yb j=who[i][m][Xe],v=Xe==K?Q4[--i]:free[Xe];q.p[--k]=v;m^=flag[v];Xe=j;Xz+=w.Y5(v,k)*w.Vs[v]-w.D[k]Cf q.p==Z3)Yc q.Wa q.p)Zp q.Y7>B||q.F()-s.F()-(Z1-1)*(q.Y7-Hf)*Xj-Xz*Zw+coins[Qy&4095]/Ut<=0)Yc s=move(q);w.Wa s);Vk)H9[Ls]=H9[i]+w.D[i];w.X1=H9[N]Zp!w.X1)Yh Yq}Yr Drift{J5 lag[32]Z2;Zc at=Tn ema=-1;Zb observe(Yu,Zc n,Zb goal,Zc Km,Zb Tg,Zb Q3 Yb different=0,index=at++%n;Vk Jg=Ua],v=Vv(Ls);different+=lag[index][u]!=v;lag[index][u]=v;X7 at<=n)Zd 1.;Zb Bn=(different+.05*N)/(Km+.05*N)Vj ref=(N*(1.-exp(-Tg*8192*n*.46/N))+.05*N)/(goal+.05*N)Vj rel=V4 Bn/ref,.35,2.5)Zp ema<0)ema=rel;ema+=.17*(rel-ema);Zd pow(ema,Q3);}}drift;Yd anneal(Zk,X5,Lo,Zb heat=Ug,Zb mu0=T9 Y0 heat>.5&&N>=50)K1(Qm+s.G));Vh curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;V8 mode=1,Yx=4,Cv=6;Vh factor=2.09,initprice=0.71,pEnd=0.747;scan=2;term=.6;Zb qq=1./L6;Jq=29000/(qq*100+.002);Uz){xc[i]=0;Xq<N;++j)Lj[W1=Zc(Jq*(qq*sv(i,j)-Jj(i,j)));}Jq*=Xj;Vh live=0.874,kept=1.4,rho=.27,Kz=.05;Zb ema=-1;Zc hist Z2;Vk)hist[Ua]]=Vv(Ls);V8 chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Zb&d:Bj Wn u=(Zs(1048576)+.5)/1048576.;d=-log(-log(u));}weightR=.9;limitR=.5;pruneR=.7;H5=Ul;layers=7;recovery=2.18;nextK=30;stepK=5;Td=.34;Vh grantW=0.76,gateW=1,radiusW=1.5;V8 freq=8;caution=.6;Bk=17;Vh lose=2.52;invK=stepK;if(invK&&N>=50)Up Vj Xn=0;Vh ramp=lose*1.875,pivot=.018;V8 liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Z7<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP=5;conf=1.5;Q5=.06;rent=.05;Zh Yp adapt=N>=20,Xo=heat>0.5;if(Xo){Qj=Y2.slot=0;Uo(Uh,N,1);Uo(U2,N,1);}Zb Vf=0.001+38.0*Y6 0.01,Z5)Vj T0=adapt?Vf*(Xo?0.38:0.135):heat*Cw(s,X9,1)Vj Tend=adapt?Vf*0.055:T0*1e-4;Zb Ut=Ug/T0,adj=T9;long Xe=Tn Xv=Zv,invDur=Ug/Xi 1e-9,Z0-Xv);Yh long Uu=0,Vc=0;Zn Qg;Zo peak;Zb Jb=-Z9;Zc arcs=0 Zi Zh Z4&Qo:Kw)arcs+=Zc(Qo Yk);Zh Zu Zr=N<50?0u:(4*arcs<N?6:
13);V8 fq=15-mode;if(Zr)initQ(Zr);Yp H6=Hh&&Hf<=B;if(H6){Uo(Qg.Vs,N,4);Qg.Wa s);Qg.U4=Ki Ye if(Hj||Qx!=Hz)Qg.U4=Zq}Zb control=Ug;Zc Wj=0;Vh extra=(Hh)?initialExtraPrice(s):T9;Zb Zw=T9,Z1=Ug;Z4 Th=[&](){H6=false Zp!Wy)Zd;Z4 p=Q1(Z3)Zp X0(p)&&Us<=B)s.Wa p);Y4 s=K3;Wy=0;Yh}Vj Jt=.625;Zb Ti=.45;Zb wave=.34,wake=By pairA Z2,pairB Z2,paid Z2,np=0;Z4 clearWave=[&](Y0!Q7)Zd;Z7<np;i Jh a=pairA[i],b=pairB[i];SR[a*N+b]-=Zu(paid H1<<17;Zm[Lx-=Zu(paid H1<<19;}Q7=Zq np=0;L1.H0 Zp!Wy)Yh};constexpr Zb sens=.92,goalTune=1.1,startLag=.28;V3 tau=15;Ze Pivot dual;RNG pivotRng(X9.s^0xabb195c18ULL)Zi;;Vc++Y0(Vc&255)==0 Wn t=Zv;tick=1+Bk+Zc(Vc>>10)Lz*invDur;Xn=Vb;if(Q7&&(Vb>=wake||Vb>=Ti||Vb>=Jt||Vb>=.965))clearWave(Lm H6&&!Q7&&Vb>=wave&&Vb<.925&&Vb+.01<Ti&&Vb+.009<Jt){wave=Vb+.036;wake=Vb+.007;Zc amount=V4 Zc(1.8e6/Ut),60,520)Yy k=1;k<N;k Jh a=Z3[k-1],b=Xu Zp Bg[a]<8||pivotRng.range(10)Uc Cr=Cc[a]+L8[b]-Hp+Jj(Wb Zp Cr<-.55*H5)Zf pairA[np]=a;pairB[np]=b;paid[np++]=amount;SR[a*N+b]+=Zu(amount)<<17;Zm[Lx+=Zu(amount)<<19;}Q7=Ki L1.H0;X7 H6&&Vb>=Ti&&Vb<.956&&!Hq){Ti+=.25;mirror(s,Qg,Zr);Jb=-1e20;Z4 invert=[](Z4 Qo Yb Q9 Z2;Uo(Q9,N,-1);Vk)if(Qo[i]>=0)Q9[Qo[i]]=i;copy_n(Q9,N,Qo);};invert(hist);Yj<Y6 tau,drift.at);k++)invert(drift.lag[k])Cf H6&&Vb>.45&&!Hq)Uu+=threadRoute(s,Qg,X9,Lv,Ut)Zp H6&&dual.mode&&Vb>=dual.Xv&&Vb<.982&&!(Vc&(dual.every-1))&&dual.drive(s,Qg,pivotRng,Ut,Lv))++Uu;if(Hh&&Vb>=.08+U6.H4*.15)U6.Tb(s)Zp Hh&&!Hq)Kx.observe(s,Vb)Zp Hh Y0!Hg&&Vb>=net.Yo){K1(Z5);Jn;}net.save(s,Vb)Cf Hh&&Vb>=Jt&&Vb<.975&&!Ux){Jt+=.085;Zo b=K3;Zb f=U3;net.solve(b,Z0,C3,Hg-960)Lm U3>f+We&&U3-s.F()+Zw*Wy>(Z1-1)*(K3.Y7-Hf)*Xj){s=K3;if(H6){Wy=0;Qg.Wa s);}}X7 N>=20&&Hq==0 Y0!Vc||(Vc&Ve==0)Jz;X7 Zr Y0 T3)updateCoalitions(s,X9)Zp Xo&&(Vc&4095)==0 Wn f=s.F(Lm f>Jb){peak=s;Jb=f;X7(Vc&Ve==0){Y2.save(peak);Jb=-Z9;}X7(Vc&511)==0 Jg=Ji Vc>>8)%N);rerank(s,u);rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,Zr);fillQ((u+1)%N,Zr)Cf Xo)Z1=Ug+initprice*extra*Xi T9,Ug-Vb/pEnd);Vi mu0>T9)Z1=Ug+mu0*Xi T9,Ug-1.2*Vb)Cf H6 Wn u=Vb/stopsoft;if(u>=Ug)Th();Y4{if(Vc&&!Wy)++Wj;if(Vc&&T3){control=V4 control*exp(.10*(CH*.18-Wj/32.0)),.04,4.0);Wj=0 Zp!Qg.U4&&(Vc Vx)==0)Qg.adjust(s);}Zw=Vf*.075*.25*control*pow(2.0/.075,u*u);}X7 adapt&&Vc&&T3 Wn rate=(Uu-Xe)/8192.0;Zb decay=Zr&&Xo?fade:0.01;Zb Tg=factor*(Zr?1.2:Ug)*(Xo?0.019:0.003)*pow(decay,Vb*(1+curve*(1-Vb))*cooldown)Xb changes=0;Vk Yb&h=hist[Ua]],v=Vv(Ls);changes+=h!=v;h=v;}Zb goal=N*(1-exp(-kept*Tg*8192/N))Vj Bn=changes/(goal+.02)Zp Hh){Bn*=Kx.response;if(Vb>=startLag)Bn*=goalTune*drift.observe(s,tau,goal,changes,Tg,sens)Cf ema<0)ema=Bn;ema+=(Bn-ema)*rho;Zb step=V4-Kz*log(.025+live*ema+(1-live)*rate/(Tg+1e-6)),-.06,.06);adj=V4 adj+step,-1.8,Ug);Xe=Uu;}Ut=Ug/(T0*pow(Tend/T0,Vb)*exp(adj));}Lk=recovery/Ut;Um m;Zb Wh=-C7(Zr&&Vc%GRate==0 Y0!heatBath(Jy,Ut,Z1,H6?Zw:0,Wh))Zf}Vi Zr&&(X9.s>>60)<(Zu)mode Y0!((X9.s&7)?braid(Jy,Yx,Cv):four(Jy,Yx,Cv)))Zf}Vi Zr&&Ji X9.s>>60))<mode+fq Y0 Wo(X9.s>>48&15)<chance Y0!fan(Jy,Ut,Lv*Y6 10,Wy),Wh))Zf}Vi!quick(Jy))Zf}Vi!propose(Jy,Zr)Uc d=Wc,1,Z1)Zp H6 Yb Ta=Qg.Un(m)Vj Jr=Hx;Z4 rescue=[&]Ce bump Y0 Xt||Xn<pivot)Zd;Zb grant=Jr*(lose+Xn*Xn*ramp)Zp Xn>=Td+.01&&d+grant<=bump&&Ji X9.s>>34)&15)<freq Y0 d+grant+radiusW*H5<=bump)Zd;Z4 Cr=[&]Yv{if(a<0||b>=N)Zd 0.;Zc Wd[b]Lc;Zd Cc[x]+L8[y]-B4+(e Kt*Kn;}Vj opt=Xi{Cr(V9-1,Jm),Cr(V5,V9),Cr(Jm-1,To)});grant=gateW*grant+grantW*opt;X7 d+grant>bump&&Xm(Uq){W5=Xn>=Td?layers:C5(Ll(s,Qg,
m,d+Jr,Lv,W5)){++Uu Zp!Wy)Yh}}}Zp d+Jr+Zw*Ta<=0){rescue(0);Zf}Z4 U5=Vm x){Zd d+Jr<=Zw*x;}Xb Xz=Qg.Vu(s,m,Ta,U5)Zp Xz==Zn::Vr||U5(Xz)Y0!Xt&&Xn>=pivot Yb z0=Z3[V9],z1=Z3[Jm]Xb pay=Qg.U4?0:Qg.Xa[V9]*Qg.Y5(z0,V9+To-Jm)+Qg.Xa[Jm]*Qg.Y5(z1,V9);rescue(Zw*(pay-Ta));}Zf X7!(Xt==2?fourPrec(Uq:Xt?K0(Uq:Xm(Uq)Y0!Xt&&Zc(X9.s>>50&15)<liftR&&lift(s,m,Qg,Jr,Lv,X9)){Uu++Zp!Wy)Yh}Zf X7!Xt)turn(s,Qg,m,Xz);Y4{Vn;Qg.Tb(s,m,Xz);}}Y4{if(d<0&&d+(Hx)<=0 Tr!Q6(Uq)Zf Vn;}Uu++Zp!Wy&&(d>0||H6||Z1!=Ug)&&Hf<=B)Yh}clearWave();Th();Yh Qq=0;}Ze uint16_t J6 Bv;Vg Vl=0;Yd buildNetEdges(Y0!Hg){Vl=0;Zd;}Uz)memset(J6[i],0,sizeof(uint16_t)*N)Yy r=0;r<Hg;++r){Zh X2*Qo=net.p[r];Yj+1<Hk)J6[Qo[k]][Qo[Wz]++;}Vl=Hg;}Ln J7 Yv{if(a<0||b<0||a>=N||b>=N||!Vl)Zd T9;Zd Y6 Ug,Zb(J6[Lx)/Vl);}Yr Band{using U64=Zt;Yr Kh{U64 a,b;Kh operator&(Kh x)Kc{a&x.a,b&x.b};}Kh operator|(Kh x)Kc{a|x.a,b|x.b};}Ys mark(Bu){(k<64?a:b)|=W9(k&63);}Ys del(Bu){(k<64?a:b)&=~(W9(k&63))Wt Ws()Kc a?Xk(a):64+Xk(b)Wt pop(Y0 a Yb i=Xk(a);a&=a-1;Zd i Wt i=Xk(b)+64;b&=b-1;Zd i;}Yp has(Bu)Kc((k<64?a:b)>>(k&63))&1 Wt Yt()Kc Bo(a)+Bo(b);}operator Yp()Kc a||b;}};Ze Kh Yw(Zc i){Zd{i<64?(W9 i)-1:Hc,i<=64?0ULL:(W9(i-64))-1};}Ze V3 M=128,H=1<<16,W=1024,K=24;Yr Job{Zc at,to,early,late,Q8,Xe,U0,Z0;ll o,p;Kh V2,pref;C6 Line{Kh rem,due;Zc tm,Xe;Zu hash;Zb Xl;C6 Ed{Zb raw,f;Zu code;Zc src;J5 J8;C6 Back{J5 father,J8;}Xb Yx=244,degree=15,Js=112,cap=6;Zb W6=1.;Zb fee=0.188,noise=.044,alpha0=.24,disp=.12;Zc cutbin[W*(K+8)]Vj margin=.11,bins=126;Zb noise0[4096]Vj wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Z2={}Xb tries=5,land=2;Zb breadth=1.04,capRange=.6,wide=1.4;Hn>select(B0 Yb n=Y6{N,126,Js/2+Zs(Js)}Lm Qb>=chance Yb Xv=Zs(N-n+1)Zp Zs(5)==0)Xv=Zs(2)?0:N-n;Uo(brk,N,1);Zd{Xv,Xv+n}Wt Yt=Y6 land,(n+10)/11)Vj K6=Ul,Cz Z2,Kg Z2;Zc Ko Z2,Cy[2]Xb Va=N,Xx Ql i=1;i<N;i Jh a=Ua-1],b=Ua]Vj ev=Hp-Jj(Wb;Cz[i]=(ev-grip*(Cc[a]+L8[b]))/K6+mix*(Vl?J7(Wb:U6.strength(Wb);Ko[i-1]=i;}Cz[0]=.5;Zb g=1.e6;Zc Ws=Zs(N),Xs=Zs(N)Yy r=0;r<tries;r Jh i=1+Zs(Hz),a=Ua-1]Xb num=Y6 J3[a],14)Zp!num Xc u=X3[a][Zs(num)]Xb j=Kj Zp!j||abs(j-i)<n/6||abs(j-i)>capRange*N Uc b=Cz[i]+Cz[j]+(Cc[a]+L8[u]-sv(a,u)*Z5+Jj(a,u))/K6;if(b<g)Ws=i,Xs=j,g=b;}Cy[0]=Ws;Cy[1]=Xs;Zb fuzz=wobble*(.5+Qb)Vj w=wide*Y6 N,Xi n,Zc(n*(1+Qb))))Yy i=1;i<N;++i Yb d=N;Xq<Yt;j++)d=Y6 d,abs(i-Cy[j]))Vj z=(d*Yt-.42*n)/w;Zb near=z;Kg[i]=near+breadth*Cz[i]-fuzz*Bj[X8 Vx];brk[i-1]=0;}J4(Ko,Ko+n-1,Ko+Hz,[&]Yv{Zd Kg[a]<Kg[b];});Yj<n-1;k Jh i=Ko[k];Va=Y6 i,Va);Xx=Xi i,Xx);brk[i-1]=1;}Va=C3,Va-1);Xx=Y6 N,Xx+1)Zp Va<n/6)Va=C5(N-Xx<n/6)Xx=N;Zd{Va,Xx}Wt K7=0,tab[H]={},loc[H],own Z2,Jc[M],Ui;Zu Wg[M]Vj Xl[M][M],share[M],Q5[M],Wi,K6;ll po[M],pp[M]Xb pi[M];Job J8[M];Ed Ct[W*(K+8)];Line Xw[W],after[W];Back route[M][W];Band(){RNG gen(212733)Zi Z4&x:Wg)x=gen.Yo();}Zb w Yv Zh{Zj e=Zm[Lx;Zd(e&X4*Wi-(e Kt*Kn;}Ys prepare(B0,Zc l,Zc r,Yp T1){K6=Ul;Wi=Z5*K2;Zc m=0;Uo(own,N,-1)Yy i=l;i<r;Yb j=Ls;Y3 j<r&&!brk[j-1])++j;Job&z=J8[m++];z.at=i;z.to=j;i=j;}Ui=m;if(T1)Tc(J8,J8+m);po[0]=pp[0]=pi[0]=0;Z7<m;i++H8&z=J8[i]Xb a=z.at,b=z.to;Zc low=0,Jb=N;Wl Jg=Xu;own[u]=i;low=Xi low,Hj-k+a);Jb=Y6 Jb,Qx-k+a);}z.U0=b-a;z.early=T1?r-Jb-z.U0:low-l;z.late=T1?r-low-z.U0:Jb-l;z.o=W2;z.p=Qd Zp T1)Qf(z.o,z.p);z.Q8=Z3[T1?b-1:a];z.Xe=Z3[T1?a:b-1];po[Ls]=po[i]+z.o;pp[Ls]=pp[i]+z.p;pi[Ls]=pi[i]+z.U0;Jc[i]=i;}sort(Jc,Jc+m,Lw){Zd J8[i].late<J8[j].late;});Z7<m;i++)J8[Jc[i]].Z0=i;Zc Un=l?Z3[l-1]:N,Yo=r<N?Z3[r]:N;J8[m].Xe=T1?Yo:Un;J8[m].Q8=T1?Un:Yo;Z4 arc=[&]Yv{Zd T1
?w(b,a):w(Wb;}Yy Ub<=m;a++Jg=J8[a].Xe,b=a==m?0:a+1,v=J8[b].Q8;Zb z=arc(Kd;Q5[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(T1?L8[u]-Cc[v]:Cc[u]-L8[v]))+alpha0*(T1?L8[u]:Cc[u]));}Z7<=m;i++){Job&d=J8[i];d.pref={};d.V2={}Zp i<m)Y1=d.at;k<d.to;k Jh v=Xu Yy a:(T1?Kw[v]:Vy)T2 own[a]>=0&&own[a]!=i)d.V2.mark(own[a]);}Zb Qe[K]Xb nn=0,ind[K]Xb k=i==m?0:Ls;Xq<=m;j++Wn Vu=arc(d.Xe,J8[j].Q8)-Q5[j]+share[j?j-1:m]-share[i];Xl[W1=Vu/K6;if(Vl&&j!=m&&j!=i&&j!=k Wn ns=T1?J7(J8[j].Q8,d.Xe):J7(d.Xe,J8[j].Q8)Zp ns>0.01)Vu+=0.12*K6*ns;X7 j==m||j==i||j==k Uc z=Vu-disp*K6*(.014*abs(pi[k]-pi[j])+.2*Y6 4,Xi{0,J8[j].early-pi[k],pi[k]-J8[j].late}))Lm nn==degree&&Qe[nn-1]>=z Xc t=Y6 nn,degree-1);Y3 t&&Qe[t-1]<z)Qe[t]=Qe[t-1],ind[t]=ind[t-1],--t;Qe[t]=z;ind[t]=j;nn=Y6 nn+1,degree);}Xq<nn;j++)d.pref.mark(ind[j]);}}Ys scan(Zk,X5,Zc l,Zc r,Yp T1,Zb Tf){prepare(s,X9,l,r,T1)Xb m=Ui;Line*x=Xw,*y=after;x[0]={Yw(m),Yw(m),0,m,0,0}Xb n=1,Zz=-1,ix=Tn Jb=1.e-12,low=-1.;Zc owner=0,id0=-1;Zb ev=fee*K6*(.4+1.2*Qb),eta=noise*K6*1.7*Qb Vj inv=W6*Xj/K6;ev/=K6;eta/=K6;Z7<4096;i++)noise0[i]=eta*Bj[X8 Vx];Yj<m&&n;k++Y0!(k&3)&&Zv>Tf)Xg Zc num=0;K7++Xb C0[256]={}Vj floor=low-margin;Kh suffix={~Yw(k+1).a&Yw(m).a,~Yw(k+1).b&Yw(m).b}B2<n;j++H8&t=x[j];Kh a=t.rem;Zc w=Jc[t.due.Ws()],expires=J8[w].late,at=t.tm;if(expires<at Xc v=t.Xe;Kh heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Xb gaps=heads.Yt();Kh Kp=(heads|J8[v].pref)&a;Zc Q4=heads.Ws(Lm Q4+1<m&&a.has(Q4+1))Kp.mark(Q4+1)Zp expires==at)Kp={},Kp.mark(w);Y3 Kp Yb i=Kp.pop();Z4&z=J8[i]Zp z.early>at||z.late<at||(i!=w&&expires<at+z.U0)||(z.V2&a)Xc g=gaps+Zc(i&&a.has(i-1))+Zc(a.has(Ls))-C7(g>cap)Zf ll C=C5(i!=Q4){Kh b=a&Yw(i);Y3 b Jg=b.Ws()Xb e;if(u<64){U64 Q0=(~b.a)&(Hc<<u)Zp Q0){e=Xk(Q0);b.a&=(Hc<<e)Lr{e=64;b.a=0;}}Y4{U64 Q0=(~b.b)&(Hc<<(u-64));e=64+Xk(Q0);b.b&=(Hc<<(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Zb d=t.Xl+Xl[v][i]-C*inv;Kh tail=a;tail.del(i)Zp tail.a==suffix.a&&tail.b==suffix.b Wn Y7=d+Xl[i][Wz Zp Y7>Jb)Jb=Y7,Zz=k,owner=j,id0=i;}Zu h=t.hash^Wg[i]Xb b=(h+Wg[i]*13585u)Hy;Zb fit=d-ev*g+noise0[X8&4095]Zp fit<floor&&n>Yx/2&&h!=0 Xc e;if(tab[b]==K7&&Ct[loc[b]].code==h&&Ct[loc[b]].J8==i){e=loc[b]Zp d<=Ct[e].raw)Zf C0[cutbin[e]]--Lr tab[b]=K7,loc[b]=e=num++Xb bin=84+Zc(V4(fit-low)*bins,-84.,171.));C0[bin]++;cutbin[e]=bin;Ct[e]={d,fit,h,j,(J5)i};}}Zc cap=Yx,K8=255;Y3 K8>0&&cap>C0[K8])cap-=C0[K8--]Zp num>=Yx)low+=(K8-84)/bins;Y4 low=Xi-2.5,low-.2);n Ql Ub<num&&n<Yx;a Jh b=cutbin[a]Zp b<K8||(b==K8&&--cap<0)Xc j=n++;Z4&c=Ct[a]Xb i=c.J8;Z4&z=J8[i];Z4&t=y[j];t=x[c.src];route[k][j]={(J5)c.src,(J5)i};t.Xl=c.raw;t.rem.del(i);t.due.del(z.Z0);t.tm+=z.U0;t.Xe=i;t.hash=c.code;}Qf(x,y)Cf Zz>=0 Yb ids[M];ids[Zz]=id0;ix=owner;Y1=Zz-1;k>=0;k--H8 z=route[k][ix];ids[k]=z.J8;ix=z.father;}Z4 p=Z3;Zc a=T1?r-pi[Zz+1]:l;Yj<=Zz;k++H8&z=J8[ids[T1?Zz-k:k]]Yy j=z.at;j<z.to;j++)p[a++]=Z3[j]Cf!X0(p))Zd;if(Us>B)W6=Y6 32.,W6*1.35);Y4{W6=Xi 1.,W6*.91)Zp scoreF(p)>s.F()+1.e-12)s.Wa p),Yh}}}Ys apply(Zk,X5,Zb Tf){Y3 Zv<Tf H8[l,r]=select(s,X9)Xb a=r-l;scan(s,X9,l,l+a,Zs(2),Tf);}}};Yd polish(Zk,Lo){Z8>firstSucc(N),lastPred(N);Yp K9=Ki Y3 K9&&Zv<Z0){K9=Zq Za Ub<N&&Zv<Z0;a++)Za U0=1;U0<=4;U0++)Za dir=0;dir<2;dir++)Za d=1;d<N;d++){Um m;Xt=C5(dir==0){V9=a;Jm=a+U0;V5=Jm+d-1 Lr{Jm=a;V5=a+U0-1;V9=a-d;X7 V9<0||V5>=N||Jm>V5)Xg Qk Zp Wc,1)>We&&Q6(Uq){Vn;K9=Ki}X7 Zv>=Z0)Xg Uz Yb fs=N,lp=-1;Bt:Kw[Ua]])fs=Y6 fs,V0)Yy u:V2[Ua]])lp=Xi lp,Kj);firstSucc[i]=fs;lastPred[i]=lp;}Za Ub+2
<N&&Zv<Z0;++a Yb x=Z3[a],cMax=Y6{Hz,hi[x],firstSucc[a]-1})Yy c=a+2;c<=cMax;++c Yb y=Z3[c]Zp lo[y]>a||lastPred[c]>=a)Zf Um m{};Xt=1;V9=a;Jm=-1;V5=c;deltaSwap(Uq Zp Wc,1)>We&&L7(Uq){Vn;K9=Ki Xg}}}}Yh}Yd Qh(Zo&W7,Qt&Wf){Zo W8;W8.Wa Wf);Yp improves=W7.Y7>B?W8.Y7<W7.Y7:W8.Y7<=B&&W8.F()>W7.F()+We;if(improves&&X0(Wf)){W7=Lq(W8);Yn(W7);}Cd mergeChains(Zk,X5,Zc Va,Zc Xx,Zb Ha){Yr Chain{Z8>jobs,required;Zg<ll>U7{0};}Uj[2];Z8>color(N,-1),Qe(N,0)Xb Xy=0;V8 run=1+Zs(6)Yy k=Va;k<Xx;Yb Tf=Y6 Xx,k+1+Zs(run))Zi;k<Tf;++k C1=Xu;Chain&c=Uj[Xy];color[v]=Xy;c Qa.Ks;Qe[v]=Zc(c Qa Yk);c.U7.Zl c.U7.Hd+Jk);}Xy^=1;X7 Tt.Xp)Zd;Za d=0;d<2;++d)Bt:Uj[d]Qa Yb Bp Ql Ts(color[u]==1-d)Bp=Xi Bp,Qe[u]);Uj[d].required.Zl Bp);}V8 n0=Uj[0]Qa Yk,n1=Tt Yk,Tj=2*(n1+1);Vh Xh=-1e100;Bx>dp((n0+1)*Tj,Xh);Zg<Zu char>Qs(dp Yk,0);V8 Un=Vv(Va-1),after=Vv(Xx);Vh gainWeight=Qm+s.G);Z4 arc=Vm u,W0 gainWeight*sv(Kd Ur(Kd;};dp[0]=dp[1]=0;Z7<=n0;++i)Xq<=n1;++j Yb U8=i*Tj+2*j,k=Va+i+j;if(dp[U8]==Xh&&dp[U8+1]==Xh Xc prev0=i?Uj[0]Qa[i-1]:Un,prev1=j?Tt[j-1]:Un;ll Cb=L0+Yz[Va]+Uj[0].U7[i]+Uj[1].U7[j]Yy d=0;d<2;++d Yb h=d?j:i,other=d?i:j;Zh Chain&c=Uj[d]Zp h==Zc(c Qa Yk)||c.required[h]>other Xc v=c Qa[h]Zp k<Ud||k>Vw Uc f0=dp[U8]+arc(prev0,v),f1=dp[U8+1]+arc(prev1,v)Xb dest=d?U8+3:U8+Tj;dp[Lp=Xi f0,f1)-Ha*Zb(Cb*Vz)/B;Qs[Lp=f1>f0;}}Zc i=n0,j=n1,off=i*Tj+2*j;Zc d=dp[off+1]+arc(Tt.Hd,after)>dp[off]+arc(Uj[0]Qa.Hd,after);Z8>p=Z3;Y1=Xx-1;k>=Va;--k Yb Q9=Qs[i*Tj+2*j+d];Hi=d?Tt[--j]:Uj[0]Qa[--i];d=Q9;}Qh(s,p);Cd Hb(Zk,X5,Zc Yx,Zc maxRun,Zb Ha,Lo){Yr Unit{Zc Bq,end,Br,latest;ll U7,Z1;};Zg<Unit>Ui;Z8>owner(N)V7 Yb b=Y6 N,a+1+Zs(maxRun));Unit u{a,b,0,N,W2,Qd}Yy h=a;h<b;++h C1=Z3[h];owner[v]=Ui Yk;u.Br=Xi u.Br,Ud-(h-a));u.latest=Y6 u.latest,Vw-(h-a));}Ui.Zl u);a=b;}V8 n=Ui Yk;Yx=Y6 Yx,n);V8 masks=1<<(Yx-1),Js=2*Yx,Wr=masks*Js;Vh Xh=-1e100;Z8>needed(n*Yx,0)Yy Xw=0;Xw<n;++Xw)Hr<Yx&&Xw+t<n;++t){Zh Unit&u=Ui[Xw+t]Yy h=u.Bq;h<u.end;++h)Za p:V2[Z3[h]]Yb idx=owner[p]Zp idx>=Xw&&idx!=Xw+t)needed[Xw*Yx+t]|=1<<(idx-Xw);}}Vh Wi=Qm+s.G);Bx>link(n*(4*Yx+1))Yy Ub<n;++a)Za b=C3,a-2*Yx);b<Y6 n,a+2*Yx+1);++b Yb x=Z3[Ui[a].end-1],y=Z3[Ui[b].Bq];link[a*(4*Yx+1)+2*Yx+b-a]=Wi*sv(x,y)Ur(x,y);}Bx>dp(Wr,Xh),Yo(Wr);Zg<Zu J5>back((n+1)*Wr);Z8>Yt(masks),advance(1<<Yx)Yy m=1;m<masks;++m)Yt[m]=Yt[m>>1]+(m&1)Yy m=1;m<(1<<Yx);++m)advance[m]=(m&1)?1+advance[m>>1]:0;dp[Yx-1]Ql Jd=0;Jd<n;++Jd Y0(Jd&7)B3)Zd;fill(Yo.Yl,Yo.Qi,Xh)Yy m=0;m<masks;++m Yb Xw=Jd-Yt[m]Zp Xw<0||Xw>=n Xc Je=m<<C7(n-Xw<Yx&&(Je>>(n-Xw))Xc Wm=Ui[Xw].Bq;ll Cb=L0+Yz[Wm]Yy Q0=Je;Q0;Q0&=Q0-1){Zh Z4&u=Ui[Xw+Vt(Q0)];Wm+=u.end-u.Bq;Cb+=u.U7 Wt Ju=((1<<Y6 Yx,n-Xw))-1)&~Je Zi;Ju;Ju&=Ju-1 Yb t=Vt(Ju),b=Xw+t Zp(needed[Xw*Yx+t]&~Je)||Wm<Ui[b].Br||Wm>Ui[b].latest Xc combined=Je|(1<<t),Ja=advance[combined],dest=(combined>>(Ja+1))*Js+Yx+t-Ja;Zb Zz=Xh;Zc Q5 Ql z=0;z<Js;++z Wn Kg=dp[m*Js+z]Zp Kg==Xh Xc a=Xw+z-Yx;if(a>=0)Kg+=link[a*(4*Yx+1)+2*Yx+b-a]Zp Kg>Zz){Zz=Kg;Q5=m*Js+z;}X7 Zz==Xh)Zf Zz-=Ha*Zb(Cb*Ui[b].Z1)/B;if(Zz>Yo[Lp){Yo[Lp=Zz;back[(Jd+1)*Wr+Lp=Q5;}}}dp.Qf(Yo)Wt z=max_element(dp.Yl,dp.Yl+Js)-dp.Yl Zp dp[z]==Xh)Zd;Z8>p(N)Xb end=N;Za Jd=n;Jd>0;--Jd Yb Xw=Jd-Yt[z/Js],idx=Xw+z%Js-Yx;Zh Z4&u=Ui[idx];end-=u.end-u.Bq;Bf(Lu+u.Bq,Lu+u.end,p.Yl+end);z=back[Jd*Wr+z];}Qh(s,p);Cd exactBudget(Zk Y0 N>18||Hf<=B)Zd;V8 Bm=1<<N;Zg<ll>Cb(Bm,L0),Zz(Bm,B+1);Zg<Zu char>Qs(Bm);Z8>Bp(N,0);Wv)Za p:Vy)Bp[v]|=1<<p;Zz[0]Ql Vo=0;Vo<Bm;++Vo Y0 Vo)Cb[Vo]=Cb[Vo&(Vo-1)]+O[Vt(Vo)]Zp Zz[Vo]>B Xc Wm=Qr(Vo)Yy Va=(Bm-1)^Vo;
Va;Va&=Va-1 C1=Vt(Va)Zp(Bp[v]&~Vo)||Wm<Ud||Wm>Vw)Zf ll Y7=Zz[Vo]+Cb[Vo]*Vz+Jk*POUT[v]Xb dest=Vo|(1<<v)Zp Y7<Zz[Lp){Zz[Lp=Y7;Qs[Lp=v;}}X7 Zz.Hd<=B){Z8>p(N)Xb Vo=Bm-1;Y1=Hz;k>=0;--k){Hi=Qs[Vo];Vo^=1<<Hi;}s.Wa p);Yh}}Jf smallSearch(Zk,Lo){Z8>Wf(N),Bp(N);Wv)Za u:Vy)Bp[v]|=1<<u;Zu visits=0;Yp stopped=Zq Z4 dfs=[&](Z4&&self,Bu,Zc Vo,ll Cb,ll Y7,Zb g,Zb e)->Ys{if((++visits&4095)B3)stopped=Ki if(stopped||Y7>B)Zd;if(k==N Wn f=logq(g)-Zb(Y7)/B-0.002*e;if(f>U3){s.Wa Wf);Yh}Zd;}Wv T2!(Vo&(1<<v))&&Vw<k)Zd;Wv Y0(Vo&(1<<v))||(Bp[v]&~Vo)||Ud>k Xc Xe=k?Wf[k-1]:-1;Wf[k]=v;self(self,k+1,Vo|(1<<v),Cb+Jk,Y7+Vz*Cb+POUT[v]*Jk,g+sv(C9,e+rv(C9);}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;Cd exactWindowDP(Zk,Lo Y0 Zv>=Z0)Zd;Zg<Z8>>C(N+1);Zg<ll>forcedO(N+1,L0)Xb maxC=0;Yj<=Hk){Wv Y0 Vw<k)forcedO[k]+=Jk;Vi Ud<k&&Vw>=k)C[k].Ks;}maxC=Xi maxC,Wo C[k]Yk)Zp maxC>20)Zd;}Zg<Z8>>bitOf(N+1,Z8>(N,-1));Yj<=Hk)Za Ho<Wo C[k]Yk;++b)Hm[C[k][b]]=b;Z4 solveLinear=[&]Ce Wi,Zb Z1)->Z8>{Yr St{Zj Vo;X2 Xe;Zb Kg;Zc Qs;};Zg<Zg<pair<X2,X2>>>K5(N+1);Zg<Zg<St>>lay(2);lay[0].Zl{0u,-1,T9,-1});V3 HSIZE=1<<20,MAX_ST=24000;Zg<Zt>hkey(HSIZE,Hc);Z8>hval(HSIZE,-1),Tk;Tk.reserve(16384);Yj<Hk Y0(k&7)B3)Zd{}Xb Bs=0,Jv=-1;Z8>elig;Wv)if(Ud<=k&&Vw>=k){elig.Ks Zp Vw==k Y0 Hm[v]>=0)Bs|=1<<Hm[v];Y4 Jv=v;}}Zc szK=Wo C[k]Yk,nextBit[22]Yy Ho<szK;++b)nextBit[b]=bitOf[Wz[C[k][b]];Yr EI{Zc v,ob,nb;Zj preq;};Zg<EI>einf;Bt:elig){Yp blk=Zq Zj preq Ql u:Vy Y0 Qx<k Xc bu=Hm[u]Zp bu>=0)preq|=1u<<bu;Y4{blk=Ki Xg}X7!blk)einf.Zl{v,Hm[v],bitOf[Wz[v],preq});}Z4&curL=lay[k&1];Z4&Jw=lay[!(k&1)];Jw.clear()Yy Wm:Tk){hkey[Wm]=Hc;hval[Wm]=-1;}Tk.clear()Yy si=0;si<Wo curL Yk;++si){Zh St&st=curL[si];Zj missM=Kr Bs&~st.Vo;Zc nMiss=Qr(missM)+(Jv>=0?1:0)Zp nMiss>1)Zf ll Cb=forcedO[k];Zj mm=st.Vo,proj=0;Y3 mm Yb b=Vt(mm);mm&=mm-1;Cb+=O[C[k][b]]Xb nb=nextBit[b]Zp nb>=0)proj|=1u<<nb;}for(Zh Z4&ei:einf C1=ei.v;if(ei.ob>=0&&((st.Vo>>ei.ob)&1u)Tr nMiss==1 Y0 Jv>=0 Y0 v!=Jv)Zf}Vi ei.ob<0||!((missM>>ei.ob)&1u))Zf X7(ei.preq&~st.Vo)!=0)Zf Zj nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Vj lk=st.Xe>=0?(Wi*sv(st.C9 Ur(st.C9):T9;Zb nv=st.Kg+lk-Z1*Zb(Cb*Vz+Jk*POUT[v])*Xj;Zt Wg=((Zt)nm<<10)|(Zt)(v+1)Xb h=Ji Wg*0x9e3779b97f4a7c15ULL)>>(64-20));Y3 hkey[h]!=Hc&&hkey[h]!=Wg)h=(h+1)&(HSIZE-1)Zp hkey[h]==Hc){hkey[h]=Wg;hval[h]=Wo Jw Yk;Tk.Zl h);Jw.Zl{nm,(X2)v,nv,si})Lr{Zc ix=hval[h]Zp nv>Jw[ix].Kg){Jw[ix].Kg=nv;Jw[ix].Qs=si;}}}X7 Jw.Xp)Zd{}Zp Jw Yk>MAX_ST){J4(Jw.Yl,Jw.Yl+MAX_ST,Jw.Qi,[](Zh St&a,Zh St&b){Zd a.Kg>b.Kg;});Jw.U1(MAX_ST);}K5[Wz.reserve(Jw Yk)Zi Z4&v:Jw)K5[Wz.emplace_back(v.Xe,v.Qs);}Z4&fin=lay[N&1]Zp fin.Xp)Zd{}Xb bi Ql i=1;i<Wo fin Yk;++i)if(fin[i].Kg>fin[bi].Kg)bi=i;Z8>ord(N)Xb ci=bi;Y1=N;k>=1;--k){ord[k-1]=K5[k][ci].Ws;ci=K5[k][ci].Xs;}Zd ord;}Vj Z1=Ug;Za it=0;it<5&&Zv<Z0;++it Wn Wi=Qm+(Ux?s.G:K3.G));Z4 p=solveLinear(Wi,Z1)Zp p.Xp)Xg ll c=Us Vj prevBest=U3;Qh(s,p)Zp c>B)Z1=Y6 1e6,Z1*2.5+0.5);Vi Z1>Ug)Z1=Xi Ug,0.5*(Ug+Z1));Vi it>=1&&fabs(U3-prevBest)<We)Xg}}Zc main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Vh TL=atof(envs("ROUTE_TL","4.75"));RNG X9(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);readAll();N C8;L0=Xr;B=Xr;Qv.U1(N);O.U1(N);T7.U1(N);POUT.U1(N);T8=0;Vk){Qv[i]=readReal();O[i]=Xr;T7[i]=Xr;POUT[i]=Xr;T8+=Qv[i];Cq+=T7[i]*L0+O[i]*POUT[i];}SR.assign(Zx)N*N,0)Ke<Zx)N*N;i++)SR[i]=Y6 Bw,100000u)Ke<Zx)N*N;i++)SR[i]|=Y6 Bw,1000u)<<17;Zc M C8;Kw.Ww,{});V2.Ww,{})Yy e=0;e<M;e++Jg C8-1,v C8-1;Kw[
u].Ks;Vy.Zl u);}lo.U1(N);hi.U1(N);Vk){lo[i]C8-1;hi[i]C8-1;}U=T8+100.0*(Hz);Xj=Ug/Ce)B;C4;Vk)B6}Vj maxRowS Ql Ub<N;a++Wn m Ql Ho<N;b++)m=Xi m,sv(Wb);maxRowS+=m;}L6=Xi Ug,T8+0.7*maxRowS);toll=.15;slotPrices();K1(Ug/L6);Uv;Ci>Q2;Z8>edf=Kq[](Zc,W0 Vq(v);}Lm edf.Xp||!X0(edf)){V1 none(N,0);edf.clear();edfFrom(none,0,&edf);}Q2.Zl{"edf",edf}Lm N>1)Q2.Zl{"sidney",Q1(sidneyOrder(Y6 TL*0.14,Zv+0.55)))}Lm N>1)Q2.Zl{"nn",Kq[](Zc Xe,W0 Xe<0?1e-9*Vq(v):wEdge(C9;})})Vj Qp=C5(N>1&&N<=600)Q2.Zl{"cc",Q1(cycleCoverPath(Qp))}Lm N>10)jointSeeds(Q2,X9,TL*0.13);Zo Jl;Yp have=Zq Zb bestSeedF=-Z9;ll U9=numeric_limits<ll>::Xi)Zi Z4&[name,p]:Q2 Y0!X0(p))Zf ll c=Us Vj f=scoreF(p);Yp better=!have||(c<=B&&(U9>B||f>bestSeedF))||(c>B&&U9>B&&c<U9)Zp better){Jl.Wa p);have=Ki bestSeedF=f;U9=c;}X7!have Y0!X0(edf))Zd 1;Jl.Wa edf);}Yn(Jl);Yp exact=N<=10&&smallSearch(Jl,TL*0.8)Zp N>=2&&!exact){exactBudget(Jl);exactWindowDP(Jl,Y6 TL*0.25,Zv+0.45)Lm Jl.Y7>B){Hb(Jl,X9,7,1,1e10,TL*0.2)Yy Jo=0;Jo<8&&Jl.Y7>B&&Zv<TL*0.18;++Jo)mergeChains(Jl,X9,0,N,1e6)Yy restart=0;Jl.Y7>B&&Zv<TL*0.96;++restart){Zo Tl=Jl;if(restart%3==1){Zh Z4&p=Q2[Zs(Q2 Yk)].Xs;if(X0(p))Tl.Wa p);}budgetPhase(Tl,X9,Y6 TL*0.96,Zv+TL*0.065)Lm Tl.Y7<Jl.Y7)Jl=Lq(Tl)Zp Jl.Y7>B)Hb(Jl,X9,7,1+Zs(5),1e10,TL*0.96);}}Yn(Jl);{Zc mobility=0;Uz)mobility+=hi[i]-lo[i]Vj cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;anneal(Jl,X9,TL*(N<50?.962:cutoff),.7);Jl=Ux?Jl:K3;if(N>=50&&!Ux Wn tm=Zv Zp Hg)Cj.945,tm+TL*0.05));buildNetEdges()Vj preBF=U3;Ze Band w;w.apply(Jl,X9,TL*.98)Zp Hg&&U3>preBF+We&&Zv<TL*.990){Jl=K3;Cj.992,Zv+TL*0.015),C3,Hg-960));}}}Zo s=Ux?Jl:K3;polish(s,TL*0.994)Zp!Ux&&Zv<TL){s=K3;polish(s,TL);}}Qt&Tz=Ux?Jl.p:K3.p;string buf Qc){buf+=to_string(Tz[Ba?Hz-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;}
