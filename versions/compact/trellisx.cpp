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
#define Va rng.Y3()
#define Vb rng
#define Vc total
#define Vd iters
#define Ve }if(
#define Vf 131071)
#define Vg scale
#define Vh Ze Za
#define Vi ;Za
#define Vj Ze Zc
#define Vk else
#define Vl delta
#define Vm netEdgeTotal
#define Vn hi[v]
#define Vo [&](Zc
#define Vp &65535
#define Vq applyMove(s,m)
#define Vr mask
#define Vs >>17)
#define Vt smithRatio
#define Vu before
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
#define U5 Vx v++)if(rem[v]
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
#define Wr deltaBlock(s,m)
#define Ws Vw+O[v]*POUT[v]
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
#define W4 Zo::Xe
#define W5 k+1]
#define W6 s,m)
#define W7 Zc v){Zd
#define W8 Xb+=m.dC;s.Gi+=m.Uo)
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
#define Jz s,Vb,m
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
#define Ke Vx++v
#define Kf Zh{Zd
#define Kg net.n
#define Kh lo[u]
#define Ki r.Y3()
#define Kj Zi Zw i=0;i
#define Kk ;Zh Zj M=0x1FFFFu;Je=Jf n1&M)
#define Kl 56&15)<activeP&&na)u=active[(
#define Km .001
#define Kn Mask
#define Ko m.dC
#define Kp p[k]
#define Kq O[v]
#define Kr Yg[u]
#define Ks y==x||y==x+1)Yb
#define Kt Y2{Zd(a<0||b<0)
#define Ku changed
#define Kv .000002
#define Kw ranking
#define Kx choices
#define Ky scheduleBy(
#define Kz (Zj)
#define K0 Zm v)
#define K1 Zk,Zo&w
#define K2 Xj.Y3[u][
#define K3 Zy=Yy 1e6,Zy*2.5+0.5);Yz Zy
#define K4 succ
#define K5 flow
#define K6 remCount
#define K7 lambda
#define K8 precedenceSwap
#define K9 edgePrices
#define Ha credit
#define Hb gain
#define Hc trace
#define Hd high
#define He unit
#define Hf generation
#define Hg minbin
#define Hh improved
#define Hi costWeight
#define Hj frontierSearch
#define Hk true;
#define Hl Za Zz
#define Hm ~0ULL
#define Hn back()
#define Ho N-1
#define Hp template<class
#define Hq Xr&&Zt
#define Hr Qt.Vc
#define Hs N;++k
#define Ht crossed[u]
#define Hu bitOf[k]
#define Hv pair<Zc,Zc
#define Hw b=0;b
#define Hx temp+(b-a)
#define Hy Ya p1=Ud,p2=Ub
#define Hz Ug m Zr!propose(Jz)Uh d=Uj
#define H0 Za)Gi*0.001;E=(Za)Ei*0.001
#define H1 ;Jg=Jf n1 Vs+(n2 Vs+(n3 Vs
#define H2 Jg+=Jf t Vs+(z Vs)-Jf l Vs
#define H3 Wm>=0?Wm:coins[Va&4095]/U9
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
#define Lf Un Zr c>B)K3>V2)Zy=Xi V2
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
#define Lx net.solve
#define Ly tableQ[u]
#define Lz [i])
#define L1 i][j]
#define L2 Vo i,Zc j
#define L3 -Jf o1 Vs+(o2 Vs+(o3 Vs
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
#define Tt ;}Vk
#define Tu Ub+1
#define Tv tax[Wi
#define Tw Zc(L6 Lz,X5(lo Lz,X5(hi Lz
#define Tx Jh-Ud,y=Tu-Jh,t Yj Zr x
#define Ty .002*rv
#define Tz Yy TL*
#define T1 minv[j]
#define T2 )Zf if(
#define T3 invQ[v]
#define T4 Ud=a;Jh
#define T5 Ur[1]Qg
#define T6 w[Zq)a*n+nxt
#define T7 Ya L5[j]+sh));mx=Xi mx
#define T8 V4 W0=1<<N;Zg<ll>Lg(W0
#define T9 rev
#define Ba bid
#define Bb gap
Yq RNG{Zv s;explicit RNG(Zv x):s(x?x:88172645463325252ULL){}Zv Y3(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Za uni(){Zd(Y3()>>11)*(V2/9007199254740992.0)Wu Z2(Zc n){Zd Wp(((Y3()W2*(Zv)Kz n)W2;}};Ze Zh char*envs(Zh char*k,Zh char*d){Zh char*v=getenv(k);Zd v?v:d;}Ze V5 IN;Ze Zw IP=0;Yc readAll(){IN.U6(1<<22);Zw Wt=0 Zi;;Y4 Wt==IN Yi)IN.U6(IN Yi*2);Zw r=fread(IN.data()+Wt,1,IN Yi-Wt,stdin)Zr r==0)Xg Wt+=r;}IN.U6(Wt);IN.Zm 0);}Yc skipWs(){Y7 IN[IP]&&(U2' '||U2'\n'||U2'\r'||U2'\t'||U2'\v'||U2'\f'))IP++;}Ze ll Xu{skipWs();ll J2+Uk;Zd v;}Ze Zj readMilli(){skipWs();Zj J2+Kz Uk;v*=1000;if(U2'.'){IP++;Zj Vg=100;Y6'9'){v+=Vg*Kz Uk;Vg/=10;}}Zd v;}Vh readReal(){skipWs()Vi J2+Uk Zr U2'.'){IP++Vi f=0.1;Y6'9'){v+=Uk*f;f*=0.1;}}Zd v;}Vj N;Ze ll L0,B;Ze Ls>Qv;Ze Zg<ll>O,L6,POUT;Ze Zg<Zj>SR;Ze Zg<Z7>>K4,V7;Kc>lo,hi;Vh Qsum,U;Z6 Zj sr Kt?0u:SR[Zq)a*N+b];}Lp sv Kt?0.0:(Za)(SR[Zq)a*N+b]&0x1FFFFu)*0.001;}Lp rv Kt?0.0:(Za)(SR[Zq)a*N+b]Vs*0.001;}Lp logq(Za G){Zd U==0?0.0:log(Xi Qsum+G,Wj));}Vh Xm=V2;Lp dlogqFast(Za G,Za invQG,Za dG Y4 U==0)Zd 0.0;if(invQG>V2||Qsum+G+dG<V2)Zd Tr+dG)-Tr)Vi x=dG*invQG;if(x>=0.05||x<=-0.05)Zd Tr+dG)-Tr);Zd x*(V2-x*(0.5-x*(V2/3.0-x*0.25)));}Lp fastAccept(Za z Qh zc=z>-20.0?z:-20.0;zc=zc<0.0?zc:0.0;int32_t U7=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Qr(&r,&U7,sizeof r)Vi v=z>-20.0?(Za)r:0.0;Zd z>=0.0?V2:v;}Kd mirrored;Ze ll anchorCost;Ze ll fullCost(Qz&p){ll Lg=0,c=anchorCost;Zb a:p){c+=L6[a]*Lg;Lg+=O[a];}Zd c;}Yc fullGEi(Qz&p,ll&Gi,ll&Ei){Gi=Ei=0;Ym+1<N;k++){Zj v=SR[Zq)Kp*N+p[W5];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Yc fullGE(Qz&p,Za&G,Za&E){ll Gi,Ei;fullGEi(p,Gi,Ei);G=(H0;}Vh scoreF(Qz&p Qh G,E;fullGE(p,G,E);Zd Tr)-(Za)V1/(Za)B-0.002*E;}Kd X3(Qz&p Y4(Zc)p Yi!=N)Yb Z7>Wv(N,-1)Qj Y4 Kp<0||Kp>=N||Wv[Kp]!=-1)Yb Wv[Kp]=k;}Yd{if(Wv[u]<Kh||Wv[u]>Qo)Yb Zb U3)if(Wv[u]>=Wv[v])Yb}Yp}Yq Data{Zc o,p;X5 e,l;};Ze Data data0 Yj;Kc>topo;Vj Lh=0;Ze Zg<Zv>L7,L8;Wo isAnc Y2{Zd(L7[Zq)a*Lh+(b>>6)]>>(b&63))&1ULL;}Wo hasInter Y2{Zh Zv*da=&L8[Zq)a*Lh],*ab=&L7[Zq)b*Lh]Yx w=0;w<Lh;++w)if(da[w]&ab[w])Yp Yb}Wo canBeAdj Y2{Zd a!=b&&!isAnc(Qq&&Xi lo[a]+1,lo[b])<=Yy hi[a]+1,hi[b])&&!hasInter(Qq;}Yc propagateWindows(){Z7>Li(N,0);Yd Zb U3)Li[v]++;topo.clear();Z7>st;Yd if(!Li[u])st.Zm u);Y7!st.Xc Qy=st.Hn;st.pop_back();topo.Zm u)Yx U3 H4--Li[v]H8)st.K0 Wu W=(N+63)/64;Lh=W;Zg<Zv>desc(Zq)N*W,0),anc(Zq)N*W,0)Yx i=Ho;i>=0;i--Qy=topo[i]Yx U3){desc[Zq)u*W+v/64]|=Qf(v%64)Yx w=0;w<W;w++)desc[Zq)u*W+w]|=desc[Zq)v*W+w];}}Ue Jx=topo[i]Yx u:Vz){anc[Zq)v*W+u/64]|=Qf(u%64)Yx w=0;w<W;w++)anc[Zq)v*W+w]|=anc[Zq)u*W+w];}}L7=anc;L8=desc;Z3 members=[&](Zh Zg<Zv>&bs,Zc u){Z7>out;Zb w=0;w<W;w++){Zv x=bs[Zq)u*W+w];Y7 x Ya b=Xn(x);out.Zm w*64+b);x&=x-1;}}Zd out;}Yx round=0;round<4;round++){Ys Ku=Zs Zb i=Ho;i>=0;i--Qy=topo[i];Z7>d=members(desc,u)Zr d.Xc)Zf Z7>hs;Zb v:d)hs.Zm Vn);sort(hs.Yk,hs.Qp)Y8 Z1=Qo Zi Zw k=0;k<hs Yi;k++)Z1=Yy Z1,hs[k]-Wp(k+1)Lo Z1<Qo){Qo=Z1;Ku=Hk}}Ue Jx=topo[i];Z7>a=members(anc,v)Zr a.Xc)Zf Z7>ls;Zb u:a)ls.Zm Kh);sort(ls.rbegin(),ls.rend())Y8 Z1=Vv Zi Zw k=0;k<ls Yi;k++)Z1=Xi Z1,ls[k]+Wp(k+1)Lo Z1>Vv){Vv=Z1;Ku=Hk}Ve!Ku)Xg}}Kd edfFrom(Zh V5&L9,Zc Xy,Z7>*out=nullptr){Z7>Li(N,0);Yd if(!L9[u])Zb U3)Li[v]++;Zg<Z7>>bucket(N+1);priority_queue<Hv>,Zg<Hv>>,greater<Hv>>>ready;Z3 release=Vo v,Zc k Y4 Vv<=k)ready.push({Vn,v});Vk bucket[Vv].K0;};Yd if(!L9[u]&&Li[u]H8)release(u,Xy)Yx k=Xy;k<N;k++){Zb v:bucket[k])ready.push({Vn,v});bucket[k].clear(Lo ready.Xc)Yb Z3[h,v]=ready.top();ready.pop
(Lo h<k)Yb if(out)out->K0 Yx w:K4[v]H4--Li[w]H8)release(w,k+1);}Yp}Hp Priority,class OnPick>Kc>Ta(Priority priority,OnPick onPick){Z7>incoming(N),due(N),Wk;V5 L9(N)Jj){incoming[v]=Vz Yi;++due[Vn];}Ym<Hs Ya Y0=0,cut=k Zi;cut<N;++cut){Y0+=due[cut]Zr Y0>=cut-k+1)Xg}Zc Z1=-1,X0=k?Wk.Hn:-1;Za Xo=-Z8 Jj Y4 L9[v]||incoming[v]||Vv>k||Vn>cut||Vn<k Uh x=priority(X0,v)Zr x>Xo){Z1=v;Xo=x;}Ve Z1<0)Zd{};Wk.Zm Z1);L9[Z1]=1;--due[hi[Z1]]Yx v:K4[Z1])--incoming[v];onPick(Z1);}Zd Wk;}Kc>Ky Zh function<Za(Zc,Zc)>&priority){Zd Ta(priority,[]Wp{});}Kc>Q4(Qz&desired){Z7>Qk(N)Qj)Qk[desired[k]]=k;Zd Ky Vo,W7-(Za)Qk[v];});}Vh Tb=V2;Lp wEdge Y2{Zd sv(Qq-0.002*Tb*rv(Qq;}Vh Vt(W7 Kq==0?1e18:(Za)Vw/(Za)Kq;}Yq Dinic{Yq E{Zc to;Za cap;Zc T9;};Zg<Zg<E>>g;Z7>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Yr add(Zc a,Zc b,Za c){g[a].Zm{b,c,Wp g[b]Yi});g[b].Zm{a,0,Wp g[a]Yi-1});}Ys bfs(Zc s,Zc t){fill(lvl.Yk,lvl.Qp,-1);lvl[s]=0;Z7>q{s}Kj<q Yi;i++)for(Z3&e:g[q[i]]H4 e.cap>Wj&&lvl[e.to]<0){lvl[e.to]=lvl[q[i]]+1;q.Zm e.to);}Zd lvl[t]>=0;}Za dfs(Zc v,Zc t,Za f Y4 v==t)Zd f;Zb&i=it[v];i<Wp g[v]Yi;i++){E&e=g[v][i]Zr e.cap>Wj&&lvl[e.to]==lvl[v]+1 Qh d=dfs(e.to,t,Yy f,e.cap)Lo d>Wj){e.cap-=d;g[e.to][e.T9].cap+=d;Zd d;}}}Zd 0;}Za K5(Zc s,Zc t Qh f=0;Y7 bfs(s,t)){fill(it.Yk,it.Qp,0);Y7 Za d=dfs(s,t,1e300))f+=d;}Zd f;}V5 sourceSide(Zc s){V5 H7(g Yi,0);Z7>q{s};H7[s]=1 Kj<q Yi;i++)for(Z3&e:g[q[i]]H4 e.cap>Wj&&!H7[e.to]){H7[e.to]=1;q.Zm e.to);}Zd H7;}};Kc>smithWithin(Zh V5&inSet){Z7>X1(N,0)Yx Z5 v++H4 inSet[v])Zb u:Vz)if(inSet[u])X1[v]++;priority_queue<pair<Za,Zc>>pq;Vx v++H4 inSet[v]&&!X1[v])pq.push({Vt(v),-v});Z7>out;Y7!pq.Xc Jx=-pq.top().Xw;pq.pop();out.K0 Yx w:K4[v]H4 inSet[w]&&--X1[w]H8)pq.push({Vt(w),-w});}Zd out;}Kc>sidneyOrder(Hl){V5 rem(N,1)Y8 K6=N;Z7>out;Y7 K6>0&&Zn<Zz){Z7>avail;U5){Ys ok=Hk Zb u:Vz)if(rem[u]){ok=Zs Xg}if(ok)avail.K0 Wu zero=-1;Zb v:avail)if(Kq==0){zero=v;Xg}if(zero>=0){out.Zm zero);rem[zero]=0;K6--;Zf}Zc J5=avail[0]Yx v:avail)if(Vt(v)>Vt(J5))J5=v;V5 A(N,0);A[J5]=1;Za K7=Vt(J5),Vg=1;U5)Vg+=Vw+K7*Kq Yx iter=0;iter<40;iter++Ya s=N,t=N+1;Dinic d(N+2)Vi Wv=0;U5 Qh w=Vw-K7*Kq Zr w>0){d.add(s,v,w);Wv+=w;}Yz w<0)d.add(v,t,-w)Yx u:Vz)if(rem[u])d.add(v,u,1e300);}Za f=d.K5(s,t)Zr Wv-f<=1e-9*Vg)Xg V5 X4=d.sourceSide(s),C(N,0)Vi sp=0,so=0;Zc cnt=0;U5&&X4[v]){C[v]=1;sp+=Vw;so+=Kq;cnt++;Ve!cnt||so<=0)Xg Za nl=sp/so;if(nl<=K7*(1+Wj))Xg K7=nl;A=C;}Z7>part=smithWithin(A)Yx v:part){out.K0;rem[v]=0;K6--;}Ve K6>0)Zb v:smithWithin(rem))out.K0;Zd out;}Yc jointSeeds(Zg<pair<string,Z7>>>&Q5,X8,Hl){Zg<ll>extra(N*N),initial(N);Yo++u)Ke){ll inversion=Xi 0LL,Kq*L6[u]-O[u]*Vw);extra[u*N+v]=inversion;initial[v]+=inversion;}X9 prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zi Za Zy:prices Y4 Zn>Zz)Xg Z3 loss=initial;Z3 Xo=Vo X0,W7 wEdge(X0,v)/Tb-Zy*Za(loss[v])/B+0.04*Qi/N;};Z3 picked=Vo u){Ke)loss[v]-=extra[u*N+v];};Z3 Wk=Ta(Xo,picked)Zr X3(Wk))Q5.Zm{"joint",Lt(Wk)});}}Kc>assignment(Zh Ls>&w,Zc n,Za sign){X9 INF=Z8;Ls>u(n+1,0),v(n+1,0),minv(n+1);Z7>p(n+1,0),way(n+1,0);V5 used(n+1)Yx i=1;i<=n;i++){p[0]=i;Zc j0=0;fill(minv.Yk,minv.Qp,INF);fill(used.Yk,used.Qp,0);do{used[j0]=1;Zc i0=p[j0],j1=Ts Vl=INF;X9*Ql=&w[Zq)(i0-1)*n]Yx j=1;j<=n;j++H4!used[j]Qh W9=sign*Ql[j-1]-u[i0]-v[j]Zr W9<T1){T1=W9;way[j]=j0;Ve T1<Vl){Vl=T1;j1=j;}}Xs<=n;j++H4 used[j]){u[p[j]]+=Vl;v[j]-=Vl Tt T1-=Vl;j0=j1;}Y7 p[j0]!=0);do{Zc j1=way[j0];p[j0]=p[j1];j0=j1;}Y7 j0);}Zd p;}Kc>cycleCoverPath(Za&Qs Ya n=N+1;X9 FORBID=-1e7;Ls
>w(Zq)n*n,FORBID)Uf a++)Zb Hw<N;b++Y4!canBeAdj(Qq)Zf w[Zq)a*n+b]=wEdge(Qq;}Vx v++Y4 Vv==0)w[Zq)N*n+v]=0;if(Vn==Ho)w[Zq)v*n+N]=0;}Z3 p=assignment(w,n,-1);Z7>nxt(n)Yx j=1;j<=n;j++)nxt[p[j]-1]=j-1;Qs Q1 Ui<n;a++)Qs+=T6[a]];Z7>cyc(n,-1);Z3 label=[&](){fill(cyc.Yk,cyc.Qp,-1)Y8 c Q1 s=0;s<n;s++H4 cyc[s]<0 Ya x=s;Y7 cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;}Zd c;}Y8 ncyc=label();Y7 ncyc>1 Qh Z1=-Z8;Zc ba=-1,bb=-1;Zb Ui<n;a++Qh wa=T6[a]]Yx b=a+1;b<n;b++H4 cyc[a]!=cyc[b]Qh g=T6[b]]+w[Zq)b*n+nxt[a]]-wa-w[Zq)b*n+nxt[b]]Zr g>Z1){Z1=g;ba=a;bb=b;}}}Qm(nxt[ba],nxt[bb]);ncyc=label();}Z7>path;Zb x=nxt[N];x!=N;x=nxt[x])path.Zm x);Zd path;}Yq Zp{Z7>p,Wv;Zg<ll>PO,PP;ll Xb=0,Gi=0,Ei=Ts G=0,E=0,invQG=V2;Yr syncGE(){G=(H0;invQG=(Qsum+G>=V2)?(V2/(Qsum+G)):2.0;}Yr W1 Qz&perm){p=perm;Wv.W3,0);PO.W3+1,0);PP.W3+1,0);Qa(0,Ho);Xb=V1;fullGEi(p,Gi,Ei);syncGE();}Yr Qa(Zc a,Zc c){V9=a;k<=c;k++){Wv[Kp]=k;PO[W5=PO[k]+O[Kp];PP[W5=PP[k]+L6[Kp];}}Za F()Kf Tr)-(Za)Xb*Xm-0.002*E Wu at(Zc k)Kf(k<0||k>=N)?-1:Kp;}};Yq Ug{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z6 Yr deltaBlock(Yt,Ug&m Xh=Ub;Zc pa=Uv(a-1),x1=Z4[a],xb=Z4[b-1],y1=Z4[b],yc=Z4[c],nc=Uv(c+1);Zj o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Kk+(n2&M)+(n3&M))-Jf o1&M)+(o2&M)+(o3&M))H1)L3);ll OA=Ut,PA=Uy,OB=Yn[c+1]-Yn[b],PB=Yu[c+1]-Yu[b];Ko=OB*PA-OA*PB;}Wo precedenceBlock(H6=c-b+1;if(lenA<=lenB){Wq)Zb y:K4[X2]Ya q=Yg[y]Zr q>=b&&q<=c)Yb}}Vk{V9=b;k<=c;k++)Zb x:V7[X2]Ya q=Yg[x]Zr q>=a&&q<b)Yb}}Yp}Wo feasibleBlock(H6=c-b+1;Wq)if(k+lenB>hi[X2])Yb V9=b;k<=c;k++H4 k-lenA<lo[X2])Yb Zd Y1,m);}Z6 Yr applyBlock(Yf Ya*p=Jy+Ud,x=Tx<y){Qr(t,p,Y9*x)Q0,p+x,Y9*y);Qr(p+y,t,Y9*x)Tt{Qr(t,p+x,Y9*y)Q0+y,p,Y9*x);Qr(p,t,Y9*y);}s.Qa(Ud,Ub);}Z6 Yr deltaSwap(Yt,Ug&m Hy;Zc J3],a=Uv(p1-1),b=Z4[p1+1],c=Z4[p2-1],d=Uv(p2+1);Zj o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Kk+(n2&M)+(n3&M)+(n4&M))-Jf o1&M)+(o2&M)+(o3&M)+(o4&M))H1+(n4 Vs)L3+(o4 Vs);ll OM=Yn[p2]-Yn[p1+1],PM=Yu[p2]-Yu[p1+1];Ko=(O[y]-O[x])*PM+O[y]*L6[x]+OM*L6[x]-O[x]*L6[y]-OM*L6[y];}Wo K8(Zh Yf Hy,J3]Yx z:K4[x]Ya q=Yg[z]Zr q>p1&&q<=p2)Yb}Zb z:V7[y]Ya q=Yg[z]Zr q>=p1&&q<p2)Yb}Yp}Wo Tc(Zh Yf Hy,J3]Zr hi[x]<p2||lo[y]>p1)Yb Zd K8(W6;}Z6 Yr applySwap(Yf){Qm(Z4[Ud],Z4[Ub]);s.Qa(Ud,Ub);}Z6 Zc pickDist(X8 Y4 N<=1)Zd 1;Zv r=Va;Zj hi32=Kz(r W2,lo32=Kz r;Zc lim=(lo32<3435973837u)?Yy Ho,12):(Ho);Zd 1+Wp(((Zv)hi32*Kz lim)W2;}Ze Zg<Z7>>X6;Kc>PREF,J6;Vh res Yj,Ba Yj,Xd Yj Yj,Q6,bPrice,Td;Vj Ww;Vh tax Yj Yj,toll;Ze ll prof Yj Yj;Vj lowP Yj,highP Yj;Yc slotPrices(){Ye Ya l=0,n=0;ll a Yj Yx Z5 v++H4 u!=v Y4 isAnc(Jk||Vn<=Kh)++l;Yz!isAnc(v,u)&&Vv<Qo)a[n++]=Kq*L6[u]-O[u]*Vw;}sort(a,a+n);ll*p=prof[u];p[l]=0;Ym<n;++k)p[l+W5=p[l+k]+a[k]Y8 x=lowP[u]=Xi l,Kh),y=highP[u]=Yy l+n,Qo);ll base=*min_element(p+x,p+y+1)Yx k=x;k<=y;k++)Kp-=base;}Yd Vx v++Ya l=Xi lowP[u],lowP[v]-1),r=Yy highP[u],highP[v]-1)Zr l>r){Tv=1e5;Zf}Z3 f=Vo k){Zd prof[u][k]+prof[v][W5;};Y7 l<r Ya m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Vk r=m;}Tv=Xm*f(l);}}Yc K9(Za t){Q6=.72;bPrice=.55;Td=.48;Ww=4;Yo++u)Ke)Xd[Wi=canBeAdj(Jk?sv(Jk*t-Ty(Jk-toll*Tv:-1e9;Zb Jp=0;Jp<Ww;++Jp){U4 Qh Z1=-1e6,Xw=Z1;Xs<N;++j Qh q=Jp%2?Xd[j][i]-res[j]:Xd[L1-Ba[j]Zr q>Z1)Xw=Z1,Z1=q;Yz q>Xw)Xw=q;Ve Xw<-10)Xw=Z1<-10?0:Z1;Za&x=Jp%2?Ba[i]:res[i];x=.55*x+.45*(bPrice*Xw+(1-bPrice)*Z1);}}}Yc alternatives(Yt){Zb Jp=0;Jp<2;++Jp){U4 Qh Z1=-1e6;Xs<N;++j Y4 Yg[Jp%2?i:j]==1+Yg[Jp%2?j:i]Uh q=Jp%2?Xd[j][i]-res[j]:Xd[L1-Ba[j];Z1=Xi q,Z1
);Ve Z1<-10 Uh&x=Jp%2?Ba[i]:res[i];x=(x+Z1)*.5;}}}Yc U0{X6.W3,{})Uf++a La&Ql=X6[a]Yx Hw<N;++b)if(canBeAdj(Qq)Ql.Zm b)Y8 Y0=Yy 24,Zc(Ql Yi));partial_sort(Ql.Yk,Ql.Yk+Y0,Ql.Qp,Vo x,Zc y){Zd Xd[a][x]-Q6*Ba[x]>Xd[a][y]-Q6*Ba[y];});Ql.U6(Y0);}PREF.assign(Zq)N*24,0);J6.W3,0)Uf++a){J6[a]=Wp X6[a]Yi;copy(X6[a].Yk,X6[a].Qp,PREF.Yk+Zq)a*24);}}Yq LinkHistory{Zc Y3 Yj[16]Y8 Y0=0,slot=0;Yr save(Yt){U4)Y3[Uw]][slot]=Uv(i+1);slot=(slot+1)&15;Y0=Yy Y0+1,16);}};Ze LinkHistory Xj;Vj V8 Yj,Up Yj;Vj trust Yj,active Yj,na;Vj rare,activeP;Vh conf,Q7;Yc updateCoalitions(Yt,X8 Y4 N<4)Zd;Vh ev Yj,tmp Yj;Z9+1<N;++i Ya a=Uw],b=Uw+1];ev[i]=sv(Qq*Yh V6(Qq Y8 freq=0;Xs<Ji;j++)freq+=Xj.Y3[a][j]==b;trust[a]=freq;ev[i]+=conf*(Km+40*Yh)*freq/16.;tmp[i]=ev[i];}na=0;trust[Z4.Hn]=0;Xs<N;j++H4 trust[j]<rare)active[na++]=j;Zc qidx=((Ho)*58)/100;J7(tmp,tmp+qidx,tmp+(Ho))Vi thr=tmp[qidx]Y8 Xy=0;U4 Y4 i+1==N||ev[i]<thr||i-Xy+1>=16||!Zu(16)){V9=Xy;k<=i;++k){V8[X2]=i-k+1;Up[X2]=k-Xy+1;}Xy=i+1;}}}Vj BADA Yj,Wx=0;Vh BESTV Yj;Yc refreshBad(Yt){Ze pair<Za,Zc>Wl Yj;Zc n=0;Ym+1<Hs Ya a=X2,b=Z4[W5 Vi v=sv(Qq*Yh V6(Qq;Wl[n++]={v-Xi v,BESTV[a])-Td*Ba[b],a};}Wx=Xi 1,Yy n,N/10));J7(Wl,Wl+Wx-1,Wl+n);Z9<Wx;++i)BADA[i]=Wl[i].Xw;}Kd propose(Yt,X8,Ug&m,Z0 Zt=0){Zv r0=Va;Zj b0=Kz(r0 W2,b1=Kz r0;if(N>=5&&b0<(Zt?3650722201u:2018634629u)Ya x=Wp(((Zv)b1*Kz N)W2,y;{V4 xb=Yg[BADA[((b1 H9)*Kz Wx)H9]],msk=-Wp((Wx!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}V4 px=Z4[x];Zh Zj cs=Yy Zt?Zt:24u,Kz J6[px]);Zv r1=Va Y8 prefDir=0;if(Zt&&Ji>=4&&(r1 W2<1073741824u Jx=Xj.Y3[px][Zu(Ji)Lc y=Vy;}Yz!cs||Kz(r1 W2<687194767u)y=Wp(((Zv)Kz r1*Kz N)W2;Vk{Zj k1=1u+Kz(((Zv)Kz r1*cs)W2 Y8 entry=PREF[Zq)px*24+Zu(Wp k1)];y=Yg[entry&0xFFFF];prefDir=entry H9;Ve Ks Zv r2=Va Y8 glim=(Zt||Kz(r2 W2<2576980378u)?Yy 6,N):N;Zc Bb=1+Wp(((Zv)Kz r2*Kz glim)W2;Zh Ys lt=x<y;Ys sd=(r2&1ULL)!=0;if(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zr Zt&&((r2>>42)&7ULL)<3ULL Ya clen=sd?V8[Z4[y]]:Up[px];Bb=clen Wu a1=sd?x+1:Tq,x-Bb+1),b1p=sd?y:x+1,c1=sd?Yy Ho,y+Bb-1):y-1;Zc b2=sd?Yy x,y+Bb):Xi y+1,x-Bb+1);Xx=0;Ud=lt?a1:y;Jh=lt?b1p:b2;Ub=lt?c1:x;Wr;Yp}if(N>=3&&b1<1073741824u Ya p1=Zu(N),d=1+pickDist(Vb),p2=p1+d;if(p2>=N)Yb Xx=1;Ud=p1;Ub=p2;Jh=-1;deltaSwap(W6;Yp}Zj rl=Kz(Va W2 Y8 Wt=1+(rl>=2362232013u)+(rl>=3435973837u)Zr rl>=3951369912u)Wt=4+Zu(5)Y8 d=pickDist(Vb),i=Zu(N);Zh Ys fw=(Va&1ULL)!=0;Xx=0;Ud=fw?i:i-d;Jh=fw?i+Wt:i;Ub=fw?i+Wt+d-1:i+Wt-1;if(Ud<0||Jh<=Ud||Ub<Jh||Ub>=N)Yb Wr;Yp}Wo four(Yt,X8,Ug&m,Zc Yw,Zc bias){Zv r=Va Y8 x=Zu(N),y Zr(r&7)<2&&Wx)x=Yg[BADA[Zu(Wx)]]Y8 u=Z4[x]Zr(r&24)&&J6[u])y=Yg[PREF[24*u+Zu(1+Zu(Yy 12,J6[u])))]Vp];Yz(r&32)&&Ji>=4 Jx=K2 Zu(Ji)Lc y=Vy Tt y=Zu(N)Zr Ks Zc a=Yy x+1,y),c=Xi x+1,y)Y8 p=1+Zu(Yw),q=1+Zu(Yw)Zr(r&192)H8)p=V8[Z4[y]],q=Up[u]Zr((r>>12)&15)<(Z0)bias)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q Tt b=a+p,d=c+q;if(a<0||b>=c||d>N)Yb Xx=2;T4=b;Ub=d-1;m.j=c;Z3 cross=L2 Ya x=Uv(i-1),y=Uv(j-1),v=Uv(i),w=Uv(j);Zj l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);Je+=Jf t&Vf+(z&Vf)-Jf l&Vf+(h&Vf);H2+(h Vs);};cross(a,c);cross(b,d);Ko=(Yn[d]-Yn[b])*(Yu[c]-Yu[a])-(Yu[d]-Yu[b])*(Yn[c]-Yn[a]);Yp}Wo fourPrec(Zh J4;Wq)Zb v:K4[X2]H4 Vy>=b&&Vy<d)Yb V9=c;k<d;k++)Zb v:V7[X2]H4 Vy>=b&&Vy<c)Yb Yp}Wo fourFeas(Zh J4;Wq)if(k+d-b>hi[X2])Yb V9=c;k<d;k++H4 k+a-c<lo[X2])Lq step=d-c-(b-a)Zr step)V9=b;k<c;k++H4 k+step<lo[X2]||k+step>hi[X2])Yb Zd fourPrec(W6;}Yc fourApply(J4;Zc temp Yj;Z3 p=Jy;copy(p+a,p+b,temp);copy(p+c,p+d,Hx)Q0+a+(d-c),p+b,(c-b)*Y9);copy(temp,Hx
,p+d-(b-a));copy(Hx,Hx+(d-c),p+a);s.Qa(a,d-1);}Wo Q8(Zh Yf){Zd Xx==2?fourFeas(W6:Xx==0?feasibleBlock(W6:Tc(W6;}Z6 Yr applyMove(Yf Y4 Xx==2)fourApply(W6;Yz Xx==0)applyBlock(W6;Vk applySwap(W6;s.W8;}Lp deltaF(Zh Yf,Zc phase,Za Zy=V2 Y4 phase==0)Zd-(Za)Ko*Xm;X9 v=dlogqFast(s.G,Yh,(Za)Je*0.001)-Zy*(Za)Ko*Xm-(Za)Jg*2e-6;Zd(Lb+Ko>B&&Ko>0)?-Z8:v;}Vh estimateT0(Yt,X8,Zc phase Qh sum=0;Zc cnt Q1 it=0;it<4000&&cnt<600;it++){Hz,phase)Zr d<0&&isfinite(d)){sum+=-d;cnt++;}}Zd cnt?(sum/cnt)/0.9:1e-6;}Ze Zp Jq;Vh U8=-Z8;Yc Yv(Yt Y4 Lb>B)Zd;Za f=s.F(Lo f>U8){U8=f;Jq=s;}}Yc budgetPhase(Zk,X8,Hl){Zp cheapest=s;Za T0=estimateT0(s,Vb,0),T=T0,U9=V2/T,Xy=Zn Zi long it=0;Lb>B;it++Y4(it&255)H8 Qh t=Zn L4/Xi 1e-9,Zz-Xy);T=T0*pow(1e-4,Ul);U9=V2/T;}Hz,0)Zr d<0&&Qi>=fastAccept(d*U9)T2!Q8(W6)Zf Vq Zr Lb<cheapest.Xb)cheapest=s;}s=Lt(cheapest);}Yq Zo{Ze Ua X7=1000000;Ys Wa=Zs Zc Vc=0,Y5 Yj={},D Yj,Wb Yj;alignas(32)X5 LOK[528],HIK[528],Xd[528];Yr adjust(Yt){Ym<Hs Ya&w=Wb[X2];w=Um w+(D[k]?2:-1),4,20);}W1 s);Ym<Hs)Y5[W5=Y5[k]+D[k];Vc=Y5[N];}Vj Xe(Zc v,Zc k){Zd Xi{0,Vv-k,k-Vn});}Yr refresh(Yt,Zc k Jx=X2;LOK[k]=Vv-k;HIK[k]=k-Vn;Xd[k]=Wb[v];D[k]=Xd[k]*Xe(v,k);}Yr W1 Yt){Ym<Hs)Lu,k)Wu Vu(Zh Ug&m)Kf Vc?Y5[Tu]-Y5[Ud]:0;}Hp Reject>Ys run(Zc Q9,Zc to,Zc sh,Zc&Xp,Reject&Wc)Zh{Zb j0=Q9;j0<=to;j0+=16 Ya mx=0,sum=0;if(j0+15<=to){Zb j=j0;j<j0+16;j++T7,w);sum+=w*Xd[j];}}Vk{Zb j=j0;j<=to;j++T7,w);sum+=w*Xd[j];}Ve mx>8)Yb Xp+=sum;if(Wc(Xp))Yb}Yp}Hp Reject>Zc Vl(Zh Yf,Zc Te,Reject Wc)Zh{if(Wa)Zd 0;V4 a=Ud,b=Jh,c=Ub;if(Xx==2 Ya j=m.j,d=c+1,z=-Te Zr!run(a,b-1,d-b,z,Wc)||!run(j,c,a-j,z,Wc)||!run(b,j-1,d-j-b+a,z,Wc))Zd X7;Zd z;Ve Xx Ya Uc[c],u=Xe(x,c),v=Xe(y,a)Zr Xi Jk>8)Zd X7;Zd Xd[a]*u+Xd[c]*v-D[a]-D[c]Wu Xp=-Te;if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)Zd X7 Zr!run(a,b-1,c-b+1,Xp,Wc)||!run(b,c,a-b,Xp,Wc))Zd X7;Zd Xp;}Yr Tf(Zh Yf,Zc Xp Y4 Wa)Zd;V4 was=Vc;Vc+=Xp;V4 a=Ud,c=Ub;if(Xx==1){Lu,a);Lu,c)Tt V9=a;k<=c;++k)Lu,k)Zr Vc){V9=was?a:0;k<=(was?c:Ho);++k)Y5[W5=Y5[k]+D[k]Zr was&&Xp)V9=c+2;k<=N;k++)Y5[k]+=Xp;}}};Vh rent;Ze X9 blend=0.253,alive=1.29,valuePrice=1.16;Ze X9 drop=2.4;Yc rerank(Yt,Zc u Ya i=Kr,Y0=Ts r=1./(Uu)Vi Wl[24],Vg=0.002+100.0*Yh;Zc*Ql=PREF.data()+24*u;Zb v:X6[u]Ya j=Vy,p=Uv(j-1)Vi join=sv(Jk*Yh V6(Jk,lost=sv(p,v)*Yh V6(p,v)Y8 dv=W4(v,i+(i<j)),du=W4(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yn[j]-Yn[i+1],pm=Yu[j]-Yu[i+1];dCv=Kq*pm-Vw*om;dCu=om*L6[u]-pm*O[u]Tt{ll om1=Yn[i+1]-Yn[j+1],pm1=Yu[i+1]-Yu[j+1],om2=Yn[i]-Yn[j],pm2=Yu[i]-Yu[j];dCv=om1*Vw-pm1*Kq;dCu=O[u]*pm2-L6[u]*om2;}Za penV=Vg*Yy 0.5,0.06*dv)+Um 0.65*Za(dCv)*Xm,-0.5*Vg,2.0*Vg)Vi penU=Vg*Yy 0.5,0.06*du)+Um 0.65*Za(dCu)*Xm,-0.5*Vg,2.0*Vg)Y8 entry=((penV<=penU?2:1)<<16)|v;Za forgone=p<0?0:lost-res[p]Vi Xo=join-rent*Tv-Td*forgone-(1-Td)*Ba[v]*Q6-Yy penV,penU)-Vg*(0.25*abs(i-j)/N)Zr p>=0)Xo-=Q7*Vg*(trust[p]/16.0)Zr v==X6[u].Xz())Xo+=.35*Vg;Za z=join*r,reg=z-(Ba[v]+res[u])*r,di=abs(i+1-j),fee=r*Tv Vi pu=dCu*(r*Xm),pv=dCv*(r*Xm)Vi Lj=Um Yy pu+.1*du,pv+.1*dv),-1.,3.)Vi Qt=.29*Yy 8.,.2*Yy du,dv))-.74*Yy 1.,.2*du)-.54*Yy 1.,.2*dv)Vi Lk=1.9*z+3.02*reg-1.16*Xi 0.,reg)-1.18*forgone*r-1.37*Yy 1.,fee);Lk+=Qt-.4*Yy 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X6[u].Xz());Lk-=alive*(p>=0?trust[p]/16.:0.);Lk-=valuePrice*(.39*Um pu,-1.,3.)+.25*Um pv,-1.,3.)-.24*Um Yy pu,pv),-1.,2.)+.71*Lj+.51*Um Lj,0.,2.));Xo=(1.-blend)*Xo*(r*4.9)+blend*Lk-drop*(i+1==j)Y8 k=Y0++;Y7 k&&Wl[k-1]<Xo){Wl[k]=Wl[k-1];Ql[k]=Ql[k-1];--k;}Wl[k]=Xo;Ql[k]=entry;}}Vh initialExtraPrice(Yt Qh sum
=0.0;Ke)sum+=abs(Za(Kq)*Yu[N]-Za(Vw)*Yn[N])*Xm;Zd Um 0.003*N/(sum+0.1),0.45,4.0);}Vj tableQ Yj[32],slotsQ[25][32];Ze Zj Zl Yj Yj;Yc fillQ(Zc u,Z0 sh Ya cs=Yy sh,(Z0)J6[u]);Z9<32;++i Ya h=slotsQ[cs][i];Ly[i]=cs?PREF[u*24+h]:u;}}Yc initQ(Z0 sh){Z9<=N;i++)Zl[i][N]=Zl[N][i]=0;V9=1;k<=24;++k Qh prob=0,g=0;Zc j Q1 i=1;i<=k;++i)g+=V2/i;Z9<k;++i){prob+=g/k;g-=V2/(i+1);Y7 j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Yo++u){fillQ(u,sh)Jj)Zl[Wi=(sr(Jk&Vf+((sr(Jk Vs<<19);}}Vj oldP=2,GAP=6,coalP=3;Wo quick(Yt,X8,Ug&m){Zv r=Va Y8 u=Jf Zv(Zj(r))*N)W2 Zr Zc(r>>Kl(r H9 Vp)*na)H9];Yz(r&3)H8&&Wx)u=BADA[((r H9 Vp)*Wx)H9]Y8 x=Kr,e=Ly[(r>>35)&31]Y8 v=e Vp;if(Jf r>>47)&7)<oldP&&Ji>=4){v=K2((r>>56)*Ji)>>8 Lc e=v Wu y=Vy Zr Ks Ys X1=x<y;Ys X4=((e H9)&&((r>>40)&3))?Ys(e Vs:Ys(r>>42&1)Y8 Bb=1+Jf(r>>50 Vp)*GAP)>>14)Zr Jf r>>43)&7)<coalP)Bb=X4?V8[v]:Up[u];{if(X4?(x+Zc(X1)<Vv-8||x+Zc(X1)>Vn+8):(y-Zc(X1)<Kh-8||y-Zc(X1)>Qo+8))Yb}Zc z=X4?y+Bb:x+1-Bb;Zc a=Ud=X1?Yy x+1,Tq,z)):y;Zc b=Jh=X1?(X4?y:x+1):Yy x,Xi y+1,z))Y8 c=X1?Xi y,Yy N,z)):x+1;Ub=c-1;Zc i=a?Z4[a-1]:N,j=Z4[b-1],k=Z4[c-1],A=Z4[a],D=Z4[b],C=c==N?N:Z4[c];Zj g=Zl[i][D]+Zl[j][C]+Zl[k][A],h=Zl[i][A]+Zl[j][D]+Zl[k][C];Je=Zc(g&Xl-Zc(h&Xl;Jg=Zc(g Jn-Zc(h Jn;Ko=(Yn[c]-Yn[b])*(Uy)-(Yu[c]-Yu[b])*(Ut);Yp}Vj crossed Yj[6],xc Yj,scan;Vh term,Jr;Ze X5 Ll Yj Yj;Z6 Zc crossVal(Yt,Zc a,Zc c Qy=Z4[a-1],v=Z4[c-1],Uc[c];Zd Ll[u][y]+Ll[v][x]-Ll[u][x]-Ll[v][y];}Yc pairCuts(Yt,Zc u Ya a=Kr+1,n=0,k[6]Zr a<N)Zb z=0;z<J6[u];z++Ya b=Yg[PREF[24*u+z]Vp]Y8 d=abs(b-a)Zr!b||d<2 Xv v=Z4[b-1],Uc[b]Y8 A=W4(x,b)+W4(y,a)Y8 B=W4(u,b-1)+W4(v,a-1)Y8 g=crossVal(s,Qq-Zc(term*28000*(Za(d)/N+.16*Yy 9,Yy A,B)))Lo n>=6&&g<=k[5]Xv t=Yy n,5);Y7 t&&k[t-1]<g)k[t]=k[t-1],Ht[t]=Ht[t-1],--t;k[t]=g;Ht[t]=y;n=Yy 6,n+1);}xc[u]=n;}Wo braid(Ld,Zc Yw,Zc bias Qy=U1(N),x=Kr+1 Zr!xc[u]||x>=N)Lq y=Yg[Ht[U1(1+U1(xc[u]))]]Zr x>y)Qm(x,y)Zr!x||x+1>=y)Lq a=0,b=0,c=0,d=Ts Z1=-1e99;Xs<scan;j++){Zv w=Ki Y8 i=1+Jf(w W2*Yw)W2 Y8 k=(w&15)<(Z0)bias?i:1+Jf(w>>8 Vp)*Yw)H9)Y8 A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zr!A||A<0||B>=C||D>=N Xv f=w&16?crossVal(s,A,C):crossVal(s,B,D);ll Xb=(Yn[D]-Yn[B])*(Yu[C]-Yu[A])-(Yu[D]-Yu[B])*(Yn[C]-Yn[A])Vi q=f-Xb*Jr;if(q>Z1)Z1=q,a=A,b=B,c=C,d=D,Ko=Xb;Ve!a)Yb Xx=2;T4=b;Ub=d-1;m.j=c;Z3 add=L2 Ya x=Uw-1],y=Z4[j-1],v=Uw],w=Z4[j];Zj l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);Je+=Jf t&Vf+(z&Vf)-Jf l&Vf+(h&Vf);H2+(h Vs);};add(a,c);add(b,d);Yp}Vh coins[4096];Vj multiK,nShift;Wo fan(Ld,Za U9,Za Zy,Za slack,Za&Wm){Zv a=Ki,b=Ki Y8 u=Jf Zv(Zj(a))*N)W2 Zr Zc(a>>Kl(a H9 Vp)*na)H9];Yz!(a&3)&&Wx)u=BADA[((a H9 Vp)*Wx)H9]Y8 i=Kr+1,e=Ly[a>>35&31],v=e Vp;if(Zc(a>>46&7)<oldP&&Ji>=4){v=K2(a>>56)*Ji>>8 Lc e=v Wu j=Vy Zr i==j||i-1==j)Yb Ys X4=e H9&&(a>>40&3)?Ys(e Vs:Ys(a>>42&1)Zr X4?W4(v,i-(i>j))>8:W4(u,j-(i<=j))>8)Lq x=i==N?N:Uw],y=!j?N:Z4[j-1];ll q=Yn[j]-Yn[i],p=Yu[j]-Yu[i]Vi P=Xm*Zy*p,Q=Xm*Zy*q;Zc Bb=Zc(a>>43&7)<coalP?(X4?V8[v]:Up[u]):1+Jf(a>>50)*nShift)>>14)Y8 mn=i<j?(X4?j+1:0):j+1,mx=i<j?(X4?N:i-1):i-1;if(mn>mx)Lq k=X4?Yy mx,j+Bb):Xi mn,i-Bb);Zj l=Zl[Wi,h=Zl[u][x]+Zl[y][v];X9 Vg=Yh*Km;Za th=1/U9,Z1=0;Zc kept=-1;Zb t=0;t<multiK;t++Ya w=k+(X4?t:-t)Zr w>mx||w<mn)w=X4?mn+t-1:mx-t+1;if(w<mn||w>mx)Xg Zc o=w?Z4[w-1]:N,d=w<N?Z4[w]:N;Zj ge=l+Zl[y][d]+Zl[o][x],Te=h+Zl[o][d]Y8 dg=Zc(ge&Xl-Zc(Te&Xl,dr=Zc(ge Jn-Zc(Te Jn Vi Js=coins[b&4095]*th;Za z=slack+dg*Vg-dr*2e-6-(Yn[w]-Yn Lz*P+(Yu[w]-Yu Lz*Q+Js;if(z>Z1){Z1=z;Wm=Js;kept=w;Je=dg;Jg=dr;Xg}b>>=12;Ve kept<0)Yb k=kept;Ud=Yy{i,j,k});Ub=Xi{i,j,k}
)-1;Jh=i+j+k-Ud-Ub-1;Ko=(Yn[k]-Yn Lz*p-(Yu[k]-Yu Lz*q;Yp}Vj maxBlock,extendC;Kd lift(Yf,Zo&w,Za Js,Us,RNG&r Xh=Tu;Ys Xf=b-a<c-b;if(Yy b-a,c-b)>4||c-a<3)Yb Zv keep[8]={};Z3&Ql=Xf?L8:L7;Z3 add=Vo v La*p=&Ql[Lh*v]Yx z=0;z<Lh;z++)keep[z]|=p[z];}Y8 l=Xf?b:a,h=Xf?c:b;V9=Xf?a:b;k<(Xf?b:c);k++)add(X2)Y8 p Yj,t Yj,n=0,f=0;Ys spread=extendC&&U1(16)<extendC;Zc Qn=-1;Zb d=0;d<h-l;d++Ya k=Xf?l+d:h-d-1,x=X2;Ys force=keep[x>>6]>>(x&63)&1 Zr!force&&spread&&k==Qn){force=Hk add(x);Ve force Y4 n>=maxBlock)Yb t[n++]=x;if(spread&&((Xf?V8[x]:Up[x])>1))Qn=k+(Xf?1:-1)Tt p[a+f++]=x;Ve!n||!f)Yb if(Xf){copy(Lv+a,Lv+b,p+a+f);copy(t,t+n,p+c-n)Tt{Tg(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);copy(Lv+b,Lv+c,p+a+n)Wu dg=0,de=0,Vl=-w.Vu(m),u=Uv(a-1),v=u;ll po=Yn[a],dc Q1 i=a;i<=c;i++Ya x=i==c?Uv(c):p[i],y=Uv(i);Zj j=sr(u,x),k=sr(v,y);dg+=Zc(j&Vf-Zc(k&Vf;de+=Zc(j Vs-Zc(k Vs;u=x;v=y;if(i==c)Xg Zc d=W4(x,i)Zr d>8)Yb Vl+=d*w.Wb[x];dc+=(po-Yn[Yg[x]])*L6[x];po+=O[x];Ve Lb+dc>B||dg*Km*Yh-de*2e-6-Zy*dc*Xm+Js<=Zx*Vl)Yb copy(p+a,p+c,Lv+a);s.Qa(a,c-1);Lb+=dc;s.Gi+=dg;s.Ei+=de;s.syncGE();w.Tf(s,m,Vl);Yp}Vh shock[65536],therm,baseNoise;Vj lenG,keepG;Kd heatBath(Ld,Za U9,Us,Za&Wm Ya a=(Wx&&U1(4)H8)?(Yg[BADA[U1(Wx)]]+1)%N:U1(N)Y8 Wt=Yy N-a,U1(16)<keepG?V8[Z4[a]]:1+U1(lenG))Y8 b=a+Wt,Uc[b-1],lo0=0,hi0=N-Wt;Zb i=a;i<b;i++Qy=Uw];lo0=Xi lo0,Kh-i+a);hi0=Yy hi0,Qo-i+a)Yx v:V7[u]H4 Vy<a)lo0=Xi lo0,Vy+1)Yx U3)if(Vy>=b)hi0=Yy hi0,Vy-Wt);Ve lo0>hi0)Lq l=Uv(a-1),h=Uv(b);Z3 Xo=L2){Zj z=sr(i,j);Zd Zc(z&Vf*Yh*Km-Zc(z Vs*2.e-6;}Vi Q6=Zy*Xm*(Uy),beta0=Zy*Xm*(Ut)Vi c0=Xo(l,x)+Xo(y,h)-Xo(l,h)-Q6*Yn[a]+beta0*Yu[a];Z0 Vr=Ki Vp;Za T=therm/U9,ss=0;Zc Wv=-1;Za Z1=c0+T*baseNoise*shock[Ki Vp]-Yy 2.e-3,Zx*8)Yx k=lo0;k<=hi0+Wt;k++Y4(k>=a&&k<=b)||(k<a?k:k-Wt)<lo0||(k<a?k:k-Wt)>hi0 Xv i=Uv(k-1),j=Uv(k)Vi z=Xo(i,x)+Xo(y,j)-Xo(i,j)-Q6*Yn[k]+beta0*Yu[k]Vi nx=shock[(Vr+k)Vp]*T;if(z+nx>Z1)Z1=z+nx,Wv=k,ss=nx;Ve Wv<0)Yb Ud=Yy a,Wv);Ub=Xi b,Wv)-1;Jh=Wv<a?a:b;Wr;Wm=Xi 0.,ss);Yp}Vj invK,invQ Yj[12],nr Yj;Yc Ux{Vx v++Ya n=Ts Qk[12];Yd{if(Xd[Wi<-1e6 Uh x=Xd[Wi-Q6*res[u]Y8 t=Yy 11,n)Zr n==12&&x<=Qk[11])Zf Y7 t&&x>Qk[t-1])Qk[t]=Qk[t-1],T3[t]=T3[t-1],t--;Qk[t]=x;T3[t]=u;n=Yy 12,n+1);}nr[v]=n;}}Vj layers;Vh Th,Lm,recovery;Vh weightR,limitR,pruneR,scal;Ze array<ll,3>oldKey[24];Vj Qb;Vj tick,timeoutR;Vh caution;Vj dead Yj Yj;Vj nextK,stepK;Z6 Yr turn(K1,Zh Ug&m,Zc Xp Y4 w.Wa){Vq;Zd Wu*p=Jy+Ud,x=Tx<y){Qr(t,p,Y9*x)Q0,p+x,Y9*y);Qr(p+y,t,Y9*x)Tt{Qr(t,p+x,Y9*y)Q0+y,p,Y9*x);Qr(p,t,Y9*y)Wu was=w.Vc;w.Vc+=Xp;Zc Xy=was?w.Y5[Ud]:0;ll o=Yn[Ud],r=Yu[Ud]Yx k=Ud;k<=Ub;k++Jx=X2;Z3&z=data0[v];Vy=k;Yn[W5=o+=z.o;Yu[W5=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Xd[k]=w.Wb[v];w.D[k]=b*Tq,Xi l,h));w.Y5[W5=Xy+=w.D[k];Ve w.Vc Y4!was)fill(w.Y5+1,w.Y5+Ud+1,0)Zr!was)fill(w.Y5+Ub+2,w.Y5+N+1,Xy);Yz Xp)V9=Ub+2;k<=N;k++)w.Y5[k]+=Xp;}s.W8;}Kd Ti;Kd Ln(K1,Zh Ug&m,Za room,Us,Zc Ww Y4 Ww==Qb)Ti=Zs Zc Te=w.Vu(m);oldKey[Ww]={Lb,s.Gi,s.Ei};Z3 no=[]Wp{Yb}Y8 v=w.Vl(s,m,Te,no)Zr v==w.X7)Yb turn(s,w,m,v);room-=v*Zx;Zc cuts[3]={Ud,Ud+Tu-Jh,Tu}Y8 g=-1;Za low=1e5;V9:cuts)if(k&&k<N Ya x=Z4[k-1],y=X2 Le Vi z=(e&Xl*Km*Yh-.002*((e Jn*Km)-res[x]-Ba[y]Zr z<low)g=k,low=z;Ve g>0 Qy=Z4[g-1],v=Z4[g]Y8 limit=Yy J6[u],stepK)Y8 n=Yy invK,nr[v])Vi Z1=Ww?-Lm:0.,remain=Ts bound=Ww?-Lm-limitR*scal:0.;Za ceiling=Ww?pruneR*scal:0.;Ug more,backup;Zc arg1=N,arg2=N;Zh Ys branch=Ww&&!Ti;Za Xw=Z1,Ha=0.;Zc Jt=limit+n;Zc trials=Jt?nextK:0;Zc z0=0,Wt=1;Zc a0=Z4[g-1],b0=Z4[g];Zj
Te=Zl[a0][b0]Yx t=0;t<trials;t+=2 Ya z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;Zc i=g,j=g;if(z<limit)j=Yg[PREF[u*24+z]Vp];Vk i=Yg[T3[z-limit]]+1;Zc Bb=Wt Zr++z0==Jt)z0=0,++Wt;if(i==j||i==j+1 Xv a=Yy i,j),b=Xi i,j)Y8 xi=i==g?a0:Uw-1],yi=i==g?b0:i==N?N:Uw],xj=j==g?a0:j?Z4[j-1]:N,yj=j==g?b0:Z4[j];Zj one=Zl[xi][yj],two=Te+(i==g?Zl[xj][yj]:Zl[xi][yi]);ll po=Yn[i],pp=Yu[i],O2=Yn[j]-po,P2=Yu[j]-pp;Zc k0=i>j?Xi a+1,b-Bb):Tq,a-Bb),k1=i>j?Yy b-1,a+Bb):Yy N,b+Bb)Yx X4=0;X4<2;X4++Ya k=X4?k1:k0;if(k==a||k==b)Zf Ug h;Zc L=h.a=Yy a,k),D=Xi b,k),C=h.b=a+b+k-L-D;h.c=D-1;if(L==Ud&&D-1==Ub&&C==cuts[1]T2!w.Wa&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8)Xv xk=k?Z4[k-1]:N,yk=k<N?X2:N;Zj A=one+Zl[xj][yk]+Zl[xk][yi],Z=two+Zl[xk][yk];h.dGi=Zc(A&Xl-Zc(Z&Xl;h.dEi=Zc(A Jn-Zc(Z Jn;h.dC=(Yn[k]-po)*P2-(Yu[k]-pp)*O2;Za rem=room+h.dGi*Km*Yh-Kv*h.dEi-h.dC*Zy*Xm;Zc d=w.Vu(h)Zr rem+Zx*d<=bound Xv p=w.Vl(s,h,d,Vo z){Zd rem<=Zx*z+bound;}Lo p==w.X7||rem<=Zx*p+bound Uh Qu=room+deltaF(s,h,1,Zy)Vi Hb=Qu-Zx*p;if(Hb<=bound)Zf array<ll,3>Wl{Lb+h.dC,s.Gi+h.dGi,s.Ei+h.dEi}Y8 ix=Ww;Y7 ix<=Qb&&oldKey[ix]!=Wl)ix++Zr ix<=Qb T2 Hb>0 Y4!Y1,h))Zf turn(s,w,h,p);Yp}{Z3 weak=Vo x,Zc y Y4 x==N||y==N)Zd 0.;Za q=res[x]+Ba[y]Le;Zd q-(e&Xl*Km*Yh+.002*((e Jn*Km);}Vi opt=Xi{weak(xi,yj),weak(xj,yk),weak(xk,yi)});Hb+=Yy ceiling,weightR*opt)Zr Hb<=H5 Xv x=Z4[L],y=Z4[D-1]Zr tick-dead[x][y]<timeoutR)Hb-=caution*scal;if(Hb<=H5||!Y1,h)T2 Hb>Z1 Y4 branch)backup=more,Xw=Z1,Ha=remain;Z1=Hb;more=h;remain=Qu;arg1=x;arg2=y;}Yz h.a!=more.a||h.b!=more.b||h.c!=more.c){backup=h;Xw=Hb;Ha=Qu;}bound=Xi bound,H5-ceiling);}}Ve more.b Y4 Ln(s,w,more,remain,Lw,Ww-1))Yp dead[arg1][arg2]=tick;if(backup.b&&!Ti){Ti=Hk if(Ln(s,w,backup,Ha,Lw,Ww-1))Yp}}}Ug inv;inv.a=Ud;inv.c=Ub;inv.b=cuts[1];inv.dC=-Ko;inv.dGi=-Je;inv.dEi=-Jg;turn(s,w,inv,-v);Yb}Yq Survival{Zc H7=0,n Yj,X0 Yj;Yr Tf(Yt){++H7 Qj Qy=X2,v=Uv(k+1)Zr n[u]&&X0[u]==v)n[u]++;Vk n[u]=1,X0[u]=v;}}Za strength Y2 Kf n[a]&&X0[a]==b?Yy 1.,Za(n[a])/Xi H7,1)):0.;}}Wd;Yq Trellis{using U64=Zv;Ze Ua M=3841,H=8192,K=12288,J=4096;Yq Arc{J8 v,Qn;};Yq Front{Zc tail,Y3;Za score;};Yq Set{U64 Wl;Zc head;ll We;U64 sig;};Yq Map{Set Wy[M+1]Y8 Y0=0;Zc Ql[H]={};X5 Wz[4][J],Y3[4][M+1];Yr W1){Y0=0;memset(Ql,0,sizeof(Ql));memset(Wz,0,sizeof Wz)Wu slot(U64 x){Z0 g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Y7 Ql[g]&&Wy[Ql[g]].Wl!=x)g=(g+1)&(H-1);Zd g Wu add(U64 x,U64 sig=0 Ya&i=Ql[slot(x)]Zr!i){i=++Y0;Wy[i]={x,-1,0,sig}Yx Hw<4;b++La&w=Wz[b][(sig>>(b*12))&(J-1)];Y3[b][i]=w;w=i;}}Zd i;}}tables[2];Front line[2][K];Arc choice Yj[K];X5 p[M]Yj;U64 Wl[512],U7[M],tag Yj,Hc[M]Y8 n=0;Zc W0=3840;Za Xy=0.283,Y3=Xy;Trellis(){RNG r(93979)Yx z=0;z<512;z++){Wl[z]=(Ki&~511ull)|z;if(z<505)tag[z]=Ki&~(U64(J-1)<<((z&3)*12));}}Yr save(Yt,Za Ul Y4 Ul<Y3||n>=W0||n>=M-1)Zd;copy_n(Jy,N,p[n++]);Y3+=(.985-Xy)/W0;}Yr solve(Zk,Za Tj,Zc Wf=0,Za Zy=1.){copy_n(Jy,N,p[n])Y8 r=n+1-Wf;Wg(U7,r,0);Wg(Hc,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->W1);x->Wy[x->add(0)].head=0;u[0]={N,-1,0}Vi V3=Yh*Km;Za Z1=Wj;Zc end=-1,idx=-1;Za Wm=0;Z3 w=[&]Y2{Zj h=Zl[a][b];Zd(h&Xl*V3-(h Jn*Kv;}Y8 by[M]Qj Y4!(k&3)&&Zn>Tj)Xg y->W1)Yx j=0;j<r;j++Jx=p[j+Wf][k];U7[j]^=Wl[v];Hc[j]^=tag[v];by[j]=y->add(U7[j],Hc[j])Wu q=0;Zc ref=X2,Q7=k?Z4[k-1]:N;Wm+=w(Q7,ref)-Yn[k]*L6[ref]*Xm*Zy;Zb h=1;h<=x->Y0;h++){Set&Q9=x->Wy[h]Zr Q9.head<0)Zf Zb Hw<4;b++)Zb t=y->Wz[b][(Q9.sig>>(12*b))&(J-1)];t;t=y->Y3[b][t]){U64 Xp=Q9.Wl^y->Wy[t].Wl;Zc z=Xp&511 Zr(z&3)!=b||z>=N||Xp!=Wl[z]||lo[z]
>k||hi[z]<k Uh Qu=-1e30;Zc arg Q1 i=Q9.head;i>=0;i=u[i].Y3 Qh f=u[i].score+w(u[i].tail,z)Zr f>Qu)Qu=f,arg=i;}Qu-=Q9.We*L6[z]*Xm*Zy;Set&to=y->Wy[t];to.We=Q9.We+O[z]Zr q>=K)Zf choice[k][q]={(J8)z,(J8)arg};v[q]={z,to.head,Qu};to.head=q;if(t==by[r-1]Ya X0=k+1<N?Z4[W5:N;Za f=Qu-Wm+w(z,X0)-w(ref,X0)Zr f>Z1)Z1=f,end=k,idx=q;}++q;}Ve!q)Xg Qm(Jk;Qm(x,y);Ve end<0)Zd;Z3 ans=Z4;V9=end;k>=0;k--La a=choice[k][idx];idx=a.Qn;ans[k]=a.v;Ve X3(ans)&&scoreF(ans)>s.F()+Wj Y4 fullCost(ans)<=B)s.W1 ans),Yl Yz Zy<2.5&&Zn<Tj)solve(s,Tj,Wf,Zy==1.?1.5:2.5);}}};Ze Trellis net;Yq Flow{Zv known Yj[8]={};X5 Qn Yj={},Lj Yj={}Y8 periods=Ts turn=1.,nov=1.,response=1.,switched=-1.;Yr observe(Yt,Za Xq Ya dif=0,add=0,dist=0 Qj Qy=X2,v=k==Ho?N:Z4[W5;Zv&Ql=known[u][v/64],h=Qf(v&63);dif+=v!=Qn[u];add+=!(Ql&h);Ql|=h;dist+=Yy 12,abs(Lj[u]-k));Lj[u]=k;Qn[u]=v;Ve++periods==1)Zd;Za z=dif+.03*N;turn+=.2*(Za(dif)/N-turn);nov+=.2*(add/z-nov)Vi movement=Um dist/(9.*z)-(1.23-.46*Xq),-.55,.55);response=exp(0.5625*movement)Vi detect=nov;if(switched<0&&Xq<Th&&Xq>=.18&&detect<0.07){switched=Xq;Th=Xq;}}}K5;Yq Pivot{Zc mode=1,extent=12,outer=5;Zc every=2048,bias=5;Za heat=.35,Xy=.28;Yq Option{ll Xb;Za Wl;Zc cut,Hb,risk,Xp;};Yq List{Option a[16]Y8 n,edge;Yr put(Option q Ya j=n++;Y7 j&&a[j-1].Wl<q.Wl)a[j]=a[j-1],--j;a[j]=q;}};Yq Pick{Ug m;Zc mid=0,Xp=Ts Xo=0,Wl=0;};Vh jitter(Za amp,Z0 seed,Zc u,W7 amp*shock[((seed^Z0(u*509+v))*0x9e3779b9u)H9];}Ys choose(Yt,Zh Zo&w,Zc h,Us,Za Js,Za scatter,Z0 seed,Pick&ans){List X1[41],Xf[41]Y8 sizes[2]={};X9 V3=Yh*Km;Zh Ys clean=Qsum+s.G>=1.;V4 f=Z4[h-1],t=Z4[h];Z0 base=Zl[f][t]Yx X4=0;X4<2;X4++Ya n=X4?N-h:h;Z3 groups=X4?Xf:X1;Zb Ja=0;Ja<=Yy n-1,extent);Ja++Ya i=X4?h+Ja:h-Ja;Zc u=X4?Uw]:Uw-1]Zr W4(u,h-1+X4)>8||(!Ja&&mode==2))Zf Z3&q=groups[sizes[X4]];q.n=0;q.edge=u Zr!Ja)q.put({0,0,h,0,0,0});Vk Zb Wt=1;Wt<=Yy n-Ja,outer);Wt++Ya c=X4?i+Wt:i-Wt;Ug m;Ud=X4?h:c;Jh=i;Ub=(X4?c:h)-1 Zr!Y1,m))Xg Zc Xp=w.Vl(s,m,w.Vu(m),[]Wp{Yb}Lo Xp==w.X7 Xv p=c?Z4[c-1]:N,d=c<N?Z4[c]:N;Z0 Te=Zl[p][d]+Zl[Uw-1]][Uw]];Z0 Lk=X4?Zl[p][t]+Zl[Uw-1]][d]:Zl[p][Uw]]+Zl[f][d]Y8 g=Zc(Lk&Xl-Zc(Te&Xl,r=Zc(Lk Jn-Zc(Te Jn;ll money=(Yn[Tu]-Yn Lz*(Yu[i]-Yu[Ud])-(Yu[Tu]-Yu Lz*(Yn[i]-Yn[Ud]);q.put({money,g*V3-r*Kv-money*Zy*Xm-Xp*Zx,c,g,r,Xp});Ve q.n)++sizes[X4];}}Zb Ui<sizes[0];a++)Zb Hw<sizes[1];b++La&x=X1[a];Z3&y=Xf[b]Y8 u=x.edge,v=y.edge Zr(u==f&&v==t)||(mode==3&&u!=f&&v!=t))Zf Z0 e=Zl[Wi Y8 g=Zc(e&Xl-Zc(base&Xl,r=Zc(e Jn-Zc(base Jn Vi center=g*V3-r*Kv+Js;Za noise=jitter(scatter,seed,Jk Vi Q2-1.e-12;Z9<x.n;i++La&l=x.a[i]Zr clean&&l.Wl+y.a[0].Wl<cutoff)Xg Xs<y.n;j++La&z=y.a[j]Zr clean&&l.Wl+z.Wl<cutoff)Xg Ug m;Ud=l.cut;Ub=z.cut-1;Jh=Kr+1;m.j=Vy;Je=g+l.Hb+z.Hb;Jg=r+l.risk+z.risk;Ko=l.Xb+z.Xb;Zc Xp=l.Xp+z.Xp;Za d=Uj,1,Zy)-Zx*Xp;if(d+Js<=0 Uh Vc=d+Js+noise;if(Vc>ans.Wl)ans={m,h,Xp,d,Vc},Q2-1.e-12;}}}Zd ans.mid!=0;}Yc apply(K1,Zh Pick&ans La&m=ans.m;Zc h=ans.mid;Z3 b=Lv Zr Jh<h)rotate(b+Ud,b+Jh,b+h)Zr m.j>h)rotate(b+h,b+m.j,b+Tu);s.Qa(Ud,Ub);s.W8;w.Tf(s,m,ans.Xp);}Ys drive(K1,RNG&r,Za U9,Us Ya h=1+U1(Ho)Zr Wx&&U1(8)<bias)h=Yy Ho,Yg[BADA[U1(Wx)]]+1);Pick a;Z0 seed=Ki Zr!choose(s,w,h,Lw,coins[seed&4095]/U9,heat/U9,seed,a))Yb apply(s,w,a)Zr!w.Vc)Yl Yp}};Yc refreshValues(Yt){Zb Ui<N;++a){BESTV[a]=-1e9;Zb c:X6[a])BESTV[a]=Xi BESTV[a],sv(a,c)*Yh V6(a,c)-Td*Ba[c]);}}Yc mirror(K1,Z0 Zt){mirrored=!mirrored;Qm(O,L6);Qm(V7,K4);Qm(L7,L8);Tg(topo.Yk,topo.Qp);Ue Ya l=lo[i];lo[i]=Ho-hi[i];hi[i]=Ho-l;data0[i]={Zc(O Lz,Tw};Qm
(res[i],Ba Lz;xc[i]=0;Xs<i;j++){Qm(SR[i*N+j],SR[j*N+i]);Qm(Ll[L1,Ll[j]Lz;Qm(tax[L1,tax[j]Lz;Qm(Xd[L1,Xd[j]Lz;Qm(dead[L1,dead[j]Lz;}}Zb t=0;t<Ji;t++Ya a Yj;Wg(a,N,-1);Ye Jx=K2 t]Zr v>=0)a[v]=u;}Yd K2 t]=a[u];}Z3 flip=[&](Zp&x){Tg(x.p.Yk,x.p.Qp);x.Qa(0,Ho);};Qm(V8,Up)Zr Wd.H7){Survival tmp{};tmp.H7=Wd.H7;Wg(tmp.X0,N,-1)Uf a++Ya b=Wd.X0[a]Zr b>=0)tmp.X0[b]=a,tmp.n[b]=Wd.n[a];}Wd=tmp;Ve K5.periods Ya Te Yj;Wg(Te,N,N)Uf a++){Te[K5.Qn[a]]=a;K5.Lj[a]=Ho-K5.Lj[a];}copy_n(Te,N,K5.Qn)Uf a++){K5.known[a][N/64]&=~(Qf(N%64))Yx Hw<a;b++La&x=K5.known[a][b/64];Z3&y=K5.known[b][a/64]Zr((x>>(b%64))^(y>>(a%64)))&1)x^=Qf(b%64),y^=Qf(a%64);}}}flip(s);flip(Jq);w.W1 s)Qj)w.Y5[W5=w.Y5[k]+w.D[k];Z9<Kg;i++)Tg(net.p[i],net.p[i]+N)Y8 lower Yj,upper Yj;Ye Ya a=Kh,b=Qo Yx v:V7[u])a=Xi a,Vy+1)Yx U3)b=Yy b,Vy-1);lower[u]=a;upper[u]=b;}X9 local=.47,dis=.65,Xb=.72;Yd Vx v++H4 Xd[Wi>-100. Ya i=Kr,j=Vy;Z3 penalty=Vo a,Zc k,Zc d Ya Wv=k-(d<k)Vi charge=Za((Yn[k]-Yn[d])*L6[a]-(Yu[k]-Yu[d])*O[a])*Xm;Zc Bb=Tq,Xi lower[a]-Wv,Wv-upper[a]));Zd Xb*Um charge,-.4*scal,2.*scal)+dis*scal*Yy 1.,.24*Bb);}Vi fee=Yy penalty(u,j,i),penalty(v,i+1,j));Xd[Wi=sv(Jk*Yh-Ty(Jk-.075*Tv-local*(fee+scal*.55*abs(i-j)/N);}Jo;J1;}Ze Ua archEvery=32,archLen=5;Ze constexpr Za archStart=.29,archHeat=1.3;Kd arch(K1,RNG&r,Za U9,Us Qy=U1(N)Zr Wx&&U1(3)H8)u=BADA[U1(Wx)]Y8 v=Ly[U1(32)]Vp;if(U1(3)H8&&nr[u]){v=u;u=T3[U1(Yy nr[v],5))]Wu b=Kr+1,c=Vy Zr b+2>c)Lq l=Yy b,1+U1(archLen)),q=Yy N-c,1+U1(archLen)Lo U1(2))l=Up[u]Zr U1(2))q=V8[v]Y8 a=b-l,d=c+q;if(a<0||d>N)Lq lo0=Xi{b+1,Kh-4,Vv-5}),hi0=Yy{c-1,Qo+6,Vn+5}Lo hi0<lo0)Yb ll L=Ut,R=Yn[d]-Yn[c],P=Uy,Q=Yu[d]-Yu[c]Y8 Uc[d-1],i=a?Z4[a-1]:N,j=d==N?N:Z4[d],f=Z4[b],t=Z4[c-1];Z0 add=Zl[i][f]+Zl[t][j]+Zl[Wi;Z0 sub=Zl[i][x]+Zl[u][f]+Zl[t][v]+Zl[y][j]Vi temp=archHeat/U9;Za Z1=0;Pivot::Pick ans;Zb h=lo0;h<=hi0;h++Ya k=Z4[h-1],z=Z4[h];Z0 A=add+Zl[k][x]+Zl[y][z],B0=sub+Zl[k][z];Ug m;T4=b;m.j=c;Ub=d-1;Je=Zc(A&Xl-Zc(B0&Xl;Jg=Zc(A Jn-Zc(B0 Jn;Ko=(Yn[h]-Yn[b])*P-(Yu[h]-Yu[b])*L+(Yu[c]-Yu[h])*R-(Yn[c]-Yn[h])*Q;Za Ha=coins[Ki&4095]*temp;Za raw=Je*Yh*Km-Jg*2.e-6-Ko*Zy*Xm+Ha;if(raw+Zx*w.Vu(m)<=Z1)Zf Ug p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;Z3 no=[]Wp{Yb}Y8 X1=w.Vl(s,p,w.Vu(p),no)Zr X1==w.X7 Xv Xf=w.Vl(s,p2,w.Vu(p2),no)Zr Xf==w.X7 Uh Xp=Uj,1,Zy)+Ha-Zx*(X1+Xf)Zr Xp<=Z1||!Y1,p)||!Y1,p2))Zf Z1=Xp;ans={m,h,X1+Xf,Xp,Xp};Ve!ans.mid)Yb Pivot::apply(s,w,ans)Zr!w.Vc)Yl Yp}Yq Drift{J8 lag[32]Yj;Zc at=Ts ema=-1;Za observe(Yt,Zc n,Za goal,Zc Ku,Za Tk,Za Q6 Ya different=0,index=at++%n;Ue Qy=Uw],v=Uv(i+1);different+=lag[index][u]!=v;lag[index][u]=v;Ve at<=n)Zd 1.;Za ratio=(different+.05*N)/(Ku+.05*N)Vi ref=(N*(1.-exp(-Tk*8192*n*.46/N))+.05*N)/(goal+.05*N)Vi rel=Um ratio/ref,.35,2.5)Zr ema<0)ema=rel;ema+=.17*(rel-ema);Zd pow(ema,Q6);}}drift;Yc anneal(Zk,X8,Hl,Za heat=V2,Za mu0=0.0 Y4 heat>.5&&N>=50)K9(V0 s.G));X9 curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;V4 mode=1,Yw=4,bias=6;X9 factor=2.09,initprice=0.71,pEnd=0.747;scan=2;term=.6;Za qq=1./Tb;Jr=29000/(qq*100+.002);U4){xc[i]=0;Xs<N;++j)Ll[L1=Zc(Jr*(qq*sv(i,j)-Ty(i,j)));}Jr*=Xm;X9 live=0.874,kept=1.4,rho=.27,K7=.05;Za ema=-1;Zc hist Yj;Ue)hist[Uw]]=Uv(i+1);V4 chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Za&d:shock Qh u=(Zu(1048576)+.5)/1048576.;d=-log(-log(u));}weightR=.9;limitR=.5;pruneR=.7;scal=Uu;layers=7;recovery=2.18;nextK=30;stepK=5;Th=.34;X9 grantW=0.76,gateW=1,radiusW=1.5;V4 freq=8;caution=.6;timeoutR=17;X9 lose=2.52
;invK=stepK;if(invK&&N>=50)Ux Vi Xq=0;X9 ramp=lose*1.875,pivot=.018;V4 liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Z9<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP=5;conf=1.5;Q7=.06;rent=.05;Zh Ys adapt=N>=20,Xr=heat>0.5;if(Xr){Ji=Xj.slot=0;Wg(V8,N,1);Wg(Up,N,1);}Za Vg=0.001+38.0*Yy 0.01,Yh)Vi T0=adapt?Vg*(Xr?0.38:0.135):heat*estimateT0(s,Vb,1)Vi Tend=adapt?Vg*0.055:T0*1e-4;Za U9=V2/T0,adj=0.0;long X0=Ts Xy=Zn,invDur=V2/Xi 1e-9,Zz-Xy);Yl long Uz=0,Vd=0;Zo Qt;Zp peak;Za Hd=-Z8;Zc arcs=0 Zi Zh Z3&Ql:K4)arcs+=Zc(Ql Yi);Zh Z0 Zt=N<50?0u:(4*arcs<N?6:13);V4 fq=15-mode;if(Zt)initQ(Zt);Ys Tl=Hq&&Lb<=B;if(Tl){Wg(Qt.Wb,N,4);Qt.W1 s);Qt.Wa=Hk Yd if(Kh||Qo!=Ho)Qt.Wa=Zs}Za control=V2;Zc Wn=0;X9 extra=(Hq)?initialExtraPrice(s):0.0;Za Zx=0.0,Zy=V2;Z3 Tm=[&](){Tl=false Zr!Hr)Zd;Z3 p=Q4(Z4)Zr X3(p)&&V1<=B)s.W1 p);Vk s=Jq;Hr=0;Yl}Vi nextMerge=.625;Za reflect=.45;constexpr Za sens=.92,goalTune=1.1,startLag=.28;Ua tau=15;Ze Pivot dual;RNG pivotRng(Vb.s^0xabb195c18ULL)Zi;;Vd++Y4(Vd&255)H8 Qh t=Zn;tick=1+timeoutR+Zc(Vd>>10)L4*invDur;Xq=Ul;if(Tl&&Ul>=reflect&&Ul<.956&&!(Vd&16383)){reflect+=.25;mirror(s,Qt,Zt);Hd=-1e20;Z3 invert=[](Z3 Ql Ya Qn Yj;Wg(Qn,N,-1);Ue)if(Ql[i]>=0)Qn[Ql[i]]=i;copy_n(Qn,N,Ql);};invert(hist);Ym<Yy tau,drift.at);k++)invert(drift.lag[k]);Ve Tl&&Ul>=archStart&&!(Vd&(archEvery-1)))Xs<Xi 1,256/archEvery);j++)Uz+=arch(s,Qt,Vb,U9,Lw)Zr Tl&&dual.mode&&Ul>=dual.Xy&&Ul<.982&&!(Vd&(dual.every-1))&&dual.drive(s,Qt,pivotRng,U9,Lw))++Uz;if(Hq&&Ul>=.08+Wd.H7*.15)Wd.Tf(s)Zr Hq&&!(Vd&16383))K5.observe(s,Ul)Zr Hq Y4!Kg&&Ul>=net.Y3){K9(Yh);Jo;}net.save(s,Ul);Ve Hq&&Ul>=nextMerge&&Ul<.975&&!Xa){nextMerge+=.085;Zp b=Jq;Za f=U8;Lx(b,Zz,Tq,Kg-960)Lo U8>f+Wj&&U8-s.F()+Zx*Hr>(Zy-1)*(Jq.Xb-Lb)*Xm){s=Jq;if(Tl){Hr=0;Qt.W1 s);}}Ve N>=20&&(Vd&16383)H8 Y4!Vd||(Vd&Vf==0)J1;Ve Zt Y4(Vd&8191)H8)updateCoalitions(s,Vb)Zr Xr&&(Vd&4095)H8 Qh f=s.F(Lo f>Hd){peak=s;Hd=f;Ve(Vd&Vf==0){Xj.save(peak);Hd=-Z8;}Ve(Vd&511)H8 Qy=Jf Vd>>8)%N);rerank(s,u);rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,Zt);fillQ((u+1)%N,Zt);Ve Xr)Zy=V2+initprice*extra*Xi 0.0,V2-Ul/pEnd);Yz mu0>0.0)Zy=V2+mu0*Xi 0.0,V2-1.2*Ul);Ve Tl Qh u=Ul/stopsoft;if(u>=V2)Tm();Vk{if(Vd&&!Hr)++Wn;if(Vd&&(Vd&8191)H8){control=Um control*exp(.10*(CH*.18-Wn/32.0)),.04,4.0);Wn=0 Zr!Qt.Wa&&(Vd Vp)H8)Qt.adjust(s);}Zx=Vg*.075*.25*control*pow(2.0/.075,u*u);}Ve adapt&&Vd&&(Vd&8191)H8 Qh rate=(Uz-X0)/8192.0;Za decay=Zt&&Xr?fade:0.01;Za Tk=factor*(Zt?1.2:V2)*(Xr?0.019:0.003)*pow(decay,Ul*(1+curve*(1-Ul))*cooldown)Y8 changes=0;Ue Ya&h=hist[Uw]],v=Uv(i+1);changes+=h!=v;h=v;}Za goal=N*(1-exp(-kept*Tk*8192/N))Vi ratio=changes/(goal+.02)Zr Hq){ratio*=K5.response;if(Ul>=startLag)ratio*=goalTune*drift.observe(s,tau,goal,changes,Tk,sens);Ve ema<0)ema=ratio;ema+=(ratio-ema)*rho;Za step=Um-K7*log(.025+live*ema+(1-live)*rate/(Tk+1e-6)),-.06,.06);adj=Um adj+step,-1.8,V2);X0=Uz;}U9=V2/(T0*pow(Tend/T0,Ul)*exp(adj));}Lm=recovery/U9;Ug m;Za Wm=-1;if(Zt&&Vd%GRate==0 Y4!heatBath(Jz,U9,Zy,Tl?Zx:0,Wm))Zf}Yz Zt&&(Vb.s>>60)<(Z0)mode Y4!((Vb.s&7)?braid(Jz,Yw,bias):four(Jz,Yw,bias)))Zf}Yz Zt&&Jf Vb.s>>60))<mode+fq Y4 Wp(Vb.s>>48&15)<chance Y4!fan(Jz,U9,Lw*Yy 10,Hr),Wm))Zf}Yz!quick(Jz))Zf}Yz!propose(Jz,Zt)Uh d=Uj,1,Zy)Zr Tl Ya Te=Qt.Vu(m)Vi Js=H3;Z3 rescue=[&](Za bump Y4 Xx||Xq<pivot)Zd;Za grant=Js*(lose+Xq*Xq*ramp)Zr Xq>=Th+.01&&d+grant<=bump&&Jf Vb.s>>34)&15)<freq Y4 d+grant+radiusW*scal<=bump)Zd;Z3 loss=[&]Y2{if
(a<0||b>=N)Zd 0.;Zc Uc[b]Le;Zd res[x]+Ba[y]-(e&Xl*Km*Yh+(e Jn*Kv;}Vi opt=Xi{loss(Ud-1,Jh),loss(Ub,Ud),loss(Jh-1,Tu)});grant=gateW*grant+grantW*opt;Ve d+grant>bump&&Y1,m)){Qb=Xq>=Th?layers:0;if(Ln(s,Qt,m,d+Js,Lw,Qb)){++Uz Zr!Hr)Yl}}}Zr d+Js+Zx*Te<=0){rescue(0);Zf}Z3 Wc=Vo x){Zd d+Js<=Zx*x;}Y8 Xp=Qt.Vl(s,m,Te,Wc)Zr Xp==Zo::X7||Wc(Xp)Y4!Xx&&Xq>=pivot Ya z0=Z4[Ud],z1=Z4[Jh]Y8 pay=Qt.Wa?0:Qt.Xd[Ud]*Qt.Xe(z0,Ud+Tu-Jh)+Qt.Xd[Jh]*Qt.Xe(z1,Ud);rescue(Zx*(pay-Te));}Zf Ve!(Xx==2?fourPrec(W6:Xx?K8(W6:Y1,m))Y4!Xx&&Zc(Vb.s>>50&15)<liftR&&lift(s,m,Qt,Js,Lw,Vb)){Uz++Zr!Hr)Yl}Zf Ve!Xx)turn(s,Qt,m,Xp);Vk{Vq;Qt.Tf(s,m,Xp);}}Vk{if(d<0&&d+(H3)<=0 T2!Q8(W6)Zf Vq;}Uz++Zr!Hr&&(d>0||Tl||Zy!=V2)&&Lb<=B)Yl}Tm();Yl Wx=0;}Ze uint16_t J9 Yj Yj;Vj Vm=0;Yc buildNetEdges(Y4!Kg){Vm=0;Zd;}U4)memset(J9[i],0,sizeof(uint16_t)*N)Yx r=0;r<Kg;++r){Zh X5*Ql=net.p[r];Ym+1<Hs)J9[Ql[k]][Ql[W5]++;}Vm=Kg;}Lp Ka Y2{if(a<0||b<0||a>=N||b>=N||!Vm)Zd 0.0;Zd Yy V2,Za(J9[a][b])/Vm);}Yq Band{using U64=Zv;Yq Kn{U64 a,b;Kn operator&(Kn x)Kf{a&x.a,b&x.b};}Kn operator|(Kn x)Kf{a|x.a,b|x.b};}Yr mark(Zc k){(k<64?a:b)|=Qf(k&63);}Yr del(Zc k){(k<64?a:b)&=~(Qf(k&63))Wu Wz()Kf a?Xn(a):64+Xn(b)Wu pop(Y4 a Ya i=Xn(a);a&=a-1;Zd i Wu i=Xn(b)+64;b&=b-1;Zd i;}Ys has(Zc k)Kf((k<64?a:b)>>(k&63))&1 Wu Y0()Kf __builtin_popcountll(a)+__builtin_popcountll(b);}operator Ys()Kf a||b;}};Ze Kn Y5(Zc i){Zd{i<64?(Qf i)-1:Hm,i<=64?0ULL:(Qf(i-64))-1};}Ze Ua M=128,H=1<<16,W=1024,K=24;Yq Job{Zc at,to,early,late,Q9,X0,Wt,Zz;ll o,p;Kn V7,pref;};Yq Line{Kn rem,due;Zc tm,X0;Z0 hash;Za Xo;};Yq Ed{Za raw,f;Z0 code;Zc src;J8 Kb;};Yq Back{J8 father,Kb;}Y8 Yw=244,degree=15,Jt=112,cap=6;Za Qc=1.;Za fee=0.188,noise=.044,alpha0=.24,disp=.12;Zc cutbin[W*(K+8)]Vi margin=.11,bins=126;Za noise0[4096]Vi wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Yj={}Y8 tries=5,land=2;Za breadth=1.04,capRange=.6,wide=1.4;Hv>select(Yt,X8 Ya n=Yy{N,126,Jt/2+Zu(Jt)}Lo Qi>=chance Ya Xy=Zu(N-n+1)Zr Zu(5)H8)Xy=Zu(2)?0:N-n;Wg(brk,N,1);Zd{Xy,Xy+n}Wu Y0=Yy land,(n+10)/11)Vi He=Uu,cash Yj,Qu Yj;Zc Kw Yj,center[2]Y8 X1=N,Xf Q1 i=1;i<N;i++Ya a=Uw-1],b=Uw]Vi ev=sv(Qq*Yh-Ty(Qq;cash[i]=(ev-grip*(res[a]+Ba[b]))/He+mix*(Vm?Ka(Qq:Wd.strength(Qq);Kw[i-1]=i;}cash[0]=.5;Za g=1.e6;Zc Wz=Zu(N),Xw=Zu(N)Yx r=0;r<tries;r++Ya i=1+Zu(Ho),a=Uw-1]Y8 num=Yy J6[a],14)Zr!num Xv u=X6[a][Zu(num)]Y8 j=Kr Zr!j||abs(j-i)<n/6||abs(j-i)>capRange*N Uh b=cash[i]+cash[j]+(res[a]+Ba[u]-sv(a,u)*Yh+Ty(a,u))/He;if(b<g)Wz=i,Xw=j,g=b;}center[0]=Wz;center[1]=Xw;Za fuzz=wobble*(.5+Qi)Vi w=wide*Yy N,Xi n,Zc(n*(1+Qi))))Yx i=1;i<N;++i Ya d=N;Xs<Y0;j++)d=Yy d,abs(i-center[j]))Vi z=(d*Y0-.42*n)/w;Za near=z;Qu[i]=near+breadth*cash[i]-fuzz*shock[Va Vp];brk[i-1]=0;}J7(Kw,Kw+n-1,Kw+Ho,[&]Y2{Zd Qu[a]<Qu[b];});Ym<n-1;k++Ya i=Kw[k];X1=Yy i,X1);Xf=Xi i,Xf);brk[i-1]=1;}X1=Tq,X1-1);Xf=Yy N,Xf+1)Zr X1<n/6)X1=0;if(N-Xf<n/6)Xf=N;Zd{X1,Xf}Wu Hf=0,tab[H]={},loc[H],own Yj,Jb[M],Uq;Z0 Wl[M]Vi Xo[M][M],share[M],Q7[M],V3,He;ll po[M],pp[M]Y8 pi[M];Job Kb[M];Ed pool[W*(K+8)];Line Xz[W],after[W];Back route[M][W];Band(){RNG gen(212733)Zi Z3&x:Wl)x=gen.Y3();}Za w Y2 Zh{Zj e=Zl[a][b];Zd(e&Xl*V3-(e Jn*Kv;}Yr prepare(Yt,X8,Zc l,Zc r,Ys T9){He=Uu;V3=Yh*Km;Zc m=0;Wg(own,N,-1)Yx i=l;i<r;Ya j=i+1;Y7 j<r&&!brk[j-1])++j;Job&z=Kb[m++];z.at=i;z.to=j;i=j;}Uq=m;if(T9)Tg(Kb,Kb+m);po[0]=pp[0]=pi[0]=0;Z9<m;i++La&z=Kb[i]Y8 a=z.at,b=z.to;Zc low=0,Hd=N;Wq Qy=X2;own[u]=i;low=Xi low,Kh-k+a);Hd=Yy Hd,Qo-k+a);}z.Wt=b-a;z.early=T9?r-Hd-z.Wt:low-l;z.late=T9?r-
low-z.Wt:Hd-l;z.o=Ut;z.p=Uy Zr T9)Qm(z.o,z.p);z.Q9=Z4[T9?b-1:a];z.X0=Z4[T9?a:b-1];po[i+1]=po[i]+z.o;pp[i+1]=pp[i]+z.p;pi[i+1]=pi[i]+z.Wt;Jb[i]=i;}sort(Jb,Jb+m,L2){Zd Kb[i].late<Kb[j].late;});Z9<m;i++)Kb[Jb[i]].Zz=i;Zc Vu=l?Z4[l-1]:N,Y3=r<N?Z4[r]:N;Kb[m].X0=T9?Y3:Vu;Kb[m].Q9=T9?Vu:Y3;Z3 arc=[&]Y2{Zd T9?w(b,a):w(Qq;}Yx Ui<=m;a++Qy=Kb[a].X0,b=a==m?0:a+1,v=Kb[b].Q9;Za z=arc(Jk;Q7[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(T9?Ba[u]-res[v]:res[u]-Ba[v]))+alpha0*(T9?Ba[u]:res[u]));}Z9<=m;i++){Job&d=Kb[i];d.pref={};d.V7={}Zr i<m)V9=d.at;k<d.to;k++Jx=X2 Yx a:(T9?K4[v]:Vz)H4 own[a]>=0&&own[a]!=i)d.V7.mark(own[a]);}Za Qk[K]Y8 nn=0,ind[K]Y8 k=i==m?0:i+1;Xs<=m;j++Qh Vl=arc(d.X0,Kb[j].Q9)-Q7[j]+share[j?j-1:m]-share[i];Xo[L1=Vl/He;if(Vm&&j!=m&&j!=i&&j!=k Qh ns=T9?Ka(Kb[j].Q9,d.X0):Ka(d.X0,Kb[j].Q9)Zr ns>0.01)Vl+=0.12*He*ns;Ve j==m||j==i||j==k Uh z=Vl-disp*He*(.014*abs(pi[k]-pi[j])+.2*Yy 4,Xi{0,Kb[j].early-pi[k],pi[k]-Kb[j].late}))Lo nn==degree&&Qk[nn-1]>=z Xv t=Yy nn,degree-1);Y7 t&&Qk[t-1]<z)Qk[t]=Qk[t-1],ind[t]=ind[t-1],--t;Qk[t]=z;ind[t]=j;nn=Yy nn+1,degree);}Xs<nn;j++)d.pref.mark(ind[j]);}}Yr scan(Zk,X8,Zc l,Zc r,Ys T9,Za Tj){prepare(s,Vb,l,r,T9)Y8 m=Uq;Line*x=Xz,*y=after;x[0]={Y5(m),Y5(m),0,m,0,0}Y8 n=1,Z1=-1,ix=Ts Hd=1.e-12,low=-1.;Zc owner=0,id0=-1;Za ev=fee*He*(.4+1.2*Qi),eta=noise*He*1.7*Qi Vi inv=Qc*Xm/He;ev/=He;eta/=He;Z9<4096;i++)noise0[i]=eta*shock[Va Vp];Ym<m&&n;k++Y4!(k&3)&&Zn>Tj)Xg Zc num=0;Hf++Y8 counts[256]={}Vi floor=low-margin;Kn suffix={~Y5(k+1).a&Y5(m).a,~Y5(k+1).b&Y5(m).b}Yx j=0;j<n;j++La&t=x[j];Kn a=t.rem;Zc w=Jb[t.due.Wz()],expires=Kb[w].late,at=t.tm;if(expires<at Xv v=t.X0;Kn heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Y8 gaps=heads.Y0();Kn Kx=(heads|Kb[v].pref)&a;Zc base=heads.Wz(Lo base+1<m&&a.has(base+1))Kx.mark(base+1)Zr expires==at)Kx={},Kx.mark(w);Y7 Kx Ya i=Kx.pop();Z3&z=Kb[i]Zr z.early>at||z.late<at||(i!=w&&expires<at+z.Wt)||(z.V7&a)Xv g=gaps+Zc(i&&a.has(i-1))+Zc(a.has(i+1))-1;if(g>cap)Zf ll C=0;if(i!=base){Kn b=a&Y5(i);Y7 b Qy=b.Wz()Y8 e;if(u<64){U64 U7=(~b.a)&(Hm<<u)Zr U7){e=Xn(U7);b.a&=(Hm<<e)Tt{e=64;b.a=0;}}Vk{U64 U7=(~b.b)&(Hm<<(u-64));e=64+Xn(U7);b.b&=(Hm<<(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Za d=t.Xo+Xo[v][i]-C*inv;Kn tail=a;tail.del(i)Zr tail.a==suffix.a&&tail.b==suffix.b Qh Xb=d+Xo[i][W5 Zr Xb>Hd)Hd=Xb,Z1=k,owner=j,id0=i;}Z0 h=t.hash^Wl[i]Y8 b=(h+Wl[i]*13585u)H9;Za fit=d-ev*g+noise0[Va&4095]Zr fit<floor&&n>Yw/2&&h!=0 Xv e;if(tab[b]==Hf&&pool[loc[b]].code==h&&pool[loc[b]].Kb==i){e=loc[b]Zr d<=pool[e].raw)Zf counts[cutbin[e]]--Tt tab[b]=Hf,loc[b]=e=num++Y8 bin=84+Zc(Um(fit-low)*bins,-84.,171.));counts[bin]++;cutbin[e]=bin;pool[e]={d,fit,h,j,(J8)i};}}Zc cap=Yw,Hg=255;Y7 Hg>0&&cap>counts[Hg])cap-=counts[Hg--]Zr num>=Yw)low+=(Hg-84)/bins;Vk low=Xi-2.5,low-.2);n Q1 Ui<num&&n<Yw;a++Ya b=cutbin[a]Zr b<Hg||(b==Hg&&--cap<0)Xv j=n++;Z3&c=pool[a]Y8 i=c.Kb;Z3&z=Kb[i];Z3&t=y[j];t=x[c.src];route[k][j]={(J8)c.src,(J8)i};t.Xo=c.raw;t.rem.del(i);t.due.del(z.Zz);t.tm+=z.Wt;t.X0=i;t.hash=c.code;}Qm(x,y);Ve Z1>=0 Ya ids[M];ids[Z1]=id0;ix=owner;V9=Z1-1;k>=0;k--La z=route[k][ix];ids[k]=z.Kb;ix=z.father;}Z3 p=Z4;Zc a=T9?r-pi[Z1+1]:l;Ym<=Z1;k++La&z=Kb[ids[T9?Z1-k:k]]Yx j=z.at;j<z.to;j++)p[a++]=Z4[j];Ve!X3(p))Zd;if(V1>B)Qc=Yy 32.,Qc*1.35);Vk{Qc=Xi 1.,Qc*.91)Zr scoreF(p)>s.F()+1.e-12)s.W1 p),Yl}}}Yr apply(Zk,X8,Za Tj){Y7 Zn<Tj La[l,r]=select(s,Vb)Y8 a=r-l;scan(s,Vb,l,l+a,Zu(2),Tj);}}};Yc polish(Zk,Hl){Z7>firstSucc
(N),lastPred(N);Ys Hh=Hk Y7 Hh&&Zn<Zz){Hh=Zs Zb Ui<N&&Zn<Zz;a++)Zb Wt=1;Wt<=4;Wt++)Zb dir=0;dir<2;dir++)Zb d=1;d<N;d++){Ug m;Xx=0;if(dir==0){T4=a+Wt;Ub=Jh+d-1 Tt{Jh=a;Ub=a+Wt-1;Ud=a-d;Ve Ud<0||Ub>=N||Jh>Ub)Xg Wr Zr Uj,1)>Wj&&Q8(W6){Vq;Hh=Hk}Ve Zn>=Zz)Xg U4 Ya fs=N,lp=-1;Zb v:K4[Uw]])fs=Yy fs,Vy)Yx u:V7[Uw]])lp=Xi lp,Kr);firstSucc[i]=fs;lastPred[i]=lp;}Zb Ui+2<N&&Zn<Zz;++a Ya x=Z4[a],cMax=Yy{Ho,hi[x],firstSucc[a]-1})Yx c=a+2;c<=cMax;++c Ya y=Z4[c]Zr lo[y]>a||lastPred[c]>=a)Zf Ug m{};Xx=1;T4=-1;Ub=c;deltaSwap(W6 Zr Uj,1)>Wj&&Tc(W6){Vq;Hh=Hk Xg}}}}Yl}Yc considerRoute(Zp&Qd,Qz&Wk){Zp Qe;Qe.W1 Wk);Ys improves=Qd.Xb>B?Qe.Xb<Qd.Xb:Qe.Xb<=B&&Qe.F()>Qd.F()+Wj;if(improves&&X3(Wk)){Qd=Lt(Qe);Yv(Qd);}}Yc mergeChains(Zk,X8,Zc X1,Zc Xf,Za Hi){Yq Chain{Z7>jobs,required;Zg<ll>We{0};}Ur[2];Z7>color(N,-1),Qk(N,0)Y8 X4=0;V4 run=1+Zu(6)Yx k=X1;k<Xf;Ya Tj=Yy Xf,k+1+Zu(run))Zi;k<Tj;++k Jx=X2;Chain&c=Ur[X4];color[v]=X4;c Qg.K0;Qk[v]=Zc(c Qg Yi);c.We.Zm c.We.Hn+Kq);}X4^=1;Ve T5.Xc)Zd;Zb d=0;d<2;++d)Zb v:Ur[d]Qg Ya need Q1 u:Vz)if(color[u]==1-d)need=Xi need,Qk[u]);Ur[d].required.Zm need);}V4 n0=Ur[0]Qg Yi,n1=T5 Yi,Tn=2*(n1+1);X9 Xk=-1e100;Ls>dp((n0+1)*Tn,Xk);Zg<Z0 char>Qw(dp Yi,0);V4 Vu=Uv(X1-1),after=Uv(Xf);X9 gainWeight=V0 s.G);Z3 arc=Vo u,W7 gainWeight*sv(Jk V6(Jk;};dp[0]=dp[1]=0;Z9<=n0;++i)Xs<=n1;++j Ya Wf=i*Tn+2*j,k=X1+i+j;if(dp[Wf]==Xk&&dp[Wf+1]==Xk Xv prev0=i?Ur[0]Qg[i-1]:Vu,prev1=j?T5[j-1]:Vu;ll Lg=L0+Yn[X1]+Ur[0].We[i]+Ur[1].We[j]Yx d=0;d<2;++d Ya h=d?j:i,other=d?i:j;Zh Chain&c=Ur[d]Zr h==Zc(c Qg Yi)||c.required[h]>other Xv v=c Qg[h]Zr k<Vv||k>Vn Uh f0=dp[Wf]+arc(prev0,v),f1=dp[Wf+1]+arc(prev1,v)Y8 dest=d?Wf+3:Wf+Tn;dp[Lr=Xi f0,f1)-Hi*Za(Lg*Vw)/B;Qw[Lr=f1>f0;}}Zc i=n0,j=n1,off=i*Tn+2*j;Zc d=dp[off+1]+arc(T5.Hn,after)>dp[off]+arc(Ur[0]Qg.Hn,after);Z7>p=Z4;V9=Xf-1;k>=X1;--k Ya Qn=Qw[i*Tn+2*j+d];Kp=d?T5[--j]:Ur[0]Qg[--i];d=Qn;}Un;}Yc Hj(Zk,X8,Zc Yw,Zc maxRun,Za Hi,Hl){Yq Unit{Zc begin,end,earliest,latest;ll We,Zy;};Zg<Unit>Uq;Z7>owner(N)Uf Ya b=Yy N,a+1+Zu(maxRun));Unit u{a,b,0,N,Ut,Uy}Yx h=a;h<b;++h Jx=Z4[h];owner[v]=Uq Yi;u.earliest=Xi u.earliest,Vv-(h-a));u.latest=Yy u.latest,Vn-(h-a));}Uq.Zm u);a=b;}V4 n=Uq Yi;Yw=Yy Yw,n);V4 masks=1<<(Yw-1),Jt=2*Yw,Wy=masks*Jt;X9 Xk=-1e100;Z7>needed(n*Yw,0)Yx Xz=0;Xz<n;++Xz)Zb t=0;t<Yw&&Xz+t<n;++t){Zh Unit&u=Uq[Xz+t]Yx h=u.begin;h<u.end;++h)Zb p:V7[Z4[h]]Ya idx=owner[p]Zr idx>=Xz&&idx!=Xz+t)needed[Xz*Yw+t]|=1<<(idx-Xz);}}X9 V3=V0 s.G);Ls>link(n*(4*Yw+1))Yx Ui<n;++a)Zb b=Tq,a-2*Yw);b<Yy n,a+2*Yw+1);++b Ya x=Z4[Uq[a].end-1],y=Z4[Uq[b].begin];link[a*(4*Yw+1)+2*Yw+b-a]=V3*sv(x,y)V6(x,y);}Ls>dp(Wy,Xk),Y3(Wy);Zg<Z0 J8>back((n+1)*Wy);Z7>Y0(masks),advance(1<<Yw)Yx m=1;m<masks;++m)Y0[m]=Y0[m>>1]+(m&1)Yx m=1;m<(1<<Yw);++m)advance[m]=(m&1)?1+advance[m>>1]:0;dp[Yw-1]Q1 Jc=0;Jc<n;++Jc Y4(Jc&7)H8&&J0;fill(Y3.Yk,Y3.Qp,Xk)Yx m=0;m<masks;++m Ya Xz=Jc-Y0[m]Zr Xz<0||Xz>=n Xv Jd=m<<1;if(n-Xz<Yw&&(Jd>>(n-Xz))Xv Wv=Uq[Xz].begin;ll Lg=L0+Yn[Wv]Yx U7=Jd;U7;U7&=U7-1){Zh Z3&u=Uq[Xz+Xt(U7)];Wv+=u.end-u.begin;Lg+=u.We Wu Ju=((1<<Yy Yw,n-Xz))-1)&~Jd Zi;Ju;Ju&=Ju-1 Ya t=Xt(Ju),b=Xz+t Zr(needed[Xz*Yw+t]&~Jd)||Wv<Uq[b].earliest||Wv>Uq[b].latest Xv combined=Jd|(1<<t),Ja=advance[combined],dest=(combined>>(Ja+1))*Jt+Yw+t-Ja;Za Z1=Xk;Zc Q7 Q1 z=0;z<Jt;++z Qh Qu=dp[m*Jt+z]Zr Qu==Xk Xv a=Xz+z-Yw;if(a>=0)Qu+=link[a*(4*Yw+1)+2*Yw+b-a]Zr Qu>Z1){Z1=Qu;Q7=m*Jt+z;}Ve Z1==Xk)Zf Z1-=Hi*Za(Lg*Uq[b].Zy)/B;if(Z1>Y3[Lr){Y3[Lr=Z1;back[(Jc+1)*Wy+Lr=Q7;}}}dp.Qm(Y3)Wu z=max_element
(dp.Yk,dp.Yk+Jt)-dp.Yk Zr dp[z]==Xk)Zd;Z7>p(N)Y8 end=N;Zb Jc=n;Jc>0;--Jc Ya Xz=Jc-Y0[z/Jt],idx=Xz+z%Jt-Yw;Zh Z3&u=Uq[idx];end-=u.end-u.begin;copy(Lv+u.begin,Lv+u.end,p.Yk+end);z=back[Jc*Wy+z];}Un;}Yc exactBudget(Zk Y4 N>18||Lb<=B)Zd;T8,L0),Z1(W0,B+1);Zg<Z0 char>Qw(W0);Z7>need(N,0)Jj)Zb p:Vz)Jl|=1<<p;Z1[0]Q1 Vr=0;Vr<W0;++Vr Y4 Vr)Lg[Vr]=Lg[Vr&(Vr-1)]+O[Xt(Vr)]Zr Z1[Vr]>B Xv Wv=Qx(Vr)Yx X1=(W0-1)^Vr;X1;X1&=X1-1 Jx=Xt(X1)Zr(Jl&~Vr)||Wv<Vv||Wv>Vn)Zf ll Xb=Z1[Vr]+Lg[Vr]*Ws Y8 dest=Vr|(1<<v)Zr Xb<Z1[Lr){Z1[Lr=Xb;Qw[Lr=v;}}Ve Z1.Hn<=B){Z7>p(N)Y8 Vr=W0-1;V9=Ho;k>=0;--k){Kp=Qw[Vr];Vr^=1<<Kp;}s.W1 p);Yl}}Yc exactBitmaskDP(Zk,Hl Y4 N<2||N>15||J0;T8,L0)Yx m=1;m<W0;++m)Lg[m]=Lg[m&(m-1)]+O[Xt(m)];Z7>need(N,0)Jj)Zb u:Vz)Jl|=1<<u;Z3 Jm>{X9 NEG=-1e100;Ls>dp(Zq)W0*N,NEG);Zg<uint8_t>par(Zq)W0*N,255)Vi cw=Zy*Xm;Ke H4!Jl&&Vv==0)dp[Zq)(1<<v)*N+v]=-cw*(Za)(L0*Ws)Yx m=1;m<W0;++m Y4(m&1023)H8&&J0{}Y8 Wv=Qx(m)Zr Wv>=N)Zf ll c=Lg[m];X9*Ql=&dp[Zq)m*N]Yx U7=((W0-1)^m);U7;U7&=U7-1 Jx=Xt(U7)Zr(Jl&~m)||Wv<Vv||Wv>Vn Uh costTerm=cw*(Za)(c*Ws),J5=NEG;Zc bestU=-1;Zb ub=m;ub;ub&=ub-1 Qy=Xt(ub)Vi Qu=Ql[u]Zr Qu<=-1e90 Uh nv=Qu+V3*sv(Jk V6(Jk-costTerm;if(nv>J5){J5=nv;bestU=u;}Ve bestU>=0){Zw idx=Zq)(m|(1<<v))*N+v;if(J5>dp[idx]){dp[idx]=J5;par[idx]=(uint8_t)bestU;}}}}Zc bestLast=-1;Za bestVal=NEG;Ke Qh Qu=dp[Zq)(W0-1)*N+v]Zr Qu>bestVal){bestVal=Qu;bestLast=v;}Ve bestLast<0)Zd{};Z7>p(N)Y8 m=W0-1,W9=bestLast;V9=Ho;k>=0;--k){Kp=W9;Zc Qn=par[Zq)m*N+W9];m^=(1<<W9);W9=Qn;}Zd p;}Vi Zy=V2;Zb iter=0;iter<5&&Zn<Zz;++iter Qh V3=V0(Xa?s.G:Jq.G));Z3 p=Q3=V1;Lf,0.5*(V2+Zy));}}Kd smallSearch(Zk,Hl){Z7>Wk(N),need(N)Jj)Zb u:Vz)Jl|=1<<u;Z0 visits=0;Ys stopped=Zs Z3 dfs=[&](Z3&&self,Zc k,Zc Vr,ll Lg,ll Xb,Za g,Za e)->Yr{if((++visits&4095)H8&&Zn>=Zz)stopped=Hk if(stopped||Xb>B)Zd;if(k==N Qh f=logq(g)-Za(Xb)/B-0.002*e;if(f>U8){s.W1 Wk);Yl}Zd;}Ke H4!(Vr&(1<<v))&&Vn<k)Zd;Ke Y4(Vr&(1<<v))||(Jl&~Vr)||Vv>k Xv X0=k?Wk[k-1]:-1;Wk[k]=v;self(self,k+1,Vr|(1<<v),Lg+Kq,Xb+Vw*Lg+POUT[v]*Kq,g+sv(X0,v),e+rv(X0,v));}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;}Yc exactWindowDP(Zk,Hl Y4 N<=15||J0;Zg<Z7>>C(N+1);Zg<ll>forcedO(N+1,L0)Y8 maxC=0;Ym<=Hs){Ke Y4 Vn<k)forcedO[k]+=Kq;Yz Vv<k&&Vn>=k)C[k].K0;}maxC=Xi maxC,Wp C[k]Yi)Zr maxC>20)Zd;}Zg<Z7>>bitOf(N+1,Z7>(N,-1));Ym<=Hs)Zb Hw<Wp C[k]Yi;++b)Hu[C[k][b]]=b;Z3 Jm>{Yq St{Zj Vr;X5 X0;Za Qu;Zc Qw;};Zg<Zg<pair<X5,X5>>>Hc(N+1);Zg<Zg<St>>lay(2);lay[0].Zm{0u,-1,0.0,-1});Ua HSIZE=1<<20,MAX_ST=24576;Zg<Zv>hkey(HSIZE,Hm);Z7>hval(HSIZE,-1),To;To.reserve(16384);Ym<Hs Y4(k&7)H8&&J0{}Y8 mustBitMask=0,Jv=-1;Z7>elig;Ke)if(Vv<=k&&Vn>=k){elig.K0 Zr Vn==k Y4 Hu[v]>=0)mustBitMask|=1<<Hu[v];Vk Jv=v;}}Zc szK=Wp C[k]Yi,nextBit[22]Yx Hw<szK;++b)nextBit[b]=bitOf[W5[C[k][b]];Yq EI{Zc v,ob,nb;Zj preq;};Zg<EI>einf;Zb v:elig){Ys blk=Zs Zj preq Q1 u:Vz Y4 Qo<k Xv bu=Hu[u]Zr bu>=0)preq|=1u<<bu;Vk{blk=Hk Xg}Ve!blk)einf.Zm{v,Hu[v],bitOf[W5[v],preq});}Z3&curL=lay[k&1];Z3&Jw=lay[!(k&1)];Jw.clear()Yx Wv:To){hkey[Wv]=Hm;hval[Wv]=-1;}To.clear()Yx si=0;si<Wp curL Yi;++si){Zh St&st=curL[si];Zj missM=Kz mustBitMask&~st.Vr;Zc nMiss=Qx(missM)+(Jv>=0?1:0)Zr nMiss>1)Zf ll Lg=forcedO[k];Zj mm=st.Vr,proj=0;Y7 mm Ya b=Xt(mm);mm&=mm-1;Lg+=O[C[k][b]]Y8 nb=nextBit[b]Zr nb>=0)proj|=1u<<nb;}for(Zh Z3&ei:einf Jx=ei.v;if(ei.ob>=0&&((st.Vr>>ei.ob)&1u)T2 nMiss==1 Y4 Jv>=0 Y4 v!=Jv)Zf}Yz ei.ob<0||!((missM>>ei.ob)&1u))Zf Ve(ei.preq&~st.Vr)!=0)Zf Zj nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Vi lk=st.X0>=0?(V3*sv(st.X0,v)V6(st.X0,v)):0.0;Za nv=st.Qu
+lk-Zy*Za(Lg*Ws)*Xm;Zv Wl=((Zv)nm<<10)|(Zv)(v+1)Y8 h=Jf Wl*0x9e3779b97f4a7c15ULL)>>(64-20));Y7 hkey[h]!=Hm&&hkey[h]!=Wl)h=(h+1)&(HSIZE-1)Zr hkey[h]==Hm){hkey[h]=Wl;hval[h]=Wp Jw Yi;To.Zm h);Jw.Zm{nm,(X5)v,nv,si})Tt{Zc ix=hval[h]Zr nv>Jw[ix].Qu){Jw[ix].Qu=nv;Jw[ix].Qw=si;}}}Ve Jw.Xc)Zd{}Zr Jw Yi>MAX_ST){J7(Jw.Yk,Jw.Yk+MAX_ST,Jw.Qp,[](Zh St&a,Zh St&b){Zd a.Qu>b.Qu;});Jw.U6(MAX_ST);}Hc[W5.reserve(Jw Yi)Zi Z3&v:Jw)Hc[W5.emplace_back(v.X0,v.Qw);}Z3&fin=lay[N&1]Zr fin.Xc)Zd{}Y8 bi Q1 i=1;i<Wp fin Yi;++i)if(fin[i].Qu>fin[bi].Qu)bi=i;Z7>ord(N)Y8 ci=bi;V9=N;k>=1;--k){ord[k-1]=Hc[k][ci].Wz;ci=Hc[k][ci].Xw;}Zd ord;}Vi Zy=V2;Zb it=0;it<5&&Zn<Zz;++it Qh V3=V0(Xa?s.G:Jq.G));Z3 p=Q3=V1 Vi prevBest=U8;Lf,0.5*(V2+Zy));Yz it>=1&&fabs(U8-prevBest)<Wj)Xg}}Zc main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;X9 TL=atof(envs("ROUTE_TL","4.75"));RNG Vb(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);readAll();N=Wp Xu;L0=Xu;B=Xu;Qv.U6(N);O.U6(N);L6.U6(N);POUT.U6(N);Qsum=0;Ue){Qv[i]=readReal();O[i]=Xu;L6[i]=Xu;POUT[i]=Xu;Qsum+=Qv[i];anchorCost+=L6[i]*L0+O[i]*POUT[i];}SR.assign(Zq)N*N,0)Kj<Zq)N*N;i++)SR[i]=Yy readMilli(),100000u)Kj<Zq)N*N;i++)SR[i]|=Yy readMilli(),1000u)<<17;Zc M=Wp Xu;K4.W3,{});V7.W3,{})Yx e=0;e<M;e++Qy=Wp Xu-1,v=Wp Xu-1;K4[u].K0;Vz.Zm u);}lo.U6(N);hi.U6(N);Ue){lo[i]=Wp Xu-1;hi[i]=Wp Xu-1;}U=Qsum+100.0*(Ho);Xm=V2/(Za)B;propagateWindows();Ue)data0[i]={Zc(O Lz,Tw}Vi maxRowS Q1 Ui<N;a++Qh m Q1 Hw<N;b++)m=Xi m,sv(Qq);maxRowS+=m;}Tb=Xi V2,Qsum+0.7*maxRowS);toll=.15;slotPrices();K9(V2/Tb);U0;Zg<pair<string,Z7>>>Q5;Z7>edf=Ky[](Zc,W7 Vt(v);}Lo edf.Xc||!X3(edf)){V5 none(N,0);edf.clear();edfFrom(none,0,&edf);}Q5.Zm{"edf",edf}Lo N>1)Q5.Zm{"sidney",Q4(sidneyOrder(Tz 0.14,Zn+0.55)))}Lo N>1)Q5.Zm{"nn",Ky[](Zc X0,W7 X0<0?1e-9*Vt(v):wEdge(X0,v);})})Vi Qs=0;if(N>1&&N<=600)Q5.Zm{"cc",Q4(cycleCoverPath(Qs))}Lo N>10)jointSeeds(Q5,Vb,TL*0.13);Zp W9;Ys have=Zs Za bestSeedF=-Z8;ll Wh=numeric_limits<ll>::Xi)Zi Z3&[name,p]:Q5 Y4!X3(p))Zf ll c=V1 Vi f=scoreF(p);Ys better=!have||(c<=B&&(Wh>B||f>bestSeedF))||(c>B&&Wh>B&&c<Wh)Zr better){W9.W1 p);have=Hk bestSeedF=f;Wh=c;}Ve!have Y4!X3(edf))Zd 1;W9.W1 edf);}Yv(W9);Ys exact=N<=10&&smallSearch(W9,TL*0.8)Zr N>=2&&!exact){exactBudget(W9)Zr N<=15)exactBitmaskDP(W9,Tz 0.30,Zn+0.6));Vk exactWindowDP(W9,Tz 0.25,Zn+0.45)Lo W9.Xb>B){Hj(W9,Vb,7,1,1e10,TL*0.2)Yx Jp=0;Jp<8&&W9.Xb>B&&Zn<TL*0.18;++Jp)mergeChains(W9,Vb,0,N,1e6)Yx restart=0;W9.Xb>B&&Zn<TL*0.96;++restart){Zp Tp=W9;if(restart%3==1){Zh Z3&p=Q5[Zu(Q5 Yi)].Xw;if(X3(p))Tp.W1 p);}budgetPhase(Tp,Vb,Tz 0.96,Zn+TL*0.065)Lo Tp.Xb<W9.Xb)W9=Lt(Tp)Zr W9.Xb>B)Hj(W9,Vb,7,1+Zu(5),1e10,TL*0.96);}}Yv(W9);{Zc mobility=0;U4)mobility+=hi[i]-lo[i]Vi cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;anneal(W9,Vb,TL*(N<50?.962:cutoff),.7);W9=Xa?W9:Jq;if(N>=50&&!Xa Qh tm=Zn Zr Kg)Lx(W9,Tz.945,tm+TL*0.05));buildNetEdges()Vi preBF=U8;Ze Band w;w.apply(W9,Vb,TL*.99)Zr Kg&&U8>preBF+Wj&&Zn<TL*.990){W9=Jq;Lx(W9,Tz.992,Zn+TL*0.015),Tq,Kg-960));}}Ve Kg&&!Xa){Zp b=Jq;Lx(b,Tz.995,Zn+TL*0.02));}Zp s=Xa?W9:Jq;polish(s,TL*0.994)Zr!Xa&&Zn<TL){s=Jq;polish(s,TL);}}Qz&out=Xa?W9.p:Jq.p;string buf Qj){buf+=to_string(out[mirrored?Ho-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;}
