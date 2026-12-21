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
#define Zz best
#define Z0 s.p
#define Z1 range
#define Z2 deadline
#define Z3 price
#define Z4 auto
#define Z5 [505]
#define Z6 Ze inline
#define Z7 Zb i=0;i
#define Z8 Zg<Zc
#define Z9 numeric_limits<Za>::infinity()
#define Ya Zb v=0;v<N;
#define Yb ){Zc
#define Yc Zd Zp
#define Yd Zb u=0;u<N;u++)
#define Ye Zb u=0;u<N;u++
#define Yf Ze void
#define Yg s.pos
#define Yh s.invQG
#define Yi Zk,Zh Move&m
#define Yj offerBest(s);
#define Yk Zb k=0;k
#define Yl .size()
#define Ym Zb u=0;u<N;
#define Yn begin()
#define Yo s.PO
#define Yp offerBest
#define Yq bool
#define Yr Zd true;
#define Ys else if(
#define Yt struct
#define Yu next
#define Yv void
#define Yw count
#define Yx Zh Zk
#define Yy s.PP
#define Yz width
#define Y0 else
#define Y1 Zb k
#define Y2 min(
#define Y3 precedenceBlock(s
#define Y4 (Zc a,Zc b)
#define Y5 recent
#define Y6 while(
#define Y7 ){if(
#define Y8 prefix
#define Y9 sizeof(Zc)
#define Xa Zb j=0;j
#define Xb Zb a=0;a
#define Xc cost
#define Xd ;Zc
#define Xe weight
#define Xf distance
#define Xg IN[IP]>='0'&&IN[IP]<='9')
#define Xh right
#define Xi Yb a=m.a,b=m.b,c
#define Xj break;
#define Xk max(
#define Xl impossible
#define Xm 524287)
#define Xn __builtin_ctzll
#define Xo value
#define Xp diff
#define Xq fraction
#define Xr mainPass
#define Xs empty()
#define Xt readInt()
#define Xu )Zf Zc
#define Xv Z0[k]
#define Xw second
#define Xx m.type
#define Xy INV_B
#define Xz start
#define X0 front
#define X1 last
#define X2 left
#define X3 side
#define X4 validOrder
#define X5 int16_t
#define X6 preferred
#define X7 frac
#define X8 forbidden
#define X9 RNG&rng
#define Va total
#define Vb }if(
#define Vc rng.Yu()
#define Vd rng
#define Ve Z7<N;i++
#define Vf iters
#define Vg Ze Zc
#define Vh 131071)
#define Vi scale
#define Vj Ze Za
#define Vk Zh Za
#define Vl Zb v:succ
#define Vm ;Za
#define Vn delta
#define Vo netEdgeTotal
#define Vp [&](Zc
#define Vq &65535
#define Vr applyMove(s,m)
#define Vs Zb u:pred[v]
#define Vt mask
#define Vu >>17)
#define Vv hi[v]
#define Vw smithRatio
#define Vx before
#define Vy Yg[v]
#define Vz s.at
#define V0 Zg<char>
#define V1 coalFwd
#define V2 constexpr Zc
#define V3 m.c
#define V4 lo[v]
#define V5 x=Z0[a],y=Z0
#define V6 clamp(
#define V7 m.a
#define V8 Ya v++)if
#define V9 Move
#define Ua Zh Zc
#define Ub PIN[v]
#define Uc deltaF(s,m
#define Ud Zb b=0;b
#define Ue )Zf Za
#define Uf (IN[IP++]-'0')
#define Ug ;Zb
#define Uh Z0[i
#define Ui dGi;s.Ei+=m.dEi;s.syncGE(
#define Uj 1.0
#define Uk coalBwd
#define Ul support
#define Um units
#define Un chain
#define Uo Za Z3,Za Zw
#define Up Yo[b]-Yo[a]
#define Uq .001+38*Y2.01,Yh)
#define Ur fill_n
#define Us __builtin_ctz
#define Ut prepareIncoming()
#define Uu -0.002*rv
#define Uv Yy[b]-Yy[a]
#define Uw fullCost(p)
#define Ux BEST
#define Uy invT
#define Uz accepted
#define U0 makeCandidates()
#define U1 r.Z1
#define U2 IN[IP]==
#define U3 Z7<N;++i
#define U4 resize
#define U5 BEST_F
#define U6 freeAll
#define U7 multiplier
#define U8 reject
#define U9 memory0
#define Wa tokens
#define Wb offset
#define Wc bestSeedCost
#define Wd u][v]
#define We 1e-12
#define Wf order
#define Wg depth
#define Wh key
#define Wi owner
#define Wj carry
#define Wk slope
#define Wl feasibleSamples
#define Wm Z6 Yq
#define Wn (Zc)
#define Wo Y1=a;k<b;k++
#define Wp ;}Zc
#define Wq deltaBlock(s,m)
#define Wr len
#define Ws BADN
#define Wt cells
#define Wu first
#define Wv init(
#define Ww >>32)
#define Wx Ya++v
#define Wy assign(N
#define Wz Zn::Xf
#define W0 win.Va
#define W1 k+1]
#define W2 a,b)
#define W3 s,m)
#define W4 Zc v){Zd
#define W5 i][j]
#define W6 Xc+=m.dC;s.Gi+=m.Ui)
#define W7 rebuild
#define W8 prevDepth
#define W9 costPrice
#define Qa incumbent
#define Qb candidate
#define Qc 1ULL<<
#define Qd .jobs
#define Qe Vd.uni()
#define Qf ;Yk<N;k++
#define Qg pred
#define Qh rank
#define Qi swap
#define Qj ){Za
#define Qk hi[u]
#define Ql considerRoute
#define Qm end()
#define Qn Y5.Yw
#define Qo Uj/Xk Uj,Qsum
#define Qp memcpy
#define Qq pos
#define Qr row
#define Qs coverBound
#define Qt parent
#define Qu Zh Z8>
#define Qw ;memmove(p
#define Qx v=Y5.Yu[u]
#define Qy cutoff=Xk 0.,ans.Wh-noise)-center
#define Qz bits
#define Q0 repairToward
#define Q1 seeds
#define Q2 alpha
#define Q3 prior
#define Q4 feasibleMove
#define Q5 altered
#define Q6 from
#define Q7 prev
#define Q8 shift
#define Q9 dueOrder
#define Ja layer
#define Jb selected
#define Jc Ze Yq
#define Jd Yb u
#define Je m.dGi
#define Jf Zc((
#define Jg m.dEi
#define Jh m.b
#define Ji O[v]
#define Jj Ux.p.Xs
#define Jk cur
#define Jl gap
#define Jm >>19)
#define Jn Yg[u]
#define Jo alternatives(s);U0;initQ(Zs);Ut
#define Jp pass
#define Jq edgeScale
#define Jr coin
#define Js span
#define Jt nextMerge
#define Ju available
#define Jv mustFresh
#define Jw nxtL
#define Jx Z0.data()
#define Jy s,Vd,m
#define Jz refreshValues(s);refreshBad(s)
#define J0 v=0;Y6 Xg v=v*10
#define J1 x=Z0[p1],y=Z0[p2
#define J2 Yi Xi=m.j,d=V3+1
#define J3 PREFN
#define J4 nth_element
#define J5 short
#define J6 netEdgeFreq
#define J7 netStrength
#define J8 job
#define J9 Ze Z8
#define Ka Zh Yi
#define Kb Zh{Zd
#define Kc lo[u]
#define Kd u,v)
#define Ke r.Yu()
#define Kf Zj Zy i=0;i
#define Kg ;Zh Zi M=0x1FFFFu;Je=Jf n1&M)
#define Kh 56&15)<activeP&&na)u=active[(
#define Ki .001
#define Kj val
#define Kk gain
#define Kl Mask
#define Km true;
#define Kn m.dC
#define Ko y==x||y==x+1)Yc
#define Kp Y4{Zd(a<0||b<0)
#define Kq changed
#define Kr .000002
#define Ks ranking
#define Kt choices
#define Ku scheduleBy(
#define Kv (Zi)
#define Kw Zm v)
#define Kx .002*rv
#define Ky Zk,Zn&w
#define Kz ;Xb<N;a++
#define K0 flow
#define K1 remCount
#define K2 lambda
#define K3 precedenceSwap
#define K4 edgePrices
#define K5 bias
#define K6 credit
#define K7 trace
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
#define Hk Xr&&Zs
#define Hl p[k]
#define Hm N;++k
#define Hn crossed[u]
#define Ho bitOf[k]
#define Hp pair<Zc,Zc
#define Hq temp+(b-a)
#define Hr Yb p1=V7,p2=V3
#define Hs V9 m Zq!propose(Jy)Ue d=Uc
#define Ht Za)Gi*0.001;E=(Za)Ei*0.001
#define Hu ;Jg=Jf n1 Vu+(n2 Vu+(n3 Vu
#define Hv Jg+=Jf t Vu+(z Vu)-Jf l Vu
#define Hw Wj>=0?Wj:coins[Vc&4095]/Uy
#define Hx win
#define Hy )Zq
#define Hz ++Yb
#define H0 >>16
#define H1 N-1
#define H2 syncGE()
#define H3 ){Z4
#define H4 [i])
#define H5 (branch?Xw:Zz)
#define H6 seen
#define H7 scal
#define H8 )if(
#define H9 s.Xc
#define La =Vz(i+1)
#define Lb ]Zq v<0)Yc
#define Lc Yx,RNG&r,V9&m
#define Ld ;Zi e=Zl[x][y]
#define Le Ka Xi=V3,lenA=b-a,lenB=c
#define Lf j Hz w=Xk 0,Xk LOK[j]-sh
#define Lg ANC_W
#define Lh indeg
#define Li place
#define Lj fresh
#define Lk merit
#define Ll extension
#define Lm chainStep
#define Ln ==0
#define Lo Z6 Za
#define Lp Za Z2
#define Lq Yc Zc
#define Lr dest]
#define Ls std::move
#define Lt ;}Y0
#define Lu i+1
#define Lv refresh(s
#define Lw Z0.Yn
#define Lx Z3,Zw
#define Ly tableQ[u]
#define Lz Zc(PIN H4,X5(lo H4,X5(hi H4
#define L1 Vp i,Zc j
#define L2 -Jf o1 Vu+(o2 Vu+(o3 Vu
#define L3 Zq t>Z2)Xj Za X7=(t-Xz)
#define L4 fullGEi(Z0,s.Gi,s.Ei);s
#define L5 PIN
#define L6 ANC_BS
#define L7 DESC_BS
#define L8 placed
#define L9 listSchedule
#define Ta QG_EST
#define Tb feasibleSwap
#define Tc bid
#define Td gammaX
#define Te old
#define Tf update
#define Tg reverse
#define Th origin
#define Ti retried
#define Tj stop
#define Tk target
#define Tl closeWindows
#define Tm reflect
#define Tn stride
#define To touched
#define Tp attempt
#define Tq logq(G
#define Tr 0;Za
#define Ts V3+1
#define Tt tax[Wd
#define Tu minv[j]
#define Tv )Zf if(
#define Tw Jh-V7,y=Ts-Jh,t Z5 Zq x
#define Tx invQ[v]
#define Ty V7=a;Jh
#define Tz Un[1]Qd
#define T1 V8(rem[v]
#define T2 w[Zx)a*n+nxt
#define T3 ;mx=Xk mx,w);sum+=w*Xe
#define T4 rev
#define T5 -Yo
#define T6 =0;Zb
#define T7 BADA[U1(Ws)]
#define T8 p+x,Y9*y)
#define T9 s.W7(V7,V3);
#define Ba SR[Zx)a*N+b]
#define Bb H1;i>=0;i--Jd=topo[i]
#define Bc Je+=Jf t&Vh+(z&Vh)-Jf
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
#define B1 -Yy
#define B2 Z5 Z5
#define B3 readMilli()
#define B4 Zg<Za
#define B5 0;Zc
#define B6 1;if
#define B7 indexRows()
#define B8 Yx,X9
#define B9 BESTV[a]
#define Ca sv(W2*Yh
#define Cb Zl[a][b]
#define Cc (e&Xm*Ki*Yh
#define Cd w=0;w<W;w++
#define Ce x,Zc y Y7 x==N||y==N
#define Cf data0[i]={Zc(O H4,Lz
#define Cg Kf<q Yl;i++)for(Z4&e
#define Ch t,Y9*x)Lt{Qp(t,T8 Qw
#define Ci ctx
#define Cj add
#define Ck res
#define Cl ans
#define Cm }Yf
#define Cn (Za
#define Co skipWs()
#define Cp &&Qn>=4
#define Cq (Vf&8191)Ln
#define Cr Zg<pair<string,Z8>>
#define Cs net.solve(Jk,Y2 TL*
#define Ct ++Jp){U3 Qj Zz=-1e6
#define Cu e.cap>We&&lvl[e.to]
#define Cv Jf o1&M)+(o2&M)+(o3
#define Cw Yc Xx=2;Ty=b;V3=d-1
#define Cx ;Bc l&Vh+(h&Vh);Hv+
#define Cy Lf,HIK[j]+sh))T3[j]
#define Cz anchorCost
#define C0 loss
#define C1 PREF
#define C2 pool
#define C3 seed
#define C4 estimateT0
#define C5 belief
#define C6 backup
#define C7 center
#define C8 counts
#define C9 __builtin_popcount
#define Pa Yb v
#define Pb Zc k
#define Pc Xk 0
#define Pd propagateWindows()
#define Pe 0;if
#define Pf };Yt
#define Pg w.Y8
#define Ph Zv>=Z2
#define Pi =Wn Xt
#define Pj X1,v)
#define Pk Q1.Zm{
#define Pl k-1]
#define Pm t-1]
#define Pn Uh-1]
#define Po w.Vn(s
#define Pp (k<64?a:b)
#define Pq ready.push({Vv,v})
#define Pr *Xy,-0.5*Vi,2.0*Vi
#define Ps Ug X3=0;X3<2;X3 Hz
#define Pt Y7!(k&3)&&Zv>Tj)Xj
#define Pu p=Jx+V7,x=Tw<y){Qp
#define Pv [i]-Ck[j]:Xe[W5-Tc
#define Pw ;Zi l=sr(x,v),h=sr
#define Px ,z=sr(y,v)Cx(h Vu)
#define Py Kf<Zx)N*N;i++)SR[i
Yt RNG{Zu s;explicit RNG(Zu x):s(x?x:88172645463325252ULL){}Zu Yu(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Za uni(){Zd(Yu()>>11)*(Uj/9007199254740992.0)Wp Z1(Zc n){Zd Wn(((Yu()Ww*(Zu)Kv n)Ww;}};Ze Zh char*envs(Zh char*k,Zh char*d){Zh char*v=getenv(k);Zd v?v:d;}Ze V0 IN;Ze Zy IP=0;Yf readAll(){IN.U4(1<<22);Zy Wr=0 Zj;;Y7 Wr==IN Yl)IN.U4(IN Yl*2);Zy r=fread(IN.data()+Wr,1,IN Yl-Wr,stdin)Zq r==0)Xj Wr+=r;}IN.U4(Wr);IN.Zm 0);Cm Co{Y6 IN[IP]&&(U2' '||U2'\n'||U2'\r'||U2'\t'||U2'\v'||U2'\f'))IP++;}Ze ll Xt{Co;ll J0+Uf;Zd v;}Ze Zi B3{Co;Zi J0+Kv Uf;v*=1000;if(U2'.'){IP++;Zi Vi=100;Y6 Xg{v+=Vi*Kv Uf;Vi/=10;}}Zd v;}Vj readReal(){Co Vm J0+Uf Zq U2'.'){IP++Vm f=0.1;Y6 Xg{v+=Uf*f;f*=0.1;}}Zd v;}Vg N;Ze ll L0,B;Ze B4>Qv;Ze Zg<ll>O,L5,POUT;Ze Zg<Zi>SR;Ze Zg<Z8>>Bd,Qg;J9>lo,hi;Vj Be,U;Z6 Zi sr Kp?0u:Ba;}Lo sv Kp?Bf:Cn)(Ba&0x1FFFFu)*0.001;}Lo rv Kp?Bf:Cn)(Ba Vu*0.001;}Lo logq(Za G){Zd U==0?Bf:log(Xk Be+G,We));}Vj Xy=Uj;Lo dlogqFast(Za G,Za invQG,Za dG Y7 U==0)Zd Bf;if(invQG>Uj||Be+G+dG<Uj)Zd Tq+dG)-Tq)Vm x=dG*invQG;if(x>=0.05||x<=-0.05)Zd Tq+dG)-Tq);Zd x*(Uj-x*(0.5-x*(Uj/3.0-x*0.25)));}Lo fastAccept(Za z Qj zc=z>-20.0?z:-20.0;zc=zc<Bf?zc:Bf;int32_t Qz=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Qp(&r,&Qz,sizeof r)Vm v=z>-20.0?Cn)r:Bf;Zd z>=Bf?Uj:v;}Jc Bg;Ze ll Cz;Ze ll fullCost(Qu&p){ll Ci=0,c=Cz;Zb a:p){c+=L5[a]*Ci;Ci+=O[a];}Zd c;Cm fullGEi(Qu&p,ll&Gi,ll&Ei){Gi=Ei=0;Yk+1<N;k++){Zi v=SR[Zx)Hl*N+p[W1];Gi+=v&0x1FFFFu;Ei+=v>>17;}Cm fullGE(Qu&p,Za&G,Za&E){ll Gi,Ei;fullGEi(p,Gi,Ei);G=(Ht;}Vj scoreF(Qu&p Qj G,E;fullGE(p,G,E);Zd Tq)-Cn)Uw/Cn)B-0.002*E;}Jc X4(Qu&p Y7(Zc)p Yl!=N)Yc Z8>Qq(N,-1)Qf Y7 Hl<0||Hl>=N||Qq[Hl]!=-1)Yc Qq[Hl]=k;}Yd{if(Qq[u]<Kc||Qq[u]>Qk)Yc Vl[u]H8 Qq[u]>=Qq[v])Yc}Yr}Yt Data{Zc o,p;X5 e,l;};Ze Data data0 Z5;J9>topo;Vg Lg=0;Ze Zg<Zu>L6,L7;Wm isAnc Y4{Zd(L6[Zx)a*Lg+(b>>6)]>>(b&63))&1ULL;}Wm hasInter Y4{Zh Zu*da=&L7[Zx)a*Lg],*ab=&L6[Zx)b*Lg]Ug w=0;w<Lg;++w)if(da[w]&ab[w])Yr Yc}Wm Bh Y4{Zd a!=b&&!isAnc(W2&&Xk lo[a]+1,lo[b])<=Y2 hi[a]+1,hi[b])&&!hasInter(W2;Cm Pd{Z8>Lh(N,0);Yd Vl[u])Lh[v]++;topo.clear();Z8>st;Yd if(!Lh[u])st.Zm u);Y6!st.Xs Jd=st.Hh;st.pop_back();topo.Zm u);Vl[u]H8--Lh[v]Ln)st.Kw Wp W=(N+63)/64;Lg=W;Zg<Zu>desc(Zx)N*W,0),anc(Zx)N*W,0)Ug i=Bb;Vl[u]){desc[Zx)u*W+v/64]|=Qc(v%64)Ug Cd)desc[Zx)u*W+w]|=desc[Zx)v*W+w];}}Ve Pa=topo[i];Vs){anc[Zx)v*W+u/64]|=Qc(u%64)Ug Cd)anc[Zx)v*W+w]|=anc[Zx)u*W+w];}}L6=anc;L7=desc;Z4 members=[&](Zh Zg<Zu>&bs,Zc u){Z8>out;Zb Cd){Zu x=bs[Zx)u*W+w];Y6 x Yb b=Xn(x);out.Zm w*64+b);x&=x-1;}}Zd out;}Ug round=0;round<4;round++){Yq Kq=Zp Zb i=Bb;Z8>d=members(desc,u)Zq d.Xs)Zf Z8>hs;Zb v:d)hs.Zm Vv);sort(hs.Yn,hs.Qm)Xd Zz=Qk Zj Zy k=0;k<hs Yl;k++)Zz=Y2 Zz,hs[k]-Wn(k+1)Hy Zz<Qk){Qk=Zz;Kq=Km}}Ve Pa=topo[i];Z8>a=members(anc,v)Zq a.Xs)Zf Z8>ls;Zb u:a)ls.Zm Kc);sort(ls.rbegin(),ls.rend())Xd Zz=V4 Zj Zy k=0;k<ls Yl;k++)Zz=Xk Zz,ls[k]+Wn(k+1)Hy Zz>V4){V4=Zz;Kq=Km}Vb!Kq)Xj}}Jc edfFrom(Zh V0&L8,Zc Xz,Z8>*out=nullptr){Z8>Lh(N,0);Yd if(!L8[u])Vl[u])Lh[v]++;Zg<Z8>>bucket(N+1);priority_queue<Hp>,Zg<Hp>>,greater<Hp>>>ready;Z4 release=Vp v,Pb Y7 V4<=k)Pq;Y0 bucket[V4].Kw;};Yd if(!L8[u]&&Lh[u]Ln)release(u,Xz);Y1=Xz;k<N;k++){Zb v:bucket[k])Pq;bucket[k].clear(Hy ready.Xs)Yc Z4[h,v]=ready.top();ready.pop(Hy h<k)Yc if(out)out->Kw Ug w:Bd[v]H8--Lh[w]Ln)release(w,k+1);}Yr}Hi Priority,class OnPick>J9>L9(Priority Bi,OnPick onPick){Z8>Bj(N),due(N),Wf;V0 L8(N);Wx){Bj[v]=Qg[v]Yl;++due[Vv];}Yk<Hm Yb Yw=0,cut=k Zj;cut<N;++cut){Yw+=due[cut]Zq
Yw>=cut-k+1)Xj}Zc Zz=-1,X1=k?Wf.Hh:-1;Za Xo=-Z9;Wx Y7 L8[v]||Bj[v]||V4>k||Vv>cut||Vv<k Ue x=Bi(Pj Zq x>Xo){Zz=v;Xo=x;}Vb Zz<0)Zd{};Wf.Zm Zz);L8[Zz]=1;--due[hi[Zz]];Vl[Zz])--Bj[v];onPick(Zz);}Zd Wf;}J9>Ku Zh function<Za(Zc,Zc)>&Bi){Zd L9(Bi,[]Wn{});}J9>Q0(Qu&desired){Z8>Qh(N)Qf)Qh[desired[k]]=k;Zd Ku Vp,W4-Cn)Qh[v];});}Vj Ta=Uj;Lo wEdge Y4{Zd sv(W2-0.002*Ta*rv(W2;}Vj Vw(W4 Ji==0?1e18:Cn)Ub/Cn)Ji;}Yt Dinic{Yt E{Zc to;Za cap;Zc T4;};Zg<Zg<E>>g;Z8>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Yv Cj(Zc a,Zc b,Za c){g[a].Zm{b,c,Wn g[b]Yl});g[b].Zm{a,0,Wn g[a]Yl-1});}Yq bfs(Zc s,Zc t){fill(lvl.Yn,lvl.Qm,-1);lvl[s]=0;Z8>q{s}Cg:g[q[i]]H8 Cu<0){lvl[e.to]=lvl[q[i]]+1;q.Zm e.to);}Zd lvl[t]>=0;}Za dfs(Zc v,Zc t,Za f Y7 v==t)Zd f;Zb&i=it[v];i<Wn g[v]Yl;i++){E&e=g[v][i]Zq Cu==lvl[v]+1 Qj d=dfs(e.to,t,Y2 f,e.cap)Hy d>We){e.cap-=d;g[e.to][e.T4].cap+=d;Zd d;}}}Zd 0;}Za K0(Zc s,Zc t Qj f=0;Y6 bfs(s,t)){fill(it.Yn,it.Qm,0);Y6 Za d=dfs(s,t,1e300))f+=d;}Zd f;}V0 sourceSide(Zc s){V0 H6(g Yl,0);Z8>q{s};H6[s]=1 Cg:g[q[i]]H8 e.cap>We&&!H6[e.to]){H6[e.to]=1;q.Zm e.to);}Zd H6;}};J9>Bk(Zh V0&inSet){Z8>X2(N,0);V8(inSet[v])Vs)if(inSet[u])X2[v]++;priority_queue<pair<Za,Zc>>pq;V8(inSet[v]&&!X2[v])pq.push({Vw(v),-v});Z8>out;Y6!pq.Xs Pa=-pq.top().Xw;pq.pop();out.Kw Ug w:Bd[v]H8 inSet[w]&&--X2[w]Ln)pq.push({Vw(w),-w});}Zd out;}J9>sidneyOrder(Lp){V0 rem(N,1)Xd K1=N;Z8>out;Y6 K1>0&&Zv<Z2){Z8>avail;T1){Yq ok=Km Vs)if(rem[u]){ok=Zp Xj}if(ok)avail.Kw Wp zero=-1;Zb v:avail)if(Ji==0){zero=v;Xj}if(zero>=0){out.Zm zero);rem[zero]=0;K1--;Zf}Zc bestV=avail[0]Ug v:avail)if(Vw(v)>Vw(bestV))bestV=v;V0 A(N,0);A[bestV]=1;Za K2=Vw(bestV),Vi=1;T1)Vi+=Ub+K2*Ji Ug iter=0;iter<40;iter Hz s=N,t=N+1;Dinic d(N+2)Vm Qq=0;T1 Qj w=Ub-K2*Ji Zq w>0){d.Cj(s,v,w);Qq+=w;}Ys w<0)d.Cj(v,t,-w);Vs)if(rem[u])d.Cj(v,u,1e300);}Za f=d.K0(s,t)Zq Qq-f<=1e-9*Vi)Xj V0 X3=d.sourceSide(s),C(N,0)Vm sp=0,so=B5 cnt=0;T1&&X3[v]){C[v]=1;sp+=Ub;so+=Ji;cnt++;Vb!cnt||so<=0)Xj Za nl=sp/so;if(nl<=K2*(1+We))Xj K2=nl;A=C;}Z8>part=Bk(A)Ug v:part){out.Kw;rem[v]=0;K1--;}Vb K1>0)Zb v:Bk(rem))out.Kw;Zd out;Cm jointSeeds(Cr>&Q1,X9,Lp){Zg<ll>extra(N*N),initial(N);Ym++u)Wx){ll inversion=Xk 0LL,Ji*L5[u]-O[u]*Ub);extra[u*N+v]=inversion;initial[v]+=inversion;}Vk prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zj Za Z3:prices Y7 Zv>Z2)Xj Z4 C0=initial;Z4 Xo=Vp X1,W4 wEdge(Pj/Ta-Z3*Za(C0[v])/B+0.04*Qe/N;};Z4 picked=Vp u){Wx)C0[v]-=extra[u*N+v];};Z4 Wf=L9(Xo,picked)Zq X4(Wf))Pk"joint",Ls(Wf)});}}J9>assignment(Zh B4>&w,Zc n,Za sign){Vk INF=Z9;B4>u(n+1,0),v(n+1,0),minv(n+1);Z8>p(n+1,0),way(n+1,0);V0 used(n+1)Ug i=1;i<=n;i++){p[0]=i;Zc j0=0;fill(minv.Yn,minv.Qm,INF);fill(used.Yn,used.Qm,0);do{used[j0]=1;Zc i0=p[j0],j1=Tr Vn=INF;Vk*Qr=&w[Zx)(i0-1)*n]Ug j=1;j<=n;j++H8!used[j]Qj Jk=sign*Qr[j-1]-u[i0]-v[j]Zq Jk<Tu){Tu=Jk;way[j]=j0;Vb Tu<Vn){Vn=Tu;j1=j;}}Xa<=n;j++H8 used[j]){u[p[j]]+=Vn;v[j]-=Vn Lt Tu-=Vn;j0=j1;}Y6 p[j0]!=0);do{Zc j1=way[j0];p[j0]=p[j1];j0=j1;}Y6 j0);}Zd p;}J9>cycleCoverPath(Za&Qs Yb n=N+1;Vk FORBID=-1e7;B4>w(Zx)n*n,FORBID)Kz)Ud<N;b++Y7!Bh(W2)Zf w[Zx)a*n+b]=wEdge(W2;}Ya v++Y7 V4==0)w[Zx)N*n+v]=Pe(Vv==H1)w[Zx)v*n+N]=0;}Z4 p=assignment(w,n,-1);Z8>nxt(n)Ug j=1;j<=n;j++)nxt[p[j]-1]=j-1;Qs=0;Xb<n;a++)Qs+=T2[a]];Z8>cyc(n,-1);Z4 label=[&](){fill(cyc.Yn,cyc.Qm,-1)Xd c T6 s=0;s<n;s++H8 cyc[s]<0 Yb x=s;Y6 cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;}Zd c;}Xd ncyc=label();Y6 ncyc>1 Qj Zz=-Z9;Zc ba=-1,bb=-1;Xb<n;a++Qj wa=T2[a]]Ug b=a+1;b<n;b++H8 cyc[a]!=cyc
[b]Qj g=T2[b]]+w[Zx)b*n+nxt[a]]-wa-w[Zx)b*n+nxt[b]]Zq g>Zz){Zz=g;ba=a;bb=b;}}}Qi(nxt[ba],nxt[bb]);ncyc=label();}Z8>path;Zb x=nxt[N];x!=N;x=nxt[x])path.Zm x);Zd path;}Yt Zo{Z8>p,Qq;Zg<ll>PO,PP;ll Xc=0,Gi=0,Ei=Tr G=0,E=0,invQG=Uj;Yv H2{G=(Ht;invQG=(Be+G>=Uj)?(Uj/(Be+G)):2.0;}Yv Wv Qu&perm){p=perm;Qq.Wy,0);PO.Wy+1,0);PP.Wy+1,0);W7(0,H1);Xc=Uw;fullGEi(p,Gi,Ei);H2;}Yv W7(Zc a,Zc c){Y1=a;k<=c;k++){Qq[Hl]=k;PO[W1=PO[k]+O[Hl];PP[W1=PP[k]+L5[Hl];}}Za F()Kb Tq)-Cn)Xc*Xy-0.002*E Wp at(Pb)Kb(k<0||k>=N)?-1:Hl;}Pf V9{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z6 Yv deltaBlock(Yx,V9&m Xi=V3;Zc pa=Vz(a-1),x1=Z0[a],xb=Z0[b-1],y1=Z0[b],yc=Z0[c],nc=Vz(c+1);Zi o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Kg+(n2&M)+(n3&M))-Cv&M))Hu)L2);ll OA=Up,PA=Uv,OB=Yo[c+1]T5[b],PB=Yy[c+1]B1[b];Kn=OB*PA-OA*PB;}Wm precedenceBlock(Le-b+B6(lenA<=lenB){Wo)Zb y:Bd[Xv]Yb q=Yg[y]Zq q>=b&&q<=c)Yc}}Y0{Y1=b;k<=c;k++)Zb x:Qg[Xv]Yb q=Yg[x]Zq q>=a&&q<b)Yc}}Yr}Wm feasibleBlock(Le-b+1;Wo)if(k+lenB>hi[Xv])Yc Y1=b;k<=c;k++H8 k-lenA<lo[Xv])Yc Zd Y3,m);}Z6 Yv applyBlock(Yi Yb*Pu(t,p,Y9*x)Qw,T8;Qp(p+y,Ch+y,p,Y9*x);Qp(p,t,Y9*y);}T9}Z6 Yv deltaSwap(Yx,V9&m Hr;Zc J1],a=Vz(p1-1),b=Z0[p1+1],c=Z0[p2-1],d=Vz(p2+1);Zi o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Kg+(n2&M)+(n3&M)+(n4&M))-Cv&M)+(o4&M))Hu+(n4 Vu)L2+(o4 Vu);ll OM=Yo[p2]T5[p1+1],PM=Yy[p2]B1[p1+1];Kn=(O[y]-O[x])*PM+O[y]*L5[x]+OM*L5[x]-O[x]*L5[y]-OM*L5[y];}Wm K3(Ka Hr,J1]Ug z:Bd[x]Yb q=Yg[z]Zq q>p1&&q<=p2)Yc}Zb z:Qg[y]Yb q=Yg[z]Zq q>=p1&&q<p2)Yc}Yr}Wm Tb(Ka Hr,J1]Zq hi[x]<p2||lo[y]>p1)Yc Zd K3(W3;}Z6 Yv applySwap(Yi){Qi(Z0[V7],Z0[V3]);T9}Z6 Zc pickDist(X9 Y7 N<=1)Zd 1;Zu r=Vc;Zi hi32=Kv(r Ww,lo32=Kv r;Zc lim=(lo32<3435973837u)?Y2 H1,12):(H1);Zd 1+Wn(((Zu)hi32*Kv lim)Ww;}Ze Zg<Z8>>X6;J9>C1,J3;Vj Ck Z5,Tc Z5,Xe B2,Q2,bPrice,Td;Vg Wg;Vj tax B2,toll;Ze ll prof B2;Vg lowP Z5,highP Z5;Yf slotPrices(){Ye Yb l=0,n=0;ll a Z5;V8(u!=v Y7 isAnc(Kd||Vv<=Kc)++l;Ys!isAnc(v,u)&&V4<Qk)a[n++]=Ji*L5[u]-O[u]*Ub;}sort(a,a+n);ll*p=prof[u];p[l]=0;Yk<n;++k)p[l+W1=p[l+k]+a[k]Xd x=lowP[u]=Xk l,Kc),y=highP[u]=Y2 l+n,Qk);ll Bl=*min_element(p+x,p+y+1);Y1=x;k<=y;k++)Hl-=Bl;}Yd Ya v Hz l=Xk lowP[u],lowP[v]-1),r=Y2 highP[u],highP[v]-1)Zq l>r){Tt=1e5;Zf}Z4 f=Vp k){Zd prof[u][k]+prof[v][W1;};Y6 l<r Yb m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Y0 r=m;}Tt=Xy*f(l);}Cm K4(Za t){Q2=.72;bPrice=.55;Td=.48;Wg=4;Ym++u)Wx)Xe[Wd=Bh(Kd?sv(Kd*t-Kx(Kd-toll*Tt:-1e9;Zb Jp=0;Jp<Wg;Ct,Xw=Zz;Xa<N;++j Qj q=Jp%2?Xe[j]Pv[j]Zq q>Zz)Xw=Zz,Zz=q;Ys q>Xw)Xw=q;Vb Xw<-10)Xw=Zz<-10?0:Zz;Za&x=Jp%2?Tc[i]:Ck[i];x=.55*x+.45*(bPrice*Xw+(1-bPrice)*Zz);}}Cm alternatives(Yx){Zb Jp=0;Jp<2;Ct;Xa<N;++j Y7 Yg[Jp%2?i:j]==1+Yg[Jp%2?j:i]Ue q=Jp%2?Xe[j]Pv[j];Zz=Xk q,Zz);Vb Zz<-10 Ue&x=Jp%2?Tc[i]:Ck[i];x=(x+Zz)*.5;}}Cm U0{X6.Wy,{});Xb<N;++a H3&Qr=X6[a];Ud<N;++b)if(Bh(W2)Qr.Zm b)Xd Yw=Y2 24,Zc(Qr Yl));partial_sort(Qr.Yn,Qr.Yn+Yw,Qr.Qm,Vp x,Zc y){Zd Xe[a][x]-Q2*Tc[x]>Xe[a][y]-Q2*Tc[y];});Qr.U4(Yw);}C1.assign(Zx)N*24,0);J3.Wy,0);Xb<N;++a){J3[a]=Wn X6[a]Yl;Bm(X6[a].Yn,X6[a].Qm,C1.Yn+Zx)a*24);}}Yt LinkHistory{Zc Yu Z5[16];Zr char C2 Z5[16][16],options Z5[16];Yv B7{Ve)Xa<Yw;j Hz n=0;Yk<Yw;k++H8 Yu[i][k]>=0&&Yu[i][k]!=Yu[W5)C2[W5[n++]=k;options[W5=n;}}Zc alternative(Zc i,Zc j,Zr C3 Yb n=options[W5;Zd n?C2[W5[(C3*n)>>8]:j Wp Yw=0,slot=0;Yv save(Yx){U3)Yu[Uh]][slot]La;slot=(slot+1)&15;Yw=Y2 Yw+1,16);B7;}};Ze LinkHistory Y5;Vg V1 Z5,Uk Z5;Vg Bn Z5,active Z5,na;Vg
rare,activeP;Vj conf,Q3;Yf updateCoalitions(B8 Y7 N<4)Zd;Vj ev Z5,tmp Z5;Z7+1<N;++i Yb a=Uh],b=Uh+1];ev[i]=Ca Uu(W2 Xd freq=0;Xa<Qn;j++)freq+=Y5.Yu[a][j]==b;Bn[a]=freq;ev[i]+=conf*(Ki+40*Yh)*freq/16.;tmp[i]=ev[i];}na=0;Bn[Z0.Hh]=0;Xa<N;j++H8 Bn[j]<rare)active[na++]=j;Zc qidx=((H1)*58)/100;J4(tmp,tmp+qidx,tmp+(H1))Vm thr=tmp[qidx]Xd Xz=0;U3 Y7 Lu==N||ev[i]<thr||i-Xz+1>=16||!Zt(16)){Y1=Xz;k<=i;++k){V1[Xv]=i-k+1;Uk[Xv]=k-Xz+1;}Xz=Lu;}}}Vg BADA Z5,Ws=0;Vj BESTV Z5;Yf refreshBad(Yx){Ze pair<Za,Zc>Wh Z5;Zc n=0;Yk+1<Hm Yb a=Xv,b=Z0[W1 Vm v=Ca Uu(W2;Wh[n++]={v-Xk v,B9)-Td*Tc[b],a};}Ws=Xk 1,Y2 n,N/10));J4(Wh,Wh+Ws-1,Wh+n);Z7<Ws;++i)BADA[i]=Wh[i].Xw;}Jc propose(B8,V9&m,Zr Zs=0){Zu r0=Vc;Zi b0=Kv(r0 Ww,b1=Kv r0;if(N>=5&&b0<(Zs?3650722201u:2018634629u)Yb x=Wn(((Zu)b1*Kv N)Ww,y;{Ua xb=Yg[BADA[((b1 H0)*Kv Ws)H0]],msk=-Wn((Ws!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}Ua px=Z0[x];Zh Zi cs=Y2 Zs?Zs:24u,Kv J3[px]);Zu r1=Vc Xd prefDir=Pe(Zs Cp&&(r1 Ww<1073741824u Pa=Y5.Yu[px][Zt(Qn)Lb y=Vy;}Ys!cs||Kv(r1 Ww<687194767u)y=Wn(((Zu)Kv r1*Kv N)Ww;Y0{Zi k1=1u+Kv(((Zu)Kv r1*cs)Ww Xd entry=C1[Zx)px*24+Zt(Wn k1)];y=Yg[entry&0xFFFF];prefDir=entry H0;Vb Ko Zu r2=Vc Xd glim=(Zs||Kv(r2 Ww<2576980378u)?Y2 6,N):N;Zc Jl=1+Wn(((Zu)Kv r2*Kv glim)Ww;Zh Yq lt=x<y;Yq sd=(r2&1ULL)!=Pe(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zq Zs&&((r2>>42)&7ULL)<3ULL Yb clen=sd?V1[Z0[y]]:Uk[px];Jl=clen Wp a1=sd?x+1:Pc,x-Jl+1),b1p=sd?y:x+1,c1=sd?Y2 H1,y+Jl-1):y-1;Zc b2=sd?Y2 x,y+Jl):Xk y+1,x-Jl+1);Xx=0;V7=lt?a1:y;Jh=lt?b1p:b2;V3=lt?c1:x;Wq;Yr}if(N>=3&&b1<1073741824u Yb p1=Zt(N),d=1+pickDist(Vd),p2=p1+d;if(p2>=N)Yc Xx=1;V7=p1;V3=p2;Jh=-1;deltaSwap(W3;Yr}Zi rl=Kv(Vc Ww Xd Wr=1+(rl>=2362232013u)+(rl>=3435973837u)Zq rl>=3951369912u)Wr=4+Zt(5)Xd d=pickDist(Vd),i=Zt(N);Zh Yq fw=(Vc&1ULL)!=0;Xx=0;V7=fw?i:i-d;Jh=fw?i+Wr:i;V3=fw?i+Wr+d-1:i+Wr-B6(V7<0||Jh<=V7||V3<Jh||V3>=N)Yc Wq;Yr}Wm four(B8,V9&m,Zc Yz,Zc K5){Zu r=Vc Xd x=Zt(N),y Zq(r&7)<2&&Ws)x=Yg[BADA[Zt(Ws)]]Xd u=Z0[x]Zq(r&24)&&J3[u])y=Yg[C1[24*u+Zt(1+Zt(Y2 12,J3[u])))]Vq];Ys(r&32)Cp Yb Qx[Zt(Qn)Lb y=Vy Lt y=Zt(N)Zq Ko Zc a=Y2 x+1,y),c=Xk x+1,y)Xd p=1+Zt(Yz),q=1+Zt(Yz)Zq(r&192)Ln)p=V1[Z0[y]],q=Uk[u]Zq((r>>12)&15)<(Zr)K5)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q Lt b=a+p,d=c+q;if(a<0||b>=c||d>N)Cw;m.j=c;Z4 cross=L1 Yb x=Vz(i-1),y=Vz(j-1),v=Vz(i),w=Vz(j)Pw(y,w),t=sr(x,w)Px;};cross(a,c);cross(b,d);Kn=(Yo[d]T5[b])*(Yy[c]B1[a])-(Yy[d]B1[b])*(Yo[c]T5[a]);Yr}Wm fourPrec(Zh J2;Wo)Vl[Xv]H8 Vy>=b&&Vy<d)Yc Y1=c;k<d;k++)Zb v:Qg[Xv]H8 Vy>=b&&Vy<c)Yc Yr}Wm fourFeas(Zh J2;Wo)if(k+d-b>hi[Xv])Yc Y1=c;k<d;k++H8 k+a-c<lo[Xv])Lq step=d-c-(b-a)Zq step)Y1=b;k<c;k++H8 k+step<lo[Xv]||k+step>hi[Xv])Yc Zd fourPrec(W3;Cm fourApply(J2;Zc temp Z5;Z4 p=Jx;Bm(p+a,p+b,temp);Bm(p+c,p+d,Hq)Qw+a+(d-c),p+b,(c-b)*Y9);Bm(temp,Hq,p+d-(b-a));Bm(Hq,Hq+(d-c),p+a);s.W7(a,d-1);}Wm Q4(Ka){Zd Xx==2?fourFeas(W3:Xx==0?feasibleBlock(W3:Tb(W3;}Z6 Yv applyMove(Yi Y7 Xx==2)fourApply(W3;Ys Xx==0)applyBlock(W3;Y0 applySwap(W3;s.W6;}Lo deltaF(Ka,Zc phase,Za Z3=Uj Y7 phase==0)Zd-Cn)Kn*Xy;Vk v=dlogqFast(s.G,Yh,Cn)Je*0.001)-Z3*Cn)Kn*Xy-Cn)Jg*2e-6;Zd(H9+Kn>B&&Kn>0)?-Z9:v;}Vj C4(B8,Zc phase Qj sum=B5 cnt T6 it=0;it<4000&&cnt<600;it++){Hs,phase)Zq d<0&&isfinite(d)){sum+=-d;cnt++;}}Zd cnt?(sum/cnt)/0.9:1e-6;}Ze Zo Ux;Vj U5=-Z9;Vg Wi Z5,C5 Z5,Ul Z5;Jc Q5;Yf Yp(Yx Y7 Q5)Zd;if(H9>B)Zd;Za f=s.F(Hy f>U5){U5=f;Ux=s;Ve)Wi[Uh]]La;}Cm budgetPhase(Zk,X9,Lp){Zo Bo=s;Za T0=C4(s,Vd,0),T=T0,Uy=Uj/T,Xz=Zv Zj long it=0;H9>B;it
++Y7(it&255)Ln Qj t=Zv L3/Xk 1e-9,Z2-Xz);T=T0*pow(1e-4,X7);Uy=Uj/T;}Hs,0)Zq d<0&&Qe>=fastAccept(d*Uy)Tv!Q4(W3)Zf Vr Zq H9<Bo.Xc)Bo=s;}s=Ls(Bo);}Yt Zn{Ze V2 X8=1000000;Yq U6=Zp Zc Va=0,Y8 Z5={},D Z5,U7 Z5;alignas(32)X5 LOK[528],HIK[528],Xe[528];Yv adjust(Yx){Yk<Hm Yb&w=U7[Xv];w=V6 w+(D[k]?2:-1),4,20);}Wv s);Yk<Hm)Y8[W1=Y8[k]+D[k];Va=Y8[N];}Vg Xf(Zc v,Pb){Zd Xk{0,V4-k,k-Vv});}Yv refresh(Yx,Pb Pa=Xv;LOK[k]=V4-k;HIK[k]=k-Vv;Xe[k]=U7[v];D[k]=Xe[k]*Xf(v,k);}Yv Wv Yx){Yk<Hm)Lv,k)Wp Vx(Zh V9&m)Kb Va?Y8[Ts]-Y8[V7]:0;}Hi Reject>Yq run(Zc Q6,Zc to,Zc sh,Zc&Xp,Reject&U8)Zh{Zb j0=Q6;j0<=to;j0+=16 Yb mx=0,sum=Pe(j0+15<=to){Zb j=j0;j<j0+16;Cy;}}Y0{Zb j=j0;j<=to;Cy;}Vb mx>8)Yc Xp+=sum;if(U8(Xp))Yc}Yr}Hi Reject>Zc Vn(Ka,Zc Te,Reject U8)Zh{if(U6)Zd 0;Ua a=V7,b=Jh,c=V3;if(Xx==2 Yb j=m.j,d=c+1,z=-Te Zq!run(a,b-1,d-b,z,U8)||!run(j,c,a-j,z,U8)||!run(b,j-1,d-j-b+a,z,U8))Zd X8;Zd z;Vb Xx Yb V5[c],u=Xf(x,c),v=Xf(y,a)Zq Xk Kd>8)Zd X8;Zd Xe[a]*u+Xe[c]*v-D[a]-D[c]Wp Xp=-Te;if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)Zd X8 Zq!run(a,b-1,c-b+1,Xp,U8)||!run(b,c,a-b,Xp,U8))Zd X8;Zd Xp;}Yv Tf(Ka,Zc Xp Y7 U6)Zd;Ua was=Va;Va+=Xp;Ua a=V7,c=V3;if(Xx==1){Lv,a);Lv,c)Lt Y1=a;k<=c;++k)Lv,k)Zq Va){Y1=was?a:0;k<=(was?c:H1);++k)Y8[W1=Y8[k]+D[k]Zq was&&Xp)Y1=c+2;k<=N;k++)Y8[k]+=Xp;}}};Vj rent;Ze Vk blend=0.253,alive=1.29,valuePrice=1.16;Ze Vk drop=2.4;Yf rerank(Yx,Zc u Yb i=Jn,Yw=Tr r=1./(Uq)Vm Wh[24],Vi=0.002+100.0*Yh;Zc*Qr=C1.data()+24*u;Zb v:X6[u]Yb j=Vy,p=Vz(j-1)Vm join=sv(Kd*Yh Uu(Kd,lost=sv(p,v)*Yh Uu(p,v)Xd dv=Wz(v,i+(i<j)),du=Wz(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yo[j]T5[Lu],pm=Yy[j]B1[Lu];dCv=Ji*pm-Ub*om;dCu=om*L5[u]-pm*O[u]Lt{ll om1=Yo[Lu]T5[j+1],pm1=Yy[Lu]B1[j+1],om2=Yo[i]T5[j],pm2=Yy[i]B1[j];dCv=om1*Ub-pm1*Ji;dCu=O[u]*pm2-L5[u]*om2;}Za penV=Vi*Y2 0.5,0.06*dv)+V6 0.65*Za(dCv)Pr)Vm penU=Vi*Y2 0.5,0.06*du)+V6 0.65*Za(dCu)Pr)Xd entry=((penV<=penU?2:1)<<16)|v;Za forgone=p<0?0:lost-Ck[p]Vm Xo=join-rent*Tt-Td*forgone-(1-Td)*Tc[v]*Q2-Y2 penV,penU)-Vi*(0.25*abs(i-j)/N)Zq p>=0)Xo-=Q3*Vi*(Bn[p]/16.0)Zq v==X6[u].X0())Xo+=.35*Vi;Za z=join*r,reg=z-(Tc[v]+Ck[u])*r,di=abs(Lu-j),fee=r*Tt Vm pu=dCu*(r*Xy),pv=dCv*(r*Xy)Vm Li=V6 Y2 pu+.1*du,pv+.1*dv),-1.,3.)Vm Hx=.29*Y2 8.,.2*Y2 du,dv))-.74*Y2 1.,.2*du)-.54*Y2 1.,.2*dv)Vm Lj=1.9*z+3.02*reg-1.16*Xk 0.,reg)-1.18*forgone*r-1.37*Y2 1.,fee);Lj+=Hx-.4*Y2 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X6[u].X0());Lj-=alive*(p>=0?Bn[p]/16.:0.);Lj-=valuePrice*(.39*V6 pu,-1.,3.)+.25*V6 pv,-1.,3.)-.24*V6 Y2 pu,pv),-1.,2.)+.71*Li+.51*V6 Li,0.,2.));Xo=(1.-blend)*Xo*(r*4.9)+blend*Lj-drop*(Lu==j)Xd k=Yw++;Y6 k&&Wh[Pl<Xo){Wh[k]=Wh[Pl;Qr[k]=Qr[Pl;--k;}Wh[k]=Xo;Qr[k]=entry;}}Vj initialExtraPrice(Yx Qj sum=Bf;Wx)sum+=abs(Za(Ji)*Yy[N]-Za(Ub)*Yo[N])*Xy;Zd V6 0.003*N/(sum+0.1),0.45,4.0);}Vg tableQ Z5[32],slotsQ[25][32];Ze Zi Zl B2;Yf fillQ(Zc u,Zr sh Yb cs=Y2 sh,(Zr)J3[u]);Z7<32;++i Yb h=slotsQ[cs][i];Ly[i]=cs?C1[u*24+h]:u;}Cm initQ(Zr sh){Z7<=N;i++)Zl[i][N]=Zl[N][i]=0;Y1=1;k<=24;++k Qj prob=0,g=B5 j T6 i=1;i<=k;++i)g+=Uj/i;Z7<k;++i){prob+=g/k;g-=Uj/(Lu);Y6 j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Ym++u){fillQ(u,sh);Wx)Zl[Wd=(sr(Kd&Vh+((sr(Kd Vu<<19);}}Vg oldP=2,GAP=6,coalP=3;Wm quick(B8,V9&m){Zu r=Vc Xd u=Jf Zu(Zi(r))*N)Ww Zq Zc(r>>Kh(r H0 Vq)*na)H0];Ys(r&3)Ln&&Ws)u=BADA[((r H0 Vq)*Ws)H0]Xd id=0,x=Jn,e=Ly[(r>>35)&31]Xd v=e Vq;if(Jf r>>47)&7)<oldP Cp){id=((r>>56)*Qn)>>8;Qx[id]Zq Ul[u]&&(r>>42&1)Yb z=r>>52&1?Wi[u]:C5[u]Zq z>=0&&Vz(x+1)!=z)v=z;Vb v<0||Vz(x+1)==v){id=Y5.alternative(u,id
,(r>>4)&255);Qx[id Lb}e=v Wp y=Vy Zq Ko Yq X2=x<y;Yq X3=((e H0)&&((r>>40)&3))?Yq(e Vu:Yq(r>>42&1)Xd Jl=1+Jf(r>>50 Vq)*GAP)>>14)Zq Jf r>>43)&7)<coalP)Jl=X3?V1[v]:Uk[u];{if(X3?(x+Zc(X2)<V4-8||x+Zc(X2)>Vv+8):(y-Zc(X2)<Kc-8||y-Zc(X2)>Qk+8))Yc Vb!(e H0)&&oldP>Zc(r>>47&7)Cp Yb ref=id;Jl=B6(X3){Y6 y+Jl<N&&Y5.Yu[Z0[y+Jl-1]][ref]==Z0[y+Jl])++Jl Lt{Y6 x>=Jl&&Y5.Yu[Z0[x-Jl]][ref]==Z0[x+1-Jl])++Jl;}}Zc z=X3?y+Jl:x+1-Jl;Zc a=V7=X2?Y2 x+1,Pc,z)):y;Zc b=Jh=X2?(X3?y:x+1):Y2 x,Xk y+1,z))Xd c=X2?Xk y,Y2 N,z)):x+1;V3=c-1;Zc i=a?Z0[a-1]:N,j=Z0[b-1],k=Z0[c-1],A=Z0[a],D=Z0[b],C=c==N?N:Z0[c];Zi g=Zl[i][D]+Zl[j][C]+Zl[k][A],h=Zl[i][A]+Zl[j][D]+Zl[k][C];Je=Zc(g&Xm-Zc(h&Xm;Jg=Zc(g Jm-Zc(h Jm;Kn=(Yo[c]T5[b])*(Uv)-(Yy[c]B1[b])*(Up);Yr}Vg crossed Z5[6],xc Z5,scan;Vj term,Jq;Ze X5 Lk B2;Z6 Zc Bp(Yx,Zc a,Zc c Jd=Z0[a-1],v=Z0[c-1],V5[c];Zd Lk[u][y]+Lk[v][x]-Lk[u][x]-Lk[v][y];Cm pairCuts(Yx,Zc u Yb a=Jn+1,n=0,k[6]Zq a<N)Zb z=0;z<J3[u];z Hz b=Yg[C1[24*u+z]Vq]Xd d=abs(b-a)Zq!b||d<2 Xu v=Z0[b-1],V5[b]Xd A=Wz(x,b)+Wz(y,a)Xd B=Wz(u,b-1)+Wz(v,a-1)Xd g=Bp(s,W2-Zc(term*28000*Cn(d)/N+.16*Y2 9,Y2 A,B)))Hy n>=6&&g<=k[5]Xu t=Y2 n,5);Y6 t&&k[Pm<g)k[t]=k[Pm,Hn[t]=Hn[Pm,--t;k[t]=g;Hn[t]=y;n=Y2 6,n+1);}xc[u]=n;}Wm braid(Lc,Zc Yz,Zc K5 Jd=U1(N),x=Jn+1 Zq!xc[u]||x>=N)Lq y=Yg[Hn[U1(1+U1(xc[u]))]]Zq x>y)Qi(x,y)Zq!x||x+1>=y)Lq a=0,b=0,c=0,d=Tr Zz=-1e99;Xa<scan;j++){Zu w=Ke Xd i=1+Jf(w Ww*Yz)Ww Xd k=(w&15)<(Zr)K5?i:1+Jf(w>>8 Vq)*Yz)H0)Xd A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zq!A||A<0||B>=C||D>=N Xu f=w&16?Bp(s,A,C):Bp(s,B,D);ll Xc=(Yo[D]T5[B])*(Yy[C]B1[A])-(Yy[D]B1[B])*(Yo[C]T5[A])Vm q=f-Xc*Jq;if(q>Zz)Zz=q,a=A,b=B,c=C,d=D,Kn=Xc;Vb!a)Cw;m.j=c;Z4 Cj=L1 Yb x=Pn,y=Z0[j-1],v=Uh],w=Z0[j]Pw(y,w),t=sr(x,w)Px;};Cj(a,c);Cj(b,d);Yr}Vj coins[4096];Vg multiK,nShift;Wm fan(Lc,Za Uy,Za Z3,Za slack,Za&Wj){Zu a=Ke,b=Ke Xd u=Jf Zu(Zi(a))*N)Ww Zq Zc(a>>Kh(a H0 Vq)*na)H0];Ys!(a&3)&&Ws)u=BADA[((a H0 Vq)*Ws)H0]Xd i=Jn+1,e=Ly[a>>35&31],v=e Vq;if(Zc(a>>46&7)<oldP Cp){Qx[(a>>56)*Qn>>8 Lb e=v Wp j=Vy Zq i==j||i-1==j)Yc Yq X3=e H0&&(a>>40&3)?Yq(e Vu:Yq(a>>42&1)Zq X3?Wz(v,i-(i>j))>8:Wz(u,j-(i<=j))>8)Lq x=i==N?N:Uh],y=!j?N:Z0[j-1];ll q=Yo[j]T5[i],p=Yy[j]B1[i]Vm P=Xy*Z3*p,Q=Xy*Z3*q;Zc Jl=Zc(a>>43&7)<coalP?(X3?V1[v]:Uk[u]):1+Jf(a>>50)*nShift)>>14)Xd mn=i<j?(X3?j+1:0):j+1,mx=i<j?(X3?N:i-1):i-B6(mn>mx)Lq k=X3?Y2 mx,j+Jl):Xk mn,i-Jl);Zi l=Zl[Wd,h=Zl[u][x]+Zl[y][v];Vk Vi=Yh*Ki;Za th=1/Uy,Zz=B5 kept=-1;Zb t=0;t<multiK;t Hz w=k+(X3?t:-t)Zq w>mx||w<mn)w=X3?mn+t-1:mx-t+B6(w<mn||w>mx)Xj Zc o=w?Z0[w-1]:N,d=w<N?Z0[w]:N;Zi ge=l+Zl[y][d]+Zl[o][x],Te=h+Zl[o][d]Xd dg=Zc(ge&Xm-Zc(Te&Xm,dr=Zc(ge Jm-Zc(Te Jm Vm Jr=coins[b&4095]*th;Za z=slack+dg*Vi-dr*2e-6-(Yo[w]T5 H4*P+(Yy[w]B1 H4*Q+Jr;if(z>Zz){Zz=z;Wj=Jr;kept=w;Je=dg;Jg=dr;Xj}b>>=12;Vb kept<0)Yc k=kept;V7=Y2{i,j,k});V3=Xk{i,j,k})-1;Jh=i+j+k-V7-V3-1;Kn=(Yo[k]T5 H4*p-(Yy[k]B1 H4*q;Yr}Vg maxBlock,extendC;Jc lift(Yi,Zn&w,Za Jr,Uo,RNG&r Xi=Ts;Yq Xh=b-a<c-b;if(Y2 b-a,c-b)>4||c-a<3)Yc Zu keep[8]={};Z4&Qr=Xh?L7:L6;Z4 Cj=Vp v H3*p=&Qr[Lg*v]Ug z=0;z<Lg;z++)keep[z]|=p[z];}Xd l=Xh?b:a,h=Xh?c:b;Y1=Xh?a:b;k<(Xh?b:c);k++)Cj(Xv)Xd p Z5,t Z5,n=0,f=0;Yq spread=extendC&&U1(16)<extendC;Zc Q7=-1;Zb d=0;d<h-l;d Hz k=Xh?l+d:h-d-1,x=Xv;Yq force=keep[x>>6]>>(x&63)&1 Zq!force&&spread&&k==Q7){force=Km Cj(x);Vb force Y7 n>=maxBlock)Yc t[n++]=x;if(spread&&((Xh?V1[x]:Uk[x])>1))Q7=k+(Xh?1:-1)Lt p[a+f++]=x;Vb!n||!f)Yc if(Xh){Bm(Lw+a,Lw+b,p+a+f);Bm(t,t+n,p+c-n)Lt{Tg(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy
(t,t+n,p+a);Bm(Lw+b,Lw+c,p+a+n)Wp dg=0,de=0,Vn=-w.Vx(m),u=Vz(a-1),v=u;ll po=Yo[a],dc T6 i=a;i<=c;i Hz x=i==c?Vz(c):p[i],y=Vz(i);Zi j=sr(u,x),k=sr(v,y);dg+=Zc(j&Vh-Zc(k&Vh;de+=Zc(j Vu-Zc(k Vu;u=x;v=y;if(i==c)Xj Zc d=Wz(x,i)Zq d>8)Yc Vn+=d*w.U7[x];dc+=(po-Yo[Yg[x]])*L5[x];po+=O[x];Vb H9+dc>B||dg*Ki*Yh-de*2e-6-Z3*dc*Xy+Jr<=Zw*Vn)Yc Bm(p+a,p+c,Lw+a);s.W7(a,c-1);H9+=dc;s.Gi+=dg;s.Ei+=de;s.H2;w.Tf(s,m,Vn);Yr}Vj Bq[65536],therm,baseNoise;Vg lenG,keepG;Jc heatBath(Lc,Za Uy,Uo,Za&Wj Yb a=(Ws&&U1(4)Ln)?(Yg[T7]+1)%N:U1(N)Xd Wr=Y2 N-a,U1(16)<keepG?V1[Z0[a]]:1+U1(lenG))Xd b=a+Wr,V5[b-1],lo0=0,hi0=N-Wr;Zb i=a;i<b;i++Jd=Uh];lo0=Xk lo0,Kc-i+a);hi0=Y2 hi0,Qk-i+a)Ug v:Qg[u]H8 Vy<a)lo0=Xk lo0,Vy+1);Vl[u]H8 Vy>=b)hi0=Y2 hi0,Vy-Wr);Vb lo0>hi0)Lq l=Vz(a-1),h=Vz(b);Z4 Xo=L1){Zi z=sr(i,j);Zd Zc(z&Vh*Yh*Ki-Zc(z Vu*2.e-6;}Vm Q2=Z3*Xy*(Uv),beta0=Z3*Xy*(Up)Vm c0=Xo(l,x)+Xo(y,h)-Xo(l,h)-Q2*Yo[a]+beta0*Yy[a];Zr Vt=Ke Vq;Za T=therm/Uy,ss=B5 Qq=-1;Za Zz=c0+T*baseNoise*Bq[Ke Vq]-Y2 2.e-3,Zw*8);Y1=lo0;k<=hi0+Wr;k++Y7(k>=a&&k<=b)||(k<a?k:k-Wr)<lo0||(k<a?k:k-Wr)>hi0 Xu i=Vz(k-1),j=Vz(k)Vm z=Xo(i,x)+Xo(y,j)-Xo(i,j)-Q2*Yo[k]+beta0*Yy[k]Vm nx=Bq[(Vt+k)Vq]*T;if(z+nx>Zz)Zz=z+nx,Qq=k,ss=nx;Vb Qq<0)Yc V7=Y2 a,Qq);V3=Xk b,Qq)-1;Jh=Qq<a?a:b;Wq;Wj=Xk 0.,ss);Yr}Vg invK,invQ Z5[12],nr Z5;Yf Ut{Ya v Hz n=Tr Qh[12];Yd{if(Xe[Wd<-1e6 Ue x=Xe[Wd-Q2*Ck[u]Xd t=Y2 11,n)Zq n==12&&x<=Qh[11])Zf Y6 t&&x>Qh[Pm)Qh[t]=Qh[Pm,Tx[t]=Tx[Pm,t--;Qh[t]=x;Tx[t]=u;n=Y2 12,n+1);}nr[v]=n;}}Vg layers;Vj Th,Ll,recovery;Vj weightR,limitR,pruneR,H7;Ze array<ll,3>oldKey[24];Vg W8;Vg tick,Br;Vj caution;Vg dead B2;Vg nextK,stepK;Z6 Yv turn(Ky,Zh V9&m,Zc Xp Y7 w.U6){Vr;Zd Wp*Pu(t,p,Y9*x)Qw,T8;Qp(p+y,Ch+y,p,Y9*x);Qp(p,t,Y9*y)Wp was=w.Va;w.Va+=Xp;Zc Xz=was?Pg[V7]:0;ll o=Yo[V7],r=Yy[V7];Y1=V7;k<=V3;k Hz v=Xv;Z4&z=data0[v];Vy=k;Yo[W1=o+=z.o;Yy[W1=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Xe[k]=w.U7[v];w.D[k]=b*Pc,Xk l,h));Pg[W1=Xz+=w.D[k];Vb w.Va Y7!was)fill(Pg+1,Pg+V7+1,0)Zq!was)fill(Pg+V3+2,Pg+N+1,Xz);Ys Xp)Y1=V3+2;k<=N;k++)Pg[k]+=Xp;}s.W6;}Jc Ti;Jc Lm(Ky,Zh V9&m,Za room,Uo,Zc Wg Y7 Wg==W8)Ti=Zp Zc Te=w.Vx(m);oldKey[Wg]={H9,s.Gi,s.Ei};Z4 no=[]Wn{Yc}Xd v=Po,m,Te,no)Zq v==w.X8)Yc turn(s,w,m,v);room-=v*Zw;Zc cuts[3]={V7,V7+Ts-Jh,Ts}Xd g=-1;Za low=1e5;Y1:cuts)if(k&&k<N Yb x=Z0[Pl,y=Xv Ld Vm z=Cc-.002*((e Jm*Ki)-Ck[x]-Tc[y]Zq z<low)g=k,low=z;Vb g>0 Jd=Z0[g-1],v=Z0[g]Xd limit=Y2 J3[u],stepK)Xd n=Y2 invK,nr[v])Vm Zz=Wg?-Ll:0.,remain=Tr Bs=Wg?-Ll-limitR*H7:0.;Za ceiling=Wg?pruneR*H7:0.;V9 more,C6;Zc arg1=N,arg2=N;Zh Yq branch=Wg&&!Ti;Za Xw=Zz,K6=0.;Zc Js=limit+n;Zc trials=Js?nextK:B5 guide=Ul[u]&&Wi[u]>=0&&Wi[u]!=v?Wi[u]:-B6(guide>=0)trials+=4;Zc z0=0,Wr=1;Zc a0=Z0[g-1],b0=Z0[g];Zi Te=Zl[a0][b0]Ug t=0;t<trials;t+=2 Yb z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;Zc i=g,j=g;if(guide>=0&&t<4)j=Yg[guide];Ys z<limit)j=Yg[C1[u*24+z]Vq];Y0 i=Yg[Tx[z-limit]]+1;Zc Jl=Wr;if(guide>=0&&t<4)Jl=t/2+1;Ys++z0==Js)z0=0,++Wr;if(i==j||i==j+1 Xu a=Y2 i,j),b=Xk i,j)Xd xi=i==g?a0:Pn,yi=i==g?b0:i==N?N:Uh],xj=j==g?a0:j?Z0[j-1]:N,yj=j==g?b0:Z0[j];Zi one=Zl[xi][yj],two=Te+(i==g?Zl[xj][yj]:Zl[xi][yi]);ll po=Yo[i],pp=Yy[i],O2=Yo[j]-po,P2=Yy[j]-pp;Zc k0=i>j?Xk a+1,b-Jl):Pc,a-Jl),k1=i>j?Y2 b-1,a+Jl):Y2 N,b+Jl)Ps k=X3?k1:k0;if(k==a||k==b)Zf V9 h;Zc L=h.a=Y2 a,k),D=Xk b,k),C=h.b=a+b+k-L-D;h.c=D-B6(L==V7&&D-1==V3&&C==cuts[1]Tv!w.U6&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8)Xu xk=k?Z0[Pl:N,yk=k<N?Xv:N;Zi A=one+Zl[xj][yk]+Zl[xk][yi],Z=two+Zl[xk][yk];h.dGi=Zc(A&Xm-Zc(Z&Xm;
h.dEi=Zc(A Jm-Zc(Z Jm;h.dC=(Yo[k]-po)*P2-(Yy[k]-pp)*O2;Za rem=room+h.dGi*Ki*Yh-Kr*h.dEi-h.dC*Z3*Xy;Zc d=w.Vx(h)Zq rem+Zw*d<=Bs Xu p=Po,h,d,Vp z){Zd rem<=Zw*z+Bs;}Hy p==w.X8||rem<=Zw*p+Bs Ue Kj=room+deltaF(s,h,1,Z3)Vm Kk=Kj-Zw*p;if(Kk<=Bs)Zf array<ll,3>Wh{H9+h.dC,s.Gi+h.dGi,s.Ei+h.dEi}Xd ix=Wg;Y6 ix<=W8&&oldKey[ix]!=Wh)ix++Zq ix<=W8 Tv Kk>0 Y7!Y3,h))Zf turn(s,w,h,p);Yr}{Z4 weak=Vp Ce)Zd 0.;Za q=Ck[x]+Tc[y]Ld;Zd q-Cc+.002*((e Jm*Ki);}Vm opt=Xk{weak(xi,yj),weak(xj,yk),weak(xk,yi)});Kk+=Y2 ceiling,weightR*opt)Zq Wg H3 K5=[](Zc Ce||!Ul[x])Zd 0.;Zd(Wi[x]==y?1.:0.)+(C5[x]==y?Ul[x]/32.:0.);}Vm bonus=K5(xi,yj)+K5(xj,yk)+K5(xk,yi);Kk+=H7*.065*bonus;Vb Kk<=H5 Xu x=Z0[L],y=Z0[D-1]Zq tick-dead[x][y]<Br)Kk-=caution*H7;if(Kk<=H5||!Y3,h)Tv Kk>Zz Y7 branch)C6=more,Xw=Zz,K6=remain;Zz=Kk;more=h;remain=Kj;arg1=x;arg2=y;}Ys h.a!=more.a||h.b!=more.b||h.c!=more.c){C6=h;Xw=Kk;K6=Kj;}Bs=Xk Bs,H5-ceiling);}}Vb more.b Y7 Lm(s,w,more,remain,Lx,Wg-1))Yr dead[arg1][arg2]=tick;if(C6.b&&!Ti){Ti=Km if(Lm(s,w,C6,K6,Lx,Wg-1))Yr}}}V9 inv;inv.a=V7;inv.c=V3;inv.b=cuts[1];inv.dC=-Kn;inv.dGi=-Je;inv.dEi=-Jg;turn(s,w,inv,-v);Yc}Yt Survival{Zc H6=0,n Z5,X1 Z5;Yv Tf(Yx){++H6 Qf Jd=Xv,v=Vz(k+1)Zq n[u]&&X1[u]==v)n[u]++;Y0 n[u]=1,X1[u]=v;}}Za strength Y4 Kb n[a]&&X1[a]==b?Y2 1.,Za(n[a])/Xk H6,1)):0.;}}U9;Yt Trellis{using U64=Zu;Ze V2 M=3841,H=8192,K=12288,J=4096;Yt Arc{J5 v,Q7;Pf Front{Zc tail,Yu;Za score;Pf Set{U64 Wh;Zc head;ll Wa;U64 sig;Pf Map{Set Wt[M+1]Xd Yw=B5 Qr[H]={};X5 Wu[4][J],Yu[4][M+1];Yv Wv){Yw=0;memset(Qr,0,sizeof(Qr));memset(Wu,0,sizeof Wu)Wp slot(U64 x){Zr g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Y6 Qr[g]&&Wt[Qr[g]].Wh!=x)g=(g+1)&(H-1);Zd g Wp Cj(U64 x,U64 sig=0 Yb&i=Qr[slot(x)]Zq!i){i=++Yw;Wt[i]={x,-1,0,sig};Ud<4;b++H3&w=Wu[b][(sig>>(b*12))&(J-1)];Yu[b][i]=w;w=i;}}Zd i;}}tables[2];Front line[2][K];Arc choice Z5[K];X5 p[M]Z5;U64 Wh[512],Qz[M],tag Z5,K7[M]Xd n=B5 Bt=3840;Za Xz=0.283,Yu=Xz;Trellis(){RNG r(93979)Ug z=0;z<512;z++){Wh[z]=(Ke&~511ull)|z;if(z<505)tag[z]=Ke&~(U64(J-1)<<((z&3)*12));}}Yv save(Yx,Za X7 Y7 X7<Yu||n>=Bt||n>=M-1)Zd;copy_n(Jx,N,p[n++]);Yu+=(.985-Xz)/Bt;}Yv solve(Zk,Za Tj,Zc Wb=0,Za Z3=1.){copy_n(Jx,N,p[n])Xd r=n+1-Wb;Ur(Qz,r,0);Ur(K7,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->Wv);x->Wt[x->Cj(0)].head=0;u[0]={N,-1,0}Vm Wk=Yh*Ki;Za Zz=We;Zc end=-1,idx=-1;Za Wj=0;Z4 w=[&]Y4{Zi h=Cb;Zd(h&Xm*Wk-(h Jm*Kr;}Xd by[M]Qf Pt y->Wv);Xa<r;j Hz v=p[j+Wb][k];Qz[j]^=Wh[v];K7[j]^=tag[v];by[j]=y->Cj(Qz[j],K7[j])Wp q=B5 ref=Xv,Q3=k?Z0[Pl:N;Wj+=w(Q3,ref)T5[k]*L5[ref]*Xy*Z3;Zb h=1;h<=x->Yw;h++){Set&Q6=x->Wt[h]Zq Q6.head<0)Zf Ud<4;b++)Zb t=y->Wu[b][(Q6.sig>>(12*b))&(J-1)];t;t=y->Yu[b][t]){U64 Xp=Q6.Wh^y->Wt[t].Wh;Zc z=Xp&511 Zq(z&3)!=b||z>=N||Xp!=Wh[z]||lo[z]>k||hi[z]<k Ue Kj=-1e30;Zc arg T6 i=Q6.head;i>=0;i=u[i].Yu Qj f=u[i].score+w(u[i].tail,z)Zq f>Kj)Kj=f,arg=i;}Kj-=Q6.Wa*L5[z]*Xy*Z3;Set&to=y->Wt[t];to.Wa=Q6.Wa+O[z]Zq q>=K)Zf choice[k][q]={(J5)z,(J5)arg};v[q]={z,to.head,Kj};to.head=q;if(t==by[r-1]Yb X1=k+1<N?Z0[W1:N;Za f=Kj-Wj+w(z,X1)-w(ref,X1)Zq f>Zz)Zz=f,end=k,idx=q;}++q;}Vb!q)Xj Qi(Kd;Qi(x,y);Vb end<0)Zd;Z4 Cl=Z0;Y1=end;k>=0;k--H3 a=choice[k][idx];idx=a.Q7;Cl[k]=a.v;Vb X4(Cl)&&scoreF(Cl)>s.F()+We Y7 fullCost(Cl)<=B)s.Wv Cl),Yj Ys Z3<2.5&&Zv<Tj)solve(s,Tj,Wb,Z3==1.?1.5:2.5);}}};Ze Trellis net;Yt Flow{Zu known Z5[8]={};X5 Q7 Z5={},Li Z5={}Xd periods=Tr turn=1.,nov=1.,response=1.,switched=-1.;Yv observe(Yx,Za Xq Yb dif=0,Cj=0,dist=0 Qf Jd=Xv,v=k==H1?N:Z0[W1
;Zu&Qr=known[u][v/64],h=Qc(v&63);dif+=v!=Q7[u];Cj+=!(Qr&h);Qr|=h;dist+=Y2 12,abs(Li[u]-k));Li[u]=k;Q7[u]=v;Vb++periods==1)Zd;Za z=dif+.03*N;turn+=.2*Cn(dif)/N-turn);nov+=.2*(Cj/z-nov)Vm movement=V6 dist/(9.*z)-(1.23-.46*Xq),-.55,.55);response=exp(0.5625*movement)Vm detect=nov;if(switched<0&&Xq<Th&&Xq>=.18&&detect<0.07){switched=Xq;Th=Xq;}}}K0;Yt Pivot{Zc mode=1,extent=12,outer=5;Zc every=2048,K5=5;Za heat=.35,Xz=.28;Yt Option{ll Xc;Za Wh;Zc cut,Kk,risk,Xp;Pf List{Option a[16]Xd n,edge;Yv put(Option q Yb j=n++;Y6 j&&a[j-1].Wh<q.Wh)a[j]=a[j-1],--j;a[j]=q;}Pf Pick{V9 m;Zc mid=0,Xp=Tr Xo=0,Wh=0;};Vj jitter(Za amp,Zr C3,Zc u,W4 amp*Bq[((C3^Zr(u*509+v))*0x9e3779b9u)H0];}Yq choose(Yx,Zh Zn&w,Zc h,Uo,Za Jr,Za scatter,Zr C3,Pick&Cl){List X2[41],Xh[41]Xd sizes[2]={};Vk Wk=Yh*Ki;Zh Yq clean=Be+s.G>=1.;Ua f=Z0[h-1],t=Z0[h];Zr Bl=Zl[f][t]Ps n=X3?N-h:h;Z4 groups=X3?Xh:X2;Zb Q8=0;Q8<=Y2 n-1,extent);Q8 Hz i=X3?h+Q8:h-Q8;Zc u=X3?Uh]:Pn Zq Wz(u,h-1+X3)>8||(!Q8&&mode==2))Zf Z4&q=groups[sizes[X3]];q.n=0;q.edge=u Zq!Q8)q.put({0,0,h,0,0,0});Y0 Zb Wr=1;Wr<=Y2 n-Q8,outer);Wr Hz c=X3?i+Wr:i-Wr;V9 m;V7=X3?h:c;Jh=i;V3=(X3?c:h)-1 Zq!Y3,m))Xj Zc Xp=Po,m,w.Vx(m),[]Wn{Yc}Hy Xp==w.X8 Xu p=c?Z0[c-1]:N,d=c<N?Z0[c]:N;Zr Te=Zl[p][d]+Zl[Pn][Uh]];Zr Lj=X3?Zl[p][t]+Zl[Pn][d]:Zl[p][Uh]]+Zl[f][d]Xd g=Zc(Lj&Xm-Zc(Te&Xm,r=Zc(Lj Jm-Zc(Te Jm;ll money=(Yo[Ts]T5 H4*(Yy[i]B1[V7])-(Yy[Ts]B1 H4*(Yo[i]T5[V7]);q.put({money,g*Wk-r*Kr-money*Z3*Xy-Xp*Zw,c,g,r,Xp});Vb q.n)++sizes[X3];}}Xb<sizes[0];a++)Ud<sizes[1];b++H3&x=X2[a];Z4&y=Xh[b]Xd u=x.edge,v=y.edge Zq(u==f&&v==t)||(mode==3&&u!=f&&v!=t))Zf Zr e=Zl[Wd Xd g=Zc(e&Xm-Zc(Bl&Xm,r=Zc(e Jm-Zc(Bl Jm Vm C7=g*Wk-r*Kr+Jr;Za noise=jitter(scatter,C3,Kd Vm Qy-1.e-12;Z7<x.n;i++H3&l=x.a[i]Zq clean&&l.Wh+y.a[0].Wh<cutoff)Xj Xa<y.n;j++H3&z=y.a[j]Zq clean&&l.Wh+z.Wh<cutoff)Xj V9 m;V7=l.cut;V3=z.cut-1;Jh=Jn+1;m.j=Vy;Je=g+l.Kk+z.Kk;Jg=r+l.risk+z.risk;Kn=l.Xc+z.Xc;Zc Xp=l.Xp+z.Xp;Za d=Uc,1,Z3)-Zw*Xp;if(d+Jr<=0 Ue Va=d+Jr+noise;if(Va>Cl.Wh)Cl={m,h,Xp,d,Va},Qy-1.e-12;}}}Zd Cl.mid!=0;Cm apply(Ky,Zh Pick&Cl H3&m=Cl.m;Zc h=Cl.mid;Z4 b=Lw Zq Jh<h)rotate(b+V7,b+Jh,b+h)Zq m.j>h)rotate(b+h,b+m.j,b+Ts);T9 s.W6;w.Tf(s,m,Cl.Xp);}Yq drive(Ky,RNG&r,Za Uy,Uo Yb h=1+U1(H1)Zq Ws&&U1(8)<K5)h=Y2 H1,Yg[T7]+1);Pick a;Zr C3=Ke Zq!choose(s,w,h,Lx,coins[C3&4095]/Uy,heat/Uy,C3,a))Yc apply(s,w,a)Zq!w.Va)Yj Yr}};Yf refreshValues(Yx){Xb<N;++a){B9=-1e9;Zb c:X6[a])B9=Xk B9,sv(a,c)*Yh Uu(a,c)-Td*Tc[c]);}Cm mirror(Ky,Zr Zs){Bg=!Bg;Qi(O,L5);Qi(Qg,Bd);Qi(L6,L7);Tg(topo.Yn,topo.Qm);Ve Yb l=lo[i];lo[i]=H1-hi[i];hi[i]=H1-l;Cf};Qi(Ck[i],Tc H4;xc[i]=0;Xa<i;j++){Qi(SR[i*N+j],SR[j*N+i]);Qi(Lk[W5,Lk[j]H4;Qi(tax[W5,tax[j]H4;Qi(Xe[W5,Xe[j]H4;Qi(dead[W5,dead[j]H4;}}Zb t=0;t<Qn;t Hz a Z5;Ur(a,N,-1);Ye Yb Qx[t]Zq v>=0)a[v]=u;}Yd Y5.Yu[u][t]=a[u];}Y5.B7;Z4 flip=[&](Zo&x){Tg(x.p.Yn,x.p.Qm);x.W7(0,H1);};Qi(V1,Uk)Zq U9.H6){Survival tmp{};tmp.H6=U9.H6;Ur(tmp.X1,N,-1)Kz Yb b=U9.X1[a]Zq b>=0)tmp.X1[b]=a,tmp.n[b]=U9.n[a];}U9=tmp;Vb K0.periods Yb Te Z5;Ur(Te,N,N)Kz){Te[K0.Q7[a]]=a;K0.Li[a]=H1-K0.Li[a];}copy_n(Te,N,K0.Q7)Kz){K0.known[a][N/64]&=~(Qc(N%64));Ud<a;b++H3&x=K0.known[a][b/64];Z4&y=K0.known[b][a/64]Zq((x>>(b%64))^(y>>(a%64)))&1)x^=Qc(b%64),y^=Qc(a%64);}}}flip(s);flip(Ux);w.Wv s);Ve)Wi[Ux.p[i]]=Ux.at(Lu);Ur(Ul,N,0)Qf)Pg[W1=Pg[k]+w.D[k];Z7<Hj;i++)Tg(net.p[i],net.p[i]+N)Xd lower Z5,upper Z5;Ye Yb a=Kc,b=Qk Ug v:Qg[u])a=Xk a,Vy+1);Vl[u])b=Y2 b,Vy-1);lower[u]=a;upper[u]=b;}Vk local=.47,dis=.65,Xc=.72;Yd V8(Xe[Wd
>-100. Yb i=Jn,j=Vy;Z4 penalty=Vp a,Pb,Zc d Yb Qq=k-(d<k)Vm charge=Za((Yo[k]T5[d])*L5[a]-(Yy[k]B1[d])*O[a])*Xy;Zc Jl=Pc,Xk lower[a]-Qq,Qq-upper[a]));Zd Xc*V6 charge,-.4*H7,2.*H7)+dis*H7*Y2 1.,.24*Jl);}Vm fee=Y2 penalty(u,j,i),penalty(v,Lu,j));Xe[Wd=sv(Kd*Yh-Kx(Kd-.075*Tt-local*(fee+H7*.55*abs(i-j)/N);}Jo;Jz;}Ze V2 archEvery=32,archLen=5;Ze constexpr Za archStart=.29,archHeat=1.3;Jc arch(Ky,RNG&r,Za Uy,Uo Jd=U1(N)Zq Ws&&U1(3)Ln)u=T7 Xd v=Ly[U1(32)]Vq;if(U1(3)Ln&&nr[u]){v=u;u=Tx[U1(Y2 nr[v],5))]Wp b=Jn+1,c=Vy Zq b+2>c)Lq l=Y2 b,1+U1(archLen)),q=Y2 N-c,1+U1(archLen)Hy U1(2))l=Uk[u]Zq U1(2))q=V1[v]Xd a=b-l,d=c+q;if(a<0||d>N)Lq lo0=Xk{b+1,Kc-4,V4-5}),hi0=Y2{c-1,Qk+6,Vv+5}Hy hi0<lo0)Yc ll L=Up,R=Yo[d]T5[c],P=Uv,Q=Yy[d]B1[c]Xd V5[d-1],i=a?Z0[a-1]:N,j=d==N?N:Z0[d],f=Z0[b],t=Z0[c-1];Zr Cj=Zl[i][f]+Zl[t][j]+Zl[Wd;Zr sub=Zl[i][x]+Zl[u][f]+Zl[t][v]+Zl[y][j]Vm temp=archHeat/Uy;Za Zz=0;Pivot::Pick Cl;Zb h=lo0;h<=hi0;h Hz k=Z0[h-1],z=Z0[h];Zr A=Cj+Zl[k][x]+Zl[y][z],B0=sub+Zl[k][z];V9 m;Ty=b;m.j=c;V3=d-1;Je=Zc(A&Xm-Zc(B0&Xm;Jg=Zc(A Jm-Zc(B0 Jm;Kn=(Yo[h]T5[b])*P-(Yy[h]B1[b])*L+(Yy[c]B1[h])*R-(Yo[c]T5[h])*Q;Za K6=coins[Ke&4095]*temp;Za raw=Je*Yh*Ki-Jg*2.e-6-Kn*Z3*Xy+K6;if(raw+Zw*w.Vx(m)<=Zz)Zf V9 p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;Z4 no=[]Wn{Yc}Xd X2=Po,p,w.Vx(p),no)Zq X2==w.X8 Xu Xh=Po,p2,w.Vx(p2),no)Zq Xh==w.X8 Ue Xp=Uc,1,Z3)+K6-Zw*(X2+Xh)Zq Xp<=Zz||!Y3,p)||!Y3,p2))Zf Zz=Xp;Cl={m,h,X2+Xh,Xp,Xp};Vb!Cl.mid)Yc Pivot::apply(s,w,Cl)Zq!w.Va)Yj Yr}Yt Drift{J5 lag[32]Z5;Zc at=Tr ema=-1;Za observe(Yx,Zc n,Za goal,Zc Kq,Za Tk,Za Q2 Yb different=0,index=at++%n;Ve Jd=Uh],v La;different+=lag[index][u]!=v;lag[index][u]=v;Vb at<=n)Zd 1.;Za Bu=(different+.05*N)/(Kq+.05*N)Vm ref=(N*(1.-exp(-Tk*8192*n*.46/N))+.05*N)/(goal+.05*N)Vm rel=V6 Bu/ref,.35,2.5)Zq ema<0)ema=rel;ema+=.17*(rel-ema);Zd pow(ema,Q2);}}drift;Yf anneal(Zk,X9,Lp,Za heat=Uj,Za mu0=Bf Y7 heat>.5&&N>=50)K4(Qo+s.G));Vk curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;Ua mode=1,Yz=4,K5=6;Vk factor=2.09,initprice=0.71,pEnd=0.747;scan=2;term=.6;Za qq=1./Ta;Jq=29000/(qq*100+.002);U3){xc[i]=0;Xa<N;++j)Lk[W5=Zc(Jq*(qq*sv(i,j)-Kx(i,j)));}Jq*=Xy;Vk live=0.874,kept=1.4,rho=.27,K2=.05;Za ema=-1;Zc hist Z5;Ve)hist[Uh]]La;Ua chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Za&d:Bq Qj u=(Zt(1048576)+.5)/1048576.;d=-log(-log(u));}weightR=.9;limitR=.5;pruneR=.7;H7=Uq;layers=7;recovery=2.18;nextK=30;stepK=5;Th=.34;Vk grantW=0.76,gateW=1,radiusW=1.5;Ua freq=8;caution=.6;Br=17;Vk lose=2.52;invK=stepK;if(invK&&N>=50)Ut Vm Xq=0;Vk ramp=lose*1.875,pivot=.018;Ua liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Z7<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP=5;conf=1.5;Q3=.06;rent=.05;Zh Yq adapt=N>=20,Xr=heat>0.5;if(Xr){Qn=Y5.slot=0;Ur(V1,N,1);Ur(Uk,N,1);}Za Vi=0.001+38.0*Y2 0.01,Yh)Vm T0=adapt?Vi*(Xr?0.38:0.135):heat*C4(s,Vd,1)Vm Tend=adapt?Vi*0.055:T0*1e-4;Za Uy=Uj/T0,adj=Bf;long X1=Tr Xz=Zv,invDur=Uj/Xk 1e-9,Z2-Xz);Yj long Uz=0,Vf=0;Zn Hx;Zo peak;Za K8=-Z9;Zc arcs=0 Zj Zh Z4&Qr:Bd)arcs+=Zc(Qr Yl);Zh Zr Zs=N<50?0u:(4*arcs<N?6:13);Ua fq=15-mode;if(Zs)initQ(Zs);Yq K9=Hk&&H9<=B;if(K9){Ur(Hx.U7,N,4);Hx.Wv s);Hx.U6=Km Yd if(Kc||Qk!=H1)Hx.U6=Zp}Za control=Uj;Zc Wl=0;Vk extra=(Hk)?initialExtraPrice(s):Bf;Za Zw=Bf,Z3=Uj;Z4 Tl=[&](){K9=Zp if(!W0)Zd;Z4 p=Q0(Z0)Zq X4(p)&&Uw<=B)s.Wv p);Y0 s=Ux;W0=0;Yj}Vm Jt=.625;Za Tm=.45;Za traceAt=.41;Za wave=.34,wake=B5 pairA Z5,pairB Z5,paid Z5,np=0;Z4
clearWave=[&](Y7!Q5)Zd;Z7<np;i Hz a=pairA[i],b=pairB[i];SR[a*N+b]-=Zr(paid H4<<17;Cb-=Zr(paid H4<<19;}Q5=Zp np=0;L4.syncGE(Hy!W0)Yj};constexpr Za sens=.92,goalTune=1.1,startLag=.28;V2 tau=15;Ze Pivot dual;RNG pivotRng(Vd.s^0xabb195c18ULL)Zj;;Vf++Y7(Vf&255)Ln Qj t=Zv;tick=1+Br+Zc(Vf>>10)L3*invDur;Xq=X7;if(Q5&&(X7>=wake||X7>=Tm||X7>=Jt||X7>=.965))clearWave(Hy K9&&!Q5&&X7>=wave&&X7<.925&&X7+.01<Tm&&X7+.009<Jt){wave=X7+.036;wake=X7+.007;Zc amount=V6 Zc(1.8e6/Uy),60,520);Y1=1;k<N;k Hz a=Z0[Pl,b=Xv Zq Bn[a]<8||pivotRng.Z1(10)Ue C0=Ck[a]+Tc[b]-Ca+Kx(W2 Zq C0<-.55*H7)Zf pairA[np]=a;pairB[np]=b;paid[np++]=amount;SR[a*N+b]+=Zr(amount)<<17;Cb+=Zr(amount)<<19;}Q5=Km L4.H2;Vb K9&&X7>=Tm&&X7<.956&&!(Vf&16383)){Tm+=.25;mirror(s,Hx,Zs);K8=-1e20;Z4 invert=[](Z4 Qr Yb Q7 Z5;Ur(Q7,N,-1);Ve)if(Qr[i]>=0)Q7[Qr[i]]=i;copy_n(Q7,N,Qr);};invert(hist);Yk<Y2 tau,drift.at);k++)invert(drift.lag[k]);Vb K9&&X7>=archStart&&!(Vf&(archEvery-1)))Xa<Xk 1,256/archEvery);j++)Uz+=arch(s,Hx,Vd,Uy,Lx)Zq K9&&dual.mode&&X7>=dual.Xz&&X7<.982&&!(Vf&(dual.every-1))&&dual.drive(s,Hx,pivotRng,Uy,Lx))++Uz;if(K9&&X7>=traceAt){traceAt=X7+.004;Ye Yb a=Vz(Jn+1)Zq C5[u]==a)Ul[u]=Y2 32,Ul[u]+1);Ys(Ul[u]-=3)<=0)C5[u]=a,Ul[u]=1;}Vb Hk&&X7>=.08+U9.H6*.15)U9.Tf(s)Zq Hk&&!(Vf&16383))K0.observe(s,X7)Zq Hk Y7!Hj&&X7>=net.Yu){K4(Yh);Jo;}net.save(s,X7);Vb Hk&&X7>=Jt&&X7<.975&&!Jj){Jt+=.085;Zo b=Ux;Za f=U5;net.solve(b,Z2,Pc,Hj-960)Hy U5>f+We&&U5-s.F()+Zw*W0>(Z3-1)*(Ux.Xc-H9)*Xy){s=Ux;if(K9){W0=0;Hx.Wv s);}}Vb N>=20&&(Vf&16383)Ln Y7!Vf||(Vf&Vh==0)Jz;Vb Zs Y7 Cq)updateCoalitions(s,Vd)Zq Xr&&(Vf&4095)Ln Qj f=s.F(Hy f>K8){peak=s;K8=f;Vb(Vf&Vh==0){Y5.save(peak);K8=-Z9;}Vb(Vf&511)Ln Jd=Jf Vf>>8)%N);rerank(s,u);rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,Zs);fillQ((u+1)%N,Zs);Vb Xr)Z3=Uj+initprice*extra*Xk Bf,Uj-X7/pEnd);Ys mu0>Bf)Z3=Uj+mu0*Xk Bf,Uj-1.2*X7);Vb K9 Qj u=X7/stopsoft;if(u>=Uj)Tl();Y0{if(Vf&&!W0)++Wl;if(Vf&&Cq){control=V6 control*exp(.10*(CH*.18-Wl/32.0)),.04,4.0);Wl=0 Zq!Hx.U6&&(Vf Vq)Ln)Hx.adjust(s);}Zw=Vi*.075*.25*control*pow(2.0/.075,u*u);}Vb adapt&&Vf&&Cq Qj rate=(Uz-X1)/8192.0;Za decay=Zs&&Xr?fade:0.01;Za Tk=factor*(Zs?1.2:Uj)*(Xr?0.019:0.003)*pow(decay,X7*(1+curve*(1-X7))*cooldown)Xd changes=0;Ve Yb&h=hist[Uh]],v La;changes+=h!=v;h=v;}Za goal=N*(1-exp(-kept*Tk*8192/N))Vm Bu=changes/(goal+.02)Zq Hk){Bu*=K0.response;if(X7>=startLag)Bu*=goalTune*drift.observe(s,tau,goal,changes,Tk,sens);Vb ema<0)ema=Bu;ema+=(Bu-ema)*rho;Za step=V6-K2*log(.025+live*ema+(1-live)*rate/(Tk+1e-6)),-.06,.06);adj=V6 adj+step,-1.8,Uj);X1=Uz;}Uy=Uj/(T0*pow(Tend/T0,X7)*exp(adj));}Ll=recovery/Uy;V9 m;Za Wj=-B6(Zs&&Vf%GRate==0 Y7!heatBath(Jy,Uy,Z3,K9?Zw:0,Wj))Zf}Ys Zs&&(Vd.s>>60)<(Zr)mode Y7!((Vd.s&7)?braid(Jy,Yz,K5):four(Jy,Yz,K5)))Zf}Ys Zs&&Jf Vd.s>>60))<mode+fq Y7 Wn(Vd.s>>48&15)<chance Y7!fan(Jy,Uy,Lx*Y2 10,W0),Wj))Zf}Ys!quick(Jy))Zf}Ys!propose(Jy,Zs)Ue d=Uc,1,Z3)Zq K9 Yb Te=Hx.Vx(m)Vm Jr=Hw;Z4 rescue=[&]Cn bump Y7 Xx||Xq<pivot)Zd;Za grant=Jr*(lose+Xq*Xq*ramp)Zq Xq>=Th+.01&&d+grant<=bump&&Jf Vd.s>>34)&15)<freq Y7 d+grant+radiusW*H7<=bump)Zd;Z4 C0=[&]Y4{if(a<0||b>=N)Zd 0.;Zc V5[b]Ld;Zd Ck[x]+Tc[y]-Cc+(e Jm*Kr;}Vm opt=Xk{C0(V7-1,Jh),C0(V3,V7),C0(Jh-1,Ts)});grant=gateW*grant+grantW*opt;Vb d+grant>bump&&Y3,m)){W8=Xq>=Th?layers:Pe(Lm(s,Hx,m,d+Jr,Lx,W8)){++Uz Zq!W0)Yj}}}Zq d+Jr+Zw*Te<=0){rescue(0);Zf}Z4 U8=Vp x){Zd d+Jr<=Zw*x;}Xd Xp=Hx.Vn(s,m,Te,U8)Zq Xp==Zn::X8||U8(Xp)Y7!Xx&&Xq>=pivot Yb z0=Z0[V7],z1=Z0[Jh]Xd
pay=Hx.U6?0:Hx.Xe[V7]*Hx.Xf(z0,V7+Ts-Jh)+Hx.Xe[Jh]*Hx.Xf(z1,V7);rescue(Zw*(pay-Te));}Zf Vb!(Xx==2?fourPrec(W3:Xx?K3(W3:Y3,m))Y7!Xx&&Zc(Vd.s>>50&15)<liftR&&lift(s,m,Hx,Jr,Lx,Vd)){Uz++Zq!W0)Yj}Zf Vb!Xx)turn(s,Hx,m,Xp);Y0{Vr;Hx.Tf(s,m,Xp);}}Y0{if(d<0&&d+(Hw)<=0 Tv!Q4(W3)Zf Vr;}Uz++Zq!W0&&(d>0||K9||Z3!=Uj)&&H9<=B)Yj}clearWave();Tl();Yj Ws=0;}Ze uint16_t J6 B2;Vg Vo=0;Yf buildNetEdges(Y7!Hj){Vo=0;Zd;}U3)memset(J6[i],0,sizeof(uint16_t)*N)Ug r=0;r<Hj;++r){Zh X5*Qr=net.p[r];Yk+1<Hm)J6[Qr[k]][Qr[W1]++;}Vo=Hj;}Lo J7 Y4{if(a<0||b<0||a>=N||b>=N||!Vo)Zd Bf;Zd Y2 Uj,Za(J6[a][b])/Vo);}Yt Band{using U64=Zu;Yt Kl{U64 a,b;Kl operator&(Kl x)Kb{a&x.a,b&x.b};}Kl operator|(Kl x)Kb{a|x.a,b|x.b};}Yv mark(Pb){Pp|=Qc(k&63);}Yv del(Pb){Pp&=~(Qc(k&63))Wp Wu()Kb a?Xn(a):64+Xn(b)Wp pop(Y7 a Yb i=Xn(a);a&=a-1;Zd i Wp i=Xn(b)+64;b&=b-1;Zd i;}Yq has(Pb)Kb(Pp>>(k&63))&1 Wp Yw()Kb Bv(a)+Bv(b);}operator Yq()Kb a||b;}};Ze Kl Y8(Zc i){Zd{i<64?(Qc i)-1:Hg,i<=64?0ULL:(Qc(i-64))-1};}Ze V2 M=128,H=1<<16,W=1024,K=24;Yt Job{Zc at,to,early,late,Q6,X1,Wr,Z2;ll o,p;Kl Qg,pref;Pf Line{Kl rem,due;Zc tm,X1;Zr hash;Za Xo;Pf Ed{Za raw,f;Zr code;Zc src;J5 J8;Pf Back{J5 father,J8;}Xd Yz=244,degree=15,Js=112,cap=6;Za W9=1.;Za fee=0.188,noise=.044,alpha0=.24,disp=.12;Zc cutbin[W*(K+8)]Vm margin=.11,bins=126;Za noise0[4096]Vm wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Z5={}Xd tries=5,land=2;Za breadth=1.04,capRange=.6,wide=1.4;Hp>select(B8 Yb n=Y2{N,126,Js/2+Zt(Js)}Hy Qe>=chance Yb Xz=Zt(N-n+1)Zq Zt(5)Ln)Xz=Zt(2)?0:N-n;Ur(brk,N,1);Zd{Xz,Xz+n}Wp Yw=Y2 land,(n+10)/11)Vm Ha=Uq,cash Z5,Kj Z5;Zc Ks Z5,C7[2]Xd X2=N,Xh T6 i=1;i<N;i Hz a=Pn,b=Uh]Vm ev=Ca-Kx(W2;cash[i]=(ev-grip*(Ck[a]+Tc[b]))/Ha+mix*(Vo?J7(W2:U9.strength(W2);Ks[i-1]=i;}cash[0]=.5;Za g=1.e6;Zc Wu=Zt(N),Xw=Zt(N)Ug r=0;r<tries;r Hz i=1+Zt(H1),a=Pn Xd num=Y2 J3[a],14)Zq!num Xu u=X6[a][Zt(num)]Xd j=Jn Zq!j||abs(j-i)<n/6||abs(j-i)>capRange*N Ue b=cash[i]+cash[j]+(Ck[a]+Tc[u]-sv(a,u)*Yh+Kx(a,u))/Ha;if(b<g)Wu=i,Xw=j,g=b;}C7[0]=Wu;C7[1]=Xw;Za fuzz=wobble*(.5+Qe)Vm w=wide*Y2 N,Xk n,Zc(n*(1+Qe))))Ug i=1;i<N;++i Yb d=N;Xa<Yw;j++)d=Y2 d,abs(i-C7[j]))Vm z=(d*Yw-.42*n)/w;Za near=z;Kj[i]=near+breadth*cash[i]-fuzz*Bq[Vc Vq];brk[i-1]=0;}J4(Ks,Ks+n-1,Ks+H1,[&]Y4{Zd Kj[a]<Kj[b];});Yk<n-1;k Hz i=Ks[k];X2=Y2 i,X2);Xh=Xk i,Xh);brk[i-1]=1;}X2=Pc,X2-1);Xh=Y2 N,Xh+1)Zq X2<n/6)X2=Pe(N-Xh<n/6)Xh=N;Zd{X2,Xh}Wp Hb=0,tab[H]={},loc[H],own Z5,Q9[M],Um;Zr Wh[M]Vm Xo[M][M],share[M],Q3[M],Wk,Ha;ll po[M],pp[M]Xd pi[M];Job J8[M];Ed C2[W*(K+8)];Line X0[W],after[W];Back route[M][W];Band(){RNG gen(212733)Zj Z4&x:Wh)x=gen.Yu();}Za w Y4 Zh{Zi e=Cb;Zd(e&Xm*Wk-(e Jm*Kr;}Yv prepare(B8,Zc l,Zc r,Yq T4){Ha=Uq;Wk=Yh*Ki;Zc m=0;Ur(own,N,-1)Ug i=l;i<r;Yb j=Lu;Y6 j<r&&!brk[j-1])++j;Job&z=J8[m++];z.at=i;z.to=j;i=j;}Um=m;if(T4)Tg(J8,J8+m);po[0]=pp[0]=pi[0]=0;Z7<m;i++H3&z=J8[i]Xd a=z.at,b=z.to;Zc low=0,K8=N;Wo Jd=Xv;own[u]=i;low=Xk low,Kc-k+a);K8=Y2 K8,Qk-k+a);}z.Wr=b-a;z.early=T4?r-K8-z.Wr:low-l;z.late=T4?r-low-z.Wr:K8-l;z.o=Up;z.p=Uv Zq T4)Qi(z.o,z.p);z.Q6=Z0[T4?b-1:a];z.X1=Z0[T4?a:b-1];po[Lu]=po[i]+z.o;pp[Lu]=pp[i]+z.p;pi[Lu]=pi[i]+z.Wr;Q9[i]=i;}sort(Q9,Q9+m,L1){Zd J8[i].late<J8[j].late;});Z7<m;i++)J8[Q9[i]].Z2=i;Zc Vx=l?Z0[l-1]:N,Yu=r<N?Z0[r]:N;J8[m].X1=T4?Yu:Vx;J8[m].Q6=T4?Vx:Yu;Z4 arc=[&]Y4{Zd T4?w(b,a):w(W2;};Xb<=m;a++Jd=J8[a].X1,b=a==m?0:a+1,v=J8[b].Q6;Za z=arc(Kd;Q3[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(T4?Tc[u]-Ck[v]:Ck[u]-Tc[v]))+alpha0*(T4?Tc[u]:Ck[u]));}Z7<=m;i++){
Job&d=J8[i];d.pref={};d.Qg={}Zq i<m)Y1=d.at;k<d.to;k Hz v=Xv;Zb a:(T4?Bd[v]:Qg[v])H8 own[a]>=0&&own[a]!=i)d.Qg.mark(own[a]);}Za Qh[K]Xd nn=0,ind[K]Xd k=i==m?0:Lu;Xa<=m;j++Qj Vn=arc(d.X1,J8[j].Q6)-Q3[j]+share[j?j-1:m]-share[i];Xo[W5=Vn/Ha;if(Vo&&j!=m&&j!=i&&j!=k Qj ns=T4?J7(J8[j].Q6,d.X1):J7(d.X1,J8[j].Q6)Zq ns>0.01)Vn+=0.12*Ha*ns;Vb j==m||j==i||j==k Ue z=Vn-disp*Ha*(.014*abs(pi[k]-pi[j])+.2*Y2 4,Xk{0,J8[j].early-pi[k],pi[k]-J8[j].late}))Hy nn==degree&&Qh[nn-1]>=z Xu t=Y2 nn,degree-1);Y6 t&&Qh[Pm<z)Qh[t]=Qh[Pm,ind[t]=ind[Pm,--t;Qh[t]=z;ind[t]=j;nn=Y2 nn+1,degree);}Xa<nn;j++)d.pref.mark(ind[j]);}}Yv scan(Zk,X9,Zc l,Zc r,Yq T4,Za Tj){prepare(s,Vd,l,r,T4)Xd m=Um;Line*x=X0,*y=after;x[0]={Y8(m),Y8(m),0,m,0,0}Xd n=1,Zz=-1,ix=Tr K8=1.e-12,low=-1.;Zc Wi=0,id0=-1;Za ev=fee*Ha*(.4+1.2*Qe),eta=noise*Ha*1.7*Qe Vm inv=W9*Xy/Ha;ev/=Ha;eta/=Ha;Z7<4096;i++)noise0[i]=eta*Bq[Vc Vq];Yk<m&&n;k++Pt Zc num=0;Hb++Xd C8[256]={}Vm floor=low-margin;Kl suffix={~Y8(k+1).a&Y8(m).a,~Y8(k+1).b&Y8(m).b};Xa<n;j++H3&t=x[j];Kl a=t.rem;Zc w=Q9[t.due.Wu()],expires=J8[w].late,at=t.tm;if(expires<at Xu v=t.X1;Kl heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Xd gaps=heads.Yw();Kl Kt=(heads|J8[v].pref)&a;Zc Bl=heads.Wu(Hy Bl+1<m&&a.has(Bl+1))Kt.mark(Bl+1)Zq expires==at)Kt={},Kt.mark(w);Y6 Kt Yb i=Kt.pop();Z4&z=J8[i]Zq z.early>at||z.late<at||(i!=w&&expires<at+z.Wr)||(z.Qg&a)Xu g=gaps+Zc(i&&a.has(i-1))+Zc(a.has(Lu))-B6(g>cap)Zf ll C=Pe(i!=Bl){Kl b=a&Y8(i);Y6 b Jd=b.Wu()Xd e;if(u<64){U64 Qz=(~b.a)&(Hg<<u)Zq Qz){e=Xn(Qz);b.a&=(Hg<<e)Lt{e=64;b.a=0;}}Y0{U64 Qz=(~b.b)&(Hg<<(u-64));e=64+Xn(Qz);b.b&=(Hg<<(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Za d=t.Xo+Xo[v][i]-C*inv;Kl tail=a;tail.del(i)Zq tail.a==suffix.a&&tail.b==suffix.b Qj Xc=d+Xo[i][W1 Zq Xc>K8)K8=Xc,Zz=k,Wi=j,id0=i;}Zr h=t.hash^Wh[i]Xd b=(h+Wh[i]*13585u)H0;Za fit=d-ev*g+noise0[Vc&4095]Zq fit<floor&&n>Yz/2&&h!=0 Xu e;if(tab[b]==Hb&&C2[loc[b]].code==h&&C2[loc[b]].J8==i){e=loc[b]Zq d<=C2[e].raw)Zf C8[cutbin[e]]--Lt tab[b]=Hb,loc[b]=e=num++Xd bin=84+Zc(V6(fit-low)*bins,-84.,171.));C8[bin]++;cutbin[e]=bin;C2[e]={d,fit,h,j,(J5)i};}}Zc cap=Yz,Hc=255;Y6 Hc>0&&cap>C8[Hc])cap-=C8[Hc--]Zq num>=Yz)low+=(Hc-84)/bins;Y0 low=Xk-2.5,low-.2);n=0;Xb<num&&n<Yz;a Hz b=cutbin[a]Zq b<Hc||(b==Hc&&--cap<0)Xu j=n++;Z4&c=C2[a]Xd i=c.J8;Z4&z=J8[i];Z4&t=y[j];t=x[c.src];route[k][j]={(J5)c.src,(J5)i};t.Xo=c.raw;t.rem.del(i);t.due.del(z.Z2);t.tm+=z.Wr;t.X1=i;t.hash=c.code;}Qi(x,y);Vb Zz>=0 Yb ids[M];ids[Zz]=id0;ix=Wi;Y1=Zz-1;k>=0;k--H3 z=route[k][ix];ids[k]=z.J8;ix=z.father;}Z4 p=Z0;Zc a=T4?r-pi[Zz+1]:l;Yk<=Zz;k++H3&z=J8[ids[T4?Zz-k:k]]Ug j=z.at;j<z.to;j++)p[a++]=Z0[j];Vb!X4(p))Zd;if(Uw>B)W9=Y2 32.,W9*1.35);Y0{W9=Xk 1.,W9*.91)Zq scoreF(p)>s.F()+1.e-12)s.Wv p),Yj}}}Yv apply(Zk,X9,Za Tj){Y6 Zv<Tj H3[l,r]=select(s,Vd)Xd a=r-l;scan(s,Vd,l,l+a,Zt(2),Tj);}}};Yf polish(Zk,Lp){Z8>firstSucc(N),lastPred(N);Yq Hd=Km Y6 Hd&&Zv<Z2){Hd=Zp Xb<N&&Zv<Z2;a++)Zb Wr=1;Wr<=4;Wr++)Zb dir=0;dir<2;dir++)Zb d=1;d<N;d++){V9 m;Xx=Pe(dir==0){Ty=a+Wr;V3=Jh+d-1 Lt{Jh=a;V3=a+Wr-1;V7=a-d;Vb V7<0||V3>=N||Jh>V3)Xj Wq Zq Uc,1)>We&&Q4(W3){Vr;Hd=Km}Vb Ph)Xj U3 Yb fs=N,lp=-1;Vl[Uh]])fs=Y2 fs,Vy)Ug u:Qg[Uh]])lp=Xk lp,Jn);firstSucc[i]=fs;lastPred[i]=lp;}Xb+2<N&&Zv<Z2;++a Yb x=Z0[a],cMax=Y2{H1,hi[x],firstSucc[a]-1})Ug c=a+2;c<=cMax;++c Yb y=Z0[c]Zq lo[y]>a||lastPred[c]>=a)Zf V9 m{};Xx=1;Ty=-1;V3=c;deltaSwap(W3 Zq Uc,1)>We&&Tb(W3){Vr;Hd=Km Xj}}}}Yj}Yf Ql(Zo&Qa,Qu&Wf){Zo Qb;Qb.Wv Wf);Yq improves
=Qa.Xc>B?Qb.Xc<Qa.Xc:Qb.Xc<=B&&Qb.F()>Qa.F()+We;if(improves&&X4(Wf)){Qa=Ls(Qb);Yp(Qa);}Cm mergeChains(Zk,X9,Zc X2,Zc Xh,Za He){Yt Chain{Z8>jobs,required;Zg<ll>Wa{0};}Un[2];Z8>color(N,-1),Qh(N,0)Xd X3=0;Ua run=1+Zt(6);Y1=X2;k<Xh;Yb Tj=Y2 Xh,k+1+Zt(run))Zj;k<Tj;++k Pa=Xv;Chain&c=Un[X3];color[v]=X3;c Qd.Kw;Qh[v]=Zc(c Qd Yl);c.Wa.Zm c.Wa.Hh+Ji);}X3^=1;Vb Tz.Xs)Zd;Zb d=0;d<2;++d)Zb v:Un[d]Qd Yb Bw=0;Vs)if(color[u]==1-d)Bw=Xk Bw,Qh[u]);Un[d].required.Zm Bw);}Ua n0=Un[0]Qd Yl,n1=Tz Yl,Tn=2*(n1+1);Vk Xl=-1e100;B4>dp((n0+1)*Tn,Xl);Zg<Zr char>Qt(dp Yl,0);Ua Vx=Vz(X2-1),after=Vz(Xh);Vk gainWeight=Qo+s.G);Z4 arc=Vp u,W4 gainWeight*sv(Kd Uu(Kd;};dp[0]=dp[1]=0;Z7<=n0;++i)Xa<=n1;++j Yb Wb=i*Tn+2*j,k=X2+i+j;if(dp[Wb]==Xl&&dp[Wb+1]==Xl Xu prev0=i?Un[0]Qd[i-1]:Vx,prev1=j?Tz[j-1]:Vx;ll Ci=L0+Yo[X2]+Un[0].Wa[i]+Un[1].Wa[j]Ug d=0;d<2;++d Yb h=d?j:i,other=d?i:j;Zh Chain&c=Un[d]Zq h==Zc(c Qd Yl)||c.required[h]>other Xu v=c Qd[h]Zq k<V4||k>Vv Ue f0=dp[Wb]+arc(prev0,v),f1=dp[Wb+1]+arc(prev1,v)Xd dest=d?Wb+3:Wb+Tn;dp[Lr=Xk f0,f1)-He*Za(Ci*Ub)/B;Qt[Lr=f1>f0;}}Zc i=n0,j=n1,off=i*Tn+2*j;Zc d=dp[off+1]+arc(Tz.Hh,after)>dp[off]+arc(Un[0]Qd.Hh,after);Z8>p=Z0;Y1=Xh-1;k>=X2;--k Yb Q7=Qt[i*Tn+2*j+d];Hl=d?Tz[--j]:Un[0]Qd[--i];d=Q7;}Ql(s,p);Cm Hf(Zk,X9,Zc Yz,Zc maxRun,Za He,Lp){Yt Unit{Zc Bx,end,By,latest;ll Wa,Z3;};Zg<Unit>Um;Z8>Wi(N);Xb<N;Yb b=Y2 N,a+1+Zt(maxRun));Unit u{a,b,0,N,Up,Uv}Ug h=a;h<b;++h Pa=Z0[h];Wi[v]=Um Yl;u.By=Xk u.By,V4-(h-a));u.latest=Y2 u.latest,Vv-(h-a));}Um.Zm u);a=b;}Ua n=Um Yl;Yz=Y2 Yz,n);Ua masks=1<<(Yz-1),Js=2*Yz,Wt=masks*Js;Vk Xl=-1e100;Z8>needed(n*Yz,0)Ug X0=0;X0<n;++X0)Zb t=0;t<Yz&&X0+t<n;++t){Zh Unit&u=Um[X0+t]Ug h=u.Bx;h<u.end;++h)Zb p:Qg[Z0[h]]Yb idx=Wi[p]Zq idx>=X0&&idx!=X0+t)needed[X0*Yz+t]|=1<<(idx-X0);}}Vk Wk=Qo+s.G);B4>link(n*(4*Yz+1));Xb<n;++a)Zb b=Pc,a-2*Yz);b<Y2 n,a+2*Yz+1);++b Yb x=Z0[Um[a].end-1],y=Z0[Um[b].Bx];link[a*(4*Yz+1)+2*Yz+b-a]=Wk*sv(x,y)Uu(x,y);}B4>dp(Wt,Xl),Yu(Wt);Zg<Zr J5>back((n+1)*Wt);Z8>Yw(masks),advance(1<<Yz)Ug m=1;m<masks;++m)Yw[m]=Yw[m>>1]+(m&1)Ug m=1;m<(1<<Yz);++m)advance[m]=(m&1)?1+advance[m>>1]:0;dp[Yz-1]T6 Ja=0;Ja<n;++Ja Y7(Ja&7)Ln&&Ph)Zd;fill(Yu.Yn,Yu.Qm,Xl)Ug m=0;m<masks;++m Yb X0=Ja-Yw[m]Zq X0<0||X0>=n Xu Jb=m<<B6(n-X0<Yz&&(Jb>>(n-X0))Xu Qq=Um[X0].Bx;ll Ci=L0+Yo[Qq]Ug Qz=Jb;Qz;Qz&=Qz-1){Zh Z4&u=Um[X0+Us(Qz)];Qq+=u.end-u.Bx;Ci+=u.Wa Wp Ju=((1<<Y2 Yz,n-X0))-1)&~Jb Zj;Ju;Ju&=Ju-1 Yb t=Us(Ju),b=X0+t Zq(needed[X0*Yz+t]&~Jb)||Qq<Um[b].By||Qq>Um[b].latest Xu combined=Jb|(1<<t),Q8=advance[combined],dest=(combined>>(Q8+1))*Js+Yz+t-Q8;Za Zz=Xl;Zc Q3 T6 z=0;z<Js;++z Qj Kj=dp[m*Js+z]Zq Kj==Xl Xu a=X0+z-Yz;if(a>=0)Kj+=link[a*(4*Yz+1)+2*Yz+b-a]Zq Kj>Zz){Zz=Kj;Q3=m*Js+z;}Vb Zz==Xl)Zf Zz-=He*Za(Ci*Um[b].Z3)/B;if(Zz>Yu[Lr){Yu[Lr=Zz;back[(Ja+1)*Wt+Lr=Q3;}}}dp.Qi(Yu)Wp z=max_element(dp.Yn,dp.Yn+Js)-dp.Yn Zq dp[z]==Xl)Zd;Z8>p(N)Xd end=N;Zb Ja=n;Ja>0;--Ja Yb X0=Ja-Yw[z/Js],idx=X0+z%Js-Yz;Zh Z4&u=Um[idx];end-=u.end-u.Bx;Bm(Lw+u.Bx,Lw+u.end,p.Yn+end);z=back[Ja*Wt+z];}Ql(s,p);Cm exactBudget(Zk Y7 N>18||H9<=B)Zd;Ua Bt=1<<N;Zg<ll>Ci(Bt,L0),Zz(Bt,B+1);Zg<Zr char>Qt(Bt);Z8>Bw(N,0);Wx)Zb p:Qg[v])Bw[v]|=1<<p;Zz[0]T6 Vt=0;Vt<Bt;++Vt Y7 Vt)Ci[Vt]=Ci[Vt&(Vt-1)]+O[Us(Vt)]Zq Zz[Vt]>B Xu Qq=C9(Vt)Ug X2=(Bt-1)^Vt;X2;X2&=X2-1 Pa=Us(X2)Zq(Bw[v]&~Vt)||Qq<V4||Qq>Vv)Zf ll Xc=Zz[Vt]+Ci[Vt]*Ub+Ji*POUT[v]Xd dest=Vt|(1<<v)Zq Xc<Zz[Lr){Zz[Lr=Xc;Qt[Lr=v;}}Vb Zz.Hh<=B){Z8>p(N)Xd Vt=Bt-1;Y1=H1;k>=0;--k){Hl=Qt[Vt];Vt^=1<<Hl;}s.Wv p);Yj}}Jc smallSearch(Zk,Lp){
Z8>Wf(N),Bw(N);Wx)Vs)Bw[v]|=1<<u;Zr visits=0;Yq stopped=Zp Z4 dfs=[&](Z4&&self,Pb,Zc Vt,ll Ci,ll Xc,Za g,Za e)->Yv{if((++visits&4095)Ln&&Ph)stopped=Km if(stopped||Xc>B)Zd;if(k==N Qj f=logq(g)-Za(Xc)/B-0.002*e;if(f>U5){s.Wv Wf);Yj}Zd;}Wx H8!(Vt&(1<<v))&&Vv<k)Zd;Wx Y7(Vt&(1<<v))||(Bw[v]&~Vt)||V4>k Xu X1=k?Wf[Pl:-1;Wf[k]=v;self(self,k+1,Vt|(1<<v),Ci+Ji,Xc+Ub*Ci+POUT[v]*Ji,g+sv(Pj,e+rv(Pj);}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;Cm exactWindowDP(Zk,Lp Y7 Ph)Zd;Zg<Z8>>C(N+1);Zg<ll>forcedO(N+1,L0)Xd maxC=0;Yk<=Hm){Wx Y7 Vv<k)forcedO[k]+=Ji;Ys V4<k&&Vv>=k)C[k].Kw;}maxC=Xk maxC,Wn C[k]Yl)Zq maxC>20)Zd;}Zg<Z8>>bitOf(N+1,Z8>(N,-1));Yk<=Hm)Ud<Wn C[k]Yl;++b)Ho[C[k][b]]=b;Z4 solveLinear=[&]Cn Wk,Za Z3)->Z8>{Yt St{Zi Vt;X5 X1;Za Kj;Zc Qt;};Zg<Zg<pair<X5,X5>>>K7(N+1);Zg<Zg<St>>lay(2);lay[0].Zm{0u,-1,Bf,-1});V2 HSIZE=1<<20,MAX_ST=24000;Zg<Zu>hkey(HSIZE,Hg);Z8>hval(HSIZE,-1),To;To.reserve(16384);Yk<Hm Y7(k&7)Ln&&Ph)Zd{}Xd Bz=0,Jv=-1;Z8>elig;Wx)if(V4<=k&&Vv>=k){elig.Kw Zq Vv==k Y7 Ho[v]>=0)Bz|=1<<Ho[v];Y0 Jv=v;}}Zc szK=Wn C[k]Yl,nextBit[22];Ud<szK;++b)nextBit[b]=bitOf[W1[C[k][b]];Yt EI{Zc v,ob,nb;Zi preq;};Zg<EI>einf;Zb v:elig){Yq blk=Zp Zi preq=0;Vs Y7 Qk<k Xu bu=Ho[u]Zq bu>=0)preq|=1u<<bu;Y0{blk=Km Xj}Vb!blk)einf.Zm{v,Ho[v],bitOf[W1[v],preq});}Z4&curL=lay[k&1];Z4&Jw=lay[!(k&1)];Jw.clear()Ug Qq:To){hkey[Qq]=Hg;hval[Qq]=-1;}To.clear()Ug si=0;si<Wn curL Yl;++si){Zh St&st=curL[si];Zi missM=Kv Bz&~st.Vt;Zc nMiss=C9(missM)+(Jv>=0?1:0)Zq nMiss>1)Zf ll Ci=forcedO[k];Zi mm=st.Vt,proj=0;Y6 mm Yb b=Us(mm);mm&=mm-1;Ci+=O[C[k][b]]Xd nb=nextBit[b]Zq nb>=0)proj|=1u<<nb;}for(Zh Z4&ei:einf Pa=ei.v;if(ei.ob>=0&&((st.Vt>>ei.ob)&1u)Tv nMiss==1 Y7 Jv>=0 Y7 v!=Jv)Zf}Ys ei.ob<0||!((missM>>ei.ob)&1u))Zf Vb(ei.preq&~st.Vt)!=0)Zf Zi nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Vm lk=st.X1>=0?(Wk*sv(st.Pj Uu(st.Pj):Bf;Za nv=st.Kj+lk-Z3*Za(Ci*Ub+Ji*POUT[v])*Xy;Zu Wh=((Zu)nm<<10)|(Zu)(v+1)Xd h=Jf Wh*0x9e3779b97f4a7c15ULL)>>(64-20));Y6 hkey[h]!=Hg&&hkey[h]!=Wh)h=(h+1)&(HSIZE-1)Zq hkey[h]==Hg){hkey[h]=Wh;hval[h]=Wn Jw Yl;To.Zm h);Jw.Zm{nm,(X5)v,nv,si})Lt{Zc ix=hval[h]Zq nv>Jw[ix].Kj){Jw[ix].Kj=nv;Jw[ix].Qt=si;}}}Vb Jw.Xs)Zd{}Zq Jw Yl>MAX_ST){J4(Jw.Yn,Jw.Yn+MAX_ST,Jw.Qm,[](Zh St&a,Zh St&b){Zd a.Kj>b.Kj;});Jw.U4(MAX_ST);}K7[W1.reserve(Jw Yl)Zj Z4&v:Jw)K7[W1.emplace_back(v.X1,v.Qt);}Z4&fin=lay[N&1]Zq fin.Xs)Zd{}Xd bi T6 i=1;i<Wn fin Yl;++i)if(fin[i].Kj>fin[bi].Kj)bi=i;Z8>ord(N)Xd ci=bi;Y1=N;k>=1;--k){ord[Pl=K7[k][ci].Wu;ci=K7[k][ci].Xw;}Zd ord;}Vm Z3=Uj;Zb it=0;it<5&&Zv<Z2;++it Qj Wk=Qo+(Jj?s.G:Ux.G));Z4 p=solveLinear(Wk,Z3)Zq p.Xs)Xj ll c=Uw Vm prevBest=U5;Ql(s,p)Zq c>B)Z3=Y2 1e6,Z3*2.5+0.5);Ys Z3>Uj)Z3=Xk Uj,0.5*(Uj+Z3));Ys it>=1&&fabs(U5-prevBest)<We)Xj}}Zc main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Vk TL=atof(envs("ROUTE_TL","4.75"));RNG Vd(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);readAll();N Pi;L0=Xt;B=Xt;Qv.U4(N);O.U4(N);L5.U4(N);POUT.U4(N);Be=0;Ve){Qv[i]=readReal();O[i]=Xt;L5[i]=Xt;POUT[i]=Xt;Be+=Qv[i];Cz+=L5[i]*L0+O[i]*POUT[i];}SR.assign(Zx)N*N,0)Py]=Y2 B3,100000u)Py]|=Y2 B3,1000u)<<17;Zc M Pi;Bd.Wy,{});Qg.Wy,{})Ug e=0;e<M;e++Jd Pi-1,v Pi-1;Bd[u].Kw;Qg[v].Zm u);}lo.U4(N);hi.U4(N);Ve){lo[i]Pi-1;hi[i]Pi-1;}U=Be+100.0*(H1);Xy=Uj/Cn)B;Pd;Ve)Cf}Vm maxRowS=0 Kz Qj m=0;Ud<N;b++)m=Xk m,sv(W2);maxRowS+=m;}Ta=Xk Uj,Be+0.7*maxRowS);toll=.15;slotPrices();K4(Uj/Ta);U0;Cr>Q1;Z8>edf=Ku[](Zc,W4 Vw(v);}Hy edf.Xs||!X4(edf)){V0 none(N,0
);edf.clear();edfFrom(none,0,&edf);}Pk"edf",edf}Hy N>1)Pk"sidney",Q0(sidneyOrder(Y2 TL*0.14,Zv+0.55)))}Hy N>1)Pk"nn",Ku[](Zc X1,W4 X1<0?1e-9*Vw(v):wEdge(Pj;})})Vm Qs=Pe(N>1&&N<=600)Pk"cc",Q0(cycleCoverPath(Qs))}Hy N>10)jointSeeds(Q1,Vd,TL*0.13);Zo Jk;Yq have=Zp Za bestSeedF=-Z9;ll Wc=numeric_limits<ll>::Xk)Zj Z4&[name,p]:Q1 Y7!X4(p))Zf ll c=Uw Vm f=scoreF(p);Yq better=!have||(c<=B&&(Wc>B||f>bestSeedF))||(c>B&&Wc>B&&c<Wc)Zq better){Jk.Wv p);have=Km bestSeedF=f;Wc=c;}Vb!have Y7!X4(edf))Zd 1;Jk.Wv edf);}Yp(Jk);Yq exact=N<=10&&smallSearch(Jk,TL*0.8)Zq N>=2&&!exact){exactBudget(Jk);exactWindowDP(Jk,Y2 TL*0.25,Zv+0.45)Hy Jk.Xc>B){Hf(Jk,Vd,7,1,1e10,TL*0.2)Ug Jp=0;Jp<8&&Jk.Xc>B&&Zv<TL*0.18;++Jp)mergeChains(Jk,Vd,0,N,1e6)Ug restart=0;Jk.Xc>B&&Zv<TL*0.96;++restart){Zo Tp=Jk;if(restart%3==1){Zh Z4&p=Q1[Zt(Q1 Yl)].Xw;if(X4(p))Tp.Wv p);}budgetPhase(Tp,Vd,Y2 TL*0.96,Zv+TL*0.065)Hy Tp.Xc<Jk.Xc)Jk=Ls(Tp)Zq Jk.Xc>B)Hf(Jk,Vd,7,1+Zt(5),1e10,TL*0.96);}}Yp(Jk);{Zc mobility=0;U3)mobility+=hi[i]-lo[i]Vm cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;anneal(Jk,Vd,TL*(N<50?.962:cutoff),.7);Jk=Jj?Jk:Ux;if(N>=50&&!Jj Qj tm=Zv Zq Hj)Cs.945,tm+TL*0.05));buildNetEdges()Vm preBF=U5;Ze Band w;w.apply(Jk,Vd,TL*.98)Zq Hj&&U5>preBF+We&&Zv<TL*.990){Jk=Ux;Cs.992,Zv+TL*0.015),Pc,Hj-960));}}}Zo s=Jj?Jk:Ux;polish(s,TL*0.994)Zq!Jj&&Zv<TL){s=Ux;polish(s,TL);}}Qu&out=Jj?Jk.p:Ux.p;string buf Qf){buf+=to_string(out[Bg?H1-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;}
