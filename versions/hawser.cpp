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
#define Z3 s.p
#define Z4 auto
#define Z5 v=0;v<N;
#define Z6 Ze inline
#define Z7 Zg<Zc
#define Z8 numeric_limits<Za>::infinity()
#define Z9 ){Zc
#define Ya Zb i=0;i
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
#define Yp recent.count
#define Yq Zd true;
#define Yr struct
#define Ys void
#define Yt bool
#define Yu Zh Zk
#define Yv s.PP
#define Yw offerBest
#define Yx count
#define Yy width
#define Yz ;Zb
#define Y0 next
#define Y1 min(
#define Y2 else
#define Y3 precedenceBlock(s
#define Y4 (Zc a,Zc b)
#define Y5 while(
#define Y6 ){if(
#define Y7 prefix
#define Y8 ;Zc
#define Y9 sizeof(Zc)
#define Xa cost
#define Xb weight
#define Xc distance
#define Xd IN[IP]>='0'&&IN[IP]<='9')
#define Xe empty()
#define Xf right
#define Xg break;
#define Xh Z9 a=m.a,b=m.b,c
#define Xi max(
#define Xj impossible
#define Xk 524287)
#define Xl INV_B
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
#define X2 side
#define X3 Z3[k]
#define X4 validOrder
#define X5 int16_t
#define X6 preferred
#define X7 forbidden
#define X8 RNG&rng
#define X9 Zh Za
#define Va rng.Y0()
#define Vb rng
#define Vc total
#define Vd iters
#define Ve }if(
#define Vf Y2 if(
#define Vg 131071)
#define Vh scale
#define Vi Ze Za
#define Vj ;Za
#define Vk Ze Zc
#define Vl delta
#define Vm netEdgeTotal
#define Vn hi[v]
#define Vo &65535
#define Vp applyMove(s,m)
#define Vq mask
#define Vr >>17)
#define Vs smithRatio
#define Vt before
#define Vu recent.Y0
#define Vv lo[v]
#define Vw PIN[v]
#define Vx Zb Z5
#define Vy Yg[v]
#define Vz pred[v]
#define V0 1.0/Xi 1.0,Qsum+
#define V1 fullCost(p)
#define V2 1.0
#define V3 slope
#define V4 Zh Zc
#define V5 Zg<char>
#define V6 -0.002*rv
#define V7 pred
#define V8 coalFwd
#define V9 Zb k
#define Ua constexpr Zc
#define Ub m.c
#define Uc x=Z3[a],y=Z3
#define Ud m.a
#define Ue BEST.p.Xe
#define Uf Ya<N;i++
#define Ug Yz a=0;a<N;
#define Uh Move
#define Ui )Zf Za
#define Uj a=0;a
#define Uk deltaF(s,m
#define Ul (IN[IP++]-'0')
#define Um frac
#define Un clamp(
#define Uo considerRoute(s,p)
#define Up dGi;s.Ei+=m.dEi;s.syncGE(
#define Uq coalBwd
#define Ur units
#define Us chain
#define Ut Za Zy,Za Zx
#define Uu Yn[b]-Yn[a]
#define Uv .001+38*Y1.01,Yh)
#define Uw s.at
#define Ux Z3[i
#define Uy prepareIncoming()
#define Uz Yv[b]-Yv[a]
#define U0 accepted
#define U1 makeCandidates()
#define U2 r.Z2
#define U3 IN[IP]==
#define U4 v:succ[u]
#define U5 Ya<N;++i
#define U6 Vx v++)if(rem[v]
#define U7 resize
#define U8 bits
#define U9 BEST_F
#define Wa invT
#define Wb freeAll
#define Wc multiplier
#define Wd reject
#define We memory0
#define Wf tokens
#define Wg offset
#define Wh fill_n
#define Wi bestSeedCost
#define Wj u][v]
#define Wk 1e-12
#define Wl order
#define Wm key
#define Wn carry
#define Wo feasibleSamples
#define Wp Z6 Yt
#define Wq (Zc)
#define Wr V9=a;k<b;k++
#define Ws deltaBlock(s,m)
#define Wt Vw+O[v]*POUT[v]
#define Wu len
#define Wv ;}Zc
#define Ww pos
#define Wx depth
#define Wy BADN
#define Wz cells
#define W0 first
#define W1 size
#define W2 init(
#define W3 >>32)
#define W4 assign(N
#define W5 Zn::Xc
#define W6 k+1]
#define W7 s,m)
#define W8 Zc v){Zd
#define W9 Xa+=m.dC;s.Gi+=m.Up)
#define Qa cur
#define Qb rebuild
#define Qc prevDepth
#define Qd costPrice
#define Qe incumbent
#define Qf candidate
#define Qg 1ULL<<
#define Qh .jobs
#define Qi ){Za
#define Qj Vb.uni()
#define Qk ;Ym<N;k++
#define Ql rank
#define Qm row
#define Qn swap
#define Qo prev
#define Qp hi[u]
#define Qq end()
#define Qr a,b)
#define Qs memcpy
#define Qt coverBound
#define Qu win
#define Qw val
#define Qx parent
#define Qy __builtin_popcount
#define Qz Z9 u
#define Q0 Zh Z7>
#define Q1 ;memmove(p
#define Q2 =0;Zb
#define Q3 cutoff=Xi 0.,ans.Wm-noise)-center
#define Q4 solveLinear(V3,Zy)Zr p.Xe)Xg ll c
#define Q5 repairToward
#define Q6 seeds
#define Q7 alpha
#define Q8 prior
#define Q9 feasibleMove
#define Ja from
#define Jb shift
#define Jc dueOrder
#define Jd layer
#define Je selected
#define Jf m.dGi
#define Jg Zc((
#define Jh m.dEi
#define Ji m.b
#define Jj Yz Z5++v
#define Jk u,v)
#define Jl need[v]
#define Jm solveLinear=[&](Za V3,Za Zy)->Z7
#define Jn >>19)
#define Jo alternatives(s);U1;initQ(Zt);Uy
#define Jp pass
#define Jq gap
#define Jr edgeScale
#define Js coin
#define Jt span
#define Ju available
#define Jv mustFresh
#define Jw nxtL
#define Jx Z9 v
#define Jy Z3.data()
#define Jz s,Vb,m
#define J0 Zo>=Zz)Zd
#define J1 refreshValues(s);refreshBad(s)
#define J2 v=0;Y5 Xd v=v*10
#define J3 x=Z3[p1],y=Z3[p2
#define J4 Yf Xh=m.j,d=Ub+1
#define J5 bestV
#define J6 PREFN
#define J7 nth_element
#define J8 short
#define J9 netEdgeFreq
#define Ka netStrength
#define Kb job
#define Kc Ze Z7
#define Kd Ze Yt
#define Ke Vx++v
#define Kf Zh{Zd
#define Kg lo[u]
#define Kh r.Y0()
#define Ki Zi Zw i=0;i
#define Kj ;Zh Zj M=0x1FFFFu;Jf=Jg n1&M)
#define Kk 56&15)<activeP&&na)u=active[(
#define Kl .001
#define Km BEST
#define Kn Mask
#define Ko m.dC
#define Kp p[k]
#define Kq O[v]
#define Kr Yg[u]
#define Ks y==x||y==x+1)Yb
#define Kt Y4{Zd(a<0||b<0)
#define Ku changed
#define Kv .000002
#define Kw ranking
#define Kx choices
#define Ky scheduleBy(
#define Kz (Zj)
#define K0 Zm v)
#define K1 Zk,Zn&w
#define K2 Zy=Y1 1e6,Zy*2.5+0.5);Vf Zy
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
#define Hm back()
#define Hn N-1
#define Ho template<class
#define Hp net.n
#define Hq Xq&&Zt
#define Hr Qu.Vc
#define Hs N;++k
#define Ht crossed[u]
#define Hu bitOf[k]
#define Hv pair<Zc,Zc
#define Hw b=0;b
#define Hx temp+(b-a)
#define Hy Z9 p1=Ud,p2=Ub
#define Hz Uh m Zr!propose(Jz)Ui d=Uk
#define H0 Za)Gi*0.001;E=(Za)Ei*0.001
#define H1 ;Jh=Jg n1 Vr+(n2 Vr+(n3 Vr
#define H2 Jh+=Jg t Vr+(z Vr)-Jg l Vr
#define H3 Wn>=0?Wn:coins[Va&4095]/Wa
#define H4 >>16
#define H5 )if(
#define H6 (branch?Xv:Z1)
#define H7 Zh Yf Xh=Ub,lenA=b-a,lenB
#define H8 seen
#define H9 ==0
#define La ){Z4
#define Lb s.Xa
#define Lc ]Zr v<0)Yb
#define Ld Yu,RNG&r,Uh&m
#define Le ;Zj e=Zl[x][y]
#define Lf Uo Zr c>B)K2>V2)Zy=Xi V2
#define Lg ctx
#define Lh ANC_W
#define Li indeg
#define Lj place
#define Lk fresh
#define Ll merit
#define Lm extension
#define Ln chainStep
#define Lo )Zr
#define Lp Z6 Za
#define Lq Yb Zc
#define Lr dest]
#define Ls Zg<Za
#define Lt std::move
#define Lu ;}Y2
#define Lv refresh(s
#define Lw Z3.Yk
#define Lx Zy,Zx
#define Ly tableQ[u]
#define Lz [i])
#define L1 i][j]
#define L2 Xx i,Zc j
#define L3 -Jg o1 Vr+(o2 Vr+(o3 Vr
#define L4 Zr t>Zz)Xg Za Um=(t-Xy)
#define L5 w=Xi 0,Xi LOK[j]-sh,HIK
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
#define Tq Xi 0
#define Tr logq(G
#define Ts 0;Za
#define Tt Ub+1
#define Tu tax[Wj
#define Tv .002*rv
#define Tw Zc(L6 Lz,X5(lo Lz,X5(hi Lz
#define Tx Ji-Ud,y=Tt-Ji,t Yj Zr x
#define Ty minv[j]
#define Tz )Zf if(
#define T1 invQ[v]
#define T2 Ud=a;Ji
#define T3 Us[1]Qh
#define T4 w[Zq)a*n+nxt
#define T5 Z9 L5[j]+sh));mx=Xi mx
#define T6 V4 W1=1<<N;Zg<ll>Lg(W1
#define T7 rev
#define T8 bid
#define T9 -Yn
#define Ba i+1
#define Bb &&Zo<Zz
#define Bc (1<<v)
#define Bd Qa,Y1 TL*
#define Be BADA[U2(Wy)]
#define Bf p+x,Y9*y)
#define Bg s.Qb(Ud,Ub);
#define Bh SR[Zq)a*N+b]
#define Bi Jf+=Jg t&Vg+(z&Vg)-Jg
#define Bj <oldP&&Yp>=4){v=Vu[u]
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
#define Bu crossVal
#define Bv shock
#define Bw scal
#define Bx timeoutR
#define By bound
#define Bz ratio
#define B1 __builtin_popcountll
#define B2 begin
#define B3 earliest
#define B4 bestLast
#define B5 mustBitMask
#define B6 }Yc
#define B7 (Za
#define B8 Zb v
Yr RNG{Zv s;explicit RNG(Zv x):s(x?x:88172645463325252ULL){}Zv Y0(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Za uni(){Zd(Y0()>>11)*(V2/9007199254740992.0)Wv Z2(Zc n){Zd Wq(((Y0()W3*(Zv)Kz n)W3;}};Ze Zh char*envs(Zh char*k,Zh char*d){Zh char*v=getenv(k);Zd v?v:d;}Ze V5 IN;Ze Zw IP=0;Yc readAll(){IN.U7(1<<22);Zw Wu=0 Zi;;Y6 Wu==IN Yi)IN.U7(IN Yi*2);Zw r=fread(IN.data()+Wu,1,IN Yi-Wu,stdin)Zr r==0)Xg Wu+=r;}IN.U7(Wu);IN.Zm 0);B6 skipWs(){Y5 IN[IP]&&(U3' '||U3'\n'||U3'\r'||U3'\t'||U3'\v'||U3'\f'))IP++;}Ze ll Xt{skipWs();ll J2+Ul;Zd v;}Ze Zj readMilli(){skipWs();Zj J2+Kz Ul;v*=1000;if(U3'.'){IP++;Zj Vh=100;Y5 Xd{v+=Vh*Kz Ul;Vh/=10;}}Zd v;}Vi readReal(){skipWs()Vj J2+Ul Zr U3'.'){IP++Vj f=0.1;Y5 Xd{v+=Ul*f;f*=0.1;}}Zd v;}Vk N;Ze ll L0,B;Ze Ls>Qv;Ze Zg<ll>O,L6,POUT;Ze Zg<Zj>SR;Ze Zg<Z7>>K3,V7;Kc>lo,hi;Vi Bk,U;Z6 Zj sr Kt?0u:Bh;}Lp sv Kt?Bl:B7)(Bh&0x1FFFFu)*0.001;}Lp rv Kt?Bl:B7)(Bh Vr*0.001;}Lp logq(Za G){Zd U==0?Bl:log(Xi Bk+G,Wk));}Vi Xl=V2;Lp dlogqFast(Za G,Za invQG,Za dG Y6 U==0)Zd Bl;if(invQG>V2||Bk+G+dG<V2)Zd Tr+dG)-Tr)Vj x=dG*invQG;if(x>=0.05||x<=-0.05)Zd Tr+dG)-Tr);Zd x*(V2-x*(0.5-x*(V2/3.0-x*0.25)));}Lp fastAccept(Za z Qi zc=z>-20.0?z:-20.0;zc=zc<Bl?zc:Bl;int32_t U8=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Qs(&r,&U8,sizeof r)Vj v=z>-20.0?B7)r:Bl;Zd z>=Bl?V2:v;}Kd Bm;Ze ll anchorCost;Ze ll fullCost(Q0&p){ll Lg=0,c=anchorCost;Zb a:p){c+=L6[a]*Lg;Lg+=O[a];}Zd c;B6 fullGEi(Q0&p,ll&Gi,ll&Ei){Gi=Ei=0;Ym+1<N;k++){Zj v=SR[Zq)Kp*N+p[W6];Gi+=v&0x1FFFFu;Ei+=v>>17;}B6 fullGE(Q0&p,Za&G,Za&E){ll Gi,Ei;fullGEi(p,Gi,Ei);G=(H0;}Vi scoreF(Q0&p Qi G,E;fullGE(p,G,E);Zd Tr)-B7)V1/B7)B-0.002*E;}Kd X4(Q0&p Y6(Zc)p Yi!=N)Yb Z7>Ww(N,-1)Qk Y6 Kp<0||Kp>=N||Ww[Kp]!=-1)Yb Ww[Kp]=k;}Yd{if(Ww[u]<Kg||Ww[u]>Qp)Yb Zb U4)if(Ww[u]>=Ww[v])Yb}Yq}Yr Data{Zc o,p;X5 e,l;};Ze Data data0 Yj;Kc>topo;Vk Lh=0;Ze Zg<Zv>L7,L8;Wp isAnc Y4{Zd(L7[Zq)a*Lh+(b>>6)]>>(b&63))&1ULL;}Wp hasInter Y4{Zh Zv*da=&L8[Zq)a*Lh],*ab=&L7[Zq)b*Lh]Yz w=0;w<Lh;++w)if(da[w]&ab[w])Yq Yb}Wp Bn Y4{Zd a!=b&&!isAnc(Qr&&Xi lo[a]+1,lo[b])<=Y1 hi[a]+1,hi[b])&&!hasInter(Qr;B6 propagateWindows(){Z7>Li(N,0);Yd Zb U4)Li[v]++;topo.clear();Z7>st;Yd if(!Li[u])st.Zm u);Y5!st.Xe Qz=st.Hm;st.pop_back();topo.Zm u)Yz U4 H5--Li[v]H9)st.K0 Wv W=(N+63)/64;Lh=W;Zg<Zv>desc(Zq)N*W,0),anc(Zq)N*W,0)Yz i=Hn;i>=0;i--Qz=topo[i]Yz U4){desc[Zq)u*W+v/64]|=Qg(v%64)Yz w=0;w<W;w++)desc[Zq)u*W+w]|=desc[Zq)v*W+w];}}Uf Jx=topo[i]Yz u:Vz){anc[Zq)v*W+u/64]|=Qg(u%64)Yz w=0;w<W;w++)anc[Zq)v*W+w]|=anc[Zq)u*W+w];}}L7=anc;L8=desc;Z4 members=[&](Zh Zg<Zv>&bs,Zc u){Z7>out;Zb w=0;w<W;w++){Zv x=bs[Zq)u*W+w];Y5 x Z9 b=Xm(x);out.Zm w*64+b);x&=x-1;}}Zd out;}Yz round=0;round<4;round++){Yt Ku=Zs Zb i=Hn;i>=0;i--Qz=topo[i];Z7>d=members(desc,u)Zr d.Xe)Zf Z7>hs;B8:d)hs.Zm Vn);sort(hs.Yk,hs.Qq)Y8 Z1=Qp Zi Zw k=0;k<hs Yi;k++)Z1=Y1 Z1,hs[k]-Wq(k+1)Lo Z1<Qp){Qp=Z1;Ku=Hj}}Uf Jx=topo[i];Z7>a=members(anc,v)Zr a.Xe)Zf Z7>ls;Zb u:a)ls.Zm Kg);sort(ls.rbegin(),ls.rend())Y8 Z1=Vv Zi Zw k=0;k<ls Yi;k++)Z1=Xi Z1,ls[k]+Wq(k+1)Lo Z1>Vv){Vv=Z1;Ku=Hj}Ve!Ku)Xg}}Kd edfFrom(Zh V5&L9,Zc Xy,Z7>*out=nullptr){Z7>Li(N,0);Yd if(!L9[u])Zb U4)Li[v]++;Zg<Z7>>bucket(N+1);priority_queue<Hv>,Zg<Hv>>,greater<Hv>>>ready;Z4 release=Xx v,Zc k Y6 Vv<=k)ready.push({Vn,v});Y2 bucket[Vv].K0;};Yd if(!L9[u]&&Li[u]H9)release(u,Xy)Yz k=Xy;k<N;k++){B8:bucket[k])ready.push({Vn,v});bucket[k].clear(Lo ready.Xe)Yb Z4[h,v]=ready.top();ready.pop(Lo h<k)Yb if(out)out->K0 Yz w:K3[v]H5--Li[w]H9)release(w,k+1);}Yq}Ho
Priority,class OnPick>Kc>Ta(Priority Bo,OnPick onPick){Z7>Bp(N),due(N),Wl;V5 L9(N)Jj){Bp[v]=Vz Yi;++due[Vn];}Ym<Hs Z9 Yx=0,cut=k Zi;cut<N;++cut){Yx+=due[cut]Zr Yx>=cut-k+1)Xg}Zc Z1=-1,X0=k?Wl.Hm:-1;Za Xn=-Z8 Jj Y6 L9[v]||Bp[v]||Vv>k||Vn>cut||Vn<k Ui x=Bo(X0,v)Zr x>Xn){Z1=v;Xn=x;}Ve Z1<0)Zd{};Wl.Zm Z1);L9[Z1]=1;--due[hi[Z1]]Yz v:K3[Z1])--Bp[v];onPick(Z1);}Zd Wl;}Kc>Ky Zh function<Za(Zc,Zc)>&Bo){Zd Ta(Bo,[]Wq{});}Kc>Q5(Q0&desired){Z7>Ql(N)Qk)Ql[desired[k]]=k;Zd Ky Xx,W8-B7)Ql[v];});}Vi Tb=V2;Lp wEdge Y4{Zd sv(Qr-0.002*Tb*rv(Qr;}Vi Vs(W8 Kq==0?1e18:B7)Vw/B7)Kq;}Yr Dinic{Yr E{Zc to;Za cap;Zc T7;};Zg<Zg<E>>g;Z7>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Ys add(Zc a,Zc b,Za c){g[a].Zm{b,c,Wq g[b]Yi});g[b].Zm{a,0,Wq g[a]Yi-1});}Yt bfs(Zc s,Zc t){fill(lvl.Yk,lvl.Qq,-1);lvl[s]=0;Z7>q{s}Ki<q Yi;i++)for(Z4&e:g[q[i]]H5 e.cap>Wk&&lvl[e.to]<0){lvl[e.to]=lvl[q[i]]+1;q.Zm e.to);}Zd lvl[t]>=0;}Za dfs(Zc v,Zc t,Za f Y6 v==t)Zd f;Zb&i=it[v];i<Wq g[v]Yi;i++){E&e=g[v][i]Zr e.cap>Wk&&lvl[e.to]==lvl[v]+1 Qi d=dfs(e.to,t,Y1 f,e.cap)Lo d>Wk){e.cap-=d;g[e.to][e.T7].cap+=d;Zd d;}}}Zd 0;}Za K4(Zc s,Zc t Qi f=0;Y5 bfs(s,t)){fill(it.Yk,it.Qq,0);Y5 Za d=dfs(s,t,1e300))f+=d;}Zd f;}V5 sourceSide(Zc s){V5 H8(g Yi,0);Z7>q{s};H8[s]=1 Ki<q Yi;i++)for(Z4&e:g[q[i]]H5 e.cap>Wk&&!H8[e.to]){H8[e.to]=1;q.Zm e.to);}Zd H8;}};Kc>Bq(Zh V5&inSet){Z7>X1(N,0)Yz Z5 v++H5 inSet[v])Zb u:Vz)if(inSet[u])X1[v]++;priority_queue<pair<Za,Zc>>pq;Vx v++H5 inSet[v]&&!X1[v])pq.push({Vs(v),-v});Z7>out;Y5!pq.Xe Jx=-pq.top().Xv;pq.pop();out.K0 Yz w:K3[v]H5 inSet[w]&&--X1[w]H9)pq.push({Vs(w),-w});}Zd out;}Kc>sidneyOrder(Hk){V5 rem(N,1)Y8 K5=N;Z7>out;Y5 K5>0 Bb){Z7>avail;U6){Yt ok=Hj Zb u:Vz)if(rem[u]){ok=Zs Xg}if(ok)avail.K0 Wv zero=-1;B8:avail)if(Kq==0){zero=v;Xg}if(zero>=0){out.Zm zero);rem[zero]=0;K5--;Zf}Zc J5=avail[0]Yz v:avail)if(Vs(v)>Vs(J5))J5=v;V5 A(N,0);A[J5]=1;Za K6=Vs(J5),Vh=1;U6)Vh+=Vw+K6*Kq Yz iter=0;iter<40;iter++Z9 s=N,t=N+1;Dinic d(N+2)Vj Ww=0;U6 Qi w=Vw-K6*Kq Zr w>0){d.add(s,v,w);Ww+=w;}Vf w<0)d.add(v,t,-w)Yz u:Vz)if(rem[u])d.add(v,u,1e300);}Za f=d.K4(s,t)Zr Ww-f<=1e-9*Vh)Xg V5 X2=d.sourceSide(s),C(N,0)Vj sp=0,so=0;Zc cnt=0;U6&&X2[v]){C[v]=1;sp+=Vw;so+=Kq;cnt++;Ve!cnt||so<=0)Xg Za nl=sp/so;if(nl<=K6*(1+Wk))Xg K6=nl;A=C;}Z7>part=Bq(A)Yz v:part){out.K0;rem[v]=0;K5--;}Ve K5>0)B8:Bq(rem))out.K0;Zd out;B6 jointSeeds(Zg<pair<string,Z7>>>&Q6,X8,Hk){Zg<ll>extra(N*N),initial(N);Yo++u)Ke){ll inversion=Xi 0LL,Kq*L6[u]-O[u]*Vw);extra[u*N+v]=inversion;initial[v]+=inversion;}X9 prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zi Za Zy:prices Y6 Zo>Zz)Xg Z4 loss=initial;Z4 Xn=Xx X0,W8 wEdge(X0,v)/Tb-Zy*Za(loss[v])/B+0.04*Qj/N;};Z4 picked=Xx u){Ke)loss[v]-=extra[u*N+v];};Z4 Wl=Ta(Xn,picked)Zr X4(Wl))Q6.Zm{"joint",Lt(Wl)});}}Kc>assignment(Zh Ls>&w,Zc n,Za sign){X9 INF=Z8;Ls>u(n+1,0),v(n+1,0),minv(n+1);Z7>p(n+1,0),way(n+1,0);V5 used(n+1)Yz i=1;i<=n;i++){p[0]=i;Zc j0=0;fill(minv.Yk,minv.Qq,INF);fill(used.Yk,used.Qq,0);do{used[j0]=1;Zc i0=p[j0],j1=Ts Vl=INF;X9*Qm=&w[Zq)(i0-1)*n]Yz j=1;j<=n;j++H5!used[j]Qi Qa=sign*Qm[j-1]-u[i0]-v[j]Zr Qa<Ty){Ty=Qa;way[j]=j0;Ve Ty<Vl){Vl=Ty;j1=j;}}Xr<=n;j++H5 used[j]){u[p[j]]+=Vl;v[j]-=Vl Lu Ty-=Vl;j0=j1;}Y5 p[j0]!=0);do{Zc j1=way[j0];p[j0]=p[j1];j0=j1;}Y5 j0);}Zd p;}Kc>cycleCoverPath(Za&Qt Z9 n=N+1;X9 FORBID=-1e7;Ls>w(Zq)n*n,FORBID)Ug a++)Zb Hw<N;b++Y6!Bn(Qr)Zf w[Zq)a*n+b]=wEdge(Qr;}Vx v++Y6 Vv==0)w[Zq)N*n+v]=0;if(Vn==Hn)w[Zq)v*n+N]=0;}Z4 p=assignment(w,n,-1);Z7>nxt(n)Yz
j=1;j<=n;j++)nxt[p[j]-1]=j-1;Qt Q2 Uj<n;a++)Qt+=T4[a]];Z7>cyc(n,-1);Z4 label=[&](){fill(cyc.Yk,cyc.Qq,-1)Y8 c Q2 s=0;s<n;s++H5 cyc[s]<0 Z9 x=s;Y5 cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;}Zd c;}Y8 ncyc=label();Y5 ncyc>1 Qi Z1=-Z8;Zc ba=-1,bb=-1;Zb Uj<n;a++Qi wa=T4[a]]Yz b=a+1;b<n;b++H5 cyc[a]!=cyc[b]Qi g=T4[b]]+w[Zq)b*n+nxt[a]]-wa-w[Zq)b*n+nxt[b]]Zr g>Z1){Z1=g;ba=a;bb=b;}}}Qn(nxt[ba],nxt[bb]);ncyc=label();}Z7>path;Zb x=nxt[N];x!=N;x=nxt[x])path.Zm x);Zd path;}Yr Zp{Z7>p,Ww;Zg<ll>PO,PP;ll Xa=0,Gi=0,Ei=Ts G=0,E=0,invQG=V2;Ys syncGE(){G=(H0;invQG=(Bk+G>=V2)?(V2/(Bk+G)):2.0;}Ys W2 Q0&perm){p=perm;Ww.W4,0);PO.W4+1,0);PP.W4+1,0);Qb(0,Hn);Xa=V1;fullGEi(p,Gi,Ei);syncGE();}Ys Qb(Zc a,Zc c){V9=a;k<=c;k++){Ww[Kp]=k;PO[W6=PO[k]+O[Kp];PP[W6=PP[k]+L6[Kp];}}Za F()Kf Tr)-B7)Xa*Xl-0.002*E Wv at(Zc k)Kf(k<0||k>=N)?-1:Kp;}};Yr Uh{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z6 Ys deltaBlock(Yu,Uh&m Xh=Ub;Zc pa=Uw(a-1),x1=Z3[a],xb=Z3[b-1],y1=Z3[b],yc=Z3[c],nc=Uw(c+1);Zj o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Kj+(n2&M)+(n3&M))-Jg o1&M)+(o2&M)+(o3&M))H1)L3);ll OA=Uu,PA=Uz,OB=Yn[c+1]T9[b],PB=Yv[c+1]-Yv[b];Ko=OB*PA-OA*PB;}Wp precedenceBlock(H7=c-b+1;if(lenA<=lenB){Wr)Zb y:K3[X3]Z9 q=Yg[y]Zr q>=b&&q<=c)Yb}}Y2{V9=b;k<=c;k++)Zb x:V7[X3]Z9 q=Yg[x]Zr q>=a&&q<b)Yb}}Yq}Wp feasibleBlock(H7=c-b+1;Wr)if(k+lenB>hi[X3])Yb V9=b;k<=c;k++H5 k-lenA<lo[X3])Yb Zd Y3,m);}Z6 Ys applyBlock(Yf Z9*p=Jy+Ud,x=Tx<y){Qs(t,p,Y9*x)Q1,Bf;Qs(p+y,t,Y9*x)Lu{Qs(t,Bf Q1+y,p,Y9*x);Qs(p,t,Y9*y);}Bg}Z6 Ys deltaSwap(Yu,Uh&m Hy;Zc J3],a=Uw(p1-1),b=Z3[p1+1],c=Z3[p2-1],d=Uw(p2+1);Zj o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Kj+(n2&M)+(n3&M)+(n4&M))-Jg o1&M)+(o2&M)+(o3&M)+(o4&M))H1+(n4 Vr)L3+(o4 Vr);ll OM=Yn[p2]T9[p1+1],PM=Yv[p2]-Yv[p1+1];Ko=(O[y]-O[x])*PM+O[y]*L6[x]+OM*L6[x]-O[x]*L6[y]-OM*L6[y];}Wp K7(Zh Yf Hy,J3]Yz z:K3[x]Z9 q=Yg[z]Zr q>p1&&q<=p2)Yb}Zb z:V7[y]Z9 q=Yg[z]Zr q>=p1&&q<p2)Yb}Yq}Wp Tc(Zh Yf Hy,J3]Zr hi[x]<p2||lo[y]>p1)Yb Zd K7(W7;}Z6 Ys applySwap(Yf){Qn(Z3[Ud],Z3[Ub]);Bg}Z6 Zc pickDist(X8 Y6 N<=1)Zd 1;Zv r=Va;Zj hi32=Kz(r W3,lo32=Kz r;Zc lim=(lo32<3435973837u)?Y1 Hn,12):(Hn);Zd 1+Wq(((Zv)hi32*Kz lim)W3;}Ze Zg<Z7>>X6;Kc>PREF,J6;Vi res Yj,T8 Yj,Xb Yj Yj,Q7,bPrice,Td;Vk Wx;Vi tax Yj Yj,toll;Ze ll prof Yj Yj;Vk lowP Yj,highP Yj;Yc slotPrices(){Ye Z9 l=0,n=0;ll a Yj Yz Z5 v++H5 u!=v Y6 isAnc(Jk||Vn<=Kg)++l;Vf!isAnc(v,u)&&Vv<Qp)a[n++]=Kq*L6[u]-O[u]*Vw;}sort(a,a+n);ll*p=prof[u];p[l]=0;Ym<n;++k)p[l+W6=p[l+k]+a[k]Y8 x=lowP[u]=Xi l,Kg),y=highP[u]=Y1 l+n,Qp);ll Br=*min_element(p+x,p+y+1)Yz k=x;k<=y;k++)Kp-=Br;}Yd Vx v++Z9 l=Xi lowP[u],lowP[v]-1),r=Y1 highP[u],highP[v]-1)Zr l>r){Tu=1e5;Zf}Z4 f=Xx k){Zd prof[u][k]+prof[v][W6;};Y5 l<r Z9 m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Y2 r=m;}Tu=Xl*f(l);}B6 K8(Za t){Q7=.72;bPrice=.55;Td=.48;Wx=4;Yo++u)Ke)Xb[Wj=Bn(Jk?sv(Jk*t-Tv(Jk-toll*Tu:-1e9;Zb Jp=0;Jp<Wx;++Jp){U5 Qi Z1=-1e6,Xv=Z1;Xr<N;++j Qi q=Jp%2?Xb[j][i]-res[j]:Xb[L1-T8[j]Zr q>Z1)Xv=Z1,Z1=q;Vf q>Xv)Xv=q;Ve Xv<-10)Xv=Z1<-10?0:Z1;Za&x=Jp%2?T8[i]:res[i];x=.55*x+.45*(bPrice*Xv+(1-bPrice)*Z1);}}B6 alternatives(Yu){Zb Jp=0;Jp<2;++Jp){U5 Qi Z1=-1e6;Xr<N;++j Y6 Yg[Jp%2?i:j]==1+Yg[Jp%2?j:i]Ui q=Jp%2?Xb[j][i]-res[j]:Xb[L1-T8[j];Z1=Xi q,Z1);Ve Z1<-10 Ui&x=Jp%2?T8[i]:res[i];x=(x+Z1)*.5;}}B6 U1{X6.W4,{})Ug++a La&Qm=X6[a]Yz Hw<N;++b)if(Bn(Qr)Qm.Zm b)Y8 Yx=Y1 24,Zc(Qm Yi));partial_sort(Qm.Yk,Qm.Yk+Yx,Qm.Qq,Xx x,Zc y){Zd Xb[a][x]-Q7*T8[x]>Xb[a][y]-Q7*T8[y];
});Qm.U7(Yx);}PREF.assign(Zq)N*24,0);J6.W4,0)Ug++a){J6[a]=Wq X6[a]Yi;Bs(X6[a].Yk,X6[a].Qq,PREF.Yk+Zq)a*24);}}Yr LinkHistory{Zc Y0 Yj[16]Y8 Yx=0,slot=0;Ys save(Yu){U5)Y0[Ux]][slot]=Uw(Ba);slot=(slot+1)&15;Yx=Y1 Yx+1,16);}};Ze LinkHistory recent;Vk V8 Yj,Uq Yj;Vk trust Yj,active Yj,na;Vk rare,activeP;Vi conf,Q8;Yc updateCoalitions(Yu,X8 Y6 N<4)Zd;Vi ev Yj,tmp Yj;Ya+1<N;++i Z9 a=Ux],b=Ux+1];ev[i]=sv(Qr*Yh V6(Qr Y8 freq=0;Xr<Yp;j++)freq+=Vu[a][j]==b;trust[a]=freq;ev[i]+=conf*(Kl+40*Yh)*freq/16.;tmp[i]=ev[i];}na=0;trust[Z3.Hm]=0;Xr<N;j++H5 trust[j]<rare)active[na++]=j;Zc qidx=((Hn)*58)/100;J7(tmp,tmp+qidx,tmp+(Hn))Vj thr=tmp[qidx]Y8 Xy=0;U5 Y6 Ba==N||ev[i]<thr||i-Xy+1>=16||!Zu(16)){V9=Xy;k<=i;++k){V8[X3]=i-k+1;Uq[X3]=k-Xy+1;}Xy=Ba;}}}Vk BADA Yj,Wy=0;Vi BESTV Yj;Yc refreshBad(Yu){Ze pair<Za,Zc>Wm Yj;Zc n=0;Ym+1<Hs Z9 a=X3,b=Z3[W6 Vj v=sv(Qr*Yh V6(Qr;Wm[n++]={v-Xi v,BESTV[a])-Td*T8[b],a};}Wy=Xi 1,Y1 n,N/10));J7(Wm,Wm+Wy-1,Wm+n);Ya<Wy;++i)BADA[i]=Wm[i].Xv;}Kd propose(Yu,X8,Uh&m,Z0 Zt=0){Zv r0=Va;Zj b0=Kz(r0 W3,b1=Kz r0;if(N>=5&&b0<(Zt?3650722201u:2018634629u)Z9 x=Wq(((Zv)b1*Kz N)W3,y;{V4 xb=Yg[BADA[((b1 H4)*Kz Wy)H4]],msk=-Wq((Wy!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}V4 px=Z3[x];Zh Zj cs=Y1 Zt?Zt:24u,Kz J6[px]);Zv r1=Va Y8 prefDir=0;if(Zt&&Yp>=4&&(r1 W3<1073741824u Jx=Vu[px][Zu(Yp)Lc y=Vy;}Vf!cs||Kz(r1 W3<687194767u)y=Wq(((Zv)Kz r1*Kz N)W3;Y2{Zj k1=1u+Kz(((Zv)Kz r1*cs)W3 Y8 entry=PREF[Zq)px*24+Zu(Wq k1)];y=Yg[entry&0xFFFF];prefDir=entry H4;Ve Ks Zv r2=Va Y8 glim=(Zt||Kz(r2 W3<2576980378u)?Y1 6,N):N;Zc Jq=1+Wq(((Zv)Kz r2*Kz glim)W3;Zh Yt lt=x<y;Yt sd=(r2&1ULL)!=0;if(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zr Zt&&((r2>>42)&7ULL)<3ULL Z9 clen=sd?V8[Z3[y]]:Uq[px];Jq=clen Wv a1=sd?x+1:Tq,x-Jq+1),b1p=sd?y:x+1,c1=sd?Y1 Hn,y+Jq-1):y-1;Zc b2=sd?Y1 x,y+Jq):Xi y+1,x-Jq+1);Xw=0;Ud=lt?a1:y;Ji=lt?b1p:b2;Ub=lt?c1:x;Ws;Yq}if(N>=3&&b1<1073741824u Z9 p1=Zu(N),d=1+pickDist(Vb),p2=p1+d;if(p2>=N)Yb Xw=1;Ud=p1;Ub=p2;Ji=-1;deltaSwap(W7;Yq}Zj rl=Kz(Va W3 Y8 Wu=1+(rl>=2362232013u)+(rl>=3435973837u)Zr rl>=3951369912u)Wu=4+Zu(5)Y8 d=pickDist(Vb),i=Zu(N);Zh Yt fw=(Va&1ULL)!=0;Xw=0;Ud=fw?i:i-d;Ji=fw?i+Wu:i;Ub=fw?i+Wu+d-1:i+Wu-1;if(Ud<0||Ji<=Ud||Ub<Ji||Ub>=N)Yb Ws;Yq}Wp four(Yu,X8,Uh&m,Zc Yy,Zc bias){Zv r=Va Y8 x=Zu(N),y Zr(r&7)<2&&Wy)x=Yg[BADA[Zu(Wy)]]Y8 u=Z3[x]Zr(r&24)&&J6[u])y=Yg[PREF[24*u+Zu(1+Zu(Y1 12,J6[u])))]Vo];Vf(r&32)&&Yp>=4 Jx=Vu[u][Zu(Yp)Lc y=Vy Lu y=Zu(N)Zr Ks Zc a=Y1 x+1,y),c=Xi x+1,y)Y8 p=1+Zu(Yy),q=1+Zu(Yy)Zr(r&192)H9)p=V8[Z3[y]],q=Uq[u]Zr((r>>12)&15)<(Z0)bias)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q Lu b=a+p,d=c+q;if(a<0||b>=c||d>N)Yb Xw=2;T2=b;Ub=d-1;m.j=c;Z4 cross=L2 Z9 x=Uw(i-1),y=Uw(j-1),v=Uw(i),w=Uw(j);Zj l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);Bi l&Vg+(h&Vg);H2+(h Vr);};cross(a,c);cross(b,d);Ko=(Yn[d]T9[b])*(Yv[c]-Yv[a])-(Yv[d]-Yv[b])*(Yn[c]T9[a]);Yq}Wp fourPrec(Zh J4;Wr)B8:K3[X3]H5 Vy>=b&&Vy<d)Yb V9=c;k<d;k++)B8:V7[X3]H5 Vy>=b&&Vy<c)Yb Yq}Wp fourFeas(Zh J4;Wr)if(k+d-b>hi[X3])Yb V9=c;k<d;k++H5 k+a-c<lo[X3])Lq step=d-c-(b-a)Zr step)V9=b;k<c;k++H5 k+step<lo[X3]||k+step>hi[X3])Yb Zd fourPrec(W7;B6 fourApply(J4;Zc temp Yj;Z4 p=Jy;Bs(p+a,p+b,temp);Bs(p+c,p+d,Hx)Q1+a+(d-c),p+b,(c-b)*Y9);Bs(temp,Hx,p+d-(b-a));Bs(Hx,Hx+(d-c),p+a);s.Qb(a,d-1);}Wp Q9(Zh Yf){Zd Xw==2?fourFeas(W7:Xw==0?feasibleBlock(W7:Tc(W7;}Z6 Ys applyMove(Yf Y6 Xw==2)fourApply(W7;Vf Xw==0)applyBlock(W7;Y2 applySwap(W7;s.W9;}Lp deltaF(Zh Yf,Zc phase,Za Zy=V2 Y6 phase==0)Zd-B7)Ko*Xl;X9 v=dlogqFast
(s.G,Yh,B7)Jf*0.001)-Zy*B7)Ko*Xl-B7)Jh*2e-6;Zd(Lb+Ko>B&&Ko>0)?-Z8:v;}Vi estimateT0(Yu,X8,Zc phase Qi sum=0;Zc cnt Q2 it=0;it<4000&&cnt<600;it++){Hz,phase)Zr d<0&&isfinite(d)){sum+=-d;cnt++;}}Zd cnt?(sum/cnt)/0.9:1e-6;}Ze Zp Km;Vi U9=-Z8;Yc Yw(Yu Y6 Lb>B)Zd;Za f=s.F(Lo f>U9){U9=f;Km=s;}B6 budgetPhase(Zk,X8,Hk){Zp Bt=s;Za T0=estimateT0(s,Vb,0),T=T0,Wa=V2/T,Xy=Zo Zi long it=0;Lb>B;it++Y6(it&255)H9 Qi t=Zo L4/Xi 1e-9,Zz-Xy);T=T0*pow(1e-4,Um);Wa=V2/T;}Hz,0)Zr d<0&&Qj>=fastAccept(d*Wa)Tz!Q9(W7)Zf Vp Zr Lb<Bt.Xa)Bt=s;}s=Lt(Bt);}Yr Zn{Ze Ua X7=1000000;Yt Wb=Zs Zc Vc=0,Y7 Yj={},D Yj,Wc Yj;alignas(32)X5 LOK[528],HIK[528],Xb[528];Ys adjust(Yu){Ym<Hs Z9&w=Wc[X3];w=Un w+(D[k]?2:-1),4,20);}W2 s);Ym<Hs)Y7[W6=Y7[k]+D[k];Vc=Y7[N];}Vk Xc(Zc v,Zc k){Zd Xi{0,Vv-k,k-Vn});}Ys refresh(Yu,Zc k Jx=X3;LOK[k]=Vv-k;HIK[k]=k-Vn;Xb[k]=Wc[v];D[k]=Xb[k]*Xc(v,k);}Ys W2 Yu){Ym<Hs)Lv,k)Wv Vt(Zh Uh&m)Kf Vc?Y7[Tt]-Y7[Ud]:0;}Ho Reject>Yt run(Zc Ja,Zc to,Zc sh,Zc&Xo,Reject&Wd)Zh{Zb j0=Ja;j0<=to;j0+=16 Z9 mx=0,sum=0;if(j0+15<=to){Zb j=j0;j<j0+16;j++T5,w);sum+=w*Xb[j];}}Y2{Zb j=j0;j<=to;j++T5,w);sum+=w*Xb[j];}Ve mx>8)Yb Xo+=sum;if(Wd(Xo))Yb}Yq}Ho Reject>Zc Vl(Zh Yf,Zc Te,Reject Wd)Zh{if(Wb)Zd 0;V4 a=Ud,b=Ji,c=Ub;if(Xw==2 Z9 j=m.j,d=c+1,z=-Te Zr!run(a,b-1,d-b,z,Wd)||!run(j,c,a-j,z,Wd)||!run(b,j-1,d-j-b+a,z,Wd))Zd X7;Zd z;Ve Xw Z9 Uc[c],u=Xc(x,c),v=Xc(y,a)Zr Xi Jk>8)Zd X7;Zd Xb[a]*u+Xb[c]*v-D[a]-D[c]Wv Xo=-Te;if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)Zd X7 Zr!run(a,b-1,c-b+1,Xo,Wd)||!run(b,c,a-b,Xo,Wd))Zd X7;Zd Xo;}Ys Tf(Zh Yf,Zc Xo Y6 Wb)Zd;V4 was=Vc;Vc+=Xo;V4 a=Ud,c=Ub;if(Xw==1){Lv,a);Lv,c)Lu V9=a;k<=c;++k)Lv,k)Zr Vc){V9=was?a:0;k<=(was?c:Hn);++k)Y7[W6=Y7[k]+D[k]Zr was&&Xo)V9=c+2;k<=N;k++)Y7[k]+=Xo;}}};Vi rent;Ze X9 blend=0.253,alive=1.29,valuePrice=1.16;Ze X9 drop=2.4;Yc rerank(Yu,Zc u Z9 i=Kr,Yx=Ts r=1./(Uv)Vj Wm[24],Vh=0.002+100.0*Yh;Zc*Qm=PREF.data()+24*u;B8:X6[u]Z9 j=Vy,p=Uw(j-1)Vj join=sv(Jk*Yh V6(Jk,lost=sv(p,v)*Yh V6(p,v)Y8 dv=W5(v,i+(i<j)),du=W5(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yn[j]T9[Ba],pm=Yv[j]-Yv[Ba];dCv=Kq*pm-Vw*om;dCu=om*L6[u]-pm*O[u]Lu{ll om1=Yn[Ba]T9[j+1],pm1=Yv[Ba]-Yv[j+1],om2=Yn[i]T9[j],pm2=Yv[i]-Yv[j];dCv=om1*Vw-pm1*Kq;dCu=O[u]*pm2-L6[u]*om2;}Za penV=Vh*Y1 0.5,0.06*dv)+Un 0.65*Za(dCv)*Xl,-0.5*Vh,2.0*Vh)Vj penU=Vh*Y1 0.5,0.06*du)+Un 0.65*Za(dCu)*Xl,-0.5*Vh,2.0*Vh)Y8 entry=((penV<=penU?2:1)<<16)|v;Za forgone=p<0?0:lost-res[p]Vj Xn=join-rent*Tu-Td*forgone-(1-Td)*T8[v]*Q7-Y1 penV,penU)-Vh*(0.25*abs(i-j)/N)Zr p>=0)Xn-=Q8*Vh*(trust[p]/16.0)Zr v==X6[u].Xz())Xn+=.35*Vh;Za z=join*r,reg=z-(T8[v]+res[u])*r,di=abs(Ba-j),fee=r*Tu Vj pu=dCu*(r*Xl),pv=dCv*(r*Xl)Vj Lj=Un Y1 pu+.1*du,pv+.1*dv),-1.,3.)Vj Qu=.29*Y1 8.,.2*Y1 du,dv))-.74*Y1 1.,.2*du)-.54*Y1 1.,.2*dv)Vj Lk=1.9*z+3.02*reg-1.16*Xi 0.,reg)-1.18*forgone*r-1.37*Y1 1.,fee);Lk+=Qu-.4*Y1 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X6[u].Xz());Lk-=alive*(p>=0?trust[p]/16.:0.);Lk-=valuePrice*(.39*Un pu,-1.,3.)+.25*Un pv,-1.,3.)-.24*Un Y1 pu,pv),-1.,2.)+.71*Lj+.51*Un Lj,0.,2.));Xn=(1.-blend)*Xn*(r*4.9)+blend*Lk-drop*(Ba==j)Y8 k=Yx++;Y5 k&&Wm[k-1]<Xn){Wm[k]=Wm[k-1];Qm[k]=Qm[k-1];--k;}Wm[k]=Xn;Qm[k]=entry;}}Vi initialExtraPrice(Yu Qi sum=Bl;Ke)sum+=abs(Za(Kq)*Yv[N]-Za(Vw)*Yn[N])*Xl;Zd Un 0.003*N/(sum+0.1),0.45,4.0);}Vk tableQ Yj[32],slotsQ[25][32];Ze Zj Zl Yj Yj;Yc fillQ(Zc u,Z0 sh Z9 cs=Y1 sh,(Z0)J6[u]);Ya<32;++i Z9 h=slotsQ[cs][i];Ly[i]=cs?PREF[u*24+h]:u;}B6 initQ(Z0 sh){Ya<=N;i++)Zl[i][N]=Zl[N][i]=0;V9=1;k<=24;++k Qi prob=0,g=0;Zc j Q2
i=1;i<=k;++i)g+=V2/i;Ya<k;++i){prob+=g/k;g-=V2/(Ba);Y5 j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Yo++u){fillQ(u,sh)Jj)Zl[Wj=(sr(Jk&Vg+((sr(Jk Vr<<19);}}Vk oldP=2,GAP=6,coalP=3;Wp quick(Yu,X8,Uh&m){Zv r=Va Y8 u=Jg Zv(Zj(r))*N)W3 Zr Zc(r>>Kk(r H4 Vo)*na)H4];Vf(r&3)H9&&Wy)u=BADA[((r H4 Vo)*Wy)H4]Y8 x=Kr,e=Ly[(r>>35)&31]Y8 v=e Vo;if(Jg r>>47)&7)Bj[((r>>56)*Yp)>>8 Lc e=v Wv y=Vy Zr Ks Yt X1=x<y;Yt X2=((e H4)&&((r>>40)&3))?Yt(e Vr:Yt(r>>42&1)Y8 Jq=1+Jg(r>>50 Vo)*GAP)>>14)Zr Jg r>>43)&7)<coalP)Jq=X2?V8[v]:Uq[u];{if(X2?(x+Zc(X1)<Vv-8||x+Zc(X1)>Vn+8):(y-Zc(X1)<Kg-8||y-Zc(X1)>Qp+8))Yb Ve!(e H4)&&oldP>Zc(r>>47&7)&&Yp>=4 Z9 ref=(r>>56)*Yp>>8;Jq=1;if(X2){Y5 y+Jq<N&&Vu[Z3[y+Jq-1]][ref]==Z3[y+Jq])++Jq Lu{Y5 x>=Jq&&Vu[Z3[x-Jq]][ref]==Z3[x+1-Jq])++Jq;}}Zc z=X2?y+Jq:x+1-Jq;Zc a=Ud=X1?Y1 x+1,Tq,z)):y;Zc b=Ji=X1?(X2?y:x+1):Y1 x,Xi y+1,z))Y8 c=X1?Xi y,Y1 N,z)):x+1;Ub=c-1;Zc i=a?Z3[a-1]:N,j=Z3[b-1],k=Z3[c-1],A=Z3[a],D=Z3[b],C=c==N?N:Z3[c];Zj g=Zl[i][D]+Zl[j][C]+Zl[k][A],h=Zl[i][A]+Zl[j][D]+Zl[k][C];Jf=Zc(g&Xk-Zc(h&Xk;Jh=Zc(g Jn-Zc(h Jn;Ko=(Yn[c]T9[b])*(Uz)-(Yv[c]-Yv[b])*(Uu);Yq}Vk crossed Yj[6],xc Yj,scan;Vi term,Jr;Ze X5 Ll Yj Yj;Z6 Zc Bu(Yu,Zc a,Zc c Qz=Z3[a-1],v=Z3[c-1],Uc[c];Zd Ll[u][y]+Ll[v][x]-Ll[u][x]-Ll[v][y];B6 pairCuts(Yu,Zc u Z9 a=Kr+1,n=0,k[6]Zr a<N)Zb z=0;z<J6[u];z++Z9 b=Yg[PREF[24*u+z]Vo]Y8 d=abs(b-a)Zr!b||d<2 Xu v=Z3[b-1],Uc[b]Y8 A=W5(x,b)+W5(y,a)Y8 B=W5(u,b-1)+W5(v,a-1)Y8 g=Bu(s,Qr-Zc(term*28000*B7(d)/N+.16*Y1 9,Y1 A,B)))Lo n>=6&&g<=k[5]Xu t=Y1 n,5);Y5 t&&k[t-1]<g)k[t]=k[t-1],Ht[t]=Ht[t-1],--t;k[t]=g;Ht[t]=y;n=Y1 6,n+1);}xc[u]=n;}Wp braid(Ld,Zc Yy,Zc bias Qz=U2(N),x=Kr+1 Zr!xc[u]||x>=N)Lq y=Yg[Ht[U2(1+U2(xc[u]))]]Zr x>y)Qn(x,y)Zr!x||x+1>=y)Lq a=0,b=0,c=0,d=Ts Z1=-1e99;Xr<scan;j++){Zv w=Kh Y8 i=1+Jg(w W3*Yy)W3 Y8 k=(w&15)<(Z0)bias?i:1+Jg(w>>8 Vo)*Yy)H4)Y8 A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zr!A||A<0||B>=C||D>=N Xu f=w&16?Bu(s,A,C):Bu(s,B,D);ll Xa=(Yn[D]T9[B])*(Yv[C]-Yv[A])-(Yv[D]-Yv[B])*(Yn[C]T9[A])Vj q=f-Xa*Jr;if(q>Z1)Z1=q,a=A,b=B,c=C,d=D,Ko=Xa;Ve!a)Yb Xw=2;T2=b;Ub=d-1;m.j=c;Z4 add=L2 Z9 x=Ux-1],y=Z3[j-1],v=Ux],w=Z3[j];Zj l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);Bi l&Vg+(h&Vg);H2+(h Vr);};add(a,c);add(b,d);Yq}Vi coins[4096];Vk multiK,nShift;Wp fan(Ld,Za Wa,Za Zy,Za slack,Za&Wn){Zv a=Kh,b=Kh Y8 u=Jg Zv(Zj(a))*N)W3 Zr Zc(a>>Kk(a H4 Vo)*na)H4];Vf!(a&3)&&Wy)u=BADA[((a H4 Vo)*Wy)H4]Y8 i=Kr+1,e=Ly[a>>35&31],v=e Vo;if(Zc(a>>46&7)Bj[(a>>56)*Yp>>8 Lc e=v Wv j=Vy Zr i==j||i-1==j)Yb Yt X2=e H4&&(a>>40&3)?Yt(e Vr:Yt(a>>42&1)Zr X2?W5(v,i-(i>j))>8:W5(u,j-(i<=j))>8)Lq x=i==N?N:Ux],y=!j?N:Z3[j-1];ll q=Yn[j]T9[i],p=Yv[j]-Yv[i]Vj P=Xl*Zy*p,Q=Xl*Zy*q;Zc Jq=Zc(a>>43&7)<coalP?(X2?V8[v]:Uq[u]):1+Jg(a>>50)*nShift)>>14)Y8 mn=i<j?(X2?j+1:0):j+1,mx=i<j?(X2?N:i-1):i-1;if(mn>mx)Lq k=X2?Y1 mx,j+Jq):Xi mn,i-Jq);Zj l=Zl[Wj,h=Zl[u][x]+Zl[y][v];X9 Vh=Yh*Kl;Za th=1/Wa,Z1=0;Zc kept=-1;Zb t=0;t<multiK;t++Z9 w=k+(X2?t:-t)Zr w>mx||w<mn)w=X2?mn+t-1:mx-t+1;if(w<mn||w>mx)Xg Zc o=w?Z3[w-1]:N,d=w<N?Z3[w]:N;Zj ge=l+Zl[y][d]+Zl[o][x],Te=h+Zl[o][d]Y8 dg=Zc(ge&Xk-Zc(Te&Xk,dr=Zc(ge Jn-Zc(Te Jn Vj Js=coins[b&4095]*th;Za z=slack+dg*Vh-dr*2e-6-(Yn[w]T9 Lz*P+(Yv[w]-Yv Lz*Q+Js;if(z>Z1){Z1=z;Wn=Js;kept=w;Jf=dg;Jh=dr;Xg}b>>=12;Ve kept<0)Yb k=kept;Ud=Y1{i,j,k});Ub=Xi{i,j,k})-1;Ji=i+j+k-Ud-Ub-1;Ko=(Yn[k]T9 Lz*p-(Yv[k]-Yv Lz*q;Yq}Vk maxBlock,extendC;Kd lift(Yf,Zn&w,Za Js,Ut,RNG&r Xh=Tt;Yt Xf=b-a<c-b;if(Y1 b-a,c-b)>4||c-a<3)Yb Zv keep[8]={};Z4&Qm=Xf?L8:L7;Z4 add=Xx v La*p=&Qm[Lh*v]Yz z=0;z<Lh;z++)keep
[z]|=p[z];}Y8 l=Xf?b:a,h=Xf?c:b;V9=Xf?a:b;k<(Xf?b:c);k++)add(X3)Y8 p Yj,t Yj,n=0,f=0;Yt spread=extendC&&U2(16)<extendC;Zc Qo=-1;Zb d=0;d<h-l;d++Z9 k=Xf?l+d:h-d-1,x=X3;Yt force=keep[x>>6]>>(x&63)&1 Zr!force&&spread&&k==Qo){force=Hj add(x);Ve force Y6 n>=maxBlock)Yb t[n++]=x;if(spread&&((Xf?V8[x]:Uq[x])>1))Qo=k+(Xf?1:-1)Lu p[a+f++]=x;Ve!n||!f)Yb if(Xf){Bs(Lw+a,Lw+b,p+a+f);Bs(t,t+n,p+c-n)Lu{Tg(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Bs(Lw+b,Lw+c,p+a+n)Wv dg=0,de=0,Vl=-w.Vt(m),u=Uw(a-1),v=u;ll po=Yn[a],dc Q2 i=a;i<=c;i++Z9 x=i==c?Uw(c):p[i],y=Uw(i);Zj j=sr(u,x),k=sr(v,y);dg+=Zc(j&Vg-Zc(k&Vg;de+=Zc(j Vr-Zc(k Vr;u=x;v=y;if(i==c)Xg Zc d=W5(x,i)Zr d>8)Yb Vl+=d*w.Wc[x];dc+=(po-Yn[Yg[x]])*L6[x];po+=O[x];Ve Lb+dc>B||dg*Kl*Yh-de*2e-6-Zy*dc*Xl+Js<=Zx*Vl)Yb Bs(p+a,p+c,Lw+a);s.Qb(a,c-1);Lb+=dc;s.Gi+=dg;s.Ei+=de;s.syncGE();w.Tf(s,m,Vl);Yq}Vi Bv[65536],therm,baseNoise;Vk lenG,keepG;Kd heatBath(Ld,Za Wa,Ut,Za&Wn Z9 a=(Wy&&U2(4)H9)?(Yg[Be]+1)%N:U2(N)Y8 Wu=Y1 N-a,U2(16)<keepG?V8[Z3[a]]:1+U2(lenG))Y8 b=a+Wu,Uc[b-1],lo0=0,hi0=N-Wu;Zb i=a;i<b;i++Qz=Ux];lo0=Xi lo0,Kg-i+a);hi0=Y1 hi0,Qp-i+a)Yz v:V7[u]H5 Vy<a)lo0=Xi lo0,Vy+1)Yz U4)if(Vy>=b)hi0=Y1 hi0,Vy-Wu);Ve lo0>hi0)Lq l=Uw(a-1),h=Uw(b);Z4 Xn=L2){Zj z=sr(i,j);Zd Zc(z&Vg*Yh*Kl-Zc(z Vr*2.e-6;}Vj Q7=Zy*Xl*(Uz),beta0=Zy*Xl*(Uu)Vj c0=Xn(l,x)+Xn(y,h)-Xn(l,h)-Q7*Yn[a]+beta0*Yv[a];Z0 Vq=Kh Vo;Za T=therm/Wa,ss=0;Zc Ww=-1;Za Z1=c0+T*baseNoise*Bv[Kh Vo]-Y1 2.e-3,Zx*8)Yz k=lo0;k<=hi0+Wu;k++Y6(k>=a&&k<=b)||(k<a?k:k-Wu)<lo0||(k<a?k:k-Wu)>hi0 Xu i=Uw(k-1),j=Uw(k)Vj z=Xn(i,x)+Xn(y,j)-Xn(i,j)-Q7*Yn[k]+beta0*Yv[k]Vj nx=Bv[(Vq+k)Vo]*T;if(z+nx>Z1)Z1=z+nx,Ww=k,ss=nx;Ve Ww<0)Yb Ud=Y1 a,Ww);Ub=Xi b,Ww)-1;Ji=Ww<a?a:b;Ws;Wn=Xi 0.,ss);Yq}Vk invK,invQ Yj[12],nr Yj;Yc Uy{Vx v++Z9 n=Ts Ql[12];Yd{if(Xb[Wj<-1e6 Ui x=Xb[Wj-Q7*res[u]Y8 t=Y1 11,n)Zr n==12&&x<=Ql[11])Zf Y5 t&&x>Ql[t-1])Ql[t]=Ql[t-1],T1[t]=T1[t-1],t--;Ql[t]=x;T1[t]=u;n=Y1 12,n+1);}nr[v]=n;}}Vk layers;Vi Th,Lm,recovery;Vi weightR,limitR,pruneR,Bw;Ze array<ll,3>oldKey[24];Vk Qc;Vk tick,Bx;Vi caution;Vk dead Yj Yj;Vk nextK,stepK;Z6 Ys turn(K1,Zh Uh&m,Zc Xo Y6 w.Wb){Vp;Zd Wv*p=Jy+Ud,x=Tx<y){Qs(t,p,Y9*x)Q1,Bf;Qs(p+y,t,Y9*x)Lu{Qs(t,Bf Q1+y,p,Y9*x);Qs(p,t,Y9*y)Wv was=w.Vc;w.Vc+=Xo;Zc Xy=was?w.Y7[Ud]:0;ll o=Yn[Ud],r=Yv[Ud]Yz k=Ud;k<=Ub;k++Jx=X3;Z4&z=data0[v];Vy=k;Yn[W6=o+=z.o;Yv[W6=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Xb[k]=w.Wc[v];w.D[k]=b*Tq,Xi l,h));w.Y7[W6=Xy+=w.D[k];Ve w.Vc Y6!was)fill(w.Y7+1,w.Y7+Ud+1,0)Zr!was)fill(w.Y7+Ub+2,w.Y7+N+1,Xy);Vf Xo)V9=Ub+2;k<=N;k++)w.Y7[k]+=Xo;}s.W9;}Kd Ti;Kd Ln(K1,Zh Uh&m,Za room,Ut,Zc Wx Y6 Wx==Qc)Ti=Zs Zc Te=w.Vt(m);oldKey[Wx]={Lb,s.Gi,s.Ei};Z4 no=[]Wq{Yb}Y8 v=w.Vl(s,m,Te,no)Zr v==w.X7)Yb turn(s,w,m,v);room-=v*Zx;Zc cuts[3]={Ud,Ud+Tt-Ji,Tt}Y8 g=-1;Za low=1e5;V9:cuts)if(k&&k<N Z9 x=Z3[k-1],y=X3 Le Vj z=(e&Xk*Kl*Yh-.002*((e Jn*Kl)-res[x]-T8[y]Zr z<low)g=k,low=z;Ve g>0 Qz=Z3[g-1],v=Z3[g]Y8 limit=Y1 J6[u],stepK)Y8 n=Y1 invK,nr[v])Vj Z1=Wx?-Lm:0.,remain=Ts By=Wx?-Lm-limitR*Bw:0.;Za ceiling=Wx?pruneR*Bw:0.;Uh more,backup;Zc arg1=N,arg2=N;Zh Yt branch=Wx&&!Ti;Za Xv=Z1,K9=0.;Zc Jt=limit+n;Zc trials=Jt?nextK:0;Zc z0=0,Wu=1;Zc a0=Z3[g-1],b0=Z3[g];Zj Te=Zl[a0][b0]Yz t=0;t<trials;t+=2 Z9 z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;Zc i=g,j=g;if(z<limit)j=Yg[PREF[u*24+z]Vo];Y2 i=Yg[T1[z-limit]]+1;Zc Jq=Wu Zr++z0==Jt)z0=0,++Wu;if(i==j||i==j+1 Xu a=Y1 i,j),b=Xi i,j)Y8 xi=i==g?a0:Ux-1],yi=i==g?b0:i==N?N:Ux],xj=j==g?a0:j?Z3[j-1]:N,yj=j==g?
b0:Z3[j];Zj one=Zl[xi][yj],two=Te+(i==g?Zl[xj][yj]:Zl[xi][yi]);ll po=Yn[i],pp=Yv[i],O2=Yn[j]-po,P2=Yv[j]-pp;Zc k0=i>j?Xi a+1,b-Jq):Tq,a-Jq),k1=i>j?Y1 b-1,a+Jq):Y1 N,b+Jq)Yz X2=0;X2<2;X2++Z9 k=X2?k1:k0;if(k==a||k==b)Zf Uh h;Zc L=h.a=Y1 a,k),D=Xi b,k),C=h.b=a+b+k-L-D;h.c=D-1;if(L==Ud&&D-1==Ub&&C==cuts[1]Tz!w.Wb&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8)Xu xk=k?Z3[k-1]:N,yk=k<N?X3:N;Zj A=one+Zl[xj][yk]+Zl[xk][yi],Z=two+Zl[xk][yk];h.dGi=Zc(A&Xk-Zc(Z&Xk;h.dEi=Zc(A Jn-Zc(Z Jn;h.dC=(Yn[k]-po)*P2-(Yv[k]-pp)*O2;Za rem=room+h.dGi*Kl*Yh-Kv*h.dEi-h.dC*Zy*Xl;Zc d=w.Vt(h)Zr rem+Zx*d<=By Xu p=w.Vl(s,h,d,Xx z){Zd rem<=Zx*z+By;}Lo p==w.X7||rem<=Zx*p+By Ui Qw=room+deltaF(s,h,1,Zy)Vj Ha=Qw-Zx*p;if(Ha<=By)Zf array<ll,3>Wm{Lb+h.dC,s.Gi+h.dGi,s.Ei+h.dEi}Y8 ix=Wx;Y5 ix<=Qc&&oldKey[ix]!=Wm)ix++Zr ix<=Qc Tz Ha>0 Y6!Y3,h))Zf turn(s,w,h,p);Yq}{Z4 weak=Xx x,Zc y Y6 x==N||y==N)Zd 0.;Za q=res[x]+T8[y]Le;Zd q-(e&Xk*Kl*Yh+.002*((e Jn*Kl);}Vj opt=Xi{weak(xi,yj),weak(xj,yk),weak(xk,yi)});Ha+=Y1 ceiling,weightR*opt)Zr Ha<=H6 Xu x=Z3[L],y=Z3[D-1]Zr tick-dead[x][y]<Bx)Ha-=caution*Bw;if(Ha<=H6||!Y3,h)Tz Ha>Z1 Y6 branch)backup=more,Xv=Z1,K9=remain;Z1=Ha;more=h;remain=Qw;arg1=x;arg2=y;}Vf h.a!=more.a||h.b!=more.b||h.c!=more.c){backup=h;Xv=Ha;K9=Qw;}By=Xi By,H6-ceiling);}}Ve more.b Y6 Ln(s,w,more,remain,Lx,Wx-1))Yq dead[arg1][arg2]=tick;if(backup.b&&!Ti){Ti=Hj if(Ln(s,w,backup,K9,Lx,Wx-1))Yq}}}Uh inv;inv.a=Ud;inv.c=Ub;inv.b=cuts[1];inv.dC=-Ko;inv.dGi=-Jf;inv.dEi=-Jh;turn(s,w,inv,-v);Yb}Yr Survival{Zc H8=0,n Yj,X0 Yj;Ys Tf(Yu){++H8 Qk Qz=X3,v=Uw(k+1)Zr n[u]&&X0[u]==v)n[u]++;Y2 n[u]=1,X0[u]=v;}}Za strength Y4 Kf n[a]&&X0[a]==b?Y1 1.,Za(n[a])/Xi H8,1)):0.;}}We;Yr Trellis{using U64=Zv;Ze Ua M=3841,H=8192,K=12288,J=4096;Yr Arc{J8 v,Qo;};Yr Front{Zc tail,Y0;Za score;};Yr Set{U64 Wm;Zc head;ll Wf;U64 sig;};Yr Map{Set Wz[M+1]Y8 Yx=0;Zc Qm[H]={};X5 W0[4][J],Y0[4][M+1];Ys W2){Yx=0;memset(Qm,0,sizeof(Qm));memset(W0,0,sizeof W0)Wv slot(U64 x){Z0 g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Y5 Qm[g]&&Wz[Qm[g]].Wm!=x)g=(g+1)&(H-1);Zd g Wv add(U64 x,U64 sig=0 Z9&i=Qm[slot(x)]Zr!i){i=++Yx;Wz[i]={x,-1,0,sig}Yz Hw<4;b++La&w=W0[b][(sig>>(b*12))&(J-1)];Y0[b][i]=w;w=i;}}Zd i;}}tables[2];Front line[2][K];Arc choice Yj[K];X5 p[M]Yj;U64 Wm[512],U8[M],tag Yj,Hb[M]Y8 n=0;Zc W1=3840;Za Xy=0.283,Y0=Xy;Trellis(){RNG r(93979)Yz z=0;z<512;z++){Wm[z]=(Kh&~511ull)|z;if(z<505)tag[z]=Kh&~(U64(J-1)<<((z&3)*12));}}Ys save(Yu,Za Um Y6 Um<Y0||n>=W1||n>=M-1)Zd;copy_n(Jy,N,p[n++]);Y0+=(.985-Xy)/W1;}Ys solve(Zk,Za Tj,Zc Wg=0,Za Zy=1.){copy_n(Jy,N,p[n])Y8 r=n+1-Wg;Wh(U8,r,0);Wh(Hb,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->W2);x->Wz[x->add(0)].head=0;u[0]={N,-1,0}Vj V3=Yh*Kl;Za Z1=Wk;Zc end=-1,idx=-1;Za Wn=0;Z4 w=[&]Y4{Zj h=Zl[a][b];Zd(h&Xk*V3-(h Jn*Kv;}Y8 by[M]Qk Y6!(k&3)&&Zo>Tj)Xg y->W2)Yz j=0;j<r;j++Jx=p[j+Wg][k];U8[j]^=Wm[v];Hb[j]^=tag[v];by[j]=y->add(U8[j],Hb[j])Wv q=0;Zc ref=X3,Q8=k?Z3[k-1]:N;Wn+=w(Q8,ref)T9[k]*L6[ref]*Xl*Zy;Zb h=1;h<=x->Yx;h++){Set&Ja=x->Wz[h]Zr Ja.head<0)Zf Zb Hw<4;b++)Zb t=y->W0[b][(Ja.sig>>(12*b))&(J-1)];t;t=y->Y0[b][t]){U64 Xo=Ja.Wm^y->Wz[t].Wm;Zc z=Xo&511 Zr(z&3)!=b||z>=N||Xo!=Wm[z]||lo[z]>k||hi[z]<k Ui Qw=-1e30;Zc arg Q2 i=Ja.head;i>=0;i=u[i].Y0 Qi f=u[i].score+w(u[i].tail,z)Zr f>Qw)Qw=f,arg=i;}Qw-=Ja.Wf*L6[z]*Xl*Zy;Set&to=y->Wz[t];to.Wf=Ja.Wf+O[z]Zr q>=K)Zf choice[k][q]={(J8)z,(J8)arg};v[q]={z,to.head,Qw};to.head=q;if(t==by[r-1]Z9 X0=k+1<N?Z3[W6:N;Za f=Qw-Wn+w(z,X0)-w(ref,X0)Zr f>Z1)Z1=f,end
=k,idx=q;}++q;}Ve!q)Xg Qn(Jk;Qn(x,y);Ve end<0)Zd;Z4 ans=Z3;V9=end;k>=0;k--La a=choice[k][idx];idx=a.Qo;ans[k]=a.v;Ve X4(ans)&&scoreF(ans)>s.F()+Wk Y6 fullCost(ans)<=B)s.W2 ans),Yl Vf Zy<2.5&&Zo<Tj)solve(s,Tj,Wg,Zy==1.?1.5:2.5);}}};Ze Trellis net;Yr Flow{Zv known Yj[8]={};X5 Qo Yj={},Lj Yj={}Y8 periods=Ts turn=1.,nov=1.,response=1.,switched=-1.;Ys observe(Yu,Za Xp Z9 dif=0,add=0,dist=0 Qk Qz=X3,v=k==Hn?N:Z3[W6;Zv&Qm=known[u][v/64],h=Qg(v&63);dif+=v!=Qo[u];add+=!(Qm&h);Qm|=h;dist+=Y1 12,abs(Lj[u]-k));Lj[u]=k;Qo[u]=v;Ve++periods==1)Zd;Za z=dif+.03*N;turn+=.2*B7(dif)/N-turn);nov+=.2*(add/z-nov)Vj movement=Un dist/(9.*z)-(1.23-.46*Xp),-.55,.55);response=exp(0.5625*movement)Vj detect=nov;if(switched<0&&Xp<Th&&Xp>=.18&&detect<0.07){switched=Xp;Th=Xp;}}}K4;Yr Pivot{Zc mode=1,extent=12,outer=5;Zc every=2048,bias=5;Za heat=.35,Xy=.28;Yr Option{ll Xa;Za Wm;Zc cut,Ha,risk,Xo;};Yr List{Option a[16]Y8 n,edge;Ys put(Option q Z9 j=n++;Y5 j&&a[j-1].Wm<q.Wm)a[j]=a[j-1],--j;a[j]=q;}};Yr Pick{Uh m;Zc mid=0,Xo=Ts Xn=0,Wm=0;};Vi jitter(Za amp,Z0 seed,Zc u,W8 amp*Bv[((seed^Z0(u*509+v))*0x9e3779b9u)H4];}Yt choose(Yu,Zh Zn&w,Zc h,Ut,Za Js,Za scatter,Z0 seed,Pick&ans){List X1[41],Xf[41]Y8 sizes[2]={};X9 V3=Yh*Kl;Zh Yt clean=Bk+s.G>=1.;V4 f=Z3[h-1],t=Z3[h];Z0 Br=Zl[f][t]Yz X2=0;X2<2;X2++Z9 n=X2?N-h:h;Z4 groups=X2?Xf:X1;Zb Jb=0;Jb<=Y1 n-1,extent);Jb++Z9 i=X2?h+Jb:h-Jb;Zc u=X2?Ux]:Ux-1]Zr W5(u,h-1+X2)>8||(!Jb&&mode==2))Zf Z4&q=groups[sizes[X2]];q.n=0;q.edge=u Zr!Jb)q.put({0,0,h,0,0,0});Y2 Zb Wu=1;Wu<=Y1 n-Jb,outer);Wu++Z9 c=X2?i+Wu:i-Wu;Uh m;Ud=X2?h:c;Ji=i;Ub=(X2?c:h)-1 Zr!Y3,m))Xg Zc Xo=w.Vl(s,m,w.Vt(m),[]Wq{Yb}Lo Xo==w.X7 Xu p=c?Z3[c-1]:N,d=c<N?Z3[c]:N;Z0 Te=Zl[p][d]+Zl[Ux-1]][Ux]];Z0 Lk=X2?Zl[p][t]+Zl[Ux-1]][d]:Zl[p][Ux]]+Zl[f][d]Y8 g=Zc(Lk&Xk-Zc(Te&Xk,r=Zc(Lk Jn-Zc(Te Jn;ll money=(Yn[Tt]T9 Lz*(Yv[i]-Yv[Ud])-(Yv[Tt]-Yv Lz*(Yn[i]T9[Ud]);q.put({money,g*V3-r*Kv-money*Zy*Xl-Xo*Zx,c,g,r,Xo});Ve q.n)++sizes[X2];}}Zb Uj<sizes[0];a++)Zb Hw<sizes[1];b++La&x=X1[a];Z4&y=Xf[b]Y8 u=x.edge,v=y.edge Zr(u==f&&v==t)||(mode==3&&u!=f&&v!=t))Zf Z0 e=Zl[Wj Y8 g=Zc(e&Xk-Zc(Br&Xk,r=Zc(e Jn-Zc(Br Jn Vj center=g*V3-r*Kv+Js;Za noise=jitter(scatter,seed,Jk Vj Q3-1.e-12;Ya<x.n;i++La&l=x.a[i]Zr clean&&l.Wm+y.a[0].Wm<cutoff)Xg Xr<y.n;j++La&z=y.a[j]Zr clean&&l.Wm+z.Wm<cutoff)Xg Uh m;Ud=l.cut;Ub=z.cut-1;Ji=Kr+1;m.j=Vy;Jf=g+l.Ha+z.Ha;Jh=r+l.risk+z.risk;Ko=l.Xa+z.Xa;Zc Xo=l.Xo+z.Xo;Za d=Uk,1,Zy)-Zx*Xo;if(d+Js<=0 Ui Vc=d+Js+noise;if(Vc>ans.Wm)ans={m,h,Xo,d,Vc},Q3-1.e-12;}}}Zd ans.mid!=0;B6 apply(K1,Zh Pick&ans La&m=ans.m;Zc h=ans.mid;Z4 b=Lw Zr Ji<h)rotate(b+Ud,b+Ji,b+h)Zr m.j>h)rotate(b+h,b+m.j,b+Tt);Bg s.W9;w.Tf(s,m,ans.Xo);}Yt drive(K1,RNG&r,Za Wa,Ut Z9 h=1+U2(Hn)Zr Wy&&U2(8)<bias)h=Y1 Hn,Yg[Be]+1);Pick a;Z0 seed=Kh Zr!choose(s,w,h,Lx,coins[seed&4095]/Wa,heat/Wa,seed,a))Yb apply(s,w,a)Zr!w.Vc)Yl Yq}};Yc refreshValues(Yu){Zb Uj<N;++a){BESTV[a]=-1e9;Zb c:X6[a])BESTV[a]=Xi BESTV[a],sv(a,c)*Yh V6(a,c)-Td*T8[c]);}B6 mirror(K1,Z0 Zt){Bm=!Bm;Qn(O,L6);Qn(V7,K3);Qn(L7,L8);Tg(topo.Yk,topo.Qq);Uf Z9 l=lo[i];lo[i]=Hn-hi[i];hi[i]=Hn-l;data0[i]={Zc(O Lz,Tw};Qn(res[i],T8 Lz;xc[i]=0;Xr<i;j++){Qn(SR[i*N+j],SR[j*N+i]);Qn(Ll[L1,Ll[j]Lz;Qn(tax[L1,tax[j]Lz;Qn(Xb[L1,Xb[j]Lz;Qn(dead[L1,dead[j]Lz;}}Zb t=0;t<Yp;t++Z9 a Yj;Wh(a,N,-1);Ye Jx=Vu[u][t]Zr v>=0)a[v]=u;}Yd Vu[u][t]=a[u];}Z4 flip=[&](Zp&x){Tg(x.p.Yk,x.p.Qq);x.Qb(0,Hn);};Qn(V8,Uq)Zr We.H8){Survival tmp{};tmp.H8=We.H8;Wh(tmp.X0,N,-1)Ug a++Z9 b=We.X0[a]Zr b>=0)tmp.X0
[b]=a,tmp.n[b]=We.n[a];}We=tmp;Ve K4.periods Z9 Te Yj;Wh(Te,N,N)Ug a++){Te[K4.Qo[a]]=a;K4.Lj[a]=Hn-K4.Lj[a];}copy_n(Te,N,K4.Qo)Ug a++){K4.known[a][N/64]&=~(Qg(N%64))Yz Hw<a;b++La&x=K4.known[a][b/64];Z4&y=K4.known[b][a/64]Zr((x>>(b%64))^(y>>(a%64)))&1)x^=Qg(b%64),y^=Qg(a%64);}}}flip(s);flip(Km);w.W2 s)Qk)w.Y7[W6=w.Y7[k]+w.D[k];Ya<Hp;i++)Tg(net.p[i],net.p[i]+N)Y8 lower Yj,upper Yj;Ye Z9 a=Kg,b=Qp Yz v:V7[u])a=Xi a,Vy+1)Yz U4)b=Y1 b,Vy-1);lower[u]=a;upper[u]=b;}X9 local=.47,dis=.65,Xa=.72;Yd Vx v++H5 Xb[Wj>-100. Z9 i=Kr,j=Vy;Z4 penalty=Xx a,Zc k,Zc d Z9 Ww=k-(d<k)Vj charge=Za((Yn[k]T9[d])*L6[a]-(Yv[k]-Yv[d])*O[a])*Xl;Zc Jq=Tq,Xi lower[a]-Ww,Ww-upper[a]));Zd Xa*Un charge,-.4*Bw,2.*Bw)+dis*Bw*Y1 1.,.24*Jq);}Vj fee=Y1 penalty(u,j,i),penalty(v,Ba,j));Xb[Wj=sv(Jk*Yh-Tv(Jk-.075*Tu-local*(fee+Bw*.55*abs(i-j)/N);}Jo;J1;}Ze Ua archEvery=32,archLen=5;Ze constexpr Za archStart=.29,archHeat=1.3;Kd arch(K1,RNG&r,Za Wa,Ut Qz=U2(N)Zr Wy&&U2(3)H9)u=Be Y8 v=Ly[U2(32)]Vo;if(U2(3)H9&&nr[u]){v=u;u=T1[U2(Y1 nr[v],5))]Wv b=Kr+1,c=Vy Zr b+2>c)Lq l=Y1 b,1+U2(archLen)),q=Y1 N-c,1+U2(archLen)Lo U2(2))l=Uq[u]Zr U2(2))q=V8[v]Y8 a=b-l,d=c+q;if(a<0||d>N)Lq lo0=Xi{b+1,Kg-4,Vv-5}),hi0=Y1{c-1,Qp+6,Vn+5}Lo hi0<lo0)Yb ll L=Uu,R=Yn[d]T9[c],P=Uz,Q=Yv[d]-Yv[c]Y8 Uc[d-1],i=a?Z3[a-1]:N,j=d==N?N:Z3[d],f=Z3[b],t=Z3[c-1];Z0 add=Zl[i][f]+Zl[t][j]+Zl[Wj;Z0 sub=Zl[i][x]+Zl[u][f]+Zl[t][v]+Zl[y][j]Vj temp=archHeat/Wa;Za Z1=0;Pivot::Pick ans;Zb h=lo0;h<=hi0;h++Z9 k=Z3[h-1],z=Z3[h];Z0 A=add+Zl[k][x]+Zl[y][z],B0=sub+Zl[k][z];Uh m;T2=b;m.j=c;Ub=d-1;Jf=Zc(A&Xk-Zc(B0&Xk;Jh=Zc(A Jn-Zc(B0 Jn;Ko=(Yn[h]T9[b])*P-(Yv[h]-Yv[b])*L+(Yv[c]-Yv[h])*R-(Yn[c]T9[h])*Q;Za K9=coins[Kh&4095]*temp;Za raw=Jf*Yh*Kl-Jh*2.e-6-Ko*Zy*Xl+K9;if(raw+Zx*w.Vt(m)<=Z1)Zf Uh p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;Z4 no=[]Wq{Yb}Y8 X1=w.Vl(s,p,w.Vt(p),no)Zr X1==w.X7 Xu Xf=w.Vl(s,p2,w.Vt(p2),no)Zr Xf==w.X7 Ui Xo=Uk,1,Zy)+K9-Zx*(X1+Xf)Zr Xo<=Z1||!Y3,p)||!Y3,p2))Zf Z1=Xo;ans={m,h,X1+Xf,Xo,Xo};Ve!ans.mid)Yb Pivot::apply(s,w,ans)Zr!w.Vc)Yl Yq}Yr Drift{J8 lag[32]Yj;Zc at=Ts ema=-1;Za observe(Yu,Zc n,Za goal,Zc Ku,Za Tk,Za Q7 Z9 different=0,index=at++%n;Uf Qz=Ux],v=Uw(Ba);different+=lag[index][u]!=v;lag[index][u]=v;Ve at<=n)Zd 1.;Za Bz=(different+.05*N)/(Ku+.05*N)Vj ref=(N*(1.-exp(-Tk*8192*n*.46/N))+.05*N)/(goal+.05*N)Vj rel=Un Bz/ref,.35,2.5)Zr ema<0)ema=rel;ema+=.17*(rel-ema);Zd pow(ema,Q7);}}drift;Yc anneal(Zk,X8,Hk,Za heat=V2,Za mu0=Bl Y6 heat>.5&&N>=50)K8(V0 s.G));X9 curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;V4 mode=1,Yy=4,bias=6;X9 factor=2.09,initprice=0.71,pEnd=0.747;scan=2;term=.6;Za qq=1./Tb;Jr=29000/(qq*100+.002);U5){xc[i]=0;Xr<N;++j)Ll[L1=Zc(Jr*(qq*sv(i,j)-Tv(i,j)));}Jr*=Xl;X9 live=0.874,kept=1.4,rho=.27,K6=.05;Za ema=-1;Zc hist Yj;Uf)hist[Ux]]=Uw(Ba);V4 chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Za&d:Bv Qi u=(Zu(1048576)+.5)/1048576.;d=-log(-log(u));}weightR=.9;limitR=.5;pruneR=.7;Bw=Uv;layers=7;recovery=2.18;nextK=30;stepK=5;Th=.34;X9 grantW=0.76,gateW=1,radiusW=1.5;V4 freq=8;caution=.6;Bx=17;X9 lose=2.52;invK=stepK;if(invK&&N>=50)Uy Vj Xp=0;X9 ramp=lose*1.875,pivot=.018;V4 liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Ya<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP=5;conf=1.5;Q8=.06;rent=.05;Zh Yt adapt=N>=20,Xq=heat>0.5;if(Xq){Yp=recent.slot=0;Wh(V8,N,1);Wh(Uq,N,1);}Za Vh=0.001+38.0*Y1 0.01,Yh)Vj T0=adapt?Vh*(Xq?0.38:0.135):heat*estimateT0(s,Vb,1)Vj Tend=adapt
?Vh*0.055:T0*1e-4;Za Wa=V2/T0,adj=Bl;long X0=Ts Xy=Zo,invDur=V2/Xi 1e-9,Zz-Xy);Yl long U0=0,Vd=0;Zn Qu;Zp peak;Za Hc=-Z8;Zc arcs=0 Zi Zh Z4&Qm:K3)arcs+=Zc(Qm Yi);Zh Z0 Zt=N<50?0u:(4*arcs<N?6:13);V4 fq=15-mode;if(Zt)initQ(Zt);Yt Tl=Hq&&Lb<=B;if(Tl){Wh(Qu.Wc,N,4);Qu.W2 s);Qu.Wb=Hj Yd if(Kg||Qp!=Hn)Qu.Wb=Zs}Za control=V2;Zc Wo=0;X9 extra=(Hq)?initialExtraPrice(s):Bl;Za Zx=Bl,Zy=V2;Z4 Tm=[&](){Tl=false Zr!Hr)Zd;Z4 p=Q5(Z3)Zr X4(p)&&V1<=B)s.W2 p);Y2 s=Km;Hr=0;Yl}Vj nextMerge=.625;Za reflect=.45;constexpr Za sens=.92,goalTune=1.1,startLag=.28;Ua tau=15;Ze Pivot dual;RNG pivotRng(Vb.s^0xabb195c18ULL)Zi;;Vd++Y6(Vd&255)H9 Qi t=Zo;tick=1+Bx+Zc(Vd>>10)L4*invDur;Xp=Um;if(Tl&&Um>=reflect&&Um<.956&&!(Vd&16383)){reflect+=.25;mirror(s,Qu,Zt);Hc=-1e20;Z4 invert=[](Z4 Qm Z9 Qo Yj;Wh(Qo,N,-1);Uf)if(Qm[i]>=0)Qo[Qm[i]]=i;copy_n(Qo,N,Qm);};invert(hist);Ym<Y1 tau,drift.at);k++)invert(drift.lag[k]);Ve Tl&&Um>=archStart&&!(Vd&(archEvery-1)))Xr<Xi 1,256/archEvery);j++)U0+=arch(s,Qu,Vb,Wa,Lx)Zr Tl&&dual.mode&&Um>=dual.Xy&&Um<.982&&!(Vd&(dual.every-1))&&dual.drive(s,Qu,pivotRng,Wa,Lx))++U0;if(Hq&&Um>=.08+We.H8*.15)We.Tf(s)Zr Hq&&!(Vd&16383))K4.observe(s,Um)Zr Hq Y6!Hp&&Um>=net.Y0){K8(Yh);Jo;}net.save(s,Um);Ve Hq&&Um>=nextMerge&&Um<.975&&!Ue){nextMerge+=.085;Zp b=Km;Za f=U9;net.solve(b,Zz,Tq,Hp-960)Lo U9>f+Wk&&U9-s.F()+Zx*Hr>(Zy-1)*(Km.Xa-Lb)*Xl){s=Km;if(Tl){Hr=0;Qu.W2 s);}}Ve N>=20&&(Vd&16383)H9 Y6!Vd||(Vd&Vg==0)J1;Ve Zt Y6(Vd&8191)H9)updateCoalitions(s,Vb)Zr Xq&&(Vd&4095)H9 Qi f=s.F(Lo f>Hc){peak=s;Hc=f;Ve(Vd&Vg==0){recent.save(peak);Hc=-Z8;}Ve(Vd&511)H9 Qz=Jg Vd>>8)%N);rerank(s,u);rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,Zt);fillQ((u+1)%N,Zt);Ve Xq)Zy=V2+initprice*extra*Xi Bl,V2-Um/pEnd);Vf mu0>Bl)Zy=V2+mu0*Xi Bl,V2-1.2*Um);Ve Tl Qi u=Um/stopsoft;if(u>=V2)Tm();Y2{if(Vd&&!Hr)++Wo;if(Vd&&(Vd&8191)H9){control=Un control*exp(.10*(CH*.18-Wo/32.0)),.04,4.0);Wo=0 Zr!Qu.Wb&&(Vd Vo)H9)Qu.adjust(s);}Zx=Vh*.075*.25*control*pow(2.0/.075,u*u);}Ve adapt&&Vd&&(Vd&8191)H9 Qi rate=(U0-X0)/8192.0;Za decay=Zt&&Xq?fade:0.01;Za Tk=factor*(Zt?1.2:V2)*(Xq?0.019:0.003)*pow(decay,Um*(1+curve*(1-Um))*cooldown)Y8 changes=0;Uf Z9&h=hist[Ux]],v=Uw(Ba);changes+=h!=v;h=v;}Za goal=N*(1-exp(-kept*Tk*8192/N))Vj Bz=changes/(goal+.02)Zr Hq){Bz*=K4.response;if(Um>=startLag)Bz*=goalTune*drift.observe(s,tau,goal,changes,Tk,sens);Ve ema<0)ema=Bz;ema+=(Bz-ema)*rho;Za step=Un-K6*log(.025+live*ema+(1-live)*rate/(Tk+1e-6)),-.06,.06);adj=Un adj+step,-1.8,V2);X0=U0;}Wa=V2/(T0*pow(Tend/T0,Um)*exp(adj));}Lm=recovery/Wa;Uh m;Za Wn=-1;if(Zt&&Vd%GRate==0 Y6!heatBath(Jz,Wa,Zy,Tl?Zx:0,Wn))Zf}Vf Zt&&(Vb.s>>60)<(Z0)mode Y6!((Vb.s&7)?braid(Jz,Yy,bias):four(Jz,Yy,bias)))Zf}Vf Zt&&Jg Vb.s>>60))<mode+fq Y6 Wq(Vb.s>>48&15)<chance Y6!fan(Jz,Wa,Lx*Y1 10,Hr),Wn))Zf}Vf!quick(Jz))Zf}Vf!propose(Jz,Zt)Ui d=Uk,1,Zy)Zr Tl Z9 Te=Qu.Vt(m)Vj Js=H3;Z4 rescue=[&]B7 bump Y6 Xw||Xp<pivot)Zd;Za grant=Js*(lose+Xp*Xp*ramp)Zr Xp>=Th+.01&&d+grant<=bump&&Jg Vb.s>>34)&15)<freq Y6 d+grant+radiusW*Bw<=bump)Zd;Z4 loss=[&]Y4{if(a<0||b>=N)Zd 0.;Zc Uc[b]Le;Zd res[x]+T8[y]-(e&Xk*Kl*Yh+(e Jn*Kv;}Vj opt=Xi{loss(Ud-1,Ji),loss(Ub,Ud),loss(Ji-1,Tt)});grant=gateW*grant+grantW*opt;Ve d+grant>bump&&Y3,m)){Qc=Xp>=Th?layers:0;if(Ln(s,Qu,m,d+Js,Lx,Qc)){++U0 Zr!Hr)Yl}}}Zr d+Js+Zx*Te<=0){rescue(0);Zf}Z4 Wd=Xx x){Zd d+Js<=Zx*x;}Y8 Xo=Qu.Vl(s,m,Te,Wd)Zr Xo==Zn::X7||Wd(Xo)Y6!Xw&&Xp>=pivot Z9 z0=Z3[Ud],z1=Z3[Ji]Y8 pay=Qu.Wb?0:Qu.Xb[Ud]*Qu.Xc(z0,Ud+Tt-
Ji)+Qu.Xb[Ji]*Qu.Xc(z1,Ud);rescue(Zx*(pay-Te));}Zf Ve!(Xw==2?fourPrec(W7:Xw?K7(W7:Y3,m))Y6!Xw&&Zc(Vb.s>>50&15)<liftR&&lift(s,m,Qu,Js,Lx,Vb)){U0++Zr!Hr)Yl}Zf Ve!Xw)turn(s,Qu,m,Xo);Y2{Vp;Qu.Tf(s,m,Xo);}}Y2{if(d<0&&d+(H3)<=0 Tz!Q9(W7)Zf Vp;}U0++Zr!Hr&&(d>0||Tl||Zy!=V2)&&Lb<=B)Yl}Tm();Yl Wy=0;}Ze uint16_t J9 Yj Yj;Vk Vm=0;Yc buildNetEdges(Y6!Hp){Vm=0;Zd;}U5)memset(J9[i],0,sizeof(uint16_t)*N)Yz r=0;r<Hp;++r){Zh X5*Qm=net.p[r];Ym+1<Hs)J9[Qm[k]][Qm[W6]++;}Vm=Hp;}Lp Ka Y4{if(a<0||b<0||a>=N||b>=N||!Vm)Zd Bl;Zd Y1 V2,Za(J9[a][b])/Vm);}Yr Band{using U64=Zv;Yr Kn{U64 a,b;Kn operator&(Kn x)Kf{a&x.a,b&x.b};}Kn operator|(Kn x)Kf{a|x.a,b|x.b};}Ys mark(Zc k){(k<64?a:b)|=Qg(k&63);}Ys del(Zc k){(k<64?a:b)&=~(Qg(k&63))Wv W0()Kf a?Xm(a):64+Xm(b)Wv pop(Y6 a Z9 i=Xm(a);a&=a-1;Zd i Wv i=Xm(b)+64;b&=b-1;Zd i;}Yt has(Zc k)Kf((k<64?a:b)>>(k&63))&1 Wv Yx()Kf B1(a)+B1(b);}operator Yt()Kf a||b;}};Ze Kn Y7(Zc i){Zd{i<64?(Qg i)-1:Hl,i<=64?0ULL:(Qg(i-64))-1};}Ze Ua M=128,H=1<<16,W=1024,K=24;Yr Job{Zc at,to,early,late,Ja,X0,Wu,Zz;ll o,p;Kn V7,pref;};Yr Line{Kn rem,due;Zc tm,X0;Z0 hash;Za Xn;};Yr Ed{Za raw,f;Z0 code;Zc src;J8 Kb;};Yr Back{J8 father,Kb;}Y8 Yy=244,degree=15,Jt=112,cap=6;Za Qd=1.;Za fee=0.188,noise=.044,alpha0=.24,disp=.12;Zc cutbin[W*(K+8)]Vj margin=.11,bins=126;Za noise0[4096]Vj wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Yj={}Y8 tries=5,land=2;Za breadth=1.04,capRange=.6,wide=1.4;Hv>select(Yu,X8 Z9 n=Y1{N,126,Jt/2+Zu(Jt)}Lo Qj>=chance Z9 Xy=Zu(N-n+1)Zr Zu(5)H9)Xy=Zu(2)?0:N-n;Wh(brk,N,1);Zd{Xy,Xy+n}Wv Yx=Y1 land,(n+10)/11)Vj Hd=Uv,cash Yj,Qw Yj;Zc Kw Yj,center[2]Y8 X1=N,Xf Q2 i=1;i<N;i++Z9 a=Ux-1],b=Ux]Vj ev=sv(Qr*Yh-Tv(Qr;cash[i]=(ev-grip*(res[a]+T8[b]))/Hd+mix*(Vm?Ka(Qr:We.strength(Qr);Kw[i-1]=i;}cash[0]=.5;Za g=1.e6;Zc W0=Zu(N),Xv=Zu(N)Yz r=0;r<tries;r++Z9 i=1+Zu(Hn),a=Ux-1]Y8 num=Y1 J6[a],14)Zr!num Xu u=X6[a][Zu(num)]Y8 j=Kr Zr!j||abs(j-i)<n/6||abs(j-i)>capRange*N Ui b=cash[i]+cash[j]+(res[a]+T8[u]-sv(a,u)*Yh+Tv(a,u))/Hd;if(b<g)W0=i,Xv=j,g=b;}center[0]=W0;center[1]=Xv;Za fuzz=wobble*(.5+Qj)Vj w=wide*Y1 N,Xi n,Zc(n*(1+Qj))))Yz i=1;i<N;++i Z9 d=N;Xr<Yx;j++)d=Y1 d,abs(i-center[j]))Vj z=(d*Yx-.42*n)/w;Za near=z;Qw[i]=near+breadth*cash[i]-fuzz*Bv[Va Vo];brk[i-1]=0;}J7(Kw,Kw+n-1,Kw+Hn,[&]Y4{Zd Qw[a]<Qw[b];});Ym<n-1;k++Z9 i=Kw[k];X1=Y1 i,X1);Xf=Xi i,Xf);brk[i-1]=1;}X1=Tq,X1-1);Xf=Y1 N,Xf+1)Zr X1<n/6)X1=0;if(N-Xf<n/6)Xf=N;Zd{X1,Xf}Wv He=0,tab[H]={},loc[H],own Yj,Jc[M],Ur;Z0 Wm[M]Vj Xn[M][M],share[M],Q8[M],V3,Hd;ll po[M],pp[M]Y8 pi[M];Job Kb[M];Ed pool[W*(K+8)];Line Xz[W],after[W];Back route[M][W];Band(){RNG gen(212733)Zi Z4&x:Wm)x=gen.Y0();}Za w Y4 Zh{Zj e=Zl[a][b];Zd(e&Xk*V3-(e Jn*Kv;}Ys prepare(Yu,X8,Zc l,Zc r,Yt T7){Hd=Uv;V3=Yh*Kl;Zc m=0;Wh(own,N,-1)Yz i=l;i<r;Z9 j=Ba;Y5 j<r&&!brk[j-1])++j;Job&z=Kb[m++];z.at=i;z.to=j;i=j;}Ur=m;if(T7)Tg(Kb,Kb+m);po[0]=pp[0]=pi[0]=0;Ya<m;i++La&z=Kb[i]Y8 a=z.at,b=z.to;Zc low=0,Hc=N;Wr Qz=X3;own[u]=i;low=Xi low,Kg-k+a);Hc=Y1 Hc,Qp-k+a);}z.Wu=b-a;z.early=T7?r-Hc-z.Wu:low-l;z.late=T7?r-low-z.Wu:Hc-l;z.o=Uu;z.p=Uz Zr T7)Qn(z.o,z.p);z.Ja=Z3[T7?b-1:a];z.X0=Z3[T7?a:b-1];po[Ba]=po[i]+z.o;pp[Ba]=pp[i]+z.p;pi[Ba]=pi[i]+z.Wu;Jc[i]=i;}sort(Jc,Jc+m,L2){Zd Kb[i].late<Kb[j].late;});Ya<m;i++)Kb[Jc[i]].Zz=i;Zc Vt=l?Z3[l-1]:N,Y0=r<N?Z3[r]:N;Kb[m].X0=T7?Y0:Vt;Kb[m].Ja=T7?Vt:Y0;Z4 arc=[&]Y4{Zd T7?w(b,a):w(Qr;}Yz Uj<=m;a++Qz=Kb[a].X0,b=a==m?0:a+1,v=Kb[b].Ja;Za z=arc(Jk;Q8[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(T7?T8[u]-res[v]:res[u]-T8[
v]))+alpha0*(T7?T8[u]:res[u]));}Ya<=m;i++){Job&d=Kb[i];d.pref={};d.V7={}Zr i<m)V9=d.at;k<d.to;k++Jx=X3 Yz a:(T7?K3[v]:Vz)H5 own[a]>=0&&own[a]!=i)d.V7.mark(own[a]);}Za Ql[K]Y8 nn=0,ind[K]Y8 k=i==m?0:Ba;Xr<=m;j++Qi Vl=arc(d.X0,Kb[j].Ja)-Q8[j]+share[j?j-1:m]-share[i];Xn[L1=Vl/Hd;if(Vm&&j!=m&&j!=i&&j!=k Qi ns=T7?Ka(Kb[j].Ja,d.X0):Ka(d.X0,Kb[j].Ja)Zr ns>0.01)Vl+=0.12*Hd*ns;Ve j==m||j==i||j==k Ui z=Vl-disp*Hd*(.014*abs(pi[k]-pi[j])+.2*Y1 4,Xi{0,Kb[j].early-pi[k],pi[k]-Kb[j].late}))Lo nn==degree&&Ql[nn-1]>=z Xu t=Y1 nn,degree-1);Y5 t&&Ql[t-1]<z)Ql[t]=Ql[t-1],ind[t]=ind[t-1],--t;Ql[t]=z;ind[t]=j;nn=Y1 nn+1,degree);}Xr<nn;j++)d.pref.mark(ind[j]);}}Ys scan(Zk,X8,Zc l,Zc r,Yt T7,Za Tj){prepare(s,Vb,l,r,T7)Y8 m=Ur;Line*x=Xz,*y=after;x[0]={Y7(m),Y7(m),0,m,0,0}Y8 n=1,Z1=-1,ix=Ts Hc=1.e-12,low=-1.;Zc owner=0,id0=-1;Za ev=fee*Hd*(.4+1.2*Qj),eta=noise*Hd*1.7*Qj Vj inv=Qd*Xl/Hd;ev/=Hd;eta/=Hd;Ya<4096;i++)noise0[i]=eta*Bv[Va Vo];Ym<m&&n;k++Y6!(k&3)&&Zo>Tj)Xg Zc num=0;He++Y8 counts[256]={}Vj floor=low-margin;Kn suffix={~Y7(k+1).a&Y7(m).a,~Y7(k+1).b&Y7(m).b}Yz j=0;j<n;j++La&t=x[j];Kn a=t.rem;Zc w=Jc[t.due.W0()],expires=Kb[w].late,at=t.tm;if(expires<at Xu v=t.X0;Kn heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Y8 gaps=heads.Yx();Kn Kx=(heads|Kb[v].pref)&a;Zc Br=heads.W0(Lo Br+1<m&&a.has(Br+1))Kx.mark(Br+1)Zr expires==at)Kx={},Kx.mark(w);Y5 Kx Z9 i=Kx.pop();Z4&z=Kb[i]Zr z.early>at||z.late<at||(i!=w&&expires<at+z.Wu)||(z.V7&a)Xu g=gaps+Zc(i&&a.has(i-1))+Zc(a.has(Ba))-1;if(g>cap)Zf ll C=0;if(i!=Br){Kn b=a&Y7(i);Y5 b Qz=b.W0()Y8 e;if(u<64){U64 U8=(~b.a)&(Hl<<u)Zr U8){e=Xm(U8);b.a&=(Hl<<e)Lu{e=64;b.a=0;}}Y2{U64 U8=(~b.b)&(Hl<<(u-64));e=64+Xm(U8);b.b&=(Hl<<(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Za d=t.Xn+Xn[v][i]-C*inv;Kn tail=a;tail.del(i)Zr tail.a==suffix.a&&tail.b==suffix.b Qi Xa=d+Xn[i][W6 Zr Xa>Hc)Hc=Xa,Z1=k,owner=j,id0=i;}Z0 h=t.hash^Wm[i]Y8 b=(h+Wm[i]*13585u)H4;Za fit=d-ev*g+noise0[Va&4095]Zr fit<floor&&n>Yy/2&&h!=0 Xu e;if(tab[b]==He&&pool[loc[b]].code==h&&pool[loc[b]].Kb==i){e=loc[b]Zr d<=pool[e].raw)Zf counts[cutbin[e]]--Lu tab[b]=He,loc[b]=e=num++Y8 bin=84+Zc(Un(fit-low)*bins,-84.,171.));counts[bin]++;cutbin[e]=bin;pool[e]={d,fit,h,j,(J8)i};}}Zc cap=Yy,Hf=255;Y5 Hf>0&&cap>counts[Hf])cap-=counts[Hf--]Zr num>=Yy)low+=(Hf-84)/bins;Y2 low=Xi-2.5,low-.2);n Q2 Uj<num&&n<Yy;a++Z9 b=cutbin[a]Zr b<Hf||(b==Hf&&--cap<0)Xu j=n++;Z4&c=pool[a]Y8 i=c.Kb;Z4&z=Kb[i];Z4&t=y[j];t=x[c.src];route[k][j]={(J8)c.src,(J8)i};t.Xn=c.raw;t.rem.del(i);t.due.del(z.Zz);t.tm+=z.Wu;t.X0=i;t.hash=c.code;}Qn(x,y);Ve Z1>=0 Z9 ids[M];ids[Z1]=id0;ix=owner;V9=Z1-1;k>=0;k--La z=route[k][ix];ids[k]=z.Kb;ix=z.father;}Z4 p=Z3;Zc a=T7?r-pi[Z1+1]:l;Ym<=Z1;k++La&z=Kb[ids[T7?Z1-k:k]]Yz j=z.at;j<z.to;j++)p[a++]=Z3[j];Ve!X4(p))Zd;if(V1>B)Qd=Y1 32.,Qd*1.35);Y2{Qd=Xi 1.,Qd*.91)Zr scoreF(p)>s.F()+1.e-12)s.W2 p),Yl}}}Ys apply(Zk,X8,Za Tj){Y5 Zo<Tj La[l,r]=select(s,Vb)Y8 a=r-l;scan(s,Vb,l,l+a,Zu(2),Tj);}}};Yc polish(Zk,Hk){Z7>firstSucc(N),lastPred(N);Yt Hg=Hj Y5 Hg Bb){Hg=Zs Zb Uj<N Bb;a++)Zb Wu=1;Wu<=4;Wu++)Zb dir=0;dir<2;dir++)Zb d=1;d<N;d++){Uh m;Xw=0;if(dir==0){T2=a+Wu;Ub=Ji+d-1 Lu{Ji=a;Ub=a+Wu-1;Ud=a-d;Ve Ud<0||Ub>=N||Ji>Ub)Xg Ws Zr Uk,1)>Wk&&Q9(W7){Vp;Hg=Hj}Ve Zo>=Zz)Xg U5 Z9 fs=N,lp=-1;B8:K3[Ux]])fs=Y1 fs,Vy)Yz u:V7[Ux]])lp=Xi lp,Kr);firstSucc[i]=fs;lastPred[i]=lp;}Zb Uj+2<N Bb;++a Z9 x=Z3[a],cMax=Y1{Hn,hi[x],firstSucc[a]-1})Yz c=a+2;c<=cMax;++c Z9 y=Z3[c]Zr lo[y]>a||lastPred[c]>=a)Zf Uh m{
};Xw=1;T2=-1;Ub=c;deltaSwap(W7 Zr Uk,1)>Wk&&Tc(W7){Vp;Hg=Hj Xg}}}}Yl}Yc considerRoute(Zp&Qe,Q0&Wl){Zp Qf;Qf.W2 Wl);Yt improves=Qe.Xa>B?Qf.Xa<Qe.Xa:Qf.Xa<=B&&Qf.F()>Qe.F()+Wk;if(improves&&X4(Wl)){Qe=Lt(Qf);Yw(Qe);}B6 mergeChains(Zk,X8,Zc X1,Zc Xf,Za Hh){Yr Chain{Z7>jobs,required;Zg<ll>Wf{0};}Us[2];Z7>color(N,-1),Ql(N,0)Y8 X2=0;V4 run=1+Zu(6)Yz k=X1;k<Xf;Z9 Tj=Y1 Xf,k+1+Zu(run))Zi;k<Tj;++k Jx=X3;Chain&c=Us[X2];color[v]=X2;c Qh.K0;Ql[v]=Zc(c Qh Yi);c.Wf.Zm c.Wf.Hm+Kq);}X2^=1;Ve T3.Xe)Zd;Zb d=0;d<2;++d)B8:Us[d]Qh Z9 need Q2 u:Vz)if(color[u]==1-d)need=Xi need,Ql[u]);Us[d].required.Zm need);}V4 n0=Us[0]Qh Yi,n1=T3 Yi,Tn=2*(n1+1);X9 Xj=-1e100;Ls>dp((n0+1)*Tn,Xj);Zg<Z0 char>Qx(dp Yi,0);V4 Vt=Uw(X1-1),after=Uw(Xf);X9 gainWeight=V0 s.G);Z4 arc=Xx u,W8 gainWeight*sv(Jk V6(Jk;};dp[0]=dp[1]=0;Ya<=n0;++i)Xr<=n1;++j Z9 Wg=i*Tn+2*j,k=X1+i+j;if(dp[Wg]==Xj&&dp[Wg+1]==Xj Xu prev0=i?Us[0]Qh[i-1]:Vt,prev1=j?T3[j-1]:Vt;ll Lg=L0+Yn[X1]+Us[0].Wf[i]+Us[1].Wf[j]Yz d=0;d<2;++d Z9 h=d?j:i,other=d?i:j;Zh Chain&c=Us[d]Zr h==Zc(c Qh Yi)||c.required[h]>other Xu v=c Qh[h]Zr k<Vv||k>Vn Ui f0=dp[Wg]+arc(prev0,v),f1=dp[Wg+1]+arc(prev1,v)Y8 dest=d?Wg+3:Wg+Tn;dp[Lr=Xi f0,f1)-Hh*Za(Lg*Vw)/B;Qx[Lr=f1>f0;}}Zc i=n0,j=n1,off=i*Tn+2*j;Zc d=dp[off+1]+arc(T3.Hm,after)>dp[off]+arc(Us[0]Qh.Hm,after);Z7>p=Z3;V9=Xf-1;k>=X1;--k Z9 Qo=Qx[i*Tn+2*j+d];Kp=d?T3[--j]:Us[0]Qh[--i];d=Qo;}Uo;B6 Hi(Zk,X8,Zc Yy,Zc maxRun,Za Hh,Hk){Yr Unit{Zc B2,end,B3,latest;ll Wf,Zy;};Zg<Unit>Ur;Z7>owner(N)Ug Z9 b=Y1 N,a+1+Zu(maxRun));Unit u{a,b,0,N,Uu,Uz}Yz h=a;h<b;++h Jx=Z3[h];owner[v]=Ur Yi;u.B3=Xi u.B3,Vv-(h-a));u.latest=Y1 u.latest,Vn-(h-a));}Ur.Zm u);a=b;}V4 n=Ur Yi;Yy=Y1 Yy,n);V4 masks=1<<(Yy-1),Jt=2*Yy,Wz=masks*Jt;X9 Xj=-1e100;Z7>needed(n*Yy,0)Yz Xz=0;Xz<n;++Xz)Zb t=0;t<Yy&&Xz+t<n;++t){Zh Unit&u=Ur[Xz+t]Yz h=u.B2;h<u.end;++h)Zb p:V7[Z3[h]]Z9 idx=owner[p]Zr idx>=Xz&&idx!=Xz+t)needed[Xz*Yy+t]|=1<<(idx-Xz);}}X9 V3=V0 s.G);Ls>link(n*(4*Yy+1))Yz Uj<n;++a)Zb b=Tq,a-2*Yy);b<Y1 n,a+2*Yy+1);++b Z9 x=Z3[Ur[a].end-1],y=Z3[Ur[b].B2];link[a*(4*Yy+1)+2*Yy+b-a]=V3*sv(x,y)V6(x,y);}Ls>dp(Wz,Xj),Y0(Wz);Zg<Z0 J8>back((n+1)*Wz);Z7>Yx(masks),advance(1<<Yy)Yz m=1;m<masks;++m)Yx[m]=Yx[m>>1]+(m&1)Yz m=1;m<(1<<Yy);++m)advance[m]=(m&1)?1+advance[m>>1]:0;dp[Yy-1]Q2 Jd=0;Jd<n;++Jd Y6(Jd&7)H9&&J0;fill(Y0.Yk,Y0.Qq,Xj)Yz m=0;m<masks;++m Z9 Xz=Jd-Yx[m]Zr Xz<0||Xz>=n Xu Je=m<<1;if(n-Xz<Yy&&(Je>>(n-Xz))Xu Ww=Ur[Xz].B2;ll Lg=L0+Yn[Ww]Yz U8=Je;U8;U8&=U8-1){Zh Z4&u=Ur[Xz+Xs(U8)];Ww+=u.end-u.B2;Lg+=u.Wf Wv Ju=((1<<Y1 Yy,n-Xz))-1)&~Je Zi;Ju;Ju&=Ju-1 Z9 t=Xs(Ju),b=Xz+t Zr(needed[Xz*Yy+t]&~Je)||Ww<Ur[b].B3||Ww>Ur[b].latest Xu combined=Je|(1<<t),Jb=advance[combined],dest=(combined>>(Jb+1))*Jt+Yy+t-Jb;Za Z1=Xj;Zc Q8 Q2 z=0;z<Jt;++z Qi Qw=dp[m*Jt+z]Zr Qw==Xj Xu a=Xz+z-Yy;if(a>=0)Qw+=link[a*(4*Yy+1)+2*Yy+b-a]Zr Qw>Z1){Z1=Qw;Q8=m*Jt+z;}Ve Z1==Xj)Zf Z1-=Hh*Za(Lg*Ur[b].Zy)/B;if(Z1>Y0[Lr){Y0[Lr=Z1;back[(Jd+1)*Wz+Lr=Q8;}}}dp.Qn(Y0)Wv z=max_element(dp.Yk,dp.Yk+Jt)-dp.Yk Zr dp[z]==Xj)Zd;Z7>p(N)Y8 end=N;Zb Jd=n;Jd>0;--Jd Z9 Xz=Jd-Yx[z/Jt],idx=Xz+z%Jt-Yy;Zh Z4&u=Ur[idx];end-=u.end-u.B2;Bs(Lw+u.B2,Lw+u.end,p.Yk+end);z=back[Jd*Wz+z];}Uo;B6 exactBudget(Zk Y6 N>18||Lb<=B)Zd;T6,L0),Z1(W1,B+1);Zg<Z0 char>Qx(W1);Z7>need(N,0)Jj)Zb p:Vz)Jl|=1<<p;Z1[0]Q2 Vq=0;Vq<W1;++Vq Y6 Vq)Lg[Vq]=Lg[Vq&(Vq-1)]+O[Xs(Vq)]Zr Z1[Vq]>B Xu Ww=Qy(Vq)Yz X1=(W1-1)^Vq;X1;X1&=X1-1 Jx=Xs(X1)Zr(Jl&~Vq)||Ww<Vv||Ww>Vn)Zf ll Xa=Z1[Vq]+Lg[Vq]*Wt Y8 dest=Vq|Bc Zr Xa<Z1[Lr){Z1[Lr=Xa;Qx[Lr=v;}}Ve Z1.Hm<=
B){Z7>p(N)Y8 Vq=W1-1;V9=Hn;k>=0;--k){Kp=Qx[Vq];Vq^=1<<Kp;}s.W2 p);Yl}B6 exactBitmaskDP(Zk,Hk Y6 N<2||N>15||J0;T6,L0)Yz m=1;m<W1;++m)Lg[m]=Lg[m&(m-1)]+O[Xs(m)];Z7>need(N,0)Jj)Zb u:Vz)Jl|=1<<u;Z4 Jm>{X9 NEG=-1e100;Ls>dp(Zq)W1*N,NEG);Zg<uint8_t>par(Zq)W1*N,255)Vj cw=Zy*Xl;Ke H5!Jl&&Vv==0)dp[Zq)Bc*N+v]=-cw*B7)(L0*Wt)Yz m=1;m<W1;++m Y6(m&1023)H9&&J0{}Y8 Ww=Qy(m)Zr Ww>=N)Zf ll c=Lg[m];X9*Qm=&dp[Zq)m*N]Yz U8=((W1-1)^m);U8;U8&=U8-1 Jx=Xs(U8)Zr(Jl&~m)||Ww<Vv||Ww>Vn Ui costTerm=cw*B7)(c*Wt),J5=NEG;Zc bestU=-1;Zb ub=m;ub;ub&=ub-1 Qz=Xs(ub)Vj Qw=Qm[u]Zr Qw<=-1e90 Ui nv=Qw+V3*sv(Jk V6(Jk-costTerm;if(nv>J5){J5=nv;bestU=u;}Ve bestU>=0){Zw idx=Zq)(m|Bc)*N+v;if(J5>dp[idx]){dp[idx]=J5;par[idx]=(uint8_t)bestU;}}}}Zc B4=-1;Za bestVal=NEG;Ke Qi Qw=dp[Zq)(W1-1)*N+v]Zr Qw>bestVal){bestVal=Qw;B4=v;}Ve B4<0)Zd{};Z7>p(N)Y8 m=W1-1,Qa=B4;V9=Hn;k>=0;--k){Kp=Qa;Zc Qo=par[Zq)m*N+Qa];m^=(1<<Qa);Qa=Qo;}Zd p;}Vj Zy=V2;Zb iter=0;iter<5 Bb;++iter Qi V3=V0(Ue?s.G:Km.G));Z4 p=Q4=V1;Lf,0.5*(V2+Zy));}}Kd smallSearch(Zk,Hk){Z7>Wl(N),need(N)Jj)Zb u:Vz)Jl|=1<<u;Z0 visits=0;Yt stopped=Zs Z4 dfs=[&](Z4&&self,Zc k,Zc Vq,ll Lg,ll Xa,Za g,Za e)->Ys{if((++visits&4095)H9&&Zo>=Zz)stopped=Hj if(stopped||Xa>B)Zd;if(k==N Qi f=logq(g)-Za(Xa)/B-0.002*e;if(f>U9){s.W2 Wl);Yl}Zd;}Ke H5!(Vq&Bc)&&Vn<k)Zd;Ke Y6(Vq&Bc)||(Jl&~Vq)||Vv>k Xu X0=k?Wl[k-1]:-1;Wl[k]=v;self(self,k+1,Vq|Bc,Lg+Kq,Xa+Vw*Lg+POUT[v]*Kq,g+sv(X0,v),e+rv(X0,v));}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;B6 exactWindowDP(Zk,Hk Y6 N<=15||J0;Zg<Z7>>C(N+1);Zg<ll>forcedO(N+1,L0)Y8 maxC=0;Ym<=Hs){Ke Y6 Vn<k)forcedO[k]+=Kq;Vf Vv<k&&Vn>=k)C[k].K0;}maxC=Xi maxC,Wq C[k]Yi)Zr maxC>20)Zd;}Zg<Z7>>bitOf(N+1,Z7>(N,-1));Ym<=Hs)Zb Hw<Wq C[k]Yi;++b)Hu[C[k][b]]=b;Z4 Jm>{Yr St{Zj Vq;X5 X0;Za Qw;Zc Qx;};Zg<Zg<pair<X5,X5>>>Hb(N+1);Zg<Zg<St>>lay(2);lay[0].Zm{0u,-1,Bl,-1});Ua HSIZE=1<<20,MAX_ST=24000;Zg<Zv>hkey(HSIZE,Hl);Z7>hval(HSIZE,-1),To;To.reserve(16384);Ym<Hs Y6(k&7)H9&&J0{}Y8 B5=0,Jv=-1;Z7>elig;Ke)if(Vv<=k&&Vn>=k){elig.K0 Zr Vn==k Y6 Hu[v]>=0)B5|=1<<Hu[v];Y2 Jv=v;}}Zc szK=Wq C[k]Yi,nextBit[22]Yz Hw<szK;++b)nextBit[b]=bitOf[W6[C[k][b]];Yr EI{Zc v,ob,nb;Zj preq;};Zg<EI>einf;B8:elig){Yt blk=Zs Zj preq Q2 u:Vz Y6 Qp<k Xu bu=Hu[u]Zr bu>=0)preq|=1u<<bu;Y2{blk=Hj Xg}Ve!blk)einf.Zm{v,Hu[v],bitOf[W6[v],preq});}Z4&curL=lay[k&1];Z4&Jw=lay[!(k&1)];Jw.clear()Yz Ww:To){hkey[Ww]=Hl;hval[Ww]=-1;}To.clear()Yz si=0;si<Wq curL Yi;++si){Zh St&st=curL[si];Zj missM=Kz B5&~st.Vq;Zc nMiss=Qy(missM)+(Jv>=0?1:0)Zr nMiss>1)Zf ll Lg=forcedO[k];Zj mm=st.Vq,proj=0;Y5 mm Z9 b=Xs(mm);mm&=mm-1;Lg+=O[C[k][b]]Y8 nb=nextBit[b]Zr nb>=0)proj|=1u<<nb;}for(Zh Z4&ei:einf Jx=ei.v;if(ei.ob>=0&&((st.Vq>>ei.ob)&1u)Tz nMiss==1 Y6 Jv>=0 Y6 v!=Jv)Zf}Vf ei.ob<0||!((missM>>ei.ob)&1u))Zf Ve(ei.preq&~st.Vq)!=0)Zf Zj nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Vj lk=st.X0>=0?(V3*sv(st.X0,v)V6(st.X0,v)):Bl;Za nv=st.Qw+lk-Zy*Za(Lg*Wt)*Xl;Zv Wm=((Zv)nm<<10)|(Zv)(v+1)Y8 h=Jg Wm*0x9e3779b97f4a7c15ULL)>>(64-20));Y5 hkey[h]!=Hl&&hkey[h]!=Wm)h=(h+1)&(HSIZE-1)Zr hkey[h]==Hl){hkey[h]=Wm;hval[h]=Wq Jw Yi;To.Zm h);Jw.Zm{nm,(X5)v,nv,si})Lu{Zc ix=hval[h]Zr nv>Jw[ix].Qw){Jw[ix].Qw=nv;Jw[ix].Qx=si;}}}Ve Jw.Xe)Zd{}Zr Jw Yi>MAX_ST){J7(Jw.Yk,Jw.Yk+MAX_ST,Jw.Qq,[](Zh St&a,Zh St&b){Zd a.Qw>b.Qw;});Jw.U7(MAX_ST);}Hb[W6.reserve(Jw Yi)Zi Z4&v:Jw)Hb[W6.emplace_back(v.X0,v.Qx);}Z4&fin=lay[N&1]Zr fin.Xe)Zd{}Y8 bi Q2 i=1;i<Wq fin Yi;++i)if(fin[i].Qw>fin[bi].Qw)bi=i;Z7>ord(N)Y8 ci=bi;V9=N;k>=1;--k){ord[k-1]=Hb[k][ci].W0;ci=Hb[k][ci].Xv;}Zd ord;}Vj Zy
=V2;Zb it=0;it<5 Bb;++it Qi V3=V0(Ue?s.G:Km.G));Z4 p=Q4=V1 Vj prevBest=U9;Lf,0.5*(V2+Zy));Vf it>=1&&fabs(U9-prevBest)<Wk)Xg}}Zc main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;X9 TL=atof(envs("ROUTE_TL","4.75"));RNG Vb(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);readAll();N=Wq Xt;L0=Xt;B=Xt;Qv.U7(N);O.U7(N);L6.U7(N);POUT.U7(N);Bk=0;Uf){Qv[i]=readReal();O[i]=Xt;L6[i]=Xt;POUT[i]=Xt;Bk+=Qv[i];anchorCost+=L6[i]*L0+O[i]*POUT[i];}SR.assign(Zq)N*N,0)Ki<Zq)N*N;i++)SR[i]=Y1 readMilli(),100000u)Ki<Zq)N*N;i++)SR[i]|=Y1 readMilli(),1000u)<<17;Zc M=Wq Xt;K3.W4,{});V7.W4,{})Yz e=0;e<M;e++Qz=Wq Xt-1,v=Wq Xt-1;K3[u].K0;Vz.Zm u);}lo.U7(N);hi.U7(N);Uf){lo[i]=Wq Xt-1;hi[i]=Wq Xt-1;}U=Bk+100.0*(Hn);Xl=V2/B7)B;propagateWindows();Uf)data0[i]={Zc(O Lz,Tw}Vj maxRowS Q2 Uj<N;a++Qi m Q2 Hw<N;b++)m=Xi m,sv(Qr);maxRowS+=m;}Tb=Xi V2,Bk+0.7*maxRowS);toll=.15;slotPrices();K8(V2/Tb);U1;Zg<pair<string,Z7>>>Q6;Z7>edf=Ky[](Zc,W8 Vs(v);}Lo edf.Xe||!X4(edf)){V5 none(N,0);edf.clear();edfFrom(none,0,&edf);}Q6.Zm{"edf",edf}Lo N>1)Q6.Zm{"sidney",Q5(sidneyOrder(Y1 TL*0.14,Zo+0.55)))}Lo N>1)Q6.Zm{"nn",Ky[](Zc X0,W8 X0<0?1e-9*Vs(v):wEdge(X0,v);})})Vj Qt=0;if(N>1&&N<=600)Q6.Zm{"cc",Q5(cycleCoverPath(Qt))}Lo N>10)jointSeeds(Q6,Vb,TL*0.13);Zp Qa;Yt have=Zs Za bestSeedF=-Z8;ll Wi=numeric_limits<ll>::Xi)Zi Z4&[name,p]:Q6 Y6!X4(p))Zf ll c=V1 Vj f=scoreF(p);Yt better=!have||(c<=B&&(Wi>B||f>bestSeedF))||(c>B&&Wi>B&&c<Wi)Zr better){Qa.W2 p);have=Hj bestSeedF=f;Wi=c;}Ve!have Y6!X4(edf))Zd 1;Qa.W2 edf);}Yw(Qa);Yt exact=N<=10&&smallSearch(Qa,TL*0.8)Zr N>=2&&!exact){exactBudget(Qa)Zr N<=15)exactBitmaskDP(Bd 0.30,Zo+0.6));Y2 exactWindowDP(Bd 0.25,Zo+0.45)Lo Qa.Xa>B){Hi(Qa,Vb,7,1,1e10,TL*0.2)Yz Jp=0;Jp<8&&Qa.Xa>B&&Zo<TL*0.18;++Jp)mergeChains(Qa,Vb,0,N,1e6)Yz restart=0;Qa.Xa>B&&Zo<TL*0.96;++restart){Zp Tp=Qa;if(restart%3==1){Zh Z4&p=Q6[Zu(Q6 Yi)].Xv;if(X4(p))Tp.W2 p);}budgetPhase(Tp,Vb,Y1 TL*0.96,Zo+TL*0.065)Lo Tp.Xa<Qa.Xa)Qa=Lt(Tp)Zr Qa.Xa>B)Hi(Qa,Vb,7,1+Zu(5),1e10,TL*0.96);}}Yw(Qa);{Zc mobility=0;U5)mobility+=hi[i]-lo[i]Vj cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;anneal(Qa,Vb,TL*(N<50?.962:cutoff),.7);Qa=Ue?Qa:Km;if(N>=50&&!Ue Qi tm=Zo Zr Hp)net.solve(Bd.945,tm+TL*0.05));buildNetEdges()Vj preBF=U9;Ze Band w;w.apply(Qa,Vb,TL*.98)Zr Hp&&U9>preBF+Wk&&Zo<TL*.990){Qa=Km;net.solve(Bd.992,Zo+TL*0.015),Tq,Hp-960));}}}Zp s=Ue?Qa:Km;polish(s,TL*0.994)Zr!Ue&&Zo<TL){s=Km;polish(s,TL);}}Q0&out=Ue?Qa.p:Km.p;string buf Qk){buf+=to_string(out[Bm?Hn-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;}
