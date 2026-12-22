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
static double elapsed(){double wall=chrono::duration<double>(chrono::steady_clock::now()-T_START).count();if(!CPU_BUDGET)return wall;static double lastWall=-1.0,lastCPU=0.0;if(wall-lastWall>0.005){double c=processCPU();lastCPU=c>=0.0?c:wall;lastWall=wall;}double cpu=lastCPU+(wall-lastWall);return max(cpu,wall*(4.75/4.82));}
#else
static double elapsed(){double wall=chrono::duration<double>(chrono::steady_clock::now()-T_START).count();if(!CPU_BUDGET)return wall;double cpu=double(clock()-CPU_START)/CLOCKS_PER_SEC;return max(cpu,wall*(4.75/4.82));}
#endif
#define Za double
#define Zb for(int
#define Zc int
#define Zd return
#define Ze static
#define Zf vector
#define Zg )continue;
#define Zh continue;
#define Zi const
#define Zj ;for(
#define Zk uint32_t
#define Zl State&s
#define Zm junction
#define Zn push_back(
#define Zo WindowPenalty
#define Zp elapsed()
#define Zq (size_t
#define Zr ;if(
#define Zs State
#define Zt false;
#define Zu shortlist
#define Zv rng.range
#define Zw uint64_t
#define Zx size_t
#define Zy deadline
#define Zz price
#define Z0 unsigned
#define Z1 pressure
#define Z2 range
#define Z3 s.p
#define Z4 auto
#define Z5 v=0;v<N;
#define Z6 Ze inline
#define Z7 Zf<Zc
#define Z8 numeric_limits<Za>::infinity()
#define Z9 ){Zc
#define Ya Zb i=0;i
#define Yb Zd Zt
#define Yc Ze void
#define Yd Zb u=0;u<N;u++)
#define Ye Zb u=0;u<N;u++
#define Yf best
#define Yg Zl,Zi Move&m
#define Yh [505]
#define Yi s.pos
#define Yj .size()
#define Yk s.invQG
#define Yl begin()
#define Ym offerBest(s);
#define Yn s.PO
#define Yo Zb u=0;u<N;
#define Yp Zb k=0;k
#define Yq struct
#define Yr void
#define Ys s.PP
#define Yt bool
#define Yu offerBest
#define Yv Zd true;
#define Yw width
#define Yx Zi Zl
#define Yy ;Zb
#define Yz else
#define Y0 min(
#define Y1 count
#define Y2 precedenceBlock(s
#define Y3 (Zc a,Zc b)
#define Y4 next
#define Y5 prefix
#define Y6 while(IN[IP]>='0'&&IN[IP]<=
#define Y7 while(
#define Y8 ;Zc
#define Y9 sizeof(Zc)
#define Xa cost
#define Xb ){if(
#define Xc front
#define Xd Zo::distance
#define Xe right
#define Xf empty()
#define Xg break;
#define Xh mainPass
#define Xi Z9 a=m.a,b=m.b,c
#define Xj max(
#define Xk recent
#define Xl impossible
#define Xm 524287)
#define Xn INV_B
#define Xo __builtin_ctzll
#define Xp value
#define Xq distance
#define Xr diff
#define Xs constexpr
#define Xt __builtin_ctz
#define Xu readInt()
#define Xv weight
#define Xw [&](Zc
#define Xx start
#define Xy last
#define Xz left
#define X0 Z3[k]
#define X1 validOrder
#define X2 side
#define X3 fraction
#define X4 Zg Zc
#define X5 m.type
#define X6 Zb j=0;j
#define X7 int16_t
#define X8 preferred
#define X9 RNG&rng
#define Va Ze Zc
#define Vb Zi Za
#define Vc rng
#define Vd total
#define Ve iters
#define Vf Yz if(
#define Vg 131071)
#define Vh scale
#define Vi forbidden
#define Vj Ze Za
#define Vk ;Za
#define Vl }if(
#define Vm delta
#define Vn netEdgeTotal
#define Vo &65535
#define Vp applyMove(s,m)
#define Vq frac
#define Vr mask
#define Vs >>17)
#define Vt hi[v]
#define Vu smithRatio
#define Vv before
#define Vw lo[v]
#define Vx PIN[v]
#define Vy Zb Z5
#define Vz Yi[v]
#define V0 Vc.Y4()
#define V1 pred[v]
#define V2 1.0/Xj 1.0,Qsum+
#define V3 second
#define V4 fullCost(p)
#define V5 1.0
#define V6 slope
#define V7 Zi Zc
#define V8 m.c
#define V9 Zf<char>
#define Ua -0.002*rv
#define Ub pred
#define Uc coalFwd
#define Ud Zb k
#define Ue x=Z3[a],y=Z3
#define Uf clamp(
#define Ug BEST.p.Xf
#define Uh Ya<N;i++
#define Ui Yy a=0;a<N;
#define Uj Move
#define Uk a=0;a
#define Ul deltaF(s,m
#define Um m.a
#define Un (IN[IP++]-'0')
#define Uo s.at
#define Up Z3[i
#define Uq considerRoute(s,p)
#define Ur dGi;s.Ei+=m.dEi;s.syncGE(
#define Us coalBwd
#define Ut units
#define Uu chain
#define Uv Za Zz,Za Z1
#define Uw Yn[b]-Yn[a]
#define Ux .001+38*Y0.01,Yk)
#define Uy Ys[b]-Ys[a]
#define Uz accepted
#define U0 r.Z2
#define U1 IN[IP]==
#define U2 v:succ[u]
#define U3 Vy v++)if(rem[v]
#define U4 resize
#define U5 bits
#define U6 BEST_F
#define U7 invT
#define U8 multiplier
#define U9 reject
#define Wa memory0
#define Wb tokens
#define Wc offset
#define Wd bestSeedCost
#define We u][v]
#define Wf 1e-12
#define Wg order
#define Wh key
#define Wi carry
#define Wj feasibleSamples
#define Wk Z6 Yt
#define Wl Zg Za
#define Wm (Zc)
#define Wn Ud=a;k<b;k++
#define Wo deltaBlock(s,m)
#define Wp Vx+O[v]*POUT[v]
#define Wq len
#define Wr ;}Zc
#define Ws pos
#define Wt BADN
#define Wu cells
#define Wv first
#define Ww size
#define Wx fill_n
#define Wy init(
#define Wz >>32)
#define W0 assign(N
#define W1 k+1]
#define W2 Zc v){Zd
#define W3 Ya<N;++i
#define W4 Xa+=m.dC;s.Gi+=m.Ur)
#define W5 cur
#define W6 rebuild
#define W7 prevDepth
#define W8 costPrice
#define W9 incumbent
#define Qa candidate
#define Qb 1ULL<<
#define Qc .jobs
#define Qd ){Za
#define Qe Vc.uni()
#define Qf ;Yp<N;k++
#define Qg rank
#define Qh swap
#define Qi hi[u]
#define Qj end()
#define Qk memcpy
#define Ql coverBound
#define Qm parent
#define Qn __builtin_popcount
#define Qo Z9 u
#define Qp Zi Z7>
#define Qq win.Vd
#define Qr a,b)
#define Qs ;memmove(p
#define Qt val
#define Qu Zc((
#define Qw =0;Zb
#define Qx cutoff=Xj 0.,ans.Wh-noise)-center
#define Qy solveLinear(V6,Zz)Zr p.Xf)Xg ll c
#define Qz repairToward
#define Q0 seeds
#define Q1 row
#define Q2 alpha
#define Q3 depth
#define Q4 prior
#define Q5 feasibleMove
#define Q6 freeAll
#define Q7 from
#define Q8 shift
#define Q9 dueOrder
#define Ja layer
#define Jb selected
#define Jc m.dGi
#define Jd m.dEi
#define Je Xk.Y1
#define Jf Yy Z5++v
#define Jg u,v)
#define Jh need[v]
#define Ji solveLinear=[&](Za V6,Za Zz)->Z7
#define Jj >>19)
#define Jk prepareIncoming()
#define Jl back
#define Jm edgeScale
#define Jn coin
#define Jo extension
#define Jp lastTrial
#define Jq span
#define Jr available
#define Js mustFresh
#define Jt nxtL
#define Ju Z9 v
#define Jv makeCandidates()
#define Jw Xh&&Zu
#define Jx Z3.data()
#define Jy s,Vc,m
#define Jz Zp>=Zy)Zd
#define J0 refreshValues(s);refreshBad(s)
#define J1 v=0;Y6'9')v=v*10
#define J2 x=Z3[p1],y=Z3[p2
#define J3 Yg Xi=m.j,d=V8+1
#define J4 bestV
#define J5 PREFN
#define J6 nth_element
#define J7 short
#define J8 netEdgeFreq
#define J9 netStrength
#define Ka job
#define Kb Ze Z7
#define Kc Vy++v
#define Kd Zi{Zd
#define Ke m.b
#define Kf lo[u]
#define Kg s,m)
#define Kh r.Y4()
#define Ki Zj Zx i=0;i
#define Kj ;Zi Zk M=0x1FFFFu;Jc=Qu n1&M)
#define Kk 56&15)<activeP&&na)u=active[(
#define Kl .001
#define Km BEST
#define Kn prev
#define Ko Mask
#define Kp m.dC
#define Kq p[k]
#define Kr O[v]
#define Ks Yi[u]
#define Kt y==x||y==x+1)Yb
#define Ku Y3{Zd(a<0||b<0)
#define Kv changed
#define Kw .000002
#define Kx ranking
#define Ky choices
#define Kz scheduleBy(
#define K0 (Zk)
#define K1 Zn v)
#define K2 Zl,Zo&w
#define K3 Xk.Y4[u][
#define K4 Zz=Y0 1e6,Zz*2.5+0.5);Vf Zz
#define K5 succ
#define K6 flow
#define K7 remCount
#define K8 lambda
#define K9 precedenceSwap
#define Ha trace
#define Hb high
#define Hc unit
#define Hd generation
#define He minbin
#define Hf improved
#define Hg costWeight
#define Hh frontierSearch
#define Hi Ze Yt
#define Hj Za Zy
#define Hk ~0ULL
#define Hl N-1
#define Hm template<class
#define Hn N;++k
#define Ho crossed[u]
#define Hp bitOf[k]
#define Hq pair<Zc,Zc
#define Hr b=0;b
#define Hs temp+(b-a)
#define Ht Z9 p1=Um,p2=V8
#define Hu Uj m Zr!propose(Jy)Wl d=Ul
#define Hv Za)Gi*0.001;E=(Za)Ei*0.001
#define Hw ;Jd=Qu n1 Vs+(n2 Vs+(n3 Vs
#define Hx Jd+=Qu t Vs+(z Vs)-Qu l Vs
#define Hy Wi>=0?Wi:coins[V0&4095]/U7
#define Hz )if(
#define H0 Zi Yg Xi=V8,lenA=b-a,lenB
#define H1 seen
#define H2 ==0
#define H3 true;
#define H4 >>16
#define H5 0;Za
#define H6 ){Z4
#define H7 s.Xa
#define H8 =Uo(i+1)
#define H9 ]Zr v<0)Yb
#define La Yx,RNG&r,Uj&m
#define Lb ;Zk e=Zm[x][y]
#define Lc Uq Zr c>B)K4>V5)Zz=Xj V5
#define Ld ctx
#define Le ANC_W
#define Lf indeg
#define Lg place
#define Lh fresh
#define Li merit
#define Lj )Zr
#define Lk Z6 Za
#define Ll Yh Yh
#define Lm Yb Zc
#define Ln Xs Zc
#define Lo dest]
#define Lp Zf<Za
Yq RNG{Zw s;explicit RNG(Zw x):s(x?x:88172645463325252ULL){}Zw Y4(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Za uni(){Zd(Y4()>>11)*(V5/9007199254740992.0)Wr Z2(Zc n){Zd Wm(((Y4()Wz*(Zw)K0 n)Wz;}};Ze Zi char*envs(Zi char*k,Zi char*d){Zi char*v=getenv(k);Zd v?v:d;}Ze V9 IN;Ze Zx IP=0;Yc readAll(){IN.U4(1<<22);Zx Wq=0 Zj;;Xb Wq==IN Yj)IN.U4(IN Yj*2);Zx r=fread(IN.data()+Wq,1,IN Yj-Wq,stdin)Zr r==0)Xg Wq+=r;}IN.U4(Wq);IN.Zn 0);}Yc skipWs(){Y7 IN[IP]&&(U1' '||U1'\n'||U1'\r'||U1'\t'||U1'\v'||U1'\f'))IP++;}Ze ll Xu{skipWs();ll J1+Un;Zd v;}Ze Zk readMilli(){skipWs();Zk J1+K0 Un;v*=1000;if(U1'.'){IP++;Zk Vh=100;Y6'9'){v+=Vh*K0 Un;Vh/=10;}}Zd v;}Vj readReal(){skipWs()Vk J1+Un Zr U1'.'){IP++Vk f=0.1;Y6'9'){v+=Un*f;f*=0.1;}}Zd v;}Va N;Ze ll L0,B;Ze Lp>Qv;Ze Zf<ll>O,PIN,POUT;Ze Zf<Zk>SR;Ze Zf<Z7>>K5,Ub;Kb>lo,hi;Vj Qsum,U;Z6 Zk sr Ku?0u:SR[Zq)a*N+b];}Lk sv Ku?0.0:(Za)(SR[Zq)a*N+b]&0x1FFFFu)*0.001;}Lk rv Ku?0.0:(Za)(SR[Zq)a*N+b]Vs*0.001;}Lk logq(Za G){Zd U==0?0.0:log(Xj Qsum+G,Wf));}Vj Xn=V5;Lk dlogqFast(Za G,Za invQG,Za dG Xb U==0)Zd 0.0;if(invQG>V5||Qsum+G+dG<V5)Zd logq(G+dG)-logq(G)Vk x=dG*invQG;if(x>=0.05||x<=-0.05)Zd logq(G+dG)-logq(G);Zd x*(V5-x*(0.5-x*(V5/3.0-x*0.25)));}Lk fastAccept(Za z Qd zc=z>-20.0?z:-20.0;zc=zc<0.0?zc:0.0;int32_t U5=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Qk(&r,&U5,sizeof r)Vk v=z>-20.0?(Za)r:0.0;Zd z>=0.0?V5:v;}Hi mirrored;Ze ll anchorCost;Ze ll fullCost(Qp&p){ll Ld=0,c=anchorCost;Zb a:p){c+=PIN[a]*Ld;Ld+=O[a];}Zd c;}Yc fullGEi(Qp&p,ll&Gi,ll&Ei){Gi=Ei=0;Yp+1<N;k++){Zk v=SR[Zq)Kq*N+p[W1];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Yc fullGE(Qp&p,Za&G,Za&E){ll Gi,Ei;fullGEi(p,Gi,Ei);G=(Hv;}Vj scoreF(Qp&p Qd G,E;fullGE(p,G,E);Zd logq(G)-(Za)V4/(Za)B-0.002*E;}Hi X1(Qp&p Xb(Zc)p Yj!=N)Yb Z7>Ws(N,-1)Qf Xb Kq<0||Kq>=N||Ws[Kq]!=-1)Yb Ws[Kq]=k;}Yd{if(Ws[u]<Kf||Ws[u]>Qi)Yb Zb U2)if(Ws[u]>=Ws[v])Yb}Yv}Yq Data{Zc o,p;X7 e,l;};Ze Data data0 Yh;Kb>topo;Va Le=0;Ze Zf<Zw>ANC_BS,DESC_BS;Wk isAnc Y3{Zd(ANC_BS[Zq)a*Le+(b>>6)]>>(b&63))&1ULL;}Wk hasInter Y3{Zi Zw*da=&DESC_BS[Zq)a*Le],*ab=&ANC_BS[Zq)b*Le]Yy w=0;w<Le;++w)if(da[w]&ab[w])Yv Yb}Wk canBeAdj Y3{Zd a!=b&&!isAnc(Qr&&Xj lo[a]+1,lo[b])<=Y0 hi[a]+1,hi[b])&&!hasInter(Qr;}Yc propagateWindows(){Z7>Lf(N,0);Yd Zb U2)Lf[v]++;topo.clear();Z7>st;Yd if(!Lf[u])st.Zn u);Y7!st.Xf Qo=st.Jl();st.pop_back();topo.Zn u)Yy U2 Hz--Lf[v]H2)st.K1 Wr W=(N+63)/64;Le=W;Zf<Zw>desc(Zq)N*W,0),anc(Zq)N*W,0)Yy i=Hl;i>=0;i--Qo=topo[i]Yy U2){desc[Zq)u*W+v/64]|=Qb(v%64)Yy w=0;w<W;w++)desc[Zq)u*W+w]|=desc[Zq)v*W+w];}}Uh Ju=topo[i]Yy u:V1){anc[Zq)v*W+u/64]|=Qb(u%64)Yy w=0;w<W;w++)anc[Zq)v*W+w]|=anc[Zq)u*W+w];}}ANC_BS=anc;DESC_BS=desc;Z4 members=[&](Zi Zf<Zw>&bs,Zc u){Z7>out;Zb w=0;w<W;w++){Zw x=bs[Zq)u*W+w];Y7 x Z9 b=Xo(x);out.Zn w*64+b);x&=x-1;}}Zd out;}Yy round=0;round<4;round++){Yt Kv=Zt Zb i=Hl;i>=0;i--Qo=topo[i];Z7>d=members(desc,u)Zr d.Xf Zg Z7>hs;Zb v:d)hs.Zn Vt);sort(hs.Yl,hs.Qj)Y8 Yf=Qi Zj Zx k=0;k<hs Yj;k++)Yf=Y0 Yf,hs[k]-Wm(k+1)Lj Yf<Qi){Qi=Yf;Kv=H3}}Uh Ju=topo[i];Z7>a=members(anc,v)Zr a.Xf Zg Z7>ls;Zb u:a)ls.Zn Kf);sort(ls.rbegin(),ls.rend())Y8 Yf=Vw Zj Zx k=0;k<ls Yj;k++)Yf=Xj Yf,ls[k]+Wm(k+1)Lj Yf>Vw){Vw=Yf;Kv=H3}Vl!Kv)Xg}}Hi edfFrom(Zi V9&placed,Zc Xx,Z7>*out=nullptr){Z7>Lf(N,0);Yd if(!placed[u])Zb U2)Lf[v]++;Zf<Z7>>bucket(N+1);priority_queue<Hq>,Zf<Hq>>,greater<Hq>>>ready;Z4 release=Xw v,Zc k Xb Vw<=k)ready.push({Vt,v});Yz bucket[Vw].K1;};Yd if(!placed[u]&&Lf[u]H2)release(u,Xx)Yy k=Xx;k<N;k++){Zb v:bucket[k])ready.push
({Vt,v});bucket[k].clear(Lj ready.Xf)Yb Z4[h,v]=ready.top();ready.pop(Lj h<k)Yb if(out)out->K1 Yy w:K5[v]Hz--Lf[w]H2)release(w,k+1);}Yv}Hm Priority,class OnPick>Kb>listSchedule(Priority priority,OnPick onPick){Z7>incoming(N),due(N),Wg;V9 placed(N)Jf){incoming[v]=V1 Yj;++due[Vt];}Yp<Hn Z9 Y1=0,cut=k Zj;cut<N;++cut){Y1+=due[cut]Zr Y1>=cut-k+1)Xg}Zc Yf=-1,Xy=k?Wg.Jl():-1;Za Xp=-Z8 Jf Xb placed[v]||incoming[v]||Vw>k||Vt>cut||Vt<k Wl x=priority(Xy,v)Zr x>Xp){Yf=v;Xp=x;}Vl Yf<0)Zd{};Wg.Zn Yf);placed[Yf]=1;--due[hi[Yf]]Yy v:K5[Yf])--incoming[v];onPick(Yf);}Zd Wg;}Kb>Kz Zi function<Za(Zc,Zc)>&priority){Zd listSchedule(priority,[]Wm{});}Kb>Qz(Qp&desired){Z7>Qg(N)Qf)Qg[desired[k]]=k;Zd Kz Xw,W2-(Za)Qg[v];});}Vj QG_EST=V5;Lk wEdge Y3{Zd sv(Qr-0.002*QG_EST*rv(Qr;}Vj Vu(W2 Kr==0?1e18:(Za)Vx/(Za)Kr;}Yq Dinic{Yq E{Zc to;Za cap;Zc rev;};Zf<Zf<E>>g;Z7>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Yr add(Zc a,Zc b,Za c){g[a].Zn{b,c,Wm g[b]Yj});g[b].Zn{a,0,Wm g[a]Yj-1});}Yt bfs(Zc s,Zc t){fill(lvl.Yl,lvl.Qj,-1);lvl[s]=0;Z7>q{s}Ki<q Yj;i++)for(Z4&e:g[q[i]]Hz e.cap>Wf&&lvl[e.to]<0){lvl[e.to]=lvl[q[i]]+1;q.Zn e.to);}Zd lvl[t]>=0;}Za dfs(Zc v,Zc t,Za f Xb v==t)Zd f;Zb&i=it[v];i<Wm g[v]Yj;i++){E&e=g[v][i]Zr e.cap>Wf&&lvl[e.to]==lvl[v]+1 Qd d=dfs(e.to,t,Y0 f,e.cap)Lj d>Wf){e.cap-=d;g[e.to][e.rev].cap+=d;Zd d;}}}Zd 0;}Za K6(Zc s,Zc t Qd f=0;Y7 bfs(s,t)){fill(it.Yl,it.Qj,0);Y7 Za d=dfs(s,t,1e300))f+=d;}Zd f;}V9 sourceSide(Zc s){V9 H1(g Yj,0);Z7>q{s};H1[s]=1 Ki<q Yj;i++)for(Z4&e:g[q[i]]Hz e.cap>Wf&&!H1[e.to]){H1[e.to]=1;q.Zn e.to);}Zd H1;}};Kb>smithWithin(Zi V9&inSet){Z7>Xz(N,0)Yy Z5 v++Hz inSet[v])Zb u:V1)if(inSet[u])Xz[v]++;priority_queue<pair<Za,Zc>>pq;Vy v++Hz inSet[v]&&!Xz[v])pq.push({Vu(v),-v});Z7>out;Y7!pq.Xf Ju=-pq.top().V3;pq.pop();out.K1 Yy w:K5[v]Hz inSet[w]&&--Xz[w]H2)pq.push({Vu(w),-w});}Zd out;}Kb>sidneyOrder(Hj){V9 rem(N,1)Y8 K7=N;Z7>out;Y7 K7>0&&Zp<Zy){Z7>avail;U3){Yt ok=H3 Zb u:V1)if(rem[u]){ok=Zt Xg}if(ok)avail.K1 Wr zero=-1;Zb v:avail)if(Kr==0){zero=v;Xg}if(zero>=0){out.Zn zero);rem[zero]=0;K7--;Zh}Zc J4=avail[0]Yy v:avail)if(Vu(v)>Vu(J4))J4=v;V9 A(N,0);A[J4]=1;Za K8=Vu(J4),Vh=1;U3)Vh+=Vx+K8*Kr Yy iter=0;iter<40;iter++Z9 s=N,t=N+1;Dinic d(N+2)Vk Ws=0;U3 Qd w=Vx-K8*Kr Zr w>0){d.add(s,v,w);Ws+=w;}Vf w<0)d.add(v,t,-w)Yy u:V1)if(rem[u])d.add(v,u,1e300);}Za f=d.K6(s,t)Zr Ws-f<=1e-9*Vh)Xg V9 X2=d.sourceSide(s),C(N,0)Vk sp=0,so=0;Zc cnt=0;U3&&X2[v]){C[v]=1;sp+=Vx;so+=Kr;cnt++;Vl!cnt||so<=0)Xg Za nl=sp/so;if(nl<=K8*(1+Wf))Xg K8=nl;A=C;}Z7>part=smithWithin(A)Yy v:part){out.K1;rem[v]=0;K7--;}Vl K7>0)Zb v:smithWithin(rem))out.K1;Zd out;}Yc jointSeeds(Zf<pair<string,Z7>>>&Q0,X9,Hj){Zf<ll>extra(N*N),initial(N);Yo++u)Kc){ll inversion=Xj 0LL,Kr*PIN[u]-O[u]*Vx);extra[u*N+v]=inversion;initial[v]+=inversion;}Vb prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zj Za Zz:prices Xb Zp>Zy)Xg Z4 loss=initial;Z4 Xp=Xw Xy,W2 wEdge(Xy,v)/QG_EST-Zz*Za(loss[v])/B+0.04*Qe/N;};Z4 picked=Xw u){Kc)loss[v]-=extra[u*N+v];};Z4 Wg=listSchedule(Xp,picked)Zr X1(Wg))Q0.Zn{"joint",std::move(Wg)});}}Kb>assignment(Zi Lp>&w,Zc n,Za sign){Vb INF=Z8;Lp>u(n+1,0),v(n+1,0),minv(n+1);Z7>p(n+1,0),way(n+1,0);V9 used(n+1)Yy i=1;i<=n;i++){p[0]=i;Zc j0=0;fill(minv.Yl,minv.Qj,INF);fill(used.Yl,used.Qj,0);do{used[j0]=1;Zc i0=p[j0],j1=H5 Vm=INF;Vb*Q1=&w[Zq)(i0-1)*n]Yy j=1;j<=n;j++Hz!used[j]Qd W5=sign*Q1[j-1]-u[i0]-v[j]Zr W5<minv[j]){minv[j]=W5;way[j]=j0;Vl minv[j]<Vm){Vm=minv[j];j1=j;}}X6<=n;j++Hz used[
j]){u[p[j]]+=Vm;v[j]-=Vm;}Yz minv[j]-=Vm;j0=j1;}Y7 p[j0]!=0);do{Zc j1=way[j0];p[j0]=p[j1];j0=j1;}Y7 j0);}Zd p;}Kb>cycleCoverPath(Za&Ql Z9 n=N+1;Vb FORBID=-1e7;Lp>w(Zq)n*n,FORBID)Ui a++)Zb Hr<N;b++Xb!canBeAdj(Qr Zg w[Zq)a*n+b]=wEdge(Qr;}Vy v++Xb Vw==0)w[Zq)N*n+v]=0;if(Vt==Hl)w[Zq)v*n+N]=0;}Z4 p=assignment(w,n,-1);Z7>nxt(n)Yy j=1;j<=n;j++)nxt[p[j]-1]=j-1;Ql Qw Uk<n;a++)Ql+=w[Zq)a*n+nxt[a]];Z7>cyc(n,-1);Z4 label=[&](){fill(cyc.Yl,cyc.Qj,-1)Y8 c Qw s=0;s<n;s++Hz cyc[s]<0 Z9 x=s;Y7 cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;}Zd c;}Y8 ncyc=label();Y7 ncyc>1 Qd Yf=-Z8;Zc ba=-1,bb=-1;Zb Uk<n;a++Qd wa=w[Zq)a*n+nxt[a]]Yy b=a+1;b<n;b++Hz cyc[a]!=cyc[b]Qd g=w[Zq)a*n+nxt[b]]+w[Zq)b*n+nxt[a]]-wa-w[Zq)b*n+nxt[b]]Zr g>Yf){Yf=g;ba=a;bb=b;}}}Qh(nxt[ba],nxt[bb]);ncyc=label();}Z7>path;Zb x=nxt[N];x!=N;x=nxt[x])path.Zn x);Zd path;}Yq Zs{Z7>p,Ws;Zf<ll>PO,PP;ll Xa=0,Gi=0,Ei=H5 G=0,E=0,invQG=V5;Yr syncGE(){G=(Hv;invQG=(Qsum+G>=V5)?(V5/(Qsum+G)):2.0;}Yr Wy Qp&perm){p=perm;Ws.W0,0);PO.W0+1,0);PP.W0+1,0);W6(0,Hl);Xa=V4;fullGEi(p,Gi,Ei);syncGE();}Yr W6(Zc a,Zc c){Ud=a;k<=c;k++){Ws[Kq]=k;PO[W1=PO[k]+O[Kq];PP[W1=PP[k]+PIN[Kq];}}Za F()Kd logq(G)-(Za)Xa*Xn-0.002*E Wr at(Zc k)Kd(k<0||k>=N)?-1:Kq;}};Yq Uj{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z6 Yr deltaBlock(Yx,Uj&m Xi=V8;Zc pa=Uo(a-1),x1=Z3[a],xb=Z3[b-1],y1=Z3[b],yc=Z3[c],nc=Uo(c+1);Zk o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Kj+(n2&M)+(n3&M))-Qu o1&M)+(o2&M)+(o3&M))Hw)-Qu o1 Vs+(o2 Vs+(o3 Vs);ll OA=Uw,PA=Uy,OB=Yn[c+1]-Yn[b],PB=Ys[c+1]-Ys[b];Kp=OB*PA-OA*PB;}Wk precedenceBlock(H0=c-b+1;if(lenA<=lenB){Wn)Zb y:K5[X0]Z9 q=Yi[y]Zr q>=b&&q<=c)Yb}}Yz{Ud=b;k<=c;k++)Zb x:Ub[X0]Z9 q=Yi[x]Zr q>=a&&q<b)Yb}}Yv}Wk feasibleBlock(H0=c-b+1;Wn)if(k+lenB>hi[X0])Yb Ud=b;k<=c;k++Hz k-lenA<lo[X0])Yb Zd Y2,m);}Z6 Yr applyBlock(Yg Z9*p=Jx+Um,x=Ke-Um,y=V8+1-Ke,t Yh Zr x<y){Qk(t,p,Y9*x)Qs,p+x,Y9*y);Qk(p+y,t,Y9*x);}Yz{Qk(t,p+x,Y9*y)Qs+y,p,Y9*x);Qk(p,t,Y9*y);}s.W6(Um,V8);}Z6 Yr deltaSwap(Yx,Uj&m Ht;Zc J2],a=Uo(p1-1),b=Z3[p1+1],c=Z3[p2-1],d=Uo(p2+1);Zk o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Kj+(n2&M)+(n3&M)+(n4&M))-Qu o1&M)+(o2&M)+(o3&M)+(o4&M))Hw+(n4 Vs)-Qu o1 Vs+(o2 Vs+(o3 Vs+(o4 Vs);ll OM=Yn[p2]-Yn[p1+1],PM=Ys[p2]-Ys[p1+1];Kp=(O[y]-O[x])*PM+O[y]*PIN[x]+OM*PIN[x]-O[x]*PIN[y]-OM*PIN[y];}Wk K9(Zi Yg Ht,J2]Yy z:K5[x]Z9 q=Yi[z]Zr q>p1&&q<=p2)Yb}Zb z:Ub[y]Z9 q=Yi[z]Zr q>=p1&&q<p2)Yb}Yv}Wk feasibleSwap(Zi Yg Ht,J2]Zr hi[x]<p2||lo[y]>p1)Yb Zd K9(Kg;}Z6 Yr applySwap(Yg){Qh(Z3[Um],Z3[V8]);s.W6(Um,V8);}Z6 Zc pickDist(X9 Xb N<=1)Zd 1;Zw r=V0;Zk hi32=K0(r Wz,lo32=K0 r;Zc lim=(lo32<3435973837u)?Y0 Hl,12):(Hl);Zd 1+Wm(((Zw)hi32*K0 lim)Wz;}Ze Zf<Z7>>X8;Kb>PREF,J5;Vj res Yh,bid Yh,Xv Ll,Q2,bPrice,gammaX;Va Q3;Vj tax Ll,toll;Ze ll prof Ll;Va lowP Yh,highP Yh;Yc slotPrices(){Ye Z9 l=0,n=0;ll a Yh Yy Z5 v++Hz u!=v Xb isAnc(Jg||Vt<=Kf)++l;Vf!isAnc(v,u)&&Vw<Qi)a[n++]=Kr*PIN[u]-O[u]*Vx;}sort(a,a+n);ll*p=prof[u];p[l]=0;Yp<n;++k)p[l+W1=p[l+k]+a[k]Y8 x=lowP[u]=Xj l,Kf),y=highP[u]=Y0 l+n,Qi);ll base=*min_element(p+x,p+y+1)Yy k=x;k<=y;k++)Kq-=base;}Yd Vy v++Z9 l=Xj lowP[u],lowP[v]-1),r=Y0 highP[u],highP[v]-1)Zr l>r){tax[We=1e5;Zh}Z4 f=Xw k){Zd prof[u][k]+prof[v][W1;};Y7 l<r Z9 m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Yz r=m;}tax[We=Xn*f(l);}}Yc edgePrices(Za t){Q2=.72;bPrice=.55;gammaX=.48;Q3=4;Yo++u)Kc)Xv[We=canBeAdj(Jg?sv(Jg*t-.002*rv(Jg-toll*tax[We:-1e9;Zb pass=0;pass<Q3;++pass){W3 Qd Yf=-1e6,V3=Yf
;X6<N;++j Qd q=pass%2?Xv[j][i]-res[j]:Xv[i][j]-bid[j]Zr q>Yf)V3=Yf,Yf=q;Vf q>V3)V3=q;Vl V3<-10)V3=Yf<-10?0:Yf;Za&x=pass%2?bid[i]:res[i];x=.55*x+.45*(bPrice*V3+(1-bPrice)*Yf);}}}Yc Jv{X8.W0,{})Ui++a H6&Q1=X8[a]Yy Hr<N;++b)if(canBeAdj(Qr)Q1.Zn b)Y8 Y1=Y0 24,Zc(Q1 Yj));partial_sort(Q1.Yl,Q1.Yl+Y1,Q1.Qj,Xw x,Zc y){Zd Xv[a][x]-Q2*bid[x]>Xv[a][y]-Q2*bid[y];});Q1.U4(Y1);}PREF.assign(Zq)N*24,0);J5.W0,0)Ui++a){J5[a]=Wm X8[a]Yj;copy(X8[a].Yl,X8[a].Qj,PREF.Yl+Zq)a*24);}}Yq LinkHistory{Zc Y4 Yh[16]Y8 Y1=0,slot=0;Yr save(Yx){W3)Y4[Up]][slot]H8;slot=(slot+1)&15;Y1=Y0 Y1+1,16);}};Ze LinkHistory Xk;Va Uc Yh,Us Yh;Va trust Yh,active Yh,na;Va rare,activeP;Vj conf,Q4;Yc updateCoalitions(Yx,X9 Xb N<4)Zd;Vj ev Yh,tmp Yh;Ya+1<N;++i Z9 a=Up],b=Up+1];ev[i]=sv(Qr*Yk Ua(Qr Y8 freq=0;X6<Je;j++)freq+=Xk.Y4[a][j]==b;trust[a]=freq;ev[i]+=conf*(Kl+40*Yk)*freq/16.;tmp[i]=ev[i];}na=0;trust[Z3.Jl()]=0;X6<N;j++Hz trust[j]<rare)active[na++]=j;Zc qidx=((Hl)*58)/100;J6(tmp,tmp+qidx,tmp+(Hl))Vk thr=tmp[qidx]Y8 Xx=0;W3 Xb i+1==N||ev[i]<thr||i-Xx+1>=16||!Zv(16)){Ud=Xx;k<=i;++k){Uc[X0]=i-k+1;Us[X0]=k-Xx+1;}Xx=i+1;}}}Va BADA Yh,Wt=0;Vj BESTV Yh;Yc refreshBad(Yx){Ze pair<Za,Zc>Wh Yh;Zc n=0;Yp+1<Hn Z9 a=X0,b=Z3[W1 Vk v=sv(Qr*Yk Ua(Qr;Wh[n++]={v-Xj v,BESTV[a])-gammaX*bid[b],a};}Wt=Xj 1,Y0 n,N/10));J6(Wh,Wh+Wt-1,Wh+n);Ya<Wt;++i)BADA[i]=Wh[i].V3;}Hi propose(Yx,X9,Uj&m,Z0 Zu=0){Zw r0=V0;Zk b0=K0(r0 Wz,b1=K0 r0;if(N>=5&&b0<(Zu?3650722201u:2018634629u)Z9 x=Wm(((Zw)b1*K0 N)Wz,y;{V7 xb=Yi[BADA[((b1 H4)*K0 Wt)H4]],msk=-Wm((Wt!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}V7 px=Z3[x];Zi Zk cs=Y0 Zu?Zu:24u,K0 J5[px]);Zw r1=V0 Y8 prefDir=0;if(Zu&&Je>=4&&(r1 Wz<1073741824u Ju=Xk.Y4[px][Zv(Je)H9 y=Vz;}Vf!cs||K0(r1 Wz<687194767u)y=Wm(((Zw)K0 r1*K0 N)Wz;Yz{Zk k1=1u+K0(((Zw)K0 r1*cs)Wz Y8 entry=PREF[Zq)px*24+Zv(Wm k1)];y=Yi[entry&0xFFFF];prefDir=entry H4;Vl Kt Zw r2=V0 Y8 glim=(Zu||K0(r2 Wz<2576980378u)?Y0 6,N):N;Zc gap=1+Wm(((Zw)K0 r2*K0 glim)Wz;Zi Yt lt=x<y;Yt sd=(r2&1ULL)!=0;if(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zr Zu&&((r2>>42)&7ULL)<3ULL Z9 clen=sd?Uc[Z3[y]]:Us[px];gap=clen Wr a1=sd?x+1:Xj 0,x-gap+1),b1p=sd?y:x+1,c1=sd?Y0 Hl,y+gap-1):y-1;Zc b2=sd?Y0 x,y+gap):Xj y+1,x-gap+1);X5=0;Um=lt?a1:y;Ke=lt?b1p:b2;V8=lt?c1:x;Wo;Yv}if(N>=3&&b1<1073741824u Z9 p1=Zv(N),d=1+pickDist(Vc),p2=p1+d;if(p2>=N)Yb X5=1;Um=p1;V8=p2;Ke=-1;deltaSwap(Kg;Yv}Zk rl=K0(V0 Wz Y8 Wq=1+(rl>=2362232013u)+(rl>=3435973837u)Zr rl>=3951369912u)Wq=4+Zv(5)Y8 d=pickDist(Vc),i=Zv(N);Zi Yt fw=(V0&1ULL)!=0;X5=0;Um=fw?i:i-d;Ke=fw?i+Wq:i;V8=fw?i+Wq+d-1:i+Wq-1;if(Um<0||Ke<=Um||V8<Ke||V8>=N)Yb Wo;Yv}Wk four(Yx,X9,Uj&m,Zc Yw,Zc bias){Zw r=V0 Y8 x=Zv(N),y Zr(r&7)<2&&Wt)x=Yi[BADA[Zv(Wt)]]Y8 u=Z3[x]Zr(r&24)&&J5[u])y=Yi[PREF[24*u+Zv(1+Zv(Y0 12,J5[u])))]Vo];Vf(r&32)&&Je>=4 Ju=K3 Zv(Je)H9 y=Vz;}Yz y=Zv(N)Zr Kt Zc a=Y0 x+1,y),c=Xj x+1,y)Y8 p=1+Zv(Yw),q=1+Zv(Yw)Zr(r&192)H2)p=Uc[Z3[y]],q=Us[u]Zr((r>>12)&15)<(Z0)bias)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q;}Yz b=a+p,d=c+q;if(a<0||b>=c||d>N)Yb X5=2;Um=a;Ke=b;V8=d-1;m.j=c;Z4 cross=Xw i,Zc j Z9 x=Uo(i-1),y=Uo(j-1),v=Uo(i),w=Uo(j);Zk l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);Jc+=Qu t&Vg+(z&Vg)-Qu l&Vg+(h&Vg);Hx+(h Vs);};cross(a,c);cross(b,d);Kp=(Yn[d]-Yn[b])*(Ys[c]-Ys[a])-(Ys[d]-Ys[b])*(Yn[c]-Yn[a]);Yv}Wk fourPrec(Zi J3;Wn)Zb v:K5[X0]Hz Vz>=b&&Vz<d)Yb Ud=c;k<d;k++)Zb v:Ub[X0]Hz Vz>=b&&Vz<c)Yb Yv}Wk fourFeas(Zi J3;Wn)if(k+d-b>hi[X0])Yb Ud=c;k<d;k++Hz k+a-c<lo[X0])Lm step=d-c-(b-a)Zr step)Ud=b;k<c;k++Hz k+step
<lo[X0]||k+step>hi[X0])Yb Zd fourPrec(Kg;}Yc fourApply(J3;Zc temp Yh;Z4 p=Jx;copy(p+a,p+b,temp);copy(p+c,p+d,Hs)Qs+a+(d-c),p+b,(c-b)*Y9);copy(temp,Hs,p+d-(b-a));copy(Hs,Hs+(d-c),p+a);s.W6(a,d-1);}Wk Q5(Zi Yg){Zd X5==2?fourFeas(Kg:X5==0?feasibleBlock(Kg:feasibleSwap(Kg;}Z6 Yr applyMove(Yg Xb X5==2)fourApply(Kg;Vf X5==0)applyBlock(Kg;Yz applySwap(Kg;s.W4;}Lk deltaF(Zi Yg,Zc phase,Za Zz=V5 Xb phase==0)Zd-(Za)Kp*Xn;Vb v=dlogqFast(s.G,Yk,(Za)Jc*0.001)-Zz*(Za)Kp*Xn-(Za)Jd*2e-6;Zd(H7+Kp>B&&Kp>0)?-Z8:v;}Vj estimateT0(Yx,X9,Zc phase Qd sum=0;Zc cnt Qw it=0;it<4000&&cnt<600;it++){Hu,phase)Zr d<0&&isfinite(d)){sum+=-d;cnt++;}}Zd cnt?(sum/cnt)/0.9:1e-6;}Ze Zs Km;Vj U6=-Z8;Yc Yu(Yx Xb H7>B)Zd;Za f=s.F(Lj f>U6){U6=f;Km=s;}}Yc budgetPhase(Zl,X9,Hj){Zs cheapest=s;Za T0=estimateT0(s,Vc,0),T=T0,U7=V5/T,Xx=Zp Zj long it=0;H7>B;it++Xb(it&255)H2 Qd t=Zp Zr t>Zy)Xg Za Vq=(t-Xx)/Xj 1e-9,Zy-Xx);T=T0*pow(1e-4,Vq);U7=V5/T;}Hu,0)Zr d<0&&Qe>=fastAccept(d*U7)Zg if(!Q5(Kg Zg Vp Zr H7<cheapest.Xa)cheapest=s;}s=std::move(cheapest);}Yq Zo{Ze Ln Vi=1000000;Yt Q6=Zt Zc Vd=0,Y5 Yh={},D Yh,U8 Yh;alignas(32)X7 LOK[528],HIK[528],Xv[528];Yr adjust(Yx){Yp<Hn Z9&w=U8[X0];w=Uf w+(D[k]?2:-1),4,20);}Wy s);Yp<Hn)Y5[W1=Y5[k]+D[k];Vd=Y5[N];}Va Xq(Zc v,Zc k){Zd Xj{0,Vw-k,k-Vt});}Yr refresh(Yx,Zc k Ju=X0;LOK[k]=Vw-k;HIK[k]=k-Vt;Xv[k]=U8[v];D[k]=Xv[k]*Xq(v,k);}Yr Wy Yx){Yp<Hn)refresh(s,k)Wr Vv(Zi Uj&m)Kd Vd?Y5[V8+1]-Y5[Um]:0;}Hm Reject>Yt run(Zc Q7,Zc to,Zc sh,Zc&Xr,Reject&U9)Zi{Zb j0=Q7;j0<=to;j0+=16 Z9 mx=0,sum=0;if(j0+15<=to){Zb j=j0;j<j0+16;j++Z9 w=Xj 0,Xj LOK[j]-sh,HIK[j]+sh));mx=Xj mx,w);sum+=w*Xv[j];}}Yz{Zb j=j0;j<=to;j++Z9 w=Xj 0,Xj LOK[j]-sh,HIK[j]+sh));mx=Xj mx,w);sum+=w*Xv[j];}Vl mx>8)Yb Xr+=sum;if(U9(Xr))Yb}Yv}Hm Reject>Zc Vm(Zi Yg,Zc old,Reject U9)Zi{if(Q6)Zd 0;V7 a=Um,b=Ke,c=V8;if(X5==2 Z9 j=m.j,d=c+1,z=-old Zr!run(a,b-1,d-b,z,U9)||!run(j,c,a-j,z,U9)||!run(b,j-1,d-j-b+a,z,U9))Zd Vi;Zd z;Vl X5 Z9 Ue[c],u=Xq(x,c),v=Xq(y,a)Zr Xj Jg>8)Zd Vi;Zd Xv[a]*u+Xv[c]*v-D[a]-D[c]Wr Xr=-old Zr!run(a,b-1,c-b+1,Xr,U9)||!run(b,c,a-b,Xr,U9))Zd Vi;Zd Xr;}Yr update(Zi Yg,Zc Xr Xb Q6)Zd;V7 was=Vd;Vd+=Xr;V7 a=Um,c=V8;if(X5==1){refresh(s,a);refresh(s,c);}Yz Ud=a;k<=c;++k)refresh(s,k)Zr Vd){Ud=was?a:0;k<=(was?c:Hl);++k)Y5[W1=Y5[k]+D[k]Zr was&&Xr)Ud=c+2;k<=N;k++)Y5[k]+=Xr;}}};Vj rent;Ze Vb blend=0.253,alive=1.29,valuePrice=1.16;Ze Vb drop=2.4;Yc rerank(Yx,Zc u Z9 i=Ks,Y1=H5 r=1./(Ux)Vk Wh[24],Vh=0.002+100.0*Yk;Zc*Q1=PREF.data()+24*u;Zb v:X8[u]Z9 j=Vz,p=Uo(j-1)Vk join=sv(Jg*Yk Ua(Jg,lost=sv(p,v)*Yk Ua(p,v)Y8 dv=Xd(v,i+(i<j)),du=Xd(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yn[j]-Yn[i+1],pm=Ys[j]-Ys[i+1];dCv=Kr*pm-Vx*om;dCu=om*PIN[u]-pm*O[u];}Yz{ll om1=Yn[i+1]-Yn[j+1],pm1=Ys[i+1]-Ys[j+1],om2=Yn[i]-Yn[j],pm2=Ys[i]-Ys[j];dCv=om1*Vx-pm1*Kr;dCu=O[u]*pm2-PIN[u]*om2;}Za penV=Vh*Y0 0.5,0.06*dv)+Uf 0.65*Za(dCv)*Xn,-0.5*Vh,2.0*Vh)Vk penU=Vh*Y0 0.5,0.06*du)+Uf 0.65*Za(dCu)*Xn,-0.5*Vh,2.0*Vh)Y8 entry=((penV<=penU?2:1)<<16)|v;Za forgone=p<0?0:lost-res[p]Vk Xp=join-rent*tax[We-gammaX*forgone-(1-gammaX)*bid[v]*Q2-Y0 penV,penU)-Vh*(0.25*abs(i-j)/N)Zr p>=0)Xp-=Q4*Vh*(trust[p]/16.0)Zr v==X8[u].Xc())Xp+=.35*Vh;Za z=join*r,reg=z-(bid[v]+res[u])*r,di=abs(i+1-j),fee=r*tax[We Vk pu=dCu*(r*Xn),pv=dCv*(r*Xn)Vk Lg=Uf Y0 pu+.1*du,pv+.1*dv),-1.,3.)Vk win=.29*Y0 8.,.2*Y0 du,dv))-.74*Y0 1.,.2*du)-.54*Y0 1.,.2*dv)Vk Lh=1.9*z+3.02*reg-1.16*Xj 0.,reg)-1.18*forgone*r-1.37*Y0 1.,fee);Lh+=win-.4*Y0 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X8[u].Xc
());Lh-=alive*(p>=0?trust[p]/16.:0.);Lh-=valuePrice*(.39*Uf pu,-1.,3.)+.25*Uf pv,-1.,3.)-.24*Uf Y0 pu,pv),-1.,2.)+.71*Lg+.51*Uf Lg,0.,2.));Xp=(1.-blend)*Xp*(r*4.9)+blend*Lh-drop*(i+1==j)Y8 k=Y1++;Y7 k&&Wh[k-1]<Xp){Wh[k]=Wh[k-1];Q1[k]=Q1[k-1];--k;}Wh[k]=Xp;Q1[k]=entry;}}Vj initialExtraPrice(Yx Qd sum=0.0;Kc)sum+=abs(Za(Kr)*Ys[N]-Za(Vx)*Yn[N])*Xn;Zd Uf 0.003*N/(sum+0.1),0.45,4.0);}Va tableQ Yh[32],slotsQ[25][32];Ze Zk Zm Ll;Yc fillQ(Zc u,Z0 sh Z9 cs=Y0 sh,(Z0)J5[u]);Ya<32;++i Z9 h=slotsQ[cs][i];tableQ[u][i]=cs?PREF[u*24+h]:u;}}Yc initQ(Z0 sh){Ya<=N;i++)Zm[i][N]=Zm[N][i]=0;Ud=1;k<=24;++k Qd prob=0,g=0;Zc j Qw i=1;i<=k;++i)g+=V5/i;Ya<k;++i){prob+=g/k;g-=V5/(i+1);Y7 j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Yo++u){fillQ(u,sh)Jf)Zm[We=(sr(Jg&Vg+((sr(Jg Vs<<19);}}Va oldP=2,GAP=6,coalP=3;Wk quick(Yx,X9,Uj&m){Zw r=V0 Y8 u=Qu Zw(Zk(r))*N)Wz Zr Zc(r>>Kk(r H4 Vo)*na)H4];Vf(r&3)H2&&Wt)u=BADA[((r H4 Vo)*Wt)H4]Y8 x=Ks,e=tableQ[u][(r>>35)&31]Y8 v=e Vo;if(Qu r>>47)&7)<oldP&&Je>=4){v=K3((r>>56)*Je)>>8 H9 e=v Wr y=Vz Zr Kt Yt Xz=x<y;Yt X2=((e H4)&&((r>>40)&3))?Yt(e Vs:Yt(r>>42&1)Y8 gap=1+Qu(r>>50 Vo)*GAP)>>14)Zr Qu r>>43)&7)<coalP)gap=X2?Uc[v]:Us[u];{if(X2?(x+Zc(Xz)<Vw-8||x+Zc(Xz)>Vt+8):(y-Zc(Xz)<Kf-8||y-Zc(Xz)>Qi+8))Yb}Zc z=X2?y+gap:x+1-gap;Zc a=Um=Xz?Y0 x+1,Xj 0,z)):y;Zc b=Ke=Xz?(X2?y:x+1):Y0 x,Xj y+1,z))Y8 c=Xz?Xj y,Y0 N,z)):x+1;V8=c-1;Zc i=a?Z3[a-1]:N,j=Z3[b-1],k=Z3[c-1],A=Z3[a],D=Z3[b],C=c==N?N:Z3[c];Zk g=Zm[i][D]+Zm[j][C]+Zm[k][A],h=Zm[i][A]+Zm[j][D]+Zm[k][C];Jc=Zc(g&Xm-Zc(h&Xm;Jd=Zc(g Jj-Zc(h Jj;Kp=(Yn[c]-Yn[b])*(Uy)-(Ys[c]-Ys[b])*(Uw);Yv}Va crossed Yh[6],xc Yh,scan;Vj term,Jm;Ze X7 Li Ll;Z6 Zc crossVal(Yx,Zc a,Zc c Qo=Z3[a-1],v=Z3[c-1],Ue[c];Zd Li[u][y]+Li[v][x]-Li[u][x]-Li[v][y];}Yc pairCuts(Yx,Zc u Z9 a=Ks+1,n=0,k[6]Zr a<N)Zb z=0;z<J5[u];z++Z9 b=Yi[PREF[24*u+z]Vo]Y8 d=abs(b-a)Zr!b||d<2 X4 v=Z3[b-1],Ue[b]Y8 A=Xd(x,b)+Xd(y,a)Y8 B=Xd(u,b-1)+Xd(v,a-1)Y8 g=crossVal(s,Qr-Zc(term*28000*(Za(d)/N+.16*Y0 9,Y0 A,B)))Lj n>=6&&g<=k[5]X4 t=Y0 n,5);Y7 t&&k[t-1]<g)k[t]=k[t-1],Ho[t]=Ho[t-1],--t;k[t]=g;Ho[t]=y;n=Y0 6,n+1);}xc[u]=n;}Wk braid(La,Zc Yw,Zc bias Qo=U0(N),x=Ks+1 Zr!xc[u]||x>=N)Lm y=Yi[Ho[U0(1+U0(xc[u]))]]Zr x>y)Qh(x,y)Zr!x||x+1>=y)Lm a=0,b=0,c=0,d=H5 Yf=-1e99;X6<scan;j++){Zw w=Kh Y8 i=1+Qu(w Wz*Yw)Wz Y8 k=(w&15)<(Z0)bias?i:1+Qu(w>>8 Vo)*Yw)H4)Y8 A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zr!A||A<0||B>=C||D>=N X4 f=w&16?crossVal(s,A,C):crossVal(s,B,D);ll Xa=(Yn[D]-Yn[B])*(Ys[C]-Ys[A])-(Ys[D]-Ys[B])*(Yn[C]-Yn[A])Vk q=f-Xa*Jm;if(q>Yf)Yf=q,a=A,b=B,c=C,d=D,Kp=Xa;Vl!a)Yb X5=2;Um=a;Ke=b;V8=d-1;m.j=c;Z4 add=Xw i,Zc j Z9 x=Up-1],y=Z3[j-1],v=Up],w=Z3[j];Zk l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);Jc+=Qu t&Vg+(z&Vg)-Qu l&Vg+(h&Vg);Hx+(h Vs);};add(a,c);add(b,d);Yv}Vj coins[4096];Va multiK,nShift;Wk fan(La,Za U7,Za Zz,Za slack,Za&Wi){Zw a=Kh,b=Kh Y8 u=Qu Zw(Zk(a))*N)Wz Zr Zc(a>>Kk(a H4 Vo)*na)H4];Vf!(a&3)&&Wt)u=BADA[((a H4 Vo)*Wt)H4]Y8 i=Ks+1,e=tableQ[u][a>>35&31],v=e Vo;if(Zc(a>>46&7)<oldP&&Je>=4){v=K3(a>>56)*Je>>8 H9 e=v Wr j=Vz Zr i==j||i-1==j)Yb Yt X2=e H4&&(a>>40&3)?Yt(e Vs:Yt(a>>42&1)Zr X2?Xd(v,i-(i>j))>8:Xd(u,j-(i<=j))>8)Lm x=i==N?N:Up],y=!j?N:Z3[j-1];ll q=Yn[j]-Yn[i],p=Ys[j]-Ys[i]Vk P=Xn*Zz*p,Q=Xn*Zz*q;Zc gap=Zc(a>>43&7)<coalP?(X2?Uc[v]:Us[u]):1+Qu(a>>50)*nShift)>>14)Y8 mn=i<j?(X2?j+1:0):j+1,mx=i<j?(X2?N:i-1):i-1;if(mn>mx)Lm k=X2?Y0 mx,j+gap):Xj mn,i-gap);Zk l=Zm[We,h=Zm[u][x]+Zm[y][v];Vb Vh=Yk*Kl;Za th=1/U7,Yf=0;Zc kept=-1;Zb t=0;t<multiK;t++Z9 w=k+(X2?t:-t)Zr w>
mx||w<mn)w=X2?mn+t-1:mx-t+1;if(w<mn||w>mx)Xg Zc o=w?Z3[w-1]:N,d=w<N?Z3[w]:N;Zk ge=l+Zm[y][d]+Zm[o][x],old=h+Zm[o][d]Y8 dg=Zc(ge&Xm-Zc(old&Xm,dr=Zc(ge Jj-Zc(old Jj Vk Jn=coins[b&4095]*th;Za z=slack+dg*Vh-dr*2e-6-(Yn[w]-Yn[i])*P+(Ys[w]-Ys[i])*Q+Jn;if(z>Yf){Yf=z;Wi=Jn;kept=w;Jc=dg;Jd=dr;Xg}b>>=12;Vl kept<0)Yb k=kept;Um=Y0{i,j,k});V8=Xj{i,j,k})-1;Ke=i+j+k-Um-V8-1;Kp=(Yn[k]-Yn[i])*p-(Ys[k]-Ys[i])*q;Yv}Va maxBlock,extendC;Hi lift(Yg,Zo&w,Za Jn,Uv,RNG&r Xi=V8+1;Yt Xe=b-a<c-b;if(Y0 b-a,c-b)>4||c-a<3)Yb Zw keep[8]={};Z4&Q1=Xe?DESC_BS:ANC_BS;Z4 add=Xw v H6*p=&Q1[Le*v]Yy z=0;z<Le;z++)keep[z]|=p[z];}Y8 l=Xe?b:a,h=Xe?c:b;Ud=Xe?a:b;k<(Xe?b:c);k++)add(X0)Y8 p Yh,t Yh,n=0,f=0;Yt spread=extendC&&U0(16)<extendC;Zc Kn=-1;Zb d=0;d<h-l;d++Z9 k=Xe?l+d:h-d-1,x=X0;Yt force=keep[x>>6]>>(x&63)&1 Zr!force&&spread&&k==Kn){force=H3 add(x);Vl force Xb n>=maxBlock)Yb t[n++]=x;if(spread&&((Xe?Uc[x]:Us[x])>1))Kn=k+(Xe?1:-1);}Yz p[a+f++]=x;Vl!n||!f)Yb if(Xe){copy(Z3.Yl+a,Z3.Yl+b,p+a+f);copy(t,t+n,p+c-n);}Yz{reverse(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);copy(Z3.Yl+b,Z3.Yl+c,p+a+n)Wr dg=0,de=0,Vm=-w.Vv(m),u=Uo(a-1),v=u;ll po=Yn[a],dc Qw i=a;i<=c;i++Z9 x=i==c?Uo(c):p[i],y=Uo(i);Zk j=sr(u,x),k=sr(v,y);dg+=Zc(j&Vg-Zc(k&Vg;de+=Zc(j Vs-Zc(k Vs;u=x;v=y;if(i==c)Xg Zc d=Xd(x,i)Zr d>8)Yb Vm+=d*w.U8[x];dc+=(po-Yn[Yi[x]])*PIN[x];po+=O[x];Vl H7+dc>B||dg*Kl*Yk-de*2e-6-Zz*dc*Xn+Jn<=Z1*Vm)Yb copy(p+a,p+c,Z3.Yl+a);s.W6(a,c-1);H7+=dc;s.Gi+=dg;s.Ei+=de;s.syncGE();w.update(s,m,Vm);Yv}Vj shock[65536],therm,baseNoise;Va lenG,keepG;Hi heatBath(La,Za U7,Uv,Za&Wi Z9 a=(Wt&&U0(4)H2)?(Yi[BADA[U0(Wt)]]+1)%N:U0(N)Y8 Wq=Y0 N-a,U0(16)<keepG?Uc[Z3[a]]:1+U0(lenG))Y8 b=a+Wq,Ue[b-1],lo0=0,hi0=N-Wq;Zb i=a;i<b;i++Qo=Up];lo0=Xj lo0,Kf-i+a);hi0=Y0 hi0,Qi-i+a)Yy v:Ub[u]Hz Vz<a)lo0=Xj lo0,Vz+1)Yy U2)if(Vz>=b)hi0=Y0 hi0,Vz-Wq);Vl lo0>hi0)Lm l=Uo(a-1),h=Uo(b);Z4 Xp=Xw i,Zc j){Zk z=sr(i,j);Zd Zc(z&Vg*Yk*Kl-Zc(z Vs*2.e-6;}Vk Q2=Zz*Xn*(Uy),beta0=Zz*Xn*(Uw)Vk c0=Xp(l,x)+Xp(y,h)-Xp(l,h)-Q2*Yn[a]+beta0*Ys[a];Z0 Vr=Kh Vo;Za T=therm/U7,ss=0;Zc Ws=-1;Za Yf=c0+T*baseNoise*shock[Kh Vo]-Y0 2.e-3,Z1*8)Yy k=lo0;k<=hi0+Wq;k++Xb(k>=a&&k<=b)||(k<a?k:k-Wq)<lo0||(k<a?k:k-Wq)>hi0 X4 i=Uo(k-1),j=Uo(k)Vk z=Xp(i,x)+Xp(y,j)-Xp(i,j)-Q2*Yn[k]+beta0*Ys[k]Vk nx=shock[(Vr+k)Vo]*T;if(z+nx>Yf)Yf=z+nx,Ws=k,ss=nx;Vl Ws<0)Yb Um=Y0 a,Ws);V8=Xj b,Ws)-1;Ke=Ws<a?a:b;Wo;Wi=Xj 0.,ss);Yv}Va invK,invQ Yh[12],nr Yh;Yc Jk{Vy v++Z9 n=H5 Qg[12];Yd{if(Xv[We<-1e6 Wl x=Xv[We-Q2*res[u]Y8 t=Y0 11,n)Zr n==12&&x<=Qg[11]Zg Y7 t&&x>Qg[t-1])Qg[t]=Qg[t-1],invQ[v][t]=invQ[v][t-1],t--;Qg[t]=x;invQ[v][t]=u;n=Y0 12,n+1);}nr[v]=n;}}Va layers;Vj origin,Jo,recovery;Vj weightR,limitR,pruneR,scal;Ze array<ll,3>oldKey[24];Va W7;Va tick,timeoutR;Vj caution;Va dead Ll;Va nextK,stepK;Z6 Yr turn(K2,Zi Uj&m,Zc Xr Xb w.Q6){Vp;Zd Wr*p=Jx+Um,x=Ke-Um,y=V8+1-Ke,t Yh Zr x<y){Qk(t,p,Y9*x)Qs,p+x,Y9*y);Qk(p+y,t,Y9*x);}Yz{Qk(t,p+x,Y9*y)Qs+y,p,Y9*x);Qk(p,t,Y9*y)Wr was=w.Vd;w.Vd+=Xr;ll o=Yn[Um],r=Ys[Um]Yy k=Um;k<=V8;k++Ju=X0;Z4&z=data0[v];Vz=k;Yn[W1=o+=z.o;Ys[W1=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Xv[k]=w.U8[v];w.D[k]=b*Xj 0,Xj l,h));Vl w.Vd Xb!was)fill(w.Y5+1,w.Y5+Um+1,0)Y8 Xx=w.Y5[Um]Yy k=Um;k<=V8;k++)w.Y5[W1=Xx+=w.D[k]Zr!was)fill(w.Y5+V8+2,w.Y5+N+1,Xx);Vf Xr)Ud=V8+2;k<=N;k++)w.Y5[k]+=Xr;}s.W4;}Va nearWidth;Va Jp Ll;Hi chainStep(K2,Zi Uj&m,Za room,Uv,Zc Q3 Z9 old=w.Vv(m);oldKey[Q3]={H7,s.Gi,s.Ei};Z4 no=[]Wm{Yb}Y8 v=w.Vm(s,m,old,Xw z){Zd room-Z1*z<-.44*scal-1.3
*Jo;}Lj v==w.Vi)Yb turn(s,w,m,v);room-=v*Z1;Zc cuts[3]={Um,Um+V8+1-Ke,V8+1}Y8 g=-1;Za low=1e5;Ud:cuts)if(k&&k<N Z9 x=Z3[k-1],y=X0 Lb Vk z=(e&Xm*Kl*Yk-.002*((e Jj*Kl)Zr z<low)g=k,low=z;Vl g>0 Qo=Z3[g-1],v=Z3[g]Y8 limit=Y0 J5[u],stepK)Y8 n=Y0 invK,nr[v])Vk Yf=Q3?-Jo:0.,remain=H5 bound=Q3?-Jo-limitR*scal:0.;Za ceiling=Q3?pruneR*scal:0.;Uj more;Zc arg1=N,arg2=N;Zc Jq=limit+n;Zc trials=Jq?(Q3==W7?nextK:nearWidth):0;Zc z0=0,Wq=1;Zc a0=Z3[g-1],b0=Z3[g];Zk old=Zm[a0][b0]Yy t=0;t<trials;t+=2 Z9 z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;Zc i=g,j=g;if(z<limit)j=Yi[PREF[u*24+z]Vo];Yz i=Yi[invQ[v][z-limit]]+1;Zc gap=Wq Zr++z0==Jq)z0=0,++Wq;if(i==j||i==j+1 X4 a=Y0 i,j),b=Xj i,j)Y8 xi=i==g?a0:Up-1],yi=i==g?b0:i==N?N:Up],xj=j==g?a0:j?Z3[j-1]:N,yj=j==g?b0:Z3[j];Zk one=Zm[xi][yj],two=old+(i==g?Zm[xj][yj]:Zm[xi][yi]);ll po=Yn[i],pp=Ys[i],O2=Yn[j]-po,P2=Ys[j]-pp;Zc k0=i>j?Xj a+1,b-gap):Xj 0,a-gap),k1=i>j?Y0 b-1,a+gap):Y0 N,b+gap)Yy X2=0;X2<2;X2++Z9 k=X2?k1:k0;if(k==a||k==b Zg Uj h;Zc L=h.a=Y0 a,k),D=Xj b,k),C=h.b=a+b+k-L-D;h.c=D-1;if(L==Um&&D-1==V8&&C==cuts[1]X4 xk=k?Z3[k-1]:N,yk=k<N?X0:N;Zk A=one+Zm[xj][yk]+Zm[xk][yi],Z=two+Zm[xk][yk];h.dGi=Zc(A&Xm-Zc(Z&Xm;h.dEi=Zc(A Jj-Zc(Z Jj;h.dC=(Yn[k]-po)*P2-(Ys[k]-pp)*O2;Za rem=room+h.dGi*Kl*Yk-Kw*h.dEi-h.dC*Zz*Xn;Zc d=w.Vv(h)Zr rem+Z1*d<=bound X4 p=w.Vm(s,h,d,no)Zr p==w.Vi||rem<=Z1*p+bound Wl Qt=room+deltaF(s,h,1,Zz)Vk gain=Qt-Z1*p;if(gain<=bound Zg array<ll,3>Wh{H7+h.dC,s.Gi+h.dGi,s.Ei+h.dEi}Y8 ix=Q3;Y7 ix<=W7&&oldKey[ix]!=Wh)ix++Zr ix<=W7 Zg if(gain>0 Xb!Y2,h)Zg turn(s,w,h,p);Yv}{Z4 weak=Xw x,Zc y Xb x==N||y==N)Zd 0.;Za q=res[x]+bid[y]Lb;Zd q-(e&Xm*Kl*Yk+.002*((e Jj*Kl);}Vk opt=Xj{weak(xi,yj),weak(xj,yk),weak(xk,yi)});gain+=Y0 ceiling,weightR*opt)Zr gain<=Yf X4 x=Z3[L],y=Z3[D-1]Zr tick-dead[x][y]<timeoutR)gain-=caution*scal;if(gain<=Yf||!Y2,h)Zg Yf=gain;more=h;remain=Qt;arg1=x;arg2=y;bound=Xj bound,Yf-ceiling);}}Vl more.b Xb chainStep(s,w,more,remain,Zz,Z1,Q3-1))Yv dead[arg1][arg2]=tick;}}Uj inv;inv.a=Um;inv.c=V8;inv.b=cuts[1];inv.dC=-Kp;inv.dGi=-Jc;inv.dEi=-Jd;turn(s,w,inv,-v);Yb}Yq Survival{Zc H1=0,n Yh,Xy Yh;Yr update(Yx){++H1 Qf Qo=X0,v=Uo(k+1)Zr n[u]&&Xy[u]==v)n[u]++;Yz n[u]=1,Xy[u]=v;}}Za strength Y3 Kd n[a]&&Xy[a]==b?Y0 1.,Za(n[a])/Xj H1,1)):0.;}}Wa;Yq Trellis{using U64=Zw;Ze Ln M=3841,H=8192,K=12288,J=4096;Yq Arc{J7 v,Kn;};Yq Front{Zc tail,Y4;Za score;};Yq Set{U64 Wh;Zc head;ll Wb;U64 sig;};Yq Map{Set Wu[M+1]Y8 Y1=0;Zc Q1[H]={};X7 Wv[4][J],Y4[4][M+1];Yr Wy){Y1=0;memset(Q1,0,sizeof(Q1));memset(Wv,0,sizeof Wv)Wr slot(U64 x){Z0 g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Y7 Q1[g]&&Wu[Q1[g]].Wh!=x)g=(g+1)&(H-1);Zd g Wr add(U64 x,U64 sig=0 Z9&i=Q1[slot(x)]Zr!i){i=++Y1;Wu[i]={x,-1,0,sig}Yy Hr<4;b++H6&w=Wv[b][(sig>>(b*12))&(J-1)];Y4[b][i]=w;w=i;}}Zd i;}}tables[2];Front line[2][K];Arc choice Yh[K];X7 p[M]Yh;U64 Wh[512],U5[M],tag Yh,Ha[M]Y8 n=0;Zc Ww=3840;Za Xx=0.283,Y4=Xx;Trellis(){RNG r(93979)Yy z=0;z<512;z++){Wh[z]=(Kh&~511ull)|z;if(z<505)tag[z]=Kh&~(U64(J-1)<<((z&3)*12));}}Yr save(Yx,Za Vq Xb Vq<Y4||n>=Ww||n>=M-1)Zd;copy_n(Jx,N,p[n++]);Y4+=(.985-Xx)/Ww;}Yr solve(Zl,Za stop,Zc Wc=0,Za Zz=1.){copy_n(Jx,N,p[n])Y8 r=n+1-Wc;Wx(U5,r,0);Wx(Ha,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->Wy);x->Wu[x->add(0)].head=0;u[0]={N,-1,0}Vk V6=Yk*Kl;Za Yf=Wf;Zc end=-1,idx=-1;Za Wi=0;Z4 w=[&]Y3{Zk h=Zm[a][b];Zd(h&Xm*V6-(h Jj*Kw;}Y8 by[M]Qf Xb!(k&3)&&Zp>stop)Xg y->Wy)Yy j=0;j<r;j++Ju=p[j+Wc][k];U5[j]^=Wh[v];Ha[j]^=tag[v];by[j]=
y->add(U5[j],Ha[j])Wr q=0;Zc ref=X0,Q4=k?Z3[k-1]:N;Wi+=w(Q4,ref)-Yn[k]*PIN[ref]*Xn*Zz;Zb h=1;h<=x->Y1;h++){Set&Q7=x->Wu[h]Zr Q7.head<0 Zg Zb Hr<4;b++)Zb t=y->Wv[b][(Q7.sig>>(12*b))&(J-1)];t;t=y->Y4[b][t]){U64 Xr=Q7.Wh^y->Wu[t].Wh;Zc z=Xr&511 Zr(z&3)!=b||z>=N||Xr!=Wh[z]||lo[z]>k||hi[z]<k Wl Qt=-1e30;Zc arg Qw i=Q7.head;i>=0;i=u[i].Y4 Qd f=u[i].score+w(u[i].tail,z)Zr f>Qt)Qt=f,arg=i;}Qt-=Q7.Wb*PIN[z]*Xn*Zz;Set&to=y->Wu[t];to.Wb=Q7.Wb+O[z]Zr q>=K Zg choice[k][q]={(J7)z,(J7)arg};v[q]={z,to.head,Qt};to.head=q;if(t==by[r-1]Z9 Xy=k+1<N?Z3[W1:N;Za f=Qt-Wi+w(z,Xy)-w(ref,Xy)Zr f>Yf)Yf=f,end=k,idx=q;}++q;}Vl!q)Xg Qh(Jg;Qh(x,y);Vl end<0)Zd;Z4 ans=Z3;Ud=end;k>=0;k--H6 a=choice[k][idx];idx=a.Kn;ans[k]=a.v;Vl X1(ans)&&scoreF(ans)>s.F()+Wf Xb fullCost(ans)<=B)s.Wy ans),Ym Vf Zz<2.5&&Zp<stop)solve(s,stop,Wc,Zz==1.?1.5:2.5);}}};Ze Trellis net;Yq Flow{Zw known Yh[8]={};X7 Kn Yh={},Lg Yh={}Y8 periods=H5 turn=1.,nov=1.,response=1.,switched=-1.;Yr observe(Yx,Za X3 Z9 dif=0,add=0,dist=0 Qf Qo=X0,v=k==Hl?N:Z3[W1;Zw&Q1=known[u][v/64],h=Qb(v&63);dif+=v!=Kn[u];add+=!(Q1&h);Q1|=h;dist+=Y0 12,abs(Lg[u]-k));Lg[u]=k;Kn[u]=v;Vl++periods==1)Zd;Za z=dif+.03*N;turn+=.2*(Za(dif)/N-turn);nov+=.2*(add/z-nov)Vk movement=Uf dist/(9.*z)-(1.23-.46*X3),-.55,.55);response=exp(0.5625*movement)Vk detect=nov;if(switched<0&&X3<origin&&X3>=.18&&detect<0.07){switched=X3;origin=X3;}}}K6;Yq Pivot{Zc mode=1,extent=12,outer=5;Zc every=2048,bias=5;Za heat=.35,Xx=.28;Yq Option{ll Xa;Za Wh;Zc cut,gain,risk,Xr;};Yq List{Option a[16]Y8 n,edge;Yr put(Option q Z9 j=n++;Y7 j&&a[j-1].Wh<q.Wh)a[j]=a[j-1],--j;a[j]=q;}};Yq Pick{Uj m;Zc mid=0,Xr=H5 Xp=0,Wh=0;};Vj jitter(Za amp,Z0 seed,Zc u,W2 amp*shock[((seed^Z0(u*509+v))*0x9e3779b9u)H4];}Yt choose(Yx,Zi Zo&w,Zc h,Uv,Za Jn,Za scatter,Z0 seed,Pick&ans){List Xz[41],Xe[41]Y8 sizes[2]={};Vb V6=Yk*Kl;Zi Yt clean=Qsum+s.G>=1.;V7 f=Z3[h-1],t=Z3[h];Z0 base=Zm[f][t]Yy X2=0;X2<2;X2++Z9 n=X2?N-h:h;Z4 groups=X2?Xe:Xz;Zb Q8=0;Q8<=Y0 n-1,extent);Q8++Z9 i=X2?h+Q8:h-Q8;Zc u=X2?Up]:Up-1]Zr Xd(u,h-1+X2)>8||(!Q8&&mode==2)Zg Z4&q=groups[sizes[X2]];q.n=0;q.edge=u Zr!Q8)q.put({0,0,h,0,0,0});Yz Zb Wq=1;Wq<=Y0 n-Q8,outer);Wq++Z9 c=X2?i+Wq:i-Wq;Uj m;Um=X2?h:c;Ke=i;V8=(X2?c:h)-1 Zr!Y2,m))Xg Zc Xr=w.Vm(s,m,w.Vv(m),[]Wm{Yb}Lj Xr==w.Vi X4 p=c?Z3[c-1]:N,d=c<N?Z3[c]:N;Z0 old=Zm[p][d]+Zm[Up-1]][Up]];Z0 Lh=X2?Zm[p][t]+Zm[Up-1]][d]:Zm[p][Up]]+Zm[f][d]Y8 g=Zc(Lh&Xm-Zc(old&Xm,r=Zc(Lh Jj-Zc(old Jj;ll money=(Yn[V8+1]-Yn[i])*(Ys[i]-Ys[Um])-(Ys[V8+1]-Ys[i])*(Yn[i]-Yn[Um]);q.put({money,g*V6-r*Kw-money*Zz*Xn-Xr*Z1,c,g,r,Xr});Vl q.n)++sizes[X2];}}Zb Uk<sizes[0];a++)Zb Hr<sizes[1];b++H6&x=Xz[a];Z4&y=Xe[b]Y8 u=x.edge,v=y.edge Zr(u==f&&v==t)||(mode==3&&u!=f&&v!=t)Zg Z0 e=Zm[We Y8 g=Zc(e&Xm-Zc(base&Xm,r=Zc(e Jj-Zc(base Jj Vk center=g*V6-r*Kw+Jn;Za noise=jitter(scatter,seed,Jg Vk Qx-1.e-12;Ya<x.n;i++H6&l=x.a[i]Zr clean&&l.Wh+y.a[0].Wh<cutoff)Xg X6<y.n;j++H6&z=y.a[j]Zr clean&&l.Wh+z.Wh<cutoff)Xg Uj m;Um=l.cut;V8=z.cut-1;Ke=Ks+1;m.j=Vz;Jc=g+l.gain+z.gain;Jd=r+l.risk+z.risk;Kp=l.Xa+z.Xa;Zc Xr=l.Xr+z.Xr;Za d=Ul,1,Zz)-Z1*Xr;if(d+Jn<=0 Wl Vd=d+Jn+noise;if(Vd>ans.Wh)ans={m,h,Xr,d,Vd},Qx-1.e-12;}}}Zd ans.mid!=0;}Yc apply(K2,Zi Pick&ans H6&m=ans.m;Zc h=ans.mid;Z4 b=Z3.Yl Zr Ke<h)rotate(b+Um,b+Ke,b+h)Zr m.j>h)rotate(b+h,b+m.j,b+V8+1);s.W6(Um,V8);s.W4;w.update(s,m,ans.Xr);}Yt drive(K2,RNG&r,Za U7,Uv Z9 h=1+U0(Hl)Zr Wt&&U0(8)<bias)h=Y0 Hl,Yi[BADA[U0(Wt)]]+1);Pick a;Z0 seed=Kh Zr!choose(s,w,h,Zz,Z1,coins[seed&4095]
/U7,heat/U7,seed,a))Yb apply(s,w,a)Zr!w.Vd)Ym Yv}};Yc refreshValues(Yx){Zb Uk<N;++a){BESTV[a]=-1e9;Zb c:X8[a])BESTV[a]=Xj BESTV[a],sv(a,c)*Yk Ua(a,c)-gammaX*bid[c]);}}Yc mirror(K2,Z0 Zu){mirrored=!mirrored;Qh(O,PIN);Qh(Ub,K5);Qh(ANC_BS,DESC_BS);reverse(topo.Yl,topo.Qj);Uh Z9 l=lo[i];lo[i]=Hl-hi[i];hi[i]=Hl-l;data0[i]={Zc(O[i]),Zc(PIN[i]),X7(lo[i]),X7(hi[i])};Qh(res[i],bid[i]);xc[i]=0;X6<i;j++){Qh(SR[i*N+j],SR[j*N+i]);Qh(Li[i][j],Li[j][i]);Qh(tax[i][j],tax[j][i]);Qh(Xv[i][j],Xv[j][i]);Qh(dead[i][j],dead[j][i]);}}Zb t=0;t<Je;t++Z9 a Yh;Wx(a,N,-1);Ye Ju=K3 t]Zr v>=0)a[v]=u;}Yd K3 t]=a[u];}Z4 flip=[&](Zs&x){reverse(x.p.Yl,x.p.Qj);x.W6(0,Hl);};Qh(Uc,Us);memset(Jp,0,sizeof Jp)Zr Wa.H1){Survival tmp{};tmp.H1=Wa.H1;Wx(tmp.Xy,N,-1)Ui a++Z9 b=Wa.Xy[a]Zr b>=0)tmp.Xy[b]=a,tmp.n[b]=Wa.n[a];}Wa=tmp;Vl K6.periods Z9 old Yh;Wx(old,N,N)Ui a++){old[K6.Kn[a]]=a;K6.Lg[a]=Hl-K6.Lg[a];}copy_n(old,N,K6.Kn)Ui a++){K6.known[a][N/64]&=~(Qb(N%64))Yy Hr<a;b++H6&x=K6.known[a][b/64];Z4&y=K6.known[b][a/64]Zr((x>>(b%64))^(y>>(a%64)))&1)x^=Qb(b%64),y^=Qb(a%64);}}}flip(s);flip(Km);w.Wy s)Qf)w.Y5[W1=w.Y5[k]+w.D[k];Ya<net.n;i++)reverse(net.p[i],net.p[i]+N)Y8 lower Yh,upper Yh;Ye Z9 a=Kf,b=Qi Yy v:Ub[u])a=Xj a,Vz+1)Yy U2)b=Y0 b,Vz-1);lower[u]=a;upper[u]=b;}Vb local=.47,dis=.65,Xa=.72;Yd Vy v++Hz Xv[We>-100. Z9 i=Ks,j=Vz;Z4 penalty=Xw a,Zc k,Zc d Z9 Ws=k-(d<k)Vk charge=Za((Yn[k]-Yn[d])*PIN[a]-(Ys[k]-Ys[d])*O[a])*Xn;Zc gap=Xj 0,Xj lower[a]-Ws,Ws-upper[a]));Zd Xa*Uf charge,-.4*scal,2.*scal)+dis*scal*Y0 1.,.24*gap);}Vk fee=Y0 penalty(u,j,i),penalty(v,i+1,j));Xv[We=sv(Jg*Yk-.002*rv(Jg-.075*tax[We-local*(fee+scal*.55*abs(i-j)/N);}Jv;initQ(Zu);Jk;J0;}Ze Ln archEvery=32,archLen=5;Ze Xs Za archStart=.29,archHeat=1.3;Hi arch(K2,RNG&r,Za U7,Uv Qo=U0(N)Zr Wt&&U0(3)H2)u=BADA[U0(Wt)]Y8 v=tableQ[u][U0(32)]Vo;if(U0(3)H2&&nr[u]){v=u;u=invQ[v][U0(Y0 nr[v],5))]Wr b=Ks+1,c=Vz Zr b+2>c)Lm l=Y0 b,1+U0(archLen)),q=Y0 N-c,1+U0(archLen)Lj U0(2))l=Us[u]Zr U0(2))q=Uc[v]Y8 a=b-l,d=c+q;if(a<0||d>N)Lm lo0=Xj{b+1,Kf-4,Vw-5}),hi0=Y0{c-1,Qi+6,Vt+5}Lj hi0<lo0)Yb ll L=Uw,R=Yn[d]-Yn[c],P=Uy,Q=Ys[d]-Ys[c]Y8 Ue[d-1],i=a?Z3[a-1]:N,j=d==N?N:Z3[d],f=Z3[b],t=Z3[c-1];Z0 add=Zm[i][f]+Zm[t][j]+Zm[We;Z0 sub=Zm[i][x]+Zm[u][f]+Zm[t][v]+Zm[y][j]Vk temp=archHeat/U7;Za Yf=0;Pivot::Pick ans;Zb h=lo0;h<=hi0;h++Z9 k=Z3[h-1],z=Z3[h];Z0 A=add+Zm[k][x]+Zm[y][z],B0=sub+Zm[k][z];Uj m;Um=a;Ke=b;m.j=c;V8=d-1;Jc=Zc(A&Xm-Zc(B0&Xm;Jd=Zc(A Jj-Zc(B0 Jj;Kp=(Yn[h]-Yn[b])*P-(Ys[h]-Ys[b])*L+(Ys[c]-Ys[h])*R-(Yn[c]-Yn[h])*Q;Za credit=coins[Kh&4095]*temp;Za raw=Jc*Yk*Kl-Jd*2.e-6-Kp*Zz*Xn+credit;if(raw+Z1*w.Vv(m)<=Yf Zg Uj p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;Z4 no=[]Wm{Yb}Y8 Xz=w.Vm(s,p,w.Vv(p),no)Zr Xz==w.Vi X4 Xe=w.Vm(s,p2,w.Vv(p2),no)Zr Xe==w.Vi Wl Xr=Ul,1,Zz)+credit-Z1*(Xz+Xe)Zr Xr<=Yf||!Y2,p)||!Y2,p2)Zg Yf=Xr;ans={m,h,Xz+Xe,Xr,Xr};Vl!ans.mid)Yb Pivot::apply(s,w,ans)Zr!w.Vd)Ym Yv}Yq Drift{J7 lag[32]Yh;Zc at=H5 ema=-1;Za observe(Yx,Zc n,Za goal,Zc Kv,Za target,Za Q2 Z9 different=0,index=at++%n;Uh Qo=Up],v H8;different+=lag[index][u]!=v;lag[index][u]=v;Vl at<=n)Zd 1.;Za ratio=(different+.05*N)/(Kv+.05*N)Vk ref=(N*(1.-exp(-target*8192*n*.46/N))+.05*N)/(goal+.05*N)Vk rel=Uf ratio/ref,.35,2.5)Zr ema<0)ema=rel;ema+=.17*(rel-ema);Zd pow(ema,Q2);}}drift;Yc anneal(Zl,X9,Hj,Za heat=V5,Za mu0=0.0 Xb heat>.5&&N>=50)edgePrices(V2 s.G));Vb curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;V7 mode=1,Yw=4,bias=6;Vb factor=2.09,initprice=0.71,pEnd=0.747;scan=2
;term=.6;Za qq=1./QG_EST;Jm=29000/(qq*100+.002);W3){xc[i]=0;X6<N;++j)Li[i][j]=Zc(Jm*(qq*sv(i,j)-.002*rv(i,j)));}Jm*=Xn;Vb live=0.874,kept=1.4,rho=.27,K8=.05;Za ema=-1;Zc hist Yh;Uh)hist[Up]]H8;V7 chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Za&d:shock Qd u=(Zv(1048576)+.5)/1048576.;d=-log(-log(u));}weightR=.9;limitR=.5;pruneR=.7;scal=Ux;layers=7;recovery=2.18;nextK=30;stepK=5;origin=.34;Vb grantW=0.76,gateW=1,radiusW=1.5;V7 freq=8;caution=.6;timeoutR=17;Vb lose=2.52;Xs Za factorR=.86,sw=.52;Ln expire=4,small=4,late=6,spanR=6,inside=7,margin=14;invK=stepK;if(invK&&N>=50)Jk Vk X3=0;Vb ramp=lose*1.875,pivot=.018;V7 liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Ya<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP=5;conf=1.5;Q4=.06;rent=.05;Zi Yt adapt=N>=20,Xh=heat>0.5;if(Xh){Je=Xk.slot=0;Wx(Uc,N,1);Wx(Us,N,1);}Za Vh=0.001+38.0*Y0 0.01,Yk)Vk T0=adapt?Vh*(Xh?0.38:0.135):heat*estimateT0(s,Vc,1)Vk Tend=adapt?Vh*0.055:T0*1e-4;Za U7=V5/T0,adj=0.0;long Xy=H5 Xx=Zp,invDur=V5/Xj 1e-9,Zy-Xx);Ym long Uz=0,Ve=0;Zo win;Zs peak;Za Hb=-Z8;Zc arcs=0 Zj Zi Z4&Q1:K5)arcs+=Zc(Q1 Yj);Zi Z0 Zu=N<50?0u:(4*arcs<N?6:13);V7 fq=15-mode;if(Zu)initQ(Zu);Yt soft=Jw&&H7<=B;if(soft){Wx(win.U8,N,4);win.Wy s);win.Q6=H3 Yd if(Kf||Qi!=Hl)win.Q6=Zt}Za control=V5;Zc Wj=0;Vb extra=(Jw)?initialExtraPrice(s):0.0;Za Z1=0.0,Zz=V5;Z4 closeWindows=[&](){soft=false Zr!Qq)Zd;Z4 p=Qz(Z3)Zr X1(p)&&V4<=B)s.Wy p);Yz s=Km;Qq=0;Ym};Ln trim=H5 nextMerge=trim?.735:.625;Xs Za Xc=0.14,Jl=0.76,f0=0.28,f1=0.72,flux=0.55;Za now=0.,meters=0.;Za reflect=.45;Xs Za sens=.92,goalTune=1.1,startLag=.28;Ln tau=15;Ze Pivot dual;RNG pivotRng(Vc.s^0xabb195c18ULL)Zj;;Ve++Xb(Ve&255)H2 Qd t=Zp;tick=1+timeoutR+Zc(Ve>>10)Zr t>Zy)Xg Za Vq=(t-Xx)*invDur;if(Jw Xb Vq<Xc Qd y=Vq/Xc;Za movement=Y0 1.,meters/65.);now=Xj now,f0*Uf y+flux*y*(1.-y)*(movement-y)*2.,0.,1.));}Vf Vq<Jl)now=f0+(f1-f0)*(Vq-Xc)/(Jl-Xc);Yz now=f1+(1.-f1)*(Vq-Jl)/(1.-Jl);Vq=now;}X3=Vq;if(soft&&Vq>=reflect&&Vq<.956&&!(Ve&16383)){reflect+=.25;mirror(s,win,Zu);drift.at=0;drift.ema=-1;Hb=-1e20;Uh)hist[Up]]H8;}stepK=invK=Vq<sw?small:late;nextK=stepK*spanR;nearWidth=stepK*inside;if(soft&&Vq>=archStart&&!(Ve&(archEvery-1)))X6<Xj 1,256/archEvery);j++)Uz+=arch(s,win,Vc,U7,Zz,Z1)Zr soft&&dual.mode&&Vq>=dual.Xx&&Vq<.982&&!(Ve&(dual.every-1))&&dual.drive(s,win,pivotRng,U7,Zz,Z1))++Uz;if(Jw&&Vq>=.08+Wa.H1*.15)Wa.update(s)Zr Jw&&!(Ve&16383))K6.observe(s,Vq)Zr Jw)net.save(s,Vq)Zr Jw&&Vq>=nextMerge&&Vq<.975&&!Ug){nextMerge+=trim?.115:.085;Zs b=Km;Za f=U6;net.solve(b,Zy,Xj 0,net.n-960)Lj U6>f+Wf&&U6-s.F()+Z1*Qq>(Zz-1)*(Km.Xa-H7)*Xn){s=Km;if(soft){Qq=0;win.Wy s);}}Vl N>=20&&(Ve&16383)H2 Xb!Ve||(Ve&Vg==0)J0;Vl Zu Xb(Ve&8191)H2)updateCoalitions(s,Vc)Zr Xh&&(Ve&4095)H2 Qd f=s.F(Lj f>Hb){peak=s;Hb=f;Vl(Ve&Vg==0){Xk.save(peak);Hb=-Z8;}Vl(Ve&511)H2 Qo=Qu Ve>>8)%N);rerank(s,u);rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,Zu);fillQ((u+1)%N,Zu);Vl Xh)Zz=V5+initprice*extra*Xj 0.0,V5-Vq/pEnd);Vf mu0>0.0)Zz=V5+mu0*Xj 0.0,V5-1.2*Vq);Vl soft Qd u=Vq/stopsoft;if(u>=V5)closeWindows();Yz{if(Ve&&!Qq)++Wj;if(Ve&&(Ve&8191)H2){control=Uf control*exp(.10*(CH*.18-Wj/32.0)),.04,4.0);Wj=0 Zr!win.Q6&&(Ve Vo)H2)win.adjust(s);}Z1=Vh*.075*.25*control*pow(2.0/.075,u*u);}Vl adapt&&Ve&&(Ve&8191)H2 Qd rate=(Uz-Xy)/8192.0;Za decay=Zu&&Xh?fade:0.01;Za target=factor*(Zu?1.2:V5)*(Xh?0.019:0.003)*pow(decay,Vq*(1+curve*(1-Vq))*cooldown)Y8 changes
=0;Uh Z9&h=hist[Up]],v H8;changes+=h!=v;h=v;}meters+=Za(changes)/N;Za goal=N*(1-exp(-kept*target*8192/N))Vk ratio=changes/(goal+.02)Zr Jw){ratio*=K6.response;if(Vq>=startLag)ratio*=goalTune*drift.observe(s,tau,goal,changes,target,sens);Vl ema<0)ema=ratio;ema+=(ratio-ema)*rho;Za step=Uf-K8*log(.025+live*ema+(1-live)*rate/(target+1e-6)),-.06,.06);adj=Uf adj+step,-1.8,V5);Xy=Uz;}U7=V5/(T0*pow(Tend/T0,Vq)*exp(adj));}Jo=recovery/U7;Uj m;Za Wi=-1;if(Zu&&Ve%GRate==0 Xb!heatBath(Jy,U7,Zz,soft?Z1:0,Wi)Zg}Vf Zu&&(Vc.s>>60)<(Z0)mode Xb!((Vc.s&7)?braid(Jy,Yw,bias):four(Jy,Yw,bias))Zg}Vf Zu&&Qu Vc.s>>60))<mode+fq Xb Wm(Vc.s>>48&15)<chance Xb!fan(Jy,U7,Zz,Z1*Y0 10,Qq),Wi)Zg}Vf!quick(Jy)Zg}Vf!propose(Jy,Zu)Wl d=Ul,1,Zz)Zr soft Z9 old=win.Vv(m)Vk Jn=Hy;Z4 rescue=[&](Za bump Xb X5||X3<pivot)Zd;Za grant=Jn*(lose+X3*X3*ramp)Zr X3>=origin+.01&&d+grant<=bump&&Qu Vc.s>>34)&15)<freq Xb d+grant+radiusW*scal<=bump)Zd;Z4 loss=[&]Y3{if(a<0||b>=N)Zd 0.;Zc Ue[b]Lb;Zd res[x]+bid[y]-(e&Xm*Kl*Yk+(e Jj*Kw;}Vk opt=Xj{loss(Um-1,Ke),loss(V8,Um),loss(Ke-1,V8+1)});grant=gateW*grant+grantW*opt;Vl d+factorR*grant>bump&&Y2,m)Z9 x=Z3[Um],y=Z3[V8]Zr tick-Jp[x][y]<expire&&Qu Vc.s>>30)&15)<margin)Zd;W7=X3>=origin?layers:0;if(chainStep(s,win,m,d+Jn,Zz,Z1,W7)){++Uz Zr!Qq)Ym}Yz Jp[x][y]=tick;}}Zr d+Jn+Z1*old<=0){rescue(0);Zh}Z4 U9=Xw x){Zd d+Jn<=Z1*x;}Y8 Xr=win.Vm(s,m,old,U9)Zr Xr==Zo::Vi||U9(Xr)Zg if(!(X5==2?fourPrec(Kg:X5?K9(Kg:Y2,m))Xb!X5&&Zc(Vc.s>>50&15)<liftR&&lift(s,m,win,Jn,Zz,Z1,Vc)){Uz++Zr!Qq)Ym}Zh Vl!X5)turn(s,win,m,Xr);Yz{Vp;win.update(s,m,Xr);}}Yz{if(d<0&&d+(Hy)<=0 Zg if(!Q5(Kg Zg Vp;}Uz++Zr!Qq&&(d>0||soft||Zz!=V5)&&H7<=B)Ym}closeWindows();Ym Wt=0;}Ze uint16_t J8 Ll;Va Vn=0;Yc buildNetEdges(Xb!net.n){Vn=0;Zd;}W3)memset(J8[i],0,sizeof(uint16_t)*N)Yy r=0;r<net.n;++r){Zi X7*Q1=net.p[r];Yp+1<Hn)J8[Q1[k]][Q1[W1]++;}Vn=net.n;}Lk J9 Y3{if(a<0||b<0||a>=N||b>=N||!Vn)Zd 0.0;Zd Y0 V5,Za(J8[a][b])/Vn);}Yq Band{using U64=Zw;Yq Ko{U64 a,b;Ko operator&(Ko x)Kd{a&x.a,b&x.b};}Ko operator|(Ko x)Kd{a|x.a,b|x.b};}Yr mark(Zc k){(k<64?a:b)|=Qb(k&63);}Yr del(Zc k){(k<64?a:b)&=~(Qb(k&63))Wr Wv()Kd a?Xo(a):64+Xo(b)Wr pop(Xb a Z9 i=Xo(a);a&=a-1;Zd i Wr i=Xo(b)+64;b&=b-1;Zd i;}Yt has(Zc k)Kd((k<64?a:b)>>(k&63))&1 Wr Y1()Kd __builtin_popcountll(a)+__builtin_popcountll(b);}operator Yt()Kd a||b;}};Ze Ko Y5(Zc i){Zd{i<64?(Qb i)-1:Hk,i<=64?0ULL:(Qb(i-64))-1};}Ze Ln M=128,H=1<<16,W=1024,K=24;Yq Job{Zc at,to,early,late,Q7,Xy,Wq,Zy;ll o,p;Ko Ub,pref;};Yq Line{Ko rem,due;Zc tm,Xy;Z0 hash;Za Xp;};Yq Ed{Za raw,f;Z0 code;Zc src;J7 Ka;};Yq Back{J7 father,Ka;}Y8 Yw=244,degree=15,Jq=112,cap=6;Za W8=1.;Za fee=0.188,noise=.044,alpha0=.24,disp=.12;Zc cutbin[W*(K+8)]Vk margin=.11,bins=126;Za noise0[4096]Vk wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Yh={}Y8 tries=5,land=2;Za breadth=1.04,capRange=.6,wide=1.4;Hq>select(Yx,X9 Z9 n=Y0{N,126,Jq/2+Zv(Jq)}Lj Qe>=chance Z9 Xx=Zv(N-n+1)Zr Zv(5)H2)Xx=Zv(2)?0:N-n;Wx(brk,N,1);Zd{Xx,Xx+n}Wr Y1=Y0 land,(n+10)/11)Vk Hc=Ux,cash Yh,Qt Yh;Zc Kx Yh,center[2]Y8 Xz=N,Xe Qw i=1;i<N;i++Z9 a=Up-1],b=Up]Vk ev=sv(Qr*Yk-.002*rv(Qr;cash[i]=(ev-grip*(res[a]+bid[b]))/Hc+mix*(Vn?J9(Qr:Wa.strength(Qr);Kx[i-1]=i;}cash[0]=.5;Za g=1.e6;Zc Wv=Zv(N),V3=Zv(N)Yy r=0;r<tries;r++Z9 i=1+Zv(Hl),a=Up-1]Y8 num=Y0 J5[a],14)Zr!num X4 u=X8[a][Zv(num)]Y8 j=Ks Zr!j||abs(j-i)<n/6||abs(j-i)>capRange*N Wl b=cash[i]+cash[j]+(res[a]+bid[u]-sv(a,u)*Yk+.002*rv(a,u))/Hc;if(b<g)Wv=i,V3=j,g=b;}center[0]=Wv;center[1]=V3;Za fuzz
=wobble*(.5+Qe)Vk w=wide*Y0 N,Xj n,Zc(n*(1+Qe))))Yy i=1;i<N;++i Z9 d=N;X6<Y1;j++)d=Y0 d,abs(i-center[j]))Vk z=(d*Y1-.42*n)/w;Za near=z;Qt[i]=near+breadth*cash[i]-fuzz*shock[V0 Vo];brk[i-1]=0;}J6(Kx,Kx+n-1,Kx+Hl,[&]Y3{Zd Qt[a]<Qt[b];});Yp<n-1;k++Z9 i=Kx[k];Xz=Y0 i,Xz);Xe=Xj i,Xe);brk[i-1]=1;}Xz=Xj 0,Xz-1);Xe=Y0 N,Xe+1)Zr Xz<n/6)Xz=0;if(N-Xe<n/6)Xe=N;Zd{Xz,Xe}Wr Hd=0,tab[H]={},loc[H],own Yh,Q9[M],Ut;Z0 Wh[M]Vk Xp[M][M],share[M],Q4[M],V6,Hc;ll po[M],pp[M]Y8 pi[M];Job Ka[M];Ed pool[W*(K+8)];Line Xc[W],after[W];Back route[M][W];Band(){RNG gen(212733)Zj Z4&x:Wh)x=gen.Y4();}Za w Y3 Zi{Zk e=Zm[a][b];Zd(e&Xm*V6-(e Jj*Kw;}Yr prepare(Yx,X9,Zc l,Zc r,Yt rev){Hc=Ux;V6=Yk*Kl;Zc m=0;Wx(own,N,-1)Yy i=l;i<r;Z9 j=i+1;Y7 j<r&&!brk[j-1])++j;Job&z=Ka[m++];z.at=i;z.to=j;i=j;}Ut=m;if(rev)reverse(Ka,Ka+m);po[0]=pp[0]=pi[0]=0;Ya<m;i++H6&z=Ka[i]Y8 a=z.at,b=z.to;Zc low=0,Hb=N;Wn Qo=X0;own[u]=i;low=Xj low,Kf-k+a);Hb=Y0 Hb,Qi-k+a);}z.Wq=b-a;z.early=rev?r-Hb-z.Wq:low-l;z.late=rev?r-low-z.Wq:Hb-l;z.o=Uw;z.p=Uy Zr rev)Qh(z.o,z.p);z.Q7=Z3[rev?b-1:a];z.Xy=Z3[rev?a:b-1];po[i+1]=po[i]+z.o;pp[i+1]=pp[i]+z.p;pi[i+1]=pi[i]+z.Wq;Q9[i]=i;}sort(Q9,Q9+m,Xw i,Zc j){Zd Ka[i].late<Ka[j].late;});Ya<m;i++)Ka[Q9[i]].Zy=i;Zc Vv=l?Z3[l-1]:N,Y4=r<N?Z3[r]:N;Ka[m].Xy=rev?Y4:Vv;Ka[m].Q7=rev?Vv:Y4;Z4 arc=[&]Y3{Zd rev?w(b,a):w(Qr;}Yy Uk<=m;a++Qo=Ka[a].Xy,b=a==m?0:a+1,v=Ka[b].Q7;Za z=arc(Jg;Q4[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(rev?bid[u]-res[v]:res[u]-bid[v]))+alpha0*(rev?bid[u]:res[u]));}Ya<=m;i++){Job&d=Ka[i];d.pref={};d.Ub={}Zr i<m)Ud=d.at;k<d.to;k++Ju=X0 Yy a:(rev?K5[v]:V1)Hz own[a]>=0&&own[a]!=i)d.Ub.mark(own[a]);}Za Qg[K]Y8 nn=0,ind[K]Y8 k=i==m?0:i+1;X6<=m;j++Qd Vm=arc(d.Xy,Ka[j].Q7)-Q4[j]+share[j?j-1:m]-share[i];Xp[i][j]=Vm/Hc;if(Vn&&j!=m&&j!=i&&j!=k Qd ns=rev?J9(Ka[j].Q7,d.Xy):J9(d.Xy,Ka[j].Q7)Zr ns>0.01)Vm+=0.12*Hc*ns;Vl j==m||j==i||j==k Wl z=Vm-disp*Hc*(.014*abs(pi[k]-pi[j])+.2*Y0 4,Xj{0,Ka[j].early-pi[k],pi[k]-Ka[j].late}))Lj nn==degree&&Qg[nn-1]>=z X4 t=Y0 nn,degree-1);Y7 t&&Qg[t-1]<z)Qg[t]=Qg[t-1],ind[t]=ind[t-1],--t;Qg[t]=z;ind[t]=j;nn=Y0 nn+1,degree);}X6<nn;j++)d.pref.mark(ind[j]);}}Yr scan(Zl,X9,Zc l,Zc r,Yt rev,Za stop){prepare(s,Vc,l,r,rev)Y8 m=Ut;Line*x=Xc,*y=after;x[0]={Y5(m),Y5(m),0,m,0,0}Y8 n=1,Yf=-1,ix=H5 Hb=1.e-12,low=-1.;Zc owner=0,id0=-1;Za ev=fee*Hc*(.4+1.2*Qe),eta=noise*Hc*1.7*Qe Vk inv=W8*Xn/Hc;ev/=Hc;eta/=Hc;Ya<4096;i++)noise0[i]=eta*shock[V0 Vo];Yp<m&&n;k++Xb!(k&3)&&Zp>stop)Xg Zc num=0;Hd++Y8 counts[256]={}Vk floor=low-margin;Ko suffix={~Y5(k+1).a&Y5(m).a,~Y5(k+1).b&Y5(m).b}Yy j=0;j<n;j++H6&t=x[j];Ko a=t.rem;Zc w=Q9[t.due.Wv()],expires=Ka[w].late,at=t.tm;if(expires<at X4 v=t.Xy;Ko heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Y8 gaps=heads.Y1();Ko Ky=(heads|Ka[v].pref)&a;Zc base=heads.Wv(Lj base+1<m&&a.has(base+1))Ky.mark(base+1)Zr expires==at)Ky={},Ky.mark(w);Y7 Ky Z9 i=Ky.pop();Z4&z=Ka[i]Zr z.early>at||z.late<at||(i!=w&&expires<at+z.Wq)||(z.Ub&a)X4 g=gaps+Zc(i&&a.has(i-1))+Zc(a.has(i+1))-1;if(g>cap Zg ll C=0;if(i!=base){Ko b=a&Y5(i);Y7 b Qo=b.Wv()Y8 e;if(u<64){U64 U5=(~b.a)&(Hk<<u)Zr U5){e=Xo(U5);b.a&=(Hk<<e);}Yz{e=64;b.a=0;}}Yz{U64 U5=(~b.b)&(Hk<<(u-64));e=64+Xo(U5);b.b&=(Hk<<(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Za d=t.Xp+Xp[v][i]-C*inv;Ko tail=a;tail.del(i)Zr tail.a==suffix.a&&tail.b==suffix.b Qd Xa=d+Xp[i][W1 Zr Xa>Hb)Hb=Xa,Yf=k,owner=j,id0=i;}Z0 h=t.hash^Wh[i]Y8 b=(h+Wh[i]*13585u)H4;Za fit=d-ev*g+noise0[V0&4095]Zr fit<floor&&n>Yw
/2&&h!=0 X4 e;if(tab[b]==Hd&&pool[loc[b]].code==h&&pool[loc[b]].Ka==i){e=loc[b]Zr d<=pool[e].raw Zg counts[cutbin[e]]--;}Yz tab[b]=Hd,loc[b]=e=num++Y8 bin=84+Zc(Uf(fit-low)*bins,-84.,171.));counts[bin]++;cutbin[e]=bin;pool[e]={d,fit,h,j,(J7)i};}}Zc cap=Yw,He=255;Y7 He>0&&cap>counts[He])cap-=counts[He--]Zr num>=Yw)low+=(He-84)/bins;Yz low=Xj-2.5,low-.2);n Qw Uk<num&&n<Yw;a++Z9 b=cutbin[a]Zr b<He||(b==He&&--cap<0)X4 j=n++;Z4&c=pool[a]Y8 i=c.Ka;Z4&z=Ka[i];Z4&t=y[j];t=x[c.src];route[k][j]={(J7)c.src,(J7)i};t.Xp=c.raw;t.rem.del(i);t.due.del(z.Zy);t.tm+=z.Wq;t.Xy=i;t.hash=c.code;}Qh(x,y);Vl Yf>=0 Z9 ids[M];ids[Yf]=id0;ix=owner;Ud=Yf-1;k>=0;k--H6 z=route[k][ix];ids[k]=z.Ka;ix=z.father;}Z4 p=Z3;Zc a=rev?r-pi[Yf+1]:l;Yp<=Yf;k++H6&z=Ka[ids[rev?Yf-k:k]]Yy j=z.at;j<z.to;j++)p[a++]=Z3[j];Vl!X1(p))Zd;if(V4>B)W8=Y0 32.,W8*1.35);Yz{W8=Xj 1.,W8*.91)Zr scoreF(p)>s.F()+1.e-12)s.Wy p),Ym}}}Yr apply(Zl,X9,Za stop){Y7 Zp<stop H6[l,r]=select(s,Vc)Y8 a=r-l;scan(s,Vc,l,l+a,Zv(2),stop);}}};Yc polish(Zl,Hj){Z7>firstSucc(N),lastPred(N);Yt Hf=H3 Y7 Hf&&Zp<Zy){Hf=Zt Zb Uk<N&&Zp<Zy;a++)Zb Wq=1;Wq<=4;Wq++)Zb dir=0;dir<2;dir++)Zb d=1;d<N;d++){Uj m;X5=0;if(dir==0){Um=a;Ke=a+Wq;V8=Ke+d-1;}Yz{Ke=a;V8=a+Wq-1;Um=a-d;Vl Um<0||V8>=N||Ke>V8)Xg Wo Zr Ul,1)>Wf&&Q5(Kg){Vp;Hf=H3}Vl Zp>=Zy)Xg W3 Z9 fs=N,lp=-1;Zb v:K5[Up]])fs=Y0 fs,Vz)Yy u:Ub[Up]])lp=Xj lp,Ks);firstSucc[i]=fs;lastPred[i]=lp;}Zb Uk+2<N&&Zp<Zy;++a Z9 x=Z3[a],cMax=Y0{Hl,hi[x],firstSucc[a]-1})Yy c=a+2;c<=cMax;++c Z9 y=Z3[c]Zr lo[y]>a||lastPred[c]>=a Zg Uj m{};X5=1;Um=a;Ke=-1;V8=c;deltaSwap(Kg Zr Ul,1)>Wf&&feasibleSwap(Kg){Vp;Hf=H3 Xg}}}}Ym}Yc considerRoute(Zs&W9,Qp&Wg){Zs Qa;Qa.Wy Wg);Yt improves=W9.Xa>B?Qa.Xa<W9.Xa:Qa.Xa<=B&&Qa.F()>W9.F()+Wf;if(improves&&X1(Wg)){W9=std::move(Qa);Yu(W9);}}Yc mergeChains(Zl,X9,Zc Xz,Zc Xe,Za Hg){Yq Chain{Z7>jobs,required;Zf<ll>Wb{0};}Uu[2];Z7>color(N,-1),Qg(N,0)Y8 X2=0;V7 run=1+Zv(6)Yy k=Xz;k<Xe;Z9 stop=Y0 Xe,k+1+Zv(run))Zj;k<stop;++k Ju=X0;Chain&c=Uu[X2];color[v]=X2;c Qc.K1;Qg[v]=Zc(c Qc Yj);c.Wb.Zn c.Wb.Jl()+Kr);}X2^=1;Vl Uu[1]Qc.Xf)Zd;Zb d=0;d<2;++d)Zb v:Uu[d]Qc Z9 need Qw u:V1)if(color[u]==1-d)need=Xj need,Qg[u]);Uu[d].required.Zn need);}V7 n0=Uu[0]Qc Yj,n1=Uu[1]Qc Yj,stride=2*(n1+1);Vb Xl=-1e100;Lp>dp((n0+1)*stride,Xl);Zf<Z0 char>Qm(dp Yj,0);V7 Vv=Uo(Xz-1),after=Uo(Xe);Vb gainWeight=V2 s.G);Z4 arc=Xw u,W2 gainWeight*sv(Jg Ua(Jg;};dp[0]=dp[1]=0;Ya<=n0;++i)X6<=n1;++j Z9 Wc=i*stride+2*j,k=Xz+i+j;if(dp[Wc]==Xl&&dp[Wc+1]==Xl X4 prev0=i?Uu[0]Qc[i-1]:Vv,prev1=j?Uu[1]Qc[j-1]:Vv;ll Ld=L0+Yn[Xz]+Uu[0].Wb[i]+Uu[1].Wb[j]Yy d=0;d<2;++d Z9 h=d?j:i,other=d?i:j;Zi Chain&c=Uu[d]Zr h==Zc(c Qc Yj)||c.required[h]>other X4 v=c Qc[h]Zr k<Vw||k>Vt Wl f0=dp[Wc]+arc(prev0,v),f1=dp[Wc+1]+arc(prev1,v)Y8 dest=d?Wc+3:Wc+stride;dp[Lo=Xj f0,f1)-Hg*Za(Ld*Vx)/B;Qm[Lo=f1>f0;}}Zc i=n0,j=n1,off=i*stride+2*j;Zc d=dp[off+1]+arc(Uu[1]Qc.Jl(),after)>dp[off]+arc(Uu[0]Qc.Jl(),after);Z7>p=Z3;Ud=Xe-1;k>=Xz;--k Z9 Kn=Qm[i*stride+2*j+d];Kq=d?Uu[1]Qc[--j]:Uu[0]Qc[--i];d=Kn;}Uq;}Yc Hh(Zl,X9,Zc Yw,Zc maxRun,Za Hg,Hj){Yq Unit{Zc begin,end,earliest,latest;ll Wb,Zz;};Zf<Unit>Ut;Z7>owner(N)Ui Z9 b=Y0 N,a+1+Zv(maxRun));Unit u{a,b,0,N,Uw,Uy}Yy h=a;h<b;++h Ju=Z3[h];owner[v]=Ut Yj;u.earliest=Xj u.earliest,Vw-(h-a));u.latest=Y0 u.latest,Vt-(h-a));}Ut.Zn u);a=b;}V7 n=Ut Yj;Yw=Y0 Yw,n);V7 masks=1<<(Yw-1),Jq=2*Yw,Wu=masks*Jq;Vb Xl=-1e100;Z7>needed(n*Yw,0)Yy Xc=0;Xc<n;++Xc)Zb t=0;t<Yw&&Xc+t<n;++t){Zi Unit&u=Ut[Xc+t]Yy h=u.begin;h<u.end;++h)Zb p:Ub
[Z3[h]]Z9 idx=owner[p]Zr idx>=Xc&&idx!=Xc+t)needed[Xc*Yw+t]|=1<<(idx-Xc);}}Vb V6=V2 s.G);Lp>link(n*(4*Yw+1))Yy Uk<n;++a)Zb b=Xj 0,a-2*Yw);b<Y0 n,a+2*Yw+1);++b Z9 x=Z3[Ut[a].end-1],y=Z3[Ut[b].begin];link[a*(4*Yw+1)+2*Yw+b-a]=V6*sv(x,y)Ua(x,y);}Lp>dp(Wu,Xl),Y4(Wu);Zf<Z0 J7>Jl((n+1)*Wu);Z7>Y1(masks),advance(1<<Yw)Yy m=1;m<masks;++m)Y1[m]=Y1[m>>1]+(m&1)Yy m=1;m<(1<<Yw);++m)advance[m]=(m&1)?1+advance[m>>1]:0;dp[Yw-1]Qw Ja=0;Ja<n;++Ja Xb(Ja&7)H2&&Jz;fill(Y4.Yl,Y4.Qj,Xl)Yy m=0;m<masks;++m Z9 Xc=Ja-Y1[m]Zr Xc<0||Xc>=n X4 Jb=m<<1;if(n-Xc<Yw&&(Jb>>(n-Xc))X4 Ws=Ut[Xc].begin;ll Ld=L0+Yn[Ws]Yy U5=Jb;U5;U5&=U5-1){Zi Z4&u=Ut[Xc+Xt(U5)];Ws+=u.end-u.begin;Ld+=u.Wb Wr Jr=((1<<Y0 Yw,n-Xc))-1)&~Jb Zj;Jr;Jr&=Jr-1 Z9 t=Xt(Jr),b=Xc+t Zr(needed[Xc*Yw+t]&~Jb)||Ws<Ut[b].earliest||Ws>Ut[b].latest X4 combined=Jb|(1<<t),Q8=advance[combined],dest=(combined>>(Q8+1))*Jq+Yw+t-Q8;Za Yf=Xl;Zc Q4 Qw z=0;z<Jq;++z Qd Qt=dp[m*Jq+z]Zr Qt==Xl X4 a=Xc+z-Yw;if(a>=0)Qt+=link[a*(4*Yw+1)+2*Yw+b-a]Zr Qt>Yf){Yf=Qt;Q4=m*Jq+z;}Vl Yf==Xl Zg Yf-=Hg*Za(Ld*Ut[b].Zz)/B;if(Yf>Y4[Lo){Y4[Lo=Yf;Jl[(Ja+1)*Wu+Lo=Q4;}}}dp.Qh(Y4)Wr z=max_element(dp.Yl,dp.Yl+Jq)-dp.Yl Zr dp[z]==Xl)Zd;Z7>p(N)Y8 end=N;Zb Ja=n;Ja>0;--Ja Z9 Xc=Ja-Y1[z/Jq],idx=Xc+z%Jq-Yw;Zi Z4&u=Ut[idx];end-=u.end-u.begin;copy(Z3.Yl+u.begin,Z3.Yl+u.end,p.Yl+end);z=Jl[Ja*Wu+z];}Uq;}Yc exactBudget(Zl Xb N>18||H7<=B)Zd;V7 Ww=1<<N;Zf<ll>Ld(Ww,L0),Yf(Ww,B+1);Zf<Z0 char>Qm(Ww);Z7>need(N,0)Jf)Zb p:V1)Jh|=1<<p;Yf[0]Qw Vr=0;Vr<Ww;++Vr Xb Vr)Ld[Vr]=Ld[Vr&(Vr-1)]+O[Xt(Vr)]Zr Yf[Vr]>B X4 Ws=Qn(Vr)Yy Xz=(Ww-1)^Vr;Xz;Xz&=Xz-1 Ju=Xt(Xz)Zr(Jh&~Vr)||Ws<Vw||Ws>Vt Zg ll Xa=Yf[Vr]+Ld[Vr]*Wp Y8 dest=Vr|(1<<v)Zr Xa<Yf[Lo){Yf[Lo=Xa;Qm[Lo=v;}}Vl Yf.Jl()<=B){Z7>p(N)Y8 Vr=Ww-1;Ud=Hl;k>=0;--k){Kq=Qm[Vr];Vr^=1<<Kq;}s.Wy p);Ym}}Yc exactBitmaskDP(Zl,Hj Xb N<2||N>15||Jz;V7 Ww=1<<N;Zf<ll>Ld(Ww,L0)Yy m=1;m<Ww;++m)Ld[m]=Ld[m&(m-1)]+O[Xt(m)];Z7>need(N,0)Jf)Zb u:V1)Jh|=1<<u;Z4 Ji>{Vb NEG=-1e100;Lp>dp(Zq)Ww*N,NEG);Zf<uint8_t>par(Zq)Ww*N,255)Vk cw=Zz*Xn;Kc Hz!Jh&&Vw==0)dp[Zq)(1<<v)*N+v]=-cw*(Za)(L0*Wp)Yy m=1;m<Ww;++m Xb(m&1023)H2&&Jz{}Y8 Ws=Qn(m)Zr Ws>=N Zg ll c=Ld[m];Vb*Q1=&dp[Zq)m*N]Yy U5=((Ww-1)^m);U5;U5&=U5-1 Ju=Xt(U5)Zr(Jh&~m)||Ws<Vw||Ws>Vt Wl costTerm=cw*(Za)(c*Wp),J4=NEG;Zc bestU=-1;Zb ub=m;ub;ub&=ub-1 Qo=Xt(ub)Vk Qt=Q1[u]Zr Qt<=-1e90 Wl nv=Qt+V6*sv(Jg Ua(Jg-costTerm;if(nv>J4){J4=nv;bestU=u;}Vl bestU>=0){Zx idx=Zq)(m|(1<<v))*N+v;if(J4>dp[idx]){dp[idx]=J4;par[idx]=(uint8_t)bestU;}}}}Zc bestLast=-1;Za bestVal=NEG;Kc Qd Qt=dp[Zq)(Ww-1)*N+v]Zr Qt>bestVal){bestVal=Qt;bestLast=v;}Vl bestLast<0)Zd{};Z7>p(N)Y8 m=Ww-1,W5=bestLast;Ud=Hl;k>=0;--k){Kq=W5;Zc Kn=par[Zq)m*N+W5];m^=(1<<W5);W5=Kn;}Zd p;}Vk Zz=V5;Zb iter=0;iter<5&&Zp<Zy;++iter Qd V6=V2(Ug?s.G:Km.G));Z4 p=Qy=V4;Lc,0.5*(V5+Zz));}}Hi smallSearch(Zl,Hj){Z7>Wg(N),need(N)Jf)Zb u:V1)Jh|=1<<u;Z0 visits=0;Yt stopped=Zt Z4 dfs=[&](Z4&&self,Zc k,Zc Vr,ll Ld,ll Xa,Za g,Za e)->Yr{if((++visits&4095)H2&&Zp>=Zy)stopped=H3 if(stopped||Xa>B)Zd;if(k==N Qd f=logq(g)-Za(Xa)/B-0.002*e;if(f>U6){s.Wy Wg);Ym}Zd;}Kc Hz!(Vr&(1<<v))&&Vt<k)Zd;Kc Xb(Vr&(1<<v))||(Jh&~Vr)||Vw>k X4 Xy=k?Wg[k-1]:-1;Wg[k]=v;self(self,k+1,Vr|(1<<v),Ld+Kr,Xa+Vx*Ld+POUT[v]*Kr,g+sv(Xy,v),e+rv(Xy,v));}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;}Yc exactWindowDP(Zl,Hj Xb N<=15||Jz;Zf<Z7>>C(N+1);Zf<ll>forcedO(N+1,L0)Y8 maxC=0;Yp<=Hn){Kc Xb Vt<k)forcedO[k]+=Kr;Vf Vw<k&&Vt>=k)C[k].K1;}maxC=Xj maxC,Wm C[k]Yj)Zr maxC>20)Zd;}Zf<Z7>>bitOf(N+1,Z7>(N,-1));Yp<=Hn)Zb Hr<Wm C[k]Yj;++b)Hp[C[k][b]]=b
;Z4 Ji>{Yq St{Zk Vr;X7 Xy;Za Qt;Zc Qm;};Zf<Zf<pair<X7,X7>>>Ha(N+1);Zf<Zf<St>>lay(2);lay[0].Zn{0u,-1,0.0,-1});Ln HSIZE=1<<20,MAX_ST=24000;Zf<Zw>hkey(HSIZE,Hk);Z7>hval(HSIZE,-1),touched;touched.reserve(16384);Yp<Hn Xb(k&7)H2&&Jz{}Y8 mustBitMask=0,Js=-1;Z7>elig;Kc)if(Vw<=k&&Vt>=k){elig.K1 Zr Vt==k Xb Hp[v]>=0)mustBitMask|=1<<Hp[v];Yz Js=v;}}Zc szK=Wm C[k]Yj,nextBit[22]Yy Hr<szK;++b)nextBit[b]=bitOf[W1[C[k][b]];Yq EI{Zc v,ob,nb;Zk preq;};Zf<EI>einf;Zb v:elig){Yt blk=Zt Zk preq Qw u:V1 Xb Qi<k X4 bu=Hp[u]Zr bu>=0)preq|=1u<<bu;Yz{blk=H3 Xg}Vl!blk)einf.Zn{v,Hp[v],bitOf[W1[v],preq});}Z4&curL=lay[k&1];Z4&Jt=lay[!(k&1)];Jt.clear()Yy Ws:touched){hkey[Ws]=Hk;hval[Ws]=-1;}touched.clear()Yy si=0;si<Wm curL Yj;++si){Zi St&st=curL[si];Zk missM=K0 mustBitMask&~st.Vr;Zc nMiss=Qn(missM)+(Js>=0?1:0)Zr nMiss>1 Zg ll Ld=forcedO[k];Zk mm=st.Vr,proj=0;Y7 mm Z9 b=Xt(mm);mm&=mm-1;Ld+=O[C[k][b]]Y8 nb=nextBit[b]Zr nb>=0)proj|=1u<<nb;}for(Zi Z4&ei:einf Ju=ei.v;if(ei.ob>=0&&((st.Vr>>ei.ob)&1u)Zg if(nMiss==1 Xb Js>=0 Xb v!=Js Zg}Vf ei.ob<0||!((missM>>ei.ob)&1u)Zg Vl(ei.preq&~st.Vr)!=0 Zg Zk nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Vk lk=st.Xy>=0?(V6*sv(st.Xy,v)Ua(st.Xy,v)):0.0;Za nv=st.Qt+lk-Zz*Za(Ld*Wp)*Xn;Zw Wh=((Zw)nm<<10)|(Zw)(v+1)Y8 h=Qu Wh*0x9e3779b97f4a7c15ULL)>>(64-20));Y7 hkey[h]!=Hk&&hkey[h]!=Wh)h=(h+1)&(HSIZE-1)Zr hkey[h]==Hk){hkey[h]=Wh;hval[h]=Wm Jt Yj;touched.Zn h);Jt.Zn{nm,(X7)v,nv,si});}Yz{Zc ix=hval[h]Zr nv>Jt[ix].Qt){Jt[ix].Qt=nv;Jt[ix].Qm=si;}}}Vl Jt.Xf)Zd{}Zr Jt Yj>MAX_ST){J6(Jt.Yl,Jt.Yl+MAX_ST,Jt.Qj,[](Zi St&a,Zi St&b){Zd a.Qt>b.Qt;});Jt.U4(MAX_ST);}Ha[W1.reserve(Jt Yj)Zj Z4&v:Jt)Ha[W1.emplace_back(v.Xy,v.Qm);}Z4&fin=lay[N&1]Zr fin.Xf)Zd{}Y8 bi Qw i=1;i<Wm fin Yj;++i)if(fin[i].Qt>fin[bi].Qt)bi=i;Z7>ord(N)Y8 ci=bi;Ud=N;k>=1;--k){ord[k-1]=Ha[k][ci].Wv;ci=Ha[k][ci].V3;}Zd ord;}Vk Zz=V5;Zb it=0;it<5&&Zp<Zy;++it Qd V6=V2(Ug?s.G:Km.G));Z4 p=Qy=V4 Vk prevBest=U6;Lc,0.5*(V5+Zz));Vf it>=1&&fabs(U6-prevBest)<Wf)Xg}}Zc main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Vb TL=atof(envs("ROUTE_TL","4.75"));RNG Vc(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);readAll();N=Wm Xu;L0=Xu;B=Xu;Qv.U4(N);O.U4(N);PIN.U4(N);POUT.U4(N);Qsum=0;Uh){Qv[i]=readReal();O[i]=Xu;PIN[i]=Xu;POUT[i]=Xu;Qsum+=Qv[i];anchorCost+=PIN[i]*L0+O[i]*POUT[i];}SR.assign(Zq)N*N,0)Ki<Zq)N*N;i++)SR[i]=Y0 readMilli(),100000u)Ki<Zq)N*N;i++)SR[i]|=Y0 readMilli(),1000u)<<17;Zc M=Wm Xu;K5.W0,{});Ub.W0,{})Yy e=0;e<M;e++Qo=Wm Xu-1,v=Wm Xu-1;K5[u].K1;V1.Zn u);}lo.U4(N);hi.U4(N);Uh){lo[i]=Wm Xu-1;hi[i]=Wm Xu-1;}U=Qsum+100.0*(Hl);Xn=V5/(Za)B;propagateWindows();Uh)data0[i]={Zc(O[i]),Zc(PIN[i]),X7(lo[i]),X7(hi[i])}Vk maxRowS Qw Uk<N;a++Qd m Qw Hr<N;b++)m=Xj m,sv(Qr);maxRowS+=m;}QG_EST=Xj V5,Qsum+0.7*maxRowS);toll=.15;slotPrices();edgePrices(V5/QG_EST);Jv;Zf<pair<string,Z7>>>Q0;Z7>edf=Kz[](Zc,W2 Vu(v);}Lj edf.Xf||!X1(edf)){V9 none(N,0);edf.clear();edfFrom(none,0,&edf);}Q0.Zn{"edf",edf}Lj N>1)Q0.Zn{"sidney",Qz(sidneyOrder(Y0 TL*0.14,Zp+0.55)))}Lj N>1)Q0.Zn{"nn",Kz[](Zc Xy,W2 Xy<0?1e-9*Vu(v):wEdge(Xy,v);})})Vk Ql=0;if(N>1&&N<=600)Q0.Zn{"cc",Qz(cycleCoverPath(Ql))}Lj N>10)jointSeeds(Q0,Vc,TL*0.13);Zs W5;Yt have=Zt Za bestSeedF=-Z8;ll Wd=numeric_limits<ll>::Xj)Zj Z4&[name,p]:Q0 Xb!X1(p)Zg ll c=V4 Vk f=scoreF(p);Yt better=!have||(c<=B&&(Wd>B||f>bestSeedF))||(c>B&&Wd>B&&c<Wd)Zr better){W5.Wy p);have=H3 bestSeedF=f;Wd=c;}Vl!have Xb!X1(edf))Zd 1;W5.Wy edf);}Yu(
W5);Yt exact=N<=10&&smallSearch(W5,TL*0.8)Zr N>=2&&!exact){exactBudget(W5)Zr N<=15)exactBitmaskDP(W5,Y0 TL*0.30,Zp+0.6));Yz exactWindowDP(W5,Y0 TL*0.25,Zp+0.45)Lj W5.Xa>B){Hh(W5,Vc,7,1,1e10,TL*0.2)Yy pass=0;pass<8&&W5.Xa>B&&Zp<TL*0.18;++pass)mergeChains(W5,Vc,0,N,1e6)Yy restart=0;W5.Xa>B&&Zp<TL*0.96;++restart){Zs attempt=W5;if(restart%3==1){Zi Z4&p=Q0[Zv(Q0 Yj)].V3;if(X1(p))attempt.Wy p);}budgetPhase(attempt,Vc,Y0 TL*0.96,Zp+TL*0.065)Lj attempt.Xa<W5.Xa)W5=std::move(attempt)Zr W5.Xa>B)Hh(W5,Vc,7,1+Zv(5),1e10,TL*0.96);}}Yu(W5);{Zc mobility=0;W3)mobility+=hi[i]-lo[i]Vk cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;anneal(W5,Vc,TL*(N<50?.962:cutoff),.7);W5=Ug?W5:Km;if(N>=50&&!Ug Qd tm=Zp Zr net.n)net.solve(W5,Y0 TL*.945,tm+TL*0.05));buildNetEdges()Vk preBF=U6;Ze Band w;w.apply(W5,Vc,TL*.98)Zr net.n&&U6>preBF+Wf&&Zp<TL*.990){W5=Km;net.solve(W5,Y0 TL*.992,Zp+TL*0.015),Xj 0,net.n-960));}}}Zs s=Ug?W5:Km;polish(s,TL*0.994)Zr!Ug&&Zp<TL){s=Km;polish(s,TL);}}Qp&out=Ug?W5.p:Km.p;string buf Qf){buf+=to_string(out[mirrored?Hl-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;}
