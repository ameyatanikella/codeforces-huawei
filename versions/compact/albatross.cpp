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
#define Zn WindowPenalty
#define Zo State
#define Zp false;
#define Zq ;if(
#define Zr shortlist
#define Zs rng.range
#define Zt uint64_t
#define Zu elapsed()
#define Zv unsigned
#define Zw pressure
#define Zx (size_t
#define Zy size_t
#define Zz deadline
#define Z0 price
#define Z1 range
#define Z2 s.p
#define Z3 auto
#define Z4 best
#define Z5 [505]
#define Z6 Ze inline
#define Z7 Zb i=0;i
#define Z8 Zg<Zc
#define Z9 numeric_limits<Za>::infinity()
#define Ya Zb v=0;v<N;
#define Yb ){Zc
#define Yc Zd Zp
#define Yd Ze void
#define Ye Zb u=0;u<N;u++)
#define Yf Zb u=0;u<N;u++
#define Yg Zk,Zh Move&m
#define Yh Zb k=0;k
#define Yi s.invQG
#define Yj s.pos
#define Yk .size()
#define Yl begin()
#define Ym offerBest(s);
#define Yn s.PO
#define Yo Zb u=0;u<N;
#define Yp struct
#define Yq void
#define Yr Zd true;
#define Ys next
#define Yt bool
#define Yu count
#define Yv Zh Zk
#define Yw s.PP
#define Yx offerBest
#define Yy width
#define Yz right
#define Y0 Zb k
#define Y1 else if(
#define Y2 min(
#define Y3 precedenceBlock(s
#define Y4 (Zc a,Zc b)
#define Y5 recent
#define Y6 while(
#define Y7 prefix
#define Y8 ){if(
#define Y9 sizeof(Zc)
#define Xa Zb j=0;j
#define Xb Zb a=0;a
#define Xc cost
#define Xd ;Zc
#define Xe distance
#define Xf IN[IP]>='0'&&IN[IP]<='9')
#define Xg left
#define Xh weight
#define Xi Yb a=m.a,b=m.b,c
#define Xj break;
#define Xk max(
#define Xl impossible
#define Xm 524287)
#define Xn Z7<N;i++
#define Xo __builtin_ctzll
#define Xp value
#define Xq diff
#define Xr fraction
#define Xs mainPass
#define Xt empty()
#define Xu readInt()
#define Xv )Zf Zc
#define Xw second
#define Xx m.type
#define Xy INV_B
#define Xz start
#define X0 front
#define X1 Z2[k]
#define X2 last
#define X3 side
#define X4 validOrder
#define X5 int16_t
#define X6 preferred
#define X7 forbidden
#define X8 RNG&rng
#define X9 rng.Ys()
#define Va rng
#define Vb total
#define Vc iters
#define Vd 131071)
#define Ve scale
#define Vf Ze Za
#define Vg Ze Zc
#define Vh Zh Za
#define Vi }if(
#define Vj Zb v:succ
#define Vk else
#define Vl delta
#define Vm netEdgeTotal
#define Vn ;Za
#define Vo [&](Zc
#define Vp &65535
#define Vq applyMove(s,m)
#define Vr Zb u:pred[v]
#define Vs mask
#define Vt >>17)
#define Vu hi[v]
#define Vv smithRatio
#define Vw before
#define Vx Yj[v]
#define Vy Zg<char>
#define Vz coalFwd
#define V0 constexpr Zc
#define V1 m.c
#define V2 lo[v]
#define V3 x=Z2[a],y=Z2
#define V4 m.a
#define V5 Ya v++)if
#define V6 Move
#define V7 Zh Zc
#define V8 PIN[v]
#define V9 deltaF(s,m
#define Ua Zb b=0;b
#define Ub (IN[IP++]-'0')
#define Uc frac
#define Ud ;Zb
#define Ue clamp(
#define Uf s.at
#define Ug dGi;s.Ei+=m.dEi;s.syncGE(
#define Uh 1.0
#define Ui coalBwd
#define Uj units
#define Uk chain
#define Ul Za Z0,Za Zw
#define Um Yn[b]-Yn[a]
#define Un .001+38*Y2.01,Yi)
#define Uo __builtin_ctz
#define Up Z2[i
#define Uq prepareIncoming()
#define Ur -0.002*rv
#define Us Yw[b]-Yw[a]
#define Ut fullCost(p)
#define Uu accepted
#define Uv makeCandidates()
#define Uw r.Z1
#define Ux IN[IP]==
#define Uy Zc v){Zd
#define Uz BEST.p.Xt
#define U0 resize
#define U1 BEST_F
#define U2 invT
#define U3 freeAll
#define U4 multiplier
#define U5 reject
#define U6 memory0
#define U7 tokens
#define U8 offset
#define U9 fill_n
#define Wa bestSeedCost
#define Wb u][v]
#define Wc 1e-12
#define Wd order
#define We key
#define Wf carry
#define Wg slope
#define Wh feasibleSamples
#define Wi Z6 Yt
#define Wj (Zc)
#define Wk Y0=a;k<b;k++
#define Wl BEST
#define Wm ;}Zc
#define Wn deltaBlock(s,m)
#define Wo len
#define Wp depth
#define Wq BADN
#define Wr cells
#define Ws first
#define Wt init(
#define Wu >>32)
#define Wv Ya++v
#define Ww assign(N
#define Wx Zn::Xe
#define Wy k+1]
#define Wz s,m)
#define W0 Z7<N;++i
#define W1 Xc+=m.dC;s.Gi+=m.Ug)
#define W2 rebuild
#define W3 prevDepth
#define W4 costPrice
#define W5 incumbent
#define W6 candidate
#define W7 1ULL<<
#define W8 .jobs
#define W9 ){Za
#define Qa )Zf Za
#define Qb Va.uni()
#define Qc i][j]
#define Qd ;Yh<N;k++
#define Qe pred
#define Qf rank
#define Qg swap
#define Qh hi[u]
#define Qi considerRoute
#define Qj end()
#define Qk Y5.Yu
#define Ql a,b)
#define Qm Uh/Xk Uh,Qsum
#define Qn memcpy
#define Qo pos
#define Qp row
#define Qq coverBound
#define Qr win
#define Qs parent
#define Qt Zh Z8>
#define Qu ;memmove(p
#define Qw v=Y5.Ys[u]
#define Qx cutoff=Xk 0.,ans.We-noise)-center
#define Qy bits
#define Qz repairToward
#define Q0 seeds
#define Q1 alpha
#define Q2 prior
#define Q3 feasibleMove
#define Q4 from
#define Q5 prev
#define Q6 shift
#define Q7 dueOrder
#define Q8 layer
#define Q9 selected
#define Ja Yb u
#define Jb m.dGi
#define Jc Zc((
#define Jd m.dEi
#define Je m.b
#define Jf O[v]
#define Jg cur
#define Jh >>19)
#define Ji alternatives(s);Uv;initQ(Zr);Uq
#define Jj gap
#define Jk edgeScale
#define Jl coin
#define Jm span
#define Jn available
#define Jo mustFresh
#define Jp nxtL
#define Jq Z2.data()
#define Jr s,Va,m
#define Js refreshValues(s);refreshBad(s)
#define Jt v=0;Y6 Xf v=v*10
#define Ju x=Z2[p1],y=Z2[p2
#define Jv Yg Xi=m.j,d=V1+1
#define Jw PREFN
#define Jx nth_element
#define Jy short
#define Jz netEdgeFreq
#define J0 netStrength
#define J1 job
#define J2 Ze Z8
#define J3 Ze Yt
#define J4 Zh Yg
#define J5 Zh{Zd
#define J6 lo[u]
#define J7 u,v)
#define J8 r.Ys()
#define J9 Zj Zy i=0;i
#define Ka ;Zh Zi M=0x1FFFFu;Jb=Jc n1&M)
#define Kb 56&15)<activeP&&na)u=active[(
#define Kc .001
#define Kd val
#define Ke Mask
#define Kf m.dC
#define Kg Yj[u]
#define Kh y==x||y==x+1)Yc
#define Ki Y4{Zd(a<0||b<0)
#define Kj changed
#define Kk .000002
#define Kl ranking
#define Km choices
#define Kn scheduleBy(
#define Ko (Zi)
#define Kp Zm v)
#define Kq Zk,Zn&w
#define Kr ;Xb<N;a++
#define Ks flow
#define Kt remCount
#define Ku lambda
#define Kv precedenceSwap
#define Kw edgePrices
#define Kx credit
#define Ky gain
#define Kz trace
#define K0 high
#define K1 unit
#define K2 generation
#define K3 minbin
#define K4 improved
#define K5 costWeight
#define K6 frontierSearch
#define K7 true;
#define K8 ~0ULL
#define K9 back()
#define Ha template<class
#define Hb net.n
#define Hc Xs&&Zr
#define Hd Qr.Vb
#define He p[k]
#define Hf N;++k
#define Hg crossed[u]
#define Hh bitOf[k]
#define Hi pair<Zc,Zc
#define Hj temp+(b-a)
#define Hk Yb p1=V4,p2=V1
#define Hl V6 m Zq!propose(Jr)Qa d=V9
#define Hm Za)Gi*0.001;E=(Za)Ei*0.001
#define Hn ;Jd=Jc n1 Vt+(n2 Vt+(n3 Vt
#define Ho Jd+=Jc t Vt+(z Vt)-Jc l Vt
#define Hp Wf>=0?Wf:coins[X9&4095]/U2
#define Hq >>16
#define Hr N-1
Yp RNG{Zt s;explicit RNG(Zt x):s(x?x:88172645463325252ULL){}Zt Ys(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Za uni(){Zd(Ys()>>11)*(Uh/9007199254740992.0)Wm Z1(Zc n){Zd Wj(((Ys()Wu*(Zt)Ko n)Wu;}};Ze Zh char*envs(Zh char*k,Zh char*d){Zh char*v=getenv(k);Zd v?v:d;}Ze Vy IN;Ze Zy IP=0;Yd readAll(){IN.U0(1<<22);Zy Wo=0 Zj;;Y8 Wo==IN Yk)IN.U0(IN Yk*2);Zy r=fread(IN.data()+Wo,1,IN Yk-Wo,stdin)Zq r==0)Xj Wo+=r;}IN.U0(Wo);IN.Zm 0);}Yd skipWs(){Y6 IN[IP]&&(Ux' '||Ux'\n'||Ux'\r'||Ux'\t'||Ux'\v'||Ux'\f'))IP++;}Ze ll Xu{skipWs();ll Jt+Ub;Zd v;}Ze Zi readMilli(){skipWs();Zi Jt+Ko Ub;v*=1000;if(Ux'.'){IP++;Zi Ve=100;Y6 Xf{v+=Ve*Ko Ub;Ve/=10;}}Zd v;}Vf readReal(){skipWs()Vn Jt+Ub Zq Ux'.'){IP++Vn f=0.1;Y6 Xf{v+=Ub*f;f*=0.1;}}Zd v;}Vg N;Ze ll L0,B;Ze Zg<Za>Qv;Ze Zg<ll>O,PIN,POUT;Ze Zg<Zi>SR;Ze Zg<Z8>>succ,Qe;J2>lo,hi;Vf Qsum,U;Z6 Zi sr Ki?0u:SR[Zx)a*N+b];}Z6 Za sv Ki?0.0:(Za)(SR[Zx)a*N+b]&0x1FFFFu)*0.001;}Z6 Za rv Ki?0.0:(Za)(SR[Zx)a*N+b]Vt*0.001;}Z6 Za logq(Za G){Zd U==0?0.0:log(Xk Qsum+G,Wc));}Vf Xy=Uh;Z6 Za dlogqFast(Za G,Za invQG,Za dG Y8 U==0)Zd 0.0;if(invQG>Uh||Qsum+G+dG<Uh)Zd logq(G+dG)-logq(G)Vn x=dG*invQG;if(x>=0.05||x<=-0.05)Zd logq(G+dG)-logq(G);Zd x*(Uh-x*(0.5-x*(Uh/3.0-x*0.25)));}Z6 Za fastAccept(Za z W9 zc=z>-20.0?z:-20.0;zc=zc<0.0?zc:0.0;int32_t Qy=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Qn(&r,&Qy,sizeof r)Vn v=z>-20.0?(Za)r:0.0;Zd z>=0.0?Uh:v;}J3 mirrored;Ze ll anchorCost;Ze ll fullCost(Qt&p){ll ctx=0,c=anchorCost;Zb a:p){c+=PIN[a]*ctx;ctx+=O[a];}Zd c;}Yd fullGEi(Qt&p,ll&Gi,ll&Ei){Gi=Ei=0;Yh+1<N;k++){Zi v=SR[Zx)He*N+p[Wy];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Yd fullGE(Qt&p,Za&G,Za&E){ll Gi,Ei;fullGEi(p,Gi,Ei);G=(Hm;}Vf scoreF(Qt&p W9 G,E;fullGE(p,G,E);Zd logq(G)-(Za)Ut/(Za)B-0.002*E;}J3 X4(Qt&p Y8(Zc)p Yk!=N)Yc Z8>Qo(N,-1)Qd Y8 He<0||He>=N||Qo[He]!=-1)Yc Qo[He]=k;}Ye{if(Qo[u]<J6||Qo[u]>Qh)Yc Vj[u])if(Qo[u]>=Qo[v])Yc}Yr}Yp Data{Zc o,p;X5 e,l;};Ze Data data0 Z5;J2>topo;Vg ANC_W=0;Ze Zg<Zt>ANC_BS,DESC_BS;Wi isAnc Y4{Zd(ANC_BS[Zx)a*ANC_W+(b>>6)]>>(b&63))&1ULL;}Wi hasInter Y4{Zh Zt*da=&DESC_BS[Zx)a*ANC_W],*ab=&ANC_BS[Zx)b*ANC_W]Ud w=0;w<ANC_W;++w)if(da[w]&ab[w])Yr Yc}Wi canBeAdj Y4{Zd a!=b&&!isAnc(Ql&&Xk lo[a]+1,lo[b])<=Y2 hi[a]+1,hi[b])&&!hasInter(Ql;}Yd propagateWindows(){Z8>indeg(N,0);Ye Vj[u])indeg[v]++;topo.clear();Z8>st;Ye if(!indeg[u])st.Zm u);Y6!st.Xt Ja=st.K9;st.pop_back();topo.Zm u);Vj[u])if(--indeg[v]==0)st.Kp Wm W=(N+63)/64;ANC_W=W;Zg<Zt>desc(Zx)N*W,0),anc(Zx)N*W,0)Ud i=Hr;i>=0;i--Ja=topo[i];Vj[u]){desc[Zx)u*W+v/64]|=W7(v%64)Ud w=0;w<W;w++)desc[Zx)u*W+w]|=desc[Zx)v*W+w];}}Xn Yb v=topo[i];Vr){anc[Zx)v*W+u/64]|=W7(u%64)Ud w=0;w<W;w++)anc[Zx)v*W+w]|=anc[Zx)u*W+w];}}ANC_BS=anc;DESC_BS=desc;Z3 members=[&](Zh Zg<Zt>&bs,Zc u){Z8>out;Zb w=0;w<W;w++){Zt x=bs[Zx)u*W+w];Y6 x Yb b=Xo(x);out.Zm w*64+b);x&=x-1;}}Zd out;}Ud round=0;round<4;round++){Yt Kj=Zp Zb i=Hr;i>=0;i--Ja=topo[i];Z8>d=members(desc,u)Zq d.Xt)Zf Z8>hs;Zb v:d)hs.Zm Vu);sort(hs.Yl,hs.Qj)Xd Z4=Qh Zj Zy k=0;k<hs Yk;k++)Z4=Y2 Z4,hs[k]-Wj(k+1))Zq Z4<Qh){Qh=Z4;Kj=K7}}Xn Yb v=topo[i];Z8>a=members(anc,v)Zq a.Xt)Zf Z8>ls;Zb u:a)ls.Zm J6);sort(ls.rbegin(),ls.rend())Xd Z4=V2 Zj Zy k=0;k<ls Yk;k++)Z4=Xk Z4,ls[k]+Wj(k+1))Zq Z4>V2){V2=Z4;Kj=K7}Vi!Kj)Xj}}J3 edfFrom(Zh Vy&placed,Zc Xz,Z8>*out=nullptr){Z8>indeg(N,0);Ye if(!placed[u])Vj[u])indeg[v]++;Zg<Z8>>bucket(N+1);priority_queue<Hi>,Zg<Hi>>,greater<Hi>>>ready;Z3 release=Vo v,Zc k Y8 V2<=k)ready.push({Vu,v});Vk bucket[V2].Kp;};Ye if(!placed[u]&&indeg
[u]==0)release(u,Xz);Y0=Xz;k<N;k++){Zb v:bucket[k])ready.push({Vu,v});bucket[k].clear()Zq ready.Xt)Yc Z3[h,v]=ready.top();ready.pop()Zq h<k)Yc if(out)out->Kp Ud w:succ[v])if(--indeg[w]==0)release(w,k+1);}Yr}Ha Priority,class OnPick>J2>listSchedule(Priority priority,OnPick onPick){Z8>incoming(N),due(N),Wd;Vy placed(N);Wv){incoming[v]=Qe[v]Yk;++due[Vu];}Yh<Hf Yb Yu=0,cut=k Zj;cut<N;++cut){Yu+=due[cut]Zq Yu>=cut-k+1)Xj}Zc Z4=-1,X2=k?Wd.K9:-1;Za Xp=-Z9;Wv Y8 placed[v]||incoming[v]||V2>k||Vu>cut||Vu<k Qa x=priority(X2,v)Zq x>Xp){Z4=v;Xp=x;}Vi Z4<0)Zd{};Wd.Zm Z4);placed[Z4]=1;--due[hi[Z4]];Vj[Z4])--incoming[v];onPick(Z4);}Zd Wd;}J2>Kn Zh function<Za(Zc,Zc)>&priority){Zd listSchedule(priority,[]Wj{});}J2>Qz(Qt&desired){Z8>Qf(N)Qd)Qf[desired[k]]=k;Zd Kn Vo,Uy-(Za)Qf[v];});}Vf QG_EST=Uh;Z6 Za wEdge Y4{Zd sv(Ql-0.002*QG_EST*rv(Ql;}Vf Vv(Uy Jf==0?1e18:(Za)V8/(Za)Jf;}Yp Dinic{Yp E{Zc to;Za cap;Zc rev;};Zg<Zg<E>>g;Z8>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Yq add(Zc a,Zc b,Za c){g[a].Zm{b,c,Wj g[b]Yk});g[b].Zm{a,0,Wj g[a]Yk-1});}Yt bfs(Zc s,Zc t){fill(lvl.Yl,lvl.Qj,-1);lvl[s]=0;Z8>q{s}J9<q Yk;i++)for(Z3&e:g[q[i]])if(e.cap>Wc&&lvl[e.to]<0){lvl[e.to]=lvl[q[i]]+1;q.Zm e.to);}Zd lvl[t]>=0;}Za dfs(Zc v,Zc t,Za f Y8 v==t)Zd f;Zb&i=it[v];i<Wj g[v]Yk;i++){E&e=g[v][i]Zq e.cap>Wc&&lvl[e.to]==lvl[v]+1 W9 d=dfs(e.to,t,Y2 f,e.cap))Zq d>Wc){e.cap-=d;g[e.to][e.rev].cap+=d;Zd d;}}}Zd 0;}Za Ks(Zc s,Zc t W9 f=0;Y6 bfs(s,t)){fill(it.Yl,it.Qj,0);Y6 Za d=dfs(s,t,1e300))f+=d;}Zd f;}Vy sourceSide(Zc s){Vy seen(g Yk,0);Z8>q{s};seen[s]=1 J9<q Yk;i++)for(Z3&e:g[q[i]])if(e.cap>Wc&&!seen[e.to]){seen[e.to]=1;q.Zm e.to);}Zd seen;}};J2>smithWithin(Zh Vy&inSet){Z8>Xg(N,0);V5(inSet[v])Vr)if(inSet[u])Xg[v]++;priority_queue<pair<Za,Zc>>pq;V5(inSet[v]&&!Xg[v])pq.push({Vv(v),-v});Z8>out;Y6!pq.Xt Yb v=-pq.top().Xw;pq.pop();out.Kp Ud w:succ[v])if(inSet[w]&&--Xg[w]==0)pq.push({Vv(w),-w});}Zd out;}J2>sidneyOrder(Za Zz){Vy rem(N,1)Xd Kt=N;Z8>out;Y6 Kt>0&&Zu<Zz){Z8>avail;V5(rem[v]){Yt ok=K7 Vr)if(rem[u]){ok=Zp Xj}if(ok)avail.Kp Wm zero=-1;Zb v:avail)if(Jf==0){zero=v;Xj}if(zero>=0){out.Zm zero);rem[zero]=0;Kt--;Zf}Zc bestV=avail[0]Ud v:avail)if(Vv(v)>Vv(bestV))bestV=v;Vy A(N,0);A[bestV]=1;Za Ku=Vv(bestV),Ve=1;V5(rem[v])Ve+=V8+Ku*Jf Ud iter=0;iter<40;iter++Yb s=N,t=N+1;Dinic d(N+2)Vn Qo=0;V5(rem[v]W9 w=V8-Ku*Jf Zq w>0){d.add(s,v,w);Qo+=w;}Y1 w<0)d.add(v,t,-w);Vr)if(rem[u])d.add(v,u,1e300);}Za f=d.Ks(s,t)Zq Qo-f<=1e-9*Ve)Xj Vy X3=d.sourceSide(s),C(N,0)Vn sp=0,so=0;Zc cnt=0;V5(rem[v]&&X3[v]){C[v]=1;sp+=V8;so+=Jf;cnt++;Vi!cnt||so<=0)Xj Za nl=sp/so;if(nl<=Ku*(1+Wc))Xj Ku=nl;A=C;}Z8>part=smithWithin(A)Ud v:part){out.Kp;rem[v]=0;Kt--;}Vi Kt>0)Zb v:smithWithin(rem))out.Kp;Zd out;}Yd jointSeeds(Zg<pair<string,Z8>>>&Q0,X8,Za Zz){Zg<ll>extra(N*N),initial(N);Yo++u)Wv){ll inversion=Xk 0LL,Jf*PIN[u]-O[u]*V8);extra[u*N+v]=inversion;initial[v]+=inversion;}Vh prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zj Za Z0:prices Y8 Zu>Zz)Xj Z3 loss=initial;Z3 Xp=Vo X2,Uy wEdge(X2,v)/QG_EST-Z0*Za(loss[v])/B+0.04*Qb/N;};Z3 picked=Vo u){Wv)loss[v]-=extra[u*N+v];};Z3 Wd=listSchedule(Xp,picked)Zq X4(Wd))Q0.Zm{"joint",std::move(Wd)});}}J2>assignment(Zh Zg<Za>&w,Zc n,Za sign){Vh INF=Z9;Zg<Za>u(n+1,0),v(n+1,0),minv(n+1);Z8>p(n+1,0),way(n+1,0);Vy used(n+1)Ud i=1;i<=n;i++){p[0]=i;Zc j0=0;fill(minv.Yl,minv.Qj,INF);fill(used.Yl,used.Qj,0);do{used[j0]=1;Zc i0=p[j0],j1=0;Za Vl=INF;Vh*Qp=&w[Zx)(i0-1)*n]Ud j=1;j<=n;j++)if(!used
[j]W9 Jg=sign*Qp[j-1]-u[i0]-v[j]Zq Jg<minv[j]){minv[j]=Jg;way[j]=j0;Vi minv[j]<Vl){Vl=minv[j];j1=j;}}Xa<=n;j++)if(used[j]){u[p[j]]+=Vl;v[j]-=Vl;}Vk minv[j]-=Vl;j0=j1;}Y6 p[j0]!=0);do{Zc j1=way[j0];p[j0]=p[j1];j0=j1;}Y6 j0);}Zd p;}J2>cycleCoverPath(Za&Qq Yb n=N+1;Vh FORBID=-1e7;Zg<Za>w(Zx)n*n,FORBID)Kr)Ua<N;b++Y8!canBeAdj(Ql)Zf w[Zx)a*n+b]=wEdge(Ql;}Ya v++Y8 V2==0)w[Zx)N*n+v]=0;if(Vu==Hr)w[Zx)v*n+N]=0;}Z3 p=assignment(w,n,-1);Z8>nxt(n)Ud j=1;j<=n;j++)nxt[p[j]-1]=j-1;Qq=0;Xb<n;a++)Qq+=w[Zx)a*n+nxt[a]];Z8>cyc(n,-1);Z3 label=[&](){fill(cyc.Yl,cyc.Qj,-1)Xd c=0;Zb s=0;s<n;s++)if(cyc[s]<0 Yb x=s;Y6 cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;}Zd c;}Xd ncyc=label();Y6 ncyc>1 W9 Z4=-Z9;Zc ba=-1,bb=-1;Xb<n;a++W9 wa=w[Zx)a*n+nxt[a]]Ud b=a+1;b<n;b++)if(cyc[a]!=cyc[b]W9 g=w[Zx)a*n+nxt[b]]+w[Zx)b*n+nxt[a]]-wa-w[Zx)b*n+nxt[b]]Zq g>Z4){Z4=g;ba=a;bb=b;}}}Qg(nxt[ba],nxt[bb]);ncyc=label();}Z8>path;Zb x=nxt[N];x!=N;x=nxt[x])path.Zm x);Zd path;}Yp Zo{Z8>p,Qo;Zg<ll>PO,PP;ll Xc=0,Gi=0,Ei=0;Za G=0,E=0,invQG=Uh;Yq syncGE(){G=(Hm;invQG=(Qsum+G>=Uh)?(Uh/(Qsum+G)):2.0;}Yq Wt Qt&perm){p=perm;Qo.Ww,0);PO.Ww+1,0);PP.Ww+1,0);W2(0,Hr);Xc=Ut;fullGEi(p,Gi,Ei);syncGE();}Yq W2(Zc a,Zc c){Y0=a;k<=c;k++){Qo[He]=k;PO[Wy=PO[k]+O[He];PP[Wy=PP[k]+PIN[He];}}Za F()J5 logq(G)-(Za)Xc*Xy-0.002*E Wm at(Zc k)J5(k<0||k>=N)?-1:He;}};Yp V6{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z6 Yq deltaBlock(Yv,V6&m Xi=V1;Zc pa=Uf(a-1),x1=Z2[a],xb=Z2[b-1],y1=Z2[b],yc=Z2[c],nc=Uf(c+1);Zi o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Ka+(n2&M)+(n3&M))-Jc o1&M)+(o2&M)+(o3&M))Hn)-Jc o1 Vt+(o2 Vt+(o3 Vt);ll OA=Um,PA=Us,OB=Yn[c+1]-Yn[b],PB=Yw[c+1]-Yw[b];Kf=OB*PA-OA*PB;}Wi precedenceBlock(J4 Xi=V1,lenA=b-a,lenB=c-b+1;if(lenA<=lenB){Wk)Zb y:succ[X1]Yb q=Yj[y]Zq q>=b&&q<=c)Yc}}Vk{Y0=b;k<=c;k++)Zb x:Qe[X1]Yb q=Yj[x]Zq q>=a&&q<b)Yc}}Yr}Wi feasibleBlock(J4 Xi=V1,lenA=b-a,lenB=c-b+1;Wk)if(k+lenB>hi[X1])Yc Y0=b;k<=c;k++)if(k-lenA<lo[X1])Yc Zd Y3,m);}Z6 Yq applyBlock(Yg Yb*p=Jq+V4,x=Je-V4,y=V1+1-Je,t Z5 Zq x<y){Qn(t,p,Y9*x)Qu,p+x,Y9*y);Qn(p+y,t,Y9*x);}Vk{Qn(t,p+x,Y9*y)Qu+y,p,Y9*x);Qn(p,t,Y9*y);}s.W2(V4,V1);}Z6 Yq deltaSwap(Yv,V6&m Hk;Zc Ju],a=Uf(p1-1),b=Z2[p1+1],c=Z2[p2-1],d=Uf(p2+1);Zi o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Ka+(n2&M)+(n3&M)+(n4&M))-Jc o1&M)+(o2&M)+(o3&M)+(o4&M))Hn+(n4 Vt)-Jc o1 Vt+(o2 Vt+(o3 Vt+(o4 Vt);ll OM=Yn[p2]-Yn[p1+1],PM=Yw[p2]-Yw[p1+1];Kf=(O[y]-O[x])*PM+O[y]*PIN[x]+OM*PIN[x]-O[x]*PIN[y]-OM*PIN[y];}Wi Kv(J4 Hk,Ju]Ud z:succ[x]Yb q=Yj[z]Zq q>p1&&q<=p2)Yc}Zb z:Qe[y]Yb q=Yj[z]Zq q>=p1&&q<p2)Yc}Yr}Wi feasibleSwap(J4 Hk,Ju]Zq hi[x]<p2||lo[y]>p1)Yc Zd Kv(Wz;}Z6 Yq applySwap(Yg){Qg(Z2[V4],Z2[V1]);s.W2(V4,V1);}Z6 Zc pickDist(X8 Y8 N<=1)Zd 1;Zt r=X9;Zi hi32=Ko(r Wu,lo32=Ko r;Zc lim=(lo32<3435973837u)?Y2 Hr,12):(Hr);Zd 1+Wj(((Zt)hi32*Ko lim)Wu;}Ze Zg<Z8>>X6;J2>PREF,Jw;Vf res Z5,bid Z5,Xh Z5 Z5,Q1,bPrice,gammaX;Vg Wp;Vf tax Z5 Z5,toll;Ze ll prof Z5 Z5;Vg lowP Z5,highP Z5;Yd slotPrices(){Yf Yb l=0,n=0;ll a Z5;V5(u!=v Y8 isAnc(J7||Vu<=J6)++l;Y1!isAnc(v,u)&&V2<Qh)a[n++]=Jf*PIN[u]-O[u]*V8;}sort(a,a+n);ll*p=prof[u];p[l]=0;Yh<n;++k)p[l+Wy=p[l+k]+a[k]Xd x=lowP[u]=Xk l,J6),y=highP[u]=Y2 l+n,Qh);ll base=*min_element(p+x,p+y+1);Y0=x;k<=y;k++)He-=base;}Ye Ya v++Yb l=Xk lowP[u],lowP[v]-1),r=Y2 highP[u],highP[v]-1)Zq l>r){tax[Wb=1e5;Zf}Z3 f=Vo k){Zd prof[u][k]+prof[v][Wy;};Y6 l<r Yb m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Vk r=m;}tax[Wb=Xy*f(l);}}Yd Kw(Za
t){Q1=.72;bPrice=.55;gammaX=.48;Wp=4;Yo++u)Wv)Xh[Wb=canBeAdj(J7?sv(J7*t-.002*rv(J7-toll*tax[Wb:-1e9;Zb pass=0;pass<Wp;++pass){W0 W9 Z4=-1e6,Xw=Z4;Xa<N;++j W9 q=pass%2?Xh[j][i]-res[j]:Xh[Qc-bid[j]Zq q>Z4)Xw=Z4,Z4=q;Y1 q>Xw)Xw=q;Vi Xw<-10)Xw=Z4<-10?0:Z4;Za&x=pass%2?bid[i]:res[i];x=.55*x+.45*(bPrice*Xw+(1-bPrice)*Z4);}}}Yd alternatives(Yv){Yp Pair{Zc id=-1;Za a=-1e5,b=-1e5;Yq add(Zc v,Za z Y8 z>a)b=a,a=z,id=v;Y1 z>b)b=z;}Za get(Uy id==v?b:a;}};Pair Xg Z5,Yz Z5;Xn){Xg[i].a=Xg[i].b=res[i];Yz[i].a=Yz[i].b=bid[i];}Yh<12;k++){Pair x Z5,y Z5;Xn)Xa<N;j++W9 q=Xh[Qc Zq q<-10)Zf x[i].add(j,q-Yz[j].get(i));y[j].add(i,q-Xg[i].get(j));}Z3 mix=[](Pair&a,Pair b Y8 b.a<-10)Zd;if(b.b<-10)b.b=b.a;b.b=.6*b.b+.4*a.get(b.id);b.a=Xk b.b,.6*b.a+.4*a.a);a=b;};Xn)mix(Xg[i],x[i]),mix(Yz[i],y[i]);}Xn){res[i]=.32*res[i]+.34*(Xg[i].a+Xg[i].b);bid[i]=.32*bid[i]+.34*(Yz[i].a+Yz[i].b);}}Yd Uv{X6.Ww,{});Xb<N;++a){Z3&Qp=X6[a];Ua<N;++b)if(canBeAdj(Ql)Qp.Zm b)Xd Yu=Y2 24,Zc(Qp Yk));partial_sort(Qp.Yl,Qp.Yl+Yu,Qp.Qj,Vo x,Zc y){Zd Xh[a][x]-Q1*bid[x]>Xh[a][y]-Q1*bid[y];});Qp.U0(Yu);}PREF.assign(Zx)N*24,0);Jw.Ww,0);Xb<N;++a){Jw[a]=Wj X6[a]Yk;copy(X6[a].Yl,X6[a].Qj,PREF.Yl+Zx)a*24);}}Yp LinkHistory{Zc Ys Z5[16];Zv char pool Z5[16][16],options Z5[16];Yq indexRows(){Xn)Xa<Yu;j++Yb n=0;Yh<Yu;k++)if(Ys[i][k]>=0&&Ys[i][k]!=Ys[Qc)pool[Qc[n++]=k;options[Qc=n;}}Zc alternative(Zc i,Zc j,Zv seed Yb n=options[Qc;Zd n?pool[Qc[(seed*n)>>8]:j Wm Yu=0,slot=0;Yq save(Yv){W0)Ys[Up]][slot]=Uf(i+1);slot=(slot+1)&15;Yu=Y2 Yu+1,16);indexRows();}};Ze LinkHistory Y5;Vg Vz Z5,Ui Z5;Vg trust Z5,active Z5,na;Vg rare,activeP;Vf conf,Q2;Yd updateCoalitions(Yv,X8 Y8 N<4)Zd;Vf ev Z5,tmp Z5;Z7+1<N;++i Yb a=Up],b=Up+1];ev[i]=sv(Ql*Yi Ur(Ql Xd freq=0;Xa<Qk;j++)freq+=Y5.Ys[a][j]==b;trust[a]=freq;ev[i]+=conf*(Kc+40*Yi)*freq/16.;tmp[i]=ev[i];}na=0;trust[Z2.K9]=0;Xa<N;j++)if(trust[j]<rare)active[na++]=j;Zc qidx=((Hr)*58)/100;Jx(tmp,tmp+qidx,tmp+(Hr))Vn thr=tmp[qidx]Xd Xz=0;W0 Y8 i+1==N||ev[i]<thr||i-Xz+1>=16||!Zs(16)){Y0=Xz;k<=i;++k){Vz[X1]=i-k+1;Ui[X1]=k-Xz+1;}Xz=i+1;}}}Vg BADA Z5,Wq=0;Vf BESTV Z5;Yd refreshBad(Yv){Ze pair<Za,Zc>We Z5;Zc n=0;Yh+1<Hf Yb a=X1,b=Z2[Wy Vn v=sv(Ql*Yi Ur(Ql;We[n++]={v-Xk v,BESTV[a])-gammaX*bid[b],a};}Wq=Xk 1,Y2 n,N/10));Jx(We,We+Wq-1,We+n);Z7<Wq;++i)BADA[i]=We[i].Xw;}J3 propose(Yv,X8,V6&m,Zv Zr=0){Zt r0=X9;Zi b0=Ko(r0 Wu,b1=Ko r0;if(N>=5&&b0<(Zr?3650722201u:2018634629u)Yb x=Wj(((Zt)b1*Ko N)Wu,y;{V7 xb=Yj[BADA[((b1 Hq)*Ko Wq)Hq]],msk=-Wj((Wq!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}V7 px=Z2[x];Zh Zi cs=Y2 Zr?Zr:24u,Ko Jw[px]);Zt r1=X9 Xd prefDir=0;if(Zr&&Qk>=4&&(r1 Wu<1073741824u Yb v=Y5.Ys[px][Zs(Qk)]Zq v<0)Yc y=Vx;}Y1!cs||Ko(r1 Wu<687194767u)y=Wj(((Zt)Ko r1*Ko N)Wu;Vk{Zi k1=1u+Ko(((Zt)Ko r1*cs)Wu Xd entry=PREF[Zx)px*24+Zs(Wj k1)];y=Yj[entry&0xFFFF];prefDir=entry Hq;Vi Kh Zt r2=X9 Xd glim=(Zr||Ko(r2 Wu<2576980378u)?Y2 6,N):N;Zc Jj=1+Wj(((Zt)Ko r2*Ko glim)Wu;Zh Yt lt=x<y;Yt sd=(r2&1ULL)!=0;if(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zq Zr&&((r2>>42)&7ULL)<3ULL Yb clen=sd?Vz[Z2[y]]:Ui[px];Jj=clen Wm a1=sd?x+1:Xk 0,x-Jj+1),b1p=sd?y:x+1,c1=sd?Y2 Hr,y+Jj-1):y-1;Zc b2=sd?Y2 x,y+Jj):Xk y+1,x-Jj+1);Xx=0;V4=lt?a1:y;Je=lt?b1p:b2;V1=lt?c1:x;Wn;Yr}if(N>=3&&b1<1073741824u Yb p1=Zs(N),d=1+pickDist(Va),p2=p1+d;if(p2>=N)Yc Xx=1;V4=p1;V1=p2;Je=-1;deltaSwap(Wz;Yr}Zi rl=Ko(X9 Wu Xd Wo=1+(rl>=2362232013u)+(rl>=3435973837u)Zq rl>=3951369912u)Wo=4+Zs(5)Xd d=pickDist(Va),i=Zs(N);Zh Yt fw=(X9&1ULL)!=0;Xx=0;V4
=fw?i:i-d;Je=fw?i+Wo:i;V1=fw?i+Wo+d-1:i+Wo-1;if(V4<0||Je<=V4||V1<Je||V1>=N)Yc Wn;Yr}Wi four(Yv,X8,V6&m,Zc Yy,Zc bias){Zt r=X9 Xd x=Zs(N),y Zq(r&7)<2&&Wq)x=Yj[BADA[Zs(Wq)]]Xd u=Z2[x]Zq(r&24)&&Jw[u])y=Yj[PREF[24*u+Zs(1+Zs(Y2 12,Jw[u])))]Vp];Y1(r&32)&&Qk>=4 Yb Qw[Zs(Qk)]Zq v<0)Yc y=Vx;}Vk y=Zs(N)Zq Kh Zc a=Y2 x+1,y),c=Xk x+1,y)Xd p=1+Zs(Yy),q=1+Zs(Yy)Zq(r&192)==0)p=Vz[Z2[y]],q=Ui[u]Zq((r>>12)&15)<(Zv)bias)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q;}Vk b=a+p,d=c+q;if(a<0||b>=c||d>N)Yc Xx=2;V4=a;Je=b;V1=d-1;m.j=c;Z3 cross=Vo i,Zc j Yb x=Uf(i-1),y=Uf(j-1),v=Uf(i),w=Uf(j);Zi l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);Jb+=Jc t&Vd+(z&Vd)-Jc l&Vd+(h&Vd);Ho+(h Vt);};cross(a,c);cross(b,d);Kf=(Yn[d]-Yn[b])*(Yw[c]-Yw[a])-(Yw[d]-Yw[b])*(Yn[c]-Yn[a]);Yr}Wi fourPrec(Zh Jv;Wk)Vj[X1])if(Vx>=b&&Vx<d)Yc Y0=c;k<d;k++)Zb v:Qe[X1])if(Vx>=b&&Vx<c)Yc Yr}Wi fourFeas(Zh Jv;Wk)if(k+d-b>hi[X1])Yc Y0=c;k<d;k++)if(k+a-c<lo[X1])Yc Zc step=d-c-(b-a)Zq step)Y0=b;k<c;k++)if(k+step<lo[X1]||k+step>hi[X1])Yc Zd fourPrec(Wz;}Yd fourApply(Jv;Zc temp Z5;Z3 p=Jq;copy(p+a,p+b,temp);copy(p+c,p+d,Hj)Qu+a+(d-c),p+b,(c-b)*Y9);copy(temp,Hj,p+d-(b-a));copy(Hj,Hj+(d-c),p+a);s.W2(a,d-1);}Wi Q3(J4){Zd Xx==2?fourFeas(Wz:Xx==0?feasibleBlock(Wz:feasibleSwap(Wz;}Z6 Yq applyMove(Yg Y8 Xx==2)fourApply(Wz;Y1 Xx==0)applyBlock(Wz;Vk applySwap(Wz;s.W1;}Z6 Za deltaF(J4,Zc phase,Za Z0=Uh Y8 phase==0)Zd-(Za)Kf*Xy;Vh v=dlogqFast(s.G,Yi,(Za)Jb*0.001)-Z0*(Za)Kf*Xy-(Za)Jd*2e-6;Zd(s.Xc+Kf>B&&Kf>0)?-Z9:v;}Vf estimateT0(Yv,X8,Zc phase W9 sum=0;Zc cnt=0;Zb it=0;it<4000&&cnt<600;it++){Hl,phase)Zq d<0&&isfinite(d)){sum+=-d;cnt++;}}Zd cnt?(sum/cnt)/0.9:1e-6;}Ze Zo Wl;Vf U1=-Z9;Yd Yx(Yv Y8 s.Xc>B)Zd;Za f=s.F()Zq f>U1){U1=f;Wl=s;}}Yd budgetPhase(Zk,X8,Za Zz){Zo cheapest=s;Za T0=estimateT0(s,Va,0),T=T0,U2=Uh/T,Xz=Zu Zj long it=0;s.Xc>B;it++Y8(it&255)==0 W9 t=Zu Zq t>Zz)Xj Za Uc=(t-Xz)/Xk 1e-9,Zz-Xz);T=T0*pow(1e-4,Uc);U2=Uh/T;}Hl,0)Zq d<0&&Qb>=fastAccept(d*U2))Zf if(!Q3(Wz)Zf Vq Zq s.Xc<cheapest.Xc)cheapest=s;}s=std::move(cheapest);}Yp Zn{Ze V0 X7=1000000;Yt U3=Zp Zc Vb=0,Y7 Z5={},D Z5,U4 Z5;alignas(32)X5 LOK[528],HIK[528],Xh[528];Yq adjust(Yv){Yh<Hf Yb&w=U4[X1];w=Ue w+(D[k]?2:-1),4,20);}Wt s);Yh<Hf)Y7[Wy=Y7[k]+D[k];Vb=Y7[N];}Vg Xe(Zc v,Zc k){Zd Xk{0,V2-k,k-Vu});}Yq refresh(Yv,Zc k Yb v=X1;LOK[k]=V2-k;HIK[k]=k-Vu;Xh[k]=U4[v];D[k]=Xh[k]*Xe(v,k);}Yq Wt Yv){Yh<Hf)refresh(s,k)Wm Vw(Zh V6&m)J5 Vb?Y7[V1+1]-Y7[V4]:0;}Ha Reject>Yt run(Zc Q4,Zc to,Zc sh,Zc&Xq,Reject&U5)Zh{Zb j0=Q4;j0<=to;j0+=16 Yb mx=0,sum=0;if(j0+15<=to){Zb j=j0;j<j0+16;j++Yb w=Xk 0,Xk LOK[j]-sh,HIK[j]+sh));mx=Xk mx,w);sum+=w*Xh[j];}}Vk{Zb j=j0;j<=to;j++Yb w=Xk 0,Xk LOK[j]-sh,HIK[j]+sh));mx=Xk mx,w);sum+=w*Xh[j];}Vi mx>8)Yc Xq+=sum;if(U5(Xq))Yc}Yr}Ha Reject>Zc Vl(J4,Zc old,Reject U5)Zh{if(U3)Zd 0;V7 a=V4,b=Je,c=V1;if(Xx==2 Yb j=m.j,d=c+1,z=-old Zq!run(a,b-1,d-b,z,U5)||!run(j,c,a-j,z,U5)||!run(b,j-1,d-j-b+a,z,U5))Zd X7;Zd z;Vi Xx Yb V3[c],u=Xe(x,c),v=Xe(y,a)Zq Xk J7>8)Zd X7;Zd Xh[a]*u+Xh[c]*v-D[a]-D[c]Wm Xq=-old;if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)Zd X7 Zq!run(a,b-1,c-b+1,Xq,U5)||!run(b,c,a-b,Xq,U5))Zd X7;Zd Xq;}Yq update(J4,Zc Xq Y8 U3)Zd;V7 was=Vb;Vb+=Xq;V7 a=V4,c=V1;if(Xx==1){refresh(s,a);refresh(s,c);}Vk Y0=a;k<=c;++k)refresh(s,k)Zq Vb){Y0=was?a:0;k<=(was?c:Hr);++k)Y7[Wy=Y7[k]+D[k]Zq was&&Xq)Y0=c+2;k<=N;k++)Y7[k]+=Xq;}}};Vf rent;Ze Vh blend=0.253,alive=1.29,valuePrice=1.16;Ze Vh drop=2.4;Yd rerank(Yv,Zc u Yb i=Kg,Yu=0;Za r=1./(Un)Vn We[24],Ve=0.002+100.0*Yi;Zc*Qp=PREF
.data()+24*u;Zb v:X6[u]Yb j=Vx,p=Uf(j-1)Vn join=sv(J7*Yi Ur(J7,lost=sv(p,v)*Yi Ur(p,v)Xd dv=Wx(v,i+(i<j)),du=Wx(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yn[j]-Yn[i+1],pm=Yw[j]-Yw[i+1];dCv=Jf*pm-V8*om;dCu=om*PIN[u]-pm*O[u];}Vk{ll om1=Yn[i+1]-Yn[j+1],pm1=Yw[i+1]-Yw[j+1],om2=Yn[i]-Yn[j],pm2=Yw[i]-Yw[j];dCv=om1*V8-pm1*Jf;dCu=O[u]*pm2-PIN[u]*om2;}Za penV=Ve*Y2 0.5,0.06*dv)+Ue 0.65*Za(dCv)*Xy,-0.5*Ve,2.0*Ve)Vn penU=Ve*Y2 0.5,0.06*du)+Ue 0.65*Za(dCu)*Xy,-0.5*Ve,2.0*Ve)Xd entry=((penV<=penU?2:1)<<16)|v;Za forgone=p<0?0:lost-res[p]Vn Xp=join-rent*tax[Wb-gammaX*forgone-(1-gammaX)*bid[v]*Q1-Y2 penV,penU)-Ve*(0.25*abs(i-j)/N)Zq p>=0)Xp-=Q2*Ve*(trust[p]/16.0)Zq v==X6[u].X0())Xp+=.35*Ve;Za z=join*r,reg=z-(bid[v]+res[u])*r,di=abs(i+1-j),fee=r*tax[Wb Vn pu=dCu*(r*Xy),pv=dCv*(r*Xy)Vn place=Ue Y2 pu+.1*du,pv+.1*dv),-1.,3.)Vn Qr=.29*Y2 8.,.2*Y2 du,dv))-.74*Y2 1.,.2*du)-.54*Y2 1.,.2*dv)Vn fresh=1.9*z+3.02*reg-1.16*Xk 0.,reg)-1.18*forgone*r-1.37*Y2 1.,fee);fresh+=Qr-.4*Y2 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X6[u].X0());fresh-=alive*(p>=0?trust[p]/16.:0.);fresh-=valuePrice*(.39*Ue pu,-1.,3.)+.25*Ue pv,-1.,3.)-.24*Ue Y2 pu,pv),-1.,2.)+.71*place+.51*Ue place,0.,2.));Xp=(1.-blend)*Xp*(r*4.9)+blend*fresh-drop*(i+1==j)Xd k=Yu++;Y6 k&&We[k-1]<Xp){We[k]=We[k-1];Qp[k]=Qp[k-1];--k;}We[k]=Xp;Qp[k]=entry;}}Vf initialExtraPrice(Yv W9 sum=0.0;Wv)sum+=abs(Za(Jf)*Yw[N]-Za(V8)*Yn[N])*Xy;Zd Ue 0.003*N/(sum+0.1),0.45,4.0);}Vg tableQ Z5[32],slotsQ[25][32];Ze Zi Zl Z5 Z5;Yd fillQ(Zc u,Zv sh Yb cs=Y2 sh,(Zv)Jw[u]);Z7<32;++i Yb h=slotsQ[cs][i];tableQ[u][i]=cs?PREF[u*24+h]:u;}}Yd initQ(Zv sh){Z7<=N;i++)Zl[i][N]=Zl[N][i]=0;Y0=1;k<=24;++k W9 prob=0,g=0;Zc j=0;Zb i=1;i<=k;++i)g+=Uh/i;Z7<k;++i){prob+=g/k;g-=Uh/(i+1);Y6 j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Yo++u){fillQ(u,sh);Wv)Zl[Wb=(sr(J7&Vd+((sr(J7 Vt<<19);}}Vg oldP=2,GAP=6,coalP=3;Wi quick(Yv,X8,V6&m){Zt r=X9 Xd u=Jc Zt(Zi(r))*N)Wu Zq Zc(r>>Kb(r Hq Vp)*na)Hq];Y1(r&3)==0&&Wq)u=BADA[((r Hq Vp)*Wq)Hq]Xd id=0,x=Kg,e=tableQ[u][(r>>35)&31]Xd v=e Vp;if(Jc r>>47)&7)<oldP&&Qk>=4){id=((r>>56)*Qk)>>8;Qw[id]Zq v<0||Uf(x+1)==v){id=Y5.alternative(u,id,(r>>4)&255);Qw[id]Zq v<0)Yc}e=v Wm y=Vx Zq Kh Yt Xg=x<y;Yt X3=((e Hq)&&((r>>40)&3))?Yt(e Vt:Yt(r>>42&1)Xd Jj=1+Jc(r>>50 Vp)*GAP)>>14)Zq Jc r>>43)&7)<coalP)Jj=X3?Vz[v]:Ui[u];{if(X3?(x+Zc(Xg)<V2-8||x+Zc(Xg)>Vu+8):(y-Zc(Xg)<J6-8||y-Zc(Xg)>Qh+8))Yc Vi!(e Hq)&&oldP>Zc(r>>47&7)&&Qk>=4 Yb ref=id;Jj=1;if(X3){Y6 y+Jj<N&&Y5.Ys[Z2[y+Jj-1]][ref]==Z2[y+Jj])++Jj;}Vk{Y6 x>=Jj&&Y5.Ys[Z2[x-Jj]][ref]==Z2[x+1-Jj])++Jj;}}Zc z=X3?y+Jj:x+1-Jj;Zc a=V4=Xg?Y2 x+1,Xk 0,z)):y;Zc b=Je=Xg?(X3?y:x+1):Y2 x,Xk y+1,z))Xd c=Xg?Xk y,Y2 N,z)):x+1;V1=c-1;Zc i=a?Z2[a-1]:N,j=Z2[b-1],k=Z2[c-1],A=Z2[a],D=Z2[b],C=c==N?N:Z2[c];Zi g=Zl[i][D]+Zl[j][C]+Zl[k][A],h=Zl[i][A]+Zl[j][D]+Zl[k][C];Jb=Zc(g&Xm-Zc(h&Xm;Jd=Zc(g Jh-Zc(h Jh;Kf=(Yn[c]-Yn[b])*(Us)-(Yw[c]-Yw[b])*(Um);Yr}Vg crossed Z5[6],xc Z5,scan;Vf term,Jk;Ze X5 merit Z5 Z5;Z6 Zc crossVal(Yv,Zc a,Zc c Ja=Z2[a-1],v=Z2[c-1],V3[c];Zd merit[u][y]+merit[v][x]-merit[u][x]-merit[v][y];}Yd pairCuts(Yv,Zc u Yb a=Kg+1,n=0,k[6]Zq a<N)Zb z=0;z<Jw[u];z++Yb b=Yj[PREF[24*u+z]Vp]Xd d=abs(b-a)Zq!b||d<2 Xv v=Z2[b-1],V3[b]Xd A=Wx(x,b)+Wx(y,a)Xd B=Wx(u,b-1)+Wx(v,a-1)Xd g=crossVal(s,Ql-Zc(term*28000*(Za(d)/N+.16*Y2 9,Y2 A,B))))Zq n>=6&&g<=k[5]Xv t=Y2 n,5);Y6 t&&k[t-1]<g)k[t]=k[t-1],Hg[t]=Hg[t-1],--t;k[t]=g;Hg[t]=y;n=Y2 6,n+1);}xc[u]=n;}Wi braid(Yv,RNG&r,V6&m,Zc Yy,Zc bias Ja=Uw(N),x=Kg+1 Zq!xc[u]||x>=N)Yc Zc y=Yj
[Hg[Uw(1+Uw(xc[u]))]]Zq x>y)Qg(x,y)Zq!x||x+1>=y)Yc Zc a=0,b=0,c=0,d=0;Za Z4=-1e99;Xa<scan;j++){Zt w=J8 Xd i=1+Jc(w Wu*Yy)Wu Xd k=(w&15)<(Zv)bias?i:1+Jc(w>>8 Vp)*Yy)Hq)Xd A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zq!A||A<0||B>=C||D>=N Xv f=w&16?crossVal(s,A,C):crossVal(s,B,D);ll Xc=(Yn[D]-Yn[B])*(Yw[C]-Yw[A])-(Yw[D]-Yw[B])*(Yn[C]-Yn[A])Vn q=f-Xc*Jk;if(q>Z4)Z4=q,a=A,b=B,c=C,d=D,Kf=Xc;Vi!a)Yc Xx=2;V4=a;Je=b;V1=d-1;m.j=c;Z3 add=Vo i,Zc j Yb x=Up-1],y=Z2[j-1],v=Up],w=Z2[j];Zi l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);Jb+=Jc t&Vd+(z&Vd)-Jc l&Vd+(h&Vd);Ho+(h Vt);};add(a,c);add(b,d);Yr}Vf coins[4096];Vg multiK,nShift;Wi fan(Yv,RNG&r,V6&m,Za U2,Za Z0,Za slack,Za&Wf){Zt a=J8,b=J8 Xd u=Jc Zt(Zi(a))*N)Wu Zq Zc(a>>Kb(a Hq Vp)*na)Hq];Y1!(a&3)&&Wq)u=BADA[((a Hq Vp)*Wq)Hq]Xd i=Kg+1,e=tableQ[u][a>>35&31],v=e Vp;if(Zc(a>>46&7)<oldP&&Qk>=4){Qw[(a>>56)*Qk>>8]Zq v<0)Yc e=v Wm j=Vx Zq i==j||i-1==j)Yc Yt X3=e Hq&&(a>>40&3)?Yt(e Vt:Yt(a>>42&1)Zq X3?Wx(v,i-(i>j))>8:Wx(u,j-(i<=j))>8)Yc Zc x=i==N?N:Up],y=!j?N:Z2[j-1];ll q=Yn[j]-Yn[i],p=Yw[j]-Yw[i]Vn P=Xy*Z0*p,Q=Xy*Z0*q;Zc Jj=Zc(a>>43&7)<coalP?(X3?Vz[v]:Ui[u]):1+Jc(a>>50)*nShift)>>14)Xd mn=i<j?(X3?j+1:0):j+1,mx=i<j?(X3?N:i-1):i-1;if(mn>mx)Yc Zc k=X3?Y2 mx,j+Jj):Xk mn,i-Jj);Zi l=Zl[Wb,h=Zl[u][x]+Zl[y][v];Vh Ve=Yi*Kc;Za th=1/U2,Z4=0;Zc kept=-1;Zb t=0;t<multiK;t++Yb w=k+(X3?t:-t)Zq w>mx||w<mn)w=X3?mn+t-1:mx-t+1;if(w<mn||w>mx)Xj Zc o=w?Z2[w-1]:N,d=w<N?Z2[w]:N;Zi ge=l+Zl[y][d]+Zl[o][x],old=h+Zl[o][d]Xd dg=Zc(ge&Xm-Zc(old&Xm,dr=Zc(ge Jh-Zc(old Jh Vn Jl=coins[b&4095]*th;Za z=slack+dg*Ve-dr*2e-6-(Yn[w]-Yn[i])*P+(Yw[w]-Yw[i])*Q+Jl;if(z>Z4){Z4=z;Wf=Jl;kept=w;Jb=dg;Jd=dr;Xj}b>>=12;Vi kept<0)Yc k=kept;V4=Y2{i,j,k});V1=Xk{i,j,k})-1;Je=i+j+k-V4-V1-1;Kf=(Yn[k]-Yn[i])*p-(Yw[k]-Yw[i])*q;Yr}Vg maxBlock,extendC;J3 lift(Yg,Zn&w,Za Jl,Ul,RNG&r Xi=V1+1;Yt Yz=b-a<c-b;if(Y2 b-a,c-b)>4||c-a<3)Yc Zt keep[8]={};Z3&Qp=Yz?DESC_BS:ANC_BS;Z3 add=Vo v){Z3*p=&Qp[ANC_W*v]Ud z=0;z<ANC_W;z++)keep[z]|=p[z];}Xd l=Yz?b:a,h=Yz?c:b;Y0=Yz?a:b;k<(Yz?b:c);k++)add(X1)Xd p Z5,t Z5,n=0,f=0;Yt spread=extendC&&Uw(16)<extendC;Zc Q5=-1;Zb d=0;d<h-l;d++Yb k=Yz?l+d:h-d-1,x=X1;Yt force=keep[x>>6]>>(x&63)&1 Zq!force&&spread&&k==Q5){force=K7 add(x);Vi force Y8 n>=maxBlock)Yc t[n++]=x;if(spread&&((Yz?Vz[x]:Ui[x])>1))Q5=k+(Yz?1:-1);}Vk p[a+f++]=x;Vi!n||!f)Yc if(Yz){copy(Z2.Yl+a,Z2.Yl+b,p+a+f);copy(t,t+n,p+c-n);}Vk{reverse(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);copy(Z2.Yl+b,Z2.Yl+c,p+a+n)Wm dg=0,de=0,Vl=-w.Vw(m),u=Uf(a-1),v=u;ll po=Yn[a],dc=0;Zb i=a;i<=c;i++Yb x=i==c?Uf(c):p[i],y=Uf(i);Zi j=sr(u,x),k=sr(v,y);dg+=Zc(j&Vd-Zc(k&Vd;de+=Zc(j Vt-Zc(k Vt;u=x;v=y;if(i==c)Xj Zc d=Wx(x,i)Zq d>8)Yc Vl+=d*w.U4[x];dc+=(po-Yn[Yj[x]])*PIN[x];po+=O[x];Vi s.Xc+dc>B||dg*Kc*Yi-de*2e-6-Z0*dc*Xy+Jl<=Zw*Vl)Yc copy(p+a,p+c,Z2.Yl+a);s.W2(a,c-1);s.Xc+=dc;s.Gi+=dg;s.Ei+=de;s.syncGE();w.update(s,m,Vl);Yr}Vf shock[65536],therm,baseNoise;Vg lenG,keepG;J3 heatBath(Yv,RNG&r,V6&m,Za U2,Ul,Za&Wf Yb a=(Wq&&Uw(4)==0)?(Yj[BADA[Uw(Wq)]]+1)%N:Uw(N)Xd Wo=Y2 N-a,Uw(16)<keepG?Vz[Z2[a]]:1+Uw(lenG))Xd b=a+Wo,V3[b-1],lo0=0,hi0=N-Wo;Zb i=a;i<b;i++Ja=Up];lo0=Xk lo0,J6-i+a);hi0=Y2 hi0,Qh-i+a)Ud v:Qe[u])if(Vx<a)lo0=Xk lo0,Vx+1);Vj[u])if(Vx>=b)hi0=Y2 hi0,Vx-Wo);Vi lo0>hi0)Yc Zc l=Uf(a-1),h=Uf(b);Z3 Xp=Vo i,Zc j){Zi z=sr(i,j);Zd Zc(z&Vd*Yi*Kc-Zc(z Vt*2.e-6;}Vn Q1=Z0*Xy*(Us),beta0=Z0*Xy*(Um)Vn c0=Xp(l,x)+Xp(y,h)-Xp(l,h)-Q1*Yn[a]+beta0*Yw[a];Zv Vs=J8 Vp;Za T=therm/U2,ss=0;Zc Qo=-1;Za Z4=c0+T*baseNoise*shock
[J8 Vp]-Y2 2.e-3,Zw*8);Y0=lo0;k<=hi0+Wo;k++Y8(k>=a&&k<=b)||(k<a?k:k-Wo)<lo0||(k<a?k:k-Wo)>hi0 Xv i=Uf(k-1),j=Uf(k)Vn z=Xp(i,x)+Xp(y,j)-Xp(i,j)-Q1*Yn[k]+beta0*Yw[k]Vn nx=shock[(Vs+k)Vp]*T;if(z+nx>Z4)Z4=z+nx,Qo=k,ss=nx;Vi Qo<0)Yc V4=Y2 a,Qo);V1=Xk b,Qo)-1;Je=Qo<a?a:b;Wn;Wf=Xk 0.,ss);Yr}Vg invK,invQ Z5[12],nr Z5;Yd Uq{Ya v++Yb n=0;Za Qf[12];Ye{if(Xh[Wb<-1e6 Qa x=Xh[Wb-Q1*res[u]Xd t=Y2 11,n)Zq n==12&&x<=Qf[11])Zf Y6 t&&x>Qf[t-1])Qf[t]=Qf[t-1],invQ[v][t]=invQ[v][t-1],t--;Qf[t]=x;invQ[v][t]=u;n=Y2 12,n+1);}nr[v]=n;}}Vg layers;Vf origin,extension,recovery;Vf weightR,limitR,pruneR,scal;Ze array<ll,3>oldKey[24];Vg W3;Vg tick,timeoutR;Vf caution;Vg dead Z5 Z5;Vg nextK,stepK;Z6 Yq turn(Kq,Zh V6&m,Zc Xq Y8 w.U3){Vq;Zd Wm*p=Jq+V4,x=Je-V4,y=V1+1-Je,t Z5 Zq x<y){Qn(t,p,Y9*x)Qu,p+x,Y9*y);Qn(p+y,t,Y9*x);}Vk{Qn(t,p+x,Y9*y)Qu+y,p,Y9*x);Qn(p,t,Y9*y)Wm was=w.Vb;w.Vb+=Xq;Zc Xz=was?w.Y7[V4]:0;ll o=Yn[V4],r=Yw[V4];Y0=V4;k<=V1;k++Yb v=X1;Z3&z=data0[v];Vx=k;Yn[Wy=o+=z.o;Yw[Wy=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Xh[k]=w.U4[v];w.D[k]=b*Xk 0,Xk l,h));w.Y7[Wy=Xz+=w.D[k];Vi w.Vb Y8!was)fill(w.Y7+1,w.Y7+V4+1,0)Zq!was)fill(w.Y7+V1+2,w.Y7+N+1,Xz);Y1 Xq)Y0=V1+2;k<=N;k++)w.Y7[k]+=Xq;}s.W1;}J3 retried;J3 chainStep(Kq,Zh V6&m,Za room,Ul,Zc Wp Y8 Wp==W3)retried=Zp Zc old=w.Vw(m);oldKey[Wp]={s.Xc,s.Gi,s.Ei};Z3 no=[]Wj{Yc}Xd v=w.Vl(s,m,old,no)Zq v==w.X7)Yc turn(s,w,m,v);room-=v*Zw;Zc cuts[3]={V4,V4+V1+1-Je,V1+1}Xd g=-1;Za low=1e5;Y0:cuts)if(k&&k<N Yb x=Z2[k-1],y=X1;Zi e=Zl[x][y]Vn z=(e&Xm*Kc*Yi-.002*((e Jh*Kc)-res[x]-bid[y]Zq z<low)g=k,low=z;Vi g>0 Ja=Z2[g-1],v=Z2[g]Xd limit=Y2 Jw[u],stepK)Xd n=Y2 invK,nr[v])Vn Z4=Wp?-extension:0.,remain=0;Za bound=Wp?-extension-limitR*scal:0.;Za ceiling=Wp?pruneR*scal:0.;V6 more,backup;Zc arg1=N,arg2=N;Zh Yt branch=Wp&&!retried;Za Xw=Z4,Kx=0.;Zc Jm=limit+n;Zc trials=Jm?nextK:0;Zc z0=0,Wo=1;Zc a0=Z2[g-1],b0=Z2[g];Zi old=Zl[a0][b0]Ud t=0;t<trials;t+=2 Yb z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;Zc i=g,j=g;if(z<limit)j=Yj[PREF[u*24+z]Vp];Vk i=Yj[invQ[v][z-limit]]+1;Zc Jj=Wo Zq++z0==Jm)z0=0,++Wo;if(i==j||i==j+1 Xv a=Y2 i,j),b=Xk i,j)Xd xi=i==g?a0:Up-1],yi=i==g?b0:i==N?N:Up],xj=j==g?a0:j?Z2[j-1]:N,yj=j==g?b0:Z2[j];Zi one=Zl[xi][yj],two=old+(i==g?Zl[xj][yj]:Zl[xi][yi]);ll po=Yn[i],pp=Yw[i],O2=Yn[j]-po,P2=Yw[j]-pp;Zc k0=i>j?Xk a+1,b-Jj):Xk 0,a-Jj),k1=i>j?Y2 b-1,a+Jj):Y2 N,b+Jj)Ud X3=0;X3<2;X3++Yb k=X3?k1:k0;if(k==a||k==b)Zf V6 h;Zc L=h.a=Y2 a,k),D=Xk b,k),C=h.b=a+b+k-L-D;h.c=D-1;if(L==V4&&D-1==V1&&C==cuts[1])Zf if(!w.U3&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8)Xv xk=k?Z2[k-1]:N,yk=k<N?X1:N;Zi A=one+Zl[xj][yk]+Zl[xk][yi],Z=two+Zl[xk][yk];h.dGi=Zc(A&Xm-Zc(Z&Xm;h.dEi=Zc(A Jh-Zc(Z Jh;h.dC=(Yn[k]-po)*P2-(Yw[k]-pp)*O2;Za rem=room+h.dGi*Kc*Yi-Kk*h.dEi-h.dC*Z0*Xy;Zc d=w.Vw(h)Zq rem+Zw*d<=bound Xv p=w.Vl(s,h,d,Vo z){Zd rem<=Zw*z+bound;})Zq p==w.X7||rem<=Zw*p+bound Qa Kd=room+deltaF(s,h,1,Z0)Vn Ky=Kd-Zw*p;if(Ky<=bound)Zf array<ll,3>We{s.Xc+h.dC,s.Gi+h.dGi,s.Ei+h.dEi}Xd ix=Wp;Y6 ix<=W3&&oldKey[ix]!=We)ix++Zq ix<=W3)Zf if(Ky>0 Y8!Y3,h))Zf turn(s,w,h,p);Yr}{Z3 weak=Vo x,Zc y Y8 x==N||y==N)Zd 0.;Za q=res[x]+bid[y];Zi e=Zl[x][y];Zd q-(e&Xm*Kc*Yi+.002*((e Jh*Kc);}Vn opt=Xk{weak(xi,yj),weak(xj,yk),weak(xk,yi)});Ky+=Y2 ceiling,weightR*opt)Zq Ky<=(branch?Xw:Z4)Xv x=Z2[L],y=Z2[D-1]Zq tick-dead[x][y]<timeoutR)Ky-=caution*scal;if(Ky<=(branch?Xw:Z4)||!Y3,h))Zf if(Ky>Z4 Y8 branch)backup=more,Xw=Z4,Kx=remain;Z4=Ky;more=h;remain=Kd;arg1=x;arg2=y;}Y1 h.a!=more.a||h.b!=more.b||
h.c!=more.c){backup=h;Xw=Ky;Kx=Kd;}bound=Xk bound,(branch?Xw:Z4)-ceiling);}}Vi more.b Y8 chainStep(s,w,more,remain,Z0,Zw,Wp-1))Yr dead[arg1][arg2]=tick;if(backup.b&&!retried){retried=K7 if(chainStep(s,w,backup,Kx,Z0,Zw,Wp-1))Yr}}}V6 inv;inv.a=V4;inv.c=V1;inv.b=cuts[1];inv.dC=-Kf;inv.dGi=-Jb;inv.dEi=-Jd;turn(s,w,inv,-v);Yc}Yp Survival{Zc seen=0,n Z5,X2 Z5;Yq update(Yv){++seen Qd Ja=X1,v=Uf(k+1)Zq n[u]&&X2[u]==v)n[u]++;Vk n[u]=1,X2[u]=v;}}Za strength Y4 J5 n[a]&&X2[a]==b?Y2 1.,Za(n[a])/Xk seen,1)):0.;}}U6;Yp Trellis{using U64=Zt;Ze V0 M=3841,H=8192,K=12288,J=4096;Yp Arc{Jy v,Q5;};Yp Front{Zc tail,Ys;Za score;};Yp Set{U64 We;Zc head;ll U7;U64 sig;};Yp Map{Set Wr[M+1]Xd Yu=0;Zc Qp[H]={};X5 Ws[4][J],Ys[4][M+1];Yq Wt){Yu=0;memset(Qp,0,sizeof(Qp));memset(Ws,0,sizeof Ws)Wm slot(U64 x){Zv g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Y6 Qp[g]&&Wr[Qp[g]].We!=x)g=(g+1)&(H-1);Zd g Wm add(U64 x,U64 sig=0 Yb&i=Qp[slot(x)]Zq!i){i=++Yu;Wr[i]={x,-1,0,sig};Ua<4;b++){Z3&w=Ws[b][(sig>>(b*12))&(J-1)];Ys[b][i]=w;w=i;}}Zd i;}}tables[2];Front line[2][K];Arc choice Z5[K];X5 p[M]Z5;U64 We[512],Qy[M],tag Z5,Kz[M]Xd n=0;Zc size=3840;Za Xz=0.283,Ys=Xz;Trellis(){RNG r(93979)Ud z=0;z<512;z++){We[z]=(J8&~511ull)|z;if(z<505)tag[z]=J8&~(U64(J-1)<<((z&3)*12));}}Yq save(Yv,Za Uc Y8 Uc<Ys||n>=size||n>=M-1)Zd;copy_n(Jq,N,p[n++]);Ys+=(.985-Xz)/size;}Yq solve(Zk,Za stop,Zc U8=0,Za Z0=1.){copy_n(Jq,N,p[n])Xd r=n+1-U8;U9(Qy,r,0);U9(Kz,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->Wt);x->Wr[x->add(0)].head=0;u[0]={N,-1,0}Vn Wg=Yi*Kc;Za Z4=Wc;Zc end=-1,idx=-1;Za Wf=0;Z3 w=[&]Y4{Zi h=Zl[a][b];Zd(h&Xm*Wg-(h Jh*Kk;}Xd by[M]Qd Y8!(k&3)&&Zu>stop)Xj y->Wt);Xa<r;j++Yb v=p[j+U8][k];Qy[j]^=We[v];Kz[j]^=tag[v];by[j]=y->add(Qy[j],Kz[j])Wm q=0;Zc ref=X1,Q2=k?Z2[k-1]:N;Wf+=w(Q2,ref)-Yn[k]*PIN[ref]*Xy*Z0;Zb h=1;h<=x->Yu;h++){Set&Q4=x->Wr[h]Zq Q4.head<0)Zf Ua<4;b++)Zb t=y->Ws[b][(Q4.sig>>(12*b))&(J-1)];t;t=y->Ys[b][t]){U64 Xq=Q4.We^y->Wr[t].We;Zc z=Xq&511 Zq(z&3)!=b||z>=N||Xq!=We[z]||lo[z]>k||hi[z]<k Qa Kd=-1e30;Zc arg=0;Zb i=Q4.head;i>=0;i=u[i].Ys W9 f=u[i].score+w(u[i].tail,z)Zq f>Kd)Kd=f,arg=i;}Kd-=Q4.U7*PIN[z]*Xy*Z0;Set&to=y->Wr[t];to.U7=Q4.U7+O[z]Zq q>=K)Zf choice[k][q]={(Jy)z,(Jy)arg};v[q]={z,to.head,Kd};to.head=q;if(t==by[r-1]Yb X2=k+1<N?Z2[Wy:N;Za f=Kd-Wf+w(z,X2)-w(ref,X2)Zq f>Z4)Z4=f,end=k,idx=q;}++q;}Vi!q)Xj Qg(J7;Qg(x,y);Vi end<0)Zd;Z3 ans=Z2;Y0=end;k>=0;k--){Z3 a=choice[k][idx];idx=a.Q5;ans[k]=a.v;Vi X4(ans)&&scoreF(ans)>s.F()+Wc Y8 fullCost(ans)<=B)s.Wt ans),Ym Y1 Z0<2.5&&Zu<stop)solve(s,stop,U8,Z0==1.?1.5:2.5);}}};Ze Trellis net;Yp Flow{Zt known Z5[8]={};X5 Q5 Z5={},place Z5={}Xd periods=0;Za turn=1.,nov=1.,response=1.,switched=-1.;Yq observe(Yv,Za Xr Yb dif=0,add=0,dist=0 Qd Ja=X1,v=k==Hr?N:Z2[Wy;Zt&Qp=known[u][v/64],h=W7(v&63);dif+=v!=Q5[u];add+=!(Qp&h);Qp|=h;dist+=Y2 12,abs(place[u]-k));place[u]=k;Q5[u]=v;Vi++periods==1)Zd;Za z=dif+.03*N;turn+=.2*(Za(dif)/N-turn);nov+=.2*(add/z-nov)Vn movement=Ue dist/(9.*z)-(1.23-.46*Xr),-.55,.55);response=exp(0.5625*movement)Vn detect=nov;if(switched<0&&Xr<origin&&Xr>=.18&&detect<0.07){switched=Xr;origin=Xr;}}}Ks;Yp Pivot{Zc mode=1,extent=12,outer=5;Zc every=2048,bias=5;Za heat=.35,Xz=.28;Yp Option{ll Xc;Za We;Zc cut,Ky,risk,Xq;};Yp List{Option a[16]Xd n,edge;Yq put(Option q Yb j=n++;Y6 j&&a[j-1].We<q.We)a[j]=a[j-1],--j;a[j]=q;}};Yp Pick{V6 m;Zc mid=0,Xq=0;Za Xp=0,We=0;};Vf jitter(Za amp,Zv seed,Zc u,Uy amp*shock[((seed^Zv(u*509+v))*0x9e3779b9u
)Hq];}Yt choose(Yv,Zh Zn&w,Zc h,Ul,Za Jl,Za scatter,Zv seed,Pick&ans){List Xg[41],Yz[41]Xd sizes[2]={};Vh Wg=Yi*Kc;Zh Yt clean=Qsum+s.G>=1.;V7 f=Z2[h-1],t=Z2[h];Zv base=Zl[f][t]Ud X3=0;X3<2;X3++Yb n=X3?N-h:h;Z3 groups=X3?Yz:Xg;Zb Q6=0;Q6<=Y2 n-1,extent);Q6++Yb i=X3?h+Q6:h-Q6;Zc u=X3?Up]:Up-1]Zq Wx(u,h-1+X3)>8||(!Q6&&mode==2))Zf Z3&q=groups[sizes[X3]];q.n=0;q.edge=u Zq!Q6)q.put({0,0,h,0,0,0});Vk Zb Wo=1;Wo<=Y2 n-Q6,outer);Wo++Yb c=X3?i+Wo:i-Wo;V6 m;V4=X3?h:c;Je=i;V1=(X3?c:h)-1 Zq!Y3,m))Xj Zc Xq=w.Vl(s,m,w.Vw(m),[]Wj{Yc})Zq Xq==w.X7 Xv p=c?Z2[c-1]:N,d=c<N?Z2[c]:N;Zv old=Zl[p][d]+Zl[Up-1]][Up]];Zv fresh=X3?Zl[p][t]+Zl[Up-1]][d]:Zl[p][Up]]+Zl[f][d]Xd g=Zc(fresh&Xm-Zc(old&Xm,r=Zc(fresh Jh-Zc(old Jh;ll money=(Yn[V1+1]-Yn[i])*(Yw[i]-Yw[V4])-(Yw[V1+1]-Yw[i])*(Yn[i]-Yn[V4]);q.put({money,g*Wg-r*Kk-money*Z0*Xy-Xq*Zw,c,g,r,Xq});Vi q.n)++sizes[X3];}}Xb<sizes[0];a++)Ua<sizes[1];b++){Z3&x=Xg[a];Z3&y=Yz[b]Xd u=x.edge,v=y.edge Zq(u==f&&v==t)||(mode==3&&u!=f&&v!=t))Zf Zv e=Zl[Wb Xd g=Zc(e&Xm-Zc(base&Xm,r=Zc(e Jh-Zc(base Jh Vn center=g*Wg-r*Kk+Jl;Za noise=jitter(scatter,seed,J7 Vn Qx-1.e-12;Z7<x.n;i++){Z3&l=x.a[i]Zq clean&&l.We+y.a[0].We<cutoff)Xj Xa<y.n;j++){Z3&z=y.a[j]Zq clean&&l.We+z.We<cutoff)Xj V6 m;V4=l.cut;V1=z.cut-1;Je=Kg+1;m.j=Vx;Jb=g+l.Ky+z.Ky;Jd=r+l.risk+z.risk;Kf=l.Xc+z.Xc;Zc Xq=l.Xq+z.Xq;Za d=V9,1,Z0)-Zw*Xq;if(d+Jl<=0 Qa Vb=d+Jl+noise;if(Vb>ans.We)ans={m,h,Xq,d,Vb},Qx-1.e-12;}}}Zd ans.mid!=0;}Yd apply(Kq,Zh Pick&ans){Z3&m=ans.m;Zc h=ans.mid;Z3 b=Z2.Yl Zq Je<h)rotate(b+V4,b+Je,b+h)Zq m.j>h)rotate(b+h,b+m.j,b+V1+1);s.W2(V4,V1);s.W1;w.update(s,m,ans.Xq);}Yt drive(Kq,RNG&r,Za U2,Ul Yb h=1+Uw(Hr)Zq Wq&&Uw(8)<bias)h=Y2 Hr,Yj[BADA[Uw(Wq)]]+1);Pick a;Zv seed=J8 Zq!choose(s,w,h,Z0,Zw,coins[seed&4095]/U2,heat/U2,seed,a))Yc apply(s,w,a)Zq!w.Vb)Ym Yr}};Yd refreshValues(Yv){Xb<N;++a){BESTV[a]=-1e9;Zb c:X6[a])BESTV[a]=Xk BESTV[a],sv(a,c)*Yi Ur(a,c)-gammaX*bid[c]);}}Yd mirror(Kq,Zv Zr){mirrored=!mirrored;Qg(O,PIN);Qg(Qe,succ);Qg(ANC_BS,DESC_BS);reverse(topo.Yl,topo.Qj);Xn Yb l=lo[i];lo[i]=Hr-hi[i];hi[i]=Hr-l;data0[i]={Zc(O[i]),Zc(PIN[i]),X5(lo[i]),X5(hi[i])};Qg(res[i],bid[i]);xc[i]=0;Xa<i;j++){Qg(SR[i*N+j],SR[j*N+i]);Qg(merit[Qc,merit[j][i]);Qg(tax[Qc,tax[j][i]);Qg(Xh[Qc,Xh[j][i]);Qg(dead[Qc,dead[j][i]);}}Zb t=0;t<Qk;t++Yb a Z5;U9(a,N,-1);Yf Yb Qw[t]Zq v>=0)a[v]=u;}Ye Y5.Ys[u][t]=a[u];}Y5.indexRows();Z3 flip=[&](Zo&x){reverse(x.p.Yl,x.p.Qj);x.W2(0,Hr);};Qg(Vz,Ui)Zq U6.seen){Survival tmp{};tmp.seen=U6.seen;U9(tmp.X2,N,-1)Kr Yb b=U6.X2[a]Zq b>=0)tmp.X2[b]=a,tmp.n[b]=U6.n[a];}U6=tmp;Vi Ks.periods Yb old Z5;U9(old,N,N)Kr){old[Ks.Q5[a]]=a;Ks.place[a]=Hr-Ks.place[a];}copy_n(old,N,Ks.Q5)Kr){Ks.known[a][N/64]&=~(W7(N%64));Ua<a;b++){Z3&x=Ks.known[a][b/64];Z3&y=Ks.known[b][a/64]Zq((x>>(b%64))^(y>>(a%64)))&1)x^=W7(b%64),y^=W7(a%64);}}}flip(s);flip(Wl);w.Wt s)Qd)w.Y7[Wy=w.Y7[k]+w.D[k];Z7<Hb;i++)reverse(net.p[i],net.p[i]+N)Xd lower Z5,upper Z5;Yf Yb a=J6,b=Qh Ud v:Qe[u])a=Xk a,Vx+1);Vj[u])b=Y2 b,Vx-1);lower[u]=a;upper[u]=b;}Vh local=.47,dis=.65,Xc=.72;Ye V5(Xh[Wb>-100. Yb i=Kg,j=Vx;Z3 penalty=Vo a,Zc k,Zc d Yb Qo=k-(d<k)Vn charge=Za((Yn[k]-Yn[d])*PIN[a]-(Yw[k]-Yw[d])*O[a])*Xy;Zc Jj=Xk 0,Xk lower[a]-Qo,Qo-upper[a]));Zd Xc*Ue charge,-.4*scal,2.*scal)+dis*scal*Y2 1.,.24*Jj);}Vn fee=Y2 penalty(u,j,i),penalty(v,i+1,j));Xh[Wb=sv(J7*Yi-.002*rv(J7-.075*tax[Wb-local*(fee+scal*.55*abs(i-j)/N);}Ji;Js;}Ze V0 archEvery=32,archLen=5;Ze constexpr Za archStart=.29,archHeat=1.3;J3 arch(Kq,
RNG&r,Za U2,Ul Ja=Uw(N)Zq Wq&&Uw(3)==0)u=BADA[Uw(Wq)]Xd v=tableQ[u][Uw(32)]Vp;if(Uw(3)==0&&nr[u]){v=u;u=invQ[v][Uw(Y2 nr[v],5))]Wm b=Kg+1,c=Vx Zq b+2>c)Yc Zc l=Y2 b,1+Uw(archLen)),q=Y2 N-c,1+Uw(archLen))Zq Uw(2))l=Ui[u]Zq Uw(2))q=Vz[v]Xd a=b-l,d=c+q;if(a<0||d>N)Yc Zc lo0=Xk{b+1,J6-4,V2-5}),hi0=Y2{c-1,Qh+6,Vu+5})Zq hi0<lo0)Yc ll L=Um,R=Yn[d]-Yn[c],P=Us,Q=Yw[d]-Yw[c]Xd V3[d-1],i=a?Z2[a-1]:N,j=d==N?N:Z2[d],f=Z2[b],t=Z2[c-1];Zv add=Zl[i][f]+Zl[t][j]+Zl[Wb;Zv sub=Zl[i][x]+Zl[u][f]+Zl[t][v]+Zl[y][j]Vn temp=archHeat/U2;Za Z4=0;Pivot::Pick ans;Zb h=lo0;h<=hi0;h++Yb k=Z2[h-1],z=Z2[h];Zv A=add+Zl[k][x]+Zl[y][z],B0=sub+Zl[k][z];V6 m;V4=a;Je=b;m.j=c;V1=d-1;Jb=Zc(A&Xm-Zc(B0&Xm;Jd=Zc(A Jh-Zc(B0 Jh;Kf=(Yn[h]-Yn[b])*P-(Yw[h]-Yw[b])*L+(Yw[c]-Yw[h])*R-(Yn[c]-Yn[h])*Q;Za Kx=coins[J8&4095]*temp;Za raw=Jb*Yi*Kc-Jd*2.e-6-Kf*Z0*Xy+Kx;if(raw+Zw*w.Vw(m)<=Z4)Zf V6 p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;Z3 no=[]Wj{Yc}Xd Xg=w.Vl(s,p,w.Vw(p),no)Zq Xg==w.X7 Xv Yz=w.Vl(s,p2,w.Vw(p2),no)Zq Yz==w.X7 Qa Xq=V9,1,Z0)+Kx-Zw*(Xg+Yz)Zq Xq<=Z4||!Y3,p)||!Y3,p2))Zf Z4=Xq;ans={m,h,Xg+Yz,Xq,Xq};Vi!ans.mid)Yc Pivot::apply(s,w,ans)Zq!w.Vb)Ym Yr}Yp Drift{Jy lag[32]Z5;Zc at=0;Za ema=-1;Za observe(Yv,Zc n,Za goal,Zc Kj,Za target,Za Q1 Yb different=0,index=at++%n;Xn Ja=Up],v=Uf(i+1);different+=lag[index][u]!=v;lag[index][u]=v;Vi at<=n)Zd 1.;Za ratio=(different+.05*N)/(Kj+.05*N)Vn ref=(N*(1.-exp(-target*8192*n*.46/N))+.05*N)/(goal+.05*N)Vn rel=Ue ratio/ref,.35,2.5)Zq ema<0)ema=rel;ema+=.17*(rel-ema);Zd pow(ema,Q1);}}drift;Yd anneal(Zk,X8,Za Zz,Za heat=Uh,Za mu0=0.0 Y8 heat>.5&&N>=50)Kw(Qm+s.G));Vh curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;V7 mode=1,Yy=4,bias=6;Vh factor=2.09,initprice=0.71,pEnd=0.747;scan=2;term=.6;Za qq=1./QG_EST;Jk=29000/(qq*100+.002);W0){xc[i]=0;Xa<N;++j)merit[Qc=Zc(Jk*(qq*sv(i,j)-.002*rv(i,j)));}Jk*=Xy;Vh live=0.874,kept=1.4,rho=.27,Ku=.05;Za ema=-1;Zc hist Z5;Xn)hist[Up]]=Uf(i+1);V7 chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Za&d:shock W9 u=(Zs(1048576)+.5)/1048576.;d=-log(-log(u));}weightR=.9;limitR=.5;pruneR=.7;scal=Un;layers=7;recovery=2.18;nextK=30;stepK=5;origin=.34;Vh grantW=0.76,gateW=1,radiusW=1.5;V7 freq=8;caution=.6;timeoutR=17;Vh lose=2.52;invK=stepK;if(invK&&N>=50)Uq Vn Xr=0;Vh ramp=lose*1.875,pivot=.018;V7 liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Z7<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP=5;conf=1.5;Q2=.06;rent=.05;Zh Yt adapt=N>=20,Xs=heat>0.5;if(Xs){Qk=Y5.slot=0;U9(Vz,N,1);U9(Ui,N,1);}Za Ve=0.001+38.0*Y2 0.01,Yi)Vn T0=adapt?Ve*(Xs?0.38:0.135):heat*estimateT0(s,Va,1)Vn Tend=adapt?Ve*0.055:T0*1e-4;Za U2=Uh/T0,adj=0.0;long X2=0;Za Xz=Zu,invDur=Uh/Xk 1e-9,Zz-Xz);Ym long Uu=0,Vc=0;Zn Qr;Zo peak;Za K0=-Z9;Zc arcs=0 Zj Zh Z3&Qp:succ)arcs+=Zc(Qp Yk);Zh Zv Zr=N<50?0u:(4*arcs<N?6:13);V7 fq=15-mode;if(Zr)initQ(Zr);Yt soft=Hc&&s.Xc<=B;if(soft){U9(Qr.U4,N,4);Qr.Wt s);Qr.U3=K7 Ye if(J6||Qh!=Hr)Qr.U3=Zp}Za control=Uh;Zc Wh=0;Vh extra=(Hc)?initialExtraPrice(s):0.0;Za Zw=0.0,Z0=Uh;Z3 closeWindows=[&](){soft=Zp if(!Hd)Zd;Z3 p=Qz(Z2)Zq X4(p)&&Ut<=B)s.Wt p);Vk s=Wl;Hd=0;Ym}Vn nextMerge=.625;Za reflect=.45;constexpr Za sens=.92,goalTune=1.1,startLag=.28;V0 tau=15;Ze Pivot dual;RNG pivotRng(Va.s^0xabb195c18ULL)Zj;;Vc++Y8(Vc&255)==0 W9 t=Zu;tick=1+timeoutR+Zc(Vc>>10)Zq t>Zz)Xj Za Uc=(t-Xz)*invDur;Xr=Uc;if(soft&&Uc>=reflect&&Uc<.956&&!(Vc&16383)){reflect+=.25;mirror(s,Qr,Zr);K0=-1e20;Z3 invert=[](Z3 Qp Yb
Q5 Z5;U9(Q5,N,-1);Xn)if(Qp[i]>=0)Q5[Qp[i]]=i;copy_n(Q5,N,Qp);};invert(hist);Yh<Y2 tau,drift.at);k++)invert(drift.lag[k]);Vi soft&&Uc>=archStart&&!(Vc&(archEvery-1)))Xa<Xk 1,256/archEvery);j++)Uu+=arch(s,Qr,Va,U2,Z0,Zw)Zq soft&&dual.mode&&Uc>=dual.Xz&&Uc<.982&&!(Vc&(dual.every-1))&&dual.drive(s,Qr,pivotRng,U2,Z0,Zw))++Uu;if(Hc&&Uc>=.08+U6.seen*.15)U6.update(s)Zq Hc&&!(Vc&16383))Ks.observe(s,Uc)Zq Hc Y8!Hb&&Uc>=net.Ys){Kw(Yi);Ji;}net.save(s,Uc);Vi Hc&&Uc>=nextMerge&&Uc<.975&&!Uz){nextMerge+=.085;Zo b=Wl;Za f=U1;net.solve(b,Zz,Xk 0,Hb-960))Zq U1>f+Wc&&U1-s.F()+Zw*Hd>(Z0-1)*(Wl.Xc-s.Xc)*Xy){s=Wl;if(soft){Hd=0;Qr.Wt s);}}Vi N>=20&&(Vc&16383)==0 Y8!Vc||(Vc&Vd==0)Js;Vi Zr Y8(Vc&8191)==0)updateCoalitions(s,Va)Zq Xs&&(Vc&4095)==0 W9 f=s.F()Zq f>K0){peak=s;K0=f;Vi(Vc&Vd==0){Y5.save(peak);K0=-Z9;}Vi(Vc&511)==0 Ja=Jc Vc>>8)%N);rerank(s,u);rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,Zr);fillQ((u+1)%N,Zr);Vi Xs)Z0=Uh+initprice*extra*Xk 0.0,Uh-Uc/pEnd);Y1 mu0>0.0)Z0=Uh+mu0*Xk 0.0,Uh-1.2*Uc);Vi soft W9 u=Uc/stopsoft;if(u>=Uh)closeWindows();Vk{if(Vc&&!Hd)++Wh;if(Vc&&(Vc&8191)==0){control=Ue control*exp(.10*(CH*.18-Wh/32.0)),.04,4.0);Wh=0 Zq!Qr.U3&&(Vc Vp)==0)Qr.adjust(s);}Zw=Ve*.075*.25*control*pow(2.0/.075,u*u);}Vi adapt&&Vc&&(Vc&8191)==0 W9 rate=(Uu-X2)/8192.0;Za decay=Zr&&Xs?fade:0.01;Za target=factor*(Zr?1.2:Uh)*(Xs?0.019:0.003)*pow(decay,Uc*(1+curve*(1-Uc))*cooldown)Xd changes=0;Xn Yb&h=hist[Up]],v=Uf(i+1);changes+=h!=v;h=v;}Za goal=N*(1-exp(-kept*target*8192/N))Vn ratio=changes/(goal+.02)Zq Hc){ratio*=Ks.response;if(Uc>=startLag)ratio*=goalTune*drift.observe(s,tau,goal,changes,target,sens);Vi ema<0)ema=ratio;ema+=(ratio-ema)*rho;Za step=Ue-Ku*log(.025+live*ema+(1-live)*rate/(target+1e-6)),-.06,.06);adj=Ue adj+step,-1.8,Uh);X2=Uu;}U2=Uh/(T0*pow(Tend/T0,Uc)*exp(adj));}extension=recovery/U2;V6 m;Za Wf=-1;if(Zr&&Vc%GRate==0 Y8!heatBath(Jr,U2,Z0,soft?Zw:0,Wf))Zf}Y1 Zr&&(Va.s>>60)<(Zv)mode Y8!((Va.s&7)?braid(Jr,Yy,bias):four(Jr,Yy,bias)))Zf}Y1 Zr&&Jc Va.s>>60))<mode+fq Y8 Wj(Va.s>>48&15)<chance Y8!fan(Jr,U2,Z0,Zw*Y2 10,Hd),Wf))Zf}Y1!quick(Jr))Zf}Y1!propose(Jr,Zr)Qa d=V9,1,Z0)Zq soft Yb old=Qr.Vw(m)Vn Jl=Hp;Z3 rescue=[&](Za bump Y8 Xx||Xr<pivot)Zd;Za grant=Jl*(lose+Xr*Xr*ramp)Zq Xr>=origin+.01&&d+grant<=bump&&Jc Va.s>>34)&15)<freq Y8 d+grant+radiusW*scal<=bump)Zd;Z3 loss=[&]Y4{if(a<0||b>=N)Zd 0.;Zc V3[b];Zi e=Zl[x][y];Zd res[x]+bid[y]-(e&Xm*Kc*Yi+(e Jh*Kk;}Vn opt=Xk{loss(V4-1,Je),loss(V1,V4),loss(Je-1,V1+1)});grant=gateW*grant+grantW*opt;Vi d+grant>bump&&Y3,m)){W3=Xr>=origin?layers:0;if(chainStep(s,Qr,m,d+Jl,Z0,Zw,W3)){++Uu Zq!Hd)Ym}}}Zq d+Jl+Zw*old<=0){rescue(0);Zf}Z3 U5=Vo x){Zd d+Jl<=Zw*x;}Xd Xq=Qr.Vl(s,m,old,U5)Zq Xq==Zn::X7||U5(Xq)Y8!Xx&&Xr>=pivot Yb z0=Z2[V4],z1=Z2[Je]Xd pay=Qr.U3?0:Qr.Xh[V4]*Qr.Xe(z0,V4+V1+1-Je)+Qr.Xh[Je]*Qr.Xe(z1,V4);rescue(Zw*(pay-old));}Zf Vi!(Xx==2?fourPrec(Wz:Xx?Kv(Wz:Y3,m))Y8!Xx&&Zc(Va.s>>50&15)<liftR&&lift(s,m,Qr,Jl,Z0,Zw,Va)){Uu++Zq!Hd)Ym}Zf Vi!Xx)turn(s,Qr,m,Xq);Vk{Vq;Qr.update(s,m,Xq);}}Vk{if(d<0&&d+(Hp)<=0)Zf if(!Q3(Wz)Zf Vq;}Uu++Zq!Hd&&(d>0||soft||Z0!=Uh)&&s.Xc<=B)Ym}closeWindows();Ym Wq=0;}Ze uint16_t Jz Z5 Z5;Vg Vm=0;Yd buildNetEdges(Y8!Hb){Vm=0;Zd;}W0)memset(Jz[i],0,sizeof(uint16_t)*N)Ud r=0;r<Hb;++r){Zh X5*Qp=net.p[r];Yh+1<Hf)Jz[Qp[k]][Qp[Wy]++;}Vm=Hb;}Z6 Za J0 Y4{if(a<0||b<0||a>=N||b>=N||!Vm)Zd 0.0;Zd Y2 Uh,Za(Jz[a][b])/Vm);}Yp Band{using U64=Zt;Yp Ke{U64 a,b;Ke operator&(Ke x)J5{a&x.a,b&x.b};}Ke operator
|(Ke x)J5{a|x.a,b|x.b};}Yq mark(Zc k){(k<64?a:b)|=W7(k&63);}Yq del(Zc k){(k<64?a:b)&=~(W7(k&63))Wm Ws()J5 a?Xo(a):64+Xo(b)Wm pop(Y8 a Yb i=Xo(a);a&=a-1;Zd i Wm i=Xo(b)+64;b&=b-1;Zd i;}Yt has(Zc k)J5((k<64?a:b)>>(k&63))&1 Wm Yu()J5 __builtin_popcountll(a)+__builtin_popcountll(b);}operator Yt()J5 a||b;}};Ze Ke Y7(Zc i){Zd{i<64?(W7 i)-1:K8,i<=64?0ULL:(W7(i-64))-1};}Ze V0 M=128,H=1<<16,W=1024,K=24;Yp Job{Zc at,to,early,late,Q4,X2,Wo,Zz;ll o,p;Ke Qe,pref;};Yp Line{Ke rem,due;Zc tm,X2;Zv hash;Za Xp;};Yp Ed{Za raw,f;Zv code;Zc src;Jy J1;};Yp Back{Jy father,J1;}Xd Yy=244,degree=15,Jm=112,cap=6;Za W4=1.;Za fee=0.188,noise=.044,alpha0=.24,disp=.12;Zc cutbin[W*(K+8)]Vn margin=.11,bins=126;Za noise0[4096]Vn wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Z5={}Xd tries=5,land=2;Za breadth=1.04,capRange=.6,wide=1.4;Hi>select(Yv,X8 Yb n=Y2{N,126,Jm/2+Zs(Jm)})Zq Qb>=chance Yb Xz=Zs(N-n+1)Zq Zs(5)==0)Xz=Zs(2)?0:N-n;U9(brk,N,1);Zd{Xz,Xz+n}Wm Yu=Y2 land,(n+10)/11)Vn K1=Un,cash Z5,Kd Z5;Zc Kl Z5,center[2]Xd Xg=N,Yz=0;Zb i=1;i<N;i++Yb a=Up-1],b=Up]Vn ev=sv(Ql*Yi-.002*rv(Ql;cash[i]=(ev-grip*(res[a]+bid[b]))/K1+mix*(Vm?J0(Ql:U6.strength(Ql);Kl[i-1]=i;}cash[0]=.5;Za g=1.e6;Zc Ws=Zs(N),Xw=Zs(N)Ud r=0;r<tries;r++Yb i=1+Zs(Hr),a=Up-1]Xd num=Y2 Jw[a],14)Zq!num Xv u=X6[a][Zs(num)]Xd j=Kg Zq!j||abs(j-i)<n/6||abs(j-i)>capRange*N Qa b=cash[i]+cash[j]+(res[a]+bid[u]-sv(a,u)*Yi+.002*rv(a,u))/K1;if(b<g)Ws=i,Xw=j,g=b;}center[0]=Ws;center[1]=Xw;Za fuzz=wobble*(.5+Qb)Vn w=wide*Y2 N,Xk n,Zc(n*(1+Qb))))Ud i=1;i<N;++i Yb d=N;Xa<Yu;j++)d=Y2 d,abs(i-center[j]))Vn z=(d*Yu-.42*n)/w;Za near=z;Kd[i]=near+breadth*cash[i]-fuzz*shock[X9 Vp];brk[i-1]=0;}Jx(Kl,Kl+n-1,Kl+Hr,[&]Y4{Zd Kd[a]<Kd[b];});Yh<n-1;k++Yb i=Kl[k];Xg=Y2 i,Xg);Yz=Xk i,Yz);brk[i-1]=1;}Xg=Xk 0,Xg-1);Yz=Y2 N,Yz+1)Zq Xg<n/6)Xg=0;if(N-Yz<n/6)Yz=N;Zd{Xg,Yz}Wm K2=0,tab[H]={},loc[H],own Z5,Q7[M],Uj;Zv We[M]Vn Xp[M][M],share[M],Q2[M],Wg,K1;ll po[M],pp[M]Xd pi[M];Job J1[M];Ed pool[W*(K+8)];Line X0[W],after[W];Back route[M][W];Band(){RNG gen(212733)Zj Z3&x:We)x=gen.Ys();}Za w Y4 Zh{Zi e=Zl[a][b];Zd(e&Xm*Wg-(e Jh*Kk;}Yq prepare(Yv,X8,Zc l,Zc r,Yt rev){K1=Un;Wg=Yi*Kc;Zc m=0;U9(own,N,-1)Ud i=l;i<r;Yb j=i+1;Y6 j<r&&!brk[j-1])++j;Job&z=J1[m++];z.at=i;z.to=j;i=j;}Uj=m;if(rev)reverse(J1,J1+m);po[0]=pp[0]=pi[0]=0;Z7<m;i++){Z3&z=J1[i]Xd a=z.at,b=z.to;Zc low=0,K0=N;Wk Ja=X1;own[u]=i;low=Xk low,J6-k+a);K0=Y2 K0,Qh-k+a);}z.Wo=b-a;z.early=rev?r-K0-z.Wo:low-l;z.late=rev?r-low-z.Wo:K0-l;z.o=Um;z.p=Us Zq rev)Qg(z.o,z.p);z.Q4=Z2[rev?b-1:a];z.X2=Z2[rev?a:b-1];po[i+1]=po[i]+z.o;pp[i+1]=pp[i]+z.p;pi[i+1]=pi[i]+z.Wo;Q7[i]=i;}sort(Q7,Q7+m,Vo i,Zc j){Zd J1[i].late<J1[j].late;});Z7<m;i++)J1[Q7[i]].Zz=i;Zc Vw=l?Z2[l-1]:N,Ys=r<N?Z2[r]:N;J1[m].X2=rev?Ys:Vw;J1[m].Q4=rev?Vw:Ys;Z3 arc=[&]Y4{Zd rev?w(b,a):w(Ql;};Xb<=m;a++Ja=J1[a].X2,b=a==m?0:a+1,v=J1[b].Q4;Za z=arc(J7;Q2[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(rev?bid[u]-res[v]:res[u]-bid[v]))+alpha0*(rev?bid[u]:res[u]));}Z7<=m;i++){Job&d=J1[i];d.pref={};d.Qe={}Zq i<m)Y0=d.at;k<d.to;k++Yb v=X1;Zb a:(rev?succ[v]:Qe[v]))if(own[a]>=0&&own[a]!=i)d.Qe.mark(own[a]);}Za Qf[K]Xd nn=0,ind[K]Xd k=i==m?0:i+1;Xa<=m;j++W9 Vl=arc(d.X2,J1[j].Q4)-Q2[j]+share[j?j-1:m]-share[i];Xp[Qc=Vl/K1;if(Vm&&j!=m&&j!=i&&j!=k W9 ns=rev?J0(J1[j].Q4,d.X2):J0(d.X2,J1[j].Q4)Zq ns>0.01)Vl+=0.12*K1*ns;Vi j==m||j==i||j==k Qa z=Vl-disp*K1*(.014*abs(pi[k]-pi[j])+.2*Y2 4,Xk{0,J1[j].early-pi[k],pi[k]-J1[j].late})))Zq nn==degree&&Qf[nn-1]>=z Xv t=
Y2 nn,degree-1);Y6 t&&Qf[t-1]<z)Qf[t]=Qf[t-1],ind[t]=ind[t-1],--t;Qf[t]=z;ind[t]=j;nn=Y2 nn+1,degree);}Xa<nn;j++)d.pref.mark(ind[j]);}}Yq scan(Zk,X8,Zc l,Zc r,Yt rev,Za stop){prepare(s,Va,l,r,rev)Xd m=Uj;Line*x=X0,*y=after;x[0]={Y7(m),Y7(m),0,m,0,0}Xd n=1,Z4=-1,ix=0;Za K0=1.e-12,low=-1.;Zc owner=0,id0=-1;Za ev=fee*K1*(.4+1.2*Qb),eta=noise*K1*1.7*Qb Vn inv=W4*Xy/K1;ev/=K1;eta/=K1;Z7<4096;i++)noise0[i]=eta*shock[X9 Vp];Yh<m&&n;k++Y8!(k&3)&&Zu>stop)Xj Zc num=0;K2++Xd counts[256]={}Vn floor=low-margin;Ke suffix={~Y7(k+1).a&Y7(m).a,~Y7(k+1).b&Y7(m).b};Xa<n;j++){Z3&t=x[j];Ke a=t.rem;Zc w=Q7[t.due.Ws()],expires=J1[w].late,at=t.tm;if(expires<at Xv v=t.X2;Ke heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Xd gaps=heads.Yu();Ke Km=(heads|J1[v].pref)&a;Zc base=heads.Ws()Zq base+1<m&&a.has(base+1))Km.mark(base+1)Zq expires==at)Km={},Km.mark(w);Y6 Km Yb i=Km.pop();Z3&z=J1[i]Zq z.early>at||z.late<at||(i!=w&&expires<at+z.Wo)||(z.Qe&a)Xv g=gaps+Zc(i&&a.has(i-1))+Zc(a.has(i+1))-1;if(g>cap)Zf ll C=0;if(i!=base){Ke b=a&Y7(i);Y6 b Ja=b.Ws()Xd e;if(u<64){U64 Qy=(~b.a)&(K8<<u)Zq Qy){e=Xo(Qy);b.a&=(K8<<e);}Vk{e=64;b.a=0;}}Vk{U64 Qy=(~b.b)&(K8<<(u-64));e=64+Xo(Qy);b.b&=(K8<<(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Za d=t.Xp+Xp[v][i]-C*inv;Ke tail=a;tail.del(i)Zq tail.a==suffix.a&&tail.b==suffix.b W9 Xc=d+Xp[i][Wy Zq Xc>K0)K0=Xc,Z4=k,owner=j,id0=i;}Zv h=t.hash^We[i]Xd b=(h+We[i]*13585u)Hq;Za fit=d-ev*g+noise0[X9&4095]Zq fit<floor&&n>Yy/2&&h!=0 Xv e;if(tab[b]==K2&&pool[loc[b]].code==h&&pool[loc[b]].J1==i){e=loc[b]Zq d<=pool[e].raw)Zf counts[cutbin[e]]--;}Vk tab[b]=K2,loc[b]=e=num++Xd bin=84+Zc(Ue(fit-low)*bins,-84.,171.));counts[bin]++;cutbin[e]=bin;pool[e]={d,fit,h,j,(Jy)i};}}Zc cap=Yy,K3=255;Y6 K3>0&&cap>counts[K3])cap-=counts[K3--]Zq num>=Yy)low+=(K3-84)/bins;Vk low=Xk-2.5,low-.2);n=0;Xb<num&&n<Yy;a++Yb b=cutbin[a]Zq b<K3||(b==K3&&--cap<0)Xv j=n++;Z3&c=pool[a]Xd i=c.J1;Z3&z=J1[i];Z3&t=y[j];t=x[c.src];route[k][j]={(Jy)c.src,(Jy)i};t.Xp=c.raw;t.rem.del(i);t.due.del(z.Zz);t.tm+=z.Wo;t.X2=i;t.hash=c.code;}Qg(x,y);Vi Z4>=0 Yb ids[M];ids[Z4]=id0;ix=owner;Y0=Z4-1;k>=0;k--){Z3 z=route[k][ix];ids[k]=z.J1;ix=z.father;}Z3 p=Z2;Zc a=rev?r-pi[Z4+1]:l;Yh<=Z4;k++){Z3&z=J1[ids[rev?Z4-k:k]]Ud j=z.at;j<z.to;j++)p[a++]=Z2[j];Vi!X4(p))Zd;if(Ut>B)W4=Y2 32.,W4*1.35);Vk{W4=Xk 1.,W4*.91)Zq scoreF(p)>s.F()+1.e-12)s.Wt p),Ym}}}Yq apply(Zk,X8,Za stop){Y6 Zu<stop){Z3[l,r]=select(s,Va)Xd a=r-l;scan(s,Va,l,l+a,Zs(2),stop);}}};Yd polish(Zk,Za Zz){Z8>firstSucc(N),lastPred(N);Yt K4=K7 Y6 K4&&Zu<Zz){K4=Zp Xb<N&&Zu<Zz;a++)Zb Wo=1;Wo<=4;Wo++)Zb dir=0;dir<2;dir++)Zb d=1;d<N;d++){V6 m;Xx=0;if(dir==0){V4=a;Je=a+Wo;V1=Je+d-1;}Vk{Je=a;V1=a+Wo-1;V4=a-d;Vi V4<0||V1>=N||Je>V1)Xj Wn Zq V9,1)>Wc&&Q3(Wz){Vq;K4=K7}Vi Zu>=Zz)Xj W0 Yb fs=N,lp=-1;Vj[Up]])fs=Y2 fs,Vx)Ud u:Qe[Up]])lp=Xk lp,Kg);firstSucc[i]=fs;lastPred[i]=lp;}Xb+2<N&&Zu<Zz;++a Yb x=Z2[a],cMax=Y2{Hr,hi[x],firstSucc[a]-1})Ud c=a+2;c<=cMax;++c Yb y=Z2[c]Zq lo[y]>a||lastPred[c]>=a)Zf V6 m{};Xx=1;V4=a;Je=-1;V1=c;deltaSwap(Wz Zq V9,1)>Wc&&feasibleSwap(Wz){Vq;K4=K7 Xj}}}}Ym}Yd Qi(Zo&W5,Qt&Wd){Zo W6;W6.Wt Wd);Yt improves=W5.Xc>B?W6.Xc<W5.Xc:W6.Xc<=B&&W6.F()>W5.F()+Wc;if(improves&&X4(Wd)){W5=std::move(W6);Yx(W5);}}Yd mergeChains(Zk,X8,Zc Xg,Zc Yz,Za K5){Yp Chain{Z8>jobs,required;Zg<ll>U7{0};}Uk[2];Z8>color(N,-1),Qf(N,0)Xd X3=0;V7 run=1+Zs(6);Y0=Xg;k<Yz;Yb stop=Y2 Yz,k+1+Zs(run))Zj;k<stop;++k Yb v=X1;Chain&c=Uk[X3];color[v]=X3;c W8.Kp;Qf[v]=Zc(c W8 Yk
);c.U7.Zm c.U7.K9+Jf);}X3^=1;Vi Uk[1]W8.Xt)Zd;Zb d=0;d<2;++d)Zb v:Uk[d]W8 Yb need=0;Vr)if(color[u]==1-d)need=Xk need,Qf[u]);Uk[d].required.Zm need);}V7 n0=Uk[0]W8 Yk,n1=Uk[1]W8 Yk,stride=2*(n1+1);Vh Xl=-1e100;Zg<Za>dp((n0+1)*stride,Xl);Zg<Zv char>Qs(dp Yk,0);V7 Vw=Uf(Xg-1),after=Uf(Yz);Vh gainWeight=Qm+s.G);Z3 arc=Vo u,Uy gainWeight*sv(J7 Ur(J7;};dp[0]=dp[1]=0;Z7<=n0;++i)Xa<=n1;++j Yb U8=i*stride+2*j,k=Xg+i+j;if(dp[U8]==Xl&&dp[U8+1]==Xl Xv prev0=i?Uk[0]W8[i-1]:Vw,prev1=j?Uk[1]W8[j-1]:Vw;ll ctx=L0+Yn[Xg]+Uk[0].U7[i]+Uk[1].U7[j]Ud d=0;d<2;++d Yb h=d?j:i,other=d?i:j;Zh Chain&c=Uk[d]Zq h==Zc(c W8 Yk)||c.required[h]>other Xv v=c W8[h]Zq k<V2||k>Vu Qa f0=dp[U8]+arc(prev0,v),f1=dp[U8+1]+arc(prev1,v)Xd dest=d?U8+3:U8+stride;dp[dest]=Xk f0,f1)-K5*Za(ctx*V8)/B;Qs[dest]=f1>f0;}}Zc i=n0,j=n1,off=i*stride+2*j;Zc d=dp[off+1]+arc(Uk[1]W8.K9,after)>dp[off]+arc(Uk[0]W8.K9,after);Z8>p=Z2;Y0=Yz-1;k>=Xg;--k Yb Q5=Qs[i*stride+2*j+d];He=d?Uk[1]W8[--j]:Uk[0]W8[--i];d=Q5;}Qi(s,p);}Yd K6(Zk,X8,Zc Yy,Zc maxRun,Za K5,Za Zz){Yp Unit{Zc begin,end,earliest,latest;ll U7,Z0;};Zg<Unit>Uj;Z8>owner(N);Xb<N;Yb b=Y2 N,a+1+Zs(maxRun));Unit u{a,b,0,N,Um,Us}Ud h=a;h<b;++h Yb v=Z2[h];owner[v]=Uj Yk;u.earliest=Xk u.earliest,V2-(h-a));u.latest=Y2 u.latest,Vu-(h-a));}Uj.Zm u);a=b;}V7 n=Uj Yk;Yy=Y2 Yy,n);V7 masks=1<<(Yy-1),Jm=2*Yy,Wr=masks*Jm;Vh Xl=-1e100;Z8>needed(n*Yy,0)Ud X0=0;X0<n;++X0)Zb t=0;t<Yy&&X0+t<n;++t){Zh Unit&u=Uj[X0+t]Ud h=u.begin;h<u.end;++h)Zb p:Qe[Z2[h]]Yb idx=owner[p]Zq idx>=X0&&idx!=X0+t)needed[X0*Yy+t]|=1<<(idx-X0);}}Vh Wg=Qm+s.G);Zg<Za>link(n*(4*Yy+1));Xb<n;++a)Zb b=Xk 0,a-2*Yy);b<Y2 n,a+2*Yy+1);++b Yb x=Z2[Uj[a].end-1],y=Z2[Uj[b].begin];link[a*(4*Yy+1)+2*Yy+b-a]=Wg*sv(x,y)Ur(x,y);}Zg<Za>dp(Wr,Xl),Ys(Wr);Zg<Zv Jy>back((n+1)*Wr);Z8>Yu(masks),advance(1<<Yy)Ud m=1;m<masks;++m)Yu[m]=Yu[m>>1]+(m&1)Ud m=1;m<(1<<Yy);++m)advance[m]=(m&1)?1+advance[m>>1]:0;dp[Yy-1]=0;Zb Q8=0;Q8<n;++Q8 Y8(Q8&7)==0&&Zu>=Zz)Zd;fill(Ys.Yl,Ys.Qj,Xl)Ud m=0;m<masks;++m Yb X0=Q8-Yu[m]Zq X0<0||X0>=n Xv Q9=m<<1;if(n-X0<Yy&&(Q9>>(n-X0))Xv Qo=Uj[X0].begin;ll ctx=L0+Yn[Qo]Ud Qy=Q9;Qy;Qy&=Qy-1){Zh Z3&u=Uj[X0+Uo(Qy)];Qo+=u.end-u.begin;ctx+=u.U7 Wm Jn=((1<<Y2 Yy,n-X0))-1)&~Q9 Zj;Jn;Jn&=Jn-1 Yb t=Uo(Jn),b=X0+t Zq(needed[X0*Yy+t]&~Q9)||Qo<Uj[b].earliest||Qo>Uj[b].latest Xv combined=Q9|(1<<t),Q6=advance[combined],dest=(combined>>(Q6+1))*Jm+Yy+t-Q6;Za Z4=Xl;Zc Q2=0;Zb z=0;z<Jm;++z W9 Kd=dp[m*Jm+z]Zq Kd==Xl Xv a=X0+z-Yy;if(a>=0)Kd+=link[a*(4*Yy+1)+2*Yy+b-a]Zq Kd>Z4){Z4=Kd;Q2=m*Jm+z;}Vi Z4==Xl)Zf Z4-=K5*Za(ctx*Uj[b].Z0)/B;if(Z4>Ys[dest]){Ys[dest]=Z4;back[(Q8+1)*Wr+dest]=Q2;}}}dp.Qg(Ys)Wm z=max_element(dp.Yl,dp.Yl+Jm)-dp.Yl Zq dp[z]==Xl)Zd;Z8>p(N)Xd end=N;Zb Q8=n;Q8>0;--Q8 Yb X0=Q8-Yu[z/Jm],idx=X0+z%Jm-Yy;Zh Z3&u=Uj[idx];end-=u.end-u.begin;copy(Z2.Yl+u.begin,Z2.Yl+u.end,p.Yl+end);z=back[Q8*Wr+z];}Qi(s,p);}Yd exactBudget(Zk Y8 N>18||s.Xc<=B)Zd;V7 size=1<<N;Zg<ll>ctx(size,L0),Z4(size,B+1);Zg<Zv char>Qs(size);Z8>need(N,0);Wv)Zb p:Qe[v])need[v]|=1<<p;Z4[0]=0;Zb Vs=0;Vs<size;++Vs Y8 Vs)ctx[Vs]=ctx[Vs&(Vs-1)]+O[Uo(Vs)]Zq Z4[Vs]>B Xv Qo=__builtin_popcount(Vs)Ud Xg=(size-1)^Vs;Xg;Xg&=Xg-1 Yb v=Uo(Xg)Zq(need[v]&~Vs)||Qo<V2||Qo>Vu)Zf ll Xc=Z4[Vs]+ctx[Vs]*V8+Jf*POUT[v]Xd dest=Vs|(1<<v)Zq Xc<Z4[dest]){Z4[dest]=Xc;Qs[dest]=v;}}Vi Z4.K9<=B){Z8>p(N)Xd Vs=size-1;Y0=Hr;k>=0;--k){He=Qs[Vs];Vs^=1<<He;}s.Wt p);Ym}}J3 smallSearch(Zk,Za Zz){Z8>Wd(N),need(N);Wv)Vr)need[v]|=1<<u;Zv visits=0;Yt stopped=Zp Z3 dfs=[&](Z3&&self,Zc k,Zc Vs
,ll ctx,ll Xc,Za g,Za e)->Yq{if((++visits&4095)==0&&Zu>=Zz)stopped=K7 if(stopped||Xc>B)Zd;if(k==N W9 f=logq(g)-Za(Xc)/B-0.002*e;if(f>U1){s.Wt Wd);Ym}Zd;}Wv)if(!(Vs&(1<<v))&&Vu<k)Zd;Wv Y8(Vs&(1<<v))||(need[v]&~Vs)||V2>k Xv X2=k?Wd[k-1]:-1;Wd[k]=v;self(self,k+1,Vs|(1<<v),ctx+Jf,Xc+V8*ctx+POUT[v]*Jf,g+sv(X2,v),e+rv(X2,v));}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;}Yd exactWindowDP(Zk,Za Zz Y8 Zu>=Zz)Zd;Zg<Z8>>C(N+1);Zg<ll>forcedO(N+1,L0)Xd maxC=0;Yh<=Hf){Wv Y8 Vu<k)forcedO[k]+=Jf;Y1 V2<k&&Vu>=k)C[k].Kp;}maxC=Xk maxC,Wj C[k]Yk)Zq maxC>20)Zd;}Zg<Z8>>bitOf(N+1,Z8>(N,-1));Yh<=Hf)Ua<Wj C[k]Yk;++b)Hh[C[k][b]]=b;Z3 solveLinear=[&](Za Wg,Za Z0)->Z8>{Yp St{Zi Vs;X5 X2;Za Kd;Zc Qs;};Zg<Zg<pair<X5,X5>>>Kz(N+1);Zg<Zg<St>>lay(2);lay[0].Zm{0u,-1,0.0,-1});V0 HSIZE=1<<20,MAX_ST=24000;Zg<Zt>hkey(HSIZE,K8);Z8>hval(HSIZE,-1),touched;touched.reserve(16384);Yh<Hf Y8(k&7)==0&&Zu>=Zz)Zd{}Xd mustBitMask=0,Jo=-1;Z8>elig;Wv)if(V2<=k&&Vu>=k){elig.Kp Zq Vu==k Y8 Hh[v]>=0)mustBitMask|=1<<Hh[v];Vk Jo=v;}}Zc szK=Wj C[k]Yk,nextBit[22];Ua<szK;++b)nextBit[b]=bitOf[Wy[C[k][b]];Yp EI{Zc v,ob,nb;Zi preq;};Zg<EI>einf;Zb v:elig){Yt blk=Zp Zi preq=0;Vr Y8 Qh<k Xv bu=Hh[u]Zq bu>=0)preq|=1u<<bu;Vk{blk=K7 Xj}Vi!blk)einf.Zm{v,Hh[v],bitOf[Wy[v],preq});}Z3&curL=lay[k&1];Z3&Jp=lay[!(k&1)];Jp.clear()Ud Qo:touched){hkey[Qo]=K8;hval[Qo]=-1;}touched.clear()Ud si=0;si<Wj curL Yk;++si){Zh St&st=curL[si];Zi missM=Ko mustBitMask&~st.Vs;Zc nMiss=__builtin_popcount(missM)+(Jo>=0?1:0)Zq nMiss>1)Zf ll ctx=forcedO[k];Zi mm=st.Vs,proj=0;Y6 mm Yb b=Uo(mm);mm&=mm-1;ctx+=O[C[k][b]]Xd nb=nextBit[b]Zq nb>=0)proj|=1u<<nb;}for(Zh Z3&ei:einf Yb v=ei.v;if(ei.ob>=0&&((st.Vs>>ei.ob)&1u))Zf if(nMiss==1 Y8 Jo>=0 Y8 v!=Jo)Zf}Y1 ei.ob<0||!((missM>>ei.ob)&1u))Zf Vi(ei.preq&~st.Vs)!=0)Zf Zi nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Vn lk=st.X2>=0?(Wg*sv(st.X2,v)Ur(st.X2,v)):0.0;Za nv=st.Kd+lk-Z0*Za(ctx*V8+Jf*POUT[v])*Xy;Zt We=((Zt)nm<<10)|(Zt)(v+1)Xd h=Jc We*0x9e3779b97f4a7c15ULL)>>(64-20));Y6 hkey[h]!=K8&&hkey[h]!=We)h=(h+1)&(HSIZE-1)Zq hkey[h]==K8){hkey[h]=We;hval[h]=Wj Jp Yk;touched.Zm h);Jp.Zm{nm,(X5)v,nv,si});}Vk{Zc ix=hval[h]Zq nv>Jp[ix].Kd){Jp[ix].Kd=nv;Jp[ix].Qs=si;}}}Vi Jp.Xt)Zd{}Zq Jp Yk>MAX_ST){Jx(Jp.Yl,Jp.Yl+MAX_ST,Jp.Qj,[](Zh St&a,Zh St&b){Zd a.Kd>b.Kd;});Jp.U0(MAX_ST);}Kz[Wy.reserve(Jp Yk)Zj Z3&v:Jp)Kz[Wy.emplace_back(v.X2,v.Qs);}Z3&fin=lay[N&1]Zq fin.Xt)Zd{}Xd bi=0;Zb i=1;i<Wj fin Yk;++i)if(fin[i].Kd>fin[bi].Kd)bi=i;Z8>ord(N)Xd ci=bi;Y0=N;k>=1;--k){ord[k-1]=Kz[k][ci].Ws;ci=Kz[k][ci].Xw;}Zd ord;}Vn Z0=Uh;Zb it=0;it<5&&Zu<Zz;++it W9 Wg=Qm+(Uz?s.G:Wl.G));Z3 p=solveLinear(Wg,Z0)Zq p.Xt)Xj ll c=Ut Vn prevBest=U1;Qi(s,p)Zq c>B)Z0=Y2 1e6,Z0*2.5+0.5);Y1 Z0>Uh)Z0=Xk Uh,0.5*(Uh+Z0));Y1 it>=1&&fabs(U1-prevBest)<Wc)Xj}}Zc main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Vh TL=atof(envs("ROUTE_TL","4.75"));RNG Va(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);readAll();N=Wj Xu;L0=Xu;B=Xu;Qv.U0(N);O.U0(N);PIN.U0(N);POUT.U0(N);Qsum=0;Xn){Qv[i]=readReal();O[i]=Xu;PIN[i]=Xu;POUT[i]=Xu;Qsum+=Qv[i];anchorCost+=PIN[i]*L0+O[i]*POUT[i];}SR.assign(Zx)N*N,0)J9<Zx)N*N;i++)SR[i]=Y2 readMilli(),100000u)J9<Zx)N*N;i++)SR[i]|=Y2 readMilli(),1000u)<<17;Zc M=Wj Xu;succ.Ww,{});Qe.Ww,{})Ud e=0;e<M;e++Ja=Wj Xu-1,v=Wj Xu-1;succ[u].Kp;Qe[v].Zm u);}lo.U0(N);hi.U0(N);Xn){lo[i]=Wj Xu-1;hi[i]=Wj Xu-1;}U=Qsum+100.0*(Hr);Xy=Uh/(Za)B;propagateWindows();Xn)data0[i]={Zc(O[i]),Zc(PIN[i]),X5(lo[i]),
X5(hi[i])}Vn maxRowS=0 Kr W9 m=0;Ua<N;b++)m=Xk m,sv(Ql);maxRowS+=m;}QG_EST=Xk Uh,Qsum+0.7*maxRowS);toll=.15;slotPrices();Kw(Uh/QG_EST);Uv;Zg<pair<string,Z8>>>Q0;Z8>edf=Kn[](Zc,Uy Vv(v);})Zq edf.Xt||!X4(edf)){Vy none(N,0);edf.clear();edfFrom(none,0,&edf);}Q0.Zm{"edf",edf})Zq N>1)Q0.Zm{"sidney",Qz(sidneyOrder(Y2 TL*0.14,Zu+0.55)))})Zq N>1)Q0.Zm{"nn",Kn[](Zc X2,Uy X2<0?1e-9*Vv(v):wEdge(X2,v);})})Vn Qq=0;if(N>1&&N<=600)Q0.Zm{"cc",Qz(cycleCoverPath(Qq))})Zq N>10)jointSeeds(Q0,Va,TL*0.13);Zo Jg;Yt have=Zp Za bestSeedF=-Z9;ll Wa=numeric_limits<ll>::Xk)Zj Z3&[name,p]:Q0 Y8!X4(p))Zf ll c=Ut Vn f=scoreF(p);Yt better=!have||(c<=B&&(Wa>B||f>bestSeedF))||(c>B&&Wa>B&&c<Wa)Zq better){Jg.Wt p);have=K7 bestSeedF=f;Wa=c;}Vi!have Y8!X4(edf))Zd 1;Jg.Wt edf);}Yx(Jg);Yt exact=N<=10&&smallSearch(Jg,TL*0.8)Zq N>=2&&!exact){exactBudget(Jg);exactWindowDP(Jg,Y2 TL*0.25,Zu+0.45))Zq Jg.Xc>B){K6(Jg,Va,7,1,1e10,TL*0.2)Ud pass=0;pass<8&&Jg.Xc>B&&Zu<TL*0.18;++pass)mergeChains(Jg,Va,0,N,1e6)Ud restart=0;Jg.Xc>B&&Zu<TL*0.96;++restart){Zo attempt=Jg;if(restart%3==1){Zh Z3&p=Q0[Zs(Q0 Yk)].Xw;if(X4(p))attempt.Wt p);}budgetPhase(attempt,Va,Y2 TL*0.96,Zu+TL*0.065))Zq attempt.Xc<Jg.Xc)Jg=std::move(attempt)Zq Jg.Xc>B)K6(Jg,Va,7,1+Zs(5),1e10,TL*0.96);}}Yx(Jg);{Zc mobility=0;W0)mobility+=hi[i]-lo[i]Vn cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;anneal(Jg,Va,TL*(N<50?.962:cutoff),.7);Jg=Uz?Jg:Wl;if(N>=50&&!Uz W9 tm=Zu Zq Hb)net.solve(Jg,Y2 TL*.945,tm+TL*0.05));buildNetEdges()Vn preBF=U1;Ze Band w;w.apply(Jg,Va,TL*.98)Zq Hb&&U1>preBF+Wc&&Zu<TL*.990){Jg=Wl;net.solve(Jg,Y2 TL*.992,Zu+TL*0.015),Xk 0,Hb-960));}}}Zo s=Uz?Jg:Wl;polish(s,TL*0.994)Zq!Uz&&Zu<TL){s=Wl;polish(s,TL);}}Qt&out=Uz?Jg.p:Wl.p;string buf Qd){buf+=to_string(out[mirrored?Hr-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;}
