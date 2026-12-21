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
#define Zo false;
#define Zp State
#define Zq ;if(
#define Zr unsigned
#define Zs shortlist
#define Zt rng.range
#define Zu uint64_t
#define Zv elapsed()
#define Zw pressure
#define Zx (size_t
#define Zy best
#define Zz size_t
#define Z0 range
#define Z1 deadline
#define Z2 price
#define Z3 s.p
#define Z4 auto
#define Z5 [505]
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
#define Yi s.pos
#define Yj offerBest(s);
#define Yk Zb k=0;k
#define Yl .size()
#define Ym begin()
#define Yn s.PO
#define Yo Zb u=0;u<N;
#define Yp bool
#define Yq offerBest
#define Yr Zd true;
#define Ys struct
#define Yt next
#define Yu void
#define Yv count
#define Yw Zh Zk
#define Yx s.PP
#define Yy width
#define Yz while(
#define Y0 else
#define Y1 Zb k
#define Y2 min(
#define Y3 precedenceBlock(s
#define Y4 (Zc a,Zc b)
#define Y5 __builtin_ctzll
#define Y6 recent
#define Y7 ){if(
#define Y8 prefix
#define Y9 Yz IN[IP]>='0'&&IN[IP]<='9'
#define Xa sizeof(Zc)
#define Xb Zb j=0;j
#define Xc Zb a=0;a
#define Xd cost
#define Xe ;Zc
#define Xf weight
#define Xg distance
#define Xh value
#define Xi right
#define Xj max(
#define Xk Yb a=m.a,b=m.b,c
#define Xl break;
#define Xm impossible
#define Xn 524287)
#define Xo diff
#define Xp fraction
#define Xq mainPass
#define Xr empty()
#define Xs readInt()
#define Xt )Zf Zc
#define Xu Z3[k]
#define Xv second
#define Xw m.type
#define Xx [&](Zc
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
#define Va rng.Yt()
#define Vb rng
#define Vc frac
#define Vd iters
#define Ve }if(
#define Vf 131071)
#define Vg scale
#define Vh Ze Za
#define Vi Ze Zc
#define Vj Zh Za
#define Vk Y0 if(
#define Vl Zb v:succ
#define Vm ;Za
#define Vn delta
#define Vo netEdgeTotal
#define Vp &65535
#define Vq applyMove(s,m)
#define Vr Zb u:pred[v]
#define Vs mask
#define Vt >>17)
#define Vu hi[v]
#define Vv smithRatio
#define Vw before
#define Vx Z8<N;i++
#define Vy Yi[v]
#define Vz Zg<char>
#define V0 coalFwd
#define V1 constexpr Zc
#define V2 m.c
#define V3 lo[v]
#define V4 x=Z3[a],y=Z3
#define V5 clamp(
#define V6 m.a
#define V7 Ya v++)if
#define V8 Move
#define V9 Zh Zc
#define Ua PIN[v]
#define Ub deltaF(s,m
#define Uc Zb b=0;b
#define Ud )Zf Za
#define Ue (IN[IP++]-'0')
#define Uf ;Zb
#define Ug s.at
#define Uh dGi;s.Ei+=m.dEi;s.syncGE(
#define Ui 1.0
#define Uj coalBwd
#define Uk units
#define Ul chain
#define Um Za Z2,Za Zw
#define Un Yn[b]-Yn[a]
#define Uo .001+38*Y2.01,Yg)
#define Up __builtin_ctz
#define Uq Z3[i
#define Ur prepareIncoming()
#define Us -0.002*rv
#define Ut Yx[b]-Yx[a]
#define Uu fullCost(p)
#define Uv invT
#define Uw accepted
#define Ux makeCandidates()
#define Uy r.Z0
#define Uz IN[IP]==
#define U0 BEST.p.Xr
#define U1 Z8<N;++i
#define U2 resize
#define U3 BEST_F
#define U4 freeAll
#define U5 multiplier
#define U6 reject
#define U7 prev
#define U8 memory0
#define U9 tokens
#define Wa offset
#define Wb fill_n
#define Wc bestSeedCost
#define Wd u][v]
#define We 1e-12
#define Wf order
#define Wg key
#define Wh carry
#define Wi first
#define Wj slope
#define Wk feasibleSamples
#define Wl Z6 Yp
#define Wm (Zc)
#define Wn i][j]
#define Wo Y1=a;k<b;k++
#define Wp len
#define Wq (~0ULL<<
#define Wr deltaBlock(s,m)
#define Ws bits
#define Wt depth
#define Wu BADN
#define Wv cells
#define Ww init(
#define Wx ;}Zc
#define Wy >>32)
#define Wz Ya++v
#define W0 assign(N
#define W1 Zn::Xg
#define W2 win.X9
#define W3 k+1]
#define W4 a,b)
#define W5 s,m)
#define W6 Zc v){Zd
#define W7 Xd+=m.dC;s.Gi+=m.Uh)
#define W8 rebuild
#define W9 prevDepth
#define Qa costPrice
#define Qb incumbent
#define Qc candidate
#define Qd 1ULL<<
#define Qe .jobs
#define Qf Vb.uni()
#define Qg ;Yk<N;k++
#define Qh pred
#define Qi rank
#define Qj swap
#define Qk ){Za
#define Ql hi[u]
#define Qm considerRoute
#define Qn end()
#define Qo Y6.Yv
#define Qp Ui/Xj Ui,Qsum
#define Qq memcpy
#define Qr pos
#define Qs row
#define Qt coverBound
#define Qu parent
#define Qw Yb u
#define Qx Zh Z7>
#define Qy ;memmove(p
#define Qz v=Y6.Yt[u]
#define Q0 cutoff=Xj 0.,ans.Wg-noise)-center
#define Q1 repairToward
#define Q2 seeds
#define Q3 alpha
#define Q4 prior
#define Q5 feasibleMove
#define Q6 altered
#define Q7 from
#define Q8 short
#define Q9 shift
#define Ja high
#define Jb Mask
#define Jc dueOrder
#define Jd layer
#define Je selected
#define Jf Ze Yp
#define Jg m.dGi
#define Jh Zc((
#define Ji m.dEi
#define Jj m.b
#define Jk O[v]
#define Jl cur
#define Jm >>19)
#define Jn alternatives(s);Ux;initQ(Zs);Ur
#define Jo pass
#define Jp gap
#define Jq edgeScale
#define Jr coin
#define Js span
#define Jt nextMerge
#define Ju job
#define Jv available
#define Jw mustFresh
#define Jx nxtL
#define Jy true;
#define Jz Z3.data()
#define J0 s,Vb,m
#define J1 refreshValues(s);refreshBad(s)
#define J2 x=Z3[p1],y=Z3[p2
#define J3 Yh Xk=m.j,d=V2+1
#define J4 PREFN
#define J5 nth_element
#define J6 netEdgeFreq
#define J7 netStrength
#define J8 Ze Z7
#define J9 Zh Yh
#define Ka Zh{Zd
#define Kb lo[u]
#define Kc u,v)
#define Kd r.Yt()
#define Ke Zj Zz i=0;i
#define Kf ;Zh Zi M=0x1FFFFu;Jg=Jh n1&M)
#define Kg 56&15)<activeP&&na)u=active[(
#define Kh .001
#define Ki val
#define Kj m.dC
#define Kk Yi[u]
#define Kl y==x||y==x+1)Yc
#define Km Y4{Zd(a<0||b<0)
#define Kn changed
#define Ko .000002
#define Kp ranking
#define Kq choices
#define Kr )Zq
#define Ks scheduleBy(
#define Kt ++Yb
#define Ku (Zi)
#define Kv Zm v)
#define Kw .002*rv
#define Kx Zk,Zn&w
#define Ky ;Xc<N;a++
#define Kz flow
#define K0 remCount
#define K1 lambda
#define K2 extra
#define K3 precedenceSwap
#define K4 edgePrices
#define K5 BEST
#define K6 credit
#define K7 gain
#define K8 trace
#define K9 unit
#define Ha generation
#define Hb minbin
#define Hc improved
#define Hd costWeight
#define He frontierSearch
#define Hf back()
#define Hg template<class
#define Hh net.n
#define Hi Xq&&Zs
#define Hj p[k]
#define Hk N;++k
#define Hl crossed[u]
#define Hm bitOf[k]
#define Hn pair<Zc,Zc
#define Ho temp+(b-a)
#define Hp Yb p1=V6,p2=V2
#define Hq V8 m Zq!propose(J0)Ud d=Ub
#define Hr Za)Gi*0.001;E=(Za)Ei*0.001
#define Hs ;Ji=Jh n1 Vt+(n2 Vt+(n3 Vt
#define Ht Ji+=Jh t Vt+(z Vt)-Jh l Vt
#define Hu Wh>=0?Wh:coins[Va&4095]/Uv
#define Hv win
#define Hw >>16
#define Hx N-1
#define Hy ;}Y0
#define Hz [i])
#define H0 (branch?Xv:Zy)
#define H1 k,owner=j,id0=i,rest=tail
#define H2 seen
#define H3 Zc(PIN Hz,X5(lo Hz,X5(hi Hz
#define H4 soft
#define H5 )if(
#define H6 ){Z4
#define H7 s.Xd
#define H8 ]Zq v<0)Yc
#define H9 Yw,RNG&r,V8&m
#define La v=0;Y9)v=v*10
#define Lb ;Zi e=Zl[x][y]
#define Lc J9 Xk=V2,lenA=b-a,lenB=c
#define Ld j Kt w=Xj 0,Xj LOK[j]-sh
#define Le ANC_W
#define Lf indeg
#define Lg place
#define Lh fresh
#define Li merit
#define Lj extension
#define Lk chainStep
#define Ll ==0
#define Lm Z6 Za
#define Ln Za Z1
#define Lo Yc Zc
#define Lp dest]
#define Lq std::move
#define Lr refresh(s
#define Ls Z3.Ym
#define Lt Z2,Zw
#define Lu tableQ[u]
#define Lv Xx i,Zc j
#define Lw -Jh o1 Vt+(o2 Vt+(o3 Vt
#define Lx Zq t>Z1)Xl Za Vc=(t-Xz)
#define Ly fullGEi(Z3,s.Gi,s.Ei);s
#define Lz ANC_BS
#define L1 DESC_BS
#define L2 placed
#define L3 listSchedule
#define L4 QG_EST
#define L5 feasibleSwap
#define L6 bid
#define L7 gammaX
#define L8 old
#define L9 update
#define Ta reverse
#define Tb origin
#define Tc scal
#define Td retried
#define Te stop
#define Tf target
#define Tg closeWindows
#define Th reflect
#define Ti stride
#define Tj touched
#define Tk attempt
#define Tl logq(G
#define Tm 0;Za
#define Tn V2+1
#define To tax[Wd
#define Tp minv[j]
#define Tq )Zf if(
#define Tr invQ[v]
#define Ts V6=a;Jj
#define Tt Ul[1]Qe
#define Tu V7(rem[v]
#define Tv w[Zx)a*n+nxt
#define Tw Jj-V6,y=Tn-Jj,t Z5 Zq x
#define Tx ;mx=Xj mx,w);sum+=w*Xf
#define Ty rev
#define Tz syncGE(
#define T1 -Yn
#define T2 i+1
#define T3 =0;Zb
#define T4 BADA[Uy(Wu)]
#define T5 p+x,Xa*y)
#define T6 s.W8(V6,V2);
#define T7 SR[Zx)a*N+b]
#define T8 Hx;i>=0;i--Qw=topo[i]
#define T9 Jg+=Jh t&Vf+(z&Vf)-Jh
#define Ba U64 Ws=(~b.a)&Wq u)Zq
#define Bb PIN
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
#define Bt ratio
#define Bu __builtin_popcountll
#define Bv need
#define Bw begin
#define Bx earliest
#define By mustBitMask
#define Bz -Yx
#define B1 Z5 Z5
#define B2 readMilli()
#define B3 Zg<Za
#define B4 0;Zc
#define B5 0;if
#define B6 indexRows()
#define B7 Yw,X8
#define B8 BESTV[a]
#define B9 Ju[j]
#define Ca sv(W4*Yg
#define Cb Zl[a][b]
#define Cc (e&Xn*Kh*Yg
#define Cd w=0;w<W;w++
#define Ce data0[i]={Zc(O Hz,H3
#define Cf Ke<q Yl;i++)for(Z4&e
#define Cg t,Xa*x)Hy{Qq(t,T5 Qy
#define Ch if(u<64){Ba Ws){e=Y5
#define Ci ctx
#define Cj add
#define Ck res
#define Cl ans
#define Cm }Yd
#define Cn (Za
#define Co skipWs()
#define Cp &&Qo>=4
#define Cq (Vd&8191)Ll
#define Cr Zg<pair<string,Z7>>
#define Cs net.solve(Jl,Y2 TL*
#define Ct ++Jo){U1 Qk Zy=-1e6
#define Cu e.cap>We&&lvl[e.to]
#define Cv Ch(Ws);b.a&=Wq e)Hy
#define Cw Jh o1&M)+(o2&M)+(o3
#define Cx Yc Xw=2;Ts=b;V2=d-1
#define Cy ;T9 l&Vf+(h&Vf);Ht+
#define Cz Ld,HIK[j]+sh))Tx[j]
#define C0 anchorCost
#define C1 loss
#define C2 PREF
#define C3 pool
#define C4 seed
#define C5 bias
#define C6 estimateT0
#define C7 backup
#define C8 center
#define C9 counts
#define Pa __builtin_popcount
#define Pb Yb v
#define Pc Zc k
#define Pd ;Ve
#define Pe Xj 0
#define Pf propagateWindows()
#define Pg };Ys
#define Ph 1;if
#define Pi w.Y8
#define Pj Zv>=Z1
#define Pk =Wm Xs
#define Pl X1,v)
#define Pm Q2.Zm{
#define Pn k-1]
#define Po t-1]
#define Pp Uq-1]
#define Pq N,-1)
#define Pr w.Vn(s
#define Ps (k<64?a:b)
#define Pt ready.push({Vu,v})
#define Pu *Xy,-0.5*Vg,2.0*Vg
#define Pv Uf X3=0;X3<2;X3 Kt
#define Pw Y7!(k&3)&&Zv>Te)Xl
#define Px p=Jz+V6,x=Tw<y){Qq
#define Py [i]-Ck[j]:Xf[Wn-L6
#define Pz ;Zi l=sr(x,v),h=sr
#define P0 ,z=sr(y,v)Cy(h Vt)
#define P1 Ke<Zx)N*N;i++)SR[i
Ys RNG{Zu s;explicit RNG(Zu x):s(x?x:88172645463325252ULL){}Zu Yt(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Za uni(){Zd(Yt()>>11)*(Ui/9007199254740992.0)Wx Z0(Zc n){Zd Wm(((Yt()Wy*(Zu)Ku n)Wy;}};Ze Zh char*envs(Zh char*k,Zh char*d){Zh char*v=getenv(k);Zd v?v:d;}Ze Vz IN;Ze Zz IP=0;Yd readAll(){IN.U2(1<<22);Zz Wp=0 Zj;;Y7 Wp==IN Yl)IN.U2(IN Yl*2);Zz r=fread(IN.data()+Wp,1,IN Yl-Wp,stdin)Zq r==0)Xl Wp+=r;}IN.U2(Wp);IN.Zm 0);Cm Co{Yz IN[IP]&&(Uz' '||Uz'\n'||Uz'\r'||Uz'\t'||Uz'\v'||Uz'\f'))IP++;}Ze ll Xs{Co;ll La+Ue;Zd v;}Ze Zi B2{Co;Zi La+Ku Ue;v*=1000;if(Uz'.'){IP++;Zi Vg=100;Y9){v+=Vg*Ku Ue;Vg/=10;}}Zd v;}Vh readReal(){Co Vm La+Ue Zq Uz'.'){IP++Vm f=0.1;Y9){v+=Ue*f;f*=0.1;}}Zd v;}Vi N;Ze ll L0,B;Ze B3>Qv;Ze Zg<ll>O,Bb,POUT;Ze Zg<Zi>SR;Ze Zg<Z7>>Bc,Qh;J8>lo,hi;Vh Bd,U;Z6 Zi sr Km?0u:T7;}Lm sv Km?Be:Cn)(T7&0x1FFFFu)*0.001;}Lm rv Km?Be:Cn)(T7 Vt*0.001;}Lm logq(Za G){Zd U==0?Be:log(Xj Bd+G,We));}Vh Xy=Ui;Lm dlogqFast(Za G,Za invQG,Za dG Y7 U==0)Zd Be;if(invQG>Ui||Bd+G+dG<Ui)Zd Tl+dG)-Tl)Vm x=dG*invQG;if(x>=0.05||x<=-0.05)Zd Tl+dG)-Tl);Zd x*(Ui-x*(0.5-x*(Ui/3.0-x*0.25)));}Lm fastAccept(Za z Qk zc=z>-20.0?z:-20.0;zc=zc<Be?zc:Be;int32_t Ws=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Qq(&r,&Ws,sizeof r)Vm v=z>-20.0?Cn)r:Be;Zd z>=Be?Ui:v;}Jf Bf;Ze ll C0;Ze ll fullCost(Qx&p){ll Ci=0,c=C0;Zb a:p){c+=Bb[a]*Ci;Ci+=O[a];}Zd c;Cm fullGEi(Qx&p,ll&Gi,ll&Ei){Gi=Ei=0;Yk+1<N;k++){Zi v=SR[Zx)Hj*N+p[W3];Gi+=v&0x1FFFFu;Ei+=v>>17;}Cm fullGE(Qx&p,Za&G,Za&E){ll Gi,Ei;fullGEi(p,Gi,Ei);G=(Hr;}Vh scoreF(Qx&p Qk G,E;fullGE(p,G,E);Zd Tl)-Cn)Uu/Cn)B-0.002*E;}Jf X4(Qx&p Y7(Zc)p Yl!=N)Yc Z7>Qr(Pq Qg Y7 Hj<0||Hj>=N||Qr[Hj]!=-1)Yc Qr[Hj]=k;}Ye{if(Qr[u]<Kb||Qr[u]>Ql)Yc Vl[u]H5 Qr[u]>=Qr[v])Yc}Yr}Ys Data{Zc o,p;X5 e,l;};Ze Data data0 Z5;J8>topo;Vi Le=0;Ze Zg<Zu>Lz,L1;Wl isAnc Y4{Zd(Lz[Zx)a*Le+(b>>6)]>>(b&63))&1ULL;}Wl hasInter Y4{Zh Zu*da=&L1[Zx)a*Le],*ab=&Lz[Zx)b*Le]Uf w=0;w<Le;++w)if(da[w]&ab[w])Yr Yc}Wl Bg Y4{Zd a!=b&&!isAnc(W4&&Xj lo[a]+1,lo[b])<=Y2 hi[a]+1,hi[b])&&!hasInter(W4;Cm Pf{Z7>Lf(N,0);Ye Vl[u])Lf[v]++;topo.clear();Z7>st;Ye if(!Lf[u])st.Zm u);Yz!st.Xr Qw=st.Hf;st.pop_back();topo.Zm u);Vl[u]H5--Lf[v]Ll)st.Kv Wx W=(N+63)/64;Le=W;Zg<Zu>desc(Zx)N*W,0),anc(Zx)N*W,0)Uf i=T8;Vl[u]){desc[Zx)u*W+v/64]|=Qd(v%64)Uf Cd)desc[Zx)u*W+w]|=desc[Zx)v*W+w];}}Vx Pb=topo[i];Vr){anc[Zx)v*W+u/64]|=Qd(u%64)Uf Cd)anc[Zx)v*W+w]|=anc[Zx)u*W+w];}}Lz=anc;L1=desc;Z4 members=[&](Zh Zg<Zu>&bs,Zc u){Z7>out;Zb Cd){Zu x=bs[Zx)u*W+w];Yz x Yb b=Y5(x);out.Zm w*64+b);x&=x-1;}}Zd out;}Uf round=0;round<4;round++){Yp Kn=Zo Zb i=T8;Z7>d=members(desc,u)Zq d.Xr)Zf Z7>hs;Zb v:d)hs.Zm Vu);sort(hs.Ym,hs.Qn)Xe Zy=Ql Zj Zz k=0;k<hs Yl;k++)Zy=Y2 Zy,hs[k]-Wm(k+1)Kr Zy<Ql){Ql=Zy;Kn=Jy}}Vx Pb=topo[i];Z7>a=members(anc,v)Zq a.Xr)Zf Z7>ls;Zb u:a)ls.Zm Kb);sort(ls.rbegin(),ls.rend())Xe Zy=V3 Zj Zz k=0;k<ls Yl;k++)Zy=Xj Zy,ls[k]+Wm(k+1)Kr Zy>V3){V3=Zy;Kn=Jy}Ve!Kn)Xl}}Jf edfFrom(Zh Vz&L2,Zc Xz,Z7>*out=nullptr){Z7>Lf(N,0);Ye if(!L2[u])Vl[u])Lf[v]++;Zg<Z7>>bucket(N+1);priority_queue<Hn>,Zg<Hn>>,greater<Hn>>>ready;Z4 release=Xx v,Pc Y7 V3<=k)Pt;Y0 bucket[V3].Kv;};Ye if(!L2[u]&&Lf[u]Ll)release(u,Xz);Y1=Xz;k<N;k++){Zb v:bucket[k])Pt;bucket[k].clear(Kr ready.Xr)Yc Z4[h,v]=ready.top();ready.pop(Kr h<k)Yc if(out)out->Kv Uf w:Bc[v]H5--Lf[w]Ll)release(w,k+1);}Yr}Hg Priority,class OnPick>J8>L3(Priority Bh,OnPick onPick){Z7>Bi(N),due(N),Wf;Vz L2(N);Wz){Bi[v]=Qh[v]Yl;++due[Vu];}Yk<Hk Yb Yv=0,cut=k Zj;cut<N;++cut){Yv+=due[cut]Zq Yv>=cut
-k+1)Xl}Zc Zy=-1,X1=k?Wf.Hf:-1;Za Xh=-Z9;Wz Y7 L2[v]||Bi[v]||V3>k||Vu>cut||Vu<k Ud x=Bh(Pl Zq x>Xh){Zy=v;Xh=x;}Ve Zy<0)Zd{};Wf.Zm Zy);L2[Zy]=1;--due[hi[Zy]];Vl[Zy])--Bi[v];onPick(Zy);}Zd Wf;}J8>Ks Zh function<Za(Zc,Zc)>&Bh){Zd L3(Bh,[]Wm{});}J8>Q1(Qx&desired){Z7>Qi(N)Qg)Qi[desired[k]]=k;Zd Ks Xx,W6-Cn)Qi[v];});}Vh L4=Ui;Lm wEdge Y4{Zd sv(W4-0.002*L4*rv(W4;}Vh Vv(W6 Jk==0?1e18:Cn)Ua/Cn)Jk;}Ys Dinic{Ys E{Zc to;Za cap;Zc Ty;};Zg<Zg<E>>g;Z7>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Yu Cj(Zc a,Zc b,Za c){g[a].Zm{b,c,Wm g[b]Yl});g[b].Zm{a,0,Wm g[a]Yl-1});}Yp bfs(Zc s,Zc t){fill(lvl.Ym,lvl.Qn,-1);lvl[s]=0;Z7>q{s}Cf:g[q[i]]H5 Cu<0){lvl[e.to]=lvl[q[i]]+1;q.Zm e.to);}Zd lvl[t]>=0;}Za dfs(Zc v,Zc t,Za f Y7 v==t)Zd f;Zb&i=it[v];i<Wm g[v]Yl;i++){E&e=g[v][i]Zq Cu==lvl[v]+1 Qk d=dfs(e.to,t,Y2 f,e.cap)Kr d>We){e.cap-=d;g[e.to][e.Ty].cap+=d;Zd d;}}}Zd 0;}Za Kz(Zc s,Zc t Qk f=0;Yz bfs(s,t)){fill(it.Ym,it.Qn,0);Yz Za d=dfs(s,t,1e300))f+=d;}Zd f;}Vz sourceSide(Zc s){Vz H2(g Yl,0);Z7>q{s};H2[s]=1 Cf:g[q[i]]H5 e.cap>We&&!H2[e.to]){H2[e.to]=1;q.Zm e.to);}Zd H2;}};J8>Bj(Zh Vz&inSet){Z7>X2(N,0);V7(inSet[v])Vr)if(inSet[u])X2[v]++;priority_queue<pair<Za,Zc>>pq;V7(inSet[v]&&!X2[v])pq.push({Vv(v),-v});Z7>out;Yz!pq.Xr Pb=-pq.top().Xv;pq.pop();out.Kv Uf w:Bc[v]H5 inSet[w]&&--X2[w]Ll)pq.push({Vv(w),-w});}Zd out;}J8>sidneyOrder(Ln){Vz rem(N,1)Xe K0=N;Z7>out;Yz K0>0&&Zv<Z1){Z7>avail;Tu){Yp ok=Jy Vr)if(rem[u]){ok=Zo Xl}if(ok)avail.Kv Wx zero=-1;Zb v:avail)if(Jk==0){zero=v;Xl}if(zero>=0){out.Zm zero);rem[zero]=0;K0--;Zf}Zc bestV=avail[0]Uf v:avail)if(Vv(v)>Vv(bestV))bestV=v;Vz A(N,0);A[bestV]=1;Za K1=Vv(bestV),Vg=1;Tu)Vg+=Ua+K1*Jk Uf iter=0;iter<40;iter Kt s=N,t=N+1;Dinic d(N+2)Vm Qr=0;Tu Qk w=Ua-K1*Jk Zq w>0){d.Cj(s,v,w);Qr+=w;}Vk w<0)d.Cj(v,t,-w);Vr)if(rem[u])d.Cj(v,u,1e300);}Za f=d.Kz(s,t)Zq Qr-f<=1e-9*Vg)Xl Vz X3=d.sourceSide(s),C(N,0)Vm sp=0,so=B4 cnt=0;Tu&&X3[v]){C[v]=1;sp+=Ua;so+=Jk;cnt++Pd!cnt||so<=0)Xl Za nl=sp/so;if(nl<=K1*(1+We))Xl K1=nl;A=C;}Z7>part=Bj(A)Uf v:part){out.Kv;rem[v]=0;K0--;}Ve K0>0)Zb v:Bj(rem))out.Kv;Zd out;Cm jointSeeds(Cr>&Q2,X8,Ln){Zg<ll>K2(N*N),initial(N);Yo++u)Wz){ll inversion=Xj 0LL,Jk*Bb[u]-O[u]*Ua);K2[u*N+v]=inversion;initial[v]+=inversion;}Vj prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zj Za Z2:prices Y7 Zv>Z1)Xl Z4 C1=initial;Z4 Xh=Xx X1,W6 wEdge(Pl/L4-Z2*Za(C1[v])/B+0.04*Qf/N;};Z4 picked=Xx u){Wz)C1[v]-=K2[u*N+v];};Z4 Wf=L3(Xh,picked)Zq X4(Wf))Pm"joint",Lq(Wf)});}}J8>assignment(Zh B3>&w,Zc n,Za sign){Vj INF=Z9;B3>u(n+1,0),v(n+1,0),minv(n+1);Z7>p(n+1,0),way(n+1,0);Vz used(n+1)Uf i=1;i<=n;i++){p[0]=i;Zc j0=0;fill(minv.Ym,minv.Qn,INF);fill(used.Ym,used.Qn,0);do{used[j0]=1;Zc i0=p[j0],j1=Tm Vn=INF;Vj*Qs=&w[Zx)(i0-1)*n]Uf j=1;j<=n;j++H5!used[j]Qk Jl=sign*Qs[j-1]-u[i0]-v[j]Zq Jl<Tp){Tp=Jl;way[j]=j0;Ve Tp<Vn){Vn=Tp;j1=j;}}Xb<=n;j++H5 used[j]){u[p[j]]+=Vn;v[j]-=Vn Hy Tp-=Vn;j0=j1;}Yz p[j0]!=0);do{Zc j1=way[j0];p[j0]=p[j1];j0=j1;}Yz j0);}Zd p;}J8>cycleCoverPath(Za&Qt Yb n=N+1;Vj FORBID=-1e7;B3>w(Zx)n*n,FORBID)Ky)Uc<N;b++Y7!Bg(W4)Zf w[Zx)a*n+b]=wEdge(W4;}Ya v++Y7 V3==0)w[Zx)N*n+v]=B5(Vu==Hx)w[Zx)v*n+N]=0;}Z4 p=assignment(w,n,-1);Z7>nxt(n)Uf j=1;j<=n;j++)nxt[p[j]-1]=j-1;Qt=0;Xc<n;a++)Qt+=Tv[a]];Z7>cyc(n,-1);Z4 label=[&](){fill(cyc.Ym,cyc.Qn,-1)Xe c T3 s=0;s<n;s++H5 cyc[s]<0 Yb x=s;Yz cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;}Zd c;}Xe ncyc=label();Yz ncyc>1 Qk Zy=-Z9;Zc ba=-1,bb=-1;Xc<n;a++Qk wa=Tv[a]]Uf b=a+1;b<n;b++H5 cyc[a]!=cyc[b]Qk g=Tv[b]]+w
[Zx)b*n+nxt[a]]-wa-w[Zx)b*n+nxt[b]]Zq g>Zy){Zy=g;ba=a;bb=b;}}}Qj(nxt[ba],nxt[bb]);ncyc=label();}Z7>path;Zb x=nxt[N];x!=N;x=nxt[x])path.Zm x);Zd path;}Ys Zp{Z7>p,Qr;Zg<ll>PO,PP;ll Xd=0,Gi=0,Ei=Tm G=0,E=0,invQG=Ui;Yu Tz){G=(Hr;invQG=(Bd+G>=Ui)?(Ui/(Bd+G)):2.0;}Yu Ww Qx&perm){p=perm;Qr.W0,0);PO.W0+1,0);PP.W0+1,0);W8(0,Hx);Xd=Uu;fullGEi(p,Gi,Ei);Tz);}Yu W8(Zc a,Zc c){Y1=a;k<=c;k++){Qr[Hj]=k;PO[W3=PO[k]+O[Hj];PP[W3=PP[k]+Bb[Hj];}}Za F()Ka Tl)-Cn)Xd*Xy-0.002*E Wx at(Pc)Ka(k<0||k>=N)?-1:Hj;}Pg V8{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z6 Yu deltaBlock(Yw,V8&m Xk=V2;Zc pa=Ug(a-1),x1=Z3[a],xb=Z3[b-1],y1=Z3[b],yc=Z3[c],nc=Ug(c+1);Zi o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Kf+(n2&M)+(n3&M))-Cw&M))Hs)Lw);ll OA=Un,PA=Ut,OB=Yn[c+1]T1[b],PB=Yx[c+1]Bz[b];Kj=OB*PA-OA*PB;}Wl precedenceBlock(Lc-b+Ph(lenA<=lenB){Wo)Zb y:Bc[Xu]Yb q=Yi[y]Zq q>=b&&q<=c)Yc}}Y0{Y1=b;k<=c;k++)Zb x:Qh[Xu]Yb q=Yi[x]Zq q>=a&&q<b)Yc}}Yr}Wl feasibleBlock(Lc-b+1;Wo)if(k+lenB>hi[Xu])Yc Y1=b;k<=c;k++H5 k-lenA<lo[Xu])Yc Zd Y3,m);}Z6 Yu applyBlock(Yh Yb*Px(t,p,Xa*x)Qy,T5;Qq(p+y,Cg+y,p,Xa*x);Qq(p,t,Xa*y);}T6}Z6 Yu deltaSwap(Yw,V8&m Hp;Zc J2],a=Ug(p1-1),b=Z3[p1+1],c=Z3[p2-1],d=Ug(p2+1);Zi o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Kf+(n2&M)+(n3&M)+(n4&M))-Cw&M)+(o4&M))Hs+(n4 Vt)Lw+(o4 Vt);ll OM=Yn[p2]T1[p1+1],PM=Yx[p2]Bz[p1+1];Kj=(O[y]-O[x])*PM+O[y]*Bb[x]+OM*Bb[x]-O[x]*Bb[y]-OM*Bb[y];}Wl K3(J9 Hp,J2]Uf z:Bc[x]Yb q=Yi[z]Zq q>p1&&q<=p2)Yc}Zb z:Qh[y]Yb q=Yi[z]Zq q>=p1&&q<p2)Yc}Yr}Wl L5(J9 Hp,J2]Zq hi[x]<p2||lo[y]>p1)Yc Zd K3(W5;}Z6 Yu applySwap(Yh){Qj(Z3[V6],Z3[V2]);T6}Z6 Zc pickDist(X8 Y7 N<=1)Zd 1;Zu r=Va;Zi hi32=Ku(r Wy,lo32=Ku r;Zc lim=(lo32<3435973837u)?Y2 Hx,12):(Hx);Zd 1+Wm(((Zu)hi32*Ku lim)Wy;}Ze Zg<Z7>>X6;J8>C2,J4;Vh Ck Z5,L6 Z5,Xf B1,Q3,bPrice,L7;Vi Wt;Vh tax B1,toll;Ze ll prof B1;Vi lowP Z5,highP Z5;Yd slotPrices(){Yf Yb l=0,n=0;ll a Z5;V7(u!=v Y7 isAnc(Kc||Vu<=Kb)++l;Vk!isAnc(v,u)&&V3<Ql)a[n++]=Jk*Bb[u]-O[u]*Ua;}sort(a,a+n);ll*p=prof[u];p[l]=0;Yk<n;++k)p[l+W3=p[l+k]+a[k]Xe x=lowP[u]=Xj l,Kb),y=highP[u]=Y2 l+n,Ql);ll Bk=*min_element(p+x,p+y+1);Y1=x;k<=y;k++)Hj-=Bk;}Ye Ya v Kt l=Xj lowP[u],lowP[v]-1),r=Y2 highP[u],highP[v]-1)Zq l>r){To=1e5;Zf}Z4 f=Xx k){Zd prof[u][k]+prof[v][W3;};Yz l<r Yb m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Y0 r=m;}To=Xy*f(l);}Cm K4(Za t){Q3=.72;bPrice=.55;L7=.48;Wt=4;Yo++u)Wz)Xf[Wd=Bg(Kc?sv(Kc*t-Kw(Kc-toll*To:-1e9;Zb Jo=0;Jo<Wt;Ct,Xv=Zy;Xb<N;++j Qk q=Jo%2?Xf[j]Py[j]Zq q>Zy)Xv=Zy,Zy=q;Vk q>Xv)Xv=q;Ve Xv<-10)Xv=Zy<-10?0:Zy;Za&x=Jo%2?L6[i]:Ck[i];x=.55*x+.45*(bPrice*Xv+(1-bPrice)*Zy);}}Cm alternatives(Yw){Zb Jo=0;Jo<2;Ct;Xb<N;++j Y7 Yi[Jo%2?i:j]==1+Yi[Jo%2?j:i]Ud q=Jo%2?Xf[j]Py[j];Zy=Xj q,Zy)Pd Zy<-10 Ud&x=Jo%2?L6[i]:Ck[i];x=(x+Zy)*.5;}}Cm Ux{X6.W0,{});Xc<N;++a H6&Qs=X6[a];Uc<N;++b)if(Bg(W4)Qs.Zm b)Xe Yv=Y2 24,Zc(Qs Yl));partial_sort(Qs.Ym,Qs.Ym+Yv,Qs.Qn,Xx x,Zc y){Zd Xf[a][x]-Q3*L6[x]>Xf[a][y]-Q3*L6[y];});Qs.U2(Yv);}C2.assign(Zx)N*24,0);J4.W0,0);Xc<N;++a){J4[a]=Wm X6[a]Yl;Bl(X6[a].Ym,X6[a].Qn,C2.Ym+Zx)a*24);}}Ys LinkHistory{Zc Yt Z5[16];Zr char C3 Z5[16][16],options Z5[16];Yu B6{Vx)Xb<Yv;j Kt n=0;Yk<Yv;k++H5 Yt[i][k]>=0&&Yt[i][k]!=Yt[Wn)C3[Wn[n++]=k;options[Wn=n;}}Zc alternative(Zc i,Zc j,Zr C4 Yb n=options[Wn;Zd n?C3[Wn[(C4*n)>>8]:j Wx Yv=0,slot=0;Yu save(Yw){U1)Yt[Uq]][slot]=Ug(T2);slot=(slot+1)&15;Yv=Y2 Yv+1,16);B6;}};Ze LinkHistory Y6;Vi V0 Z5,Uj Z5;Vi Bm Z5,active Z5,na;Vi rare,activeP
;Vh conf,Q4;Yd updateCoalitions(B7 Y7 N<4)Zd;Vh ev Z5,tmp Z5;Z8+1<N;++i Yb a=Uq],b=Uq+1];ev[i]=Ca Us(W4 Xe freq=0;Xb<Qo;j++)freq+=Y6.Yt[a][j]==b;Bm[a]=freq;ev[i]+=conf*(Kh+40*Yg)*freq/16.;tmp[i]=ev[i];}na=0;Bm[Z3.Hf]=0;Xb<N;j++H5 Bm[j]<rare)active[na++]=j;Zc qidx=((Hx)*58)/100;J5(tmp,tmp+qidx,tmp+(Hx))Vm thr=tmp[qidx]Xe Xz=0;U1 Y7 T2==N||ev[i]<thr||i-Xz+1>=16||!Zt(16)){Y1=Xz;k<=i;++k){V0[Xu]=i-k+1;Uj[Xu]=k-Xz+1;}Xz=T2;}}}Vi BADA Z5,Wu=0;Vh BESTV Z5;Yd refreshBad(Yw){Ze pair<Za,Zc>Wg Z5;Zc n=0;Yk+1<Hk Yb a=Xu,b=Z3[W3 Vm v=Ca Us(W4;Wg[n++]={v-Xj v,B8)-L7*L6[b],a};}Wu=Xj 1,Y2 n,N/10));J5(Wg,Wg+Wu-1,Wg+n);Z8<Wu;++i)BADA[i]=Wg[i].Xv;}Jf propose(B7,V8&m,Zr Zs=0){Zu r0=Va;Zi b0=Ku(r0 Wy,b1=Ku r0;if(N>=5&&b0<(Zs?3650722201u:2018634629u)Yb x=Wm(((Zu)b1*Ku N)Wy,y;{V9 xb=Yi[BADA[((b1 Hw)*Ku Wu)Hw]],msk=-Wm((Wu!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}V9 px=Z3[x];Zh Zi cs=Y2 Zs?Zs:24u,Ku J4[px]);Zu r1=Va Xe prefDir=B5(Zs Cp&&(r1 Wy<1073741824u Pb=Y6.Yt[px][Zt(Qo)H8 y=Vy;}Vk!cs||Ku(r1 Wy<687194767u)y=Wm(((Zu)Ku r1*Ku N)Wy;Y0{Zi k1=1u+Ku(((Zu)Ku r1*cs)Wy Xe entry=C2[Zx)px*24+Zt(Wm k1)];y=Yi[entry&0xFFFF];prefDir=entry Hw;Ve Kl Zu r2=Va Xe glim=(Zs||Ku(r2 Wy<2576980378u)?Y2 6,N):N;Zc Jp=1+Wm(((Zu)Ku r2*Ku glim)Wy;Zh Yp lt=x<y;Yp sd=(r2&1ULL)!=B5(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zq Zs&&((r2>>42)&7ULL)<3ULL Yb clen=sd?V0[Z3[y]]:Uj[px];Jp=clen Wx a1=sd?x+1:Pe,x-Jp+1),b1p=sd?y:x+1,c1=sd?Y2 Hx,y+Jp-1):y-1;Zc b2=sd?Y2 x,y+Jp):Xj y+1,x-Jp+1);Xw=0;V6=lt?a1:y;Jj=lt?b1p:b2;V2=lt?c1:x;Wr;Yr}if(N>=3&&b1<1073741824u Yb p1=Zt(N),d=1+pickDist(Vb),p2=p1+d;if(p2>=N)Yc Xw=1;V6=p1;V2=p2;Jj=-1;deltaSwap(W5;Yr}Zi rl=Ku(Va Wy Xe Wp=1+(rl>=2362232013u)+(rl>=3435973837u)Zq rl>=3951369912u)Wp=4+Zt(5)Xe d=pickDist(Vb),i=Zt(N);Zh Yp fw=(Va&1ULL)!=0;Xw=0;V6=fw?i:i-d;Jj=fw?i+Wp:i;V2=fw?i+Wp+d-1:i+Wp-Ph(V6<0||Jj<=V6||V2<Jj||V2>=N)Yc Wr;Yr}Wl four(B7,V8&m,Zc Yy,Zc C5){Zu r=Va Xe x=Zt(N),y Zq(r&7)<2&&Wu)x=Yi[BADA[Zt(Wu)]]Xe u=Z3[x]Zq(r&24)&&J4[u])y=Yi[C2[24*u+Zt(1+Zt(Y2 12,J4[u])))]Vp];Vk(r&32)Cp Yb Qz[Zt(Qo)H8 y=Vy Hy y=Zt(N)Zq Kl Zc a=Y2 x+1,y),c=Xj x+1,y)Xe p=1+Zt(Yy),q=1+Zt(Yy)Zq(r&192)Ll)p=V0[Z3[y]],q=Uj[u]Zq((r>>12)&15)<(Zr)C5)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q Hy b=a+p,d=c+q;if(a<0||b>=c||d>N)Cx;m.j=c;Z4 cross=Lv Yb x=Ug(i-1),y=Ug(j-1),v=Ug(i),w=Ug(j)Pz(y,w),t=sr(x,w)P0;};cross(a,c);cross(b,d);Kj=(Yn[d]T1[b])*(Yx[c]Bz[a])-(Yx[d]Bz[b])*(Yn[c]T1[a]);Yr}Wl fourPrec(Zh J3;Wo)Vl[Xu]H5 Vy>=b&&Vy<d)Yc Y1=c;k<d;k++)Zb v:Qh[Xu]H5 Vy>=b&&Vy<c)Yc Yr}Wl fourFeas(Zh J3;Wo)if(k+d-b>hi[Xu])Yc Y1=c;k<d;k++H5 k+a-c<lo[Xu])Lo step=d-c-(b-a)Zq step)Y1=b;k<c;k++H5 k+step<lo[Xu]||k+step>hi[Xu])Yc Zd fourPrec(W5;Cm fourApply(J3;Zc temp Z5;Z4 p=Jz;Bl(p+a,p+b,temp);Bl(p+c,p+d,Ho)Qy+a+(d-c),p+b,(c-b)*Xa);Bl(temp,Ho,p+d-(b-a));Bl(Ho,Ho+(d-c),p+a);s.W8(a,d-1);}Wl Q5(J9){Zd Xw==2?fourFeas(W5:Xw==0?feasibleBlock(W5:L5(W5;}Z6 Yu applyMove(Yh Y7 Xw==2)fourApply(W5;Vk Xw==0)applyBlock(W5;Y0 applySwap(W5;s.W7;}Lm deltaF(J9,Zc phase,Za Z2=Ui Y7 phase==0)Zd-Cn)Kj*Xy;Vj v=dlogqFast(s.G,Yg,Cn)Jg*0.001)-Z2*Cn)Kj*Xy-Cn)Ji*2e-6;Zd(H7+Kj>B&&Kj>0)?-Z9:v;}Vh C6(B7,Zc phase Qk sum=B4 cnt T3 it=0;it<4000&&cnt<600;it++){Hq,phase)Zq d<0&&isfinite(d)){sum+=-d;cnt++;}}Zd cnt?(sum/cnt)/0.9:1e-6;}Ze Zp K5;Vh U3=-Z9;Jf Q6;Yd Yq(Yw Y7 Q6)Zd;if(H7>B)Zd;Za f=s.F(Kr f>U3){U3=f;K5=s;}Cm budgetPhase(Zk,X8,Ln){Zp Bn=s;Za T0=C6(s,Vb,0),T=T0,Uv=Ui/T,Xz=Zv Zj long it=0;H7>B;it++Y7(it&255)Ll Qk t=Zv Lx/Xj 1e-9,Z1-Xz);T=T0*
pow(1e-4,Vc);Uv=Ui/T;}Hq,0)Zq d<0&&Qf>=fastAccept(d*Uv)Tq!Q5(W5)Zf Vq Zq H7<Bn.Xd)Bn=s;}s=Lq(Bn);}Ys Zn{Ze V1 X7=1000000;Yp U4=Zo Zc X9=0,Y8 Z5={},D Z5,U5 Z5;alignas(32)X5 LOK[528],HIK[528],Xf[528];Yu adjust(Yw){Yk<Hk Yb&w=U5[Xu];w=V5 w+(D[k]?2:-1),4,20);}Ww s);Yk<Hk)Y8[W3=Y8[k]+D[k];X9=Y8[N];}Vi Xg(Zc v,Pc){Zd Xj{0,V3-k,k-Vu});}Yu refresh(Yw,Pc Pb=Xu;LOK[k]=V3-k;HIK[k]=k-Vu;Xf[k]=U5[v];D[k]=Xf[k]*Xg(v,k);}Yu Ww Yw){Yk<Hk)Lr,k)Wx Vw(Zh V8&m)Ka X9?Y8[Tn]-Y8[V6]:0;}Hg Reject>Yp run(Zc Q7,Zc to,Zc sh,Zc&Xo,Reject&U6)Zh{Zb j0=Q7;j0<=to;j0+=16 Yb mx=0,sum=B5(j0+15<=to){Zb j=j0;j<j0+16;Cz;}}Y0{Zb j=j0;j<=to;Cz;}Ve mx>8)Yc Xo+=sum;if(U6(Xo))Yc}Yr}Hg Reject>Zc Vn(J9,Zc L8,Reject U6)Zh{if(U4)Zd 0;V9 a=V6,b=Jj,c=V2;if(Xw==2 Yb j=m.j,d=c+1,z=-L8 Zq!run(a,b-1,d-b,z,U6)||!run(j,c,a-j,z,U6)||!run(b,j-1,d-j-b+a,z,U6))Zd X7;Zd z;Ve Xw Yb V4[c],u=Xg(x,c),v=Xg(y,a)Zq Xj Kc>8)Zd X7;Zd Xf[a]*u+Xf[c]*v-D[a]-D[c]Wx Xo=-L8;if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)Zd X7 Zq!run(a,b-1,c-b+1,Xo,U6)||!run(b,c,a-b,Xo,U6))Zd X7;Zd Xo;}Yu L9(J9,Zc Xo Y7 U4)Zd;V9 was=X9;X9+=Xo;V9 a=V6,c=V2;if(Xw==1){Lr,a);Lr,c)Hy Y1=a;k<=c;++k)Lr,k)Zq X9){Y1=was?a:0;k<=(was?c:Hx);++k)Y8[W3=Y8[k]+D[k]Zq was&&Xo)Y1=c+2;k<=N;k++)Y8[k]+=Xo;}}};Vh rent;Ze Vj blend=0.253,alive=1.29,valuePrice=1.16;Ze Vj drop=2.4;Yd rerank(Yw,Zc u Yb i=Kk,Yv=Tm r=1./(Uo)Vm Wg[24],Vg=0.002+100.0*Yg;Zc*Qs=C2.data()+24*u;Zb v:X6[u]Yb j=Vy,p=Ug(j-1)Vm join=sv(Kc*Yg Us(Kc,lost=sv(p,v)*Yg Us(p,v)Xe dv=W1(v,i+(i<j)),du=W1(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yn[j]T1[T2],pm=Yx[j]Bz[T2];dCv=Jk*pm-Ua*om;dCu=om*Bb[u]-pm*O[u]Hy{ll om1=Yn[T2]T1[j+1],pm1=Yx[T2]Bz[j+1],om2=Yn[i]T1[j],pm2=Yx[i]Bz[j];dCv=om1*Ua-pm1*Jk;dCu=O[u]*pm2-Bb[u]*om2;}Za penV=Vg*Y2 0.5,0.06*dv)+V5 0.65*Za(dCv)Pu)Vm penU=Vg*Y2 0.5,0.06*du)+V5 0.65*Za(dCu)Pu)Xe entry=((penV<=penU?2:1)<<16)|v;Za forgone=p<0?0:lost-Ck[p]Vm Xh=join-rent*To-L7*forgone-(1-L7)*L6[v]*Q3-Y2 penV,penU)-Vg*(0.25*abs(i-j)/N)Zq p>=0)Xh-=Q4*Vg*(Bm[p]/16.0)Zq v==X6[u].X0())Xh+=.35*Vg;Za z=join*r,reg=z-(L6[v]+Ck[u])*r,di=abs(T2-j),fee=r*To Vm pu=dCu*(r*Xy),pv=dCv*(r*Xy)Vm Lg=V5 Y2 pu+.1*du,pv+.1*dv),-1.,3.)Vm Hv=.29*Y2 8.,.2*Y2 du,dv))-.74*Y2 1.,.2*du)-.54*Y2 1.,.2*dv)Vm Lh=1.9*z+3.02*reg-1.16*Xj 0.,reg)-1.18*forgone*r-1.37*Y2 1.,fee);Lh+=Hv-.4*Y2 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X6[u].X0());Lh-=alive*(p>=0?Bm[p]/16.:0.);Lh-=valuePrice*(.39*V5 pu,-1.,3.)+.25*V5 pv,-1.,3.)-.24*V5 Y2 pu,pv),-1.,2.)+.71*Lg+.51*V5 Lg,0.,2.));Xh=(1.-blend)*Xh*(r*4.9)+blend*Lh-drop*(T2==j)Xe k=Yv++;Yz k&&Wg[Pn<Xh){Wg[k]=Wg[Pn;Qs[k]=Qs[Pn;--k;}Wg[k]=Xh;Qs[k]=entry;}}Vh initialExtraPrice(Yw Qk sum=Be;Wz)sum+=abs(Za(Jk)*Yx[N]-Za(Ua)*Yn[N])*Xy;Zd V5 0.003*N/(sum+0.1),0.45,4.0);}Vi tableQ Z5[32],slotsQ[25][32];Ze Zi Zl B1;Yd fillQ(Zc u,Zr sh Yb cs=Y2 sh,(Zr)J4[u]);Z8<32;++i Yb h=slotsQ[cs][i];Lu[i]=cs?C2[u*24+h]:u;}Cm initQ(Zr sh){Z8<=N;i++)Zl[i][N]=Zl[N][i]=0;Y1=1;k<=24;++k Qk prob=0,g=B4 j T3 i=1;i<=k;++i)g+=Ui/i;Z8<k;++i){prob+=g/k;g-=Ui/(T2);Yz j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Yo++u){fillQ(u,sh);Wz)Zl[Wd=(sr(Kc&Vf+((sr(Kc Vt<<19);}}Vi oldP=2,GAP=6,coalP=3;Wl quick(B7,V8&m){Zu r=Va Xe u=Jh Zu(Zi(r))*N)Wy Zq Zc(r>>Kg(r Hw Vp)*na)Hw];Vk(r&3)Ll&&Wu)u=BADA[((r Hw Vp)*Wu)Hw]Xe id=0,x=Kk,e=Lu[(r>>35)&31]Xe v=e Vp;if(Jh r>>47)&7)<oldP Cp){id=((r>>56)*Qo)>>8;Qz[id]Zq v<0||Ug(x+1)==v){id=Y6.alternative(u,id,(r>>4)&255);Qz[id H8}e=v Wx y=Vy Zq Kl Yp X2=x<y;Yp X3=((e Hw)&&((r>>40)&3))?Yp(e Vt:Yp(r>>42&1)Xe Jp=1+Jh(r>>50
Vp)*GAP)>>14)Zq Jh r>>43)&7)<coalP)Jp=X3?V0[v]:Uj[u];{if(X3?(x+Zc(X2)<V3-8||x+Zc(X2)>Vu+8):(y-Zc(X2)<Kb-8||y-Zc(X2)>Ql+8))Yc Ve!(e Hw)&&oldP>Zc(r>>47&7)Cp Yb ref=id;Jp=Ph(X3){Yz y+Jp<N&&Y6.Yt[Z3[y+Jp-1]][ref]==Z3[y+Jp])++Jp Hy{Yz x>=Jp&&Y6.Yt[Z3[x-Jp]][ref]==Z3[x+1-Jp])++Jp;}}Zc z=X3?y+Jp:x+1-Jp;Zc a=V6=X2?Y2 x+1,Pe,z)):y;Zc b=Jj=X2?(X3?y:x+1):Y2 x,Xj y+1,z))Xe c=X2?Xj y,Y2 N,z)):x+1;V2=c-1;Zc i=a?Z3[a-1]:N,j=Z3[b-1],k=Z3[c-1],A=Z3[a],D=Z3[b],C=c==N?N:Z3[c];Zi g=Zl[i][D]+Zl[j][C]+Zl[k][A],h=Zl[i][A]+Zl[j][D]+Zl[k][C];Jg=Zc(g&Xn-Zc(h&Xn;Ji=Zc(g Jm-Zc(h Jm;Kj=(Yn[c]T1[b])*(Ut)-(Yx[c]Bz[b])*(Un);Yr}Vi crossed Z5[6],xc Z5,scan;Vh term,Jq;Ze X5 Li B1;Z6 Zc Bo(Yw,Zc a,Zc c Qw=Z3[a-1],v=Z3[c-1],V4[c];Zd Li[u][y]+Li[v][x]-Li[u][x]-Li[v][y];Cm pairCuts(Yw,Zc u Yb a=Kk+1,n=0,k[6]Zq a<N)Zb z=0;z<J4[u];z Kt b=Yi[C2[24*u+z]Vp]Xe d=abs(b-a)Zq!b||d<2 Xt v=Z3[b-1],V4[b]Xe A=W1(x,b)+W1(y,a)Xe B=W1(u,b-1)+W1(v,a-1)Xe g=Bo(s,W4-Zc(term*28000*Cn(d)/N+.16*Y2 9,Y2 A,B)))Kr n>=6&&g<=k[5]Xt t=Y2 n,5);Yz t&&k[Po<g)k[t]=k[Po,Hl[t]=Hl[Po,--t;k[t]=g;Hl[t]=y;n=Y2 6,n+1);}xc[u]=n;}Wl braid(H9,Zc Yy,Zc C5 Qw=Uy(N),x=Kk+1 Zq!xc[u]||x>=N)Lo y=Yi[Hl[Uy(1+Uy(xc[u]))]]Zq x>y)Qj(x,y)Zq!x||x+1>=y)Lo a=0,b=0,c=0,d=Tm Zy=-1e99;Xb<scan;j++){Zu w=Kd Xe i=1+Jh(w Wy*Yy)Wy Xe k=(w&15)<(Zr)C5?i:1+Jh(w>>8 Vp)*Yy)Hw)Xe A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zq!A||A<0||B>=C||D>=N Xt f=w&16?Bo(s,A,C):Bo(s,B,D);ll Xd=(Yn[D]T1[B])*(Yx[C]Bz[A])-(Yx[D]Bz[B])*(Yn[C]T1[A])Vm q=f-Xd*Jq;if(q>Zy)Zy=q,a=A,b=B,c=C,d=D,Kj=Xd;Ve!a)Cx;m.j=c;Z4 Cj=Lv Yb x=Pp,y=Z3[j-1],v=Uq],w=Z3[j]Pz(y,w),t=sr(x,w)P0;};Cj(a,c);Cj(b,d);Yr}Vh coins[4096];Vi multiK,nShift;Wl fan(H9,Za Uv,Za Z2,Za slack,Za&Wh){Zu a=Kd,b=Kd Xe u=Jh Zu(Zi(a))*N)Wy Zq Zc(a>>Kg(a Hw Vp)*na)Hw];Vk!(a&3)&&Wu)u=BADA[((a Hw Vp)*Wu)Hw]Xe i=Kk+1,e=Lu[a>>35&31],v=e Vp;if(Zc(a>>46&7)<oldP Cp){Qz[(a>>56)*Qo>>8 H8 e=v Wx j=Vy Zq i==j||i-1==j)Yc Yp X3=e Hw&&(a>>40&3)?Yp(e Vt:Yp(a>>42&1)Zq X3?W1(v,i-(i>j))>8:W1(u,j-(i<=j))>8)Lo x=i==N?N:Uq],y=!j?N:Z3[j-1];ll q=Yn[j]T1[i],p=Yx[j]Bz[i]Vm P=Xy*Z2*p,Q=Xy*Z2*q;Zc Jp=Zc(a>>43&7)<coalP?(X3?V0[v]:Uj[u]):1+Jh(a>>50)*nShift)>>14)Xe mn=i<j?(X3?j+1:0):j+1,mx=i<j?(X3?N:i-1):i-Ph(mn>mx)Lo k=X3?Y2 mx,j+Jp):Xj mn,i-Jp);Zi l=Zl[Wd,h=Zl[u][x]+Zl[y][v];Vj Vg=Yg*Kh;Za th=1/Uv,Zy=B4 kept=-1;Zb t=0;t<multiK;t Kt w=k+(X3?t:-t)Zq w>mx||w<mn)w=X3?mn+t-1:mx-t+Ph(w<mn||w>mx)Xl Zc o=w?Z3[w-1]:N,d=w<N?Z3[w]:N;Zi ge=l+Zl[y][d]+Zl[o][x],L8=h+Zl[o][d]Xe dg=Zc(ge&Xn-Zc(L8&Xn,dr=Zc(ge Jm-Zc(L8 Jm Vm Jr=coins[b&4095]*th;Za z=slack+dg*Vg-dr*2e-6-(Yn[w]T1 Hz*P+(Yx[w]Bz Hz*Q+Jr;if(z>Zy){Zy=z;Wh=Jr;kept=w;Jg=dg;Ji=dr;Xl}b>>=12;Ve kept<0)Yc k=kept;V6=Y2{i,j,k});V2=Xj{i,j,k})-1;Jj=i+j+k-V6-V2-1;Kj=(Yn[k]T1 Hz*p-(Yx[k]Bz Hz*q;Yr}Vi maxBlock,extendC;Jf lift(Yh,Zn&w,Za Jr,Um,RNG&r Xk=Tn;Yp Xi=b-a<c-b;if(Y2 b-a,c-b)>4||c-a<3)Yc Zu keep[8]={};Z4&Qs=Xi?L1:Lz;Z4 Cj=Xx v H6*p=&Qs[Le*v]Uf z=0;z<Le;z++)keep[z]|=p[z];}Xe l=Xi?b:a,h=Xi?c:b;Y1=Xi?a:b;k<(Xi?b:c);k++)Cj(Xu)Xe p Z5,t Z5,n=0,f=0;Yp spread=extendC&&Uy(16)<extendC;Zc U7=-1;Zb d=0;d<h-l;d Kt k=Xi?l+d:h-d-1,x=Xu;Yp force=keep[x>>6]>>(x&63)&1 Zq!force&&spread&&k==U7){force=Jy Cj(x)Pd force Y7 n>=maxBlock)Yc t[n++]=x;if(spread&&((Xi?V0[x]:Uj[x])>1))U7=k+(Xi?1:-1)Hy p[a+f++]=x;Ve!n||!f)Yc if(Xi){Bl(Ls+a,Ls+b,p+a+f);Bl(t,t+n,p+c-n)Hy{Ta(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Bl(Ls+b,Ls+c,p+a+n)Wx dg=0,de=0,Vn=-w.Vw(m),u=Ug(a-1),v=u;ll po=Yn[a],dc T3 i=a;i<=c;i Kt x=i==c?Ug(c):
p[i],y=Ug(i);Zi j=sr(u,x),k=sr(v,y);dg+=Zc(j&Vf-Zc(k&Vf;de+=Zc(j Vt-Zc(k Vt;u=x;v=y;if(i==c)Xl Zc d=W1(x,i)Zq d>8)Yc Vn+=d*w.U5[x];dc+=(po-Yn[Yi[x]])*Bb[x];po+=O[x]Pd H7+dc>B||dg*Kh*Yg-de*2e-6-Z2*dc*Xy+Jr<=Zw*Vn)Yc Bl(p+a,p+c,Ls+a);s.W8(a,c-1);H7+=dc;s.Gi+=dg;s.Ei+=de;s.Tz);w.L9(s,m,Vn);Yr}Vh Bp[65536],therm,baseNoise;Vi lenG,keepG;Jf heatBath(H9,Za Uv,Um,Za&Wh Yb a=(Wu&&Uy(4)Ll)?(Yi[T4]+1)%N:Uy(N)Xe Wp=Y2 N-a,Uy(16)<keepG?V0[Z3[a]]:1+Uy(lenG))Xe b=a+Wp,V4[b-1],lo0=0,hi0=N-Wp;Zb i=a;i<b;i++Qw=Uq];lo0=Xj lo0,Kb-i+a);hi0=Y2 hi0,Ql-i+a)Uf v:Qh[u]H5 Vy<a)lo0=Xj lo0,Vy+1);Vl[u]H5 Vy>=b)hi0=Y2 hi0,Vy-Wp)Pd lo0>hi0)Lo l=Ug(a-1),h=Ug(b);Z4 Xh=Lv){Zi z=sr(i,j);Zd Zc(z&Vf*Yg*Kh-Zc(z Vt*2.e-6;}Vm Q3=Z2*Xy*(Ut),beta0=Z2*Xy*(Un)Vm c0=Xh(l,x)+Xh(y,h)-Xh(l,h)-Q3*Yn[a]+beta0*Yx[a];Zr Vs=Kd Vp;Za T=therm/Uv,ss=B4 Qr=-1;Za Zy=c0+T*baseNoise*Bp[Kd Vp]-Y2 2.e-3,Zw*8);Y1=lo0;k<=hi0+Wp;k++Y7(k>=a&&k<=b)||(k<a?k:k-Wp)<lo0||(k<a?k:k-Wp)>hi0 Xt i=Ug(k-1),j=Ug(k)Vm z=Xh(i,x)+Xh(y,j)-Xh(i,j)-Q3*Yn[k]+beta0*Yx[k]Vm nx=Bp[(Vs+k)Vp]*T;if(z+nx>Zy)Zy=z+nx,Qr=k,ss=nx;Ve Qr<0)Yc V6=Y2 a,Qr);V2=Xj b,Qr)-1;Jj=Qr<a?a:b;Wr;Wh=Xj 0.,ss);Yr}Vi invK,invQ Z5[12],nr Z5;Yd Ur{Ya v Kt n=Tm Qi[12];Ye{if(Xf[Wd<-1e6 Ud x=Xf[Wd-Q3*Ck[u]Xe t=Y2 11,n)Zq n==12&&x<=Qi[11])Zf Yz t&&x>Qi[Po)Qi[t]=Qi[Po,Tr[t]=Tr[Po,t--;Qi[t]=x;Tr[t]=u;n=Y2 12,n+1);}nr[v]=n;}}Vi layers;Vh Tb,Lj,recovery;Vh weightR,limitR,pruneR,Tc;Ze array<ll,3>oldKey[24];Vi W9;Vi tick,Bq;Vh caution;Vi dead B1;Vi nextK,stepK;Z6 Yu turn(Kx,Zh V8&m,Zc Xo Y7 w.U4){Vq;Zd Wx*Px(t,p,Xa*x)Qy,T5;Qq(p+y,Cg+y,p,Xa*x);Qq(p,t,Xa*y)Wx was=w.X9;w.X9+=Xo;Zc Xz=was?Pi[V6]:0;ll o=Yn[V6],r=Yx[V6];Y1=V6;k<=V2;k Kt v=Xu;Z4&z=data0[v];Vy=k;Yn[W3=o+=z.o;Yx[W3=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Xf[k]=w.U5[v];w.D[k]=b*Pe,Xj l,h));Pi[W3=Xz+=w.D[k]Pd w.X9 Y7!was)fill(Pi+1,Pi+V6+1,0)Zq!was)fill(Pi+V2+2,Pi+N+1,Xz);Vk Xo)Y1=V2+2;k<=N;k++)Pi[k]+=Xo;}s.W7;}Jf Td;Jf Lk(Kx,Zh V8&m,Za room,Um,Zc Wt Y7 Wt==W9)Td=Zo Zc L8=w.Vw(m);oldKey[Wt]={H7,s.Gi,s.Ei};Z4 no=[]Wm{Yc}Xe v=Pr,m,L8,no)Zq v==w.X7)Yc turn(s,w,m,v);room-=v*Zw;Zc cuts[3]={V6,V6+Tn-Jj,Tn}Xe g=-1;Za low=1e5;Y1:cuts)if(k&&k<N Yb x=Z3[Pn,y=Xu Lb Vm z=Cc-.002*((e Jm*Kh)-Ck[x]-L6[y]Zq z<low)g=k,low=z;Ve g>0 Qw=Z3[g-1],v=Z3[g]Xe limit=Y2 J4[u],stepK)Xe n=Y2 invK,nr[v])Vm Zy=Wt?-Lj:0.,remain=Tm Br=Wt?-Lj-limitR*Tc:0.;Za ceiling=Wt?pruneR*Tc:0.;V8 more,C7;Zc arg1=N,arg2=N;Zh Yp branch=Wt&&!Td;Za Xv=Zy,K6=0.;Zc Js=limit+n;Zc trials=Js?nextK:B4 z0=0,Wp=1;Zc a0=Z3[g-1],b0=Z3[g];Zi L8=Zl[a0][b0]Uf t=0;t<trials;t+=2 Yb z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;Zc i=g,j=g;if(z<limit)j=Yi[C2[u*24+z]Vp];Y0 i=Yi[Tr[z-limit]]+1;Zc Jp=Wp Zq++z0==Js)z0=0,++Wp;if(i==j||i==j+1 Xt a=Y2 i,j),b=Xj i,j)Xe xi=i==g?a0:Pp,yi=i==g?b0:i==N?N:Uq],xj=j==g?a0:j?Z3[j-1]:N,yj=j==g?b0:Z3[j];Zi one=Zl[xi][yj],two=L8+(i==g?Zl[xj][yj]:Zl[xi][yi]);ll po=Yn[i],pp=Yx[i],O2=Yn[j]-po,P2=Yx[j]-pp;Zc k0=i>j?Xj a+1,b-Jp):Pe,a-Jp),k1=i>j?Y2 b-1,a+Jp):Y2 N,b+Jp)Pv k=X3?k1:k0;if(k==a||k==b)Zf V8 h;Zc L=h.a=Y2 a,k),D=Xj b,k),C=h.b=a+b+k-L-D;h.c=D-Ph(L==V6&&D-1==V2&&C==cuts[1]Tq!w.U4&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8)Xt xk=k?Z3[Pn:N,yk=k<N?Xu:N;Zi A=one+Zl[xj][yk]+Zl[xk][yi],Z=two+Zl[xk][yk];h.dGi=Zc(A&Xn-Zc(Z&Xn;h.dEi=Zc(A Jm-Zc(Z Jm;h.dC=(Yn[k]-po)*P2-(Yx[k]-pp)*O2;Za rem=room+h.dGi*Kh*Yg-Ko*h.dEi-h.dC*Z2*Xy;Zc d=w.Vw(h)Zq rem+Zw*d<=Br Xt p=Pr,h,d,Xx z){Zd rem<=Zw*z+Br;}Kr p==w.X7||rem<=Zw*p+Br Ud Ki=room+deltaF(s,h,1,Z2)Vm K7=Ki-Zw*p;if(K7<=Br
)Zf array<ll,3>Wg{H7+h.dC,s.Gi+h.dGi,s.Ei+h.dEi}Xe ix=Wt;Yz ix<=W9&&oldKey[ix]!=Wg)ix++Zq ix<=W9 Tq K7>0 Y7!Y3,h))Zf turn(s,w,h,p);Yr}{Z4 weak=Xx x,Zc y Y7 x==N||y==N)Zd 0.;Za q=Ck[x]+L6[y]Lb;Zd q-Cc+.002*((e Jm*Kh);}Vm opt=Xj{weak(xi,yj),weak(xj,yk),weak(xk,yi)});K7+=Y2 ceiling,weightR*opt)Zq K7<=H0 Xt x=Z3[L],y=Z3[D-1]Zq tick-dead[x][y]<Bq)K7-=caution*Tc;if(K7<=H0||!Y3,h)Tq K7>Zy Y7 branch)C7=more,Xv=Zy,K6=remain;Zy=K7;more=h;remain=Ki;arg1=x;arg2=y;}Vk h.a!=more.a||h.b!=more.b||h.c!=more.c){C7=h;Xv=K7;K6=Ki;}Br=Xj Br,H0-ceiling);}}Ve more.b Y7 Lk(s,w,more,remain,Lt,Wt-1))Yr dead[arg1][arg2]=tick;if(C7.b&&!Td){Td=Jy if(Lk(s,w,C7,K6,Lt,Wt-1))Yr}}}V8 inv;inv.a=V6;inv.c=V2;inv.b=cuts[1];inv.dC=-Kj;inv.dGi=-Jg;inv.dEi=-Ji;turn(s,w,inv,-v);Yc}Ys Survival{Zc H2=0,n Z5,X1 Z5;Yu L9(Yw){++H2 Qg Qw=Xu,v=Ug(k+1)Zq n[u]&&X1[u]==v)n[u]++;Y0 n[u]=1,X1[u]=v;}}Za strength Y4 Ka n[a]&&X1[a]==b?Y2 1.,Za(n[a])/Xj H2,1)):0.;}}U8;Ys Trellis{using U64=Zu;Ze V1 M=3841,H=8192,K=12288,J=4096;Ys Arc{Q8 v,U7;Pg Front{Zc tail,Yt;Za score;Pg Set{U64 Wg;Zc head;ll U9;U64 sig;Pg Map{Set Wv[M+1]Xe Yv=B4 Qs[H]={};X5 Wi[4][J],Yt[4][M+1];Yu Ww){Yv=0;memset(Qs,0,sizeof(Qs));memset(Wi,0,sizeof Wi)Wx slot(U64 x){Zr g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Yz Qs[g]&&Wv[Qs[g]].Wg!=x)g=(g+1)&(H-1);Zd g Wx Cj(U64 x,U64 sig=0 Yb&i=Qs[slot(x)]Zq!i){i=++Yv;Wv[i]={x,-1,0,sig};Uc<4;b++H6&w=Wi[b][(sig>>(b*12))&(J-1)];Yt[b][i]=w;w=i;}}Zd i;}}tables[2];Front line[2][K];Arc choice Z5[K];X5 p[M]Z5;U64 Wg[512],Ws[M],tag Z5,K8[M]Xe n=B4 Bs=3840;Za Xz=0.283,Yt=Xz;Trellis(){RNG r(93979)Uf z=0;z<512;z++){Wg[z]=(Kd&~511ull)|z;if(z<505)tag[z]=Kd&~(U64(J-1)<<((z&3)*12));}}Yu save(Yw,Za Vc Y7 Vc<Yt||n>=Bs||n>=M-1)Zd;copy_n(Jz,N,p[n++]);Yt+=(.985-Xz)/Bs;}Yu solve(Zk,Za Te,Zc Wa=0,Za Z2=1.){copy_n(Jz,N,p[n])Xe r=n+1-Wa;Wb(Ws,r,0);Wb(K8,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->Ww);x->Wv[x->Cj(0)].head=0;u[0]={N,-1,0}Vm Wj=Yg*Kh;Za Zy=We;Zc end=-1,idx=-1;Za Wh=0;Z4 w=[&]Y4{Zi h=Cb;Zd(h&Xn*Wj-(h Jm*Ko;}Xe by[M]Qg Pw y->Ww);Xb<r;j Kt v=p[j+Wa][k];Ws[j]^=Wg[v];K8[j]^=tag[v];by[j]=y->Cj(Ws[j],K8[j])Wx q=B4 ref=Xu,Q4=k?Z3[Pn:N;Wh+=w(Q4,ref)T1[k]*Bb[ref]*Xy*Z2;Zb h=1;h<=x->Yv;h++){Set&Q7=x->Wv[h]Zq Q7.head<0)Zf Uc<4;b++)Zb t=y->Wi[b][(Q7.sig>>(12*b))&(J-1)];t;t=y->Yt[b][t]){U64 Xo=Q7.Wg^y->Wv[t].Wg;Zc z=Xo&511 Zq(z&3)!=b||z>=N||Xo!=Wg[z]||lo[z]>k||hi[z]<k Ud Ki=-1e30;Zc arg T3 i=Q7.head;i>=0;i=u[i].Yt Qk f=u[i].score+w(u[i].tail,z)Zq f>Ki)Ki=f,arg=i;}Ki-=Q7.U9*Bb[z]*Xy*Z2;Set&to=y->Wv[t];to.U9=Q7.U9+O[z]Zq q>=K)Zf choice[k][q]={(Q8)z,(Q8)arg};v[q]={z,to.head,Ki};to.head=q;if(t==by[r-1]Yb X1=k+1<N?Z3[W3:N;Za f=Ki-Wh+w(z,X1)-w(ref,X1)Zq f>Zy)Zy=f,end=k,idx=q;}++q;}Ve!q)Xl Qj(Kc;Qj(x,y)Pd end<0)Zd;Z4 Cl=Z3;Y1=end;k>=0;k--H6 a=choice[k][idx];idx=a.U7;Cl[k]=a.v;Ve X4(Cl)&&scoreF(Cl)>s.F()+We Y7 fullCost(Cl)<=B)s.Ww Cl),Yj Vk Z2<2.5&&Zv<Te)solve(s,Te,Wa,Z2==1.?1.5:2.5);}}};Ze Trellis net;Ys Flow{Zu known Z5[8]={};X5 U7 Z5={},Lg Z5={}Xe periods=Tm turn=1.,nov=1.,response=1.,switched=-1.;Yu observe(Yw,Za Xp Yb dif=0,Cj=0,dist=0 Qg Qw=Xu,v=k==Hx?N:Z3[W3;Zu&Qs=known[u][v/64],h=Qd(v&63);dif+=v!=U7[u];Cj+=!(Qs&h);Qs|=h;dist+=Y2 12,abs(Lg[u]-k));Lg[u]=k;U7[u]=v;Ve++periods==1)Zd;Za z=dif+.03*N;turn+=.2*Cn(dif)/N-turn);nov+=.2*(Cj/z-nov)Vm movement=V5 dist/(9.*z)-(1.23-.46*Xp),-.55,.55);response=exp(0.5625*movement)Vm detect=nov;if(switched<0&&Xp<Tb&&Xp>=.18&&detect<0.07){switched=Xp;Tb=Xp;}}}Kz;Ys Pivot{Zc
mode=1,extent=12,outer=5;Zc every=2048,C5=5;Za heat=.35,Xz=.28;Ys Option{ll Xd;Za Wg;Zc cut,K7,risk,Xo;Pg List{Option a[16]Xe n,edge;Yu put(Option q Yb j=n++;Yz j&&a[j-1].Wg<q.Wg)a[j]=a[j-1],--j;a[j]=q;}Pg Pick{V8 m;Zc mid=0,Xo=Tm Xh=0,Wg=0;};Vh jitter(Za amp,Zr C4,Zc u,W6 amp*Bp[((C4^Zr(u*509+v))*0x9e3779b9u)Hw];}Yp choose(Yw,Zh Zn&w,Zc h,Um,Za Jr,Za scatter,Zr C4,Pick&Cl){List X2[41],Xi[41]Xe sizes[2]={};Vj Wj=Yg*Kh;Zh Yp clean=Bd+s.G>=1.;V9 f=Z3[h-1],t=Z3[h];Zr Bk=Zl[f][t]Pv n=X3?N-h:h;Z4 groups=X3?Xi:X2;Zb Q9=0;Q9<=Y2 n-1,extent);Q9 Kt i=X3?h+Q9:h-Q9;Zc u=X3?Uq]:Pp Zq W1(u,h-1+X3)>8||(!Q9&&mode==2))Zf Z4&q=groups[sizes[X3]];q.n=0;q.edge=u Zq!Q9)q.put({0,0,h,0,0,0});Y0 Zb Wp=1;Wp<=Y2 n-Q9,outer);Wp Kt c=X3?i+Wp:i-Wp;V8 m;V6=X3?h:c;Jj=i;V2=(X3?c:h)-1 Zq!Y3,m))Xl Zc Xo=Pr,m,w.Vw(m),[]Wm{Yc}Kr Xo==w.X7 Xt p=c?Z3[c-1]:N,d=c<N?Z3[c]:N;Zr L8=Zl[p][d]+Zl[Pp][Uq]];Zr Lh=X3?Zl[p][t]+Zl[Pp][d]:Zl[p][Uq]]+Zl[f][d]Xe g=Zc(Lh&Xn-Zc(L8&Xn,r=Zc(Lh Jm-Zc(L8 Jm;ll money=(Yn[Tn]T1 Hz*(Yx[i]Bz[V6])-(Yx[Tn]Bz Hz*(Yn[i]T1[V6]);q.put({money,g*Wj-r*Ko-money*Z2*Xy-Xo*Zw,c,g,r,Xo})Pd q.n)++sizes[X3];}}Xc<sizes[0];a++)Uc<sizes[1];b++H6&x=X2[a];Z4&y=Xi[b]Xe u=x.edge,v=y.edge Zq(u==f&&v==t)||(mode==3&&u!=f&&v!=t))Zf Zr e=Zl[Wd Xe g=Zc(e&Xn-Zc(Bk&Xn,r=Zc(e Jm-Zc(Bk Jm Vm C8=g*Wj-r*Ko+Jr;Za noise=jitter(scatter,C4,Kc Vm Q0-1.e-12;Z8<x.n;i++H6&l=x.a[i]Zq clean&&l.Wg+y.a[0].Wg<cutoff)Xl Xb<y.n;j++H6&z=y.a[j]Zq clean&&l.Wg+z.Wg<cutoff)Xl V8 m;V6=l.cut;V2=z.cut-1;Jj=Kk+1;m.j=Vy;Jg=g+l.K7+z.K7;Ji=r+l.risk+z.risk;Kj=l.Xd+z.Xd;Zc Xo=l.Xo+z.Xo;Za d=Ub,1,Z2)-Zw*Xo;if(d+Jr<=0 Ud X9=d+Jr+noise;if(X9>Cl.Wg)Cl={m,h,Xo,d,X9},Q0-1.e-12;}}}Zd Cl.mid!=0;Cm apply(Kx,Zh Pick&Cl H6&m=Cl.m;Zc h=Cl.mid;Z4 b=Ls Zq Jj<h)rotate(b+V6,b+Jj,b+h)Zq m.j>h)rotate(b+h,b+m.j,b+Tn);T6 s.W7;w.L9(s,m,Cl.Xo);}Yp drive(Kx,RNG&r,Za Uv,Um Yb h=1+Uy(Hx)Zq Wu&&Uy(8)<C5)h=Y2 Hx,Yi[T4]+1);Pick a;Zr C4=Kd Zq!choose(s,w,h,Lt,coins[C4&4095]/Uv,heat/Uv,C4,a))Yc apply(s,w,a)Zq!w.X9)Yj Yr}};Yd refreshValues(Yw){Xc<N;++a){B8=-1e9;Zb c:X6[a])B8=Xj B8,sv(a,c)*Yg Us(a,c)-L7*L6[c]);}Cm mirror(Kx,Zr Zs){Bf=!Bf;Qj(O,Bb);Qj(Qh,Bc);Qj(Lz,L1);Ta(topo.Ym,topo.Qn);Vx Yb l=lo[i];lo[i]=Hx-hi[i];hi[i]=Hx-l;Ce};Qj(Ck[i],L6 Hz;xc[i]=0;Xb<i;j++){Qj(SR[i*N+j],SR[j*N+i]);Qj(Li[Wn,Li[j]Hz;Qj(tax[Wn,tax[j]Hz;Qj(Xf[Wn,Xf[j]Hz;Qj(dead[Wn,dead[j]Hz;}}Zb t=0;t<Qo;t Kt a Z5;Wb(a,Pq;Yf Yb Qz[t]Zq v>=0)a[v]=u;}Ye Y6.Yt[u][t]=a[u];}Y6.B6;Z4 flip=[&](Zp&x){Ta(x.p.Ym,x.p.Qn);x.W8(0,Hx);};Qj(V0,Uj)Zq U8.H2){Survival tmp{};tmp.H2=U8.H2;Wb(tmp.X1,Pq;Xc<N;a Kt b=U8.X1[a]Zq b>=0)tmp.X1[b]=a,tmp.n[b]=U8.n[a];}U8=tmp;Ve Kz.periods Yb L8 Z5;Wb(L8,N,N)Ky){L8[Kz.U7[a]]=a;Kz.Lg[a]=Hx-Kz.Lg[a];}copy_n(L8,N,Kz.U7)Ky){Kz.known[a][N/64]&=~(Qd(N%64));Uc<a;b++H6&x=Kz.known[a][b/64];Z4&y=Kz.known[b][a/64]Zq((x>>(b%64))^(y>>(a%64)))&1)x^=Qd(b%64),y^=Qd(a%64);}}}flip(s);flip(K5);w.Ww s)Qg)Pi[W3=Pi[k]+w.D[k];Z8<Hh;i++)Ta(net.p[i],net.p[i]+N)Xe lower Z5,upper Z5;Yf Yb a=Kb,b=Ql Uf v:Qh[u])a=Xj a,Vy+1);Vl[u])b=Y2 b,Vy-1);lower[u]=a;upper[u]=b;}Vj local=.47,dis=.65,Xd=.72;Ye V7(Xf[Wd>-100. Yb i=Kk,j=Vy;Z4 penalty=Xx a,Pc,Zc d Yb Qr=k-(d<k)Vm charge=Za((Yn[k]T1[d])*Bb[a]-(Yx[k]Bz[d])*O[a])*Xy;Zc Jp=Pe,Xj lower[a]-Qr,Qr-upper[a]));Zd Xd*V5 charge,-.4*Tc,2.*Tc)+dis*Tc*Y2 1.,.24*Jp);}Vm fee=Y2 penalty(u,j,i),penalty(v,T2,j));Xf[Wd=sv(Kc*Yg-Kw(Kc-.075*To-local*(fee+Tc*.55*abs(i-j)/N);}Jn;J1;}Ze V1 archEvery=32,archLen=5;Ze constexpr Za archStart=.29,archHeat=1.3;Jf arch(Kx,RNG
&r,Za Uv,Um Qw=Uy(N)Zq Wu&&Uy(3)Ll)u=T4 Xe v=Lu[Uy(32)]Vp;if(Uy(3)Ll&&nr[u]){v=u;u=Tr[Uy(Y2 nr[v],5))]Wx b=Kk+1,c=Vy Zq b+2>c)Lo l=Y2 b,1+Uy(archLen)),q=Y2 N-c,1+Uy(archLen)Kr Uy(2))l=Uj[u]Zq Uy(2))q=V0[v]Xe a=b-l,d=c+q;if(a<0||d>N)Lo lo0=Xj{b+1,Kb-4,V3-5}),hi0=Y2{c-1,Ql+6,Vu+5}Kr hi0<lo0)Yc ll L=Un,R=Yn[d]T1[c],P=Ut,Q=Yx[d]Bz[c]Xe V4[d-1],i=a?Z3[a-1]:N,j=d==N?N:Z3[d],f=Z3[b],t=Z3[c-1];Zr Cj=Zl[i][f]+Zl[t][j]+Zl[Wd;Zr sub=Zl[i][x]+Zl[u][f]+Zl[t][v]+Zl[y][j]Vm temp=archHeat/Uv;Za Zy=0;Pivot::Pick Cl;Zb h=lo0;h<=hi0;h Kt k=Z3[h-1],z=Z3[h];Zr A=Cj+Zl[k][x]+Zl[y][z],B0=sub+Zl[k][z];V8 m;Ts=b;m.j=c;V2=d-1;Jg=Zc(A&Xn-Zc(B0&Xn;Ji=Zc(A Jm-Zc(B0 Jm;Kj=(Yn[h]T1[b])*P-(Yx[h]Bz[b])*L+(Yx[c]Bz[h])*R-(Yn[c]T1[h])*Q;Za K6=coins[Kd&4095]*temp;Za raw=Jg*Yg*Kh-Ji*2.e-6-Kj*Z2*Xy+K6;if(raw+Zw*w.Vw(m)<=Zy)Zf V8 p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;Z4 no=[]Wm{Yc}Xe X2=Pr,p,w.Vw(p),no)Zq X2==w.X7 Xt Xi=Pr,p2,w.Vw(p2),no)Zq Xi==w.X7 Ud Xo=Ub,1,Z2)+K6-Zw*(X2+Xi)Zq Xo<=Zy||!Y3,p)||!Y3,p2))Zf Zy=Xo;Cl={m,h,X2+Xi,Xo,Xo}Pd!Cl.mid)Yc Pivot::apply(s,w,Cl)Zq!w.X9)Yj Yr}Ys Drift{Q8 lag[32]Z5;Zc at=Tm ema=-1;Za observe(Yw,Zc n,Za goal,Zc Kn,Za Tf,Za Q3 Yb different=0,index=at++%n;Vx Qw=Uq],v=Ug(T2);different+=lag[index][u]!=v;lag[index][u]=v;Ve at<=n)Zd 1.;Za Bt=(different+.05*N)/(Kn+.05*N)Vm ref=(N*(1.-exp(-Tf*8192*n*.46/N))+.05*N)/(goal+.05*N)Vm rel=V5 Bt/ref,.35,2.5)Zq ema<0)ema=rel;ema+=.17*(rel-ema);Zd pow(ema,Q3);}}drift;Yd anneal(Zk,X8,Ln,Za heat=Ui,Za mu0=Be Y7 heat>.5&&N>=50)K4(Qp+s.G));Vj curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;V9 mode=1,Yy=4,C5=6;Vj factor=2.09,initprice=0.71,pEnd=0.747;scan=2;term=.6;Za qq=1./L4;Jq=29000/(qq*100+.002);U1){xc[i]=0;Xb<N;++j)Li[Wn=Zc(Jq*(qq*sv(i,j)-Kw(i,j)));}Jq*=Xy;Vj live=0.874,kept=1.4,rho=.27,K1=.05;Za ema=-1;Zc hist Z5;Vx)hist[Uq]]=Ug(T2);V9 chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Za&d:Bp Qk u=(Zt(1048576)+.5)/1048576.;d=-log(-log(u));}weightR=.9;limitR=.5;pruneR=.7;Tc=Uo;layers=7;recovery=2.18;nextK=30;stepK=5;Tb=.34;Vj grantW=0.76,gateW=1,radiusW=1.5;V9 freq=8;caution=.6;Bq=17;Vj lose=2.52;invK=stepK;if(invK&&N>=50)Ur Vm Xp=0;Vj ramp=lose*1.875,pivot=.018;V9 liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Z8<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP=5;conf=1.5;Q4=.06;rent=.05;Zh Yp adapt=N>=20,Xq=heat>0.5;if(Xq){Qo=Y6.slot=0;Wb(V0,N,1);Wb(Uj,N,1);}Za Vg=0.001+38.0*Y2 0.01,Yg)Vm T0=adapt?Vg*(Xq?0.38:0.135):heat*C6(s,Vb,1)Vm Tend=adapt?Vg*0.055:T0*1e-4;Za Uv=Ui/T0,adj=Be;long X1=Tm Xz=Zv,invDur=Ui/Xj 1e-9,Z1-Xz);Yj long Uw=0,Vd=0;Zn Hv;Zp peak;Za Ja=-Z9;Zc arcs=0 Zj Zh Z4&Qs:Bc)arcs+=Zc(Qs Yl);Zh Zr Zs=N<50?0u:(4*arcs<N?6:13);V9 fq=15-mode;if(Zs)initQ(Zs);Yp H4=Hi&&H7<=B;if(H4){Wb(Hv.U5,N,4);Hv.Ww s);Hv.U4=Jy Ye if(Kb||Ql!=Hx)Hv.U4=Zo}Za control=Ui;Zc Wk=0;Vj K2=(Hi)?initialExtraPrice(s):Be;Za Zw=Be,Z2=Ui;Z4 Tg=[&](){H4=Zo if(!W2)Zd;Z4 p=Q1(Z3)Zq X4(p)&&Uu<=B)s.Ww p);Y0 s=K5;W2=0;Yj}Vm Jt=.625;Za Th=.45;Za wave=.34,wake=B4 pairA Z5,pairB Z5,paid Z5,np=0;Z4 clearWave=[&](Y7!Q6)Zd;Z8<np;i Kt a=pairA[i],b=pairB[i];SR[a*N+b]-=Zr(paid Hz<<17;Cb-=Zr(paid Hz<<19;}Q6=Zo np=0;Ly.Tz Kr!W2)Yj};constexpr Za sens=.92,goalTune=1.1,startLag=.28;V1 tau=15;Ze Pivot dual;RNG pivotRng(Vb.s^0xabb195c18ULL)Zj;;Vd++Y7(Vd&255)Ll Qk t=Zv;tick=1+Bq+Zc(Vd>>10)Lx*invDur;Xp=Vc;if(Q6&&(Vc>=wake||Vc>=Th||Vc>=Jt||Vc>=.965))clearWave(Kr H4&&!Q6&&Vc>=wave&&Vc<.925&&Vc+.01<Th&&Vc+.009<Jt
){wave=Vc+.036;wake=Vc+.007;Zc amount=V5 Zc(1.8e6/Uv),60,520);Y1=1;k<N;k Kt a=Z3[Pn,b=Xu Zq Bm[a]<8||pivotRng.Z0(10)Ud C1=Ck[a]+L6[b]-Ca+Kw(W4 Zq C1<-.55*Tc)Zf pairA[np]=a;pairB[np]=b;paid[np++]=amount;SR[a*N+b]+=Zr(amount)<<17;Cb+=Zr(amount)<<19;}Q6=Jy Ly.Tz)Pd H4&&Vc>=Th&&Vc<.956&&!(Vd&16383)){Th+=.25;mirror(s,Hv,Zs);Ja=-1e20;Z4 invert=[](Z4 Qs Yb U7 Z5;Wb(U7,Pq;Vx)if(Qs[i]>=0)U7[Qs[i]]=i;copy_n(U7,N,Qs);};invert(hist);Yk<Y2 tau,drift.at);k++)invert(drift.lag[k])Pd H4&&Vc>=archStart&&!(Vd&(archEvery-1)))Xb<Xj 1,256/archEvery);j++)Uw+=arch(s,Hv,Vb,Uv,Lt)Zq H4&&dual.mode&&Vc>=dual.Xz&&Vc<.982&&!(Vd&(dual.every-1))&&dual.drive(s,Hv,pivotRng,Uv,Lt))++Uw;if(Hi&&Vc>=.08+U8.H2*.15)U8.L9(s)Zq Hi&&!(Vd&16383))Kz.observe(s,Vc)Zq Hi Y7!Hh&&Vc>=net.Yt){K4(Yg);Jn;}net.save(s,Vc)Pd Hi&&Vc>=Jt&&Vc<.975&&!U0){Jt+=.085;Zp b=K5;Za f=U3;net.solve(b,Z1,Pe,Hh-960)Kr U3>f+We&&U3-s.F()+Zw*W2>(Z2-1)*(K5.Xd-H7)*Xy){s=K5;if(H4){W2=0;Hv.Ww s);}}Ve N>=20&&(Vd&16383)Ll Y7!Vd||(Vd&Vf==0)J1;Ve Zs Y7 Cq)updateCoalitions(s,Vb)Zq Xq&&(Vd&4095)Ll Qk f=s.F(Kr f>Ja){peak=s;Ja=f;Ve(Vd&Vf==0){Y6.save(peak);Ja=-Z9;}Ve(Vd&511)Ll Qw=Jh Vd>>8)%N);rerank(s,u);rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,Zs);fillQ((u+1)%N,Zs)Pd Xq)Z2=Ui+initprice*K2*Xj Be,Ui-Vc/pEnd);Vk mu0>Be)Z2=Ui+mu0*Xj Be,Ui-1.2*Vc)Pd H4 Qk u=Vc/stopsoft;if(u>=Ui)Tg();Y0{if(Vd&&!W2)++Wk;if(Vd&&Cq){control=V5 control*exp(.10*(CH*.18-Wk/32.0)),.04,4.0);Wk=0 Zq!Hv.U4&&(Vd Vp)Ll)Hv.adjust(s);}Zw=Vg*.075*.25*control*pow(2.0/.075,u*u);}Ve adapt&&Vd&&Cq Qk rate=(Uw-X1)/8192.0;Za decay=Zs&&Xq?fade:0.01;Za Tf=factor*(Zs?1.2:Ui)*(Xq?0.019:0.003)*pow(decay,Vc*(1+curve*(1-Vc))*cooldown)Xe changes=0;Vx Yb&h=hist[Uq]],v=Ug(T2);changes+=h!=v;h=v;}Za goal=N*(1-exp(-kept*Tf*8192/N))Vm Bt=changes/(goal+.02)Zq Hi){Bt*=Kz.response;if(Vc>=startLag)Bt*=goalTune*drift.observe(s,tau,goal,changes,Tf,sens)Pd ema<0)ema=Bt;ema+=(Bt-ema)*rho;Za step=V5-K1*log(.025+live*ema+(1-live)*rate/(Tf+1e-6)),-.06,.06);adj=V5 adj+step,-1.8,Ui);X1=Uw;}Uv=Ui/(T0*pow(Tend/T0,Vc)*exp(adj));}Lj=recovery/Uv;V8 m;Za Wh=-Ph(Zs&&Vd%GRate==0 Y7!heatBath(J0,Uv,Z2,H4?Zw:0,Wh))Zf}Vk Zs&&(Vb.s>>60)<(Zr)mode Y7!((Vb.s&7)?braid(J0,Yy,C5):four(J0,Yy,C5)))Zf}Vk Zs&&Jh Vb.s>>60))<mode+fq Y7 Wm(Vb.s>>48&15)<chance Y7!fan(J0,Uv,Lt*Y2 10,W2),Wh))Zf}Vk!quick(J0))Zf}Vk!propose(J0,Zs)Ud d=Ub,1,Z2)Zq H4 Yb L8=Hv.Vw(m)Vm Jr=Hu;Z4 rescue=[&]Cn bump Y7 Xw||Xp<pivot)Zd;Za grant=Jr*(lose+Xp*Xp*ramp)Zq Xp>=Tb+.01&&d+grant<=bump&&Jh Vb.s>>34)&15)<freq Y7 d+grant+radiusW*Tc<=bump)Zd;Z4 C1=[&]Y4{if(a<0||b>=N)Zd 0.;Zc V4[b]Lb;Zd Ck[x]+L6[y]-Cc+(e Jm*Ko;}Vm opt=Xj{C1(V6-1,Jj),C1(V2,V6),C1(Jj-1,Tn)});grant=gateW*grant+grantW*opt;Ve d+grant>bump&&Y3,m)){W9=Xp>=Tb?layers:B5(Lk(s,Hv,m,d+Jr,Lt,W9)){++Uw Zq!W2)Yj}}}Zq d+Jr+Zw*L8<=0){rescue(0);Zf}Z4 U6=Xx x){Zd d+Jr<=Zw*x;}Xe Xo=Hv.Vn(s,m,L8,U6)Zq Xo==Zn::X7||U6(Xo)Y7!Xw&&Xp>=pivot Yb z0=Z3[V6],z1=Z3[Jj]Xe pay=Hv.U4?0:Hv.Xf[V6]*Hv.Xg(z0,V6+Tn-Jj)+Hv.Xf[Jj]*Hv.Xg(z1,V6);rescue(Zw*(pay-L8));}Zf Ve!(Xw==2?fourPrec(W5:Xw?K3(W5:Y3,m))Y7!Xw&&Zc(Vb.s>>50&15)<liftR&&lift(s,m,Hv,Jr,Lt,Vb)){Uw++Zq!W2)Yj}Zf Ve!Xw)turn(s,Hv,m,Xo);Y0{Vq;Hv.L9(s,m,Xo);}}Y0{if(d<0&&d+(Hu)<=0 Tq!Q5(W5)Zf Vq;}Uw++Zq!W2&&(d>0||H4||Z2!=Ui)&&H7<=B)Yj}clearWave();Tg();Yj Wu=0;}Ze uint16_t J6 B1;Vi Vo=0;Yd buildNetEdges(Y7!Hh){Vo=0;Zd;}U1)memset(J6[i],0,sizeof(uint16_t)*N)Uf r=0;r<Hh;++r){Zh X5*Qs=net.p[r];Yk+1<Hk)J6[Qs[k]][Qs[W3]++;}Vo=Hh;}Lm J7 Y4{if(a<0||b<0||a>=N||
b>=N||!Vo)Zd Be;Zd Y2 Ui,Za(J6[a][b])/Vo);}Ys Band{using U64=Zu;Ys Jb{U64 a,b;Jb operator&(Jb x)Ka{a&x.a,b&x.b};}Jb operator|(Jb x)Ka{a|x.a,b|x.b};}Yu mark(Pc){Ps|=Qd(k&63);}Yu del(Pc){Ps&=~(Qd(k&63))Wx Wi()Ka a?Y5(a):64+Y5(b)Wx pop(Y7 a Yb i=Y5(a);a&=a-1;Zd i Wx i=Y5(b)+64;b&=b-1;Zd i;}Yp has(Pc)Ka(Ps>>(k&63))&1 Wx Yv()Ka Bu(a)+Bu(b);}operator Yp()Ka a||b;}};Ze Jb Y8(Zc i){Zd{i<64?(Qd i)-1:~0ULL,i<=64?0ULL:(Qd(i-64))-1};}Ze V1 M=128,H=1<<16,W=1024,K=24;Ys Job{Zc at,to,early,late,Q7,X1,Wp,Z1;ll o,p;Jb Qh,pref;Pg Line{Jb rem,due;Zc tm,X1;Zr hash;Za Xh;Pg Ed{Za raw,f;Zr code;Zc src;Q8 Ju;Pg Back{Q8 father,Ju;}Xe Yy=244,degree=15,Js=112,cap=6;Za Qa=1.;Za fee=0.188,noise=.044,alpha0=.24,disp=.12;Zc cutbin[W*(K+8)]Vm margin=.11,bins=126;Za noise0[4096]Vm wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Z5={}Xe tries=5,land=2;Za breadth=1.04,capRange=.6,wide=1.4;Hn>select(B7 Yb n=Y2{N,126,Js/2+Zt(Js)}Kr Qf>=chance Yb Xz=Zt(N-n+1)Zq Zt(5)Ll)Xz=Zt(2)?0:N-n;Wb(brk,N,1);Zd{Xz,Xz+n}Wx Yv=Y2 land,(n+10)/11)Vm K9=Uo,cash Z5,Ki Z5;Zc Kp Z5,C8[2]Xe X2=N,Xi T3 i=1;i<N;i Kt a=Pp,b=Uq]Vm ev=Ca-Kw(W4;cash[i]=(ev-grip*(Ck[a]+L6[b]))/K9+mix*(Vo?J7(W4:U8.strength(W4);Kp[i-1]=i;}cash[0]=.5;Za g=1.e6;Zc Wi=Zt(N),Xv=Zt(N)Uf r=0;r<tries;r Kt i=1+Zt(Hx),a=Pp Xe num=Y2 J4[a],14)Zq!num Xt u=X6[a][Zt(num)]Xe j=Kk Zq!j||abs(j-i)<n/6||abs(j-i)>capRange*N Ud b=cash[i]+cash[j]+(Ck[a]+L6[u]-sv(a,u)*Yg+Kw(a,u))/K9;if(b<g)Wi=i,Xv=j,g=b;}C8[0]=Wi;C8[1]=Xv;Za fuzz=wobble*(.5+Qf)Vm w=wide*Y2 N,Xj n,Zc(n*(1+Qf))))Uf i=1;i<N;++i Yb d=N;Xb<Yv;j++)d=Y2 d,abs(i-C8[j]))Vm z=(d*Yv-.42*n)/w;Za near=z;Ki[i]=near+breadth*cash[i]-fuzz*Bp[Va Vp];brk[i-1]=0;}J5(Kp,Kp+n-1,Kp+Hx,[&]Y4{Zd Ki[a]<Ki[b];});Yk<n-1;k Kt i=Kp[k];X2=Y2 i,X2);Xi=Xj i,Xi);brk[i-1]=1;}X2=Pe,X2-1);Xi=Y2 N,Xi+1)Zq X2<n/6)X2=B5(N-Xi<n/6)Xi=N;Zd{X2,Xi};}Q8 slack[M][M]Xe Ha=0,tab[H]={},loc[H],own Z5,Jc[M],Uk;Zr Wg[M]Vm Xh[M][M],share[M],Q4[M],Wj,K9;ll po[M],pp[M]Xe pi[M];Job Ju[M];Ed C3[W*(K+8)];Line X0[W],after[W];Back route[M][W];Band(){RNG gen(212733)Zj Z4&x:Wg)x=gen.Yt();}Za w Y4 Zh{Zi e=Cb;Zd(e&Xn*Wj-(e Jm*Ko;}Yu prepare(B7,Zc l,Zc r,Yp Ty){K9=Uo;Wj=Yg*Kh;Zc m=0;Wb(own,Pq Uf i=l;i<r;Yb j=T2;Yz j<r&&!brk[j-1])++j;Job&z=Ju[m++];z.at=i;z.to=j;i=j;}Uk=m;if(Ty)Ta(Ju,Ju+m);po[0]=pp[0]=pi[0]=0;Z8<m;i++H6&z=Ju[i]Xe a=z.at,b=z.to;Zc low=0,Ja=N;Wo Qw=Xu;own[u]=i;low=Xj low,Kb-k+a);Ja=Y2 Ja,Ql-k+a);}z.Wp=b-a;z.early=Ty?r-Ja-z.Wp:low-l;z.late=Ty?r-low-z.Wp:Ja-l;z.o=Un;z.p=Ut Zq Ty)Qj(z.o,z.p);z.Q7=Z3[Ty?b-1:a];z.X1=Z3[Ty?a:b-1];po[T2]=po[i]+z.o;pp[T2]=pp[i]+z.p;pi[T2]=pi[i]+z.Wp;Jc[i]=i;}sort(Jc,Jc+m,Lv){Zd Ju[i].late<B9.late;});Z8<m;i++)Ju[Jc[i]].Z1=i;Zc Vw=l?Z3[l-1]:N,Yt=r<N?Z3[r]:N;Ju[m].X1=Ty?Yt:Vw;Ju[m].Q7=Ty?Vw:Yt;Z4 arc=[&]Y4{Zd Ty?w(b,a):w(W4;};Xc<=m;a++Qw=Ju[a].X1,b=a==m?0:a+1,v=Ju[b].Q7;Za z=arc(Kc;Q4[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(Ty?L6[u]-Ck[v]:Ck[u]-L6[v]))+alpha0*(Ty?L6[u]:Ck[u]));}Z8<=m;i++){Job&d=Ju[i];d.pref={};d.Qh={}Zq i<m)Y1=d.at;k<d.to;k Kt v=Xu;Zb a:(Ty?Bc[v]:Qh[v])H5 own[a]>=0&&own[a]!=i)d.Qh.mark(own[a]);}Za Qi[K]Xe nn=0,ind[K]Xe k=i==m?0:T2;Xb<=m;j++Qk Vn=arc(d.X1,B9.Q7)-Q4[j]+share[j?j-1:m]-share[i];Xh[Wn=Vn/K9;if(Vo&&j!=m&&j!=i&&j!=k Qk ns=Ty?J7(B9.Q7,d.X1):J7(d.X1,B9.Q7)Zq ns>0.01)Vn+=0.12*K9*ns;Ve j==m||j==i||j==k Ud z=Vn-disp*K9*(.014*abs(pi[k]-pi[j])+.2*Y2 4,Xj{0,B9.early-pi[k],pi[k]-B9.late}))Kr nn==degree&&Qi[nn-1]>=z Xt t=Y2 nn,degree-1);Yz t&&Qi[Po<z)Qi[t]=Qi[Po,ind[t]=ind[Po,--t;Qi
[t]=z;ind[t]=j;nn=Y2 nn+1,degree);}Xb<nn;j++)d.pref.mark(ind[j]);}}Yu scan(Zk,X8,Zc l,Zc r,Yp Ty,Za Te){prepare(s,Vb,l,r,Ty)Xe m=Uk;Z8<m;i Kt x=1000;Zb j=i;j<m;j++)slack[Wn=x=Y2 x,B9.late-pi[j]);}Jb rest={};Line*x=X0,*y=after;x[0]={Y8(m),Y8(m),0,m,0,0}Xe n=1,Zy=-1,ix=Tm Ja=1.e-12,low=-1.;Zc owner=0,id0=-1;Za ev=fee*K9*(.4+1.2*Qf),eta=noise*K9*1.7*Qf Vm inv=Qa*Xy/K9;ev/=K9;eta/=K9;Z8<4096;i++)noise0[i]=eta*Bp[Va Vp];Yk<m&&n;k++Pw Zc num=0;Ha++Xe C9[256]={}Vm floor=low-margin;Jb suffix={~Y8(k+1).a&Y8(m).a,~Y8(k+1).b&Y8(m).b};Xb<n;j++H6&t=x[j];Jb a=t.rem;Zc w=Jc[t.due.Wi()],expires=Ju[w].late,at=t.tm;if(expires<at Xt v=t.X1;Jb heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Xe gaps=heads.Yv();Jb Kq=(heads|Ju[v].pref)&a;Zc Bk=heads.Wi(Kr Bk+1<m&&a.has(Bk+1))Kq.mark(Bk+1)Zq expires==at)Kq={},Kq.mark(w);Yz Kq Yb i=Kq.pop();Z4&z=Ju[i]Zq z.early>at||z.late<at||(i!=w&&expires<at+z.Wp)||(z.Qh&a)Xt g=gaps+Zc(i&&a.has(i-1))+Zc(a.has(T2))-Ph(g>cap)Zf ll C=B5(i!=Bk){Jb b=a&Y8(i);Yz b Qw=b.Wi()Xe e;Cv{e=64;b.a=0;}}Y0{U64 Ws=(~b.b)&Wq(u-64));e=64+Y5(Ws);b.b&=Wq(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Za d=t.Xh+Xh[v][i]-C*inv;Jb tail=a;tail.del(i)Vm K2=B5(g<=4&&d>Ja-.72){Jb b=tail;Za sum=d;Zc U7=i,now=at+z.Wp;Yp legal=Jy Yz b Qw=b.Wi(),e;Cv{e=64;b.a=0;}}Y0{e=64+Y5((~b.b)&Wq(u-64)));b.b&=Wq(e-64));}Za join=Xh[U7][u];sum+=join;K2+=Xj-.28,join)Zq now-pi[u]>slack[u][e-1])legal=Zo now+=pi[e]-pi[u];U7=e-1;}sum+=Xh[U7][m];K2+=Xj-.28,Xh[U7][m]Kr legal&&sum>Ja)Ja=sum,Zy=H1;Ve tail.a==suffix.a&&tail.b==suffix.b Qk Xd=d+Xh[i][W3 Zq Xd>Ja)Ja=Xd,Zy=H1;}Zr h=t.hash^Wg[i]Xe b=(h+Wg[i]*13585u)Hw;Za fit=d+.45*K2-ev*g+noise0[Va&4095]Zq fit<floor&&n>Yy/2&&h!=0 Xt e;if(tab[b]==Ha&&C3[loc[b]].code==h&&C3[loc[b]].Ju==i){e=loc[b]Zq d<=C3[e].raw)Zf C9[cutbin[e]]--Hy tab[b]=Ha,loc[b]=e=num++Xe bin=84+Zc(V5(fit-low)*bins,-84.,171.));C9[bin]++;cutbin[e]=bin;C3[e]={d,fit,h,j,(Q8)i};}}Zc cap=Yy,Hb=255;Yz Hb>0&&cap>C9[Hb])cap-=C9[Hb--]Zq num>=Yy)low+=(Hb-84)/bins;Y0 low=Xj-2.5,low-.2);n=0;Xc<num&&n<Yy;a Kt b=cutbin[a]Zq b<Hb||(b==Hb&&--cap<0)Xt j=n++;Z4&c=C3[a]Xe i=c.Ju;Z4&z=Ju[i];Z4&t=y[j];t=x[c.src];route[k][j]={(Q8)c.src,(Q8)i};t.Xh=c.raw;t.rem.del(i);t.due.del(z.Z1);t.tm+=z.Wp;t.X1=i;t.hash=c.code;}Qj(x,y)Pd Zy>=0 Yb ids[M];ids[Zy]=id0;ix=owner;Y1=Zy-1;k>=0;k--H6 z=route[k][ix];ids[k]=z.Ju;ix=z.father;}Yz rest)ids[++Zy]=rest.pop();Z4 p=Z3;Zc a=Ty?r-pi[Zy+1]:l;Yk<=Zy;k++H6&z=Ju[ids[Ty?Zy-k:k]]Uf j=z.at;j<z.to;j++)p[a++]=Z3[j]Pd!X4(p))Zd;if(Uu>B)Qa=Y2 32.,Qa*1.35);Y0{Qa=Xj 1.,Qa*.91)Zq scoreF(p)>s.F()+1.e-12)s.Ww p),Yj}}}Yu apply(Zk,X8,Za Te){Yz Zv<Te H6[l,r]=select(s,Vb)Xe a=r-l;scan(s,Vb,l,l+a,Zt(2),Te);}}};Yd polish(Zk,Ln){Z7>firstSucc(N),lastPred(N);Yp Hc=Jy Yz Hc&&Zv<Z1){Hc=Zo Xc<N&&Zv<Z1;a++)Zb Wp=1;Wp<=4;Wp++)Zb dir=0;dir<2;dir++)Zb d=1;d<N;d++){V8 m;Xw=B5(dir==0){Ts=a+Wp;V2=Jj+d-1 Hy{Jj=a;V2=a+Wp-1;V6=a-d;Ve V6<0||V2>=N||Jj>V2)Xl Wr Zq Ub,1)>We&&Q5(W5){Vq;Hc=Jy}Ve Pj)Xl U1 Yb fs=N,lp=-1;Vl[Uq]])fs=Y2 fs,Vy)Uf u:Qh[Uq]])lp=Xj lp,Kk);firstSucc[i]=fs;lastPred[i]=lp;}Xc+2<N&&Zv<Z1;++a Yb x=Z3[a],cMax=Y2{Hx,hi[x],firstSucc[a]-1})Uf c=a+2;c<=cMax;++c Yb y=Z3[c]Zq lo[y]>a||lastPred[c]>=a)Zf V8 m{};Xw=1;Ts=-1;V2=c;deltaSwap(W5 Zq Ub,1)>We&&L5(W5){Vq;Hc=Jy Xl}}}}Yj}Yd Qm(Zp&Qb,Qx&Wf){Zp Qc;Qc.Ww Wf);Yp improves=Qb.Xd>B?Qc.Xd<Qb.Xd:Qc.Xd<=B&&Qc.F()>Qb.F()+We;if(improves&&X4(Wf)){Qb=Lq(Qc);Yq(Qb);}Cm mergeChains(Zk,X8,Zc X2,Zc Xi,Za Hd){Ys Chain{Z7>jobs,required;Zg<ll>U9{0};}Ul[
2];Z7>color(Pq,Qi(N,0)Xe X3=0;V9 run=1+Zt(6);Y1=X2;k<Xi;Yb Te=Y2 Xi,k+1+Zt(run))Zj;k<Te;++k Pb=Xu;Chain&c=Ul[X3];color[v]=X3;c Qe.Kv;Qi[v]=Zc(c Qe Yl);c.U9.Zm c.U9.Hf+Jk);}X3^=1;Ve Tt.Xr)Zd;Zb d=0;d<2;++d)Zb v:Ul[d]Qe Yb Bv=0;Vr)if(color[u]==1-d)Bv=Xj Bv,Qi[u]);Ul[d].required.Zm Bv);}V9 n0=Ul[0]Qe Yl,n1=Tt Yl,Ti=2*(n1+1);Vj Xm=-1e100;B3>dp((n0+1)*Ti,Xm);Zg<Zr char>Qu(dp Yl,0);V9 Vw=Ug(X2-1),after=Ug(Xi);Vj gainWeight=Qp+s.G);Z4 arc=Xx u,W6 gainWeight*sv(Kc Us(Kc;};dp[0]=dp[1]=0;Z8<=n0;++i)Xb<=n1;++j Yb Wa=i*Ti+2*j,k=X2+i+j;if(dp[Wa]==Xm&&dp[Wa+1]==Xm Xt prev0=i?Ul[0]Qe[i-1]:Vw,prev1=j?Tt[j-1]:Vw;ll Ci=L0+Yn[X2]+Ul[0].U9[i]+Ul[1].U9[j]Uf d=0;d<2;++d Yb h=d?j:i,other=d?i:j;Zh Chain&c=Ul[d]Zq h==Zc(c Qe Yl)||c.required[h]>other Xt v=c Qe[h]Zq k<V3||k>Vu Ud f0=dp[Wa]+arc(prev0,v),f1=dp[Wa+1]+arc(prev1,v)Xe dest=d?Wa+3:Wa+Ti;dp[Lp=Xj f0,f1)-Hd*Za(Ci*Ua)/B;Qu[Lp=f1>f0;}}Zc i=n0,j=n1,off=i*Ti+2*j;Zc d=dp[off+1]+arc(Tt.Hf,after)>dp[off]+arc(Ul[0]Qe.Hf,after);Z7>p=Z3;Y1=Xi-1;k>=X2;--k Yb U7=Qu[i*Ti+2*j+d];Hj=d?Tt[--j]:Ul[0]Qe[--i];d=U7;}Qm(s,p);Cm He(Zk,X8,Zc Yy,Zc maxRun,Za Hd,Ln){Ys Unit{Zc Bw,end,Bx,latest;ll U9,Z2;};Zg<Unit>Uk;Z7>owner(N);Xc<N;Yb b=Y2 N,a+1+Zt(maxRun));Unit u{a,b,0,N,Un,Ut}Uf h=a;h<b;++h Pb=Z3[h];owner[v]=Uk Yl;u.Bx=Xj u.Bx,V3-(h-a));u.latest=Y2 u.latest,Vu-(h-a));}Uk.Zm u);a=b;}V9 n=Uk Yl;Yy=Y2 Yy,n);V9 masks=1<<(Yy-1),Js=2*Yy,Wv=masks*Js;Vj Xm=-1e100;Z7>needed(n*Yy,0)Uf X0=0;X0<n;++X0)Zb t=0;t<Yy&&X0+t<n;++t){Zh Unit&u=Uk[X0+t]Uf h=u.Bw;h<u.end;++h)Zb p:Qh[Z3[h]]Yb idx=owner[p]Zq idx>=X0&&idx!=X0+t)needed[X0*Yy+t]|=1<<(idx-X0);}}Vj Wj=Qp+s.G);B3>link(n*(4*Yy+1));Xc<n;++a)Zb b=Pe,a-2*Yy);b<Y2 n,a+2*Yy+1);++b Yb x=Z3[Uk[a].end-1],y=Z3[Uk[b].Bw];link[a*(4*Yy+1)+2*Yy+b-a]=Wj*sv(x,y)Us(x,y);}B3>dp(Wv,Xm),Yt(Wv);Zg<Zr Q8>back((n+1)*Wv);Z7>Yv(masks),advance(1<<Yy)Uf m=1;m<masks;++m)Yv[m]=Yv[m>>1]+(m&1)Uf m=1;m<(1<<Yy);++m)advance[m]=(m&1)?1+advance[m>>1]:0;dp[Yy-1]T3 Jd=0;Jd<n;++Jd Y7(Jd&7)Ll&&Pj)Zd;fill(Yt.Ym,Yt.Qn,Xm)Uf m=0;m<masks;++m Yb X0=Jd-Yv[m]Zq X0<0||X0>=n Xt Je=m<<Ph(n-X0<Yy&&(Je>>(n-X0))Xt Qr=Uk[X0].Bw;ll Ci=L0+Yn[Qr]Uf Ws=Je;Ws;Ws&=Ws-1){Zh Z4&u=Uk[X0+Up(Ws)];Qr+=u.end-u.Bw;Ci+=u.U9 Wx Jv=((1<<Y2 Yy,n-X0))-1)&~Je Zj;Jv;Jv&=Jv-1 Yb t=Up(Jv),b=X0+t Zq(needed[X0*Yy+t]&~Je)||Qr<Uk[b].Bx||Qr>Uk[b].latest Xt combined=Je|(1<<t),Q9=advance[combined],dest=(combined>>(Q9+1))*Js+Yy+t-Q9;Za Zy=Xm;Zc Q4 T3 z=0;z<Js;++z Qk Ki=dp[m*Js+z]Zq Ki==Xm Xt a=X0+z-Yy;if(a>=0)Ki+=link[a*(4*Yy+1)+2*Yy+b-a]Zq Ki>Zy){Zy=Ki;Q4=m*Js+z;}Ve Zy==Xm)Zf Zy-=Hd*Za(Ci*Uk[b].Z2)/B;if(Zy>Yt[Lp){Yt[Lp=Zy;back[(Jd+1)*Wv+Lp=Q4;}}}dp.Qj(Yt)Wx z=max_element(dp.Ym,dp.Ym+Js)-dp.Ym Zq dp[z]==Xm)Zd;Z7>p(N)Xe end=N;Zb Jd=n;Jd>0;--Jd Yb X0=Jd-Yv[z/Js],idx=X0+z%Js-Yy;Zh Z4&u=Uk[idx];end-=u.end-u.Bw;Bl(Ls+u.Bw,Ls+u.end,p.Ym+end);z=back[Jd*Wv+z];}Qm(s,p);Cm exactBudget(Zk Y7 N>18||H7<=B)Zd;V9 Bs=1<<N;Zg<ll>Ci(Bs,L0),Zy(Bs,B+1);Zg<Zr char>Qu(Bs);Z7>Bv(N,0);Wz)Zb p:Qh[v])Bv[v]|=1<<p;Zy[0]T3 Vs=0;Vs<Bs;++Vs Y7 Vs)Ci[Vs]=Ci[Vs&(Vs-1)]+O[Up(Vs)]Zq Zy[Vs]>B Xt Qr=Pa(Vs)Uf X2=(Bs-1)^Vs;X2;X2&=X2-1 Pb=Up(X2)Zq(Bv[v]&~Vs)||Qr<V3||Qr>Vu)Zf ll Xd=Zy[Vs]+Ci[Vs]*Ua+Jk*POUT[v]Xe dest=Vs|(1<<v)Zq Xd<Zy[Lp){Zy[Lp=Xd;Qu[Lp=v;}}Ve Zy.Hf<=B){Z7>p(N)Xe Vs=Bs-1;Y1=Hx;k>=0;--k){Hj=Qu[Vs];Vs^=1<<Hj;}s.Ww p);Yj}}Jf smallSearch(Zk,Ln){Z7>Wf(N),Bv(N);Wz)Vr)Bv[v]|=1<<u;Zr visits=0;Yp stopped=Zo Z4 dfs=[&](Z4&&self,Pc,Zc Vs,ll Ci,ll Xd,Za g,Za e)->Yu{if((++visits&4095)Ll&&Pj)stopped=Jy if(stopped||
Xd>B)Zd;if(k==N Qk f=logq(g)-Za(Xd)/B-0.002*e;if(f>U3){s.Ww Wf);Yj}Zd;}Wz H5!(Vs&(1<<v))&&Vu<k)Zd;Wz Y7(Vs&(1<<v))||(Bv[v]&~Vs)||V3>k Xt X1=k?Wf[Pn:-1;Wf[k]=v;self(self,k+1,Vs|(1<<v),Ci+Jk,Xd+Ua*Ci+POUT[v]*Jk,g+sv(Pl,e+rv(Pl);}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;Cm exactWindowDP(Zk,Ln Y7 Pj)Zd;Zg<Z7>>C(N+1);Zg<ll>forcedO(N+1,L0)Xe maxC=0;Yk<=Hk){Wz Y7 Vu<k)forcedO[k]+=Jk;Vk V3<k&&Vu>=k)C[k].Kv;}maxC=Xj maxC,Wm C[k]Yl)Zq maxC>20)Zd;}Zg<Z7>>bitOf(N+1,Z7>(Pq);Yk<=Hk)Uc<Wm C[k]Yl;++b)Hm[C[k][b]]=b;Z4 solveLinear=[&]Cn Wj,Za Z2)->Z7>{Ys St{Zi Vs;X5 X1;Za Ki;Zc Qu;};Zg<Zg<pair<X5,X5>>>K8(N+1);Zg<Zg<St>>lay(2);lay[0].Zm{0u,-1,Be,-1});V1 HSIZE=1<<20,MAX_ST=24000;Zg<Zu>hkey(HSIZE,~0ULL);Z7>hval(HSIZE,-1),Tj;Tj.reserve(16384);Yk<Hk Y7(k&7)Ll&&Pj)Zd{}Xe By=0,Jw=-1;Z7>elig;Wz)if(V3<=k&&Vu>=k){elig.Kv Zq Vu==k Y7 Hm[v]>=0)By|=1<<Hm[v];Y0 Jw=v;}}Zc szK=Wm C[k]Yl,nextBit[22];Uc<szK;++b)nextBit[b]=bitOf[W3[C[k][b]];Ys EI{Zc v,ob,nb;Zi preq;};Zg<EI>einf;Zb v:elig){Yp blk=Zo Zi preq=0;Vr Y7 Ql<k Xt bu=Hm[u]Zq bu>=0)preq|=1u<<bu;Y0{blk=Jy Xl}Ve!blk)einf.Zm{v,Hm[v],bitOf[W3[v],preq});}Z4&curL=lay[k&1];Z4&Jx=lay[!(k&1)];Jx.clear()Uf Qr:Tj){hkey[Qr]=~0ULL;hval[Qr]=-1;}Tj.clear()Uf si=0;si<Wm curL Yl;++si){Zh St&st=curL[si];Zi missM=Ku By&~st.Vs;Zc nMiss=Pa(missM)+(Jw>=0?1:0)Zq nMiss>1)Zf ll Ci=forcedO[k];Zi mm=st.Vs,proj=0;Yz mm Yb b=Up(mm);mm&=mm-1;Ci+=O[C[k][b]]Xe nb=nextBit[b]Zq nb>=0)proj|=1u<<nb;}for(Zh Z4&ei:einf Pb=ei.v;if(ei.ob>=0&&((st.Vs>>ei.ob)&1u)Tq nMiss==1 Y7 Jw>=0 Y7 v!=Jw)Zf}Vk ei.ob<0||!((missM>>ei.ob)&1u))Zf Ve(ei.preq&~st.Vs)!=0)Zf Zi nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Vm lk=st.X1>=0?(Wj*sv(st.Pl Us(st.Pl):Be;Za nv=st.Ki+lk-Z2*Za(Ci*Ua+Jk*POUT[v])*Xy;Zu Wg=((Zu)nm<<10)|(Zu)(v+1)Xe h=Jh Wg*0x9e3779b97f4a7c15ULL)>>(64-20));Yz hkey[h]!=~0ULL&&hkey[h]!=Wg)h=(h+1)&(HSIZE-1)Zq hkey[h]==~0ULL){hkey[h]=Wg;hval[h]=Wm Jx Yl;Tj.Zm h);Jx.Zm{nm,(X5)v,nv,si})Hy{Zc ix=hval[h]Zq nv>Jx[ix].Ki){Jx[ix].Ki=nv;Jx[ix].Qu=si;}}}Ve Jx.Xr)Zd{}Zq Jx Yl>MAX_ST){J5(Jx.Ym,Jx.Ym+MAX_ST,Jx.Qn,[](Zh St&a,Zh St&b){Zd a.Ki>b.Ki;});Jx.U2(MAX_ST);}K8[W3.reserve(Jx Yl)Zj Z4&v:Jx)K8[W3.emplace_back(v.X1,v.Qu);}Z4&fin=lay[N&1]Zq fin.Xr)Zd{}Xe bi T3 i=1;i<Wm fin Yl;++i)if(fin[i].Ki>fin[bi].Ki)bi=i;Z7>ord(N)Xe ci=bi;Y1=N;k>=1;--k){ord[Pn=K8[k][ci].Wi;ci=K8[k][ci].Xv;}Zd ord;}Vm Z2=Ui;Zb it=0;it<5&&Zv<Z1;++it Qk Wj=Qp+(U0?s.G:K5.G));Z4 p=solveLinear(Wj,Z2)Zq p.Xr)Xl ll c=Uu Vm prevBest=U3;Qm(s,p)Zq c>B)Z2=Y2 1e6,Z2*2.5+0.5);Vk Z2>Ui)Z2=Xj Ui,0.5*(Ui+Z2));Vk it>=1&&fabs(U3-prevBest)<We)Xl}}Zc main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Vj TL=atof(envs("ROUTE_TL","4.75"));RNG Vb(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);readAll();N Pk;L0=Xs;B=Xs;Qv.U2(N);O.U2(N);Bb.U2(N);POUT.U2(N);Bd=0;Vx){Qv[i]=readReal();O[i]=Xs;Bb[i]=Xs;POUT[i]=Xs;Bd+=Qv[i];C0+=Bb[i]*L0+O[i]*POUT[i];}SR.assign(Zx)N*N,0)P1]=Y2 B2,100000u)P1]|=Y2 B2,1000u)<<17;Zc M Pk;Bc.W0,{});Qh.W0,{})Uf e=0;e<M;e++Qw Pk-1,v Pk-1;Bc[u].Kv;Qh[v].Zm u);}lo.U2(N);hi.U2(N);Vx){lo[i]Pk-1;hi[i]Pk-1;}U=Bd+100.0*(Hx);Xy=Ui/Cn)B;Pf;Vx)Ce}Vm maxRowS=0 Ky Qk m=0;Uc<N;b++)m=Xj m,sv(W4);maxRowS+=m;}L4=Xj Ui,Bd+0.7*maxRowS);toll=.15;slotPrices();K4(Ui/L4);Ux;Cr>Q2;Z7>edf=Ks[](Zc,W6 Vv(v);}Kr edf.Xr||!X4(edf)){Vz none(N,0);edf.clear();edfFrom(none,0,&edf);}Pm"edf",edf}Kr N>1)Pm"sidney",Q1(sidneyOrder(Y2 TL*0.14,Zv+0.55)))}Kr N>1)Pm"nn",Ks[](Zc X1,W6 X1<0?1e-9*Vv(v):wEdge(Pl
;})})Vm Qt=B5(N>1&&N<=600)Pm"cc",Q1(cycleCoverPath(Qt))}Kr N>10)jointSeeds(Q2,Vb,TL*0.13);Zp Jl;Yp have=Zo Za bestSeedF=-Z9;ll Wc=numeric_limits<ll>::Xj)Zj Z4&[name,p]:Q2 Y7!X4(p))Zf ll c=Uu Vm f=scoreF(p);Yp better=!have||(c<=B&&(Wc>B||f>bestSeedF))||(c>B&&Wc>B&&c<Wc)Zq better){Jl.Ww p);have=Jy bestSeedF=f;Wc=c;}Ve!have Y7!X4(edf))Zd 1;Jl.Ww edf);}Yq(Jl);Yp exact=N<=10&&smallSearch(Jl,TL*0.8)Zq N>=2&&!exact){exactBudget(Jl);exactWindowDP(Jl,Y2 TL*0.25,Zv+0.45)Kr Jl.Xd>B){He(Jl,Vb,7,1,1e10,TL*0.2)Uf Jo=0;Jo<8&&Jl.Xd>B&&Zv<TL*0.18;++Jo)mergeChains(Jl,Vb,0,N,1e6)Uf restart=0;Jl.Xd>B&&Zv<TL*0.96;++restart){Zp Tk=Jl;if(restart%3==1){Zh Z4&p=Q2[Zt(Q2 Yl)].Xv;if(X4(p))Tk.Ww p);}budgetPhase(Tk,Vb,Y2 TL*0.96,Zv+TL*0.065)Kr Tk.Xd<Jl.Xd)Jl=Lq(Tk)Zq Jl.Xd>B)He(Jl,Vb,7,1+Zt(5),1e10,TL*0.96);}}Yq(Jl);{Zc mobility=0;U1)mobility+=hi[i]-lo[i]Vm cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;anneal(Jl,Vb,TL*(N<50?.962:cutoff),.7);Jl=U0?Jl:K5;if(N>=50&&!U0 Qk tm=Zv Zq Hh)Cs.945,tm+TL*0.05));buildNetEdges()Vm preBF=U3;Ze Band w;w.apply(Jl,Vb,TL*.98)Zq Hh&&U3>preBF+We&&Zv<TL*.990){Jl=K5;Cs.992,Zv+TL*0.015),Pe,Hh-960));}}}Zp s=U0?Jl:K5;polish(s,TL*0.994)Zq!U0&&Zv<TL){s=K5;polish(s,TL);}}Qx&out=U0?Jl.p:K5.p;string buf Qg){buf+=to_string(out[Bf?Hx-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;}
