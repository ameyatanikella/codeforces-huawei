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
#define Zo State
#define Zp false;
#define Zq ;if(
#define Zr unsigned
#define Zs shortlist
#define Zt rng.range
#define Zu uint64_t
#define Zv elapsed()
#define Zw pressure
#define Zx (size_t
#define Zy size_t
#define Zz range
#define Z0 deadline
#define Z1 price
#define Z2 s.p
#define Z3 [505]
#define Z4 auto
#define Z5 best
#define Z6 Ze inline
#define Z7 Zb i=0;i
#define Z8 Zg<Zc
#define Z9 numeric_limits<Za>::infinity()
#define Ya Zb v=0;v<N;
#define Yb ){Zc
#define Yc Zd Zp
#define Yd Ze void
#define Ye Zb u=0;u<N;u++)
#define Yf s.invQG
#define Yg Zb u=0;u<N;u++
#define Yh Zk,Zh Move&m
#define Yi offerBest(s);
#define Yj s.pos
#define Yk Zb k=0;k
#define Yl .size()
#define Ym begin()
#define Yn s.PO
#define Yo Zb u=0;u<N;
#define Yp offerBest
#define Yq bool
#define Yr Zd true;
#define Ys struct
#define Yt next
#define Yu void
#define Yv count
#define Yw Zh Zk
#define Yx s.PP
#define Yy Zb j=0;j
#define Yz width
#define Y0 min(
#define Y1 Zb k
#define Y2 precedenceBlock(s
#define Y3 (Zc a,Zc b)
#define Y4 recent
#define Y5 while(
#define Y6 else
#define Y7 prefix
#define Y8 ){if(
#define Y9 sizeof(Zc)
#define Xa Zb a=0;a
#define Xb cost
#define Xc ;Zc
#define Xd distance
#define Xe IN[IP]>='0'&&IN[IP]<='9')
#define Xf weight
#define Xg right
#define Xh Yb a=m.a,b=m.b,c
#define Xi break;
#define Xj impossible
#define Xk max(
#define Xl 524287)
#define Xm __builtin_ctzll
#define Xn value
#define Xo diff
#define Xp fraction
#define Xq mainPass
#define Xr empty()
#define Xs readInt()
#define Xt )Zf Zc
#define Xu Z2[k]
#define Xv second
#define Xw m.type
#define Xx [&](Zc
#define Xy INV_B
#define Xz start
#define X0 front
#define X1 last
#define X2 left
#define X3 side
#define X4 Z7<N;i++
#define X5 validOrder
#define X6 total
#define X7 int16_t
#define X8 preferred
#define X9 forbidden
#define Va RNG&rng
#define Vb iters
#define Vc frac
#define Vd rng.Yt()
#define Ve rng
#define Vf Ze Za
#define Vg 131071)
#define Vh }if(
#define Vi scale
#define Vj Ze Zc
#define Vk Zh Za
#define Vl Y6 if(
#define Vm Zb v:succ
#define Vn ;Za
#define Vo delta
#define Vp netEdgeTotal
#define Vq &65535
#define Vr clamp(
#define Vs applyMove(s,m)
#define Vt Zb u:pred[v]
#define Vu mask
#define Vv >>17)
#define Vw hi[v]
#define Vx smithRatio
#define Vy before
#define Vz elapsedFrac
#define V0 Yj[v]
#define V1 Zg<char>
#define V2 coalFwd
#define V3 constexpr Zc
#define V4 m.c
#define V5 lo[v]
#define V6 x=Z2[a],y=Z2
#define V7 m.a
#define V8 Ya v++)if
#define V9 Move
#define Ua Zh Zc
#define Ub PIN[v]
#define Uc deltaF(s,m
#define Ud Zb b=0;b
#define Ue (IN[IP++]-'0')
#define Uf ;Zb
#define Ug s.at
#define Uh dGi;s.Ei+=m.dEi;s.syncGE(
#define Ui 1.0
#define Uj coalBwd
#define Uk units
#define Ul chain
#define Um i][j]
#define Un Za Z1,Za Zw
#define Uo Yn[b]-Yn[a]
#define Up .001+38*Y0.01,Yf)
#define Uq fill_n
#define Ur __builtin_ctz
#define Us Z2[i
#define Ut prepareIncoming()
#define Uu -0.002*rv
#define Uv Yx[b]-Yx[a]
#define Uw fullCost(p)
#define Ux invT
#define Uy accepted
#define Uz makeCandidates()
#define U0 r.Zz
#define U1 IN[IP]==
#define U2 BEST.p.Xr
#define U3 resize
#define U4 BEST_F
#define U5 freeAll
#define U6 multiplier
#define U7 reject
#define U8 memory0
#define U9 tokens
#define Wa offset
#define Wb bestSeedCost
#define Wc win.X6
#define Wd u][v]
#define We 1e-12
#define Wf order
#define Wg key
#define Wh carry
#define Wi slope
#define Wj feasibleSamples
#define Wk Z6 Yq
#define Wl (Zc)
#define Wm )Zf Za
#define Wn Y1=a;k<b;k++
#define Wo ;}Zc
#define Wp deltaBlock(s,m)
#define Wq len
#define Wr ){Za
#define Ws depth
#define Wt BADN
#define Wu cells
#define Wv first
#define Ww init(
#define Wx >>32)
#define Wy Ya++v
#define Wz assign(N
#define W0 Zn::Xd
#define W1 k+1]
#define W2 a,b)
#define W3 s,m)
#define W4 Zc v){Zd
#define W5 Z7<N;++i
#define W6 Xb+=m.dC;s.Gi+=m.Uh)
#define W7 rebuild
#define W8 prevDepth
#define W9 costPrice
#define Qa incumbent
#define Qb candidate
#define Qc 1ULL<<
#define Qd .jobs
#define Qe Ve.uni()
#define Qf ;Yk<N;k++
#define Qg pred
#define Qh rank
#define Qi swap
#define Qj hi[u]
#define Qk considerRoute
#define Ql end()
#define Qm Y4.Yv
#define Qn Ui/Xk Ui,Qsum
#define Qo memcpy
#define Qp pos
#define Qq row
#define Qr coverBound
#define Qs parent
#define Qt Zh Z8>
#define Qu ;memmove(p
#define Qw v=Y4.Yt[u]
#define Qx cutoff=Xk 0.,ans.Wg-noise)-center
#define Qy bits
#define Qz repairToward
#define Q0 seeds
#define Q1 alpha
#define Q2 prior
#define Q3 feasibleMove
#define Q4 altered
#define Q5 from
#define Q6 prev
#define Q7 shift
#define Q8 dueOrder
#define Q9 layer
#define Ja selected
#define Jb Ze Yq
#define Jc Yb u
#define Jd m.dGi
#define Je Zc((
#define Jf m.dEi
#define Jg m.b
#define Jh O[v]
#define Ji cur
#define Jj >>19)
#define Jk alternatives(s);Uz;initQ(Zs);Ut
#define Jl .001
#define Jm gap
#define Jn edgeScale
#define Jo coin
#define Jp span
#define Jq nextMerge
#define Jr available
#define Js mustFresh
#define Jt nxtL
#define Ju Z2.data()
#define Jv s,Ve,m
#define Jw refreshValues(s);refreshBad(s)
#define Jx v=0;Y5 Xe v=v*10
#define Jy x=Z2[p1],y=Z2[p2
#define Jz Yh Xh=m.j,d=V4+1
#define J0 PREFN
#define J1 nth_element
#define J2 short
#define J3 netEdgeFreq
#define J4 netStrength
#define J5 job
#define J6 Ze Z8
#define J7 Zh Yh
#define J8 Zh{Zd
#define J9 lo[u]
#define Ka u,v)
#define Kb r.Yt()
#define Kc Zi Zy i=0;i
#define Kd ;Zh Zj M=0x1FFFFu;Jd=Je n1&M)
#define Ke 56&15)<activeP&&na)u=active[(
#define Kf val
#define Kg Mask
#define Kh true;
#define Ki m.dC
#define Kj Yj[u]
#define Kk y==x||y==x+1)Yc
#define Kl Y3{Zd(a<0||b<0)
#define Km changed
#define Kn .000002
#define Ko ranking
#define Kp choices
#define Kq scheduleBy(
#define Kr (Zj)
#define Ks Zm v)
#define Kt .002*rv
#define Ku [i])
#define Kv Zk,Zn&w
#define Kw ;Xa<N;a++
#define Kx flow
#define Ky remCount
#define Kz lambda
#define K0 precedenceSwap
#define K1 edgePrices
#define K2 phase
#define K3 BEST
#define K4 credit
#define K5 gain
#define K6 trace
#define K7 Zc(PIN Ku,X7(lo Ku,X7(hi Ku
#define K8 high
#define K9 soft
#define Ha unit
#define Hb generation
#define Hc minbin
#define Hd improved
#define He costWeight
#define Hf frontierSearch
#define Hg ~0ULL
#define Hh back()
#define Hi template<class
#define Hj net.n
#define Hk Xq&&Zs
#define Hl p[k]
#define Hm N;++k
#define Hn crossed[u]
#define Ho bitOf[k]
#define Hp pair<Zc,Zc
#define Hq temp+(b-a)
#define Hr Yb p1=V7,p2=V4
#define Hs V9 m Zq!propose(Jv)Wm d=Uc
#define Ht Za)Gi*0.001;E=(Za)Ei*0.001
#define Hu ;Jf=Je n1 Vv+(n2 Vv+(n3 Vv
#define Hv Jf+=Je t Vv+(z Vv)-Je l Vv
#define Hw Wh>=0?Wh:coins[Vd&4095]/Ux
#define Hx win
#define Hy )Zq
#define Hz ++Yb
#define H0 >>16
#define H1 N-1
#define H2 syncGE()
#define H3 Yy<N;j++
#define H4 (branch?Xv:Z5)
#define H5 seen
#define H6 )if(
#define H7 0;Za
#define H8 ){Z4
#define H9 s.Xb
#define La ]Zq v<0)Yc
#define Lb Yw,RNG&r,V9&m
#define Lc ;Zj e=Zl[x][y]
#define Ld J7 Xh=V4,lenA=b-a,lenB=c
#define Le j Hz w=Xk 0,Xk LOK[j]-sh
#define Lf ANC_W
#define Lg indeg
#define Lh place
#define Li fresh
#define Lj merit
#define Lk extension
#define Ll chainStep
#define Lm ==0
#define Ln Z6 Za
#define Lo Za Z0
#define Lp Z3 Z3
#define Lq Yc Zc
#define Lr dest]
#define Ls std::move
#define Lt ;}Y6
#define Lu refresh(s
#define Lv Z2.Ym
#define Lw Z1,Zw
#define Lx tableQ[u]
#define Ly Xx i,Zc j
#define Lz -Je o1 Vv+(o2 Vv+(o3 Vv
#define L1 fullGEi(Z2,s.Gi,s.Ei);s
#define L2 ANC_BS
#define L3 DESC_BS
#define L4 placed
#define L5 listSchedule
#define L6 desired
#define L7 QG_EST
#define L8 feasibleSwap
#define L9 bid
#define Ta gammaX
#define Tb pass
#define Tc old
#define Td update
#define Te reverse
#define Tf origin
#define Tg scal
#define Th retried
#define Ti stop
#define Tj target
#define Tk closeWindows
#define Tl reflect
#define Tm stride
#define Tn touched
#define To attempt
#define Tp logq(G
#define Tq V4+1
#define Tr tax[Wd
#define Ts minv[j]
#define Tt )Zf if(
#define Tu invQ[v]
#define Tv V7=a;Jg
#define Tw Jg-V7,y=Tq-Jg,t Z3 Zq x
#define Tx Ul[1]Qd
#define Ty V8(rem[v]
#define Tz w[Zx)a*n+nxt
#define T1 ;mx=Xk mx,w);sum+=w*Xf
#define T2 rev
#define T3 -Yn
#define T4 i+1
#define T5 =0;Zb
#define T6 BADA[U0(Wt)]
#define T7 p+x,Y9*y)
#define T8 s.W7(V7,V4);
#define T9 SR[Zx)a*N+b]
#define Ba H1;i>=0;i--Jc=topo[i]
#define Bb Jd+=Je t&Vg+(z&Vg)-Je
#define Bc PIN
#define Bd succ
#define Be Qsum
#define Bf 0.0
#define Bg mirrored
#define Bh canBeAdj
#define Bi priority
#define Bj incoming
#define Bk smithWithin
#define Bl base
#define Bm copy
#define Bn trust
#define Bo cheapest
#define Bp crossVal
#define Bq shock
#define Br timeoutR
#define Bs bound
#define Bt size
#define Bu ratio
#define Bv __builtin_popcountll
#define Bw need
#define Bx begin
#define By earliest
#define Bz mustBitMask
#define B1 -Yx
#define B2 readMilli()
#define B3 Zg<Za
#define B4 0;Zc
#define B5 indexRows()
#define B6 Yw,Va
#define B7 Y0 1.,
#define B8 BESTV[a]
#define B9 sv(W2*Yf
#define Ca Zl[a][b]
#define Cb (e&Xl*Jl*Yf
#define Cc w=0;w<W;w++
#define Cd data0[i]={Zc(O Ku,K7
#define Ce Kc<q Yl;i++)for(Z4&e
#define Cf t,Y9*x)Lt{Qo(t,T7 Qu
#define Cg ctx
#define Ch add
#define Ci res
#define Cj ans
#define Ck }Yd
#define Cl (Za
#define Cm skipWs()
#define Cn &&Qm>=4
#define Co (Vb&8191
#define Cp Zg<pair<string,Z8>>
#define Cq net.solve(Ji,Y0 TL*
#define Cr e.cap>We&&lvl[e.to]
#define Cs Je o1&M)+(o2&M)+(o3
#define Ct Yc Xw=2;Tv=b;V4=d-1
#define Cu ;Bb l&Vg+(h&Vg);Hv+
#define Cv Le,HIK[j]+sh))T1[j]
#define Cw anchorCost
#define Cx loss
#define Cy PREF
#define Cz pool
#define C0 seed
#define C1 bias
#define C2 estimateT0
#define C3 backup
#define C4 center
#define C5 counts
#define C6 __builtin_popcount
#define C7 Yb v
#define C8 Zc k
#define C9 Xk 0
#define Pa propagateWindows()
#define Pb 0;if
#define Pc };Ys
#define Pd 1;if
#define Pe w.Y7
#define Pf Zv>=Z0
#define Pg =Wl Xs
#define Ph X1,v)
#define Pi Q0.Zm{
#define Pj k-1]
#define Pk t-1]
#define Pl Us-1]
#define Pm w.Vo(s
#define Pn (k<64?a:b)
#define Po ready.push({Vw,v})
#define Pp *Xy,-0.5*Vi,2.0*Vi
#define Pq Uf X3=0;X3<2;X3 Hz
#define Pr Y8!(k&3)&&Zv>Ti)Xi
#define Ps p=Ju+V7,x=Tw<y){Qo
#define Pt ;Zj l=sr(x,v),h=sr
#define Pu ,z=sr(y,v)Cu(h Vv)
#define Pv Kc<Zx)N*N;i++)SR[i
Ys RNG{Zu s;explicit RNG(Zu x):s(x?x:88172645463325252ULL){}Zu Yt(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Za uni(){Zd(Yt()>>11)*(Ui/9007199254740992.0)Wo Zz(Zc n){Zd Wl(((Yt()Wx*(Zu)Kr n)Wx;}};Ze Zh char*envs(Zh char*k,Zh char*d){Zh char*v=getenv(k);Zd v?v:d;}Ze V1 IN;Ze Zy IP=0;Yd readAll(){IN.U3(1<<22);Zy Wq=0 Zi;;Y8 Wq==IN Yl)IN.U3(IN Yl*2);Zy r=fread(IN.data()+Wq,1,IN Yl-Wq,stdin)Zq r==0)Xi Wq+=r;}IN.U3(Wq);IN.Zm 0);Ck Cm{Y5 IN[IP]&&(U1' '||U1'\n'||U1'\r'||U1'\t'||U1'\v'||U1'\f'))IP++;}Ze ll Xs{Cm;ll Jx+Ue;Zd v;}Ze Zj B2{Cm;Zj Jx+Kr Ue;v*=1000;if(U1'.'){IP++;Zj Vi=100;Y5 Xe{v+=Vi*Kr Ue;Vi/=10;}}Zd v;}Vf readReal(){Cm Vn Jx+Ue Zq U1'.'){IP++Vn f=0.1;Y5 Xe{v+=Ue*f;f*=0.1;}}Zd v;}Vj N;Ze ll L0,B;Ze B3>Qv;Ze Zg<ll>O,Bc,POUT;Ze Zg<Zj>SR;Ze Zg<Z8>>Bd,Qg;J6>lo,hi;Vf Be,U;Z6 Zj sr Kl?0u:T9;}Ln sv Kl?Bf:Cl)(T9&0x1FFFFu)*0.001;}Ln rv Kl?Bf:Cl)(T9 Vv*0.001;}Ln logq(Za G){Zd U==0?Bf:log(Xk Be+G,We));}Vf Xy=Ui;Ln dlogqFast(Za G,Za invQG,Za dG Y8 U==0)Zd Bf;if(invQG>Ui||Be+G+dG<Ui)Zd Tp+dG)-Tp)Vn x=dG*invQG;if(x>=0.05||x<=-0.05)Zd Tp+dG)-Tp);Zd x*(Ui-x*(0.5-x*(Ui/3.0-x*0.25)));}Ln fastAccept(Za z Wr zc=z>-20.0?z:-20.0;zc=zc<Bf?zc:Bf;int32_t Qy=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Qo(&r,&Qy,sizeof r)Vn v=z>-20.0?Cl)r:Bf;Zd z>=Bf?Ui:v;}Jb Bg;Ze ll Cw;Ze ll fullCost(Qt&p){ll Cg=0,c=Cw;Zb a:p){c+=Bc[a]*Cg;Cg+=O[a];}Zd c;Ck fullGEi(Qt&p,ll&Gi,ll&Ei){Gi=Ei=0;Yk+1<N;k++){Zj v=SR[Zx)Hl*N+p[W1];Gi+=v&0x1FFFFu;Ei+=v>>17;}Ck fullGE(Qt&p,Za&G,Za&E){ll Gi,Ei;fullGEi(p,Gi,Ei);G=(Ht;}Vf scoreF(Qt&p Wr G,E;fullGE(p,G,E);Zd Tp)-Cl)Uw/Cl)B-0.002*E;}Jb X5(Qt&p Y8(Zc)p Yl!=N)Yc Z8>Qp(N,-1)Qf Y8 Hl<0||Hl>=N||Qp[Hl]!=-1)Yc Qp[Hl]=k;}Ye{if(Qp[u]<J9||Qp[u]>Qj)Yc Vm[u]H6 Qp[u]>=Qp[v])Yc}Yr}Ys Data{Zc o,p;X7 e,l;};Ze Data data0 Z3;J6>topo;Vj Lf=0;Ze Zg<Zu>L2,L3;Wk isAnc Y3{Zd(L2[Zx)a*Lf+(b>>6)]>>(b&63))&1ULL;}Wk hasInter Y3{Zh Zu*da=&L3[Zx)a*Lf],*ab=&L2[Zx)b*Lf]Uf w=0;w<Lf;++w)if(da[w]&ab[w])Yr Yc}Wk Bh Y3{Zd a!=b&&!isAnc(W2&&Xk lo[a]+1,lo[b])<=Y0 hi[a]+1,hi[b])&&!hasInter(W2;Ck Pa{Z8>Lg(N,0);Ye Vm[u])Lg[v]++;topo.clear();Z8>st;Ye if(!Lg[u])st.Zm u);Y5!st.Xr Jc=st.Hh;st.pop_back();topo.Zm u);Vm[u]H6--Lg[v]Lm)st.Ks Wo W=(N+63)/64;Lf=W;Zg<Zu>desc(Zx)N*W,0),anc(Zx)N*W,0)Uf i=Ba;Vm[u]){desc[Zx)u*W+v/64]|=Qc(v%64)Uf Cc)desc[Zx)u*W+w]|=desc[Zx)v*W+w];}}X4 C7=topo[i];Vt){anc[Zx)v*W+u/64]|=Qc(u%64)Uf Cc)anc[Zx)v*W+w]|=anc[Zx)u*W+w];}}L2=anc;L3=desc;Z4 members=[&](Zh Zg<Zu>&bs,Zc u){Z8>out;Zb Cc){Zu x=bs[Zx)u*W+w];Y5 x Yb b=Xm(x);out.Zm w*64+b);x&=x-1;}}Zd out;}Uf round=0;round<4;round++){Yq Km=Zp Zb i=Ba;Z8>d=members(desc,u)Zq d.Xr)Zf Z8>hs;Zb v:d)hs.Zm Vw);sort(hs.Ym,hs.Ql)Xc Z5=Qj Zi Zy k=0;k<hs Yl;k++)Z5=Y0 Z5,hs[k]-Wl(k+1)Hy Z5<Qj){Qj=Z5;Km=Kh}}X4 C7=topo[i];Z8>a=members(anc,v)Zq a.Xr)Zf Z8>ls;Zb u:a)ls.Zm J9);sort(ls.rbegin(),ls.rend())Xc Z5=V5 Zi Zy k=0;k<ls Yl;k++)Z5=Xk Z5,ls[k]+Wl(k+1)Hy Z5>V5){V5=Z5;Km=Kh}Vh!Km)Xi}}Jb edfFrom(Zh V1&L4,Zc Xz,Z8>*out=nullptr){Z8>Lg(N,0);Ye if(!L4[u])Vm[u])Lg[v]++;Zg<Z8>>bucket(N+1);priority_queue<Hp>,Zg<Hp>>,greater<Hp>>>ready;Z4 release=Xx v,C8 Y8 V5<=k)Po;Y6 bucket[V5].Ks;};Ye if(!L4[u]&&Lg[u]Lm)release(u,Xz);Y1=Xz;k<N;k++){Zb v:bucket[k])Po;bucket[k].clear(Hy ready.Xr)Yc Z4[h,v]=ready.top();ready.pop(Hy h<k)Yc if(out)out->Ks Uf w:Bd[v]H6--Lg[w]Lm)release(w,k+1);}Yr}Hi Priority,class OnPick>J6>L5(Priority Bi,OnPick onPick){Z8>Bj(N),due(N),Wf;V1 L4(N);Wy){Bj[v]=Qg[v]Yl;++due[Vw];}Yk<Hm Yb Yv=0,cut=k Zi;cut<N;++cut){Yv+=due[cut]Zq
Yv>=cut-k+1)Xi}Zc Z5=-1,X1=k?Wf.Hh:-1;Za Xn=-Z9;Wy Y8 L4[v]||Bj[v]||V5>k||Vw>cut||Vw<k Wm x=Bi(Ph Zq x>Xn){Z5=v;Xn=x;}Vh Z5<0)Zd{};Wf.Zm Z5);L4[Z5]=1;--due[hi[Z5]];Vm[Z5])--Bj[v];onPick(Z5);}Zd Wf;}J6>Kq Zh function<Za(Zc,Zc)>&Bi){Zd L5(Bi,[]Wl{});}J6>Qz(Qt&L6){Z8>Qh(N)Qf)Qh[L6[k]]=k;Zd Kq Xx,W4-Cl)Qh[v];});}Vf L7=Ui;Ln wEdge Y3{Zd sv(W2-0.002*L7*rv(W2;}Vf Vx(W4 Jh==0?1e18:Cl)Ub/Cl)Jh;}Ys Dinic{Ys E{Zc to;Za cap;Zc T2;};Zg<Zg<E>>g;Z8>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Yu Ch(Zc a,Zc b,Za c){g[a].Zm{b,c,Wl g[b]Yl});g[b].Zm{a,0,Wl g[a]Yl-1});}Yq bfs(Zc s,Zc t){fill(lvl.Ym,lvl.Ql,-1);lvl[s]=0;Z8>q{s}Ce:g[q[i]]H6 Cr<0){lvl[e.to]=lvl[q[i]]+1;q.Zm e.to);}Zd lvl[t]>=0;}Za dfs(Zc v,Zc t,Za f Y8 v==t)Zd f;Zb&i=it[v];i<Wl g[v]Yl;i++){E&e=g[v][i]Zq Cr==lvl[v]+1 Wr d=dfs(e.to,t,Y0 f,e.cap)Hy d>We){e.cap-=d;g[e.to][e.T2].cap+=d;Zd d;}}}Zd 0;}Za Kx(Zc s,Zc t Wr f=0;Y5 bfs(s,t)){fill(it.Ym,it.Ql,0);Y5 Za d=dfs(s,t,1e300))f+=d;}Zd f;}V1 sourceSide(Zc s){V1 H5(g Yl,0);Z8>q{s};H5[s]=1 Ce:g[q[i]]H6 e.cap>We&&!H5[e.to]){H5[e.to]=1;q.Zm e.to);}Zd H5;}};J6>Bk(Zh V1&inSet){Z8>X2(N,0);V8(inSet[v])Vt)if(inSet[u])X2[v]++;priority_queue<pair<Za,Zc>>pq;V8(inSet[v]&&!X2[v])pq.push({Vx(v),-v});Z8>out;Y5!pq.Xr C7=-pq.top().Xv;pq.pop();out.Ks Uf w:Bd[v]H6 inSet[w]&&--X2[w]Lm)pq.push({Vx(w),-w});}Zd out;}J6>sidneyOrder(Lo){V1 rem(N,1)Xc Ky=N;Z8>out;Y5 Ky>0&&Zv<Z0){Z8>avail;Ty){Yq ok=Kh Vt)if(rem[u]){ok=Zp Xi}if(ok)avail.Ks Wo zero=-1;Zb v:avail)if(Jh==0){zero=v;Xi}if(zero>=0){out.Zm zero);rem[zero]=0;Ky--;Zf}Zc bestV=avail[0]Uf v:avail)if(Vx(v)>Vx(bestV))bestV=v;V1 A(N,0);A[bestV]=1;Za Kz=Vx(bestV),Vi=1;Ty)Vi+=Ub+Kz*Jh Uf iter=0;iter<40;iter Hz s=N,t=N+1;Dinic d(N+2)Vn Qp=0;Ty Wr w=Ub-Kz*Jh Zq w>0){d.Ch(s,v,w);Qp+=w;}Vl w<0)d.Ch(v,t,-w);Vt)if(rem[u])d.Ch(v,u,1e300);}Za f=d.Kx(s,t)Zq Qp-f<=1e-9*Vi)Xi V1 X3=d.sourceSide(s),C(N,0)Vn sp=0,so=B4 cnt=0;Ty&&X3[v]){C[v]=1;sp+=Ub;so+=Jh;cnt++;Vh!cnt||so<=0)Xi Za nl=sp/so;if(nl<=Kz*(1+We))Xi Kz=nl;A=C;}Z8>part=Bk(A)Uf v:part){out.Ks;rem[v]=0;Ky--;}Vh Ky>0)Zb v:Bk(rem))out.Ks;Zd out;Ck jointSeeds(Cp>&Q0,Va,Lo){Zg<ll>extra(N*N),initial(N);Yo++u)Wy){ll inversion=Xk 0LL,Jh*Bc[u]-O[u]*Ub);extra[u*N+v]=inversion;initial[v]+=inversion;}Vk prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zi Za Z1:prices Y8 Zv>Z0)Xi Z4 Cx=initial;Z4 Xn=Xx X1,W4 wEdge(Ph/L7-Z1*Za(Cx[v])/B+0.04*Qe/N;};Z4 picked=Xx u){Wy)Cx[v]-=extra[u*N+v];};Z4 Wf=L5(Xn,picked)Zq X5(Wf))Pi"joint",Ls(Wf)});}}J6>assignment(Zh B3>&w,Zc n,Za sign){Vk INF=Z9;B3>u(n+1,0),v(n+1,0),minv(n+1);Z8>p(n+1,0),way(n+1,0);V1 used(n+1)Uf i=1;i<=n;i++){p[0]=i;Zc j0=0;fill(minv.Ym,minv.Ql,INF);fill(used.Ym,used.Ql,0);do{used[j0]=1;Zc i0=p[j0],j1=H7 Vo=INF;Vk*Qq=&w[Zx)(i0-1)*n]Uf j=1;j<=n;j++H6!used[j]Wr Ji=sign*Qq[j-1]-u[i0]-v[j]Zq Ji<Ts){Ts=Ji;way[j]=j0;Vh Ts<Vo){Vo=Ts;j1=j;}}Yy<=n;j++H6 used[j]){u[p[j]]+=Vo;v[j]-=Vo Lt Ts-=Vo;j0=j1;}Y5 p[j0]!=0);do{Zc j1=way[j0];p[j0]=p[j1];j0=j1;}Y5 j0);}Zd p;}J6>cycleCoverPath(Za&Qr Yb n=N+1;Vk FORBID=-1e7;B3>w(Zx)n*n,FORBID)Kw)Ud<N;b++Y8!Bh(W2)Zf w[Zx)a*n+b]=wEdge(W2;}Ya v++Y8 V5==0)w[Zx)N*n+v]=Pb(Vw==H1)w[Zx)v*n+N]=0;}Z4 p=assignment(w,n,-1);Z8>nxt(n)Uf j=1;j<=n;j++)nxt[p[j]-1]=j-1;Qr=0;Xa<n;a++)Qr+=Tz[a]];Z8>cyc(n,-1);Z4 label=[&](){fill(cyc.Ym,cyc.Ql,-1)Xc c T5 s=0;s<n;s++H6 cyc[s]<0 Yb x=s;Y5 cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;}Zd c;}Xc ncyc=label();Y5 ncyc>1 Wr Z5=-Z9;Zc ba=-1,bb=-1;Xa<n;a++Wr wa=Tz[a]]Uf b=a+1;b<n;b++H6 cyc[a]!=cyc[b]Wr g=Tz
[b]]+w[Zx)b*n+nxt[a]]-wa-w[Zx)b*n+nxt[b]]Zq g>Z5){Z5=g;ba=a;bb=b;}}}Qi(nxt[ba],nxt[bb]);ncyc=label();}Z8>path;Zb x=nxt[N];x!=N;x=nxt[x])path.Zm x);Zd path;}Ys Zo{Z8>p,Qp;Zg<ll>PO,PP;ll Xb=0,Gi=0,Ei=H7 G=0,E=0,invQG=Ui;Yu H2{G=(Ht;invQG=(Be+G>=Ui)?(Ui/(Be+G)):2.0;}Yu Ww Qt&perm){p=perm;Qp.Wz,0);PO.Wz+1,0);PP.Wz+1,0);W7(0,H1);Xb=Uw;fullGEi(p,Gi,Ei);H2;}Yu W7(Zc a,Zc c){Y1=a;k<=c;k++){Qp[Hl]=k;PO[W1=PO[k]+O[Hl];PP[W1=PP[k]+Bc[Hl];}}Za F()J8 Tp)-Cl)Xb*Xy-0.002*E Wo at(C8)J8(k<0||k>=N)?-1:Hl;}Pc V9{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z6 Yu deltaBlock(Yw,V9&m Xh=V4;Zc pa=Ug(a-1),x1=Z2[a],xb=Z2[b-1],y1=Z2[b],yc=Z2[c],nc=Ug(c+1);Zj o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Kd+(n2&M)+(n3&M))-Cs&M))Hu)Lz);ll OA=Uo,PA=Uv,OB=Yn[c+1]T3[b],PB=Yx[c+1]B1[b];Ki=OB*PA-OA*PB;}Wk precedenceBlock(Ld-b+Pd(lenA<=lenB){Wn)Zb y:Bd[Xu]Yb q=Yj[y]Zq q>=b&&q<=c)Yc}}Y6{Y1=b;k<=c;k++)Zb x:Qg[Xu]Yb q=Yj[x]Zq q>=a&&q<b)Yc}}Yr}Wk feasibleBlock(Ld-b+1;Wn)if(k+lenB>hi[Xu])Yc Y1=b;k<=c;k++H6 k-lenA<lo[Xu])Yc Zd Y2,m);}Z6 Yu applyBlock(Yh Yb*Ps(t,p,Y9*x)Qu,T7;Qo(p+y,Cf+y,p,Y9*x);Qo(p,t,Y9*y);}T8}Z6 Yu deltaSwap(Yw,V9&m Hr;Zc Jy],a=Ug(p1-1),b=Z2[p1+1],c=Z2[p2-1],d=Ug(p2+1);Zj o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Kd+(n2&M)+(n3&M)+(n4&M))-Cs&M)+(o4&M))Hu+(n4 Vv)Lz+(o4 Vv);ll OM=Yn[p2]T3[p1+1],PM=Yx[p2]B1[p1+1];Ki=(O[y]-O[x])*PM+O[y]*Bc[x]+OM*Bc[x]-O[x]*Bc[y]-OM*Bc[y];}Wk K0(J7 Hr,Jy]Uf z:Bd[x]Yb q=Yj[z]Zq q>p1&&q<=p2)Yc}Zb z:Qg[y]Yb q=Yj[z]Zq q>=p1&&q<p2)Yc}Yr}Wk L8(J7 Hr,Jy]Zq hi[x]<p2||lo[y]>p1)Yc Zd K0(W3;}Z6 Yu applySwap(Yh){Qi(Z2[V7],Z2[V4]);T8}Z6 Zc pickDist(Va Y8 N<=1)Zd 1;Zu r=Vd;Zj hi32=Kr(r Wx,lo32=Kr r;Zc lim=(lo32<3435973837u)?Y0 H1,12):(H1);Zd 1+Wl(((Zu)hi32*Kr lim)Wx;}Ze Zg<Z8>>X8;J6>Cy,J0;Vf Ci Z3,L9 Z3,Xf Lp,Q1,bPrice,Ta;Vj Ws;Vf tax Lp,toll;Ze ll prof Lp;Vj lowP Z3,highP Z3;Yd slotPrices(){Yg Yb l=0,n=0;ll a Z3;V8(u!=v Y8 isAnc(Ka||Vw<=J9)++l;Vl!isAnc(v,u)&&V5<Qj)a[n++]=Jh*Bc[u]-O[u]*Ub;}sort(a,a+n);ll*p=prof[u];p[l]=0;Yk<n;++k)p[l+W1=p[l+k]+a[k]Xc x=lowP[u]=Xk l,J9),y=highP[u]=Y0 l+n,Qj);ll Bl=*min_element(p+x,p+y+1);Y1=x;k<=y;k++)Hl-=Bl;}Ye Ya v Hz l=Xk lowP[u],lowP[v]-1),r=Y0 highP[u],highP[v]-1)Zq l>r){Tr=1e5;Zf}Z4 f=Xx k){Zd prof[u][k]+prof[v][W1;};Y5 l<r Yb m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Y6 r=m;}Tr=Xy*f(l);}Ck K1(Za t){Q1=.72;bPrice=.55;Ta=.48;Ws=4;Yo++u)Wy)Xf[Wd=Bh(Ka?sv(Ka*t-Kt(Ka-toll*Tr:-1e9;Zb Tb=0;Tb<Ws;++Tb){W5 Wr Z5=-1e6,Xv=Z5;Yy<N;++j Wr q=Tb%2?Xf[j][i]-Ci[j]:Xf[Um-L9[j]Zq q>Z5)Xv=Z5,Z5=q;Vl q>Xv)Xv=q;Vh Xv<-10)Xv=Z5<-10?0:Z5;Za&x=Tb%2?L9[i]:Ci[i];x=.55*x+.45*(bPrice*Xv+(1-bPrice)*Z5);}}Ck alternatives(Yw){Vf kernel Lp;Za T=(Jl+38*Yf)*.12,l Z3,r Z3,sum Z3;X4){r[i]=1;H3 Wr x=(Xf[Um-Ci[i]-L9[j])/T;kernel[Um=x<-24?0:exp(Y0 x,16.));}}Zb Tb=0;Tb<14;Tb++){Uq(sum,N,.003);X4 Wr z=.003;H3)z+=kernel[Um*r[j];l[i]=1/z;H3)sum[j]+=l[i]*kernel[Um;}H3)r[j]=1/sum[j];}X4){Ci[i]-=.72*T*log(l Ku;L9[i]-=.72*T*log(r Ku;}Ck Uz{X8.Wz,{});Xa<N;++a H8&Qq=X8[a];Ud<N;++b)if(Bh(W2)Qq.Zm b)Xc Yv=Y0 24,Zc(Qq Yl));partial_sort(Qq.Ym,Qq.Ym+Yv,Qq.Ql,Xx x,Zc y){Zd Xf[a][x]-Q1*L9[x]>Xf[a][y]-Q1*L9[y];});Qq.U3(Yv);}Cy.assign(Zx)N*24,0);J0.Wz,0);Xa<N;++a){J0[a]=Wl X8[a]Yl;Bm(X8[a].Ym,X8[a].Ql,Cy.Ym+Zx)a*24);}}Ys LinkHistory{Zc Yt Z3[16];Zr char Cz Z3[16][16],options Z3[16];Yu B5{X4)Yy<Yv;j Hz n=0;Yk<Yv;k++H6 Yt[i][k]>=0&&Yt[i][k]!=Yt[Um)Cz[Um[n++]=k;options[Um=n;}}Zc alternative(Zc i,Zc j,Zr
C0 Yb n=options[Um;Zd n?Cz[Um[(C0*n)>>8]:j Wo Yv=0,slot=0;Yu save(Yw){W5)Yt[Us]][slot]=Ug(T4);slot=(slot+1)&15;Yv=Y0 Yv+1,16);B5;}};Ze LinkHistory Y4;Vj V2 Z3,Uj Z3;Vj Bn Z3,active Z3,na;Vj rare,activeP;Vf conf,Q2;Yd updateCoalitions(B6 Y8 N<4)Zd;Vf ev Z3,tmp Z3;Z7+1<N;++i Yb a=Us],b=Us+1];ev[i]=B9 Uu(W2 Xc freq=0;Yy<Qm;j++)freq+=Y4.Yt[a][j]==b;Bn[a]=freq;ev[i]+=conf*(Jl+40*Yf)*freq/16.;tmp[i]=ev[i];}na=0;Bn[Z2.Hh]=0;H3 H6 Bn[j]<rare)active[na++]=j;Zc qidx=((H1)*58)/100;J1(tmp,tmp+qidx,tmp+(H1))Vn thr=tmp[qidx]Xc Xz=0;W5 Y8 T4==N||ev[i]<thr||i-Xz+1>=16||!Zt(16)){Y1=Xz;k<=i;++k){V2[Xu]=i-k+1;Uj[Xu]=k-Xz+1;}Xz=T4;}}}Vj BADA Z3,Wt=0;Vf BESTV Z3;Yd refreshBad(Yw){Ze pair<Za,Zc>Wg Z3;Zc n=0;Yk+1<Hm Yb a=Xu,b=Z2[W1 Vn v=B9 Uu(W2;Wg[n++]={v-Xk v,B8)-Ta*L9[b],a};}Wt=Xk 1,Y0 n,N/10));J1(Wg,Wg+Wt-1,Wg+n);Z7<Wt;++i)BADA[i]=Wg[i].Xv;}Jb propose(B6,V9&m,Zr Zs=0){Zu r0=Vd;Zj b0=Kr(r0 Wx,b1=Kr r0;if(N>=5&&b0<(Zs?3650722201u:2018634629u)Yb x=Wl(((Zu)b1*Kr N)Wx,y;{Ua xb=Yj[BADA[((b1 H0)*Kr Wt)H0]],msk=-Wl((Wt!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}Ua px=Z2[x];Zh Zj cs=Y0 Zs?Zs:24u,Kr J0[px]);Zu r1=Vd Xc prefDir=Pb(Zs Cn&&(r1 Wx<1073741824u C7=Y4.Yt[px][Zt(Qm)La y=V0;}Vl!cs||Kr(r1 Wx<687194767u)y=Wl(((Zu)Kr r1*Kr N)Wx;Y6{Zj k1=1u+Kr(((Zu)Kr r1*cs)Wx Xc entry=Cy[Zx)px*24+Zt(Wl k1)];y=Yj[entry&0xFFFF];prefDir=entry H0;Vh Kk Zu r2=Vd Xc glim=(Zs||Kr(r2 Wx<2576980378u)?Y0 6,N):N;Zc Jm=1+Wl(((Zu)Kr r2*Kr glim)Wx;Zh Yq lt=x<y;Yq sd=(r2&1ULL)!=Pb(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zq Zs&&((r2>>42)&7ULL)<3ULL Yb clen=sd?V2[Z2[y]]:Uj[px];Jm=clen Wo a1=sd?x+1:C9,x-Jm+1),b1p=sd?y:x+1,c1=sd?Y0 H1,y+Jm-1):y-1;Zc b2=sd?Y0 x,y+Jm):Xk y+1,x-Jm+1);Xw=0;V7=lt?a1:y;Jg=lt?b1p:b2;V4=lt?c1:x;Wp;Yr}if(N>=3&&b1<1073741824u Yb p1=Zt(N),d=1+pickDist(Ve),p2=p1+d;if(p2>=N)Yc Xw=1;V7=p1;V4=p2;Jg=-1;deltaSwap(W3;Yr}Zj rl=Kr(Vd Wx Xc Wq=1+(rl>=2362232013u)+(rl>=3435973837u)Zq rl>=3951369912u)Wq=4+Zt(5)Xc d=pickDist(Ve),i=Zt(N);Zh Yq fw=(Vd&1ULL)!=0;Xw=0;V7=fw?i:i-d;Jg=fw?i+Wq:i;V4=fw?i+Wq+d-1:i+Wq-Pd(V7<0||Jg<=V7||V4<Jg||V4>=N)Yc Wp;Yr}Wk four(B6,V9&m,Zc Yz,Zc C1){Zu r=Vd Xc x=Zt(N),y Zq(r&7)<2&&Wt)x=Yj[BADA[Zt(Wt)]]Xc u=Z2[x]Zq(r&24)&&J0[u])y=Yj[Cy[24*u+Zt(1+Zt(Y0 12,J0[u])))]Vq];Vl(r&32)Cn Yb Qw[Zt(Qm)La y=V0 Lt y=Zt(N)Zq Kk Zc a=Y0 x+1,y),c=Xk x+1,y)Xc p=1+Zt(Yz),q=1+Zt(Yz)Zq(r&192)Lm)p=V2[Z2[y]],q=Uj[u]Zq((r>>12)&15)<(Zr)C1)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q Lt b=a+p,d=c+q;if(a<0||b>=c||d>N)Ct;m.j=c;Z4 cross=Ly Yb x=Ug(i-1),y=Ug(j-1),v=Ug(i),w=Ug(j)Pt(y,w),t=sr(x,w)Pu;};cross(a,c);cross(b,d);Ki=(Yn[d]T3[b])*(Yx[c]B1[a])-(Yx[d]B1[b])*(Yn[c]T3[a]);Yr}Wk fourPrec(Zh Jz;Wn)Vm[Xu]H6 V0>=b&&V0<d)Yc Y1=c;k<d;k++)Zb v:Qg[Xu]H6 V0>=b&&V0<c)Yc Yr}Wk fourFeas(Zh Jz;Wn)if(k+d-b>hi[Xu])Yc Y1=c;k<d;k++H6 k+a-c<lo[Xu])Lq step=d-c-(b-a)Zq step)Y1=b;k<c;k++H6 k+step<lo[Xu]||k+step>hi[Xu])Yc Zd fourPrec(W3;Ck fourApply(Jz;Zc temp Z3;Z4 p=Ju;Bm(p+a,p+b,temp);Bm(p+c,p+d,Hq)Qu+a+(d-c),p+b,(c-b)*Y9);Bm(temp,Hq,p+d-(b-a));Bm(Hq,Hq+(d-c),p+a);s.W7(a,d-1);}Wk Q3(J7){Zd Xw==2?fourFeas(W3:Xw==0?feasibleBlock(W3:L8(W3;}Z6 Yu applyMove(Yh Y8 Xw==2)fourApply(W3;Vl Xw==0)applyBlock(W3;Y6 applySwap(W3;s.W6;}Ln deltaF(J7,Zc K2,Za Z1=Ui Y8 K2==0)Zd-Cl)Ki*Xy;Vk v=dlogqFast(s.G,Yf,Cl)Jd*0.001)-Z1*Cl)Ki*Xy-Cl)Jf*2e-6;Zd(H9+Ki>B&&Ki>0)?-Z9:v;}Vf C2(B6,Zc K2 Wr sum=B4 cnt T5 it=0;it<4000&&cnt<600;it++){Hs,K2)Zq d<0&&isfinite(d)){sum+=-d;cnt++;}}Zd cnt?(sum/cnt)/0.9:1e-6;}Ze Zo K3;Vf U4=-Z9;Jb Q4;Yd Yp(Yw
Y8 Q4)Zd;if(H9>B)Zd;Za f=s.F(Hy f>U4){U4=f;K3=s;}Ck budgetPhase(Zk,Va,Lo){Zo Bo=s;Za T0=C2(s,Ve,0),T=T0,Ux=Ui/T,Xz=Zv Zi long it=0;H9>B;it++Y8(it&255)Lm Wr t=Zv Zq t>Z0)Xi Za Vc=(t-Xz)/Xk 1e-9,Z0-Xz);T=T0*pow(1e-4,Vc);Ux=Ui/T;}Hs,0)Zq d<0&&Qe>=fastAccept(d*Ux)Tt!Q3(W3)Zf Vs Zq H9<Bo.Xb)Bo=s;}s=Ls(Bo);}Ys Zn{Ze V3 X9=1000000;Yq U5=Zp Zc X6=0,Y7 Z3={},D Z3,U6 Z3;alignas(32)X7 LOK[528],HIK[528],Xf[528];Yu adjust(Yw){Yk<Hm Yb&w=U6[Xu];w=Vr w+(D[k]?2:-1),4,20);}Ww s);Yk<Hm)Y7[W1=Y7[k]+D[k];X6=Y7[N];}Vj Xd(Zc v,C8){Zd Xk{0,V5-k,k-Vw});}Yu refresh(Yw,C8 C7=Xu;LOK[k]=V5-k;HIK[k]=k-Vw;Xf[k]=U6[v];D[k]=Xf[k]*Xd(v,k);}Yu Ww Yw){Yk<Hm)Lu,k)Wo Vy(Zh V9&m)J8 X6?Y7[Tq]-Y7[V7]:0;}Hi Reject>Yq run(Zc Q5,Zc to,Zc sh,Zc&Xo,Reject&U7)Zh{Zb j0=Q5;j0<=to;j0+=16 Yb mx=0,sum=Pb(j0+15<=to){Zb j=j0;j<j0+16;Cv;}}Y6{Zb j=j0;j<=to;Cv;}Vh mx>8)Yc Xo+=sum;if(U7(Xo))Yc}Yr}Hi Reject>Zc Vo(J7,Zc Tc,Reject U7)Zh{if(U5)Zd 0;Ua a=V7,b=Jg,c=V4;if(Xw==2 Yb j=m.j,d=c+1,z=-Tc Zq!run(a,b-1,d-b,z,U7)||!run(j,c,a-j,z,U7)||!run(b,j-1,d-j-b+a,z,U7))Zd X9;Zd z;Vh Xw Yb V6[c],u=Xd(x,c),v=Xd(y,a)Zq Xk Ka>8)Zd X9;Zd Xf[a]*u+Xf[c]*v-D[a]-D[c]Wo Xo=-Tc;if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)Zd X9 Zq!run(a,b-1,c-b+1,Xo,U7)||!run(b,c,a-b,Xo,U7))Zd X9;Zd Xo;}Yu Td(J7,Zc Xo Y8 U5)Zd;Ua was=X6;X6+=Xo;Ua a=V7,c=V4;if(Xw==1){Lu,a);Lu,c)Lt Y1=a;k<=c;++k)Lu,k)Zq X6){Y1=was?a:0;k<=(was?c:H1);++k)Y7[W1=Y7[k]+D[k]Zq was&&Xo)Y1=c+2;k<=N;k++)Y7[k]+=Xo;}}};Vf rent;Ze Vk blend=0.253,alive=1.29,valuePrice=1.16;Ze Vk drop=2.4;Yd rerank(Yw,Zc u Yb i=Kj,Yv=H7 r=1./(Up)Vn Wg[24],Vi=0.002+100.0*Yf;Zc*Qq=Cy.data()+24*u;Zb v:X8[u]Yb j=V0,p=Ug(j-1)Vn join=sv(Ka*Yf Uu(Ka,lost=sv(p,v)*Yf Uu(p,v)Xc dv=W0(v,i+(i<j)),du=W0(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yn[j]T3[T4],pm=Yx[j]B1[T4];dCv=Jh*pm-Ub*om;dCu=om*Bc[u]-pm*O[u]Lt{ll om1=Yn[T4]T3[j+1],pm1=Yx[T4]B1[j+1],om2=Yn[i]T3[j],pm2=Yx[i]B1[j];dCv=om1*Ub-pm1*Jh;dCu=O[u]*pm2-Bc[u]*om2;}Za penV=Vi*Y0 0.5,0.06*dv)+Vr 0.65*Za(dCv)Pp)Vn penU=Vi*Y0 0.5,0.06*du)+Vr 0.65*Za(dCu)Pp)Xc entry=((penV<=penU?2:1)<<16)|v;Za forgone=p<0?0:lost-Ci[p]Vn Xn=join-rent*Tr-Ta*forgone-(1-Ta)*L9[v]*Q1-Y0 penV,penU)-Vi*(0.25*abs(i-j)/N)Zq p>=0)Xn-=Q2*Vi*(Bn[p]/16.0)Zq v==X8[u].X0())Xn+=.35*Vi;Za z=join*r,reg=z-(L9[v]+Ci[u])*r,di=abs(T4-j),fee=r*Tr Vn pu=dCu*(r*Xy),pv=dCv*(r*Xy)Vn Lh=Vr Y0 pu+.1*du,pv+.1*dv),-1.,3.)Vn Hx=.29*Y0 8.,.2*Y0 du,dv))-.74*B7.2*du)-.54*B7.2*dv)Vn Li=1.9*z+3.02*reg-1.16*Xk 0.,reg)-1.18*forgone*r-1.37*B7 fee);Li+=Hx-.4*Y0 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X8[u].X0());Li-=alive*(p>=0?Bn[p]/16.:0.);Li-=valuePrice*(.39*Vr pu,-1.,3.)+.25*Vr pv,-1.,3.)-.24*Vr Y0 pu,pv),-1.,2.)+.71*Lh+.51*Vr Lh,0.,2.));Xn=(1.-blend)*Xn*(r*4.9)+blend*Li-drop*(T4==j)Xc k=Yv++;Y5 k&&Wg[Pj<Xn){Wg[k]=Wg[Pj;Qq[k]=Qq[Pj;--k;}Wg[k]=Xn;Qq[k]=entry;}}Vf initialExtraPrice(Yw Wr sum=Bf;Wy)sum+=abs(Za(Jh)*Yx[N]-Za(Ub)*Yn[N])*Xy;Zd Vr 0.003*N/(sum+0.1),0.45,4.0);}Vj tableQ Z3[32],slotsQ[25][32];Ze Zj Zl Lp;Yd fillQ(Zc u,Zr sh Yb cs=Y0 sh,(Zr)J0[u]);Z7<32;++i Yb h=slotsQ[cs][i];Lx[i]=cs?Cy[u*24+h]:u;}Ck initQ(Zr sh){Z7<=N;i++)Zl[i][N]=Zl[N][i]=0;Y1=1;k<=24;++k Wr prob=0,g=B4 j T5 i=1;i<=k;++i)g+=Ui/i;Z7<k;++i){prob+=g/k;g-=Ui/(T4);Y5 j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Yo++u){fillQ(u,sh);Wy)Zl[Wd=(sr(Ka&Vg+((sr(Ka Vv<<19);}}Vj oldP=2,GAP=6,coalP=3;Wk quick(B6,V9&m){Zu r=Vd Xc u=Je Zu(Zj(r))*N)Wx Zq Zc(r>>Ke(r H0 Vq)*na)H0];Vl(r&3)Lm&&Wt)u=BADA[((r H0 Vq)*Wt)H0]Xc id=0,x=Kj,e=Lx[(r>>35)&31]Xc v=e Vq;if(Je r>>47
)&7)<oldP Cn){id=((r>>56)*Qm)>>8;Qw[id]Zq v<0||Ug(x+1)==v){id=Y4.alternative(u,id,(r>>4)&255);Qw[id La}e=v Wo y=V0 Zq Kk Yq X2=x<y;Yq X3=((e H0)&&((r>>40)&3))?Yq(e Vv:Yq(r>>42&1)Xc Jm=1+Je(r>>50 Vq)*GAP)>>14)Zq Je r>>43)&7)<coalP)Jm=X3?V2[v]:Uj[u];{if(X3?(x+Zc(X2)<V5-8||x+Zc(X2)>Vw+8):(y-Zc(X2)<J9-8||y-Zc(X2)>Qj+8))Yc Vh!(e H0)&&oldP>Zc(r>>47&7)Cn Yb ref=id;Jm=Pd(X3){Y5 y+Jm<N&&Y4.Yt[Z2[y+Jm-1]][ref]==Z2[y+Jm])++Jm Lt{Y5 x>=Jm&&Y4.Yt[Z2[x-Jm]][ref]==Z2[x+1-Jm])++Jm;}}Zc z=X3?y+Jm:x+1-Jm;Zc a=V7=X2?Y0 x+1,C9,z)):y;Zc b=Jg=X2?(X3?y:x+1):Y0 x,Xk y+1,z))Xc c=X2?Xk y,Y0 N,z)):x+1;V4=c-1;Zc i=a?Z2[a-1]:N,j=Z2[b-1],k=Z2[c-1],A=Z2[a],D=Z2[b],C=c==N?N:Z2[c];Zj g=Zl[i][D]+Zl[j][C]+Zl[k][A],h=Zl[i][A]+Zl[j][D]+Zl[k][C];Jd=Zc(g&Xl-Zc(h&Xl;Jf=Zc(g Jj-Zc(h Jj;Ki=(Yn[c]T3[b])*(Uv)-(Yx[c]B1[b])*(Uo);Yr}Vj crossed Z3[6],xc Z3,scan;Vf term,Jn;Ze X7 Lj Lp;Z6 Zc Bp(Yw,Zc a,Zc c Jc=Z2[a-1],v=Z2[c-1],V6[c];Zd Lj[u][y]+Lj[v][x]-Lj[u][x]-Lj[v][y];Ck pairCuts(Yw,Zc u Yb a=Kj+1,n=0,k[6]Zq a<N)Zb z=0;z<J0[u];z Hz b=Yj[Cy[24*u+z]Vq]Xc d=abs(b-a)Zq!b||d<2 Xt v=Z2[b-1],V6[b]Xc A=W0(x,b)+W0(y,a)Xc B=W0(u,b-1)+W0(v,a-1)Xc g=Bp(s,W2-Zc(term*28000*Cl(d)/N+.16*Y0 9,Y0 A,B)))Hy n>=6&&g<=k[5]Xt t=Y0 n,5);Y5 t&&k[Pk<g)k[t]=k[Pk,Hn[t]=Hn[Pk,--t;k[t]=g;Hn[t]=y;n=Y0 6,n+1);}xc[u]=n;}Wk braid(Lb,Zc Yz,Zc C1 Jc=U0(N),x=Kj+1 Zq!xc[u]||x>=N)Lq y=Yj[Hn[U0(1+U0(xc[u]))]]Zq x>y)Qi(x,y)Zq!x||x+1>=y)Lq a=0,b=0,c=0,d=H7 Z5=-1e99;Yy<scan;j++){Zu w=Kb Xc i=1+Je(w Wx*Yz)Wx Xc k=(w&15)<(Zr)C1?i:1+Je(w>>8 Vq)*Yz)H0)Xc A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zq!A||A<0||B>=C||D>=N Xt f=w&16?Bp(s,A,C):Bp(s,B,D);ll Xb=(Yn[D]T3[B])*(Yx[C]B1[A])-(Yx[D]B1[B])*(Yn[C]T3[A])Vn q=f-Xb*Jn;if(q>Z5)Z5=q,a=A,b=B,c=C,d=D,Ki=Xb;Vh!a)Ct;m.j=c;Z4 Ch=Ly Yb x=Pl,y=Z2[j-1],v=Us],w=Z2[j]Pt(y,w),t=sr(x,w)Pu;};Ch(a,c);Ch(b,d);Yr}Vf coins[4096];Vj multiK,nShift;Wk fan(Lb,Za Ux,Za Z1,Za slack,Za&Wh){Zu a=Kb,b=Kb Xc u=Je Zu(Zj(a))*N)Wx Zq Zc(a>>Ke(a H0 Vq)*na)H0];Vl!(a&3)&&Wt)u=BADA[((a H0 Vq)*Wt)H0]Xc i=Kj+1,e=Lx[a>>35&31],v=e Vq;if(Zc(a>>46&7)<oldP Cn){Qw[(a>>56)*Qm>>8 La e=v Wo j=V0 Zq i==j||i-1==j)Yc Yq X3=e H0&&(a>>40&3)?Yq(e Vv:Yq(a>>42&1)Zq X3?W0(v,i-(i>j))>8:W0(u,j-(i<=j))>8)Lq x=i==N?N:Us],y=!j?N:Z2[j-1];ll q=Yn[j]T3[i],p=Yx[j]B1[i]Vn P=Xy*Z1*p,Q=Xy*Z1*q;Zc Jm=Zc(a>>43&7)<coalP?(X3?V2[v]:Uj[u]):1+Je(a>>50)*nShift)>>14)Xc mn=i<j?(X3?j+1:0):j+1,mx=i<j?(X3?N:i-1):i-Pd(mn>mx)Lq k=X3?Y0 mx,j+Jm):Xk mn,i-Jm);Zj l=Zl[Wd,h=Zl[u][x]+Zl[y][v];Vk Vi=Yf*Jl;Za th=1/Ux,Z5=B4 kept=-1;Zb t=0;t<multiK;t Hz w=k+(X3?t:-t)Zq w>mx||w<mn)w=X3?mn+t-1:mx-t+Pd(w<mn||w>mx)Xi Zc o=w?Z2[w-1]:N,d=w<N?Z2[w]:N;Zj ge=l+Zl[y][d]+Zl[o][x],Tc=h+Zl[o][d]Xc dg=Zc(ge&Xl-Zc(Tc&Xl,dr=Zc(ge Jj-Zc(Tc Jj Vn Jo=coins[b&4095]*th;Za z=slack+dg*Vi-dr*2e-6-(Yn[w]T3 Ku*P+(Yx[w]B1 Ku*Q+Jo;if(z>Z5){Z5=z;Wh=Jo;kept=w;Jd=dg;Jf=dr;Xi}b>>=12;Vh kept<0)Yc k=kept;V7=Y0{i,j,k});V4=Xk{i,j,k})-1;Jg=i+j+k-V7-V4-1;Ki=(Yn[k]T3 Ku*p-(Yx[k]B1 Ku*q;Yr}Vj maxBlock,extendC;Jb lift(Yh,Zn&w,Za Jo,Un,RNG&r Xh=Tq;Yq Xg=b-a<c-b;if(Y0 b-a,c-b)>4||c-a<3)Yc Zu keep[8]={};Z4&Qq=Xg?L3:L2;Z4 Ch=Xx v H8*p=&Qq[Lf*v]Uf z=0;z<Lf;z++)keep[z]|=p[z];}Xc l=Xg?b:a,h=Xg?c:b;Y1=Xg?a:b;k<(Xg?b:c);k++)Ch(Xu)Xc p Z3,t Z3,n=0,f=0;Yq spread=extendC&&U0(16)<extendC;Zc Q6=-1;Zb d=0;d<h-l;d Hz k=Xg?l+d:h-d-1,x=Xu;Yq force=keep[x>>6]>>(x&63)&1 Zq!force&&spread&&k==Q6){force=Kh Ch(x);Vh force Y8 n>=maxBlock)Yc t[n++]=x;if(spread&&((Xg?V2[x]:Uj[x])>1))Q6=k+(Xg?1:-1)Lt p[a+f++]=x;Vh!n||!f)Yc if(Xg){Bm(Lv+a,Lv+b
,p+a+f);Bm(t,t+n,p+c-n)Lt{Te(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Bm(Lv+b,Lv+c,p+a+n)Wo dg=0,de=0,Vo=-w.Vy(m),u=Ug(a-1),v=u;ll po=Yn[a],dc T5 i=a;i<=c;i Hz x=i==c?Ug(c):p[i],y=Ug(i);Zj j=sr(u,x),k=sr(v,y);dg+=Zc(j&Vg-Zc(k&Vg;de+=Zc(j Vv-Zc(k Vv;u=x;v=y;if(i==c)Xi Zc d=W0(x,i)Zq d>8)Yc Vo+=d*w.U6[x];dc+=(po-Yn[Yj[x]])*Bc[x];po+=O[x];Vh H9+dc>B||dg*Jl*Yf-de*2e-6-Z1*dc*Xy+Jo<=Zw*Vo)Yc Bm(p+a,p+c,Lv+a);s.W7(a,c-1);H9+=dc;s.Gi+=dg;s.Ei+=de;s.H2;w.Td(s,m,Vo);Yr}Vf Bq[65536],therm,baseNoise;Vj lenG,keepG;Jb heatBath(Lb,Za Ux,Un,Za&Wh Yb a=(Wt&&U0(4)Lm)?(Yj[T6]+1)%N:U0(N)Xc Wq=Y0 N-a,U0(16)<keepG?V2[Z2[a]]:1+U0(lenG))Xc b=a+Wq,V6[b-1],lo0=0,hi0=N-Wq;Zb i=a;i<b;i++Jc=Us];lo0=Xk lo0,J9-i+a);hi0=Y0 hi0,Qj-i+a)Uf v:Qg[u]H6 V0<a)lo0=Xk lo0,V0+1);Vm[u]H6 V0>=b)hi0=Y0 hi0,V0-Wq);Vh lo0>hi0)Lq l=Ug(a-1),h=Ug(b);Z4 Xn=Ly){Zj z=sr(i,j);Zd Zc(z&Vg*Yf*Jl-Zc(z Vv*2.e-6;}Vn Q1=Z1*Xy*(Uv),beta0=Z1*Xy*(Uo)Vn c0=Xn(l,x)+Xn(y,h)-Xn(l,h)-Q1*Yn[a]+beta0*Yx[a];Zr Vu=Kb Vq;Za T=therm/Ux,ss=B4 Qp=-1;Za Z5=c0+T*baseNoise*Bq[Kb Vq]-Y0 2.e-3,Zw*8);Y1=lo0;k<=hi0+Wq;k++Y8(k>=a&&k<=b)||(k<a?k:k-Wq)<lo0||(k<a?k:k-Wq)>hi0 Xt i=Ug(k-1),j=Ug(k)Vn z=Xn(i,x)+Xn(y,j)-Xn(i,j)-Q1*Yn[k]+beta0*Yx[k]Vn nx=Bq[(Vu+k)Vq]*T;if(z+nx>Z5)Z5=z+nx,Qp=k,ss=nx;Vh Qp<0)Yc V7=Y0 a,Qp);V4=Xk b,Qp)-1;Jg=Qp<a?a:b;Wp;Wh=Xk 0.,ss);Yr}Vj invK,invQ Z3[12],nr Z3;Yd Ut{Ya v Hz n=H7 Qh[12];Ye{if(Xf[Wd<-1e6 Wm x=Xf[Wd-Q1*Ci[u]Xc t=Y0 11,n)Zq n==12&&x<=Qh[11])Zf Y5 t&&x>Qh[Pk)Qh[t]=Qh[Pk,Tu[t]=Tu[Pk,t--;Qh[t]=x;Tu[t]=u;n=Y0 12,n+1);}nr[v]=n;}}Vj layers;Vf Tf,Lk,recovery;Vf weightR,limitR,pruneR,Tg;Ze array<ll,3>oldKey[24];Vj W8;Vj tick,Br;Vf caution;Vj dead Lp;Vj nextK,stepK;Z6 Yu turn(Kv,Zh V9&m,Zc Xo Y8 w.U5){Vs;Zd Wo*Ps(t,p,Y9*x)Qu,T7;Qo(p+y,Cf+y,p,Y9*x);Qo(p,t,Y9*y)Wo was=w.X6;w.X6+=Xo;Zc Xz=was?Pe[V7]:0;ll o=Yn[V7],r=Yx[V7];Y1=V7;k<=V4;k Hz v=Xu;Z4&z=data0[v];V0=k;Yn[W1=o+=z.o;Yx[W1=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Xf[k]=w.U6[v];w.D[k]=b*C9,Xk l,h));Pe[W1=Xz+=w.D[k];Vh w.X6 Y8!was)fill(Pe+1,Pe+V7+1,0)Zq!was)fill(Pe+V4+2,Pe+N+1,Xz);Vl Xo)Y1=V4+2;k<=N;k++)Pe[k]+=Xo;}s.W6;}Jb Th;Jb Ll(Kv,Zh V9&m,Za room,Un,Zc Ws Y8 Ws==W8)Th=Zp Zc Tc=w.Vy(m);oldKey[Ws]={H9,s.Gi,s.Ei};Z4 no=[]Wl{Yc}Xc v=Pm,m,Tc,no)Zq v==w.X9)Yc turn(s,w,m,v);room-=v*Zw;Zc cuts[3]={V7,V7+Tq-Jg,Tq}Xc g=-1;Za low=1e5;Y1:cuts)if(k&&k<N Yb x=Z2[Pj,y=Xu Lc Vn z=Cb-.002*((e Jj*Jl)-Ci[x]-L9[y]Zq z<low)g=k,low=z;Vh g>0 Jc=Z2[g-1],v=Z2[g]Xc limit=Y0 J0[u],stepK)Xc n=Y0 invK,nr[v])Vn Z5=Ws?-Lk:0.,remain=H7 Bs=Ws?-Lk-limitR*Tg:0.;Za ceiling=Ws?pruneR*Tg:0.;V9 more,C3;Zc arg1=N,arg2=N;Zh Yq branch=Ws&&!Th;Za Xv=Z5,K4=0.;Zc Jp=limit+n;Zc trials=Jp?nextK:B4 z0=0,Wq=1;Zc a0=Z2[g-1],b0=Z2[g];Zj Tc=Zl[a0][b0]Uf t=0;t<trials;t+=2 Yb z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;Zc i=g,j=g;if(z<limit)j=Yj[Cy[u*24+z]Vq];Y6 i=Yj[Tu[z-limit]]+1;Zc Jm=Wq Zq++z0==Jp)z0=0,++Wq;if(i==j||i==j+1 Xt a=Y0 i,j),b=Xk i,j)Xc xi=i==g?a0:Pl,yi=i==g?b0:i==N?N:Us],xj=j==g?a0:j?Z2[j-1]:N,yj=j==g?b0:Z2[j];Zj one=Zl[xi][yj],two=Tc+(i==g?Zl[xj][yj]:Zl[xi][yi]);ll po=Yn[i],pp=Yx[i],O2=Yn[j]-po,P2=Yx[j]-pp;Zc k0=i>j?Xk a+1,b-Jm):C9,a-Jm),k1=i>j?Y0 b-1,a+Jm):Y0 N,b+Jm)Pq k=X3?k1:k0;if(k==a||k==b)Zf V9 h;Zc L=h.a=Y0 a,k),D=Xk b,k),C=h.b=a+b+k-L-D;h.c=D-Pd(L==V7&&D-1==V4&&C==cuts[1]Tt!w.U5&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8)Xt xk=k?Z2[Pj:N,yk=k<N?Xu:N;Zj A=one+Zl[xj][yk]+Zl[xk][yi],Z=two+Zl[xk][yk];h.dGi=Zc(A&Xl-Zc(Z&Xl;h.dEi=Zc(A Jj-Zc(Z Jj;h.dC=(Yn[k]-po)*
P2-(Yx[k]-pp)*O2;Za rem=room+h.dGi*Jl*Yf-Kn*h.dEi-h.dC*Z1*Xy;Zc d=w.Vy(h)Zq rem+Zw*d<=Bs Xt p=Pm,h,d,Xx z){Zd rem<=Zw*z+Bs;}Hy p==w.X9||rem<=Zw*p+Bs Wm Kf=room+deltaF(s,h,1,Z1)Vn K5=Kf-Zw*p;if(K5<=Bs)Zf array<ll,3>Wg{H9+h.dC,s.Gi+h.dGi,s.Ei+h.dEi}Xc ix=Ws;Y5 ix<=W8&&oldKey[ix]!=Wg)ix++Zq ix<=W8 Tt K5>0 Y8!Y2,h))Zf turn(s,w,h,p);Yr}{Z4 weak=Xx x,Zc y Y8 x==N||y==N)Zd 0.;Za q=Ci[x]+L9[y]Lc;Zd q-Cb+.002*((e Jj*Jl);}Vn opt=Xk{weak(xi,yj),weak(xj,yk),weak(xk,yi)});K5+=Y0 ceiling,weightR*opt)Zq K5<=H4 Xt x=Z2[L],y=Z2[D-1]Zq tick-dead[x][y]<Br)K5-=caution*Tg;if(K5<=H4||!Y2,h)Tt K5>Z5 Y8 branch)C3=more,Xv=Z5,K4=remain;Z5=K5;more=h;remain=Kf;arg1=x;arg2=y;}Vl h.a!=more.a||h.b!=more.b||h.c!=more.c){C3=h;Xv=K5;K4=Kf;}Bs=Xk Bs,H4-ceiling);}}Vh more.b Y8 Ll(s,w,more,remain,Lw,Ws-1))Yr dead[arg1][arg2]=tick;if(C3.b&&!Th){Th=Kh if(Ll(s,w,C3,K4,Lw,Ws-1))Yr}}}V9 inv;inv.a=V7;inv.c=V4;inv.b=cuts[1];inv.dC=-Ki;inv.dGi=-Jd;inv.dEi=-Jf;turn(s,w,inv,-v);Yc}Ys Survival{Zc H5=0,n Z3,X1 Z3;Yu Td(Yw){++H5 Qf Jc=Xu,v=Ug(k+1)Zq n[u]&&X1[u]==v)n[u]++;Y6 n[u]=1,X1[u]=v;}}Za strength Y3 J8 n[a]&&X1[a]==b?B7 Za(n[a])/Xk H5,1)):0.;}}U8;Ys Trellis{using U64=Zu;Ze V3 M=3841,H=8192,K=12288,J=4096;Ys Arc{J2 v,Q6;Pc Front{Zc tail,Yt;Za score;Pc Set{U64 Wg;Zc head;ll U9;U64 sig;Pc Map{Set Wu[M+1]Xc Yv=B4 Qq[H]={};X7 Wv[4][J],Yt[4][M+1];Yu Ww){Yv=0;memset(Qq,0,sizeof(Qq));memset(Wv,0,sizeof Wv)Wo slot(U64 x){Zr g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Y5 Qq[g]&&Wu[Qq[g]].Wg!=x)g=(g+1)&(H-1);Zd g Wo Ch(U64 x,U64 sig=0 Yb&i=Qq[slot(x)]Zq!i){i=++Yv;Wu[i]={x,-1,0,sig};Ud<4;b++H8&w=Wv[b][(sig>>(b*12))&(J-1)];Yt[b][i]=w;w=i;}}Zd i;}}tables[2];Front line[2][K];Arc choice Z3[K];X7 p[M]Z3;U64 Wg[512],Qy[M],tag Z3,K6[M]Xc n=B4 Bt=3840;Za Xz=0.283,Yt=Xz;Trellis(){RNG r(93979)Uf z=0;z<512;z++){Wg[z]=(Kb&~511ull)|z;if(z<505)tag[z]=Kb&~(U64(J-1)<<((z&3)*12));}}Yu save(Yw,Za Vc Y8 Vc<Yt||n>=Bt||n>=M-1)Zd;copy_n(Ju,N,p[n++]);Yt+=(.985-Xz)/Bt;}Yu solve(Zk,Za Ti,Zc Wa=0,Za Z1=1.){copy_n(Ju,N,p[n])Xc r=n+1-Wa;Uq(Qy,r,0);Uq(K6,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->Ww);x->Wu[x->Ch(0)].head=0;u[0]={N,-1,0}Vn Wi=Yf*Jl;Za Z5=We;Zc end=-1,idx=-1;Za Wh=0;Z4 w=[&]Y3{Zj h=Ca;Zd(h&Xl*Wi-(h Jj*Kn;}Xc by[M]Qf Pr y->Ww);Yy<r;j Hz v=p[j+Wa][k];Qy[j]^=Wg[v];K6[j]^=tag[v];by[j]=y->Ch(Qy[j],K6[j])Wo q=B4 ref=Xu,Q2=k?Z2[Pj:N;Wh+=w(Q2,ref)T3[k]*Bc[ref]*Xy*Z1;Zb h=1;h<=x->Yv;h++){Set&Q5=x->Wu[h]Zq Q5.head<0)Zf Ud<4;b++)Zb t=y->Wv[b][(Q5.sig>>(12*b))&(J-1)];t;t=y->Yt[b][t]){U64 Xo=Q5.Wg^y->Wu[t].Wg;Zc z=Xo&511 Zq(z&3)!=b||z>=N||Xo!=Wg[z]||lo[z]>k||hi[z]<k Wm Kf=-1e30;Zc arg T5 i=Q5.head;i>=0;i=u[i].Yt Wr f=u[i].score+w(u[i].tail,z)Zq f>Kf)Kf=f,arg=i;}Kf-=Q5.U9*Bc[z]*Xy*Z1;Set&to=y->Wu[t];to.U9=Q5.U9+O[z]Zq q>=K)Zf choice[k][q]={(J2)z,(J2)arg};v[q]={z,to.head,Kf};to.head=q;if(t==by[r-1]Yb X1=k+1<N?Z2[W1:N;Za f=Kf-Wh+w(z,X1)-w(ref,X1)Zq f>Z5)Z5=f,end=k,idx=q;}++q;}Vh!q)Xi Qi(Ka;Qi(x,y);Vh end<0)Zd;Z4 Cj=Z2;Y1=end;k>=0;k--H8 a=choice[k][idx];idx=a.Q6;Cj[k]=a.v;Vh X5(Cj)&&scoreF(Cj)>s.F()+We Y8 fullCost(Cj)<=B)s.Ww Cj),Yi Vl Z1<2.5&&Zv<Ti)solve(s,Ti,Wa,Z1==1.?1.5:2.5);}}};Ze Trellis net;Ys Flow{Zu known Z3[8]={};X7 Q6 Z3={},Lh Z3={}Xc periods=H7 turn=1.,nov=1.,response=1.,switched=-1.;Yu observe(Yw,Za Xp Yb dif=0,Ch=0,dist=0 Qf Jc=Xu,v=k==H1?N:Z2[W1;Zu&Qq=known[u][v/64],h=Qc(v&63);dif+=v!=Q6[u];Ch+=!(Qq&h);Qq|=h;dist+=Y0 12,abs(Lh[u]-k));Lh[u]=k;Q6[u]=v;Vh++periods==1)Zd;Za z=dif+.03*N;turn+=.2*Cl(dif)/N
-turn);nov+=.2*(Ch/z-nov)Vn movement=Vr dist/(9.*z)-(1.23-.46*Xp),-.55,.55);response=exp(0.5625*movement)Vn detect=nov;if(switched<0&&Xp<Tf&&Xp>=.18&&detect<0.07){switched=Xp;Tf=Xp;}}}Kx;Ys Pivot{Zc mode=1,extent=12,outer=5;Zc every=2048,C1=5;Za heat=.35,Xz=.28;Ys Option{ll Xb;Za Wg;Zc cut,K5,risk,Xo;Pc List{Option a[16]Xc n,edge;Yu put(Option q Yb j=n++;Y5 j&&a[j-1].Wg<q.Wg)a[j]=a[j-1],--j;a[j]=q;}Pc Pick{V9 m;Zc mid=0,Xo=H7 Xn=0,Wg=0;};Vf jitter(Za amp,Zr C0,Zc u,W4 amp*Bq[((C0^Zr(u*509+v))*0x9e3779b9u)H0];}Yq choose(Yw,Zh Zn&w,Zc h,Un,Za Jo,Za scatter,Zr C0,Pick&Cj){List X2[41],Xg[41]Xc sizes[2]={};Vk Wi=Yf*Jl;Zh Yq clean=Be+s.G>=1.;Ua f=Z2[h-1],t=Z2[h];Zr Bl=Zl[f][t]Pq n=X3?N-h:h;Z4 groups=X3?Xg:X2;Zb Q7=0;Q7<=Y0 n-1,extent);Q7 Hz i=X3?h+Q7:h-Q7;Zc u=X3?Us]:Pl Zq W0(u,h-1+X3)>8||(!Q7&&mode==2))Zf Z4&q=groups[sizes[X3]];q.n=0;q.edge=u Zq!Q7)q.put({0,0,h,0,0,0});Y6 Zb Wq=1;Wq<=Y0 n-Q7,outer);Wq Hz c=X3?i+Wq:i-Wq;V9 m;V7=X3?h:c;Jg=i;V4=(X3?c:h)-1 Zq!Y2,m))Xi Zc Xo=Pm,m,w.Vy(m),[]Wl{Yc}Hy Xo==w.X9 Xt p=c?Z2[c-1]:N,d=c<N?Z2[c]:N;Zr Tc=Zl[p][d]+Zl[Pl][Us]];Zr Li=X3?Zl[p][t]+Zl[Pl][d]:Zl[p][Us]]+Zl[f][d]Xc g=Zc(Li&Xl-Zc(Tc&Xl,r=Zc(Li Jj-Zc(Tc Jj;ll money=(Yn[Tq]T3 Ku*(Yx[i]B1[V7])-(Yx[Tq]B1 Ku*(Yn[i]T3[V7]);q.put({money,g*Wi-r*Kn-money*Z1*Xy-Xo*Zw,c,g,r,Xo});Vh q.n)++sizes[X3];}}Xa<sizes[0];a++)Ud<sizes[1];b++H8&x=X2[a];Z4&y=Xg[b]Xc u=x.edge,v=y.edge Zq(u==f&&v==t)||(mode==3&&u!=f&&v!=t))Zf Zr e=Zl[Wd Xc g=Zc(e&Xl-Zc(Bl&Xl,r=Zc(e Jj-Zc(Bl Jj Vn C4=g*Wi-r*Kn+Jo;Za noise=jitter(scatter,C0,Ka Vn Qx-1.e-12;Z7<x.n;i++H8&l=x.a[i]Zq clean&&l.Wg+y.a[0].Wg<cutoff)Xi Yy<y.n;j++H8&z=y.a[j]Zq clean&&l.Wg+z.Wg<cutoff)Xi V9 m;V7=l.cut;V4=z.cut-1;Jg=Kj+1;m.j=V0;Jd=g+l.K5+z.K5;Jf=r+l.risk+z.risk;Ki=l.Xb+z.Xb;Zc Xo=l.Xo+z.Xo;Za d=Uc,1,Z1)-Zw*Xo;if(d+Jo<=0 Wm X6=d+Jo+noise;if(X6>Cj.Wg)Cj={m,h,Xo,d,X6},Qx-1.e-12;}}}Zd Cj.mid!=0;Ck apply(Kv,Zh Pick&Cj H8&m=Cj.m;Zc h=Cj.mid;Z4 b=Lv Zq Jg<h)rotate(b+V7,b+Jg,b+h)Zq m.j>h)rotate(b+h,b+m.j,b+Tq);T8 s.W6;w.Td(s,m,Cj.Xo);}Yq drive(Kv,RNG&r,Za Ux,Un Yb h=1+U0(H1)Zq Wt&&U0(8)<C1)h=Y0 H1,Yj[T6]+1);Pick a;Zr C0=Kb Zq!choose(s,w,h,Lw,coins[C0&4095]/Ux,heat/Ux,C0,a))Yc apply(s,w,a)Zq!w.X6)Yi Yr}};Yd refreshValues(Yw){Xa<N;++a){B8=-1e9;Zb c:X8[a])B8=Xk B8,sv(a,c)*Yf Uu(a,c)-Ta*L9[c]);}Ck mirror(Kv,Zr Zs){Bg=!Bg;Qi(O,Bc);Qi(Qg,Bd);Qi(L2,L3);Te(topo.Ym,topo.Ql);X4 Yb l=lo[i];lo[i]=H1-hi[i];hi[i]=H1-l;Cd};Qi(Ci[i],L9 Ku;xc[i]=0;Yy<i;j++){Qi(SR[i*N+j],SR[j*N+i]);Qi(Lj[Um,Lj[j]Ku;Qi(tax[Um,tax[j]Ku;Qi(Xf[Um,Xf[j]Ku;Qi(dead[Um,dead[j]Ku;}}Zb t=0;t<Qm;t Hz a Z3;Uq(a,N,-1);Yg Yb Qw[t]Zq v>=0)a[v]=u;}Ye Y4.Yt[u][t]=a[u];}Y4.B5;Z4 flip=[&](Zo&x){Te(x.p.Ym,x.p.Ql);x.W7(0,H1);};Qi(V2,Uj)Zq U8.H5){Survival tmp{};tmp.H5=U8.H5;Uq(tmp.X1,N,-1)Kw Yb b=U8.X1[a]Zq b>=0)tmp.X1[b]=a,tmp.n[b]=U8.n[a];}U8=tmp;Vh Kx.periods Yb Tc Z3;Uq(Tc,N,N)Kw){Tc[Kx.Q6[a]]=a;Kx.Lh[a]=H1-Kx.Lh[a];}copy_n(Tc,N,Kx.Q6)Kw){Kx.known[a][N/64]&=~(Qc(N%64));Ud<a;b++H8&x=Kx.known[a][b/64];Z4&y=Kx.known[b][a/64]Zq((x>>(b%64))^(y>>(a%64)))&1)x^=Qc(b%64),y^=Qc(a%64);}}}flip(s);flip(K3);w.Ww s)Qf)Pe[W1=Pe[k]+w.D[k];Z7<Hj;i++)Te(net.p[i],net.p[i]+N)Xc lower Z3,upper Z3;Yg Yb a=J9,b=Qj Uf v:Qg[u])a=Xk a,V0+1);Vm[u])b=Y0 b,V0-1);lower[u]=a;upper[u]=b;}Vk local=.47,dis=.65,Xb=.72;Ye V8(Xf[Wd>-100. Yb i=Kj,j=V0;Z4 penalty=Xx a,C8,Zc d Yb Qp=k-(d<k)Vn charge=Za((Yn[k]T3[d])*Bc[a]-(Yx[k]B1[d])*O[a])*Xy;Zc Jm=C9,Xk lower[a]-Qp,Qp-upper[a]));Zd Xb*Vr charge,-.4*Tg,2.*Tg)+dis*Tg*B7.24*Jm
);}Vn fee=Y0 penalty(u,j,i),penalty(v,T4,j));Xf[Wd=sv(Ka*Yf-Kt(Ka-.075*Tr-local*(fee+Tg*.55*abs(i-j)/N);}Jk;Jw;}Ze V3 archEvery=32,archLen=5;Ze constexpr Za archStart=.29,archHeat=1.3;Jb arch(Kv,RNG&r,Za Ux,Un Jc=U0(N)Zq Wt&&U0(3)Lm)u=T6 Xc v=Lx[U0(32)]Vq;if(U0(3)Lm&&nr[u]){v=u;u=Tu[U0(Y0 nr[v],5))]Wo b=Kj+1,c=V0 Zq b+2>c)Lq l=Y0 b,1+U0(archLen)),q=Y0 N-c,1+U0(archLen)Hy U0(2))l=Uj[u]Zq U0(2))q=V2[v]Xc a=b-l,d=c+q;if(a<0||d>N)Lq lo0=Xk{b+1,J9-4,V5-5}),hi0=Y0{c-1,Qj+6,Vw+5}Hy hi0<lo0)Yc ll L=Uo,R=Yn[d]T3[c],P=Uv,Q=Yx[d]B1[c]Xc V6[d-1],i=a?Z2[a-1]:N,j=d==N?N:Z2[d],f=Z2[b],t=Z2[c-1];Zr Ch=Zl[i][f]+Zl[t][j]+Zl[Wd;Zr sub=Zl[i][x]+Zl[u][f]+Zl[t][v]+Zl[y][j]Vn temp=archHeat/Ux;Za Z5=0;Pivot::Pick Cj;Zb h=lo0;h<=hi0;h Hz k=Z2[h-1],z=Z2[h];Zr A=Ch+Zl[k][x]+Zl[y][z],B0=sub+Zl[k][z];V9 m;Tv=b;m.j=c;V4=d-1;Jd=Zc(A&Xl-Zc(B0&Xl;Jf=Zc(A Jj-Zc(B0 Jj;Ki=(Yn[h]T3[b])*P-(Yx[h]B1[b])*L+(Yx[c]B1[h])*R-(Yn[c]T3[h])*Q;Za K4=coins[Kb&4095]*temp;Za raw=Jd*Yf*Jl-Jf*2.e-6-Ki*Z1*Xy+K4;if(raw+Zw*w.Vy(m)<=Z5)Zf V9 p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;Z4 no=[]Wl{Yc}Xc X2=Pm,p,w.Vy(p),no)Zq X2==w.X9 Xt Xg=Pm,p2,w.Vy(p2),no)Zq Xg==w.X9 Wm Xo=Uc,1,Z1)+K4-Zw*(X2+Xg)Zq Xo<=Z5||!Y2,p)||!Y2,p2))Zf Z5=Xo;Cj={m,h,X2+Xg,Xo,Xo};Vh!Cj.mid)Yc Pivot::apply(s,w,Cj)Zq!w.X6)Yi Yr}Ys Drift{J2 lag[32]Z3;Zc at=H7 ema=-1;Za observe(Yw,Zc n,Za goal,Zc Km,Za Tj,Za Q1 Yb different=0,index=at++%n;X4 Jc=Us],v=Ug(T4);different+=lag[index][u]!=v;lag[index][u]=v;Vh at<=n)Zd 1.;Za Bu=(different+.05*N)/(Km+.05*N)Vn ref=(N*(1.-exp(-Tj*8192*n*.46/N))+.05*N)/(goal+.05*N)Vn rel=Vr Bu/ref,.35,2.5)Zq ema<0)ema=rel;ema+=.17*(rel-ema);Zd pow(ema,Q1);}}drift;Yd anneal(Zk,Va,Lo,Za heat=Ui,Za mu0=Bf Y8 heat>.5&&N>=50)K1(Qn+s.G));Vk curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;Ua mode=1,Yz=4,C1=6;Vk factor=2.09,initprice=0.71,pEnd=0.747;scan=2;term=.6;Za qq=1./L7;Jn=29000/(qq*100+.002);W5){xc[i]=0;Yy<N;++j)Lj[Um=Zc(Jn*(qq*sv(i,j)-Kt(i,j)));}Jn*=Xy;Vk live=0.874,kept=1.4,rho=.27,Kz=.05;Za ema=-1;Zc hist Z3;X4)hist[Us]]=Ug(T4);Ua chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Za&d:Bq Wr u=(Zt(1048576)+.5)/1048576.;d=-log(-log(u));}weightR=.9;limitR=.5;pruneR=.7;Tg=Up;layers=7;recovery=2.18;nextK=30;stepK=5;Tf=.34;Vk grantW=0.76,gateW=1,radiusW=1.5;Ua freq=8;caution=.6;Br=17;Vk lose=2.52;invK=stepK;if(invK&&N>=50)Ut Vn Xp=0;Vk ramp=lose*1.875,pivot=.018;Ua liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Z7<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP=5;conf=1.5;Q2=.06;rent=.05;Zh Yq adapt=N>=20,Xq=heat>0.5;if(Xq){Qm=Y4.slot=0;Uq(V2,N,1);Uq(Uj,N,1);}Za Vi=0.001+38.0*Y0 0.01,Yf)Vn T0=adapt?Vi*(Xq?0.38:0.135):heat*C2(s,Ve,1)Vn Tend=adapt?Vi*0.055:T0*1e-4;Za Ux=Ui/T0,adj=Bf;long X1=H7 Xz=Zv,invDur=Ui/Xk 1e-9,Z0-Xz);Yi long Uy=0,Vb=0;Zn Hx;Zo peak;Za K8=-Z9;Zc arcs=0 Zi Zh Z4&Qq:Bd)arcs+=Zc(Qq Yl);Zh Zr Zs=N<50?0u:(4*arcs<N?6:13);Ua fq=15-mode;if(Zs)initQ(Zs);Yq K9=Hk&&H9<=B;if(K9){Uq(Hx.U6,N,4);Hx.Ww s);Hx.U5=Kh Ye if(J9||Qj!=H1)Hx.U5=Zp}Za control=Ui;Zc Wj=0;Vk extra=(Hk)?initialExtraPrice(s):Bf;Za Zw=Bf,Z1=Ui;Z4 Tk=[&](){K9=Zp if(!Wc)Zd;Z4 p=Qz(Z2)Zq X5(p)&&Uw<=B)s.Ww p);Y6 s=K3;Wc=0;Yi}Vn Jq=.625;Za Tl=.45;Za burden=0,K2=H7 wave=.34,wake=B4 pairA Z3,pairB Z3,paid Z3,np=0;Z4 clearWave=[&](Y8!Q4)Zd;Z7<np;i Hz a=pairA[i],b=pairB[i];SR[a*N+b]-=Zr(paid Ku<<17;Ca-=Zr(paid Ku<<19;}Q4=Zp np=0;L1.syncGE(Hy!Wc)Yi};constexpr Za sens=.92,goalTune=1.1,startLag=.28;V3 tau=
15;Ze Pivot dual;RNG pivotRng(Ve.s^0xabb195c18ULL)Zi;;Vb++Y8(Vb&255)Lm Wr t=Zv;tick=1+Br+Zc(Vb>>10)Zq t>Z0)Xi Za Vz=(t-Xz)*invDur;Za Vc=Vz;if(Zs Wr L6=Vz+.36*Vz*(1-Vz)Zq K9&&!Co)){burden+=.14*(Wc/Za(N)-burden)Vn relative=burden/(.002+2.3*exp(-8*L6))Vn lead=Vr.044*log(.2+relative),-.05,.1);K2+=.09*(lead-K2);}Vc=Vr L6+K2*B7(1-Vz)*6),Vz,1.);}Xp=Vc;if(Q4&&(Vc>=wake||Vc>=Tl||Vc>=Jq||Vc>=.965))clearWave(Hy K9&&!Q4&&Vc>=wave&&Vc<.925&&Vc+.01<Tl&&Vc+.009<Jq){wave=Vc+.036;wake=Vc+.007;Zc amount=Vr Zc(1.8e6/Ux),60,520);Y1=1;k<N;k Hz a=Z2[Pj,b=Xu Zq Bn[a]<8||pivotRng.Zz(10)Wm Cx=Ci[a]+L9[b]-B9+Kt(W2 Zq Cx<-.55*Tg)Zf pairA[np]=a;pairB[np]=b;paid[np++]=amount;SR[a*N+b]+=Zr(amount)<<17;Ca+=Zr(amount)<<19;}Q4=Kh L1.H2;Vh K9&&Vc>=Tl&&Vc<.956&&!(Vb&16383)){Tl+=.25;mirror(s,Hx,Zs);K8=-1e20;Z4 invert=[](Z4 Qq Yb Q6 Z3;Uq(Q6,N,-1);X4)if(Qq[i]>=0)Q6[Qq[i]]=i;copy_n(Q6,N,Qq);};invert(hist);Yk<Y0 tau,drift.at);k++)invert(drift.lag[k]);Vh K9&&Vc>=archStart&&!(Vb&(archEvery-1)))Yy<Xk 1,256/archEvery);j++)Uy+=arch(s,Hx,Ve,Ux,Lw)Zq K9&&dual.mode&&Vc>=dual.Xz&&Vc<.982&&!(Vb&(dual.every-1))&&dual.drive(s,Hx,pivotRng,Ux,Lw))++Uy;if(Hk&&Vc>=.08+U8.H5*.15)U8.Td(s)Zq Hk&&!(Vb&16383))Kx.observe(s,Vc)Zq Hk Y8!Hj&&Vc>=net.Yt){K1(Yf);Jk;}net.save(s,Vc);Vh Hk&&Vc>=Jq&&Vc<.975&&!U2){Jq+=.085;Zo b=K3;Za f=U4;net.solve(b,Z0,C9,Hj-960)Hy U4>f+We&&U4-s.F()+Zw*Wc>(Z1-1)*(K3.Xb-H9)*Xy){s=K3;if(K9){Wc=0;Hx.Ww s);}}Vh N>=20&&(Vb&16383)Lm Y8!Vb||(Vb&Vg==0)Jw;Vh Zs Y8 Co)Lm)updateCoalitions(s,Ve)Zq Xq&&(Vb&4095)Lm Wr f=s.F(Hy f>K8){peak=s;K8=f;Vh(Vb&Vg==0){Y4.save(peak);K8=-Z9;}Vh(Vb&511)Lm Jc=Je Vb>>8)%N);rerank(s,u);rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,Zs);fillQ((u+1)%N,Zs);Vh Xq)Z1=Ui+initprice*extra*Xk Bf,Ui-Vc/pEnd);Vl mu0>Bf)Z1=Ui+mu0*Xk Bf,Ui-1.2*Vc);Vh K9 Wr u=Vc/stopsoft;if(u>=Ui)Tk();Y6{if(Vb&&!Wc)++Wj;if(Vb&&Co)Lm){control=Vr control*exp(.10*(CH*.18-Wj/32.0)),.04,4.0);Wj=0 Zq!Hx.U5&&(Vb Vq)Lm)Hx.adjust(s);}Zw=Vi*.075*.25*control*pow(2.0/.075,u*u)*Vr 1.+K2*9,.66,1.75);}Vh adapt&&Vb&&Co)Lm Wr rate=(Uy-X1)/8192.0;Za decay=Zs&&Xq?fade:0.01;Za Tj=factor*(Zs?1.2:Ui)*(Xq?0.019:0.003)*pow(decay,Vc*(1+curve*(1-Vc))*cooldown)Xc changes=0;X4 Yb&h=hist[Us]],v=Ug(T4);changes+=h!=v;h=v;}Za goal=N*(1-exp(-kept*Tj*8192/N))Vn Bu=changes/(goal+.02)Zq Hk){Bu*=Kx.response;if(Vc>=startLag)Bu*=goalTune*drift.observe(s,tau,goal,changes,Tj,sens);Vh ema<0)ema=Bu;ema+=(Bu-ema)*rho;Za step=Vr-Kz*log(.025+live*ema+(1-live)*rate/(Tj+1e-6)),-.06,.06);adj=Vr adj+step,-1.8,Ui);X1=Uy;}Ux=Ui/(T0*pow(Tend/T0,Vc)*exp(adj));}Lk=recovery/Ux;V9 m;Za Wh=-Pd(Zs&&Vb%GRate==0 Y8!heatBath(Jv,Ux,Z1,K9?Zw:0,Wh))Zf}Vl Zs&&(Ve.s>>60)<(Zr)mode Y8!((Ve.s&7)?braid(Jv,Yz,C1):four(Jv,Yz,C1)))Zf}Vl Zs&&Je Ve.s>>60))<mode+fq Y8 Wl(Ve.s>>48&15)<chance Y8!fan(Jv,Ux,Lw*Y0 10,Wc),Wh))Zf}Vl!quick(Jv))Zf}Vl!propose(Jv,Zs)Wm d=Uc,1,Z1)Zq K9 Yb Tc=Hx.Vy(m)Vn Jo=Hw;Z4 rescue=[&]Cl bump Y8 Xw||Xp<pivot)Zd;Za grant=Jo*(lose+Xp*Xp*ramp)Zq Xp>=Tf+.01&&d+grant<=bump&&Je Ve.s>>34)&15)<freq Y8 d+grant+radiusW*Tg<=bump)Zd;Z4 Cx=[&]Y3{if(a<0||b>=N)Zd 0.;Zc V6[b]Lc;Zd Ci[x]+L9[y]-Cb+(e Jj*Kn;}Vn opt=Xk{Cx(V7-1,Jg),Cx(V4,V7),Cx(Jg-1,Tq)});grant=gateW*grant+grantW*opt;Vh d+grant>bump&&Y2,m)){W8=Xp>=Tf?layers:Pb(Ll(s,Hx,m,d+Jo,Lw,W8)){++Uy Zq!Wc)Yi}}}Zq d+Jo+Zw*Tc<=0){rescue(0);Zf}Z4 U7=Xx x){Zd d+Jo<=Zw*x;}Xc Xo=Hx.Vo(s,m,Tc,U7)Zq Xo==Zn::X9||U7(Xo)Y8!Xw&&Xp>=pivot Yb z0=Z2[V7],z1=Z2[Jg]Xc pay=Hx.U5?0:Hx.Xf[V7]*Hx.Xd(z0,V7+Tq-Jg
)+Hx.Xf[Jg]*Hx.Xd(z1,V7);rescue(Zw*(pay-Tc));}Zf Vh!(Xw==2?fourPrec(W3:Xw?K0(W3:Y2,m))Y8!Xw&&Zc(Ve.s>>50&15)<liftR&&lift(s,m,Hx,Jo,Lw,Ve)){Uy++Zq!Wc)Yi}Zf Vh!Xw)turn(s,Hx,m,Xo);Y6{Vs;Hx.Td(s,m,Xo);}}Y6{if(d<0&&d+(Hw)<=0 Tt!Q3(W3)Zf Vs;}Uy++Zq!Wc&&(d>0||K9||Z1!=Ui)&&H9<=B)Yi}clearWave();Tk();Yi Wt=0;}Ze uint16_t J3 Lp;Vj Vp=0;Yd buildNetEdges(Y8!Hj){Vp=0;Zd;}W5)memset(J3[i],0,sizeof(uint16_t)*N)Uf r=0;r<Hj;++r){Zh X7*Qq=net.p[r];Yk+1<Hm)J3[Qq[k]][Qq[W1]++;}Vp=Hj;}Ln J4 Y3{if(a<0||b<0||a>=N||b>=N||!Vp)Zd Bf;Zd Y0 Ui,Za(J3[a][b])/Vp);}Ys Band{using U64=Zu;Ys Kg{U64 a,b;Kg operator&(Kg x)J8{a&x.a,b&x.b};}Kg operator|(Kg x)J8{a|x.a,b|x.b};}Yu mark(C8){Pn|=Qc(k&63);}Yu del(C8){Pn&=~(Qc(k&63))Wo Wv()J8 a?Xm(a):64+Xm(b)Wo pop(Y8 a Yb i=Xm(a);a&=a-1;Zd i Wo i=Xm(b)+64;b&=b-1;Zd i;}Yq has(C8)J8(Pn>>(k&63))&1 Wo Yv()J8 Bv(a)+Bv(b);}operator Yq()J8 a||b;}};Ze Kg Y7(Zc i){Zd{i<64?(Qc i)-1:Hg,i<=64?0ULL:(Qc(i-64))-1};}Ze V3 M=128,H=1<<16,W=1024,K=24;Ys Job{Zc at,to,early,late,Q5,X1,Wq,Z0;ll o,p;Kg Qg,pref;Pc Line{Kg rem,due;Zc tm,X1;Zr hash;Za Xn;Pc Ed{Za raw,f;Zr code;Zc src;J2 J5;Pc Back{J2 father,J5;}Xc Yz=244,degree=15,Jp=112,cap=6;Za W9=1.;Za fee=0.188,noise=.044,alpha0=.24,disp=.12;Zc cutbin[W*(K+8)]Vn margin=.11,bins=126;Za noise0[4096]Vn wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Z3={}Xc tries=5,land=2;Za breadth=1.04,capRange=.6,wide=1.4;Hp>select(B6 Yb n=Y0{N,126,Jp/2+Zt(Jp)}Hy Qe>=chance Yb Xz=Zt(N-n+1)Zq Zt(5)Lm)Xz=Zt(2)?0:N-n;Uq(brk,N,1);Zd{Xz,Xz+n}Wo Yv=Y0 land,(n+10)/11)Vn Ha=Up,cash Z3,Kf Z3;Zc Ko Z3,C4[2]Xc X2=N,Xg T5 i=1;i<N;i Hz a=Pl,b=Us]Vn ev=B9-Kt(W2;cash[i]=(ev-grip*(Ci[a]+L9[b]))/Ha+mix*(Vp?J4(W2:U8.strength(W2);Ko[i-1]=i;}cash[0]=.5;Za g=1.e6;Zc Wv=Zt(N),Xv=Zt(N)Uf r=0;r<tries;r Hz i=1+Zt(H1),a=Pl Xc num=Y0 J0[a],14)Zq!num Xt u=X8[a][Zt(num)]Xc j=Kj Zq!j||abs(j-i)<n/6||abs(j-i)>capRange*N Wm b=cash[i]+cash[j]+(Ci[a]+L9[u]-sv(a,u)*Yf+Kt(a,u))/Ha;if(b<g)Wv=i,Xv=j,g=b;}C4[0]=Wv;C4[1]=Xv;Za fuzz=wobble*(.5+Qe)Vn w=wide*Y0 N,Xk n,Zc(n*(1+Qe))))Uf i=1;i<N;++i Yb d=N;Yy<Yv;j++)d=Y0 d,abs(i-C4[j]))Vn z=(d*Yv-.42*n)/w;Za near=z;Kf[i]=near+breadth*cash[i]-fuzz*Bq[Vd Vq];brk[i-1]=0;}J1(Ko,Ko+n-1,Ko+H1,[&]Y3{Zd Kf[a]<Kf[b];});Yk<n-1;k Hz i=Ko[k];X2=Y0 i,X2);Xg=Xk i,Xg);brk[i-1]=1;}X2=C9,X2-1);Xg=Y0 N,Xg+1)Zq X2<n/6)X2=Pb(N-Xg<n/6)Xg=N;Zd{X2,Xg}Wo Hb=0,tab[H]={},loc[H],own Z3,Q8[M],Uk;Zr Wg[M]Vn Xn[M][M],share[M],Q2[M],Wi,Ha;ll po[M],pp[M]Xc pi[M];Job J5[M];Ed Cz[W*(K+8)];Line X0[W],after[W];Back route[M][W];Band(){RNG gen(212733)Zi Z4&x:Wg)x=gen.Yt();}Za w Y3 Zh{Zj e=Ca;Zd(e&Xl*Wi-(e Jj*Kn;}Yu prepare(B6,Zc l,Zc r,Yq T2){Ha=Up;Wi=Yf*Jl;Zc m=0;Uq(own,N,-1)Uf i=l;i<r;Yb j=T4;Y5 j<r&&!brk[j-1])++j;Job&z=J5[m++];z.at=i;z.to=j;i=j;}Uk=m;if(T2)Te(J5,J5+m);po[0]=pp[0]=pi[0]=0;Z7<m;i++H8&z=J5[i]Xc a=z.at,b=z.to;Zc low=0,K8=N;Wn Jc=Xu;own[u]=i;low=Xk low,J9-k+a);K8=Y0 K8,Qj-k+a);}z.Wq=b-a;z.early=T2?r-K8-z.Wq:low-l;z.late=T2?r-low-z.Wq:K8-l;z.o=Uo;z.p=Uv Zq T2)Qi(z.o,z.p);z.Q5=Z2[T2?b-1:a];z.X1=Z2[T2?a:b-1];po[T4]=po[i]+z.o;pp[T4]=pp[i]+z.p;pi[T4]=pi[i]+z.Wq;Q8[i]=i;}sort(Q8,Q8+m,Ly){Zd J5[i].late<J5[j].late;});Z7<m;i++)J5[Q8[i]].Z0=i;Zc Vy=l?Z2[l-1]:N,Yt=r<N?Z2[r]:N;J5[m].X1=T2?Yt:Vy;J5[m].Q5=T2?Vy:Yt;Z4 arc=[&]Y3{Zd T2?w(b,a):w(W2;};Xa<=m;a++Jc=J5[a].X1,b=a==m?0:a+1,v=J5[b].Q5;Za z=arc(Ka;Q2[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(T2?L9[u]-Ci[v]:Ci[u]-L9[v]))+alpha0*(T2?L9[u]:Ci[u]));}Z7<=m;i++){Job&d=J5[i];d.pref={};d.Qg={}Zq i<m)Y1=
d.at;k<d.to;k Hz v=Xu;Zb a:(T2?Bd[v]:Qg[v])H6 own[a]>=0&&own[a]!=i)d.Qg.mark(own[a]);}Za Qh[K]Xc nn=0,ind[K]Xc k=i==m?0:T4;Yy<=m;j++Wr Vo=arc(d.X1,J5[j].Q5)-Q2[j]+share[j?j-1:m]-share[i];Xn[Um=Vo/Ha;if(Vp&&j!=m&&j!=i&&j!=k Wr ns=T2?J4(J5[j].Q5,d.X1):J4(d.X1,J5[j].Q5)Zq ns>0.01)Vo+=0.12*Ha*ns;Vh j==m||j==i||j==k Wm z=Vo-disp*Ha*(.014*abs(pi[k]-pi[j])+.2*Y0 4,Xk{0,J5[j].early-pi[k],pi[k]-J5[j].late}))Hy nn==degree&&Qh[nn-1]>=z Xt t=Y0 nn,degree-1);Y5 t&&Qh[Pk<z)Qh[t]=Qh[Pk,ind[t]=ind[Pk,--t;Qh[t]=z;ind[t]=j;nn=Y0 nn+1,degree);}Yy<nn;j++)d.pref.mark(ind[j]);}}Yu scan(Zk,Va,Zc l,Zc r,Yq T2,Za Ti){prepare(s,Ve,l,r,T2)Xc m=Uk;Line*x=X0,*y=after;x[0]={Y7(m),Y7(m),0,m,0,0}Xc n=1,Z5=-1,ix=H7 K8=1.e-12,low=-1.;Zc owner=0,id0=-1;Za ev=fee*Ha*(.4+1.2*Qe),eta=noise*Ha*1.7*Qe Vn inv=W9*Xy/Ha;ev/=Ha;eta/=Ha;Z7<4096;i++)noise0[i]=eta*Bq[Vd Vq];Yk<m&&n;k++Pr Zc num=0;Hb++Xc C5[256]={}Vn floor=low-margin;Kg suffix={~Y7(k+1).a&Y7(m).a,~Y7(k+1).b&Y7(m).b};Yy<n;j++H8&t=x[j];Kg a=t.rem;Zc w=Q8[t.due.Wv()],expires=J5[w].late,at=t.tm;if(expires<at Xt v=t.X1;Kg heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Xc gaps=heads.Yv();Kg Kp=(heads|J5[v].pref)&a;Zc Bl=heads.Wv(Hy Bl+1<m&&a.has(Bl+1))Kp.mark(Bl+1)Zq expires==at)Kp={},Kp.mark(w);Y5 Kp Yb i=Kp.pop();Z4&z=J5[i]Zq z.early>at||z.late<at||(i!=w&&expires<at+z.Wq)||(z.Qg&a)Xt g=gaps+Zc(i&&a.has(i-1))+Zc(a.has(T4))-Pd(g>cap)Zf ll C=Pb(i!=Bl){Kg b=a&Y7(i);Y5 b Jc=b.Wv()Xc e;if(u<64){U64 Qy=(~b.a)&(Hg<<u)Zq Qy){e=Xm(Qy);b.a&=(Hg<<e)Lt{e=64;b.a=0;}}Y6{U64 Qy=(~b.b)&(Hg<<(u-64));e=64+Xm(Qy);b.b&=(Hg<<(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Za d=t.Xn+Xn[v][i]-C*inv;Kg tail=a;tail.del(i)Zq tail.a==suffix.a&&tail.b==suffix.b Wr Xb=d+Xn[i][W1 Zq Xb>K8)K8=Xb,Z5=k,owner=j,id0=i;}Zr h=t.hash^Wg[i]Xc b=(h+Wg[i]*13585u)H0;Za fit=d-ev*g+noise0[Vd&4095]Zq fit<floor&&n>Yz/2&&h!=0 Xt e;if(tab[b]==Hb&&Cz[loc[b]].code==h&&Cz[loc[b]].J5==i){e=loc[b]Zq d<=Cz[e].raw)Zf C5[cutbin[e]]--Lt tab[b]=Hb,loc[b]=e=num++Xc bin=84+Zc(Vr(fit-low)*bins,-84.,171.));C5[bin]++;cutbin[e]=bin;Cz[e]={d,fit,h,j,(J2)i};}}Zc cap=Yz,Hc=255;Y5 Hc>0&&cap>C5[Hc])cap-=C5[Hc--]Zq num>=Yz)low+=(Hc-84)/bins;Y6 low=Xk-2.5,low-.2);n=0;Xa<num&&n<Yz;a Hz b=cutbin[a]Zq b<Hc||(b==Hc&&--cap<0)Xt j=n++;Z4&c=Cz[a]Xc i=c.J5;Z4&z=J5[i];Z4&t=y[j];t=x[c.src];route[k][j]={(J2)c.src,(J2)i};t.Xn=c.raw;t.rem.del(i);t.due.del(z.Z0);t.tm+=z.Wq;t.X1=i;t.hash=c.code;}Qi(x,y);Vh Z5>=0 Yb ids[M];ids[Z5]=id0;ix=owner;Y1=Z5-1;k>=0;k--H8 z=route[k][ix];ids[k]=z.J5;ix=z.father;}Z4 p=Z2;Zc a=T2?r-pi[Z5+1]:l;Yk<=Z5;k++H8&z=J5[ids[T2?Z5-k:k]]Uf j=z.at;j<z.to;j++)p[a++]=Z2[j];Vh!X5(p))Zd;if(Uw>B)W9=Y0 32.,W9*1.35);Y6{W9=Xk 1.,W9*.91)Zq scoreF(p)>s.F()+1.e-12)s.Ww p),Yi}}}Yu apply(Zk,Va,Za Ti){Y5 Zv<Ti H8[l,r]=select(s,Ve)Xc a=r-l;scan(s,Ve,l,l+a,Zt(2),Ti);}}};Yd polish(Zk,Lo){Z8>firstSucc(N),lastPred(N);Yq Hd=Kh Y5 Hd&&Zv<Z0){Hd=Zp Xa<N&&Zv<Z0;a++)Zb Wq=1;Wq<=4;Wq++)Zb dir=0;dir<2;dir++)Zb d=1;d<N;d++){V9 m;Xw=Pb(dir==0){Tv=a+Wq;V4=Jg+d-1 Lt{Jg=a;V4=a+Wq-1;V7=a-d;Vh V7<0||V4>=N||Jg>V4)Xi Wp Zq Uc,1)>We&&Q3(W3){Vs;Hd=Kh}Vh Pf)Xi W5 Yb fs=N,lp=-1;Vm[Us]])fs=Y0 fs,V0)Uf u:Qg[Us]])lp=Xk lp,Kj);firstSucc[i]=fs;lastPred[i]=lp;}Xa+2<N&&Zv<Z0;++a Yb x=Z2[a],cMax=Y0{H1,hi[x],firstSucc[a]-1})Uf c=a+2;c<=cMax;++c Yb y=Z2[c]Zq lo[y]>a||lastPred[c]>=a)Zf V9 m{};Xw=1;Tv=-1;V4=c;deltaSwap(W3 Zq Uc,1)>We&&L8(W3){Vs;Hd=Kh Xi}}}}Yi}Yd Qk(Zo&Qa,Qt&Wf){Zo Qb;Qb.Ww Wf);Yq improves=Qa.Xb>B?Qb.Xb<Qa.Xb:Qb.Xb<=B
&&Qb.F()>Qa.F()+We;if(improves&&X5(Wf)){Qa=Ls(Qb);Yp(Qa);}Ck mergeChains(Zk,Va,Zc X2,Zc Xg,Za He){Ys Chain{Z8>jobs,required;Zg<ll>U9{0};}Ul[2];Z8>color(N,-1),Qh(N,0)Xc X3=0;Ua run=1+Zt(6);Y1=X2;k<Xg;Yb Ti=Y0 Xg,k+1+Zt(run))Zi;k<Ti;++k C7=Xu;Chain&c=Ul[X3];color[v]=X3;c Qd.Ks;Qh[v]=Zc(c Qd Yl);c.U9.Zm c.U9.Hh+Jh);}X3^=1;Vh Tx.Xr)Zd;Zb d=0;d<2;++d)Zb v:Ul[d]Qd Yb Bw=0;Vt)if(color[u]==1-d)Bw=Xk Bw,Qh[u]);Ul[d].required.Zm Bw);}Ua n0=Ul[0]Qd Yl,n1=Tx Yl,Tm=2*(n1+1);Vk Xj=-1e100;B3>dp((n0+1)*Tm,Xj);Zg<Zr char>Qs(dp Yl,0);Ua Vy=Ug(X2-1),after=Ug(Xg);Vk gainWeight=Qn+s.G);Z4 arc=Xx u,W4 gainWeight*sv(Ka Uu(Ka;};dp[0]=dp[1]=0;Z7<=n0;++i)Yy<=n1;++j Yb Wa=i*Tm+2*j,k=X2+i+j;if(dp[Wa]==Xj&&dp[Wa+1]==Xj Xt prev0=i?Ul[0]Qd[i-1]:Vy,prev1=j?Tx[j-1]:Vy;ll Cg=L0+Yn[X2]+Ul[0].U9[i]+Ul[1].U9[j]Uf d=0;d<2;++d Yb h=d?j:i,other=d?i:j;Zh Chain&c=Ul[d]Zq h==Zc(c Qd Yl)||c.required[h]>other Xt v=c Qd[h]Zq k<V5||k>Vw Wm f0=dp[Wa]+arc(prev0,v),f1=dp[Wa+1]+arc(prev1,v)Xc dest=d?Wa+3:Wa+Tm;dp[Lr=Xk f0,f1)-He*Za(Cg*Ub)/B;Qs[Lr=f1>f0;}}Zc i=n0,j=n1,off=i*Tm+2*j;Zc d=dp[off+1]+arc(Tx.Hh,after)>dp[off]+arc(Ul[0]Qd.Hh,after);Z8>p=Z2;Y1=Xg-1;k>=X2;--k Yb Q6=Qs[i*Tm+2*j+d];Hl=d?Tx[--j]:Ul[0]Qd[--i];d=Q6;}Qk(s,p);Ck Hf(Zk,Va,Zc Yz,Zc maxRun,Za He,Lo){Ys Unit{Zc Bx,end,By,latest;ll U9,Z1;};Zg<Unit>Uk;Z8>owner(N);Xa<N;Yb b=Y0 N,a+1+Zt(maxRun));Unit u{a,b,0,N,Uo,Uv}Uf h=a;h<b;++h C7=Z2[h];owner[v]=Uk Yl;u.By=Xk u.By,V5-(h-a));u.latest=Y0 u.latest,Vw-(h-a));}Uk.Zm u);a=b;}Ua n=Uk Yl;Yz=Y0 Yz,n);Ua masks=1<<(Yz-1),Jp=2*Yz,Wu=masks*Jp;Vk Xj=-1e100;Z8>needed(n*Yz,0)Uf X0=0;X0<n;++X0)Zb t=0;t<Yz&&X0+t<n;++t){Zh Unit&u=Uk[X0+t]Uf h=u.Bx;h<u.end;++h)Zb p:Qg[Z2[h]]Yb idx=owner[p]Zq idx>=X0&&idx!=X0+t)needed[X0*Yz+t]|=1<<(idx-X0);}}Vk Wi=Qn+s.G);B3>link(n*(4*Yz+1));Xa<n;++a)Zb b=C9,a-2*Yz);b<Y0 n,a+2*Yz+1);++b Yb x=Z2[Uk[a].end-1],y=Z2[Uk[b].Bx];link[a*(4*Yz+1)+2*Yz+b-a]=Wi*sv(x,y)Uu(x,y);}B3>dp(Wu,Xj),Yt(Wu);Zg<Zr J2>back((n+1)*Wu);Z8>Yv(masks),advance(1<<Yz)Uf m=1;m<masks;++m)Yv[m]=Yv[m>>1]+(m&1)Uf m=1;m<(1<<Yz);++m)advance[m]=(m&1)?1+advance[m>>1]:0;dp[Yz-1]T5 Q9=0;Q9<n;++Q9 Y8(Q9&7)Lm&&Pf)Zd;fill(Yt.Ym,Yt.Ql,Xj)Uf m=0;m<masks;++m Yb X0=Q9-Yv[m]Zq X0<0||X0>=n Xt Ja=m<<Pd(n-X0<Yz&&(Ja>>(n-X0))Xt Qp=Uk[X0].Bx;ll Cg=L0+Yn[Qp]Uf Qy=Ja;Qy;Qy&=Qy-1){Zh Z4&u=Uk[X0+Ur(Qy)];Qp+=u.end-u.Bx;Cg+=u.U9 Wo Jr=((1<<Y0 Yz,n-X0))-1)&~Ja Zi;Jr;Jr&=Jr-1 Yb t=Ur(Jr),b=X0+t Zq(needed[X0*Yz+t]&~Ja)||Qp<Uk[b].By||Qp>Uk[b].latest Xt combined=Ja|(1<<t),Q7=advance[combined],dest=(combined>>(Q7+1))*Jp+Yz+t-Q7;Za Z5=Xj;Zc Q2 T5 z=0;z<Jp;++z Wr Kf=dp[m*Jp+z]Zq Kf==Xj Xt a=X0+z-Yz;if(a>=0)Kf+=link[a*(4*Yz+1)+2*Yz+b-a]Zq Kf>Z5){Z5=Kf;Q2=m*Jp+z;}Vh Z5==Xj)Zf Z5-=He*Za(Cg*Uk[b].Z1)/B;if(Z5>Yt[Lr){Yt[Lr=Z5;back[(Q9+1)*Wu+Lr=Q2;}}}dp.Qi(Yt)Wo z=max_element(dp.Ym,dp.Ym+Jp)-dp.Ym Zq dp[z]==Xj)Zd;Z8>p(N)Xc end=N;Zb Q9=n;Q9>0;--Q9 Yb X0=Q9-Yv[z/Jp],idx=X0+z%Jp-Yz;Zh Z4&u=Uk[idx];end-=u.end-u.Bx;Bm(Lv+u.Bx,Lv+u.end,p.Ym+end);z=back[Q9*Wu+z];}Qk(s,p);Ck exactBudget(Zk Y8 N>18||H9<=B)Zd;Ua Bt=1<<N;Zg<ll>Cg(Bt,L0),Z5(Bt,B+1);Zg<Zr char>Qs(Bt);Z8>Bw(N,0);Wy)Zb p:Qg[v])Bw[v]|=1<<p;Z5[0]T5 Vu=0;Vu<Bt;++Vu Y8 Vu)Cg[Vu]=Cg[Vu&(Vu-1)]+O[Ur(Vu)]Zq Z5[Vu]>B Xt Qp=C6(Vu)Uf X2=(Bt-1)^Vu;X2;X2&=X2-1 C7=Ur(X2)Zq(Bw[v]&~Vu)||Qp<V5||Qp>Vw)Zf ll Xb=Z5[Vu]+Cg[Vu]*Ub+Jh*POUT[v]Xc dest=Vu|(1<<v)Zq Xb<Z5[Lr){Z5[Lr=Xb;Qs[Lr=v;}}Vh Z5.Hh<=B){Z8>p(N)Xc Vu=Bt-1;Y1=H1;k>=0;--k){Hl=Qs[Vu];Vu^=1<<Hl;}s.Ww p);Yi}}Jb smallSearch(Zk,Lo){Z8>Wf(N),Bw(N);Wy)Vt
)Bw[v]|=1<<u;Zr visits=0;Yq stopped=Zp Z4 dfs=[&](Z4&&self,C8,Zc Vu,ll Cg,ll Xb,Za g,Za e)->Yu{if((++visits&4095)Lm&&Pf)stopped=Kh if(stopped||Xb>B)Zd;if(k==N Wr f=logq(g)-Za(Xb)/B-0.002*e;if(f>U4){s.Ww Wf);Yi}Zd;}Wy H6!(Vu&(1<<v))&&Vw<k)Zd;Wy Y8(Vu&(1<<v))||(Bw[v]&~Vu)||V5>k Xt X1=k?Wf[Pj:-1;Wf[k]=v;self(self,k+1,Vu|(1<<v),Cg+Jh,Xb+Ub*Cg+POUT[v]*Jh,g+sv(Ph,e+rv(Ph);}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;Ck exactWindowDP(Zk,Lo Y8 Pf)Zd;Zg<Z8>>C(N+1);Zg<ll>forcedO(N+1,L0)Xc maxC=0;Yk<=Hm){Wy Y8 Vw<k)forcedO[k]+=Jh;Vl V5<k&&Vw>=k)C[k].Ks;}maxC=Xk maxC,Wl C[k]Yl)Zq maxC>20)Zd;}Zg<Z8>>bitOf(N+1,Z8>(N,-1));Yk<=Hm)Ud<Wl C[k]Yl;++b)Ho[C[k][b]]=b;Z4 solveLinear=[&]Cl Wi,Za Z1)->Z8>{Ys St{Zj Vu;X7 X1;Za Kf;Zc Qs;};Zg<Zg<pair<X7,X7>>>K6(N+1);Zg<Zg<St>>lay(2);lay[0].Zm{0u,-1,Bf,-1});V3 HSIZE=1<<20,MAX_ST=24000;Zg<Zu>hkey(HSIZE,Hg);Z8>hval(HSIZE,-1),Tn;Tn.reserve(16384);Yk<Hm Y8(k&7)Lm&&Pf)Zd{}Xc Bz=0,Js=-1;Z8>elig;Wy)if(V5<=k&&Vw>=k){elig.Ks Zq Vw==k Y8 Ho[v]>=0)Bz|=1<<Ho[v];Y6 Js=v;}}Zc szK=Wl C[k]Yl,nextBit[22];Ud<szK;++b)nextBit[b]=bitOf[W1[C[k][b]];Ys EI{Zc v,ob,nb;Zj preq;};Zg<EI>einf;Zb v:elig){Yq blk=Zp Zj preq=0;Vt Y8 Qj<k Xt bu=Ho[u]Zq bu>=0)preq|=1u<<bu;Y6{blk=Kh Xi}Vh!blk)einf.Zm{v,Ho[v],bitOf[W1[v],preq});}Z4&curL=lay[k&1];Z4&Jt=lay[!(k&1)];Jt.clear()Uf Qp:Tn){hkey[Qp]=Hg;hval[Qp]=-1;}Tn.clear()Uf si=0;si<Wl curL Yl;++si){Zh St&st=curL[si];Zj missM=Kr Bz&~st.Vu;Zc nMiss=C6(missM)+(Js>=0?1:0)Zq nMiss>1)Zf ll Cg=forcedO[k];Zj mm=st.Vu,proj=0;Y5 mm Yb b=Ur(mm);mm&=mm-1;Cg+=O[C[k][b]]Xc nb=nextBit[b]Zq nb>=0)proj|=1u<<nb;}for(Zh Z4&ei:einf C7=ei.v;if(ei.ob>=0&&((st.Vu>>ei.ob)&1u)Tt nMiss==1 Y8 Js>=0 Y8 v!=Js)Zf}Vl ei.ob<0||!((missM>>ei.ob)&1u))Zf Vh(ei.preq&~st.Vu)!=0)Zf Zj nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Vn lk=st.X1>=0?(Wi*sv(st.Ph Uu(st.Ph):Bf;Za nv=st.Kf+lk-Z1*Za(Cg*Ub+Jh*POUT[v])*Xy;Zu Wg=((Zu)nm<<10)|(Zu)(v+1)Xc h=Je Wg*0x9e3779b97f4a7c15ULL)>>(64-20));Y5 hkey[h]!=Hg&&hkey[h]!=Wg)h=(h+1)&(HSIZE-1)Zq hkey[h]==Hg){hkey[h]=Wg;hval[h]=Wl Jt Yl;Tn.Zm h);Jt.Zm{nm,(X7)v,nv,si})Lt{Zc ix=hval[h]Zq nv>Jt[ix].Kf){Jt[ix].Kf=nv;Jt[ix].Qs=si;}}}Vh Jt.Xr)Zd{}Zq Jt Yl>MAX_ST){J1(Jt.Ym,Jt.Ym+MAX_ST,Jt.Ql,[](Zh St&a,Zh St&b){Zd a.Kf>b.Kf;});Jt.U3(MAX_ST);}K6[W1.reserve(Jt Yl)Zi Z4&v:Jt)K6[W1.emplace_back(v.X1,v.Qs);}Z4&fin=lay[N&1]Zq fin.Xr)Zd{}Xc bi T5 i=1;i<Wl fin Yl;++i)if(fin[i].Kf>fin[bi].Kf)bi=i;Z8>ord(N)Xc ci=bi;Y1=N;k>=1;--k){ord[Pj=K6[k][ci].Wv;ci=K6[k][ci].Xv;}Zd ord;}Vn Z1=Ui;Zb it=0;it<5&&Zv<Z0;++it Wr Wi=Qn+(U2?s.G:K3.G));Z4 p=solveLinear(Wi,Z1)Zq p.Xr)Xi ll c=Uw Vn prevBest=U4;Qk(s,p)Zq c>B)Z1=Y0 1e6,Z1*2.5+0.5);Vl Z1>Ui)Z1=Xk Ui,0.5*(Ui+Z1));Vl it>=1&&fabs(U4-prevBest)<We)Xi}}Zc main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Vk TL=atof(envs("ROUTE_TL","4.75"));RNG Ve(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);readAll();N Pg;L0=Xs;B=Xs;Qv.U3(N);O.U3(N);Bc.U3(N);POUT.U3(N);Be=0;X4){Qv[i]=readReal();O[i]=Xs;Bc[i]=Xs;POUT[i]=Xs;Be+=Qv[i];Cw+=Bc[i]*L0+O[i]*POUT[i];}SR.assign(Zx)N*N,0)Pv]=Y0 B2,100000u)Pv]|=Y0 B2,1000u)<<17;Zc M Pg;Bd.Wz,{});Qg.Wz,{})Uf e=0;e<M;e++Jc Pg-1,v Pg-1;Bd[u].Ks;Qg[v].Zm u);}lo.U3(N);hi.U3(N);X4){lo[i]Pg-1;hi[i]Pg-1;}U=Be+100.0*(H1);Xy=Ui/Cl)B;Pa;X4)Cd}Vn maxRowS=0 Kw Wr m=0;Ud<N;b++)m=Xk m,sv(W2);maxRowS+=m;}L7=Xk Ui,Be+0.7*maxRowS);toll=.15;slotPrices();K1(Ui/L7);Uz;Cp>Q0;Z8>edf=Kq[](Zc,W4 Vx(v);}Hy edf.Xr||!X5(edf)){V1 none(N,0);edf.clear();edfFrom
(none,0,&edf);}Pi"edf",edf}Hy N>1)Pi"sidney",Qz(sidneyOrder(Y0 TL*0.14,Zv+0.55)))}Hy N>1)Pi"nn",Kq[](Zc X1,W4 X1<0?1e-9*Vx(v):wEdge(Ph;})})Vn Qr=Pb(N>1&&N<=600)Pi"cc",Qz(cycleCoverPath(Qr))}Hy N>10)jointSeeds(Q0,Ve,TL*0.13);Zo Ji;Yq have=Zp Za bestSeedF=-Z9;ll Wb=numeric_limits<ll>::Xk)Zi Z4&[name,p]:Q0 Y8!X5(p))Zf ll c=Uw Vn f=scoreF(p);Yq better=!have||(c<=B&&(Wb>B||f>bestSeedF))||(c>B&&Wb>B&&c<Wb)Zq better){Ji.Ww p);have=Kh bestSeedF=f;Wb=c;}Vh!have Y8!X5(edf))Zd 1;Ji.Ww edf);}Yp(Ji);Yq exact=N<=10&&smallSearch(Ji,TL*0.8)Zq N>=2&&!exact){exactBudget(Ji);exactWindowDP(Ji,Y0 TL*0.25,Zv+0.45)Hy Ji.Xb>B){Hf(Ji,Ve,7,1,1e10,TL*0.2)Uf Tb=0;Tb<8&&Ji.Xb>B&&Zv<TL*0.18;++Tb)mergeChains(Ji,Ve,0,N,1e6)Uf restart=0;Ji.Xb>B&&Zv<TL*0.96;++restart){Zo To=Ji;if(restart%3==1){Zh Z4&p=Q0[Zt(Q0 Yl)].Xv;if(X5(p))To.Ww p);}budgetPhase(To,Ve,Y0 TL*0.96,Zv+TL*0.065)Hy To.Xb<Ji.Xb)Ji=Ls(To)Zq Ji.Xb>B)Hf(Ji,Ve,7,1+Zt(5),1e10,TL*0.96);}}Yp(Ji);{Zc mobility=0;W5)mobility+=hi[i]-lo[i]Vn cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;anneal(Ji,Ve,TL*(N<50?.962:cutoff),.7);Ji=U2?Ji:K3;if(N>=50&&!U2 Wr tm=Zv Zq Hj)Cq.945,tm+TL*0.05));buildNetEdges()Vn preBF=U4;Ze Band w;w.apply(Ji,Ve,TL*.98)Zq Hj&&U4>preBF+We&&Zv<TL*.990){Ji=K3;Cq.992,Zv+TL*0.015),C9,Hj-960));}}}Zo s=U2?Ji:K3;polish(s,TL*0.994)Zq!U2&&Zv<TL){s=K3;polish(s,TL);}}Qt&out=U2?Ji.p:K3.p;string buf Qf){buf+=to_string(out[Bg?H1-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;}
