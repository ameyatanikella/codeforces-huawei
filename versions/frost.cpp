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
#define Zf )continue;
#define Zg continue;
#define Zh vector
#define Zi const
#define Zj ;for(
#define Zk uint32_t
#define Zl State&s
#define Zm junction
#define Zn push_back(
#define Zo WindowPenalty
#define Zp elapsed()
#define Zq State
#define Zr ;if(
#define Zs (size_t
#define Zt false;
#define Zu shortlist
#define Zv rng.range
#define Zw uint64_t
#define Zx size_t
#define Zy price
#define Zz deadline
#define Z0 pressure
#define Z1 unsigned
#define Z2 best
#define Z3 range
#define Z4 auto
#define Z5 s.p
#define Z6 Zb v=0;v<N;
#define Z7 Ze inline
#define Z8 Zh<Zc
#define Z9 numeric_limits<Za>::infinity()
#define Ya Zb i=0;i
#define Yb ){Zc
#define Yc Ze void
#define Yd Zd Zt
#define Ye Zb u=0;u<N;u++)
#define Yf Zb u=0;u<N;u++
#define Yg s.invQG
#define Yh Zl,Zi Move&m
#define Yi s.pos
#define Yj offerBest(s);
#define Yk .size()
#define Yl [505]
#define Ym begin()
#define Yn Zb k=0;k
#define Yo s.PO
#define Yp Zb u=0;u<N;
#define Yq void
#define Yr precedenceBlock(s
#define Ys offerBest
#define Yt Zd true;
#define Yu struct
#define Yv bool
#define Yw Zi Zl
#define Yx s.PP
#define Yy else if(
#define Yz width
#define Y0 ;Zb
#define Y1 min(
#define Y2 count
#define Y3 (Zc a,Zc b)
#define Y4 next
#define Y5 prefix
#define Y6 ){if(
#define Y7 while(IN[IP]>='0'&&IN[IP]<=
#define Y8 while(
#define Y9 ;Zc
#define Xa sizeof(Zc)
#define Xb BEST.p.empty()
#define Xc cost
#define Xd empty()
#define Xe Zo::distance
#define Xf right
#define Xg break;
#define Xh weight
#define Xi Yb a=m.a,b=m.b,c
#define Xj max(
#define Xk validOrder
#define Xl recent
#define Xm impossible
#define Xn 524287)
#define Xo INV_B
#define Xp __builtin_ctzll
#define Xq value
#define Xr distance
#define Xs diff
#define Xt mainPass
#define Xu Zb j=0;j
#define Xv __builtin_ctz
#define Xw readInt()
#define Xx second
#define Xy start
#define Xz front
#define X0 last
#define X1 left
#define X2 Z5[k]
#define X3 side
#define X4 fraction
#define X5 Zf Zc
#define X6 m.type
#define X7 applyMove(s,m)
#define X8 int16_t
#define X9 preferred
#define Va forbidden
#define Vb RNG&rng
#define Vc total
#define Vd Zi Za
#define Ve rng
#define Vf iters
#define Vg 131071)
#define Vh ;Za
#define Vi }if(
#define Vj scale
#define Vk Ze Za
#define Vl Ze Zc
#define Vm else
#define Vn delta
#define Vo netEdgeTotal
#define Vp [&](Zc
#define Vq .001+38*Y1.01,Yg)
#define Vr &65535
#define Vs mask
#define Vt >>17)
#define Vu hi[v]
#define Vv smithRatio
#define Vw before
#define Vx lo[v]
#define Vy PIN[v]
#define Vz deltaF(s,m
#define V0 Yi[v]
#define V1 Ve.Y4()
#define V2 pred[v]
#define V3 1.0/Xj 1.0,Qsum+
#define V4 fullCost(p)
#define V5 1.0
#define V6 slope
#define V7 Zi Zc
#define V8 Zh<char>
#define V9 -0.002*rv
#define Ua pred
#define Ub Move
#define Uc coalFwd
#define Ud Zb k
#define Ue constexpr Zc
#define Uf x=Z5[a],y=Z5
#define Ug prevDepth
#define Uh m.c
#define Ui Z6 v++)if
#define Uj Ya<N;i++
#define Uk Y0 a=0;a<N;
#define Ul multiplier
#define Um Zf Za
#define Un a=0;a
#define Uo (IN[IP++]-'0')
#define Up frac
#define Uq clamp(
#define Ur considerRoute(s,p)
#define Us dGi;s.Ei+=m.dEi;s.syncGE(
#define Ut coalBwd
#define Uu units
#define Uv chain
#define Uw Z6++v
#define Ux m.a
#define Uy Za Zy,Za Z0
#define Uz Yo[b]-Yo[a]
#define U0 fill_n
#define U1 s.at
#define U2 Z5[i
#define U3 prepareIncoming()
#define U4 Yx[b]-Yx[a]
#define U5 accepted
#define U6 init(
#define U7 makeCandidates()
#define U8 r.Z3
#define U9 IN[IP]==
#define Wa v:succ[u]
#define Wb Ya<N;++i
#define Wc resize
#define Wd bits
#define We BEST_F
#define Wf invT
#define Wg reject
#define Wh memory0
#define Wi tokens
#define Wj offset
#define Wk bestSeedCost
#define Wl u][v]
#define Wm 1e-12
#define Wn order
#define Wo key
#define Wp carry
#define Wq feasibleSamples
#define Wr Z7 Yv
#define Ws (Zc)
#define Wt Ud=a;k<b;k++
#define Wu deltaBlock(s,m)
#define Wv Vy+O[v]*POUT[v]
#define Ww len
#define Wx ;}Zc
#define Wy pos
#define Wz cur
#define W0 depth
#define W1 BADN
#define W2 cells
#define W3 first
#define W4 size
#define W5 >>32)
#define W6 ){Za
#define W7 assign(N
#define W8 k+1]
#define W9 s,m)
#define Qa Zc v){Zd
#define Qb Xc+=m.dC;s.Gi+=m.Us)
#define Qc rebuild
#define Qd freeAll
#define Qe extension
#define Qf costPrice
#define Qg incumbent
#define Qh candidate
#define Qi 1ULL<<
#define Qj .jobs
#define Qk Ve.uni()
#define Ql ;Yn<N;k++
#define Qm rank
#define Qn row
#define Qo swap
#define Qp prev
#define Qq hi[u]
#define Qr end()
#define Qs memcpy
#define Qt coverBound
#define Qu val
#define Qw parent
#define Qx __builtin_popcount
#define Qy Yb u
#define Qz Zi Z8>
#define Q0 win.Vc
#define Q1 a,b)
#define Q2 ;memmove(p
#define Q3 =0;Zb
#define Q4 cutoff=Xj 0.,ans.Wo-noise)-center
#define Q5 solveLinear(V6,Zy)Zr p.Xd)Xg ll c
#define Q6 repairToward
#define Q7 seeds
#define Q8 alpha
#define Q9 prior
#define Ja feasibleMove
#define Jb BEST
#define Jc from
#define Jd shift
#define Je dueOrder
#define Jf layer
#define Jg selected
#define Jh m.dGi
#define Ji Zc((
#define Jj m.dEi
#define Jk Xl.Y2
#define Jl u,v)
#define Jm need[v]
#define Jn solveLinear=[&](Za V6,Za Zy)->Z8
#define Jo >>19)
#define Jp alternatives(s);U7;initQ(Zu);U3
#define Jq pass
#define Jr edgeScale
#define Js coin
#define Jt chainStep
#define Ju span
#define Jv unit
#define Jw available
#define Jx mustFresh
#define Jy nxtL
#define Jz Yb v
#define J0 Z5.data()
#define J1 s,Ve,m
#define J2 Zp>=Zz)Zd
#define J3 refreshValues(s);refreshBad(s)
#define J4 v=0;Y7'9')v=v*10
#define J5 x=Z5[p1],y=Z5[p2
#define J6 Yh Xi=m.j,d=Uh+1
#define J7 bestV
#define J8 PREFN
#define J9 nth_element
#define Ka short
#define Kb netEdgeFreq
#define Kc netStrength
#define Kd job
#define Ke Ze Z8
#define Kf Ze Yv
#define Kg Zi{Zd
#define Kh m.b
#define Ki Zf if(
#define Kj net.n
#define Kk lo[u]
#define Kl r.Y4()
#define Km Zj Zx i=0;i
#define Kn ;Zi Zk M=0x1FFFFu;Jh=Ji n1&M)
#define Ko 56&15)<activeP&&na)u=active[(
#define Kp .001
#define Kq stop
#define Kr Mask
#define Ks m.dC
#define Kt p[k]
#define Ku O[v]
#define Kv Yi[u]
#define Kw y==x||y==x+1)Yd
#define Kx Y3{Zd(a<0||b<0)
#define Ky changed
#define Kz .000002
#define K0 ranking
#define K1 choices
#define K2 scheduleBy(
#define K3 (Zk)
#define K4 Zn v)
#define K5 Zl,Zo&w
#define K6 Xl.Y4[u][
#define K7 Zy=Y1 1e6,Zy*2.5+0.5);Yy Zy
#define K8 succ
#define K9 flow
#define Ha remCount
#define Hb lambda
#define Hc precedenceSwap
#define Hd edgePrices
#define He credit
#define Hf gain
#define Hg trace
#define Hh high
#define Hi generation
#define Hj minbin
#define Hk improved
#define Hl costWeight
#define Hm frontierSearch
#define Hn true;
#define Ho Za Zz
#define Hp ~0ULL
#define Hq back()
#define Hr N-1
#define Hs template<class
#define Ht Xt&&Zu
#define Hu N;++k
#define Hv crossed[u]
#define Hw bitOf[k]
#define Hx pair<Zc,Zc
#define Hy b=0;b
#define Hz temp+(b-a)
#define H0 Yb p1=Ux,p2=Uh
#define H1 Ub m Zr!propose(J1)Um d=Vz
#define H2 Za)Gi*0.001;E=(Za)Ei*0.001
#define H3 ;Jj=Ji n1 Vt+(n2 Vt+(n3 Vt
#define H4 Jj+=Ji t Vt+(z Vt)-Ji l Vt
#define H5 Wp>=0?Wp:coins[V1&4095]/Wf
#define H6 (branch?Xx:Z2)
#define H7 Zi Yh Xi=Uh,lenA=b-a,lenB
#define H8 seen
#define H9 feasibleBlock
#define La ==0
#define Lb >>16
#define Lc ){Z4
#define Ld s.Xc
#define Le ]Zr v<0)Yd
#define Lf Yw,RNG&r,Ub&m
#define Lg ;Zk e=Zm[x][y]
#define Lh Ur Zr c>B)K7>V5)Zy=Xj V5
#define Li ctx
#define Lj ANC_W
#define Lk indeg
#define Ll place
#define Lm fresh
#define Ln merit
#define Lo )Zr
#define Lp Z7 Za
#define Lq Yd Zc
#define Lr dest]
#define Ls Zh<Za
#define Lt std::move
#define Lu refresh(s
#define Lv Z5.Ym
#define Lw Zy,Z0
#define Lx tableQ[u]
#define Ly [i])
#define Lz Zc(PIN Ly,X8(lo Ly,X8(hi Ly
#define L1 i][j]
#define L2 Vp i,Zc j
#define L3 -Ji o1 Vt+(o2 Vt+(o3 Vt
#define L4 Zr t>Zz)Xg Za Up=(t-Xy)
#define L5 w=Xj 0,Xj LOK[j]-sh,HIK
#define L6 PIN
#define L7 ANC_BS
#define L8 DESC_BS
#define L9 placed
#define Ta listSchedule
#define Tb QG_EST
#define Tc feasibleSwap
#define Td gammaX
#define Te update
#define Tf reverse
#define Tg origin
#define Th retried
#define Ti target
#define Tj soft
#define Tk closeWindows
#define Tl stride
#define Tm touched
#define Tn attempt
#define To }Yc
#define Tp Xj 0
#define Tq logq(G
#define Tr 0;Za
#define Ts ;}Vm
#define Tt tax[Wl
#define Tu .002*rv
#define Tv minv[j]
#define Tw invQ[v]
#define Tx Ux=a;Kh
#define Ty Uv[1]Qj
#define Tz Ui(rem[v]
#define T1 w[Zs)a*n+nxt
#define T2 Ux,y=Uh+1-Kh,t Yl Zr x
#define T3 Yb L5[j]+sh));mx=Xj mx
#define T4 V7 W4=1<<N;Zh<ll>Li(W4
#define T5 rev
#define T6 bid
#define T7 gap
#define T8 old
#define T9 -Yo
#define Ba )if(
#define Bb i+1
#define Bc &&Zp<Zz
#define Bd (1<<v)
#define Be Wz,Y1 TL*
#define Bf BADA[U8(W1)]
#define Bg p+x,Xa*y)
#define Bh s.Qc(Ux,Uh);
#define Bi SR[Zs)a*N+b]
#define Bj Jh+=Ji t&Vg+(z&Vg)-Ji
#define Bk Qsum
#define Bl 0.0
#define Bm mirrored
#define Bn canBeAdj
#define Bo priority
#define Bp incoming
#define Bq smithWithin
#define Br base
#define Bs copy
#define Bt cheapest
#define Bu win
#define Bv crossVal
#define Bw shock
#define Bx scal
#define By timeoutR
#define Bz bound
#define B1 ratio
#define B2 __builtin_popcountll
#define B3 begin
#define B4 earliest
#define B5 bestLast
#define B6 mustBitMask
#define B7 (Za
#define B8 Zb v
#define B9 -Yx
#define Ca Yl Yl
Yu RNG{Zw s;explicit RNG(Zw x):s(x?x:88172645463325252ULL){}Zw Y4(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Za uni(){Zd(Y4()>>11)*(V5/9007199254740992.0)Wx Z3(Zc n){Zd Ws(((Y4()W5*(Zw)K3 n)W5;}};Ze Zi char*envs(Zi char*k,Zi char*d){Zi char*v=getenv(k);Zd v?v:d;}Ze V8 IN;Ze Zx IP=0;Yc readAll(){IN.Wc(1<<22);Zx Ww=0 Zj;;Y6 Ww==IN Yk)IN.Wc(IN Yk*2);Zx r=fread(IN.data()+Ww,1,IN Yk-Ww,stdin)Zr r==0)Xg Ww+=r;}IN.Wc(Ww);IN.Zn 0);To skipWs(){Y8 IN[IP]&&(U9' '||U9'\n'||U9'\r'||U9'\t'||U9'\v'||U9'\f'))IP++;}Ze ll Xw{skipWs();ll J4+Uo;Zd v;}Ze Zk readMilli(){skipWs();Zk J4+K3 Uo;v*=1000;if(U9'.'){IP++;Zk Vj=100;Y7'9'){v+=Vj*K3 Uo;Vj/=10;}}Zd v;}Vk readReal(){skipWs()Vh J4+Uo Zr U9'.'){IP++Vh f=0.1;Y7'9'){v+=Uo*f;f*=0.1;}}Zd v;}Vl N;Ze ll L0,B;Ze Ls>Qv;Ze Zh<ll>O,L6,POUT;Ze Zh<Zk>SR;Ze Zh<Z8>>K8,Ua;Ke>lo,hi;Vk Bk,U;Z7 Zk sr Kx?0u:Bi;}Lp sv Kx?Bl:B7)(Bi&0x1FFFFu)*0.001;}Lp rv Kx?Bl:B7)(Bi Vt*0.001;}Lp logq(Za G){Zd U==0?Bl:log(Xj Bk+G,Wm));}Vk Xo=V5;Lp dlogqFast(Za G,Za invQG,Za dG Y6 U==0)Zd Bl;if(invQG>V5||Bk+G+dG<V5)Zd Tq+dG)-Tq)Vh x=dG*invQG;if(x>=0.05||x<=-0.05)Zd Tq+dG)-Tq);Zd x*(V5-x*(0.5-x*(V5/3.0-x*0.25)));}Lp fastAccept(Za z W6 zc=z>-20.0?z:-20.0;zc=zc<Bl?zc:Bl;int32_t Wd=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Qs(&r,&Wd,sizeof r)Vh v=z>-20.0?B7)r:Bl;Zd z>=Bl?V5:v;}Kf Bm;Ze ll anchorCost;Ze ll fullCost(Qz&p){ll Li=0,c=anchorCost;Zb a:p){c+=L6[a]*Li;Li+=O[a];}Zd c;To fullGEi(Qz&p,ll&Gi,ll&Ei){Gi=Ei=0;Yn+1<N;k++){Zk v=SR[Zs)Kt*N+p[W8];Gi+=v&0x1FFFFu;Ei+=v>>17;}To fullGE(Qz&p,Za&G,Za&E){ll Gi,Ei;fullGEi(p,Gi,Ei);G=(H2;}Vk scoreF(Qz&p W6 G,E;fullGE(p,G,E);Zd Tq)-B7)V4/B7)B-0.002*E;}Kf Xk(Qz&p Y6(Zc)p Yk!=N)Yd Z8>Wy(N,-1)Ql Y6 Kt<0||Kt>=N||Wy[Kt]!=-1)Yd Wy[Kt]=k;}Ye{if(Wy[u]<Kk||Wy[u]>Qq)Yd Zb Wa)if(Wy[u]>=Wy[v])Yd}Yt}Yu Data{Zc o,p;X8 e,l;};Ze Data data0 Yl;Ke>topo;Vl Lj=0;Ze Zh<Zw>L7,L8;Wr isAnc Y3{Zd(L7[Zs)a*Lj+(b>>6)]>>(b&63))&1ULL;}Wr hasInter Y3{Zi Zw*da=&L8[Zs)a*Lj],*ab=&L7[Zs)b*Lj]Y0 w=0;w<Lj;++w)if(da[w]&ab[w])Yt Yd}Wr Bn Y3{Zd a!=b&&!isAnc(Q1&&Xj lo[a]+1,lo[b])<=Y1 hi[a]+1,hi[b])&&!hasInter(Q1;To propagateWindows(){Z8>Lk(N,0);Ye Zb Wa)Lk[v]++;topo.clear();Z8>st;Ye if(!Lk[u])st.Zn u);Y8!st.Xd Qy=st.Hq;st.pop_back();topo.Zn u)Y0 Wa Ba--Lk[v]La)st.K4 Wx W=(N+63)/64;Lj=W;Zh<Zw>desc(Zs)N*W,0),anc(Zs)N*W,0)Y0 i=Hr;i>=0;i--Qy=topo[i]Y0 Wa){desc[Zs)u*W+v/64]|=Qi(v%64)Y0 w=0;w<W;w++)desc[Zs)u*W+w]|=desc[Zs)v*W+w];}}Uj Jz=topo[i]Y0 u:V2){anc[Zs)v*W+u/64]|=Qi(u%64)Y0 w=0;w<W;w++)anc[Zs)v*W+w]|=anc[Zs)u*W+w];}}L7=anc;L8=desc;Z4 members=[&](Zi Zh<Zw>&bs,Zc u){Z8>out;Zb w=0;w<W;w++){Zw x=bs[Zs)u*W+w];Y8 x Yb b=Xp(x);out.Zn w*64+b);x&=x-1;}}Zd out;}Y0 round=0;round<4;round++){Yv Ky=Zt Zb i=Hr;i>=0;i--Qy=topo[i];Z8>d=members(desc,u)Zr d.Xd Zf Z8>hs;B8:d)hs.Zn Vu);sort(hs.Ym,hs.Qr)Y9 Z2=Qq Zj Zx k=0;k<hs Yk;k++)Z2=Y1 Z2,hs[k]-Ws(k+1)Lo Z2<Qq){Qq=Z2;Ky=Hn}}Uj Jz=topo[i];Z8>a=members(anc,v)Zr a.Xd Zf Z8>ls;Zb u:a)ls.Zn Kk);sort(ls.rbegin(),ls.rend())Y9 Z2=Vx Zj Zx k=0;k<ls Yk;k++)Z2=Xj Z2,ls[k]+Ws(k+1)Lo Z2>Vx){Vx=Z2;Ky=Hn}Vi!Ky)Xg}}Kf edfFrom(Zi V8&L9,Zc Xy,Z8>*out=nullptr){Z8>Lk(N,0);Ye if(!L9[u])Zb Wa)Lk[v]++;Zh<Z8>>bucket(N+1);priority_queue<Hx>,Zh<Hx>>,greater<Hx>>>ready;Z4 release=Vp v,Zc k Y6 Vx<=k)ready.push({Vu,v});Vm bucket[Vx].K4;};Ye if(!L9[u]&&Lk[u]La)release(u,Xy)Y0 k=Xy;k<N;k++){B8:bucket[k])ready.push({Vu,v});bucket[k].clear(Lo ready.Xd)Yd Z4[h,v]=ready.top();ready.pop(Lo h<k)Yd if(out)out->K4 Y0 w:K8[v]Ba--Lk[w]La)release(w,k+1);}Yt
}Hs Priority,class OnPick>Ke>Ta(Priority Bo,OnPick onPick){Z8>Bp(N),due(N),Wn;V8 L9(N);Uw){Bp[v]=V2 Yk;++due[Vu];}Yn<Hu Yb Y2=0,cut=k Zj;cut<N;++cut){Y2+=due[cut]Zr Y2>=cut-k+1)Xg}Zc Z2=-1,X0=k?Wn.Hq:-1;Za Xq=-Z9;Uw Y6 L9[v]||Bp[v]||Vx>k||Vu>cut||Vu<k Um x=Bo(X0,v)Zr x>Xq){Z2=v;Xq=x;}Vi Z2<0)Zd{};Wn.Zn Z2);L9[Z2]=1;--due[hi[Z2]]Y0 v:K8[Z2])--Bp[v];onPick(Z2);}Zd Wn;}Ke>K2 Zi function<Za(Zc,Zc)>&Bo){Zd Ta(Bo,[]Ws{});}Ke>Q6(Qz&desired){Z8>Qm(N)Ql)Qm[desired[k]]=k;Zd K2 Vp,Qa-B7)Qm[v];});}Vk Tb=V5;Lp wEdge Y3{Zd sv(Q1-0.002*Tb*rv(Q1;}Vk Vv(Qa Ku==0?1e18:B7)Vy/B7)Ku;}Yu Dinic{Yu E{Zc to;Za cap;Zc T5;};Zh<Zh<E>>g;Z8>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Yq add(Zc a,Zc b,Za c){g[a].Zn{b,c,Ws g[b]Yk});g[b].Zn{a,0,Ws g[a]Yk-1});}Yv bfs(Zc s,Zc t){fill(lvl.Ym,lvl.Qr,-1);lvl[s]=0;Z8>q{s}Km<q Yk;i++)for(Z4&e:g[q[i]]Ba e.cap>Wm&&lvl[e.to]<0){lvl[e.to]=lvl[q[i]]+1;q.Zn e.to);}Zd lvl[t]>=0;}Za dfs(Zc v,Zc t,Za f Y6 v==t)Zd f;Zb&i=it[v];i<Ws g[v]Yk;i++){E&e=g[v][i]Zr e.cap>Wm&&lvl[e.to]==lvl[v]+1 W6 d=dfs(e.to,t,Y1 f,e.cap)Lo d>Wm){e.cap-=d;g[e.to][e.T5].cap+=d;Zd d;}}}Zd 0;}Za K9(Zc s,Zc t W6 f=0;Y8 bfs(s,t)){fill(it.Ym,it.Qr,0);Y8 Za d=dfs(s,t,1e300))f+=d;}Zd f;}V8 sourceSide(Zc s){V8 H8(g Yk,0);Z8>q{s};H8[s]=1 Km<q Yk;i++)for(Z4&e:g[q[i]]Ba e.cap>Wm&&!H8[e.to]){H8[e.to]=1;q.Zn e.to);}Zd H8;}};Ke>Bq(Zi V8&inSet){Z8>X1(N,0);Ui(inSet[v])Zb u:V2)if(inSet[u])X1[v]++;priority_queue<pair<Za,Zc>>pq;Ui(inSet[v]&&!X1[v])pq.push({Vv(v),-v});Z8>out;Y8!pq.Xd Jz=-pq.top().Xx;pq.pop();out.K4 Y0 w:K8[v]Ba inSet[w]&&--X1[w]La)pq.push({Vv(w),-w});}Zd out;}Ke>sidneyOrder(Ho){V8 rem(N,1)Y9 Ha=N;Z8>out;Y8 Ha>0 Bc){Z8>avail;Tz){Yv ok=Hn Zb u:V2)if(rem[u]){ok=Zt Xg}if(ok)avail.K4 Wx zero=-1;B8:avail)if(Ku==0){zero=v;Xg}if(zero>=0){out.Zn zero);rem[zero]=0;Ha--;Zg}Zc J7=avail[0]Y0 v:avail)if(Vv(v)>Vv(J7))J7=v;V8 A(N,0);A[J7]=1;Za Hb=Vv(J7),Vj=1;Tz)Vj+=Vy+Hb*Ku Y0 iter=0;iter<40;iter++Yb s=N,t=N+1;Dinic d(N+2)Vh Wy=0;Tz W6 w=Vy-Hb*Ku Zr w>0){d.add(s,v,w);Wy+=w;}Yy w<0)d.add(v,t,-w)Y0 u:V2)if(rem[u])d.add(v,u,1e300);}Za f=d.K9(s,t)Zr Wy-f<=1e-9*Vj)Xg V8 X3=d.sourceSide(s),C(N,0)Vh sp=0,so=0;Zc cnt=0;Tz&&X3[v]){C[v]=1;sp+=Vy;so+=Ku;cnt++;Vi!cnt||so<=0)Xg Za nl=sp/so;if(nl<=Hb*(1+Wm))Xg Hb=nl;A=C;}Z8>part=Bq(A)Y0 v:part){out.K4;rem[v]=0;Ha--;}Vi Ha>0)B8:Bq(rem))out.K4;Zd out;To jointSeeds(Zh<pair<string,Z8>>>&Q7,Vb,Ho){Zh<ll>extra(N*N),initial(N);Yp++u)Uw){ll inversion=Xj 0LL,Ku*L6[u]-O[u]*Vy);extra[u*N+v]=inversion;initial[v]+=inversion;}Vd prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zj Za Zy:prices Y6 Zp>Zz)Xg Z4 loss=initial;Z4 Xq=Vp X0,Qa wEdge(X0,v)/Tb-Zy*Za(loss[v])/B+0.04*Qk/N;};Z4 picked=Vp u){Uw)loss[v]-=extra[u*N+v];};Z4 Wn=Ta(Xq,picked)Zr Xk(Wn))Q7.Zn{"joint",Lt(Wn)});}}Ke>assignment(Zi Ls>&w,Zc n,Za sign){Vd INF=Z9;Ls>u(n+1,0),v(n+1,0),minv(n+1);Z8>p(n+1,0),way(n+1,0);V8 used(n+1)Y0 i=1;i<=n;i++){p[0]=i;Zc j0=0;fill(minv.Ym,minv.Qr,INF);fill(used.Ym,used.Qr,0);do{used[j0]=1;Zc i0=p[j0],j1=Tr Vn=INF;Vd*Qn=&w[Zs)(i0-1)*n]Y0 j=1;j<=n;j++Ba!used[j]W6 Wz=sign*Qn[j-1]-u[i0]-v[j]Zr Wz<Tv){Tv=Wz;way[j]=j0;Vi Tv<Vn){Vn=Tv;j1=j;}}Xu<=n;j++Ba used[j]){u[p[j]]+=Vn;v[j]-=Vn Ts Tv-=Vn;j0=j1;}Y8 p[j0]!=0);do{Zc j1=way[j0];p[j0]=p[j1];j0=j1;}Y8 j0);}Zd p;}Ke>cycleCoverPath(Za&Qt Yb n=N+1;Vd FORBID=-1e7;Ls>w(Zs)n*n,FORBID)Uk a++)Zb Hy<N;b++Y6!Bn(Q1 Zf w[Zs)a*n+b]=wEdge(Q1;}Z6 v++Y6 Vx==0)w[Zs)N*n+v]=0;if(Vu==Hr)w[Zs)v*n+N]=0;}Z4 p=assignment(w,n,-1);Z8>nxt(n)Y0 j=1;j<=
n;j++)nxt[p[j]-1]=j-1;Qt Q3 Un<n;a++)Qt+=T1[a]];Z8>cyc(n,-1);Z4 label=[&](){fill(cyc.Ym,cyc.Qr,-1)Y9 c Q3 s=0;s<n;s++Ba cyc[s]<0 Yb x=s;Y8 cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;}Zd c;}Y9 ncyc=label();Y8 ncyc>1 W6 Z2=-Z9;Zc ba=-1,bb=-1;Zb Un<n;a++W6 wa=T1[a]]Y0 b=a+1;b<n;b++Ba cyc[a]!=cyc[b]W6 g=T1[b]]+w[Zs)b*n+nxt[a]]-wa-w[Zs)b*n+nxt[b]]Zr g>Z2){Z2=g;ba=a;bb=b;}}}Qo(nxt[ba],nxt[bb]);ncyc=label();}Z8>path;Zb x=nxt[N];x!=N;x=nxt[x])path.Zn x);Zd path;}Yu Zq{Z8>p,Wy;Zh<ll>PO,PP;ll Xc=0,Gi=0,Ei=Tr G=0,E=0,invQG=V5;Yq syncGE(){G=(H2;invQG=(Bk+G>=V5)?(V5/(Bk+G)):2.0;}Yq U6 Qz&perm){p=perm;Wy.W7,0);PO.W7+1,0);PP.W7+1,0);Qc(0,Hr);Xc=V4;fullGEi(p,Gi,Ei);syncGE();}Yq Qc(Zc a,Zc c){Ud=a;k<=c;k++){Wy[Kt]=k;PO[W8=PO[k]+O[Kt];PP[W8=PP[k]+L6[Kt];}}Za F()Kg Tq)-B7)Xc*Xo-0.002*E Wx at(Zc k)Kg(k<0||k>=N)?-1:Kt;}};Yu Ub{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z7 Yq deltaBlock(Yw,Ub&m Xi=Uh;Zc pa=U1(a-1),x1=Z5[a],xb=Z5[b-1],y1=Z5[b],yc=Z5[c],nc=U1(c+1);Zk o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Kn+(n2&M)+(n3&M))-Ji o1&M)+(o2&M)+(o3&M))H3)L3);ll OA=Uz,PA=U4,OB=Yo[c+1]T9[b],PB=Yx[c+1]B9[b];Ks=OB*PA-OA*PB;}Wr precedenceBlock(H7=c-b+1;if(lenA<=lenB){Wt)Zb y:K8[X2]Yb q=Yi[y]Zr q>=b&&q<=c)Yd}}Vm{Ud=b;k<=c;k++)Zb x:Ua[X2]Yb q=Yi[x]Zr q>=a&&q<b)Yd}}Yt}Wr H9(H7=c-b+1;Wt)if(k+lenB>hi[X2])Yd Ud=b;k<=c;k++Ba k-lenA<lo[X2])Yd Zd Yr,m);}Z7 Yq applyBlock(Yh Yb*p=J0+Ux,x=Kh-T2<y){Qs(t,p,Xa*x)Q2,Bg;Qs(p+y,t,Xa*x)Ts{Qs(t,Bg Q2+y,p,Xa*x);Qs(p,t,Xa*y);}Bh}Z7 Yq deltaSwap(Yw,Ub&m H0;Zc J5],a=U1(p1-1),b=Z5[p1+1],c=Z5[p2-1],d=U1(p2+1);Zk o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Kn+(n2&M)+(n3&M)+(n4&M))-Ji o1&M)+(o2&M)+(o3&M)+(o4&M))H3+(n4 Vt)L3+(o4 Vt);ll OM=Yo[p2]T9[p1+1],PM=Yx[p2]B9[p1+1];Ks=(O[y]-O[x])*PM+O[y]*L6[x]+OM*L6[x]-O[x]*L6[y]-OM*L6[y];}Wr Hc(Zi Yh H0,J5]Y0 z:K8[x]Yb q=Yi[z]Zr q>p1&&q<=p2)Yd}Zb z:Ua[y]Yb q=Yi[z]Zr q>=p1&&q<p2)Yd}Yt}Wr Tc(Zi Yh H0,J5]Zr hi[x]<p2||lo[y]>p1)Yd Zd Hc(W9;}Z7 Yq applySwap(Yh){Qo(Z5[Ux],Z5[Uh]);Bh}Z7 Zc pickDist(Vb Y6 N<=1)Zd 1;Zw r=V1;Zk hi32=K3(r W5,lo32=K3 r;Zc lim=(lo32<3435973837u)?Y1 Hr,12):(Hr);Zd 1+Ws(((Zw)hi32*K3 lim)W5;}Ze Zh<Z8>>X9;Ke>PREF,J8;Vk res Yl,T6 Yl,Xh Ca,Q8,bPrice,Td;Vl W0;Vk tax Ca,toll;Ze ll prof Ca;Vl lowP Yl,highP Yl;Yc slotPrices(){Yf Yb l=0,n=0;ll a Yl;Ui(u!=v Y6 isAnc(Jl||Vu<=Kk)++l;Yy!isAnc(v,u)&&Vx<Qq)a[n++]=Ku*L6[u]-O[u]*Vy;}sort(a,a+n);ll*p=prof[u];p[l]=0;Yn<n;++k)p[l+W8=p[l+k]+a[k]Y9 x=lowP[u]=Xj l,Kk),y=highP[u]=Y1 l+n,Qq);ll Br=*min_element(p+x,p+y+1)Y0 k=x;k<=y;k++)Kt-=Br;}Ye Z6 v++Yb l=Xj lowP[u],lowP[v]-1),r=Y1 highP[u],highP[v]-1)Zr l>r){Tt=1e5;Zg}Z4 f=Vp k){Zd prof[u][k]+prof[v][W8;};Y8 l<r Yb m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Vm r=m;}Tt=Xo*f(l);}To Hd(Za t){Q8=.72;bPrice=.55;Td=.48;W0=4;Yp++u)Uw)Xh[Wl=Bn(Jl?sv(Jl*t-Tu(Jl-toll*Tt:-1e9;Zb Jq=0;Jq<W0;++Jq){Wb W6 Z2=-1e6,Xx=Z2;Xu<N;++j W6 q=Jq%2?Xh[j][i]-res[j]:Xh[L1-T6[j]Zr q>Z2)Xx=Z2,Z2=q;Yy q>Xx)Xx=q;Vi Xx<-10)Xx=Z2<-10?0:Z2;Za&x=Jq%2?T6[i]:res[i];x=.55*x+.45*(bPrice*Xx+(1-bPrice)*Z2);}}To alternatives(Yw){Zb Jq=0;Jq<2;++Jq){Wb W6 Z2=-1e6;Xu<N;++j Y6 Yi[Jq%2?i:j]==1+Yi[Jq%2?j:i]Um q=Jq%2?Xh[j][i]-res[j]:Xh[L1-T6[j];Z2=Xj q,Z2);Vi Z2<-10 Um&x=Jq%2?T6[i]:res[i];x=(x+Z2)*.5;}}To U7{X9.W7,{})Uk++a Lc&Qn=X9[a]Y0 Hy<N;++b)if(Bn(Q1)Qn.Zn b)Y9 Y2=Y1 24,Zc(Qn Yk));partial_sort(Qn.Ym,Qn.Ym+Y2,Qn.Qr,Vp x,Zc y){Zd Xh[a][x]-Q8*T6[x]>Xh[a][y]-Q8*T6[y];});Qn.Wc(Y2);}PREF.assign(Zs)N*24,0
);J8.W7,0)Uk++a){J8[a]=Ws X9[a]Yk;Bs(X9[a].Ym,X9[a].Qr,PREF.Ym+Zs)a*24);}}Yu LinkHistory{Zc Y4 Yl[16]Y9 Y2=0,slot=0;Yq save(Yw){Wb)Y4[U2]][slot]=U1(Bb);slot=(slot+1)&15;Y2=Y1 Y2+1,16);}};Ze LinkHistory Xl;Vl Uc Yl,Ut Yl;Vl trust Yl,active Yl,na;Vl rare,activeP;Vk conf,Q9;Yc updateCoalitions(Yw,Vb Y6 N<4)Zd;Vk ev Yl,tmp Yl;Ya+1<N;++i Yb a=U2],b=U2+1];ev[i]=sv(Q1*Yg V9(Q1 Y9 freq=0;Xu<Jk;j++)freq+=Xl.Y4[a][j]==b;trust[a]=freq;ev[i]+=conf*(Kp+40*Yg)*freq/16.;tmp[i]=ev[i];}na=0;trust[Z5.Hq]=0;Xu<N;j++Ba trust[j]<rare)active[na++]=j;Zc qidx=((Hr)*58)/100;J9(tmp,tmp+qidx,tmp+(Hr))Vh thr=tmp[qidx]Y9 Xy=0;Wb Y6 Bb==N||ev[i]<thr||i-Xy+1>=16||!Zv(16)){Ud=Xy;k<=i;++k){Uc[X2]=i-k+1;Ut[X2]=k-Xy+1;}Xy=Bb;}}}Vl BADA Yl,W1=0;Vk BESTV Yl;Yc refreshBad(Yw){Ze pair<Za,Zc>Wo Yl;Zc n=0;Yn+1<Hu Yb a=X2,b=Z5[W8 Vh v=sv(Q1*Yg V9(Q1;Wo[n++]={v-Xj v,BESTV[a])-Td*T6[b],a};}W1=Xj 1,Y1 n,N/10));J9(Wo,Wo+W1-1,Wo+n);Ya<W1;++i)BADA[i]=Wo[i].Xx;}Kf propose(Yw,Vb,Ub&m,Z1 Zu=0){Zw r0=V1;Zk b0=K3(r0 W5,b1=K3 r0;if(N>=5&&b0<(Zu?3650722201u:2018634629u)Yb x=Ws(((Zw)b1*K3 N)W5,y;{V7 xb=Yi[BADA[((b1 Lb)*K3 W1)Lb]],msk=-Ws((W1!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}V7 px=Z5[x];Zi Zk cs=Y1 Zu?Zu:24u,K3 J8[px]);Zw r1=V1 Y9 prefDir=0;if(Zu&&Jk>=4&&(r1 W5<1073741824u Jz=Xl.Y4[px][Zv(Jk)Le y=V0;}Yy!cs||K3(r1 W5<687194767u)y=Ws(((Zw)K3 r1*K3 N)W5;Vm{Zk k1=1u+K3(((Zw)K3 r1*cs)W5 Y9 entry=PREF[Zs)px*24+Zv(Ws k1)];y=Yi[entry&0xFFFF];prefDir=entry Lb;Vi Kw Zw r2=V1 Y9 glim=(Zu||K3(r2 W5<2576980378u)?Y1 6,N):N;Zc T7=1+Ws(((Zw)K3 r2*K3 glim)W5;Zi Yv lt=x<y;Yv sd=(r2&1ULL)!=0;if(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zr Zu&&((r2>>42)&7ULL)<3ULL Yb clen=sd?Uc[Z5[y]]:Ut[px];T7=clen Wx a1=sd?x+1:Tp,x-T7+1),b1p=sd?y:x+1,c1=sd?Y1 Hr,y+T7-1):y-1;Zc b2=sd?Y1 x,y+T7):Xj y+1,x-T7+1);X6=0;Ux=lt?a1:y;Kh=lt?b1p:b2;Uh=lt?c1:x;Wu;Yt}if(N>=3&&b1<1073741824u Yb p1=Zv(N),d=1+pickDist(Ve),p2=p1+d;if(p2>=N)Yd X6=1;Ux=p1;Uh=p2;Kh=-1;deltaSwap(W9;Yt}Zk rl=K3(V1 W5 Y9 Ww=1+(rl>=2362232013u)+(rl>=3435973837u)Zr rl>=3951369912u)Ww=4+Zv(5)Y9 d=pickDist(Ve),i=Zv(N);Zi Yv fw=(V1&1ULL)!=0;X6=0;Ux=fw?i:i-d;Kh=fw?i+Ww:i;Uh=fw?i+Ww+d-1:i+Ww-1;if(Ux<0||Kh<=Ux||Uh<Kh||Uh>=N)Yd Wu;Yt}Wr four(Yw,Vb,Ub&m,Zc Yz,Zc bias){Zw r=V1 Y9 x=Zv(N),y Zr(r&7)<2&&W1)x=Yi[BADA[Zv(W1)]]Y9 u=Z5[x]Zr(r&24)&&J8[u])y=Yi[PREF[24*u+Zv(1+Zv(Y1 12,J8[u])))]Vr];Yy(r&32)&&Jk>=4 Jz=K6 Zv(Jk)Le y=V0 Ts y=Zv(N)Zr Kw Zc a=Y1 x+1,y),c=Xj x+1,y)Y9 p=1+Zv(Yz),q=1+Zv(Yz)Zr(r&192)La)p=Uc[Z5[y]],q=Ut[u]Zr((r>>12)&15)<(Z1)bias)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q Ts b=a+p,d=c+q;if(a<0||b>=c||d>N)Yd X6=2;Tx=b;Uh=d-1;m.j=c;Z4 cross=L2 Yb x=U1(i-1),y=U1(j-1),v=U1(i),w=U1(j);Zk l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);Bj l&Vg+(h&Vg);H4+(h Vt);};cross(a,c);cross(b,d);Ks=(Yo[d]T9[b])*(Yx[c]B9[a])-(Yx[d]B9[b])*(Yo[c]T9[a]);Yt}Wr fourPrec(Zi J6;Wt)B8:K8[X2]Ba V0>=b&&V0<d)Yd Ud=c;k<d;k++)B8:Ua[X2]Ba V0>=b&&V0<c)Yd Yt}Wr fourFeas(Zi J6;Wt)if(k+d-b>hi[X2])Yd Ud=c;k<d;k++Ba k+a-c<lo[X2])Lq step=d-c-(b-a)Zr step)Ud=b;k<c;k++Ba k+step<lo[X2]||k+step>hi[X2])Yd Zd fourPrec(W9;To fourApply(J6;Zc temp Yl;Z4 p=J0;Bs(p+a,p+b,temp);Bs(p+c,p+d,Hz)Q2+a+(d-c),p+b,(c-b)*Xa);Bs(temp,Hz,p+d-(b-a));Bs(Hz,Hz+(d-c),p+a);s.Qc(a,d-1);}Wr Ja(Zi Yh){Zd X6==2?fourFeas(W9:X6==0?H9(W9:Tc(W9;}Z7 Yq applyMove(Yh Y6 X6==2)fourApply(W9;Yy X6==0)applyBlock(W9;Vm applySwap(W9;s.Qb;}Lp deltaF(Zi Yh,Zc phase,Za Zy=V5 Y6 phase==0)Zd-B7)Ks*Xo;Vd v=dlogqFast(s.G,Yg,B7)Jh*0.001)-Zy*B7)Ks*Xo-B7)Jj*2e-6
;Zd(Ld+Ks>B&&Ks>0)?-Z9:v;}Vk estimateT0(Yw,Vb,Zc phase W6 sum=0;Zc cnt Q3 it=0;it<4000&&cnt<600;it++){H1,phase)Zr d<0&&isfinite(d)){sum+=-d;cnt++;}}Zd cnt?(sum/cnt)/0.9:1e-6;}Ze Zq Jb;Vk We=-Z9;Yc Ys(Yw Y6 Ld>B)Zd;Za f=s.F(Lo f>We){We=f;Jb=s;}To budgetPhase(Zl,Vb,Ho){Zq Bt=s;Za T0=estimateT0(s,Ve,0),T=T0,Wf=V5/T,Xy=Zp Zj long it=0;Ld>B;it++Y6(it&255)La W6 t=Zp L4/Xj 1e-9,Zz-Xy);T=T0*pow(1e-4,Up);Wf=V5/T;}H1,0)Zr d<0&&Qk>=fastAccept(d*Wf)Ki!Ja(W9 Zf X7 Zr Ld<Bt.Xc)Bt=s;}s=Lt(Bt);}Yu Zo{Ze Ue Va=1000000;Yv Qd=Zt Zc Vc=0,Y5 Yl={},D Yl,Ul Yl;alignas(32)X8 LOK[528],HIK[528],Xh[528];Yq adjust(Yw){Yn<Hu Yb&w=Ul[X2];w=Uq w+(D[k]?2:-1),4,20);}U6 s);Yn<Hu)Y5[W8=Y5[k]+D[k];Vc=Y5[N];}Vl Xr(Zc v,Zc k){Zd Xj{0,Vx-k,k-Vu});}Yq refresh(Yw,Zc k Jz=X2;LOK[k]=Vx-k;HIK[k]=k-Vu;Xh[k]=Ul[v];D[k]=Xh[k]*Xr(v,k);}Yq U6 Yw){Yn<Hu)Lu,k)Wx Vw(Zi Ub&m)Kg Vc?Y5[Uh+1]-Y5[Ux]:0;}Hs Reject>Yv run(Zc Jc,Zc to,Zc sh,Zc&Xs,Reject&Wg)Zi{Zb j0=Jc;j0<=to;j0+=16 Yb mx=0,sum=0;if(j0+15<=to){Zb j=j0;j<j0+16;j++T3,w);sum+=w*Xh[j];}}Vm{Zb j=j0;j<=to;j++T3,w);sum+=w*Xh[j];}Vi mx>8)Yd Xs+=sum;if(Wg(Xs))Yd}Yt}Hs Reject>Zc Vn(Zi Yh,Zc T8,Reject Wg)Zi{if(Qd)Zd 0;V7 a=Ux,b=Kh,c=Uh;if(X6==2 Yb j=m.j,d=c+1,z=-T8 Zr!run(a,b-1,d-b,z,Wg)||!run(j,c,a-j,z,Wg)||!run(b,j-1,d-j-b+a,z,Wg))Zd Va;Zd z;Vi X6 Yb Uf[c],u=Xr(x,c),v=Xr(y,a)Zr Xj Jl>8)Zd Va;Zd Xh[a]*u+Xh[c]*v-D[a]-D[c]Wx Xs=-T8;if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)Zd Va Zr!run(a,b-1,c-b+1,Xs,Wg)||!run(b,c,a-b,Xs,Wg))Zd Va;Zd Xs;}Yq Te(Zi Yh,Zc Xs Y6 Qd)Zd;V7 was=Vc;Vc+=Xs;V7 a=Ux,c=Uh;if(X6==1){Lu,a);Lu,c)Ts Ud=a;k<=c;++k)Lu,k)Zr Vc){Ud=was?a:0;k<=(was?c:Hr);++k)Y5[W8=Y5[k]+D[k]Zr was&&Xs)Ud=c+2;k<=N;k++)Y5[k]+=Xs;}}};Vk rent;Ze Vd blend=0.253,alive=1.29,valuePrice=1.16;Ze Vd drop=2.4;Yc rerank(Yw,Zc u Yb i=Kv,Y2=Tr r=1./(Vq)Vh Wo[24],Vj=0.002+100.0*Yg;Zc*Qn=PREF.data()+24*u;B8:X9[u]Yb j=V0,p=U1(j-1)Vh join=sv(Jl*Yg V9(Jl,lost=sv(p,v)*Yg V9(p,v)Y9 dv=Xe(v,i+(i<j)),du=Xe(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yo[j]T9[Bb],pm=Yx[j]B9[Bb];dCv=Ku*pm-Vy*om;dCu=om*L6[u]-pm*O[u]Ts{ll om1=Yo[Bb]T9[j+1],pm1=Yx[Bb]B9[j+1],om2=Yo[i]T9[j],pm2=Yx[i]B9[j];dCv=om1*Vy-pm1*Ku;dCu=O[u]*pm2-L6[u]*om2;}Za penV=Vj*Y1 0.5,0.06*dv)+Uq 0.65*Za(dCv)*Xo,-0.5*Vj,2.0*Vj)Vh penU=Vj*Y1 0.5,0.06*du)+Uq 0.65*Za(dCu)*Xo,-0.5*Vj,2.0*Vj)Y9 entry=((penV<=penU?2:1)<<16)|v;Za forgone=p<0?0:lost-res[p]Vh Xq=join-rent*Tt-Td*forgone-(1-Td)*T6[v]*Q8-Y1 penV,penU)-Vj*(0.25*abs(i-j)/N)Zr p>=0)Xq-=Q9*Vj*(trust[p]/16.0)Zr v==X9[u].Xz())Xq+=.35*Vj;Za z=join*r,reg=z-(T6[v]+res[u])*r,di=abs(Bb-j),fee=r*Tt Vh pu=dCu*(r*Xo),pv=dCv*(r*Xo)Vh Ll=Uq Y1 pu+.1*du,pv+.1*dv),-1.,3.)Vh Bu=.29*Y1 8.,.2*Y1 du,dv))-.74*Y1 1.,.2*du)-.54*Y1 1.,.2*dv)Vh Lm=1.9*z+3.02*reg-1.16*Xj 0.,reg)-1.18*forgone*r-1.37*Y1 1.,fee);Lm+=Bu-.4*Y1 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X9[u].Xz());Lm-=alive*(p>=0?trust[p]/16.:0.);Lm-=valuePrice*(.39*Uq pu,-1.,3.)+.25*Uq pv,-1.,3.)-.24*Uq Y1 pu,pv),-1.,2.)+.71*Ll+.51*Uq Ll,0.,2.));Xq=(1.-blend)*Xq*(r*4.9)+blend*Lm-drop*(Bb==j)Y9 k=Y2++;Y8 k&&Wo[k-1]<Xq){Wo[k]=Wo[k-1];Qn[k]=Qn[k-1];--k;}Wo[k]=Xq;Qn[k]=entry;}}Vk initialExtraPrice(Yw W6 sum=Bl;Uw)sum+=abs(Za(Ku)*Yx[N]-Za(Vy)*Yo[N])*Xo;Zd Uq 0.003*N/(sum+0.1),0.45,4.0);}Vl tableQ Yl[32],slotsQ[25][32];Ze Zk Zm Ca;Yc fillQ(Zc u,Z1 sh Yb cs=Y1 sh,(Z1)J8[u]);Ya<32;++i Yb h=slotsQ[cs][i];Lx[i]=cs?PREF[u*24+h]:u;}To initQ(Z1 sh){Ya<=N;i++)Zm[i][N]=Zm[N][i]=0;Ud=1;k<=24;++k W6 prob=0,g=0;Zc j Q3 i=1;i<=k;++i)g+=V5/i;Ya<k;++i){prob+=g/k;g-=V5
/(Bb);Y8 j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Yp++u){fillQ(u,sh);Uw)Zm[Wl=(sr(Jl&Vg+((sr(Jl Vt<<19);}}Vl oldP=2,GAP=6,coalP=3;Wr quick(Yw,Vb,Ub&m){Zw r=V1 Y9 u=Ji Zw(Zk(r))*N)W5 Zr Zc(r>>Ko(r Lb Vr)*na)Lb];Yy(r&3)La&&W1)u=BADA[((r Lb Vr)*W1)Lb]Y9 x=Kv,e=Lx[(r>>35)&31]Y9 v=e Vr;if(Ji r>>47)&7)<oldP&&Jk>=4){v=K6((r>>56)*Jk)>>8 Le e=v Wx y=V0 Zr Kw Yv X1=x<y;Yv X3=((e Lb)&&((r>>40)&3))?Yv(e Vt:Yv(r>>42&1)Y9 T7=1+Ji(r>>50 Vr)*GAP)>>14)Zr Ji r>>43)&7)<coalP)T7=X3?Uc[v]:Ut[u];{if(X3?(x+Zc(X1)<Vx-8||x+Zc(X1)>Vu+8):(y-Zc(X1)<Kk-8||y-Zc(X1)>Qq+8))Yd}Zc z=X3?y+T7:x+1-T7;Zc a=Ux=X1?Y1 x+1,Tp,z)):y;Zc b=Kh=X1?(X3?y:x+1):Y1 x,Xj y+1,z))Y9 c=X1?Xj y,Y1 N,z)):x+1;Uh=c-1;Zc i=a?Z5[a-1]:N,j=Z5[b-1],k=Z5[c-1],A=Z5[a],D=Z5[b],C=c==N?N:Z5[c];Zk g=Zm[i][D]+Zm[j][C]+Zm[k][A],h=Zm[i][A]+Zm[j][D]+Zm[k][C];Jh=Zc(g&Xn-Zc(h&Xn;Jj=Zc(g Jo-Zc(h Jo;Ks=(Yo[c]T9[b])*(U4)-(Yx[c]B9[b])*(Uz);Yt}Vl crossed Yl[6],xc Yl,scan;Vk term,Jr;Ze X8 Ln Ca;Z7 Zc Bv(Yw,Zc a,Zc c Qy=Z5[a-1],v=Z5[c-1],Uf[c];Zd Ln[u][y]+Ln[v][x]-Ln[u][x]-Ln[v][y];To pairCuts(Yw,Zc u Yb a=Kv+1,n=0,k[6]Zr a<N)Zb z=0;z<J8[u];z++Yb b=Yi[PREF[24*u+z]Vr]Y9 d=abs(b-a)Zr!b||d<2 X5 v=Z5[b-1],Uf[b]Y9 A=Xe(x,b)+Xe(y,a)Y9 B=Xe(u,b-1)+Xe(v,a-1)Y9 g=Bv(s,Q1-Zc(term*28000*B7(d)/N+.16*Y1 9,Y1 A,B)))Lo n>=6&&g<=k[5]X5 t=Y1 n,5);Y8 t&&k[t-1]<g)k[t]=k[t-1],Hv[t]=Hv[t-1],--t;k[t]=g;Hv[t]=y;n=Y1 6,n+1);}xc[u]=n;}Wr braid(Lf,Zc Yz,Zc bias Qy=U8(N),x=Kv+1 Zr!xc[u]||x>=N)Lq y=Yi[Hv[U8(1+U8(xc[u]))]]Zr x>y)Qo(x,y)Zr!x||x+1>=y)Lq a=0,b=0,c=0,d=Tr Z2=-1e99;Xu<scan;j++){Zw w=Kl Y9 i=1+Ji(w W5*Yz)W5 Y9 k=(w&15)<(Z1)bias?i:1+Ji(w>>8 Vr)*Yz)Lb)Y9 A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zr!A||A<0||B>=C||D>=N X5 f=w&16?Bv(s,A,C):Bv(s,B,D);ll Xc=(Yo[D]T9[B])*(Yx[C]B9[A])-(Yx[D]B9[B])*(Yo[C]T9[A])Vh q=f-Xc*Jr;if(q>Z2)Z2=q,a=A,b=B,c=C,d=D,Ks=Xc;Vi!a)Yd X6=2;Tx=b;Uh=d-1;m.j=c;Z4 add=L2 Yb x=U2-1],y=Z5[j-1],v=U2],w=Z5[j];Zk l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);Bj l&Vg+(h&Vg);H4+(h Vt);};add(a,c);add(b,d);Yt}Vk coins[4096];Vl multiK,nShift;Wr fan(Lf,Za Wf,Za Zy,Za slack,Za&Wp){Zw a=Kl,b=Kl Y9 u=Ji Zw(Zk(a))*N)W5 Zr Zc(a>>Ko(a Lb Vr)*na)Lb];Yy!(a&3)&&W1)u=BADA[((a Lb Vr)*W1)Lb]Y9 i=Kv+1,e=Lx[a>>35&31],v=e Vr;if(Zc(a>>46&7)<oldP&&Jk>=4){v=K6(a>>56)*Jk>>8 Le e=v Wx j=V0 Zr i==j||i-1==j)Yd Yv X3=e Lb&&(a>>40&3)?Yv(e Vt:Yv(a>>42&1)Zr X3?Xe(v,i-(i>j))>8:Xe(u,j-(i<=j))>8)Lq x=i==N?N:U2],y=!j?N:Z5[j-1];ll q=Yo[j]T9[i],p=Yx[j]B9[i]Vh P=Xo*Zy*p,Q=Xo*Zy*q;Zc T7=Zc(a>>43&7)<coalP?(X3?Uc[v]:Ut[u]):1+Ji(a>>50)*nShift)>>14)Y9 mn=i<j?(X3?j+1:0):j+1,mx=i<j?(X3?N:i-1):i-1;if(mn>mx)Lq k=X3?Y1 mx,j+T7):Xj mn,i-T7);Zk l=Zm[Wl,h=Zm[u][x]+Zm[y][v];Vd Vj=Yg*Kp;Za th=1/Wf,Z2=0;Zc kept=-1;Zb t=0;t<multiK;t++Yb w=k+(X3?t:-t)Zr w>mx||w<mn)w=X3?mn+t-1:mx-t+1;if(w<mn||w>mx)Xg Zc o=w?Z5[w-1]:N,d=w<N?Z5[w]:N;Zk ge=l+Zm[y][d]+Zm[o][x],T8=h+Zm[o][d]Y9 dg=Zc(ge&Xn-Zc(T8&Xn,dr=Zc(ge Jo-Zc(T8 Jo Vh Js=coins[b&4095]*th;Za z=slack+dg*Vj-dr*2e-6-(Yo[w]T9 Ly*P+(Yx[w]B9 Ly*Q+Js;if(z>Z2){Z2=z;Wp=Js;kept=w;Jh=dg;Jj=dr;Xg}b>>=12;Vi kept<0)Yd k=kept;Ux=Y1{i,j,k});Uh=Xj{i,j,k})-1;Kh=i+j+k-Ux-Uh-1;Ks=(Yo[k]T9 Ly*p-(Yx[k]B9 Ly*q;Yt}Vl maxBlock,extendC;Kf lift(Yh,Zo&w,Za Js,Uy,RNG&r Xi=Uh+1;Yv Xf=b-a<c-b;if(Y1 b-a,c-b)>4||c-a<3)Yd Zw keep[8]={};Z4&Qn=Xf?L8:L7;Z4 add=Vp v Lc*p=&Qn[Lj*v]Y0 z=0;z<Lj;z++)keep[z]|=p[z];}Y9 l=Xf?b:a,h=Xf?c:b;Ud=Xf?a:b;k<(Xf?b:c);k++)add(X2)Y9 p Yl,t Yl,n=0,f=0;Yv spread=extendC&&U8(16)<extendC;Zc Qp=-1;Zb d=0;d<h-l;d++Yb k=Xf?l+d:h-d-1,x=X2;Yv force=keep[x>>
6]>>(x&63)&1 Zr!force&&spread&&k==Qp){force=Hn add(x);Vi force Y6 n>=maxBlock)Yd t[n++]=x;if(spread&&((Xf?Uc[x]:Ut[x])>1))Qp=k+(Xf?1:-1)Ts p[a+f++]=x;Vi!n||!f)Yd if(Xf){Bs(Lv+a,Lv+b,p+a+f);Bs(t,t+n,p+c-n)Ts{Tf(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Bs(Lv+b,Lv+c,p+a+n)Wx dg=0,de=0,Vn=-w.Vw(m),u=U1(a-1),v=u;ll po=Yo[a],dc Q3 i=a;i<=c;i++Yb x=i==c?U1(c):p[i],y=U1(i);Zk j=sr(u,x),k=sr(v,y);dg+=Zc(j&Vg-Zc(k&Vg;de+=Zc(j Vt-Zc(k Vt;u=x;v=y;if(i==c)Xg Zc d=Xe(x,i)Zr d>8)Yd Vn+=d*w.Ul[x];dc+=(po-Yo[Yi[x]])*L6[x];po+=O[x];Vi Ld+dc>B||dg*Kp*Yg-de*2e-6-Zy*dc*Xo+Js<=Z0*Vn)Yd Bs(p+a,p+c,Lv+a);s.Qc(a,c-1);Ld+=dc;s.Gi+=dg;s.Ei+=de;s.syncGE();w.Te(s,m,Vn);Yt}Vk Bw[65536],therm,baseNoise;Vl lenG,keepG;Kf heatBath(Lf,Za Wf,Uy,Za&Wp Yb a=(W1&&U8(4)La)?(Yi[Bf]+1)%N:U8(N)Y9 Ww=Y1 N-a,U8(16)<keepG?Uc[Z5[a]]:1+U8(lenG))Y9 b=a+Ww,Uf[b-1],lo0=0,hi0=N-Ww;Zb i=a;i<b;i++Qy=U2];lo0=Xj lo0,Kk-i+a);hi0=Y1 hi0,Qq-i+a)Y0 v:Ua[u]Ba V0<a)lo0=Xj lo0,V0+1)Y0 Wa)if(V0>=b)hi0=Y1 hi0,V0-Ww);Vi lo0>hi0)Lq l=U1(a-1),h=U1(b);Z4 Xq=L2){Zk z=sr(i,j);Zd Zc(z&Vg*Yg*Kp-Zc(z Vt*2.e-6;}Vh Q8=Zy*Xo*(U4),beta0=Zy*Xo*(Uz)Vh c0=Xq(l,x)+Xq(y,h)-Xq(l,h)-Q8*Yo[a]+beta0*Yx[a];Z1 Vs=Kl Vr;Za T=therm/Wf,ss=0;Zc Wy=-1;Za Z2=c0+T*baseNoise*Bw[Kl Vr]-Y1 2.e-3,Z0*8)Y0 k=lo0;k<=hi0+Ww;k++Y6(k>=a&&k<=b)||(k<a?k:k-Ww)<lo0||(k<a?k:k-Ww)>hi0 X5 i=U1(k-1),j=U1(k)Vh z=Xq(i,x)+Xq(y,j)-Xq(i,j)-Q8*Yo[k]+beta0*Yx[k]Vh nx=Bw[(Vs+k)Vr]*T;if(z+nx>Z2)Z2=z+nx,Wy=k,ss=nx;Vi Wy<0)Yd Ux=Y1 a,Wy);Uh=Xj b,Wy)-1;Kh=Wy<a?a:b;Wu;Wp=Xj 0.,ss);Yt}Vl invK,invQ Yl[12],nr Yl;Yc U3{Z6 v++Yb n=Tr Qm[12];Ye{if(Xh[Wl<-1e6 Um x=Xh[Wl-Q8*res[u]Y9 t=Y1 11,n)Zr n==12&&x<=Qm[11]Zf Y8 t&&x>Qm[t-1])Qm[t]=Qm[t-1],Tw[t]=Tw[t-1],t--;Qm[t]=x;Tw[t]=u;n=Y1 12,n+1);}nr[v]=n;}}Vl layers;Vk Tg,Qe,recovery;Vk weightR,limitR,pruneR,Bx;Ze array<ll,3>oldKey[24];Vl Ug;Vl tick,By;Vk caution;Vl dead Ca;Vl nextK,stepK;Z7 Yq turn(K5,Zi Ub&m,Zc Xs Y6 w.Qd){X7;Zd Wx*p=J0+Ux,x=Kh-T2<y){Qs(t,p,Xa*x)Q2,Bg;Qs(p+y,t,Xa*x)Ts{Qs(t,Bg Q2+y,p,Xa*x);Qs(p,t,Xa*y)Wx was=w.Vc;w.Vc+=Xs;Zc Xy=was?w.Y5[Ux]:0;ll o=Yo[Ux],r=Yx[Ux]Y0 k=Ux;k<=Uh;k++Jz=X2;Z4&z=data0[v];V0=k;Yo[W8=o+=z.o;Yx[W8=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Xh[k]=w.Ul[v];w.D[k]=b*Tp,Xj l,h));w.Y5[W8=Xy+=w.D[k];Vi w.Vc Y6!was)fill(w.Y5+1,w.Y5+Ux+1,0)Zr!was)fill(w.Y5+Uh+2,w.Y5+N+1,Xy);Yy Xs)Ud=Uh+2;k<=N;k++)w.Y5[k]+=Xs;}s.Qb;}Kf Th;Kf Jt(K5,Zi Ub&m,Za room,Uy,Zc W0 Y6 W0==Ug)Th=Zt Zc T8=w.Vw(m);oldKey[W0]={Ld,s.Gi,s.Ei};Z4 no=[]Ws{Yd}Y9 v=w.Vn(s,m,T8,no)Zr v==w.Va)Yd turn(s,w,m,v);room-=v*Z0;Zc cuts[3]={Ux,Ux+Uh+1-Kh,Uh+1}Y9 g=-1;Za low=1e5;Ud:cuts)if(k&&k<N Yb x=Z5[k-1],y=X2 Lg Vh z=(e&Xn*Kp*Yg-.002*((e Jo*Kp)-res[x]-T6[y]Zr z<low)g=k,low=z;Vi g>0 Qy=Z5[g-1],v=Z5[g]Y9 limit=Y1 J8[u],stepK)Y9 n=Y1 invK,nr[v])Vh Z2=W0?-Qe:0.,remain=Tr Bz=W0?-Qe-limitR*Bx:0.;Za ceiling=W0?pruneR*Bx:0.;Ub more,backup;Zc arg1=N,arg2=N;Zi Yv branch=W0&&!Th;Za Xx=Z2,He=0.;Zc Ju=limit+n;Zc trials=Ju?nextK:0;Zc z0=0,Ww=1;Zc a0=Z5[g-1],b0=Z5[g];Zk T8=Zm[a0][b0]Y0 t=0;t<trials;t+=2 Yb z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;Zc i=g,j=g;if(z<limit)j=Yi[PREF[u*24+z]Vr];Vm i=Yi[Tw[z-limit]]+1;Zc T7=Ww Zr++z0==Ju)z0=0,++Ww;if(i==j||i==j+1 X5 a=Y1 i,j),b=Xj i,j)Y9 xi=i==g?a0:U2-1],yi=i==g?b0:i==N?N:U2],xj=j==g?a0:j?Z5[j-1]:N,yj=j==g?b0:Z5[j];Zk one=Zm[xi][yj],two=T8+(i==g?Zm[xj][yj]:Zm[xi][yi]);ll po=Yo[i],pp=Yx[i],O2=Yo[j]-po,P2=Yx[j]-pp;Zc k0=i>j?Xj a+1,b-T7):Tp,a-T7),k1=i>j?Y1 b-1,a+T7):Y1 N,b+T7)Y0 X3=0;X3<
2;X3++Yb k=X3?k1:k0;if(k==a||k==b Zf Ub h;Zc L=h.a=Y1 a,k),D=Xj b,k),C=h.b=a+b+k-L-D;h.c=D-1;if(L==Ux&&D-1==Uh&&C==cuts[1]Ki!w.Qd&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8)X5 xk=k?Z5[k-1]:N,yk=k<N?X2:N;Zk A=one+Zm[xj][yk]+Zm[xk][yi],Z=two+Zm[xk][yk];h.dGi=Zc(A&Xn-Zc(Z&Xn;h.dEi=Zc(A Jo-Zc(Z Jo;h.dC=(Yo[k]-po)*P2-(Yx[k]-pp)*O2;Za rem=room+h.dGi*Kp*Yg-Kz*h.dEi-h.dC*Zy*Xo;Zc d=w.Vw(h)Zr rem+Z0*d<=Bz X5 p=w.Vn(s,h,d,Vp z){Zd rem<=Z0*z+Bz;}Lo p==w.Va||rem<=Z0*p+Bz Um Qu=room+deltaF(s,h,1,Zy)Vh Hf=Qu-Z0*p;if(Hf<=Bz Zf array<ll,3>Wo{Ld+h.dC,s.Gi+h.dGi,s.Ei+h.dEi}Y9 ix=W0;Y8 ix<=Ug&&oldKey[ix]!=Wo)ix++Zr ix<=Ug Ki Hf>0 Y6!Yr,h)Zf turn(s,w,h,p);Yt}{Z4 weak=Vp x,Zc y Y6 x==N||y==N)Zd 0.;Za q=res[x]+T6[y]Lg;Zd q-(e&Xn*Kp*Yg+.002*((e Jo*Kp);}Vh opt=Xj{weak(xi,yj),weak(xj,yk),weak(xk,yi)});Hf+=Y1 ceiling,weightR*opt)Zr Hf<=H6 X5 x=Z5[L],y=Z5[D-1]Zr tick-dead[x][y]<By)Hf-=caution*Bx;if(Hf<=H6||!Yr,h)Ki Hf>Z2 Y6 branch)backup=more,Xx=Z2,He=remain;Z2=Hf;more=h;remain=Qu;arg1=x;arg2=y;}Yy h.a!=more.a||h.b!=more.b||h.c!=more.c){backup=h;Xx=Hf;He=Qu;}Bz=Xj Bz,H6-ceiling);}}Vi more.b Y6 Jt(s,w,more,remain,Lw,W0-1))Yt dead[arg1][arg2]=tick;if(backup.b&&!Th){Th=Hn if(Jt(s,w,backup,He,Lw,W0-1))Yt}}}Ub inv;inv.a=Ux;inv.c=Uh;inv.b=cuts[1];inv.dC=-Ks;inv.dGi=-Jh;inv.dEi=-Jj;turn(s,w,inv,-v);Yd}Yu Survival{Zc H8=0,n Yl,X0 Yl;Yq Te(Yw){++H8 Ql Qy=X2,v=U1(k+1)Zr n[u]&&X0[u]==v)n[u]++;Vm n[u]=1,X0[u]=v;}}Za strength Y3 Kg n[a]&&X0[a]==b?Y1 1.,Za(n[a])/Xj H8,1)):0.;}}Wh;Yu Trellis{using U64=Zw;Ze Ue M=3841,H=8192,K=12288,J=4096;Yu Arc{Ka v,Qp;};Yu Front{Zc tail,Y4;Za score;};Yu Set{U64 Wo;Zc head;ll Wi;U64 sig;};Yu Map{Set W2[M+1]Y9 Y2=0;Zc Qn[H]={};X8 W3[4][J],Y4[4][M+1];Yq U6){Y2=0;memset(Qn,0,sizeof(Qn));memset(W3,0,sizeof W3)Wx slot(U64 x){Z1 g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Y8 Qn[g]&&W2[Qn[g]].Wo!=x)g=(g+1)&(H-1);Zd g Wx add(U64 x,U64 sig=0 Yb&i=Qn[slot(x)]Zr!i){i=++Y2;W2[i]={x,-1,0,sig}Y0 Hy<4;b++Lc&w=W3[b][(sig>>(b*12))&(J-1)];Y4[b][i]=w;w=i;}}Zd i;}}tables[2];Front line[2][K];Arc choice Yl[K];X8 p[M]Yl;U64 Wo[512],Wd[M],tag Yl,Hg[M]Y9 n=0;Zc W4=3840;Za Xy=0.283,Y4=Xy;Trellis(){RNG r(93979)Y0 z=0;z<512;z++){Wo[z]=(Kl&~511ull)|z;if(z<505)tag[z]=Kl&~(U64(J-1)<<((z&3)*12));}}Yq save(Yw,Za Up Y6 Up<Y4||n>=W4||n>=M-1)Zd;copy_n(J0,N,p[n++]);Y4+=(.985-Xy)/W4;}Yq solve(Zl,Za Kq,Zc Wj=0,Za Zy=1.){copy_n(J0,N,p[n])Y9 r=n+1-Wj;U0(Wd,r,0);U0(Hg,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->U6);x->W2[x->add(0)].head=0;u[0]={N,-1,0}Vh V6=Yg*Kp;Za Z2=Wm;Zc end=-1,idx=-1;Za Wp=0;Z4 w=[&]Y3{Zk h=Zm[a][b];Zd(h&Xn*V6-(h Jo*Kz;}Y9 by[M]Ql Y6!(k&3)&&Zp>Kq)Xg y->U6)Y0 j=0;j<r;j++Jz=p[j+Wj][k];Wd[j]^=Wo[v];Hg[j]^=tag[v];by[j]=y->add(Wd[j],Hg[j])Wx q=0;Zc ref=X2,Q9=k?Z5[k-1]:N;Wp+=w(Q9,ref)T9[k]*L6[ref]*Xo*Zy;Zb h=1;h<=x->Y2;h++){Set&Jc=x->W2[h]Zr Jc.head<0 Zf Zb Hy<4;b++)Zb t=y->W3[b][(Jc.sig>>(12*b))&(J-1)];t;t=y->Y4[b][t]){U64 Xs=Jc.Wo^y->W2[t].Wo;Zc z=Xs&511 Zr(z&3)!=b||z>=N||Xs!=Wo[z]||lo[z]>k||hi[z]<k Um Qu=-1e30;Zc arg Q3 i=Jc.head;i>=0;i=u[i].Y4 W6 f=u[i].score+w(u[i].tail,z)Zr f>Qu)Qu=f,arg=i;}Qu-=Jc.Wi*L6[z]*Xo*Zy;Set&to=y->W2[t];to.Wi=Jc.Wi+O[z]Zr q>=K Zf choice[k][q]={(Ka)z,(Ka)arg};v[q]={z,to.head,Qu};to.head=q;if(t==by[r-1]Yb X0=k+1<N?Z5[W8:N;Za f=Qu-Wp+w(z,X0)-w(ref,X0)Zr f>Z2)Z2=f,end=k,idx=q;}++q;}Vi!q)Xg Qo(Jl;Qo(x,y);Vi end<0)Zd;Z4 ans=Z5;Ud=end;k>=0;k--Lc a=choice[k][idx];idx=a.Qp;ans[k]=a.v;Vi Xk(ans)&&scoreF(ans)>s.F()+Wm Y6 fullCost(ans)<=B)s.U6 ans),Yj Yy
Zy<2.5&&Zp<Kq)solve(s,Kq,Wj,Zy==1.?1.5:2.5);}}};Ze Trellis net;Yu Flow{Zw known Yl[8]={};X8 Qp Yl={},Ll Yl={}Y9 periods=Tr turn=1.,nov=1.,response=1.,switched=-1.;Yq observe(Yw,Za X4 Yb dif=0,add=0,dist=0 Ql Qy=X2,v=k==Hr?N:Z5[W8;Zw&Qn=known[u][v/64],h=Qi(v&63);dif+=v!=Qp[u];add+=!(Qn&h);Qn|=h;dist+=Y1 12,abs(Ll[u]-k));Ll[u]=k;Qp[u]=v;Vi++periods==1)Zd;Za z=dif+.03*N;turn+=.2*B7(dif)/N-turn);nov+=.2*(add/z-nov)Vh movement=Uq dist/(9.*z)-(1.23-.46*X4),-.55,.55);response=exp(0.5625*movement)Vh detect=nov;if(switched<0&&X4<Tg&&X4>=.18&&detect<0.07){switched=X4;Tg=X4;}}}K9;Yu Pivot{Zc mode=1,extent=12,outer=5;Zc every=2048,bias=5;Za heat=.35,Xy=.28;Yu Option{ll Xc;Za Wo;Zc cut,Hf,risk,Xs;};Yu List{Option a[16]Y9 n,edge;Yq put(Option q Yb j=n++;Y8 j&&a[j-1].Wo<q.Wo)a[j]=a[j-1],--j;a[j]=q;}};Yu Pick{Ub m;Zc mid=0,Xs=Tr Xq=0,Wo=0;};Vk jitter(Za amp,Z1 seed,Zc u,Qa amp*Bw[((seed^Z1(u*509+v))*0x9e3779b9u)Lb];}Yv choose(Yw,Zi Zo&w,Zc h,Uy,Za Js,Za scatter,Z1 seed,Pick&ans){List X1[41],Xf[41]Y9 sizes[2]={};Vd V6=Yg*Kp;Zi Yv clean=Bk+s.G>=1.;V7 f=Z5[h-1],t=Z5[h];Z1 Br=Zm[f][t]Y0 X3=0;X3<2;X3++Yb n=X3?N-h:h;Z4 groups=X3?Xf:X1;Zb Jd=0;Jd<=Y1 n-1,extent);Jd++Yb i=X3?h+Jd:h-Jd;Zc u=X3?U2]:U2-1]Zr Xe(u,h-1+X3)>8||(!Jd&&mode==2)Zf Z4&q=groups[sizes[X3]];q.n=0;q.edge=u Zr!Jd)q.put({0,0,h,0,0,0});Vm Zb Ww=1;Ww<=Y1 n-Jd,outer);Ww++Yb c=X3?i+Ww:i-Ww;Ub m;Ux=X3?h:c;Kh=i;Uh=(X3?c:h)-1 Zr!Yr,m))Xg Zc Xs=w.Vn(s,m,w.Vw(m),[]Ws{Yd}Lo Xs==w.Va X5 p=c?Z5[c-1]:N,d=c<N?Z5[c]:N;Z1 T8=Zm[p][d]+Zm[U2-1]][U2]];Z1 Lm=X3?Zm[p][t]+Zm[U2-1]][d]:Zm[p][U2]]+Zm[f][d]Y9 g=Zc(Lm&Xn-Zc(T8&Xn,r=Zc(Lm Jo-Zc(T8 Jo;ll money=(Yo[Uh+1]T9 Ly*(Yx[i]B9[Ux])-(Yx[Uh+1]B9 Ly*(Yo[i]T9[Ux]);q.put({money,g*V6-r*Kz-money*Zy*Xo-Xs*Z0,c,g,r,Xs});Vi q.n)++sizes[X3];}}Zb Un<sizes[0];a++)Zb Hy<sizes[1];b++Lc&x=X1[a];Z4&y=Xf[b]Y9 u=x.edge,v=y.edge Zr(u==f&&v==t)||(mode==3&&u!=f&&v!=t)Zf Z1 e=Zm[Wl Y9 g=Zc(e&Xn-Zc(Br&Xn,r=Zc(e Jo-Zc(Br Jo Vh center=g*V6-r*Kz+Js;Za noise=jitter(scatter,seed,Jl Vh Q4-1.e-12;Ya<x.n;i++Lc&l=x.a[i]Zr clean&&l.Wo+y.a[0].Wo<cutoff)Xg Xu<y.n;j++Lc&z=y.a[j]Zr clean&&l.Wo+z.Wo<cutoff)Xg Ub m;Ux=l.cut;Uh=z.cut-1;Kh=Kv+1;m.j=V0;Jh=g+l.Hf+z.Hf;Jj=r+l.risk+z.risk;Ks=l.Xc+z.Xc;Zc Xs=l.Xs+z.Xs;Za d=Vz,1,Zy)-Z0*Xs;if(d+Js<=0 Um Vc=d+Js+noise;if(Vc>ans.Wo)ans={m,h,Xs,d,Vc},Q4-1.e-12;}}}Zd ans.mid!=0;To apply(K5,Zi Pick&ans Lc&m=ans.m;Zc h=ans.mid;Z4 b=Lv Zr Kh<h)rotate(b+Ux,b+Kh,b+h)Zr m.j>h)rotate(b+h,b+m.j,b+Uh+1);Bh s.Qb;w.Te(s,m,ans.Xs);}Yv drive(K5,RNG&r,Za Wf,Uy Yb h=1+U8(Hr)Zr W1&&U8(8)<bias)h=Y1 Hr,Yi[Bf]+1);Pick a;Z1 seed=Kl Zr!choose(s,w,h,Lw,coins[seed&4095]/Wf,heat/Wf,seed,a))Yd apply(s,w,a)Zr!w.Vc)Yj Yt}};Yc refreshValues(Yw){Zb Un<N;++a){BESTV[a]=-1e9;Zb c:X9[a])BESTV[a]=Xj BESTV[a],sv(a,c)*Yg V9(a,c)-Td*T6[c]);}To mirror(K5,Z1 Zu){Bm=!Bm;Qo(O,L6);Qo(Ua,K8);Qo(L7,L8);Tf(topo.Ym,topo.Qr);Uj Yb l=lo[i];lo[i]=Hr-hi[i];hi[i]=Hr-l;data0[i]={Zc(O Ly,Lz};Qo(res[i],T6 Ly;xc[i]=0;Xu<i;j++){Qo(SR[i*N+j],SR[j*N+i]);Qo(Ln[L1,Ln[j]Ly;Qo(tax[L1,tax[j]Ly;Qo(Xh[L1,Xh[j]Ly;Qo(dead[L1,dead[j]Ly;}}Zb t=0;t<Jk;t++Yb a Yl;U0(a,N,-1);Yf Jz=K6 t]Zr v>=0)a[v]=u;}Ye K6 t]=a[u];}Z4 flip=[&](Zq&x){Tf(x.p.Ym,x.p.Qr);x.Qc(0,Hr);};Qo(Uc,Ut)Zr Wh.H8){Survival tmp{};tmp.H8=Wh.H8;U0(tmp.X0,N,-1)Uk a++Yb b=Wh.X0[a]Zr b>=0)tmp.X0[b]=a,tmp.n[b]=Wh.n[a];}Wh=tmp;Vi K9.periods Yb T8 Yl;U0(T8,N,N)Uk a++){T8[K9.Qp[a]]=a;K9.Ll[a]=Hr-K9.Ll[a];}copy_n(T8,N,K9.Qp)Uk a++){K9.known[a][N/64]&=~(Qi(N%64))Y0 Hy<a;b++Lc&x=K9.known
[a][b/64];Z4&y=K9.known[b][a/64]Zr((x>>(b%64))^(y>>(a%64)))&1)x^=Qi(b%64),y^=Qi(a%64);}}}flip(s);flip(Jb);w.U6 s)Ql)w.Y5[W8=w.Y5[k]+w.D[k];Ya<Kj;i++)Tf(net.p[i],net.p[i]+N)Y9 lower Yl,upper Yl;Yf Yb a=Kk,b=Qq Y0 v:Ua[u])a=Xj a,V0+1)Y0 Wa)b=Y1 b,V0-1);lower[u]=a;upper[u]=b;}Vd local=.47,dis=.65,Xc=.72;Ye Ui(Xh[Wl>-100. Yb i=Kv,j=V0;Z4 penalty=Vp a,Zc k,Zc d Yb Wy=k-(d<k)Vh charge=Za((Yo[k]T9[d])*L6[a]-(Yx[k]B9[d])*O[a])*Xo;Zc T7=Tp,Xj lower[a]-Wy,Wy-upper[a]));Zd Xc*Uq charge,-.4*Bx,2.*Bx)+dis*Bx*Y1 1.,.24*T7);}Vh fee=Y1 penalty(u,j,i),penalty(v,Bb,j));Xh[Wl=sv(Jl*Yg-Tu(Jl-.075*Tt-local*(fee+Bx*.55*abs(i-j)/N);}Jp;J3;}Ze Ue archEvery=32,archLen=5;Ze constexpr Za archStart=.29,archHeat=1.3;Kf arch(K5,RNG&r,Za Wf,Uy Qy=U8(N)Zr W1&&U8(3)La)u=Bf Y9 v=Lx[U8(32)]Vr;if(U8(3)La&&nr[u]){v=u;u=Tw[U8(Y1 nr[v],5))]Wx b=Kv+1,c=V0 Zr b+2>c)Lq l=Y1 b,1+U8(archLen)),q=Y1 N-c,1+U8(archLen)Lo U8(2))l=Ut[u]Zr U8(2))q=Uc[v]Y9 a=b-l,d=c+q;if(a<0||d>N)Lq lo0=Xj{b+1,Kk-4,Vx-5}),hi0=Y1{c-1,Qq+6,Vu+5}Lo hi0<lo0)Yd ll L=Uz,R=Yo[d]T9[c],P=U4,Q=Yx[d]B9[c]Y9 Uf[d-1],i=a?Z5[a-1]:N,j=d==N?N:Z5[d],f=Z5[b],t=Z5[c-1];Z1 add=Zm[i][f]+Zm[t][j]+Zm[Wl;Z1 sub=Zm[i][x]+Zm[u][f]+Zm[t][v]+Zm[y][j]Vh temp=archHeat/Wf;Za Z2=0;Pivot::Pick ans;Zb h=lo0;h<=hi0;h++Yb k=Z5[h-1],z=Z5[h];Z1 A=add+Zm[k][x]+Zm[y][z],B0=sub+Zm[k][z];Ub m;Tx=b;m.j=c;Uh=d-1;Jh=Zc(A&Xn-Zc(B0&Xn;Jj=Zc(A Jo-Zc(B0 Jo;Ks=(Yo[h]T9[b])*P-(Yx[h]B9[b])*L+(Yx[c]B9[h])*R-(Yo[c]T9[h])*Q;Za He=coins[Kl&4095]*temp;Za raw=Jh*Yg*Kp-Jj*2.e-6-Ks*Zy*Xo+He;if(raw+Z0*w.Vw(m)<=Z2 Zf Ub p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;Z4 no=[]Ws{Yd}Y9 X1=w.Vn(s,p,w.Vw(p),no)Zr X1==w.Va X5 Xf=w.Vn(s,p2,w.Vw(p2),no)Zr Xf==w.Va Um Xs=Vz,1,Zy)+He-Z0*(X1+Xf)Zr Xs<=Z2||!Yr,p)||!Yr,p2)Zf Z2=Xs;ans={m,h,X1+Xf,Xs,Xs};Vi!ans.mid)Yd Pivot::apply(s,w,ans)Zr!w.Vc)Yj Yt}Yu Drift{Ka lag[32]Yl;Zc at=Tr ema=-1;Za observe(Yw,Zc n,Za goal,Zc Ky,Za Ti,Za Q8 Yb different=0,index=at++%n;Uj Qy=U2],v=U1(Bb);different+=lag[index][u]!=v;lag[index][u]=v;Vi at<=n)Zd 1.;Za B1=(different+.05*N)/(Ky+.05*N)Vh ref=(N*(1.-exp(-Ti*8192*n*.46/N))+.05*N)/(goal+.05*N)Vh rel=Uq B1/ref,.35,2.5)Zr ema<0)ema=rel;ema+=.17*(rel-ema);Zd pow(ema,Q8);}}drift;Yc anneal(Zl,Vb,Ho,Za heat=V5,Za mu0=Bl Y6 heat>.5&&N>=50)Hd(V3 s.G));Vd curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;V7 mode=1,Yz=4,bias=6;Vd factor=2.09,initprice=0.71,pEnd=0.747;scan=2;term=.6;Za qq=1./Tb;Jr=29000/(qq*100+.002);Wb){xc[i]=0;Xu<N;++j)Ln[L1=Zc(Jr*(qq*sv(i,j)-Tu(i,j)));}Jr*=Xo;Vd live=0.874,kept=1.4,rho=.27,Hb=.05;Za ema=-1;Zc hist Yl;Uj)hist[U2]]=U1(Bb);V7 chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Za&d:Bw W6 u=(Zv(1048576)+.5)/1048576.;d=-log(-log(u));}weightR=.9;limitR=.5;pruneR=.7;Bx=Vq;layers=7;recovery=2.18;nextK=30;stepK=5;Tg=.34;Vd grantW=0.76,gateW=1,radiusW=1.5;V7 freq=8;caution=.6;By=17;Vd lose=2.52;invK=stepK;if(invK&&N>=50)U3 Vh X4=0;Vd ramp=lose*1.875,pivot=.018;V7 liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Ya<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP=5;conf=1.5;Q9=.06;rent=.05;Zi Yv adapt=N>=20,Xt=heat>0.5;if(Xt){Jk=Xl.slot=0;U0(Uc,N,1);U0(Ut,N,1);}Za Vj=0.001+38.0*Y1 0.01,Yg)Vh T0=adapt?Vj*(Xt?0.38:0.135):heat*estimateT0(s,Ve,1)Vh Tend=adapt?Vj*0.055:T0*1e-4;Za Wf=V5/T0,adj=Bl;long X0=Tr Xy=Zp,invDur=V5/Xj 1e-9,Zz-Xy);Yj long U5=0,Vf=0;Zo Bu;Zq peak;Za Hh=-Z9;Zc arcs=0 Zj Zi Z4&Qn:K8)arcs+=Zc(Qn Yk);Zi Z1 Zu=N<50?0u:(4*arcs<N?6:13);V7 fq=
15-mode;if(Zu)initQ(Zu);Yv Tj=Ht&&Ld<=B;if(Tj){U0(Bu.Ul,N,4);Bu.U6 s);Bu.Qd=Hn Ye if(Kk||Qq!=Hr)Bu.Qd=Zt}Za control=V5;Zc Wq=0;Vd extra=(Ht)?initialExtraPrice(s):Bl;Za Z0=Bl,Zy=V5;Z4 Tk=[&](){Tj=false Zr!Q0)Zd;Z4 p=Q6(Z5)Zr Xk(p)&&V4<=B)s.U6 p);Vm s=Jb;Q0=0;Yj}Vh nextMerge=.625;Za reflect=.45;constexpr Za sens=.92,goalTune=1.1,startLag=.28;Ue tau=15;Ze Pivot dual;RNG pivotRng(Ve.s^0xabb195c18ULL)Zj;;Vf++Y6(Vf&255)La W6 t=Zp;tick=1+By+Zc(Vf>>10)L4*invDur;X4=Up;if(Tj&&Up>=reflect&&Up<.956&&!(Vf&16383)){reflect+=.25;mirror(s,Bu,Zu);Hh=-1e20;Z4 invert=[](Z4 Qn Yb Qp Yl;U0(Qp,N,-1);Uj)if(Qn[i]>=0)Qp[Qn[i]]=i;copy_n(Qp,N,Qn);};invert(hist);Yn<Y1 tau,drift.at);k++)invert(drift.lag[k]);Vi Tj&&Up>=archStart&&!(Vf&(archEvery-1)))Xu<Xj 1,256/archEvery);j++)U5+=arch(s,Bu,Ve,Wf,Lw)Zr Tj&&dual.mode&&Up>=dual.Xy&&Up<.982&&!(Vf&(dual.every-1))&&dual.drive(s,Bu,pivotRng,Wf,Lw))++U5;if(Ht&&Up>=.08+Wh.H8*.15)Wh.Te(s)Zr Ht&&!(Vf&16383))K9.observe(s,Up)Zr Ht Y6!Kj&&Up>=net.Y4){Hd(Yg);Jp;}net.save(s,Up);Vi Ht&&Up>=nextMerge&&Up<.975&&!Xb){nextMerge+=.085;Zq b=Jb;Za f=We;net.solve(b,Zz,Tp,Kj-960)Lo We>f+Wm&&We-s.F()+Z0*Q0>(Zy-1)*(Jb.Xc-Ld)*Xo){s=Jb;if(Tj){Q0=0;Bu.U6 s);}}Vi N>=20&&(Vf&16383)La Y6!Vf||(Vf&Vg==0)J3;Vi Zu Y6(Vf&8191)La)updateCoalitions(s,Ve)Zr Xt&&(Vf&4095)La W6 f=s.F(Lo f>Hh){peak=s;Hh=f;Vi(Vf&Vg==0){Xl.save(peak);Hh=-Z9;}Vi(Vf&511)La Qy=Ji Vf>>8)%N);rerank(s,u);rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,Zu);fillQ((u+1)%N,Zu);Vi Xt)Zy=V5+initprice*extra*Xj Bl,V5-Up/pEnd);Yy mu0>Bl)Zy=V5+mu0*Xj Bl,V5-1.2*Up);Vi Tj W6 u=Up/stopsoft;if(u>=V5)Tk();Vm{if(Vf&&!Q0)++Wq;if(Vf&&(Vf&8191)La){control=Uq control*exp(.10*(CH*.18-Wq/32.0)),.04,4.0);Wq=0 Zr!Bu.Qd&&(Vf Vr)La)Bu.adjust(s);}Z0=Vj*.075*.25*control*pow(2.0/.075,u*u);}Vi adapt&&Vf&&(Vf&8191)La W6 rate=(U5-X0)/8192.0;Za decay=Zu&&Xt?fade:0.01;Za Ti=factor*(Zu?1.2:V5)*(Xt?0.019:0.003)*pow(decay,Up*(1+curve*(1-Up))*cooldown)Y9 changes=0;Uj Yb&h=hist[U2]],v=U1(Bb);changes+=h!=v;h=v;}Za goal=N*(1-exp(-kept*Ti*8192/N))Vh B1=changes/(goal+.02)Zr Ht){B1*=K9.response;if(Up>=startLag)B1*=goalTune*drift.observe(s,tau,goal,changes,Ti,sens);Vi ema<0)ema=B1;ema+=(B1-ema)*rho;Za step=Uq-Hb*log(.025+live*ema+(1-live)*rate/(Ti+1e-6)),-.06,.06);adj=Uq adj+step,-1.8,V5);X0=U5;}Wf=V5/(T0*pow(Tend/T0,Up)*exp(adj));}Qe=recovery/Wf;Ub m;Za Wp=-1;if(Zu&&Vf%GRate==0 Y6!heatBath(J1,Wf,Zy,Tj?Z0:0,Wp)Zf}Yy Zu&&(Ve.s>>60)<(Z1)mode Y6!((Ve.s&7)?braid(J1,Yz,bias):four(J1,Yz,bias))Zf}Yy Zu&&Ji Ve.s>>60))<mode+fq Y6 Ws(Ve.s>>48&15)<chance Y6!fan(J1,Wf,Lw*Y1 10,Q0),Wp)Zf}Yy!quick(J1)Zf}Yy!propose(J1,Zu)Um d=Vz,1,Zy)Zr Tj Yb T8=Bu.Vw(m)Vh Js=H5;Z4 rescue=[&]B7 bump Y6 X6||X4<pivot)Zd;Za grant=Js*(lose+X4*X4*ramp)Zr X4>=Tg+.01&&d+grant<=bump&&Ji Ve.s>>34)&15)<freq Y6 d+grant+radiusW*Bx<=bump)Zd;Z4 loss=[&]Y3{if(a<0||b>=N)Zd 0.;Zc Uf[b]Lg;Zd res[x]+T6[y]-(e&Xn*Kp*Yg+(e Jo*Kz;}Vh opt=Xj{loss(Ux-1,Kh),loss(Uh,Ux),loss(Kh-1,Uh+1)});grant=gateW*grant+grantW*opt;Vi d+grant>bump&&Yr,m)){Ug=X4>=Tg?layers:0;if(Jt(s,Bu,m,d+Js,Lw,Ug)){++U5 Zr!Q0)Yj}}}Zr d+Js+Z0*T8<=0){rescue(0);Zg}Z4 Wg=Vp x){Zd d+Js<=Z0*x;}Y9 Xs=Bu.Vn(s,m,T8,Wg)Zr Xs==Zo::Va||Wg(Xs)Ki!(X6==2?fourPrec(W9:X6?Hc(W9:Yr,m))Y6!X6&&Zc(Ve.s>>50&15)<liftR&&lift(s,m,Bu,Js,Lw,Ve)){U5++Zr!Q0)Yj}Zg Vi!X6)turn(s,Bu,m,Xs);Vm{X7;Bu.Te(s,m,Xs);}}Vm{if(d<0&&d+(H5)<=0 Ki!Ja(W9 Zf X7;}U5++Zr!Q0&&(d>0||Tj||Zy!=V5)&&Ld<=B)Yj}Tk();Yj W1=0;}Ze uint16_t Kb Ca;Vl Vo=0;Yc buildNetEdges(Y6!
Kj){Vo=0;Zd;}Wb)memset(Kb[i],0,sizeof(uint16_t)*N)Y0 r=0;r<Kj;++r){Zi X8*Qn=net.p[r];Yn+1<Hu)Kb[Qn[k]][Qn[W8]++;}Vo=Kj;}Lp Kc Y3{if(a<0||b<0||a>=N||b>=N||!Vo)Zd Bl;Zd Y1 V5,Za(Kb[a][b])/Vo);}Yu Band{using U64=Zw;Yu Kr{U64 a,b;Kr operator&(Kr x)Kg{a&x.a,b&x.b};}Kr operator|(Kr x)Kg{a|x.a,b|x.b};}Yq mark(Zc k){(k<64?a:b)|=Qi(k&63);}Yq del(Zc k){(k<64?a:b)&=~(Qi(k&63))Wx W3()Kg a?Xp(a):64+Xp(b)Wx pop(Y6 a Yb i=Xp(a);a&=a-1;Zd i Wx i=Xp(b)+64;b&=b-1;Zd i;}Yv has(Zc k)Kg((k<64?a:b)>>(k&63))&1 Wx Y2()Kg B2(a)+B2(b);}operator Yv()Kg a||b;}};Ze Kr Y5(Zc i){Zd{i<64?(Qi i)-1:Hp,i<=64?0ULL:(Qi(i-64))-1};}Ze Ue M=128,H=1<<16,W=1024,K=24;Yu Job{Zc at,to,early,late,Jc,X0,Ww,Zz;ll o,p;Kr Ua,pref;};Yu Line{Kr rem,due;Zc tm,X0;Z1 hash;Za Xq;};Yu Ed{Za raw,f;Z1 code;Zc src;Ka Kd;};Yu Back{Ka father,Kd;}Y9 Yz=244,degree=15,Ju=112,cap=6;Za Qf=1.;Za fee=0.188,noise=.044,alpha0=.24,disp=.12;Zc cutbin[W*(K+8)]Vh margin=.11,bins=126;Za noise0[4096]Vh wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Yl={}Y9 tries=5,land=2;Za breadth=1.04,capRange=.6,wide=1.4;Hx>select(Yw,Vb Yb n=Y1{N,126,Ju/2+Zv(Ju)}Lo Qk>=chance Yb Xy=Zv(N-n+1)Zr Zv(5)La)Xy=Zv(2)?0:N-n;U0(brk,N,1);Zd{Xy,Xy+n}Wx Y2=Y1 land,(n+10)/11)Vh Jv=Vq,cash Yl,Qu Yl;Zc K0 Yl,center[2]Y9 X1=N,Xf Q3 i=1;i<N;i++Yb a=U2-1],b=U2]Vh ev=sv(Q1*Yg-Tu(Q1;cash[i]=(ev-grip*(res[a]+T6[b]))/Jv+mix*(Vo?Kc(Q1:Wh.strength(Q1);K0[i-1]=i;}cash[0]=.5;Za g=1.e6;Zc W3=Zv(N),Xx=Zv(N)Y0 r=0;r<tries;r++Yb i=1+Zv(Hr),a=U2-1]Y9 num=Y1 J8[a],14)Zr!num X5 u=X9[a][Zv(num)]Y9 j=Kv Zr!j||abs(j-i)<n/6||abs(j-i)>capRange*N Um b=cash[i]+cash[j]+(res[a]+T6[u]-sv(a,u)*Yg+Tu(a,u))/Jv;if(b<g)W3=i,Xx=j,g=b;}center[0]=W3;center[1]=Xx;Za fuzz=wobble*(.5+Qk)Vh w=wide*Y1 N,Xj n,Zc(n*(1+Qk))))Y0 i=1;i<N;++i Yb d=N;Xu<Y2;j++)d=Y1 d,abs(i-center[j]))Vh z=(d*Y2-.42*n)/w;Za near=z;Qu[i]=near+breadth*cash[i]-fuzz*Bw[V1 Vr];brk[i-1]=0;}J9(K0,K0+n-1,K0+Hr,[&]Y3{Zd Qu[a]<Qu[b];});Yn<n-1;k++Yb i=K0[k];X1=Y1 i,X1);Xf=Xj i,Xf);brk[i-1]=1;}X1=Tp,X1-1);Xf=Y1 N,Xf+1)Zr X1<n/6)X1=0;if(N-Xf<n/6)Xf=N;Zd{X1,Xf}Wx Hi=0,tab[H]={},loc[H],own Yl,Je[M],Uu;Z1 Wo[M]Vh Xq[M][M],share[M],Q9[M],V6,Jv;ll po[M],pp[M]Y9 pi[M];Job Kd[M];Ed pool[W*(K+8)];Line Xz[W],after[W];Back route[M][W];Band(){RNG gen(212733)Zj Z4&x:Wo)x=gen.Y4();}Za w Y3 Zi{Zk e=Zm[a][b];Zd(e&Xn*V6-(e Jo*Kz;}Yq prepare(Yw,Vb,Zc l,Zc r,Yv T5){Jv=Vq;V6=Yg*Kp;Zc m=0;U0(own,N,-1)Y0 i=l;i<r;Yb j=Bb;Y8 j<r&&!brk[j-1])++j;Job&z=Kd[m++];z.at=i;z.to=j;i=j;}Uu=m;if(T5)Tf(Kd,Kd+m);po[0]=pp[0]=pi[0]=0;Ya<m;i++Lc&z=Kd[i]Y9 a=z.at,b=z.to;Zc low=0,Hh=N;Wt Qy=X2;own[u]=i;low=Xj low,Kk-k+a);Hh=Y1 Hh,Qq-k+a);}z.Ww=b-a;z.early=T5?r-Hh-z.Ww:low-l;z.late=T5?r-low-z.Ww:Hh-l;z.o=Uz;z.p=U4 Zr T5)Qo(z.o,z.p);z.Jc=Z5[T5?b-1:a];z.X0=Z5[T5?a:b-1];po[Bb]=po[i]+z.o;pp[Bb]=pp[i]+z.p;pi[Bb]=pi[i]+z.Ww;Je[i]=i;}sort(Je,Je+m,L2){Zd Kd[i].late<Kd[j].late;});Ya<m;i++)Kd[Je[i]].Zz=i;Zc Vw=l?Z5[l-1]:N,Y4=r<N?Z5[r]:N;Kd[m].X0=T5?Y4:Vw;Kd[m].Jc=T5?Vw:Y4;Z4 arc=[&]Y3{Zd T5?w(b,a):w(Q1;}Y0 Un<=m;a++Qy=Kd[a].X0,b=a==m?0:a+1,v=Kd[b].Jc;Za z=arc(Jl;Q9[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(T5?T6[u]-res[v]:res[u]-T6[v]))+alpha0*(T5?T6[u]:res[u]));}Ya<=m;i++){Job&d=Kd[i];d.pref={};d.Ua={}Zr i<m)Ud=d.at;k<d.to;k++Jz=X2 Y0 a:(T5?K8[v]:V2)Ba own[a]>=0&&own[a]!=i)d.Ua.mark(own[a]);}Za Qm[K]Y9 nn=0,ind[K]Y9 k=i==m?0:Bb;Xu<=m;j++W6 Vn=arc(d.X0,Kd[j].Jc)-Q9[j]+share[j?j-1:m]-share[i];Xq[L1=Vn/Jv;if(Vo&&j!=m&&j!=i&&j!=k W6 ns=T5?Kc(Kd[j].Jc,d.X0):Kc(d.X0,Kd[j
].Jc)Zr ns>0.01)Vn+=0.12*Jv*ns;Vi j==m||j==i||j==k Um z=Vn-disp*Jv*(.014*abs(pi[k]-pi[j])+.2*Y1 4,Xj{0,Kd[j].early-pi[k],pi[k]-Kd[j].late}))Lo nn==degree&&Qm[nn-1]>=z X5 t=Y1 nn,degree-1);Y8 t&&Qm[t-1]<z)Qm[t]=Qm[t-1],ind[t]=ind[t-1],--t;Qm[t]=z;ind[t]=j;nn=Y1 nn+1,degree);}Xu<nn;j++)d.pref.mark(ind[j]);}}Yq scan(Zl,Vb,Zc l,Zc r,Yv T5,Za Kq){prepare(s,Ve,l,r,T5)Y9 m=Uu;Line*x=Xz,*y=after;x[0]={Y5(m),Y5(m),0,m,0,0}Y9 n=1,Z2=-1,ix=Tr Hh=1.e-12,low=-1.;Zc owner=0,id0=-1;Za ev=fee*Jv*(.4+1.2*Qk),eta=noise*Jv*1.7*Qk Vh inv=Qf*Xo/Jv;ev/=Jv;eta/=Jv;Ya<4096;i++)noise0[i]=eta*Bw[V1 Vr];Yn<m&&n;k++Y6!(k&3)&&Zp>Kq)Xg Zc num=0;Hi++Y9 counts[256]={}Vh floor=low-margin;Kr suffix={~Y5(k+1).a&Y5(m).a,~Y5(k+1).b&Y5(m).b}Y0 j=0;j<n;j++Lc&t=x[j];Kr a=t.rem;Zc w=Je[t.due.W3()],expires=Kd[w].late,at=t.tm;if(expires<at X5 v=t.X0;Kr heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Y9 gaps=heads.Y2();Kr K1=(heads|Kd[v].pref)&a;Zc Br=heads.W3(Lo Br+1<m&&a.has(Br+1))K1.mark(Br+1)Zr expires==at)K1={},K1.mark(w);Y8 K1 Yb i=K1.pop();Z4&z=Kd[i]Zr z.early>at||z.late<at||(i!=w&&expires<at+z.Ww)||(z.Ua&a)X5 g=gaps+Zc(i&&a.has(i-1))+Zc(a.has(Bb))-1;if(g>cap Zf ll C=0;if(i!=Br){Kr b=a&Y5(i);Y8 b Qy=b.W3()Y9 e;if(u<64){U64 Wd=(~b.a)&(Hp<<u)Zr Wd){e=Xp(Wd);b.a&=(Hp<<e)Ts{e=64;b.a=0;}}Vm{U64 Wd=(~b.b)&(Hp<<(u-64));e=64+Xp(Wd);b.b&=(Hp<<(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Za d=t.Xq+Xq[v][i]-C*inv;Kr tail=a;tail.del(i)Zr tail.a==suffix.a&&tail.b==suffix.b W6 Xc=d+Xq[i][W8 Zr Xc>Hh)Hh=Xc,Z2=k,owner=j,id0=i;}Z1 h=t.hash^Wo[i]Y9 b=(h+Wo[i]*13585u)Lb;Za fit=d-ev*g+noise0[V1&4095]Zr fit<floor&&n>Yz/2&&h!=0 X5 e;if(tab[b]==Hi&&pool[loc[b]].code==h&&pool[loc[b]].Kd==i){e=loc[b]Zr d<=pool[e].raw Zf counts[cutbin[e]]--Ts tab[b]=Hi,loc[b]=e=num++Y9 bin=84+Zc(Uq(fit-low)*bins,-84.,171.));counts[bin]++;cutbin[e]=bin;pool[e]={d,fit,h,j,(Ka)i};}}Zc cap=Yz,Hj=255;Y8 Hj>0&&cap>counts[Hj])cap-=counts[Hj--]Zr num>=Yz)low+=(Hj-84)/bins;Vm low=Xj-2.5,low-.2);n Q3 Un<num&&n<Yz;a++Yb b=cutbin[a]Zr b<Hj||(b==Hj&&--cap<0)X5 j=n++;Z4&c=pool[a]Y9 i=c.Kd;Z4&z=Kd[i];Z4&t=y[j];t=x[c.src];route[k][j]={(Ka)c.src,(Ka)i};t.Xq=c.raw;t.rem.del(i);t.due.del(z.Zz);t.tm+=z.Ww;t.X0=i;t.hash=c.code;}Qo(x,y);Vi Z2>=0 Yb ids[M];ids[Z2]=id0;ix=owner;Ud=Z2-1;k>=0;k--Lc z=route[k][ix];ids[k]=z.Kd;ix=z.father;}Z4 p=Z5;Zc a=T5?r-pi[Z2+1]:l;Yn<=Z2;k++Lc&z=Kd[ids[T5?Z2-k:k]]Y0 j=z.at;j<z.to;j++)p[a++]=Z5[j];Vi!Xk(p))Zd;if(V4>B)Qf=Y1 32.,Qf*1.35);Vm{Qf=Xj 1.,Qf*.91)Zr scoreF(p)>s.F()+1.e-12)s.U6 p),Yj}}}Yq apply(Zl,Vb,Za Kq){Y8 Zp<Kq Lc[l,r]=select(s,Ve)Y9 a=r-l;scan(s,Ve,l,l+a,Zv(2),Kq);}}};Yc polish(Zl,Ho){Z8>firstSucc(N),lastPred(N);Yv Hk=Hn Y8 Hk Bc){Hk=Zt Zb Un<N Bc;a++)Zb Ww=1;Ww<=4;Ww++)Zb dir=0;dir<2;dir++)Zb d=1;d<N;d++){Ub m;X6=0;if(dir==0){Tx=a+Ww;Uh=Kh+d-1 Ts{Kh=a;Uh=a+Ww-1;Ux=a-d;Vi Ux<0||Uh>=N||Kh>Uh)Xg Wu Zr Vz,1)>Wm&&Ja(W9){X7;Hk=Hn}Vi Zp>=Zz)Xg Wb Yb fs=N,lp=-1;B8:K8[U2]])fs=Y1 fs,V0)Y0 u:Ua[U2]])lp=Xj lp,Kv);firstSucc[i]=fs;lastPred[i]=lp;}Zb Un+2<N Bc;++a Yb x=Z5[a],cMax=Y1{Hr,hi[x],firstSucc[a]-1})Y0 c=a+2;c<=cMax;++c Yb y=Z5[c]Zr lo[y]>a||lastPred[c]>=a Zf Ub m{};X6=1;Tx=-1;Uh=c;deltaSwap(W9 Zr Vz,1)>Wm&&Tc(W9){X7;Hk=Hn Xg}}}}Yj}Yc considerRoute(Zq&Qg,Qz&Wn){Zq Qh;Qh.U6 Wn);Yv improves=Qg.Xc>B?Qh.Xc<Qg.Xc:Qh.Xc<=B&&Qh.F()>Qg.F()+Wm;if(improves&&Xk(Wn)){Qg=Lt(Qh);Ys(Qg);}To mergeChains(Zl,Vb,Zc X1,Zc Xf,Za Hl){Yu Chain{Z8>jobs,required;Zh<ll>Wi{0};}Uv[2];Z8>color(N,-1),Qm(N,0)Y9 X3=0;V7 run=1+Zv(
6)Y0 k=X1;k<Xf;Yb Kq=Y1 Xf,k+1+Zv(run))Zj;k<Kq;++k Jz=X2;Chain&c=Uv[X3];color[v]=X3;c Qj.K4;Qm[v]=Zc(c Qj Yk);c.Wi.Zn c.Wi.Hq+Ku);}X3^=1;Vi Ty.Xd)Zd;Zb d=0;d<2;++d)B8:Uv[d]Qj Yb need Q3 u:V2)if(color[u]==1-d)need=Xj need,Qm[u]);Uv[d].required.Zn need);}V7 n0=Uv[0]Qj Yk,n1=Ty Yk,Tl=2*(n1+1);Vd Xm=-1e100;Ls>dp((n0+1)*Tl,Xm);Zh<Z1 char>Qw(dp Yk,0);V7 Vw=U1(X1-1),after=U1(Xf);Vd gainWeight=V3 s.G);Z4 arc=Vp u,Qa gainWeight*sv(Jl V9(Jl;};dp[0]=dp[1]=0;Ya<=n0;++i)Xu<=n1;++j Yb Wj=i*Tl+2*j,k=X1+i+j;if(dp[Wj]==Xm&&dp[Wj+1]==Xm X5 prev0=i?Uv[0]Qj[i-1]:Vw,prev1=j?Ty[j-1]:Vw;ll Li=L0+Yo[X1]+Uv[0].Wi[i]+Uv[1].Wi[j]Y0 d=0;d<2;++d Yb h=d?j:i,other=d?i:j;Zi Chain&c=Uv[d]Zr h==Zc(c Qj Yk)||c.required[h]>other X5 v=c Qj[h]Zr k<Vx||k>Vu Um f0=dp[Wj]+arc(prev0,v),f1=dp[Wj+1]+arc(prev1,v)Y9 dest=d?Wj+3:Wj+Tl;dp[Lr=Xj f0,f1)-Hl*Za(Li*Vy)/B;Qw[Lr=f1>f0;}}Zc i=n0,j=n1,off=i*Tl+2*j;Zc d=dp[off+1]+arc(Ty.Hq,after)>dp[off]+arc(Uv[0]Qj.Hq,after);Z8>p=Z5;Ud=Xf-1;k>=X1;--k Yb Qp=Qw[i*Tl+2*j+d];Kt=d?Ty[--j]:Uv[0]Qj[--i];d=Qp;}Ur;To Hm(Zl,Vb,Zc Yz,Zc maxRun,Za Hl,Ho){Yu Unit{Zc B3,end,B4,latest;ll Wi,Zy;};Zh<Unit>Uu;Z8>owner(N)Uk Yb b=Y1 N,a+1+Zv(maxRun));Unit u{a,b,0,N,Uz,U4}Y0 h=a;h<b;++h Jz=Z5[h];owner[v]=Uu Yk;u.B4=Xj u.B4,Vx-(h-a));u.latest=Y1 u.latest,Vu-(h-a));}Uu.Zn u);a=b;}V7 n=Uu Yk;Yz=Y1 Yz,n);V7 masks=1<<(Yz-1),Ju=2*Yz,W2=masks*Ju;Vd Xm=-1e100;Z8>needed(n*Yz,0)Y0 Xz=0;Xz<n;++Xz)Zb t=0;t<Yz&&Xz+t<n;++t){Zi Unit&u=Uu[Xz+t]Y0 h=u.B3;h<u.end;++h)Zb p:Ua[Z5[h]]Yb idx=owner[p]Zr idx>=Xz&&idx!=Xz+t)needed[Xz*Yz+t]|=1<<(idx-Xz);}}Vd V6=V3 s.G);Ls>link(n*(4*Yz+1))Y0 Un<n;++a)Zb b=Tp,a-2*Yz);b<Y1 n,a+2*Yz+1);++b Yb x=Z5[Uu[a].end-1],y=Z5[Uu[b].B3];link[a*(4*Yz+1)+2*Yz+b-a]=V6*sv(x,y)V9(x,y);}Ls>dp(W2,Xm),Y4(W2);Zh<Z1 Ka>back((n+1)*W2);Z8>Y2(masks),advance(1<<Yz)Y0 m=1;m<masks;++m)Y2[m]=Y2[m>>1]+(m&1)Y0 m=1;m<(1<<Yz);++m)advance[m]=(m&1)?1+advance[m>>1]:0;dp[Yz-1]Q3 Jf=0;Jf<n;++Jf Y6(Jf&7)La&&J2;fill(Y4.Ym,Y4.Qr,Xm)Y0 m=0;m<masks;++m Yb Xz=Jf-Y2[m]Zr Xz<0||Xz>=n X5 Jg=m<<1;if(n-Xz<Yz&&(Jg>>(n-Xz))X5 Wy=Uu[Xz].B3;ll Li=L0+Yo[Wy]Y0 Wd=Jg;Wd;Wd&=Wd-1){Zi Z4&u=Uu[Xz+Xv(Wd)];Wy+=u.end-u.B3;Li+=u.Wi Wx Jw=((1<<Y1 Yz,n-Xz))-1)&~Jg Zj;Jw;Jw&=Jw-1 Yb t=Xv(Jw),b=Xz+t Zr(needed[Xz*Yz+t]&~Jg)||Wy<Uu[b].B4||Wy>Uu[b].latest X5 combined=Jg|(1<<t),Jd=advance[combined],dest=(combined>>(Jd+1))*Ju+Yz+t-Jd;Za Z2=Xm;Zc Q9 Q3 z=0;z<Ju;++z W6 Qu=dp[m*Ju+z]Zr Qu==Xm X5 a=Xz+z-Yz;if(a>=0)Qu+=link[a*(4*Yz+1)+2*Yz+b-a]Zr Qu>Z2){Z2=Qu;Q9=m*Ju+z;}Vi Z2==Xm Zf Z2-=Hl*Za(Li*Uu[b].Zy)/B;if(Z2>Y4[Lr){Y4[Lr=Z2;back[(Jf+1)*W2+Lr=Q9;}}}dp.Qo(Y4)Wx z=max_element(dp.Ym,dp.Ym+Ju)-dp.Ym Zr dp[z]==Xm)Zd;Z8>p(N)Y9 end=N;Zb Jf=n;Jf>0;--Jf Yb Xz=Jf-Y2[z/Ju],idx=Xz+z%Ju-Yz;Zi Z4&u=Uu[idx];end-=u.end-u.B3;Bs(Lv+u.B3,Lv+u.end,p.Ym+end);z=back[Jf*W2+z];}Ur;To exactBudget(Zl Y6 N>18||Ld<=B)Zd;T4,L0),Z2(W4,B+1);Zh<Z1 char>Qw(W4);Z8>need(N,0);Uw)Zb p:V2)Jm|=1<<p;Z2[0]Q3 Vs=0;Vs<W4;++Vs Y6 Vs)Li[Vs]=Li[Vs&(Vs-1)]+O[Xv(Vs)]Zr Z2[Vs]>B X5 Wy=Qx(Vs)Y0 X1=(W4-1)^Vs;X1;X1&=X1-1 Jz=Xv(X1)Zr(Jm&~Vs)||Wy<Vx||Wy>Vu Zf ll Xc=Z2[Vs]+Li[Vs]*Wv Y9 dest=Vs|Bd Zr Xc<Z2[Lr){Z2[Lr=Xc;Qw[Lr=v;}}Vi Z2.Hq<=B){Z8>p(N)Y9 Vs=W4-1;Ud=Hr;k>=0;--k){Kt=Qw[Vs];Vs^=1<<Kt;}s.U6 p);Yj}To exactBitmaskDP(Zl,Ho Y6 N<2||N>15||J2;T4,L0)Y0 m=1;m<W4;++m)Li[m]=Li[m&(m-1)]+O[Xv(m)];Z8>need(N,0);Uw)Zb u:V2)Jm|=1<<u;Z4 Jn>{Vd NEG=-1e100;Ls>dp(Zs)W4*N,NEG);Zh<uint8_t>par(Zs)W4*N,255)Vh cw=Zy*Xo;Uw Ba!Jm&&Vx==0)dp[Zs)Bd*N+v]=-cw*B7)(L0*Wv)Y0 m=1;m<W4;++m Y6(m&1023
)La&&J2{}Y9 Wy=Qx(m)Zr Wy>=N Zf ll c=Li[m];Vd*Qn=&dp[Zs)m*N]Y0 Wd=((W4-1)^m);Wd;Wd&=Wd-1 Jz=Xv(Wd)Zr(Jm&~m)||Wy<Vx||Wy>Vu Um costTerm=cw*B7)(c*Wv),J7=NEG;Zc bestU=-1;Zb ub=m;ub;ub&=ub-1 Qy=Xv(ub)Vh Qu=Qn[u]Zr Qu<=-1e90 Um nv=Qu+V6*sv(Jl V9(Jl-costTerm;if(nv>J7){J7=nv;bestU=u;}Vi bestU>=0){Zx idx=Zs)(m|Bd)*N+v;if(J7>dp[idx]){dp[idx]=J7;par[idx]=(uint8_t)bestU;}}}}Zc B5=-1;Za bestVal=NEG;Uw W6 Qu=dp[Zs)(W4-1)*N+v]Zr Qu>bestVal){bestVal=Qu;B5=v;}Vi B5<0)Zd{};Z8>p(N)Y9 m=W4-1,Wz=B5;Ud=Hr;k>=0;--k){Kt=Wz;Zc Qp=par[Zs)m*N+Wz];m^=(1<<Wz);Wz=Qp;}Zd p;}Vh Zy=V5;Zb iter=0;iter<5 Bc;++iter W6 V6=V3(Xb?s.G:Jb.G));Z4 p=Q5=V4;Lh,0.5*(V5+Zy));}}Kf smallSearch(Zl,Ho){Z8>Wn(N),need(N);Uw)Zb u:V2)Jm|=1<<u;Z1 visits=0;Yv stopped=Zt Z4 dfs=[&](Z4&&self,Zc k,Zc Vs,ll Li,ll Xc,Za g,Za e)->Yq{if((++visits&4095)La&&Zp>=Zz)stopped=Hn if(stopped||Xc>B)Zd;if(k==N W6 f=logq(g)-Za(Xc)/B-0.002*e;if(f>We){s.U6 Wn);Yj}Zd;}Uw Ba!(Vs&Bd)&&Vu<k)Zd;Uw Y6(Vs&Bd)||(Jm&~Vs)||Vx>k X5 X0=k?Wn[k-1]:-1;Wn[k]=v;self(self,k+1,Vs|Bd,Li+Ku,Xc+Vy*Li+POUT[v]*Ku,g+sv(X0,v),e+rv(X0,v));}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;To exactWindowDP(Zl,Ho Y6 N<=15||J2;Zh<Z8>>C(N+1);Zh<ll>forcedO(N+1,L0)Y9 maxC=0;Yn<=Hu){Uw Y6 Vu<k)forcedO[k]+=Ku;Yy Vx<k&&Vu>=k)C[k].K4;}maxC=Xj maxC,Ws C[k]Yk)Zr maxC>20)Zd;}Zh<Z8>>bitOf(N+1,Z8>(N,-1));Yn<=Hu)Zb Hy<Ws C[k]Yk;++b)Hw[C[k][b]]=b;Z4 Jn>{Yu St{Zk Vs;X8 X0;Za Qu;Zc Qw;};Zh<Zh<pair<X8,X8>>>Hg(N+1);Zh<Zh<St>>lay(2);lay[0].Zn{0u,-1,Bl,-1});Ue HSIZE=1<<20,MAX_ST=24000;Zh<Zw>hkey(HSIZE,Hp);Z8>hval(HSIZE,-1),Tm;Tm.reserve(16384);Yn<Hu Y6(k&7)La&&J2{}Y9 B6=0,Jx=-1;Z8>elig;Uw)if(Vx<=k&&Vu>=k){elig.K4 Zr Vu==k Y6 Hw[v]>=0)B6|=1<<Hw[v];Vm Jx=v;}}Zc szK=Ws C[k]Yk,nextBit[22]Y0 Hy<szK;++b)nextBit[b]=bitOf[W8[C[k][b]];Yu EI{Zc v,ob,nb;Zk preq;};Zh<EI>einf;B8:elig){Yv blk=Zt Zk preq Q3 u:V2 Y6 Qq<k X5 bu=Hw[u]Zr bu>=0)preq|=1u<<bu;Vm{blk=Hn Xg}Vi!blk)einf.Zn{v,Hw[v],bitOf[W8[v],preq});}Z4&curL=lay[k&1];Z4&Jy=lay[!(k&1)];Jy.clear()Y0 Wy:Tm){hkey[Wy]=Hp;hval[Wy]=-1;}Tm.clear()Y0 si=0;si<Ws curL Yk;++si){Zi St&st=curL[si];Zk missM=K3 B6&~st.Vs;Zc nMiss=Qx(missM)+(Jx>=0?1:0)Zr nMiss>1 Zf ll Li=forcedO[k];Zk mm=st.Vs,proj=0;Y8 mm Yb b=Xv(mm);mm&=mm-1;Li+=O[C[k][b]]Y9 nb=nextBit[b]Zr nb>=0)proj|=1u<<nb;}for(Zi Z4&ei:einf Jz=ei.v;if(ei.ob>=0&&((st.Vs>>ei.ob)&1u)Ki nMiss==1 Y6 Jx>=0 Y6 v!=Jx Zf}Yy ei.ob<0||!((missM>>ei.ob)&1u)Zf Vi(ei.preq&~st.Vs)!=0 Zf Zk nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Vh lk=st.X0>=0?(V6*sv(st.X0,v)V9(st.X0,v)):Bl;Za nv=st.Qu+lk-Zy*Za(Li*Wv)*Xo;Zw Wo=((Zw)nm<<10)|(Zw)(v+1)Y9 h=Ji Wo*0x9e3779b97f4a7c15ULL)>>(64-20));Y8 hkey[h]!=Hp&&hkey[h]!=Wo)h=(h+1)&(HSIZE-1)Zr hkey[h]==Hp){hkey[h]=Wo;hval[h]=Ws Jy Yk;Tm.Zn h);Jy.Zn{nm,(X8)v,nv,si})Ts{Zc ix=hval[h]Zr nv>Jy[ix].Qu){Jy[ix].Qu=nv;Jy[ix].Qw=si;}}}Vi Jy.Xd)Zd{}Zr Jy Yk>MAX_ST){J9(Jy.Ym,Jy.Ym+MAX_ST,Jy.Qr,[](Zi St&a,Zi St&b){Zd a.Qu>b.Qu;});Jy.Wc(MAX_ST);}Hg[W8.reserve(Jy Yk)Zj Z4&v:Jy)Hg[W8.emplace_back(v.X0,v.Qw);}Z4&fin=lay[N&1]Zr fin.Xd)Zd{}Y9 bi Q3 i=1;i<Ws fin Yk;++i)if(fin[i].Qu>fin[bi].Qu)bi=i;Z8>ord(N)Y9 ci=bi;Ud=N;k>=1;--k){ord[k-1]=Hg[k][ci].W3;ci=Hg[k][ci].Xx;}Zd ord;}Vh Zy=V5;Zb it=0;it<5 Bc;++it W6 V6=V3(Xb?s.G:Jb.G));Z4 p=Q5=V4 Vh prevBest=We;Lh,0.5*(V5+Zy));Yy it>=1&&fabs(We-prevBest)<Wm)Xg}To ice(Zq&,RNG&,Za)Y9 main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Vd TL=atof(envs("ROUTE_TL","4.75"));RNG Ve(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL
+1);readAll();N=Ws Xw;L0=Xw;B=Xw;Qv.Wc(N);O.Wc(N);L6.Wc(N);POUT.Wc(N);Bk=0;Uj){Qv[i]=readReal();O[i]=Xw;L6[i]=Xw;POUT[i]=Xw;Bk+=Qv[i];anchorCost+=L6[i]*L0+O[i]*POUT[i];}SR.assign(Zs)N*N,0)Km<Zs)N*N;i++)SR[i]=Y1 readMilli(),100000u)Km<Zs)N*N;i++)SR[i]|=Y1 readMilli(),1000u)<<17;Zc M=Ws Xw;K8.W7,{});Ua.W7,{})Y0 e=0;e<M;e++Qy=Ws Xw-1,v=Ws Xw-1;K8[u].K4;V2.Zn u);}lo.Wc(N);hi.Wc(N);Uj){lo[i]=Ws Xw-1;hi[i]=Ws Xw-1;}U=Bk+100.0*(Hr);Xo=V5/B7)B;propagateWindows();Uj)data0[i]={Zc(O Ly,Lz}Vh maxRowS Q3 Un<N;a++W6 m Q3 Hy<N;b++)m=Xj m,sv(Q1);maxRowS+=m;}Tb=Xj V5,Bk+0.7*maxRowS);toll=.15;slotPrices();Hd(V5/Tb);U7;Zh<pair<string,Z8>>>Q7;Z8>edf=K2[](Zc,Qa Vv(v);}Lo edf.Xd||!Xk(edf)){V8 none(N,0);edf.clear();edfFrom(none,0,&edf);}Q7.Zn{"edf",edf}Lo N>1)Q7.Zn{"sidney",Q6(sidneyOrder(Y1 TL*0.14,Zp+0.55)))}Lo N>1)Q7.Zn{"nn",K2[](Zc X0,Qa X0<0?1e-9*Vv(v):wEdge(X0,v);})})Vh Qt=0;if(N>1&&N<=600)Q7.Zn{"cc",Q6(cycleCoverPath(Qt))}Lo N>10)jointSeeds(Q7,Ve,TL*0.13);Zq Wz;Yv have=Zt Za bestSeedF=-Z9;ll Wk=numeric_limits<ll>::Xj)Zj Z4&[name,p]:Q7 Y6!Xk(p)Zf ll c=V4 Vh f=scoreF(p);Yv better=!have||(c<=B&&(Wk>B||f>bestSeedF))||(c>B&&Wk>B&&c<Wk)Zr better){Wz.U6 p);have=Hn bestSeedF=f;Wk=c;}Vi!have Y6!Xk(edf))Zd 1;Wz.U6 edf);}Ys(Wz);Yv exact=N<=10&&smallSearch(Wz,TL*0.8)Zr N>=2&&!exact){exactBudget(Wz)Zr N<=15)exactBitmaskDP(Be 0.30,Zp+0.6));Vm exactWindowDP(Be 0.25,Zp+0.45)Lo Wz.Xc>B){Hm(Wz,Ve,7,1,1e10,TL*0.2)Y0 Jq=0;Jq<8&&Wz.Xc>B&&Zp<TL*0.18;++Jq)mergeChains(Wz,Ve,0,N,1e6)Y0 restart=0;Wz.Xc>B&&Zp<TL*0.96;++restart){Zq Tn=Wz;if(restart%3==1){Zi Z4&p=Q7[Zv(Q7 Yk)].Xx;if(Xk(p))Tn.U6 p);}budgetPhase(Tn,Ve,Y1 TL*0.96,Zp+TL*0.065)Lo Tn.Xc<Wz.Xc)Wz=Lt(Tn)Zr Wz.Xc>B)Hm(Wz,Ve,7,1+Zv(5),1e10,TL*0.96);}}Ys(Wz);{Zc mobility=0;Wb)mobility+=hi[i]-lo[i]Vh cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;anneal(Wz,Ve,TL*(N<50?.962:cutoff),.7);Wz=Xb?Wz:Jb;if(N>=50&&!Xb W6 tm=Zp Zr Kj)net.solve(Be.945,tm+TL*0.05));buildNetEdges()Vh preBF=We;Ze Band w;w.apply(Wz,Ve,TL*.98)Zr Kj&&We>preBF+Wm&&Zp<TL*.990){Wz=Jb;net.solve(Be.992,Zp+TL*0.015),Tp,Kj-960));}}}Zq s=Xb?Wz:Jb;polish(s,TL*0.994)Zr!Xb&&Zp<TL){s=Jb;polish(s,TL);}}ice(Wz,Ve,TL);Qz&out=Xb?Wz.p:Jb.p;string buf Ql){buf+=to_string(out[Bm?Hr-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;To ice(Zl,RNG&r,Za Kq Y6!Kj||Xb||Zp>=Kq)Zd;s=Jb;Zo w;U0(w.Ul,N,4);w.U6 s)Vh Jv=Vq;Qe=3*Jv;Ug=layers;Zb reps=0;Zp<Kq;reps++){Zb it=0;it<64;it++){Ub m Zr!quick(s,r,m)Um x=Vz,1)Zr x<=-Qe||!Yr,m)Ki x>0&&H9(W9){X7;}Yy!Jt(s,w,m,x,1.,1.,Ug)Ki Xk(Z5)){s.U6 Z5);Yj}s=Jb;w.Vc=0;w.U6 s);}tick++;}}
