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
#define Zr (size_t
#define Zs ;if(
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
#define Yc Zd Zt
#define Yd Ze void
#define Ye Zb u=0;u<N;u++)
#define Yf Zb u=0;u<N;u++
#define Yg Zl,Zi Move&m
#define Yh s.pos
#define Yi s.invQG
#define Yj .size()
#define Yk [505]
#define Yl begin()
#define Ym offerBest(s);
#define Yn Zb k=0;k
#define Yo s.PO
#define Yp Zb u=0;u<N;
#define Yq Zd true;
#define Yr struct
#define Ys void
#define Yt bool
#define Yu Zi Zl
#define Yv s.PP
#define Yw offerBest
#define Yx width
#define Yy ;Zb
#define Yz min(
#define Y0 else if(
#define Y1 count
#define Y2 precedenceBlock(s
#define Y3 (Zc a,Zc b)
#define Y4 next
#define Y5 prefix
#define Y6 while(IN[IP]>='0'&&IN[IP]<=
#define Y7 ){if(
#define Y8 while(
#define Y9 sizeof(Zc)
#define Xa ;Zc
#define Xb cost
#define Xc Zo::distance
#define Xd right
#define Xe empty()
#define Xf break;
#define Xg weight
#define Xh Yb a=m.a,b=m.b,c
#define Xi max(
#define Xj recent
#define Xk impossible
#define Xl 524287)
#define Xm INV_B
#define Xn __builtin_ctzll
#define Xo value
#define Xp distance
#define Xq diff
#define Xr mainPass
#define Xs Zb j=0;j
#define Xt __builtin_ctz
#define Xu readInt()
#define Xv second
#define Xw [&](Zc
#define Xx start
#define Xy front
#define Xz last
#define X0 left
#define X1 Z5[k]
#define X2 validOrder
#define X3 side
#define X4 fraction
#define X5 Zf Zc
#define X6 m.type
#define X7 int16_t
#define X8 preferred
#define X9 forbidden
#define Va RNG&rng
#define Vb Zi Za
#define Vc rng.Y4()
#define Vd rng
#define Ve total
#define Vf iters
#define Vg 131071)
#define Vh }if(
#define Vi scale
#define Vj Ze Za
#define Vk ;Za
#define Vl Ze Zc
#define Vm else
#define Vn delta
#define Vo netEdgeTotal
#define Vp &65535
#define Vq applyMove(s,m)
#define Vr mask
#define Vs >>17)
#define Vt hi[v]
#define Vu smithRatio
#define Vv before
#define Vw lo[v]
#define Vx PIN[v]
#define Vy Yh[v]
#define Vz pred[v]
#define V0 1.0/Xi 1.0,Qsum+
#define V1 fullCost(p)
#define V2 1.0
#define V3 slope
#define V4 Zi Zc
#define V5 Zh<char>
#define V6 -0.002*rv
#define V7 pred
#define V8 coalFwd
#define V9 Zb k
#define Ua constexpr Zc
#define Ub x=Z5[a],y=Z5
#define Uc m.c
#define Ud Z6 v++)if
#define Ue BEST.p.Xe
#define Uf Ya<N;i++
#define Ug Yy a=0;a<N;
#define Uh Move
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
#define Us Zf Za
#define Ut Z6++v
#define Uu m.a
#define Uv Za Zy,Za Z0
#define Uw Yo[b]-Yo[a]
#define Ux .001+38*Yz.01,Yi)
#define Uy s.at
#define Uz Z5[i
#define U0 prepareIncoming()
#define U1 Yv[b]-Yv[a]
#define U2 accepted
#define U3 makeCandidates()
#define U4 r.Z3
#define U5 IN[IP]==
#define U6 v:succ[u]
#define U7 Ya<N;++i
#define U8 resize
#define U9 bits
#define Wa BEST_F
#define Wb invT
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
#define Wp Z7 Yt
#define Wq (Zc)
#define Wr V9=a;k<b;k++
#define Ws deltaBlock(s,m)
#define Wt Vx+O[v]*POUT[v]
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
#define W4 ){Za
#define W5 assign(N
#define W6 k+1]
#define W7 Zc v){Zd
#define W8 Xb+=m.dC;s.Gi+=m.Uo)
#define W9 cur
#define Qa rebuild
#define Qb freeAll
#define Qc prevDepth
#define Qd costPrice
#define Qe incumbent
#define Qf candidate
#define Qg 1ULL<<
#define Qh .jobs
#define Qi Vd.uni()
#define Qj ;Yn<N;k++
#define Qk rank
#define Ql row
#define Qm swap
#define Qn prev
#define Qo hi[u]
#define Qp end()
#define Qq memcpy
#define Qr coverBound
#define Qs val
#define Qt parent
#define Qu __builtin_popcount
#define Qw Yb u
#define Qx Zi Z8>
#define Qy win.Ve
#define Qz a,b)
#define Q0 ;memmove(p
#define Q1 =0;Zb
#define Q2 cutoff=Xi 0.,ans.Wm-noise)-center
#define Q3 solveLinear(V3,Zy)Zs p.Xe)Xf ll c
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
#define Jh Xj.Y1
#define Ji u,v)
#define Jj need[v]
#define Jk solveLinear=[&](Za V3,Za Zy)->Z8
#define Jl >>19)
#define Jm alternatives(s);U3;initQ(Zu);U0
#define Jn pass
#define Jo edgeScale
#define Jp coin
#define Jq span
#define Jr available
#define Js mustFresh
#define Jt nxtL
#define Ju Yb v
#define Jv Z5.data()
#define Jw s,Vd,m
#define Jx Zp>=Zz)Zd
#define Jy refreshValues(s);refreshBad(s)
#define Jz v=0;Y6'9')v=v*10
#define J0 x=Z5[p1],y=Z5[p2
#define J1 Yg Xh=m.j,d=Uc+1
#define J2 bestV
#define J3 PREFN
#define J4 nth_element
#define J5 short
#define J6 netEdgeFreq
#define J7 netStrength
#define J8 job
#define J9 Ze Z8
#define Ka Ze Yt
#define Kb Zi{Zd
#define Kc m.b
#define Kd lo[u]
#define Ke s,m)
#define Kf r.Y4()
#define Kg Zj Zx i=0;i
#define Kh ;Zi Zk M=0x1FFFFu;Je=Jf n1&M)
#define Ki 56&15)<activeP&&na)u=active[(
#define Kj .001
#define Kk BEST
#define Kl Mask
#define Km m.dC
#define Kn p[k]
#define Ko O[v]
#define Kp Yh[u]
#define Kq y==x||y==x+1)Yc
#define Kr Y3{Zd(a<0||b<0)
#define Ks changed
#define Kt .000002
#define Ku ranking
#define Kv choices
#define Kw scheduleBy(
#define Kx (Zk)
#define Ky Zn v)
#define Kz Zl,Zo&w
#define K0 Xj.Y4[u][
#define K1 Zy=Yz 1e6,Zy*2.5+0.5);Y0 Zy
#define K2 succ
#define K3 flow
#define K4 remCount
#define K5 lambda
#define K6 precedenceSwap
#define K7 edgePrices
#define K8 credit
#define K9 gain
#define Ha trace
#define Hb high
#define Hc unit
#define Hd generation
#define He minbin
#define Hf improved
#define Hg costWeight
#define Hh frontierSearch
#define Hi true;
#define Hj Za Zz
#define Hk ~0ULL
#define Hl back()
#define Hm N-1
#define Hn template<class
#define Ho net.n
#define Hp Xr&&Zu
#define Hq N;++k
#define Hr crossed[u]
#define Hs bitOf[k]
#define Ht pair<Zc,Zc
#define Hu b=0;b
#define Hv temp+(b-a)
#define Hw Yb p1=Uu,p2=Uc
#define Hx Uh m Zs!propose(Jw)Us d=Uj
#define Hy Za)Gi*0.001;E=(Za)Ei*0.001
#define Hz ;Jg=Jf n1 Vs+(n2 Vs+(n3 Vs
#define H0 Jg+=Jf t Vs+(z Vs)-Jf l Vs
#define H1 Wn>=0?Wn:coins[Vc&4095]/Wb
#define H2 (branch?Xv:Z2)
#define H3 Zi Yg Xh=Uc,lenA=b-a,lenB
#define H4 seen
#define H5 ==0
#define H6 >>16
#define H7 ){Z4
#define H8 s.Xb
#define H9 ]Zs v<0)Yc
#define La Yu,RNG&r,Uh&m
#define Lb ;Zk e=Zm[x][y]
#define Lc Un Zs c>B)K1>V2)Zy=Xi V2
#define Ld ctx
#define Le ANC_W
#define Lf indeg
#define Lg place
#define Lh fresh
#define Li merit
#define Lj extension
#define Lk chainStep
#define Ll )Zs
#define Lm Z7 Za
#define Ln Yc Zc
#define Lo dest]
#define Lp Zh<Za
#define Lq std::move
#define Lr Zf if(
#define Ls refresh(s
#define Lt Z5.Yl
#define Lu Zy,Z0
#define Lv tableQ[u]
#define Lw [i])
#define Lx i][j]
#define Ly Xw i,Zc j
#define Lz Zc(PIN Lw,X7(lo Lw,X7(hi Lw
Yr RNG{Zw s;explicit RNG(Zw x):s(x?x:88172645463325252ULL){}Zw Y4(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Za uni(){Zd(Y4()>>11)*(V2/9007199254740992.0)Wv Z3(Zc n){Zd Wq(((Y4()W3*(Zw)Kx n)W3;}};Ze Zi char*envs(Zi char*k,Zi char*d){Zi char*v=getenv(k);Zd v?v:d;}Ze V5 IN;Ze Zx IP=0;Yd readAll(){IN.U8(1<<22);Zx Wu=0 Zj;;Y7 Wu==IN Yj)IN.U8(IN Yj*2);Zx r=fread(IN.data()+Wu,1,IN Yj-Wu,stdin)Zs r==0)Xf Wu+=r;}IN.U8(Wu);IN.Zn 0);}Yd skipWs(){Y8 IN[IP]&&(U5' '||U5'\n'||U5'\r'||U5'\t'||U5'\v'||U5'\f'))IP++;}Ze ll Xu{skipWs();ll Jz+Uk;Zd v;}Ze Zk readMilli(){skipWs();Zk Jz+Kx Uk;v*=1000;if(U5'.'){IP++;Zk Vi=100;Y6'9'){v+=Vi*Kx Uk;Vi/=10;}}Zd v;}Vj readReal(){skipWs()Vk Jz+Uk Zs U5'.'){IP++Vk f=0.1;Y6'9'){v+=Uk*f;f*=0.1;}}Zd v;}Vl N;Ze ll L0,B;Ze Lp>Qv;Ze Zh<ll>O,PIN,POUT;Ze Zh<Zk>SR;Ze Zh<Z8>>K2,V7;J9>lo,hi;Vj Qsum,U;Z7 Zk sr Kr?0u:SR[Zr)a*N+b];}Lm sv Kr?0.0:(Za)(SR[Zr)a*N+b]&0x1FFFFu)*0.001;}Lm rv Kr?0.0:(Za)(SR[Zr)a*N+b]Vs*0.001;}Lm logq(Za G){Zd U==0?0.0:log(Xi Qsum+G,Wk));}Vj Xm=V2;Lm dlogqFast(Za G,Za invQG,Za dG Y7 U==0)Zd 0.0;if(invQG>V2||Qsum+G+dG<V2)Zd logq(G+dG)-logq(G)Vk x=dG*invQG;if(x>=0.05||x<=-0.05)Zd logq(G+dG)-logq(G);Zd x*(V2-x*(0.5-x*(V2/3.0-x*0.25)));}Lm fastAccept(Za z W4 zc=z>-20.0?z:-20.0;zc=zc<0.0?zc:0.0;int32_t U9=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Qq(&r,&U9,sizeof r)Vk v=z>-20.0?(Za)r:0.0;Zd z>=0.0?V2:v;}Ka mirrored;Ze ll anchorCost;Ze ll fullCost(Qx&p){ll Ld=0,c=anchorCost;Zb a:p){c+=PIN[a]*Ld;Ld+=O[a];}Zd c;}Yd fullGEi(Qx&p,ll&Gi,ll&Ei){Gi=Ei=0;Yn+1<N;k++){Zk v=SR[Zr)Kn*N+p[W6];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Yd fullGE(Qx&p,Za&G,Za&E){ll Gi,Ei;fullGEi(p,Gi,Ei);G=(Hy;}Vj scoreF(Qx&p W4 G,E;fullGE(p,G,E);Zd logq(G)-(Za)V1/(Za)B-0.002*E;}Ka X2(Qx&p Y7(Zc)p Yj!=N)Yc Z8>Ww(N,-1)Qj Y7 Kn<0||Kn>=N||Ww[Kn]!=-1)Yc Ww[Kn]=k;}Ye{if(Ww[u]<Kd||Ww[u]>Qo)Yc Zb U6)if(Ww[u]>=Ww[v])Yc}Yq}Yr Data{Zc o,p;X7 e,l;};Ze Data data0 Yk;J9>topo;Vl Le=0;Ze Zh<Zw>ANC_BS,DESC_BS;Wp isAnc Y3{Zd(ANC_BS[Zr)a*Le+(b>>6)]>>(b&63))&1ULL;}Wp hasInter Y3{Zi Zw*da=&DESC_BS[Zr)a*Le],*ab=&ANC_BS[Zr)b*Le]Yy w=0;w<Le;++w)if(da[w]&ab[w])Yq Yc}Wp canBeAdj Y3{Zd a!=b&&!isAnc(Qz&&Xi lo[a]+1,lo[b])<=Yz hi[a]+1,hi[b])&&!hasInter(Qz;}Yd propagateWindows(){Z8>Lf(N,0);Ye Zb U6)Lf[v]++;topo.clear();Z8>st;Ye if(!Lf[u])st.Zn u);Y8!st.Xe Qw=st.Hl;st.pop_back();topo.Zn u)Yy U6)if(--Lf[v]H5)st.Ky Wv W=(N+63)/64;Le=W;Zh<Zw>desc(Zr)N*W,0),anc(Zr)N*W,0)Yy i=Hm;i>=0;i--Qw=topo[i]Yy U6){desc[Zr)u*W+v/64]|=Qg(v%64)Yy w=0;w<W;w++)desc[Zr)u*W+w]|=desc[Zr)v*W+w];}}Uf Ju=topo[i]Yy u:Vz){anc[Zr)v*W+u/64]|=Qg(u%64)Yy w=0;w<W;w++)anc[Zr)v*W+w]|=anc[Zr)u*W+w];}}ANC_BS=anc;DESC_BS=desc;Z4 members=[&](Zi Zh<Zw>&bs,Zc u){Z8>out;Zb w=0;w<W;w++){Zw x=bs[Zr)u*W+w];Y8 x Yb b=Xn(x);out.Zn w*64+b);x&=x-1;}}Zd out;}Yy round=0;round<4;round++){Yt Ks=Zt Zb i=Hm;i>=0;i--Qw=topo[i];Z8>d=members(desc,u)Zs d.Xe Zf Z8>hs;Zb v:d)hs.Zn Vt);sort(hs.Yl,hs.Qp)Xa Z2=Qo Zj Zx k=0;k<hs Yj;k++)Z2=Yz Z2,hs[k]-Wq(k+1)Ll Z2<Qo){Qo=Z2;Ks=Hi}}Uf Ju=topo[i];Z8>a=members(anc,v)Zs a.Xe Zf Z8>ls;Zb u:a)ls.Zn Kd);sort(ls.rbegin(),ls.rend())Xa Z2=Vw Zj Zx k=0;k<ls Yj;k++)Z2=Xi Z2,ls[k]+Wq(k+1)Ll Z2>Vw){Vw=Z2;Ks=Hi}Vh!Ks)Xf}}Ka edfFrom(Zi V5&placed,Zc Xx,Z8>*out=nullptr){Z8>Lf(N,0);Ye if(!placed[u])Zb U6)Lf[v]++;Zh<Z8>>bucket(N+1);priority_queue<Ht>,Zh<Ht>>,greater<Ht>>>ready;Z4 release=Xw v,Zc k Y7 Vw<=k)ready.push({Vt,v});Vm bucket[Vw].Ky;};Ye if(!placed[u]&&Lf[u]H5)release(u,Xx)Yy k=Xx;k<N;k++){Zb v:bucket[k])ready.push(
{Vt,v});bucket[k].clear(Ll ready.Xe)Yc Z4[h,v]=ready.top();ready.pop(Ll h<k)Yc if(out)out->Ky Yy w:K2[v])if(--Lf[w]H5)release(w,k+1);}Yq}Hn Priority,class OnPick>J9>listSchedule(Priority priority,OnPick onPick){Z8>incoming(N),due(N),Wl;V5 placed(N);Ut){incoming[v]=Vz Yj;++due[Vt];}Yn<Hq Yb Y1=0,cut=k Zj;cut<N;++cut){Y1+=due[cut]Zs Y1>=cut-k+1)Xf}Zc Z2=-1,Xz=k?Wl.Hl:-1;Za Xo=-Z9;Ut Y7 placed[v]||incoming[v]||Vw>k||Vt>cut||Vt<k Us x=priority(Xz,v)Zs x>Xo){Z2=v;Xo=x;}Vh Z2<0)Zd{};Wl.Zn Z2);placed[Z2]=1;--due[hi[Z2]]Yy v:K2[Z2])--incoming[v];onPick(Z2);}Zd Wl;}J9>Kw Zi function<Za(Zc,Zc)>&priority){Zd listSchedule(priority,[]Wq{});}J9>Q4(Qx&desired){Z8>Qk(N)Qj)Qk[desired[k]]=k;Zd Kw Xw,W7-(Za)Qk[v];});}Vj QG_EST=V2;Lm wEdge Y3{Zd sv(Qz-0.002*QG_EST*rv(Qz;}Vj Vu(W7 Ko==0?1e18:(Za)Vx/(Za)Ko;}Yr Dinic{Yr E{Zc to;Za cap;Zc rev;};Zh<Zh<E>>g;Z8>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Ys add(Zc a,Zc b,Za c){g[a].Zn{b,c,Wq g[b]Yj});g[b].Zn{a,0,Wq g[a]Yj-1});}Yt bfs(Zc s,Zc t){fill(lvl.Yl,lvl.Qp,-1);lvl[s]=0;Z8>q{s}Kg<q Yj;i++)for(Z4&e:g[q[i]])if(e.cap>Wk&&lvl[e.to]<0){lvl[e.to]=lvl[q[i]]+1;q.Zn e.to);}Zd lvl[t]>=0;}Za dfs(Zc v,Zc t,Za f Y7 v==t)Zd f;Zb&i=it[v];i<Wq g[v]Yj;i++){E&e=g[v][i]Zs e.cap>Wk&&lvl[e.to]==lvl[v]+1 W4 d=dfs(e.to,t,Yz f,e.cap)Ll d>Wk){e.cap-=d;g[e.to][e.rev].cap+=d;Zd d;}}}Zd 0;}Za K3(Zc s,Zc t W4 f=0;Y8 bfs(s,t)){fill(it.Yl,it.Qp,0);Y8 Za d=dfs(s,t,1e300))f+=d;}Zd f;}V5 sourceSide(Zc s){V5 H4(g Yj,0);Z8>q{s};H4[s]=1 Kg<q Yj;i++)for(Z4&e:g[q[i]])if(e.cap>Wk&&!H4[e.to]){H4[e.to]=1;q.Zn e.to);}Zd H4;}};J9>smithWithin(Zi V5&inSet){Z8>X0(N,0);Ud(inSet[v])Zb u:Vz)if(inSet[u])X0[v]++;priority_queue<pair<Za,Zc>>pq;Ud(inSet[v]&&!X0[v])pq.push({Vu(v),-v});Z8>out;Y8!pq.Xe Ju=-pq.top().Xv;pq.pop();out.Ky Yy w:K2[v])if(inSet[w]&&--X0[w]H5)pq.push({Vu(w),-w});}Zd out;}J9>sidneyOrder(Hj){V5 rem(N,1)Xa K4=N;Z8>out;Y8 K4>0&&Zp<Zz){Z8>avail;Ud(rem[v]){Yt ok=Hi Zb u:Vz)if(rem[u]){ok=Zt Xf}if(ok)avail.Ky Wv zero=-1;Zb v:avail)if(Ko==0){zero=v;Xf}if(zero>=0){out.Zn zero);rem[zero]=0;K4--;Zg}Zc J2=avail[0]Yy v:avail)if(Vu(v)>Vu(J2))J2=v;V5 A(N,0);A[J2]=1;Za K5=Vu(J2),Vi=1;Ud(rem[v])Vi+=Vx+K5*Ko Yy iter=0;iter<40;iter++Yb s=N,t=N+1;Dinic d(N+2)Vk Ww=0;Ud(rem[v]W4 w=Vx-K5*Ko Zs w>0){d.add(s,v,w);Ww+=w;}Y0 w<0)d.add(v,t,-w)Yy u:Vz)if(rem[u])d.add(v,u,1e300);}Za f=d.K3(s,t)Zs Ww-f<=1e-9*Vi)Xf V5 X3=d.sourceSide(s),C(N,0)Vk sp=0,so=0;Zc cnt=0;Ud(rem[v]&&X3[v]){C[v]=1;sp+=Vx;so+=Ko;cnt++;Vh!cnt||so<=0)Xf Za nl=sp/so;if(nl<=K5*(1+Wk))Xf K5=nl;A=C;}Z8>part=smithWithin(A)Yy v:part){out.Ky;rem[v]=0;K4--;}Vh K4>0)Zb v:smithWithin(rem))out.Ky;Zd out;}Yd jointSeeds(Zh<pair<string,Z8>>>&Q5,Va,Hj){Zh<ll>extra(N*N),initial(N);Yp++u)Ut){ll inversion=Xi 0LL,Ko*PIN[u]-O[u]*Vx);extra[u*N+v]=inversion;initial[v]+=inversion;}Vb prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zj Za Zy:prices Y7 Zp>Zz)Xf Z4 loss=initial;Z4 Xo=Xw Xz,W7 wEdge(Xz,v)/QG_EST-Zy*Za(loss[v])/B+0.04*Qi/N;};Z4 picked=Xw u){Ut)loss[v]-=extra[u*N+v];};Z4 Wl=listSchedule(Xo,picked)Zs X2(Wl))Q5.Zn{"joint",Lq(Wl)});}}J9>assignment(Zi Lp>&w,Zc n,Za sign){Vb INF=Z9;Lp>u(n+1,0),v(n+1,0),minv(n+1);Z8>p(n+1,0),way(n+1,0);V5 used(n+1)Yy i=1;i<=n;i++){p[0]=i;Zc j0=0;fill(minv.Yl,minv.Qp,INF);fill(used.Yl,used.Qp,0);do{used[j0]=1;Zc i0=p[j0],j1=0;Za Vn=INF;Vb*Ql=&w[Zr)(i0-1)*n]Yy j=1;j<=n;j++)if(!used[j]W4 W9=sign*Ql[j-1]-u[i0]-v[j]Zs W9<minv[j]){minv[j]=W9;way[j]=j0;Vh minv[j]<Vn){Vn=minv[j];j1=j;}}Xs<=
n;j++)if(used[j]){u[p[j]]+=Vn;v[j]-=Vn;}Vm minv[j]-=Vn;j0=j1;}Y8 p[j0]!=0);do{Zc j1=way[j0];p[j0]=p[j1];j0=j1;}Y8 j0);}Zd p;}J9>cycleCoverPath(Za&Qr Yb n=N+1;Vb FORBID=-1e7;Lp>w(Zr)n*n,FORBID)Ug a++)Zb Hu<N;b++Y7!canBeAdj(Qz Zf w[Zr)a*n+b]=wEdge(Qz;}Z6 v++Y7 Vw==0)w[Zr)N*n+v]=0;if(Vt==Hm)w[Zr)v*n+N]=0;}Z4 p=assignment(w,n,-1);Z8>nxt(n)Yy j=1;j<=n;j++)nxt[p[j]-1]=j-1;Qr Q1 Ui<n;a++)Qr+=w[Zr)a*n+nxt[a]];Z8>cyc(n,-1);Z4 label=[&](){fill(cyc.Yl,cyc.Qp,-1)Xa c Q1 s=0;s<n;s++)if(cyc[s]<0 Yb x=s;Y8 cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;}Zd c;}Xa ncyc=label();Y8 ncyc>1 W4 Z2=-Z9;Zc ba=-1,bb=-1;Zb Ui<n;a++W4 wa=w[Zr)a*n+nxt[a]]Yy b=a+1;b<n;b++)if(cyc[a]!=cyc[b]W4 g=w[Zr)a*n+nxt[b]]+w[Zr)b*n+nxt[a]]-wa-w[Zr)b*n+nxt[b]]Zs g>Z2){Z2=g;ba=a;bb=b;}}}Qm(nxt[ba],nxt[bb]);ncyc=label();}Z8>path;Zb x=nxt[N];x!=N;x=nxt[x])path.Zn x);Zd path;}Yr Zq{Z8>p,Ww;Zh<ll>PO,PP;ll Xb=0,Gi=0,Ei=0;Za G=0,E=0,invQG=V2;Ys syncGE(){G=(Hy;invQG=(Qsum+G>=V2)?(V2/(Qsum+G)):2.0;}Ys W2 Qx&perm){p=perm;Ww.W5,0);PO.W5+1,0);PP.W5+1,0);Qa(0,Hm);Xb=V1;fullGEi(p,Gi,Ei);syncGE();}Ys Qa(Zc a,Zc c){V9=a;k<=c;k++){Ww[Kn]=k;PO[W6=PO[k]+O[Kn];PP[W6=PP[k]+PIN[Kn];}}Za F()Kb logq(G)-(Za)Xb*Xm-0.002*E Wv at(Zc k)Kb(k<0||k>=N)?-1:Kn;}};Yr Uh{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z7 Ys deltaBlock(Yu,Uh&m Xh=Uc;Zc pa=Uy(a-1),x1=Z5[a],xb=Z5[b-1],y1=Z5[b],yc=Z5[c],nc=Uy(c+1);Zk o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Kh+(n2&M)+(n3&M))-Jf o1&M)+(o2&M)+(o3&M))Hz)-Jf o1 Vs+(o2 Vs+(o3 Vs);ll OA=Uw,PA=U1,OB=Yo[c+1]-Yo[b],PB=Yv[c+1]-Yv[b];Km=OB*PA-OA*PB;}Wp precedenceBlock(H3=c-b+1;if(lenA<=lenB){Wr)Zb y:K2[X1]Yb q=Yh[y]Zs q>=b&&q<=c)Yc}}Vm{V9=b;k<=c;k++)Zb x:V7[X1]Yb q=Yh[x]Zs q>=a&&q<b)Yc}}Yq}Wp feasibleBlock(H3=c-b+1;Wr)if(k+lenB>hi[X1])Yc V9=b;k<=c;k++)if(k-lenA<lo[X1])Yc Zd Y2,m);}Z7 Ys applyBlock(Yg Yb*p=Jv+Uu,x=Kc-Uu,y=Uc+1-Kc,t Yk Zs x<y){Qq(t,p,Y9*x)Q0,p+x,Y9*y);Qq(p+y,t,Y9*x);}Vm{Qq(t,p+x,Y9*y)Q0+y,p,Y9*x);Qq(p,t,Y9*y);}s.Qa(Uu,Uc);}Z7 Ys deltaSwap(Yu,Uh&m Hw;Zc J0],a=Uy(p1-1),b=Z5[p1+1],c=Z5[p2-1],d=Uy(p2+1);Zk o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Kh+(n2&M)+(n3&M)+(n4&M))-Jf o1&M)+(o2&M)+(o3&M)+(o4&M))Hz+(n4 Vs)-Jf o1 Vs+(o2 Vs+(o3 Vs+(o4 Vs);ll OM=Yo[p2]-Yo[p1+1],PM=Yv[p2]-Yv[p1+1];Km=(O[y]-O[x])*PM+O[y]*PIN[x]+OM*PIN[x]-O[x]*PIN[y]-OM*PIN[y];}Wp K6(Zi Yg Hw,J0]Yy z:K2[x]Yb q=Yh[z]Zs q>p1&&q<=p2)Yc}Zb z:V7[y]Yb q=Yh[z]Zs q>=p1&&q<p2)Yc}Yq}Wp feasibleSwap(Zi Yg Hw,J0]Zs hi[x]<p2||lo[y]>p1)Yc Zd K6(Ke;}Z7 Ys applySwap(Yg){Qm(Z5[Uu],Z5[Uc]);s.Qa(Uu,Uc);}Z7 Zc pickDist(Va Y7 N<=1)Zd 1;Zw r=Vc;Zk hi32=Kx(r W3,lo32=Kx r;Zc lim=(lo32<3435973837u)?Yz Hm,12):(Hm);Zd 1+Wq(((Zw)hi32*Kx lim)W3;}Ze Zh<Z8>>X8;J9>PREF,J3;Vj res Yk,bid Yk,Xg Yk Yk,Q6,bPrice,gammaX;Vl Wx;Vj tax Yk Yk,toll;Ze ll prof Yk Yk;Vl lowP Yk,highP Yk;Yd slotPrices(){Yf Yb l=0,n=0;ll a Yk;Ud(u!=v Y7 isAnc(Ji||Vt<=Kd)++l;Y0!isAnc(v,u)&&Vw<Qo)a[n++]=Ko*PIN[u]-O[u]*Vx;}sort(a,a+n);ll*p=prof[u];p[l]=0;Yn<n;++k)p[l+W6=p[l+k]+a[k]Xa x=lowP[u]=Xi l,Kd),y=highP[u]=Yz l+n,Qo);ll base=*min_element(p+x,p+y+1)Yy k=x;k<=y;k++)Kn-=base;}Ye Z6 v++Yb l=Xi lowP[u],lowP[v]-1),r=Yz highP[u],highP[v]-1)Zs l>r){tax[Wj=1e5;Zg}Z4 f=Xw k){Zd prof[u][k]+prof[v][W6;};Y8 l<r Yb m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Vm r=m;}tax[Wj=Xm*f(l);}}Yd K7(Za t){Q6=.72;bPrice=.55;gammaX=.48;Wx=4;Yp++u)Ut)Xg[Wj=canBeAdj(Ji?sv(Ji*t-.002*rv(Ji-toll*tax[Wj:-1e9;Zb Jn=0;Jn<Wx;++Jn){U7 W4 Z2=-1e6,
Xv=Z2;Xs<N;++j W4 q=Jn%2?Xg[j][i]-res[j]:Xg[Lx-bid[j]Zs q>Z2)Xv=Z2,Z2=q;Y0 q>Xv)Xv=q;Vh Xv<-10)Xv=Z2<-10?0:Z2;Za&x=Jn%2?bid[i]:res[i];x=.55*x+.45*(bPrice*Xv+(1-bPrice)*Z2);}}}Yd alternatives(Yu){Zb Jn=0;Jn<2;++Jn){U7 W4 Z2=-1e6;Xs<N;++j Y7 Yh[Jn%2?i:j]==1+Yh[Jn%2?j:i]Us q=Jn%2?Xg[j][i]-res[j]:Xg[Lx-bid[j];Z2=Xi q,Z2);Vh Z2<-10 Us&x=Jn%2?bid[i]:res[i];x=(x+Z2)*.5;}}}Yd U3{X8.W5,{})Ug++a H7&Ql=X8[a]Yy Hu<N;++b)if(canBeAdj(Qz)Ql.Zn b)Xa Y1=Yz 24,Zc(Ql Yj));partial_sort(Ql.Yl,Ql.Yl+Y1,Ql.Qp,Xw x,Zc y){Zd Xg[a][x]-Q6*bid[x]>Xg[a][y]-Q6*bid[y];});Ql.U8(Y1);}PREF.assign(Zr)N*24,0);J3.W5,0)Ug++a){J3[a]=Wq X8[a]Yj;copy(X8[a].Yl,X8[a].Qp,PREF.Yl+Zr)a*24);}}Yr LinkHistory{Zc Y4 Yk[16]Xa Y1=0,slot=0;Ys save(Yu){U7)Y4[Uz]][slot]=Uy(i+1);slot=(slot+1)&15;Y1=Yz Y1+1,16);}};Ze LinkHistory Xj;Vl V8 Yk,Up Yk;Vl trust Yk,active Yk,na;Vl rare,activeP;Vj conf,Q7;Yd updateCoalitions(Yu,Va Y7 N<4)Zd;Vj ev Yk,tmp Yk;Ya+1<N;++i Yb a=Uz],b=Uz+1];ev[i]=sv(Qz*Yi V6(Qz Xa freq=0;Xs<Jh;j++)freq+=Xj.Y4[a][j]==b;trust[a]=freq;ev[i]+=conf*(Kj+40*Yi)*freq/16.;tmp[i]=ev[i];}na=0;trust[Z5.Hl]=0;Xs<N;j++)if(trust[j]<rare)active[na++]=j;Zc qidx=((Hm)*58)/100;J4(tmp,tmp+qidx,tmp+(Hm))Vk thr=tmp[qidx]Xa Xx=0;U7 Y7 i+1==N||ev[i]<thr||i-Xx+1>=16||!Zv(16)){V9=Xx;k<=i;++k){V8[X1]=i-k+1;Up[X1]=k-Xx+1;}Xx=i+1;}}}Vl BADA Yk,Wy=0;Vj BESTV Yk;Yd refreshBad(Yu){Ze pair<Za,Zc>Wm Yk;Zc n=0;Yn+1<Hq Yb a=X1,b=Z5[W6 Vk v=sv(Qz*Yi V6(Qz;Wm[n++]={v-Xi v,BESTV[a])-gammaX*bid[b],a};}Wy=Xi 1,Yz n,N/10));J4(Wm,Wm+Wy-1,Wm+n);Ya<Wy;++i)BADA[i]=Wm[i].Xv;}Ka propose(Yu,Va,Uh&m,Z1 Zu=0){Zw r0=Vc;Zk b0=Kx(r0 W3,b1=Kx r0;if(N>=5&&b0<(Zu?3650722201u:2018634629u)Yb x=Wq(((Zw)b1*Kx N)W3,y;{V4 xb=Yh[BADA[((b1 H6)*Kx Wy)H6]],msk=-Wq((Wy!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}V4 px=Z5[x];Zi Zk cs=Yz Zu?Zu:24u,Kx J3[px]);Zw r1=Vc Xa prefDir=0;if(Zu&&Jh>=4&&(r1 W3<1073741824u Ju=Xj.Y4[px][Zv(Jh)H9 y=Vy;}Y0!cs||Kx(r1 W3<687194767u)y=Wq(((Zw)Kx r1*Kx N)W3;Vm{Zk k1=1u+Kx(((Zw)Kx r1*cs)W3 Xa entry=PREF[Zr)px*24+Zv(Wq k1)];y=Yh[entry&0xFFFF];prefDir=entry H6;Vh Kq Zw r2=Vc Xa glim=(Zu||Kx(r2 W3<2576980378u)?Yz 6,N):N;Zc gap=1+Wq(((Zw)Kx r2*Kx glim)W3;Zi Yt lt=x<y;Yt sd=(r2&1ULL)!=0;if(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zs Zu&&((r2>>42)&7ULL)<3ULL Yb clen=sd?V8[Z5[y]]:Up[px];gap=clen Wv a1=sd?x+1:Xi 0,x-gap+1),b1p=sd?y:x+1,c1=sd?Yz Hm,y+gap-1):y-1;Zc b2=sd?Yz x,y+gap):Xi y+1,x-gap+1);X6=0;Uu=lt?a1:y;Kc=lt?b1p:b2;Uc=lt?c1:x;Ws;Yq}if(N>=3&&b1<1073741824u Yb p1=Zv(N),d=1+pickDist(Vd),p2=p1+d;if(p2>=N)Yc X6=1;Uu=p1;Uc=p2;Kc=-1;deltaSwap(Ke;Yq}Zk rl=Kx(Vc W3 Xa Wu=1+(rl>=2362232013u)+(rl>=3435973837u)Zs rl>=3951369912u)Wu=4+Zv(5)Xa d=pickDist(Vd),i=Zv(N);Zi Yt fw=(Vc&1ULL)!=0;X6=0;Uu=fw?i:i-d;Kc=fw?i+Wu:i;Uc=fw?i+Wu+d-1:i+Wu-1;if(Uu<0||Kc<=Uu||Uc<Kc||Uc>=N)Yc Ws;Yq}Wp four(Yu,Va,Uh&m,Zc Yx,Zc bias){Zw r=Vc Xa x=Zv(N),y Zs(r&7)<2&&Wy)x=Yh[BADA[Zv(Wy)]]Xa u=Z5[x]Zs(r&24)&&J3[u])y=Yh[PREF[24*u+Zv(1+Zv(Yz 12,J3[u])))]Vp];Y0(r&32)&&Jh>=4 Ju=K0 Zv(Jh)H9 y=Vy;}Vm y=Zv(N)Zs Kq Zc a=Yz x+1,y),c=Xi x+1,y)Xa p=1+Zv(Yx),q=1+Zv(Yx)Zs(r&192)H5)p=V8[Z5[y]],q=Up[u]Zs((r>>12)&15)<(Z1)bias)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q;}Vm b=a+p,d=c+q;if(a<0||b>=c||d>N)Yc X6=2;Uu=a;Kc=b;Uc=d-1;m.j=c;Z4 cross=Ly Yb x=Uy(i-1),y=Uy(j-1),v=Uy(i),w=Uy(j);Zk l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);Je+=Jf t&Vg+(z&Vg)-Jf l&Vg+(h&Vg);H0+(h Vs);};cross(a,c);cross(b,d);Km=(Yo[d]-Yo[b])*(Yv[c]-Yv[a])-(Yv[d]-Yv[b])*(Yo[c]-Yo[a]);Yq}Wp fourPrec(Zi J1
;Wr)Zb v:K2[X1])if(Vy>=b&&Vy<d)Yc V9=c;k<d;k++)Zb v:V7[X1])if(Vy>=b&&Vy<c)Yc Yq}Wp fourFeas(Zi J1;Wr)if(k+d-b>hi[X1])Yc V9=c;k<d;k++)if(k+a-c<lo[X1])Ln step=d-c-(b-a)Zs step)V9=b;k<c;k++)if(k+step<lo[X1]||k+step>hi[X1])Yc Zd fourPrec(Ke;}Yd fourApply(J1;Zc temp Yk;Z4 p=Jv;copy(p+a,p+b,temp);copy(p+c,p+d,Hv)Q0+a+(d-c),p+b,(c-b)*Y9);copy(temp,Hv,p+d-(b-a));copy(Hv,Hv+(d-c),p+a);s.Qa(a,d-1);}Wp Q8(Zi Yg){Zd X6==2?fourFeas(Ke:X6==0?feasibleBlock(Ke:feasibleSwap(Ke;}Z7 Ys applyMove(Yg Y7 X6==2)fourApply(Ke;Y0 X6==0)applyBlock(Ke;Vm applySwap(Ke;s.W8;}Lm deltaF(Zi Yg,Zc phase,Za Zy=V2 Y7 phase==0)Zd-(Za)Km*Xm;Vb v=dlogqFast(s.G,Yi,(Za)Je*0.001)-Zy*(Za)Km*Xm-(Za)Jg*2e-6;Zd(H8+Km>B&&Km>0)?-Z9:v;}Vj estimateT0(Yu,Va,Zc phase W4 sum=0;Zc cnt Q1 it=0;it<4000&&cnt<600;it++){Hx,phase)Zs d<0&&isfinite(d)){sum+=-d;cnt++;}}Zd cnt?(sum/cnt)/0.9:1e-6;}Ze Zq Kk;Vj Wa=-Z9;Yd Yw(Yu Y7 H8>B)Zd;Za f=s.F(Ll f>Wa){Wa=f;Kk=s;}}Yd budgetPhase(Zl,Va,Hj){Zq cheapest=s;Za T0=estimateT0(s,Vd,0),T=T0,Wb=V2/T,Xx=Zp Zj long it=0;H8>B;it++Y7(it&255)H5 W4 t=Zp Zs t>Zz)Xf Za Ul=(t-Xx)/Xi 1e-9,Zz-Xx);T=T0*pow(1e-4,Ul);Wb=V2/T;}Hx,0)Zs d<0&&Qi>=fastAccept(d*Wb)Lr!Q8(Ke Zf Vq Zs H8<cheapest.Xb)cheapest=s;}s=Lq(cheapest);}Yr Zo{Ze Ua X9=1000000;Yt Qb=Zt Zc Ve=0,Y5 Yk={},D Yk,Wc Yk;alignas(32)X7 LOK[528],HIK[528],Xg[528];Ys adjust(Yu){Yn<Hq Yb&w=Wc[X1];w=Um w+(D[k]?2:-1),4,20);}W2 s);Yn<Hq)Y5[W6=Y5[k]+D[k];Ve=Y5[N];}Vl Xp(Zc v,Zc k){Zd Xi{0,Vw-k,k-Vt});}Ys refresh(Yu,Zc k Ju=X1;LOK[k]=Vw-k;HIK[k]=k-Vt;Xg[k]=Wc[v];D[k]=Xg[k]*Xp(v,k);}Ys W2 Yu){Yn<Hq)Ls,k)Wv Vv(Zi Uh&m)Kb Ve?Y5[Uc+1]-Y5[Uu]:0;}Hn Reject>Yt run(Zc Q9,Zc to,Zc sh,Zc&Xq,Reject&Wd)Zi{Zb j0=Q9;j0<=to;j0+=16 Yb mx=0,sum=0;if(j0+15<=to){Zb j=j0;j<j0+16;j++Yb w=Xi 0,Xi LOK[j]-sh,HIK[j]+sh));mx=Xi mx,w);sum+=w*Xg[j];}}Vm{Zb j=j0;j<=to;j++Yb w=Xi 0,Xi LOK[j]-sh,HIK[j]+sh));mx=Xi mx,w);sum+=w*Xg[j];}Vh mx>8)Yc Xq+=sum;if(Wd(Xq))Yc}Yq}Hn Reject>Zc Vn(Zi Yg,Zc old,Reject Wd)Zi{if(Qb)Zd 0;V4 a=Uu,b=Kc,c=Uc;if(X6==2 Yb j=m.j,d=c+1,z=-old Zs!run(a,b-1,d-b,z,Wd)||!run(j,c,a-j,z,Wd)||!run(b,j-1,d-j-b+a,z,Wd))Zd X9;Zd z;Vh X6 Yb Ub[c],u=Xp(x,c),v=Xp(y,a)Zs Xi Ji>8)Zd X9;Zd Xg[a]*u+Xg[c]*v-D[a]-D[c]Wv Xq=-old;if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)Zd X9 Zs!run(a,b-1,c-b+1,Xq,Wd)||!run(b,c,a-b,Xq,Wd))Zd X9;Zd Xq;}Ys update(Zi Yg,Zc Xq Y7 Qb)Zd;V4 was=Ve;Ve+=Xq;V4 a=Uu,c=Uc;if(X6==1){Ls,a);Ls,c);}Vm V9=a;k<=c;++k)Ls,k)Zs Ve){V9=was?a:0;k<=(was?c:Hm);++k)Y5[W6=Y5[k]+D[k]Zs was&&Xq)V9=c+2;k<=N;k++)Y5[k]+=Xq;}}};Vj rent;Ze Vb blend=0.253,alive=1.29,valuePrice=1.16;Ze Vb drop=2.4;Yd rerank(Yu,Zc u Yb i=Kp,Y1=0;Za r=1./(Ux)Vk Wm[24],Vi=0.002+100.0*Yi;Zc*Ql=PREF.data()+24*u;Zb v:X8[u]Yb j=Vy,p=Uy(j-1)Vk join=sv(Ji*Yi V6(Ji,lost=sv(p,v)*Yi V6(p,v)Xa dv=Xc(v,i+(i<j)),du=Xc(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yo[j]-Yo[i+1],pm=Yv[j]-Yv[i+1];dCv=Ko*pm-Vx*om;dCu=om*PIN[u]-pm*O[u];}Vm{ll om1=Yo[i+1]-Yo[j+1],pm1=Yv[i+1]-Yv[j+1],om2=Yo[i]-Yo[j],pm2=Yv[i]-Yv[j];dCv=om1*Vx-pm1*Ko;dCu=O[u]*pm2-PIN[u]*om2;}Za penV=Vi*Yz 0.5,0.06*dv)+Um 0.65*Za(dCv)*Xm,-0.5*Vi,2.0*Vi)Vk penU=Vi*Yz 0.5,0.06*du)+Um 0.65*Za(dCu)*Xm,-0.5*Vi,2.0*Vi)Xa entry=((penV<=penU?2:1)<<16)|v;Za forgone=p<0?0:lost-res[p]Vk Xo=join-rent*tax[Wj-gammaX*forgone-(1-gammaX)*bid[v]*Q6-Yz penV,penU)-Vi*(0.25*abs(i-j)/N)Zs p>=0)Xo-=Q7*Vi*(trust[p]/16.0)Zs v==X8[u].Xy())Xo+=.35*Vi;Za z=join*r,reg=z-(bid[v]+res[u])*r,di=abs(i+1-j),fee=r*tax[Wj Vk pu=dCu*(r*Xm),pv=dCv*(r*Xm)Vk Lg=Um Yz pu+.1*du,pv+.1*dv),-1.
,3.)Vk win=.29*Yz 8.,.2*Yz du,dv))-.74*Yz 1.,.2*du)-.54*Yz 1.,.2*dv)Vk Lh=1.9*z+3.02*reg-1.16*Xi 0.,reg)-1.18*forgone*r-1.37*Yz 1.,fee);Lh+=win-.4*Yz 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X8[u].Xy());Lh-=alive*(p>=0?trust[p]/16.:0.);Lh-=valuePrice*(.39*Um pu,-1.,3.)+.25*Um pv,-1.,3.)-.24*Um Yz pu,pv),-1.,2.)+.71*Lg+.51*Um Lg,0.,2.));Xo=(1.-blend)*Xo*(r*4.9)+blend*Lh-drop*(i+1==j)Xa k=Y1++;Y8 k&&Wm[k-1]<Xo){Wm[k]=Wm[k-1];Ql[k]=Ql[k-1];--k;}Wm[k]=Xo;Ql[k]=entry;}}Vj initialExtraPrice(Yu W4 sum=0.0;Ut)sum+=abs(Za(Ko)*Yv[N]-Za(Vx)*Yo[N])*Xm;Zd Um 0.003*N/(sum+0.1),0.45,4.0);}Vl tableQ Yk[32],slotsQ[25][32];Ze Zk Zm Yk Yk;Yd fillQ(Zc u,Z1 sh Yb cs=Yz sh,(Z1)J3[u]);Ya<32;++i Yb h=slotsQ[cs][i];Lv[i]=cs?PREF[u*24+h]:u;}}Yd initQ(Z1 sh){Ya<=N;i++)Zm[i][N]=Zm[N][i]=0;V9=1;k<=24;++k W4 prob=0,g=0;Zc j Q1 i=1;i<=k;++i)g+=V2/i;Ya<k;++i){prob+=g/k;g-=V2/(i+1);Y8 j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Yp++u){fillQ(u,sh);Ut)Zm[Wj=(sr(Ji&Vg+((sr(Ji Vs<<19);}}Vl oldP=2,GAP=6,coalP=3;Wp quick(Yu,Va,Uh&m){Zw r=Vc Xa u=Jf Zw(Zk(r))*N)W3 Zs Zc(r>>Ki(r H6 Vp)*na)H6];Y0(r&3)H5&&Wy)u=BADA[((r H6 Vp)*Wy)H6]Xa x=Kp,e=Lv[(r>>35)&31]Xa v=e Vp;if(Jf r>>47)&7)<oldP&&Jh>=4){v=K0((r>>56)*Jh)>>8 H9 e=v Wv y=Vy Zs Kq Yt X0=x<y;Yt X3=((e H6)&&((r>>40)&3))?Yt(e Vs:Yt(r>>42&1)Xa gap=1+Jf(r>>50 Vp)*GAP)>>14)Zs Jf r>>43)&7)<coalP)gap=X3?V8[v]:Up[u];{if(X3?(x+Zc(X0)<Vw-8||x+Zc(X0)>Vt+8):(y-Zc(X0)<Kd-8||y-Zc(X0)>Qo+8))Yc}Zc z=X3?y+gap:x+1-gap;Zc a=Uu=X0?Yz x+1,Xi 0,z)):y;Zc b=Kc=X0?(X3?y:x+1):Yz x,Xi y+1,z))Xa c=X0?Xi y,Yz N,z)):x+1;Uc=c-1;Zc i=a?Z5[a-1]:N,j=Z5[b-1],k=Z5[c-1],A=Z5[a],D=Z5[b],C=c==N?N:Z5[c];Zk g=Zm[i][D]+Zm[j][C]+Zm[k][A],h=Zm[i][A]+Zm[j][D]+Zm[k][C];Je=Zc(g&Xl-Zc(h&Xl;Jg=Zc(g Jl-Zc(h Jl;Km=(Yo[c]-Yo[b])*(U1)-(Yv[c]-Yv[b])*(Uw);Yq}Vl crossed Yk[6],xc Yk,scan;Vj term,Jo;Ze X7 Li Yk Yk;Z7 Zc crossVal(Yu,Zc a,Zc c Qw=Z5[a-1],v=Z5[c-1],Ub[c];Zd Li[u][y]+Li[v][x]-Li[u][x]-Li[v][y];}Yd pairCuts(Yu,Zc u Yb a=Kp+1,n=0,k[6]Zs a<N)Zb z=0;z<J3[u];z++Yb b=Yh[PREF[24*u+z]Vp]Xa d=abs(b-a)Zs!b||d<2 X5 v=Z5[b-1],Ub[b]Xa A=Xc(x,b)+Xc(y,a)Xa B=Xc(u,b-1)+Xc(v,a-1)Xa g=crossVal(s,Qz-Zc(term*28000*(Za(d)/N+.16*Yz 9,Yz A,B)))Ll n>=6&&g<=k[5]X5 t=Yz n,5);Y8 t&&k[t-1]<g)k[t]=k[t-1],Hr[t]=Hr[t-1],--t;k[t]=g;Hr[t]=y;n=Yz 6,n+1);}xc[u]=n;}Wp braid(La,Zc Yx,Zc bias Qw=U4(N),x=Kp+1 Zs!xc[u]||x>=N)Ln y=Yh[Hr[U4(1+U4(xc[u]))]]Zs x>y)Qm(x,y)Zs!x||x+1>=y)Ln a=0,b=0,c=0,d=0;Za Z2=-1e99;Xs<scan;j++){Zw w=Kf Xa i=1+Jf(w W3*Yx)W3 Xa k=(w&15)<(Z1)bias?i:1+Jf(w>>8 Vp)*Yx)H6)Xa A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zs!A||A<0||B>=C||D>=N X5 f=w&16?crossVal(s,A,C):crossVal(s,B,D);ll Xb=(Yo[D]-Yo[B])*(Yv[C]-Yv[A])-(Yv[D]-Yv[B])*(Yo[C]-Yo[A])Vk q=f-Xb*Jo;if(q>Z2)Z2=q,a=A,b=B,c=C,d=D,Km=Xb;Vh!a)Yc X6=2;Uu=a;Kc=b;Uc=d-1;m.j=c;Z4 add=Ly Yb x=Uz-1],y=Z5[j-1],v=Uz],w=Z5[j];Zk l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);Je+=Jf t&Vg+(z&Vg)-Jf l&Vg+(h&Vg);H0+(h Vs);};add(a,c);add(b,d);Yq}Vj coins[4096];Vl multiK,nShift;Wp fan(La,Za Wb,Za Zy,Za slack,Za&Wn){Zw a=Kf,b=Kf Xa u=Jf Zw(Zk(a))*N)W3 Zs Zc(a>>Ki(a H6 Vp)*na)H6];Y0!(a&3)&&Wy)u=BADA[((a H6 Vp)*Wy)H6]Xa i=Kp+1,e=Lv[a>>35&31],v=e Vp;if(Zc(a>>46&7)<oldP&&Jh>=4){v=K0(a>>56)*Jh>>8 H9 e=v Wv j=Vy Zs i==j||i-1==j)Yc Yt X3=e H6&&(a>>40&3)?Yt(e Vs:Yt(a>>42&1)Zs X3?Xc(v,i-(i>j))>8:Xc(u,j-(i<=j))>8)Ln x=i==N?N:Uz],y=!j?N:Z5[j-1];ll q=Yo[j]-Yo[i],p=Yv[j]-Yv[i]Vk P=Xm*Zy*p,Q=Xm*Zy*q;Zc gap=Zc(a>>43&7)<coalP?(X3?V8[v]:Up[u]):1+Jf(a>>50)*nShift)>>14)Xa mn=i<j?(X3?j+1:0):
j+1,mx=i<j?(X3?N:i-1):i-1;if(mn>mx)Ln k=X3?Yz mx,j+gap):Xi mn,i-gap);Zk l=Zm[Wj,h=Zm[u][x]+Zm[y][v];Vb Vi=Yi*Kj;Za th=1/Wb,Z2=0;Zc kept=-1;Zb t=0;t<multiK;t++Yb w=k+(X3?t:-t)Zs w>mx||w<mn)w=X3?mn+t-1:mx-t+1;if(w<mn||w>mx)Xf Zc o=w?Z5[w-1]:N,d=w<N?Z5[w]:N;Zk ge=l+Zm[y][d]+Zm[o][x],old=h+Zm[o][d]Xa dg=Zc(ge&Xl-Zc(old&Xl,dr=Zc(ge Jl-Zc(old Jl Vk Jp=coins[b&4095]*th;Za z=slack+dg*Vi-dr*2e-6-(Yo[w]-Yo Lw*P+(Yv[w]-Yv Lw*Q+Jp;if(z>Z2){Z2=z;Wn=Jp;kept=w;Je=dg;Jg=dr;Xf}b>>=12;Vh kept<0)Yc k=kept;Uu=Yz{i,j,k});Uc=Xi{i,j,k})-1;Kc=i+j+k-Uu-Uc-1;Km=(Yo[k]-Yo Lw*p-(Yv[k]-Yv Lw*q;Yq}Vl maxBlock,extendC;Ka lift(Yg,Zo&w,Za Jp,Uv,RNG&r Xh=Uc+1;Yt Xd=b-a<c-b;if(Yz b-a,c-b)>4||c-a<3)Yc Zw keep[8]={};Z4&Ql=Xd?DESC_BS:ANC_BS;Z4 add=Xw v H7*p=&Ql[Le*v]Yy z=0;z<Le;z++)keep[z]|=p[z];}Xa l=Xd?b:a,h=Xd?c:b;V9=Xd?a:b;k<(Xd?b:c);k++)add(X1)Xa p Yk,t Yk,n=0,f=0;Yt spread=extendC&&U4(16)<extendC;Zc Qn=-1;Zb d=0;d<h-l;d++Yb k=Xd?l+d:h-d-1,x=X1;Yt force=keep[x>>6]>>(x&63)&1 Zs!force&&spread&&k==Qn){force=Hi add(x);Vh force Y7 n>=maxBlock)Yc t[n++]=x;if(spread&&((Xd?V8[x]:Up[x])>1))Qn=k+(Xd?1:-1);}Vm p[a+f++]=x;Vh!n||!f)Yc if(Xd){copy(Lt+a,Lt+b,p+a+f);copy(t,t+n,p+c-n);}Vm{reverse(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);copy(Lt+b,Lt+c,p+a+n)Wv dg=0,de=0,Vn=-w.Vv(m),u=Uy(a-1),v=u;ll po=Yo[a],dc Q1 i=a;i<=c;i++Yb x=i==c?Uy(c):p[i],y=Uy(i);Zk j=sr(u,x),k=sr(v,y);dg+=Zc(j&Vg-Zc(k&Vg;de+=Zc(j Vs-Zc(k Vs;u=x;v=y;if(i==c)Xf Zc d=Xc(x,i)Zs d>8)Yc Vn+=d*w.Wc[x];dc+=(po-Yo[Yh[x]])*PIN[x];po+=O[x];Vh H8+dc>B||dg*Kj*Yi-de*2e-6-Zy*dc*Xm+Jp<=Z0*Vn)Yc copy(p+a,p+c,Lt+a);s.Qa(a,c-1);H8+=dc;s.Gi+=dg;s.Ei+=de;s.syncGE();w.update(s,m,Vn);Yq}Vj shock[65536],therm,baseNoise;Vl lenG,keepG;Ka heatBath(La,Za Wb,Uv,Za&Wn Yb a=(Wy&&U4(4)H5)?(Yh[BADA[U4(Wy)]]+1)%N:U4(N)Xa Wu=Yz N-a,U4(16)<keepG?V8[Z5[a]]:1+U4(lenG))Xa b=a+Wu,Ub[b-1],lo0=0,hi0=N-Wu;Zb i=a;i<b;i++Qw=Uz];lo0=Xi lo0,Kd-i+a);hi0=Yz hi0,Qo-i+a)Yy v:V7[u])if(Vy<a)lo0=Xi lo0,Vy+1)Yy U6)if(Vy>=b)hi0=Yz hi0,Vy-Wu);Vh lo0>hi0)Ln l=Uy(a-1),h=Uy(b);Z4 Xo=Ly){Zk z=sr(i,j);Zd Zc(z&Vg*Yi*Kj-Zc(z Vs*2.e-6;}Vk Q6=Zy*Xm*(U1),beta0=Zy*Xm*(Uw)Vk c0=Xo(l,x)+Xo(y,h)-Xo(l,h)-Q6*Yo[a]+beta0*Yv[a];Z1 Vr=Kf Vp;Za T=therm/Wb,ss=0;Zc Ww=-1;Za Z2=c0+T*baseNoise*shock[Kf Vp]-Yz 2.e-3,Z0*8)Yy k=lo0;k<=hi0+Wu;k++Y7(k>=a&&k<=b)||(k<a?k:k-Wu)<lo0||(k<a?k:k-Wu)>hi0 X5 i=Uy(k-1),j=Uy(k)Vk z=Xo(i,x)+Xo(y,j)-Xo(i,j)-Q6*Yo[k]+beta0*Yv[k]Vk nx=shock[(Vr+k)Vp]*T;if(z+nx>Z2)Z2=z+nx,Ww=k,ss=nx;Vh Ww<0)Yc Uu=Yz a,Ww);Uc=Xi b,Ww)-1;Kc=Ww<a?a:b;Ws;Wn=Xi 0.,ss);Yq}Vl invK,invQ Yk[12],nr Yk;Yd U0{Z6 v++Yb n=0;Za Qk[12];Ye{if(Xg[Wj<-1e6 Us x=Xg[Wj-Q6*res[u]Xa t=Yz 11,n)Zs n==12&&x<=Qk[11]Zf Y8 t&&x>Qk[t-1])Qk[t]=Qk[t-1],invQ[v][t]=invQ[v][t-1],t--;Qk[t]=x;invQ[v][t]=u;n=Yz 12,n+1);}nr[v]=n;}}Vl layers;Vj origin,Lj,recovery;Vj weightR,limitR,pruneR,scal;Ze array<ll,3>oldKey[24];Vl Qc;Vl tick,timeoutR;Vj caution;Vl dead Yk Yk;Vl nextK,stepK;Z7 Ys turn(Kz,Zi Uh&m,Zc Xq Y7 w.Qb){Vq;Zd Wv*p=Jv+Uu,x=Kc-Uu,y=Uc+1-Kc,t Yk Zs x<y){Qq(t,p,Y9*x)Q0,p+x,Y9*y);Qq(p+y,t,Y9*x);}Vm{Qq(t,p+x,Y9*y)Q0+y,p,Y9*x);Qq(p,t,Y9*y)Wv was=w.Ve;w.Ve+=Xq;Zc Xx=was?w.Y5[Uu]:0;ll o=Yo[Uu],r=Yv[Uu]Yy k=Uu;k<=Uc;k++Ju=X1;Z4&z=data0[v];Vy=k;Yo[W6=o+=z.o;Yv[W6=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Xg[k]=w.Wc[v];w.D[k]=b*Xi 0,Xi l,h));w.Y5[W6=Xx+=w.D[k];Vh w.Ve Y7!was)fill(w.Y5+1,w.Y5+Uu+1,0)Zs!was)fill(w.Y5+Uc+2,w.Y5+N+1,Xx);Y0 Xq)V9=Uc+2;k<=N;k++)w.Y5[k]+=Xq;}s.W8;}Ka retried;Ka Lk(Kz
,Zi Uh&m,Za room,Uv,Zc Wx Y7 Wx==Qc)retried=Zt Zc old=w.Vv(m);oldKey[Wx]={H8,s.Gi,s.Ei};Z4 no=[]Wq{Yc}Xa v=w.Vn(s,m,old,no)Zs v==w.X9)Yc turn(s,w,m,v);room-=v*Z0;Zc cuts[3]={Uu,Uu+Uc+1-Kc,Uc+1}Xa g=-1;Za low=1e5;V9:cuts)if(k&&k<N Yb x=Z5[k-1],y=X1 Lb Vk z=(e&Xl*Kj*Yi-.002*((e Jl*Kj)-res[x]-bid[y]Zs z<low)g=k,low=z;Vh g>0 Qw=Z5[g-1],v=Z5[g]Xa limit=Yz J3[u],stepK)Xa n=Yz invK,nr[v])Vk Z2=Wx?-Lj:0.,remain=0;Za bound=Wx?-Lj-limitR*scal:0.;Za ceiling=Wx?pruneR*scal:0.;Uh more,backup;Zc arg1=N,arg2=N;Zi Yt branch=Wx&&!retried;Za Xv=Z2,K8=0.;Zc Jq=limit+n;Zc trials=Jq?nextK:0;Zc z0=0,Wu=1;Zc a0=Z5[g-1],b0=Z5[g];Zk old=Zm[a0][b0]Yy t=0;t<trials;t+=2 Yb z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;Zc i=g,j=g;if(z<limit)j=Yh[PREF[u*24+z]Vp];Vm i=Yh[invQ[v][z-limit]]+1;Zc gap=Wu Zs++z0==Jq)z0=0,++Wu;if(i==j||i==j+1 X5 a=Yz i,j),b=Xi i,j)Xa xi=i==g?a0:Uz-1],yi=i==g?b0:i==N?N:Uz],xj=j==g?a0:j?Z5[j-1]:N,yj=j==g?b0:Z5[j];Zk one=Zm[xi][yj],two=old+(i==g?Zm[xj][yj]:Zm[xi][yi]);ll po=Yo[i],pp=Yv[i],O2=Yo[j]-po,P2=Yv[j]-pp;Zc k0=i>j?Xi a+1,b-gap):Xi 0,a-gap),k1=i>j?Yz b-1,a+gap):Yz N,b+gap)Yy X3=0;X3<2;X3++Yb k=X3?k1:k0;if(k==a||k==b Zf Uh h;Zc L=h.a=Yz a,k),D=Xi b,k),C=h.b=a+b+k-L-D;h.c=D-1;if(L==Uu&&D-1==Uc&&C==cuts[1]Lr!w.Qb&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8)X5 xk=k?Z5[k-1]:N,yk=k<N?X1:N;Zk A=one+Zm[xj][yk]+Zm[xk][yi],Z=two+Zm[xk][yk];h.dGi=Zc(A&Xl-Zc(Z&Xl;h.dEi=Zc(A Jl-Zc(Z Jl;h.dC=(Yo[k]-po)*P2-(Yv[k]-pp)*O2;Za rem=room+h.dGi*Kj*Yi-Kt*h.dEi-h.dC*Zy*Xm;Zc d=w.Vv(h)Zs rem+Z0*d<=bound X5 p=w.Vn(s,h,d,Xw z){Zd rem<=Z0*z+bound;}Ll p==w.X9||rem<=Z0*p+bound Us Qs=room+deltaF(s,h,1,Zy)Vk K9=Qs-Z0*p;if(K9<=bound Zf array<ll,3>Wm{H8+h.dC,s.Gi+h.dGi,s.Ei+h.dEi}Xa ix=Wx;Y8 ix<=Qc&&oldKey[ix]!=Wm)ix++Zs ix<=Qc Lr K9>0 Y7!Y2,h)Zf turn(s,w,h,p);Yq}{Z4 weak=Xw x,Zc y Y7 x==N||y==N)Zd 0.;Za q=res[x]+bid[y]Lb;Zd q-(e&Xl*Kj*Yi+.002*((e Jl*Kj);}Vk opt=Xi{weak(xi,yj),weak(xj,yk),weak(xk,yi)});K9+=Yz ceiling,weightR*opt)Zs K9<=H2 X5 x=Z5[L],y=Z5[D-1]Zs tick-dead[x][y]<timeoutR)K9-=caution*scal;if(K9<=H2||!Y2,h)Lr K9>Z2 Y7 branch)backup=more,Xv=Z2,K8=remain;Z2=K9;more=h;remain=Qs;arg1=x;arg2=y;}Y0 h.a!=more.a||h.b!=more.b||h.c!=more.c){backup=h;Xv=K9;K8=Qs;}bound=Xi bound,H2-ceiling);}}Vh more.b Y7 Lk(s,w,more,remain,Lu,Wx-1))Yq dead[arg1][arg2]=tick;if(backup.b&&!retried){retried=Hi if(Lk(s,w,backup,K8,Lu,Wx-1))Yq}}}Uh inv;inv.a=Uu;inv.c=Uc;inv.b=cuts[1];inv.dC=-Km;inv.dGi=-Je;inv.dEi=-Jg;turn(s,w,inv,-v);Yc}Yr Survival{Zc H4=0,n Yk,Xz Yk;Ys update(Yu){++H4 Qj Qw=X1,v=Uy(k+1)Zs n[u]&&Xz[u]==v)n[u]++;Vm n[u]=1,Xz[u]=v;}}Za strength Y3 Kb n[a]&&Xz[a]==b?Yz 1.,Za(n[a])/Xi H4,1)):0.;}}We;Yr Trellis{using U64=Zw;Ze Ua M=3841,H=8192,K=12288,J=4096;Yr Arc{J5 v,Qn;};Yr Front{Zc tail,Y4;Za score;};Yr Set{U64 Wm;Zc head;ll Wf;U64 sig;};Yr Map{Set Wz[M+1]Xa Y1=0;Zc Ql[H]={};X7 W0[4][J],Y4[4][M+1];Ys W2){Y1=0;memset(Ql,0,sizeof(Ql));memset(W0,0,sizeof W0)Wv slot(U64 x){Z1 g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Y8 Ql[g]&&Wz[Ql[g]].Wm!=x)g=(g+1)&(H-1);Zd g Wv add(U64 x,U64 sig=0 Yb&i=Ql[slot(x)]Zs!i){i=++Y1;Wz[i]={x,-1,0,sig}Yy Hu<4;b++H7&w=W0[b][(sig>>(b*12))&(J-1)];Y4[b][i]=w;w=i;}}Zd i;}}tables[2];Front line[2][K];Arc choice Yk[K];X7 p[M]Yk;U64 Wm[512],U9[M],tag Yk,Ha[M]Xa n=0;Zc W1=3840;Za Xx=0.283,Y4=Xx;Trellis(){RNG r(93979)Yy z=0;z<512;z++){Wm[z]=(Kf&~511ull)|z;if(z<505)tag[z]=Kf&~(U64(J-1)<<((z&3)*12));}}Ys save(Yu,Za Ul Y7 Ul<Y4||n>=W1||n>=M-1)Zd;copy_n(Jv,N,p[n++]);Y4+=(.985-Xx)/W1;}Ys solve
(Zl,Za stop,Zc Wg=0,Za Zy=1.){copy_n(Jv,N,p[n])Xa r=n+1-Wg;Wh(U9,r,0);Wh(Ha,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->W2);x->Wz[x->add(0)].head=0;u[0]={N,-1,0}Vk V3=Yi*Kj;Za Z2=Wk;Zc end=-1,idx=-1;Za Wn=0;Z4 w=[&]Y3{Zk h=Zm[a][b];Zd(h&Xl*V3-(h Jl*Kt;}Xa by[M]Qj Y7!(k&3)&&Zp>stop)Xf y->W2)Yy j=0;j<r;j++Ju=p[j+Wg][k];U9[j]^=Wm[v];Ha[j]^=tag[v];by[j]=y->add(U9[j],Ha[j])Wv q=0;Zc ref=X1,Q7=k?Z5[k-1]:N;Wn+=w(Q7,ref)-Yo[k]*PIN[ref]*Xm*Zy;Zb h=1;h<=x->Y1;h++){Set&Q9=x->Wz[h]Zs Q9.head<0 Zf Zb Hu<4;b++)Zb t=y->W0[b][(Q9.sig>>(12*b))&(J-1)];t;t=y->Y4[b][t]){U64 Xq=Q9.Wm^y->Wz[t].Wm;Zc z=Xq&511 Zs(z&3)!=b||z>=N||Xq!=Wm[z]||lo[z]>k||hi[z]<k Us Qs=-1e30;Zc arg Q1 i=Q9.head;i>=0;i=u[i].Y4 W4 f=u[i].score+w(u[i].tail,z)Zs f>Qs)Qs=f,arg=i;}Qs-=Q9.Wf*PIN[z]*Xm*Zy;Set&to=y->Wz[t];to.Wf=Q9.Wf+O[z]Zs q>=K Zf choice[k][q]={(J5)z,(J5)arg};v[q]={z,to.head,Qs};to.head=q;if(t==by[r-1]Yb Xz=k+1<N?Z5[W6:N;Za f=Qs-Wn+w(z,Xz)-w(ref,Xz)Zs f>Z2)Z2=f,end=k,idx=q;}++q;}Vh!q)Xf Qm(Ji;Qm(x,y);Vh end<0)Zd;Z4 ans=Z5;V9=end;k>=0;k--H7 a=choice[k][idx];idx=a.Qn;ans[k]=a.v;Vh X2(ans)&&scoreF(ans)>s.F()+Wk Y7 fullCost(ans)<=B)s.W2 ans),Ym Y0 Zy<2.5&&Zp<stop)solve(s,stop,Wg,Zy==1.?1.5:2.5);}}};Ze Trellis net;Yr Flow{Zw known Yk[8]={};X7 Qn Yk={},Lg Yk={}Xa periods=0;Za turn=1.,nov=1.,response=1.,switched=-1.;Ys observe(Yu,Za X4 Yb dif=0,add=0,dist=0 Qj Qw=X1,v=k==Hm?N:Z5[W6;Zw&Ql=known[u][v/64],h=Qg(v&63);dif+=v!=Qn[u];add+=!(Ql&h);Ql|=h;dist+=Yz 12,abs(Lg[u]-k));Lg[u]=k;Qn[u]=v;Vh++periods==1)Zd;Za z=dif+.03*N;turn+=.2*(Za(dif)/N-turn);nov+=.2*(add/z-nov)Vk movement=Um dist/(9.*z)-(1.23-.46*X4),-.55,.55);response=exp(0.5625*movement)Vk detect=nov;if(switched<0&&X4<origin&&X4>=.18&&detect<0.07){switched=X4;origin=X4;}}}K3;Yr Pivot{Zc mode=1,extent=12,outer=5;Zc every=2048,bias=5;Za heat=.35,Xx=.28;Yr Option{ll Xb;Za Wm;Zc cut,K9,risk,Xq;};Yr List{Option a[16]Xa n,edge;Ys put(Option q Yb j=n++;Y8 j&&a[j-1].Wm<q.Wm)a[j]=a[j-1],--j;a[j]=q;}};Yr Pick{Uh m;Zc mid=0,Xq=0;Za Xo=0,Wm=0;};Vj jitter(Za amp,Z1 seed,Zc u,W7 amp*shock[((seed^Z1(u*509+v))*0x9e3779b9u)H6];}Yt choose(Yu,Zi Zo&w,Zc h,Uv,Za Jp,Za scatter,Z1 seed,Pick&ans){List X0[41],Xd[41]Xa sizes[2]={};Vb V3=Yi*Kj;Zi Yt clean=Qsum+s.G>=1.;V4 f=Z5[h-1],t=Z5[h];Z1 base=Zm[f][t]Yy X3=0;X3<2;X3++Yb n=X3?N-h:h;Z4 groups=X3?Xd:X0;Zb Ja=0;Ja<=Yz n-1,extent);Ja++Yb i=X3?h+Ja:h-Ja;Zc u=X3?Uz]:Uz-1]Zs Xc(u,h-1+X3)>8||(!Ja&&mode==2)Zf Z4&q=groups[sizes[X3]];q.n=0;q.edge=u Zs!Ja)q.put({0,0,h,0,0,0});Vm Zb Wu=1;Wu<=Yz n-Ja,outer);Wu++Yb c=X3?i+Wu:i-Wu;Uh m;Uu=X3?h:c;Kc=i;Uc=(X3?c:h)-1 Zs!Y2,m))Xf Zc Xq=w.Vn(s,m,w.Vv(m),[]Wq{Yc}Ll Xq==w.X9 X5 p=c?Z5[c-1]:N,d=c<N?Z5[c]:N;Z1 old=Zm[p][d]+Zm[Uz-1]][Uz]];Z1 Lh=X3?Zm[p][t]+Zm[Uz-1]][d]:Zm[p][Uz]]+Zm[f][d]Xa g=Zc(Lh&Xl-Zc(old&Xl,r=Zc(Lh Jl-Zc(old Jl;ll money=(Yo[Uc+1]-Yo Lw*(Yv[i]-Yv[Uu])-(Yv[Uc+1]-Yv Lw*(Yo[i]-Yo[Uu]);q.put({money,g*V3-r*Kt-money*Zy*Xm-Xq*Z0,c,g,r,Xq});Vh q.n)++sizes[X3];}}Zb Ui<sizes[0];a++)Zb Hu<sizes[1];b++H7&x=X0[a];Z4&y=Xd[b]Xa u=x.edge,v=y.edge Zs(u==f&&v==t)||(mode==3&&u!=f&&v!=t)Zf Z1 e=Zm[Wj Xa g=Zc(e&Xl-Zc(base&Xl,r=Zc(e Jl-Zc(base Jl Vk center=g*V3-r*Kt+Jp;Za noise=jitter(scatter,seed,Ji Vk Q2-1.e-12;Ya<x.n;i++H7&l=x.a[i]Zs clean&&l.Wm+y.a[0].Wm<cutoff)Xf Xs<y.n;j++H7&z=y.a[j]Zs clean&&l.Wm+z.Wm<cutoff)Xf Uh m;Uu=l.cut;Uc=z.cut-1;Kc=Kp+1;m.j=Vy;Je=g+l.K9+z.K9;Jg=r+l.risk+z.risk;Km=l.Xb+z.Xb;Zc Xq=l.Xq+z.Xq;Za d=Uj,1,Zy)-Z0*Xq;if(d+Jp<=0 Us Ve=d+Jp+noise
;if(Ve>ans.Wm)ans={m,h,Xq,d,Ve},Q2-1.e-12;}}}Zd ans.mid!=0;}Yd apply(Kz,Zi Pick&ans H7&m=ans.m;Zc h=ans.mid;Z4 b=Lt Zs Kc<h)rotate(b+Uu,b+Kc,b+h)Zs m.j>h)rotate(b+h,b+m.j,b+Uc+1);s.Qa(Uu,Uc);s.W8;w.update(s,m,ans.Xq);}Yt drive(Kz,RNG&r,Za Wb,Uv Yb h=1+U4(Hm)Zs Wy&&U4(8)<bias)h=Yz Hm,Yh[BADA[U4(Wy)]]+1);Pick a;Z1 seed=Kf Zs!choose(s,w,h,Lu,coins[seed&4095]/Wb,heat/Wb,seed,a))Yc apply(s,w,a)Zs!w.Ve)Ym Yq}};Yd refreshValues(Yu){Zb Ui<N;++a){BESTV[a]=-1e9;Zb c:X8[a])BESTV[a]=Xi BESTV[a],sv(a,c)*Yi V6(a,c)-gammaX*bid[c]);}}Yd mirror(Kz,Z1 Zu){mirrored=!mirrored;Qm(O,PIN);Qm(V7,K2);Qm(ANC_BS,DESC_BS);reverse(topo.Yl,topo.Qp);Uf Yb l=lo[i];lo[i]=Hm-hi[i];hi[i]=Hm-l;data0[i]={Zc(O Lw,Lz};Qm(res[i],bid Lw;xc[i]=0;Xs<i;j++){Qm(SR[i*N+j],SR[j*N+i]);Qm(Li[Lx,Li[j]Lw;Qm(tax[Lx,tax[j]Lw;Qm(Xg[Lx,Xg[j]Lw;Qm(dead[Lx,dead[j]Lw;}}Zb t=0;t<Jh;t++Yb a Yk;Wh(a,N,-1);Yf Ju=K0 t]Zs v>=0)a[v]=u;}Ye K0 t]=a[u];}Z4 flip=[&](Zq&x){reverse(x.p.Yl,x.p.Qp);x.Qa(0,Hm);};Qm(V8,Up)Zs We.H4){Survival tmp{};tmp.H4=We.H4;Wh(tmp.Xz,N,-1)Ug a++Yb b=We.Xz[a]Zs b>=0)tmp.Xz[b]=a,tmp.n[b]=We.n[a];}We=tmp;Vh K3.periods Yb old Yk;Wh(old,N,N)Ug a++){old[K3.Qn[a]]=a;K3.Lg[a]=Hm-K3.Lg[a];}copy_n(old,N,K3.Qn)Ug a++){K3.known[a][N/64]&=~(Qg(N%64))Yy Hu<a;b++H7&x=K3.known[a][b/64];Z4&y=K3.known[b][a/64]Zs((x>>(b%64))^(y>>(a%64)))&1)x^=Qg(b%64),y^=Qg(a%64);}}}flip(s);flip(Kk);w.W2 s)Qj)w.Y5[W6=w.Y5[k]+w.D[k];Ya<Ho;i++)reverse(net.p[i],net.p[i]+N)Xa lower Yk,upper Yk;Yf Yb a=Kd,b=Qo Yy v:V7[u])a=Xi a,Vy+1)Yy U6)b=Yz b,Vy-1);lower[u]=a;upper[u]=b;}Vb local=.47,dis=.65,Xb=.72;Ye Ud(Xg[Wj>-100. Yb i=Kp,j=Vy;Z4 penalty=Xw a,Zc k,Zc d Yb Ww=k-(d<k)Vk charge=Za((Yo[k]-Yo[d])*PIN[a]-(Yv[k]-Yv[d])*O[a])*Xm;Zc gap=Xi 0,Xi lower[a]-Ww,Ww-upper[a]));Zd Xb*Um charge,-.4*scal,2.*scal)+dis*scal*Yz 1.,.24*gap);}Vk fee=Yz penalty(u,j,i),penalty(v,i+1,j));Xg[Wj=sv(Ji*Yi-.002*rv(Ji-.075*tax[Wj-local*(fee+scal*.55*abs(i-j)/N);}Jm;Jy;}Ze Ua archEvery=32,archLen=5;Ze constexpr Za archStart=.29,archHeat=1.3;Ka arch(Kz,RNG&r,Za Wb,Uv Qw=U4(N)Zs Wy&&U4(3)H5)u=BADA[U4(Wy)]Xa v=Lv[U4(32)]Vp;if(U4(3)H5&&nr[u]){v=u;u=invQ[v][U4(Yz nr[v],5))]Wv b=Kp+1,c=Vy Zs b+2>c)Ln l=Yz b,1+U4(archLen)),q=Yz N-c,1+U4(archLen)Ll U4(2))l=Up[u]Zs U4(2))q=V8[v]Xa a=b-l,d=c+q;if(a<0||d>N)Ln lo0=Xi{b+1,Kd-4,Vw-5}),hi0=Yz{c-1,Qo+6,Vt+5}Ll hi0<lo0)Yc ll L=Uw,R=Yo[d]-Yo[c],P=U1,Q=Yv[d]-Yv[c]Xa Ub[d-1],i=a?Z5[a-1]:N,j=d==N?N:Z5[d],f=Z5[b],t=Z5[c-1];Z1 add=Zm[i][f]+Zm[t][j]+Zm[Wj;Z1 sub=Zm[i][x]+Zm[u][f]+Zm[t][v]+Zm[y][j]Vk temp=archHeat/Wb;Za Z2=0;Pivot::Pick ans;Zb h=lo0;h<=hi0;h++Yb k=Z5[h-1],z=Z5[h];Z1 A=add+Zm[k][x]+Zm[y][z],B0=sub+Zm[k][z];Uh m;Uu=a;Kc=b;m.j=c;Uc=d-1;Je=Zc(A&Xl-Zc(B0&Xl;Jg=Zc(A Jl-Zc(B0 Jl;Km=(Yo[h]-Yo[b])*P-(Yv[h]-Yv[b])*L+(Yv[c]-Yv[h])*R-(Yo[c]-Yo[h])*Q;Za K8=coins[Kf&4095]*temp;Za raw=Je*Yi*Kj-Jg*2.e-6-Km*Zy*Xm+K8;if(raw+Z0*w.Vv(m)<=Z2 Zf Uh p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;Z4 no=[]Wq{Yc}Xa X0=w.Vn(s,p,w.Vv(p),no)Zs X0==w.X9 X5 Xd=w.Vn(s,p2,w.Vv(p2),no)Zs Xd==w.X9 Us Xq=Uj,1,Zy)+K8-Z0*(X0+Xd)Zs Xq<=Z2||!Y2,p)||!Y2,p2)Zf Z2=Xq;ans={m,h,X0+Xd,Xq,Xq};Vh!ans.mid)Yc Pivot::apply(s,w,ans)Zs!w.Ve)Ym Yq}Yr Drift{J5 lag[32]Yk;Zc at=0;Za ema=-1;Za observe(Yu,Zc n,Za goal,Zc Ks,Za target,Za Q6 Yb different=0,index=at++%n;Uf Qw=Uz],v=Uy(i+1);different+=lag[index][u]!=v;lag[index][u]=v;Vh at<=n)Zd 1.;Za ratio=(different+.05*N)/(Ks+.05*N)Vk ref=(N*(1.-exp(-target*8192*n*.46/N))+.05*N)/(goal+.05*N)Vk rel=Um ratio/ref,.35,2.5)Zs ema<0)
ema=rel;ema+=.17*(rel-ema);Zd pow(ema,Q6);}}drift;Yd anneal(Zl,Va,Hj,Za heat=V2,Za mu0=0.0 Y7 heat>.5&&N>=50)K7(V0 s.G));Vb curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;V4 mode=1,Yx=4,bias=6;Vb factor=2.09,initprice=0.71,pEnd=0.747;scan=2;term=.6;Za qq=1./QG_EST;Jo=29000/(qq*100+.002);U7){xc[i]=0;Xs<N;++j)Li[Lx=Zc(Jo*(qq*sv(i,j)-.002*rv(i,j)));}Jo*=Xm;Vb live=0.874,kept=1.4,rho=.27,K5=.05;Za ema=-1;Zc hist Yk;Uf)hist[Uz]]=Uy(i+1);V4 chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Za&d:shock W4 u=(Zv(1048576)+.5)/1048576.;d=-log(-log(u));}weightR=.9;limitR=.5;pruneR=.7;scal=Ux;layers=7;recovery=2.18;nextK=30;stepK=5;origin=.34;Vb grantW=0.76,gateW=1,radiusW=1.5;V4 freq=8;caution=.6;timeoutR=17;Vb lose=2.52;invK=stepK;if(invK&&N>=50)U0 Vk X4=0;Vb ramp=lose*1.875,pivot=.018;V4 liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Ya<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP=5;conf=1.5;Q7=.06;rent=.05;Zi Yt adapt=N>=20,Xr=heat>0.5;if(Xr){Jh=Xj.slot=0;Wh(V8,N,1);Wh(Up,N,1);}Za Vi=0.001+38.0*Yz 0.01,Yi)Vk T0=adapt?Vi*(Xr?0.38:0.135):heat*estimateT0(s,Vd,1)Vk Tend=adapt?Vi*0.055:T0*1e-4;Za Wb=V2/T0,adj=0.0;long Xz=0;Za Xx=Zp,invDur=V2/Xi 1e-9,Zz-Xx);Ym long U2=0,Vf=0;Zo win;Zq peak;Za Hb=-Z9;Zc arcs=0 Zj Zi Z4&Ql:K2)arcs+=Zc(Ql Yj);Zi Z1 Zu=N<50?0u:(4*arcs<N?6:13);V4 fq=15-mode;if(Zu)initQ(Zu);Yt soft=Hp&&H8<=B;if(soft){Wh(win.Wc,N,4);win.W2 s);win.Qb=Hi Ye if(Kd||Qo!=Hm)win.Qb=Zt}Za control=V2;Zc Wo=0;Vb extra=(Hp)?initialExtraPrice(s):0.0;Za Z0=0.0,Zy=V2;Z4 closeWindows=[&](){soft=false Zs!Qy)Zd;Z4 p=Q4(Z5)Zs X2(p)&&V1<=B)s.W2 p);Vm s=Kk;Qy=0;Ym}Vk nextMerge=.625;Za reflect=.45;constexpr Za sens=.92,goalTune=1.1,startLag=.28;Ua tau=15;Ze Pivot dual;RNG pivotRng(Vd.s^0xabb195c18ULL)Zj;;Vf++Y7(Vf&255)H5 W4 t=Zp;tick=1+timeoutR+Zc(Vf>>10)Zs t>Zz)Xf Za Ul=(t-Xx)*invDur;X4=Ul;if(soft&&Ul>=reflect&&Ul<.956&&!(Vf&16383)){reflect+=.25;mirror(s,win,Zu);Hb=-1e20;Z4 invert=[](Z4 Ql Yb Qn Yk;Wh(Qn,N,-1);Uf)if(Ql[i]>=0)Qn[Ql[i]]=i;copy_n(Qn,N,Ql);};invert(hist);Yn<Yz tau,drift.at);k++)invert(drift.lag[k]);Vh soft&&Ul>=archStart&&!(Vf&(archEvery-1)))Xs<Xi 1,256/archEvery);j++)U2+=arch(s,win,Vd,Wb,Lu)Zs soft&&dual.mode&&Ul>=dual.Xx&&Ul<.982&&!(Vf&(dual.every-1))&&dual.drive(s,win,pivotRng,Wb,Lu))++U2;if(Hp&&Ul>=.08+We.H4*.15)We.update(s)Zs Hp&&!(Vf&16383))K3.observe(s,Ul)Zs Hp Y7!Ho&&Ul>=net.Y4){K7(Yi);Jm;}net.save(s,Ul);Vh Hp&&Ul>=nextMerge&&Ul<.975&&!Ue){nextMerge+=.085;Zq b=Kk;Za f=Wa;net.solve(b,Zz,Xi 0,Ho-960)Ll Wa>f+Wk&&Wa-s.F()+Z0*Qy>(Zy-1)*(Kk.Xb-H8)*Xm){s=Kk;if(soft){Qy=0;win.W2 s);}}Vh N>=20&&(Vf&16383)H5 Y7!Vf||(Vf&Vg==0)Jy;Vh Zu Y7(Vf&8191)H5)updateCoalitions(s,Vd)Zs Xr&&(Vf&4095)H5 W4 f=s.F(Ll f>Hb){peak=s;Hb=f;Vh(Vf&Vg==0){Xj.save(peak);Hb=-Z9;}Vh(Vf&511)H5 Qw=Jf Vf>>8)%N);rerank(s,u);rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,Zu);fillQ((u+1)%N,Zu);Vh Xr)Zy=V2+initprice*extra*Xi 0.0,V2-Ul/pEnd);Y0 mu0>0.0)Zy=V2+mu0*Xi 0.0,V2-1.2*Ul);Vh soft W4 u=Ul/stopsoft;if(u>=V2)closeWindows();Vm{if(Vf&&!Qy)++Wo;if(Vf&&(Vf&8191)H5){control=Um control*exp(.10*(CH*.18-Wo/32.0)),.04,4.0);Wo=0 Zs!win.Qb&&(Vf Vp)H5)win.adjust(s);}Z0=Vi*.075*.25*control*pow(2.0/.075,u*u);}Vh adapt&&Vf&&(Vf&8191)H5 W4 rate=(U2-Xz)/8192.0;Za decay=Zu&&Xr?fade:0.01;Za target=factor*(Zu?1.2:V2)*(Xr?0.019:0.003)*pow(decay,Ul*(1+curve*(1-Ul))*cooldown)Xa changes=0;Uf Yb&h=hist[Uz]],v=Uy(i+1);changes+=h!=v;h=v;}
Za goal=N*(1-exp(-kept*target*8192/N))Vk ratio=changes/(goal+.02)Zs Hp){ratio*=K3.response;if(Ul>=startLag)ratio*=goalTune*drift.observe(s,tau,goal,changes,target,sens);Vh ema<0)ema=ratio;ema+=(ratio-ema)*rho;Za step=Um-K5*log(.025+live*ema+(1-live)*rate/(target+1e-6)),-.06,.06);adj=Um adj+step,-1.8,V2);Xz=U2;}Wb=V2/(T0*pow(Tend/T0,Ul)*exp(adj));}Lj=recovery/Wb;Uh m;Za Wn=-1;if(Zu&&Vf%GRate==0 Y7!heatBath(Jw,Wb,Zy,soft?Z0:0,Wn)Zf}Y0 Zu&&(Vd.s>>60)<(Z1)mode Y7!((Vd.s&7)?braid(Jw,Yx,bias):four(Jw,Yx,bias))Zf}Y0 Zu&&Jf Vd.s>>60))<mode+fq Y7 Wq(Vd.s>>48&15)<chance Y7!fan(Jw,Wb,Lu*Yz 10,Qy),Wn)Zf}Y0!quick(Jw)Zf}Y0!propose(Jw,Zu)Us d=Uj,1,Zy)Zs soft Yb old=win.Vv(m)Vk Jp=H1;Z4 rescue=[&](Za bump Y7 X6||X4<pivot)Zd;Za grant=Jp*(lose+X4*X4*ramp)Zs X4>=origin+.01&&d+grant<=bump&&Jf Vd.s>>34)&15)<freq Y7 d+grant+radiusW*scal<=bump)Zd;Z4 loss=[&]Y3{if(a<0||b>=N)Zd 0.;Zc Ub[b]Lb;Zd res[x]+bid[y]-(e&Xl*Kj*Yi+(e Jl*Kt;}Vk opt=Xi{loss(Uu-1,Kc),loss(Uc,Uu),loss(Kc-1,Uc+1)});grant=gateW*grant+grantW*opt;Vh d+grant>bump&&Y2,m)){Qc=X4>=origin?layers:0;if(Lk(s,win,m,d+Jp,Lu,Qc)){++U2 Zs!Qy)Ym}}}Zs d+Jp+Z0*old<=0){rescue(0);Zg}Z4 Wd=Xw x){Zd d+Jp<=Z0*x;}Xa Xq=win.Vn(s,m,old,Wd)Zs Xq==Zo::X9||Wd(Xq)Lr!(X6==2?fourPrec(Ke:X6?K6(Ke:Y2,m))Y7!X6&&Zc(Vd.s>>50&15)<liftR&&lift(s,m,win,Jp,Lu,Vd)){U2++Zs!Qy)Ym}Zg Vh!X6)turn(s,win,m,Xq);Vm{Vq;win.update(s,m,Xq);}}Vm{if(d<0&&d+(H1)<=0 Lr!Q8(Ke Zf Vq;}U2++Zs!Qy&&(d>0||soft||Zy!=V2)&&H8<=B)Ym}closeWindows();Ym Wy=0;}Ze uint16_t J6 Yk Yk;Vl Vo=0;Yd buildNetEdges(Y7!Ho){Vo=0;Zd;}U7)memset(J6[i],0,sizeof(uint16_t)*N)Yy r=0;r<Ho;++r){Zi X7*Ql=net.p[r];Yn+1<Hq)J6[Ql[k]][Ql[W6]++;}Vo=Ho;}Lm J7 Y3{if(a<0||b<0||a>=N||b>=N||!Vo)Zd 0.0;Zd Yz V2,Za(J6[a][b])/Vo);}Yr Band{using U64=Zw;Yr Kl{U64 a,b;Kl operator&(Kl x)Kb{a&x.a,b&x.b};}Kl operator|(Kl x)Kb{a|x.a,b|x.b};}Ys mark(Zc k){(k<64?a:b)|=Qg(k&63);}Ys del(Zc k){(k<64?a:b)&=~(Qg(k&63))Wv W0()Kb a?Xn(a):64+Xn(b)Wv pop(Y7 a Yb i=Xn(a);a&=a-1;Zd i Wv i=Xn(b)+64;b&=b-1;Zd i;}Yt has(Zc k)Kb((k<64?a:b)>>(k&63))&1 Wv Y1()Kb __builtin_popcountll(a)+__builtin_popcountll(b);}operator Yt()Kb a||b;}};Ze Kl Y5(Zc i){Zd{i<64?(Qg i)-1:Hk,i<=64?0ULL:(Qg(i-64))-1};}Ze Ua M=128,H=1<<16,W=1024,K=24;Yr Job{Zc at,to,early,late,Q9,Xz,Wu,Zz;ll o,p;Kl V7,pref;};Yr Line{Kl rem,due;Zc tm,Xz;Z1 hash;Za Xo;};Yr Ed{Za raw,f;Z1 code;Zc src;J5 J8;};Yr Back{J5 father,J8;}Xa Yx=244,degree=15,Jq=112,cap=6;Za Qd=1.;Za fee=0.188,noise=.044,alpha0=.24,disp=.12;Zc cutbin[W*(K+8)]Vk margin=.11,bins=126;Za noise0[4096]Vk wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Yk={}Xa tries=5,land=2;Za breadth=1.04,capRange=.6,wide=1.4;Ht>select(Yu,Va Yb n=Yz{N,126,Jq/2+Zv(Jq)}Ll Qi>=chance Yb Xx=Zv(N-n+1)Zs Zv(5)H5)Xx=Zv(2)?0:N-n;Wh(brk,N,1);Zd{Xx,Xx+n}Wv Y1=Yz land,(n+10)/11)Vk Hc=Ux,cash Yk,Qs Yk;Zc Ku Yk,center[2]Xa X0=N,Xd Q1 i=1;i<N;i++Yb a=Uz-1],b=Uz]Vk ev=sv(Qz*Yi-.002*rv(Qz;cash[i]=(ev-grip*(res[a]+bid[b]))/Hc+mix*(Vo?J7(Qz:We.strength(Qz);Ku[i-1]=i;}cash[0]=.5;Za g=1.e6;Zc W0=Zv(N),Xv=Zv(N)Yy r=0;r<tries;r++Yb i=1+Zv(Hm),a=Uz-1]Xa num=Yz J3[a],14)Zs!num X5 u=X8[a][Zv(num)]Xa j=Kp Zs!j||abs(j-i)<n/6||abs(j-i)>capRange*N Us b=cash[i]+cash[j]+(res[a]+bid[u]-sv(a,u)*Yi+.002*rv(a,u))/Hc;if(b<g)W0=i,Xv=j,g=b;}center[0]=W0;center[1]=Xv;Za fuzz=wobble*(.5+Qi)Vk w=wide*Yz N,Xi n,Zc(n*(1+Qi))))Yy i=1;i<N;++i Yb d=N;Xs<Y1;j++)d=Yz d,abs(i-center[j]))Vk z=(d*Y1-.42*n)/w;Za near=z;Qs[i]=near+breadth*cash[i]-fuzz*shock[Vc Vp];brk[i-1]=0;}
J4(Ku,Ku+n-1,Ku+Hm,[&]Y3{Zd Qs[a]<Qs[b];});Yn<n-1;k++Yb i=Ku[k];X0=Yz i,X0);Xd=Xi i,Xd);brk[i-1]=1;}X0=Xi 0,X0-1);Xd=Yz N,Xd+1)Zs X0<n/6)X0=0;if(N-Xd<n/6)Xd=N;Zd{X0,Xd}Wv Hd=0,tab[H]={},loc[H],own Yk,Jb[M],Uq;Z1 Wm[M]Vk Xo[M][M],share[M],Q7[M],V3,Hc;ll po[M],pp[M]Xa pi[M];Job J8[M];Ed pool[W*(K+8)];Line Xy[W],after[W];Back route[M][W];Band(){RNG gen(212733)Zj Z4&x:Wm)x=gen.Y4();}Za w Y3 Zi{Zk e=Zm[a][b];Zd(e&Xl*V3-(e Jl*Kt;}Ys prepare(Yu,Va,Zc l,Zc r,Yt rev){Hc=Ux;V3=Yi*Kj;Zc m=0;Wh(own,N,-1)Yy i=l;i<r;Yb j=i+1;Y8 j<r&&!brk[j-1])++j;Job&z=J8[m++];z.at=i;z.to=j;i=j;}Uq=m;if(rev)reverse(J8,J8+m);po[0]=pp[0]=pi[0]=0;Ya<m;i++H7&z=J8[i]Xa a=z.at,b=z.to;Zc low=0,Hb=N;Wr Qw=X1;own[u]=i;low=Xi low,Kd-k+a);Hb=Yz Hb,Qo-k+a);}z.Wu=b-a;z.early=rev?r-Hb-z.Wu:low-l;z.late=rev?r-low-z.Wu:Hb-l;z.o=Uw;z.p=U1 Zs rev)Qm(z.o,z.p);z.Q9=Z5[rev?b-1:a];z.Xz=Z5[rev?a:b-1];po[i+1]=po[i]+z.o;pp[i+1]=pp[i]+z.p;pi[i+1]=pi[i]+z.Wu;Jb[i]=i;}sort(Jb,Jb+m,Ly){Zd J8[i].late<J8[j].late;});Ya<m;i++)J8[Jb[i]].Zz=i;Zc Vv=l?Z5[l-1]:N,Y4=r<N?Z5[r]:N;J8[m].Xz=rev?Y4:Vv;J8[m].Q9=rev?Vv:Y4;Z4 arc=[&]Y3{Zd rev?w(b,a):w(Qz;}Yy Ui<=m;a++Qw=J8[a].Xz,b=a==m?0:a+1,v=J8[b].Q9;Za z=arc(Ji;Q7[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(rev?bid[u]-res[v]:res[u]-bid[v]))+alpha0*(rev?bid[u]:res[u]));}Ya<=m;i++){Job&d=J8[i];d.pref={};d.V7={}Zs i<m)V9=d.at;k<d.to;k++Ju=X1 Yy a:(rev?K2[v]:Vz))if(own[a]>=0&&own[a]!=i)d.V7.mark(own[a]);}Za Qk[K]Xa nn=0,ind[K]Xa k=i==m?0:i+1;Xs<=m;j++W4 Vn=arc(d.Xz,J8[j].Q9)-Q7[j]+share[j?j-1:m]-share[i];Xo[Lx=Vn/Hc;if(Vo&&j!=m&&j!=i&&j!=k W4 ns=rev?J7(J8[j].Q9,d.Xz):J7(d.Xz,J8[j].Q9)Zs ns>0.01)Vn+=0.12*Hc*ns;Vh j==m||j==i||j==k Us z=Vn-disp*Hc*(.014*abs(pi[k]-pi[j])+.2*Yz 4,Xi{0,J8[j].early-pi[k],pi[k]-J8[j].late}))Ll nn==degree&&Qk[nn-1]>=z X5 t=Yz nn,degree-1);Y8 t&&Qk[t-1]<z)Qk[t]=Qk[t-1],ind[t]=ind[t-1],--t;Qk[t]=z;ind[t]=j;nn=Yz nn+1,degree);}Xs<nn;j++)d.pref.mark(ind[j]);}}Ys scan(Zl,Va,Zc l,Zc r,Yt rev,Za stop){prepare(s,Vd,l,r,rev)Xa m=Uq;Line*x=Xy,*y=after;x[0]={Y5(m),Y5(m),0,m,0,0}Xa n=1,Z2=-1,ix=0;Za Hb=1.e-12,low=-1.;Zc owner=0,id0=-1;Za ev=fee*Hc*(.4+1.2*Qi),eta=noise*Hc*1.7*Qi Vk inv=Qd*Xm/Hc;ev/=Hc;eta/=Hc;Ya<4096;i++)noise0[i]=eta*shock[Vc Vp];Yn<m&&n;k++Y7!(k&3)&&Zp>stop)Xf Zc num=0;Hd++Xa counts[256]={}Vk floor=low-margin;Kl suffix={~Y5(k+1).a&Y5(m).a,~Y5(k+1).b&Y5(m).b}Yy j=0;j<n;j++H7&t=x[j];Kl a=t.rem;Zc w=Jb[t.due.W0()],expires=J8[w].late,at=t.tm;if(expires<at X5 v=t.Xz;Kl heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Xa gaps=heads.Y1();Kl Kv=(heads|J8[v].pref)&a;Zc base=heads.W0(Ll base+1<m&&a.has(base+1))Kv.mark(base+1)Zs expires==at)Kv={},Kv.mark(w);Y8 Kv Yb i=Kv.pop();Z4&z=J8[i]Zs z.early>at||z.late<at||(i!=w&&expires<at+z.Wu)||(z.V7&a)X5 g=gaps+Zc(i&&a.has(i-1))+Zc(a.has(i+1))-1;if(g>cap Zf ll C=0;if(i!=base){Kl b=a&Y5(i);Y8 b Qw=b.W0()Xa e;if(u<64){U64 U9=(~b.a)&(Hk<<u)Zs U9){e=Xn(U9);b.a&=(Hk<<e);}Vm{e=64;b.a=0;}}Vm{U64 U9=(~b.b)&(Hk<<(u-64));e=64+Xn(U9);b.b&=(Hk<<(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Za d=t.Xo+Xo[v][i]-C*inv;Kl tail=a;tail.del(i)Zs tail.a==suffix.a&&tail.b==suffix.b W4 Xb=d+Xo[i][W6 Zs Xb>Hb)Hb=Xb,Z2=k,owner=j,id0=i;}Z1 h=t.hash^Wm[i]Xa b=(h+Wm[i]*13585u)H6;Za fit=d-ev*g+noise0[Vc&4095]Zs fit<floor&&n>Yx/2&&h!=0 X5 e;if(tab[b]==Hd&&pool[loc[b]].code==h&&pool[loc[b]].J8==i){e=loc[b]Zs d<=pool[e].raw Zf counts[cutbin[e]]--;}Vm tab[b]=Hd,loc[b]=e=num++Xa bin=84+Zc(Um(fit-low)*bins,-84.,171.));counts[bin
]++;cutbin[e]=bin;pool[e]={d,fit,h,j,(J5)i};}}Zc cap=Yx,He=255;Y8 He>0&&cap>counts[He])cap-=counts[He--]Zs num>=Yx)low+=(He-84)/bins;Vm low=Xi-2.5,low-.2);n Q1 Ui<num&&n<Yx;a++Yb b=cutbin[a]Zs b<He||(b==He&&--cap<0)X5 j=n++;Z4&c=pool[a]Xa i=c.J8;Z4&z=J8[i];Z4&t=y[j];t=x[c.src];route[k][j]={(J5)c.src,(J5)i};t.Xo=c.raw;t.rem.del(i);t.due.del(z.Zz);t.tm+=z.Wu;t.Xz=i;t.hash=c.code;}Qm(x,y);Vh Z2>=0 Yb ids[M];ids[Z2]=id0;ix=owner;V9=Z2-1;k>=0;k--H7 z=route[k][ix];ids[k]=z.J8;ix=z.father;}Z4 p=Z5;Zc a=rev?r-pi[Z2+1]:l;Yn<=Z2;k++H7&z=J8[ids[rev?Z2-k:k]]Yy j=z.at;j<z.to;j++)p[a++]=Z5[j];Vh!X2(p))Zd;if(V1>B)Qd=Yz 32.,Qd*1.35);Vm{Qd=Xi 1.,Qd*.91)Zs scoreF(p)>s.F()+1.e-12)s.W2 p),Ym}}}Ys apply(Zl,Va,Za stop){Y8 Zp<stop H7[l,r]=select(s,Vd)Xa a=r-l;scan(s,Vd,l,l+a,Zv(2),stop);}}};Yd polish(Zl,Hj){Z8>firstSucc(N),lastPred(N);Yt Hf=Hi Y8 Hf&&Zp<Zz){Hf=Zt Zb Ui<N&&Zp<Zz;a++)Zb Wu=1;Wu<=4;Wu++)Zb dir=0;dir<2;dir++)Zb d=1;d<N;d++){Uh m;X6=0;if(dir==0){Uu=a;Kc=a+Wu;Uc=Kc+d-1;}Vm{Kc=a;Uc=a+Wu-1;Uu=a-d;Vh Uu<0||Uc>=N||Kc>Uc)Xf Ws Zs Uj,1)>Wk&&Q8(Ke){Vq;Hf=Hi}Vh Zp>=Zz)Xf U7 Yb fs=N,lp=-1;Zb v:K2[Uz]])fs=Yz fs,Vy)Yy u:V7[Uz]])lp=Xi lp,Kp);firstSucc[i]=fs;lastPred[i]=lp;}Zb Ui+2<N&&Zp<Zz;++a Yb x=Z5[a],cMax=Yz{Hm,hi[x],firstSucc[a]-1})Yy c=a+2;c<=cMax;++c Yb y=Z5[c]Zs lo[y]>a||lastPred[c]>=a Zf Uh m{};X6=1;Uu=a;Kc=-1;Uc=c;deltaSwap(Ke Zs Uj,1)>Wk&&feasibleSwap(Ke){Vq;Hf=Hi Xf}}}}Ym}Yd considerRoute(Zq&Qe,Qx&Wl){Zq Qf;Qf.W2 Wl);Yt improves=Qe.Xb>B?Qf.Xb<Qe.Xb:Qf.Xb<=B&&Qf.F()>Qe.F()+Wk;if(improves&&X2(Wl)){Qe=Lq(Qf);Yw(Qe);}}Yd mergeChains(Zl,Va,Zc X0,Zc Xd,Za Hg){Yr Chain{Z8>jobs,required;Zh<ll>Wf{0};}Ur[2];Z8>color(N,-1),Qk(N,0)Xa X3=0;V4 run=1+Zv(6)Yy k=X0;k<Xd;Yb stop=Yz Xd,k+1+Zv(run))Zj;k<stop;++k Ju=X1;Chain&c=Ur[X3];color[v]=X3;c Qh.Ky;Qk[v]=Zc(c Qh Yj);c.Wf.Zn c.Wf.Hl+Ko);}X3^=1;Vh Ur[1]Qh.Xe)Zd;Zb d=0;d<2;++d)Zb v:Ur[d]Qh Yb need Q1 u:Vz)if(color[u]==1-d)need=Xi need,Qk[u]);Ur[d].required.Zn need);}V4 n0=Ur[0]Qh Yj,n1=Ur[1]Qh Yj,stride=2*(n1+1);Vb Xk=-1e100;Lp>dp((n0+1)*stride,Xk);Zh<Z1 char>Qt(dp Yj,0);V4 Vv=Uy(X0-1),after=Uy(Xd);Vb gainWeight=V0 s.G);Z4 arc=Xw u,W7 gainWeight*sv(Ji V6(Ji;};dp[0]=dp[1]=0;Ya<=n0;++i)Xs<=n1;++j Yb Wg=i*stride+2*j,k=X0+i+j;if(dp[Wg]==Xk&&dp[Wg+1]==Xk X5 prev0=i?Ur[0]Qh[i-1]:Vv,prev1=j?Ur[1]Qh[j-1]:Vv;ll Ld=L0+Yo[X0]+Ur[0].Wf[i]+Ur[1].Wf[j]Yy d=0;d<2;++d Yb h=d?j:i,other=d?i:j;Zi Chain&c=Ur[d]Zs h==Zc(c Qh Yj)||c.required[h]>other X5 v=c Qh[h]Zs k<Vw||k>Vt Us f0=dp[Wg]+arc(prev0,v),f1=dp[Wg+1]+arc(prev1,v)Xa dest=d?Wg+3:Wg+stride;dp[Lo=Xi f0,f1)-Hg*Za(Ld*Vx)/B;Qt[Lo=f1>f0;}}Zc i=n0,j=n1,off=i*stride+2*j;Zc d=dp[off+1]+arc(Ur[1]Qh.Hl,after)>dp[off]+arc(Ur[0]Qh.Hl,after);Z8>p=Z5;V9=Xd-1;k>=X0;--k Yb Qn=Qt[i*stride+2*j+d];Kn=d?Ur[1]Qh[--j]:Ur[0]Qh[--i];d=Qn;}Un;}Yd Hh(Zl,Va,Zc Yx,Zc maxRun,Za Hg,Hj){Yr Unit{Zc begin,end,earliest,latest;ll Wf,Zy;};Zh<Unit>Uq;Z8>owner(N)Ug Yb b=Yz N,a+1+Zv(maxRun));Unit u{a,b,0,N,Uw,U1}Yy h=a;h<b;++h Ju=Z5[h];owner[v]=Uq Yj;u.earliest=Xi u.earliest,Vw-(h-a));u.latest=Yz u.latest,Vt-(h-a));}Uq.Zn u);a=b;}V4 n=Uq Yj;Yx=Yz Yx,n);V4 masks=1<<(Yx-1),Jq=2*Yx,Wz=masks*Jq;Vb Xk=-1e100;Z8>needed(n*Yx,0)Yy Xy=0;Xy<n;++Xy)Zb t=0;t<Yx&&Xy+t<n;++t){Zi Unit&u=Uq[Xy+t]Yy h=u.begin;h<u.end;++h)Zb p:V7[Z5[h]]Yb idx=owner[p]Zs idx>=Xy&&idx!=Xy+t)needed[Xy*Yx+t]|=1<<(idx-Xy);}}Vb V3=V0 s.G);Lp>link(n*(4*Yx+1))Yy Ui<n;++a)Zb b=Xi 0,a-2*Yx);b<Yz n,a+2*Yx+1);++b Yb x=Z5[Uq[a].end-1],y=Z5[Uq[b].begin];link[a*(4*Yx+1
)+2*Yx+b-a]=V3*sv(x,y)V6(x,y);}Lp>dp(Wz,Xk),Y4(Wz);Zh<Z1 J5>back((n+1)*Wz);Z8>Y1(masks),advance(1<<Yx)Yy m=1;m<masks;++m)Y1[m]=Y1[m>>1]+(m&1)Yy m=1;m<(1<<Yx);++m)advance[m]=(m&1)?1+advance[m>>1]:0;dp[Yx-1]Q1 Jc=0;Jc<n;++Jc Y7(Jc&7)H5&&Jx;fill(Y4.Yl,Y4.Qp,Xk)Yy m=0;m<masks;++m Yb Xy=Jc-Y1[m]Zs Xy<0||Xy>=n X5 Jd=m<<1;if(n-Xy<Yx&&(Jd>>(n-Xy))X5 Ww=Uq[Xy].begin;ll Ld=L0+Yo[Ww]Yy U9=Jd;U9;U9&=U9-1){Zi Z4&u=Uq[Xy+Xt(U9)];Ww+=u.end-u.begin;Ld+=u.Wf Wv Jr=((1<<Yz Yx,n-Xy))-1)&~Jd Zj;Jr;Jr&=Jr-1 Yb t=Xt(Jr),b=Xy+t Zs(needed[Xy*Yx+t]&~Jd)||Ww<Uq[b].earliest||Ww>Uq[b].latest X5 combined=Jd|(1<<t),Ja=advance[combined],dest=(combined>>(Ja+1))*Jq+Yx+t-Ja;Za Z2=Xk;Zc Q7 Q1 z=0;z<Jq;++z W4 Qs=dp[m*Jq+z]Zs Qs==Xk X5 a=Xy+z-Yx;if(a>=0)Qs+=link[a*(4*Yx+1)+2*Yx+b-a]Zs Qs>Z2){Z2=Qs;Q7=m*Jq+z;}Vh Z2==Xk Zf Z2-=Hg*Za(Ld*Uq[b].Zy)/B;if(Z2>Y4[Lo){Y4[Lo=Z2;back[(Jc+1)*Wz+Lo=Q7;}}}dp.Qm(Y4)Wv z=max_element(dp.Yl,dp.Yl+Jq)-dp.Yl Zs dp[z]==Xk)Zd;Z8>p(N)Xa end=N;Zb Jc=n;Jc>0;--Jc Yb Xy=Jc-Y1[z/Jq],idx=Xy+z%Jq-Yx;Zi Z4&u=Uq[idx];end-=u.end-u.begin;copy(Lt+u.begin,Lt+u.end,p.Yl+end);z=back[Jc*Wz+z];}Un;}Yd exactBudget(Zl Y7 N>18||H8<=B)Zd;V4 W1=1<<N;Zh<ll>Ld(W1,L0),Z2(W1,B+1);Zh<Z1 char>Qt(W1);Z8>need(N,0);Ut)Zb p:Vz)Jj|=1<<p;Z2[0]Q1 Vr=0;Vr<W1;++Vr Y7 Vr)Ld[Vr]=Ld[Vr&(Vr-1)]+O[Xt(Vr)]Zs Z2[Vr]>B X5 Ww=Qu(Vr)Yy X0=(W1-1)^Vr;X0;X0&=X0-1 Ju=Xt(X0)Zs(Jj&~Vr)||Ww<Vw||Ww>Vt Zf ll Xb=Z2[Vr]+Ld[Vr]*Wt Xa dest=Vr|(1<<v)Zs Xb<Z2[Lo){Z2[Lo=Xb;Qt[Lo=v;}}Vh Z2.Hl<=B){Z8>p(N)Xa Vr=W1-1;V9=Hm;k>=0;--k){Kn=Qt[Vr];Vr^=1<<Kn;}s.W2 p);Ym}}Yd exactBitmaskDP(Zl,Hj Y7 N<2||N>15||Jx;V4 W1=1<<N;Zh<ll>Ld(W1,L0)Yy m=1;m<W1;++m)Ld[m]=Ld[m&(m-1)]+O[Xt(m)];Z8>need(N,0);Ut)Zb u:Vz)Jj|=1<<u;Z4 Jk>{Vb NEG=-1e100;Lp>dp(Zr)W1*N,NEG);Zh<uint8_t>par(Zr)W1*N,255)Vk cw=Zy*Xm;Ut)if(!Jj&&Vw==0)dp[Zr)(1<<v)*N+v]=-cw*(Za)(L0*Wt)Yy m=1;m<W1;++m Y7(m&1023)H5&&Jx{}Xa Ww=Qu(m)Zs Ww>=N Zf ll c=Ld[m];Vb*Ql=&dp[Zr)m*N]Yy U9=((W1-1)^m);U9;U9&=U9-1 Ju=Xt(U9)Zs(Jj&~m)||Ww<Vw||Ww>Vt Us costTerm=cw*(Za)(c*Wt),J2=NEG;Zc bestU=-1;Zb ub=m;ub;ub&=ub-1 Qw=Xt(ub)Vk Qs=Ql[u]Zs Qs<=-1e90 Us nv=Qs+V3*sv(Ji V6(Ji-costTerm;if(nv>J2){J2=nv;bestU=u;}Vh bestU>=0){Zx idx=Zr)(m|(1<<v))*N+v;if(J2>dp[idx]){dp[idx]=J2;par[idx]=(uint8_t)bestU;}}}}Zc bestLast=-1;Za bestVal=NEG;Ut W4 Qs=dp[Zr)(W1-1)*N+v]Zs Qs>bestVal){bestVal=Qs;bestLast=v;}Vh bestLast<0)Zd{};Z8>p(N)Xa m=W1-1,W9=bestLast;V9=Hm;k>=0;--k){Kn=W9;Zc Qn=par[Zr)m*N+W9];m^=(1<<W9);W9=Qn;}Zd p;}Vk Zy=V2;Zb iter=0;iter<5&&Zp<Zz;++iter W4 V3=V0(Ue?s.G:Kk.G));Z4 p=Q3=V1;Lc,0.5*(V2+Zy));}}Ka smallSearch(Zl,Hj){Z8>Wl(N),need(N);Ut)Zb u:Vz)Jj|=1<<u;Z1 visits=0;Yt stopped=Zt Z4 dfs=[&](Z4&&self,Zc k,Zc Vr,ll Ld,ll Xb,Za g,Za e)->Ys{if((++visits&4095)H5&&Zp>=Zz)stopped=Hi if(stopped||Xb>B)Zd;if(k==N W4 f=logq(g)-Za(Xb)/B-0.002*e;if(f>Wa){s.W2 Wl);Ym}Zd;}Ut)if(!(Vr&(1<<v))&&Vt<k)Zd;Ut Y7(Vr&(1<<v))||(Jj&~Vr)||Vw>k X5 Xz=k?Wl[k-1]:-1;Wl[k]=v;self(self,k+1,Vr|(1<<v),Ld+Ko,Xb+Vx*Ld+POUT[v]*Ko,g+sv(Xz,v),e+rv(Xz,v));}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;}Yd exactWindowDP(Zl,Hj Y7 N<=15||Jx;Zh<Z8>>C(N+1);Zh<ll>forcedO(N+1,L0)Xa maxC=0;Yn<=Hq){Ut Y7 Vt<k)forcedO[k]+=Ko;Y0 Vw<k&&Vt>=k)C[k].Ky;}maxC=Xi maxC,Wq C[k]Yj)Zs maxC>20)Zd;}Zh<Z8>>bitOf(N+1,Z8>(N,-1));Yn<=Hq)Zb Hu<Wq C[k]Yj;++b)Hs[C[k][b]]=b;Z4 Jk>{Yr St{Zk Vr;X7 Xz;Za Qs;Zc Qt;};Zh<Zh<pair<X7,X7>>>Ha(N+1);Zh<Zh<St>>lay(2);lay[0].Zn{0u,-1,0.0,-1});Ua HSIZE=1<<20,MAX_ST=24000;Zh<Zw>hkey(HSIZE,Hk);Z8>hval(HSIZE,-1),touched;touched.reserve(16384);Yn
<Hq Y7(k&7)H5&&Jx{}Xa mustBitMask=0,Js=-1;Z8>elig;Ut)if(Vw<=k&&Vt>=k){elig.Ky Zs Vt==k Y7 Hs[v]>=0)mustBitMask|=1<<Hs[v];Vm Js=v;}}Zc szK=Wq C[k]Yj,nextBit[22]Yy Hu<szK;++b)nextBit[b]=bitOf[W6[C[k][b]];Yr EI{Zc v,ob,nb;Zk preq;};Zh<EI>einf;Zb v:elig){Yt blk=Zt Zk preq Q1 u:Vz Y7 Qo<k X5 bu=Hs[u]Zs bu>=0)preq|=1u<<bu;Vm{blk=Hi Xf}Vh!blk)einf.Zn{v,Hs[v],bitOf[W6[v],preq});}Z4&curL=lay[k&1];Z4&Jt=lay[!(k&1)];Jt.clear()Yy Ww:touched){hkey[Ww]=Hk;hval[Ww]=-1;}touched.clear()Yy si=0;si<Wq curL Yj;++si){Zi St&st=curL[si];Zk missM=Kx mustBitMask&~st.Vr;Zc nMiss=Qu(missM)+(Js>=0?1:0)Zs nMiss>1 Zf ll Ld=forcedO[k];Zk mm=st.Vr,proj=0;Y8 mm Yb b=Xt(mm);mm&=mm-1;Ld+=O[C[k][b]]Xa nb=nextBit[b]Zs nb>=0)proj|=1u<<nb;}for(Zi Z4&ei:einf Ju=ei.v;if(ei.ob>=0&&((st.Vr>>ei.ob)&1u)Lr nMiss==1 Y7 Js>=0 Y7 v!=Js Zf}Y0 ei.ob<0||!((missM>>ei.ob)&1u)Zf Vh(ei.preq&~st.Vr)!=0 Zf Zk nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Vk lk=st.Xz>=0?(V3*sv(st.Xz,v)V6(st.Xz,v)):0.0;Za nv=st.Qs+lk-Zy*Za(Ld*Wt)*Xm;Zw Wm=((Zw)nm<<10)|(Zw)(v+1)Xa h=Jf Wm*0x9e3779b97f4a7c15ULL)>>(64-20));Y8 hkey[h]!=Hk&&hkey[h]!=Wm)h=(h+1)&(HSIZE-1)Zs hkey[h]==Hk){hkey[h]=Wm;hval[h]=Wq Jt Yj;touched.Zn h);Jt.Zn{nm,(X7)v,nv,si});}Vm{Zc ix=hval[h]Zs nv>Jt[ix].Qs){Jt[ix].Qs=nv;Jt[ix].Qt=si;}}}Vh Jt.Xe)Zd{}Zs Jt Yj>MAX_ST){J4(Jt.Yl,Jt.Yl+MAX_ST,Jt.Qp,[](Zi St&a,Zi St&b){Zd a.Qs>b.Qs;});Jt.U8(MAX_ST);}Ha[W6.reserve(Jt Yj)Zj Z4&v:Jt)Ha[W6.emplace_back(v.Xz,v.Qt);}Z4&fin=lay[N&1]Zs fin.Xe)Zd{}Xa bi Q1 i=1;i<Wq fin Yj;++i)if(fin[i].Qs>fin[bi].Qs)bi=i;Z8>ord(N)Xa ci=bi;V9=N;k>=1;--k){ord[k-1]=Ha[k][ci].W0;ci=Ha[k][ci].Xv;}Zd ord;}Vk Zy=V2;Zb it=0;it<5&&Zp<Zz;++it W4 V3=V0(Ue?s.G:Kk.G));Z4 p=Q3=V1 Vk prevBest=Wa;Lc,0.5*(V2+Zy));Y0 it>=1&&fabs(Wa-prevBest)<Wk)Xf}}Zc main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Vb TL=atof(envs("ROUTE_TL","4.75"));RNG Vd(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);readAll();N=Wq Xu;L0=Xu;B=Xu;Qv.U8(N);O.U8(N);PIN.U8(N);POUT.U8(N);Qsum=0;Uf){Qv[i]=readReal();O[i]=Xu;PIN[i]=Xu;POUT[i]=Xu;Qsum+=Qv[i];anchorCost+=PIN[i]*L0+O[i]*POUT[i];}SR.assign(Zr)N*N,0)Kg<Zr)N*N;i++)SR[i]=Yz readMilli(),100000u)Kg<Zr)N*N;i++)SR[i]|=Yz readMilli(),1000u)<<17;Zc M=Wq Xu;K2.W5,{});V7.W5,{})Yy e=0;e<M;e++Qw=Wq Xu-1,v=Wq Xu-1;K2[u].Ky;Vz.Zn u);}lo.U8(N);hi.U8(N);Uf){lo[i]=Wq Xu-1;hi[i]=Wq Xu-1;}U=Qsum+100.0*(Hm);Xm=V2/(Za)B;propagateWindows();Uf)data0[i]={Zc(O Lw,Lz}Vk maxRowS Q1 Ui<N;a++W4 m Q1 Hu<N;b++)m=Xi m,sv(Qz);maxRowS+=m;}QG_EST=Xi V2,Qsum+0.7*maxRowS);toll=.15;slotPrices();K7(V2/QG_EST);U3;Zh<pair<string,Z8>>>Q5;Z8>edf=Kw[](Zc,W7 Vu(v);}Ll edf.Xe||!X2(edf)){V5 none(N,0);edf.clear();edfFrom(none,0,&edf);}Q5.Zn{"edf",edf}Ll N>1)Q5.Zn{"sidney",Q4(sidneyOrder(Yz TL*0.14,Zp+0.55)))}Ll N>1)Q5.Zn{"nn",Kw[](Zc Xz,W7 Xz<0?1e-9*Vu(v):wEdge(Xz,v);})})Vk Qr=0;if(N>1&&N<=600)Q5.Zn{"cc",Q4(cycleCoverPath(Qr))}Ll N>10)jointSeeds(Q5,Vd,TL*0.13);Zq W9;Yt have=Zt Za bestSeedF=-Z9;ll Wi=numeric_limits<ll>::Xi)Zj Z4&[name,p]:Q5 Y7!X2(p)Zf ll c=V1 Vk f=scoreF(p);Yt better=!have||(c<=B&&(Wi>B||f>bestSeedF))||(c>B&&Wi>B&&c<Wi)Zs better){W9.W2 p);have=Hi bestSeedF=f;Wi=c;}Vh!have Y7!X2(edf))Zd 1;W9.W2 edf);}Yw(W9);Yt exact=N<=10&&smallSearch(W9,TL*0.8)Zs N>=2&&!exact){exactBudget(W9)Zs N<=15)exactBitmaskDP(W9,Yz TL*0.30,Zp+0.6));Vm exactWindowDP(W9,Yz TL*0.25,Zp+0.45)Ll W9.Xb>B){Hh(W9,Vd,7,1,1e10,TL*0.2)Yy Jn=0;Jn<8&&W9.Xb>B&&Zp<TL*0.18;++Jn)mergeChains(W9
,Vd,0,N,1e6)Yy restart=0;W9.Xb>B&&Zp<TL*0.96;++restart){Zq attempt=W9;if(restart%3==1){Zi Z4&p=Q5[Zv(Q5 Yj)].Xv;if(X2(p))attempt.W2 p);}budgetPhase(attempt,Vd,Yz TL*0.96,Zp+TL*0.065)Ll attempt.Xb<W9.Xb)W9=Lq(attempt)Zs W9.Xb>B)Hh(W9,Vd,7,1+Zv(5),1e10,TL*0.96);}}Yw(W9);{Zc mobility=0;U7)mobility+=hi[i]-lo[i]Vk cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;anneal(W9,Vd,TL*(N<50?.962:cutoff),.7);W9=Ue?W9:Kk;if(N>=50&&!Ue W4 tm=Zp Zs Ho)net.solve(W9,Yz TL*.945,tm+TL*0.05));buildNetEdges()Vk preBF=Wa;Ze Band w;w.apply(W9,Vd,TL*.98)Zs Ho&&Wa>preBF+Wk&&Zp<TL*.990){W9=Kk;net.solve(W9,Yz TL*.992,Zp+TL*0.015),Xi 0,Ho-960));}}}Zq s=Ue?W9:Kk;polish(s,TL*0.994)Zs!Ue&&Zp<TL){s=Kk;polish(s,TL);}}Qx&out=Ue?W9.p:Kk.p;string buf Qj){buf+=to_string(out[mirrored?Hm-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;}
