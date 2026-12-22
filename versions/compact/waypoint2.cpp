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
#define Zr State
#define Zs ;if(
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
#define Yh s.pos
#define Yi .size()
#define Yj s.invQG
#define Yk [505]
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
#define Yz min(
#define Y0 count
#define Y1 precedenceBlock(s
#define Y2 (Zc a,Zc b)
#define Y3 next
#define Y4 else
#define Y5 prefix
#define Y6 while(IN[IP]>='0'&&IN[IP]<=
#define Y7 while(
#define Y8 ;Zc
#define Y9 sizeof(Zc)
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
#define Xu start
#define Xv front
#define Xw last
#define Xx left
#define Xy Z3[k]
#define Xz validOrder
#define X0 side
#define X1 fraction
#define X2 Zg Zc
#define X3 m.type
#define X4 Zb j=0;j
#define X5 int16_t
#define X6 preferred
#define X7 RNG&rng
#define X8 Zi Za
#define X9 rng.Y3()
#define Va rng
#define Vb total
#define Vc iters
#define Vd 131071)
#define Ve scale
#define Vf forbidden
#define Vg Ze Za
#define Vh ;Za
#define Vi Ze Zc
#define Vj Y4 if(
#define Vk }if(
#define Vl delta
#define Vm netEdgeTotal
#define Vn &65535
#define Vo applyMove(s,m)
#define Vp mask
#define Vq >>17)
#define Vr hi[v]
#define Vs smithRatio
#define Vt before
#define Vu lo[v]
#define Vv PIN[v]
#define Vw [&](Zc
#define Vx Zb Z5
#define Vy Yh[v]
#define Vz pred[v]
#define V0 1.0/Xh 1.0,Qsum+
#define V1 second
#define V2 fullCost(p)
#define V3 1.0
#define V4 slope
#define V5 Zi Zc
#define V6 Zf<char>
#define V7 -0.002*rv
#define V8 pred
#define V9 coalFwd
#define Ua Zb k
#define Ub constexpr Zc
#define Uc m.c
#define Ud x=Z3[a],y=Z3
#define Ue BEST.p.Xe
#define Uf Ya<N;i++
#define Ug Yy a=0;a<N;
#define Uh Move
#define Ui a=0;a
#define Uj deltaF(s,m
#define Uk (IN[IP++]-'0')
#define Ul clamp(
#define Um s.at
#define Un m.a
#define Uo Z3[i
#define Up considerRoute(s,p)
#define Uq dGi;s.Ei+=m.dEi;s.syncGE(
#define Ur coalBwd
#define Us units
#define Ut chain
#define Uu Za Zz,Za Z1
#define Uv Yn[b]-Yn[a]
#define Uw .001+38*Yz.01,Yj)
#define Ux frac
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
#define Wn Ua=a;k<b;k++
#define Wo deltaBlock(s,m)
#define Wp Vv+O[v]*POUT[v]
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
#define W4 Xa+=m.dC;s.Gi+=m.Uq)
#define W5 cur
#define W6 rebuild
#define W7 costPrice
#define W8 incumbent
#define W9 candidate
#define Qa 1ULL<<
#define Qb .jobs
#define Qc Va.uni()
#define Qd ;Yp<N;k++
#define Qe rank
#define Qf swap
#define Qg ){Za
#define Qh hi[u]
#define Qi end()
#define Qj memcpy
#define Qk coverBound
#define Ql parent
#define Qm __builtin_popcount
#define Qn Z9 u
#define Qo Zi Z7>
#define Qp win.Vb
#define Qq a,b)
#define Qr ;memmove(p
#define Qs val
#define Qt =0;Zb
#define Qu cutoff=Xh 0.,ans.Wh-noise)-center
#define Qw solveLinear(V4,Zz)Zs p.Xe)Xf ll c
#define Qx repairToward
#define Qy seeds
#define Qz row
#define Q0 alpha
#define Q1 prior
#define Q2 feasibleMove
#define Q3 freeAll
#define Q4 from
#define Q5 shift
#define Q6 dueOrder
#define Q7 layer
#define Q8 selected
#define Q9 m.dGi
#define Ja Zc((
#define Jb m.dEi
#define Jc Xi.Y0
#define Jd Yy Z5++v
#define Je u,v)
#define Jf need[v]
#define Jg solveLinear=[&](Za V4,Za Zz)->Z7
#define Jh >>19)
#define Ji prepareIncoming()
#define Jj edgeScale
#define Jk coin
#define Jl prevDepth
#define Jm span
#define Jn available
#define Jo mustFresh
#define Jp nxtL
#define Jq Z9 v
#define Jr makeCandidates()
#define Js Z3.data()
#define Jt s,Va,m
#define Ju Zp>=Zy)Zd
#define Jv refreshValues(s);refreshBad(s)
#define Jw v=0;Y6'9')v=v*10
#define Jx x=Z3[p1],y=Z3[p2
#define Jy Yg Xg=m.j,d=Uc+1
#define Jz bestV
#define J0 PREFN
#define J1 depth
#define J2 nth_element
#define J3 short
#define J4 netEdgeFreq
#define J5 netStrength
#define J6 job
#define J7 Ze Z7
#define J8 Zi Yg
#define J9 Vx++v
#define Ka Zi{Zd
#define Kb m.b
#define Kc lo[u]
#define Kd s,m)
#define Ke r.Y3()
#define Kf Zj Zx i=0;i
#define Kg ;Zi Zk M=0x1FFFFu;Q9=Ja n1&M)
#define Kh 56&15)<activeP&&na)u=active[(
#define Ki .001
Yq RNG{Zw s;explicit RNG(Zw x):s(x?x:88172645463325252ULL){}Zw Y3(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Za uni(){Zd(Y3()>>11)*(V3/9007199254740992.0)Wr Z2(Zc n){Zd Wm(((Y3()Wz*(Zw)(Zk)n)Wz;}};Ze Zi char*envs(Zi char*k,Zi char*d){Zi char*v=getenv(k);Zd v?v:d;}Ze V6 IN;Ze Zx IP=0;Yc readAll(){IN.U4(1<<22);Zx Wq=0 Zj;;Xb Wq==IN Yi)IN.U4(IN Yi*2);Zx r=fread(IN.data()+Wq,1,IN Yi-Wq,stdin)Zs r==0)Xf Wq+=r;}IN.U4(Wq);IN.Zn 0);}Yc skipWs(){Y7 IN[IP]&&(U1' '||U1'\n'||U1'\r'||U1'\t'||U1'\v'||U1'\f'))IP++;}Ze ll Xs{skipWs();ll Jw+Uk;Zd v;}Ze Zk readMilli(){skipWs();Zk Jw+(Zk)Uk;v*=1000;if(U1'.'){IP++;Zk Ve=100;Y6'9'){v+=Ve*(Zk)Uk;Ve/=10;}}Zd v;}Vg readReal(){skipWs()Vh Jw+Uk Zs U1'.'){IP++Vh f=0.1;Y6'9'){v+=Uk*f;f*=0.1;}}Zd v;}Vi N;Ze ll L0,B;Ze Zf<Za>Qv;Ze Zf<ll>O,PIN,POUT;Ze Zf<Zk>SR;Ze Zf<Z7>>succ,V8;J7>lo,hi;Vg Qsum,U;Z6 Zk sr Y2{Zd(a<0||b<0)?0u:SR[Zq)a*N+b];}Z6 Za sv Y2{Zd(a<0||b<0)?0.0:(Za)(SR[Zq)a*N+b]&0x1FFFFu)*0.001;}Z6 Za rv Y2{Zd(a<0||b<0)?0.0:(Za)(SR[Zq)a*N+b]Vq*0.001;}Z6 Za logq(Za G){Zd U==0?0.0:log(Xh Qsum+G,Wf));}Vg Xl=V3;Z6 Za dlogqFast(Za G,Za invQG,Za dG Xb U==0)Zd 0.0;if(invQG>V3||Qsum+G+dG<V3)Zd logq(G+dG)-logq(G)Vh x=dG*invQG;if(x>=0.05||x<=-0.05)Zd logq(G+dG)-logq(G);Zd x*(V3-x*(0.5-x*(V3/3.0-x*0.25)));}Z6 Za fastAccept(Za z Qg zc=z>-20.0?z:-20.0;zc=zc<0.0?zc:0.0;int32_t U5=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Qj(&r,&U5,sizeof r)Vh v=z>-20.0?(Za)r:0.0;Zd z>=0.0?V3:v;}Ze Yt mirrored;Ze ll anchorCost;Ze ll fullCost(Qo&p){ll ctx=0,c=anchorCost;Zb a:p){c+=PIN[a]*ctx;ctx+=O[a];}Zd c;}Yc fullGEi(Qo&p,ll&Gi,ll&Ei){Gi=Ei=0;Yp+1<N;k++){Zk v=SR[Zq)p[k]*N+p[W1];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Yc fullGE(Qo&p,Za&G,Za&E){ll Gi,Ei;fullGEi(p,Gi,Ei);G=(Za)Gi*0.001;E=(Za)Ei*0.001;}Vg scoreF(Qo&p Qg G,E;fullGE(p,G,E);Zd logq(G)-(Za)V2/(Za)B-0.002*E;}Ze Yt Xz(Qo&p Xb(Zc)p Yi!=N)Yb Z7>Ws(N,-1)Qd Xb p[k]<0||p[k]>=N||Ws[p[k]]!=-1)Yb Ws[p[k]]=k;}Yd{if(Ws[u]<Kc||Ws[u]>Qh)Yb Zb U2)if(Ws[u]>=Ws[v])Yb}Yv}Yq Data{Zc o,p;X5 e,l;};Ze Data data0 Yk;J7>topo;Vi ANC_W=0;Ze Zf<Zw>ANC_BS,DESC_BS;Wk isAnc Y2{Zd(ANC_BS[Zq)a*ANC_W+(b>>6)]>>(b&63))&1ULL;}Wk hasInter Y2{Zi Zw*da=&DESC_BS[Zq)a*ANC_W],*ab=&ANC_BS[Zq)b*ANC_W]Yy w=0;w<ANC_W;++w)if(da[w]&ab[w])Yv Yb}Wk canBeAdj Y2{Zd a!=b&&!isAnc(Qq&&Xh lo[a]+1,lo[b])<=Yz hi[a]+1,hi[b])&&!hasInter(Qq;}Yc propagateWindows(){Z7>indeg(N,0);Yd Zb U2)indeg[v]++;topo.clear();Z7>st;Yd if(!indeg[u])st.Zn u);Y7!st.Xe Qn=st.back();st.pop_back();topo.Zn u)Yy U2)if(--indeg[v]==0)st.Zn v)Wr W=(N+63)/64;ANC_W=W;Zf<Zw>desc(Zq)N*W,0),anc(Zq)N*W,0)Yy i=N-1;i>=0;i--Qn=topo[i]Yy U2){desc[Zq)u*W+v/64]|=Qa(v%64)Yy w=0;w<W;w++)desc[Zq)u*W+w]|=desc[Zq)v*W+w];}}Uf Jq=topo[i]Yy u:Vz){anc[Zq)v*W+u/64]|=Qa(u%64)Yy w=0;w<W;w++)anc[Zq)v*W+w]|=anc[Zq)u*W+w];}}ANC_BS=anc;DESC_BS=desc;Z4 members=[&](Zi Zf<Zw>&bs,Zc u){Z7>out;Zb w=0;w<W;w++){Zw x=bs[Zq)u*W+w];Y7 x Z9 b=Xm(x);out.Zn w*64+b);x&=x-1;}}Zd out;}Yy round=0;round<4;round++){Yt changed=Zt Zb i=N-1;i>=0;i--Qn=topo[i];Z7>d=members(desc,u)Zs d.Xe Zg Z7>hs;Zb v:d)hs.Zn Vr);sort(hs.Yl,hs.Qi)Y8 Yf=Qh Zj Zx k=0;k<hs Yi;k++)Yf=Yz Yf,hs[k]-Wm(k+1))Zs Yf<Qh){Qh=Yf;changed=true;}}Uf Jq=topo[i];Z7>a=members(anc,v)Zs a.Xe Zg Z7>ls;Zb u:a)ls.Zn Kc);sort(ls.rbegin(),ls.rend())Y8 Yf=Vu Zj Zx k=0;k<ls Yi;k++)Yf=Xh Yf,ls[k]+Wm(k+1))Zs Yf>Vu){Vu=Yf;changed=true;}Vk!changed)Xf}}Ze Yt edfFrom(Zi V6&placed,Zc Xu,Z7>*out=nullptr){Z7>indeg(N,0);Yd if(!placed[u])Zb U2)indeg[v]++;Zf<Z7>>bucket(N+1);priority_queue<
pair<Zc,Zc>,Zf<pair<Zc,Zc>>,greater<pair<Zc,Zc>>>ready;Z4 release=Vw v,Zc k Xb Vu<=k)ready.push({Vr,v});Y4 bucket[Vu].Zn v);};Yd if(!placed[u]&&indeg[u]==0)release(u,Xu)Yy k=Xu;k<N;k++){Zb v:bucket[k])ready.push({Vr,v});bucket[k].clear()Zs ready.Xe)Yb Z4[h,v]=ready.top();ready.pop()Zs h<k)Yb if(out)out->Zn v)Yy w:succ[v])if(--indeg[w]==0)release(w,k+1);}Yv}template<class Priority,class OnPick>J7>listSchedule(Priority priority,OnPick onPick){Z7>incoming(N),due(N),Wg;V6 placed(N)Jd){incoming[v]=Vz Yi;++due[Vr];}Yp<N;++k Z9 Y0=0,cut=k Zj;cut<N;++cut){Y0+=due[cut]Zs Y0>=cut-k+1)Xf}Zc Yf=-1,Xw=k?Wg.back():-1;Za Xn=-Z8 Jd Xb placed[v]||incoming[v]||Vu>k||Vr>cut||Vr<k Wl x=priority(Xw,v)Zs x>Xn){Yf=v;Xn=x;}Vk Yf<0)Zd{};Wg.Zn Yf);placed[Yf]=1;--due[hi[Yf]]Yy v:succ[Yf])--incoming[v];onPick(Yf);}Zd Wg;}J7>scheduleBy(Zi function<Za(Zc,Zc)>&priority){Zd listSchedule(priority,[]Wm{});}J7>Qx(Qo&desired){Z7>Qe(N)Qd)Qe[desired[k]]=k;Zd scheduleBy(Vw,W2-(Za)Qe[v];});}Vg QG_EST=V3;Z6 Za wEdge Y2{Zd sv(Qq-0.002*QG_EST*rv(Qq;}Vg Vs(W2 O[v]==0?1e18:(Za)Vv/(Za)O[v];}Yq Dinic{Yq E{Zc to;Za cap;Zc rev;};Zf<Zf<E>>g;Z7>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Yr add(Zc a,Zc b,Za c){g[a].Zn{b,c,Wm g[b]Yi});g[b].Zn{a,0,Wm g[a]Yi-1});}Yt bfs(Zc s,Zc t){fill(lvl.Yl,lvl.Qi,-1);lvl[s]=0;Z7>q{s}Kf<q Yi;i++)for(Z4&e:g[q[i]])if(e.cap>Wf&&lvl[e.to]<0){lvl[e.to]=lvl[q[i]]+1;q.Zn e.to);}Zd lvl[t]>=0;}Za dfs(Zc v,Zc t,Za f Xb v==t)Zd f;Zb&i=it[v];i<Wm g[v]Yi;i++){E&e=g[v][i]Zs e.cap>Wf&&lvl[e.to]==lvl[v]+1 Qg d=dfs(e.to,t,Yz f,e.cap))Zs d>Wf){e.cap-=d;g[e.to][e.rev].cap+=d;Zd d;}}}Zd 0;}Za flow(Zc s,Zc t Qg f=0;Y7 bfs(s,t)){fill(it.Yl,it.Qi,0);Y7 Za d=dfs(s,t,1e300))f+=d;}Zd f;}V6 sourceSide(Zc s){V6 seen(g Yi,0);Z7>q{s};seen[s]=1 Kf<q Yi;i++)for(Z4&e:g[q[i]])if(e.cap>Wf&&!seen[e.to]){seen[e.to]=1;q.Zn e.to);}Zd seen;}};J7>smithWithin(Zi V6&inSet){Z7>Xx(N,0)Yy Z5 v++)if(inSet[v])Zb u:Vz)if(inSet[u])Xx[v]++;priority_queue<pair<Za,Zc>>pq;Vx v++)if(inSet[v]&&!Xx[v])pq.push({Vs(v),-v});Z7>out;Y7!pq.Xe Jq=-pq.top().V1;pq.pop();out.Zn v)Yy w:succ[v])if(inSet[w]&&--Xx[w]==0)pq.push({Vs(w),-w});}Zd out;}J7>sidneyOrder(Za Zy){V6 rem(N,1)Y8 remCount=N;Z7>out;Y7 remCount>0&&Zp<Zy){Z7>avail;U3){Yt ok=true;Zb u:Vz)if(rem[u]){ok=Zt Xf}if(ok)avail.Zn v)Wr zero=-1;Zb v:avail)if(O[v]==0){zero=v;Xf}if(zero>=0){out.Zn zero);rem[zero]=0;remCount--;Zh}Zc Jz=avail[0]Yy v:avail)if(Vs(v)>Vs(Jz))Jz=v;V6 A(N,0);A[Jz]=1;Za lambda=Vs(Jz),Ve=1;U3)Ve+=Vv+lambda*O[v]Yy iter=0;iter<40;iter++Z9 s=N,t=N+1;Dinic d(N+2)Vh Ws=0;U3 Qg w=Vv-lambda*O[v]Zs w>0){d.add(s,v,w);Ws+=w;}Vj w<0)d.add(v,t,-w)Yy u:Vz)if(rem[u])d.add(v,u,1e300);}Za f=d.flow(s,t)Zs Ws-f<=1e-9*Ve)Xf V6 X0=d.sourceSide(s),C(N,0)Vh sp=0,so=0;Zc cnt=0;U3&&X0[v]){C[v]=1;sp+=Vv;so+=O[v];cnt++;Vk!cnt||so<=0)Xf Za nl=sp/so;if(nl<=lambda*(1+Wf))Xf lambda=nl;A=C;}Z7>part=smithWithin(A)Yy v:part){out.Zn v);rem[v]=0;remCount--;}Vk remCount>0)Zb v:smithWithin(rem))out.Zn v);Zd out;}Yc jointSeeds(Zf<pair<string,Z7>>>&Qy,X7,Za Zy){Zf<ll>extra(N*N),initial(N);Yo++u)J9){ll inversion=Xh 0LL,O[v]*PIN[u]-O[u]*Vv);extra[u*N+v]=inversion;initial[v]+=inversion;}X8 prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zj Za Zz:prices Xb Zp>Zy)Xf Z4 loss=initial;Z4 Xn=Vw Xw,W2 wEdge(Xw,v)/QG_EST-Zz*Za(loss[v])/B+0.04*Qc/N;};Z4 picked=Vw u){J9)loss[v]-=extra[u*N+v];};Z4 Wg=listSchedule(Xn,picked)Zs Xz(Wg))Qy.Zn{"joint",std::move(Wg)});}}J7>assignment(Zi Zf<Za>&w,Zc n,
Za sign){X8 INF=Z8;Zf<Za>u(n+1,0),v(n+1,0),minv(n+1);Z7>p(n+1,0),way(n+1,0);V6 used(n+1)Yy i=1;i<=n;i++){p[0]=i;Zc j0=0;fill(minv.Yl,minv.Qi,INF);fill(used.Yl,used.Qi,0);do{used[j0]=1;Zc i0=p[j0],j1=0;Za Vl=INF;X8*Qz=&w[Zq)(i0-1)*n]Yy j=1;j<=n;j++)if(!used[j]Qg W5=sign*Qz[j-1]-u[i0]-v[j]Zs W5<minv[j]){minv[j]=W5;way[j]=j0;Vk minv[j]<Vl){Vl=minv[j];j1=j;}}X4<=n;j++)if(used[j]){u[p[j]]+=Vl;v[j]-=Vl;}Y4 minv[j]-=Vl;j0=j1;}Y7 p[j0]!=0);do{Zc j1=way[j0];p[j0]=p[j1];j0=j1;}Y7 j0);}Zd p;}J7>cycleCoverPath(Za&Qk Z9 n=N+1;X8 FORBID=-1e7;Zf<Za>w(Zq)n*n,FORBID)Ug a++)Zb b=0;b<N;b++Xb!canBeAdj(Qq Zg w[Zq)a*n+b]=wEdge(Qq;}Vx v++Xb Vu==0)w[Zq)N*n+v]=0;if(Vr==N-1)w[Zq)v*n+N]=0;}Z4 p=assignment(w,n,-1);Z7>nxt(n)Yy j=1;j<=n;j++)nxt[p[j]-1]=j-1;Qk Qt Ui<n;a++)Qk+=w[Zq)a*n+nxt[a]];Z7>cyc(n,-1);Z4 label=[&](){fill(cyc.Yl,cyc.Qi,-1)Y8 c Qt s=0;s<n;s++)if(cyc[s]<0 Z9 x=s;Y7 cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;}Zd c;}Y8 ncyc=label();Y7 ncyc>1 Qg Yf=-Z8;Zc ba=-1,bb=-1;Zb Ui<n;a++Qg wa=w[Zq)a*n+nxt[a]]Yy b=a+1;b<n;b++)if(cyc[a]!=cyc[b]Qg g=w[Zq)a*n+nxt[b]]+w[Zq)b*n+nxt[a]]-wa-w[Zq)b*n+nxt[b]]Zs g>Yf){Yf=g;ba=a;bb=b;}}}Qf(nxt[ba],nxt[bb]);ncyc=label();}Z7>path;Zb x=nxt[N];x!=N;x=nxt[x])path.Zn x);Zd path;}Yq Zr{Z7>p,Ws;Zf<ll>PO,PP;ll Xa=0,Gi=0,Ei=0;Za G=0,E=0,invQG=V3;Yr syncGE(){G=(Za)Gi*0.001;E=(Za)Ei*0.001;invQG=(Qsum+G>=V3)?(V3/(Qsum+G)):2.0;}Yr Wy Qo&perm){p=perm;Ws.W0,0);PO.W0+1,0);PP.W0+1,0);W6(0,N-1);Xa=V2;fullGEi(p,Gi,Ei);syncGE();}Yr W6(Zc a,Zc c){Ua=a;k<=c;k++){Ws[p[k]]=k;PO[W1=PO[k]+O[p[k]];PP[W1=PP[k]+PIN[p[k]];}}Za F()Ka logq(G)-(Za)Xa*Xl-0.002*E Wr at(Zc k)Ka(k<0||k>=N)?-1:p[k];}};Yq Uh{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z6 Yr deltaBlock(Yx,Uh&m Xg=Uc;Zc pa=Um(a-1),x1=Z3[a],xb=Z3[b-1],y1=Z3[b],yc=Z3[c],nc=Um(c+1);Zk o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Kg+(n2&M)+(n3&M))-Ja o1&M)+(o2&M)+(o3&M));Jb=Ja n1 Vq+(n2 Vq+(n3 Vq)-Ja o1 Vq+(o2 Vq+(o3 Vq);ll OA=Uv,PA=Uy,OB=Yn[c+1]-Yn[b],PB=Ys[c+1]-Ys[b];m.dC=OB*PA-OA*PB;}Wk precedenceBlock(J8 Xg=Uc,lenA=b-a,lenB=c-b+1;if(lenA<=lenB){Wn)Zb y:succ[Xy]Z9 q=Yh[y]Zs q>=b&&q<=c)Yb}}Y4{Ua=b;k<=c;k++)Zb x:V8[Xy]Z9 q=Yh[x]Zs q>=a&&q<b)Yb}}Yv}Wk feasibleBlock(J8 Xg=Uc,lenA=b-a,lenB=c-b+1;Wn)if(k+lenB>hi[Xy])Yb Ua=b;k<=c;k++)if(k-lenA<lo[Xy])Yb Zd Y1,m);}Z6 Yr applyBlock(Yg Z9*p=Js+Un,x=Kb-Un,y=Uc+1-Kb,t Yk Zs x<y){Qj(t,p,Y9*x)Qr,p+x,Y9*y);Qj(p+y,t,Y9*x);}Y4{Qj(t,p+x,Y9*y)Qr+y,p,Y9*x);Qj(p,t,Y9*y);}s.W6(Un,Uc);}Z6 Yr deltaSwap(Yx,Uh&m Z9 p1=Un,p2=Uc;Zc Jx],a=Um(p1-1),b=Z3[p1+1],c=Z3[p2-1],d=Um(p2+1);Zk o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Kg+(n2&M)+(n3&M)+(n4&M))-Ja o1&M)+(o2&M)+(o3&M)+(o4&M));Jb=Ja n1 Vq+(n2 Vq+(n3 Vq+(n4 Vq)-Ja o1 Vq+(o2 Vq+(o3 Vq+(o4 Vq);ll OM=Yn[p2]-Yn[p1+1],PM=Ys[p2]-Ys[p1+1];m.dC=(O[y]-O[x])*PM+O[y]*PIN[x]+OM*PIN[x]-O[x]*PIN[y]-OM*PIN[y];}Wk precedenceSwap(J8 Z9 p1=Un,p2=Uc,Jx]Yy z:succ[x]Z9 q=Yh[z]Zs q>p1&&q<=p2)Yb}Zb z:V8[y]Z9 q=Yh[z]Zs q>=p1&&q<p2)Yb}Yv}Wk feasibleSwap(J8 Z9 p1=Un,p2=Uc,Jx]Zs hi[x]<p2||lo[y]>p1)Yb Zd precedenceSwap(Kd;}Z6 Yr applySwap(Yg){Qf(Z3[Un],Z3[Uc]);s.W6(Un,Uc);}Z6 Zc pickDist(X7 Xb N<=1)Zd 1;Zw r=X9;Zk hi32=(Zk)(r Wz,lo32=(Zk)r;Zc lim=(lo32<3435973837u)?Yz N-1,12):(N-1);Zd 1+Wm(((Zw)hi32*(Zk)lim)Wz;}Ze Zf<Z7>>X6;J7>PREF,J0;Vg res Yk,bid Yk,Xt Yk Yk,Q0,bPrice,gammaX;Vi J1;Vg tax Yk Yk,toll;Ze ll prof Yk Yk;Vi lowP Yk,highP Yk;Yc slotPrices(){Ye Z9 l=0,n=0;ll a Yk Yy Z5 v++)if
(u!=v Xb isAnc(Je||Vr<=Kc)++l;Vj!isAnc(v,u)&&Vu<Qh)a[n++]=O[v]*PIN[u]-O[u]*Vv;}sort(a,a+n);ll*p=prof[u];p[l]=0;Yp<n;++k)p[l+W1=p[l+k]+a[k]Y8 x=lowP[u]=Xh l,Kc),y=highP[u]=Yz l+n,Qh);ll base=*min_element(p+x,p+y+1)Yy k=x;k<=y;k++)p[k]-=base;}Yd Vx v++Z9 l=Xh lowP[u],lowP[v]-1),r=Yz highP[u],highP[v]-1)Zs l>r){tax[We=1e5;Zh}Z4 f=Vw k){Zd prof[u][k]+prof[v][W1;};Y7 l<r Z9 m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Y4 r=m;}tax[We=Xl*f(l);}}Yc edgePrices(Za t){Q0=.72;bPrice=.55;gammaX=.48;J1=4;Yo++u)J9)Xt[We=canBeAdj(Je?sv(Je*t-.002*rv(Je-toll*tax[We:-1e9;Zb pass=0;pass<J1;++pass){W3 Qg Yf=-1e6,V1=Yf;X4<N;++j Qg q=pass%2?Xt[j][i]-res[j]:Xt[i][j]-bid[j]Zs q>Yf)V1=Yf,Yf=q;Vj q>V1)V1=q;Vk V1<-10)V1=Yf<-10?0:Yf;Za&x=pass%2?bid[i]:res[i];x=.55*x+.45*(bPrice*V1+(1-bPrice)*Yf);}}}Yc Jr{X6.W0,{})Ug++a){Z4&Qz=X6[a]Yy b=0;b<N;++b)if(canBeAdj(Qq)Qz.Zn b)Y8 Y0=Yz 24,Zc(Qz Yi));partial_sort(Qz.Yl,Qz.Yl+Y0,Qz.Qi,Vw x,Zc y){Zd Xt[a][x]-Q0*bid[x]>Xt[a][y]-Q0*bid[y];});Qz.U4(Y0);}PREF.assign(Zq)N*24,0);J0.W0,0)Ug++a){J0[a]=Wm X6[a]Yi;copy(X6[a].Yl,X6[a].Qi,PREF.Yl+Zq)a*24);}}Yq LinkHistory{Zc Y3 Yk[16]Y8 Y0=0,slot=0;Yr save(Yx){W3)Y3[Uo]][slot]=Um(i+1);slot=(slot+1)&15;Y0=Yz Y0+1,16);}};Ze LinkHistory Xi;Vi V9 Yk,Ur Yk;Vi trust Yk,active Yk,na;Vi rare,activeP;Vg conf,Q1;Yc updateCoalitions(Yx,X7 Xb N<4)Zd;Vg ev Yk,tmp Yk;Ya+1<N;++i Z9 a=Uo],b=Uo+1];ev[i]=sv(Qq*Yj V7(Qq Y8 freq=0;X4<Jc;j++)freq+=Xi.Y3[a][j]==b;trust[a]=freq;ev[i]+=conf*(Ki+40*Yj)*freq/16.;tmp[i]=ev[i];}na=0;trust[Z3.back()]=0;X4<N;j++)if(trust[j]<rare)active[na++]=j;Zc qidx=((N-1)*58)/100;J2(tmp,tmp+qidx,tmp+(N-1))Vh thr=tmp[qidx]Y8 Xu=0;W3 Xb i+1==N||ev[i]<thr||i-Xu+1>=16||!Zv(16)){Ua=Xu;k<=i;++k){V9[Xy]=i-k+1;Ur[Xy]=k-Xu+1;}Xu=i+1;}}}Vi BADA Yk,Wt=0;Vg BESTV Yk;Yc refreshBad(Yx){Ze pair<Za,Zc>Wh Yk;Zc n=0;Yp+1<N;++k Z9 a=Xy,b=Z3[W1 Vh v=sv(Qq*Yj V7(Qq;Wh[n++]={v-Xh v,BESTV[a])-gammaX*bid[b],a};}Wt=Xh 1,Yz n,N/10));J2(Wh,Wh+Wt-1,Wh+n);Ya<Wt;++i)BADA[i]=Wh[i].V1;}Ze Yt propose(Yx,X7,Uh&m,Z0 Zu=0){Zw r0=X9;Zk b0=(Zk)(r0 Wz,b1=(Zk)r0;if(N>=5&&b0<(Zu?3650722201u:2018634629u)Z9 x=Wm(((Zw)b1*(Zk)N)Wz,y;{V5 xb=Yh[BADA[((b1>>16)*(Zk)Wt)>>16]],msk=-Wm((Wt!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}V5 px=Z3[x];Zi Zk cs=Yz Zu?Zu:24u,(Zk)J0[px]);Zw r1=X9 Y8 prefDir=0;if(Zu&&Jc>=4&&(r1 Wz<1073741824u Jq=Xi.Y3[px][Zv(Jc)]Zs v<0)Yb y=Vy;}Vj!cs||(Zk)(r1 Wz<687194767u)y=Wm(((Zw)(Zk)r1*(Zk)N)Wz;Y4{Zk k1=1u+(Zk)(((Zw)(Zk)r1*cs)Wz Y8 entry=PREF[Zq)px*24+Zv(Wm k1)];y=Yh[entry&0xFFFF];prefDir=entry>>16;Vk y==x||y==x+1)Yb Zw r2=X9 Y8 glim=(Zu||(Zk)(r2 Wz<2576980378u)?Yz 6,N):N;Zc gap=1+Wm(((Zw)(Zk)r2*(Zk)glim)Wz;Zi Yt lt=x<y;Yt sd=(r2&1ULL)!=0;if(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zs Zu&&((r2>>42)&7ULL)<3ULL Z9 clen=sd?V9[Z3[y]]:Ur[px];gap=clen Wr a1=sd?x+1:Xh 0,x-gap+1),b1p=sd?y:x+1,c1=sd?Yz N-1,y+gap-1):y-1;Zc b2=sd?Yz x,y+gap):Xh y+1,x-gap+1);X3=0;Un=lt?a1:y;Kb=lt?b1p:b2;Uc=lt?c1:x;Wo;Yv}if(N>=3&&b1<1073741824u Z9 p1=Zv(N),d=1+pickDist(Va),p2=p1+d;if(p2>=N)Yb X3=1;Un=p1;Uc=p2;Kb=-1;deltaSwap(Kd;Yv}Zk rl=(Zk)(X9 Wz Y8 Wq=1+(rl>=2362232013u)+(rl>=3435973837u)Zs rl>=3951369912u)Wq=4+Zv(5)Y8 d=pickDist(Va),i=Zv(N);Zi Yt fw=(X9&1ULL)!=0;X3=0;Un=fw?i:i-d;Kb=fw?i+Wq:i;Uc=fw?i+Wq+d-1:i+Wq-1;if(Un<0||Kb<=Un||Uc<Kb||Uc>=N)Yb Wo;Yv}Wk four(Yx,X7,Uh&m,Zc Yw,Zc bias){Zw r=X9 Y8 x=Zv(N),y Zs(r&7)<2&&Wt)x=Yh[BADA[Zv(Wt)]]Y8 u=Z3[x]Zs(r&24)&&J0[u])y=Yh[PREF[24*u+Zv(1+Zv(Yz 12,J0[u])))]Vn];Vj(r&32)&&Jc>=4 Jq=Xi.Y3[u][Zv(Jc)]Zs v<0)Yb
y=Vy;}Y4 y=Zv(N)Zs y==x||y==x+1)Yb Zc a=Yz x+1,y),c=Xh x+1,y)Y8 p=1+Zv(Yw),q=1+Zv(Yw)Zs(r&192)==0)p=V9[Z3[y]],q=Ur[u]Zs((r>>12)&15)<(Z0)bias)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q;}Y4 b=a+p,d=c+q;if(a<0||b>=c||d>N)Yb X3=2;Un=a;Kb=b;Uc=d-1;m.j=c;Z4 cross=Vw i,Zc j Z9 x=Um(i-1),y=Um(j-1),v=Um(i),w=Um(j);Zk l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);Q9+=Ja t&Vd+(z&Vd)-Ja l&Vd+(h&Vd);Jb+=Ja t Vq+(z Vq)-Ja l Vq+(h Vq);};cross(a,c);cross(b,d);m.dC=(Yn[d]-Yn[b])*(Ys[c]-Ys[a])-(Ys[d]-Ys[b])*(Yn[c]-Yn[a]);Yv}Wk fourPrec(Zi Jy;Wn)Zb v:succ[Xy])if(Vy>=b&&Vy<d)Yb Ua=c;k<d;k++)Zb v:V8[Xy])if(Vy>=b&&Vy<c)Yb Yv}Wk fourFeas(Zi Jy;Wn)if(k+d-b>hi[Xy])Yb Ua=c;k<d;k++)if(k+a-c<lo[Xy])Yb Zc step=d-c-(b-a)Zs step)Ua=b;k<c;k++)if(k+step<lo[Xy]||k+step>hi[Xy])Yb Zd fourPrec(Kd;}Yc fourApply(Jy;Zc temp Yk;Z4 p=Js;copy(p+a,p+b,temp);copy(p+c,p+d,temp+(b-a))Qr+a+(d-c),p+b,(c-b)*Y9);copy(temp,temp+(b-a),p+d-(b-a));copy(temp+(b-a),temp+(b-a)+(d-c),p+a);s.W6(a,d-1);}Wk Q2(J8){Zd X3==2?fourFeas(Kd:X3==0?feasibleBlock(Kd:feasibleSwap(Kd;}Z6 Yr applyMove(Yg Xb X3==2)fourApply(Kd;Vj X3==0)applyBlock(Kd;Y4 applySwap(Kd;s.W4;}Z6 Za deltaF(J8,Zc phase,Za Zz=V3 Xb phase==0)Zd-(Za)m.dC*Xl;X8 v=dlogqFast(s.G,Yj,(Za)Q9*0.001)-Zz*(Za)m.dC*Xl-(Za)Jb*2e-6;Zd(s.Xa+m.dC>B&&m.dC>0)?-Z8:v;}Vg estimateT0(Yx,X7,Zc phase Qg sum=0;Zc cnt Qt it=0;it<4000&&cnt<600;it++){Uh m Zs!propose(Jt)Wl d=Uj,phase)Zs d<0&&isfinite(d)){sum+=-d;cnt++;}}Zd cnt?(sum/cnt)/0.9:1e-6;}Ze Zr BEST;Vg U6=-Z8;Yc Yu(Yx Xb s.Xa>B)Zd;Za f=s.F()Zs f>U6){U6=f;BEST=s;}}Yc budgetPhase(Zl,X7,Za Zy){Zr cheapest=s;Za T0=estimateT0(s,Va,0),T=T0,U7=V3/T,Xu=Zp Zj long it=0;s.Xa>B;it++Xb(it&255)==0 Qg t=Zp Zs t>Zy)Xf Za Ux=(t-Xu)/Xh 1e-9,Zy-Xu);T=T0*pow(1e-4,Ux);U7=V3/T;}Uh m Zs!propose(Jt)Wl d=Uj,0)Zs d<0&&Qc>=fastAccept(d*U7)Zg if(!Q2(Kd Zg Vo Zs s.Xa<cheapest.Xa)cheapest=s;}s=std::move(cheapest);}Yq Zo{Ze Ub Vf=1000000;Yt Q3=Zt Zc Vb=0,Y5 Yk={},D Yk,U8 Yk;alignas(32)X5 LOK[528],HIK[528],Xt[528];Yr adjust(Yx){Yp<N;++k Z9&w=U8[Xy];w=Ul w+(D[k]?2:-1),4,20);}Wy s);Yp<N;++k)Y5[W1=Y5[k]+D[k];Vb=Y5[N];}Vi Xo(Zc v,Zc k){Zd Xh{0,Vu-k,k-Vr});}Yr refresh(Yx,Zc k Jq=Xy;LOK[k]=Vu-k;HIK[k]=k-Vr;Xt[k]=U8[v];D[k]=Xt[k]*Xo(v,k);}Yr Wy Yx){Yp<N;++k)refresh(s,k)Wr Vt(Zi Uh&m)Ka Vb?Y5[Uc+1]-Y5[Un]:0;}template<class Reject>Yt run(Zc Q4,Zc to,Zc sh,Zc&Xp,Reject&U9)Zi{Zb j0=Q4;j0<=to;j0+=16 Z9 mx=0,sum=0;if(j0+15<=to){Zb j=j0;j<j0+16;j++Z9 w=Xh 0,Xh LOK[j]-sh,HIK[j]+sh));mx=Xh mx,w);sum+=w*Xt[j];}}Y4{Zb j=j0;j<=to;j++Z9 w=Xh 0,Xh LOK[j]-sh,HIK[j]+sh));mx=Xh mx,w);sum+=w*Xt[j];}Vk mx>8)Yb Xp+=sum;if(U9(Xp))Yb}Yv}template<class Reject>Zc Vl(J8,Zc old,Reject U9)Zi{if(Q3)Zd 0;V5 a=Un,b=Kb,c=Uc;if(X3==2 Z9 j=m.j,d=c+1,z=-old Zs!run(a,b-1,d-b,z,U9)||!run(j,c,a-j,z,U9)||!run(b,j-1,d-j-b+a,z,U9))Zd Vf;Zd z;Vk X3 Z9 Ud[c],u=Xo(x,c),v=Xo(y,a)Zs Xh Je>8)Zd Vf;Zd Xt[a]*u+Xt[c]*v-D[a]-D[c]Wr Xp=-old Zs!run(a,b-1,c-b+1,Xp,U9)||!run(b,c,a-b,Xp,U9))Zd Vf;Zd Xp;}Yr update(J8,Zc Xp Xb Q3)Zd;V5 was=Vb;Vb+=Xp;V5 a=Un,c=Uc;if(X3==1){refresh(s,a);refresh(s,c);}Y4 Ua=a;k<=c;++k)refresh(s,k)Zs Vb){Ua=was?a:0;k<=(was?c:N-1);++k)Y5[W1=Y5[k]+D[k]Zs was&&Xp)Ua=c+2;k<=N;k++)Y5[k]+=Xp;}}};Vg rent;Ze X8 blend=0.253,alive=1.29,valuePrice=1.16;Ze X8 drop=2.4;Yc rerank(Yx,Zc u Z9 i=Yh[u],Y0=0;Za r=1./(Uw)Vh Wh[24],Ve=0.002+100.0*Yj;Zc*Qz=PREF.data()+24*u;Zb v:X6[u]Z9 j=Vy,p=Um(j-1)Vh join=sv(Je*Yj V7(Je,lost=sv(p,v)*Yj V7(p,v)Y8 dv=Xc(v,i+(i<j)),du=Xc(u,j-(i<j));ll dCv,dCu;if(i<j){ll om
=Yn[j]-Yn[i+1],pm=Ys[j]-Ys[i+1];dCv=O[v]*pm-Vv*om;dCu=om*PIN[u]-pm*O[u];}Y4{ll om1=Yn[i+1]-Yn[j+1],pm1=Ys[i+1]-Ys[j+1],om2=Yn[i]-Yn[j],pm2=Ys[i]-Ys[j];dCv=om1*Vv-pm1*O[v];dCu=O[u]*pm2-PIN[u]*om2;}Za penV=Ve*Yz 0.5,0.06*dv)+Ul 0.65*Za(dCv)*Xl,-0.5*Ve,2.0*Ve)Vh penU=Ve*Yz 0.5,0.06*du)+Ul 0.65*Za(dCu)*Xl,-0.5*Ve,2.0*Ve)Y8 entry=((penV<=penU?2:1)<<16)|v;Za forgone=p<0?0:lost-res[p]Vh Xn=join-rent*tax[We-gammaX*forgone-(1-gammaX)*bid[v]*Q0-Yz penV,penU)-Ve*(0.25*abs(i-j)/N)Zs p>=0)Xn-=Q1*Ve*(trust[p]/16.0)Zs v==X6[u].Xv())Xn+=.35*Ve;Za z=join*r,reg=z-(bid[v]+res[u])*r,di=abs(i+1-j),fee=r*tax[We Vh pu=dCu*(r*Xl),pv=dCv*(r*Xl)Vh place=Ul Yz pu+.1*du,pv+.1*dv),-1.,3.)Vh win=.29*Yz 8.,.2*Yz du,dv))-.74*Yz 1.,.2*du)-.54*Yz 1.,.2*dv)Vh fresh=1.9*z+3.02*reg-1.16*Xh 0.,reg)-1.18*forgone*r-1.37*Yz 1.,fee);fresh+=win-.4*Yz 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X6[u].Xv());fresh-=alive*(p>=0?trust[p]/16.:0.);fresh-=valuePrice*(.39*Ul pu,-1.,3.)+.25*Ul pv,-1.,3.)-.24*Ul Yz pu,pv),-1.,2.)+.71*place+.51*Ul place,0.,2.));Xn=(1.-blend)*Xn*(r*4.9)+blend*fresh-drop*(i+1==j)Y8 k=Y0++;Y7 k&&Wh[k-1]<Xn){Wh[k]=Wh[k-1];Qz[k]=Qz[k-1];--k;}Wh[k]=Xn;Qz[k]=entry;}}Vg initialExtraPrice(Yx Qg sum=0.0;J9)sum+=abs(Za(O[v])*Ys[N]-Za(Vv)*Yn[N])*Xl;Zd Ul 0.003*N/(sum+0.1),0.45,4.0);}Vi tableQ Yk[32],slotsQ[25][32];Ze Zk Zm Yk Yk;Yc fillQ(Zc u,Z0 sh Z9 cs=Yz sh,(Z0)J0[u]);Ya<32;++i Z9 h=slotsQ[cs][i];tableQ[u][i]=cs?PREF[u*24+h]:u;}}Yc initQ(Z0 sh){Ya<=N;i++)Zm[i][N]=Zm[N][i]=0;Ua=1;k<=24;++k Qg prob=0,g=0;Zc j Qt i=1;i<=k;++i)g+=V3/i;Ya<k;++i){prob+=g/k;g-=V3/(i+1);Y7 j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Yo++u){fillQ(u,sh)Jd)Zm[We=(sr(Je&Vd+((sr(Je Vq<<19);}}Vi oldP=2,GAP=6,coalP=3;Wk quick(Yx,X7,Uh&m){Zw r=X9 Y8 u=Ja Zw(Zk(r))*N)Wz Zs Zc(r>>Kh(r>>16 Vn)*na)>>16];Vj(r&3)==0&&Wt)u=BADA[((r>>16 Vn)*Wt)>>16]Y8 x=Yh[u],e=tableQ[u][(r>>35)&31]Y8 v=e Vn;if(Ja r>>47)&7)<oldP&&Jc>=4){v=Xi.Y3[u][((r>>56)*Jc)>>8]Zs v<0)Yb e=v Wr y=Vy Zs y==x||y==x+1)Yb Yt Xx=x<y;Yt X0=((e>>16)&&((r>>40)&3))?Yt(e Vq:Yt(r>>42&1)Y8 gap=1+Ja(r>>50 Vn)*GAP)>>14)Zs Ja r>>43)&7)<coalP)gap=X0?V9[v]:Ur[u];{if(X0?(x+Zc(Xx)<Vu-8||x+Zc(Xx)>Vr+8):(y-Zc(Xx)<Kc-8||y-Zc(Xx)>Qh+8))Yb}Zc z=X0?y+gap:x+1-gap;Zc a=Un=Xx?Yz x+1,Xh 0,z)):y;Zc b=Kb=Xx?(X0?y:x+1):Yz x,Xh y+1,z))Y8 c=Xx?Xh y,Yz N,z)):x+1;Uc=c-1;Zc i=a?Z3[a-1]:N,j=Z3[b-1],k=Z3[c-1],A=Z3[a],D=Z3[b],C=c==N?N:Z3[c];Zk g=Zm[i][D]+Zm[j][C]+Zm[k][A],h=Zm[i][A]+Zm[j][D]+Zm[k][C];Q9=Zc(g&Xk-Zc(h&Xk;Jb=Zc(g Jh-Zc(h Jh;m.dC=(Yn[c]-Yn[b])*(Uy)-(Ys[c]-Ys[b])*(Uv);Yv}Vi crossed Yk[6],xc Yk,scan;Vg term,Jj;Ze X5 merit Yk Yk;Z6 Zc crossVal(Yx,Zc a,Zc c Qn=Z3[a-1],v=Z3[c-1],Ud[c];Zd merit[u][y]+merit[v][x]-merit[u][x]-merit[v][y];}Yc pairCuts(Yx,Zc u Z9 a=Yh[u]+1,n=0,k[6]Zs a<N)Zb z=0;z<J0[u];z++Z9 b=Yh[PREF[24*u+z]Vn]Y8 d=abs(b-a)Zs!b||d<2 X2 v=Z3[b-1],Ud[b]Y8 A=Xc(x,b)+Xc(y,a)Y8 B=Xc(u,b-1)+Xc(v,a-1)Y8 g=crossVal(s,Qq-Zc(term*28000*(Za(d)/N+.16*Yz 9,Yz A,B))))Zs n>=6&&g<=k[5]X2 t=Yz n,5);Y7 t&&k[t-1]<g)k[t]=k[t-1],crossed[u][t]=crossed[u][t-1],--t;k[t]=g;crossed[u][t]=y;n=Yz 6,n+1);}xc[u]=n;}Wk braid(Yx,RNG&r,Uh&m,Zc Yw,Zc bias Qn=U0(N),x=Yh[u]+1 Zs!xc[u]||x>=N)Yb Zc y=Yh[crossed[u][U0(1+U0(xc[u]))]]Zs x>y)Qf(x,y)Zs!x||x+1>=y)Yb Zc a=0,b=0,c=0,d=0;Za Yf=-1e99;X4<scan;j++){Zw w=Ke Y8 i=1+Ja(w Wz*Yw)Wz Y8 k=(w&15)<(Z0)bias?i:1+Ja(w>>8 Vn)*Yw)>>16)Y8 A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zs!A||A<0||B>=C||D>=N X2 f=w&16?crossVal(s,A,C):crossVal(s,B,D);ll Xa=(Yn[D]-Yn[B])*(
Ys[C]-Ys[A])-(Ys[D]-Ys[B])*(Yn[C]-Yn[A])Vh q=f-Xa*Jj;if(q>Yf)Yf=q,a=A,b=B,c=C,d=D,m.dC=Xa;Vk!a)Yb X3=2;Un=a;Kb=b;Uc=d-1;m.j=c;Z4 add=Vw i,Zc j Z9 x=Uo-1],y=Z3[j-1],v=Uo],w=Z3[j];Zk l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);Q9+=Ja t&Vd+(z&Vd)-Ja l&Vd+(h&Vd);Jb+=Ja t Vq+(z Vq)-Ja l Vq+(h Vq);};add(a,c);add(b,d);Yv}Vg coins[4096];Vi multiK,nShift;Wk fan(Yx,RNG&r,Uh&m,Za U7,Za Zz,Za slack,Za&Wi){Zw a=Ke,b=Ke Y8 u=Ja Zw(Zk(a))*N)Wz Zs Zc(a>>Kh(a>>16 Vn)*na)>>16];Vj!(a&3)&&Wt)u=BADA[((a>>16 Vn)*Wt)>>16]Y8 i=Yh[u]+1,e=tableQ[u][a>>35&31],v=e Vn;if(Zc(a>>46&7)<oldP&&Jc>=4){v=Xi.Y3[u][(a>>56)*Jc>>8]Zs v<0)Yb e=v Wr j=Vy Zs i==j||i-1==j)Yb Yt X0=e>>16&&(a>>40&3)?Yt(e Vq:Yt(a>>42&1)Zs X0?Xc(v,i-(i>j))>8:Xc(u,j-(i<=j))>8)Yb Zc x=i==N?N:Uo],y=!j?N:Z3[j-1];ll q=Yn[j]-Yn[i],p=Ys[j]-Ys[i]Vh P=Xl*Zz*p,Q=Xl*Zz*q;Zc gap=Zc(a>>43&7)<coalP?(X0?V9[v]:Ur[u]):1+Ja(a>>50)*nShift)>>14)Y8 mn=i<j?(X0?j+1:0):j+1,mx=i<j?(X0?N:i-1):i-1;if(mn>mx)Yb Zc k=X0?Yz mx,j+gap):Xh mn,i-gap);Zk l=Zm[We,h=Zm[u][x]+Zm[y][v];X8 Ve=Yj*Ki;Za th=1/U7,Yf=0;Zc kept=-1;Zb t=0;t<multiK;t++Z9 w=k+(X0?t:-t)Zs w>mx||w<mn)w=X0?mn+t-1:mx-t+1;if(w<mn||w>mx)Xf Zc o=w?Z3[w-1]:N,d=w<N?Z3[w]:N;Zk ge=l+Zm[y][d]+Zm[o][x],old=h+Zm[o][d]Y8 dg=Zc(ge&Xk-Zc(old&Xk,dr=Zc(ge Jh-Zc(old Jh Vh Jk=coins[b&4095]*th;Za z=slack+dg*Ve-dr*2e-6-(Yn[w]-Yn[i])*P+(Ys[w]-Ys[i])*Q+Jk;if(z>Yf){Yf=z;Wi=Jk;kept=w;Q9=dg;Jb=dr;Xf}b>>=12;Vk kept<0)Yb k=kept;Un=Yz{i,j,k});Uc=Xh{i,j,k})-1;Kb=i+j+k-Un-Uc-1;m.dC=(Yn[k]-Yn[i])*p-(Ys[k]-Ys[i])*q;Yv}Vi maxBlock,extendC;Ze Yt lift(Yg,Zo&w,Za Jk,Uu,RNG&r Xg=Uc+1;Yt Xd=b-a<c-b;if(Yz b-a,c-b)>4||c-a<3)Yb Zw keep[8]={};Z4&Qz=Xd?DESC_BS:ANC_BS;Z4 add=Vw v){Z4*p=&Qz[ANC_W*v]Yy z=0;z<ANC_W;z++)keep[z]|=p[z];}Y8 l=Xd?b:a,h=Xd?c:b;Ua=Xd?a:b;k<(Xd?b:c);k++)add(Xy)Y8 p Yk,t Yk,n=0,f=0;Yt spread=extendC&&U0(16)<extendC;Zc prev=-1;Zb d=0;d<h-l;d++Z9 k=Xd?l+d:h-d-1,x=Xy;Yt force=keep[x>>6]>>(x&63)&1 Zs!force&&spread&&k==prev){force=true;add(x);Vk force Xb n>=maxBlock)Yb t[n++]=x;if(spread&&((Xd?V9[x]:Ur[x])>1))prev=k+(Xd?1:-1);}Y4 p[a+f++]=x;Vk!n||!f)Yb if(Xd){copy(Z3.Yl+a,Z3.Yl+b,p+a+f);copy(t,t+n,p+c-n);}Y4{reverse(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);copy(Z3.Yl+b,Z3.Yl+c,p+a+n)Wr dg=0,de=0,Vl=-w.Vt(m),u=Um(a-1),v=u;ll po=Yn[a],dc Qt i=a;i<=c;i++Z9 x=i==c?Um(c):p[i],y=Um(i);Zk j=sr(u,x),k=sr(v,y);dg+=Zc(j&Vd-Zc(k&Vd;de+=Zc(j Vq-Zc(k Vq;u=x;v=y;if(i==c)Xf Zc d=Xc(x,i)Zs d>8)Yb Vl+=d*w.U8[x];dc+=(po-Yn[Yh[x]])*PIN[x];po+=O[x];Vk s.Xa+dc>B||dg*Ki*Yj-de*2e-6-Zz*dc*Xl+Jk<=Z1*Vl)Yb copy(p+a,p+c,Z3.Yl+a);s.W6(a,c-1);s.Xa+=dc;s.Gi+=dg;s.Ei+=de;s.syncGE();w.update(s,m,Vl);Yv}Vg shock[65536],therm,baseNoise;Vi lenG,keepG;Ze Yt heatBath(Yx,RNG&r,Uh&m,Za U7,Uu,Za&Wi Z9 a=(Wt&&U0(4)==0)?(Yh[BADA[U0(Wt)]]+1)%N:U0(N)Y8 Wq=Yz N-a,U0(16)<keepG?V9[Z3[a]]:1+U0(lenG))Y8 b=a+Wq,Ud[b-1],lo0=0,hi0=N-Wq;Zb i=a;i<b;i++Qn=Uo];lo0=Xh lo0,Kc-i+a);hi0=Yz hi0,Qh-i+a)Yy v:V8[u])if(Vy<a)lo0=Xh lo0,Vy+1)Yy U2)if(Vy>=b)hi0=Yz hi0,Vy-Wq);Vk lo0>hi0)Yb Zc l=Um(a-1),h=Um(b);Z4 Xn=Vw i,Zc j){Zk z=sr(i,j);Zd Zc(z&Vd*Yj*Ki-Zc(z Vq*2.e-6;}Vh Q0=Zz*Xl*(Uy),beta0=Zz*Xl*(Uv)Vh c0=Xn(l,x)+Xn(y,h)-Xn(l,h)-Q0*Yn[a]+beta0*Ys[a];Z0 Vp=Ke Vn;Za T=therm/U7,ss=0;Zc Ws=-1;Za Yf=c0+T*baseNoise*shock[Ke Vn]-Yz 2.e-3,Z1*8)Yy k=lo0;k<=hi0+Wq;k++Xb(k>=a&&k<=b)||(k<a?k:k-Wq)<lo0||(k<a?k:k-Wq)>hi0 X2 i=Um(k-1),j=Um(k)Vh z=Xn(i,x)+Xn(y,j)-Xn(i,j)-Q0*Yn[k]+beta0*Ys[k]Vh nx=shock[(Vp+k)Vn]*T;if(z+nx>Yf)Yf=z+nx,Ws=k,ss=nx;Vk Ws<0)Yb Un=Yz
a,Ws);Uc=Xh b,Ws)-1;Kb=Ws<a?a:b;Wo;Wi=Xh 0.,ss);Yv}Vi invK,invQ Yk[12],nr Yk;Yc Ji{Vx v++Z9 n=0;Za Qe[12];Yd{if(Xt[We<-1e6 Wl x=Xt[We-Q0*res[u]Y8 t=Yz 11,n)Zs n==12&&x<=Qe[11]Zg Y7 t&&x>Qe[t-1])Qe[t]=Qe[t-1],invQ[v][t]=invQ[v][t-1],t--;Qe[t]=x;invQ[v][t]=u;n=Yz 12,n+1);}nr[v]=n;}}Vi layers;Vg origin,extension,recovery;Vg weightR,limitR,pruneR,scal;Ze array<ll,3>oldKey[24];Vi Jl;Vi tick,timeoutR;Vg caution;Vi dead Yk Yk;Vi nextK,stepK;Z6 Yr turn(Zl,Zo&w,Zi Uh&m,Zc Xp Xb w.Q3){Vo;Zd Wr*p=Js+Un,x=Kb-Un,y=Uc+1-Kb,t Yk Zs x<y){Qj(t,p,Y9*x)Qr,p+x,Y9*y);Qj(p+y,t,Y9*x);}Y4{Qj(t,p+x,Y9*y)Qr+y,p,Y9*x);Qj(p,t,Y9*y)Wr was=w.Vb;w.Vb+=Xp;ll o=Yn[Un],r=Ys[Un]Yy k=Un;k<=Uc;k++Jq=Xy;Z4&z=data0[v];Vy=k;Yn[W1=o+=z.o;Ys[W1=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Xt[k]=w.U8[v];w.D[k]=b*Xh 0,Xh l,h));Vk w.Vb Xb!was)fill(w.Y5+1,w.Y5+Un+1,0)Y8 Xu=w.Y5[Un]Yy k=Un;k<=Uc;k++)w.Y5[W1=Xu+=w.D[k]Zs!was)fill(w.Y5+Uc+2,w.Y5+N+1,Xu);Vj Xp)Ua=Uc+2;k<=N;k++)w.Y5[k]+=Xp;}s.W4;}Ze Yt chainStep(Zl,Zo&w,Zi Uh&m,Za room,Uu,Zc J1 Z9 old=w.Vt(m);oldKey[J1]={s.Xa,s.Gi,s.Ei};Z4 no=[]Wm{Yb}Y8 v=w.Vl(s,m,old,no)Zs v==w.Vf)Yb turn(s,w,m,v);room-=v*Z1;Zc cuts[3]={Un,Un+Uc+1-Kb,Uc+1}Y8 g=-1;Za low=1e5;Ua:cuts)if(k&&k<N Z9 x=Z3[k-1],y=Xy;Zk e=Zm[x][y]Vh z=(e&Xk*Ki*Yj-.002*((e Jh*Ki)Zs z<low)g=k,low=z;Vk g>0 Qn=Z3[g-1],v=Z3[g]Y8 limit=Yz J0[u],stepK)Y8 n=Yz invK,nr[v])Vh Yf=J1?-extension:0.,remain=0;Za bound=J1?-extension-limitR*scal:0.;Za ceiling=J1?pruneR*scal:0.;Uh more;Zc arg1=N,arg2=N;Zc Jm=limit+n;Zc trials=Jm?nextK:0;Zc z0=0,Wq=1;Zc a0=Z3[g-1],b0=Z3[g];Zk old=Zm[a0][b0]Yy t=0;t<trials;t+=2 Z9 z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;Zc i=g,j=g;if(z<limit)j=Yh[PREF[u*24+z]Vn];Y4 i=Yh[invQ[v][z-limit]]+1;Zc gap=Wq Zs++z0==Jm)z0=0,++Wq;if(i==j||i==j+1 X2 a=Yz i,j),b=Xh i,j)Y8 xi=i==g?a0:Uo-1],yi=i==g?b0:i==N?N:Uo],xj=j==g?a0:j?Z3[j-1]:N,yj=j==g?b0:Z3[j];Zk one=Zm[xi][yj],two=old+(i==g?Zm[xj][yj]:Zm[xi][yi]);ll po=Yn[i],pp=Ys[i],O2=Yn[j]-po,P2=Ys[j]-pp;Zc k0=i>j?Xh a+1,b-gap):Xh 0,a-gap),k1=i>j?Yz b-1,a+gap):Yz N,b+gap)Yy X0=0;X0<2;X0++Z9 k=X0?k1:k0;if(k==a||k==b Zg Uh h;Zc L=h.a=Yz a,k),D=Xh b,k),C=h.b=a+b+k-L-D;h.c=D-1;if(L==Un&&D-1==Uc&&C==cuts[1]X2 xk=k?Z3[k-1]:N,yk=k<N?Xy:N;Zk A=one+Zm[xj][yk]+Zm[xk][yi],Z=two+Zm[xk][yk];h.dGi=Zc(A&Xk-Zc(Z&Xk;h.dEi=Zc(A Jh-Zc(Z Jh;h.dC=(Yn[k]-po)*P2-(Ys[k]-pp)*O2;Za rem=room+h.dGi*Ki*Yj-.000002*h.dEi-h.dC*Zz*Xl;Zc d=w.Vt(h)Zs rem+Z1*d<=bound X2 p=w.Vl(s,h,d,no)Zs p==w.Vf||rem<=Z1*p+bound Wl Qs=room+deltaF(s,h,1,Zz)Vh gain=Qs-Z1*p;if(gain<=bound Zg array<ll,3>Wh{s.Xa+h.dC,s.Gi+h.dGi,s.Ei+h.dEi}Y8 ix=J1;Y7 ix<=Jl&&oldKey[ix]!=Wh)ix++Zs ix<=Jl Zg if(gain>0 Xb!Y1,h)Zg turn(s,w,h,p);Yv}{Z4 weak=Vw x,Zc y Xb x==N||y==N)Zd 0.;Za q=res[x]+bid[y];Zk e=Zm[x][y];Zd q-(e&Xk*Ki*Yj+.002*((e Jh*Ki);}Vh opt=Xh{weak(xi,yj),weak(xj,yk),weak(xk,yi)});gain+=Yz ceiling,weightR*opt)Zs gain<=Yf X2 x=Z3[L],y=Z3[D-1]Zs tick-dead[x][y]<timeoutR)gain-=caution*scal;if(gain<=Yf||!Y1,h)Zg Yf=gain;more=h;remain=Qs;arg1=x;arg2=y;bound=Xh bound,Yf-ceiling);}}Vk more.b Xb chainStep(s,w,more,remain,Zz,Z1,J1-1))Yv dead[arg1][arg2]=tick;}}Uh inv;inv.a=Un;inv.c=Uc;inv.b=cuts[1];inv.dC=-m.dC;inv.dGi=-Q9;inv.dEi=-Jb;turn(s,w,inv,-v);Yb}Yq Survival{Zc seen=0,n Yk,Xw Yk;Yr update(Yx){++seen Qd Qn=Xy,v=Um(k+1)Zs n[u]&&Xw[u]==v)n[u]++;Y4 n[u]=1,Xw[u]=v;}}Za strength Y2 Ka n[a]&&Xw[a]==b?Yz 1.,Za(n[a])/Xh seen,1)):0.;}}Wa;Yq Trellis{using U64=Zw;Ze Ub M=3841,H=8192,K=12288,J=4096;Yq Arc
{J3 v,prev;};Yq Front{Zc tail,Y3;Za score;};Yq Set{U64 Wh;Zc head;ll Wb;U64 sig;};Yq Map{Set Wu[M+1]Y8 Y0=0;Zc Qz[H]={};X5 Wv[4][J],Y3[4][M+1];Yr Wy){Y0=0;memset(Qz,0,sizeof(Qz));memset(Wv,0,sizeof Wv)Wr slot(U64 x){Z0 g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Y7 Qz[g]&&Wu[Qz[g]].Wh!=x)g=(g+1)&(H-1);Zd g Wr add(U64 x,U64 sig=0 Z9&i=Qz[slot(x)]Zs!i){i=++Y0;Wu[i]={x,-1,0,sig}Yy b=0;b<4;b++){Z4&w=Wv[b][(sig>>(b*12))&(J-1)];Y3[b][i]=w;w=i;}}Zd i;}}tables[2];Front line[2][K];Arc choice Yk[K];X5 p[M]Yk;U64 Wh[512],U5[M],tag Yk,trace[M]Y8 n=0;Zc Ww=3840;Za Xu=0.283,Y3=Xu;Trellis(){RNG r(93979)Yy z=0;z<512;z++){Wh[z]=(Ke&~511ull)|z;if(z<505)tag[z]=Ke&~(U64(J-1)<<((z&3)*12));}}Yr save(Yx,Za Ux Xb Ux<Y3||n>=Ww||n>=M-1)Zd;copy_n(Js,N,p[n++]);Y3+=(.985-Xu)/Ww;}Yr solve(Zl,Za stop,Zc Wc=0,Za Zz=1.){copy_n(Js,N,p[n])Y8 r=n+1-Wc;Wx(U5,r,0);Wx(trace,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->Wy);x->Wu[x->add(0)].head=0;u[0]={N,-1,0}Vh V4=Yj*Ki;Za Yf=Wf;Zc end=-1,idx=-1;Za Wi=0;Z4 w=[&]Y2{Zk h=Zm[a][b];Zd(h&Xk*V4-(h Jh*.000002;}Y8 by[M]Qd Xb!(k&3)&&Zp>stop)Xf y->Wy)Yy j=0;j<r;j++Jq=p[j+Wc][k];U5[j]^=Wh[v];trace[j]^=tag[v];by[j]=y->add(U5[j],trace[j])Wr q=0;Zc ref=Xy,Q1=k?Z3[k-1]:N;Wi+=w(Q1,ref)-Yn[k]*PIN[ref]*Xl*Zz;Zb h=1;h<=x->Y0;h++){Set&Q4=x->Wu[h]Zs Q4.head<0 Zg Zb b=0;b<4;b++)Zb t=y->Wv[b][(Q4.sig>>(12*b))&(J-1)];t;t=y->Y3[b][t]){U64 Xp=Q4.Wh^y->Wu[t].Wh;Zc z=Xp&511 Zs(z&3)!=b||z>=N||Xp!=Wh[z]||lo[z]>k||hi[z]<k Wl Qs=-1e30;Zc arg Qt i=Q4.head;i>=0;i=u[i].Y3 Qg f=u[i].score+w(u[i].tail,z)Zs f>Qs)Qs=f,arg=i;}Qs-=Q4.Wb*PIN[z]*Xl*Zz;Set&to=y->Wu[t];to.Wb=Q4.Wb+O[z]Zs q>=K Zg choice[k][q]={(J3)z,(J3)arg};v[q]={z,to.head,Qs};to.head=q;if(t==by[r-1]Z9 Xw=k+1<N?Z3[W1:N;Za f=Qs-Wi+w(z,Xw)-w(ref,Xw)Zs f>Yf)Yf=f,end=k,idx=q;}++q;}Vk!q)Xf Qf(Je;Qf(x,y);Vk end<0)Zd;Z4 ans=Z3;Ua=end;k>=0;k--){Z4 a=choice[k][idx];idx=a.prev;ans[k]=a.v;Vk Xz(ans)&&scoreF(ans)>s.F()+Wf Xb fullCost(ans)<=B)s.Wy ans),Ym Vj Zz<2.5&&Zp<stop)solve(s,stop,Wc,Zz==1.?1.5:2.5);}}};Ze Trellis net;Yq Flow{Zw known Yk[8]={};X5 prev Yk={},place Yk={}Y8 periods=0;Za turn=1.,nov=1.,response=1.,switched=-1.;Yr observe(Yx,Za X1 Z9 dif=0,add=0,dist=0 Qd Qn=Xy,v=k==N-1?N:Z3[W1;Zw&Qz=known[u][v/64],h=Qa(v&63);dif+=v!=prev[u];add+=!(Qz&h);Qz|=h;dist+=Yz 12,abs(place[u]-k));place[u]=k;prev[u]=v;Vk++periods==1)Zd;Za z=dif+.03*N;turn+=.2*(Za(dif)/N-turn);nov+=.2*(add/z-nov)Vh movement=Ul dist/(9.*z)-(1.23-.46*X1),-.55,.55);response=exp(0.5625*movement)Vh detect=nov;if(switched<0&&X1<origin&&X1>=.18&&detect<0.07){switched=X1;origin=X1;}}}flow;Yq Pivot{Zc mode=1,extent=12,outer=5;Zc every=2048,bias=5;Za heat=.35,Xu=.28;Yq Option{ll Xa;Za Wh;Zc cut,gain,risk,Xp;};Yq List{Option a[16]Y8 n,edge;Yr put(Option q Z9 j=n++;Y7 j&&a[j-1].Wh<q.Wh)a[j]=a[j-1],--j;a[j]=q;}};Yq Pick{Uh m;Zc mid=0,Xp=0;Za Xn=0,Wh=0;};Vg jitter(Za amp,Z0 seed,Zc u,W2 amp*shock[((seed^Z0(u*509+v))*0x9e3779b9u)>>16];}Yt choose(Yx,Zi Zo&w,Zc h,Uu,Za Jk,Za scatter,Z0 seed,Pick&ans){List Xx[41],Xd[41]Y8 sizes[2]={};X8 V4=Yj*Ki;Zi Yt clean=Qsum+s.G>=1.;V5 f=Z3[h-1],t=Z3[h];Z0 base=Zm[f][t]Yy X0=0;X0<2;X0++Z9 n=X0?N-h:h;Z4 groups=X0?Xd:Xx;Zb Q5=0;Q5<=Yz n-1,extent);Q5++Z9 i=X0?h+Q5:h-Q5;Zc u=X0?Uo]:Uo-1]Zs Xc(u,h-1+X0)>8||(!Q5&&mode==2)Zg Z4&q=groups[sizes[X0]];q.n=0;q.edge=u Zs!Q5)q.put({0,0,h,0,0,0});Y4 Zb Wq=1;Wq<=Yz n-Q5,outer);Wq++Z9 c=X0?i+Wq:i-Wq;Uh m;Un=X0?h:c;Kb=i;Uc=(X0?c:h)-1 Zs!Y1,m))Xf Zc Xp=w.Vl(s,m,w.Vt(m),[]Wm{Yb})Zs Xp==
w.Vf X2 p=c?Z3[c-1]:N,d=c<N?Z3[c]:N;Z0 old=Zm[p][d]+Zm[Uo-1]][Uo]];Z0 fresh=X0?Zm[p][t]+Zm[Uo-1]][d]:Zm[p][Uo]]+Zm[f][d]Y8 g=Zc(fresh&Xk-Zc(old&Xk,r=Zc(fresh Jh-Zc(old Jh;ll money=(Yn[Uc+1]-Yn[i])*(Ys[i]-Ys[Un])-(Ys[Uc+1]-Ys[i])*(Yn[i]-Yn[Un]);q.put({money,g*V4-r*.000002-money*Zz*Xl-Xp*Z1,c,g,r,Xp});Vk q.n)++sizes[X0];}}Zb Ui<sizes[0];a++)Zb b=0;b<sizes[1];b++){Z4&x=Xx[a];Z4&y=Xd[b]Y8 u=x.edge,v=y.edge Zs(u==f&&v==t)||(mode==3&&u!=f&&v!=t)Zg Z0 e=Zm[We Y8 g=Zc(e&Xk-Zc(base&Xk,r=Zc(e Jh-Zc(base Jh Vh center=g*V4-r*.000002+Jk;Za noise=jitter(scatter,seed,Je Vh Qu-1.e-12;Ya<x.n;i++){Z4&l=x.a[i]Zs clean&&l.Wh+y.a[0].Wh<cutoff)Xf X4<y.n;j++){Z4&z=y.a[j]Zs clean&&l.Wh+z.Wh<cutoff)Xf Uh m;Un=l.cut;Uc=z.cut-1;Kb=Yh[u]+1;m.j=Vy;Q9=g+l.gain+z.gain;Jb=r+l.risk+z.risk;m.dC=l.Xa+z.Xa;Zc Xp=l.Xp+z.Xp;Za d=Uj,1,Zz)-Z1*Xp;if(d+Jk<=0 Wl Vb=d+Jk+noise;if(Vb>ans.Wh)ans={m,h,Xp,d,Vb},Qu-1.e-12;}}}Zd ans.mid!=0;}Yc apply(Zl,Zo&w,Zi Pick&ans){Z4&m=ans.m;Zc h=ans.mid;Z4 b=Z3.Yl Zs Kb<h)rotate(b+Un,b+Kb,b+h)Zs m.j>h)rotate(b+h,b+m.j,b+Uc+1);s.W6(Un,Uc);s.W4;w.update(s,m,ans.Xp);}Yt drive(Zl,Zo&w,RNG&r,Za U7,Uu Z9 h=1+U0(N-1)Zs Wt&&U0(8)<bias)h=Yz N-1,Yh[BADA[U0(Wt)]]+1);Pick a;Z0 seed=Ke Zs!choose(s,w,h,Zz,Z1,coins[seed&4095]/U7,heat/U7,seed,a))Yb apply(s,w,a)Zs!w.Vb)Ym Yv}};Yc refreshValues(Yx){Zb Ui<N;++a){BESTV[a]=-1e9;Zb c:X6[a])BESTV[a]=Xh BESTV[a],sv(a,c)*Yj V7(a,c)-gammaX*bid[c]);}}Yc mirror(Zl,Zo&w,Z0 Zu){mirrored=!mirrored;Qf(O,PIN);Qf(V8,succ);Qf(ANC_BS,DESC_BS);reverse(topo.Yl,topo.Qi);Uf Z9 l=lo[i];lo[i]=N-1-hi[i];hi[i]=N-1-l;data0[i]={Zc(O[i]),Zc(PIN[i]),X5(lo[i]),X5(hi[i])};Qf(res[i],bid[i]);xc[i]=0;X4<i;j++){Qf(SR[i*N+j],SR[j*N+i]);Qf(merit[i][j],merit[j][i]);Qf(tax[i][j],tax[j][i]);Qf(Xt[i][j],Xt[j][i]);Qf(dead[i][j],dead[j][i]);}}Zb t=0;t<Jc;t++Z9 a Yk;Wx(a,N,-1);Ye Jq=Xi.Y3[u][t]Zs v>=0)a[v]=u;}Yd Xi.Y3[u][t]=a[u];}Z4 flip=[&](Zr&x){reverse(x.p.Yl,x.p.Qi);x.W6(0,N-1);};Qf(V9,Ur)Zs Wa.seen){Survival tmp{};tmp.seen=Wa.seen;Wx(tmp.Xw,N,-1)Ug a++Z9 b=Wa.Xw[a]Zs b>=0)tmp.Xw[b]=a,tmp.n[b]=Wa.n[a];}Wa=tmp;Vk flow.periods Z9 old Yk;Wx(old,N,N)Ug a++){old[flow.prev[a]]=a;flow.place[a]=N-1-flow.place[a];}copy_n(old,N,flow.prev)Ug a++){flow.known[a][N/64]&=~(Qa(N%64))Yy b=0;b<a;b++){Z4&x=flow.known[a][b/64];Z4&y=flow.known[b][a/64]Zs((x>>(b%64))^(y>>(a%64)))&1)x^=Qa(b%64),y^=Qa(a%64);}}}flip(s);flip(BEST);w.Wy s)Qd)w.Y5[W1=w.Y5[k]+w.D[k];Ya<net.n;i++)reverse(net.p[i],net.p[i]+N)Y8 lower Yk,upper Yk;Ye Z9 a=Kc,b=Qh Yy v:V8[u])a=Xh a,Vy+1)Yy U2)b=Yz b,Vy-1);lower[u]=a;upper[u]=b;}X8 local=.47,dis=.65,Xa=.72;Yd Vx v++)if(Xt[We>-100. Z9 i=Yh[u],j=Vy;Z4 penalty=Vw a,Zc k,Zc d Z9 Ws=k-(d<k)Vh charge=Za((Yn[k]-Yn[d])*PIN[a]-(Ys[k]-Ys[d])*O[a])*Xl;Zc gap=Xh 0,Xh lower[a]-Ws,Ws-upper[a]));Zd Xa*Ul charge,-.4*scal,2.*scal)+dis*scal*Yz 1.,.24*gap);}Vh fee=Yz penalty(u,j,i),penalty(v,i+1,j));Xt[We=sv(Je*Yj-.002*rv(Je-.075*tax[We-local*(fee+scal*.55*abs(i-j)/N);}Jr;initQ(Zu);Ji;Jv;}Ze Ub archEvery=32,archLen=5;Ze constexpr Za archStart=.29,archHeat=1.3;Ze Yt arch(Zl,Zo&w,RNG&r,Za U7,Uu Qn=U0(N)Zs Wt&&U0(3)==0)u=BADA[U0(Wt)]Y8 v=tableQ[u][U0(32)]Vn;if(U0(3)==0&&nr[u]){v=u;u=invQ[v][U0(Yz nr[v],5))]Wr b=Yh[u]+1,c=Vy Zs b+2>c)Yb Zc l=Yz b,1+U0(archLen)),q=Yz N-c,1+U0(archLen))Zs U0(2))l=Ur[u]Zs U0(2))q=V9[v]Y8 a=b-l,d=c+q;if(a<0||d>N)Yb Zc lo0=Xh{b+1,Kc-4,Vu-5}),hi0=Yz{c-1,Qh+6,Vr+5})Zs hi0<lo0)Yb ll L=Uv,R=Yn[d]-Yn[c],P=Uy,Q=Ys[d]-Ys[c]Y8 Ud[d-1],i=a?Z3[a-1]:N,j=d==N?N:Z3
[d],f=Z3[b],t=Z3[c-1];Z0 add=Zm[i][f]+Zm[t][j]+Zm[We;Z0 sub=Zm[i][x]+Zm[u][f]+Zm[t][v]+Zm[y][j]Vh temp=archHeat/U7;Za Yf=0;Pivot::Pick ans;Zb h=lo0;h<=hi0;h++Z9 k=Z3[h-1],z=Z3[h];Z0 A=add+Zm[k][x]+Zm[y][z],B0=sub+Zm[k][z];Uh m;Un=a;Kb=b;m.j=c;Uc=d-1;Q9=Zc(A&Xk-Zc(B0&Xk;Jb=Zc(A Jh-Zc(B0 Jh;m.dC=(Yn[h]-Yn[b])*P-(Ys[h]-Ys[b])*L+(Ys[c]-Ys[h])*R-(Yn[c]-Yn[h])*Q;Za credit=coins[Ke&4095]*temp;Za raw=Q9*Yj*Ki-Jb*2.e-6-m.dC*Zz*Xl+credit;if(raw+Z1*w.Vt(m)<=Yf Zg Uh p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;Z4 no=[]Wm{Yb}Y8 Xx=w.Vl(s,p,w.Vt(p),no)Zs Xx==w.Vf X2 Xd=w.Vl(s,p2,w.Vt(p2),no)Zs Xd==w.Vf Wl Xp=Uj,1,Zz)+credit-Z1*(Xx+Xd)Zs Xp<=Yf||!Y1,p)||!Y1,p2)Zg Yf=Xp;ans={m,h,Xx+Xd,Xp,Xp};Vk!ans.mid)Yb Pivot::apply(s,w,ans)Zs!w.Vb)Ym Yv}Yq Drift{J3 lag[32]Yk;Zc at=0;Za ema=-1;Za observe(Yx,Zc n,Za goal,Zc changed,Za target,Za Q0 Z9 different=0,index=at++%n;Uf Qn=Uo],v=Um(i+1);different+=lag[index][u]!=v;lag[index][u]=v;Vk at<=n)Zd 1.;Za ratio=(different+.05*N)/(changed+.05*N)Vh ref=(N*(1.-exp(-target*8192*n*.46/N))+.05*N)/(goal+.05*N)Vh rel=Ul ratio/ref,.35,2.5)Zs ema<0)ema=rel;ema+=.17*(rel-ema);Zd pow(ema,Q0);}}drift;Yc anneal(Zl,X7,Za Zy,Za heat=V3,Za mu0=0.0 Xb heat>.5&&N>=50)edgePrices(V0 s.G));X8 curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;V5 mode=1,Yw=4,bias=6;X8 factor=2.09,initprice=0.71,pEnd=0.747;scan=2;term=.6;Za qq=1./QG_EST;Jj=29000/(qq*100+.002);W3){xc[i]=0;X4<N;++j)merit[i][j]=Zc(Jj*(qq*sv(i,j)-.002*rv(i,j)));}Jj*=Xl;X8 live=0.874,kept=1.4,rho=.27,lambda=.05;Za ema=-1;Zc hist Yk;Uf)hist[Uo]]=Um(i+1);V5 chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Za&d:shock Qg u=(Zv(1048576)+.5)/1048576.;d=-log(-log(u));}weightR=.9;limitR=.5;pruneR=.7;scal=Uw;layers=7;recovery=2.18;nextK=30;stepK=5;origin=.34;X8 grantW=0.76,gateW=1,radiusW=1.5;V5 freq=8;caution=.6;timeoutR=17;X8 lose=2.52;invK=stepK;if(invK&&N>=50)Ji Vh X1=0;X8 ramp=lose*1.875,pivot=.018;V5 liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Ya<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP=5;conf=1.5;Q1=.06;rent=.05;Zi Yt adapt=N>=20,Xq=heat>0.5;if(Xq){Jc=Xi.slot=0;Wx(V9,N,1);Wx(Ur,N,1);}Za Ve=0.001+38.0*Yz 0.01,Yj)Vh T0=adapt?Ve*(Xq?0.38:0.135):heat*estimateT0(s,Va,1)Vh Tend=adapt?Ve*0.055:T0*1e-4;Za U7=V3/T0,adj=0.0;long Xw=0;Za Xu=Zp,invDur=V3/Xh 1e-9,Zy-Xu);Ym long Uz=0,Vc=0;Zo win;Zr peak;Za high=-Z8;Zc arcs=0 Zj Zi Z4&Qz:succ)arcs+=Zc(Qz Yi);Zi Z0 Zu=N<50?0u:(4*arcs<N?6:13);V5 fq=15-mode;if(Zu)initQ(Zu);Yt soft=Xq&&Zu&&s.Xa<=B;if(soft){Wx(win.U8,N,4);win.Wy s);win.Q3=true;Yd if(Kc||Qh!=N-1)win.Q3=Zt}Za control=V3;Zc Wj=0;X8 extra=(Xq&&Zu)?initialExtraPrice(s):0.0;Za Z1=0.0,Zz=V3;Z4 closeWindows=[&](){soft=false Zs!Qp)Zd;Z4 p=Qx(Z3)Zs Xz(p)&&V2<=B)s.Wy p);Y4 s=BEST;Qp=0;Ym}Vh nextMerge=.625;Za reflect=.45;constexpr Za sens=.92,goalTune=1.1,startLag=.28;Ub tau=15;Ze Pivot dual;RNG pivotRng(Va.s^0xabb195c18ULL)Zj;;Vc++Xb(Vc&255)==0 Qg t=Zp;tick=1+timeoutR+Zc(Vc>>10)Zs t>Zy)Xf Za Ux=(t-Xu)*invDur;X1=Ux;if(soft&&Ux>=reflect&&Ux<.956&&!(Vc&16383)){reflect+=.25;mirror(s,win,Zu);drift.at=0;drift.ema=-1;high=-1e20;Uf)hist[Uo]]=Um(i+1);Vk soft&&Ux>=archStart&&!(Vc&(archEvery-1)))X4<Xh 1,256/archEvery);j++)Uz+=arch(s,win,Va,U7,Zz,Z1)Zs soft&&dual.mode&&Ux>=dual.Xu&&Ux<.982&&!(Vc&(dual.every-1))&&dual.drive(s,win,pivotRng,U7,Zz,Z1))++Uz;if(Xq&&Zu&&Ux>=.08+Wa.seen*.15)Wa.update(s)Zs Xq&&Zu&&!(Vc&16383))flow.observe(s,Ux)Zs Xq&&Zu)net.save(s,Ux)Zs
Xq&&Zu&&Ux>=nextMerge&&Ux<.975&&!Ue){nextMerge+=.085;Zr b=BEST;Za f=U6;net.solve(b,Zy,Xh 0,net.n-960))Zs U6>f+Wf&&U6-s.F()+Z1*Qp>(Zz-1)*(BEST.Xa-s.Xa)*Xl){s=BEST;if(soft){Qp=0;win.Wy s);}}Vk N>=20&&(Vc&16383)==0 Xb!Vc||(Vc&Vd==0)Jv;Vk Zu Xb(Vc&8191)==0)updateCoalitions(s,Va)Zs Xq&&(Vc&4095)==0 Qg f=s.F()Zs f>high){peak=s;high=f;Vk(Vc&Vd==0){Xi.save(peak);high=-Z8;}Vk(Vc&511)==0 Qn=Ja Vc>>8)%N);rerank(s,u);rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,Zu);fillQ((u+1)%N,Zu);Vk Xq)Zz=V3+initprice*extra*Xh 0.0,V3-Ux/pEnd);Vj mu0>0.0)Zz=V3+mu0*Xh 0.0,V3-1.2*Ux);Vk soft Qg u=Ux/stopsoft;if(u>=V3)closeWindows();Y4{if(Vc&&!Qp)++Wj;if(Vc&&(Vc&8191)==0){control=Ul control*exp(.10*(CH*.18-Wj/32.0)),.04,4.0);Wj=0 Zs!win.Q3&&(Vc Vn)==0)win.adjust(s);}Z1=Ve*.075*.25*control*pow(2.0/.075,u*u);}Vk adapt&&Vc&&(Vc&8191)==0 Qg rate=(Uz-Xw)/8192.0;Za decay=Zu&&Xq?fade:0.01;Za target=factor*(Zu?1.2:V3)*(Xq?0.019:0.003)*pow(decay,Ux*(1+curve*(1-Ux))*cooldown)Y8 changes=0;Uf Z9&h=hist[Uo]],v=Um(i+1);changes+=h!=v;h=v;}Za goal=N*(1-exp(-kept*target*8192/N))Vh ratio=changes/(goal+.02)Zs Xq&&Zu){ratio*=flow.response;if(Ux>=startLag)ratio*=goalTune*drift.observe(s,tau,goal,changes,target,sens);Vk ema<0)ema=ratio;ema+=(ratio-ema)*rho;Za step=Ul-lambda*log(.025+live*ema+(1-live)*rate/(target+1e-6)),-.06,.06);adj=Ul adj+step,-1.8,V3);Xw=Uz;}U7=V3/(T0*pow(Tend/T0,Ux)*exp(adj));}extension=recovery/U7;Uh m;Za Wi=-1;if(Zu&&Vc%GRate==0 Xb!heatBath(Jt,U7,Zz,soft?Z1:0,Wi)Zg}Vj Zu&&(Va.s>>60)<(Z0)mode Xb!((Va.s&7)?braid(Jt,Yw,bias):four(Jt,Yw,bias))Zg}Vj Zu&&Ja Va.s>>60))<mode+fq Xb Wm(Va.s>>48&15)<chance Xb!fan(Jt,U7,Zz,Z1*Yz 10,Qp),Wi)Zg}Vj!quick(Jt)Zg}Vj!propose(Jt,Zu)Wl d=Uj,1,Zz)Zs soft Z9 old=win.Vt(m)Vh Jk=Wi>=0?Wi:coins[X9&4095]/U7;Z4 rescue=[&](Za bump Xb X3||X1<pivot)Zd;Za grant=Jk*(lose+X1*X1*ramp)Zs X1>=origin+.01&&d+grant<=bump&&Ja Va.s>>34)&15)<freq Xb d+grant+radiusW*scal<=bump)Zd;Z4 loss=[&]Y2{if(a<0||b>=N)Zd 0.;Zc Ud[b];Zk e=Zm[x][y];Zd res[x]+bid[y]-(e&Xk*Ki*Yj+(e Jh*.000002;}Vh opt=Xh{loss(Un-1,Kb),loss(Uc,Un),loss(Kb-1,Uc+1)});grant=gateW*grant+grantW*opt;Vk d+grant>bump&&Y1,m)){Jl=X1>=origin?layers:0;if(chainStep(s,win,m,d+Jk,Zz,Z1,Jl)){++Uz Zs!Qp)Ym}}}Zs d+Jk+Z1*old<=0){rescue(0);Zh}Z4 U9=Vw x){Zd d+Jk<=Z1*x;}Y8 Xp=win.Vl(s,m,old,U9)Zs Xp==Zo::Vf||U9(Xp)Zg if(!(X3==2?fourPrec(Kd:X3?precedenceSwap(Kd:Y1,m))Xb!X3&&Zc(Va.s>>50&15)<liftR&&lift(s,m,win,Jk,Zz,Z1,Va)){Uz++Zs!Qp)Ym}Zh Vk!X3)turn(s,win,m,Xp);Y4{Vo;win.update(s,m,Xp);}}Y4{if(d<0&&d+(Wi>=0?Wi:coins[X9&4095]/U7)<=0 Zg if(!Q2(Kd Zg Vo;}Uz++Zs!Qp&&(d>0||soft||Zz!=V3)&&s.Xa<=B)Ym}closeWindows();Ym Wt=0;}Ze uint16_t J4 Yk Yk;Vi Vm=0;Yc buildNetEdges(Xb!net.n){Vm=0;Zd;}W3)memset(J4[i],0,sizeof(uint16_t)*N)Yy r=0;r<net.n;++r){Zi X5*Qz=net.p[r];Yp+1<N;++k)J4[Qz[k]][Qz[W1]++;}Vm=net.n;}Z6 Za J5 Y2{if(a<0||b<0||a>=N||b>=N||!Vm)Zd 0.0;Zd Yz V3,Za(J4[a][b])/Vm);}Yq Band{using U64=Zw;Yq Mask{U64 a,b;Mask operator&(Mask x)Ka{a&x.a,b&x.b};}Mask operator|(Mask x)Ka{a|x.a,b|x.b};}Yr mark(Zc k){(k<64?a:b)|=Qa(k&63);}Yr del(Zc k){(k<64?a:b)&=~(Qa(k&63))Wr Wv()Ka a?Xm(a):64+Xm(b)Wr pop(Xb a Z9 i=Xm(a);a&=a-1;Zd i Wr i=Xm(b)+64;b&=b-1;Zd i;}Yt has(Zc k)Ka((k<64?a:b)>>(k&63))&1 Wr Y0()Ka __builtin_popcountll(a)+__builtin_popcountll(b);}operator Yt()Ka a||b;}};Ze Mask Y5(Zc i){Zd{i<64?(Qa i)-1:~0ULL,i<=64?0ULL:(Qa(i-64))-1};}Ze Ub M=128,H=1<<16,W=1024,K=24;Yq Job{Zc at,to,early,late,Q4,Xw,Wq,Zy;ll o,p;Mask V8
,pref;};Yq Line{Mask rem,due;Zc tm,Xw;Z0 hash;Za Xn;};Yq Ed{Za raw,f;Z0 code;Zc src;J3 J6;};Yq Back{J3 father,J6;}Y8 Yw=244,degree=15,Jm=112,cap=6;Za W7=1.;Za fee=0.188,noise=.044,alpha0=.24,disp=.12;Zc cutbin[W*(K+8)]Vh margin=.11,bins=126;Za noise0[4096]Vh wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Yk={}Y8 tries=5,land=2;Za breadth=1.04,capRange=.6,wide=1.4;pair<Zc,Zc>select(Yx,X7 Z9 n=Yz{N,126,Jm/2+Zv(Jm)})Zs Qc>=chance Z9 Xu=Zv(N-n+1)Zs Zv(5)==0)Xu=Zv(2)?0:N-n;Wx(brk,N,1);Zd{Xu,Xu+n}Wr Y0=Yz land,(n+10)/11)Vh unit=Uw,cash Yk,Qs Yk;Zc ranking Yk,center[2]Y8 Xx=N,Xd Qt i=1;i<N;i++Z9 a=Uo-1],b=Uo]Vh ev=sv(Qq*Yj-.002*rv(Qq;cash[i]=(ev-grip*(res[a]+bid[b]))/unit+mix*(Vm?J5(Qq:Wa.strength(Qq);ranking[i-1]=i;}cash[0]=.5;Za g=1.e6;Zc Wv=Zv(N),V1=Zv(N)Yy r=0;r<tries;r++Z9 i=1+Zv(N-1),a=Uo-1]Y8 num=Yz J0[a],14)Zs!num X2 u=X6[a][Zv(num)]Y8 j=Yh[u]Zs!j||abs(j-i)<n/6||abs(j-i)>capRange*N Wl b=cash[i]+cash[j]+(res[a]+bid[u]-sv(a,u)*Yj+.002*rv(a,u))/unit;if(b<g)Wv=i,V1=j,g=b;}center[0]=Wv;center[1]=V1;Za fuzz=wobble*(.5+Qc)Vh w=wide*Yz N,Xh n,Zc(n*(1+Qc))))Yy i=1;i<N;++i Z9 d=N;X4<Y0;j++)d=Yz d,abs(i-center[j]))Vh z=(d*Y0-.42*n)/w;Za near=z;Qs[i]=near+breadth*cash[i]-fuzz*shock[X9 Vn];brk[i-1]=0;}J2(ranking,ranking+n-1,ranking+N-1,[&]Y2{Zd Qs[a]<Qs[b];});Yp<n-1;k++Z9 i=ranking[k];Xx=Yz i,Xx);Xd=Xh i,Xd);brk[i-1]=1;}Xx=Xh 0,Xx-1);Xd=Yz N,Xd+1)Zs Xx<n/6)Xx=0;if(N-Xd<n/6)Xd=N;Zd{Xx,Xd}Wr generation=0,tab[H]={},loc[H],own Yk,Q6[M],Us;Z0 Wh[M]Vh Xn[M][M],share[M],Q1[M],V4,unit;ll po[M],pp[M]Y8 pi[M];Job J6[M];Ed pool[W*(K+8)];Line Xv[W],after[W];Back route[M][W];Band(){RNG gen(212733)Zj Z4&x:Wh)x=gen.Y3();}Za w Y2 Zi{Zk e=Zm[a][b];Zd(e&Xk*V4-(e Jh*.000002;}Yr prepare(Yx,X7,Zc l,Zc r,Yt rev){unit=Uw;V4=Yj*Ki;Zc m=0;Wx(own,N,-1)Yy i=l;i<r;Z9 j=i+1;Y7 j<r&&!brk[j-1])++j;Job&z=J6[m++];z.at=i;z.to=j;i=j;}Us=m;if(rev)reverse(J6,J6+m);po[0]=pp[0]=pi[0]=0;Ya<m;i++){Z4&z=J6[i]Y8 a=z.at,b=z.to;Zc low=0,high=N;Wn Qn=Xy;own[u]=i;low=Xh low,Kc-k+a);high=Yz high,Qh-k+a);}z.Wq=b-a;z.early=rev?r-high-z.Wq:low-l;z.late=rev?r-low-z.Wq:high-l;z.o=Uv;z.p=Uy Zs rev)Qf(z.o,z.p);z.Q4=Z3[rev?b-1:a];z.Xw=Z3[rev?a:b-1];po[i+1]=po[i]+z.o;pp[i+1]=pp[i]+z.p;pi[i+1]=pi[i]+z.Wq;Q6[i]=i;}sort(Q6,Q6+m,Vw i,Zc j){Zd J6[i].late<J6[j].late;});Ya<m;i++)J6[Q6[i]].Zy=i;Zc Vt=l?Z3[l-1]:N,Y3=r<N?Z3[r]:N;J6[m].Xw=rev?Y3:Vt;J6[m].Q4=rev?Vt:Y3;Z4 arc=[&]Y2{Zd rev?w(b,a):w(Qq;}Yy Ui<=m;a++Qn=J6[a].Xw,b=a==m?0:a+1,v=J6[b].Q4;Za z=arc(Je;Q1[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(rev?bid[u]-res[v]:res[u]-bid[v]))+alpha0*(rev?bid[u]:res[u]));}Ya<=m;i++){Job&d=J6[i];d.pref={};d.V8={}Zs i<m)Ua=d.at;k<d.to;k++Jq=Xy Yy a:(rev?succ[v]:Vz))if(own[a]>=0&&own[a]!=i)d.V8.mark(own[a]);}Za Qe[K]Y8 nn=0,ind[K]Y8 k=i==m?0:i+1;X4<=m;j++Qg Vl=arc(d.Xw,J6[j].Q4)-Q1[j]+share[j?j-1:m]-share[i];Xn[i][j]=Vl/unit;if(Vm&&j!=m&&j!=i&&j!=k Qg ns=rev?J5(J6[j].Q4,d.Xw):J5(d.Xw,J6[j].Q4)Zs ns>0.01)Vl+=0.12*unit*ns;Vk j==m||j==i||j==k Wl z=Vl-disp*unit*(.014*abs(pi[k]-pi[j])+.2*Yz 4,Xh{0,J6[j].early-pi[k],pi[k]-J6[j].late})))Zs nn==degree&&Qe[nn-1]>=z X2 t=Yz nn,degree-1);Y7 t&&Qe[t-1]<z)Qe[t]=Qe[t-1],ind[t]=ind[t-1],--t;Qe[t]=z;ind[t]=j;nn=Yz nn+1,degree);}X4<nn;j++)d.pref.mark(ind[j]);}}Yr scan(Zl,X7,Zc l,Zc r,Yt rev,Za stop){prepare(s,Va,l,r,rev)Y8 m=Us;Line*x=Xv,*y=after;x[0]={Y5(m),Y5(m),0,m,0,0}Y8 n=1,Yf=-1,ix=0;Za high=1.e-12,low=-1.;Zc owner=0,id0=-1;Za ev=fee*unit*(.4+1.2*Qc),eta=noise*unit*1.7*Qc Vh inv=W7*
Xl/unit;ev/=unit;eta/=unit;Ya<4096;i++)noise0[i]=eta*shock[X9 Vn];Yp<m&&n;k++Xb!(k&3)&&Zp>stop)Xf Zc num=0;generation++Y8 counts[256]={}Vh floor=low-margin;Mask suffix={~Y5(k+1).a&Y5(m).a,~Y5(k+1).b&Y5(m).b}Yy j=0;j<n;j++){Z4&t=x[j];Mask a=t.rem;Zc w=Q6[t.due.Wv()],expires=J6[w].late,at=t.tm;if(expires<at X2 v=t.Xw;Mask heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Y8 gaps=heads.Y0();Mask choices=(heads|J6[v].pref)&a;Zc base=heads.Wv()Zs base+1<m&&a.has(base+1))choices.mark(base+1)Zs expires==at)choices={},choices.mark(w);Y7 choices Z9 i=choices.pop();Z4&z=J6[i]Zs z.early>at||z.late<at||(i!=w&&expires<at+z.Wq)||(z.V8&a)X2 g=gaps+Zc(i&&a.has(i-1))+Zc(a.has(i+1))-1;if(g>cap Zg ll C=0;if(i!=base){Mask b=a&Y5(i);Y7 b Qn=b.Wv()Y8 e;if(u<64){U64 U5=(~b.a)&(~0ULL<<u)Zs U5){e=Xm(U5);b.a&=(~0ULL<<e);}Y4{e=64;b.a=0;}}Y4{U64 U5=(~b.b)&(~0ULL<<(u-64));e=64+Xm(U5);b.b&=(~0ULL<<(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Za d=t.Xn+Xn[v][i]-C*inv;Mask tail=a;tail.del(i)Zs tail.a==suffix.a&&tail.b==suffix.b Qg Xa=d+Xn[i][W1 Zs Xa>high)high=Xa,Yf=k,owner=j,id0=i;}Z0 h=t.hash^Wh[i]Y8 b=(h+Wh[i]*13585u)>>16;Za fit=d-ev*g+noise0[X9&4095]Zs fit<floor&&n>Yw/2&&h!=0 X2 e;if(tab[b]==generation&&pool[loc[b]].code==h&&pool[loc[b]].J6==i){e=loc[b]Zs d<=pool[e].raw Zg counts[cutbin[e]]--;}Y4 tab[b]=generation,loc[b]=e=num++Y8 bin=84+Zc(Ul(fit-low)*bins,-84.,171.));counts[bin]++;cutbin[e]=bin;pool[e]={d,fit,h,j,(J3)i};}}Zc cap=Yw,minbin=255;Y7 minbin>0&&cap>counts[minbin])cap-=counts[minbin--]Zs num>=Yw)low+=(minbin-84)/bins;Y4 low=Xh-2.5,low-.2);n Qt Ui<num&&n<Yw;a++Z9 b=cutbin[a]Zs b<minbin||(b==minbin&&--cap<0)X2 j=n++;Z4&c=pool[a]Y8 i=c.J6;Z4&z=J6[i];Z4&t=y[j];t=x[c.src];route[k][j]={(J3)c.src,(J3)i};t.Xn=c.raw;t.rem.del(i);t.due.del(z.Zy);t.tm+=z.Wq;t.Xw=i;t.hash=c.code;}Qf(x,y);Vk Yf>=0 Z9 ids[M];ids[Yf]=id0;ix=owner;Ua=Yf-1;k>=0;k--){Z4 z=route[k][ix];ids[k]=z.J6;ix=z.father;}Z4 p=Z3;Zc a=rev?r-pi[Yf+1]:l;Yp<=Yf;k++){Z4&z=J6[ids[rev?Yf-k:k]]Yy j=z.at;j<z.to;j++)p[a++]=Z3[j];Vk!Xz(p))Zd;if(V2>B)W7=Yz 32.,W7*1.35);Y4{W7=Xh 1.,W7*.91)Zs scoreF(p)>s.F()+1.e-12)s.Wy p),Ym}}}Yr apply(Zl,X7,Za stop){Y7 Zp<stop){Z4[l,r]=select(s,Va)Y8 a=r-l;scan(s,Va,l,l+a,Zv(2),stop);}}};Yc polish(Zl,Za Zy){Z7>firstSucc(N),lastPred(N);Yt improved=true;Y7 improved&&Zp<Zy){improved=Zt Zb Ui<N&&Zp<Zy;a++)Zb Wq=1;Wq<=4;Wq++)Zb dir=0;dir<2;dir++)Zb d=1;d<N;d++){Uh m;X3=0;if(dir==0){Un=a;Kb=a+Wq;Uc=Kb+d-1;}Y4{Kb=a;Uc=a+Wq-1;Un=a-d;Vk Un<0||Uc>=N||Kb>Uc)Xf Wo Zs Uj,1)>Wf&&Q2(Kd){Vo;improved=true;}Vk Zp>=Zy)Xf W3 Z9 fs=N,lp=-1;Zb v:succ[Uo]])fs=Yz fs,Vy)Yy u:V8[Uo]])lp=Xh lp,Yh[u]);firstSucc[i]=fs;lastPred[i]=lp;}Zb Ui+2<N&&Zp<Zy;++a Z9 x=Z3[a],cMax=Yz{N-1,hi[x],firstSucc[a]-1})Yy c=a+2;c<=cMax;++c Z9 y=Z3[c]Zs lo[y]>a||lastPred[c]>=a Zg Uh m{};X3=1;Un=a;Kb=-1;Uc=c;deltaSwap(Kd Zs Uj,1)>Wf&&feasibleSwap(Kd){Vo;improved=true;Xf}}}}Ym}Yc considerRoute(Zr&W8,Qo&Wg){Zr W9;W9.Wy Wg);Yt improves=W8.Xa>B?W9.Xa<W8.Xa:W9.Xa<=B&&W9.F()>W8.F()+Wf;if(improves&&Xz(Wg)){W8=std::move(W9);Yu(W8);}}Yc mergeChains(Zl,X7,Zc Xx,Zc Xd,Za costWeight){Yq Chain{Z7>jobs,required;Zf<ll>Wb{0};}Ut[2];Z7>color(N,-1),Qe(N,0)Y8 X0=0;V5 run=1+Zv(6)Yy k=Xx;k<Xd;Z9 stop=Yz Xd,k+1+Zv(run))Zj;k<stop;++k Jq=Xy;Chain&c=Ut[X0];color[v]=X0;c Qb.Zn v);Qe[v]=Zc(c Qb Yi);c.Wb.Zn c.Wb.back()+O[v]);}X0^=1;Vk Ut[1]Qb.Xe)Zd;Zb d=0;d<2;++d)Zb v:Ut[d]Qb Z9 need Qt u:Vz)if(color[u]==1-d)need=Xh need,Qe[u]);Ut[d].required.Zn need);}V5 n0
=Ut[0]Qb Yi,n1=Ut[1]Qb Yi,stride=2*(n1+1);X8 Xj=-1e100;Zf<Za>dp((n0+1)*stride,Xj);Zf<Z0 char>Ql(dp Yi,0);V5 Vt=Um(Xx-1),after=Um(Xd);X8 gainWeight=V0 s.G);Z4 arc=Vw u,W2 gainWeight*sv(Je V7(Je;};dp[0]=dp[1]=0;Ya<=n0;++i)X4<=n1;++j Z9 Wc=i*stride+2*j,k=Xx+i+j;if(dp[Wc]==Xj&&dp[Wc+1]==Xj X2 prev0=i?Ut[0]Qb[i-1]:Vt,prev1=j?Ut[1]Qb[j-1]:Vt;ll ctx=L0+Yn[Xx]+Ut[0].Wb[i]+Ut[1].Wb[j]Yy d=0;d<2;++d Z9 h=d?j:i,other=d?i:j;Zi Chain&c=Ut[d]Zs h==Zc(c Qb Yi)||c.required[h]>other X2 v=c Qb[h]Zs k<Vu||k>Vr Wl f0=dp[Wc]+arc(prev0,v),f1=dp[Wc+1]+arc(prev1,v)Y8 dest=d?Wc+3:Wc+stride;dp[dest]=Xh f0,f1)-costWeight*Za(ctx*Vv)/B;Ql[dest]=f1>f0;}}Zc i=n0,j=n1,off=i*stride+2*j;Zc d=dp[off+1]+arc(Ut[1]Qb.back(),after)>dp[off]+arc(Ut[0]Qb.back(),after);Z7>p=Z3;Ua=Xd-1;k>=Xx;--k Z9 prev=Ql[i*stride+2*j+d];p[k]=d?Ut[1]Qb[--j]:Ut[0]Qb[--i];d=prev;}Up;}Yc frontierSearch(Zl,X7,Zc Yw,Zc maxRun,Za costWeight,Za Zy){Yq Unit{Zc begin,end,earliest,latest;ll Wb,Zz;};Zf<Unit>Us;Z7>owner(N)Ug Z9 b=Yz N,a+1+Zv(maxRun));Unit u{a,b,0,N,Uv,Uy}Yy h=a;h<b;++h Jq=Z3[h];owner[v]=Us Yi;u.earliest=Xh u.earliest,Vu-(h-a));u.latest=Yz u.latest,Vr-(h-a));}Us.Zn u);a=b;}V5 n=Us Yi;Yw=Yz Yw,n);V5 masks=1<<(Yw-1),Jm=2*Yw,Wu=masks*Jm;X8 Xj=-1e100;Z7>needed(n*Yw,0)Yy Xv=0;Xv<n;++Xv)Zb t=0;t<Yw&&Xv+t<n;++t){Zi Unit&u=Us[Xv+t]Yy h=u.begin;h<u.end;++h)Zb p:V8[Z3[h]]Z9 idx=owner[p]Zs idx>=Xv&&idx!=Xv+t)needed[Xv*Yw+t]|=1<<(idx-Xv);}}X8 V4=V0 s.G);Zf<Za>link(n*(4*Yw+1))Yy Ui<n;++a)Zb b=Xh 0,a-2*Yw);b<Yz n,a+2*Yw+1);++b Z9 x=Z3[Us[a].end-1],y=Z3[Us[b].begin];link[a*(4*Yw+1)+2*Yw+b-a]=V4*sv(x,y)V7(x,y);}Zf<Za>dp(Wu,Xj),Y3(Wu);Zf<Z0 J3>back((n+1)*Wu);Z7>Y0(masks),advance(1<<Yw)Yy m=1;m<masks;++m)Y0[m]=Y0[m>>1]+(m&1)Yy m=1;m<(1<<Yw);++m)advance[m]=(m&1)?1+advance[m>>1]:0;dp[Yw-1]Qt Q7=0;Q7<n;++Q7 Xb(Q7&7)==0&&Ju;fill(Y3.Yl,Y3.Qi,Xj)Yy m=0;m<masks;++m Z9 Xv=Q7-Y0[m]Zs Xv<0||Xv>=n X2 Q8=m<<1;if(n-Xv<Yw&&(Q8>>(n-Xv))X2 Ws=Us[Xv].begin;ll ctx=L0+Yn[Ws]Yy U5=Q8;U5;U5&=U5-1){Zi Z4&u=Us[Xv+Xr(U5)];Ws+=u.end-u.begin;ctx+=u.Wb Wr Jn=((1<<Yz Yw,n-Xv))-1)&~Q8 Zj;Jn;Jn&=Jn-1 Z9 t=Xr(Jn),b=Xv+t Zs(needed[Xv*Yw+t]&~Q8)||Ws<Us[b].earliest||Ws>Us[b].latest X2 combined=Q8|(1<<t),Q5=advance[combined],dest=(combined>>(Q5+1))*Jm+Yw+t-Q5;Za Yf=Xj;Zc Q1 Qt z=0;z<Jm;++z Qg Qs=dp[m*Jm+z]Zs Qs==Xj X2 a=Xv+z-Yw;if(a>=0)Qs+=link[a*(4*Yw+1)+2*Yw+b-a]Zs Qs>Yf){Yf=Qs;Q1=m*Jm+z;}Vk Yf==Xj Zg Yf-=costWeight*Za(ctx*Us[b].Zz)/B;if(Yf>Y3[dest]){Y3[dest]=Yf;back[(Q7+1)*Wu+dest]=Q1;}}}dp.Qf(Y3)Wr z=max_element(dp.Yl,dp.Yl+Jm)-dp.Yl Zs dp[z]==Xj)Zd;Z7>p(N)Y8 end=N;Zb Q7=n;Q7>0;--Q7 Z9 Xv=Q7-Y0[z/Jm],idx=Xv+z%Jm-Yw;Zi Z4&u=Us[idx];end-=u.end-u.begin;copy(Z3.Yl+u.begin,Z3.Yl+u.end,p.Yl+end);z=back[Q7*Wu+z];}Up;}Yc exactBudget(Zl Xb N>18||s.Xa<=B)Zd;V5 Ww=1<<N;Zf<ll>ctx(Ww,L0),Yf(Ww,B+1);Zf<Z0 char>Ql(Ww);Z7>need(N,0)Jd)Zb p:Vz)Jf|=1<<p;Yf[0]Qt Vp=0;Vp<Ww;++Vp Xb Vp)ctx[Vp]=ctx[Vp&(Vp-1)]+O[Xr(Vp)]Zs Yf[Vp]>B X2 Ws=Qm(Vp)Yy Xx=(Ww-1)^Vp;Xx;Xx&=Xx-1 Jq=Xr(Xx)Zs(Jf&~Vp)||Ws<Vu||Ws>Vr Zg ll Xa=Yf[Vp]+ctx[Vp]*Wp Y8 dest=Vp|(1<<v)Zs Xa<Yf[dest]){Yf[dest]=Xa;Ql[dest]=v;}}Vk Yf.back()<=B){Z7>p(N)Y8 Vp=Ww-1;Ua=N-1;k>=0;--k){p[k]=Ql[Vp];Vp^=1<<p[k];}s.Wy p);Ym}}Yc exactBitmaskDP(Zl,Za Zy Xb N<2||N>15||Ju;V5 Ww=1<<N;Zf<ll>ctx(Ww,L0)Yy m=1;m<Ww;++m)ctx[m]=ctx[m&(m-1)]+O[Xr(m)];Z7>need(N,0)Jd)Zb u:Vz)Jf|=1<<u;Z4 Jg>{X8 NEG=-1e100;Zf<Za>dp(Zq)Ww*N,NEG);Zf<uint8_t>par(Zq)Ww*N,255)Vh cw=Zz*Xl;J9)if(!Jf&&Vu==0)dp[Zq)(1<<v)*N+v]=-cw*(Za)(L0*Wp)Yy m=1;m<Ww;++m Xb
(m&1023)==0&&Ju{}Y8 Ws=Qm(m)Zs Ws>=N Zg ll c=ctx[m];X8*Qz=&dp[Zq)m*N]Yy U5=((Ww-1)^m);U5;U5&=U5-1 Jq=Xr(U5)Zs(Jf&~m)||Ws<Vu||Ws>Vr Wl costTerm=cw*(Za)(c*Wp),Jz=NEG;Zc bestU=-1;Zb ub=m;ub;ub&=ub-1 Qn=Xr(ub)Vh Qs=Qz[u]Zs Qs<=-1e90 Wl nv=Qs+V4*sv(Je V7(Je-costTerm;if(nv>Jz){Jz=nv;bestU=u;}Vk bestU>=0){Zx idx=Zq)(m|(1<<v))*N+v;if(Jz>dp[idx]){dp[idx]=Jz;par[idx]=(uint8_t)bestU;}}}}Zc bestLast=-1;Za bestVal=NEG;J9 Qg Qs=dp[Zq)(Ww-1)*N+v]Zs Qs>bestVal){bestVal=Qs;bestLast=v;}Vk bestLast<0)Zd{};Z7>p(N)Y8 m=Ww-1,W5=bestLast;Ua=N-1;k>=0;--k){p[k]=W5;Zc prev=par[Zq)m*N+W5];m^=(1<<W5);W5=prev;}Zd p;}Vh Zz=V3;Zb iter=0;iter<5&&Zp<Zy;++iter Qg V4=V0(Ue?s.G:BEST.G));Z4 p=Qw=V2;Up Zs c>B)Zz=Yz 1e6,Zz*2.5+0.5);Vj Zz>V3)Zz=Xh V3,0.5*(V3+Zz));}}Ze Yt smallSearch(Zl,Za Zy){Z7>Wg(N),need(N)Jd)Zb u:Vz)Jf|=1<<u;Z0 visits=0;Yt stopped=Zt Z4 dfs=[&](Z4&&self,Zc k,Zc Vp,ll ctx,ll Xa,Za g,Za e)->Yr{if((++visits&4095)==0&&Zp>=Zy)stopped=true;if(stopped||Xa>B)Zd;if(k==N Qg f=logq(g)-Za(Xa)/B-0.002*e;if(f>U6){s.Wy Wg);Ym}Zd;}J9)if(!(Vp&(1<<v))&&Vr<k)Zd;J9 Xb(Vp&(1<<v))||(Jf&~Vp)||Vu>k X2 Xw=k?Wg[k-1]:-1;Wg[k]=v;self(self,k+1,Vp|(1<<v),ctx+O[v],Xa+Vv*ctx+POUT[v]*O[v],g+sv(Xw,v),e+rv(Xw,v));}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;}Yc exactWindowDP(Zl,Za Zy Xb N<=15||Ju;Zf<Z7>>C(N+1);Zf<ll>forcedO(N+1,L0)Y8 maxC=0;Yp<=N;++k){J9 Xb Vr<k)forcedO[k]+=O[v];Vj Vu<k&&Vr>=k)C[k].Zn v);}maxC=Xh maxC,Wm C[k]Yi)Zs maxC>20)Zd;}Zf<Z7>>bitOf(N+1,Z7>(N,-1));Yp<=N;++k)Zb b=0;b<Wm C[k]Yi;++b)bitOf[k][C[k][b]]=b;Z4 Jg>{Yq St{Zk Vp;X5 Xw;Za Qs;Zc Ql;};Zf<Zf<pair<X5,X5>>>trace(N+1);Zf<Zf<St>>lay(2);lay[0].Zn{0u,-1,0.0,-1});Ub HSIZE=1<<20,MAX_ST=24000;Zf<Zw>hkey(HSIZE,~0ULL);Z7>hval(HSIZE,-1),touched;touched.reserve(16384);Yp<N;++k Xb(k&7)==0&&Ju{}Y8 mustBitMask=0,Jo=-1;Z7>elig;J9)if(Vu<=k&&Vr>=k){elig.Zn v)Zs Vr==k Xb bitOf[k][v]>=0)mustBitMask|=1<<bitOf[k][v];Y4 Jo=v;}}Zc szK=Wm C[k]Yi,nextBit[22]Yy b=0;b<szK;++b)nextBit[b]=bitOf[W1[C[k][b]];Yq EI{Zc v,ob,nb;Zk preq;};Zf<EI>einf;Zb v:elig){Yt blk=Zt Zk preq Qt u:Vz Xb Qh<k X2 bu=bitOf[k][u]Zs bu>=0)preq|=1u<<bu;Y4{blk=true;Xf}Vk!blk)einf.Zn{v,bitOf[k][v],bitOf[W1[v],preq});}Z4&curL=lay[k&1];Z4&Jp=lay[!(k&1)];Jp.clear()Yy Ws:touched){hkey[Ws]=~0ULL;hval[Ws]=-1;}touched.clear()Yy si=0;si<Wm curL Yi;++si){Zi St&st=curL[si];Zk missM=(Zk)mustBitMask&~st.Vp;Zc nMiss=Qm(missM)+(Jo>=0?1:0)Zs nMiss>1 Zg ll ctx=forcedO[k];Zk mm=st.Vp,proj=0;Y7 mm Z9 b=Xr(mm);mm&=mm-1;ctx+=O[C[k][b]]Y8 nb=nextBit[b]Zs nb>=0)proj|=1u<<nb;}for(Zi Z4&ei:einf Jq=ei.v;if(ei.ob>=0&&((st.Vp>>ei.ob)&1u)Zg if(nMiss==1 Xb Jo>=0 Xb v!=Jo Zg}Vj ei.ob<0||!((missM>>ei.ob)&1u)Zg Vk(ei.preq&~st.Vp)!=0 Zg Zk nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Vh lk=st.Xw>=0?(V4*sv(st.Xw,v)V7(st.Xw,v)):0.0;Za nv=st.Qs+lk-Zz*Za(ctx*Wp)*Xl;Zw Wh=((Zw)nm<<10)|(Zw)(v+1)Y8 h=Ja Wh*0x9e3779b97f4a7c15ULL)>>(64-20));Y7 hkey[h]!=~0ULL&&hkey[h]!=Wh)h=(h+1)&(HSIZE-1)Zs hkey[h]==~0ULL){hkey[h]=Wh;hval[h]=Wm Jp Yi;touched.Zn h);Jp.Zn{nm,(X5)v,nv,si});}Y4{Zc ix=hval[h]Zs nv>Jp[ix].Qs){Jp[ix].Qs=nv;Jp[ix].Ql=si;}}}Vk Jp.Xe)Zd{}Zs Jp Yi>MAX_ST){J2(Jp.Yl,Jp.Yl+MAX_ST,Jp.Qi,[](Zi St&a,Zi St&b){Zd a.Qs>b.Qs;});Jp.U4(MAX_ST);}trace[W1.reserve(Jp Yi)Zj Z4&v:Jp)trace[W1.emplace_back(v.Xw,v.Ql);}Z4&fin=lay[N&1]Zs fin.Xe)Zd{}Y8 bi Qt i=1;i<Wm fin Yi;++i)if(fin[i].Qs>fin[bi].Qs)bi=i;Z7>ord(N)Y8 ci=bi;Ua=N;k>=1;--k){ord[k-1]=trace[k][ci].Wv;ci=trace[k][ci].V1;}Zd ord;}Vh Zz=V3;Zb it=0;it<5&&Zp<Zy;++it Qg V4=V0(Ue?s.G:BEST.G));Z4 p=Qw
=V2 Vh prevBest=U6;Up Zs c>B)Zz=Yz 1e6,Zz*2.5+0.5);Vj Zz>V3)Zz=Xh V3,0.5*(V3+Zz));Vj it>=1&&fabs(U6-prevBest)<Wf)Xf}}Zc main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;X8 TL=atof(envs("ROUTE_TL","4.75"));RNG Va(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);readAll();N=Wm Xs;L0=Xs;B=Xs;Qv.U4(N);O.U4(N);PIN.U4(N);POUT.U4(N);Qsum=0;Uf){Qv[i]=readReal();O[i]=Xs;PIN[i]=Xs;POUT[i]=Xs;Qsum+=Qv[i];anchorCost+=PIN[i]*L0+O[i]*POUT[i];}SR.assign(Zq)N*N,0)Kf<Zq)N*N;i++)SR[i]=Yz readMilli(),100000u)Kf<Zq)N*N;i++)SR[i]|=Yz readMilli(),1000u)<<17;Zc M=Wm Xs;succ.W0,{});V8.W0,{})Yy e=0;e<M;e++Qn=Wm Xs-1,v=Wm Xs-1;succ[u].Zn v);Vz.Zn u);}lo.U4(N);hi.U4(N);Uf){lo[i]=Wm Xs-1;hi[i]=Wm Xs-1;}U=Qsum+100.0*(N-1);Xl=V3/(Za)B;propagateWindows();Uf)data0[i]={Zc(O[i]),Zc(PIN[i]),X5(lo[i]),X5(hi[i])}Vh maxRowS Qt Ui<N;a++Qg m Qt b=0;b<N;b++)m=Xh m,sv(Qq);maxRowS+=m;}QG_EST=Xh V3,Qsum+0.7*maxRowS);toll=.15;slotPrices();edgePrices(V3/QG_EST);Jr;Zf<pair<string,Z7>>>Qy;Z7>edf=scheduleBy([](Zc,W2 Vs(v);})Zs edf.Xe||!Xz(edf)){V6 none(N,0);edf.clear();edfFrom(none,0,&edf);}Qy.Zn{"edf",edf})Zs N>1)Qy.Zn{"sidney",Qx(sidneyOrder(Yz TL*0.14,Zp+0.55)))})Zs N>1)Qy.Zn{"nn",scheduleBy([](Zc Xw,W2 Xw<0?1e-9*Vs(v):wEdge(Xw,v);})})Vh Qk=0;if(N>1&&N<=600)Qy.Zn{"cc",Qx(cycleCoverPath(Qk))})Zs N>10)jointSeeds(Qy,Va,TL*0.13);Zr W5;Yt have=Zt Za bestSeedF=-Z8;ll Wd=numeric_limits<ll>::Xh)Zj Z4&[name,p]:Qy Xb!Xz(p)Zg ll c=V2 Vh f=scoreF(p);Yt better=!have||(c<=B&&(Wd>B||f>bestSeedF))||(c>B&&Wd>B&&c<Wd)Zs better){W5.Wy p);have=true;bestSeedF=f;Wd=c;}Vk!have Xb!Xz(edf))Zd 1;W5.Wy edf);}Yu(W5);Yt exact=N<=10&&smallSearch(W5,TL*0.8)Zs N>=2&&!exact){exactBudget(W5)Zs N<=15)exactBitmaskDP(W5,Yz TL*0.30,Zp+0.6));Y4 exactWindowDP(W5,Yz TL*0.25,Zp+0.45))Zs W5.Xa>B){frontierSearch(W5,Va,7,1,1e10,TL*0.2)Yy pass=0;pass<8&&W5.Xa>B&&Zp<TL*0.18;++pass)mergeChains(W5,Va,0,N,1e6)Yy restart=0;W5.Xa>B&&Zp<TL*0.96;++restart){Zr attempt=W5;if(restart%3==1){Zi Z4&p=Qy[Zv(Qy Yi)].V1;if(Xz(p))attempt.Wy p);}budgetPhase(attempt,Va,Yz TL*0.96,Zp+TL*0.065))Zs attempt.Xa<W5.Xa)W5=std::move(attempt)Zs W5.Xa>B)frontierSearch(W5,Va,7,1+Zv(5),1e10,TL*0.96);}}Yu(W5);{Zc mobility=0;W3)mobility+=hi[i]-lo[i]Vh cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;anneal(W5,Va,TL*(N<50?.962:cutoff),.7);W5=Ue?W5:BEST;if(N>=50&&!Ue Qg tm=Zp Zs net.n)net.solve(W5,Yz TL*.945,tm+TL*0.05));buildNetEdges()Vh preBF=U6;Ze Band w;w.apply(W5,Va,TL*.98)Zs net.n&&U6>preBF+Wf&&Zp<TL*.990){W5=BEST;net.solve(W5,Yz TL*.992,Zp+TL*0.015),Xh 0,net.n-960));}}}Zr s=Ue?W5:BEST;polish(s,TL*0.994)Zs!Ue&&Zp<TL){s=BEST;polish(s,TL);}}Qo&out=Ue?W5.p:BEST.p;string buf Qd){buf+=to_string(out[mirrored?N-1-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;}
