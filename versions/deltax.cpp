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
#define Zi ;for(
#define Zj uint32_t
#define Zk State&s
#define Zl push_back(
#define Zm junction
#define Zn WindowPenalty
#define Zo ;if(
#define Zp State
#define Zq false;
#define Zr unsigned
#define Zs shortlist
#define Zt rng.range
#define Zu uint64_t
#define Zv pressure
#define Zw elapsed()
#define Zx (size_t
#define Zy size_t
#define Zz best
#define Z0 deadline
#define Z1 price
#define Z2 s.p
#define Z3 [505]
#define Z4 auto
#define Z5 s.invQG
#define Z6 Ze inline
#define Z7 Zb i=0;i
#define Z8 Zg<Zc
#define Z9 numeric_limits<Za>::infinity()
#define Ya Zb v=0;v<N;
#define Yb ){Zc
#define Yc Zd Zq
#define Yd Ze void
#define Ye Zb u=0;u<N;u++)
#define Yf Zb u=0;u<N;u++
#define Yg Zk,Zh Move&m
#define Yh offerBest(s);
#define Yi s.pos
#define Yj Zb k=0;k
#define Yk .size()
#define Yl begin()
#define Ym Zb u=0;u<N;
#define Yn struct
#define Yo count
#define Yp offerBest
#define Yq next
#define Yr bool
#define Ys Zd true;
#define Yt void
#define Yu Zh Zk
#define Yv (Zc a,Zc b)
#define Yw prefix
#define Yx width
#define Yy ;Zb
#define Yz s.PO
#define Y0 ){if(
#define Y1 Zb k
#define Y2 else
#define Y3 recent
#define Y4 while(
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
#define Xh max(
#define Xi impossible
#define Xj INV_B
#define Xk __builtin_ctzll
#define Xl value
#define Xm precedenceBlock
#define Xn fraction
#define Xo mainPass
#define Xp empty()
#define Xq Zb j=0;j
#define Xr readInt()
#define Xs second
#define Xt m.type
#define Xu Z2[k]
#define Xv start
#define Xw front
#define Xx right
#define Xy 524287)
#define Xz side
#define X0 diff
#define X1 validOrder
#define X2 total
#define X3 int16_t
#define X4 preferred
#define X5 RNG&rng
#define X6 r.range
#define X7 Ze Zc
#define X8 }if(
#define X9 rng.Yq()
#define Va rng
#define Vb left
#define Vc frac
#define Vd iters
#define Ve Ze Za
#define Vf ;Za
#define Vg 131071)
#define Vh [&](Zc
#define Vi scale
#define Vj Zh Za
#define Vk Y2 if(
#define Vl Z7<N;i++
#define Vm netEdgeTotal
#define Vn applyMove(s,m)
#define Vo mask
#define Vp s.at
#define Vq >>17)
#define Vr smithRatio
#define Vs forbidden
#define Vt multiplier
#define Vu __builtin_ctz
#define Vv delta
#define Vw accepted
#define Vx hi[v]
#define Vy &65535
#define Vz m.c
#define V0 pred[v]
#define V1 clamp(
#define V2 m.a
#define V3 PIN[v]
#define V4 Yi[v]
#define V5 Zg<char>
#define V6 pred
#define V7 constexpr Zc
#define V8 Ya v++)if
#define V9 Yy a=0;a<N;
#define Ua Zh Zc
#define Ub Z2[i
#define Uc a=0;a
#define Ud key
#define Ue )Zf Za
#define Uf lo[v]
#define Ug (IN[IP++]-'0')
#define Uh dGi;s.Ei+=m.dEi;s.syncGE(
#define Ui 1.0
#define Uj coalFwd
#define Uk units
#define Ul chain
#define Um Za Z1,Za Zv
#define Un .001+38*Y6.01,Z5)
#define Uo Move
#define Up invT
#define Uq before
#define Ur fill_n
#define Us prepareIncoming()
#define Ut s,m)
#define Uu -0.002*rv
#define Uv fullCost(p)
#define Uw depth
#define Ux prevDepth
#define Uy makeCandidates()
#define Uz IN[IP]==
#define U0 BEST.p.Xp
#define U1 v:succ[u]
#define U2 Z7<N;++i
#define U3 len
#define U4 resize
#define U5 coalBwd
#define U6 BEST_F
#define U7 freeAll
#define U8 reject
#define U9 memory0
#define Wa tokens
#define Wb offset
#define Wc bestSeedCost
#define Wd init(
#define We a,b)
#define Wf deltaF(s,m
#define Wg x=Z2[a],y=Z2
#define Wh 1e-12
#define Wi order
#define Wj carry
#define Wk slope
#define Wl feasibleSamples
#define Wm Z6 Yr
#define Wn Y1=a;k<b;k++
#define Wo pos
#define Wp ){Za
#define Wq (Zc)
#define Wr u][v]
#define Ws coin
#define Wt cells
#define Wu first
#define Wv ;}Zc
#define Ww >>32)
#define Wx Ya++v
#define Wy assign(N
#define Wz Zn::Y5
#define W0 win.X2
#define W1 k+1]
#define W2 Zc v){Zd
#define W3 i][j]
#define W4 Yz[b]-Yz[a]
#define W5 Y7+=m.dC;s.Gi+=m.Uh)
#define W6 rebuild
#define W7 costPrice
#define W8 incumbent
#define W9 candidate
#define Qa 1ULL<<
#define Qb .jobs
#define Qc Va.uni()
#define Qd ;Yj<N;k++
#define Qe Y8[b]-Y8[a]
#define Qf rank
#define Qg swap
#define Qh win
#define Qi considerRoute
#define Qj end()
#define Qk m.b
#define Ql Y3.Yo
#define Qm deltaBlock(Ut
#define Qn =0;Zb
#define Qo Ui/Xh Ui,Qsum
#define Qp (e&Xy*.001*Z5
#define Qq ;Zj e=Zm[x][y]
#define Qr memcpy
#define Qs row
#define Qt coverBound
#define Qu BADN
#define Qw __builtin_popcount
#define Qx parent
#define Qy Zh Z8>
#define Qz ;memmove(p
#define Q0 >>19)*.000002;
#define Q1 v=Y3.Yq[u]
#define Q2 hi[u]
#define Q3 r.Yq()
#define Q4 cutoff=Xh 0.,ans.Ud-noise)-center
#define Q5 bits
#define Q6 repairToward
#define Q7 seeds
#define Q8 alpha
#define Q9 base
#define Ja prior
#define Jb feasibleMove
#define Jc altered
#define Jd from
#define Je prev
#define Jf shift
#define Jg high
#define Jh dueOrder
#define Ji layer
#define Jj selected
#define Jk Ze Yr
#define Jl Yb u
#define Jm ++Yb
#define Jn Zc((
#define Jo .002*rv
#define Jp O[v]
#define Jq cur
#define Jr alternatives(s);Uy;initQ(Zs);Us
#define Js pass
#define Jt gap
#define Ju edgeScale
#define Jv extension
#define Jw scal
#define Jx span
#define Jy nextMerge
#define Jz available
#define J0 mustFresh
#define J1 nxtL
#define J2 Vz+1
#define J3 Z2.data()
#define J4 Vh i,Zc j
#define J5 s,Va,m
#define J6 refreshValues(s);refreshBad(s)
#define J7 v=0;Y4 Xd v=v*10
#define J8 x=Z2[p1],y=Z2[p2
#define J9 PREFN
#define Ka nth_element
#define Kb Zh Zj M=0x1FFFFu;m.dGi=Jn n1&M
#define Kc short
#define Kd netEdgeFreq
#define Ke netStrength
#define Kf job
#define Kg Ze Z8
#define Kh Zh Yg
#define Ki Zh{Zd
#define Kj u,v)
#define Kk Zi Zy i=0;i
#define Kl 56&15)<activeP&&na)u=active[(
#define Km val
#define Kn Mask
#define Ko true;
#define Kp Yi[u]
#define Kq y==x||y==x+1)Yc
#define Kr Yv{Zd(a<0||b<0)
#define Ks changed
#define Kt ranking
#define Ku choices
#define Kv scheduleBy(
#define Kw (Zj)
#define Kx Zl v)
#define Ky Zk,Zn&w
#define Kz dEi+=Jn t Vq+(z Vq)-Jn l Vq
#define K0 succ
#define K1 bucket
#define K2 flow
#define K3 remCount
#define K4 lambda
#define K5 loss
#define K6 precedenceSwap
#define K7 edgePrices
#define K8 BEST
#define K9 credit
#define Ha gain
#define Hb trace
#define Hc unit
#define Hd generation
#define He minbin
#define Hf improved
#define Hg costWeight
#define Hh frontierSearch
#define Hi ~0ULL
#define Hj back()
#define Hk template<class
#define Hl s.Y7
#define Hm net.n
#define Hn Xo&&Zs
#define Ho p[k]
#define Hp lo[u]
#define Hq N;++k
#define Hr crossed[u]
#define Hs bitOf[k]
#define Ht pair<Zc,Zc
#define Hu b=0;b
#define Hv sv(We*Z5
#define Hw (Vd&16383)
#define Hx Zb t=0;t
#define Hy temp+(b-a)
#define Hz Yb p1=V2,p2=Vz
#define H0 Uo m Zo!propose(J5)Ue d=Wf
#define H1 dEi=Jn n1 Vq+(n2 Vq+(n3 Vq
#define H2 Za)Gi*0.001;E=(Za)Ei*0.001
#define H3 Wj>=0?Wj:coins[X9&4095]/Up
#define H4 >>16
#define H5 N-1
#define H6 syncGE()
#define H7 ){Z4
#define H8 [i])
#define H9 (branch?Xs:Zz)
#define La seen
#define Lb soft
#define Lc )Zo
#define Ld Xh 0
#define Le m.dC
#define Lf w.Yw
#define Lg ]Zo v<0)Yc
#define Lh Yu,RNG&r,Uo&m
#define Li Kh Xf=Vz,lenA=b-a,lenB=c
#define Lj ANC_W
#define Lk indeg
#define Ll bid
#define Lm place
#define Ln fresh
#define Lo merit
#define Lp chainStep
#define Lq Z6 Za
#define Lr Za Z0
#define Ls dest]
#define Lt std::move
#define Lu ;}Y2
#define Lv i+1
#define Lw refresh(s
#define Lx Z2.Yl
#define Ly Z1,Zv
#define Lz Zc(PIN H8,X3(lo H8,X3(hi H8
#define L1 Jm w=Ld,Xh LOK[j]-sh,HIK
#define L2 a][b]
#define L3 -Jn o1 Vq+(o2 Vq+(o3 Vq
#define L4 Qk-V2,y=J2-Qk,t Z3 Zo x
#define L5 Zo t>Z0)Xg Za Vc=(t-Xv)
#define L6 fullGEi(Z2,s.Gi,s.Ei);s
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
#define Tt tax[Wr
#define Tu Z5*.001
#define Tv minv[j]
#define Tw )Zf if(
#define Tx u:V0)if
#define Ty Ul[1]Qb
#define Tz V8(rem[v]
#define T1 w[Zx)a*n+nxt
#define T2 dGi+=Jn t&Vg+(z&Vg)-Jn
#define T3 ;mx=Xh mx,w);sum+=w*Xa
#define T4 out
#define T5 rev
#define T6 )if(
#define T7 >>19)
#define T8 (Vd&8191)==0
#define T9 p+x,Y9*y)
#define Ba s.W6(V2,Vz);
#define Bb res[x]+Ll[y]
#define Bc SR[Zx)a*N+b]
#define Bd Qsum
#define Be 0.0
#define Bf mirrored
#define Bg canBeAdj
#define Bh priority
#define Bi incoming
#define Bj smithWithin
#define Bk copy
#define Bl trust
#define Bm cheapest
#define Bn crossVal
#define Bo shock
#define Bp timeoutR
#define Bq bound
#define Br size
#define Bs ratio
#define Bt __builtin_popcountll
#define Bu need
#define Bv begin
#define Bw earliest
#define Bx mustBitMask
#define By Zb v
#define Bz Zc k
#define B0 Z3 Z3
#define B1 readMilli()
#define B2 Zg<Za
#define B3 0;Zc
#define B4 indexRows()
#define B5 Yu,X5
#define B6 BESTV[a]
#define B7 Yy j=0;j
#define B8 ==0&&Zw>=Z0
#define B9 Xf=m.j,d=J2
#define Ca w=0;w<W;w++
#define Cb Qq;Zd Bb-Qp+(e Q0}Vf
#define Cc data0[i]={Zc(O H8,Lz
#define Cd i=H5;i>=0;i--Jl=topo
#define Ce Kk<q Yk;i++)for(Z4&e
#define Cf t,Y9*x)Lu{Qr(t,T9 Qz
#define Cg Yc Xt=2;V2=a;Qk=b;Vz
#define Ch ctx
#define Ci }Yd
#define Cj (Za
#define Ck ;X8
#define Cl skipWs()
#define Cm &&Ql>=4
#define Cn Zg<pair<string,Z8>>
#define Co net.solve(Jq,Y6 TL*
#define Cp ++Js){U2 Wp Zz=-1e6
#define Cq e.cap>Wh&&lvl[e.to]
#define Cr Yi[BADA[X6(Qu)]]+1)
#define Cs Jn o1&M)+(o2&M)+(o3
#define Ct [i]-res[j]:Xa[W3-Ll
#define Cu T2 l&Vg+(h&Vg);m.Kz
#define Cv anchorCost
#define Cw PREF
#define Cx pool
#define Cy seed
#define Cz bias
#define C0 estimateT0
#define C1 backup
#define C2 center
#define C3 cash
#define C4 counts
#define C5 Yb v
#define C6 -Yz
#define C7 propagateWindows()
#define C8 0;if
#define C9 };Yn
#define Pa 1;if
#define Pb =Wq Xr
#define Pc Xe,v)
#define Pd Q7.Zl{
#define Pe Xu])Yc
#define Pf k-1]
#define Pg t-1]
#define Ph Ub-1]
#define Pi =Vp(Lv)
#define Pj (k<64?a:b)
#define Pk ready.push({Vx,v})
#define Pl *Xj,-0.5*Vi,2.0*Vi
#define Pm Yy Xz=0;Xz<2;Xz Jm
#define Pn Y0!(k&3)&&Zw>Tk)Xg
#define Po p=J3+V2,x=L4<y){Qr
#define Pp x=Js%2?Ll[i]:res[i
#define Pq ;Zj l=sr(x,v),h=sr
#define Pr sr(y,v);m.Cu+(h Vq
#define Ps j L1[j]+sh))T3[j];
#define Pt Kk<Zx)N*N;i++)SR[i
Yn RNG{Zu s;explicit RNG(Zu x):s(x?x:88172645463325252ULL){}Zu Yq(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Za uni(){Zd(Yq()>>11)*(Ui/9007199254740992.0)Wv range(Zc n){Zd Wq(((Yq()Ww*(Zu)Kw n)Ww;}};Ze Zh char*envs(Zh char*k,Zh char*d){Zh char*v=getenv(k);Zd v?v:d;}Ze V5 IN;Ze Zy IP=0;Yd readAll(){IN.U4(1<<22);Zy U3=0 Zi;;Y0 U3==IN Yk)IN.U4(IN Yk*2);Zy r=fread(IN.data()+U3,1,IN Yk-U3,stdin)Zo r==0)Xg U3+=r;}IN.U4(U3);IN.Zl 0);Ci Cl{Y4 IN[IP]&&(Uz' '||Uz'\n'||Uz'\r'||Uz'\t'||Uz'\v'||Uz'\f'))IP++;}Ze ll Xr{Cl;ll J7+Ug;Zd v;}Ze Zj B1{Cl;Zj J7+Kw Ug;v*=1000;if(Uz'.'){IP++;Zj Vi=100;Y4 Xd{v+=Vi*Kw Ug;Vi/=10;}}Zd v;}Ve readReal(){Cl Vf J7+Ug Zo Uz'.'){IP++Vf f=0.1;Y4 Xd{v+=Ug*f;f*=0.1;}}Zd v;}X7 N;Ze ll L0,B;Ze B2>Qv;Ze Zg<ll>O,L7,POUT;Ze Zg<Zj>SR;Ze Zg<Z8>>K0,V6;Kg>lo,hi;Ve Bd,U;Z6 Zj sr Kr?0u:Bc;}Lq sv Kr?Be:Cj)(Bc&0x1FFFFu)*0.001;}Lq rv Kr?Be:Cj)(Bc Vq*0.001;}Lq logq(Za G){Zd U==0?Be:log(Xh Bd+G,Wh));}Ve Xj=Ui;Lq dlogqFast(Za G,Za invQG,Za dG Y0 U==0)Zd Be;if(invQG>Ui||Bd+G+dG<Ui)Zd Tr+dG)-Tr)Vf x=dG*invQG;if(x>=0.05||x<=-0.05)Zd Tr+dG)-Tr);Zd x*(Ui-x*(0.5-x*(Ui/3.0-x*0.25)));}Lq fastAccept(Za z Wp zc=z>-20.0?z:-20.0;zc=zc<Be?zc:Be;int32_t Q5=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Qr(&r,&Q5,sizeof r)Vf v=z>-20.0?Cj)r:Be;Zd z>=Be?Ui:v;}Jk Bf;Ze ll Cv;Ze ll fullCost(Qy&p){ll Ch=0,c=Cv;Zb a:p){c+=L7[a]*Ch;Ch+=O[a];}Zd c;Ci fullGEi(Qy&p,ll&Gi,ll&Ei){Gi=Ei=0;Yj+1<N;k++){Zj v=SR[Zx)Ho*N+p[W1];Gi+=v&0x1FFFFu;Ei+=v>>17;}Ci fullGE(Qy&p,Za&G,Za&E){ll Gi,Ei;fullGEi(p,Gi,Ei);G=(H2;}Ve scoreF(Qy&p Wp G,E;fullGE(p,G,E);Zd Tr)-Cj)Uv/Cj)B-0.002*E;}Jk X1(Qy&p Y0(Zc)p Yk!=N)Yc Z8>Wo(N,-1)Qd Y0 Ho<0||Ho>=N||Wo[Ho]!=-1)Yc Wo[Ho]=k;}Ye{if(Wo[u]<Hp||Wo[u]>Q2)Yc Zb U1)if(Wo[u]>=Wo[v])Yc}Ys}Yn Data{Zc o,p;X3 e,l;};Ze Data data0 Z3;Kg>topo;X7 Lj=0;Ze Zg<Zu>L8,L9;Wm isAnc Yv{Zd(L8[Zx)a*Lj+(b>>6)]>>(b&63))&1ULL;}Wm hasInter Yv{Zh Zu*da=&L9[Zx)a*Lj],*ab=&L8[Zx)b*Lj]Yy w=0;w<Lj;++w)if(da[w]&ab[w])Ys Yc}Wm Bg Yv{Zd a!=b&&!isAnc(We&&Xh lo[a]+1,lo[b])<=Y6 hi[a]+1,hi[b])&&!hasInter(We;Ci C7{Z8>Lk(N,0);Ye Zb U1)Lk[v]++;topo.clear();Z8>st;Ye if(!Lk[u])st.Zl u);Y4!st.Xp Jl=st.Hj;st.pop_back();topo.Zl u)Yy U1 T6--Lk[v]==0)st.Kx Wv W=(N+63)/64;Lj=W;Zg<Zu>desc(Zx)N*W,0),anc(Zx)N*W,0)Yy Cd[i]Yy U1){desc[Zx)u*W+v/64]|=Qa(v%64)Yy Ca)desc[Zx)u*W+w]|=desc[Zx)v*W+w];}}Vl C5=topo[i]Yy u:V0){anc[Zx)v*W+u/64]|=Qa(u%64)Yy Ca)anc[Zx)v*W+w]|=anc[Zx)u*W+w];}}L8=anc;L9=desc;Z4 members=[&](Zh Zg<Zu>&bs,Zc u){Z8>T4;Zb Ca){Zu x=bs[Zx)u*W+w];Y4 x Yb b=Xk(x);T4.Zl w*64+b);x&=x-1;}}Zd T4;}Yy round=0;round<4;round++){Yr Ks=Zq Zb Cd[i];Z8>d=members(desc,u)Zo d.Xp)Zf Z8>hs;By:d)hs.Zl Vx);sort(hs.Yl,hs.Qj)Xb Zz=Q2 Zi Zy k=0;k<hs Yk;k++)Zz=Y6 Zz,hs[k]-Wq(k+1)Lc Zz<Q2){Q2=Zz;Ks=Ko}}Vl C5=topo[i];Z8>a=members(anc,v)Zo a.Xp)Zf Z8>ls;Zb u:a)ls.Zl Hp);sort(ls.rbegin(),ls.rend())Xb Zz=Uf Zi Zy k=0;k<ls Yk;k++)Zz=Xh Zz,ls[k]+Wq(k+1)Lc Zz>Uf){Uf=Zz;Ks=Ko}X8!Ks)Xg}}Jk edfFrom(Zh V5&Ta,Zc Xv,Z8>*T4=nullptr){Z8>Lk(N,0);Ye if(!Ta[u])Zb U1)Lk[v]++;Zg<Z8>>K1(N+1);priority_queue<Ht>,Zg<Ht>>,greater<Ht>>>ready;Z4 release=Vh v,Bz Y0 Uf<=k)Pk;Y2 K1[Uf].Kx;};Ye if(!Ta[u]&&Lk[u]==0)release(u,Xv)Yy k=Xv;k<N;k++){By:K1[k])Pk;K1[k].clear(Lc ready.Xp)Yc Z4[h,v]=ready.top();ready.pop(Lc h<k)Yc if(T4)T4->Kx Yy w:K0[v]T6--Lk[w]==0)release(w,k+1);}Ys}Hk Priority,class OnPick>Kg>Tb(Priority Bh,OnPick onPick){Z8>Bi(N),due(N),Wi;V5 Ta(N);Wx){Bi[v]=V0 Yk;++due[Vx];}Yj<Hq Yb Yo=0,cut=k Zi;cut<N;++cut){Yo+=due[cut]Zo Yo>=cut-k+1)Xg
}Zc Zz=-1,Xe=k?Wi.Hj:-1;Za Xl=-Z9;Wx Y0 Ta[v]||Bi[v]||Uf>k||Vx>cut||Vx<k Ue x=Bh(Pc Zo x>Xl){Zz=v;Xl=x;}X8 Zz<0)Zd{};Wi.Zl Zz);Ta[Zz]=1;--due[hi[Zz]]Yy v:K0[Zz])--Bi[v];onPick(Zz);}Zd Wi;}Kg>Kv Zh function<Za(Zc,Zc)>&Bh){Zd Tb(Bh,[]Wq{});}Kg>Q6(Qy&desired){Z8>Qf(N)Qd)Qf[desired[k]]=k;Zd Kv Vh,W2-Cj)Qf[v];});}Ve Tc=Ui;Lq wEdge Yv{Zd sv(We-0.002*Tc*rv(We;}Ve Vr(W2 Jp==0?1e18:Cj)V3/Cj)Jp;}Yn Dinic{Yn E{Zc to;Za cap;Zc T5;};Zg<Zg<E>>g;Z8>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Yt add(Zc a,Zc b,Za c){g[a].Zl{b,c,Wq g[b]Yk});g[b].Zl{a,0,Wq g[a]Yk-1});}Yr bfs(Zc s,Zc t){fill(lvl.Yl,lvl.Qj,-1);lvl[s]=0;Z8>q{s}Ce:g[q[i]]T6 Cq<0){lvl[e.to]=lvl[q[i]]+1;q.Zl e.to);}Zd lvl[t]>=0;}Za dfs(Zc v,Zc t,Za f Y0 v==t)Zd f;Zb&i=it[v];i<Wq g[v]Yk;i++){E&e=g[v][i]Zo Cq==lvl[v]+1 Wp d=dfs(e.to,t,Y6 f,e.cap)Lc d>Wh){e.cap-=d;g[e.to][e.T5].cap+=d;Zd d;}}}Zd 0;}Za K2(Zc s,Zc t Wp f=0;Y4 bfs(s,t)){fill(it.Yl,it.Qj,0);Y4 Za d=dfs(s,t,1e300))f+=d;}Zd f;}V5 sourceSide(Zc s){V5 La(g Yk,0);Z8>q{s};La[s]=1 Ce:g[q[i]]T6 e.cap>Wh&&!La[e.to]){La[e.to]=1;q.Zl e.to);}Zd La;}};Kg>Bj(Zh V5&inSet){Z8>Vb(N,0);V8(inSet[v])Zb Tx(inSet[u])Vb[v]++;priority_queue<pair<Za,Zc>>pq;V8(inSet[v]&&!Vb[v])pq.push({Vr(v),-v});Z8>T4;Y4!pq.Xp C5=-pq.top().Xs;pq.pop();T4.Kx Yy w:K0[v]T6 inSet[w]&&--Vb[w]==0)pq.push({Vr(w),-w});}Zd T4;}Kg>sidneyOrder(Lr){V5 rem(N,1)Xb K3=N;Z8>T4;Y4 K3>0&&Zw<Z0){Z8>avail;Tz){Yr ok=Ko Zb Tx(rem[u]){ok=Zq Xg}if(ok)avail.Kx Wv zero=-1;By:avail)if(Jp==0){zero=v;Xg}if(zero>=0){T4.Zl zero);rem[zero]=0;K3--;Zf}Zc bestV=avail[0]Yy v:avail)if(Vr(v)>Vr(bestV))bestV=v;V5 A(N,0);A[bestV]=1;Za K4=Vr(bestV),Vi=1;Tz)Vi+=V3+K4*Jp Yy iter=0;iter<40;iter Jm s=N,t=N+1;Dinic d(N+2)Vf Wo=0;Tz Wp w=V3-K4*Jp Zo w>0){d.add(s,v,w);Wo+=w;}Vk w<0)d.add(v,t,-w)Yy Tx(rem[u])d.add(v,u,1e300);}Za f=d.K2(s,t)Zo Wo-f<=1e-9*Vi)Xg V5 Xz=d.sourceSide(s),C(N,0)Vf sp=0,so=B3 cnt=0;Tz&&Xz[v]){C[v]=1;sp+=V3;so+=Jp;cnt++Ck!cnt||so<=0)Xg Za nl=sp/so;if(nl<=K4*(1+Wh))Xg K4=nl;A=C;}Z8>part=Bj(A)Yy v:part){T4.Kx;rem[v]=0;K3--;}X8 K3>0)By:Bj(rem))T4.Kx;Zd T4;Ci jointSeeds(Cn>&Q7,X5,Lr){Zg<ll>extra(N*N),initial(N);Ym++u)Wx){ll inversion=Xh 0LL,Jp*L7[u]-O[u]*V3);extra[u*N+v]=inversion;initial[v]+=inversion;}Vj prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zi Za Z1:prices Y0 Zw>Z0)Xg Z4 K5=initial;Z4 Xl=Vh Xe,W2 wEdge(Pc/Tc-Z1*Za(K5[v])/B+0.04*Qc/N;};Z4 picked=Vh u){Wx)K5[v]-=extra[u*N+v];};Z4 Wi=Tb(Xl,picked)Zo X1(Wi))Pd"joint",Lt(Wi)});}}Kg>assignment(Zh B2>&w,Zc n,Za sign){Vj INF=Z9;B2>u(n+1,0),v(n+1,0),minv(n+1);Z8>p(n+1,0),way(n+1,0);V5 used(n+1)Yy i=1;i<=n;i++){p[0]=i;Zc j0=0;fill(minv.Yl,minv.Qj,INF);fill(used.Yl,used.Qj,0);do{used[j0]=1;Zc i0=p[j0],j1=Ts Vv=INF;Vj*Qs=&w[Zx)(i0-1)*n]Yy j=1;j<=n;j++T6!used[j]Wp Jq=sign*Qs[j-1]-u[i0]-v[j]Zo Jq<Tv){Tv=Jq;way[j]=j0;X8 Tv<Vv){Vv=Tv;j1=j;}}Xq<=n;j++T6 used[j]){u[p[j]]+=Vv;v[j]-=Vv Lu Tv-=Vv;j0=j1;}Y4 p[j0]!=0);do{Zc j1=way[j0];p[j0]=p[j1];j0=j1;}Y4 j0);}Zd p;}Kg>cycleCoverPath(Za&Qt Yb n=N+1;Vj FORBID=-1e7;B2>w(Zx)n*n,FORBID)V9 a++)Zb Hu<N;b++Y0!Bg(We)Zf w[Zx)a*n+b]=wEdge(We;}Ya v++Y0 Uf==0)w[Zx)N*n+v]=C8(Vx==H5)w[Zx)v*n+N]=0;}Z4 p=assignment(w,n,-1);Z8>nxt(n)Yy j=1;j<=n;j++)nxt[p[j]-1]=j-1;Qt Qn Uc<n;a++)Qt+=T1[a]];Z8>cyc(n,-1);Z4 label=[&](){fill(cyc.Yl,cyc.Qj,-1)Xb c Qn s=0;s<n;s++T6 cyc[s]<0 Yb x=s;Y4 cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;}Zd c;}Xb ncyc=label();Y4 ncyc>1 Wp Zz=-Z9;Zc ba=-1,bb=-1;Zb Uc<n;a++Wp wa=T1[a]]Yy b=a+1;b<n;b++T6 cyc[a]!=cyc[b]Wp g
=T1[b]]+w[Zx)b*n+nxt[a]]-wa-w[Zx)b*n+nxt[b]]Zo g>Zz){Zz=g;ba=a;bb=b;}}}Qg(nxt[ba],nxt[bb]);ncyc=label();}Z8>path;Zb x=nxt[N];x!=N;x=nxt[x])path.Zl x);Zd path;}Yn Zp{Z8>p,Wo;Zg<ll>PO,PP;ll Y7=0,Gi=0,Ei=Ts G=0,E=0,invQG=Ui;Yt H6{G=(H2;invQG=(Bd+G>=Ui)?(Ui/(Bd+G)):2.0;}Yt Wd Qy&perm){p=perm;Wo.Wy,0);PO.Wy+1,0);PP.Wy+1,0);W6(0,H5);Y7=Uv;fullGEi(p,Gi,Ei);H6;}Yt W6(Zc a,Zc c){Y1=a;k<=c;k++){Wo[Ho]=k;PO[W1=PO[k]+O[Ho];PP[W1=PP[k]+L7[Ho];}}Za F()Ki Tr)-Cj)Y7*Xj-0.002*E Wv at(Bz)Ki(k<0||k>=N)?-1:Ho;}C9 Uo{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z6 Yt deltaBlock(Yu,Uo&m Xf=Vz;Zc pa=Vp(a-1),x1=Z2[a],xb=Z2[b-1],y1=Z2[b],yc=Z2[c],nc=Vp(c+1);Zj o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc);Kb)+(n2&M)+(n3&M))-Cs&M));m.H1)L3);ll OA=W4,PA=Qe,OB=Yz[c+1]C6[b],PB=Y8[c+1]-Y8[b];Le=OB*PA-OA*PB;}Wm Xm(Li-b+Pa(lenA<=lenB){Wn)Zb y:K0[Xu]Yb q=Yi[y]Zo q>=b&&q<=c)Yc}}Y2{Y1=b;k<=c;k++)Zb x:V6[Xu]Yb q=Yi[x]Zo q>=a&&q<b)Yc}}Ys}Wm feasibleBlock(Li-b+1;Wn)if(k+lenB>hi[Pe Y1=b;k<=c;k++T6 k-lenA<lo[Pe Zd Xm(Ut;}Z6 Yt applyBlock(Yg Yb*Po(t,p,Y9*x)Qz,T9;Qr(p+y,Cf+y,p,Y9*x);Qr(p,t,Y9*y);}Ba}Z6 Yt deltaSwap(Yu,Uo&m Hz;Zc J8],a=Vp(p1-1),b=Z2[p1+1],c=Z2[p2-1],d=Vp(p2+1);Zj o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d);Kb)+(n2&M)+(n3&M)+(n4&M))-Cs&M)+(o4&M));m.H1+(n4 Vq)L3+(o4 Vq);ll OM=Yz[p2]C6[p1+1],PM=Y8[p2]-Y8[p1+1];Le=(O[y]-O[x])*PM+O[y]*L7[x]+OM*L7[x]-O[x]*L7[y]-OM*L7[y];}Wm K6(Kh Hz,J8]Yy z:K0[x]Yb q=Yi[z]Zo q>p1&&q<=p2)Yc}Zb z:V6[y]Yb q=Yi[z]Zo q>=p1&&q<p2)Yc}Ys}Wm Td(Kh Hz,J8]Zo hi[x]<p2||lo[y]>p1)Yc Zd K6(Ut;}Z6 Yt applySwap(Yg){Qg(Z2[V2],Z2[Vz]);Ba}Z6 Zc pickDist(X5 Y0 N<=1)Zd 1;Zu r=X9;Zj hi32=Kw(r Ww,lo32=Kw r;Zc lim=(lo32<3435973837u)?Y6 H5,12):(H5);Zd 1+Wq(((Zu)hi32*Kw lim)Ww;}Ze Zg<Z8>>X4;Kg>Cw,J9;Ve res Z3,Ll Z3,Xa B0,Q8,bPrice,Te;X7 Uw;Ve tax B0,toll;Ze ll prof B0;X7 lowP Z3,highP Z3;Yd slotPrices(){Yf Yb l=0,n=0;ll a Z3;V8(u!=v Y0 isAnc(Kj||Vx<=Hp)++l;Vk!isAnc(v,u)&&Uf<Q2)a[n++]=Jp*L7[u]-O[u]*V3;}sort(a,a+n);ll*p=prof[u];p[l]=0;Yj<n;++k)p[l+W1=p[l+k]+a[k]Xb x=lowP[u]=Xh l,Hp),y=highP[u]=Y6 l+n,Q2);ll Q9=*min_element(p+x,p+y+1)Yy k=x;k<=y;k++)Ho-=Q9;}Ye Ya v Jm l=Xh lowP[u],lowP[v]-1),r=Y6 highP[u],highP[v]-1)Zo l>r){Tt=1e5;Zf}Z4 f=Vh k){Zd prof[u][k]+prof[v][W1;};Y4 l<r Yb m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Y2 r=m;}Tt=Xj*f(l);}Ci K7(Za t){Q8=.72;bPrice=.55;Te=.48;Uw=4;Ym++u)Wx)Xa[Wr=Bg(Kj?sv(Kj*t-Jo(Kj-toll*Tt:-1e9;Zb Js=0;Js<Uw;Cp,Xs=Zz;Xq<N;++j Wp q=Js%2?Xa[j]Ct[j]Zo q>Zz)Xs=Zz,Zz=q;Vk q>Xs)Xs=q;X8 Xs<-10)Xs=Zz<-10?0:Zz;Za&Pp];x=.55*x+.45*(bPrice*Xs+(1-bPrice)*Zz);}}Ci alternatives(Yu){Zb Js=0;Js<2;Cp;Xq<N;++j Y0 Yi[Js%2?i:j]==1+Yi[Js%2?j:i]Ue q=Js%2?Xa[j]Ct[j];Zz=Xh q,Zz)Ck Zz<-10 Ue&Pp];x=(x+Zz)*.5;}}Ci Uy{X4.Wy,{})V9++a H7&Qs=X4[a]Yy Hu<N;++b)if(Bg(We)Qs.Zl b)Xb Yo=Y6 24,Zc(Qs Yk));partial_sort(Qs.Yl,Qs.Yl+Yo,Qs.Qj,Vh x,Zc y){Zd Xa[a][x]-Q8*Ll[x]>Xa[a][y]-Q8*Ll[y];});Qs.U4(Yo);}Cw.assign(Zx)N*24,0);J9.Wy,0)V9++a){J9[a]=Wq X4[a]Yk;Bk(X4[a].Yl,X4[a].Qj,Cw.Yl+Zx)a*24);}}Yn LinkHistory{Zc Yq Z3[16];Zr char Cx Z3[16][16],options Z3[16];Yt B4{Vl)Xq<Yo;j Jm n=0;Yj<Yo;k++T6 Yq[i][k]>=0&&Yq[i][k]!=Yq[W3)Cx[W3[n++]=k;options[W3=n;}}Zc alternative(Zc i,Zc j,Zr Cy Yb n=options[W3;Zd n?Cx[W3[(Cy*n)>>8]:j Wv Yo=0,slot=0;Yt save(Yu){U2)Yq[Ub]][slot]Pi;slot=(slot+1)&15;Yo=Y6 Yo+1,16);B4;}};Ze LinkHistory Y3;X7 Uj Z3,U5 Z3;X7 Bl Z3,active Z3,na;X7 rare,activeP;Ve conf,Ja;Yd updateCoalitions(B5 Y0 N
<4)Zd;Ve ev Z3,tmp Z3;Z7+1<N;++i Yb a=Ub],b=Ub+1];ev[i]=Hv Uu(We Xb freq=0;Xq<Ql;j++)freq+=Y3.Yq[a][j]==b;Bl[a]=freq;ev[i]+=conf*(.001+40*Z5)*freq/16.;tmp[i]=ev[i];}na=0;Bl[Z2.Hj]=0;Xq<N;j++T6 Bl[j]<rare)active[na++]=j;Zc qidx=((H5)*58)/100;Ka(tmp,tmp+qidx,tmp+(H5))Vf thr=tmp[qidx]Xb Xv=0;U2 Y0 Lv==N||ev[i]<thr||i-Xv+1>=16||!Zt(16)){Y1=Xv;k<=i;++k){Uj[Xu]=i-k+1;U5[Xu]=k-Xv+1;}Xv=Lv;}}}X7 BADA Z3,Qu=0;Ve BESTV Z3;Yd refreshBad(Yu){Ze pair<Za,Zc>Ud Z3;Zc n=0;Yj+1<Hq Yb a=Xu,b=Z2[W1 Vf v=Hv Uu(We;Ud[n++]={v-Xh v,B6)-Te*Ll[b],a};}Qu=Xh 1,Y6 n,N/10));Ka(Ud,Ud+Qu-1,Ud+n);Z7<Qu;++i)BADA[i]=Ud[i].Xs;}Jk propose(B5,Uo&m,Zr Zs=0){Zu r0=X9;Zj b0=Kw(r0 Ww,b1=Kw r0;if(N>=5&&b0<(Zs?3650722201u:2018634629u)Yb x=Wq(((Zu)b1*Kw N)Ww,y;{Ua xb=Yi[BADA[((b1 H4)*Kw Qu)H4]],msk=-Wq((Qu!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}Ua px=Z2[x];Zh Zj cs=Y6 Zs?Zs:24u,Kw J9[px]);Zu r1=X9 Xb prefDir=C8(Zs Cm&&(r1 Ww<1073741824u C5=Y3.Yq[px][Zt(Ql)Lg y=V4;}Vk!cs||Kw(r1 Ww<687194767u)y=Wq(((Zu)Kw r1*Kw N)Ww;Y2{Zj k1=1u+Kw(((Zu)Kw r1*cs)Ww Xb entry=Cw[Zx)px*24+Zt(Wq k1)];y=Yi[entry&0xFFFF];prefDir=entry H4;X8 Kq Zu r2=X9 Xb glim=(Zs||Kw(r2 Ww<2576980378u)?Y6 6,N):N;Zc Jt=1+Wq(((Zu)Kw r2*Kw glim)Ww;Zh Yr lt=x<y;Yr sd=(r2&1ULL)!=C8(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zo Zs&&((r2>>42)&7ULL)<3ULL Yb clen=sd?Uj[Z2[y]]:U5[px];Jt=clen Wv a1=sd?x+1:Ld,x-Jt+1),b1p=sd?y:x+1,c1=sd?Y6 H5,y+Jt-1):y-1;Zc b2=sd?Y6 x,y+Jt):Xh y+1,x-Jt+1);Xt=0;V2=lt?a1:y;Qk=lt?b1p:b2;Vz=lt?c1:x;Qm;Ys}if(N>=3&&b1<1073741824u Yb p1=Zt(N),d=1+pickDist(Va),p2=p1+d;if(p2>=N)Yc Xt=1;V2=p1;Vz=p2;Qk=-1;deltaSwap(Ut;Ys}Zj rl=Kw(X9 Ww Xb U3=1+(rl>=2362232013u)+(rl>=3435973837u)Zo rl>=3951369912u)U3=4+Zt(5)Xb d=pickDist(Va),i=Zt(N);Zh Yr fw=(X9&1ULL)!=0;Xt=0;V2=fw?i:i-d;Qk=fw?i+U3:i;Vz=fw?i+U3+d-1:i+U3-Pa(V2<0||Qk<=V2||Vz<Qk||Vz>=N)Yc Qm;Ys}Wm four(B5,Uo&m,Zc Yx,Zc Cz){Zu r=X9 Xb x=Zt(N),y Zo(r&7)<2&&Qu)x=Yi[BADA[Zt(Qu)]]Xb u=Z2[x]Zo(r&24)&&J9[u])y=Yi[Cw[24*u+Zt(1+Zt(Y6 12,J9[u])))]Vy];Vk(r&32)Cm Yb Q1[Zt(Ql)Lg y=V4 Lu y=Zt(N)Zo Kq Zc a=Y6 x+1,y),c=Xh x+1,y)Xb p=1+Zt(Yx),q=1+Zt(Yx)Zo(r&192)==0)p=Uj[Z2[y]],q=U5[u]Zo((r>>12)&15)<(Zr)Cz)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q Lu b=a+p,d=c+q;if(a<0||b>=c||d>N)Cg=d-1;m.j=c;Z4 cross=J4 Yb x=Vp(i-1),y=Vp(j-1),v=Vp(i),w=Vp(j)Pq(y,w),t=sr(x,w),z=Pr);};cross(a,c);cross(b,d);Le=(Yz[d]C6[b])*(Y8[c]-Y8[a])-(Y8[d]-Y8[b])*(Yz[c]C6[a]);Ys}Wm fourPrec(Kh B9;Wn)By:K0[Xu]T6 V4>=b&&V4<d)Yc Y1=c;k<d;k++)By:V6[Xu]T6 V4>=b&&V4<c)Yc Ys}Wm fourFeas(Kh B9;Wn)if(k+d-b>hi[Pe Y1=c;k<d;k++T6 k+a-c<lo[Pe Zc step=d-c-(b-a)Zo step)Y1=b;k<c;k++T6 k+step<lo[Xu]||k+step>hi[Pe Zd fourPrec(Ut;Ci fourApply(Yg B9;Zc temp Z3;Z4 p=J3;Bk(p+a,p+b,temp);Bk(p+c,p+d,Hy)Qz+a+(d-c),p+b,(c-b)*Y9);Bk(temp,Hy,p+d-(b-a));Bk(Hy,Hy+(d-c),p+a);s.W6(a,d-1);}Wm Jb(Kh){Zd Xt==2?fourFeas(Ut:Xt==0?feasibleBlock(Ut:Td(Ut;}Z6 Yt applyMove(Yg Y0 Xt==2)fourApply(Ut;Vk Xt==0)applyBlock(Ut;Y2 applySwap(Ut;s.W5;}Lq deltaF(Kh,Zc phase,Za Z1=Ui Y0 phase==0)Zd-Cj)Le*Xj;Vj v=dlogqFast(s.G,Z5,Cj)m.dGi*0.001)-Z1*Cj)Le*Xj-Cj)m.dEi*2e-6;Zd(Hl+Le>B&&Le>0)?-Z9:v;}Ve C0(B5,Zc phase Wp sum=B3 cnt Qn it=0;it<4000&&cnt<600;it++){H0,phase)Zo d<0&&isfinite(d)){sum+=-d;cnt++;}}Zd cnt?(sum/cnt)/0.9:1e-6;}Ze Zp K8;Ve U6=-Z9;Jk Jc;Yd Yp(Yu Y0 Jc)Zd;if(Hl>B)Zd;Za f=s.F(Lc f>U6){U6=f;K8=s;}Ci budgetPhase(Zk,X5,Lr){Zp Bm=s;Za T0=C0(s,Va,0),T=T0,Up=Ui/T,Xv=Zw Zi long it=0;Hl>B;it++Y0(it&255)==0 Wp t=Zw L5/Xh 1e-9,Z0-Xv);T=T0*pow(1e-4,Vc);Up=Ui/T;}H0
,0)Zo d<0&&Qc>=fastAccept(d*Up)Tw!Jb(Ut)Zf Vn Zo Hl<Bm.Y7)Bm=s;}s=Lt(Bm);}Yn Zn{Ze V7 Vs=1000000;Yr U7=Zq Zc X2=0,Yw Z3={},D Z3,Vt Z3;alignas(32)X3 LOK[528],HIK[528],Xa[528];Yt adjust(Yu){Yj<Hq Yb&w=Vt[Xu];w=V1 w+(D[k]?2:-1),4,20);}Wd s);Yj<Hq)Yw[W1=Yw[k]+D[k];X2=Yw[N];}X7 Y5(Zc v,Bz){Zd Xh{0,Uf-k,k-Vx});}Yt refresh(Yu,Bz C5=Xu;LOK[k]=Uf-k;HIK[k]=k-Vx;Xa[k]=Vt[v];D[k]=Xa[k]*Y5(v,k);}Yt Wd Yu){Yj<Hq)Lw,k)Wv Uq(Zh Uo&m)Ki X2?Yw[J2]-Yw[V2]:0;}Hk Reject>Yr run(Zc Jd,Zc to,Zc sh,Zc&X0,Reject&U8)Zh{Zb j0=Jd;j0<=to;j0+=16 Yb mx=0,sum=C8(j0+15<=to){Zb j=j0;j<j0+16;Ps}}Y2{Zb j=j0;j<=to;Ps}X8 mx>8)Yc X0+=sum;if(U8(X0))Yc}Ys}Hk Reject>Zc Vv(Kh,Zc Tf,Reject U8)Zh{if(U7)Zd 0;Ua a=V2,b=Qk,c=Vz;if(Xt==2 Yb j=m.j,d=c+1,z=-Tf Zo!run(a,b-1,d-b,z,U8)||!run(j,c,a-j,z,U8)||!run(b,j-1,d-j-b+a,z,U8))Zd Vs;Zd z;X8 Xt Yb Wg[c],u=Y5(x,c),v=Y5(y,a)Zo Xh Kj>8)Zd Vs;Zd Xa[a]*u+Xa[c]*v-D[a]-D[c]Wv X0=-Tf;if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)Zd Vs Zo!run(a,b-1,c-b+1,X0,U8)||!run(b,c,a-b,X0,U8))Zd Vs;Zd X0;}Yt Tg(Kh,Zc X0 Y0 U7)Zd;Ua was=X2;X2+=X0;Ua a=V2,c=Vz;if(Xt==1){Lw,a);Lw,c)Lu Y1=a;k<=c;++k)Lw,k)Zo X2){Y1=was?a:0;k<=(was?c:H5);++k)Yw[W1=Yw[k]+D[k]Zo was&&X0)Y1=c+2;k<=N;k++)Yw[k]+=X0;}}};Ve rent;Ze Vj blend=0.253,alive=1.29,valuePrice=1.16;Ze Vj drop=2.4;Yd rerank(Yu,Zc u Yb i=Kp,Yo=Ts r=1./(Un)Vf Ud[24],Vi=0.002+100.0*Z5;Zc*Qs=Cw.data()+24*u;By:X4[u]Yb j=V4,p=Vp(j-1)Vf join=sv(Kj*Z5 Uu(Kj,lost=sv(p,v)*Z5 Uu(p,v)Xb dv=Wz(v,i+(i<j)),du=Wz(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yz[j]C6[Lv],pm=Y8[j]-Y8[Lv];dCv=Jp*pm-V3*om;dCu=om*L7[u]-pm*O[u]Lu{ll om1=Yz[Lv]C6[j+1],pm1=Y8[Lv]-Y8[j+1],om2=Yz[i]C6[j],pm2=Y8[i]-Y8[j];dCv=om1*V3-pm1*Jp;dCu=O[u]*pm2-L7[u]*om2;}Za penV=Vi*Y6 0.5,0.06*dv)+V1 0.65*Za(dCv)Pl)Vf penU=Vi*Y6 0.5,0.06*du)+V1 0.65*Za(dCu)Pl)Xb entry=((penV<=penU?2:1)<<16)|v;Za forgone=p<0?0:lost-res[p]Vf Xl=join-rent*Tt-Te*forgone-(1-Te)*Ll[v]*Q8-Y6 penV,penU)-Vi*(0.25*abs(i-j)/N)Zo p>=0)Xl-=Ja*Vi*(Bl[p]/16.0)Zo v==X4[u].Xw())Xl+=.35*Vi;Za z=join*r,reg=z-(Ll[v]+res[u])*r,di=abs(Lv-j),fee=r*Tt Vf pu=dCu*(r*Xj),pv=dCv*(r*Xj)Vf Lm=V1 Y6 pu+.1*du,pv+.1*dv),-1.,3.)Vf Qh=.29*Y6 8.,.2*Y6 du,dv))-.74*Y6 1.,.2*du)-.54*Y6 1.,.2*dv)Vf Ln=1.9*z+3.02*reg-1.16*Xh 0.,reg)-1.18*forgone*r-1.37*Y6 1.,fee);Ln+=Qh-.4*Y6 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X4[u].Xw());Ln-=alive*(p>=0?Bl[p]/16.:0.);Ln-=valuePrice*(.39*V1 pu,-1.,3.)+.25*V1 pv,-1.,3.)-.24*V1 Y6 pu,pv),-1.,2.)+.71*Lm+.51*V1 Lm,0.,2.));Xl=(1.-blend)*Xl*(r*4.9)+blend*Ln-drop*(Lv==j)Xb k=Yo++;Y4 k&&Ud[Pf<Xl){Ud[k]=Ud[Pf;Qs[k]=Qs[Pf;--k;}Ud[k]=Xl;Qs[k]=entry;}}Ve initialExtraPrice(Yu Wp sum=Be;Wx)sum+=abs(Za(Jp)*Y8[N]-Za(V3)*Yz[N])*Xj;Zd V1 0.003*N/(sum+0.1),0.45,4.0);}X7 tableQ Z3[32],slotsQ[25][32];Ze Zj Zm B0;Yd fillQ(Zc u,Zr sh Yb cs=Y6 sh,(Zr)J9[u]);Z7<32;++i Yb h=slotsQ[cs][i];tableQ[u][i]=cs?Cw[u*24+h]:u;}Ci initQ(Zr sh){Z7<=N;i++)Zm[i][N]=Zm[N][i]=0;Y1=1;k<=24;++k Wp prob=0,g=B3 j Qn i=1;i<=k;++i)g+=Ui/i;Z7<k;++i){prob+=g/k;g-=Ui/(Lv);Y4 j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Ym++u){fillQ(u,sh);Wx)Zm[Wr=(sr(Kj&Vg+((sr(Kj Vq<<19);}}X7 oldP=2,GAP=6,coalP=3;Wm quick(B5,Uo&m){Zu r=X9 Xb u=Jn Zu(Zj(r))*N)Ww Zo Zc(r>>Kl(r H4 Vy)*na)H4];Vk(r&3)==0&&Qu)u=BADA[((r H4 Vy)*Qu)H4]Xb id=0,x=Kp,e=tableQ[u][(r>>35)&31]Xb v=e Vy;if(Jn r>>47)&7)<oldP Cm){id=((r>>56)*Ql)>>8;Q1[id]Zo v<0||Vp(x+1)==v){id=Y3.alternative(u,id,(r>>4)&255);Q1[id Lg}e=v Wv y=V4 Zo Kq Yr Vb=x<y;Yr Xz=((e H4)&&((r>>40)&3))?Yr(e Vq:Yr(r>>42&1)Xb Jt=1+Jn(r>>50 Vy)*GAP
)>>14)Zo Jn r>>43)&7)<coalP)Jt=Xz?Uj[v]:U5[u];{if(Xz?(x+Zc(Vb)<Uf-8||x+Zc(Vb)>Vx+8):(y-Zc(Vb)<Hp-8||y-Zc(Vb)>Q2+8))Yc X8!(e H4)&&oldP>Zc(r>>47&7)Cm Yb ref=id;Jt=Pa(Xz){Y4 y+Jt<N&&Y3.Yq[Z2[y+Jt-1]][ref]==Z2[y+Jt])++Jt Lu{Y4 x>=Jt&&Y3.Yq[Z2[x-Jt]][ref]==Z2[x+1-Jt])++Jt;}}Zc z=Xz?y+Jt:x+1-Jt;Zc a=V2=Vb?Y6 x+1,Ld,z)):y;Zc b=Qk=Vb?(Xz?y:x+1):Y6 x,Xh y+1,z))Xb c=Vb?Xh y,Y6 N,z)):x+1;Vz=c-1;Zc i=a?Z2[a-1]:N,j=Z2[b-1],k=Z2[c-1],A=Z2[a],D=Z2[b],C=c==N?N:Z2[c];Zj g=Zm[i][D]+Zm[j][C]+Zm[k][A],h=Zm[i][A]+Zm[j][D]+Zm[k][C];m.dGi=Zc(g&Xy-Zc(h&Xy;m.dEi=Zc(g T7-Zc(h T7;Le=(Yz[c]C6[b])*(Qe)-(Y8[c]-Y8[b])*(W4);Ys}X7 crossed Z3[6],xc Z3,scan;Ve term,Ju;Ze X3 Lo B0;Z6 Zc Bn(Yu,Zc a,Zc c Jl=Z2[a-1],v=Z2[c-1],Wg[c];Zd Lo[u][y]+Lo[v][x]-Lo[u][x]-Lo[v][y];Ci pairCuts(Yu,Zc u Yb a=Kp+1,n=0,k[6]Zo a<N)Zb z=0;z<J9[u];z Jm b=Yi[Cw[24*u+z]Vy]Xb d=abs(b-a)Zo!b||d<2 Xc v=Z2[b-1],Wg[b]Xb A=Wz(x,b)+Wz(y,a)Xb B=Wz(u,b-1)+Wz(v,a-1)Xb g=Bn(s,We-Zc(term*28000*Cj(d)/N+.16*Y6 9,Y6 A,B)))Lc n>=6&&g<=k[5]Xc t=Y6 n,5);Y4 t&&k[Pg<g)k[t]=k[Pg,Hr[t]=Hr[Pg,--t;k[t]=g;Hr[t]=y;n=Y6 6,n+1);}xc[u]=n;}Wm braid(Lh,Zc Yx,Zc Cz Jl=X6(N),x=Kp+1 Zo!xc[u]||x>=N)Yc Zc y=Yi[Hr[X6(1+X6(xc[u]))]]Zo x>y)Qg(x,y)Zo!x||x+1>=y)Yc Zc a=0,b=0,c=0,d=Ts Zz=-1e99;Xq<scan;j++){Zu w=Q3 Xb i=1+Jn(w Ww*Yx)Ww Xb k=(w&15)<(Zr)Cz?i:1+Jn(w>>8 Vy)*Yx)H4)Xb A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zo!A||A<0||B>=C||D>=N Xc f=w&16?Bn(s,A,C):Bn(s,B,D);ll Y7=(Yz[D]C6[B])*(Y8[C]-Y8[A])-(Y8[D]-Y8[B])*(Yz[C]C6[A])Vf q=f-Y7*Ju;if(q>Zz)Zz=q,a=A,b=B,c=C,d=D,Le=Y7;X8!a)Cg=d-1;m.j=c;Z4 add=J4 Yb x=Ph,y=Z2[j-1],v=Ub],w=Z2[j]Pq(y,w),t=sr(x,w),z=Pr);};add(a,c);add(b,d);Ys}Ve coins[4096];X7 multiK,nShift;Wm fan(Lh,Za Up,Za Z1,Za slack,Za&Wj){Zu a=Q3,b=Q3 Xb u=Jn Zu(Zj(a))*N)Ww Zo Zc(a>>Kl(a H4 Vy)*na)H4];Vk!(a&3)&&Qu)u=BADA[((a H4 Vy)*Qu)H4]Xb i=Kp+1,e=tableQ[u][a>>35&31],v=e Vy;if(Zc(a>>46&7)<oldP Cm){Q1[(a>>56)*Ql>>8 Lg e=v Wv j=V4 Zo i==j||i-1==j)Yc Yr Xz=e H4&&(a>>40&3)?Yr(e Vq:Yr(a>>42&1)Zo Xz?Wz(v,i-(i>j))>8:Wz(u,j-(i<=j))>8)Yc Zc x=i==N?N:Ub],y=!j?N:Z2[j-1];ll q=Yz[j]C6[i],p=Y8[j]-Y8[i]Vf P=Xj*Z1*p,Q=Xj*Z1*q;Zc Jt=Zc(a>>43&7)<coalP?(Xz?Uj[v]:U5[u]):1+Jn(a>>50)*nShift)>>14)Xb mn=i<j?(Xz?j+1:0):j+1,mx=i<j?(Xz?N:i-1):i-Pa(mn>mx)Yc Bz=Xz?Y6 mx,j+Jt):Xh mn,i-Jt);Zj l=Zm[Wr,h=Zm[u][x]+Zm[y][v];Vj Vi=Tu;Za th=1/Up,Zz=B3 kept=-1;Hx<multiK;t Jm w=k+(Xz?t:-t)Zo w>mx||w<mn)w=Xz?mn+t-1:mx-t+Pa(w<mn||w>mx)Xg Zc o=w?Z2[w-1]:N,d=w<N?Z2[w]:N;Zj ge=l+Zm[y][d]+Zm[o][x],Tf=h+Zm[o][d]Xb dg=Zc(ge&Xy-Zc(Tf&Xy,dr=Zc(ge T7-Zc(Tf T7 Vf Ws=coins[b&4095]*th;Za z=slack+dg*Vi-dr*2e-6-(Yz[w]C6 H8*P+(Y8[w]-Y8 H8*Q+Ws;if(z>Zz){Zz=z;Wj=Ws;kept=w;m.dGi=dg;m.dEi=dr;Xg}b>>=12;X8 kept<0)Yc k=kept;V2=Y6{i,j,k});Vz=Xh{i,j,k})-1;Qk=i+j+k-V2-Vz-1;Le=(Yz[k]C6 H8*p-(Y8[k]-Y8 H8*q;Ys}X7 maxBlock,extendC;Jk lift(Yg,Zn&w,Za Ws,Um,RNG&r Xf=J2;Yr Xx=b-a<c-b;if(Y6 b-a,c-b)>4||c-a<3)Yc Zu keep[8]={};Z4&Qs=Xx?L9:L8;Z4 add=Vh v H7*p=&Qs[Lj*v]Yy z=0;z<Lj;z++)keep[z]|=p[z];}Xb l=Xx?b:a,h=Xx?c:b;Y1=Xx?a:b;k<(Xx?b:c);k++)add(Xu)Xb p Z3,t Z3,n=0,f=0;Yr spread=extendC&&X6(16)<extendC;Zc Je=-1;Zb d=0;d<h-l;d Jm k=Xx?l+d:h-d-1,x=Xu;Yr force=keep[x>>6]>>(x&63)&1 Zo!force&&spread&&k==Je){force=Ko add(x)Ck force Y0 n>=maxBlock)Yc t[n++]=x;if(spread&&((Xx?Uj[x]:U5[x])>1))Je=k+(Xx?1:-1)Lu p[a+f++]=x;X8!n||!f)Yc if(Xx){Bk(Lx+a,Lx+b,p+a+f);Bk(t,t+n,p+c-n)Lu{Th(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Bk(Lx+b,Lx+c,p+a+n)Wv dg=0,de=0,Vv=-w.Uq(m),u=Vp(a-1),v=u;ll po=Yz[a],
dc Qn i=a;i<=c;i Jm x=i==c?Vp(c):p[i],y=Vp(i);Zj j=sr(u,x),k=sr(v,y);dg+=Zc(j&Vg-Zc(k&Vg;de+=Zc(j Vq-Zc(k Vq;u=x;v=y;if(i==c)Xg Zc d=Wz(x,i)Zo d>8)Yc Vv+=d*w.Vt[x];dc+=(po-Yz[Yi[x]])*L7[x];po+=O[x]Ck Hl+dc>B||dg*.001*Z5-de*2e-6-Z1*dc*Xj+Ws<=Zv*Vv)Yc Bk(p+a,p+c,Lx+a);s.W6(a,c-1);Hl+=dc;s.Gi+=dg;s.Ei+=de;s.H6;w.Tg(s,m,Vv);Ys}Ve Bo[65536],therm,baseNoise;X7 lenG,keepG;Jk heatBath(Lh,Za Up,Um,Za&Wj Yb a=(Qu&&X6(4)==0)?(Cr%N:X6(N)Xb U3=Y6 N-a,X6(16)<keepG?Uj[Z2[a]]:1+X6(lenG))Xb b=a+U3,Wg[b-1],lo0=0,hi0=N-U3;Zb i=a;i<b;i++Jl=Ub];lo0=Xh lo0,Hp-i+a);hi0=Y6 hi0,Q2-i+a)Yy v:V6[u]T6 V4<a)lo0=Xh lo0,V4+1)Yy U1)if(V4>=b)hi0=Y6 hi0,V4-U3)Ck lo0>hi0)Yc Zc l=Vp(a-1),h=Vp(b);Z4 Xl=J4){Zj z=sr(i,j);Zd Zc(z&Vg*Tu-Zc(z Vq*2.e-6;}Vf Q8=Z1*Xj*(Qe),beta0=Z1*Xj*(W4)Vf c0=Xl(l,x)+Xl(y,h)-Xl(l,h)-Q8*Yz[a]+beta0*Y8[a];Zr Vo=Q3 Vy;Za T=therm/Up,ss=B3 Wo=-1;Za Zz=c0+T*baseNoise*Bo[Q3 Vy]-Y6 2.e-3,Zv*8)Yy k=lo0;k<=hi0+U3;k++Y0(k>=a&&k<=b)||(k<a?k:k-U3)<lo0||(k<a?k:k-U3)>hi0 Xc i=Vp(k-1),j=Vp(k)Vf z=Xl(i,x)+Xl(y,j)-Xl(i,j)-Q8*Yz[k]+beta0*Y8[k]Vf nx=Bo[(Vo+k)Vy]*T;if(z+nx>Zz)Zz=z+nx,Wo=k,ss=nx;X8 Wo<0)Yc V2=Y6 a,Wo);Vz=Xh b,Wo)-1;Qk=Wo<a?a:b;Qm;Wj=Xh 0.,ss);Ys}X7 invK,invQ Z3[12],nr Z3;Yd Us{Ya v Jm n=Ts Qf[12];Ye{if(Xa[Wr<-1e6 Ue x=Xa[Wr-Q8*res[u]Xb t=Y6 11,n)Zo n==12&&x<=Qf[11])Zf Y4 t&&x>Qf[Pg)Qf[t]=Qf[Pg,invQ[v][t]=invQ[v][Pg,t--;Qf[t]=x;invQ[v][t]=u;n=Y6 12,n+1);}nr[v]=n;}}X7 layers;Ve Ti,Jv,recovery;Ve weightR,limitR,pruneR,Jw;Ze array<ll,3>oldKey[24];X7 Ux;X7 tick,Bp;Ve caution;X7 dead B0;X7 nextK,stepK;Z6 Yt turn(Ky,Zh Uo&m,Zc X0 Y0 w.U7){Vn;Zd Wv*Po(t,p,Y9*x)Qz,T9;Qr(p+y,Cf+y,p,Y9*x);Qr(p,t,Y9*y)Wv was=w.X2;w.X2+=X0;Zc Xv=was?Lf[V2]:0;ll o=Yz[V2],r=Y8[V2]Yy k=V2;k<=Vz;k Jm v=Xu;Z4&z=data0[v];V4=k;Yz[W1=o+=z.o;Y8[W1=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Xa[k]=w.Vt[v];w.D[k]=b*Ld,Xh l,h));Lf[W1=Xv+=w.D[k]Ck w.X2 Y0!was)fill(Lf+1,Lf+V2+1,0)Zo!was)fill(Lf+Vz+2,Lf+N+1,Xv);Vk X0)Y1=Vz+2;k<=N;k++)Lf[k]+=X0;}s.W5;}Jk Tj;X7*track;Jk Lp(Ky,Zh Uo&m,Za room,Um,Zc Uw Y0 Uw==Ux)Tj=Zq Zc Tf=w.Uq(m);oldKey[Uw]={Hl,s.Gi,s.Ei};Z4 no=[]Wq{Yc}Xb v=w.Vv(s,m,Tf,no)Zo v==w.Vs)Yc room-=v*Zv;if(Uw==Ux H7 fee=J4 Yb x=Vp(i),y=Vp(j)Zo x<0||y<0)Zd 0. Cb K5[3]={fee(V2-1,Qk),fee(Vz,V2),fee(Qk-1,J2)}Vf K9=Xh{K5[0],K5[1],K5[2],0.})Vf held=Zv*Ld,v)Vf score=(room+Y6 held,.38*Jw)+K9+.6*Jv)/Jw;if(score<-.11)Yc Zc K1=V1 Zc(8+score*12),0,15)+16*((Vz-V2>35)+2*(v>0)+4*(Uw>0)+8*(K9>.5*Jw));X7 good[256],Yo[256]Xb&f=Yo[K1],&g=good[K1]Zo f>=192)g/=2,f/=2;Ze RNG explore(337273)Zo f>48&&g*24<f&&explore.range(4))Yc++f;track=&g;}turn(s,w,m,v)Xb cuts[3]={V2,V2+J2-Qk,J2}Xb g=-1;Za low=1e5;Y1:cuts)if(k&&k<N Yb x=Z2[Pf,y=Xu Qq Vf z=Qp-.002*((e T7*.001)-res[x]-Ll[y]Zo z<low)g=k,low=z;X8 g>0 Jl=Z2[g-1],v=Z2[g]Xb limit=Y6 J9[u],stepK)Xb n=Y6 invK,nr[v])Vf Zz=Uw?-Jv:0.,remain=Ts Bq=Uw?-Jv-limitR*Jw:0.;Za ceiling=Uw?pruneR*Jw:0.;Uo more,C1;Zc arg1=N,arg2=N;Zh Yr branch=Uw&&!Tj;Za Xs=Zz,K9=0.;Zc Jx=limit+n;Zc trials=Jx?nextK:B3 z0=0,U3=1;Zc a0=Z2[g-1],b0=Z2[g];Zj Tf=Zm[a0][b0]Yy t=0;t<trials;t+=2 Yb z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;Zc i=g,j=g;if(z<limit)j=Yi[Cw[u*24+z]Vy];Y2 i=Yi[invQ[v][z-limit]]+1;Zc Jt=U3 Zo++z0==Jx)z0=0,++U3;if(i==j||i==j+1 Xc a=Y6 i,j),b=Xh i,j)Xb xi=i==g?a0:Ph,yi=i==g?b0:i==N?N:Ub],xj=j==g?a0:j?Z2[j-1]:N,yj=j==g?b0:Z2[j];Zj one=Zm[xi][yj],two=Tf+(i==g?Zm[xj][yj]:Zm[xi][yi]);ll po=Yz[i],pp=Y8[i],O2=Yz[j]-po,P2=Y8[j]-pp;Zc k0=i>j?Xh a+1,b-Jt):Ld,a-Jt),k1=i>j?Y6 b-1,a+Jt):Y6 N,b+Jt)Pm
k=Xz?k1:k0;if(k==a||k==b)Zf Uo h;Zc L=h.a=Y6 a,k),D=Xh b,k),C=h.b=a+b+k-L-D;h.c=D-Pa(L==V2&&D-1==Vz&&C==cuts[1]Tw!w.U7&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8)Xc xk=k?Z2[Pf:N,yk=k<N?Xu:N;Zj A=one+Zm[xj][yk]+Zm[xk][yi],Z=two+Zm[xk][yk];h.dGi=Zc(A&Xy-Zc(Z&Xy;h.dEi=Zc(A T7-Zc(Z T7;h.dC=(Yz[k]-po)*P2-(Y8[k]-pp)*O2;Za rem=room+h.dGi*.001*Z5-.000002*h.dEi-h.dC*Z1*Xj;Zc d=w.Uq(h)Zo rem+Zv*d<=Bq Xc p=w.Vv(s,h,d,Vh z){Zd rem<=Zv*z+Bq;}Lc p==w.Vs||rem<=Zv*p+Bq Ue Km=room+deltaF(s,h,1,Z1)Vf Ha=Km-Zv*p;if(Ha<=Bq)Zf array<ll,3>Ud{Hl+h.dC,s.Gi+h.dGi,s.Ei+h.dEi}Xb ix=Uw;Y4 ix<=Ux&&oldKey[ix]!=Ud)ix++Zo ix<=Ux Tw Ha>0 Y0!Xm(s,h))Zf turn(s,w,h,p);Ys}{Z4 weak=Vh x,Zc y Y0 x==N||y==N)Zd 0.;Za q=Bb Qq;Zd q-Qp+.002*((e T7*.001);}Vf opt=Xh{weak(xi,yj),weak(xj,yk),weak(xk,yi)});Ha+=Y6 ceiling,weightR*opt)Zo Ha<=H9 Xc x=Z2[L],y=Z2[D-1]Zo tick-dead[x][y]<Bp)Ha-=caution*Jw;if(Ha<=H9||!Xm(s,h)Tw Ha>Zz Y0 branch)C1=more,Xs=Zz,K9=remain;Zz=Ha;more=h;remain=Km;arg1=x;arg2=y;}Vk h.a!=more.a||h.b!=more.b||h.c!=more.c){C1=h;Xs=Ha;K9=Km;}Bq=Xh Bq,H9-ceiling);}}X8 more.b Y0 Lp(s,w,more,remain,Ly,Uw-1))Ys dead[arg1][arg2]=tick;if(C1.b&&!Tj){Tj=Ko if(Lp(s,w,C1,K9,Ly,Uw-1))Ys}}}Uo inv;inv.a=V2;inv.c=Vz;inv.b=cuts[1];inv.dC=-Le;inv.dGi=-m.dGi;inv.dEi=-m.dEi;turn(s,w,inv,-v);Yc}Yn Survival{Zc La=0,n Z3,Xe Z3;Yt Tg(Yu){++La Qd Jl=Xu,v=Vp(k+1)Zo n[u]&&Xe[u]==v)n[u]++;Y2 n[u]=1,Xe[u]=v;}}Za strength Yv Ki n[a]&&Xe[a]==b?Y6 1.,Za(n[a])/Xh La,1)):0.;}}U9;Yn Trellis{using U64=Zu;Ze V7 M=3841,H=8192,K=12288,J=4096;Yn Arc{Kc v,Je;C9 Front{Zc tail,Yq;Za score;C9 Set{U64 Ud;Zc head;ll Wa;U64 sig;C9 Map{Set Wt[M+1]Xb Yo=B3 Qs[H]={};X3 Wu[4][J],Yq[4][M+1];Yt Wd){Yo=0;memset(Qs,0,sizeof(Qs));memset(Wu,0,sizeof Wu)Wv slot(U64 x){Zr g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Y4 Qs[g]&&Wt[Qs[g]].Ud!=x)g=(g+1)&(H-1);Zd g Wv add(U64 x,U64 sig=0 Yb&i=Qs[slot(x)]Zo!i){i=++Yo;Wt[i]={x,-1,0,sig}Yy Hu<4;b++H7&w=Wu[b][(sig>>(b*12))&(J-1)];Yq[b][i]=w;w=i;}}Zd i;}}tables[2];Front line[2][K];Arc choice Z3[K];X3 p[M]Z3;U64 Ud[512],Q5[M],tag Z3,Hb[M]Xb n=B3 Br=3840;Za Xv=0.283,Yq=Xv;Trellis(){RNG r(93979)Yy z=0;z<512;z++){Ud[z]=(Q3&~511ull)|z;if(z<505)tag[z]=Q3&~(U64(J-1)<<((z&3)*12));}}Yt save(Yu,Za Vc Y0 Vc<Yq||n>=Br||n>=M-1)Zd;copy_n(J3,N,p[n++]);Yq+=(.985-Xv)/Br;}Yt solve(Zk,Za Tk,Zc Wb=0,Za Z1=1.){copy_n(J3,N,p[n])Xb r=n+1-Wb;Ur(Q5,r,0);Ur(Hb,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->Wd);x->Wt[x->add(0)].head=0;u[0]={N,-1,0}Vf Wk=Tu;Za Zz=Wh;Zc end=-1,idx=-1;Za Wj=0;Z4 w=[&]Yv{Zj h=Zm[L2;Zd(h&Xy*Wk-(h Q0}Xb by[M]Qd Pn y->Wd)B7<r;j Jm v=p[j+Wb][k];Q5[j]^=Ud[v];Hb[j]^=tag[v];by[j]=y->add(Q5[j],Hb[j])Wv q=B3 ref=Xu,Ja=k?Z2[Pf:N;Wj+=w(Ja,ref)C6[k]*L7[ref]*Xj*Z1;Zb h=1;h<=x->Yo;h++){Set&Jd=x->Wt[h]Zo Jd.head<0)Zf Zb Hu<4;b++)Zb t=y->Wu[b][(Jd.sig>>(12*b))&(J-1)];t;t=y->Yq[b][t]){U64 X0=Jd.Ud^y->Wt[t].Ud;Zc z=X0&511 Zo(z&3)!=b||z>=N||X0!=Ud[z]||lo[z]>k||hi[z]<k Ue Km=-1e30;Zc arg Qn i=Jd.head;i>=0;i=u[i].Yq Wp f=u[i].score+w(u[i].tail,z)Zo f>Km)Km=f,arg=i;}Km-=Jd.Wa*L7[z]*Xj*Z1;Set&to=y->Wt[t];to.Wa=Jd.Wa+O[z]Zo q>=K)Zf choice[k][q]={(Kc)z,(Kc)arg};v[q]={z,to.head,Km};to.head=q;if(t==by[r-1]Yb Xe=k+1<N?Z2[W1:N;Za f=Km-Wj+w(z,Xe)-w(ref,Xe)Zo f>Zz)Zz=f,end=k,idx=q;}++q;}X8!q)Xg Qg(Kj;Qg(x,y)Ck end<0)Zd;Z4 ans=Z2;Y1=end;k>=0;k--H7 a=choice[k][idx];idx=a.Je;ans[k]=a.v;X8 X1(ans)&&scoreF(ans)>s.F()+Wh Y0 fullCost(ans)<=B)s.Wd ans),Yh Vk Z1<2.5&&Zw<Tk)solve(s,Tk,Wb,Z1==1.?1.5:2.5);}}};Ze Trellis net;Yn Flow{Zu
known Z3[8]={};X3 Je Z3={},Lm Z3={}Xb periods=Ts turn=1.,nov=1.,response=1.,switched=-1.;Yt observe(Yu,Za Xn Yb dif=0,add=0,dist=0 Qd Jl=Xu,v=k==H5?N:Z2[W1;Zu&Qs=known[u][v/64],h=Qa(v&63);dif+=v!=Je[u];add+=!(Qs&h);Qs|=h;dist+=Y6 12,abs(Lm[u]-k));Lm[u]=k;Je[u]=v;X8++periods==1)Zd;Za z=dif+.03*N;turn+=.2*Cj(dif)/N-turn);nov+=.2*(add/z-nov)Vf movement=V1 dist/(9.*z)-(1.23-.46*Xn),-.55,.55);response=exp(0.5625*movement)Vf detect=nov;if(switched<0&&Xn<Ti&&Xn>=.18&&detect<0.07){switched=Xn;Ti=Xn;}}}K2;Yn Pivot{Zc mode=1,extent=12,outer=5;Zc every=2048,Cz=5;Za heat=.35,Xv=.28;Yn Option{ll Y7;Za Ud;Zc cut,Ha,risk,X0;C9 List{Option a[16]Xb n,edge;Yt put(Option q Yb j=n++;Y4 j&&a[j-1].Ud<q.Ud)a[j]=a[j-1],--j;a[j]=q;}C9 Pick{Uo m;Zc mid=0,X0=Ts Xl=0,Ud=0;};Ve jitter(Za amp,Zr Cy,Zc u,W2 amp*Bo[((Cy^Zr(u*509+v))*0x9e3779b9u)H4];}Yr choose(Yu,Zh Zn&w,Zc h,Um,Za Ws,Za scatter,Zr Cy,Pick&ans){List Vb[41],Xx[41]Xb sizes[2]={};Vj Wk=Tu;Zh Yr clean=Bd+s.G>=1.;Ua f=Z2[h-1],t=Z2[h];Zr Q9=Zm[f][t]Pm n=Xz?N-h:h;Z4 groups=Xz?Xx:Vb;Zb Jf=0;Jf<=Y6 n-1,extent);Jf Jm i=Xz?h+Jf:h-Jf;Zc u=Xz?Ub]:Ph Zo Wz(u,h-1+Xz)>8||(!Jf&&mode==2))Zf Z4&q=groups[sizes[Xz]];q.n=0;q.edge=u Zo!Jf)q.put({0,0,h,0,0,0});Y2 Zb U3=1;U3<=Y6 n-Jf,outer);U3 Jm c=Xz?i+U3:i-U3;Uo m;V2=Xz?h:c;Qk=i;Vz=(Xz?c:h)-1 Zo!Xm(Ut)Xg Zc X0=w.Vv(s,m,w.Uq(m),[]Wq{Yc}Lc X0==w.Vs Xc p=c?Z2[c-1]:N,d=c<N?Z2[c]:N;Zr Tf=Zm[p][d]+Zm[Ph][Ub]];Zr Ln=Xz?Zm[p][t]+Zm[Ph][d]:Zm[p][Ub]]+Zm[f][d]Xb g=Zc(Ln&Xy-Zc(Tf&Xy,r=Zc(Ln T7-Zc(Tf T7;ll money=(Yz[J2]C6 H8*(Y8[i]-Y8[V2])-(Y8[J2]-Y8 H8*(Yz[i]C6[V2]);q.put({money,g*Wk-r*.000002-money*Z1*Xj-X0*Zv,c,g,r,X0})Ck q.n)++sizes[Xz];}}Zb Uc<sizes[0];a++)Zb Hu<sizes[1];b++H7&x=Vb[a];Z4&y=Xx[b]Xb u=x.edge,v=y.edge Zo(u==f&&v==t)||(mode==3&&u!=f&&v!=t))Zf Zr e=Zm[Wr Xb g=Zc(e&Xy-Zc(Q9&Xy,r=Zc(e T7-Zc(Q9 T7 Vf C2=g*Wk-r*.000002+Ws;Za noise=jitter(scatter,Cy,Kj Vf Q4-1.e-12;Z7<x.n;i++H7&l=x.a[i]Zo clean&&l.Ud+y.a[0].Ud<cutoff)Xg Xq<y.n;j++H7&z=y.a[j]Zo clean&&l.Ud+z.Ud<cutoff)Xg Uo m;V2=l.cut;Vz=z.cut-1;Qk=Kp+1;m.j=V4;m.dGi=g+l.Ha+z.Ha;m.dEi=r+l.risk+z.risk;Le=l.Y7+z.Y7;Zc X0=l.X0+z.X0;Za d=Wf,1,Z1)-Zv*X0;if(d+Ws<=0 Ue X2=d+Ws+noise;if(X2>ans.Ud)ans={m,h,X0,d,X2},Q4-1.e-12;}}}Zd ans.mid!=0;Ci apply(Ky,Zh Pick&ans H7&m=ans.m;Zc h=ans.mid;Z4 b=Lx Zo Qk<h)rotate(b+V2,b+Qk,b+h)Zo m.j>h)rotate(b+h,b+m.j,b+J2);Ba s.W5;w.Tg(s,m,ans.X0);}Yr drive(Ky,RNG&r,Za Up,Um Yb h=1+X6(H5)Zo Qu&&X6(8)<Cz)h=Y6 H5,Cr;Pick a;Zr Cy=Q3 Zo!choose(s,w,h,Ly,coins[Cy&4095]/Up,heat/Up,Cy,a))Yc apply(s,w,a)Zo!w.X2)Yh Ys}};Yd refreshValues(Yu){Zb Uc<N;++a){B6=-1e9;Zb c:X4[a])B6=Xh B6,sv(a,c)*Z5 Uu(a,c)-Te*Ll[c]);}Ci mirror(Ky,Zr Zs){Bf=!Bf;Qg(O,L7);Qg(V6,K0);Qg(L8,L9);Th(topo.Yl,topo.Qj);Vl Yb l=lo[i];lo[i]=H5-hi[i];hi[i]=H5-l;Cc};Qg(res[i],Ll H8;xc[i]=0;Xq<i;j++){Qg(SR[i*N+j],SR[j*N+i]);Qg(Lo[W3,Lo[j]H8;Qg(tax[W3,tax[j]H8;Qg(Xa[W3,Xa[j]H8;Qg(dead[W3,dead[j]H8;}}Hx<Ql;t Jm a Z3;Ur(a,N,-1);Yf Yb Q1[t]Zo v>=0)a[v]=u;}Ye Y3.Yq[u][t]=a[u];}Y3.B4;Z4 flip=[&](Zp&x){Th(x.p.Yl,x.p.Qj);x.W6(0,H5);};Qg(Uj,U5)Zo U9.La){Survival tmp{};tmp.La=U9.La;Ur(tmp.Xe,N,-1)V9 a Jm b=U9.Xe[a]Zo b>=0)tmp.Xe[b]=a,tmp.n[b]=U9.n[a];}U9=tmp;X8 K2.periods Yb Tf Z3;Ur(Tf,N,N)V9 a++){Tf[K2.Je[a]]=a;K2.Lm[a]=H5-K2.Lm[a];}copy_n(Tf,N,K2.Je)V9 a++){K2.known[a][N/64]&=~(Qa(N%64))Yy Hu<a;b++H7&x=K2.known[a][b/64];Z4&y=K2.known[b][a/64]Zo((x>>(b%64))^(y>>(a%64)))&1)x^=Qa(b%64),y^=Qa(a%64);}}}flip(s);flip(K8);w.Wd s)Qd)Lf[W1=Lf[k]+w.D[k];Z7<Hm;i++)Th(net.p
[i],net.p[i]+N)Xb lower Z3,upper Z3;Yf Yb a=Hp,b=Q2 Yy v:V6[u])a=Xh a,V4+1)Yy U1)b=Y6 b,V4-1);lower[u]=a;upper[u]=b;}Vj local=.47,dis=.65,Y7=.72;Ye V8(Xa[Wr>-100. Yb i=Kp,j=V4;Z4 penalty=Vh a,Bz,Zc d Yb Wo=k-(d<k)Vf charge=Za((Yz[k]C6[d])*L7[a]-(Y8[k]-Y8[d])*O[a])*Xj;Zc Jt=Ld,Xh lower[a]-Wo,Wo-upper[a]));Zd Y7*V1 charge,-.4*Jw,2.*Jw)+dis*Jw*Y6 1.,.24*Jt);}Vf fee=Y6 penalty(u,j,i),penalty(v,Lv,j));Xa[Wr=sv(Kj*Z5-Jo(Kj-.075*Tt-local*(fee+Jw*.55*abs(i-j)/N);}Jr;J6;}Jk threadRoute(Ky,RNG&r,Um,Za Up){V7 K=5,H=1<<K;Zc U3=Y6 N,16+X6(48)),l=X6(N-U3+1),h=l+U3;Zc flag Z3={},free[K],Q9 Z3,n=0,req Z3={},Wo Z3={}B7<K;j++Wp Jg=-1e30;Zc id=-1;Hx<10;t Jm i=l+X6(U3),v=Ub]Zo flag[v]Xc x=Vp(i-1),y Pi Vf z=(sv(x,y)-sv(x,v)-sv(v,y))*Z5-.002*(rv(x,y)-rv(x,v)-rv(v,y));z+=coins[Q3&4095]*Jw*.39;if(z>Jg)Jg=z,id=v;X8 id<0)Yc flag[id]=1<<j;free[j]=id;}ll T4[H]={}Yy m=1;m<H;m++)T4[m]=T4[m&(m-1)]+O[free[Vu(m)]]Yy i=l;i<h;i Jm v=Ub]Yy Tx(Kp>=l){req[v]|=flag[u]Zo!flag[u])Wo[v]=Xh Wo[v],Wo[u])Ck!flag[v])Q9[n++]=v,Wo[v]=n;}Ve dp Z3[H][K+1];Ze char who Z3[H][K+1];Z7<=n;i++)Zb m=0;m<H;m++)Ur(dp[i][m],K+1,-1e20);dp[0][0][K]=0;ll C3=0;Z4 edge=[&]Yv{Zd Hv-Jo(We;}Vf Zz=-1e19;Zc Xe=-1;Z7<=n;i++Jl=i?Q9[i-1]:Vp(l-1)Yy m=0;m<H;m Jm k=l+i+Qw(m)B7<=K;j++Wp f=dp[i][m][j]Zo f<-1e18 Xc x=j==K?u:free[j]Zo k==h){f+=edge(x,Vp(h)Lc f>Zz)Zz=f,Xe=j;Zf}Hx<=K;t++Y0 t==K?i==n:m&(1<<t)Xc v=t==K?Q9[i]:free[t]Zo(req[v]&~m)||(t<K&&i<Wo[v])Xc z=w.Y5(v,k)Zo z>8 Ue g=f+edge(x,v)-(C3+T4[m])*V3*Xj*Z1-z*w.Vt[v]*Zv;Zc a=i+(t==K),b=m|flag[v]Zo g>dp[L2[t])dp[L2[t]=g,who[L2[t]=j;}}X8 i<n)C3+=O[Q9[i]]Ck Xe<0)Yc Zp q=s;Zc X0 Qn i=n,m=H-1,k=h;k>l;Yb j=who[i][m][Xe],v=Xe==K?Q9[--i]:free[Xe];q.p[--k]=v;m^=flag[v];Xe=j;X0+=w.Y5(v,k)*w.Vt[v]-w.D[k]Ck q.p==Z2)Yc q.Wd q.p)Zo q.Y7>B||q.F()-s.F()-(Z1-1)*(q.Y7-Hl)*Xj-X0*Zv+coins[Q3&4095]/Up<=0)Yc s=move(q);w.Wd s);Vl)Lf[Lv]=Lf[i]+w.D[i];w.X2=Lf[N]Zo!w.X2)Yh Ys}Yn Drift{Kc lag[32]Z3;Zc at=Ts ema=-1;Za observe(Yu,Zc n,Za goal,Zc Ks,Za Tl,Za Q8 Yb different=0,index=at++%n;Vl Jl=Ub],v Pi;different+=lag[index][u]!=v;lag[index][u]=v;X8 at<=n)Zd 1.;Za Bs=(different+.05*N)/(Ks+.05*N)Vf ref=(N*(1.-exp(-Tl*8192*n*.46/N))+.05*N)/(goal+.05*N)Vf rel=V1 Bs/ref,.35,2.5)Zo ema<0)ema=rel;ema+=.17*(rel-ema);Zd pow(ema,Q8);}}drift;Yd anneal(Zk,X5,Lr,Za heat=Ui,Za mu0=Be Y0 heat>.5&&N>=50)K7(Qo+s.G));Vj curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;Ua mode=1,Yx=4,Cz=6;Vj factor=2.09,initprice=0.71,pEnd=0.747;scan=2;term=.6;Za qq=1./Tc;Ju=29000/(qq*100+.002);U2){xc[i]=0;Xq<N;++j)Lo[W3=Zc(Ju*(qq*sv(i,j)-Jo(i,j)));}Ju*=Xj;Vj live=0.874,kept=1.4,rho=.27,K4=.05;Za ema=-1;Zc hist Z3;Vl)hist[Ub]]Pi;Ua chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Za&d:Bo Wp u=(Zt(1048576)+.5)/1048576.;d=-log(-log(u));}weightR=.9;limitR=.5;pruneR=.7;Jw=Un;layers=7;recovery=2.18;nextK=30;stepK=5;Ti=.34;Vj grantW=0.76,gateW=1,radiusW=1.5;Ua freq=8;caution=.6;Bp=17;Vj lose=2.52;invK=stepK;if(invK&&N>=50)Us Vf Xn=0;Vj ramp=lose*1.875,pivot=.018;Ua liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Z7<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP=5;conf=1.5;Ja=.06;rent=.05;Zh Yr adapt=N>=20,Xo=heat>0.5;if(Xo){Ql=Y3.slot=0;Ur(Uj,N,1);Ur(U5,N,1);}Za Vi=0.001+38.0*Y6 0.01,Z5)Vf T0=adapt?Vi*(Xo?0.38:0.135):heat*C0(s,Va,1)Vf Tend=adapt?Vi*0.055:T0*1e-4;Za Up=Ui/T0,adj=Be;long Xe=Ts Xv=Zw,invDur=Ui/Xh 1e-9,Z0-Xv);Yh long Vw=0,Vd=0;Zn Qh;Zp peak;Za Jg=-Z9;Zc arcs=0 Zi Zh
Z4&Qs:K0)arcs+=Zc(Qs Yk);Zh Zr Zs=N<50?0u:(4*arcs<N?6:13);Ua fq=15-mode;if(Zs)initQ(Zs);Yr Lb=Hn&&Hl<=B;if(Lb){Ur(Qh.Vt,N,4);Qh.Wd s);Qh.U7=Ko Ye if(Hp||Q2!=H5)Qh.U7=Zq}Za control=Ui;Zc Wl=0;Vj extra=(Hn)?initialExtraPrice(s):Be;Za Zv=Be,Z1=Ui;Z4 Tm=[&](){Lb=false Zo!W0)Zd;Z4 p=Q6(Z2)Zo X1(p)&&Uv<=B)s.Wd p);Y2 s=K8;W0=0;Yh}Vf Jy=.625;Za Tn=.45;Za wave=.34,wake=B3 pairA Z3,pairB Z3,paid Z3,np=0;Z4 clearWave=[&](Y0!Jc)Zd;Z7<np;i Jm a=pairA[i],b=pairB[i];SR[a*N+b]-=Zr(paid H8<<17;Zm[L2-=Zr(paid H8<<19;}Jc=Zq np=0;L6.H6 Zo!W0)Yh};constexpr Za sens=.92,goalTune=1.1,startLag=.28;V7 tau=15;Ze Pivot dual;RNG pivotRng(Va.s^0xabb195c18ULL)Zi;;Vd++Y0(Vd&255)==0 Wp t=Zw;tick=1+Bp+Zc(Vd>>10)L5*invDur;Xn=Vc;if(Jc&&(Vc>=wake||Vc>=Tn||Vc>=Jy||Vc>=.965))clearWave(Lc Lb&&!Jc&&Vc>=wave&&Vc<.925&&Vc+.01<Tn&&Vc+.009<Jy){wave=Vc+.036;wake=Vc+.007;Zc amount=V1 Zc(1.8e6/Up),60,520)Yy k=1;k<N;k Jm a=Z2[Pf,b=Xu Zo Bl[a]<8||pivotRng.range(10)Ue K5=res[a]+Ll[b]-Hv+Jo(We Zo K5<-.55*Jw)Zf pairA[np]=a;pairB[np]=b;paid[np++]=amount;SR[a*N+b]+=Zr(amount)<<17;Zm[L2+=Zr(amount)<<19;}Jc=Ko L6.H6;X8 Lb&&Vc>=Tn&&Vc<.956&&!Hw){Tn+=.25;mirror(s,Qh,Zs);Jg=-1e20;Z4 invert=[](Z4 Qs Yb Je Z3;Ur(Je,N,-1);Vl)if(Qs[i]>=0)Je[Qs[i]]=i;copy_n(Je,N,Qs);};invert(hist);Yj<Y6 tau,drift.at);k++)invert(drift.lag[k])Ck Lb&&Vc>.45&&!Hw)Vw+=threadRoute(s,Qh,Va,Ly,Up)Zo Lb&&dual.mode&&Vc>=dual.Xv&&Vc<.982&&!(Vd&(dual.every-1))&&dual.drive(s,Qh,pivotRng,Up,Ly))++Vw;if(Hn&&Vc>=.08+U9.La*.15)U9.Tg(s)Zo Hn&&!Hw)K2.observe(s,Vc)Zo Hn Y0!Hm&&Vc>=net.Yq){K7(Z5);Jr;}net.save(s,Vc)Ck Hn&&Vc>=Jy&&Vc<.975&&!U0){Jy+=.085;Zp b=K8;Za f=U6;net.solve(b,Z0,Ld,Hm-960)Lc U6>f+Wh&&U6-s.F()+Zv*W0>(Z1-1)*(K8.Y7-Hl)*Xj){s=K8;if(Lb){W0=0;Qh.Wd s);}}X8 N>=20&&Hw==0 Y0!Vd||(Vd&Vg==0)J6;X8 Zs Y0 T8)updateCoalitions(s,Va)Zo Xo&&(Vd&4095)==0 Wp f=s.F(Lc f>Jg){peak=s;Jg=f;X8(Vd&Vg==0){Y3.save(peak);Jg=-Z9;}X8(Vd&511)==0 Jl=Jn Vd>>8)%N);rerank(s,u);rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,Zs);fillQ((u+1)%N,Zs)Ck Xo)Z1=Ui+initprice*extra*Xh Be,Ui-Vc/pEnd);Vk mu0>Be)Z1=Ui+mu0*Xh Be,Ui-1.2*Vc)Ck Lb Wp u=Vc/stopsoft;if(u>=Ui)Tm();Y2{if(Vd&&!W0)++Wl;if(Vd&&T8){control=V1 control*exp(.10*(CH*.18-Wl/32.0)),.04,4.0);Wl=0 Zo!Qh.U7&&(Vd Vy)==0)Qh.adjust(s);}Zv=Vi*.075*.25*control*pow(2.0/.075,u*u);}X8 adapt&&Vd&&T8 Wp rate=(Vw-Xe)/8192.0;Za decay=Zs&&Xo?fade:0.01;Za Tl=factor*(Zs?1.2:Ui)*(Xo?0.019:0.003)*pow(decay,Vc*(1+curve*(1-Vc))*cooldown)Xb changes=0;Vl Yb&h=hist[Ub]],v Pi;changes+=h!=v;h=v;}Za goal=N*(1-exp(-kept*Tl*8192/N))Vf Bs=changes/(goal+.02)Zo Hn){Bs*=K2.response;if(Vc>=startLag)Bs*=goalTune*drift.observe(s,tau,goal,changes,Tl,sens)Ck ema<0)ema=Bs;ema+=(Bs-ema)*rho;Za step=V1-K4*log(.025+live*ema+(1-live)*rate/(Tl+1e-6)),-.06,.06);adj=V1 adj+step,-1.8,Ui);Xe=Vw;}Up=Ui/(T0*pow(Tend/T0,Vc)*exp(adj));}Jv=recovery/Up;Uo m;Za Wj=-Pa(Zs&&Vd%GRate==0 Y0!heatBath(J5,Up,Z1,Lb?Zv:0,Wj))Zf}Vk Zs&&(Va.s>>60)<(Zr)mode Y0!((Va.s&7)?braid(J5,Yx,Cz):four(J5,Yx,Cz)))Zf}Vk Zs&&Jn Va.s>>60))<mode+fq Y0 Wq(Va.s>>48&15)<chance Y0!fan(J5,Up,Ly*Y6 10,W0),Wj))Zf}Vk!quick(J5))Zf}Vk!propose(J5,Zs)Ue d=Wf,1,Z1)Zo Lb Yb Tf=Qh.Uq(m)Vf Ws=H3;Z4 rescue=[&]Cj bump Y0 Xt||Xn<pivot)Zd;Za grant=Ws*(lose+Xn*Xn*ramp)Zo Xn>=Ti+.01&&d+grant<=bump&&Jn Va.s>>34)&15)<freq Y0 d+grant+radiusW*Jw<=bump)Zd;Z4 K5=[&]Yv{if(a<0||b>=N)Zd 0.;Zc Wg[b]Cb opt=Xh{K5(V2-1,Qk),K5(Vz,V2),K5(Qk-1,J2)});grant=gateW*grant+grantW*opt;X8 d+grant>bump&&Xm(Ut){Yn Hit{Zr Ud
;Zc when;Za Ws;};Ze Hit table[32768];Zr Ud=(Z2[V2]*509u+Z2[Qk])*509u+Z2[Vz];Ud=Ud*509u+Z2[Qk-1];Hit&e=table[(Ud*2654435761u)>>17]Zo e.Ud==Ud&&Vw-e.when<96&&Ws<e.Ws+.15/Up)Zd;Ux=Xn>=Ti?layers:C8(Lp(s,Qh,m,d+Ws,Ly,Ux)){++*track;++Vw Zo!W0)Yh}Y2 e={Ud,Zc(Vw),Ws};}}Zo d+Ws+Zv*Tf<=0){rescue(0);Zf}Z4 U8=Vh x){Zd d+Ws<=Zv*x;}Xb X0=Qh.Vv(s,m,Tf,U8)Zo X0==Zn::Vs||U8(X0)Y0!Xt&&Xn>=pivot Yb z0=Z2[V2],z1=Z2[Qk]Xb pay=Qh.U7?0:Qh.Xa[V2]*Qh.Y5(z0,V2+J2-Qk)+Qh.Xa[Qk]*Qh.Y5(z1,V2);rescue(Zv*(pay-Tf));}Zf X8!(Xt==2?fourPrec(Ut:Xt?K6(Ut:Xm(Ut)Y0!Xt&&Zc(Va.s>>50&15)<liftR&&lift(s,m,Qh,Ws,Ly,Va)){Vw++Zo!W0)Yh}Zf X8!Xt)turn(s,Qh,m,X0);Y2{Vn;Qh.Tg(s,m,X0);}}Y2{if(d<0&&d+(H3)<=0 Tw!Jb(Ut)Zf Vn;}Vw++Zo!W0&&(d>0||Lb||Z1!=Ui)&&Hl<=B)Yh}clearWave();Tm();Yh Qu=0;}Ze uint16_t Kd B0;X7 Vm=0;Yd buildNetEdges(Y0!Hm){Vm=0;Zd;}U2)memset(Kd[i],0,sizeof(uint16_t)*N)Yy r=0;r<Hm;++r){Zh X3*Qs=net.p[r];Yj+1<Hq)Kd[Qs[k]][Qs[W1]++;}Vm=Hm;}Lq Ke Yv{if(a<0||b<0||a>=N||b>=N||!Vm)Zd Be;Zd Y6 Ui,Za(Kd[L2)/Vm);}Yn Band{using U64=Zu;Yn Kn{U64 a,b;Kn operator&(Kn x)Ki{a&x.a,b&x.b};}Kn operator|(Kn x)Ki{a|x.a,b|x.b};}Yt mark(Bz){Pj|=Qa(k&63);}Yt del(Bz){Pj&=~(Qa(k&63))Wv Wu()Ki a?Xk(a):64+Xk(b)Wv pop(Y0 a Yb i=Xk(a);a&=a-1;Zd i Wv i=Xk(b)+64;b&=b-1;Zd i;}Yr has(Bz)Ki(Pj>>(k&63))&1 Wv Yo()Ki Bt(a)+Bt(b);}operator Yr()Ki a||b;}};Ze Kn Yw(Zc i){Zd{i<64?(Qa i)-1:Hi,i<=64?0ULL:(Qa(i-64))-1};}Ze V7 M=128,H=1<<16,W=1024,K=24;Yn Job{Zc at,to,early,late,Jd,Xe,U3,Z0;ll o,p;Kn V6,pref;C9 Line{Kn rem,due;Zc tm,Xe;Zr hash;Za Xl;C9 Ed{Za raw,f;Zr code;Zc src;Kc Kf;C9 Back{Kc father,Kf;}Xb Yx=244,degree=15,Jx=112,cap=6;Za W7=1.;Za fee=0.188,noise=.044,alpha0=.24,disp=.12;Zc cutbin[W*(K+8)]Vf margin=.11,bins=126;Za noise0[4096]Vf wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Z3={}Xb tries=5,land=2;Za breadth=1.04,capRange=.6,wide=1.4;Ht>select(B5 Yb n=Y6{N,126,Jx/2+Zt(Jx)}Lc Qc>=chance Yb Xv=Zt(N-n+1)Zo Zt(5)==0)Xv=Zt(2)?0:N-n;Ur(brk,N,1);Zd{Xv,Xv+n}Wv Yo=Y6 land,(n+10)/11)Vf Hc=Un,C3 Z3,Km Z3;Zc Kt Z3,C2[2]Xb Vb=N,Xx Qn i=1;i<N;i Jm a=Ph,b=Ub]Vf ev=Hv-Jo(We;C3[i]=(ev-grip*(res[a]+Ll[b]))/Hc+mix*(Vm?Ke(We:U9.strength(We);Kt[i-1]=i;}C3[0]=.5;Za g=1.e6;Zc Wu=Zt(N),Xs=Zt(N)Yy r=0;r<tries;r Jm i=1+Zt(H5),a=Ph Xb num=Y6 J9[a],14)Zo!num Xc u=X4[a][Zt(num)]Xb j=Kp Zo!j||abs(j-i)<n/6||abs(j-i)>capRange*N Ue b=C3[i]+C3[j]+(res[a]+Ll[u]-sv(a,u)*Z5+Jo(a,u))/Hc;if(b<g)Wu=i,Xs=j,g=b;}C2[0]=Wu;C2[1]=Xs;Za fuzz=wobble*(.5+Qc)Vf w=wide*Y6 N,Xh n,Zc(n*(1+Qc))))Yy i=1;i<N;++i Yb d=N;Xq<Yo;j++)d=Y6 d,abs(i-C2[j]))Vf z=(d*Yo-.42*n)/w;Za near=z;Km[i]=near+breadth*C3[i]-fuzz*Bo[X9 Vy];brk[i-1]=0;}Ka(Kt,Kt+n-1,Kt+H5,[&]Yv{Zd Km[a]<Km[b];});Yj<n-1;k Jm i=Kt[k];Vb=Y6 i,Vb);Xx=Xh i,Xx);brk[i-1]=1;}Vb=Ld,Vb-1);Xx=Y6 N,Xx+1)Zo Vb<n/6)Vb=C8(N-Xx<n/6)Xx=N;Zd{Vb,Xx}Wv Hd=0,tab[H]={},loc[H],own Z3,Jh[M],Uk;Zr Ud[M]Vf Xl[M][M],share[M],Ja[M],Wk,Hc;ll po[M],pp[M]Xb pi[M];Job Kf[M];Ed Cx[W*(K+8)];Line Xw[W],after[W];Back route[M][W];Band(){RNG gen(212733)Zi Z4&x:Ud)x=gen.Yq();}Za w Yv Zh{Zj e=Zm[L2;Zd(e&Xy*Wk-(e Q0}Yt prepare(B5,Zc l,Zc r,Yr T5){Hc=Un;Wk=Tu;Zc m=0;Ur(own,N,-1)Yy i=l;i<r;Yb j=Lv;Y4 j<r&&!brk[j-1])++j;Job&z=Kf[m++];z.at=i;z.to=j;i=j;}Uk=m;if(T5)Th(Kf,Kf+m);po[0]=pp[0]=pi[0]=0;Z7<m;i++H7&z=Kf[i]Xb a=z.at,b=z.to;Zc low=0,Jg=N;Wn Jl=Xu;own[u]=i;low=Xh low,Hp-k+a);Jg=Y6 Jg,Q2-k+a);}z.U3=b-a;z.early=T5?r-Jg-z.U3:low-l;z.late=T5?r-low-z.U3:Jg-l;z.o=W4;z.p=Qe Zo T5)Qg(z.o,z.p);z.Jd=Z2[T5?b-1:a];z.Xe=Z2[T5?a:b-1];po[Lv]=po[i]+z.o;pp[
Lv]=pp[i]+z.p;pi[Lv]=pi[i]+z.U3;Jh[i]=i;}sort(Jh,Jh+m,J4){Zd Kf[i].late<Kf[j].late;});Z7<m;i++)Kf[Jh[i]].Z0=i;Zc Uq=l?Z2[l-1]:N,Yq=r<N?Z2[r]:N;Kf[m].Xe=T5?Yq:Uq;Kf[m].Jd=T5?Uq:Yq;Z4 arc=[&]Yv{Zd T5?w(b,a):w(We;}Yy Uc<=m;a++Jl=Kf[a].Xe,b=a==m?0:a+1,v=Kf[b].Jd;Za z=arc(Kj;Ja[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(T5?Ll[u]-res[v]:res[u]-Ll[v]))+alpha0*(T5?Ll[u]:res[u]));}Z7<=m;i++){Job&d=Kf[i];d.pref={};d.V6={}Zo i<m)Y1=d.at;k<d.to;k Jm v=Xu Yy a:(T5?K0[v]:V0)T6 own[a]>=0&&own[a]!=i)d.V6.mark(own[a]);}Za Qf[K]Xb nn=0,ind[K]Xb k=i==m?0:Lv;Xq<=m;j++Wp Vv=arc(d.Xe,Kf[j].Jd)-Ja[j]+share[j?j-1:m]-share[i];Xl[W3=Vv/Hc;if(Vm&&j!=m&&j!=i&&j!=k Wp ns=T5?Ke(Kf[j].Jd,d.Xe):Ke(d.Xe,Kf[j].Jd)Zo ns>0.01)Vv+=0.12*Hc*ns;X8 j==m||j==i||j==k Ue z=Vv-disp*Hc*(.014*abs(pi[k]-pi[j])+.2*Y6 4,Xh{0,Kf[j].early-pi[k],pi[k]-Kf[j].late}))Lc nn==degree&&Qf[nn-1]>=z Xc t=Y6 nn,degree-1);Y4 t&&Qf[Pg<z)Qf[t]=Qf[Pg,ind[t]=ind[Pg,--t;Qf[t]=z;ind[t]=j;nn=Y6 nn+1,degree);}Xq<nn;j++)d.pref.mark(ind[j]);}}Yt scan(Zk,X5,Zc l,Zc r,Yr T5,Za Tk){prepare(s,Va,l,r,T5)Xb m=Uk;Line*x=Xw,*y=after;x[0]={Yw(m),Yw(m),0,m,0,0}Xb n=1,Zz=-1,ix=Ts Jg=1.e-12,low=-1.;Zc owner=0,id0=-1;Za ev=fee*Hc*(.4+1.2*Qc),eta=noise*Hc*1.7*Qc Vf inv=W7*Xj/Hc;ev/=Hc;eta/=Hc;Z7<4096;i++)noise0[i]=eta*Bo[X9 Vy];Yj<m&&n;k++Pn Zc num=0;Hd++Xb C4[256]={}Vf floor=low-margin;Kn suffix={~Yw(k+1).a&Yw(m).a,~Yw(k+1).b&Yw(m).b}B7<n;j++H7&t=x[j];Kn a=t.rem;Zc w=Jh[t.due.Wu()],expires=Kf[w].late,at=t.tm;if(expires<at Xc v=t.Xe;Kn heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Xb gaps=heads.Yo();Kn Ku=(heads|Kf[v].pref)&a;Zc Q9=heads.Wu(Lc Q9+1<m&&a.has(Q9+1))Ku.mark(Q9+1)Zo expires==at)Ku={},Ku.mark(w);Y4 Ku Yb i=Ku.pop();Z4&z=Kf[i]Zo z.early>at||z.late<at||(i!=w&&expires<at+z.U3)||(z.V6&a)Xc g=gaps+Zc(i&&a.has(i-1))+Zc(a.has(Lv))-Pa(g>cap)Zf ll C=C8(i!=Q9){Kn b=a&Yw(i);Y4 b Jl=b.Wu()Xb e;if(u<64){U64 Q5=(~b.a)&(Hi<<u)Zo Q5){e=Xk(Q5);b.a&=(Hi<<e)Lu{e=64;b.a=0;}}Y2{U64 Q5=(~b.b)&(Hi<<(u-64));e=64+Xk(Q5);b.b&=(Hi<<(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Za d=t.Xl+Xl[v][i]-C*inv;Kn tail=a;tail.del(i)Zo tail.a==suffix.a&&tail.b==suffix.b Wp Y7=d+Xl[i][W1 Zo Y7>Jg)Jg=Y7,Zz=k,owner=j,id0=i;}Zr h=t.hash^Ud[i]Xb b=(h+Ud[i]*13585u)H4;Za fit=d-ev*g+noise0[X9&4095]Zo fit<floor&&n>Yx/2&&h!=0 Xc e;if(tab[b]==Hd&&Cx[loc[b]].code==h&&Cx[loc[b]].Kf==i){e=loc[b]Zo d<=Cx[e].raw)Zf C4[cutbin[e]]--Lu tab[b]=Hd,loc[b]=e=num++Xb bin=84+Zc(V1(fit-low)*bins,-84.,171.));C4[bin]++;cutbin[e]=bin;Cx[e]={d,fit,h,j,(Kc)i};}}Zc cap=Yx,He=255;Y4 He>0&&cap>C4[He])cap-=C4[He--]Zo num>=Yx)low+=(He-84)/bins;Y2 low=Xh-2.5,low-.2);n Qn Uc<num&&n<Yx;a Jm b=cutbin[a]Zo b<He||(b==He&&--cap<0)Xc j=n++;Z4&c=Cx[a]Xb i=c.Kf;Z4&z=Kf[i];Z4&t=y[j];t=x[c.src];route[k][j]={(Kc)c.src,(Kc)i};t.Xl=c.raw;t.rem.del(i);t.due.del(z.Z0);t.tm+=z.U3;t.Xe=i;t.hash=c.code;}Qg(x,y)Ck Zz>=0 Yb ids[M];ids[Zz]=id0;ix=owner;Y1=Zz-1;k>=0;k--H7 z=route[k][ix];ids[k]=z.Kf;ix=z.father;}Z4 p=Z2;Zc a=T5?r-pi[Zz+1]:l;Yj<=Zz;k++H7&z=Kf[ids[T5?Zz-k:k]]Yy j=z.at;j<z.to;j++)p[a++]=Z2[j]Ck!X1(p))Zd;if(Uv>B)W7=Y6 32.,W7*1.35);Y2{W7=Xh 1.,W7*.91)Zo scoreF(p)>s.F()+1.e-12)s.Wd p),Yh}}}Yt apply(Zk,X5,Za Tk){Y4 Zw<Tk H7[l,r]=select(s,Va)Xb a=r-l;scan(s,Va,l,l+a,Zt(2),Tk);}}};Yd polish(Zk,Lr){Z8>firstSucc(N),lastPred(N);Yr Hf=Ko Y4 Hf&&Zw<Z0){Hf=Zq Zb Uc<N&&Zw<Z0;a++)Zb U3=1;U3<=4;U3++)Zb dir=0;dir<2;dir++)Zb d=1;d<N;d++){Uo m;Xt=C8(dir==0){V2=a;Qk=a+U3;Vz=Qk+d-1 Lu{Qk=a;Vz=a+U3-1;V2=a
-d;X8 V2<0||Vz>=N||Qk>Vz)Xg Qm Zo Wf,1)>Wh&&Jb(Ut){Vn;Hf=Ko}X8 Zw>=Z0)Xg U2 Yb fs=N,lp=-1;By:K0[Ub]])fs=Y6 fs,V4)Yy u:V6[Ub]])lp=Xh lp,Kp);firstSucc[i]=fs;lastPred[i]=lp;}Zb Uc+2<N&&Zw<Z0;++a Yb x=Z2[a],cMax=Y6{H5,hi[x],firstSucc[a]-1})Yy c=a+2;c<=cMax;++c Yb y=Z2[c]Zo lo[y]>a||lastPred[c]>=a)Zf Uo m{};Xt=1;V2=a;Qk=-1;Vz=c;deltaSwap(Ut Zo Wf,1)>Wh&&Td(Ut){Vn;Hf=Ko Xg}}}}Yh}Yd Qi(Zp&W8,Qy&Wi){Zp W9;W9.Wd Wi);Yr improves=W8.Y7>B?W9.Y7<W8.Y7:W9.Y7<=B&&W9.F()>W8.F()+Wh;if(improves&&X1(Wi)){W8=Lt(W9);Yp(W8);}Ci mergeChains(Zk,X5,Zc Vb,Zc Xx,Za Hg){Yn Chain{Z8>jobs,required;Zg<ll>Wa{0};}Ul[2];Z8>color(N,-1),Qf(N,0)Xb Xz=0;Ua run=1+Zt(6)Yy k=Vb;k<Xx;Yb Tk=Y6 Xx,k+1+Zt(run))Zi;k<Tk;++k C5=Xu;Chain&c=Ul[Xz];color[v]=Xz;c Qb.Kx;Qf[v]=Zc(c Qb Yk);c.Wa.Zl c.Wa.Hj+Jp);}Xz^=1;X8 Ty.Xp)Zd;Zb d=0;d<2;++d)By:Ul[d]Qb Yb Bu Qn Tx(color[u]==1-d)Bu=Xh Bu,Qf[u]);Ul[d].required.Zl Bu);}Ua n0=Ul[0]Qb Yk,n1=Ty Yk,To=2*(n1+1);Vj Xi=-1e100;B2>dp((n0+1)*To,Xi);Zg<Zr char>Qx(dp Yk,0);Ua Uq=Vp(Vb-1),after=Vp(Xx);Vj gainWeight=Qo+s.G);Z4 arc=Vh u,W2 gainWeight*sv(Kj Uu(Kj;};dp[0]=dp[1]=0;Z7<=n0;++i)Xq<=n1;++j Yb Wb=i*To+2*j,k=Vb+i+j;if(dp[Wb]==Xi&&dp[Wb+1]==Xi Xc prev0=i?Ul[0]Qb[i-1]:Uq,prev1=j?Ty[j-1]:Uq;ll Ch=L0+Yz[Vb]+Ul[0].Wa[i]+Ul[1].Wa[j]Yy d=0;d<2;++d Yb h=d?j:i,other=d?i:j;Zh Chain&c=Ul[d]Zo h==Zc(c Qb Yk)||c.required[h]>other Xc v=c Qb[h]Zo k<Uf||k>Vx Ue f0=dp[Wb]+arc(prev0,v),f1=dp[Wb+1]+arc(prev1,v)Xb dest=d?Wb+3:Wb+To;dp[Ls=Xh f0,f1)-Hg*Za(Ch*V3)/B;Qx[Ls=f1>f0;}}Zc i=n0,j=n1,off=i*To+2*j;Zc d=dp[off+1]+arc(Ty.Hj,after)>dp[off]+arc(Ul[0]Qb.Hj,after);Z8>p=Z2;Y1=Xx-1;k>=Vb;--k Yb Je=Qx[i*To+2*j+d];Ho=d?Ty[--j]:Ul[0]Qb[--i];d=Je;}Qi(s,p);Ci Hh(Zk,X5,Zc Yx,Zc maxRun,Za Hg,Lr){Yn Unit{Zc Bv,end,Bw,latest;ll Wa,Z1;};Zg<Unit>Uk;Z8>owner(N)V9 Yb b=Y6 N,a+1+Zt(maxRun));Unit u{a,b,0,N,W4,Qe}Yy h=a;h<b;++h C5=Z2[h];owner[v]=Uk Yk;u.Bw=Xh u.Bw,Uf-(h-a));u.latest=Y6 u.latest,Vx-(h-a));}Uk.Zl u);a=b;}Ua n=Uk Yk;Yx=Y6 Yx,n);Ua masks=1<<(Yx-1),Jx=2*Yx,Wt=masks*Jx;Vj Xi=-1e100;Z8>needed(n*Yx,0)Yy Xw=0;Xw<n;++Xw)Hx<Yx&&Xw+t<n;++t){Zh Unit&u=Uk[Xw+t]Yy h=u.Bv;h<u.end;++h)Zb p:V6[Z2[h]]Yb idx=owner[p]Zo idx>=Xw&&idx!=Xw+t)needed[Xw*Yx+t]|=1<<(idx-Xw);}}Vj Wk=Qo+s.G);B2>link(n*(4*Yx+1))Yy Uc<n;++a)Zb b=Ld,a-2*Yx);b<Y6 n,a+2*Yx+1);++b Yb x=Z2[Uk[a].end-1],y=Z2[Uk[b].Bv];link[a*(4*Yx+1)+2*Yx+b-a]=Wk*sv(x,y)Uu(x,y);}B2>dp(Wt,Xi),Yq(Wt);Zg<Zr Kc>back((n+1)*Wt);Z8>Yo(masks),advance(1<<Yx)Yy m=1;m<masks;++m)Yo[m]=Yo[m>>1]+(m&1)Yy m=1;m<(1<<Yx);++m)advance[m]=(m&1)?1+advance[m>>1]:0;dp[Yx-1]Qn Ji=0;Ji<n;++Ji Y0(Ji&7)B8)Zd;fill(Yq.Yl,Yq.Qj,Xi)Yy m=0;m<masks;++m Yb Xw=Ji-Yo[m]Zo Xw<0||Xw>=n Xc Jj=m<<Pa(n-Xw<Yx&&(Jj>>(n-Xw))Xc Wo=Uk[Xw].Bv;ll Ch=L0+Yz[Wo]Yy Q5=Jj;Q5;Q5&=Q5-1){Zh Z4&u=Uk[Xw+Vu(Q5)];Wo+=u.end-u.Bv;Ch+=u.Wa Wv Jz=((1<<Y6 Yx,n-Xw))-1)&~Jj Zi;Jz;Jz&=Jz-1 Yb t=Vu(Jz),b=Xw+t Zo(needed[Xw*Yx+t]&~Jj)||Wo<Uk[b].Bw||Wo>Uk[b].latest Xc combined=Jj|(1<<t),Jf=advance[combined],dest=(combined>>(Jf+1))*Jx+Yx+t-Jf;Za Zz=Xi;Zc Ja Qn z=0;z<Jx;++z Wp Km=dp[m*Jx+z]Zo Km==Xi Xc a=Xw+z-Yx;if(a>=0)Km+=link[a*(4*Yx+1)+2*Yx+b-a]Zo Km>Zz){Zz=Km;Ja=m*Jx+z;}X8 Zz==Xi)Zf Zz-=Hg*Za(Ch*Uk[b].Z1)/B;if(Zz>Yq[Ls){Yq[Ls=Zz;back[(Ji+1)*Wt+Ls=Ja;}}}dp.Qg(Yq)Wv z=max_element(dp.Yl,dp.Yl+Jx)-dp.Yl Zo dp[z]==Xi)Zd;Z8>p(N)Xb end=N;Zb Ji=n;Ji>0;--Ji Yb Xw=Ji-Yo[z/Jx],idx=Xw+z%Jx-Yx;Zh Z4&u=Uk[idx];end-=u.end-u.Bv;Bk(Lx+u.Bv,Lx+u.end,p.Yl+end);z=back[Ji*Wt+z];}Qi(s,p);Ci exactBudget(Zk Y0 N>18||Hl<=B)Zd;Ua Br=1<<N;Zg
<ll>Ch(Br,L0),Zz(Br,B+1);Zg<Zr char>Qx(Br);Z8>Bu(N,0);Wx)Zb p:V0)Bu[v]|=1<<p;Zz[0]Qn Vo=0;Vo<Br;++Vo Y0 Vo)Ch[Vo]=Ch[Vo&(Vo-1)]+O[Vu(Vo)]Zo Zz[Vo]>B Xc Wo=Qw(Vo)Yy Vb=(Br-1)^Vo;Vb;Vb&=Vb-1 C5=Vu(Vb)Zo(Bu[v]&~Vo)||Wo<Uf||Wo>Vx)Zf ll Y7=Zz[Vo]+Ch[Vo]*V3+Jp*POUT[v]Xb dest=Vo|(1<<v)Zo Y7<Zz[Ls){Zz[Ls=Y7;Qx[Ls=v;}}X8 Zz.Hj<=B){Z8>p(N)Xb Vo=Br-1;Y1=H5;k>=0;--k){Ho=Qx[Vo];Vo^=1<<Ho;}s.Wd p);Yh}}Jk smallSearch(Zk,Lr){Z8>Wi(N),Bu(N);Wx)Zb u:V0)Bu[v]|=1<<u;Zr visits=0;Yr stopped=Zq Z4 dfs=[&](Z4&&self,Bz,Zc Vo,ll Ch,ll Y7,Za g,Za e)->Yt{if((++visits&4095)B8)stopped=Ko if(stopped||Y7>B)Zd;if(k==N Wp f=logq(g)-Za(Y7)/B-0.002*e;if(f>U6){s.Wd Wi);Yh}Zd;}Wx T6!(Vo&(1<<v))&&Vx<k)Zd;Wx Y0(Vo&(1<<v))||(Bu[v]&~Vo)||Uf>k Xc Xe=k?Wi[Pf:-1;Wi[k]=v;self(self,k+1,Vo|(1<<v),Ch+Jp,Y7+V3*Ch+POUT[v]*Jp,g+sv(Pc,e+rv(Pc);}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;Ci exactWindowDP(Zk,Lr Y0 Zw>=Z0)Zd;Zg<Z8>>C(N+1);Zg<ll>forcedO(N+1,L0)Xb maxC=0;Yj<=Hq){Wx Y0 Vx<k)forcedO[k]+=Jp;Vk Uf<k&&Vx>=k)C[k].Kx;}maxC=Xh maxC,Wq C[k]Yk)Zo maxC>20)Zd;}Zg<Z8>>bitOf(N+1,Z8>(N,-1));Yj<=Hq)Zb Hu<Wq C[k]Yk;++b)Hs[C[k][b]]=b;Z4 solveLinear=[&]Cj Wk,Za Z1)->Z8>{Yn St{Zj Vo;X3 Xe;Za Km;Zc Qx;};Zg<Zg<pair<X3,X3>>>Hb(N+1);Zg<Zg<St>>lay(2);lay[0].Zl{0u,-1,Be,-1});V7 HSIZE=1<<20,MAX_ST=24000;Zg<Zu>hkey(HSIZE,Hi);Z8>hval(HSIZE,-1),Tp;Tp.reserve(16384);Yj<Hq Y0(k&7)B8)Zd{}Xb Bx=0,J0=-1;Z8>elig;Wx)if(Uf<=k&&Vx>=k){elig.Kx Zo Vx==k Y0 Hs[v]>=0)Bx|=1<<Hs[v];Y2 J0=v;}}Zc szK=Wq C[k]Yk,nextBit[22]Yy Hu<szK;++b)nextBit[b]=bitOf[W1[C[k][b]];Yn EI{Zc v,ob,nb;Zj preq;};Zg<EI>einf;By:elig){Yr blk=Zq Zj preq Qn u:V0 Y0 Q2<k Xc bu=Hs[u]Zo bu>=0)preq|=1u<<bu;Y2{blk=Ko Xg}X8!blk)einf.Zl{v,Hs[v],bitOf[W1[v],preq});}Z4&curL=lay[k&1];Z4&J1=lay[!(k&1)];J1.clear()Yy Wo:Tp){hkey[Wo]=Hi;hval[Wo]=-1;}Tp.clear()Yy si=0;si<Wq curL Yk;++si){Zh St&st=curL[si];Zj missM=Kw Bx&~st.Vo;Zc nMiss=Qw(missM)+(J0>=0?1:0)Zo nMiss>1)Zf ll Ch=forcedO[k];Zj mm=st.Vo,proj=0;Y4 mm Yb b=Vu(mm);mm&=mm-1;Ch+=O[C[k][b]]Xb nb=nextBit[b]Zo nb>=0)proj|=1u<<nb;}for(Zh Z4&ei:einf C5=ei.v;if(ei.ob>=0&&((st.Vo>>ei.ob)&1u)Tw nMiss==1 Y0 J0>=0 Y0 v!=J0)Zf}Vk ei.ob<0||!((missM>>ei.ob)&1u))Zf X8(ei.preq&~st.Vo)!=0)Zf Zj nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Vf lk=st.Xe>=0?(Wk*sv(st.Pc Uu(st.Pc):Be;Za nv=st.Km+lk-Z1*Za(Ch*V3+Jp*POUT[v])*Xj;Zu Ud=((Zu)nm<<10)|(Zu)(v+1)Xb h=Jn Ud*0x9e3779b97f4a7c15ULL)>>(64-20));Y4 hkey[h]!=Hi&&hkey[h]!=Ud)h=(h+1)&(HSIZE-1)Zo hkey[h]==Hi){hkey[h]=Ud;hval[h]=Wq J1 Yk;Tp.Zl h);J1.Zl{nm,(X3)v,nv,si})Lu{Zc ix=hval[h]Zo nv>J1[ix].Km){J1[ix].Km=nv;J1[ix].Qx=si;}}}X8 J1.Xp)Zd{}Zo J1 Yk>MAX_ST){Ka(J1.Yl,J1.Yl+MAX_ST,J1.Qj,[](Zh St&a,Zh St&b){Zd a.Km>b.Km;});J1.U4(MAX_ST);}Hb[W1.reserve(J1 Yk)Zi Z4&v:J1)Hb[W1.emplace_back(v.Xe,v.Qx);}Z4&fin=lay[N&1]Zo fin.Xp)Zd{}Xb bi Qn i=1;i<Wq fin Yk;++i)if(fin[i].Km>fin[bi].Km)bi=i;Z8>ord(N)Xb ci=bi;Y1=N;k>=1;--k){ord[Pf=Hb[k][ci].Wu;ci=Hb[k][ci].Xs;}Zd ord;}Vf Z1=Ui;Zb it=0;it<5&&Zw<Z0;++it Wp Wk=Qo+(U0?s.G:K8.G));Z4 p=solveLinear(Wk,Z1)Zo p.Xp)Xg ll c=Uv Vf prevBest=U6;Qi(s,p)Zo c>B)Z1=Y6 1e6,Z1*2.5+0.5);Vk Z1>Ui)Z1=Xh Ui,0.5*(Ui+Z1));Vk it>=1&&fabs(U6-prevBest)<Wh)Xg}}Zc main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Vj TL=atof(envs("ROUTE_TL","4.75"));RNG Va(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);readAll();N Pb;L0=Xr;B=Xr;Qv.U4(N);O.U4(N);L7.U4(N);POUT.U4(N);Bd=0;Vl){Qv[i]=readReal();O[i]=Xr;L7[i]=Xr;POUT[i]=Xr;Bd+=Qv[i];Cv+=
L7[i]*L0+O[i]*POUT[i];}SR.assign(Zx)N*N,0)Pt]=Y6 B1,100000u)Pt]|=Y6 B1,1000u)<<17;Zc M Pb;K0.Wy,{});V6.Wy,{})Yy e=0;e<M;e++Jl Pb-1,v Pb-1;K0[u].Kx;V0.Zl u);}lo.U4(N);hi.U4(N);Vl){lo[i]Pb-1;hi[i]Pb-1;}U=Bd+100.0*(H5);Xj=Ui/Cj)B;C7;Vl)Cc}Vf maxRowS Qn Uc<N;a++Wp m Qn Hu<N;b++)m=Xh m,sv(We);maxRowS+=m;}Tc=Xh Ui,Bd+0.7*maxRowS);toll=.15;slotPrices();K7(Ui/Tc);Uy;Cn>Q7;Z8>edf=Kv[](Zc,W2 Vr(v);}Lc edf.Xp||!X1(edf)){V5 none(N,0);edf.clear();edfFrom(none,0,&edf);}Pd"edf",edf}Lc N>1)Pd"sidney",Q6(sidneyOrder(Y6 TL*0.14,Zw+0.55)))}Lc N>1)Pd"nn",Kv[](Zc Xe,W2 Xe<0?1e-9*Vr(v):wEdge(Pc;})})Vf Qt=C8(N>1&&N<=600)Pd"cc",Q6(cycleCoverPath(Qt))}Lc N>10)jointSeeds(Q7,Va,TL*0.13);Zp Jq;Yr have=Zq Za bestSeedF=-Z9;ll Wc=numeric_limits<ll>::Xh)Zi Z4&[name,p]:Q7 Y0!X1(p))Zf ll c=Uv Vf f=scoreF(p);Yr better=!have||(c<=B&&(Wc>B||f>bestSeedF))||(c>B&&Wc>B&&c<Wc)Zo better){Jq.Wd p);have=Ko bestSeedF=f;Wc=c;}X8!have Y0!X1(edf))Zd 1;Jq.Wd edf);}Yp(Jq);Yr exact=N<=10&&smallSearch(Jq,TL*0.8)Zo N>=2&&!exact){exactBudget(Jq);exactWindowDP(Jq,Y6 TL*0.25,Zw+0.45)Lc Jq.Y7>B){Hh(Jq,Va,7,1,1e10,TL*0.2)Yy Js=0;Js<8&&Jq.Y7>B&&Zw<TL*0.18;++Js)mergeChains(Jq,Va,0,N,1e6)Yy restart=0;Jq.Y7>B&&Zw<TL*0.96;++restart){Zp Tq=Jq;if(restart%3==1){Zh Z4&p=Q7[Zt(Q7 Yk)].Xs;if(X1(p))Tq.Wd p);}budgetPhase(Tq,Va,Y6 TL*0.96,Zw+TL*0.065)Lc Tq.Y7<Jq.Y7)Jq=Lt(Tq)Zo Jq.Y7>B)Hh(Jq,Va,7,1+Zt(5),1e10,TL*0.96);}}Yp(Jq);{Zc mobility=0;U2)mobility+=hi[i]-lo[i]Vf cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;anneal(Jq,Va,TL*(N<50?.962:cutoff),.7);Jq=U0?Jq:K8;if(N>=50&&!U0 Wp tm=Zw Zo Hm)Co.945,tm+TL*0.05));buildNetEdges()Vf preBF=U6;Ze Band w;w.apply(Jq,Va,TL*.98)Zo Hm&&U6>preBF+Wh&&Zw<TL*.990){Jq=K8;Co.992,Zw+TL*0.015),Ld,Hm-960));}}}Zp s=U0?Jq:K8;polish(s,TL*0.994)Zo!U0&&Zw<TL){s=K8;polish(s,TL);}}Qy&T4=U0?Jq.p:K8.p;string buf Qd){buf+=to_string(T4[Bf?H5-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;}
