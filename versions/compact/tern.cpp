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
#define Xa ;Zc
#define Xb cost
#define Xc distance
#define Xd IN[IP]>='0'&&IN[IP]<='9')
#define Xe weight
#define Xf right
#define Xg Yb a=m.a,b=m.b,c
#define Xh break;
#define Xi max(
#define Xj impossible
#define Xk 524287)
#define Xl [&](Zc
#define Xm __builtin_ctzll
#define Xn value
#define Xo diff
#define Xp fraction
#define Xq mainPass
#define Xr empty()
#define Xs readInt()
#define Xt )Zf Zc
#define Xu second
#define Xv m.type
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
#define Vo hi[v]
#define Vp ;Zb
#define Vq &65535
#define Vr applyMove(s,m)
#define Vs Zb u:pred[v]
#define Vt mask
#define Vu >>17)
#define Vv smithRatio
#define Vw before
#define Vx clamp(
#define Vy Yi[v]
#define Vz lo[v]
#define V0 Zg<char>
#define V1 coalFwd
#define V2 constexpr Zc
#define V3 m.c
#define V4 x=Z2[a],y=Z2
#define V5 m.a
#define V6 Ya v++)if
#define V7 Move
#define V8 Zb k
#define V9 Zh Zc
#define Ua PIN[v]
#define Ub deltaF(s,m
#define Uc (IN[IP++]-'0')
#define Ud frac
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
#define Uz BEST.p.Xr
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
#define Wj V8=a;k<b;k++
#define Wk pred
#define Wl BEST
#define Wm ;}Zc
#define Wn deltaBlock(s,m)
#define Wo len
#define Wp hi[u]
#define Wq depth
#define Wr BADN
#define Ws cells
#define Wt first
#define Wu init(
#define Wv >>32)
#define Ww ){Za
#define Wx Ya++v
#define Wy assign(N
#define Wz Zn::Xc
#define W0 k+1]
#define W1 s,m)
#define W2 Zc v){Zd
#define W3 Z8<N;++i
#define W4 Xb+=m.dC;s.Gi+=m.Uf)
#define W5 rebuild
#define W6 prevDepth
#define W7 costPrice
#define W8 incumbent
#define W9 candidate
#define Qa 1ULL<<
#define Qb .jobs
#define Qc )Zf Za
#define Qd Va.uni()
#define Qe ;Yj<N;k++
#define Qf rank
#define Qg swap
#define Qh high
#define Qi considerRoute
#define Qj end()
#define Qk Y3.Yu
#define Ql a,b)
#define Qm Ug/Xi Ug,Qsum
#define Qn memcpy
#define Qo pos
#define Qp row
#define Qq coverBound
#define Qr win
#define Qs parent
#define Qt Zh Z7>
#define Qu ;memmove(p
#define Qw v=Y3.Yr[u]
#define Qx cutoff=Xi 0.,ans.Wd-noise)-center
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
#define Jf lo[u]
#define Jg O[v]
#define Jh cur
#define Ji >>19)
#define Jj alternatives(s);Uw;initQ(Zr);Ur
#define Jk .001
#define Jl gap
#define Jm edgeScale
#define Jn coin
#define Jo span
#define Jp available
#define Jq mustFresh
#define Jr nxtL
#define Js Z2.data()
#define Jt s,Va,m
#define Ju refreshValues(s);refreshBad(s)
#define Jv v=0;Y4 Xd v=v*10
#define Jw x=Z2[p1],y=Z2[p2
#define Jx Yh Xg=m.j,d=V3+1
#define Jy PREFN
#define Jz nth_element
#define J0 short
#define J1 netEdgeFreq
#define J2 netStrength
#define J3 job
#define J4 Ze Z7
#define J5 Ze Yt
#define J6 Zh Yh
#define J7 Zh{Zd
#define J8 u,v)
#define J9 r.Yr()
#define Ka Zj Zy i=0;i
#define Kb ;Zh Zi M=0x1FFFFu;Jb=Jc n1&M)
#define Kc 56&15)<activeP&&na)u=active[(
#define Kd val
#define Ke Mask
#define Kf m.dC
#define Kg Yi[u]
#define Kh y==x||y==x+1)Yc
#define Ki Y2{Zd(a<0||b<0)
#define Kj changed
#define Kk .000002
#define Kl ranking
#define Km choices
#define Kn scheduleBy(
#define Ko (Zi)
#define Kp Zm v)
#define Kq Zk,Zn&w
#define Kr ;Y9<N;a++
#define Ks flow
#define Kt remCount
#define Ku lambda
#define Kv precedenceSwap
#define Kw edgePrices
#define Kx credit
#define Ky gain
#define Kz trace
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
#define Hb Xq&&Zr
#define Hc Qr.Vb
#define Hd p[k]
#define He N;++k
#define Hf crossed[u]
#define Hg bitOf[k]
#define Hh pair<Zc,Zc
#define Hi b=0;b
#define Hj temp+(b-a)
#define Hk Yb p1=V5,p2=V3
#define Hl V7 m Zq!propose(Jt)Qc d=Ub
#define Hm Za)Gi*0.001;E=(Za)Ei*0.001
#define Hn ;Jd=Jc n1 Vu+(n2 Vu+(n3 Vu
#define Ho Jd+=Jc t Vu+(z Vu)-Jc l Vu
#define Hp We>=0?We:coins[X9&4095]/U2
#define Hq >>16
#define Hr )if(
#define Hs N-1
#define Ht [i])
#define Hu Yx<N;j++
#define Hv (branch?Xu:Z4)
#define Hw seen
#define Hx Yb v
#define Hy Zc(PIN Ht,X5(lo Ht,X5(hi Ht
Yq RNG{Zt s;explicit RNG(Zt x):s(x?x:88172645463325252ULL){}Zt Yr(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Za uni(){Zd(Yr()>>11)*(Ug/9007199254740992.0)Wm Z1(Zc n){Zd Wi(((Yr()Wv*(Zt)Ko n)Wv;}};Ze Zh char*envs(Zh char*k,Zh char*d){Zh char*v=getenv(k);Zd v?v:d;}Ze V0 IN;Ze Zy IP=0;Yd readAll(){IN.U0(1<<22);Zy Wo=0 Zj;;Y7 Wo==IN Yk)IN.U0(IN Yk*2);Zy r=fread(IN.data()+Wo,1,IN Yk-Wo,stdin)Zq r==0)Xh Wo+=r;}IN.U0(Wo);IN.Zm 0);}Yd skipWs(){Y4 IN[IP]&&(Uy' '||Uy'\n'||Uy'\r'||Uy'\t'||Uy'\v'||Uy'\f'))IP++;}Ze ll Xs{skipWs();ll Jv+Uc;Zd v;}Ze Zi readMilli(){skipWs();Zi Jv+Ko Uc;v*=1000;if(Uy'.'){IP++;Zi Vf=100;Y4 Xd{v+=Vf*Ko Uc;Vf/=10;}}Zd v;}Vd readReal(){skipWs()Vn Jv+Uc Zq Uy'.'){IP++Vn f=0.1;Y4 Xd{v+=Uc*f;f*=0.1;}}Zd v;}Vg N;Ze ll L0,B;Ze Zg<Za>Qv;Ze Zg<ll>O,PIN,POUT;Ze Zg<Zi>SR;Ze Zg<Z7>>succ,Wk;J4>lo,hi;Vd Qsum,U;Z6 Zi sr Ki?0u:SR[Zx)a*N+b];}Z6 Za sv Ki?0.0:(Za)(SR[Zx)a*N+b]&0x1FFFFu)*0.001;}Z6 Za rv Ki?0.0:(Za)(SR[Zx)a*N+b]Vu*0.001;}Z6 Za logq(Za G){Zd U==0?0.0:log(Xi Qsum+G,Wb));}Vd Xw=Ug;Z6 Za dlogqFast(Za G,Za invQG,Za dG Y7 U==0)Zd 0.0;if(invQG>Ug||Qsum+G+dG<Ug)Zd logq(G+dG)-logq(G)Vn x=dG*invQG;if(x>=0.05||x<=-0.05)Zd logq(G+dG)-logq(G);Zd x*(Ug-x*(0.5-x*(Ug/3.0-x*0.25)));}Z6 Za fastAccept(Za z Ww zc=z>-20.0?z:-20.0;zc=zc<0.0?zc:0.0;int32_t Qy=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Qn(&r,&Qy,sizeof r)Vn v=z>-20.0?(Za)r:0.0;Zd z>=0.0?Ug:v;}J5 mirrored;Ze ll anchorCost;Ze ll fullCost(Qt&p){ll ctx=0,c=anchorCost;Zb a:p){c+=PIN[a]*ctx;ctx+=O[a];}Zd c;}Yd fullGEi(Qt&p,ll&Gi,ll&Ei){Gi=Ei=0;Yj+1<N;k++){Zi v=SR[Zx)Hd*N+p[W0];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Yd fullGE(Qt&p,Za&G,Za&E){ll Gi,Ei;fullGEi(p,Gi,Ei);G=(Hm;}Vd scoreF(Qt&p Ww G,E;fullGE(p,G,E);Zd logq(G)-(Za)Uu/(Za)B-0.002*E;}J5 X4(Qt&p Y7(Zc)p Yk!=N)Yc Z7>Qo(N,-1)Qe Y7 Hd<0||Hd>=N||Qo[Hd]!=-1)Yc Qo[Hd]=k;}Ye{if(Qo[u]<Jf||Qo[u]>Wp)Yc Vk[u]Hr Qo[u]>=Qo[v])Yc}Yp}Yq Data{Zc o,p;X5 e,l;};Ze Data data0 Z5;J4>topo;Vg ANC_W=0;Ze Zg<Zt>ANC_BS,DESC_BS;Wh isAnc Y2{Zd(ANC_BS[Zx)a*ANC_W+(b>>6)]>>(b&63))&1ULL;}Wh hasInter Y2{Zh Zt*da=&DESC_BS[Zx)a*ANC_W],*ab=&ANC_BS[Zx)b*ANC_W]Vp w=0;w<ANC_W;++w)if(da[w]&ab[w])Yp Yc}Wh canBeAdj Y2{Zd a!=b&&!isAnc(Ql&&Xi lo[a]+1,lo[b])<=Y0 hi[a]+1,hi[b])&&!hasInter(Ql;}Yd propagateWindows(){Z7>indeg(N,0);Ye Vk[u])indeg[v]++;topo.clear();Z7>st;Ye if(!indeg[u])st.Zm u);Y4!st.Xr Ja=st.K8;st.pop_back();topo.Zm u);Vk[u]Hr--indeg[v]==0)st.Kp Wm W=(N+63)/64;ANC_W=W;Zg<Zt>desc(Zx)N*W,0),anc(Zx)N*W,0)Vp i=Hs;i>=0;i--Ja=topo[i];Vk[u]){desc[Zx)u*W+v/64]|=Qa(v%64)Vp w=0;w<W;w++)desc[Zx)u*W+w]|=desc[Zx)v*W+w];}}X3 Hx=topo[i]Vp u:Wk[v]){anc[Zx)v*W+u/64]|=Qa(u%64)Vp w=0;w<W;w++)anc[Zx)v*W+w]|=anc[Zx)u*W+w];}}ANC_BS=anc;DESC_BS=desc;Z3 members=[&](Zh Zg<Zt>&bs,Zc u){Z7>out;Zb w=0;w<W;w++){Zt x=bs[Zx)u*W+w];Y4 x Yb b=Xm(x);out.Zm w*64+b);x&=x-1;}}Zd out;}Vp round=0;round<4;round++){Yt Kj=Zp Zb i=Hs;i>=0;i--Ja=topo[i];Z7>d=members(desc,u)Zq d.Xr)Zf Z7>hs;Zb v:d)hs.Zm Vo);sort(hs.Yl,hs.Qj)Xa Z4=Wp Zj Zy k=0;k<hs Yk;k++)Z4=Y0 Z4,hs[k]-Wi(k+1))Zq Z4<Wp){Wp=Z4;Kj=K6}}X3 Hx=topo[i];Z7>a=members(anc,v)Zq a.Xr)Zf Z7>ls;Zb u:a)ls.Zm Jf);sort(ls.rbegin(),ls.rend())Xa Z4=Vz Zj Zy k=0;k<ls Yk;k++)Z4=Xi Z4,ls[k]+Wi(k+1))Zq Z4>Vz){Vz=Z4;Kj=K6}Vi!Kj)Xh}}J5 edfFrom(Zh V0&placed,Zc Xx,Z7>*out=nullptr){Z7>indeg(N,0);Ye if(!placed[u])Vk[u])indeg[v]++;Zg<Z7>>bucket(N+1);priority_queue<Hh>,Zg<Hh>>,greater<Hh>>>ready;Z3 release=Xl v,Zc k Y7 Vz<=k)ready.push({Vo,v});Y5 bucket[Vz].Kp;};Ye if(!placed[u]&&indeg
[u]==0)release(u,Xx)Vp k=Xx;k<N;k++){Zb v:bucket[k])ready.push({Vo,v});bucket[k].clear()Zq ready.Xr)Yc Z3[h,v]=ready.top();ready.pop()Zq h<k)Yc if(out)out->Kp Vp w:succ[v]Hr--indeg[w]==0)release(w,k+1);}Yp}K9 Priority,class OnPick>J4>listSchedule(Priority priority,OnPick onPick){Z7>incoming(N),due(N),Wc;V0 placed(N);Wx){incoming[v]=Wk[v]Yk;++due[Vo];}Yj<He Yb Yu=0,cut=k Zj;cut<N;++cut){Yu+=due[cut]Zq Yu>=cut-k+1)Xh}Zc Z4=-1,X0=k?Wc.K8:-1;Za Xn=-Z9;Wx Y7 placed[v]||incoming[v]||Vz>k||Vo>cut||Vo<k Qc x=priority(X0,v)Zq x>Xn){Z4=v;Xn=x;}Vi Z4<0)Zd{};Wc.Zm Z4);placed[Z4]=1;--due[hi[Z4]];Vk[Z4])--incoming[v];onPick(Z4);}Zd Wc;}J4>Kn Zh function<Za(Zc,Zc)>&priority){Zd listSchedule(priority,[]Wi{});}J4>Qz(Qt&desired){Z7>Qf(N)Qe)Qf[desired[k]]=k;Zd Kn Xl,W2-(Za)Qf[v];});}Vd QG_EST=Ug;Z6 Za wEdge Y2{Zd sv(Ql-0.002*QG_EST*rv(Ql;}Vd Vv(W2 Jg==0?1e18:(Za)Ua/(Za)Jg;}Yq Dinic{Yq E{Zc to;Za cap;Zc rev;};Zg<Zg<E>>g;Z7>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Ys add(Zc a,Zc b,Za c){g[a].Zm{b,c,Wi g[b]Yk});g[b].Zm{a,0,Wi g[a]Yk-1});}Yt bfs(Zc s,Zc t){fill(lvl.Yl,lvl.Qj,-1);lvl[s]=0;Z7>q{s}Ka<q Yk;i++)for(Z3&e:g[q[i]]Hr e.cap>Wb&&lvl[e.to]<0){lvl[e.to]=lvl[q[i]]+1;q.Zm e.to);}Zd lvl[t]>=0;}Za dfs(Zc v,Zc t,Za f Y7 v==t)Zd f;Zb&i=it[v];i<Wi g[v]Yk;i++){E&e=g[v][i]Zq e.cap>Wb&&lvl[e.to]==lvl[v]+1 Ww d=dfs(e.to,t,Y0 f,e.cap))Zq d>Wb){e.cap-=d;g[e.to][e.rev].cap+=d;Zd d;}}}Zd 0;}Za Ks(Zc s,Zc t Ww f=0;Y4 bfs(s,t)){fill(it.Yl,it.Qj,0);Y4 Za d=dfs(s,t,1e300))f+=d;}Zd f;}V0 sourceSide(Zc s){V0 Hw(g Yk,0);Z7>q{s};Hw[s]=1 Ka<q Yk;i++)for(Z3&e:g[q[i]]Hr e.cap>Wb&&!Hw[e.to]){Hw[e.to]=1;q.Zm e.to);}Zd Hw;}};J4>smithWithin(Zh V0&inSet){Z7>X1(N,0);V6(inSet[v])Vs)if(inSet[u])X1[v]++;priority_queue<pair<Za,Zc>>pq;V6(inSet[v]&&!X1[v])pq.push({Vv(v),-v});Z7>out;Y4!pq.Xr Hx=-pq.top().Xu;pq.pop();out.Kp Vp w:succ[v]Hr inSet[w]&&--X1[w]==0)pq.push({Vv(w),-w});}Zd out;}J4>sidneyOrder(Za Zz){V0 rem(N,1)Xa Kt=N;Z7>out;Y4 Kt>0&&Zu<Zz){Z7>avail;V6(rem[v]){Yt ok=K6 Vs)if(rem[u]){ok=Zp Xh}if(ok)avail.Kp Wm zero=-1;Zb v:avail)if(Jg==0){zero=v;Xh}if(zero>=0){out.Zm zero);rem[zero]=0;Kt--;Zf}Zc bestV=avail[0]Vp v:avail)if(Vv(v)>Vv(bestV))bestV=v;V0 A(N,0);A[bestV]=1;Za Ku=Vv(bestV),Vf=1;V6(rem[v])Vf+=Ua+Ku*Jg Vp iter=0;iter<40;iter++Yb s=N,t=N+1;Dinic d(N+2)Vn Qo=0;V6(rem[v]Ww w=Ua-Ku*Jg Zq w>0){d.add(s,v,w);Qo+=w;}Vj w<0)d.add(v,t,-w)Vp u:Wk[v]Hr rem[u])d.add(v,u,1e300);}Za f=d.Ks(s,t)Zq Qo-f<=1e-9*Vf)Xh V0 X2=d.sourceSide(s),C(N,0)Vn sp=0,so=0;Zc cnt=0;V6(rem[v]&&X2[v]){C[v]=1;sp+=Ua;so+=Jg;cnt++;Vi!cnt||so<=0)Xh Za nl=sp/so;if(nl<=Ku*(1+Wb))Xh Ku=nl;A=C;}Z7>part=smithWithin(A)Vp v:part){out.Kp;rem[v]=0;Kt--;}Vi Kt>0)Zb v:smithWithin(rem))out.Kp;Zd out;}Yd jointSeeds(Zg<pair<string,Z7>>>&Q0,X8,Za Zz){Zg<ll>extra(N*N),initial(N);Yo++u)Wx){ll inversion=Xi 0LL,Jg*PIN[u]-O[u]*Ua);extra[u*N+v]=inversion;initial[v]+=inversion;}Vh prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zj Za Z0:prices Y7 Zu>Zz)Xh Z3 loss=initial;Z3 Xn=Xl X0,W2 wEdge(X0,v)/QG_EST-Z0*Za(loss[v])/B+0.04*Qd/N;};Z3 picked=Xl u){Wx)loss[v]-=extra[u*N+v];};Z3 Wc=listSchedule(Xn,picked)Zq X4(Wc))Q0.Zm{"joint",std::move(Wc)});}}J4>assignment(Zh Zg<Za>&w,Zc n,Za sign){Vh INF=Z9;Zg<Za>u(n+1,0),v(n+1,0),minv(n+1);Z7>p(n+1,0),way(n+1,0);V0 used(n+1)Vp i=1;i<=n;i++){p[0]=i;Zc j0=0;fill(minv.Yl,minv.Qj,INF);fill(used.Yl,used.Qj,0);do{used[j0]=1;Zc i0=p[j0],j1=0;Za Vl=INF;Vh*Qp=&w[Zx)(i0-1)*n]Vp j=1;j<=n;j++Hr!used[j]Ww Jh=sign
*Qp[j-1]-u[i0]-v[j]Zq Jh<minv[j]){minv[j]=Jh;way[j]=j0;Vi minv[j]<Vl){Vl=minv[j];j1=j;}}Yx<=n;j++Hr used[j]){u[p[j]]+=Vl;v[j]-=Vl;}Y5 minv[j]-=Vl;j0=j1;}Y4 p[j0]!=0);do{Zc j1=way[j0];p[j0]=p[j1];j0=j1;}Y4 j0);}Zd p;}J4>cycleCoverPath(Za&Qq Yb n=N+1;Vh FORBID=-1e7;Zg<Za>w(Zx)n*n,FORBID)Kr)Zb Hi<N;b++Y7!canBeAdj(Ql)Zf w[Zx)a*n+b]=wEdge(Ql;}Ya v++Y7 Vz==0)w[Zx)N*n+v]=0;if(Vo==Hs)w[Zx)v*n+N]=0;}Z3 p=assignment(w,n,-1);Z7>nxt(n)Vp j=1;j<=n;j++)nxt[p[j]-1]=j-1;Qq=0;Y9<n;a++)Qq+=w[Zx)a*n+nxt[a]];Z7>cyc(n,-1);Z3 label=[&](){fill(cyc.Yl,cyc.Qj,-1)Xa c=0;Zb s=0;s<n;s++Hr cyc[s]<0 Yb x=s;Y4 cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;}Zd c;}Xa ncyc=label();Y4 ncyc>1 Ww Z4=-Z9;Zc ba=-1,bb=-1;Y9<n;a++Ww wa=w[Zx)a*n+nxt[a]]Vp b=a+1;b<n;b++Hr cyc[a]!=cyc[b]Ww g=w[Zx)a*n+nxt[b]]+w[Zx)b*n+nxt[a]]-wa-w[Zx)b*n+nxt[b]]Zq g>Z4){Z4=g;ba=a;bb=b;}}}Qg(nxt[ba],nxt[bb]);ncyc=label();}Z7>path;Zb x=nxt[N];x!=N;x=nxt[x])path.Zm x);Zd path;}Yq Zo{Z7>p,Qo;Zg<ll>PO,PP;ll Xb=0,Gi=0,Ei=0;Za G=0,E=0,invQG=Ug;Ys syncGE(){G=(Hm;invQG=(Qsum+G>=Ug)?(Ug/(Qsum+G)):2.0;}Ys Wu Qt&perm){p=perm;Qo.Wy,0);PO.Wy+1,0);PP.Wy+1,0);W5(0,Hs);Xb=Uu;fullGEi(p,Gi,Ei);syncGE();}Ys W5(Zc a,Zc c){V8=a;k<=c;k++){Qo[Hd]=k;PO[W0=PO[k]+O[Hd];PP[W0=PP[k]+PIN[Hd];}}Za F()J7 logq(G)-(Za)Xb*Xw-0.002*E Wm at(Zc k)J7(k<0||k>=N)?-1:Hd;}};Yq V7{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z6 Ys deltaBlock(Yv,V7&m Xg=V3;Zc pa=Ue(a-1),x1=Z2[a],xb=Z2[b-1],y1=Z2[b],yc=Z2[c],nc=Ue(c+1);Zi o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Kb+(n2&M)+(n3&M))-Jc o1&M)+(o2&M)+(o3&M))Hn)-Jc o1 Vu+(o2 Vu+(o3 Vu);ll OA=Um,PA=Ut,OB=Yn[c+1]-Yn[b],PB=Yw[c+1]-Yw[b];Kf=OB*PA-OA*PB;}Wh precedenceBlock(J6 Xg=V3,lenA=b-a,lenB=c-b+1;if(lenA<=lenB){Wj)Zb y:succ[Xz]Yb q=Yi[y]Zq q>=b&&q<=c)Yc}}Y5{V8=b;k<=c;k++)Zb x:Wk[Xz]Yb q=Yi[x]Zq q>=a&&q<b)Yc}}Yp}Wh feasibleBlock(J6 Xg=V3,lenA=b-a,lenB=c-b+1;Wj)if(k+lenB>hi[Xz])Yc V8=b;k<=c;k++Hr k-lenA<lo[Xz])Yc Zd Y1,m);}Z6 Ys applyBlock(Yh Yb*p=Js+V5,x=Je-V5,y=V3+1-Je,t Z5 Zq x<y){Qn(t,p,Y8*x)Qu,p+x,Y8*y);Qn(p+y,t,Y8*x);}Y5{Qn(t,p+x,Y8*y)Qu+y,p,Y8*x);Qn(p,t,Y8*y);}s.W5(V5,V3);}Z6 Ys deltaSwap(Yv,V7&m Hk;Zc Jw],a=Ue(p1-1),b=Z2[p1+1],c=Z2[p2-1],d=Ue(p2+1);Zi o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Kb+(n2&M)+(n3&M)+(n4&M))-Jc o1&M)+(o2&M)+(o3&M)+(o4&M))Hn+(n4 Vu)-Jc o1 Vu+(o2 Vu+(o3 Vu+(o4 Vu);ll OM=Yn[p2]-Yn[p1+1],PM=Yw[p2]-Yw[p1+1];Kf=(O[y]-O[x])*PM+O[y]*PIN[x]+OM*PIN[x]-O[x]*PIN[y]-OM*PIN[y];}Wh Kv(J6 Hk,Jw]Vp z:succ[x]Yb q=Yi[z]Zq q>p1&&q<=p2)Yc}Zb z:Wk[y]Yb q=Yi[z]Zq q>=p1&&q<p2)Yc}Yp}Wh feasibleSwap(J6 Hk,Jw]Zq hi[x]<p2||lo[y]>p1)Yc Zd Kv(W1;}Z6 Ys applySwap(Yh){Qg(Z2[V5],Z2[V3]);s.W5(V5,V3);}Z6 Zc pickDist(X8 Y7 N<=1)Zd 1;Zt r=X9;Zi hi32=Ko(r Wv,lo32=Ko r;Zc lim=(lo32<3435973837u)?Y0 Hs,12):(Hs);Zd 1+Wi(((Zt)hi32*Ko lim)Wv;}Ze Zg<Z7>>X6;J4>PREF,Jy;Vd res Z5,bid Z5,Xe Z5 Z5,Q1,bPrice,gammaX;Vg Wq;Vd tax Z5 Z5,toll;Ze ll prof Z5 Z5;Vg lowP Z5,highP Z5;Yd slotPrices(){Yf Yb l=0,n=0;ll a Z5;V6(u!=v Y7 isAnc(J8||Vo<=Jf)++l;Vj!isAnc(v,u)&&Vz<Wp)a[n++]=Jg*PIN[u]-O[u]*Ua;}sort(a,a+n);ll*p=prof[u];p[l]=0;Yj<n;++k)p[l+W0=p[l+k]+a[k]Xa x=lowP[u]=Xi l,Jf),y=highP[u]=Y0 l+n,Wp);ll base=*min_element(p+x,p+y+1)Vp k=x;k<=y;k++)Hd-=base;}Ye Ya v++Yb l=Xi lowP[u],lowP[v]-1),r=Y0 highP[u],highP[v]-1)Zq l>r){tax[Wa=1e5;Zf}Z3 f=Xl k){Zd prof[u][k]+prof[v][W0;};Y4 l<r Yb m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Y5 r=m;}tax[Wa=Xw*f(l);}}Yd Kw(Za t){Q1=.72;bPrice
=.55;gammaX=.48;Wq=4;Yo++u)Wx)Xe[Wa=canBeAdj(J8?sv(J8*t-.002*rv(J8-toll*tax[Wa:-1e9;Zb pass=0;pass<Wq;++pass){W3 Ww Z4=-1e6,Xu=Z4;Yx<N;++j Ww q=pass%2?Xe[j][i]-res[j]:Xe[Uk-bid[j]Zq q>Z4)Xu=Z4,Z4=q;Vj q>Xu)Xu=q;Vi Xu<-10)Xu=Z4<-10?0:Z4;Za&x=pass%2?bid[i]:res[i];x=.55*x+.45*(bPrice*Xu+(1-bPrice)*Z4);}}}Yd alternatives(Yv){Vd kernel Z5 Z5;Za T=(Jk+38*Yg)*.12,l Z5,r Z5,sum Z5;X3){r[i]=1;Hu Ww x=(Xe[Uk-res[i]-bid[j])/T;kernel[Uk=x<-24?0:exp(Y0 x,16.));}}Zb pass=0;pass<14;pass++){Uo(sum,N,.003);X3 Ww z=.003;Hu)z+=kernel[Uk*r[j];l[i]=1/z;Hu)sum[j]+=l[i]*kernel[Uk;}Hu)r[j]=1/sum[j];}X3){res[i]-=.72*T*log(l Ht;bid[i]-=.72*T*log(r Ht;}}Yd Uw{X6.Wy,{});Y9<N;++a){Z3&Qp=X6[a]Vp Hi<N;++b)if(canBeAdj(Ql)Qp.Zm b)Xa Yu=Y0 24,Zc(Qp Yk));partial_sort(Qp.Yl,Qp.Yl+Yu,Qp.Qj,Xl x,Zc y){Zd Xe[a][x]-Q1*bid[x]>Xe[a][y]-Q1*bid[y];});Qp.U0(Yu);}PREF.assign(Zx)N*24,0);Jy.Wy,0);Y9<N;++a){Jy[a]=Wi X6[a]Yk;copy(X6[a].Yl,X6[a].Qj,PREF.Yl+Zx)a*24);}}Yq LinkHistory{Zc Yr Z5[16];Zv char pool Z5[16][16],options Z5[16];Ys indexRows(){X3)Yx<Yu;j++Yb n=0;Yj<Yu;k++Hr Yr[i][k]>=0&&Yr[i][k]!=Yr[Uk)pool[Uk[n++]=k;options[Uk=n;}}Zc alternative(Zc i,Zc j,Zv seed Yb n=options[Uk;Zd n?pool[Uk[(seed*n)>>8]:j Wm Yu=0,slot=0;Ys save(Yv){W3)Yr[Uq]][slot]=Ue(i+1);slot=(slot+1)&15;Yu=Y0 Yu+1,16);indexRows();}};Ze LinkHistory Y3;Vg V1 Z5,Uh Z5;Vg trust Z5,active Z5,na;Vg rare,activeP;Vd conf,Q2;Yd updateCoalitions(Yv,X8 Y7 N<4)Zd;Vd ev Z5,tmp Z5;Z8+1<N;++i Yb a=Uq],b=Uq+1];ev[i]=sv(Ql*Yg Us(Ql Xa freq=0;Yx<Qk;j++)freq+=Y3.Yr[a][j]==b;trust[a]=freq;ev[i]+=conf*(Jk+40*Yg)*freq/16.;tmp[i]=ev[i];}na=0;trust[Z2.K8]=0;Hu Hr trust[j]<rare)active[na++]=j;Zc qidx=((Hs)*58)/100;Jz(tmp,tmp+qidx,tmp+(Hs))Vn thr=tmp[qidx]Xa Xx=0;W3 Y7 i+1==N||ev[i]<thr||i-Xx+1>=16||!Zs(16)){V8=Xx;k<=i;++k){V1[Xz]=i-k+1;Uh[Xz]=k-Xx+1;}Xx=i+1;}}}Vg BADA Z5,Wr=0;Vd BESTV Z5;Yd refreshBad(Yv){Ze pair<Za,Zc>Wd Z5;Zc n=0;Yj+1<He Yb a=Xz,b=Z2[W0 Vn v=sv(Ql*Yg Us(Ql;Wd[n++]={v-Xi v,BESTV[a])-gammaX*bid[b],a};}Wr=Xi 1,Y0 n,N/10));Jz(Wd,Wd+Wr-1,Wd+n);Z8<Wr;++i)BADA[i]=Wd[i].Xu;}J5 propose(Yv,X8,V7&m,Zv Zr=0){Zt r0=X9;Zi b0=Ko(r0 Wv,b1=Ko r0;if(N>=5&&b0<(Zr?3650722201u:2018634629u)Yb x=Wi(((Zt)b1*Ko N)Wv,y;{V9 xb=Yi[BADA[((b1 Hq)*Ko Wr)Hq]],msk=-Wi((Wr!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}V9 px=Z2[x];Zh Zi cs=Y0 Zr?Zr:24u,Ko Jy[px]);Zt r1=X9 Xa prefDir=0;if(Zr&&Qk>=4&&(r1 Wv<1073741824u Hx=Y3.Yr[px][Zs(Qk)]Zq v<0)Yc y=Vy;}Vj!cs||Ko(r1 Wv<687194767u)y=Wi(((Zt)Ko r1*Ko N)Wv;Y5{Zi k1=1u+Ko(((Zt)Ko r1*cs)Wv Xa entry=PREF[Zx)px*24+Zs(Wi k1)];y=Yi[entry&0xFFFF];prefDir=entry Hq;Vi Kh Zt r2=X9 Xa glim=(Zr||Ko(r2 Wv<2576980378u)?Y0 6,N):N;Zc Jl=1+Wi(((Zt)Ko r2*Ko glim)Wv;Zh Yt lt=x<y;Yt sd=(r2&1ULL)!=0;if(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zq Zr&&((r2>>42)&7ULL)<3ULL Yb clen=sd?V1[Z2[y]]:Uh[px];Jl=clen Wm a1=sd?x+1:Xi 0,x-Jl+1),b1p=sd?y:x+1,c1=sd?Y0 Hs,y+Jl-1):y-1;Zc b2=sd?Y0 x,y+Jl):Xi y+1,x-Jl+1);Xv=0;V5=lt?a1:y;Je=lt?b1p:b2;V3=lt?c1:x;Wn;Yp}if(N>=3&&b1<1073741824u Yb p1=Zs(N),d=1+pickDist(Va),p2=p1+d;if(p2>=N)Yc Xv=1;V5=p1;V3=p2;Je=-1;deltaSwap(W1;Yp}Zi rl=Ko(X9 Wv Xa Wo=1+(rl>=2362232013u)+(rl>=3435973837u)Zq rl>=3951369912u)Wo=4+Zs(5)Xa d=pickDist(Va),i=Zs(N);Zh Yt fw=(X9&1ULL)!=0;Xv=0;V5=fw?i:i-d;Je=fw?i+Wo:i;V3=fw?i+Wo+d-1:i+Wo-1;if(V5<0||Je<=V5||V3<Je||V3>=N)Yc Wn;Yp}Wh four(Yv,X8,V7&m,Zc Yz,Zc bias){Zt r=X9 Xa x=Zs(N),y Zq(r&7)<2&&Wr)x=Yi[BADA[Zs(Wr)]]Xa u=Z2[x]Zq(r&24)&&Jy[u])y=Yi[PREF[24*u+Zs(1+Zs(Y0 12,Jy[u])))]Vq
];Vj(r&32)&&Qk>=4 Yb Qw[Zs(Qk)]Zq v<0)Yc y=Vy;}Y5 y=Zs(N)Zq Kh Zc a=Y0 x+1,y),c=Xi x+1,y)Xa p=1+Zs(Yz),q=1+Zs(Yz)Zq(r&192)==0)p=V1[Z2[y]],q=Uh[u]Zq((r>>12)&15)<(Zv)bias)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q;}Y5 b=a+p,d=c+q;if(a<0||b>=c||d>N)Yc Xv=2;V5=a;Je=b;V3=d-1;m.j=c;Z3 cross=Xl i,Zc j Yb x=Ue(i-1),y=Ue(j-1),v=Ue(i),w=Ue(j);Zi l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);Jb+=Jc t&Ve+(z&Ve)-Jc l&Ve+(h&Ve);Ho+(h Vu);};cross(a,c);cross(b,d);Kf=(Yn[d]-Yn[b])*(Yw[c]-Yw[a])-(Yw[d]-Yw[b])*(Yn[c]-Yn[a]);Yp}Wh fourPrec(Zh Jx;Wj)Vk[Xz]Hr Vy>=b&&Vy<d)Yc V8=c;k<d;k++)Zb v:Wk[Xz]Hr Vy>=b&&Vy<c)Yc Yp}Wh fourFeas(Zh Jx;Wj)if(k+d-b>hi[Xz])Yc V8=c;k<d;k++Hr k+a-c<lo[Xz])Yc Zc step=d-c-(b-a)Zq step)V8=b;k<c;k++Hr k+step<lo[Xz]||k+step>hi[Xz])Yc Zd fourPrec(W1;}Yd fourApply(Jx;Zc temp Z5;Z3 p=Js;copy(p+a,p+b,temp);copy(p+c,p+d,Hj)Qu+a+(d-c),p+b,(c-b)*Y8);copy(temp,Hj,p+d-(b-a));copy(Hj,Hj+(d-c),p+a);s.W5(a,d-1);}Wh Q3(J6){Zd Xv==2?fourFeas(W1:Xv==0?feasibleBlock(W1:feasibleSwap(W1;}Z6 Ys applyMove(Yh Y7 Xv==2)fourApply(W1;Vj Xv==0)applyBlock(W1;Y5 applySwap(W1;s.W4;}Z6 Za deltaF(J6,Zc phase,Za Z0=Ug Y7 phase==0)Zd-(Za)Kf*Xw;Vh v=dlogqFast(s.G,Yg,(Za)Jb*0.001)-Z0*(Za)Kf*Xw-(Za)Jd*2e-6;Zd(s.Xb+Kf>B&&Kf>0)?-Z9:v;}Vd estimateT0(Yv,X8,Zc phase Ww sum=0;Zc cnt=0;Zb it=0;it<4000&&cnt<600;it++){Hl,phase)Zq d<0&&isfinite(d)){sum+=-d;cnt++;}}Zd cnt?(sum/cnt)/0.9:1e-6;}Ze Zo Wl;Vd U1=-Z9;Yd Yy(Yv Y7 s.Xb>B)Zd;Za f=s.F()Zq f>U1){U1=f;Wl=s;}}Yd budgetPhase(Zk,X8,Za Zz){Zo cheapest=s;Za T0=estimateT0(s,Va,0),T=T0,U2=Ug/T,Xx=Zu Zj long it=0;s.Xb>B;it++Y7(it&255)==0 Ww t=Zu Zq t>Zz)Xh Za Ud=(t-Xx)/Xi 1e-9,Zz-Xx);T=T0*pow(1e-4,Ud);U2=Ug/T;}Hl,0)Zq d<0&&Qd>=fastAccept(d*U2))Zf if(!Q3(W1)Zf Vr Zq s.Xb<cheapest.Xb)cheapest=s;}s=std::move(cheapest);}Yq Zn{Ze V2 X7=1000000;Yt U3=Zp Zc Vb=0,Y6 Z5={},D Z5,U4 Z5;alignas(32)X5 LOK[528],HIK[528],Xe[528];Ys adjust(Yv){Yj<He Yb&w=U4[Xz];w=Vx w+(D[k]?2:-1),4,20);}Wu s);Yj<He)Y6[W0=Y6[k]+D[k];Vb=Y6[N];}Vg Xc(Zc v,Zc k){Zd Xi{0,Vz-k,k-Vo});}Ys refresh(Yv,Zc k Hx=Xz;LOK[k]=Vz-k;HIK[k]=k-Vo;Xe[k]=U4[v];D[k]=Xe[k]*Xc(v,k);}Ys Wu Yv){Yj<He)refresh(s,k)Wm Vw(Zh V7&m)J7 Vb?Y6[V3+1]-Y6[V5]:0;}K9 Reject>Yt run(Zc Q4,Zc to,Zc sh,Zc&Xo,Reject&U5)Zh{Zb j0=Q4;j0<=to;j0+=16 Yb mx=0,sum=0;if(j0+15<=to){Zb j=j0;j<j0+16;j++Yb w=Xi 0,Xi LOK[j]-sh,HIK[j]+sh));mx=Xi mx,w);sum+=w*Xe[j];}}Y5{Zb j=j0;j<=to;j++Yb w=Xi 0,Xi LOK[j]-sh,HIK[j]+sh));mx=Xi mx,w);sum+=w*Xe[j];}Vi mx>8)Yc Xo+=sum;if(U5(Xo))Yc}Yp}K9 Reject>Zc Vl(J6,Zc old,Reject U5)Zh{if(U3)Zd 0;V9 a=V5,b=Je,c=V3;if(Xv==2 Yb j=m.j,d=c+1,z=-old Zq!run(a,b-1,d-b,z,U5)||!run(j,c,a-j,z,U5)||!run(b,j-1,d-j-b+a,z,U5))Zd X7;Zd z;Vi Xv Yb V4[c],u=Xc(x,c),v=Xc(y,a)Zq Xi J8>8)Zd X7;Zd Xe[a]*u+Xe[c]*v-D[a]-D[c]Wm Xo=-old;if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)Zd X7 Zq!run(a,b-1,c-b+1,Xo,U5)||!run(b,c,a-b,Xo,U5))Zd X7;Zd Xo;}Ys update(J6,Zc Xo Y7 U3)Zd;V9 was=Vb;Vb+=Xo;V9 a=V5,c=V3;if(Xv==1){refresh(s,a);refresh(s,c);}Y5 V8=a;k<=c;++k)refresh(s,k)Zq Vb){V8=was?a:0;k<=(was?c:Hs);++k)Y6[W0=Y6[k]+D[k]Zq was&&Xo)V8=c+2;k<=N;k++)Y6[k]+=Xo;}}};Vd rent;Ze Vh blend=0.253,alive=1.29,valuePrice=1.16;Ze Vh drop=2.4;Yd rerank(Yv,Zc u Yb i=Kg,Yu=0;Za r=1./(Un)Vn Wd[24],Vf=0.002+100.0*Yg;Zc*Qp=PREF.data()+24*u;Zb v:X6[u]Yb j=Vy,p=Ue(j-1)Vn join=sv(J8*Yg Us(J8,lost=sv(p,v)*Yg Us(p,v)Xa dv=Wz(v,i+(i<j)),du=Wz(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yn[j]-Yn[i+1],pm=Yw[j]-Yw[i+1];dCv=Jg*pm-Ua*om;dCu=om*PIN[u]-pm*O[u];}Y5{ll om1=Yn[i+1]-Yn[j+1]
,pm1=Yw[i+1]-Yw[j+1],om2=Yn[i]-Yn[j],pm2=Yw[i]-Yw[j];dCv=om1*Ua-pm1*Jg;dCu=O[u]*pm2-PIN[u]*om2;}Za penV=Vf*Y0 0.5,0.06*dv)+Vx 0.65*Za(dCv)*Xw,-0.5*Vf,2.0*Vf)Vn penU=Vf*Y0 0.5,0.06*du)+Vx 0.65*Za(dCu)*Xw,-0.5*Vf,2.0*Vf)Xa entry=((penV<=penU?2:1)<<16)|v;Za forgone=p<0?0:lost-res[p]Vn Xn=join-rent*tax[Wa-gammaX*forgone-(1-gammaX)*bid[v]*Q1-Y0 penV,penU)-Vf*(0.25*abs(i-j)/N)Zq p>=0)Xn-=Q2*Vf*(trust[p]/16.0)Zq v==X6[u].Xy())Xn+=.35*Vf;Za z=join*r,reg=z-(bid[v]+res[u])*r,di=abs(i+1-j),fee=r*tax[Wa Vn pu=dCu*(r*Xw),pv=dCv*(r*Xw)Vn place=Vx Y0 pu+.1*du,pv+.1*dv),-1.,3.)Vn Qr=.29*Y0 8.,.2*Y0 du,dv))-.74*Y0 1.,.2*du)-.54*Y0 1.,.2*dv)Vn fresh=1.9*z+3.02*reg-1.16*Xi 0.,reg)-1.18*forgone*r-1.37*Y0 1.,fee);fresh+=Qr-.4*Y0 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X6[u].Xy());fresh-=alive*(p>=0?trust[p]/16.:0.);fresh-=valuePrice*(.39*Vx pu,-1.,3.)+.25*Vx pv,-1.,3.)-.24*Vx Y0 pu,pv),-1.,2.)+.71*place+.51*Vx place,0.,2.));Xn=(1.-blend)*Xn*(r*4.9)+blend*fresh-drop*(i+1==j)Xa k=Yu++;Y4 k&&Wd[k-1]<Xn){Wd[k]=Wd[k-1];Qp[k]=Qp[k-1];--k;}Wd[k]=Xn;Qp[k]=entry;}}Vd initialExtraPrice(Yv Ww sum=0.0;Wx)sum+=abs(Za(Jg)*Yw[N]-Za(Ua)*Yn[N])*Xw;Zd Vx 0.003*N/(sum+0.1),0.45,4.0);}Vg tableQ Z5[32],slotsQ[25][32];Ze Zi Zl Z5 Z5;Yd fillQ(Zc u,Zv sh Yb cs=Y0 sh,(Zv)Jy[u]);Z8<32;++i Yb h=slotsQ[cs][i];tableQ[u][i]=cs?PREF[u*24+h]:u;}}Yd initQ(Zv sh){Z8<=N;i++)Zl[i][N]=Zl[N][i]=0;V8=1;k<=24;++k Ww prob=0,g=0;Zc j=0;Zb i=1;i<=k;++i)g+=Ug/i;Z8<k;++i){prob+=g/k;g-=Ug/(i+1);Y4 j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Yo++u){fillQ(u,sh);Wx)Zl[Wa=(sr(J8&Ve+((sr(J8 Vu<<19);}}Vg oldP=2,GAP=6,coalP=3;Wh quick(Yv,X8,V7&m){Zt r=X9 Xa u=Jc Zt(Zi(r))*N)Wv Zq Zc(r>>Kc(r Hq Vq)*na)Hq];Vj(r&3)==0&&Wr)u=BADA[((r Hq Vq)*Wr)Hq]Xa id=0,x=Kg,e=tableQ[u][(r>>35)&31]Xa v=e Vq;if(Jc r>>47)&7)<oldP&&Qk>=4){id=((r>>56)*Qk)>>8;Qw[id]Zq v<0||Ue(x+1)==v){id=Y3.alternative(u,id,(r>>4)&255);Qw[id]Zq v<0)Yc}e=v Wm y=Vy Zq Kh Yt X1=x<y;Yt X2=((e Hq)&&((r>>40)&3))?Yt(e Vu:Yt(r>>42&1)Xa Jl=1+Jc(r>>50 Vq)*GAP)>>14)Zq Jc r>>43)&7)<coalP)Jl=X2?V1[v]:Uh[u];{if(X2?(x+Zc(X1)<Vz-8||x+Zc(X1)>Vo+8):(y-Zc(X1)<Jf-8||y-Zc(X1)>Wp+8))Yc Vi!(e Hq)&&oldP>Zc(r>>47&7)&&Qk>=4 Yb ref=id;Jl=1;if(X2){Y4 y+Jl<N&&Y3.Yr[Z2[y+Jl-1]][ref]==Z2[y+Jl])++Jl;}Y5{Y4 x>=Jl&&Y3.Yr[Z2[x-Jl]][ref]==Z2[x+1-Jl])++Jl;}}Zc z=X2?y+Jl:x+1-Jl;Zc a=V5=X1?Y0 x+1,Xi 0,z)):y;Zc b=Je=X1?(X2?y:x+1):Y0 x,Xi y+1,z))Xa c=X1?Xi y,Y0 N,z)):x+1;V3=c-1;Zc i=a?Z2[a-1]:N,j=Z2[b-1],k=Z2[c-1],A=Z2[a],D=Z2[b],C=c==N?N:Z2[c];Zi g=Zl[i][D]+Zl[j][C]+Zl[k][A],h=Zl[i][A]+Zl[j][D]+Zl[k][C];Jb=Zc(g&Xk-Zc(h&Xk;Jd=Zc(g Ji-Zc(h Ji;Kf=(Yn[c]-Yn[b])*(Ut)-(Yw[c]-Yw[b])*(Um);Yp}Vg crossed Z5[6],xc Z5,scan;Vd term,Jm;Ze X5 merit Z5 Z5;Z6 Zc crossVal(Yv,Zc a,Zc c Ja=Z2[a-1],v=Z2[c-1],V4[c];Zd merit[u][y]+merit[v][x]-merit[u][x]-merit[v][y];}Yd pairCuts(Yv,Zc u Yb a=Kg+1,n=0,k[6]Zq a<N)Zb z=0;z<Jy[u];z++Yb b=Yi[PREF[24*u+z]Vq]Xa d=abs(b-a)Zq!b||d<2 Xt v=Z2[b-1],V4[b]Xa A=Wz(x,b)+Wz(y,a)Xa B=Wz(u,b-1)+Wz(v,a-1)Xa g=crossVal(s,Ql-Zc(term*28000*(Za(d)/N+.16*Y0 9,Y0 A,B))))Zq n>=6&&g<=k[5]Xt t=Y0 n,5);Y4 t&&k[t-1]<g)k[t]=k[t-1],Hf[t]=Hf[t-1],--t;k[t]=g;Hf[t]=y;n=Y0 6,n+1);}xc[u]=n;}Wh braid(Yv,RNG&r,V7&m,Zc Yz,Zc bias Ja=Ux(N),x=Kg+1 Zq!xc[u]||x>=N)Yc Zc y=Yi[Hf[Ux(1+Ux(xc[u]))]]Zq x>y)Qg(x,y)Zq!x||x+1>=y)Yc Zc a=0,b=0,c=0,d=0;Za Z4=-1e99;Yx<scan;j++){Zt w=J9 Xa i=1+Jc(w Wv*Yz)Wv Xa k=(w&15)<(Zv)bias?i:1+Jc(w>>8 Vq)*Yz)Hq)Xa A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zq!A||A<0||B>=C||D>=N Xt f=w&16
?crossVal(s,A,C):crossVal(s,B,D);ll Xb=(Yn[D]-Yn[B])*(Yw[C]-Yw[A])-(Yw[D]-Yw[B])*(Yn[C]-Yn[A])Vn q=f-Xb*Jm;if(q>Z4)Z4=q,a=A,b=B,c=C,d=D,Kf=Xb;Vi!a)Yc Xv=2;V5=a;Je=b;V3=d-1;m.j=c;Z3 add=Xl i,Zc j Yb x=Uq-1],y=Z2[j-1],v=Uq],w=Z2[j];Zi l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);Jb+=Jc t&Ve+(z&Ve)-Jc l&Ve+(h&Ve);Ho+(h Vu);};add(a,c);add(b,d);Yp}Vd coins[4096];Vg multiK,nShift;Wh fan(Yv,RNG&r,V7&m,Za U2,Za Z0,Za slack,Za&We){Zt a=J9,b=J9 Xa u=Jc Zt(Zi(a))*N)Wv Zq Zc(a>>Kc(a Hq Vq)*na)Hq];Vj!(a&3)&&Wr)u=BADA[((a Hq Vq)*Wr)Hq]Xa i=Kg+1,e=tableQ[u][a>>35&31],v=e Vq;if(Zc(a>>46&7)<oldP&&Qk>=4){Qw[(a>>56)*Qk>>8]Zq v<0)Yc e=v Wm j=Vy Zq i==j||i-1==j)Yc Yt X2=e Hq&&(a>>40&3)?Yt(e Vu:Yt(a>>42&1)Zq X2?Wz(v,i-(i>j))>8:Wz(u,j-(i<=j))>8)Yc Zc x=i==N?N:Uq],y=!j?N:Z2[j-1];ll q=Yn[j]-Yn[i],p=Yw[j]-Yw[i]Vn P=Xw*Z0*p,Q=Xw*Z0*q;Zc Jl=Zc(a>>43&7)<coalP?(X2?V1[v]:Uh[u]):1+Jc(a>>50)*nShift)>>14)Xa mn=i<j?(X2?j+1:0):j+1,mx=i<j?(X2?N:i-1):i-1;if(mn>mx)Yc Zc k=X2?Y0 mx,j+Jl):Xi mn,i-Jl);Zi l=Zl[Wa,h=Zl[u][x]+Zl[y][v];Vh Vf=Yg*Jk;Za th=1/U2,Z4=0;Zc kept=-1;Zb t=0;t<multiK;t++Yb w=k+(X2?t:-t)Zq w>mx||w<mn)w=X2?mn+t-1:mx-t+1;if(w<mn||w>mx)Xh Zc o=w?Z2[w-1]:N,d=w<N?Z2[w]:N;Zi ge=l+Zl[y][d]+Zl[o][x],old=h+Zl[o][d]Xa dg=Zc(ge&Xk-Zc(old&Xk,dr=Zc(ge Ji-Zc(old Ji Vn Jn=coins[b&4095]*th;Za z=slack+dg*Vf-dr*2e-6-(Yn[w]-Yn Ht*P+(Yw[w]-Yw Ht*Q+Jn;if(z>Z4){Z4=z;We=Jn;kept=w;Jb=dg;Jd=dr;Xh}b>>=12;Vi kept<0)Yc k=kept;V5=Y0{i,j,k});V3=Xi{i,j,k})-1;Je=i+j+k-V5-V3-1;Kf=(Yn[k]-Yn Ht*p-(Yw[k]-Yw Ht*q;Yp}Vg maxBlock,extendC;J5 lift(Yh,Zn&w,Za Jn,Ul,RNG&r Xg=V3+1;Yt Xf=b-a<c-b;if(Y0 b-a,c-b)>4||c-a<3)Yc Zt keep[8]={};Z3&Qp=Xf?DESC_BS:ANC_BS;Z3 add=Xl v){Z3*p=&Qp[ANC_W*v]Vp z=0;z<ANC_W;z++)keep[z]|=p[z];}Xa l=Xf?b:a,h=Xf?c:b;V8=Xf?a:b;k<(Xf?b:c);k++)add(Xz)Xa p Z5,t Z5,n=0,f=0;Yt spread=extendC&&Ux(16)<extendC;Zc Q5=-1;Zb d=0;d<h-l;d++Yb k=Xf?l+d:h-d-1,x=Xz;Yt force=keep[x>>6]>>(x&63)&1 Zq!force&&spread&&k==Q5){force=K6 add(x);Vi force Y7 n>=maxBlock)Yc t[n++]=x;if(spread&&((Xf?V1[x]:Uh[x])>1))Q5=k+(Xf?1:-1);}Y5 p[a+f++]=x;Vi!n||!f)Yc if(Xf){copy(Z2.Yl+a,Z2.Yl+b,p+a+f);copy(t,t+n,p+c-n);}Y5{reverse(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);copy(Z2.Yl+b,Z2.Yl+c,p+a+n)Wm dg=0,de=0,Vl=-w.Vw(m),u=Ue(a-1),v=u;ll po=Yn[a],dc=0;Zb i=a;i<=c;i++Yb x=i==c?Ue(c):p[i],y=Ue(i);Zi j=sr(u,x),k=sr(v,y);dg+=Zc(j&Ve-Zc(k&Ve;de+=Zc(j Vu-Zc(k Vu;u=x;v=y;if(i==c)Xh Zc d=Wz(x,i)Zq d>8)Yc Vl+=d*w.U4[x];dc+=(po-Yn[Yi[x]])*PIN[x];po+=O[x];Vi s.Xb+dc>B||dg*Jk*Yg-de*2e-6-Z0*dc*Xw+Jn<=Zw*Vl)Yc copy(p+a,p+c,Z2.Yl+a);s.W5(a,c-1);s.Xb+=dc;s.Gi+=dg;s.Ei+=de;s.syncGE();w.update(s,m,Vl);Yp}Vd shock[65536],therm,baseNoise;Vg lenG,keepG;J5 heatBath(Yv,RNG&r,V7&m,Za U2,Ul,Za&We Yb a=(Wr&&Ux(4)==0)?(Yi[BADA[Ux(Wr)]]+1)%N:Ux(N)Xa Wo=Y0 N-a,Ux(16)<keepG?V1[Z2[a]]:1+Ux(lenG))Xa b=a+Wo,V4[b-1],lo0=0,hi0=N-Wo;Zb i=a;i<b;i++Ja=Uq];lo0=Xi lo0,Jf-i+a);hi0=Y0 hi0,Wp-i+a)Vp v:Wk[u]Hr Vy<a)lo0=Xi lo0,Vy+1);Vk[u]Hr Vy>=b)hi0=Y0 hi0,Vy-Wo);Vi lo0>hi0)Yc Zc l=Ue(a-1),h=Ue(b);Z3 Xn=Xl i,Zc j){Zi z=sr(i,j);Zd Zc(z&Ve*Yg*Jk-Zc(z Vu*2.e-6;}Vn Q1=Z0*Xw*(Ut),beta0=Z0*Xw*(Um)Vn c0=Xn(l,x)+Xn(y,h)-Xn(l,h)-Q1*Yn[a]+beta0*Yw[a];Zv Vt=J9 Vq;Za T=therm/U2,ss=0;Zc Qo=-1;Za Z4=c0+T*baseNoise*shock[J9 Vq]-Y0 2.e-3,Zw*8)Vp k=lo0;k<=hi0+Wo;k++Y7(k>=a&&k<=b)||(k<a?k:k-Wo)<lo0||(k<a?k:k-Wo)>hi0 Xt i=Ue(k-1),j=Ue(k)Vn z=Xn(i,x)+Xn(y,j)-Xn(i,j)-Q1*Yn[k]+beta0*Yw[k]Vn nx=shock[(Vt+k)Vq]*T;if(z+nx>Z4)Z4=z+nx,Qo=k,ss=nx;Vi Qo<0)Yc V5=Y0 a,Qo);V3=Xi
b,Qo)-1;Je=Qo<a?a:b;Wn;We=Xi 0.,ss);Yp}Vg invK,invQ Z5[12],nr Z5;Yd Ur{Ya v++Yb n=0;Za Qf[12];Ye{if(Xe[Wa<-1e6 Qc x=Xe[Wa-Q1*res[u]Xa t=Y0 11,n)Zq n==12&&x<=Qf[11])Zf Y4 t&&x>Qf[t-1])Qf[t]=Qf[t-1],invQ[v][t]=invQ[v][t-1],t--;Qf[t]=x;invQ[v][t]=u;n=Y0 12,n+1);}nr[v]=n;}}Vg layers;Vd origin,extension,recovery;Vd weightR,limitR,pruneR,scal;Ze array<ll,3>oldKey[24];Vg W6;Vg tick,timeoutR;Vd caution;Vg dead Z5 Z5;Vg nextK,stepK;Z6 Ys turn(Kq,Zh V7&m,Zc Xo Y7 w.U3){Vr;Zd Wm*p=Js+V5,x=Je-V5,y=V3+1-Je,t Z5 Zq x<y){Qn(t,p,Y8*x)Qu,p+x,Y8*y);Qn(p+y,t,Y8*x);}Y5{Qn(t,p+x,Y8*y)Qu+y,p,Y8*x);Qn(p,t,Y8*y)Wm was=w.Vb;w.Vb+=Xo;Zc Xx=was?w.Y6[V5]:0;ll o=Yn[V5],r=Yw[V5]Vp k=V5;k<=V3;k++Hx=Xz;Z3&z=data0[v];Vy=k;Yn[W0=o+=z.o;Yw[W0=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Xe[k]=w.U4[v];w.D[k]=b*Xi 0,Xi l,h));w.Y6[W0=Xx+=w.D[k];Vi w.Vb Y7!was)fill(w.Y6+1,w.Y6+V5+1,0)Zq!was)fill(w.Y6+V3+2,w.Y6+N+1,Xx);Vj Xo)V8=V3+2;k<=N;k++)w.Y6[k]+=Xo;}s.W4;}J5 retried;J5 chainStep(Kq,Zh V7&m,Za room,Ul,Zc Wq Y7 Wq==W6)retried=Zp Zc old=w.Vw(m);oldKey[Wq]={s.Xb,s.Gi,s.Ei};Z3 no=[]Wi{Yc}Xa v=w.Vl(s,m,old,no)Zq v==w.X7)Yc turn(s,w,m,v);room-=v*Zw;Zc cuts[3]={V5,V5+V3+1-Je,V3+1}Xa g=-1;Za low=1e5;V8:cuts)if(k&&k<N Yb x=Z2[k-1],y=Xz;Zi e=Zl[x][y]Vn z=(e&Xk*Jk*Yg-.002*((e Ji*Jk)-res[x]-bid[y]Zq z<low)g=k,low=z;Vi g>0 Ja=Z2[g-1],v=Z2[g]Xa limit=Y0 Jy[u],stepK)Xa n=Y0 invK,nr[v])Vn Z4=Wq?-extension:0.,remain=0;Za bound=Wq?-extension-limitR*scal:0.;Za ceiling=Wq?pruneR*scal:0.;V7 more,backup;Zc arg1=N,arg2=N;Zh Yt branch=Wq&&!retried;Za Xu=Z4,Kx=0.;Zc Jo=limit+n;Zc trials=Jo?nextK:0;Zc z0=0,Wo=1;Zc a0=Z2[g-1],b0=Z2[g];Zi old=Zl[a0][b0]Vp t=0;t<trials;t+=2 Yb z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;Zc i=g,j=g;if(z<limit)j=Yi[PREF[u*24+z]Vq];Y5 i=Yi[invQ[v][z-limit]]+1;Zc Jl=Wo Zq++z0==Jo)z0=0,++Wo;if(i==j||i==j+1 Xt a=Y0 i,j),b=Xi i,j)Xa xi=i==g?a0:Uq-1],yi=i==g?b0:i==N?N:Uq],xj=j==g?a0:j?Z2[j-1]:N,yj=j==g?b0:Z2[j];Zi one=Zl[xi][yj],two=old+(i==g?Zl[xj][yj]:Zl[xi][yi]);ll po=Yn[i],pp=Yw[i],O2=Yn[j]-po,P2=Yw[j]-pp;Zc k0=i>j?Xi a+1,b-Jl):Xi 0,a-Jl),k1=i>j?Y0 b-1,a+Jl):Y0 N,b+Jl)Vp X2=0;X2<2;X2++Yb k=X2?k1:k0;if(k==a||k==b)Zf V7 h;Zc L=h.a=Y0 a,k),D=Xi b,k),C=h.b=a+b+k-L-D;h.c=D-1;if(L==V5&&D-1==V3&&C==cuts[1])Zf if(!w.U3&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8)Xt xk=k?Z2[k-1]:N,yk=k<N?Xz:N;Zi A=one+Zl[xj][yk]+Zl[xk][yi],Z=two+Zl[xk][yk];h.dGi=Zc(A&Xk-Zc(Z&Xk;h.dEi=Zc(A Ji-Zc(Z Ji;h.dC=(Yn[k]-po)*P2-(Yw[k]-pp)*O2;Za rem=room+h.dGi*Jk*Yg-Kk*h.dEi-h.dC*Z0*Xw;Zc d=w.Vw(h)Zq rem+Zw*d<=bound Xt p=w.Vl(s,h,d,Xl z){Zd rem<=Zw*z+bound;})Zq p==w.X7||rem<=Zw*p+bound Qc Kd=room+deltaF(s,h,1,Z0)Vn Ky=Kd-Zw*p;if(Ky<=bound)Zf array<ll,3>Wd{s.Xb+h.dC,s.Gi+h.dGi,s.Ei+h.dEi}Xa ix=Wq;Y4 ix<=W6&&oldKey[ix]!=Wd)ix++Zq ix<=W6)Zf if(Ky>0 Y7!Y1,h))Zf turn(s,w,h,p);Yp}{Z3 weak=Xl x,Zc y Y7 x==N||y==N)Zd 0.;Za q=res[x]+bid[y];Zi e=Zl[x][y];Zd q-(e&Xk*Jk*Yg+.002*((e Ji*Jk);}Vn opt=Xi{weak(xi,yj),weak(xj,yk),weak(xk,yi)});Ky+=Y0 ceiling,weightR*opt)Zq Ky<=Hv Xt x=Z2[L],y=Z2[D-1]Zq tick-dead[x][y]<timeoutR)Ky-=caution*scal;if(Ky<=Hv||!Y1,h))Zf if(Ky>Z4 Y7 branch)backup=more,Xu=Z4,Kx=remain;Z4=Ky;more=h;remain=Kd;arg1=x;arg2=y;}Vj h.a!=more.a||h.b!=more.b||h.c!=more.c){backup=h;Xu=Ky;Kx=Kd;}bound=Xi bound,Hv-ceiling);}}Vi more.b Y7 chainStep(s,w,more,remain,Z0,Zw,Wq-1))Yp dead[arg1][arg2]=tick;if(backup.b&&!retried){retried=K6 if(chainStep(s,w,backup,Kx,Z0,Zw,Wq-1))Yp}}}V7 inv;inv.a=V5;inv.c=V3;inv.b=cuts[1];inv.dC=-Kf;inv
.dGi=-Jb;inv.dEi=-Jd;turn(s,w,inv,-v);Yc}Yq Survival{Zc Hw=0,n Z5,X0 Z5;Ys update(Yv){++Hw Qe Ja=Xz,v=Ue(k+1)Zq n[u]&&X0[u]==v)n[u]++;Y5 n[u]=1,X0[u]=v;}}Za strength Y2 J7 n[a]&&X0[a]==b?Y0 1.,Za(n[a])/Xi Hw,1)):0.;}}U6;Yq Trellis{using U64=Zt;Ze V2 M=3841,H=8192,K=12288,J=4096;Yq Arc{J0 v,Q5;};Yq Front{Zc tail,Yr;Za score;};Yq Set{U64 Wd;Zc head;ll U7;U64 sig;};Yq Map{Set Ws[M+1]Xa Yu=0;Zc Qp[H]={};X5 Wt[4][J],Yr[4][M+1];Ys Wu){Yu=0;memset(Qp,0,sizeof(Qp));memset(Wt,0,sizeof Wt)Wm slot(U64 x){Zv g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Y4 Qp[g]&&Ws[Qp[g]].Wd!=x)g=(g+1)&(H-1);Zd g Wm add(U64 x,U64 sig=0 Yb&i=Qp[slot(x)]Zq!i){i=++Yu;Ws[i]={x,-1,0,sig}Vp Hi<4;b++){Z3&w=Wt[b][(sig>>(b*12))&(J-1)];Yr[b][i]=w;w=i;}}Zd i;}}tables[2];Front line[2][K];Arc choice Z5[K];X5 p[M]Z5;U64 Wd[512],Qy[M],tag Z5,Kz[M]Xa n=0;Zc size=3840;Za Xx=0.283,Yr=Xx;Trellis(){RNG r(93979)Vp z=0;z<512;z++){Wd[z]=(J9&~511ull)|z;if(z<505)tag[z]=J9&~(U64(J-1)<<((z&3)*12));}}Ys save(Yv,Za Ud Y7 Ud<Yr||n>=size||n>=M-1)Zd;copy_n(Js,N,p[n++]);Yr+=(.985-Xx)/size;}Ys solve(Zk,Za stop,Zc U8=0,Za Z0=1.){copy_n(Js,N,p[n])Xa r=n+1-U8;Uo(Qy,r,0);Uo(Kz,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->Wu);x->Ws[x->add(0)].head=0;u[0]={N,-1,0}Vn Wf=Yg*Jk;Za Z4=Wb;Zc end=-1,idx=-1;Za We=0;Z3 w=[&]Y2{Zi h=Zl[a][b];Zd(h&Xk*Wf-(h Ji*Kk;}Xa by[M]Qe Y7!(k&3)&&Zu>stop)Xh y->Wu);Yx<r;j++Hx=p[j+U8][k];Qy[j]^=Wd[v];Kz[j]^=tag[v];by[j]=y->add(Qy[j],Kz[j])Wm q=0;Zc ref=Xz,Q2=k?Z2[k-1]:N;We+=w(Q2,ref)-Yn[k]*PIN[ref]*Xw*Z0;Zb h=1;h<=x->Yu;h++){Set&Q4=x->Ws[h]Zq Q4.head<0)Zf Zb Hi<4;b++)Zb t=y->Wt[b][(Q4.sig>>(12*b))&(J-1)];t;t=y->Yr[b][t]){U64 Xo=Q4.Wd^y->Ws[t].Wd;Zc z=Xo&511 Zq(z&3)!=b||z>=N||Xo!=Wd[z]||lo[z]>k||hi[z]<k Qc Kd=-1e30;Zc arg=0;Zb i=Q4.head;i>=0;i=u[i].Yr Ww f=u[i].score+w(u[i].tail,z)Zq f>Kd)Kd=f,arg=i;}Kd-=Q4.U7*PIN[z]*Xw*Z0;Set&to=y->Ws[t];to.U7=Q4.U7+O[z]Zq q>=K)Zf choice[k][q]={(J0)z,(J0)arg};v[q]={z,to.head,Kd};to.head=q;if(t==by[r-1]Yb X0=k+1<N?Z2[W0:N;Za f=Kd-We+w(z,X0)-w(ref,X0)Zq f>Z4)Z4=f,end=k,idx=q;}++q;}Vi!q)Xh Qg(J8;Qg(x,y);Vi end<0)Zd;Z3 ans=Z2;V8=end;k>=0;k--){Z3 a=choice[k][idx];idx=a.Q5;ans[k]=a.v;Vi X4(ans)&&scoreF(ans)>s.F()+Wb Y7 fullCost(ans)<=B)s.Wu ans),Ym Vj Z0<2.5&&Zu<stop)solve(s,stop,U8,Z0==1.?1.5:2.5);}}};Ze Trellis net;Yq Flow{Zt known Z5[8]={};X5 Q5 Z5={},place Z5={}Xa periods=0;Za turn=1.,nov=1.,response=1.,switched=-1.;Ys observe(Yv,Za Xp Yb dif=0,add=0,dist=0 Qe Ja=Xz,v=k==Hs?N:Z2[W0;Zt&Qp=known[u][v/64],h=Qa(v&63);dif+=v!=Q5[u];add+=!(Qp&h);Qp|=h;dist+=Y0 12,abs(place[u]-k));place[u]=k;Q5[u]=v;Vi++periods==1)Zd;Za z=dif+.03*N;turn+=.2*(Za(dif)/N-turn);nov+=.2*(add/z-nov)Vn movement=Vx dist/(9.*z)-(1.23-.46*Xp),-.55,.55);response=exp(0.5625*movement)Vn detect=nov;if(switched<0&&Xp<origin&&Xp>=.18&&detect<0.07){switched=Xp;origin=Xp;}}}Ks;Yq Pivot{Zc mode=1,extent=12,outer=5;Zc every=2048,bias=5;Za heat=.35,Xx=.28;Yq Option{ll Xb;Za Wd;Zc cut,Ky,risk,Xo;};Yq List{Option a[16]Xa n,edge;Ys put(Option q Yb j=n++;Y4 j&&a[j-1].Wd<q.Wd)a[j]=a[j-1],--j;a[j]=q;}};Yq Pick{V7 m;Zc mid=0,Xo=0;Za Xn=0,Wd=0;};Vd jitter(Za amp,Zv seed,Zc u,W2 amp*shock[((seed^Zv(u*509+v))*0x9e3779b9u)Hq];}Yt choose(Yv,Zh Zn&w,Zc h,Ul,Za Jn,Za scatter,Zv seed,Pick&ans){List X1[41],Xf[41]Xa sizes[2]={};Vh Wf=Yg*Jk;Zh Yt clean=Qsum+s.G>=1.;V9 f=Z2[h-1],t=Z2[h];Zv base=Zl[f][t]Vp X2=0;X2<2;X2++Yb n=X2?N-h:h;Z3 groups=X2?Xf:X1;Zb Q6=0;Q6<=Y0 n-1,extent);Q6++Yb i=X2?h+Q6:h-Q6;Zc u=X2
?Uq]:Uq-1]Zq Wz(u,h-1+X2)>8||(!Q6&&mode==2))Zf Z3&q=groups[sizes[X2]];q.n=0;q.edge=u Zq!Q6)q.put({0,0,h,0,0,0});Y5 Zb Wo=1;Wo<=Y0 n-Q6,outer);Wo++Yb c=X2?i+Wo:i-Wo;V7 m;V5=X2?h:c;Je=i;V3=(X2?c:h)-1 Zq!Y1,m))Xh Zc Xo=w.Vl(s,m,w.Vw(m),[]Wi{Yc})Zq Xo==w.X7 Xt p=c?Z2[c-1]:N,d=c<N?Z2[c]:N;Zv old=Zl[p][d]+Zl[Uq-1]][Uq]];Zv fresh=X2?Zl[p][t]+Zl[Uq-1]][d]:Zl[p][Uq]]+Zl[f][d]Xa g=Zc(fresh&Xk-Zc(old&Xk,r=Zc(fresh Ji-Zc(old Ji;ll money=(Yn[V3+1]-Yn Ht*(Yw[i]-Yw[V5])-(Yw[V3+1]-Yw Ht*(Yn[i]-Yn[V5]);q.put({money,g*Wf-r*Kk-money*Z0*Xw-Xo*Zw,c,g,r,Xo});Vi q.n)++sizes[X2];}}Y9<sizes[0];a++)Zb Hi<sizes[1];b++){Z3&x=X1[a];Z3&y=Xf[b]Xa u=x.edge,v=y.edge Zq(u==f&&v==t)||(mode==3&&u!=f&&v!=t))Zf Zv e=Zl[Wa Xa g=Zc(e&Xk-Zc(base&Xk,r=Zc(e Ji-Zc(base Ji Vn center=g*Wf-r*Kk+Jn;Za noise=jitter(scatter,seed,J8 Vn Qx-1.e-12;Z8<x.n;i++){Z3&l=x.a[i]Zq clean&&l.Wd+y.a[0].Wd<cutoff)Xh Yx<y.n;j++){Z3&z=y.a[j]Zq clean&&l.Wd+z.Wd<cutoff)Xh V7 m;V5=l.cut;V3=z.cut-1;Je=Kg+1;m.j=Vy;Jb=g+l.Ky+z.Ky;Jd=r+l.risk+z.risk;Kf=l.Xb+z.Xb;Zc Xo=l.Xo+z.Xo;Za d=Ub,1,Z0)-Zw*Xo;if(d+Jn<=0 Qc Vb=d+Jn+noise;if(Vb>ans.Wd)ans={m,h,Xo,d,Vb},Qx-1.e-12;}}}Zd ans.mid!=0;}Yd apply(Kq,Zh Pick&ans){Z3&m=ans.m;Zc h=ans.mid;Z3 b=Z2.Yl Zq Je<h)rotate(b+V5,b+Je,b+h)Zq m.j>h)rotate(b+h,b+m.j,b+V3+1);s.W5(V5,V3);s.W4;w.update(s,m,ans.Xo);}Yt drive(Kq,RNG&r,Za U2,Ul Yb h=1+Ux(Hs)Zq Wr&&Ux(8)<bias)h=Y0 Hs,Yi[BADA[Ux(Wr)]]+1);Pick a;Zv seed=J9 Zq!choose(s,w,h,Z0,Zw,coins[seed&4095]/U2,heat/U2,seed,a))Yc apply(s,w,a)Zq!w.Vb)Ym Yp}};Yd refreshValues(Yv){Y9<N;++a){BESTV[a]=-1e9;Zb c:X6[a])BESTV[a]=Xi BESTV[a],sv(a,c)*Yg Us(a,c)-gammaX*bid[c]);}}Yd mirror(Kq,Zv Zr){mirrored=!mirrored;Qg(O,PIN);Qg(Wk,succ);Qg(ANC_BS,DESC_BS);reverse(topo.Yl,topo.Qj);X3 Yb l=lo[i];lo[i]=Hs-hi[i];hi[i]=Hs-l;data0[i]={Zc(O Ht,Hy};Qg(res[i],bid Ht;xc[i]=0;Yx<i;j++){Qg(SR[i*N+j],SR[j*N+i]);Qg(merit[Uk,merit[j]Ht;Qg(tax[Uk,tax[j]Ht;Qg(Xe[Uk,Xe[j]Ht;Qg(dead[Uk,dead[j]Ht;}}Zb t=0;t<Qk;t++Yb a Z5;Uo(a,N,-1);Yf Yb Qw[t]Zq v>=0)a[v]=u;}Ye Y3.Yr[u][t]=a[u];}Y3.indexRows();Z3 flip=[&](Zo&x){reverse(x.p.Yl,x.p.Qj);x.W5(0,Hs);};Qg(V1,Uh)Zq U6.Hw){Survival tmp{};tmp.Hw=U6.Hw;Uo(tmp.X0,N,-1)Kr Yb b=U6.X0[a]Zq b>=0)tmp.X0[b]=a,tmp.n[b]=U6.n[a];}U6=tmp;Vi Ks.periods Yb old Z5;Uo(old,N,N)Kr){old[Ks.Q5[a]]=a;Ks.place[a]=Hs-Ks.place[a];}copy_n(old,N,Ks.Q5)Kr){Ks.known[a][N/64]&=~(Qa(N%64))Vp Hi<a;b++){Z3&x=Ks.known[a][b/64];Z3&y=Ks.known[b][a/64]Zq((x>>(b%64))^(y>>(a%64)))&1)x^=Qa(b%64),y^=Qa(a%64);}}}flip(s);flip(Wl);w.Wu s)Qe)w.Y6[W0=w.Y6[k]+w.D[k];Z8<Ha;i++)reverse(net.p[i],net.p[i]+N)Xa lower Z5,upper Z5;Yf Yb a=Jf,b=Wp Vp v:Wk[u])a=Xi a,Vy+1);Vk[u])b=Y0 b,Vy-1);lower[u]=a;upper[u]=b;}Vh local=.77,dis=.9,Xb=.91;Ye V6(Xe[Wa>-100. Yb i=Kg,j=Vy;Z3 penalty=Xl a,Zc k,Zc d Yb Qo=k-(d<k)Vn charge=Za((Yn[k]-Yn[d])*PIN[a]-(Yw[k]-Yw[d])*O[a])*Xw;Zc Jl=Xi 0,Xi lower[a]-Qo,Qo-upper[a]));Zd Xb*Vx charge,-.4*scal,2.*scal)+dis*scal*Y0 1.,.24*Jl);}Vn fee=Y0 penalty(u,j,i),penalty(v,i+1,j))Xa low=Xi Jf,Vz-1),Qh=Y0 Wp,Vo-1)Zq low<=Qh Yb x=Vx(i+j)/2,low,Qh)Xa y=Vx i,low,Qh),z=Vx j-1,low,Qh);Z3 meet=Xl h){Zd penalty(u,h+(i<h),i)+penalty(v,h+1+(j<=h),j);};fee=Y0{fee,meet(x),meet(y),meet(z)});}Xe[Wa=sv(J8*Yg-.002*rv(J8-.075*tax[Wa-local*(fee+scal*.55*abs(i-j)/N);}Jj;Ju;}Ze V2 archEvery=32,archLen=5;Ze constexpr Za archStart=.29,archHeat=1.3;J5 arch(Kq,RNG&r,Za U2,Ul Ja=Ux(N)Zq Wr&&Ux(3)==0)u=BADA[Ux(Wr)]Xa v=tableQ[u][Ux(32)]Vq;if(Ux(3)==0&&nr[u]){v=u;u=invQ[v][Ux(Y0 nr[v]
,5))]Wm b=Kg+1,c=Vy Zq b+2>c)Yc Zc l=Y0 b,1+Ux(archLen)),q=Y0 N-c,1+Ux(archLen))Zq Ux(2))l=Uh[u]Zq Ux(2))q=V1[v]Xa a=b-l,d=c+q;if(a<0||d>N)Yc Zc lo0=Xi{b+1,Jf-4,Vz-5}),hi0=Y0{c-1,Wp+6,Vo+5})Zq hi0<lo0)Yc ll L=Um,R=Yn[d]-Yn[c],P=Ut,Q=Yw[d]-Yw[c]Xa V4[d-1],i=a?Z2[a-1]:N,j=d==N?N:Z2[d],f=Z2[b],t=Z2[c-1];Zv add=Zl[i][f]+Zl[t][j]+Zl[Wa;Zv sub=Zl[i][x]+Zl[u][f]+Zl[t][v]+Zl[y][j]Vn temp=archHeat/U2;Za Z4=0;Pivot::Pick ans;Zb h=lo0;h<=hi0;h++Yb k=Z2[h-1],z=Z2[h];Zv A=add+Zl[k][x]+Zl[y][z],B0=sub+Zl[k][z];V7 m;V5=a;Je=b;m.j=c;V3=d-1;Jb=Zc(A&Xk-Zc(B0&Xk;Jd=Zc(A Ji-Zc(B0 Ji;Kf=(Yn[h]-Yn[b])*P-(Yw[h]-Yw[b])*L+(Yw[c]-Yw[h])*R-(Yn[c]-Yn[h])*Q;Za Kx=coins[J9&4095]*temp;Za raw=Jb*Yg*Jk-Jd*2.e-6-Kf*Z0*Xw+Kx;if(raw+Zw*w.Vw(m)<=Z4)Zf V7 p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;Z3 no=[]Wi{Yc}Xa X1=w.Vl(s,p,w.Vw(p),no)Zq X1==w.X7 Xt Xf=w.Vl(s,p2,w.Vw(p2),no)Zq Xf==w.X7 Qc Xo=Ub,1,Z0)+Kx-Zw*(X1+Xf)Zq Xo<=Z4||!Y1,p)||!Y1,p2))Zf Z4=Xo;ans={m,h,X1+Xf,Xo,Xo};Vi!ans.mid)Yc Pivot::apply(s,w,ans)Zq!w.Vb)Ym Yp}Yq Drift{J0 lag[32]Z5;Zc at=0;Za ema=-1;Za observe(Yv,Zc n,Za goal,Zc Kj,Za target,Za Q1 Yb different=0,index=at++%n;X3 Ja=Uq],v=Ue(i+1);different+=lag[index][u]!=v;lag[index][u]=v;Vi at<=n)Zd 1.;Za ratio=(different+.05*N)/(Kj+.05*N)Vn ref=(N*(1.-exp(-target*8192*n*.46/N))+.05*N)/(goal+.05*N)Vn rel=Vx ratio/ref,.35,2.5)Zq ema<0)ema=rel;ema+=.17*(rel-ema);Zd pow(ema,Q1);}}drift;Yd anneal(Zk,X8,Za Zz,Za heat=Ug,Za mu0=0.0 Y7 heat>.5&&N>=50)Kw(Qm+s.G));Vh curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;V9 mode=1,Yz=4,bias=6;Vh factor=2.09,initprice=0.71,pEnd=0.747;scan=2;term=.6;Za qq=1./QG_EST;Jm=29000/(qq*100+.002);W3){xc[i]=0;Yx<N;++j)merit[Uk=Zc(Jm*(qq*sv(i,j)-.002*rv(i,j)));}Jm*=Xw;Vh live=0.874,kept=1.4,rho=.27,Ku=.05;Za ema=-1;Zc hist Z5;X3)hist[Uq]]=Ue(i+1);V9 chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Za&d:shock Ww u=(Zs(1048576)+.5)/1048576.;d=-log(-log(u));}weightR=.9;limitR=.5;pruneR=.7;scal=Un;layers=7;recovery=2.18;nextK=30;stepK=5;origin=.34;Vh grantW=0.76,gateW=1,radiusW=1.5;V9 freq=8;caution=.6;timeoutR=17;Vh lose=2.52;invK=stepK;if(invK&&N>=50)Ur Vn Xp=0;Vh ramp=lose*1.875,pivot=.018;V9 liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Z8<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP=5;conf=1.5;Q2=.06;rent=.05;Zh Yt adapt=N>=20,Xq=heat>0.5;if(Xq){Qk=Y3.slot=0;Uo(V1,N,1);Uo(Uh,N,1);}Za Vf=0.001+38.0*Y0 0.01,Yg)Vn T0=adapt?Vf*(Xq?0.38:0.135):heat*estimateT0(s,Va,1)Vn Tend=adapt?Vf*0.055:T0*1e-4;Za U2=Ug/T0,adj=0.0;long X0=0;Za Xx=Zu,invDur=Ug/Xi 1e-9,Zz-Xx);Ym long Uv=0,Vc=0;Zn Qr;Zo peak;Za Qh=-Z9;Zc arcs=0 Zj Zh Z3&Qp:succ)arcs+=Zc(Qp Yk);Zh Zv Zr=N<50?0u:(4*arcs<N?6:13);V9 fq=15-mode;if(Zr)initQ(Zr);Yt soft=Hb&&s.Xb<=B;if(soft){Uo(Qr.U4,N,4);Qr.Wu s);Qr.U3=K6 Ye if(Jf||Wp!=Hs)Qr.U3=Zp}Za control=Ug;Zc Wg=0;Vh extra=(Hb)?initialExtraPrice(s):0.0;Za Zw=0.0,Z0=Ug;Z3 closeWindows=[&](){soft=Zp if(!Hc)Zd;Z3 p=Qz(Z2)Zq X4(p)&&Uu<=B)s.Wu p);Y5 s=Wl;Hc=0;Ym}Vn nextMerge=.625;Za reflect=.45;constexpr Za sens=.92,goalTune=1.1,startLag=.28;V2 tau=15;Ze Pivot dual;RNG pivotRng(Va.s^0xabb195c18ULL)Zj;;Vc++Y7(Vc&255)==0 Ww t=Zu;tick=1+timeoutR+Zc(Vc>>10)Zq t>Zz)Xh Za Ud=(t-Xx)*invDur;Xp=Ud;if(soft&&Ud>=reflect&&Ud<.956&&!(Vc&16383)){reflect+=.25;mirror(s,Qr,Zr);Qh=-1e20;Z3 invert=[](Z3 Qp Yb Q5 Z5;Uo(Q5,N,-1);X3)if(Qp[i]>=0)Q5[Qp[i]]=i;copy_n(Q5,N,Qp);};invert(hist);Yj<Y0 tau,drift.at);k++)invert(drift.lag[k])
;Vi soft&&Ud>=archStart&&!(Vc&(archEvery-1)))Yx<Xi 1,256/archEvery);j++)Uv+=arch(s,Qr,Va,U2,Z0,Zw)Zq soft&&dual.mode&&Ud>=dual.Xx&&Ud<.982&&!(Vc&(dual.every-1))&&dual.drive(s,Qr,pivotRng,U2,Z0,Zw))++Uv;if(Hb&&Ud>=.08+U6.Hw*.15)U6.update(s)Zq Hb&&!(Vc&16383))Ks.observe(s,Ud)Zq Hb Y7!Ha&&Ud>=net.Yr){Kw(Yg);Jj;}net.save(s,Ud);Vi Hb&&Ud>=nextMerge&&Ud<.975&&!Uz){nextMerge+=.085;Zo b=Wl;Za f=U1;net.solve(b,Zz,Xi 0,Ha-960))Zq U1>f+Wb&&U1-s.F()+Zw*Hc>(Z0-1)*(Wl.Xb-s.Xb)*Xw){s=Wl;if(soft){Hc=0;Qr.Wu s);}}Vi N>=20&&(Vc&16383)==0 Y7!Vc||(Vc&Ve==0)Ju;Vi Zr Y7(Vc&8191)==0)updateCoalitions(s,Va)Zq Xq&&(Vc&4095)==0 Ww f=s.F()Zq f>Qh){peak=s;Qh=f;Vi(Vc&Ve==0){Y3.save(peak);Qh=-Z9;}Vi(Vc&511)==0 Ja=Jc Vc>>8)%N);rerank(s,u);rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,Zr);fillQ((u+1)%N,Zr);Vi Xq)Z0=Ug+initprice*extra*Xi 0.0,Ug-Ud/pEnd);Vj mu0>0.0)Z0=Ug+mu0*Xi 0.0,Ug-1.2*Ud);Vi soft Ww u=Ud/stopsoft;if(u>=Ug)closeWindows();Y5{if(Vc&&!Hc)++Wg;if(Vc&&(Vc&8191)==0){control=Vx control*exp(.10*(CH*.18-Wg/32.0)),.04,4.0);Wg=0 Zq!Qr.U3&&(Vc Vq)==0)Qr.adjust(s);}Zw=Vf*.075*.25*control*pow(2.0/.075,u*u);}Vi adapt&&Vc&&(Vc&8191)==0 Ww rate=(Uv-X0)/8192.0;Za decay=Zr&&Xq?fade:0.01;Za target=factor*(Zr?1.2:Ug)*(Xq?0.019:0.003)*pow(decay,Ud*(1+curve*(1-Ud))*cooldown)Xa changes=0;X3 Yb&h=hist[Uq]],v=Ue(i+1);changes+=h!=v;h=v;}Za goal=N*(1-exp(-kept*target*8192/N))Vn ratio=changes/(goal+.02)Zq Hb){ratio*=Ks.response;if(Ud>=startLag)ratio*=goalTune*drift.observe(s,tau,goal,changes,target,sens);Vi ema<0)ema=ratio;ema+=(ratio-ema)*rho;Za step=Vx-Ku*log(.025+live*ema+(1-live)*rate/(target+1e-6)),-.06,.06);adj=Vx adj+step,-1.8,Ug);X0=Uv;}U2=Ug/(T0*pow(Tend/T0,Ud)*exp(adj));}extension=recovery/U2;V7 m;Za We=-1;if(Zr&&Vc%GRate==0 Y7!heatBath(Jt,U2,Z0,soft?Zw:0,We))Zf}Vj Zr&&(Va.s>>60)<(Zv)mode Y7!((Va.s&7)?braid(Jt,Yz,bias):four(Jt,Yz,bias)))Zf}Vj Zr&&Jc Va.s>>60))<mode+fq Y7 Wi(Va.s>>48&15)<chance Y7!fan(Jt,U2,Z0,Zw*Y0 10,Hc),We))Zf}Vj!quick(Jt))Zf}Vj!propose(Jt,Zr)Qc d=Ub,1,Z0)Zq soft Yb old=Qr.Vw(m)Vn Jn=Hp;Z3 rescue=[&](Za bump Y7 Xv||Xp<pivot)Zd;Za grant=Jn*(lose+Xp*Xp*ramp)Zq Xp>=origin+.01&&d+grant<=bump&&Jc Va.s>>34)&15)<freq Y7 d+grant+radiusW*scal<=bump)Zd;Z3 loss=[&]Y2{if(a<0||b>=N)Zd 0.;Zc V4[b];Zi e=Zl[x][y];Zd res[x]+bid[y]-(e&Xk*Jk*Yg+(e Ji*Kk;}Vn opt=Xi{loss(V5-1,Je),loss(V3,V5),loss(Je-1,V3+1)});grant=gateW*grant+grantW*opt;Vi d+grant>bump&&Y1,m)){W6=Xp>=origin?layers:0;if(chainStep(s,Qr,m,d+Jn,Z0,Zw,W6)){++Uv Zq!Hc)Ym}}}Zq d+Jn+Zw*old<=0){rescue(0);Zf}Z3 U5=Xl x){Zd d+Jn<=Zw*x;}Xa Xo=Qr.Vl(s,m,old,U5)Zq Xo==Zn::X7||U5(Xo)Y7!Xv&&Xp>=pivot Yb z0=Z2[V5],z1=Z2[Je]Xa pay=Qr.U3?0:Qr.Xe[V5]*Qr.Xc(z0,V5+V3+1-Je)+Qr.Xe[Je]*Qr.Xc(z1,V5);rescue(Zw*(pay-old));}Zf Vi!(Xv==2?fourPrec(W1:Xv?Kv(W1:Y1,m))Y7!Xv&&Zc(Va.s>>50&15)<liftR&&lift(s,m,Qr,Jn,Z0,Zw,Va)){Uv++Zq!Hc)Ym}Zf Vi!Xv)turn(s,Qr,m,Xo);Y5{Vr;Qr.update(s,m,Xo);}}Y5{if(d<0&&d+(Hp)<=0)Zf if(!Q3(W1)Zf Vr;}Uv++Zq!Hc&&(d>0||soft||Z0!=Ug)&&s.Xb<=B)Ym}closeWindows();Ym Wr=0;}Ze uint16_t J1 Z5 Z5;Vg Vm=0;Yd buildNetEdges(Y7!Ha){Vm=0;Zd;}W3)memset(J1[i],0,sizeof(uint16_t)*N)Vp r=0;r<Ha;++r){Zh X5*Qp=net.p[r];Yj+1<He)J1[Qp[k]][Qp[W0]++;}Vm=Ha;}Z6 Za J2 Y2{if(a<0||b<0||a>=N||b>=N||!Vm)Zd 0.0;Zd Y0 Ug,Za(J1[a][b])/Vm);}Yq Band{using U64=Zt;Yq Ke{U64 a,b;Ke operator&(Ke x)J7{a&x.a,b&x.b};}Ke operator|(Ke x)J7{a|x.a,b|x.b};}Ys mark(Zc k){(k<64?a:b)|=Qa(k&63);}Ys del(Zc k){(k<64?a:b)&=~(Qa(k&63))Wm Wt()J7 a?Xm(a):64+Xm
(b)Wm pop(Y7 a Yb i=Xm(a);a&=a-1;Zd i Wm i=Xm(b)+64;b&=b-1;Zd i;}Yt has(Zc k)J7((k<64?a:b)>>(k&63))&1 Wm Yu()J7 __builtin_popcountll(a)+__builtin_popcountll(b);}operator Yt()J7 a||b;}};Ze Ke Y6(Zc i){Zd{i<64?(Qa i)-1:K7,i<=64?0ULL:(Qa(i-64))-1};}Ze V2 M=128,H=1<<16,W=1024,K=24;Yq Job{Zc at,to,early,late,Q4,X0,Wo,Zz;ll o,p;Ke Wk,pref;};Yq Line{Ke rem,due;Zc tm,X0;Zv hash;Za Xn;};Yq Ed{Za raw,f;Zv code;Zc src;J0 J3;};Yq Back{J0 father,J3;}Xa Yz=244,degree=15,Jo=112,cap=6;Za W7=1.;Za fee=0.188,noise=.044,alpha0=.24,disp=.12;Zc cutbin[W*(K+8)]Vn margin=.11,bins=126;Za noise0[4096]Vn wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Z5={}Xa tries=5,land=2;Za breadth=1.04,capRange=.6,wide=1.4;Hh>select(Yv,X8 Yb n=Y0{N,126,Jo/2+Zs(Jo)})Zq Qd>=chance Yb Xx=Zs(N-n+1)Zq Zs(5)==0)Xx=Zs(2)?0:N-n;Uo(brk,N,1);Zd{Xx,Xx+n}Wm Yu=Y0 land,(n+10)/11)Vn K0=Un,cash Z5,Kd Z5;Zc Kl Z5,center[2]Xa X1=N,Xf=0;Zb i=1;i<N;i++Yb a=Uq-1],b=Uq]Vn ev=sv(Ql*Yg-.002*rv(Ql;cash[i]=(ev-grip*(res[a]+bid[b]))/K0+mix*(Vm?J2(Ql:U6.strength(Ql);Kl[i-1]=i;}cash[0]=.5;Za g=1.e6;Zc Wt=Zs(N),Xu=Zs(N)Vp r=0;r<tries;r++Yb i=1+Zs(Hs),a=Uq-1]Xa num=Y0 Jy[a],14)Zq!num Xt u=X6[a][Zs(num)]Xa j=Kg Zq!j||abs(j-i)<n/6||abs(j-i)>capRange*N Qc b=cash[i]+cash[j]+(res[a]+bid[u]-sv(a,u)*Yg+.002*rv(a,u))/K0;if(b<g)Wt=i,Xu=j,g=b;}center[0]=Wt;center[1]=Xu;Za fuzz=wobble*(.5+Qd)Vn w=wide*Y0 N,Xi n,Zc(n*(1+Qd))))Vp i=1;i<N;++i Yb d=N;Yx<Yu;j++)d=Y0 d,abs(i-center[j]))Vn z=(d*Yu-.42*n)/w;Za near=z;Kd[i]=near+breadth*cash[i]-fuzz*shock[X9 Vq];brk[i-1]=0;}Jz(Kl,Kl+n-1,Kl+Hs,[&]Y2{Zd Kd[a]<Kd[b];});Yj<n-1;k++Yb i=Kl[k];X1=Y0 i,X1);Xf=Xi i,Xf);brk[i-1]=1;}X1=Xi 0,X1-1);Xf=Y0 N,Xf+1)Zq X1<n/6)X1=0;if(N-Xf<n/6)Xf=N;Zd{X1,Xf}Wm K1=0,tab[H]={},loc[H],own Z5,Q7[M],Ui;Zv Wd[M]Vn Xn[M][M],share[M],Q2[M],Wf,K0;ll po[M],pp[M]Xa pi[M];Job J3[M];Ed pool[W*(K+8)];Line Xy[W],after[W];Back route[M][W];Band(){RNG gen(212733)Zj Z3&x:Wd)x=gen.Yr();}Za w Y2 Zh{Zi e=Zl[a][b];Zd(e&Xk*Wf-(e Ji*Kk;}Ys prepare(Yv,X8,Zc l,Zc r,Yt rev){K0=Un;Wf=Yg*Jk;Zc m=0;Uo(own,N,-1)Vp i=l;i<r;Yb j=i+1;Y4 j<r&&!brk[j-1])++j;Job&z=J3[m++];z.at=i;z.to=j;i=j;}Ui=m;if(rev)reverse(J3,J3+m);po[0]=pp[0]=pi[0]=0;Z8<m;i++){Z3&z=J3[i]Xa a=z.at,b=z.to;Zc low=0,Qh=N;Wj Ja=Xz;own[u]=i;low=Xi low,Jf-k+a);Qh=Y0 Qh,Wp-k+a);}z.Wo=b-a;z.early=rev?r-Qh-z.Wo:low-l;z.late=rev?r-low-z.Wo:Qh-l;z.o=Um;z.p=Ut Zq rev)Qg(z.o,z.p);z.Q4=Z2[rev?b-1:a];z.X0=Z2[rev?a:b-1];po[i+1]=po[i]+z.o;pp[i+1]=pp[i]+z.p;pi[i+1]=pi[i]+z.Wo;Q7[i]=i;}sort(Q7,Q7+m,Xl i,Zc j){Zd J3[i].late<J3[j].late;});Z8<m;i++)J3[Q7[i]].Zz=i;Zc Vw=l?Z2[l-1]:N,Yr=r<N?Z2[r]:N;J3[m].X0=rev?Yr:Vw;J3[m].Q4=rev?Vw:Yr;Z3 arc=[&]Y2{Zd rev?w(b,a):w(Ql;};Y9<=m;a++Ja=J3[a].X0,b=a==m?0:a+1,v=J3[b].Q4;Za z=arc(J8;Q2[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(rev?bid[u]-res[v]:res[u]-bid[v]))+alpha0*(rev?bid[u]:res[u]));}Z8<=m;i++){Job&d=J3[i];d.pref={};d.Wk={}Zq i<m)V8=d.at;k<d.to;k++Hx=Xz Vp a:(rev?succ[v]:Wk[v])Hr own[a]>=0&&own[a]!=i)d.Wk.mark(own[a]);}Za Qf[K]Xa nn=0,ind[K]Xa k=i==m?0:i+1;Yx<=m;j++Ww Vl=arc(d.X0,J3[j].Q4)-Q2[j]+share[j?j-1:m]-share[i];Xn[Uk=Vl/K0;if(Vm&&j!=m&&j!=i&&j!=k Ww ns=rev?J2(J3[j].Q4,d.X0):J2(d.X0,J3[j].Q4)Zq ns>0.01)Vl+=0.12*K0*ns;Vi j==m||j==i||j==k Qc z=Vl-disp*K0*(.014*abs(pi[k]-pi[j])+.2*Y0 4,Xi{0,J3[j].early-pi[k],pi[k]-J3[j].late})))Zq nn==degree&&Qf[nn-1]>=z Xt t=Y0 nn,degree-1);Y4 t&&Qf[t-1]<z)Qf[t]=Qf[t-1],ind[t]=ind[t-1],--t;Qf[t]=z;ind[t]=j;nn=Y0 nn+1,degree);}Yx<nn;j++)d.pref.mark
(ind[j]);}}Ys scan(Zk,X8,Zc l,Zc r,Yt rev,Za stop){prepare(s,Va,l,r,rev)Xa m=Ui;Line*x=Xy,*y=after;x[0]={Y6(m),Y6(m),0,m,0,0}Xa n=1,Z4=-1,ix=0;Za Qh=1.e-12,low=-1.;Zc owner=0,id0=-1;Za ev=fee*K0*(.4+1.2*Qd),eta=noise*K0*1.7*Qd Vn inv=W7*Xw/K0;ev/=K0;eta/=K0;Z8<4096;i++)noise0[i]=eta*shock[X9 Vq];Yj<m&&n;k++Y7!(k&3)&&Zu>stop)Xh Zc num=0;K1++Xa counts[256]={}Vn floor=low-margin;Ke suffix={~Y6(k+1).a&Y6(m).a,~Y6(k+1).b&Y6(m).b};Yx<n;j++){Z3&t=x[j];Ke a=t.rem;Zc w=Q7[t.due.Wt()],expires=J3[w].late,at=t.tm;if(expires<at Xt v=t.X0;Ke heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Xa gaps=heads.Yu();Ke Km=(heads|J3[v].pref)&a;Zc base=heads.Wt()Zq base+1<m&&a.has(base+1))Km.mark(base+1)Zq expires==at)Km={},Km.mark(w);Y4 Km Yb i=Km.pop();Z3&z=J3[i]Zq z.early>at||z.late<at||(i!=w&&expires<at+z.Wo)||(z.Wk&a)Xt g=gaps+Zc(i&&a.has(i-1))+Zc(a.has(i+1))-1;if(g>cap)Zf ll C=0;if(i!=base){Ke b=a&Y6(i);Y4 b Ja=b.Wt()Xa e;if(u<64){U64 Qy=(~b.a)&(K7<<u)Zq Qy){e=Xm(Qy);b.a&=(K7<<e);}Y5{e=64;b.a=0;}}Y5{U64 Qy=(~b.b)&(K7<<(u-64));e=64+Xm(Qy);b.b&=(K7<<(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Za d=t.Xn+Xn[v][i]-C*inv;Ke tail=a;tail.del(i)Zq tail.a==suffix.a&&tail.b==suffix.b Ww Xb=d+Xn[i][W0 Zq Xb>Qh)Qh=Xb,Z4=k,owner=j,id0=i;}Zv h=t.hash^Wd[i]Xa b=(h+Wd[i]*13585u)Hq;Za fit=d-ev*g+noise0[X9&4095]Zq fit<floor&&n>Yz/2&&h!=0 Xt e;if(tab[b]==K1&&pool[loc[b]].code==h&&pool[loc[b]].J3==i){e=loc[b]Zq d<=pool[e].raw)Zf counts[cutbin[e]]--;}Y5 tab[b]=K1,loc[b]=e=num++Xa bin=84+Zc(Vx(fit-low)*bins,-84.,171.));counts[bin]++;cutbin[e]=bin;pool[e]={d,fit,h,j,(J0)i};}}Zc cap=Yz,K2=255;Y4 K2>0&&cap>counts[K2])cap-=counts[K2--]Zq num>=Yz)low+=(K2-84)/bins;Y5 low=Xi-2.5,low-.2);n=0;Y9<num&&n<Yz;a++Yb b=cutbin[a]Zq b<K2||(b==K2&&--cap<0)Xt j=n++;Z3&c=pool[a]Xa i=c.J3;Z3&z=J3[i];Z3&t=y[j];t=x[c.src];route[k][j]={(J0)c.src,(J0)i};t.Xn=c.raw;t.rem.del(i);t.due.del(z.Zz);t.tm+=z.Wo;t.X0=i;t.hash=c.code;}Qg(x,y);Vi Z4>=0 Yb ids[M];ids[Z4]=id0;ix=owner;V8=Z4-1;k>=0;k--){Z3 z=route[k][ix];ids[k]=z.J3;ix=z.father;}Z3 p=Z2;Zc a=rev?r-pi[Z4+1]:l;Yj<=Z4;k++){Z3&z=J3[ids[rev?Z4-k:k]]Vp j=z.at;j<z.to;j++)p[a++]=Z2[j];Vi!X4(p))Zd;if(Uu>B)W7=Y0 32.,W7*1.35);Y5{W7=Xi 1.,W7*.91)Zq scoreF(p)>s.F()+1.e-12)s.Wu p),Ym}}}Ys apply(Zk,X8,Za stop){Y4 Zu<stop){Z3[l,r]=select(s,Va)Xa a=r-l;scan(s,Va,l,l+a,Zs(2),stop);}}};Yd polish(Zk,Za Zz){Z7>firstSucc(N),lastPred(N);Yt K3=K6 Y4 K3&&Zu<Zz){K3=Zp Y9<N&&Zu<Zz;a++)Zb Wo=1;Wo<=4;Wo++)Zb dir=0;dir<2;dir++)Zb d=1;d<N;d++){V7 m;Xv=0;if(dir==0){V5=a;Je=a+Wo;V3=Je+d-1;}Y5{Je=a;V3=a+Wo-1;V5=a-d;Vi V5<0||V3>=N||Je>V3)Xh Wn Zq Ub,1)>Wb&&Q3(W1){Vr;K3=K6}Vi Zu>=Zz)Xh W3 Yb fs=N,lp=-1;Vk[Uq]])fs=Y0 fs,Vy)Vp u:Wk[Uq]])lp=Xi lp,Kg);firstSucc[i]=fs;lastPred[i]=lp;}Y9+2<N&&Zu<Zz;++a Yb x=Z2[a],cMax=Y0{Hs,hi[x],firstSucc[a]-1})Vp c=a+2;c<=cMax;++c Yb y=Z2[c]Zq lo[y]>a||lastPred[c]>=a)Zf V7 m{};Xv=1;V5=a;Je=-1;V3=c;deltaSwap(W1 Zq Ub,1)>Wb&&feasibleSwap(W1){Vr;K3=K6 Xh}}}}Ym}Yd Qi(Zo&W8,Qt&Wc){Zo W9;W9.Wu Wc);Yt improves=W8.Xb>B?W9.Xb<W8.Xb:W9.Xb<=B&&W9.F()>W8.F()+Wb;if(improves&&X4(Wc)){W8=std::move(W9);Yy(W8);}}Yd mergeChains(Zk,X8,Zc X1,Zc Xf,Za K4){Yq Chain{Z7>jobs,required;Zg<ll>U7{0};}Uj[2];Z7>color(N,-1),Qf(N,0)Xa X2=0;V9 run=1+Zs(6)Vp k=X1;k<Xf;Yb stop=Y0 Xf,k+1+Zs(run))Zj;k<stop;++k Hx=Xz;Chain&c=Uj[X2];color[v]=X2;c Qb.Kp;Qf[v]=Zc(c Qb Yk);c.U7.Zm c.U7.K8+Jg);}X2^=1;Vi Uj[1]Qb.Xr)Zd;Zb d=0;d<2;++d)Zb v:Uj[d]Qb Yb need=0;Vs)if(color[u]==1-d)need=Xi need,Qf[u]);
Uj[d].required.Zm need);}V9 n0=Uj[0]Qb Yk,n1=Uj[1]Qb Yk,stride=2*(n1+1);Vh Xj=-1e100;Zg<Za>dp((n0+1)*stride,Xj);Zg<Zv char>Qs(dp Yk,0);V9 Vw=Ue(X1-1),after=Ue(Xf);Vh gainWeight=Qm+s.G);Z3 arc=Xl u,W2 gainWeight*sv(J8 Us(J8;};dp[0]=dp[1]=0;Z8<=n0;++i)Yx<=n1;++j Yb U8=i*stride+2*j,k=X1+i+j;if(dp[U8]==Xj&&dp[U8+1]==Xj Xt prev0=i?Uj[0]Qb[i-1]:Vw,prev1=j?Uj[1]Qb[j-1]:Vw;ll ctx=L0+Yn[X1]+Uj[0].U7[i]+Uj[1].U7[j]Vp d=0;d<2;++d Yb h=d?j:i,other=d?i:j;Zh Chain&c=Uj[d]Zq h==Zc(c Qb Yk)||c.required[h]>other Xt v=c Qb[h]Zq k<Vz||k>Vo Qc f0=dp[U8]+arc(prev0,v),f1=dp[U8+1]+arc(prev1,v)Xa dest=d?U8+3:U8+stride;dp[dest]=Xi f0,f1)-K4*Za(ctx*Ua)/B;Qs[dest]=f1>f0;}}Zc i=n0,j=n1,off=i*stride+2*j;Zc d=dp[off+1]+arc(Uj[1]Qb.K8,after)>dp[off]+arc(Uj[0]Qb.K8,after);Z7>p=Z2;V8=Xf-1;k>=X1;--k Yb Q5=Qs[i*stride+2*j+d];Hd=d?Uj[1]Qb[--j]:Uj[0]Qb[--i];d=Q5;}Qi(s,p);}Yd K5(Zk,X8,Zc Yz,Zc maxRun,Za K4,Za Zz){Yq Unit{Zc begin,end,earliest,latest;ll U7,Z0;};Zg<Unit>Ui;Z7>owner(N);Y9<N;Yb b=Y0 N,a+1+Zs(maxRun));Unit u{a,b,0,N,Um,Ut}Vp h=a;h<b;++h Hx=Z2[h];owner[v]=Ui Yk;u.earliest=Xi u.earliest,Vz-(h-a));u.latest=Y0 u.latest,Vo-(h-a));}Ui.Zm u);a=b;}V9 n=Ui Yk;Yz=Y0 Yz,n);V9 masks=1<<(Yz-1),Jo=2*Yz,Ws=masks*Jo;Vh Xj=-1e100;Z7>needed(n*Yz,0)Vp Xy=0;Xy<n;++Xy)Zb t=0;t<Yz&&Xy+t<n;++t){Zh Unit&u=Ui[Xy+t]Vp h=u.begin;h<u.end;++h)Zb p:Wk[Z2[h]]Yb idx=owner[p]Zq idx>=Xy&&idx!=Xy+t)needed[Xy*Yz+t]|=1<<(idx-Xy);}}Vh Wf=Qm+s.G);Zg<Za>link(n*(4*Yz+1));Y9<n;++a)Zb b=Xi 0,a-2*Yz);b<Y0 n,a+2*Yz+1);++b Yb x=Z2[Ui[a].end-1],y=Z2[Ui[b].begin];link[a*(4*Yz+1)+2*Yz+b-a]=Wf*sv(x,y)Us(x,y);}Zg<Za>dp(Ws,Xj),Yr(Ws);Zg<Zv J0>back((n+1)*Ws);Z7>Yu(masks),advance(1<<Yz)Vp m=1;m<masks;++m)Yu[m]=Yu[m>>1]+(m&1)Vp m=1;m<(1<<Yz);++m)advance[m]=(m&1)?1+advance[m>>1]:0;dp[Yz-1]=0;Zb Q8=0;Q8<n;++Q8 Y7(Q8&7)==0&&Zu>=Zz)Zd;fill(Yr.Yl,Yr.Qj,Xj)Vp m=0;m<masks;++m Yb Xy=Q8-Yu[m]Zq Xy<0||Xy>=n Xt Q9=m<<1;if(n-Xy<Yz&&(Q9>>(n-Xy))Xt Qo=Ui[Xy].begin;ll ctx=L0+Yn[Qo]Vp Qy=Q9;Qy;Qy&=Qy-1){Zh Z3&u=Ui[Xy+Up(Qy)];Qo+=u.end-u.begin;ctx+=u.U7 Wm Jp=((1<<Y0 Yz,n-Xy))-1)&~Q9 Zj;Jp;Jp&=Jp-1 Yb t=Up(Jp),b=Xy+t Zq(needed[Xy*Yz+t]&~Q9)||Qo<Ui[b].earliest||Qo>Ui[b].latest Xt combined=Q9|(1<<t),Q6=advance[combined],dest=(combined>>(Q6+1))*Jo+Yz+t-Q6;Za Z4=Xj;Zc Q2=0;Zb z=0;z<Jo;++z Ww Kd=dp[m*Jo+z]Zq Kd==Xj Xt a=Xy+z-Yz;if(a>=0)Kd+=link[a*(4*Yz+1)+2*Yz+b-a]Zq Kd>Z4){Z4=Kd;Q2=m*Jo+z;}Vi Z4==Xj)Zf Z4-=K4*Za(ctx*Ui[b].Z0)/B;if(Z4>Yr[dest]){Yr[dest]=Z4;back[(Q8+1)*Ws+dest]=Q2;}}}dp.Qg(Yr)Wm z=max_element(dp.Yl,dp.Yl+Jo)-dp.Yl Zq dp[z]==Xj)Zd;Z7>p(N)Xa end=N;Zb Q8=n;Q8>0;--Q8 Yb Xy=Q8-Yu[z/Jo],idx=Xy+z%Jo-Yz;Zh Z3&u=Ui[idx];end-=u.end-u.begin;copy(Z2.Yl+u.begin,Z2.Yl+u.end,p.Yl+end);z=back[Q8*Ws+z];}Qi(s,p);}Yd exactBudget(Zk Y7 N>18||s.Xb<=B)Zd;V9 size=1<<N;Zg<ll>ctx(size,L0),Z4(size,B+1);Zg<Zv char>Qs(size);Z7>need(N,0);Wx)Zb p:Wk[v])need[v]|=1<<p;Z4[0]=0;Zb Vt=0;Vt<size;++Vt Y7 Vt)ctx[Vt]=ctx[Vt&(Vt-1)]+O[Up(Vt)]Zq Z4[Vt]>B Xt Qo=__builtin_popcount(Vt)Vp X1=(size-1)^Vt;X1;X1&=X1-1 Hx=Up(X1)Zq(need[v]&~Vt)||Qo<Vz||Qo>Vo)Zf ll Xb=Z4[Vt]+ctx[Vt]*Ua+Jg*POUT[v]Xa dest=Vt|(1<<v)Zq Xb<Z4[dest]){Z4[dest]=Xb;Qs[dest]=v;}}Vi Z4.K8<=B){Z7>p(N)Xa Vt=size-1;V8=Hs;k>=0;--k){Hd=Qs[Vt];Vt^=1<<Hd;}s.Wu p);Ym}}J5 smallSearch(Zk,Za Zz){Z7>Wc(N),need(N);Wx)Vs)need[v]|=1<<u;Zv visits=0;Yt stopped=Zp Z3 dfs=[&](Z3&&self,Zc k,Zc Vt,ll ctx,ll Xb,Za g,Za e)->Ys{if((++visits&4095)==0&&Zu>=Zz)stopped=K6 if(stopped||Xb>B)Zd;if(k==N Ww f=logq(g)-Za(Xb)/B-0.002*e;
if(f>U1){s.Wu Wc);Ym}Zd;}Wx Hr!(Vt&(1<<v))&&Vo<k)Zd;Wx Y7(Vt&(1<<v))||(need[v]&~Vt)||Vz>k Xt X0=k?Wc[k-1]:-1;Wc[k]=v;self(self,k+1,Vt|(1<<v),ctx+Jg,Xb+Ua*ctx+POUT[v]*Jg,g+sv(X0,v),e+rv(X0,v));}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;}Yd exactWindowDP(Zk,Za Zz Y7 Zu>=Zz)Zd;Zg<Z7>>C(N+1);Zg<ll>forcedO(N+1,L0)Xa maxC=0;Yj<=He){Wx Y7 Vo<k)forcedO[k]+=Jg;Vj Vz<k&&Vo>=k)C[k].Kp;}maxC=Xi maxC,Wi C[k]Yk)Zq maxC>20)Zd;}Zg<Z7>>bitOf(N+1,Z7>(N,-1));Yj<=He)Zb Hi<Wi C[k]Yk;++b)Hg[C[k][b]]=b;Z3 solveLinear=[&](Za Wf,Za Z0)->Z7>{Yq St{Zi Vt;X5 X0;Za Kd;Zc Qs;};Zg<Zg<pair<X5,X5>>>Kz(N+1);Zg<Zg<St>>lay(2);lay[0].Zm{0u,-1,0.0,-1});V2 HSIZE=1<<20,MAX_ST=24000;Zg<Zt>hkey(HSIZE,K7);Z7>hval(HSIZE,-1),touched;touched.reserve(16384);Yj<He Y7(k&7)==0&&Zu>=Zz)Zd{}Xa mustBitMask=0,Jq=-1;Z7>elig;Wx)if(Vz<=k&&Vo>=k){elig.Kp Zq Vo==k Y7 Hg[v]>=0)mustBitMask|=1<<Hg[v];Y5 Jq=v;}}Zc szK=Wi C[k]Yk,nextBit[22]Vp Hi<szK;++b)nextBit[b]=bitOf[W0[C[k][b]];Yq EI{Zc v,ob,nb;Zi preq;};Zg<EI>einf;Zb v:elig){Yt blk=Zp Zi preq=0;Vs Y7 Wp<k Xt bu=Hg[u]Zq bu>=0)preq|=1u<<bu;Y5{blk=K6 Xh}Vi!blk)einf.Zm{v,Hg[v],bitOf[W0[v],preq});}Z3&curL=lay[k&1];Z3&Jr=lay[!(k&1)];Jr.clear()Vp Qo:touched){hkey[Qo]=K7;hval[Qo]=-1;}touched.clear()Vp si=0;si<Wi curL Yk;++si){Zh St&st=curL[si];Zi missM=Ko mustBitMask&~st.Vt;Zc nMiss=__builtin_popcount(missM)+(Jq>=0?1:0)Zq nMiss>1)Zf ll ctx=forcedO[k];Zi mm=st.Vt,proj=0;Y4 mm Yb b=Up(mm);mm&=mm-1;ctx+=O[C[k][b]]Xa nb=nextBit[b]Zq nb>=0)proj|=1u<<nb;}for(Zh Z3&ei:einf Hx=ei.v;if(ei.ob>=0&&((st.Vt>>ei.ob)&1u))Zf if(nMiss==1 Y7 Jq>=0 Y7 v!=Jq)Zf}Vj ei.ob<0||!((missM>>ei.ob)&1u))Zf Vi(ei.preq&~st.Vt)!=0)Zf Zi nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Vn lk=st.X0>=0?(Wf*sv(st.X0,v)Us(st.X0,v)):0.0;Za nv=st.Kd+lk-Z0*Za(ctx*Ua+Jg*POUT[v])*Xw;Zt Wd=((Zt)nm<<10)|(Zt)(v+1)Xa h=Jc Wd*0x9e3779b97f4a7c15ULL)>>(64-20));Y4 hkey[h]!=K7&&hkey[h]!=Wd)h=(h+1)&(HSIZE-1)Zq hkey[h]==K7){hkey[h]=Wd;hval[h]=Wi Jr Yk;touched.Zm h);Jr.Zm{nm,(X5)v,nv,si});}Y5{Zc ix=hval[h]Zq nv>Jr[ix].Kd){Jr[ix].Kd=nv;Jr[ix].Qs=si;}}}Vi Jr.Xr)Zd{}Zq Jr Yk>MAX_ST){Jz(Jr.Yl,Jr.Yl+MAX_ST,Jr.Qj,[](Zh St&a,Zh St&b){Zd a.Kd>b.Kd;});Jr.U0(MAX_ST);}Kz[W0.reserve(Jr Yk)Zj Z3&v:Jr)Kz[W0.emplace_back(v.X0,v.Qs);}Z3&fin=lay[N&1]Zq fin.Xr)Zd{}Xa bi=0;Zb i=1;i<Wi fin Yk;++i)if(fin[i].Kd>fin[bi].Kd)bi=i;Z7>ord(N)Xa ci=bi;V8=N;k>=1;--k){ord[k-1]=Kz[k][ci].Wt;ci=Kz[k][ci].Xu;}Zd ord;}Vn Z0=Ug;Zb it=0;it<5&&Zu<Zz;++it Ww Wf=Qm+(Uz?s.G:Wl.G));Z3 p=solveLinear(Wf,Z0)Zq p.Xr)Xh ll c=Uu Vn prevBest=U1;Qi(s,p)Zq c>B)Z0=Y0 1e6,Z0*2.5+0.5);Vj Z0>Ug)Z0=Xi Ug,0.5*(Ug+Z0));Vj it>=1&&fabs(U1-prevBest)<Wb)Xh}}Zc main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Vh TL=atof(envs("ROUTE_TL","4.75"));RNG Va(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);readAll();N=Wi Xs;L0=Xs;B=Xs;Qv.U0(N);O.U0(N);PIN.U0(N);POUT.U0(N);Qsum=0;X3){Qv[i]=readReal();O[i]=Xs;PIN[i]=Xs;POUT[i]=Xs;Qsum+=Qv[i];anchorCost+=PIN[i]*L0+O[i]*POUT[i];}SR.assign(Zx)N*N,0)Ka<Zx)N*N;i++)SR[i]=Y0 readMilli(),100000u)Ka<Zx)N*N;i++)SR[i]|=Y0 readMilli(),1000u)<<17;Zc M=Wi Xs;succ.Wy,{});Wk.Wy,{})Vp e=0;e<M;e++Ja=Wi Xs-1,v=Wi Xs-1;succ[u].Kp;Wk[v].Zm u);}lo.U0(N);hi.U0(N);X3){lo[i]=Wi Xs-1;hi[i]=Wi Xs-1;}U=Qsum+100.0*(Hs);Xw=Ug/(Za)B;propagateWindows();X3)data0[i]={Zc(O Ht,Hy}Vn maxRowS=0 Kr Ww m=0;Zb Hi<N;b++)m=Xi m,sv(Ql);maxRowS+=m;}QG_EST=Xi Ug,Qsum+0.7*maxRowS);toll=.15;slotPrices();Kw(Ug/QG_EST);Uw;Zg<pair<string
,Z7>>>Q0;Z7>edf=Kn[](Zc,W2 Vv(v);})Zq edf.Xr||!X4(edf)){V0 none(N,0);edf.clear();edfFrom(none,0,&edf);}Q0.Zm{"edf",edf})Zq N>1)Q0.Zm{"sidney",Qz(sidneyOrder(Y0 TL*0.14,Zu+0.55)))})Zq N>1)Q0.Zm{"nn",Kn[](Zc X0,W2 X0<0?1e-9*Vv(v):wEdge(X0,v);})})Vn Qq=0;if(N>1&&N<=600)Q0.Zm{"cc",Qz(cycleCoverPath(Qq))})Zq N>10)jointSeeds(Q0,Va,TL*0.13);Zo Jh;Yt have=Zp Za bestSeedF=-Z9;ll U9=numeric_limits<ll>::Xi)Zj Z3&[name,p]:Q0 Y7!X4(p))Zf ll c=Uu Vn f=scoreF(p);Yt better=!have||(c<=B&&(U9>B||f>bestSeedF))||(c>B&&U9>B&&c<U9)Zq better){Jh.Wu p);have=K6 bestSeedF=f;U9=c;}Vi!have Y7!X4(edf))Zd 1;Jh.Wu edf);}Yy(Jh);Yt exact=N<=10&&smallSearch(Jh,TL*0.8)Zq N>=2&&!exact){exactBudget(Jh);exactWindowDP(Jh,Y0 TL*0.25,Zu+0.45))Zq Jh.Xb>B){K5(Jh,Va,7,1,1e10,TL*0.2)Vp pass=0;pass<8&&Jh.Xb>B&&Zu<TL*0.18;++pass)mergeChains(Jh,Va,0,N,1e6)Vp restart=0;Jh.Xb>B&&Zu<TL*0.96;++restart){Zo attempt=Jh;if(restart%3==1){Zh Z3&p=Q0[Zs(Q0 Yk)].Xu;if(X4(p))attempt.Wu p);}budgetPhase(attempt,Va,Y0 TL*0.96,Zu+TL*0.065))Zq attempt.Xb<Jh.Xb)Jh=std::move(attempt)Zq Jh.Xb>B)K5(Jh,Va,7,1+Zs(5),1e10,TL*0.96);}}Yy(Jh);{Zc mobility=0;W3)mobility+=hi[i]-lo[i]Vn cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;anneal(Jh,Va,TL*(N<50?.962:cutoff),.7);Jh=Uz?Jh:Wl;if(N>=50&&!Uz Ww tm=Zu Zq Ha)net.solve(Jh,Y0 TL*.945,tm+TL*0.05));buildNetEdges()Vn preBF=U1;Ze Band w;w.apply(Jh,Va,TL*.98)Zq Ha&&U1>preBF+Wb&&Zu<TL*.990){Jh=Wl;net.solve(Jh,Y0 TL*.992,Zu+TL*0.015),Xi 0,Ha-960));}}}Zo s=Uz?Jh:Wl;polish(s,TL*0.994)Zq!Uz&&Zu<TL){s=Wl;polish(s,TL);}}Qt&out=Uz?Jh.p:Wl.p;string buf Qe){buf+=to_string(out[mirrored?Hs-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;}
