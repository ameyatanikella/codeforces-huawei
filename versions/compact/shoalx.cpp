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
#ifdef _WIN32
extern "C" __declspec(dllimport)int __stdcall GetProcessTimes(void*,void*,void*,void*,void*);static double processCPU(){uint64_t c=0,e=0,k=0,u=0;if(!GetProcessTimes((void*)(intptr_t)-1,&c,&e,&k,&u))return-1.0;return(double)(k+u)*1e-7;}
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
#define Yf s.pos
#define Yg Zb u=0;u<N;u++
#define Yh [505]
#define Yi Zk,Zh Move&m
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
#define Y0 else
#define Y1 Zb k
#define Y2 min(
#define Y3 precedenceBlock(s
#define Y4 (Zc a,Zc b)
#define Y5 recent
#define Y6 while(
#define Y7 ){if(
#define Y8 prefix
#define Y9 ;Zc
#define Xa sizeof(Zc)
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
#define Xl side
#define Xm impossible
#define Xn [&](Zc
#define Xo __builtin_ctzll
#define Xp value
#define Xq diff
#define Xr fraction
#define Xs mainPass
#define Xt empty()
#define Xu readInt()
#define Xv )Zf Zc
#define Xw second
#define Xx m.type
#define Xy Zz[k]
#define Xz INV_B
#define X0 start
#define X1 front
#define X2 last
#define X3 left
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
#define Vf }if(
#define Vg 131071)
#define Vh ;Za
#define Vi scale
#define Vj Ze Za
#define Vk Zh Za
#define Vl &65535
#define Vm Y0 if(
#define Vn delta
#define Vo netEdgeTotal
#define Vp applyMove(s,m)
#define Vq mask
#define Vr >>17)
#define Vs hi[v]
#define Vt smithRatio
#define Vu before
#define Vv Ya<N;i++
#define Vw accepted
#define Vx m.c
#define Vy Yf[v]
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
#define Uk depth
#define Ul coalBwd
#define Um units
#define Un chain
#define Uo Za Z3,Za Zv
#define Up Yn[b]-Yn[a]
#define Uq .001+38*Y2.01,Z5)
#define Ur invT
#define Us __builtin_ctz
#define Ut Zz[i
#define Uu prepareIncoming()
#define Uv -0.002*rv
#define Uw Yx[b]-Yx[a]
#define Ux fullCost(p)
#define Uy prevDepth
#define Uz makeCandidates()
#define U0 r.Z0
#define U1 IN[IP]==
#define U2 BEST.p.Xt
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
#define Wn Y1=a;k<b;k++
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
#define Q8 PREFN
#define Q9 alpha
#define Ja prior
#define Jb feasibleMove
#define Jc altered
#define Jd from
#define Je prev
#define Jf shift
#define Jg dueOrder
#define Jh layer
#define Ji selected
#define Jj Ze Ys
#define Jk Yb u
#define Jl m.dGi
#define Jm Zc((
#define Jn m.dEi
#define Jo O[v]
#define Jp cur
#define Jq gap
#define Jr alternatives(s);Uz;initQ(Zs);Uu
#define Js pass
#define Jt edgeScale
#define Ju extension
#define Jv span
#define Jw nextMerge
#define Jx available
#define Jy mustFresh
#define Jz nxtL
#define J0 Vx+1
#define J1 Zz.data()
#define J2 Xn i,Zc j
#define J3 s,Vc,m
#define J4 refreshValues(s);refreshBad(s)
#define J5 v=0;Y6 Xe v=v*10
#define J6 x=Zz[p1],y=Zz[p2
#define J7 nth_element
#define J8 short
#define J9 netEdgeFreq
#define Ka netStrength
#define Kb job
#define Kc Ze Z7
#define Kd Zh Yi
#define Ke Yc Zc
#define Kf Zh{Zd
#define Kg lo[u]
#define Kh u,v)
#define Ki r.Yu()
#define Kj Zj Zy i=0;i
#define Kk ;Zh Zi M=0x1FFFFu;Jl=Jm n1&M)
#define Kl 56&15)<activeP&&na)u=active[(
#define Km scal
#define Kn val
#define Ko Mask
#define Kp true;
#define Kq m.dC
#define Kr Yf[u]
#define Ks Y4{Zd(a<0||b<0)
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
#define Hp Xs&&Zs
#define Hq p[k]
#define Hr N;++k
#define Hs crossed[u]
#define Ht bitOf[k]
#define Hu pair<Zc,Zc
#define Hv b=0;b
#define Hw temp+(b-a)
#define Hx Yb p1=Vz,p2=Vx
#define Hy Ua m Zq!propose(J3)Uh d=Ue
#define Hz Za)Gi*0.001;E=(Za)Ei*0.001
#define H0 ;Jn=Jm n1 Vr+(n2 Vr+(n3 Vr
#define H1 Jn+=Jm t Vr+(z Vr)-Jm l Vr
#define H2 Wi>=0?Wi:coins[Vb&4095]/Ur
#define H3 win
#define H4 )Zq
#define H5 >>16
#define H6 N-1
#define H7 syncGE()
#define H8 ){Z4
#define H9 [i])
#define La (branch?Xw:Z1)
#define Lb seen
#define Lc soft
#define Ld Xh 0
#define Le ;}Y0
#define Lf s.Xb
#define Lg ]Zq v<0)Yc
#define Lh Yw,RNG&r,Ua&m
#define Li Kd Xj=Vx,lenA=b-a,lenB=c
#define Lj ANC_W
#define Lk indeg
#define Ll bid
#define Lm place
#define Ln fresh
#define Lo merit
#define Lp chainStep
#define Lq ==0
#define Lr Z6 Za
#define Ls Za Z2
#define Lt dest]
#define Lu )if(
#define Lv std::move
#define Lw refresh(s
#define Lx Zz.Ym
#define Ly Z3,Zv
#define Lz Zc(PIN H9,X5(lo H9,X5(hi H9
#define L1 Hk w=Ld,Xh LOK[j]-sh,HIK
#define L2 tableQ[u]
#define L3 -Jm o1 Vr+(o2 Vr+(o3 Vr
#define L4 Qj-Vz,y=J0-Qj,t Yh Zq x
#define L5 Zq t>Z2)Xk Za Vd=(t-X0)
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
#define Ty Un[1]Qd
#define Tz V7(rem[v]
#define T1 w[Zx)a*n+nxt
#define T2 y==x||y==x+1
#define T3 ;mx=Xh mx,w);sum+=w*Xc
#define T4 rev
#define T5 -Yn
#define T6 i+1
#define T7 BADA[U0(Wr)]
#define T8 p+x,Xa*y)
#define T9 s.W8(Vz,Vx);
#define Ba res[x]+Ll[y]
#define Bb SR[Zx)a*N+b]
#define Bc Jl+=Jm t&Vg+(z&Vg)-Jm
#define Bd Qsum
#define Be 0.0
#define Bf mirrored
#define Bg canBeAdj
#define Bh priority
#define Bi incoming
#define Bj smithWithin
#define Bk PREF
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
#define B1 Zb v
#define B2 -Yx
#define B3 Yh Yh
#define B4 readMilli()
#define B5 Zg<Za
#define B6 0;Zc
#define B7 indexRows()
#define B8 Yw,X8
#define B9 BESTV[a]
#define Ca sv(W3*Z5
#define Cb Zl[a][b]
#define Cc Xj=m.j,d=J0
#define Cd w=0;w<W;w++
#define Ce Qq;Zd Ba-Qp+(e Qz}Vh
#define Cf data0[i]={Zc(O H9,Lz
#define Cg i=H6;i>=0;i--Jk=topo
#define Ch Kj<q Yl;i++)for(Z4&e
#define Ci t,Xa*x)Le{Qr(t,T8 Qy
#define Cj ctx
#define Ck add
#define Cl ans
#define Cm }Yd
#define Cn (Za
#define Co skipWs()
#define Cp V9[v]
#define Cq &&Qn>=4
#define Cr (Ve&8191)Lq
#define Cs Zg<pair<string,Z7>>
#define Ct net.solve(Jp,Y2 TL*
#define Cu ++Js){U4 Qi Z1=-1e6
#define Cv e.cap>Wg&&lvl[e.to]
#define Cw Jm o1&M)+(o2&M)+(o3
#define Cx [i]-res[j]:Xc[W6-Ll
#define Cy Yc Xx=2;Tx=b;Vx=d-1
#define Cz ;Bc l&Vg+(h&Vg);H1+
#define C0 anchorCost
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
#define Pb ;Vf
#define Pc propagateWindows()
#define Pd 0;if
#define Pe };Yp
#define Pf 1;if
#define Pg w.Y8
#define Ph Zw>=Z2
#define Pi =Wm Xu
#define Pj X2,v)
#define Pk Q7.Zm{
#define Pl k-1]
#define Pm t-1]
#define Pn Ut-1]
#define Po w.Vn(s
#define Pp (k<64?a:b)
#define Pq ready.push({Vs,v})
#define Pr *Xz,-0.5*Vi,2.0*Vi
#define Ps Y7!(k&3)&&Zw>Tk)Xk
#define Pt p=J1+Vz,x=L4<y){Qr
#define Pu x=Js%2?Ll[i]:res[i
#define Pv ;Zi l=sr(x,v),h=sr
#define Pw ,z=sr(y,v)Cz(h Vr)
#define Px j L1[j]+sh))T3[j];
#define Py Kj<Zx)N*N;i++)SR[i
Yp RNG{Zu s;explicit RNG(Zu x):s(x?x:88172645463325252ULL){}Zu Yu(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Za uni(){Zd(Yu()>>11)*(Uj/9007199254740992.0)Wo Z0(Zc n){Zd Wm(((Yu()Wx*(Zu)Kx n)Wx;}};Ze Zh char*envs(Zh char*k,Zh char*d){Zh char*v=getenv(k);Zd v?v:d;}Ze V1 IN;Ze Zy IP=0;Yd readAll(){IN.U5(1<<22);Zy Wq=0 Zj;;Y7 Wq==IN Yl)IN.U5(IN Yl*2);Zy r=fread(IN.data()+Wq,1,IN Yl-Wq,stdin)Zq r==0)Xk Wq+=r;}IN.U5(Wq);IN.Zm 0);Cm Co{Y6 IN[IP]&&(U1' '||U1'\n'||U1'\r'||U1'\t'||U1'\v'||U1'\f'))IP++;}Ze ll Xu{Co;ll J5+Ug;Zd v;}Ze Zi B4{Co;Zi J5+Kx Ug;v*=1000;if(U1'.'){IP++;Zi Vi=100;Y6 Xe{v+=Vi*Kx Ug;Vi/=10;}}Zd v;}Vj readReal(){Co Vh J5+Ug Zq U1'.'){IP++Vh f=0.1;Y6 Xe{v+=Ug*f;f*=0.1;}}Zd v;}Va N;Ze ll L0,B;Ze B5>Qv;Ze Zg<ll>O,L7,POUT;Ze Zg<Zi>SR;Ze Zg<Z7>>K2,V9;Kc>lo,hi;Vj Bd,U;Z6 Zi sr Ks?0u:Bb;}Lr sv Ks?Be:Cn)(Bb&0x1FFFFu)*0.001;}Lr rv Ks?Be:Cn)(Bb Vr*0.001;}Lr logq(Za G){Zd U==0?Be:log(Xh Bd+G,Wg));}Vj Xz=Uj;Lr dlogqFast(Za G,Za invQG,Za dG Y7 U==0)Zd Be;if(invQG>Uj||Bd+G+dG<Uj)Zd Tr+dG)-Tr)Vh x=dG*invQG;if(x>=0.05||x<=-0.05)Zd Tr+dG)-Tr);Zd x*(Uj-x*(0.5-x*(Uj/3.0-x*0.25)));}Lr fastAccept(Za z Qi zc=z>-20.0?z:-20.0;zc=zc<Be?zc:Be;int32_t Q5=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Qr(&r,&Q5,sizeof r)Vh v=z>-20.0?Cn)r:Be;Zd z>=Be?Uj:v;}Jj Bf;Ze ll C0;Ze ll fullCost(Qx&p){ll Cj=0,c=C0;Zb a:p){c+=L7[a]*Cj;Cj+=O[a];}Zd c;Cm fullGEi(Qx&p,ll&Gi,ll&Ei){Gi=Ei=0;Yk+1<N;k++){Zi v=SR[Zx)Hq*N+p[W2];Gi+=v&0x1FFFFu;Ei+=v>>17;}Cm fullGE(Qx&p,Za&G,Za&E){ll Gi,Ei;fullGEi(p,Gi,Ei);G=(Hz;}Vj scoreF(Qx&p Qi G,E;fullGE(p,G,E);Zd Tr)-Cn)Ux/Cn)B-0.002*E;}Jj X4(Qx&p Y7(Zc)p Yl!=N)Yc Z7>Qs(N,-1)Qf Y7 Hq<0||Hq>=N||Qs[Hq]!=-1)Yc Qs[Hq]=k;}Ye{if(Qs[u]<Kg||Qs[u]>Qk)Yc Zb U3)if(Qs[u]>=Qs[v])Yc}Yt}Yp Data{Zc o,p;X5 e,l;};Ze Data data0 Yh;Kc>topo;Va Lj=0;Ze Zg<Zu>L8,L9;Wl isAnc Y4{Zd(L8[Zx)a*Lj+(b>>6)]>>(b&63))&1ULL;}Wl hasInter Y4{Zh Zu*da=&L9[Zx)a*Lj],*ab=&L8[Zx)b*Lj]Yz w=0;w<Lj;++w)if(da[w]&ab[w])Yt Yc}Wl Bg Y4{Zd a!=b&&!isAnc(W3&&Xh lo[a]+1,lo[b])<=Y2 hi[a]+1,hi[b])&&!hasInter(W3;Cm Pc{Z7>Lk(N,0);Ye Zb U3)Lk[v]++;topo.clear();Z7>st;Ye if(!Lk[u])st.Zm u);Y6!st.Xt Jk=st.Hm;st.pop_back();topo.Zm u)Yz U3 Lu--Lk[v]Lq)st.Ky Wo W=(N+63)/64;Lj=W;Zg<Zu>desc(Zx)N*W,0),anc(Zx)N*W,0)Yz Cg[i]Yz U3){desc[Zx)u*W+v/64]|=Qc(v%64)Yz Cd)desc[Zx)u*W+w]|=desc[Zx)v*W+w];}}Vv C9=topo[i]Yz u:Cp){anc[Zx)v*W+u/64]|=Qc(u%64)Yz Cd)anc[Zx)v*W+w]|=anc[Zx)u*W+w];}}L8=anc;L9=desc;Z4 members=[&](Zh Zg<Zu>&bs,Zc u){Z7>out;Zb Cd){Zu x=bs[Zx)u*W+w];Y6 x Yb b=Xo(x);out.Zm w*64+b);x&=x-1;}}Zd out;}Yz round=0;round<4;round++){Ys Kt=Zp Zb Cg[i];Z7>d=members(desc,u)Zq d.Xt)Zf Z7>hs;B1:d)hs.Zm Vs);sort(hs.Ym,hs.Qm)Y9 Z1=Qk Zj Zy k=0;k<hs Yl;k++)Z1=Y2 Z1,hs[k]-Wm(k+1)H4 Z1<Qk){Qk=Z1;Kt=Kp}}Vv C9=topo[i];Z7>a=members(anc,v)Zq a.Xt)Zf Z7>ls;Zb u:a)ls.Zm Kg);sort(ls.rbegin(),ls.rend())Y9 Z1=V5 Zj Zy k=0;k<ls Yl;k++)Z1=Xh Z1,ls[k]+Wm(k+1)H4 Z1>V5){V5=Z1;Kt=Kp}Vf!Kt)Xk}}Jj edfFrom(Zh V1&Ta,Zc X0,Z7>*out=nullptr){Z7>Lk(N,0);Ye if(!Ta[u])Zb U3)Lk[v]++;Zg<Z7>>K3(N+1);priority_queue<Hu>,Zg<Hu>>,greater<Hu>>>ready;Z4 release=Xn v,Pa Y7 V5<=k)Pq;Y0 K3[V5].Ky;};Ye if(!Ta[u]&&Lk[u]Lq)release(u,X0)Yz k=X0;k<N;k++){B1:K3[k])Pq;K3[k].clear(H4 ready.Xt)Yc Z4[h,v]=ready.top();ready.pop(H4 h<k)Yc if(out)out->Ky Yz w:K2[v]Lu--Lk[w]Lq)release(w,k+1);}Yt}Hn Priority,class OnPick>Kc>Tb(Priority Bh,OnPick onPick){Z7>Bi(N),due(N),Wh;V1 Ta(N);Wy){Bi[v]=Cp Yl;++due[Vs];}Yk<Hr Yb Yq=0,cut=k Zj;cut<N;++cut){Yq+=due[cut]Zq Yq>=cut-k+1)Xk
}Zc Z1=-1,X2=k?Wh.Hm:-1;Za Xp=-Z8;Wy Y7 Ta[v]||Bi[v]||V5>k||Vs>cut||Vs<k Uh x=Bh(Pj Zq x>Xp){Z1=v;Xp=x;}Vf Z1<0)Zd{};Wh.Zm Z1);Ta[Z1]=1;--due[hi[Z1]]Yz v:K2[Z1])--Bi[v];onPick(Z1);}Zd Wh;}Kc>Kw Zh function<Za(Zc,Zc)>&Bh){Zd Tb(Bh,[]Wm{});}Kc>Q6(Qx&desired){Z7>Qg(N)Qf)Qg[desired[k]]=k;Zd Kw Xn,W5-Cn)Qg[v];});}Vj Tc=Uj;Lr wEdge Y4{Zd sv(W3-0.002*Tc*rv(W3;}Vj Vt(W5 Jo==0?1e18:Cn)Uc/Cn)Jo;}Yp Dinic{Yp E{Zc to;Za cap;Zc T4;};Zg<Zg<E>>g;Z7>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Yv Ck(Zc a,Zc b,Za c){g[a].Zm{b,c,Wm g[b]Yl});g[b].Zm{a,0,Wm g[a]Yl-1});}Ys bfs(Zc s,Zc t){fill(lvl.Ym,lvl.Qm,-1);lvl[s]=0;Z7>q{s}Ch:g[q[i]]Lu Cv<0){lvl[e.to]=lvl[q[i]]+1;q.Zm e.to);}Zd lvl[t]>=0;}Za dfs(Zc v,Zc t,Za f Y7 v==t)Zd f;Zb&i=it[v];i<Wm g[v]Yl;i++){E&e=g[v][i]Zq Cv==lvl[v]+1 Qi d=dfs(e.to,t,Y2 f,e.cap)H4 d>Wg){e.cap-=d;g[e.to][e.T4].cap+=d;Zd d;}}}Zd 0;}Za K4(Zc s,Zc t Qi f=0;Y6 bfs(s,t)){fill(it.Ym,it.Qm,0);Y6 Za d=dfs(s,t,1e300))f+=d;}Zd f;}V1 sourceSide(Zc s){V1 Lb(g Yl,0);Z7>q{s};Lb[s]=1 Ch:g[q[i]]Lu e.cap>Wg&&!Lb[e.to]){Lb[e.to]=1;q.Zm e.to);}Zd Lb;}};Kc>Bj(Zh V1&inSet){Z7>X3(N,0);V7(inSet[v])Q3)if(inSet[u])X3[v]++;priority_queue<pair<Za,Zc>>pq;V7(inSet[v]&&!X3[v])pq.push({Vt(v),-v});Z7>out;Y6!pq.Xt C9=-pq.top().Xw;pq.pop();out.Ky Yz w:K2[v]Lu inSet[w]&&--X3[w]Lq)pq.push({Vt(w),-w});}Zd out;}Kc>sidneyOrder(Ls){V1 rem(N,1)Y9 K5=N;Z7>out;Y6 K5>0&&Zw<Z2){Z7>avail;Tz){Ys ok=Kp Q3)if(rem[u]){ok=Zp Xk}if(ok)avail.Ky Wo zero=-1;B1:avail)if(Jo==0){zero=v;Xk}if(zero>=0){out.Zm zero);rem[zero]=0;K5--;Zf}Zc bestV=avail[0]Yz v:avail)if(Vt(v)>Vt(bestV))bestV=v;V1 A(N,0);A[bestV]=1;Za K6=Vt(bestV),Vi=1;Tz)Vi+=Uc+K6*Jo Yz iter=0;iter<40;iter Hk s=N,t=N+1;Dinic d(N+2)Vh Qs=0;Tz Qi w=Uc-K6*Jo Zq w>0){d.Ck(s,v,w);Qs+=w;}Vm w<0)d.Ck(v,t,-w)Yz u:Cp Lu rem[u])d.Ck(v,u,1e300);}Za f=d.K4(s,t)Zq Qs-f<=1e-9*Vi)Xk V1 Xl=d.sourceSide(s),C(N,0)Vh sp=0,so=B6 cnt=0;Tz&&Xl[v]){C[v]=1;sp+=Uc;so+=Jo;cnt++Pb!cnt||so<=0)Xk Za nl=sp/so;if(nl<=K6*(1+Wg))Xk K6=nl;A=C;}Z7>part=Bj(A)Yz v:part){out.Ky;rem[v]=0;K5--;}Vf K5>0)B1:Bj(rem))out.Ky;Zd out;Cm jointSeeds(Cs>&Q7,X8,Ls){Zg<ll>extra(N*N),initial(N);Yo++u)Wy){ll inversion=Xh 0LL,Jo*L7[u]-O[u]*Uc);extra[u*N+v]=inversion;initial[v]+=inversion;}Vk prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zj Za Z3:prices Y7 Zw>Z2)Xk Z4 K7=initial;Z4 Xp=Xn X2,W5 wEdge(Pj/Tc-Z3*Za(K7[v])/B+0.04*Qe/N;};Z4 picked=Xn u){Wy)K7[v]-=extra[u*N+v];};Z4 Wh=Tb(Xp,picked)Zq X4(Wh))Pk"joint",Lv(Wh)});}}Kc>assignment(Zh B5>&w,Zc n,Za sign){Vk INF=Z8;B5>u(n+1,0),v(n+1,0),minv(n+1);Z7>p(n+1,0),way(n+1,0);V1 used(n+1)Yz i=1;i<=n;i++){p[0]=i;Zc j0=0;fill(minv.Ym,minv.Qm,INF);fill(used.Ym,used.Qm,0);do{used[j0]=1;Zc i0=p[j0],j1=Ts Vn=INF;Vk*Qt=&w[Zx)(i0-1)*n]Yz j=1;j<=n;j++Lu!used[j]Qi Jp=sign*Qt[j-1]-u[i0]-v[j]Zq Jp<Tu){Tu=Jp;way[j]=j0;Vf Tu<Vn){Vn=Tu;j1=j;}}Xi<=n;j++Lu used[j]){u[p[j]]+=Vn;v[j]-=Vn Le Tu-=Vn;j0=j1;}Y6 p[j0]!=0);do{Zc j1=way[j0];p[j0]=p[j1];j0=j1;}Y6 j0);}Zd p;}Kc>cycleCoverPath(Za&Qu Yb n=N+1;Vk FORBID=-1e7;B5>w(Zx)n*n,FORBID)V8 a++)Zb Hv<N;b++Y7!Bg(W3)Zf w[Zx)a*n+b]=wEdge(W3;}Z9 v++Y7 V5==0)w[Zx)N*n+v]=Pd(Vs==H6)w[Zx)v*n+N]=0;}Z4 p=assignment(w,n,-1);Z7>nxt(n)Yz j=1;j<=n;j++)nxt[p[j]-1]=j-1;Qu Q2 Ud<n;a++)Qu+=T1[a]];Z7>cyc(n,-1);Z4 label=[&](){fill(cyc.Ym,cyc.Qm,-1)Y9 c Q2 s=0;s<n;s++Lu cyc[s]<0 Yb x=s;Y6 cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;}Zd c;}Y9 ncyc=label();Y6 ncyc>1 Qi Z1=-Z8;Zc ba=-1,bb=-1;Zb Ud<n;a++Qi wa=T1[a]]Yz b=a+1;b<n;b++Lu cyc[a]!=cyc
[b]Qi g=T1[b]]+w[Zx)b*n+nxt[a]]-wa-w[Zx)b*n+nxt[b]]Zq g>Z1){Z1=g;ba=a;bb=b;}}}Qh(nxt[ba],nxt[bb]);ncyc=label();}Z7>path;Zb x=nxt[N];x!=N;x=nxt[x])path.Zm x);Zd path;}Yp Zr{Z7>p,Qs;Zg<ll>PO,PP;ll Xb=0,Gi=0,Ei=Ts G=0,E=0,invQG=Uj;Yv H7{G=(Hz;invQG=(Bd+G>=Uj)?(Uj/(Bd+G)):2.0;}Yv Ww Qx&perm){p=perm;Qs.Wz,0);PO.Wz+1,0);PP.Wz+1,0);W8(0,H6);Xb=Ux;fullGEi(p,Gi,Ei);H7;}Yv W8(Zc a,Zc c){Y1=a;k<=c;k++){Qs[Hq]=k;PO[W2=PO[k]+O[Hq];PP[W2=PP[k]+L7[Hq];}}Za F()Kf Tr)-Cn)Xb*Xz-0.002*E Wo at(Pa)Kf(k<0||k>=N)?-1:Hq;}Pe Ua{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z6 Yv deltaBlock(Yw,Ua&m Xj=Vx;Zc pa=V4(a-1),x1=Zz[a],xb=Zz[b-1],y1=Zz[b],yc=Zz[c],nc=V4(c+1);Zi o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Kk+(n2&M)+(n3&M))-Cw&M))H0)L3);ll OA=Up,PA=Uw,OB=Yn[c+1]T5[b],PB=Yx[c+1]B2[b];Kq=OB*PA-OA*PB;}Wl precedenceBlock(Li-b+Pf(lenA<=lenB){Wn)Zb y:K2[Xy]Yb q=Yf[y]Zq q>=b&&q<=c)Yc}}Y0{Y1=b;k<=c;k++)Zb x:V9[Xy]Yb q=Yf[x]Zq q>=a&&q<b)Yc}}Yt}Wl feasibleBlock(Li-b+1;Wn)if(k+lenB>hi[Xy])Yc Y1=b;k<=c;k++Lu k-lenA<lo[Xy])Yc Zd Y3,m);}Z6 Yv applyBlock(Yi Yb*Pt(t,p,Xa*x)Qy,T8;Qr(p+y,Ci+y,p,Xa*x);Qr(p,t,Xa*y);}T9}Z6 Yv deltaSwap(Yw,Ua&m Hx;Zc J6],a=V4(p1-1),b=Zz[p1+1],c=Zz[p2-1],d=V4(p2+1);Zi o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Kk+(n2&M)+(n3&M)+(n4&M))-Cw&M)+(o4&M))H0+(n4 Vr)L3+(o4 Vr);ll OM=Yn[p2]T5[p1+1],PM=Yx[p2]B2[p1+1];Kq=(O[y]-O[x])*PM+O[y]*L7[x]+OM*L7[x]-O[x]*L7[y]-OM*L7[y];}Wl K8(Kd Hx,J6]Yz z:K2[x]Yb q=Yf[z]Zq q>p1&&q<=p2)Yc}Zb z:V9[y]Yb q=Yf[z]Zq q>=p1&&q<p2)Yc}Yt}Wl Td(Kd Hx,J6]Zq hi[x]<p2||lo[y]>p1)Yc Zd K8(W4;}Z6 Yv applySwap(Yi){Qh(Zz[Vz],Zz[Vx]);T9}Z6 Zc pickDist(X8 Y7 N<=1)Zd 1;Zu r=Vb;Zi hi32=Kx(r Wx,lo32=Kx r;Zc lim=(lo32<3435973837u)?Y2 H6,12):(H6);Zd 1+Wm(((Zu)hi32*Kx lim)Wx;}Ze Zg<Z7>>X6;Kc>Bk,Q8;Vj res Yh,Ll Yh,Xc B3,Q9,bPrice,Te;Va Uk;Vj tax B3,toll;Ze ll prof B3;Va lowP Yh,highP Yh;Yd slotPrices(){Yg Yb l=0,n=0;ll a Yh;V7(u!=v Y7 isAnc(Kh||Vs<=Kg)++l;Vm!isAnc(v,u)&&V5<Qk)a[n++]=Jo*L7[u]-O[u]*Uc;}sort(a,a+n);ll*p=prof[u];p[l]=0;Yk<n;++k)p[l+W2=p[l+k]+a[k]Y9 x=lowP[u]=Xh l,Kg),y=highP[u]=Y2 l+n,Qk);ll Bl=*min_element(p+x,p+y+1)Yz k=x;k<=y;k++)Hq-=Bl;}Ye Z9 v Hk l=Xh lowP[u],lowP[v]-1),r=Y2 highP[u],highP[v]-1)Zq l>r){Tt=1e5;Zf}Z4 f=Xn k){Zd prof[u][k]+prof[v][W2;};Y6 l<r Yb m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Y0 r=m;}Tt=Xz*f(l);}Cm K9(Za t){Q9=.72;bPrice=.55;Te=.48;Uk=4;Yo++u)Wy)Xc[Wf=Bg(Kh?sv(Kh*t-Kz(Kh-toll*Tt:-1e9;Zb Js=0;Js<Uk;Cu,Xw=Z1;Xi<N;++j Qi q=Js%2?Xc[j]Cx[j]Zq q>Z1)Xw=Z1,Z1=q;Vm q>Xw)Xw=q;Vf Xw<-10)Xw=Z1<-10?0:Z1;Za&Pu];x=.55*x+.45*(bPrice*Xw+(1-bPrice)*Z1);}}Cm alternatives(Yw){Zb Js=0;Js<2;Cu;Xi<N;++j Y7 Yf[Js%2?i:j]==1+Yf[Js%2?j:i]Uh q=Js%2?Xc[j]Cx[j];Z1=Xh q,Z1)Pb Z1<-10 Uh&Pu];x=(x+Z1)*.5;}}Cm Uz{X6.Wz,{})V8++a H8&Qt=X6[a]Yz Hv<N;++b)if(Bg(W3)Qt.Zm b)Y9 Yq=Y2 24,Zc(Qt Yl));partial_sort(Qt.Ym,Qt.Ym+Yq,Qt.Qm,Xn x,Zc y){Zd Xc[a][x]-Q9*Ll[x]>Xc[a][y]-Q9*Ll[y];});Qt.U5(Yq);}Bk.assign(Zx)N*24,0);Q8.Wz,0)V8++a){Q8[a]=Wm X6[a]Yl;Bm(X6[a].Ym,X6[a].Qm,Bk.Ym+Zx)a*24);}}Yp LinkHistory{Zc Yu Yh[16];Zn char C1 Yh[16][16],options Yh[16];Yv B7{Vv)Xi<Yq;j Hk n=0;Yk<Yq;k++Lu Yu[i][k]>=0&&Yu[i][k]!=Yu[W6)C1[W6[n++]=k;options[W6=n;}}Zc alternative(Zc i,Zc j,Zn C2 Yb n=options[W6;Zd n?C1[W6[(C2*n)>>8]:j Wo Yq=0,slot=0;Yv save(Yw){U4)Yu[Ut]][slot]=V4(T6);slot=(slot+1)&15;Yq=Y2 Yq+1,16);B7;}};Ze LinkHistory Y5;Va V2 Yh,Ul Yh;Va Bn Yh,active Yh,na;Va rare,activeP;Vj conf,Ja;Yd updateCoalitions
(B8 Y7 N<4)Zd;Vj ev Yh,tmp Yh;Ya+1<N;++i Yb a=Ut],b=Ut+1];ev[i]=Ca Uv(W3 Y9 freq=0;Xi<Qn;j++)freq+=Y5.Yu[a][j]==b;Bn[a]=freq;ev[i]+=conf*(.001+40*Z5)*freq/16.;tmp[i]=ev[i];}na=0;Bn[Zz.Hm]=0;Xi<N;j++Lu Bn[j]<rare)active[na++]=j;Zc qidx=((H6)*58)/100;J7(tmp,tmp+qidx,tmp+(H6))Vh thr=tmp[qidx]Y9 X0=0;U4 Y7 T6==N||ev[i]<thr||i-X0+1>=16||!Zt(16)){Y1=X0;k<=i;++k){V2[Xy]=i-k+1;Ul[Xy]=k-X0+1;}X0=T6;}}}Va BADA Yh,Wr=0;Vj BESTV Yh;Yd refreshBad(Yw){Ze pair<Za,Zc>Uf Yh;Zc n=0;Yk+1<Hr Yb a=Xy,b=Zz[W2 Vh v=Ca Uv(W3;Uf[n++]={v-Xh v,B9)-Te*Ll[b],a};}Wr=Xh 1,Y2 n,N/10));J7(Uf,Uf+Wr-1,Uf+n);Ya<Wr;++i)BADA[i]=Uf[i].Xw;}Jj propose(B8,Ua&m,Zn Zs=0){Zu r0=Vb;Zi b0=Kx(r0 Wx,b1=Kx r0;if(N>=5&&b0<(Zs?3650722201u:2018634629u)Yb x=Wm(((Zu)b1*Kx N)Wx,y;{Ub xb=Yf[BADA[((b1 H5)*Kx Wr)H5]],msk=-Wm((Wr!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}Ub px=Zz[x];Zh Zi cs=Y2 Zs?Zs:24u,Kx Q8[px]);Zu r1=Vb Y9 prefDir=Pd(Zs Cq&&(r1 Wx<1073741824u C9=Y5.Yu[px][Zt(Qn)Lg y=Vy;}Vm!cs||Kx(r1 Wx<687194767u)y=Wm(((Zu)Kx r1*Kx N)Wx;Y0{Zi k1=1u+Kx(((Zu)Kx r1*cs)Wx Y9 entry=Bk[Zx)px*24+Zt(Wm k1)];y=Yf[entry&0xFFFF];prefDir=entry H5;Vf T2)Yc Zu r2=Vb Y9 glim=(Zs||Kx(r2 Wx<2576980378u)?Y2 6,N):N;Zc Jq=1+Wm(((Zu)Kx r2*Kx glim)Wx;Zh Ys lt=x<y;Ys sd=(r2&1ULL)!=Pd(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zq Zs&&((r2>>42)&7ULL)<3ULL Yb clen=sd?V2[Zz[y]]:Ul[px];Jq=clen Wo a1=sd?x+1:Ld,x-Jq+1),b1p=sd?y:x+1,c1=sd?Y2 H6,y+Jq-1):y-1;Zc b2=sd?Y2 x,y+Jq):Xh y+1,x-Jq+1);Xx=0;Vz=lt?a1:y;Qj=lt?b1p:b2;Vx=lt?c1:x;Wp;Yt}if(N>=3&&b1<1073741824u Yb p1=Zt(N),d=1+pickDist(Vc),p2=p1+d;if(p2>=N)Yc Xx=1;Vz=p1;Vx=p2;Qj=-1;deltaSwap(W4;Yt}Zi rl=Kx(Vb Wx Y9 Wq=1+(rl>=2362232013u)+(rl>=3435973837u)Zq rl>=3951369912u)Wq=4+Zt(5)Y9 d=pickDist(Vc),i=Zt(N);Zh Ys fw=(Vb&1ULL)!=0;Xx=0;Vz=fw?i:i-d;Qj=fw?i+Wq:i;Vx=fw?i+Wq+d-1:i+Wq-Pf(Vz<0||Qj<=Vz||Vx<Qj||Vx>=N)Yc Wp;Yt}Wl four(B8,Ua&m,Zc Yy,Zc C3){Zu r=Vb Y9 x=Zt(N),y Zq(r&7)<2&&Wr)x=Yf[BADA[Zt(Wr)]]Y9 u=Zz[x]Zq(r&24)&&Q8[u])y=Yf[Bk[24*u+Zt(1+Zt(Y2 12,Q8[u])))]Vl];Vm(r&32)Cq Yb Q0[Zt(Qn)Lg y=Vy Le y=Zt(N)Zq T2)Ke a=Y2 x+1,y),c=Xh x+1,y)Y9 p=1+Zt(Yy),q=1+Zt(Yy)Zq(r&192)Lq)p=V2[Zz[y]],q=Ul[u]Zq((r>>12)&15)<(Zn)C3)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q Le b=a+p,d=c+q;if(a<0||b>=c||d>N)Cy;m.j=c;Z4 cross=J2 Yb x=V4(i-1),y=V4(j-1),v=V4(i),w=V4(j)Pv(y,w),t=sr(x,w)Pw;};cross(a,c);cross(b,d);Kq=(Yn[d]T5[b])*(Yx[c]B2[a])-(Yx[d]B2[b])*(Yn[c]T5[a]);Yt}Wl fourPrec(Kd Cc;Wn)B1:K2[Xy]Lu Vy>=b&&Vy<d)Yc Y1=c;k<d;k++)B1:V9[Xy]Lu Vy>=b&&Vy<c)Yc Yt}Wl fourFeas(Kd Cc;Wn)if(k+d-b>hi[Xy])Yc Y1=c;k<d;k++Lu k+a-c<lo[Xy])Ke step=d-c-(b-a)Zq step)Y1=b;k<c;k++Lu k+step<lo[Xy]||k+step>hi[Xy])Yc Zd fourPrec(W4;Cm fourApply(Yi Cc;Zc temp Yh;Z4 p=J1;Bm(p+a,p+b,temp);Bm(p+c,p+d,Hw)Qy+a+(d-c),p+b,(c-b)*Xa);Bm(temp,Hw,p+d-(b-a));Bm(Hw,Hw+(d-c),p+a);s.W8(a,d-1);}Wl Jb(Kd){Zd Xx==2?fourFeas(W4:Xx==0?feasibleBlock(W4:Td(W4;}Z6 Yv applyMove(Yi Y7 Xx==2)fourApply(W4;Vm Xx==0)applyBlock(W4;Y0 applySwap(W4;s.W7;}Lr deltaF(Kd,Zc phase,Za Z3=Uj Y7 phase==0)Zd-Cn)Kq*Xz;Vk v=dlogqFast(s.G,Z5,Cn)Jl*0.001)-Z3*Cn)Kq*Xz-Cn)Jn*2e-6;Zd(Lf+Kq>B&&Kq>0)?-Z8:v;}Vj C4(B8,Zc phase Qi sum=B6 cnt Q2 it=0;it<4000&&cnt<600;it++){Hy,phase)Zq d<0&&isfinite(d)){sum+=-d;cnt++;}}Zd cnt?(sum/cnt)/0.9:1e-6;}Ze Zr Ha;Vj U6=-Z8;Jj Jc;Yd Yr(Yw Y7 Jc)Zd;if(Lf>B)Zd;Za f=s.F(H4 f>U6){U6=f;Ha=s;}Cm budgetPhase(Zk,X8,Ls){Zr Bo=s;Za T0=C4(s,Vc,0),T=T0,Ur=Uj/T,X0=Zw Zj long it=0;Lf>B;it++Y7(it&255)Lq Qi t=Zw L5/Xh 1e-9,Z2-X0);T=T0*pow(1e-4,Vd);Ur=Uj/T;}
Hy,0)Zq d<0&&Qe>=fastAccept(d*Ur)Tv!Jb(W4)Zf Vp Zq Lf<Bo.Xb)Bo=s;}s=Lv(Bo);}Yp Zo{Ze V3 X7=1000000;Ys U7=Zp Zc X9=0,Y8 Yh={},D Yh,U8 Yh;alignas(32)X5 LOK[528],HIK[528],Xc[528];Yv adjust(Yw){Yk<Hr Yb&w=U8[Xy];w=V0 w+(D[k]?2:-1),4,20);}Ww s);Yk<Hr)Y8[W2=Y8[k]+D[k];X9=Y8[N];}Va Xd(Zc v,Pa){Zd Xh{0,V5-k,k-Vs});}Yv refresh(Yw,Pa C9=Xy;LOK[k]=V5-k;HIK[k]=k-Vs;Xc[k]=U8[v];D[k]=Xc[k]*Xd(v,k);}Yv Ww Yw){Yk<Hr)Lw,k)Wo Vu(Zh Ua&m)Kf X9?Y8[J0]-Y8[Vz]:0;}Hn Reject>Ys run(Zc Jd,Zc to,Zc sh,Zc&Xq,Reject&U9)Zh{Zb j0=Jd;j0<=to;j0+=16 Yb mx=0,sum=Pd(j0+15<=to){Zb j=j0;j<j0+16;Px}}Y0{Zb j=j0;j<=to;Px}Vf mx>8)Yc Xq+=sum;if(U9(Xq))Yc}Yt}Hn Reject>Zc Vn(Kd,Zc Tf,Reject U9)Zh{if(U7)Zd 0;Ub a=Vz,b=Qj,c=Vx;if(Xx==2 Yb j=m.j,d=c+1,z=-Tf Zq!run(a,b-1,d-b,z,U9)||!run(j,c,a-j,z,U9)||!run(b,j-1,d-j-b+a,z,U9))Zd X7;Zd z;Vf Xx Yb V6[c],u=Xd(x,c),v=Xd(y,a)Zq Xh Kh>8)Zd X7;Zd Xc[a]*u+Xc[c]*v-D[a]-D[c]Wo Xq=-Tf;if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)Zd X7 Zq!run(a,b-1,c-b+1,Xq,U9)||!run(b,c,a-b,Xq,U9))Zd X7;Zd Xq;}Yv Tg(Kd,Zc Xq Y7 U7)Zd;Ub was=X9;X9+=Xq;Ub a=Vz,c=Vx;if(Xx==1){Lw,a);Lw,c)Le Y1=a;k<=c;++k)Lw,k)Zq X9){Y1=was?a:0;k<=(was?c:H6);++k)Y8[W2=Y8[k]+D[k]Zq was&&Xq)Y1=c+2;k<=N;k++)Y8[k]+=Xq;}}};Vj rent;Ze Vk blend=0.253,alive=1.29,valuePrice=1.16;Ze Vk drop=2.4;Yd rerank(Yw,Zc u Yb i=Kr,Yq=Ts r=1./(Uq)Vh Uf[24],Vi=0.002+100.0*Z5;Zc*Qt=Bk.data()+24*u;B1:X6[u]Yb j=Vy,p=V4(j-1)Vh join=sv(Kh*Z5 Uv(Kh,lost=sv(p,v)*Z5 Uv(p,v)Y9 dv=W0(v,i+(i<j)),du=W0(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yn[j]T5[T6],pm=Yx[j]B2[T6];dCv=Jo*pm-Uc*om;dCu=om*L7[u]-pm*O[u]Le{ll om1=Yn[T6]T5[j+1],pm1=Yx[T6]B2[j+1],om2=Yn[i]T5[j],pm2=Yx[i]B2[j];dCv=om1*Uc-pm1*Jo;dCu=O[u]*pm2-L7[u]*om2;}Za penV=Vi*Y2 0.5,0.06*dv)+V0 0.65*Za(dCv)Pr)Vh penU=Vi*Y2 0.5,0.06*du)+V0 0.65*Za(dCu)Pr)Y9 entry=((penV<=penU?2:1)<<16)|v;Za forgone=p<0?0:lost-res[p]Vh Xp=join-rent*Tt-Te*forgone-(1-Te)*Ll[v]*Q9-Y2 penV,penU)-Vi*(0.25*abs(i-j)/N)Zq p>=0)Xp-=Ja*Vi*(Bn[p]/16.0)Zq v==X6[u].X1())Xp+=.35*Vi;Za z=join*r,reg=z-(Ll[v]+res[u])*r,di=abs(T6-j),fee=r*Tt Vh pu=dCu*(r*Xz),pv=dCv*(r*Xz)Vh Lm=V0 Y2 pu+.1*du,pv+.1*dv),-1.,3.)Vh H3=.29*Y2 8.,.2*Y2 du,dv))-.74*Y2 1.,.2*du)-.54*Y2 1.,.2*dv)Vh Ln=1.9*z+3.02*reg-1.16*Xh 0.,reg)-1.18*forgone*r-1.37*Y2 1.,fee);Ln+=H3-.4*Y2 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X6[u].X1());Ln-=alive*(p>=0?Bn[p]/16.:0.);Ln-=valuePrice*(.39*V0 pu,-1.,3.)+.25*V0 pv,-1.,3.)-.24*V0 Y2 pu,pv),-1.,2.)+.71*Lm+.51*V0 Lm,0.,2.));Xp=(1.-blend)*Xp*(r*4.9)+blend*Ln-drop*(T6==j)Y9 k=Yq++;Y6 k&&Uf[Pl<Xp){Uf[k]=Uf[Pl;Qt[k]=Qt[Pl;--k;}Uf[k]=Xp;Qt[k]=entry;}}Vj initialExtraPrice(Yw Qi sum=Be;Wy)sum+=abs(Za(Jo)*Yx[N]-Za(Uc)*Yn[N])*Xz;Zd V0 0.003*N/(sum+0.1),0.45,4.0);}Va tableQ Yh[32],slotsQ[25][32];Ze Zi Zl B3;Yd fillQ(Zc u,Zn sh Yb cs=Y2 sh,(Zn)Q8[u]);Ya<32;++i Yb h=slotsQ[cs][i];L2[i]=cs?Bk[u*24+h]:u;}Cm initQ(Zn sh){Ya<=N;i++)Zl[i][N]=Zl[N][i]=0;Y1=1;k<=24;++k Qi prob=0,g=B6 j Q2 i=1;i<=k;++i)g+=Uj/i;Ya<k;++i){prob+=g/k;g-=Uj/(T6);Y6 j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Yo++u){fillQ(u,sh);Wy)Zl[Wf=(sr(Kh&Vg+((sr(Kh Vr<<19);}}Va oldP=2,GAP=6,coalP=3;Wl quick(B8,Ua&m){Zu r=Vb Y9 u=Jm Zu(Zi(r))*N)Wx Zq Zc(r>>Kl(r H5 Vl)*na)H5];Vm(r&3)Lq&&Wr)u=BADA[((r H5 Vl)*Wr)H5]Y9 id=0,x=Kr,e=L2[(r>>35)&31]Y9 v=e Vl;if(Jm r>>47)&7)<oldP Cq){id=((r>>56)*Qn)>>8;Q0[id]Zq v<0||V4(x+1)==v){id=Y5.alternative(u,id,(r>>4)&255);Q0[id Lg}e=v Wo y=Vy Zq T2)Yc Ys X3=x<y;Ys Xl=((e H5)&&((r>>40)&3))?Ys(e Vr:Ys(r>>42&1)Y9 Jq=1+Jm(r>>50 Vl)*GAP)>>14)Zq Jm r
>>43)&7)<coalP)Jq=Xl?V2[v]:Ul[u];{if(Xl?(x+Zc(X3)<V5-8||x+Zc(X3)>Vs+8):(y-Zc(X3)<Kg-8||y-Zc(X3)>Qk+8))Yc Vf!(e H5)&&oldP>Zc(r>>47&7)Cq Yb ref=id;Jq=Pf(Xl){Y6 y+Jq<N&&Y5.Yu[Zz[y+Jq-1]][ref]==Zz[y+Jq])++Jq Le{Y6 x>=Jq&&Y5.Yu[Zz[x-Jq]][ref]==Zz[x+1-Jq])++Jq;}}Zc z=Xl?y+Jq:x+1-Jq;Zc a=Vz=X3?Y2 x+1,Ld,z)):y;Zc b=Qj=X3?(Xl?y:x+1):Y2 x,Xh y+1,z))Y9 c=X3?Xh y,Y2 N,z)):x+1;Vx=c-1;Zc i=a?Zz[a-1]:N,j=Zz[b-1],k=Zz[c-1],A=Zz[a],D=Zz[b],C=c==N?N:Zz[c];Zi g=Zl[i][D]+Zl[j][C]+Zl[k][A],h=Zl[i][A]+Zl[j][D]+Zl[k][C];Jl=Zc(g&Xg-Zc(h&Xg;Jn=Zc(g Q1-Zc(h Q1;Kq=(Yn[c]T5[b])*(Uw)-(Yx[c]B2[b])*(Up);Yt}Va crossed Yh[6],xc Yh,scan;Vj term,Jt;Ze X5 Lo B3;Z6 Zc Bp(Yw,Zc a,Zc c Jk=Zz[a-1],v=Zz[c-1],V6[c];Zd Lo[u][y]+Lo[v][x]-Lo[u][x]-Lo[v][y];Cm pairCuts(Yw,Zc u Yb a=Kr+1,n=0,k[6]Zq a<N)Zb z=0;z<Q8[u];z Hk b=Yf[Bk[24*u+z]Vl]Y9 d=abs(b-a)Zq!b||d<2 Xv v=Zz[b-1],V6[b]Y9 A=W0(x,b)+W0(y,a)Y9 B=W0(u,b-1)+W0(v,a-1)Y9 g=Bp(s,W3-Zc(term*28000*Cn(d)/N+.16*Y2 9,Y2 A,B)))H4 n>=6&&g<=k[5]Xv t=Y2 n,5);Y6 t&&k[Pm<g)k[t]=k[Pm,Hs[t]=Hs[Pm,--t;k[t]=g;Hs[t]=y;n=Y2 6,n+1);}xc[u]=n;}Wl braid(Lh,Zc Yy,Zc C3 Jk=U0(N),x=Kr+1 Zq!xc[u]||x>=N)Ke y=Yf[Hs[U0(1+U0(xc[u]))]]Zq x>y)Qh(x,y)Zq!x||x+1>=y)Ke a=0,b=0,c=0,d=Ts Z1=-1e99;Xi<scan;j++){Zu w=Ki Y9 i=1+Jm(w Wx*Yy)Wx Y9 k=(w&15)<(Zn)C3?i:1+Jm(w>>8 Vl)*Yy)H5)Y9 A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zq!A||A<0||B>=C||D>=N Xv f=w&16?Bp(s,A,C):Bp(s,B,D);ll Xb=(Yn[D]T5[B])*(Yx[C]B2[A])-(Yx[D]B2[B])*(Yn[C]T5[A])Vh q=f-Xb*Jt;if(q>Z1)Z1=q,a=A,b=B,c=C,d=D,Kq=Xb;Vf!a)Cy;m.j=c;Z4 Ck=J2 Yb x=Pn,y=Zz[j-1],v=Ut],w=Zz[j]Pv(y,w),t=sr(x,w)Pw;};Ck(a,c);Ck(b,d);Yt}Vj coins[4096];Va multiK,nShift;Wl fan(Lh,Za Ur,Za Z3,Za slack,Za&Wi){Zu a=Ki,b=Ki Y9 u=Jm Zu(Zi(a))*N)Wx Zq Zc(a>>Kl(a H5 Vl)*na)H5];Vm!(a&3)&&Wr)u=BADA[((a H5 Vl)*Wr)H5]Y9 i=Kr+1,e=L2[a>>35&31],v=e Vl;if(Zc(a>>46&7)<oldP Cq){Q0[(a>>56)*Qn>>8 Lg e=v Wo j=Vy Zq i==j||i-1==j)Yc Ys Xl=e H5&&(a>>40&3)?Ys(e Vr:Ys(a>>42&1)Zq Xl?W0(v,i-(i>j))>8:W0(u,j-(i<=j))>8)Ke x=i==N?N:Ut],y=!j?N:Zz[j-1];ll q=Yn[j]T5[i],p=Yx[j]B2[i]Vh P=Xz*Z3*p,Q=Xz*Z3*q;Zc Jq=Zc(a>>43&7)<coalP?(Xl?V2[v]:Ul[u]):1+Jm(a>>50)*nShift)>>14)Y9 mn=i<j?(Xl?j+1:0):j+1,mx=i<j?(Xl?N:i-1):i-Pf(mn>mx)Ke k=Xl?Y2 mx,j+Jq):Xh mn,i-Jq);Zi l=Zl[Wf,h=Zl[u][x]+Zl[y][v];Vk Vi=K0;Za th=1/Ur,Z1=B6 kept=-1;Zb t=0;t<multiK;t Hk w=k+(Xl?t:-t)Zq w>mx||w<mn)w=Xl?mn+t-1:mx-t+Pf(w<mn||w>mx)Xk Zc o=w?Zz[w-1]:N,d=w<N?Zz[w]:N;Zi ge=l+Zl[y][d]+Zl[o][x],Tf=h+Zl[o][d]Y9 dg=Zc(ge&Xg-Zc(Tf&Xg,dr=Zc(ge Q1-Zc(Tf Q1 Vh Ws=coins[b&4095]*th;Za z=slack+dg*Vi-dr*2e-6-(Yn[w]T5 H9*P+(Yx[w]B2 H9*Q+Ws;if(z>Z1){Z1=z;Wi=Ws;kept=w;Jl=dg;Jn=dr;Xk}b>>=12;Vf kept<0)Yc k=kept;Vz=Y2{i,j,k});Vx=Xh{i,j,k})-1;Qj=i+j+k-Vz-Vx-1;Kq=(Yn[k]T5 H9*p-(Yx[k]B2 H9*q;Yt}Va maxBlock,extendC;Jj lift(Yi,Zo&w,Za Ws,Uo,RNG&r Xj=J0;Ys Xf=b-a<c-b;if(Y2 b-a,c-b)>4||c-a<3)Yc Zu keep[8]={};Z4&Qt=Xf?L9:L8;Z4 Ck=Xn v H8*p=&Qt[Lj*v]Yz z=0;z<Lj;z++)keep[z]|=p[z];}Y9 l=Xf?b:a,h=Xf?c:b;Y1=Xf?a:b;k<(Xf?b:c);k++)Ck(Xy)Y9 p Yh,t Yh,n=0,f=0;Ys spread=extendC&&U0(16)<extendC;Zc Je=-1;Zb d=0;d<h-l;d Hk k=Xf?l+d:h-d-1,x=Xy;Ys force=keep[x>>6]>>(x&63)&1 Zq!force&&spread&&k==Je){force=Kp Ck(x)Pb force Y7 n>=maxBlock)Yc t[n++]=x;if(spread&&((Xf?V2[x]:Ul[x])>1))Je=k+(Xf?1:-1)Le p[a+f++]=x;Vf!n||!f)Yc if(Xf){Bm(Lx+a,Lx+b,p+a+f);Bm(t,t+n,p+c-n)Le{Th(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Bm(Lx+b,Lx+c,p+a+n)Wo dg=0,de=0,Vn=-w.Vu(m),u=V4(a-1),v=u;ll po=Yn[a],dc Q2 i=a;i<=c;i Hk x=i==c?V4(c):p[i],y=V4(i);Zi j=sr(u,
x),k=sr(v,y);dg+=Zc(j&Vg-Zc(k&Vg;de+=Zc(j Vr-Zc(k Vr;u=x;v=y;if(i==c)Xk Zc d=W0(x,i)Zq d>8)Yc Vn+=d*w.U8[x];dc+=(po-Yn[Yf[x]])*L7[x];po+=O[x]Pb Lf+dc>B||dg*.001*Z5-de*2e-6-Z3*dc*Xz+Ws<=Zv*Vn)Yc Bm(p+a,p+c,Lx+a);s.W8(a,c-1);Lf+=dc;s.Gi+=dg;s.Ei+=de;s.H7;w.Tg(s,m,Vn);Yt}Vj Bq[65536],therm,baseNoise;Va lenG,keepG;Jj heatBath(Lh,Za Ur,Uo,Za&Wi Yb a=(Wr&&U0(4)Lq)?(Yf[T7]+1)%N:U0(N)Y9 Wq=Y2 N-a,U0(16)<keepG?V2[Zz[a]]:1+U0(lenG))Y9 b=a+Wq,V6[b-1],lo0=0,hi0=N-Wq;Zb i=a;i<b;i++Jk=Ut];lo0=Xh lo0,Kg-i+a);hi0=Y2 hi0,Qk-i+a)Yz v:V9[u]Lu Vy<a)lo0=Xh lo0,Vy+1)Yz U3)if(Vy>=b)hi0=Y2 hi0,Vy-Wq)Pb lo0>hi0)Ke l=V4(a-1),h=V4(b);Z4 Xp=J2){Zi z=sr(i,j);Zd Zc(z&Vg*K0-Zc(z Vr*2.e-6;}Vh Q9=Z3*Xz*(Uw),beta0=Z3*Xz*(Up)Vh c0=Xp(l,x)+Xp(y,h)-Xp(l,h)-Q9*Yn[a]+beta0*Yx[a];Zn Vq=Ki Vl;Za T=therm/Ur,ss=B6 Qs=-1;Za Z1=c0+T*baseNoise*Bq[Ki Vl]-Y2 2.e-3,Zv*8)Yz k=lo0;k<=hi0+Wq;k++Y7(k>=a&&k<=b)||(k<a?k:k-Wq)<lo0||(k<a?k:k-Wq)>hi0 Xv i=V4(k-1),j=V4(k)Vh z=Xp(i,x)+Xp(y,j)-Xp(i,j)-Q9*Yn[k]+beta0*Yx[k]Vh nx=Bq[(Vq+k)Vl]*T;if(z+nx>Z1)Z1=z+nx,Qs=k,ss=nx;Vf Qs<0)Yc Vz=Y2 a,Qs);Vx=Xh b,Qs)-1;Qj=Qs<a?a:b;Wp;Wi=Xh 0.,ss);Yt}Va invK,invQ Yh[12],nr Yh;Yd Uu{Z9 v Hk n=Ts Qg[12];Ye{if(Xc[Wf<-1e6 Uh x=Xc[Wf-Q9*res[u]Y9 t=Y2 11,n)Zq n==12&&x<=Qg[11])Zf Y6 t&&x>Qg[Pm)Qg[t]=Qg[Pm,Tw[t]=Tw[Pm,t--;Qg[t]=x;Tw[t]=u;n=Y2 12,n+1);}nr[v]=n;}}Va layers;Vj Ti,Ju,recovery;Vj weightR,limitR,pruneR,Km;Ze array<ll,3>oldKey[24];Va Uy;Va tick,Br;Vj caution;Va dead B3;Va nextK,stepK;Z6 Yv turn(K1,Zh Ua&m,Zc Xq Y7 w.U7){Vp;Zd Wo*Pt(t,p,Xa*x)Qy,T8;Qr(p+y,Ci+y,p,Xa*x);Qr(p,t,Xa*y)Wo was=w.X9;w.X9+=Xq;Zc X0=was?Pg[Vz]:0;ll o=Yn[Vz],r=Yx[Vz]Yz k=Vz;k<=Vx;k Hk v=Xy;Z4&z=data0[v];Vy=k;Yn[W2=o+=z.o;Yx[W2=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Xc[k]=w.U8[v];w.D[k]=b*Ld,Xh l,h));Pg[W2=X0+=w.D[k]Pb w.X9 Y7!was)fill(Pg+1,Pg+Vz+1,0)Zq!was)fill(Pg+Vx+2,Pg+N+1,X0);Vm Xq)Y1=Vx+2;k<=N;k++)Pg[k]+=Xq;}s.W7;}Jj Tj;Va*track;Jj Lp(K1,Zh Ua&m,Za room,Uo,Zc Uk Y7 Uk==Uy)Tj=Zp Zc Tf=w.Vu(m);oldKey[Uk]={Lf,s.Gi,s.Ei};Z4 no=[]Wm{Yc}Y9 v=Po,m,Tf,no)Zq v==w.X7)Yc room-=v*Zv;if(Uk==Uy H8 fee=J2 Yb x=V4(i),y=V4(j)Zq x<0||y<0)Zd 0. Ce K7[3]={fee(Vz-1,Qj),fee(Vx,Vz),fee(Qj-1,J0)}Vh Wt=Xh{K7[0],K7[1],K7[2],0.})Vh held=Zv*Ld,v)Vh score=(room+Y2 held,.38*Km)+Wt+.6*Ju)/Km;if(score<-.11)Ke K3=V0 Zc(8+score*12),0,15)+16*((Vx-Vz>35)+2*(v>0)+4*(Uk>0)+8*(Wt>.5*Km));Va good[256],Yq[256]Y9&f=Yq[K3],&g=good[K3]Zq f>=192)g/=2,f/=2;Ze RNG explore(337273)Zq f>48&&g*24<f&&explore.Z0(4))Yc++f;track=&g;}turn(s,w,m,v)Y9 cuts[3]={Vz,Vz+J0-Qj,J0}Y9 g=-1;Za low=1e5;Y1:cuts)if(k&&k<N Yb x=Zz[Pl,y=Xy Qq Vh z=Qp-.002*((e Q1*.001)-res[x]-Ll[y]Zq z<low)g=k,low=z;Vf g>0 Jk=Zz[g-1],v=Zz[g]Y9 limit=Y2 Q8[u],stepK)Y9 n=Y2 invK,nr[v])Vh Z1=Uk?-Ju:0.,remain=Ts Bs=Uk?-Ju-limitR*Km:0.;Za ceiling=Uk?pruneR*Km:0.;Ua more,C5;Zc arg1=N,arg2=N;Zh Ys branch=Uk&&!Tj;Za Xw=Z1,Wt=0.;Zc Jv=limit+n;Zc trials=Jv?nextK:B6 z0=0,Wq=1;Zc a0=Zz[g-1],b0=Zz[g];Zi Tf=Zl[a0][b0]Yz t=0;t<trials;t+=2 Yb z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;Zc i=g,j=g;if(z<limit)j=Yf[Bk[u*24+z]Vl];Y0 i=Yf[Tw[z-limit]]+1;Zc Jq=Wq Zq++z0==Jv)z0=0,++Wq;if(i==j||i==j+1 Xv a=Y2 i,j),b=Xh i,j)Y9 xi=i==g?a0:Pn,yi=i==g?b0:i==N?N:Ut],xj=j==g?a0:j?Zz[j-1]:N,yj=j==g?b0:Zz[j];Zi one=Zl[xi][yj],two=Tf+(i==g?Zl[xj][yj]:Zl[xi][yi]);ll po=Yn[i],pp=Yx[i],O2=Yn[j]-po,P2=Yx[j]-pp;Zc k0=i>j?Xh a+1,b-Jq):Ld,a-Jq),k1=i>j?Y2 b-1,a+Jq):Y2 N,b+Jq)Y9 ends=2+(Uk&&Jq==1&&t<10?4:0)Yz Xl=0;Xl<ends;Xl Hk k=Xl?k1:k0;if(Xl>=2 Yb z=(Xl-2)
/2;if(Xl&1 Y7 yi==N||z>=nr[yi])Zf k=Yf[invQ[yi][z]]+1 Le{if(xj==N||z>=Q8[xj])Zf k=Yf[Bk[24*xj+z]Vl]Pb k==k0||k==k1||(i>j)!=(a<k&&k<b))Zf}if(k==a||k==b)Zf Ua h;Zc L=h.a=Y2 a,k),D=Xh b,k),C=h.b=a+b+k-L-D;h.c=D-Pf(L==Vz&&D-1==Vx&&C==cuts[1]Tv!w.U7&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8)Xv xk=k?Zz[Pl:N,yk=k<N?Xy:N;Zi A=one+Zl[xj][yk]+Zl[xk][yi],Z=two+Zl[xk][yk];h.dGi=Zc(A&Xg-Zc(Z&Xg;h.dEi=Zc(A Q1-Zc(Z Q1;h.dC=(Yn[k]-po)*P2-(Yx[k]-pp)*O2;Za rem=room+h.dGi*.001*Z5-.000002*h.dEi-h.dC*Z3*Xz;Zc d=w.Vu(h)Zq rem+Zv*d<=Bs Xv p=Po,h,d,Xn z){Zd rem<=Zv*z+Bs;}H4 p==w.X7||rem<=Zv*p+Bs Uh Kn=room+deltaF(s,h,1,Z3)Vh Hb=Kn-Zv*p;if(Hb<=Bs)Zf array<ll,3>Uf{Lf+h.dC,s.Gi+h.dGi,s.Ei+h.dEi}Y9 ix=Uk;Y6 ix<=Uy&&oldKey[ix]!=Uf)ix++Zq ix<=Uy Tv Hb>0 Y7!Y3,h))Zf turn(s,w,h,p);Yt}{Z4 weak=Xn x,Zc y Y7 x==N||y==N)Zd 0.;Za q=Ba Qq;Zd q-Qp+.002*((e Q1*.001);}Vh opt=Xh{weak(xi,yj),weak(xj,yk),weak(xk,yi)});Hb+=Y2 ceiling,weightR*opt)Zq Hb<=La Xv x=Zz[L],y=Zz[D-1]Zq tick-dead[x][y]<Br)Hb-=caution*Km;if(Hb<=La||!Y3,h)Tv Hb>Z1 Y7 branch)C5=more,Xw=Z1,Wt=remain;Z1=Hb;more=h;remain=Kn;arg1=x;arg2=y;}Vm h.a!=more.a||h.b!=more.b||h.c!=more.c){C5=h;Xw=Hb;Wt=Kn;}Bs=Xh Bs,La-ceiling);}}Vf more.b Y7 Lp(s,w,more,remain,Ly,Uk-1))Yt dead[arg1][arg2]=tick;if(C5.b&&!Tj){Tj=Kp if(Lp(s,w,C5,Wt,Ly,Uk-1))Yt}}}Ua inv;inv.a=Vz;inv.c=Vx;inv.b=cuts[1];inv.dC=-Kq;inv.dGi=-Jl;inv.dEi=-Jn;turn(s,w,inv,-v);Yc}Yp Survival{Zc Lb=0,n Yh,X2 Yh;Yv Tg(Yw){++Lb Qf Jk=Xy,v=V4(k+1)Zq n[u]&&X2[u]==v)n[u]++;Y0 n[u]=1,X2[u]=v;}}Za strength Y4 Kf n[a]&&X2[a]==b?Y2 1.,Za(n[a])/Xh Lb,1)):0.;}}Wa;Yp Trellis{using U64=Zu;Ze V3 M=3841,H=8192,K=12288,J=4096;Yp Arc{J8 v,Je;Pe Front{Zc tail,Yu;Za score;Pe Set{U64 Uf;Zc head;ll Wb;U64 sig;Pe Map{Set Wu[M+1]Y9 Yq=B6 Qt[H]={};X5 Wv[4][J],Yu[4][M+1];Yv Ww){Yq=0;memset(Qt,0,sizeof(Qt));memset(Wv,0,sizeof Wv)Wo slot(U64 x){Zn g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Y6 Qt[g]&&Wu[Qt[g]].Uf!=x)g=(g+1)&(H-1);Zd g Wo Ck(U64 x,U64 sig=0 Yb&i=Qt[slot(x)]Zq!i){i=++Yq;Wu[i]={x,-1,0,sig}Yz Hv<4;b++H8&w=Wv[b][(sig>>(b*12))&(J-1)];Yu[b][i]=w;w=i;}}Zd i;}}tables[2];Front line[2][K];Arc choice Yh[K];X5 p[M]Yh;U64 Uf[512],Q5[M],tag Yh,Hc[M]Y9 n=B6 Bt=3840;Za X0=0.283,Yu=X0;Trellis(){RNG r(93979)Yz z=0;z<512;z++){Uf[z]=(Ki&~511ull)|z;if(z<505)tag[z]=Ki&~(U64(J-1)<<((z&3)*12));}}Yv save(Yw,Za Vd Y7 Vd<Yu||n>=Bt||n>=M-1)Zd;copy_n(J1,N,p[n++]);Yu+=(.985-X0)/Bt;}Yv solve(Zk,Za Tk,Zc Wc=0,Za Z3=1.){copy_n(J1,N,p[n])Y9 r=n+1-Wc;Wd(Q5,r,0);Wd(Hc,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->Ww);x->Wu[x->Ck(0)].head=0;u[0]={N,-1,0}Vh Wj=K0;Za Z1=Wg;Zc end=-1,idx=-1;Za Wi=0;Z4 w=[&]Y4{Zi h=Cb;Zd(h&Xg*Wj-(h Qz}Y9 by[M]Qf Ps y->Ww)Yz j=0;j<r;j Hk v=p[j+Wc][k];Q5[j]^=Uf[v];Hc[j]^=tag[v];by[j]=y->Ck(Q5[j],Hc[j])Wo q=B6 ref=Xy,Ja=k?Zz[Pl:N;Wi+=w(Ja,ref)T5[k]*L7[ref]*Xz*Z3;Zb h=1;h<=x->Yq;h++){Set&Jd=x->Wu[h]Zq Jd.head<0)Zf Zb Hv<4;b++)Zb t=y->Wv[b][(Jd.sig>>(12*b))&(J-1)];t;t=y->Yu[b][t]){U64 Xq=Jd.Uf^y->Wu[t].Uf;Zc z=Xq&511 Zq(z&3)!=b||z>=N||Xq!=Uf[z]||lo[z]>k||hi[z]<k Uh Kn=-1e30;Zc arg Q2 i=Jd.head;i>=0;i=u[i].Yu Qi f=u[i].score+w(u[i].tail,z)Zq f>Kn)Kn=f,arg=i;}Kn-=Jd.Wb*L7[z]*Xz*Z3;Set&to=y->Wu[t];to.Wb=Jd.Wb+O[z]Zq q>=K)Zf choice[k][q]={(J8)z,(J8)arg};v[q]={z,to.head,Kn};to.head=q;if(t==by[r-1]Yb X2=k+1<N?Zz[W2:N;Za f=Kn-Wi+w(z,X2)-w(ref,X2)Zq f>Z1)Z1=f,end=k,idx=q;}++q;}Vf!q)Xk Qh(Kh;Qh(x,y)Pb end<0)Zd;Z4 Cl=Zz;Y1=end;k>=0;k--H8 a=choice[k][idx];idx=a.Je;Cl[k]=a.v;Vf X4(Cl)&&scoreF(Cl)>s.F()+Wg Y7
fullCost(Cl)<=B)s.Ww Cl),Yj Vm Z3<2.5&&Zw<Tk)solve(s,Tk,Wc,Z3==1.?1.5:2.5);}}};Ze Trellis net;Yp Flow{Zu known Yh[8]={};X5 Je Yh={},Lm Yh={}Y9 periods=Ts turn=1.,nov=1.,response=1.,switched=-1.;Yv observe(Yw,Za Xr Yb dif=0,Ck=0,dist=0 Qf Jk=Xy,v=k==H6?N:Zz[W2;Zu&Qt=known[u][v/64],h=Qc(v&63);dif+=v!=Je[u];Ck+=!(Qt&h);Qt|=h;dist+=Y2 12,abs(Lm[u]-k));Lm[u]=k;Je[u]=v;Vf++periods==1)Zd;Za z=dif+.03*N;turn+=.2*Cn(dif)/N-turn);nov+=.2*(Ck/z-nov)Vh movement=V0 dist/(9.*z)-(1.23-.46*Xr),-.55,.55);response=exp(0.5625*movement)Vh detect=nov;if(switched<0&&Xr<Ti&&Xr>=.18&&detect<0.07){switched=Xr;Ti=Xr;}}}K4;Yp Pivot{Zc mode=1,extent=12,outer=5;Zc every=2048,C3=5;Za heat=.35,X0=.28;Yp Option{ll Xb;Za Uf;Zc cut,Hb,risk,Xq;Pe List{Option a[16]Y9 n,edge;Yv put(Option q Yb j=n++;Y6 j&&a[j-1].Uf<q.Uf)a[j]=a[j-1],--j;a[j]=q;}Pe Pick{Ua m;Zc mid=0,Xq=Ts Xp=0,Uf=0;};Vj jitter(Za amp,Zn C2,Zc u,W5 amp*Bq[((C2^Zn(u*509+v))*0x9e3779b9u)H5];}Ys choose(Yw,Zh Zo&w,Zc h,Uo,Za Ws,Za scatter,Zn C2,Pick&Cl){List X3[41],Xf[41]Y9 sizes[2]={};Vk Wj=K0;Zh Ys clean=Bd+s.G>=1.;Ub f=Zz[h-1],t=Zz[h];Zn Bl=Zl[f][t]Yz Xl=0;Xl<2;Xl Hk n=Xl?N-h:h;Z4 groups=Xl?Xf:X3;Zb Jf=0;Jf<=Y2 n-1,extent);Jf Hk i=Xl?h+Jf:h-Jf;Zc u=Xl?Ut]:Pn Zq W0(u,h-1+Xl)>8||(!Jf&&mode==2))Zf Z4&q=groups[sizes[Xl]];q.n=0;q.edge=u Zq!Jf)q.put({0,0,h,0,0,0});Y0 Zb Wq=1;Wq<=Y2 n-Jf,outer);Wq Hk c=Xl?i+Wq:i-Wq;Ua m;Vz=Xl?h:c;Qj=i;Vx=(Xl?c:h)-1 Zq!Y3,m))Xk Zc Xq=Po,m,w.Vu(m),[]Wm{Yc}H4 Xq==w.X7 Xv p=c?Zz[c-1]:N,d=c<N?Zz[c]:N;Zn Tf=Zl[p][d]+Zl[Pn][Ut]];Zn Ln=Xl?Zl[p][t]+Zl[Pn][d]:Zl[p][Ut]]+Zl[f][d]Y9 g=Zc(Ln&Xg-Zc(Tf&Xg,r=Zc(Ln Q1-Zc(Tf Q1;ll money=(Yn[J0]T5 H9*(Yx[i]B2[Vz])-(Yx[J0]B2 H9*(Yn[i]T5[Vz]);q.put({money,g*Wj-r*.000002-money*Z3*Xz-Xq*Zv,c,g,r,Xq})Pb q.n)++sizes[Xl];}}Zb Ud<sizes[0];a++)Zb Hv<sizes[1];b++H8&x=X3[a];Z4&y=Xf[b]Y9 u=x.edge,v=y.edge Zq(u==f&&v==t)||(mode==3&&u!=f&&v!=t))Zf Zn e=Zl[Wf Y9 g=Zc(e&Xg-Zc(Bl&Xg,r=Zc(e Q1-Zc(Bl Q1 Vh C6=g*Wj-r*.000002+Ws;Za noise=jitter(scatter,C2,Kh Vh Q4-1.e-12;Ya<x.n;i++H8&l=x.a[i]Zq clean&&l.Uf+y.a[0].Uf<cutoff)Xk Xi<y.n;j++H8&z=y.a[j]Zq clean&&l.Uf+z.Uf<cutoff)Xk Ua m;Vz=l.cut;Vx=z.cut-1;Qj=Kr+1;m.j=Vy;Jl=g+l.Hb+z.Hb;Jn=r+l.risk+z.risk;Kq=l.Xb+z.Xb;Zc Xq=l.Xq+z.Xq;Za d=Ue,1,Z3)-Zv*Xq;if(d+Ws<=0 Uh X9=d+Ws+noise;if(X9>Cl.Uf)Cl={m,h,Xq,d,X9},Q4-1.e-12;}}}Zd Cl.mid!=0;Cm apply(K1,Zh Pick&Cl H8&m=Cl.m;Zc h=Cl.mid;Z4 b=Lx Zq Qj<h)rotate(b+Vz,b+Qj,b+h)Zq m.j>h)rotate(b+h,b+m.j,b+J0);T9 s.W7;w.Tg(s,m,Cl.Xq);}Ys drive(K1,RNG&r,Za Ur,Uo Yb h=1+U0(H6)Zq Wr&&U0(8)<C3)h=Y2 H6,Yf[T7]+1);Pick a;Zn C2=Ki Zq!choose(s,w,h,Ly,coins[C2&4095]/Ur,heat/Ur,C2,a))Yc apply(s,w,a)Zq!w.X9)Yj Yt}};Yd refreshValues(Yw){Zb Ud<N;++a){B9=-1e9;Zb c:X6[a])B9=Xh B9,sv(a,c)*Z5 Uv(a,c)-Te*Ll[c]);}Cm mirror(K1,Zn Zs){Bf=!Bf;Qh(O,L7);Qh(V9,K2);Qh(L8,L9);Th(topo.Ym,topo.Qm);Vv Yb l=lo[i];lo[i]=H6-hi[i];hi[i]=H6-l;Cf};Qh(res[i],Ll H9;xc[i]=0;Xi<i;j++){Qh(SR[i*N+j],SR[j*N+i]);Qh(Lo[W6,Lo[j]H9;Qh(tax[W6,tax[j]H9;Qh(Xc[W6,Xc[j]H9;Qh(dead[W6,dead[j]H9;}}Zb t=0;t<Qn;t Hk a Yh;Wd(a,N,-1);Yg Yb Q0[t]Zq v>=0)a[v]=u;}Ye Y5.Yu[u][t]=a[u];}Y5.B7;Z4 flip=[&](Zr&x){Th(x.p.Ym,x.p.Qm);x.W8(0,H6);};Qh(V2,Ul)Zq Wa.Lb){Survival tmp{};tmp.Lb=Wa.Lb;Wd(tmp.X2,N,-1)V8 a Hk b=Wa.X2[a]Zq b>=0)tmp.X2[b]=a,tmp.n[b]=Wa.n[a];}Wa=tmp;Vf K4.periods Yb Tf Yh;Wd(Tf,N,N)V8 a++){Tf[K4.Je[a]]=a;K4.Lm[a]=H6-K4.Lm[a];}copy_n(Tf,N,K4.Je)V8 a++){K4.known[a][N/64]&=~(Qc(N%64))Yz Hv<a;b++H8&x=K4.known[a][b/64];Z4&y=K4.known[b][a/64]Zq((x>>(b%
64))^(y>>(a%64)))&1)x^=Qc(b%64),y^=Qc(a%64);}}}flip(s);flip(Ha);w.Ww s)Qf)Pg[W2=Pg[k]+w.D[k];Ya<Ho;i++)Th(net.p[i],net.p[i]+N)Y9 lower Yh,upper Yh;Yg Yb a=Kg,b=Qk Yz v:V9[u])a=Xh a,Vy+1)Yz U3)b=Y2 b,Vy-1);lower[u]=a;upper[u]=b;}Vk local=.47,dis=.65,Xb=.72;Ye V7(Xc[Wf>-100. Yb i=Kr,j=Vy;Z4 penalty=Xn a,Pa,Zc d Yb Qs=k-(d<k)Vh charge=Za((Yn[k]T5[d])*L7[a]-(Yx[k]B2[d])*O[a])*Xz;Zc Jq=Ld,Xh lower[a]-Qs,Qs-upper[a]));Zd Xb*V0 charge,-.4*Km,2.*Km)+dis*Km*Y2 1.,.24*Jq);}Vh fee=Y2 penalty(u,j,i),penalty(v,T6,j));Xc[Wf=sv(Kh*Z5-Kz(Kh-.075*Tt-local*(fee+Km*.55*abs(i-j)/N);}Jr;J4;}Ze V3 archEvery=32,archLen=5;Ze constexpr Za archStart=.29,archHeat=1.3;Jj arch(K1,RNG&r,Za Ur,Uo Jk=U0(N)Zq Wr&&U0(3)Lq)u=T7 Y9 v=L2[U0(32)]Vl;if(U0(3)Lq&&nr[u]){v=u;u=Tw[U0(Y2 nr[v],5))]Wo b=Kr+1,c=Vy Zq b+2>c)Ke l=Y2 b,1+U0(archLen)),q=Y2 N-c,1+U0(archLen)H4 U0(2))l=Ul[u]Zq U0(2))q=V2[v]Y9 a=b-l,d=c+q;if(a<0||d>N)Ke lo0=Xh{b+1,Kg-4,V5-5}),hi0=Y2{c-1,Qk+6,Vs+5}H4 hi0<lo0)Yc ll L=Up,R=Yn[d]T5[c],P=Uw,Q=Yx[d]B2[c]Y9 V6[d-1],i=a?Zz[a-1]:N,j=d==N?N:Zz[d],f=Zz[b],t=Zz[c-1];Zn Ck=Zl[i][f]+Zl[t][j]+Zl[Wf;Zn sub=Zl[i][x]+Zl[u][f]+Zl[t][v]+Zl[y][j]Vh temp=archHeat/Ur;Za Z1=0;Pivot::Pick Cl;Zb h=lo0;h<=hi0;h Hk k=Zz[h-1],z=Zz[h];Zn A=Ck+Zl[k][x]+Zl[y][z],B0=sub+Zl[k][z];Ua m;Tx=b;m.j=c;Vx=d-1;Jl=Zc(A&Xg-Zc(B0&Xg;Jn=Zc(A Q1-Zc(B0 Q1;Kq=(Yn[h]T5[b])*P-(Yx[h]B2[b])*L+(Yx[c]B2[h])*R-(Yn[c]T5[h])*Q;Za Wt=coins[Ki&4095]*temp;Za raw=Jl*K0-Jn*2.e-6-Kq*Z3*Xz+Wt;if(raw+Zv*w.Vu(m)<=Z1)Zf Ua p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;Z4 no=[]Wm{Yc}Y9 X3=Po,p,w.Vu(p),no)Zq X3==w.X7 Xv Xf=Po,p2,w.Vu(p2),no)Zq Xf==w.X7 Uh Xq=Ue,1,Z3)+Wt-Zv*(X3+Xf)Zq Xq<=Z1||!Y3,p)||!Y3,p2))Zf Z1=Xq;Cl={m,h,X3+Xf,Xq,Xq}Pb!Cl.mid)Yc Pivot::apply(s,w,Cl)Zq!w.X9)Yj Yt}Yp Drift{J8 lag[32]Yh;Zc at=Ts ema=-1;Za observe(Yw,Zc n,Za goal,Zc Kt,Za Tl,Za Q9 Yb different=0,index=at++%n;Vv Jk=Ut],v=V4(T6);different+=lag[index][u]!=v;lag[index][u]=v;Vf at<=n)Zd 1.;Za Bu=(different+.05*N)/(Kt+.05*N)Vh ref=(N*(1.-exp(-Tl*8192*n*.46/N))+.05*N)/(goal+.05*N)Vh rel=V0 Bu/ref,.35,2.5)Zq ema<0)ema=rel;ema+=.17*(rel-ema);Zd pow(ema,Q9);}}drift;Yd anneal(Zk,X8,Ls,Za heat=Uj,Za mu0=Be Y7 heat>.5&&N>=50)K9(Qo+s.G));Vk curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;Ub mode=1,Yy=4,C3=6;Vk factor=2.09,initprice=0.71,pEnd=0.747;scan=2;term=.6;Za qq=1./Tc;Jt=29000/(qq*100+.002);U4){xc[i]=0;Xi<N;++j)Lo[W6=Zc(Jt*(qq*sv(i,j)-Kz(i,j)));}Jt*=Xz;Vk live=0.874,kept=1.4,rho=.27,K6=.05;Za ema=-1;Zc hist Yh;Vv)hist[Ut]]=V4(T6);Ub chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Za&d:Bq Qi u=(Zt(1048576)+.5)/1048576.;d=-log(-log(u));}weightR=.9;limitR=.5;pruneR=.7;Km=Uq;layers=7;recovery=2.18;nextK=30;stepK=5;Ti=.34;Vk grantW=0.76,gateW=1,radiusW=1.5;Ub freq=8;caution=.6;Br=17;Vk lose=2.52;invK=stepK;if(invK&&N>=50)Uu Vh Xr=0;Vk ramp=lose*1.875,pivot=.018;Ub liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Ya<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP=5;conf=1.5;Ja=.06;rent=.05;Zh Ys adapt=N>=20,Xs=heat>0.5;if(Xs){Qn=Y5.slot=0;Wd(V2,N,1);Wd(Ul,N,1);}Za Vi=0.001+38.0*Y2 0.01,Z5)Vh T0=adapt?Vi*(Xs?0.38:0.135):heat*C4(s,Vc,1)Vh Tend=adapt?Vi*0.055:T0*1e-4;Za Ur=Uj/T0,adj=Be;long X2=Ts X0=Zw,invDur=Uj/Xh 1e-9,Z2-X0);Yj long Vw=0,Ve=0;Zo H3;Zr peak;Za Hd=-Z8;Zc arcs=0 Zj Zh Z4&Qt:K2)arcs+=Zc(Qt Yl);Zh Zn Zs=N<50?0u:(4*arcs<N?6:13);Ub fq=15-mode;if(Zs)initQ(Zs);Ys Lc=Hp&&Lf<=B;if(Lc){Wd(H3.U8,N,4);H3.Ww s);H3.U7=
Kp Ye if(Kg||Qk!=H6)H3.U7=Zp}Za control=Uj;Zc Wk=0;Vk extra=(Hp)?initialExtraPrice(s):Be;Za Zv=Be,Z3=Uj;Z4 Tm=[&](){Lc=Zp if(!W1)Zd;Z4 p=Q6(Zz)Zq X4(p)&&Ux<=B)s.Ww p);Y0 s=Ha;W1=0;Yj}Vh Jw=.625;Za Tn=.45;Za wave=.34,wake=B6 pairA Yh,pairB Yh,paid Yh,np=0;Z4 clearWave=[&](Y7!Jc)Zd;Ya<np;i Hk a=pairA[i],b=pairB[i];SR[a*N+b]-=Zn(paid H9<<17;Cb-=Zn(paid H9<<19;}Jc=Zp np=0;L6.syncGE(H4!W1)Yj};constexpr Za sens=.92,goalTune=1.1,startLag=.28;V3 tau=15;Ze Pivot dual;RNG pivotRng(Vc.s^0xabb195c18ULL)Zj;;Ve++Y7(Ve&255)Lq Qi t=Zw;tick=1+Br+Zc(Ve>>10)L5*invDur;Xr=Vd;if(Jc&&(Vd>=wake||Vd>=Tn||Vd>=Jw||Vd>=.965))clearWave(H4 Lc&&!Jc&&Vd>=wave&&Vd<.925&&Vd+.01<Tn&&Vd+.009<Jw){wave=Vd+.036;wake=Vd+.007;Zc amount=V0 Zc(1.8e6/Ur),60,520)Yz k=1;k<N;k Hk a=Zz[Pl,b=Xy Zq Bn[a]<8||pivotRng.Z0(10)Uh K7=res[a]+Ll[b]-Ca+Kz(W3 Zq K7<-.55*Km)Zf pairA[np]=a;pairB[np]=b;paid[np++]=amount;SR[a*N+b]+=Zn(amount)<<17;Cb+=Zn(amount)<<19;}Jc=Kp L6.H7;Vf Lc&&Vd>=Tn&&Vd<.956&&!(Ve&16383)){Tn+=.25;mirror(s,H3,Zs);Hd=-1e20;Z4 invert=[](Z4 Qt Yb Je Yh;Wd(Je,N,-1);Vv)if(Qt[i]>=0)Je[Qt[i]]=i;copy_n(Je,N,Qt);};invert(hist);Yk<Y2 tau,drift.at);k++)invert(drift.lag[k])Pb Lc&&Vd>=archStart&&!(Ve&(archEvery-1)))Xi<Xh 1,256/archEvery);j++)Vw+=arch(s,H3,Vc,Ur,Ly)Zq Lc&&dual.mode&&Vd>=dual.X0&&Vd<.982&&!(Ve&(dual.every-1))&&dual.drive(s,H3,pivotRng,Ur,Ly))++Vw;if(Hp&&Vd>=.08+Wa.Lb*.15)Wa.Tg(s)Zq Hp&&!(Ve&16383))K4.observe(s,Vd)Zq Hp Y7!Ho&&Vd>=net.Yu){K9(Z5);Jr;}net.save(s,Vd)Pb Hp&&Vd>=Jw&&Vd<.975&&!U2){Jw+=.085;Zr b=Ha;Za f=U6;net.solve(b,Z2,Ld,Ho-960)H4 U6>f+Wg&&U6-s.F()+Zv*W1>(Z3-1)*(Ha.Xb-Lf)*Xz){s=Ha;if(Lc){W1=0;H3.Ww s);}}Vf N>=20&&(Ve&16383)Lq Y7!Ve||(Ve&Vg==0)J4;Vf Zs Y7 Cr)updateCoalitions(s,Vc)Zq Xs&&(Ve&4095)Lq Qi f=s.F(H4 f>Hd){peak=s;Hd=f;Vf(Ve&Vg==0){Y5.save(peak);Hd=-Z8;}Vf(Ve&511)Lq Jk=Jm Ve>>8)%N);rerank(s,u);rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,Zs);fillQ((u+1)%N,Zs)Pb Xs)Z3=Uj+initprice*extra*Xh Be,Uj-Vd/pEnd);Vm mu0>Be)Z3=Uj+mu0*Xh Be,Uj-1.2*Vd)Pb Lc Qi u=Vd/stopsoft;if(u>=Uj)Tm();Y0{if(Ve&&!W1)++Wk;if(Ve&&Cr){control=V0 control*exp(.10*(CH*.18-Wk/32.0)),.04,4.0);Wk=0 Zq!H3.U7&&(Ve Vl)Lq)H3.adjust(s);}Zv=Vi*.075*.25*control*pow(2.0/.075,u*u);}Vf adapt&&Ve&&Cr Qi rate=(Vw-X2)/8192.0;Za decay=Zs&&Xs?fade:0.01;Za Tl=factor*(Zs?1.2:Uj)*(Xs?0.019:0.003)*pow(decay,Vd*(1+curve*(1-Vd))*cooldown)Y9 changes=0;Vv Yb&h=hist[Ut]],v=V4(T6);changes+=h!=v;h=v;}Za goal=N*(1-exp(-kept*Tl*8192/N))Vh Bu=changes/(goal+.02)Zq Hp){Bu*=K4.response;if(Vd>=startLag)Bu*=goalTune*drift.observe(s,tau,goal,changes,Tl,sens)Pb ema<0)ema=Bu;ema+=(Bu-ema)*rho;Za step=V0-K6*log(.025+live*ema+(1-live)*rate/(Tl+1e-6)),-.06,.06);adj=V0 adj+step,-1.8,Uj);X2=Vw;}Ur=Uj/(T0*pow(Tend/T0,Vd)*exp(adj));}Ju=recovery/Ur;Ua m;Za Wi=-Pf(Zs&&Ve%GRate==0 Y7!heatBath(J3,Ur,Z3,Lc?Zv:0,Wi))Zf}Vm Zs&&(Vc.s>>60)<(Zn)mode Y7!((Vc.s&7)?braid(J3,Yy,C3):four(J3,Yy,C3)))Zf}Vm Zs&&Jm Vc.s>>60))<mode+fq Y7 Wm(Vc.s>>48&15)<chance Y7!fan(J3,Ur,Ly*Y2 10,W1),Wi))Zf}Vm!quick(J3))Zf}Vm!propose(J3,Zs)Uh d=Ue,1,Z3)Zq Lc Yb Tf=H3.Vu(m)Vh Ws=H2;Z4 rescue=[&]Cn bump Y7 Xx||Xr<pivot)Zd;Za grant=Ws*(lose+Xr*Xr*ramp)Zq Xr>=Ti+.01&&d+grant<=bump&&Jm Vc.s>>34)&15)<freq Y7 d+grant+radiusW*Km<=bump)Zd;Z4 K7=[&]Y4{if(a<0||b>=N)Zd 0.;Zc V6[b]Ce opt=Xh{K7(Vz-1,Qj),K7(Vx,Vz),K7(Qj-1,J0)});grant=gateW*grant+grantW*opt;Vf d+grant>bump&&Y3,m)){Yp Hit{Zn Uf;Zc when;Za Ws;};Ze Hit table[32768];Zn Uf=(Zz[Vz]*509u+Zz[Qj])*509u+Zz[Vx];Uf=
Uf*509u+Zz[Qj-1];Hit&e=table[(Uf*2654435761u)>>17]Zq e.Uf==Uf&&Vw-e.when<96&&Ws<e.Ws+.15/Ur)Zd;Uy=Xr>=Ti?layers:Pd(Lp(s,H3,m,d+Ws,Ly,Uy)){++*track;++Vw Zq!W1)Yj}Y0 e={Uf,Zc(Vw),Ws};}}Zq d+Ws+Zv*Tf<=0){rescue(0);Zf}Z4 U9=Xn x){Zd d+Ws<=Zv*x;}Y9 Xq=H3.Vn(s,m,Tf,U9)Zq Xq==Zo::X7||U9(Xq)Y7!Xx&&Xr>=pivot Yb z0=Zz[Vz],z1=Zz[Qj]Y9 pay=H3.U7?0:H3.Xc[Vz]*H3.Xd(z0,Vz+J0-Qj)+H3.Xc[Qj]*H3.Xd(z1,Vz);rescue(Zv*(pay-Tf));}Zf Vf!(Xx==2?fourPrec(W4:Xx?K8(W4:Y3,m))Y7!Xx&&Zc(Vc.s>>50&15)<liftR&&lift(s,m,H3,Ws,Ly,Vc)){Vw++Zq!W1)Yj}Zf Vf!Xx)turn(s,H3,m,Xq);Y0{Vp;H3.Tg(s,m,Xq);}}Y0{if(d<0&&d+(H2)<=0 Tv!Jb(W4)Zf Vp;}Vw++Zq!W1&&(d>0||Lc||Z3!=Uj)&&Lf<=B)Yj}clearWave();Tm();Yj Wr=0;}Ze uint16_t J9 B3;Va Vo=0;Yd buildNetEdges(Y7!Ho){Vo=0;Zd;}U4)memset(J9[i],0,sizeof(uint16_t)*N)Yz r=0;r<Ho;++r){Zh X5*Qt=net.p[r];Yk+1<Hr)J9[Qt[k]][Qt[W2]++;}Vo=Ho;}Lr Ka Y4{if(a<0||b<0||a>=N||b>=N||!Vo)Zd Be;Zd Y2 Uj,Za(J9[a][b])/Vo);}Yp Band{using U64=Zu;Yp Ko{U64 a,b;Ko operator&(Ko x)Kf{a&x.a,b&x.b};}Ko operator|(Ko x)Kf{a|x.a,b|x.b};}Yv mark(Pa){Pp|=Qc(k&63);}Yv del(Pa){Pp&=~(Qc(k&63))Wo Wv()Kf a?Xo(a):64+Xo(b)Wo pop(Y7 a Yb i=Xo(a);a&=a-1;Zd i Wo i=Xo(b)+64;b&=b-1;Zd i;}Ys has(Pa)Kf(Pp>>(k&63))&1 Wo Yq()Kf Bv(a)+Bv(b);}operator Ys()Kf a||b;}};Ze Ko Y8(Zc i){Zd{i<64?(Qc i)-1:Hl,i<=64?0ULL:(Qc(i-64))-1};}Ze V3 M=128,H=1<<16,W=1024,K=24;Yp Job{Zc at,to,early,late,Jd,X2,Wq,Z2;ll o,p;Ko V9,pref;Pe Line{Ko rem,due;Zc tm,X2;Zn hash;Za Xp;Pe Ed{Za raw,f;Zn code;Zc src;J8 Kb;Pe Back{J8 father,Kb;}Y9 Yy=244,degree=15,Jv=112,cap=6;Za W9=1.;Za fee=0.188,noise=.044,alpha0=.24,disp=.12;Zc cutbin[W*(K+8)]Vh margin=.11,bins=126;Za noise0[4096]Vh wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Yh={}Y9 tries=5,land=2;Za breadth=1.04,capRange=.6,wide=1.4;Hu>select(B8 Yb n=Y2{N,126,Jv/2+Zt(Jv)}H4 Qe>=chance Yb X0=Zt(N-n+1)Zq Zt(5)Lq)X0=Zt(2)?0:N-n;Wd(brk,N,1);Zd{X0,X0+n}Wo Yq=Y2 land,(n+10)/11)Vh He=Uq,cash Yh,Kn Yh;Zc Ku Yh,C6[2]Y9 X3=N,Xf Q2 i=1;i<N;i Hk a=Pn,b=Ut]Vh ev=Ca-Kz(W3;cash[i]=(ev-grip*(res[a]+Ll[b]))/He+mix*(Vo?Ka(W3:Wa.strength(W3);Ku[i-1]=i;}cash[0]=.5;Za g=1.e6;Zc Wv=Zt(N),Xw=Zt(N)Yz r=0;r<tries;r Hk i=1+Zt(H6),a=Pn Y9 num=Y2 Q8[a],14)Zq!num Xv u=X6[a][Zt(num)]Y9 j=Kr Zq!j||abs(j-i)<n/6||abs(j-i)>capRange*N Uh b=cash[i]+cash[j]+(res[a]+Ll[u]-sv(a,u)*Z5+Kz(a,u))/He;if(b<g)Wv=i,Xw=j,g=b;}C6[0]=Wv;C6[1]=Xw;Za fuzz=wobble*(.5+Qe)Vh w=wide*Y2 N,Xh n,Zc(n*(1+Qe))))Yz i=1;i<N;++i Yb d=N;Xi<Yq;j++)d=Y2 d,abs(i-C6[j]))Vh z=(d*Yq-.42*n)/w;Za near=z;Kn[i]=near+breadth*cash[i]-fuzz*Bq[Vb Vl];brk[i-1]=0;}J7(Ku,Ku+n-1,Ku+H6,[&]Y4{Zd Kn[a]<Kn[b];});Yk<n-1;k Hk i=Ku[k];X3=Y2 i,X3);Xf=Xh i,Xf);brk[i-1]=1;}X3=Ld,X3-1);Xf=Y2 N,Xf+1)Zq X3<n/6)X3=Pd(N-Xf<n/6)Xf=N;Zd{X3,Xf}Wo Hf=0,tab[H]={},loc[H],own Yh,Jg[M],Um;Zn Uf[M]Vh Xp[M][M],share[M],Ja[M],Wj,He;ll po[M],pp[M]Y9 pi[M];Job Kb[M];Ed C1[W*(K+8)];Line X1[W],after[W];Back route[M][W];Band(){RNG gen(212733)Zj Z4&x:Uf)x=gen.Yu();}Za w Y4 Zh{Zi e=Cb;Zd(e&Xg*Wj-(e Qz}Yv prepare(B8,Zc l,Zc r,Ys T4){He=Uq;Wj=K0;Zc m=0;Wd(own,N,-1)Yz i=l;i<r;Yb j=T6;Y6 j<r&&!brk[j-1])++j;Job&z=Kb[m++];z.at=i;z.to=j;i=j;}Um=m;if(T4)Th(Kb,Kb+m);po[0]=pp[0]=pi[0]=0;Ya<m;i++H8&z=Kb[i]Y9 a=z.at,b=z.to;Zc low=0,Hd=N;Wn Jk=Xy;own[u]=i;low=Xh low,Kg-k+a);Hd=Y2 Hd,Qk-k+a);}z.Wq=b-a;z.early=T4?r-Hd-z.Wq:low-l;z.late=T4?r-low-z.Wq:Hd-l;z.o=Up;z.p=Uw Zq T4)Qh(z.o,z.p);z.Jd=Zz[T4?b-1:a];z.X2=Zz[T4?a:b-1];po[T6]=po[i]+z.o;pp[T6]=pp[i]+z.p;pi[T6]=pi[i]+z.Wq;Jg[i]=i;}sort(Jg,Jg+m,J2){Zd Kb[i].late
<Kb[j].late;});Ya<m;i++)Kb[Jg[i]].Z2=i;Zc Vu=l?Zz[l-1]:N,Yu=r<N?Zz[r]:N;Kb[m].X2=T4?Yu:Vu;Kb[m].Jd=T4?Vu:Yu;Z4 arc=[&]Y4{Zd T4?w(b,a):w(W3;}Yz Ud<=m;a++Jk=Kb[a].X2,b=a==m?0:a+1,v=Kb[b].Jd;Za z=arc(Kh;Ja[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(T4?Ll[u]-res[v]:res[u]-Ll[v]))+alpha0*(T4?Ll[u]:res[u]));}Ya<=m;i++){Job&d=Kb[i];d.pref={};d.V9={}Zq i<m)Y1=d.at;k<d.to;k Hk v=Xy Yz a:(T4?K2[v]:Cp)Lu own[a]>=0&&own[a]!=i)d.V9.mark(own[a]);}Za Qg[K]Y9 nn=0,ind[K]Y9 k=i==m?0:T6;Xi<=m;j++Qi Vn=arc(d.X2,Kb[j].Jd)-Ja[j]+share[j?j-1:m]-share[i];Xp[W6=Vn/He;if(Vo&&j!=m&&j!=i&&j!=k Qi ns=T4?Ka(Kb[j].Jd,d.X2):Ka(d.X2,Kb[j].Jd)Zq ns>0.01)Vn+=0.12*He*ns;Vf j==m||j==i||j==k Uh z=Vn-disp*He*(.014*abs(pi[k]-pi[j])+.2*Y2 4,Xh{0,Kb[j].early-pi[k],pi[k]-Kb[j].late}))H4 nn==degree&&Qg[nn-1]>=z Xv t=Y2 nn,degree-1);Y6 t&&Qg[Pm<z)Qg[t]=Qg[Pm,ind[t]=ind[Pm,--t;Qg[t]=z;ind[t]=j;nn=Y2 nn+1,degree);}Xi<nn;j++)d.pref.mark(ind[j]);}}Yv scan(Zk,X8,Zc l,Zc r,Ys T4,Za Tk){prepare(s,Vc,l,r,T4)Y9 m=Um;Line*x=X1,*y=after;x[0]={Y8(m),Y8(m),0,m,0,0}Y9 n=1,Z1=-1,ix=Ts Hd=1.e-12,low=-1.;Zc owner=0,id0=-1;Za ev=fee*He*(.4+1.2*Qe),eta=noise*He*1.7*Qe Vh inv=W9*Xz/He;ev/=He;eta/=He;Ya<4096;i++)noise0[i]=eta*Bq[Vb Vl];Yk<m&&n;k++Ps Zc num=0;Hf++Y9 C7[256]={}Vh floor=low-margin;Ko suffix={~Y8(k+1).a&Y8(m).a,~Y8(k+1).b&Y8(m).b}Yz j=0;j<n;j++H8&t=x[j];Ko a=t.rem;Zc w=Jg[t.due.Wv()],expires=Kb[w].late,at=t.tm;if(expires<at Xv v=t.X2;Ko heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Y9 gaps=heads.Yq();Ko Kv=(heads|Kb[v].pref)&a;Zc Bl=heads.Wv(H4 Bl+1<m&&a.has(Bl+1))Kv.mark(Bl+1)Zq expires==at)Kv={},Kv.mark(w);Y6 Kv Yb i=Kv.pop();Z4&z=Kb[i]Zq z.early>at||z.late<at||(i!=w&&expires<at+z.Wq)||(z.V9&a)Xv g=gaps+Zc(i&&a.has(i-1))+Zc(a.has(T6))-Pf(g>cap)Zf ll C=Pd(i!=Bl){Ko b=a&Y8(i);Y6 b Jk=b.Wv()Y9 e;if(u<64){U64 Q5=(~b.a)&(Hl<<u)Zq Q5){e=Xo(Q5);b.a&=(Hl<<e)Le{e=64;b.a=0;}}Y0{U64 Q5=(~b.b)&(Hl<<(u-64));e=64+Xo(Q5);b.b&=(Hl<<(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Za d=t.Xp+Xp[v][i]-C*inv;Ko tail=a;tail.del(i)Zq tail.a==suffix.a&&tail.b==suffix.b Qi Xb=d+Xp[i][W2 Zq Xb>Hd)Hd=Xb,Z1=k,owner=j,id0=i;}Zn h=t.hash^Uf[i]Y9 b=(h+Uf[i]*13585u)H5;Za fit=d-ev*g+noise0[Vb&4095]Zq fit<floor&&n>Yy/2&&h!=0 Xv e;if(tab[b]==Hf&&C1[loc[b]].code==h&&C1[loc[b]].Kb==i){e=loc[b]Zq d<=C1[e].raw)Zf C7[cutbin[e]]--Le tab[b]=Hf,loc[b]=e=num++Y9 bin=84+Zc(V0(fit-low)*bins,-84.,171.));C7[bin]++;cutbin[e]=bin;C1[e]={d,fit,h,j,(J8)i};}}Zc cap=Yy,Hg=255;Y6 Hg>0&&cap>C7[Hg])cap-=C7[Hg--]Zq num>=Yy)low+=(Hg-84)/bins;Y0 low=Xh-2.5,low-.2);n Q2 Ud<num&&n<Yy;a Hk b=cutbin[a]Zq b<Hg||(b==Hg&&--cap<0)Xv j=n++;Z4&c=C1[a]Y9 i=c.Kb;Z4&z=Kb[i];Z4&t=y[j];t=x[c.src];route[k][j]={(J8)c.src,(J8)i};t.Xp=c.raw;t.rem.del(i);t.due.del(z.Z2);t.tm+=z.Wq;t.X2=i;t.hash=c.code;}Qh(x,y)Pb Z1>=0 Yb ids[M];ids[Z1]=id0;ix=owner;Y1=Z1-1;k>=0;k--H8 z=route[k][ix];ids[k]=z.Kb;ix=z.father;}Z4 p=Zz;Zc a=T4?r-pi[Z1+1]:l;Yk<=Z1;k++H8&z=Kb[ids[T4?Z1-k:k]]Yz j=z.at;j<z.to;j++)p[a++]=Zz[j]Pb!X4(p))Zd;if(Ux>B)W9=Y2 32.,W9*1.35);Y0{W9=Xh 1.,W9*.91)Zq scoreF(p)>s.F()+1.e-12)s.Ww p),Yj}}}Yv apply(Zk,X8,Za Tk){Y6 Zw<Tk H8[l,r]=select(s,Vc)Y9 a=r-l;scan(s,Vc,l,l+a,Zt(2),Tk);}}};Yd polish(Zk,Ls){Z7>firstSucc(N),lastPred(N);Ys Hh=Kp Y6 Hh&&Zw<Z2){Hh=Zp Zb Ud<N&&Zw<Z2;a++)Zb Wq=1;Wq<=4;Wq++)Zb dir=0;dir<2;dir++)Zb d=1;d<N;d++){Ua m;Xx=Pd(dir==0){Tx=a+Wq;Vx=Qj+d-1 Le{Qj=a;Vx=a+Wq-1;Vz=a-d;Vf Vz<0||Vx>=N||Qj>Vx)Xk Wp Zq Ue,1)>Wg&&Jb(W4){Vp;Hh=Kp}Vf Ph)Xk U4
Yb fs=N,lp=-1;B1:K2[Ut]])fs=Y2 fs,Vy)Yz u:V9[Ut]])lp=Xh lp,Kr);firstSucc[i]=fs;lastPred[i]=lp;}Zb Ud+2<N&&Zw<Z2;++a Yb x=Zz[a],cMax=Y2{H6,hi[x],firstSucc[a]-1})Yz c=a+2;c<=cMax;++c Yb y=Zz[c]Zq lo[y]>a||lastPred[c]>=a)Zf Ua m{};Xx=1;Tx=-1;Vx=c;deltaSwap(W4 Zq Ue,1)>Wg&&Td(W4){Vp;Hh=Kp Xk}}}}Yj}Yd Ql(Zr&Qa,Qx&Wh){Zr Qb;Qb.Ww Wh);Ys improves=Qa.Xb>B?Qb.Xb<Qa.Xb:Qb.Xb<=B&&Qb.F()>Qa.F()+Wg;if(improves&&X4(Wh)){Qa=Lv(Qb);Yr(Qa);}Cm mergeChains(Zk,X8,Zc X3,Zc Xf,Za Hi){Yp Chain{Z7>jobs,required;Zg<ll>Wb{0};}Un[2];Z7>color(N,-1),Qg(N,0)Y9 Xl=0;Ub run=1+Zt(6)Yz k=X3;k<Xf;Yb Tk=Y2 Xf,k+1+Zt(run))Zj;k<Tk;++k C9=Xy;Chain&c=Un[Xl];color[v]=Xl;c Qd.Ky;Qg[v]=Zc(c Qd Yl);c.Wb.Zm c.Wb.Hm+Jo);}Xl^=1;Vf Ty.Xt)Zd;Zb d=0;d<2;++d)B1:Un[d]Qd Yb Bw Q2 u:Cp Lu color[u]==1-d)Bw=Xh Bw,Qg[u]);Un[d].required.Zm Bw);}Ub n0=Un[0]Qd Yl,n1=Ty Yl,To=2*(n1+1);Vk Xm=-1e100;B5>dp((n0+1)*To,Xm);Zg<Zn char>Qw(dp Yl,0);Ub Vu=V4(X3-1),after=V4(Xf);Vk gainWeight=Qo+s.G);Z4 arc=Xn u,W5 gainWeight*sv(Kh Uv(Kh;};dp[0]=dp[1]=0;Ya<=n0;++i)Xi<=n1;++j Yb Wc=i*To+2*j,k=X3+i+j;if(dp[Wc]==Xm&&dp[Wc+1]==Xm Xv prev0=i?Un[0]Qd[i-1]:Vu,prev1=j?Ty[j-1]:Vu;ll Cj=L0+Yn[X3]+Un[0].Wb[i]+Un[1].Wb[j]Yz d=0;d<2;++d Yb h=d?j:i,other=d?i:j;Zh Chain&c=Un[d]Zq h==Zc(c Qd Yl)||c.required[h]>other Xv v=c Qd[h]Zq k<V5||k>Vs Uh f0=dp[Wc]+arc(prev0,v),f1=dp[Wc+1]+arc(prev1,v)Y9 dest=d?Wc+3:Wc+To;dp[Lt=Xh f0,f1)-Hi*Za(Cj*Uc)/B;Qw[Lt=f1>f0;}}Zc i=n0,j=n1,off=i*To+2*j;Zc d=dp[off+1]+arc(Ty.Hm,after)>dp[off]+arc(Un[0]Qd.Hm,after);Z7>p=Zz;Y1=Xf-1;k>=X3;--k Yb Je=Qw[i*To+2*j+d];Hq=d?Ty[--j]:Un[0]Qd[--i];d=Je;}Ql(s,p);Cm Hj(Zk,X8,Zc Yy,Zc maxRun,Za Hi,Ls){Yp Unit{Zc Bx,end,By,latest;ll Wb,Z3;};Zg<Unit>Um;Z7>owner(N)V8 Yb b=Y2 N,a+1+Zt(maxRun));Unit u{a,b,0,N,Up,Uw}Yz h=a;h<b;++h C9=Zz[h];owner[v]=Um Yl;u.By=Xh u.By,V5-(h-a));u.latest=Y2 u.latest,Vs-(h-a));}Um.Zm u);a=b;}Ub n=Um Yl;Yy=Y2 Yy,n);Ub masks=1<<(Yy-1),Jv=2*Yy,Wu=masks*Jv;Vk Xm=-1e100;Z7>needed(n*Yy,0)Yz X1=0;X1<n;++X1)Zb t=0;t<Yy&&X1+t<n;++t){Zh Unit&u=Um[X1+t]Yz h=u.Bx;h<u.end;++h)Zb p:V9[Zz[h]]Yb idx=owner[p]Zq idx>=X1&&idx!=X1+t)needed[X1*Yy+t]|=1<<(idx-X1);}}Vk Wj=Qo+s.G);B5>link(n*(4*Yy+1))Yz Ud<n;++a)Zb b=Ld,a-2*Yy);b<Y2 n,a+2*Yy+1);++b Yb x=Zz[Um[a].end-1],y=Zz[Um[b].Bx];link[a*(4*Yy+1)+2*Yy+b-a]=Wj*sv(x,y)Uv(x,y);}B5>dp(Wu,Xm),Yu(Wu);Zg<Zn J8>back((n+1)*Wu);Z7>Yq(masks),advance(1<<Yy)Yz m=1;m<masks;++m)Yq[m]=Yq[m>>1]+(m&1)Yz m=1;m<(1<<Yy);++m)advance[m]=(m&1)?1+advance[m>>1]:0;dp[Yy-1]Q2 Jh=0;Jh<n;++Jh Y7(Jh&7)Lq&&Ph)Zd;fill(Yu.Ym,Yu.Qm,Xm)Yz m=0;m<masks;++m Yb X1=Jh-Yq[m]Zq X1<0||X1>=n Xv Ji=m<<Pf(n-X1<Yy&&(Ji>>(n-X1))Xv Qs=Um[X1].Bx;ll Cj=L0+Yn[Qs]Yz Q5=Ji;Q5;Q5&=Q5-1){Zh Z4&u=Um[X1+Us(Q5)];Qs+=u.end-u.Bx;Cj+=u.Wb Wo Jx=((1<<Y2 Yy,n-X1))-1)&~Ji Zj;Jx;Jx&=Jx-1 Yb t=Us(Jx),b=X1+t Zq(needed[X1*Yy+t]&~Ji)||Qs<Um[b].By||Qs>Um[b].latest Xv combined=Ji|(1<<t),Jf=advance[combined],dest=(combined>>(Jf+1))*Jv+Yy+t-Jf;Za Z1=Xm;Zc Ja Q2 z=0;z<Jv;++z Qi Kn=dp[m*Jv+z]Zq Kn==Xm Xv a=X1+z-Yy;if(a>=0)Kn+=link[a*(4*Yy+1)+2*Yy+b-a]Zq Kn>Z1){Z1=Kn;Ja=m*Jv+z;}Vf Z1==Xm)Zf Z1-=Hi*Za(Cj*Um[b].Z3)/B;if(Z1>Yu[Lt){Yu[Lt=Z1;back[(Jh+1)*Wu+Lt=Ja;}}}dp.Qh(Yu)Wo z=max_element(dp.Ym,dp.Ym+Jv)-dp.Ym Zq dp[z]==Xm)Zd;Z7>p(N)Y9 end=N;Zb Jh=n;Jh>0;--Jh Yb X1=Jh-Yq[z/Jv],idx=X1+z%Jv-Yy;Zh Z4&u=Um[idx];end-=u.end-u.Bx;Bm(Lx+u.Bx,Lx+u.end,p.Ym+end);z=back[Jh*Wu+z];}Ql(s,p);Cm exactBudget(Zk Y7 N>18||Lf<=B)Zd;Ub Bt=1<<N;Zg<ll>Cj(Bt,L0),Z1(Bt,B+1);Zg<Zn char>Qw(Bt);Z7>Bw(N,0);Wy)Zb p:Cp)
Bw[v]|=1<<p;Z1[0]Q2 Vq=0;Vq<Bt;++Vq Y7 Vq)Cj[Vq]=Cj[Vq&(Vq-1)]+O[Us(Vq)]Zq Z1[Vq]>B Xv Qs=C8(Vq)Yz X3=(Bt-1)^Vq;X3;X3&=X3-1 C9=Us(X3)Zq(Bw[v]&~Vq)||Qs<V5||Qs>Vs)Zf ll Xb=Z1[Vq]+Cj[Vq]*Uc+Jo*POUT[v]Y9 dest=Vq|(1<<v)Zq Xb<Z1[Lt){Z1[Lt=Xb;Qw[Lt=v;}}Vf Z1.Hm<=B){Z7>p(N)Y9 Vq=Bt-1;Y1=H6;k>=0;--k){Hq=Qw[Vq];Vq^=1<<Hq;}s.Ww p);Yj}}Jj smallSearch(Zk,Ls){Z7>Wh(N),Bw(N);Wy)Q3)Bw[v]|=1<<u;Zn visits=0;Ys stopped=Zp Z4 dfs=[&](Z4&&self,Pa,Zc Vq,ll Cj,ll Xb,Za g,Za e)->Yv{if((++visits&4095)Lq&&Ph)stopped=Kp if(stopped||Xb>B)Zd;if(k==N Qi f=logq(g)-Za(Xb)/B-0.002*e;if(f>U6){s.Ww Wh);Yj}Zd;}Wy Lu!(Vq&(1<<v))&&Vs<k)Zd;Wy Y7(Vq&(1<<v))||(Bw[v]&~Vq)||V5>k Xv X2=k?Wh[Pl:-1;Wh[k]=v;self(self,k+1,Vq|(1<<v),Cj+Jo,Xb+Uc*Cj+POUT[v]*Jo,g+sv(Pj,e+rv(Pj);}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;Cm exactWindowDP(Zk,Ls Y7 Ph)Zd;Zg<Z7>>C(N+1);Zg<ll>forcedO(N+1,L0)Y9 maxC=0;Yk<=Hr){Wy Y7 Vs<k)forcedO[k]+=Jo;Vm V5<k&&Vs>=k)C[k].Ky;}maxC=Xh maxC,Wm C[k]Yl)Zq maxC>20)Zd;}Zg<Z7>>bitOf(N+1,Z7>(N,-1));Yk<=Hr)Zb Hv<Wm C[k]Yl;++b)Ht[C[k][b]]=b;Z4 solveLinear=[&]Cn Wj,Za Z3)->Z7>{Yp St{Zi Vq;X5 X2;Za Kn;Zc Qw;};Zg<Zg<pair<X5,X5>>>Hc(N+1);Zg<Zg<St>>lay(2);lay[0].Zm{0u,-1,Be,-1});V3 HSIZE=1<<20,MAX_ST=24000;Zg<Zu>hkey(HSIZE,Hl);Z7>hval(HSIZE,-1),Tp;Tp.reserve(16384);Yk<Hr Y7(k&7)Lq&&Ph)Zd{}Y9 Bz=0,Jy=-1;Z7>elig;Wy)if(V5<=k&&Vs>=k){elig.Ky Zq Vs==k Y7 Ht[v]>=0)Bz|=1<<Ht[v];Y0 Jy=v;}}Zc szK=Wm C[k]Yl,nextBit[22]Yz Hv<szK;++b)nextBit[b]=bitOf[W2[C[k][b]];Yp EI{Zc v,ob,nb;Zi preq;};Zg<EI>einf;B1:elig){Ys blk=Zp Zi preq Q2 u:Cp Y7 Qk<k Xv bu=Ht[u]Zq bu>=0)preq|=1u<<bu;Y0{blk=Kp Xk}Vf!blk)einf.Zm{v,Ht[v],bitOf[W2[v],preq});}Z4&curL=lay[k&1];Z4&Jz=lay[!(k&1)];Jz.clear()Yz Qs:Tp){hkey[Qs]=Hl;hval[Qs]=-1;}Tp.clear()Yz si=0;si<Wm curL Yl;++si){Zh St&st=curL[si];Zi missM=Kx Bz&~st.Vq;Zc nMiss=C8(missM)+(Jy>=0?1:0)Zq nMiss>1)Zf ll Cj=forcedO[k];Zi mm=st.Vq,proj=0;Y6 mm Yb b=Us(mm);mm&=mm-1;Cj+=O[C[k][b]]Y9 nb=nextBit[b]Zq nb>=0)proj|=1u<<nb;}for(Zh Z4&ei:einf C9=ei.v;if(ei.ob>=0&&((st.Vq>>ei.ob)&1u)Tv nMiss==1 Y7 Jy>=0 Y7 v!=Jy)Zf}Vm ei.ob<0||!((missM>>ei.ob)&1u))Zf Vf(ei.preq&~st.Vq)!=0)Zf Zi nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Vh lk=st.X2>=0?(Wj*sv(st.Pj Uv(st.Pj):Be;Za nv=st.Kn+lk-Z3*Za(Cj*Uc+Jo*POUT[v])*Xz;Zu Uf=((Zu)nm<<10)|(Zu)(v+1)Y9 h=Jm Uf*0x9e3779b97f4a7c15ULL)>>(64-20));Y6 hkey[h]!=Hl&&hkey[h]!=Uf)h=(h+1)&(HSIZE-1)Zq hkey[h]==Hl){hkey[h]=Uf;hval[h]=Wm Jz Yl;Tp.Zm h);Jz.Zm{nm,(X5)v,nv,si})Le{Zc ix=hval[h]Zq nv>Jz[ix].Kn){Jz[ix].Kn=nv;Jz[ix].Qw=si;}}}Vf Jz.Xt)Zd{}Zq Jz Yl>MAX_ST){J7(Jz.Ym,Jz.Ym+MAX_ST,Jz.Qm,[](Zh St&a,Zh St&b){Zd a.Kn>b.Kn;});Jz.U5(MAX_ST);}Hc[W2.reserve(Jz Yl)Zj Z4&v:Jz)Hc[W2.emplace_back(v.X2,v.Qw);}Z4&fin=lay[N&1]Zq fin.Xt)Zd{}Y9 bi Q2 i=1;i<Wm fin Yl;++i)if(fin[i].Kn>fin[bi].Kn)bi=i;Z7>ord(N)Y9 ci=bi;Y1=N;k>=1;--k){ord[Pl=Hc[k][ci].Wv;ci=Hc[k][ci].Xw;}Zd ord;}Vh Z3=Uj;Zb it=0;it<5&&Zw<Z2;++it Qi Wj=Qo+(U2?s.G:Ha.G));Z4 p=solveLinear(Wj,Z3)Zq p.Xt)Xk ll c=Ux Vh prevBest=U6;Ql(s,p)Zq c>B)Z3=Y2 1e6,Z3*2.5+0.5);Vm Z3>Uj)Z3=Xh Uj,0.5*(Uj+Z3));Vm it>=1&&fabs(U6-prevBest)<Wg)Xk}}Zc main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Vk TL=atof(envs("ROUTE_TL","4.75"));RNG Vc(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);readAll();N Pi;L0=Xu;B=Xu;Qv.U5(N);O.U5(N);L7.U5(N);POUT.U5(N);Bd=0;Vv){Qv[i]=readReal();O[i]=Xu;L7[i]=Xu;POUT[i]=Xu;Bd+=Qv[i];C0+=L7[i]*L0+O[i]*POUT[i];}SR.assign(Zx)N*N,0)Py]=Y2 B4,100000u)Py]|=Y2
B4,1000u)<<17;Zc M Pi;K2.Wz,{});V9.Wz,{})Yz e=0;e<M;e++Jk Pi-1,v Pi-1;K2[u].Ky;Cp.Zm u);}lo.U5(N);hi.U5(N);Vv){lo[i]Pi-1;hi[i]Pi-1;}U=Bd+100.0*(H6);Xz=Uj/Cn)B;Pc;Vv)Cf}Vh maxRowS Q2 Ud<N;a++Qi m Q2 Hv<N;b++)m=Xh m,sv(W3);maxRowS+=m;}Tc=Xh Uj,Bd+0.7*maxRowS);toll=.15;slotPrices();K9(Uj/Tc);Uz;Cs>Q7;Z7>edf=Kw[](Zc,W5 Vt(v);}H4 edf.Xt||!X4(edf)){V1 none(N,0);edf.clear();edfFrom(none,0,&edf);}Pk"edf",edf}H4 N>1)Pk"sidney",Q6(sidneyOrder(Y2 TL*0.14,Zw+0.55)))}H4 N>1)Pk"nn",Kw[](Zc X2,W5 X2<0?1e-9*Vt(v):wEdge(Pj;})})Vh Qu=Pd(N>1&&N<=600)Pk"cc",Q6(cycleCoverPath(Qu))}H4 N>10)jointSeeds(Q7,Vc,TL*0.13);Zr Jp;Ys have=Zp Za bestSeedF=-Z8;ll We=numeric_limits<ll>::Xh)Zj Z4&[name,p]:Q7 Y7!X4(p))Zf ll c=Ux Vh f=scoreF(p);Ys better=!have||(c<=B&&(We>B||f>bestSeedF))||(c>B&&We>B&&c<We)Zq better){Jp.Ww p);have=Kp bestSeedF=f;We=c;}Vf!have Y7!X4(edf))Zd 1;Jp.Ww edf);}Yr(Jp);Ys exact=N<=10&&smallSearch(Jp,TL*0.8)Zq N>=2&&!exact){exactBudget(Jp);exactWindowDP(Jp,Y2 TL*0.25,Zw+0.45)H4 Jp.Xb>B){Hj(Jp,Vc,7,1,1e10,TL*0.2)Yz Js=0;Js<8&&Jp.Xb>B&&Zw<TL*0.18;++Js)mergeChains(Jp,Vc,0,N,1e6)Yz restart=0;Jp.Xb>B&&Zw<TL*0.96;++restart){Zr Tq=Jp;if(restart%3==1){Zh Z4&p=Q7[Zt(Q7 Yl)].Xw;if(X4(p))Tq.Ww p);}budgetPhase(Tq,Vc,Y2 TL*0.96,Zw+TL*0.065)H4 Tq.Xb<Jp.Xb)Jp=Lv(Tq)Zq Jp.Xb>B)Hj(Jp,Vc,7,1+Zt(5),1e10,TL*0.96);}}Yr(Jp);{Zc mobility=0;U4)mobility+=hi[i]-lo[i]Vh cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;anneal(Jp,Vc,TL*(N<50?.962:cutoff),.7);Jp=U2?Jp:Ha;if(N>=50&&!U2 Qi tm=Zw Zq Ho)Ct.945,tm+TL*0.05));buildNetEdges()Vh preBF=U6;Ze Band w;w.apply(Jp,Vc,TL*.98)Zq Ho&&U6>preBF+Wg&&Zw<TL*.990){Jp=Ha;Ct.992,Zw+TL*0.015),Ld,Ho-960));}}}Zr s=U2?Jp:Ha;polish(s,TL*0.994)Zq!U2&&Zw<TL){s=Ha;polish(s,TL);}}Qx&out=U2?Jp.p:Ha.p;string buf Qf){buf+=to_string(out[Bf?H6-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;}
