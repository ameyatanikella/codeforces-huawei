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
#define Z3 best
#define Z4 [505]
#define Z5 auto
#define Z6 Ze inline
#define Z7 Zg<Zc
#define Z8 Zb i=0;i
#define Z9 numeric_limits<Za>::infinity()
#define Ya Zb v=0;v<N;
#define Yb ){Zc
#define Yc Zd Zp
#define Yd Ze void
#define Ye Zb u=0;u<N;u++)
#define Yf Zb u=0;u<N;u++
#define Yg s.invQG
#define Yh Zk,Zh Move&m
#define Yi s.pos
#define Yj Zb k=0;k
#define Yk .size()
#define Yl begin()
#define Ym offerBest(s);
#define Yn s.PO
#define Yo Zb u=0;u<N;
#define Yp Zd true;
#define Yq struct
#define Yr next
#define Ys void
#define Yt bool
#define Yu count
#define Yv Zh Zk
#define Yw s.PP
#define Yx Zb j=0;j
#define Yy offerBest
#define Yz width
#define Y0 min(
#define Y1 precedenceBlock(s
#define Y2 (Zc a,Zc b)
#define Y3 recent
#define Y4 while(
#define Y5 else
#define Y6 prefix
#define Y7 ){if(
#define Y8 sizeof(Zc)
#define Y9 Zb a=0;a
#define Xa cost
#define Xb ;Zc
#define Xc distance
#define Xd IN[IP]>='0'&&IN[IP]<='9')
#define Xe weight
#define Xf right
#define Xg Yb a=m.a,b=m.b,c
#define Xh break;
#define Xi impossible
#define Xj max(
#define Xk 524287)
#define Xl __builtin_ctzll
#define Xm value
#define Xn diff
#define Xo fraction
#define Xp mainPass
#define Xq empty()
#define Xr readInt()
#define Xs )Zf Zc
#define Xt second
#define Xu m.type
#define Xv [&](Zc
#define Xw INV_B
#define Xx start
#define Xy front
#define Xz Z2[k]
#define X0 last
#define X1 left
#define X2 side
#define X3 Z8<N;i++
#define X4 validOrder
#define X5 int16_t
#define X6 preferred
#define X7 forbidden
#define X8 RNG&rng
#define X9 rng.Yr()
#define Va rng
#define Vb total
#define Vc iters
#define Vd Ze Za
#define Ve 131071)
#define Vf scale
#define Vg Ze Zc
#define Vh Zh Za
#define Vi }if(
#define Vj Y5 if(
#define Vk Zb v:succ
#define Vl delta
#define Vm netEdgeTotal
#define Vn ;Za
#define Vo ;Zb
#define Vp &65535
#define Vq applyMove(s,m)
#define Vr Zb u:pred[v]
#define Vs mask
#define Vt Zb k
#define Vu >>17)
#define Vv hi[v]
#define Vw smithRatio
#define Vx before
#define Vy Yi[v]
#define Vz Zg<char>
#define V0 coalFwd
#define V1 constexpr Zc
#define V2 m.c
#define V3 lo[v]
#define V4 x=Z2[a],y=Z2
#define V5 m.a
#define V6 Ya v++)if
#define V7 Move
#define V8 Zh Zc
#define V9 PIN[v]
#define Ua deltaF(s,m
#define Ub (IN[IP++]-'0')
#define Uc frac
#define Ud clamp(
#define Ue s.at
#define Uf dGi;s.Ei+=m.dEi;s.syncGE(
#define Ug 1.0
#define Uh coalBwd
#define Ui units
#define Uj chain
#define Uk i][j]
#define Ul Za Z0,Za Zw
#define Um Yn[b]-Yn[a]
#define Un .001+38*Y0.01,Yg)
#define Uo fill_n
#define Up __builtin_ctz
#define Uq Z2[i
#define Ur prepareIncoming()
#define Us -0.002*rv
#define Ut Yw[b]-Yw[a]
#define Uu fullCost(p)
#define Uv accepted
#define Uw makeCandidates()
#define Ux r.Z1
#define Uy IN[IP]==
#define Uz BEST.p.Xq
#define U0 resize
#define U1 BEST_F
#define U2 invT
#define U3 freeAll
#define U4 multiplier
#define U5 reject
#define U6 memory0
#define U7 tokens
#define U8 offset
#define U9 bestSeedCost
#define Wa u][v]
#define Wb 1e-12
#define Wc order
#define Wd key
#define We carry
#define Wf slope
#define Wg feasibleSamples
#define Wh Z6 Yt
#define Wi (Zc)
#define Wj Vt=a;k<b;k++
#define Wk pred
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
#define Wv ){Za
#define Ww Ya++v
#define Wx assign(N
#define Wy Zn::Xc
#define Wz k+1]
#define W0 s,m)
#define W1 Zc v){Zd
#define W2 Z8<N;++i
#define W3 Xa+=m.dC;s.Gi+=m.Uf)
#define W4 rebuild
#define W5 prevDepth
#define W6 costPrice
#define W7 incumbent
#define W8 candidate
#define W9 1ULL<<
#define Qa .jobs
#define Qb )Zf Za
#define Qc Va.uni()
#define Qd ;Yj<N;k++
#define Qe rank
#define Qf swap
#define Qg hi[u]
#define Qh considerRoute
#define Qi end()
#define Qj Y3.Yu
#define Qk a,b)
#define Ql Ug/Xj Ug,Qsum
#define Qm memcpy
#define Qn pos
#define Qo row
#define Qp coverBound
#define Qq win
#define Qr parent
#define Qs Zh Z7>
#define Qt ;memmove(p
#define Qu v=Y3.Yr[u]
#define Qw cutoff=Xj 0.,ans.Wd-noise)-center
#define Qx bits
#define Qy repairToward
#define Qz seeds
#define Q0 alpha
#define Q1 prior
#define Q2 feasibleMove
#define Q3 from
#define Q4 prev
#define Q5 shift
#define Q6 dueOrder
#define Q7 layer
#define Q8 selected
#define Q9 Yb u
#define Ja m.dGi
#define Jb Zc((
#define Jc m.dEi
#define Jd m.b
#define Je O[v]
#define Jf cur
#define Jg >>19)
#define Jh alternatives(s);Uw;initQ(Zr);Ur
#define Ji .001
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
#define Jt v=0;Y4 Xd v=v*10
#define Ju x=Z2[p1],y=Z2[p2
#define Jv Yh Xg=m.j,d=V2+1
#define Jw PREFN
#define Jx nth_element
#define Jy short
#define Jz netEdgeFreq
#define J0 netStrength
#define J1 job
#define J2 Ze Z7
#define J3 Ze Yt
#define J4 Zh Yh
#define J5 Zh{Zd
#define J6 lo[u]
#define J7 u,v)
#define J8 r.Yr()
#define J9 Zj Zy i=0;i
#define Ka ;Zh Zi M=0x1FFFFu;Ja=Jb n1&M)
#define Kb 56&15)<activeP&&na)u=active[(
#define Kc val
#define Kd Mask
#define Ke m.dC
#define Kf Yi[u]
#define Kg y==x||y==x+1)Yc
#define Kh Y2{Zd(a<0||b<0)
#define Ki changed
#define Kj .000002
#define Kk ranking
#define Kl choices
#define Km scheduleBy(
#define Kn (Zi)
#define Ko Zm v)
#define Kp Zk,Zn&w
#define Kq ;Y9<N;a++
#define Kr flow
#define Ks remCount
#define Kt lambda
#define Ku precedenceSwap
#define Kv edgePrices
#define Kw credit
#define Kx gain
#define Ky trace
#define Kz high
#define K0 unit
#define K1 generation
#define K2 minbin
#define K3 improved
#define K4 costWeight
#define K5 frontierSearch
#define K6 true;
#define K7 ~0ULL
#define K8 back()
#define K9 template<class
#define Ha net.n
Yq RNG{Zt s;explicit RNG(Zt x):s(x?x:88172645463325252ULL){}Zt Yr(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Za uni(){Zd(Yr()>>11)*(Ug/9007199254740992.0)Wm Z1(Zc n){Zd Wi(((Yr()Wu*(Zt)Kn n)Wu;}};Ze Zh char*envs(Zh char*k,Zh char*d){Zh char*v=getenv(k);Zd v?v:d;}Ze Vz IN;Ze Zy IP=0;Yd readAll(){IN.U0(1<<22);Zy Wo=0 Zj;;Y7 Wo==IN Yk)IN.U0(IN Yk*2);Zy r=fread(IN.data()+Wo,1,IN Yk-Wo,stdin)Zq r==0)Xh Wo+=r;}IN.U0(Wo);IN.Zm 0);}Yd skipWs(){Y4 IN[IP]&&(Uy' '||Uy'\n'||Uy'\r'||Uy'\t'||Uy'\v'||Uy'\f'))IP++;}Ze ll Xr{skipWs();ll Jt+Ub;Zd v;}Ze Zi readMilli(){skipWs();Zi Jt+Kn Ub;v*=1000;if(Uy'.'){IP++;Zi Vf=100;Y4 Xd{v+=Vf*Kn Ub;Vf/=10;}}Zd v;}Vd readReal(){skipWs()Vn Jt+Ub Zq Uy'.'){IP++Vn f=0.1;Y4 Xd{v+=Ub*f;f*=0.1;}}Zd v;}Vg N;Ze ll L0,B;Ze Zg<Za>Qv;Ze Zg<ll>O,PIN,POUT;Ze Zg<Zi>SR;Ze Zg<Z7>>succ,Wk;J2>lo,hi;Vd Qsum,U;Z6 Zi sr Kh?0u:SR[Zx)a*N+b];}Z6 Za sv Kh?0.0:(Za)(SR[Zx)a*N+b]&0x1FFFFu)*0.001;}Z6 Za rv Kh?0.0:(Za)(SR[Zx)a*N+b]Vu*0.001;}Z6 Za logq(Za G){Zd U==0?0.0:log(Xj Qsum+G,Wb));}Vd Xw=Ug;Z6 Za dlogqFast(Za G,Za invQG,Za dG Y7 U==0)Zd 0.0;if(invQG>Ug||Qsum+G+dG<Ug)Zd logq(G+dG)-logq(G)Vn x=dG*invQG;if(x>=0.05||x<=-0.05)Zd logq(G+dG)-logq(G);Zd x*(Ug-x*(0.5-x*(Ug/3.0-x*0.25)));}Z6 Za fastAccept(Za z Wv zc=z>-20.0?z:-20.0;zc=zc<0.0?zc:0.0;int32_t Qx=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Qm(&r,&Qx,sizeof r)Vn v=z>-20.0?(Za)r:0.0;Zd z>=0.0?Ug:v;}J3 mirrored;Ze ll anchorCost;Ze ll fullCost(Qs&p){ll ctx=0,c=anchorCost;Zb a:p){c+=PIN[a]*ctx;ctx+=O[a];}Zd c;}Yd fullGEi(Qs&p,ll&Gi,ll&Ei){Gi=Ei=0;Yj+1<N;k++){Zi v=SR[Zx)p[k]*N+p[Wz];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Yd fullGE(Qs&p,Za&G,Za&E){ll Gi,Ei;fullGEi(p,Gi,Ei);G=(Za)Gi*0.001;E=(Za)Ei*0.001;}Vd scoreF(Qs&p Wv G,E;fullGE(p,G,E);Zd logq(G)-(Za)Uu/(Za)B-0.002*E;}J3 X4(Qs&p Y7(Zc)p Yk!=N)Yc Z7>Qn(N,-1)Qd Y7 p[k]<0||p[k]>=N||Qn[p[k]]!=-1)Yc Qn[p[k]]=k;}Ye{if(Qn[u]<J6||Qn[u]>Qg)Yc Vk[u])if(Qn[u]>=Qn[v])Yc}Yp}Yq Data{Zc o,p;X5 e,l;};Ze Data data0 Z4;J2>topo;Vg ANC_W=0;Ze Zg<Zt>ANC_BS,DESC_BS;Wh isAnc Y2{Zd(ANC_BS[Zx)a*ANC_W+(b>>6)]>>(b&63))&1ULL;}Wh hasInter Y2{Zh Zt*da=&DESC_BS[Zx)a*ANC_W],*ab=&ANC_BS[Zx)b*ANC_W]Vo w=0;w<ANC_W;++w)if(da[w]&ab[w])Yp Yc}Wh canBeAdj Y2{Zd a!=b&&!isAnc(Qk&&Xj lo[a]+1,lo[b])<=Y0 hi[a]+1,hi[b])&&!hasInter(Qk;}Yd propagateWindows(){Z7>indeg(N,0);Ye Vk[u])indeg[v]++;topo.clear();Z7>st;Ye if(!indeg[u])st.Zm u);Y4!st.Xq Q9=st.K8;st.pop_back();topo.Zm u);Vk[u])if(--indeg[v]==0)st.Ko Wm W=(N+63)/64;ANC_W=W;Zg<Zt>desc(Zx)N*W,0),anc(Zx)N*W,0)Vo i=N-1;i>=0;i--Q9=topo[i];Vk[u]){desc[Zx)u*W+v/64]|=W9(v%64)Vo w=0;w<W;w++)desc[Zx)u*W+w]|=desc[Zx)v*W+w];}}X3 Yb v=topo[i]Vo u:Wk[v]){anc[Zx)v*W+u/64]|=W9(u%64)Vo w=0;w<W;w++)anc[Zx)v*W+w]|=anc[Zx)u*W+w];}}ANC_BS=anc;DESC_BS=desc;Z5 members=[&](Zh Zg<Zt>&bs,Zc u){Z7>out;Zb w=0;w<W;w++){Zt x=bs[Zx)u*W+w];Y4 x Yb b=Xl(x);out.Zm w*64+b);x&=x-1;}}Zd out;}Vo round=0;round<4;round++){Yt Ki=Zp Zb i=N-1;i>=0;i--Q9=topo[i];Z7>d=members(desc,u)Zq d.Xq)Zf Z7>hs;Zb v:d)hs.Zm Vv);sort(hs.Yl,hs.Qi)Xb Z3=Qg Zj Zy k=0;k<hs Yk;k++)Z3=Y0 Z3,hs[k]-Wi(k+1))Zq Z3<Qg){Qg=Z3;Ki=K6}}X3 Yb v=topo[i];Z7>a=members(anc,v)Zq a.Xq)Zf Z7>ls;Zb u:a)ls.Zm J6);sort(ls.rbegin(),ls.rend())Xb Z3=V3 Zj Zy k=0;k<ls Yk;k++)Z3=Xj Z3,ls[k]+Wi(k+1))Zq Z3>V3){V3=Z3;Ki=K6}Vi!Ki)Xh}}J3 edfFrom(Zh Vz&placed,Zc Xx,Z7>*out=nullptr){Z7>indeg(N,0);Ye if(!placed[u])Vk[u])indeg[v]++;Zg<Z7>>bucket(N+1);priority_queue<pair<Zc,Zc>,Zg<pair<Zc,Zc>>,greater<pair<Zc,Zc>>>ready;Z5 release=Xv v,Zc k Y7
V3<=k)ready.push({Vv,v});Y5 bucket[V3].Ko;};Ye if(!placed[u]&&indeg[u]==0)release(u,Xx)Vo k=Xx;k<N;k++){Zb v:bucket[k])ready.push({Vv,v});bucket[k].clear()Zq ready.Xq)Yc Z5[h,v]=ready.top();ready.pop()Zq h<k)Yc if(out)out->Ko Vo w:succ[v])if(--indeg[w]==0)release(w,k+1);}Yp}K9 Priority,class OnPick>J2>listSchedule(Priority priority,OnPick onPick){Z7>incoming(N),due(N),Wc;Vz placed(N);Ww){incoming[v]=Wk[v]Yk;++due[Vv];}Yj<N;++k Yb Yu=0,cut=k Zj;cut<N;++cut){Yu+=due[cut]Zq Yu>=cut-k+1)Xh}Zc Z3=-1,X0=k?Wc.K8:-1;Za Xm=-Z9;Ww Y7 placed[v]||incoming[v]||V3>k||Vv>cut||Vv<k Qb x=priority(X0,v)Zq x>Xm){Z3=v;Xm=x;}Vi Z3<0)Zd{};Wc.Zm Z3);placed[Z3]=1;--due[hi[Z3]];Vk[Z3])--incoming[v];onPick(Z3);}Zd Wc;}J2>Km Zh function<Za(Zc,Zc)>&priority){Zd listSchedule(priority,[]Wi{});}J2>Qy(Qs&desired){Z7>Qe(N)Qd)Qe[desired[k]]=k;Zd Km Xv,W1-(Za)Qe[v];});}Vd QG_EST=Ug;Z6 Za wEdge Y2{Zd sv(Qk-0.002*QG_EST*rv(Qk;}Vd Vw(W1 Je==0?1e18:(Za)V9/(Za)Je;}Yq Dinic{Yq E{Zc to;Za cap;Zc rev;};Zg<Zg<E>>g;Z7>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Ys add(Zc a,Zc b,Za c){g[a].Zm{b,c,Wi g[b]Yk});g[b].Zm{a,0,Wi g[a]Yk-1});}Yt bfs(Zc s,Zc t){fill(lvl.Yl,lvl.Qi,-1);lvl[s]=0;Z7>q{s}J9<q Yk;i++)for(Z5&e:g[q[i]])if(e.cap>Wb&&lvl[e.to]<0){lvl[e.to]=lvl[q[i]]+1;q.Zm e.to);}Zd lvl[t]>=0;}Za dfs(Zc v,Zc t,Za f Y7 v==t)Zd f;Zb&i=it[v];i<Wi g[v]Yk;i++){E&e=g[v][i]Zq e.cap>Wb&&lvl[e.to]==lvl[v]+1 Wv d=dfs(e.to,t,Y0 f,e.cap))Zq d>Wb){e.cap-=d;g[e.to][e.rev].cap+=d;Zd d;}}}Zd 0;}Za Kr(Zc s,Zc t Wv f=0;Y4 bfs(s,t)){fill(it.Yl,it.Qi,0);Y4 Za d=dfs(s,t,1e300))f+=d;}Zd f;}Vz sourceSide(Zc s){Vz seen(g Yk,0);Z7>q{s};seen[s]=1 J9<q Yk;i++)for(Z5&e:g[q[i]])if(e.cap>Wb&&!seen[e.to]){seen[e.to]=1;q.Zm e.to);}Zd seen;}};J2>smithWithin(Zh Vz&inSet){Z7>X1(N,0);V6(inSet[v])Vr)if(inSet[u])X1[v]++;priority_queue<pair<Za,Zc>>pq;V6(inSet[v]&&!X1[v])pq.push({Vw(v),-v});Z7>out;Y4!pq.Xq Yb v=-pq.top().Xt;pq.pop();out.Ko Vo w:succ[v])if(inSet[w]&&--X1[w]==0)pq.push({Vw(w),-w});}Zd out;}J2>sidneyOrder(Za Zz){Vz rem(N,1)Xb Ks=N;Z7>out;Y4 Ks>0&&Zu<Zz){Z7>avail;V6(rem[v]){Yt ok=K6 Vr)if(rem[u]){ok=Zp Xh}if(ok)avail.Ko Wm zero=-1;Zb v:avail)if(Je==0){zero=v;Xh}if(zero>=0){out.Zm zero);rem[zero]=0;Ks--;Zf}Zc bestV=avail[0]Vo v:avail)if(Vw(v)>Vw(bestV))bestV=v;Vz A(N,0);A[bestV]=1;Za Kt=Vw(bestV),Vf=1;V6(rem[v])Vf+=V9+Kt*Je Vo iter=0;iter<40;iter++Yb s=N,t=N+1;Dinic d(N+2)Vn Qn=0;V6(rem[v]Wv w=V9-Kt*Je Zq w>0){d.add(s,v,w);Qn+=w;}Vj w<0)d.add(v,t,-w)Vo u:Wk[v])if(rem[u])d.add(v,u,1e300);}Za f=d.Kr(s,t)Zq Qn-f<=1e-9*Vf)Xh Vz X2=d.sourceSide(s),C(N,0)Vn sp=0,so=0;Zc cnt=0;V6(rem[v]&&X2[v]){C[v]=1;sp+=V9;so+=Je;cnt++;Vi!cnt||so<=0)Xh Za nl=sp/so;if(nl<=Kt*(1+Wb))Xh Kt=nl;A=C;}Z7>part=smithWithin(A)Vo v:part){out.Ko;rem[v]=0;Ks--;}Vi Ks>0)Zb v:smithWithin(rem))out.Ko;Zd out;}Yd jointSeeds(Zg<pair<string,Z7>>>&Qz,X8,Za Zz){Zg<ll>extra(N*N),initial(N);Yo++u)Ww){ll inversion=Xj 0LL,Je*PIN[u]-O[u]*V9);extra[u*N+v]=inversion;initial[v]+=inversion;}Vh prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zj Za Z0:prices Y7 Zu>Zz)Xh Z5 loss=initial;Z5 Xm=Xv X0,W1 wEdge(X0,v)/QG_EST-Z0*Za(loss[v])/B+0.04*Qc/N;};Z5 picked=Xv u){Ww)loss[v]-=extra[u*N+v];};Z5 Wc=listSchedule(Xm,picked)Zq X4(Wc))Qz.Zm{"joint",std::move(Wc)});}}J2>assignment(Zh Zg<Za>&w,Zc n,Za sign){Vh INF=Z9;Zg<Za>u(n+1,0),v(n+1,0),minv(n+1);Z7>p(n+1,0),way(n+1,0);Vz used(n+1)Vo i=1;i<=n;i++){p[0]=i;Zc j0=0;fill(minv.Yl,minv.Qi,INF);fill(used.Yl,used.Qi,0);do{used
[j0]=1;Zc i0=p[j0],j1=0;Za Vl=INF;Vh*Qo=&w[Zx)(i0-1)*n]Vo j=1;j<=n;j++)if(!used[j]Wv Jf=sign*Qo[j-1]-u[i0]-v[j]Zq Jf<minv[j]){minv[j]=Jf;way[j]=j0;Vi minv[j]<Vl){Vl=minv[j];j1=j;}}Yx<=n;j++)if(used[j]){u[p[j]]+=Vl;v[j]-=Vl;}Y5 minv[j]-=Vl;j0=j1;}Y4 p[j0]!=0);do{Zc j1=way[j0];p[j0]=p[j1];j0=j1;}Y4 j0);}Zd p;}J2>cycleCoverPath(Za&Qp Yb n=N+1;Vh FORBID=-1e7;Zg<Za>w(Zx)n*n,FORBID)Kq)Zb b=0;b<N;b++Y7!canBeAdj(Qk)Zf w[Zx)a*n+b]=wEdge(Qk;}Ya v++Y7 V3==0)w[Zx)N*n+v]=0;if(Vv==N-1)w[Zx)v*n+N]=0;}Z5 p=assignment(w,n,-1);Z7>nxt(n)Vo j=1;j<=n;j++)nxt[p[j]-1]=j-1;Qp=0;Y9<n;a++)Qp+=w[Zx)a*n+nxt[a]];Z7>cyc(n,-1);Z5 label=[&](){fill(cyc.Yl,cyc.Qi,-1)Xb c=0;Zb s=0;s<n;s++)if(cyc[s]<0 Yb x=s;Y4 cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;}Zd c;}Xb ncyc=label();Y4 ncyc>1 Wv Z3=-Z9;Zc ba=-1,bb=-1;Y9<n;a++Wv wa=w[Zx)a*n+nxt[a]]Vo b=a+1;b<n;b++)if(cyc[a]!=cyc[b]Wv g=w[Zx)a*n+nxt[b]]+w[Zx)b*n+nxt[a]]-wa-w[Zx)b*n+nxt[b]]Zq g>Z3){Z3=g;ba=a;bb=b;}}}Qf(nxt[ba],nxt[bb]);ncyc=label();}Z7>path;Zb x=nxt[N];x!=N;x=nxt[x])path.Zm x);Zd path;}Yq Zo{Z7>p,Qn;Zg<ll>PO,PP;ll Xa=0,Gi=0,Ei=0;Za G=0,E=0,invQG=Ug;Ys syncGE(){G=(Za)Gi*0.001;E=(Za)Ei*0.001;invQG=(Qsum+G>=Ug)?(Ug/(Qsum+G)):2.0;}Ys Wt Qs&perm){p=perm;Qn.Wx,0);PO.Wx+1,0);PP.Wx+1,0);W4(0,N-1);Xa=Uu;fullGEi(p,Gi,Ei);syncGE();}Ys W4(Zc a,Zc c){Vt=a;k<=c;k++){Qn[p[k]]=k;PO[Wz=PO[k]+O[p[k]];PP[Wz=PP[k]+PIN[p[k]];}}Za F()J5 logq(G)-(Za)Xa*Xw-0.002*E Wm at(Zc k)J5(k<0||k>=N)?-1:p[k];}};Yq V7{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z6 Ys deltaBlock(Yv,V7&m Xg=V2;Zc pa=Ue(a-1),x1=Z2[a],xb=Z2[b-1],y1=Z2[b],yc=Z2[c],nc=Ue(c+1);Zi o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Ka+(n2&M)+(n3&M))-Jb o1&M)+(o2&M)+(o3&M));Jc=Jb n1 Vu+(n2 Vu+(n3 Vu)-Jb o1 Vu+(o2 Vu+(o3 Vu);ll OA=Um,PA=Ut,OB=Yn[c+1]-Yn[b],PB=Yw[c+1]-Yw[b];Ke=OB*PA-OA*PB;}Wh precedenceBlock(J4 Xg=V2,lenA=b-a,lenB=c-b+1;if(lenA<=lenB){Wj)Zb y:succ[Xz]Yb q=Yi[y]Zq q>=b&&q<=c)Yc}}Y5{Vt=b;k<=c;k++)Zb x:Wk[Xz]Yb q=Yi[x]Zq q>=a&&q<b)Yc}}Yp}Wh feasibleBlock(J4 Xg=V2,lenA=b-a,lenB=c-b+1;Wj)if(k+lenB>hi[Xz])Yc Vt=b;k<=c;k++)if(k-lenA<lo[Xz])Yc Zd Y1,m);}Z6 Ys applyBlock(Yh Yb*p=Jq+V5,x=Jd-V5,y=V2+1-Jd,t Z4 Zq x<y){Qm(t,p,Y8*x)Qt,p+x,Y8*y);Qm(p+y,t,Y8*x);}Y5{Qm(t,p+x,Y8*y)Qt+y,p,Y8*x);Qm(p,t,Y8*y);}s.W4(V5,V2);}Z6 Ys deltaSwap(Yv,V7&m Yb p1=V5,p2=V2;Zc Ju],a=Ue(p1-1),b=Z2[p1+1],c=Z2[p2-1],d=Ue(p2+1);Zi o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Ka+(n2&M)+(n3&M)+(n4&M))-Jb o1&M)+(o2&M)+(o3&M)+(o4&M));Jc=Jb n1 Vu+(n2 Vu+(n3 Vu+(n4 Vu)-Jb o1 Vu+(o2 Vu+(o3 Vu+(o4 Vu);ll OM=Yn[p2]-Yn[p1+1],PM=Yw[p2]-Yw[p1+1];Ke=(O[y]-O[x])*PM+O[y]*PIN[x]+OM*PIN[x]-O[x]*PIN[y]-OM*PIN[y];}Wh Ku(J4 Yb p1=V5,p2=V2,Ju]Vo z:succ[x]Yb q=Yi[z]Zq q>p1&&q<=p2)Yc}Zb z:Wk[y]Yb q=Yi[z]Zq q>=p1&&q<p2)Yc}Yp}Wh feasibleSwap(J4 Yb p1=V5,p2=V2,Ju]Zq hi[x]<p2||lo[y]>p1)Yc Zd Ku(W0;}Z6 Ys applySwap(Yh){Qf(Z2[V5],Z2[V2]);s.W4(V5,V2);}Z6 Zc pickDist(X8 Y7 N<=1)Zd 1;Zt r=X9;Zi hi32=Kn(r Wu,lo32=Kn r;Zc lim=(lo32<3435973837u)?Y0 N-1,12):(N-1);Zd 1+Wi(((Zt)hi32*Kn lim)Wu;}Ze Zg<Z7>>X6;J2>PREF,Jw;Vd res Z4,bid Z4,Xe Z4 Z4,Q0,bPrice,gammaX;Vg Wp;Vd tax Z4 Z4,toll;Ze ll prof Z4 Z4;Vg lowP Z4,highP Z4;Yd slotPrices(){Yf Yb l=0,n=0;ll a Z4;V6(u!=v Y7 isAnc(J7||Vv<=J6)++l;Vj!isAnc(v,u)&&V3<Qg)a[n++]=Je*PIN[u]-O[u]*V9;}sort(a,a+n);ll*p=prof[u];p[l]=0;Yj<n;++k)p[l+Wz=p[l+k]+a[k]Xb x=lowP[u]=Xj l,J6),y=highP[u]=Y0 l+n,Qg);ll base=*min_element(p+x,p+y+1)Vo k=x;k<=y;k++
)p[k]-=base;}Ye Ya v++Yb l=Xj lowP[u],lowP[v]-1),r=Y0 highP[u],highP[v]-1)Zq l>r){tax[Wa=1e5;Zf}Z5 f=Xv k){Zd prof[u][k]+prof[v][Wz;};Y4 l<r Yb m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Y5 r=m;}tax[Wa=Xw*f(l);}}Yd Kv(Za t){Q0=.72;bPrice=.55;gammaX=.48;Wp=4;Yo++u)Ww)Xe[Wa=canBeAdj(J7?sv(J7*t-.002*rv(J7-toll*tax[Wa:-1e9;Zb pass=0;pass<Wp;++pass){W2 Wv Z3=-1e6,Xt=Z3;Yx<N;++j Wv q=pass%2?Xe[j][i]-res[j]:Xe[Uk-bid[j]Zq q>Z3)Xt=Z3,Z3=q;Vj q>Xt)Xt=q;Vi Xt<-10)Xt=Z3<-10?0:Z3;Za&x=pass%2?bid[i]:res[i];x=.55*x+.45*(bPrice*Xt+(1-bPrice)*Z3);}}}Yd alternatives(Yv){Vd kernel Z4 Z4;Za T=(Ji+38*Yg)*.12,l Z4,r Z4,sum Z4;X3){r[i]=1;Yx<N;j++Wv x=(Xe[Uk-res[i]-bid[j])/T;kernel[Uk=x<-24?0:exp(Y0 x,16.));}}Zb pass=0;pass<14;pass++){Uo(sum,N,.003);X3 Wv z=.003;Yx<N;j++)z+=kernel[Uk*r[j];l[i]=1/z;Yx<N;j++)sum[j]+=l[i]*kernel[Uk;}Yx<N;j++)r[j]=1/sum[j];}X3){res[i]-=.72*T*log(l[i]);bid[i]-=.72*T*log(r[i]);}}Yd Uw{X6.Wx,{});Y9<N;++a){Z5&Qo=X6[a]Vo b=0;b<N;++b)if(canBeAdj(Qk)Qo.Zm b)Xb Yu=Y0 24,Zc(Qo Yk));partial_sort(Qo.Yl,Qo.Yl+Yu,Qo.Qi,Xv x,Zc y){Zd Xe[a][x]-Q0*bid[x]>Xe[a][y]-Q0*bid[y];});Qo.U0(Yu);}PREF.assign(Zx)N*24,0);Jw.Wx,0);Y9<N;++a){Jw[a]=Wi X6[a]Yk;copy(X6[a].Yl,X6[a].Qi,PREF.Yl+Zx)a*24);}}Yq LinkHistory{Zc Yr Z4[16];Zv char pool Z4[16][16],options Z4[16];Ys indexRows(){X3)Yx<Yu;j++Yb n=0;Yj<Yu;k++)if(Yr[i][k]>=0&&Yr[i][k]!=Yr[Uk)pool[Uk[n++]=k;options[Uk=n;}}Zc alternative(Zc i,Zc j,Zv seed Yb n=options[Uk;Zd n?pool[Uk[(seed*n)>>8]:j Wm Yu=0,slot=0;Ys save(Yv){W2)Yr[Uq]][slot]=Ue(i+1);slot=(slot+1)&15;Yu=Y0 Yu+1,16);indexRows();}};Ze LinkHistory Y3;Vg V0 Z4,Uh Z4;Vg trust Z4,active Z4,na;Vg rare,activeP;Vd conf,Q1;Yd updateCoalitions(Yv,X8 Y7 N<4)Zd;Vd ev Z4,tmp Z4;Z8+1<N;++i Yb a=Uq],b=Uq+1];ev[i]=sv(Qk*Yg Us(Qk Xb freq=0;Yx<Qj;j++)freq+=Y3.Yr[a][j]==b;trust[a]=freq;ev[i]+=conf*(Ji+40*Yg)*freq/16.;tmp[i]=ev[i];}na=0;trust[Z2.K8]=0;Yx<N;j++)if(trust[j]<rare)active[na++]=j;Zc qidx=((N-1)*58)/100;Jx(tmp,tmp+qidx,tmp+(N-1))Vn thr=tmp[qidx]Xb Xx=0;W2 Y7 i+1==N||ev[i]<thr||i-Xx+1>=16||!Zs(16)){Vt=Xx;k<=i;++k){V0[Xz]=i-k+1;Uh[Xz]=k-Xx+1;}Xx=i+1;}}}Vg BADA Z4,Wq=0;Vd BESTV Z4;Yd refreshBad(Yv){Ze pair<Za,Zc>Wd Z4;Zc n=0;Yj+1<N;++k Yb a=Xz,b=Z2[Wz Vn v=sv(Qk*Yg Us(Qk;Wd[n++]={v-Xj v,BESTV[a])-gammaX*bid[b],a};}Wq=Xj 1,Y0 n,N/10));Jx(Wd,Wd+Wq-1,Wd+n);Z8<Wq;++i)BADA[i]=Wd[i].Xt;}J3 propose(Yv,X8,V7&m,Zv Zr=0){Zt r0=X9;Zi b0=Kn(r0 Wu,b1=Kn r0;if(N>=5&&b0<(Zr?3650722201u:2018634629u)Yb x=Wi(((Zt)b1*Kn N)Wu,y;{V8 xb=Yi[BADA[((b1>>16)*Kn Wq)>>16]],msk=-Wi((Wq!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}V8 px=Z2[x];Zh Zi cs=Y0 Zr?Zr:24u,Kn Jw[px]);Zt r1=X9 Xb prefDir=0;if(Zr&&Qj>=4&&(r1 Wu<1073741824u Yb v=Y3.Yr[px][Zs(Qj)]Zq v<0)Yc y=Vy;}Vj!cs||Kn(r1 Wu<687194767u)y=Wi(((Zt)Kn r1*Kn N)Wu;Y5{Zi k1=1u+Kn(((Zt)Kn r1*cs)Wu Xb entry=PREF[Zx)px*24+Zs(Wi k1)];y=Yi[entry&0xFFFF];prefDir=entry>>16;Vi Kg Zt r2=X9 Xb glim=(Zr||Kn(r2 Wu<2576980378u)?Y0 6,N):N;Zc Jj=1+Wi(((Zt)Kn r2*Kn glim)Wu;Zh Yt lt=x<y;Yt sd=(r2&1ULL)!=0;if(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zq Zr&&((r2>>42)&7ULL)<3ULL Yb clen=sd?V0[Z2[y]]:Uh[px];Jj=clen Wm a1=sd?x+1:Xj 0,x-Jj+1),b1p=sd?y:x+1,c1=sd?Y0 N-1,y+Jj-1):y-1;Zc b2=sd?Y0 x,y+Jj):Xj y+1,x-Jj+1);Xu=0;V5=lt?a1:y;Jd=lt?b1p:b2;V2=lt?c1:x;Wn;Yp}if(N>=3&&b1<1073741824u Yb p1=Zs(N),d=1+pickDist(Va),p2=p1+d;if(p2>=N)Yc Xu=1;V5=p1;V2=p2;Jd=-1;deltaSwap(W0;Yp}Zi rl=Kn(X9 Wu Xb Wo=1+(rl>=2362232013u)+(rl>=3435973837u)Zq rl>=3951369912u)Wo=4+Zs(5)Xb d=pickDist(Va),i
=Zs(N);Zh Yt fw=(X9&1ULL)!=0;Xu=0;V5=fw?i:i-d;Jd=fw?i+Wo:i;V2=fw?i+Wo+d-1:i+Wo-1;if(V5<0||Jd<=V5||V2<Jd||V2>=N)Yc Wn;Yp}Wh four(Yv,X8,V7&m,Zc Yz,Zc bias){Zt r=X9 Xb x=Zs(N),y Zq(r&7)<2&&Wq)x=Yi[BADA[Zs(Wq)]]Xb u=Z2[x]Zq(r&24)&&Jw[u])y=Yi[PREF[24*u+Zs(1+Zs(Y0 12,Jw[u])))]Vp];Vj(r&32)&&Qj>=4 Yb Qu[Zs(Qj)]Zq v<0)Yc y=Vy;}Y5 y=Zs(N)Zq Kg Zc a=Y0 x+1,y),c=Xj x+1,y)Xb p=1+Zs(Yz),q=1+Zs(Yz)Zq(r&192)==0)p=V0[Z2[y]],q=Uh[u]Zq((r>>12)&15)<(Zv)bias)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q;}Y5 b=a+p,d=c+q;if(a<0||b>=c||d>N)Yc Xu=2;V5=a;Jd=b;V2=d-1;m.j=c;Z5 cross=Xv i,Zc j Yb x=Ue(i-1),y=Ue(j-1),v=Ue(i),w=Ue(j);Zi l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);Ja+=Jb t&Ve+(z&Ve)-Jb l&Ve+(h&Ve);Jc+=Jb t Vu+(z Vu)-Jb l Vu+(h Vu);};cross(a,c);cross(b,d);Ke=(Yn[d]-Yn[b])*(Yw[c]-Yw[a])-(Yw[d]-Yw[b])*(Yn[c]-Yn[a]);Yp}Wh fourPrec(Zh Jv;Wj)Vk[Xz])if(Vy>=b&&Vy<d)Yc Vt=c;k<d;k++)Zb v:Wk[Xz])if(Vy>=b&&Vy<c)Yc Yp}Wh fourFeas(Zh Jv;Wj)if(k+d-b>hi[Xz])Yc Vt=c;k<d;k++)if(k+a-c<lo[Xz])Yc Zc step=d-c-(b-a)Zq step)Vt=b;k<c;k++)if(k+step<lo[Xz]||k+step>hi[Xz])Yc Zd fourPrec(W0;}Yd fourApply(Jv;Zc temp Z4;Z5 p=Jq;copy(p+a,p+b,temp);copy(p+c,p+d,temp+(b-a))Qt+a+(d-c),p+b,(c-b)*Y8);copy(temp,temp+(b-a),p+d-(b-a));copy(temp+(b-a),temp+(b-a)+(d-c),p+a);s.W4(a,d-1);}Wh Q2(J4){Zd Xu==2?fourFeas(W0:Xu==0?feasibleBlock(W0:feasibleSwap(W0;}Z6 Ys applyMove(Yh Y7 Xu==2)fourApply(W0;Vj Xu==0)applyBlock(W0;Y5 applySwap(W0;s.W3;}Z6 Za deltaF(J4,Zc phase,Za Z0=Ug Y7 phase==0)Zd-(Za)Ke*Xw;Vh v=dlogqFast(s.G,Yg,(Za)Ja*0.001)-Z0*(Za)Ke*Xw-(Za)Jc*2e-6;Zd(s.Xa+Ke>B&&Ke>0)?-Z9:v;}Vd estimateT0(Yv,X8,Zc phase Wv sum=0;Zc cnt=0;Zb it=0;it<4000&&cnt<600;it++){V7 m Zq!propose(Jr)Qb d=Ua,phase)Zq d<0&&isfinite(d)){sum+=-d;cnt++;}}Zd cnt?(sum/cnt)/0.9:1e-6;}Ze Zo Wl;Vd U1=-Z9;Yd Yy(Yv Y7 s.Xa>B)Zd;Za f=s.F()Zq f>U1){U1=f;Wl=s;}}Yd budgetPhase(Zk,X8,Za Zz){Zo cheapest=s;Za T0=estimateT0(s,Va,0),T=T0,U2=Ug/T,Xx=Zu Zj long it=0;s.Xa>B;it++Y7(it&255)==0 Wv t=Zu Zq t>Zz)Xh Za Uc=(t-Xx)/Xj 1e-9,Zz-Xx);T=T0*pow(1e-4,Uc);U2=Ug/T;}V7 m Zq!propose(Jr)Qb d=Ua,0)Zq d<0&&Qc>=fastAccept(d*U2))Zf if(!Q2(W0)Zf Vq Zq s.Xa<cheapest.Xa)cheapest=s;}s=std::move(cheapest);}Yq Zn{Ze V1 X7=1000000;Yt U3=Zp Zc Vb=0,Y6 Z4={},D Z4,U4 Z4;alignas(32)X5 LOK[528],HIK[528],Xe[528];Ys adjust(Yv){Yj<N;++k Yb&w=U4[Xz];w=Ud w+(D[k]?2:-1),4,20);}Wt s);Yj<N;++k)Y6[Wz=Y6[k]+D[k];Vb=Y6[N];}Vg Xc(Zc v,Zc k){Zd Xj{0,V3-k,k-Vv});}Ys refresh(Yv,Zc k Yb v=Xz;LOK[k]=V3-k;HIK[k]=k-Vv;Xe[k]=U4[v];D[k]=Xe[k]*Xc(v,k);}Ys Wt Yv){Yj<N;++k)refresh(s,k)Wm Vx(Zh V7&m)J5 Vb?Y6[V2+1]-Y6[V5]:0;}K9 Reject>Yt run(Zc Q3,Zc to,Zc sh,Zc&Xn,Reject&U5)Zh{Zb j0=Q3;j0<=to;j0+=16 Yb mx=0,sum=0;if(j0+15<=to){Zb j=j0;j<j0+16;j++Yb w=Xj 0,Xj LOK[j]-sh,HIK[j]+sh));mx=Xj mx,w);sum+=w*Xe[j];}}Y5{Zb j=j0;j<=to;j++Yb w=Xj 0,Xj LOK[j]-sh,HIK[j]+sh));mx=Xj mx,w);sum+=w*Xe[j];}Vi mx>8)Yc Xn+=sum;if(U5(Xn))Yc}Yp}K9 Reject>Zc Vl(J4,Zc old,Reject U5)Zh{if(U3)Zd 0;V8 a=V5,b=Jd,c=V2;if(Xu==2 Yb j=m.j,d=c+1,z=-old Zq!run(a,b-1,d-b,z,U5)||!run(j,c,a-j,z,U5)||!run(b,j-1,d-j-b+a,z,U5))Zd X7;Zd z;Vi Xu Yb V4[c],u=Xc(x,c),v=Xc(y,a)Zq Xj J7>8)Zd X7;Zd Xe[a]*u+Xe[c]*v-D[a]-D[c]Wm Xn=-old;if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)Zd X7 Zq!run(a,b-1,c-b+1,Xn,U5)||!run(b,c,a-b,Xn,U5))Zd X7;Zd Xn;}Ys update(J4,Zc Xn Y7 U3)Zd;V8 was=Vb;Vb+=Xn;V8 a=V5,c=V2;if(Xu==1){refresh(s,a);refresh(s,c);}Y5 Vt=a;k<=c;++k)refresh(s,k)Zq Vb){Vt=was?a:0;k<=(was?c:N-1);++k)Y6[Wz=Y6[k]+D[k]Zq was&&Xn)Vt=c+2;k<=N;k++)Y6[k]+=Xn;}}}
;Vd rent;Ze Vh blend=0.253,alive=1.29,valuePrice=1.16;Ze Vh drop=2.4;Yd rerank(Yv,Zc u Yb i=Kf,Yu=0;Za r=1./(Un)Vn Wd[24],Vf=0.002+100.0*Yg;Zc*Qo=PREF.data()+24*u;Zb v:X6[u]Yb j=Vy,p=Ue(j-1)Vn join=sv(J7*Yg Us(J7,lost=sv(p,v)*Yg Us(p,v)Xb dv=Wy(v,i+(i<j)),du=Wy(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yn[j]-Yn[i+1],pm=Yw[j]-Yw[i+1];dCv=Je*pm-V9*om;dCu=om*PIN[u]-pm*O[u];}Y5{ll om1=Yn[i+1]-Yn[j+1],pm1=Yw[i+1]-Yw[j+1],om2=Yn[i]-Yn[j],pm2=Yw[i]-Yw[j];dCv=om1*V9-pm1*Je;dCu=O[u]*pm2-PIN[u]*om2;}Za penV=Vf*Y0 0.5,0.06*dv)+Ud 0.65*Za(dCv)*Xw,-0.5*Vf,2.0*Vf)Vn penU=Vf*Y0 0.5,0.06*du)+Ud 0.65*Za(dCu)*Xw,-0.5*Vf,2.0*Vf)Xb entry=((penV<=penU?2:1)<<16)|v;Za forgone=p<0?0:lost-res[p]Vn Xm=join-rent*tax[Wa-gammaX*forgone-(1-gammaX)*bid[v]*Q0-Y0 penV,penU)-Vf*(0.25*abs(i-j)/N)Zq p>=0)Xm-=Q1*Vf*(trust[p]/16.0)Zq v==X6[u].Xy())Xm+=.35*Vf;Za z=join*r,reg=z-(bid[v]+res[u])*r,di=abs(i+1-j),fee=r*tax[Wa Vn pu=dCu*(r*Xw),pv=dCv*(r*Xw)Vn place=Ud Y0 pu+.1*du,pv+.1*dv),-1.,3.)Vn Qq=.29*Y0 8.,.2*Y0 du,dv))-.74*Y0 1.,.2*du)-.54*Y0 1.,.2*dv)Vn fresh=1.9*z+3.02*reg-1.16*Xj 0.,reg)-1.18*forgone*r-1.37*Y0 1.,fee);fresh+=Qq-.4*Y0 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X6[u].Xy());fresh-=alive*(p>=0?trust[p]/16.:0.);fresh-=valuePrice*(.39*Ud pu,-1.,3.)+.25*Ud pv,-1.,3.)-.24*Ud Y0 pu,pv),-1.,2.)+.71*place+.51*Ud place,0.,2.));Xm=(1.-blend)*Xm*(r*4.9)+blend*fresh-drop*(i+1==j)Xb k=Yu++;Y4 k&&Wd[k-1]<Xm){Wd[k]=Wd[k-1];Qo[k]=Qo[k-1];--k;}Wd[k]=Xm;Qo[k]=entry;}}Vd initialExtraPrice(Yv Wv sum=0.0;Ww)sum+=abs(Za(Je)*Yw[N]-Za(V9)*Yn[N])*Xw;Zd Ud 0.003*N/(sum+0.1),0.45,4.0);}Vg tableQ Z4[32],slotsQ[25][32];Ze Zi Zl Z4 Z4;Yd fillQ(Zc u,Zv sh Yb cs=Y0 sh,(Zv)Jw[u]);Z8<32;++i Yb h=slotsQ[cs][i];tableQ[u][i]=cs?PREF[u*24+h]:u;}}Yd initQ(Zv sh){Z8<=N;i++)Zl[i][N]=Zl[N][i]=0;Vt=1;k<=24;++k Wv prob=0,g=0;Zc j=0;Zb i=1;i<=k;++i)g+=Ug/i;Z8<k;++i){prob+=g/k;g-=Ug/(i+1);Y4 j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Yo++u){fillQ(u,sh);Ww)Zl[Wa=(sr(J7&Ve+((sr(J7 Vu<<19);}}Vg oldP=2,GAP=6,coalP=3;Wh quick(Yv,X8,V7&m){Zt r=X9 Xb u=Jb Zt(Zi(r))*N)Wu Zq Zc(r>>Kb(r>>16 Vp)*na)>>16];Vj(r&3)==0&&Wq)u=BADA[((r>>16 Vp)*Wq)>>16]Xb id=0,x=Kf,e=tableQ[u][(r>>35)&31]Xb v=e Vp;if(Jb r>>47)&7)<oldP&&Qj>=4){id=((r>>56)*Qj)>>8;Qu[id]Zq v<0||Ue(x+1)==v){id=Y3.alternative(u,id,(r>>4)&255);Qu[id]Zq v<0)Yc}e=v Wm y=Vy Zq Kg Yt X1=x<y;Yt X2=((e>>16)&&((r>>40)&3))?Yt(e Vu:Yt(r>>42&1)Xb Jj=1+Jb(r>>50 Vp)*GAP)>>14)Zq Jb r>>43)&7)<coalP)Jj=X2?V0[v]:Uh[u];{if(X2?(x+Zc(X1)<V3-8||x+Zc(X1)>Vv+8):(y-Zc(X1)<J6-8||y-Zc(X1)>Qg+8))Yc Vi!(e>>16)&&oldP>Zc(r>>47&7)&&Qj>=4 Yb ref=id;Jj=1;if(X2){Y4 y+Jj<N&&Y3.Yr[Z2[y+Jj-1]][ref]==Z2[y+Jj])++Jj;}Y5{Y4 x>=Jj&&Y3.Yr[Z2[x-Jj]][ref]==Z2[x+1-Jj])++Jj;}}Zc z=X2?y+Jj:x+1-Jj;Zc a=V5=X1?Y0 x+1,Xj 0,z)):y;Zc b=Jd=X1?(X2?y:x+1):Y0 x,Xj y+1,z))Xb c=X1?Xj y,Y0 N,z)):x+1;V2=c-1;Zc i=a?Z2[a-1]:N,j=Z2[b-1],k=Z2[c-1],A=Z2[a],D=Z2[b],C=c==N?N:Z2[c];Zi g=Zl[i][D]+Zl[j][C]+Zl[k][A],h=Zl[i][A]+Zl[j][D]+Zl[k][C];Ja=Zc(g&Xk-Zc(h&Xk;Jc=Zc(g Jg-Zc(h Jg;Ke=(Yn[c]-Yn[b])*(Ut)-(Yw[c]-Yw[b])*(Um);Yp}Vg crossed Z4[6],xc Z4,scan;Vd term,Jk;Ze X5 merit Z4 Z4;Z6 Zc crossVal(Yv,Zc a,Zc c Q9=Z2[a-1],v=Z2[c-1],V4[c];Zd merit[u][y]+merit[v][x]-merit[u][x]-merit[v][y];}Yd pairCuts(Yv,Zc u Yb a=Kf+1,n=0,k[6]Zq a<N)Zb z=0;z<Jw[u];z++Yb b=Yi[PREF[24*u+z]Vp]Xb d=abs(b-a)Zq!b||d<2 Xs v=Z2[b-1],V4[b]Xb A=Wy(x,b)+Wy(y,a)Xb B=Wy(u,b-1)+Wy(v,a-1)Xb g=crossVal(s,Qk-Zc(term*28000*(Za(d)/N+.16*Y0 9,Y0 A,B))))Zq n>=6&&g<=k[5]Xs t=Y0 n,5);Y4
t&&k[t-1]<g)k[t]=k[t-1],crossed[u][t]=crossed[u][t-1],--t;k[t]=g;crossed[u][t]=y;n=Y0 6,n+1);}xc[u]=n;}Wh braid(Yv,RNG&r,V7&m,Zc Yz,Zc bias Q9=Ux(N),x=Kf+1 Zq!xc[u]||x>=N)Yc Zc y=Yi[crossed[u][Ux(1+Ux(xc[u]))]]Zq x>y)Qf(x,y)Zq!x||x+1>=y)Yc Zc a=0,b=0,c=0,d=0;Za Z3=-1e99;Yx<scan;j++){Zt w=J8 Xb i=1+Jb(w Wu*Yz)Wu Xb k=(w&15)<(Zv)bias?i:1+Jb(w>>8 Vp)*Yz)>>16)Xb A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zq!A||A<0||B>=C||D>=N Xs f=w&16?crossVal(s,A,C):crossVal(s,B,D);ll Xa=(Yn[D]-Yn[B])*(Yw[C]-Yw[A])-(Yw[D]-Yw[B])*(Yn[C]-Yn[A])Vn q=f-Xa*Jk;if(q>Z3)Z3=q,a=A,b=B,c=C,d=D,Ke=Xa;Vi!a)Yc Xu=2;V5=a;Jd=b;V2=d-1;m.j=c;Z5 add=Xv i,Zc j Yb x=Uq-1],y=Z2[j-1],v=Uq],w=Z2[j];Zi l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);Ja+=Jb t&Ve+(z&Ve)-Jb l&Ve+(h&Ve);Jc+=Jb t Vu+(z Vu)-Jb l Vu+(h Vu);};add(a,c);add(b,d);Yp}Vd coins[4096];Vg multiK,nShift;Wh fan(Yv,RNG&r,V7&m,Za U2,Za Z0,Za slack,Za&We){Zt a=J8,b=J8 Xb u=Jb Zt(Zi(a))*N)Wu Zq Zc(a>>Kb(a>>16 Vp)*na)>>16];Vj!(a&3)&&Wq)u=BADA[((a>>16 Vp)*Wq)>>16]Xb i=Kf+1,e=tableQ[u][a>>35&31],v=e Vp;if(Zc(a>>46&7)<oldP&&Qj>=4){Qu[(a>>56)*Qj>>8]Zq v<0)Yc e=v Wm j=Vy Zq i==j||i-1==j)Yc Yt X2=e>>16&&(a>>40&3)?Yt(e Vu:Yt(a>>42&1)Zq X2?Wy(v,i-(i>j))>8:Wy(u,j-(i<=j))>8)Yc Zc x=i==N?N:Uq],y=!j?N:Z2[j-1];ll q=Yn[j]-Yn[i],p=Yw[j]-Yw[i]Vn P=Xw*Z0*p,Q=Xw*Z0*q;Zc Jj=Zc(a>>43&7)<coalP?(X2?V0[v]:Uh[u]):1+Jb(a>>50)*nShift)>>14)Xb mn=i<j?(X2?j+1:0):j+1,mx=i<j?(X2?N:i-1):i-1;if(mn>mx)Yc Zc k=X2?Y0 mx,j+Jj):Xj mn,i-Jj);Zi l=Zl[Wa,h=Zl[u][x]+Zl[y][v];Vh Vf=Yg*Ji;Za th=1/U2,Z3=0;Zc kept=-1;Zb t=0;t<multiK;t++Yb w=k+(X2?t:-t)Zq w>mx||w<mn)w=X2?mn+t-1:mx-t+1;if(w<mn||w>mx)Xh Zc o=w?Z2[w-1]:N,d=w<N?Z2[w]:N;Zi ge=l+Zl[y][d]+Zl[o][x],old=h+Zl[o][d]Xb dg=Zc(ge&Xk-Zc(old&Xk,dr=Zc(ge Jg-Zc(old Jg Vn Jl=coins[b&4095]*th;Za z=slack+dg*Vf-dr*2e-6-(Yn[w]-Yn[i])*P+(Yw[w]-Yw[i])*Q+Jl;if(z>Z3){Z3=z;We=Jl;kept=w;Ja=dg;Jc=dr;Xh}b>>=12;Vi kept<0)Yc k=kept;V5=Y0{i,j,k});V2=Xj{i,j,k})-1;Jd=i+j+k-V5-V2-1;Ke=(Yn[k]-Yn[i])*p-(Yw[k]-Yw[i])*q;Yp}Vg maxBlock,extendC;J3 lift(Yh,Zn&w,Za Jl,Ul,RNG&r Xg=V2+1;Yt Xf=b-a<c-b;if(Y0 b-a,c-b)>4||c-a<3)Yc Zt keep[8]={};Z5&Qo=Xf?DESC_BS:ANC_BS;Z5 add=Xv v){Z5*p=&Qo[ANC_W*v]Vo z=0;z<ANC_W;z++)keep[z]|=p[z];}Xb l=Xf?b:a,h=Xf?c:b;Vt=Xf?a:b;k<(Xf?b:c);k++)add(Xz)Xb p Z4,t Z4,n=0,f=0;Yt spread=extendC&&Ux(16)<extendC;Zc Q4=-1;Zb d=0;d<h-l;d++Yb k=Xf?l+d:h-d-1,x=Xz;Yt force=keep[x>>6]>>(x&63)&1 Zq!force&&spread&&k==Q4){force=K6 add(x);Vi force Y7 n>=maxBlock)Yc t[n++]=x;if(spread&&((Xf?V0[x]:Uh[x])>1))Q4=k+(Xf?1:-1);}Y5 p[a+f++]=x;Vi!n||!f)Yc if(Xf){copy(Z2.Yl+a,Z2.Yl+b,p+a+f);copy(t,t+n,p+c-n);}Y5{reverse(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);copy(Z2.Yl+b,Z2.Yl+c,p+a+n)Wm dg=0,de=0,Vl=-w.Vx(m),u=Ue(a-1),v=u;ll po=Yn[a],dc=0;Zb i=a;i<=c;i++Yb x=i==c?Ue(c):p[i],y=Ue(i);Zi j=sr(u,x),k=sr(v,y);dg+=Zc(j&Ve-Zc(k&Ve;de+=Zc(j Vu-Zc(k Vu;u=x;v=y;if(i==c)Xh Zc d=Wy(x,i)Zq d>8)Yc Vl+=d*w.U4[x];dc+=(po-Yn[Yi[x]])*PIN[x];po+=O[x];Vi s.Xa+dc>B||dg*Ji*Yg-de*2e-6-Z0*dc*Xw+Jl<=Zw*Vl)Yc copy(p+a,p+c,Z2.Yl+a);s.W4(a,c-1);s.Xa+=dc;s.Gi+=dg;s.Ei+=de;s.syncGE();w.update(s,m,Vl);Yp}Vd shock[65536],therm,baseNoise;Vg lenG,keepG;J3 heatBath(Yv,RNG&r,V7&m,Za U2,Ul,Za&We Yb a=(Wq&&Ux(4)==0)?(Yi[BADA[Ux(Wq)]]+1)%N:Ux(N)Xb Wo=Y0 N-a,Ux(16)<keepG?V0[Z2[a]]:1+Ux(lenG))Xb b=a+Wo,V4[b-1],lo0=0,hi0=N-Wo;Zb i=a;i<b;i++Q9=Uq];lo0=Xj lo0,J6-i+a);hi0=Y0 hi0,Qg-i+a)Vo v:Wk[u])if(Vy<a)lo0=Xj lo0,Vy+1);Vk[u])if(Vy>=b)hi0=Y0 hi0,Vy-Wo);Vi lo0>hi0)Yc Zc l=Ue
(a-1),h=Ue(b);Z5 Xm=Xv i,Zc j){Zi z=sr(i,j);Zd Zc(z&Ve*Yg*Ji-Zc(z Vu*2.e-6;}Vn Q0=Z0*Xw*(Ut),beta0=Z0*Xw*(Um)Vn c0=Xm(l,x)+Xm(y,h)-Xm(l,h)-Q0*Yn[a]+beta0*Yw[a];Zv Vs=J8 Vp;Za T=therm/U2,ss=0;Zc Qn=-1;Za Z3=c0+T*baseNoise*shock[J8 Vp]-Y0 2.e-3,Zw*8)Vo k=lo0;k<=hi0+Wo;k++Y7(k>=a&&k<=b)||(k<a?k:k-Wo)<lo0||(k<a?k:k-Wo)>hi0 Xs i=Ue(k-1),j=Ue(k)Vn z=Xm(i,x)+Xm(y,j)-Xm(i,j)-Q0*Yn[k]+beta0*Yw[k]Vn nx=shock[(Vs+k)Vp]*T;if(z+nx>Z3)Z3=z+nx,Qn=k,ss=nx;Vi Qn<0)Yc V5=Y0 a,Qn);V2=Xj b,Qn)-1;Jd=Qn<a?a:b;Wn;We=Xj 0.,ss);Yp}Vg invK,invQ Z4[12],nr Z4;Yd Ur{Ya v++Yb n=0;Za Qe[12];Ye{if(Xe[Wa<-1e6 Qb x=Xe[Wa-Q0*res[u]Xb t=Y0 11,n)Zq n==12&&x<=Qe[11])Zf Y4 t&&x>Qe[t-1])Qe[t]=Qe[t-1],invQ[v][t]=invQ[v][t-1],t--;Qe[t]=x;invQ[v][t]=u;n=Y0 12,n+1);}nr[v]=n;}}Vg layers;Vd origin,extension,recovery;Vd weightR,limitR,pruneR,scal;Ze array<ll,3>oldKey[24];Vg W5;Vg tick,timeoutR;Vd caution;Vg dead Z4 Z4;Vg nextK,stepK;Z6 Ys turn(Kp,Zh V7&m,Zc Xn Y7 w.U3){Vq;Zd Wm*p=Jq+V5,x=Jd-V5,y=V2+1-Jd,t Z4 Zq x<y){Qm(t,p,Y8*x)Qt,p+x,Y8*y);Qm(p+y,t,Y8*x);}Y5{Qm(t,p+x,Y8*y)Qt+y,p,Y8*x);Qm(p,t,Y8*y)Wm was=w.Vb;w.Vb+=Xn;Zc Xx=was?w.Y6[V5]:0;ll o=Yn[V5],r=Yw[V5]Vo k=V5;k<=V2;k++Yb v=Xz;Z5&z=data0[v];Vy=k;Yn[Wz=o+=z.o;Yw[Wz=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Xe[k]=w.U4[v];w.D[k]=b*Xj 0,Xj l,h));w.Y6[Wz=Xx+=w.D[k];Vi w.Vb Y7!was)fill(w.Y6+1,w.Y6+V5+1,0)Zq!was)fill(w.Y6+V2+2,w.Y6+N+1,Xx);Vj Xn)Vt=V2+2;k<=N;k++)w.Y6[k]+=Xn;}s.W3;}J3 retried;J3 chainStep(Kp,Zh V7&m,Za room,Ul,Zc Wp Y7 Wp==W5)retried=Zp Zc old=w.Vx(m);oldKey[Wp]={s.Xa,s.Gi,s.Ei};Z5 no=[]Wi{Yc}Xb v=w.Vl(s,m,old,no)Zq v==w.X7)Yc turn(s,w,m,v);room-=v*Zw;Zc cuts[3]={V5,V5+V2+1-Jd,V2+1}Xb g=-1;Za low=1e5;Vt:cuts)if(k&&k<N Yb x=Z2[k-1],y=Xz;Zi e=Zl[x][y]Vn z=(e&Xk*Ji*Yg-.002*((e Jg*Ji)-res[x]-bid[y]Zq z<low)g=k,low=z;Vi g>0 Q9=Z2[g-1],v=Z2[g]Xb limit=Y0 Jw[u],stepK)Xb n=Y0 invK,nr[v])Vn Z3=Wp?-extension:0.,remain=0;Za bound=Wp?-extension-limitR*scal:0.;Za ceiling=Wp?pruneR*scal:0.;V7 more,backup;Zc arg1=N,arg2=N;Zh Yt branch=Wp&&!retried;Za Xt=Z3,Kw=0.;Zc Jm=limit+n;Zc trials=Jm?nextK:0;Zc z0=0,Wo=1;Zc a0=Z2[g-1],b0=Z2[g];Zi old=Zl[a0][b0]Vo t=0;t<trials;t+=2 Yb z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;Zc i=g,j=g;if(z<limit)j=Yi[PREF[u*24+z]Vp];Y5 i=Yi[invQ[v][z-limit]]+1;Zc Jj=Wo Zq++z0==Jm)z0=0,++Wo;if(i==j||i==j+1 Xs a=Y0 i,j),b=Xj i,j)Xb xi=i==g?a0:Uq-1],yi=i==g?b0:i==N?N:Uq],xj=j==g?a0:j?Z2[j-1]:N,yj=j==g?b0:Z2[j];Zi one=Zl[xi][yj],two=old+(i==g?Zl[xj][yj]:Zl[xi][yi]);ll po=Yn[i],pp=Yw[i],O2=Yn[j]-po,P2=Yw[j]-pp;Zc k0=i>j?Xj a+1,b-Jj):Xj 0,a-Jj),k1=i>j?Y0 b-1,a+Jj):Y0 N,b+Jj)Vo X2=0;X2<2;X2++Yb k=X2?k1:k0;if(k==a||k==b)Zf V7 h;Zc L=h.a=Y0 a,k),D=Xj b,k),C=h.b=a+b+k-L-D;h.c=D-1;if(L==V5&&D-1==V2&&C==cuts[1])Zf if(!w.U3&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8)Xs xk=k?Z2[k-1]:N,yk=k<N?Xz:N;Zi A=one+Zl[xj][yk]+Zl[xk][yi],Z=two+Zl[xk][yk];h.dGi=Zc(A&Xk-Zc(Z&Xk;h.dEi=Zc(A Jg-Zc(Z Jg;h.dC=(Yn[k]-po)*P2-(Yw[k]-pp)*O2;Za rem=room+h.dGi*Ji*Yg-Kj*h.dEi-h.dC*Z0*Xw;Zc d=w.Vx(h)Zq rem+Zw*d<=bound Xs p=w.Vl(s,h,d,Xv z){Zd rem<=Zw*z+bound;})Zq p==w.X7||rem<=Zw*p+bound Qb Kc=room+deltaF(s,h,1,Z0)Vn Kx=Kc-Zw*p;if(Kx<=bound)Zf array<ll,3>Wd{s.Xa+h.dC,s.Gi+h.dGi,s.Ei+h.dEi}Xb ix=Wp;Y4 ix<=W5&&oldKey[ix]!=Wd)ix++Zq ix<=W5)Zf if(Kx>0 Y7!Y1,h))Zf turn(s,w,h,p);Yp}{Z5 weak=Xv x,Zc y Y7 x==N||y==N)Zd 0.;Za q=res[x]+bid[y];Zi e=Zl[x][y];Zd q-(e&Xk*Ji*Yg+.002*((e Jg*Ji);}Vn opt=Xj{weak(xi,yj),weak(xj,yk),weak(xk,yi)});Kx+=Y0 ceiling,weightR*opt)Zq Kx
<=(branch?Xt:Z3)Xs x=Z2[L],y=Z2[D-1]Zq tick-dead[x][y]<timeoutR)Kx-=caution*scal;if(Kx<=(branch?Xt:Z3)||!Y1,h))Zf if(Kx>Z3 Y7 branch)backup=more,Xt=Z3,Kw=remain;Z3=Kx;more=h;remain=Kc;arg1=x;arg2=y;}Vj h.a!=more.a||h.b!=more.b||h.c!=more.c){backup=h;Xt=Kx;Kw=Kc;}bound=Xj bound,(branch?Xt:Z3)-ceiling);}}Vi more.b Y7 chainStep(s,w,more,remain,Z0,Zw,Wp-1))Yp dead[arg1][arg2]=tick;if(backup.b&&!retried){retried=K6 if(chainStep(s,w,backup,Kw,Z0,Zw,Wp-1))Yp}}}V7 inv;inv.a=V5;inv.c=V2;inv.b=cuts[1];inv.dC=-Ke;inv.dGi=-Ja;inv.dEi=-Jc;turn(s,w,inv,-v);Yc}Yq Survival{Zc seen=0,n Z4,X0 Z4;Ys update(Yv){++seen Qd Q9=Xz,v=Ue(k+1)Zq n[u]&&X0[u]==v)n[u]++;Y5 n[u]=1,X0[u]=v;}}Za strength Y2 J5 n[a]&&X0[a]==b?Y0 1.,Za(n[a])/Xj seen,1)):0.;}}U6;Yq Trellis{using U64=Zt;Ze V1 M=3841,H=8192,K=12288,J=4096;Yq Arc{Jy v,Q4;};Yq Front{Zc tail,Yr;Za score;};Yq Set{U64 Wd;Zc head;ll U7;U64 sig;};Yq Map{Set Wr[M+1]Xb Yu=0;Zc Qo[H]={};X5 Ws[4][J],Yr[4][M+1];Ys Wt){Yu=0;memset(Qo,0,sizeof(Qo));memset(Ws,0,sizeof Ws)Wm slot(U64 x){Zv g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Y4 Qo[g]&&Wr[Qo[g]].Wd!=x)g=(g+1)&(H-1);Zd g Wm add(U64 x,U64 sig=0 Yb&i=Qo[slot(x)]Zq!i){i=++Yu;Wr[i]={x,-1,0,sig}Vo b=0;b<4;b++){Z5&w=Ws[b][(sig>>(b*12))&(J-1)];Yr[b][i]=w;w=i;}}Zd i;}}tables[2];Front line[2][K];Arc choice Z4[K];X5 p[M]Z4;U64 Wd[512],Qx[M],tag Z4,Ky[M]Xb n=0;Zc size=3840;Za Xx=0.283,Yr=Xx;Trellis(){RNG r(93979)Vo z=0;z<512;z++){Wd[z]=(J8&~511ull)|z;if(z<505)tag[z]=J8&~(U64(J-1)<<((z&3)*12));}}Ys save(Yv,Za Uc Y7 Uc<Yr||n>=size||n>=M-1)Zd;copy_n(Jq,N,p[n++]);Yr+=(.985-Xx)/size;}Ys solve(Zk,Za stop,Zc U8=0,Za Z0=1.){copy_n(Jq,N,p[n])Xb r=n+1-U8;Uo(Qx,r,0);Uo(Ky,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->Wt);x->Wr[x->add(0)].head=0;u[0]={N,-1,0}Vn Wf=Yg*Ji;Za Z3=Wb;Zc end=-1,idx=-1;Za We=0;Z5 w=[&]Y2{Zi h=Zl[a][b];Zd(h&Xk*Wf-(h Jg*Kj;}Xb by[M]Qd Y7!(k&3)&&Zu>stop)Xh y->Wt);Yx<r;j++Yb v=p[j+U8][k];Qx[j]^=Wd[v];Ky[j]^=tag[v];by[j]=y->add(Qx[j],Ky[j])Wm q=0;Zc ref=Xz,Q1=k?Z2[k-1]:N;We+=w(Q1,ref)-Yn[k]*PIN[ref]*Xw*Z0;Zb h=1;h<=x->Yu;h++){Set&Q3=x->Wr[h]Zq Q3.head<0)Zf Zb b=0;b<4;b++)Zb t=y->Ws[b][(Q3.sig>>(12*b))&(J-1)];t;t=y->Yr[b][t]){U64 Xn=Q3.Wd^y->Wr[t].Wd;Zc z=Xn&511 Zq(z&3)!=b||z>=N||Xn!=Wd[z]||lo[z]>k||hi[z]<k Qb Kc=-1e30;Zc arg=0;Zb i=Q3.head;i>=0;i=u[i].Yr Wv f=u[i].score+w(u[i].tail,z)Zq f>Kc)Kc=f,arg=i;}Kc-=Q3.U7*PIN[z]*Xw*Z0;Set&to=y->Wr[t];to.U7=Q3.U7+O[z]Zq q>=K)Zf choice[k][q]={(Jy)z,(Jy)arg};v[q]={z,to.head,Kc};to.head=q;if(t==by[r-1]Yb X0=k+1<N?Z2[Wz:N;Za f=Kc-We+w(z,X0)-w(ref,X0)Zq f>Z3)Z3=f,end=k,idx=q;}++q;}Vi!q)Xh Qf(J7;Qf(x,y);Vi end<0)Zd;Z5 ans=Z2;Vt=end;k>=0;k--){Z5 a=choice[k][idx];idx=a.Q4;ans[k]=a.v;Vi X4(ans)&&scoreF(ans)>s.F()+Wb Y7 fullCost(ans)<=B)s.Wt ans),Ym Vj Z0<2.5&&Zu<stop)solve(s,stop,U8,Z0==1.?1.5:2.5);}}};Ze Trellis net;Yq Flow{Zt known Z4[8]={};X5 Q4 Z4={},place Z4={}Xb periods=0;Za turn=1.,nov=1.,response=1.,switched=-1.;Ys observe(Yv,Za Xo Yb dif=0,add=0,dist=0 Qd Q9=Xz,v=k==N-1?N:Z2[Wz;Zt&Qo=known[u][v/64],h=W9(v&63);dif+=v!=Q4[u];add+=!(Qo&h);Qo|=h;dist+=Y0 12,abs(place[u]-k));place[u]=k;Q4[u]=v;Vi++periods==1)Zd;Za z=dif+.03*N;turn+=.2*(Za(dif)/N-turn);nov+=.2*(add/z-nov)Vn movement=Ud dist/(9.*z)-(1.23-.46*Xo),-.55,.55);response=exp(0.5625*movement)Vn detect=nov;if(switched<0&&Xo<origin&&Xo>=.18&&detect<0.07){switched=Xo;origin=Xo;}}}Kr;Yq Pivot{Zc mode=1,extent=12,outer=5;Zc every=2048,bias=5;Za heat=.35,Xx=.28;Yq Option{ll Xa;
Za Wd;Zc cut,Kx,risk,Xn;};Yq List{Option a[16]Xb n,edge;Ys put(Option q Yb j=n++;Y4 j&&a[j-1].Wd<q.Wd)a[j]=a[j-1],--j;a[j]=q;}};Yq Pick{V7 m;Zc mid=0,Xn=0;Za Xm=0,Wd=0;};Vd jitter(Za amp,Zv seed,Zc u,W1 amp*shock[((seed^Zv(u*509+v))*0x9e3779b9u)>>16];}Yt choose(Yv,Zh Zn&w,Zc h,Ul,Za Jl,Za scatter,Zv seed,Pick&ans){List X1[41],Xf[41]Xb sizes[2]={};Vh Wf=Yg*Ji;Zh Yt clean=Qsum+s.G>=1.;V8 f=Z2[h-1],t=Z2[h];Zv base=Zl[f][t]Vo X2=0;X2<2;X2++Yb n=X2?N-h:h;Z5 groups=X2?Xf:X1;Zb Q5=0;Q5<=Y0 n-1,extent);Q5++Yb i=X2?h+Q5:h-Q5;Zc u=X2?Uq]:Uq-1]Zq Wy(u,h-1+X2)>8||(!Q5&&mode==2))Zf Z5&q=groups[sizes[X2]];q.n=0;q.edge=u Zq!Q5)q.put({0,0,h,0,0,0});Y5 Zb Wo=1;Wo<=Y0 n-Q5,outer);Wo++Yb c=X2?i+Wo:i-Wo;V7 m;V5=X2?h:c;Jd=i;V2=(X2?c:h)-1 Zq!Y1,m))Xh Zc Xn=w.Vl(s,m,w.Vx(m),[]Wi{Yc})Zq Xn==w.X7 Xs p=c?Z2[c-1]:N,d=c<N?Z2[c]:N;Zv old=Zl[p][d]+Zl[Uq-1]][Uq]];Zv fresh=X2?Zl[p][t]+Zl[Uq-1]][d]:Zl[p][Uq]]+Zl[f][d]Xb g=Zc(fresh&Xk-Zc(old&Xk,r=Zc(fresh Jg-Zc(old Jg;ll money=(Yn[V2+1]-Yn[i])*(Yw[i]-Yw[V5])-(Yw[V2+1]-Yw[i])*(Yn[i]-Yn[V5]);q.put({money,g*Wf-r*Kj-money*Z0*Xw-Xn*Zw,c,g,r,Xn});Vi q.n)++sizes[X2];}}Y9<sizes[0];a++)Zb b=0;b<sizes[1];b++){Z5&x=X1[a];Z5&y=Xf[b]Xb u=x.edge,v=y.edge Zq(u==f&&v==t)||(mode==3&&u!=f&&v!=t))Zf Zv e=Zl[Wa Xb g=Zc(e&Xk-Zc(base&Xk,r=Zc(e Jg-Zc(base Jg Vn center=g*Wf-r*Kj+Jl;Za noise=jitter(scatter,seed,J7 Vn Qw-1.e-12;Z8<x.n;i++){Z5&l=x.a[i]Zq clean&&l.Wd+y.a[0].Wd<cutoff)Xh Yx<y.n;j++){Z5&z=y.a[j]Zq clean&&l.Wd+z.Wd<cutoff)Xh V7 m;V5=l.cut;V2=z.cut-1;Jd=Kf+1;m.j=Vy;Ja=g+l.Kx+z.Kx;Jc=r+l.risk+z.risk;Ke=l.Xa+z.Xa;Zc Xn=l.Xn+z.Xn;Za d=Ua,1,Z0)-Zw*Xn;if(d+Jl<=0 Qb Vb=d+Jl+noise;if(Vb>ans.Wd)ans={m,h,Xn,d,Vb},Qw-1.e-12;}}}Zd ans.mid!=0;}Yd apply(Kp,Zh Pick&ans){Z5&m=ans.m;Zc h=ans.mid;Z5 b=Z2.Yl Zq Jd<h)rotate(b+V5,b+Jd,b+h)Zq m.j>h)rotate(b+h,b+m.j,b+V2+1);s.W4(V5,V2);s.W3;w.update(s,m,ans.Xn);}Yt drive(Kp,RNG&r,Za U2,Ul Yb h=1+Ux(N-1)Zq Wq&&Ux(8)<bias)h=Y0 N-1,Yi[BADA[Ux(Wq)]]+1);Pick a;Zv seed=J8 Zq!choose(s,w,h,Z0,Zw,coins[seed&4095]/U2,heat/U2,seed,a))Yc apply(s,w,a)Zq!w.Vb)Ym Yp}};Yd refreshValues(Yv){Y9<N;++a){BESTV[a]=-1e9;Zb c:X6[a])BESTV[a]=Xj BESTV[a],sv(a,c)*Yg Us(a,c)-gammaX*bid[c]);}}Yd mirror(Kp,Zv Zr){mirrored=!mirrored;Qf(O,PIN);Qf(Wk,succ);Qf(ANC_BS,DESC_BS);reverse(topo.Yl,topo.Qi);X3 Yb l=lo[i];lo[i]=N-1-hi[i];hi[i]=N-1-l;data0[i]={Zc(O[i]),Zc(PIN[i]),X5(lo[i]),X5(hi[i])};Qf(res[i],bid[i]);xc[i]=0;Yx<i;j++){Qf(SR[i*N+j],SR[j*N+i]);Qf(merit[Uk,merit[j][i]);Qf(tax[Uk,tax[j][i]);Qf(Xe[Uk,Xe[j][i]);Qf(dead[Uk,dead[j][i]);}}Zb t=0;t<Qj;t++Yb a Z4;Uo(a,N,-1);Yf Yb Qu[t]Zq v>=0)a[v]=u;}Ye Y3.Yr[u][t]=a[u];}Y3.indexRows();Z5 flip=[&](Zo&x){reverse(x.p.Yl,x.p.Qi);x.W4(0,N-1);};Qf(V0,Uh)Zq U6.seen){Survival tmp{};tmp.seen=U6.seen;Uo(tmp.X0,N,-1)Kq Yb b=U6.X0[a]Zq b>=0)tmp.X0[b]=a,tmp.n[b]=U6.n[a];}U6=tmp;Vi Kr.periods Yb old Z4;Uo(old,N,N)Kq){old[Kr.Q4[a]]=a;Kr.place[a]=N-1-Kr.place[a];}copy_n(old,N,Kr.Q4)Kq){Kr.known[a][N/64]&=~(W9(N%64))Vo b=0;b<a;b++){Z5&x=Kr.known[a][b/64];Z5&y=Kr.known[b][a/64]Zq((x>>(b%64))^(y>>(a%64)))&1)x^=W9(b%64),y^=W9(a%64);}}}flip(s);flip(Wl);w.Wt s)Qd)w.Y6[Wz=w.Y6[k]+w.D[k];Z8<Ha;i++)reverse(net.p[i],net.p[i]+N)Xb lower Z4,upper Z4;Yf Yb a=J6,b=Qg Vo v:Wk[u])a=Xj a,Vy+1);Vk[u])b=Y0 b,Vy-1);lower[u]=a;upper[u]=b;}Vh local=.47,dis=.65,Xa=.72;Ye V6(Xe[Wa>-100. Yb i=Kf,j=Vy;Z5 penalty=Xv a,Zc k,Zc d Yb Qn=k-(d<k)Vn charge=Za((Yn[k]-Yn[d])*PIN[a]-(Yw[k]-Yw[d])*O[a])*Xw;Zc Jj=Xj 0,Xj lower[a]-Qn,Qn-upper[a]))
;Zd Xa*Ud charge,-.4*scal,2.*scal)+dis*scal*Y0 1.,.24*Jj);}Vn fee=Y0 penalty(u,j,i),penalty(v,i+1,j));Xe[Wa=sv(J7*Yg-.002*rv(J7-.075*tax[Wa-local*(fee+scal*.55*abs(i-j)/N);}Jh;Js;}Ze V1 archEvery=32,archLen=5;Ze constexpr Za archStart=.29,archHeat=1.3;J3 arch(Kp,RNG&r,Za U2,Ul Q9=Ux(N)Zq Wq&&Ux(3)==0)u=BADA[Ux(Wq)]Xb v=tableQ[u][Ux(32)]Vp;if(Ux(3)==0&&nr[u]){v=u;u=invQ[v][Ux(Y0 nr[v],5))]Wm b=Kf+1,c=Vy Zq b+2>c)Yc Zc l=Y0 b,1+Ux(archLen)),q=Y0 N-c,1+Ux(archLen))Zq Ux(2))l=Uh[u]Zq Ux(2))q=V0[v]Xb a=b-l,d=c+q;if(a<0||d>N)Yc Zc lo0=Xj{b+1,J6-4,V3-5}),hi0=Y0{c-1,Qg+6,Vv+5})Zq hi0<lo0)Yc ll L=Um,R=Yn[d]-Yn[c],P=Ut,Q=Yw[d]-Yw[c]Xb V4[d-1],i=a?Z2[a-1]:N,j=d==N?N:Z2[d],f=Z2[b],t=Z2[c-1];Zv add=Zl[i][f]+Zl[t][j]+Zl[Wa;Zv sub=Zl[i][x]+Zl[u][f]+Zl[t][v]+Zl[y][j]Vn temp=archHeat/U2;Za Z3=0;Pivot::Pick ans;Zb h=lo0;h<=hi0;h++Yb k=Z2[h-1],z=Z2[h];Zv A=add+Zl[k][x]+Zl[y][z],B0=sub+Zl[k][z];V7 m;V5=a;Jd=b;m.j=c;V2=d-1;Ja=Zc(A&Xk-Zc(B0&Xk;Jc=Zc(A Jg-Zc(B0 Jg;Ke=(Yn[h]-Yn[b])*P-(Yw[h]-Yw[b])*L+(Yw[c]-Yw[h])*R-(Yn[c]-Yn[h])*Q;Za Kw=coins[J8&4095]*temp;Za raw=Ja*Yg*Ji-Jc*2.e-6-Ke*Z0*Xw+Kw;if(raw+Zw*w.Vx(m)<=Z3)Zf V7 p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;Z5 no=[]Wi{Yc}Xb X1=w.Vl(s,p,w.Vx(p),no)Zq X1==w.X7 Xs Xf=w.Vl(s,p2,w.Vx(p2),no)Zq Xf==w.X7 Qb Xn=Ua,1,Z0)+Kw-Zw*(X1+Xf)Zq Xn<=Z3||!Y1,p)||!Y1,p2))Zf Z3=Xn;ans={m,h,X1+Xf,Xn,Xn};Vi!ans.mid)Yc Pivot::apply(s,w,ans)Zq!w.Vb)Ym Yp}Yq Drift{Jy lag[32]Z4;Zc at=0;Za ema=-1;Za observe(Yv,Zc n,Za goal,Zc Ki,Za target,Za Q0 Yb different=0,index=at++%n;X3 Q9=Uq],v=Ue(i+1);different+=lag[index][u]!=v;lag[index][u]=v;Vi at<=n)Zd 1.;Za ratio=(different+.05*N)/(Ki+.05*N)Vn ref=(N*(1.-exp(-target*8192*n*.46/N))+.05*N)/(goal+.05*N)Vn rel=Ud ratio/ref,.35,2.5)Zq ema<0)ema=rel;ema+=.17*(rel-ema);Zd pow(ema,Q0);}}drift;Yd anneal(Zk,X8,Za Zz,Za heat=Ug,Za mu0=0.0 Y7 heat>.5&&N>=50)Kv(Ql+s.G));Vh curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;V8 mode=1,Yz=4,bias=6;Vh factor=2.09,initprice=0.71,pEnd=0.747;scan=2;term=.6;Za qq=1./QG_EST;Jk=29000/(qq*100+.002);W2){xc[i]=0;Yx<N;++j)merit[Uk=Zc(Jk*(qq*sv(i,j)-.002*rv(i,j)));}Jk*=Xw;Vh live=0.874,kept=1.4,rho=.27,Kt=.05;Za ema=-1;Zc hist Z4;X3)hist[Uq]]=Ue(i+1);V8 chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Za&d:shock Wv u=(Zs(1048576)+.5)/1048576.;d=-log(-log(u));}weightR=.9;limitR=.5;pruneR=.7;scal=Un;layers=7;recovery=2.18;nextK=30;stepK=5;origin=.34;Vh grantW=0.76,gateW=1,radiusW=1.5;V8 freq=8;caution=.6;timeoutR=17;Vh lose=2.52;invK=stepK;if(invK&&N>=50)Ur Vn Xo=0;Vh ramp=lose*1.875,pivot=.018;V8 liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Z8<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP=5;conf=1.5;Q1=.06;rent=.05;Zh Yt adapt=N>=20,Xp=heat>0.5;if(Xp){Qj=Y3.slot=0;Uo(V0,N,1);Uo(Uh,N,1);}Za Vf=0.001+38.0*Y0 0.01,Yg)Vn T0=adapt?Vf*(Xp?0.38:0.135):heat*estimateT0(s,Va,1)Vn Tend=adapt?Vf*0.055:T0*1e-4;Za U2=Ug/T0,adj=0.0;long X0=0;Za Xx=Zu,invDur=Ug/Xj 1e-9,Zz-Xx);Ym long Uv=0,Vc=0;Zn Qq;Zo peak;Za Kz=-Z9;Zc arcs=0 Zj Zh Z5&Qo:succ)arcs+=Zc(Qo Yk);Zh Zv Zr=N<50?0u:(4*arcs<N?6:13);V8 fq=15-mode;if(Zr)initQ(Zr);Yt soft=Xp&&Zr&&s.Xa<=B;if(soft){Uo(Qq.U4,N,4);Qq.Wt s);Qq.U3=K6 Ye if(J6||Qg!=N-1)Qq.U3=Zp}Za control=Ug;Zc Wg=0;Vh extra=(Xp&&Zr)?initialExtraPrice(s):0.0;Za Zw=0.0,Z0=Ug;Z5 closeWindows=[&](){soft=Zp if(!Qq.Vb)Zd;Z5 p=Qy(Z2)Zq X4(p)&&Uu<=B)s.Wt p);Y5 s=Wl;Qq.Vb=0;Ym}Vn nextMerge=.625;Za reflect=.45;constexpr Za sens=.92
,goalTune=1.1,startLag=.28;V1 tau=15;Ze Pivot dual;RNG pivotRng(Va.s^0xabb195c18ULL)Zj;;Vc++Y7(Vc&255)==0 Wv t=Zu;tick=1+timeoutR+Zc(Vc>>10)Zq t>Zz)Xh Za Uc=(t-Xx)*invDur;Xo=Uc;if(soft&&Uc>=reflect&&Uc<.956&&!(Vc&16383)){reflect+=.25;mirror(s,Qq,Zr);Kz=-1e20;Z5 invert=[](Z5 Qo Yb Q4 Z4;Uo(Q4,N,-1);X3)if(Qo[i]>=0)Q4[Qo[i]]=i;copy_n(Q4,N,Qo);};invert(hist);Yj<Y0 tau,drift.at);k++)invert(drift.lag[k]);Vi soft&&Uc>=archStart&&!(Vc&(archEvery-1)))Yx<Xj 1,256/archEvery);j++)Uv+=arch(s,Qq,Va,U2,Z0,Zw)Zq soft&&dual.mode&&Uc>=dual.Xx&&Uc<.982&&!(Vc&(dual.every-1))&&dual.drive(s,Qq,pivotRng,U2,Z0,Zw))++Uv;if(Xp&&Zr&&Uc>=.08+U6.seen*.15)U6.update(s)Zq Xp&&Zr&&!(Vc&16383))Kr.observe(s,Uc)Zq Xp&&Zr Y7!Ha&&Uc>=net.Yr){Kv(Yg);Jh;}net.save(s,Uc);Vi Xp&&Zr&&Uc>=nextMerge&&Uc<.975&&!Uz){nextMerge+=.085;Zo b=Wl;Za f=U1;net.solve(b,Zz,Xj 0,Ha-960))Zq U1>f+Wb&&U1-s.F()+Zw*Qq.Vb>(Z0-1)*(Wl.Xa-s.Xa)*Xw){s=Wl;if(soft){Qq.Vb=0;Qq.Wt s);}}Vi N>=20&&(Vc&16383)==0 Y7!Vc||(Vc&Ve==0)Js;Vi Zr Y7(Vc&8191)==0)updateCoalitions(s,Va)Zq Xp&&(Vc&4095)==0 Wv f=s.F()Zq f>Kz){peak=s;Kz=f;Vi(Vc&Ve==0){Y3.save(peak);Kz=-Z9;}Vi(Vc&511)==0 Q9=Jb Vc>>8)%N);rerank(s,u);rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,Zr);fillQ((u+1)%N,Zr);Vi Xp)Z0=Ug+initprice*extra*Xj 0.0,Ug-Uc/pEnd);Vj mu0>0.0)Z0=Ug+mu0*Xj 0.0,Ug-1.2*Uc);Vi soft Wv u=Uc/stopsoft;if(u>=Ug)closeWindows();Y5{if(Vc&&!Qq.Vb)++Wg;if(Vc&&(Vc&8191)==0){control=Ud control*exp(.10*(CH*.18-Wg/32.0)),.04,4.0);Wg=0 Zq!Qq.U3&&(Vc Vp)==0)Qq.adjust(s);}Zw=Vf*.075*.25*control*pow(2.0/.075,u*u);}Vi adapt&&Vc&&(Vc&8191)==0 Wv rate=(Uv-X0)/8192.0;Za decay=Zr&&Xp?fade:0.01;Za target=factor*(Zr?1.2:Ug)*(Xp?0.019:0.003)*pow(decay,Uc*(1+curve*(1-Uc))*cooldown)Xb changes=0;X3 Yb&h=hist[Uq]],v=Ue(i+1);changes+=h!=v;h=v;}Za goal=N*(1-exp(-kept*target*8192/N))Vn ratio=changes/(goal+.02)Zq Xp&&Zr){ratio*=Kr.response;if(Uc>=startLag)ratio*=goalTune*drift.observe(s,tau,goal,changes,target,sens);Vi ema<0)ema=ratio;ema+=(ratio-ema)*rho;Za step=Ud-Kt*log(.025+live*ema+(1-live)*rate/(target+1e-6)),-.06,.06);adj=Ud adj+step,-1.8,Ug);X0=Uv;}U2=Ug/(T0*pow(Tend/T0,Uc)*exp(adj));}extension=recovery/U2;V7 m;Za We=-1;if(Zr&&Vc%GRate==0 Y7!heatBath(Jr,U2,Z0,soft?Zw:0,We))Zf}Vj Zr&&(Va.s>>60)<(Zv)mode Y7!((Va.s&7)?braid(Jr,Yz,bias):four(Jr,Yz,bias)))Zf}Vj Zr&&Jb Va.s>>60))<mode+fq Y7 Wi(Va.s>>48&15)<chance Y7!fan(Jr,U2,Z0,Zw*Y0 10,Qq.Vb),We))Zf}Vj!quick(Jr))Zf}Vj!propose(Jr,Zr)Qb d=Ua,1,Z0)Zq soft Yb old=Qq.Vx(m)Vn Jl=We>=0?We:coins[X9&4095]/U2;Z5 rescue=[&](Za bump Y7 Xu||Xo<pivot)Zd;Za grant=Jl*(lose+Xo*Xo*ramp)Zq Xo>=origin+.01&&d+grant<=bump&&Jb Va.s>>34)&15)<freq Y7 d+grant+radiusW*scal<=bump)Zd;Z5 loss=[&]Y2{if(a<0||b>=N)Zd 0.;Zc V4[b];Zi e=Zl[x][y];Zd res[x]+bid[y]-(e&Xk*Ji*Yg+(e Jg*Kj;}Vn opt=Xj{loss(V5-1,Jd),loss(V2,V5),loss(Jd-1,V2+1)});grant=gateW*grant+grantW*opt;Vi d+grant>bump&&Y1,m)){W5=Xo>=origin?layers:0;if(chainStep(s,Qq,m,d+Jl,Z0,Zw,W5)){++Uv Zq!Qq.Vb)Ym}}}Zq d+Jl+Zw*old<=0){rescue(0);Zf}Z5 U5=Xv x){Zd d+Jl<=Zw*x;}Xb Xn=Qq.Vl(s,m,old,U5)Zq Xn==Zn::X7||U5(Xn)Y7!Xu&&Xo>=pivot Yb z0=Z2[V5],z1=Z2[Jd]Xb pay=Qq.U3?0:Qq.Xe[V5]*Qq.Xc(z0,V5+V2+1-Jd)+Qq.Xe[Jd]*Qq.Xc(z1,V5);rescue(Zw*(pay-old));}Zf Vi!(Xu==2?fourPrec(W0:Xu?Ku(W0:Y1,m))Y7!Xu&&Zc(Va.s>>50&15)<liftR&&lift(s,m,Qq,Jl,Z0,Zw,Va)){Uv++Zq!Qq.Vb)Ym}Zf Vi!Xu)turn(s,Qq,m,Xn);Y5{Vq;Qq.update(s,m,Xn);}}Y5{if(d<0&&d+(We>=0?We:coins[X9&4095]/U2)<=0)Zf if(!Q2(W0)Zf Vq;}Uv++Zq!Qq.Vb&&(d>0||soft
||Z0!=Ug)&&s.Xa<=B)Ym}closeWindows();Ym Wq=0;}Ze uint16_t Jz Z4 Z4;Vg Vm=0;Yd buildNetEdges(Y7!Ha){Vm=0;Zd;}W2)memset(Jz[i],0,sizeof(uint16_t)*N)Vo r=0;r<Ha;++r){Zh X5*Qo=net.p[r];Yj+1<N;++k)Jz[Qo[k]][Qo[Wz]++;}Vm=Ha;}Z6 Za J0 Y2{if(a<0||b<0||a>=N||b>=N||!Vm)Zd 0.0;Zd Y0 Ug,Za(Jz[a][b])/Vm);}Yq Band{using U64=Zt;Yq Kd{U64 a,b;Kd operator&(Kd x)J5{a&x.a,b&x.b};}Kd operator|(Kd x)J5{a|x.a,b|x.b};}Ys mark(Zc k){(k<64?a:b)|=W9(k&63);}Ys del(Zc k){(k<64?a:b)&=~(W9(k&63))Wm Ws()J5 a?Xl(a):64+Xl(b)Wm pop(Y7 a Yb i=Xl(a);a&=a-1;Zd i Wm i=Xl(b)+64;b&=b-1;Zd i;}Yt has(Zc k)J5((k<64?a:b)>>(k&63))&1 Wm Yu()J5 __builtin_popcountll(a)+__builtin_popcountll(b);}operator Yt()J5 a||b;}};Ze Kd Y6(Zc i){Zd{i<64?(W9 i)-1:K7,i<=64?0ULL:(W9(i-64))-1};}Ze V1 M=128,H=1<<16,W=1024,K=24;Yq Job{Zc at,to,early,late,Q3,X0,Wo,Zz;ll o,p;Kd Wk,pref;};Yq Line{Kd rem,due;Zc tm,X0;Zv hash;Za Xm;};Yq Ed{Za raw,f;Zv code;Zc src;Jy J1;};Yq Back{Jy father,J1;}Xb Yz=244,degree=15,Jm=112,cap=6;Za W6=1.;Za fee=0.188,noise=.044,alpha0=.24,disp=.12;Zc cutbin[W*(K+8)]Vn margin=.11,bins=126;Za noise0[4096]Vn wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Z4={}Xb tries=5,land=2;Za breadth=1.04,capRange=.6,wide=1.4;pair<Zc,Zc>select(Yv,X8 Yb n=Y0{N,126,Jm/2+Zs(Jm)})Zq Qc>=chance Yb Xx=Zs(N-n+1)Zq Zs(5)==0)Xx=Zs(2)?0:N-n;Uo(brk,N,1);Zd{Xx,Xx+n}Wm Yu=Y0 land,(n+10)/11)Vn K0=Un,cash Z4,Kc Z4;Zc Kk Z4,center[2]Xb X1=N,Xf=0;Zb i=1;i<N;i++Yb a=Uq-1],b=Uq]Vn ev=sv(Qk*Yg-.002*rv(Qk;cash[i]=(ev-grip*(res[a]+bid[b]))/K0+mix*(Vm?J0(Qk:U6.strength(Qk);Kk[i-1]=i;}cash[0]=.5;Za g=1.e6;Zc Ws=Zs(N),Xt=Zs(N)Vo r=0;r<tries;r++Yb i=1+Zs(N-1),a=Uq-1]Xb num=Y0 Jw[a],14)Zq!num Xs u=X6[a][Zs(num)]Xb j=Kf Zq!j||abs(j-i)<n/6||abs(j-i)>capRange*N Qb b=cash[i]+cash[j]+(res[a]+bid[u]-sv(a,u)*Yg+.002*rv(a,u))/K0;if(b<g)Ws=i,Xt=j,g=b;}center[0]=Ws;center[1]=Xt;Za fuzz=wobble*(.5+Qc)Vn w=wide*Y0 N,Xj n,Zc(n*(1+Qc))))Vo i=1;i<N;++i Yb d=N;Yx<Yu;j++)d=Y0 d,abs(i-center[j]))Vn z=(d*Yu-.42*n)/w;Za near=z;Kc[i]=near+breadth*cash[i]-fuzz*shock[X9 Vp];brk[i-1]=0;}Jx(Kk,Kk+n-1,Kk+N-1,[&]Y2{Zd Kc[a]<Kc[b];});Yj<n-1;k++Yb i=Kk[k];X1=Y0 i,X1);Xf=Xj i,Xf);brk[i-1]=1;}X1=Xj 0,X1-1);Xf=Y0 N,Xf+1)Zq X1<n/6)X1=0;if(N-Xf<n/6)Xf=N;Zd{X1,Xf}Wm K1=0,tab[H]={},loc[H],own Z4,Q6[M],Ui;Zv Wd[M]Vn Xm[M][M],share[M],Q1[M],Wf,K0;ll po[M],pp[M]Xb pi[M];Job J1[M];Ed pool[W*(K+8)];Line Xy[W],after[W];Back route[M][W];Band(){RNG gen(212733)Zj Z5&x:Wd)x=gen.Yr();}Za w Y2 Zh{Zi e=Zl[a][b];Zd(e&Xk*Wf-(e Jg*Kj;}Ys prepare(Yv,X8,Zc l,Zc r,Yt rev){K0=Un;Wf=Yg*Ji;Zc m=0;Uo(own,N,-1)Vo i=l;i<r;Yb j=i+1;Y4 j<r&&!brk[j-1])++j;Job&z=J1[m++];z.at=i;z.to=j;i=j;}Ui=m;if(rev)reverse(J1,J1+m);po[0]=pp[0]=pi[0]=0;Z8<m;i++){Z5&z=J1[i]Xb a=z.at,b=z.to;Zc low=0,Kz=N;Wj Q9=Xz;own[u]=i;low=Xj low,J6-k+a);Kz=Y0 Kz,Qg-k+a);}z.Wo=b-a;z.early=rev?r-Kz-z.Wo:low-l;z.late=rev?r-low-z.Wo:Kz-l;z.o=Um;z.p=Ut Zq rev)Qf(z.o,z.p);z.Q3=Z2[rev?b-1:a];z.X0=Z2[rev?a:b-1];po[i+1]=po[i]+z.o;pp[i+1]=pp[i]+z.p;pi[i+1]=pi[i]+z.Wo;Q6[i]=i;}sort(Q6,Q6+m,Xv i,Zc j){Zd J1[i].late<J1[j].late;});Z8<m;i++)J1[Q6[i]].Zz=i;Zc Vx=l?Z2[l-1]:N,Yr=r<N?Z2[r]:N;J1[m].X0=rev?Yr:Vx;J1[m].Q3=rev?Vx:Yr;Z5 arc=[&]Y2{Zd rev?w(b,a):w(Qk;};Y9<=m;a++Q9=J1[a].X0,b=a==m?0:a+1,v=J1[b].Q3;Za z=arc(J7;Q1[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(rev?bid[u]-res[v]:res[u]-bid[v]))+alpha0*(rev?bid[u]:res[u]));}Z8<=m;i++){Job&d=J1[i];d.pref={};d.Wk={}Zq i<m)Vt=d.at;k<d.to;k++Yb v=Xz Vo a:(rev?succ[v]:Wk[v]))if(own[a]>=
0&&own[a]!=i)d.Wk.mark(own[a]);}Za Qe[K]Xb nn=0,ind[K]Xb k=i==m?0:i+1;Yx<=m;j++Wv Vl=arc(d.X0,J1[j].Q3)-Q1[j]+share[j?j-1:m]-share[i];Xm[Uk=Vl/K0;if(Vm&&j!=m&&j!=i&&j!=k Wv ns=rev?J0(J1[j].Q3,d.X0):J0(d.X0,J1[j].Q3)Zq ns>0.01)Vl+=0.12*K0*ns;Vi j==m||j==i||j==k Qb z=Vl-disp*K0*(.014*abs(pi[k]-pi[j])+.2*Y0 4,Xj{0,J1[j].early-pi[k],pi[k]-J1[j].late})))Zq nn==degree&&Qe[nn-1]>=z Xs t=Y0 nn,degree-1);Y4 t&&Qe[t-1]<z)Qe[t]=Qe[t-1],ind[t]=ind[t-1],--t;Qe[t]=z;ind[t]=j;nn=Y0 nn+1,degree);}Yx<nn;j++)d.pref.mark(ind[j]);}}Ys scan(Zk,X8,Zc l,Zc r,Yt rev,Za stop){prepare(s,Va,l,r,rev)Xb m=Ui;Line*x=Xy,*y=after;x[0]={Y6(m),Y6(m),0,m,0,0}Xb n=1,Z3=-1,ix=0;Za Kz=1.e-12,low=-1.;Zc owner=0,id0=-1;Za ev=fee*K0*(.4+1.2*Qc),eta=noise*K0*1.7*Qc Vn inv=W6*Xw/K0;ev/=K0;eta/=K0;Z8<4096;i++)noise0[i]=eta*shock[X9 Vp];Yj<m&&n;k++Y7!(k&3)&&Zu>stop)Xh Zc num=0;K1++Xb counts[256]={}Vn floor=low-margin;Kd suffix={~Y6(k+1).a&Y6(m).a,~Y6(k+1).b&Y6(m).b};Yx<n;j++){Z5&t=x[j];Kd a=t.rem;Zc w=Q6[t.due.Ws()],expires=J1[w].late,at=t.tm;if(expires<at Xs v=t.X0;Kd heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Xb gaps=heads.Yu();Kd Kl=(heads|J1[v].pref)&a;Zc base=heads.Ws()Zq base+1<m&&a.has(base+1))Kl.mark(base+1)Zq expires==at)Kl={},Kl.mark(w);Y4 Kl Yb i=Kl.pop();Z5&z=J1[i]Zq z.early>at||z.late<at||(i!=w&&expires<at+z.Wo)||(z.Wk&a)Xs g=gaps+Zc(i&&a.has(i-1))+Zc(a.has(i+1))-1;if(g>cap)Zf ll C=0;if(i!=base){Kd b=a&Y6(i);Y4 b Q9=b.Ws()Xb e;if(u<64){U64 Qx=(~b.a)&(K7<<u)Zq Qx){e=Xl(Qx);b.a&=(K7<<e);}Y5{e=64;b.a=0;}}Y5{U64 Qx=(~b.b)&(K7<<(u-64));e=64+Xl(Qx);b.b&=(K7<<(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Za d=t.Xm+Xm[v][i]-C*inv;Kd tail=a;tail.del(i)Zq tail.a==suffix.a&&tail.b==suffix.b Wv Xa=d+Xm[i][Wz Zq Xa>Kz)Kz=Xa,Z3=k,owner=j,id0=i;}Zv h=t.hash^Wd[i]Xb b=(h+Wd[i]*13585u)>>16;Za fit=d-ev*g+noise0[X9&4095]Zq fit<floor&&n>Yz/2&&h!=0 Xs e;if(tab[b]==K1&&pool[loc[b]].code==h&&pool[loc[b]].J1==i){e=loc[b]Zq d<=pool[e].raw)Zf counts[cutbin[e]]--;}Y5 tab[b]=K1,loc[b]=e=num++Xb bin=84+Zc(Ud(fit-low)*bins,-84.,171.));counts[bin]++;cutbin[e]=bin;pool[e]={d,fit,h,j,(Jy)i};}}Zc cap=Yz,K2=255;Y4 K2>0&&cap>counts[K2])cap-=counts[K2--]Zq num>=Yz)low+=(K2-84)/bins;Y5 low=Xj-2.5,low-.2);n=0;Y9<num&&n<Yz;a++Yb b=cutbin[a]Zq b<K2||(b==K2&&--cap<0)Xs j=n++;Z5&c=pool[a]Xb i=c.J1;Z5&z=J1[i];Z5&t=y[j];t=x[c.src];route[k][j]={(Jy)c.src,(Jy)i};t.Xm=c.raw;t.rem.del(i);t.due.del(z.Zz);t.tm+=z.Wo;t.X0=i;t.hash=c.code;}Qf(x,y);Vi Z3>=0 Yb ids[M];ids[Z3]=id0;ix=owner;Vt=Z3-1;k>=0;k--){Z5 z=route[k][ix];ids[k]=z.J1;ix=z.father;}Z5 p=Z2;Zc a=rev?r-pi[Z3+1]:l;Yj<=Z3;k++){Z5&z=J1[ids[rev?Z3-k:k]]Vo j=z.at;j<z.to;j++)p[a++]=Z2[j];Vi!X4(p))Zd;if(Uu>B)W6=Y0 32.,W6*1.35);Y5{W6=Xj 1.,W6*.91)Zq scoreF(p)>s.F()+1.e-12)s.Wt p),Ym}}}Ys apply(Zk,X8,Za stop){Y4 Zu<stop){Z5[l,r]=select(s,Va)Xb a=r-l;scan(s,Va,l,l+a,Zs(2),stop);}}};Yd polish(Zk,Za Zz){Z7>firstSucc(N),lastPred(N);Yt K3=K6 Y4 K3&&Zu<Zz){K3=Zp Y9<N&&Zu<Zz;a++)Zb Wo=1;Wo<=4;Wo++)Zb dir=0;dir<2;dir++)Zb d=1;d<N;d++){V7 m;Xu=0;if(dir==0){V5=a;Jd=a+Wo;V2=Jd+d-1;}Y5{Jd=a;V2=a+Wo-1;V5=a-d;Vi V5<0||V2>=N||Jd>V2)Xh Wn Zq Ua,1)>Wb&&Q2(W0){Vq;K3=K6}Vi Zu>=Zz)Xh W2 Yb fs=N,lp=-1;Vk[Uq]])fs=Y0 fs,Vy)Vo u:Wk[Uq]])lp=Xj lp,Kf);firstSucc[i]=fs;lastPred[i]=lp;}Y9+2<N&&Zu<Zz;++a Yb x=Z2[a],cMax=Y0{N-1,hi[x],firstSucc[a]-1})Vo c=a+2;c<=cMax;++c Yb y=Z2[c]Zq lo[y]>a||lastPred[c]>=a)Zf V7 m{};Xu=1;V5=a;Jd=-1;V2=c;deltaSwap(W0 Zq Ua,1)>Wb&&feasibleSwap(W0){Vq;K3=K6 Xh}
}}}Ym}Yd Qh(Zo&W7,Qs&Wc){Zo W8;W8.Wt Wc);Yt improves=W7.Xa>B?W8.Xa<W7.Xa:W8.Xa<=B&&W8.F()>W7.F()+Wb;if(improves&&X4(Wc)){W7=std::move(W8);Yy(W7);}}Yd mergeChains(Zk,X8,Zc X1,Zc Xf,Za K4){Yq Chain{Z7>jobs,required;Zg<ll>U7{0};}Uj[2];Z7>color(N,-1),Qe(N,0)Xb X2=0;V8 run=1+Zs(6)Vo k=X1;k<Xf;Yb stop=Y0 Xf,k+1+Zs(run))Zj;k<stop;++k Yb v=Xz;Chain&c=Uj[X2];color[v]=X2;c Qa.Ko;Qe[v]=Zc(c Qa Yk);c.U7.Zm c.U7.K8+Je);}X2^=1;Vi Uj[1]Qa.Xq)Zd;Zb d=0;d<2;++d)Zb v:Uj[d]Qa Yb need=0;Vr)if(color[u]==1-d)need=Xj need,Qe[u]);Uj[d].required.Zm need);}V8 n0=Uj[0]Qa Yk,n1=Uj[1]Qa Yk,stride=2*(n1+1);Vh Xi=-1e100;Zg<Za>dp((n0+1)*stride,Xi);Zg<Zv char>Qr(dp Yk,0);V8 Vx=Ue(X1-1),after=Ue(Xf);Vh gainWeight=Ql+s.G);Z5 arc=Xv u,W1 gainWeight*sv(J7 Us(J7;};dp[0]=dp[1]=0;Z8<=n0;++i)Yx<=n1;++j Yb U8=i*stride+2*j,k=X1+i+j;if(dp[U8]==Xi&&dp[U8+1]==Xi Xs prev0=i?Uj[0]Qa[i-1]:Vx,prev1=j?Uj[1]Qa[j-1]:Vx;ll ctx=L0+Yn[X1]+Uj[0].U7[i]+Uj[1].U7[j]Vo d=0;d<2;++d Yb h=d?j:i,other=d?i:j;Zh Chain&c=Uj[d]Zq h==Zc(c Qa Yk)||c.required[h]>other Xs v=c Qa[h]Zq k<V3||k>Vv Qb f0=dp[U8]+arc(prev0,v),f1=dp[U8+1]+arc(prev1,v)Xb dest=d?U8+3:U8+stride;dp[dest]=Xj f0,f1)-K4*Za(ctx*V9)/B;Qr[dest]=f1>f0;}}Zc i=n0,j=n1,off=i*stride+2*j;Zc d=dp[off+1]+arc(Uj[1]Qa.K8,after)>dp[off]+arc(Uj[0]Qa.K8,after);Z7>p=Z2;Vt=Xf-1;k>=X1;--k Yb Q4=Qr[i*stride+2*j+d];p[k]=d?Uj[1]Qa[--j]:Uj[0]Qa[--i];d=Q4;}Qh(s,p);}Yd K5(Zk,X8,Zc Yz,Zc maxRun,Za K4,Za Zz){Yq Unit{Zc begin,end,earliest,latest;ll U7,Z0;};Zg<Unit>Ui;Z7>owner(N);Y9<N;Yb b=Y0 N,a+1+Zs(maxRun));Unit u{a,b,0,N,Um,Ut}Vo h=a;h<b;++h Yb v=Z2[h];owner[v]=Ui Yk;u.earliest=Xj u.earliest,V3-(h-a));u.latest=Y0 u.latest,Vv-(h-a));}Ui.Zm u);a=b;}V8 n=Ui Yk;Yz=Y0 Yz,n);V8 masks=1<<(Yz-1),Jm=2*Yz,Wr=masks*Jm;Vh Xi=-1e100;Z7>needed(n*Yz,0)Vo Xy=0;Xy<n;++Xy)Zb t=0;t<Yz&&Xy+t<n;++t){Zh Unit&u=Ui[Xy+t]Vo h=u.begin;h<u.end;++h)Zb p:Wk[Z2[h]]Yb idx=owner[p]Zq idx>=Xy&&idx!=Xy+t)needed[Xy*Yz+t]|=1<<(idx-Xy);}}Vh Wf=Ql+s.G);Zg<Za>link(n*(4*Yz+1));Y9<n;++a)Zb b=Xj 0,a-2*Yz);b<Y0 n,a+2*Yz+1);++b Yb x=Z2[Ui[a].end-1],y=Z2[Ui[b].begin];link[a*(4*Yz+1)+2*Yz+b-a]=Wf*sv(x,y)Us(x,y);}Zg<Za>dp(Wr,Xi),Yr(Wr);Zg<Zv Jy>back((n+1)*Wr);Z7>Yu(masks),advance(1<<Yz)Vo m=1;m<masks;++m)Yu[m]=Yu[m>>1]+(m&1)Vo m=1;m<(1<<Yz);++m)advance[m]=(m&1)?1+advance[m>>1]:0;dp[Yz-1]=0;Zb Q7=0;Q7<n;++Q7 Y7(Q7&7)==0&&Zu>=Zz)Zd;fill(Yr.Yl,Yr.Qi,Xi)Vo m=0;m<masks;++m Yb Xy=Q7-Yu[m]Zq Xy<0||Xy>=n Xs Q8=m<<1;if(n-Xy<Yz&&(Q8>>(n-Xy))Xs Qn=Ui[Xy].begin;ll ctx=L0+Yn[Qn]Vo Qx=Q8;Qx;Qx&=Qx-1){Zh Z5&u=Ui[Xy+Up(Qx)];Qn+=u.end-u.begin;ctx+=u.U7 Wm Jn=((1<<Y0 Yz,n-Xy))-1)&~Q8 Zj;Jn;Jn&=Jn-1 Yb t=Up(Jn),b=Xy+t Zq(needed[Xy*Yz+t]&~Q8)||Qn<Ui[b].earliest||Qn>Ui[b].latest Xs combined=Q8|(1<<t),Q5=advance[combined],dest=(combined>>(Q5+1))*Jm+Yz+t-Q5;Za Z3=Xi;Zc Q1=0;Zb z=0;z<Jm;++z Wv Kc=dp[m*Jm+z]Zq Kc==Xi Xs a=Xy+z-Yz;if(a>=0)Kc+=link[a*(4*Yz+1)+2*Yz+b-a]Zq Kc>Z3){Z3=Kc;Q1=m*Jm+z;}Vi Z3==Xi)Zf Z3-=K4*Za(ctx*Ui[b].Z0)/B;if(Z3>Yr[dest]){Yr[dest]=Z3;back[(Q7+1)*Wr+dest]=Q1;}}}dp.Qf(Yr)Wm z=max_element(dp.Yl,dp.Yl+Jm)-dp.Yl Zq dp[z]==Xi)Zd;Z7>p(N)Xb end=N;Zb Q7=n;Q7>0;--Q7 Yb Xy=Q7-Yu[z/Jm],idx=Xy+z%Jm-Yz;Zh Z5&u=Ui[idx];end-=u.end-u.begin;copy(Z2.Yl+u.begin,Z2.Yl+u.end,p.Yl+end);z=back[Q7*Wr+z];}Qh(s,p);}Yd exactBudget(Zk Y7 N>18||s.Xa<=B)Zd;V8 size=1<<N;Zg<ll>ctx(size,L0),Z3(size,B+1);Zg<Zv char>Qr(size);Z7>need(N,0);Ww)Zb p:Wk[v])need[v]|=1<<p;Z3[0]=0;Zb Vs=0;Vs<size;++Vs Y7 Vs)ctx[Vs]=ctx[Vs&(Vs-1)]+O[Up(Vs)]Zq Z3[Vs]>B Xs Qn
=__builtin_popcount(Vs)Vo X1=(size-1)^Vs;X1;X1&=X1-1 Yb v=Up(X1)Zq(need[v]&~Vs)||Qn<V3||Qn>Vv)Zf ll Xa=Z3[Vs]+ctx[Vs]*V9+Je*POUT[v]Xb dest=Vs|(1<<v)Zq Xa<Z3[dest]){Z3[dest]=Xa;Qr[dest]=v;}}Vi Z3.K8<=B){Z7>p(N)Xb Vs=size-1;Vt=N-1;k>=0;--k){p[k]=Qr[Vs];Vs^=1<<p[k];}s.Wt p);Ym}}J3 smallSearch(Zk,Za Zz){Z7>Wc(N),need(N);Ww)Vr)need[v]|=1<<u;Zv visits=0;Yt stopped=Zp Z5 dfs=[&](Z5&&self,Zc k,Zc Vs,ll ctx,ll Xa,Za g,Za e)->Ys{if((++visits&4095)==0&&Zu>=Zz)stopped=K6 if(stopped||Xa>B)Zd;if(k==N Wv f=logq(g)-Za(Xa)/B-0.002*e;if(f>U1){s.Wt Wc);Ym}Zd;}Ww)if(!(Vs&(1<<v))&&Vv<k)Zd;Ww Y7(Vs&(1<<v))||(need[v]&~Vs)||V3>k Xs X0=k?Wc[k-1]:-1;Wc[k]=v;self(self,k+1,Vs|(1<<v),ctx+Je,Xa+V9*ctx+POUT[v]*Je,g+sv(X0,v),e+rv(X0,v));}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;}Yd exactWindowDP(Zk,Za Zz Y7 Zu>=Zz)Zd;Zg<Z7>>C(N+1);Zg<ll>forcedO(N+1,L0)Xb maxC=0;Yj<=N;++k){Ww Y7 Vv<k)forcedO[k]+=Je;Vj V3<k&&Vv>=k)C[k].Ko;}maxC=Xj maxC,Wi C[k]Yk)Zq maxC>20)Zd;}Zg<Z7>>bitOf(N+1,Z7>(N,-1));Yj<=N;++k)Zb b=0;b<Wi C[k]Yk;++b)bitOf[k][C[k][b]]=b;Z5 solveLinear=[&](Za Wf,Za Z0)->Z7>{Yq St{Zi Vs;X5 X0;Za Kc;Zc Qr;};Zg<Zg<pair<X5,X5>>>Ky(N+1);Zg<Zg<St>>lay(2);lay[0].Zm{0u,-1,0.0,-1});V1 HSIZE=1<<20,MAX_ST=24000;Zg<Zt>hkey(HSIZE,K7);Z7>hval(HSIZE,-1),touched;touched.reserve(16384);Yj<N;++k Y7(k&7)==0&&Zu>=Zz)Zd{}Xb mustBitMask=0,Jo=-1;Z7>elig;Ww)if(V3<=k&&Vv>=k){elig.Ko Zq Vv==k Y7 bitOf[k][v]>=0)mustBitMask|=1<<bitOf[k][v];Y5 Jo=v;}}Zc szK=Wi C[k]Yk,nextBit[22]Vo b=0;b<szK;++b)nextBit[b]=bitOf[Wz[C[k][b]];Yq EI{Zc v,ob,nb;Zi preq;};Zg<EI>einf;Zb v:elig){Yt blk=Zp Zi preq=0;Vr Y7 Qg<k Xs bu=bitOf[k][u]Zq bu>=0)preq|=1u<<bu;Y5{blk=K6 Xh}Vi!blk)einf.Zm{v,bitOf[k][v],bitOf[Wz[v],preq});}Z5&curL=lay[k&1];Z5&Jp=lay[!(k&1)];Jp.clear()Vo Qn:touched){hkey[Qn]=K7;hval[Qn]=-1;}touched.clear()Vo si=0;si<Wi curL Yk;++si){Zh St&st=curL[si];Zi missM=Kn mustBitMask&~st.Vs;Zc nMiss=__builtin_popcount(missM)+(Jo>=0?1:0)Zq nMiss>1)Zf ll ctx=forcedO[k];Zi mm=st.Vs,proj=0;Y4 mm Yb b=Up(mm);mm&=mm-1;ctx+=O[C[k][b]]Xb nb=nextBit[b]Zq nb>=0)proj|=1u<<nb;}for(Zh Z5&ei:einf Yb v=ei.v;if(ei.ob>=0&&((st.Vs>>ei.ob)&1u))Zf if(nMiss==1 Y7 Jo>=0 Y7 v!=Jo)Zf}Vj ei.ob<0||!((missM>>ei.ob)&1u))Zf Vi(ei.preq&~st.Vs)!=0)Zf Zi nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Vn lk=st.X0>=0?(Wf*sv(st.X0,v)Us(st.X0,v)):0.0;Za nv=st.Kc+lk-Z0*Za(ctx*V9+Je*POUT[v])*Xw;Zt Wd=((Zt)nm<<10)|(Zt)(v+1)Xb h=Jb Wd*0x9e3779b97f4a7c15ULL)>>(64-20));Y4 hkey[h]!=K7&&hkey[h]!=Wd)h=(h+1)&(HSIZE-1)Zq hkey[h]==K7){hkey[h]=Wd;hval[h]=Wi Jp Yk;touched.Zm h);Jp.Zm{nm,(X5)v,nv,si});}Y5{Zc ix=hval[h]Zq nv>Jp[ix].Kc){Jp[ix].Kc=nv;Jp[ix].Qr=si;}}}Vi Jp.Xq)Zd{}Zq Jp Yk>MAX_ST){Jx(Jp.Yl,Jp.Yl+MAX_ST,Jp.Qi,[](Zh St&a,Zh St&b){Zd a.Kc>b.Kc;});Jp.U0(MAX_ST);}Ky[Wz.reserve(Jp Yk)Zj Z5&v:Jp)Ky[Wz.emplace_back(v.X0,v.Qr);}Z5&fin=lay[N&1]Zq fin.Xq)Zd{}Xb bi=0;Zb i=1;i<Wi fin Yk;++i)if(fin[i].Kc>fin[bi].Kc)bi=i;Z7>ord(N)Xb ci=bi;Vt=N;k>=1;--k){ord[k-1]=Ky[k][ci].Ws;ci=Ky[k][ci].Xt;}Zd ord;}Vn Z0=Ug;Zb it=0;it<5&&Zu<Zz;++it Wv Wf=Ql+(Uz?s.G:Wl.G));Z5 p=solveLinear(Wf,Z0)Zq p.Xq)Xh ll c=Uu Vn prevBest=U1;Qh(s,p)Zq c>B)Z0=Y0 1e6,Z0*2.5+0.5);Vj Z0>Ug)Z0=Xj Ug,0.5*(Ug+Z0));Vj it>=1&&fabs(U1-prevBest)<Wb)Xh}}Zc main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Vh TL=atof(envs("ROUTE_TL","4.75"));RNG Va(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);readAll();N=Wi Xr;L0=Xr;B=Xr;Qv.U0(N);O.U0(N);PIN.U0(N);POUT.U0(N);Qsum
=0;X3){Qv[i]=readReal();O[i]=Xr;PIN[i]=Xr;POUT[i]=Xr;Qsum+=Qv[i];anchorCost+=PIN[i]*L0+O[i]*POUT[i];}SR.assign(Zx)N*N,0)J9<Zx)N*N;i++)SR[i]=Y0 readMilli(),100000u)J9<Zx)N*N;i++)SR[i]|=Y0 readMilli(),1000u)<<17;Zc M=Wi Xr;succ.Wx,{});Wk.Wx,{})Vo e=0;e<M;e++Q9=Wi Xr-1,v=Wi Xr-1;succ[u].Ko;Wk[v].Zm u);}lo.U0(N);hi.U0(N);X3){lo[i]=Wi Xr-1;hi[i]=Wi Xr-1;}U=Qsum+100.0*(N-1);Xw=Ug/(Za)B;propagateWindows();X3)data0[i]={Zc(O[i]),Zc(PIN[i]),X5(lo[i]),X5(hi[i])}Vn maxRowS=0 Kq Wv m=0;Zb b=0;b<N;b++)m=Xj m,sv(Qk);maxRowS+=m;}QG_EST=Xj Ug,Qsum+0.7*maxRowS);toll=.15;slotPrices();Kv(Ug/QG_EST);Uw;Zg<pair<string,Z7>>>Qz;Z7>edf=Km[](Zc,W1 Vw(v);})Zq edf.Xq||!X4(edf)){Vz none(N,0);edf.clear();edfFrom(none,0,&edf);}Qz.Zm{"edf",edf})Zq N>1)Qz.Zm{"sidney",Qy(sidneyOrder(Y0 TL*0.14,Zu+0.55)))})Zq N>1)Qz.Zm{"nn",Km[](Zc X0,W1 X0<0?1e-9*Vw(v):wEdge(X0,v);})})Vn Qp=0;if(N>1&&N<=600)Qz.Zm{"cc",Qy(cycleCoverPath(Qp))})Zq N>10)jointSeeds(Qz,Va,TL*0.13);Zo Jf;Yt have=Zp Za bestSeedF=-Z9;ll U9=numeric_limits<ll>::Xj)Zj Z5&[name,p]:Qz Y7!X4(p))Zf ll c=Uu Vn f=scoreF(p);Yt better=!have||(c<=B&&(U9>B||f>bestSeedF))||(c>B&&U9>B&&c<U9)Zq better){Jf.Wt p);have=K6 bestSeedF=f;U9=c;}Vi!have Y7!X4(edf))Zd 1;Jf.Wt edf);}Yy(Jf);Yt exact=N<=10&&smallSearch(Jf,TL*0.8)Zq N>=2&&!exact){exactBudget(Jf);exactWindowDP(Jf,Y0 TL*0.25,Zu+0.45))Zq Jf.Xa>B){K5(Jf,Va,7,1,1e10,TL*0.2)Vo pass=0;pass<8&&Jf.Xa>B&&Zu<TL*0.18;++pass)mergeChains(Jf,Va,0,N,1e6)Vo restart=0;Jf.Xa>B&&Zu<TL*0.96;++restart){Zo attempt=Jf;if(restart%3==1){Zh Z5&p=Qz[Zs(Qz Yk)].Xt;if(X4(p))attempt.Wt p);}budgetPhase(attempt,Va,Y0 TL*0.96,Zu+TL*0.065))Zq attempt.Xa<Jf.Xa)Jf=std::move(attempt)Zq Jf.Xa>B)K5(Jf,Va,7,1+Zs(5),1e10,TL*0.96);}}Yy(Jf);{Zc mobility=0;W2)mobility+=hi[i]-lo[i]Vn cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;anneal(Jf,Va,TL*(N<50?.962:cutoff),.7);Jf=Uz?Jf:Wl;if(N>=50&&!Uz Wv tm=Zu Zq Ha)net.solve(Jf,Y0 TL*.945,tm+TL*0.05));buildNetEdges()Vn preBF=U1;Ze Band w;w.apply(Jf,Va,TL*.98)Zq Ha&&U1>preBF+Wb&&Zu<TL*.990){Jf=Wl;net.solve(Jf,Y0 TL*.992,Zu+TL*0.015),Xj 0,Ha-960));}}}Zo s=Uz?Jf:Wl;polish(s,TL*0.994)Zq!Uz&&Zu<TL){s=Wl;polish(s,TL);}}Qs&out=Uz?Jf.p:Wl.p;string buf Qd){buf+=to_string(out[mirrored?N-1-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;}
