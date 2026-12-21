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
#define Zy pressure
#define Zz unsigned
#define Z0 price
#define Z1 deadline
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
#define Yq struct
#define Yr Zd true;
#define Ys bool
#define Yt void
#define Yu s.PP
#define Yv offerBest
#define Yw width
#define Yx Zi Zl
#define Yy ;Zb
#define Yz min(
#define Y0 else
#define Y1 Zb k
#define Y2 count
#define Y3 precedenceBlock(s
#define Y4 (Zc a,Zc b)
#define Y5 next
#define Y6 prefix
#define Y7 while(IN[IP]>='0'&&IN[IP]<=
#define Y8 while(
#define Y9 sizeof(Zc)
#define Xa ;Zc
#define Xb ){if(
#define Xc cost
#define Xd Zo::distance
#define Xe right
#define Xf empty()
#define Xg break;
#define Xh Ya a=m.a,b=m.b,c
#define Xi max(
#define Xj recent
#define Xk impossible
#define Xl 524287)
#define Xm [&](Zc
#define Xn INV_B
#define Xo __builtin_ctzll
#define Xp value
#define Xq distance
#define Xr diff
#define Xs mainPass
#define Xt __builtin_ctz
#define Xu readInt()
#define Xv second
#define Xw weight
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
#define X7 Zb j=0;j
#define X8 int16_t
#define X9 preferred
#define Va forbidden
#define Vb RNG&rng
#define Vc Zi Za
#define Vd rng.Y5()
#define Ve rng
#define Vf total
#define Vg iters
#define Vh Y0 if(
#define Vi 131071)
#define Vj ;Za
#define Vk scale
#define Vl Ze Za
#define Vm Ze Zc
#define Vn }if(
#define Vo delta
#define Vp netEdgeTotal
#define Vq &65535
#define Vr applyMove(s,m)
#define Vs mask
#define Vt >>17)
#define Vu hi[v]
#define Vv smithRatio
#define Vw before
#define Vx lo[v]
#define Vy PIN[v]
#define Vz Yh[v]
#define V0 pred[v]
#define V1 1.0/Xi 1.0,Qsum+
#define V2 fullCost(p)
#define V3 1.0
#define V4 slope
#define V5 Zi Zc
#define V6 Zg<char>
#define V7 -0.002*rv
#define V8 pred
#define V9 coalFwd
#define Ua constexpr Zc
#define Ub m.c
#define Uc x=Z5[a],y=Z5
#define Ud Z6 v++)if
#define Ue BEST.p.Xf
#define Uf Yb<N;i++
#define Ug Yy a=0;a<N;
#define Uh Move
#define Ui s.at
#define Uj a=0;a
#define Uk deltaF(s,m
#define Ul (IN[IP++]-'0')
#define Um clamp(
#define Un m.a
#define Uo considerRoute(s,p)
#define Up dGi;s.Ei+=m.dEi;s.syncGE(
#define Uq coalBwd
#define Ur units
#define Us chain
#define Ut Z6++v
#define Uu Za Z0,Za Zy
#define Uv Yo[b]-Yo[a]
#define Uw .001+38*Yz.01,Yk)
#define Ux frac
#define Uy credit
#define Uz Z5[i
#define U0 Yu[b]-Yu[a]
#define U1 accepted
#define U2 r.Z2
#define U3 IN[IP]==
#define U4 v:succ[u]
#define U5 key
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
#define Wk carry
#define Wl feasibleSamples
#define Wm Z7 Ys
#define Wn Zf Za
#define Wo (Zc)
#define Wp Y1=a;k<b;k++
#define Wq deltaBlock(s,m)
#define Wr Vy+O[v]*POUT[v]
#define Ws len
#define Wt ;}Zc
#define Wu pos
#define Wv depth
#define Ww BADN
#define Wx cells
#define Wy first
#define Wz size
#define W0 init(
#define W1 >>32)
#define W2 assign(N
#define W3 k+1]
#define W4 Zc v){Zd
#define W5 Yb<N;++i
#define W6 Xc+=m.dC;s.Gi+=m.Up)
#define W7 cur
#define W8 rebuild
#define W9 freeAll
#define Qa prevDepth
#define Qb costPrice
#define Qc incumbent
#define Qd candidate
#define Qe 1ULL<<
#define Qf .jobs
#define Qg ){Za
#define Qh Ve.uni()
#define Qi ;Yn<N;k++
#define Qj rank
#define Qk row
#define Ql swap
#define Qm prev
#define Qn hi[u]
#define Qo end()
#define Qp memcpy
#define Qq coverBound
#define Qr val
#define Qs parent
#define Qt __builtin_popcount
#define Qu Ya u
#define Qw Zi Z8>
#define Qx win.Vf
#define Qy a,b)
#define Qz ;memmove(p
#define Q0 =0;Zb
#define Q1 cutoff=Xi 0.,ans.U5-noise)-center
#define Q2 solveLinear(V4,Z0)Zr p.Xf)Xg ll c
#define Q3 repairToward
#define Q4 seeds
#define Q5 alpha
#define Q6 prior
#define Q7 feasibleMove
#define Q8 from
#define Q9 coin
#define Ja shift
#define Jb dueOrder
#define Jc layer
#define Jd selected
#define Je m.dGi
#define Jf Zc((
#define Jg m.dEi
#define Jh Xj.Y2
#define Ji u,v)
#define Jj need[v]
#define Jk solveLinear=[&](Za V4,Za Z0)->Z8
#define Jl >>19)
#define Jm prepareIncoming()
#define Jn edgeScale
#define Jo extension
#define Jp span
#define Jq available
#define Jr mustFresh
#define Js nxtL
#define Jt Ya v
#define Ju m.b
#define Jv makeCandidates()
#define Jw Z5.data()
#define Jx s,Ve,m
#define Jy Zp>=Z1)Zd
#define Jz refreshValues(s);refreshBad(s)
#define J0 v=0;Y7'9')v=v*10
#define J1 x=Z5[p1],y=Z5[p2
#define J2 Yg Xh=m.j,d=Ub+1
#define J3 bestV
#define J4 PREFN
#define J5 nth_element
#define J6 short
#define J7 netEdgeFreq
#define J8 netStrength
#define J9 job
#define Ka Ze Z8
#define Kb Ze Ys
#define Kc Zi{Zd
#define Kd lo[u]
#define Ke s,m)
#define Kf r.Y5()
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
#define Kr Y4{Zd(a<0||b<0)
#define Ks changed
#define Kt .000002
#define Ku ranking
#define Kv choices
#define Kw scheduleBy(
#define Kx (Zk)
#define Ky Zn v)
#define Kz Zl,Zo&w
#define K0 Xj.Y5[u][
#define K1 Z0=Yz 1e6,Z0*2.5+0.5);Vh Z0
#define K2 succ
#define K3 flow
#define K4 remCount
#define K5 lambda
#define K6 precedenceSwap
#define K7 timeoutR
#define K8 gain
#define K9 trace
#define Ha high
#define Hb unit
#define Hc generation
#define Hd minbin
#define He improved
#define Hf costWeight
#define Hg frontierSearch
#define Hh true;
#define Hi Za Z1
#define Hj >>16
#define Hk ~0ULL
#define Hl back()
#define Hm N-1
#define Hn template<class
#define Ho Xs&&Zu
#define Hp N;++k
#define Hq crossed[u]
#define Hr bitOf[k]
#define Hs pair<Zc,Zc
#define Ht b=0;b
#define Hu temp+(b-a)
#define Hv Ya p1=Un,p2=Ub
#define Hw Uh m Zr!propose(Jx)Wn d=Uk
#define Hx Za)Gi*0.001;E=(Za)Ei*0.001
#define Hy ;Jg=Jf n1 Vt+(n2 Vt+(n3 Vt
#define Hz Jg+=Jf t Vt+(z Vt)-Jf l Vt
#define H0 Wk>=0?Wk:coins[Vd&4095]/U9
#define H1 (branch?Xv:Z4)
#define H2 Zi Yg Xh=Ub,lenA=b-a,lenB
#define H3 seen
#define H4 )Zr
#define H5 ==0
#define H6 ){Z3
#define H7 s.Xc
#define H8 ]Zr v<0)Yc
#define H9 Yx,RNG&r,Uh&m
#define La ;Zk e=Zm[x][y]
#define Lb Uo Zr c>B)K1>V3)Z0=Xi V3
#define Lc ctx
#define Ld ANC_W
#define Le indeg
#define Lf place
#define Lg fresh
#define Lh merit
#define Li chainStep
#define Lj Z7 Za
#define Lk Yc Zc
#define Ll dest]
#define Lm Zg<Za
#define Ln std::move
#define Lo Zf if(
#define Lp refresh(s
#define Lq Z5.Yl
#define Lr Z0,Zy
#define Ls net.n
#define Lt tableQ[u]
#define Lu [i])
#define Lv Xm i,Zc j
#define Lw -Jf o1 Vt+(o2 Vt+(o3 Vt
#define Lx Zr t>Z1)Xg Za Ux=(t-Xx)
#define Ly w=Xi 0,Xi LOK[j]-sh,HIK
#define Lz Zc(PIN Lu,X8(lo Lu,X8(hi Lu
#define L1 PIN
#define L2 ANC_BS
#define L3 DESC_BS
#define L4 placed
#define L5 listSchedule
#define L6 QG_EST
#define L7 feasibleSwap
#define L8 gammaX
Yq RNG{Zw s;explicit RNG(Zw x):s(x?x:88172645463325252ULL){}Zw Y5(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Za uni(){Zd(Y5()>>11)*(V3/9007199254740992.0)Wt Z2(Zc n){Zd Wo(((Y5()W1*(Zw)Kx n)W1;}};Ze Zi char*envs(Zi char*k,Zi char*d){Zi char*v=getenv(k);Zd v?v:d;}Ze V6 IN;Ze Zx IP=0;Yd readAll(){IN.U6(1<<22);Zx Ws=0 Zj;;Xb Ws==IN Yi)IN.U6(IN Yi*2);Zx r=fread(IN.data()+Ws,1,IN Yi-Ws,stdin)Zr r==0)Xg Ws+=r;}IN.U6(Ws);IN.Zn 0);}Yd skipWs(){Y8 IN[IP]&&(U3' '||U3'\n'||U3'\r'||U3'\t'||U3'\v'||U3'\f'))IP++;}Ze ll Xu{skipWs();ll J0+Ul;Zd v;}Ze Zk readMilli(){skipWs();Zk J0+Kx Ul;v*=1000;if(U3'.'){IP++;Zk Vk=100;Y7'9'){v+=Vk*Kx Ul;Vk/=10;}}Zd v;}Vl readReal(){skipWs()Vj J0+Ul Zr U3'.'){IP++Vj f=0.1;Y7'9'){v+=Ul*f;f*=0.1;}}Zd v;}Vm N;Ze ll L0,B;Ze Lm>Qv;Ze Zg<ll>O,L1,POUT;Ze Zg<Zk>SR;Ze Zg<Z8>>K2,V8;Ka>lo,hi;Vl Qsum,U;Z7 Zk sr Kr?0u:SR[Zq)a*N+b];}Lj sv Kr?0.0:(Za)(SR[Zq)a*N+b]&0x1FFFFu)*0.001;}Lj rv Kr?0.0:(Za)(SR[Zq)a*N+b]Vt*0.001;}Lj logq(Za G){Zd U==0?0.0:log(Xi Qsum+G,Wi));}Vl Xn=V3;Lj dlogqFast(Za G,Za invQG,Za dG Xb U==0)Zd 0.0;if(invQG>V3||Qsum+G+dG<V3)Zd logq(G+dG)-logq(G)Vj x=dG*invQG;if(x>=0.05||x<=-0.05)Zd logq(G+dG)-logq(G);Zd x*(V3-x*(0.5-x*(V3/3.0-x*0.25)));}Lj fastAccept(Za z Qg zc=z>-20.0?z:-20.0;zc=zc<0.0?zc:0.0;int32_t U7=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Qp(&r,&U7,sizeof r)Vj v=z>-20.0?(Za)r:0.0;Zd z>=0.0?V3:v;}Kb mirrored;Ze ll anchorCost;Ze ll fullCost(Qw&p){ll Lc=0,c=anchorCost;Zb a:p){c+=L1[a]*Lc;Lc+=O[a];}Zd c;}Yd fullGEi(Qw&p,ll&Gi,ll&Ei){Gi=Ei=0;Yn+1<N;k++){Zk v=SR[Zq)Kn*N+p[W3];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Yd fullGE(Qw&p,Za&G,Za&E){ll Gi,Ei;fullGEi(p,Gi,Ei);G=(Hx;}Vl scoreF(Qw&p Qg G,E;fullGE(p,G,E);Zd logq(G)-(Za)V2/(Za)B-0.002*E;}Kb X2(Qw&p Xb(Zc)p Yi!=N)Yc Z8>Wu(N,-1)Qi Xb Kn<0||Kn>=N||Wu[Kn]!=-1)Yc Wu[Kn]=k;}Ye{if(Wu[u]<Kd||Wu[u]>Qn)Yc Zb U4)if(Wu[u]>=Wu[v])Yc}Yr}Yq Data{Zc o,p;X8 e,l;};Ze Data data0 Yj;Ka>topo;Vm Ld=0;Ze Zg<Zw>L2,L3;Wm isAnc Y4{Zd(L2[Zq)a*Ld+(b>>6)]>>(b&63))&1ULL;}Wm hasInter Y4{Zi Zw*da=&L3[Zq)a*Ld],*ab=&L2[Zq)b*Ld]Yy w=0;w<Ld;++w)if(da[w]&ab[w])Yr Yc}Wm canBeAdj Y4{Zd a!=b&&!isAnc(Qy&&Xi lo[a]+1,lo[b])<=Yz hi[a]+1,hi[b])&&!hasInter(Qy;}Yd propagateWindows(){Z8>Le(N,0);Ye Zb U4)Le[v]++;topo.clear();Z8>st;Ye if(!Le[u])st.Zn u);Y8!st.Xf Qu=st.Hl;st.pop_back();topo.Zn u)Yy U4)if(--Le[v]H5)st.Ky Wt W=(N+63)/64;Ld=W;Zg<Zw>desc(Zq)N*W,0),anc(Zq)N*W,0)Yy i=Hm;i>=0;i--Qu=topo[i]Yy U4){desc[Zq)u*W+v/64]|=Qe(v%64)Yy w=0;w<W;w++)desc[Zq)u*W+w]|=desc[Zq)v*W+w];}}Uf Jt=topo[i]Yy u:V0){anc[Zq)v*W+u/64]|=Qe(u%64)Yy w=0;w<W;w++)anc[Zq)v*W+w]|=anc[Zq)u*W+w];}}L2=anc;L3=desc;Z3 members=[&](Zi Zg<Zw>&bs,Zc u){Z8>out;Zb w=0;w<W;w++){Zw x=bs[Zq)u*W+w];Y8 x Ya b=Xo(x);out.Zn w*64+b);x&=x-1;}}Zd out;}Yy round=0;round<4;round++){Ys Ks=Zt Zb i=Hm;i>=0;i--Qu=topo[i];Z8>d=members(desc,u)Zr d.Xf Zf Z8>hs;Zb v:d)hs.Zn Vu);sort(hs.Yl,hs.Qo)Xa Z4=Qn Zj Zx k=0;k<hs Yi;k++)Z4=Yz Z4,hs[k]-Wo(k+1)H4 Z4<Qn){Qn=Z4;Ks=Hh}}Uf Jt=topo[i];Z8>a=members(anc,v)Zr a.Xf Zf Z8>ls;Zb u:a)ls.Zn Kd);sort(ls.rbegin(),ls.rend())Xa Z4=Vx Zj Zx k=0;k<ls Yi;k++)Z4=Xi Z4,ls[k]+Wo(k+1)H4 Z4>Vx){Vx=Z4;Ks=Hh}Vn!Ks)Xg}}Kb edfFrom(Zi V6&L4,Zc Xx,Z8>*out=nullptr){Z8>Le(N,0);Ye if(!L4[u])Zb U4)Le[v]++;Zg<Z8>>bucket(N+1);priority_queue<Hs>,Zg<Hs>>,greater<Hs>>>ready;Z3 release=Xm v,Zc k Xb Vx<=k)ready.push({Vu,v});Y0 bucket[Vx].Ky;};Ye if(!L4[u]&&Le[u]H5)release(u,Xx)Yy k=Xx;k<N;k++){Zb v:bucket[k])ready.push({Vu,v});bucket[k].clear(H4 ready.Xf)Yc Z3[h,v
]=ready.top();ready.pop(H4 h<k)Yc if(out)out->Ky Yy w:K2[v])if(--Le[w]H5)release(w,k+1);}Yr}Hn Priority,class OnPick>Ka>L5(Priority priority,OnPick onPick){Z8>incoming(N),due(N),Wj;V6 L4(N);Ut){incoming[v]=V0 Yi;++due[Vu];}Yn<Hp Ya Y2=0,cut=k Zj;cut<N;++cut){Y2+=due[cut]Zr Y2>=cut-k+1)Xg}Zc Z4=-1,Xz=k?Wj.Hl:-1;Za Xp=-Z9;Ut Xb L4[v]||incoming[v]||Vx>k||Vu>cut||Vu<k Wn x=priority(Xz,v)Zr x>Xp){Z4=v;Xp=x;}Vn Z4<0)Zd{};Wj.Zn Z4);L4[Z4]=1;--due[hi[Z4]]Yy v:K2[Z4])--incoming[v];onPick(Z4);}Zd Wj;}Ka>Kw Zi function<Za(Zc,Zc)>&priority){Zd L5(priority,[]Wo{});}Ka>Q3(Qw&desired){Z8>Qj(N)Qi)Qj[desired[k]]=k;Zd Kw Xm,W4-(Za)Qj[v];});}Vl L6=V3;Lj wEdge Y4{Zd sv(Qy-0.002*L6*rv(Qy;}Vl Vv(W4 Ko==0?1e18:(Za)Vy/(Za)Ko;}Yq Dinic{Yq E{Zc to;Za cap;Zc rev;};Zg<Zg<E>>g;Z8>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Yt add(Zc a,Zc b,Za c){g[a].Zn{b,c,Wo g[b]Yi});g[b].Zn{a,0,Wo g[a]Yi-1});}Ys bfs(Zc s,Zc t){fill(lvl.Yl,lvl.Qo,-1);lvl[s]=0;Z8>q{s}Kg<q Yi;i++)for(Z3&e:g[q[i]])if(e.cap>Wi&&lvl[e.to]<0){lvl[e.to]=lvl[q[i]]+1;q.Zn e.to);}Zd lvl[t]>=0;}Za dfs(Zc v,Zc t,Za f Xb v==t)Zd f;Zb&i=it[v];i<Wo g[v]Yi;i++){E&e=g[v][i]Zr e.cap>Wi&&lvl[e.to]==lvl[v]+1 Qg d=dfs(e.to,t,Yz f,e.cap)H4 d>Wi){e.cap-=d;g[e.to][e.rev].cap+=d;Zd d;}}}Zd 0;}Za K3(Zc s,Zc t Qg f=0;Y8 bfs(s,t)){fill(it.Yl,it.Qo,0);Y8 Za d=dfs(s,t,1e300))f+=d;}Zd f;}V6 sourceSide(Zc s){V6 H3(g Yi,0);Z8>q{s};H3[s]=1 Kg<q Yi;i++)for(Z3&e:g[q[i]])if(e.cap>Wi&&!H3[e.to]){H3[e.to]=1;q.Zn e.to);}Zd H3;}};Ka>smithWithin(Zi V6&inSet){Z8>X0(N,0);Ud(inSet[v])Zb u:V0)if(inSet[u])X0[v]++;priority_queue<pair<Za,Zc>>pq;Ud(inSet[v]&&!X0[v])pq.push({Vv(v),-v});Z8>out;Y8!pq.Xf Jt=-pq.top().Xv;pq.pop();out.Ky Yy w:K2[v])if(inSet[w]&&--X0[w]H5)pq.push({Vv(w),-w});}Zd out;}Ka>sidneyOrder(Hi){V6 rem(N,1)Xa K4=N;Z8>out;Y8 K4>0&&Zp<Z1){Z8>avail;Ud(rem[v]){Ys ok=Hh Zb u:V0)if(rem[u]){ok=Zt Xg}if(ok)avail.Ky Wt zero=-1;Zb v:avail)if(Ko==0){zero=v;Xg}if(zero>=0){out.Zn zero);rem[zero]=0;K4--;Zh}Zc J3=avail[0]Yy v:avail)if(Vv(v)>Vv(J3))J3=v;V6 A(N,0);A[J3]=1;Za K5=Vv(J3),Vk=1;Ud(rem[v])Vk+=Vy+K5*Ko Yy iter=0;iter<40;iter++Ya s=N,t=N+1;Dinic d(N+2)Vj Wu=0;Ud(rem[v]Qg w=Vy-K5*Ko Zr w>0){d.add(s,v,w);Wu+=w;}Vh w<0)d.add(v,t,-w)Yy u:V0)if(rem[u])d.add(v,u,1e300);}Za f=d.K3(s,t)Zr Wu-f<=1e-9*Vk)Xg V6 X3=d.sourceSide(s),C(N,0)Vj sp=0,so=0;Zc cnt=0;Ud(rem[v]&&X3[v]){C[v]=1;sp+=Vy;so+=Ko;cnt++;Vn!cnt||so<=0)Xg Za nl=sp/so;if(nl<=K5*(1+Wi))Xg K5=nl;A=C;}Z8>part=smithWithin(A)Yy v:part){out.Ky;rem[v]=0;K4--;}Vn K4>0)Zb v:smithWithin(rem))out.Ky;Zd out;}Yd jointSeeds(Zg<pair<string,Z8>>>&Q4,Vb,Hi){Zg<ll>extra(N*N),initial(N);Yp++u)Ut){ll inversion=Xi 0LL,Ko*L1[u]-O[u]*Vy);extra[u*N+v]=inversion;initial[v]+=inversion;}Vc prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zj Za Z0:prices Xb Zp>Z1)Xg Z3 loss=initial;Z3 Xp=Xm Xz,W4 wEdge(Xz,v)/L6-Z0*Za(loss[v])/B+0.04*Qh/N;};Z3 picked=Xm u){Ut)loss[v]-=extra[u*N+v];};Z3 Wj=L5(Xp,picked)Zr X2(Wj))Q4.Zn{"joint",Ln(Wj)});}}Ka>assignment(Zi Lm>&w,Zc n,Za sign){Vc INF=Z9;Lm>u(n+1,0),v(n+1,0),minv(n+1);Z8>p(n+1,0),way(n+1,0);V6 used(n+1)Yy i=1;i<=n;i++){p[0]=i;Zc j0=0;fill(minv.Yl,minv.Qo,INF);fill(used.Yl,used.Qo,0);do{used[j0]=1;Zc i0=p[j0],j1=0;Za Vo=INF;Vc*Qk=&w[Zq)(i0-1)*n]Yy j=1;j<=n;j++)if(!used[j]Qg W7=sign*Qk[j-1]-u[i0]-v[j]Zr W7<minv[j]){minv[j]=W7;way[j]=j0;Vn minv[j]<Vo){Vo=minv[j];j1=j;}}X7<=n;j++)if(used[j]){u[p[j]]+=Vo;v[j]-=Vo;}Y0 minv[j]-=Vo;j0=j1;}Y8 p[j0]!=0);do{Zc j1=way[j0];p[j0]=p[
j1];j0=j1;}Y8 j0);}Zd p;}Ka>cycleCoverPath(Za&Qq Ya n=N+1;Vc FORBID=-1e7;Lm>w(Zq)n*n,FORBID)Ug a++)Zb Ht<N;b++Xb!canBeAdj(Qy Zf w[Zq)a*n+b]=wEdge(Qy;}Z6 v++Xb Vx==0)w[Zq)N*n+v]=0;if(Vu==Hm)w[Zq)v*n+N]=0;}Z3 p=assignment(w,n,-1);Z8>nxt(n)Yy j=1;j<=n;j++)nxt[p[j]-1]=j-1;Qq Q0 Uj<n;a++)Qq+=w[Zq)a*n+nxt[a]];Z8>cyc(n,-1);Z3 label=[&](){fill(cyc.Yl,cyc.Qo,-1)Xa c Q0 s=0;s<n;s++)if(cyc[s]<0 Ya x=s;Y8 cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;}Zd c;}Xa ncyc=label();Y8 ncyc>1 Qg Z4=-Z9;Zc ba=-1,bb=-1;Zb Uj<n;a++Qg wa=w[Zq)a*n+nxt[a]]Yy b=a+1;b<n;b++)if(cyc[a]!=cyc[b]Qg g=w[Zq)a*n+nxt[b]]+w[Zq)b*n+nxt[a]]-wa-w[Zq)b*n+nxt[b]]Zr g>Z4){Z4=g;ba=a;bb=b;}}}Ql(nxt[ba],nxt[bb]);ncyc=label();}Z8>path;Zb x=nxt[N];x!=N;x=nxt[x])path.Zn x);Zd path;}Yq Zs{Z8>p,Wu;Zg<ll>PO,PP;ll Xc=0,Gi=0,Ei=0;Za G=0,E=0,invQG=V3;Yt syncGE(){G=(Hx;invQG=(Qsum+G>=V3)?(V3/(Qsum+G)):2.0;}Yt W0 Qw&perm){p=perm;Wu.W2,0);PO.W2+1,0);PP.W2+1,0);W8(0,Hm);Xc=V2;fullGEi(p,Gi,Ei);syncGE();}Yt W8(Zc a,Zc c){Y1=a;k<=c;k++){Wu[Kn]=k;PO[W3=PO[k]+O[Kn];PP[W3=PP[k]+L1[Kn];}}Za F()Kc logq(G)-(Za)Xc*Xn-0.002*E Wt at(Zc k)Kc(k<0||k>=N)?-1:Kn;}};Yq Uh{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z7 Yt deltaBlock(Yx,Uh&m Xh=Ub;Zc pa=Ui(a-1),x1=Z5[a],xb=Z5[b-1],y1=Z5[b],yc=Z5[c],nc=Ui(c+1);Zk o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Kh+(n2&M)+(n3&M))-Jf o1&M)+(o2&M)+(o3&M))Hy)Lw);ll OA=Uv,PA=U0,OB=Yo[c+1]-Yo[b],PB=Yu[c+1]-Yu[b];Km=OB*PA-OA*PB;}Wm precedenceBlock(H2=c-b+1;if(lenA<=lenB){Wp)Zb y:K2[X1]Ya q=Yh[y]Zr q>=b&&q<=c)Yc}}Y0{Y1=b;k<=c;k++)Zb x:V8[X1]Ya q=Yh[x]Zr q>=a&&q<b)Yc}}Yr}Wm feasibleBlock(H2=c-b+1;Wp)if(k+lenB>hi[X1])Yc Y1=b;k<=c;k++)if(k-lenA<lo[X1])Yc Zd Y3,m);}Z7 Yt applyBlock(Yg Ya*p=Jw+Un,x=Ju-Un,y=Ub+1-Ju,t Yj Zr x<y){Qp(t,p,Y9*x)Qz,p+x,Y9*y);Qp(p+y,t,Y9*x);}Y0{Qp(t,p+x,Y9*y)Qz+y,p,Y9*x);Qp(p,t,Y9*y);}s.W8(Un,Ub);}Z7 Yt deltaSwap(Yx,Uh&m Hv;Zc J1],a=Ui(p1-1),b=Z5[p1+1],c=Z5[p2-1],d=Ui(p2+1);Zk o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Kh+(n2&M)+(n3&M)+(n4&M))-Jf o1&M)+(o2&M)+(o3&M)+(o4&M))Hy+(n4 Vt)Lw+(o4 Vt);ll OM=Yo[p2]-Yo[p1+1],PM=Yu[p2]-Yu[p1+1];Km=(O[y]-O[x])*PM+O[y]*L1[x]+OM*L1[x]-O[x]*L1[y]-OM*L1[y];}Wm K6(Zi Yg Hv,J1]Yy z:K2[x]Ya q=Yh[z]Zr q>p1&&q<=p2)Yc}Zb z:V8[y]Ya q=Yh[z]Zr q>=p1&&q<p2)Yc}Yr}Wm L7(Zi Yg Hv,J1]Zr hi[x]<p2||lo[y]>p1)Yc Zd K6(Ke;}Z7 Yt applySwap(Yg){Ql(Z5[Un],Z5[Ub]);s.W8(Un,Ub);}Z7 Zc pickDist(Vb Xb N<=1)Zd 1;Zw r=Vd;Zk hi32=Kx(r W1,lo32=Kx r;Zc lim=(lo32<3435973837u)?Yz Hm,12):(Hm);Zd 1+Wo(((Zw)hi32*Kx lim)W1;}Ze Zg<Z8>>X9;Ka>PREF,J4;Vl res Yj,bid Yj,Xw Yj Yj,Q5,bPrice,L8;Vm Wv;Vl tax Yj Yj,toll;Ze ll prof Yj Yj;Vm lowP Yj,highP Yj;Yd slotPrices(){Yf Ya l=0,n=0;ll a Yj;Ud(u!=v Xb isAnc(Ji||Vu<=Kd)++l;Vh!isAnc(v,u)&&Vx<Qn)a[n++]=Ko*L1[u]-O[u]*Vy;}sort(a,a+n);ll*p=prof[u];p[l]=0;Yn<n;++k)p[l+W3=p[l+k]+a[k]Xa x=lowP[u]=Xi l,Kd),y=highP[u]=Yz l+n,Qn);ll base=*min_element(p+x,p+y+1)Yy k=x;k<=y;k++)Kn-=base;}Ye Z6 v++Ya l=Xi lowP[u],lowP[v]-1),r=Yz highP[u],highP[v]-1)Zr l>r){tax[Wh=1e5;Zh}Z3 f=Xm k){Zd prof[u][k]+prof[v][W3;};Y8 l<r Ya m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Y0 r=m;}tax[Wh=Xn*f(l);}}Yd edgePrices(Za t){Q5=.72;bPrice=.55;L8=.48;Wv=4;Yp++u)Ut)Xw[Wh=canBeAdj(Ji?sv(Ji*t-.002*rv(Ji-toll*tax[Wh:-1e9;Zb pass=0;pass<Wv;++pass){W5 Qg Z4=-1e6,Xv=Z4;X7<N;++j Qg q=pass%2?Xw[j][i]-res[j]:Xw[i][j]-bid[j]Zr q>Z4)Xv=Z4,Z4=q;Vh q>Xv)Xv=q;Vn Xv<-10)Xv=Z4<-10?0:Z4;Za&x=pass%2?bid[i]:res[i];x=.55*x+.45
*(bPrice*Xv+(1-bPrice)*Z4);}}}Yd Jv{X9.W2,{})Ug++a H6&Qk=X9[a]Yy Ht<N;++b)if(canBeAdj(Qy)Qk.Zn b)Xa Y2=Yz 24,Zc(Qk Yi));partial_sort(Qk.Yl,Qk.Yl+Y2,Qk.Qo,Xm x,Zc y){Zd Xw[a][x]-Q5*bid[x]>Xw[a][y]-Q5*bid[y];});Qk.U6(Y2);}PREF.assign(Zq)N*24,0);J4.W2,0)Ug++a){J4[a]=Wo X9[a]Yi;copy(X9[a].Yl,X9[a].Qo,PREF.Yl+Zq)a*24);}}Yq LinkHistory{Zc Y5 Yj[16]Xa Y2=0,slot=0;Yt save(Yx){W5)Y5[Uz]][slot]=Ui(i+1);slot=(slot+1)&15;Y2=Yz Y2+1,16);}};Ze LinkHistory Xj;Vm V9 Yj,Uq Yj;Vm trust Yj,active Yj,na;Vm rare,activeP;Vl conf,Q6;Yd updateCoalitions(Yx,Vb Xb N<4)Zd;Vl ev Yj,tmp Yj;Yb+1<N;++i Ya a=Uz],b=Uz+1];ev[i]=sv(Qy*Yk V7(Qy Xa freq=0;X7<Jh;j++)freq+=Xj.Y5[a][j]==b;trust[a]=freq;ev[i]+=conf*(Kj+40*Yk)*freq/16.;tmp[i]=ev[i];}na=0;trust[Z5.Hl]=0;X7<N;j++)if(trust[j]<rare)active[na++]=j;Zc qidx=((Hm)*58)/100;J5(tmp,tmp+qidx,tmp+(Hm))Vj thr=tmp[qidx]Xa Xx=0;W5 Xb i+1==N||ev[i]<thr||i-Xx+1>=16||!Zv(16)){Y1=Xx;k<=i;++k){V9[X1]=i-k+1;Uq[X1]=k-Xx+1;}Xx=i+1;}}}Vm BADA Yj,Ww=0;Vl BESTV Yj;Yd refreshBad(Yx){Ze pair<Za,Zc>U5 Yj;Zc n=0;Yn+1<Hp Ya a=X1,b=Z5[W3 Vj v=sv(Qy*Yk V7(Qy;U5[n++]={v-Xi v,BESTV[a])-L8*bid[b],a};}Ww=Xi 1,Yz n,N/10));J5(U5,U5+Ww-1,U5+n);Yb<Ww;++i)BADA[i]=U5[i].Xv;}Kb propose(Yx,Vb,Uh&m,Zz Zu=0){Zw r0=Vd;Zk b0=Kx(r0 W1,b1=Kx r0;if(N>=5&&b0<(Zu?3650722201u:2018634629u)Ya x=Wo(((Zw)b1*Kx N)W1,y;{V5 xb=Yh[BADA[((b1 Hj)*Kx Ww)Hj]],msk=-Wo((Ww!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}V5 px=Z5[x];Zi Zk cs=Yz Zu?Zu:24u,Kx J4[px]);Zw r1=Vd Xa prefDir=0;if(Zu&&Jh>=4&&(r1 W1<1073741824u Jt=Xj.Y5[px][Zv(Jh)H8 y=Vz;}Vh!cs||Kx(r1 W1<687194767u)y=Wo(((Zw)Kx r1*Kx N)W1;Y0{Zk k1=1u+Kx(((Zw)Kx r1*cs)W1 Xa entry=PREF[Zq)px*24+Zv(Wo k1)];y=Yh[entry&0xFFFF];prefDir=entry Hj;Vn Kq Zw r2=Vd Xa glim=(Zu||Kx(r2 W1<2576980378u)?Yz 6,N):N;Zc gap=1+Wo(((Zw)Kx r2*Kx glim)W1;Zi Ys lt=x<y;Ys sd=(r2&1ULL)!=0;if(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zr Zu&&((r2>>42)&7ULL)<3ULL Ya clen=sd?V9[Z5[y]]:Uq[px];gap=clen Wt a1=sd?x+1:Xi 0,x-gap+1),b1p=sd?y:x+1,c1=sd?Yz Hm,y+gap-1):y-1;Zc b2=sd?Yz x,y+gap):Xi y+1,x-gap+1);X6=0;Un=lt?a1:y;Ju=lt?b1p:b2;Ub=lt?c1:x;Wq;Yr}if(N>=3&&b1<1073741824u Ya p1=Zv(N),d=1+pickDist(Ve),p2=p1+d;if(p2>=N)Yc X6=1;Un=p1;Ub=p2;Ju=-1;deltaSwap(Ke;Yr}Zk rl=Kx(Vd W1 Xa Ws=1+(rl>=2362232013u)+(rl>=3435973837u)Zr rl>=3951369912u)Ws=4+Zv(5)Xa d=pickDist(Ve),i=Zv(N);Zi Ys fw=(Vd&1ULL)!=0;X6=0;Un=fw?i:i-d;Ju=fw?i+Ws:i;Ub=fw?i+Ws+d-1:i+Ws-1;if(Un<0||Ju<=Un||Ub<Ju||Ub>=N)Yc Wq;Yr}Wm four(Yx,Vb,Uh&m,Zc Yw,Zc bias){Zw r=Vd Xa x=Zv(N),y Zr(r&7)<2&&Ww)x=Yh[BADA[Zv(Ww)]]Xa u=Z5[x]Zr(r&24)&&J4[u])y=Yh[PREF[24*u+Zv(1+Zv(Yz 12,J4[u])))]Vq];Vh(r&32)&&Jh>=4 Jt=K0 Zv(Jh)H8 y=Vz;}Y0 y=Zv(N)Zr Kq Zc a=Yz x+1,y),c=Xi x+1,y)Xa p=1+Zv(Yw),q=1+Zv(Yw)Zr(r&192)H5)p=V9[Z5[y]],q=Uq[u]Zr((r>>12)&15)<(Zz)bias)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q;}Y0 b=a+p,d=c+q;if(a<0||b>=c||d>N)Yc X6=2;Un=a;Ju=b;Ub=d-1;m.j=c;Z3 cross=Lv Ya x=Ui(i-1),y=Ui(j-1),v=Ui(i),w=Ui(j);Zk l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);Je+=Jf t&Vi+(z&Vi)-Jf l&Vi+(h&Vi);Hz+(h Vt);};cross(a,c);cross(b,d);Km=(Yo[d]-Yo[b])*(Yu[c]-Yu[a])-(Yu[d]-Yu[b])*(Yo[c]-Yo[a]);Yr}Wm fourPrec(Zi J2;Wp)Zb v:K2[X1])if(Vz>=b&&Vz<d)Yc Y1=c;k<d;k++)Zb v:V8[X1])if(Vz>=b&&Vz<c)Yc Yr}Wm fourFeas(Zi J2;Wp)if(k+d-b>hi[X1])Yc Y1=c;k<d;k++)if(k+a-c<lo[X1])Lk step=d-c-(b-a)Zr step)Y1=b;k<c;k++)if(k+step<lo[X1]||k+step>hi[X1])Yc Zd fourPrec(Ke;}Yd fourApply(J2;Zc temp Yj;Z3 p=Jw;copy(p+a,p+b,temp);copy(p+c,p+d,Hu)Qz+a+(d-c),p+b,(c-b)*Y9);copy(temp
,Hu,p+d-(b-a));copy(Hu,Hu+(d-c),p+a);s.W8(a,d-1);}Wm Q7(Zi Yg){Zd X6==2?fourFeas(Ke:X6==0?feasibleBlock(Ke:L7(Ke;}Z7 Yt applyMove(Yg Xb X6==2)fourApply(Ke;Vh X6==0)applyBlock(Ke;Y0 applySwap(Ke;s.W6;}Lj deltaF(Zi Yg,Zc phase,Za Z0=V3 Xb phase==0)Zd-(Za)Km*Xn;Vc v=dlogqFast(s.G,Yk,(Za)Je*0.001)-Z0*(Za)Km*Xn-(Za)Jg*2e-6;Zd(H7+Km>B&&Km>0)?-Z9:v;}Vl estimateT0(Yx,Vb,Zc phase Qg sum=0;Zc cnt Q0 it=0;it<4000&&cnt<600;it++){Hw,phase)Zr d<0&&isfinite(d)){sum+=-d;cnt++;}}Zd cnt?(sum/cnt)/0.9:1e-6;}Ze Zs Kk;Vl U8=-Z9;Yd Yv(Yx Xb H7>B)Zd;Za f=s.F(H4 f>U8){U8=f;Kk=s;}}Yd budgetPhase(Zl,Vb,Hi){Zs cheapest=s;Za T0=estimateT0(s,Ve,0),T=T0,U9=V3/T,Xx=Zp Zj long it=0;H7>B;it++Xb(it&255)H5 Qg t=Zp Lx/Xi 1e-9,Z1-Xx);T=T0*pow(1e-4,Ux);U9=V3/T;}Hw,0)Zr d<0&&Qh>=fastAccept(d*U9)Lo!Q7(Ke Zf Vr Zr H7<cheapest.Xc)cheapest=s;}s=Ln(cheapest);}Yq Zo{Ze Ua Va=1000000;Ys W9=Zt Zc Vf=0,Y6 Yj={},D Yj,Wa Yj;alignas(32)X8 LOK[528],HIK[528],Xw[528];Yt adjust(Yx){Yn<Hp Ya&w=Wa[X1];w=Um w+(D[k]?2:-1),4,20);}W0 s);Yn<Hp)Y6[W3=Y6[k]+D[k];Vf=Y6[N];}Vm Xq(Zc v,Zc k){Zd Xi{0,Vx-k,k-Vu});}Yt refresh(Yx,Zc k Jt=X1;LOK[k]=Vx-k;HIK[k]=k-Vu;Xw[k]=Wa[v];D[k]=Xw[k]*Xq(v,k);}Yt W0 Yx){Yn<Hp)Lp,k)Wt Vw(Zi Uh&m)Kc Vf?Y6[Ub+1]-Y6[Un]:0;}Hn Reject>Ys run(Zc Q8,Zc to,Zc sh,Zc&Xr,Reject&Wb)Zi{Zb j0=Q8;j0<=to;j0+=16 Ya mx=0,sum=0;if(j0+15<=to){Zb j=j0;j<j0+16;j++Ya Ly[j]+sh));mx=Xi mx,w);sum+=w*Xw[j];}}Y0{Zb j=j0;j<=to;j++Ya Ly[j]+sh));mx=Xi mx,w);sum+=w*Xw[j];}Vn mx>8)Yc Xr+=sum;if(Wb(Xr))Yc}Yr}Hn Reject>Zc Vo(Zi Yg,Zc old,Reject Wb)Zi{if(W9)Zd 0;V5 a=Un,b=Ju,c=Ub;if(X6==2 Ya j=m.j,d=c+1,z=-old Zr!run(a,b-1,d-b,z,Wb)||!run(j,c,a-j,z,Wb)||!run(b,j-1,d-j-b+a,z,Wb))Zd Va;Zd z;Vn X6 Ya Uc[c],u=Xq(x,c),v=Xq(y,a)Zr Xi Ji>8)Zd Va;Zd Xw[a]*u+Xw[c]*v-D[a]-D[c]Wt Xr=-old;if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)Zd Va Zr!run(a,b-1,c-b+1,Xr,Wb)||!run(b,c,a-b,Xr,Wb))Zd Va;Zd Xr;}Yt update(Zi Yg,Zc Xr Xb W9)Zd;V5 was=Vf;Vf+=Xr;V5 a=Un,c=Ub;if(X6==1){Lp,a);Lp,c);}Y0 Y1=a;k<=c;++k)Lp,k)Zr Vf){Y1=was?a:0;k<=(was?c:Hm);++k)Y6[W3=Y6[k]+D[k]Zr was&&Xr)Y1=c+2;k<=N;k++)Y6[k]+=Xr;}}};Vl rent;Ze Vc blend=0.253,alive=1.29,valuePrice=1.16;Ze Vc drop=2.4;Yd rerank(Yx,Zc u Ya i=Kp,Y2=0;Za r=1./(Uw)Vj U5[24],Vk=0.002+100.0*Yk;Zc*Qk=PREF.data()+24*u;Zb v:X9[u]Ya j=Vz,p=Ui(j-1)Vj join=sv(Ji*Yk V7(Ji,lost=sv(p,v)*Yk V7(p,v)Xa dv=Xd(v,i+(i<j)),du=Xd(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yo[j]-Yo[i+1],pm=Yu[j]-Yu[i+1];dCv=Ko*pm-Vy*om;dCu=om*L1[u]-pm*O[u];}Y0{ll om1=Yo[i+1]-Yo[j+1],pm1=Yu[i+1]-Yu[j+1],om2=Yo[i]-Yo[j],pm2=Yu[i]-Yu[j];dCv=om1*Vy-pm1*Ko;dCu=O[u]*pm2-L1[u]*om2;}Za penV=Vk*Yz 0.5,0.06*dv)+Um 0.65*Za(dCv)*Xn,-0.5*Vk,2.0*Vk)Vj penU=Vk*Yz 0.5,0.06*du)+Um 0.65*Za(dCu)*Xn,-0.5*Vk,2.0*Vk)Xa entry=((penV<=penU?2:1)<<16)|v;Za forgone=p<0?0:lost-res[p]Vj Xp=join-rent*tax[Wh-L8*forgone-(1-L8)*bid[v]*Q5-Yz penV,penU)-Vk*(0.25*abs(i-j)/N)Zr p>=0)Xp-=Q6*Vk*(trust[p]/16.0)Zr v==X9[u].Xy())Xp+=.35*Vk;Za z=join*r,reg=z-(bid[v]+res[u])*r,di=abs(i+1-j),fee=r*tax[Wh Vj pu=dCu*(r*Xn),pv=dCv*(r*Xn)Vj Lf=Um Yz pu+.1*du,pv+.1*dv),-1.,3.)Vj win=.29*Yz 8.,.2*Yz du,dv))-.74*Yz 1.,.2*du)-.54*Yz 1.,.2*dv)Vj Lg=1.9*z+3.02*reg-1.16*Xi 0.,reg)-1.18*forgone*r-1.37*Yz 1.,fee);Lg+=win-.4*Yz 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X9[u].Xy());Lg-=alive*(p>=0?trust[p]/16.:0.);Lg-=valuePrice*(.39*Um pu,-1.,3.)+.25*Um pv,-1.,3.)-.24*Um Yz pu,pv),-1.,2.)+.71*Lf+.51*Um Lf,0.,2.));Xp=(1.-blend)*Xp*(r*4.9)+blend*Lg-drop*(i+1==j)Xa k=Y2++;Y8 k&&U5[k-1]<Xp){U5[k]=U5[k-1]
;Qk[k]=Qk[k-1];--k;}U5[k]=Xp;Qk[k]=entry;}}Vl initialExtraPrice(Yx Qg sum=0.0;Ut)sum+=abs(Za(Ko)*Yu[N]-Za(Vy)*Yo[N])*Xn;Zd Um 0.003*N/(sum+0.1),0.45,4.0);}Vm tableQ Yj[32],slotsQ[25][32];Ze Zk Zm Yj Yj;Yd fillQ(Zc u,Zz sh Ya cs=Yz sh,(Zz)J4[u]);Yb<32;++i Ya h=slotsQ[cs][i];Lt[i]=cs?PREF[u*24+h]:u;}}Yd initQ(Zz sh){Yb<=N;i++)Zm[i][N]=Zm[N][i]=0;Y1=1;k<=24;++k Qg prob=0,g=0;Zc j Q0 i=1;i<=k;++i)g+=V3/i;Yb<k;++i){prob+=g/k;g-=V3/(i+1);Y8 j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Yp++u){fillQ(u,sh);Ut)Zm[Wh=(sr(Ji&Vi+((sr(Ji Vt<<19);}}Vm oldP=2,GAP=6,coalP=3;Wm quick(Yx,Vb,Uh&m){Zw r=Vd Xa u=Jf Zw(Zk(r))*N)W1 Zr Zc(r>>Ki(r Hj Vq)*na)Hj];Vh(r&3)H5&&Ww)u=BADA[((r Hj Vq)*Ww)Hj]Xa x=Kp,e=Lt[(r>>35)&31]Xa v=e Vq;if(Jf r>>47)&7)<oldP&&Jh>=4){v=K0((r>>56)*Jh)>>8 H8 e=v Wt y=Vz Zr Kq Ys X0=x<y;Ys X3=((e Hj)&&((r>>40)&3))?Ys(e Vt:Ys(r>>42&1)Xa gap=1+Jf(r>>50 Vq)*GAP)>>14)Zr Jf r>>43)&7)<coalP)gap=X3?V9[v]:Uq[u];{if(X3?(x+Zc(X0)<Vx-8||x+Zc(X0)>Vu+8):(y-Zc(X0)<Kd-8||y-Zc(X0)>Qn+8))Yc}Zc z=X3?y+gap:x+1-gap;Zc a=Un=X0?Yz x+1,Xi 0,z)):y;Zc b=Ju=X0?(X3?y:x+1):Yz x,Xi y+1,z))Xa c=X0?Xi y,Yz N,z)):x+1;Ub=c-1;Zc i=a?Z5[a-1]:N,j=Z5[b-1],k=Z5[c-1],A=Z5[a],D=Z5[b],C=c==N?N:Z5[c];Zk g=Zm[i][D]+Zm[j][C]+Zm[k][A],h=Zm[i][A]+Zm[j][D]+Zm[k][C];Je=Zc(g&Xl-Zc(h&Xl;Jg=Zc(g Jl-Zc(h Jl;Km=(Yo[c]-Yo[b])*(U0)-(Yu[c]-Yu[b])*(Uv);Yr}Vm crossed Yj[6],xc Yj,scan;Vl term,Jn;Ze X8 Lh Yj Yj;Z7 Zc crossVal(Yx,Zc a,Zc c Qu=Z5[a-1],v=Z5[c-1],Uc[c];Zd Lh[u][y]+Lh[v][x]-Lh[u][x]-Lh[v][y];}Yd pairCuts(Yx,Zc u Ya a=Kp+1,n=0,k[6]Zr a<N)Zb z=0;z<J4[u];z++Ya b=Yh[PREF[24*u+z]Vq]Xa d=abs(b-a)Zr!b||d<2 X5 v=Z5[b-1],Uc[b]Xa A=Xd(x,b)+Xd(y,a)Xa B=Xd(u,b-1)+Xd(v,a-1)Xa g=crossVal(s,Qy-Zc(term*28000*(Za(d)/N+.16*Yz 9,Yz A,B)))H4 n>=6&&g<=k[5]X5 t=Yz n,5);Y8 t&&k[t-1]<g)k[t]=k[t-1],Hq[t]=Hq[t-1],--t;k[t]=g;Hq[t]=y;n=Yz 6,n+1);}xc[u]=n;}Wm braid(H9,Zc Yw,Zc bias Qu=U2(N),x=Kp+1 Zr!xc[u]||x>=N)Lk y=Yh[Hq[U2(1+U2(xc[u]))]]Zr x>y)Ql(x,y)Zr!x||x+1>=y)Lk a=0,b=0,c=0,d=0;Za Z4=-1e99;X7<scan;j++){Zw w=Kf Xa i=1+Jf(w W1*Yw)W1 Xa k=(w&15)<(Zz)bias?i:1+Jf(w>>8 Vq)*Yw)Hj)Xa A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zr!A||A<0||B>=C||D>=N X5 f=w&16?crossVal(s,A,C):crossVal(s,B,D);ll Xc=(Yo[D]-Yo[B])*(Yu[C]-Yu[A])-(Yu[D]-Yu[B])*(Yo[C]-Yo[A])Vj q=f-Xc*Jn;if(q>Z4)Z4=q,a=A,b=B,c=C,d=D,Km=Xc;Vn!a)Yc X6=2;Un=a;Ju=b;Ub=d-1;m.j=c;Z3 add=Lv Ya x=Uz-1],y=Z5[j-1],v=Uz],w=Z5[j];Zk l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);Je+=Jf t&Vi+(z&Vi)-Jf l&Vi+(h&Vi);Hz+(h Vt);};add(a,c);add(b,d);Yr}Vl coins[4096];Vm multiK,nShift;Wm fan(H9,Za U9,Za Z0,Za slack,Za&Wk){Zw a=Kf,b=Kf Xa u=Jf Zw(Zk(a))*N)W1 Zr Zc(a>>Ki(a Hj Vq)*na)Hj];Vh!(a&3)&&Ww)u=BADA[((a Hj Vq)*Ww)Hj]Xa i=Kp+1,e=Lt[a>>35&31],v=e Vq;if(Zc(a>>46&7)<oldP&&Jh>=4){v=K0(a>>56)*Jh>>8 H8 e=v Wt j=Vz Zr i==j||i-1==j)Yc Ys X3=e Hj&&(a>>40&3)?Ys(e Vt:Ys(a>>42&1)Zr X3?Xd(v,i-(i>j))>8:Xd(u,j-(i<=j))>8)Lk x=i==N?N:Uz],y=!j?N:Z5[j-1];ll q=Yo[j]-Yo[i],p=Yu[j]-Yu[i]Vj P=Xn*Z0*p,Q=Xn*Z0*q;Zc gap=Zc(a>>43&7)<coalP?(X3?V9[v]:Uq[u]):1+Jf(a>>50)*nShift)>>14)Xa mn=i<j?(X3?j+1:0):j+1,mx=i<j?(X3?N:i-1):i-1;if(mn>mx)Lk k=X3?Yz mx,j+gap):Xi mn,i-gap);Zk l=Zm[Wh,h=Zm[u][x]+Zm[y][v];Vc Vk=Yk*Kj;Za th=1/U9,Z4=0;Zc kept=-1;Zb t=0;t<multiK;t++Ya w=k+(X3?t:-t)Zr w>mx||w<mn)w=X3?mn+t-1:mx-t+1;if(w<mn||w>mx)Xg Zc o=w?Z5[w-1]:N,d=w<N?Z5[w]:N;Zk ge=l+Zm[y][d]+Zm[o][x],old=h+Zm[o][d]Xa dg=Zc(ge&Xl-Zc(old&Xl,dr=Zc(ge Jl-Zc(old Jl Vj Q9=coins[b&4095]*th;Za z=slack+dg*Vk-dr*2e-6-(Yo[w]-Yo Lu*P+(Yu[w]-Yu Lu*Q+Q9;if
(z>Z4){Z4=z;Wk=Q9;kept=w;Je=dg;Jg=dr;Xg}b>>=12;Vn kept<0)Yc k=kept;Un=Yz{i,j,k});Ub=Xi{i,j,k})-1;Ju=i+j+k-Un-Ub-1;Km=(Yo[k]-Yo Lu*p-(Yu[k]-Yu Lu*q;Yr}Vm maxBlock,extendC;Kb lift(Yg,Zo&w,Za Q9,Uu,RNG&r Xh=Ub+1;Ys Xe=b-a<c-b;if(Yz b-a,c-b)>4||c-a<3)Yc Zw keep[8]={};Z3&Qk=Xe?L3:L2;Z3 add=Xm v H6*p=&Qk[Ld*v]Yy z=0;z<Ld;z++)keep[z]|=p[z];}Xa l=Xe?b:a,h=Xe?c:b;Y1=Xe?a:b;k<(Xe?b:c);k++)add(X1)Xa p Yj,t Yj,n=0,f=0;Ys spread=extendC&&U2(16)<extendC;Zc Qm=-1;Zb d=0;d<h-l;d++Ya k=Xe?l+d:h-d-1,x=X1;Ys force=keep[x>>6]>>(x&63)&1 Zr!force&&spread&&k==Qm){force=Hh add(x);Vn force Xb n>=maxBlock)Yc t[n++]=x;if(spread&&((Xe?V9[x]:Uq[x])>1))Qm=k+(Xe?1:-1);}Y0 p[a+f++]=x;Vn!n||!f)Yc if(Xe){copy(Lq+a,Lq+b,p+a+f);copy(t,t+n,p+c-n);}Y0{reverse(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);copy(Lq+b,Lq+c,p+a+n)Wt dg=0,de=0,Vo=-w.Vw(m),u=Ui(a-1),v=u;ll po=Yo[a],dc Q0 i=a;i<=c;i++Ya x=i==c?Ui(c):p[i],y=Ui(i);Zk j=sr(u,x),k=sr(v,y);dg+=Zc(j&Vi-Zc(k&Vi;de+=Zc(j Vt-Zc(k Vt;u=x;v=y;if(i==c)Xg Zc d=Xd(x,i)Zr d>8)Yc Vo+=d*w.Wa[x];dc+=(po-Yo[Yh[x]])*L1[x];po+=O[x];Vn H7+dc>B||dg*Kj*Yk-de*2e-6-Z0*dc*Xn+Q9<=Zy*Vo)Yc copy(p+a,p+c,Lq+a);s.W8(a,c-1);H7+=dc;s.Gi+=dg;s.Ei+=de;s.syncGE();w.update(s,m,Vo);Yr}Vl shock[65536],therm,baseNoise;Vm lenG,keepG;Kb heatBath(H9,Za U9,Uu,Za&Wk Ya a=(Ww&&U2(4)H5)?(Yh[BADA[U2(Ww)]]+1)%N:U2(N)Xa Ws=Yz N-a,U2(16)<keepG?V9[Z5[a]]:1+U2(lenG))Xa b=a+Ws,Uc[b-1],lo0=0,hi0=N-Ws;Zb i=a;i<b;i++Qu=Uz];lo0=Xi lo0,Kd-i+a);hi0=Yz hi0,Qn-i+a)Yy v:V8[u])if(Vz<a)lo0=Xi lo0,Vz+1)Yy U4)if(Vz>=b)hi0=Yz hi0,Vz-Ws);Vn lo0>hi0)Lk l=Ui(a-1),h=Ui(b);Z3 Xp=Lv){Zk z=sr(i,j);Zd Zc(z&Vi*Yk*Kj-Zc(z Vt*2.e-6;}Vj Q5=Z0*Xn*(U0),beta0=Z0*Xn*(Uv)Vj c0=Xp(l,x)+Xp(y,h)-Xp(l,h)-Q5*Yo[a]+beta0*Yu[a];Zz Vs=Kf Vq;Za T=therm/U9,ss=0;Zc Wu=-1;Za Z4=c0+T*baseNoise*shock[Kf Vq]-Yz 2.e-3,Zy*8)Yy k=lo0;k<=hi0+Ws;k++Xb(k>=a&&k<=b)||(k<a?k:k-Ws)<lo0||(k<a?k:k-Ws)>hi0 X5 i=Ui(k-1),j=Ui(k)Vj z=Xp(i,x)+Xp(y,j)-Xp(i,j)-Q5*Yo[k]+beta0*Yu[k]Vj nx=shock[(Vs+k)Vq]*T;if(z+nx>Z4)Z4=z+nx,Wu=k,ss=nx;Vn Wu<0)Yc Un=Yz a,Wu);Ub=Xi b,Wu)-1;Ju=Wu<a?a:b;Wq;Wk=Xi 0.,ss);Yr}Vm invK,invQ Yj[12],nr Yj;Yd Jm{Z6 v++Ya n=0;Za Qj[12];Ye{if(Xw[Wh<-1e6 Wn x=Xw[Wh-Q5*res[u]Xa t=Yz 11,n)Zr n==12&&x<=Qj[11]Zf Y8 t&&x>Qj[t-1])Qj[t]=Qj[t-1],invQ[v][t]=invQ[v][t-1],t--;Qj[t]=x;invQ[v][t]=u;n=Yz 12,n+1);}nr[v]=n;}}Vm layers;Vl origin,Jo,recovery;Vl weightR,limitR,pruneR,scal;Ze array<ll,3>oldKey[24];Vm Qa;Vm tick,K7;Vl caution;Vm dead Yj Yj;Vm nextK,stepK;Z7 Yt turn(Kz,Zi Uh&m,Zc Xr Xb w.W9){Vr;Zd Wt*p=Jw+Un,x=Ju-Un,y=Ub+1-Ju,t Yj Zr x<y){Qp(t,p,Y9*x)Qz,p+x,Y9*y);Qp(p+y,t,Y9*x);}Y0{Qp(t,p+x,Y9*y)Qz+y,p,Y9*x);Qp(p,t,Y9*y)Wt was=w.Vf;w.Vf+=Xr;Zc Xx=was?w.Y6[Un]:0;ll o=Yo[Un],r=Yu[Un]Yy k=Un;k<=Ub;k++Jt=X1;Z3&z=data0[v];Vz=k;Yo[W3=o+=z.o;Yu[W3=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Xw[k]=w.Wa[v];w.D[k]=b*Xi 0,Xi l,h));w.Y6[W3=Xx+=w.D[k];Vn w.Vf Xb!was)fill(w.Y6+1,w.Y6+Un+1,0)Zr!was)fill(w.Y6+Ub+2,w.Y6+N+1,Xx);Vh Xr)Y1=Ub+2;k<=N;k++)w.Y6[k]+=Xr;}s.W6;}Kb retried;Yq Miss{Zz U5;Zc time;float Uy;};Ze Miss misses[65536];Kb Li(Kz,Zi Uh&m,Za room,Uu,Zc Wv Xb Wv==Qa)retried=Zt Zc old=w.Vw(m);oldKey[Wv]={H7,s.Gi,s.Ei};Z3 no=[]Wo{Yc}Xa v=w.Vo(s,m,old,Xm z){Zd room-Zy*z<-Jo-limitR*scal;}H4 v==w.Va)Yc turn(s,w,m,v);room-=v*Zy;Zc cuts[3]={Un,Un+Ub+1-Ju,Ub+1}Xa g=-1;Za low=1e5;Y1:cuts)if(k&&k<N Ya x=Z5[k-1],y=X1 La Vj z=(e&Xl*Kj*Yk-.002*((e Jl*Kj)-res[x]-bid[y]Zr z<low)g=k,low=z;Vn g>0 Qu=Z5[g-1],v=Z5[g]Xa limit=Yz
J4[u],stepK)Xa n=Yz invK,nr[v])Vj Z4=Wv?-Jo:0.,remain=0;Za bound=Wv?-Jo-limitR*scal:0.;Za ceiling=Wv?pruneR*scal:0.;Uh more,backup;Zc arg1=N,arg2=N;Zi Ys branch=Wv&&!retried;Za Xv=Z4,Uy=0.;Zc Jp=limit+n;Zc trials=Jp?nextK:0;Zc z0=0,Ws=1;Zc a0=Z5[g-1],b0=Z5[g];Zk old=Zm[a0][b0]Yy t=0;t<trials;t+=2 Ya z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;Zc i=g,j=g;if(z<limit)j=Yh[PREF[u*24+z]Vq];Y0 i=Yh[invQ[v][z-limit]]+1;Zc gap=Ws Zr++z0==Jp)z0=0,++Ws;if(i==j||i==j+1 X5 a=Yz i,j),b=Xi i,j)Xa xi=i==g?a0:Uz-1],yi=i==g?b0:i==N?N:Uz],xj=j==g?a0:j?Z5[j-1]:N,yj=j==g?b0:Z5[j];Zk one=Zm[xi][yj],two=old+(i==g?Zm[xj][yj]:Zm[xi][yi]);ll po=Yo[i],pp=Yu[i],O2=Yo[j]-po,P2=Yu[j]-pp;Zc k0=i>j?Xi a+1,b-gap):Xi 0,a-gap),k1=i>j?Yz b-1,a+gap):Yz N,b+gap)Yy X3=0;X3<2;X3++Ya k=X3?k1:k0;if(k==a||k==b Zf Uh h;Zc L=h.a=Yz a,k),D=Xi b,k),C=h.b=a+b+k-L-D;h.c=D-1;if(L==Un&&D-1==Ub&&C==cuts[1]Lo!w.W9&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8)X5 xk=k?Z5[k-1]:N,yk=k<N?X1:N;Zk A=one+Zm[xj][yk]+Zm[xk][yi],Z=two+Zm[xk][yk];h.dGi=Zc(A&Xl-Zc(Z&Xl;h.dEi=Zc(A Jl-Zc(Z Jl;h.dC=(Yo[k]-po)*P2-(Yu[k]-pp)*O2;Za rem=room+h.dGi*Kj*Yk-Kt*h.dEi-h.dC*Z0*Xn;Zc d=w.Vw(h)Zr rem+Zy*d<=bound X5 p=w.Vo(s,h,d,Xm z){Zd rem<=Zy*z+bound;}H4 p==w.Va||rem<=Zy*p+bound Wn Qr=room+deltaF(s,h,1,Z0)Vj K8=Qr-Zy*p;if(K8<=bound Zf array<ll,3>U5{H7+h.dC,s.Gi+h.dGi,s.Ei+h.dEi}Xa ix=Wv;Y8 ix<=Qa&&oldKey[ix]!=U5)ix++Zr ix<=Qa Lo K8>0 Xb!Y3,h)Zf turn(s,w,h,p);Yr}{Z3 weak=Xm x,Zc y Xb x==N||y==N)Zd 0.;Za q=res[x]+bid[y]La;Zd q-(e&Xl*Kj*Yk+.002*((e Jl*Kj);}Vj opt=Xi{weak(xi,yj),weak(xj,yk),weak(xk,yi)});K8+=Yz ceiling,weightR*opt)Zr K8<=H1 X5 x=Z5[L],y=Z5[D-1]Zr tick-dead[x][y]<K7)K8-=caution*scal;if(K8<=H1||!Y3,h)Lo K8>Z4 Xb branch)backup=more,Xv=Z4,Uy=remain;Z4=K8;more=h;remain=Qr;arg1=x;arg2=y;}Vh h.a!=more.a||h.b!=more.b||h.c!=more.c){backup=h;Xv=K8;Uy=Qr;}bound=Xi bound,H1-ceiling);}}Vn more.b Xb Li(s,w,more,remain,Lr,Wv-1))Yr dead[arg1][arg2]=tick;if(backup.b&&!retried){retried=Hh if(Li(s,w,backup,Uy,Lr,Wv-1))Yr}}}Uh inv;inv.a=Un;inv.c=Ub;inv.b=cuts[1];inv.dC=-Km;inv.dGi=-Je;inv.dEi=-Jg;turn(s,w,inv,-v);Yc}Yq Survival{Zc H3=0,n Yj,Xz Yj;Yt update(Yx){++H3 Qi Qu=X1,v=Ui(k+1)Zr n[u]&&Xz[u]==v)n[u]++;Y0 n[u]=1,Xz[u]=v;}}Za strength Y4 Kc n[a]&&Xz[a]==b?Yz 1.,Za(n[a])/Xi H3,1)):0.;}}Wc;Yq Trellis{using U64=Zw;Ze Ua M=3841,H=8192,K=12288,J=4096;Yq Arc{J6 v,Qm;};Yq Front{Zc tail,Y5;Za score;};Yq Set{U64 U5;Zc head;ll Wd;U64 sig;};Yq Map{Set Wx[M+1]Xa Y2=0;Zc Qk[H]={};X8 Wy[4][J],Y5[4][M+1];Yt W0){Y2=0;memset(Qk,0,sizeof(Qk));memset(Wy,0,sizeof Wy)Wt slot(U64 x){Zz g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Y8 Qk[g]&&Wx[Qk[g]].U5!=x)g=(g+1)&(H-1);Zd g Wt add(U64 x,U64 sig=0 Ya&i=Qk[slot(x)]Zr!i){i=++Y2;Wx[i]={x,-1,0,sig}Yy Ht<4;b++H6&w=Wy[b][(sig>>(b*12))&(J-1)];Y5[b][i]=w;w=i;}}Zd i;}}tables[2];Front line[2][K];Arc choice Yj[K];X8 p[M]Yj;U64 U5[512],U7[M],tag Yj,K9[M]Xa n=0;Zc Wz=3840;Za Xx=0.283,Y5=Xx;Trellis(){RNG r(93979)Yy z=0;z<512;z++){U5[z]=(Kf&~511ull)|z;if(z<505)tag[z]=Kf&~(U64(J-1)<<((z&3)*12));}}Yt save(Yx,Za Ux Xb Ux<Y5||n>=Wz||n>=M-1)Zd;copy_n(Jw,N,p[n++]);Y5+=(.985-Xx)/Wz;}Yt solve(Zl,Za stop,Zc We=0,Za Z0=1.){copy_n(Jw,N,p[n])Xa r=n+1-We;Wf(U7,r,0);Wf(K9,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->W0);x->Wx[x->add(0)].head=0;u[0]={N,-1,0}Vj V4=Yk*Kj;Za Z4=Wi;Zc end=-1,idx=-1;Za Wk=0;Z3 w=[&]Y4{Zk h=Zm[a][b];Zd(h&Xl*V4-(h Jl*Kt;}Xa by[M]Qi Xb!(k&3)&&Zp>stop)Xg y->W0)Yy j=0;j<r;j++Jt=p[j+We][k];U7[j]^=U5[v];K9[j]^=
tag[v];by[j]=y->add(U7[j],K9[j])Wt q=0;Zc ref=X1,Q6=k?Z5[k-1]:N;Wk+=w(Q6,ref)-Yo[k]*L1[ref]*Xn*Z0;Zb h=1;h<=x->Y2;h++){Set&Q8=x->Wx[h]Zr Q8.head<0 Zf Zb Ht<4;b++)Zb t=y->Wy[b][(Q8.sig>>(12*b))&(J-1)];t;t=y->Y5[b][t]){U64 Xr=Q8.U5^y->Wx[t].U5;Zc z=Xr&511 Zr(z&3)!=b||z>=N||Xr!=U5[z]||lo[z]>k||hi[z]<k Wn Qr=-1e30;Zc arg Q0 i=Q8.head;i>=0;i=u[i].Y5 Qg f=u[i].score+w(u[i].tail,z)Zr f>Qr)Qr=f,arg=i;}Qr-=Q8.Wd*L1[z]*Xn*Z0;Set&to=y->Wx[t];to.Wd=Q8.Wd+O[z]Zr q>=K Zf choice[k][q]={(J6)z,(J6)arg};v[q]={z,to.head,Qr};to.head=q;if(t==by[r-1]Ya Xz=k+1<N?Z5[W3:N;Za f=Qr-Wk+w(z,Xz)-w(ref,Xz)Zr f>Z4)Z4=f,end=k,idx=q;}++q;}Vn!q)Xg Ql(Ji;Ql(x,y);Vn end<0)Zd;Z3 ans=Z5;Y1=end;k>=0;k--H6 a=choice[k][idx];idx=a.Qm;ans[k]=a.v;Vn X2(ans)&&scoreF(ans)>s.F()+Wi Xb fullCost(ans)<=B)s.W0 ans),Ym Vh Z0<2.5&&Zp<stop)solve(s,stop,We,Z0==1.?1.5:2.5);}}};Ze Trellis net;Yq Flow{Zw known Yj[8]={};X8 Qm Yj={},Lf Yj={}Xa periods=0;Za turn=1.,nov=1.,response=1.,switched=-1.;Yt observe(Yx,Za X4 Ya dif=0,add=0,dist=0 Qi Qu=X1,v=k==Hm?N:Z5[W3;Zw&Qk=known[u][v/64],h=Qe(v&63);dif+=v!=Qm[u];add+=!(Qk&h);Qk|=h;dist+=Yz 12,abs(Lf[u]-k));Lf[u]=k;Qm[u]=v;Vn++periods==1)Zd;Za z=dif+.03*N;turn+=.2*(Za(dif)/N-turn);nov+=.2*(add/z-nov)Vj movement=Um dist/(9.*z)-(1.23-.46*X4),-.55,.55);response=exp(0.5625*movement)Vj detect=nov;if(switched<0&&X4<origin&&X4>=.18&&detect<0.07){switched=X4;origin=X4;}}}K3;Yq Pivot{Zc mode=1,extent=12,outer=5;Zc every=2048,bias=5;Za heat=.35,Xx=.28;Yq Option{ll Xc;Za U5;Zc cut,K8,risk,Xr;};Yq List{Option a[16]Xa n,edge;Yt put(Option q Ya j=n++;Y8 j&&a[j-1].U5<q.U5)a[j]=a[j-1],--j;a[j]=q;}};Yq Pick{Uh m;Zc mid=0,Xr=0;Za Xp=0,U5=0;};Vl jitter(Za amp,Zz seed,Zc u,W4 amp*shock[((seed^Zz(u*509+v))*0x9e3779b9u)Hj];}Ys choose(Yx,Zi Zo&w,Zc h,Uu,Za Q9,Za scatter,Zz seed,Pick&ans){List X0[41],Xe[41]Xa sizes[2]={};Vc V4=Yk*Kj;Zi Ys clean=Qsum+s.G>=1.;V5 f=Z5[h-1],t=Z5[h];Zz base=Zm[f][t]Yy X3=0;X3<2;X3++Ya n=X3?N-h:h;Z3 groups=X3?Xe:X0;Zb Ja=0;Ja<=Yz n-1,extent);Ja++Ya i=X3?h+Ja:h-Ja;Zc u=X3?Uz]:Uz-1]Zr Xd(u,h-1+X3)>8||(!Ja&&mode==2)Zf Z3&q=groups[sizes[X3]];q.n=0;q.edge=u Zr!Ja)q.put({0,0,h,0,0,0});Y0 Zb Ws=1;Ws<=Yz n-Ja,outer);Ws++Ya c=X3?i+Ws:i-Ws;Uh m;Un=X3?h:c;Ju=i;Ub=(X3?c:h)-1 Zr!Y3,m))Xg Zc Xr=w.Vo(s,m,w.Vw(m),[]Wo{Yc}H4 Xr==w.Va X5 p=c?Z5[c-1]:N,d=c<N?Z5[c]:N;Zz old=Zm[p][d]+Zm[Uz-1]][Uz]];Zz Lg=X3?Zm[p][t]+Zm[Uz-1]][d]:Zm[p][Uz]]+Zm[f][d]Xa g=Zc(Lg&Xl-Zc(old&Xl,r=Zc(Lg Jl-Zc(old Jl;ll money=(Yo[Ub+1]-Yo Lu*(Yu[i]-Yu[Un])-(Yu[Ub+1]-Yu Lu*(Yo[i]-Yo[Un]);q.put({money,g*V4-r*Kt-money*Z0*Xn-Xr*Zy,c,g,r,Xr});Vn q.n)++sizes[X3];}}Zb Uj<sizes[0];a++)Zb Ht<sizes[1];b++H6&x=X0[a];Z3&y=Xe[b]Xa u=x.edge,v=y.edge Zr(u==f&&v==t)||(mode==3&&u!=f&&v!=t)Zf Zz e=Zm[Wh Xa g=Zc(e&Xl-Zc(base&Xl,r=Zc(e Jl-Zc(base Jl Vj center=g*V4-r*Kt+Q9;Za noise=jitter(scatter,seed,Ji Vj Q1-1.e-12;Yb<x.n;i++H6&l=x.a[i]Zr clean&&l.U5+y.a[0].U5<cutoff)Xg X7<y.n;j++H6&z=y.a[j]Zr clean&&l.U5+z.U5<cutoff)Xg Uh m;Un=l.cut;Ub=z.cut-1;Ju=Kp+1;m.j=Vz;Je=g+l.K8+z.K8;Jg=r+l.risk+z.risk;Km=l.Xc+z.Xc;Zc Xr=l.Xr+z.Xr;Za d=Uk,1,Z0)-Zy*Xr;if(d+Q9<=0 Wn Vf=d+Q9+noise;if(Vf>ans.U5)ans={m,h,Xr,d,Vf},Q1-1.e-12;}}}Zd ans.mid!=0;}Yd apply(Kz,Zi Pick&ans H6&m=ans.m;Zc h=ans.mid;Z3 b=Lq Zr Ju<h)rotate(b+Un,b+Ju,b+h)Zr m.j>h)rotate(b+h,b+m.j,b+Ub+1);s.W8(Un,Ub);s.W6;w.update(s,m,ans.Xr);}Ys drive(Kz,RNG&r,Za U9,Uu Ya h=1+U2(Hm)Zr Ww&&U2(8)<bias)h=Yz Hm,Yh[BADA[U2(Ww)]]+1);Pick a;Zz seed=Kf Zr!choose(s,w,h,Lr,coins[seed&4095
]/U9,heat/U9,seed,a))Yc apply(s,w,a)Zr!w.Vf)Ym Yr}};Yd refreshValues(Yx){Zb Uj<N;++a){BESTV[a]=-1e9;Zb c:X9[a])BESTV[a]=Xi BESTV[a],sv(a,c)*Yk V7(a,c)-L8*bid[c]);}}Yd mirror(Kz,Zz Zu){mirrored=!mirrored;Ql(O,L1);Ql(V8,K2);Ql(L2,L3);reverse(topo.Yl,topo.Qo);Uf Ya l=lo[i];lo[i]=Hm-hi[i];hi[i]=Hm-l;data0[i]={Zc(O Lu,Lz};Ql(res[i],bid Lu;xc[i]=0;X7<i;j++){Ql(SR[i*N+j],SR[j*N+i]);Ql(Lh[i][j],Lh[j]Lu;Ql(tax[i][j],tax[j]Lu;Ql(Xw[i][j],Xw[j]Lu;Ql(dead[i][j],dead[j]Lu;}}Zb t=0;t<Jh;t++Ya a Yj;Wf(a,N,-1);Yf Jt=K0 t]Zr v>=0)a[v]=u;}Ye K0 t]=a[u];}Z3 flip=[&](Zs&x){reverse(x.p.Yl,x.p.Qo);x.W8(0,Hm);};Ql(V9,Uq)Zr Wc.H3){Survival tmp{};tmp.H3=Wc.H3;Wf(tmp.Xz,N,-1)Ug a++Ya b=Wc.Xz[a]Zr b>=0)tmp.Xz[b]=a,tmp.n[b]=Wc.n[a];}Wc=tmp;Vn K3.periods Ya old Yj;Wf(old,N,N)Ug a++){old[K3.Qm[a]]=a;K3.Lf[a]=Hm-K3.Lf[a];}copy_n(old,N,K3.Qm)Ug a++){K3.known[a][N/64]&=~(Qe(N%64))Yy Ht<a;b++H6&x=K3.known[a][b/64];Z3&y=K3.known[b][a/64]Zr((x>>(b%64))^(y>>(a%64)))&1)x^=Qe(b%64),y^=Qe(a%64);}}}flip(s);flip(Kk);w.W0 s)Qi)w.Y6[W3=w.Y6[k]+w.D[k];Yb<Ls;i++)reverse(net.p[i],net.p[i]+N)Xa lower Yj,upper Yj;Yf Ya a=Kd,b=Qn Yy v:V8[u])a=Xi a,Vz+1)Yy U4)b=Yz b,Vz-1);lower[u]=a;upper[u]=b;}Vc local=.47,dis=.65,Xc=.72;Ye Ud(Xw[Wh>-100. Ya i=Kp,j=Vz;Z3 penalty=Xm a,Zc k,Zc d Ya Wu=k-(d<k)Vj charge=Za((Yo[k]-Yo[d])*L1[a]-(Yu[k]-Yu[d])*O[a])*Xn;Zc gap=Xi 0,Xi lower[a]-Wu,Wu-upper[a]));Zd Xc*Um charge,-.4*scal,2.*scal)+dis*scal*Yz 1.,.24*gap);}Vj fee=Yz penalty(u,j,i),penalty(v,i+1,j));Xw[Wh=sv(Ji*Yk-.002*rv(Ji-.075*tax[Wh-local*(fee+scal*.55*abs(i-j)/N);}Jv;initQ(Zu);Jm;Jz;}Ze Ua archEvery=32,archLen=5;Ze constexpr Za archStart=.29,archHeat=1.3;Kb arch(Kz,RNG&r,Za U9,Uu Qu=U2(N)Zr Ww&&U2(3)H5)u=BADA[U2(Ww)]Xa v=Lt[U2(32)]Vq;if(U2(3)H5&&nr[u]){v=u;u=invQ[v][U2(Yz nr[v],5))]Wt b=Kp+1,c=Vz Zr b+2>c)Lk l=Yz b,1+U2(archLen)),q=Yz N-c,1+U2(archLen)H4 U2(2))l=Uq[u]Zr U2(2))q=V9[v]Xa a=b-l,d=c+q;if(a<0||d>N)Lk lo0=Xi{b+1,Kd-4,Vx-5}),hi0=Yz{c-1,Qn+6,Vu+5}H4 hi0<lo0)Yc ll L=Uv,R=Yo[d]-Yo[c],P=U0,Q=Yu[d]-Yu[c]Xa Uc[d-1],i=a?Z5[a-1]:N,j=d==N?N:Z5[d],f=Z5[b],t=Z5[c-1];Zz add=Zm[i][f]+Zm[t][j]+Zm[Wh;Zz sub=Zm[i][x]+Zm[u][f]+Zm[t][v]+Zm[y][j]Vj temp=archHeat/U9;Za Z4=0;Pivot::Pick ans;Zb h=lo0;h<=hi0;h++Ya k=Z5[h-1],z=Z5[h];Zz A=add+Zm[k][x]+Zm[y][z],B0=sub+Zm[k][z];Uh m;Un=a;Ju=b;m.j=c;Ub=d-1;Je=Zc(A&Xl-Zc(B0&Xl;Jg=Zc(A Jl-Zc(B0 Jl;Km=(Yo[h]-Yo[b])*P-(Yu[h]-Yu[b])*L+(Yu[c]-Yu[h])*R-(Yo[c]-Yo[h])*Q;Za Uy=coins[Kf&4095]*temp;Za raw=Je*Yk*Kj-Jg*2.e-6-Km*Z0*Xn+Uy;if(raw+Zy*w.Vw(m)<=Z4 Zf Uh p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;Z3 no=[]Wo{Yc}Xa X0=w.Vo(s,p,w.Vw(p),no)Zr X0==w.Va X5 Xe=w.Vo(s,p2,w.Vw(p2),no)Zr Xe==w.Va Wn Xr=Uk,1,Z0)+Uy-Zy*(X0+Xe)Zr Xr<=Z4||!Y3,p)||!Y3,p2)Zf Z4=Xr;ans={m,h,X0+Xe,Xr,Xr};Vn!ans.mid)Yc Pivot::apply(s,w,ans)Zr!w.Vf)Ym Yr}Yq Drift{J6 lag[32]Yj;Zc at=0;Za ema=-1;Za observe(Yx,Zc n,Za goal,Zc Ks,Za target,Za Q5 Ya different=0,index=at++%n;Uf Qu=Uz],v=Ui(i+1);different+=lag[index][u]!=v;lag[index][u]=v;Vn at<=n)Zd 1.;Za ratio=(different+.05*N)/(Ks+.05*N)Vj ref=(N*(1.-exp(-target*8192*n*.46/N))+.05*N)/(goal+.05*N)Vj rel=Um ratio/ref,.35,2.5)Zr ema<0)ema=rel;ema+=.17*(rel-ema);Zd pow(ema,Q5);}}drift;Yd anneal(Zl,Vb,Hi,Za heat=V3,Za mu0=0.0 Xb heat>.5&&N>=50)edgePrices(V1 s.G));Vc curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;V5 mode=1,Yw=4,bias=6;Vc factor=2.09,initprice=0.71,pEnd=0.747;scan=2;term=.6;Za qq=1./L6;Jn=29000/(qq*100+.002);W5){xc[i]=0;X7<N;++j)Lh[i][j]=Zc(Jn*(qq*sv(i,
j)-.002*rv(i,j)));}Jn*=Xn;Vc live=0.874,kept=1.4,rho=.27,K5=.05;Za ema=-1;Zc hist Yj;Uf)hist[Uz]]=Ui(i+1);V5 chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Za&d:shock Qg u=(Zv(1048576)+.5)/1048576.;d=-log(-log(u));}weightR=.9;limitR=.5;pruneR=.7;scal=Uw;layers=7;recovery=2.18;nextK=30;stepK=5;origin=.34;Vc grantW=0.76,gateW=1,radiusW=1.5;V5 freq=8;caution=.6;K7=17;Vc lose=2.52;invK=stepK;if(invK&&N>=50)Jm Vj X4=0;Vc ramp=lose*1.875,pivot=.018;V5 liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Yb<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP=5;conf=1.5;Q6=.06;rent=.05;Zi Ys adapt=N>=20,Xs=heat>0.5;if(Xs){Jh=Xj.slot=0;Wf(V9,N,1);Wf(Uq,N,1);}Za Vk=0.001+38.0*Yz 0.01,Yk)Vj T0=adapt?Vk*(Xs?0.38:0.135):heat*estimateT0(s,Ve,1)Vj Tend=adapt?Vk*0.055:T0*1e-4;Za U9=V3/T0,adj=0.0;long Xz=0;Za Xx=Zp,invDur=V3/Xi 1e-9,Z1-Xx);Ym long U1=0,Vg=0;Zo win;Zs peak;Za Ha=-Z9;Zc arcs=0 Zj Zi Z3&Qk:K2)arcs+=Zc(Qk Yi);Zi Zz Zu=N<50?0u:(4*arcs<N?6:13);V5 fq=15-mode;if(Zu)initQ(Zu);Ys soft=Ho&&H7<=B;if(soft){Wf(win.Wa,N,4);win.W0 s);win.W9=Hh Ye if(Kd||Qn!=Hm)win.W9=Zt}Za control=V3;Zc Wl=0;Vc extra=(Ho)?initialExtraPrice(s):0.0;Za Zy=0.0,Z0=V3;Z3 closeWindows=[&](){soft=false Zr!Qx)Zd;Z3 p=Q3(Z5)Zr X2(p)&&V2<=B)s.W0 p);Y0 s=Kk;Qx=0;Ym}Vj nextMerge=.625;Za reflect=.45;constexpr Za sens=.92,goalTune=1.1,startLag=.28;Ua tau=15;Ze Pivot dual;RNG pivotRng(Ve.s^0xabb195c18ULL)Zj;;Vg++Xb(Vg&255)H5 Qg t=Zp;tick=1+K7+Zc(Vg>>10)Lx*invDur;X4=Ux;if(soft&&Ux>=reflect&&Ux<.956&&!(Vg&16383)){reflect+=.25;mirror(s,win,Zu);memset(misses,0,sizeof misses);Ha=-1e20;Z3 invert=[](Z3 Qk Ya Qm Yj;Wf(Qm,N,-1);Uf)if(Qk[i]>=0)Qm[Qk[i]]=i;copy_n(Qm,N,Qk);};invert(hist);Yn<Yz tau,drift.at);k++)invert(drift.lag[k]);Vn soft&&Ux>=archStart&&!(Vg&(archEvery-1)))X7<Xi 1,256/archEvery);j++)U1+=arch(s,win,Ve,U9,Lr)Zr soft&&dual.mode&&Ux>=dual.Xx&&Ux<.982&&!(Vg&(dual.every-1))&&dual.drive(s,win,pivotRng,U9,Lr))++U1;if(Ho&&Ux>=.08+Wc.H3*.15)Wc.update(s)Zr Ho&&!(Vg&16383))K3.observe(s,Ux)Zr Ho)net.save(s,Ux)Zr Ho&&Ux>=nextMerge&&Ux<.975&&!Ue){nextMerge+=.085;Zs b=Kk;Za f=U8;net.solve(b,Z1,Xi 0,Ls-960)H4 U8>f+Wi&&U8-s.F()+Zy*Qx>(Z0-1)*(Kk.Xc-H7)*Xn){s=Kk;if(soft){Qx=0;win.W0 s);}}Vn N>=20&&(Vg&16383)H5 Xb!Vg||(Vg&Vi==0)Jz;Vn Zu Xb(Vg&8191)H5)updateCoalitions(s,Ve)Zr Xs&&(Vg&4095)H5 Qg f=s.F(H4 f>Ha){peak=s;Ha=f;Vn(Vg&Vi==0){Xj.save(peak);Ha=-Z9;}Vn(Vg&511)H5 Qu=Jf Vg>>8)%N);rerank(s,u);rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,Zu);fillQ((u+1)%N,Zu);Vn Xs)Z0=V3+initprice*extra*Xi 0.0,V3-Ux/pEnd);Vh mu0>0.0)Z0=V3+mu0*Xi 0.0,V3-1.2*Ux);Vn soft Qg u=Ux/stopsoft;if(u>=V3)closeWindows();Y0{if(Vg&&!Qx)++Wl;if(Vg&&(Vg&8191)H5){control=Um control*exp(.10*(CH*.18-Wl/32.0)),.04,4.0);Wl=0 Zr!win.W9&&(Vg Vq)H5)win.adjust(s);}Zy=Vk*.075*.25*control*pow(2.0/.075,u*u);}Vn adapt&&Vg&&(Vg&8191)H5 Qg rate=(U1-Xz)/8192.0;Za decay=Zu&&Xs?fade:0.01;Za target=factor*(Zu?1.2:V3)*(Xs?0.019:0.003)*pow(decay,Ux*(1+curve*(1-Ux))*cooldown)Xa changes=0;Uf Ya&h=hist[Uz]],v=Ui(i+1);changes+=h!=v;h=v;}Za goal=N*(1-exp(-kept*target*8192/N))Vj ratio=changes/(goal+.02)Zr Ho){ratio*=K3.response;if(Ux>=startLag)ratio*=goalTune*drift.observe(s,tau,goal,changes,target,sens);Vn ema<0)ema=ratio;ema+=(ratio-ema)*rho;Za step=Um-K5*log(.025+live*ema+(1-live)*rate/(target+1e-6)),-.06,.06);adj=Um adj+step,-1.8,V3);Xz=U1;}U9=V3/(T0*pow(Tend/T0,Ux)*exp(adj));}Jo=recovery/U9;Uh m;Za Wk
=-1;if(Zu&&Vg%GRate==0 Xb!heatBath(Jx,U9,Z0,soft?Zy:0,Wk)Zf}Vh Zu&&(Ve.s>>60)<(Zz)mode Xb!((Ve.s&7)?braid(Jx,Yw,bias):four(Jx,Yw,bias))Zf}Vh Zu&&Jf Ve.s>>60))<mode+fq Xb Wo(Ve.s>>48&15)<chance Xb!fan(Jx,U9,Lr*Yz 10,Qx),Wk)Zf}Vh!quick(Jx)Zf}Vh!propose(Jx,Zu)Wn d=Uk,1,Z0)Zr soft Ya old=win.Vw(m)Vj Q9=H0;Z3 rescue=[&](Za bump Xb X6||X4<pivot)Zd;Za grant=Q9*(lose+X4*X4*ramp)Zr X4>=origin+.01&&d+grant<=bump&&Jf Ve.s>>34)&15)<freq Xb d+grant+radiusW*scal<=bump)Zd;Z3 loss=[&]Y4{if(a<0||b>=N)Zd 0.;Zc Uc[b]La;Zd res[x]+bid[y]-(e&Xl*Kj*Yk+(e Jl*Kt;}Vj opt=Xi{loss(Un-1,Ju),loss(Ub,Un),loss(Ju-1,Ub+1)});grant=gateW*grant+grantW*opt;Vn d+grant>bump&&Y3,m)){Zz h=0;Y1:{Un,Ju,Ub+1})h=h*2621441u+(Ui(k-1)+1)*512+Ui(k)+1;Z3&memo=misses[(h*2654435761u)Hj]Vj Uy=d+Q9+Zy*old;if(memo.U5==h&&tick-memo.time<K7&&Uy<=memo.Uy)Zd;Qa=X4>=origin?layers:0;if(Li(s,win,m,d+Q9,Lr,Qa)){++U1 Zr!Qx)Ym}Y0 memo={h,tick,(float)Uy};}}Zr d+Q9+Zy*old<=0){rescue(0);Zh}Z3 Wb=Xm x){Zd d+Q9<=Zy*x;}Xa Xr=win.Vo(s,m,old,Wb)Zr Xr==Zo::Va||Wb(Xr)Lo!(X6==2?fourPrec(Ke:X6?K6(Ke:Y3,m))Xb!X6&&Zc(Ve.s>>50&15)<liftR&&lift(s,m,win,Q9,Lr,Ve)){U1++Zr!Qx)Ym}Zh Vn!X6)turn(s,win,m,Xr);Y0{Vr;win.update(s,m,Xr);}}Y0{if(d<0&&d+(H0)<=0 Lo!Q7(Ke Zf Vr;}U1++Zr!Qx&&(d>0||soft||Z0!=V3)&&H7<=B)Ym}closeWindows();Ym Ww=0;}Ze uint16_t J7 Yj Yj;Vm Vp=0;Yd buildNetEdges(Xb!Ls){Vp=0;Zd;}W5)memset(J7[i],0,sizeof(uint16_t)*N)Yy r=0;r<Ls;++r){Zi X8*Qk=net.p[r];Yn+1<Hp)J7[Qk[k]][Qk[W3]++;}Vp=Ls;}Lj J8 Y4{if(a<0||b<0||a>=N||b>=N||!Vp)Zd 0.0;Zd Yz V3,Za(J7[a][b])/Vp);}Yq Band{using U64=Zw;Yq Kl{U64 a,b;Kl operator&(Kl x)Kc{a&x.a,b&x.b};}Kl operator|(Kl x)Kc{a|x.a,b|x.b};}Yt mark(Zc k){(k<64?a:b)|=Qe(k&63);}Yt del(Zc k){(k<64?a:b)&=~(Qe(k&63))Wt Wy()Kc a?Xo(a):64+Xo(b)Wt pop(Xb a Ya i=Xo(a);a&=a-1;Zd i Wt i=Xo(b)+64;b&=b-1;Zd i;}Ys has(Zc k)Kc((k<64?a:b)>>(k&63))&1 Wt Y2()Kc __builtin_popcountll(a)+__builtin_popcountll(b);}operator Ys()Kc a||b;}};Ze Kl Y6(Zc i){Zd{i<64?(Qe i)-1:Hk,i<=64?0ULL:(Qe(i-64))-1};}Ze Ua M=128,H=1<<16,W=1024,K=24;Yq Job{Zc at,to,early,late,Q8,Xz,Ws,Z1;ll o,p;Kl V8,pref;};Yq Line{Kl rem,due;Zc tm,Xz;Zz hash;Za Xp;};Yq Ed{Za raw,f;Zz code;Zc src;J6 J9;};Yq Back{J6 father,J9;}Xa Yw=244,degree=15,Jp=112,cap=6;Za Qb=1.;Za fee=0.188,noise=.044,alpha0=.24,disp=.12;Zc cutbin[W*(K+8)]Vj margin=.11,bins=126;Za noise0[4096]Vj wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Yj={}Xa tries=5,land=2;Za breadth=1.04,capRange=.6,wide=1.4;Hs>select(Yx,Vb Ya n=Yz{N,126,Jp/2+Zv(Jp)}H4 Qh>=chance Ya Xx=Zv(N-n+1)Zr Zv(5)H5)Xx=Zv(2)?0:N-n;Wf(brk,N,1);Zd{Xx,Xx+n}Wt Y2=Yz land,(n+10)/11)Vj Hb=Uw,cash Yj,Qr Yj;Zc Ku Yj,center[2]Xa X0=N,Xe Q0 i=1;i<N;i++Ya a=Uz-1],b=Uz]Vj ev=sv(Qy*Yk-.002*rv(Qy;cash[i]=(ev-grip*(res[a]+bid[b]))/Hb+mix*(Vp?J8(Qy:Wc.strength(Qy);Ku[i-1]=i;}cash[0]=.5;Za g=1.e6;Zc Wy=Zv(N),Xv=Zv(N)Yy r=0;r<tries;r++Ya i=1+Zv(Hm),a=Uz-1]Xa num=Yz J4[a],14)Zr!num X5 u=X9[a][Zv(num)]Xa j=Kp Zr!j||abs(j-i)<n/6||abs(j-i)>capRange*N Wn b=cash[i]+cash[j]+(res[a]+bid[u]-sv(a,u)*Yk+.002*rv(a,u))/Hb;if(b<g)Wy=i,Xv=j,g=b;}center[0]=Wy;center[1]=Xv;Za fuzz=wobble*(.5+Qh)Vj w=wide*Yz N,Xi n,Zc(n*(1+Qh))))Yy i=1;i<N;++i Ya d=N;X7<Y2;j++)d=Yz d,abs(i-center[j]))Vj z=(d*Y2-.42*n)/w;Za near=z;Qr[i]=near+breadth*cash[i]-fuzz*shock[Vd Vq];brk[i-1]=0;}J5(Ku,Ku+n-1,Ku+Hm,[&]Y4{Zd Qr[a]<Qr[b];});Yn<n-1;k++Ya i=Ku[k];X0=Yz i,X0);Xe=Xi i,Xe);brk[i-1]=1;}X0=Xi 0,X0-1);Xe=Yz N,Xe+1)Zr X0<n/6)X0=0;if(N-Xe<n/6)Xe=N;Zd{X0,Xe}Wt Hc=0,tab[H]={},loc
[H],own Yj,Jb[M],Ur;Zz U5[M]Vj Xp[M][M],share[M],Q6[M],V4,Hb;ll po[M],pp[M]Xa pi[M];Job J9[M];Ed pool[W*(K+8)];Line Xy[W],after[W];Back route[M][W];Band(){RNG gen(212733)Zj Z3&x:U5)x=gen.Y5();}Za w Y4 Zi{Zk e=Zm[a][b];Zd(e&Xl*V4-(e Jl*Kt;}Yt prepare(Yx,Vb,Zc l,Zc r,Ys rev){Hb=Uw;V4=Yk*Kj;Zc m=0;Wf(own,N,-1)Yy i=l;i<r;Ya j=i+1;Y8 j<r&&!brk[j-1])++j;Job&z=J9[m++];z.at=i;z.to=j;i=j;}Ur=m;if(rev)reverse(J9,J9+m);po[0]=pp[0]=pi[0]=0;Yb<m;i++H6&z=J9[i]Xa a=z.at,b=z.to;Zc low=0,Ha=N;Wp Qu=X1;own[u]=i;low=Xi low,Kd-k+a);Ha=Yz Ha,Qn-k+a);}z.Ws=b-a;z.early=rev?r-Ha-z.Ws:low-l;z.late=rev?r-low-z.Ws:Ha-l;z.o=Uv;z.p=U0 Zr rev)Ql(z.o,z.p);z.Q8=Z5[rev?b-1:a];z.Xz=Z5[rev?a:b-1];po[i+1]=po[i]+z.o;pp[i+1]=pp[i]+z.p;pi[i+1]=pi[i]+z.Ws;Jb[i]=i;}sort(Jb,Jb+m,Lv){Zd J9[i].late<J9[j].late;});Yb<m;i++)J9[Jb[i]].Z1=i;Zc Vw=l?Z5[l-1]:N,Y5=r<N?Z5[r]:N;J9[m].Xz=rev?Y5:Vw;J9[m].Q8=rev?Vw:Y5;Z3 arc=[&]Y4{Zd rev?w(b,a):w(Qy;}Yy Uj<=m;a++Qu=J9[a].Xz,b=a==m?0:a+1,v=J9[b].Q8;Za z=arc(Ji;Q6[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(rev?bid[u]-res[v]:res[u]-bid[v]))+alpha0*(rev?bid[u]:res[u]));}Yb<=m;i++){Job&d=J9[i];d.pref={};d.V8={}Zr i<m)Y1=d.at;k<d.to;k++Jt=X1 Yy a:(rev?K2[v]:V0))if(own[a]>=0&&own[a]!=i)d.V8.mark(own[a]);}Za Qj[K]Xa nn=0,ind[K]Xa k=i==m?0:i+1;X7<=m;j++Qg Vo=arc(d.Xz,J9[j].Q8)-Q6[j]+share[j?j-1:m]-share[i];Xp[i][j]=Vo/Hb;if(Vp&&j!=m&&j!=i&&j!=k Qg ns=rev?J8(J9[j].Q8,d.Xz):J8(d.Xz,J9[j].Q8)Zr ns>0.01)Vo+=0.12*Hb*ns;Vn j==m||j==i||j==k Wn z=Vo-disp*Hb*(.014*abs(pi[k]-pi[j])+.2*Yz 4,Xi{0,J9[j].early-pi[k],pi[k]-J9[j].late}))H4 nn==degree&&Qj[nn-1]>=z X5 t=Yz nn,degree-1);Y8 t&&Qj[t-1]<z)Qj[t]=Qj[t-1],ind[t]=ind[t-1],--t;Qj[t]=z;ind[t]=j;nn=Yz nn+1,degree);}X7<nn;j++)d.pref.mark(ind[j]);}}Yt scan(Zl,Vb,Zc l,Zc r,Ys rev,Za stop){prepare(s,Ve,l,r,rev)Xa m=Ur;Line*x=Xy,*y=after;x[0]={Y6(m),Y6(m),0,m,0,0}Xa n=1,Z4=-1,ix=0;Za Ha=1.e-12,low=-1.;Zc owner=0,id0=-1;Za ev=fee*Hb*(.4+1.2*Qh),eta=noise*Hb*1.7*Qh Vj inv=Qb*Xn/Hb;ev/=Hb;eta/=Hb;Yb<4096;i++)noise0[i]=eta*shock[Vd Vq];Yn<m&&n;k++Xb!(k&3)&&Zp>stop)Xg Zc num=0;Hc++Xa counts[256]={}Vj floor=low-margin;Kl suffix={~Y6(k+1).a&Y6(m).a,~Y6(k+1).b&Y6(m).b}Yy j=0;j<n;j++H6&t=x[j];Kl a=t.rem;Zc w=Jb[t.due.Wy()],expires=J9[w].late,at=t.tm;if(expires<at X5 v=t.Xz;Kl heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Xa gaps=heads.Y2();Kl Kv=(heads|J9[v].pref)&a;Zc base=heads.Wy(H4 base+1<m&&a.has(base+1))Kv.mark(base+1)Zr expires==at)Kv={},Kv.mark(w);Y8 Kv Ya i=Kv.pop();Z3&z=J9[i]Zr z.early>at||z.late<at||(i!=w&&expires<at+z.Ws)||(z.V8&a)X5 g=gaps+Zc(i&&a.has(i-1))+Zc(a.has(i+1))-1;if(g>cap Zf ll C=0;if(i!=base){Kl b=a&Y6(i);Y8 b Qu=b.Wy()Xa e;if(u<64){U64 U7=(~b.a)&(Hk<<u)Zr U7){e=Xo(U7);b.a&=(Hk<<e);}Y0{e=64;b.a=0;}}Y0{U64 U7=(~b.b)&(Hk<<(u-64));e=64+Xo(U7);b.b&=(Hk<<(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Za d=t.Xp+Xp[v][i]-C*inv;Kl tail=a;tail.del(i)Zr tail.a==suffix.a&&tail.b==suffix.b Qg Xc=d+Xp[i][W3 Zr Xc>Ha)Ha=Xc,Z4=k,owner=j,id0=i;}Zz h=t.hash^U5[i]Xa b=(h+U5[i]*13585u)Hj;Za fit=d-ev*g+noise0[Vd&4095]Zr fit<floor&&n>Yw/2&&h!=0 X5 e;if(tab[b]==Hc&&pool[loc[b]].code==h&&pool[loc[b]].J9==i){e=loc[b]Zr d<=pool[e].raw Zf counts[cutbin[e]]--;}Y0 tab[b]=Hc,loc[b]=e=num++Xa bin=84+Zc(Um(fit-low)*bins,-84.,171.));counts[bin]++;cutbin[e]=bin;pool[e]={d,fit,h,j,(J6)i};}}Zc cap=Yw,Hd=255;Y8 Hd>0&&cap>counts[Hd])cap-=counts[Hd--]Zr num>=Yw)low+=(Hd-84)/bins;Y0 low=Xi-2.5,low-.2);n Q0 Uj<num&&n<Yw;a++Ya b=cutbin
[a]Zr b<Hd||(b==Hd&&--cap<0)X5 j=n++;Z3&c=pool[a]Xa i=c.J9;Z3&z=J9[i];Z3&t=y[j];t=x[c.src];route[k][j]={(J6)c.src,(J6)i};t.Xp=c.raw;t.rem.del(i);t.due.del(z.Z1);t.tm+=z.Ws;t.Xz=i;t.hash=c.code;}Ql(x,y);Vn Z4>=0 Ya ids[M];ids[Z4]=id0;ix=owner;Y1=Z4-1;k>=0;k--H6 z=route[k][ix];ids[k]=z.J9;ix=z.father;}Z3 p=Z5;Zc a=rev?r-pi[Z4+1]:l;Yn<=Z4;k++H6&z=J9[ids[rev?Z4-k:k]]Yy j=z.at;j<z.to;j++)p[a++]=Z5[j];Vn!X2(p))Zd;if(V2>B)Qb=Yz 32.,Qb*1.35);Y0{Qb=Xi 1.,Qb*.91)Zr scoreF(p)>s.F()+1.e-12)s.W0 p),Ym}}}Yt apply(Zl,Vb,Za stop){Y8 Zp<stop H6[l,r]=select(s,Ve)Xa a=r-l;scan(s,Ve,l,l+a,Zv(2),stop);}}};Yd polish(Zl,Hi){Z8>firstSucc(N),lastPred(N);Ys He=Hh Y8 He&&Zp<Z1){He=Zt Zb Uj<N&&Zp<Z1;a++)Zb Ws=1;Ws<=4;Ws++)Zb dir=0;dir<2;dir++)Zb d=1;d<N;d++){Uh m;X6=0;if(dir==0){Un=a;Ju=a+Ws;Ub=Ju+d-1;}Y0{Ju=a;Ub=a+Ws-1;Un=a-d;Vn Un<0||Ub>=N||Ju>Ub)Xg Wq Zr Uk,1)>Wi&&Q7(Ke){Vr;He=Hh}Vn Zp>=Z1)Xg W5 Ya fs=N,lp=-1;Zb v:K2[Uz]])fs=Yz fs,Vz)Yy u:V8[Uz]])lp=Xi lp,Kp);firstSucc[i]=fs;lastPred[i]=lp;}Zb Uj+2<N&&Zp<Z1;++a Ya x=Z5[a],cMax=Yz{Hm,hi[x],firstSucc[a]-1})Yy c=a+2;c<=cMax;++c Ya y=Z5[c]Zr lo[y]>a||lastPred[c]>=a Zf Uh m{};X6=1;Un=a;Ju=-1;Ub=c;deltaSwap(Ke Zr Uk,1)>Wi&&L7(Ke){Vr;He=Hh Xg}}}}Ym}Yd considerRoute(Zs&Qc,Qw&Wj){Zs Qd;Qd.W0 Wj);Ys improves=Qc.Xc>B?Qd.Xc<Qc.Xc:Qd.Xc<=B&&Qd.F()>Qc.F()+Wi;if(improves&&X2(Wj)){Qc=Ln(Qd);Yv(Qc);}}Yd mergeChains(Zl,Vb,Zc X0,Zc Xe,Za Hf){Yq Chain{Z8>jobs,required;Zg<ll>Wd{0};}Us[2];Z8>color(N,-1),Qj(N,0)Xa X3=0;V5 run=1+Zv(6)Yy k=X0;k<Xe;Ya stop=Yz Xe,k+1+Zv(run))Zj;k<stop;++k Jt=X1;Chain&c=Us[X3];color[v]=X3;c Qf.Ky;Qj[v]=Zc(c Qf Yi);c.Wd.Zn c.Wd.Hl+Ko);}X3^=1;Vn Us[1]Qf.Xf)Zd;Zb d=0;d<2;++d)Zb v:Us[d]Qf Ya need Q0 u:V0)if(color[u]==1-d)need=Xi need,Qj[u]);Us[d].required.Zn need);}V5 n0=Us[0]Qf Yi,n1=Us[1]Qf Yi,stride=2*(n1+1);Vc Xk=-1e100;Lm>dp((n0+1)*stride,Xk);Zg<Zz char>Qs(dp Yi,0);V5 Vw=Ui(X0-1),after=Ui(Xe);Vc gainWeight=V1 s.G);Z3 arc=Xm u,W4 gainWeight*sv(Ji V7(Ji;};dp[0]=dp[1]=0;Yb<=n0;++i)X7<=n1;++j Ya We=i*stride+2*j,k=X0+i+j;if(dp[We]==Xk&&dp[We+1]==Xk X5 prev0=i?Us[0]Qf[i-1]:Vw,prev1=j?Us[1]Qf[j-1]:Vw;ll Lc=L0+Yo[X0]+Us[0].Wd[i]+Us[1].Wd[j]Yy d=0;d<2;++d Ya h=d?j:i,other=d?i:j;Zi Chain&c=Us[d]Zr h==Zc(c Qf Yi)||c.required[h]>other X5 v=c Qf[h]Zr k<Vx||k>Vu Wn f0=dp[We]+arc(prev0,v),f1=dp[We+1]+arc(prev1,v)Xa dest=d?We+3:We+stride;dp[Ll=Xi f0,f1)-Hf*Za(Lc*Vy)/B;Qs[Ll=f1>f0;}}Zc i=n0,j=n1,off=i*stride+2*j;Zc d=dp[off+1]+arc(Us[1]Qf.Hl,after)>dp[off]+arc(Us[0]Qf.Hl,after);Z8>p=Z5;Y1=Xe-1;k>=X0;--k Ya Qm=Qs[i*stride+2*j+d];Kn=d?Us[1]Qf[--j]:Us[0]Qf[--i];d=Qm;}Uo;}Yd Hg(Zl,Vb,Zc Yw,Zc maxRun,Za Hf,Hi){Yq Unit{Zc begin,end,earliest,latest;ll Wd,Z0;};Zg<Unit>Ur;Z8>owner(N)Ug Ya b=Yz N,a+1+Zv(maxRun));Unit u{a,b,0,N,Uv,U0}Yy h=a;h<b;++h Jt=Z5[h];owner[v]=Ur Yi;u.earliest=Xi u.earliest,Vx-(h-a));u.latest=Yz u.latest,Vu-(h-a));}Ur.Zn u);a=b;}V5 n=Ur Yi;Yw=Yz Yw,n);V5 masks=1<<(Yw-1),Jp=2*Yw,Wx=masks*Jp;Vc Xk=-1e100;Z8>needed(n*Yw,0)Yy Xy=0;Xy<n;++Xy)Zb t=0;t<Yw&&Xy+t<n;++t){Zi Unit&u=Ur[Xy+t]Yy h=u.begin;h<u.end;++h)Zb p:V8[Z5[h]]Ya idx=owner[p]Zr idx>=Xy&&idx!=Xy+t)needed[Xy*Yw+t]|=1<<(idx-Xy);}}Vc V4=V1 s.G);Lm>link(n*(4*Yw+1))Yy Uj<n;++a)Zb b=Xi 0,a-2*Yw);b<Yz n,a+2*Yw+1);++b Ya x=Z5[Ur[a].end-1],y=Z5[Ur[b].begin];link[a*(4*Yw+1)+2*Yw+b-a]=V4*sv(x,y)V7(x,y);}Lm>dp(Wx,Xk),Y5(Wx);Zg<Zz J6>back((n+1)*Wx);Z8>Y2(masks),advance(1<<Yw)Yy m=1;m<masks;++m)Y2[m]=Y2[m>>1]+(m&1)Yy m=1;m<(1<<Yw);++m)advance[m]=(m&1)?1+advance[m>>1]:0;
dp[Yw-1]Q0 Jc=0;Jc<n;++Jc Xb(Jc&7)H5&&Jy;fill(Y5.Yl,Y5.Qo,Xk)Yy m=0;m<masks;++m Ya Xy=Jc-Y2[m]Zr Xy<0||Xy>=n X5 Jd=m<<1;if(n-Xy<Yw&&(Jd>>(n-Xy))X5 Wu=Ur[Xy].begin;ll Lc=L0+Yo[Wu]Yy U7=Jd;U7;U7&=U7-1){Zi Z3&u=Ur[Xy+Xt(U7)];Wu+=u.end-u.begin;Lc+=u.Wd Wt Jq=((1<<Yz Yw,n-Xy))-1)&~Jd Zj;Jq;Jq&=Jq-1 Ya t=Xt(Jq),b=Xy+t Zr(needed[Xy*Yw+t]&~Jd)||Wu<Ur[b].earliest||Wu>Ur[b].latest X5 combined=Jd|(1<<t),Ja=advance[combined],dest=(combined>>(Ja+1))*Jp+Yw+t-Ja;Za Z4=Xk;Zc Q6 Q0 z=0;z<Jp;++z Qg Qr=dp[m*Jp+z]Zr Qr==Xk X5 a=Xy+z-Yw;if(a>=0)Qr+=link[a*(4*Yw+1)+2*Yw+b-a]Zr Qr>Z4){Z4=Qr;Q6=m*Jp+z;}Vn Z4==Xk Zf Z4-=Hf*Za(Lc*Ur[b].Z0)/B;if(Z4>Y5[Ll){Y5[Ll=Z4;back[(Jc+1)*Wx+Ll=Q6;}}}dp.Ql(Y5)Wt z=max_element(dp.Yl,dp.Yl+Jp)-dp.Yl Zr dp[z]==Xk)Zd;Z8>p(N)Xa end=N;Zb Jc=n;Jc>0;--Jc Ya Xy=Jc-Y2[z/Jp],idx=Xy+z%Jp-Yw;Zi Z3&u=Ur[idx];end-=u.end-u.begin;copy(Lq+u.begin,Lq+u.end,p.Yl+end);z=back[Jc*Wx+z];}Uo;}Yd exactBudget(Zl Xb N>18||H7<=B)Zd;V5 Wz=1<<N;Zg<ll>Lc(Wz,L0),Z4(Wz,B+1);Zg<Zz char>Qs(Wz);Z8>need(N,0);Ut)Zb p:V0)Jj|=1<<p;Z4[0]Q0 Vs=0;Vs<Wz;++Vs Xb Vs)Lc[Vs]=Lc[Vs&(Vs-1)]+O[Xt(Vs)]Zr Z4[Vs]>B X5 Wu=Qt(Vs)Yy X0=(Wz-1)^Vs;X0;X0&=X0-1 Jt=Xt(X0)Zr(Jj&~Vs)||Wu<Vx||Wu>Vu Zf ll Xc=Z4[Vs]+Lc[Vs]*Wr Xa dest=Vs|(1<<v)Zr Xc<Z4[Ll){Z4[Ll=Xc;Qs[Ll=v;}}Vn Z4.Hl<=B){Z8>p(N)Xa Vs=Wz-1;Y1=Hm;k>=0;--k){Kn=Qs[Vs];Vs^=1<<Kn;}s.W0 p);Ym}}Yd exactBitmaskDP(Zl,Hi Xb N<2||N>15||Jy;V5 Wz=1<<N;Zg<ll>Lc(Wz,L0)Yy m=1;m<Wz;++m)Lc[m]=Lc[m&(m-1)]+O[Xt(m)];Z8>need(N,0);Ut)Zb u:V0)Jj|=1<<u;Z3 Jk>{Vc NEG=-1e100;Lm>dp(Zq)Wz*N,NEG);Zg<uint8_t>par(Zq)Wz*N,255)Vj cw=Z0*Xn;Ut)if(!Jj&&Vx==0)dp[Zq)(1<<v)*N+v]=-cw*(Za)(L0*Wr)Yy m=1;m<Wz;++m Xb(m&1023)H5&&Jy{}Xa Wu=Qt(m)Zr Wu>=N Zf ll c=Lc[m];Vc*Qk=&dp[Zq)m*N]Yy U7=((Wz-1)^m);U7;U7&=U7-1 Jt=Xt(U7)Zr(Jj&~m)||Wu<Vx||Wu>Vu Wn costTerm=cw*(Za)(c*Wr),J3=NEG;Zc bestU=-1;Zb ub=m;ub;ub&=ub-1 Qu=Xt(ub)Vj Qr=Qk[u]Zr Qr<=-1e90 Wn nv=Qr+V4*sv(Ji V7(Ji-costTerm;if(nv>J3){J3=nv;bestU=u;}Vn bestU>=0){Zx idx=Zq)(m|(1<<v))*N+v;if(J3>dp[idx]){dp[idx]=J3;par[idx]=(uint8_t)bestU;}}}}Zc bestLast=-1;Za bestVal=NEG;Ut Qg Qr=dp[Zq)(Wz-1)*N+v]Zr Qr>bestVal){bestVal=Qr;bestLast=v;}Vn bestLast<0)Zd{};Z8>p(N)Xa m=Wz-1,W7=bestLast;Y1=Hm;k>=0;--k){Kn=W7;Zc Qm=par[Zq)m*N+W7];m^=(1<<W7);W7=Qm;}Zd p;}Vj Z0=V3;Zb iter=0;iter<5&&Zp<Z1;++iter Qg V4=V1(Ue?s.G:Kk.G));Z3 p=Q2=V2;Lb,0.5*(V3+Z0));}}Kb smallSearch(Zl,Hi){Z8>Wj(N),need(N);Ut)Zb u:V0)Jj|=1<<u;Zz visits=0;Ys stopped=Zt Z3 dfs=[&](Z3&&self,Zc k,Zc Vs,ll Lc,ll Xc,Za g,Za e)->Yt{if((++visits&4095)H5&&Zp>=Z1)stopped=Hh if(stopped||Xc>B)Zd;if(k==N Qg f=logq(g)-Za(Xc)/B-0.002*e;if(f>U8){s.W0 Wj);Ym}Zd;}Ut)if(!(Vs&(1<<v))&&Vu<k)Zd;Ut Xb(Vs&(1<<v))||(Jj&~Vs)||Vx>k X5 Xz=k?Wj[k-1]:-1;Wj[k]=v;self(self,k+1,Vs|(1<<v),Lc+Ko,Xc+Vy*Lc+POUT[v]*Ko,g+sv(Xz,v),e+rv(Xz,v));}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;}Yd exactWindowDP(Zl,Hi Xb N<=15||Jy;Zg<Z8>>C(N+1);Zg<ll>forcedO(N+1,L0)Xa maxC=0;Yn<=Hp){Ut Xb Vu<k)forcedO[k]+=Ko;Vh Vx<k&&Vu>=k)C[k].Ky;}maxC=Xi maxC,Wo C[k]Yi)Zr maxC>20)Zd;}Zg<Z8>>bitOf(N+1,Z8>(N,-1));Yn<=Hp)Zb Ht<Wo C[k]Yi;++b)Hr[C[k][b]]=b;Z3 Jk>{Yq St{Zk Vs;X8 Xz;Za Qr;Zc Qs;};Zg<Zg<pair<X8,X8>>>K9(N+1);Zg<Zg<St>>lay(2);lay[0].Zn{0u,-1,0.0,-1});Ua HSIZE=1<<20,MAX_ST=24000;Zg<Zw>hkey(HSIZE,Hk);Z8>hval(HSIZE,-1),touched;touched.reserve(16384);Yn<Hp Xb(k&7)H5&&Jy{}Xa mustBitMask=0,Jr=-1;Z8>elig;Ut)if(Vx<=k&&Vu>=k){elig.Ky Zr Vu==k Xb Hr[v]>=0)mustBitMask|=1<<Hr[v];Y0 Jr=v;}}Zc szK=Wo C[k]Yi,nextBit[22]Yy Ht<szK;++b)nextBit[b]=bitOf[W3[C[k]
[b]];Yq EI{Zc v,ob,nb;Zk preq;};Zg<EI>einf;Zb v:elig){Ys blk=Zt Zk preq Q0 u:V0 Xb Qn<k X5 bu=Hr[u]Zr bu>=0)preq|=1u<<bu;Y0{blk=Hh Xg}Vn!blk)einf.Zn{v,Hr[v],bitOf[W3[v],preq});}Z3&curL=lay[k&1];Z3&Js=lay[!(k&1)];Js.clear()Yy Wu:touched){hkey[Wu]=Hk;hval[Wu]=-1;}touched.clear()Yy si=0;si<Wo curL Yi;++si){Zi St&st=curL[si];Zk missM=Kx mustBitMask&~st.Vs;Zc nMiss=Qt(missM)+(Jr>=0?1:0)Zr nMiss>1 Zf ll Lc=forcedO[k];Zk mm=st.Vs,proj=0;Y8 mm Ya b=Xt(mm);mm&=mm-1;Lc+=O[C[k][b]]Xa nb=nextBit[b]Zr nb>=0)proj|=1u<<nb;}for(Zi Z3&ei:einf Jt=ei.v;if(ei.ob>=0&&((st.Vs>>ei.ob)&1u)Lo nMiss==1 Xb Jr>=0 Xb v!=Jr Zf}Vh ei.ob<0||!((missM>>ei.ob)&1u)Zf Vn(ei.preq&~st.Vs)!=0 Zf Zk nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Vj lk=st.Xz>=0?(V4*sv(st.Xz,v)V7(st.Xz,v)):0.0;Za nv=st.Qr+lk-Z0*Za(Lc*Wr)*Xn;Zw U5=((Zw)nm<<10)|(Zw)(v+1)Xa h=Jf U5*0x9e3779b97f4a7c15ULL)>>(64-20));Y8 hkey[h]!=Hk&&hkey[h]!=U5)h=(h+1)&(HSIZE-1)Zr hkey[h]==Hk){hkey[h]=U5;hval[h]=Wo Js Yi;touched.Zn h);Js.Zn{nm,(X8)v,nv,si});}Y0{Zc ix=hval[h]Zr nv>Js[ix].Qr){Js[ix].Qr=nv;Js[ix].Qs=si;}}}Vn Js.Xf)Zd{}Zr Js Yi>MAX_ST){J5(Js.Yl,Js.Yl+MAX_ST,Js.Qo,[](Zi St&a,Zi St&b){Zd a.Qr>b.Qr;});Js.U6(MAX_ST);}K9[W3.reserve(Js Yi)Zj Z3&v:Js)K9[W3.emplace_back(v.Xz,v.Qs);}Z3&fin=lay[N&1]Zr fin.Xf)Zd{}Xa bi Q0 i=1;i<Wo fin Yi;++i)if(fin[i].Qr>fin[bi].Qr)bi=i;Z8>ord(N)Xa ci=bi;Y1=N;k>=1;--k){ord[k-1]=K9[k][ci].Wy;ci=K9[k][ci].Xv;}Zd ord;}Vj Z0=V3;Zb it=0;it<5&&Zp<Z1;++it Qg V4=V1(Ue?s.G:Kk.G));Z3 p=Q2=V2 Vj prevBest=U8;Lb,0.5*(V3+Z0));Vh it>=1&&fabs(U8-prevBest)<Wi)Xg}}Zc main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Vc TL=atof(envs("ROUTE_TL","4.75"));RNG Ve(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);readAll();N=Wo Xu;L0=Xu;B=Xu;Qv.U6(N);O.U6(N);L1.U6(N);POUT.U6(N);Qsum=0;Uf){Qv[i]=readReal();O[i]=Xu;L1[i]=Xu;POUT[i]=Xu;Qsum+=Qv[i];anchorCost+=L1[i]*L0+O[i]*POUT[i];}SR.assign(Zq)N*N,0)Kg<Zq)N*N;i++)SR[i]=Yz readMilli(),100000u)Kg<Zq)N*N;i++)SR[i]|=Yz readMilli(),1000u)<<17;Zc M=Wo Xu;K2.W2,{});V8.W2,{})Yy e=0;e<M;e++Qu=Wo Xu-1,v=Wo Xu-1;K2[u].Ky;V0.Zn u);}lo.U6(N);hi.U6(N);Uf){lo[i]=Wo Xu-1;hi[i]=Wo Xu-1;}U=Qsum+100.0*(Hm);Xn=V3/(Za)B;propagateWindows();Uf)data0[i]={Zc(O Lu,Lz}Vj maxRowS Q0 Uj<N;a++Qg m Q0 Ht<N;b++)m=Xi m,sv(Qy);maxRowS+=m;}L6=Xi V3,Qsum+0.7*maxRowS);toll=.15;slotPrices();edgePrices(V3/L6);Jv;Zg<pair<string,Z8>>>Q4;Z8>edf=Kw[](Zc,W4 Vv(v);}H4 edf.Xf||!X2(edf)){V6 none(N,0);edf.clear();edfFrom(none,0,&edf);}Q4.Zn{"edf",edf}H4 N>1)Q4.Zn{"sidney",Q3(sidneyOrder(Yz TL*0.14,Zp+0.55)))}H4 N>1)Q4.Zn{"nn",Kw[](Zc Xz,W4 Xz<0?1e-9*Vv(v):wEdge(Xz,v);})})Vj Qq=0;if(N>1&&N<=600)Q4.Zn{"cc",Q3(cycleCoverPath(Qq))}H4 N>10)jointSeeds(Q4,Ve,TL*0.13);Zs W7;Ys have=Zt Za bestSeedF=-Z9;ll Wg=numeric_limits<ll>::Xi)Zj Z3&[name,p]:Q4 Xb!X2(p)Zf ll c=V2 Vj f=scoreF(p);Ys better=!have||(c<=B&&(Wg>B||f>bestSeedF))||(c>B&&Wg>B&&c<Wg)Zr better){W7.W0 p);have=Hh bestSeedF=f;Wg=c;}Vn!have Xb!X2(edf))Zd 1;W7.W0 edf);}Yv(W7);Ys exact=N<=10&&smallSearch(W7,TL*0.8)Zr N>=2&&!exact){exactBudget(W7)Zr N<=15)exactBitmaskDP(W7,Yz TL*0.30,Zp+0.6));Y0 exactWindowDP(W7,Yz TL*0.25,Zp+0.45)H4 W7.Xc>B){Hg(W7,Ve,7,1,1e10,TL*0.2)Yy pass=0;pass<8&&W7.Xc>B&&Zp<TL*0.18;++pass)mergeChains(W7,Ve,0,N,1e6)Yy restart=0;W7.Xc>B&&Zp<TL*0.96;++restart){Zs attempt=W7;if(restart%3==1){Zi Z3&p=Q4[Zv(Q4 Yi)].Xv;if(X2(p))attempt.W0 p);}budgetPhase(attempt,Ve,Yz TL*0.96,Zp+TL*0.065)H4 attempt.
Xc<W7.Xc)W7=Ln(attempt)Zr W7.Xc>B)Hg(W7,Ve,7,1+Zv(5),1e10,TL*0.96);}}Yv(W7);{Zc mobility=0;W5)mobility+=hi[i]-lo[i]Vj cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;anneal(W7,Ve,TL*(N<50?.962:cutoff),.7);W7=Ue?W7:Kk;if(N>=50&&!Ue Qg tm=Zp Zr Ls)net.solve(W7,Yz TL*.945,tm+TL*0.05));buildNetEdges()Vj preBF=U8;Ze Band w;w.apply(W7,Ve,TL*.98)Zr Ls&&U8>preBF+Wi&&Zp<TL*.990){W7=Kk;net.solve(W7,Yz TL*.992,Zp+TL*0.015),Xi 0,Ls-960));}}}Zs s=Ue?W7:Kk;polish(s,TL*0.994)Zr!Ue&&Zp<TL){s=Kk;polish(s,TL);}}Qw&out=Ue?W7.p:Kk.p;string buf Qi){buf+=to_string(out[mirrored?Hm-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;}
