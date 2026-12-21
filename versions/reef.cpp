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
#define Zr State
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
#define Yh s.invQG
#define Yi s.pos
#define Yj .size()
#define Yk [505]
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
#define Y8 ){if(
#define Y9 sizeof(Zc)
#define Xa ;Zc
#define Xb cost
#define Xc Zo::distance
#define Xd right
#define Xe empty()
#define Xf break;
#define Xg Ya a=m.a,b=m.b,c
#define Xh max(
#define Xi INV_B
#define Xj recent
#define Xk impossible
#define Xl 524287)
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
#define Vl }if(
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
#define Vy Yi[v]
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
#define Uc clamp(
#define Ud m.c
#define Ue Z6 v++)if
#define Uf BEST.p.Xe
#define Ug Yb<N;i++
#define Uh Yy a=0;a<N;
#define Ui Move
#define Uj a=0;a
#define Uk deltaF(s,m
#define Ul (IN[IP++]-'0')
#define Um frac
#define Un considerRoute(s,p)
#define Uo dGi;s.Ei+=m.dEi;s.syncGE(
#define Up coalBwd
#define Uq units
#define Ur chain
#define Us Z6++v
#define Ut m.a
#define Uu Za Zy,Za Z0
#define Uv Yo[b]-Yo[a]
#define Uw .001+38*Yz.01,Yh)
#define Ux s.at
#define Uy Z5[i
#define Uz prepareIncoming()
#define U0 Yu[b]-Yu[a]
#define U1 accepted
#define U2 makeCandidates()
#define U3 r.Z2
#define U4 IN[IP]==
#define U5 v:succ[u]
#define U6 resize
#define U7 bits
#define U8 BEST_F
#define U9 invT
#define Wa multiplier
#define Wb reject
#define Wc memory0
#define Wd tokens
#define We offset
#define Wf fill_n
#define Wg bestSeedCost
#define Wh u][v]
#define Wi 1e-12
#define Wj order
#define Wk key
#define Wl carry
#define Wm feasibleSamples
#define Wn Z7 Ys
#define Wo Zf Za
#define Wp (Zc)
#define Wq V9=a;k<b;k++
#define Wr deltaBlock(s,m)
#define Ws Vx+O[v]*POUT[v]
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
#define W4 k+1]
#define W5 Zc v){Zd
#define W6 Yb<N;++i
#define W7 Xb+=m.dC;s.Gi+=m.Uo)
#define W8 cur
#define W9 rebuild
#define Qa freeAll
#define Qb prevDepth
#define Qc costPrice
#define Qd incumbent
#define Qe candidate
#define Qf 1ULL<<
#define Qg .jobs
#define Qh ){Za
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
#define Qw Ya u
#define Qx Zi Z8>
#define Qy win.Ve
#define Qz a,b)
#define Q0 ;memmove(p
#define Q1 =0;Zb
#define Q2 cutoff=Xh 0.,ans.Wk-noise)-center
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
#define Jl job
#define Jm >>19)
#define Jn edgeScale
#define Jo coin
#define Jp span
#define Jq unit
#define Jr available
#define Js mustFresh
#define Jt nxtL
#define Ju Ya v
#define Jv Z5.data()
#define Jw s,Vd,m
#define Jx Zp>=Zz)Zd
#define Jy refreshValues(s);refreshBad(s)
#define Jz v=0;Y6'9')v=v*10
#define J0 x=Z5[p1],y=Z5[p2
#define J1 Yg Xg=m.j,d=Ud+1
#define J2 bestV
#define J3 PREFN
#define J4 nth_element
#define J5 short
#define J6 netEdgeFreq
#define J7 netStrength
#define J8 Ze Z8
#define J9 Ze Ys
#define Ka Zi Yg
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
#define Kp Yi[u]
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
#define Hc generation
#define Hd minbin
#define He improved
#define Hf costWeight
#define Hg frontierSearch
#define Hh true;
#define Hi Za Zz
#define Hj ~0ULL
#define Hk back()
#define Hl N-1
#define Hm template<class
#define Hn net.n
#define Ho Xq&&Zu
#define Hp N;++k
#define Hq crossed[u]
#define Hr bitOf[k]
#define Hs pair<Zc,Zc
#define Ht b=0;b
#define Hu temp+(b-a)
#define Hv Ya p1=Ut,p2=Ud
#define Hw Ui m Zs!propose(Jw)Wo d=Uk
#define Hx Za)Gi*0.001;E=(Za)Ei*0.001
#define Hy ;Jg=Jf n1 Vs+(n2 Vs+(n3 Vs
#define Hz Jg+=Jf t Vs+(z Vs)-Jf l Vs
#define H0 Wl>=0?Wl:coins[Vc&4095]/U9
#define H1 (branch?Xt:Z4)
#define H2 seen
#define H3 ==0
#define H4 >>16
#define H5 ){Z3
#define H6 s.Xb
#define H7 ]Zs v<0)Yc
#define H8 Yx,RNG&r,Ui&m
#define H9 ;Zk e=Zm[x][y]
#define La Ka Xg=Ud,lenA=b-a,lenB=c
#define Lb Un Zs c>B)K1>V2)Zy=Xh V2
#define Lc ctx
Yr RNG{Zw s;explicit RNG(Zw x):s(x?x:88172645463325252ULL){}Zw Y4(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Za uni(){Zd(Y4()>>11)*(V2/9007199254740992.0)Wu Z2(Zc n){Zd Wp(((Y4()W2*(Zw)Kx n)W2;}};Ze Zi char*envs(Zi char*k,Zi char*d){Zi char*v=getenv(k);Zd v?v:d;}Ze V5 IN;Ze Zx IP=0;Yd readAll(){IN.U6(1<<22);Zx Wt=0 Zj;;Y8 Wt==IN Yj)IN.U6(IN Yj*2);Zx r=fread(IN.data()+Wt,1,IN Yj-Wt,stdin)Zs r==0)Xf Wt+=r;}IN.U6(Wt);IN.Zn 0);}Yd skipWs(){Y7 IN[IP]&&(U4' '||U4'\n'||U4'\r'||U4'\t'||U4'\v'||U4'\f'))IP++;}Ze ll Xs{skipWs();ll Jz+Ul;Zd v;}Ze Zk readMilli(){skipWs();Zk Jz+Kx Ul;v*=1000;if(U4'.'){IP++;Zk Vh=100;Y6'9'){v+=Vh*Kx Ul;Vh/=10;}}Zd v;}Vi readReal(){skipWs()Vj Jz+Ul Zs U4'.'){IP++Vj f=0.1;Y6'9'){v+=Ul*f;f*=0.1;}}Zd v;}Vk N;Ze ll L0,B;Ze Zg<Za>Qv;Ze Zg<ll>O,PIN,POUT;Ze Zg<Zk>SR;Ze Zg<Z8>>K2,V7;J8>lo,hi;Vi Qsum,U;Z7 Zk sr Kr?0u:SR[Zq)a*N+b];}Z7 Za sv Kr?0.0:(Za)(SR[Zq)a*N+b]&0x1FFFFu)*0.001;}Z7 Za rv Kr?0.0:(Za)(SR[Zq)a*N+b]Vs*0.001;}Z7 Za logq(Za G){Zd U==0?0.0:log(Xh Qsum+G,Wi));}Vi Xi=V2;Z7 Za dlogqFast(Za G,Za invQG,Za dG Y8 U==0)Zd 0.0;if(invQG>V2||Qsum+G+dG<V2)Zd logq(G+dG)-logq(G)Vj x=dG*invQG;if(x>=0.05||x<=-0.05)Zd logq(G+dG)-logq(G);Zd x*(V2-x*(0.5-x*(V2/3.0-x*0.25)));}Z7 Za fastAccept(Za z Qh zc=z>-20.0?z:-20.0;zc=zc<0.0?zc:0.0;int32_t U7=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Qq(&r,&U7,sizeof r)Vj v=z>-20.0?(Za)r:0.0;Zd z>=0.0?V2:v;}J9 mirrored;Ze ll anchorCost;Ze ll fullCost(Qx&p){ll Lc=0,c=anchorCost;Zb a:p){c+=PIN[a]*Lc;Lc+=O[a];}Zd c;}Yd fullGEi(Qx&p,ll&Gi,ll&Ei){Gi=Ei=0;Yn+1<N;k++){Zk v=SR[Zq)Kn*N+p[W4];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Yd fullGE(Qx&p,Za&G,Za&E){ll Gi,Ei;fullGEi(p,Gi,Ei);G=(Hx;}Vi scoreF(Qx&p Qh G,E;fullGE(p,G,E);Zd logq(G)-(Za)V1/(Za)B-0.002*E;}J9 X1(Qx&p Y8(Zc)p Yj!=N)Yc Z8>Wv(N,-1)Qj Y8 Kn<0||Kn>=N||Wv[Kn]!=-1)Yc Wv[Kn]=k;}Ye{if(Wv[u]<Kd||Wv[u]>Qo)Yc Zb U5)if(Wv[u]>=Wv[v])Yc}Yq}Yr Data{Zc o,p;X7 e,l;};Ze Data data0 Yk;J8>topo;Vk ANC_W=0;Ze Zg<Zw>ANC_BS,DESC_BS;Wn isAnc Y3{Zd(ANC_BS[Zq)a*ANC_W+(b>>6)]>>(b&63))&1ULL;}Wn hasInter Y3{Zi Zw*da=&DESC_BS[Zq)a*ANC_W],*ab=&ANC_BS[Zq)b*ANC_W]Yy w=0;w<ANC_W;++w)if(da[w]&ab[w])Yq Yc}Wn canBeAdj Y3{Zd a!=b&&!isAnc(Qz&&Xh lo[a]+1,lo[b])<=Yz hi[a]+1,hi[b])&&!hasInter(Qz;}Yd propagateWindows(){Z8>indeg(N,0);Ye Zb U5)indeg[v]++;topo.clear();Z8>st;Ye if(!indeg[u])st.Zn u);Y7!st.Xe Qw=st.Hk;st.pop_back();topo.Zn u)Yy U5)if(--indeg[v]H3)st.Ky Wu W=(N+63)/64;ANC_W=W;Zg<Zw>desc(Zq)N*W,0),anc(Zq)N*W,0)Yy i=Hl;i>=0;i--Qw=topo[i]Yy U5){desc[Zq)u*W+v/64]|=Qf(v%64)Yy w=0;w<W;w++)desc[Zq)u*W+w]|=desc[Zq)v*W+w];}}Ug Ju=topo[i]Yy u:Vz){anc[Zq)v*W+u/64]|=Qf(u%64)Yy w=0;w<W;w++)anc[Zq)v*W+w]|=anc[Zq)u*W+w];}}ANC_BS=anc;DESC_BS=desc;Z3 members=[&](Zi Zg<Zw>&bs,Zc u){Z8>out;Zb w=0;w<W;w++){Zw x=bs[Zq)u*W+w];Y7 x Ya b=Xm(x);out.Zn w*64+b);x&=x-1;}}Zd out;}Yy round=0;round<4;round++){Ys Ks=Zt Zb i=Hl;i>=0;i--Qw=topo[i];Z8>d=members(desc,u)Zs d.Xe Zf Z8>hs;Zb v:d)hs.Zn Vt);sort(hs.Yl,hs.Qp)Xa Z4=Qo Zj Zx k=0;k<hs Yj;k++)Z4=Yz Z4,hs[k]-Wp(k+1))Zs Z4<Qo){Qo=Z4;Ks=Hh}}Ug Ju=topo[i];Z8>a=members(anc,v)Zs a.Xe Zf Z8>ls;Zb u:a)ls.Zn Kd);sort(ls.rbegin(),ls.rend())Xa Z4=Vw Zj Zx k=0;k<ls Yj;k++)Z4=Xh Z4,ls[k]+Wp(k+1))Zs Z4>Vw){Vw=Z4;Ks=Hh}Vl!Ks)Xf}}J9 edfFrom(Zi V5&placed,Zc Xw,Z8>*out=nullptr){Z8>indeg(N,0);Ye if(!placed[u])Zb U5)indeg[v]++;Zg<Z8>>bucket(N+1);priority_queue<Hs>,Zg<Hs>>,greater<Hs>>>ready;Z3 release=Xv v,Zc k Y8 Vw<=k)ready.push({Vt,v});Vm bucket[Vw].Ky;};Ye if(!placed[u]&&indeg[u]
H3)release(u,Xw)Yy k=Xw;k<N;k++){Zb v:bucket[k])ready.push({Vt,v});bucket[k].clear()Zs ready.Xe)Yc Z3[h,v]=ready.top();ready.pop()Zs h<k)Yc if(out)out->Ky Yy w:K2[v])if(--indeg[w]H3)release(w,k+1);}Yq}Hm Priority,class OnPick>J8>listSchedule(Priority priority,OnPick onPick){Z8>incoming(N),due(N),Wj;V5 placed(N);Us){incoming[v]=Vz Yj;++due[Vt];}Yn<Hp Ya Y1=0,cut=k Zj;cut<N;++cut){Y1+=due[cut]Zs Y1>=cut-k+1)Xf}Zc Z4=-1,Xy=k?Wj.Hk:-1;Za Xn=-Z9;Us Y8 placed[v]||incoming[v]||Vw>k||Vt>cut||Vt<k Wo x=priority(Xy,v)Zs x>Xn){Z4=v;Xn=x;}Vl Z4<0)Zd{};Wj.Zn Z4);placed[Z4]=1;--due[hi[Z4]]Yy v:K2[Z4])--incoming[v];onPick(Z4);}Zd Wj;}J8>Kw Zi function<Za(Zc,Zc)>&priority){Zd listSchedule(priority,[]Wp{});}J8>Q4(Qx&desired){Z8>Qk(N)Qj)Qk[desired[k]]=k;Zd Kw Xv,W5-(Za)Qk[v];});}Vi QG_EST=V2;Z7 Za wEdge Y3{Zd sv(Qz-0.002*QG_EST*rv(Qz;}Vi Vu(W5 Ko==0?1e18:(Za)Vx/(Za)Ko;}Yr Dinic{Yr E{Zc to;Za cap;Zc rev;};Zg<Zg<E>>g;Z8>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Yt add(Zc a,Zc b,Za c){g[a].Zn{b,c,Wp g[b]Yj});g[b].Zn{a,0,Wp g[a]Yj-1});}Ys bfs(Zc s,Zc t){fill(lvl.Yl,lvl.Qp,-1);lvl[s]=0;Z8>q{s}Kg<q Yj;i++)for(Z3&e:g[q[i]])if(e.cap>Wi&&lvl[e.to]<0){lvl[e.to]=lvl[q[i]]+1;q.Zn e.to);}Zd lvl[t]>=0;}Za dfs(Zc v,Zc t,Za f Y8 v==t)Zd f;Zb&i=it[v];i<Wp g[v]Yj;i++){E&e=g[v][i]Zs e.cap>Wi&&lvl[e.to]==lvl[v]+1 Qh d=dfs(e.to,t,Yz f,e.cap))Zs d>Wi){e.cap-=d;g[e.to][e.rev].cap+=d;Zd d;}}}Zd 0;}Za K3(Zc s,Zc t Qh f=0;Y7 bfs(s,t)){fill(it.Yl,it.Qp,0);Y7 Za d=dfs(s,t,1e300))f+=d;}Zd f;}V5 sourceSide(Zc s){V5 H2(g Yj,0);Z8>q{s};H2[s]=1 Kg<q Yj;i++)for(Z3&e:g[q[i]])if(e.cap>Wi&&!H2[e.to]){H2[e.to]=1;q.Zn e.to);}Zd H2;}};J8>smithWithin(Zi V5&inSet){Z8>Xz(N,0);Ue(inSet[v])Zb u:Vz)if(inSet[u])Xz[v]++;priority_queue<pair<Za,Zc>>pq;Ue(inSet[v]&&!Xz[v])pq.push({Vu(v),-v});Z8>out;Y7!pq.Xe Ju=-pq.top().Xt;pq.pop();out.Ky Yy w:K2[v])if(inSet[w]&&--Xz[w]H3)pq.push({Vu(w),-w});}Zd out;}J8>sidneyOrder(Hi){V5 rem(N,1)Xa K4=N;Z8>out;Y7 K4>0&&Zp<Zz){Z8>avail;Ue(rem[v]){Ys ok=Hh Zb u:Vz)if(rem[u]){ok=Zt Xf}if(ok)avail.Ky Wu zero=-1;Zb v:avail)if(Ko==0){zero=v;Xf}if(zero>=0){out.Zn zero);rem[zero]=0;K4--;Zh}Zc J2=avail[0]Yy v:avail)if(Vu(v)>Vu(J2))J2=v;V5 A(N,0);A[J2]=1;Za K5=Vu(J2),Vh=1;Ue(rem[v])Vh+=Vx+K5*Ko Yy iter=0;iter<40;iter++Ya s=N,t=N+1;Dinic d(N+2)Vj Wv=0;Ue(rem[v]Qh w=Vx-K5*Ko Zs w>0){d.add(s,v,w);Wv+=w;}Y0 w<0)d.add(v,t,-w)Yy u:Vz)if(rem[u])d.add(v,u,1e300);}Za f=d.K3(s,t)Zs Wv-f<=1e-9*Vh)Xf V5 X2=d.sourceSide(s),C(N,0)Vj sp=0,so=0;Zc cnt=0;Ue(rem[v]&&X2[v]){C[v]=1;sp+=Vx;so+=Ko;cnt++;Vl!cnt||so<=0)Xf Za nl=sp/so;if(nl<=K5*(1+Wi))Xf K5=nl;A=C;}Z8>part=smithWithin(A)Yy v:part){out.Ky;rem[v]=0;K4--;}Vl K4>0)Zb v:smithWithin(rem))out.Ky;Zd out;}Yd jointSeeds(Zg<pair<string,Z8>>>&Q5,Va,Hi){Zg<ll>extra(N*N),initial(N);Yp++u)Us){ll inversion=Xh 0LL,Ko*PIN[u]-O[u]*Vx);extra[u*N+v]=inversion;initial[v]+=inversion;}Vb prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zj Za Zy:prices Y8 Zp>Zz)Xf Z3 loss=initial;Z3 Xn=Xv Xy,W5 wEdge(Xy,v)/QG_EST-Zy*Za(loss[v])/B+0.04*Qi/N;};Z3 picked=Xv u){Us)loss[v]-=extra[u*N+v];};Z3 Wj=listSchedule(Xn,picked)Zs X1(Wj))Q5.Zn{"joint",std::move(Wj)});}}J8>assignment(Zi Zg<Za>&w,Zc n,Za sign){Vb INF=Z9;Zg<Za>u(n+1,0),v(n+1,0),minv(n+1);Z8>p(n+1,0),way(n+1,0);V5 used(n+1)Yy i=1;i<=n;i++){p[0]=i;Zc j0=0;fill(minv.Yl,minv.Qp,INF);fill(used.Yl,used.Qp,0);do{used[j0]=1;Zc i0=p[j0],j1=0;Za Vn=INF;Vb*Ql=&w[Zq)(i0-1)*n]Yy j=1;j<=n;j++)if(!used[j]Qh W8=sign*Ql[j-1]-u[
i0]-v[j]Zs W8<minv[j]){minv[j]=W8;way[j]=j0;Vl minv[j]<Vn){Vn=minv[j];j1=j;}}X6<=n;j++)if(used[j]){u[p[j]]+=Vn;v[j]-=Vn;}Vm minv[j]-=Vn;j0=j1;}Y7 p[j0]!=0);do{Zc j1=way[j0];p[j0]=p[j1];j0=j1;}Y7 j0);}Zd p;}J8>cycleCoverPath(Za&Qr Ya n=N+1;Vb FORBID=-1e7;Zg<Za>w(Zq)n*n,FORBID)Uh a++)Zb Ht<N;b++Y8!canBeAdj(Qz Zf w[Zq)a*n+b]=wEdge(Qz;}Z6 v++Y8 Vw==0)w[Zq)N*n+v]=0;if(Vt==Hl)w[Zq)v*n+N]=0;}Z3 p=assignment(w,n,-1);Z8>nxt(n)Yy j=1;j<=n;j++)nxt[p[j]-1]=j-1;Qr Q1 Uj<n;a++)Qr+=w[Zq)a*n+nxt[a]];Z8>cyc(n,-1);Z3 label=[&](){fill(cyc.Yl,cyc.Qp,-1)Xa c Q1 s=0;s<n;s++)if(cyc[s]<0 Ya x=s;Y7 cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;}Zd c;}Xa ncyc=label();Y7 ncyc>1 Qh Z4=-Z9;Zc ba=-1,bb=-1;Zb Uj<n;a++Qh wa=w[Zq)a*n+nxt[a]]Yy b=a+1;b<n;b++)if(cyc[a]!=cyc[b]Qh g=w[Zq)a*n+nxt[b]]+w[Zq)b*n+nxt[a]]-wa-w[Zq)b*n+nxt[b]]Zs g>Z4){Z4=g;ba=a;bb=b;}}}Qm(nxt[ba],nxt[bb]);ncyc=label();}Z8>path;Zb x=nxt[N];x!=N;x=nxt[x])path.Zn x);Zd path;}Yr Zr{Z8>p,Wv;Zg<ll>PO,PP;ll Xb=0,Gi=0,Ei=0;Za G=0,E=0,invQG=V2;Yt syncGE(){G=(Hx;invQG=(Qsum+G>=V2)?(V2/(Qsum+G)):2.0;}Yt W1 Qx&perm){p=perm;Wv.W3,0);PO.W3+1,0);PP.W3+1,0);W9(0,Hl);Xb=V1;fullGEi(p,Gi,Ei);syncGE();}Yt W9(Zc a,Zc c){V9=a;k<=c;k++){Wv[Kn]=k;PO[W4=PO[k]+O[Kn];PP[W4=PP[k]+PIN[Kn];}}Za F()Kb logq(G)-(Za)Xb*Xi-0.002*E Wu at(Zc k)Kb(k<0||k>=N)?-1:Kn;}};Yr Ui{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z7 Yt deltaBlock(Yx,Ui&m Xg=Ud;Zc pa=Ux(a-1),x1=Z5[a],xb=Z5[b-1],y1=Z5[b],yc=Z5[c],nc=Ux(c+1);Zk o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Kh+(n2&M)+(n3&M))-Jf o1&M)+(o2&M)+(o3&M))Hy)-Jf o1 Vs+(o2 Vs+(o3 Vs);ll OA=Uv,PA=U0,OB=Yo[c+1]-Yo[b],PB=Yu[c+1]-Yu[b];Km=OB*PA-OA*PB;}Wn precedenceBlock(La-b+1;if(lenA<=lenB){Wq)Zb y:K2[X0]Ya q=Yi[y]Zs q>=b&&q<=c)Yc}}Vm{V9=b;k<=c;k++)Zb x:V7[X0]Ya q=Yi[x]Zs q>=a&&q<b)Yc}}Yq}Wn feasibleBlock(La-b+1;Wq)if(k+lenB>hi[X0])Yc V9=b;k<=c;k++)if(k-lenA<lo[X0])Yc Zd Y2,m);}Z7 Yt applyBlock(Yg Ya*p=Jv+Ut,x=Kc-Ut,y=Ud+1-Kc,t Yk Zs x<y){Qq(t,p,Y9*x)Q0,p+x,Y9*y);Qq(p+y,t,Y9*x);}Vm{Qq(t,p+x,Y9*y)Q0+y,p,Y9*x);Qq(p,t,Y9*y);}s.W9(Ut,Ud);}Z7 Yt deltaSwap(Yx,Ui&m Hv;Zc J0],a=Ux(p1-1),b=Z5[p1+1],c=Z5[p2-1],d=Ux(p2+1);Zk o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Kh+(n2&M)+(n3&M)+(n4&M))-Jf o1&M)+(o2&M)+(o3&M)+(o4&M))Hy+(n4 Vs)-Jf o1 Vs+(o2 Vs+(o3 Vs+(o4 Vs);ll OM=Yo[p2]-Yo[p1+1],PM=Yu[p2]-Yu[p1+1];Km=(O[y]-O[x])*PM+O[y]*PIN[x]+OM*PIN[x]-O[x]*PIN[y]-OM*PIN[y];}Wn K6(Ka Hv,J0]Yy z:K2[x]Ya q=Yi[z]Zs q>p1&&q<=p2)Yc}Zb z:V7[y]Ya q=Yi[z]Zs q>=p1&&q<p2)Yc}Yq}Wn feasibleSwap(Ka Hv,J0]Zs hi[x]<p2||lo[y]>p1)Yc Zd K6(Ke;}Z7 Yt applySwap(Yg){Qm(Z5[Ut],Z5[Ud]);s.W9(Ut,Ud);}Z7 Zc pickDist(Va Y8 N<=1)Zd 1;Zw r=Vc;Zk hi32=Kx(r W2,lo32=Kx r;Zc lim=(lo32<3435973837u)?Yz Hl,12):(Hl);Zd 1+Wp(((Zw)hi32*Kx lim)W2;}Ze Zg<Z8>>X8;J8>PREF,J3;Vi res Yk,bid Yk,Xu Yk Yk,Q6,bPrice,gammaX;Vk Ww;Vi tax Yk Yk,toll;Ze ll prof Yk Yk;Vk lowP Yk,highP Yk;Yd slotPrices(){Yf Ya l=0,n=0;ll a Yk;Ue(u!=v Y8 isAnc(Ji||Vt<=Kd)++l;Y0!isAnc(v,u)&&Vw<Qo)a[n++]=Ko*PIN[u]-O[u]*Vx;}sort(a,a+n);ll*p=prof[u];p[l]=0;Yn<n;++k)p[l+W4=p[l+k]+a[k]Xa x=lowP[u]=Xh l,Kd),y=highP[u]=Yz l+n,Qo);ll base=*min_element(p+x,p+y+1)Yy k=x;k<=y;k++)Kn-=base;}Ye Z6 v++Ya l=Xh lowP[u],lowP[v]-1),r=Yz highP[u],highP[v]-1)Zs l>r){tax[Wh=1e5;Zh}Z3 f=Xv k){Zd prof[u][k]+prof[v][W4;};Y7 l<r Ya m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Vm r=m;}tax[Wh=Xi*f(l);}}Yd K7(Za t){Q6=.72;bPrice=.55;gammaX=.48;Ww=6;Yp++u)Us)Xu[Wh=canBeAdj
(Ji?sv(Ji*t-.002*rv(Ji-toll*tax[Wh:-1e9;Zb pass=0;pass<Ww;++pass){W6 Qh Z4=-1e6,Xt=Z4;X6<N;++j Qh q=pass%2?Xu[j][i]-res[j]:Xu[i][j]-bid[j]Zs q>Z4)Xt=Z4,Z4=q;Y0 q>Xt)Xt=q;Vl Xt<-10)Xt=Z4<-10?0:Z4;Za&x=pass%2?bid[i]:res[i];x=.55*x+.45*(bPrice*Xt+(1-bPrice)*Z4);}}}Yd U2{X8.W3,{})Uh++a H5&Ql=X8[a]Yy Ht<N;++b)if(canBeAdj(Qz)Ql.Zn b)Xa Y1=Yz 24,Zc(Ql Yj));partial_sort(Ql.Yl,Ql.Yl+Y1,Ql.Qp,Xv x,Zc y){Zd Xu[a][x]-Q6*bid[x]>Xu[a][y]-Q6*bid[y];});Ql.U6(Y1);}PREF.assign(Zq)N*24,0);J3.W3,0)Uh++a){J3[a]=Wp X8[a]Yj;copy(X8[a].Yl,X8[a].Qp,PREF.Yl+Zq)a*24);}}Yr LinkHistory{Zc Y4 Yk[16]Xa Y1=0,slot=0;Yt save(Yx){W6)Y4[Uy]][slot]=Ux(i+1);slot=(slot+1)&15;Y1=Yz Y1+1,16);}};Ze LinkHistory Xj;Vk V8 Yk,Up Yk;Vk trust Yk,active Yk,na;Vk rare,activeP;Vi conf,Q7;Yd updateCoalitions(Yx,Va Y8 N<4)Zd;Vi ev Yk,tmp Yk;Yb+1<N;++i Ya a=Uy],b=Uy+1];ev[i]=sv(Qz*Yh V6(Qz Xa freq=0;X6<Jh;j++)freq+=Xj.Y4[a][j]==b;trust[a]=freq;ev[i]+=conf*(Kj+40*Yh)*freq/16.;tmp[i]=ev[i];}na=0;trust[Z5.Hk]=0;X6<N;j++)if(trust[j]<rare)active[na++]=j;Zc qidx=((Hl)*58)/100;J4(tmp,tmp+qidx,tmp+(Hl))Vj thr=tmp[qidx]Xa Xw=0;W6 Y8 i+1==N||ev[i]<thr||i-Xw+1>=16||!Zv(16)){V9=Xw;k<=i;++k){V8[X0]=i-k+1;Up[X0]=k-Xw+1;}Xw=i+1;}}}Vk BADA Yk,Wx=0;Vi BESTV Yk;Yd refreshBad(Yx){Ze pair<Za,Zc>Wk Yk;Zc n=0;Yn+1<Hp Ya a=X0,b=Z5[W4 Vj v=sv(Qz*Yh V6(Qz;Wk[n++]={v-Xh v,BESTV[a])-gammaX*bid[b],a};}Wx=Xh 1,Yz n,N/10));J4(Wk,Wk+Wx-1,Wk+n);Yb<Wx;++i)BADA[i]=Wk[i].Xt;}J9 propose(Yx,Va,Ui&m,Z1 Zu=0){Zw r0=Vc;Zk b0=Kx(r0 W2,b1=Kx r0;if(N>=5&&b0<(Zu?3650722201u:2018634629u)Ya x=Wp(((Zw)b1*Kx N)W2,y;{V4 xb=Yi[BADA[((b1 H4)*Kx Wx)H4]],msk=-Wp((Wx!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}V4 px=Z5[x];Zi Zk cs=Yz Zu?Zu:24u,Kx J3[px]);Zw r1=Vc Xa prefDir=0;if(Zu&&Jh>=4&&(r1 W2<1073741824u Ju=Xj.Y4[px][Zv(Jh)H7 y=Vy;}Y0!cs||Kx(r1 W2<687194767u)y=Wp(((Zw)Kx r1*Kx N)W2;Vm{Zk k1=1u+Kx(((Zw)Kx r1*cs)W2 Xa entry=PREF[Zq)px*24+Zv(Wp k1)];y=Yi[entry&0xFFFF];prefDir=entry H4;Vl Kq Zw r2=Vc Xa glim=(Zu||Kx(r2 W2<2576980378u)?Yz 6,N):N;Zc gap=1+Wp(((Zw)Kx r2*Kx glim)W2;Zi Ys lt=x<y;Ys sd=(r2&1ULL)!=0;if(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zs Zu&&((r2>>42)&7ULL)<3ULL Ya clen=sd?V8[Z5[y]]:Up[px];gap=clen Wu a1=sd?x+1:Xh 0,x-gap+1),b1p=sd?y:x+1,c1=sd?Yz Hl,y+gap-1):y-1;Zc b2=sd?Yz x,y+gap):Xh y+1,x-gap+1);X5=0;Ut=lt?a1:y;Kc=lt?b1p:b2;Ud=lt?c1:x;Wr;Yq}if(N>=3&&b1<1073741824u Ya p1=Zv(N),d=1+pickDist(Vd),p2=p1+d;if(p2>=N)Yc X5=1;Ut=p1;Ud=p2;Kc=-1;deltaSwap(Ke;Yq}Zk rl=Kx(Vc W2 Xa Wt=1+(rl>=2362232013u)+(rl>=3435973837u)Zs rl>=3951369912u)Wt=4+Zv(5)Xa d=pickDist(Vd),i=Zv(N);Zi Ys fw=(Vc&1ULL)!=0;X5=0;Ut=fw?i:i-d;Kc=fw?i+Wt:i;Ud=fw?i+Wt+d-1:i+Wt-1;if(Ut<0||Kc<=Ut||Ud<Kc||Ud>=N)Yc Wr;Yq}Wn four(Yx,Va,Ui&m,Zc Yw,Zc bias){Zw r=Vc Xa x=Zv(N),y Zs(r&7)<2&&Wx)x=Yi[BADA[Zv(Wx)]]Xa u=Z5[x]Zs(r&24)&&J3[u])y=Yi[PREF[24*u+Zv(1+Zv(Yz 12,J3[u])))]Vp];Y0(r&32)&&Jh>=4 Ju=K0 Zv(Jh)H7 y=Vy;}Vm y=Zv(N)Zs Kq Zc a=Yz x+1,y),c=Xh x+1,y)Xa p=1+Zv(Yw),q=1+Zv(Yw)Zs(r&192)H3)p=V8[Z5[y]],q=Up[u]Zs((r>>12)&15)<(Z1)bias)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q;}Vm b=a+p,d=c+q;if(a<0||b>=c||d>N)Yc X5=2;Ut=a;Kc=b;Ud=d-1;m.j=c;Z3 cross=Xv i,Zc j Ya x=Ux(i-1),y=Ux(j-1),v=Ux(i),w=Ux(j);Zk l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);Je+=Jf t&Vg+(z&Vg)-Jf l&Vg+(h&Vg);Hz+(h Vs);};cross(a,c);cross(b,d);Km=(Yo[d]-Yo[b])*(Yu[c]-Yu[a])-(Yu[d]-Yu[b])*(Yo[c]-Yo[a]);Yq}Wn fourPrec(Zi J1;Wq)Zb v:K2[X0])if(Vy>=b&&Vy<d)Yc V9=c;k<d;k++)Zb v:V7[X0])if(Vy>=b&&Vy<c)Yc Yq}Wn fourFeas(Zi J1;Wq
)if(k+d-b>hi[X0])Yc V9=c;k<d;k++)if(k+a-c<lo[X0])Yc Zc step=d-c-(b-a)Zs step)V9=b;k<c;k++)if(k+step<lo[X0]||k+step>hi[X0])Yc Zd fourPrec(Ke;}Yd fourApply(J1;Zc temp Yk;Z3 p=Jv;copy(p+a,p+b,temp);copy(p+c,p+d,Hu)Q0+a+(d-c),p+b,(c-b)*Y9);copy(temp,Hu,p+d-(b-a));copy(Hu,Hu+(d-c),p+a);s.W9(a,d-1);}Wn Q8(Ka){Zd X5==2?fourFeas(Ke:X5==0?feasibleBlock(Ke:feasibleSwap(Ke;}Z7 Yt applyMove(Yg Y8 X5==2)fourApply(Ke;Y0 X5==0)applyBlock(Ke;Vm applySwap(Ke;s.W7;}Z7 Za deltaF(Ka,Zc phase,Za Zy=V2 Y8 phase==0)Zd-(Za)Km*Xi;Vb v=dlogqFast(s.G,Yh,(Za)Je*0.001)-Zy*(Za)Km*Xi-(Za)Jg*2e-6;Zd(H6+Km>B&&Km>0)?-Z9:v;}Vi estimateT0(Yx,Va,Zc phase Qh sum=0;Zc cnt Q1 it=0;it<4000&&cnt<600;it++){Hw,phase)Zs d<0&&isfinite(d)){sum+=-d;cnt++;}}Zd cnt?(sum/cnt)/0.9:1e-6;}Ze Zr Kk;Vi U8=-Z9;Yd Yv(Yx Y8 H6>B)Zd;Za f=s.F()Zs f>U8){U8=f;Kk=s;}}Yd budgetPhase(Zl,Va,Hi){Zr cheapest=s;Za T0=estimateT0(s,Vd,0),T=T0,U9=V2/T,Xw=Zp Zj long it=0;H6>B;it++Y8(it&255)H3 Qh t=Zp Zs t>Zz)Xf Za Um=(t-Xw)/Xh 1e-9,Zz-Xw);T=T0*pow(1e-4,Um);U9=V2/T;}Hw,0)Zs d<0&&Qi>=fastAccept(d*U9)Zf if(!Q8(Ke Zf Vq Zs H6<cheapest.Xb)cheapest=s;}s=std::move(cheapest);}Yr Zo{Ze Ua X9=1000000;Ys Qa=Zt Zc Ve=0,Y5 Yk={},D Yk,Wa Yk;alignas(32)X7 LOK[528],HIK[528],Xu[528];Yt adjust(Yx){Yn<Hp Ya&w=Wa[X0];w=Uc w+(D[k]?2:-1),4,20);}W1 s);Yn<Hp)Y5[W4=Y5[k]+D[k];Ve=Y5[N];}Vk Xo(Zc v,Zc k){Zd Xh{0,Vw-k,k-Vt});}Yt refresh(Yx,Zc k Ju=X0;LOK[k]=Vw-k;HIK[k]=k-Vt;Xu[k]=Wa[v];D[k]=Xu[k]*Xo(v,k);}Yt W1 Yx){Yn<Hp)refresh(s,k)Wu Vv(Zi Ui&m)Kb Ve?Y5[Ud+1]-Y5[Ut]:0;}Hm Reject>Ys run(Zc Q9,Zc to,Zc sh,Zc&Xp,Reject&Wb)Zi{Zb j0=Q9;j0<=to;j0+=16 Ya mx=0,sum=0;if(j0+15<=to){Zb j=j0;j<j0+16;j++Ya w=Xh 0,Xh LOK[j]-sh,HIK[j]+sh));mx=Xh mx,w);sum+=w*Xu[j];}}Vm{Zb j=j0;j<=to;j++Ya w=Xh 0,Xh LOK[j]-sh,HIK[j]+sh));mx=Xh mx,w);sum+=w*Xu[j];}Vl mx>8)Yc Xp+=sum;if(Wb(Xp))Yc}Yq}Hm Reject>Zc Vn(Ka,Zc old,Reject Wb)Zi{if(Qa)Zd 0;V4 a=Ut,b=Kc,c=Ud;if(X5==2 Ya j=m.j,d=c+1,z=-old Zs!run(a,b-1,d-b,z,Wb)||!run(j,c,a-j,z,Wb)||!run(b,j-1,d-j-b+a,z,Wb))Zd X9;Zd z;Vl X5 Ya Ub[c],u=Xo(x,c),v=Xo(y,a)Zs Xh Ji>8)Zd X9;Zd Xu[a]*u+Xu[c]*v-D[a]-D[c]Wu Xp=-old;if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)Zd X9 Zs!run(a,b-1,c-b+1,Xp,Wb)||!run(b,c,a-b,Xp,Wb))Zd X9;Zd Xp;}Yt update(Ka,Zc Xp Y8 Qa)Zd;V4 was=Ve;Ve+=Xp;V4 a=Ut,c=Ud;if(X5==1){refresh(s,a);refresh(s,c);}Vm V9=a;k<=c;++k)refresh(s,k)Zs Ve){V9=was?a:0;k<=(was?c:Hl);++k)Y5[W4=Y5[k]+D[k]Zs was&&Xp)V9=c+2;k<=N;k++)Y5[k]+=Xp;}}};Vi rent;Ze Vb blend=0.253,alive=1.29,valuePrice=1.16;Ze Vb drop=2.4;Yd rerank(Yx,Zc u Ya i=Kp,Y1=0;Za r=1./(Uw)Vj Wk[24],Vh=0.002+100.0*Yh;Zc*Ql=PREF.data()+24*u;Zb v:X8[u]Ya j=Vy,p=Ux(j-1)Vj join=sv(Ji*Yh V6(Ji,lost=sv(p,v)*Yh V6(p,v)Xa dv=Xc(v,i+(i<j)),du=Xc(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yo[j]-Yo[i+1],pm=Yu[j]-Yu[i+1];dCv=Ko*pm-Vx*om;dCu=om*PIN[u]-pm*O[u];}Vm{ll om1=Yo[i+1]-Yo[j+1],pm1=Yu[i+1]-Yu[j+1],om2=Yo[i]-Yo[j],pm2=Yu[i]-Yu[j];dCv=om1*Vx-pm1*Ko;dCu=O[u]*pm2-PIN[u]*om2;}Za penV=Vh*Yz 0.5,0.06*dv)+Uc 0.65*Za(dCv)*Xi,-0.5*Vh,2.0*Vh)Vj penU=Vh*Yz 0.5,0.06*du)+Uc 0.65*Za(dCu)*Xi,-0.5*Vh,2.0*Vh)Xa entry=((penV<=penU?2:1)<<16)|v;Za forgone=p<0?0:lost-res[p]Vj Xn=join-rent*tax[Wh-gammaX*forgone-(1-gammaX)*bid[v]*Q6-Yz penV,penU)-Vh*(0.25*abs(i-j)/N)Zs p>=0)Xn-=Q7*Vh*(trust[p]/16.0)Zs v==X8[u].Xx())Xn+=.35*Vh;Za z=join*r,reg=z-(bid[v]+res[u])*r,di=abs(i+1-j),fee=r*tax[Wh Vj pu=dCu*(r*Xi),pv=dCv*(r*Xi)Vj place=Uc Yz pu+.1*du,pv+.1*dv),-1.,3.)Vj win=.29*Yz 8.,.2*Yz du,dv))-.74*Yz 1.,.2*du)-.54*Yz 1.,.2
*dv)Vj fresh=1.9*z+3.02*reg-1.16*Xh 0.,reg)-1.18*forgone*r-1.37*Yz 1.,fee);fresh+=win-.4*Yz 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X8[u].Xx());fresh-=alive*(p>=0?trust[p]/16.:0.);fresh-=valuePrice*(.39*Uc pu,-1.,3.)+.25*Uc pv,-1.,3.)-.24*Uc Yz pu,pv),-1.,2.)+.71*place+.51*Uc place,0.,2.));Xn=(1.-blend)*Xn*(r*4.9)+blend*fresh-drop*(i+1==j)Xa k=Y1++;Y7 k&&Wk[k-1]<Xn){Wk[k]=Wk[k-1];Ql[k]=Ql[k-1];--k;}Wk[k]=Xn;Ql[k]=entry;}}Vi initialExtraPrice(Yx Qh sum=0.0;Us)sum+=abs(Za(Ko)*Yu[N]-Za(Vx)*Yo[N])*Xi;Zd Uc 0.003*N/(sum+0.1),0.45,4.0);}Vk tableQ Yk[32],slotsQ[25][32];Ze Zk Zm Yk Yk;Yd fillQ(Zc u,Z1 sh Ya cs=Yz sh,(Z1)J3[u]);Yb<32;++i Ya h=slotsQ[cs][i];tableQ[u][i]=cs?PREF[u*24+h]:u;}}Yd initQ(Z1 sh){Yb<=N;i++)Zm[i][N]=Zm[N][i]=0;V9=1;k<=24;++k Qh prob=0,g=0;Zc j Q1 i=1;i<=k;++i)g+=V2/i;Yb<k;++i){prob+=g/k;g-=V2/(i+1);Y7 j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Yp++u){fillQ(u,sh);Us)Zm[Wh=(sr(Ji&Vg+((sr(Ji Vs<<19);}}Vk oldP=2,GAP=6,coalP=3;Wn quick(Yx,Va,Ui&m){Zw r=Vc Xa u=Jf Zw(Zk(r))*N)W2 Zs Zc(r>>Ki(r H4 Vp)*na)H4];Y0(r&3)H3&&Wx)u=BADA[((r H4 Vp)*Wx)H4]Xa x=Kp,e=tableQ[u][(r>>35)&31]Xa v=e Vp;if(Jf r>>47)&7)<oldP&&Jh>=4){v=K0((r>>56)*Jh)>>8 H7 e=v Wu y=Vy Zs Kq Ys Xz=x<y;Ys X2=((e H4)&&((r>>40)&3))?Ys(e Vs:Ys(r>>42&1)Xa gap=1+Jf(r>>50 Vp)*GAP)>>14)Zs Jf r>>43)&7)<coalP)gap=X2?V8[v]:Up[u];{if(X2?(x+Zc(Xz)<Vw-8||x+Zc(Xz)>Vt+8):(y-Zc(Xz)<Kd-8||y-Zc(Xz)>Qo+8))Yc}Zc z=X2?y+gap:x+1-gap;Zc a=Ut=Xz?Yz x+1,Xh 0,z)):y;Zc b=Kc=Xz?(X2?y:x+1):Yz x,Xh y+1,z))Xa c=Xz?Xh y,Yz N,z)):x+1;Ud=c-1;Zc i=a?Z5[a-1]:N,j=Z5[b-1],k=Z5[c-1],A=Z5[a],D=Z5[b],C=c==N?N:Z5[c];Zk g=Zm[i][D]+Zm[j][C]+Zm[k][A],h=Zm[i][A]+Zm[j][D]+Zm[k][C];Je=Zc(g&Xl-Zc(h&Xl;Jg=Zc(g Jm-Zc(h Jm;Km=(Yo[c]-Yo[b])*(U0)-(Yu[c]-Yu[b])*(Uv);Yq}Vk crossed Yk[6],xc Yk,scan;Vi term,Jn;Ze X7 merit Yk Yk;Z7 Zc crossVal(Yx,Zc a,Zc c Qw=Z5[a-1],v=Z5[c-1],Ub[c];Zd merit[u][y]+merit[v][x]-merit[u][x]-merit[v][y];}Yd pairCuts(Yx,Zc u Ya a=Kp+1,n=0,k[6]Zs a<N)Zb z=0;z<J3[u];z++Ya b=Yi[PREF[24*u+z]Vp]Xa d=abs(b-a)Zs!b||d<2 X4 v=Z5[b-1],Ub[b]Xa A=Xc(x,b)+Xc(y,a)Xa B=Xc(u,b-1)+Xc(v,a-1)Xa g=crossVal(s,Qz-Zc(term*28000*(Za(d)/N+.16*Yz 9,Yz A,B))))Zs n>=6&&g<=k[5]X4 t=Yz n,5);Y7 t&&k[t-1]<g)k[t]=k[t-1],Hq[t]=Hq[t-1],--t;k[t]=g;Hq[t]=y;n=Yz 6,n+1);}xc[u]=n;}Wn braid(H8,Zc Yw,Zc bias Qw=U3(N),x=Kp+1 Zs!xc[u]||x>=N)Yc Zc y=Yi[Hq[U3(1+U3(xc[u]))]]Zs x>y)Qm(x,y)Zs!x||x+1>=y)Yc Zc a=0,b=0,c=0,d=0;Za Z4=-1e99;X6<scan;j++){Zw w=Kf Xa i=1+Jf(w W2*Yw)W2 Xa k=(w&15)<(Z1)bias?i:1+Jf(w>>8 Vp)*Yw)H4)Xa A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zs!A||A<0||B>=C||D>=N X4 f=w&16?crossVal(s,A,C):crossVal(s,B,D);ll Xb=(Yo[D]-Yo[B])*(Yu[C]-Yu[A])-(Yu[D]-Yu[B])*(Yo[C]-Yo[A])Vj q=f-Xb*Jn;if(q>Z4)Z4=q,a=A,b=B,c=C,d=D,Km=Xb;Vl!a)Yc X5=2;Ut=a;Kc=b;Ud=d-1;m.j=c;Z3 add=Xv i,Zc j Ya x=Uy-1],y=Z5[j-1],v=Uy],w=Z5[j];Zk l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);Je+=Jf t&Vg+(z&Vg)-Jf l&Vg+(h&Vg);Hz+(h Vs);};add(a,c);add(b,d);Yq}Vi coins[4096];Vk multiK,nShift;Wn fan(H8,Za U9,Za Zy,Za slack,Za&Wl){Zw a=Kf,b=Kf Xa u=Jf Zw(Zk(a))*N)W2 Zs Zc(a>>Ki(a H4 Vp)*na)H4];Y0!(a&3)&&Wx)u=BADA[((a H4 Vp)*Wx)H4]Xa i=Kp+1,e=tableQ[u][a>>35&31],v=e Vp;if(Zc(a>>46&7)<oldP&&Jh>=4){v=K0(a>>56)*Jh>>8 H7 e=v Wu j=Vy Zs i==j||i-1==j)Yc Ys X2=e H4&&(a>>40&3)?Ys(e Vs:Ys(a>>42&1)Zs X2?Xc(v,i-(i>j))>8:Xc(u,j-(i<=j))>8)Yc Zc x=i==N?N:Uy],y=!j?N:Z5[j-1];ll q=Yo[j]-Yo[i],p=Yu[j]-Yu[i]Vj P=Xi*Zy*p,Q=Xi*Zy*q;Zc gap=Zc(a>>43&7)<coalP?(X2?V8[v]:Up[u]):1+Jf(a>>50)*nShift)>>14)Xa mn=i<j?(
X2?j+1:0):j+1,mx=i<j?(X2?N:i-1):i-1;if(mn>mx)Yc Zc k=X2?Yz mx,j+gap):Xh mn,i-gap);Zk l=Zm[Wh,h=Zm[u][x]+Zm[y][v];Vb Vh=Yh*Kj;Za th=1/U9,Z4=0;Zc kept=-1;Zb t=0;t<multiK;t++Ya w=k+(X2?t:-t)Zs w>mx||w<mn)w=X2?mn+t-1:mx-t+1;if(w<mn||w>mx)Xf Zc o=w?Z5[w-1]:N,d=w<N?Z5[w]:N;Zk ge=l+Zm[y][d]+Zm[o][x],old=h+Zm[o][d]Xa dg=Zc(ge&Xl-Zc(old&Xl,dr=Zc(ge Jm-Zc(old Jm Vj Jo=coins[b&4095]*th;Za z=slack+dg*Vh-dr*2e-6-(Yo[w]-Yo[i])*P+(Yu[w]-Yu[i])*Q+Jo;if(z>Z4){Z4=z;Wl=Jo;kept=w;Je=dg;Jg=dr;Xf}b>>=12;Vl kept<0)Yc k=kept;Ut=Yz{i,j,k});Ud=Xh{i,j,k})-1;Kc=i+j+k-Ut-Ud-1;Km=(Yo[k]-Yo[i])*p-(Yu[k]-Yu[i])*q;Yq}Vk maxBlock,extendC;J9 lift(Yg,Zo&w,Za Jo,Uu,RNG&r Xg=Ud+1;Ys Xd=b-a<c-b;if(Yz b-a,c-b)>4||c-a<3)Yc Zw keep[8]={};Z3&Ql=Xd?DESC_BS:ANC_BS;Z3 add=Xv v H5*p=&Ql[ANC_W*v]Yy z=0;z<ANC_W;z++)keep[z]|=p[z];}Xa l=Xd?b:a,h=Xd?c:b;V9=Xd?a:b;k<(Xd?b:c);k++)add(X0)Xa p Yk,t Yk,n=0,f=0;Ys spread=extendC&&U3(16)<extendC;Zc Qn=-1;Zb d=0;d<h-l;d++Ya k=Xd?l+d:h-d-1,x=X0;Ys force=keep[x>>6]>>(x&63)&1 Zs!force&&spread&&k==Qn){force=Hh add(x);Vl force Y8 n>=maxBlock)Yc t[n++]=x;if(spread&&((Xd?V8[x]:Up[x])>1))Qn=k+(Xd?1:-1);}Vm p[a+f++]=x;Vl!n||!f)Yc if(Xd){copy(Z5.Yl+a,Z5.Yl+b,p+a+f);copy(t,t+n,p+c-n);}Vm{reverse(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);copy(Z5.Yl+b,Z5.Yl+c,p+a+n)Wu dg=0,de=0,Vn=-w.Vv(m),u=Ux(a-1),v=u;ll po=Yo[a],dc Q1 i=a;i<=c;i++Ya x=i==c?Ux(c):p[i],y=Ux(i);Zk j=sr(u,x),k=sr(v,y);dg+=Zc(j&Vg-Zc(k&Vg;de+=Zc(j Vs-Zc(k Vs;u=x;v=y;if(i==c)Xf Zc d=Xc(x,i)Zs d>8)Yc Vn+=d*w.Wa[x];dc+=(po-Yo[Yi[x]])*PIN[x];po+=O[x];Vl H6+dc>B||dg*Kj*Yh-de*2e-6-Zy*dc*Xi+Jo<=Z0*Vn)Yc copy(p+a,p+c,Z5.Yl+a);s.W9(a,c-1);H6+=dc;s.Gi+=dg;s.Ei+=de;s.syncGE();w.update(s,m,Vn);Yq}Vi shock[65536],therm,baseNoise;Vk lenG,keepG;J9 heatBath(H8,Za U9,Uu,Za&Wl Ya a=(Wx&&U3(4)H3)?(Yi[BADA[U3(Wx)]]+1)%N:U3(N)Xa Wt=Yz N-a,U3(16)<keepG?V8[Z5[a]]:1+U3(lenG))Xa b=a+Wt,Ub[b-1],lo0=0,hi0=N-Wt;Zb i=a;i<b;i++Qw=Uy];lo0=Xh lo0,Kd-i+a);hi0=Yz hi0,Qo-i+a)Yy v:V7[u])if(Vy<a)lo0=Xh lo0,Vy+1)Yy U5)if(Vy>=b)hi0=Yz hi0,Vy-Wt);Vl lo0>hi0)Yc Zc l=Ux(a-1),h=Ux(b);Z3 Xn=Xv i,Zc j){Zk z=sr(i,j);Zd Zc(z&Vg*Yh*Kj-Zc(z Vs*2.e-6;}Vj Q6=Zy*Xi*(U0),beta0=Zy*Xi*(Uv)Vj c0=Xn(l,x)+Xn(y,h)-Xn(l,h)-Q6*Yo[a]+beta0*Yu[a];Z1 Vr=Kf Vp;Za T=therm/U9,ss=0;Zc Wv=-1;Za Z4=c0+T*baseNoise*shock[Kf Vp]-Yz 2.e-3,Z0*8)Yy k=lo0;k<=hi0+Wt;k++Y8(k>=a&&k<=b)||(k<a?k:k-Wt)<lo0||(k<a?k:k-Wt)>hi0 X4 i=Ux(k-1),j=Ux(k)Vj z=Xn(i,x)+Xn(y,j)-Xn(i,j)-Q6*Yo[k]+beta0*Yu[k]Vj nx=shock[(Vr+k)Vp]*T;if(z+nx>Z4)Z4=z+nx,Wv=k,ss=nx;Vl Wv<0)Yc Ut=Yz a,Wv);Ud=Xh b,Wv)-1;Kc=Wv<a?a:b;Wr;Wl=Xh 0.,ss);Yq}Vk invK,invQ Yk[12],nr Yk;Yd Uz{Z6 v++Ya n=0;Za Qk[12];Ye{if(Xu[Wh<-1e6 Wo x=Xu[Wh-Q6*res[u]Xa t=Yz 11,n)Zs n==12&&x<=Qk[11]Zf Y7 t&&x>Qk[t-1])Qk[t]=Qk[t-1],invQ[v][t]=invQ[v][t-1],t--;Qk[t]=x;invQ[v][t]=u;n=Yz 12,n+1);}nr[v]=n;}}Vk layers;Vi origin,extension,recovery;Vi weightR,limitR,pruneR,scal;Ze array<ll,3>oldKey[24];Vk Qb;Vk tick,timeoutR;Vi caution;Vk dead Yk Yk;Vk nextK,stepK;Z7 Yt turn(Kz,Zi Ui&m,Zc Xp Y8 w.Qa){Vq;Zd Wu*p=Jv+Ut,x=Kc-Ut,y=Ud+1-Kc,t Yk Zs x<y){Qq(t,p,Y9*x)Q0,p+x,Y9*y);Qq(p+y,t,Y9*x);}Vm{Qq(t,p+x,Y9*y)Q0+y,p,Y9*x);Qq(p,t,Y9*y)Wu was=w.Ve;w.Ve+=Xp;Zc Xw=was?w.Y5[Ut]:0;ll o=Yo[Ut],r=Yu[Ut]Yy k=Ut;k<=Ud;k++Ju=X0;Z3&z=data0[v];Vy=k;Yo[W4=o+=z.o;Yu[W4=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Xu[k]=w.Wa[v];w.D[k]=b*Xh 0,Xh l,h));w.Y5[W4=Xw+=w.D[k];Vl w.Ve Y8!was)fill(w.Y5+1,w.Y5+Ut+1,0)Zs!was)fill(w.Y5+Ud+2,w.Y5+N+1,Xw);Y0 Xp
)V9=Ud+2;k<=N;k++)w.Y5[k]+=Xp;}s.W7;}J9 retried;J9 chainStep(Kz,Zi Ui&m,Za room,Uu,Zc Ww Y8 Ww==Qb)retried=Zt Zc old=w.Vv(m);oldKey[Ww]={H6,s.Gi,s.Ei};Z3 no=[]Wp{Yc}Xa v=w.Vn(s,m,old,no)Zs v==w.X9)Yc turn(s,w,m,v);room-=v*Z0;Zc cuts[3]={Ut,Ut+Ud+1-Kc,Ud+1}Xa g=-1;Za low=1e5;V9:cuts)if(k&&k<N Ya x=Z5[k-1],y=X0 H9 Vj z=(e&Xl*Kj*Yh-.002*((e Jm*Kj)-res[x]-bid[y]Zs z<low)g=k,low=z;Vl g>0 Qw=Z5[g-1],v=Z5[g]Xa limit=Yz J3[u],stepK)Xa n=Yz invK,nr[v])Vj Z4=Ww?-extension:0.,remain=0;Za bound=Ww?-extension-limitR*scal:0.;Za ceiling=Ww?pruneR*scal:0.;Ui more,backup;Zc arg1=N,arg2=N;Zi Ys branch=Ww&&!retried;Za Xt=Z4,K8=0.;Zc Jp=limit+n;Zc trials=Jp?nextK:0;Zc z0=0,Wt=1;Zc a0=Z5[g-1],b0=Z5[g];Zk old=Zm[a0][b0]Yy t=0;t<trials;t+=2 Ya z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;Zc i=g,j=g;if(z<limit)j=Yi[PREF[u*24+z]Vp];Vm i=Yi[invQ[v][z-limit]]+1;Zc gap=Wt Zs++z0==Jp)z0=0,++Wt;if(i==j||i==j+1 X4 a=Yz i,j),b=Xh i,j)Xa xi=i==g?a0:Uy-1],yi=i==g?b0:i==N?N:Uy],xj=j==g?a0:j?Z5[j-1]:N,yj=j==g?b0:Z5[j];Zk one=Zm[xi][yj],two=old+(i==g?Zm[xj][yj]:Zm[xi][yi]);ll po=Yo[i],pp=Yu[i],O2=Yo[j]-po,P2=Yu[j]-pp;Zc k0=i>j?Xh a+1,b-gap):Xh 0,a-gap),k1=i>j?Yz b-1,a+gap):Yz N,b+gap)Yy X2=0;X2<2;X2++Ya k=X2?k1:k0;if(k==a||k==b Zf Ui h;Zc L=h.a=Yz a,k),D=Xh b,k),C=h.b=a+b+k-L-D;h.c=D-1;if(L==Ut&&D-1==Ud&&C==cuts[1]Zf if(!w.Qa&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8)X4 xk=k?Z5[k-1]:N,yk=k<N?X0:N;Zk A=one+Zm[xj][yk]+Zm[xk][yi],Z=two+Zm[xk][yk];h.dGi=Zc(A&Xl-Zc(Z&Xl;h.dEi=Zc(A Jm-Zc(Z Jm;h.dC=(Yo[k]-po)*P2-(Yu[k]-pp)*O2;Za rem=room+h.dGi*Kj*Yh-Kt*h.dEi-h.dC*Zy*Xi;Zc d=w.Vv(h)Zs rem+Z0*d<=bound X4 p=w.Vn(s,h,d,Xv z){Zd rem<=Z0*z+bound;})Zs p==w.X9||rem<=Z0*p+bound Wo Qs=room+deltaF(s,h,1,Zy)Vj K9=Qs-Z0*p;if(K9<=bound Zf array<ll,3>Wk{H6+h.dC,s.Gi+h.dGi,s.Ei+h.dEi}Xa ix=Ww;Y7 ix<=Qb&&oldKey[ix]!=Wk)ix++Zs ix<=Qb Zf if(K9>0 Y8!Y2,h)Zf turn(s,w,h,p);Yq}{Z3 weak=Xv x,Zc y Y8 x==N||y==N)Zd 0.;Za q=res[x]+bid[y]H9;Zd q-(e&Xl*Kj*Yh+.002*((e Jm*Kj);}Vj opt=Xh{weak(xi,yj),weak(xj,yk),weak(xk,yi)});K9+=Yz ceiling,weightR*opt)Zs K9<=H1 X4 x=Z5[L],y=Z5[D-1]Zs tick-dead[x][y]<timeoutR)K9-=caution*scal;if(K9<=H1||!Y2,h)Zf if(K9>Z4 Y8 branch)backup=more,Xt=Z4,K8=remain;Z4=K9;more=h;remain=Qs;arg1=x;arg2=y;}Y0 h.a!=more.a||h.b!=more.b||h.c!=more.c){backup=h;Xt=K9;K8=Qs;}bound=Xh bound,H1-ceiling);}}Vl more.b Y8 chainStep(s,w,more,remain,Zy,Z0,Ww-1))Yq dead[arg1][arg2]=tick;if(backup.b&&!retried){retried=Hh if(chainStep(s,w,backup,K8,Zy,Z0,Ww-1))Yq}}}Ui inv;inv.a=Ut;inv.c=Ud;inv.b=cuts[1];inv.dC=-Km;inv.dGi=-Je;inv.dEi=-Jg;turn(s,w,inv,-v);Yc}Yr Survival{Zc H2=0,n Yk,Xy Yk;Yt update(Yx){++H2 Qj Qw=X0,v=Ux(k+1)Zs n[u]&&Xy[u]==v)n[u]++;Vm n[u]=1,Xy[u]=v;}}Za strength Y3 Kb n[a]&&Xy[a]==b?Yz 1.,Za(n[a])/Xh H2,1)):0.;}}Wc;Yr Trellis{using U64=Zw;Ze Ua M=3841,H=8192,K=12288,J=4096;Yr Arc{J5 v,Qn;};Yr Front{Zc tail,Y4;Za score;};Yr Set{U64 Wk;Zc head;ll Wd;U64 sig;};Yr Map{Set Wy[M+1]Xa Y1=0;Zc Ql[H]={};X7 Wz[4][J],Y4[4][M+1];Yt W1){Y1=0;memset(Ql,0,sizeof(Ql));memset(Wz,0,sizeof Wz)Wu slot(U64 x){Z1 g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Y7 Ql[g]&&Wy[Ql[g]].Wk!=x)g=(g+1)&(H-1);Zd g Wu add(U64 x,U64 sig=0 Ya&i=Ql[slot(x)]Zs!i){i=++Y1;Wy[i]={x,-1,0,sig}Yy Ht<4;b++H5&w=Wz[b][(sig>>(b*12))&(J-1)];Y4[b][i]=w;w=i;}}Zd i;}}tables[2];Front line[2][K];Arc choice Yk[K];X7 p[M]Yk;U64 Wk[512],U7[M],tag Yk,Ha[M]Xa n=0;Zc W0=3840;Za Xw=0.283,Y4=Xw;Trellis(){RNG r(93979)Yy z=0;z<512;z++){Wk[z]=(Kf&~511ull)|z;if(z<505)tag[z]=Kf&~(U64
(J-1)<<((z&3)*12));}}Yt save(Yx,Za Um Y8 Um<Y4||n>=W0||n>=M-1)Zd;copy_n(Jv,N,p[n++]);Y4+=(.985-Xw)/W0;}Yt solve(Zl,Za stop,Zc We=0,Za Zy=1.){copy_n(Jv,N,p[n])Xa r=n+1-We;Wf(U7,r,0);Wf(Ha,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->W1);x->Wy[x->add(0)].head=0;u[0]={N,-1,0}Vj V3=Yh*Kj;Za Z4=Wi;Zc end=-1,idx=-1;Za Wl=0;Z3 w=[&]Y3{Zk h=Zm[a][b];Zd(h&Xl*V3-(h Jm*Kt;}Xa by[M]Qj Y8!(k&3)&&Zp>stop)Xf y->W1)Yy j=0;j<r;j++Ju=p[j+We][k];U7[j]^=Wk[v];Ha[j]^=tag[v];by[j]=y->add(U7[j],Ha[j])Wu q=0;Zc ref=X0,Q7=k?Z5[k-1]:N;Wl+=w(Q7,ref)-Yo[k]*PIN[ref]*Xi*Zy;Zb h=1;h<=x->Y1;h++){Set&Q9=x->Wy[h]Zs Q9.head<0 Zf Zb Ht<4;b++)Zb t=y->Wz[b][(Q9.sig>>(12*b))&(J-1)];t;t=y->Y4[b][t]){U64 Xp=Q9.Wk^y->Wy[t].Wk;Zc z=Xp&511 Zs(z&3)!=b||z>=N||Xp!=Wk[z]||lo[z]>k||hi[z]<k Wo Qs=-1e30;Zc arg Q1 i=Q9.head;i>=0;i=u[i].Y4 Qh f=u[i].score+w(u[i].tail,z)Zs f>Qs)Qs=f,arg=i;}Qs-=Q9.Wd*PIN[z]*Xi*Zy;Set&to=y->Wy[t];to.Wd=Q9.Wd+O[z]Zs q>=K Zf choice[k][q]={(J5)z,(J5)arg};v[q]={z,to.head,Qs};to.head=q;if(t==by[r-1]Ya Xy=k+1<N?Z5[W4:N;Za f=Qs-Wl+w(z,Xy)-w(ref,Xy)Zs f>Z4)Z4=f,end=k,idx=q;}++q;}Vl!q)Xf Qm(Ji;Qm(x,y);Vl end<0)Zd;Z3 ans=Z5;V9=end;k>=0;k--H5 a=choice[k][idx];idx=a.Qn;ans[k]=a.v;Vl X1(ans)&&scoreF(ans)>s.F()+Wi Y8 fullCost(ans)<=B)s.W1 ans),Ym Y0 Zy<2.5&&Zp<stop)solve(s,stop,We,Zy==1.?1.5:2.5);}}};Ze Trellis net;Yr Flow{Zw known Yk[8]={};X7 Qn Yk={},place Yk={}Xa periods=0;Za turn=1.,nov=1.,response=1.,switched=-1.;Yt observe(Yx,Za X3 Ya dif=0,add=0,dist=0 Qj Qw=X0,v=k==Hl?N:Z5[W4;Zw&Ql=known[u][v/64],h=Qf(v&63);dif+=v!=Qn[u];add+=!(Ql&h);Ql|=h;dist+=Yz 12,abs(place[u]-k));place[u]=k;Qn[u]=v;Vl++periods==1)Zd;Za z=dif+.03*N;turn+=.2*(Za(dif)/N-turn);nov+=.2*(add/z-nov)Vj movement=Uc dist/(9.*z)-(1.23-.46*X3),-.55,.55);response=exp(0.5625*movement)Vj detect=nov;if(switched<0&&X3<origin&&X3>=.18&&detect<0.07){switched=X3;origin=X3;}}}K3;Yr Pivot{Zc mode=1,extent=12,outer=5;Zc every=2048,bias=5;Za heat=.35,Xw=.28;Yr Option{ll Xb;Za Wk;Zc cut,K9,risk,Xp;};Yr List{Option a[16]Xa n,edge;Yt put(Option q Ya j=n++;Y7 j&&a[j-1].Wk<q.Wk)a[j]=a[j-1],--j;a[j]=q;}};Yr Pick{Ui m;Zc mid=0,Xp=0;Za Xn=0,Wk=0;};Vi jitter(Za amp,Z1 seed,Zc u,W5 amp*shock[((seed^Z1(u*509+v))*0x9e3779b9u)H4];}Ys choose(Yx,Zi Zo&w,Zc h,Uu,Za Jo,Za scatter,Z1 seed,Pick&ans){List Xz[41],Xd[41]Xa sizes[2]={};Vb V3=Yh*Kj;Zi Ys clean=Qsum+s.G>=1.;V4 f=Z5[h-1],t=Z5[h];Z1 base=Zm[f][t]Yy X2=0;X2<2;X2++Ya n=X2?N-h:h;Z3 groups=X2?Xd:Xz;Zb Ja=0;Ja<=Yz n-1,extent);Ja++Ya i=X2?h+Ja:h-Ja;Zc u=X2?Uy]:Uy-1]Zs Xc(u,h-1+X2)>8||(!Ja&&mode==2)Zf Z3&q=groups[sizes[X2]];q.n=0;q.edge=u Zs!Ja)q.put({0,0,h,0,0,0});Vm Zb Wt=1;Wt<=Yz n-Ja,outer);Wt++Ya c=X2?i+Wt:i-Wt;Ui m;Ut=X2?h:c;Kc=i;Ud=(X2?c:h)-1 Zs!Y2,m))Xf Zc Xp=w.Vn(s,m,w.Vv(m),[]Wp{Yc})Zs Xp==w.X9 X4 p=c?Z5[c-1]:N,d=c<N?Z5[c]:N;Z1 old=Zm[p][d]+Zm[Uy-1]][Uy]];Z1 fresh=X2?Zm[p][t]+Zm[Uy-1]][d]:Zm[p][Uy]]+Zm[f][d]Xa g=Zc(fresh&Xl-Zc(old&Xl,r=Zc(fresh Jm-Zc(old Jm;ll money=(Yo[Ud+1]-Yo[i])*(Yu[i]-Yu[Ut])-(Yu[Ud+1]-Yu[i])*(Yo[i]-Yo[Ut]);q.put({money,g*V3-r*Kt-money*Zy*Xi-Xp*Z0,c,g,r,Xp});Vl q.n)++sizes[X2];}}Zb Uj<sizes[0];a++)Zb Ht<sizes[1];b++H5&x=Xz[a];Z3&y=Xd[b]Xa u=x.edge,v=y.edge Zs(u==f&&v==t)||(mode==3&&u!=f&&v!=t)Zf Z1 e=Zm[Wh Xa g=Zc(e&Xl-Zc(base&Xl,r=Zc(e Jm-Zc(base Jm Vj center=g*V3-r*Kt+Jo;Za noise=jitter(scatter,seed,Ji Vj Q2-1.e-12;Yb<x.n;i++H5&l=x.a[i]Zs clean&&l.Wk+y.a[0].Wk<cutoff)Xf X6<y.n;j++H5&z=y.a[j]Zs clean&&l.Wk+z.Wk<cutoff)Xf Ui m;Ut=l.cut;Ud=
z.cut-1;Kc=Kp+1;m.j=Vy;Je=g+l.K9+z.K9;Jg=r+l.risk+z.risk;Km=l.Xb+z.Xb;Zc Xp=l.Xp+z.Xp;Za d=Uk,1,Zy)-Z0*Xp;if(d+Jo<=0 Wo Ve=d+Jo+noise;if(Ve>ans.Wk)ans={m,h,Xp,d,Ve},Q2-1.e-12;}}}Zd ans.mid!=0;}Yd apply(Kz,Zi Pick&ans H5&m=ans.m;Zc h=ans.mid;Z3 b=Z5.Yl Zs Kc<h)rotate(b+Ut,b+Kc,b+h)Zs m.j>h)rotate(b+h,b+m.j,b+Ud+1);s.W9(Ut,Ud);s.W7;w.update(s,m,ans.Xp);}Ys drive(Kz,RNG&r,Za U9,Uu Ya h=1+U3(Hl)Zs Wx&&U3(8)<bias)h=Yz Hl,Yi[BADA[U3(Wx)]]+1);Pick a;Z1 seed=Kf Zs!choose(s,w,h,Zy,Z0,coins[seed&4095]/U9,heat/U9,seed,a))Yc apply(s,w,a)Zs!w.Ve)Ym Yq}};Yd refreshValues(Yx){Zb Uj<N;++a){BESTV[a]=-1e9;Zb c:X8[a])BESTV[a]=Xh BESTV[a],sv(a,c)*Yh V6(a,c)-gammaX*bid[c]);}}Yd mirror(Kz,Z1 Zu){mirrored=!mirrored;Qm(O,PIN);Qm(V7,K2);Qm(ANC_BS,DESC_BS);reverse(topo.Yl,topo.Qp);Ug Ya l=lo[i];lo[i]=Hl-hi[i];hi[i]=Hl-l;data0[i]={Zc(O[i]),Zc(PIN[i]),X7(lo[i]),X7(hi[i])};Qm(res[i],bid[i]);xc[i]=0;X6<i;j++){Qm(SR[i*N+j],SR[j*N+i]);Qm(merit[i][j],merit[j][i]);Qm(tax[i][j],tax[j][i]);Qm(Xu[i][j],Xu[j][i]);Qm(dead[i][j],dead[j][i]);}}Zb t=0;t<Jh;t++Ya a Yk;Wf(a,N,-1);Yf Ju=K0 t]Zs v>=0)a[v]=u;}Ye K0 t]=a[u];}Z3 flip=[&](Zr&x){reverse(x.p.Yl,x.p.Qp);x.W9(0,Hl);};Qm(V8,Up)Zs Wc.H2){Survival tmp{};tmp.H2=Wc.H2;Wf(tmp.Xy,N,-1)Uh a++Ya b=Wc.Xy[a]Zs b>=0)tmp.Xy[b]=a,tmp.n[b]=Wc.n[a];}Wc=tmp;Vl K3.periods Ya old Yk;Wf(old,N,N)Uh a++){old[K3.Qn[a]]=a;K3.place[a]=Hl-K3.place[a];}copy_n(old,N,K3.Qn)Uh a++){K3.known[a][N/64]&=~(Qf(N%64))Yy Ht<a;b++H5&x=K3.known[a][b/64];Z3&y=K3.known[b][a/64]Zs((x>>(b%64))^(y>>(a%64)))&1)x^=Qf(b%64),y^=Qf(a%64);}}}flip(s);flip(Kk);w.W1 s)Qj)w.Y5[W4=w.Y5[k]+w.D[k];Yb<Hn;i++)reverse(net.p[i],net.p[i]+N)Xa lower Yk,upper Yk;Yf Ya a=Kd,b=Qo Yy v:V7[u])a=Xh a,Vy+1)Yy U5)b=Yz b,Vy-1);lower[u]=a;upper[u]=b;}Vb local=.47,dis=.65,Xb=.72;Ye Ue(Xu[Wh>-100. Ya i=Kp,j=Vy;Z3 penalty=Xv a,Zc k,Zc d Ya Wv=k-(d<k)Vj charge=Za((Yo[k]-Yo[d])*PIN[a]-(Yu[k]-Yu[d])*O[a])*Xi;Zc gap=Xh 0,Xh lower[a]-Wv,Wv-upper[a]));Zd Xb*Uc charge,-.4*scal,2.*scal)+dis*scal*Yz 1.,.24*gap);}Vj fee=Yz penalty(u,j,i),penalty(v,i+1,j));Xu[Wh=sv(Ji*Yh-.002*rv(Ji-.075*tax[Wh-local*(fee+scal*.55*abs(i-j)/N);}U2;initQ(Zu);Uz;Jy;}Ze Ua archEvery=32,archLen=5;Ze constexpr Za archStart=.29,archHeat=1.3;J9 arch(Kz,RNG&r,Za U9,Uu Qw=U3(N)Zs Wx&&U3(3)H3)u=BADA[U3(Wx)]Xa v=tableQ[u][U3(32)]Vp;if(U3(3)H3&&nr[u]){v=u;u=invQ[v][U3(Yz nr[v],5))]Wu b=Kp+1,c=Vy Zs b+2>c)Yc Zc l=Yz b,1+U3(archLen)),q=Yz N-c,1+U3(archLen))Zs U3(2))l=Up[u]Zs U3(2))q=V8[v]Xa a=b-l,d=c+q;if(a<0||d>N)Yc Zc lo0=Xh{b+1,Kd-4,Vw-5}),hi0=Yz{c-1,Qo+6,Vt+5})Zs hi0<lo0)Yc ll L=Uv,R=Yo[d]-Yo[c],P=U0,Q=Yu[d]-Yu[c]Xa Ub[d-1],i=a?Z5[a-1]:N,j=d==N?N:Z5[d],f=Z5[b],t=Z5[c-1];Z1 add=Zm[i][f]+Zm[t][j]+Zm[Wh;Z1 sub=Zm[i][x]+Zm[u][f]+Zm[t][v]+Zm[y][j]Vj temp=archHeat/U9;Za Z4=0;Pivot::Pick ans;Zb h=lo0;h<=hi0;h++Ya k=Z5[h-1],z=Z5[h];Z1 A=add+Zm[k][x]+Zm[y][z],B0=sub+Zm[k][z];Ui m;Ut=a;Kc=b;m.j=c;Ud=d-1;Je=Zc(A&Xl-Zc(B0&Xl;Jg=Zc(A Jm-Zc(B0 Jm;Km=(Yo[h]-Yo[b])*P-(Yu[h]-Yu[b])*L+(Yu[c]-Yu[h])*R-(Yo[c]-Yo[h])*Q;Za K8=coins[Kf&4095]*temp;Za raw=Je*Yh*Kj-Jg*2.e-6-Km*Zy*Xi+K8;if(raw+Z0*w.Vv(m)<=Z4 Zf Ui p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;Z3 no=[]Wp{Yc}Xa Xz=w.Vn(s,p,w.Vv(p),no)Zs Xz==w.X9 X4 Xd=w.Vn(s,p2,w.Vv(p2),no)Zs Xd==w.X9 Wo Xp=Uk,1,Zy)+K8-Z0*(Xz+Xd)Zs Xp<=Z4||!Y2,p)||!Y2,p2)Zf Z4=Xp;ans={m,h,Xz+Xd,Xp,Xp};Vl!ans.mid)Yc Pivot::apply(s,w,ans)Zs!w.Ve)Ym Yq}Yr Drift{J5 lag[32]Yk;Zc at=0;Za ema=-1;Za observe(Yx,Zc n,Za goal,Zc Ks,Za target,Za Q6 Ya different
=0,index=at++%n;Ug Qw=Uy],v=Ux(i+1);different+=lag[index][u]!=v;lag[index][u]=v;Vl at<=n)Zd 1.;Za ratio=(different+.05*N)/(Ks+.05*N)Vj ref=(N*(1.-exp(-target*8192*n*.46/N))+.05*N)/(goal+.05*N)Vj rel=Uc ratio/ref,.35,2.5)Zs ema<0)ema=rel;ema+=.17*(rel-ema);Zd pow(ema,Q6);}}drift;Yd anneal(Zl,Va,Hi,Za heat=V2,Za mu0=0.0 Y8 heat>.5&&N>=50)K7(V0 s.G));Vb curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;V4 mode=1,Yw=4,bias=6;Vb factor=2.09,initprice=0.71,pEnd=0.747;scan=2;term=.6;Za qq=1./QG_EST;Jn=29000/(qq*100+.002);W6){xc[i]=0;X6<N;++j)merit[i][j]=Zc(Jn*(qq*sv(i,j)-.002*rv(i,j)));}Jn*=Xi;Vb live=0.874,kept=1.4,rho=.27,K5=.05;Za ema=-1;Zc hist Yk;Ug)hist[Uy]]=Ux(i+1);V4 chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Za&d:shock Qh u=(Zv(1048576)+.5)/1048576.;d=-log(-log(u));}weightR=.9;limitR=.5;pruneR=.7;scal=Uw;layers=7;recovery=2.18;nextK=30;stepK=5;origin=.34;Vb grantW=0.76,gateW=1,radiusW=1.5;V4 freq=8;caution=.6;timeoutR=17;Vb lose=2.52;invK=stepK;if(invK&&N>=50)Uz Vj X3=0;Vb ramp=lose*1.875,pivot=.018;V4 liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Yb<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP=5;conf=1.5;Q7=.06;rent=.05;Zi Ys adapt=N>=20,Xq=heat>0.5;if(Xq){Jh=Xj.slot=0;Wf(V8,N,1);Wf(Up,N,1);}Za Vh=0.001+38.0*Yz 0.01,Yh)Vj T0=adapt?Vh*(Xq?0.38:0.135):heat*estimateT0(s,Vd,1)Vj Tend=adapt?Vh*0.055:T0*1e-4;Za U9=V2/T0,adj=0.0;long Xy=0;Za Xw=Zp,invDur=V2/Xh 1e-9,Zz-Xw);Ym long U1=0,Vf=0;Zo win;Zr peak;Za Hb=-Z9;Zc arcs=0 Zj Zi Z3&Ql:K2)arcs+=Zc(Ql Yj);Zi Z1 Zu=N<50?0u:(4*arcs<N?6:13);V4 fq=15-mode;if(Zu)initQ(Zu);Ys soft=Ho&&H6<=B;if(soft){Wf(win.Wa,N,4);win.W1 s);win.Qa=Hh Ye if(Kd||Qo!=Hl)win.Qa=Zt}Za control=V2;Zc Wm=0;Vb extra=(Ho)?initialExtraPrice(s):0.0;Za Z0=0.0,Zy=V2;Z3 closeWindows=[&](){soft=false Zs!Qy)Zd;Z3 p=Q4(Z5)Zs X1(p)&&V1<=B)s.W1 p);Vm s=Kk;Qy=0;Ym}Vj nextMerge=.625;Za reflect=.45;constexpr Za sens=.92,goalTune=1.1,startLag=.28;Ua tau=15;Ze Pivot dual;RNG pivotRng(Vd.s^0xabb195c18ULL)Zj;;Vf++Y8(Vf&255)H3 Qh t=Zp;tick=1+timeoutR+Zc(Vf>>10)Zs t>Zz)Xf Za Um=(t-Xw)*invDur;X3=Um;if(soft&&Um>=reflect&&Um<.956&&!(Vf&16383)){reflect+=.25;mirror(s,win,Zu);Hb=-1e20;Z3 invert=[](Z3 Ql Ya Qn Yk;Wf(Qn,N,-1);Ug)if(Ql[i]>=0)Qn[Ql[i]]=i;copy_n(Qn,N,Ql);};invert(hist);Yn<Yz tau,drift.at);k++)invert(drift.lag[k]);Vl soft&&Um>=archStart&&!(Vf&(archEvery-1)))X6<Xh 1,256/archEvery);j++)U1+=arch(s,win,Vd,U9,Zy,Z0)Zs soft&&dual.mode&&Um>=dual.Xw&&Um<.982&&!(Vf&(dual.every-1))&&dual.drive(s,win,pivotRng,U9,Zy,Z0))++U1;if(Ho&&Um>=.08+Wc.H2*.15)Wc.update(s)Zs Ho&&!(Vf&16383))K3.observe(s,Um)Zs Ho Y8!Hn&&Um>=net.Y4){K7(Yh);U2;initQ(Zu);Uz;}net.save(s,Um);Vl Ho&&Um>=nextMerge&&Um<.975&&!Uf){nextMerge+=.085;Zr b=Kk;Za f=U8;net.solve(b,Zz,Xh 0,Hn-960))Zs U8>f+Wi&&U8-s.F()+Z0*Qy>(Zy-1)*(Kk.Xb-H6)*Xi){s=Kk;if(soft){Qy=0;win.W1 s);}}Vl N>=20&&(Vf&16383)H3 Y8!Vf||(Vf&Vg==0)Jy;Vl Zu Y8(Vf&8191)H3)updateCoalitions(s,Vd)Zs Xq&&(Vf&4095)H3 Qh f=s.F()Zs f>Hb){peak=s;Hb=f;Vl(Vf&Vg==0){Xj.save(peak);Hb=-Z9;}Vl(Vf&511)H3 Qw=Jf Vf>>8)%N);rerank(s,u);rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,Zu);fillQ((u+1)%N,Zu);Vl Xq)Zy=V2+initprice*extra*Xh 0.0,V2-Um/pEnd);Y0 mu0>0.0)Zy=V2+mu0*Xh 0.0,V2-1.2*Um);Vl soft Qh u=Um/stopsoft;if(u>=V2)closeWindows();Vm{if(Vf&&!Qy)++Wm;if(Vf&&(Vf&8191)H3){control=Uc control*exp(.10*(CH*.18-Wm/32.0)),.04,4.0);Wm=0 Zs!win.Qa&&(Vf Vp)H3)win.adjust(s);}Z0=Vh*
.075*.25*control*pow(2.0/.075,u*u);}Vl adapt&&Vf&&(Vf&8191)H3 Qh rate=(U1-Xy)/8192.0;Za decay=Zu&&Xq?fade:0.01;Za target=factor*(Zu?1.2:V2)*(Xq?0.019:0.003)*pow(decay,Um*(1+curve*(1-Um))*cooldown)Xa changes=0;Ug Ya&h=hist[Uy]],v=Ux(i+1);changes+=h!=v;h=v;}Za goal=N*(1-exp(-kept*target*8192/N))Vj ratio=changes/(goal+.02)Zs Ho){ratio*=K3.response;if(Um>=startLag)ratio*=goalTune*drift.observe(s,tau,goal,changes,target,sens);Vl ema<0)ema=ratio;ema+=(ratio-ema)*rho;Za step=Uc-K5*log(.025+live*ema+(1-live)*rate/(target+1e-6)),-.06,.06);adj=Uc adj+step,-1.8,V2);Xy=U1;}U9=V2/(T0*pow(Tend/T0,Um)*exp(adj));}extension=recovery/U9;Ui m;Za Wl=-1;if(Zu&&Vf%GRate==0 Y8!heatBath(Jw,U9,Zy,soft?Z0:0,Wl)Zf}Y0 Zu&&(Vd.s>>60)<(Z1)mode Y8!((Vd.s&7)?braid(Jw,Yw,bias):four(Jw,Yw,bias))Zf}Y0 Zu&&Jf Vd.s>>60))<mode+fq Y8 Wp(Vd.s>>48&15)<chance Y8!fan(Jw,U9,Zy,Z0*Yz 10,Qy),Wl)Zf}Y0!quick(Jw)Zf}Y0!propose(Jw,Zu)Wo d=Uk,1,Zy)Zs soft Ya old=win.Vv(m)Vj Jo=H0;Z3 rescue=[&](Za bump Y8 X5||X3<pivot)Zd;Za grant=Jo*(lose+X3*X3*ramp)Zs X3>=origin+.01&&d+grant<=bump&&Jf Vd.s>>34)&15)<freq Y8 d+grant+radiusW*scal<=bump)Zd;Z3 loss=[&]Y3{if(a<0||b>=N)Zd 0.;Zc Ub[b]H9;Zd res[x]+bid[y]-(e&Xl*Kj*Yh+(e Jm*Kt;}Vj opt=Xh{loss(Ut-1,Kc),loss(Ud,Ut),loss(Kc-1,Ud+1)});grant=gateW*grant+grantW*opt;Vl d+grant>bump&&Y2,m)){Qb=X3>=origin?layers:0;if(chainStep(s,win,m,d+Jo,Zy,Z0,Qb)){++U1 Zs!Qy)Ym}}}Zs d+Jo+Z0*old<=0){rescue(0);Zh}Z3 Wb=Xv x){Zd d+Jo<=Z0*x;}Xa Xp=win.Vn(s,m,old,Wb)Zs Xp==Zo::X9||Wb(Xp)Zf if(!(X5==2?fourPrec(Ke:X5?K6(Ke:Y2,m))Y8!X5&&Zc(Vd.s>>50&15)<liftR&&lift(s,m,win,Jo,Zy,Z0,Vd)){U1++Zs!Qy)Ym}Zh Vl!X5)turn(s,win,m,Xp);Vm{Vq;win.update(s,m,Xp);}}Vm{if(d<0&&d+(H0)<=0 Zf if(!Q8(Ke Zf Vq;}U1++Zs!Qy&&(d>0||soft||Zy!=V2)&&H6<=B)Ym}closeWindows();Ym Wx=0;}Ze uint16_t J6 Yk Yk;Vk Vo=0;Yd buildNetEdges(Y8!Hn){Vo=0;Zd;}W6)memset(J6[i],0,sizeof(uint16_t)*N)Yy r=0;r<Hn;++r){Zi X7*Ql=net.p[r];Yn+1<Hp)J6[Ql[k]][Ql[W4]++;}Vo=Hn;}Z7 Za J7 Y3{if(a<0||b<0||a>=N||b>=N||!Vo)Zd 0.0;Zd Yz V2,Za(J6[a][b])/Vo);}Yr Band{using U64=Zw;Yr Kl{U64 a,b;Kl operator&(Kl x)Kb{a&x.a,b&x.b};}Kl operator|(Kl x)Kb{a|x.a,b|x.b};}Yt mark(Zc k){(k<64?a:b)|=Qf(k&63);}Yt del(Zc k){(k<64?a:b)&=~(Qf(k&63))Wu Wz()Kb a?Xm(a):64+Xm(b)Wu pop(Y8 a Ya i=Xm(a);a&=a-1;Zd i Wu i=Xm(b)+64;b&=b-1;Zd i;}Ys has(Zc k)Kb((k<64?a:b)>>(k&63))&1 Wu Y1()Kb __builtin_popcountll(a)+__builtin_popcountll(b);}operator Ys()Kb a||b;}};Ze Kl Y5(Zc i){Zd{i<64?(Qf i)-1:Hj,i<=64?0ULL:(Qf(i-64))-1};}Ze Ua M=128,H=1<<16,W=1024,K=24;Yr Job{Zc at,to,early,late,Q9,Xy,Wt,Zz;ll o,p;Kl V7,pref;};Yr Line{Kl rem,due;Zc tm,Xy;Z1 hash;Za Xn;};Yr Ed{Za raw,f;Z1 code;Zc src;J5 Jl;};Yr Back{J5 father,Jl;}Xa Yw=244,degree=15,Jp=112,cap=6;Za Qc=1.;Za fee=0.188,noise=.044,alpha0=.24,disp=.12;Zc cutbin[W*(K+8)]Vj margin=.11,bins=126;Za noise0[4096]Vj wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Yk={}Xa tries=5,land=2;Za breadth=1.04,capRange=.6,wide=1.4;Hs>select(Yx,Va Ya n=Yz{N,126,Jp/2+Zv(Jp)})Zs Qi>=chance Ya Xw=Zv(N-n+1)Zs Zv(5)H3)Xw=Zv(2)?0:N-n;Wf(brk,N,1);Zd{Xw,Xw+n}Wu Y1=Yz land,(n+10)/11)Vj Jq=Uw,cash Yk,Qs Yk;Zc Ku Yk,center[2]Xa Xz=N,Xd Q1 i=1;i<N;i++Ya a=Uy-1],b=Uy]Vj ev=sv(Qz*Yh-.002*rv(Qz;cash[i]=(ev-grip*(res[a]+bid[b]))/Jq+mix*(Vo?J7(Qz:Wc.strength(Qz);Ku[i-1]=i;}cash[0]=.5;Za g=1.e6;Zc Wz=Zv(N),Xt=Zv(N)Yy r=0;r<tries;r++Ya i=1+Zv(Hl),a=Uy-1]Xa num=Yz J3[a],14)Zs!num X4 u=X8[a][Zv(num)]Xa j=Kp Zs!j||abs(j-i)<n/6||abs(j-i)>capRange*N Wo b=cash[i]+cash[j]
+(res[a]+bid[u]-sv(a,u)*Yh+.002*rv(a,u))/Jq;if(b<g)Wz=i,Xt=j,g=b;}center[0]=Wz;center[1]=Xt;Za fuzz=wobble*(.5+Qi)Vj w=wide*Yz N,Xh n,Zc(n*(1+Qi))))Yy i=1;i<N;++i Ya d=N;X6<Y1;j++)d=Yz d,abs(i-center[j]))Vj z=(d*Y1-.42*n)/w;Za near=z;Qs[i]=near+breadth*cash[i]-fuzz*shock[Vc Vp];brk[i-1]=0;}J4(Ku,Ku+n-1,Ku+Hl,[&]Y3{Zd Qs[a]<Qs[b];});Yn<n-1;k++Ya i=Ku[k];Xz=Yz i,Xz);Xd=Xh i,Xd);brk[i-1]=1;}Xz=Xh 0,Xz-1);Xd=Yz N,Xd+1)Zs Xz<n/6)Xz=0;if(N-Xd<n/6)Xd=N;Zd{Xz,Xd}Wu Hc=0,tab[H]={},loc[H],own Yk,Jb[M],Uq;Z1 Wk[M]Vj Xn[M][M],share[M],Q7[M],V3,Jq;ll po[M],pp[M]Xa pi[M];Job Jl[M];Ed pool[W*(K+8)];Line Xx[W],after[W];Back route[M][W];Band(){RNG gen(212733)Zj Z3&x:Wk)x=gen.Y4();}Za w Y3 Zi{Zk e=Zm[a][b];Zd(e&Xl*V3-(e Jm*Kt;}Yt prepare(Yx,Va,Zc l,Zc r,Ys rev){Jq=Uw;V3=Yh*Kj;Zc m=0;Wf(own,N,-1)Yy i=l;i<r;Ya j=i+1;Y7 j<r&&!brk[j-1])++j;Job&z=Jl[m++];z.at=i;z.to=j;i=j;}Uq=m;if(rev)reverse(Jl,Jl+m);po[0]=pp[0]=pi[0]=0;Yb<m;i++H5&z=Jl[i]Xa a=z.at,b=z.to;Zc low=0,Hb=N;Wq Qw=X0;own[u]=i;low=Xh low,Kd-k+a);Hb=Yz Hb,Qo-k+a);}z.Wt=b-a;z.early=rev?r-Hb-z.Wt:low-l;z.late=rev?r-low-z.Wt:Hb-l;z.o=Uv;z.p=U0 Zs rev)Qm(z.o,z.p);z.Q9=Z5[rev?b-1:a];z.Xy=Z5[rev?a:b-1];po[i+1]=po[i]+z.o;pp[i+1]=pp[i]+z.p;pi[i+1]=pi[i]+z.Wt;Jb[i]=i;}sort(Jb,Jb+m,Xv i,Zc j){Zd Jl[i].late<Jl[j].late;});Yb<m;i++)Jl[Jb[i]].Zz=i;Zc Vv=l?Z5[l-1]:N,Y4=r<N?Z5[r]:N;Jl[m].Xy=rev?Y4:Vv;Jl[m].Q9=rev?Vv:Y4;Z3 arc=[&]Y3{Zd rev?w(b,a):w(Qz;}Yy Uj<=m;a++Qw=Jl[a].Xy,b=a==m?0:a+1,v=Jl[b].Q9;Za z=arc(Ji;Q7[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(rev?bid[u]-res[v]:res[u]-bid[v]))+alpha0*(rev?bid[u]:res[u]));}Yb<=m;i++){Job&d=Jl[i];d.pref={};d.V7={}Zs i<m)V9=d.at;k<d.to;k++Ju=X0 Yy a:(rev?K2[v]:Vz))if(own[a]>=0&&own[a]!=i)d.V7.mark(own[a]);}Za Qk[K]Xa nn=0,ind[K]Xa k=i==m?0:i+1;X6<=m;j++Qh Vn=arc(d.Xy,Jl[j].Q9)-Q7[j]+share[j?j-1:m]-share[i];Xn[i][j]=Vn/Jq;if(Vo&&j!=m&&j!=i&&j!=k Qh ns=rev?J7(Jl[j].Q9,d.Xy):J7(d.Xy,Jl[j].Q9)Zs ns>0.01)Vn+=0.12*Jq*ns;Vl j==m||j==i||j==k Wo z=Vn-disp*Jq*(.014*abs(pi[k]-pi[j])+.2*Yz 4,Xh{0,Jl[j].early-pi[k],pi[k]-Jl[j].late})));z-=.5*Uc Za((pp[j]-pp[k])*Jl[j].o-(po[j]-po[k])*Jl[j].p)*Xi,-2.*Jq,4.*Jq)Zs nn==degree&&Qk[nn-1]>=z X4 t=Yz nn,degree-1);Y7 t&&Qk[t-1]<z)Qk[t]=Qk[t-1],ind[t]=ind[t-1],--t;Qk[t]=z;ind[t]=j;nn=Yz nn+1,degree);}X6<nn;j++)d.pref.mark(ind[j]);}}Yt scan(Zl,Va,Zc l,Zc r,Ys rev,Za stop){prepare(s,Vd,l,r,rev)Xa m=Uq;Line*x=Xx,*y=after;x[0]={Y5(m),Y5(m),0,m,0,0}Xa n=1,Z4=-1,ix=0;Za Hb=1.e-12,low=-1.;Zc owner=0,id0=-1;Za ev=fee*Jq*(.4+1.2*Qi),eta=noise*Jq*1.7*Qi Vj inv=Qc*Xi/Jq;ev/=Jq;eta/=Jq;Yb<4096;i++)noise0[i]=eta*shock[Vc Vp];Yn<m&&n;k++Y8!(k&3)&&Zp>stop)Xf Zc num=0;Hc++Xa counts[256]={}Vj floor=low-margin;Kl suffix={~Y5(k+1).a&Y5(m).a,~Y5(k+1).b&Y5(m).b}Yy j=0;j<n;j++H5&t=x[j];Kl a=t.rem;Zc w=Jb[t.due.Wz()],expires=Jl[w].late,at=t.tm;if(expires<at X4 v=t.Xy;Kl heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Xa gaps=heads.Y1();Kl Kv=(heads|Jl[v].pref)&a;Zc base=heads.Wz()Zs base+1<m&&a.has(base+1))Kv.mark(base+1)Zs expires==at)Kv={},Kv.mark(w);Y7 Kv Ya i=Kv.pop();Z3&z=Jl[i]Zs z.early>at||z.late<at||(i!=w&&expires<at+z.Wt)||(z.V7&a)X4 g=gaps+Zc(i&&a.has(i-1))+Zc(a.has(i+1))-1;if(g>cap Zf ll C=0;if(i!=base){Kl b=a&Y5(i);Y7 b Qw=b.Wz()Xa e;if(u<64){U64 U7=(~b.a)&(Hj<<u)Zs U7){e=Xm(U7);b.a&=(Hj<<e);}Vm{e=64;b.a=0;}}Vm{U64 U7=(~b.b)&(Hj<<(u-64));e=64+Xm(U7);b.b&=(Hj<<(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Za d=t.Xn+Xn[v][i]-C*inv;Kl tail=a;tail.del(i)
Zs tail.a==suffix.a&&tail.b==suffix.b Qh Xb=d+Xn[i][W4 Zs Xb>Hb)Hb=Xb,Z4=k,owner=j,id0=i;}Z1 h=t.hash^Wk[i]Xa b=(h+Wk[i]*13585u)H4;Za fit=d-ev*g+noise0[Vc&4095]Zs fit<floor&&n>Yw/2&&h!=0 X4 e;if(tab[b]==Hc&&pool[loc[b]].code==h&&pool[loc[b]].Jl==i){e=loc[b]Zs d<=pool[e].raw Zf counts[cutbin[e]]--;}Vm tab[b]=Hc,loc[b]=e=num++Xa bin=84+Zc(Uc(fit-low)*bins,-84.,171.));counts[bin]++;cutbin[e]=bin;pool[e]={d,fit,h,j,(J5)i};}}Zc cap=Yw,Hd=255;Y7 Hd>0&&cap>counts[Hd])cap-=counts[Hd--]Zs num>=Yw)low+=(Hd-84)/bins;Vm low=Xh-2.5,low-.2);n Q1 Uj<num&&n<Yw;a++Ya b=cutbin[a]Zs b<Hd||(b==Hd&&--cap<0)X4 j=n++;Z3&c=pool[a]Xa i=c.Jl;Z3&z=Jl[i];Z3&t=y[j];t=x[c.src];route[k][j]={(J5)c.src,(J5)i};t.Xn=c.raw;t.rem.del(i);t.due.del(z.Zz);t.tm+=z.Wt;t.Xy=i;t.hash=c.code;}Qm(x,y);Vl Z4>=0 Ya ids[M];ids[Z4]=id0;ix=owner;V9=Z4-1;k>=0;k--H5 z=route[k][ix];ids[k]=z.Jl;ix=z.father;}Z3 p=Z5;Zc a=rev?r-pi[Z4+1]:l;Yn<=Z4;k++H5&z=Jl[ids[rev?Z4-k:k]]Yy j=z.at;j<z.to;j++)p[a++]=Z5[j];Vl!X1(p))Zd;if(V1>B)Qc=Yz 32.,Qc*1.35);Vm{Qc=Xh 1.,Qc*.91)Zs scoreF(p)>s.F()+1.e-12)s.W1 p),Ym}}}Yt apply(Zl,Va,Za stop){Y7 Zp<stop H5[l,r]=select(s,Vd)Xa a=r-l;scan(s,Vd,l,l+a,Zv(2),stop);}}};Yd polish(Zl,Hi){Z8>firstSucc(N),lastPred(N);Ys He=Hh Y7 He&&Zp<Zz){He=Zt Zb Uj<N&&Zp<Zz;a++)Zb Wt=1;Wt<=4;Wt++)Zb dir=0;dir<2;dir++)Zb d=1;d<N;d++){Ui m;X5=0;if(dir==0){Ut=a;Kc=a+Wt;Ud=Kc+d-1;}Vm{Kc=a;Ud=a+Wt-1;Ut=a-d;Vl Ut<0||Ud>=N||Kc>Ud)Xf Wr Zs Uk,1)>Wi&&Q8(Ke){Vq;He=Hh}Vl Zp>=Zz)Xf W6 Ya fs=N,lp=-1;Zb v:K2[Uy]])fs=Yz fs,Vy)Yy u:V7[Uy]])lp=Xh lp,Kp);firstSucc[i]=fs;lastPred[i]=lp;}Zb Uj+2<N&&Zp<Zz;++a Ya x=Z5[a],cMax=Yz{Hl,hi[x],firstSucc[a]-1})Yy c=a+2;c<=cMax;++c Ya y=Z5[c]Zs lo[y]>a||lastPred[c]>=a Zf Ui m{};X5=1;Ut=a;Kc=-1;Ud=c;deltaSwap(Ke Zs Uk,1)>Wi&&feasibleSwap(Ke){Vq;He=Hh Xf}}}}Ym}Yd considerRoute(Zr&Qd,Qx&Wj){Zr Qe;Qe.W1 Wj);Ys improves=Qd.Xb>B?Qe.Xb<Qd.Xb:Qe.Xb<=B&&Qe.F()>Qd.F()+Wi;if(improves&&X1(Wj)){Qd=std::move(Qe);Yv(Qd);}}Yd mergeChains(Zl,Va,Zc Xz,Zc Xd,Za Hf){Yr Chain{Z8>jobs,required;Zg<ll>Wd{0};}Ur[2];Z8>color(N,-1),Qk(N,0)Xa X2=0;V4 run=1+Zv(6)Yy k=Xz;k<Xd;Ya stop=Yz Xd,k+1+Zv(run))Zj;k<stop;++k Ju=X0;Chain&c=Ur[X2];color[v]=X2;c Qg.Ky;Qk[v]=Zc(c Qg Yj);c.Wd.Zn c.Wd.Hk+Ko);}X2^=1;Vl Ur[1]Qg.Xe)Zd;Zb d=0;d<2;++d)Zb v:Ur[d]Qg Ya need Q1 u:Vz)if(color[u]==1-d)need=Xh need,Qk[u]);Ur[d].required.Zn need);}V4 n0=Ur[0]Qg Yj,n1=Ur[1]Qg Yj,stride=2*(n1+1);Vb Xk=-1e100;Zg<Za>dp((n0+1)*stride,Xk);Zg<Z1 char>Qt(dp Yj,0);V4 Vv=Ux(Xz-1),after=Ux(Xd);Vb gainWeight=V0 s.G);Z3 arc=Xv u,W5 gainWeight*sv(Ji V6(Ji;};dp[0]=dp[1]=0;Yb<=n0;++i)X6<=n1;++j Ya We=i*stride+2*j,k=Xz+i+j;if(dp[We]==Xk&&dp[We+1]==Xk X4 prev0=i?Ur[0]Qg[i-1]:Vv,prev1=j?Ur[1]Qg[j-1]:Vv;ll Lc=L0+Yo[Xz]+Ur[0].Wd[i]+Ur[1].Wd[j]Yy d=0;d<2;++d Ya h=d?j:i,other=d?i:j;Zi Chain&c=Ur[d]Zs h==Zc(c Qg Yj)||c.required[h]>other X4 v=c Qg[h]Zs k<Vw||k>Vt Wo f0=dp[We]+arc(prev0,v),f1=dp[We+1]+arc(prev1,v)Xa dest=d?We+3:We+stride;dp[dest]=Xh f0,f1)-Hf*Za(Lc*Vx)/B;Qt[dest]=f1>f0;}}Zc i=n0,j=n1,off=i*stride+2*j;Zc d=dp[off+1]+arc(Ur[1]Qg.Hk,after)>dp[off]+arc(Ur[0]Qg.Hk,after);Z8>p=Z5;V9=Xd-1;k>=Xz;--k Ya Qn=Qt[i*stride+2*j+d];Kn=d?Ur[1]Qg[--j]:Ur[0]Qg[--i];d=Qn;}Un;}Yd Hg(Zl,Va,Zc Yw,Zc maxRun,Za Hf,Hi){Yr Unit{Zc begin,end,earliest,latest;ll Wd,Zy;};Zg<Unit>Uq;Z8>owner(N)Uh Ya b=Yz N,a+1+Zv(maxRun));Unit u{a,b,0,N,Uv,U0}Yy h=a;h<b;++h Ju=Z5[h];owner[v]=Uq Yj;u.earliest=Xh u.earliest,Vw-(h-a));u.latest=Yz u.latest,Vt-(h-a));}Uq.Zn u);a=b;}V4 n
=Uq Yj;Yw=Yz Yw,n);V4 masks=1<<(Yw-1),Jp=2*Yw,Wy=masks*Jp;Vb Xk=-1e100;Z8>needed(n*Yw,0)Yy Xx=0;Xx<n;++Xx)Zb t=0;t<Yw&&Xx+t<n;++t){Zi Unit&u=Uq[Xx+t]Yy h=u.begin;h<u.end;++h)Zb p:V7[Z5[h]]Ya idx=owner[p]Zs idx>=Xx&&idx!=Xx+t)needed[Xx*Yw+t]|=1<<(idx-Xx);}}Vb V3=V0 s.G);Zg<Za>link(n*(4*Yw+1))Yy Uj<n;++a)Zb b=Xh 0,a-2*Yw);b<Yz n,a+2*Yw+1);++b Ya x=Z5[Uq[a].end-1],y=Z5[Uq[b].begin];link[a*(4*Yw+1)+2*Yw+b-a]=V3*sv(x,y)V6(x,y);}Zg<Za>dp(Wy,Xk),Y4(Wy);Zg<Z1 J5>back((n+1)*Wy);Z8>Y1(masks),advance(1<<Yw)Yy m=1;m<masks;++m)Y1[m]=Y1[m>>1]+(m&1)Yy m=1;m<(1<<Yw);++m)advance[m]=(m&1)?1+advance[m>>1]:0;dp[Yw-1]Q1 Jc=0;Jc<n;++Jc Y8(Jc&7)H3&&Jx;fill(Y4.Yl,Y4.Qp,Xk)Yy m=0;m<masks;++m Ya Xx=Jc-Y1[m]Zs Xx<0||Xx>=n X4 Jd=m<<1;if(n-Xx<Yw&&(Jd>>(n-Xx))X4 Wv=Uq[Xx].begin;ll Lc=L0+Yo[Wv]Yy U7=Jd;U7;U7&=U7-1){Zi Z3&u=Uq[Xx+Xr(U7)];Wv+=u.end-u.begin;Lc+=u.Wd Wu Jr=((1<<Yz Yw,n-Xx))-1)&~Jd Zj;Jr;Jr&=Jr-1 Ya t=Xr(Jr),b=Xx+t Zs(needed[Xx*Yw+t]&~Jd)||Wv<Uq[b].earliest||Wv>Uq[b].latest X4 combined=Jd|(1<<t),Ja=advance[combined],dest=(combined>>(Ja+1))*Jp+Yw+t-Ja;Za Z4=Xk;Zc Q7 Q1 z=0;z<Jp;++z Qh Qs=dp[m*Jp+z]Zs Qs==Xk X4 a=Xx+z-Yw;if(a>=0)Qs+=link[a*(4*Yw+1)+2*Yw+b-a]Zs Qs>Z4){Z4=Qs;Q7=m*Jp+z;}Vl Z4==Xk Zf Z4-=Hf*Za(Lc*Uq[b].Zy)/B;if(Z4>Y4[dest]){Y4[dest]=Z4;back[(Jc+1)*Wy+dest]=Q7;}}}dp.Qm(Y4)Wu z=max_element(dp.Yl,dp.Yl+Jp)-dp.Yl Zs dp[z]==Xk)Zd;Z8>p(N)Xa end=N;Zb Jc=n;Jc>0;--Jc Ya Xx=Jc-Y1[z/Jp],idx=Xx+z%Jp-Yw;Zi Z3&u=Uq[idx];end-=u.end-u.begin;copy(Z5.Yl+u.begin,Z5.Yl+u.end,p.Yl+end);z=back[Jc*Wy+z];}Un;}Yd exactBudget(Zl Y8 N>18||H6<=B)Zd;V4 W0=1<<N;Zg<ll>Lc(W0,L0),Z4(W0,B+1);Zg<Z1 char>Qt(W0);Z8>need(N,0);Us)Zb p:Vz)Jj|=1<<p;Z4[0]Q1 Vr=0;Vr<W0;++Vr Y8 Vr)Lc[Vr]=Lc[Vr&(Vr-1)]+O[Xr(Vr)]Zs Z4[Vr]>B X4 Wv=Qu(Vr)Yy Xz=(W0-1)^Vr;Xz;Xz&=Xz-1 Ju=Xr(Xz)Zs(Jj&~Vr)||Wv<Vw||Wv>Vt Zf ll Xb=Z4[Vr]+Lc[Vr]*Ws Xa dest=Vr|(1<<v)Zs Xb<Z4[dest]){Z4[dest]=Xb;Qt[dest]=v;}}Vl Z4.Hk<=B){Z8>p(N)Xa Vr=W0-1;V9=Hl;k>=0;--k){Kn=Qt[Vr];Vr^=1<<Kn;}s.W1 p);Ym}}Yd exactBitmaskDP(Zl,Hi Y8 N<2||N>15||Jx;V4 W0=1<<N;Zg<ll>Lc(W0,L0)Yy m=1;m<W0;++m)Lc[m]=Lc[m&(m-1)]+O[Xr(m)];Z8>need(N,0);Us)Zb u:Vz)Jj|=1<<u;Z3 Jk>{Vb NEG=-1e100;Zg<Za>dp(Zq)W0*N,NEG);Zg<uint8_t>par(Zq)W0*N,255)Vj cw=Zy*Xi;Us)if(!Jj&&Vw==0)dp[Zq)(1<<v)*N+v]=-cw*(Za)(L0*Ws)Yy m=1;m<W0;++m Y8(m&1023)H3&&Jx{}Xa Wv=Qu(m)Zs Wv>=N Zf ll c=Lc[m];Vb*Ql=&dp[Zq)m*N]Yy U7=((W0-1)^m);U7;U7&=U7-1 Ju=Xr(U7)Zs(Jj&~m)||Wv<Vw||Wv>Vt Wo costTerm=cw*(Za)(c*Ws),J2=NEG;Zc bestU=-1;Zb ub=m;ub;ub&=ub-1 Qw=Xr(ub)Vj Qs=Ql[u]Zs Qs<=-1e90 Wo nv=Qs+V3*sv(Ji V6(Ji-costTerm;if(nv>J2){J2=nv;bestU=u;}Vl bestU>=0){Zx idx=Zq)(m|(1<<v))*N+v;if(J2>dp[idx]){dp[idx]=J2;par[idx]=(uint8_t)bestU;}}}}Zc bestLast=-1;Za bestVal=NEG;Us Qh Qs=dp[Zq)(W0-1)*N+v]Zs Qs>bestVal){bestVal=Qs;bestLast=v;}Vl bestLast<0)Zd{};Z8>p(N)Xa m=W0-1,W8=bestLast;V9=Hl;k>=0;--k){Kn=W8;Zc Qn=par[Zq)m*N+W8];m^=(1<<W8);W8=Qn;}Zd p;}Vj Zy=V2;Zb iter=0;iter<5&&Zp<Zz;++iter Qh V3=V0(Uf?s.G:Kk.G));Z3 p=Q3=V1;Lb,0.5*(V2+Zy));}}J9 smallSearch(Zl,Hi){Z8>Wj(N),need(N);Us)Zb u:Vz)Jj|=1<<u;Z1 visits=0;Ys stopped=Zt Z3 dfs=[&](Z3&&self,Zc k,Zc Vr,ll Lc,ll Xb,Za g,Za e)->Yt{if((++visits&4095)H3&&Zp>=Zz)stopped=Hh if(stopped||Xb>B)Zd;if(k==N Qh f=logq(g)-Za(Xb)/B-0.002*e;if(f>U8){s.W1 Wj);Ym}Zd;}Us)if(!(Vr&(1<<v))&&Vt<k)Zd;Us Y8(Vr&(1<<v))||(Jj&~Vr)||Vw>k X4 Xy=k?Wj[k-1]:-1;Wj[k]=v;self(self,k+1,Vr|(1<<v),Lc+Ko,Xb+Vx*Lc+POUT[v]*Ko,g+sv(Xy,v),e+rv(Xy,v));}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;}Yd exactWindowDP(Zl,Hi Y8 N<=
15||Jx;Zg<Z8>>C(N+1);Zg<ll>forcedO(N+1,L0)Xa maxC=0;Yn<=Hp){Us Y8 Vt<k)forcedO[k]+=Ko;Y0 Vw<k&&Vt>=k)C[k].Ky;}maxC=Xh maxC,Wp C[k]Yj)Zs maxC>20)Zd;}Zg<Z8>>bitOf(N+1,Z8>(N,-1));Yn<=Hp)Zb Ht<Wp C[k]Yj;++b)Hr[C[k][b]]=b;Z3 Jk>{Yr St{Zk Vr;X7 Xy;Za Qs;Zc Qt;};Zg<Zg<pair<X7,X7>>>Ha(N+1);Zg<Zg<St>>lay(2);lay[0].Zn{0u,-1,0.0,-1});Ua HSIZE=1<<20,MAX_ST=24000;Zg<Zw>hkey(HSIZE,Hj);Z8>hval(HSIZE,-1),touched;touched.reserve(16384);Yn<Hp Y8(k&7)H3&&Jx{}Xa mustBitMask=0,Js=-1;Z8>elig;Us)if(Vw<=k&&Vt>=k){elig.Ky Zs Vt==k Y8 Hr[v]>=0)mustBitMask|=1<<Hr[v];Vm Js=v;}}Zc szK=Wp C[k]Yj,nextBit[22]Yy Ht<szK;++b)nextBit[b]=bitOf[W4[C[k][b]];Yr EI{Zc v,ob,nb;Zk preq;};Zg<EI>einf;Zb v:elig){Ys blk=Zt Zk preq Q1 u:Vz Y8 Qo<k X4 bu=Hr[u]Zs bu>=0)preq|=1u<<bu;Vm{blk=Hh Xf}Vl!blk)einf.Zn{v,Hr[v],bitOf[W4[v],preq});}Z3&curL=lay[k&1];Z3&Jt=lay[!(k&1)];Jt.clear()Yy Wv:touched){hkey[Wv]=Hj;hval[Wv]=-1;}touched.clear()Yy si=0;si<Wp curL Yj;++si){Zi St&st=curL[si];Zk missM=Kx mustBitMask&~st.Vr;Zc nMiss=Qu(missM)+(Js>=0?1:0)Zs nMiss>1 Zf ll Lc=forcedO[k];Zk mm=st.Vr,proj=0;Y7 mm Ya b=Xr(mm);mm&=mm-1;Lc+=O[C[k][b]]Xa nb=nextBit[b]Zs nb>=0)proj|=1u<<nb;}for(Zi Z3&ei:einf Ju=ei.v;if(ei.ob>=0&&((st.Vr>>ei.ob)&1u)Zf if(nMiss==1 Y8 Js>=0 Y8 v!=Js Zf}Y0 ei.ob<0||!((missM>>ei.ob)&1u)Zf Vl(ei.preq&~st.Vr)!=0 Zf Zk nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Vj lk=st.Xy>=0?(V3*sv(st.Xy,v)V6(st.Xy,v)):0.0;Za nv=st.Qs+lk-Zy*Za(Lc*Ws)*Xi;Zw Wk=((Zw)nm<<10)|(Zw)(v+1)Xa h=Jf Wk*0x9e3779b97f4a7c15ULL)>>(64-20));Y7 hkey[h]!=Hj&&hkey[h]!=Wk)h=(h+1)&(HSIZE-1)Zs hkey[h]==Hj){hkey[h]=Wk;hval[h]=Wp Jt Yj;touched.Zn h);Jt.Zn{nm,(X7)v,nv,si});}Vm{Zc ix=hval[h]Zs nv>Jt[ix].Qs){Jt[ix].Qs=nv;Jt[ix].Qt=si;}}}Vl Jt.Xe)Zd{}Zs Jt Yj>MAX_ST){J4(Jt.Yl,Jt.Yl+MAX_ST,Jt.Qp,[](Zi St&a,Zi St&b){Zd a.Qs>b.Qs;});Jt.U6(MAX_ST);}Ha[W4.reserve(Jt Yj)Zj Z3&v:Jt)Ha[W4.emplace_back(v.Xy,v.Qt);}Z3&fin=lay[N&1]Zs fin.Xe)Zd{}Xa bi Q1 i=1;i<Wp fin Yj;++i)if(fin[i].Qs>fin[bi].Qs)bi=i;Z8>ord(N)Xa ci=bi;V9=N;k>=1;--k){ord[k-1]=Ha[k][ci].Wz;ci=Ha[k][ci].Xt;}Zd ord;}Vj Zy=V2;Zb it=0;it<5&&Zp<Zz;++it Qh V3=V0(Uf?s.G:Kk.G));Z3 p=Q3=V1 Vj prevBest=U8;Lb,0.5*(V2+Zy));Y0 it>=1&&fabs(U8-prevBest)<Wi)Xf}}Zc main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Vb TL=atof(envs("ROUTE_TL","4.75"));RNG Vd(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);readAll();N=Wp Xs;L0=Xs;B=Xs;Qv.U6(N);O.U6(N);PIN.U6(N);POUT.U6(N);Qsum=0;Ug){Qv[i]=readReal();O[i]=Xs;PIN[i]=Xs;POUT[i]=Xs;Qsum+=Qv[i];anchorCost+=PIN[i]*L0+O[i]*POUT[i];}SR.assign(Zq)N*N,0)Kg<Zq)N*N;i++)SR[i]=Yz readMilli(),100000u)Kg<Zq)N*N;i++)SR[i]|=Yz readMilli(),1000u)<<17;Zc M=Wp Xs;K2.W3,{});V7.W3,{})Yy e=0;e<M;e++Qw=Wp Xs-1,v=Wp Xs-1;K2[u].Ky;Vz.Zn u);}lo.U6(N);hi.U6(N);Ug){lo[i]=Wp Xs-1;hi[i]=Wp Xs-1;}U=Qsum+100.0*(Hl);Xi=V2/(Za)B;propagateWindows();Ug)data0[i]={Zc(O[i]),Zc(PIN[i]),X7(lo[i]),X7(hi[i])}Vj maxRowS Q1 Uj<N;a++Qh m Q1 Ht<N;b++)m=Xh m,sv(Qz);maxRowS+=m;}QG_EST=Xh V2,Qsum+0.7*maxRowS);toll=.15;slotPrices();K7(V2/QG_EST);U2;Zg<pair<string,Z8>>>Q5;Z8>edf=Kw[](Zc,W5 Vu(v);})Zs edf.Xe||!X1(edf)){V5 none(N,0);edf.clear();edfFrom(none,0,&edf);}Q5.Zn{"edf",edf})Zs N>1)Q5.Zn{"sidney",Q4(sidneyOrder(Yz TL*0.14,Zp+0.55)))})Zs N>1)Q5.Zn{"nn",Kw[](Zc Xy,W5 Xy<0?1e-9*Vu(v):wEdge(Xy,v);})})Vj Qr=0;if(N>1&&N<=600)Q5.Zn{"cc",Q4(cycleCoverPath(Qr))})Zs N>10)jointSeeds(Q5,Vd,TL*0.13);Zr W8;Ys have=Zt Za bestSeedF=-Z9;ll Wg=numeric_limits
<ll>::Xh)Zj Z3&[name,p]:Q5 Y8!X1(p)Zf ll c=V1 Vj f=scoreF(p);Ys better=!have||(c<=B&&(Wg>B||f>bestSeedF))||(c>B&&Wg>B&&c<Wg)Zs better){W8.W1 p);have=Hh bestSeedF=f;Wg=c;}Vl!have Y8!X1(edf))Zd 1;W8.W1 edf);}Yv(W8);Ys exact=N<=10&&smallSearch(W8,TL*0.8)Zs N>=2&&!exact){exactBudget(W8)Zs N<=15)exactBitmaskDP(W8,Yz TL*0.30,Zp+0.6));Vm exactWindowDP(W8,Yz TL*0.25,Zp+0.45))Zs W8.Xb>B){Hg(W8,Vd,7,1,1e10,TL*0.2)Yy pass=0;pass<8&&W8.Xb>B&&Zp<TL*0.18;++pass)mergeChains(W8,Vd,0,N,1e6)Yy restart=0;W8.Xb>B&&Zp<TL*0.96;++restart){Zr attempt=W8;if(restart%3==1){Zi Z3&p=Q5[Zv(Q5 Yj)].Xt;if(X1(p))attempt.W1 p);}budgetPhase(attempt,Vd,Yz TL*0.96,Zp+TL*0.065))Zs attempt.Xb<W8.Xb)W8=std::move(attempt)Zs W8.Xb>B)Hg(W8,Vd,7,1+Zv(5),1e10,TL*0.96);}}Yv(W8);{Zc mobility=0;W6)mobility+=hi[i]-lo[i]Vj cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;anneal(W8,Vd,TL*(N<50?.962:cutoff),.7);W8=Uf?W8:Kk;if(N>=50&&!Uf Qh tm=Zp Zs Hn)net.solve(W8,Yz TL*.945,tm+TL*0.05));buildNetEdges()Vj preBF=U8;Ze Band w;w.apply(W8,Vd,TL*.98)Zs Hn&&U8>preBF+Wi&&Zp<TL*.990){W8=Kk;net.solve(W8,Yz TL*.992,Zp+TL*0.015),Xh 0,Hn-960));}}}Zr s=Uf?W8:Kk;polish(s,TL*0.994)Zs!Uf&&Zp<TL){s=Kk;polish(s,TL);}}Qx&out=Uf?W8.p:Kk.p;string buf Qj){buf+=to_string(out[mirrored?Hl-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;}
