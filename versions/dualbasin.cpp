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
#define Zn elapsed()
#define Zo WindowPenalty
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
#define Y8 ;Zc
#define Y9 sizeof(Zc)
#define Xa BEST.p.empty()
#define Xb cost
#define Xc empty()
#define Xd weight
#define Xe distance
#define Xf right
#define Xg break;
#define Xh Ya a=m.a,b=m.b,c
#define Xi max(
#define Xj recent
#define Xk impossible
#define Xl 524287)
#define Xm INV_B
#define Xn __builtin_ctzll
#define Xo value
#define Xp diff
#define Xq fraction
#define Xr mainPass
#define Xs Zb j=0;j
#define Xt __builtin_ctz
#define Xu readInt()
#define Xv )Zf Zc
#define Xw second
#define Xx m.type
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
#define Va rng
#define Vb total
#define Vc iters
#define Vd 131071)
#define Ve }if(
#define Vf scale
#define Vg Ze Za
#define Vh ;Za
#define Vi Ze Zc
#define Vj else
#define Vk delta
#define Vl netEdgeTotal
#define Vm hi[v]
#define Vn [&](Zc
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
#define Vy Va.Y3()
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
#define Uc x=Z4[a],y=Z4
#define Ud m.a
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
#define Wq V9=a;k<b;k++
#define Wr cur
#define Ws deltaBlock(s,m)
#define Wt Vv+O[v]*POUT[v]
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
#define W5 Zo::Xe
#define W6 k+1]
#define W7 s,m)
#define W8 Zc v){Zd
#define W9 Xb+=m.dC;s.Gi+=m.Uo)
#define Qa rebuild
#define Qb prevDepth
#define Qc costPrice
#define Qd incumbent
#define Qe candidate
#define Qf 1ULL<<
#define Qg .jobs
#define Qh ){Za
#define Qi Va.uni()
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
#define Q2 cutoff=Xi 0.,ans.Wl-noise)-center
#define Q3 solveLinear(V3,Zy)Zr p.Xc)Xg ll c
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
#define Jm solveLinear=[&](Za V3,Za Zy)->Z7
#define Jn >>19)
#define Jo alternatives(s);U0;initQ(Zt);Ux
#define Jp pass
#define Jq BEST
#define Jr edgeScale
#define Js coin
#define Jt span
#define Ju available
#define Jv mustFresh
#define Jw nxtL
#define Jx Ya v
#define Jy Z4.data()
#define Jz s,Va,m
#define J0 Zn>=Zz)Zd
#define J1 refreshValues(s);refreshBad(s)
#define J2 v=0;Y6'9')v=v*10
#define J3 x=Z4[p1],y=Z4[p2
#define J4 Yf Xh=m.j,d=Ub+1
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
#define Km Mask
#define Kn m.dC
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
#define K0 Zk,Zo&w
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
#define Hm back()
#define Hn N-1
#define Ho template<class
#define Hp net.n
#define Hq Xr&&Zt
#define Hr Qt.Vb
#define Hs N;++k
#define Ht crossed[u]
#define Hu bitOf[k]
#define Hv pair<Zc,Zc
#define Hw b=0;b
#define Hx temp+(b-a)
#define Hy Ya p1=Ud,p2=Ub
#define Hz Ug m Zr!propose(Jz)Uh d=Uj
#define H0 Za)Gi*0.001;E=(Za)Ei*0.001
#define H1 ;Jg=Jf n1 Vr+(n2 Vr+(n3 Vr
#define H2 Jg+=Jf t Vr+(z Vr)-Jf l Vr
#define H3 Wm>=0?Wm:coins[Vy&4095]/U9
#define H4 )if(
#define H5 (branch?Xw:Z1)
#define H6 Zh Yf Xh=Ub,lenA=b-a,lenB
#define H7 seen
#define H8 ==0
#define H9 >>16
#define La ){Z3
#define Lb s.Xb
#define Lc ]Zr v<0)Yb
#define Ld Yt,RNG&r,Ug&m
#define Le ;Zj e=Zl[x][y]
#define Lf Un Zr c>B)K2>V2)Zy=Xi V2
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
#define Lu refresh(s
#define Lv Z4.Yk
#define Lw Zy,Zx
#define Lx tableQ[u]
#define Ly [i])
#define Lz Zc(PIN Ly,X5(lo Ly,X5(hi Ly
#define L1 i][j]
#define L2 Vn i,Zc j
#define L3 -Jf o1 Vr+(o2 Vr+(o3 Vr
#define L4 Zr t>Zz)Xg Za Ul=(t-Xy)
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
#define Tt ;}Vj
#define Tu Ub+1
#define Tv tax[Wi
#define Tw Jh-Ud,y=Tu-Jh,t Yj Zr x
#define Tx .002*rv
#define Ty minv[j]
#define Tz )Zf if(
#define T1 invQ[v]
#define T2 Ud=a;Jh
#define T3 Ur[1]Qg
#define T4 w[Zq)a*n+nxt
#define T5 Ya L5[j]+sh));mx=Xi mx
#define T6 V4 W1=1<<N;Zg<ll>Lg(W1
#define T7 rev
#define T8 bid
#define T9 gap
#define Ba -Yn
#define Bb i+1
#define Bc &&Zn<Zz
#define Bd (1<<v)
#define Be Wr,Yy TL*
Yq RNG{Zv s;explicit RNG(Zv x):s(x?x:88172645463325252ULL){}Zv Y3(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Za uni(){Zd(Y3()>>11)*(V2/9007199254740992.0)Wv Z2(Zc n){Zd Wp(((Y3()W3*(Zv)Ky n)W3;}};Ze Zh char*envs(Zh char*k,Zh char*d){Zh char*v=getenv(k);Zd v?v:d;}Ze V5 IN;Ze Zw IP=0;Yc readAll(){IN.U6(1<<22);Zw Wu=0 Zi;;Y4 Wu==IN Yi)IN.U6(IN Yi*2);Zw r=fread(IN.data()+Wu,1,IN Yi-Wu,stdin)Zr r==0)Xg Wu+=r;}IN.U6(Wu);IN.Zm 0);}Yc skipWs(){Y7 IN[IP]&&(U2' '||U2'\n'||U2'\r'||U2'\t'||U2'\v'||U2'\f'))IP++;}Ze ll Xu{skipWs();ll J2+Uk;Zd v;}Ze Zj readMilli(){skipWs();Zj J2+Ky Uk;v*=1000;if(U2'.'){IP++;Zj Vf=100;Y6'9'){v+=Vf*Ky Uk;Vf/=10;}}Zd v;}Vg readReal(){skipWs()Vh J2+Uk Zr U2'.'){IP++Vh f=0.1;Y6'9'){v+=Uk*f;f*=0.1;}}Zd v;}Vi N;Ze ll L0,B;Ze Ls>Qv;Ze Zg<ll>O,L6,POUT;Ze Zg<Zj>SR;Ze Zg<Z7>>K3,V7;Kc>lo,hi;Vg Qsum,U;Z6 Zj sr Ks?0u:SR[Zq)a*N+b];}Lp sv Ks?0.0:(Za)(SR[Zq)a*N+b]&0x1FFFFu)*0.001;}Lp rv Ks?0.0:(Za)(SR[Zq)a*N+b]Vr*0.001;}Lp logq(Za G){Zd U==0?0.0:log(Xi Qsum+G,Wj));}Vg Xm=V2;Lp dlogqFast(Za G,Za invQG,Za dG Y4 U==0)Zd 0.0;if(invQG>V2||Qsum+G+dG<V2)Zd Tr+dG)-Tr)Vh x=dG*invQG;if(x>=0.05||x<=-0.05)Zd Tr+dG)-Tr);Zd x*(V2-x*(0.5-x*(V2/3.0-x*0.25)));}Lp fastAccept(Za z Qh zc=z>-20.0?z:-20.0;zc=zc<0.0?zc:0.0;int32_t U7=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Qr(&r,&U7,sizeof r)Vh v=z>-20.0?(Za)r:0.0;Zd z>=0.0?V2:v;}Kd mirrored;Ze ll anchorCost;Ze ll fullCost(Qz&p){ll Lg=0,c=anchorCost;Zb a:p){c+=L6[a]*Lg;Lg+=O[a];}Zd c;}Yc fullGEi(Qz&p,ll&Gi,ll&Ei){Gi=Ei=0;Ym+1<N;k++){Zj v=SR[Zq)Ko*N+p[W6];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Yc fullGE(Qz&p,Za&G,Za&E){ll Gi,Ei;fullGEi(p,Gi,Ei);G=(H0;}Vg scoreF(Qz&p Qh G,E;fullGE(p,G,E);Zd Tr)-(Za)V1/(Za)B-0.002*E;}Kd X3(Qz&p Y4(Zc)p Yi!=N)Yb Z7>Ww(N,-1)Qj Y4 Ko<0||Ko>=N||Ww[Ko]!=-1)Yb Ww[Ko]=k;}Yd{if(Ww[u]<Kg||Ww[u]>Qo)Yb Zb U3)if(Ww[u]>=Ww[v])Yb}Yp}Yq Data{Zc o,p;X5 e,l;};Ze Data data0 Yj;Kc>topo;Vi Lh=0;Ze Zg<Zv>L7,L8;Wo isAnc Y2{Zd(L7[Zq)a*Lh+(b>>6)]>>(b&63))&1ULL;}Wo hasInter Y2{Zh Zv*da=&L8[Zq)a*Lh],*ab=&L7[Zq)b*Lh]Yx w=0;w<Lh;++w)if(da[w]&ab[w])Yp Yb}Wo canBeAdj Y2{Zd a!=b&&!isAnc(Qq&&Xi lo[a]+1,lo[b])<=Yy hi[a]+1,hi[b])&&!hasInter(Qq;}Yc propagateWindows(){Z7>Li(N,0);Yd Zb U3)Li[v]++;topo.clear();Z7>st;Yd if(!Li[u])st.Zm u);Y7!st.Xc Qy=st.Hm;st.pop_back();topo.Zm u)Yx U3 H4--Li[v]H8)st.Kz Wv W=(N+63)/64;Lh=W;Zg<Zv>desc(Zq)N*W,0),anc(Zq)N*W,0)Yx i=Hn;i>=0;i--Qy=topo[i]Yx U3){desc[Zq)u*W+v/64]|=Qf(v%64)Yx w=0;w<W;w++)desc[Zq)u*W+w]|=desc[Zq)v*W+w];}}Ue Jx=topo[i]Yx u:Vz){anc[Zq)v*W+u/64]|=Qf(u%64)Yx w=0;w<W;w++)anc[Zq)v*W+w]|=anc[Zq)u*W+w];}}L7=anc;L8=desc;Z3 members=[&](Zh Zg<Zv>&bs,Zc u){Z7>out;Zb w=0;w<W;w++){Zv x=bs[Zq)u*W+w];Y7 x Ya b=Xn(x);out.Zm w*64+b);x&=x-1;}}Zd out;}Yx round=0;round<4;round++){Ys Kt=Zs Zb i=Hn;i>=0;i--Qy=topo[i];Z7>d=members(desc,u)Zr d.Xc)Zf Z7>hs;Zb v:d)hs.Zm Vm);sort(hs.Yk,hs.Qp)Y8 Z1=Qo Zi Zw k=0;k<hs Yi;k++)Z1=Yy Z1,hs[k]-Wp(k+1)Lo Z1<Qo){Qo=Z1;Kt=Hj}}Ue Jx=topo[i];Z7>a=members(anc,v)Zr a.Xc)Zf Z7>ls;Zb u:a)ls.Zm Kg);sort(ls.rbegin(),ls.rend())Y8 Z1=Vu Zi Zw k=0;k<ls Yi;k++)Z1=Xi Z1,ls[k]+Wp(k+1)Lo Z1>Vu){Vu=Z1;Kt=Hj}Ve!Kt)Xg}}Kd edfFrom(Zh V5&L9,Zc Xy,Z7>*out=nullptr){Z7>Li(N,0);Yd if(!L9[u])Zb U3)Li[v]++;Zg<Z7>>bucket(N+1);priority_queue<Hv>,Zg<Hv>>,greater<Hv>>>ready;Z3 release=Vn v,Zc k Y4 Vu<=k)ready.push({Vm,v});Vj bucket[Vu].Kz;};Yd if(!L9[u]&&Li[u]H8)release(u,Xy)Yx k=Xy;k<N;k++){Zb v:bucket[k])ready.push({Vm,v});bucket[k].clear(Lo ready.Xc)Yb Z3[h,v]=ready.top();ready.pop
(Lo h<k)Yb if(out)out->Kz Yx w:K3[v]H4--Li[w]H8)release(w,k+1);}Yp}Ho Priority,class OnPick>Kc>Ta(Priority priority,OnPick onPick){Z7>incoming(N),due(N),Wk;V5 L9(N)Jj){incoming[v]=Vz Yi;++due[Vm];}Ym<Hs Ya Y0=0,cut=k Zi;cut<N;++cut){Y0+=due[cut]Zr Y0>=cut-k+1)Xg}Zc Z1=-1,X0=k?Wk.Hm:-1;Za Xo=-Z8 Jj Y4 L9[v]||incoming[v]||Vu>k||Vm>cut||Vm<k Uh x=priority(X0,v)Zr x>Xo){Z1=v;Xo=x;}Ve Z1<0)Zd{};Wk.Zm Z1);L9[Z1]=1;--due[hi[Z1]]Yx v:K3[Z1])--incoming[v];onPick(Z1);}Zd Wk;}Kc>Kx Zh function<Za(Zc,Zc)>&priority){Zd Ta(priority,[]Wp{});}Kc>Q4(Qz&desired){Z7>Qk(N)Qj)Qk[desired[k]]=k;Zd Kx Vn,W8-(Za)Qk[v];});}Vg Tb=V2;Lp wEdge Y2{Zd sv(Qq-0.002*Tb*rv(Qq;}Vg Vs(W8 Kp==0?1e18:(Za)Vv/(Za)Kp;}Yq Dinic{Yq E{Zc to;Za cap;Zc T7;};Zg<Zg<E>>g;Z7>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Yr add(Zc a,Zc b,Za c){g[a].Zm{b,c,Wp g[b]Yi});g[b].Zm{a,0,Wp g[a]Yi-1});}Ys bfs(Zc s,Zc t){fill(lvl.Yk,lvl.Qp,-1);lvl[s]=0;Z7>q{s}Ki<q Yi;i++)for(Z3&e:g[q[i]]H4 e.cap>Wj&&lvl[e.to]<0){lvl[e.to]=lvl[q[i]]+1;q.Zm e.to);}Zd lvl[t]>=0;}Za dfs(Zc v,Zc t,Za f Y4 v==t)Zd f;Zb&i=it[v];i<Wp g[v]Yi;i++){E&e=g[v][i]Zr e.cap>Wj&&lvl[e.to]==lvl[v]+1 Qh d=dfs(e.to,t,Yy f,e.cap)Lo d>Wj){e.cap-=d;g[e.to][e.T7].cap+=d;Zd d;}}}Zd 0;}Za K4(Zc s,Zc t Qh f=0;Y7 bfs(s,t)){fill(it.Yk,it.Qp,0);Y7 Za d=dfs(s,t,1e300))f+=d;}Zd f;}V5 sourceSide(Zc s){V5 H7(g Yi,0);Z7>q{s};H7[s]=1 Ki<q Yi;i++)for(Z3&e:g[q[i]]H4 e.cap>Wj&&!H7[e.to]){H7[e.to]=1;q.Zm e.to);}Zd H7;}};Kc>smithWithin(Zh V5&inSet){Z7>X1(N,0)Yx Z5 v++H4 inSet[v])Zb u:Vz)if(inSet[u])X1[v]++;priority_queue<pair<Za,Zc>>pq;Vw v++H4 inSet[v]&&!X1[v])pq.push({Vs(v),-v});Z7>out;Y7!pq.Xc Jx=-pq.top().Xw;pq.pop();out.Kz Yx w:K3[v]H4 inSet[w]&&--X1[w]H8)pq.push({Vs(w),-w});}Zd out;}Kc>sidneyOrder(Hk){V5 rem(N,1)Y8 K5=N;Z7>out;Y7 K5>0 Bc){Z7>avail;U5){Ys ok=Hj Zb u:Vz)if(rem[u]){ok=Zs Xg}if(ok)avail.Kz Wv zero=-1;Zb v:avail)if(Kp==0){zero=v;Xg}if(zero>=0){out.Zm zero);rem[zero]=0;K5--;Zf}Zc J5=avail[0]Yx v:avail)if(Vs(v)>Vs(J5))J5=v;V5 A(N,0);A[J5]=1;Za K6=Vs(J5),Vf=1;U5)Vf+=Vv+K6*Kp Yx iter=0;iter<40;iter++Ya s=N,t=N+1;Dinic d(N+2)Vh Ww=0;U5 Qh w=Vv-K6*Kp Zr w>0){d.add(s,v,w);Ww+=w;}Yz w<0)d.add(v,t,-w)Yx u:Vz)if(rem[u])d.add(v,u,1e300);}Za f=d.K4(s,t)Zr Ww-f<=1e-9*Vf)Xg V5 X4=d.sourceSide(s),C(N,0)Vh sp=0,so=0;Zc cnt=0;U5&&X4[v]){C[v]=1;sp+=Vv;so+=Kp;cnt++;Ve!cnt||so<=0)Xg Za nl=sp/so;if(nl<=K6*(1+Wj))Xg K6=nl;A=C;}Z7>part=smithWithin(A)Yx v:part){out.Kz;rem[v]=0;K5--;}Ve K5>0)Zb v:smithWithin(rem))out.Kz;Zd out;}Yc jointSeeds(Zg<pair<string,Z7>>>&Q5,X8,Hk){Zg<ll>extra(N*N),initial(N);Yo++u)Ke){ll inversion=Xi 0LL,Kp*L6[u]-O[u]*Vv);extra[u*N+v]=inversion;initial[v]+=inversion;}X9 prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zi Za Zy:prices Y4 Zn>Zz)Xg Z3 loss=initial;Z3 Xo=Vn X0,W8 wEdge(X0,v)/Tb-Zy*Za(loss[v])/B+0.04*Qi/N;};Z3 picked=Vn u){Ke)loss[v]-=extra[u*N+v];};Z3 Wk=Ta(Xo,picked)Zr X3(Wk))Q5.Zm{"joint",Lt(Wk)});}}Kc>assignment(Zh Ls>&w,Zc n,Za sign){X9 INF=Z8;Ls>u(n+1,0),v(n+1,0),minv(n+1);Z7>p(n+1,0),way(n+1,0);V5 used(n+1)Yx i=1;i<=n;i++){p[0]=i;Zc j0=0;fill(minv.Yk,minv.Qp,INF);fill(used.Yk,used.Qp,0);do{used[j0]=1;Zc i0=p[j0],j1=Ts Vk=INF;X9*Ql=&w[Zq)(i0-1)*n]Yx j=1;j<=n;j++H4!used[j]Qh Wr=sign*Ql[j-1]-u[i0]-v[j]Zr Wr<Ty){Ty=Wr;way[j]=j0;Ve Ty<Vk){Vk=Ty;j1=j;}}Xs<=n;j++H4 used[j]){u[p[j]]+=Vk;v[j]-=Vk Tt Ty-=Vk;j0=j1;}Y7 p[j0]!=0);do{Zc j1=way[j0];p[j0]=p[j1];j0=j1;}Y7 j0);}Zd p;}Kc>cycleCoverPath(Za&Qs Ya n=N+1;X9 FORBID=-1e7;Ls>w(Zq
)n*n,FORBID)Uf a++)Zb Hw<N;b++Y4!canBeAdj(Qq)Zf w[Zq)a*n+b]=wEdge(Qq;}Vw v++Y4 Vu==0)w[Zq)N*n+v]=0;if(Vm==Hn)w[Zq)v*n+N]=0;}Z3 p=assignment(w,n,-1);Z7>nxt(n)Yx j=1;j<=n;j++)nxt[p[j]-1]=j-1;Qs Q1 Ui<n;a++)Qs+=T4[a]];Z7>cyc(n,-1);Z3 label=[&](){fill(cyc.Yk,cyc.Qp,-1)Y8 c Q1 s=0;s<n;s++H4 cyc[s]<0 Ya x=s;Y7 cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;}Zd c;}Y8 ncyc=label();Y7 ncyc>1 Qh Z1=-Z8;Zc ba=-1,bb=-1;Zb Ui<n;a++Qh wa=T4[a]]Yx b=a+1;b<n;b++H4 cyc[a]!=cyc[b]Qh g=T4[b]]+w[Zq)b*n+nxt[a]]-wa-w[Zq)b*n+nxt[b]]Zr g>Z1){Z1=g;ba=a;bb=b;}}}Qm(nxt[ba],nxt[bb]);ncyc=label();}Z7>path;Zb x=nxt[N];x!=N;x=nxt[x])path.Zm x);Zd path;}Yq Zp{Z7>p,Ww;Zg<ll>PO,PP;ll Xb=0,Gi=0,Ei=Ts G=0,E=0,invQG=V2;Yr syncGE(){G=(H0;invQG=(Qsum+G>=V2)?(V2/(Qsum+G)):2.0;}Yr W2 Qz&perm){p=perm;Ww.W4,0);PO.W4+1,0);PP.W4+1,0);Qa(0,Hn);Xb=V1;fullGEi(p,Gi,Ei);syncGE();}Yr Qa(Zc a,Zc c){V9=a;k<=c;k++){Ww[Ko]=k;PO[W6=PO[k]+O[Ko];PP[W6=PP[k]+L6[Ko];}}Za F()Kf Tr)-(Za)Xb*Xm-0.002*E Wv at(Zc k)Kf(k<0||k>=N)?-1:Ko;}};Yq Ug{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z6 Yr deltaBlock(Yt,Ug&m Xh=Ub;Zc pa=Uv(a-1),x1=Z4[a],xb=Z4[b-1],y1=Z4[b],yc=Z4[c],nc=Uv(c+1);Zj o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Kj+(n2&M)+(n3&M))-Jf o1&M)+(o2&M)+(o3&M))H1)L3);ll OA=Ut,PA=Uy,OB=Yn[c+1]Ba[b],PB=Yu[c+1]-Yu[b];Kn=OB*PA-OA*PB;}Wo precedenceBlock(H6=c-b+1;if(lenA<=lenB){Wq)Zb y:K3[X2]Ya q=Yg[y]Zr q>=b&&q<=c)Yb}}Vj{V9=b;k<=c;k++)Zb x:V7[X2]Ya q=Yg[x]Zr q>=a&&q<b)Yb}}Yp}Wo feasibleBlock(H6=c-b+1;Wq)if(k+lenB>hi[X2])Yb V9=b;k<=c;k++H4 k-lenA<lo[X2])Yb Zd Y1,m);}Z6 Yr applyBlock(Yf Ya*p=Jy+Ud,x=Tw<y){Qr(t,p,Y9*x)Q0,p+x,Y9*y);Qr(p+y,t,Y9*x)Tt{Qr(t,p+x,Y9*y)Q0+y,p,Y9*x);Qr(p,t,Y9*y);}s.Qa(Ud,Ub);}Z6 Yr deltaSwap(Yt,Ug&m Hy;Zc J3],a=Uv(p1-1),b=Z4[p1+1],c=Z4[p2-1],d=Uv(p2+1);Zj o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Kj+(n2&M)+(n3&M)+(n4&M))-Jf o1&M)+(o2&M)+(o3&M)+(o4&M))H1+(n4 Vr)L3+(o4 Vr);ll OM=Yn[p2]Ba[p1+1],PM=Yu[p2]-Yu[p1+1];Kn=(O[y]-O[x])*PM+O[y]*L6[x]+OM*L6[x]-O[x]*L6[y]-OM*L6[y];}Wo K7(Zh Yf Hy,J3]Yx z:K3[x]Ya q=Yg[z]Zr q>p1&&q<=p2)Yb}Zb z:V7[y]Ya q=Yg[z]Zr q>=p1&&q<p2)Yb}Yp}Wo Tc(Zh Yf Hy,J3]Zr hi[x]<p2||lo[y]>p1)Yb Zd K7(W7;}Z6 Yr applySwap(Yf){Qm(Z4[Ud],Z4[Ub]);s.Qa(Ud,Ub);}Z6 Zc pickDist(X8 Y4 N<=1)Zd 1;Zv r=Vy;Zj hi32=Ky(r W3,lo32=Ky r;Zc lim=(lo32<3435973837u)?Yy Hn,12):(Hn);Zd 1+Wp(((Zv)hi32*Ky lim)W3;}Ze Zg<Z7>>X6;Kc>PREF,J6;Vg res Yj,T8 Yj,Xd Yj Yj,Q6,bPrice,Td;Vi Wx;Vg tax Yj Yj,toll;Ze ll prof Yj Yj;Vi lowP Yj,highP Yj;Yc slotPrices(){Ye Ya l=0,n=0;ll a Yj Yx Z5 v++H4 u!=v Y4 isAnc(Jk||Vm<=Kg)++l;Yz!isAnc(v,u)&&Vu<Qo)a[n++]=Kp*L6[u]-O[u]*Vv;}sort(a,a+n);ll*p=prof[u];p[l]=0;Ym<n;++k)p[l+W6=p[l+k]+a[k]Y8 x=lowP[u]=Xi l,Kg),y=highP[u]=Yy l+n,Qo);ll base=*min_element(p+x,p+y+1)Yx k=x;k<=y;k++)Ko-=base;}Yd Vw v++Ya l=Xi lowP[u],lowP[v]-1),r=Yy highP[u],highP[v]-1)Zr l>r){Tv=1e5;Zf}Z3 f=Vn k){Zd prof[u][k]+prof[v][W6;};Y7 l<r Ya m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Vj r=m;}Tv=Xm*f(l);}}Yc K8(Za t){Q6=.72;bPrice=.55;Td=.48;Wx=4;Yo++u)Ke)Xd[Wi=canBeAdj(Jk?sv(Jk*t-Tx(Jk-toll*Tv:-1e9;Zb Jp=0;Jp<Wx;++Jp){U4 Qh Z1=-1e6,Xw=Z1;Xs<N;++j Qh q=Jp%2?Xd[j][i]-res[j]:Xd[L1-T8[j]Zr q>Z1)Xw=Z1,Z1=q;Yz q>Xw)Xw=q;Ve Xw<-10)Xw=Z1<-10?0:Z1;Za&x=Jp%2?T8[i]:res[i];x=.55*x+.45*(bPrice*Xw+(1-bPrice)*Z1);}}}Yc alternatives(Yt){Zb Jp=0;Jp<2;++Jp){U4 Qh Z1=-1e6;Xs<N;++j Y4 Yg[Jp%2?i:j]==1+Yg[Jp%2?j:i]Uh q=Jp%2?Xd[j][i]-res[j]:Xd[L1-T8[j];Z1=Xi q,Z1);Ve Z1
<-10 Uh&x=Jp%2?T8[i]:res[i];x=(x+Z1)*.5;}}}Yc U0{X6.W4,{})Uf++a La&Ql=X6[a]Yx Hw<N;++b)if(canBeAdj(Qq)Ql.Zm b)Y8 Y0=Yy 24,Zc(Ql Yi));partial_sort(Ql.Yk,Ql.Yk+Y0,Ql.Qp,Vn x,Zc y){Zd Xd[a][x]-Q6*T8[x]>Xd[a][y]-Q6*T8[y];});Ql.U6(Y0);}PREF.assign(Zq)N*24,0);J6.W4,0)Uf++a){J6[a]=Wp X6[a]Yi;copy(X6[a].Yk,X6[a].Qp,PREF.Yk+Zq)a*24);}}Yq LinkHistory{Zc Y3 Yj[16]Y8 Y0=0,slot=0;Yr save(Yt){U4)Y3[Uw]][slot]=Uv(Bb);slot=(slot+1)&15;Y0=Yy Y0+1,16);}};Ze LinkHistory Xj;Vi V8 Yj,Up Yj;Vi trust Yj,active Yj,na;Vi rare,activeP;Vg conf,Q7;Yc updateCoalitions(Yt,X8 Y4 N<4)Zd;Vg ev Yj,tmp Yj;Z9+1<N;++i Ya a=Uw],b=Uw+1];ev[i]=sv(Qq*Yh V6(Qq Y8 freq=0;Xs<Ji;j++)freq+=Xj.Y3[a][j]==b;trust[a]=freq;ev[i]+=conf*(Kl+40*Yh)*freq/16.;tmp[i]=ev[i];}na=0;trust[Z4.Hm]=0;Xs<N;j++H4 trust[j]<rare)active[na++]=j;Zc qidx=((Hn)*58)/100;J7(tmp,tmp+qidx,tmp+(Hn))Vh thr=tmp[qidx]Y8 Xy=0;U4 Y4 Bb==N||ev[i]<thr||i-Xy+1>=16||!Zu(16)){V9=Xy;k<=i;++k){V8[X2]=i-k+1;Up[X2]=k-Xy+1;}Xy=Bb;}}}Vi BADA Yj,Wy=0;Vg BESTV Yj;Yc refreshBad(Yt){Ze pair<Za,Zc>Wl Yj;Zc n=0;Ym+1<Hs Ya a=X2,b=Z4[W6 Vh v=sv(Qq*Yh V6(Qq;Wl[n++]={v-Xi v,BESTV[a])-Td*T8[b],a};}Wy=Xi 1,Yy n,N/10));J7(Wl,Wl+Wy-1,Wl+n);Z9<Wy;++i)BADA[i]=Wl[i].Xw;}Kd propose(Yt,X8,Ug&m,Z0 Zt=0){Zv r0=Vy;Zj b0=Ky(r0 W3,b1=Ky r0;if(N>=5&&b0<(Zt?3650722201u:2018634629u)Ya x=Wp(((Zv)b1*Ky N)W3,y;{V4 xb=Yg[BADA[((b1 H9)*Ky Wy)H9]],msk=-Wp((Wy!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}V4 px=Z4[x];Zh Zj cs=Yy Zt?Zt:24u,Ky J6[px]);Zv r1=Vy Y8 prefDir=0;if(Zt&&Ji>=4&&(r1 W3<1073741824u Jx=Xj.Y3[px][Zu(Ji)Lc y=Vx;}Yz!cs||Ky(r1 W3<687194767u)y=Wp(((Zv)Ky r1*Ky N)W3;Vj{Zj k1=1u+Ky(((Zv)Ky r1*cs)W3 Y8 entry=PREF[Zq)px*24+Zu(Wp k1)];y=Yg[entry&0xFFFF];prefDir=entry H9;Ve Kr Zv r2=Vy Y8 glim=(Zt||Ky(r2 W3<2576980378u)?Yy 6,N):N;Zc T9=1+Wp(((Zv)Ky r2*Ky glim)W3;Zh Ys lt=x<y;Ys sd=(r2&1ULL)!=0;if(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zr Zt&&((r2>>42)&7ULL)<3ULL Ya clen=sd?V8[Z4[y]]:Up[px];T9=clen Wv a1=sd?x+1:Tq,x-T9+1),b1p=sd?y:x+1,c1=sd?Yy Hn,y+T9-1):y-1;Zc b2=sd?Yy x,y+T9):Xi y+1,x-T9+1);Xx=0;Ud=lt?a1:y;Jh=lt?b1p:b2;Ub=lt?c1:x;Ws;Yp}if(N>=3&&b1<1073741824u Ya p1=Zu(N),d=1+pickDist(Va),p2=p1+d;if(p2>=N)Yb Xx=1;Ud=p1;Ub=p2;Jh=-1;deltaSwap(W7;Yp}Zj rl=Ky(Vy W3 Y8 Wu=1+(rl>=2362232013u)+(rl>=3435973837u)Zr rl>=3951369912u)Wu=4+Zu(5)Y8 d=pickDist(Va),i=Zu(N);Zh Ys fw=(Vy&1ULL)!=0;Xx=0;Ud=fw?i:i-d;Jh=fw?i+Wu:i;Ub=fw?i+Wu+d-1:i+Wu-1;if(Ud<0||Jh<=Ud||Ub<Jh||Ub>=N)Yb Ws;Yp}Wo four(Yt,X8,Ug&m,Zc Yw,Zc bias){Zv r=Vy Y8 x=Zu(N),y Zr(r&7)<2&&Wy)x=Yg[BADA[Zu(Wy)]]Y8 u=Z4[x]Zr(r&24)&&J6[u])y=Yg[PREF[24*u+Zu(1+Zu(Yy 12,J6[u])))]Vo];Yz(r&32)&&Ji>=4 Jx=K1 Zu(Ji)Lc y=Vx Tt y=Zu(N)Zr Kr Zc a=Yy x+1,y),c=Xi x+1,y)Y8 p=1+Zu(Yw),q=1+Zu(Yw)Zr(r&192)H8)p=V8[Z4[y]],q=Up[u]Zr((r>>12)&15)<(Z0)bias)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q Tt b=a+p,d=c+q;if(a<0||b>=c||d>N)Yb Xx=2;T2=b;Ub=d-1;m.j=c;Z3 cross=L2 Ya x=Uv(i-1),y=Uv(j-1),v=Uv(i),w=Uv(j);Zj l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);Je+=Jf t&Vd+(z&Vd)-Jf l&Vd+(h&Vd);H2+(h Vr);};cross(a,c);cross(b,d);Kn=(Yn[d]Ba[b])*(Yu[c]-Yu[a])-(Yu[d]-Yu[b])*(Yn[c]Ba[a]);Yp}Wo fourPrec(Zh J4;Wq)Zb v:K3[X2]H4 Vx>=b&&Vx<d)Yb V9=c;k<d;k++)Zb v:V7[X2]H4 Vx>=b&&Vx<c)Yb Yp}Wo fourFeas(Zh J4;Wq)if(k+d-b>hi[X2])Yb V9=c;k<d;k++H4 k+a-c<lo[X2])Lq step=d-c-(b-a)Zr step)V9=b;k<c;k++H4 k+step<lo[X2]||k+step>hi[X2])Yb Zd fourPrec(W7;}Yc fourApply(J4;Zc temp Yj;Z3 p=Jy;copy(p+a,p+b,temp);copy(p+c,p+d,Hx)Q0+a+(d-c),p+b,(c-b)*Y9);copy(temp,Hx,p+d-(b-a));
copy(Hx,Hx+(d-c),p+a);s.Qa(a,d-1);}Wo Q8(Zh Yf){Zd Xx==2?fourFeas(W7:Xx==0?feasibleBlock(W7:Tc(W7;}Z6 Yr applyMove(Yf Y4 Xx==2)fourApply(W7;Yz Xx==0)applyBlock(W7;Vj applySwap(W7;s.W9;}Lp deltaF(Zh Yf,Zc phase,Za Zy=V2 Y4 phase==0)Zd-(Za)Kn*Xm;X9 v=dlogqFast(s.G,Yh,(Za)Je*0.001)-Zy*(Za)Kn*Xm-(Za)Jg*2e-6;Zd(Lb+Kn>B&&Kn>0)?-Z8:v;}Vg estimateT0(Yt,X8,Zc phase Qh sum=0;Zc cnt Q1 it=0;it<4000&&cnt<600;it++){Hz,phase)Zr d<0&&isfinite(d)){sum+=-d;cnt++;}}Zd cnt?(sum/cnt)/0.9:1e-6;}Ze Zp Jq;Vg U8=-Z8;Yc Yv(Yt Y4 Lb>B)Zd;Za f=s.F(Lo f>U8){U8=f;Jq=s;}}Yc budgetPhase(Zk,X8,Hk){Zp cheapest=s;Za T0=estimateT0(s,Va,0),T=T0,U9=V2/T,Xy=Zn Zi long it=0;Lb>B;it++Y4(it&255)H8 Qh t=Zn L4/Xi 1e-9,Zz-Xy);T=T0*pow(1e-4,Ul);U9=V2/T;}Hz,0)Zr d<0&&Qi>=fastAccept(d*U9)Tz!Q8(W7)Zf Vp Zr Lb<cheapest.Xb)cheapest=s;}s=Lt(cheapest);}Yq Zo{Ze Ua X7=1000000;Ys Wa=Zs Zc Vb=0,Y5 Yj={},D Yj,Wb Yj;alignas(32)X5 LOK[528],HIK[528],Xd[528];Yr adjust(Yt){Ym<Hs Ya&w=Wb[X2];w=Um w+(D[k]?2:-1),4,20);}W2 s);Ym<Hs)Y5[W6=Y5[k]+D[k];Vb=Y5[N];}Vi Xe(Zc v,Zc k){Zd Xi{0,Vu-k,k-Vm});}Yr refresh(Yt,Zc k Jx=X2;LOK[k]=Vu-k;HIK[k]=k-Vm;Xd[k]=Wb[v];D[k]=Xd[k]*Xe(v,k);}Yr W2 Yt){Ym<Hs)Lu,k)Wv Vt(Zh Ug&m)Kf Vb?Y5[Tu]-Y5[Ud]:0;}Ho Reject>Ys run(Zc Q9,Zc to,Zc sh,Zc&Xp,Reject&Wc)Zh{Zb j0=Q9;j0<=to;j0+=16 Ya mx=0,sum=0;if(j0+15<=to){Zb j=j0;j<j0+16;j++T5,w);sum+=w*Xd[j];}}Vj{Zb j=j0;j<=to;j++T5,w);sum+=w*Xd[j];}Ve mx>8)Yb Xp+=sum;if(Wc(Xp))Yb}Yp}Ho Reject>Zc Vk(Zh Yf,Zc Te,Reject Wc)Zh{if(Wa)Zd 0;V4 a=Ud,b=Jh,c=Ub;if(Xx==2 Ya j=m.j,d=c+1,z=-Te Zr!run(a,b-1,d-b,z,Wc)||!run(j,c,a-j,z,Wc)||!run(b,j-1,d-j-b+a,z,Wc))Zd X7;Zd z;Ve Xx Ya Uc[c],u=Xe(x,c),v=Xe(y,a)Zr Xi Jk>8)Zd X7;Zd Xd[a]*u+Xd[c]*v-D[a]-D[c]Wv Xp=-Te;if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)Zd X7 Zr!run(a,b-1,c-b+1,Xp,Wc)||!run(b,c,a-b,Xp,Wc))Zd X7;Zd Xp;}Yr Tf(Zh Yf,Zc Xp Y4 Wa)Zd;V4 was=Vb;Vb+=Xp;V4 a=Ud,c=Ub;if(Xx==1){Lu,a);Lu,c)Tt V9=a;k<=c;++k)Lu,k)Zr Vb){V9=was?a:0;k<=(was?c:Hn);++k)Y5[W6=Y5[k]+D[k]Zr was&&Xp)V9=c+2;k<=N;k++)Y5[k]+=Xp;}}};Vg rent;Ze X9 blend=0.253,alive=1.29,valuePrice=1.16;Ze X9 drop=2.4;Yc rerank(Yt,Zc u Ya i=Kq,Y0=Ts r=1./(Uu)Vh Wl[24],Vf=0.002+100.0*Yh;Zc*Ql=PREF.data()+24*u;Zb v:X6[u]Ya j=Vx,p=Uv(j-1)Vh join=sv(Jk*Yh V6(Jk,lost=sv(p,v)*Yh V6(p,v)Y8 dv=W5(v,i+(i<j)),du=W5(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yn[j]Ba[Bb],pm=Yu[j]-Yu[Bb];dCv=Kp*pm-Vv*om;dCu=om*L6[u]-pm*O[u]Tt{ll om1=Yn[Bb]Ba[j+1],pm1=Yu[Bb]-Yu[j+1],om2=Yn[i]Ba[j],pm2=Yu[i]-Yu[j];dCv=om1*Vv-pm1*Kp;dCu=O[u]*pm2-L6[u]*om2;}Za penV=Vf*Yy 0.5,0.06*dv)+Um 0.65*Za(dCv)*Xm,-0.5*Vf,2.0*Vf)Vh penU=Vf*Yy 0.5,0.06*du)+Um 0.65*Za(dCu)*Xm,-0.5*Vf,2.0*Vf)Y8 entry=((penV<=penU?2:1)<<16)|v;Za forgone=p<0?0:lost-res[p]Vh Xo=join-rent*Tv-Td*forgone-(1-Td)*T8[v]*Q6-Yy penV,penU)-Vf*(0.25*abs(i-j)/N)Zr p>=0)Xo-=Q7*Vf*(trust[p]/16.0)Zr v==X6[u].Xz())Xo+=.35*Vf;Za z=join*r,reg=z-(T8[v]+res[u])*r,di=abs(Bb-j),fee=r*Tv Vh pu=dCu*(r*Xm),pv=dCv*(r*Xm)Vh Lj=Um Yy pu+.1*du,pv+.1*dv),-1.,3.)Vh Qt=.29*Yy 8.,.2*Yy du,dv))-.74*Yy 1.,.2*du)-.54*Yy 1.,.2*dv)Vh Lk=1.9*z+3.02*reg-1.16*Xi 0.,reg)-1.18*forgone*r-1.37*Yy 1.,fee);Lk+=Qt-.4*Yy 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X6[u].Xz());Lk-=alive*(p>=0?trust[p]/16.:0.);Lk-=valuePrice*(.39*Um pu,-1.,3.)+.25*Um pv,-1.,3.)-.24*Um Yy pu,pv),-1.,2.)+.71*Lj+.51*Um Lj,0.,2.));Xo=(1.-blend)*Xo*(r*4.9)+blend*Lk-drop*(Bb==j)Y8 k=Y0++;Y7 k&&Wl[k-1]<Xo){Wl[k]=Wl[k-1];Ql[k]=Ql[k-1];--k;}Wl[k]=Xo;Ql[k]=entry;}}Vg initialExtraPrice(Yt Qh sum=0.0;Ke)sum+=abs(Za
(Kp)*Yu[N]-Za(Vv)*Yn[N])*Xm;Zd Um 0.003*N/(sum+0.1),0.45,4.0);}Vi tableQ Yj[32],slotsQ[25][32];Ze Zj Zl Yj Yj;Yc fillQ(Zc u,Z0 sh Ya cs=Yy sh,(Z0)J6[u]);Z9<32;++i Ya h=slotsQ[cs][i];Lx[i]=cs?PREF[u*24+h]:u;}}Yc initQ(Z0 sh){Z9<=N;i++)Zl[i][N]=Zl[N][i]=0;V9=1;k<=24;++k Qh prob=0,g=0;Zc j Q1 i=1;i<=k;++i)g+=V2/i;Z9<k;++i){prob+=g/k;g-=V2/(Bb);Y7 j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Yo++u){fillQ(u,sh)Jj)Zl[Wi=(sr(Jk&Vd+((sr(Jk Vr<<19);}}Vi oldP=2,GAP=6,coalP=3;Wo quick(Yt,X8,Ug&m){Zv r=Vy Y8 u=Jf Zv(Zj(r))*N)W3 Zr Zc(r>>Kk(r H9 Vo)*na)H9];Yz(r&3)H8&&Wy)u=BADA[((r H9 Vo)*Wy)H9]Y8 x=Kq,e=Lx[(r>>35)&31]Y8 v=e Vo;if(Jf r>>47)&7)<oldP&&Ji>=4){v=K1((r>>56)*Ji)>>8 Lc e=v Wv y=Vx Zr Kr Ys X1=x<y;Ys X4=((e H9)&&((r>>40)&3))?Ys(e Vr:Ys(r>>42&1)Y8 T9=1+Jf(r>>50 Vo)*GAP)>>14)Zr Jf r>>43)&7)<coalP)T9=X4?V8[v]:Up[u];{if(X4?(x+Zc(X1)<Vu-8||x+Zc(X1)>Vm+8):(y-Zc(X1)<Kg-8||y-Zc(X1)>Qo+8))Yb}Zc z=X4?y+T9:x+1-T9;Zc a=Ud=X1?Yy x+1,Tq,z)):y;Zc b=Jh=X1?(X4?y:x+1):Yy x,Xi y+1,z))Y8 c=X1?Xi y,Yy N,z)):x+1;Ub=c-1;Zc i=a?Z4[a-1]:N,j=Z4[b-1],k=Z4[c-1],A=Z4[a],D=Z4[b],C=c==N?N:Z4[c];Zj g=Zl[i][D]+Zl[j][C]+Zl[k][A],h=Zl[i][A]+Zl[j][D]+Zl[k][C];Je=Zc(g&Xl-Zc(h&Xl;Jg=Zc(g Jn-Zc(h Jn;Kn=(Yn[c]Ba[b])*(Uy)-(Yu[c]-Yu[b])*(Ut);Yp}Vi crossed Yj[6],xc Yj,scan;Vg term,Jr;Ze X5 Ll Yj Yj;Z6 Zc crossVal(Yt,Zc a,Zc c Qy=Z4[a-1],v=Z4[c-1],Uc[c];Zd Ll[u][y]+Ll[v][x]-Ll[u][x]-Ll[v][y];}Yc pairCuts(Yt,Zc u Ya a=Kq+1,n=0,k[6]Zr a<N)Zb z=0;z<J6[u];z++Ya b=Yg[PREF[24*u+z]Vo]Y8 d=abs(b-a)Zr!b||d<2 Xv v=Z4[b-1],Uc[b]Y8 A=W5(x,b)+W5(y,a)Y8 B=W5(u,b-1)+W5(v,a-1)Y8 g=crossVal(s,Qq-Zc(term*28000*(Za(d)/N+.16*Yy 9,Yy A,B)))Lo n>=6&&g<=k[5]Xv t=Yy n,5);Y7 t&&k[t-1]<g)k[t]=k[t-1],Ht[t]=Ht[t-1],--t;k[t]=g;Ht[t]=y;n=Yy 6,n+1);}xc[u]=n;}Wo braid(Ld,Zc Yw,Zc bias Qy=U1(N),x=Kq+1 Zr!xc[u]||x>=N)Lq y=Yg[Ht[U1(1+U1(xc[u]))]]Zr x>y)Qm(x,y)Zr!x||x+1>=y)Lq a=0,b=0,c=0,d=Ts Z1=-1e99;Xs<scan;j++){Zv w=Kh Y8 i=1+Jf(w W3*Yw)W3 Y8 k=(w&15)<(Z0)bias?i:1+Jf(w>>8 Vo)*Yw)H9)Y8 A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zr!A||A<0||B>=C||D>=N Xv f=w&16?crossVal(s,A,C):crossVal(s,B,D);ll Xb=(Yn[D]Ba[B])*(Yu[C]-Yu[A])-(Yu[D]-Yu[B])*(Yn[C]Ba[A])Vh q=f-Xb*Jr;if(q>Z1)Z1=q,a=A,b=B,c=C,d=D,Kn=Xb;Ve!a)Yb Xx=2;T2=b;Ub=d-1;m.j=c;Z3 add=L2 Ya x=Uw-1],y=Z4[j-1],v=Uw],w=Z4[j];Zj l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);Je+=Jf t&Vd+(z&Vd)-Jf l&Vd+(h&Vd);H2+(h Vr);};add(a,c);add(b,d);Yp}Vg coins[4096];Vi multiK,nShift;Wo fan(Ld,Za U9,Za Zy,Za slack,Za&Wm){Zv a=Kh,b=Kh Y8 u=Jf Zv(Zj(a))*N)W3 Zr Zc(a>>Kk(a H9 Vo)*na)H9];Yz!(a&3)&&Wy)u=BADA[((a H9 Vo)*Wy)H9]Y8 i=Kq+1,e=Lx[a>>35&31],v=e Vo;if(Zc(a>>46&7)<oldP&&Ji>=4){v=K1(a>>56)*Ji>>8 Lc e=v Wv j=Vx Zr i==j||i-1==j)Yb Ys X4=e H9&&(a>>40&3)?Ys(e Vr:Ys(a>>42&1)Zr X4?W5(v,i-(i>j))>8:W5(u,j-(i<=j))>8)Lq x=i==N?N:Uw],y=!j?N:Z4[j-1];ll q=Yn[j]Ba[i],p=Yu[j]-Yu[i]Vh P=Xm*Zy*p,Q=Xm*Zy*q;Zc T9=Zc(a>>43&7)<coalP?(X4?V8[v]:Up[u]):1+Jf(a>>50)*nShift)>>14)Y8 mn=i<j?(X4?j+1:0):j+1,mx=i<j?(X4?N:i-1):i-1;if(mn>mx)Lq k=X4?Yy mx,j+T9):Xi mn,i-T9);Zj l=Zl[Wi,h=Zl[u][x]+Zl[y][v];X9 Vf=Yh*Kl;Za th=1/U9,Z1=0;Zc kept=-1;Zb t=0;t<multiK;t++Ya w=k+(X4?t:-t)Zr w>mx||w<mn)w=X4?mn+t-1:mx-t+1;if(w<mn||w>mx)Xg Zc o=w?Z4[w-1]:N,d=w<N?Z4[w]:N;Zj ge=l+Zl[y][d]+Zl[o][x],Te=h+Zl[o][d]Y8 dg=Zc(ge&Xl-Zc(Te&Xl,dr=Zc(ge Jn-Zc(Te Jn Vh Js=coins[b&4095]*th;Za z=slack+dg*Vf-dr*2e-6-(Yn[w]Ba Ly*P+(Yu[w]-Yu Ly*Q+Js;if(z>Z1){Z1=z;Wm=Js;kept=w;Je=dg;Jg=dr;Xg}b>>=12;Ve kept<0)Yb k=kept;Ud=Yy{i,j,k});Ub=Xi{i,j,k})-1;Jh=i+j+k-Ud-Ub-1;Kn=(
Yn[k]Ba Ly*p-(Yu[k]-Yu Ly*q;Yp}Vi maxBlock,extendC;Kd lift(Yf,Zo&w,Za Js,Us,RNG&r Xh=Tu;Ys Xf=b-a<c-b;if(Yy b-a,c-b)>4||c-a<3)Yb Zv keep[8]={};Z3&Ql=Xf?L8:L7;Z3 add=Vn v La*p=&Ql[Lh*v]Yx z=0;z<Lh;z++)keep[z]|=p[z];}Y8 l=Xf?b:a,h=Xf?c:b;V9=Xf?a:b;k<(Xf?b:c);k++)add(X2)Y8 p Yj,t Yj,n=0,f=0;Ys spread=extendC&&U1(16)<extendC;Zc Qn=-1;Zb d=0;d<h-l;d++Ya k=Xf?l+d:h-d-1,x=X2;Ys force=keep[x>>6]>>(x&63)&1 Zr!force&&spread&&k==Qn){force=Hj add(x);Ve force Y4 n>=maxBlock)Yb t[n++]=x;if(spread&&((Xf?V8[x]:Up[x])>1))Qn=k+(Xf?1:-1)Tt p[a+f++]=x;Ve!n||!f)Yb if(Xf){copy(Lv+a,Lv+b,p+a+f);copy(t,t+n,p+c-n)Tt{Tg(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);copy(Lv+b,Lv+c,p+a+n)Wv dg=0,de=0,Vk=-w.Vt(m),u=Uv(a-1),v=u;ll po=Yn[a],dc Q1 i=a;i<=c;i++Ya x=i==c?Uv(c):p[i],y=Uv(i);Zj j=sr(u,x),k=sr(v,y);dg+=Zc(j&Vd-Zc(k&Vd;de+=Zc(j Vr-Zc(k Vr;u=x;v=y;if(i==c)Xg Zc d=W5(x,i)Zr d>8)Yb Vk+=d*w.Wb[x];dc+=(po-Yn[Yg[x]])*L6[x];po+=O[x];Ve Lb+dc>B||dg*Kl*Yh-de*2e-6-Zy*dc*Xm+Js<=Zx*Vk)Yb copy(p+a,p+c,Lv+a);s.Qa(a,c-1);Lb+=dc;s.Gi+=dg;s.Ei+=de;s.syncGE();w.Tf(s,m,Vk);Yp}Vg shock[65536],therm,baseNoise;Vi lenG,keepG;Kd heatBath(Ld,Za U9,Us,Za&Wm Ya a=(Wy&&U1(4)H8)?(Yg[BADA[U1(Wy)]]+1)%N:U1(N)Y8 Wu=Yy N-a,U1(16)<keepG?V8[Z4[a]]:1+U1(lenG))Y8 b=a+Wu,Uc[b-1],lo0=0,hi0=N-Wu;Zb i=a;i<b;i++Qy=Uw];lo0=Xi lo0,Kg-i+a);hi0=Yy hi0,Qo-i+a)Yx v:V7[u]H4 Vx<a)lo0=Xi lo0,Vx+1)Yx U3)if(Vx>=b)hi0=Yy hi0,Vx-Wu);Ve lo0>hi0)Lq l=Uv(a-1),h=Uv(b);Z3 Xo=L2){Zj z=sr(i,j);Zd Zc(z&Vd*Yh*Kl-Zc(z Vr*2.e-6;}Vh Q6=Zy*Xm*(Uy),beta0=Zy*Xm*(Ut)Vh c0=Xo(l,x)+Xo(y,h)-Xo(l,h)-Q6*Yn[a]+beta0*Yu[a];Z0 Vq=Kh Vo;Za T=therm/U9,ss=0;Zc Ww=-1;Za Z1=c0+T*baseNoise*shock[Kh Vo]-Yy 2.e-3,Zx*8)Yx k=lo0;k<=hi0+Wu;k++Y4(k>=a&&k<=b)||(k<a?k:k-Wu)<lo0||(k<a?k:k-Wu)>hi0 Xv i=Uv(k-1),j=Uv(k)Vh z=Xo(i,x)+Xo(y,j)-Xo(i,j)-Q6*Yn[k]+beta0*Yu[k]Vh nx=shock[(Vq+k)Vo]*T;if(z+nx>Z1)Z1=z+nx,Ww=k,ss=nx;Ve Ww<0)Yb Ud=Yy a,Ww);Ub=Xi b,Ww)-1;Jh=Ww<a?a:b;Ws;Wm=Xi 0.,ss);Yp}Vi invK,invQ Yj[12],nr Yj;Yc Ux{Vw v++Ya n=Ts Qk[12];Yd{if(Xd[Wi<-1e6 Uh x=Xd[Wi-Q6*res[u]Y8 t=Yy 11,n)Zr n==12&&x<=Qk[11])Zf Y7 t&&x>Qk[t-1])Qk[t]=Qk[t-1],T1[t]=T1[t-1],t--;Qk[t]=x;T1[t]=u;n=Yy 12,n+1);}nr[v]=n;}}Vi layers;Vg Th,Lm,recovery;Vg weightR,limitR,pruneR,scal;Ze array<ll,3>oldKey[24];Vi Qb;Vi tick,timeoutR;Vg caution;Vi dead Yj Yj;Vi nextK,stepK;Z6 Yr turn(K0,Zh Ug&m,Zc Xp Y4 w.Wa){Vp;Zd Wv*p=Jy+Ud,x=Tw<y){Qr(t,p,Y9*x)Q0,p+x,Y9*y);Qr(p+y,t,Y9*x)Tt{Qr(t,p+x,Y9*y)Q0+y,p,Y9*x);Qr(p,t,Y9*y)Wv was=w.Vb;w.Vb+=Xp;Zc Xy=was?w.Y5[Ud]:0;ll o=Yn[Ud],r=Yu[Ud]Yx k=Ud;k<=Ub;k++Jx=X2;Z3&z=data0[v];Vx=k;Yn[W6=o+=z.o;Yu[W6=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Xd[k]=w.Wb[v];w.D[k]=b*Tq,Xi l,h));w.Y5[W6=Xy+=w.D[k];Ve w.Vb Y4!was)fill(w.Y5+1,w.Y5+Ud+1,0)Zr!was)fill(w.Y5+Ub+2,w.Y5+N+1,Xy);Yz Xp)V9=Ub+2;k<=N;k++)w.Y5[k]+=Xp;}s.W9;}Kd Ti;Kd Ln(K0,Zh Ug&m,Za room,Us,Zc Wx Y4 Wx==Qb)Ti=Zs Zc Te=w.Vt(m);oldKey[Wx]={Lb,s.Gi,s.Ei};Z3 no=[]Wp{Yb}Y8 v=w.Vk(s,m,Te,no)Zr v==w.X7)Yb turn(s,w,m,v);room-=v*Zx;Zc cuts[3]={Ud,Ud+Tu-Jh,Tu}Y8 g=-1;Za low=1e5;V9:cuts)if(k&&k<N Ya x=Z4[k-1],y=X2 Le Vh z=(e&Xl*Kl*Yh-.002*((e Jn*Kl)-res[x]-T8[y]Zr z<low)g=k,low=z;Ve g>0 Qy=Z4[g-1],v=Z4[g]Y8 limit=Yy J6[u],stepK)Y8 n=Yy invK,nr[v])Vh Z1=Wx?-Lm:0.,remain=Ts bound=Wx?-Lm-limitR*scal:0.;Za ceiling=Wx?pruneR*scal:0.;Ug more,backup;Zc arg1=N,arg2=N;Zh Ys branch=Wx&&!Ti;Za Xw=Z1,K9=0.;Zc Jt=limit+n;Zc trials=Jt?nextK:0;Zc z0=0,Wu=1;Zc a0=Z4[g-1],b0=Z4[g];Zj Te=Zl[a0][b0]Yx t=0;t<trials
;t+=2 Ya z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;Zc i=g,j=g;if(z<limit)j=Yg[PREF[u*24+z]Vo];Vj i=Yg[T1[z-limit]]+1;Zc T9=Wu Zr++z0==Jt)z0=0,++Wu;if(i==j||i==j+1 Xv a=Yy i,j),b=Xi i,j)Y8 xi=i==g?a0:Uw-1],yi=i==g?b0:i==N?N:Uw],xj=j==g?a0:j?Z4[j-1]:N,yj=j==g?b0:Z4[j];Zj one=Zl[xi][yj],two=Te+(i==g?Zl[xj][yj]:Zl[xi][yi]);ll po=Yn[i],pp=Yu[i],O2=Yn[j]-po,P2=Yu[j]-pp;Zc k0=i>j?Xi a+1,b-T9):Tq,a-T9),k1=i>j?Yy b-1,a+T9):Yy N,b+T9)Yx X4=0;X4<2;X4++Ya k=X4?k1:k0;if(k==a||k==b)Zf Ug h;Zc L=h.a=Yy a,k),D=Xi b,k),C=h.b=a+b+k-L-D;h.c=D-1;if(L==Ud&&D-1==Ub&&C==cuts[1]Tz!w.Wa&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8)Xv xk=k?Z4[k-1]:N,yk=k<N?X2:N;Zj A=one+Zl[xj][yk]+Zl[xk][yi],Z=two+Zl[xk][yk];h.dGi=Zc(A&Xl-Zc(Z&Xl;h.dEi=Zc(A Jn-Zc(Z Jn;h.dC=(Yn[k]-po)*P2-(Yu[k]-pp)*O2;Za rem=room+h.dGi*Kl*Yh-Ku*h.dEi-h.dC*Zy*Xm;Zc d=w.Vt(h)Zr rem+Zx*d<=bound Xv p=w.Vk(s,h,d,Vn z){Zd rem<=Zx*z+bound;}Lo p==w.X7||rem<=Zx*p+bound Uh Qu=room+deltaF(s,h,1,Zy)Vh Ha=Qu-Zx*p;if(Ha<=bound)Zf array<ll,3>Wl{Lb+h.dC,s.Gi+h.dGi,s.Ei+h.dEi}Y8 ix=Wx;Y7 ix<=Qb&&oldKey[ix]!=Wl)ix++Zr ix<=Qb Tz Ha>0 Y4!Y1,h))Zf turn(s,w,h,p);Yp}{Z3 weak=Vn x,Zc y Y4 x==N||y==N)Zd 0.;Za q=res[x]+T8[y]Le;Zd q-(e&Xl*Kl*Yh+.002*((e Jn*Kl);}Vh opt=Xi{weak(xi,yj),weak(xj,yk),weak(xk,yi)});Ha+=Yy ceiling,weightR*opt)Zr Ha<=H5 Xv x=Z4[L],y=Z4[D-1]Zr tick-dead[x][y]<timeoutR)Ha-=caution*scal;if(Ha<=H5||!Y1,h)Tz Ha>Z1 Y4 branch)backup=more,Xw=Z1,K9=remain;Z1=Ha;more=h;remain=Qu;arg1=x;arg2=y;}Yz h.a!=more.a||h.b!=more.b||h.c!=more.c){backup=h;Xw=Ha;K9=Qu;}bound=Xi bound,H5-ceiling);}}Ve more.b Y4 Ln(s,w,more,remain,Lw,Wx-1))Yp dead[arg1][arg2]=tick;if(backup.b&&!Ti){Ti=Hj if(Ln(s,w,backup,K9,Lw,Wx-1))Yp}}}Ug inv;inv.a=Ud;inv.c=Ub;inv.b=cuts[1];inv.dC=-Kn;inv.dGi=-Je;inv.dEi=-Jg;turn(s,w,inv,-v);Yb}Yq Survival{Zc H7=0,n Yj,X0 Yj;Yr Tf(Yt){++H7 Qj Qy=X2,v=Uv(k+1)Zr n[u]&&X0[u]==v)n[u]++;Vj n[u]=1,X0[u]=v;}}Za strength Y2 Kf n[a]&&X0[a]==b?Yy 1.,Za(n[a])/Xi H7,1)):0.;}}Wd;Yq Trellis{using U64=Zv;Ze Ua M=3841,H=8192,K=12288,J=4096;Yq Arc{J8 v,Qn;};Yq Front{Zc tail,Y3;Za score;};Yq Set{U64 Wl;Zc head;ll We;U64 sig;};Yq Map{Set Wz[M+1]Y8 Y0=0;Zc Ql[H]={};X5 W0[4][J],Y3[4][M+1];Yr W2){Y0=0;memset(Ql,0,sizeof(Ql));memset(W0,0,sizeof W0)Wv slot(U64 x){Z0 g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Y7 Ql[g]&&Wz[Ql[g]].Wl!=x)g=(g+1)&(H-1);Zd g Wv add(U64 x,U64 sig=0 Ya&i=Ql[slot(x)]Zr!i){i=++Y0;Wz[i]={x,-1,0,sig}Yx Hw<4;b++La&w=W0[b][(sig>>(b*12))&(J-1)];Y3[b][i]=w;w=i;}}Zd i;}}tables[2];Front line[2][K];Arc choice Yj[K];X5 p[M]Yj;U64 Wl[512],U7[M],tag Yj,Hb[M]Y8 n=0;Zc W1=3840;Za Xy=0.283,Y3=Xy;Trellis(){RNG r(93979)Yx z=0;z<512;z++){Wl[z]=(Kh&~511ull)|z;if(z<505)tag[z]=Kh&~(U64(J-1)<<((z&3)*12));}}Yr save(Yt,Za Ul Y4 Ul<Y3||n>=W1||n>=M-1)Zd;copy_n(Jy,N,p[n++]);Y3+=(.985-Xy)/W1;}Yr solve(Zk,Za Tj,Zc Wf=0,Za Zy=1.){copy_n(Jy,N,p[n])Y8 r=n+1-Wf;Wg(U7,r,0);Wg(Hb,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->W2);x->Wz[x->add(0)].head=0;u[0]={N,-1,0}Vh V3=Yh*Kl;Za Z1=Wj;Zc end=-1,idx=-1;Za Wm=0;Z3 w=[&]Y2{Zj h=Zl[a][b];Zd(h&Xl*V3-(h Jn*Ku;}Y8 by[M]Qj Y4!(k&3)&&Zn>Tj)Xg y->W2)Yx j=0;j<r;j++Jx=p[j+Wf][k];U7[j]^=Wl[v];Hb[j]^=tag[v];by[j]=y->add(U7[j],Hb[j])Wv q=0;Zc ref=X2,Q7=k?Z4[k-1]:N;Wm+=w(Q7,ref)Ba[k]*L6[ref]*Xm*Zy;Zb h=1;h<=x->Y0;h++){Set&Q9=x->Wz[h]Zr Q9.head<0)Zf Zb Hw<4;b++)Zb t=y->W0[b][(Q9.sig>>(12*b))&(J-1)];t;t=y->Y3[b][t]){U64 Xp=Q9.Wl^y->Wz[t].Wl;Zc z=Xp&511 Zr(z&3)!=b||z>=N||Xp!=Wl[z]||lo[z]>k||hi[z]<k Uh Qu=-1e30;Zc arg
Q1 i=Q9.head;i>=0;i=u[i].Y3 Qh f=u[i].score+w(u[i].tail,z)Zr f>Qu)Qu=f,arg=i;}Qu-=Q9.We*L6[z]*Xm*Zy;Set&to=y->Wz[t];to.We=Q9.We+O[z]Zr q>=K)Zf choice[k][q]={(J8)z,(J8)arg};v[q]={z,to.head,Qu};to.head=q;if(t==by[r-1]Ya X0=k+1<N?Z4[W6:N;Za f=Qu-Wm+w(z,X0)-w(ref,X0)Zr f>Z1)Z1=f,end=k,idx=q;}++q;}Ve!q)Xg Qm(Jk;Qm(x,y);Ve end<0)Zd;Z3 ans=Z4;V9=end;k>=0;k--La a=choice[k][idx];idx=a.Qn;ans[k]=a.v;Ve X3(ans)&&scoreF(ans)>s.F()+Wj Y4 fullCost(ans)<=B)s.W2 ans),Yl Yz Zy<2.5&&Zn<Tj)solve(s,Tj,Wf,Zy==1.?1.5:2.5);}}};Ze Trellis net;Yq Flow{Zv known Yj[8]={};X5 Qn Yj={},Lj Yj={}Y8 periods=Ts turn=1.,nov=1.,response=1.,switched=-1.;Yr observe(Yt,Za Xq Ya dif=0,add=0,dist=0 Qj Qy=X2,v=k==Hn?N:Z4[W6;Zv&Ql=known[u][v/64],h=Qf(v&63);dif+=v!=Qn[u];add+=!(Ql&h);Ql|=h;dist+=Yy 12,abs(Lj[u]-k));Lj[u]=k;Qn[u]=v;Ve++periods==1)Zd;Za z=dif+.03*N;turn+=.2*(Za(dif)/N-turn);nov+=.2*(add/z-nov)Vh movement=Um dist/(9.*z)-(1.23-.46*Xq),-.55,.55);response=exp(0.5625*movement)Vh detect=nov;if(switched<0&&Xq<Th&&Xq>=.18&&detect<0.07){switched=Xq;Th=Xq;}}}K4;Yq Pivot{Zc mode=1,extent=12,outer=5;Zc every=2048,bias=5;Za heat=.35,Xy=.28;Yq Option{ll Xb;Za Wl;Zc cut,Ha,risk,Xp;};Yq List{Option a[16]Y8 n,edge;Yr put(Option q Ya j=n++;Y7 j&&a[j-1].Wl<q.Wl)a[j]=a[j-1],--j;a[j]=q;}};Yq Pick{Ug m;Zc mid=0,Xp=Ts Xo=0,Wl=0;};Vg jitter(Za amp,Z0 seed,Zc u,W8 amp*shock[((seed^Z0(u*509+v))*0x9e3779b9u)H9];}Ys choose(Yt,Zh Zo&w,Zc h,Us,Za Js,Za scatter,Z0 seed,Pick&ans){List X1[41],Xf[41]Y8 sizes[2]={};X9 V3=Yh*Kl;Zh Ys clean=Qsum+s.G>=1.;V4 f=Z4[h-1],t=Z4[h];Z0 base=Zl[f][t]Yx X4=0;X4<2;X4++Ya n=X4?N-h:h;Z3 groups=X4?Xf:X1;Zb Ja=0;Ja<=Yy n-1,extent);Ja++Ya i=X4?h+Ja:h-Ja;Zc u=X4?Uw]:Uw-1]Zr W5(u,h-1+X4)>8||(!Ja&&mode==2))Zf Z3&q=groups[sizes[X4]];q.n=0;q.edge=u Zr!Ja)q.put({0,0,h,0,0,0});Vj Zb Wu=1;Wu<=Yy n-Ja,outer);Wu++Ya c=X4?i+Wu:i-Wu;Ug m;Ud=X4?h:c;Jh=i;Ub=(X4?c:h)-1 Zr!Y1,m))Xg Zc Xp=w.Vk(s,m,w.Vt(m),[]Wp{Yb}Lo Xp==w.X7 Xv p=c?Z4[c-1]:N,d=c<N?Z4[c]:N;Z0 Te=Zl[p][d]+Zl[Uw-1]][Uw]];Z0 Lk=X4?Zl[p][t]+Zl[Uw-1]][d]:Zl[p][Uw]]+Zl[f][d]Y8 g=Zc(Lk&Xl-Zc(Te&Xl,r=Zc(Lk Jn-Zc(Te Jn;ll money=(Yn[Tu]Ba Ly*(Yu[i]-Yu[Ud])-(Yu[Tu]-Yu Ly*(Yn[i]Ba[Ud]);q.put({money,g*V3-r*Ku-money*Zy*Xm-Xp*Zx,c,g,r,Xp});Ve q.n)++sizes[X4];}}Zb Ui<sizes[0];a++)Zb Hw<sizes[1];b++La&x=X1[a];Z3&y=Xf[b]Y8 u=x.edge,v=y.edge Zr(u==f&&v==t)||(mode==3&&u!=f&&v!=t))Zf Z0 e=Zl[Wi Y8 g=Zc(e&Xl-Zc(base&Xl,r=Zc(e Jn-Zc(base Jn Vh center=g*V3-r*Ku+Js;Za noise=jitter(scatter,seed,Jk Vh Q2-1.e-12;Z9<x.n;i++La&l=x.a[i]Zr clean&&l.Wl+y.a[0].Wl<cutoff)Xg Xs<y.n;j++La&z=y.a[j]Zr clean&&l.Wl+z.Wl<cutoff)Xg Ug m;Ud=l.cut;Ub=z.cut-1;Jh=Kq+1;m.j=Vx;Je=g+l.Ha+z.Ha;Jg=r+l.risk+z.risk;Kn=l.Xb+z.Xb;Zc Xp=l.Xp+z.Xp;Za d=Uj,1,Zy)-Zx*Xp;if(d+Js<=0 Uh Vb=d+Js+noise;if(Vb>ans.Wl)ans={m,h,Xp,d,Vb},Q2-1.e-12;}}}Zd ans.mid!=0;}Yc apply(K0,Zh Pick&ans La&m=ans.m;Zc h=ans.mid;Z3 b=Lv Zr Jh<h)rotate(b+Ud,b+Jh,b+h)Zr m.j>h)rotate(b+h,b+m.j,b+Tu);s.Qa(Ud,Ub);s.W9;w.Tf(s,m,ans.Xp);}Ys drive(K0,RNG&r,Za U9,Us Ya h=1+U1(Hn)Zr Wy&&U1(8)<bias)h=Yy Hn,Yg[BADA[U1(Wy)]]+1);Pick a;Z0 seed=Kh Zr!choose(s,w,h,Lw,coins[seed&4095]/U9,heat/U9,seed,a))Yb apply(s,w,a)Zr!w.Vb)Yl Yp}};Yc refreshValues(Yt){Zb Ui<N;++a){BESTV[a]=-1e9;Zb c:X6[a])BESTV[a]=Xi BESTV[a],sv(a,c)*Yh V6(a,c)-Td*T8[c]);}}Yc mirror(K0,Z0 Zt){mirrored=!mirrored;Qm(O,L6);Qm(V7,K3);Qm(L7,L8);Tg(topo.Yk,topo.Qp);Ue Ya l=lo[i];lo[i]=Hn-hi[i];hi[i]=Hn-l;data0[i]={Zc(O Ly,Lz};Qm(res[i],T8 Ly;xc[i]=0;Xs<i;j++){Qm
(SR[i*N+j],SR[j*N+i]);Qm(Ll[L1,Ll[j]Ly;Qm(tax[L1,tax[j]Ly;Qm(Xd[L1,Xd[j]Ly;Qm(dead[L1,dead[j]Ly;}}Zb t=0;t<Ji;t++Ya a Yj;Wg(a,N,-1);Ye Jx=K1 t]Zr v>=0)a[v]=u;}Yd K1 t]=a[u];}Z3 flip=[&](Zp&x){Tg(x.p.Yk,x.p.Qp);x.Qa(0,Hn);};Qm(V8,Up)Zr Wd.H7){Survival tmp{};tmp.H7=Wd.H7;Wg(tmp.X0,N,-1)Uf a++Ya b=Wd.X0[a]Zr b>=0)tmp.X0[b]=a,tmp.n[b]=Wd.n[a];}Wd=tmp;Ve K4.periods Ya Te Yj;Wg(Te,N,N)Uf a++){Te[K4.Qn[a]]=a;K4.Lj[a]=Hn-K4.Lj[a];}copy_n(Te,N,K4.Qn)Uf a++){K4.known[a][N/64]&=~(Qf(N%64))Yx Hw<a;b++La&x=K4.known[a][b/64];Z3&y=K4.known[b][a/64]Zr((x>>(b%64))^(y>>(a%64)))&1)x^=Qf(b%64),y^=Qf(a%64);}}}flip(s);flip(Jq);w.W2 s)Qj)w.Y5[W6=w.Y5[k]+w.D[k];Z9<Hp;i++)Tg(net.p[i],net.p[i]+N)Y8 lower Yj,upper Yj;Ye Ya a=Kg,b=Qo Yx v:V7[u])a=Xi a,Vx+1)Yx U3)b=Yy b,Vx-1);lower[u]=a;upper[u]=b;}X9 local=.47,dis=.65,Xb=.72;Yd Vw v++H4 Xd[Wi>-100. Ya i=Kq,j=Vx;Z3 penalty=Vn a,Zc k,Zc d Ya Ww=k-(d<k)Vh charge=Za((Yn[k]Ba[d])*L6[a]-(Yu[k]-Yu[d])*O[a])*Xm;Zc T9=Tq,Xi lower[a]-Ww,Ww-upper[a]));Zd Xb*Um charge,-.4*scal,2.*scal)+dis*scal*Yy 1.,.24*T9);}Vh fee=Yy penalty(u,j,i),penalty(v,Bb,j));Xd[Wi=sv(Jk*Yh-Tx(Jk-.075*Tv-local*(fee+scal*.55*abs(i-j)/N);}Jo;J1;}Ze Ua archEvery=32,archLen=5;Ze constexpr Za archStart=.29,archHeat=1.3;Kd arch(K0,RNG&r,Za U9,Us Qy=U1(N)Zr Wy&&U1(3)H8)u=BADA[U1(Wy)]Y8 v=Lx[U1(32)]Vo;if(U1(3)H8&&nr[u]){v=u;u=T1[U1(Yy nr[v],5))]Wv b=Kq+1,c=Vx Zr b+2>c)Lq l=Yy b,1+U1(archLen)),q=Yy N-c,1+U1(archLen)Lo U1(2))l=Up[u]Zr U1(2))q=V8[v]Y8 a=b-l,d=c+q;if(a<0||d>N)Lq lo0=Xi{b+1,Kg-4,Vu-5}),hi0=Yy{c-1,Qo+6,Vm+5}Lo hi0<lo0)Yb ll L=Ut,R=Yn[d]Ba[c],P=Uy,Q=Yu[d]-Yu[c]Y8 Uc[d-1],i=a?Z4[a-1]:N,j=d==N?N:Z4[d],f=Z4[b],t=Z4[c-1];Z0 add=Zl[i][f]+Zl[t][j]+Zl[Wi;Z0 sub=Zl[i][x]+Zl[u][f]+Zl[t][v]+Zl[y][j]Vh temp=archHeat/U9;Za Z1=0;Pivot::Pick ans;Zb h=lo0;h<=hi0;h++Ya k=Z4[h-1],z=Z4[h];Z0 A=add+Zl[k][x]+Zl[y][z],B0=sub+Zl[k][z];Ug m;T2=b;m.j=c;Ub=d-1;Je=Zc(A&Xl-Zc(B0&Xl;Jg=Zc(A Jn-Zc(B0 Jn;Kn=(Yn[h]Ba[b])*P-(Yu[h]-Yu[b])*L+(Yu[c]-Yu[h])*R-(Yn[c]Ba[h])*Q;Za K9=coins[Kh&4095]*temp;Za raw=Je*Yh*Kl-Jg*2.e-6-Kn*Zy*Xm+K9;if(raw+Zx*w.Vt(m)<=Z1)Zf Ug p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;Z3 no=[]Wp{Yb}Y8 X1=w.Vk(s,p,w.Vt(p),no)Zr X1==w.X7 Xv Xf=w.Vk(s,p2,w.Vt(p2),no)Zr Xf==w.X7 Uh Xp=Uj,1,Zy)+K9-Zx*(X1+Xf)Zr Xp<=Z1||!Y1,p)||!Y1,p2))Zf Z1=Xp;ans={m,h,X1+Xf,Xp,Xp};Ve!ans.mid)Yb Pivot::apply(s,w,ans)Zr!w.Vb)Yl Yp}Yq Drift{J8 lag[32]Yj;Zc at=Ts ema=-1;Za observe(Yt,Zc n,Za goal,Zc Kt,Za Tk,Za Q6 Ya different=0,index=at++%n;Ue Qy=Uw],v=Uv(Bb);different+=lag[index][u]!=v;lag[index][u]=v;Ve at<=n)Zd 1.;Za ratio=(different+.05*N)/(Kt+.05*N)Vh ref=(N*(1.-exp(-Tk*8192*n*.46/N))+.05*N)/(goal+.05*N)Vh rel=Um ratio/ref,.35,2.5)Zr ema<0)ema=rel;ema+=.17*(rel-ema);Zd pow(ema,Q6);}}drift;Yc anneal(Zk,X8,Hk,Za heat=V2,Za mu0=0.0 Y4 heat>.5&&N>=50)K8(V0 s.G));X9 curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;V4 mode=1,Yw=4,bias=6;X9 factor=2.09,initprice=0.71,pEnd=0.747;scan=2;term=.6;Za qq=1./Tb;Jr=29000/(qq*100+.002);U4){xc[i]=0;Xs<N;++j)Ll[L1=Zc(Jr*(qq*sv(i,j)-Tx(i,j)));}Jr*=Xm;X9 live=0.874,kept=1.4,rho=.27,K6=.05;Za ema=-1;Zc hist Yj;Ue)hist[Uw]]=Uv(Bb);V4 chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Za&d:shock Qh u=(Zu(1048576)+.5)/1048576.;d=-log(-log(u));}weightR=.9;limitR=.5;pruneR=.7;scal=Uu;layers=7;recovery=2.18;nextK=30;stepK=5;Th=.34;X9 grantW=0.76,gateW=1,radiusW=1.5;V4 freq=8;caution=.6;timeoutR=17;X9 lose=2.52;invK=stepK;if(invK&&N>=50)Ux Vh Xq=0;X9
ramp=lose*1.875,pivot=.018;V4 liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Z9<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP=5;conf=1.5;Q7=.06;rent=.05;Zh Ys adapt=N>=20,Xr=heat>0.5;if(Xr){Ji=Xj.slot=0;Wg(V8,N,1);Wg(Up,N,1);}Za Vf=0.001+38.0*Yy 0.01,Yh)Vh T0=adapt?Vf*(Xr?0.38:0.135):heat*estimateT0(s,Va,1)Vh Tend=adapt?Vf*0.055:T0*1e-4;Za U9=V2/T0,adj=0.0;long X0=Ts Xy=Zn,invDur=V2/Xi 1e-9,Zz-Xy);Yl long Uz=0,Vc=0;Zo Qt;Zp peak;Za Hc=-Z8;Zc arcs=0 Zi Zh Z3&Ql:K3)arcs+=Zc(Ql Yi);Zh Z0 Zt=N<50?0u:(4*arcs<N?6:13);V4 fq=15-mode;if(Zt)initQ(Zt);Ys Tl=Hq&&Lb<=B;if(Tl){Wg(Qt.Wb,N,4);Qt.W2 s);Qt.Wa=Hj Yd if(Kg||Qo!=Hn)Qt.Wa=Zs}Za control=V2;Zc Wn=0;X9 extra=(Hq)?initialExtraPrice(s):0.0;Za Zx=0.0,Zy=V2;Z3 Tm=[&](){Tl=false Zr!Hr)Zd;Z3 p=Q4(Z4)Zr X3(p)&&V1<=B)s.W2 p);Vj s=Jq;Hr=0;Yl}Vh nextMerge=.625;Za reflect=.45;constexpr Za sens=.92,goalTune=1.1,startLag=.28;Ua tau=15;Ze Pivot dual;RNG pivotRng(Va.s^0xabb195c18ULL)Zi;;Vc++Y4(Vc&255)H8 Qh t=Zn;tick=1+timeoutR+Zc(Vc>>10)L4*invDur;Xq=Ul;if(Tl&&Ul>=reflect&&Ul<.956&&!(Vc&16383)){reflect+=.25;mirror(s,Qt,Zt);Hc=-1e20;Z3 invert=[](Z3 Ql Ya Qn Yj;Wg(Qn,N,-1);Ue)if(Ql[i]>=0)Qn[Ql[i]]=i;copy_n(Qn,N,Ql);};invert(hist);Ym<Yy tau,drift.at);k++)invert(drift.lag[k]);Ve Tl&&Ul>=archStart&&!(Vc&(archEvery-1)))Xs<Xi 1,256/archEvery);j++)Uz+=arch(s,Qt,Va,U9,Lw)Zr Tl&&dual.mode&&Ul>=dual.Xy&&Ul<.982&&!(Vc&(dual.every-1))&&dual.drive(s,Qt,pivotRng,U9,Lw))++Uz;if(Hq&&Ul>=.08+Wd.H7*.15)Wd.Tf(s)Zr Hq&&!(Vc&16383))K4.observe(s,Ul)Zr Hq Y4!Hp&&Ul>=net.Y3){K8(Yh);Jo;}net.save(s,Ul);Ve Hq&&Ul>=nextMerge&&Ul<.975&&!Xa){nextMerge+=.085;Zp b=Jq;Za f=U8;net.solve(b,Zz,Tq,Hp-960)Lo U8>f+Wj&&U8-s.F()+Zx*Hr>(Zy-1)*(Jq.Xb-Lb)*Xm){s=Jq;if(Tl){Hr=0;Qt.W2 s);}}Ve N>=20&&(Vc&16383)H8 Y4!Vc||(Vc&Vd==0)J1;Ve Zt Y4(Vc&8191)H8)updateCoalitions(s,Va)Zr Xr&&(Vc&4095)H8 Qh f=s.F(Lo f>Hc){peak=s;Hc=f;Ve(Vc&Vd==0){Xj.save(peak);Hc=-Z8;}Ve(Vc&511)H8 Qy=Jf Vc>>8)%N);rerank(s,u);rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,Zt);fillQ((u+1)%N,Zt);Ve Xr)Zy=V2+initprice*extra*Xi 0.0,V2-Ul/pEnd);Yz mu0>0.0)Zy=V2+mu0*Xi 0.0,V2-1.2*Ul);Ve Tl Qh u=Ul/stopsoft;if(u>=V2)Tm();Vj{if(Vc&&!Hr)++Wn;if(Vc&&(Vc&8191)H8){control=Um control*exp(.10*(CH*.18-Wn/32.0)),.04,4.0);Wn=0 Zr!Qt.Wa&&(Vc Vo)H8)Qt.adjust(s);}Zx=Vf*.075*.25*control*pow(2.0/.075,u*u);}Ve adapt&&Vc&&(Vc&8191)H8 Qh rate=(Uz-X0)/8192.0;Za decay=Zt&&Xr?fade:0.01;Za Tk=factor*(Zt?1.2:V2)*(Xr?0.019:0.003)*pow(decay,Ul*(1+curve*(1-Ul))*cooldown)Y8 changes=0;Ue Ya&h=hist[Uw]],v=Uv(Bb);changes+=h!=v;h=v;}Za goal=N*(1-exp(-kept*Tk*8192/N))Vh ratio=changes/(goal+.02)Zr Hq){ratio*=K4.response;if(Ul>=startLag)ratio*=goalTune*drift.observe(s,tau,goal,changes,Tk,sens);Ve ema<0)ema=ratio;ema+=(ratio-ema)*rho;Za step=Um-K6*log(.025+live*ema+(1-live)*rate/(Tk+1e-6)),-.06,.06);adj=Um adj+step,-1.8,V2);X0=Uz;}U9=V2/(T0*pow(Tend/T0,Ul)*exp(adj));}Lm=recovery/U9;Ug m;Za Wm=-1;if(Zt&&Vc%GRate==0 Y4!heatBath(Jz,U9,Zy,Tl?Zx:0,Wm))Zf}Yz Zt&&(Va.s>>60)<(Z0)mode Y4!((Va.s&7)?braid(Jz,Yw,bias):four(Jz,Yw,bias)))Zf}Yz Zt&&Jf Va.s>>60))<mode+fq Y4 Wp(Va.s>>48&15)<chance Y4!fan(Jz,U9,Lw*Yy 10,Hr),Wm))Zf}Yz!quick(Jz))Zf}Yz!propose(Jz,Zt)Uh d=Uj,1,Zy)Zr Tl Ya Te=Qt.Vt(m)Vh Js=H3;Z3 rescue=[&](Za bump Y4 Xx||Xq<pivot)Zd;Za grant=Js*(lose+Xq*Xq*ramp)Zr Xq>=Th+.01&&d+grant<=bump&&Jf Va.s>>34)&15)<freq Y4 d+grant+radiusW*scal<=bump)Zd;Z3 loss=[&]Y2{if(a<0||b>=N)Zd 0.;Zc Uc[b]Le;Zd res[
x]+T8[y]-(e&Xl*Kl*Yh+(e Jn*Ku;}Vh opt=Xi{loss(Ud-1,Jh),loss(Ub,Ud),loss(Jh-1,Tu)});grant=gateW*grant+grantW*opt;Ve d+grant>bump&&Y1,m)){Qb=Xq>=Th?layers:0;if(Ln(s,Qt,m,d+Js,Lw,Qb)){++Uz Zr!Hr)Yl}}}Zr d+Js+Zx*Te<=0){rescue(0);Zf}Z3 Wc=Vn x){Zd d+Js<=Zx*x;}Y8 Xp=Qt.Vk(s,m,Te,Wc)Zr Xp==Zo::X7||Wc(Xp)Y4!Xx&&Xq>=pivot Ya z0=Z4[Ud],z1=Z4[Jh]Y8 pay=Qt.Wa?0:Qt.Xd[Ud]*Qt.Xe(z0,Ud+Tu-Jh)+Qt.Xd[Jh]*Qt.Xe(z1,Ud);rescue(Zx*(pay-Te));}Zf Ve!(Xx==2?fourPrec(W7:Xx?K7(W7:Y1,m))Y4!Xx&&Zc(Va.s>>50&15)<liftR&&lift(s,m,Qt,Js,Lw,Va)){Uz++Zr!Hr)Yl}Zf Ve!Xx)turn(s,Qt,m,Xp);Vj{Vp;Qt.Tf(s,m,Xp);}}Vj{if(d<0&&d+(H3)<=0 Tz!Q8(W7)Zf Vp;}Uz++Zr!Hr&&(d>0||Tl||Zy!=V2)&&Lb<=B)Yl}Tm();Yl Wy=0;}Ze uint16_t J9 Yj Yj;Vi Vl=0;Yc buildNetEdges(Y4!Hp){Vl=0;Zd;}U4)memset(J9[i],0,sizeof(uint16_t)*N)Yx r=0;r<Hp;++r){Zh X5*Ql=net.p[r];Ym+1<Hs)J9[Ql[k]][Ql[W6]++;}Vl=Hp;}Lp Ka Y2{if(a<0||b<0||a>=N||b>=N||!Vl)Zd 0.0;Zd Yy V2,Za(J9[a][b])/Vl);}Yq Band{using U64=Zv;Yq Km{U64 a,b;Km operator&(Km x)Kf{a&x.a,b&x.b};}Km operator|(Km x)Kf{a|x.a,b|x.b};}Yr mark(Zc k){(k<64?a:b)|=Qf(k&63);}Yr del(Zc k){(k<64?a:b)&=~(Qf(k&63))Wv W0()Kf a?Xn(a):64+Xn(b)Wv pop(Y4 a Ya i=Xn(a);a&=a-1;Zd i Wv i=Xn(b)+64;b&=b-1;Zd i;}Ys has(Zc k)Kf((k<64?a:b)>>(k&63))&1 Wv Y0()Kf __builtin_popcountll(a)+__builtin_popcountll(b);}operator Ys()Kf a||b;}};Ze Km Y5(Zc i){Zd{i<64?(Qf i)-1:Hl,i<=64?0ULL:(Qf(i-64))-1};}Ze Ua M=128,H=1<<16,W=1024,K=24;Yq Job{Zc at,to,early,late,Q9,X0,Wu,Zz;ll o,p;Km V7,pref;};Yq Line{Km rem,due;Zc tm,X0;Z0 hash;Za Xo;};Yq Ed{Za raw,f;Z0 code;Zc src;J8 Kb;};Yq Back{J8 father,Kb;}Y8 Yw=244,degree=15,Jt=112,cap=6;Za Qc=1.;Za fee=0.188,noise=.044,alpha0=.24,disp=.12;Zc cutbin[W*(K+8)]Vh margin=.11,bins=126;Za noise0[4096]Vh wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Yj={}Y8 tries=5,land=2;Za breadth=1.04,capRange=.6,wide=1.4;Hv>select(Yt,X8 Ya n=Yy{N,126,Jt/2+Zu(Jt)}Lo Qi>=chance Ya Xy=Zu(N-n+1)Zr Zu(5)H8)Xy=Zu(2)?0:N-n;Wg(brk,N,1);Zd{Xy,Xy+n}Wv Y0=Yy land,(n+10)/11)Vh Hd=Uu,cash Yj,Qu Yj;Zc Kv Yj,center[2]Y8 X1=N,Xf Q1 i=1;i<N;i++Ya a=Uw-1],b=Uw]Vh ev=sv(Qq*Yh-Tx(Qq;cash[i]=(ev-grip*(res[a]+T8[b]))/Hd+mix*(Vl?Ka(Qq:Wd.strength(Qq);Kv[i-1]=i;}cash[0]=.5;Za g=1.e6;Zc W0=Zu(N),Xw=Zu(N)Yx r=0;r<tries;r++Ya i=1+Zu(Hn),a=Uw-1]Y8 num=Yy J6[a],14)Zr!num Xv u=X6[a][Zu(num)]Y8 j=Kq Zr!j||abs(j-i)<n/6||abs(j-i)>capRange*N Uh b=cash[i]+cash[j]+(res[a]+T8[u]-sv(a,u)*Yh+Tx(a,u))/Hd;if(b<g)W0=i,Xw=j,g=b;}center[0]=W0;center[1]=Xw;Za fuzz=wobble*(.5+Qi)Vh w=wide*Yy N,Xi n,Zc(n*(1+Qi))))Yx i=1;i<N;++i Ya d=N;Xs<Y0;j++)d=Yy d,abs(i-center[j]))Vh z=(d*Y0-.42*n)/w;Za near=z;Qu[i]=near+breadth*cash[i]-fuzz*shock[Vy Vo];brk[i-1]=0;}J7(Kv,Kv+n-1,Kv+Hn,[&]Y2{Zd Qu[a]<Qu[b];});Ym<n-1;k++Ya i=Kv[k];X1=Yy i,X1);Xf=Xi i,Xf);brk[i-1]=1;}X1=Tq,X1-1);Xf=Yy N,Xf+1)Zr X1<n/6)X1=0;if(N-Xf<n/6)Xf=N;Zd{X1,Xf}Wv He=0,tab[H]={},loc[H],own Yj,Jb[M],Uq;Z0 Wl[M]Vh Xo[M][M],share[M],Q7[M],V3,Hd;ll po[M],pp[M]Y8 pi[M];Job Kb[M];Ed pool[W*(K+8)];Line Xz[W],after[W];Back route[M][W];Band(){RNG gen(212733)Zi Z3&x:Wl)x=gen.Y3();}Za w Y2 Zh{Zj e=Zl[a][b];Zd(e&Xl*V3-(e Jn*Ku;}Yr prepare(Yt,X8,Zc l,Zc r,Ys T7){Hd=Uu;V3=Yh*Kl;Zc m=0;Wg(own,N,-1)Yx i=l;i<r;Ya j=Bb;Y7 j<r&&!brk[j-1])++j;Job&z=Kb[m++];z.at=i;z.to=j;i=j;}Uq=m;if(T7)Tg(Kb,Kb+m);po[0]=pp[0]=pi[0]=0;Z9<m;i++La&z=Kb[i]Y8 a=z.at,b=z.to;Zc low=0,Hc=N;Wq Qy=X2;own[u]=i;low=Xi low,Kg-k+a);Hc=Yy Hc,Qo-k+a);}z.Wu=b-a;z.early=T7?r-Hc-z.Wu:low-l;z.late=T7?r-low-z.Wu:Hc-l;z.o=Ut;z.p=Uy Zr T7)Qm
(z.o,z.p);z.Q9=Z4[T7?b-1:a];z.X0=Z4[T7?a:b-1];po[Bb]=po[i]+z.o;pp[Bb]=pp[i]+z.p;pi[Bb]=pi[i]+z.Wu;Jb[i]=i;}sort(Jb,Jb+m,L2){Zd Kb[i].late<Kb[j].late;});Z9<m;i++)Kb[Jb[i]].Zz=i;Zc Vt=l?Z4[l-1]:N,Y3=r<N?Z4[r]:N;Kb[m].X0=T7?Y3:Vt;Kb[m].Q9=T7?Vt:Y3;Z3 arc=[&]Y2{Zd T7?w(b,a):w(Qq;}Yx Ui<=m;a++Qy=Kb[a].X0,b=a==m?0:a+1,v=Kb[b].Q9;Za z=arc(Jk;Q7[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(T7?T8[u]-res[v]:res[u]-T8[v]))+alpha0*(T7?T8[u]:res[u]));}Z9<=m;i++){Job&d=Kb[i];d.pref={};d.V7={}Zr i<m)V9=d.at;k<d.to;k++Jx=X2 Yx a:(T7?K3[v]:Vz)H4 own[a]>=0&&own[a]!=i)d.V7.mark(own[a]);}Za Qk[K]Y8 nn=0,ind[K]Y8 k=i==m?0:Bb;Xs<=m;j++Qh Vk=arc(d.X0,Kb[j].Q9)-Q7[j]+share[j?j-1:m]-share[i];Xo[L1=Vk/Hd;if(Vl&&j!=m&&j!=i&&j!=k Qh ns=T7?Ka(Kb[j].Q9,d.X0):Ka(d.X0,Kb[j].Q9)Zr ns>0.01)Vk+=0.12*Hd*ns;Ve j==m||j==i||j==k Uh z=Vk-disp*Hd*(.014*abs(pi[k]-pi[j])+.2*Yy 4,Xi{0,Kb[j].early-pi[k],pi[k]-Kb[j].late}))Lo nn==degree&&Qk[nn-1]>=z Xv t=Yy nn,degree-1);Y7 t&&Qk[t-1]<z)Qk[t]=Qk[t-1],ind[t]=ind[t-1],--t;Qk[t]=z;ind[t]=j;nn=Yy nn+1,degree);}Xs<nn;j++)d.pref.mark(ind[j]);}}Yr scan(Zk,X8,Zc l,Zc r,Ys T7,Za Tj){prepare(s,Va,l,r,T7)Y8 m=Uq;Line*x=Xz,*y=after;x[0]={Y5(m),Y5(m),0,m,0,0}Y8 n=1,Z1=-1,ix=Ts Hc=1.e-12,low=-1.;Zc owner=0,id0=-1;Za ev=fee*Hd*(.4+1.2*Qi),eta=noise*Hd*1.7*Qi Vh inv=Qc*Xm/Hd;ev/=Hd;eta/=Hd;Z9<4096;i++)noise0[i]=eta*shock[Vy Vo];Ym<m&&n;k++Y4!(k&3)&&Zn>Tj)Xg Zc num=0;He++Y8 counts[256]={}Vh floor=low-margin;Km suffix={~Y5(k+1).a&Y5(m).a,~Y5(k+1).b&Y5(m).b}Yx j=0;j<n;j++La&t=x[j];Km a=t.rem;Zc w=Jb[t.due.W0()],expires=Kb[w].late,at=t.tm;if(expires<at Xv v=t.X0;Km heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Y8 gaps=heads.Y0();Km Kw=(heads|Kb[v].pref)&a;Zc base=heads.W0(Lo base+1<m&&a.has(base+1))Kw.mark(base+1)Zr expires==at)Kw={},Kw.mark(w);Y7 Kw Ya i=Kw.pop();Z3&z=Kb[i]Zr z.early>at||z.late<at||(i!=w&&expires<at+z.Wu)||(z.V7&a)Xv g=gaps+Zc(i&&a.has(i-1))+Zc(a.has(Bb))-1;if(g>cap)Zf ll C=0;if(i!=base){Km b=a&Y5(i);Y7 b Qy=b.W0()Y8 e;if(u<64){U64 U7=(~b.a)&(Hl<<u)Zr U7){e=Xn(U7);b.a&=(Hl<<e)Tt{e=64;b.a=0;}}Vj{U64 U7=(~b.b)&(Hl<<(u-64));e=64+Xn(U7);b.b&=(Hl<<(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Za d=t.Xo+Xo[v][i]-C*inv;Km tail=a;tail.del(i)Zr tail.a==suffix.a&&tail.b==suffix.b Qh Xb=d+Xo[i][W6 Zr Xb>Hc)Hc=Xb,Z1=k,owner=j,id0=i;}Z0 h=t.hash^Wl[i]Y8 b=(h+Wl[i]*13585u)H9;Za fit=d-ev*g+noise0[Vy&4095]Zr fit<floor&&n>Yw/2&&h!=0 Xv e;if(tab[b]==He&&pool[loc[b]].code==h&&pool[loc[b]].Kb==i){e=loc[b]Zr d<=pool[e].raw)Zf counts[cutbin[e]]--Tt tab[b]=He,loc[b]=e=num++Y8 bin=84+Zc(Um(fit-low)*bins,-84.,171.));counts[bin]++;cutbin[e]=bin;pool[e]={d,fit,h,j,(J8)i};}}Zc cap=Yw,Hf=255;Y7 Hf>0&&cap>counts[Hf])cap-=counts[Hf--]Zr num>=Yw)low+=(Hf-84)/bins;Vj low=Xi-2.5,low-.2);n Q1 Ui<num&&n<Yw;a++Ya b=cutbin[a]Zr b<Hf||(b==Hf&&--cap<0)Xv j=n++;Z3&c=pool[a]Y8 i=c.Kb;Z3&z=Kb[i];Z3&t=y[j];t=x[c.src];route[k][j]={(J8)c.src,(J8)i};t.Xo=c.raw;t.rem.del(i);t.due.del(z.Zz);t.tm+=z.Wu;t.X0=i;t.hash=c.code;}Qm(x,y);Ve Z1>=0 Ya ids[M];ids[Z1]=id0;ix=owner;V9=Z1-1;k>=0;k--La z=route[k][ix];ids[k]=z.Kb;ix=z.father;}Z3 p=Z4;Zc a=T7?r-pi[Z1+1]:l;Ym<=Z1;k++La&z=Kb[ids[T7?Z1-k:k]]Yx j=z.at;j<z.to;j++)p[a++]=Z4[j];Ve!X3(p))Zd;if(V1>B)Qc=Yy 32.,Qc*1.35);Vj{Qc=Xi 1.,Qc*.91)Zr scoreF(p)>s.F()+1.e-12)s.W2 p),Yl}}}Yr apply(Zk,X8,Za Tj){Y7 Zn<Tj La[l,r]=select(s,Va)Y8 a=r-l;scan(s,Va,l,l+a,Zu(2),Tj);}}};Yc polish(Zk,Hk){Z7>firstSucc(N),lastPred(N);Ys Hg=Hj Y7 Hg Bc){Hg=Zs Zb
Ui<N Bc;a++)Zb Wu=1;Wu<=4;Wu++)Zb dir=0;dir<2;dir++)Zb d=1;d<N;d++){Ug m;Xx=0;if(dir==0){T2=a+Wu;Ub=Jh+d-1 Tt{Jh=a;Ub=a+Wu-1;Ud=a-d;Ve Ud<0||Ub>=N||Jh>Ub)Xg Ws Zr Uj,1)>Wj&&Q8(W7){Vp;Hg=Hj}Ve Zn>=Zz)Xg U4 Ya fs=N,lp=-1;Zb v:K3[Uw]])fs=Yy fs,Vx)Yx u:V7[Uw]])lp=Xi lp,Kq);firstSucc[i]=fs;lastPred[i]=lp;}Zb Ui+2<N Bc;++a Ya x=Z4[a],cMax=Yy{Hn,hi[x],firstSucc[a]-1})Yx c=a+2;c<=cMax;++c Ya y=Z4[c]Zr lo[y]>a||lastPred[c]>=a)Zf Ug m{};Xx=1;T2=-1;Ub=c;deltaSwap(W7 Zr Uj,1)>Wj&&Tc(W7){Vp;Hg=Hj Xg}}}}Yl}Yc considerRoute(Zp&Qd,Qz&Wk){Zp Qe;Qe.W2 Wk);Ys improves=Qd.Xb>B?Qe.Xb<Qd.Xb:Qe.Xb<=B&&Qe.F()>Qd.F()+Wj;if(improves&&X3(Wk)){Qd=Lt(Qe);Yv(Qd);}}Yc mergeChains(Zk,X8,Zc X1,Zc Xf,Za Hh){Yq Chain{Z7>jobs,required;Zg<ll>We{0};}Ur[2];Z7>color(N,-1),Qk(N,0)Y8 X4=0;V4 run=1+Zu(6)Yx k=X1;k<Xf;Ya Tj=Yy Xf,k+1+Zu(run))Zi;k<Tj;++k Jx=X2;Chain&c=Ur[X4];color[v]=X4;c Qg.Kz;Qk[v]=Zc(c Qg Yi);c.We.Zm c.We.Hm+Kp);}X4^=1;Ve T3.Xc)Zd;Zb d=0;d<2;++d)Zb v:Ur[d]Qg Ya need Q1 u:Vz)if(color[u]==1-d)need=Xi need,Qk[u]);Ur[d].required.Zm need);}V4 n0=Ur[0]Qg Yi,n1=T3 Yi,Tn=2*(n1+1);X9 Xk=-1e100;Ls>dp((n0+1)*Tn,Xk);Zg<Z0 char>Qw(dp Yi,0);V4 Vt=Uv(X1-1),after=Uv(Xf);X9 gainWeight=V0 s.G);Z3 arc=Vn u,W8 gainWeight*sv(Jk V6(Jk;};dp[0]=dp[1]=0;Z9<=n0;++i)Xs<=n1;++j Ya Wf=i*Tn+2*j,k=X1+i+j;if(dp[Wf]==Xk&&dp[Wf+1]==Xk Xv prev0=i?Ur[0]Qg[i-1]:Vt,prev1=j?T3[j-1]:Vt;ll Lg=L0+Yn[X1]+Ur[0].We[i]+Ur[1].We[j]Yx d=0;d<2;++d Ya h=d?j:i,other=d?i:j;Zh Chain&c=Ur[d]Zr h==Zc(c Qg Yi)||c.required[h]>other Xv v=c Qg[h]Zr k<Vu||k>Vm Uh f0=dp[Wf]+arc(prev0,v),f1=dp[Wf+1]+arc(prev1,v)Y8 dest=d?Wf+3:Wf+Tn;dp[Lr=Xi f0,f1)-Hh*Za(Lg*Vv)/B;Qw[Lr=f1>f0;}}Zc i=n0,j=n1,off=i*Tn+2*j;Zc d=dp[off+1]+arc(T3.Hm,after)>dp[off]+arc(Ur[0]Qg.Hm,after);Z7>p=Z4;V9=Xf-1;k>=X1;--k Ya Qn=Qw[i*Tn+2*j+d];Ko=d?T3[--j]:Ur[0]Qg[--i];d=Qn;}Un;}Yc Hi(Zk,X8,Zc Yw,Zc maxRun,Za Hh,Hk){Yq Unit{Zc begin,end,earliest,latest;ll We,Zy;};Zg<Unit>Uq;Z7>owner(N)Uf Ya b=Yy N,a+1+Zu(maxRun));Unit u{a,b,0,N,Ut,Uy}Yx h=a;h<b;++h Jx=Z4[h];owner[v]=Uq Yi;u.earliest=Xi u.earliest,Vu-(h-a));u.latest=Yy u.latest,Vm-(h-a));}Uq.Zm u);a=b;}V4 n=Uq Yi;Yw=Yy Yw,n);V4 masks=1<<(Yw-1),Jt=2*Yw,Wz=masks*Jt;X9 Xk=-1e100;Z7>needed(n*Yw,0)Yx Xz=0;Xz<n;++Xz)Zb t=0;t<Yw&&Xz+t<n;++t){Zh Unit&u=Uq[Xz+t]Yx h=u.begin;h<u.end;++h)Zb p:V7[Z4[h]]Ya idx=owner[p]Zr idx>=Xz&&idx!=Xz+t)needed[Xz*Yw+t]|=1<<(idx-Xz);}}X9 V3=V0 s.G);Ls>link(n*(4*Yw+1))Yx Ui<n;++a)Zb b=Tq,a-2*Yw);b<Yy n,a+2*Yw+1);++b Ya x=Z4[Uq[a].end-1],y=Z4[Uq[b].begin];link[a*(4*Yw+1)+2*Yw+b-a]=V3*sv(x,y)V6(x,y);}Ls>dp(Wz,Xk),Y3(Wz);Zg<Z0 J8>back((n+1)*Wz);Z7>Y0(masks),advance(1<<Yw)Yx m=1;m<masks;++m)Y0[m]=Y0[m>>1]+(m&1)Yx m=1;m<(1<<Yw);++m)advance[m]=(m&1)?1+advance[m>>1]:0;dp[Yw-1]Q1 Jc=0;Jc<n;++Jc Y4(Jc&7)H8&&J0;fill(Y3.Yk,Y3.Qp,Xk)Yx m=0;m<masks;++m Ya Xz=Jc-Y0[m]Zr Xz<0||Xz>=n Xv Jd=m<<1;if(n-Xz<Yw&&(Jd>>(n-Xz))Xv Ww=Uq[Xz].begin;ll Lg=L0+Yn[Ww]Yx U7=Jd;U7;U7&=U7-1){Zh Z3&u=Uq[Xz+Xt(U7)];Ww+=u.end-u.begin;Lg+=u.We Wv Ju=((1<<Yy Yw,n-Xz))-1)&~Jd Zi;Ju;Ju&=Ju-1 Ya t=Xt(Ju),b=Xz+t Zr(needed[Xz*Yw+t]&~Jd)||Ww<Uq[b].earliest||Ww>Uq[b].latest Xv combined=Jd|(1<<t),Ja=advance[combined],dest=(combined>>(Ja+1))*Jt+Yw+t-Ja;Za Z1=Xk;Zc Q7 Q1 z=0;z<Jt;++z Qh Qu=dp[m*Jt+z]Zr Qu==Xk Xv a=Xz+z-Yw;if(a>=0)Qu+=link[a*(4*Yw+1)+2*Yw+b-a]Zr Qu>Z1){Z1=Qu;Q7=m*Jt+z;}Ve Z1==Xk)Zf Z1-=Hh*Za(Lg*Uq[b].Zy)/B;if(Z1>Y3[Lr){Y3[Lr=Z1;back[(Jc+1)*Wz+Lr=Q7;}}}dp.Qm(Y3)Wv z=max_element(dp.Yk,dp.Yk+Jt)-dp.Yk Zr dp[z]==Xk)Zd;Z7>p(N)Y8
end=N;Zb Jc=n;Jc>0;--Jc Ya Xz=Jc-Y0[z/Jt],idx=Xz+z%Jt-Yw;Zh Z3&u=Uq[idx];end-=u.end-u.begin;copy(Lv+u.begin,Lv+u.end,p.Yk+end);z=back[Jc*Wz+z];}Un;}Yc exactBudget(Zk Y4 N>18||Lb<=B)Zd;T6,L0),Z1(W1,B+1);Zg<Z0 char>Qw(W1);Z7>need(N,0)Jj)Zb p:Vz)Jl|=1<<p;Z1[0]Q1 Vq=0;Vq<W1;++Vq Y4 Vq)Lg[Vq]=Lg[Vq&(Vq-1)]+O[Xt(Vq)]Zr Z1[Vq]>B Xv Ww=Qx(Vq)Yx X1=(W1-1)^Vq;X1;X1&=X1-1 Jx=Xt(X1)Zr(Jl&~Vq)||Ww<Vu||Ww>Vm)Zf ll Xb=Z1[Vq]+Lg[Vq]*Wt Y8 dest=Vq|Bd Zr Xb<Z1[Lr){Z1[Lr=Xb;Qw[Lr=v;}}Ve Z1.Hm<=B){Z7>p(N)Y8 Vq=W1-1;V9=Hn;k>=0;--k){Ko=Qw[Vq];Vq^=1<<Ko;}s.W2 p);Yl}}Yc exactBitmaskDP(Zk,Hk Y4 N<2||N>15||J0;T6,L0)Yx m=1;m<W1;++m)Lg[m]=Lg[m&(m-1)]+O[Xt(m)];Z7>need(N,0)Jj)Zb u:Vz)Jl|=1<<u;Z3 Jm>{X9 NEG=-1e100;Ls>dp(Zq)W1*N,NEG);Zg<uint8_t>par(Zq)W1*N,255)Vh cw=Zy*Xm;Ke H4!Jl&&Vu==0)dp[Zq)Bd*N+v]=-cw*(Za)(L0*Wt)Yx m=1;m<W1;++m Y4(m&1023)H8&&J0{}Y8 Ww=Qx(m)Zr Ww>=N)Zf ll c=Lg[m];X9*Ql=&dp[Zq)m*N]Yx U7=((W1-1)^m);U7;U7&=U7-1 Jx=Xt(U7)Zr(Jl&~m)||Ww<Vu||Ww>Vm Uh costTerm=cw*(Za)(c*Wt),J5=NEG;Zc bestU=-1;Zb ub=m;ub;ub&=ub-1 Qy=Xt(ub)Vh Qu=Ql[u]Zr Qu<=-1e90 Uh nv=Qu+V3*sv(Jk V6(Jk-costTerm;if(nv>J5){J5=nv;bestU=u;}Ve bestU>=0){Zw idx=Zq)(m|Bd)*N+v;if(J5>dp[idx]){dp[idx]=J5;par[idx]=(uint8_t)bestU;}}}}Zc bestLast=-1;Za bestVal=NEG;Ke Qh Qu=dp[Zq)(W1-1)*N+v]Zr Qu>bestVal){bestVal=Qu;bestLast=v;}Ve bestLast<0)Zd{};Z7>p(N)Y8 m=W1-1,Wr=bestLast;V9=Hn;k>=0;--k){Ko=Wr;Zc Qn=par[Zq)m*N+Wr];m^=(1<<Wr);Wr=Qn;}Zd p;}Vh Zy=V2;Zb iter=0;iter<5 Bc;++iter Qh V3=V0(Xa?s.G:Jq.G));Z3 p=Q3=V1;Lf,0.5*(V2+Zy));}}Kd smallSearch(Zk,Hk){Z7>Wk(N),need(N)Jj)Zb u:Vz)Jl|=1<<u;Z0 visits=0;Ys stopped=Zs Z3 dfs=[&](Z3&&self,Zc k,Zc Vq,ll Lg,ll Xb,Za g,Za e)->Yr{if((++visits&4095)H8&&Zn>=Zz)stopped=Hj if(stopped||Xb>B)Zd;if(k==N Qh f=logq(g)-Za(Xb)/B-0.002*e;if(f>U8){s.W2 Wk);Yl}Zd;}Ke H4!(Vq&Bd)&&Vm<k)Zd;Ke Y4(Vq&Bd)||(Jl&~Vq)||Vu>k Xv X0=k?Wk[k-1]:-1;Wk[k]=v;self(self,k+1,Vq|Bd,Lg+Kp,Xb+Vv*Lg+POUT[v]*Kp,g+sv(X0,v),e+rv(X0,v));}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;}Yc exactWindowDP(Zk,Hk Y4 N<=15||J0;Zg<Z7>>C(N+1);Zg<ll>forcedO(N+1,L0)Y8 maxC=0;Ym<=Hs){Ke Y4 Vm<k)forcedO[k]+=Kp;Yz Vu<k&&Vm>=k)C[k].Kz;}maxC=Xi maxC,Wp C[k]Yi)Zr maxC>20)Zd;}Zg<Z7>>bitOf(N+1,Z7>(N,-1));Ym<=Hs)Zb Hw<Wp C[k]Yi;++b)Hu[C[k][b]]=b;Z3 Jm>{Yq St{Zj Vq;X5 X0;Za Qu;Zc Qw;};Zg<Zg<pair<X5,X5>>>Hb(N+1);Zg<Zg<St>>lay(2);lay[0].Zm{0u,-1,0.0,-1});Ua HSIZE=1<<20,MAX_ST=24000;Zg<Zv>hkey(HSIZE,Hl);Z7>hval(HSIZE,-1),To;To.reserve(16384);Ym<Hs Y4(k&7)H8&&J0{}Y8 mustBitMask=0,Jv=-1;Z7>elig;Ke)if(Vu<=k&&Vm>=k){elig.Kz Zr Vm==k Y4 Hu[v]>=0)mustBitMask|=1<<Hu[v];Vj Jv=v;}}Zc szK=Wp C[k]Yi,nextBit[22]Yx Hw<szK;++b)nextBit[b]=bitOf[W6[C[k][b]];Yq EI{Zc v,ob,nb;Zj preq;};Zg<EI>einf;Zb v:elig){Ys blk=Zs Zj preq Q1 u:Vz Y4 Qo<k Xv bu=Hu[u]Zr bu>=0)preq|=1u<<bu;Vj{blk=Hj Xg}Ve!blk)einf.Zm{v,Hu[v],bitOf[W6[v],preq});}Z3&curL=lay[k&1];Z3&Jw=lay[!(k&1)];Jw.clear()Yx Ww:To){hkey[Ww]=Hl;hval[Ww]=-1;}To.clear()Yx si=0;si<Wp curL Yi;++si){Zh St&st=curL[si];Zj missM=Ky mustBitMask&~st.Vq;Zc nMiss=Qx(missM)+(Jv>=0?1:0)Zr nMiss>1)Zf ll Lg=forcedO[k];Zj mm=st.Vq,proj=0;Y7 mm Ya b=Xt(mm);mm&=mm-1;Lg+=O[C[k][b]]Y8 nb=nextBit[b]Zr nb>=0)proj|=1u<<nb;}for(Zh Z3&ei:einf Jx=ei.v;if(ei.ob>=0&&((st.Vq>>ei.ob)&1u)Tz nMiss==1 Y4 Jv>=0 Y4 v!=Jv)Zf}Yz ei.ob<0||!((missM>>ei.ob)&1u))Zf Ve(ei.preq&~st.Vq)!=0)Zf Zj nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Vh lk=st.X0>=0?(V3*sv(st.X0,v)V6(st.X0,v)):0.0;Za nv=st.Qu+lk-Zy*Za(Lg*Wt)*Xm;Zv Wl=((Zv)nm<<10)|(Zv)(v+1)Y8 h=Jf Wl*0x9e3779b97f4a7c15ULL
)>>(64-20));Y7 hkey[h]!=Hl&&hkey[h]!=Wl)h=(h+1)&(HSIZE-1)Zr hkey[h]==Hl){hkey[h]=Wl;hval[h]=Wp Jw Yi;To.Zm h);Jw.Zm{nm,(X5)v,nv,si})Tt{Zc ix=hval[h]Zr nv>Jw[ix].Qu){Jw[ix].Qu=nv;Jw[ix].Qw=si;}}}Ve Jw.Xc)Zd{}Zr Jw Yi>MAX_ST){J7(Jw.Yk,Jw.Yk+MAX_ST,Jw.Qp,[](Zh St&a,Zh St&b){Zd a.Qu>b.Qu;});Jw.U6(MAX_ST);}Hb[W6.reserve(Jw Yi)Zi Z3&v:Jw)Hb[W6.emplace_back(v.X0,v.Qw);}Z3&fin=lay[N&1]Zr fin.Xc)Zd{}Y8 bi Q1 i=1;i<Wp fin Yi;++i)if(fin[i].Qu>fin[bi].Qu)bi=i;Z7>ord(N)Y8 ci=bi;V9=N;k>=1;--k){ord[k-1]=Hb[k][ci].W0;ci=Hb[k][ci].Xw;}Zd ord;}Vh Zy=V2;Zb it=0;it<5 Bc;++it Qh V3=V0(Xa?s.G:Jq.G));Z3 p=Q3=V1 Vh prevBest=U8;Lf,0.5*(V2+Zy));Yz it>=1&&fabs(U8-prevBest)<Wj)Xg}}Zc main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;X9 TL=atof(envs("ROUTE_TL","4.75"));RNG Va(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);readAll();N=Wp Xu;L0=Xu;B=Xu;Qv.U6(N);O.U6(N);L6.U6(N);POUT.U6(N);Qsum=0;Ue){Qv[i]=readReal();O[i]=Xu;L6[i]=Xu;POUT[i]=Xu;Qsum+=Qv[i];anchorCost+=L6[i]*L0+O[i]*POUT[i];}SR.assign(Zq)N*N,0)Ki<Zq)N*N;i++)SR[i]=Yy readMilli(),100000u)Ki<Zq)N*N;i++)SR[i]|=Yy readMilli(),1000u)<<17;Zc M=Wp Xu;K3.W4,{});V7.W4,{})Yx e=0;e<M;e++Qy=Wp Xu-1,v=Wp Xu-1;K3[u].Kz;Vz.Zm u);}lo.U6(N);hi.U6(N);Ue){lo[i]=Wp Xu-1;hi[i]=Wp Xu-1;}U=Qsum+100.0*(Hn);Xm=V2/(Za)B;propagateWindows();Ue)data0[i]={Zc(O Ly,Lz}Vh maxRowS Q1 Ui<N;a++Qh m Q1 Hw<N;b++)m=Xi m,sv(Qq);maxRowS+=m;}Tb=Xi V2,Qsum+0.7*maxRowS);toll=.15;slotPrices();K8(V2/Tb);U0;Zg<pair<string,Z7>>>Q5;Z7>edf=Kx[](Zc,W8 Vs(v);}Lo edf.Xc||!X3(edf)){V5 none(N,0);edf.clear();edfFrom(none,0,&edf);}Q5.Zm{"edf",edf}Lo N>1)Q5.Zm{"sidney",Q4(sidneyOrder(Yy TL*0.14,Zn+0.55)))}Lo N>1)Q5.Zm{"nn",Kx[](Zc X0,W8 X0<0?1e-9*Vs(v):wEdge(X0,v);})})Vh Qs=0;if(N>1&&N<=600)Q5.Zm{"cc",Q4(cycleCoverPath(Qs))}Lo N>10)jointSeeds(Q5,Va,TL*0.13);Zp Wr;Ys have=Zs Za bestSeedF=-Z8;ll Wh=numeric_limits<ll>::Xi)Zi Z3&[name,p]:Q5 Y4!X3(p))Zf ll c=V1 Vh f=scoreF(p);Ys better=!have||(c<=B&&(Wh>B||f>bestSeedF))||(c>B&&Wh>B&&c<Wh)Zr better){Wr.W2 p);have=Hj bestSeedF=f;Wh=c;}Ve!have Y4!X3(edf))Zd 1;Wr.W2 edf);}Yv(Wr);Ys exact=N<=10&&smallSearch(Wr,TL*0.8)Zr N>=2&&!exact){exactBudget(Wr)Zr N<=15)exactBitmaskDP(Be 0.30,Zn+0.6));Vj exactWindowDP(Be 0.25,Zn+0.45)Lo Wr.Xb>B){Hi(Wr,Va,7,1,1e10,TL*0.2)Yx Jp=0;Jp<8&&Wr.Xb>B&&Zn<TL*0.18;++Jp)mergeChains(Wr,Va,0,N,1e6)Yx restart=0;Wr.Xb>B&&Zn<TL*0.96;++restart){Zp Tp=Wr;if(restart%3==1){Zh Z3&p=Q5[Zu(Q5 Yi)].Xw;if(X3(p))Tp.W2 p);}budgetPhase(Tp,Va,Yy TL*0.96,Zn+TL*0.065)Lo Tp.Xb<Wr.Xb)Wr=Lt(Tp)Zr Wr.Xb>B)Hi(Wr,Va,7,1+Zu(5),1e10,TL*0.96);}}Yv(Wr);{Zc mobility=0;U4)mobility+=hi[i]-lo[i]Vh cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;Za cut=TL*(N<50?.962:cutoff),t0=Zn;anneal(Wr,Va,t0+0.22*(cut-t0),.95);Wr=Xa?Wr:Jq;anneal(Wr,Va,cut,.7);Wr=Xa?Wr:Jq;if(N>=50&&!Xa Qh tm=Zn Zr Hp)net.solve(Be.945,tm+TL*0.05));buildNetEdges()Vh preBF=U8;Ze Band w;w.apply(Wr,Va,TL*.98)Zr Hp&&U8>preBF+Wj&&Zn<TL*.990){Wr=Jq;net.solve(Be.992,Zn+TL*0.015),Tq,Hp-960));}}}Zp s=Xa?Wr:Jq;polish(s,TL*0.994)Zr!Xa&&Zn<TL){s=Jq;polish(s,TL);}}Qz&out=Xa?Wr.p:Jq.p;string buf Qj){buf+=to_string(out[mirrored?Hn-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;}
