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
#define Zo elapsed()
#define Zp State
#define Zq (size_t
#define Zr ;if(
#define Zs false;
#define Zt shortlist
#define Zu rng.range
#define Zv uint64_t
#define Zw size_t
#define Zx pressure
#define Zy price
#define Zz deadline
#define Z0 unsigned
#define Z1 best
#define Z2 range
#define Z3 auto
#define Z4 s.p
#define Z5 v=0;v<N;
#define Z6 Ze inline
#define Z7 Zg<Zc
#define Z8 numeric_limits<Za>::infinity()
#define Z9 Zb i=0;i
#define Ya ){Zc
#define Yb Zd Zs
#define Yc Ze void
#define Yd Zb u=0;u<N;u++)
#define Ye Zb u=0;u<N;u++
#define Yf Zk,Zh Move&m
#define Yg s.pos
#define Yh s.invQG
#define Yi .size()
#define Yj [505]
#define Yk begin()
#define Yl offerBest(s);
#define Ym Zb k=0;k
#define Yn s.PO
#define Yo Zb u=0;u<N;
#define Yp Zd true;
#define Yq struct
#define Yr void
#define Ys bool
#define Yt Zh Zk
#define Yu s.PP
#define Yv offerBest
#define Yw width
#define Yx ;Zb
#define Yy min(
#define Yz else if(
#define Y0 count
#define Y1 precedenceBlock(s
#define Y2 (Zc a,Zc b)
#define Y3 next
#define Y4 ){if(
#define Y5 prefix
#define Y6 while(IN[IP]>='0'&&IN[IP]<=
#define Y7 while(
#define Y8 cost
#define Y9 ;Zc
#define Xa sizeof(Zc)
#define Xb weight
#define Xc distance
#define Xd empty()
#define Xe right
#define Xf break;
#define Xg Ya a=m.a,b=m.b,c
#define Xh max(
#define Xi INV_B
#define Xj recent
#define Xk impossible
#define Xl 524287)
#define Xm __builtin_ctzll
#define Xn value
#define Xo diff
#define Xp fraction
#define Xq mainPass
#define Xr Zb j=0;j
#define Xs __builtin_ctz
#define Xt readInt()
#define Xu )Zf Zc
#define Xv second
#define Xw m.type
#define Xx [&](Zc
#define Xy start
#define Xz front
#define X0 last
#define X1 left
#define X2 Z4[k]
#define X3 validOrder
#define X4 side
#define X5 int16_t
#define X6 preferred
#define X7 forbidden
#define X8 RNG&rng
#define X9 Zh Za
#define Va rng.Y3()
#define Vb rng
#define Vc total
#define Vd iters
#define Ve Ze Za
#define Vf 131071)
#define Vg }if(
#define Vh scale
#define Vi ;Za
#define Vj Ze Zc
#define Vk else
#define Vl delta
#define Vm netEdgeTotal
#define Vn hi[v]
#define Vo &65535
#define Vp applyMove(s,m)
#define Vq mask
#define Vr >>17)
#define Vs smithRatio
#define Vt before
#define Vu lo[v]
#define Vv PIN[v]
#define Vw Zb Z5
#define Vx Yg[v]
#define Vy pred[v]
#define Vz 1.0/Xh 1.0,Qsum+
#define V0 fullCost(p)
#define V1 1.0
#define V2 slope
#define V3 Zh Zc
#define V4 Zg<char>
#define V5 -0.002*rv
#define V6 pred
#define V7 coalFwd
#define V8 Zb k
#define V9 constexpr Zc
#define Ua m.c
#define Ub x=Z4[a],y=Z4
#define Uc m.a
#define Ud BEST.p.Xd
#define Ue Z9<N;i++
#define Uf Yx a=0;a<N;
#define Ug Move
#define Uh )Zf Za
#define Ui a=0;a
#define Uj deltaF(s,m
#define Uk (IN[IP++]-'0')
#define Ul frac
#define Um clamp(
#define Un considerRoute(s,p)
#define Uo dGi;s.Ei+=m.dEi;s.syncGE(
#define Up coalBwd
#define Uq units
#define Ur chain
#define Us Za Zy,Za Zx
#define Ut Yn[b]-Yn[a]
#define Uu .001+38*Yy.01,Yh)
#define Uv s.at
#define Uw Z4[i
#define Ux prepareIncoming()
#define Uy Yu[b]-Yu[a]
#define Uz accepted
#define U0 makeCandidates()
#define U1 r.Z2
#define U2 IN[IP]==
#define U3 v:succ[u]
#define U4 Z9<N;++i
#define U5 Vw v++)if(rem[v]
#define U6 resize
#define U7 bits
#define U8 BEST_F
#define U9 invT
#define Wa freeAll
#define Wb multiplier
#define Wc reject
#define Wd memory0
#define We tokens
#define Wf offset
#define Wg fill_n
#define Wh bestSeedCost
#define Wi u][v]
#define Wj 1e-12
#define Wk order
#define Wl key
#define Wm carry
#define Wn feasibleSamples
#define Wo Z6 Ys
#define Wp (Zc)
#define Wq V8=a;k<b;k++
#define Wr deltaBlock(s,m)
#define Ws Vv+O[v]*POUT[v]
#define Wt len
#define Wu ;}Zc
#define Wv pos
#define Ww depth
#define Wx BADN
#define Wy cells
#define Wz first
#define W0 size
#define W1 init(
#define W2 >>32)
#define W3 assign(N
#define W4 Zn::Xc
#define W5 k+1]
#define W6 s,m)
#define W7 Zc v){Zd
#define W8 Y8+=m.dC;s.Gi+=m.Uo)
#define W9 cur
#define Qa rebuild
#define Qb prevDepth
#define Qc costPrice
#define Qd incumbent
#define Qe candidate
#define Qf 1ULL<<
#define Qg .jobs
#define Qh ){Za
#define Qi Vb.uni()
#define Qj ;Ym<N;k++
#define Qk rank
#define Ql row
#define Qm swap
#define Qn prev
#define Qo hi[u]
#define Qp end()
#define Qq a,b)
#define Qr memcpy
#define Qs coverBound
#define Qt win
#define Qu val
#define Qw parent
#define Qx __builtin_popcount
#define Qy Ya u
#define Qz Zh Z7>
#define Q0 ;memmove(p
#define Q1 =0;Zb
#define Q2 cutoff=Xh 0.,ans.Wl-noise)-center
#define Q3 solveLinear(V2,Zy)Zr p.Xd)Xf ll c
#define Q4 repairToward
#define Q5 seeds
#define Q6 alpha
#define Q7 prior
#define Q8 feasibleMove
#define Q9 from
#define Ja shift
#define Jb dueOrder
#define Jc layer
#define Jd selected
#define Je m.dGi
#define Jf Zc((
#define Jg m.dEi
#define Jh m.b
#define Ji Xj.Y0
#define Jj Yx Z5++v
#define Jk u,v)
#define Jl need[v]
#define Jm solveLinear=[&](Za V2,Za Zy)->Z7
#define Jn >>19)
#define Jo alternatives(s);U0;initQ(Zt);Ux
#define Jp pass
#define Jq edgeScale
#define Jr coin
#define Js span
#define Jt available
#define Ju mustFresh
#define Jv nxtL
#define Jw Ya v
#define Jx m.dC
#define Jy Z4.data()
#define Jz s,Vb,m
#define J0 Zo>=Zz)Zd
#define J1 refreshValues(s);refreshBad(s)
#define J2 v=0;Y6'9')v=v*10
#define J3 x=Z4[p1],y=Z4[p2
#define J4 Yf Xg=m.j,d=Ua+1
#define J5 bestV
#define J6 PREFN
#define J7 nth_element
#define J8 short
#define J9 netEdgeFreq
#define Ka netStrength
#define Kb job
#define Kc Ze Z7
#define Kd Ze Ys
#define Ke Vw++v
#define Kf Zh{Zd
#define Kg lo[u]
#define Kh r.Y3()
#define Ki Zi Zw i=0;i
#define Kj ;Zh Zj M=0x1FFFFu;Je=Jf n1&M)
#define Kk 56&15)<activeP&&na)u=active[(
#define Kl .001
#define Km BEST
#define Kn Mask
#define Ko p[k]
#define Kp O[v]
#define Kq Yg[u]
#define Kr y==x||y==x+1)Yb
#define Ks Y2{Zd(a<0||b<0)
#define Kt changed
#define Ku .000002
#define Kv ranking
#define Kw choices
#define Kx scheduleBy(
#define Ky (Zj)
#define Kz Zm v)
#define K0 Zk,Zn&w
#define K1 Xj.Y3[u][
#define K2 Zy=Yy 1e6,Zy*2.5+0.5);Yz Zy
#define K3 succ
#define K4 flow
#define K5 remCount
#define K6 lambda
#define K7 precedenceSwap
#define K8 edgePrices
#define K9 credit
#define Ha gain
#define Hb trace
#define Hc high
#define Hd unit
#define He generation
#define Hf minbin
#define Hg improved
#define Hh costWeight
#define Hi frontierSearch
#define Hj true;
#define Hk Za Zz
#define Hl ~0ULL
#define Hm (Za)
#define Hn back()
#define Ho N-1
#define Hp template<class
#define Hq s.Y8
#define Hr net.n
#define Hs Xq&&Zt
#define Ht Qt.Vc
#define Hu N;++k
#define Hv crossed[u]
#define Hw bitOf[k]
#define Hx pair<Zc,Zc
#define Hy b=0;b
#define Hz temp+(b-a)
#define H0 Ya p1=Uc,p2=Ua
#define H1 Ug m Zr!propose(Jz)Uh d=Uj
#define H2 ;Jg=Jf n1 Vr+(n2 Vr+(n3 Vr
#define H3 G=Hm Gi*0.001;E=Hm Ei*0.001
#define H4 Jg+=Jf t Vr+(z Vr)-Jf l Vr
#define H5 Wm>=0?Wm:coins[Va&4095]/U9
#define H6 )if(
#define H7 (branch?Xv:Z1)
#define H8 Zh Yf Xg=Ua,lenA=b-a,lenB
#define H9 seen
#define La ==0
#define Lb >>16
#define Lc ){Z3
#define Ld ]Zr v<0)Yb
#define Le Yt,RNG&r,Ug&m
#define Lf ;Zj e=Zl[x][y]
#define Lg Un Zr c>B)K2>V1)Zy=Xh V1
#define Lh ctx
#define Li ANC_W
#define Lj indeg
#define Lk place
#define Ll fresh
#define Lm merit
#define Ln extension
#define Lo chainStep
#define Lp )Zr
#define Lq Z6 Za
#define Lr Yb Zc
#define Ls dest]
#define Lt Zg<Za
#define Lu std::move
#define Lv refresh(s
#define Lw Z4.Yk
#define Lx Zy,Zx
#define Ly tableQ[u]
#define Lz [i])
#define L1 i][j]
#define L2 Xx i,Zc j
#define L3 -Jf o1 Vr+(o2 Vr+(o3 Vr
#define L4 Zr t>Zz)Xf Za Ul=(t-Xy)
#define L5 w=Xh 0,Xh LOK[j]-sh,HIK
#define L6 PIN
#define L7 ANC_BS
#define L8 DESC_BS
#define L9 placed
#define Ta listSchedule
#define Tb QG_EST
#define Tc feasibleSwap
#define Td gammaX
#define Te old
#define Tf update
#define Tg reverse
#define Th origin
#define Ti retried
#define Tj stop
#define Tk target
#define Tl soft
#define Tm closeWindows
#define Tn stride
#define To touched
#define Tp attempt
#define Tq Xh 0
#define Tr logq(G
#define Ts 0;Za
#define Tt ;}Vk
#define Tu Ua+1
#define Tv tax[Wi
#define Tw Zc(L6 Lz,X5(lo Lz,X5(hi Lz
#define Tx Jh-Uc,y=Tu-Jh,t Yj Zr x
#define Ty .002*rv
#define Tz minv[j]
#define T1 )Zf if(
#define T2 invQ[v]
#define T3 Uc=a;Jh
#define T4 Ur[1]Qg
#define T5 w[Zq)a*n+nxt
#define T6 Ya L5[j]+sh));mx=Xh mx
#define T7 V3 W0=1<<N;Zg<ll>Lh(W0
#define T8 0.0
#define T9 rev
#define Ba bid
#define Bb gap
#define Bc -Yn
#define Bd i+1
#define Be &&Zo<Zz
#define Bf (1<<v)
#define Bg W9,Yy TL*
Yq RNG{Zv s;explicit RNG(Zv x):s(x?x:88172645463325252ULL){}Zv Y3(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Za uni(){Zd(Y3()>>11)*(V1/9007199254740992.0)Wu Z2(Zc n){Zd Wp(((Y3()W2*(Zv)Ky n)W2;}};Ze Zh char*envs(Zh char*k,Zh char*d){Zh char*v=getenv(k);Zd v?v:d;}Ze V4 IN;Ze Zw IP=0;Yc readAll(){IN.U6(1<<22);Zw Wt=0 Zi;;Y4 Wt==IN Yi)IN.U6(IN Yi*2);Zw r=fread(IN.data()+Wt,1,IN Yi-Wt,stdin)Zr r==0)Xf Wt+=r;}IN.U6(Wt);IN.Zm 0);}Yc skipWs(){Y7 IN[IP]&&(U2' '||U2'\n'||U2'\r'||U2'\t'||U2'\v'||U2'\f'))IP++;}Ze ll Xt{skipWs();ll J2+Uk;Zd v;}Ze Zj readMilli(){skipWs();Zj J2+Ky Uk;v*=1000;if(U2'.'){IP++;Zj Vh=100;Y6'9'){v+=Vh*Ky Uk;Vh/=10;}}Zd v;}Ve readReal(){skipWs()Vi J2+Uk Zr U2'.'){IP++Vi f=0.1;Y6'9'){v+=Uk*f;f*=0.1;}}Zd v;}Vj N;Ze ll L0,B;Ze Lt>Qv;Ze Zg<ll>O,L6,POUT;Ze Zg<Zj>SR;Ze Zg<Z7>>K3,V6;Kc>lo,hi;Ve Qsum,U;Z6 Zj sr Ks?0u:SR[Zq)a*N+b];}Lq sv Ks?T8:Hm(SR[Zq)a*N+b]&0x1FFFFu)*0.001;}Lq rv Ks?T8:Hm(SR[Zq)a*N+b]Vr*0.001;}Lq logq(Za G){Zd U==0?T8:log(Xh Qsum+G,Wj));}Ve Xi=V1;Ve SOFTB=T8;Lq dlogqFast(Za G,Za invQG,Za dG Y4 U==0)Zd T8;if(invQG>V1||Qsum+G+dG<V1)Zd Tr+dG)-Tr)Vi x=dG*invQG;if(x>=0.05||x<=-0.05)Zd Tr+dG)-Tr);Zd x*(V1-x*(0.5-x*(V1/3.0-x*0.25)));}Lq fastAccept(Za z Qh zc=z>-20.0?z:-20.0;zc=zc<T8?zc:T8;int32_t U7=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Qr(&r,&U7,sizeof r)Vi v=z>-20.0?Hm r:T8;Zd z>=T8?V1:v;}Kd mirrored;Ze ll anchorCost;Ze ll fullCost(Qz&p){ll Lh=0,c=anchorCost;Zb a:p){c+=L6[a]*Lh;Lh+=O[a];}Zd c;}Yc fullGEi(Qz&p,ll&Gi,ll&Ei){Gi=Ei=0;Ym+1<N;k++){Zj v=SR[Zq)Ko*N+p[W5];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Yc fullGE(Qz&p,Za&G,Za&E){ll Gi,Ei;fullGEi(p,Gi,Ei);H3;}Ve scoreF(Qz&p Qh G,E;fullGE(p,G,E);Zd Tr)-Hm V0/Hm B-0.002*E;}Kd X3(Qz&p Y4(Zc)p Yi!=N)Yb Z7>Wv(N,-1)Qj Y4 Ko<0||Ko>=N||Wv[Ko]!=-1)Yb Wv[Ko]=k;}Yd{if(Wv[u]<Kg||Wv[u]>Qo)Yb Zb U3)if(Wv[u]>=Wv[v])Yb}Yp}Yq Data{Zc o,p;X5 e,l;};Ze Data data0 Yj;Kc>topo;Vj Li=0;Ze Zg<Zv>L7,L8;Wo isAnc Y2{Zd(L7[Zq)a*Li+(b>>6)]>>(b&63))&1ULL;}Wo hasInter Y2{Zh Zv*da=&L8[Zq)a*Li],*ab=&L7[Zq)b*Li]Yx w=0;w<Li;++w)if(da[w]&ab[w])Yp Yb}Wo canBeAdj Y2{Zd a!=b&&!isAnc(Qq&&Xh lo[a]+1,lo[b])<=Yy hi[a]+1,hi[b])&&!hasInter(Qq;}Yc propagateWindows(){Z7>Lj(N,0);Yd Zb U3)Lj[v]++;topo.clear();Z7>st;Yd if(!Lj[u])st.Zm u);Y7!st.Xd Qy=st.Hn;st.pop_back();topo.Zm u)Yx U3 H6--Lj[v]La)st.Kz Wu W=(N+63)/64;Li=W;Zg<Zv>desc(Zq)N*W,0),anc(Zq)N*W,0)Yx i=Ho;i>=0;i--Qy=topo[i]Yx U3){desc[Zq)u*W+v/64]|=Qf(v%64)Yx w=0;w<W;w++)desc[Zq)u*W+w]|=desc[Zq)v*W+w];}}Ue Jw=topo[i]Yx u:Vy){anc[Zq)v*W+u/64]|=Qf(u%64)Yx w=0;w<W;w++)anc[Zq)v*W+w]|=anc[Zq)u*W+w];}}L7=anc;L8=desc;Z3 members=[&](Zh Zg<Zv>&bs,Zc u){Z7>out;Zb w=0;w<W;w++){Zv x=bs[Zq)u*W+w];Y7 x Ya b=Xm(x);out.Zm w*64+b);x&=x-1;}}Zd out;}Yx round=0;round<4;round++){Ys Kt=Zs Zb i=Ho;i>=0;i--Qy=topo[i];Z7>d=members(desc,u)Zr d.Xd)Zf Z7>hs;Zb v:d)hs.Zm Vn);sort(hs.Yk,hs.Qp)Y9 Z1=Qo Zi Zw k=0;k<hs Yi;k++)Z1=Yy Z1,hs[k]-Wp(k+1)Lp Z1<Qo){Qo=Z1;Kt=Hj}}Ue Jw=topo[i];Z7>a=members(anc,v)Zr a.Xd)Zf Z7>ls;Zb u:a)ls.Zm Kg);sort(ls.rbegin(),ls.rend())Y9 Z1=Vu Zi Zw k=0;k<ls Yi;k++)Z1=Xh Z1,ls[k]+Wp(k+1)Lp Z1>Vu){Vu=Z1;Kt=Hj}Vg!Kt)Xf}}Kd edfFrom(Zh V4&L9,Zc Xy,Z7>*out=nullptr){Z7>Lj(N,0);Yd if(!L9[u])Zb U3)Lj[v]++;Zg<Z7>>bucket(N+1);priority_queue<Hx>,Zg<Hx>>,greater<Hx>>>ready;Z3 release=Xx v,Zc k Y4 Vu<=k)ready.push({Vn,v});Vk bucket[Vu].Kz;};Yd if(!L9[u]&&Lj[u]La)release(u,Xy)Yx k=Xy;k<N;k++){Zb v:bucket[k])ready.push({Vn,v});bucket[k].clear(Lp ready.Xd)Yb Z3[h,v]=ready.top();ready.pop(Lp h
<k)Yb if(out)out->Kz Yx w:K3[v]H6--Lj[w]La)release(w,k+1);}Yp}Hp Priority,class OnPick>Kc>Ta(Priority priority,OnPick onPick){Z7>incoming(N),due(N),Wk;V4 L9(N)Jj){incoming[v]=Vy Yi;++due[Vn];}Ym<Hu Ya Y0=0,cut=k Zi;cut<N;++cut){Y0+=due[cut]Zr Y0>=cut-k+1)Xf}Zc Z1=-1,X0=k?Wk.Hn:-1;Za Xn=-Z8 Jj Y4 L9[v]||incoming[v]||Vu>k||Vn>cut||Vn<k Uh x=priority(X0,v)Zr x>Xn){Z1=v;Xn=x;}Vg Z1<0)Zd{};Wk.Zm Z1);L9[Z1]=1;--due[hi[Z1]]Yx v:K3[Z1])--incoming[v];onPick(Z1);}Zd Wk;}Kc>Kx Zh function<Za(Zc,Zc)>&priority){Zd Ta(priority,[]Wp{});}Kc>Q4(Qz&desired){Z7>Qk(N)Qj)Qk[desired[k]]=k;Zd Kx Xx,W7-Hm Qk[v];});}Ve Tb=V1;Lq wEdge Y2{Zd sv(Qq-0.002*Tb*rv(Qq;}Ve Vs(W7 Kp==0?1e18:Hm Vv/Hm Kp;}Yq Dinic{Yq E{Zc to;Za cap;Zc T9;};Zg<Zg<E>>g;Z7>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Yr add(Zc a,Zc b,Za c){g[a].Zm{b,c,Wp g[b]Yi});g[b].Zm{a,0,Wp g[a]Yi-1});}Ys bfs(Zc s,Zc t){fill(lvl.Yk,lvl.Qp,-1);lvl[s]=0;Z7>q{s}Ki<q Yi;i++)for(Z3&e:g[q[i]]H6 e.cap>Wj&&lvl[e.to]<0){lvl[e.to]=lvl[q[i]]+1;q.Zm e.to);}Zd lvl[t]>=0;}Za dfs(Zc v,Zc t,Za f Y4 v==t)Zd f;Zb&i=it[v];i<Wp g[v]Yi;i++){E&e=g[v][i]Zr e.cap>Wj&&lvl[e.to]==lvl[v]+1 Qh d=dfs(e.to,t,Yy f,e.cap)Lp d>Wj){e.cap-=d;g[e.to][e.T9].cap+=d;Zd d;}}}Zd 0;}Za K4(Zc s,Zc t Qh f=0;Y7 bfs(s,t)){fill(it.Yk,it.Qp,0);Y7 Za d=dfs(s,t,1e300))f+=d;}Zd f;}V4 sourceSide(Zc s){V4 H9(g Yi,0);Z7>q{s};H9[s]=1 Ki<q Yi;i++)for(Z3&e:g[q[i]]H6 e.cap>Wj&&!H9[e.to]){H9[e.to]=1;q.Zm e.to);}Zd H9;}};Kc>smithWithin(Zh V4&inSet){Z7>X1(N,0)Yx Z5 v++H6 inSet[v])Zb u:Vy)if(inSet[u])X1[v]++;priority_queue<pair<Za,Zc>>pq;Vw v++H6 inSet[v]&&!X1[v])pq.push({Vs(v),-v});Z7>out;Y7!pq.Xd Jw=-pq.top().Xv;pq.pop();out.Kz Yx w:K3[v]H6 inSet[w]&&--X1[w]La)pq.push({Vs(w),-w});}Zd out;}Kc>sidneyOrder(Hk){V4 rem(N,1)Y9 K5=N;Z7>out;Y7 K5>0 Be){Z7>avail;U5){Ys ok=Hj Zb u:Vy)if(rem[u]){ok=Zs Xf}if(ok)avail.Kz Wu zero=-1;Zb v:avail)if(Kp==0){zero=v;Xf}if(zero>=0){out.Zm zero);rem[zero]=0;K5--;Zf}Zc J5=avail[0]Yx v:avail)if(Vs(v)>Vs(J5))J5=v;V4 A(N,0);A[J5]=1;Za K6=Vs(J5),Vh=1;U5)Vh+=Vv+K6*Kp Yx iter=0;iter<40;iter++Ya s=N,t=N+1;Dinic d(N+2)Vi Wv=0;U5 Qh w=Vv-K6*Kp Zr w>0){d.add(s,v,w);Wv+=w;}Yz w<0)d.add(v,t,-w)Yx u:Vy)if(rem[u])d.add(v,u,1e300);}Za f=d.K4(s,t)Zr Wv-f<=1e-9*Vh)Xf V4 X4=d.sourceSide(s),C(N,0)Vi sp=0,so=0;Zc cnt=0;U5&&X4[v]){C[v]=1;sp+=Vv;so+=Kp;cnt++;Vg!cnt||so<=0)Xf Za nl=sp/so;if(nl<=K6*(1+Wj))Xf K6=nl;A=C;}Z7>part=smithWithin(A)Yx v:part){out.Kz;rem[v]=0;K5--;}Vg K5>0)Zb v:smithWithin(rem))out.Kz;Zd out;}Yc jointSeeds(Zg<pair<string,Z7>>>&Q5,X8,Hk){Zg<ll>extra(N*N),initial(N);Yo++u)Ke){ll inversion=Xh 0LL,Kp*L6[u]-O[u]*Vv);extra[u*N+v]=inversion;initial[v]+=inversion;}X9 prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zi Za Zy:prices Y4 Zo>Zz)Xf Z3 loss=initial;Z3 Xn=Xx X0,W7 wEdge(X0,v)/Tb-Zy*Za(loss[v])/B+0.04*Qi/N;};Z3 picked=Xx u){Ke)loss[v]-=extra[u*N+v];};Z3 Wk=Ta(Xn,picked)Zr X3(Wk))Q5.Zm{"joint",Lu(Wk)});}}Kc>assignment(Zh Lt>&w,Zc n,Za sign){X9 INF=Z8;Lt>u(n+1,0),v(n+1,0),minv(n+1);Z7>p(n+1,0),way(n+1,0);V4 used(n+1)Yx i=1;i<=n;i++){p[0]=i;Zc j0=0;fill(minv.Yk,minv.Qp,INF);fill(used.Yk,used.Qp,0);do{used[j0]=1;Zc i0=p[j0],j1=Ts Vl=INF;X9*Ql=&w[Zq)(i0-1)*n]Yx j=1;j<=n;j++H6!used[j]Qh W9=sign*Ql[j-1]-u[i0]-v[j]Zr W9<Tz){Tz=W9;way[j]=j0;Vg Tz<Vl){Vl=Tz;j1=j;}}Xr<=n;j++H6 used[j]){u[p[j]]+=Vl;v[j]-=Vl Tt Tz-=Vl;j0=j1;}Y7 p[j0]!=0);do{Zc j1=way[j0];p[j0]=p[j1];j0=j1;}Y7 j0);}Zd p;}Kc>cycleCoverPath(Za&Qs Ya n=N+1;X9 FORBID=-1e7;Lt>w(Zq)n*n,FORBID
)Uf a++)Zb Hy<N;b++Y4!canBeAdj(Qq)Zf w[Zq)a*n+b]=wEdge(Qq;}Vw v++Y4 Vu==0)w[Zq)N*n+v]=0;if(Vn==Ho)w[Zq)v*n+N]=0;}Z3 p=assignment(w,n,-1);Z7>nxt(n)Yx j=1;j<=n;j++)nxt[p[j]-1]=j-1;Qs Q1 Ui<n;a++)Qs+=T5[a]];Z7>cyc(n,-1);Z3 label=[&](){fill(cyc.Yk,cyc.Qp,-1)Y9 c Q1 s=0;s<n;s++H6 cyc[s]<0 Ya x=s;Y7 cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;}Zd c;}Y9 ncyc=label();Y7 ncyc>1 Qh Z1=-Z8;Zc ba=-1,bb=-1;Zb Ui<n;a++Qh wa=T5[a]]Yx b=a+1;b<n;b++H6 cyc[a]!=cyc[b]Qh g=T5[b]]+w[Zq)b*n+nxt[a]]-wa-w[Zq)b*n+nxt[b]]Zr g>Z1){Z1=g;ba=a;bb=b;}}}Qm(nxt[ba],nxt[bb]);ncyc=label();}Z7>path;Zb x=nxt[N];x!=N;x=nxt[x])path.Zm x);Zd path;}Yq Zp{Z7>p,Wv;Zg<ll>PO,PP;ll Y8=0,Gi=0,Ei=Ts G=0,E=0,invQG=V1;Yr syncGE(){H3;invQG=(Qsum+G>=V1)?(V1/(Qsum+G)):2.0;}Yr W1 Qz&perm){p=perm;Wv.W3,0);PO.W3+1,0);PP.W3+1,0);Qa(0,Ho);Y8=V0;fullGEi(p,Gi,Ei);syncGE();}Yr Qa(Zc a,Zc c){V8=a;k<=c;k++){Wv[Ko]=k;PO[W5=PO[k]+O[Ko];PP[W5=PP[k]+L6[Ko];}}Za F()Kf Tr)-Hm Y8*Xi-0.002*E Wu at(Zc k)Kf(k<0||k>=N)?-1:Ko;}};Yq Ug{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z6 Yr deltaBlock(Yt,Ug&m Xg=Ua;Zc pa=Uv(a-1),x1=Z4[a],xb=Z4[b-1],y1=Z4[b],yc=Z4[c],nc=Uv(c+1);Zj o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Kj+(n2&M)+(n3&M))-Jf o1&M)+(o2&M)+(o3&M))H2)L3);ll OA=Ut,PA=Uy,OB=Yn[c+1]Bc[b],PB=Yu[c+1]-Yu[b];Jx=OB*PA-OA*PB;}Wo precedenceBlock(H8=c-b+1;if(lenA<=lenB){Wq)Zb y:K3[X2]Ya q=Yg[y]Zr q>=b&&q<=c)Yb}}Vk{V8=b;k<=c;k++)Zb x:V6[X2]Ya q=Yg[x]Zr q>=a&&q<b)Yb}}Yp}Wo feasibleBlock(H8=c-b+1;Wq)if(k+lenB>hi[X2])Yb V8=b;k<=c;k++H6 k-lenA<lo[X2])Yb Zd Y1,m);}Z6 Yr applyBlock(Yf Ya*p=Jy+Uc,x=Tx<y){Qr(t,p,Xa*x)Q0,p+x,Xa*y);Qr(p+y,t,Xa*x)Tt{Qr(t,p+x,Xa*y)Q0+y,p,Xa*x);Qr(p,t,Xa*y);}s.Qa(Uc,Ua);}Z6 Yr deltaSwap(Yt,Ug&m H0;Zc J3],a=Uv(p1-1),b=Z4[p1+1],c=Z4[p2-1],d=Uv(p2+1);Zj o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Kj+(n2&M)+(n3&M)+(n4&M))-Jf o1&M)+(o2&M)+(o3&M)+(o4&M))H2+(n4 Vr)L3+(o4 Vr);ll OM=Yn[p2]Bc[p1+1],PM=Yu[p2]-Yu[p1+1];Jx=(O[y]-O[x])*PM+O[y]*L6[x]+OM*L6[x]-O[x]*L6[y]-OM*L6[y];}Wo K7(Zh Yf H0,J3]Yx z:K3[x]Ya q=Yg[z]Zr q>p1&&q<=p2)Yb}Zb z:V6[y]Ya q=Yg[z]Zr q>=p1&&q<p2)Yb}Yp}Wo Tc(Zh Yf H0,J3]Zr hi[x]<p2||lo[y]>p1)Yb Zd K7(W6;}Z6 Yr applySwap(Yf){Qm(Z4[Uc],Z4[Ua]);s.Qa(Uc,Ua);}Z6 Zc pickDist(X8 Y4 N<=1)Zd 1;Zv r=Va;Zj hi32=Ky(r W2,lo32=Ky r;Zc lim=(lo32<3435973837u)?Yy Ho,12):(Ho);Zd 1+Wp(((Zv)hi32*Ky lim)W2;}Ze Zg<Z7>>X6;Kc>PREF,J6;Ve res Yj,Ba Yj,Xb Yj Yj,Q6,bPrice,Td;Vj Ww;Ve tax Yj Yj,toll;Ze ll prof Yj Yj;Vj lowP Yj,highP Yj;Yc slotPrices(){Ye Ya l=0,n=0;ll a Yj Yx Z5 v++H6 u!=v Y4 isAnc(Jk||Vn<=Kg)++l;Yz!isAnc(v,u)&&Vu<Qo)a[n++]=Kp*L6[u]-O[u]*Vv;}sort(a,a+n);ll*p=prof[u];p[l]=0;Ym<n;++k)p[l+W5=p[l+k]+a[k]Y9 x=lowP[u]=Xh l,Kg),y=highP[u]=Yy l+n,Qo);ll base=*min_element(p+x,p+y+1)Yx k=x;k<=y;k++)Ko-=base;}Yd Vw v++Ya l=Xh lowP[u],lowP[v]-1),r=Yy highP[u],highP[v]-1)Zr l>r){Tv=1e5;Zf}Z3 f=Xx k){Zd prof[u][k]+prof[v][W5;};Y7 l<r Ya m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Vk r=m;}Tv=Xi*f(l);}}Yc K8(Za t){Q6=.72;bPrice=.55;Td=.48;Ww=4;Yo++u)Ke)Xb[Wi=canBeAdj(Jk?sv(Jk*t-Ty(Jk-toll*Tv:-1e9;Zb Jp=0;Jp<Ww;++Jp){U4 Qh Z1=-1e6,Xv=Z1;Xr<N;++j Qh q=Jp%2?Xb[j][i]-res[j]:Xb[L1-Ba[j]Zr q>Z1)Xv=Z1,Z1=q;Yz q>Xv)Xv=q;Vg Xv<-10)Xv=Z1<-10?0:Z1;Za&x=Jp%2?Ba[i]:res[i];x=.55*x+.45*(bPrice*Xv+(1-bPrice)*Z1);}}}Yc alternatives(Yt){Zb Jp=0;Jp<2;++Jp){U4 Qh Z1=-1e6;Xr<N;++j Y4 Yg[Jp%2?i:j]==1+Yg[Jp%2?j:i]Uh q=Jp%2?Xb[j][i]-res[j]:Xb[L1-Ba[j];Z1=Xh q,Z1);Vg Z1<-10 Uh&x=Jp%2?
Ba[i]:res[i];x=(x+Z1)*.5;}}}Yc U0{X6.W3,{})Uf++a Lc&Ql=X6[a]Yx Hy<N;++b)if(canBeAdj(Qq)Ql.Zm b)Y9 Y0=Yy 24,Zc(Ql Yi));partial_sort(Ql.Yk,Ql.Yk+Y0,Ql.Qp,Xx x,Zc y){Zd Xb[a][x]-Q6*Ba[x]>Xb[a][y]-Q6*Ba[y];});Ql.U6(Y0);}PREF.assign(Zq)N*24,0);J6.W3,0)Uf++a){J6[a]=Wp X6[a]Yi;copy(X6[a].Yk,X6[a].Qp,PREF.Yk+Zq)a*24);}}Yq LinkHistory{Zc Y3 Yj[16]Y9 Y0=0,slot=0;Yr save(Yt){U4)Y3[Uw]][slot]=Uv(Bd);slot=(slot+1)&15;Y0=Yy Y0+1,16);}};Ze LinkHistory Xj;Vj V7 Yj,Up Yj;Vj trust Yj,active Yj,na;Vj rare,activeP;Ve conf,Q7;Yc updateCoalitions(Yt,X8 Y4 N<4)Zd;Ve ev Yj,tmp Yj;Z9+1<N;++i Ya a=Uw],b=Uw+1];ev[i]=sv(Qq*Yh V5(Qq Y9 freq=0;Xr<Ji;j++)freq+=Xj.Y3[a][j]==b;trust[a]=freq;ev[i]+=conf*(Kl+40*Yh)*freq/16.;tmp[i]=ev[i];}na=0;trust[Z4.Hn]=0;Xr<N;j++H6 trust[j]<rare)active[na++]=j;Zc qidx=((Ho)*58)/100;J7(tmp,tmp+qidx,tmp+(Ho))Vi thr=tmp[qidx]Y9 Xy=0;U4 Y4 Bd==N||ev[i]<thr||i-Xy+1>=16||!Zu(16)){V8=Xy;k<=i;++k){V7[X2]=i-k+1;Up[X2]=k-Xy+1;}Xy=Bd;}}}Vj BADA Yj,Wx=0;Ve BESTV Yj;Yc refreshBad(Yt){Ze pair<Za,Zc>Wl Yj;Zc n=0;Ym+1<Hu Ya a=X2,b=Z4[W5 Vi v=sv(Qq*Yh V5(Qq;Wl[n++]={v-Xh v,BESTV[a])-Td*Ba[b],a};}Wx=Xh 1,Yy n,N/10));J7(Wl,Wl+Wx-1,Wl+n);Z9<Wx;++i)BADA[i]=Wl[i].Xv;}Kd propose(Yt,X8,Ug&m,Z0 Zt=0){Zv r0=Va;Zj b0=Ky(r0 W2,b1=Ky r0;if(N>=5&&b0<(Zt?3650722201u:2018634629u)Ya x=Wp(((Zv)b1*Ky N)W2,y;{V3 xb=Yg[BADA[((b1 Lb)*Ky Wx)Lb]],msk=-Wp((Wx!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}V3 px=Z4[x];Zh Zj cs=Yy Zt?Zt:24u,Ky J6[px]);Zv r1=Va Y9 prefDir=0;if(Zt&&Ji>=4&&(r1 W2<1073741824u Jw=Xj.Y3[px][Zu(Ji)Ld y=Vx;}Yz!cs||Ky(r1 W2<687194767u)y=Wp(((Zv)Ky r1*Ky N)W2;Vk{Zj k1=1u+Ky(((Zv)Ky r1*cs)W2 Y9 entry=PREF[Zq)px*24+Zu(Wp k1)];y=Yg[entry&0xFFFF];prefDir=entry Lb;Vg Kr Zv r2=Va Y9 glim=(Zt||Ky(r2 W2<2576980378u)?Yy 6,N):N;Zc Bb=1+Wp(((Zv)Ky r2*Ky glim)W2;Zh Ys lt=x<y;Ys sd=(r2&1ULL)!=0;if(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zr Zt&&((r2>>42)&7ULL)<3ULL Ya clen=sd?V7[Z4[y]]:Up[px];Bb=clen Wu a1=sd?x+1:Tq,x-Bb+1),b1p=sd?y:x+1,c1=sd?Yy Ho,y+Bb-1):y-1;Zc b2=sd?Yy x,y+Bb):Xh y+1,x-Bb+1);Xw=0;Uc=lt?a1:y;Jh=lt?b1p:b2;Ua=lt?c1:x;Wr;Yp}if(N>=3&&b1<1073741824u Ya p1=Zu(N),d=1+pickDist(Vb),p2=p1+d;if(p2>=N)Yb Xw=1;Uc=p1;Ua=p2;Jh=-1;deltaSwap(W6;Yp}Zj rl=Ky(Va W2 Y9 Wt=1+(rl>=2362232013u)+(rl>=3435973837u)Zr rl>=3951369912u)Wt=4+Zu(5)Y9 d=pickDist(Vb),i=Zu(N);Zh Ys fw=(Va&1ULL)!=0;Xw=0;Uc=fw?i:i-d;Jh=fw?i+Wt:i;Ua=fw?i+Wt+d-1:i+Wt-1;if(Uc<0||Jh<=Uc||Ua<Jh||Ua>=N)Yb Wr;Yp}Wo four(Yt,X8,Ug&m,Zc Yw,Zc bias){Zv r=Va Y9 x=Zu(N),y Zr(r&7)<2&&Wx)x=Yg[BADA[Zu(Wx)]]Y9 u=Z4[x]Zr(r&24)&&J6[u])y=Yg[PREF[24*u+Zu(1+Zu(Yy 12,J6[u])))]Vo];Yz(r&32)&&Ji>=4 Jw=K1 Zu(Ji)Ld y=Vx Tt y=Zu(N)Zr Kr Zc a=Yy x+1,y),c=Xh x+1,y)Y9 p=1+Zu(Yw),q=1+Zu(Yw)Zr(r&192)La)p=V7[Z4[y]],q=Up[u]Zr((r>>12)&15)<(Z0)bias)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q Tt b=a+p,d=c+q;if(a<0||b>=c||d>N)Yb Xw=2;T3=b;Ua=d-1;m.j=c;Z3 cross=L2 Ya x=Uv(i-1),y=Uv(j-1),v=Uv(i),w=Uv(j);Zj l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);Je+=Jf t&Vf+(z&Vf)-Jf l&Vf+(h&Vf);H4+(h Vr);};cross(a,c);cross(b,d);Jx=(Yn[d]Bc[b])*(Yu[c]-Yu[a])-(Yu[d]-Yu[b])*(Yn[c]Bc[a]);Yp}Wo fourPrec(Zh J4;Wq)Zb v:K3[X2]H6 Vx>=b&&Vx<d)Yb V8=c;k<d;k++)Zb v:V6[X2]H6 Vx>=b&&Vx<c)Yb Yp}Wo fourFeas(Zh J4;Wq)if(k+d-b>hi[X2])Yb V8=c;k<d;k++H6 k+a-c<lo[X2])Lr step=d-c-(b-a)Zr step)V8=b;k<c;k++H6 k+step<lo[X2]||k+step>hi[X2])Yb Zd fourPrec(W6;}Yc fourApply(J4;Zc temp Yj;Z3 p=Jy;copy(p+a,p+b,temp);copy(p+c,p+d,Hz)Q0+a+(d-c),p+b,(c-b)*Xa);copy(temp,Hz,p+d-(b-a));copy(Hz,Hz+(d-c
),p+a);s.Qa(a,d-1);}Wo Q8(Zh Yf){Zd Xw==2?fourFeas(W6:Xw==0?feasibleBlock(W6:Tc(W6;}Z6 Yr applyMove(Yf Y4 Xw==2)fourApply(W6;Yz Xw==0)applyBlock(W6;Vk applySwap(W6;s.W8;}Lq deltaF(Zh Yf,Zc phase,Za Zy=V1 Y4 phase==0)Zd-Hm Jx*Xi;X9 v=dlogqFast(s.G,Yh,Hm Je*0.001)-Zy*Hm Jx*Xi-Hm Jg*2e-6;Zd(Hq+Jx>B&&Jx>0)?(SOFTB>0?v-SOFTB*Hm(Hq+Jx-B)*Xi:-Z8):v;}Ve estimateT0(Yt,X8,Zc phase Qh sum=0;Zc cnt Q1 it=0;it<4000&&cnt<600;it++){H1,phase)Zr d<0&&isfinite(d)){sum+=-d;cnt++;}}Zd cnt?(sum/cnt)/0.9:1e-6;}Ze Zp Km;Ve U8=-Z8;Yc Yv(Yt Y4 Hq>B)Zd;Za f=s.F(Lp f>U8){U8=f;Km=s;}}Yc budgetPhase(Zk,X8,Hk){Zp cheapest=s;Za T0=estimateT0(s,Vb,0),T=T0,U9=V1/T,Xy=Zo Zi long it=0;Hq>B;it++Y4(it&255)La Qh t=Zo L4/Xh 1e-9,Zz-Xy);T=T0*pow(1e-4,Ul);U9=V1/T;}H1,0)Zr d<0&&Qi>=fastAccept(d*U9)T1!Q8(W6)Zf Vp Zr Hq<cheapest.Y8)cheapest=s;}s=Lu(cheapest);}Yq Zn{Ze V9 X7=1000000;Ys Wa=Zs Zc Vc=0,Y5 Yj={},D Yj,Wb Yj;alignas(32)X5 LOK[528],HIK[528],Xb[528];Yr adjust(Yt){Ym<Hu Ya&w=Wb[X2];w=Um w+(D[k]?2:-1),4,20);}W1 s);Ym<Hu)Y5[W5=Y5[k]+D[k];Vc=Y5[N];}Vj Xc(Zc v,Zc k){Zd Xh{0,Vu-k,k-Vn});}Yr refresh(Yt,Zc k Jw=X2;LOK[k]=Vu-k;HIK[k]=k-Vn;Xb[k]=Wb[v];D[k]=Xb[k]*Xc(v,k);}Yr W1 Yt){Ym<Hu)Lv,k)Wu Vt(Zh Ug&m)Kf Vc?Y5[Tu]-Y5[Uc]:0;}Hp Reject>Ys run(Zc Q9,Zc to,Zc sh,Zc&Xo,Reject&Wc)Zh{Zb j0=Q9;j0<=to;j0+=16 Ya mx=0,sum=0;if(j0+15<=to){Zb j=j0;j<j0+16;j++T6,w);sum+=w*Xb[j];}}Vk{Zb j=j0;j<=to;j++T6,w);sum+=w*Xb[j];}Vg mx>8)Yb Xo+=sum;if(Wc(Xo))Yb}Yp}Hp Reject>Zc Vl(Zh Yf,Zc Te,Reject Wc)Zh{if(Wa)Zd 0;V3 a=Uc,b=Jh,c=Ua;if(Xw==2 Ya j=m.j,d=c+1,z=-Te Zr!run(a,b-1,d-b,z,Wc)||!run(j,c,a-j,z,Wc)||!run(b,j-1,d-j-b+a,z,Wc))Zd X7;Zd z;Vg Xw Ya Ub[c],u=Xc(x,c),v=Xc(y,a)Zr Xh Jk>8)Zd X7;Zd Xb[a]*u+Xb[c]*v-D[a]-D[c]Wu Xo=-Te;if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)Zd X7 Zr!run(a,b-1,c-b+1,Xo,Wc)||!run(b,c,a-b,Xo,Wc))Zd X7;Zd Xo;}Yr Tf(Zh Yf,Zc Xo Y4 Wa)Zd;V3 was=Vc;Vc+=Xo;V3 a=Uc,c=Ua;if(Xw==1){Lv,a);Lv,c)Tt V8=a;k<=c;++k)Lv,k)Zr Vc){V8=was?a:0;k<=(was?c:Ho);++k)Y5[W5=Y5[k]+D[k]Zr was&&Xo)V8=c+2;k<=N;k++)Y5[k]+=Xo;}}};Ve rent;Ze X9 blend=0.253,alive=1.29,valuePrice=1.16;Ze X9 drop=2.4;Yc rerank(Yt,Zc u Ya i=Kq,Y0=Ts r=1./(Uu)Vi Wl[24],Vh=0.002+100.0*Yh;Zc*Ql=PREF.data()+24*u;Zb v:X6[u]Ya j=Vx,p=Uv(j-1)Vi join=sv(Jk*Yh V5(Jk,lost=sv(p,v)*Yh V5(p,v)Y9 dv=W4(v,i+(i<j)),du=W4(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yn[j]Bc[Bd],pm=Yu[j]-Yu[Bd];dCv=Kp*pm-Vv*om;dCu=om*L6[u]-pm*O[u]Tt{ll om1=Yn[Bd]Bc[j+1],pm1=Yu[Bd]-Yu[j+1],om2=Yn[i]Bc[j],pm2=Yu[i]-Yu[j];dCv=om1*Vv-pm1*Kp;dCu=O[u]*pm2-L6[u]*om2;}Za penV=Vh*Yy 0.5,0.06*dv)+Um 0.65*Za(dCv)*Xi,-0.5*Vh,2.0*Vh)Vi penU=Vh*Yy 0.5,0.06*du)+Um 0.65*Za(dCu)*Xi,-0.5*Vh,2.0*Vh)Y9 entry=((penV<=penU?2:1)<<16)|v;Za forgone=p<0?0:lost-res[p]Vi Xn=join-rent*Tv-Td*forgone-(1-Td)*Ba[v]*Q6-Yy penV,penU)-Vh*(0.25*abs(i-j)/N)Zr p>=0)Xn-=Q7*Vh*(trust[p]/16.0)Zr v==X6[u].Xz())Xn+=.35*Vh;Za z=join*r,reg=z-(Ba[v]+res[u])*r,di=abs(Bd-j),fee=r*Tv Vi pu=dCu*(r*Xi),pv=dCv*(r*Xi)Vi Lk=Um Yy pu+.1*du,pv+.1*dv),-1.,3.)Vi Qt=.29*Yy 8.,.2*Yy du,dv))-.74*Yy 1.,.2*du)-.54*Yy 1.,.2*dv)Vi Ll=1.9*z+3.02*reg-1.16*Xh 0.,reg)-1.18*forgone*r-1.37*Yy 1.,fee);Ll+=Qt-.4*Yy 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X6[u].Xz());Ll-=alive*(p>=0?trust[p]/16.:0.);Ll-=valuePrice*(.39*Um pu,-1.,3.)+.25*Um pv,-1.,3.)-.24*Um Yy pu,pv),-1.,2.)+.71*Lk+.51*Um Lk,0.,2.));Xn=(1.-blend)*Xn*(r*4.9)+blend*Ll-drop*(Bd==j)Y9 k=Y0++;Y7 k&&Wl[k-1]<Xn){Wl[k]=Wl[k-1];Ql[k]=Ql[k-1];--k;}Wl[k]=Xn;Ql[k]=entry;}}Ve initialExtraPrice(Yt Qh sum=T8;
Ke)sum+=abs(Za(Kp)*Yu[N]-Za(Vv)*Yn[N])*Xi;Zd Um 0.003*N/(sum+0.1),0.45,4.0);}Vj tableQ Yj[32],slotsQ[25][32];Ze Zj Zl Yj Yj;Yc fillQ(Zc u,Z0 sh Ya cs=Yy sh,(Z0)J6[u]);Z9<32;++i Ya h=slotsQ[cs][i];Ly[i]=cs?PREF[u*24+h]:u;}}Yc initQ(Z0 sh){Z9<=N;i++)Zl[i][N]=Zl[N][i]=0;V8=1;k<=24;++k Qh prob=0,g=0;Zc j Q1 i=1;i<=k;++i)g+=V1/i;Z9<k;++i){prob+=g/k;g-=V1/(Bd);Y7 j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Yo++u){fillQ(u,sh)Jj)Zl[Wi=(sr(Jk&Vf+((sr(Jk Vr<<19);}}Vj oldP=2,GAP=6,coalP=3;Wo quick(Yt,X8,Ug&m){Zv r=Va Y9 u=Jf Zv(Zj(r))*N)W2 Zr Zc(r>>Kk(r Lb Vo)*na)Lb];Yz(r&3)La&&Wx)u=BADA[((r Lb Vo)*Wx)Lb]Y9 x=Kq,e=Ly[(r>>35)&31]Y9 v=e Vo;if(Jf r>>47)&7)<oldP&&Ji>=4){v=K1((r>>56)*Ji)>>8 Ld e=v Wu y=Vx Zr Kr Ys X1=x<y;Ys X4=((e Lb)&&((r>>40)&3))?Ys(e Vr:Ys(r>>42&1)Y9 Bb=1+Jf(r>>50 Vo)*GAP)>>14)Zr Jf r>>43)&7)<coalP)Bb=X4?V7[v]:Up[u];{if(X4?(x+Zc(X1)<Vu-8||x+Zc(X1)>Vn+8):(y-Zc(X1)<Kg-8||y-Zc(X1)>Qo+8))Yb}Zc z=X4?y+Bb:x+1-Bb;Zc a=Uc=X1?Yy x+1,Tq,z)):y;Zc b=Jh=X1?(X4?y:x+1):Yy x,Xh y+1,z))Y9 c=X1?Xh y,Yy N,z)):x+1;Ua=c-1;Zc i=a?Z4[a-1]:N,j=Z4[b-1],k=Z4[c-1],A=Z4[a],D=Z4[b],C=c==N?N:Z4[c];Zj g=Zl[i][D]+Zl[j][C]+Zl[k][A],h=Zl[i][A]+Zl[j][D]+Zl[k][C];Je=Zc(g&Xl-Zc(h&Xl;Jg=Zc(g Jn-Zc(h Jn;Jx=(Yn[c]Bc[b])*(Uy)-(Yu[c]-Yu[b])*(Ut);Yp}Vj crossed Yj[6],xc Yj,scan;Ve term,Jq;Ze X5 Lm Yj Yj;Z6 Zc crossVal(Yt,Zc a,Zc c Qy=Z4[a-1],v=Z4[c-1],Ub[c];Zd Lm[u][y]+Lm[v][x]-Lm[u][x]-Lm[v][y];}Yc pairCuts(Yt,Zc u Ya a=Kq+1,n=0,k[6]Zr a<N)Zb z=0;z<J6[u];z++Ya b=Yg[PREF[24*u+z]Vo]Y9 d=abs(b-a)Zr!b||d<2 Xu v=Z4[b-1],Ub[b]Y9 A=W4(x,b)+W4(y,a)Y9 B=W4(u,b-1)+W4(v,a-1)Y9 g=crossVal(s,Qq-Zc(term*28000*(Za(d)/N+.16*Yy 9,Yy A,B)))Lp n>=6&&g<=k[5]Xu t=Yy n,5);Y7 t&&k[t-1]<g)k[t]=k[t-1],Hv[t]=Hv[t-1],--t;k[t]=g;Hv[t]=y;n=Yy 6,n+1);}xc[u]=n;}Wo braid(Le,Zc Yw,Zc bias Qy=U1(N),x=Kq+1 Zr!xc[u]||x>=N)Lr y=Yg[Hv[U1(1+U1(xc[u]))]]Zr x>y)Qm(x,y)Zr!x||x+1>=y)Lr a=0,b=0,c=0,d=Ts Z1=-1e99;Xr<scan;j++){Zv w=Kh Y9 i=1+Jf(w W2*Yw)W2 Y9 k=(w&15)<(Z0)bias?i:1+Jf(w>>8 Vo)*Yw)Lb)Y9 A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zr!A||A<0||B>=C||D>=N Xu f=w&16?crossVal(s,A,C):crossVal(s,B,D);ll Y8=(Yn[D]Bc[B])*(Yu[C]-Yu[A])-(Yu[D]-Yu[B])*(Yn[C]Bc[A])Vi q=f-Y8*Jq;if(q>Z1)Z1=q,a=A,b=B,c=C,d=D,Jx=Y8;Vg!a)Yb Xw=2;T3=b;Ua=d-1;m.j=c;Z3 add=L2 Ya x=Uw-1],y=Z4[j-1],v=Uw],w=Z4[j];Zj l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);Je+=Jf t&Vf+(z&Vf)-Jf l&Vf+(h&Vf);H4+(h Vr);};add(a,c);add(b,d);Yp}Ve coins[4096];Vj multiK,nShift;Wo fan(Le,Za U9,Za Zy,Za slack,Za&Wm){Zv a=Kh,b=Kh Y9 u=Jf Zv(Zj(a))*N)W2 Zr Zc(a>>Kk(a Lb Vo)*na)Lb];Yz!(a&3)&&Wx)u=BADA[((a Lb Vo)*Wx)Lb]Y9 i=Kq+1,e=Ly[a>>35&31],v=e Vo;if(Zc(a>>46&7)<oldP&&Ji>=4){v=K1(a>>56)*Ji>>8 Ld e=v Wu j=Vx Zr i==j||i-1==j)Yb Ys X4=e Lb&&(a>>40&3)?Ys(e Vr:Ys(a>>42&1)Zr X4?W4(v,i-(i>j))>8:W4(u,j-(i<=j))>8)Lr x=i==N?N:Uw],y=!j?N:Z4[j-1];ll q=Yn[j]Bc[i],p=Yu[j]-Yu[i]Vi P=Xi*Zy*p,Q=Xi*Zy*q;Zc Bb=Zc(a>>43&7)<coalP?(X4?V7[v]:Up[u]):1+Jf(a>>50)*nShift)>>14)Y9 mn=i<j?(X4?j+1:0):j+1,mx=i<j?(X4?N:i-1):i-1;if(mn>mx)Lr k=X4?Yy mx,j+Bb):Xh mn,i-Bb);Zj l=Zl[Wi,h=Zl[u][x]+Zl[y][v];X9 Vh=Yh*Kl;Za th=1/U9,Z1=0;Zc kept=-1;Zb t=0;t<multiK;t++Ya w=k+(X4?t:-t)Zr w>mx||w<mn)w=X4?mn+t-1:mx-t+1;if(w<mn||w>mx)Xf Zc o=w?Z4[w-1]:N,d=w<N?Z4[w]:N;Zj ge=l+Zl[y][d]+Zl[o][x],Te=h+Zl[o][d]Y9 dg=Zc(ge&Xl-Zc(Te&Xl,dr=Zc(ge Jn-Zc(Te Jn Vi Jr=coins[b&4095]*th;Za z=slack+dg*Vh-dr*2e-6-(Yn[w]Bc Lz*P+(Yu[w]-Yu Lz*Q+Jr;if(z>Z1){Z1=z;Wm=Jr;kept=w;Je=dg;Jg=dr;Xf}b>>=12;Vg kept<0)Yb k=kept;Uc=Yy{i,j,k});Ua=Xh{i,j,k})-1;Jh=i+j+
k-Uc-Ua-1;Jx=(Yn[k]Bc Lz*p-(Yu[k]-Yu Lz*q;Yp}Vj maxBlock,extendC;Kd lift(Yf,Zn&w,Za Jr,Us,RNG&r Xg=Tu;Ys Xe=b-a<c-b;if(Yy b-a,c-b)>4||c-a<3)Yb Zv keep[8]={};Z3&Ql=Xe?L8:L7;Z3 add=Xx v Lc*p=&Ql[Li*v]Yx z=0;z<Li;z++)keep[z]|=p[z];}Y9 l=Xe?b:a,h=Xe?c:b;V8=Xe?a:b;k<(Xe?b:c);k++)add(X2)Y9 p Yj,t Yj,n=0,f=0;Ys spread=extendC&&U1(16)<extendC;Zc Qn=-1;Zb d=0;d<h-l;d++Ya k=Xe?l+d:h-d-1,x=X2;Ys force=keep[x>>6]>>(x&63)&1 Zr!force&&spread&&k==Qn){force=Hj add(x);Vg force Y4 n>=maxBlock)Yb t[n++]=x;if(spread&&((Xe?V7[x]:Up[x])>1))Qn=k+(Xe?1:-1)Tt p[a+f++]=x;Vg!n||!f)Yb if(Xe){copy(Lw+a,Lw+b,p+a+f);copy(t,t+n,p+c-n)Tt{Tg(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);copy(Lw+b,Lw+c,p+a+n)Wu dg=0,de=0,Vl=-w.Vt(m),u=Uv(a-1),v=u;ll po=Yn[a],dc Q1 i=a;i<=c;i++Ya x=i==c?Uv(c):p[i],y=Uv(i);Zj j=sr(u,x),k=sr(v,y);dg+=Zc(j&Vf-Zc(k&Vf;de+=Zc(j Vr-Zc(k Vr;u=x;v=y;if(i==c)Xf Zc d=W4(x,i)Zr d>8)Yb Vl+=d*w.Wb[x];dc+=(po-Yn[Yg[x]])*L6[x];po+=O[x];Vg Hq+dc>B||dg*Kl*Yh-de*2e-6-Zy*dc*Xi+Jr<=Zx*Vl)Yb copy(p+a,p+c,Lw+a);s.Qa(a,c-1);Hq+=dc;s.Gi+=dg;s.Ei+=de;s.syncGE();w.Tf(s,m,Vl);Yp}Ve shock[65536],therm,baseNoise;Vj lenG,keepG;Kd heatBath(Le,Za U9,Us,Za&Wm Ya a=(Wx&&U1(4)La)?(Yg[BADA[U1(Wx)]]+1)%N:U1(N)Y9 Wt=Yy N-a,U1(16)<keepG?V7[Z4[a]]:1+U1(lenG))Y9 b=a+Wt,Ub[b-1],lo0=0,hi0=N-Wt;Zb i=a;i<b;i++Qy=Uw];lo0=Xh lo0,Kg-i+a);hi0=Yy hi0,Qo-i+a)Yx v:V6[u]H6 Vx<a)lo0=Xh lo0,Vx+1)Yx U3)if(Vx>=b)hi0=Yy hi0,Vx-Wt);Vg lo0>hi0)Lr l=Uv(a-1),h=Uv(b);Z3 Xn=L2){Zj z=sr(i,j);Zd Zc(z&Vf*Yh*Kl-Zc(z Vr*2.e-6;}Vi Q6=Zy*Xi*(Uy),beta0=Zy*Xi*(Ut)Vi c0=Xn(l,x)+Xn(y,h)-Xn(l,h)-Q6*Yn[a]+beta0*Yu[a];Z0 Vq=Kh Vo;Za T=therm/U9,ss=0;Zc Wv=-1;Za Z1=c0+T*baseNoise*shock[Kh Vo]-Yy 2.e-3,Zx*8)Yx k=lo0;k<=hi0+Wt;k++Y4(k>=a&&k<=b)||(k<a?k:k-Wt)<lo0||(k<a?k:k-Wt)>hi0 Xu i=Uv(k-1),j=Uv(k)Vi z=Xn(i,x)+Xn(y,j)-Xn(i,j)-Q6*Yn[k]+beta0*Yu[k]Vi nx=shock[(Vq+k)Vo]*T;if(z+nx>Z1)Z1=z+nx,Wv=k,ss=nx;Vg Wv<0)Yb Uc=Yy a,Wv);Ua=Xh b,Wv)-1;Jh=Wv<a?a:b;Wr;Wm=Xh 0.,ss);Yp}Vj invK,invQ Yj[12],nr Yj;Yc Ux{Vw v++Ya n=Ts Qk[12];Yd{if(Xb[Wi<-1e6 Uh x=Xb[Wi-Q6*res[u]Y9 t=Yy 11,n)Zr n==12&&x<=Qk[11])Zf Y7 t&&x>Qk[t-1])Qk[t]=Qk[t-1],T2[t]=T2[t-1],t--;Qk[t]=x;T2[t]=u;n=Yy 12,n+1);}nr[v]=n;}}Vj layers;Ve Th,Ln,recovery;Ve weightR,limitR,pruneR,scal;Ze array<ll,3>oldKey[24];Vj Qb;Vj tick,timeoutR;Ve caution;Vj dead Yj Yj;Vj nextK,stepK;Z6 Yr turn(K0,Zh Ug&m,Zc Xo Y4 w.Wa){Vp;Zd Wu*p=Jy+Uc,x=Tx<y){Qr(t,p,Xa*x)Q0,p+x,Xa*y);Qr(p+y,t,Xa*x)Tt{Qr(t,p+x,Xa*y)Q0+y,p,Xa*x);Qr(p,t,Xa*y)Wu was=w.Vc;w.Vc+=Xo;Zc Xy=was?w.Y5[Uc]:0;ll o=Yn[Uc],r=Yu[Uc]Yx k=Uc;k<=Ua;k++Jw=X2;Z3&z=data0[v];Vx=k;Yn[W5=o+=z.o;Yu[W5=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Xb[k]=w.Wb[v];w.D[k]=b*Tq,Xh l,h));w.Y5[W5=Xy+=w.D[k];Vg w.Vc Y4!was)fill(w.Y5+1,w.Y5+Uc+1,0)Zr!was)fill(w.Y5+Ua+2,w.Y5+N+1,Xy);Yz Xo)V8=Ua+2;k<=N;k++)w.Y5[k]+=Xo;}s.W8;}Kd Ti;Kd Lo(K0,Zh Ug&m,Za room,Us,Zc Ww Y4 Ww==Qb)Ti=Zs Zc Te=w.Vt(m);oldKey[Ww]={Hq,s.Gi,s.Ei};Z3 no=[]Wp{Yb}Y9 v=w.Vl(s,m,Te,no)Zr v==w.X7)Yb turn(s,w,m,v);room-=v*Zx;Zc cuts[3]={Uc,Uc+Tu-Jh,Tu}Y9 g=-1;Za low=1e5;V8:cuts)if(k&&k<N Ya x=Z4[k-1],y=X2 Lf Vi z=(e&Xl*Kl*Yh-.002*((e Jn*Kl)-res[x]-Ba[y]Zr z<low)g=k,low=z;Vg g>0 Qy=Z4[g-1],v=Z4[g]Y9 limit=Yy J6[u],stepK)Y9 n=Yy invK,nr[v])Vi Z1=Ww?-Ln:0.,remain=Ts bound=Ww?-Ln-limitR*scal:0.;Za ceiling=Ww?pruneR*scal:0.;Ug more,backup;Zc arg1=N,arg2=N;Zh Ys branch=Ww&&!Ti;Za Xv=Z1,K9=0.;Zc Js=limit+n;Zc trials=Js?nextK:0;Zc z0=0,Wt=1;Zc a0=Z4[g-1],b0=Z4[g];Zj Te=Zl[a0][
b0]Yx t=0;t<trials;t+=2 Ya z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;Zc i=g,j=g;if(z<limit)j=Yg[PREF[u*24+z]Vo];Vk i=Yg[T2[z-limit]]+1;Zc Bb=Wt Zr++z0==Js)z0=0,++Wt;if(i==j||i==j+1 Xu a=Yy i,j),b=Xh i,j)Y9 xi=i==g?a0:Uw-1],yi=i==g?b0:i==N?N:Uw],xj=j==g?a0:j?Z4[j-1]:N,yj=j==g?b0:Z4[j];Zj one=Zl[xi][yj],two=Te+(i==g?Zl[xj][yj]:Zl[xi][yi]);ll po=Yn[i],pp=Yu[i],O2=Yn[j]-po,P2=Yu[j]-pp;Zc k0=i>j?Xh a+1,b-Bb):Tq,a-Bb),k1=i>j?Yy b-1,a+Bb):Yy N,b+Bb)Yx X4=0;X4<2;X4++Ya k=X4?k1:k0;if(k==a||k==b)Zf Ug h;Zc L=h.a=Yy a,k),D=Xh b,k),C=h.b=a+b+k-L-D;h.c=D-1;if(L==Uc&&D-1==Ua&&C==cuts[1]T1!w.Wa&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8)Xu xk=k?Z4[k-1]:N,yk=k<N?X2:N;Zj A=one+Zl[xj][yk]+Zl[xk][yi],Z=two+Zl[xk][yk];h.dGi=Zc(A&Xl-Zc(Z&Xl;h.dEi=Zc(A Jn-Zc(Z Jn;h.dC=(Yn[k]-po)*P2-(Yu[k]-pp)*O2;Za rem=room+h.dGi*Kl*Yh-Ku*h.dEi-h.dC*Zy*Xi;Zc d=w.Vt(h)Zr rem+Zx*d<=bound Xu p=w.Vl(s,h,d,Xx z){Zd rem<=Zx*z+bound;}Lp p==w.X7||rem<=Zx*p+bound Uh Qu=room+deltaF(s,h,1,Zy)Vi Ha=Qu-Zx*p;if(Ha<=bound)Zf array<ll,3>Wl{Hq+h.dC,s.Gi+h.dGi,s.Ei+h.dEi}Y9 ix=Ww;Y7 ix<=Qb&&oldKey[ix]!=Wl)ix++Zr ix<=Qb T1 Ha>0 Y4!Y1,h))Zf turn(s,w,h,p);Yp}{Z3 weak=Xx x,Zc y Y4 x==N||y==N)Zd 0.;Za q=res[x]+Ba[y]Lf;Zd q-(e&Xl*Kl*Yh+.002*((e Jn*Kl);}Vi opt=Xh{weak(xi,yj),weak(xj,yk),weak(xk,yi)});Ha+=Yy ceiling,weightR*opt)Zr Ha<=H7 Xu x=Z4[L],y=Z4[D-1]Zr tick-dead[x][y]<timeoutR)Ha-=caution*scal;if(Ha<=H7||!Y1,h)T1 Ha>Z1 Y4 branch)backup=more,Xv=Z1,K9=remain;Z1=Ha;more=h;remain=Qu;arg1=x;arg2=y;}Yz h.a!=more.a||h.b!=more.b||h.c!=more.c){backup=h;Xv=Ha;K9=Qu;}bound=Xh bound,H7-ceiling);}}Vg more.b Y4 Lo(s,w,more,remain,Lx,Ww-1))Yp dead[arg1][arg2]=tick;if(backup.b&&!Ti){Ti=Hj if(Lo(s,w,backup,K9,Lx,Ww-1))Yp}}}Ug inv;inv.a=Uc;inv.c=Ua;inv.b=cuts[1];inv.dC=-Jx;inv.dGi=-Je;inv.dEi=-Jg;turn(s,w,inv,-v);Yb}Yq Survival{Zc H9=0,n Yj,X0 Yj;Yr Tf(Yt){++H9 Qj Qy=X2,v=Uv(k+1)Zr n[u]&&X0[u]==v)n[u]++;Vk n[u]=1,X0[u]=v;}}Za strength Y2 Kf n[a]&&X0[a]==b?Yy 1.,Za(n[a])/Xh H9,1)):0.;}}Wd;Yq Trellis{using U64=Zv;Ze V9 M=3841,H=8192,K=12288,J=4096;Yq Arc{J8 v,Qn;};Yq Front{Zc tail,Y3;Za score;};Yq Set{U64 Wl;Zc head;ll We;U64 sig;};Yq Map{Set Wy[M+1]Y9 Y0=0;Zc Ql[H]={};X5 Wz[4][J],Y3[4][M+1];Yr W1){Y0=0;memset(Ql,0,sizeof(Ql));memset(Wz,0,sizeof Wz)Wu slot(U64 x){Z0 g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Y7 Ql[g]&&Wy[Ql[g]].Wl!=x)g=(g+1)&(H-1);Zd g Wu add(U64 x,U64 sig=0 Ya&i=Ql[slot(x)]Zr!i){i=++Y0;Wy[i]={x,-1,0,sig}Yx Hy<4;b++Lc&w=Wz[b][(sig>>(b*12))&(J-1)];Y3[b][i]=w;w=i;}}Zd i;}}tables[2];Front line[2][K];Arc choice Yj[K];X5 p[M]Yj;U64 Wl[512],U7[M],tag Yj,Hb[M]Y9 n=0;Zc W0=3840;Za Xy=0.283,Y3=Xy;Trellis(){RNG r(93979)Yx z=0;z<512;z++){Wl[z]=(Kh&~511ull)|z;if(z<505)tag[z]=Kh&~(U64(J-1)<<((z&3)*12));}}Yr save(Yt,Za Ul Y4 Ul<Y3||n>=W0||n>=M-1)Zd;copy_n(Jy,N,p[n++]);Y3+=(.985-Xy)/W0;}Yr solve(Zk,Za Tj,Zc Wf=0,Za Zy=1.){copy_n(Jy,N,p[n])Y9 r=n+1-Wf;Wg(U7,r,0);Wg(Hb,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->W1);x->Wy[x->add(0)].head=0;u[0]={N,-1,0}Vi V2=Yh*Kl;Za Z1=Wj;Zc end=-1,idx=-1;Za Wm=0;Z3 w=[&]Y2{Zj h=Zl[a][b];Zd(h&Xl*V2-(h Jn*Ku;}Y9 by[M]Qj Y4!(k&3)&&Zo>Tj)Xf y->W1)Yx j=0;j<r;j++Jw=p[j+Wf][k];U7[j]^=Wl[v];Hb[j]^=tag[v];by[j]=y->add(U7[j],Hb[j])Wu q=0;Zc ref=X2,Q7=k?Z4[k-1]:N;Wm+=w(Q7,ref)Bc[k]*L6[ref]*Xi*Zy;Zb h=1;h<=x->Y0;h++){Set&Q9=x->Wy[h]Zr Q9.head<0)Zf Zb Hy<4;b++)Zb t=y->Wz[b][(Q9.sig>>(12*b))&(J-1)];t;t=y->Y3[b][t]){U64 Xo=Q9.Wl^y->Wy[t].Wl;Zc z=Xo&511 Zr(z&3)!=b||z>=N||Xo!=Wl[z]||lo[z]>k||hi[z]<k
Uh Qu=-1e30;Zc arg Q1 i=Q9.head;i>=0;i=u[i].Y3 Qh f=u[i].score+w(u[i].tail,z)Zr f>Qu)Qu=f,arg=i;}Qu-=Q9.We*L6[z]*Xi*Zy;Set&to=y->Wy[t];to.We=Q9.We+O[z]Zr q>=K)Zf choice[k][q]={(J8)z,(J8)arg};v[q]={z,to.head,Qu};to.head=q;if(t==by[r-1]Ya X0=k+1<N?Z4[W5:N;Za f=Qu-Wm+w(z,X0)-w(ref,X0)Zr f>Z1)Z1=f,end=k,idx=q;}++q;}Vg!q)Xf Qm(Jk;Qm(x,y);Vg end<0)Zd;Z3 ans=Z4;V8=end;k>=0;k--Lc a=choice[k][idx];idx=a.Qn;ans[k]=a.v;Vg X3(ans)&&scoreF(ans)>s.F()+Wj Y4 fullCost(ans)<=B)s.W1 ans),Yl Yz Zy<2.5&&Zo<Tj)solve(s,Tj,Wf,Zy==1.?1.5:2.5);}}};Ze Trellis net;Yq Flow{Zv known Yj[8]={};X5 Qn Yj={},Lk Yj={}Y9 periods=Ts turn=1.,nov=1.,response=1.,switched=-1.;Yr observe(Yt,Za Xp Ya dif=0,add=0,dist=0 Qj Qy=X2,v=k==Ho?N:Z4[W5;Zv&Ql=known[u][v/64],h=Qf(v&63);dif+=v!=Qn[u];add+=!(Ql&h);Ql|=h;dist+=Yy 12,abs(Lk[u]-k));Lk[u]=k;Qn[u]=v;Vg++periods==1)Zd;Za z=dif+.03*N;turn+=.2*(Za(dif)/N-turn);nov+=.2*(add/z-nov)Vi movement=Um dist/(9.*z)-(1.23-.46*Xp),-.55,.55);response=exp(0.5625*movement)Vi detect=nov;if(switched<0&&Xp<Th&&Xp>=.18&&detect<0.07){switched=Xp;Th=Xp;}}}K4;Yq Pivot{Zc mode=1,extent=12,outer=5;Zc every=2048,bias=5;Za heat=.35,Xy=.28;Yq Option{ll Y8;Za Wl;Zc cut,Ha,risk,Xo;};Yq List{Option a[16]Y9 n,edge;Yr put(Option q Ya j=n++;Y7 j&&a[j-1].Wl<q.Wl)a[j]=a[j-1],--j;a[j]=q;}};Yq Pick{Ug m;Zc mid=0,Xo=Ts Xn=0,Wl=0;};Ve jitter(Za amp,Z0 seed,Zc u,W7 amp*shock[((seed^Z0(u*509+v))*0x9e3779b9u)Lb];}Ys choose(Yt,Zh Zn&w,Zc h,Us,Za Jr,Za scatter,Z0 seed,Pick&ans){List X1[41],Xe[41]Y9 sizes[2]={};X9 V2=Yh*Kl;Zh Ys clean=Qsum+s.G>=1.;V3 f=Z4[h-1],t=Z4[h];Z0 base=Zl[f][t]Yx X4=0;X4<2;X4++Ya n=X4?N-h:h;Z3 groups=X4?Xe:X1;Zb Ja=0;Ja<=Yy n-1,extent);Ja++Ya i=X4?h+Ja:h-Ja;Zc u=X4?Uw]:Uw-1]Zr W4(u,h-1+X4)>8||(!Ja&&mode==2))Zf Z3&q=groups[sizes[X4]];q.n=0;q.edge=u Zr!Ja)q.put({0,0,h,0,0,0});Vk Zb Wt=1;Wt<=Yy n-Ja,outer);Wt++Ya c=X4?i+Wt:i-Wt;Ug m;Uc=X4?h:c;Jh=i;Ua=(X4?c:h)-1 Zr!Y1,m))Xf Zc Xo=w.Vl(s,m,w.Vt(m),[]Wp{Yb}Lp Xo==w.X7 Xu p=c?Z4[c-1]:N,d=c<N?Z4[c]:N;Z0 Te=Zl[p][d]+Zl[Uw-1]][Uw]];Z0 Ll=X4?Zl[p][t]+Zl[Uw-1]][d]:Zl[p][Uw]]+Zl[f][d]Y9 g=Zc(Ll&Xl-Zc(Te&Xl,r=Zc(Ll Jn-Zc(Te Jn;ll money=(Yn[Tu]Bc Lz*(Yu[i]-Yu[Uc])-(Yu[Tu]-Yu Lz*(Yn[i]Bc[Uc]);q.put({money,g*V2-r*Ku-money*Zy*Xi-Xo*Zx,c,g,r,Xo});Vg q.n)++sizes[X4];}}Zb Ui<sizes[0];a++)Zb Hy<sizes[1];b++Lc&x=X1[a];Z3&y=Xe[b]Y9 u=x.edge,v=y.edge Zr(u==f&&v==t)||(mode==3&&u!=f&&v!=t))Zf Z0 e=Zl[Wi Y9 g=Zc(e&Xl-Zc(base&Xl,r=Zc(e Jn-Zc(base Jn Vi center=g*V2-r*Ku+Jr;Za noise=jitter(scatter,seed,Jk Vi Q2-1.e-12;Z9<x.n;i++Lc&l=x.a[i]Zr clean&&l.Wl+y.a[0].Wl<cutoff)Xf Xr<y.n;j++Lc&z=y.a[j]Zr clean&&l.Wl+z.Wl<cutoff)Xf Ug m;Uc=l.cut;Ua=z.cut-1;Jh=Kq+1;m.j=Vx;Je=g+l.Ha+z.Ha;Jg=r+l.risk+z.risk;Jx=l.Y8+z.Y8;Zc Xo=l.Xo+z.Xo;Za d=Uj,1,Zy)-Zx*Xo;if(d+Jr<=0 Uh Vc=d+Jr+noise;if(Vc>ans.Wl)ans={m,h,Xo,d,Vc},Q2-1.e-12;}}}Zd ans.mid!=0;}Yc apply(K0,Zh Pick&ans Lc&m=ans.m;Zc h=ans.mid;Z3 b=Lw Zr Jh<h)rotate(b+Uc,b+Jh,b+h)Zr m.j>h)rotate(b+h,b+m.j,b+Tu);s.Qa(Uc,Ua);s.W8;w.Tf(s,m,ans.Xo);}Ys drive(K0,RNG&r,Za U9,Us Ya h=1+U1(Ho)Zr Wx&&U1(8)<bias)h=Yy Ho,Yg[BADA[U1(Wx)]]+1);Pick a;Z0 seed=Kh Zr!choose(s,w,h,Lx,coins[seed&4095]/U9,heat/U9,seed,a))Yb apply(s,w,a)Zr!w.Vc)Yl Yp}};Yc refreshValues(Yt){Zb Ui<N;++a){BESTV[a]=-1e9;Zb c:X6[a])BESTV[a]=Xh BESTV[a],sv(a,c)*Yh V5(a,c)-Td*Ba[c]);}}Yc mirror(K0,Z0 Zt){mirrored=!mirrored;Qm(O,L6);Qm(V6,K3);Qm(L7,L8);Tg(topo.Yk,topo.Qp);Ue Ya l=lo[i];lo[i]=Ho-hi[i];hi[i]=Ho-l;data0[i]={Zc(O Lz,Tw};Qm(res[i],Ba Lz;
xc[i]=0;Xr<i;j++){Qm(SR[i*N+j],SR[j*N+i]);Qm(Lm[L1,Lm[j]Lz;Qm(tax[L1,tax[j]Lz;Qm(Xb[L1,Xb[j]Lz;Qm(dead[L1,dead[j]Lz;}}Zb t=0;t<Ji;t++Ya a Yj;Wg(a,N,-1);Ye Jw=K1 t]Zr v>=0)a[v]=u;}Yd K1 t]=a[u];}Z3 flip=[&](Zp&x){Tg(x.p.Yk,x.p.Qp);x.Qa(0,Ho);};Qm(V7,Up)Zr Wd.H9){Survival tmp{};tmp.H9=Wd.H9;Wg(tmp.X0,N,-1)Uf a++Ya b=Wd.X0[a]Zr b>=0)tmp.X0[b]=a,tmp.n[b]=Wd.n[a];}Wd=tmp;Vg K4.periods Ya Te Yj;Wg(Te,N,N)Uf a++){Te[K4.Qn[a]]=a;K4.Lk[a]=Ho-K4.Lk[a];}copy_n(Te,N,K4.Qn)Uf a++){K4.known[a][N/64]&=~(Qf(N%64))Yx Hy<a;b++Lc&x=K4.known[a][b/64];Z3&y=K4.known[b][a/64]Zr((x>>(b%64))^(y>>(a%64)))&1)x^=Qf(b%64),y^=Qf(a%64);}}}flip(s);flip(Km);w.W1 s)Qj)w.Y5[W5=w.Y5[k]+w.D[k];Z9<Hr;i++)Tg(net.p[i],net.p[i]+N)Y9 lower Yj,upper Yj;Ye Ya a=Kg,b=Qo Yx v:V6[u])a=Xh a,Vx+1)Yx U3)b=Yy b,Vx-1);lower[u]=a;upper[u]=b;}X9 local=.47,dis=.65,Y8=.72;Yd Vw v++H6 Xb[Wi>-100. Ya i=Kq,j=Vx;Z3 penalty=Xx a,Zc k,Zc d Ya Wv=k-(d<k)Vi charge=Za((Yn[k]Bc[d])*L6[a]-(Yu[k]-Yu[d])*O[a])*Xi;Zc Bb=Tq,Xh lower[a]-Wv,Wv-upper[a]));Zd Y8*Um charge,-.4*scal,2.*scal)+dis*scal*Yy 1.,.24*Bb);}Vi fee=Yy penalty(u,j,i),penalty(v,Bd,j));Xb[Wi=sv(Jk*Yh-Ty(Jk-.075*Tv-local*(fee+scal*.55*abs(i-j)/N);}Jo;J1;}Ze V9 archEvery=32,archLen=5;Ze constexpr Za archStart=.29,archHeat=1.3;Kd arch(K0,RNG&r,Za U9,Us Qy=U1(N)Zr Wx&&U1(3)La)u=BADA[U1(Wx)]Y9 v=Ly[U1(32)]Vo;if(U1(3)La&&nr[u]){v=u;u=T2[U1(Yy nr[v],5))]Wu b=Kq+1,c=Vx Zr b+2>c)Lr l=Yy b,1+U1(archLen)),q=Yy N-c,1+U1(archLen)Lp U1(2))l=Up[u]Zr U1(2))q=V7[v]Y9 a=b-l,d=c+q;if(a<0||d>N)Lr lo0=Xh{b+1,Kg-4,Vu-5}),hi0=Yy{c-1,Qo+6,Vn+5}Lp hi0<lo0)Yb ll L=Ut,R=Yn[d]Bc[c],P=Uy,Q=Yu[d]-Yu[c]Y9 Ub[d-1],i=a?Z4[a-1]:N,j=d==N?N:Z4[d],f=Z4[b],t=Z4[c-1];Z0 add=Zl[i][f]+Zl[t][j]+Zl[Wi;Z0 sub=Zl[i][x]+Zl[u][f]+Zl[t][v]+Zl[y][j]Vi temp=archHeat/U9;Za Z1=0;Pivot::Pick ans;Zb h=lo0;h<=hi0;h++Ya k=Z4[h-1],z=Z4[h];Z0 A=add+Zl[k][x]+Zl[y][z],B0=sub+Zl[k][z];Ug m;T3=b;m.j=c;Ua=d-1;Je=Zc(A&Xl-Zc(B0&Xl;Jg=Zc(A Jn-Zc(B0 Jn;Jx=(Yn[h]Bc[b])*P-(Yu[h]-Yu[b])*L+(Yu[c]-Yu[h])*R-(Yn[c]Bc[h])*Q;Za K9=coins[Kh&4095]*temp;Za raw=Je*Yh*Kl-Jg*2.e-6-Jx*Zy*Xi+K9;if(raw+Zx*w.Vt(m)<=Z1)Zf Ug p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;Z3 no=[]Wp{Yb}Y9 X1=w.Vl(s,p,w.Vt(p),no)Zr X1==w.X7 Xu Xe=w.Vl(s,p2,w.Vt(p2),no)Zr Xe==w.X7 Uh Xo=Uj,1,Zy)+K9-Zx*(X1+Xe)Zr Xo<=Z1||!Y1,p)||!Y1,p2))Zf Z1=Xo;ans={m,h,X1+Xe,Xo,Xo};Vg!ans.mid)Yb Pivot::apply(s,w,ans)Zr!w.Vc)Yl Yp}Yq Drift{J8 lag[32]Yj;Zc at=Ts ema=-1;Za observe(Yt,Zc n,Za goal,Zc Kt,Za Tk,Za Q6 Ya different=0,index=at++%n;Ue Qy=Uw],v=Uv(Bd);different+=lag[index][u]!=v;lag[index][u]=v;Vg at<=n)Zd 1.;Za ratio=(different+.05*N)/(Kt+.05*N)Vi ref=(N*(1.-exp(-Tk*8192*n*.46/N))+.05*N)/(goal+.05*N)Vi rel=Um ratio/ref,.35,2.5)Zr ema<0)ema=rel;ema+=.17*(rel-ema);Zd pow(ema,Q6);}}drift;Yc anneal(Zk,X8,Hk,Za heat=V1,Za mu0=T8 Y4 heat>.5&&N>=50)K8(Vz s.G));X9 curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;V3 mode=1,Yw=4,bias=6;X9 factor=2.09,initprice=0.71,pEnd=0.747;scan=2;term=.6;Za qq=1./Tb;Jq=29000/(qq*100+.002);U4){xc[i]=0;Xr<N;++j)Lm[L1=Zc(Jq*(qq*sv(i,j)-Ty(i,j)));}Jq*=Xi;X9 live=0.874,kept=1.4,rho=.27,K6=.05;Za ema=-1;Zc hist Yj;Ue)hist[Uw]]=Uv(Bd);V3 chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Za&d:shock Qh u=(Zu(1048576)+.5)/1048576.;d=-log(-log(u));}weightR=.9;limitR=.5;pruneR=.7;scal=Uu;layers=7;recovery=2.18;nextK=30;stepK=5;Th=.34;X9 grantW=0.76,gateW=1,radiusW=1.5;V3 freq=8;caution=.6;timeoutR=17;X9 lose=2.52;invK=stepK;if(invK&&
N>=50)Ux Vi Xp=0;X9 ramp=lose*1.875,pivot=.018;V3 liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Z9<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP=5;conf=1.5;Q7=.06;rent=.05;Zh Ys adapt=N>=20,Xq=heat>0.5;if(Xq){Ji=Xj.slot=0;Wg(V7,N,1);Wg(Up,N,1);}Za Vh=0.001+38.0*Yy 0.01,Yh)Vi T0=adapt?Vh*(Xq?0.38:0.135):heat*estimateT0(s,Vb,1)Vi Tend=adapt?Vh*0.055:T0*1e-4;Za U9=V1/T0,adj=T8;long X0=Ts Xy=Zo,invDur=V1/Xh 1e-9,Zz-Xy);Yl long Uz=0,Vd=0;Zn Qt;Zp peak;Za Hc=-Z8;Zc arcs=0 Zi Zh Z3&Ql:K3)arcs+=Zc(Ql Yi);Zh Z0 Zt=N<50?0u:(4*arcs<N?6:13);V3 fq=15-mode;if(Zt)initQ(Zt);Ys Tl=Hs&&Hq<=B;if(Tl){Wg(Qt.Wb,N,4);Qt.W1 s);Qt.Wa=Hj Yd if(Kg||Qo!=Ho)Qt.Wa=Zs}Za control=V1;Zc Wn=0;X9 extra=(Hs)?initialExtraPrice(s):T8;Za Zx=T8,Zy=V1;Z3 Tm=[&](){Tl=false Zr!Ht)Zd;Z3 p=Q4(Z4)Zr X3(p)&&V0<=B)s.W1 p);Vk s=Km;Ht=0;Yl}Vi nextMerge=.625;Za reflect=.45;constexpr Za sens=.92,goalTune=1.1,startLag=.28;V9 tau=15;Ze Pivot dual;RNG pivotRng(Vb.s^0xabb195c18ULL)Zi;;Vd++Y4(Vd&255)La Qh t=Zo;tick=1+timeoutR+Zc(Vd>>10)L4*invDur;Xp=Ul;if(Tl&&Ul>=reflect&&Ul<.956&&!(Vd&16383)){reflect+=.25;mirror(s,Qt,Zt);Hc=-1e20;Z3 invert=[](Z3 Ql Ya Qn Yj;Wg(Qn,N,-1);Ue)if(Ql[i]>=0)Qn[Ql[i]]=i;copy_n(Qn,N,Ql);};invert(hist);Ym<Yy tau,drift.at);k++)invert(drift.lag[k]);Vg Tl&&Ul>=archStart&&!(Vd&(archEvery-1)))Xr<Xh 1,256/archEvery);j++)Uz+=arch(s,Qt,Vb,U9,Lx)Zr Tl&&dual.mode&&Ul>=dual.Xy&&Ul<.982&&!(Vd&(dual.every-1))&&dual.drive(s,Qt,pivotRng,U9,Lx))++Uz;if(Hs&&Ul>=.08+Wd.H9*.15)Wd.Tf(s)Zr Hs&&!(Vd&16383))K4.observe(s,Ul)Zr Hs Y4!Hr&&Ul>=net.Y3){K8(Yh);Jo;}net.save(s,Ul);Vg Hs&&Ul>=nextMerge&&Ul<.975&&!Ud){nextMerge+=.085;Zp b=Km;Za f=U8;net.solve(b,Zz,Tq,Hr-960)Lp U8>f+Wj&&U8-s.F()+Zx*Ht>(Zy-1)*(Km.Y8-Hq)*Xi){s=Km;if(Tl){Ht=0;Qt.W1 s);}}Vg N>=20&&(Vd&16383)La Y4!Vd||(Vd&Vf==0)J1;Vg Zt Y4(Vd&8191)La)updateCoalitions(s,Vb)Zr Xq&&(Vd&4095)La Qh f=s.F(Lp f>Hc){peak=s;Hc=f;Vg(Vd&Vf==0){Xj.save(peak);Hc=-Z8;}Vg(Vd&511)La Qy=Jf Vd>>8)%N);rerank(s,u);rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,Zt);fillQ((u+1)%N,Zt);Vg Xq)Zy=V1+initprice*extra*Xh T8,V1-Ul/pEnd);Yz mu0>T8)Zy=V1+mu0*Xh T8,V1-1.2*Ul);Vg Tl Qh u=Ul/stopsoft;if(u>=V1)Tm();Vk{if(Vd&&!Ht)++Wn;if(Vd&&(Vd&8191)La){control=Um control*exp(.10*(CH*.18-Wn/32.0)),.04,4.0);Wn=0 Zr!Qt.Wa&&(Vd Vo)La)Qt.adjust(s);}Zx=Vh*.075*.25*control*pow(2.0/.075,u*u);}Vg adapt&&Vd&&(Vd&8191)La Qh rate=(Uz-X0)/8192.0;Za decay=Zt&&Xq?fade:0.01;Za Tk=factor*(Zt?1.2:V1)*(Xq?0.019:0.003)*pow(decay,Ul*(1+curve*(1-Ul))*cooldown)Y9 changes=0;Ue Ya&h=hist[Uw]],v=Uv(Bd);changes+=h!=v;h=v;}Za goal=N*(1-exp(-kept*Tk*8192/N))Vi ratio=changes/(goal+.02)Zr Hs){ratio*=K4.response;if(Ul>=startLag)ratio*=goalTune*drift.observe(s,tau,goal,changes,Tk,sens);Vg ema<0)ema=ratio;ema+=(ratio-ema)*rho;Za step=Um-K6*log(.025+live*ema+(1-live)*rate/(Tk+1e-6)),-.06,.06);adj=Um adj+step,-1.8,V1);X0=Uz;}U9=V1/(T0*pow(Tend/T0,Ul)*exp(adj));}Ln=recovery/U9;Ug m;Za Wm=-1;if(Zt&&Vd%GRate==0 Y4!heatBath(Jz,U9,Zy,Tl?Zx:0,Wm))Zf}Yz Zt&&(Vb.s>>60)<(Z0)mode Y4!((Vb.s&7)?braid(Jz,Yw,bias):four(Jz,Yw,bias)))Zf}Yz Zt&&Jf Vb.s>>60))<mode+fq Y4 Wp(Vb.s>>48&15)<chance Y4!fan(Jz,U9,Lx*Yy 10,Ht),Wm))Zf}Yz!quick(Jz))Zf}Yz!propose(Jz,Zt)Uh d=Uj,1,Zy)Zr Tl Ya Te=Qt.Vt(m)Vi Jr=H5;Z3 rescue=[&](Za bump Y4 Xw||Xp<pivot)Zd;Za grant=Jr*(lose+Xp*Xp*ramp)Zr Xp>=Th+.01&&d+grant<=bump&&Jf Vb.s>>34)&15)<freq Y4 d+grant+radiusW*scal<=bump)Zd;Z3 loss=[&]Y2{if(a<0||b>=N)Zd 0.;Zc Ub
[b]Lf;Zd res[x]+Ba[y]-(e&Xl*Kl*Yh+(e Jn*Ku;}Vi opt=Xh{loss(Uc-1,Jh),loss(Ua,Uc),loss(Jh-1,Tu)});grant=gateW*grant+grantW*opt;Vg d+grant>bump&&Y1,m)){Qb=Xp>=Th?layers:0;if(Lo(s,Qt,m,d+Jr,Lx,Qb)){++Uz Zr!Ht)Yl}}}Zr d+Jr+Zx*Te<=0){rescue(0);Zf}Z3 Wc=Xx x){Zd d+Jr<=Zx*x;}Y9 Xo=Qt.Vl(s,m,Te,Wc)Zr Xo==Zn::X7||Wc(Xo)Y4!Xw&&Xp>=pivot Ya z0=Z4[Uc],z1=Z4[Jh]Y9 pay=Qt.Wa?0:Qt.Xb[Uc]*Qt.Xc(z0,Uc+Tu-Jh)+Qt.Xb[Jh]*Qt.Xc(z1,Uc);rescue(Zx*(pay-Te));}Zf Vg!(Xw==2?fourPrec(W6:Xw?K7(W6:Y1,m))Y4!Xw&&Zc(Vb.s>>50&15)<liftR&&lift(s,m,Qt,Jr,Lx,Vb)){Uz++Zr!Ht)Yl}Zf Vg!Xw)turn(s,Qt,m,Xo);Vk{Vp;Qt.Tf(s,m,Xo);}}Vk{if(d<0&&d+(H5)<=0 T1!Q8(W6)Zf Vp;}Uz++Zr!Ht&&(d>0||Tl||Zy!=V1)&&Hq<=B)Yl}Tm();Yl Wx=0;}Ze uint16_t J9 Yj Yj;Vj Vm=0;Yc buildNetEdges(Y4!Hr){Vm=0;Zd;}U4)memset(J9[i],0,sizeof(uint16_t)*N)Yx r=0;r<Hr;++r){Zh X5*Ql=net.p[r];Ym+1<Hu)J9[Ql[k]][Ql[W5]++;}Vm=Hr;}Lq Ka Y2{if(a<0||b<0||a>=N||b>=N||!Vm)Zd T8;Zd Yy V1,Za(J9[a][b])/Vm);}Yq Band{using U64=Zv;Yq Kn{U64 a,b;Kn operator&(Kn x)Kf{a&x.a,b&x.b};}Kn operator|(Kn x)Kf{a|x.a,b|x.b};}Yr mark(Zc k){(k<64?a:b)|=Qf(k&63);}Yr del(Zc k){(k<64?a:b)&=~(Qf(k&63))Wu Wz()Kf a?Xm(a):64+Xm(b)Wu pop(Y4 a Ya i=Xm(a);a&=a-1;Zd i Wu i=Xm(b)+64;b&=b-1;Zd i;}Ys has(Zc k)Kf((k<64?a:b)>>(k&63))&1 Wu Y0()Kf __builtin_popcountll(a)+__builtin_popcountll(b);}operator Ys()Kf a||b;}};Ze Kn Y5(Zc i){Zd{i<64?(Qf i)-1:Hl,i<=64?0ULL:(Qf(i-64))-1};}Ze V9 M=128,H=1<<16,W=1024,K=24;Yq Job{Zc at,to,early,late,Q9,X0,Wt,Zz;ll o,p;Kn V6,pref;};Yq Line{Kn rem,due;Zc tm,X0;Z0 hash;Za Xn;};Yq Ed{Za raw,f;Z0 code;Zc src;J8 Kb;};Yq Back{J8 father,Kb;}Y9 Yw=244,degree=15,Js=112,cap=6;Za Qc=1.;Za fee=0.188,noise=.044,alpha0=.24,disp=.12;Zc cutbin[W*(K+8)]Vi margin=.11,bins=126;Za noise0[4096]Vi wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Yj={}Y9 tries=5,land=2;Za breadth=1.04,capRange=.6,wide=1.4;Hx>select(Yt,X8 Ya n=Yy{N,126,Js/2+Zu(Js)}Lp Qi>=chance Ya Xy=Zu(N-n+1)Zr Zu(5)La)Xy=Zu(2)?0:N-n;Wg(brk,N,1);Zd{Xy,Xy+n}Wu Y0=Yy land,(n+10)/11)Vi Hd=Uu,cash Yj,Qu Yj;Zc Kv Yj,center[2]Y9 X1=N,Xe Q1 i=1;i<N;i++Ya a=Uw-1],b=Uw]Vi ev=sv(Qq*Yh-Ty(Qq;cash[i]=(ev-grip*(res[a]+Ba[b]))/Hd+mix*(Vm?Ka(Qq:Wd.strength(Qq);Kv[i-1]=i;}cash[0]=.5;Za g=1.e6;Zc Wz=Zu(N),Xv=Zu(N)Yx r=0;r<tries;r++Ya i=1+Zu(Ho),a=Uw-1]Y9 num=Yy J6[a],14)Zr!num Xu u=X6[a][Zu(num)]Y9 j=Kq Zr!j||abs(j-i)<n/6||abs(j-i)>capRange*N Uh b=cash[i]+cash[j]+(res[a]+Ba[u]-sv(a,u)*Yh+Ty(a,u))/Hd;if(b<g)Wz=i,Xv=j,g=b;}center[0]=Wz;center[1]=Xv;Za fuzz=wobble*(.5+Qi)Vi w=wide*Yy N,Xh n,Zc(n*(1+Qi))))Yx i=1;i<N;++i Ya d=N;Xr<Y0;j++)d=Yy d,abs(i-center[j]))Vi z=(d*Y0-.42*n)/w;Za near=z;Qu[i]=near+breadth*cash[i]-fuzz*shock[Va Vo];brk[i-1]=0;}J7(Kv,Kv+n-1,Kv+Ho,[&]Y2{Zd Qu[a]<Qu[b];});Ym<n-1;k++Ya i=Kv[k];X1=Yy i,X1);Xe=Xh i,Xe);brk[i-1]=1;}X1=Tq,X1-1);Xe=Yy N,Xe+1)Zr X1<n/6)X1=0;if(N-Xe<n/6)Xe=N;Zd{X1,Xe}Wu He=0,tab[H]={},loc[H],own Yj,Jb[M],Uq;Z0 Wl[M]Vi Xn[M][M],share[M],Q7[M],V2,Hd;ll po[M],pp[M]Y9 pi[M];Job Kb[M];Ed pool[W*(K+8)];Line Xz[W],after[W];Back route[M][W];Band(){RNG gen(212733)Zi Z3&x:Wl)x=gen.Y3();}Za w Y2 Zh{Zj e=Zl[a][b];Zd(e&Xl*V2-(e Jn*Ku;}Yr prepare(Yt,X8,Zc l,Zc r,Ys T9){Hd=Uu;V2=Yh*Kl;Zc m=0;Wg(own,N,-1)Yx i=l;i<r;Ya j=Bd;Y7 j<r&&!brk[j-1])++j;Job&z=Kb[m++];z.at=i;z.to=j;i=j;}Uq=m;if(T9)Tg(Kb,Kb+m);po[0]=pp[0]=pi[0]=0;Z9<m;i++Lc&z=Kb[i]Y9 a=z.at,b=z.to;Zc low=0,Hc=N;Wq Qy=X2;own[u]=i;low=Xh low,Kg-k+a);Hc=Yy Hc,Qo-k+a);}z.Wt=b-a;z.early=T9?r-Hc-z.Wt:low-l;z.late=T9?r-low-z.Wt:Hc-l;z.o=Ut;z.p
=Uy Zr T9)Qm(z.o,z.p);z.Q9=Z4[T9?b-1:a];z.X0=Z4[T9?a:b-1];po[Bd]=po[i]+z.o;pp[Bd]=pp[i]+z.p;pi[Bd]=pi[i]+z.Wt;Jb[i]=i;}sort(Jb,Jb+m,L2){Zd Kb[i].late<Kb[j].late;});Z9<m;i++)Kb[Jb[i]].Zz=i;Zc Vt=l?Z4[l-1]:N,Y3=r<N?Z4[r]:N;Kb[m].X0=T9?Y3:Vt;Kb[m].Q9=T9?Vt:Y3;Z3 arc=[&]Y2{Zd T9?w(b,a):w(Qq;}Yx Ui<=m;a++Qy=Kb[a].X0,b=a==m?0:a+1,v=Kb[b].Q9;Za z=arc(Jk;Q7[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(T9?Ba[u]-res[v]:res[u]-Ba[v]))+alpha0*(T9?Ba[u]:res[u]));}Z9<=m;i++){Job&d=Kb[i];d.pref={};d.V6={}Zr i<m)V8=d.at;k<d.to;k++Jw=X2 Yx a:(T9?K3[v]:Vy)H6 own[a]>=0&&own[a]!=i)d.V6.mark(own[a]);}Za Qk[K]Y9 nn=0,ind[K]Y9 k=i==m?0:Bd;Xr<=m;j++Qh Vl=arc(d.X0,Kb[j].Q9)-Q7[j]+share[j?j-1:m]-share[i];Xn[L1=Vl/Hd;if(Vm&&j!=m&&j!=i&&j!=k Qh ns=T9?Ka(Kb[j].Q9,d.X0):Ka(d.X0,Kb[j].Q9)Zr ns>0.01)Vl+=0.12*Hd*ns;Vg j==m||j==i||j==k Uh z=Vl-disp*Hd*(.014*abs(pi[k]-pi[j])+.2*Yy 4,Xh{0,Kb[j].early-pi[k],pi[k]-Kb[j].late}))Lp nn==degree&&Qk[nn-1]>=z Xu t=Yy nn,degree-1);Y7 t&&Qk[t-1]<z)Qk[t]=Qk[t-1],ind[t]=ind[t-1],--t;Qk[t]=z;ind[t]=j;nn=Yy nn+1,degree);}Xr<nn;j++)d.pref.mark(ind[j]);}}Yr scan(Zk,X8,Zc l,Zc r,Ys T9,Za Tj){prepare(s,Vb,l,r,T9)Y9 m=Uq;Line*x=Xz,*y=after;x[0]={Y5(m),Y5(m),0,m,0,0}Y9 n=1,Z1=-1,ix=Ts Hc=1.e-12,low=-1.;Zc owner=0,id0=-1;Za ev=fee*Hd*(.4+1.2*Qi),eta=noise*Hd*1.7*Qi Vi inv=Qc*Xi/Hd;ev/=Hd;eta/=Hd;Z9<4096;i++)noise0[i]=eta*shock[Va Vo];Ym<m&&n;k++Y4!(k&3)&&Zo>Tj)Xf Zc num=0;He++Y9 counts[256]={}Vi floor=low-margin;Kn suffix={~Y5(k+1).a&Y5(m).a,~Y5(k+1).b&Y5(m).b}Yx j=0;j<n;j++Lc&t=x[j];Kn a=t.rem;Zc w=Jb[t.due.Wz()],expires=Kb[w].late,at=t.tm;if(expires<at Xu v=t.X0;Kn heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Y9 gaps=heads.Y0();Kn Kw=(heads|Kb[v].pref)&a;Zc base=heads.Wz(Lp base+1<m&&a.has(base+1))Kw.mark(base+1)Zr expires==at)Kw={},Kw.mark(w);Y7 Kw Ya i=Kw.pop();Z3&z=Kb[i]Zr z.early>at||z.late<at||(i!=w&&expires<at+z.Wt)||(z.V6&a)Xu g=gaps+Zc(i&&a.has(i-1))+Zc(a.has(Bd))-1;if(g>cap)Zf ll C=0;if(i!=base){Kn b=a&Y5(i);Y7 b Qy=b.Wz()Y9 e;if(u<64){U64 U7=(~b.a)&(Hl<<u)Zr U7){e=Xm(U7);b.a&=(Hl<<e)Tt{e=64;b.a=0;}}Vk{U64 U7=(~b.b)&(Hl<<(u-64));e=64+Xm(U7);b.b&=(Hl<<(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Za d=t.Xn+Xn[v][i]-C*inv;Kn tail=a;tail.del(i)Zr tail.a==suffix.a&&tail.b==suffix.b Qh Y8=d+Xn[i][W5 Zr Y8>Hc)Hc=Y8,Z1=k,owner=j,id0=i;}Z0 h=t.hash^Wl[i]Y9 b=(h+Wl[i]*13585u)Lb;Za fit=d-ev*g+noise0[Va&4095]Zr fit<floor&&n>Yw/2&&h!=0 Xu e;if(tab[b]==He&&pool[loc[b]].code==h&&pool[loc[b]].Kb==i){e=loc[b]Zr d<=pool[e].raw)Zf counts[cutbin[e]]--Tt tab[b]=He,loc[b]=e=num++Y9 bin=84+Zc(Um(fit-low)*bins,-84.,171.));counts[bin]++;cutbin[e]=bin;pool[e]={d,fit,h,j,(J8)i};}}Zc cap=Yw,Hf=255;Y7 Hf>0&&cap>counts[Hf])cap-=counts[Hf--]Zr num>=Yw)low+=(Hf-84)/bins;Vk low=Xh-2.5,low-.2);n Q1 Ui<num&&n<Yw;a++Ya b=cutbin[a]Zr b<Hf||(b==Hf&&--cap<0)Xu j=n++;Z3&c=pool[a]Y9 i=c.Kb;Z3&z=Kb[i];Z3&t=y[j];t=x[c.src];route[k][j]={(J8)c.src,(J8)i};t.Xn=c.raw;t.rem.del(i);t.due.del(z.Zz);t.tm+=z.Wt;t.X0=i;t.hash=c.code;}Qm(x,y);Vg Z1>=0 Ya ids[M];ids[Z1]=id0;ix=owner;V8=Z1-1;k>=0;k--Lc z=route[k][ix];ids[k]=z.Kb;ix=z.father;}Z3 p=Z4;Zc a=T9?r-pi[Z1+1]:l;Ym<=Z1;k++Lc&z=Kb[ids[T9?Z1-k:k]]Yx j=z.at;j<z.to;j++)p[a++]=Z4[j];Vg!X3(p))Zd;if(V0>B)Qc=Yy 32.,Qc*1.35);Vk{Qc=Xh 1.,Qc*.91)Zr scoreF(p)>s.F()+1.e-12)s.W1 p),Yl}}}Yr apply(Zk,X8,Za Tj){Y7 Zo<Tj Lc[l,r]=select(s,Vb)Y9 a=r-l;scan(s,Vb,l,l+a,Zu(2),Tj);}}};Yc polish(Zk,Hk){Z7>firstSucc(N),lastPred(N);Ys Hg=Hj Y7 Hg
Be){Hg=Zs Zb Ui<N Be;a++)Zb Wt=1;Wt<=4;Wt++)Zb dir=0;dir<2;dir++)Zb d=1;d<N;d++){Ug m;Xw=0;if(dir==0){T3=a+Wt;Ua=Jh+d-1 Tt{Jh=a;Ua=a+Wt-1;Uc=a-d;Vg Uc<0||Ua>=N||Jh>Ua)Xf Wr Zr Uj,1)>Wj&&Q8(W6){Vp;Hg=Hj}Vg Zo>=Zz)Xf U4 Ya fs=N,lp=-1;Zb v:K3[Uw]])fs=Yy fs,Vx)Yx u:V6[Uw]])lp=Xh lp,Kq);firstSucc[i]=fs;lastPred[i]=lp;}Zb Ui+2<N Be;++a Ya x=Z4[a],cMax=Yy{Ho,hi[x],firstSucc[a]-1})Yx c=a+2;c<=cMax;++c Ya y=Z4[c]Zr lo[y]>a||lastPred[c]>=a)Zf Ug m{};Xw=1;T3=-1;Ua=c;deltaSwap(W6 Zr Uj,1)>Wj&&Tc(W6){Vp;Hg=Hj Xf}}}}Yl}Yc considerRoute(Zp&Qd,Qz&Wk){Zp Qe;Qe.W1 Wk);Ys improves=Qd.Y8>B?Qe.Y8<Qd.Y8:Qe.Y8<=B&&Qe.F()>Qd.F()+Wj;if(improves&&X3(Wk)){Qd=Lu(Qe);Yv(Qd);}}Yc mergeChains(Zk,X8,Zc X1,Zc Xe,Za Hh){Yq Chain{Z7>jobs,required;Zg<ll>We{0};}Ur[2];Z7>color(N,-1),Qk(N,0)Y9 X4=0;V3 run=1+Zu(6)Yx k=X1;k<Xe;Ya Tj=Yy Xe,k+1+Zu(run))Zi;k<Tj;++k Jw=X2;Chain&c=Ur[X4];color[v]=X4;c Qg.Kz;Qk[v]=Zc(c Qg Yi);c.We.Zm c.We.Hn+Kp);}X4^=1;Vg T4.Xd)Zd;Zb d=0;d<2;++d)Zb v:Ur[d]Qg Ya need Q1 u:Vy)if(color[u]==1-d)need=Xh need,Qk[u]);Ur[d].required.Zm need);}V3 n0=Ur[0]Qg Yi,n1=T4 Yi,Tn=2*(n1+1);X9 Xk=-1e100;Lt>dp((n0+1)*Tn,Xk);Zg<Z0 char>Qw(dp Yi,0);V3 Vt=Uv(X1-1),after=Uv(Xe);X9 gainWeight=Vz s.G);Z3 arc=Xx u,W7 gainWeight*sv(Jk V5(Jk;};dp[0]=dp[1]=0;Z9<=n0;++i)Xr<=n1;++j Ya Wf=i*Tn+2*j,k=X1+i+j;if(dp[Wf]==Xk&&dp[Wf+1]==Xk Xu prev0=i?Ur[0]Qg[i-1]:Vt,prev1=j?T4[j-1]:Vt;ll Lh=L0+Yn[X1]+Ur[0].We[i]+Ur[1].We[j]Yx d=0;d<2;++d Ya h=d?j:i,other=d?i:j;Zh Chain&c=Ur[d]Zr h==Zc(c Qg Yi)||c.required[h]>other Xu v=c Qg[h]Zr k<Vu||k>Vn Uh f0=dp[Wf]+arc(prev0,v),f1=dp[Wf+1]+arc(prev1,v)Y9 dest=d?Wf+3:Wf+Tn;dp[Ls=Xh f0,f1)-Hh*Za(Lh*Vv)/B;Qw[Ls=f1>f0;}}Zc i=n0,j=n1,off=i*Tn+2*j;Zc d=dp[off+1]+arc(T4.Hn,after)>dp[off]+arc(Ur[0]Qg.Hn,after);Z7>p=Z4;V8=Xe-1;k>=X1;--k Ya Qn=Qw[i*Tn+2*j+d];Ko=d?T4[--j]:Ur[0]Qg[--i];d=Qn;}Un;}Yc Hi(Zk,X8,Zc Yw,Zc maxRun,Za Hh,Hk){Yq Unit{Zc begin,end,earliest,latest;ll We,Zy;};Zg<Unit>Uq;Z7>owner(N)Uf Ya b=Yy N,a+1+Zu(maxRun));Unit u{a,b,0,N,Ut,Uy}Yx h=a;h<b;++h Jw=Z4[h];owner[v]=Uq Yi;u.earliest=Xh u.earliest,Vu-(h-a));u.latest=Yy u.latest,Vn-(h-a));}Uq.Zm u);a=b;}V3 n=Uq Yi;Yw=Yy Yw,n);V3 masks=1<<(Yw-1),Js=2*Yw,Wy=masks*Js;X9 Xk=-1e100;Z7>needed(n*Yw,0)Yx Xz=0;Xz<n;++Xz)Zb t=0;t<Yw&&Xz+t<n;++t){Zh Unit&u=Uq[Xz+t]Yx h=u.begin;h<u.end;++h)Zb p:V6[Z4[h]]Ya idx=owner[p]Zr idx>=Xz&&idx!=Xz+t)needed[Xz*Yw+t]|=1<<(idx-Xz);}}X9 V2=Vz s.G);Lt>link(n*(4*Yw+1))Yx Ui<n;++a)Zb b=Tq,a-2*Yw);b<Yy n,a+2*Yw+1);++b Ya x=Z4[Uq[a].end-1],y=Z4[Uq[b].begin];link[a*(4*Yw+1)+2*Yw+b-a]=V2*sv(x,y)V5(x,y);}Lt>dp(Wy,Xk),Y3(Wy);Zg<Z0 J8>back((n+1)*Wy);Z7>Y0(masks),advance(1<<Yw)Yx m=1;m<masks;++m)Y0[m]=Y0[m>>1]+(m&1)Yx m=1;m<(1<<Yw);++m)advance[m]=(m&1)?1+advance[m>>1]:0;dp[Yw-1]Q1 Jc=0;Jc<n;++Jc Y4(Jc&7)La&&J0;fill(Y3.Yk,Y3.Qp,Xk)Yx m=0;m<masks;++m Ya Xz=Jc-Y0[m]Zr Xz<0||Xz>=n Xu Jd=m<<1;if(n-Xz<Yw&&(Jd>>(n-Xz))Xu Wv=Uq[Xz].begin;ll Lh=L0+Yn[Wv]Yx U7=Jd;U7;U7&=U7-1){Zh Z3&u=Uq[Xz+Xs(U7)];Wv+=u.end-u.begin;Lh+=u.We Wu Jt=((1<<Yy Yw,n-Xz))-1)&~Jd Zi;Jt;Jt&=Jt-1 Ya t=Xs(Jt),b=Xz+t Zr(needed[Xz*Yw+t]&~Jd)||Wv<Uq[b].earliest||Wv>Uq[b].latest Xu combined=Jd|(1<<t),Ja=advance[combined],dest=(combined>>(Ja+1))*Js+Yw+t-Ja;Za Z1=Xk;Zc Q7 Q1 z=0;z<Js;++z Qh Qu=dp[m*Js+z]Zr Qu==Xk Xu a=Xz+z-Yw;if(a>=0)Qu+=link[a*(4*Yw+1)+2*Yw+b-a]Zr Qu>Z1){Z1=Qu;Q7=m*Js+z;}Vg Z1==Xk)Zf Z1-=Hh*Za(Lh*Uq[b].Zy)/B;if(Z1>Y3[Ls){Y3[Ls=Z1;back[(Jc+1)*Wy+Ls=Q7;}}}dp.Qm(Y3)Wu z=max_element(dp.Yk,dp.Yk+Js)-dp.Yk Zr dp[z]==Xk
)Zd;Z7>p(N)Y9 end=N;Zb Jc=n;Jc>0;--Jc Ya Xz=Jc-Y0[z/Js],idx=Xz+z%Js-Yw;Zh Z3&u=Uq[idx];end-=u.end-u.begin;copy(Lw+u.begin,Lw+u.end,p.Yk+end);z=back[Jc*Wy+z];}Un;}Yc exactBudget(Zk Y4 N>18||Hq<=B)Zd;T7,L0),Z1(W0,B+1);Zg<Z0 char>Qw(W0);Z7>need(N,0)Jj)Zb p:Vy)Jl|=1<<p;Z1[0]Q1 Vq=0;Vq<W0;++Vq Y4 Vq)Lh[Vq]=Lh[Vq&(Vq-1)]+O[Xs(Vq)]Zr Z1[Vq]>B Xu Wv=Qx(Vq)Yx X1=(W0-1)^Vq;X1;X1&=X1-1 Jw=Xs(X1)Zr(Jl&~Vq)||Wv<Vu||Wv>Vn)Zf ll Y8=Z1[Vq]+Lh[Vq]*Ws Y9 dest=Vq|Bf Zr Y8<Z1[Ls){Z1[Ls=Y8;Qw[Ls=v;}}Vg Z1.Hn<=B){Z7>p(N)Y9 Vq=W0-1;V8=Ho;k>=0;--k){Ko=Qw[Vq];Vq^=1<<Ko;}s.W1 p);Yl}}Yc exactBitmaskDP(Zk,Hk Y4 N<2||N>15||J0;T7,L0)Yx m=1;m<W0;++m)Lh[m]=Lh[m&(m-1)]+O[Xs(m)];Z7>need(N,0)Jj)Zb u:Vy)Jl|=1<<u;Z3 Jm>{X9 NEG=-1e100;Lt>dp(Zq)W0*N,NEG);Zg<uint8_t>par(Zq)W0*N,255)Vi cw=Zy*Xi;Ke H6!Jl&&Vu==0)dp[Zq)Bf*N+v]=-cw*Hm(L0*Ws)Yx m=1;m<W0;++m Y4(m&1023)La&&J0{}Y9 Wv=Qx(m)Zr Wv>=N)Zf ll c=Lh[m];X9*Ql=&dp[Zq)m*N]Yx U7=((W0-1)^m);U7;U7&=U7-1 Jw=Xs(U7)Zr(Jl&~m)||Wv<Vu||Wv>Vn Uh costTerm=cw*Hm(c*Ws),J5=NEG;Zc bestU=-1;Zb ub=m;ub;ub&=ub-1 Qy=Xs(ub)Vi Qu=Ql[u]Zr Qu<=-1e90 Uh nv=Qu+V2*sv(Jk V5(Jk-costTerm;if(nv>J5){J5=nv;bestU=u;}Vg bestU>=0){Zw idx=Zq)(m|Bf)*N+v;if(J5>dp[idx]){dp[idx]=J5;par[idx]=(uint8_t)bestU;}}}}Zc bestLast=-1;Za bestVal=NEG;Ke Qh Qu=dp[Zq)(W0-1)*N+v]Zr Qu>bestVal){bestVal=Qu;bestLast=v;}Vg bestLast<0)Zd{};Z7>p(N)Y9 m=W0-1,W9=bestLast;V8=Ho;k>=0;--k){Ko=W9;Zc Qn=par[Zq)m*N+W9];m^=(1<<W9);W9=Qn;}Zd p;}Vi Zy=V1;Zb iter=0;iter<5 Be;++iter Qh V2=Vz(Ud?s.G:Km.G));Z3 p=Q3=V0;Lg,0.5*(V1+Zy));}}Kd smallSearch(Zk,Hk){Z7>Wk(N),need(N)Jj)Zb u:Vy)Jl|=1<<u;Z0 visits=0;Ys stopped=Zs Z3 dfs=[&](Z3&&self,Zc k,Zc Vq,ll Lh,ll Y8,Za g,Za e)->Yr{if((++visits&4095)La&&Zo>=Zz)stopped=Hj if(stopped||Y8>B)Zd;if(k==N Qh f=logq(g)-Za(Y8)/B-0.002*e;if(f>U8){s.W1 Wk);Yl}Zd;}Ke H6!(Vq&Bf)&&Vn<k)Zd;Ke Y4(Vq&Bf)||(Jl&~Vq)||Vu>k Xu X0=k?Wk[k-1]:-1;Wk[k]=v;self(self,k+1,Vq|Bf,Lh+Kp,Y8+Vv*Lh+POUT[v]*Kp,g+sv(X0,v),e+rv(X0,v));}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;}Yc exactWindowDP(Zk,Hk Y4 N<=15||J0;Zg<Z7>>C(N+1);Zg<ll>forcedO(N+1,L0)Y9 maxC=0;Ym<=Hu){Ke Y4 Vn<k)forcedO[k]+=Kp;Yz Vu<k&&Vn>=k)C[k].Kz;}maxC=Xh maxC,Wp C[k]Yi)Zr maxC>20)Zd;}Zg<Z7>>bitOf(N+1,Z7>(N,-1));Ym<=Hu)Zb Hy<Wp C[k]Yi;++b)Hw[C[k][b]]=b;Z3 Jm>{Yq St{Zj Vq;X5 X0;Za Qu;Zc Qw;};Zg<Zg<pair<X5,X5>>>Hb(N+1);Zg<Zg<St>>lay(2);lay[0].Zm{0u,-1,T8,-1});V9 HSIZE=1<<20,MAX_ST=24000;Zg<Zv>hkey(HSIZE,Hl);Z7>hval(HSIZE,-1),To;To.reserve(16384);Ym<Hu Y4(k&7)La&&J0{}Y9 mustBitMask=0,Ju=-1;Z7>elig;Ke)if(Vu<=k&&Vn>=k){elig.Kz Zr Vn==k Y4 Hw[v]>=0)mustBitMask|=1<<Hw[v];Vk Ju=v;}}Zc szK=Wp C[k]Yi,nextBit[22]Yx Hy<szK;++b)nextBit[b]=bitOf[W5[C[k][b]];Yq EI{Zc v,ob,nb;Zj preq;};Zg<EI>einf;Zb v:elig){Ys blk=Zs Zj preq Q1 u:Vy Y4 Qo<k Xu bu=Hw[u]Zr bu>=0)preq|=1u<<bu;Vk{blk=Hj Xf}Vg!blk)einf.Zm{v,Hw[v],bitOf[W5[v],preq});}Z3&curL=lay[k&1];Z3&Jv=lay[!(k&1)];Jv.clear()Yx Wv:To){hkey[Wv]=Hl;hval[Wv]=-1;}To.clear()Yx si=0;si<Wp curL Yi;++si){Zh St&st=curL[si];Zj missM=Ky mustBitMask&~st.Vq;Zc nMiss=Qx(missM)+(Ju>=0?1:0)Zr nMiss>1)Zf ll Lh=forcedO[k];Zj mm=st.Vq,proj=0;Y7 mm Ya b=Xs(mm);mm&=mm-1;Lh+=O[C[k][b]]Y9 nb=nextBit[b]Zr nb>=0)proj|=1u<<nb;}for(Zh Z3&ei:einf Jw=ei.v;if(ei.ob>=0&&((st.Vq>>ei.ob)&1u)T1 nMiss==1 Y4 Ju>=0 Y4 v!=Ju)Zf}Yz ei.ob<0||!((missM>>ei.ob)&1u))Zf Vg(ei.preq&~st.Vq)!=0)Zf Zj nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Vi lk=st.X0>=0?(V2*sv(st.X0,v)V5(st.X0,v)):T8;Za nv=st.Qu+lk-Zy*Za(Lh*Ws)*Xi;Zv Wl=((Zv)nm<<10)|(Zv)(v+1)Y9 h=Jf Wl*0x9e3779b97f4a7c15ULL
)>>(64-20));Y7 hkey[h]!=Hl&&hkey[h]!=Wl)h=(h+1)&(HSIZE-1)Zr hkey[h]==Hl){hkey[h]=Wl;hval[h]=Wp Jv Yi;To.Zm h);Jv.Zm{nm,(X5)v,nv,si})Tt{Zc ix=hval[h]Zr nv>Jv[ix].Qu){Jv[ix].Qu=nv;Jv[ix].Qw=si;}}}Vg Jv.Xd)Zd{}Zr Jv Yi>MAX_ST){J7(Jv.Yk,Jv.Yk+MAX_ST,Jv.Qp,[](Zh St&a,Zh St&b){Zd a.Qu>b.Qu;});Jv.U6(MAX_ST);}Hb[W5.reserve(Jv Yi)Zi Z3&v:Jv)Hb[W5.emplace_back(v.X0,v.Qw);}Z3&fin=lay[N&1]Zr fin.Xd)Zd{}Y9 bi Q1 i=1;i<Wp fin Yi;++i)if(fin[i].Qu>fin[bi].Qu)bi=i;Z7>ord(N)Y9 ci=bi;V8=N;k>=1;--k){ord[k-1]=Hb[k][ci].Wz;ci=Hb[k][ci].Xv;}Zd ord;}Vi Zy=V1;Zb it=0;it<5 Be;++it Qh V2=Vz(Ud?s.G:Km.G));Z3 p=Q3=V0 Vi prevBest=U8;Lg,0.5*(V1+Zy));Yz it>=1&&fabs(U8-prevBest)<Wj)Xf}}Zc main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;X9 TL=atof(envs("ROUTE_TL","4.75"));SOFTB=atof(envs("ROUTE_SOFTB","2.0"));RNG Vb(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);readAll();N=Wp Xt;L0=Xt;B=Xt;Qv.U6(N);O.U6(N);L6.U6(N);POUT.U6(N);Qsum=0;Ue){Qv[i]=readReal();O[i]=Xt;L6[i]=Xt;POUT[i]=Xt;Qsum+=Qv[i];anchorCost+=L6[i]*L0+O[i]*POUT[i];}SR.assign(Zq)N*N,0)Ki<Zq)N*N;i++)SR[i]=Yy readMilli(),100000u)Ki<Zq)N*N;i++)SR[i]|=Yy readMilli(),1000u)<<17;Zc M=Wp Xt;K3.W3,{});V6.W3,{})Yx e=0;e<M;e++Qy=Wp Xt-1,v=Wp Xt-1;K3[u].Kz;Vy.Zm u);}lo.U6(N);hi.U6(N);Ue){lo[i]=Wp Xt-1;hi[i]=Wp Xt-1;}U=Qsum+100.0*(Ho);Xi=V1/Hm B;propagateWindows();Ue)data0[i]={Zc(O Lz,Tw}Vi maxRowS Q1 Ui<N;a++Qh m Q1 Hy<N;b++)m=Xh m,sv(Qq);maxRowS+=m;}Tb=Xh V1,Qsum+0.7*maxRowS);toll=.15;slotPrices();K8(V1/Tb);U0;Zg<pair<string,Z7>>>Q5;Z7>edf=Kx[](Zc,W7 Vs(v);}Lp edf.Xd||!X3(edf)){V4 none(N,0);edf.clear();edfFrom(none,0,&edf);}Q5.Zm{"edf",edf}Lp N>1)Q5.Zm{"sidney",Q4(sidneyOrder(Yy TL*0.14,Zo+0.55)))}Lp N>1)Q5.Zm{"nn",Kx[](Zc X0,W7 X0<0?1e-9*Vs(v):wEdge(X0,v);})})Vi Qs=0;if(N>1&&N<=600)Q5.Zm{"cc",Q4(cycleCoverPath(Qs))}Lp N>10)jointSeeds(Q5,Vb,TL*0.13);Zp W9;Ys have=Zs Za bestSeedF=-Z8;ll Wh=numeric_limits<ll>::Xh)Zi Z3&[name,p]:Q5 Y4!X3(p))Zf ll c=V0 Vi f=scoreF(p);Ys better=!have||(c<=B&&(Wh>B||f>bestSeedF))||(c>B&&Wh>B&&c<Wh)Zr better){W9.W1 p);have=Hj bestSeedF=f;Wh=c;}Vg!have Y4!X3(edf))Zd 1;W9.W1 edf);}Yv(W9);Ys exact=N<=10&&smallSearch(W9,TL*0.8)Zr N>=2&&!exact){exactBudget(W9)Zr N<=15)exactBitmaskDP(Bg 0.30,Zo+0.6));Vk exactWindowDP(Bg 0.25,Zo+0.45)Lp W9.Y8>B){Hi(W9,Vb,7,1,1e10,TL*0.2)Yx Jp=0;Jp<8&&W9.Y8>B&&Zo<TL*0.18;++Jp)mergeChains(W9,Vb,0,N,1e6)Yx restart=0;W9.Y8>B&&Zo<TL*0.96;++restart){Zp Tp=W9;if(restart%3==1){Zh Z3&p=Q5[Zu(Q5 Yi)].Xv;if(X3(p))Tp.W1 p);}budgetPhase(Tp,Vb,Yy TL*0.96,Zo+TL*0.065)Lp Tp.Y8<W9.Y8)W9=Lu(Tp)Zr W9.Y8>B)Hi(W9,Vb,7,1+Zu(5),1e10,TL*0.96);}}Yv(W9);{Zc mobility=0;U4)mobility+=hi[i]-lo[i]Vi cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;anneal(W9,Vb,TL*(N<50?.962:cutoff),.7);W9=Ud?W9:Km;if(N>=50&&!Ud Qh tm=Zo Zr Hr)net.solve(Bg.945,tm+TL*0.05));buildNetEdges()Vi preBF=U8;Ze Band w;w.apply(W9,Vb,TL*.98)Zr Hr&&U8>preBF+Wj&&Zo<TL*.990){W9=Km;net.solve(Bg.992,Zo+TL*0.015),Tq,Hr-960));}}}Zp s=Ud?W9:Km;polish(s,TL*0.994)Zr!Ud&&Zo<TL){s=Km;polish(s,TL);}}Qz&out=Ud?W9.p:Km.p;string buf Qj){buf+=to_string(out[mirrored?Ho-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;}
