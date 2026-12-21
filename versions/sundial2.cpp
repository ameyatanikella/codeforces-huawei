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
#define Zy deadline
#define Zz price
#define Z0 unsigned
#define Z1 pressure
#define Z2 range
#define Z3 auto
#define Z4 s.p
#define Z5 v=0;v<N;
#define Z6 Ze inline
#define Z7 Zg<Zc
#define Z8 numeric_limits<Za>::infinity()
#define Z9 ){Zc
#define Ya Zb i=0;i
#define Yb Zd Zt
#define Yc Ze void
#define Yd Zb u=0;u<N;u++)
#define Ye Zb u=0;u<N;u++
#define Yf best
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
#define Yq struct
#define Yr void
#define Ys s.PP
#define Yt bool
#define Yu offerBest
#define Yv Zd true;
#define Yw width
#define Yx Zi Zl
#define Yy ;Zb
#define Yz min(
#define Y0 count
#define Y1 precedenceBlock(s
#define Y2 (Zc a,Zc b)
#define Y3 next
#define Y4 else
#define Y5 prefix
#define Y6 while(IN[IP]>='0'&&IN[IP]<=
#define Y7 while(
#define Y8 sizeof(Zc)
#define Y9 ;Zc
#define Xa cost
#define Xb ){if(
#define Xc Zo::distance
#define Xd right
#define Xe empty()
#define Xf break;
#define Xg Z9 a=m.a,b=m.b,c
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
#define Xt weight
#define Xu [&](Zc
#define Xv start
#define Xw front
#define Xx last
#define Xy left
#define Xz Z4[k]
#define X0 validOrder
#define X1 side
#define X2 fraction
#define X3 Zf Zc
#define X4 m.type
#define X5 Zb j=0;j
#define X6 int16_t
#define X7 preferred
#define X8 forbidden
#define X9 RNG&rng
#define Va Zi Za
#define Vb rng.Y3()
#define Vc rng
#define Vd total
#define Ve iters
#define Vf 131071)
#define Vg scale
#define Vh Ze Za
#define Vi ;Za
#define Vj Ze Zc
#define Vk Y4 if(
#define Vl }if(
#define Vm delta
#define Vn netEdgeTotal
#define Vo &65535
#define Vp applyMove(s,m)
#define Vq mask
#define Vr >>17)
#define Vs hi[v]
#define Vt smithRatio
#define Vu before
#define Vv lo[v]
#define Vw PIN[v]
#define Vx Zb Z5
#define Vy Yh[v]
#define Vz pred[v]
#define V0 1.0/Xh 1.0,Qsum+
#define V1 second
#define V2 fullCost(p)
#define V3 1.0
#define V4 slope
#define V5 Zi Zc
#define V6 Zg<char>
#define V7 -0.002*rv
#define V8 pred
#define V9 coalFwd
#define Ua Zb k
#define Ub constexpr Zc
#define Uc x=Z4[a],y=Z4
#define Ud m.c
#define Ue BEST.p.Xe
#define Uf Ya<N;i++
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
#define Ur m.a
#define Us Za Zz,Za Z1
#define Ut Yo[b]-Yo[a]
#define Uu .001+38*Yz.01,Yk)
#define Uv frac
#define Uw s.at
#define Ux Z4[i
#define Uy Ys[b]-Ys[a]
#define Uz accepted
#define U0 r.Z2
#define U1 IN[IP]==
#define U2 v:succ[u]
#define U3 Vx v++)if(rem[v]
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
#define Wl Z6 Yt
#define Wm Zf Za
#define Wn (Zc)
#define Wo Ua=a;k<b;k++
#define Wp deltaBlock(s,m)
#define Wq Vw+O[v]*POUT[v]
#define Wr len
#define Ws ;}Zc
#define Wt pos
#define Wu BADN
#define Wv cells
#define Ww first
#define Wx size
#define Wy init(
#define Wz >>32)
#define W0 assign(N
#define W1 k+1]
#define W2 Zc v){Zd
#define W3 Ya<N;++i
#define W4 Xa+=m.dC;s.Gi+=m.Un)
#define W5 cur
#define W6 rebuild
#define W7 freeAll
#define W8 costPrice
#define W9 incumbent
#define Qa candidate
#define Qb 1ULL<<
#define Qc .jobs
#define Qd Vc.uni()
#define Qe ;Yn<N;k++
#define Qf rank
#define Qg row
#define Qh swap
#define Qi prev
#define Qj ){Za
#define Qk hi[u]
#define Ql end()
#define Qm memcpy
#define Qn coverBound
#define Qo parent
#define Qp __builtin_popcount
#define Qq Z9 u
#define Qr Zi Z7>
#define Qs win.Vd
#define Qt a,b)
#define Qu ;memmove(p
#define Qw val
#define Qx =0;Zb
#define Qy cutoff=Xh 0.,ans.Wi-noise)-center
#define Qz solveLinear(V4,Zz)Zr p.Xe)Xf ll c
#define Q0 repairToward
#define Q1 seeds
#define Q2 alpha
#define Q3 prior
#define Q4 feasibleMove
#define Q5 from
#define Q6 shift
#define Q7 dueOrder
#define Q8 layer
#define Q9 selected
#define Ja m.dGi
#define Jb Zc((
#define Jc m.dEi
#define Jd Xi.Y0
#define Je Yy Z5++v
#define Jf u,v)
#define Jg need[v]
#define Jh solveLinear=[&](Za V4,Za Zz)->Z7
#define Ji >>19)
#define Jj prepareIncoming()
#define Jk edgeScale
#define Jl coin
#define Jm prevDepth
#define Jn span
#define Jo available
#define Jp mustFresh
#define Jq nxtL
#define Jr Z9 v
#define Js makeCandidates()
#define Jt Z4.data()
#define Ju s,Vc,m
#define Jv Zp>=Zy)Zd
#define Jw refreshValues(s);refreshBad(s)
#define Jx v=0;Y6'9')v=v*10
#define Jy x=Z4[p1],y=Z4[p2
#define Jz Yg Xg=m.j,d=Ud+1
#define J0 bestV
#define J1 PREFN
#define J2 depth
#define J3 nth_element
#define J4 short
#define J5 netEdgeFreq
#define J6 netStrength
#define J7 job
#define J8 Ze Z7
#define J9 Zi Yg
#define Ka Vx++v
#define Kb Zi{Zd
#define Kc m.b
#define Kd lo[u]
#define Ke s,m)
#define Kf r.Y3()
#define Kg Zj Zx i=0;i
#define Kh ;Zi Zk M=0x1FFFFu;Ja=Jb n1&M)
#define Ki 56&15)<activeP&&na)u=active[(
#define Kj .001
#define Kk BEST
#define Kl Mask
#define Km m.dC
#define Kn p[k]
#define Ko O[v]
#define Kp Yh[u]
#define Kq y==x||y==x+1)Yb
#define Kr Y2{Zd(a<0||b<0)
#define Ks changed
#define Kt .000002
#define Ku ranking
#define Kv choices
#define Kw scheduleBy(
#define Kx (Zk)
#define Ky Zn v)
#define Kz Zl,Zo&w
#define K0 Xi.Y3[u][
Yq RNG{Zw s;explicit RNG(Zw x):s(x?x:88172645463325252ULL){}Zw Y3(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Za uni(){Zd(Y3()>>11)*(V3/9007199254740992.0)Ws Z2(Zc n){Zd Wn(((Y3()Wz*(Zw)Kx n)Wz;}};Ze Zi char*envs(Zi char*k,Zi char*d){Zi char*v=getenv(k);Zd v?v:d;}Ze V6 IN;Ze Zx IP=0;Yc readAll(){IN.U4(1<<22);Zx Wr=0 Zj;;Xb Wr==IN Yi)IN.U4(IN Yi*2);Zx r=fread(IN.data()+Wr,1,IN Yi-Wr,stdin)Zr r==0)Xf Wr+=r;}IN.U4(Wr);IN.Zn 0);}Yc skipWs(){Y7 IN[IP]&&(U1' '||U1'\n'||U1'\r'||U1'\t'||U1'\v'||U1'\f'))IP++;}Ze ll Xs{skipWs();ll Jx+Uk;Zd v;}Ze Zk readMilli(){skipWs();Zk Jx+Kx Uk;v*=1000;if(U1'.'){IP++;Zk Vg=100;Y6'9'){v+=Vg*Kx Uk;Vg/=10;}}Zd v;}Vh readReal(){skipWs()Vi Jx+Uk Zr U1'.'){IP++Vi f=0.1;Y6'9'){v+=Uk*f;f*=0.1;}}Zd v;}Vj N;Ze ll L0,B;Ze Zg<Za>Qv;Ze Zg<ll>O,PIN,POUT;Ze Zg<Zk>SR;Ze Zg<Z7>>succ,V8;J8>lo,hi;Vh Qsum,U;Z6 Zk sr Kr?0u:SR[Zq)a*N+b];}Z6 Za sv Kr?0.0:(Za)(SR[Zq)a*N+b]&0x1FFFFu)*0.001;}Z6 Za rv Kr?0.0:(Za)(SR[Zq)a*N+b]Vr*0.001;}Z6 Za logq(Za G){Zd U==0?0.0:log(Xh Qsum+G,Wg));}Vh Xl=V3;Z6 Za dlogqFast(Za G,Za invQG,Za dG Xb U==0)Zd 0.0;if(invQG>V3||Qsum+G+dG<V3)Zd logq(G+dG)-logq(G)Vi x=dG*invQG;if(x>=0.05||x<=-0.05)Zd logq(G+dG)-logq(G);Zd x*(V3-x*(0.5-x*(V3/3.0-x*0.25)));}Z6 Za fastAccept(Za z Qj zc=z>-20.0?z:-20.0;zc=zc<0.0?zc:0.0;int32_t U5=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Qm(&r,&U5,sizeof r)Vi v=z>-20.0?(Za)r:0.0;Zd z>=0.0?V3:v;}Ze Yt mirrored;Ze ll anchorCost;Ze ll fullCost(Qr&p){ll ctx=0,c=anchorCost;Zb a:p){c+=PIN[a]*ctx;ctx+=O[a];}Zd c;}Yc fullGEi(Qr&p,ll&Gi,ll&Ei){Gi=Ei=0;Yn+1<N;k++){Zk v=SR[Zq)Kn*N+p[W1];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Yc fullGE(Qr&p,Za&G,Za&E){ll Gi,Ei;fullGEi(p,Gi,Ei);G=(Za)Gi*0.001;E=(Za)Ei*0.001;}Vh scoreF(Qr&p Qj G,E;fullGE(p,G,E);Zd logq(G)-(Za)V2/(Za)B-0.002*E;}Ze Yt X0(Qr&p Xb(Zc)p Yi!=N)Yb Z7>Wt(N,-1)Qe Xb Kn<0||Kn>=N||Wt[Kn]!=-1)Yb Wt[Kn]=k;}Yd{if(Wt[u]<Kd||Wt[u]>Qk)Yb Zb U2)if(Wt[u]>=Wt[v])Yb}Yv}Yq Data{Zc o,p;X6 e,l;};Ze Data data0 Yj;J8>topo;Vj ANC_W=0;Ze Zg<Zw>ANC_BS,DESC_BS;Wl isAnc Y2{Zd(ANC_BS[Zq)a*ANC_W+(b>>6)]>>(b&63))&1ULL;}Wl hasInter Y2{Zi Zw*da=&DESC_BS[Zq)a*ANC_W],*ab=&ANC_BS[Zq)b*ANC_W]Yy w=0;w<ANC_W;++w)if(da[w]&ab[w])Yv Yb}Wl canBeAdj Y2{Zd a!=b&&!isAnc(Qt&&Xh lo[a]+1,lo[b])<=Yz hi[a]+1,hi[b])&&!hasInter(Qt;}Yc propagateWindows(){Z7>indeg(N,0);Yd Zb U2)indeg[v]++;topo.clear();Z7>st;Yd if(!indeg[u])st.Zn u);Y7!st.Xe Qq=st.back();st.pop_back();topo.Zn u)Yy U2)if(--indeg[v]==0)st.Ky Ws W=(N+63)/64;ANC_W=W;Zg<Zw>desc(Zq)N*W,0),anc(Zq)N*W,0)Yy i=N-1;i>=0;i--Qq=topo[i]Yy U2){desc[Zq)u*W+v/64]|=Qb(v%64)Yy w=0;w<W;w++)desc[Zq)u*W+w]|=desc[Zq)v*W+w];}}Uf Jr=topo[i]Yy u:Vz){anc[Zq)v*W+u/64]|=Qb(u%64)Yy w=0;w<W;w++)anc[Zq)v*W+w]|=anc[Zq)u*W+w];}}ANC_BS=anc;DESC_BS=desc;Z3 members=[&](Zi Zg<Zw>&bs,Zc u){Z7>out;Zb w=0;w<W;w++){Zw x=bs[Zq)u*W+w];Y7 x Z9 b=Xm(x);out.Zn w*64+b);x&=x-1;}}Zd out;}Yy round=0;round<4;round++){Yt Ks=Zt Zb i=N-1;i>=0;i--Qq=topo[i];Z7>d=members(desc,u)Zr d.Xe Zf Z7>hs;Zb v:d)hs.Zn Vs);sort(hs.Yl,hs.Ql)Y9 Yf=Qk Zj Zx k=0;k<hs Yi;k++)Yf=Yz Yf,hs[k]-Wn(k+1))Zr Yf<Qk){Qk=Yf;Ks=true;}}Uf Jr=topo[i];Z7>a=members(anc,v)Zr a.Xe Zf Z7>ls;Zb u:a)ls.Zn Kd);sort(ls.rbegin(),ls.rend())Y9 Yf=Vv Zj Zx k=0;k<ls Yi;k++)Yf=Xh Yf,ls[k]+Wn(k+1))Zr Yf>Vv){Vv=Yf;Ks=true;}Vl!Ks)Xf}}Ze Yt edfFrom(Zi V6&placed,Zc Xv,Z7>*out=nullptr){Z7>indeg(N,0);Yd if(!placed[u])Zb U2)indeg[v]++;Zg<Z7>>bucket(N+1);priority_queue<pair<Zc,Zc>,Zg<pair<Zc,Zc>>,greater<pair<Zc,Zc>>>ready;Z3 release=Xu v,Zc k
Xb Vv<=k)ready.push({Vs,v});Y4 bucket[Vv].Ky;};Yd if(!placed[u]&&indeg[u]==0)release(u,Xv)Yy k=Xv;k<N;k++){Zb v:bucket[k])ready.push({Vs,v});bucket[k].clear()Zr ready.Xe)Yb Z3[h,v]=ready.top();ready.pop()Zr h<k)Yb if(out)out->Ky Yy w:succ[v])if(--indeg[w]==0)release(w,k+1);}Yv}template<class Priority,class OnPick>J8>listSchedule(Priority priority,OnPick onPick){Z7>incoming(N),due(N),Wh;V6 placed(N)Je){incoming[v]=Vz Yi;++due[Vs];}Yn<N;++k Z9 Y0=0,cut=k Zj;cut<N;++cut){Y0+=due[cut]Zr Y0>=cut-k+1)Xf}Zc Yf=-1,Xx=k?Wh.back():-1;Za Xn=-Z8 Je Xb placed[v]||incoming[v]||Vv>k||Vs>cut||Vs<k Wm x=priority(Xx,v)Zr x>Xn){Yf=v;Xn=x;}Vl Yf<0)Zd{};Wh.Zn Yf);placed[Yf]=1;--due[hi[Yf]]Yy v:succ[Yf])--incoming[v];onPick(Yf);}Zd Wh;}J8>Kw Zi function<Za(Zc,Zc)>&priority){Zd listSchedule(priority,[]Wn{});}J8>Q0(Qr&desired){Z7>Qf(N)Qe)Qf[desired[k]]=k;Zd Kw Xu,W2-(Za)Qf[v];});}Vh QG_EST=V3;Z6 Za wEdge Y2{Zd sv(Qt-0.002*QG_EST*rv(Qt;}Vh Vt(W2 Ko==0?1e18:(Za)Vw/(Za)Ko;}Yq Dinic{Yq E{Zc to;Za cap;Zc rev;};Zg<Zg<E>>g;Z7>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Yr add(Zc a,Zc b,Za c){g[a].Zn{b,c,Wn g[b]Yi});g[b].Zn{a,0,Wn g[a]Yi-1});}Yt bfs(Zc s,Zc t){fill(lvl.Yl,lvl.Ql,-1);lvl[s]=0;Z7>q{s}Kg<q Yi;i++)for(Z3&e:g[q[i]])if(e.cap>Wg&&lvl[e.to]<0){lvl[e.to]=lvl[q[i]]+1;q.Zn e.to);}Zd lvl[t]>=0;}Za dfs(Zc v,Zc t,Za f Xb v==t)Zd f;Zb&i=it[v];i<Wn g[v]Yi;i++){E&e=g[v][i]Zr e.cap>Wg&&lvl[e.to]==lvl[v]+1 Qj d=dfs(e.to,t,Yz f,e.cap))Zr d>Wg){e.cap-=d;g[e.to][e.rev].cap+=d;Zd d;}}}Zd 0;}Za flow(Zc s,Zc t Qj f=0;Y7 bfs(s,t)){fill(it.Yl,it.Ql,0);Y7 Za d=dfs(s,t,1e300))f+=d;}Zd f;}V6 sourceSide(Zc s){V6 seen(g Yi,0);Z7>q{s};seen[s]=1 Kg<q Yi;i++)for(Z3&e:g[q[i]])if(e.cap>Wg&&!seen[e.to]){seen[e.to]=1;q.Zn e.to);}Zd seen;}};J8>smithWithin(Zi V6&inSet){Z7>Xy(N,0)Yy Z5 v++)if(inSet[v])Zb u:Vz)if(inSet[u])Xy[v]++;priority_queue<pair<Za,Zc>>pq;Vx v++)if(inSet[v]&&!Xy[v])pq.push({Vt(v),-v});Z7>out;Y7!pq.Xe Jr=-pq.top().V1;pq.pop();out.Ky Yy w:succ[v])if(inSet[w]&&--Xy[w]==0)pq.push({Vt(w),-w});}Zd out;}J8>sidneyOrder(Za Zy){V6 rem(N,1)Y9 remCount=N;Z7>out;Y7 remCount>0&&Zp<Zy){Z7>avail;U3){Yt ok=true;Zb u:Vz)if(rem[u]){ok=Zt Xf}if(ok)avail.Ky Ws zero=-1;Zb v:avail)if(Ko==0){zero=v;Xf}if(zero>=0){out.Zn zero);rem[zero]=0;remCount--;Zh}Zc J0=avail[0]Yy v:avail)if(Vt(v)>Vt(J0))J0=v;V6 A(N,0);A[J0]=1;Za lambda=Vt(J0),Vg=1;U3)Vg+=Vw+lambda*Ko Yy iter=0;iter<40;iter++Z9 s=N,t=N+1;Dinic d(N+2)Vi Wt=0;U3 Qj w=Vw-lambda*Ko Zr w>0){d.add(s,v,w);Wt+=w;}Vk w<0)d.add(v,t,-w)Yy u:Vz)if(rem[u])d.add(v,u,1e300);}Za f=d.flow(s,t)Zr Wt-f<=1e-9*Vg)Xf V6 X1=d.sourceSide(s),C(N,0)Vi sp=0,so=0;Zc cnt=0;U3&&X1[v]){C[v]=1;sp+=Vw;so+=Ko;cnt++;Vl!cnt||so<=0)Xf Za nl=sp/so;if(nl<=lambda*(1+Wg))Xf lambda=nl;A=C;}Z7>part=smithWithin(A)Yy v:part){out.Ky;rem[v]=0;remCount--;}Vl remCount>0)Zb v:smithWithin(rem))out.Ky;Zd out;}Yc jointSeeds(Zg<pair<string,Z7>>>&Q1,X9,Za Zy){Zg<ll>extra(N*N),initial(N);Yp++u)Ka){ll inversion=Xh 0LL,Ko*PIN[u]-O[u]*Vw);extra[u*N+v]=inversion;initial[v]+=inversion;}Va prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zj Za Zz:prices Xb Zp>Zy)Xf Z3 loss=initial;Z3 Xn=Xu Xx,W2 wEdge(Xx,v)/QG_EST-Zz*Za(loss[v])/B+0.04*Qd/N;};Z3 picked=Xu u){Ka)loss[v]-=extra[u*N+v];};Z3 Wh=listSchedule(Xn,picked)Zr X0(Wh))Q1.Zn{"joint",std::move(Wh)});}}J8>assignment(Zi Zg<Za>&w,Zc n,Za sign){Va INF=Z8;Zg<Za>u(n+1,0),v(n+1,0),minv(n+1);Z7>p(n+1,0),way(n+1,0);V6 used(n+1)Yy i=1;i<=n;i++){p[0]=i;Zc j0=0
;fill(minv.Yl,minv.Ql,INF);fill(used.Yl,used.Ql,0);do{used[j0]=1;Zc i0=p[j0],j1=0;Za Vm=INF;Va*Qg=&w[Zq)(i0-1)*n]Yy j=1;j<=n;j++)if(!used[j]Qj W5=sign*Qg[j-1]-u[i0]-v[j]Zr W5<minv[j]){minv[j]=W5;way[j]=j0;Vl minv[j]<Vm){Vm=minv[j];j1=j;}}X5<=n;j++)if(used[j]){u[p[j]]+=Vm;v[j]-=Vm;}Y4 minv[j]-=Vm;j0=j1;}Y7 p[j0]!=0);do{Zc j1=way[j0];p[j0]=p[j1];j0=j1;}Y7 j0);}Zd p;}J8>cycleCoverPath(Za&Qn Z9 n=N+1;Va FORBID=-1e7;Zg<Za>w(Zq)n*n,FORBID)Ug a++)Zb b=0;b<N;b++Xb!canBeAdj(Qt Zf w[Zq)a*n+b]=wEdge(Qt;}Vx v++Xb Vv==0)w[Zq)N*n+v]=0;if(Vs==N-1)w[Zq)v*n+N]=0;}Z3 p=assignment(w,n,-1);Z7>nxt(n)Yy j=1;j<=n;j++)nxt[p[j]-1]=j-1;Qn Qx Ui<n;a++)Qn+=w[Zq)a*n+nxt[a]];Z7>cyc(n,-1);Z3 label=[&](){fill(cyc.Yl,cyc.Ql,-1)Y9 c Qx s=0;s<n;s++)if(cyc[s]<0 Z9 x=s;Y7 cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;}Zd c;}Y9 ncyc=label();Y7 ncyc>1 Qj Yf=-Z8;Zc ba=-1,bb=-1;Zb Ui<n;a++Qj wa=w[Zq)a*n+nxt[a]]Yy b=a+1;b<n;b++)if(cyc[a]!=cyc[b]Qj g=w[Zq)a*n+nxt[b]]+w[Zq)b*n+nxt[a]]-wa-w[Zq)b*n+nxt[b]]Zr g>Yf){Yf=g;ba=a;bb=b;}}}Qh(nxt[ba],nxt[bb]);ncyc=label();}Z7>path;Zb x=nxt[N];x!=N;x=nxt[x])path.Zn x);Zd path;}Yq Zs{Z7>p,Wt;Zg<ll>PO,PP;ll Xa=0,Gi=0,Ei=0;Za G=0,E=0,invQG=V3;Yr syncGE(){G=(Za)Gi*0.001;E=(Za)Ei*0.001;invQG=(Qsum+G>=V3)?(V3/(Qsum+G)):2.0;}Yr Wy Qr&perm){p=perm;Wt.W0,0);PO.W0+1,0);PP.W0+1,0);W6(0,N-1);Xa=V2;fullGEi(p,Gi,Ei);syncGE();}Yr W6(Zc a,Zc c){Ua=a;k<=c;k++){Wt[Kn]=k;PO[W1=PO[k]+O[Kn];PP[W1=PP[k]+PIN[Kn];}}Za F()Kb logq(G)-(Za)Xa*Xl-0.002*E Ws at(Zc k)Kb(k<0||k>=N)?-1:Kn;}};Yq Uh{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z6 Yr deltaBlock(Yx,Uh&m Xg=Ud;Zc pa=Uw(a-1),x1=Z4[a],xb=Z4[b-1],y1=Z4[b],yc=Z4[c],nc=Uw(c+1);Zk o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Kh+(n2&M)+(n3&M))-Jb o1&M)+(o2&M)+(o3&M));Jc=Jb n1 Vr+(n2 Vr+(n3 Vr)-Jb o1 Vr+(o2 Vr+(o3 Vr);ll OA=Ut,PA=Uy,OB=Yo[c+1]-Yo[b],PB=Ys[c+1]-Ys[b];Km=OB*PA-OA*PB;}Wl precedenceBlock(J9 Xg=Ud,lenA=b-a,lenB=c-b+1;if(lenA<=lenB){Wo)Zb y:succ[Xz]Z9 q=Yh[y]Zr q>=b&&q<=c)Yb}}Y4{Ua=b;k<=c;k++)Zb x:V8[Xz]Z9 q=Yh[x]Zr q>=a&&q<b)Yb}}Yv}Wl feasibleBlock(J9 Xg=Ud,lenA=b-a,lenB=c-b+1;Wo)if(k+lenB>hi[Xz])Yb Ua=b;k<=c;k++)if(k-lenA<lo[Xz])Yb Zd Y1,m);}Z6 Yr applyBlock(Yg Z9*p=Jt+Ur,x=Kc-Ur,y=Ud+1-Kc,t Yj Zr x<y){Qm(t,p,Y8*x)Qu,p+x,Y8*y);Qm(p+y,t,Y8*x);}Y4{Qm(t,p+x,Y8*y)Qu+y,p,Y8*x);Qm(p,t,Y8*y);}s.W6(Ur,Ud);}Z6 Yr deltaSwap(Yx,Uh&m Z9 p1=Ur,p2=Ud;Zc Jy],a=Uw(p1-1),b=Z4[p1+1],c=Z4[p2-1],d=Uw(p2+1);Zk o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Kh+(n2&M)+(n3&M)+(n4&M))-Jb o1&M)+(o2&M)+(o3&M)+(o4&M));Jc=Jb n1 Vr+(n2 Vr+(n3 Vr+(n4 Vr)-Jb o1 Vr+(o2 Vr+(o3 Vr+(o4 Vr);ll OM=Yo[p2]-Yo[p1+1],PM=Ys[p2]-Ys[p1+1];Km=(O[y]-O[x])*PM+O[y]*PIN[x]+OM*PIN[x]-O[x]*PIN[y]-OM*PIN[y];}Wl precedenceSwap(J9 Z9 p1=Ur,p2=Ud,Jy]Yy z:succ[x]Z9 q=Yh[z]Zr q>p1&&q<=p2)Yb}Zb z:V8[y]Z9 q=Yh[z]Zr q>=p1&&q<p2)Yb}Yv}Wl feasibleSwap(J9 Z9 p1=Ur,p2=Ud,Jy]Zr hi[x]<p2||lo[y]>p1)Yb Zd precedenceSwap(Ke;}Z6 Yr applySwap(Yg){Qh(Z4[Ur],Z4[Ud]);s.W6(Ur,Ud);}Z6 Zc pickDist(X9 Xb N<=1)Zd 1;Zw r=Vb;Zk hi32=Kx(r Wz,lo32=Kx r;Zc lim=(lo32<3435973837u)?Yz N-1,12):(N-1);Zd 1+Wn(((Zw)hi32*Kx lim)Wz;}Ze Zg<Z7>>X7;J8>PREF,J1;Vh res Yj,bid Yj,Xt Yj Yj,Q2,bPrice,gammaX;Vj J2;Vh tax Yj Yj,toll;Ze ll prof Yj Yj;Vj lowP Yj,highP Yj;Yc slotPrices(){Ye Z9 l=0,n=0;ll a Yj Yy Z5 v++)if(u!=v Xb isAnc(Jf||Vs<=Kd)++l;Vk!isAnc(v,u)&&Vv<Qk)a[n++]=Ko*PIN[u]-O[u]*Vw;}sort(a,a+n);ll*p=prof[u];p[l]=0;Yn<n;++k)p[l+W1=p[l+k]+a[k
]Y9 x=lowP[u]=Xh l,Kd),y=highP[u]=Yz l+n,Qk);ll base=*min_element(p+x,p+y+1)Yy k=x;k<=y;k++)Kn-=base;}Yd Vx v++Z9 l=Xh lowP[u],lowP[v]-1),r=Yz highP[u],highP[v]-1)Zr l>r){tax[Wf=1e5;Zh}Z3 f=Xu k){Zd prof[u][k]+prof[v][W1;};Y7 l<r Z9 m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Y4 r=m;}tax[Wf=Xl*f(l);}}Yc edgePrices(Za t){Q2=.72;bPrice=.55;gammaX=.48;J2=4;Yp++u)Ka)Xt[Wf=canBeAdj(Jf?sv(Jf*t-.002*rv(Jf-toll*tax[Wf:-1e9;Zb pass=0;pass<J2;++pass){W3 Qj Yf=-1e6,V1=Yf;X5<N;++j Qj q=pass%2?Xt[j][i]-res[j]:Xt[i][j]-bid[j]Zr q>Yf)V1=Yf,Yf=q;Vk q>V1)V1=q;Vl V1<-10)V1=Yf<-10?0:Yf;Za&x=pass%2?bid[i]:res[i];x=.55*x+.45*(bPrice*V1+(1-bPrice)*Yf);}}}Yc Js{X7.W0,{})Ug++a){Z3&Qg=X7[a]Yy b=0;b<N;++b)if(canBeAdj(Qt)Qg.Zn b)Y9 Y0=Yz 24,Zc(Qg Yi));partial_sort(Qg.Yl,Qg.Yl+Y0,Qg.Ql,Xu x,Zc y){Zd Xt[a][x]-Q2*bid[x]>Xt[a][y]-Q2*bid[y];});Qg.U4(Y0);}PREF.assign(Zq)N*24,0);J1.W0,0)Ug++a){J1[a]=Wn X7[a]Yi;copy(X7[a].Yl,X7[a].Ql,PREF.Yl+Zq)a*24);}}Yq LinkHistory{Zc Y3 Yj[16]Y9 Y0=0,slot=0;Yr save(Yx){W3)Y3[Ux]][slot]=Uw(i+1);slot=(slot+1)&15;Y0=Yz Y0+1,16);}};Ze LinkHistory Xi;Vj V9 Yj,Uo Yj;Vj trust Yj,active Yj,na;Vj rare,activeP;Vh conf,Q3;Yc updateCoalitions(Yx,X9 Xb N<4)Zd;Vh ev Yj,tmp Yj;Ya+1<N;++i Z9 a=Ux],b=Ux+1];ev[i]=sv(Qt*Yk V7(Qt Y9 freq=0;X5<Jd;j++)freq+=Xi.Y3[a][j]==b;trust[a]=freq;ev[i]+=conf*(Kj+40*Yk)*freq/16.;tmp[i]=ev[i];}na=0;trust[Z4.back()]=0;X5<N;j++)if(trust[j]<rare)active[na++]=j;Zc qidx=((N-1)*58)/100;J3(tmp,tmp+qidx,tmp+(N-1))Vi thr=tmp[qidx]Y9 Xv=0;W3 Xb i+1==N||ev[i]<thr||i-Xv+1>=16||!Zv(16)){Ua=Xv;k<=i;++k){V9[Xz]=i-k+1;Uo[Xz]=k-Xv+1;}Xv=i+1;}}}Vj BADA Yj,Wu=0;Vh BESTV Yj;Yc refreshBad(Yx){Ze pair<Za,Zc>Wi Yj;Zc n=0;Yn+1<N;++k Z9 a=Xz,b=Z4[W1 Vi v=sv(Qt*Yk V7(Qt;Wi[n++]={v-Xh v,BESTV[a])-gammaX*bid[b],a};}Wu=Xh 1,Yz n,N/10));J3(Wi,Wi+Wu-1,Wi+n);Ya<Wu;++i)BADA[i]=Wi[i].V1;}Ze Yt propose(Yx,X9,Uh&m,Z0 Zu=0){Zw r0=Vb;Zk b0=Kx(r0 Wz,b1=Kx r0;if(N>=5&&b0<(Zu?3650722201u:2018634629u)Z9 x=Wn(((Zw)b1*Kx N)Wz,y;{V5 xb=Yh[BADA[((b1>>16)*Kx Wu)>>16]],msk=-Wn((Wu!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}V5 px=Z4[x];Zi Zk cs=Yz Zu?Zu:24u,Kx J1[px]);Zw r1=Vb Y9 prefDir=0;if(Zu&&Jd>=4&&(r1 Wz<1073741824u Jr=Xi.Y3[px][Zv(Jd)]Zr v<0)Yb y=Vy;}Vk!cs||Kx(r1 Wz<687194767u)y=Wn(((Zw)Kx r1*Kx N)Wz;Y4{Zk k1=1u+Kx(((Zw)Kx r1*cs)Wz Y9 entry=PREF[Zq)px*24+Zv(Wn k1)];y=Yh[entry&0xFFFF];prefDir=entry>>16;Vl Kq Zw r2=Vb Y9 glim=(Zu||Kx(r2 Wz<2576980378u)?Yz 6,N):N;Zc gap=1+Wn(((Zw)Kx r2*Kx glim)Wz;Zi Yt lt=x<y;Yt sd=(r2&1ULL)!=0;if(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zr Zu&&((r2>>42)&7ULL)<3ULL Z9 clen=sd?V9[Z4[y]]:Uo[px];gap=clen Ws a1=sd?x+1:Xh 0,x-gap+1),b1p=sd?y:x+1,c1=sd?Yz N-1,y+gap-1):y-1;Zc b2=sd?Yz x,y+gap):Xh y+1,x-gap+1);X4=0;Ur=lt?a1:y;Kc=lt?b1p:b2;Ud=lt?c1:x;Wp;Yv}if(N>=3&&b1<1073741824u Z9 p1=Zv(N),d=1+pickDist(Vc),p2=p1+d;if(p2>=N)Yb X4=1;Ur=p1;Ud=p2;Kc=-1;deltaSwap(Ke;Yv}Zk rl=Kx(Vb Wz Y9 Wr=1+(rl>=2362232013u)+(rl>=3435973837u)Zr rl>=3951369912u)Wr=4+Zv(5)Y9 d=pickDist(Vc),i=Zv(N);Zi Yt fw=(Vb&1ULL)!=0;X4=0;Ur=fw?i:i-d;Kc=fw?i+Wr:i;Ud=fw?i+Wr+d-1:i+Wr-1;if(Ur<0||Kc<=Ur||Ud<Kc||Ud>=N)Yb Wp;Yv}Wl four(Yx,X9,Uh&m,Zc Yw,Zc bias){Zw r=Vb Y9 x=Zv(N),y Zr(r&7)<2&&Wu)x=Yh[BADA[Zv(Wu)]]Y9 u=Z4[x]Zr(r&24)&&J1[u])y=Yh[PREF[24*u+Zv(1+Zv(Yz 12,J1[u])))]Vo];Vk(r&32)&&Jd>=4 Jr=K0 Zv(Jd)]Zr v<0)Yb y=Vy;}Y4 y=Zv(N)Zr Kq Zc a=Yz x+1,y),c=Xh x+1,y)Y9 p=1+Zv(Yw),q=1+Zv(Yw)Zr(r&192)==0)p=V9[Z4[y]],q=Uo[u]Zr((r>>12)&15)<(Z0)bias)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q;}Y4 b=a+
p,d=c+q;if(a<0||b>=c||d>N)Yb X4=2;Ur=a;Kc=b;Ud=d-1;m.j=c;Z3 cross=Xu i,Zc j Z9 x=Uw(i-1),y=Uw(j-1),v=Uw(i),w=Uw(j);Zk l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);Ja+=Jb t&Vf+(z&Vf)-Jb l&Vf+(h&Vf);Jc+=Jb t Vr+(z Vr)-Jb l Vr+(h Vr);};cross(a,c);cross(b,d);Km=(Yo[d]-Yo[b])*(Ys[c]-Ys[a])-(Ys[d]-Ys[b])*(Yo[c]-Yo[a]);Yv}Wl fourPrec(Zi Jz;Wo)Zb v:succ[Xz])if(Vy>=b&&Vy<d)Yb Ua=c;k<d;k++)Zb v:V8[Xz])if(Vy>=b&&Vy<c)Yb Yv}Wl fourFeas(Zi Jz;Wo)if(k+d-b>hi[Xz])Yb Ua=c;k<d;k++)if(k+a-c<lo[Xz])Yb Zc step=d-c-(b-a)Zr step)Ua=b;k<c;k++)if(k+step<lo[Xz]||k+step>hi[Xz])Yb Zd fourPrec(Ke;}Yc fourApply(Jz;Zc temp Yj;Z3 p=Jt;copy(p+a,p+b,temp);copy(p+c,p+d,temp+(b-a))Qu+a+(d-c),p+b,(c-b)*Y8);copy(temp,temp+(b-a),p+d-(b-a));copy(temp+(b-a),temp+(b-a)+(d-c),p+a);s.W6(a,d-1);}Wl Q4(J9){Zd X4==2?fourFeas(Ke:X4==0?feasibleBlock(Ke:feasibleSwap(Ke;}Z6 Yr applyMove(Yg Xb X4==2)fourApply(Ke;Vk X4==0)applyBlock(Ke;Y4 applySwap(Ke;s.W4;}Z6 Za deltaF(J9,Zc phase,Za Zz=V3 Xb phase==0)Zd-(Za)Km*Xl;Va v=dlogqFast(s.G,Yk,(Za)Ja*0.001)-Zz*(Za)Km*Xl-(Za)Jc*2e-6;Zd(s.Xa+Km>B&&Km>0)?-Z8:v;}Vh estimateT0(Yx,X9,Zc phase Qj sum=0;Zc cnt Qx it=0;it<4000&&cnt<600;it++){Uh m Zr!propose(Ju)Wm d=Uj,phase)Zr d<0&&isfinite(d)){sum+=-d;cnt++;}}Zd cnt?(sum/cnt)/0.9:1e-6;}Ze Zs Kk;Vh U6=-Z8;Yc Yu(Yx Xb s.Xa>B)Zd;Za f=s.F()Zr f>U6){U6=f;Kk=s;}}Yc budgetPhase(Zl,X9,Za Zy){Zs cheapest=s;Za T0=estimateT0(s,Vc,0),T=T0,U7=V3/T,Xv=Zp Zj long it=0;s.Xa>B;it++Xb(it&255)==0 Qj t=Zp Zr t>Zy)Xf Za Uv=(t-Xv)/Xh 1e-9,Zy-Xv);T=T0*pow(1e-4,Uv);U7=V3/T;}Uh m Zr!propose(Ju)Wm d=Uj,0)Zr d<0&&Qd>=fastAccept(d*U7)Zf if(!Q4(Ke Zf Vp Zr s.Xa<cheapest.Xa)cheapest=s;}s=std::move(cheapest);}Yq Zo{Ze Ub X8=1000000;Yt W7=Zt Zc Vd=0,Y5 Yj={},D Yj,U8 Yj;alignas(32)X6 LOK[528],HIK[528],Xt[528];Yr adjust(Yx){Yn<N;++k Z9&w=U8[Xz];w=Ul w+(D[k]?2:-1),4,20);}Wy s);Yn<N;++k)Y5[W1=Y5[k]+D[k];Vd=Y5[N];}Vj Xo(Zc v,Zc k){Zd Xh{0,Vv-k,k-Vs});}Yr refresh(Yx,Zc k Jr=Xz;LOK[k]=Vv-k;HIK[k]=k-Vs;Xt[k]=U8[v];D[k]=Xt[k]*Xo(v,k);}Yr Wy Yx){Yn<N;++k)refresh(s,k)Ws Vu(Zi Uh&m)Kb Vd?Y5[Ud+1]-Y5[Ur]:0;}template<class Reject>Yt run(Zc Q5,Zc to,Zc sh,Zc&Xp,Reject&U9)Zi{Zb j0=Q5;j0<=to;j0+=16 Z9 mx=0,sum=0;if(j0+15<=to){Zb j=j0;j<j0+16;j++Z9 w=Xh 0,Xh LOK[j]-sh,HIK[j]+sh));mx=Xh mx,w);sum+=w*Xt[j];}}Y4{Zb j=j0;j<=to;j++Z9 w=Xh 0,Xh LOK[j]-sh,HIK[j]+sh));mx=Xh mx,w);sum+=w*Xt[j];}Vl mx>8)Yb Xp+=sum;if(U9(Xp))Yb}Yv}template<class Reject>Zc Vm(J9,Zc old,Reject U9)Zi{if(W7)Zd 0;V5 a=Ur,b=Kc,c=Ud;if(X4==2 Z9 j=m.j,d=c+1,z=-old Zr!run(a,b-1,d-b,z,U9)||!run(j,c,a-j,z,U9)||!run(b,j-1,d-j-b+a,z,U9))Zd X8;Zd z;Vl X4 Z9 Uc[c],u=Xo(x,c),v=Xo(y,a)Zr Xh Jf>8)Zd X8;Zd Xt[a]*u+Xt[c]*v-D[a]-D[c]Ws Xp=-old;if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)Zd X8 Zr!run(a,b-1,c-b+1,Xp,U9)||!run(b,c,a-b,Xp,U9))Zd X8;Zd Xp;}Yr update(J9,Zc Xp Xb W7)Zd;V5 was=Vd;Vd+=Xp;V5 a=Ur,c=Ud;if(X4==1){refresh(s,a);refresh(s,c);}Y4 Ua=a;k<=c;++k)refresh(s,k)Zr Vd){Ua=was?a:0;k<=(was?c:N-1);++k)Y5[W1=Y5[k]+D[k]Zr was&&Xp)Ua=c+2;k<=N;k++)Y5[k]+=Xp;}}};Vh rent;Ze Va blend=0.253,alive=1.29,valuePrice=1.16;Ze Va drop=2.4;Yc rerank(Yx,Zc u Z9 i=Kp,Y0=0;Za r=1./(Uu)Vi Wi[24],Vg=0.002+100.0*Yk;Zc*Qg=PREF.data()+24*u;Zb v:X7[u]Z9 j=Vy,p=Uw(j-1)Vi join=sv(Jf*Yk V7(Jf,lost=sv(p,v)*Yk V7(p,v)Y9 dv=Xc(v,i+(i<j)),du=Xc(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yo[j]-Yo[i+1],pm=Ys[j]-Ys[i+1];dCv=Ko*pm-Vw*om;dCu=om*PIN[u]-pm*O[u];}Y4{ll om1=Yo[i+1]-Yo[j+1],pm1=Ys[i+1]-Ys[j+1],om2=Yo[i]-Yo[j],pm2=Ys[i]-Ys[j];dCv=om1*Vw-pm1*Ko
;dCu=O[u]*pm2-PIN[u]*om2;}Za penV=Vg*Yz 0.5,0.06*dv)+Ul 0.65*Za(dCv)*Xl,-0.5*Vg,2.0*Vg)Vi penU=Vg*Yz 0.5,0.06*du)+Ul 0.65*Za(dCu)*Xl,-0.5*Vg,2.0*Vg)Y9 entry=((penV<=penU?2:1)<<16)|v;Za forgone=p<0?0:lost-res[p]Vi Xn=join-rent*tax[Wf-gammaX*forgone-(1-gammaX)*bid[v]*Q2-Yz penV,penU)-Vg*(0.25*abs(i-j)/N)Zr p>=0)Xn-=Q3*Vg*(trust[p]/16.0)Zr v==X7[u].Xw())Xn+=.35*Vg;Za z=join*r,reg=z-(bid[v]+res[u])*r,di=abs(i+1-j),fee=r*tax[Wf Vi pu=dCu*(r*Xl),pv=dCv*(r*Xl)Vi place=Ul Yz pu+.1*du,pv+.1*dv),-1.,3.)Vi win=.29*Yz 8.,.2*Yz du,dv))-.74*Yz 1.,.2*du)-.54*Yz 1.,.2*dv)Vi fresh=1.9*z+3.02*reg-1.16*Xh 0.,reg)-1.18*forgone*r-1.37*Yz 1.,fee);fresh+=win-.4*Yz 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X7[u].Xw());fresh-=alive*(p>=0?trust[p]/16.:0.);fresh-=valuePrice*(.39*Ul pu,-1.,3.)+.25*Ul pv,-1.,3.)-.24*Ul Yz pu,pv),-1.,2.)+.71*place+.51*Ul place,0.,2.));Xn=(1.-blend)*Xn*(r*4.9)+blend*fresh-drop*(i+1==j)Y9 k=Y0++;Y7 k&&Wi[k-1]<Xn){Wi[k]=Wi[k-1];Qg[k]=Qg[k-1];--k;}Wi[k]=Xn;Qg[k]=entry;}}Vh initialExtraPrice(Yx Qj sum=0.0;Ka)sum+=abs(Za(Ko)*Ys[N]-Za(Vw)*Yo[N])*Xl;Zd Ul 0.003*N/(sum+0.1),0.45,4.0);}Vj tableQ Yj[32],slotsQ[25][32];Ze Zk Zm Yj Yj;Yc fillQ(Zc u,Z0 sh Z9 cs=Yz sh,(Z0)J1[u]);Ya<32;++i Z9 h=slotsQ[cs][i];tableQ[u][i]=cs?PREF[u*24+h]:u;}}Yc initQ(Z0 sh){Ya<=N;i++)Zm[i][N]=Zm[N][i]=0;Ua=1;k<=24;++k Qj prob=0,g=0;Zc j Qx i=1;i<=k;++i)g+=V3/i;Ya<k;++i){prob+=g/k;g-=V3/(i+1);Y7 j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Yp++u){fillQ(u,sh)Je)Zm[Wf=(sr(Jf&Vf+((sr(Jf Vr<<19);}}Vj oldP=2,GAP=6,coalP=3;Wl quick(Yx,X9,Uh&m){Zw r=Vb Y9 u=Jb Zw(Zk(r))*N)Wz Zr Zc(r>>Ki(r>>16 Vo)*na)>>16];Vk(r&3)==0&&Wu)u=BADA[((r>>16 Vo)*Wu)>>16]Y9 x=Kp,e=tableQ[u][(r>>35)&31]Y9 v=e Vo;if(Jb r>>47)&7)<oldP&&Jd>=4){v=K0((r>>56)*Jd)>>8]Zr v<0)Yb e=v Ws y=Vy Zr Kq Yt Xy=x<y;Yt X1=((e>>16)&&((r>>40)&3))?Yt(e Vr:Yt(r>>42&1)Y9 gap=1+Jb(r>>50 Vo)*GAP)>>14)Zr Jb r>>43)&7)<coalP)gap=X1?V9[v]:Uo[u];{if(X1?(x+Zc(Xy)<Vv-8||x+Zc(Xy)>Vs+8):(y-Zc(Xy)<Kd-8||y-Zc(Xy)>Qk+8))Yb}Zc z=X1?y+gap:x+1-gap;Zc a=Ur=Xy?Yz x+1,Xh 0,z)):y;Zc b=Kc=Xy?(X1?y:x+1):Yz x,Xh y+1,z))Y9 c=Xy?Xh y,Yz N,z)):x+1;Ud=c-1;Zc i=a?Z4[a-1]:N,j=Z4[b-1],k=Z4[c-1],A=Z4[a],D=Z4[b],C=c==N?N:Z4[c];Zk g=Zm[i][D]+Zm[j][C]+Zm[k][A],h=Zm[i][A]+Zm[j][D]+Zm[k][C];Ja=Zc(g&Xk-Zc(h&Xk;Jc=Zc(g Ji-Zc(h Ji;Km=(Yo[c]-Yo[b])*(Uy)-(Ys[c]-Ys[b])*(Ut);Yv}Vj crossed Yj[6],xc Yj,scan;Vh term,Jk;Ze X6 merit Yj Yj;Z6 Zc crossVal(Yx,Zc a,Zc c Qq=Z4[a-1],v=Z4[c-1],Uc[c];Zd merit[u][y]+merit[v][x]-merit[u][x]-merit[v][y];}Yc pairCuts(Yx,Zc u Z9 a=Kp+1,n=0,k[6]Zr a<N)Zb z=0;z<J1[u];z++Z9 b=Yh[PREF[24*u+z]Vo]Y9 d=abs(b-a)Zr!b||d<2 X3 v=Z4[b-1],Uc[b]Y9 A=Xc(x,b)+Xc(y,a)Y9 B=Xc(u,b-1)+Xc(v,a-1)Y9 g=crossVal(s,Qt-Zc(term*28000*(Za(d)/N+.16*Yz 9,Yz A,B))))Zr n>=6&&g<=k[5]X3 t=Yz n,5);Y7 t&&k[t-1]<g)k[t]=k[t-1],crossed[u][t]=crossed[u][t-1],--t;k[t]=g;crossed[u][t]=y;n=Yz 6,n+1);}xc[u]=n;}Wl braid(Yx,RNG&r,Uh&m,Zc Yw,Zc bias Qq=U0(N),x=Kp+1 Zr!xc[u]||x>=N)Yb Zc y=Yh[crossed[u][U0(1+U0(xc[u]))]]Zr x>y)Qh(x,y)Zr!x||x+1>=y)Yb Zc a=0,b=0,c=0,d=0;Za Yf=-1e99;X5<scan;j++){Zw w=Kf Y9 i=1+Jb(w Wz*Yw)Wz Y9 k=(w&15)<(Z0)bias?i:1+Jb(w>>8 Vo)*Yw)>>16)Y9 A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zr!A||A<0||B>=C||D>=N X3 f=w&16?crossVal(s,A,C):crossVal(s,B,D);ll Xa=(Yo[D]-Yo[B])*(Ys[C]-Ys[A])-(Ys[D]-Ys[B])*(Yo[C]-Yo[A])Vi q=f-Xa*Jk;if(q>Yf)Yf=q,a=A,b=B,c=C,d=D,Km=Xa;Vl!a)Yb X4=2;Ur=a;Kc=b;Ud=d-1;m.j=c;Z3 add=Xu i,Zc j Z9 x=Ux-1],y=Z4[j-1],v=Ux],w=Z4[j];Zk l=sr(x,v),h=sr(y,w),t=sr
(x,w),z=sr(y,v);Ja+=Jb t&Vf+(z&Vf)-Jb l&Vf+(h&Vf);Jc+=Jb t Vr+(z Vr)-Jb l Vr+(h Vr);};add(a,c);add(b,d);Yv}Vh coins[4096];Vj multiK,nShift;Wl fan(Yx,RNG&r,Uh&m,Za U7,Za Zz,Za slack,Za&Wj){Zw a=Kf,b=Kf Y9 u=Jb Zw(Zk(a))*N)Wz Zr Zc(a>>Ki(a>>16 Vo)*na)>>16];Vk!(a&3)&&Wu)u=BADA[((a>>16 Vo)*Wu)>>16]Y9 i=Kp+1,e=tableQ[u][a>>35&31],v=e Vo;if(Zc(a>>46&7)<oldP&&Jd>=4){v=K0(a>>56)*Jd>>8]Zr v<0)Yb e=v Ws j=Vy Zr i==j||i-1==j)Yb Yt X1=e>>16&&(a>>40&3)?Yt(e Vr:Yt(a>>42&1)Zr X1?Xc(v,i-(i>j))>8:Xc(u,j-(i<=j))>8)Yb Zc x=i==N?N:Ux],y=!j?N:Z4[j-1];ll q=Yo[j]-Yo[i],p=Ys[j]-Ys[i]Vi P=Xl*Zz*p,Q=Xl*Zz*q;Zc gap=Zc(a>>43&7)<coalP?(X1?V9[v]:Uo[u]):1+Jb(a>>50)*nShift)>>14)Y9 mn=i<j?(X1?j+1:0):j+1,mx=i<j?(X1?N:i-1):i-1;if(mn>mx)Yb Zc k=X1?Yz mx,j+gap):Xh mn,i-gap);Zk l=Zm[Wf,h=Zm[u][x]+Zm[y][v];Va Vg=Yk*Kj;Za th=1/U7,Yf=0;Zc kept=-1;Zb t=0;t<multiK;t++Z9 w=k+(X1?t:-t)Zr w>mx||w<mn)w=X1?mn+t-1:mx-t+1;if(w<mn||w>mx)Xf Zc o=w?Z4[w-1]:N,d=w<N?Z4[w]:N;Zk ge=l+Zm[y][d]+Zm[o][x],old=h+Zm[o][d]Y9 dg=Zc(ge&Xk-Zc(old&Xk,dr=Zc(ge Ji-Zc(old Ji Vi Jl=coins[b&4095]*th;Za z=slack+dg*Vg-dr*2e-6-(Yo[w]-Yo[i])*P+(Ys[w]-Ys[i])*Q+Jl;if(z>Yf){Yf=z;Wj=Jl;kept=w;Ja=dg;Jc=dr;Xf}b>>=12;Vl kept<0)Yb k=kept;Ur=Yz{i,j,k});Ud=Xh{i,j,k})-1;Kc=i+j+k-Ur-Ud-1;Km=(Yo[k]-Yo[i])*p-(Ys[k]-Ys[i])*q;Yv}Vj maxBlock,extendC;Ze Yt lift(Yg,Zo&w,Za Jl,Us,RNG&r Xg=Ud+1;Yt Xd=b-a<c-b;if(Yz b-a,c-b)>4||c-a<3)Yb Zw keep[8]={};Z3&Qg=Xd?DESC_BS:ANC_BS;Z3 add=Xu v){Z3*p=&Qg[ANC_W*v]Yy z=0;z<ANC_W;z++)keep[z]|=p[z];}Y9 l=Xd?b:a,h=Xd?c:b;Ua=Xd?a:b;k<(Xd?b:c);k++)add(Xz)Y9 p Yj,t Yj,n=0,f=0;Yt spread=extendC&&U0(16)<extendC;Zc Qi=-1;Zb d=0;d<h-l;d++Z9 k=Xd?l+d:h-d-1,x=Xz;Yt force=keep[x>>6]>>(x&63)&1 Zr!force&&spread&&k==Qi){force=true;add(x);Vl force Xb n>=maxBlock)Yb t[n++]=x;if(spread&&((Xd?V9[x]:Uo[x])>1))Qi=k+(Xd?1:-1);}Y4 p[a+f++]=x;Vl!n||!f)Yb if(Xd){copy(Z4.Yl+a,Z4.Yl+b,p+a+f);copy(t,t+n,p+c-n);}Y4{reverse(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);copy(Z4.Yl+b,Z4.Yl+c,p+a+n)Ws dg=0,de=0,Vm=-w.Vu(m),u=Uw(a-1),v=u;ll po=Yo[a],dc Qx i=a;i<=c;i++Z9 x=i==c?Uw(c):p[i],y=Uw(i);Zk j=sr(u,x),k=sr(v,y);dg+=Zc(j&Vf-Zc(k&Vf;de+=Zc(j Vr-Zc(k Vr;u=x;v=y;if(i==c)Xf Zc d=Xc(x,i)Zr d>8)Yb Vm+=d*w.U8[x];dc+=(po-Yo[Yh[x]])*PIN[x];po+=O[x];Vl s.Xa+dc>B||dg*Kj*Yk-de*2e-6-Zz*dc*Xl+Jl<=Z1*Vm)Yb copy(p+a,p+c,Z4.Yl+a);s.W6(a,c-1);s.Xa+=dc;s.Gi+=dg;s.Ei+=de;s.syncGE();w.update(s,m,Vm);Yv}Vh shock[65536],therm,baseNoise;Vj lenG,keepG;Ze Yt heatBath(Yx,RNG&r,Uh&m,Za U7,Us,Za&Wj Z9 a=(Wu&&U0(4)==0)?(Yh[BADA[U0(Wu)]]+1)%N:U0(N)Y9 Wr=Yz N-a,U0(16)<keepG?V9[Z4[a]]:1+U0(lenG))Y9 b=a+Wr,Uc[b-1],lo0=0,hi0=N-Wr;Zb i=a;i<b;i++Qq=Ux];lo0=Xh lo0,Kd-i+a);hi0=Yz hi0,Qk-i+a)Yy v:V8[u])if(Vy<a)lo0=Xh lo0,Vy+1)Yy U2)if(Vy>=b)hi0=Yz hi0,Vy-Wr);Vl lo0>hi0)Yb Zc l=Uw(a-1),h=Uw(b);Z3 Xn=Xu i,Zc j){Zk z=sr(i,j);Zd Zc(z&Vf*Yk*Kj-Zc(z Vr*2.e-6;}Vi Q2=Zz*Xl*(Uy),beta0=Zz*Xl*(Ut)Vi c0=Xn(l,x)+Xn(y,h)-Xn(l,h)-Q2*Yo[a]+beta0*Ys[a];Z0 Vq=Kf Vo;Za T=therm/U7,ss=0;Zc Wt=-1;Za Yf=c0+T*baseNoise*shock[Kf Vo]-Yz 2.e-3,Z1*8)Yy k=lo0;k<=hi0+Wr;k++Xb(k>=a&&k<=b)||(k<a?k:k-Wr)<lo0||(k<a?k:k-Wr)>hi0 X3 i=Uw(k-1),j=Uw(k)Vi z=Xn(i,x)+Xn(y,j)-Xn(i,j)-Q2*Yo[k]+beta0*Ys[k]Vi nx=shock[(Vq+k)Vo]*T;if(z+nx>Yf)Yf=z+nx,Wt=k,ss=nx;Vl Wt<0)Yb Ur=Yz a,Wt);Ud=Xh b,Wt)-1;Kc=Wt<a?a:b;Wp;Wj=Xh 0.,ss);Yv}Vj invK,invQ Yj[12],nr Yj;Yc Jj{Vx v++Z9 n=0;Za Qf[12];Yd{if(Xt[Wf<-1e6 Wm x=Xt[Wf-Q2*res[u]Y9 t=Yz 11,n)Zr n==12&&x<=Qf[11]Zf Y7 t&&x>Qf[t-1])Qf[t]=Qf[t-1],invQ[v][t]=invQ
[v][t-1],t--;Qf[t]=x;invQ[v][t]=u;n=Yz 12,n+1);}nr[v]=n;}}Vj layers;Vh origin,extension,recovery;Vh weightR,limitR,pruneR,scal;Ze array<ll,3>oldKey[24];Vj Jm;Vj tick,timeoutR;Vh caution;Vj dead Yj Yj;Vj nextK,stepK;Z6 Yr turn(Kz,Zi Uh&m,Zc Xp Xb w.W7){Vp;Zd Ws*p=Jt+Ur,x=Kc-Ur,y=Ud+1-Kc,t Yj Zr x<y){Qm(t,p,Y8*x)Qu,p+x,Y8*y);Qm(p+y,t,Y8*x);}Y4{Qm(t,p+x,Y8*y)Qu+y,p,Y8*x);Qm(p,t,Y8*y)Ws was=w.Vd;w.Vd+=Xp;Zc Xv=was?w.Y5[Ur]:0;ll o=Yo[Ur],r=Ys[Ur]Yy k=Ur;k<=Ud;k++Jr=Xz;Z3&z=data0[v];Vy=k;Yo[W1=o+=z.o;Ys[W1=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Xt[k]=w.U8[v];w.D[k]=b*Xh 0,Xh l,h));w.Y5[W1=Xv+=w.D[k];Vl w.Vd Xb!was)fill(w.Y5+1,w.Y5+Ur+1,0)Zr!was)fill(w.Y5+Ud+2,w.Y5+N+1,Xv);Vk Xp)Ua=Ud+2;k<=N;k++)w.Y5[k]+=Xp;}s.W4;}Ze Yt chainStep(Kz,Zi Uh&m,Za room,Us,Zc J2 Z9 old=w.Vu(m);oldKey[J2]={s.Xa,s.Gi,s.Ei};Z3 no=[]Wn{Yb}Y9 v=w.Vm(s,m,old,no)Zr v==w.X8)Yb turn(s,w,m,v);room-=v*Z1;Zc cuts[3]={Ur,Ur+Ud+1-Kc,Ud+1}Y9 g=-1;Za low=1e5;Ua:cuts)if(k&&k<N Z9 x=Z4[k-1],y=Xz;Zk e=Zm[x][y]Vi z=(e&Xk*Kj*Yk-.002*((e Ji*Kj)Zr z<low)g=k,low=z;Vl g>0 Qq=Z4[g-1],v=Z4[g]Y9 limit=Yz J1[u],stepK)Y9 n=Yz invK,nr[v])Vi Yf=J2?-extension:0.,remain=0;Za bound=J2?-extension-limitR*scal:0.;Za ceiling=J2?pruneR*scal:0.;Uh more;Zc arg1=N,arg2=N;Zc Jn=limit+n;Zc trials=Jn?nextK:0;Zc z0=0,Wr=1;Zc a0=Z4[g-1],b0=Z4[g];Zk old=Zm[a0][b0]Yy t=0;t<trials;t+=2 Z9 z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;Zc i=g,j=g;if(z<limit)j=Yh[PREF[u*24+z]Vo];Y4 i=Yh[invQ[v][z-limit]]+1;Zc gap=Wr Zr++z0==Jn)z0=0,++Wr;if(i==j||i==j+1 X3 a=Yz i,j),b=Xh i,j)Y9 xi=i==g?a0:Ux-1],yi=i==g?b0:i==N?N:Ux],xj=j==g?a0:j?Z4[j-1]:N,yj=j==g?b0:Z4[j];Zk one=Zm[xi][yj],two=old+(i==g?Zm[xj][yj]:Zm[xi][yi]);ll po=Yo[i],pp=Ys[i],O2=Yo[j]-po,P2=Ys[j]-pp;Zc k0=i>j?Xh a+1,b-gap):Xh 0,a-gap),k1=i>j?Yz b-1,a+gap):Yz N,b+gap)Yy X1=0;X1<2;X1++Z9 k=X1?k1:k0;if(k==a||k==b Zf Uh h;Zc L=h.a=Yz a,k),D=Xh b,k),C=h.b=a+b+k-L-D;h.c=D-1;if(L==Ur&&D-1==Ud&&C==cuts[1]Zf if(!w.W7&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8)X3 xk=k?Z4[k-1]:N,yk=k<N?Xz:N;Zk A=one+Zm[xj][yk]+Zm[xk][yi],Z=two+Zm[xk][yk];h.dGi=Zc(A&Xk-Zc(Z&Xk;h.dEi=Zc(A Ji-Zc(Z Ji;h.dC=(Yo[k]-po)*P2-(Ys[k]-pp)*O2;Za rem=room+h.dGi*Kj*Yk-Kt*h.dEi-h.dC*Zz*Xl;Zc d=w.Vu(h)Zr rem+Z1*d<=bound X3 p=w.Vm(s,h,d,Xu z){Zd rem<=Z1*z+bound;})Zr p==w.X8||rem<=Z1*p+bound Wm Qw=room+deltaF(s,h,1,Zz)Vi gain=Qw-Z1*p;if(gain<=bound Zf array<ll,3>Wi{s.Xa+h.dC,s.Gi+h.dGi,s.Ei+h.dEi}Y9 ix=J2;Y7 ix<=Jm&&oldKey[ix]!=Wi)ix++Zr ix<=Jm Zf if(gain>0 Xb!Y1,h)Zf turn(s,w,h,p);Yv}{Z3 weak=Xu x,Zc y Xb x==N||y==N)Zd 0.;Za q=res[x]+bid[y];Zk e=Zm[x][y];Zd q-(e&Xk*Kj*Yk+.002*((e Ji*Kj);}Vi opt=Xh{weak(xi,yj),weak(xj,yk),weak(xk,yi)});gain+=Yz ceiling,weightR*opt)Zr gain<=Yf X3 x=Z4[L],y=Z4[D-1]Zr tick-dead[x][y]<timeoutR)gain-=caution*scal;if(gain<=Yf||!Y1,h)Zf Yf=gain;more=h;remain=Qw;arg1=x;arg2=y;bound=Xh bound,Yf-ceiling);}}Vl more.b Xb chainStep(s,w,more,remain,Zz,Z1,J2-1))Yv dead[arg1][arg2]=tick;}}Uh inv;inv.a=Ur;inv.c=Ud;inv.b=cuts[1];inv.dC=-Km;inv.dGi=-Ja;inv.dEi=-Jc;turn(s,w,inv,-v);Yb}Yq Survival{Zc seen=0,n Yj,Xx Yj;Yr update(Yx){++seen Qe Qq=Xz,v=Uw(k+1)Zr n[u]&&Xx[u]==v)n[u]++;Y4 n[u]=1,Xx[u]=v;}}Za strength Y2 Kb n[a]&&Xx[a]==b?Yz 1.,Za(n[a])/Xh seen,1)):0.;}}Wa;Yq Trellis{using U64=Zw;Ze Ub M=3841,H=8192,K=12288,J=4096;Yq Arc{J4 v,Qi;};Yq Front{Zc tail,Y3;Za score;};Yq Set{U64 Wi;Zc head;ll Wb;U64 sig;};Yq Map{Set Wv[M+1]Y9 Y0=0;Zc Qg[H]={};X6 Ww[4][J],Y3[4][M+1];Yr Wy){Y0=0;memset(Qg,0,sizeof(Qg));memset
(Ww,0,sizeof Ww)Ws slot(U64 x){Z0 g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Y7 Qg[g]&&Wv[Qg[g]].Wi!=x)g=(g+1)&(H-1);Zd g Ws add(U64 x,U64 sig=0 Z9&i=Qg[slot(x)]Zr!i){i=++Y0;Wv[i]={x,-1,0,sig}Yy b=0;b<4;b++){Z3&w=Ww[b][(sig>>(b*12))&(J-1)];Y3[b][i]=w;w=i;}}Zd i;}}tables[2];Front line[2][K];Arc choice Yj[K];X6 p[M]Yj;U64 Wi[512],U5[M],tag Yj,trace[M]Y9 n=0;Zc Wx=3840;Za Xv=0.283,Y3=Xv;Trellis(){RNG r(93979)Yy z=0;z<512;z++){Wi[z]=(Kf&~511ull)|z;if(z<505)tag[z]=Kf&~(U64(J-1)<<((z&3)*12));}}Yr save(Yx,Za Uv Xb Uv<Y3||n>=Wx||n>=M-1)Zd;copy_n(Jt,N,p[n++]);Y3+=(.985-Xv)/Wx;}Yr solve(Zl,Za stop,Zc Wc=0,Za Zz=1.){copy_n(Jt,N,p[n])Y9 r=n+1-Wc;Wd(U5,r,0);Wd(trace,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->Wy);x->Wv[x->add(0)].head=0;u[0]={N,-1,0}Vi V4=Yk*Kj;Za Yf=Wg;Zc end=-1,idx=-1;Za Wj=0;Z3 w=[&]Y2{Zk h=Zm[a][b];Zd(h&Xk*V4-(h Ji*Kt;}Y9 by[M]Qe Xb!(k&3)&&Zp>stop)Xf y->Wy)Yy j=0;j<r;j++Jr=p[j+Wc][k];U5[j]^=Wi[v];trace[j]^=tag[v];by[j]=y->add(U5[j],trace[j])Ws q=0;Zc ref=Xz,Q3=k?Z4[k-1]:N;Wj+=w(Q3,ref)-Yo[k]*PIN[ref]*Xl*Zz;Zb h=1;h<=x->Y0;h++){Set&Q5=x->Wv[h]Zr Q5.head<0 Zf Zb b=0;b<4;b++)Zb t=y->Ww[b][(Q5.sig>>(12*b))&(J-1)];t;t=y->Y3[b][t]){U64 Xp=Q5.Wi^y->Wv[t].Wi;Zc z=Xp&511 Zr(z&3)!=b||z>=N||Xp!=Wi[z]||lo[z]>k||hi[z]<k Wm Qw=-1e30;Zc arg Qx i=Q5.head;i>=0;i=u[i].Y3 Qj f=u[i].score+w(u[i].tail,z)Zr f>Qw)Qw=f,arg=i;}Qw-=Q5.Wb*PIN[z]*Xl*Zz;Set&to=y->Wv[t];to.Wb=Q5.Wb+O[z]Zr q>=K Zf choice[k][q]={(J4)z,(J4)arg};v[q]={z,to.head,Qw};to.head=q;if(t==by[r-1]Z9 Xx=k+1<N?Z4[W1:N;Za f=Qw-Wj+w(z,Xx)-w(ref,Xx)Zr f>Yf)Yf=f,end=k,idx=q;}++q;}Vl!q)Xf Qh(Jf;Qh(x,y);Vl end<0)Zd;Z3 ans=Z4;Ua=end;k>=0;k--){Z3 a=choice[k][idx];idx=a.Qi;ans[k]=a.v;Vl X0(ans)&&scoreF(ans)>s.F()+Wg Xb fullCost(ans)<=B)s.Wy ans),Ym Vk Zz<2.5&&Zp<stop)solve(s,stop,Wc,Zz==1.?1.5:2.5);}}};Ze Trellis net;Yq Flow{Zw known Yj[8]={};X6 Qi Yj={},place Yj={}Y9 periods=0;Za turn=1.,nov=1.,response=1.,switched=-1.;Yr observe(Yx,Za X2 Z9 dif=0,add=0,dist=0 Qe Qq=Xz,v=k==N-1?N:Z4[W1;Zw&Qg=known[u][v/64],h=Qb(v&63);dif+=v!=Qi[u];add+=!(Qg&h);Qg|=h;dist+=Yz 12,abs(place[u]-k));place[u]=k;Qi[u]=v;Vl++periods==1)Zd;Za z=dif+.03*N;turn+=.2*(Za(dif)/N-turn);nov+=.2*(add/z-nov)Vi movement=Ul dist/(9.*z)-(1.23-.46*X2),-.55,.55);response=exp(0.5625*movement)Vi detect=nov;if(switched<0&&X2<origin&&X2>=.18&&detect<0.07){switched=X2;origin=X2;}}}flow;Yq Pivot{Zc mode=1,extent=12,outer=5;Zc every=2048,bias=5;Za heat=.35,Xv=.28;Yq Option{ll Xa;Za Wi;Zc cut,gain,risk,Xp;};Yq List{Option a[16]Y9 n,edge;Yr put(Option q Z9 j=n++;Y7 j&&a[j-1].Wi<q.Wi)a[j]=a[j-1],--j;a[j]=q;}};Yq Pick{Uh m;Zc mid=0,Xp=0;Za Xn=0,Wi=0;};Vh jitter(Za amp,Z0 seed,Zc u,W2 amp*shock[((seed^Z0(u*509+v))*0x9e3779b9u)>>16];}Yt choose(Yx,Zi Zo&w,Zc h,Us,Za Jl,Za scatter,Z0 seed,Pick&ans){List Xy[41],Xd[41]Y9 sizes[2]={};Va V4=Yk*Kj;Zi Yt clean=Qsum+s.G>=1.;V5 f=Z4[h-1],t=Z4[h];Z0 base=Zm[f][t]Yy X1=0;X1<2;X1++Z9 n=X1?N-h:h;Z3 groups=X1?Xd:Xy;Zb Q6=0;Q6<=Yz n-1,extent);Q6++Z9 i=X1?h+Q6:h-Q6;Zc u=X1?Ux]:Ux-1]Zr Xc(u,h-1+X1)>8||(!Q6&&mode==2)Zf Z3&q=groups[sizes[X1]];q.n=0;q.edge=u Zr!Q6)q.put({0,0,h,0,0,0});Y4 Zb Wr=1;Wr<=Yz n-Q6,outer);Wr++Z9 c=X1?i+Wr:i-Wr;Uh m;Ur=X1?h:c;Kc=i;Ud=(X1?c:h)-1 Zr!Y1,m))Xf Zc Xp=w.Vm(s,m,w.Vu(m),[]Wn{Yb})Zr Xp==w.X8 X3 p=c?Z4[c-1]:N,d=c<N?Z4[c]:N;Z0 old=Zm[p][d]+Zm[Ux-1]][Ux]];Z0 fresh=X1?Zm[p][t]+Zm[Ux-1]][d]:Zm[p][Ux]]+Zm[f][d]Y9 g=Zc(fresh&Xk-Zc(old&Xk,r=Zc(fresh Ji-Zc(old Ji;ll money=(Yo[Ud+1]-Yo[i])*
(Ys[i]-Ys[Ur])-(Ys[Ud+1]-Ys[i])*(Yo[i]-Yo[Ur]);q.put({money,g*V4-r*Kt-money*Zz*Xl-Xp*Z1,c,g,r,Xp});Vl q.n)++sizes[X1];}}Zb Ui<sizes[0];a++)Zb b=0;b<sizes[1];b++){Z3&x=Xy[a];Z3&y=Xd[b]Y9 u=x.edge,v=y.edge Zr(u==f&&v==t)||(mode==3&&u!=f&&v!=t)Zf Z0 e=Zm[Wf Y9 g=Zc(e&Xk-Zc(base&Xk,r=Zc(e Ji-Zc(base Ji Vi center=g*V4-r*Kt+Jl;Za noise=jitter(scatter,seed,Jf Vi Qy-1.e-12;Ya<x.n;i++){Z3&l=x.a[i]Zr clean&&l.Wi+y.a[0].Wi<cutoff)Xf X5<y.n;j++){Z3&z=y.a[j]Zr clean&&l.Wi+z.Wi<cutoff)Xf Uh m;Ur=l.cut;Ud=z.cut-1;Kc=Kp+1;m.j=Vy;Ja=g+l.gain+z.gain;Jc=r+l.risk+z.risk;Km=l.Xa+z.Xa;Zc Xp=l.Xp+z.Xp;Za d=Uj,1,Zz)-Z1*Xp;if(d+Jl<=0 Wm Vd=d+Jl+noise;if(Vd>ans.Wi)ans={m,h,Xp,d,Vd},Qy-1.e-12;}}}Zd ans.mid!=0;}Yc apply(Kz,Zi Pick&ans){Z3&m=ans.m;Zc h=ans.mid;Z3 b=Z4.Yl Zr Kc<h)rotate(b+Ur,b+Kc,b+h)Zr m.j>h)rotate(b+h,b+m.j,b+Ud+1);s.W6(Ur,Ud);s.W4;w.update(s,m,ans.Xp);}Yt drive(Kz,RNG&r,Za U7,Us Z9 h=1+U0(N-1)Zr Wu&&U0(8)<bias)h=Yz N-1,Yh[BADA[U0(Wu)]]+1);Pick a;Z0 seed=Kf Zr!choose(s,w,h,Zz,Z1,coins[seed&4095]/U7,heat/U7,seed,a))Yb apply(s,w,a)Zr!w.Vd)Ym Yv}};Yc refreshValues(Yx){Zb Ui<N;++a){BESTV[a]=-1e9;Zb c:X7[a])BESTV[a]=Xh BESTV[a],sv(a,c)*Yk V7(a,c)-gammaX*bid[c]);}}Yc mirror(Kz,Z0 Zu){mirrored=!mirrored;Qh(O,PIN);Qh(V8,succ);Qh(ANC_BS,DESC_BS);reverse(topo.Yl,topo.Ql);Uf Z9 l=lo[i];lo[i]=N-1-hi[i];hi[i]=N-1-l;data0[i]={Zc(O[i]),Zc(PIN[i]),X6(lo[i]),X6(hi[i])};Qh(res[i],bid[i]);xc[i]=0;X5<i;j++){Qh(SR[i*N+j],SR[j*N+i]);Qh(merit[i][j],merit[j][i]);Qh(tax[i][j],tax[j][i]);Qh(Xt[i][j],Xt[j][i]);Qh(dead[i][j],dead[j][i]);}}Zb t=0;t<Jd;t++Z9 a Yj;Wd(a,N,-1);Ye Jr=K0 t]Zr v>=0)a[v]=u;}Yd K0 t]=a[u];}Z3 flip=[&](Zs&x){reverse(x.p.Yl,x.p.Ql);x.W6(0,N-1);};Qh(V9,Uo)Zr Wa.seen){Survival tmp{};tmp.seen=Wa.seen;Wd(tmp.Xx,N,-1)Ug a++Z9 b=Wa.Xx[a]Zr b>=0)tmp.Xx[b]=a,tmp.n[b]=Wa.n[a];}Wa=tmp;Vl flow.periods Z9 old Yj;Wd(old,N,N)Ug a++){old[flow.Qi[a]]=a;flow.place[a]=N-1-flow.place[a];}copy_n(old,N,flow.Qi)Ug a++){flow.known[a][N/64]&=~(Qb(N%64))Yy b=0;b<a;b++){Z3&x=flow.known[a][b/64];Z3&y=flow.known[b][a/64]Zr((x>>(b%64))^(y>>(a%64)))&1)x^=Qb(b%64),y^=Qb(a%64);}}}flip(s);flip(Kk);w.Wy s)Qe)w.Y5[W1=w.Y5[k]+w.D[k];Ya<net.n;i++)reverse(net.p[i],net.p[i]+N)Y9 lower Yj,upper Yj;Ye Z9 a=Kd,b=Qk Yy v:V8[u])a=Xh a,Vy+1)Yy U2)b=Yz b,Vy-1);lower[u]=a;upper[u]=b;}Va local=.47,dis=.65,Xa=.72;Yd Vx v++)if(Xt[Wf>-100. Z9 i=Kp,j=Vy;Z3 penalty=Xu a,Zc k,Zc d Z9 Wt=k-(d<k)Vi charge=Za((Yo[k]-Yo[d])*PIN[a]-(Ys[k]-Ys[d])*O[a])*Xl;Zc gap=Xh 0,Xh lower[a]-Wt,Wt-upper[a]));Zd Xa*Ul charge,-.4*scal,2.*scal)+dis*scal*Yz 1.,.24*gap);}Vi fee=Yz penalty(u,j,i),penalty(v,i+1,j));Xt[Wf=sv(Jf*Yk-.002*rv(Jf-.075*tax[Wf-local*(fee+scal*.55*abs(i-j)/N);}Js;initQ(Zu);Jj;Jw;}Ze Ub archEvery=32,archLen=5;Ze constexpr Za archStart=.29,archHeat=1.3;Ze Yt arch(Kz,RNG&r,Za U7,Us Qq=U0(N)Zr Wu&&U0(3)==0)u=BADA[U0(Wu)]Y9 v=tableQ[u][U0(32)]Vo;if(U0(3)==0&&nr[u]){v=u;u=invQ[v][U0(Yz nr[v],5))]Ws b=Kp+1,c=Vy Zr b+2>c)Yb Zc l=Yz b,1+U0(archLen)),q=Yz N-c,1+U0(archLen))Zr U0(2))l=Uo[u]Zr U0(2))q=V9[v]Y9 a=b-l,d=c+q;if(a<0||d>N)Yb Zc lo0=Xh{b+1,Kd-4,Vv-5}),hi0=Yz{c-1,Qk+6,Vs+5})Zr hi0<lo0)Yb ll L=Ut,R=Yo[d]-Yo[c],P=Uy,Q=Ys[d]-Ys[c]Y9 Uc[d-1],i=a?Z4[a-1]:N,j=d==N?N:Z4[d],f=Z4[b],t=Z4[c-1];Z0 add=Zm[i][f]+Zm[t][j]+Zm[Wf;Z0 sub=Zm[i][x]+Zm[u][f]+Zm[t][v]+Zm[y][j]Vi temp=archHeat/U7;Za Yf=0;Pivot::Pick ans;Zb h=lo0;h<=hi0;h++Z9 k=Z4[h-1],z=Z4[h];Z0 A=add+Zm[k][x]+Zm[y][z],B0=sub+Zm[k][z];Uh m;Ur=a;Kc=b;m.j=c;Ud=d-1;Ja=Zc
(A&Xk-Zc(B0&Xk;Jc=Zc(A Ji-Zc(B0 Ji;Km=(Yo[h]-Yo[b])*P-(Ys[h]-Ys[b])*L+(Ys[c]-Ys[h])*R-(Yo[c]-Yo[h])*Q;Za credit=coins[Kf&4095]*temp;Za raw=Ja*Yk*Kj-Jc*2.e-6-Km*Zz*Xl+credit;if(raw+Z1*w.Vu(m)<=Yf Zf Uh p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;Z3 no=[]Wn{Yb}Y9 Xy=w.Vm(s,p,w.Vu(p),no)Zr Xy==w.X8 X3 Xd=w.Vm(s,p2,w.Vu(p2),no)Zr Xd==w.X8 Wm Xp=Uj,1,Zz)+credit-Z1*(Xy+Xd)Zr Xp<=Yf||!Y1,p)||!Y1,p2)Zf Yf=Xp;ans={m,h,Xy+Xd,Xp,Xp};Vl!ans.mid)Yb Pivot::apply(s,w,ans)Zr!w.Vd)Ym Yv}Yq Drift{J4 lag[32]Yj;Zc at=0;Za ema=-1;Za observe(Yx,Zc n,Za goal,Zc Ks,Za target,Za Q2 Z9 different=0,index=at++%n;Uf Qq=Ux],v=Uw(i+1);different+=lag[index][u]!=v;lag[index][u]=v;Vl at<=n)Zd 1.;Za ratio=(different+.05*N)/(Ks+.05*N)Vi ref=(N*(1.-exp(-target*8192*n*.46/N))+.05*N)/(goal+.05*N)Vi rel=Ul ratio/ref,.35,2.5)Zr ema<0)ema=rel;ema+=.17*(rel-ema);Zd pow(ema,Q2);}}drift;Yc anneal(Zl,X9,Za Zy,Za heat=V3,Za mu0=0.0 Xb heat>.5&&N>=50)edgePrices(V0 s.G));Va curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;V5 mode=1,Yw=4,bias=6;Va factor=2.09,initprice=0.71,pEnd=0.747;scan=2;term=.6;Za qq=1./QG_EST;Jk=29000/(qq*100+.002);W3){xc[i]=0;X5<N;++j)merit[i][j]=Zc(Jk*(qq*sv(i,j)-.002*rv(i,j)));}Jk*=Xl;Va live=0.874,kept=1.4,rho=.27,lambda=.05;Za ema=-1;Zc hist Yj;Uf)hist[Ux]]=Uw(i+1);V5 chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Za&d:shock Qj u=(Zv(1048576)+.5)/1048576.;d=-log(-log(u));}weightR=.9;limitR=.5;pruneR=.7;scal=Uu;layers=7;recovery=2.18;nextK=30;stepK=5;origin=.34;Va grantW=0.76,gateW=1,radiusW=1.5;V5 freq=8;caution=.6;timeoutR=17;Va lose=2.52;invK=stepK;if(invK&&N>=50)Jj Vi X2=0;Va ramp=lose*1.875,pivot=.018;V5 liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Ya<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP=5;conf=1.5;Q3=.06;rent=.05;Zi Yt adapt=N>=20,Xq=heat>0.5;if(Xq){Jd=Xi.slot=0;Wd(V9,N,1);Wd(Uo,N,1);}Za Vg=0.001+38.0*Yz 0.01,Yk)Vi T0=adapt?Vg*(Xq?0.38:0.135):heat*estimateT0(s,Vc,1)Vi Tend=adapt?Vg*0.055:T0*1e-4;Za U7=V3/T0,adj=0.0;long Xx=0;Za Xv=Zp,invDur=V3/Xh 1e-9,Zy-Xv);Ym long Uz=0,Ve=0;Zo win;Zs peak;Za high=-Z8;Zc arcs=0 Zj Zi Z3&Qg:succ)arcs+=Zc(Qg Yi);Zi Z0 Zu=N<50?0u:(4*arcs<N?6:13);V5 fq=15-mode;if(Zu)initQ(Zu);Yt soft=Xq&&Zu&&s.Xa<=B;if(soft){Wd(win.U8,N,4);win.Wy s);win.W7=true;Yd if(Kd||Qk!=N-1)win.W7=Zt}Za control=V3;Zc Wk=0;Va extra=(Xq&&Zu)?initialExtraPrice(s):0.0;Za Z1=0.0,Zz=V3;Z3 closeWindows=[&](){soft=false Zr!Qs)Zd;Z3 p=Q0(Z4)Zr X0(p)&&V2<=B)s.Wy p);Y4 s=Kk;Qs=0;Ym}Vi nextMerge=.625;Za reflect=.45;constexpr Za sens=.92,goalTune=1.1,startLag=.28;Ub tau=15;Ze Pivot dual;RNG pivotRng(Vc.s^0xabb195c18ULL)Zj;;Ve++Xb(Ve&255)==0 Qj t=Zp;tick=1+timeoutR+Zc(Ve>>10)Zr t>Zy)Xf Za Uv=(t-Xv)*invDur;X2=Uv;if(soft&&Uv>=reflect&&Uv<.956&&!(Ve&16383)){reflect+=.25;mirror(s,win,Zu);high=-1e20;Z3 invert=[](Z3 Qg Z9 Qi Yj;Wd(Qi,N,-1);Uf)if(Qg[i]>=0)Qi[Qg[i]]=i;copy_n(Qi,N,Qg);};invert(hist);Yn<Yz tau,drift.at);k++)invert(drift.lag[k]);Vl soft&&Uv>=archStart&&!(Ve&(archEvery-1)))X5<Xh 1,256/archEvery);j++)Uz+=arch(s,win,Vc,U7,Zz,Z1)Zr soft&&dual.mode&&Uv>=dual.Xv&&Uv<.982&&!(Ve&(dual.every-1))&&dual.drive(s,win,pivotRng,U7,Zz,Z1))++Uz;if(Xq&&Zu&&Uv>=.08+Wa.seen*.15)Wa.update(s)Zr Xq&&Zu&&!(Ve&16383))flow.observe(s,Uv)Zr Xq&&Zu)net.save(s,Uv)Zr Xq&&Zu&&Uv>=nextMerge&&Uv<.975&&!Ue){nextMerge+=.085;Zs b=Kk;Za f=U6;net.solve(b,Zy,Xh 0,net.n-960))Zr U6>f+Wg&&U6-s.F()+Z1*Qs>(Zz-1)*(Kk.Xa-s.Xa)*Xl){s=Kk;if(soft){Qs=0;win
.Wy s);}}Vl N>=20&&(Ve&16383)==0 Xb!Ve||(Ve&Vf==0)Jw;Vl Zu Xb(Ve&8191)==0)updateCoalitions(s,Vc)Zr Xq&&(Ve&4095)==0 Qj f=s.F()Zr f>high){peak=s;high=f;Vl(Ve&Vf==0){Xi.save(peak);high=-Z8;}Vl(Ve&511)==0 Qq=Jb Ve>>8)%N);rerank(s,u);rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,Zu);fillQ((u+1)%N,Zu);Vl Xq)Zz=V3+initprice*extra*Xh 0.0,V3-Uv/pEnd);Vk mu0>0.0)Zz=V3+mu0*Xh 0.0,V3-1.2*Uv);Vl soft Qj u=Uv/stopsoft;if(u>=V3)closeWindows();Y4{if(Ve&&!Qs)++Wk;if(Ve&&(Ve&8191)==0){control=Ul control*exp(.10*(CH*.18-Wk/32.0)),.04,4.0);Wk=0 Zr!win.W7&&(Ve Vo)==0)win.adjust(s);}Z1=Vg*.075*.25*control*pow(2.0/.075,u*u);}Vl adapt&&Ve&&(Ve&8191)==0 Qj rate=(Uz-Xx)/8192.0;Za decay=Zu&&Xq?fade:0.01;Za target=factor*(Zu?1.2:V3)*(Xq?0.019:0.003)*pow(decay,Uv*(1+curve*(1-Uv))*cooldown)Y9 changes=0;Uf Z9&h=hist[Ux]],v=Uw(i+1);changes+=h!=v;h=v;}Za goal=N*(1-exp(-kept*target*8192/N))Vi ratio=changes/(goal+.02)Zr Xq&&Zu){ratio*=flow.response;if(Uv>=startLag)ratio*=goalTune*drift.observe(s,tau,goal,changes,target,sens);Vl ema<0)ema=ratio;ema+=(ratio-ema)*rho;Za step=Ul-lambda*log(.025+live*ema+(1-live)*rate/(target+1e-6)),-.06,.06);adj=Ul adj+step,-1.8,V3);Xx=Uz;}U7=V3/(T0*pow(Tend/T0,Uv)*exp(adj));}extension=recovery/U7;Uh m;Za Wj=-1;if(Zu&&Ve%GRate==0 Xb!heatBath(Ju,U7,Zz,soft?Z1:0,Wj)Zf}Vk Zu&&(Vc.s>>60)<(Z0)mode Xb!((Vc.s&7)?braid(Ju,Yw,bias):four(Ju,Yw,bias))Zf}Vk Zu&&Jb Vc.s>>60))<mode+fq Xb Wn(Vc.s>>48&15)<chance Xb!fan(Ju,U7,Zz,Z1*Yz 10,Qs),Wj)Zf}Vk!quick(Ju)Zf}Vk!propose(Ju,Zu)Wm d=Uj,1,Zz)Zr soft Z9 old=win.Vu(m)Vi Jl=Wj>=0?Wj:coins[Vb&4095]/U7;Z3 rescue=[&](Za bump Xb X4||X2<pivot)Zd;Za grant=Jl*(lose+X2*X2*ramp)Zr X2>=origin+.01&&d+grant<=bump&&Jb Vc.s>>34)&15)<freq Xb d+grant+radiusW*scal<=bump)Zd;Z3 loss=[&]Y2{if(a<0||b>=N)Zd 0.;Zc Uc[b];Zk e=Zm[x][y];Zd res[x]+bid[y]-(e&Xk*Kj*Yk+(e Ji*Kt;}Vi opt=Xh{loss(Ur-1,Kc),loss(Ud,Ur),loss(Kc-1,Ud+1)});grant=gateW*grant+grantW*opt;Vl d+grant>bump&&Y1,m)){Jm=X2>=origin?layers:0;if(chainStep(s,win,m,d+Jl,Zz,Z1,Jm)){++Uz Zr!Qs)Ym}}}Zr d+Jl+Z1*old<=0){rescue(0);Zh}Z3 U9=Xu x){Zd d+Jl<=Z1*x;}Y9 Xp=win.Vm(s,m,old,U9)Zr Xp==Zo::X8||U9(Xp)Zf if(!(X4==2?fourPrec(Ke:X4?precedenceSwap(Ke:Y1,m))Xb!X4&&Zc(Vc.s>>50&15)<liftR&&lift(s,m,win,Jl,Zz,Z1,Vc)){Uz++Zr!Qs)Ym}Zh Vl!X4)turn(s,win,m,Xp);Y4{Vp;win.update(s,m,Xp);}}Y4{if(d<0&&d+(Wj>=0?Wj:coins[Vb&4095]/U7)<=0 Zf if(!Q4(Ke Zf Vp;}Uz++Zr!Qs&&(d>0||soft||Zz!=V3)&&s.Xa<=B)Ym}closeWindows();Ym Wu=0;}Ze uint16_t J5 Yj Yj;Vj Vn=0;Yc buildNetEdges(Xb!net.n){Vn=0;Zd;}W3)memset(J5[i],0,sizeof(uint16_t)*N)Yy r=0;r<net.n;++r){Zi X6*Qg=net.p[r];Yn+1<N;++k)J5[Qg[k]][Qg[W1]++;}Vn=net.n;}Z6 Za J6 Y2{if(a<0||b<0||a>=N||b>=N||!Vn)Zd 0.0;Zd Yz V3,Za(J5[a][b])/Vn);}Yq Band{using U64=Zw;Yq Kl{U64 a,b;Kl operator&(Kl x)Kb{a&x.a,b&x.b};}Kl operator|(Kl x)Kb{a|x.a,b|x.b};}Yr mark(Zc k){(k<64?a:b)|=Qb(k&63);}Yr del(Zc k){(k<64?a:b)&=~(Qb(k&63))Ws Ww()Kb a?Xm(a):64+Xm(b)Ws pop(Xb a Z9 i=Xm(a);a&=a-1;Zd i Ws i=Xm(b)+64;b&=b-1;Zd i;}Yt has(Zc k)Kb((k<64?a:b)>>(k&63))&1 Ws Y0()Kb __builtin_popcountll(a)+__builtin_popcountll(b);}operator Yt()Kb a||b;}};Ze Kl Y5(Zc i){Zd{i<64?(Qb i)-1:~0ULL,i<=64?0ULL:(Qb(i-64))-1};}Ze Ub M=128,H=1<<16,W=1024,K=24;Yq Job{Zc at,to,early,late,Q5,Xx,Wr,Zy;ll o,p;Kl V8,pref;};Yq Line{Kl rem,due;Zc tm,Xx;Z0 hash;Za Xn;};Yq Ed{Za raw,f;Z0 code;Zc src;J4 J7;};Yq Back{J4 father,J7;}Y9 Yw=244,degree=15,Jn=112,cap=6;Za W8=1.;Za fee=0.188,noise=.044,alpha0=.24,disp=.12
;Zc cutbin[W*(K+8)]Vi margin=.11,bins=126;Za noise0[4096]Vi wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Yj={}Y9 tries=5,land=2;Za breadth=1.04,capRange=.6,wide=1.4;pair<Zc,Zc>select(Yx,X9 Z9 n=Yz{N,126,Jn/2+Zv(Jn)})Zr Qd>=chance Z9 Xv=Zv(N-n+1)Zr Zv(5)==0)Xv=Zv(2)?0:N-n;Wd(brk,N,1);Zd{Xv,Xv+n}Ws Y0=Yz land,(n+10)/11)Vi unit=Uu,cash Yj,Qw Yj;Zc Ku Yj,center[2]Y9 Xy=N,Xd Qx i=1;i<N;i++Z9 a=Ux-1],b=Ux]Vi ev=sv(Qt*Yk-.002*rv(Qt;cash[i]=(ev-grip*(res[a]+bid[b]))/unit+mix*(Vn?J6(Qt:Wa.strength(Qt);Ku[i-1]=i;}cash[0]=.5;Za g=1.e6;Zc Ww=Zv(N),V1=Zv(N)Yy r=0;r<tries;r++Z9 i=1+Zv(N-1),a=Ux-1]Y9 num=Yz J1[a],14)Zr!num X3 u=X7[a][Zv(num)]Y9 j=Kp Zr!j||abs(j-i)<n/6||abs(j-i)>capRange*N Wm b=cash[i]+cash[j]+(res[a]+bid[u]-sv(a,u)*Yk+.002*rv(a,u))/unit;if(b<g)Ww=i,V1=j,g=b;}center[0]=Ww;center[1]=V1;Za fuzz=wobble*(.5+Qd)Vi w=wide*Yz N,Xh n,Zc(n*(1+Qd))))Yy i=1;i<N;++i Z9 d=N;X5<Y0;j++)d=Yz d,abs(i-center[j]))Vi z=(d*Y0-.42*n)/w;Za near=z;Qw[i]=near+breadth*cash[i]-fuzz*shock[Vb Vo];brk[i-1]=0;}J3(Ku,Ku+n-1,Ku+N-1,[&]Y2{Zd Qw[a]<Qw[b];});Yn<n-1;k++Z9 i=Ku[k];Xy=Yz i,Xy);Xd=Xh i,Xd);brk[i-1]=1;}Xy=Xh 0,Xy-1);Xd=Yz N,Xd+1)Zr Xy<n/6)Xy=0;if(N-Xd<n/6)Xd=N;Zd{Xy,Xd}Ws generation=0,tab[H]={},loc[H],own Yj,Q7[M],Up;Z0 Wi[M]Vi Xn[M][M],share[M],Q3[M],V4,unit;ll po[M],pp[M]Y9 pi[M];Job J7[M];Ed pool[W*(K+8)];Line Xw[W],after[W];Back route[M][W];Band(){RNG gen(212733)Zj Z3&x:Wi)x=gen.Y3();}Za w Y2 Zi{Zk e=Zm[a][b];Zd(e&Xk*V4-(e Ji*Kt;}Yr prepare(Yx,X9,Zc l,Zc r,Yt rev){unit=Uu;V4=Yk*Kj;Zc m=0;Wd(own,N,-1)Yy i=l;i<r;Z9 j=i+1;Y7 j<r&&!brk[j-1])++j;Job&z=J7[m++];z.at=i;z.to=j;i=j;}Up=m;if(rev)reverse(J7,J7+m);po[0]=pp[0]=pi[0]=0;Ya<m;i++){Z3&z=J7[i]Y9 a=z.at,b=z.to;Zc low=0,high=N;Wo Qq=Xz;own[u]=i;low=Xh low,Kd-k+a);high=Yz high,Qk-k+a);}z.Wr=b-a;z.early=rev?r-high-z.Wr:low-l;z.late=rev?r-low-z.Wr:high-l;z.o=Ut;z.p=Uy Zr rev)Qh(z.o,z.p);z.Q5=Z4[rev?b-1:a];z.Xx=Z4[rev?a:b-1];po[i+1]=po[i]+z.o;pp[i+1]=pp[i]+z.p;pi[i+1]=pi[i]+z.Wr;Q7[i]=i;}sort(Q7,Q7+m,Xu i,Zc j){Zd J7[i].late<J7[j].late;});Ya<m;i++)J7[Q7[i]].Zy=i;Zc Vu=l?Z4[l-1]:N,Y3=r<N?Z4[r]:N;J7[m].Xx=rev?Y3:Vu;J7[m].Q5=rev?Vu:Y3;Z3 arc=[&]Y2{Zd rev?w(b,a):w(Qt;}Yy Ui<=m;a++Qq=J7[a].Xx,b=a==m?0:a+1,v=J7[b].Q5;Za z=arc(Jf;Q3[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(rev?bid[u]-res[v]:res[u]-bid[v]))+alpha0*(rev?bid[u]:res[u]));}Ya<=m;i++){Job&d=J7[i];d.pref={};d.V8={}Zr i<m)Ua=d.at;k<d.to;k++Jr=Xz Yy a:(rev?succ[v]:Vz))if(own[a]>=0&&own[a]!=i)d.V8.mark(own[a]);}Za Qf[K]Y9 nn=0,ind[K]Y9 k=i==m?0:i+1;X5<=m;j++Qj Vm=arc(d.Xx,J7[j].Q5)-Q3[j]+share[j?j-1:m]-share[i];Xn[i][j]=Vm/unit;if(Vn&&j!=m&&j!=i&&j!=k Qj ns=rev?J6(J7[j].Q5,d.Xx):J6(d.Xx,J7[j].Q5)Zr ns>0.01)Vm+=0.12*unit*ns;Vl j==m||j==i||j==k Wm z=Vm-disp*unit*(.014*abs(pi[k]-pi[j])+.2*Yz 4,Xh{0,J7[j].early-pi[k],pi[k]-J7[j].late})))Zr nn==degree&&Qf[nn-1]>=z X3 t=Yz nn,degree-1);Y7 t&&Qf[t-1]<z)Qf[t]=Qf[t-1],ind[t]=ind[t-1],--t;Qf[t]=z;ind[t]=j;nn=Yz nn+1,degree);}X5<nn;j++)d.pref.mark(ind[j]);}}Yr scan(Zl,X9,Zc l,Zc r,Yt rev,Za stop){prepare(s,Vc,l,r,rev)Y9 m=Up;Line*x=Xw,*y=after;x[0]={Y5(m),Y5(m),0,m,0,0}Y9 n=1,Yf=-1,ix=0;Za high=1.e-12,low=-1.;Zc owner=0,id0=-1;Za ev=fee*unit*(.4+1.2*Qd),eta=noise*unit*1.7*Qd Vi inv=W8*Xl/unit;ev/=unit;eta/=unit;Ya<4096;i++)noise0[i]=eta*shock[Vb Vo];Yn<m&&n;k++Xb!(k&3)&&Zp>stop)Xf Zc num=0;generation++Y9 counts[256]={}Vi floor=low-margin;Kl suffix={~Y5(k+1).a&Y5(m).a,~Y5(k+1).b&Y5(m).b}Yy j=0;j<n;j++){Z3&t=x[j];Kl a=
t.rem;Zc w=Q7[t.due.Ww()],expires=J7[w].late,at=t.tm;if(expires<at X3 v=t.Xx;Kl heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Y9 gaps=heads.Y0();Kl Kv=(heads|J7[v].pref)&a;Zc base=heads.Ww()Zr base+1<m&&a.has(base+1))Kv.mark(base+1)Zr expires==at)Kv={},Kv.mark(w);Y7 Kv Z9 i=Kv.pop();Z3&z=J7[i]Zr z.early>at||z.late<at||(i!=w&&expires<at+z.Wr)||(z.V8&a)X3 g=gaps+Zc(i&&a.has(i-1))+Zc(a.has(i+1))-1;if(g>cap Zf ll C=0;if(i!=base){Kl b=a&Y5(i);Y7 b Qq=b.Ww()Y9 e;if(u<64){U64 U5=(~b.a)&(~0ULL<<u)Zr U5){e=Xm(U5);b.a&=(~0ULL<<e);}Y4{e=64;b.a=0;}}Y4{U64 U5=(~b.b)&(~0ULL<<(u-64));e=64+Xm(U5);b.b&=(~0ULL<<(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Za d=t.Xn+Xn[v][i]-C*inv;Kl tail=a;tail.del(i)Zr tail.a==suffix.a&&tail.b==suffix.b Qj Xa=d+Xn[i][W1 Zr Xa>high)high=Xa,Yf=k,owner=j,id0=i;}Z0 h=t.hash^Wi[i]Y9 b=(h+Wi[i]*13585u)>>16;Za fit=d-ev*g+noise0[Vb&4095]Zr fit<floor&&n>Yw/2&&h!=0 X3 e;if(tab[b]==generation&&pool[loc[b]].code==h&&pool[loc[b]].J7==i){e=loc[b]Zr d<=pool[e].raw Zf counts[cutbin[e]]--;}Y4 tab[b]=generation,loc[b]=e=num++Y9 bin=84+Zc(Ul(fit-low)*bins,-84.,171.));counts[bin]++;cutbin[e]=bin;pool[e]={d,fit,h,j,(J4)i};}}Zc cap=Yw,minbin=255;Y7 minbin>0&&cap>counts[minbin])cap-=counts[minbin--]Zr num>=Yw)low+=(minbin-84)/bins;Y4 low=Xh-2.5,low-.2);n Qx Ui<num&&n<Yw;a++Z9 b=cutbin[a]Zr b<minbin||(b==minbin&&--cap<0)X3 j=n++;Z3&c=pool[a]Y9 i=c.J7;Z3&z=J7[i];Z3&t=y[j];t=x[c.src];route[k][j]={(J4)c.src,(J4)i};t.Xn=c.raw;t.rem.del(i);t.due.del(z.Zy);t.tm+=z.Wr;t.Xx=i;t.hash=c.code;}Qh(x,y);Vl Yf>=0 Z9 ids[M];ids[Yf]=id0;ix=owner;Ua=Yf-1;k>=0;k--){Z3 z=route[k][ix];ids[k]=z.J7;ix=z.father;}Z3 p=Z4;Zc a=rev?r-pi[Yf+1]:l;Yn<=Yf;k++){Z3&z=J7[ids[rev?Yf-k:k]]Yy j=z.at;j<z.to;j++)p[a++]=Z4[j];Vl!X0(p))Zd;if(V2>B)W8=Yz 32.,W8*1.35);Y4{W8=Xh 1.,W8*.91)Zr scoreF(p)>s.F()+1.e-12)s.Wy p),Ym}}}Yr apply(Zl,X9,Za stop){Y7 Zp<stop){Z3[l,r]=select(s,Vc)Y9 a=r-l;scan(s,Vc,l,l+a,Zv(2),stop);}}};Yc polish(Zl,Za Zy){Z7>firstSucc(N),lastPred(N);Yt improved=true;Y7 improved&&Zp<Zy){improved=Zt Zb Ui<N&&Zp<Zy;a++)Zb Wr=1;Wr<=4;Wr++)Zb dir=0;dir<2;dir++)Zb d=1;d<N;d++){Uh m;X4=0;if(dir==0){Ur=a;Kc=a+Wr;Ud=Kc+d-1;}Y4{Kc=a;Ud=a+Wr-1;Ur=a-d;Vl Ur<0||Ud>=N||Kc>Ud)Xf Wp Zr Uj,1)>Wg&&Q4(Ke){Vp;improved=true;}Vl Zp>=Zy)Xf W3 Z9 fs=N,lp=-1;Zb v:succ[Ux]])fs=Yz fs,Vy)Yy u:V8[Ux]])lp=Xh lp,Kp);firstSucc[i]=fs;lastPred[i]=lp;}Zb Ui+2<N&&Zp<Zy;++a Z9 x=Z4[a],cMax=Yz{N-1,hi[x],firstSucc[a]-1})Yy c=a+2;c<=cMax;++c Z9 y=Z4[c]Zr lo[y]>a||lastPred[c]>=a Zf Uh m{};X4=1;Ur=a;Kc=-1;Ud=c;deltaSwap(Ke Zr Uj,1)>Wg&&feasibleSwap(Ke){Vp;improved=true;Xf}}}}Ym}Yc considerRoute(Zs&W9,Qr&Wh){Zs Qa;Qa.Wy Wh);Yt improves=W9.Xa>B?Qa.Xa<W9.Xa:Qa.Xa<=B&&Qa.F()>W9.F()+Wg;if(improves&&X0(Wh)){W9=std::move(Qa);Yu(W9);}}Yc mergeChains(Zl,X9,Zc Xy,Zc Xd,Za costWeight){Yq Chain{Z7>jobs,required;Zg<ll>Wb{0};}Uq[2];Z7>color(N,-1),Qf(N,0)Y9 X1=0;V5 run=1+Zv(6)Yy k=Xy;k<Xd;Z9 stop=Yz Xd,k+1+Zv(run))Zj;k<stop;++k Jr=Xz;Chain&c=Uq[X1];color[v]=X1;c Qc.Ky;Qf[v]=Zc(c Qc Yi);c.Wb.Zn c.Wb.back()+Ko);}X1^=1;Vl Uq[1]Qc.Xe)Zd;Zb d=0;d<2;++d)Zb v:Uq[d]Qc Z9 need Qx u:Vz)if(color[u]==1-d)need=Xh need,Qf[u]);Uq[d].required.Zn need);}V5 n0=Uq[0]Qc Yi,n1=Uq[1]Qc Yi,stride=2*(n1+1);Va Xj=-1e100;Zg<Za>dp((n0+1)*stride,Xj);Zg<Z0 char>Qo(dp Yi,0);V5 Vu=Uw(Xy-1),after=Uw(Xd);Va gainWeight=V0 s.G);Z3 arc=Xu u,W2 gainWeight*sv(Jf V7(Jf;};dp[0]=dp[1]=0;Ya<=n0;++i)X5<=n1;++j Z9 Wc=i*stride+2*j,k=Xy+i+j;if(dp[Wc]==Xj&&dp[Wc+1]==
Xj X3 prev0=i?Uq[0]Qc[i-1]:Vu,prev1=j?Uq[1]Qc[j-1]:Vu;ll ctx=L0+Yo[Xy]+Uq[0].Wb[i]+Uq[1].Wb[j]Yy d=0;d<2;++d Z9 h=d?j:i,other=d?i:j;Zi Chain&c=Uq[d]Zr h==Zc(c Qc Yi)||c.required[h]>other X3 v=c Qc[h]Zr k<Vv||k>Vs Wm f0=dp[Wc]+arc(prev0,v),f1=dp[Wc+1]+arc(prev1,v)Y9 dest=d?Wc+3:Wc+stride;dp[dest]=Xh f0,f1)-costWeight*Za(ctx*Vw)/B;Qo[dest]=f1>f0;}}Zc i=n0,j=n1,off=i*stride+2*j;Zc d=dp[off+1]+arc(Uq[1]Qc.back(),after)>dp[off]+arc(Uq[0]Qc.back(),after);Z7>p=Z4;Ua=Xd-1;k>=Xy;--k Z9 Qi=Qo[i*stride+2*j+d];Kn=d?Uq[1]Qc[--j]:Uq[0]Qc[--i];d=Qi;}Um;}Yc frontierSearch(Zl,X9,Zc Yw,Zc maxRun,Za costWeight,Za Zy){Yq Unit{Zc begin,end,earliest,latest;ll Wb,Zz;};Zg<Unit>Up;Z7>owner(N)Ug Z9 b=Yz N,a+1+Zv(maxRun));Unit u{a,b,0,N,Ut,Uy}Yy h=a;h<b;++h Jr=Z4[h];owner[v]=Up Yi;u.earliest=Xh u.earliest,Vv-(h-a));u.latest=Yz u.latest,Vs-(h-a));}Up.Zn u);a=b;}V5 n=Up Yi;Yw=Yz Yw,n);V5 masks=1<<(Yw-1),Jn=2*Yw,Wv=masks*Jn;Va Xj=-1e100;Z7>needed(n*Yw,0)Yy Xw=0;Xw<n;++Xw)Zb t=0;t<Yw&&Xw+t<n;++t){Zi Unit&u=Up[Xw+t]Yy h=u.begin;h<u.end;++h)Zb p:V8[Z4[h]]Z9 idx=owner[p]Zr idx>=Xw&&idx!=Xw+t)needed[Xw*Yw+t]|=1<<(idx-Xw);}}Va V4=V0 s.G);Zg<Za>link(n*(4*Yw+1))Yy Ui<n;++a)Zb b=Xh 0,a-2*Yw);b<Yz n,a+2*Yw+1);++b Z9 x=Z4[Up[a].end-1],y=Z4[Up[b].begin];link[a*(4*Yw+1)+2*Yw+b-a]=V4*sv(x,y)V7(x,y);}Zg<Za>dp(Wv,Xj),Y3(Wv);Zg<Z0 J4>back((n+1)*Wv);Z7>Y0(masks),advance(1<<Yw)Yy m=1;m<masks;++m)Y0[m]=Y0[m>>1]+(m&1)Yy m=1;m<(1<<Yw);++m)advance[m]=(m&1)?1+advance[m>>1]:0;dp[Yw-1]Qx Q8=0;Q8<n;++Q8 Xb(Q8&7)==0&&Jv;fill(Y3.Yl,Y3.Ql,Xj)Yy m=0;m<masks;++m Z9 Xw=Q8-Y0[m]Zr Xw<0||Xw>=n X3 Q9=m<<1;if(n-Xw<Yw&&(Q9>>(n-Xw))X3 Wt=Up[Xw].begin;ll ctx=L0+Yo[Wt]Yy U5=Q9;U5;U5&=U5-1){Zi Z3&u=Up[Xw+Xr(U5)];Wt+=u.end-u.begin;ctx+=u.Wb Ws Jo=((1<<Yz Yw,n-Xw))-1)&~Q9 Zj;Jo;Jo&=Jo-1 Z9 t=Xr(Jo),b=Xw+t Zr(needed[Xw*Yw+t]&~Q9)||Wt<Up[b].earliest||Wt>Up[b].latest X3 combined=Q9|(1<<t),Q6=advance[combined],dest=(combined>>(Q6+1))*Jn+Yw+t-Q6;Za Yf=Xj;Zc Q3 Qx z=0;z<Jn;++z Qj Qw=dp[m*Jn+z]Zr Qw==Xj X3 a=Xw+z-Yw;if(a>=0)Qw+=link[a*(4*Yw+1)+2*Yw+b-a]Zr Qw>Yf){Yf=Qw;Q3=m*Jn+z;}Vl Yf==Xj Zf Yf-=costWeight*Za(ctx*Up[b].Zz)/B;if(Yf>Y3[dest]){Y3[dest]=Yf;back[(Q8+1)*Wv+dest]=Q3;}}}dp.Qh(Y3)Ws z=max_element(dp.Yl,dp.Yl+Jn)-dp.Yl Zr dp[z]==Xj)Zd;Z7>p(N)Y9 end=N;Zb Q8=n;Q8>0;--Q8 Z9 Xw=Q8-Y0[z/Jn],idx=Xw+z%Jn-Yw;Zi Z3&u=Up[idx];end-=u.end-u.begin;copy(Z4.Yl+u.begin,Z4.Yl+u.end,p.Yl+end);z=back[Q8*Wv+z];}Um;}Yc exactBudget(Zl Xb N>18||s.Xa<=B)Zd;V5 Wx=1<<N;Zg<ll>ctx(Wx,L0),Yf(Wx,B+1);Zg<Z0 char>Qo(Wx);Z7>need(N,0)Je)Zb p:Vz)Jg|=1<<p;Yf[0]Qx Vq=0;Vq<Wx;++Vq Xb Vq)ctx[Vq]=ctx[Vq&(Vq-1)]+O[Xr(Vq)]Zr Yf[Vq]>B X3 Wt=Qp(Vq)Yy Xy=(Wx-1)^Vq;Xy;Xy&=Xy-1 Jr=Xr(Xy)Zr(Jg&~Vq)||Wt<Vv||Wt>Vs Zf ll Xa=Yf[Vq]+ctx[Vq]*Wq Y9 dest=Vq|(1<<v)Zr Xa<Yf[dest]){Yf[dest]=Xa;Qo[dest]=v;}}Vl Yf.back()<=B){Z7>p(N)Y9 Vq=Wx-1;Ua=N-1;k>=0;--k){Kn=Qo[Vq];Vq^=1<<Kn;}s.Wy p);Ym}}Yc exactBitmaskDP(Zl,Za Zy Xb N<2||N>15||Jv;V5 Wx=1<<N;Zg<ll>ctx(Wx,L0)Yy m=1;m<Wx;++m)ctx[m]=ctx[m&(m-1)]+O[Xr(m)];Z7>need(N,0)Je)Zb u:Vz)Jg|=1<<u;Z3 Jh>{Va NEG=-1e100;Zg<Za>dp(Zq)Wx*N,NEG);Zg<uint8_t>par(Zq)Wx*N,255)Vi cw=Zz*Xl;Ka)if(!Jg&&Vv==0)dp[Zq)(1<<v)*N+v]=-cw*(Za)(L0*Wq)Yy m=1;m<Wx;++m Xb(m&1023)==0&&Jv{}Y9 Wt=Qp(m)Zr Wt>=N Zf ll c=ctx[m];Va*Qg=&dp[Zq)m*N]Yy U5=((Wx-1)^m);U5;U5&=U5-1 Jr=Xr(U5)Zr(Jg&~m)||Wt<Vv||Wt>Vs Wm costTerm=cw*(Za)(c*Wq),J0=NEG;Zc bestU=-1;Zb ub=m;ub;ub&=ub-1 Qq=Xr(ub)Vi Qw=Qg[u]Zr Qw<=-1e90 Wm nv=Qw+V4*sv(Jf V7(Jf-costTerm;if(nv>J0){J0=nv;bestU=u;}Vl bestU
>=0){Zx idx=Zq)(m|(1<<v))*N+v;if(J0>dp[idx]){dp[idx]=J0;par[idx]=(uint8_t)bestU;}}}}Zc bestLast=-1;Za bestVal=NEG;Ka Qj Qw=dp[Zq)(Wx-1)*N+v]Zr Qw>bestVal){bestVal=Qw;bestLast=v;}Vl bestLast<0)Zd{};Z7>p(N)Y9 m=Wx-1,W5=bestLast;Ua=N-1;k>=0;--k){Kn=W5;Zc Qi=par[Zq)m*N+W5];m^=(1<<W5);W5=Qi;}Zd p;}Vi Zz=V3;Zb iter=0;iter<5&&Zp<Zy;++iter Qj V4=V0(Ue?s.G:Kk.G));Z3 p=Qz=V2;Um Zr c>B)Zz=Yz 1e6,Zz*2.5+0.5);Vk Zz>V3)Zz=Xh V3,0.5*(V3+Zz));}}Ze Yt smallSearch(Zl,Za Zy){Z7>Wh(N),need(N)Je)Zb u:Vz)Jg|=1<<u;Z0 visits=0;Yt stopped=Zt Z3 dfs=[&](Z3&&self,Zc k,Zc Vq,ll ctx,ll Xa,Za g,Za e)->Yr{if((++visits&4095)==0&&Zp>=Zy)stopped=true;if(stopped||Xa>B)Zd;if(k==N Qj f=logq(g)-Za(Xa)/B-0.002*e;if(f>U6){s.Wy Wh);Ym}Zd;}Ka)if(!(Vq&(1<<v))&&Vs<k)Zd;Ka Xb(Vq&(1<<v))||(Jg&~Vq)||Vv>k X3 Xx=k?Wh[k-1]:-1;Wh[k]=v;self(self,k+1,Vq|(1<<v),ctx+Ko,Xa+Vw*ctx+POUT[v]*Ko,g+sv(Xx,v),e+rv(Xx,v));}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;}Yc exactWindowDP(Zl,Za Zy Xb N<=15||Jv;Zg<Z7>>C(N+1);Zg<ll>forcedO(N+1,L0)Y9 maxC=0;Yn<=N;++k){Ka Xb Vs<k)forcedO[k]+=Ko;Vk Vv<k&&Vs>=k)C[k].Ky;}maxC=Xh maxC,Wn C[k]Yi)Zr maxC>20)Zd;}Zg<Z7>>bitOf(N+1,Z7>(N,-1));Yn<=N;++k)Zb b=0;b<Wn C[k]Yi;++b)bitOf[k][C[k][b]]=b;Z3 Jh>{Yq St{Zk Vq;X6 Xx;Za Qw;Zc Qo;};Zg<Zg<pair<X6,X6>>>trace(N+1);Zg<Zg<St>>lay(2);lay[0].Zn{0u,-1,0.0,-1});Ub HSIZE=1<<20,MAX_ST=24000;Zg<Zw>hkey(HSIZE,~0ULL);Z7>hval(HSIZE,-1),touched;touched.reserve(16384);Yn<N;++k Xb(k&7)==0&&Jv{}Y9 mustBitMask=0,Jp=-1;Z7>elig;Ka)if(Vv<=k&&Vs>=k){elig.Ky Zr Vs==k Xb bitOf[k][v]>=0)mustBitMask|=1<<bitOf[k][v];Y4 Jp=v;}}Zc szK=Wn C[k]Yi,nextBit[22]Yy b=0;b<szK;++b)nextBit[b]=bitOf[W1[C[k][b]];Yq EI{Zc v,ob,nb;Zk preq;};Zg<EI>einf;Zb v:elig){Yt blk=Zt Zk preq Qx u:Vz Xb Qk<k X3 bu=bitOf[k][u]Zr bu>=0)preq|=1u<<bu;Y4{blk=true;Xf}Vl!blk)einf.Zn{v,bitOf[k][v],bitOf[W1[v],preq});}Z3&curL=lay[k&1];Z3&Jq=lay[!(k&1)];Jq.clear()Yy Wt:touched){hkey[Wt]=~0ULL;hval[Wt]=-1;}touched.clear()Yy si=0;si<Wn curL Yi;++si){Zi St&st=curL[si];Zk missM=Kx mustBitMask&~st.Vq;Zc nMiss=Qp(missM)+(Jp>=0?1:0)Zr nMiss>1 Zf ll ctx=forcedO[k];Zk mm=st.Vq,proj=0;Y7 mm Z9 b=Xr(mm);mm&=mm-1;ctx+=O[C[k][b]]Y9 nb=nextBit[b]Zr nb>=0)proj|=1u<<nb;}for(Zi Z3&ei:einf Jr=ei.v;if(ei.ob>=0&&((st.Vq>>ei.ob)&1u)Zf if(nMiss==1 Xb Jp>=0 Xb v!=Jp Zf}Vk ei.ob<0||!((missM>>ei.ob)&1u)Zf Vl(ei.preq&~st.Vq)!=0 Zf Zk nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Vi lk=st.Xx>=0?(V4*sv(st.Xx,v)V7(st.Xx,v)):0.0;Za nv=st.Qw+lk-Zz*Za(ctx*Wq)*Xl;Zw Wi=((Zw)nm<<10)|(Zw)(v+1)Y9 h=Jb Wi*0x9e3779b97f4a7c15ULL)>>(64-20));Y7 hkey[h]!=~0ULL&&hkey[h]!=Wi)h=(h+1)&(HSIZE-1)Zr hkey[h]==~0ULL){hkey[h]=Wi;hval[h]=Wn Jq Yi;touched.Zn h);Jq.Zn{nm,(X6)v,nv,si});}Y4{Zc ix=hval[h]Zr nv>Jq[ix].Qw){Jq[ix].Qw=nv;Jq[ix].Qo=si;}}}Vl Jq.Xe)Zd{}Zr Jq Yi>MAX_ST){J3(Jq.Yl,Jq.Yl+MAX_ST,Jq.Ql,[](Zi St&a,Zi St&b){Zd a.Qw>b.Qw;});Jq.U4(MAX_ST);}trace[W1.reserve(Jq Yi)Zj Z3&v:Jq)trace[W1.emplace_back(v.Xx,v.Qo);}Z3&fin=lay[N&1]Zr fin.Xe)Zd{}Y9 bi Qx i=1;i<Wn fin Yi;++i)if(fin[i].Qw>fin[bi].Qw)bi=i;Z7>ord(N)Y9 ci=bi;Ua=N;k>=1;--k){ord[k-1]=trace[k][ci].Ww;ci=trace[k][ci].V1;}Zd ord;}Vi Zz=V3;Zb it=0;it<5&&Zp<Zy;++it Qj V4=V0(Ue?s.G:Kk.G));Z3 p=Qz=V2 Vi prevBest=U6;Um Zr c>B)Zz=Yz 1e6,Zz*2.5+0.5);Vk Zz>V3)Zz=Xh V3,0.5*(V3+Zz));Vk it>=1&&fabs(U6-prevBest)<Wg)Xf}}Zc main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Va TL=atof(envs("ROUTE_TL","4.75"));RNG Vc(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL
+1);readAll();N=Wn Xs;L0=Xs;B=Xs;Qv.U4(N);O.U4(N);PIN.U4(N);POUT.U4(N);Qsum=0;Uf){Qv[i]=readReal();O[i]=Xs;PIN[i]=Xs;POUT[i]=Xs;Qsum+=Qv[i];anchorCost+=PIN[i]*L0+O[i]*POUT[i];}SR.assign(Zq)N*N,0)Kg<Zq)N*N;i++)SR[i]=Yz readMilli(),100000u)Kg<Zq)N*N;i++)SR[i]|=Yz readMilli(),1000u)<<17;Zc M=Wn Xs;succ.W0,{});V8.W0,{})Yy e=0;e<M;e++Qq=Wn Xs-1,v=Wn Xs-1;succ[u].Ky;Vz.Zn u);}lo.U4(N);hi.U4(N);Uf){lo[i]=Wn Xs-1;hi[i]=Wn Xs-1;}U=Qsum+100.0*(N-1);Xl=V3/(Za)B;propagateWindows();Uf)data0[i]={Zc(O[i]),Zc(PIN[i]),X6(lo[i]),X6(hi[i])}Vi maxRowS Qx Ui<N;a++Qj m Qx b=0;b<N;b++)m=Xh m,sv(Qt);maxRowS+=m;}QG_EST=Xh V3,Qsum+0.7*maxRowS);toll=.15;slotPrices();edgePrices(V3/QG_EST);Js;Zg<pair<string,Z7>>>Q1;Z7>edf=Kw[](Zc,W2 Vt(v);})Zr edf.Xe||!X0(edf)){V6 none(N,0);edf.clear();edfFrom(none,0,&edf);}Q1.Zn{"edf",edf})Zr N>1)Q1.Zn{"sidney",Q0(sidneyOrder(Yz TL*0.14,Zp+0.55)))})Zr N>1)Q1.Zn{"nn",Kw[](Zc Xx,W2 Xx<0?1e-9*Vt(v):wEdge(Xx,v);})})Vi Qn=0;if(N>1&&N<=600)Q1.Zn{"cc",Q0(cycleCoverPath(Qn))})Zr N>10)jointSeeds(Q1,Vc,TL*0.13);Zs W5;Yt have=Zt Za bestSeedF=-Z8;ll We=numeric_limits<ll>::Xh)Zj Z3&[name,p]:Q1 Xb!X0(p)Zf ll c=V2 Vi f=scoreF(p);Yt better=!have||(c<=B&&(We>B||f>bestSeedF))||(c>B&&We>B&&c<We)Zr better){W5.Wy p);have=true;bestSeedF=f;We=c;}Vl!have Xb!X0(edf))Zd 1;W5.Wy edf);}Yu(W5);Yt exact=N<=10&&smallSearch(W5,TL*0.8)Zr N>=2&&!exact){exactBudget(W5)Zr N<=15)exactBitmaskDP(W5,Yz TL*0.30,Zp+0.6));Y4 exactWindowDP(W5,Yz TL*0.25,Zp+0.45))Zr W5.Xa>B){frontierSearch(W5,Vc,7,1,1e10,TL*0.2)Yy pass=0;pass<8&&W5.Xa>B&&Zp<TL*0.18;++pass)mergeChains(W5,Vc,0,N,1e6)Yy restart=0;W5.Xa>B&&Zp<TL*0.96;++restart){Zs attempt=W5;if(restart%3==1){Zi Z3&p=Q1[Zv(Q1 Yi)].V1;if(X0(p))attempt.Wy p);}budgetPhase(attempt,Vc,Yz TL*0.96,Zp+TL*0.065))Zr attempt.Xa<W5.Xa)W5=std::move(attempt)Zr W5.Xa>B)frontierSearch(W5,Vc,7,1+Zv(5),1e10,TL*0.96);}}Yu(W5);{Zc mobility=0;W3)mobility+=hi[i]-lo[i]Vi cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;anneal(W5,Vc,TL*(N<50?.962:cutoff),.7);W5=Ue?W5:Kk;if(N>=50&&!Ue Qj tm=Zp Zr net.n)net.solve(W5,Yz TL*.945,tm+TL*0.05));buildNetEdges()Vi preBF=U6;Ze Band w;w.apply(W5,Vc,TL*.98)Zr net.n&&U6>preBF+Wg&&Zp<TL*.990){W5=Kk;net.solve(W5,Yz TL*.992,Zp+TL*0.015),Xh 0,net.n-960));}}}Zs s=Ue?W5:Kk;polish(s,TL*0.994)Zr!Ue&&Zp<TL){s=Kk;polish(s,TL);}}Qr&out=Ue?W5.p:Kk.p;string buf Qe){buf+=to_string(out[mirrored?N-1-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;}
