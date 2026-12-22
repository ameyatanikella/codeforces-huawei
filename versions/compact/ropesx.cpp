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
#define Zy s.p
#define Zz size_t
#define Z0 best
#define Z1 range
#define Z2 deadline
#define Z3 price
#define Z4 auto
#define Z5 [505]
#define Z6 Ze inline
#define Z7 Zg<Zc
#define Z8 numeric_limits<Za>::infinity()
#define Z9 Zb v=0;v<N;
#define Ya Zb i=0;i
#define Yb ){Zc
#define Yc Zd Zp
#define Yd Ze void
#define Ye Zb u=0;u<N;u++)
#define Yf s.invQG
#define Yg Zb u=0;u<N;u++
#define Yh Zk,Zh Move&m
#define Yi s.pos
#define Yj offerBest(s);
#define Yk Zb k=0;k
#define Yl .size()
#define Ym begin()
#define Yn s.PO
#define Yo Zb u=0;u<N;
#define Yp struct
#define Yq recent.count
#define Yr offerBest
#define Ys bool
#define Yt Zd true;
#define Yu count
#define Yv next
#define Yw void
#define Yx Zh Zk
#define Yy s.PP
#define Yz width
#define Y0 min(
#define Y1 recent
#define Y2 precedenceBlock(s
#define Y3 (Zc a,Zc b)
#define Y4 else
#define Y5 while(
#define Y6 ){if(
#define Y7 prefix
#define Y8 ;Zc
#define Y9 sizeof(Zc)
#define Xa Zb j=0;j
#define Xb Zb a=0;a
#define Xc cost
#define Xd weight
#define Xe distance
#define Xf max(
#define Xg IN[IP]>='0'&&IN[IP]<='9')
#define Xh right
#define Xi 524287)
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
#define Xv Zy[k]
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
#define X7 forbidden
#define X8 RNG&rng
#define X9 total
#define Va rng.Yv()
#define Vb rng
#define Vc frac
#define Vd iters
#define Ve Ze Zc
#define Vf 131071)
#define Vg }if(
#define Vh scale
#define Vi Ze Za
#define Vj Zh Za
#define Vk Y4 if(
#define Vl Zb v:succ
#define Vm ;Za
#define Vn delta
#define Vo netEdgeTotal
#define Vp Zb k
#define Vq &65535
#define Vr applyMove(s,m)
#define Vs Zb u:pred[v]
#define Vt mask
#define Vu >>17)
#define Vv hi[v]
#define Vw smithRatio
#define Vx before
#define Vy coalFwd
#define Vz Ya<N;i++
#define V0 accepted
#define V1 Yi[v]
#define V2 m.c
#define V3 m.a
#define V4 Zg<char>
#define V5 coalBwd
#define V6 constexpr Zc
#define V7 s.at
#define V8 lo[v]
#define V9 x=Zy[a],y=Zy
#define Ua clamp(
#define Ub Z9 v++)if
#define Uc Move
#define Ud Zh Zc
#define Ue PIN[v]
#define Uf deltaF(s,m
#define Ug Zb b=0;b
#define Uh key
#define Ui )Zf Za
#define Uj (IN[IP++]-'0')
#define Uk Zy[i
#define Ul dGi;s.Ei+=m.dEi;s.syncGE(
#define Um 1.0
#define Un units
#define Uo chain
#define Up ;Zb
#define Uq Za Z3,Za Zv
#define Ur Yn[b]-Yn[a]
#define Us .001+38*Y0.01,Yf)
#define Ut invT
#define Uu __builtin_ctz
#define Uv prepareIncoming()
#define Uw -0.002*rv
#define Ux Yy[b]-Yy[a]
#define Uy fullCost(p)
#define Uz depth
#define U0 prevDepth
#define U1 makeCandidates()
#define U2 r.Z1
#define U3 IN[IP]==
#define U4 BEST.p.Xs
#define U5 Ya<N;++i
#define U6 resize
#define U7 BEST_F
#define U8 freeAll
#define U9 multiplier
#define Wa reject
#define Wb memory0
#define Wc tokens
#define Wd offset
#define We fill_n
#define Wf bestSeedCost
#define Wg u][v]
#define Wh 1e-12
#define Wi order
#define Wj carry
#define Wk slope
#define Wl feasibleSamples
#define Wm Z6 Ys
#define Wn (Zc)
#define Wo Vp=a;k<b;k++
#define Wp ;}Zc
#define Wq deltaBlock(s,m)
#define Wr len
#define Ws BADN
#define Wt coin
#define Wu cells
#define Wv first
#define Ww init(
#define Wx >>32)
#define Wy Z9++v
#define Wz assign(N
#define W0 Zo::Xe
#define W1 win.X9
#define W2 k+1]
#define W3 a,b)
#define W4 s,m)
#define W5 Zc v){Zd
#define W6 i][j]
#define W7 Xc+=m.dC;s.Gi+=m.Ul)
#define W8 rebuild
#define W9 costPrice
#define Qa incumbent
#define Qb candidate
#define Qc 1ULL<<
#define Qd .jobs
#define Qe Vb.uni()
#define Qf ;Yk<N;k++
#define Qg pred
#define Qh rank
#define Qi swap
#define Qj ){Za
#define Qk m.b
#define Ql hi[u]
#define Qm considerRoute
#define Qn end()
#define Qo Um/Xf Um,Qsum
#define Qp (e&Xi*.001*Yf
#define Qq ;Zi e=Zl[x][y]
#define Qr memcpy
#define Qs pos
#define Qt row
#define Qu coverBound
#define Qw credit
#define Qx parent
#define Qy Zh Z7>
#define Qz ;memmove(p
#define Q0 >>19)*.000002;
#define Q1 v=Y1.Yv[u]
#define Q2 >>19)
#define Q3 cutoff=Xf 0.,ans.Uh-noise)-center
#define Q4 bits
#define Q5 repairToward
#define Q6 seeds
#define Q7 alpha
#define Q8 prior
#define Q9 feasibleMove
#define Ja altered
#define Jb from
#define Jc prev
#define Jd shift
#define Je dueOrder
#define Jf layer
#define Jg selected
#define Jh Ze Ys
#define Ji Yb u
#define Jj m.dGi
#define Jk Zc((
#define Jl m.dEi
#define Jm O[v]
#define Jn cur
#define Jo gap
#define Jp alternatives(s);U1;initQ(Zs);Uv
#define Jq pass
#define Jr unit
#define Js edgeScale
#define Jt extension
#define Ju span
#define Jv nextMerge
#define Jw available
#define Jx mustFresh
#define Jy nxtL
#define Jz V2+1
#define J0 Zy.data()
#define J1 Xm i,Zc j
#define J2 s,Vb,m
#define J3 refreshValues(s);refreshBad(s)
#define J4 v=0;Y5 Xg v=v*10
#define J5 x=Zy[p1],y=Zy[p2
#define J6 PREFN
#define J7 nth_element
#define J8 short
#define J9 netEdgeFreq
#define Ka netStrength
#define Kb job
#define Kc Ze Z7
#define Kd Zh Yh
#define Ke Zh{Zd
#define Kf lo[u]
#define Kg u,v)
#define Kh r.Yv()
#define Ki Zj Zz i=0;i
#define Kj ;Zh Zi M=0x1FFFFu;Jj=Jk n1&M)
#define Kk 56&15)<activeP&&na)u=active[(
#define Kl val
#define Km Mask
#define Kn true;
#define Ko m.dC
#define Kp Yi[u]
#define Kq y==x||y==x+1)Yc
#define Kr Y3{Zd(a<0||b<0)
#define Ks changed
#define Kt ranking
#define Ku choices
#define Kv scheduleBy(
#define Kw (Zi)
#define Kx Zm v)
#define Ky .002*rv
#define Kz Yf*.001
#define K0 Zk,Zo&w
#define K1 ;Xb<N;a++
#define K2 flow
#define K3 remCount
#define K4 lambda
#define K5 precedenceSwap
#define K6 edgePrices
#define K7 BEST
#define K8 scal
#define K9 gain
#define Ha trace
#define Hb high
#define Hc generation
#define Hd minbin
#define He improved
#define Hf costWeight
#define Hg frontierSearch
#define Hh Xf 0
#define Hi ~0ULL
#define Hj back()
#define Hk template<class
#define Hl net.n
#define Hm Xr&&Zs
#define Hn p[k]
#define Ho N;++k
#define Hp crossed[u]
#define Hq bitOf[k]
#define Hr pair<Zc,Zc
#define Hs temp+(b-a)
#define Ht Yb p1=V3,p2=V2
#define Hu Uc m Zq!propose(J2)Ui d=Uf
#define Hv Za)Gi*0.001;E=(Za)Ei*0.001
#define Hw ;Jl=Jk n1 Vu+(n2 Vu+(n3 Vu
#define Hx Jl+=Jk t Vu+(z Vu)-Jk l Vu
#define Hy Wj>=0?Wj:coins[Va&4095]/Ut
#define Hz win
#define H0 )Zq
#define H1 ++Yb
#define H2 >>16
#define H3 N-1
#define H4 ){Z4
#define H5 [i])
#define H6 (branch?Xw:Z0)
#define H7 seen
#define H8 bid
#define H9 soft
#define La )if(
#define Lb s.Xc
#define Lc ]Zq v<0)Yc
#define Ld Yx,RNG&r,Uc&m
#define Le Kd Xj=V2,lenA=b-a,lenB=c
#define Lf H1 w=Hh,Xf LOK[j]-sh,HIK
#define Lg ANC_W
#define Lh indeg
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
#define Ls ;}Y4
#define Lt refresh(s
#define Lu Zy.Ym
#define Lv Z3,Zv
#define Lw tableQ[u]
#define Lx -Jk o1 Vu+(o2 Vu+(o3 Vu
#define Ly Qk-V3,y=Jz-Qk,t Z5 Zq x
#define Lz Zc(PIN H5,X5(lo H5,X5(hi H5
#define L1 Zq t>Z2)Xk Za Vc=(t-Xz)
#define L2 fullGEi(Zy,s.Gi,s.Ei);s
#define L3 PIN
#define L4 ANC_BS
#define L5 DESC_BS
#define L6 placed
#define L7 listSchedule
#define L8 QG_EST
#define L9 feasibleSwap
#define Ta gammaX
#define Tb old
#define Tc update
#define Td reverse
#define Te origin
#define Tf retried
#define Tg stop
#define Th target
#define Ti closeWindows
#define Tj reflect
#define Tk stride
#define Tl touched
#define Tm attempt
#define Tn logq(G
#define To 0;Za
#define Tp tax[Wg
#define Tq minv[j]
#define Tr )Zf if(
#define Ts invQ[v]
#define Tt V3=a;Qk
#define Tu Uo[1]Qd
#define Tv Ub(rem[v]
#define Tw w[Zx)a*n+nxt
#define Tx ;mx=Xf mx,w);sum+=w*Xd
#define Ty rev
#define Tz res
#define T1 syncGE(
#define T2 -Yn
#define T3 i+1
#define T4 =0;Zb
#define T5 Uk-1]
#define T6 BADA[U2(Ws)]
#define T7 p+x,Y9*y)
#define T8 s.W8(V3,V2);
#define T9 SR[Zx)a*N+b]
#define Ba H3;i>=0;i--Ji=topo[i]
#define Bb Jj+=Jk t&Vf+(z&Vf)-Jk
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
#define Bn protectedTo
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
#define B6 indexRows()
#define B7 Yx,X8
#define B8 BESTV[a]
#define B9 sv(W3*Yf
#define Ca Zl[a][b]
#define Cb Xj=m.j,d=Jz
#define Cc w=0;w<W;w++
#define Cd data0[i]={Zc(O H5,Lz
#define Ce Ki<q Yl;i++)for(Z4&e
#define Cf t,Y9*x)Ls{Qr(t,T7 Qz
#define Cg Qq;Zd Tz[x]+H8[y]-Qp
#define Ch ctx
#define Ci add
#define Cj ans
#define Ck }Yd
#define Cl (Za
#define Cm skipWs()
#define Cn &&Yq>=4
#define Co (Vd&8191)Lm
#define Cp Zg<pair<string,Z7>>
#define Cq net.solve(Jn,Y0 TL*
#define Cr ++Jq){U5 Qj Z0=-1e6
#define Cs e.cap>Wh&&lvl[e.to]
#define Ct Jk o1&M)+(o2&M)+(o3
#define Cu Yc Xx=2;Tt=b;V2=d-1
#define Cv ;Bb l&Vf+(h&Vf);Hx+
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
#define C9 ;Vg
#define Pa propagateWindows()
#define Pb 0;if
#define Pc };Yp
#define Pd 1;if
#define Pe w.Y7
#define Pf Zw>=Z2
#define Pg =Wn Xt
#define Ph X1,v)
#define Pi Q6.Zm{
#define Pj k-1]
#define Pk t-1]
#define Pl w.Vn(s
#define Pm (k<64?a:b)
#define Pn ready.push({Vv,v})
#define Po *Xy,-0.5*Vh,2.0*Vh
#define Pp Y6!(k&3)&&Zw>Tg)Xk
#define Pq p=J0+V3,x=Ly<y){Qr
#define Pr [i]-Tz[j]:Xd[W6-H8
#define Ps ;Zi l=sr(x,v),h=sr
#define Pt ,z=sr(y,v)Cv(h Vu)
#define Pu j Lf[j]+sh))Tx[j];
#define Pv Ki<Zx)N*N;i++)SR[i
Yp RNG{Zu s;explicit RNG(Zu x):s(x?x:88172645463325252ULL){}Zu Yv(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Za uni(){Zd(Yv()>>11)*(Um/9007199254740992.0)Wp Z1(Zc n){Zd Wn(((Yv()Wx*(Zu)Kw n)Wx;}};Ze Zh char*envs(Zh char*k,Zh char*d){Zh char*v=getenv(k);Zd v?v:d;}Ze V4 IN;Ze Zz IP=0;Yd readAll(){IN.U6(1<<22);Zz Wr=0 Zj;;Y6 Wr==IN Yl)IN.U6(IN Yl*2);Zz r=fread(IN.data()+Wr,1,IN Yl-Wr,stdin)Zq r==0)Xk Wr+=r;}IN.U6(Wr);IN.Zm 0);Ck Cm{Y5 IN[IP]&&(U3' '||U3'\n'||U3'\r'||U3'\t'||U3'\v'||U3'\f'))IP++;}Ze ll Xt{Cm;ll J4+Uj;Zd v;}Ze Zi B3{Cm;Zi J4+Kw Uj;v*=1000;if(U3'.'){IP++;Zi Vh=100;Y5 Xg{v+=Vh*Kw Uj;Vh/=10;}}Zd v;}Vi readReal(){Cm Vm J4+Uj Zq U3'.'){IP++Vm f=0.1;Y5 Xg{v+=Uj*f;f*=0.1;}}Zd v;}Ve N;Ze ll L0,B;Ze B4>Qv;Ze Zg<ll>O,L3,POUT;Ze Zg<Zi>SR;Ze Zg<Z7>>Bc,Qg;Kc>lo,hi;Vi Bd,U;Z6 Zi sr Kr?0u:T9;}Ln sv Kr?Be:Cl)(T9&0x1FFFFu)*0.001;}Ln rv Kr?Be:Cl)(T9 Vu*0.001;}Ln logq(Za G){Zd U==0?Be:log(Xf Bd+G,Wh));}Vi Xy=Um;Ln dlogqFast(Za G,Za invQG,Za dG Y6 U==0)Zd Be;if(invQG>Um||Bd+G+dG<Um)Zd Tn+dG)-Tn)Vm x=dG*invQG;if(x>=0.05||x<=-0.05)Zd Tn+dG)-Tn);Zd x*(Um-x*(0.5-x*(Um/3.0-x*0.25)));}Ln fastAccept(Za z Qj zc=z>-20.0?z:-20.0;zc=zc<Be?zc:Be;int32_t Q4=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Qr(&r,&Q4,sizeof r)Vm v=z>-20.0?Cl)r:Be;Zd z>=Be?Um:v;}Jh Bf;Ze ll Cw;Ze ll fullCost(Qy&p){ll Ch=0,c=Cw;Zb a:p){c+=L3[a]*Ch;Ch+=O[a];}Zd c;Ck fullGEi(Qy&p,ll&Gi,ll&Ei){Gi=Ei=0;Yk+1<N;k++){Zi v=SR[Zx)Hn*N+p[W2];Gi+=v&0x1FFFFu;Ei+=v>>17;}Ck fullGE(Qy&p,Za&G,Za&E){ll Gi,Ei;fullGEi(p,Gi,Ei);G=(Hv;}Vi scoreF(Qy&p Qj G,E;fullGE(p,G,E);Zd Tn)-Cl)Uy/Cl)B-0.002*E;}Jh X4(Qy&p Y6(Zc)p Yl!=N)Yc Z7>Qs(N,-1)Qf Y6 Hn<0||Hn>=N||Qs[Hn]!=-1)Yc Qs[Hn]=k;}Ye{if(Qs[u]<Kf||Qs[u]>Ql)Yc Vl[u]La Qs[u]>=Qs[v])Yc}Yt}Yp Data{Zc o,p;X5 e,l;};Ze Data data0 Z5;Kc>topo;Ve Lg=0;Ze Zg<Zu>L4,L5;Wm isAnc Y3{Zd(L4[Zx)a*Lg+(b>>6)]>>(b&63))&1ULL;}Wm hasInter Y3{Zh Zu*da=&L5[Zx)a*Lg],*ab=&L4[Zx)b*Lg]Up w=0;w<Lg;++w)if(da[w]&ab[w])Yt Yc}Wm Bg Y3{Zd a!=b&&!isAnc(W3&&Xf lo[a]+1,lo[b])<=Y0 hi[a]+1,hi[b])&&!hasInter(W3;Ck Pa{Z7>Lh(N,0);Ye Vl[u])Lh[v]++;topo.clear();Z7>st;Ye if(!Lh[u])st.Zm u);Y5!st.Xs Ji=st.Hj;st.pop_back();topo.Zm u);Vl[u]La--Lh[v]Lm)st.Kx Wp W=(N+63)/64;Lg=W;Zg<Zu>desc(Zx)N*W,0),anc(Zx)N*W,0)Up i=Ba;Vl[u]){desc[Zx)u*W+v/64]|=Qc(v%64)Up Cc)desc[Zx)u*W+w]|=desc[Zx)v*W+w];}}Vz C7=topo[i];Vs){anc[Zx)v*W+u/64]|=Qc(u%64)Up Cc)anc[Zx)v*W+w]|=anc[Zx)u*W+w];}}L4=anc;L5=desc;Z4 members=[&](Zh Zg<Zu>&bs,Zc u){Z7>out;Zb Cc){Zu x=bs[Zx)u*W+w];Y5 x Yb b=Xn(x);out.Zm w*64+b);x&=x-1;}}Zd out;}Up round=0;round<4;round++){Ys Ks=Zp Zb i=Ba;Z7>d=members(desc,u)Zq d.Xs)Zf Z7>hs;Zb v:d)hs.Zm Vv);sort(hs.Ym,hs.Qn)Y8 Z0=Ql Zj Zz k=0;k<hs Yl;k++)Z0=Y0 Z0,hs[k]-Wn(k+1)H0 Z0<Ql){Ql=Z0;Ks=Kn}}Vz C7=topo[i];Z7>a=members(anc,v)Zq a.Xs)Zf Z7>ls;Zb u:a)ls.Zm Kf);sort(ls.rbegin(),ls.rend())Y8 Z0=V8 Zj Zz k=0;k<ls Yl;k++)Z0=Xf Z0,ls[k]+Wn(k+1)H0 Z0>V8){V8=Z0;Ks=Kn}Vg!Ks)Xk}}Jh edfFrom(Zh V4&L6,Zc Xz,Z7>*out=nullptr){Z7>Lh(N,0);Ye if(!L6[u])Vl[u])Lh[v]++;Zg<Z7>>bucket(N+1);priority_queue<Hr>,Zg<Hr>>,greater<Hr>>>ready;Z4 release=Xm v,C8 Y6 V8<=k)Pn;Y4 bucket[V8].Kx;};Ye if(!L6[u]&&Lh[u]Lm)release(u,Xz);Vp=Xz;k<N;k++){Zb v:bucket[k])Pn;bucket[k].clear(H0 ready.Xs)Yc Z4[h,v]=ready.top();ready.pop(H0 h<k)Yc if(out)out->Kx Up w:Bc[v]La--Lh[w]Lm)release(w,k+1);}Yt}Hk Priority,class OnPick>Kc>L7(Priority Bh,OnPick onPick){Z7>Bi(N),due(N),Wi;V4 L6(N);Wy){Bi[v]=Qg[v]Yl;++due[Vv];}Yk<Ho Yb Yu=0,cut=k Zj;cut<N;++cut){Yu+=due[cut]Zq
Yu>=cut-k+1)Xk}Zc Z0=-1,X1=k?Wi.Hj:-1;Za Xo=-Z8;Wy Y6 L6[v]||Bi[v]||V8>k||Vv>cut||Vv<k Ui x=Bh(Ph Zq x>Xo){Z0=v;Xo=x;}Vg Z0<0)Zd{};Wi.Zm Z0);L6[Z0]=1;--due[hi[Z0]];Vl[Z0])--Bi[v];onPick(Z0);}Zd Wi;}Kc>Kv Zh function<Za(Zc,Zc)>&Bh){Zd L7(Bh,[]Wn{});}Kc>Q5(Qy&desired){Z7>Qh(N)Qf)Qh[desired[k]]=k;Zd Kv Xm,W5-Cl)Qh[v];});}Vi L8=Um;Ln wEdge Y3{Zd sv(W3-0.002*L8*rv(W3;}Vi Vw(W5 Jm==0?1e18:Cl)Ue/Cl)Jm;}Yp Dinic{Yp E{Zc to;Za cap;Zc Ty;};Zg<Zg<E>>g;Z7>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Yw Ci(Zc a,Zc b,Za c){g[a].Zm{b,c,Wn g[b]Yl});g[b].Zm{a,0,Wn g[a]Yl-1});}Ys bfs(Zc s,Zc t){fill(lvl.Ym,lvl.Qn,-1);lvl[s]=0;Z7>q{s}Ce:g[q[i]]La Cs<0){lvl[e.to]=lvl[q[i]]+1;q.Zm e.to);}Zd lvl[t]>=0;}Za dfs(Zc v,Zc t,Za f Y6 v==t)Zd f;Zb&i=it[v];i<Wn g[v]Yl;i++){E&e=g[v][i]Zq Cs==lvl[v]+1 Qj d=dfs(e.to,t,Y0 f,e.cap)H0 d>Wh){e.cap-=d;g[e.to][e.Ty].cap+=d;Zd d;}}}Zd 0;}Za K2(Zc s,Zc t Qj f=0;Y5 bfs(s,t)){fill(it.Ym,it.Qn,0);Y5 Za d=dfs(s,t,1e300))f+=d;}Zd f;}V4 sourceSide(Zc s){V4 H7(g Yl,0);Z7>q{s};H7[s]=1 Ce:g[q[i]]La e.cap>Wh&&!H7[e.to]){H7[e.to]=1;q.Zm e.to);}Zd H7;}};Kc>Bj(Zh V4&inSet){Z7>X2(N,0);Ub(inSet[v])Vs)if(inSet[u])X2[v]++;priority_queue<pair<Za,Zc>>pq;Ub(inSet[v]&&!X2[v])pq.push({Vw(v),-v});Z7>out;Y5!pq.Xs C7=-pq.top().Xw;pq.pop();out.Kx Up w:Bc[v]La inSet[w]&&--X2[w]Lm)pq.push({Vw(w),-w});}Zd out;}Kc>sidneyOrder(Lo){V4 rem(N,1)Y8 K3=N;Z7>out;Y5 K3>0&&Zw<Z2){Z7>avail;Tv){Ys ok=Kn Vs)if(rem[u]){ok=Zp Xk}if(ok)avail.Kx Wp zero=-1;Zb v:avail)if(Jm==0){zero=v;Xk}if(zero>=0){out.Zm zero);rem[zero]=0;K3--;Zf}Zc bestV=avail[0]Up v:avail)if(Vw(v)>Vw(bestV))bestV=v;V4 A(N,0);A[bestV]=1;Za K4=Vw(bestV),Vh=1;Tv)Vh+=Ue+K4*Jm Up iter=0;iter<40;iter H1 s=N,t=N+1;Dinic d(N+2)Vm Qs=0;Tv Qj w=Ue-K4*Jm Zq w>0){d.Ci(s,v,w);Qs+=w;}Vk w<0)d.Ci(v,t,-w);Vs)if(rem[u])d.Ci(v,u,1e300);}Za f=d.K2(s,t)Zq Qs-f<=1e-9*Vh)Xk V4 X3=d.sourceSide(s),C(N,0)Vm sp=0,so=B5 cnt=0;Tv&&X3[v]){C[v]=1;sp+=Ue;so+=Jm;cnt++C9!cnt||so<=0)Xk Za nl=sp/so;if(nl<=K4*(1+Wh))Xk K4=nl;A=C;}Z7>part=Bj(A)Up v:part){out.Kx;rem[v]=0;K3--;}Vg K3>0)Zb v:Bj(rem))out.Kx;Zd out;Ck jointSeeds(Cp>&Q6,X8,Lo){Zg<ll>extra(N*N),initial(N);Yo++u)Wy){ll inversion=Xf 0LL,Jm*L3[u]-O[u]*Ue);extra[u*N+v]=inversion;initial[v]+=inversion;}Vj prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zj Za Z3:prices Y6 Zw>Z2)Xk Z4 Cx=initial;Z4 Xo=Xm X1,W5 wEdge(Ph/L8-Z3*Za(Cx[v])/B+0.04*Qe/N;};Z4 picked=Xm u){Wy)Cx[v]-=extra[u*N+v];};Z4 Wi=L7(Xo,picked)Zq X4(Wi))Pi"joint",Lr(Wi)});}}Kc>assignment(Zh B4>&w,Zc n,Za sign){Vj INF=Z8;B4>u(n+1,0),v(n+1,0),minv(n+1);Z7>p(n+1,0),way(n+1,0);V4 used(n+1)Up i=1;i<=n;i++){p[0]=i;Zc j0=0;fill(minv.Ym,minv.Qn,INF);fill(used.Ym,used.Qn,0);do{used[j0]=1;Zc i0=p[j0],j1=To Vn=INF;Vj*Qt=&w[Zx)(i0-1)*n]Up j=1;j<=n;j++La!used[j]Qj Jn=sign*Qt[j-1]-u[i0]-v[j]Zq Jn<Tq){Tq=Jn;way[j]=j0;Vg Tq<Vn){Vn=Tq;j1=j;}}Xa<=n;j++La used[j]){u[p[j]]+=Vn;v[j]-=Vn Ls Tq-=Vn;j0=j1;}Y5 p[j0]!=0);do{Zc j1=way[j0];p[j0]=p[j1];j0=j1;}Y5 j0);}Zd p;}Kc>cycleCoverPath(Za&Qu Yb n=N+1;Vj FORBID=-1e7;B4>w(Zx)n*n,FORBID)K1)Ug<N;b++Y6!Bg(W3)Zf w[Zx)a*n+b]=wEdge(W3;}Z9 v++Y6 V8==0)w[Zx)N*n+v]=Pb(Vv==H3)w[Zx)v*n+N]=0;}Z4 p=assignment(w,n,-1);Z7>nxt(n)Up j=1;j<=n;j++)nxt[p[j]-1]=j-1;Qu=0;Xb<n;a++)Qu+=Tw[a]];Z7>cyc(n,-1);Z4 label=[&](){fill(cyc.Ym,cyc.Qn,-1)Y8 c T4 s=0;s<n;s++La cyc[s]<0 Yb x=s;Y5 cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;}Zd c;}Y8 ncyc=label();Y5 ncyc>1 Qj Z0=-Z8;Zc ba=-1,bb=-1;Xb<n;a++Qj wa=Tw[a]]Up b=a+1;b<n;b++La cyc[a]!=cyc
[b]Qj g=Tw[b]]+w[Zx)b*n+nxt[a]]-wa-w[Zx)b*n+nxt[b]]Zq g>Z0){Z0=g;ba=a;bb=b;}}}Qi(nxt[ba],nxt[bb]);ncyc=label();}Z7>path;Zb x=nxt[N];x!=N;x=nxt[x])path.Zm x);Zd path;}Yp Zr{Z7>p,Qs;Zg<ll>PO,PP;ll Xc=0,Gi=0,Ei=To G=0,E=0,invQG=Um;Yw T1){G=(Hv;invQG=(Bd+G>=Um)?(Um/(Bd+G)):2.0;}Yw Ww Qy&perm){p=perm;Qs.Wz,0);PO.Wz+1,0);PP.Wz+1,0);W8(0,H3);Xc=Uy;fullGEi(p,Gi,Ei);T1);}Yw W8(Zc a,Zc c){Vp=a;k<=c;k++){Qs[Hn]=k;PO[W2=PO[k]+O[Hn];PP[W2=PP[k]+L3[Hn];}}Za F()Ke Tn)-Cl)Xc*Xy-0.002*E Wp at(C8)Ke(k<0||k>=N)?-1:Hn;}Pc Uc{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z6 Yw deltaBlock(Yx,Uc&m Xj=V2;Zc pa=V7(a-1),x1=Zy[a],xb=Zy[b-1],y1=Zy[b],yc=Zy[c],nc=V7(c+1);Zi o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Kj+(n2&M)+(n3&M))-Ct&M))Hw)Lx);ll OA=Ur,PA=Ux,OB=Yn[c+1]T2[b],PB=Yy[c+1]B1[b];Ko=OB*PA-OA*PB;}Wm precedenceBlock(Le-b+Pd(lenA<=lenB){Wo)Zb y:Bc[Xv]Yb q=Yi[y]Zq q>=b&&q<=c)Yc}}Y4{Vp=b;k<=c;k++)Zb x:Qg[Xv]Yb q=Yi[x]Zq q>=a&&q<b)Yc}}Yt}Wm feasibleBlock(Le-b+1;Wo)if(k+lenB>hi[Xv])Yc Vp=b;k<=c;k++La k-lenA<lo[Xv])Yc Zd Y2,m);}Z6 Yw applyBlock(Yh Yb*Pq(t,p,Y9*x)Qz,T7;Qr(p+y,Cf+y,p,Y9*x);Qr(p,t,Y9*y);}T8}Z6 Yw deltaSwap(Yx,Uc&m Ht;Zc J5],a=V7(p1-1),b=Zy[p1+1],c=Zy[p2-1],d=V7(p2+1);Zi o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Kj+(n2&M)+(n3&M)+(n4&M))-Ct&M)+(o4&M))Hw+(n4 Vu)Lx+(o4 Vu);ll OM=Yn[p2]T2[p1+1],PM=Yy[p2]B1[p1+1];Ko=(O[y]-O[x])*PM+O[y]*L3[x]+OM*L3[x]-O[x]*L3[y]-OM*L3[y];}Wm K5(Kd Ht,J5]Up z:Bc[x]Yb q=Yi[z]Zq q>p1&&q<=p2)Yc}Zb z:Qg[y]Yb q=Yi[z]Zq q>=p1&&q<p2)Yc}Yt}Wm L9(Kd Ht,J5]Zq hi[x]<p2||lo[y]>p1)Yc Zd K5(W4;}Z6 Yw applySwap(Yh){Qi(Zy[V3],Zy[V2]);T8}Z6 Zc pickDist(X8 Y6 N<=1)Zd 1;Zu r=Va;Zi hi32=Kw(r Wx,lo32=Kw r;Zc lim=(lo32<3435973837u)?Y0 H3,12):(H3);Zd 1+Wn(((Zu)hi32*Kw lim)Wx;}Ze Zg<Z7>>X6;Kc>Cy,J6;Vi Tz Z5,H8 Z5,Xd B2,Q7,bPrice,Ta;Ve Uz;Vi tax B2,toll;Ze ll prof B2;Ve lowP Z5,highP Z5;Yd slotPrices(){Yg Yb l=0,n=0;ll a Z5;Ub(u!=v Y6 isAnc(Kg||Vv<=Kf)++l;Vk!isAnc(v,u)&&V8<Ql)a[n++]=Jm*L3[u]-O[u]*Ue;}sort(a,a+n);ll*p=prof[u];p[l]=0;Yk<n;++k)p[l+W2=p[l+k]+a[k]Y8 x=lowP[u]=Xf l,Kf),y=highP[u]=Y0 l+n,Ql);ll Bk=*min_element(p+x,p+y+1);Vp=x;k<=y;k++)Hn-=Bk;}Ye Z9 v H1 l=Xf lowP[u],lowP[v]-1),r=Y0 highP[u],highP[v]-1)Zq l>r){Tp=1e5;Zf}Z4 f=Xm k){Zd prof[u][k]+prof[v][W2;};Y5 l<r Yb m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Y4 r=m;}Tp=Xy*f(l);}Ck K6(Za t){Q7=.72;bPrice=.55;Ta=.48;Uz=4;Yo++u)Wy)Xd[Wg=Bg(Kg?sv(Kg*t-Ky(Kg-toll*Tp:-1e9;Zb Jq=0;Jq<Uz;Cr,Xw=Z0;Xa<N;++j Qj q=Jq%2?Xd[j]Pr[j]Zq q>Z0)Xw=Z0,Z0=q;Vk q>Xw)Xw=q;Vg Xw<-10)Xw=Z0<-10?0:Z0;Za&x=Jq%2?H8[i]:Tz[i];x=.55*x+.45*(bPrice*Xw+(1-bPrice)*Z0);}}Ck alternatives(Yx){Zb Jq=0;Jq<2;Cr;Xa<N;++j Y6 Yi[Jq%2?i:j]==1+Yi[Jq%2?j:i]Ui q=Jq%2?Xd[j]Pr[j];Z0=Xf q,Z0)C9 Z0<-10 Ui&x=Jq%2?H8[i]:Tz[i];x=(x+Z0)*.5;}}Ck U1{X6.Wz,{});Xb<N;++a H4&Qt=X6[a];Ug<N;++b)if(Bg(W3)Qt.Zm b)Y8 Yu=Y0 24,Zc(Qt Yl));partial_sort(Qt.Ym,Qt.Ym+Yu,Qt.Qn,Xm x,Zc y){Zd Xd[a][x]-Q7*H8[x]>Xd[a][y]-Q7*H8[y];});Qt.U6(Yu);}Cy.assign(Zx)N*24,0);J6.Wz,0);Xb<N;++a){J6[a]=Wn X6[a]Yl;Bl(X6[a].Ym,X6[a].Qn,Cy.Ym+Zx)a*24);}}Yp LinkHistory{Zc Yv Z5[16];Zn char Cz Z5[16][16],options Z5[16];Yw B6{Vz)Xa<Yu;j H1 n=0;Yk<Yu;k++La Yv[i][k]>=0&&Yv[i][k]!=Yv[W6)Cz[W6[n++]=k;options[W6=n;}}Zc alternative(Zc i,Zc j,Zn C0 Yb n=options[W6;Zd n?Cz[W6[(C0*n)>>8]:j Wp Yu=0,slot=0;Yw save(Yx){U5)Yv[Uk]][slot]=V7(T3);slot=(slot+1)&15;Yu=Y0 Yu+1,16);B6;}};Ze LinkHistory Y1;Ve Vy Z5,V5 Z5;Ve Bm Z5,active Z5
,na;Ve rare,activeP;Vi conf,Q8;Ve bond Z5,Bn Z5;Yd updateCoalitions(B7 Y6 N<4)Zd;Vi ev Z5,tmp Z5;Ya+1<N;++i Yb a=Uk],b=Uk+1];ev[i]=B9 Uw(W3 Y8 freq=0;Xa<Yq;j++)freq+=Y1.Yv[a][j]==b;Bm[a]=freq;Za Jr=.001+40*Yf;Za surplus=ev[i]-Tz[a]-H8[b]Y8 t=Bn[a]==b?Y0 48,bond[a]+2):0;Bn[a]=b;bond[a]=t;ev[i]=surplus+.18*ev[i]+Jr*(.62*freq/16.+.67*t/48.);tmp[i]=ev[i];}na=0;Bm[Zy.Hj]=0;Xa<N;j++La Bm[j]<rare)active[na++]=j;Zc qidx=((H3)*(Yq<8?60:38))/100;J7(tmp,tmp+qidx,tmp+(H3))Vm thr=tmp[qidx]Y8 Xz=0;U5 Y6 T3==N||ev[i]<thr||i-Xz+1>=16||!Zt(16)){Vp=Xz;k<=i;++k){Vy[Xv]=i-k+1;V5[Xv]=k-Xz+1;}Xz=T3;}}}Ve BADA Z5,Ws=0;Vi BESTV Z5;Yd refreshBad(Yx){Ze pair<Za,Zc>Uh Z5;Zc n=0;Yk+1<Ho Yb a=Xv,b=Zy[W2 Vm v=B9 Uw(W3;Uh[n++]={v-Xf v,B8)-Ta*H8[b],a};}Ws=Xf 1,Y0 n,N/10));J7(Uh,Uh+Ws-1,Uh+n);Ya<Ws;++i)BADA[i]=Uh[i].Xw;}Jh propose(B7,Uc&m,Zn Zs=0){Zu r0=Va;Zi b0=Kw(r0 Wx,b1=Kw r0;if(N>=5&&b0<(Zs?3650722201u:2018634629u)Yb x=Wn(((Zu)b1*Kw N)Wx,y;{Ud xb=Yi[BADA[((b1 H2)*Kw Ws)H2]],msk=-Wn((Ws!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}Ud px=Zy[x];Zh Zi cs=Y0 Zs?Zs:24u,Kw J6[px]);Zu r1=Va Y8 prefDir=Pb(Zs Cn&&(r1 Wx<1073741824u C7=Y1.Yv[px][Zt(Yq)Lc y=V1;}Vk!cs||Kw(r1 Wx<687194767u)y=Wn(((Zu)Kw r1*Kw N)Wx;Y4{Zi k1=1u+Kw(((Zu)Kw r1*cs)Wx Y8 entry=Cy[Zx)px*24+Zt(Wn k1)];y=Yi[entry&0xFFFF];prefDir=entry H2;Vg Kq Zu r2=Va Y8 glim=(Zs||Kw(r2 Wx<2576980378u)?Y0 6,N):N;Zc Jo=1+Wn(((Zu)Kw r2*Kw glim)Wx;Zh Ys lt=x<y;Ys sd=(r2&1ULL)!=Pb(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zq Zs&&((r2>>42)&7ULL)<3ULL Yb clen=sd?Vy[Zy[y]]:V5[px];Jo=clen Wp a1=sd?x+1:Hh,x-Jo+1),b1p=sd?y:x+1,c1=sd?Y0 H3,y+Jo-1):y-1;Zc b2=sd?Y0 x,y+Jo):Xf y+1,x-Jo+1);Xx=0;V3=lt?a1:y;Qk=lt?b1p:b2;V2=lt?c1:x;Wq;Yt}if(N>=3&&b1<1073741824u Yb p1=Zt(N),d=1+pickDist(Vb),p2=p1+d;if(p2>=N)Yc Xx=1;V3=p1;V2=p2;Qk=-1;deltaSwap(W4;Yt}Zi rl=Kw(Va Wx Y8 Wr=1+(rl>=2362232013u)+(rl>=3435973837u)Zq rl>=3951369912u)Wr=4+Zt(5)Y8 d=pickDist(Vb),i=Zt(N);Zh Ys fw=(Va&1ULL)!=0;Xx=0;V3=fw?i:i-d;Qk=fw?i+Wr:i;V2=fw?i+Wr+d-1:i+Wr-Pd(V3<0||Qk<=V3||V2<Qk||V2>=N)Yc Wq;Yt}Wm four(B7,Uc&m,Zc Yz,Zc C1){Zu r=Va Y8 x=Zt(N),y Zq(r&7)<2&&Ws)x=Yi[BADA[Zt(Ws)]]Y8 u=Zy[x]Zq(r&24)&&J6[u])y=Yi[Cy[24*u+Zt(1+Zt(Y0 12,J6[u])))]Vq];Vk(r&32)Cn Yb Q1[Zt(Yq)Lc y=V1 Ls y=Zt(N)Zq Kq Zc a=Y0 x+1,y),c=Xf x+1,y)Y8 p=1+Zt(Yz),q=1+Zt(Yz)Zq(r&192)Lm)p=Vy[Zy[y]],q=V5[u]Zq((r>>12)&15)<(Zn)C1)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q Ls b=a+p,d=c+q;if(a<0||b>=c||d>N)Cu;m.j=c;Z4 cross=J1 Yb x=V7(i-1),y=V7(j-1),v=V7(i),w=V7(j)Ps(y,w),t=sr(x,w)Pt;};cross(a,c);cross(b,d);Ko=(Yn[d]T2[b])*(Yy[c]B1[a])-(Yy[d]B1[b])*(Yn[c]T2[a]);Yt}Wm fourPrec(Kd Cb;Wo)Vl[Xv]La V1>=b&&V1<d)Yc Vp=c;k<d;k++)Zb v:Qg[Xv]La V1>=b&&V1<c)Yc Yt}Wm fourFeas(Kd Cb;Wo)if(k+d-b>hi[Xv])Yc Vp=c;k<d;k++La k+a-c<lo[Xv])Lp step=d-c-(b-a)Zq step)Vp=b;k<c;k++La k+step<lo[Xv]||k+step>hi[Xv])Yc Zd fourPrec(W4;Ck fourApply(Yh Cb;Zc temp Z5;Z4 p=J0;Bl(p+a,p+b,temp);Bl(p+c,p+d,Hs)Qz+a+(d-c),p+b,(c-b)*Y9);Bl(temp,Hs,p+d-(b-a));Bl(Hs,Hs+(d-c),p+a);s.W8(a,d-1);}Wm Q9(Kd){Zd Xx==2?fourFeas(W4:Xx==0?feasibleBlock(W4:L9(W4;}Z6 Yw applyMove(Yh Y6 Xx==2)fourApply(W4;Vk Xx==0)applyBlock(W4;Y4 applySwap(W4;s.W7;}Ln deltaF(Kd,Zc phase,Za Z3=Um Y6 phase==0)Zd-Cl)Ko*Xy;Vj v=dlogqFast(s.G,Yf,Cl)Jj*0.001)-Z3*Cl)Ko*Xy-Cl)Jl*2e-6;Zd(Lb+Ko>B&&Ko>0)?-Z8:v;}Vi C2(B7,Zc phase Qj sum=B5 cnt T4 it=0;it<4000&&cnt<600;it++){Hu,phase)Zq d<0&&isfinite(d)){sum+=-d;cnt++;}}Zd cnt?(sum/cnt)/0.9:1e-6;}Ze Zr K7;Vi U7=-Z8;Jh Ja;Yd Yr(Yx Y6 Ja)Zd;if(Lb>B)Zd
;Za f=s.F(H0 f>U7){U7=f;K7=s;}Ck budgetPhase(Zk,X8,Lo){Zr Bo=s;Za T0=C2(s,Vb,0),T=T0,Ut=Um/T,Xz=Zw Zj long it=0;Lb>B;it++Y6(it&255)Lm Qj t=Zw L1/Xf 1e-9,Z2-Xz);T=T0*pow(1e-4,Vc);Ut=Um/T;}Hu,0)Zq d<0&&Qe>=fastAccept(d*Ut)Tr!Q9(W4)Zf Vr Zq Lb<Bo.Xc)Bo=s;}s=Lr(Bo);}Yp Zo{Ze V6 X7=1000000;Ys U8=Zp Zc X9=0,Y7 Z5={},D Z5,U9 Z5;alignas(32)X5 LOK[528],HIK[528],Xd[528];Yw adjust(Yx){Yk<Ho Yb&w=U9[Xv];w=Ua w+(D[k]?2:-1),4,20);}Ww s);Yk<Ho)Y7[W2=Y7[k]+D[k];X9=Y7[N];}Ve Xe(Zc v,C8){Zd Xf{0,V8-k,k-Vv});}Yw refresh(Yx,C8 C7=Xv;LOK[k]=V8-k;HIK[k]=k-Vv;Xd[k]=U9[v];D[k]=Xd[k]*Xe(v,k);}Yw Ww Yx){Yk<Ho)Lt,k)Wp Vx(Zh Uc&m)Ke X9?Y7[Jz]-Y7[V3]:0;}Hk Reject>Ys run(Zc Jb,Zc to,Zc sh,Zc&Xp,Reject&Wa)Zh{Zb j0=Jb;j0<=to;j0+=16 Yb mx=0,sum=Pb(j0+15<=to){Zb j=j0;j<j0+16;Pu}}Y4{Zb j=j0;j<=to;Pu}Vg mx>8)Yc Xp+=sum;if(Wa(Xp))Yc}Yt}Hk Reject>Zc Vn(Kd,Zc Tb,Reject Wa)Zh{if(U8)Zd 0;Ud a=V3,b=Qk,c=V2;if(Xx==2 Yb j=m.j,d=c+1,z=-Tb Zq!run(a,b-1,d-b,z,Wa)||!run(j,c,a-j,z,Wa)||!run(b,j-1,d-j-b+a,z,Wa))Zd X7;Zd z;Vg Xx Yb V9[c],u=Xe(x,c),v=Xe(y,a)Zq Xf Kg>8)Zd X7;Zd Xd[a]*u+Xd[c]*v-D[a]-D[c]Wp Xp=-Tb;if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)Zd X7 Zq!run(a,b-1,c-b+1,Xp,Wa)||!run(b,c,a-b,Xp,Wa))Zd X7;Zd Xp;}Yw Tc(Kd,Zc Xp Y6 U8)Zd;Ud was=X9;X9+=Xp;Ud a=V3,c=V2;if(Xx==1){Lt,a);Lt,c)Ls Vp=a;k<=c;++k)Lt,k)Zq X9){Vp=was?a:0;k<=(was?c:H3);++k)Y7[W2=Y7[k]+D[k]Zq was&&Xp)Vp=c+2;k<=N;k++)Y7[k]+=Xp;}}};Vi rent;Ze Vj blend=0.253,alive=1.29,valuePrice=1.16;Ze Vj drop=2.4;Yd rerank(Yx,Zc u Yb i=Kp,Yu=To r=1./(Us)Vm Uh[24],Vh=0.002+100.0*Yf;Zc*Qt=Cy.data()+24*u;Zb v:X6[u]Yb j=V1,p=V7(j-1)Vm join=sv(Kg*Yf Uw(Kg,lost=sv(p,v)*Yf Uw(p,v)Y8 dv=W0(v,i+(i<j)),du=W0(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yn[j]T2[T3],pm=Yy[j]B1[T3];dCv=Jm*pm-Ue*om;dCu=om*L3[u]-pm*O[u]Ls{ll om1=Yn[T3]T2[j+1],pm1=Yy[T3]B1[j+1],om2=Yn[i]T2[j],pm2=Yy[i]B1[j];dCv=om1*Ue-pm1*Jm;dCu=O[u]*pm2-L3[u]*om2;}Za penV=Vh*Y0 0.5,0.06*dv)+Ua 0.65*Za(dCv)Po)Vm penU=Vh*Y0 0.5,0.06*du)+Ua 0.65*Za(dCu)Po)Y8 entry=((penV<=penU?2:1)<<16)|v;Za forgone=p<0?0:lost-Tz[p]Vm Xo=join-rent*Tp-Ta*forgone-(1-Ta)*H8[v]*Q7-Y0 penV,penU)-Vh*(0.25*abs(i-j)/N)Zq p>=0)Xo-=Q8*Vh*(Bm[p]/16.0)Zq v==X6[u].X0())Xo+=.35*Vh;Za z=join*r,reg=z-(H8[v]+Tz[u])*r,di=abs(T3-j),fee=r*Tp Vm pu=dCu*(r*Xy),pv=dCv*(r*Xy)Vm Li=Ua Y0 pu+.1*du,pv+.1*dv),-1.,3.)Vm Hz=.29*Y0 8.,.2*Y0 du,dv))-.74*Y0 1.,.2*du)-.54*Y0 1.,.2*dv)Vm Lj=1.9*z+3.02*reg-1.16*Xf 0.,reg)-1.18*forgone*r-1.37*Y0 1.,fee);Lj+=Hz-.4*Y0 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X6[u].X0());Lj-=alive*(p>=0?Bm[p]/16.:0.);Lj-=valuePrice*(.39*Ua pu,-1.,3.)+.25*Ua pv,-1.,3.)-.24*Ua Y0 pu,pv),-1.,2.)+.71*Li+.51*Ua Li,0.,2.));Xo=(1.-blend)*Xo*(r*4.9)+blend*Lj-drop*(T3==j)Y8 k=Yu++;Y5 k&&Uh[Pj<Xo){Uh[k]=Uh[Pj;Qt[k]=Qt[Pj;--k;}Uh[k]=Xo;Qt[k]=entry;}}Vi initialExtraPrice(Yx Qj sum=Be;Wy)sum+=abs(Za(Jm)*Yy[N]-Za(Ue)*Yn[N])*Xy;Zd Ua 0.003*N/(sum+0.1),0.45,4.0);}Ve tableQ Z5[32],slotsQ[25][32];Ze Zi Zl B2;Yd fillQ(Zc u,Zn sh Yb cs=Y0 sh,(Zn)J6[u]);Ya<32;++i Yb h=slotsQ[cs][i];Lw[i]=cs?Cy[u*24+h]:u;}Ck initQ(Zn sh){Ya<=N;i++)Zl[i][N]=Zl[N][i]=0;Vp=1;k<=24;++k Qj prob=0,g=B5 j T4 i=1;i<=k;++i)g+=Um/i;Ya<k;++i){prob+=g/k;g-=Um/(T3);Y5 j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Yo++u){fillQ(u,sh);Wy)Zl[Wg=(sr(Kg&Vf+((sr(Kg Vu<<19);}}Ve oldP=2,GAP=6,coalP=3;Wm quick(B7,Uc&m){Zu r=Va Y8 u=Jk Zu(Zi(r))*N)Wx Zq Zc(r>>Kk(r H2 Vq)*na)H2];Vk(r&3)Lm&&Ws)u=BADA[((r H2 Vq)*Ws)H2]Y8 id=0,x=Kp,e=Lw[(r>>35)&31]Y8 v=e Vq;if(Jk r>>47)&7)<oldP Cn){id=((r>>56)*Yq)>>
8;Q1[id]Zq v<0||V7(x+1)==v){id=Y1.alternative(u,id,(r>>4)&255);Q1[id Lc}e=v Wp y=V1 Zq Kq Ys X2=x<y;Ys X3=((e H2)&&((r>>40)&3))?Ys(e Vu:Ys(r>>42&1)Y8 Jo=1+Jk(r>>50 Vq)*GAP)>>14)Zq Jk r>>43)&7)<coalP)Jo=X3?Vy[v]:V5[u];{if(X3?(x+Zc(X2)<V8-8||x+Zc(X2)>Vv+8):(y-Zc(X2)<Kf-8||y-Zc(X2)>Ql+8))Yc Vg!(e H2)&&oldP>Zc(r>>47&7)Cn Yb ref=id;Jo=Pd(X3){Y5 y+Jo<N&&Y1.Yv[Zy[y+Jo-1]][ref]==Zy[y+Jo])++Jo Ls{Y5 x>=Jo&&Y1.Yv[Zy[x-Jo]][ref]==Zy[x+1-Jo])++Jo;}}Zc z=X3?y+Jo:x+1-Jo;Zc a=V3=X2?Y0 x+1,Hh,z)):y;Zc b=Qk=X2?(X3?y:x+1):Y0 x,Xf y+1,z))Y8 c=X2?Xf y,Y0 N,z)):x+1;V2=c-1;Zc i=a?Zy[a-1]:N,j=Zy[b-1],k=Zy[c-1],A=Zy[a],D=Zy[b],C=c==N?N:Zy[c];Zi g=Zl[i][D]+Zl[j][C]+Zl[k][A],h=Zl[i][A]+Zl[j][D]+Zl[k][C];Jj=Zc(g&Xi-Zc(h&Xi;Jl=Zc(g Q2-Zc(h Q2;Ko=(Yn[c]T2[b])*(Ux)-(Yy[c]B1[b])*(Ur);Yt}Ve crossed Z5[6],xc Z5,scan;Vi term,Js;Ze X5 Lk B2;Z6 Zc Bp(Yx,Zc a,Zc c Ji=Zy[a-1],v=Zy[c-1],V9[c];Zd Lk[u][y]+Lk[v][x]-Lk[u][x]-Lk[v][y];Ck pairCuts(Yx,Zc u Yb a=Kp+1,n=0,k[6]Zq a<N)Zb z=0;z<J6[u];z H1 b=Yi[Cy[24*u+z]Vq]Y8 d=abs(b-a)Zq!b||d<2 Xu v=Zy[b-1],V9[b]Y8 A=W0(x,b)+W0(y,a)Y8 B=W0(u,b-1)+W0(v,a-1)Y8 g=Bp(s,W3-Zc(term*28000*Cl(d)/N+.16*Y0 9,Y0 A,B)))H0 n>=6&&g<=k[5]Xu t=Y0 n,5);Y5 t&&k[Pk<g)k[t]=k[Pk,Hp[t]=Hp[Pk,--t;k[t]=g;Hp[t]=y;n=Y0 6,n+1);}xc[u]=n;}Wm braid(Ld,Zc Yz,Zc C1 Ji=U2(N),x=Kp+1 Zq!xc[u]||x>=N)Lp y=Yi[Hp[U2(1+U2(xc[u]))]]Zq x>y)Qi(x,y)Zq!x||x+1>=y)Lp a=0,b=0,c=0,d=To Z0=-1e99;Xa<scan;j++){Zu w=Kh Y8 i=1+Jk(w Wx*Yz)Wx Y8 k=(w&15)<(Zn)C1?i:1+Jk(w>>8 Vq)*Yz)H2)Y8 A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zq!A||A<0||B>=C||D>=N Xu f=w&16?Bp(s,A,C):Bp(s,B,D);ll Xc=(Yn[D]T2[B])*(Yy[C]B1[A])-(Yy[D]B1[B])*(Yn[C]T2[A])Vm q=f-Xc*Js;if(q>Z0)Z0=q,a=A,b=B,c=C,d=D,Ko=Xc;Vg!a)Cu;m.j=c;Z4 Ci=J1 Yb x=T5,y=Zy[j-1],v=Uk],w=Zy[j]Ps(y,w),t=sr(x,w)Pt;};Ci(a,c);Ci(b,d);Yt}Vi coins[4096];Ve multiK,nShift;Wm fan(Ld,Za Ut,Za Z3,Za slack,Za&Wj){Zu a=Kh,b=Kh Y8 u=Jk Zu(Zi(a))*N)Wx Zq Zc(a>>Kk(a H2 Vq)*na)H2];Vk!(a&3)&&Ws)u=BADA[((a H2 Vq)*Ws)H2]Y8 i=Kp+1,e=Lw[a>>35&31],v=e Vq;if(Zc(a>>46&7)<oldP Cn){Q1[(a>>56)*Yq>>8 Lc e=v Wp j=V1 Zq i==j||i-1==j)Yc Ys X3=e H2&&(a>>40&3)?Ys(e Vu:Ys(a>>42&1)Zq X3?W0(v,i-(i>j))>8:W0(u,j-(i<=j))>8)Lp x=i==N?N:Uk],y=!j?N:Zy[j-1];ll q=Yn[j]T2[i],p=Yy[j]B1[i]Vm P=Xy*Z3*p,Q=Xy*Z3*q;Zc Jo=Zc(a>>43&7)<coalP?(X3?Vy[v]:V5[u]):1+Jk(a>>50)*nShift)>>14)Y8 mn=i<j?(X3?j+1:0):j+1,mx=i<j?(X3?N:i-1):i-Pd(mn>mx)Lp k=X3?Y0 mx,j+Jo):Xf mn,i-Jo);Zi l=Zl[Wg,h=Zl[u][x]+Zl[y][v];Vj Vh=Kz;Za th=1/Ut,Z0=B5 kept=-1;Zb t=0;t<multiK;t H1 w=k+(X3?t:-t)Zq w>mx||w<mn)w=X3?mn+t-1:mx-t+Pd(w<mn||w>mx)Xk Zc o=w?Zy[w-1]:N,d=w<N?Zy[w]:N;Zi ge=l+Zl[y][d]+Zl[o][x],Tb=h+Zl[o][d]Y8 dg=Zc(ge&Xi-Zc(Tb&Xi,dr=Zc(ge Q2-Zc(Tb Q2 Vm Wt=coins[b&4095]*th;Za z=slack+dg*Vh-dr*2e-6-(Yn[w]T2 H5*P+(Yy[w]B1 H5*Q+Wt;if(z>Z0){Z0=z;Wj=Wt;kept=w;Jj=dg;Jl=dr;Xk}b>>=12;Vg kept<0)Yc k=kept;V3=Y0{i,j,k});V2=Xf{i,j,k})-1;Qk=i+j+k-V3-V2-1;Ko=(Yn[k]T2 H5*p-(Yy[k]B1 H5*q;Yt}Ve maxBlock,extendC;Jh lift(Yh,Zo&w,Za Wt,Uq,RNG&r Xj=Jz;Ys Xh=b-a<c-b;if(Y0 b-a,c-b)>4||c-a<3)Yc Zu keep[8]={};Z4&Qt=Xh?L5:L4;Z4 Ci=Xm v H4*p=&Qt[Lg*v]Up z=0;z<Lg;z++)keep[z]|=p[z];}Y8 l=Xh?b:a,h=Xh?c:b;Vp=Xh?a:b;k<(Xh?b:c);k++)Ci(Xv)Y8 p Z5,t Z5,n=0,f=0;Ys spread=extendC&&U2(16)<extendC;Zc Jc=-1;Zb d=0;d<h-l;d H1 k=Xh?l+d:h-d-1,x=Xv;Ys force=keep[x>>6]>>(x&63)&1 Zq!force&&spread&&k==Jc){force=Kn Ci(x)C9 force Y6 n>=maxBlock)Yc t[n++]=x;if(spread&&((Xh?Vy[x]:V5[x])>1))Jc=k+(Xh?1:-1)Ls p[a+f++]=x;Vg!n||!f)Yc if(Xh){Bl(Lu+a,Lu+b,p+a+f);Bl(t,t+n,p+c-n)Ls{Td(p+a,p+
a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Bl(Lu+b,Lu+c,p+a+n)Wp dg=0,de=0,Vn=-w.Vx(m),u=V7(a-1),v=u;ll po=Yn[a],dc T4 i=a;i<=c;i H1 x=i==c?V7(c):p[i],y=V7(i);Zi j=sr(u,x),k=sr(v,y);dg+=Zc(j&Vf-Zc(k&Vf;de+=Zc(j Vu-Zc(k Vu;u=x;v=y;if(i==c)Xk Zc d=W0(x,i)Zq d>8)Yc Vn+=d*w.U9[x];dc+=(po-Yn[Yi[x]])*L3[x];po+=O[x]C9 Lb+dc>B||dg*.001*Yf-de*2e-6-Z3*dc*Xy+Wt<=Zv*Vn)Yc Bl(p+a,p+c,Lu+a);s.W8(a,c-1);Lb+=dc;s.Gi+=dg;s.Ei+=de;s.T1);w.Tc(s,m,Vn);Yt}Vi Bq[65536],therm,baseNoise;Ve lenG,keepG;Jh heatBath(Ld,Za Ut,Uq,Za&Wj Yb a=(Ws&&U2(4)Lm)?(Yi[T6]+1)%N:U2(N)Y8 Wr=Y0 N-a,U2(16)<keepG?Vy[Zy[a]]:1+U2(lenG))Y8 b=a+Wr,V9[b-1],lo0=0,hi0=N-Wr;Zb i=a;i<b;i++Ji=Uk];lo0=Xf lo0,Kf-i+a);hi0=Y0 hi0,Ql-i+a)Up v:Qg[u]La V1<a)lo0=Xf lo0,V1+1);Vl[u]La V1>=b)hi0=Y0 hi0,V1-Wr)C9 lo0>hi0)Lp l=V7(a-1),h=V7(b);Z4 Xo=J1){Zi z=sr(i,j);Zd Zc(z&Vf*Kz-Zc(z Vu*2.e-6;}Vm Q7=Z3*Xy*(Ux),beta0=Z3*Xy*(Ur)Vm c0=Xo(l,x)+Xo(y,h)-Xo(l,h)-Q7*Yn[a]+beta0*Yy[a];Zn Vt=Kh Vq;Za T=therm/Ut,ss=B5 Qs=-1;Za Z0=c0+T*baseNoise*Bq[Kh Vq]-Y0 2.e-3,Zv*8);Vp=lo0;k<=hi0+Wr;k++Y6(k>=a&&k<=b)||(k<a?k:k-Wr)<lo0||(k<a?k:k-Wr)>hi0 Xu i=V7(k-1),j=V7(k)Vm z=Xo(i,x)+Xo(y,j)-Xo(i,j)-Q7*Yn[k]+beta0*Yy[k]Vm nx=Bq[(Vt+k)Vq]*T;if(z+nx>Z0)Z0=z+nx,Qs=k,ss=nx;Vg Qs<0)Yc V3=Y0 a,Qs);V2=Xf b,Qs)-1;Qk=Qs<a?a:b;Wq;Wj=Xf 0.,ss);Yt}Ve invK,invQ Z5[12],nr Z5;Yd Uv{Z9 v H1 n=To Qh[12];Ye{if(Xd[Wg<-1e6 Ui x=Xd[Wg-Q7*Tz[u]Y8 t=Y0 11,n)Zq n==12&&x<=Qh[11])Zf Y5 t&&x>Qh[Pk)Qh[t]=Qh[Pk,Ts[t]=Ts[Pk,t--;Qh[t]=x;Ts[t]=u;n=Y0 12,n+1);}nr[v]=n;}}Ve layers;Vi Te,Jt,recovery;Vi weightR,limitR,pruneR,K8;Ze array<ll,3>oldKey[24];Ve U0;Ve tick,Br;Vi caution;Ve dead B2;Ve nextK,stepK;Z6 Yw turn(K0,Zh Uc&m,Zc Xp Y6 w.U8){Vr;Zd Wp*Pq(t,p,Y9*x)Qz,T7;Qr(p+y,Cf+y,p,Y9*x);Qr(p,t,Y9*y)Wp was=w.X9;w.X9+=Xp;Zc Xz=was?Pe[V3]:0;ll o=Yn[V3],r=Yy[V3];Vp=V3;k<=V2;k H1 v=Xv;Z4&z=data0[v];V1=k;Yn[W2=o+=z.o;Yy[W2=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Xd[k]=w.U9[v];w.D[k]=b*Hh,Xf l,h));Pe[W2=Xz+=w.D[k]C9 w.X9 Y6!was)fill(Pe+1,Pe+V3+1,0)Zq!was)fill(Pe+V2+2,Pe+N+1,Xz);Vk Xp)Vp=V2+2;k<=N;k++)Pe[k]+=Xp;}s.W7;}Jh Tf;Jh Ll(K0,Zh Uc&m,Za room,Uq,Zc Uz Y6 Uz==U0)Tf=Zp Zc Tb=w.Vx(m);oldKey[Uz]={Lb,s.Gi,s.Ei};Z4 no=[]Wn{Yc}Y8 v=Pl,m,Tb,no)Zq v==w.X7)Yc room-=v*Zv;if(Uz==U0 H4 fee=J1 Yb x=V7(i),y=V7(j)Zq x<0||y<0)Zd 0. Cg+(e Q0}Vm Qw=Xf{fee(V3-1,Qk),fee(V2,V3),fee(Qk-1,Jz)})Vm held=Zv*Hh,v)Zq room+Y0 held,.38*K8)+Xf Qw,0.)<-(.11*K8+.6*Jt))Yc}turn(s,w,m,v)Y8 cuts[3]={V3,V3+Jz-Qk,Jz}Y8 g=-1;Za low=1e5;Vp:cuts)if(k&&k<N Yb x=Zy[Pj,y=Xv Qq Vm z=Qp-.002*((e Q2*.001)-Tz[x]-H8[y]Zq z<low)g=k,low=z;Vg g>0 Ji=Zy[g-1],v=Zy[g]Y8 limit=Y0 J6[u],stepK)Y8 n=Y0 invK,nr[v])Vm Z0=Uz?-Jt:0.,remain=To Bs=Uz?-Jt-limitR*K8:0.;Za ceiling=Uz?pruneR*K8:0.;Uc more,C3;Zc arg1=N,arg2=N;Zh Ys branch=Uz&&!Tf;Za Xw=Z0,Qw=0.;Zc Ju=limit+n;Zc trials=Ju?nextK:B5 z0=0,Wr=1;Zc a0=Zy[g-1],b0=Zy[g];Zi Tb=Zl[a0][b0]Up t=0;t<trials;t+=2 Yb z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;Zc i=g,j=g;if(z<limit)j=Yi[Cy[u*24+z]Vq];Y4 i=Yi[Ts[z-limit]]+1;Zc Jo=Wr Zq++z0==Ju)z0=0,++Wr;if(i==j||i==j+1 Xu a=Y0 i,j),b=Xf i,j)Y8 xi=i==g?a0:T5,yi=i==g?b0:i==N?N:Uk],xj=j==g?a0:j?Zy[j-1]:N,yj=j==g?b0:Zy[j];Zi one=Zl[xi][yj],two=Tb+(i==g?Zl[xj][yj]:Zl[xi][yi]);ll po=Yn[i],pp=Yy[i],O2=Yn[j]-po,P2=Yy[j]-pp;Zc k0=i>j?Xf a+1,b-Jo):Hh,a-Jo),k1=i>j?Y0 b-1,a+Jo):Y0 N,b+Jo)Zq Uz&&Jo==2 Yb q=T5,p=Zy[j]Y8 L=Xf 2,V5[q]),R=Xf 2,Vy[p]);k0=i>j?Xf a+1,b-L):Hh,a-L);k1=i>j?Y0 b-1,a+R):Y0 N,b+R);}Zb X3=0;X3<2;X3 H1 k=X3?k1:k0;if
(k==a||k==b)Zf Uc h;Zc L=h.a=Y0 a,k),D=Xf b,k),C=h.b=a+b+k-L-D;h.c=D-Pd(L==V3&&D-1==V2&&C==cuts[1]Tr!w.U8&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8)Xu xk=k?Zy[Pj:N,yk=k<N?Xv:N;Zi A=one+Zl[xj][yk]+Zl[xk][yi],Z=two+Zl[xk][yk];h.dGi=Zc(A&Xi-Zc(Z&Xi;h.dEi=Zc(A Q2-Zc(Z Q2;h.dC=(Yn[k]-po)*P2-(Yy[k]-pp)*O2;Za rem=room+h.dGi*.001*Yf-.000002*h.dEi-h.dC*Z3*Xy;Zc d=w.Vx(h)Zq rem+Zv*d<=Bs Xu p=Pl,h,d,Xm z){Zd rem<=Zv*z+Bs;}H0 p==w.X7||rem<=Zv*p+Bs Ui Kl=room+deltaF(s,h,1,Z3)Vm K9=Kl-Zv*p;if(K9<=Bs)Zf array<ll,3>Uh{Lb+h.dC,s.Gi+h.dGi,s.Ei+h.dEi}Y8 ix=Uz;Y5 ix<=U0&&oldKey[ix]!=Uh)ix++Zq ix<=U0 Tr K9>0 Y6!Y2,h))Zf turn(s,w,h,p);Yt}{Z4 weak=Xm x,Zc y Y6 x==N||y==N)Zd 0.;Za q=Tz[x]+H8[y]Qq;Zd q-Qp+.002*((e Q2*.001);}Vm opt=Xf{weak(xi,yj),weak(xj,yk),weak(xk,yi)});K9+=Y0 ceiling,weightR*opt)Zq K9<=H6 Xu x=Zy[L],y=Zy[D-1]Zq tick-dead[x][y]<Br)K9-=caution*K8;if(K9<=H6||!Y2,h)Tr K9>Z0 Y6 branch)C3=more,Xw=Z0,Qw=remain;Z0=K9;more=h;remain=Kl;arg1=x;arg2=y;}Vk h.a!=more.a||h.b!=more.b||h.c!=more.c){C3=h;Xw=K9;Qw=Kl;}Bs=Xf Bs,H6-ceiling);}}Vg more.b Y6 Ll(s,w,more,remain,Lv,Uz-1))Yt dead[arg1][arg2]=tick;if(C3.b&&!Tf){Tf=Kn if(Ll(s,w,C3,Qw,Lv,Uz-1))Yt}}}Uc inv;inv.a=V3;inv.c=V2;inv.b=cuts[1];inv.dC=-Ko;inv.dGi=-Jj;inv.dEi=-Jl;turn(s,w,inv,-v);Yc}Yp Survival{Zc H7=0,n Z5,X1 Z5;Yw Tc(Yx){++H7 Qf Ji=Xv,v=V7(k+1)Zq n[u]&&X1[u]==v)n[u]++;Y4 n[u]=1,X1[u]=v;}}Za strength Y3 Ke n[a]&&X1[a]==b?Y0 1.,Za(n[a])/Xf H7,1)):0.;}}Wb;Yp Trellis{using U64=Zu;Ze V6 M=3841,H=8192,K=12288,J=4096;Yp Arc{J8 v,Jc;Pc Front{Zc tail,Yv;Za score;Pc Set{U64 Uh;Zc head;ll Wc;U64 sig;Pc Map{Set Wu[M+1]Y8 Yu=B5 Qt[H]={};X5 Wv[4][J],Yv[4][M+1];Yw Ww){Yu=0;memset(Qt,0,sizeof(Qt));memset(Wv,0,sizeof Wv)Wp slot(U64 x){Zn g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Y5 Qt[g]&&Wu[Qt[g]].Uh!=x)g=(g+1)&(H-1);Zd g Wp Ci(U64 x,U64 sig=0 Yb&i=Qt[slot(x)]Zq!i){i=++Yu;Wu[i]={x,-1,0,sig};Ug<4;b++H4&w=Wv[b][(sig>>(b*12))&(J-1)];Yv[b][i]=w;w=i;}}Zd i;}}tables[2];Front line[2][K];Arc choice Z5[K];X5 p[M]Z5;U64 Uh[512],Q4[M],tag Z5,Ha[M]Y8 n=B5 Bt=3840;Za Xz=0.283,Yv=Xz;Trellis(){RNG r(93979)Up z=0;z<512;z++){Uh[z]=(Kh&~511ull)|z;if(z<505)tag[z]=Kh&~(U64(J-1)<<((z&3)*12));}}Yw save(Yx,Za Vc Y6 Vc<Yv||n>=Bt||n>=M-1)Zd;copy_n(J0,N,p[n++]);Yv+=(.985-Xz)/Bt;}Yw solve(Zk,Za Tg,Zc Wd=0,Za Z3=1.){copy_n(J0,N,p[n])Y8 r=n+1-Wd;We(Q4,r,0);We(Ha,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->Ww);x->Wu[x->Ci(0)].head=0;u[0]={N,-1,0}Vm Wk=Kz;Za Z0=Wh;Zc end=-1,idx=-1;Za Wj=0;Z4 w=[&]Y3{Zi h=Ca;Zd(h&Xi*Wk-(h Q0}Y8 by[M]Qf Pp y->Ww);Xa<r;j H1 v=p[j+Wd][k];Q4[j]^=Uh[v];Ha[j]^=tag[v];by[j]=y->Ci(Q4[j],Ha[j])Wp q=B5 ref=Xv,Q8=k?Zy[Pj:N;Wj+=w(Q8,ref)T2[k]*L3[ref]*Xy*Z3;Zb h=1;h<=x->Yu;h++){Set&Jb=x->Wu[h]Zq Jb.head<0)Zf Ug<4;b++)Zb t=y->Wv[b][(Jb.sig>>(12*b))&(J-1)];t;t=y->Yv[b][t]){U64 Xp=Jb.Uh^y->Wu[t].Uh;Zc z=Xp&511 Zq(z&3)!=b||z>=N||Xp!=Uh[z]||lo[z]>k||hi[z]<k Ui Kl=-1e30;Zc arg T4 i=Jb.head;i>=0;i=u[i].Yv Qj f=u[i].score+w(u[i].tail,z)Zq f>Kl)Kl=f,arg=i;}Kl-=Jb.Wc*L3[z]*Xy*Z3;Set&to=y->Wu[t];to.Wc=Jb.Wc+O[z]Zq q>=K)Zf choice[k][q]={(J8)z,(J8)arg};v[q]={z,to.head,Kl};to.head=q;if(t==by[r-1]Yb X1=k+1<N?Zy[W2:N;Za f=Kl-Wj+w(z,X1)-w(ref,X1)Zq f>Z0)Z0=f,end=k,idx=q;}++q;}Vg!q)Xk Qi(Kg;Qi(x,y)C9 end<0)Zd;Z4 Cj=Zy;Vp=end;k>=0;k--H4 a=choice[k][idx];idx=a.Jc;Cj[k]=a.v;Vg X4(Cj)&&scoreF(Cj)>s.F()+Wh Y6 fullCost(Cj)<=B)s.Ww Cj),Yj Vk Z3<2.5&&Zw<Tg)solve(s,Tg,Wd,Z3==1.?1.5:2.5);}}};Ze Trellis net;Yp Flow{Zu known Z5[8]={};X5 Jc Z5={},Li Z5=
{}Y8 periods=To turn=1.,nov=1.,response=1.,switched=-1.;Yw observe(Yx,Za Xq Yb dif=0,Ci=0,dist=0 Qf Ji=Xv,v=k==H3?N:Zy[W2;Zu&Qt=known[u][v/64],h=Qc(v&63);dif+=v!=Jc[u];Ci+=!(Qt&h);Qt|=h;dist+=Y0 12,abs(Li[u]-k));Li[u]=k;Jc[u]=v;Vg++periods==1)Zd;Za z=dif+.03*N;turn+=.2*Cl(dif)/N-turn);nov+=.2*(Ci/z-nov)Vm movement=Ua dist/(9.*z)-(1.23-.46*Xq),-.55,.55);response=exp(0.5625*movement)Vm detect=nov;if(switched<0&&Xq<Te&&Xq>=.18&&detect<0.07){switched=Xq;Te=Xq;}}}K2;Yp Pivot{Zc mode=1,extent=12,outer=5;Zc every=2048,C1=5;Za heat=.35,Xz=.28;Yp Option{ll Xc;Za Uh;Zc cut,K9,risk,Xp;Pc List{Option a[16]Y8 n,edge;Yw put(Option q Yb j=n++;Y5 j&&a[j-1].Uh<q.Uh)a[j]=a[j-1],--j;a[j]=q;}Pc Pick{Uc m;Zc mid=0,Xp=To Xo=0,Uh=0;};Vi jitter(Za amp,Zn C0,Zc u,W5 amp*Bq[((C0^Zn(u*509+v))*0x9e3779b9u)H2];}Ys choose(Yx,Zh Zo&w,Zc h,Uq,Za Wt,Za scatter,Zn C0,Pick&Cj){List X2[41],Xh[41]Y8 sizes[2]={};Vj Wk=Kz;Zh Ys clean=Bd+s.G>=1.;Ud f=Zy[h-1],t=Zy[h];Zn Bk=Zl[f][t]Up X3=0;X3<2;X3 H1 n=X3?N-h:h;Z4 groups=X3?Xh:X2;Zb Jd=0;Jd<=Y0 n-1,extent);Jd H1 i=X3?h+Jd:h-Jd;Zc u=X3?Uk]:T5 Zq W0(u,h-1+X3)>8||(!Jd&&mode==2))Zf Z4&q=groups[sizes[X3]];q.n=0;q.edge=u Zq!Jd)q.put({0,0,h,0,0,0});Y4 Zb Wr=1;Wr<=Y0 n-Jd,outer);Wr H1 c=X3?i+Wr:i-Wr;Uc m;V3=X3?h:c;Qk=i;V2=(X3?c:h)-1 Zq!Y2,m))Xk Zc Xp=Pl,m,w.Vx(m),[]Wn{Yc}H0 Xp==w.X7 Xu p=c?Zy[c-1]:N,d=c<N?Zy[c]:N;Zn Tb=Zl[p][d]+Zl[T5][Uk]];Zn Lj=X3?Zl[p][t]+Zl[T5][d]:Zl[p][Uk]]+Zl[f][d]Y8 g=Zc(Lj&Xi-Zc(Tb&Xi,r=Zc(Lj Q2-Zc(Tb Q2;ll money=(Yn[Jz]T2 H5*(Yy[i]B1[V3])-(Yy[Jz]B1 H5*(Yn[i]T2[V3]);q.put({money,g*Wk-r*.000002-money*Z3*Xy-Xp*Zv,c,g,r,Xp})C9 q.n)++sizes[X3];}}Xb<sizes[0];a++)Ug<sizes[1];b++H4&x=X2[a];Z4&y=Xh[b]Y8 u=x.edge,v=y.edge Zq(u==f&&v==t)||(mode==3&&u!=f&&v!=t))Zf Zn e=Zl[Wg Y8 g=Zc(e&Xi-Zc(Bk&Xi,r=Zc(e Q2-Zc(Bk Q2 Vm C4=g*Wk-r*.000002+Wt;Za noise=jitter(scatter,C0,Kg Vm Q3-1.e-12;Ya<x.n;i++H4&l=x.a[i]Zq clean&&l.Uh+y.a[0].Uh<cutoff)Xk Xa<y.n;j++H4&z=y.a[j]Zq clean&&l.Uh+z.Uh<cutoff)Xk Uc m;V3=l.cut;V2=z.cut-1;Qk=Kp+1;m.j=V1;Jj=g+l.K9+z.K9;Jl=r+l.risk+z.risk;Ko=l.Xc+z.Xc;Zc Xp=l.Xp+z.Xp;Za d=Uf,1,Z3)-Zv*Xp;if(d+Wt<=0 Ui X9=d+Wt+noise;if(X9>Cj.Uh)Cj={m,h,Xp,d,X9},Q3-1.e-12;}}}Zd Cj.mid!=0;Ck apply(K0,Zh Pick&Cj H4&m=Cj.m;Zc h=Cj.mid;Z4 b=Lu Zq Qk<h)rotate(b+V3,b+Qk,b+h)Zq m.j>h)rotate(b+h,b+m.j,b+Jz);T8 s.W7;w.Tc(s,m,Cj.Xp);}Ys drive(K0,RNG&r,Za Ut,Uq Yb h=1+U2(H3)Zq Ws&&U2(8)<C1)h=Y0 H3,Yi[T6]+1);Pick a;Zn C0=Kh Zq!choose(s,w,h,Lv,coins[C0&4095]/Ut,heat/Ut,C0,a))Yc apply(s,w,a)Zq!w.X9)Yj Yt}};Yd refreshValues(Yx){Xb<N;++a){B8=-1e9;Zb c:X6[a])B8=Xf B8,sv(a,c)*Yf Uw(a,c)-Ta*H8[c]);}Ck mirror(K0,Zn Zs){Bf=!Bf;Qi(O,L3);Qi(Qg,Bc);Qi(L4,L5);Td(topo.Ym,topo.Qn);Vz Yb l=lo[i];lo[i]=H3-hi[i];hi[i]=H3-l;Cd};Qi(Tz[i],H8 H5;xc[i]=0;Xa<i;j++){Qi(SR[i*N+j],SR[j*N+i]);Qi(Lk[W6,Lk[j]H5;Qi(tax[W6,tax[j]H5;Qi(Xd[W6,Xd[j]H5;Qi(dead[W6,dead[j]H5;}}Zb t=0;t<Yq;t H1 a Z5;We(a,N,-1);Yg Yb Q1[t]Zq v>=0)a[v]=u;}Ye Y1.Yv[u][t]=a[u];}Y1.B6;Z4 flip=[&](Zr&x){Td(x.p.Ym,x.p.Qn);x.W8(0,H3);};Qi(Vy,V5)Zq Wb.H7){Survival tmp{};tmp.H7=Wb.H7;We(tmp.X1,N,-1)K1 Yb b=Wb.X1[a]Zq b>=0)tmp.X1[b]=a,tmp.n[b]=Wb.n[a];}Wb=tmp;Vg K2.periods Yb Tb Z5;We(Tb,N,N)K1){Tb[K2.Jc[a]]=a;K2.Li[a]=H3-K2.Li[a];}copy_n(Tb,N,K2.Jc)K1){K2.known[a][N/64]&=~(Qc(N%64));Ug<a;b++H4&x=K2.known[a][b/64];Z4&y=K2.known[b][a/64]Zq((x>>(b%64))^(y>>(a%64)))&1)x^=Qc(b%64),y^=Qc(a%64);}}}flip(s);flip(K7);w.Ww s)Qf)Pe[W2=Pe[k]+w.D[k];Ya<Hl;i++)Td(net.p[i],net.p[i]+N)Y8 lower Z5,upper Z5;Yg Yb a=Kf,b=
Ql Up v:Qg[u])a=Xf a,V1+1);Vl[u])b=Y0 b,V1-1);lower[u]=a;upper[u]=b;}Vj local=.47,dis=.65,Xc=.72;Ye Ub(Xd[Wg>-100. Yb i=Kp,j=V1;Z4 penalty=Xm a,C8,Zc d Yb Qs=k-(d<k)Vm charge=Za((Yn[k]T2[d])*L3[a]-(Yy[k]B1[d])*O[a])*Xy;Zc Jo=Hh,Xf lower[a]-Qs,Qs-upper[a]));Zd Xc*Ua charge,-.4*K8,2.*K8)+dis*K8*Y0 1.,.24*Jo);}Vm fee=Y0 penalty(u,j,i),penalty(v,T3,j));Xd[Wg=sv(Kg*Yf-Ky(Kg-.075*Tp-local*(fee+K8*.55*abs(i-j)/N);}Jp;J3;}Ze V6 archEvery=32,archLen=5;Ze constexpr Za archStart=.29,archHeat=1.3;Jh arch(K0,RNG&r,Za Ut,Uq Ji=U2(N)Zq Ws&&U2(3)Lm)u=T6 Y8 v=Lw[U2(32)]Vq;if(U2(3)Lm&&nr[u]){v=u;u=Ts[U2(Y0 nr[v],5))]Wp b=Kp+1,c=V1 Zq b+2>c)Lp l=Y0 b,1+U2(archLen)),q=Y0 N-c,1+U2(archLen)H0 U2(2))l=V5[u]Zq U2(2))q=Vy[v]Y8 a=b-l,d=c+q;if(a<0||d>N)Lp lo0=Xf{b+1,Kf-4,V8-5}),hi0=Y0{c-1,Ql+6,Vv+5}H0 hi0<lo0)Yc ll L=Ur,R=Yn[d]T2[c],P=Ux,Q=Yy[d]B1[c]Y8 V9[d-1],i=a?Zy[a-1]:N,j=d==N?N:Zy[d],f=Zy[b],t=Zy[c-1];Zn Ci=Zl[i][f]+Zl[t][j]+Zl[Wg;Zn sub=Zl[i][x]+Zl[u][f]+Zl[t][v]+Zl[y][j]Vm temp=archHeat/Ut;Za Z0=0;Pivot::Pick Cj;Zb h=lo0;h<=hi0;h H1 k=Zy[h-1],z=Zy[h];Zn A=Ci+Zl[k][x]+Zl[y][z],B0=sub+Zl[k][z];Uc m;Tt=b;m.j=c;V2=d-1;Jj=Zc(A&Xi-Zc(B0&Xi;Jl=Zc(A Q2-Zc(B0 Q2;Ko=(Yn[h]T2[b])*P-(Yy[h]B1[b])*L+(Yy[c]B1[h])*R-(Yn[c]T2[h])*Q;Za Qw=coins[Kh&4095]*temp;Za raw=Jj*Kz-Jl*2.e-6-Ko*Z3*Xy+Qw;if(raw+Zv*w.Vx(m)<=Z0)Zf Uc p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;Z4 no=[]Wn{Yc}Y8 X2=Pl,p,w.Vx(p),no)Zq X2==w.X7 Xu Xh=Pl,p2,w.Vx(p2),no)Zq Xh==w.X7 Ui Xp=Uf,1,Z3)+Qw-Zv*(X2+Xh)Zq Xp<=Z0||!Y2,p)||!Y2,p2))Zf Z0=Xp;Cj={m,h,X2+Xh,Xp,Xp}C9!Cj.mid)Yc Pivot::apply(s,w,Cj)Zq!w.X9)Yj Yt}Yp Drift{J8 lag[32]Z5;Zc at=To ema=-1;Za observe(Yx,Zc n,Za goal,Zc Ks,Za Th,Za Q7 Yb different=0,index=at++%n;Vz Ji=Uk],v=V7(T3);different+=lag[index][u]!=v;lag[index][u]=v;Vg at<=n)Zd 1.;Za Bu=(different+.05*N)/(Ks+.05*N)Vm ref=(N*(1.-exp(-Th*8192*n*.46/N))+.05*N)/(goal+.05*N)Vm rel=Ua Bu/ref,.35,2.5)Zq ema<0)ema=rel;ema+=.17*(rel-ema);Zd pow(ema,Q7);}}drift;Yd anneal(Zk,X8,Lo,Za heat=Um,Za mu0=Be Y6 heat>.5&&N>=50)K6(Qo+s.G));Vj curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;Ud mode=1,Yz=4,C1=6;Vj factor=2.09,initprice=0.71,pEnd=0.747;scan=2;term=.6;Za qq=1./L8;Js=29000/(qq*100+.002);U5){xc[i]=0;Xa<N;++j)Lk[W6=Zc(Js*(qq*sv(i,j)-Ky(i,j)));}Js*=Xy;Vj live=0.874,kept=1.4,rho=.27,K4=.05;Za ema=-1;Zc hist Z5;Vz)hist[Uk]]=V7(T3);Ud chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Za&d:Bq Qj u=(Zt(1048576)+.5)/1048576.;d=-log(-log(u));}weightR=.9;limitR=.5;pruneR=.7;K8=Us;layers=7;recovery=2.18;nextK=30;stepK=5;Te=.34;Vj grantW=0.76,gateW=1,radiusW=1.5;Ud freq=8;caution=.6;Br=17;Vj lose=2.52;invK=stepK;if(invK&&N>=50)Uv Vm Xq=0;Vj ramp=lose*1.875,pivot=.018;Ud liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Ya<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP=6;conf=1.5;Q8=.06;rent=.05;Zh Ys adapt=N>=20,Xr=heat>0.5;if(Xr){Yq=Y1.slot=0;We(Vy,N,1);We(V5,N,1);}Za Vh=0.001+38.0*Y0 0.01,Yf)Vm T0=adapt?Vh*(Xr?0.38:0.135):heat*C2(s,Vb,1)Vm Tend=adapt?Vh*0.055:T0*1e-4;Za Ut=Um/T0,adj=Be;long X1=To Xz=Zw,invDur=Um/Xf 1e-9,Z2-Xz);Yj long V0=0,Vd=0;Zo Hz;Zr peak;Za Hb=-Z8;Zc arcs=0 Zj Zh Z4&Qt:Bc)arcs+=Zc(Qt Yl);Zh Zn Zs=N<50?0u:(4*arcs<N?6:13);Ud fq=15-mode;if(Zs)initQ(Zs);Ys H9=Hm&&Lb<=B;if(H9){We(Hz.U9,N,4);Hz.Ww s);Hz.U8=Kn Ye if(Kf||Ql!=H3)Hz.U8=Zp}Za control=Um;Zc Wl=0;Vj extra=(Hm)?initialExtraPrice(s):Be;Za Zv=Be,Z3=Um;Z4 Ti=[&](){H9=Zp if(!W1)Zd;Z4 p=Q5(Zy)Zq X4(p)&&Uy<=B)
s.Ww p);Y4 s=K7;W1=0;Yj}Vm Jv=.625;Za Tj=.45;Za wave=.34,wake=B5 pairA Z5,pairB Z5,paid Z5,np=0;Z4 clearWave=[&](Y6!Ja)Zd;Ya<np;i H1 a=pairA[i],b=pairB[i];SR[a*N+b]-=Zn(paid H5<<17;Ca-=Zn(paid H5<<19;}Ja=Zp np=0;L2.T1 H0!W1)Yj};constexpr Za sens=.92,goalTune=1.1,startLag=.28;V6 tau=15;Ze Pivot dual;RNG pivotRng(Vb.s^0xabb195c18ULL)Zj;;Vd++Y6(Vd&255)Lm Qj t=Zw;tick=1+Br+Zc(Vd>>10)L1*invDur;Xq=Vc;if(Ja&&(Vc>=wake||Vc>=Tj||Vc>=Jv||Vc>=.965))clearWave(H0 H9&&!Ja&&Vc>=wave&&Vc<.925&&Vc+.01<Tj&&Vc+.009<Jv){wave=Vc+.036;wake=Vc+.007;Zc amount=Ua Zc(1.8e6/Ut),60,520);Vp=1;k<N;k H1 a=Zy[Pj,b=Xv Zq Bm[a]<8||pivotRng.Z1(10)Ui Cx=Tz[a]+H8[b]-B9+Ky(W3 Zq Cx<-.55*K8)Zf pairA[np]=a;pairB[np]=b;paid[np++]=amount;SR[a*N+b]+=Zn(amount)<<17;Ca+=Zn(amount)<<19;}Ja=Kn L2.T1)C9 H9&&Vc>=Tj&&Vc<.956&&!(Vd&16383)){Tj+=.25;mirror(s,Hz,Zs);Hb=-1e20;Z4 invert=[](Z4 Qt Yb Jc Z5;We(Jc,N,-1);Vz)if(Qt[i]>=0)Jc[Qt[i]]=i;copy_n(Jc,N,Qt);};invert(hist);Yk<Y0 tau,drift.at);k++)invert(drift.lag[k])C9 H9&&Vc>=archStart&&!(Vd&(archEvery-1)))Xa<Xf 1,256/archEvery);j++)V0+=arch(s,Hz,Vb,Ut,Lv)Zq H9&&dual.mode&&Vc>=dual.Xz&&Vc<.982&&!(Vd&(dual.every-1))&&dual.drive(s,Hz,pivotRng,Ut,Lv))++V0;if(Hm&&Vc>=.08+Wb.H7*.15)Wb.Tc(s)Zq Hm&&!(Vd&16383))K2.observe(s,Vc)Zq Hm Y6!Hl&&Vc>=net.Yv){K6(Yf);Jp;}net.save(s,Vc)C9 Hm&&Vc>=Jv&&Vc<.975&&!U4){Jv+=.085;Zr b=K7;Za f=U7;net.solve(b,Z2,Hh,Hl-960)H0 U7>f+Wh&&U7-s.F()+Zv*W1>(Z3-1)*(K7.Xc-Lb)*Xy){s=K7;if(H9){W1=0;Hz.Ww s);}}Vg N>=20&&(Vd&16383)Lm Y6!Vd||(Vd&Vf==0)J3;Vg Zs Y6 Co)updateCoalitions(s,Vb)Zq Xr&&(Vd&4095)Lm Qj f=s.F(H0 f>Hb){peak=s;Hb=f;Vg(Vd&Vf==0){Y1.save(peak);Hb=-Z8;}Vg(Vd&511)Lm Ji=Jk Vd>>8)%N);rerank(s,u);rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,Zs);fillQ((u+1)%N,Zs)C9 Xr)Z3=Um+initprice*extra*Xf Be,Um-Vc/pEnd);Vk mu0>Be)Z3=Um+mu0*Xf Be,Um-1.2*Vc)C9 H9 Qj u=Vc/stopsoft;if(u>=Um)Ti();Y4{if(Vd&&!W1)++Wl;if(Vd&&Co){control=Ua control*exp(.10*(CH*.18-Wl/32.0)),.04,4.0);Wl=0 Zq!Hz.U8&&(Vd Vq)Lm)Hz.adjust(s);}Zv=Vh*.075*.25*control*pow(2.0/.075,u*u);}Vg adapt&&Vd&&Co Qj rate=(V0-X1)/8192.0;Za decay=Zs&&Xr?fade:0.01;Za Th=factor*(Zs?1.2:Um)*(Xr?0.019:0.003)*pow(decay,Vc*(1+curve*(1-Vc))*cooldown)Y8 changes=0;Vz Yb&h=hist[Uk]],v=V7(T3);changes+=h!=v;h=v;}Za goal=N*(1-exp(-kept*Th*8192/N))Vm Bu=changes/(goal+.02)Zq Hm){Bu*=K2.response;if(Vc>=startLag)Bu*=goalTune*drift.observe(s,tau,goal,changes,Th,sens)C9 ema<0)ema=Bu;ema+=(Bu-ema)*rho;Za step=Ua-K4*log(.025+live*ema+(1-live)*rate/(Th+1e-6)),-.06,.06);adj=Ua adj+step,-1.8,Um);X1=V0;}Ut=Um/(T0*pow(Tend/T0,Vc)*exp(adj));}Jt=recovery/Ut;Uc m;Za Wj=-Pd(Zs&&Vd%GRate==0 Y6!heatBath(J2,Ut,Z3,H9?Zv:0,Wj))Zf}Vk Zs&&(Vb.s>>60)<(Zn)mode Y6!((Vb.s&7)?braid(J2,Yz,C1):four(J2,Yz,C1)))Zf}Vk Zs&&Jk Vb.s>>60))<mode+fq Y6 Wn(Vb.s>>48&15)<chance Y6!fan(J2,Ut,Lv*Y0 10,W1),Wj))Zf}Vk!quick(J2))Zf}Vk!propose(J2,Zs)Ui d=Uf,1,Z3)Zq H9 Yb Tb=Hz.Vx(m)Vm Wt=Hy;Z4 rescue=[&]Cl bump Y6 Xx||Xq<pivot)Zd;Za grant=Wt*(lose+Xq*Xq*ramp)Zq Xq>=Te+.01&&d+grant<=bump&&Jk Vb.s>>34)&15)<freq Y6 d+grant+radiusW*K8<=bump)Zd;Z4 Cx=[&]Y3{if(a<0||b>=N)Zd 0.;Zc V9[b]Cg+(e Q0}Vm opt=Xf{Cx(V3-1,Qk),Cx(V2,V3),Cx(Qk-1,Jz)});grant=gateW*grant+grantW*opt;Vg d+grant>bump&&Y2,m)){Yp Hit{Zn Uh;Zc when;Za Wt;};Ze Hit table[32768];Zn Uh=(Zy[V3]*509u+Zy[Qk])*509u+Zy[V2];Uh=Uh*509u+Zy[Qk-1];Hit&e=table[(Uh*2654435761u)>>17]Zq e.Uh==Uh&&V0-e.when<96&&Wt<e.Wt+.15/Ut)Zd;U0=Xq>=Te?layers:Pb(Ll(s,Hz,m,d+Wt,Lv,U0)){++V0 Zq!W1)Yj}Y4 e
={Uh,Zc(V0),Wt};}}Zq d+Wt+Zv*Tb<=0){rescue(0);Zf}Z4 Wa=Xm x){Zd d+Wt<=Zv*x;}Y8 Xp=Hz.Vn(s,m,Tb,Wa)Zq Xp==Zo::X7||Wa(Xp)Y6!Xx&&Xq>=pivot Yb z0=Zy[V3],z1=Zy[Qk]Y8 pay=Hz.U8?0:Hz.Xd[V3]*Hz.Xe(z0,V3+Jz-Qk)+Hz.Xd[Qk]*Hz.Xe(z1,V3);rescue(Zv*(pay-Tb));}Zf Vg!(Xx==2?fourPrec(W4:Xx?K5(W4:Y2,m))Y6!Xx&&Zc(Vb.s>>50&15)<liftR&&lift(s,m,Hz,Wt,Lv,Vb)){V0++Zq!W1)Yj}Zf Vg!Xx)turn(s,Hz,m,Xp);Y4{Vr;Hz.Tc(s,m,Xp);}}Y4{if(d<0&&d+(Hy)<=0 Tr!Q9(W4)Zf Vr;}V0++Zq!W1&&(d>0||H9||Z3!=Um)&&Lb<=B)Yj}clearWave();Ti();Yj Ws=0;}Ze uint16_t J9 B2;Ve Vo=0;Yd buildNetEdges(Y6!Hl){Vo=0;Zd;}U5)memset(J9[i],0,sizeof(uint16_t)*N)Up r=0;r<Hl;++r){Zh X5*Qt=net.p[r];Yk+1<Ho)J9[Qt[k]][Qt[W2]++;}Vo=Hl;}Ln Ka Y3{if(a<0||b<0||a>=N||b>=N||!Vo)Zd Be;Zd Y0 Um,Za(J9[a][b])/Vo);}Yp Band{using U64=Zu;Yp Km{U64 a,b;Km operator&(Km x)Ke{a&x.a,b&x.b};}Km operator|(Km x)Ke{a|x.a,b|x.b};}Yw mark(C8){Pm|=Qc(k&63);}Yw del(C8){Pm&=~(Qc(k&63))Wp Wv()Ke a?Xn(a):64+Xn(b)Wp pop(Y6 a Yb i=Xn(a);a&=a-1;Zd i Wp i=Xn(b)+64;b&=b-1;Zd i;}Ys has(C8)Ke(Pm>>(k&63))&1 Wp Yu()Ke Bv(a)+Bv(b);}operator Ys()Ke a||b;}};Ze Km Y7(Zc i){Zd{i<64?(Qc i)-1:Hi,i<=64?0ULL:(Qc(i-64))-1};}Ze V6 M=128,H=1<<16,W=1024,K=24;Yp Job{Zc at,to,early,late,Jb,X1,Wr,Z2;ll o,p;Km Qg,pref;Pc Line{Km rem,due;Zc tm,X1;Zn hash;Za Xo;Pc Ed{Za raw,f;Zn code;Zc src;J8 Kb;Pc Back{J8 father,Kb;}Y8 Yz=244,degree=15,Ju=112,cap=6;Za W9=1.;Za fee=0.188,noise=.044,alpha0=.24,disp=.12;Zc cutbin[W*(K+8)]Vm margin=.11,bins=126;Za noise0[4096]Vm wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Z5={}Y8 tries=5,land=2;Za breadth=1.04,capRange=.6,wide=1.4;Hr>select(B7 Yb n=Y0{N,126,Ju/2+Zt(Ju)}H0 Qe>=chance Yb Xz=Zt(N-n+1)Zq Zt(5)Lm)Xz=Zt(2)?0:N-n;We(brk,N,1);Zd{Xz,Xz+n}Wp Yu=Y0 land,(n+10)/11)Vm Jr=Us,cash Z5,Kl Z5;Zc Kt Z5,C4[2]Y8 X2=N,Xh T4 i=1;i<N;i H1 a=T5,b=Uk]Vm ev=B9-Ky(W3;cash[i]=(ev-grip*(Tz[a]+H8[b]))/Jr+mix*(Vo?Ka(W3:Wb.strength(W3);Kt[i-1]=i;}cash[0]=.5;Za g=1.e6;Zc Wv=Zt(N),Xw=Zt(N)Up r=0;r<tries;r H1 i=1+Zt(H3),a=T5 Y8 num=Y0 J6[a],14)Zq!num Xu u=X6[a][Zt(num)]Y8 j=Kp Zq!j||abs(j-i)<n/6||abs(j-i)>capRange*N Ui b=cash[i]+cash[j]+(Tz[a]+H8[u]-sv(a,u)*Yf+Ky(a,u))/Jr;if(b<g)Wv=i,Xw=j,g=b;}C4[0]=Wv;C4[1]=Xw;Za fuzz=wobble*(.5+Qe)Vm w=wide*Y0 N,Xf n,Zc(n*(1+Qe))))Up i=1;i<N;++i Yb d=N;Xa<Yu;j++)d=Y0 d,abs(i-C4[j]))Vm z=(d*Yu-.42*n)/w;Za near=z;Kl[i]=near+breadth*cash[i]-fuzz*Bq[Va Vq];brk[i-1]=0;}J7(Kt,Kt+n-1,Kt+H3,[&]Y3{Zd Kl[a]<Kl[b];});Yk<n-1;k H1 i=Kt[k];X2=Y0 i,X2);Xh=Xf i,Xh);brk[i-1]=1;}X2=Hh,X2-1);Xh=Y0 N,Xh+1)Zq X2<n/6)X2=Pb(N-Xh<n/6)Xh=N;Zd{X2,Xh}Wp Hc=0,tab[H]={},loc[H],own Z5,Je[M],Un;Zn Uh[M]Vm Xo[M][M],share[M],Q8[M],Wk,Jr;ll po[M],pp[M]Y8 pi[M];Job Kb[M];Ed Cz[W*(K+8)];Line X0[W],after[W];Back route[M][W];Band(){RNG gen(212733)Zj Z4&x:Uh)x=gen.Yv();}Za w Y3 Zh{Zi e=Ca;Zd(e&Xi*Wk-(e Q0}Yw prepare(B7,Zc l,Zc r,Ys Ty){Jr=Us;Wk=Kz;Zc m=0;We(own,N,-1)Up i=l;i<r;Yb j=T3;Y5 j<r&&!brk[j-1])++j;Job&z=Kb[m++];z.at=i;z.to=j;i=j;}Un=m;if(Ty)Td(Kb,Kb+m);po[0]=pp[0]=pi[0]=0;Ya<m;i++H4&z=Kb[i]Y8 a=z.at,b=z.to;Zc low=0,Hb=N;Wo Ji=Xv;own[u]=i;low=Xf low,Kf-k+a);Hb=Y0 Hb,Ql-k+a);}z.Wr=b-a;z.early=Ty?r-Hb-z.Wr:low-l;z.late=Ty?r-low-z.Wr:Hb-l;z.o=Ur;z.p=Ux Zq Ty)Qi(z.o,z.p);z.Jb=Zy[Ty?b-1:a];z.X1=Zy[Ty?a:b-1];po[T3]=po[i]+z.o;pp[T3]=pp[i]+z.p;pi[T3]=pi[i]+z.Wr;Je[i]=i;}sort(Je,Je+m,J1){Zd Kb[i].late<Kb[j].late;});Ya<m;i++)Kb[Je[i]].Z2=i;Zc Vx=l?Zy[l-1]:N,Yv=r<N?Zy[r]:N;Kb[m].X1=Ty?Yv:Vx;Kb[m].Jb=Ty?Vx:Yv;Z4 arc=[&]Y3{Zd Ty?w(b,a):w(W3;};Xb<=m;a++Ji=Kb[a].X1,b=
a==m?0:a+1,v=Kb[b].Jb;Za z=arc(Kg;Q8[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(Ty?H8[u]-Tz[v]:Tz[u]-H8[v]))+alpha0*(Ty?H8[u]:Tz[u]));}Ya<=m;i++){Job&d=Kb[i];d.pref={};d.Qg={}Zq i<m)Vp=d.at;k<d.to;k H1 v=Xv;Zb a:(Ty?Bc[v]:Qg[v])La own[a]>=0&&own[a]!=i)d.Qg.mark(own[a]);}Za Qh[K]Y8 nn=0,ind[K]Y8 k=i==m?0:T3;Xa<=m;j++Qj Vn=arc(d.X1,Kb[j].Jb)-Q8[j]+share[j?j-1:m]-share[i];Xo[W6=Vn/Jr;if(Vo&&j!=m&&j!=i&&j!=k Qj ns=Ty?Ka(Kb[j].Jb,d.X1):Ka(d.X1,Kb[j].Jb)Zq ns>0.01)Vn+=0.12*Jr*ns;Vg j==m||j==i||j==k Ui z=Vn-disp*Jr*(.014*abs(pi[k]-pi[j])+.2*Y0 4,Xf{0,Kb[j].early-pi[k],pi[k]-Kb[j].late}))H0 nn==degree&&Qh[nn-1]>=z Xu t=Y0 nn,degree-1);Y5 t&&Qh[Pk<z)Qh[t]=Qh[Pk,ind[t]=ind[Pk,--t;Qh[t]=z;ind[t]=j;nn=Y0 nn+1,degree);}Xa<nn;j++)d.pref.mark(ind[j]);}}Yw scan(Zk,X8,Zc l,Zc r,Ys Ty,Za Tg){prepare(s,Vb,l,r,Ty)Y8 m=Un;Line*x=X0,*y=after;x[0]={Y7(m),Y7(m),0,m,0,0}Y8 n=1,Z0=-1,ix=To Hb=1.e-12,low=-1.;Zc owner=0,id0=-1;Za ev=fee*Jr*(.4+1.2*Qe),eta=noise*Jr*1.7*Qe Vm inv=W9*Xy/Jr;ev/=Jr;eta/=Jr;Ya<4096;i++)noise0[i]=eta*Bq[Va Vq];Yk<m&&n;k++Pp Zc num=0;Hc++Y8 C5[256]={}Vm floor=low-margin;Km suffix={~Y7(k+1).a&Y7(m).a,~Y7(k+1).b&Y7(m).b};Xa<n;j++H4&t=x[j];Km a=t.rem;Zc w=Je[t.due.Wv()],expires=Kb[w].late,at=t.tm;if(expires<at Xu v=t.X1;Km heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Y8 gaps=heads.Yu();Km Ku=(heads|Kb[v].pref)&a;Zc Bk=heads.Wv(H0 Bk+1<m&&a.has(Bk+1))Ku.mark(Bk+1)Zq expires==at)Ku={},Ku.mark(w);Y5 Ku Yb i=Ku.pop();Z4&z=Kb[i]Zq z.early>at||z.late<at||(i!=w&&expires<at+z.Wr)||(z.Qg&a)Xu g=gaps+Zc(i&&a.has(i-1))+Zc(a.has(T3))-Pd(g>cap)Zf ll C=Pb(i!=Bk){Km b=a&Y7(i);Y5 b Ji=b.Wv()Y8 e;if(u<64){U64 Q4=(~b.a)&(Hi<<u)Zq Q4){e=Xn(Q4);b.a&=(Hi<<e)Ls{e=64;b.a=0;}}Y4{U64 Q4=(~b.b)&(Hi<<(u-64));e=64+Xn(Q4);b.b&=(Hi<<(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Za d=t.Xo+Xo[v][i]-C*inv;Km tail=a;tail.del(i)Zq tail.a==suffix.a&&tail.b==suffix.b Qj Xc=d+Xo[i][W2 Zq Xc>Hb)Hb=Xc,Z0=k,owner=j,id0=i;}Zn h=t.hash^Uh[i]Y8 b=(h+Uh[i]*13585u)H2;Za fit=d-ev*g+noise0[Va&4095]Zq fit<floor&&n>Yz/2&&h!=0 Xu e;if(tab[b]==Hc&&Cz[loc[b]].code==h&&Cz[loc[b]].Kb==i){e=loc[b]Zq d<=Cz[e].raw)Zf C5[cutbin[e]]--Ls tab[b]=Hc,loc[b]=e=num++Y8 bin=84+Zc(Ua(fit-low)*bins,-84.,171.));C5[bin]++;cutbin[e]=bin;Cz[e]={d,fit,h,j,(J8)i};}}Zc cap=Yz,Hd=255;Y5 Hd>0&&cap>C5[Hd])cap-=C5[Hd--]Zq num>=Yz)low+=(Hd-84)/bins;Y4 low=Xf-2.5,low-.2);n=0;Xb<num&&n<Yz;a H1 b=cutbin[a]Zq b<Hd||(b==Hd&&--cap<0)Xu j=n++;Z4&c=Cz[a]Y8 i=c.Kb;Z4&z=Kb[i];Z4&t=y[j];t=x[c.src];route[k][j]={(J8)c.src,(J8)i};t.Xo=c.raw;t.rem.del(i);t.due.del(z.Z2);t.tm+=z.Wr;t.X1=i;t.hash=c.code;}Qi(x,y)C9 Z0>=0 Yb ids[M];ids[Z0]=id0;ix=owner;Vp=Z0-1;k>=0;k--H4 z=route[k][ix];ids[k]=z.Kb;ix=z.father;}Z4 p=Zy;Zc a=Ty?r-pi[Z0+1]:l;Yk<=Z0;k++H4&z=Kb[ids[Ty?Z0-k:k]]Up j=z.at;j<z.to;j++)p[a++]=Zy[j]C9!X4(p))Zd;if(Uy>B)W9=Y0 32.,W9*1.35);Y4{W9=Xf 1.,W9*.91)Zq scoreF(p)>s.F()+1.e-12)s.Ww p),Yj}}}Yw apply(Zk,X8,Za Tg){Y5 Zw<Tg H4[l,r]=select(s,Vb)Y8 a=r-l;scan(s,Vb,l,l+a,Zt(2),Tg);}}};Yd polish(Zk,Lo){Z7>firstSucc(N),lastPred(N);Ys He=Kn Y5 He&&Zw<Z2){He=Zp Xb<N&&Zw<Z2;a++)Zb Wr=1;Wr<=4;Wr++)Zb dir=0;dir<2;dir++)Zb d=1;d<N;d++){Uc m;Xx=Pb(dir==0){Tt=a+Wr;V2=Qk+d-1 Ls{Qk=a;V2=a+Wr-1;V3=a-d;Vg V3<0||V2>=N||Qk>V2)Xk Wq Zq Uf,1)>Wh&&Q9(W4){Vr;He=Kn}Vg Pf)Xk U5 Yb fs=N,lp=-1;Vl[Uk]])fs=Y0 fs,V1)Up u:Qg[Uk]])lp=Xf lp,Kp);firstSucc[i]=fs;lastPred[i]=lp;}Xb+2<N&&Zw<Z2;++a Yb x=Zy[a],cMax=Y0{H3,hi[x],firstSucc[a]-1})Up c=a+2;c<=cMax;++
c Yb y=Zy[c]Zq lo[y]>a||lastPred[c]>=a)Zf Uc m{};Xx=1;Tt=-1;V2=c;deltaSwap(W4 Zq Uf,1)>Wh&&L9(W4){Vr;He=Kn Xk}}}}Yj}Yd Qm(Zr&Qa,Qy&Wi){Zr Qb;Qb.Ww Wi);Ys improves=Qa.Xc>B?Qb.Xc<Qa.Xc:Qb.Xc<=B&&Qb.F()>Qa.F()+Wh;if(improves&&X4(Wi)){Qa=Lr(Qb);Yr(Qa);}Ck mergeChains(Zk,X8,Zc X2,Zc Xh,Za Hf){Yp Chain{Z7>jobs,required;Zg<ll>Wc{0};}Uo[2];Z7>color(N,-1),Qh(N,0)Y8 X3=0;Ud run=1+Zt(6);Vp=X2;k<Xh;Yb Tg=Y0 Xh,k+1+Zt(run))Zj;k<Tg;++k C7=Xv;Chain&c=Uo[X3];color[v]=X3;c Qd.Kx;Qh[v]=Zc(c Qd Yl);c.Wc.Zm c.Wc.Hj+Jm);}X3^=1;Vg Tu.Xs)Zd;Zb d=0;d<2;++d)Zb v:Uo[d]Qd Yb Bw=0;Vs)if(color[u]==1-d)Bw=Xf Bw,Qh[u]);Uo[d].required.Zm Bw);}Ud n0=Uo[0]Qd Yl,n1=Tu Yl,Tk=2*(n1+1);Vj Xl=-1e100;B4>dp((n0+1)*Tk,Xl);Zg<Zn char>Qx(dp Yl,0);Ud Vx=V7(X2-1),after=V7(Xh);Vj gainWeight=Qo+s.G);Z4 arc=Xm u,W5 gainWeight*sv(Kg Uw(Kg;};dp[0]=dp[1]=0;Ya<=n0;++i)Xa<=n1;++j Yb Wd=i*Tk+2*j,k=X2+i+j;if(dp[Wd]==Xl&&dp[Wd+1]==Xl Xu prev0=i?Uo[0]Qd[i-1]:Vx,prev1=j?Tu[j-1]:Vx;ll Ch=L0+Yn[X2]+Uo[0].Wc[i]+Uo[1].Wc[j]Up d=0;d<2;++d Yb h=d?j:i,other=d?i:j;Zh Chain&c=Uo[d]Zq h==Zc(c Qd Yl)||c.required[h]>other Xu v=c Qd[h]Zq k<V8||k>Vv Ui f0=dp[Wd]+arc(prev0,v),f1=dp[Wd+1]+arc(prev1,v)Y8 dest=d?Wd+3:Wd+Tk;dp[Lq=Xf f0,f1)-Hf*Za(Ch*Ue)/B;Qx[Lq=f1>f0;}}Zc i=n0,j=n1,off=i*Tk+2*j;Zc d=dp[off+1]+arc(Tu.Hj,after)>dp[off]+arc(Uo[0]Qd.Hj,after);Z7>p=Zy;Vp=Xh-1;k>=X2;--k Yb Jc=Qx[i*Tk+2*j+d];Hn=d?Tu[--j]:Uo[0]Qd[--i];d=Jc;}Qm(s,p);Ck Hg(Zk,X8,Zc Yz,Zc maxRun,Za Hf,Lo){Yp Unit{Zc Bx,end,By,latest;ll Wc,Z3;};Zg<Unit>Un;Z7>owner(N);Xb<N;Yb b=Y0 N,a+1+Zt(maxRun));Unit u{a,b,0,N,Ur,Ux}Up h=a;h<b;++h C7=Zy[h];owner[v]=Un Yl;u.By=Xf u.By,V8-(h-a));u.latest=Y0 u.latest,Vv-(h-a));}Un.Zm u);a=b;}Ud n=Un Yl;Yz=Y0 Yz,n);Ud masks=1<<(Yz-1),Ju=2*Yz,Wu=masks*Ju;Vj Xl=-1e100;Z7>needed(n*Yz,0)Up X0=0;X0<n;++X0)Zb t=0;t<Yz&&X0+t<n;++t){Zh Unit&u=Un[X0+t]Up h=u.Bx;h<u.end;++h)Zb p:Qg[Zy[h]]Yb idx=owner[p]Zq idx>=X0&&idx!=X0+t)needed[X0*Yz+t]|=1<<(idx-X0);}}Vj Wk=Qo+s.G);B4>link(n*(4*Yz+1));Xb<n;++a)Zb b=Hh,a-2*Yz);b<Y0 n,a+2*Yz+1);++b Yb x=Zy[Un[a].end-1],y=Zy[Un[b].Bx];link[a*(4*Yz+1)+2*Yz+b-a]=Wk*sv(x,y)Uw(x,y);}B4>dp(Wu,Xl),Yv(Wu);Zg<Zn J8>back((n+1)*Wu);Z7>Yu(masks),advance(1<<Yz)Up m=1;m<masks;++m)Yu[m]=Yu[m>>1]+(m&1)Up m=1;m<(1<<Yz);++m)advance[m]=(m&1)?1+advance[m>>1]:0;dp[Yz-1]T4 Jf=0;Jf<n;++Jf Y6(Jf&7)Lm&&Pf)Zd;fill(Yv.Ym,Yv.Qn,Xl)Up m=0;m<masks;++m Yb X0=Jf-Yu[m]Zq X0<0||X0>=n Xu Jg=m<<Pd(n-X0<Yz&&(Jg>>(n-X0))Xu Qs=Un[X0].Bx;ll Ch=L0+Yn[Qs]Up Q4=Jg;Q4;Q4&=Q4-1){Zh Z4&u=Un[X0+Uu(Q4)];Qs+=u.end-u.Bx;Ch+=u.Wc Wp Jw=((1<<Y0 Yz,n-X0))-1)&~Jg Zj;Jw;Jw&=Jw-1 Yb t=Uu(Jw),b=X0+t Zq(needed[X0*Yz+t]&~Jg)||Qs<Un[b].By||Qs>Un[b].latest Xu combined=Jg|(1<<t),Jd=advance[combined],dest=(combined>>(Jd+1))*Ju+Yz+t-Jd;Za Z0=Xl;Zc Q8 T4 z=0;z<Ju;++z Qj Kl=dp[m*Ju+z]Zq Kl==Xl Xu a=X0+z-Yz;if(a>=0)Kl+=link[a*(4*Yz+1)+2*Yz+b-a]Zq Kl>Z0){Z0=Kl;Q8=m*Ju+z;}Vg Z0==Xl)Zf Z0-=Hf*Za(Ch*Un[b].Z3)/B;if(Z0>Yv[Lq){Yv[Lq=Z0;back[(Jf+1)*Wu+Lq=Q8;}}}dp.Qi(Yv)Wp z=max_element(dp.Ym,dp.Ym+Ju)-dp.Ym Zq dp[z]==Xl)Zd;Z7>p(N)Y8 end=N;Zb Jf=n;Jf>0;--Jf Yb X0=Jf-Yu[z/Ju],idx=X0+z%Ju-Yz;Zh Z4&u=Un[idx];end-=u.end-u.Bx;Bl(Lu+u.Bx,Lu+u.end,p.Ym+end);z=back[Jf*Wu+z];}Qm(s,p);Ck exactBudget(Zk Y6 N>18||Lb<=B)Zd;Ud Bt=1<<N;Zg<ll>Ch(Bt,L0),Z0(Bt,B+1);Zg<Zn char>Qx(Bt);Z7>Bw(N,0);Wy)Zb p:Qg[v])Bw[v]|=1<<p;Z0[0]T4 Vt=0;Vt<Bt;++Vt Y6 Vt)Ch[Vt]=Ch[Vt&(Vt-1)]+O[Uu(Vt)]Zq Z0[Vt]>B Xu Qs=C6(Vt)Up X2=(Bt-1)^Vt;X2;X2&=X2-1 C7=Uu(X2)Zq(Bw[v]&~Vt)||Qs<V8||Qs>Vv)Zf ll Xc=Z0[Vt]+
Ch[Vt]*Ue+Jm*POUT[v]Y8 dest=Vt|(1<<v)Zq Xc<Z0[Lq){Z0[Lq=Xc;Qx[Lq=v;}}Vg Z0.Hj<=B){Z7>p(N)Y8 Vt=Bt-1;Vp=H3;k>=0;--k){Hn=Qx[Vt];Vt^=1<<Hn;}s.Ww p);Yj}}Jh smallSearch(Zk,Lo){Z7>Wi(N),Bw(N);Wy)Vs)Bw[v]|=1<<u;Zn visits=0;Ys stopped=Zp Z4 dfs=[&](Z4&&self,C8,Zc Vt,ll Ch,ll Xc,Za g,Za e)->Yw{if((++visits&4095)Lm&&Pf)stopped=Kn if(stopped||Xc>B)Zd;if(k==N Qj f=logq(g)-Za(Xc)/B-0.002*e;if(f>U7){s.Ww Wi);Yj}Zd;}Wy La!(Vt&(1<<v))&&Vv<k)Zd;Wy Y6(Vt&(1<<v))||(Bw[v]&~Vt)||V8>k Xu X1=k?Wi[Pj:-1;Wi[k]=v;self(self,k+1,Vt|(1<<v),Ch+Jm,Xc+Ue*Ch+POUT[v]*Jm,g+sv(Ph,e+rv(Ph);}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;Ck exactWindowDP(Zk,Lo Y6 Pf)Zd;Zg<Z7>>C(N+1);Zg<ll>forcedO(N+1,L0)Y8 maxC=0;Yk<=Ho){Wy Y6 Vv<k)forcedO[k]+=Jm;Vk V8<k&&Vv>=k)C[k].Kx;}maxC=Xf maxC,Wn C[k]Yl)Zq maxC>20)Zd;}Zg<Z7>>bitOf(N+1,Z7>(N,-1));Yk<=Ho)Ug<Wn C[k]Yl;++b)Hq[C[k][b]]=b;Z4 solveLinear=[&]Cl Wk,Za Z3)->Z7>{Yp St{Zi Vt;X5 X1;Za Kl;Zc Qx;};Zg<Zg<pair<X5,X5>>>Ha(N+1);Zg<Zg<St>>lay(2);lay[0].Zm{0u,-1,Be,-1});V6 HSIZE=1<<20,MAX_ST=24000;Zg<Zu>hkey(HSIZE,Hi);Z7>hval(HSIZE,-1),Tl;Tl.reserve(16384);Yk<Ho Y6(k&7)Lm&&Pf)Zd{}Y8 Bz=0,Jx=-1;Z7>elig;Wy)if(V8<=k&&Vv>=k){elig.Kx Zq Vv==k Y6 Hq[v]>=0)Bz|=1<<Hq[v];Y4 Jx=v;}}Zc szK=Wn C[k]Yl,nextBit[22];Ug<szK;++b)nextBit[b]=bitOf[W2[C[k][b]];Yp EI{Zc v,ob,nb;Zi preq;};Zg<EI>einf;Zb v:elig){Ys blk=Zp Zi preq=0;Vs Y6 Ql<k Xu bu=Hq[u]Zq bu>=0)preq|=1u<<bu;Y4{blk=Kn Xk}Vg!blk)einf.Zm{v,Hq[v],bitOf[W2[v],preq});}Z4&curL=lay[k&1];Z4&Jy=lay[!(k&1)];Jy.clear()Up Qs:Tl){hkey[Qs]=Hi;hval[Qs]=-1;}Tl.clear()Up si=0;si<Wn curL Yl;++si){Zh St&st=curL[si];Zi missM=Kw Bz&~st.Vt;Zc nMiss=C6(missM)+(Jx>=0?1:0)Zq nMiss>1)Zf ll Ch=forcedO[k];Zi mm=st.Vt,proj=0;Y5 mm Yb b=Uu(mm);mm&=mm-1;Ch+=O[C[k][b]]Y8 nb=nextBit[b]Zq nb>=0)proj|=1u<<nb;}for(Zh Z4&ei:einf C7=ei.v;if(ei.ob>=0&&((st.Vt>>ei.ob)&1u)Tr nMiss==1 Y6 Jx>=0 Y6 v!=Jx)Zf}Vk ei.ob<0||!((missM>>ei.ob)&1u))Zf Vg(ei.preq&~st.Vt)!=0)Zf Zi nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Vm lk=st.X1>=0?(Wk*sv(st.Ph Uw(st.Ph):Be;Za nv=st.Kl+lk-Z3*Za(Ch*Ue+Jm*POUT[v])*Xy;Zu Uh=((Zu)nm<<10)|(Zu)(v+1)Y8 h=Jk Uh*0x9e3779b97f4a7c15ULL)>>(64-20));Y5 hkey[h]!=Hi&&hkey[h]!=Uh)h=(h+1)&(HSIZE-1)Zq hkey[h]==Hi){hkey[h]=Uh;hval[h]=Wn Jy Yl;Tl.Zm h);Jy.Zm{nm,(X5)v,nv,si})Ls{Zc ix=hval[h]Zq nv>Jy[ix].Kl){Jy[ix].Kl=nv;Jy[ix].Qx=si;}}}Vg Jy.Xs)Zd{}Zq Jy Yl>MAX_ST){J7(Jy.Ym,Jy.Ym+MAX_ST,Jy.Qn,[](Zh St&a,Zh St&b){Zd a.Kl>b.Kl;});Jy.U6(MAX_ST);}Ha[W2.reserve(Jy Yl)Zj Z4&v:Jy)Ha[W2.emplace_back(v.X1,v.Qx);}Z4&fin=lay[N&1]Zq fin.Xs)Zd{}Y8 bi T4 i=1;i<Wn fin Yl;++i)if(fin[i].Kl>fin[bi].Kl)bi=i;Z7>ord(N)Y8 ci=bi;Vp=N;k>=1;--k){ord[Pj=Ha[k][ci].Wv;ci=Ha[k][ci].Xw;}Zd ord;}Vm Z3=Um;Zb it=0;it<5&&Zw<Z2;++it Qj Wk=Qo+(U4?s.G:K7.G));Z4 p=solveLinear(Wk,Z3)Zq p.Xs)Xk ll c=Uy Vm prevBest=U7;Qm(s,p)Zq c>B)Z3=Y0 1e6,Z3*2.5+0.5);Vk Z3>Um)Z3=Xf Um,0.5*(Um+Z3));Vk it>=1&&fabs(U7-prevBest)<Wh)Xk}}Zc main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Vj TL=atof(envs("ROUTE_TL","4.75"));RNG Vb(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);readAll();N Pg;L0=Xt;B=Xt;Qv.U6(N);O.U6(N);L3.U6(N);POUT.U6(N);Bd=0;Vz){Qv[i]=readReal();O[i]=Xt;L3[i]=Xt;POUT[i]=Xt;Bd+=Qv[i];Cw+=L3[i]*L0+O[i]*POUT[i];}SR.assign(Zx)N*N,0)Pv]=Y0 B3,100000u)Pv]|=Y0 B3,1000u)<<17;Zc M Pg;Bc.Wz,{});Qg.Wz,{})Up e=0;e<M;e++Ji Pg-1,v Pg-1;Bc[u].Kx;Qg[v].Zm u);}lo.U6(N);hi.U6(N);Vz){lo[i]Pg-1;hi[i]Pg-1;}U=Bd+100.0*(H3);Xy=Um/Cl)B;Pa;Vz)Cd}Vm maxRowS
=0 K1 Qj m=0;Ug<N;b++)m=Xf m,sv(W3);maxRowS+=m;}L8=Xf Um,Bd+0.7*maxRowS);toll=.15;slotPrices();K6(Um/L8);U1;Cp>Q6;Z7>edf=Kv[](Zc,W5 Vw(v);}H0 edf.Xs||!X4(edf)){V4 none(N,0);edf.clear();edfFrom(none,0,&edf);}Pi"edf",edf}H0 N>1)Pi"sidney",Q5(sidneyOrder(Y0 TL*0.14,Zw+0.55)))}H0 N>1)Pi"nn",Kv[](Zc X1,W5 X1<0?1e-9*Vw(v):wEdge(Ph;})})Vm Qu=Pb(N>1&&N<=600)Pi"cc",Q5(cycleCoverPath(Qu))}H0 N>10)jointSeeds(Q6,Vb,TL*0.13);Zr Jn;Ys have=Zp Za bestSeedF=-Z8;ll Wf=numeric_limits<ll>::Xf)Zj Z4&[name,p]:Q6 Y6!X4(p))Zf ll c=Uy Vm f=scoreF(p);Ys better=!have||(c<=B&&(Wf>B||f>bestSeedF))||(c>B&&Wf>B&&c<Wf)Zq better){Jn.Ww p);have=Kn bestSeedF=f;Wf=c;}Vg!have Y6!X4(edf))Zd 1;Jn.Ww edf);}Yr(Jn);Ys exact=N<=10&&smallSearch(Jn,TL*0.8)Zq N>=2&&!exact){exactBudget(Jn);exactWindowDP(Jn,Y0 TL*0.25,Zw+0.45)H0 Jn.Xc>B){Hg(Jn,Vb,7,1,1e10,TL*0.2)Up Jq=0;Jq<8&&Jn.Xc>B&&Zw<TL*0.18;++Jq)mergeChains(Jn,Vb,0,N,1e6)Up restart=0;Jn.Xc>B&&Zw<TL*0.96;++restart){Zr Tm=Jn;if(restart%3==1){Zh Z4&p=Q6[Zt(Q6 Yl)].Xw;if(X4(p))Tm.Ww p);}budgetPhase(Tm,Vb,Y0 TL*0.96,Zw+TL*0.065)H0 Tm.Xc<Jn.Xc)Jn=Lr(Tm)Zq Jn.Xc>B)Hg(Jn,Vb,7,1+Zt(5),1e10,TL*0.96);}}Yr(Jn);{Zc mobility=0;U5)mobility+=hi[i]-lo[i]Vm cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;anneal(Jn,Vb,TL*(N<50?.962:cutoff),.7);Jn=U4?Jn:K7;if(N>=50&&!U4 Qj tm=Zw Zq Hl)Cq.945,tm+TL*0.05));buildNetEdges()Vm preBF=U7;Ze Band w;w.apply(Jn,Vb,TL*.98)Zq Hl&&U7>preBF+Wh&&Zw<TL*.990){Jn=K7;Cq.992,Zw+TL*0.015),Hh,Hl-960));}}}Zr s=U4?Jn:K7;polish(s,TL*0.994)Zq!U4&&Zw<TL){s=K7;polish(s,TL);}}Qy&out=U4?Jn.p:K7.p;string buf Qf){buf+=to_string(out[Bf?H3-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;}
