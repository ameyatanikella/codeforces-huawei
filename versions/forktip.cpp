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
static double elapsed(){double wall=chrono::duration<double>(chrono::steady_clock::now()-T_START).count();if(!CPU_BUDGET)return wall;static double lastWall=-1.0,lastCPU=0.0;if(wall-lastWall>0.005){double c=processCPU();lastCPU=c>=0.0?c:wall;lastWall=wall;}static double used=0.;used=max(used,lastCPU+(wall-lastWall));return max(used,wall*(4.75/5.8));}
#else
static double elapsed(){double wall=chrono::duration<double>(chrono::steady_clock::now()-T_START).count();if(!CPU_BUDGET)return wall;double cpu=double(clock()-CPU_START)/CLOCKS_PER_SEC;return max(cpu,wall*(4.75/4.82));}
#endif
#define Za double
#define Zb for(int
#define Zc int
#define Zd return
#define Ze static
#define Zf )continue;
#define Zg vector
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
#define Zy price
#define Zz deadline
#define Z0 pressure
#define Z1 unsigned
#define Z2 range
#define Z3 auto
#define Z4 best
#define Z5 s.p
#define Z6 Zb v=0;v<N;
#define Z7 Ze inline
#define Z8 Zg<Zc
#define Z9 numeric_limits<Za>::infinity()
#define Ya ){Zc
#define Yb Zb i=0;i
#define Yc Zd Zt
#define Yd Ze void
#define Ye Zb u=0;u<N;u++)
#define Yf Zb u=0;u<N;u++
#define Yg Zl,Zi Move&m
#define Yh s.pos
#define Yi .size()
#define Yj [505]
#define Yk s.invQG
#define Yl begin()
#define Ym offerBest(s);
#define Yn Zb k=0;k
#define Yo s.PO
#define Yp Zb u=0;u<N;
#define Yq Zd true;
#define Yr struct
#define Ys bool
#define Yt void
#define Yu s.PP
#define Yv offerBest
#define Yw width
#define Yx Zi Zl
#define Yy ;Zb
#define Yz min(
#define Y0 else if(
#define Y1 count
#define Y2 precedenceBlock(s
#define Y3 (Zc a,Zc b)
#define Y4 next
#define Y5 prefix
#define Y6 while(IN[IP]>='0'&&IN[IP]<=
#define Y7 while(
#define Y8 sizeof(Zc)
#define Y9 ;Zc
#define Xa ){if(
#define Xb cost
#define Xc Zo::distance
#define Xd right
#define Xe empty()
#define Xf break;
#define Xg Ya a=m.a,b=m.b,c
#define Xh max(
#define Xi recent
#define Xj impossible
#define Xk 524287)
#define Xl INV_B
#define Xm __builtin_ctzll
#define Xn value
#define Xo distance
#define Xp diff
#define Xq mainPass
#define Xr __builtin_ctz
#define Xs readInt()
#define Xt second
#define Xu weight
#define Xv [&](Zc
#define Xw start
#define Xx front
#define Xy last
#define Xz left
#define X0 Z5[k]
#define X1 validOrder
#define X2 side
#define X3 fraction
#define X4 Zf Zc
#define X5 m.type
#define X6 Zb j=0;j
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
#define Vh scale
#define Vi Ze Za
#define Vj ;Za
#define Vk Ze Zc
#define Vl else
#define Vm }if(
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
#define V0 1.0/Xh 1.0,Qsum+
#define V1 fullCost(p)
#define V2 1.0
#define V3 slope
#define V4 Zi Zc
#define V5 Zg<char>
#define V6 -0.002*rv
#define V7 pred
#define V8 coalFwd
#define V9 Zb k
#define Ua constexpr Zc
#define Ub x=Z5[a],y=Z5
#define Uc m.c
#define Ud Z6 v++)if
#define Ue BEST.p.Xe
#define Uf Yb<N;i++
#define Ug Yy a=0;a<N;
#define Uh Move
#define Ui a=0;a
#define Uj deltaF(s,m
#define Uk (IN[IP++]-'0')
#define Ul clamp(
#define Um considerRoute(s,p)
#define Un dGi;s.Ei+=m.dEi;s.syncGE(
#define Uo coalBwd
#define Up units
#define Uq chain
#define Ur Z6++v
#define Us m.a
#define Ut Za Zy,Za Z0
#define Uu Yo[b]-Yo[a]
#define Uv .001+38*Yz.01,Yk)
#define Uw frac
#define Ux s.at
#define Uy Z5[i
#define Uz Yu[b]-Yu[a]
#define U0 accepted
#define U1 r.Z2
#define U2 IN[IP]==
#define U3 v:succ[u]
#define U4 resize
#define U5 bits
#define U6 BEST_F
#define U7 invT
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
#define Wi key
#define Wj carry
#define Wk feasibleSamples
#define Wl Z7 Ys
#define Wm Zf Za
#define Wn (Zc)
#define Wo V9=a;k<b;k++
#define Wp deltaBlock(s,m)
#define Wq Vx+O[v]*POUT[v]
#define Wr len
#define Ws ;}Zc
#define Wt pos
#define Wu depth
#define Wv BADN
#define Ww cells
#define Wx first
#define Wy size
#define Wz init(
#define W0 >>32)
#define W1 assign(N
#define W2 k+1]
#define W3 Zc v){Zd
#define W4 Yb<N;++i
#define W5 Xb+=m.dC;s.Gi+=m.Un)
#define W6 cur
#define W7 rebuild
#define W8 freeAll
#define W9 prevDepth
#define Qa costPrice
#define Qb incumbent
#define Qc candidate
#define Qd 1ULL<<
#define Qe .jobs
#define Qf ){Za
#define Qg Vd.uni()
#define Qh ;Yn<N;k++
#define Qi rank
#define Qj row
#define Qk swap
#define Ql prev
#define Qm hi[u]
#define Qn end()
#define Qo memcpy
#define Qp coverBound
#define Qq val
#define Qr parent
#define Qs __builtin_popcount
#define Qt Ya u
#define Qu Zi Z8>
#define Qw win.Ve
#define Qx a,b)
#define Qy ;memmove(p
#define Qz =0;Zb
#define Q0 cutoff=Xh 0.,ans.Wi-noise)-center
#define Q1 solveLinear(V3,Zy)Zr p.Xe)Xf ll c
#define Q2 repairToward
#define Q3 seeds
#define Q4 alpha
#define Q5 prior
#define Q6 feasibleMove
#define Q7 from
#define Q8 shift
#define Q9 dueOrder
#define Ja layer
#define Jb selected
#define Jc m.dGi
#define Jd Zc((
#define Je m.dEi
#define Jf Xi.Y1
#define Jg u,v)
#define Jh need[v]
#define Ji solveLinear=[&](Za V3,Za Zy)->Z8
#define Jj >>19)
#define Jk prepareIncoming()
#define Jl edgeScale
#define Jm coin
#define Jn span
#define Jo available
#define Jp mustFresh
#define Jq nxtL
#define Jr Ya v
#define Js makeCandidates()
#define Jt Z5.data()
#define Ju s,Vd,m
#define Jv Zp>=Zz)Zd
#define Jw refreshValues(s);refreshBad(s)
#define Jx v=0;Y6'9')v=v*10
#define Jy x=Z5[p1],y=Z5[p2
#define Jz Yg Xg=m.j,d=Uc+1
#define J0 bestV
#define J1 PREFN
#define J2 nth_element
#define J3 short
#define J4 netEdgeFreq
#define J5 netStrength
#define J6 job
#define J7 Ze Z8
#define J8 Ze Ys
#define J9 Zi Yg
#define Ka Zi{Zd
#define Kb m.b
#define Kc lo[u]
#define Kd s,m)
#define Ke r.Y4()
#define Kf Zj Zx i=0;i
#define Kg ;Zi Zk M=0x1FFFFu;Jc=Jd n1&M)
#define Kh 56&15)<activeP&&na)u=active[(
#define Ki .001
#define Kj BEST
#define Kk Mask
#define Kl m.dC
#define Km p[k]
#define Kn O[v]
#define Ko Yh[u]
#define Kp y==x||y==x+1)Yc
#define Kq Y3{Zd(a<0||b<0)
#define Kr changed
#define Ks .000002
#define Kt ranking
#define Ku choices
#define Kv scheduleBy(
#define Kw (Zk)
#define Kx Zn v)
#define Ky Zl,Zo&w
#define Kz Xi.Y4[u][
#define K0 Zy=Yz 1e6,Zy*2.5+0.5);Y0 Zy
#define K1 succ
#define K2 flow
#define K3 remCount
#define K4 lambda
#define K5 precedenceSwap
#define K6 credit
#define K7 gain
#define K8 trace
#define K9 high
#define Ha unit
#define Hb generation
#define Hc minbin
#define Hd improved
#define He costWeight
#define Hf frontierSearch
#define Hg true;
#define Hh Za Zz
#define Hi ~0ULL
#define Hj back()
#define Hk N-1
#define Hl template<class
#define Hm Xq&&Zu
#define Hn N;++k
#define Ho crossed[u]
#define Hp bitOf[k]
#define Hq pair<Zc,Zc
#define Hr b=0;b
#define Hs temp+(b-a)
#define Ht Ya p1=Us,p2=Uc
#define Hu Uh m Zr!propose(Ju)Wm d=Uj
#define Hv Za)Gi*0.001;E=(Za)Ei*0.001
Yr RNG{Zw s;explicit RNG(Zw x):s(x?x:88172645463325252ULL){}Zw Y4(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Za uni(){Zd(Y4()>>11)*(V2/9007199254740992.0)Ws Z2(Zc n){Zd Wn(((Y4()W0*(Zw)Kw n)W0;}};Ze Zi char*envs(Zi char*k,Zi char*d){Zi char*v=getenv(k);Zd v?v:d;}Ze V5 IN;Ze Zx IP=0;Yd readAll(){IN.U4(1<<22);Zx Wr=0 Zj;;Xa Wr==IN Yi)IN.U4(IN Yi*2);Zx r=fread(IN.data()+Wr,1,IN Yi-Wr,stdin)Zr r==0)Xf Wr+=r;}IN.U4(Wr);IN.Zn 0);}Yd skipWs(){Y7 IN[IP]&&(U2' '||U2'\n'||U2'\r'||U2'\t'||U2'\v'||U2'\f'))IP++;}Ze ll Xs{skipWs();ll Jx+Uk;Zd v;}Ze Zk readMilli(){skipWs();Zk Jx+Kw Uk;v*=1000;if(U2'.'){IP++;Zk Vh=100;Y6'9'){v+=Vh*Kw Uk;Vh/=10;}}Zd v;}Vi readReal(){skipWs()Vj Jx+Uk Zr U2'.'){IP++Vj f=0.1;Y6'9'){v+=Uk*f;f*=0.1;}}Zd v;}Vk N;Ze ll L0,B;Ze Zg<Za>Qv;Ze Zg<ll>O,PIN,POUT;Ze Zg<Zk>SR;Ze Zg<Z8>>K1,V7;J7>lo,hi;Vi Qsum,U;Z7 Zk sr Kq?0u:SR[Zq)a*N+b];}Z7 Za sv Kq?0.0:(Za)(SR[Zq)a*N+b]&0x1FFFFu)*0.001;}Z7 Za rv Kq?0.0:(Za)(SR[Zq)a*N+b]Vs*0.001;}Z7 Za logq(Za G){Zd U==0?0.0:log(Xh Qsum+G,Wg));}Vi Xl=V2;Z7 Za dlogqFast(Za G,Za invQG,Za dG Xa U==0)Zd 0.0;if(invQG>V2||Qsum+G+dG<V2)Zd logq(G+dG)-logq(G)Vj x=dG*invQG;if(x>=0.05||x<=-0.05)Zd logq(G+dG)-logq(G);Zd x*(V2-x*(0.5-x*(V2/3.0-x*0.25)));}Z7 Za fastAccept(Za z Qf zc=z>-20.0?z:-20.0;zc=zc<0.0?zc:0.0;int32_t U5=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Qo(&r,&U5,sizeof r)Vj v=z>-20.0?(Za)r:0.0;Zd z>=0.0?V2:v;}J8 mirrored;Ze ll anchorCost;Ze ll fullCost(Qu&p){ll ctx=0,c=anchorCost;Zb a:p){c+=PIN[a]*ctx;ctx+=O[a];}Zd c;}Yd fullGEi(Qu&p,ll&Gi,ll&Ei){Gi=Ei=0;Yn+1<N;k++){Zk v=SR[Zq)Km*N+p[W2];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Yd fullGE(Qu&p,Za&G,Za&E){ll Gi,Ei;fullGEi(p,Gi,Ei);G=(Hv;}Vi scoreF(Qu&p Qf G,E;fullGE(p,G,E);Zd logq(G)-(Za)V1/(Za)B-0.002*E;}J8 X1(Qu&p Xa(Zc)p Yi!=N)Yc Z8>Wt(N,-1)Qh Xa Km<0||Km>=N||Wt[Km]!=-1)Yc Wt[Km]=k;}Ye{if(Wt[u]<Kc||Wt[u]>Qm)Yc Zb U3)if(Wt[u]>=Wt[v])Yc}Yq}Yr Data{Zc o,p;X7 e,l;};Ze Data data0 Yj;J7>topo;Vk ANC_W=0;Ze Zg<Zw>ANC_BS,DESC_BS;Wl isAnc Y3{Zd(ANC_BS[Zq)a*ANC_W+(b>>6)]>>(b&63))&1ULL;}Wl hasInter Y3{Zi Zw*da=&DESC_BS[Zq)a*ANC_W],*ab=&ANC_BS[Zq)b*ANC_W]Yy w=0;w<ANC_W;++w)if(da[w]&ab[w])Yq Yc}Wl canBeAdj Y3{Zd a!=b&&!isAnc(Qx&&Xh lo[a]+1,lo[b])<=Yz hi[a]+1,hi[b])&&!hasInter(Qx;}Yd propagateWindows(){Z8>indeg(N,0);Ye Zb U3)indeg[v]++;topo.clear();Z8>st;Ye if(!indeg[u])st.Zn u);Y7!st.Xe Qt=st.Hj;st.pop_back();topo.Zn u)Yy U3)if(--indeg[v]==0)st.Kx Ws W=(N+63)/64;ANC_W=W;Zg<Zw>desc(Zq)N*W,0),anc(Zq)N*W,0)Yy i=Hk;i>=0;i--Qt=topo[i]Yy U3){desc[Zq)u*W+v/64]|=Qd(v%64)Yy w=0;w<W;w++)desc[Zq)u*W+w]|=desc[Zq)v*W+w];}}Uf Jr=topo[i]Yy u:Vz){anc[Zq)v*W+u/64]|=Qd(u%64)Yy w=0;w<W;w++)anc[Zq)v*W+w]|=anc[Zq)u*W+w];}}ANC_BS=anc;DESC_BS=desc;Z3 members=[&](Zi Zg<Zw>&bs,Zc u){Z8>out;Zb w=0;w<W;w++){Zw x=bs[Zq)u*W+w];Y7 x Ya b=Xm(x);out.Zn w*64+b);x&=x-1;}}Zd out;}Yy round=0;round<4;round++){Ys Kr=Zt Zb i=Hk;i>=0;i--Qt=topo[i];Z8>d=members(desc,u)Zr d.Xe Zf Z8>hs;Zb v:d)hs.Zn Vt);sort(hs.Yl,hs.Qn)Y9 Z4=Qm Zj Zx k=0;k<hs Yi;k++)Z4=Yz Z4,hs[k]-Wn(k+1))Zr Z4<Qm){Qm=Z4;Kr=Hg}}Uf Jr=topo[i];Z8>a=members(anc,v)Zr a.Xe Zf Z8>ls;Zb u:a)ls.Zn Kc);sort(ls.rbegin(),ls.rend())Y9 Z4=Vw Zj Zx k=0;k<ls Yi;k++)Z4=Xh Z4,ls[k]+Wn(k+1))Zr Z4>Vw){Vw=Z4;Kr=Hg}Vm!Kr)Xf}}J8 edfFrom(Zi V5&placed,Zc Xw,Z8>*out=nullptr){Z8>indeg(N,0);Ye if(!placed[u])Zb U3)indeg[v]++;Zg<Z8>>bucket(N+1);priority_queue<Hq>,Zg<Hq>>,greater<Hq>>>ready;Z3 release=Xv v,Zc k Xa Vw<=k)ready.push({Vt,v});Vl bucket[Vw].Kx;};Ye if(!placed[u]&&indeg
[u]==0)release(u,Xw)Yy k=Xw;k<N;k++){Zb v:bucket[k])ready.push({Vt,v});bucket[k].clear()Zr ready.Xe)Yc Z3[h,v]=ready.top();ready.pop()Zr h<k)Yc if(out)out->Kx Yy w:K1[v])if(--indeg[w]==0)release(w,k+1);}Yq}Hl Priority,class OnPick>J7>listSchedule(Priority priority,OnPick onPick){Z8>incoming(N),due(N),Wh;V5 placed(N);Ur){incoming[v]=Vz Yi;++due[Vt];}Yn<Hn Ya Y1=0,cut=k Zj;cut<N;++cut){Y1+=due[cut]Zr Y1>=cut-k+1)Xf}Zc Z4=-1,Xy=k?Wh.Hj:-1;Za Xn=-Z9;Ur Xa placed[v]||incoming[v]||Vw>k||Vt>cut||Vt<k Wm x=priority(Xy,v)Zr x>Xn){Z4=v;Xn=x;}Vm Z4<0)Zd{};Wh.Zn Z4);placed[Z4]=1;--due[hi[Z4]]Yy v:K1[Z4])--incoming[v];onPick(Z4);}Zd Wh;}J7>Kv Zi function<Za(Zc,Zc)>&priority){Zd listSchedule(priority,[]Wn{});}J7>Q2(Qu&desired){Z8>Qi(N)Qh)Qi[desired[k]]=k;Zd Kv Xv,W3-(Za)Qi[v];});}Vi QG_EST=V2;Z7 Za wEdge Y3{Zd sv(Qx-0.002*QG_EST*rv(Qx;}Vi Vu(W3 Kn==0?1e18:(Za)Vx/(Za)Kn;}Yr Dinic{Yr E{Zc to;Za cap;Zc rev;};Zg<Zg<E>>g;Z8>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Yt add(Zc a,Zc b,Za c){g[a].Zn{b,c,Wn g[b]Yi});g[b].Zn{a,0,Wn g[a]Yi-1});}Ys bfs(Zc s,Zc t){fill(lvl.Yl,lvl.Qn,-1);lvl[s]=0;Z8>q{s}Kf<q Yi;i++)for(Z3&e:g[q[i]])if(e.cap>Wg&&lvl[e.to]<0){lvl[e.to]=lvl[q[i]]+1;q.Zn e.to);}Zd lvl[t]>=0;}Za dfs(Zc v,Zc t,Za f Xa v==t)Zd f;Zb&i=it[v];i<Wn g[v]Yi;i++){E&e=g[v][i]Zr e.cap>Wg&&lvl[e.to]==lvl[v]+1 Qf d=dfs(e.to,t,Yz f,e.cap))Zr d>Wg){e.cap-=d;g[e.to][e.rev].cap+=d;Zd d;}}}Zd 0;}Za K2(Zc s,Zc t Qf f=0;Y7 bfs(s,t)){fill(it.Yl,it.Qn,0);Y7 Za d=dfs(s,t,1e300))f+=d;}Zd f;}V5 sourceSide(Zc s){V5 seen(g Yi,0);Z8>q{s};seen[s]=1 Kf<q Yi;i++)for(Z3&e:g[q[i]])if(e.cap>Wg&&!seen[e.to]){seen[e.to]=1;q.Zn e.to);}Zd seen;}};J7>smithWithin(Zi V5&inSet){Z8>Xz(N,0);Ud(inSet[v])Zb u:Vz)if(inSet[u])Xz[v]++;priority_queue<pair<Za,Zc>>pq;Ud(inSet[v]&&!Xz[v])pq.push({Vu(v),-v});Z8>out;Y7!pq.Xe Jr=-pq.top().Xt;pq.pop();out.Kx Yy w:K1[v])if(inSet[w]&&--Xz[w]==0)pq.push({Vu(w),-w});}Zd out;}J7>sidneyOrder(Hh){V5 rem(N,1)Y9 K3=N;Z8>out;Y7 K3>0&&Zp<Zz){Z8>avail;Ud(rem[v]){Ys ok=Hg Zb u:Vz)if(rem[u]){ok=Zt Xf}if(ok)avail.Kx Ws zero=-1;Zb v:avail)if(Kn==0){zero=v;Xf}if(zero>=0){out.Zn zero);rem[zero]=0;K3--;Zh}Zc J0=avail[0]Yy v:avail)if(Vu(v)>Vu(J0))J0=v;V5 A(N,0);A[J0]=1;Za K4=Vu(J0),Vh=1;Ud(rem[v])Vh+=Vx+K4*Kn Yy iter=0;iter<40;iter++Ya s=N,t=N+1;Dinic d(N+2)Vj Wt=0;Ud(rem[v]Qf w=Vx-K4*Kn Zr w>0){d.add(s,v,w);Wt+=w;}Y0 w<0)d.add(v,t,-w)Yy u:Vz)if(rem[u])d.add(v,u,1e300);}Za f=d.K2(s,t)Zr Wt-f<=1e-9*Vh)Xf V5 X2=d.sourceSide(s),C(N,0)Vj sp=0,so=0;Zc cnt=0;Ud(rem[v]&&X2[v]){C[v]=1;sp+=Vx;so+=Kn;cnt++;Vm!cnt||so<=0)Xf Za nl=sp/so;if(nl<=K4*(1+Wg))Xf K4=nl;A=C;}Z8>part=smithWithin(A)Yy v:part){out.Kx;rem[v]=0;K3--;}Vm K3>0)Zb v:smithWithin(rem))out.Kx;Zd out;}Yd jointSeeds(Zg<pair<string,Z8>>>&Q3,Va,Hh){Zg<ll>extra(N*N),initial(N);Yp++u)Ur){ll inversion=Xh 0LL,Kn*PIN[u]-O[u]*Vx);extra[u*N+v]=inversion;initial[v]+=inversion;}Vb prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zj Za Zy:prices Xa Zp>Zz)Xf Z3 loss=initial;Z3 Xn=Xv Xy,W3 wEdge(Xy,v)/QG_EST-Zy*Za(loss[v])/B+0.04*Qg/N;};Z3 picked=Xv u){Ur)loss[v]-=extra[u*N+v];};Z3 Wh=listSchedule(Xn,picked)Zr X1(Wh))Q3.Zn{"joint",std::move(Wh)});}}J7>assignment(Zi Zg<Za>&w,Zc n,Za sign){Vb INF=Z9;Zg<Za>u(n+1,0),v(n+1,0),minv(n+1);Z8>p(n+1,0),way(n+1,0);V5 used(n+1)Yy i=1;i<=n;i++){p[0]=i;Zc j0=0;fill(minv.Yl,minv.Qn,INF);fill(used.Yl,used.Qn,0);do{used[j0]=1;Zc i0=p[j0],j1=0;Za Vn=INF;Vb*Qj=&w[Zq)(i0-1)*n]Yy j=1;j<=n;j++)if(!used[j]Qf W6
=sign*Qj[j-1]-u[i0]-v[j]Zr W6<minv[j]){minv[j]=W6;way[j]=j0;Vm minv[j]<Vn){Vn=minv[j];j1=j;}}X6<=n;j++)if(used[j]){u[p[j]]+=Vn;v[j]-=Vn;}Vl minv[j]-=Vn;j0=j1;}Y7 p[j0]!=0);do{Zc j1=way[j0];p[j0]=p[j1];j0=j1;}Y7 j0);}Zd p;}J7>cycleCoverPath(Za&Qp Ya n=N+1;Vb FORBID=-1e7;Zg<Za>w(Zq)n*n,FORBID)Ug a++)Zb Hr<N;b++Xa!canBeAdj(Qx Zf w[Zq)a*n+b]=wEdge(Qx;}Z6 v++Xa Vw==0)w[Zq)N*n+v]=0;if(Vt==Hk)w[Zq)v*n+N]=0;}Z3 p=assignment(w,n,-1);Z8>nxt(n)Yy j=1;j<=n;j++)nxt[p[j]-1]=j-1;Qp Qz Ui<n;a++)Qp+=w[Zq)a*n+nxt[a]];Z8>cyc(n,-1);Z3 label=[&](){fill(cyc.Yl,cyc.Qn,-1)Y9 c Qz s=0;s<n;s++)if(cyc[s]<0 Ya x=s;Y7 cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;}Zd c;}Y9 ncyc=label();Y7 ncyc>1 Qf Z4=-Z9;Zc ba=-1,bb=-1;Zb Ui<n;a++Qf wa=w[Zq)a*n+nxt[a]]Yy b=a+1;b<n;b++)if(cyc[a]!=cyc[b]Qf g=w[Zq)a*n+nxt[b]]+w[Zq)b*n+nxt[a]]-wa-w[Zq)b*n+nxt[b]]Zr g>Z4){Z4=g;ba=a;bb=b;}}}Qk(nxt[ba],nxt[bb]);ncyc=label();}Z8>path;Zb x=nxt[N];x!=N;x=nxt[x])path.Zn x);Zd path;}Yr Zs{Z8>p,Wt;Zg<ll>PO,PP;ll Xb=0,Gi=0,Ei=0;Za G=0,E=0,invQG=V2;Yt syncGE(){G=(Hv;invQG=(Qsum+G>=V2)?(V2/(Qsum+G)):2.0;}Yt Wz Qu&perm){p=perm;Wt.W1,0);PO.W1+1,0);PP.W1+1,0);W7(0,Hk);Xb=V1;fullGEi(p,Gi,Ei);syncGE();}Yt W7(Zc a,Zc c){V9=a;k<=c;k++){Wt[Km]=k;PO[W2=PO[k]+O[Km];PP[W2=PP[k]+PIN[Km];}}Za F()Ka logq(G)-(Za)Xb*Xl-0.002*E Ws at(Zc k)Ka(k<0||k>=N)?-1:Km;}};Yr Uh{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z7 Yt deltaBlock(Yx,Uh&m Xg=Uc;Zc pa=Ux(a-1),x1=Z5[a],xb=Z5[b-1],y1=Z5[b],yc=Z5[c],nc=Ux(c+1);Zk o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Kg+(n2&M)+(n3&M))-Jd o1&M)+(o2&M)+(o3&M));Je=Jd n1 Vs+(n2 Vs+(n3 Vs)-Jd o1 Vs+(o2 Vs+(o3 Vs);ll OA=Uu,PA=Uz,OB=Yo[c+1]-Yo[b],PB=Yu[c+1]-Yu[b];Kl=OB*PA-OA*PB;}Wl precedenceBlock(J9 Xg=Uc,lenA=b-a,lenB=c-b+1;if(lenA<=lenB){Wo)Zb y:K1[X0]Ya q=Yh[y]Zr q>=b&&q<=c)Yc}}Vl{V9=b;k<=c;k++)Zb x:V7[X0]Ya q=Yh[x]Zr q>=a&&q<b)Yc}}Yq}Wl feasibleBlock(J9 Xg=Uc,lenA=b-a,lenB=c-b+1;Wo)if(k+lenB>hi[X0])Yc V9=b;k<=c;k++)if(k-lenA<lo[X0])Yc Zd Y2,m);}Z7 Yt applyBlock(Yg Ya*p=Jt+Us,x=Kb-Us,y=Uc+1-Kb,t Yj Zr x<y){Qo(t,p,Y8*x)Qy,p+x,Y8*y);Qo(p+y,t,Y8*x);}Vl{Qo(t,p+x,Y8*y)Qy+y,p,Y8*x);Qo(p,t,Y8*y);}s.W7(Us,Uc);}Z7 Yt deltaSwap(Yx,Uh&m Ht;Zc Jy],a=Ux(p1-1),b=Z5[p1+1],c=Z5[p2-1],d=Ux(p2+1);Zk o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Kg+(n2&M)+(n3&M)+(n4&M))-Jd o1&M)+(o2&M)+(o3&M)+(o4&M));Je=Jd n1 Vs+(n2 Vs+(n3 Vs+(n4 Vs)-Jd o1 Vs+(o2 Vs+(o3 Vs+(o4 Vs);ll OM=Yo[p2]-Yo[p1+1],PM=Yu[p2]-Yu[p1+1];Kl=(O[y]-O[x])*PM+O[y]*PIN[x]+OM*PIN[x]-O[x]*PIN[y]-OM*PIN[y];}Wl K5(J9 Ht,Jy]Yy z:K1[x]Ya q=Yh[z]Zr q>p1&&q<=p2)Yc}Zb z:V7[y]Ya q=Yh[z]Zr q>=p1&&q<p2)Yc}Yq}Wl feasibleSwap(J9 Ht,Jy]Zr hi[x]<p2||lo[y]>p1)Yc Zd K5(Kd;}Z7 Yt applySwap(Yg){Qk(Z5[Us],Z5[Uc]);s.W7(Us,Uc);}Z7 Zc pickDist(Va Xa N<=1)Zd 1;Zw r=Vc;Zk hi32=Kw(r W0,lo32=Kw r;Zc lim=(lo32<3435973837u)?Yz Hk,12):(Hk);Zd 1+Wn(((Zw)hi32*Kw lim)W0;}Ze Zg<Z8>>X8;J7>PREF,J1;Vi res Yj,bid Yj,Xu Yj Yj,Q4,bPrice,gammaX;Vk Wu;Vi tax Yj Yj,toll;Ze ll prof Yj Yj;Vk lowP Yj,highP Yj;Yd slotPrices(){Yf Ya l=0,n=0;ll a Yj;Ud(u!=v Xa isAnc(Jg||Vt<=Kc)++l;Y0!isAnc(v,u)&&Vw<Qm)a[n++]=Kn*PIN[u]-O[u]*Vx;}sort(a,a+n);ll*p=prof[u];p[l]=0;Yn<n;++k)p[l+W2=p[l+k]+a[k]Y9 x=lowP[u]=Xh l,Kc),y=highP[u]=Yz l+n,Qm);ll base=*min_element(p+x,p+y+1)Yy k=x;k<=y;k++)Km-=base;}Ye Z6 v++Ya l=Xh lowP[u],lowP[v]-1),r=Yz highP[u],highP[v]-1)Zr l>r){tax[Wf=1e5;Zh}Z3 f=Xv k){Zd prof[u][k]+prof[v][W2;};Y7 l<r Ya m=(l+r)/2;if(f(m+
1)<f(m))l=m+1;Vl r=m;}tax[Wf=Xl*f(l);}}Yd edgePrices(Za t){Q4=.72;bPrice=.55;gammaX=.48;Wu=4;Yp++u)Ur)Xu[Wf=canBeAdj(Jg?sv(Jg*t-.002*rv(Jg-toll*tax[Wf:-1e9;Zb pass=0;pass<Wu;++pass){W4 Qf Z4=-1e6,Xt=Z4;X6<N;++j Qf q=pass%2?Xu[j][i]-res[j]:Xu[i][j]-bid[j]Zr q>Z4)Xt=Z4,Z4=q;Y0 q>Xt)Xt=q;Vm Xt<-10)Xt=Z4<-10?0:Z4;Za&x=pass%2?bid[i]:res[i];x=.55*x+.45*(bPrice*Xt+(1-bPrice)*Z4);}}}Yd Js{X8.W1,{})Ug++a){Z3&Qj=X8[a]Yy Hr<N;++b)if(canBeAdj(Qx)Qj.Zn b)Y9 Y1=Yz 24,Zc(Qj Yi));partial_sort(Qj.Yl,Qj.Yl+Y1,Qj.Qn,Xv x,Zc y){Zd Xu[a][x]-Q4*bid[x]>Xu[a][y]-Q4*bid[y];});Qj.U4(Y1);}PREF.assign(Zq)N*24,0);J1.W1,0)Ug++a){J1[a]=Wn X8[a]Yi;copy(X8[a].Yl,X8[a].Qn,PREF.Yl+Zq)a*24);}}Yr LinkHistory{Zc Y4 Yj[16]Y9 Y1=0,slot=0;Yt save(Yx){W4)Y4[Uy]][slot]=Ux(i+1);slot=(slot+1)&15;Y1=Yz Y1+1,16);}};Ze LinkHistory Xi;Vk V8 Yj,Uo Yj;Vk trust Yj,active Yj,na;Vk rare,activeP;Vi conf,Q5;Yd updateCoalitions(Yx,Va Xa N<4)Zd;Vi ev Yj,tmp Yj;Yb+1<N;++i Ya a=Uy],b=Uy+1];ev[i]=sv(Qx*Yk V6(Qx Y9 freq=0;X6<Jf;j++)freq+=Xi.Y4[a][j]==b;trust[a]=freq;ev[i]+=conf*(Ki+40*Yk)*freq/16.;tmp[i]=ev[i];}na=0;trust[Z5.Hj]=0;X6<N;j++)if(trust[j]<rare)active[na++]=j;Zc qidx=((Hk)*58)/100;J2(tmp,tmp+qidx,tmp+(Hk))Vj thr=tmp[qidx]Y9 Xw=0;W4 Xa i+1==N||ev[i]<thr||i-Xw+1>=16||!Zv(16)){V9=Xw;k<=i;++k){V8[X0]=i-k+1;Uo[X0]=k-Xw+1;}Xw=i+1;}}}Vk BADA Yj,Wv=0;Vi BESTV Yj;Yd refreshBad(Yx){Ze pair<Za,Zc>Wi Yj;Zc n=0;Yn+1<Hn Ya a=X0,b=Z5[W2 Vj v=sv(Qx*Yk V6(Qx;Wi[n++]={v-Xh v,BESTV[a])-gammaX*bid[b],a};}Wv=Xh 1,Yz n,N/10));J2(Wi,Wi+Wv-1,Wi+n);Yb<Wv;++i)BADA[i]=Wi[i].Xt;}J8 propose(Yx,Va,Uh&m,Z1 Zu=0){Zw r0=Vc;Zk b0=Kw(r0 W0,b1=Kw r0;if(N>=5&&b0<(Zu?3650722201u:2018634629u)Ya x=Wn(((Zw)b1*Kw N)W0,y;{V4 xb=Yh[BADA[((b1>>16)*Kw Wv)>>16]],msk=-Wn((Wv!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}V4 px=Z5[x];Zi Zk cs=Yz Zu?Zu:24u,Kw J1[px]);Zw r1=Vc Y9 prefDir=0;if(Zu&&Jf>=4&&(r1 W0<1073741824u Jr=Xi.Y4[px][Zv(Jf)]Zr v<0)Yc y=Vy;}Y0!cs||Kw(r1 W0<687194767u)y=Wn(((Zw)Kw r1*Kw N)W0;Vl{Zk k1=1u+Kw(((Zw)Kw r1*cs)W0 Y9 entry=PREF[Zq)px*24+Zv(Wn k1)];y=Yh[entry&0xFFFF];prefDir=entry>>16;Vm Kp Zw r2=Vc Y9 glim=(Zu||Kw(r2 W0<2576980378u)?Yz 6,N):N;Zc gap=1+Wn(((Zw)Kw r2*Kw glim)W0;Zi Ys lt=x<y;Ys sd=(r2&1ULL)!=0;if(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zr Zu&&((r2>>42)&7ULL)<3ULL Ya clen=sd?V8[Z5[y]]:Uo[px];gap=clen Ws a1=sd?x+1:Xh 0,x-gap+1),b1p=sd?y:x+1,c1=sd?Yz Hk,y+gap-1):y-1;Zc b2=sd?Yz x,y+gap):Xh y+1,x-gap+1);X5=0;Us=lt?a1:y;Kb=lt?b1p:b2;Uc=lt?c1:x;Wp;Yq}if(N>=3&&b1<1073741824u Ya p1=Zv(N),d=1+pickDist(Vd),p2=p1+d;if(p2>=N)Yc X5=1;Us=p1;Uc=p2;Kb=-1;deltaSwap(Kd;Yq}Zk rl=Kw(Vc W0 Y9 Wr=1+(rl>=2362232013u)+(rl>=3435973837u)Zr rl>=3951369912u)Wr=4+Zv(5)Y9 d=pickDist(Vd),i=Zv(N);Zi Ys fw=(Vc&1ULL)!=0;X5=0;Us=fw?i:i-d;Kb=fw?i+Wr:i;Uc=fw?i+Wr+d-1:i+Wr-1;if(Us<0||Kb<=Us||Uc<Kb||Uc>=N)Yc Wp;Yq}Wl four(Yx,Va,Uh&m,Zc Yw,Zc bias){Zw r=Vc Y9 x=Zv(N),y Zr(r&7)<2&&Wv)x=Yh[BADA[Zv(Wv)]]Y9 u=Z5[x]Zr(r&24)&&J1[u])y=Yh[PREF[24*u+Zv(1+Zv(Yz 12,J1[u])))]Vp];Y0(r&32)&&Jf>=4 Jr=Kz Zv(Jf)]Zr v<0)Yc y=Vy;}Vl y=Zv(N)Zr Kp Zc a=Yz x+1,y),c=Xh x+1,y)Y9 p=1+Zv(Yw),q=1+Zv(Yw)Zr(r&192)==0)p=V8[Z5[y]],q=Uo[u]Zr((r>>12)&15)<(Z1)bias)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q;}Vl b=a+p,d=c+q;if(a<0||b>=c||d>N)Yc X5=2;Us=a;Kb=b;Uc=d-1;m.j=c;Z3 cross=Xv i,Zc j Ya x=Ux(i-1),y=Ux(j-1),v=Ux(i),w=Ux(j);Zk l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);Jc+=Jd t&Vg+(z&Vg)-Jd l&Vg+(h&Vg);Je+=Jd t Vs+(z Vs)-Jd l Vs+(h Vs);};cross(a,c);cross(b,d);Kl=(Yo[d]-Yo[b])
*(Yu[c]-Yu[a])-(Yu[d]-Yu[b])*(Yo[c]-Yo[a]);Yq}Wl fourPrec(Zi Jz;Wo)Zb v:K1[X0])if(Vy>=b&&Vy<d)Yc V9=c;k<d;k++)Zb v:V7[X0])if(Vy>=b&&Vy<c)Yc Yq}Wl fourFeas(Zi Jz;Wo)if(k+d-b>hi[X0])Yc V9=c;k<d;k++)if(k+a-c<lo[X0])Yc Zc step=d-c-(b-a)Zr step)V9=b;k<c;k++)if(k+step<lo[X0]||k+step>hi[X0])Yc Zd fourPrec(Kd;}Yd fourApply(Jz;Zc temp Yj;Z3 p=Jt;copy(p+a,p+b,temp);copy(p+c,p+d,Hs)Qy+a+(d-c),p+b,(c-b)*Y8);copy(temp,Hs,p+d-(b-a));copy(Hs,Hs+(d-c),p+a);s.W7(a,d-1);}Wl Q6(J9){Zd X5==2?fourFeas(Kd:X5==0?feasibleBlock(Kd:feasibleSwap(Kd;}Z7 Yt applyMove(Yg Xa X5==2)fourApply(Kd;Y0 X5==0)applyBlock(Kd;Vl applySwap(Kd;s.W5;}Z7 Za deltaF(J9,Zc phase,Za Zy=V2 Xa phase==0)Zd-(Za)Kl*Xl;Vb v=dlogqFast(s.G,Yk,(Za)Jc*0.001)-Zy*(Za)Kl*Xl-(Za)Je*2e-6;Zd(s.Xb+Kl>B&&Kl>0)?-Z9:v;}Vi estimateT0(Yx,Va,Zc phase Qf sum=0;Zc cnt Qz it=0;it<4000&&cnt<600;it++){Hu,phase)Zr d<0&&isfinite(d)){sum+=-d;cnt++;}}Zd cnt?(sum/cnt)/0.9:1e-6;}Ze Zs Kj;Vi U6=-Z9;Yd Yv(Yx Xa s.Xb>B)Zd;Za f=s.F()Zr f>U6){U6=f;Kj=s;}}Yd budgetPhase(Zl,Va,Hh){Zs cheapest=s;Za T0=estimateT0(s,Vd,0),T=T0,U7=V2/T,Xw=Zp Zj long it=0;s.Xb>B;it++Xa(it&255)==0 Qf t=Zp Zr t>Zz)Xf Za Uw=(t-Xw)/Xh 1e-9,Zz-Xw);T=T0*pow(1e-4,Uw);U7=V2/T;}Hu,0)Zr d<0&&Qg>=fastAccept(d*U7)Zf if(!Q6(Kd Zf Vq Zr s.Xb<cheapest.Xb)cheapest=s;}s=std::move(cheapest);}Yr Zo{Ze Ua X9=1000000;Ys W8=Zt Zc Ve=0,Y5 Yj={},D Yj,U8 Yj;alignas(32)X7 LOK[528],HIK[528],Xu[528];Yt adjust(Yx){Yn<Hn Ya&w=U8[X0];w=Ul w+(D[k]?2:-1),4,20);}Wz s);Yn<Hn)Y5[W2=Y5[k]+D[k];Ve=Y5[N];}Vk Xo(Zc v,Zc k){Zd Xh{0,Vw-k,k-Vt});}Yt refresh(Yx,Zc k Jr=X0;LOK[k]=Vw-k;HIK[k]=k-Vt;Xu[k]=U8[v];D[k]=Xu[k]*Xo(v,k);}Yt Wz Yx){Yn<Hn)refresh(s,k)Ws Vv(Zi Uh&m)Ka Ve?Y5[Uc+1]-Y5[Us]:0;}Hl Reject>Ys run(Zc Q7,Zc to,Zc sh,Zc&Xp,Reject&U9)Zi{Zb j0=Q7;j0<=to;j0+=16 Ya mx=0,sum=0;if(j0+15<=to){Zb j=j0;j<j0+16;j++Ya w=Xh 0,Xh LOK[j]-sh,HIK[j]+sh));mx=Xh mx,w);sum+=w*Xu[j];}}Vl{Zb j=j0;j<=to;j++Ya w=Xh 0,Xh LOK[j]-sh,HIK[j]+sh));mx=Xh mx,w);sum+=w*Xu[j];}Vm mx>8)Yc Xp+=sum;if(U9(Xp))Yc}Yq}Hl Reject>Zc Vn(J9,Zc old,Reject U9)Zi{if(W8)Zd 0;V4 a=Us,b=Kb,c=Uc;if(X5==2 Ya j=m.j,d=c+1,z=-old Zr!run(a,b-1,d-b,z,U9)||!run(j,c,a-j,z,U9)||!run(b,j-1,d-j-b+a,z,U9))Zd X9;Zd z;Vm X5 Ya Ub[c],u=Xo(x,c),v=Xo(y,a)Zr Xh Jg>8)Zd X9;Zd Xu[a]*u+Xu[c]*v-D[a]-D[c]Ws Xp=-old;if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)Zd X9 Zr!run(a,b-1,c-b+1,Xp,U9)||!run(b,c,a-b,Xp,U9))Zd X9;Zd Xp;}Yt update(J9,Zc Xp Xa W8)Zd;V4 was=Ve;Ve+=Xp;V4 a=Us,c=Uc;if(X5==1){refresh(s,a);refresh(s,c);}Vl V9=a;k<=c;++k)refresh(s,k)Zr Ve){V9=was?a:0;k<=(was?c:Hk);++k)Y5[W2=Y5[k]+D[k]Zr was&&Xp)V9=c+2;k<=N;k++)Y5[k]+=Xp;}}};Vi rent;Ze Vb blend=0.253,alive=1.29,valuePrice=1.16;Ze Vb drop=2.4;Yd rerank(Yx,Zc u Ya i=Ko,Y1=0;Za r=1./(Uv)Vj Wi[24],Vh=0.002+100.0*Yk;Zc*Qj=PREF.data()+24*u;Zb v:X8[u]Ya j=Vy,p=Ux(j-1)Vj join=sv(Jg*Yk V6(Jg,lost=sv(p,v)*Yk V6(p,v)Y9 dv=Xc(v,i+(i<j)),du=Xc(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yo[j]-Yo[i+1],pm=Yu[j]-Yu[i+1];dCv=Kn*pm-Vx*om;dCu=om*PIN[u]-pm*O[u];}Vl{ll om1=Yo[i+1]-Yo[j+1],pm1=Yu[i+1]-Yu[j+1],om2=Yo[i]-Yo[j],pm2=Yu[i]-Yu[j];dCv=om1*Vx-pm1*Kn;dCu=O[u]*pm2-PIN[u]*om2;}Za penV=Vh*Yz 0.5,0.06*dv)+Ul 0.65*Za(dCv)*Xl,-0.5*Vh,2.0*Vh)Vj penU=Vh*Yz 0.5,0.06*du)+Ul 0.65*Za(dCu)*Xl,-0.5*Vh,2.0*Vh)Y9 entry=((penV<=penU?2:1)<<16)|v;Za forgone=p<0?0:lost-res[p]Vj Xn=join-rent*tax[Wf-gammaX*forgone-(1-gammaX)*bid[v]*Q4-Yz penV,penU)-Vh*(0.25*abs(i-j)/N)Zr p>=0)Xn-=Q5*Vh*(trust[p]/16.0)Zr v==X8[u].Xx())Xn+=.35*Vh;Za z=join*r,reg=z-(bid
[v]+res[u])*r,di=abs(i+1-j),fee=r*tax[Wf Vj pu=dCu*(r*Xl),pv=dCv*(r*Xl)Vj place=Ul Yz pu+.1*du,pv+.1*dv),-1.,3.)Vj win=.29*Yz 8.,.2*Yz du,dv))-.74*Yz 1.,.2*du)-.54*Yz 1.,.2*dv)Vj fresh=1.9*z+3.02*reg-1.16*Xh 0.,reg)-1.18*forgone*r-1.37*Yz 1.,fee);fresh+=win-.4*Yz 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X8[u].Xx());fresh-=alive*(p>=0?trust[p]/16.:0.);fresh-=valuePrice*(.39*Ul pu,-1.,3.)+.25*Ul pv,-1.,3.)-.24*Ul Yz pu,pv),-1.,2.)+.71*place+.51*Ul place,0.,2.));Xn=(1.-blend)*Xn*(r*4.9)+blend*fresh-drop*(i+1==j)Y9 k=Y1++;Y7 k&&Wi[k-1]<Xn){Wi[k]=Wi[k-1];Qj[k]=Qj[k-1];--k;}Wi[k]=Xn;Qj[k]=entry;}}Vi initialExtraPrice(Yx Qf sum=0.0;Ur)sum+=abs(Za(Kn)*Yu[N]-Za(Vx)*Yo[N])*Xl;Zd Ul 0.003*N/(sum+0.1),0.45,4.0);}Vk tableQ Yj[32],slotsQ[25][32];Ze Zk Zm Yj Yj;Yd fillQ(Zc u,Z1 sh Ya cs=Yz sh,(Z1)J1[u]);Yb<32;++i Ya h=slotsQ[cs][i];tableQ[u][i]=cs?PREF[u*24+h]:u;}}Yd initQ(Z1 sh){Yb<=N;i++)Zm[i][N]=Zm[N][i]=0;V9=1;k<=24;++k Qf prob=0,g=0;Zc j Qz i=1;i<=k;++i)g+=V2/i;Yb<k;++i){prob+=g/k;g-=V2/(i+1);Y7 j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Yp++u){fillQ(u,sh);Ur)Zm[Wf=(sr(Jg&Vg+((sr(Jg Vs<<19);}}Vk oldP=2,GAP=6,coalP=3;Wl quick(Yx,Va,Uh&m){Zw r=Vc Y9 u=Jd Zw(Zk(r))*N)W0 Zr Zc(r>>Kh(r>>16 Vp)*na)>>16];Y0(r&3)==0&&Wv)u=BADA[((r>>16 Vp)*Wv)>>16]Y9 x=Ko,e=tableQ[u][(r>>35)&31]Y9 v=e Vp;if(Jd r>>47)&7)<oldP&&Jf>=4){v=Kz((r>>56)*Jf)>>8]Zr v<0)Yc e=v Ws y=Vy Zr Kp Ys Xz=x<y;Ys X2=((e>>16)&&((r>>40)&3))?Ys(e Vs:Ys(r>>42&1)Y9 gap=1+Jd(r>>50 Vp)*GAP)>>14)Zr Jd r>>43)&7)<coalP)gap=X2?V8[v]:Uo[u];{if(X2?(x+Zc(Xz)<Vw-8||x+Zc(Xz)>Vt+8):(y-Zc(Xz)<Kc-8||y-Zc(Xz)>Qm+8))Yc}Zc z=X2?y+gap:x+1-gap;Zc a=Us=Xz?Yz x+1,Xh 0,z)):y;Zc b=Kb=Xz?(X2?y:x+1):Yz x,Xh y+1,z))Y9 c=Xz?Xh y,Yz N,z)):x+1;Uc=c-1;Zc i=a?Z5[a-1]:N,j=Z5[b-1],k=Z5[c-1],A=Z5[a],D=Z5[b],C=c==N?N:Z5[c];Zk g=Zm[i][D]+Zm[j][C]+Zm[k][A],h=Zm[i][A]+Zm[j][D]+Zm[k][C];Jc=Zc(g&Xk-Zc(h&Xk;Je=Zc(g Jj-Zc(h Jj;Kl=(Yo[c]-Yo[b])*(Uz)-(Yu[c]-Yu[b])*(Uu);Yq}Vk crossed Yj[6],xc Yj,scan;Vi term,Jl;Ze X7 merit Yj Yj;Z7 Zc crossVal(Yx,Zc a,Zc c Qt=Z5[a-1],v=Z5[c-1],Ub[c];Zd merit[u][y]+merit[v][x]-merit[u][x]-merit[v][y];}Yd pairCuts(Yx,Zc u Ya a=Ko+1,n=0,k[6]Zr a<N)Zb z=0;z<J1[u];z++Ya b=Yh[PREF[24*u+z]Vp]Y9 d=abs(b-a)Zr!b||d<2 X4 v=Z5[b-1],Ub[b]Y9 A=Xc(x,b)+Xc(y,a)Y9 B=Xc(u,b-1)+Xc(v,a-1)Y9 g=crossVal(s,Qx-Zc(term*28000*(Za(d)/N+.16*Yz 9,Yz A,B))))Zr n>=6&&g<=k[5]X4 t=Yz n,5);Y7 t&&k[t-1]<g)k[t]=k[t-1],Ho[t]=Ho[t-1],--t;k[t]=g;Ho[t]=y;n=Yz 6,n+1);}xc[u]=n;}Wl braid(Yx,RNG&r,Uh&m,Zc Yw,Zc bias Qt=U1(N),x=Ko+1 Zr!xc[u]||x>=N)Yc Zc y=Yh[Ho[U1(1+U1(xc[u]))]]Zr x>y)Qk(x,y)Zr!x||x+1>=y)Yc Zc a=0,b=0,c=0,d=0;Za Z4=-1e99;X6<scan;j++){Zw w=Ke Y9 i=1+Jd(w W0*Yw)W0 Y9 k=(w&15)<(Z1)bias?i:1+Jd(w>>8 Vp)*Yw)>>16)Y9 A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zr!A||A<0||B>=C||D>=N X4 f=w&16?crossVal(s,A,C):crossVal(s,B,D);ll Xb=(Yo[D]-Yo[B])*(Yu[C]-Yu[A])-(Yu[D]-Yu[B])*(Yo[C]-Yo[A])Vj q=f-Xb*Jl;if(q>Z4)Z4=q,a=A,b=B,c=C,d=D,Kl=Xb;Vm!a)Yc X5=2;Us=a;Kb=b;Uc=d-1;m.j=c;Z3 add=Xv i,Zc j Ya x=Uy-1],y=Z5[j-1],v=Uy],w=Z5[j];Zk l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);Jc+=Jd t&Vg+(z&Vg)-Jd l&Vg+(h&Vg);Je+=Jd t Vs+(z Vs)-Jd l Vs+(h Vs);};add(a,c);add(b,d);Yq}Vi coins[4096];Vk multiK,nShift;Wl fan(Yx,RNG&r,Uh&m,Za U7,Za Zy,Za slack,Za&Wj){Zw a=Ke,b=Ke Y9 u=Jd Zw(Zk(a))*N)W0 Zr Zc(a>>Kh(a>>16 Vp)*na)>>16];Y0!(a&3)&&Wv)u=BADA[((a>>16 Vp)*Wv)>>16]Y9 i=Ko+1,e=tableQ[u][a>>35&31],v=e Vp;if(Zc(a>>46&7)<oldP&&Jf>=4){v=Kz(a>>56)*Jf>>8]Zr v<0)Yc e=v Ws j=Vy Zr i==j||i-1==j
)Yc Ys X2=e>>16&&(a>>40&3)?Ys(e Vs:Ys(a>>42&1)Zr X2?Xc(v,i-(i>j))>8:Xc(u,j-(i<=j))>8)Yc Zc x=i==N?N:Uy],y=!j?N:Z5[j-1];ll q=Yo[j]-Yo[i],p=Yu[j]-Yu[i]Vj P=Xl*Zy*p,Q=Xl*Zy*q;Zc gap=Zc(a>>43&7)<coalP?(X2?V8[v]:Uo[u]):1+Jd(a>>50)*nShift)>>14)Y9 mn=i<j?(X2?j+1:0):j+1,mx=i<j?(X2?N:i-1):i-1;if(mn>mx)Yc Zc k=X2?Yz mx,j+gap):Xh mn,i-gap);Zk l=Zm[Wf,h=Zm[u][x]+Zm[y][v];Vb Vh=Yk*Ki;Za th=1/U7,Z4=0;Zc kept=-1;Zb t=0;t<multiK;t++Ya w=k+(X2?t:-t)Zr w>mx||w<mn)w=X2?mn+t-1:mx-t+1;if(w<mn||w>mx)Xf Zc o=w?Z5[w-1]:N,d=w<N?Z5[w]:N;Zk ge=l+Zm[y][d]+Zm[o][x],old=h+Zm[o][d]Y9 dg=Zc(ge&Xk-Zc(old&Xk,dr=Zc(ge Jj-Zc(old Jj Vj Jm=coins[b&4095]*th;Za z=slack+dg*Vh-dr*2e-6-(Yo[w]-Yo[i])*P+(Yu[w]-Yu[i])*Q+Jm;if(z>Z4){Z4=z;Wj=Jm;kept=w;Jc=dg;Je=dr;Xf}b>>=12;Vm kept<0)Yc k=kept;Us=Yz{i,j,k});Uc=Xh{i,j,k})-1;Kb=i+j+k-Us-Uc-1;Kl=(Yo[k]-Yo[i])*p-(Yu[k]-Yu[i])*q;Yq}Vk maxBlock,extendC;J8 lift(Yg,Zo&w,Za Jm,Ut,RNG&r Xg=Uc+1;Ys Xd=b-a<c-b;if(Yz b-a,c-b)>4||c-a<3)Yc Zw keep[8]={};Z3&Qj=Xd?DESC_BS:ANC_BS;Z3 add=Xv v){Z3*p=&Qj[ANC_W*v]Yy z=0;z<ANC_W;z++)keep[z]|=p[z];}Y9 l=Xd?b:a,h=Xd?c:b;V9=Xd?a:b;k<(Xd?b:c);k++)add(X0)Y9 p Yj,t Yj,n=0,f=0;Ys spread=extendC&&U1(16)<extendC;Zc Ql=-1;Zb d=0;d<h-l;d++Ya k=Xd?l+d:h-d-1,x=X0;Ys force=keep[x>>6]>>(x&63)&1 Zr!force&&spread&&k==Ql){force=Hg add(x);Vm force Xa n>=maxBlock)Yc t[n++]=x;if(spread&&((Xd?V8[x]:Uo[x])>1))Ql=k+(Xd?1:-1);}Vl p[a+f++]=x;Vm!n||!f)Yc if(Xd){copy(Z5.Yl+a,Z5.Yl+b,p+a+f);copy(t,t+n,p+c-n);}Vl{reverse(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);copy(Z5.Yl+b,Z5.Yl+c,p+a+n)Ws dg=0,de=0,Vn=-w.Vv(m),u=Ux(a-1),v=u;ll po=Yo[a],dc Qz i=a;i<=c;i++Ya x=i==c?Ux(c):p[i],y=Ux(i);Zk j=sr(u,x),k=sr(v,y);dg+=Zc(j&Vg-Zc(k&Vg;de+=Zc(j Vs-Zc(k Vs;u=x;v=y;if(i==c)Xf Zc d=Xc(x,i)Zr d>8)Yc Vn+=d*w.U8[x];dc+=(po-Yo[Yh[x]])*PIN[x];po+=O[x];Vm s.Xb+dc>B||dg*Ki*Yk-de*2e-6-Zy*dc*Xl+Jm<=Z0*Vn)Yc copy(p+a,p+c,Z5.Yl+a);s.W7(a,c-1);s.Xb+=dc;s.Gi+=dg;s.Ei+=de;s.syncGE();w.update(s,m,Vn);Yq}Vi shock[65536],therm,baseNoise;Vk lenG,keepG;J8 heatBath(Yx,RNG&r,Uh&m,Za U7,Ut,Za&Wj Ya a=(Wv&&U1(4)==0)?(Yh[BADA[U1(Wv)]]+1)%N:U1(N)Y9 Wr=Yz N-a,U1(16)<keepG?V8[Z5[a]]:1+U1(lenG))Y9 b=a+Wr,Ub[b-1],lo0=0,hi0=N-Wr;Zb i=a;i<b;i++Qt=Uy];lo0=Xh lo0,Kc-i+a);hi0=Yz hi0,Qm-i+a)Yy v:V7[u])if(Vy<a)lo0=Xh lo0,Vy+1)Yy U3)if(Vy>=b)hi0=Yz hi0,Vy-Wr);Vm lo0>hi0)Yc Zc l=Ux(a-1),h=Ux(b);Z3 Xn=Xv i,Zc j){Zk z=sr(i,j);Zd Zc(z&Vg*Yk*Ki-Zc(z Vs*2.e-6;}Vj Q4=Zy*Xl*(Uz),beta0=Zy*Xl*(Uu)Vj c0=Xn(l,x)+Xn(y,h)-Xn(l,h)-Q4*Yo[a]+beta0*Yu[a];Z1 Vr=Ke Vp;Za T=therm/U7,ss=0;Zc Wt=-1;Za Z4=c0+T*baseNoise*shock[Ke Vp]-Yz 2.e-3,Z0*8)Yy k=lo0;k<=hi0+Wr;k++Xa(k>=a&&k<=b)||(k<a?k:k-Wr)<lo0||(k<a?k:k-Wr)>hi0 X4 i=Ux(k-1),j=Ux(k)Vj z=Xn(i,x)+Xn(y,j)-Xn(i,j)-Q4*Yo[k]+beta0*Yu[k]Vj nx=shock[(Vr+k)Vp]*T;if(z+nx>Z4)Z4=z+nx,Wt=k,ss=nx;Vm Wt<0)Yc Us=Yz a,Wt);Uc=Xh b,Wt)-1;Kb=Wt<a?a:b;Wp;Wj=Xh 0.,ss);Yq}Vk invK,invQ Yj[12],nr Yj;Yd Jk{Z6 v++Ya n=0;Za Qi[12];Ye{if(Xu[Wf<-1e6 Wm x=Xu[Wf-Q4*res[u]Y9 t=Yz 11,n)Zr n==12&&x<=Qi[11]Zf Y7 t&&x>Qi[t-1])Qi[t]=Qi[t-1],invQ[v][t]=invQ[v][t-1],t--;Qi[t]=x;invQ[v][t]=u;n=Yz 12,n+1);}nr[v]=n;}}Vk layers;Vi origin,extension,recovery;Vi weightR,limitR,pruneR,scal;Ze array<ll,3>oldKey[24];Vk W9;Vk tick,timeoutR;Vi caution;Vk dead Yj Yj;Vk nextK,stepK;Z7 Yt turn(Ky,Zi Uh&m,Zc Xp Xa w.W8){Vq;Zd Ws*p=Jt+Us,x=Kb-Us,y=Uc+1-Kb,t Yj Zr x<y){Qo(t,p,Y8*x)Qy,p+x,Y8*y);Qo(p+y,t,Y8*x);}Vl{Qo(t,p+x,Y8*y)Qy+y,p,Y8*x);Qo(p,t,Y8*y)Ws was=w.Ve;w.Ve+=Xp;Zc Xw=was?w.Y5[Us]:
0;ll o=Yo[Us],r=Yu[Us]Yy k=Us;k<=Uc;k++Jr=X0;Z3&z=data0[v];Vy=k;Yo[W2=o+=z.o;Yu[W2=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Xu[k]=w.U8[v];w.D[k]=b*Xh 0,Xh l,h));w.Y5[W2=Xw+=w.D[k];Vm w.Ve Xa!was)fill(w.Y5+1,w.Y5+Us+1,0)Zr!was)fill(w.Y5+Uc+2,w.Y5+N+1,Xw);Y0 Xp)V9=Uc+2;k<=N;k++)w.Y5[k]+=Xp;}s.W5;}J8 retried;J8 chainStep(Ky,Zi Uh&m,Za room,Ut,Zc Wu Xa Wu==W9)retried=Zt Zc old=w.Vv(m);oldKey[Wu]={s.Xb,s.Gi,s.Ei};Z3 no=[]Wn{Yc}Y9 v=w.Vn(s,m,old,no)Zr v==w.X9)Yc turn(s,w,m,v);room-=v*Z0;Zc cuts[3]={Us,Us+Uc+1-Kb,Uc+1}Y9 g=-1;Za low=1e5;V9:cuts)if(k&&k<N Ya x=Z5[k-1],y=X0;Zk e=Zm[x][y]Vj z=(e&Xk*Ki*Yk-.002*((e Jj*Ki)-res[x]-bid[y]Zr z<low)g=k,low=z;Vm g>0 Qt=Z5[g-1],v=Z5[g]Y9 limit=Yz J1[u],stepK)Y9 n=Yz invK,nr[v])Vj Z4=Wu?-extension:0.,remain=0;Za bound=Wu?-extension-limitR*scal:0.;Za ceiling=Wu?pruneR*scal:0.;Uh more,backup;Zc arg1=N,arg2=N;Zi Ys branch=Wu&&!retried;Za Xt=Z4,K6=0.;Zc Jn=limit+n;Zc trials=Jn?nextK:0;Zc z0=0,Wr=1;Zc a0=Z5[g-1],b0=Z5[g];Zk old=Zm[a0][b0]Yy t=0;t<trials;t+=2 Ya z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;Zc i=g,j=g;if(z<limit)j=Yh[PREF[u*24+z]Vp];Vl i=Yh[invQ[v][z-limit]]+1;Zc gap=Wr Zr++z0==Jn)z0=0,++Wr;if(i==j||i==j+1 X4 a=Yz i,j),b=Xh i,j)Y9 xi=i==g?a0:Uy-1],yi=i==g?b0:i==N?N:Uy],xj=j==g?a0:j?Z5[j-1]:N,yj=j==g?b0:Z5[j];Zk one=Zm[xi][yj],two=old+(i==g?Zm[xj][yj]:Zm[xi][yi]);ll po=Yo[i],pp=Yu[i],O2=Yo[j]-po,P2=Yu[j]-pp;Zc k0=i>j?Xh a+1,b-gap):Xh 0,a-gap),k1=i>j?Yz b-1,a+gap):Yz N,b+gap)Yy X2=0;X2<2;X2++Ya k=X2?k1:k0;if(k==a||k==b Zf Uh h;Zc L=h.a=Yz a,k),D=Xh b,k),C=h.b=a+b+k-L-D;h.c=D-1;if(L==Us&&D-1==Uc&&C==cuts[1]Zf if(!w.W8&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8)X4 xk=k?Z5[k-1]:N,yk=k<N?X0:N;Zk A=one+Zm[xj][yk]+Zm[xk][yi],Z=two+Zm[xk][yk];h.dGi=Zc(A&Xk-Zc(Z&Xk;h.dEi=Zc(A Jj-Zc(Z Jj;h.dC=(Yo[k]-po)*P2-(Yu[k]-pp)*O2;Za rem=room+h.dGi*Ki*Yk-Ks*h.dEi-h.dC*Zy*Xl;Zc d=w.Vv(h)Zr rem+Z0*d<=bound X4 p=w.Vn(s,h,d,Xv z){Zd rem<=Z0*z+bound;})Zr p==w.X9||rem<=Z0*p+bound Wm Qq=room+deltaF(s,h,1,Zy)Vj K7=Qq-Z0*p;if(K7<=bound Zf array<ll,3>Wi{s.Xb+h.dC,s.Gi+h.dGi,s.Ei+h.dEi}Y9 ix=Wu;Y7 ix<=W9&&oldKey[ix]!=Wi)ix++Zr ix<=W9 Zf if(K7>0 Xa!Y2,h)Zf turn(s,w,h,p);Yq}{Z3 weak=Xv x,Zc y Xa x==N||y==N)Zd 0.;Za q=res[x]+bid[y];Zk e=Zm[x][y];Zd q-(e&Xk*Ki*Yk+.002*((e Jj*Ki);}Vj opt=Xh{weak(xi,yj),weak(xj,yk),weak(xk,yi)});K7+=Yz ceiling,weightR*opt)Zr K7<=(branch?Xt:Z4)X4 x=Z5[L],y=Z5[D-1]Zr tick-dead[x][y]<timeoutR)K7-=caution*scal;if(K7<=(branch?Xt:Z4)||!Y2,h)Zf if(K7>Z4 Xa branch)backup=more,Xt=Z4,K6=remain;Z4=K7;more=h;remain=Qq;arg1=x;arg2=y;}Y0 h.a!=more.a||h.b!=more.b||h.c!=more.c){backup=h;Xt=K7;K6=Qq;}bound=Xh bound,(branch?Xt:Z4)-ceiling);}}Vm more.b Xa chainStep(s,w,more,remain,Zy,Z0,Wu-1))Yq dead[arg1][arg2]=tick;if(backup.b&&!retried){retried=Hg if(chainStep(s,w,backup,K6,Zy,Z0,Wu-1))Yq}}}Uh inv;inv.a=Us;inv.c=Uc;inv.b=cuts[1];inv.dC=-Kl;inv.dGi=-Jc;inv.dEi=-Je;turn(s,w,inv,-v);Yc}Yr Survival{Zc seen=0,n Yj,Xy Yj;Yt update(Yx){++seen Qh Qt=X0,v=Ux(k+1)Zr n[u]&&Xy[u]==v)n[u]++;Vl n[u]=1,Xy[u]=v;}}Za strength Y3 Ka n[a]&&Xy[a]==b?Yz 1.,Za(n[a])/Xh seen,1)):0.;}}Wa;Yr Trellis{using U64=Zw;Ze Ua M=3841,H=8192,K=12288,J=4096;Yr Arc{J3 v,Ql;};Yr Front{Zc tail,Y4;Za score;};Yr Set{U64 Wi;Zc head;ll Wb;U64 sig;};Yr Map{Set Ww[M+1]Y9 Y1=0;Zc Qj[H]={};X7 Wx[4][J],Y4[4][M+1];Yt Wz){Y1=0;memset(Qj,0,sizeof(Qj));memset(Wx,0,sizeof Wx)Ws slot(U64 x){Z1 g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Y7 Qj[g]&&Ww[Qj[g]].Wi!=x)g=(g+1)&(H-1);Zd g Ws add(
U64 x,U64 sig=0 Ya&i=Qj[slot(x)]Zr!i){i=++Y1;Ww[i]={x,-1,0,sig}Yy Hr<4;b++){Z3&w=Wx[b][(sig>>(b*12))&(J-1)];Y4[b][i]=w;w=i;}}Zd i;}}tables[2];Front line[2][K];Arc choice Yj[K];X7 p[M]Yj;U64 Wi[512],U5[M],tag Yj,K8[M]Y9 n=0;Zc Wy=3840;Za Xw=0.283,Y4=Xw;Trellis(){RNG r(93979)Yy z=0;z<512;z++){Wi[z]=(Ke&~511ull)|z;if(z<505)tag[z]=Ke&~(U64(J-1)<<((z&3)*12));}}Yt save(Yx,Za Uw Xa Uw<Y4||n>=Wy||n>=M-1)Zd;copy_n(Jt,N,p[n++]);Y4+=(.985-Xw)/Wy;}Yt solve(Zl,Za stop,Zc Wc=0,Za Zy=1.){copy_n(Jt,N,p[n])Y9 r=n+1-Wc;Wd(U5,r,0);Wd(K8,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->Wz);x->Ww[x->add(0)].head=0;u[0]={N,-1,0}Vj V3=Yk*Ki;Za Z4=Wg;Zc end=-1,idx=-1;Za Wj=0;Z3 w=[&]Y3{Zk h=Zm[a][b];Zd(h&Xk*V3-(h Jj*Ks;}Y9 by[M]Qh Xa!(k&3)&&Zp>stop)Xf y->Wz)Yy j=0;j<r;j++Jr=p[j+Wc][k];U5[j]^=Wi[v];K8[j]^=tag[v];by[j]=y->add(U5[j],K8[j])Ws q=0;Zc ref=X0,Q5=k?Z5[k-1]:N;Wj+=w(Q5,ref)-Yo[k]*PIN[ref]*Xl*Zy;Zb h=1;h<=x->Y1;h++){Set&Q7=x->Ww[h]Zr Q7.head<0 Zf Zb Hr<4;b++)Zb t=y->Wx[b][(Q7.sig>>(12*b))&(J-1)];t;t=y->Y4[b][t]){U64 Xp=Q7.Wi^y->Ww[t].Wi;Zc z=Xp&511 Zr(z&3)!=b||z>=N||Xp!=Wi[z]||lo[z]>k||hi[z]<k Wm Qq=-1e30;Zc arg Qz i=Q7.head;i>=0;i=u[i].Y4 Qf f=u[i].score+w(u[i].tail,z)Zr f>Qq)Qq=f,arg=i;}Qq-=Q7.Wb*PIN[z]*Xl*Zy;Set&to=y->Ww[t];to.Wb=Q7.Wb+O[z]Zr q>=K Zf choice[k][q]={(J3)z,(J3)arg};v[q]={z,to.head,Qq};to.head=q;if(t==by[r-1]Ya Xy=k+1<N?Z5[W2:N;Za f=Qq-Wj+w(z,Xy)-w(ref,Xy)Zr f>Z4)Z4=f,end=k,idx=q;}++q;}Vm!q)Xf Qk(Jg;Qk(x,y);Vm end<0)Zd;Z3 ans=Z5;V9=end;k>=0;k--){Z3 a=choice[k][idx];idx=a.Ql;ans[k]=a.v;Vm X1(ans)&&scoreF(ans)>s.F()+Wg Xa fullCost(ans)<=B)s.Wz ans),Ym Y0 Zy<2.5&&Zp<stop)solve(s,stop,Wc,Zy==1.?1.5:2.5);}}};Ze Trellis net;Yr Flow{Zw known Yj[8]={};X7 Ql Yj={},place Yj={}Y9 periods=0;Za turn=1.,nov=1.,response=1.,switched=-1.;Yt observe(Yx,Za X3 Ya dif=0,add=0,dist=0 Qh Qt=X0,v=k==Hk?N:Z5[W2;Zw&Qj=known[u][v/64],h=Qd(v&63);dif+=v!=Ql[u];add+=!(Qj&h);Qj|=h;dist+=Yz 12,abs(place[u]-k));place[u]=k;Ql[u]=v;Vm++periods==1)Zd;Za z=dif+.03*N;turn+=.2*(Za(dif)/N-turn);nov+=.2*(add/z-nov)Vj movement=Ul dist/(9.*z)-(1.23-.46*X3),-.55,.55);response=exp(0.5625*movement)Vj detect=nov;if(switched<0&&X3<origin&&X3>=.18&&detect<0.07){switched=X3;origin=X3;}}}K2;Yr Pivot{Zc mode=1,extent=12,outer=5;Zc every=2048,bias=5;Za heat=.35,Xw=.28;Yr Option{ll Xb;Za Wi;Zc cut,K7,risk,Xp;};Yr List{Option a[16]Y9 n,edge;Yt put(Option q Ya j=n++;Y7 j&&a[j-1].Wi<q.Wi)a[j]=a[j-1],--j;a[j]=q;}};Yr Pick{Uh m;Zc mid=0,Xp=0;Za Xn=0,Wi=0;};Vi jitter(Za amp,Z1 seed,Zc u,W3 amp*shock[((seed^Z1(u*509+v))*0x9e3779b9u)>>16];}Ys choose(Yx,Zi Zo&w,Zc h,Ut,Za Jm,Za scatter,Z1 seed,Pick&ans){List Xz[41],Xd[41]Y9 sizes[2]={};Vb V3=Yk*Ki;Zi Ys clean=Qsum+s.G>=1.;V4 f=Z5[h-1],t=Z5[h];Z1 base=Zm[f][t]Yy X2=0;X2<2;X2++Ya n=X2?N-h:h;Z3 groups=X2?Xd:Xz;Zb Q8=0;Q8<=Yz n-1,extent);Q8++Ya i=X2?h+Q8:h-Q8;Zc u=X2?Uy]:Uy-1]Zr Xc(u,h-1+X2)>8||(!Q8&&mode==2)Zf Z3&q=groups[sizes[X2]];q.n=0;q.edge=u Zr!Q8)q.put({0,0,h,0,0,0});Vl Zb Wr=1;Wr<=Yz n-Q8,outer);Wr++Ya c=X2?i+Wr:i-Wr;Uh m;Us=X2?h:c;Kb=i;Uc=(X2?c:h)-1 Zr!Y2,m))Xf Zc Xp=w.Vn(s,m,w.Vv(m),[]Wn{Yc})Zr Xp==w.X9 X4 p=c?Z5[c-1]:N,d=c<N?Z5[c]:N;Z1 old=Zm[p][d]+Zm[Uy-1]][Uy]];Z1 fresh=X2?Zm[p][t]+Zm[Uy-1]][d]:Zm[p][Uy]]+Zm[f][d]Y9 g=Zc(fresh&Xk-Zc(old&Xk,r=Zc(fresh Jj-Zc(old Jj;ll money=(Yo[Uc+1]-Yo[i])*(Yu[i]-Yu[Us])-(Yu[Uc+1]-Yu[i])*(Yo[i]-Yo[Us]);q.put({money,g*V3-r*Ks-money*Zy*Xl-Xp*Z0,c,g,r,Xp});Vm q.n)++sizes[X2];}}Zb Ui<sizes[0];a++)Zb Hr<sizes
[1];b++){Z3&x=Xz[a];Z3&y=Xd[b]Y9 u=x.edge,v=y.edge Zr(u==f&&v==t)||(mode==3&&u!=f&&v!=t)Zf Z1 e=Zm[Wf Y9 g=Zc(e&Xk-Zc(base&Xk,r=Zc(e Jj-Zc(base Jj Vj center=g*V3-r*Ks+Jm;Za noise=jitter(scatter,seed,Jg Vj Q0-1.e-12;Yb<x.n;i++){Z3&l=x.a[i]Zr clean&&l.Wi+y.a[0].Wi<cutoff)Xf X6<y.n;j++){Z3&z=y.a[j]Zr clean&&l.Wi+z.Wi<cutoff)Xf Uh m;Us=l.cut;Uc=z.cut-1;Kb=Ko+1;m.j=Vy;Jc=g+l.K7+z.K7;Je=r+l.risk+z.risk;Kl=l.Xb+z.Xb;Zc Xp=l.Xp+z.Xp;Za d=Uj,1,Zy)-Z0*Xp;if(d+Jm<=0 Wm Ve=d+Jm+noise;if(Ve>ans.Wi)ans={m,h,Xp,d,Ve},Q0-1.e-12;}}}Zd ans.mid!=0;}Yd apply(Ky,Zi Pick&ans){Z3&m=ans.m;Zc h=ans.mid;Z3 b=Z5.Yl Zr Kb<h)rotate(b+Us,b+Kb,b+h)Zr m.j>h)rotate(b+h,b+m.j,b+Uc+1);s.W7(Us,Uc);s.W5;w.update(s,m,ans.Xp);}Ys drive(Ky,RNG&r,Za U7,Ut Ya h=1+U1(Hk)Zr Wv&&U1(8)<bias)h=Yz Hk,Yh[BADA[U1(Wv)]]+1);Pick a;Z1 seed=Ke Zr!choose(s,w,h,Zy,Z0,coins[seed&4095]/U7,heat/U7,seed,a))Yc apply(s,w,a)Zr!w.Ve)Ym Yq}};Yd refreshValues(Yx){Zb Ui<N;++a){BESTV[a]=-1e9;Zb c:X8[a])BESTV[a]=Xh BESTV[a],sv(a,c)*Yk V6(a,c)-gammaX*bid[c]);}}Yd mirror(Ky,Z1 Zu){mirrored=!mirrored;Qk(O,PIN);Qk(V7,K1);Qk(ANC_BS,DESC_BS);reverse(topo.Yl,topo.Qn);Uf Ya l=lo[i];lo[i]=Hk-hi[i];hi[i]=Hk-l;data0[i]={Zc(O[i]),Zc(PIN[i]),X7(lo[i]),X7(hi[i])};Qk(res[i],bid[i]);xc[i]=0;X6<i;j++){Qk(SR[i*N+j],SR[j*N+i]);Qk(merit[i][j],merit[j][i]);Qk(tax[i][j],tax[j][i]);Qk(Xu[i][j],Xu[j][i]);Qk(dead[i][j],dead[j][i]);}}Zb t=0;t<Jf;t++Ya a Yj;Wd(a,N,-1);Yf Jr=Kz t]Zr v>=0)a[v]=u;}Ye Kz t]=a[u];}Z3 flip=[&](Zs&x){reverse(x.p.Yl,x.p.Qn);x.W7(0,Hk);};Qk(V8,Uo)Zr Wa.seen){Survival tmp{};tmp.seen=Wa.seen;Wd(tmp.Xy,N,-1)Ug a++Ya b=Wa.Xy[a]Zr b>=0)tmp.Xy[b]=a,tmp.n[b]=Wa.n[a];}Wa=tmp;Vm K2.periods Ya old Yj;Wd(old,N,N)Ug a++){old[K2.Ql[a]]=a;K2.place[a]=Hk-K2.place[a];}copy_n(old,N,K2.Ql)Ug a++){K2.known[a][N/64]&=~(Qd(N%64))Yy Hr<a;b++){Z3&x=K2.known[a][b/64];Z3&y=K2.known[b][a/64]Zr((x>>(b%64))^(y>>(a%64)))&1)x^=Qd(b%64),y^=Qd(a%64);}}}flip(s);flip(Kj);w.Wz s)Qh)w.Y5[W2=w.Y5[k]+w.D[k];Yb<net.n;i++)reverse(net.p[i],net.p[i]+N)Y9 lower Yj,upper Yj;Yf Ya a=Kc,b=Qm Yy v:V7[u])a=Xh a,Vy+1)Yy U3)b=Yz b,Vy-1);lower[u]=a;upper[u]=b;}Vb local=.47,dis=.65,Xb=.72;Ye Ud(Xu[Wf>-100. Ya i=Ko,j=Vy;Z3 penalty=Xv a,Zc k,Zc d Ya Wt=k-(d<k)Vj charge=Za((Yo[k]-Yo[d])*PIN[a]-(Yu[k]-Yu[d])*O[a])*Xl;Zc gap=Xh 0,Xh lower[a]-Wt,Wt-upper[a]));Zd Xb*Ul charge,-.4*scal,2.*scal)+dis*scal*Yz 1.,.24*gap);}Vj fee=Yz penalty(u,j,i),penalty(v,i+1,j));Xu[Wf=sv(Jg*Yk-.002*rv(Jg-.075*tax[Wf-local*(fee+scal*.55*abs(i-j)/N);}Js;initQ(Zu);Jk;Jw;}Ze Ua archEvery=32,archLen=5;Ze constexpr Za archStart=.29,archHeat=1.3;J8 arch(Ky,RNG&r,Za U7,Ut Qt=U1(N)Zr Wv&&U1(3)==0)u=BADA[U1(Wv)]Y9 v=tableQ[u][U1(32)]Vp;if(U1(3)==0&&nr[u]){v=u;u=invQ[v][U1(Yz nr[v],5))]Ws b=Ko+1,c=Vy Zr b+2>c)Yc Zc l=Yz b,1+U1(archLen)),q=Yz N-c,1+U1(archLen))Zr U1(2))l=Uo[u]Zr U1(2))q=V8[v]Y9 a=b-l,d=c+q;if(a<0||d>N)Yc Zc lo0=Xh{b+1,Kc-4,Vw-5}),hi0=Yz{c-1,Qm+6,Vt+5})Zr hi0<lo0)Yc ll L=Uu,R=Yo[d]-Yo[c],P=Uz,Q=Yu[d]-Yu[c]Y9 Ub[d-1],i=a?Z5[a-1]:N,j=d==N?N:Z5[d],f=Z5[b],t=Z5[c-1];Z1 add=Zm[i][f]+Zm[t][j]+Zm[Wf;Z1 sub=Zm[i][x]+Zm[u][f]+Zm[t][v]+Zm[y][j]Vj temp=archHeat/U7;Za Z4=0;Pivot::Pick ans;Zb h=lo0;h<=hi0;h++Ya k=Z5[h-1],z=Z5[h];Z1 A=add+Zm[k][x]+Zm[y][z],B0=sub+Zm[k][z];Uh m;Us=a;Kb=b;m.j=c;Uc=d-1;Jc=Zc(A&Xk-Zc(B0&Xk;Je=Zc(A Jj-Zc(B0 Jj;Kl=(Yo[h]-Yo[b])*P-(Yu[h]-Yu[b])*L+(Yu[c]-Yu[h])*R-(Yo[c]-Yo[h])*Q;Za K6=coins[Ke&4095]*temp;Za raw=Jc*Yk*Ki-Je*2.e-6-Kl*Zy*Xl+K6;if(raw+Z0*w.Vv(m)<=Z4 Zf Uh p
=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;Z3 no=[]Wn{Yc}Y9 Xz=w.Vn(s,p,w.Vv(p),no)Zr Xz==w.X9 X4 Xd=w.Vn(s,p2,w.Vv(p2),no)Zr Xd==w.X9 Wm Xp=Uj,1,Zy)+K6-Z0*(Xz+Xd)Zr Xp<=Z4||!Y2,p)||!Y2,p2)Zf Z4=Xp;ans={m,h,Xz+Xd,Xp,Xp};Vm!ans.mid)Yc Pivot::apply(s,w,ans)Zr!w.Ve)Ym Yq}Yr Drift{J3 lag[32]Yj;Zc at=0;Za ema=-1;Za observe(Yx,Zc n,Za goal,Zc Kr,Za target,Za Q4 Ya different=0,index=at++%n;Uf Qt=Uy],v=Ux(i+1);different+=lag[index][u]!=v;lag[index][u]=v;Vm at<=n)Zd 1.;Za ratio=(different+.05*N)/(Kr+.05*N)Vj ref=(N*(1.-exp(-target*8192*n*.46/N))+.05*N)/(goal+.05*N)Vj rel=Ul ratio/ref,.35,2.5)Zr ema<0)ema=rel;ema+=.17*(rel-ema);Zd pow(ema,Q4);}}drift;Yd anneal(Zl,Va,Hh,Za heat=V2,Za mu0=0.0 Xa heat>.5&&N>=50)edgePrices(V0 s.G));Vb curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;V4 mode=1,Yw=4,bias=6;Vb factor=2.09,initprice=0.71,pEnd=0.747;scan=2;term=.6;Za qq=1./QG_EST;Jl=29000/(qq*100+.002);W4){xc[i]=0;X6<N;++j)merit[i][j]=Zc(Jl*(qq*sv(i,j)-.002*rv(i,j)));}Jl*=Xl;Vb live=0.874,kept=1.4,rho=.27,K4=.05;Za ema=-1;Zc hist Yj;Uf)hist[Uy]]=Ux(i+1);V4 chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Za&d:shock Qf u=(Zv(1048576)+.5)/1048576.;d=-log(-log(u));}weightR=.9;limitR=.5;pruneR=.7;scal=Uv;layers=7;recovery=2.18;nextK=30;stepK=5;origin=.34;Vb grantW=0.76,gateW=1,radiusW=1.5;V4 freq=8;caution=.6;timeoutR=17;Vb lose=2.52;invK=stepK;if(invK&&N>=50)Jk Vj X3=0;Vb ramp=lose*1.875,pivot=.018;V4 liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Yb<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP=5;conf=1.5;Q5=.06;rent=.05;Zi Ys adapt=N>=20,Xq=heat>0.5;if(Xq){Jf=Xi.slot=0;Wd(V8,N,1);Wd(Uo,N,1);}Za Vh=0.001+38.0*Yz 0.01,Yk)Vj T0=adapt?Vh*(Xq?0.38:0.135):heat*estimateT0(s,Vd,1)Vj Tend=adapt?Vh*0.055:T0*1e-4;Za U7=V2/T0,adj=0.0;long Xy=0;Za Xw=Zp,invDur=V2/Xh 1e-9,Zz-Xw);Ym long U0=0,Vf=0;Zo win;Zs peak;Za K9=-Z9;Zc arcs=0 Zj Zi Z3&Qj:K1)arcs+=Zc(Qj Yi);Zi Z1 Zu=N<50?0u:(4*arcs<N?6:13);V4 fq=15-mode;if(Zu)initQ(Zu);Ys soft=Hm&&s.Xb<=B;if(soft){Wd(win.U8,N,4);win.Wz s);win.W8=Hg Ye if(Kc||Qm!=Hk)win.W8=Zt}Za control=V2;Zc Wk=0;Vb extra=(Hm)?initialExtraPrice(s):0.0;Za Z0=0.0,Zy=V2;Z3 closeWindows=[&](){soft=false Zr!Qw)Zd;Z3 p=Q2(Z5)Zr X1(p)&&V1<=B)s.Wz p);Vl s=Kj;Qw=0;Ym}Vj nextMerge=.625;Za reflect=.45;constexpr Za sens=.92,goalTune=1.1,startLag=.28;Ua tau=15;Ze Pivot dual;RNG pivotRng(Vd.s^0xabb195c18ULL)Zj;;Vf++Xa(Vf&255)==0 Qf t=Zp;tick=1+timeoutR+Zc(Vf>>10)Zr t>Zz)Xf Za Uw=(t-Xw)*invDur;X3=Uw;if(soft&&Uw>=reflect&&Uw<.956&&!(Vf&16383)){reflect+=.25;mirror(s,win,Zu);K9=-1e20;Z3 invert=[](Z3 Qj Ya Ql Yj;Wd(Ql,N,-1);Uf)if(Qj[i]>=0)Ql[Qj[i]]=i;copy_n(Ql,N,Qj);};invert(hist);Yn<Yz tau,drift.at);k++)invert(drift.lag[k]);Vm soft&&Uw>=archStart&&!(Vf&(archEvery-1)))X6<Xh 1,256/archEvery);j++)U0+=arch(s,win,Vd,U7,Zy,Z0)Zr soft&&dual.mode&&Uw>=dual.Xw&&Uw<.982&&!(Vf&(dual.every-1))&&dual.drive(s,win,pivotRng,U7,Zy,Z0))++U0;if(Hm&&Uw>=.08+Wa.seen*.15)Wa.update(s)Zr Hm&&!(Vf&16383))K2.observe(s,Uw)Zr Hm)net.save(s,Uw)Zr Hm&&Uw>=nextMerge&&Uw<.975&&!Ue){nextMerge+=.085;Zs b=Kj;Za f=U6;net.solve(b,Zz,Xh 0,net.n-960))Zr U6>f+Wg&&U6-s.F()+Z0*Qw>(Zy-1)*(Kj.Xb-s.Xb)*Xl){s=Kj;if(soft){Qw=0;win.Wz s);}}Vm N>=20&&(Vf&16383)==0 Xa!Vf||(Vf&Vg==0)Jw;Vm Zu Xa(Vf&8191)==0)updateCoalitions(s,Vd)Zr Xq&&(Vf&4095)==0 Qf f=s.F()Zr f>K9){peak=s;K9=f;Vm(Vf&Vg==0){Xi.save(peak);K9=-Z9;}Vm(Vf&511)==0 Qt=Jd Vf>>8)%N);rerank(s,u);rerank(s,(u+1)%N);pairCuts
(s,u);pairCuts(s,(u+1)%N);fillQ(u,Zu);fillQ((u+1)%N,Zu);Vm Xq)Zy=V2+initprice*extra*Xh 0.0,V2-Uw/pEnd);Y0 mu0>0.0)Zy=V2+mu0*Xh 0.0,V2-1.2*Uw);Vm soft Qf u=Uw/stopsoft;if(u>=V2)closeWindows();Vl{if(Vf&&!Qw)++Wk;if(Vf&&(Vf&8191)==0){control=Ul control*exp(.10*(CH*.18-Wk/32.0)),.04,4.0);Wk=0 Zr!win.W8&&(Vf Vp)==0)win.adjust(s);}Z0=Vh*.075*.25*control*pow(2.0/.075,u*u);}Vm adapt&&Vf&&(Vf&8191)==0 Qf rate=(U0-Xy)/8192.0;Za decay=Zu&&Xq?fade:0.01;Za target=factor*(Zu?1.2:V2)*(Xq?0.019:0.003)*pow(decay,Uw*(1+curve*(1-Uw))*cooldown)Y9 changes=0;Uf Ya&h=hist[Uy]],v=Ux(i+1);changes+=h!=v;h=v;}Za goal=N*(1-exp(-kept*target*8192/N))Vj ratio=changes/(goal+.02)Zr Hm){ratio*=K2.response;if(Uw>=startLag)ratio*=goalTune*drift.observe(s,tau,goal,changes,target,sens);Vm ema<0)ema=ratio;ema+=(ratio-ema)*rho;Za step=Ul-K4*log(.025+live*ema+(1-live)*rate/(target+1e-6)),-.06,.06);adj=Ul adj+step,-1.8,V2);Xy=U0;}U7=V2/(T0*pow(Tend/T0,Uw)*exp(adj));}extension=recovery/U7;Uh m;Za Wj=-1;if(Zu&&Vf%GRate==0 Xa!heatBath(Ju,U7,Zy,soft?Z0:0,Wj)Zf}Y0 Zu&&(Vd.s>>60)<(Z1)mode Xa!((Vd.s&7)?braid(Ju,Yw,bias):four(Ju,Yw,bias))Zf}Y0 Zu&&Jd Vd.s>>60))<mode+fq Xa Wn(Vd.s>>48&15)<chance Xa!fan(Ju,U7,Zy,Z0*Yz 10,Qw),Wj)Zf}Y0!quick(Ju)Zf}Y0!propose(Ju,Zu)Wm d=Uj,1,Zy)Zr soft Ya old=win.Vv(m)Vj Jm=Wj>=0?Wj:coins[Vc&4095]/U7;Z3 rescue=[&](Za bump Xa X5||X3<pivot)Zd;Za grant=Jm*(lose+X3*X3*ramp)Zr X3>=origin+.01&&d+grant<=bump&&Jd Vd.s>>34)&15)<freq Xa d+grant+radiusW*scal<=bump)Zd;Z3 loss=[&]Y3{if(a<0||b>=N)Zd 0.;Zc Ub[b];Zk e=Zm[x][y];Zd res[x]+bid[y]-(e&Xk*Ki*Yk+(e Jj*Ks;}Vj opt=Xh{loss(Us-1,Kb),loss(Uc,Us),loss(Kb-1,Uc+1)});grant=gateW*grant+grantW*opt;Vm d+grant>bump&&Y2,m)){W9=X3>=origin?layers:0;if(chainStep(s,win,m,d+Jm,Zy,Z0,W9)){++U0 Zr!Qw)Ym}}}Zr d+Jm+Z0*old<=0){rescue(0);Zh}Z3 U9=Xv x){Zd d+Jm<=Z0*x;}Y9 Xp=win.Vn(s,m,old,U9)Zr Xp==Zo::X9||U9(Xp)Zf if(!(X5==2?fourPrec(Kd:X5?K5(Kd:Y2,m))Xa!X5&&Zc(Vd.s>>50&15)<liftR&&lift(s,m,win,Jm,Zy,Z0,Vd)){U0++Zr!Qw)Ym}Zh Vm!X5)turn(s,win,m,Xp);Vl{Vq;win.update(s,m,Xp);}}Vl{if(d<0&&d+(Wj>=0?Wj:coins[Vc&4095]/U7)<=0 Zf if(!Q6(Kd Zf Vq;}U0++Zr!Qw&&(d>0||soft||Zy!=V2)&&s.Xb<=B)Ym}closeWindows();Ym Wv=0;}Ze uint16_t J4 Yj Yj;Vk Vo=0;Yd buildNetEdges(Xa!net.n){Vo=0;Zd;}W4)memset(J4[i],0,sizeof(uint16_t)*N)Yy r=0;r<net.n;++r){Zi X7*Qj=net.p[r];Yn+1<Hn)J4[Qj[k]][Qj[W2]++;}Vo=net.n;}Z7 Za J5 Y3{if(a<0||b<0||a>=N||b>=N||!Vo)Zd 0.0;Zd Yz V2,Za(J4[a][b])/Vo);}Yr Band{using U64=Zw;Yr Kk{U64 a,b;Kk operator&(Kk x)Ka{a&x.a,b&x.b};}Kk operator|(Kk x)Ka{a|x.a,b|x.b};}Yt mark(Zc k){(k<64?a:b)|=Qd(k&63);}Yt del(Zc k){(k<64?a:b)&=~(Qd(k&63))Ws Wx()Ka a?Xm(a):64+Xm(b)Ws pop(Xa a Ya i=Xm(a);a&=a-1;Zd i Ws i=Xm(b)+64;b&=b-1;Zd i;}Ys has(Zc k)Ka((k<64?a:b)>>(k&63))&1 Ws Y1()Ka __builtin_popcountll(a)+__builtin_popcountll(b);}operator Ys()Ka a||b;}};Ze Kk Y5(Zc i){Zd{i<64?(Qd i)-1:Hi,i<=64?0ULL:(Qd(i-64))-1};}Ze Ua M=128,H=1<<16,W=1024,K=24;Yr Job{Zc at,to,early,late,Q7,Xy,Wr,Zz;ll o,p;Kk V7,pref;};Yr Line{Kk rem,due;Zc tm,Xy;Z1 hash;Za Xn;};Yr Ed{Za raw,f;Z1 code;Zc src;J3 J6;};Yr Back{J3 father,J6;}Y9 Yw=244,degree=15,Jn=112,cap=6;Za Qa=1.;Za fee=0.188,noise=.044,alpha0=.24,disp=.12;Zc cutbin[W*(K+8)]Vj margin=.11,bins=126;Za noise0[4096]Vj wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Yj={}Y9 tries=5,land=2;Za breadth=1.04,capRange=.6,wide=1.4;Hq>select(Yx,Va Ya n=Yz{N,126,Jn/2+Zv(Jn)})Zr Qg>=chance Ya Xw=Zv(N-n+1)Zr Zv(5)==0)Xw=Zv(2)?0:N-n;Wd(brk,N,1);Zd{Xw,Xw
+n}Ws Y1=Yz land,(n+10)/11)Vj Ha=Uv,cash Yj,Qq Yj;Zc Kt Yj,center[2]Y9 Xz=N,Xd Qz i=1;i<N;i++Ya a=Uy-1],b=Uy]Vj ev=sv(Qx*Yk-.002*rv(Qx;cash[i]=(ev-grip*(res[a]+bid[b]))/Ha+mix*(Vo?J5(Qx:Wa.strength(Qx);Kt[i-1]=i;}cash[0]=.5;Za g=1.e6;Zc Wx=Zv(N),Xt=Zv(N)Yy r=0;r<tries;r++Ya i=1+Zv(Hk),a=Uy-1]Y9 num=Yz J1[a],14)Zr!num X4 u=X8[a][Zv(num)]Y9 j=Ko Zr!j||abs(j-i)<n/6||abs(j-i)>capRange*N Wm b=cash[i]+cash[j]+(res[a]+bid[u]-sv(a,u)*Yk+.002*rv(a,u))/Ha;if(b<g)Wx=i,Xt=j,g=b;}center[0]=Wx;center[1]=Xt;Za fuzz=wobble*(.5+Qg)Vj w=wide*Yz N,Xh n,Zc(n*(1+Qg))))Yy i=1;i<N;++i Ya d=N;X6<Y1;j++)d=Yz d,abs(i-center[j]))Vj z=(d*Y1-.42*n)/w;Za near=z;Qq[i]=near+breadth*cash[i]-fuzz*shock[Vc Vp];brk[i-1]=0;}J2(Kt,Kt+n-1,Kt+Hk,[&]Y3{Zd Qq[a]<Qq[b];});Yn<n-1;k++Ya i=Kt[k];Xz=Yz i,Xz);Xd=Xh i,Xd);brk[i-1]=1;}Xz=Xh 0,Xz-1);Xd=Yz N,Xd+1)Zr Xz<n/6)Xz=0;if(N-Xd<n/6)Xd=N;Zd{Xz,Xd}Ws Hb=0,tab[H]={},loc[H],own Yj,Q9[M],Up;Z1 Wi[M]Vj Xn[M][M],share[M],Q5[M],V3,Ha;ll po[M],pp[M]Y9 pi[M];Job J6[M];Ed pool[W*(K+8)];Line Xx[W],after[W];Back route[M][W];Band(){RNG gen(212733)Zj Z3&x:Wi)x=gen.Y4();}Za w Y3 Zi{Zk e=Zm[a][b];Zd(e&Xk*V3-(e Jj*Ks;}Yt prepare(Yx,Va,Zc l,Zc r,Ys rev){Ha=Uv;V3=Yk*Ki;Zc m=0;Wd(own,N,-1)Yy i=l;i<r;Ya j=i+1;Y7 j<r&&!brk[j-1])++j;Job&z=J6[m++];z.at=i;z.to=j;i=j;}Up=m;if(rev)reverse(J6,J6+m);po[0]=pp[0]=pi[0]=0;Yb<m;i++){Z3&z=J6[i]Y9 a=z.at,b=z.to;Zc low=0,K9=N;Wo Qt=X0;own[u]=i;low=Xh low,Kc-k+a);K9=Yz K9,Qm-k+a);}z.Wr=b-a;z.early=rev?r-K9-z.Wr:low-l;z.late=rev?r-low-z.Wr:K9-l;z.o=Uu;z.p=Uz Zr rev)Qk(z.o,z.p);z.Q7=Z5[rev?b-1:a];z.Xy=Z5[rev?a:b-1];po[i+1]=po[i]+z.o;pp[i+1]=pp[i]+z.p;pi[i+1]=pi[i]+z.Wr;Q9[i]=i;}sort(Q9,Q9+m,Xv i,Zc j){Zd J6[i].late<J6[j].late;});Yb<m;i++)J6[Q9[i]].Zz=i;Zc Vv=l?Z5[l-1]:N,Y4=r<N?Z5[r]:N;J6[m].Xy=rev?Y4:Vv;J6[m].Q7=rev?Vv:Y4;Z3 arc=[&]Y3{Zd rev?w(b,a):w(Qx;}Yy Ui<=m;a++Qt=J6[a].Xy,b=a==m?0:a+1,v=J6[b].Q7;Za z=arc(Jg;Q5[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(rev?bid[u]-res[v]:res[u]-bid[v]))+alpha0*(rev?bid[u]:res[u]));}Yb<=m;i++){Job&d=J6[i];d.pref={};d.V7={}Zr i<m)V9=d.at;k<d.to;k++Jr=X0 Yy a:(rev?K1[v]:Vz))if(own[a]>=0&&own[a]!=i)d.V7.mark(own[a]);}Za Qi[K]Y9 nn=0,ind[K]Y9 k=i==m?0:i+1;X6<=m;j++Qf Vn=arc(d.Xy,J6[j].Q7)-Q5[j]+share[j?j-1:m]-share[i];Xn[i][j]=Vn/Ha;if(Vo&&j!=m&&j!=i&&j!=k Qf ns=rev?J5(J6[j].Q7,d.Xy):J5(d.Xy,J6[j].Q7)Zr ns>0.01)Vn+=0.12*Ha*ns;Vm j==m||j==i||j==k Wm z=Vn-disp*Ha*(.014*abs(pi[k]-pi[j])+.2*Yz 4,Xh{0,J6[j].early-pi[k],pi[k]-J6[j].late})))Zr nn==degree&&Qi[nn-1]>=z X4 t=Yz nn,degree-1);Y7 t&&Qi[t-1]<z)Qi[t]=Qi[t-1],ind[t]=ind[t-1],--t;Qi[t]=z;ind[t]=j;nn=Yz nn+1,degree);}X6<nn;j++)d.pref.mark(ind[j]);}}Yt scan(Zl,Va,Zc l,Zc r,Ys rev,Za stop){prepare(s,Vd,l,r,rev)Y9 m=Up;Line*x=Xx,*y=after;x[0]={Y5(m),Y5(m),0,m,0,0}Y9 n=1,Z4=-1,ix=0;Za K9=1.e-12,low=-1.;Zc owner=0,id0=-1;Za ev=fee*Ha*(.4+1.2*Qg),eta=noise*Ha*1.7*Qg Vj inv=Qa*Xl/Ha;ev/=Ha;eta/=Ha;Yb<4096;i++)noise0[i]=eta*shock[Vc Vp];Yn<m&&n;k++Xa!(k&3)&&Zp>stop)Xf Zc num=0;Hb++Y9 counts[256]={}Vj floor=low-margin;Kk suffix={~Y5(k+1).a&Y5(m).a,~Y5(k+1).b&Y5(m).b}Yy j=0;j<n;j++){Z3&t=x[j];Kk a=t.rem;Zc w=Q9[t.due.Wx()],expires=J6[w].late,at=t.tm;if(expires<at X4 v=t.Xy;Kk heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Y9 gaps=heads.Y1();Kk Ku=(heads|J6[v].pref)&a;Zc base=heads.Wx()Zr base+1<m&&a.has(base+1))Ku.mark(base+1)Zr expires==at)Ku={},Ku.mark(w);Y7 Ku Ya i=Ku.pop();Z3&z=J6[i]Zr z.early>at||z.late<at||(i!=w&&expires<at+z.Wr)||(z.V7
&a)X4 g=gaps+Zc(i&&a.has(i-1))+Zc(a.has(i+1))-1;if(g>cap Zf ll C=0;if(i!=base){Kk b=a&Y5(i);Y7 b Qt=b.Wx()Y9 e;if(u<64){U64 U5=(~b.a)&(Hi<<u)Zr U5){e=Xm(U5);b.a&=(Hi<<e);}Vl{e=64;b.a=0;}}Vl{U64 U5=(~b.b)&(Hi<<(u-64));e=64+Xm(U5);b.b&=(Hi<<(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Za d=t.Xn+Xn[v][i]-C*inv;Kk tail=a;tail.del(i)Zr tail.a==suffix.a&&tail.b==suffix.b Qf Xb=d+Xn[i][W2 Zr Xb>K9)K9=Xb,Z4=k,owner=j,id0=i;}Z1 h=t.hash^Wi[i]Y9 b=(h+Wi[i]*13585u)>>16;Za fit=d-ev*g+noise0[Vc&4095]Zr fit<floor&&n>Yw/2&&h!=0 X4 e;if(tab[b]==Hb&&pool[loc[b]].code==h&&pool[loc[b]].J6==i){e=loc[b]Zr d<=pool[e].raw Zf counts[cutbin[e]]--;}Vl tab[b]=Hb,loc[b]=e=num++Y9 bin=84+Zc(Ul(fit-low)*bins,-84.,171.));counts[bin]++;cutbin[e]=bin;pool[e]={d,fit,h,j,(J3)i};}}Zc cap=Yw,Hc=255;Y7 Hc>0&&cap>counts[Hc])cap-=counts[Hc--]Zr num>=Yw)low+=(Hc-84)/bins;Vl low=Xh-2.5,low-.2);n Qz Ui<num&&n<Yw;a++Ya b=cutbin[a]Zr b<Hc||(b==Hc&&--cap<0)X4 j=n++;Z3&c=pool[a]Y9 i=c.J6;Z3&z=J6[i];Z3&t=y[j];t=x[c.src];route[k][j]={(J3)c.src,(J3)i};t.Xn=c.raw;t.rem.del(i);t.due.del(z.Zz);t.tm+=z.Wr;t.Xy=i;t.hash=c.code;}Qk(x,y);Vm Z4>=0 Ya ids[M];ids[Z4]=id0;ix=owner;V9=Z4-1;k>=0;k--){Z3 z=route[k][ix];ids[k]=z.J6;ix=z.father;}Z3 p=Z5;Zc a=rev?r-pi[Z4+1]:l;Yn<=Z4;k++){Z3&z=J6[ids[rev?Z4-k:k]]Yy j=z.at;j<z.to;j++)p[a++]=Z5[j];Vm!X1(p))Zd;if(V1>B)Qa=Yz 32.,Qa*1.35);Vl{Qa=Xh 1.,Qa*.91)Zr scoreF(p)>s.F()+1.e-12)s.Wz p),Ym}}}Yt apply(Zl,Va,Za stop){Y7 Zp<stop){Z3[l,r]=select(s,Vd)Y9 a=r-l;scan(s,Vd,l,l+a,Zv(2),stop);}}};Yd polish(Zl,Hh){Z8>firstSucc(N),lastPred(N);Ys Hd=Hg Y7 Hd&&Zp<Zz){Hd=Zt Zb Ui<N&&Zp<Zz;a++)Zb Wr=1;Wr<=4;Wr++)Zb dir=0;dir<2;dir++)Zb d=1;d<N;d++){Uh m;X5=0;if(dir==0){Us=a;Kb=a+Wr;Uc=Kb+d-1;}Vl{Kb=a;Uc=a+Wr-1;Us=a-d;Vm Us<0||Uc>=N||Kb>Uc)Xf Wp Zr Uj,1)>Wg&&Q6(Kd){Vq;Hd=Hg}Vm Zp>=Zz)Xf W4 Ya fs=N,lp=-1;Zb v:K1[Uy]])fs=Yz fs,Vy)Yy u:V7[Uy]])lp=Xh lp,Ko);firstSucc[i]=fs;lastPred[i]=lp;}Zb Ui+2<N&&Zp<Zz;++a Ya x=Z5[a],cMax=Yz{Hk,hi[x],firstSucc[a]-1})Yy c=a+2;c<=cMax;++c Ya y=Z5[c]Zr lo[y]>a||lastPred[c]>=a Zf Uh m{};X5=1;Us=a;Kb=-1;Uc=c;deltaSwap(Kd Zr Uj,1)>Wg&&feasibleSwap(Kd){Vq;Hd=Hg Xf}}}}Ym}Yd considerRoute(Zs&Qb,Qu&Wh){Zs Qc;Qc.Wz Wh);Ys improves=Qb.Xb>B?Qc.Xb<Qb.Xb:Qc.Xb<=B&&Qc.F()>Qb.F()+Wg;if(improves&&X1(Wh)){Qb=std::move(Qc);Yv(Qb);}}Yd mergeChains(Zl,Va,Zc Xz,Zc Xd,Za He){Yr Chain{Z8>jobs,required;Zg<ll>Wb{0};}Uq[2];Z8>color(N,-1),Qi(N,0)Y9 X2=0;V4 run=1+Zv(6)Yy k=Xz;k<Xd;Ya stop=Yz Xd,k+1+Zv(run))Zj;k<stop;++k Jr=X0;Chain&c=Uq[X2];color[v]=X2;c Qe.Kx;Qi[v]=Zc(c Qe Yi);c.Wb.Zn c.Wb.Hj+Kn);}X2^=1;Vm Uq[1]Qe.Xe)Zd;Zb d=0;d<2;++d)Zb v:Uq[d]Qe Ya need Qz u:Vz)if(color[u]==1-d)need=Xh need,Qi[u]);Uq[d].required.Zn need);}V4 n0=Uq[0]Qe Yi,n1=Uq[1]Qe Yi,stride=2*(n1+1);Vb Xj=-1e100;Zg<Za>dp((n0+1)*stride,Xj);Zg<Z1 char>Qr(dp Yi,0);V4 Vv=Ux(Xz-1),after=Ux(Xd);Vb gainWeight=V0 s.G);Z3 arc=Xv u,W3 gainWeight*sv(Jg V6(Jg;};dp[0]=dp[1]=0;Yb<=n0;++i)X6<=n1;++j Ya Wc=i*stride+2*j,k=Xz+i+j;if(dp[Wc]==Xj&&dp[Wc+1]==Xj X4 prev0=i?Uq[0]Qe[i-1]:Vv,prev1=j?Uq[1]Qe[j-1]:Vv;ll ctx=L0+Yo[Xz]+Uq[0].Wb[i]+Uq[1].Wb[j]Yy d=0;d<2;++d Ya h=d?j:i,other=d?i:j;Zi Chain&c=Uq[d]Zr h==Zc(c Qe Yi)||c.required[h]>other X4 v=c Qe[h]Zr k<Vw||k>Vt Wm f0=dp[Wc]+arc(prev0,v),f1=dp[Wc+1]+arc(prev1,v)Y9 dest=d?Wc+3:Wc+stride;dp[dest]=Xh f0,f1)-He*Za(ctx*Vx)/B;Qr[dest]=f1>f0;}}Zc i=n0,j=n1,off=i*stride+2*j;Zc d=dp[off+1]+arc(Uq[1]Qe.Hj,after)>dp[off]+arc(Uq[0]Qe.Hj,after);Z8>p=Z5;V9=Xd-1;k>=Xz;--k Ya Ql
=Qr[i*stride+2*j+d];Km=d?Uq[1]Qe[--j]:Uq[0]Qe[--i];d=Ql;}Um;}Yd Hf(Zl,Va,Zc Yw,Zc maxRun,Za He,Hh){Yr Unit{Zc begin,end,earliest,latest;ll Wb,Zy;};Zg<Unit>Up;Z8>owner(N)Ug Ya b=Yz N,a+1+Zv(maxRun));Unit u{a,b,0,N,Uu,Uz}Yy h=a;h<b;++h Jr=Z5[h];owner[v]=Up Yi;u.earliest=Xh u.earliest,Vw-(h-a));u.latest=Yz u.latest,Vt-(h-a));}Up.Zn u);a=b;}V4 n=Up Yi;Yw=Yz Yw,n);V4 masks=1<<(Yw-1),Jn=2*Yw,Ww=masks*Jn;Vb Xj=-1e100;Z8>needed(n*Yw,0)Yy Xx=0;Xx<n;++Xx)Zb t=0;t<Yw&&Xx+t<n;++t){Zi Unit&u=Up[Xx+t]Yy h=u.begin;h<u.end;++h)Zb p:V7[Z5[h]]Ya idx=owner[p]Zr idx>=Xx&&idx!=Xx+t)needed[Xx*Yw+t]|=1<<(idx-Xx);}}Vb V3=V0 s.G);Zg<Za>link(n*(4*Yw+1))Yy Ui<n;++a)Zb b=Xh 0,a-2*Yw);b<Yz n,a+2*Yw+1);++b Ya x=Z5[Up[a].end-1],y=Z5[Up[b].begin];link[a*(4*Yw+1)+2*Yw+b-a]=V3*sv(x,y)V6(x,y);}Zg<Za>dp(Ww,Xj),Y4(Ww);Zg<Z1 J3>back((n+1)*Ww);Z8>Y1(masks),advance(1<<Yw)Yy m=1;m<masks;++m)Y1[m]=Y1[m>>1]+(m&1)Yy m=1;m<(1<<Yw);++m)advance[m]=(m&1)?1+advance[m>>1]:0;dp[Yw-1]Qz Ja=0;Ja<n;++Ja Xa(Ja&7)==0&&Jv;fill(Y4.Yl,Y4.Qn,Xj)Yy m=0;m<masks;++m Ya Xx=Ja-Y1[m]Zr Xx<0||Xx>=n X4 Jb=m<<1;if(n-Xx<Yw&&(Jb>>(n-Xx))X4 Wt=Up[Xx].begin;ll ctx=L0+Yo[Wt]Yy U5=Jb;U5;U5&=U5-1){Zi Z3&u=Up[Xx+Xr(U5)];Wt+=u.end-u.begin;ctx+=u.Wb Ws Jo=((1<<Yz Yw,n-Xx))-1)&~Jb Zj;Jo;Jo&=Jo-1 Ya t=Xr(Jo),b=Xx+t Zr(needed[Xx*Yw+t]&~Jb)||Wt<Up[b].earliest||Wt>Up[b].latest X4 combined=Jb|(1<<t),Q8=advance[combined],dest=(combined>>(Q8+1))*Jn+Yw+t-Q8;Za Z4=Xj;Zc Q5 Qz z=0;z<Jn;++z Qf Qq=dp[m*Jn+z]Zr Qq==Xj X4 a=Xx+z-Yw;if(a>=0)Qq+=link[a*(4*Yw+1)+2*Yw+b-a]Zr Qq>Z4){Z4=Qq;Q5=m*Jn+z;}Vm Z4==Xj Zf Z4-=He*Za(ctx*Up[b].Zy)/B;if(Z4>Y4[dest]){Y4[dest]=Z4;back[(Ja+1)*Ww+dest]=Q5;}}}dp.Qk(Y4)Ws z=max_element(dp.Yl,dp.Yl+Jn)-dp.Yl Zr dp[z]==Xj)Zd;Z8>p(N)Y9 end=N;Zb Ja=n;Ja>0;--Ja Ya Xx=Ja-Y1[z/Jn],idx=Xx+z%Jn-Yw;Zi Z3&u=Up[idx];end-=u.end-u.begin;copy(Z5.Yl+u.begin,Z5.Yl+u.end,p.Yl+end);z=back[Ja*Ww+z];}Um;}Yd exactBudget(Zl Xa N>18||s.Xb<=B)Zd;V4 Wy=1<<N;Zg<ll>ctx(Wy,L0),Z4(Wy,B+1);Zg<Z1 char>Qr(Wy);Z8>need(N,0);Ur)Zb p:Vz)Jh|=1<<p;Z4[0]Qz Vr=0;Vr<Wy;++Vr Xa Vr)ctx[Vr]=ctx[Vr&(Vr-1)]+O[Xr(Vr)]Zr Z4[Vr]>B X4 Wt=Qs(Vr)Yy Xz=(Wy-1)^Vr;Xz;Xz&=Xz-1 Jr=Xr(Xz)Zr(Jh&~Vr)||Wt<Vw||Wt>Vt Zf ll Xb=Z4[Vr]+ctx[Vr]*Wq Y9 dest=Vr|(1<<v)Zr Xb<Z4[dest]){Z4[dest]=Xb;Qr[dest]=v;}}Vm Z4.Hj<=B){Z8>p(N)Y9 Vr=Wy-1;V9=Hk;k>=0;--k){Km=Qr[Vr];Vr^=1<<Km;}s.Wz p);Ym}}Yd exactBitmaskDP(Zl,Hh Xa N<2||N>15||Jv;V4 Wy=1<<N;Zg<ll>ctx(Wy,L0)Yy m=1;m<Wy;++m)ctx[m]=ctx[m&(m-1)]+O[Xr(m)];Z8>need(N,0);Ur)Zb u:Vz)Jh|=1<<u;Z3 Ji>{Vb NEG=-1e100;Zg<Za>dp(Zq)Wy*N,NEG);Zg<uint8_t>par(Zq)Wy*N,255)Vj cw=Zy*Xl;Ur)if(!Jh&&Vw==0)dp[Zq)(1<<v)*N+v]=-cw*(Za)(L0*Wq)Yy m=1;m<Wy;++m Xa(m&1023)==0&&Jv{}Y9 Wt=Qs(m)Zr Wt>=N Zf ll c=ctx[m];Vb*Qj=&dp[Zq)m*N]Yy U5=((Wy-1)^m);U5;U5&=U5-1 Jr=Xr(U5)Zr(Jh&~m)||Wt<Vw||Wt>Vt Wm costTerm=cw*(Za)(c*Wq),J0=NEG;Zc bestU=-1;Zb ub=m;ub;ub&=ub-1 Qt=Xr(ub)Vj Qq=Qj[u]Zr Qq<=-1e90 Wm nv=Qq+V3*sv(Jg V6(Jg-costTerm;if(nv>J0){J0=nv;bestU=u;}Vm bestU>=0){Zx idx=Zq)(m|(1<<v))*N+v;if(J0>dp[idx]){dp[idx]=J0;par[idx]=(uint8_t)bestU;}}}}Zc bestLast=-1;Za bestVal=NEG;Ur Qf Qq=dp[Zq)(Wy-1)*N+v]Zr Qq>bestVal){bestVal=Qq;bestLast=v;}Vm bestLast<0)Zd{};Z8>p(N)Y9 m=Wy-1,W6=bestLast;V9=Hk;k>=0;--k){Km=W6;Zc Ql=par[Zq)m*N+W6];m^=(1<<W6);W6=Ql;}Zd p;}Vj Zy=V2;Zb iter=0;iter<5&&Zp<Zz;++iter Qf V3=V0(Ue?s.G:Kj.G));Z3 p=Q1=V1;Um Zr c>B)K0>V2)Zy=Xh V2,0.5*(V2+Zy));}}J8 smallSearch(Zl,Hh){Z8>Wh(N),need(N);Ur)Zb u:Vz)Jh|=1<<u;Z1 visits=0;Ys stopped=Zt Z3 dfs=[&](Z3&&self,Zc k,Zc
Vr,ll ctx,ll Xb,Za g,Za e)->Yt{if((++visits&4095)==0&&Zp>=Zz)stopped=Hg if(stopped||Xb>B)Zd;if(k==N Qf f=logq(g)-Za(Xb)/B-0.002*e;if(f>U6){s.Wz Wh);Ym}Zd;}Ur)if(!(Vr&(1<<v))&&Vt<k)Zd;Ur Xa(Vr&(1<<v))||(Jh&~Vr)||Vw>k X4 Xy=k?Wh[k-1]:-1;Wh[k]=v;self(self,k+1,Vr|(1<<v),ctx+Kn,Xb+Vx*ctx+POUT[v]*Kn,g+sv(Xy,v),e+rv(Xy,v));}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;}Yd exactWindowDP(Zl,Hh Xa N<=15||Jv;Zg<Z8>>C(N+1);Zg<ll>forcedO(N+1,L0)Y9 maxC=0;Yn<=Hn){Ur Xa Vt<k)forcedO[k]+=Kn;Y0 Vw<k&&Vt>=k)C[k].Kx;}maxC=Xh maxC,Wn C[k]Yi)Zr maxC>20)Zd;}Zg<Z8>>bitOf(N+1,Z8>(N,-1));Yn<=Hn)Zb Hr<Wn C[k]Yi;++b)Hp[C[k][b]]=b;Z3 Ji>{Yr St{Zk Vr;X7 Xy;Za Qq;Zc Qr;};Zg<Zg<pair<X7,X7>>>K8(N+1);Zg<Zg<St>>lay(2);lay[0].Zn{0u,-1,0.0,-1});Ua HSIZE=1<<20,MAX_ST=24000;Zg<Zw>hkey(HSIZE,Hi);Z8>hval(HSIZE,-1),touched;touched.reserve(16384);Yn<Hn Xa(k&7)==0&&Jv{}Y9 mustBitMask=0,Jp=-1;Z8>elig;Ur)if(Vw<=k&&Vt>=k){elig.Kx Zr Vt==k Xa Hp[v]>=0)mustBitMask|=1<<Hp[v];Vl Jp=v;}}Zc szK=Wn C[k]Yi,nextBit[22]Yy Hr<szK;++b)nextBit[b]=bitOf[W2[C[k][b]];Yr EI{Zc v,ob,nb;Zk preq;};Zg<EI>einf;Zb v:elig){Ys blk=Zt Zk preq Qz u:Vz Xa Qm<k X4 bu=Hp[u]Zr bu>=0)preq|=1u<<bu;Vl{blk=Hg Xf}Vm!blk)einf.Zn{v,Hp[v],bitOf[W2[v],preq});}Z3&curL=lay[k&1];Z3&Jq=lay[!(k&1)];Jq.clear()Yy Wt:touched){hkey[Wt]=Hi;hval[Wt]=-1;}touched.clear()Yy si=0;si<Wn curL Yi;++si){Zi St&st=curL[si];Zk missM=Kw mustBitMask&~st.Vr;Zc nMiss=Qs(missM)+(Jp>=0?1:0)Zr nMiss>1 Zf ll ctx=forcedO[k];Zk mm=st.Vr,proj=0;Y7 mm Ya b=Xr(mm);mm&=mm-1;ctx+=O[C[k][b]]Y9 nb=nextBit[b]Zr nb>=0)proj|=1u<<nb;}for(Zi Z3&ei:einf Jr=ei.v;if(ei.ob>=0&&((st.Vr>>ei.ob)&1u)Zf if(nMiss==1 Xa Jp>=0 Xa v!=Jp Zf}Y0 ei.ob<0||!((missM>>ei.ob)&1u)Zf Vm(ei.preq&~st.Vr)!=0 Zf Zk nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Vj lk=st.Xy>=0?(V3*sv(st.Xy,v)V6(st.Xy,v)):0.0;Za nv=st.Qq+lk-Zy*Za(ctx*Wq)*Xl;Zw Wi=((Zw)nm<<10)|(Zw)(v+1)Y9 h=Jd Wi*0x9e3779b97f4a7c15ULL)>>(64-20));Y7 hkey[h]!=Hi&&hkey[h]!=Wi)h=(h+1)&(HSIZE-1)Zr hkey[h]==Hi){hkey[h]=Wi;hval[h]=Wn Jq Yi;touched.Zn h);Jq.Zn{nm,(X7)v,nv,si});}Vl{Zc ix=hval[h]Zr nv>Jq[ix].Qq){Jq[ix].Qq=nv;Jq[ix].Qr=si;}}}Vm Jq.Xe)Zd{}Zr Jq Yi>MAX_ST){J2(Jq.Yl,Jq.Yl+MAX_ST,Jq.Qn,[](Zi St&a,Zi St&b){Zd a.Qq>b.Qq;});Jq.U4(MAX_ST);}K8[W2.reserve(Jq Yi)Zj Z3&v:Jq)K8[W2.emplace_back(v.Xy,v.Qr);}Z3&fin=lay[N&1]Zr fin.Xe)Zd{}Y9 bi Qz i=1;i<Wn fin Yi;++i)if(fin[i].Qq>fin[bi].Qq)bi=i;Z8>ord(N)Y9 ci=bi;V9=N;k>=1;--k){ord[k-1]=K8[k][ci].Wx;ci=K8[k][ci].Xt;}Zd ord;}Vj Zy=V2;Zb it=0;it<5&&Zp<Zz;++it Qf V3=V0(Ue?s.G:Kj.G));Z3 p=Q1=V1 Vj prevBest=U6;Um Zr c>B)K0>V2)Zy=Xh V2,0.5*(V2+Zy));Y0 it>=1&&fabs(U6-prevBest)<Wg)Xf}}Zc main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Vb TL=atof(envs("ROUTE_TL","4.75"));RNG Vd(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);readAll();N=Wn Xs;L0=Xs;B=Xs;Qv.U4(N);O.U4(N);PIN.U4(N);POUT.U4(N);Qsum=0;Uf){Qv[i]=readReal();O[i]=Xs;PIN[i]=Xs;POUT[i]=Xs;Qsum+=Qv[i];anchorCost+=PIN[i]*L0+O[i]*POUT[i];}SR.assign(Zq)N*N,0)Kf<Zq)N*N;i++)SR[i]=Yz readMilli(),100000u)Kf<Zq)N*N;i++)SR[i]|=Yz readMilli(),1000u)<<17;Zc M=Wn Xs;K1.W1,{});V7.W1,{})Yy e=0;e<M;e++Qt=Wn Xs-1,v=Wn Xs-1;K1[u].Kx;Vz.Zn u);}lo.U4(N);hi.U4(N);Uf){lo[i]=Wn Xs-1;hi[i]=Wn Xs-1;}U=Qsum+100.0*(Hk);Xl=V2/(Za)B;propagateWindows();Uf)data0[i]={Zc(O[i]),Zc(PIN[i]),X7(lo[i]),X7(hi[i])}Vj maxRowS Qz Ui<N;a++Qf m Qz Hr<N;b++)m=Xh m,sv(Qx);maxRowS+=m;}QG_EST=Xh V2,Qsum+0.7*maxRowS);toll=.15;slotPrices();edgePrices
(V2/QG_EST);Js;Zg<pair<string,Z8>>>Q3;Z8>edf=Kv[](Zc,W3 Vu(v);})Zr edf.Xe||!X1(edf)){V5 none(N,0);edf.clear();edfFrom(none,0,&edf);}Q3.Zn{"edf",edf})Zr N>1)Q3.Zn{"sidney",Q2(sidneyOrder(Yz TL*0.14,Zp+0.55)))})Zr N>1)Q3.Zn{"nn",Kv[](Zc Xy,W3 Xy<0?1e-9*Vu(v):wEdge(Xy,v);})})Vj Qp=0;if(N>1&&N<=600)Q3.Zn{"cc",Q2(cycleCoverPath(Qp))})Zr N>10)jointSeeds(Q3,Vd,TL*0.13);Zs W6;Ys have=Zt Za bestSeedF=-Z9;ll We=numeric_limits<ll>::Xh)Zj Z3&[name,p]:Q3 Xa!X1(p)Zf ll c=V1 Vj f=scoreF(p);Ys better=!have||(c<=B&&(We>B||f>bestSeedF))||(c>B&&We>B&&c<We)Zr better){W6.Wz p);have=Hg bestSeedF=f;We=c;}Vm!have Xa!X1(edf))Zd 1;W6.Wz edf);}Yv(W6);Ys exact=N<=10&&smallSearch(W6,TL*0.8)Zr N>=2&&!exact){exactBudget(W6)Zr N<=15)exactBitmaskDP(W6,Yz TL*0.30,Zp+0.6));Vl exactWindowDP(W6,Yz TL*0.25,Zp+0.45))Zr W6.Xb>B){Hf(W6,Vd,7,1,1e10,TL*0.2)Yy pass=0;pass<8&&W6.Xb>B&&Zp<TL*0.18;++pass)mergeChains(W6,Vd,0,N,1e6)Yy restart=0;W6.Xb>B&&Zp<TL*0.96;++restart){Zs attempt=W6;if(restart%3==1){Zi Z3&p=Q3[Zv(Q3 Yi)].Xt;if(X1(p))attempt.Wz p);}budgetPhase(attempt,Vd,Yz TL*0.96,Zp+TL*0.065))Zr attempt.Xb<W6.Xb)W6=std::move(attempt)Zr W6.Xb>B)Hf(W6,Vd,7,1+Zv(5),1e10,TL*0.96);}}Yv(W6);{Zc mobility=0;W4)mobility+=hi[i]-lo[i]Vj cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;anneal(W6,Vd,TL*(N<50?.962:cutoff),.7);W6=Ue?W6:Kj;if(N>=50&&!Ue Qf tm=Zp Zr net.n)net.solve(W6,Yz TL*.945,tm+TL*0.05));buildNetEdges()Vj preBF=U6;Ze Band w;w.apply(W6,Vd,TL*.98)Zr net.n&&U6>preBF+Wg&&Zp<TL*.990){W6=Kj;net.solve(W6,Yz TL*.992,Zp+TL*0.015),Xh 0,net.n-960));}}}Zs s=Ue?W6:Kj;polish(s,TL*0.994)Zr!Ue&&Zp<TL){s=Kj;polish(s,TL);}}Qu&out=Ue?W6.p:Kj.p;string buf Qh){buf+=to_string(out[mirrored?Hk-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;}
