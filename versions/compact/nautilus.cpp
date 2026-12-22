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
#define Zp ;if(
#define Zq false;
#define Zr shortlist
#define Zs rng.range
#define Zt uint64_t
#define Zu elapsed()
#define Zv unsigned
#define Zw pressure
#define Zx (size_t
#define Zy size_t
#define Zz best
#define Z0 deadline
#define Z1 price
#define Z2 s.p
#define Z3 range
#define Z4 [505]
#define Z5 auto
#define Z6 Ze inline
#define Z7 Zg<Zc
#define Z8 numeric_limits<Za>::infinity()
#define Z9 Zb v=0;v<N;
#define Ya Zb i=0;i
#define Yb ){Zc
#define Yc Zd Zq
#define Yd Ze void
#define Ye Zb u=0;u<N;u++)
#define Yf Zb u=0;u<N;u++
#define Yg Zk,Zh Move&m
#define Yh s.pos
#define Yi s.invQG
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
#define Yx offerBest
#define Yy width
#define Yz min(
#define Y0 precedenceBlock(s
#define Y1 (Zc a,Zc b)
#define Y2 recent
#define Y3 while(
#define Y4 else
#define Y5 prefix
#define Y6 ){if(
#define Y7 sizeof(Zc)
#define Y8 Zb j=0;j
#define Y9 Zb a=0;a
#define Xa cost
#define Xb ;Zc
#define Xc weight
#define Xd distance
#define Xe IN[IP]>='0'&&IN[IP]<='9')
#define Xf right
#define Xg Yb a=m.a,b=m.b,c
#define Xh break;
#define Xi value
#define Xj max(
#define Xk impossible
#define Xl 524287)
#define Xm m.type
#define Xn __builtin_ctzll
#define Xo diff
#define Xp fraction
#define Xq mainPass
#define Xr empty()
#define Xs readInt()
#define Xt )Zf Zc
#define Xu second
#define Xv INV_B
#define Xw start
#define Xx front
#define Xy Z2[k]
#define Xz last
#define X0 left
#define X1 side
#define X2 validOrder
#define X3 int16_t
#define X4 preferred
#define X5 forbidden
#define X6 RNG&rng
#define X7 iters
#define X8 rng.Yr()
#define X9 rng
#define Va total
#define Vb 131071)
#define Vc }if(
#define Vd [&](Zc
#define Ve scale
#define Vf Ze Za
#define Vg Ze Zc
#define Vh Zh Za
#define Vi Y4 if(
#define Vj Zb v:succ
#define Vk delta
#define Vl netEdgeTotal
#define Vm ;Za
#define Vn ;Zb
#define Vo &65535
#define Vp applyMove(s,m)
#define Vq Zb u:pred[v]
#define Vr mask
#define Vs Zb k
#define Vt >>17)
#define Vu hi[v]
#define Vv smithRatio
#define Vw before
#define Vx Ya<N;i++
#define Vy Yh[v]
#define Vz m.c
#define V0 m.a
#define V1 Zg<char>
#define V2 coalFwd
#define V3 constexpr Zc
#define V4 clamp(
#define V5 lo[v]
#define V6 x=Z2[a],y=Z2
#define V7 Z9 v++)if
#define V8 Move
#define V9 Zh Zc
#define Ua PIN[v]
#define Ub deltaF(s,m
#define Uc (IN[IP++]-'0')
#define Ud frac
#define Ue s.at
#define Uf Z2[i
#define Ug dGi;s.Ei+=m.dEi;s.syncGE(
#define Uh 1.0
#define Ui coalBwd
#define Uj units
#define Uk chain
#define Ul Za Z1,Za Zw
#define Um Yn[b]-Yn[a]
#define Un .001+38*Yz.01,Yi)
#define Uo __builtin_ctz
#define Up prepareIncoming()
#define Uq -0.002*rv
#define Ur Yw[b]-Yw[a]
#define Us fullCost(p)
#define Ut invT
#define Uu accepted
#define Uv )Zf Za
#define Uw makeCandidates()
#define Ux r.Z3
#define Uy IN[IP]==
#define Uz BEST.p.Xr
#define U0 Ya<N;++i
#define U1 resize
#define U2 BEST_F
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
#define Wk i][j]
#define Wl Vs=a;k<b;k++
#define Wm pred
#define Wn ;}Zc
#define Wo deltaBlock(s,m)
#define Wp len
#define Wq depth
#define Wr BADN
#define Ws cells
#define Wt first
#define Wu init(
#define Wv >>32)
#define Ww Z9++v
#define Wx assign(N
#define Wy Zn::Xd
#define Wz k+1]
#define W0 s,m)
#define W1 Zc v){Zd
#define W2 Xa+=m.dC;s.Gi+=m.Ug)
#define W3 rebuild
#define W4 prevDepth
#define W5 costPrice
#define W6 incumbent
#define W7 candidate
#define W8 1ULL<<
#define W9 .jobs
#define Qa X9.uni()
#define Qb ;Yj<N;k++
#define Qc rank
#define Qd swap
#define Qe ){Za
#define Qf hi[u]
#define Qg u,v)
#define Qh considerRoute
#define Qi end()
#define Qj Y2.Yu
#define Qk a,b)
#define Ql Uh/Xj Uh,Qsum
#define Qm memcpy
#define Qn pos
#define Qo row
#define Qp coverBound
#define Qq win
#define Qr parent
#define Qs Zh Z7>
#define Qt m.b
#define Qu ;memmove(p
#define Qw v=Y2.Yr[u]
#define Qx cutoff=Xj 0.,ans.We-noise)-center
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
#define Je O[v]
#define Jf cur
#define Jg >>19)
#define Jh alternatives(s);Uw;initQ(Zr);Up
#define Ji pass
#define Jj gap
#define Jk edgeScale
#define Jl coin
#define Jm span
#define Jn available
#define Jo mustFresh
#define Jp nxtL
#define Jq Vz+1
#define Jr Z2.data()
#define Js Vd i,Zc j
#define Jt s,X9,m
#define Ju refreshValues(s);refreshBad(s)
#define Jv v=0;Y3 Xe v=v*10
#define Jw x=Z2[p1],y=Z2[p2
#define Jx PREFN
#define Jy nth_element
#define Jz short
#define J0 netEdgeFreq
#define J1 netStrength
#define J2 job
#define J3 Ze Z7
#define J4 Ze Yt
#define J5 Zh Yg
#define J6 Z4 Z4
#define J7 Zh{Zd
#define J8 lo[u]
#define J9 r.Yr()
#define Ka Zj Zy i=0;i
#define Kb ;Zh Zi M=0x1FFFFu;Jb=Jc n1&M)
#define Kc 56&15)<activeP&&na)u=active[(
#define Kd .001
#define Ke val
#define Kf Mask
#define Kg m.dC
#define Kh Yh[u]
#define Ki y==x||y==x+1)Yc
#define Kj Y1{Zd(a<0||b<0)
#define Kk changed
#define Kl .000002
#define Km ranking
#define Kn choices
#define Ko scheduleBy(
#define Kp (Zi)
#define Kq Zm v)
#define Kr Zk,Zn&w
#define Ks ;Y9<N;a++
#define Kt mirrored
#define Ku flow
#define Kv remCount
#define Kw lambda
#define Kx precedenceSwap
#define Ky edgePrices
#define Kz BEST
#define K0 credit
#define K1 gain
#define K2 trace
#define K3 high
#define K4 unit
#define K5 generation
#define K6 minbin
#define K7 improved
#define K8 costWeight
#define K9 frontierSearch
#define Ha true;
#define Hb ~0ULL
#define Hc back()
#define Hd template<class
#define He net.n
#define Hf Xq&&Zr
#define Hg Qq.Va
#define Hh p[k]
#define Hi N;++k
#define Hj crossed[u]
#define Hk bitOf[k]
#define Hl pair<Zc,Zc
#define Hm b=0;b
#define Hn temp+(b-a)
#define Ho Yb p1=V0,p2=Vz
#define Hp V8 m Zp!propose(Jt)Uv d=Ub
#define Hq Za)Gi*0.001;E=(Za)Ei*0.001
#define Hr ;Jd=Jc n1 Vt+(n2 Vt+(n3 Vt
#define Hs Jd+=Jc t Vt+(z Vt)-Jc l Vt
#define Ht Wf>=0?Wf:coins[X8&4095]/Ut
#define Hu >>16
#define Hv )if(
#define Hw N-1
#define Hx ){Z5
#define Hy (branch?Xu:Zz)
#define Hz seen
#define H0 Yb v
#define H1 s.Xa
#define H2 ]Zp v<0)Yc
#define H3 Yv,RNG&r,V8&m
#define H4 ;Zi e=Zl[x][y]
#define H5 J5 Xg=Vz,lenA=b-a,lenB=c
Yq RNG{Zt s;explicit RNG(Zt x):s(x?x:88172645463325252ULL){}Zt Yr(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Za uni(){Zd(Yr()>>11)*(Uh/9007199254740992.0)Wn Z3(Zc n){Zd Wj(((Yr()Wv*(Zt)Kp n)Wv;}};Ze Zh char*envs(Zh char*k,Zh char*d){Zh char*v=getenv(k);Zd v?v:d;}Ze V1 IN;Ze Zy IP=0;Yd readAll(){IN.U1(1<<22);Zy Wp=0 Zj;;Y6 Wp==IN Yk)IN.U1(IN Yk*2);Zy r=fread(IN.data()+Wp,1,IN Yk-Wp,stdin)Zp r==0)Xh Wp+=r;}IN.U1(Wp);IN.Zm 0);}Yd skipWs(){Y3 IN[IP]&&(Uy' '||Uy'\n'||Uy'\r'||Uy'\t'||Uy'\v'||Uy'\f'))IP++;}Ze ll Xs{skipWs();ll Jv+Uc;Zd v;}Ze Zi readMilli(){skipWs();Zi Jv+Kp Uc;v*=1000;if(Uy'.'){IP++;Zi Ve=100;Y3 Xe{v+=Ve*Kp Uc;Ve/=10;}}Zd v;}Vf readReal(){skipWs()Vm Jv+Uc Zp Uy'.'){IP++Vm f=0.1;Y3 Xe{v+=Uc*f;f*=0.1;}}Zd v;}Vg N;Ze ll L0,B;Ze Zg<Za>Qv;Ze Zg<ll>O,PIN,POUT;Ze Zg<Zi>SR;Ze Zg<Z7>>succ,Wm;J3>lo,hi;Vf Qsum,U;Z6 Zi sr Kj?0u:SR[Zx)a*N+b];}Z6 Za sv Kj?0.0:(Za)(SR[Zx)a*N+b]&0x1FFFFu)*0.001;}Z6 Za rv Kj?0.0:(Za)(SR[Zx)a*N+b]Vt*0.001;}Z6 Za logq(Za G){Zd U==0?0.0:log(Xj Qsum+G,Wc));}Vf Xv=Uh;Z6 Za dlogqFast(Za G,Za invQG,Za dG Y6 U==0)Zd 0.0;if(invQG>Uh||Qsum+G+dG<Uh)Zd logq(G+dG)-logq(G)Vm x=dG*invQG;if(x>=0.05||x<=-0.05)Zd logq(G+dG)-logq(G);Zd x*(Uh-x*(0.5-x*(Uh/3.0-x*0.25)));}Z6 Za fastAccept(Za z Qe zc=z>-20.0?z:-20.0;zc=zc<0.0?zc:0.0;int32_t Qy=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Qm(&r,&Qy,sizeof r)Vm v=z>-20.0?(Za)r:0.0;Zd z>=0.0?Uh:v;}J4 Kt;Ze ll anchorCost;Ze ll fullCost(Qs&p){ll ctx=0,c=anchorCost;Zb a:p){c+=PIN[a]*ctx;ctx+=O[a];}Zd c;}Yd fullGEi(Qs&p,ll&Gi,ll&Ei){Gi=Ei=0;Yj+1<N;k++){Zi v=SR[Zx)Hh*N+p[Wz];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Yd fullGE(Qs&p,Za&G,Za&E){ll Gi,Ei;fullGEi(p,Gi,Ei);G=(Hq;}Vf scoreF(Qs&p Qe G,E;fullGE(p,G,E);Zd logq(G)-(Za)Us/(Za)B-0.002*E;}J4 X2(Qs&p Y6(Zc)p Yk!=N)Yc Z7>Qn(N,-1)Qb Y6 Hh<0||Hh>=N||Qn[Hh]!=-1)Yc Qn[Hh]=k;}Ye{if(Qn[u]<J8||Qn[u]>Qf)Yc Vj[u]Hv Qn[u]>=Qn[v])Yc}Yp}Yq Data{Zc o,p;X3 e,l;};Ze Data data0 Z4;J3>topo;Vg ANC_W=0;Ze Zg<Zt>ANC_BS,DESC_BS;Wi isAnc Y1{Zd(ANC_BS[Zx)a*ANC_W+(b>>6)]>>(b&63))&1ULL;}Wi hasInter Y1{Zh Zt*da=&DESC_BS[Zx)a*ANC_W],*ab=&ANC_BS[Zx)b*ANC_W]Vn w=0;w<ANC_W;++w)if(da[w]&ab[w])Yp Yc}Wi canBeAdj Y1{Zd a!=b&&!isAnc(Qk&&Xj lo[a]+1,lo[b])<=Yz hi[a]+1,hi[b])&&!hasInter(Qk;}Yd propagateWindows(){Z7>indeg(N,0);Ye Vj[u])indeg[v]++;topo.clear();Z7>st;Ye if(!indeg[u])st.Zm u);Y3!st.Xr Ja=st.Hc;st.pop_back();topo.Zm u);Vj[u]Hv--indeg[v]==0)st.Kq Wn W=(N+63)/64;ANC_W=W;Zg<Zt>desc(Zx)N*W,0),anc(Zx)N*W,0)Vn i=Hw;i>=0;i--Ja=topo[i];Vj[u]){desc[Zx)u*W+v/64]|=W8(v%64)Vn w=0;w<W;w++)desc[Zx)u*W+w]|=desc[Zx)v*W+w];}}Vx H0=topo[i]Vn u:Wm[v]){anc[Zx)v*W+u/64]|=W8(u%64)Vn w=0;w<W;w++)anc[Zx)v*W+w]|=anc[Zx)u*W+w];}}ANC_BS=anc;DESC_BS=desc;Z5 members=[&](Zh Zg<Zt>&bs,Zc u){Z7>out;Zb w=0;w<W;w++){Zt x=bs[Zx)u*W+w];Y3 x Yb b=Xn(x);out.Zm w*64+b);x&=x-1;}}Zd out;}Vn round=0;round<4;round++){Yt Kk=Zq Zb i=Hw;i>=0;i--Ja=topo[i];Z7>d=members(desc,u)Zp d.Xr)Zf Z7>hs;Zb v:d)hs.Zm Vu);sort(hs.Yl,hs.Qi)Xb Zz=Qf Zj Zy k=0;k<hs Yk;k++)Zz=Yz Zz,hs[k]-Wj(k+1))Zp Zz<Qf){Qf=Zz;Kk=Ha}}Vx H0=topo[i];Z7>a=members(anc,v)Zp a.Xr)Zf Z7>ls;Zb u:a)ls.Zm J8);sort(ls.rbegin(),ls.rend())Xb Zz=V5 Zj Zy k=0;k<ls Yk;k++)Zz=Xj Zz,ls[k]+Wj(k+1))Zp Zz>V5){V5=Zz;Kk=Ha}Vc!Kk)Xh}}J4 edfFrom(Zh V1&placed,Zc Xw,Z7>*out=nullptr){Z7>indeg(N,0);Ye if(!placed[u])Vj[u])indeg[v]++;Zg<Z7>>bucket(N+1);priority_queue<Hl>,Zg<Hl>>,greater<Hl>>>ready;Z5 release=Vd v,Zc k Y6 V5<=k)ready.push({Vu,v});Y4 bucket[V5].Kq;};Ye if(!placed[u]&&indeg[u]
==0)release(u,Xw)Vn k=Xw;k<N;k++){Zb v:bucket[k])ready.push({Vu,v});bucket[k].clear()Zp ready.Xr)Yc Z5[h,v]=ready.top();ready.pop()Zp h<k)Yc if(out)out->Kq Vn w:succ[v]Hv--indeg[w]==0)release(w,k+1);}Yp}Hd Priority,class OnPick>J3>listSchedule(Priority priority,OnPick onPick){Z7>incoming(N),due(N),Wd;V1 placed(N);Ww){incoming[v]=Wm[v]Yk;++due[Vu];}Yj<Hi Yb Yu=0,cut=k Zj;cut<N;++cut){Yu+=due[cut]Zp Yu>=cut-k+1)Xh}Zc Zz=-1,Xz=k?Wd.Hc:-1;Za Xi=-Z8;Ww Y6 placed[v]||incoming[v]||V5>k||Vu>cut||Vu<k Uv x=priority(Xz,v)Zp x>Xi){Zz=v;Xi=x;}Vc Zz<0)Zd{};Wd.Zm Zz);placed[Zz]=1;--due[hi[Zz]];Vj[Zz])--incoming[v];onPick(Zz);}Zd Wd;}J3>Ko Zh function<Za(Zc,Zc)>&priority){Zd listSchedule(priority,[]Wj{});}J3>Qz(Qs&desired){Z7>Qc(N)Qb)Qc[desired[k]]=k;Zd Ko Vd,W1-(Za)Qc[v];});}Vf QG_EST=Uh;Z6 Za wEdge Y1{Zd sv(Qk-0.002*QG_EST*rv(Qk;}Vf Vv(W1 Je==0?1e18:(Za)Ua/(Za)Je;}Yq Dinic{Yq E{Zc to;Za cap;Zc rev;};Zg<Zg<E>>g;Z7>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Ys add(Zc a,Zc b,Za c){g[a].Zm{b,c,Wj g[b]Yk});g[b].Zm{a,0,Wj g[a]Yk-1});}Yt bfs(Zc s,Zc t){fill(lvl.Yl,lvl.Qi,-1);lvl[s]=0;Z7>q{s}Ka<q Yk;i++)for(Z5&e:g[q[i]]Hv e.cap>Wc&&lvl[e.to]<0){lvl[e.to]=lvl[q[i]]+1;q.Zm e.to);}Zd lvl[t]>=0;}Za dfs(Zc v,Zc t,Za f Y6 v==t)Zd f;Zb&i=it[v];i<Wj g[v]Yk;i++){E&e=g[v][i]Zp e.cap>Wc&&lvl[e.to]==lvl[v]+1 Qe d=dfs(e.to,t,Yz f,e.cap))Zp d>Wc){e.cap-=d;g[e.to][e.rev].cap+=d;Zd d;}}}Zd 0;}Za Ku(Zc s,Zc t Qe f=0;Y3 bfs(s,t)){fill(it.Yl,it.Qi,0);Y3 Za d=dfs(s,t,1e300))f+=d;}Zd f;}V1 sourceSide(Zc s){V1 Hz(g Yk,0);Z7>q{s};Hz[s]=1 Ka<q Yk;i++)for(Z5&e:g[q[i]]Hv e.cap>Wc&&!Hz[e.to]){Hz[e.to]=1;q.Zm e.to);}Zd Hz;}};J3>smithWithin(Zh V1&inSet){Z7>X0(N,0);V7(inSet[v])Vq)if(inSet[u])X0[v]++;priority_queue<pair<Za,Zc>>pq;V7(inSet[v]&&!X0[v])pq.push({Vv(v),-v});Z7>out;Y3!pq.Xr H0=-pq.top().Xu;pq.pop();out.Kq Vn w:succ[v]Hv inSet[w]&&--X0[w]==0)pq.push({Vv(w),-w});}Zd out;}J3>sidneyOrder(Za Z0){V1 rem(N,1)Xb Kv=N;Z7>out;Y3 Kv>0&&Zu<Z0){Z7>avail;V7(rem[v]){Yt ok=Ha Vq)if(rem[u]){ok=Zq Xh}if(ok)avail.Kq Wn zero=-1;Zb v:avail)if(Je==0){zero=v;Xh}if(zero>=0){out.Zm zero);rem[zero]=0;Kv--;Zf}Zc bestV=avail[0]Vn v:avail)if(Vv(v)>Vv(bestV))bestV=v;V1 A(N,0);A[bestV]=1;Za Kw=Vv(bestV),Ve=1;V7(rem[v])Ve+=Ua+Kw*Je Vn iter=0;iter<40;iter++Yb s=N,t=N+1;Dinic d(N+2)Vm Qn=0;V7(rem[v]Qe w=Ua-Kw*Je Zp w>0){d.add(s,v,w);Qn+=w;}Vi w<0)d.add(v,t,-w)Vn u:Wm[v]Hv rem[u])d.add(v,u,1e300);}Za f=d.Ku(s,t)Zp Qn-f<=1e-9*Ve)Xh V1 X1=d.sourceSide(s),C(N,0)Vm sp=0,so=0;Zc cnt=0;V7(rem[v]&&X1[v]){C[v]=1;sp+=Ua;so+=Je;cnt++;Vc!cnt||so<=0)Xh Za nl=sp/so;if(nl<=Kw*(1+Wc))Xh Kw=nl;A=C;}Z7>part=smithWithin(A)Vn v:part){out.Kq;rem[v]=0;Kv--;}Vc Kv>0)Zb v:smithWithin(rem))out.Kq;Zd out;}Yd jointSeeds(Zg<pair<string,Z7>>>&Q0,X6,Za Z0){Zg<ll>extra(N*N),initial(N);Yo++u)Ww){ll inversion=Xj 0LL,Je*PIN[u]-O[u]*Ua);extra[u*N+v]=inversion;initial[v]+=inversion;}Vh prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zj Za Z1:prices Y6 Zu>Z0)Xh Z5 loss=initial;Z5 Xi=Vd Xz,W1 wEdge(Xz,v)/QG_EST-Z1*Za(loss[v])/B+0.04*Qa/N;};Z5 picked=Vd u){Ww)loss[v]-=extra[u*N+v];};Z5 Wd=listSchedule(Xi,picked)Zp X2(Wd))Q0.Zm{"joint",std::move(Wd)});}}J3>assignment(Zh Zg<Za>&w,Zc n,Za sign){Vh INF=Z8;Zg<Za>u(n+1,0),v(n+1,0),minv(n+1);Z7>p(n+1,0),way(n+1,0);V1 used(n+1)Vn i=1;i<=n;i++){p[0]=i;Zc j0=0;fill(minv.Yl,minv.Qi,INF);fill(used.Yl,used.Qi,0);do{used[j0]=1;Zc i0=p[j0],j1=0;Za Vk=INF;Vh*Qo=&w[Zx)(i0-1)*n]Vn j=1;j<=n;j++Hv!used[j]Qe Jf=sign
*Qo[j-1]-u[i0]-v[j]Zp Jf<minv[j]){minv[j]=Jf;way[j]=j0;Vc minv[j]<Vk){Vk=minv[j];j1=j;}}Y8<=n;j++Hv used[j]){u[p[j]]+=Vk;v[j]-=Vk;}Y4 minv[j]-=Vk;j0=j1;}Y3 p[j0]!=0);do{Zc j1=way[j0];p[j0]=p[j1];j0=j1;}Y3 j0);}Zd p;}J3>cycleCoverPath(Za&Qp Yb n=N+1;Vh FORBID=-1e7;Zg<Za>w(Zx)n*n,FORBID)Ks)Zb Hm<N;b++Y6!canBeAdj(Qk)Zf w[Zx)a*n+b]=wEdge(Qk;}Z9 v++Y6 V5==0)w[Zx)N*n+v]=0;if(Vu==Hw)w[Zx)v*n+N]=0;}Z5 p=assignment(w,n,-1);Z7>nxt(n)Vn j=1;j<=n;j++)nxt[p[j]-1]=j-1;Qp=0;Y9<n;a++)Qp+=w[Zx)a*n+nxt[a]];Z7>cyc(n,-1);Z5 label=[&](){fill(cyc.Yl,cyc.Qi,-1)Xb c=0;Zb s=0;s<n;s++Hv cyc[s]<0 Yb x=s;Y3 cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;}Zd c;}Xb ncyc=label();Y3 ncyc>1 Qe Zz=-Z8;Zc ba=-1,bb=-1;Y9<n;a++Qe wa=w[Zx)a*n+nxt[a]]Vn b=a+1;b<n;b++Hv cyc[a]!=cyc[b]Qe g=w[Zx)a*n+nxt[b]]+w[Zx)b*n+nxt[a]]-wa-w[Zx)b*n+nxt[b]]Zp g>Zz){Zz=g;ba=a;bb=b;}}}Qd(nxt[ba],nxt[bb]);ncyc=label();}Z7>path;Zb x=nxt[N];x!=N;x=nxt[x])path.Zm x);Zd path;}Yq Zo{Z7>p,Qn;Zg<ll>PO,PP;ll Xa=0,Gi=0,Ei=0;Za G=0,E=0,invQG=Uh;Ys syncGE(){G=(Hq;invQG=(Qsum+G>=Uh)?(Uh/(Qsum+G)):2.0;}Ys Wu Qs&perm){p=perm;Qn.Wx,0);PO.Wx+1,0);PP.Wx+1,0);W3(0,Hw);Xa=Us;fullGEi(p,Gi,Ei);syncGE();}Ys W3(Zc a,Zc c){Vs=a;k<=c;k++){Qn[Hh]=k;PO[Wz=PO[k]+O[Hh];PP[Wz=PP[k]+PIN[Hh];}}Za F()J7 logq(G)-(Za)Xa*Xv-0.002*E Wn at(Zc k)J7(k<0||k>=N)?-1:Hh;}};Yq V8{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z6 Ys deltaBlock(Yv,V8&m Xg=Vz;Zc pa=Ue(a-1),x1=Z2[a],xb=Z2[b-1],y1=Z2[b],yc=Z2[c],nc=Ue(c+1);Zi o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Kb+(n2&M)+(n3&M))-Jc o1&M)+(o2&M)+(o3&M))Hr)-Jc o1 Vt+(o2 Vt+(o3 Vt);ll OA=Um,PA=Ur,OB=Yn[c+1]-Yn[b],PB=Yw[c+1]-Yw[b];Kg=OB*PA-OA*PB;}Wi precedenceBlock(H5-b+1;if(lenA<=lenB){Wl)Zb y:succ[Xy]Yb q=Yh[y]Zp q>=b&&q<=c)Yc}}Y4{Vs=b;k<=c;k++)Zb x:Wm[Xy]Yb q=Yh[x]Zp q>=a&&q<b)Yc}}Yp}Wi feasibleBlock(H5-b+1;Wl)if(k+lenB>hi[Xy])Yc Vs=b;k<=c;k++Hv k-lenA<lo[Xy])Yc Zd Y0,m);}Z6 Ys applyBlock(Yg Yb*p=Jr+V0,x=Qt-V0,y=Jq-Qt,t Z4 Zp x<y){Qm(t,p,Y7*x)Qu,p+x,Y7*y);Qm(p+y,t,Y7*x);}Y4{Qm(t,p+x,Y7*y)Qu+y,p,Y7*x);Qm(p,t,Y7*y);}s.W3(V0,Vz);}Z6 Ys deltaSwap(Yv,V8&m Ho;Zc Jw],a=Ue(p1-1),b=Z2[p1+1],c=Z2[p2-1],d=Ue(p2+1);Zi o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Kb+(n2&M)+(n3&M)+(n4&M))-Jc o1&M)+(o2&M)+(o3&M)+(o4&M))Hr+(n4 Vt)-Jc o1 Vt+(o2 Vt+(o3 Vt+(o4 Vt);ll OM=Yn[p2]-Yn[p1+1],PM=Yw[p2]-Yw[p1+1];Kg=(O[y]-O[x])*PM+O[y]*PIN[x]+OM*PIN[x]-O[x]*PIN[y]-OM*PIN[y];}Wi Kx(J5 Ho,Jw]Vn z:succ[x]Yb q=Yh[z]Zp q>p1&&q<=p2)Yc}Zb z:Wm[y]Yb q=Yh[z]Zp q>=p1&&q<p2)Yc}Yp}Wi feasibleSwap(J5 Ho,Jw]Zp hi[x]<p2||lo[y]>p1)Yc Zd Kx(W0;}Z6 Ys applySwap(Yg){Qd(Z2[V0],Z2[Vz]);s.W3(V0,Vz);}Z6 Zc pickDist(X6 Y6 N<=1)Zd 1;Zt r=X8;Zi hi32=Kp(r Wv,lo32=Kp r;Zc lim=(lo32<3435973837u)?Yz Hw,12):(Hw);Zd 1+Wj(((Zt)hi32*Kp lim)Wv;}Ze Zg<Z7>>X4;J3>PREF,Jx;Vf res Z4,bid Z4,Xc J6,Q1,bPrice,gammaX;Vg Wq;Vf tax J6,toll;Ze ll prof J6;Vg lowP Z4,highP Z4;Yd slotPrices(){Yf Yb l=0,n=0;ll a Z4;V7(u!=v Y6 isAnc(Qg||Vu<=J8)++l;Vi!isAnc(v,u)&&V5<Qf)a[n++]=Je*PIN[u]-O[u]*Ua;}sort(a,a+n);ll*p=prof[u];p[l]=0;Yj<n;++k)p[l+Wz=p[l+k]+a[k]Xb x=lowP[u]=Xj l,J8),y=highP[u]=Yz l+n,Qf);ll base=*min_element(p+x,p+y+1)Vn k=x;k<=y;k++)Hh-=base;}Ye Z9 v++Yb l=Xj lowP[u],lowP[v]-1),r=Yz highP[u],highP[v]-1)Zp l>r){tax[Wb=1e5;Zf}Z5 f=Vd k){Zd prof[u][k]+prof[v][Wz;};Y3 l<r Yb m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Y4 r=m;}tax[Wb=Xv*f(l);}}Yd Ky(Za t){Q1=.72;bPrice=.55;gammaX=.48;Wq=4;Yo++u)Ww)Xc[Wb=canBeAdj(Qg?sv
(Qg*t-.002*rv(Qg-toll*tax[Wb:-1e9;Zb Ji=0;Ji<Wq;++Ji){U0 Qe Zz=-1e6,Xu=Zz;Y8<N;++j Qe q=Ji%2?Xc[j][i]-res[j]:Xc[Wk-bid[j]Zp q>Zz)Xu=Zz,Zz=q;Vi q>Xu)Xu=q;Vc Xu<-10)Xu=Zz<-10?0:Zz;Za&x=Ji%2?bid[i]:res[i];x=.55*x+.45*(bPrice*Xu+(1-bPrice)*Zz);}}}Yd alternatives(Yv){Zb Ji=0;Ji<2;++Ji){U0 Qe Zz=-1e6;Y8<N;++j Y6 Yh[Ji%2?i:j]==1+Yh[Ji%2?j:i]Uv q=Ji%2?Xc[j][i]-res[j]:Xc[Wk-bid[j];Zz=Xj q,Zz);Vc Zz<-10 Uv&x=Ji%2?bid[i]:res[i];x=(x+Zz)*.5;}}}Yd Uw{X4.Wx,{});Y9<N;++a Hx&Qo=X4[a]Vn Hm<N;++b)if(canBeAdj(Qk)Qo.Zm b)Xb Yu=Yz 24,Zc(Qo Yk));partial_sort(Qo.Yl,Qo.Yl+Yu,Qo.Qi,Vd x,Zc y){Zd Xc[a][x]-Q1*bid[x]>Xc[a][y]-Q1*bid[y];});Qo.U1(Yu);}PREF.assign(Zx)N*24,0);Jx.Wx,0);Y9<N;++a){Jx[a]=Wj X4[a]Yk;copy(X4[a].Yl,X4[a].Qi,PREF.Yl+Zx)a*24);}}Yq LinkHistory{Zc Yr Z4[16];Zv char pool Z4[16][16],options Z4[16];Ys indexRows(){Vx)Y8<Yu;j++Yb n=0;Yj<Yu;k++Hv Yr[i][k]>=0&&Yr[i][k]!=Yr[Wk)pool[Wk[n++]=k;options[Wk=n;}}Zc alternative(Zc i,Zc j,Zv seed Yb n=options[Wk;Zd n?pool[Wk[(seed*n)>>8]:j Wn Yu=0,slot=0;Ys save(Yv){U0)Yr[Uf]][slot]=Ue(i+1);slot=(slot+1)&15;Yu=Yz Yu+1,16);indexRows();}};Ze LinkHistory Y2;Vg V2 Z4,Ui Z4;Vg trust Z4,active Z4,na;Vg rare,activeP;Vf conf,Q2;Yd updateCoalitions(Yv,X6 Y6 N<4)Zd;Vf ev Z4,tmp Z4;Ya+1<N;++i Yb a=Uf],b=Uf+1];ev[i]=sv(Qk*Yi Uq(Qk Xb freq=0;Y8<Qj;j++)freq+=Y2.Yr[a][j]==b;trust[a]=freq;ev[i]+=conf*(Kd+40*Yi)*freq/16.;tmp[i]=ev[i];}na=0;trust[Z2.Hc]=0;Y8<N;j++Hv trust[j]<rare)active[na++]=j;Zc qidx=((Hw)*58)/100;Jy(tmp,tmp+qidx,tmp+(Hw))Vm thr=tmp[qidx]Xb Xw=0;U0 Y6 i+1==N||ev[i]<thr||i-Xw+1>=16||!Zs(16)){Vs=Xw;k<=i;++k){V2[Xy]=i-k+1;Ui[Xy]=k-Xw+1;}Xw=i+1;}}}Vg BADA Z4,Wr=0;Vf BESTV Z4;Yd refreshBad(Yv){Ze pair<Za,Zc>We Z4;Zc n=0;Yj+1<Hi Yb a=Xy,b=Z2[Wz Vm v=sv(Qk*Yi Uq(Qk;We[n++]={v-Xj v,BESTV[a])-gammaX*bid[b],a};}Wr=Xj 1,Yz n,N/10));Jy(We,We+Wr-1,We+n);Ya<Wr;++i)BADA[i]=We[i].Xu;}J4 propose(Yv,X6,V8&m,Zv Zr=0){Zt r0=X8;Zi b0=Kp(r0 Wv,b1=Kp r0;if(N>=5&&b0<(Zr?3650722201u:2018634629u)Yb x=Wj(((Zt)b1*Kp N)Wv,y;{V9 xb=Yh[BADA[((b1 Hu)*Kp Wr)Hu]],msk=-Wj((Wr!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}V9 px=Z2[x];Zh Zi cs=Yz Zr?Zr:24u,Kp Jx[px]);Zt r1=X8 Xb prefDir=0;if(Zr&&Qj>=4&&(r1 Wv<1073741824u H0=Y2.Yr[px][Zs(Qj)H2 y=Vy;}Vi!cs||Kp(r1 Wv<687194767u)y=Wj(((Zt)Kp r1*Kp N)Wv;Y4{Zi k1=1u+Kp(((Zt)Kp r1*cs)Wv Xb entry=PREF[Zx)px*24+Zs(Wj k1)];y=Yh[entry&0xFFFF];prefDir=entry Hu;Vc Ki Zt r2=X8 Xb glim=(Zr||Kp(r2 Wv<2576980378u)?Yz 6,N):N;Zc Jj=1+Wj(((Zt)Kp r2*Kp glim)Wv;Zh Yt lt=x<y;Yt sd=(r2&1ULL)!=0;if(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zp Zr&&((r2>>42)&7ULL)<3ULL Yb clen=sd?V2[Z2[y]]:Ui[px];Jj=clen Wn a1=sd?x+1:Xj 0,x-Jj+1),b1p=sd?y:x+1,c1=sd?Yz Hw,y+Jj-1):y-1;Zc b2=sd?Yz x,y+Jj):Xj y+1,x-Jj+1);Xm=0;V0=lt?a1:y;Qt=lt?b1p:b2;Vz=lt?c1:x;Wo;Yp}if(N>=3&&b1<1073741824u Yb p1=Zs(N),d=1+pickDist(X9),p2=p1+d;if(p2>=N)Yc Xm=1;V0=p1;Vz=p2;Qt=-1;deltaSwap(W0;Yp}Zi rl=Kp(X8 Wv Xb Wp=1+(rl>=2362232013u)+(rl>=3435973837u)Zp rl>=3951369912u)Wp=4+Zs(5)Xb d=pickDist(X9),i=Zs(N);Zh Yt fw=(X8&1ULL)!=0;Xm=0;V0=fw?i:i-d;Qt=fw?i+Wp:i;Vz=fw?i+Wp+d-1:i+Wp-1;if(V0<0||Qt<=V0||Vz<Qt||Vz>=N)Yc Wo;Yp}Wi four(Yv,X6,V8&m,Zc Yy,Zc bias){Zt r=X8 Xb x=Zs(N),y Zp(r&7)<2&&Wr)x=Yh[BADA[Zs(Wr)]]Xb u=Z2[x]Zp(r&24)&&Jx[u])y=Yh[PREF[24*u+Zs(1+Zs(Yz 12,Jx[u])))]Vo];Vi(r&32)&&Qj>=4 Yb Qw[Zs(Qj)H2 y=Vy;}Y4 y=Zs(N)Zp Ki Zc a=Yz x+1,y),c=Xj x+1,y)Xb p=1+Zs(Yy),q=1+Zs(Yy)Zp(r&192)==0)p=V2[Z2[y]],q=Ui[u]Zp((r>>12)&15)<(Zv)bias)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q;}Y4
b=a+p,d=c+q;if(a<0||b>=c||d>N)Yc Xm=2;V0=a;Qt=b;Vz=d-1;m.j=c;Z5 cross=Js Yb x=Ue(i-1),y=Ue(j-1),v=Ue(i),w=Ue(j);Zi l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);Jb+=Jc t&Vb+(z&Vb)-Jc l&Vb+(h&Vb);Hs+(h Vt);};cross(a,c);cross(b,d);Kg=(Yn[d]-Yn[b])*(Yw[c]-Yw[a])-(Yw[d]-Yw[b])*(Yn[c]-Yn[a]);Yp}Wi fourPrec(J5 Xg=m.j,d=Jq;Wl)Vj[Xy]Hv Vy>=b&&Vy<d)Yc Vs=c;k<d;k++)Zb v:Wm[Xy]Hv Vy>=b&&Vy<c)Yc Yp}Wi fourFeas(J5 Xg=m.j,d=Jq;Wl)if(k+d-b>hi[Xy])Yc Vs=c;k<d;k++Hv k+a-c<lo[Xy])Yc Zc step=d-c-(b-a)Zp step)Vs=b;k<c;k++Hv k+step<lo[Xy]||k+step>hi[Xy])Yc Zd fourPrec(W0;}Yd fourApply(Yg Xg=m.j,d=Jq;Zc temp Z4;Z5 p=Jr;copy(p+a,p+b,temp);copy(p+c,p+d,Hn)Qu+a+(d-c),p+b,(c-b)*Y7);copy(temp,Hn,p+d-(b-a));copy(Hn,Hn+(d-c),p+a);s.W3(a,d-1);}Wi Q3(J5){Zd Xm==2?fourFeas(W0:Xm==0?feasibleBlock(W0:feasibleSwap(W0;}Z6 Ys applyMove(Yg Y6 Xm==2)fourApply(W0;Vi Xm==0)applyBlock(W0;Y4 applySwap(W0;s.W2;}Z6 Za deltaF(J5,Zc phase,Za Z1=Uh Y6 phase==0)Zd-(Za)Kg*Xv;Vh v=dlogqFast(s.G,Yi,(Za)Jb*0.001)-Z1*(Za)Kg*Xv-(Za)Jd*2e-6;Zd(H1+Kg>B&&Kg>0)?-Z8:v;}Vf estimateT0(Yv,X6,Zc phase Qe sum=0;Zc cnt=0;Zb it=0;it<4000&&cnt<600;it++){Hp,phase)Zp d<0&&isfinite(d)){sum+=-d;cnt++;}}Zd cnt?(sum/cnt)/0.9:1e-6;}Ze Zo Kz;Vf U2=-Z8;Yd Yx(Yv Y6 H1>B)Zd;Za f=s.F()Zp f>U2){U2=f;Kz=s;}}Yd budgetPhase(Zk,X6,Za Z0){Zo cheapest=s;Za T0=estimateT0(s,X9,0),T=T0,Ut=Uh/T,Xw=Zu Zj long it=0;H1>B;it++Y6(it&255)==0 Qe t=Zu Zp t>Z0)Xh Za Ud=(t-Xw)/Xj 1e-9,Z0-Xw);T=T0*pow(1e-4,Ud);Ut=Uh/T;}Hp,0)Zp d<0&&Qa>=fastAccept(d*Ut))Zf if(!Q3(W0)Zf Vp Zp H1<cheapest.Xa)cheapest=s;}s=std::move(cheapest);}Yq Zn{Ze V3 X5=1000000;Yt U3=Zq Zc Va=0,Y5 Z4={},D Z4,U4 Z4;alignas(32)X3 LOK[528],HIK[528],Xc[528];Ys adjust(Yv){Yj<Hi Yb&w=U4[Xy];w=V4 w+(D[k]?2:-1),4,20);}Wu s);Yj<Hi)Y5[Wz=Y5[k]+D[k];Va=Y5[N];}Vg Xd(Zc v,Zc k){Zd Xj{0,V5-k,k-Vu});}Ys refresh(Yv,Zc k H0=Xy;LOK[k]=V5-k;HIK[k]=k-Vu;Xc[k]=U4[v];D[k]=Xc[k]*Xd(v,k);}Ys Wu Yv){Yj<Hi)refresh(s,k)Wn Vw(Zh V8&m)J7 Va?Y5[Jq]-Y5[V0]:0;}Hd Reject>Yt run(Zc Q4,Zc to,Zc sh,Zc&Xo,Reject&U5)Zh{Zb j0=Q4;j0<=to;j0+=16 Yb mx=0,sum=0;if(j0+15<=to){Zb j=j0;j<j0+16;j++Yb w=Xj 0,Xj LOK[j]-sh,HIK[j]+sh));mx=Xj mx,w);sum+=w*Xc[j];}}Y4{Zb j=j0;j<=to;j++Yb w=Xj 0,Xj LOK[j]-sh,HIK[j]+sh));mx=Xj mx,w);sum+=w*Xc[j];}Vc mx>8)Yc Xo+=sum;if(U5(Xo))Yc}Yp}Hd Reject>Zc Vk(J5,Zc old,Reject U5)Zh{if(U3)Zd 0;V9 a=V0,b=Qt,c=Vz;if(Xm==2 Yb j=m.j,d=c+1,z=-old Zp!run(a,b-1,d-b,z,U5)||!run(j,c,a-j,z,U5)||!run(b,j-1,d-j-b+a,z,U5))Zd X5;Zd z;Vc Xm Yb V6[c],u=Xd(x,c),v=Xd(y,a)Zp Xj Qg>8)Zd X5;Zd Xc[a]*u+Xc[c]*v-D[a]-D[c]Wn Xo=-old;if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)Zd X5 Zp!run(a,b-1,c-b+1,Xo,U5)||!run(b,c,a-b,Xo,U5))Zd X5;Zd Xo;}Ys update(J5,Zc Xo Y6 U3)Zd;V9 was=Va;Va+=Xo;V9 a=V0,c=Vz;if(Xm==1){refresh(s,a);refresh(s,c);}Y4 Vs=a;k<=c;++k)refresh(s,k)Zp Va){Vs=was?a:0;k<=(was?c:Hw);++k)Y5[Wz=Y5[k]+D[k]Zp was&&Xo)Vs=c+2;k<=N;k++)Y5[k]+=Xo;}}};Vf rent;Ze Vh blend=0.253,alive=1.29,valuePrice=1.16;Ze Vh drop=2.4;Ze float evidence J6,attempts J6;Z6 float&statAt(float(&a)J6,Zc i,Zc j){Zd Kt?a[j][i]:a[Wk;}Yd rerank(Yv,Zc u Yb i=Kh,Yu=0;Za r=1./(Un)Vm We[24],Ve=0.002+100.0*Yi;Zc*Qo=PREF.data()+24*u;Zb v:X4[u]Yb j=Vy,p=Ue(j-1)Vm join=sv(Qg*Yi Uq(Qg,lost=sv(p,v)*Yi Uq(p,v)Xb dv=Wy(v,i+(i<j)),du=Wy(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yn[j]-Yn[i+1],pm=Yw[j]-Yw[i+1];dCv=Je*pm-Ua*om;dCu=om*PIN[u]-pm*O[u];}Y4{ll om1=Yn[i+1]-Yn[j+1],pm1=Yw[i+1]-Yw[j+1],om2=Yn[i]-Yn[j],pm2=Yw[i]-Yw[j];dCv=om1*Ua-pm1*Je;dCu=O[u]*pm2-PIN[u]*om2;}Za penV=Ve*
Yz 0.5,0.06*dv)+V4 0.65*Za(dCv)*Xv,-0.5*Ve,2.0*Ve)Vm penU=Ve*Yz 0.5,0.06*du)+V4 0.65*Za(dCu)*Xv,-0.5*Ve,2.0*Ve)Xb entry=((penV<=penU?2:1)<<16)|v;Za forgone=p<0?0:lost-res[p]Vm Xi=join-rent*tax[Wb-gammaX*forgone-(1-gammaX)*bid[v]*Q1-Yz penV,penU)-Ve*(0.25*abs(i-j)/N)Zp p>=0)Xi-=Q2*Ve*(trust[p]/16.0)Zp v==X4[u].Xx())Xi+=.35*Ve;Za z=join*r,reg=z-(bid[v]+res[u])*r,di=abs(i+1-j),fee=r*tax[Wb Vm pu=dCu*(r*Xv),pv=dCv*(r*Xv)Vm place=V4 Yz pu+.1*du,pv+.1*dv),-1.,3.)Vm Qq=.29*Yz 8.,.2*Yz du,dv))-.74*Yz 1.,.2*du)-.54*Yz 1.,.2*dv)Vm fresh=1.9*z+3.02*reg-1.16*Xj 0.,reg)-1.18*forgone*r-1.37*Yz 1.,fee);fresh+=Qq-.4*Yz 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X4[u].Xx());fresh-=alive*(p>=0?trust[p]/16.:0.);fresh-=valuePrice*(.39*V4 pu,-1.,3.)+.25*V4 pv,-1.,3.)-.24*V4 Yz pu,pv),-1.,2.)+.71*place+.51*V4 place,0.,2.));Xi=(1.-blend)*Xi*(r*4.9)+blend*fresh-drop*(i+1==j)Vm trials=statAt(attempts,Qg;Xi+=3.6*statAt(evidence,Qg/(trials+8.)+.38/sqrt(1.+trials)Xb k=Yu++;Y3 k&&We[k-1]<Xi){We[k]=We[k-1];Qo[k]=Qo[k-1];--k;}We[k]=Xi;Qo[k]=entry;}}Vf initialExtraPrice(Yv Qe sum=0.0;Ww)sum+=abs(Za(Je)*Yw[N]-Za(Ua)*Yn[N])*Xv;Zd V4 0.003*N/(sum+0.1),0.45,4.0);}Vg tableQ Z4[32],slotsQ[25][32];Ze Zi Zl J6;Yd fillQ(Zc u,Zv sh Yb cs=Yz sh,(Zv)Jx[u]);Ya<32;++i Yb h=slotsQ[cs][i];tableQ[u][i]=cs?PREF[u*24+h]:u;}}Yd initQ(Zv sh){Ya<=N;i++)Zl[i][N]=Zl[N][i]=0;Vs=1;k<=24;++k Qe prob=0,g=0;Zc j=0;Zb i=1;i<=k;++i)g+=Uh/i;Ya<k;++i){prob+=g/k;g-=Uh/(i+1);Y3 j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Yo++u){fillQ(u,sh);Ww)Zl[Wb=(sr(Qg&Vb+((sr(Qg Vt<<19);}}Vg oldP=2,GAP=6,coalP=3;Wi quick(Yv,X6,V8&m){Zt r=X8 Xb u=Jc Zt(Zi(r))*N)Wv Zp Zc(r>>Kc(r Hu Vo)*na)Hu];Vi(r&3)==0&&Wr)u=BADA[((r Hu Vo)*Wr)Hu]Xb id=0,x=Kh,e=tableQ[u][(r>>35)&31]Xb v=e Vo;if(Jc r>>47)&7)<oldP&&Qj>=4){id=((r>>56)*Qj)>>8;Qw[id]Zp v<0||Ue(x+1)==v){id=Y2.alternative(u,id,(r>>4)&255);Qw[id H2}e=v Wn y=Vy Zp Ki Yt X0=x<y;Yt X1=((e Hu)&&((r>>40)&3))?Yt(e Vt:Yt(r>>42&1)Xb Jj=1+Jc(r>>50 Vo)*GAP)>>14)Zp Jc r>>43)&7)<coalP)Jj=X1?V2[v]:Ui[u];{if(X1?(x+Zc(X0)<V5-8||x+Zc(X0)>Vu+8):(y-Zc(X0)<J8-8||y-Zc(X0)>Qf+8))Yc Vc!(e Hu)&&oldP>Zc(r>>47&7)&&Qj>=4 Yb ref=id;Jj=1;if(X1){Y3 y+Jj<N&&Y2.Yr[Z2[y+Jj-1]][ref]==Z2[y+Jj])++Jj;}Y4{Y3 x>=Jj&&Y2.Yr[Z2[x-Jj]][ref]==Z2[x+1-Jj])++Jj;}}Zc z=X1?y+Jj:x+1-Jj;Zc a=V0=X0?Yz x+1,Xj 0,z)):y;Zc b=Qt=X0?(X1?y:x+1):Yz x,Xj y+1,z))Xb c=X0?Xj y,Yz N,z)):x+1;Vz=c-1;Zc i=a?Z2[a-1]:N,j=Z2[b-1],k=Z2[c-1],A=Z2[a],D=Z2[b],C=c==N?N:Z2[c];Zi g=Zl[i][D]+Zl[j][C]+Zl[k][A],h=Zl[i][A]+Zl[j][D]+Zl[k][C];Jb=Zc(g&Xl-Zc(h&Xl;Jd=Zc(g Jg-Zc(h Jg;Kg=(Yn[c]-Yn[b])*(Ur)-(Yw[c]-Yw[b])*(Um);Yp}Vg crossed Z4[6],xc Z4,scan;Vf term,Jk;Ze X3 merit J6;Z6 Zc crossVal(Yv,Zc a,Zc c Ja=Z2[a-1],v=Z2[c-1],V6[c];Zd merit[u][y]+merit[v][x]-merit[u][x]-merit[v][y];}Yd pairCuts(Yv,Zc u Yb a=Kh+1,n=0,k[6]Zp a<N)Zb z=0;z<Jx[u];z++Yb b=Yh[PREF[24*u+z]Vo]Xb d=abs(b-a)Zp!b||d<2 Xt v=Z2[b-1],V6[b]Xb A=Wy(x,b)+Wy(y,a)Xb B=Wy(u,b-1)+Wy(v,a-1)Xb g=crossVal(s,Qk-Zc(term*28000*(Za(d)/N+.16*Yz 9,Yz A,B))))Zp n>=6&&g<=k[5]Xt t=Yz n,5);Y3 t&&k[t-1]<g)k[t]=k[t-1],Hj[t]=Hj[t-1],--t;k[t]=g;Hj[t]=y;n=Yz 6,n+1);}xc[u]=n;}Wi braid(H3,Zc Yy,Zc bias Ja=Ux(N),x=Kh+1 Zp!xc[u]||x>=N)Yc Zc y=Yh[Hj[Ux(1+Ux(xc[u]))]]Zp x>y)Qd(x,y)Zp!x||x+1>=y)Yc Zc a=0,b=0,c=0,d=0;Za Zz=-1e99;Y8<scan;j++){Zt w=J9 Xb i=1+Jc(w Wv*Yy)Wv Xb k=(w&15)<(Zv)bias?i:1+Jc(w>>8 Vo)*Yy)Hu)Xb A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zp!A||A<0||B>=C||D>=N Xt f=w&16?crossVal(s,A,C):crossVal(s,B,D);ll Xa=(Yn[D
]-Yn[B])*(Yw[C]-Yw[A])-(Yw[D]-Yw[B])*(Yn[C]-Yn[A])Vm q=f-Xa*Jk;if(q>Zz)Zz=q,a=A,b=B,c=C,d=D,Kg=Xa;Vc!a)Yc Xm=2;V0=a;Qt=b;Vz=d-1;m.j=c;Z5 add=Js Yb x=Uf-1],y=Z2[j-1],v=Uf],w=Z2[j];Zi l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);Jb+=Jc t&Vb+(z&Vb)-Jc l&Vb+(h&Vb);Hs+(h Vt);};add(a,c);add(b,d);Yp}Vf coins[4096];Vg multiK,nShift;Wi fan(H3,Za Ut,Za Z1,Za slack,Za&Wf){Zt a=J9,b=J9 Xb u=Jc Zt(Zi(a))*N)Wv Zp Zc(a>>Kc(a Hu Vo)*na)Hu];Vi!(a&3)&&Wr)u=BADA[((a Hu Vo)*Wr)Hu]Xb i=Kh+1,e=tableQ[u][a>>35&31],v=e Vo;if(Zc(a>>46&7)<oldP&&Qj>=4){Qw[(a>>56)*Qj>>8 H2 e=v Wn j=Vy Zp i==j||i-1==j)Yc Yt X1=e Hu&&(a>>40&3)?Yt(e Vt:Yt(a>>42&1)Zp X1?Wy(v,i-(i>j))>8:Wy(u,j-(i<=j))>8)Yc Zc x=i==N?N:Uf],y=!j?N:Z2[j-1];ll q=Yn[j]-Yn[i],p=Yw[j]-Yw[i]Vm P=Xv*Z1*p,Q=Xv*Z1*q;Zc Jj=Zc(a>>43&7)<coalP?(X1?V2[v]:Ui[u]):1+Jc(a>>50)*nShift)>>14)Xb mn=i<j?(X1?j+1:0):j+1,mx=i<j?(X1?N:i-1):i-1;if(mn>mx)Yc Zc k=X1?Yz mx,j+Jj):Xj mn,i-Jj);Zi l=Zl[Wb,h=Zl[u][x]+Zl[y][v];Vh Ve=Yi*Kd;Za th=1/Ut,Zz=0;Zc kept=-1;Zb t=0;t<multiK;t++Yb w=k+(X1?t:-t)Zp w>mx||w<mn)w=X1?mn+t-1:mx-t+1;if(w<mn||w>mx)Xh Zc o=w?Z2[w-1]:N,d=w<N?Z2[w]:N;Zi ge=l+Zl[y][d]+Zl[o][x],old=h+Zl[o][d]Xb dg=Zc(ge&Xl-Zc(old&Xl,dr=Zc(ge Jg-Zc(old Jg Vm Jl=coins[b&4095]*th;Za z=slack+dg*Ve-dr*2e-6-(Yn[w]-Yn[i])*P+(Yw[w]-Yw[i])*Q+Jl;if(z>Zz){Zz=z;Wf=Jl;kept=w;Jb=dg;Jd=dr;Xh}b>>=12;Vc kept<0)Yc k=kept;V0=Yz{i,j,k});Vz=Xj{i,j,k})-1;Qt=i+j+k-V0-Vz-1;Kg=(Yn[k]-Yn[i])*p-(Yw[k]-Yw[i])*q;Yp}Vg maxBlock,extendC;J4 lift(Yg,Zn&w,Za Jl,Ul,RNG&r Xg=Jq;Yt Xf=b-a<c-b;if(Yz b-a,c-b)>4||c-a<3)Yc Zt keep[8]={};Z5&Qo=Xf?DESC_BS:ANC_BS;Z5 add=Vd v Hx*p=&Qo[ANC_W*v]Vn z=0;z<ANC_W;z++)keep[z]|=p[z];}Xb l=Xf?b:a,h=Xf?c:b;Vs=Xf?a:b;k<(Xf?b:c);k++)add(Xy)Xb p Z4,t Z4,n=0,f=0;Yt spread=extendC&&Ux(16)<extendC;Zc Q5=-1;Zb d=0;d<h-l;d++Yb k=Xf?l+d:h-d-1,x=Xy;Yt force=keep[x>>6]>>(x&63)&1 Zp!force&&spread&&k==Q5){force=Ha add(x);Vc force Y6 n>=maxBlock)Yc t[n++]=x;if(spread&&((Xf?V2[x]:Ui[x])>1))Q5=k+(Xf?1:-1);}Y4 p[a+f++]=x;Vc!n||!f)Yc if(Xf){copy(Z2.Yl+a,Z2.Yl+b,p+a+f);copy(t,t+n,p+c-n);}Y4{reverse(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);copy(Z2.Yl+b,Z2.Yl+c,p+a+n)Wn dg=0,de=0,Vk=-w.Vw(m),u=Ue(a-1),v=u;ll po=Yn[a],dc=0;Zb i=a;i<=c;i++Yb x=i==c?Ue(c):p[i],y=Ue(i);Zi j=sr(u,x),k=sr(v,y);dg+=Zc(j&Vb-Zc(k&Vb;de+=Zc(j Vt-Zc(k Vt;u=x;v=y;if(i==c)Xh Zc d=Wy(x,i)Zp d>8)Yc Vk+=d*w.U4[x];dc+=(po-Yn[Yh[x]])*PIN[x];po+=O[x];Vc H1+dc>B||dg*Kd*Yi-de*2e-6-Z1*dc*Xv+Jl<=Zw*Vk)Yc copy(p+a,p+c,Z2.Yl+a);s.W3(a,c-1);H1+=dc;s.Gi+=dg;s.Ei+=de;s.syncGE();w.update(s,m,Vk);Yp}Vf shock[65536],therm,baseNoise;Vg lenG,keepG;J4 heatBath(H3,Za Ut,Ul,Za&Wf Yb a=(Wr&&Ux(4)==0)?(Yh[BADA[Ux(Wr)]]+1)%N:Ux(N)Xb Wp=Yz N-a,Ux(16)<keepG?V2[Z2[a]]:1+Ux(lenG))Xb b=a+Wp,V6[b-1],lo0=0,hi0=N-Wp;Zb i=a;i<b;i++Ja=Uf];lo0=Xj lo0,J8-i+a);hi0=Yz hi0,Qf-i+a)Vn v:Wm[u]Hv Vy<a)lo0=Xj lo0,Vy+1);Vj[u]Hv Vy>=b)hi0=Yz hi0,Vy-Wp);Vc lo0>hi0)Yc Zc l=Ue(a-1),h=Ue(b);Z5 Xi=Js){Zi z=sr(i,j);Zd Zc(z&Vb*Yi*Kd-Zc(z Vt*2.e-6;}Vm Q1=Z1*Xv*(Ur),beta0=Z1*Xv*(Um)Vm c0=Xi(l,x)+Xi(y,h)-Xi(l,h)-Q1*Yn[a]+beta0*Yw[a];Zv Vr=J9 Vo;Za T=therm/Ut,ss=0;Zc Qn=-1;Za Zz=c0+T*baseNoise*shock[J9 Vo]-Yz 2.e-3,Zw*8)Vn k=lo0;k<=hi0+Wp;k++Y6(k>=a&&k<=b)||(k<a?k:k-Wp)<lo0||(k<a?k:k-Wp)>hi0 Xt i=Ue(k-1),j=Ue(k)Vm z=Xi(i,x)+Xi(y,j)-Xi(i,j)-Q1*Yn[k]+beta0*Yw[k]Vm nx=shock[(Vr+k)Vo]*T;if(z+nx>Zz)Zz=z+nx,Qn=k,ss=nx;Vc Qn<0)Yc V0=Yz a,Qn);Vz=Xj b,Qn)-1;Qt=Qn<a?a:b;Wo;Wf=Xj 0.,ss);Yp}Vg invK,invQ Z4[12],nr Z4;Yd Up{Z9 v++Yb n=0;Za Qc
[12];Ye{if(Xc[Wb<-1e6 Uv x=Xc[Wb-Q1*res[u]Xb t=Yz 11,n)Zp n==12&&x<=Qc[11])Zf Y3 t&&x>Qc[t-1])Qc[t]=Qc[t-1],invQ[v][t]=invQ[v][t-1],t--;Qc[t]=x;invQ[v][t]=u;n=Yz 12,n+1);}nr[v]=n;}}Vg layers;Vf origin,extension,recovery;Vf weightR,limitR,pruneR,scal;Ze array<ll,3>oldKey[24];Vg W4;Vg tick,timeoutR;Vf caution;Vg dead J6;Vg nextK,stepK;Z6 Ys turn(Kr,Zh V8&m,Zc Xo Y6 w.U3){Vp;Zd Wn*p=Jr+V0,x=Qt-V0,y=Jq-Qt,t Z4 Zp x<y){Qm(t,p,Y7*x)Qu,p+x,Y7*y);Qm(p+y,t,Y7*x);}Y4{Qm(t,p+x,Y7*y)Qu+y,p,Y7*x);Qm(p,t,Y7*y)Wn was=w.Va;w.Va+=Xo;Zc Xw=was?w.Y5[V0]:0;ll o=Yn[V0],r=Yw[V0]Vn k=V0;k<=Vz;k++H0=Xy;Z5&z=data0[v];Vy=k;Yn[Wz=o+=z.o;Yw[Wz=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Xc[k]=w.U4[v];w.D[k]=b*Xj 0,Xj l,h));w.Y5[Wz=Xw+=w.D[k];Vc w.Va Y6!was)fill(w.Y5+1,w.Y5+V0+1,0)Zp!was)fill(w.Y5+Vz+2,w.Y5+N+1,Xw);Vi Xo)Vs=Vz+2;k<=N;k++)w.Y5[k]+=Xo;}s.W2;}J4 retried;J4 chainStep(Kr,Zh V8&m,Za room,Ul,Zc Wq Y6 Wq==W4)retried=Zq Zc old=w.Vw(m);oldKey[Wq]={H1,s.Gi,s.Ei};Z5 no=[]Wj{Yc}Xb v=w.Vk(s,m,old,no)Zp v==w.X5)Yc turn(s,w,m,v);room-=v*Zw;Zc cuts[3]={V0,V0+Jq-Qt,Jq}Xb g=-1;Za low=1e5;Vs:cuts)if(k&&k<N Yb x=Z2[k-1],y=Xy H4 Vm z=(e&Xl*Kd*Yi-.002*((e Jg*Kd)-res[x]-bid[y]Zp z<low)g=k,low=z;Vc g>0 Ja=Z2[g-1],v=Z2[g]Xb limit=Yz Jx[u],stepK)Xb n=Yz invK,nr[v])Vm Zz=Wq?-extension:0.,remain=0;Za bound=Wq?-extension-limitR*scal:0.;Za ceiling=Wq?pruneR*scal:0.;V8 more,backup;Zc arg1=N,arg2=N;Zh Yt branch=Wq&&!retried;Za Xu=Zz,K0=0.;Zc Jm=limit+n;Zc trials=Jm?nextK:0;Zc z0=0,Wp=1;Zc a0=Z2[g-1],b0=Z2[g];Zi old=Zl[a0][b0]Vn t=0;t<trials;t+=2 Yb z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;Zc i=g,j=g;if(z<limit)j=Yh[PREF[u*24+z]Vo];Y4 i=Yh[invQ[v][z-limit]]+1;Zc Jj=Wp Zp++z0==Jm)z0=0,++Wp;if(i==j||i==j+1 Xt a=Yz i,j),b=Xj i,j)Xb xi=i==g?a0:Uf-1],yi=i==g?b0:i==N?N:Uf],xj=j==g?a0:j?Z2[j-1]:N,yj=j==g?b0:Z2[j];Zi one=Zl[xi][yj],two=old+(i==g?Zl[xj][yj]:Zl[xi][yi]);ll po=Yn[i],pp=Yw[i],O2=Yn[j]-po,P2=Yw[j]-pp;Zc k0=i>j?Xj a+1,b-Jj):Xj 0,a-Jj),k1=i>j?Yz b-1,a+Jj):Yz N,b+Jj)Vn X1=0;X1<2;X1++Yb k=X1?k1:k0;if(k==a||k==b)Zf V8 h;Zc L=h.a=Yz a,k),D=Xj b,k),C=h.b=a+b+k-L-D;h.c=D-1;if(L==V0&&D-1==Vz&&C==cuts[1])Zf if(!w.U3&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8)Xt xk=k?Z2[k-1]:N,yk=k<N?Xy:N;Zi A=one+Zl[xj][yk]+Zl[xk][yi],Z=two+Zl[xk][yk];h.dGi=Zc(A&Xl-Zc(Z&Xl;h.dEi=Zc(A Jg-Zc(Z Jg;h.dC=(Yn[k]-po)*P2-(Yw[k]-pp)*O2;Za rem=room+h.dGi*Kd*Yi-Kl*h.dEi-h.dC*Z1*Xv;Zc d=w.Vw(h)Zp rem+Zw*d<=bound Xt p=w.Vk(s,h,d,Vd z){Zd rem<=Zw*z+bound;})Zp p==w.X5||rem<=Zw*p+bound Uv Ke=room+deltaF(s,h,1,Z1)Vm K1=Ke-Zw*p;if(K1<=bound)Zf array<ll,3>We{H1+h.dC,s.Gi+h.dGi,s.Ei+h.dEi}Xb ix=Wq;Y3 ix<=W4&&oldKey[ix]!=We)ix++Zp ix<=W4)Zf if(K1>0 Y6!Y0,h))Zf turn(s,w,h,p);Yp}{Z5 weak=Vd x,Zc y Y6 x==N||y==N)Zd 0.;Za q=res[x]+bid[y]H4;Zd q-(e&Xl*Kd*Yi+.002*((e Jg*Kd);}Vm opt=Xj{weak(xi,yj),weak(xj,yk),weak(xk,yi)});K1+=Yz ceiling,weightR*opt)Zp K1<=Hy Xt x=Z2[L],y=Z2[D-1]Zp tick-dead[x][y]<timeoutR)K1-=caution*scal;if(K1<=Hy||!Y0,h))Zf if(K1>Zz Y6 branch)backup=more,Xu=Zz,K0=remain;Zz=K1;more=h;remain=Ke;arg1=x;arg2=y;}Vi h.a!=more.a||h.b!=more.b||h.c!=more.c){backup=h;Xu=K1;K0=Ke;}bound=Xj bound,Hy-ceiling);}}Vc more.b Y6 chainStep(s,w,more,remain,Z1,Zw,Wq-1))Yp dead[arg1][arg2]=tick;if(backup.b&&!retried){retried=Ha if(chainStep(s,w,backup,K0,Z1,Zw,Wq-1))Yp}}}V8 inv;inv.a=V0;inv.c=Vz;inv.b=cuts[1];inv.dC=-Kg;inv.dGi=-Jb;inv.dEi=-Jd;turn(s,w,inv,-v);Yc}Yq Survival{Zc Hz=0,n Z4,Xz Z4;Ys update(Yv){++Hz Qb Ja=Xy,v=Ue(k+1)Zp n[u]&&Xz[u]
==v)n[u]++;Y4 n[u]=1,Xz[u]=v;}}Za strength Y1 J7 n[a]&&Xz[a]==b?Yz 1.,Za(n[a])/Xj Hz,1)):0.;}}U6;Yq Trellis{using U64=Zt;Ze V3 M=3841,H=8192,K=12288,J=4096;Yq Arc{Jz v,Q5;};Yq Front{Zc tail,Yr;Za score;};Yq Set{U64 We;Zc head;ll U7;U64 sig;};Yq Map{Set Ws[M+1]Xb Yu=0;Zc Qo[H]={};X3 Wt[4][J],Yr[4][M+1];Ys Wu){Yu=0;memset(Qo,0,sizeof(Qo));memset(Wt,0,sizeof Wt)Wn slot(U64 x){Zv g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Y3 Qo[g]&&Ws[Qo[g]].We!=x)g=(g+1)&(H-1);Zd g Wn add(U64 x,U64 sig=0 Yb&i=Qo[slot(x)]Zp!i){i=++Yu;Ws[i]={x,-1,0,sig}Vn Hm<4;b++Hx&w=Wt[b][(sig>>(b*12))&(J-1)];Yr[b][i]=w;w=i;}}Zd i;}}tables[2];Front line[2][K];Arc choice Z4[K];X3 p[M]Z4;U64 We[512],Qy[M],tag Z4,K2[M]Xb n=0;Zc size=3840;Za Xw=0.283,Yr=Xw;Trellis(){RNG r(93979)Vn z=0;z<512;z++){We[z]=(J9&~511ull)|z;if(z<505)tag[z]=J9&~(U64(J-1)<<((z&3)*12));}}Ys save(Yv,Za Ud Y6 Ud<Yr||n>=size||n>=M-1)Zd;copy_n(Jr,N,p[n++]);Yr+=(.985-Xw)/size;}Ys solve(Zk,Za stop,Zc U8=0,Za Z1=1.){copy_n(Jr,N,p[n])Xb r=n+1-U8;U9(Qy,r,0);U9(K2,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->Wu);x->Ws[x->add(0)].head=0;u[0]={N,-1,0}Vm Wg=Yi*Kd;Za Zz=Wc;Zc end=-1,idx=-1;Za Wf=0;Z5 w=[&]Y1{Zi h=Zl[a][b];Zd(h&Xl*Wg-(h Jg*Kl;}Xb by[M]Qb Y6!(k&3)&&Zu>stop)Xh y->Wu);Y8<r;j++H0=p[j+U8][k];Qy[j]^=We[v];K2[j]^=tag[v];by[j]=y->add(Qy[j],K2[j])Wn q=0;Zc ref=Xy,Q2=k?Z2[k-1]:N;Wf+=w(Q2,ref)-Yn[k]*PIN[ref]*Xv*Z1;Zb h=1;h<=x->Yu;h++){Set&Q4=x->Ws[h]Zp Q4.head<0)Zf Zb Hm<4;b++)Zb t=y->Wt[b][(Q4.sig>>(12*b))&(J-1)];t;t=y->Yr[b][t]){U64 Xo=Q4.We^y->Ws[t].We;Zc z=Xo&511 Zp(z&3)!=b||z>=N||Xo!=We[z]||lo[z]>k||hi[z]<k Uv Ke=-1e30;Zc arg=0;Zb i=Q4.head;i>=0;i=u[i].Yr Qe f=u[i].score+w(u[i].tail,z)Zp f>Ke)Ke=f,arg=i;}Ke-=Q4.U7*PIN[z]*Xv*Z1;Set&to=y->Ws[t];to.U7=Q4.U7+O[z]Zp q>=K)Zf choice[k][q]={(Jz)z,(Jz)arg};v[q]={z,to.head,Ke};to.head=q;if(t==by[r-1]Yb Xz=k+1<N?Z2[Wz:N;Za f=Ke-Wf+w(z,Xz)-w(ref,Xz)Zp f>Zz)Zz=f,end=k,idx=q;}++q;}Vc!q)Xh Qd(Qg;Qd(x,y);Vc end<0)Zd;Z5 ans=Z2;Vs=end;k>=0;k--Hx a=choice[k][idx];idx=a.Q5;ans[k]=a.v;Vc X2(ans)&&scoreF(ans)>s.F()+Wc Y6 fullCost(ans)<=B)s.Wu ans),Ym Vi Z1<2.5&&Zu<stop)solve(s,stop,U8,Z1==1.?1.5:2.5);}}};Ze Trellis net;Yq Flow{Zt known Z4[8]={};X3 Q5 Z4={},place Z4={}Xb periods=0;Za turn=1.,nov=1.,response=1.,switched=-1.;Ys observe(Yv,Za Xp Yb dif=0,add=0,dist=0 Qb Ja=Xy,v=k==Hw?N:Z2[Wz;Zt&Qo=known[u][v/64],h=W8(v&63);dif+=v!=Q5[u];add+=!(Qo&h);Qo|=h;dist+=Yz 12,abs(place[u]-k));place[u]=k;Q5[u]=v;Vc++periods==1)Zd;Za z=dif+.03*N;turn+=.2*(Za(dif)/N-turn);nov+=.2*(add/z-nov)Vm movement=V4 dist/(9.*z)-(1.23-.46*Xp),-.55,.55);response=exp(0.5625*movement)Vm detect=nov;if(switched<0&&Xp<origin&&Xp>=.18&&detect<0.07){switched=Xp;origin=Xp;}}}Ku;Yq Pivot{Zc mode=1,extent=12,outer=5;Zc every=2048,bias=5;Za heat=.35,Xw=.28;Yq Option{ll Xa;Za We;Zc cut,K1,risk,Xo;};Yq List{Option a[16]Xb n,edge;Ys put(Option q Yb j=n++;Y3 j&&a[j-1].We<q.We)a[j]=a[j-1],--j;a[j]=q;}};Yq Pick{V8 m;Zc mid=0,Xo=0;Za Xi=0,We=0;};Vf jitter(Za amp,Zv seed,Zc u,W1 amp*shock[((seed^Zv(u*509+v))*0x9e3779b9u)Hu];}Yt choose(Yv,Zh Zn&w,Zc h,Ul,Za Jl,Za scatter,Zv seed,Pick&ans){List X0[41],Xf[41]Xb sizes[2]={};Vh Wg=Yi*Kd;Zh Yt clean=Qsum+s.G>=1.;V9 f=Z2[h-1],t=Z2[h];Zv base=Zl[f][t]Vn X1=0;X1<2;X1++Yb n=X1?N-h:h;Z5 groups=X1?Xf:X0;Zb Q6=0;Q6<=Yz n-1,extent);Q6++Yb i=X1?h+Q6:h-Q6;Zc u=X1?Uf]:Uf-1]Zp Wy(u,h-1+X1)>8||(!Q6&&mode==2))Zf Z5&q=groups[sizes[X1]];q.n=0;q.edge=u Zp!Q6)q.put({0,0,h,0,0,0});Y4 Zb Wp=1;Wp<=
Yz n-Q6,outer);Wp++Yb c=X1?i+Wp:i-Wp;V8 m;V0=X1?h:c;Qt=i;Vz=(X1?c:h)-1 Zp!Y0,m))Xh Zc Xo=w.Vk(s,m,w.Vw(m),[]Wj{Yc})Zp Xo==w.X5 Xt p=c?Z2[c-1]:N,d=c<N?Z2[c]:N;Zv old=Zl[p][d]+Zl[Uf-1]][Uf]];Zv fresh=X1?Zl[p][t]+Zl[Uf-1]][d]:Zl[p][Uf]]+Zl[f][d]Xb g=Zc(fresh&Xl-Zc(old&Xl,r=Zc(fresh Jg-Zc(old Jg;ll money=(Yn[Jq]-Yn[i])*(Yw[i]-Yw[V0])-(Yw[Jq]-Yw[i])*(Yn[i]-Yn[V0]);q.put({money,g*Wg-r*Kl-money*Z1*Xv-Xo*Zw,c,g,r,Xo});Vc q.n)++sizes[X1];}}Y9<sizes[0];a++)Zb Hm<sizes[1];b++Hx&x=X0[a];Z5&y=Xf[b]Xb u=x.edge,v=y.edge Zp(u==f&&v==t)||(mode==3&&u!=f&&v!=t))Zf Zv e=Zl[Wb Xb g=Zc(e&Xl-Zc(base&Xl,r=Zc(e Jg-Zc(base Jg Vm center=g*Wg-r*Kl+Jl;Za noise=jitter(scatter,seed,Qg Vm Qx-1.e-12;Ya<x.n;i++Hx&l=x.a[i]Zp clean&&l.We+y.a[0].We<cutoff)Xh Y8<y.n;j++Hx&z=y.a[j]Zp clean&&l.We+z.We<cutoff)Xh V8 m;V0=l.cut;Vz=z.cut-1;Qt=Kh+1;m.j=Vy;Jb=g+l.K1+z.K1;Jd=r+l.risk+z.risk;Kg=l.Xa+z.Xa;Zc Xo=l.Xo+z.Xo;Za d=Ub,1,Z1)-Zw*Xo;if(d+Jl<=0 Uv Va=d+Jl+noise;if(Va>ans.We)ans={m,h,Xo,d,Va},Qx-1.e-12;}}}Zd ans.mid!=0;}Yd apply(Kr,Zh Pick&ans Hx&m=ans.m;Zc h=ans.mid;Z5 b=Z2.Yl Zp Qt<h)rotate(b+V0,b+Qt,b+h)Zp m.j>h)rotate(b+h,b+m.j,b+Jq);s.W3(V0,Vz);s.W2;w.update(s,m,ans.Xo);}Yt drive(Kr,RNG&r,Za Ut,Ul Yb h=1+Ux(Hw)Zp Wr&&Ux(8)<bias)h=Yz Hw,Yh[BADA[Ux(Wr)]]+1);Pick a;Zv seed=J9 Zp!choose(s,w,h,Z1,Zw,coins[seed&4095]/Ut,heat/Ut,seed,a))Yc apply(s,w,a)Zp!w.Va)Ym Yp}};Yd refreshValues(Yv){Y9<N;++a){BESTV[a]=-1e9;Zb c:X4[a])BESTV[a]=Xj BESTV[a],sv(a,c)*Yi Uq(a,c)-gammaX*bid[c]);}}Yd mirror(Kr,Zv Zr){Kt=!Kt;Qd(O,PIN);Qd(Wm,succ);Qd(ANC_BS,DESC_BS);reverse(topo.Yl,topo.Qi);Vx Yb l=lo[i];lo[i]=Hw-hi[i];hi[i]=Hw-l;data0[i]={Zc(O[i]),Zc(PIN[i]),X3(lo[i]),X3(hi[i])};Qd(res[i],bid[i]);xc[i]=0;Y8<i;j++){Qd(SR[i*N+j],SR[j*N+i]);Qd(merit[Wk,merit[j][i]);Qd(tax[Wk,tax[j][i]);Qd(Xc[Wk,Xc[j][i]);Qd(dead[Wk,dead[j][i]);}}Zb t=0;t<Qj;t++Yb a Z4;U9(a,N,-1);Yf Yb Qw[t]Zp v>=0)a[v]=u;}Ye Y2.Yr[u][t]=a[u];}Y2.indexRows();Z5 flip=[&](Zo&x){reverse(x.p.Yl,x.p.Qi);x.W3(0,Hw);};Qd(V2,Ui)Zp U6.Hz){Survival tmp{};tmp.Hz=U6.Hz;U9(tmp.Xz,N,-1)Ks Yb b=U6.Xz[a]Zp b>=0)tmp.Xz[b]=a,tmp.n[b]=U6.n[a];}U6=tmp;Vc Ku.periods Yb old Z4;U9(old,N,N)Ks){old[Ku.Q5[a]]=a;Ku.place[a]=Hw-Ku.place[a];}copy_n(old,N,Ku.Q5)Ks){Ku.known[a][N/64]&=~(W8(N%64))Vn Hm<a;b++Hx&x=Ku.known[a][b/64];Z5&y=Ku.known[b][a/64]Zp((x>>(b%64))^(y>>(a%64)))&1)x^=W8(b%64),y^=W8(a%64);}}}flip(s);flip(Kz);w.Wu s)Qb)w.Y5[Wz=w.Y5[k]+w.D[k];Ya<He;i++)reverse(net.p[i],net.p[i]+N)Xb lower Z4,upper Z4;Yf Yb a=J8,b=Qf Vn v:Wm[u])a=Xj a,Vy+1);Vj[u])b=Yz b,Vy-1);lower[u]=a;upper[u]=b;}Vh local=.47,dis=.65,Xa=.72;Ye V7(Xc[Wb>-100. Yb i=Kh,j=Vy;Z5 penalty=Vd a,Zc k,Zc d Yb Qn=k-(d<k)Vm charge=Za((Yn[k]-Yn[d])*PIN[a]-(Yw[k]-Yw[d])*O[a])*Xv;Zc Jj=Xj 0,Xj lower[a]-Qn,Qn-upper[a]));Zd Xa*V4 charge,-.4*scal,2.*scal)+dis*scal*Yz 1.,.24*Jj);}Vm fee=Yz penalty(u,j,i),penalty(v,i+1,j));Xc[Wb=sv(Qg*Yi-.002*rv(Qg-.075*tax[Wb-local*(fee+scal*.55*abs(i-j)/N);}Jh;Ju;}Ze V3 archEvery=32,archLen=5;Ze constexpr Za archStart=.29,archHeat=1.3;J4 arch(Kr,RNG&r,Za Ut,Ul Ja=Ux(N)Zp Wr&&Ux(3)==0)u=BADA[Ux(Wr)]Xb v=tableQ[u][Ux(32)]Vo;if(Ux(3)==0&&nr[u]){v=u;u=invQ[v][Ux(Yz nr[v],5))]Wn b=Kh+1,c=Vy Zp b+2>c)Yc Zc l=Yz b,1+Ux(archLen)),q=Yz N-c,1+Ux(archLen))Zp Ux(2))l=Ui[u]Zp Ux(2))q=V2[v]Xb a=b-l,d=c+q;if(a<0||d>N)Yc Zc lo0=Xj{b+1,J8-4,V5-5}),hi0=Yz{c-1,Qf+6,Vu+5})Zp hi0<lo0)Yc ll L=Um,R=Yn[d]-Yn[c],P=Ur,Q=Yw[d]-Yw[c]Xb V6[d-1],i=a?Z2[a-1]:N,j=d==N?N:Z2[d],f=Z2[b],t=Z2[c-1];Zv add=Zl[i][
f]+Zl[t][j]+Zl[Wb;Zv sub=Zl[i][x]+Zl[u][f]+Zl[t][v]+Zl[y][j]Vm temp=archHeat/Ut;Za Zz=0;Pivot::Pick ans;Zb h=lo0;h<=hi0;h++Yb k=Z2[h-1],z=Z2[h];Zv A=add+Zl[k][x]+Zl[y][z],B0=sub+Zl[k][z];V8 m;V0=a;Qt=b;m.j=c;Vz=d-1;Jb=Zc(A&Xl-Zc(B0&Xl;Jd=Zc(A Jg-Zc(B0 Jg;Kg=(Yn[h]-Yn[b])*P-(Yw[h]-Yw[b])*L+(Yw[c]-Yw[h])*R-(Yn[c]-Yn[h])*Q;Za K0=coins[J9&4095]*temp;Za raw=Jb*Yi*Kd-Jd*2.e-6-Kg*Z1*Xv+K0;if(raw+Zw*w.Vw(m)<=Zz)Zf V8 p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;Z5 no=[]Wj{Yc}Xb X0=w.Vk(s,p,w.Vw(p),no)Zp X0==w.X5 Xt Xf=w.Vk(s,p2,w.Vw(p2),no)Zp Xf==w.X5 Uv Xo=Ub,1,Z1)+K0-Zw*(X0+Xf)Zp Xo<=Zz||!Y0,p)||!Y0,p2))Zf Zz=Xo;ans={m,h,X0+Xf,Xo,Xo};Vc!ans.mid)Yc Pivot::apply(s,w,ans)Zp!w.Va)Ym Yp}Yq Drift{Jz lag[32]Z4;Zc at=0;Za ema=-1;Za observe(Yv,Zc n,Za goal,Zc Kk,Za target,Za Q1 Yb different=0,index=at++%n;Vx Ja=Uf],v=Ue(i+1);different+=lag[index][u]!=v;lag[index][u]=v;Vc at<=n)Zd 1.;Za ratio=(different+.05*N)/(Kk+.05*N)Vm ref=(N*(1.-exp(-target*8192*n*.46/N))+.05*N)/(goal+.05*N)Vm rel=V4 ratio/ref,.35,2.5)Zp ema<0)ema=rel;ema+=.17*(rel-ema);Zd pow(ema,Q1);}}drift;Yd anneal(Zk,X6,Za Z0,Za heat=Uh,Za mu0=0.0 Y6 heat>.5&&N>=50)Ky(Ql+s.G));Vh curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;V9 mode=1,Yy=4,bias=6;Vh factor=2.09,initprice=0.71,pEnd=0.747;scan=2;term=.6;Za qq=1./QG_EST;Jk=29000/(qq*100+.002);U0){xc[i]=0;Y8<N;++j)merit[Wk=Zc(Jk*(qq*sv(i,j)-.002*rv(i,j)));}Jk*=Xv;Vh live=0.874,kept=1.4,rho=.27,Kw=.05;Za ema=-1;Zc hist Z4;Vx)hist[Uf]]=Ue(i+1);V9 chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Za&d:shock Qe u=(Zs(1048576)+.5)/1048576.;d=-log(-log(u));}weightR=.9;limitR=.5;pruneR=.7;scal=Un;layers=7;recovery=2.18;nextK=30;stepK=5;origin=.34;Vh grantW=0.76,gateW=1,radiusW=1.5;V9 freq=8;caution=.6;timeoutR=17;Vh lose=2.52;invK=stepK;if(invK&&N>=50)Up Vm Xp=0;Vh ramp=lose*1.875,pivot=.018;V9 liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Ya<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP=5;conf=1.5;Q2=.06;rent=.05;Zh Yt adapt=N>=20,Xq=heat>0.5;if(Xq){Qj=Y2.slot=0;U9(V2,N,1);U9(Ui,N,1);}Za Ve=0.001+38.0*Yz 0.01,Yi)Vm T0=adapt?Ve*(Xq?0.38:0.135):heat*estimateT0(s,X9,1)Vm Tend=adapt?Ve*0.055:T0*1e-4;Za Ut=Uh/T0,adj=0.0;long Xz=0;Za Xw=Zu,invDur=Uh/Xj 1e-9,Z0-Xw);Ym long Uu=0,X7=0;Zn Qq;Zo peak;Za K3=-Z8;Zc arcs=0 Zj Zh Z5&Qo:succ)arcs+=Zc(Qo Yk);Zh Zv Zr=N<50?0u:(4*arcs<N?6:13);V9 fq=15-mode;if(Zr)initQ(Zr);Yt soft=Hf&&H1<=B;if(soft){U9(Qq.U4,N,4);Qq.Wu s);Qq.U3=Ha Ye if(J8||Qf!=Hw)Qq.U3=Zq}Za control=Uh;Zc Wh=0;Vh extra=(Hf)?initialExtraPrice(s):0.0;Za Zw=0.0,Z1=Uh;Z5 closeWindows=[&](){soft=false Zp!Hg)Zd;Z5 p=Qz(Z2)Zp X2(p)&&Us<=B)s.Wu p);Y4 s=Kz;Hg=0;Ym}Vm nextMerge=.625;Za reflect=.45;constexpr Za sens=.92,goalTune=1.1,startLag=.28;V3 tau=15;Ze Pivot dual;RNG pivotRng(X9.s^0xabb195c18ULL)Zj;;X7++Y6(X7&255)==0 Qe t=Zu;tick=1+timeoutR+Zc(X7>>10)Zp t>Z0)Xh Za Ud=(t-Xw)*invDur;Xp=Ud;if(soft&&Ud>=reflect&&Ud<.956&&!(X7&16383)){reflect+=.25;mirror(s,Qq,Zr);K3=-1e20;Z5 invert=[](Z5 Qo Yb Q5 Z4;U9(Q5,N,-1);Vx)if(Qo[i]>=0)Q5[Qo[i]]=i;copy_n(Q5,N,Qo);};invert(hist);Yj<Yz tau,drift.at);k++)invert(drift.lag[k]);Vc soft&&Ud>=archStart&&!(X7&(archEvery-1)))Y8<Xj 1,256/archEvery);j++)Uu+=arch(s,Qq,X9,Ut,Z1,Zw)Zp soft&&dual.mode&&Ud>=dual.Xw&&Ud<.982&&!(X7&(dual.every-1))&&dual.drive(s,Qq,pivotRng,Ut,Z1,Zw))++Uu;if(Hf&&Ud>=.08+U6.Hz*.15)U6.update(s)Zp Hf&&!(X7&16383))Ku.observe(s,Ud)Zp Hf Y6!He&&Ud>=net.Yr){Ky(Yi);Jh;}net.save
(s,Ud);Vc Hf&&Ud>=nextMerge&&Ud<.975&&!Uz){nextMerge+=.085;Zo b=Kz;Za f=U2;net.solve(b,Z0,Xj 0,He-960))Zp U2>f+Wc&&U2-s.F()+Zw*Hg>(Z1-1)*(Kz.Xa-H1)*Xv){s=Kz;if(soft){Hg=0;Qq.Wu s);}}Vc N>=20&&(X7&16383)==0 Y6!X7||(X7&Vb==0)Ju;Vc Zr Y6(X7&8191)==0)updateCoalitions(s,X9)Zp Xq&&(X7&4095)==0 Qe f=s.F()Zp f>K3){peak=s;K3=f;Vc(X7&Vb==0){Y2.save(peak);K3=-Z8;}Vc(X7&511)==0 Ja=Jc X7>>8)%N);rerank(s,u);rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,Zr);fillQ((u+1)%N,Zr);Vc Xq)Z1=Uh+initprice*extra*Xj 0.0,Uh-Ud/pEnd);Vi mu0>0.0)Z1=Uh+mu0*Xj 0.0,Uh-1.2*Ud);Vc soft Qe u=Ud/stopsoft;if(u>=Uh)closeWindows();Y4{if(X7&&!Hg)++Wh;if(X7&&(X7&8191)==0){control=V4 control*exp(.10*(CH*.18-Wh/32.0)),.04,4.0);Wh=0 Zp!Qq.U3&&(X7 Vo)==0)Qq.adjust(s);}Zw=Ve*.075*.25*control*pow(2.0/.075,u*u);}Vc adapt&&X7&&(X7&8191)==0 Qe rate=(Uu-Xz)/8192.0;Za decay=Zr&&Xq?fade:0.01;Za target=factor*(Zr?1.2:Uh)*(Xq?0.019:0.003)*pow(decay,Ud*(1+curve*(1-Ud))*cooldown)Xb changes=0;Vx Yb&h=hist[Uf]],v=Ue(i+1);changes+=h!=v;h=v;}Za goal=N*(1-exp(-kept*target*8192/N))Vm ratio=changes/(goal+.02)Zp Hf){ratio*=Ku.response;if(Ud>=startLag)ratio*=goalTune*drift.observe(s,tau,goal,changes,target,sens);Vc ema<0)ema=ratio;ema+=(ratio-ema)*rho;Za step=V4-Kw*log(.025+live*ema+(1-live)*rate/(target+1e-6)),-.06,.06);adj=V4 adj+step,-1.8,Uh);Xz=Uu;}Ut=Uh/(T0*pow(Tend/T0,Ud)*exp(adj));}extension=recovery/Ut;V8 m;Za Wf=-1;if(Zr&&X7%GRate==0 Y6!heatBath(Jt,Ut,Z1,soft?Zw:0,Wf))Zf}Vi Zr&&(X9.s>>60)<(Zv)mode Y6!((X9.s&7)?braid(Jt,Yy,bias):four(Jt,Yy,bias)))Zf}Vi Zr&&Jc X9.s>>60))<mode+fq Y6 Wj(X9.s>>48&15)<chance Y6!fan(Jt,Ut,Z1,Zw*Yz 10,Hg),Wf))Zf}Vi!quick(Jt))Zf}Vi!propose(Jt,Zr)Uv d=Ub,1,Z1)Zp soft Yb old=Qq.Vw(m)Zp!Xm Hx rateLink=Js Y6 i<0||j>=N)Zd;Zc u=Uf],v=Z2[j];Z5&n=statAt(attempts,Qg,&p=statAt(evidence,Qg Zp n>=32)n*=.5f,p*=.5f;n++;p+=V4.6+d*Ut*.18,-.4,1.3);}Zp!(X7&3)){rateLink(V0-1,Qt);rateLink(Vz,V0);rateLink(Qt-1,Jq);}}Za Jl=Ht;Z5 rescue=[&](Za bump Y6 Xm||Xp<pivot)Zd;Za grant=Jl*(lose+Xp*Xp*ramp)Zp Xp>=origin+.01&&d+grant<=bump&&Jc X9.s>>34)&15)<freq Y6 d+grant+radiusW*scal<=bump)Zd;Z5 loss=[&]Y1{if(a<0||b>=N)Zd 0.;Zc V6[b]H4;Zd res[x]+bid[y]-(e&Xl*Kd*Yi+(e Jg*Kl;}Vm opt=Xj{loss(V0-1,Qt),loss(Vz,V0),loss(Qt-1,Jq)});grant=gateW*grant+grantW*opt;Vc d+grant>bump&&Y0,m)){W4=Xp>=origin?layers:0;if(chainStep(s,Qq,m,d+Jl,Z1,Zw,W4)){++Uu Zp!Hg)Ym}}}Zp d+Jl+Zw*old<=0){rescue(0);Zf}Z5 U5=Vd x){Zd d+Jl<=Zw*x;}Xb Xo=Qq.Vk(s,m,old,U5)Zp Xo==Zn::X5||U5(Xo)Y6!Xm&&Xp>=pivot Yb z0=Z2[V0],z1=Z2[Qt]Xb pay=Qq.U3?0:Qq.Xc[V0]*Qq.Xd(z0,V0+Jq-Qt)+Qq.Xc[Qt]*Qq.Xd(z1,V0);rescue(Zw*(pay-old));}Zf Vc!(Xm==2?fourPrec(W0:Xm?Kx(W0:Y0,m))Y6!Xm&&Zc(X9.s>>50&15)<liftR&&lift(s,m,Qq,Jl,Z1,Zw,X9)){Uu++Zp!Hg)Ym}Zf Vc!Xm)turn(s,Qq,m,Xo);Y4{Vp;Qq.update(s,m,Xo);}}Y4{if(d<0&&d+(Ht)<=0)Zf if(!Q3(W0)Zf Vp;}Uu++Zp!Hg&&(d>0||soft||Z1!=Uh)&&H1<=B)Ym}closeWindows();Ym Wr=0;}Ze uint16_t J0 J6;Vg Vl=0;Yd buildNetEdges(Y6!He){Vl=0;Zd;}U0)memset(J0[i],0,sizeof(uint16_t)*N)Vn r=0;r<He;++r){Zh X3*Qo=net.p[r];Yj+1<Hi)J0[Qo[k]][Qo[Wz]++;}Vl=He;}Z6 Za J1 Y1{if(a<0||b<0||a>=N||b>=N||!Vl)Zd 0.0;Zd Yz Uh,Za(J0[a][b])/Vl);}Yq Band{using U64=Zt;Yq Kf{U64 a,b;Kf operator&(Kf x)J7{a&x.a,b&x.b};}Kf operator|(Kf x)J7{a|x.a,b|x.b};}Ys mark(Zc k){(k<64?a:b)|=W8(k&63);}Ys del(Zc k){(k<64?a:b)&=~(W8(k&63))Wn Wt()J7 a?Xn(a):64+Xn(b)Wn pop(Y6 a Yb i=Xn(a);a&=a-1;Zd i Wn i=Xn(b)+64;b&=b-1;Zd i;}Yt has(Zc k)J7((k<64?a:b)>>(k&63))&1 Wn Yu()J7 __builtin_popcountll
(a)+__builtin_popcountll(b);}operator Yt()J7 a||b;}};Ze Kf Y5(Zc i){Zd{i<64?(W8 i)-1:Hb,i<=64?0ULL:(W8(i-64))-1};}Ze V3 M=128,H=1<<16,W=1024,K=24;Yq Job{Zc at,to,early,late,Q4,Xz,Wp,Z0;ll o,p;Kf Wm,pref;};Yq Line{Kf rem,due;Zc tm,Xz;Zv hash;Za Xi;};Yq Ed{Za raw,f;Zv code;Zc src;Jz J2;};Yq Back{Jz father,J2;}Xb Yy=244,degree=15,Jm=112,cap=6;Za W5=1.;Za fee=0.188,noise=.044,alpha0=.24,disp=.12;Zc cutbin[W*(K+8)]Vm margin=.11,bins=126;Za noise0[4096]Vm wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Z4={}Xb tries=5,land=2;Za breadth=1.04,capRange=.6,wide=1.4;Hl>select(Yv,X6 Yb n=Yz{N,126,Jm/2+Zs(Jm)})Zp Qa>=chance Yb Xw=Zs(N-n+1)Zp Zs(5)==0)Xw=Zs(2)?0:N-n;U9(brk,N,1);Zd{Xw,Xw+n}Wn Yu=Yz land,(n+10)/11)Vm K4=Un,cash Z4,Ke Z4;Zc Km Z4,center[2]Xb X0=N,Xf=0;Zb i=1;i<N;i++Yb a=Uf-1],b=Uf]Vm ev=sv(Qk*Yi-.002*rv(Qk;cash[i]=(ev-grip*(res[a]+bid[b]))/K4+mix*(Vl?J1(Qk:U6.strength(Qk);Km[i-1]=i;}cash[0]=.5;Za g=1.e6;Zc Wt=Zs(N),Xu=Zs(N)Vn r=0;r<tries;r++Yb i=1+Zs(Hw),a=Uf-1]Xb num=Yz Jx[a],14)Zp!num Xt u=X4[a][Zs(num)]Xb j=Kh Zp!j||abs(j-i)<n/6||abs(j-i)>capRange*N Uv b=cash[i]+cash[j]+(res[a]+bid[u]-sv(a,u)*Yi+.002*rv(a,u))/K4;if(b<g)Wt=i,Xu=j,g=b;}center[0]=Wt;center[1]=Xu;Za fuzz=wobble*(.5+Qa)Vm w=wide*Yz N,Xj n,Zc(n*(1+Qa))))Vn i=1;i<N;++i Yb d=N;Y8<Yu;j++)d=Yz d,abs(i-center[j]))Vm z=(d*Yu-.42*n)/w;Za near=z;Ke[i]=near+breadth*cash[i]-fuzz*shock[X8 Vo];brk[i-1]=0;}Jy(Km,Km+n-1,Km+Hw,[&]Y1{Zd Ke[a]<Ke[b];});Yj<n-1;k++Yb i=Km[k];X0=Yz i,X0);Xf=Xj i,Xf);brk[i-1]=1;}X0=Xj 0,X0-1);Xf=Yz N,Xf+1)Zp X0<n/6)X0=0;if(N-Xf<n/6)Xf=N;Zd{X0,Xf}Wn K5=0,tab[H]={},loc[H],own Z4,Q7[M],Uj;Zv We[M]Vm Xi[M][M],share[M],Q2[M],Wg,K4;ll po[M],pp[M]Xb pi[M];Job J2[M];Ed pool[W*(K+8)];Line Xx[W],after[W];Back route[M][W];Band(){RNG gen(212733)Zj Z5&x:We)x=gen.Yr();}Za w Y1 Zh{Zi e=Zl[a][b];Zd(e&Xl*Wg-(e Jg*Kl;}Ys prepare(Yv,X6,Zc l,Zc r,Yt rev){K4=Un;Wg=Yi*Kd;Zc m=0;U9(own,N,-1)Vn i=l;i<r;Yb j=i+1;Y3 j<r&&!brk[j-1])++j;Job&z=J2[m++];z.at=i;z.to=j;i=j;}Uj=m;if(rev)reverse(J2,J2+m);po[0]=pp[0]=pi[0]=0;Ya<m;i++Hx&z=J2[i]Xb a=z.at,b=z.to;Zc low=0,K3=N;Wl Ja=Xy;own[u]=i;low=Xj low,J8-k+a);K3=Yz K3,Qf-k+a);}z.Wp=b-a;z.early=rev?r-K3-z.Wp:low-l;z.late=rev?r-low-z.Wp:K3-l;z.o=Um;z.p=Ur Zp rev)Qd(z.o,z.p);z.Q4=Z2[rev?b-1:a];z.Xz=Z2[rev?a:b-1];po[i+1]=po[i]+z.o;pp[i+1]=pp[i]+z.p;pi[i+1]=pi[i]+z.Wp;Q7[i]=i;}sort(Q7,Q7+m,Js){Zd J2[i].late<J2[j].late;});Ya<m;i++)J2[Q7[i]].Z0=i;Zc Vw=l?Z2[l-1]:N,Yr=r<N?Z2[r]:N;J2[m].Xz=rev?Yr:Vw;J2[m].Q4=rev?Vw:Yr;Z5 arc=[&]Y1{Zd rev?w(b,a):w(Qk;};Y9<=m;a++Ja=J2[a].Xz,b=a==m?0:a+1,v=J2[b].Q4;Za z=arc(Qg;Q2[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(rev?bid[u]-res[v]:res[u]-bid[v]))+alpha0*(rev?bid[u]:res[u]));}Ya<=m;i++){Job&d=J2[i];d.pref={};d.Wm={}Zp i<m)Vs=d.at;k<d.to;k++H0=Xy Vn a:(rev?succ[v]:Wm[v])Hv own[a]>=0&&own[a]!=i)d.Wm.mark(own[a]);}Za Qc[K]Xb nn=0,ind[K]Xb k=i==m?0:i+1;Y8<=m;j++Qe Vk=arc(d.Xz,J2[j].Q4)-Q2[j]+share[j?j-1:m]-share[i];Xi[Wk=Vk/K4;if(Vl&&j!=m&&j!=i&&j!=k Qe ns=rev?J1(J2[j].Q4,d.Xz):J1(d.Xz,J2[j].Q4)Zp ns>0.01)Vk+=0.12*K4*ns;Vc j==m||j==i||j==k Uv z=Vk-disp*K4*(.014*abs(pi[k]-pi[j])+.2*Yz 4,Xj{0,J2[j].early-pi[k],pi[k]-J2[j].late})))Zp nn==degree&&Qc[nn-1]>=z Xt t=Yz nn,degree-1);Y3 t&&Qc[t-1]<z)Qc[t]=Qc[t-1],ind[t]=ind[t-1],--t;Qc[t]=z;ind[t]=j;nn=Yz nn+1,degree);}Y8<nn;j++)d.pref.mark(ind[j]);}}Ys scan(Zk,X6,Zc l,Zc r,Yt rev,Za stop){prepare(s,X9,l,r,rev)Xb m=Uj;Line*x=Xx,*y=after;x[0]={Y5(m),Y5(m),0,m,0,0}Xb n=1,Zz=-1,ix
=0;Za K3=1.e-12,low=-1.;Zc owner=0,id0=-1;Za ev=fee*K4*(.4+1.2*Qa),eta=noise*K4*1.7*Qa Vm inv=W5*Xv/K4;ev/=K4;eta/=K4;Ya<4096;i++)noise0[i]=eta*shock[X8 Vo];Yj<m&&n;k++Y6!(k&3)&&Zu>stop)Xh Zc num=0;K5++Xb counts[256]={}Vm floor=low-margin;Kf suffix={~Y5(k+1).a&Y5(m).a,~Y5(k+1).b&Y5(m).b};Y8<n;j++Hx&t=x[j];Kf a=t.rem;Zc w=Q7[t.due.Wt()],expires=J2[w].late,at=t.tm;if(expires<at Xt v=t.Xz;Kf heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Xb gaps=heads.Yu();Kf Kn=(heads|J2[v].pref)&a;Zc base=heads.Wt()Zp base+1<m&&a.has(base+1))Kn.mark(base+1)Zp expires==at)Kn={},Kn.mark(w);Y3 Kn Yb i=Kn.pop();Z5&z=J2[i]Zp z.early>at||z.late<at||(i!=w&&expires<at+z.Wp)||(z.Wm&a)Xt g=gaps+Zc(i&&a.has(i-1))+Zc(a.has(i+1))-1;if(g>cap)Zf ll C=0;if(i!=base){Kf b=a&Y5(i);Y3 b Ja=b.Wt()Xb e;if(u<64){U64 Qy=(~b.a)&(Hb<<u)Zp Qy){e=Xn(Qy);b.a&=(Hb<<e);}Y4{e=64;b.a=0;}}Y4{U64 Qy=(~b.b)&(Hb<<(u-64));e=64+Xn(Qy);b.b&=(Hb<<(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Za d=t.Xi+Xi[v][i]-C*inv;Kf tail=a;tail.del(i)Zp tail.a==suffix.a&&tail.b==suffix.b Qe Xa=d+Xi[i][Wz Zp Xa>K3)K3=Xa,Zz=k,owner=j,id0=i;}Zv h=t.hash^We[i]Xb b=(h+We[i]*13585u)Hu;Za fit=d-ev*g+noise0[X8&4095]Zp fit<floor&&n>Yy/2&&h!=0 Xt e;if(tab[b]==K5&&pool[loc[b]].code==h&&pool[loc[b]].J2==i){e=loc[b]Zp d<=pool[e].raw)Zf counts[cutbin[e]]--;}Y4 tab[b]=K5,loc[b]=e=num++Xb bin=84+Zc(V4(fit-low)*bins,-84.,171.));counts[bin]++;cutbin[e]=bin;pool[e]={d,fit,h,j,(Jz)i};}}Zc cap=Yy,K6=255;Y3 K6>0&&cap>counts[K6])cap-=counts[K6--]Zp num>=Yy)low+=(K6-84)/bins;Y4 low=Xj-2.5,low-.2);n=0;Y9<num&&n<Yy;a++Yb b=cutbin[a]Zp b<K6||(b==K6&&--cap<0)Xt j=n++;Z5&c=pool[a]Xb i=c.J2;Z5&z=J2[i];Z5&t=y[j];t=x[c.src];route[k][j]={(Jz)c.src,(Jz)i};t.Xi=c.raw;t.rem.del(i);t.due.del(z.Z0);t.tm+=z.Wp;t.Xz=i;t.hash=c.code;}Qd(x,y);Vc Zz>=0 Yb ids[M];ids[Zz]=id0;ix=owner;Vs=Zz-1;k>=0;k--Hx z=route[k][ix];ids[k]=z.J2;ix=z.father;}Z5 p=Z2;Zc a=rev?r-pi[Zz+1]:l;Yj<=Zz;k++Hx&z=J2[ids[rev?Zz-k:k]]Vn j=z.at;j<z.to;j++)p[a++]=Z2[j];Vc!X2(p))Zd;if(Us>B)W5=Yz 32.,W5*1.35);Y4{W5=Xj 1.,W5*.91)Zp scoreF(p)>s.F()+1.e-12)s.Wu p),Ym}}}Ys apply(Zk,X6,Za stop){Y3 Zu<stop Hx[l,r]=select(s,X9)Xb a=r-l;scan(s,X9,l,l+a,Zs(2),stop);}}};Yd polish(Zk,Za Z0){Z7>firstSucc(N),lastPred(N);Yt K7=Ha Y3 K7&&Zu<Z0){K7=Zq Y9<N&&Zu<Z0;a++)Zb Wp=1;Wp<=4;Wp++)Zb dir=0;dir<2;dir++)Zb d=1;d<N;d++){V8 m;Xm=0;if(dir==0){V0=a;Qt=a+Wp;Vz=Qt+d-1;}Y4{Qt=a;Vz=a+Wp-1;V0=a-d;Vc V0<0||Vz>=N||Qt>Vz)Xh Wo Zp Ub,1)>Wc&&Q3(W0){Vp;K7=Ha}Vc Zu>=Z0)Xh U0 Yb fs=N,lp=-1;Vj[Uf]])fs=Yz fs,Vy)Vn u:Wm[Uf]])lp=Xj lp,Kh);firstSucc[i]=fs;lastPred[i]=lp;}Y9+2<N&&Zu<Z0;++a Yb x=Z2[a],cMax=Yz{Hw,hi[x],firstSucc[a]-1})Vn c=a+2;c<=cMax;++c Yb y=Z2[c]Zp lo[y]>a||lastPred[c]>=a)Zf V8 m{};Xm=1;V0=a;Qt=-1;Vz=c;deltaSwap(W0 Zp Ub,1)>Wc&&feasibleSwap(W0){Vp;K7=Ha Xh}}}}Ym}Yd Qh(Zo&W6,Qs&Wd){Zo W7;W7.Wu Wd);Yt improves=W6.Xa>B?W7.Xa<W6.Xa:W7.Xa<=B&&W7.F()>W6.F()+Wc;if(improves&&X2(Wd)){W6=std::move(W7);Yx(W6);}}Yd mergeChains(Zk,X6,Zc X0,Zc Xf,Za K8){Yq Chain{Z7>jobs,required;Zg<ll>U7{0};}Uk[2];Z7>color(N,-1),Qc(N,0)Xb X1=0;V9 run=1+Zs(6)Vn k=X0;k<Xf;Yb stop=Yz Xf,k+1+Zs(run))Zj;k<stop;++k H0=Xy;Chain&c=Uk[X1];color[v]=X1;c W9.Kq;Qc[v]=Zc(c W9 Yk);c.U7.Zm c.U7.Hc+Je);}X1^=1;Vc Uk[1]W9.Xr)Zd;Zb d=0;d<2;++d)Zb v:Uk[d]W9 Yb need=0;Vq)if(color[u]==1-d)need=Xj need,Qc[u]);Uk[d].required.Zm need);}V9 n0=Uk[0]W9 Yk,n1=Uk[1]W9 Yk,stride=2*(n1+1);Vh Xk=-1e100;Zg<Za>dp((n0+1)*stride,Xk);Zg<Zv char>Qr(dp Yk,0);V9 Vw=Ue(X0-
1),after=Ue(Xf);Vh gainWeight=Ql+s.G);Z5 arc=Vd u,W1 gainWeight*sv(Qg Uq(Qg;};dp[0]=dp[1]=0;Ya<=n0;++i)Y8<=n1;++j Yb U8=i*stride+2*j,k=X0+i+j;if(dp[U8]==Xk&&dp[U8+1]==Xk Xt prev0=i?Uk[0]W9[i-1]:Vw,prev1=j?Uk[1]W9[j-1]:Vw;ll ctx=L0+Yn[X0]+Uk[0].U7[i]+Uk[1].U7[j]Vn d=0;d<2;++d Yb h=d?j:i,other=d?i:j;Zh Chain&c=Uk[d]Zp h==Zc(c W9 Yk)||c.required[h]>other Xt v=c W9[h]Zp k<V5||k>Vu Uv f0=dp[U8]+arc(prev0,v),f1=dp[U8+1]+arc(prev1,v)Xb dest=d?U8+3:U8+stride;dp[dest]=Xj f0,f1)-K8*Za(ctx*Ua)/B;Qr[dest]=f1>f0;}}Zc i=n0,j=n1,off=i*stride+2*j;Zc d=dp[off+1]+arc(Uk[1]W9.Hc,after)>dp[off]+arc(Uk[0]W9.Hc,after);Z7>p=Z2;Vs=Xf-1;k>=X0;--k Yb Q5=Qr[i*stride+2*j+d];Hh=d?Uk[1]W9[--j]:Uk[0]W9[--i];d=Q5;}Qh(s,p);}Yd K9(Zk,X6,Zc Yy,Zc maxRun,Za K8,Za Z0){Yq Unit{Zc begin,end,earliest,latest;ll U7,Z1;};Zg<Unit>Uj;Z7>owner(N);Y9<N;Yb b=Yz N,a+1+Zs(maxRun));Unit u{a,b,0,N,Um,Ur}Vn h=a;h<b;++h H0=Z2[h];owner[v]=Uj Yk;u.earliest=Xj u.earliest,V5-(h-a));u.latest=Yz u.latest,Vu-(h-a));}Uj.Zm u);a=b;}V9 n=Uj Yk;Yy=Yz Yy,n);V9 masks=1<<(Yy-1),Jm=2*Yy,Ws=masks*Jm;Vh Xk=-1e100;Z7>needed(n*Yy,0)Vn Xx=0;Xx<n;++Xx)Zb t=0;t<Yy&&Xx+t<n;++t){Zh Unit&u=Uj[Xx+t]Vn h=u.begin;h<u.end;++h)Zb p:Wm[Z2[h]]Yb idx=owner[p]Zp idx>=Xx&&idx!=Xx+t)needed[Xx*Yy+t]|=1<<(idx-Xx);}}Vh Wg=Ql+s.G);Zg<Za>link(n*(4*Yy+1));Y9<n;++a)Zb b=Xj 0,a-2*Yy);b<Yz n,a+2*Yy+1);++b Yb x=Z2[Uj[a].end-1],y=Z2[Uj[b].begin];link[a*(4*Yy+1)+2*Yy+b-a]=Wg*sv(x,y)Uq(x,y);}Zg<Za>dp(Ws,Xk),Yr(Ws);Zg<Zv Jz>back((n+1)*Ws);Z7>Yu(masks),advance(1<<Yy)Vn m=1;m<masks;++m)Yu[m]=Yu[m>>1]+(m&1)Vn m=1;m<(1<<Yy);++m)advance[m]=(m&1)?1+advance[m>>1]:0;dp[Yy-1]=0;Zb Q8=0;Q8<n;++Q8 Y6(Q8&7)==0&&Zu>=Z0)Zd;fill(Yr.Yl,Yr.Qi,Xk)Vn m=0;m<masks;++m Yb Xx=Q8-Yu[m]Zp Xx<0||Xx>=n Xt Q9=m<<1;if(n-Xx<Yy&&(Q9>>(n-Xx))Xt Qn=Uj[Xx].begin;ll ctx=L0+Yn[Qn]Vn Qy=Q9;Qy;Qy&=Qy-1){Zh Z5&u=Uj[Xx+Uo(Qy)];Qn+=u.end-u.begin;ctx+=u.U7 Wn Jn=((1<<Yz Yy,n-Xx))-1)&~Q9 Zj;Jn;Jn&=Jn-1 Yb t=Uo(Jn),b=Xx+t Zp(needed[Xx*Yy+t]&~Q9)||Qn<Uj[b].earliest||Qn>Uj[b].latest Xt combined=Q9|(1<<t),Q6=advance[combined],dest=(combined>>(Q6+1))*Jm+Yy+t-Q6;Za Zz=Xk;Zc Q2=0;Zb z=0;z<Jm;++z Qe Ke=dp[m*Jm+z]Zp Ke==Xk Xt a=Xx+z-Yy;if(a>=0)Ke+=link[a*(4*Yy+1)+2*Yy+b-a]Zp Ke>Zz){Zz=Ke;Q2=m*Jm+z;}Vc Zz==Xk)Zf Zz-=K8*Za(ctx*Uj[b].Z1)/B;if(Zz>Yr[dest]){Yr[dest]=Zz;back[(Q8+1)*Ws+dest]=Q2;}}}dp.Qd(Yr)Wn z=max_element(dp.Yl,dp.Yl+Jm)-dp.Yl Zp dp[z]==Xk)Zd;Z7>p(N)Xb end=N;Zb Q8=n;Q8>0;--Q8 Yb Xx=Q8-Yu[z/Jm],idx=Xx+z%Jm-Yy;Zh Z5&u=Uj[idx];end-=u.end-u.begin;copy(Z2.Yl+u.begin,Z2.Yl+u.end,p.Yl+end);z=back[Q8*Ws+z];}Qh(s,p);}Yd exactBudget(Zk Y6 N>18||H1<=B)Zd;V9 size=1<<N;Zg<ll>ctx(size,L0),Zz(size,B+1);Zg<Zv char>Qr(size);Z7>need(N,0);Ww)Zb p:Wm[v])need[v]|=1<<p;Zz[0]=0;Zb Vr=0;Vr<size;++Vr Y6 Vr)ctx[Vr]=ctx[Vr&(Vr-1)]+O[Uo(Vr)]Zp Zz[Vr]>B Xt Qn=__builtin_popcount(Vr)Vn X0=(size-1)^Vr;X0;X0&=X0-1 H0=Uo(X0)Zp(need[v]&~Vr)||Qn<V5||Qn>Vu)Zf ll Xa=Zz[Vr]+ctx[Vr]*Ua+Je*POUT[v]Xb dest=Vr|(1<<v)Zp Xa<Zz[dest]){Zz[dest]=Xa;Qr[dest]=v;}}Vc Zz.Hc<=B){Z7>p(N)Xb Vr=size-1;Vs=Hw;k>=0;--k){Hh=Qr[Vr];Vr^=1<<Hh;}s.Wu p);Ym}}J4 smallSearch(Zk,Za Z0){Z7>Wd(N),need(N);Ww)Vq)need[v]|=1<<u;Zv visits=0;Yt stopped=Zq Z5 dfs=[&](Z5&&self,Zc k,Zc Vr,ll ctx,ll Xa,Za g,Za e)->Ys{if((++visits&4095)==0&&Zu>=Z0)stopped=Ha if(stopped||Xa>B)Zd;if(k==N Qe f=logq(g)-Za(Xa)/B-0.002*e;if(f>U2){s.Wu Wd);Ym}Zd;}Ww Hv!(Vr&(1<<v))&&Vu<k)Zd;Ww Y6(Vr&(1<<v))||(need[v]&~Vr)||V5>k Xt Xz=k?Wd[k-1]:-1;Wd[k]=v;self(self,k+1,Vr|(1<<v),ctx+Je,Xa
+Ua*ctx+POUT[v]*Je,g+sv(Xz,v),e+rv(Xz,v));}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;}Yd exactWindowDP(Zk,Za Z0 Y6 Zu>=Z0)Zd;Zg<Z7>>C(N+1);Zg<ll>forcedO(N+1,L0)Xb maxC=0;Yj<=Hi){Ww Y6 Vu<k)forcedO[k]+=Je;Vi V5<k&&Vu>=k)C[k].Kq;}maxC=Xj maxC,Wj C[k]Yk)Zp maxC>20)Zd;}Zg<Z7>>bitOf(N+1,Z7>(N,-1));Yj<=Hi)Zb Hm<Wj C[k]Yk;++b)Hk[C[k][b]]=b;Z5 solveLinear=[&](Za Wg,Za Z1)->Z7>{Yq St{Zi Vr;X3 Xz;Za Ke;Zc Qr;};Zg<Zg<pair<X3,X3>>>K2(N+1);Zg<Zg<St>>lay(2);lay[0].Zm{0u,-1,0.0,-1});V3 HSIZE=1<<20,MAX_ST=24000;Zg<Zt>hkey(HSIZE,Hb);Z7>hval(HSIZE,-1),touched;touched.reserve(16384);Yj<Hi Y6(k&7)==0&&Zu>=Z0)Zd{}Xb mustBitMask=0,Jo=-1;Z7>elig;Ww)if(V5<=k&&Vu>=k){elig.Kq Zp Vu==k Y6 Hk[v]>=0)mustBitMask|=1<<Hk[v];Y4 Jo=v;}}Zc szK=Wj C[k]Yk,nextBit[22]Vn Hm<szK;++b)nextBit[b]=bitOf[Wz[C[k][b]];Yq EI{Zc v,ob,nb;Zi preq;};Zg<EI>einf;Zb v:elig){Yt blk=Zq Zi preq=0;Vq Y6 Qf<k Xt bu=Hk[u]Zp bu>=0)preq|=1u<<bu;Y4{blk=Ha Xh}Vc!blk)einf.Zm{v,Hk[v],bitOf[Wz[v],preq});}Z5&curL=lay[k&1];Z5&Jp=lay[!(k&1)];Jp.clear()Vn Qn:touched){hkey[Qn]=Hb;hval[Qn]=-1;}touched.clear()Vn si=0;si<Wj curL Yk;++si){Zh St&st=curL[si];Zi missM=Kp mustBitMask&~st.Vr;Zc nMiss=__builtin_popcount(missM)+(Jo>=0?1:0)Zp nMiss>1)Zf ll ctx=forcedO[k];Zi mm=st.Vr,proj=0;Y3 mm Yb b=Uo(mm);mm&=mm-1;ctx+=O[C[k][b]]Xb nb=nextBit[b]Zp nb>=0)proj|=1u<<nb;}for(Zh Z5&ei:einf H0=ei.v;if(ei.ob>=0&&((st.Vr>>ei.ob)&1u))Zf if(nMiss==1 Y6 Jo>=0 Y6 v!=Jo)Zf}Vi ei.ob<0||!((missM>>ei.ob)&1u))Zf Vc(ei.preq&~st.Vr)!=0)Zf Zi nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Vm lk=st.Xz>=0?(Wg*sv(st.Xz,v)Uq(st.Xz,v)):0.0;Za nv=st.Ke+lk-Z1*Za(ctx*Ua+Je*POUT[v])*Xv;Zt We=((Zt)nm<<10)|(Zt)(v+1)Xb h=Jc We*0x9e3779b97f4a7c15ULL)>>(64-20));Y3 hkey[h]!=Hb&&hkey[h]!=We)h=(h+1)&(HSIZE-1)Zp hkey[h]==Hb){hkey[h]=We;hval[h]=Wj Jp Yk;touched.Zm h);Jp.Zm{nm,(X3)v,nv,si});}Y4{Zc ix=hval[h]Zp nv>Jp[ix].Ke){Jp[ix].Ke=nv;Jp[ix].Qr=si;}}}Vc Jp.Xr)Zd{}Zp Jp Yk>MAX_ST){Jy(Jp.Yl,Jp.Yl+MAX_ST,Jp.Qi,[](Zh St&a,Zh St&b){Zd a.Ke>b.Ke;});Jp.U1(MAX_ST);}K2[Wz.reserve(Jp Yk)Zj Z5&v:Jp)K2[Wz.emplace_back(v.Xz,v.Qr);}Z5&fin=lay[N&1]Zp fin.Xr)Zd{}Xb bi=0;Zb i=1;i<Wj fin Yk;++i)if(fin[i].Ke>fin[bi].Ke)bi=i;Z7>ord(N)Xb ci=bi;Vs=N;k>=1;--k){ord[k-1]=K2[k][ci].Wt;ci=K2[k][ci].Xu;}Zd ord;}Vm Z1=Uh;Zb it=0;it<5&&Zu<Z0;++it Qe Wg=Ql+(Uz?s.G:Kz.G));Z5 p=solveLinear(Wg,Z1)Zp p.Xr)Xh ll c=Us Vm prevBest=U2;Qh(s,p)Zp c>B)Z1=Yz 1e6,Z1*2.5+0.5);Vi Z1>Uh)Z1=Xj Uh,0.5*(Uh+Z1));Vi it>=1&&fabs(U2-prevBest)<Wc)Xh}}Zc main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Vh TL=atof(envs("ROUTE_TL","4.75"));RNG X9(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);readAll();N=Wj Xs;L0=Xs;B=Xs;Qv.U1(N);O.U1(N);PIN.U1(N);POUT.U1(N);Qsum=0;Vx){Qv[i]=readReal();O[i]=Xs;PIN[i]=Xs;POUT[i]=Xs;Qsum+=Qv[i];anchorCost+=PIN[i]*L0+O[i]*POUT[i];}SR.assign(Zx)N*N,0)Ka<Zx)N*N;i++)SR[i]=Yz readMilli(),100000u)Ka<Zx)N*N;i++)SR[i]|=Yz readMilli(),1000u)<<17;Zc M=Wj Xs;succ.Wx,{});Wm.Wx,{})Vn e=0;e<M;e++Ja=Wj Xs-1,v=Wj Xs-1;succ[u].Kq;Wm[v].Zm u);}lo.U1(N);hi.U1(N);Vx){lo[i]=Wj Xs-1;hi[i]=Wj Xs-1;}U=Qsum+100.0*(Hw);Xv=Uh/(Za)B;propagateWindows();Vx)data0[i]={Zc(O[i]),Zc(PIN[i]),X3(lo[i]),X3(hi[i])}Vm maxRowS=0 Ks Qe m=0;Zb Hm<N;b++)m=Xj m,sv(Qk);maxRowS+=m;}QG_EST=Xj Uh,Qsum+0.7*maxRowS);toll=.15;slotPrices();Ky(Uh/QG_EST);Uw;Zg<pair<string,Z7>>>Q0;Z7>edf=Ko[](Zc,W1 Vv(v);})Zp edf.Xr||!X2(edf)){V1 none(N,0);edf.clear();edfFrom(none,0,&edf);}Q0.Zm{"edf",edf})Zp
N>1)Q0.Zm{"sidney",Qz(sidneyOrder(Yz TL*0.14,Zu+0.55)))})Zp N>1)Q0.Zm{"nn",Ko[](Zc Xz,W1 Xz<0?1e-9*Vv(v):wEdge(Xz,v);})})Vm Qp=0;if(N>1&&N<=600)Q0.Zm{"cc",Qz(cycleCoverPath(Qp))})Zp N>10)jointSeeds(Q0,X9,TL*0.13);Zo Jf;Yt have=Zq Za bestSeedF=-Z8;ll Wa=numeric_limits<ll>::Xj)Zj Z5&[name,p]:Q0 Y6!X2(p))Zf ll c=Us Vm f=scoreF(p);Yt better=!have||(c<=B&&(Wa>B||f>bestSeedF))||(c>B&&Wa>B&&c<Wa)Zp better){Jf.Wu p);have=Ha bestSeedF=f;Wa=c;}Vc!have Y6!X2(edf))Zd 1;Jf.Wu edf);}Yx(Jf);Yt exact=N<=10&&smallSearch(Jf,TL*0.8)Zp N>=2&&!exact){exactBudget(Jf);exactWindowDP(Jf,Yz TL*0.25,Zu+0.45))Zp Jf.Xa>B){K9(Jf,X9,7,1,1e10,TL*0.2)Vn Ji=0;Ji<8&&Jf.Xa>B&&Zu<TL*0.18;++Ji)mergeChains(Jf,X9,0,N,1e6)Vn restart=0;Jf.Xa>B&&Zu<TL*0.96;++restart){Zo attempt=Jf;if(restart%3==1){Zh Z5&p=Q0[Zs(Q0 Yk)].Xu;if(X2(p))attempt.Wu p);}budgetPhase(attempt,X9,Yz TL*0.96,Zu+TL*0.065))Zp attempt.Xa<Jf.Xa)Jf=std::move(attempt)Zp Jf.Xa>B)K9(Jf,X9,7,1+Zs(5),1e10,TL*0.96);}}Yx(Jf);{Zc mobility=0;U0)mobility+=hi[i]-lo[i]Vm cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;anneal(Jf,X9,TL*(N<50?.962:cutoff),.7);Jf=Uz?Jf:Kz;if(N>=50&&!Uz Qe tm=Zu Zp He)net.solve(Jf,Yz TL*.945,tm+TL*0.05));buildNetEdges()Vm preBF=U2;Ze Band w;w.apply(Jf,X9,TL*.98)Zp He&&U2>preBF+Wc&&Zu<TL*.990){Jf=Kz;net.solve(Jf,Yz TL*.992,Zu+TL*0.015),Xj 0,He-960));}}}Zo s=Uz?Jf:Kz;polish(s,TL*0.994)Zp!Uz&&Zu<TL){s=Kz;polish(s,TL);}}Qs&out=Uz?Jf.p:Kz.p;string buf Qb){buf+=to_string(out[Kt?Hw-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;}
