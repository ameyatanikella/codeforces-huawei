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
#define Zn unsigned
#define Zo WindowPenalty
#define Zp false;
#define Zq ;if(
#define Zr State
#define Zs shortlist
#define Zt rng.range
#define Zu uint64_t
#define Zv pressure
#define Zw elapsed()
#define Zx (size_t
#define Zy size_t
#define Zz s.p
#define Z0 range
#define Z1 best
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
#define Yc Zd Zp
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
#define Yq count
#define Yr offerBest
#define Ys bool
#define Yt Zd true;
#define Yu next
#define Yv void
#define Yw Zh Zk
#define Yx s.PP
#define Yy width
#define Yz ;Zb
#define Y0 Zb k
#define Y1 min(
#define Y2 precedenceBlock(s
#define Y3 (Zc a,Zc b)
#define Y4 else
#define Y5 recent
#define Y6 while(
#define Y7 ){if(
#define Y8 prefix
#define Y9 sizeof(Zc)
#define Xa ;Zc
#define Xb cost
#define Xc weight
#define Xd distance
#define Xe IN[IP]>='0'&&IN[IP]<='9')
#define Xf right
#define Xg 524287)
#define Xh max(
#define Xi Zb j=0;j
#define Xj Yb a=m.a,b=m.b,c
#define Xk break;
#define Xl impossible
#define Xm [&](Zc
#define Xn __builtin_ctzll
#define Xo value
#define Xp diff
#define Xq fraction
#define Xr mainPass
#define Xs empty()
#define Xt readInt()
#define Xu )Zf Zc
#define Xv second
#define Xw m.type
#define Xx Zz[k]
#define Xy INV_B
#define Xz start
#define X0 front
#define X1 last
#define X2 left
#define X3 side
#define X4 validOrder
#define X5 int16_t
#define X6 preferred
#define X7 forbidden
#define X8 RNG&rng
#define X9 total
#define Va Ze Zc
#define Vb rng.Yu()
#define Vc rng
#define Vd frac
#define Ve iters
#define Vf 131071)
#define Vg }if(
#define Vh ;Za
#define Vi scale
#define Vj Ze Za
#define Vk Zh Za
#define Vl Y4 if(
#define Vm delta
#define Vn netEdgeTotal
#define Vo &65535
#define Vp applyMove(s,m)
#define Vq mask
#define Vr >>17)
#define Vs hi[v]
#define Vt smithRatio
#define Vu before
#define Vv Ya<N;i++
#define Vw accepted
#define Vx m.c
#define Vy Yi[v]
#define Vz m.a
#define V0 clamp(
#define V1 Zg<char>
#define V2 coalFwd
#define V3 constexpr Zc
#define V4 s.at
#define V5 lo[v]
#define V6 x=Zz[a],y=Zz
#define V7 Z9 v++)if
#define V8 Yz a=0;a<N;
#define V9 pred
#define Ua Move
#define Ub Zh Zc
#define Uc PIN[v]
#define Ud a=0;a
#define Ue deltaF(s,m
#define Uf key
#define Ug (IN[IP++]-'0')
#define Uh )Zf Za
#define Ui dGi;s.Ei+=m.dEi;s.syncGE(
#define Uj 1.0
#define Uk coalBwd
#define Ul units
#define Um chain
#define Un Za Z3,Za Zv
#define Uo Yn[b]-Yn[a]
#define Up .001+38*Y1.01,Z5)
#define Uq invT
#define Ur __builtin_ctz
#define Us Zz[i
#define Ut prepareIncoming()
#define Uu -0.002*rv
#define Uv Yx[b]-Yx[a]
#define Uw fullCost(p)
#define Ux depth
#define Uy prevDepth
#define Uz makeCandidates()
#define U0 r.Z0
#define U1 IN[IP]==
#define U2 BEST.p.Xs
#define U3 v:succ[u]
#define U4 Ya<N;++i
#define U5 resize
#define U6 BEST_F
#define U7 freeAll
#define U8 multiplier
#define U9 reject
#define Wa memory0
#define Wb tokens
#define Wc offset
#define Wd fill_n
#define We bestSeedCost
#define Wf u][v]
#define Wg 1e-12
#define Wh order
#define Wi carry
#define Wj slope
#define Wk feasibleSamples
#define Wl Z6 Ys
#define Wm (Zc)
#define Wn Y0=a;k<b;k++
#define Wo ;}Zc
#define Wp deltaBlock(s,m)
#define Wq len
#define Wr BADN
#define Ws coin
#define Wt credit
#define Wu cells
#define Wv first
#define Ww init(
#define Wx >>32)
#define Wy Z9++v
#define Wz assign(N
#define W0 Zo::Xd
#define W1 win.X9
#define W2 k+1]
#define W3 a,b)
#define W4 s,m)
#define W5 Zc v){Zd
#define W6 i][j]
#define W7 Xb+=m.dC;s.Gi+=m.Ui)
#define W8 rebuild
#define W9 costPrice
#define Qa incumbent
#define Qb candidate
#define Qc 1ULL<<
#define Qd .jobs
#define Qe Vc.uni()
#define Qf ;Yk<N;k++
#define Qg rank
#define Qh swap
#define Qi ){Za
#define Qj m.b
#define Qk hi[u]
#define Ql considerRoute
#define Qm end()
#define Qn Y5.Yq
#define Qo Uj/Xh Uj,Qsum
#define Qp (e&Xg*.001*Z5
#define Qq ;Zi e=Zl[x][y]
#define Qr memcpy
#define Qs pos
#define Qt row
#define Qu coverBound
#define Qw parent
#define Qx Zh Z7>
#define Qy ;memmove(p
#define Qz >>19)*.000002;
#define Q0 v=Y5.Yu[u]
#define Q1 >>19)
#define Q2 =0;Zb
#define Q3 Zb u:V9[v]
#define Q4 cutoff=Xh 0.,ans.Uf-noise)-center
#define Q5 bits
#define Q6 repairToward
#define Q7 seeds
#define Q8 alpha
#define Q9 prior
#define Ja feasibleMove
#define Jb altered
#define Jc from
#define Jd prev
#define Je shift
#define Jf dueOrder
#define Jg layer
#define Jh selected
#define Ji Ze Ys
#define Jj Yb u
#define Jk m.dGi
#define Jl Zc((
#define Jm m.dEi
#define Jn O[v]
#define Jo cur
#define Jp alternatives(s);Uz;initQ(Zs);Ut
#define Jq pass
#define Jr gap
#define Js edgeScale
#define Jt extension
#define Ju span
#define Jv nextMerge
#define Jw available
#define Jx mustFresh
#define Jy nxtL
#define Jz Vx+1
#define J0 Zz.data()
#define J1 Xm i,Zc j
#define J2 s,Vc,m
#define J3 refreshValues(s);refreshBad(s)
#define J4 v=0;Y6 Xe v=v*10
#define J5 x=Zz[p1],y=Zz[p2
#define J6 PREFN
#define J7 nth_element
#define J8 short
#define J9 netEdgeFreq
#define Ka netStrength
#define Kb job
#define Kc Ze Z7
#define Kd Zh Yh
#define Ke Yc Zc
#define Kf Zh{Zd
#define Kg lo[u]
#define Kh u,v)
#define Ki r.Yu()
#define Kj Zj Zy i=0;i
#define Kk ;Zh Zi M=0x1FFFFu;Jk=Jl n1&M)
#define Kl 56&15)<activeP&&na)u=active[(
#define Km scal
#define Kn val
#define Ko Mask
#define Kp true;
#define Kq m.dC
#define Kr Yi[u]
#define Ks Y3{Zd(a<0||b<0)
#define Kt changed
#define Ku ranking
#define Kv choices
#define Kw scheduleBy(
#define Kx (Zi)
#define Ky Zm v)
#define Kz .002*rv
#define K0 Z5*.001
#define K1 Zk,Zo&w
#define K2 succ
#define K3 bucket
#define K4 flow
#define K5 remCount
#define K6 lambda
#define K7 loss
#define K8 precedenceSwap
#define K9 edgePrices
#define Ha BEST
#define Hb gain
#define Hc trace
#define Hd high
#define He unit
#define Hf generation
#define Hg minbin
#define Hh improved
#define Hi costWeight
#define Hj frontierSearch
#define Hk ++Yb
#define Hl ~0ULL
#define Hm back()
#define Hn template<class
#define Ho net.n
#define Hp Xr&&Zs
#define Hq p[k]
#define Hr N;++k
#define Hs crossed[u]
#define Ht bitOf[k]
#define Hu pair<Zc,Zc
#define Hv b=0;b
#define Hw temp+(b-a)
#define Hx Yb p1=Vz,p2=Vx
#define Hy Ua m Zq!propose(J2)Uh d=Ue
#define Hz Za)Gi*0.001;E=(Za)Ei*0.001
#define H0 ;Jm=Jl n1 Vr+(n2 Vr+(n3 Vr
#define H1 Jm+=Jl t Vr+(z Vr)-Jl l Vr
#define H2 Wi>=0?Wi:coins[Vb&4095]/Uq
#define H3 win
#define H4 )Zq
#define H5 >>16
#define H6 N-1
#define H7 syncGE()
#define H8 ){Z4
#define H9 [i])
#define La (branch?Xv:Z1)
#define Lb seen
#define Lc soft
#define Ld Xh 0
#define Le s.Xb
#define Lf ]Zq v<0)Yc
#define Lg Yw,RNG&r,Ua&m
#define Lh Kd Xj=Vx,lenA=b-a,lenB=c
#define Li ANC_W
#define Lj indeg
#define Lk bid
#define Ll place
#define Lm fresh
#define Ln merit
#define Lo chainStep
#define Lp ==0
#define Lq Z6 Za
#define Lr Za Z2
#define Ls dest]
#define Lt )if(
#define Lu std::move
#define Lv ;}Y4
#define Lw refresh(s
#define Lx Zz.Ym
#define Ly Z3,Zv
#define Lz Zc(PIN H9,X5(lo H9,X5(hi H9
#define L1 Hk w=Ld,Xh LOK[j]-sh,HIK
#define L2 tableQ[u]
#define L3 -Jl o1 Vr+(o2 Vr+(o3 Vr
#define L4 Qj-Vz,y=Jz-Qj,t Yg Zq x
#define L5 Zq t>Z2)Xk Za Vd=(t-Xz)
#define L6 fullGEi(Zz,s.Gi,s.Ei);s
#define L7 PIN
#define L8 ANC_BS
#define L9 DESC_BS
#define Ta placed
#define Tb listSchedule
#define Tc QG_EST
#define Td feasibleSwap
#define Te gammaX
#define Tf old
#define Tg update
#define Th reverse
#define Ti origin
#define Tj retried
#define Tk stop
#define Tl target
#define Tm closeWindows
#define Tn reflect
#define To stride
#define Tp touched
#define Tq attempt
#define Tr logq(G
#define Ts 0;Za
#define Tt tax[Wf
#define Tu minv[j]
#define Tv )Zf if(
#define Tw invQ[v]
#define Tx Vz=a;Qj
#define Ty Um[1]Qd
#define Tz V7(rem[v]
#define T1 w[Zx)a*n+nxt
#define T2 y==x||y==x+1
#define T3 ;mx=Xh mx,w);sum+=w*Xc
#define T4 rev
#define T5 -Yn
#define T6 i+1
#define T7 BADA[U0(Wr)]
#define T8 p+x,Y9*y)
#define T9 s.W8(Vz,Vx);
#define Ba res[x]+Lk[y]
#define Bb SR[Zx)a*N+b]
#define Bc Jk+=Jl t&Vf+(z&Vf)-Jl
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
#define Bt ratio
#define Bu __builtin_popcountll
#define Bv need
#define Bw begin
#define Bx earliest
#define By mustBitMask
#define Bz Zb v
#define B1 -Yx
#define B2 Yg Yg
#define B3 readMilli()
#define B4 Zg<Za
#define B5 0;Zc
#define B6 indexRows()
#define B7 Yw,X8
#define B8 BESTV[a]
#define B9 sv(W3*Z5
#define Ca Zl[a][b]
#define Cb Xj=m.j,d=Jz
#define Cc w=0;w<W;w++
#define Cd Qq;Zd Ba-Qp+(e Qz}Vh
#define Ce data0[i]={Zc(O H9,Lz
#define Cf i=H6;i>=0;i--Jj=topo
#define Cg Kj<q Yl;i++)for(Z4&e
#define Ch t,Y9*x)Lv{Qr(t,T8 Qy
#define Ci ctx
#define Cj add
#define Ck ans
#define Cl }Yd
#define Cm (Za
#define Cn skipWs()
#define Co V9[v]
#define Cp &&Qn>=4
#define Cq (Ve&8191)Lp
#define Cr Zg<pair<string,Z7>>
#define Cs net.solve(Jo,Y1 TL*
#define Ct ++Jq){U4 Qi Z1=-1e6
#define Cu e.cap>Wg&&lvl[e.to]
#define Cv Jl o1&M)+(o2&M)+(o3
#define Cw [i]-res[j]:Xc[W6-Lk
#define Cx Yc Xw=2;Tx=b;Vx=d-1
#define Cy ;Bc l&Vf+(h&Vf);H1+
#define Cz anchorCost
#define C0 PREF
#define C1 pool
#define C2 seed
#define C3 bias
#define C4 estimateT0
#define C5 backup
#define C6 center
#define C7 counts
#define C8 __builtin_popcount
#define C9 Yb v
#define Pa Zc k
#define Pb propagateWindows()
#define Pc 0;if
#define Pd };Yp
#define Pe 1;if
#define Pf w.Y8
#define Pg Zw>=Z2
#define Ph =Wm Xt
#define Pi X1,v)
#define Pj Q7.Zm{
#define Pk k-1]
#define Pl t-1]
#define Pm Us-1]
#define Pn w.Vm(s
#define Po (k<64?a:b)
#define Pp ready.push({Vs,v})
#define Pq *Xy,-0.5*Vi,2.0*Vi
#define Pr Yz X3=0;X3<2;X3 Hk
#define Ps Y7!(k&3)&&Zw>Tk)Xk
#define Pt p=J0+Vz,x=L4<y){Qr
#define Pu x=Jq%2?Lk[i]:res[i
#define Pv ;Zi l=sr(x,v),h=sr
#define Pw ,z=sr(y,v)Cy(h Vr)
#define Px j L1[j]+sh))T3[j];
#define Py Kj<Zx)N*N;i++)SR[i
Yp RNG{Zu s;explicit RNG(Zu x):s(x?x:88172645463325252ULL){}Zu Yu(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Za uni(){Zd(Yu()>>11)*(Uj/9007199254740992.0)Wo Z0(Zc n){Zd Wm(((Yu()Wx*(Zu)Kx n)Wx;}};Ze Zh char*envs(Zh char*k,Zh char*d){Zh char*v=getenv(k);Zd v?v:d;}Ze V1 IN;Ze Zy IP=0;Yd readAll(){IN.U5(1<<22);Zy Wq=0 Zj;;Y7 Wq==IN Yl)IN.U5(IN Yl*2);Zy r=fread(IN.data()+Wq,1,IN Yl-Wq,stdin)Zq r==0)Xk Wq+=r;}IN.U5(Wq);IN.Zm 0);Cl Cn{Y6 IN[IP]&&(U1' '||U1'\n'||U1'\r'||U1'\t'||U1'\v'||U1'\f'))IP++;}Ze ll Xt{Cn;ll J4+Ug;Zd v;}Ze Zi B3{Cn;Zi J4+Kx Ug;v*=1000;if(U1'.'){IP++;Zi Vi=100;Y6 Xe{v+=Vi*Kx Ug;Vi/=10;}}Zd v;}Vj readReal(){Cn Vh J4+Ug Zq U1'.'){IP++Vh f=0.1;Y6 Xe{v+=Ug*f;f*=0.1;}}Zd v;}Va N;Ze ll L0,B;Ze B4>Qv;Ze Zg<ll>O,L7,POUT;Ze Zg<Zi>SR;Ze Zg<Z7>>K2,V9;Kc>lo,hi;Vj Bd,U;Z6 Zi sr Ks?0u:Bb;}Lq sv Ks?Be:Cm)(Bb&0x1FFFFu)*0.001;}Lq rv Ks?Be:Cm)(Bb Vr*0.001;}Lq logq(Za G){Zd U==0?Be:log(Xh Bd+G,Wg));}Vj Xy=Uj;Lq dlogqFast(Za G,Za invQG,Za dG Y7 U==0)Zd Be;if(invQG>Uj||Bd+G+dG<Uj)Zd Tr+dG)-Tr)Vh x=dG*invQG;if(x>=0.05||x<=-0.05)Zd Tr+dG)-Tr);Zd x*(Uj-x*(0.5-x*(Uj/3.0-x*0.25)));}Lq fastAccept(Za z Qi zc=z>-20.0?z:-20.0;zc=zc<Be?zc:Be;int32_t Q5=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Qr(&r,&Q5,sizeof r)Vh v=z>-20.0?Cm)r:Be;Zd z>=Be?Uj:v;}Ji Bf;Ze ll Cz;Ze ll fullCost(Qx&p){ll Ci=0,c=Cz;Zb a:p){c+=L7[a]*Ci;Ci+=O[a];}Zd c;Cl fullGEi(Qx&p,ll&Gi,ll&Ei){Gi=Ei=0;Yk+1<N;k++){Zi v=SR[Zx)Hq*N+p[W2];Gi+=v&0x1FFFFu;Ei+=v>>17;}Cl fullGE(Qx&p,Za&G,Za&E){ll Gi,Ei;fullGEi(p,Gi,Ei);G=(Hz;}Vj scoreF(Qx&p Qi G,E;fullGE(p,G,E);Zd Tr)-Cm)Uw/Cm)B-0.002*E;}Ji X4(Qx&p Y7(Zc)p Yl!=N)Yc Z7>Qs(N,-1)Qf Y7 Hq<0||Hq>=N||Qs[Hq]!=-1)Yc Qs[Hq]=k;}Ye{if(Qs[u]<Kg||Qs[u]>Qk)Yc Zb U3)if(Qs[u]>=Qs[v])Yc}Yt}Yp Data{Zc o,p;X5 e,l;};Ze Data data0 Yg;Kc>topo;Va Li=0;Ze Zg<Zu>L8,L9;Wl isAnc Y3{Zd(L8[Zx)a*Li+(b>>6)]>>(b&63))&1ULL;}Wl hasInter Y3{Zh Zu*da=&L9[Zx)a*Li],*ab=&L8[Zx)b*Li]Yz w=0;w<Li;++w)if(da[w]&ab[w])Yt Yc}Wl Bg Y3{Zd a!=b&&!isAnc(W3&&Xh lo[a]+1,lo[b])<=Y1 hi[a]+1,hi[b])&&!hasInter(W3;Cl Pb{Z7>Lj(N,0);Ye Zb U3)Lj[v]++;topo.clear();Z7>st;Ye if(!Lj[u])st.Zm u);Y6!st.Xs Jj=st.Hm;st.pop_back();topo.Zm u)Yz U3 Lt--Lj[v]Lp)st.Ky Wo W=(N+63)/64;Li=W;Zg<Zu>desc(Zx)N*W,0),anc(Zx)N*W,0)Yz Cf[i]Yz U3){desc[Zx)u*W+v/64]|=Qc(v%64)Yz Cc)desc[Zx)u*W+w]|=desc[Zx)v*W+w];}}Vv C9=topo[i]Yz u:Co){anc[Zx)v*W+u/64]|=Qc(u%64)Yz Cc)anc[Zx)v*W+w]|=anc[Zx)u*W+w];}}L8=anc;L9=desc;Z4 members=[&](Zh Zg<Zu>&bs,Zc u){Z7>out;Zb Cc){Zu x=bs[Zx)u*W+w];Y6 x Yb b=Xn(x);out.Zm w*64+b);x&=x-1;}}Zd out;}Yz round=0;round<4;round++){Ys Kt=Zp Zb Cf[i];Z7>d=members(desc,u)Zq d.Xs)Zf Z7>hs;Bz:d)hs.Zm Vs);sort(hs.Ym,hs.Qm)Xa Z1=Qk Zj Zy k=0;k<hs Yl;k++)Z1=Y1 Z1,hs[k]-Wm(k+1)H4 Z1<Qk){Qk=Z1;Kt=Kp}}Vv C9=topo[i];Z7>a=members(anc,v)Zq a.Xs)Zf Z7>ls;Zb u:a)ls.Zm Kg);sort(ls.rbegin(),ls.rend())Xa Z1=V5 Zj Zy k=0;k<ls Yl;k++)Z1=Xh Z1,ls[k]+Wm(k+1)H4 Z1>V5){V5=Z1;Kt=Kp}Vg!Kt)Xk}}Ji edfFrom(Zh V1&Ta,Zc Xz,Z7>*out=nullptr){Z7>Lj(N,0);Ye if(!Ta[u])Zb U3)Lj[v]++;Zg<Z7>>K3(N+1);priority_queue<Hu>,Zg<Hu>>,greater<Hu>>>ready;Z4 release=Xm v,Pa Y7 V5<=k)Pp;Y4 K3[V5].Ky;};Ye if(!Ta[u]&&Lj[u]Lp)release(u,Xz)Yz k=Xz;k<N;k++){Bz:K3[k])Pp;K3[k].clear(H4 ready.Xs)Yc Z4[h,v]=ready.top();ready.pop(H4 h<k)Yc if(out)out->Ky Yz w:K2[v]Lt--Lj[w]Lp)release(w,k+1);}Yt}Hn Priority,class OnPick>Kc>Tb(Priority Bh,OnPick onPick){Z7>Bi(N),due(N),Wh;V1 Ta(N);Wy){Bi[v]=Co Yl;++due[Vs];}Yk<Hr Yb Yq=0,cut=k Zj;cut<N;++cut){Yq+=due[cut]Zq Yq>=cut-k+1)Xk
}Zc Z1=-1,X1=k?Wh.Hm:-1;Za Xo=-Z8;Wy Y7 Ta[v]||Bi[v]||V5>k||Vs>cut||Vs<k Uh x=Bh(Pi Zq x>Xo){Z1=v;Xo=x;}Vg Z1<0)Zd{};Wh.Zm Z1);Ta[Z1]=1;--due[hi[Z1]]Yz v:K2[Z1])--Bi[v];onPick(Z1);}Zd Wh;}Kc>Kw Zh function<Za(Zc,Zc)>&Bh){Zd Tb(Bh,[]Wm{});}Kc>Q6(Qx&desired){Z7>Qg(N)Qf)Qg[desired[k]]=k;Zd Kw Xm,W5-Cm)Qg[v];});}Vj Tc=Uj;Lq wEdge Y3{Zd sv(W3-0.002*Tc*rv(W3;}Vj Vt(W5 Jn==0?1e18:Cm)Uc/Cm)Jn;}Yp Dinic{Yp E{Zc to;Za cap;Zc T4;};Zg<Zg<E>>g;Z7>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Yv Cj(Zc a,Zc b,Za c){g[a].Zm{b,c,Wm g[b]Yl});g[b].Zm{a,0,Wm g[a]Yl-1});}Ys bfs(Zc s,Zc t){fill(lvl.Ym,lvl.Qm,-1);lvl[s]=0;Z7>q{s}Cg:g[q[i]]Lt Cu<0){lvl[e.to]=lvl[q[i]]+1;q.Zm e.to);}Zd lvl[t]>=0;}Za dfs(Zc v,Zc t,Za f Y7 v==t)Zd f;Zb&i=it[v];i<Wm g[v]Yl;i++){E&e=g[v][i]Zq Cu==lvl[v]+1 Qi d=dfs(e.to,t,Y1 f,e.cap)H4 d>Wg){e.cap-=d;g[e.to][e.T4].cap+=d;Zd d;}}}Zd 0;}Za K4(Zc s,Zc t Qi f=0;Y6 bfs(s,t)){fill(it.Ym,it.Qm,0);Y6 Za d=dfs(s,t,1e300))f+=d;}Zd f;}V1 sourceSide(Zc s){V1 Lb(g Yl,0);Z7>q{s};Lb[s]=1 Cg:g[q[i]]Lt e.cap>Wg&&!Lb[e.to]){Lb[e.to]=1;q.Zm e.to);}Zd Lb;}};Kc>Bj(Zh V1&inSet){Z7>X2(N,0);V7(inSet[v])Q3)if(inSet[u])X2[v]++;priority_queue<pair<Za,Zc>>pq;V7(inSet[v]&&!X2[v])pq.push({Vt(v),-v});Z7>out;Y6!pq.Xs C9=-pq.top().Xv;pq.pop();out.Ky Yz w:K2[v]Lt inSet[w]&&--X2[w]Lp)pq.push({Vt(w),-w});}Zd out;}Kc>sidneyOrder(Lr){V1 rem(N,1)Xa K5=N;Z7>out;Y6 K5>0&&Zw<Z2){Z7>avail;Tz){Ys ok=Kp Q3)if(rem[u]){ok=Zp Xk}if(ok)avail.Ky Wo zero=-1;Bz:avail)if(Jn==0){zero=v;Xk}if(zero>=0){out.Zm zero);rem[zero]=0;K5--;Zf}Zc bestV=avail[0]Yz v:avail)if(Vt(v)>Vt(bestV))bestV=v;V1 A(N,0);A[bestV]=1;Za K6=Vt(bestV),Vi=1;Tz)Vi+=Uc+K6*Jn Yz iter=0;iter<40;iter Hk s=N,t=N+1;Dinic d(N+2)Vh Qs=0;Tz Qi w=Uc-K6*Jn Zq w>0){d.Cj(s,v,w);Qs+=w;}Vl w<0)d.Cj(v,t,-w)Yz u:Co Lt rem[u])d.Cj(v,u,1e300);}Za f=d.K4(s,t)Zq Qs-f<=1e-9*Vi)Xk V1 X3=d.sourceSide(s),C(N,0)Vh sp=0,so=B5 cnt=0;Tz&&X3[v]){C[v]=1;sp+=Uc;so+=Jn;cnt++;Vg!cnt||so<=0)Xk Za nl=sp/so;if(nl<=K6*(1+Wg))Xk K6=nl;A=C;}Z7>part=Bj(A)Yz v:part){out.Ky;rem[v]=0;K5--;}Vg K5>0)Bz:Bj(rem))out.Ky;Zd out;Cl jointSeeds(Cr>&Q7,X8,Lr){Zg<ll>extra(N*N),initial(N);Yo++u)Wy){ll inversion=Xh 0LL,Jn*L7[u]-O[u]*Uc);extra[u*N+v]=inversion;initial[v]+=inversion;}Vk prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zj Za Z3:prices Y7 Zw>Z2)Xk Z4 K7=initial;Z4 Xo=Xm X1,W5 wEdge(Pi/Tc-Z3*Za(K7[v])/B+0.04*Qe/N;};Z4 picked=Xm u){Wy)K7[v]-=extra[u*N+v];};Z4 Wh=Tb(Xo,picked)Zq X4(Wh))Pj"joint",Lu(Wh)});}}Kc>assignment(Zh B4>&w,Zc n,Za sign){Vk INF=Z8;B4>u(n+1,0),v(n+1,0),minv(n+1);Z7>p(n+1,0),way(n+1,0);V1 used(n+1)Yz i=1;i<=n;i++){p[0]=i;Zc j0=0;fill(minv.Ym,minv.Qm,INF);fill(used.Ym,used.Qm,0);do{used[j0]=1;Zc i0=p[j0],j1=Ts Vm=INF;Vk*Qt=&w[Zx)(i0-1)*n]Yz j=1;j<=n;j++Lt!used[j]Qi Jo=sign*Qt[j-1]-u[i0]-v[j]Zq Jo<Tu){Tu=Jo;way[j]=j0;Vg Tu<Vm){Vm=Tu;j1=j;}}Xi<=n;j++Lt used[j]){u[p[j]]+=Vm;v[j]-=Vm Lv Tu-=Vm;j0=j1;}Y6 p[j0]!=0);do{Zc j1=way[j0];p[j0]=p[j1];j0=j1;}Y6 j0);}Zd p;}Kc>cycleCoverPath(Za&Qu Yb n=N+1;Vk FORBID=-1e7;B4>w(Zx)n*n,FORBID)V8 a++)Zb Hv<N;b++Y7!Bg(W3)Zf w[Zx)a*n+b]=wEdge(W3;}Z9 v++Y7 V5==0)w[Zx)N*n+v]=Pc(Vs==H6)w[Zx)v*n+N]=0;}Z4 p=assignment(w,n,-1);Z7>nxt(n)Yz j=1;j<=n;j++)nxt[p[j]-1]=j-1;Qu Q2 Ud<n;a++)Qu+=T1[a]];Z7>cyc(n,-1);Z4 label=[&](){fill(cyc.Ym,cyc.Qm,-1)Xa c Q2 s=0;s<n;s++Lt cyc[s]<0 Yb x=s;Y6 cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;}Zd c;}Xa ncyc=label();Y6 ncyc>1 Qi Z1=-Z8;Zc ba=-1,bb=-1;Zb Ud<n;a++Qi wa=T1[a]]Yz b=a+1;b<n;b++Lt cyc[a]!=cyc
[b]Qi g=T1[b]]+w[Zx)b*n+nxt[a]]-wa-w[Zx)b*n+nxt[b]]Zq g>Z1){Z1=g;ba=a;bb=b;}}}Qh(nxt[ba],nxt[bb]);ncyc=label();}Z7>path;Zb x=nxt[N];x!=N;x=nxt[x])path.Zm x);Zd path;}Yp Zr{Z7>p,Qs;Zg<ll>PO,PP;ll Xb=0,Gi=0,Ei=Ts G=0,E=0,invQG=Uj;Yv H7{G=(Hz;invQG=(Bd+G>=Uj)?(Uj/(Bd+G)):2.0;}Yv Ww Qx&perm){p=perm;Qs.Wz,0);PO.Wz+1,0);PP.Wz+1,0);W8(0,H6);Xb=Uw;fullGEi(p,Gi,Ei);H7;}Yv W8(Zc a,Zc c){Y0=a;k<=c;k++){Qs[Hq]=k;PO[W2=PO[k]+O[Hq];PP[W2=PP[k]+L7[Hq];}}Za F()Kf Tr)-Cm)Xb*Xy-0.002*E Wo at(Pa)Kf(k<0||k>=N)?-1:Hq;}Pd Ua{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z6 Yv deltaBlock(Yw,Ua&m Xj=Vx;Zc pa=V4(a-1),x1=Zz[a],xb=Zz[b-1],y1=Zz[b],yc=Zz[c],nc=V4(c+1);Zi o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Kk+(n2&M)+(n3&M))-Cv&M))H0)L3);ll OA=Uo,PA=Uv,OB=Yn[c+1]T5[b],PB=Yx[c+1]B1[b];Kq=OB*PA-OA*PB;}Wl precedenceBlock(Lh-b+Pe(lenA<=lenB){Wn)Zb y:K2[Xx]Yb q=Yi[y]Zq q>=b&&q<=c)Yc}}Y4{Y0=b;k<=c;k++)Zb x:V9[Xx]Yb q=Yi[x]Zq q>=a&&q<b)Yc}}Yt}Wl feasibleBlock(Lh-b+1;Wn)if(k+lenB>hi[Xx])Yc Y0=b;k<=c;k++Lt k-lenA<lo[Xx])Yc Zd Y2,m);}Z6 Yv applyBlock(Yh Yb*Pt(t,p,Y9*x)Qy,T8;Qr(p+y,Ch+y,p,Y9*x);Qr(p,t,Y9*y);}T9}Z6 Yv deltaSwap(Yw,Ua&m Hx;Zc J5],a=V4(p1-1),b=Zz[p1+1],c=Zz[p2-1],d=V4(p2+1);Zi o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Kk+(n2&M)+(n3&M)+(n4&M))-Cv&M)+(o4&M))H0+(n4 Vr)L3+(o4 Vr);ll OM=Yn[p2]T5[p1+1],PM=Yx[p2]B1[p1+1];Kq=(O[y]-O[x])*PM+O[y]*L7[x]+OM*L7[x]-O[x]*L7[y]-OM*L7[y];}Wl K8(Kd Hx,J5]Yz z:K2[x]Yb q=Yi[z]Zq q>p1&&q<=p2)Yc}Zb z:V9[y]Yb q=Yi[z]Zq q>=p1&&q<p2)Yc}Yt}Wl Td(Kd Hx,J5]Zq hi[x]<p2||lo[y]>p1)Yc Zd K8(W4;}Z6 Yv applySwap(Yh){Qh(Zz[Vz],Zz[Vx]);T9}Z6 Zc pickDist(X8 Y7 N<=1)Zd 1;Zu r=Vb;Zi hi32=Kx(r Wx,lo32=Kx r;Zc lim=(lo32<3435973837u)?Y1 H6,12):(H6);Zd 1+Wm(((Zu)hi32*Kx lim)Wx;}Ze Zg<Z7>>X6;Kc>C0,J6;Vj res Yg,Lk Yg,Xc B2,Q8,bPrice,Te;Va Ux;Vj tax B2,toll;Ze ll prof B2;Va lowP Yg,highP Yg;Yd slotPrices(){Yf Yb l=0,n=0;ll a Yg;V7(u!=v Y7 isAnc(Kh||Vs<=Kg)++l;Vl!isAnc(v,u)&&V5<Qk)a[n++]=Jn*L7[u]-O[u]*Uc;}sort(a,a+n);ll*p=prof[u];p[l]=0;Yk<n;++k)p[l+W2=p[l+k]+a[k]Xa x=lowP[u]=Xh l,Kg),y=highP[u]=Y1 l+n,Qk);ll Bk=*min_element(p+x,p+y+1)Yz k=x;k<=y;k++)Hq-=Bk;}Ye Z9 v Hk l=Xh lowP[u],lowP[v]-1),r=Y1 highP[u],highP[v]-1)Zq l>r){Tt=1e5;Zf}Z4 f=Xm k){Zd prof[u][k]+prof[v][W2;};Y6 l<r Yb m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Y4 r=m;}Tt=Xy*f(l);}Cl K9(Za t){Q8=.72;bPrice=.55;Te=.48;Ux=4;Yo++u)Wy)Xc[Wf=Bg(Kh?sv(Kh*t-Kz(Kh-toll*Tt:-1e9;Zb Jq=0;Jq<Ux;Ct,Xv=Z1;Xi<N;++j Qi q=Jq%2?Xc[j]Cw[j]Zq q>Z1)Xv=Z1,Z1=q;Vl q>Xv)Xv=q;Vg Xv<-10)Xv=Z1<-10?0:Z1;Za&Pu];x=.55*x+.45*(bPrice*Xv+(1-bPrice)*Z1);}}Cl alternatives(Yw){Zb Jq=0;Jq<2;Ct;Xi<N;++j Y7 Yi[Jq%2?i:j]==1+Yi[Jq%2?j:i]Uh q=Jq%2?Xc[j]Cw[j];Z1=Xh q,Z1);Vg Z1<-10 Uh&Pu];x=(x+Z1)*.5;}}Cl Uz{X6.Wz,{})V8++a H8&Qt=X6[a]Yz Hv<N;++b)if(Bg(W3)Qt.Zm b)Xa Yq=Y1 24,Zc(Qt Yl));partial_sort(Qt.Ym,Qt.Ym+Yq,Qt.Qm,Xm x,Zc y){Zd Xc[a][x]-Q8*Lk[x]>Xc[a][y]-Q8*Lk[y];});Qt.U5(Yq);}C0.assign(Zx)N*24,0);J6.Wz,0)V8++a){J6[a]=Wm X6[a]Yl;Bl(X6[a].Ym,X6[a].Qm,C0.Ym+Zx)a*24);}}Yp LinkHistory{Zc Yu Yg[16];Zn char C1 Yg[16][16],options Yg[16];Yv B6{Vv)Xi<Yq;j Hk n=0;Yk<Yq;k++Lt Yu[i][k]>=0&&Yu[i][k]!=Yu[W6)C1[W6[n++]=k;options[W6=n;}}Zc alternative(Zc i,Zc j,Zn C2 Yb n=options[W6;Zd n?C1[W6[(C2*n)>>8]:j Wo Yq=0,slot=0;Yv save(Yw){U4)Yu[Us]][slot]=V4(T6);slot=(slot+1)&15;Yq=Y1 Yq+1,16);B6;}};Ze LinkHistory Y5;Va V2 Yg,Uk Yg;Va Bm Yg,active Yg,na;Va rare,activeP;Vj conf,Q9;Yd updateCoalitions
(B7 Y7 N<4)Zd;Vj ev Yg,tmp Yg;Ya+1<N;++i Yb a=Us],b=Us+1];ev[i]=B9 Uu(W3 Xa freq=0;Xi<Qn;j++)freq+=Y5.Yu[a][j]==b;Bm[a]=freq;ev[i]+=conf*(.001+40*Z5)*freq/16.;tmp[i]=ev[i];}na=0;Bm[Zz.Hm]=0;Xi<N;j++Lt Bm[j]<rare)active[na++]=j;Zc qidx=((H6)*58)/100;J7(tmp,tmp+qidx,tmp+(H6))Vh thr=tmp[qidx]Xa Xz=0;U4 Y7 T6==N||ev[i]<thr||i-Xz+1>=16||!Zt(16)){Y0=Xz;k<=i;++k){V2[Xx]=i-k+1;Uk[Xx]=k-Xz+1;}Xz=T6;}}}Va BADA Yg,Wr=0;Vj BESTV Yg;Yd refreshBad(Yw){Ze pair<Za,Zc>Uf Yg;Zc n=0;Yk+1<Hr Yb a=Xx,b=Zz[W2 Vh v=B9 Uu(W3;Uf[n++]={v-Xh v,B8)-Te*Lk[b],a};}Wr=Xh 1,Y1 n,N/10));J7(Uf,Uf+Wr-1,Uf+n);Ya<Wr;++i)BADA[i]=Uf[i].Xv;}Ji propose(B7,Ua&m,Zn Zs=0){Zu r0=Vb;Zi b0=Kx(r0 Wx,b1=Kx r0;if(N>=5&&b0<(Zs?3650722201u:2018634629u)Yb x=Wm(((Zu)b1*Kx N)Wx,y;{Ub xb=Yi[BADA[((b1 H5)*Kx Wr)H5]],msk=-Wm((Wr!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}Ub px=Zz[x];Zh Zi cs=Y1 Zs?Zs:24u,Kx J6[px]);Zu r1=Vb Xa prefDir=Pc(Zs Cp&&(r1 Wx<1073741824u C9=Y5.Yu[px][Zt(Qn)Lf y=Vy;}Vl!cs||Kx(r1 Wx<687194767u)y=Wm(((Zu)Kx r1*Kx N)Wx;Y4{Zi k1=1u+Kx(((Zu)Kx r1*cs)Wx Xa entry=C0[Zx)px*24+Zt(Wm k1)];y=Yi[entry&0xFFFF];prefDir=entry H5;Vg T2)Yc Zu r2=Vb Xa glim=(Zs||Kx(r2 Wx<2576980378u)?Y1 6,N):N;Zc Jr=1+Wm(((Zu)Kx r2*Kx glim)Wx;Zh Ys lt=x<y;Ys sd=(r2&1ULL)!=Pc(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zq Zs&&((r2>>42)&7ULL)<3ULL Yb clen=sd?V2[Zz[y]]:Uk[px];Jr=clen Wo a1=sd?x+1:Ld,x-Jr+1),b1p=sd?y:x+1,c1=sd?Y1 H6,y+Jr-1):y-1;Zc b2=sd?Y1 x,y+Jr):Xh y+1,x-Jr+1);Xw=0;Vz=lt?a1:y;Qj=lt?b1p:b2;Vx=lt?c1:x;Wp;Yt}if(N>=3&&b1<1073741824u Yb p1=Zt(N),d=1+pickDist(Vc),p2=p1+d;if(p2>=N)Yc Xw=1;Vz=p1;Vx=p2;Qj=-1;deltaSwap(W4;Yt}Zi rl=Kx(Vb Wx Xa Wq=1+(rl>=2362232013u)+(rl>=3435973837u)Zq rl>=3951369912u)Wq=4+Zt(5)Xa d=pickDist(Vc),i=Zt(N);Zh Ys fw=(Vb&1ULL)!=0;Xw=0;Vz=fw?i:i-d;Qj=fw?i+Wq:i;Vx=fw?i+Wq+d-1:i+Wq-Pe(Vz<0||Qj<=Vz||Vx<Qj||Vx>=N)Yc Wp;Yt}Wl four(B7,Ua&m,Zc Yy,Zc C3){Zu r=Vb Xa x=Zt(N),y Zq(r&7)<2&&Wr)x=Yi[BADA[Zt(Wr)]]Xa u=Zz[x]Zq(r&24)&&J6[u])y=Yi[C0[24*u+Zt(1+Zt(Y1 12,J6[u])))]Vo];Vl(r&32)Cp Yb Q0[Zt(Qn)Lf y=Vy Lv y=Zt(N)Zq T2)Ke a=Y1 x+1,y),c=Xh x+1,y)Xa p=1+Zt(Yy),q=1+Zt(Yy)Zq(r&192)Lp)p=V2[Zz[y]],q=Uk[u]Zq((r>>12)&15)<(Zn)C3)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q Lv b=a+p,d=c+q;if(a<0||b>=c||d>N)Cx;m.j=c;Z4 cross=J1 Yb x=V4(i-1),y=V4(j-1),v=V4(i),w=V4(j)Pv(y,w),t=sr(x,w)Pw;};cross(a,c);cross(b,d);Kq=(Yn[d]T5[b])*(Yx[c]B1[a])-(Yx[d]B1[b])*(Yn[c]T5[a]);Yt}Wl fourPrec(Kd Cb;Wn)Bz:K2[Xx]Lt Vy>=b&&Vy<d)Yc Y0=c;k<d;k++)Bz:V9[Xx]Lt Vy>=b&&Vy<c)Yc Yt}Wl fourFeas(Kd Cb;Wn)if(k+d-b>hi[Xx])Yc Y0=c;k<d;k++Lt k+a-c<lo[Xx])Ke step=d-c-(b-a)Zq step)Y0=b;k<c;k++Lt k+step<lo[Xx]||k+step>hi[Xx])Yc Zd fourPrec(W4;Cl fourApply(Yh Cb;Zc temp Yg;Z4 p=J0;Bl(p+a,p+b,temp);Bl(p+c,p+d,Hw)Qy+a+(d-c),p+b,(c-b)*Y9);Bl(temp,Hw,p+d-(b-a));Bl(Hw,Hw+(d-c),p+a);s.W8(a,d-1);}Wl Ja(Kd){Zd Xw==2?fourFeas(W4:Xw==0?feasibleBlock(W4:Td(W4;}Z6 Yv applyMove(Yh Y7 Xw==2)fourApply(W4;Vl Xw==0)applyBlock(W4;Y4 applySwap(W4;s.W7;}Lq deltaF(Kd,Zc phase,Za Z3=Uj Y7 phase==0)Zd-Cm)Kq*Xy;Vk v=dlogqFast(s.G,Z5,Cm)Jk*0.001)-Z3*Cm)Kq*Xy-Cm)Jm*2e-6;Zd(Le+Kq>B&&Kq>0)?-Z8:v;}Vj C4(B7,Zc phase Qi sum=B5 cnt Q2 it=0;it<4000&&cnt<600;it++){Hy,phase)Zq d<0&&isfinite(d)){sum+=-d;cnt++;}}Zd cnt?(sum/cnt)/0.9:1e-6;}Ze Zr Ha;Vj U6=-Z8;Ji Jb;Yd Yr(Yw Y7 Jb)Zd;if(Le>B)Zd;Za f=s.F(H4 f>U6){U6=f;Ha=s;}Cl budgetPhase(Zk,X8,Lr){Zr Bn=s;Za T0=C4(s,Vc,0),T=T0,Uq=Uj/T,Xz=Zw Zj long it=0;Le>B;it++Y7(it&255)Lp Qi t=Zw L5/Xh 1e-9,Z2-Xz);T=T0*pow(1e-4,Vd);Uq=Uj/T;}
Hy,0)Zq d<0&&Qe>=fastAccept(d*Uq)Tv!Ja(W4)Zf Vp Zq Le<Bn.Xb)Bn=s;}s=Lu(Bn);}Yp Zo{Ze V3 X7=1000000;Ys U7=Zp Zc X9=0,Y8 Yg={},D Yg,U8 Yg;alignas(32)X5 LOK[528],HIK[528],Xc[528];Yv adjust(Yw){Yk<Hr Yb&w=U8[Xx];w=V0 w+(D[k]?2:-1),4,20);}Ww s);Yk<Hr)Y8[W2=Y8[k]+D[k];X9=Y8[N];}Va Xd(Zc v,Pa){Zd Xh{0,V5-k,k-Vs});}Yv refresh(Yw,Pa C9=Xx;LOK[k]=V5-k;HIK[k]=k-Vs;Xc[k]=U8[v];D[k]=Xc[k]*Xd(v,k);}Yv Ww Yw){Yk<Hr)Lw,k)Wo Vu(Zh Ua&m)Kf X9?Y8[Jz]-Y8[Vz]:0;}Hn Reject>Ys run(Zc Jc,Zc to,Zc sh,Zc&Xp,Reject&U9)Zh{Zb j0=Jc;j0<=to;j0+=16 Yb mx=0,sum=Pc(j0+15<=to){Zb j=j0;j<j0+16;Px}}Y4{Zb j=j0;j<=to;Px}Vg mx>8)Yc Xp+=sum;if(U9(Xp))Yc}Yt}Hn Reject>Zc Vm(Kd,Zc Tf,Reject U9)Zh{if(U7)Zd 0;Ub a=Vz,b=Qj,c=Vx;if(Xw==2 Yb j=m.j,d=c+1,z=-Tf Zq!run(a,b-1,d-b,z,U9)||!run(j,c,a-j,z,U9)||!run(b,j-1,d-j-b+a,z,U9))Zd X7;Zd z;Vg Xw Yb V6[c],u=Xd(x,c),v=Xd(y,a)Zq Xh Kh>8)Zd X7;Zd Xc[a]*u+Xc[c]*v-D[a]-D[c]Wo Xp=-Tf;if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)Zd X7 Zq!run(a,b-1,c-b+1,Xp,U9)||!run(b,c,a-b,Xp,U9))Zd X7;Zd Xp;}Yv Tg(Kd,Zc Xp Y7 U7)Zd;Ub was=X9;X9+=Xp;Ub a=Vz,c=Vx;if(Xw==1){Lw,a);Lw,c)Lv Y0=a;k<=c;++k)Lw,k)Zq X9){Y0=was?a:0;k<=(was?c:H6);++k)Y8[W2=Y8[k]+D[k]Zq was&&Xp)Y0=c+2;k<=N;k++)Y8[k]+=Xp;}}};Vj rent;Ze Vk blend=0.253,alive=1.29,valuePrice=1.16;Ze Vk drop=2.4;Yd rerank(Yw,Zc u Yb i=Kr,Yq=Ts r=1./(Up)Vh Uf[24],Vi=0.002+100.0*Z5;Zc*Qt=C0.data()+24*u;Bz:X6[u]Yb j=Vy,p=V4(j-1)Vh join=sv(Kh*Z5 Uu(Kh,lost=sv(p,v)*Z5 Uu(p,v)Xa dv=W0(v,i+(i<j)),du=W0(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yn[j]T5[T6],pm=Yx[j]B1[T6];dCv=Jn*pm-Uc*om;dCu=om*L7[u]-pm*O[u]Lv{ll om1=Yn[T6]T5[j+1],pm1=Yx[T6]B1[j+1],om2=Yn[i]T5[j],pm2=Yx[i]B1[j];dCv=om1*Uc-pm1*Jn;dCu=O[u]*pm2-L7[u]*om2;}Za penV=Vi*Y1 0.5,0.06*dv)+V0 0.65*Za(dCv)Pq)Vh penU=Vi*Y1 0.5,0.06*du)+V0 0.65*Za(dCu)Pq)Xa entry=((penV<=penU?2:1)<<16)|v;Za forgone=p<0?0:lost-res[p]Vh Xo=join-rent*Tt-Te*forgone-(1-Te)*Lk[v]*Q8-Y1 penV,penU)-Vi*(0.25*abs(i-j)/N)Zq p>=0)Xo-=Q9*Vi*(Bm[p]/16.0)Zq v==X6[u].X0())Xo+=.35*Vi;Za z=join*r,reg=z-(Lk[v]+res[u])*r,di=abs(T6-j),fee=r*Tt Vh pu=dCu*(r*Xy),pv=dCv*(r*Xy)Vh Ll=V0 Y1 pu+.1*du,pv+.1*dv),-1.,3.)Vh H3=.29*Y1 8.,.2*Y1 du,dv))-.74*Y1 1.,.2*du)-.54*Y1 1.,.2*dv)Vh Lm=1.9*z+3.02*reg-1.16*Xh 0.,reg)-1.18*forgone*r-1.37*Y1 1.,fee);Lm+=H3-.4*Y1 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X6[u].X0());Lm-=alive*(p>=0?Bm[p]/16.:0.);Lm-=valuePrice*(.39*V0 pu,-1.,3.)+.25*V0 pv,-1.,3.)-.24*V0 Y1 pu,pv),-1.,2.)+.71*Ll+.51*V0 Ll,0.,2.));Xo=(1.-blend)*Xo*(r*4.9)+blend*Lm-drop*(T6==j)Xa k=Yq++;Y6 k&&Uf[Pk<Xo){Uf[k]=Uf[Pk;Qt[k]=Qt[Pk;--k;}Uf[k]=Xo;Qt[k]=entry;}}Vj initialExtraPrice(Yw Qi sum=Be;Wy)sum+=abs(Za(Jn)*Yx[N]-Za(Uc)*Yn[N])*Xy;Zd V0 0.003*N/(sum+0.1),0.45,4.0);}Va tableQ Yg[32],slotsQ[25][32];Ze Zi Zl B2;Yd fillQ(Zc u,Zn sh Yb cs=Y1 sh,(Zn)J6[u]);Ya<32;++i Yb h=slotsQ[cs][i];L2[i]=cs?C0[u*24+h]:u;}Cl initQ(Zn sh){Ya<=N;i++)Zl[i][N]=Zl[N][i]=0;Y0=1;k<=24;++k Qi prob=0,g=B5 j Q2 i=1;i<=k;++i)g+=Uj/i;Ya<k;++i){prob+=g/k;g-=Uj/(T6);Y6 j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Yo++u){fillQ(u,sh);Wy)Zl[Wf=(sr(Kh&Vf+((sr(Kh Vr<<19);}}Va oldP=2,GAP=6,coalP=3;Wl quick(B7,Ua&m){Zu r=Vb Xa u=Jl Zu(Zi(r))*N)Wx Zq Zc(r>>Kl(r H5 Vo)*na)H5];Vl(r&3)Lp&&Wr)u=BADA[((r H5 Vo)*Wr)H5]Xa id=0,x=Kr,e=L2[(r>>35)&31]Xa v=e Vo;if(Jl r>>47)&7)<oldP Cp){id=((r>>56)*Qn)>>8;Q0[id]Zq v<0||V4(x+1)==v){id=Y5.alternative(u,id,(r>>4)&255);Q0[id Lf}e=v Wo y=Vy Zq T2)Yc Ys X2=x<y;Ys X3=((e H5)&&((r>>40)&3))?Ys(e Vr:Ys(r>>42&1)Xa Jr=1+Jl(r>>50 Vo)*GAP)>>14)Zq Jl r
>>43)&7)<coalP)Jr=X3?V2[v]:Uk[u];{if(X3?(x+Zc(X2)<V5-8||x+Zc(X2)>Vs+8):(y-Zc(X2)<Kg-8||y-Zc(X2)>Qk+8))Yc Vg!(e H5)&&oldP>Zc(r>>47&7)Cp Yb ref=id;Jr=Pe(X3){Y6 y+Jr<N&&Y5.Yu[Zz[y+Jr-1]][ref]==Zz[y+Jr])++Jr Lv{Y6 x>=Jr&&Y5.Yu[Zz[x-Jr]][ref]==Zz[x+1-Jr])++Jr;}}Zc z=X3?y+Jr:x+1-Jr;Zc a=Vz=X2?Y1 x+1,Ld,z)):y;Zc b=Qj=X2?(X3?y:x+1):Y1 x,Xh y+1,z))Xa c=X2?Xh y,Y1 N,z)):x+1;Vx=c-1;Zc i=a?Zz[a-1]:N,j=Zz[b-1],k=Zz[c-1],A=Zz[a],D=Zz[b],C=c==N?N:Zz[c];Zi g=Zl[i][D]+Zl[j][C]+Zl[k][A],h=Zl[i][A]+Zl[j][D]+Zl[k][C];Jk=Zc(g&Xg-Zc(h&Xg;Jm=Zc(g Q1-Zc(h Q1;Kq=(Yn[c]T5[b])*(Uv)-(Yx[c]B1[b])*(Uo);Yt}Va crossed Yg[6],xc Yg,scan;Vj term,Js;Ze X5 Ln B2;Z6 Zc Bo(Yw,Zc a,Zc c Jj=Zz[a-1],v=Zz[c-1],V6[c];Zd Ln[u][y]+Ln[v][x]-Ln[u][x]-Ln[v][y];Cl pairCuts(Yw,Zc u Yb a=Kr+1,n=0,k[6]Zq a<N)Zb z=0;z<J6[u];z Hk b=Yi[C0[24*u+z]Vo]Xa d=abs(b-a)Zq!b||d<2 Xu v=Zz[b-1],V6[b]Xa A=W0(x,b)+W0(y,a)Xa B=W0(u,b-1)+W0(v,a-1)Xa g=Bo(s,W3-Zc(term*28000*Cm(d)/N+.16*Y1 9,Y1 A,B)))H4 n>=6&&g<=k[5]Xu t=Y1 n,5);Y6 t&&k[Pl<g)k[t]=k[Pl,Hs[t]=Hs[Pl,--t;k[t]=g;Hs[t]=y;n=Y1 6,n+1);}xc[u]=n;}Wl braid(Lg,Zc Yy,Zc C3 Jj=U0(N),x=Kr+1 Zq!xc[u]||x>=N)Ke y=Yi[Hs[U0(1+U0(xc[u]))]]Zq x>y)Qh(x,y)Zq!x||x+1>=y)Ke a=0,b=0,c=0,d=Ts Z1=-1e99;Xi<scan;j++){Zu w=Ki Xa i=1+Jl(w Wx*Yy)Wx Xa k=(w&15)<(Zn)C3?i:1+Jl(w>>8 Vo)*Yy)H5)Xa A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zq!A||A<0||B>=C||D>=N Xu f=w&16?Bo(s,A,C):Bo(s,B,D);ll Xb=(Yn[D]T5[B])*(Yx[C]B1[A])-(Yx[D]B1[B])*(Yn[C]T5[A])Vh q=f-Xb*Js;if(q>Z1)Z1=q,a=A,b=B,c=C,d=D,Kq=Xb;Vg!a)Cx;m.j=c;Z4 Cj=J1 Yb x=Pm,y=Zz[j-1],v=Us],w=Zz[j]Pv(y,w),t=sr(x,w)Pw;};Cj(a,c);Cj(b,d);Yt}Vj coins[4096];Va multiK,nShift;Wl fan(Lg,Za Uq,Za Z3,Za slack,Za&Wi){Zu a=Ki,b=Ki Xa u=Jl Zu(Zi(a))*N)Wx Zq Zc(a>>Kl(a H5 Vo)*na)H5];Vl!(a&3)&&Wr)u=BADA[((a H5 Vo)*Wr)H5]Xa i=Kr+1,e=L2[a>>35&31],v=e Vo;if(Zc(a>>46&7)<oldP Cp){Q0[(a>>56)*Qn>>8 Lf e=v Wo j=Vy Zq i==j||i-1==j)Yc Ys X3=e H5&&(a>>40&3)?Ys(e Vr:Ys(a>>42&1)Zq X3?W0(v,i-(i>j))>8:W0(u,j-(i<=j))>8)Ke x=i==N?N:Us],y=!j?N:Zz[j-1];ll q=Yn[j]T5[i],p=Yx[j]B1[i]Vh P=Xy*Z3*p,Q=Xy*Z3*q;Zc Jr=Zc(a>>43&7)<coalP?(X3?V2[v]:Uk[u]):1+Jl(a>>50)*nShift)>>14)Xa mn=i<j?(X3?j+1:0):j+1,mx=i<j?(X3?N:i-1):i-Pe(mn>mx)Ke k=X3?Y1 mx,j+Jr):Xh mn,i-Jr);Zi l=Zl[Wf,h=Zl[u][x]+Zl[y][v];Vk Vi=K0;Za th=1/Uq,Z1=B5 kept=-1;Zb t=0;t<multiK;t Hk w=k+(X3?t:-t)Zq w>mx||w<mn)w=X3?mn+t-1:mx-t+Pe(w<mn||w>mx)Xk Zc o=w?Zz[w-1]:N,d=w<N?Zz[w]:N;Zi ge=l+Zl[y][d]+Zl[o][x],Tf=h+Zl[o][d]Xa dg=Zc(ge&Xg-Zc(Tf&Xg,dr=Zc(ge Q1-Zc(Tf Q1 Vh Ws=coins[b&4095]*th;Za z=slack+dg*Vi-dr*2e-6-(Yn[w]T5 H9*P+(Yx[w]B1 H9*Q+Ws;if(z>Z1){Z1=z;Wi=Ws;kept=w;Jk=dg;Jm=dr;Xk}b>>=12;Vg kept<0)Yc k=kept;Vz=Y1{i,j,k});Vx=Xh{i,j,k})-1;Qj=i+j+k-Vz-Vx-1;Kq=(Yn[k]T5 H9*p-(Yx[k]B1 H9*q;Yt}Va maxBlock,extendC;Ji lift(Yh,Zo&w,Za Ws,Un,RNG&r Xj=Jz;Ys Xf=b-a<c-b;if(Y1 b-a,c-b)>4||c-a<3)Yc Zu keep[8]={};Z4&Qt=Xf?L9:L8;Z4 Cj=Xm v H8*p=&Qt[Li*v]Yz z=0;z<Li;z++)keep[z]|=p[z];}Xa l=Xf?b:a,h=Xf?c:b;Y0=Xf?a:b;k<(Xf?b:c);k++)Cj(Xx)Xa p Yg,t Yg,n=0,f=0;Ys spread=extendC&&U0(16)<extendC;Zc Jd=-1;Zb d=0;d<h-l;d Hk k=Xf?l+d:h-d-1,x=Xx;Ys force=keep[x>>6]>>(x&63)&1 Zq!force&&spread&&k==Jd){force=Kp Cj(x);Vg force Y7 n>=maxBlock)Yc t[n++]=x;if(spread&&((Xf?V2[x]:Uk[x])>1))Jd=k+(Xf?1:-1)Lv p[a+f++]=x;Vg!n||!f)Yc if(Xf){Bl(Lx+a,Lx+b,p+a+f);Bl(t,t+n,p+c-n)Lv{Th(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Bl(Lx+b,Lx+c,p+a+n)Wo dg=0,de=0,Vm=-w.Vu(m),u=V4(a-1),v=u;ll po=Yn[a],dc Q2 i=a;i<=c;i Hk x=i==c?V4(c):p[i],y=V4(i);Zi j=sr(u
,x),k=sr(v,y);dg+=Zc(j&Vf-Zc(k&Vf;de+=Zc(j Vr-Zc(k Vr;u=x;v=y;if(i==c)Xk Zc d=W0(x,i)Zq d>8)Yc Vm+=d*w.U8[x];dc+=(po-Yn[Yi[x]])*L7[x];po+=O[x];Vg Le+dc>B||dg*.001*Z5-de*2e-6-Z3*dc*Xy+Ws<=Zv*Vm)Yc Bl(p+a,p+c,Lx+a);s.W8(a,c-1);Le+=dc;s.Gi+=dg;s.Ei+=de;s.H7;w.Tg(s,m,Vm);Yt}Vj Bp[65536],therm,baseNoise;Va lenG,keepG;Ji heatBath(Lg,Za Uq,Un,Za&Wi Yb a=(Wr&&U0(4)Lp)?(Yi[T7]+1)%N:U0(N)Xa Wq=Y1 N-a,U0(16)<keepG?V2[Zz[a]]:1+U0(lenG))Xa b=a+Wq,V6[b-1],lo0=0,hi0=N-Wq;Zb i=a;i<b;i++Jj=Us];lo0=Xh lo0,Kg-i+a);hi0=Y1 hi0,Qk-i+a)Yz v:V9[u]Lt Vy<a)lo0=Xh lo0,Vy+1)Yz U3)if(Vy>=b)hi0=Y1 hi0,Vy-Wq);Vg lo0>hi0)Ke l=V4(a-1),h=V4(b);Z4 Xo=J1){Zi z=sr(i,j);Zd Zc(z&Vf*K0-Zc(z Vr*2.e-6;}Vh Q8=Z3*Xy*(Uv),beta0=Z3*Xy*(Uo)Vh c0=Xo(l,x)+Xo(y,h)-Xo(l,h)-Q8*Yn[a]+beta0*Yx[a];Zn Vq=Ki Vo;Za T=therm/Uq,ss=B5 Qs=-1;Za Z1=c0+T*baseNoise*Bp[Ki Vo]-Y1 2.e-3,Zv*8)Yz k=lo0;k<=hi0+Wq;k++Y7(k>=a&&k<=b)||(k<a?k:k-Wq)<lo0||(k<a?k:k-Wq)>hi0 Xu i=V4(k-1),j=V4(k)Vh z=Xo(i,x)+Xo(y,j)-Xo(i,j)-Q8*Yn[k]+beta0*Yx[k]Vh nx=Bp[(Vq+k)Vo]*T;if(z+nx>Z1)Z1=z+nx,Qs=k,ss=nx;Vg Qs<0)Yc Vz=Y1 a,Qs);Vx=Xh b,Qs)-1;Qj=Qs<a?a:b;Wp;Wi=Xh 0.,ss);Yt}Va invK,invQ Yg[12],nr Yg;Yd Ut{Z9 v Hk n=Ts Qg[12];Ye{if(Xc[Wf<-1e6 Uh x=Xc[Wf-Q8*res[u]Xa t=Y1 11,n)Zq n==12&&x<=Qg[11])Zf Y6 t&&x>Qg[Pl)Qg[t]=Qg[Pl,Tw[t]=Tw[Pl,t--;Qg[t]=x;Tw[t]=u;n=Y1 12,n+1);}nr[v]=n;}}Va layers;Vj Ti,Jt,recovery;Vj weightR,limitR,pruneR,Km;Ze array<ll,3>oldKey[24];Va Uy;Va tick,Bq;Vj caution;Va dead B2;Va nextK,stepK;Z6 Yv turn(K1,Zh Ua&m,Zc Xp Y7 w.U7){Vp;Zd Wo*Pt(t,p,Y9*x)Qy,T8;Qr(p+y,Ch+y,p,Y9*x);Qr(p,t,Y9*y)Wo was=w.X9;w.X9+=Xp;Zc Xz=was?Pf[Vz]:0;ll o=Yn[Vz],r=Yx[Vz]Yz k=Vz;k<=Vx;k Hk v=Xx;Z4&z=data0[v];Vy=k;Yn[W2=o+=z.o;Yx[W2=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Xc[k]=w.U8[v];w.D[k]=b*Ld,Xh l,h));Pf[W2=Xz+=w.D[k];Vg w.X9 Y7!was)fill(Pf+1,Pf+Vz+1,0)Zq!was)fill(Pf+Vx+2,Pf+N+1,Xz);Vl Xp)Y0=Vx+2;k<=N;k++)Pf[k]+=Xp;}s.W7;}Ji Tj;Va*track;Ji Lo(K1,Zh Ua&m,Za room,Un,Zc Ux Y7 Ux==Uy)Tj=Zp Zc Tf=w.Vu(m);oldKey[Ux]={Le,s.Gi,s.Ei};Z4 no=[]Wm{Yc}Xa v=Pn,m,Tf,no)Zq v==w.X7)Yc room-=v*Zv;if(Ux==Uy H8 fee=J1 Yb x=V4(i),y=V4(j)Zq x<0||y<0)Zd 0. Cd K7[3]={fee(Vz-1,Qj),fee(Vx,Vz),fee(Qj-1,Jz)}Vh Wt=Xh{K7[0],K7[1],K7[2],0.})Vh held=Zv*Ld,v)Vh score=(room+Y1 held,.38*Km)+Wt+.6*Jt)/Km;if(score<-.11)Ke K3=V0 Zc(8+score*12),0,15)+16*((Vx-Vz>35)+2*(v>0)+4*(Ux>0)+8*(Wt>.5*Km));Va good[256],Yq[256]Xa&f=Yq[K3],&g=good[K3]Zq f>=192)g/=2,f/=2;Ze RNG explore(337273)Zq f>48&&g*18<f&&explore.Z0(3))Yc nextK=(g+2)*10<f?16:34;++f;track=&g;}turn(s,w,m,v)Xa cuts[3]={Vz,Vz+Jz-Qj,Jz}Xa g=-1;Za low=1e5;Y0:cuts)if(k&&k<N Yb x=Zz[Pk,y=Xx Qq Vh z=Qp-.002*((e Q1*.001)-res[x]-Lk[y]Zq z<low)g=k,low=z;Vg g>0 Jj=Zz[g-1],v=Zz[g]Xa limit=Y1 J6[u],stepK)Xa n=Y1 invK,nr[v])Vh Z1=Ux?-Jt:0.,remain=Ts Br=Ux?-Jt-limitR*Km:0.;Za ceiling=Ux?pruneR*Km:0.;Ua more,C5;Zc arg1=N,arg2=N;Zh Ys branch=Ux&&!Tj;Za Xv=Z1,Wt=0.;Zc Ju=limit+n;Zc trials=Ju?nextK:B5 z0=0,Wq=1;Zc a0=Zz[g-1],b0=Zz[g];Zi Tf=Zl[a0][b0]Yz t=0;t<trials;t+=2 Yb z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;Zc i=g,j=g;if(z<limit)j=Yi[C0[u*24+z]Vo];Y4 i=Yi[Tw[z-limit]]+1;Zc Jr=Wq Zq++z0==Ju)z0=0,++Wq;if(i==j||i==j+1 Xu a=Y1 i,j),b=Xh i,j)Xa xi=i==g?a0:Pm,yi=i==g?b0:i==N?N:Us],xj=j==g?a0:j?Zz[j-1]:N,yj=j==g?b0:Zz[j];Zi one=Zl[xi][yj],two=Tf+(i==g?Zl[xj][yj]:Zl[xi][yi]);ll po=Yn[i],pp=Yx[i],O2=Yn[j]-po,P2=Yx[j]-pp;Zc k0=i>j?Xh a+1,b-Jr):Ld,a-Jr),k1=i>j?Y1 b-1,a+Jr):Y1 N,b+Jr)Pr k=X3?k1:k0;if(k==a||k==b)Zf Ua h;Zc L=h.a=Y1 a,k),D=Xh
b,k),C=h.b=a+b+k-L-D;h.c=D-Pe(L==Vz&&D-1==Vx&&C==cuts[1]Tv!w.U7&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8)Xu xk=k?Zz[Pk:N,yk=k<N?Xx:N;Zi A=one+Zl[xj][yk]+Zl[xk][yi],Z=two+Zl[xk][yk];h.dGi=Zc(A&Xg-Zc(Z&Xg;h.dEi=Zc(A Q1-Zc(Z Q1;h.dC=(Yn[k]-po)*P2-(Yx[k]-pp)*O2;Za rem=room+h.dGi*.001*Z5-.000002*h.dEi-h.dC*Z3*Xy;Zc d=w.Vu(h)Zq rem+Zv*d<=Br Xu p=Pn,h,d,Xm z){Zd rem<=Zv*z+Br;}H4 p==w.X7||rem<=Zv*p+Br Uh Kn=room+deltaF(s,h,1,Z3)Vh Hb=Kn-Zv*p;if(Hb<=Br)Zf array<ll,3>Uf{Le+h.dC,s.Gi+h.dGi,s.Ei+h.dEi}Xa ix=Ux;Y6 ix<=Uy&&oldKey[ix]!=Uf)ix++Zq ix<=Uy Tv Hb>0 Y7!Y2,h))Zf turn(s,w,h,p);Yt}{Z4 weak=Xm x,Zc y Y7 x==N||y==N)Zd 0.;Za q=Ba Qq;Zd q-Qp+.002*((e Q1*.001);}Vh opt=Xh{weak(xi,yj),weak(xj,yk),weak(xk,yi)});Hb+=Y1 ceiling,weightR*opt)Zq Hb<=La Xu x=Zz[L],y=Zz[D-1]Zq tick-dead[x][y]<Bq)Hb-=caution*Km;if(Hb<=La||!Y2,h)Tv Hb>Z1 Y7 branch)C5=more,Xv=Z1,Wt=remain;Z1=Hb;more=h;remain=Kn;arg1=x;arg2=y;}Vl h.a!=more.a||h.b!=more.b||h.c!=more.c){C5=h;Xv=Hb;Wt=Kn;}Br=Xh Br,La-ceiling);}}Vg more.b Y7 Lo(s,w,more,remain,Ly,Ux-1))Yt dead[arg1][arg2]=tick;if(C5.b&&!Tj){Tj=Kp if(Lo(s,w,C5,Wt,Ly,Ux-1))Yt}}}Ua inv;inv.a=Vz;inv.c=Vx;inv.b=cuts[1];inv.dC=-Kq;inv.dGi=-Jk;inv.dEi=-Jm;turn(s,w,inv,-v);Yc}Yp Survival{Zc Lb=0,n Yg,X1 Yg;Yv Tg(Yw){++Lb Qf Jj=Xx,v=V4(k+1)Zq n[u]&&X1[u]==v)n[u]++;Y4 n[u]=1,X1[u]=v;}}Za strength Y3 Kf n[a]&&X1[a]==b?Y1 1.,Za(n[a])/Xh Lb,1)):0.;}}Wa;Yp Trellis{using U64=Zu;Ze V3 M=3841,H=8192,K=12288,J=4096;Yp Arc{J8 v,Jd;Pd Front{Zc tail,Yu;Za score;Pd Set{U64 Uf;Zc head;ll Wb;U64 sig;Pd Map{Set Wu[M+1]Xa Yq=B5 Qt[H]={};X5 Wv[4][J],Yu[4][M+1];Yv Ww){Yq=0;memset(Qt,0,sizeof(Qt));memset(Wv,0,sizeof Wv)Wo slot(U64 x){Zn g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Y6 Qt[g]&&Wu[Qt[g]].Uf!=x)g=(g+1)&(H-1);Zd g Wo Cj(U64 x,U64 sig=0 Yb&i=Qt[slot(x)]Zq!i){i=++Yq;Wu[i]={x,-1,0,sig}Yz Hv<4;b++H8&w=Wv[b][(sig>>(b*12))&(J-1)];Yu[b][i]=w;w=i;}}Zd i;}}tables[2];Front line[2][K];Arc choice Yg[K];X5 p[M]Yg;U64 Uf[512],Q5[M],tag Yg,Hc[M]Xa n=B5 Bs=3840;Za Xz=0.283,Yu=Xz;Trellis(){RNG r(93979)Yz z=0;z<512;z++){Uf[z]=(Ki&~511ull)|z;if(z<505)tag[z]=Ki&~(U64(J-1)<<((z&3)*12));}}Yv save(Yw,Za Vd Y7 Vd<Yu||n>=Bs||n>=M-1)Zd;copy_n(J0,N,p[n++]);Yu+=(.985-Xz)/Bs;}Yv solve(Zk,Za Tk,Zc Wc=0,Za Z3=1.){copy_n(J0,N,p[n])Xa r=n+1-Wc;Wd(Q5,r,0);Wd(Hc,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->Ww);x->Wu[x->Cj(0)].head=0;u[0]={N,-1,0}Vh Wj=K0;Za Z1=Wg;Zc end=-1,idx=-1;Za Wi=0;Z4 w=[&]Y3{Zi h=Ca;Zd(h&Xg*Wj-(h Qz}Xa by[M]Qf Ps y->Ww)Yz j=0;j<r;j Hk v=p[j+Wc][k];Q5[j]^=Uf[v];Hc[j]^=tag[v];by[j]=y->Cj(Q5[j],Hc[j])Wo q=B5 ref=Xx,Q9=k?Zz[Pk:N;Wi+=w(Q9,ref)T5[k]*L7[ref]*Xy*Z3;Zb h=1;h<=x->Yq;h++){Set&Jc=x->Wu[h]Zq Jc.head<0)Zf Zb Hv<4;b++)Zb t=y->Wv[b][(Jc.sig>>(12*b))&(J-1)];t;t=y->Yu[b][t]){U64 Xp=Jc.Uf^y->Wu[t].Uf;Zc z=Xp&511 Zq(z&3)!=b||z>=N||Xp!=Uf[z]||lo[z]>k||hi[z]<k Uh Kn=-1e30;Zc arg Q2 i=Jc.head;i>=0;i=u[i].Yu Qi f=u[i].score+w(u[i].tail,z)Zq f>Kn)Kn=f,arg=i;}Kn-=Jc.Wb*L7[z]*Xy*Z3;Set&to=y->Wu[t];to.Wb=Jc.Wb+O[z]Zq q>=K)Zf choice[k][q]={(J8)z,(J8)arg};v[q]={z,to.head,Kn};to.head=q;if(t==by[r-1]Yb X1=k+1<N?Zz[W2:N;Za f=Kn-Wi+w(z,X1)-w(ref,X1)Zq f>Z1)Z1=f,end=k,idx=q;}++q;}Vg!q)Xk Qh(Kh;Qh(x,y);Vg end<0)Zd;Z4 Ck=Zz;Y0=end;k>=0;k--H8 a=choice[k][idx];idx=a.Jd;Ck[k]=a.v;Vg X4(Ck)&&scoreF(Ck)>s.F()+Wg Y7 fullCost(Ck)<=B)s.Ww Ck),Yj Vl Z3<2.5&&Zw<Tk)solve(s,Tk,Wc,Z3==1.?1.5:2.5);}}};Ze Trellis net;Yp Flow{Zu known Yg[8]={};X5 Jd Yg={},Ll Yg={}Xa periods=Ts turn=1.,nov=1.,response
=1.,switched=-1.;Yv observe(Yw,Za Xq Yb dif=0,Cj=0,dist=0 Qf Jj=Xx,v=k==H6?N:Zz[W2;Zu&Qt=known[u][v/64],h=Qc(v&63);dif+=v!=Jd[u];Cj+=!(Qt&h);Qt|=h;dist+=Y1 12,abs(Ll[u]-k));Ll[u]=k;Jd[u]=v;Vg++periods==1)Zd;Za z=dif+.03*N;turn+=.2*Cm(dif)/N-turn);nov+=.2*(Cj/z-nov)Vh movement=V0 dist/(9.*z)-(1.23-.46*Xq),-.55,.55);response=exp(0.5625*movement)Vh detect=nov;if(switched<0&&Xq<Ti&&Xq>=.18&&detect<0.07){switched=Xq;Ti=Xq;}}}K4;Yp Pivot{Zc mode=1,extent=12,outer=5;Zc every=2048,C3=5;Za heat=.35,Xz=.28;Yp Option{ll Xb;Za Uf;Zc cut,Hb,risk,Xp;Pd List{Option a[16]Xa n,edge;Yv put(Option q Yb j=n++;Y6 j&&a[j-1].Uf<q.Uf)a[j]=a[j-1],--j;a[j]=q;}Pd Pick{Ua m;Zc mid=0,Xp=Ts Xo=0,Uf=0;};Vj jitter(Za amp,Zn C2,Zc u,W5 amp*Bp[((C2^Zn(u*509+v))*0x9e3779b9u)H5];}Ys choose(Yw,Zh Zo&w,Zc h,Un,Za Ws,Za scatter,Zn C2,Pick&Ck){List X2[41],Xf[41]Xa sizes[2]={};Vk Wj=K0;Zh Ys clean=Bd+s.G>=1.;Ub f=Zz[h-1],t=Zz[h];Zn Bk=Zl[f][t]Pr n=X3?N-h:h;Z4 groups=X3?Xf:X2;Zb Je=0;Je<=Y1 n-1,extent);Je Hk i=X3?h+Je:h-Je;Zc u=X3?Us]:Pm Zq W0(u,h-1+X3)>8||(!Je&&mode==2))Zf Z4&q=groups[sizes[X3]];q.n=0;q.edge=u Zq!Je)q.put({0,0,h,0,0,0});Y4 Zb Wq=1;Wq<=Y1 n-Je,outer);Wq Hk c=X3?i+Wq:i-Wq;Ua m;Vz=X3?h:c;Qj=i;Vx=(X3?c:h)-1 Zq!Y2,m))Xk Zc Xp=Pn,m,w.Vu(m),[]Wm{Yc}H4 Xp==w.X7 Xu p=c?Zz[c-1]:N,d=c<N?Zz[c]:N;Zn Tf=Zl[p][d]+Zl[Pm][Us]];Zn Lm=X3?Zl[p][t]+Zl[Pm][d]:Zl[p][Us]]+Zl[f][d]Xa g=Zc(Lm&Xg-Zc(Tf&Xg,r=Zc(Lm Q1-Zc(Tf Q1;ll money=(Yn[Jz]T5 H9*(Yx[i]B1[Vz])-(Yx[Jz]B1 H9*(Yn[i]T5[Vz]);q.put({money,g*Wj-r*.000002-money*Z3*Xy-Xp*Zv,c,g,r,Xp});Vg q.n)++sizes[X3];}}Zb Ud<sizes[0];a++)Zb Hv<sizes[1];b++H8&x=X2[a];Z4&y=Xf[b]Xa u=x.edge,v=y.edge Zq(u==f&&v==t)||(mode==3&&u!=f&&v!=t))Zf Zn e=Zl[Wf Xa g=Zc(e&Xg-Zc(Bk&Xg,r=Zc(e Q1-Zc(Bk Q1 Vh C6=g*Wj-r*.000002+Ws;Za noise=jitter(scatter,C2,Kh Vh Q4-1.e-12;Ya<x.n;i++H8&l=x.a[i]Zq clean&&l.Uf+y.a[0].Uf<cutoff)Xk Xi<y.n;j++H8&z=y.a[j]Zq clean&&l.Uf+z.Uf<cutoff)Xk Ua m;Vz=l.cut;Vx=z.cut-1;Qj=Kr+1;m.j=Vy;Jk=g+l.Hb+z.Hb;Jm=r+l.risk+z.risk;Kq=l.Xb+z.Xb;Zc Xp=l.Xp+z.Xp;Za d=Ue,1,Z3)-Zv*Xp;if(d+Ws<=0 Uh X9=d+Ws+noise;if(X9>Ck.Uf)Ck={m,h,Xp,d,X9},Q4-1.e-12;}}}Zd Ck.mid!=0;Cl apply(K1,Zh Pick&Ck H8&m=Ck.m;Zc h=Ck.mid;Z4 b=Lx Zq Qj<h)rotate(b+Vz,b+Qj,b+h)Zq m.j>h)rotate(b+h,b+m.j,b+Jz);T9 s.W7;w.Tg(s,m,Ck.Xp);}Ys drive(K1,RNG&r,Za Uq,Un Yb h=1+U0(H6)Zq Wr&&U0(8)<C3)h=Y1 H6,Yi[T7]+1);Pick a;Zn C2=Ki Zq!choose(s,w,h,Ly,coins[C2&4095]/Uq,heat/Uq,C2,a))Yc apply(s,w,a)Zq!w.X9)Yj Yt}};Yd refreshValues(Yw){Zb Ud<N;++a){B8=-1e9;Zb c:X6[a])B8=Xh B8,sv(a,c)*Z5 Uu(a,c)-Te*Lk[c]);}Cl mirror(K1,Zn Zs){Bf=!Bf;Qh(O,L7);Qh(V9,K2);Qh(L8,L9);Th(topo.Ym,topo.Qm);Vv Yb l=lo[i];lo[i]=H6-hi[i];hi[i]=H6-l;Ce};Qh(res[i],Lk H9;xc[i]=0;Xi<i;j++){Qh(SR[i*N+j],SR[j*N+i]);Qh(Ln[W6,Ln[j]H9;Qh(tax[W6,tax[j]H9;Qh(Xc[W6,Xc[j]H9;Qh(dead[W6,dead[j]H9;}}Zb t=0;t<Qn;t Hk a Yg;Wd(a,N,-1);Yf Yb Q0[t]Zq v>=0)a[v]=u;}Ye Y5.Yu[u][t]=a[u];}Y5.B6;Z4 flip=[&](Zr&x){Th(x.p.Ym,x.p.Qm);x.W8(0,H6);};Qh(V2,Uk)Zq Wa.Lb){Survival tmp{};tmp.Lb=Wa.Lb;Wd(tmp.X1,N,-1)V8 a Hk b=Wa.X1[a]Zq b>=0)tmp.X1[b]=a,tmp.n[b]=Wa.n[a];}Wa=tmp;Vg K4.periods Yb Tf Yg;Wd(Tf,N,N)V8 a++){Tf[K4.Jd[a]]=a;K4.Ll[a]=H6-K4.Ll[a];}copy_n(Tf,N,K4.Jd)V8 a++){K4.known[a][N/64]&=~(Qc(N%64))Yz Hv<a;b++H8&x=K4.known[a][b/64];Z4&y=K4.known[b][a/64]Zq((x>>(b%64))^(y>>(a%64)))&1)x^=Qc(b%64),y^=Qc(a%64);}}}flip(s);flip(Ha);w.Ww s)Qf)Pf[W2=Pf[k]+w.D[k];Ya<Ho;i++)Th(net.p[i],net.p[i]+N)Xa lower Yg,upper Yg;Yf Yb a=Kg,b=Qk Yz v:V9[u])a=Xh a,Vy+1)Yz U3)
b=Y1 b,Vy-1);lower[u]=a;upper[u]=b;}Vk local=.47,dis=.65,Xb=.72;Ye V7(Xc[Wf>-100. Yb i=Kr,j=Vy;Z4 penalty=Xm a,Pa,Zc d Yb Qs=k-(d<k)Vh charge=Za((Yn[k]T5[d])*L7[a]-(Yx[k]B1[d])*O[a])*Xy;Zc Jr=Ld,Xh lower[a]-Qs,Qs-upper[a]));Zd Xb*V0 charge,-.4*Km,2.*Km)+dis*Km*Y1 1.,.24*Jr);}Vh fee=Y1 penalty(u,j,i),penalty(v,T6,j));Xc[Wf=sv(Kh*Z5-Kz(Kh-.075*Tt-local*(fee+Km*.55*abs(i-j)/N);}Jp;J3;}Ze V3 archEvery=32,archLen=5;Ze constexpr Za archStart=.29,archHeat=1.3;Ji arch(K1,RNG&r,Za Uq,Un Jj=U0(N)Zq Wr&&U0(3)Lp)u=T7 Xa v=L2[U0(32)]Vo;if(U0(3)Lp&&nr[u]){v=u;u=Tw[U0(Y1 nr[v],5))]Wo b=Kr+1,c=Vy Zq b+2>c)Ke l=Y1 b,1+U0(archLen)),q=Y1 N-c,1+U0(archLen)H4 U0(2))l=Uk[u]Zq U0(2))q=V2[v]Xa a=b-l,d=c+q;if(a<0||d>N)Ke lo0=Xh{b+1,Kg-4,V5-5}),hi0=Y1{c-1,Qk+6,Vs+5}H4 hi0<lo0)Yc ll L=Uo,R=Yn[d]T5[c],P=Uv,Q=Yx[d]B1[c]Xa V6[d-1],i=a?Zz[a-1]:N,j=d==N?N:Zz[d],f=Zz[b],t=Zz[c-1];Zn Cj=Zl[i][f]+Zl[t][j]+Zl[Wf;Zn sub=Zl[i][x]+Zl[u][f]+Zl[t][v]+Zl[y][j]Vh temp=archHeat/Uq;Za Z1=0;Pivot::Pick Ck;Zb h=lo0;h<=hi0;h Hk k=Zz[h-1],z=Zz[h];Zn A=Cj+Zl[k][x]+Zl[y][z],B0=sub+Zl[k][z];Ua m;Tx=b;m.j=c;Vx=d-1;Jk=Zc(A&Xg-Zc(B0&Xg;Jm=Zc(A Q1-Zc(B0 Q1;Kq=(Yn[h]T5[b])*P-(Yx[h]B1[b])*L+(Yx[c]B1[h])*R-(Yn[c]T5[h])*Q;Za Wt=coins[Ki&4095]*temp;Za raw=Jk*K0-Jm*2.e-6-Kq*Z3*Xy+Wt;if(raw+Zv*w.Vu(m)<=Z1)Zf Ua p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;Z4 no=[]Wm{Yc}Xa X2=Pn,p,w.Vu(p),no)Zq X2==w.X7 Xu Xf=Pn,p2,w.Vu(p2),no)Zq Xf==w.X7 Uh Xp=Ue,1,Z3)+Wt-Zv*(X2+Xf)Zq Xp<=Z1||!Y2,p)||!Y2,p2))Zf Z1=Xp;Ck={m,h,X2+Xf,Xp,Xp};Vg!Ck.mid)Yc Pivot::apply(s,w,Ck)Zq!w.X9)Yj Yt}Yp Drift{J8 lag[32]Yg;Zc at=Ts ema=-1;Za observe(Yw,Zc n,Za goal,Zc Kt,Za Tl,Za Q8 Yb different=0,index=at++%n;Vv Jj=Us],v=V4(T6);different+=lag[index][u]!=v;lag[index][u]=v;Vg at<=n)Zd 1.;Za Bt=(different+.05*N)/(Kt+.05*N)Vh ref=(N*(1.-exp(-Tl*8192*n*.46/N))+.05*N)/(goal+.05*N)Vh rel=V0 Bt/ref,.35,2.5)Zq ema<0)ema=rel;ema+=.17*(rel-ema);Zd pow(ema,Q8);}}drift;Yd anneal(Zk,X8,Lr,Za heat=Uj,Za mu0=Be Y7 heat>.5&&N>=50)K9(Qo+s.G));Vk curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;Ub mode=1,Yy=4,C3=6;Vk factor=2.09,initprice=0.71,pEnd=0.747;scan=2;term=.6;Za qq=1./Tc;Js=29000/(qq*100+.002);U4){xc[i]=0;Xi<N;++j)Ln[W6=Zc(Js*(qq*sv(i,j)-Kz(i,j)));}Js*=Xy;Vk live=0.874,kept=1.4,rho=.27,K6=.05;Za ema=-1;Zc hist Yg;Vv)hist[Us]]=V4(T6);Ub chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Za&d:Bp Qi u=(Zt(1048576)+.5)/1048576.;d=-log(-log(u));}weightR=.9;limitR=.5;pruneR=.7;Km=Up;layers=7;recovery=2.18;nextK=30;stepK=5;Ti=.34;Vk grantW=0.76,gateW=1,radiusW=1.5;Ub freq=8;caution=.6;Bq=17;Vk lose=2.52;invK=stepK;if(invK&&N>=50)Ut Vh Xq=0;Vk ramp=lose*1.875,pivot=.018;Ub liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Ya<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP=5;conf=1.5;Q9=.06;rent=.05;Zh Ys adapt=N>=20,Xr=heat>0.5;if(Xr){Qn=Y5.slot=0;Wd(V2,N,1);Wd(Uk,N,1);}Za Vi=0.001+38.0*Y1 0.01,Z5)Vh T0=adapt?Vi*(Xr?0.38:0.135):heat*C4(s,Vc,1)Vh Tend=adapt?Vi*0.055:T0*1e-4;Za Uq=Uj/T0,adj=Be;long X1=Ts Xz=Zw,invDur=Uj/Xh 1e-9,Z2-Xz);Yj long Vw=0,Ve=0;Zo H3;Zr peak;Za Hd=-Z8;Zc arcs=0 Zj Zh Z4&Qt:K2)arcs+=Zc(Qt Yl);Zh Zn Zs=N<50?0u:(4*arcs<N?6:13);Ub fq=15-mode;if(Zs)initQ(Zs);Ys Lc=Hp&&Le<=B;if(Lc){Wd(H3.U8,N,4);H3.Ww s);H3.U7=Kp Ye if(Kg||Qk!=H6)H3.U7=Zp}Za control=Uj;Zc Wk=0;Vk extra=(Hp)?initialExtraPrice(s):Be;Za Zv=Be,Z3=Uj;Z4 Tm=[&](){Lc=Zp if(!W1)Zd;Z4 p=Q6(Zz)Zq X4(p)&&Uw<=B)s.Ww p);Y4 s=Ha;W1=0;Yj}Vh Jv=.625
;Za Tn=.45;Za wave=.34,wake=B5 pairA Yg,pairB Yg,paid Yg,np=0;Z4 clearWave=[&](Y7!Jb)Zd;Ya<np;i Hk a=pairA[i],b=pairB[i];SR[a*N+b]-=Zn(paid H9<<17;Ca-=Zn(paid H9<<19;}Jb=Zp np=0;L6.syncGE(H4!W1)Yj};constexpr Za sens=.92,goalTune=1.1,startLag=.28;V3 tau=15;Ze Pivot dual;RNG pivotRng(Vc.s^0xabb195c18ULL)Zj;;Ve++Y7(Ve&255)Lp Qi t=Zw;tick=1+Bq+Zc(Ve>>10)L5*invDur;Xq=Vd;if(Jb&&(Vd>=wake||Vd>=Tn||Vd>=Jv||Vd>=.965))clearWave(H4 Lc&&!Jb&&Vd>=wave&&Vd<.925&&Vd+.01<Tn&&Vd+.009<Jv){wave=Vd+.036;wake=Vd+.007;Zc amount=V0 Zc(1.8e6/Uq),60,520)Yz k=1;k<N;k Hk a=Zz[Pk,b=Xx Zq Bm[a]<8||pivotRng.Z0(10)Uh K7=res[a]+Lk[b]-B9+Kz(W3 Zq K7<-.55*Km)Zf pairA[np]=a;pairB[np]=b;paid[np++]=amount;SR[a*N+b]+=Zn(amount)<<17;Ca+=Zn(amount)<<19;}Jb=Kp L6.H7;Vg Lc&&Vd>=Tn&&Vd<.956&&!(Ve&16383)){Tn+=.25;mirror(s,H3,Zs);Hd=-1e20;Z4 invert=[](Z4 Qt Yb Jd Yg;Wd(Jd,N,-1);Vv)if(Qt[i]>=0)Jd[Qt[i]]=i;copy_n(Jd,N,Qt);};invert(hist);Yk<Y1 tau,drift.at);k++)invert(drift.lag[k]);Vg Lc&&Vd>=archStart&&!(Ve&(archEvery-1)))Xi<Xh 1,256/archEvery);j++)Vw+=arch(s,H3,Vc,Uq,Ly)Zq Lc&&dual.mode&&Vd>=dual.Xz&&Vd<.982&&!(Ve&(dual.every-1))&&dual.drive(s,H3,pivotRng,Uq,Ly))++Vw;if(Hp&&Vd>=.08+Wa.Lb*.15)Wa.Tg(s)Zq Hp&&!(Ve&16383))K4.observe(s,Vd)Zq Hp Y7!Ho&&Vd>=net.Yu){K9(Z5);Jp;}net.save(s,Vd);Vg Hp&&Vd>=Jv&&Vd<.975&&!U2){Jv+=.085;Zr b=Ha;Za f=U6;net.solve(b,Z2,Ld,Ho-960)H4 U6>f+Wg&&U6-s.F()+Zv*W1>(Z3-1)*(Ha.Xb-Le)*Xy){s=Ha;if(Lc){W1=0;H3.Ww s);}}Vg N>=20&&(Ve&16383)Lp Y7!Ve||(Ve&Vf==0)J3;Vg Zs Y7 Cq)updateCoalitions(s,Vc)Zq Xr&&(Ve&4095)Lp Qi f=s.F(H4 f>Hd){peak=s;Hd=f;Vg(Ve&Vf==0){Y5.save(peak);Hd=-Z8;}Vg(Ve&511)Lp Jj=Jl Ve>>8)%N);rerank(s,u);rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,Zs);fillQ((u+1)%N,Zs);Vg Xr)Z3=Uj+initprice*extra*Xh Be,Uj-Vd/pEnd);Vl mu0>Be)Z3=Uj+mu0*Xh Be,Uj-1.2*Vd);Vg Lc Qi u=Vd/stopsoft;if(u>=Uj)Tm();Y4{if(Ve&&!W1)++Wk;if(Ve&&Cq){control=V0 control*exp(.10*(CH*.18-Wk/32.0)),.04,4.0);Wk=0 Zq!H3.U7&&(Ve Vo)Lp)H3.adjust(s);}Zv=Vi*.075*.25*control*pow(2.0/.075,u*u);}Vg adapt&&Ve&&Cq Qi rate=(Vw-X1)/8192.0;Za decay=Zs&&Xr?fade:0.01;Za Tl=factor*(Zs?1.2:Uj)*(Xr?0.019:0.003)*pow(decay,Vd*(1+curve*(1-Vd))*cooldown)Xa changes=0;Vv Yb&h=hist[Us]],v=V4(T6);changes+=h!=v;h=v;}Za goal=N*(1-exp(-kept*Tl*8192/N))Vh Bt=changes/(goal+.02)Zq Hp){Bt*=K4.response;if(Vd>=startLag)Bt*=goalTune*drift.observe(s,tau,goal,changes,Tl,sens);Vg ema<0)ema=Bt;ema+=(Bt-ema)*rho;Za step=V0-K6*log(.025+live*ema+(1-live)*rate/(Tl+1e-6)),-.06,.06);adj=V0 adj+step,-1.8,Uj);X1=Vw;}Uq=Uj/(T0*pow(Tend/T0,Vd)*exp(adj));}Jt=recovery/Uq;Ua m;Za Wi=-Pe(Zs&&Ve%GRate==0 Y7!heatBath(J2,Uq,Z3,Lc?Zv:0,Wi))Zf}Vl Zs&&(Vc.s>>60)<(Zn)mode Y7!((Vc.s&7)?braid(J2,Yy,C3):four(J2,Yy,C3)))Zf}Vl Zs&&Jl Vc.s>>60))<mode+fq Y7 Wm(Vc.s>>48&15)<chance Y7!fan(J2,Uq,Ly*Y1 10,W1),Wi))Zf}Vl!quick(J2))Zf}Vl!propose(J2,Zs)Uh d=Ue,1,Z3)Zq Lc Yb Tf=H3.Vu(m)Vh Ws=H2;Z4 rescue=[&]Cm bump Y7 Xw||Xq<pivot)Zd;Za grant=Ws*(lose+Xq*Xq*ramp)Zq Xq>=Ti+.01&&d+grant<=bump&&Jl Vc.s>>34)&15)<freq Y7 d+grant+radiusW*Km<=bump)Zd;Z4 K7=[&]Y3{if(a<0||b>=N)Zd 0.;Zc V6[b]Cd opt=Xh{K7(Vz-1,Qj),K7(Vx,Vz),K7(Qj-1,Jz)});grant=gateW*grant+grantW*opt;Vg d+grant>bump&&Y2,m)){Yp Hit{Zn Uf;Zc when;Za Ws;};Ze Hit table[32768];Zn Uf=(Zz[Vz]*509u+Zz[Qj])*509u+Zz[Vx];Uf=Uf*509u+Zz[Qj-1];Hit&e=table[(Uf*2654435761u)>>17]Zq e.Uf==Uf&&Vw-e.when<96&&Ws<e.Ws+.15/Uq)Zd;Uy=Xq>=Ti?layers:Pc(Lo(s,H3,m,d+Ws,Ly,Uy)){++*track;++Vw Zq!W1)Yj}Y4 e={Uf,Zc(Vw),Ws};}}Zq d+
Ws+Zv*Tf<=0){rescue(0);Zf}Z4 U9=Xm x){Zd d+Ws<=Zv*x;}Xa Xp=H3.Vm(s,m,Tf,U9)Zq Xp==Zo::X7||U9(Xp)Y7!Xw&&Xq>=pivot Yb z0=Zz[Vz],z1=Zz[Qj]Xa pay=H3.U7?0:H3.Xc[Vz]*H3.Xd(z0,Vz+Jz-Qj)+H3.Xc[Qj]*H3.Xd(z1,Vz);rescue(Zv*(pay-Tf));}Zf Vg!(Xw==2?fourPrec(W4:Xw?K8(W4:Y2,m))Y7!Xw&&Zc(Vc.s>>50&15)<liftR&&lift(s,m,H3,Ws,Ly,Vc)){Vw++Zq!W1)Yj}Zf Vg!Xw)turn(s,H3,m,Xp);Y4{Vp;H3.Tg(s,m,Xp);}}Y4{if(d<0&&d+(H2)<=0 Tv!Ja(W4)Zf Vp;}Vw++Zq!W1&&(d>0||Lc||Z3!=Uj)&&Le<=B)Yj}clearWave();Tm();Yj Wr=0;}Ze uint16_t J9 B2;Va Vn=0;Yd buildNetEdges(Y7!Ho){Vn=0;Zd;}U4)memset(J9[i],0,sizeof(uint16_t)*N)Yz r=0;r<Ho;++r){Zh X5*Qt=net.p[r];Yk+1<Hr)J9[Qt[k]][Qt[W2]++;}Vn=Ho;}Lq Ka Y3{if(a<0||b<0||a>=N||b>=N||!Vn)Zd Be;Zd Y1 Uj,Za(J9[a][b])/Vn);}Yp Band{using U64=Zu;Yp Ko{U64 a,b;Ko operator&(Ko x)Kf{a&x.a,b&x.b};}Ko operator|(Ko x)Kf{a|x.a,b|x.b};}Yv mark(Pa){Po|=Qc(k&63);}Yv del(Pa){Po&=~(Qc(k&63))Wo Wv()Kf a?Xn(a):64+Xn(b)Wo pop(Y7 a Yb i=Xn(a);a&=a-1;Zd i Wo i=Xn(b)+64;b&=b-1;Zd i;}Ys has(Pa)Kf(Po>>(k&63))&1 Wo Yq()Kf Bu(a)+Bu(b);}operator Ys()Kf a||b;}};Ze Ko Y8(Zc i){Zd{i<64?(Qc i)-1:Hl,i<=64?0ULL:(Qc(i-64))-1};}Ze V3 M=128,H=1<<16,W=1024,K=24;Yp Job{Zc at,to,early,late,Jc,X1,Wq,Z2;ll o,p;Ko V9,pref;Pd Line{Ko rem,due;Zc tm,X1;Zn hash;Za Xo;Pd Ed{Za raw,f;Zn code;Zc src;J8 Kb;Pd Back{J8 father,Kb;}Xa Yy=244,degree=15,Ju=112,cap=6;Za W9=1.;Za fee=0.188,noise=.044,alpha0=.24,disp=.12;Zc cutbin[W*(K+8)]Vh margin=.11,bins=126;Za noise0[4096]Vh wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Yg={}Xa tries=5,land=2;Za breadth=1.04,capRange=.6,wide=1.4;Hu>select(B7 Yb n=Y1{N,126,Ju/2+Zt(Ju)}H4 Qe>=chance Yb Xz=Zt(N-n+1)Zq Zt(5)Lp)Xz=Zt(2)?0:N-n;Wd(brk,N,1);Zd{Xz,Xz+n}Wo Yq=Y1 land,(n+10)/11)Vh He=Up,cash Yg,Kn Yg;Zc Ku Yg,C6[2]Xa X2=N,Xf Q2 i=1;i<N;i Hk a=Pm,b=Us]Vh ev=B9-Kz(W3;cash[i]=(ev-grip*(res[a]+Lk[b]))/He+mix*(Vn?Ka(W3:Wa.strength(W3);Ku[i-1]=i;}cash[0]=.5;Za g=1.e6;Zc Wv=Zt(N),Xv=Zt(N)Yz r=0;r<tries;r Hk i=1+Zt(H6),a=Pm Xa num=Y1 J6[a],14)Zq!num Xu u=X6[a][Zt(num)]Xa j=Kr Zq!j||abs(j-i)<n/6||abs(j-i)>capRange*N Uh b=cash[i]+cash[j]+(res[a]+Lk[u]-sv(a,u)*Z5+Kz(a,u))/He;if(b<g)Wv=i,Xv=j,g=b;}C6[0]=Wv;C6[1]=Xv;Za fuzz=wobble*(.5+Qe)Vh w=wide*Y1 N,Xh n,Zc(n*(1+Qe))))Yz i=1;i<N;++i Yb d=N;Xi<Yq;j++)d=Y1 d,abs(i-C6[j]))Vh z=(d*Yq-.42*n)/w;Za near=z;Kn[i]=near+breadth*cash[i]-fuzz*Bp[Vb Vo];brk[i-1]=0;}J7(Ku,Ku+n-1,Ku+H6,[&]Y3{Zd Kn[a]<Kn[b];});Yk<n-1;k Hk i=Ku[k];X2=Y1 i,X2);Xf=Xh i,Xf);brk[i-1]=1;}X2=Ld,X2-1);Xf=Y1 N,Xf+1)Zq X2<n/6)X2=Pc(N-Xf<n/6)Xf=N;Zd{X2,Xf}Wo Hf=0,tab[H]={},loc[H],own Yg,Jf[M],Ul;Zn Uf[M]Vh Xo[M][M],share[M],Q9[M],Wj,He;ll po[M],pp[M]Xa pi[M];Job Kb[M];Ed C1[W*(K+8)];Line X0[W],after[W];Back route[M][W];Band(){RNG gen(212733)Zj Z4&x:Uf)x=gen.Yu();}Za w Y3 Zh{Zi e=Ca;Zd(e&Xg*Wj-(e Qz}Yv prepare(B7,Zc l,Zc r,Ys T4){He=Up;Wj=K0;Zc m=0;Wd(own,N,-1)Yz i=l;i<r;Yb j=T6;Y6 j<r&&!brk[j-1])++j;Job&z=Kb[m++];z.at=i;z.to=j;i=j;}Ul=m;if(T4)Th(Kb,Kb+m);po[0]=pp[0]=pi[0]=0;Ya<m;i++H8&z=Kb[i]Xa a=z.at,b=z.to;Zc low=0,Hd=N;Wn Jj=Xx;own[u]=i;low=Xh low,Kg-k+a);Hd=Y1 Hd,Qk-k+a);}z.Wq=b-a;z.early=T4?r-Hd-z.Wq:low-l;z.late=T4?r-low-z.Wq:Hd-l;z.o=Uo;z.p=Uv Zq T4)Qh(z.o,z.p);z.Jc=Zz[T4?b-1:a];z.X1=Zz[T4?a:b-1];po[T6]=po[i]+z.o;pp[T6]=pp[i]+z.p;pi[T6]=pi[i]+z.Wq;Jf[i]=i;}sort(Jf,Jf+m,J1){Zd Kb[i].late<Kb[j].late;});Ya<m;i++)Kb[Jf[i]].Z2=i;Zc Vu=l?Zz[l-1]:N,Yu=r<N?Zz[r]:N;Kb[m].X1=T4?Yu:Vu;Kb[m].Jc=T4?Vu:Yu;Z4 arc=[&]Y3{Zd T4?w(b,a):w(W3;}Yz Ud<=m;a++Jj=Kb[a].X1,b=a==m?0:a+1,v=Kb[b].
Jc;Za z=arc(Kh;Q9[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(T4?Lk[u]-res[v]:res[u]-Lk[v]))+alpha0*(T4?Lk[u]:res[u]));}Ya<=m;i++){Job&d=Kb[i];d.pref={};d.V9={}Zq i<m)Y0=d.at;k<d.to;k Hk v=Xx Yz a:(T4?K2[v]:Co)Lt own[a]>=0&&own[a]!=i)d.V9.mark(own[a]);}Za Qg[K]Xa nn=0,ind[K]Xa k=i==m?0:T6;Xi<=m;j++Qi Vm=arc(d.X1,Kb[j].Jc)-Q9[j]+share[j?j-1:m]-share[i];Xo[W6=Vm/He;if(Vn&&j!=m&&j!=i&&j!=k Qi ns=T4?Ka(Kb[j].Jc,d.X1):Ka(d.X1,Kb[j].Jc)Zq ns>0.01)Vm+=0.12*He*ns;Vg j==m||j==i||j==k Uh z=Vm-disp*He*(.014*abs(pi[k]-pi[j])+.2*Y1 4,Xh{0,Kb[j].early-pi[k],pi[k]-Kb[j].late}))H4 nn==degree&&Qg[nn-1]>=z Xu t=Y1 nn,degree-1);Y6 t&&Qg[Pl<z)Qg[t]=Qg[Pl,ind[t]=ind[Pl,--t;Qg[t]=z;ind[t]=j;nn=Y1 nn+1,degree);}Xi<nn;j++)d.pref.mark(ind[j]);}}Yv scan(Zk,X8,Zc l,Zc r,Ys T4,Za Tk){prepare(s,Vc,l,r,T4)Xa m=Ul;Line*x=X0,*y=after;x[0]={Y8(m),Y8(m),0,m,0,0}Xa n=1,Z1=-1,ix=Ts Hd=1.e-12,low=-1.;Zc owner=0,id0=-1;Za ev=fee*He*(.4+1.2*Qe),eta=noise*He*1.7*Qe Vh inv=W9*Xy/He;ev/=He;eta/=He;Ya<4096;i++)noise0[i]=eta*Bp[Vb Vo];Yk<m&&n;k++Ps Zc num=0;Hf++Xa C7[256]={}Vh floor=low-margin;Ko suffix={~Y8(k+1).a&Y8(m).a,~Y8(k+1).b&Y8(m).b}Yz j=0;j<n;j++H8&t=x[j];Ko a=t.rem;Zc w=Jf[t.due.Wv()],expires=Kb[w].late,at=t.tm;if(expires<at Xu v=t.X1;Ko heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Xa gaps=heads.Yq();Ko Kv=(heads|Kb[v].pref)&a;Zc Bk=heads.Wv(H4 Bk+1<m&&a.has(Bk+1))Kv.mark(Bk+1)Zq expires==at)Kv={},Kv.mark(w);Y6 Kv Yb i=Kv.pop();Z4&z=Kb[i]Zq z.early>at||z.late<at||(i!=w&&expires<at+z.Wq)||(z.V9&a)Xu g=gaps+Zc(i&&a.has(i-1))+Zc(a.has(T6))-Pe(g>cap)Zf ll C=Pc(i!=Bk){Ko b=a&Y8(i);Y6 b Jj=b.Wv()Xa e;if(u<64){U64 Q5=(~b.a)&(Hl<<u)Zq Q5){e=Xn(Q5);b.a&=(Hl<<e)Lv{e=64;b.a=0;}}Y4{U64 Q5=(~b.b)&(Hl<<(u-64));e=64+Xn(Q5);b.b&=(Hl<<(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Za d=t.Xo+Xo[v][i]-C*inv;Ko tail=a;tail.del(i)Zq tail.a==suffix.a&&tail.b==suffix.b Qi Xb=d+Xo[i][W2 Zq Xb>Hd)Hd=Xb,Z1=k,owner=j,id0=i;}Zn h=t.hash^Uf[i]Xa b=(h+Uf[i]*13585u)H5;Za fit=d-ev*g+noise0[Vb&4095]Zq fit<floor&&n>Yy/2&&h!=0 Xu e;if(tab[b]==Hf&&C1[loc[b]].code==h&&C1[loc[b]].Kb==i){e=loc[b]Zq d<=C1[e].raw)Zf C7[cutbin[e]]--Lv tab[b]=Hf,loc[b]=e=num++Xa bin=84+Zc(V0(fit-low)*bins,-84.,171.));C7[bin]++;cutbin[e]=bin;C1[e]={d,fit,h,j,(J8)i};}}Zc cap=Yy,Hg=255;Y6 Hg>0&&cap>C7[Hg])cap-=C7[Hg--]Zq num>=Yy)low+=(Hg-84)/bins;Y4 low=Xh-2.5,low-.2);n Q2 Ud<num&&n<Yy;a Hk b=cutbin[a]Zq b<Hg||(b==Hg&&--cap<0)Xu j=n++;Z4&c=C1[a]Xa i=c.Kb;Z4&z=Kb[i];Z4&t=y[j];t=x[c.src];route[k][j]={(J8)c.src,(J8)i};t.Xo=c.raw;t.rem.del(i);t.due.del(z.Z2);t.tm+=z.Wq;t.X1=i;t.hash=c.code;}Qh(x,y);Vg Z1>=0 Yb ids[M];ids[Z1]=id0;ix=owner;Y0=Z1-1;k>=0;k--H8 z=route[k][ix];ids[k]=z.Kb;ix=z.father;}Z4 p=Zz;Zc a=T4?r-pi[Z1+1]:l;Yk<=Z1;k++H8&z=Kb[ids[T4?Z1-k:k]]Yz j=z.at;j<z.to;j++)p[a++]=Zz[j];Vg!X4(p))Zd;if(Uw>B)W9=Y1 32.,W9*1.35);Y4{W9=Xh 1.,W9*.91)Zq scoreF(p)>s.F()+1.e-12)s.Ww p),Yj}}}Yv apply(Zk,X8,Za Tk){Y6 Zw<Tk H8[l,r]=select(s,Vc)Xa a=r-l;scan(s,Vc,l,l+a,Zt(2),Tk);}}};Yd polish(Zk,Lr){Z7>firstSucc(N),lastPred(N);Ys Hh=Kp Y6 Hh&&Zw<Z2){Hh=Zp Zb Ud<N&&Zw<Z2;a++)Zb Wq=1;Wq<=4;Wq++)Zb dir=0;dir<2;dir++)Zb d=1;d<N;d++){Ua m;Xw=Pc(dir==0){Tx=a+Wq;Vx=Qj+d-1 Lv{Qj=a;Vx=a+Wq-1;Vz=a-d;Vg Vz<0||Vx>=N||Qj>Vx)Xk Wp Zq Ue,1)>Wg&&Ja(W4){Vp;Hh=Kp}Vg Pg)Xk U4 Yb fs=N,lp=-1;Bz:K2[Us]])fs=Y1 fs,Vy)Yz u:V9[Us]])lp=Xh lp,Kr);firstSucc[i]=fs;lastPred[i]=lp;}Zb Ud+2<N&&Zw<Z2;++a Yb x=Zz[a],cMax=Y1{H6,hi[x],firstSucc[a]-1})Yz c=a+2;c<=cMax;++c Yb
y=Zz[c]Zq lo[y]>a||lastPred[c]>=a)Zf Ua m{};Xw=1;Tx=-1;Vx=c;deltaSwap(W4 Zq Ue,1)>Wg&&Td(W4){Vp;Hh=Kp Xk}}}}Yj}Yd Ql(Zr&Qa,Qx&Wh){Zr Qb;Qb.Ww Wh);Ys improves=Qa.Xb>B?Qb.Xb<Qa.Xb:Qb.Xb<=B&&Qb.F()>Qa.F()+Wg;if(improves&&X4(Wh)){Qa=Lu(Qb);Yr(Qa);}Cl mergeChains(Zk,X8,Zc X2,Zc Xf,Za Hi){Yp Chain{Z7>jobs,required;Zg<ll>Wb{0};}Um[2];Z7>color(N,-1),Qg(N,0)Xa X3=0;Ub run=1+Zt(6)Yz k=X2;k<Xf;Yb Tk=Y1 Xf,k+1+Zt(run))Zj;k<Tk;++k C9=Xx;Chain&c=Um[X3];color[v]=X3;c Qd.Ky;Qg[v]=Zc(c Qd Yl);c.Wb.Zm c.Wb.Hm+Jn);}X3^=1;Vg Ty.Xs)Zd;Zb d=0;d<2;++d)Bz:Um[d]Qd Yb Bv Q2 u:Co Lt color[u]==1-d)Bv=Xh Bv,Qg[u]);Um[d].required.Zm Bv);}Ub n0=Um[0]Qd Yl,n1=Ty Yl,To=2*(n1+1);Vk Xl=-1e100;B4>dp((n0+1)*To,Xl);Zg<Zn char>Qw(dp Yl,0);Ub Vu=V4(X2-1),after=V4(Xf);Vk gainWeight=Qo+s.G);Z4 arc=Xm u,W5 gainWeight*sv(Kh Uu(Kh;};dp[0]=dp[1]=0;Ya<=n0;++i)Xi<=n1;++j Yb Wc=i*To+2*j,k=X2+i+j;if(dp[Wc]==Xl&&dp[Wc+1]==Xl Xu prev0=i?Um[0]Qd[i-1]:Vu,prev1=j?Ty[j-1]:Vu;ll Ci=L0+Yn[X2]+Um[0].Wb[i]+Um[1].Wb[j]Yz d=0;d<2;++d Yb h=d?j:i,other=d?i:j;Zh Chain&c=Um[d]Zq h==Zc(c Qd Yl)||c.required[h]>other Xu v=c Qd[h]Zq k<V5||k>Vs Uh f0=dp[Wc]+arc(prev0,v),f1=dp[Wc+1]+arc(prev1,v)Xa dest=d?Wc+3:Wc+To;dp[Ls=Xh f0,f1)-Hi*Za(Ci*Uc)/B;Qw[Ls=f1>f0;}}Zc i=n0,j=n1,off=i*To+2*j;Zc d=dp[off+1]+arc(Ty.Hm,after)>dp[off]+arc(Um[0]Qd.Hm,after);Z7>p=Zz;Y0=Xf-1;k>=X2;--k Yb Jd=Qw[i*To+2*j+d];Hq=d?Ty[--j]:Um[0]Qd[--i];d=Jd;}Ql(s,p);Cl Hj(Zk,X8,Zc Yy,Zc maxRun,Za Hi,Lr){Yp Unit{Zc Bw,end,Bx,latest;ll Wb,Z3;};Zg<Unit>Ul;Z7>owner(N)V8 Yb b=Y1 N,a+1+Zt(maxRun));Unit u{a,b,0,N,Uo,Uv}Yz h=a;h<b;++h C9=Zz[h];owner[v]=Ul Yl;u.Bx=Xh u.Bx,V5-(h-a));u.latest=Y1 u.latest,Vs-(h-a));}Ul.Zm u);a=b;}Ub n=Ul Yl;Yy=Y1 Yy,n);Ub masks=1<<(Yy-1),Ju=2*Yy,Wu=masks*Ju;Vk Xl=-1e100;Z7>needed(n*Yy,0)Yz X0=0;X0<n;++X0)Zb t=0;t<Yy&&X0+t<n;++t){Zh Unit&u=Ul[X0+t]Yz h=u.Bw;h<u.end;++h)Zb p:V9[Zz[h]]Yb idx=owner[p]Zq idx>=X0&&idx!=X0+t)needed[X0*Yy+t]|=1<<(idx-X0);}}Vk Wj=Qo+s.G);B4>link(n*(4*Yy+1))Yz Ud<n;++a)Zb b=Ld,a-2*Yy);b<Y1 n,a+2*Yy+1);++b Yb x=Zz[Ul[a].end-1],y=Zz[Ul[b].Bw];link[a*(4*Yy+1)+2*Yy+b-a]=Wj*sv(x,y)Uu(x,y);}B4>dp(Wu,Xl),Yu(Wu);Zg<Zn J8>back((n+1)*Wu);Z7>Yq(masks),advance(1<<Yy)Yz m=1;m<masks;++m)Yq[m]=Yq[m>>1]+(m&1)Yz m=1;m<(1<<Yy);++m)advance[m]=(m&1)?1+advance[m>>1]:0;dp[Yy-1]Q2 Jg=0;Jg<n;++Jg Y7(Jg&7)Lp&&Pg)Zd;fill(Yu.Ym,Yu.Qm,Xl)Yz m=0;m<masks;++m Yb X0=Jg-Yq[m]Zq X0<0||X0>=n Xu Jh=m<<Pe(n-X0<Yy&&(Jh>>(n-X0))Xu Qs=Ul[X0].Bw;ll Ci=L0+Yn[Qs]Yz Q5=Jh;Q5;Q5&=Q5-1){Zh Z4&u=Ul[X0+Ur(Q5)];Qs+=u.end-u.Bw;Ci+=u.Wb Wo Jw=((1<<Y1 Yy,n-X0))-1)&~Jh Zj;Jw;Jw&=Jw-1 Yb t=Ur(Jw),b=X0+t Zq(needed[X0*Yy+t]&~Jh)||Qs<Ul[b].Bx||Qs>Ul[b].latest Xu combined=Jh|(1<<t),Je=advance[combined],dest=(combined>>(Je+1))*Ju+Yy+t-Je;Za Z1=Xl;Zc Q9 Q2 z=0;z<Ju;++z Qi Kn=dp[m*Ju+z]Zq Kn==Xl Xu a=X0+z-Yy;if(a>=0)Kn+=link[a*(4*Yy+1)+2*Yy+b-a]Zq Kn>Z1){Z1=Kn;Q9=m*Ju+z;}Vg Z1==Xl)Zf Z1-=Hi*Za(Ci*Ul[b].Z3)/B;if(Z1>Yu[Ls){Yu[Ls=Z1;back[(Jg+1)*Wu+Ls=Q9;}}}dp.Qh(Yu)Wo z=max_element(dp.Ym,dp.Ym+Ju)-dp.Ym Zq dp[z]==Xl)Zd;Z7>p(N)Xa end=N;Zb Jg=n;Jg>0;--Jg Yb X0=Jg-Yq[z/Ju],idx=X0+z%Ju-Yy;Zh Z4&u=Ul[idx];end-=u.end-u.Bw;Bl(Lx+u.Bw,Lx+u.end,p.Ym+end);z=back[Jg*Wu+z];}Ql(s,p);Cl exactBudget(Zk Y7 N>18||Le<=B)Zd;Ub Bs=1<<N;Zg<ll>Ci(Bs,L0),Z1(Bs,B+1);Zg<Zn char>Qw(Bs);Z7>Bv(N,0);Wy)Zb p:Co)Bv[v]|=1<<p;Z1[0]Q2 Vq=0;Vq<Bs;++Vq Y7 Vq)Ci[Vq]=Ci[Vq&(Vq-1)]+O[Ur(Vq)]Zq Z1[Vq]>B Xu Qs=C8(Vq)Yz X2=(Bs-1)^Vq;X2;X2&=X2-1 C9=Ur(X2)Zq(Bv[v]&~Vq)||Qs<V5||Qs>Vs)Zf ll Xb=Z1[Vq]+Ci[Vq]*
Uc+Jn*POUT[v]Xa dest=Vq|(1<<v)Zq Xb<Z1[Ls){Z1[Ls=Xb;Qw[Ls=v;}}Vg Z1.Hm<=B){Z7>p(N)Xa Vq=Bs-1;Y0=H6;k>=0;--k){Hq=Qw[Vq];Vq^=1<<Hq;}s.Ww p);Yj}}Ji smallSearch(Zk,Lr){Z7>Wh(N),Bv(N);Wy)Q3)Bv[v]|=1<<u;Zn visits=0;Ys stopped=Zp Z4 dfs=[&](Z4&&self,Pa,Zc Vq,ll Ci,ll Xb,Za g,Za e)->Yv{if((++visits&4095)Lp&&Pg)stopped=Kp if(stopped||Xb>B)Zd;if(k==N Qi f=logq(g)-Za(Xb)/B-0.002*e;if(f>U6){s.Ww Wh);Yj}Zd;}Wy Lt!(Vq&(1<<v))&&Vs<k)Zd;Wy Y7(Vq&(1<<v))||(Bv[v]&~Vq)||V5>k Xu X1=k?Wh[Pk:-1;Wh[k]=v;self(self,k+1,Vq|(1<<v),Ci+Jn,Xb+Uc*Ci+POUT[v]*Jn,g+sv(Pi,e+rv(Pi);}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;Cl exactWindowDP(Zk,Lr Y7 Pg)Zd;Zg<Z7>>C(N+1);Zg<ll>forcedO(N+1,L0)Xa maxC=0;Yk<=Hr){Wy Y7 Vs<k)forcedO[k]+=Jn;Vl V5<k&&Vs>=k)C[k].Ky;}maxC=Xh maxC,Wm C[k]Yl)Zq maxC>20)Zd;}Zg<Z7>>bitOf(N+1,Z7>(N,-1));Yk<=Hr)Zb Hv<Wm C[k]Yl;++b)Ht[C[k][b]]=b;Z4 solveLinear=[&]Cm Wj,Za Z3)->Z7>{Yp St{Zi Vq;X5 X1;Za Kn;Zc Qw;};Zg<Zg<pair<X5,X5>>>Hc(N+1);Zg<Zg<St>>lay(2);lay[0].Zm{0u,-1,Be,-1});V3 HSIZE=1<<20,MAX_ST=24000;Zg<Zu>hkey(HSIZE,Hl);Z7>hval(HSIZE,-1),Tp;Tp.reserve(16384);Yk<Hr Y7(k&7)Lp&&Pg)Zd{}Xa By=0,Jx=-1;Z7>elig;Wy)if(V5<=k&&Vs>=k){elig.Ky Zq Vs==k Y7 Ht[v]>=0)By|=1<<Ht[v];Y4 Jx=v;}}Zc szK=Wm C[k]Yl,nextBit[22]Yz Hv<szK;++b)nextBit[b]=bitOf[W2[C[k][b]];Yp EI{Zc v,ob,nb;Zi preq;};Zg<EI>einf;Bz:elig){Ys blk=Zp Zi preq Q2 u:Co Y7 Qk<k Xu bu=Ht[u]Zq bu>=0)preq|=1u<<bu;Y4{blk=Kp Xk}Vg!blk)einf.Zm{v,Ht[v],bitOf[W2[v],preq});}Z4&curL=lay[k&1];Z4&Jy=lay[!(k&1)];Jy.clear()Yz Qs:Tp){hkey[Qs]=Hl;hval[Qs]=-1;}Tp.clear()Yz si=0;si<Wm curL Yl;++si){Zh St&st=curL[si];Zi missM=Kx By&~st.Vq;Zc nMiss=C8(missM)+(Jx>=0?1:0)Zq nMiss>1)Zf ll Ci=forcedO[k];Zi mm=st.Vq,proj=0;Y6 mm Yb b=Ur(mm);mm&=mm-1;Ci+=O[C[k][b]]Xa nb=nextBit[b]Zq nb>=0)proj|=1u<<nb;}for(Zh Z4&ei:einf C9=ei.v;if(ei.ob>=0&&((st.Vq>>ei.ob)&1u)Tv nMiss==1 Y7 Jx>=0 Y7 v!=Jx)Zf}Vl ei.ob<0||!((missM>>ei.ob)&1u))Zf Vg(ei.preq&~st.Vq)!=0)Zf Zi nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Vh lk=st.X1>=0?(Wj*sv(st.Pi Uu(st.Pi):Be;Za nv=st.Kn+lk-Z3*Za(Ci*Uc+Jn*POUT[v])*Xy;Zu Uf=((Zu)nm<<10)|(Zu)(v+1)Xa h=Jl Uf*0x9e3779b97f4a7c15ULL)>>(64-20));Y6 hkey[h]!=Hl&&hkey[h]!=Uf)h=(h+1)&(HSIZE-1)Zq hkey[h]==Hl){hkey[h]=Uf;hval[h]=Wm Jy Yl;Tp.Zm h);Jy.Zm{nm,(X5)v,nv,si})Lv{Zc ix=hval[h]Zq nv>Jy[ix].Kn){Jy[ix].Kn=nv;Jy[ix].Qw=si;}}}Vg Jy.Xs)Zd{}Zq Jy Yl>MAX_ST){J7(Jy.Ym,Jy.Ym+MAX_ST,Jy.Qm,[](Zh St&a,Zh St&b){Zd a.Kn>b.Kn;});Jy.U5(MAX_ST);}Hc[W2.reserve(Jy Yl)Zj Z4&v:Jy)Hc[W2.emplace_back(v.X1,v.Qw);}Z4&fin=lay[N&1]Zq fin.Xs)Zd{}Xa bi Q2 i=1;i<Wm fin Yl;++i)if(fin[i].Kn>fin[bi].Kn)bi=i;Z7>ord(N)Xa ci=bi;Y0=N;k>=1;--k){ord[Pk=Hc[k][ci].Wv;ci=Hc[k][ci].Xv;}Zd ord;}Vh Z3=Uj;Zb it=0;it<5&&Zw<Z2;++it Qi Wj=Qo+(U2?s.G:Ha.G));Z4 p=solveLinear(Wj,Z3)Zq p.Xs)Xk ll c=Uw Vh prevBest=U6;Ql(s,p)Zq c>B)Z3=Y1 1e6,Z3*2.5+0.5);Vl Z3>Uj)Z3=Xh Uj,0.5*(Uj+Z3));Vl it>=1&&fabs(U6-prevBest)<Wg)Xk}}Zc main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Vk TL=atof(envs("ROUTE_TL","4.75"));RNG Vc(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);readAll();N Ph;L0=Xt;B=Xt;Qv.U5(N);O.U5(N);L7.U5(N);POUT.U5(N);Bd=0;Vv){Qv[i]=readReal();O[i]=Xt;L7[i]=Xt;POUT[i]=Xt;Bd+=Qv[i];Cz+=L7[i]*L0+O[i]*POUT[i];}SR.assign(Zx)N*N,0)Py]=Y1 B3,100000u)Py]|=Y1 B3,1000u)<<17;Zc M Ph;K2.Wz,{});V9.Wz,{})Yz e=0;e<M;e++Jj Ph-1,v Ph-1;K2[u].Ky;Co.Zm u);}lo.U5(N);hi.U5(N);Vv){lo[i]Ph-1;hi[i]Ph-1;}U=Bd+100.0*(H6);Xy=Uj/Cm)B;Pb;Vv)Ce}Vh maxRowS Q2 Ud
<N;a++Qi m Q2 Hv<N;b++)m=Xh m,sv(W3);maxRowS+=m;}Tc=Xh Uj,Bd+0.7*maxRowS);toll=.15;slotPrices();K9(Uj/Tc);Uz;Cr>Q7;Z7>edf=Kw[](Zc,W5 Vt(v);}H4 edf.Xs||!X4(edf)){V1 none(N,0);edf.clear();edfFrom(none,0,&edf);}Pj"edf",edf}H4 N>1)Pj"sidney",Q6(sidneyOrder(Y1 TL*0.14,Zw+0.55)))}H4 N>1)Pj"nn",Kw[](Zc X1,W5 X1<0?1e-9*Vt(v):wEdge(Pi;})})Vh Qu=Pc(N>1&&N<=600)Pj"cc",Q6(cycleCoverPath(Qu))}H4 N>10)jointSeeds(Q7,Vc,TL*0.13);Zr Jo;Ys have=Zp Za bestSeedF=-Z8;ll We=numeric_limits<ll>::Xh)Zj Z4&[name,p]:Q7 Y7!X4(p))Zf ll c=Uw Vh f=scoreF(p);Ys better=!have||(c<=B&&(We>B||f>bestSeedF))||(c>B&&We>B&&c<We)Zq better){Jo.Ww p);have=Kp bestSeedF=f;We=c;}Vg!have Y7!X4(edf))Zd 1;Jo.Ww edf);}Yr(Jo);Ys exact=N<=10&&smallSearch(Jo,TL*0.8)Zq N>=2&&!exact){exactBudget(Jo);exactWindowDP(Jo,Y1 TL*0.25,Zw+0.45)H4 Jo.Xb>B){Hj(Jo,Vc,7,1,1e10,TL*0.2)Yz Jq=0;Jq<8&&Jo.Xb>B&&Zw<TL*0.18;++Jq)mergeChains(Jo,Vc,0,N,1e6)Yz restart=0;Jo.Xb>B&&Zw<TL*0.96;++restart){Zr Tq=Jo;if(restart%3==1){Zh Z4&p=Q7[Zt(Q7 Yl)].Xv;if(X4(p))Tq.Ww p);}budgetPhase(Tq,Vc,Y1 TL*0.96,Zw+TL*0.065)H4 Tq.Xb<Jo.Xb)Jo=Lu(Tq)Zq Jo.Xb>B)Hj(Jo,Vc,7,1+Zt(5),1e10,TL*0.96);}}Yr(Jo);{Zc mobility=0;U4)mobility+=hi[i]-lo[i]Vh cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;anneal(Jo,Vc,TL*(N<50?.962:cutoff),.7);Jo=U2?Jo:Ha;if(N>=50&&!U2 Qi tm=Zw Zq Ho)Cs.945,tm+TL*0.05));buildNetEdges()Vh preBF=U6;Ze Band w;w.apply(Jo,Vc,TL*.98)Zq Ho&&U6>preBF+Wg&&Zw<TL*.990){Jo=Ha;Cs.992,Zw+TL*0.015),Ld,Ho-960));}}}Zr s=U2?Jo:Ha;polish(s,TL*0.994)Zq!U2&&Zw<TL){s=Ha;polish(s,TL);}}Qx&out=U2?Jo.p:Ha.p;string buf Qf){buf+=to_string(out[Bf?H6-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;}
