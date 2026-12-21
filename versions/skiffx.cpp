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
#define Za for(int
#define Zb double
#define Zc int
#define Zd return
#define Ze static
#define Zf continue;
#define Zg vector
#define Zh const
#define Zi ;for(
#define Zj uint32_t
#define Zk State&s
#define Zl push_back(
#define Zm junction
#define Zn WindowPenalty
#define Zo State
#define Zp false;
#define Zq ;if(
#define Zr shortlist
#define Zs rng.range
#define Zt uint64_t
#define Zu unsigned
#define Zv elapsed()
#define Zw pressure
#define Zx (size_t
#define Zy size_t
#define Zz best
#define Z0 deadline
#define Z1 price
#define Z2 s.p
#define Z3 auto
#define Z4 [505]
#define Z5 s.invQG
#define Z6 Ze inline
#define Z7 Za i=0;i
#define Z8 Zg<Zc
#define Z9 numeric_limits<Zb>::infinity()
#define Ya Za v=0;v<N;
#define Yb ){Zc
#define Yc Zd Zp
#define Yd Ze void
#define Ye Za k=0;k
#define Yf Za u=0;u<N;u++)
#define Yg Za u=0;u<N;u++
#define Yh Zk,Zh Move&m
#define Yi s.pos
#define Yj offerBest(s);
#define Yk count
#define Yl .size()
#define Ym begin()
#define Yn next
#define Yo Za u=0;u<N;
#define Yp offerBest
#define Yq bool
#define Yr Zd true;
#define Ys struct
#define Yt void
#define Yu s.PO
#define Yv Zh Zk
#define Yw prefix
#define Yx Za k
#define Yy width
#define Yz ){if(
#define Y0 else
#define Y1 while(
#define Y2 s.PP
#define Y3 recent
#define Y4 distance
#define Y5 (Zc a,Zc b
#define Y6 cost
#define Y7 weight
#define Y8 min(
#define Y9 Y1 IN[IP]>='0'&&IN[IP]<='9'
#define Xa sizeof(Zc)
#define Xb Za a=0;a
#define Xc Za j=0;j
#define Xd break;
#define Xe ;Zc
#define Xf diff
#define Xg Yb a=m.a,b=m.b,c
#define Xh impossible
#define Xi [&](Zc
#define Xj INV_B
#define Xk __builtin_ctzll
#define Xl value
#define Xm precedenceBlock
#define Xn fraction
#define Xo mainPass
#define Xp max(
#define Xq empty()
#define Xr readInt()
#define Xs Z2[k]
#define Xt second
#define Xu m.type
#define Xv start
#define Xw front
#define Xx right
#define Xy last
#define Xz side
#define X0 )Zf Zc
#define X1 validOrder
#define X2 total
#define X3 int16_t
#define X4 preferred
#define X5 524287)
#define X6 RNG&rng
#define X7 Za v:succ
#define X8 }if(
#define X9 rng.Yn()
#define Va rng
#define Vb left
#define Vc frac
#define Vd Y0 if(
#define Ve 131071)
#define Vf r.range
#define Vg scale
#define Vh iters
#define Vi Ze Zb
#define Vj Ze Zc
#define Vk Zh Zb
#define Vl ;Zb
#define Vm Z7<N;i++
#define Vn netEdgeTotal
#define Vo &65535
#define Vp applyMove(s,m)
#define Vq Za u:pred[v]
#define Vr mask
#define Vs >>17)
#define Vt smithRatio
#define Vu forbidden
#define Vv delta
#define Vw hi[v]
#define Vx Yi[v]
#define Vy Zg<char>
#define Vz len
#define V0 s.at
#define V1 clamp(
#define V2 m.c
#define V3 Ya v++)if
#define V4 ;Za
#define V5 Zh Zc
#define V6 m.a
#define V7 Z2[i
#define V8 PIN[v]
#define V9 Za b=0;b
#define Ua )Zf Zb
#define Ub lo[v]
#define Uc (IN[IP++]-'0')
#define Ud dGi;s.Ei+=m.dEi;s.syncGE(
#define Ue 1.0
#define Uf coalFwd
#define Ug units
#define Uh chain
#define Ui Zb Z1,Zb Zw
#define Uj .001+38*Y8.01,Z5)
#define Uk Move
#define Ul invT
#define Um before
#define Un __builtin_ctz
#define Uo prepareIncoming()
#define Up s,m)
#define Uq -0.002*rv
#define Ur fullCost(p)
#define Us key
#define Ut accepted
#define Uu makeCandidates()
#define Uv IN[IP]==
#define Uw BEST.p.Xq
#define Ux Z7<N;++i
#define Uy resize
#define Uz coalBwd
#define U0 BEST_F
#define U1 freeAll
#define U2 multiplier
#define U3 reject
#define U4 memory0
#define U5 tokens
#define U6 offset
#define U7 fill_n
#define U8 bestSeedCost
#define U9 init(
#define Wa constexpr Zc
#define Wb deltaF(s,m
#define Wc x=Z2[a],y=Z2
#define Wd 1e-12
#define We order
#define Wf carry
#define Wg slope
#define Wh feasibleSamples
#define Wi Z6 Yq
#define Wj Yx=a;k<b;k++
#define Wk BEST
#define Wl (Zc)
#define Wm u][v]
#define Wn pred
#define Wo depth
#define Wp cells
#define Wq first
#define Wr ;}Zc
#define Ws >>32)
#define Wt Ya++v
#define Wu assign(N
#define Wv Zn::Y4
#define Ww win.X2
#define Wx k+1]
#define Wy a,b)
#define Wz Zc v){Zd
#define W0 i][j]
#define W1 Yu[b]-Yu[a]
#define W2 Y6+=m.dC;s.Gi+=m.Ud)
#define W3 rebuild
#define W4 prevDepth
#define W5 costPrice
#define W6 incumbent
#define W7 candidate
#define W8 1ULL<<
#define W9 .jobs
#define Qa Va.uni()
#define Qb ;Ye<N;k++
#define Qc Y2[b]-Y2[a]
#define Qd pos
#define Qe rank
#define Qf swap
#define Qg coin
#define Qh gain
#define Qi ){Zb
#define Qj considerRoute
#define Qk end()
#define Ql Y3.Yk
#define Qm deltaBlock(Up
#define Qn Ue/Xp Ue,Qsum
#define Qo memcpy
#define Qp row
#define Qq coverBound
#define Qr BADN
#define Qs parent
#define Qt Zh Z8>
#define Qu ;memmove(p
#define Qw v=Y3.Yn[u]
#define Qx ++Yb
#define Qy hi[u]
#define Qz r.Yn()
#define Q0 cutoff=Xp 0.,ans.Us-noise)-center
#define Q1 bits
#define Q2 repairToward
#define Q3 seeds
#define Q4 PREFN
#define Q5 alpha
#define Q6 prior
#define Q7 feasibleMove
#define Q8 altered
#define Q9 from
#define Ja prev
#define Jb shift
#define Jc dueOrder
#define Jd layer
#define Je selected
#define Jf Ze Yq
#define Jg Zc((
#define Jh .002*rv
#define Ji O[v]
#define Jj )Zh{Zd
#define Jk cur
#define Jl m.b
#define Jm alternatives(s);Uu;initQ(Zr);Uo
#define Jn pass
#define Jo gap
#define Jp edgeScale
#define Jq span
#define Jr nextMerge
#define Js available
#define Jt mustFresh
#define Ju nxtL
#define Jv Y5){Zd
#define Jw Z2.data()
#define Jx Xi i,Zc j
#define Jy s,Va,m
#define Jz refreshValues(s);refreshBad(s)
#define J0 x=Z2[p1],y=Z2[p2
#define J1 Yh Xg=m.j,d=V2+1
#define J2 nth_element
#define J3 short
#define J4 netEdgeFreq
#define J5 netStrength
#define J6 job
#define J7 Ze Z8
#define J8 Zh Yh
#define J9 u,v)
#define Ka Zi Zy i=0;i
#define Kb Zh Zj M=0x1FFFFu;m.dGi=Jg n1&M
#define Kc 56&15)<activeP&&na)u=active[(
#define Kd val
#define Ke Mask
#define Kf true;
#define Kg y==x||y==x+1)Yc
#define Kh changed
#define Ki .000002
#define Kj ranking
#define Kk choices
#define Kl scheduleBy(
#define Km (Zj)
#define Kn Zl v)
#define Ko ;}Y0
#define Kp >>19)
#define Kq Zk,Zn&w
#define Kr dEi+=Jg t Vs+(z Vs)-Jg l Vs
#define Ks flow
#define Kt remCount
#define Ku lambda
#define Kv precedenceSwap
#define Kw edgePrices
#define Kx .001
#define Ky limit
#define Kz trace
#define K0 high
#define K1 unit
#define K2 generation
#define K3 minbin
#define K4 improved
#define K5 costWeight
#define K6 frontierSearch
#define K7 ~0ULL
#define K8 )if(
#define K9 back()
#define Ha template<class
#define Hb s.Y6
#define Hc net.n
#define Hd Xo&&Zr
#define He p[k]
#define Hf lo[u]
#define Hg N;++k
#define Hh crossed[u]
#define Hi bitOf[k]
#define Hj pair<Zc,Zc
#define Hk Za t=0;t
#define Hl temp+(b-a)
#define Hm Yb p1=V6,p2=V2
#define Hn Uk m Zq!propose(Jy)Ua d=Wb
#define Ho dEi=Jg n1 Vs+(n2 Vs+(n3 Vs
#define Hp Zb)Gi*0.001;E=(Zb)Ei*0.001
#define Hq Wf>=0?Wf:coins[X9&4095]/Ul
#define Hr win
#define Hs >>16
#define Ht N-1
#define Hu syncGE()
#define Hv )Zf if(
#define Hw Yi[u]
#define Hx [i])
#define Hy (branch?Xt:Zz)
#define Hz seen
#define H0 base
#define H1 scal
#define H2 soft
#define H3 Zc(PIN Hx,X3(lo Hx,X3(hi Hx
#define H4 Yb u
#define H5 0;Zc
#define H6 m.dC
#define H7 ){Z3
#define H8 w.Yw
#define H9 ]Zq v<0)Yc
#define La Yv,RNG&r,Uk&m
#define Lb v=0;Y9)v=v*10
#define Lc ;Zj e=Zm[x][y]
#define Ld J8 Xg=V2,lenA=b-a,lenB=c
#define Le j Qx w=Xp 0,Xp LOK[j]-sh
#define Lf ANC_W
#define Lg indeg
#define Lh place
#define Li fresh
#define Lj merit
#define Lk extension
#define Ll chainStep
#define Lm )Zq
#define Ln Z6 Zb
#define Lo Zb Z0
#define Lp dest]
#define Lq std::move
#define Lr refresh(s
#define Ls Z2.Ym
#define Lt Z1,Zw
#define Lu ;Xb<N;
#define Lv -Jg o1 Vs+(o2 Vs+(o3 Vs
#define Lw Zq t>Z0)Xd Zb Vc=(t-Xv)
#define Lx fullGEi(Z2,s.Gi,s.Ei);s
#define Ly PIN
#define Lz ANC_BS
#define L1 DESC_BS
#define L2 placed
#define L3 listSchedule
#define L4 QG_EST
#define L5 feasibleSwap
#define L6 bid
#define L7 gammaX
#define L8 old
#define L9 update
#define Ta reverse
#define Tb origin
#define Tc retried
Ys RNG{Zt s;explicit RNG(Zt x):s(x?x:88172645463325252ULL){}Zt Yn(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Zb uni(){Zd(Yn()>>11)*(Ue/9007199254740992.0)Wr range(Zc n){Zd Wl(((Yn()Ws*(Zt)Km n)Ws;}};Ze Zh char*envs(Zh char*k,Zh char*d){Zh char*v=getenv(k);Zd v?v:d;}Ze Vy IN;Ze Zy IP=0;Yd readAll(){IN.Uy(1<<22);Zy Vz=0 Zi;;Yz Vz==IN Yl)IN.Uy(IN Yl*2);Zy r=fread(IN.data()+Vz,1,IN Yl-Vz,stdin)Zq r==0)Xd Vz+=r;}IN.Uy(Vz);IN.Zl 0);}Yd skipWs(){Y1 IN[IP]&&(Uv' '||Uv'\n'||Uv'\r'||Uv'\t'||Uv'\v'||Uv'\f'))IP++;}Ze ll Xr{skipWs();ll Lb+Uc;Zd v;}Ze Zj readMilli(){skipWs();Zj Lb+Km Uc;v*=1000;if(Uv'.'){IP++;Zj Vg=100;Y9){v+=Vg*Km Uc;Vg/=10;}}Zd v;}Vi readReal(){skipWs()Vl Lb+Uc Zq Uv'.'){IP++Vl f=0.1;Y9){v+=Uc*f;f*=0.1;}}Zd v;}Vj N;Ze ll L0,B;Ze Zg<Zb>Qv;Ze Zg<ll>O,Ly,POUT;Ze Zg<Zj>SR;Ze Zg<Z8>>succ,Wn;J7>lo,hi;Vi Qsum,U;Z6 Zj sr Jv(a<0||b<0)?0u:SR[Zx)a*N+b];}Ln sv Jv(a<0||b<0)?0.0:(Zb)(SR[Zx)a*N+b]&0x1FFFFu)*0.001;}Ln rv Jv(a<0||b<0)?0.0:(Zb)(SR[Zx)a*N+b]Vs*0.001;}Ln logq(Zb G){Zd U==0?0.0:log(Xp Qsum+G,Wd));}Vi Xj=Ue;Ln dlogqFast(Zb G,Zb invQG,Zb dG Yz U==0)Zd 0.0;if(invQG>Ue||Qsum+G+dG<Ue)Zd logq(G+dG)-logq(G)Vl x=dG*invQG;if(x>=0.05||x<=-0.05)Zd logq(G+dG)-logq(G);Zd x*(Ue-x*(0.5-x*(Ue/3.0-x*0.25)));}Ln fastAccept(Zb z Qi zc=z>-20.0?z:-20.0;zc=zc<0.0?zc:0.0;int32_t Q1=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Qo(&r,&Q1,sizeof r)Vl v=z>-20.0?(Zb)r:0.0;Zd z>=0.0?Ue:v;}Jf mirrored;Ze ll anchorCost;Ze ll fullCost(Qt&p){ll ctx=0,c=anchorCost;Za a:p){c+=Ly[a]*ctx;ctx+=O[a];}Zd c;}Yd fullGEi(Qt&p,ll&Gi,ll&Ei){Gi=Ei=0;Ye+1<N;k++){Zj v=SR[Zx)He*N+p[Wx];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Yd fullGE(Qt&p,Zb&G,Zb&E){ll Gi,Ei;fullGEi(p,Gi,Ei);G=(Hp;}Vi scoreF(Qt&p Qi G,E;fullGE(p,G,E);Zd logq(G)-(Zb)Ur/(Zb)B-0.002*E;}Jf X1(Qt&p Yz(Zc)p Yl!=N)Yc Z8>Qd(N,-1)Qb Yz He<0||He>=N||Qd[He]!=-1)Yc Qd[He]=k;}Yf{if(Qd[u]<Hf||Qd[u]>Qy)Yc X7[u]K8 Qd[u]>=Qd[v])Yc}Yr}Ys Data{Zc o,p;X3 e,l;};Ze Data data0 Z4;J7>topo;Vj Lf=0;Ze Zg<Zt>Lz,L1;Wi isAnc Jv(Lz[Zx)a*Lf+(b>>6)]>>(b&63))&1ULL;}Wi hasInter Y5){Zh Zt*da=&L1[Zx)a*Lf],*ab=&Lz[Zx)b*Lf]V4 w=0;w<Lf;++w)if(da[w]&ab[w])Yr Yc}Wi canBeAdj Jv a!=b&&!isAnc(Wy&&Xp lo[a]+1,lo[b])<=Y8 hi[a]+1,hi[b])&&!hasInter(Wy;}Yd propagateWindows(){Z8>Lg(N,0);Yf X7[u])Lg[v]++;topo.clear();Z8>st;Yf if(!Lg[u])st.Zl u);Y1!st.Xq H4=st.K9;st.pop_back();topo.Zl u);X7[u]K8--Lg[v]==0)st.Kn Wr W=(N+63)/64;Lf=W;Zg<Zt>desc(Zx)N*W,0),anc(Zx)N*W,0)V4 i=Ht;i>=0;i--H4=topo[i];X7[u]){desc[Zx)u*W+v/64]|=W8(v%64)V4 w=0;w<W;w++)desc[Zx)u*W+w]|=desc[Zx)v*W+w];}}Vm Yb v=topo[i];Vq){anc[Zx)v*W+u/64]|=W8(u%64)V4 w=0;w<W;w++)anc[Zx)v*W+w]|=anc[Zx)u*W+w];}}Lz=anc;L1=desc;Z3 members=[&](Zh Zg<Zt>&bs,Zc u){Z8>out;Za w=0;w<W;w++){Zt x=bs[Zx)u*W+w];Y1 x Yb b=Xk(x);out.Zl w*64+b);x&=x-1;}}Zd out;}V4 round=0;round<4;round++){Yq Kh=Zp Za i=Ht;i>=0;i--H4=topo[i];Z8>d=members(desc,u)Zq d.Xq)Zf Z8>hs;Za v:d)hs.Zl Vw);sort(hs.Ym,hs.Qk)Xe Zz=Qy Zi Zy k=0;k<hs Yl;k++)Zz=Y8 Zz,hs[k]-Wl(k+1)Lm Zz<Qy){Qy=Zz;Kh=Kf}}Vm Yb v=topo[i];Z8>a=members(anc,v)Zq a.Xq)Zf Z8>ls;Za u:a)ls.Zl Hf);sort(ls.rbegin(),ls.rend())Xe Zz=Ub Zi Zy k=0;k<ls Yl;k++)Zz=Xp Zz,ls[k]+Wl(k+1)Lm Zz>Ub){Ub=Zz;Kh=Kf}X8!Kh)Xd}}Jf edfFrom(Zh Vy&L2,Zc Xv,Z8>*out=nullptr){Z8>Lg(N,0);Yf if(!L2[u])X7[u])Lg[v]++;Zg<Z8>>bucket(N+1);priority_queue<Hj>,Zg<Hj>>,greater<Hj>>>ready;Z3 release=Xi v,Zc k Yz Ub<=k)ready.push({Vw,v});Y0 bucket[Ub].Kn;};Yf if(!L2[u]&&Lg[u]==0)release(u,Xv);Yx=Xv;k<N;k++){Za v:bucket[k])ready.push({Vw,v});bucket[
k].clear(Lm ready.Xq)Yc Z3[h,v]=ready.top();ready.pop(Lm h<k)Yc if(out)out->Kn V4 w:succ[v]K8--Lg[w]==0)release(w,k+1);}Yr}Ha Priority,class OnPick>J7>L3(Priority priority,OnPick onPick){Z8>incoming(N),due(N),We;Vy L2(N);Wt){incoming[v]=Wn[v]Yl;++due[Vw];}Ye<Hg Yb Yk=0,cut=k Zi;cut<N;++cut){Yk+=due[cut]Zq Yk>=cut-k+1)Xd}Zc Zz=-1,Xy=k?We.K9:-1;Zb Xl=-Z9;Wt Yz L2[v]||incoming[v]||Ub>k||Vw>cut||Vw<k Ua x=priority(Xy,v)Zq x>Xl){Zz=v;Xl=x;}X8 Zz<0)Zd{};We.Zl Zz);L2[Zz]=1;--due[hi[Zz]];X7[Zz])--incoming[v];onPick(Zz);}Zd We;}J7>Kl Zh function<Zb(Zc,Zc)>&priority){Zd L3(priority,[]Wl{});}J7>Q2(Qt&desired){Z8>Qe(N)Qb)Qe[desired[k]]=k;Zd Kl Xi,Wz-(Zb)Qe[v];});}Vi L4=Ue;Ln wEdge Jv sv(Wy-0.002*L4*rv(Wy;}Vi Vt(Wz Ji==0?1e18:(Zb)V8/(Zb)Ji;}Ys Dinic{Ys E{Zc to;Zb cap;Zc rev;};Zg<Zg<E>>g;Z8>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Yt add Y5,Zb c){g[a].Zl{b,c,Wl g[b]Yl});g[b].Zl{a,0,Wl g[a]Yl-1});}Yq bfs(Zc s,Zc t){fill(lvl.Ym,lvl.Qk,-1);lvl[s]=0;Z8>q{s}Ka<q Yl;i++)for(Z3&e:g[q[i]]K8 e.cap>Wd&&lvl[e.to]<0){lvl[e.to]=lvl[q[i]]+1;q.Zl e.to);}Zd lvl[t]>=0;}Zb dfs(Zc v,Zc t,Zb f Yz v==t)Zd f;Za&i=it[v];i<Wl g[v]Yl;i++){E&e=g[v][i]Zq e.cap>Wd&&lvl[e.to]==lvl[v]+1 Qi d=dfs(e.to,t,Y8 f,e.cap)Lm d>Wd){e.cap-=d;g[e.to][e.rev].cap+=d;Zd d;}}}Zd 0;}Zb Ks(Zc s,Zc t Qi f=0;Y1 bfs(s,t)){fill(it.Ym,it.Qk,0);Y1 Zb d=dfs(s,t,1e300))f+=d;}Zd f;}Vy sourceSide(Zc s){Vy Hz(g Yl,0);Z8>q{s};Hz[s]=1 Ka<q Yl;i++)for(Z3&e:g[q[i]]K8 e.cap>Wd&&!Hz[e.to]){Hz[e.to]=1;q.Zl e.to);}Zd Hz;}};J7>smithWithin(Zh Vy&inSet){Z8>Vb(N,0);V3(inSet[v])Vq)if(inSet[u])Vb[v]++;priority_queue<pair<Zb,Zc>>pq;V3(inSet[v]&&!Vb[v])pq.push({Vt(v),-v});Z8>out;Y1!pq.Xq Yb v=-pq.top().Xt;pq.pop();out.Kn V4 w:succ[v]K8 inSet[w]&&--Vb[w]==0)pq.push({Vt(w),-w});}Zd out;}J7>sidneyOrder(Lo){Vy rem(N,1)Xe Kt=N;Z8>out;Y1 Kt>0&&Zv<Z0){Z8>avail;V3(rem[v]){Yq ok=Kf Vq)if(rem[u]){ok=Zp Xd}if(ok)avail.Kn Wr zero=-1;Za v:avail)if(Ji==0){zero=v;Xd}if(zero>=0){out.Zl zero);rem[zero]=0;Kt--;Zf}Zc bestV=avail[0]V4 v:avail)if(Vt(v)>Vt(bestV))bestV=v;Vy A(N,0);A[bestV]=1;Zb Ku=Vt(bestV),Vg=1;V3(rem[v])Vg+=V8+Ku*Ji V4 iter=0;iter<40;iter Qx s=N,t=N+1;Dinic d(N+2)Vl Qd=0;V3(rem[v]Qi w=V8-Ku*Ji Zq w>0){d.add(s,v,w);Qd+=w;}Vd w<0)d.add(v,t,-w);Vq)if(rem[u])d.add(v,u,1e300);}Zb f=d.Ks(s,t)Zq Qd-f<=1e-9*Vg)Xd Vy Xz=d.sourceSide(s),C(N,0)Vl sp=0,so=H5 cnt=0;V3(rem[v]&&Xz[v]){C[v]=1;sp+=V8;so+=Ji;cnt++;X8!cnt||so<=0)Xd Zb nl=sp/so;if(nl<=Ku*(1+Wd))Xd Ku=nl;A=C;}Z8>part=smithWithin(A)V4 v:part){out.Kn;rem[v]=0;Kt--;}X8 Kt>0)Za v:smithWithin(rem))out.Kn;Zd out;}Yd jointSeeds(Zg<pair<string,Z8>>>&Q3,X6,Lo){Zg<ll>extra(N*N),initial(N);Yo++u)Wt){ll inversion=Xp 0LL,Ji*Ly[u]-O[u]*V8);extra[u*N+v]=inversion;initial[v]+=inversion;}Vk prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zi Zb Z1:prices Yz Zv>Z0)Xd Z3 loss=initial;Z3 Xl=Xi Xy,Wz wEdge(Xy,v)/L4-Z1*Zb(loss[v])/B+0.04*Qa/N;};Z3 picked=Xi u){Wt)loss[v]-=extra[u*N+v];};Z3 We=L3(Xl,picked)Zq X1(We))Q3.Zl{"joint",Lq(We)});}}J7>assignment(Zh Zg<Zb>&w,Zc n,Zb sign){Vk INF=Z9;Zg<Zb>u(n+1,0),v(n+1,0),minv(n+1);Z8>p(n+1,0),way(n+1,0);Vy used(n+1)V4 i=1;i<=n;i++){p[0]=i;Zc j0=0;fill(minv.Ym,minv.Qk,INF);fill(used.Ym,used.Qk,0);do{used[j0]=1;Zc i0=p[j0],j1=0;Zb Vv=INF;Vk*Qp=&w[Zx)(i0-1)*n]V4 j=1;j<=n;j++K8!used[j]Qi Jk=sign*Qp[j-1]-u[i0]-v[j]Zq Jk<minv[j]){minv[j]=Jk;way[j]=j0;X8 minv[j]<Vv){Vv=minv[j];j1=j;}}Xc<=n;j++K8 used[j]){u[p[j]]+=Vv;v[j]-=Vv Ko minv[j]-=Vv;j0=j1;}Y1 p[j0]!=0);do{Zc
j1=way[j0];p[j0]=p[j1];j0=j1;}Y1 j0);}Zd p;}J7>cycleCoverPath(Zb&Qq Yb n=N+1;Vk FORBID=-1e7;Zg<Zb>w(Zx)n*n,FORBID)Lu a++)V9<N;b++Yz!canBeAdj(Wy)Zf w[Zx)a*n+b]=wEdge(Wy;}Ya v++Yz Ub==0)w[Zx)N*n+v]=0;if(Vw==Ht)w[Zx)v*n+N]=0;}Z3 p=assignment(w,n,-1);Z8>nxt(n)V4 j=1;j<=n;j++)nxt[p[j]-1]=j-1;Qq=0;Xb<n;a++)Qq+=w[Zx)a*n+nxt[a]];Z8>cyc(n,-1);Z3 label=[&](){fill(cyc.Ym,cyc.Qk,-1)Xe c=0;Za s=0;s<n;s++K8 cyc[s]<0 Yb x=s;Y1 cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;}Zd c;}Xe ncyc=label();Y1 ncyc>1 Qi Zz=-Z9;Zc ba=-1,bb=-1;Xb<n;a++Qi wa=w[Zx)a*n+nxt[a]]V4 b=a+1;b<n;b++K8 cyc[a]!=cyc[b]Qi g=w[Zx)a*n+nxt[b]]+w[Zx)b*n+nxt[a]]-wa-w[Zx)b*n+nxt[b]]Zq g>Zz){Zz=g;ba=a;bb=b;}}}Qf(nxt[ba],nxt[bb]);ncyc=label();}Z8>path;Za x=nxt[N];x!=N;x=nxt[x])path.Zl x);Zd path;}Ys Zo{Z8>p,Qd;Zg<ll>PO,PP;ll Y6=0,Gi=0,Ei=0;Zb G=0,E=0,invQG=Ue;Yt Hu{G=(Hp;invQG=(Qsum+G>=Ue)?(Ue/(Qsum+G)):2.0;}Yt U9 Qt&perm){p=perm;Qd.Wu,0);PO.Wu+1,0);PP.Wu+1,0);W3(0,Ht);Y6=Ur;fullGEi(p,Gi,Ei);Hu;}Yt W3(Zc a,Zc c){Yx=a;k<=c;k++){Qd[He]=k;PO[Wx=PO[k]+O[He];PP[Wx=PP[k]+Ly[He];}}Zb F(Jj logq(G)-(Zb)Y6*Xj-0.002*E Wr at(Zc k Jj(k<0||k>=N)?-1:He;}};Ys Uk{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z6 Yt deltaBlock(Yv,Uk&m Xg=V2;Zc pa=V0(a-1),x1=Z2[a],xb=Z2[b-1],y1=Z2[b],yc=Z2[c],nc=V0(c+1);Zj o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc);Kb)+(n2&M)+(n3&M))-Jg o1&M)+(o2&M)+(o3&M));m.Ho)Lv);ll OA=W1,PA=Qc,OB=Yu[c+1]-Yu[b],PB=Y2[c+1]-Y2[b];H6=OB*PA-OA*PB;}Wi Xm(Ld-b+1;if(lenA<=lenB){Wj)Za y:succ[Xs]Yb q=Yi[y]Zq q>=b&&q<=c)Yc}}Y0{Yx=b;k<=c;k++)Za x:Wn[Xs]Yb q=Yi[x]Zq q>=a&&q<b)Yc}}Yr}Wi feasibleBlock(Ld-b+1;Wj)if(k+lenB>hi[Xs])Yc Yx=b;k<=c;k++K8 k-lenA<lo[Xs])Yc Zd Xm(Up;}Z6 Yt applyBlock(Yh Yb*p=Jw+V6,x=Jl-V6,y=V2+1-Jl,t Z4 Zq x<y){Qo(t,p,Xa*x)Qu,p+x,Xa*y);Qo(p+y,t,Xa*x)Ko{Qo(t,p+x,Xa*y)Qu+y,p,Xa*x);Qo(p,t,Xa*y);}s.W3(V6,V2);}Z6 Yt deltaSwap(Yv,Uk&m Hm;Zc J0],a=V0(p1-1),b=Z2[p1+1],c=Z2[p2-1],d=V0(p2+1);Zj o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d);Kb)+(n2&M)+(n3&M)+(n4&M))-Jg o1&M)+(o2&M)+(o3&M)+(o4&M));m.Ho+(n4 Vs)Lv+(o4 Vs);ll OM=Yu[p2]-Yu[p1+1],PM=Y2[p2]-Y2[p1+1];H6=(O[y]-O[x])*PM+O[y]*Ly[x]+OM*Ly[x]-O[x]*Ly[y]-OM*Ly[y];}Wi Kv(J8 Hm,J0]V4 z:succ[x]Yb q=Yi[z]Zq q>p1&&q<=p2)Yc}Za z:Wn[y]Yb q=Yi[z]Zq q>=p1&&q<p2)Yc}Yr}Wi L5(J8 Hm,J0]Zq hi[x]<p2||lo[y]>p1)Yc Zd Kv(Up;}Z6 Yt applySwap(Yh){Qf(Z2[V6],Z2[V2]);s.W3(V6,V2);}Z6 Zc pickDist(X6 Yz N<=1)Zd 1;Zt r=X9;Zj hi32=Km(r Ws,lo32=Km r;Zc lim=(lo32<3435973837u)?Y8 Ht,12):(Ht);Zd 1+Wl(((Zt)hi32*Km lim)Ws;}Ze Zg<Z8>>X4;J7>PREF,Q4;Vi res Z4,L6 Z4,Y7 Z4 Z4,Q5,bPrice,L7;Vj Wo;Vi tax Z4 Z4,toll;Ze ll prof Z4 Z4;Vj lowP Z4,highP Z4;Yd slotPrices(){Yg Yb l=0,n=0;ll a Z4;V3(u!=v Yz isAnc(J9||Vw<=Hf)++l;Vd!isAnc(v,u)&&Ub<Qy)a[n++]=Ji*Ly[u]-O[u]*V8;}sort(a,a+n);ll*p=prof[u];p[l]=0;Ye<n;++k)p[l+Wx=p[l+k]+a[k]Xe x=lowP[u]=Xp l,Hf),y=highP[u]=Y8 l+n,Qy);ll H0=*min_element(p+x,p+y+1);Yx=x;k<=y;k++)He-=H0;}Yf Ya v Qx l=Xp lowP[u],lowP[v]-1),r=Y8 highP[u],highP[v]-1)Zq l>r){tax[Wm=1e5;Zf}Z3 f=Xi k){Zd prof[u][k]+prof[v][Wx;};Y1 l<r Yb m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Y0 r=m;}tax[Wm=Xj*f(l);}}Yd Kw(Zb t){Q5=.72;bPrice=.55;L7=.48;Wo=4;Yo++u)Wt)Y7[Wm=canBeAdj(J9?sv(J9*t-Jh(J9-toll*tax[Wm:-1e9;Za Jn=0;Jn<Wo;++Jn){Ux Qi Zz=-1e6,Xt=Zz;Xc<N;++j Qi q=Jn%2?Y7[j][i]-res[j]:Y7[W0-L6[j]Zq q>Zz)Xt=Zz,Zz=q;Vd q>Xt)Xt=q;X8 Xt<-10)Xt=Zz<-10?0:Zz;Zb&x=Jn%2?L6[i]:res[i];x=.55*x+.45*(bPrice*Xt+(1-bPrice)*Zz);}}}Yd alternatives
(Yv){Za Jn=0;Jn<2;++Jn){Ux Qi Zz=-1e6;Xc<N;++j Yz Yi[Jn%2?i:j]==1+Yi[Jn%2?j:i]Ua q=Jn%2?Y7[j][i]-res[j]:Y7[W0-L6[j];Zz=Xp q,Zz);X8 Zz<-10 Ua&x=Jn%2?L6[i]:res[i];x=(x+Zz)*.5;}}}Yd Uu{X4.Wu,{})Lu++a H7&Qp=X4[a]V4 b=0;b<N;++b)if(canBeAdj(Wy)Qp.Zl b)Xe Yk=Y8 24,Zc(Qp Yl));partial_sort(Qp.Ym,Qp.Ym+Yk,Qp.Qk,Xi x,Zc y){Zd Y7[a][x]-Q5*L6[x]>Y7[a][y]-Q5*L6[y];});Qp.Uy(Yk);}PREF.assign(Zx)N*24,0);Q4.Wu,0)Lu++a){Q4[a]=Wl X4[a]Yl;copy(X4[a].Ym,X4[a].Qk,PREF.Ym+Zx)a*24);}}Ys LinkHistory{Zc Yn Z4[16];Zu char pool Z4[16][16],options Z4[16];Yt indexRows(){Vm)Xc<Yk;j Qx n=0;Ye<Yk;k++K8 Yn[i][k]>=0&&Yn[i][k]!=Yn[W0)pool[W0[n++]=k;options[W0=n;}}Zc alternative(Zc i,Zc j,Zu seed Yb n=options[W0;Zd n?pool[W0[(seed*n)>>8]:j Wr Yk=0,slot=0;Yt save(Yv){Ux)Yn[V7]][slot]=V0(i+1);slot=(slot+1)&15;Yk=Y8 Yk+1,16);indexRows();}};Ze LinkHistory Y3;Vj Uf Z4,Uz Z4;Vj trust Z4,active Z4,na;Vj rare,activeP;Vi conf,Q6;Yd updateCoalitions(Yv,X6 Yz N<4)Zd;Vi ev Z4,tmp Z4;Z7+1<N;++i Yb a=V7],b=V7+1];ev[i]=sv(Wy*Z5 Uq(Wy Xe freq=0;Xc<Ql;j++)freq+=Y3.Yn[a][j]==b;trust[a]=freq;ev[i]+=conf*(Kx+40*Z5)*freq/16.;tmp[i]=ev[i];}na=0;trust[Z2.K9]=0;Xc<N;j++K8 trust[j]<rare)active[na++]=j;Zc qidx=((Ht)*58)/100;J2(tmp,tmp+qidx,tmp+(Ht))Vl thr=tmp[qidx]Xe Xv=0;Ux Yz i+1==N||ev[i]<thr||i-Xv+1>=16||!Zs(16)){Yx=Xv;k<=i;++k){Uf[Xs]=i-k+1;Uz[Xs]=k-Xv+1;}Xv=i+1;}}}Vj BADA Z4,Qr=0;Vi BESTV Z4;Yd refreshBad(Yv){Ze pair<Zb,Zc>Us Z4;Zc n=0;Ye+1<Hg Yb a=Xs,b=Z2[Wx Vl v=sv(Wy*Z5 Uq(Wy;Us[n++]={v-Xp v,BESTV[a])-L7*L6[b],a};}Qr=Xp 1,Y8 n,N/10));J2(Us,Us+Qr-1,Us+n);Z7<Qr;++i)BADA[i]=Us[i].Xt;}Jf propose(Yv,X6,Uk&m,Zu Zr=0){Zt r0=X9;Zj b0=Km(r0 Ws,b1=Km r0;if(N>=5&&b0<(Zr?3650722201u:2018634629u)Yb x=Wl(((Zt)b1*Km N)Ws,y;{V5 xb=Yi[BADA[((b1 Hs)*Km Qr)Hs]],msk=-Wl((Qr!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}V5 px=Z2[x];Zh Zj cs=Y8 Zr?Zr:24u,Km Q4[px]);Zt r1=X9 Xe prefDir=0;if(Zr&&Ql>=4&&(r1 Ws<1073741824u Yb v=Y3.Yn[px][Zs(Ql)H9 y=Vx;}Vd!cs||Km(r1 Ws<687194767u)y=Wl(((Zt)Km r1*Km N)Ws;Y0{Zj k1=1u+Km(((Zt)Km r1*cs)Ws Xe entry=PREF[Zx)px*24+Zs(Wl k1)];y=Yi[entry&0xFFFF];prefDir=entry Hs;X8 Kg Zt r2=X9 Xe glim=(Zr||Km(r2 Ws<2576980378u)?Y8 6,N):N;Zc Jo=1+Wl(((Zt)Km r2*Km glim)Ws;Zh Yq lt=x<y;Yq sd=(r2&1ULL)!=0;if(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zq Zr&&((r2>>42)&7ULL)<3ULL Yb clen=sd?Uf[Z2[y]]:Uz[px];Jo=clen Wr a1=sd?x+1:Xp 0,x-Jo+1),b1p=sd?y:x+1,c1=sd?Y8 Ht,y+Jo-1):y-1;Zc b2=sd?Y8 x,y+Jo):Xp y+1,x-Jo+1);Xu=0;V6=lt?a1:y;Jl=lt?b1p:b2;V2=lt?c1:x;Qm;Yr}if(N>=3&&b1<1073741824u Yb p1=Zs(N),d=1+pickDist(Va),p2=p1+d;if(p2>=N)Yc Xu=1;V6=p1;V2=p2;Jl=-1;deltaSwap(Up;Yr}Zj rl=Km(X9 Ws Xe Vz=1+(rl>=2362232013u)+(rl>=3435973837u)Zq rl>=3951369912u)Vz=4+Zs(5)Xe d=pickDist(Va),i=Zs(N);Zh Yq fw=(X9&1ULL)!=0;Xu=0;V6=fw?i:i-d;Jl=fw?i+Vz:i;V2=fw?i+Vz+d-1:i+Vz-1;if(V6<0||Jl<=V6||V2<Jl||V2>=N)Yc Qm;Yr}Wi four(Yv,X6,Uk&m,Zc Yy,Zc bias){Zt r=X9 Xe x=Zs(N),y Zq(r&7)<2&&Qr)x=Yi[BADA[Zs(Qr)]]Xe u=Z2[x]Zq(r&24)&&Q4[u])y=Yi[PREF[24*u+Zs(1+Zs(Y8 12,Q4[u])))]Vo];Vd(r&32)&&Ql>=4 Yb Qw[Zs(Ql)H9 y=Vx Ko y=Zs(N)Zq Kg Zc a=Y8 x+1,y),c=Xp x+1,y)Xe p=1+Zs(Yy),q=1+Zs(Yy)Zq(r&192)==0)p=Uf[Z2[y]],q=Uz[u]Zq((r>>12)&15)<(Zu)bias)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q Ko b=a+p,d=c+q;if(a<0||b>=c||d>N)Yc Xu=2;V6=a;Jl=b;V2=d-1;m.j=c;Z3 cross=Jx Yb x=V0(i-1),y=V0(j-1),v=V0(i),w=V0(j);Zj l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);m.dGi+=Jg t&Ve+(z&Ve)-Jg l&Ve+(h&Ve);m.Kr+(h Vs);};cross(a,c);cross(b,d);H6=(Yu[d]-Yu[b])*(Y2[c]-Y2[a])-(Y2[d]-Y2[b]
)*(Yu[c]-Yu[a]);Yr}Wi fourPrec(Zh J1;Wj)X7[Xs]K8 Vx>=b&&Vx<d)Yc Yx=c;k<d;k++)Za v:Wn[Xs]K8 Vx>=b&&Vx<c)Yc Yr}Wi fourFeas(Zh J1;Wj)if(k+d-b>hi[Xs])Yc Yx=c;k<d;k++K8 k+a-c<lo[Xs])Yc Zc step=d-c-(b-a)Zq step)Yx=b;k<c;k++K8 k+step<lo[Xs]||k+step>hi[Xs])Yc Zd fourPrec(Up;}Yd fourApply(J1;Zc temp Z4;Z3 p=Jw;copy(p+a,p+b,temp);copy(p+c,p+d,Hl)Qu+a+(d-c),p+b,(c-b)*Xa);copy(temp,Hl,p+d-(b-a));copy(Hl,Hl+(d-c),p+a);s.W3(a,d-1);}Wi Q7(J8){Zd Xu==2?fourFeas(Up:Xu==0?feasibleBlock(Up:L5(Up;}Z6 Yt applyMove(Yh Yz Xu==2)fourApply(Up;Vd Xu==0)applyBlock(Up;Y0 applySwap(Up;s.W2;}Ln deltaF(J8,Zc phase,Zb Z1=Ue Yz phase==0)Zd-(Zb)H6*Xj;Vk v=dlogqFast(s.G,Z5,(Zb)m.dGi*0.001)-Z1*(Zb)H6*Xj-(Zb)m.dEi*2e-6;Zd(Hb+H6>B&&H6>0)?-Z9:v;}Vi estimateT0(Yv,X6,Zc phase Qi sum=H5 cnt=0;Za it=0;it<4000&&cnt<600;it++){Hn,phase)Zq d<0&&isfinite(d)){sum+=-d;cnt++;}}Zd cnt?(sum/cnt)/0.9:1e-6;}Ze Zo Wk;Vi U0=-Z9;Jf Q8;Yd Yp(Yv Yz Q8)Zd;if(Hb>B)Zd;Zb f=s.F(Lm f>U0){U0=f;Wk=s;}}Yd budgetPhase(Zk,X6,Lo){Zo cheapest=s;Zb T0=estimateT0(s,Va,0),T=T0,Ul=Ue/T,Xv=Zv Zi long it=0;Hb>B;it++Yz(it&255)==0 Qi t=Zv Lw/Xp 1e-9,Z0-Xv);T=T0*pow(1e-4,Vc);Ul=Ue/T;}Hn,0)Zq d<0&&Qa>=fastAccept(d*Ul)Hv!Q7(Up)Zf Vp Zq Hb<cheapest.Y6)cheapest=s;}s=Lq(cheapest);}Ys Zn{Ze Wa Vu=1000000;Yq U1=Zp Zc X2=0,Yw Z4={},D Z4,U2 Z4;alignas(32)X3 LOK[528],HIK[528],Y7[528];Yt adjust(Yv){Ye<Hg Yb&w=U2[Xs];w=V1 w+(D[k]?2:-1),4,20);}U9 s);Ye<Hg)Yw[Wx=Yw[k]+D[k];X2=Yw[N];}Vj Y4(Zc v,Zc k){Zd Xp{0,Ub-k,k-Vw});}Yt refresh(Yv,Zc k Yb v=Xs;LOK[k]=Ub-k;HIK[k]=k-Vw;Y7[k]=U2[v];D[k]=Y7[k]*Y4(v,k);}Yt U9 Yv){Ye<Hg)Lr,k)Wr Um(Zh Uk&m Jj X2?Yw[V2+1]-Yw[V6]:0;}Ha Reject>Yq run(Zc Q9,Zc to,Zc sh,Zc&Xf,Reject&U3)Zh{Za j0=Q9;j0<=to;j0+=16 Yb mx=0,sum=0;if(j0+15<=to){Za j=j0;j<j0+16;Le,HIK[j]+sh));mx=Xp mx,w);sum+=w*Y7[j];}}Y0{Za j=j0;j<=to;Le,HIK[j]+sh));mx=Xp mx,w);sum+=w*Y7[j];}X8 mx>8)Yc Xf+=sum;if(U3(Xf))Yc}Yr}Ha Reject>Zc Vv(J8,Zc L8,Reject U3)Zh{if(U1)Zd 0;V5 a=V6,b=Jl,c=V2;if(Xu==2 Yb j=m.j,d=c+1,z=-L8 Zq!run(a,b-1,d-b,z,U3)||!run(j,c,a-j,z,U3)||!run(b,j-1,d-j-b+a,z,U3))Zd Vu;Zd z;X8 Xu Yb Wc[c],u=Y4(x,c),v=Y4(y,a)Zq Xp J9>8)Zd Vu;Zd Y7[a]*u+Y7[c]*v-D[a]-D[c]Wr Xf=-L8;if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)Zd Vu Zq!run(a,b-1,c-b+1,Xf,U3)||!run(b,c,a-b,Xf,U3))Zd Vu;Zd Xf;}Yt L9(J8,Zc Xf Yz U1)Zd;V5 was=X2;X2+=Xf;V5 a=V6,c=V2;if(Xu==1){Lr,a);Lr,c)Ko Yx=a;k<=c;++k)Lr,k)Zq X2){Yx=was?a:0;k<=(was?c:Ht);++k)Yw[Wx=Yw[k]+D[k]Zq was&&Xf)Yx=c+2;k<=N;k++)Yw[k]+=Xf;}}};Vi rent;Ze Vk blend=0.253,alive=1.29,valuePrice=1.16;Ze Vk drop=2.4;Yd rerank(Yv,Zc u Yb i=Hw,Yk=0;Zb r=1./(Uj)Vl Us[24],Vg=0.002+100.0*Z5;Zc*Qp=PREF.data()+24*u;Za v:X4[u]Yb j=Vx,p=V0(j-1)Vl join=sv(J9*Z5 Uq(J9,lost=sv(p,v)*Z5 Uq(p,v)Xe dv=Wv(v,i+(i<j)),du=Wv(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yu[j]-Yu[i+1],pm=Y2[j]-Y2[i+1];dCv=Ji*pm-V8*om;dCu=om*Ly[u]-pm*O[u]Ko{ll om1=Yu[i+1]-Yu[j+1],pm1=Y2[i+1]-Y2[j+1],om2=Yu[i]-Yu[j],pm2=Y2[i]-Y2[j];dCv=om1*V8-pm1*Ji;dCu=O[u]*pm2-Ly[u]*om2;}Zb penV=Vg*Y8 0.5,0.06*dv)+V1 0.65*Zb(dCv)*Xj,-0.5*Vg,2.0*Vg)Vl penU=Vg*Y8 0.5,0.06*du)+V1 0.65*Zb(dCu)*Xj,-0.5*Vg,2.0*Vg)Xe entry=((penV<=penU?2:1)<<16)|v;Zb forgone=p<0?0:lost-res[p]Vl Xl=join-rent*tax[Wm-L7*forgone-(1-L7)*L6[v]*Q5-Y8 penV,penU)-Vg*(0.25*abs(i-j)/N)Zq p>=0)Xl-=Q6*Vg*(trust[p]/16.0)Zq v==X4[u].Xw())Xl+=.35*Vg;Zb z=join*r,reg=z-(L6[v]+res[u])*r,di=abs(i+1-j),fee=r*tax[Wm Vl pu=dCu*(r*Xj),pv=dCv*(r*Xj)Vl Lh=V1 Y8 pu+.1*du,pv+.1*dv),-1.,3.)Vl Hr=.29*Y8 8.,.2*Y8 du,dv))-.74*Y8 1.,.2*du)-.54*Y8 1.
,.2*dv)Vl Li=1.9*z+3.02*reg-1.16*Xp 0.,reg)-1.18*forgone*r-1.37*Y8 1.,fee);Li+=Hr-.4*Y8 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X4[u].Xw());Li-=alive*(p>=0?trust[p]/16.:0.);Li-=valuePrice*(.39*V1 pu,-1.,3.)+.25*V1 pv,-1.,3.)-.24*V1 Y8 pu,pv),-1.,2.)+.71*Lh+.51*V1 Lh,0.,2.));Xl=(1.-blend)*Xl*(r*4.9)+blend*Li-drop*(i+1==j)Xe k=Yk++;Y1 k&&Us[k-1]<Xl){Us[k]=Us[k-1];Qp[k]=Qp[k-1];--k;}Us[k]=Xl;Qp[k]=entry;}}Vi initialExtraPrice(Yv Qi sum=0.0;Wt)sum+=abs(Zb(Ji)*Y2[N]-Zb(V8)*Yu[N])*Xj;Zd V1 0.003*N/(sum+0.1),0.45,4.0);}Vj tableQ Z4[32],slotsQ[25][32];Ze Zj Zm Z4 Z4;Yd fillQ(Zc u,Zu sh Yb cs=Y8 sh,(Zu)Q4[u]);Z7<32;++i Yb h=slotsQ[cs][i];tableQ[u][i]=cs?PREF[u*24+h]:u;}}Yd initQ(Zu sh){Z7<=N;i++)Zm[i][N]=Zm[N][i]=0;Yx=1;k<=24;++k Qi prob=0,g=H5 j=0;Za i=1;i<=k;++i)g+=Ue/i;Z7<k;++i){prob+=g/k;g-=Ue/(i+1);Y1 j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Yo++u){fillQ(u,sh);Wt)Zm[Wm=(sr(J9&Ve+((sr(J9 Vs<<19);}}Vj oldP=2,GAP=6,coalP=3;Wi quick(Yv,X6,Uk&m){Zt r=X9 Xe u=Jg Zt(Zj(r))*N)Ws Zq Zc(r>>Kc(r Hs Vo)*na)Hs];Vd(r&3)==0&&Qr)u=BADA[((r Hs Vo)*Qr)Hs]Xe id=0,x=Hw,e=tableQ[u][(r>>35)&31]Xe v=e Vo;if(Jg r>>47)&7)<oldP&&Ql>=4){id=((r>>56)*Ql)>>8;Qw[id]Zq v<0||V0(x+1)==v){id=Y3.alternative(u,id,(r>>4)&255);Qw[id H9}e=v Wr y=Vx Zq Kg Yq Vb=x<y;Yq Xz=((e Hs)&&((r>>40)&3))?Yq(e Vs:Yq(r>>42&1)Xe Jo=1+Jg(r>>50 Vo)*GAP)>>14)Zq Jg r>>43)&7)<coalP)Jo=Xz?Uf[v]:Uz[u];{if(Xz?(x+Zc(Vb)<Ub-8||x+Zc(Vb)>Vw+8):(y-Zc(Vb)<Hf-8||y-Zc(Vb)>Qy+8))Yc X8!(e Hs)&&oldP>Zc(r>>47&7)&&Ql>=4 Yb ref=id;Jo=1;if(Xz){Y1 y+Jo<N&&Y3.Yn[Z2[y+Jo-1]][ref]==Z2[y+Jo])++Jo Ko{Y1 x>=Jo&&Y3.Yn[Z2[x-Jo]][ref]==Z2[x+1-Jo])++Jo;}}Zc z=Xz?y+Jo:x+1-Jo;Zc a=V6=Vb?Y8 x+1,Xp 0,z)):y;Zc b=Jl=Vb?(Xz?y:x+1):Y8 x,Xp y+1,z))Xe c=Vb?Xp y,Y8 N,z)):x+1;V2=c-1;Zc i=a?Z2[a-1]:N,j=Z2[b-1],k=Z2[c-1],A=Z2[a],D=Z2[b],C=c==N?N:Z2[c];Zj g=Zm[i][D]+Zm[j][C]+Zm[k][A],h=Zm[i][A]+Zm[j][D]+Zm[k][C];m.dGi=Zc(g&X5-Zc(h&X5;m.dEi=Zc(g Kp-Zc(h Kp;H6=(Yu[c]-Yu[b])*(Qc)-(Y2[c]-Y2[b])*(W1);Yr}Vj crossed Z4[6],xc Z4,scan;Vi term,Jp;Ze X3 Lj Z4 Z4;Z6 Zc crossVal(Yv,Zc a,Zc c H4=Z2[a-1],v=Z2[c-1],Wc[c];Zd Lj[u][y]+Lj[v][x]-Lj[u][x]-Lj[v][y];}Yd pairCuts(Yv,Zc u Yb a=Hw+1,n=0,k[6]Zq a<N)Za z=0;z<Q4[u];z Qx b=Yi[PREF[24*u+z]Vo]Xe d=abs(b-a)Zq!b||d<2 X0 v=Z2[b-1],Wc[b]Xe A=Wv(x,b)+Wv(y,a)Xe B=Wv(u,b-1)+Wv(v,a-1)Xe g=crossVal(s,Wy-Zc(term*28000*(Zb(d)/N+.16*Y8 9,Y8 A,B)))Lm n>=6&&g<=k[5]X0 t=Y8 n,5);Y1 t&&k[t-1]<g)k[t]=k[t-1],Hh[t]=Hh[t-1],--t;k[t]=g;Hh[t]=y;n=Y8 6,n+1);}xc[u]=n;}Wi braid(La,Zc Yy,Zc bias H4=Vf(N),x=Hw+1 Zq!xc[u]||x>=N)Yc Zc y=Yi[Hh[Vf(1+Vf(xc[u]))]]Zq x>y)Qf(x,y)Zq!x||x+1>=y)Yc Zc a=0,b=0,c=0,d=0;Zb Zz=-1e99;Xc<scan;j++){Zt w=Qz Xe i=1+Jg(w Ws*Yy)Ws Xe k=(w&15)<(Zu)bias?i:1+Jg(w>>8 Vo)*Yy)Hs)Xe A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zq!A||A<0||B>=C||D>=N X0 f=w&16?crossVal(s,A,C):crossVal(s,B,D);ll Y6=(Yu[D]-Yu[B])*(Y2[C]-Y2[A])-(Y2[D]-Y2[B])*(Yu[C]-Yu[A])Vl q=f-Y6*Jp;if(q>Zz)Zz=q,a=A,b=B,c=C,d=D,H6=Y6;X8!a)Yc Xu=2;V6=a;Jl=b;V2=d-1;m.j=c;Z3 add=Jx Yb x=V7-1],y=Z2[j-1],v=V7],w=Z2[j];Zj l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);m.dGi+=Jg t&Ve+(z&Ve)-Jg l&Ve+(h&Ve);m.Kr+(h Vs);};add(a,c);add(b,d);Yr}Vi coins[4096];Vj multiK,nShift;Wi fan(La,Zb Ul,Zb Z1,Zb slack,Zb&Wf){Zt a=Qz,b=Qz Xe u=Jg Zt(Zj(a))*N)Ws Zq Zc(a>>Kc(a Hs Vo)*na)Hs];Vd!(a&3)&&Qr)u=BADA[((a Hs Vo)*Qr)Hs]Xe i=Hw+1,e=tableQ[u][a>>35&31],v=e Vo;if(Zc(a>>46&7)<oldP&&Ql>=4){Qw[(a>>56)*Ql>>8 H9 e=v Wr j=Vx Zq i==j||i-1==j)Yc Yq Xz=e Hs&&(a>>40&3)?Yq(e Vs:Yq(a>>42&1)Zq Xz?Wv(
v,i-(i>j))>8:Wv(u,j-(i<=j))>8)Yc Zc x=i==N?N:V7],y=!j?N:Z2[j-1];ll q=Yu[j]-Yu[i],p=Y2[j]-Y2[i]Vl P=Xj*Z1*p,Q=Xj*Z1*q;Zc Jo=Zc(a>>43&7)<coalP?(Xz?Uf[v]:Uz[u]):1+Jg(a>>50)*nShift)>>14)Xe mn=i<j?(Xz?j+1:0):j+1,mx=i<j?(Xz?N:i-1):i-1;if(mn>mx)Yc Zc k=Xz?Y8 mx,j+Jo):Xp mn,i-Jo);Zj l=Zm[Wm,h=Zm[u][x]+Zm[y][v];Vk Vg=Z5*Kx;Zb th=1/Ul,Zz=H5 kept=-1;Hk<multiK;t Qx w=k+(Xz?t:-t)Zq w>mx||w<mn)w=Xz?mn+t-1:mx-t+1;if(w<mn||w>mx)Xd Zc o=w?Z2[w-1]:N,d=w<N?Z2[w]:N;Zj ge=l+Zm[y][d]+Zm[o][x],L8=h+Zm[o][d]Xe dg=Zc(ge&X5-Zc(L8&X5,dr=Zc(ge Kp-Zc(L8 Kp Vl Qg=coins[b&4095]*th;Zb z=slack+dg*Vg-dr*2e-6-(Yu[w]-Yu Hx*P+(Y2[w]-Y2 Hx*Q+Qg;if(z>Zz){Zz=z;Wf=Qg;kept=w;m.dGi=dg;m.dEi=dr;Xd}b>>=12;X8 kept<0)Yc k=kept;V6=Y8{i,j,k});V2=Xp{i,j,k})-1;Jl=i+j+k-V6-V2-1;H6=(Yu[k]-Yu Hx*p-(Y2[k]-Y2 Hx*q;Yr}Vj maxBlock,extendC;Jf lift(Yh,Zn&w,Zb Qg,Ui,RNG&r Xg=V2+1;Yq Xx=b-a<c-b;if(Y8 b-a,c-b)>4||c-a<3)Yc Zt keep[8]={};Z3&Qp=Xx?L1:Lz;Z3 add=Xi v H7*p=&Qp[Lf*v]V4 z=0;z<Lf;z++)keep[z]|=p[z];}Xe l=Xx?b:a,h=Xx?c:b;Yx=Xx?a:b;k<(Xx?b:c);k++)add(Xs)Xe p Z4,t Z4,n=0,f=0;Yq spread=extendC&&Vf(16)<extendC;Zc Ja=-1;Za d=0;d<h-l;d Qx k=Xx?l+d:h-d-1,x=Xs;Yq force=keep[x>>6]>>(x&63)&1 Zq!force&&spread&&k==Ja){force=Kf add(x);X8 force Yz n>=maxBlock)Yc t[n++]=x;if(spread&&((Xx?Uf[x]:Uz[x])>1))Ja=k+(Xx?1:-1)Ko p[a+f++]=x;X8!n||!f)Yc if(Xx){copy(Ls+a,Ls+b,p+a+f);copy(t,t+n,p+c-n)Ko{Ta(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);copy(Ls+b,Ls+c,p+a+n)Wr dg=0,de=0,Vv=-w.Um(m),u=V0(a-1),v=u;ll po=Yu[a],dc=0;Za i=a;i<=c;i Qx x=i==c?V0(c):p[i],y=V0(i);Zj j=sr(u,x),k=sr(v,y);dg+=Zc(j&Ve-Zc(k&Ve;de+=Zc(j Vs-Zc(k Vs;u=x;v=y;if(i==c)Xd Zc d=Wv(x,i)Zq d>8)Yc Vv+=d*w.U2[x];dc+=(po-Yu[Yi[x]])*Ly[x];po+=O[x];X8 Hb+dc>B||dg*Kx*Z5-de*2e-6-Z1*dc*Xj+Qg<=Zw*Vv)Yc copy(p+a,p+c,Ls+a);s.W3(a,c-1);Hb+=dc;s.Gi+=dg;s.Ei+=de;s.Hu;w.L9(s,m,Vv);Yr}Vi shock[65536],therm,baseNoise;Vj lenG,keepG;Jf heatBath(La,Zb Ul,Ui,Zb&Wf Yb a=(Qr&&Vf(4)==0)?(Yi[BADA[Vf(Qr)]]+1)%N:Vf(N)Xe Vz=Y8 N-a,Vf(16)<keepG?Uf[Z2[a]]:1+Vf(lenG))Xe b=a+Vz,Wc[b-1],lo0=0,hi0=N-Vz;Za i=a;i<b;i Qx u=V7];lo0=Xp lo0,Hf-i+a);hi0=Y8 hi0,Qy-i+a)V4 v:Wn[u]K8 Vx<a)lo0=Xp lo0,Vx+1);X7[u]K8 Vx>=b)hi0=Y8 hi0,Vx-Vz);X8 lo0>hi0)Yc Zc l=V0(a-1),h=V0(b);Z3 Xl=Jx){Zj z=sr(i,j);Zd Zc(z&Ve*Z5*Kx-Zc(z Vs*2.e-6;}Vl Q5=Z1*Xj*(Qc),beta0=Z1*Xj*(W1)Vl c0=Xl(l,x)+Xl(y,h)-Xl(l,h)-Q5*Yu[a]+beta0*Y2[a];Zu Vr=Qz Vo;Zb T=therm/Ul,ss=H5 Qd=-1;Zb Zz=c0+T*baseNoise*shock[Qz Vo]-Y8 2.e-3,Zw*8);Yx=lo0;k<=hi0+Vz;k++Yz(k>=a&&k<=b)||(k<a?k:k-Vz)<lo0||(k<a?k:k-Vz)>hi0 X0 i=V0(k-1),j=V0(k)Vl z=Xl(i,x)+Xl(y,j)-Xl(i,j)-Q5*Yu[k]+beta0*Y2[k]Vl nx=shock[(Vr+k)Vo]*T;if(z+nx>Zz)Zz=z+nx,Qd=k,ss=nx;X8 Qd<0)Yc V6=Y8 a,Qd);V2=Xp b,Qd)-1;Jl=Qd<a?a:b;Qm;Wf=Xp 0.,ss);Yr}Vj invK,invQ Z4[12],nr Z4;Yd Uo{Ya v Qx n=0;Zb Qe[12];Yf{if(Y7[Wm<-1e6 Ua x=Y7[Wm-Q5*res[u]Xe t=Y8 11,n)Zq n==12&&x<=Qe[11])Zf Y1 t&&x>Qe[t-1])Qe[t]=Qe[t-1],invQ[v][t]=invQ[v][t-1],t--;Qe[t]=x;invQ[v][t]=u;n=Y8 12,n+1);}nr[v]=n;}}Vj layers;Vi Tb,Lk,recovery;Vi weightR,limitR,pruneR,H1;Ze array<ll,3>oldKey[24];Vj W4;Vj tick,timeoutR;Vi caution;Vj dead Z4 Z4;Vj nextK,stepK;Z6 Yt turn(Kq,Zh Uk&m,Zc Xf Yz w.U1){Vp;Zd Wr*p=Jw+V6,x=Jl-V6,y=V2+1-Jl,t Z4 Zq x<y){Qo(t,p,Xa*x)Qu,p+x,Xa*y);Qo(p+y,t,Xa*x)Ko{Qo(t,p+x,Xa*y)Qu+y,p,Xa*x);Qo(p,t,Xa*y)Wr was=w.X2;w.X2+=Xf;Zc Xv=was?H8[V6]:0;ll o=Yu[V6],r=Y2[V6];Yx=V6;k<=V2;k Qx v=Xs;Z3&z=data0[v];Vx=k;Yu[Wx=o+=z.o;Y2[Wx=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Y7[k]=w.U2[v];w.D[k]=b*Xp 0,Xp
l,h));H8[Wx=Xv+=w.D[k];X8 w.X2 Yz!was)fill(H8+1,H8+V6+1,0)Zq!was)fill(H8+V2+2,H8+N+1,Xv);Vd Xf)Yx=V2+2;k<=N;k++)H8[k]+=Xf;}s.W2;}Jf Tc;Jf Ll(Kq,Zh Uk&m,Zb room,Ui,Zc Wo Yz Wo==W4)Tc=Zp Zc L8=w.Um(m);oldKey[Wo]={Hb,s.Gi,s.Ei};Z3 no=[]Wl{Yc}Xe v=w.Vv(s,m,L8,no)Zq v==w.Vu)Yc turn(s,w,m,v);room-=v*Zw;Zc cuts[3]={V6,V6+V2+1-Jl,V2+1}Xe g=-1;Zb low=1e5;Yx:cuts)if(k&&k<N Yb x=Z2[k-1],y=Xs Lc Vl z=(e&X5*Kx*Z5-.002*((e Kp*Kx)-res[x]-L6[y]Zq z<low)g=k,low=z;X8 g>0 H4=Z2[g-1],v=Z2[g]Xe Ky=Y8 Q4[u],stepK)Xe n=Y8 invK,nr[v])Vl Zz=Wo?-Lk:0.,remain=0;Zb bound=Wo?-Lk-limitR*H1:0.;Zb ceiling=Wo?pruneR*H1:0.;Uk more,backup;Zc arg1=N,arg2=N;Zh Yq branch=Wo&&!Tc;Zb Xt=Zz,credit=0.;Zc Jq=Ky+n;Zc trials=Jq?nextK:H5 z0=0,Vz=1;Zc a0=Z2[g-1],b0=Z2[g];Zj L8=Zm[a0][b0]V4 t=0;t<trials;t+=2 Yb z=Ky==n?(z0>>1)+((z0&1)?Ky:0):z0;Zc i=g,j=g;if(z<Ky)j=Yi[PREF[u*24+z]Vo];Y0 i=Yi[invQ[v][z-Ky]]+1;Zc Jo=Vz Zq++z0==Jq)z0=0,++Vz;if(i==j||i==j+1 X0 a=Y8 i,j),b=Xp i,j)Xe xi=i==g?a0:V7-1],yi=i==g?b0:i==N?N:V7],xj=j==g?a0:j?Z2[j-1]:N,yj=j==g?b0:Z2[j];Zj one=Zm[xi][yj],two=L8+(i==g?Zm[xj][yj]:Zm[xi][yi]);ll po=Yu[i],pp=Y2[i],O2=Yu[j]-po,P2=Y2[j]-pp;Zc k0=i>j?Xp a+1,b-Jo):Xp 0,a-Jo),k1=i>j?Y8 b-1,a+Jo):Y8 N,b+Jo)V4 Xz=0;Xz<2;Xz Qx k=Xz?k1:k0;if(k==a||k==b)Zf Uk h;Zc L=h.a=Y8 a,k),D=Xp b,k),C=h.b=a+b+k-L-D;h.c=D-1;if(L==V6&&D-1==V2&&C==cuts[1]Hv!w.U1&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8)X0 xk=k?Z2[k-1]:N,yk=k<N?Xs:N;Zj A=one+Zm[xj][yk]+Zm[xk][yi],Z=two+Zm[xk][yk];h.dGi=Zc(A&X5-Zc(Z&X5;h.dEi=Zc(A Kp-Zc(Z Kp;h.dC=(Yu[k]-po)*P2-(Y2[k]-pp)*O2;Zb rem=room+h.dGi*Kx*Z5-Ki*h.dEi-h.dC*Z1*Xj;Zc d=w.Um(h)Zq rem+Zw*d<=bound X0 p=w.Vv(s,h,d,Xi z){Zd rem<=Zw*z+bound;}Lm p==w.Vu||rem<=Zw*p+bound Ua Kd=room+deltaF(s,h,1,Z1)Vl Qh=Kd-Zw*p;if(Qh<=bound)Zf array<ll,3>Us{Hb+h.dC,s.Gi+h.dGi,s.Ei+h.dEi}Xe ix=Wo;Y1 ix<=W4&&oldKey[ix]!=Us)ix++Zq ix<=W4 Hv Qh>0 Yz!Xm(s,h))Zf turn(s,w,h,p);Yr}{Z3 weak=Xi x,Zc y Yz x==N||y==N)Zd 0.;Zb q=res[x]+L6[y]Lc;Zd q-(e&X5*Kx*Z5+.002*((e Kp*Kx);}Vl opt=Xp{weak(xi,yj),weak(xj,yk),weak(xk,yi)});Qh+=Y8 ceiling,weightR*opt)Zq Qh<=Hy X0 x=Z2[L],y=Z2[D-1]Zq tick-dead[x][y]<timeoutR)Qh-=caution*H1;if(Qh<=Hy||!Xm(s,h)Hv Qh>Zz Yz branch)backup=more,Xt=Zz,credit=remain;Zz=Qh;more=h;remain=Kd;arg1=x;arg2=y;}Vd h.a!=more.a||h.b!=more.b||h.c!=more.c){backup=h;Xt=Qh;credit=Kd;}bound=Xp bound,Hy-ceiling);}}X8 more.b Yz Ll(s,w,more,remain,Lt,Wo-1))Yr dead[arg1][arg2]=tick;if(backup.b&&!Tc){Tc=Kf if(Ll(s,w,backup,credit,Lt,Wo-1))Yr}}}Uk inv;inv.a=V6;inv.c=V2;inv.b=cuts[1];inv.dC=-H6;inv.dGi=-m.dGi;inv.dEi=-m.dEi;turn(s,w,inv,-v);Yc}Ys Survival{Zc Hz=0,n Z4,Xy Z4;Yt L9(Yv){++Hz Qb H4=Xs,v=V0(k+1)Zq n[u]&&Xy[u]==v)n[u]++;Y0 n[u]=1,Xy[u]=v;}}Zb strength Y5 Jj n[a]&&Xy[a]==b?Y8 1.,Zb(n[a])/Xp Hz,1)):0.;}}U4;Ys Trellis{using U64=Zt;Ze Wa M=3841,H=8192,K=12288,J=4096;Ys Arc{J3 v,Ja;};Ys Front{Zc tail,Yn;Zb score;};Ys Set{U64 Us;Zc head;ll U5;U64 sig;};Ys Map{Set Wp[M+1]Xe Yk=H5 Qp[H]={};X3 Wq[4][J],Yn[4][M+1];Yt U9){Yk=0;memset(Qp,0,sizeof(Qp));memset(Wq,0,sizeof Wq)Wr slot(U64 x){Zu g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Y1 Qp[g]&&Wp[Qp[g]].Us!=x)g=(g+1)&(H-1);Zd g Wr add(U64 x,U64 sig=0 Yb&i=Qp[slot(x)]Zq!i){i=++Yk;Wp[i]={x,-1,0,sig}V4 b=0;b<4;b++H7&w=Wq[b][(sig>>(b*12))&(J-1)];Yn[b][i]=w;w=i;}}Zd i;}}tables[2];Front line[2][K];Arc choice Z4[K];X3 p[M]Z4;U64 Us[512],Q1[M],tag Z4,Kz[M]Xe n=H5 size=3840;Zb Xv=0.283,Yn=Xv;Trellis(){RNG r(93979)V4 z=0;z<512;z++){Us[z]=(Qz&~511ull)|z;if(z<505)tag[z]=Qz&~(
U64(J-1)<<((z&3)*12));}}Yt save(Yv,Zb Vc Yz Vc<Yn||n>=size||n>=M-1)Zd;copy_n(Jw,N,p[n++]);Yn+=(.985-Xv)/size;}Yt solve(Zk,Zb stop,Zc U6=0,Zb Z1=1.){copy_n(Jw,N,p[n])Xe r=n+1-U6;U7(Q1,r,0);U7(Kz,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->U9);x->Wp[x->add(0)].head=0;u[0]={N,-1,0}Vl Wg=Z5*Kx;Zb Zz=Wd;Zc end=-1,idx=-1;Zb Wf=0;Z3 w=[&]Y5){Zj h=Zm[a][b];Zd(h&X5*Wg-(h Kp*Ki;}Xe by[M]Qb Yz!(k&3)&&Zv>stop)Xd y->U9);Xc<r;j Qx v=p[j+U6][k];Q1[j]^=Us[v];Kz[j]^=tag[v];by[j]=y->add(Q1[j],Kz[j])Wr q=H5 ref=Xs,Q6=k?Z2[k-1]:N;Wf+=w(Q6,ref)-Yu[k]*Ly[ref]*Xj*Z1;Za h=1;h<=x->Yk;h++){Set&Q9=x->Wp[h]Zq Q9.head<0)Zf V9<4;b++)Za t=y->Wq[b][(Q9.sig>>(12*b))&(J-1)];t;t=y->Yn[b][t]){U64 Xf=Q9.Us^y->Wp[t].Us;Zc z=Xf&511 Zq(z&3)!=b||z>=N||Xf!=Us[z]||lo[z]>k||hi[z]<k Ua Kd=-1e30;Zc arg=0;Za i=Q9.head;i>=0;i=u[i].Yn Qi f=u[i].score+w(u[i].tail,z)Zq f>Kd)Kd=f,arg=i;}Kd-=Q9.U5*Ly[z]*Xj*Z1;Set&to=y->Wp[t];to.U5=Q9.U5+O[z]Zq q>=K)Zf choice[k][q]={(J3)z,(J3)arg};v[q]={z,to.head,Kd};to.head=q;if(t==by[r-1]Yb Xy=k+1<N?Z2[Wx:N;Zb f=Kd-Wf+w(z,Xy)-w(ref,Xy)Zq f>Zz)Zz=f,end=k,idx=q;}++q;}X8!q)Xd Qf(J9;Qf(x,y);X8 end<0)Zd;Z3 ans=Z2;Yx=end;k>=0;k--H7 a=choice[k][idx];idx=a.Ja;ans[k]=a.v;X8 X1(ans)&&scoreF(ans)>s.F()+Wd Yz fullCost(ans)<=B)s.U9 ans),Yj Vd Z1<2.5&&Zv<stop)solve(s,stop,U6,Z1==1.?1.5:2.5);}}};Ze Trellis net;Ys Flow{Zt known Z4[8]={};X3 Ja Z4={},Lh Z4={}Xe periods=0;Zb turn=1.,nov=1.,response=1.,switched=-1.;Yt observe(Yv,Zb Xn Yb dif=0,add=0,dist=0 Qb H4=Xs,v=k==Ht?N:Z2[Wx;Zt&Qp=known[u][v/64],h=W8(v&63);dif+=v!=Ja[u];add+=!(Qp&h);Qp|=h;dist+=Y8 12,abs(Lh[u]-k));Lh[u]=k;Ja[u]=v;X8++periods==1)Zd;Zb z=dif+.03*N;turn+=.2*(Zb(dif)/N-turn);nov+=.2*(add/z-nov)Vl movement=V1 dist/(9.*z)-(1.23-.46*Xn),-.55,.55);response=exp(0.5625*movement)Vl detect=nov;if(switched<0&&Xn<Tb&&Xn>=.18&&detect<0.07){switched=Xn;Tb=Xn;}}}Ks;Ys Pivot{Zc mode=1,extent=12,outer=5;Zc every=2048,bias=5;Zb heat=.35,Xv=.28;Ys Option{ll Y6;Zb Us;Zc cut,Qh,risk,Xf;};Ys List{Option a[16]Xe n,edge;Yt put(Option q Yb j=n++;Y1 j&&a[j-1].Us<q.Us)a[j]=a[j-1],--j;a[j]=q;}};Ys Pick{Uk m;Zc mid=0,Xf=0;Zb Xl=0,Us=0;};Vi jitter(Zb amp,Zu seed,Zc u,Wz amp*shock[((seed^Zu(u*509+v))*0x9e3779b9u)Hs];}Yq choose(Yv,Zh Zn&w,Zc h,Ui,Zb Qg,Zb scatter,Zu seed,Pick&ans){List Vb[41],Xx[41]Xe sizes[2]={};Vk Wg=Z5*Kx;Zh Yq clean=Qsum+s.G>=1.;V5 f=Z2[h-1],t=Z2[h];Zu H0=Zm[f][t]V4 Xz=0;Xz<2;Xz Qx n=Xz?N-h:h;Z3 groups=Xz?Xx:Vb;Za Jb=0;Jb<=Y8 n-1,extent);Jb Qx i=Xz?h+Jb:h-Jb;Zc u=Xz?V7]:V7-1]Zq Wv(u,h-1+Xz)>8||(!Jb&&mode==2))Zf Z3&q=groups[sizes[Xz]];q.n=0;q.edge=u Zq!Jb)q.put({0,0,h,0,0,0});Y0 Za Vz=1;Vz<=Y8 n-Jb,outer);Vz Qx c=Xz?i+Vz:i-Vz;Uk m;V6=Xz?h:c;Jl=i;V2=(Xz?c:h)-1 Zq!Xm(Up)Xd Zc Xf=w.Vv(s,m,w.Um(m),[]Wl{Yc}Lm Xf==w.Vu X0 p=c?Z2[c-1]:N,d=c<N?Z2[c]:N;Zu L8=Zm[p][d]+Zm[V7-1]][V7]];Zu Li=Xz?Zm[p][t]+Zm[V7-1]][d]:Zm[p][V7]]+Zm[f][d]Xe g=Zc(Li&X5-Zc(L8&X5,r=Zc(Li Kp-Zc(L8 Kp;ll money=(Yu[V2+1]-Yu Hx*(Y2[i]-Y2[V6])-(Y2[V2+1]-Y2 Hx*(Yu[i]-Yu[V6]);q.put({money,g*Wg-r*Ki-money*Z1*Xj-Xf*Zw,c,g,r,Xf});X8 q.n)++sizes[Xz];}}Xb<sizes[0];a++)V9<sizes[1];b++H7&x=Vb[a];Z3&y=Xx[b]Xe u=x.edge,v=y.edge Zq(u==f&&v==t)||(mode==3&&u!=f&&v!=t))Zf Zu e=Zm[Wm Xe g=Zc(e&X5-Zc(H0&X5,r=Zc(e Kp-Zc(H0 Kp Vl center=g*Wg-r*Ki+Qg;Zb noise=jitter(scatter,seed,J9 Vl Q0-1.e-12;Z7<x.n;i++H7&l=x.a[i]Zq clean&&l.Us+y.a[0].Us<cutoff)Xd Xc<y.n;j++H7&z=y.a[j]Zq clean&&l.Us+z.Us<cutoff)Xd Uk m;V6=l.cut;V2=z.cut-1;Jl=Hw+1;m.j=Vx;m.dGi=g+l.Qh+z.Qh;m.dEi
=r+l.risk+z.risk;H6=l.Y6+z.Y6;Zc Xf=l.Xf+z.Xf;Zb d=Wb,1,Z1)-Zw*Xf;if(d+Qg<=0 Ua X2=d+Qg+noise;if(X2>ans.Us)ans={m,h,Xf,d,X2},Q0-1.e-12;}}}Zd ans.mid!=0;}Yd apply(Kq,Zh Pick&ans H7&m=ans.m;Zc h=ans.mid;Z3 b=Ls Zq Jl<h)rotate(b+V6,b+Jl,b+h)Zq m.j>h)rotate(b+h,b+m.j,b+V2+1);s.W3(V6,V2);s.W2;w.L9(s,m,ans.Xf);}Yq drive(Kq,RNG&r,Zb Ul,Ui Yb h=1+Vf(Ht)Zq Qr&&Vf(8)<bias)h=Y8 Ht,Yi[BADA[Vf(Qr)]]+1);Pick a;Zu seed=Qz Zq!choose(s,w,h,Lt,coins[seed&4095]/Ul,heat/Ul,seed,a))Yc apply(s,w,a)Zq!w.X2)Yj Yr}};Yd refreshValues(Yv){Xb<N;++a){BESTV[a]=-1e9;Za c:X4[a])BESTV[a]=Xp BESTV[a],sv(a,c)*Z5 Uq(a,c)-L7*L6[c]);}}Yd mirror(Kq,Zu Zr){mirrored=!mirrored;Qf(O,Ly);Qf(Wn,succ);Qf(Lz,L1);Ta(topo.Ym,topo.Qk);Vm Yb l=lo[i];lo[i]=Ht-hi[i];hi[i]=Ht-l;data0[i]={Zc(O Hx,H3};Qf(res[i],L6 Hx;xc[i]=0;Xc<i;j++){Qf(SR[i*N+j],SR[j*N+i]);Qf(Lj[W0,Lj[j]Hx;Qf(tax[W0,tax[j]Hx;Qf(Y7[W0,Y7[j]Hx;Qf(dead[W0,dead[j]Hx;}}Hk<Ql;t Qx a Z4;U7(a,N,-1);Yg Yb Qw[t]Zq v>=0)a[v]=u;}Yf Y3.Yn[u][t]=a[u];}Y3.indexRows();Z3 flip=[&](Zo&x){Ta(x.p.Ym,x.p.Qk);x.W3(0,Ht);};Qf(Uf,Uz)Zq U4.Hz){Survival tmp{};tmp.Hz=U4.Hz;U7(tmp.Xy,N,-1)Lu a Qx b=U4.Xy[a]Zq b>=0)tmp.Xy[b]=a,tmp.n[b]=U4.n[a];}U4=tmp;X8 Ks.periods Yb L8 Z4;U7(L8,N,N)Lu a++){L8[Ks.Ja[a]]=a;Ks.Lh[a]=Ht-Ks.Lh[a];}copy_n(L8,N,Ks.Ja)Lu a++){Ks.known[a][N/64]&=~(W8(N%64))V4 b=0;b<a;b++H7&x=Ks.known[a][b/64];Z3&y=Ks.known[b][a/64]Zq((x>>(b%64))^(y>>(a%64)))&1)x^=W8(b%64),y^=W8(a%64);}}}flip(s);flip(Wk);w.U9 s)Qb)H8[Wx=H8[k]+w.D[k];Z7<Hc;i++)Ta(net.p[i],net.p[i]+N)Xe lower Z4,upper Z4;Yg Yb a=Hf,b=Qy V4 v:Wn[u])a=Xp a,Vx+1);X7[u])b=Y8 b,Vx-1);lower[u]=a;upper[u]=b;}Vk local=.47,dis=.65,Y6=.72;Yf V3(Y7[Wm>-100. Yb i=Hw,j=Vx;Z3 penalty=Xi a,Zc k,Zc d Yb Qd=k-(d<k)Vl charge=Zb((Yu[k]-Yu[d])*Ly[a]-(Y2[k]-Y2[d])*O[a])*Xj;Zc Jo=Xp 0,Xp lower[a]-Qd,Qd-upper[a]));Zd Y6*V1 charge,-.4*H1,2.*H1)+dis*H1*Y8 1.,.24*Jo);}Vl fee=Y8 penalty(u,j,i),penalty(v,i+1,j));Y7[Wm=sv(J9*Z5-Jh(J9-.075*tax[Wm-local*(fee+H1*.55*abs(i-j)/N);}Jm;Jz;}Jf cycleSlots(Kq,RNG&r,Zb Ul,Ui Yb Vz=1+Vf(2),path[12],Zz[12],Yk=H5 a=path[0]=Vf(N-Vz+1)Vl Qh=0,Qg=coins[Qz&4095]/Ul,Ky=-Qg;Z3 edge=Jx){Zd sv(i,j)*Z5-Jh(i,j);}V4 d=0;d<9;d Qx i=path[d],u=V0(i-1),v=V0(i+Vz)Vl H0=edge(u,V7])+edge(V7+Vz-1],v)Vl Yn=-1e30,raw=H5 at=-1;Za z=-1;z<20;z Qx j;if(z<0 Yz!d)Zf j=a;}Vd z<10 Yz u<0||z>=Q4[u])Zf j=Yi[PREF[24*u+z]Vo]Ko{if(v<0||z-10>=nr[v])Zf j=Yi[invQ[v][z-10]]-Vz+1;X8 j<0||j+Vz>N Hv z>=0 Yb t=0;Y1 t<=d&&abs(path[t]-j)>Vz)t++Zq t<=d)Zf}Zc Xf=0;Ye<Vz;k Qx x=Z2[j+k],q=w.Y4(x,i+k)Zq q>8){Xf=1000000;Xd}Xf+=q*w.Y7[j+k]-w.D[j+k];X8 Xf>500000 Ua f=edge(u,Z2[j])+edge(Z2[j+Vz-1],v)-H0-Zw*Xf;f-=Z1*Xj*((Yu[i]-Yu[j])*(Y2[j+Vz]-Y2[j])-(Y2[i]-Y2[j])*(Yu[j+Vz]-Yu[j])Lm z<0 Yz Qh+f>Ky)Ky=Qh+f,Yk=d+1,copy_n(path,Yk,Zz)Ko{Zb Us=f+coins[Qz&4095]*1.4/Ul;if(Us>Yn)Yn=Us,raw=f,at=j;}X8 at<0||Qh+raw<-1.8*H1)Xd Qh+=raw;path[d+1]=at;X8!Yk)Yc Zo q=s;Zc Xf=0;Hk<Yk;t++)Ye<Vz;k Qx i=Zz[t]+k,j=Zz[(t+1)%Yk]+k;Zc x=q.p[i]=Z2[j];Xf+=w.Y4(x,i)*w.Y7[j]-w.D[j];}q.U9 q.p)Zq q.Y6>B||q.F()-s.F()-(Z1-1)*Xj*(q.Y6-Hb)-Zw*Xf+Qg<=0)Yc Hk<Yk;t++)Ye<Vz;k Qx i=Zz[t]+k,x=q.p[i]V4 v:Wn[x]K8 q.Qd[v]>=i)Yc X7[x]K8 q.Qd[v]<=i)Yc}s=move(q);w.U9 s);Vm)H8[i+1]=H8[i]+w.D[i];w.X2=H8[N]Zq!w.X2)Yj Yr}Ys Drift{J3 lag[32]Z4;Zc at=0;Zb ema=-1;Zb observe(Yv,Zc n,Zb goal,Zc Kh,Zb target,Zb Q5 Yb different=0,index=at++%n;Vm H4=V7],v=V0(i+1);different+=lag[index][u]!=v;lag[index][u]=v;X8 at<=n)Zd 1.;Zb ratio=(different+.05*N)/(Kh+.05*N)Vl ref=(N*(1.-exp(-target*8192
*n*.46/N))+.05*N)/(goal+.05*N)Vl rel=V1 ratio/ref,.35,2.5)Zq ema<0)ema=rel;ema+=.17*(rel-ema);Zd pow(ema,Q5);}}drift;Yd anneal(Zk,X6,Lo,Zb heat=Ue,Zb mu0=0.0 Yz heat>.5&&N>=50)Kw(Qn+s.G));Vk curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;V5 mode=1,Yy=4,bias=6;Vk factor=2.09,initprice=0.71,pEnd=0.747;scan=2;term=.6;Zb qq=1./L4;Jp=29000/(qq*100+.002);Ux){xc[i]=0;Xc<N;++j)Lj[W0=Zc(Jp*(qq*sv(i,j)-Jh(i,j)));}Jp*=Xj;Vk live=0.874,kept=1.4,rho=.27,Ku=.05;Zb ema=-1;Zc hist Z4;Vm)hist[V7]]=V0(i+1);V5 chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Zb&d:shock Qi u=(Zs(1048576)+.5)/1048576.;d=-log(-log(u));}weightR=.9;limitR=.5;pruneR=.7;H1=Uj;layers=7;recovery=2.18;nextK=30;stepK=5;Tb=.34;Vk grantW=0.76,gateW=1,radiusW=1.5;V5 freq=8;caution=.6;timeoutR=17;Vk lose=2.52;invK=stepK;if(invK&&N>=50)Uo Vl Xn=0;Vk ramp=lose*1.875,pivot=.018;V5 liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Z7<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP=5;conf=1.5;Q6=.06;rent=.05;Zh Yq adapt=N>=20,Xo=heat>0.5;if(Xo){Ql=Y3.slot=0;U7(Uf,N,1);U7(Uz,N,1);}Zb Vg=0.001+38.0*Y8 0.01,Z5)Vl T0=adapt?Vg*(Xo?0.38:0.135):heat*estimateT0(s,Va,1)Vl Tend=adapt?Vg*0.055:T0*1e-4;Zb Ul=Ue/T0,adj=0.0;long Xy=0;Zb Xv=Zv,invDur=Ue/Xp 1e-9,Z0-Xv);Yj long Ut=0,Vh=0;Zn Hr;Zo peak;Zb K0=-Z9;Zc arcs=0 Zi Zh Z3&Qp:succ)arcs+=Zc(Qp Yl);Zh Zu Zr=N<50?0u:(4*arcs<N?6:13);V5 fq=15-mode;if(Zr)initQ(Zr);Yq H2=Hd&&Hb<=B;if(H2){U7(Hr.U2,N,4);Hr.U9 s);Hr.U1=Kf Yf if(Hf||Qy!=Ht)Hr.U1=Zp}Zb control=Ue;Zc Wh=0;Vk extra=(Hd)?initialExtraPrice(s):0.0;Zb Zw=0.0,Z1=Ue;Z3 closeWindows=[&](){H2=Zp if(!Ww)Zd;Z3 p=Q2(Z2)Zq X1(p)&&Ur<=B)s.U9 p);Y0 s=Wk;Ww=0;Yj}Vl Jr=.625;Zb reflect=.45;Zb wave=.34,wake=H5 pairA Z4,pairB Z4,paid Z4,np=0;Z3 clearWave=[&](Yz!Q8)Zd;Z7<np;i Qx a=pairA[i],b=pairB[i];SR[a*N+b]-=Zu(paid Hx<<17;Zm[a][b]-=Zu(paid Hx<<19;}Q8=Zp np=0;Lx.Hu Zq!Ww)Yj};constexpr Zb sens=.92,goalTune=1.1,startLag=.28;Wa tau=15;Ze Pivot dual;RNG pivotRng(Va.s^0xabb195c18ULL)Zi;;Vh++Yz(Vh&255)==0 Qi t=Zv;tick=1+timeoutR+Zc(Vh>>10)Lw*invDur;Xn=Vc;if(Q8&&(Vc>=wake||Vc>=reflect||Vc>=Jr||Vc>=.965))clearWave(Lm H2&&!Q8&&Vc>=wave&&Vc<.925&&Vc+.01<reflect&&Vc+.009<Jr){wave=Vc+.036;wake=Vc+.007;Zc amount=V1 Zc(1.8e6/Ul),60,520);Yx=1;k<N;k Qx a=Z2[k-1],b=Xs Zq trust[a]<8||pivotRng.range(10)Ua loss=res[a]+L6[b]-sv(Wy*Z5+Jh(Wy Zq loss<-.55*H1)Zf pairA[np]=a;pairB[np]=b;paid[np++]=amount;SR[a*N+b]+=Zu(amount)<<17;Zm[a][b]+=Zu(amount)<<19;}Q8=Kf Lx.Hu;X8 H2&&Vc>=reflect&&Vc<.956&&!(Vh&16383)){reflect+=.25;mirror(s,Hr,Zr);K0=-1e20;Z3 invert=[](Z3 Qp Yb Ja Z4;U7(Ja,N,-1);Vm)if(Qp[i]>=0)Ja[Qp[i]]=i;copy_n(Ja,N,Qp);};invert(hist);Ye<Y8 tau,drift.at);k++)invert(drift.lag[k]);X8 H2&&Vc>.24)Z7<7;i++)Ut+=cycleSlots(s,Hr,Va,Ul,Lt)Zq H2&&dual.mode&&Vc>=dual.Xv&&Vc<.982&&!(Vh&(dual.every-1))&&dual.drive(s,Hr,pivotRng,Ul,Lt))++Ut;if(Hd&&Vc>=.08+U4.Hz*.15)U4.L9(s)Zq Hd&&!(Vh&16383))Ks.observe(s,Vc)Zq Hd Yz!Hc&&Vc>=net.Yn){Kw(Z5);Jm;}net.save(s,Vc);X8 Hd&&Vc>=Jr&&Vc<.975&&!Uw){Jr+=.085;Zo b=Wk;Zb f=U0;net.solve(b,Z0,Xp 0,Hc-960)Lm U0>f+Wd&&U0-s.F()+Zw*Ww>(Z1-1)*(Wk.Y6-Hb)*Xj){s=Wk;if(H2){Ww=0;Hr.U9 s);}}X8 N>=20&&(Vh&16383)==0 Yz!Vh||(Vh&Ve==0)Jz;X8 Zr Yz(Vh&8191)==0)updateCoalitions(s,Va)Zq Xo&&(Vh&4095)==0 Qi f=s.F(Lm f>K0){peak=s;K0=f;X8(Vh&Ve==0){Y3.save(peak);K0=-Z9;}X8(Vh&511)==0 H4=Jg Vh>>8)%N);rerank(s,u);rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,Zr);fillQ((u+1)
%N,Zr);X8 Xo)Z1=Ue+initprice*extra*Xp 0.0,Ue-Vc/pEnd);Vd mu0>0.0)Z1=Ue+mu0*Xp 0.0,Ue-1.2*Vc);X8 H2 Qi u=Vc/stopsoft;if(u>=Ue)closeWindows();Y0{if(Vh&&!Ww)++Wh;if(Vh&&(Vh&8191)==0){control=V1 control*exp(.10*(CH*.18-Wh/32.0)),.04,4.0);Wh=0 Zq!Hr.U1&&(Vh Vo)==0)Hr.adjust(s);}Zw=Vg*.075*.25*control*pow(2.0/.075,u*u);}X8 adapt&&Vh&&(Vh&8191)==0 Qi rate=(Ut-Xy)/8192.0;Zb decay=Zr&&Xo?fade:0.01;Zb target=factor*(Zr?1.2:Ue)*(Xo?0.019:0.003)*pow(decay,Vc*(1+curve*(1-Vc))*cooldown)Xe changes=0;Vm Yb&h=hist[V7]],v=V0(i+1);changes+=h!=v;h=v;}Zb goal=N*(1-exp(-kept*target*8192/N))Vl ratio=changes/(goal+.02)Zq Hd){ratio*=Ks.response;if(Vc>=startLag)ratio*=goalTune*drift.observe(s,tau,goal,changes,target,sens);X8 ema<0)ema=ratio;ema+=(ratio-ema)*rho;Zb step=V1-Ku*log(.025+live*ema+(1-live)*rate/(target+1e-6)),-.06,.06);adj=V1 adj+step,-1.8,Ue);Xy=Ut;}Ul=Ue/(T0*pow(Tend/T0,Vc)*exp(adj));}Lk=recovery/Ul;Uk m;Zb Wf=-1;if(Zr&&Vh%GRate==0 Yz!heatBath(Jy,Ul,Z1,H2?Zw:0,Wf))Zf}Vd Zr&&(Va.s>>60)<(Zu)mode Yz!((Va.s&7)?braid(Jy,Yy,bias):four(Jy,Yy,bias)))Zf}Vd Zr&&Jg Va.s>>60))<mode+fq Yz Wl(Va.s>>48&15)<chance Yz!fan(Jy,Ul,Lt*Y8 10,Ww),Wf))Zf}Vd!quick(Jy))Zf}Vd!propose(Jy,Zr)Ua d=Wb,1,Z1)Zq H2 Yb L8=Hr.Um(m)Vl Qg=Hq;Z3 rescue=[&](Zb bump Yz Xu||Xn<pivot)Zd;Zb grant=Qg*(lose+Xn*Xn*ramp)Zq Xn>=Tb+.01&&d+grant<=bump&&Jg Va.s>>34)&15)<freq Yz d+grant+radiusW*H1<=bump)Zd;Z3 loss=[&]Y5 Yz a<0||b>=N)Zd 0.;Zc Wc[b]Lc;Zd res[x]+L6[y]-(e&X5*Kx*Z5+(e Kp*Ki;}Vl opt=Xp{loss(V6-1,Jl),loss(V2,V6),loss(Jl-1,V2+1)});grant=gateW*grant+grantW*opt;X8 d+grant>bump&&Xm(Up){W4=Xn>=Tb?layers:0;if(Ll(s,Hr,m,d+Qg,Lt,W4)){++Ut Zq!Ww)Yj}}}Zq d+Qg+Zw*L8<=0){rescue(0);Zf}Z3 U3=Xi x){Zd d+Qg<=Zw*x;}Xe Xf=Hr.Vv(s,m,L8,U3)Zq Xf==Zn::Vu||U3(Xf)Yz!Xu&&Xn>=pivot Yb z0=Z2[V6],z1=Z2[Jl]Xe pay=Hr.U1?0:Hr.Y7[V6]*Hr.Y4(z0,V6+V2+1-Jl)+Hr.Y7[Jl]*Hr.Y4(z1,V6);rescue(Zw*(pay-L8));}Zf X8!(Xu==2?fourPrec(Up:Xu?Kv(Up:Xm(Up)Yz!Xu&&Zc(Va.s>>50&15)<liftR&&lift(s,m,Hr,Qg,Lt,Va)){Ut++Zq!Ww)Yj}Zf X8!Xu)turn(s,Hr,m,Xf);Y0{Vp;Hr.L9(s,m,Xf);}}Y0{if(d<0&&d+(Hq)<=0 Hv!Q7(Up)Zf Vp;}Ut++Zq!Ww&&(d>0||H2||Z1!=Ue)&&Hb<=B)Yj}clearWave();closeWindows();Yj Qr=0;}Ze uint16_t J4 Z4 Z4;Vj Vn=0;Yd buildNetEdges(Yz!Hc){Vn=0;Zd;}Ux)memset(J4[i],0,sizeof(uint16_t)*N)V4 r=0;r<Hc;++r){Zh X3*Qp=net.p[r];Ye+1<Hg)J4[Qp[k]][Qp[Wx]++;}Vn=Hc;}Ln J5 Y5 Yz a<0||b<0||a>=N||b>=N||!Vn)Zd 0.0;Zd Y8 Ue,Zb(J4[a][b])/Vn);}Ys Band{using U64=Zt;Ys Ke{U64 a,b;Ke operator&(Ke x Jj{a&x.a,b&x.b};}Ke operator|(Ke x Jj{a|x.a,b|x.b};}Yt mark(Zc k){(k<64?a:b)|=W8(k&63);}Yt del(Zc k){(k<64?a:b)&=~(W8(k&63))Wr Wq(Jj a?Xk(a):64+Xk(b)Wr pop(Yz a Yb i=Xk(a);a&=a-1;Zd i Wr i=Xk(b)+64;b&=b-1;Zd i;}Yq has(Zc k Jj((k<64?a:b)>>(k&63))&1 Wr Yk(Jj __builtin_popcountll(a)+__builtin_popcountll(b);}operator Yq(Jj a||b;}};Ze Ke Yw(Zc i){Zd{i<64?(W8 i)-1:K7,i<=64?0ULL:(W8(i-64))-1};}Ze Wa M=128,H=1<<16,W=1024,K=24;Ys Job{Zc at,to,early,late,Q9,Xy,Vz,Z0;ll o,p;Ke Wn,pref;};Ys Line{Ke rem,due;Zc tm,Xy;Zu hash;Zb Xl;};Ys Ed{Zb raw,f;Zu code;Zc src;J3 J6;};Ys Back{J3 father,J6;}Xe Yy=244,degree=15,Jq=112,cap=6;Zb W5=1.;Zb fee=0.188,noise=.044,alpha0=.24,disp=.12;Zc cutbin[W*(K+8)]Vl margin=.11,bins=126;Zb noise0[4096]Vl wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Z4={}Xe tries=5,land=2;Zb breadth=1.04,capRange=.6,wide=1.4;Hj>select(Yv,X6 Yb n=Y8{N,126,Jq/2+Zs(Jq)}Lm Qa>=chance Yb Xv=Zs(N-n+1)Zq Zs(5)==0)Xv=Zs(2)?0:N-n;U7(brk,N,1);Zd{Xv,Xv+n}Wr Yk=Y8 land,(n+10)/11)Vl K1=Uj,cash Z4,
Kd Z4;Zc Kj Z4,center[2]Xe Vb=N,Xx=0;Za i=1;i<N;i Qx a=V7-1],b=V7]Vl ev=sv(Wy*Z5-Jh(Wy;cash[i]=(ev-grip*(res[a]+L6[b]))/K1+mix*(Vn?J5(Wy:U4.strength(Wy);Kj[i-1]=i;}cash[0]=.5;Zb g=1.e6;Zc Wq=Zs(N),Xt=Zs(N)V4 r=0;r<tries;r Qx i=1+Zs(Ht),a=V7-1]Xe num=Y8 Q4[a],14)Zq!num X0 u=X4[a][Zs(num)]Xe j=Hw Zq!j||abs(j-i)<n/6||abs(j-i)>capRange*N Ua b=cash[i]+cash[j]+(res[a]+L6[u]-sv(a,u)*Z5+Jh(a,u))/K1;if(b<g)Wq=i,Xt=j,g=b;}center[0]=Wq;center[1]=Xt;Zb fuzz=wobble*(.5+Qa)Vl w=wide*Y8 N,Xp n,Zc(n*(1+Qa))))V4 i=1;i<N;++i Yb d=N;Xc<Yk;j++)d=Y8 d,abs(i-center[j]))Vl z=(d*Yk-.42*n)/w;Zb near=z;Kd[i]=near+breadth*cash[i]-fuzz*shock[X9 Vo];brk[i-1]=0;}J2(Kj,Kj+n-1,Kj+Ht,[&]Jv Kd[a]<Kd[b];});Ye<n-1;k Qx i=Kj[k];Vb=Y8 i,Vb);Xx=Xp i,Xx);brk[i-1]=1;}Vb=Xp 0,Vb-1);Xx=Y8 N,Xx+1)Zq Vb<n/6)Vb=0;if(N-Xx<n/6)Xx=N;Zd{Vb,Xx}Wr K2=0,tab[H]={},loc[H],own Z4,Jc[M],Ug;Zu Us[M]Vl Xl[M][M],share[M],Q6[M],Wg,K1;ll po[M],pp[M]Xe pi[M];Job J6[M];Ed pool[W*(K+8)];Line Xw[W],after[W];Back route[M][W];Band(){RNG gen(212733)Zi Z3&x:Us)x=gen.Yn();}Zb w Y5)Zh{Zj e=Zm[a][b];Zd(e&X5*Wg-(e Kp*Ki;}Yt prepare(Yv,X6,Zc l,Zc r,Yq rev){K1=Uj;Wg=Z5*Kx;Zc m=0;U7(own,N,-1)V4 i=l;i<r;Yb j=i+1;Y1 j<r&&!brk[j-1])++j;Job&z=J6[m++];z.at=i;z.to=j;i=j;}Ug=m;if(rev)Ta(J6,J6+m);po[0]=pp[0]=pi[0]=0;Z7<m;i++H7&z=J6[i]Xe a=z.at,b=z.to;Zc low=0,K0=N;Wj H4=Xs;own[u]=i;low=Xp low,Hf-k+a);K0=Y8 K0,Qy-k+a);}z.Vz=b-a;z.early=rev?r-K0-z.Vz:low-l;z.late=rev?r-low-z.Vz:K0-l;z.o=W1;z.p=Qc Zq rev)Qf(z.o,z.p);z.Q9=Z2[rev?b-1:a];z.Xy=Z2[rev?a:b-1];po[i+1]=po[i]+z.o;pp[i+1]=pp[i]+z.p;pi[i+1]=pi[i]+z.Vz;Jc[i]=i;}sort(Jc,Jc+m,Jx){Zd J6[i].late<J6[j].late;});Z7<m;i++)J6[Jc[i]].Z0=i;Zc Um=l?Z2[l-1]:N,Yn=r<N?Z2[r]:N;J6[m].Xy=rev?Yn:Um;J6[m].Q9=rev?Um:Yn;Z3 arc=[&]Jv rev?w(b,a):w(Wy;};Xb<=m;a Qx u=J6[a].Xy,b=a==m?0:a+1,v=J6[b].Q9;Zb z=arc(J9;Q6[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(rev?L6[u]-res[v]:res[u]-L6[v]))+alpha0*(rev?L6[u]:res[u]));}Z7<=m;i++){Job&d=J6[i];d.pref={};d.Wn={}Zq i<m)Yx=d.at;k<d.to;k Qx v=Xs;Za a:(rev?succ[v]:Wn[v])K8 own[a]>=0&&own[a]!=i)d.Wn.mark(own[a]);}Zb Qe[K]Xe nn=0,ind[K]Xe k=i==m?0:i+1;Xc<=m;j++Qi Vv=arc(d.Xy,J6[j].Q9)-Q6[j]+share[j?j-1:m]-share[i];Xl[W0=Vv/K1;if(Vn&&j!=m&&j!=i&&j!=k Qi ns=rev?J5(J6[j].Q9,d.Xy):J5(d.Xy,J6[j].Q9)Zq ns>0.01)Vv+=0.12*K1*ns;X8 j==m||j==i||j==k Ua z=Vv-disp*K1*(.014*abs(pi[k]-pi[j])+.2*Y8 4,Xp{0,J6[j].early-pi[k],pi[k]-J6[j].late}))Lm nn==degree&&Qe[nn-1]>=z X0 t=Y8 nn,degree-1);Y1 t&&Qe[t-1]<z)Qe[t]=Qe[t-1],ind[t]=ind[t-1],--t;Qe[t]=z;ind[t]=j;nn=Y8 nn+1,degree);}Xc<nn;j++)d.pref.mark(ind[j]);}}Yt scan(Zk,X6,Zc l,Zc r,Yq rev,Zb stop){prepare(s,Va,l,r,rev)Xe m=Ug;Line*x=Xw,*y=after;x[0]={Yw(m),Yw(m),0,m,0,0}Xe n=1,Zz=-1,ix=0;Zb K0=1.e-12,low=-1.;Zc owner=0,id0=-1;Zb ev=fee*K1*(.4+1.2*Qa),eta=noise*K1*1.7*Qa Vl inv=W5*Xj/K1;ev/=K1;eta/=K1;Z7<4096;i++)noise0[i]=eta*shock[X9 Vo];Ye<m&&n;k++Yz!(k&3)&&Zv>stop)Xd Zc num=0;K2++Xe counts[256]={}Vl floor=low-margin;Ke suffix={~Yw(k+1).a&Yw(m).a,~Yw(k+1).b&Yw(m).b};Xc<n;j++H7&t=x[j];Ke a=t.rem;Zc w=Jc[t.due.Wq()],expires=J6[w].late,at=t.tm;if(expires<at X0 v=t.Xy;Ke heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Xe gaps=heads.Yk();Ke Kk=(heads|J6[v].pref)&a;Zc H0=heads.Wq(Lm H0+1<m&&a.has(H0+1))Kk.mark(H0+1)Zq expires==at)Kk={},Kk.mark(w);Y1 Kk Yb i=Kk.pop();Z3&z=J6[i]Zq z.early>at||z.late<at||(i!=w&&expires<at+z.Vz)||(z.Wn&a)X0 g=gaps+Zc(i&&a.has(i-1))+Zc(a.has(i+1))-1;if(g>cap)Zf ll C=0;if(i!=H0){Ke b=a&Yw(i);Y1 b H4
=b.Wq()Xe e;if(u<64){U64 Q1=(~b.a)&(K7<<u)Zq Q1){e=Xk(Q1);b.a&=(K7<<e)Ko{e=64;b.a=0;}}Y0{U64 Q1=(~b.b)&(K7<<(u-64));e=64+Xk(Q1);b.b&=(K7<<(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Zb d=t.Xl+Xl[v][i]-C*inv;Ke tail=a;tail.del(i)Zq tail.a==suffix.a&&tail.b==suffix.b Qi Y6=d+Xl[i][Wx Zq Y6>K0)K0=Y6,Zz=k,owner=j,id0=i;}Zu h=t.hash^Us[i]Xe b=(h+Us[i]*13585u)Hs;Zb fit=d-ev*g+noise0[X9&4095]Zq fit<floor&&n>Yy/2&&h!=0 X0 e;if(tab[b]==K2&&pool[loc[b]].code==h&&pool[loc[b]].J6==i){e=loc[b]Zq d<=pool[e].raw)Zf counts[cutbin[e]]--Ko tab[b]=K2,loc[b]=e=num++Xe bin=84+Zc(V1(fit-low)*bins,-84.,171.));counts[bin]++;cutbin[e]=bin;pool[e]={d,fit,h,j,(J3)i};}}Zc cap=Yy,K3=255;Y1 K3>0&&cap>counts[K3])cap-=counts[K3--]Zq num>=Yy)low+=(K3-84)/bins;Y0 low=Xp-2.5,low-.2);n=0;Xb<num&&n<Yy;a Qx b=cutbin[a]Zq b<K3||(b==K3&&--cap<0)X0 j=n++;Z3&c=pool[a]Xe i=c.J6;Z3&z=J6[i];Z3&t=y[j];t=x[c.src];route[k][j]={(J3)c.src,(J3)i};t.Xl=c.raw;t.rem.del(i);t.due.del(z.Z0);t.tm+=z.Vz;t.Xy=i;t.hash=c.code;}Qf(x,y);X8 Zz>=0 Yb ids[M];ids[Zz]=id0;ix=owner;Yx=Zz-1;k>=0;k--H7 z=route[k][ix];ids[k]=z.J6;ix=z.father;}Z3 p=Z2;Zc a=rev?r-pi[Zz+1]:l;Ye<=Zz;k++H7&z=J6[ids[rev?Zz-k:k]]V4 j=z.at;j<z.to;j++)p[a++]=Z2[j];X8!X1(p))Zd;if(Ur>B)W5=Y8 32.,W5*1.35);Y0{W5=Xp 1.,W5*.91)Zq scoreF(p)>s.F()+1.e-12)s.U9 p),Yj}}}Yt apply(Zk,X6,Zb stop){Y1 Zv<stop H7[l,r]=select(s,Va)Xe a=r-l;scan(s,Va,l,l+a,Zs(2),stop);}}};Yd polish(Zk,Lo){Z8>firstSucc(N),lastPred(N);Yq K4=Kf Y1 K4&&Zv<Z0){K4=Zp Xb<N&&Zv<Z0;a++)Za Vz=1;Vz<=4;Vz++)Za dir=0;dir<2;dir++)Za d=1;d<N;d++){Uk m;Xu=0;if(dir==0){V6=a;Jl=a+Vz;V2=Jl+d-1 Ko{Jl=a;V2=a+Vz-1;V6=a-d;X8 V6<0||V2>=N||Jl>V2)Xd Qm Zq Wb,1)>Wd&&Q7(Up){Vp;K4=Kf}X8 Zv>=Z0)Xd Ux Yb fs=N,lp=-1;X7[V7]])fs=Y8 fs,Vx)V4 u:Wn[V7]])lp=Xp lp,Hw);firstSucc[i]=fs;lastPred[i]=lp;}Xb+2<N&&Zv<Z0;++a Yb x=Z2[a],cMax=Y8{Ht,hi[x],firstSucc[a]-1})V4 c=a+2;c<=cMax;++c Yb y=Z2[c]Zq lo[y]>a||lastPred[c]>=a)Zf Uk m{};Xu=1;V6=a;Jl=-1;V2=c;deltaSwap(Up Zq Wb,1)>Wd&&L5(Up){Vp;K4=Kf Xd}}}}Yj}Yd Qj(Zo&W6,Qt&We){Zo W7;W7.U9 We);Yq improves=W6.Y6>B?W7.Y6<W6.Y6:W7.Y6<=B&&W7.F()>W6.F()+Wd;if(improves&&X1(We)){W6=Lq(W7);Yp(W6);}}Yd mergeChains(Zk,X6,Zc Vb,Zc Xx,Zb K5){Ys Chain{Z8>jobs,required;Zg<ll>U5{0};}Uh[2];Z8>color(N,-1),Qe(N,0)Xe Xz=0;V5 run=1+Zs(6);Yx=Vb;k<Xx;Yb stop=Y8 Xx,k+1+Zs(run))Zi;k<stop;++k Yb v=Xs;Chain&c=Uh[Xz];color[v]=Xz;c W9.Kn;Qe[v]=Zc(c W9 Yl);c.U5.Zl c.U5.K9+Ji);}Xz^=1;X8 Uh[1]W9.Xq)Zd;Za d=0;d<2;++d)Za v:Uh[d]W9 Yb need=0;Vq)if(color[u]==1-d)need=Xp need,Qe[u]);Uh[d].required.Zl need);}V5 n0=Uh[0]W9 Yl,n1=Uh[1]W9 Yl,stride=2*(n1+1);Vk Xh=-1e100;Zg<Zb>dp((n0+1)*stride,Xh);Zg<Zu char>Qs(dp Yl,0);V5 Um=V0(Vb-1),after=V0(Xx);Vk gainWeight=Qn+s.G);Z3 arc=Xi u,Wz gainWeight*sv(J9 Uq(J9;};dp[0]=dp[1]=0;Z7<=n0;++i)Xc<=n1;++j Yb U6=i*stride+2*j,k=Vb+i+j;if(dp[U6]==Xh&&dp[U6+1]==Xh X0 prev0=i?Uh[0]W9[i-1]:Um,prev1=j?Uh[1]W9[j-1]:Um;ll ctx=L0+Yu[Vb]+Uh[0].U5[i]+Uh[1].U5[j]V4 d=0;d<2;++d Yb h=d?j:i,other=d?i:j;Zh Chain&c=Uh[d]Zq h==Zc(c W9 Yl)||c.required[h]>other X0 v=c W9[h]Zq k<Ub||k>Vw Ua f0=dp[U6]+arc(prev0,v),f1=dp[U6+1]+arc(prev1,v)Xe dest=d?U6+3:U6+stride;dp[Lp=Xp f0,f1)-K5*Zb(ctx*V8)/B;Qs[Lp=f1>f0;}}Zc i=n0,j=n1,off=i*stride+2*j;Zc d=dp[off+1]+arc(Uh[1]W9.K9,after)>dp[off]+arc(Uh[0]W9.K9,after);Z8>p=Z2;Yx=Xx-1;k>=Vb;--k Yb Ja=Qs[i*stride+2*j+d];He=d?Uh[1]W9[--j]:Uh[0]W9[--i];d=Ja;}Qj(s,p);}Yd K6(Zk,X6,Zc Yy,Zc maxRun,Zb K5,Lo){Ys Unit{Zc begin,end,earliest,latest;ll U5,Z1;};Zg<Unit
>Ug;Z8>owner(N)Lu Yb b=Y8 N,a+1+Zs(maxRun));Unit u{a,b,0,N,W1,Qc}V4 h=a;h<b;++h Yb v=Z2[h];owner[v]=Ug Yl;u.earliest=Xp u.earliest,Ub-(h-a));u.latest=Y8 u.latest,Vw-(h-a));}Ug.Zl u);a=b;}V5 n=Ug Yl;Yy=Y8 Yy,n);V5 masks=1<<(Yy-1),Jq=2*Yy,Wp=masks*Jq;Vk Xh=-1e100;Z8>needed(n*Yy,0)V4 Xw=0;Xw<n;++Xw)Hk<Yy&&Xw+t<n;++t){Zh Unit&u=Ug[Xw+t]V4 h=u.begin;h<u.end;++h)Za p:Wn[Z2[h]]Yb idx=owner[p]Zq idx>=Xw&&idx!=Xw+t)needed[Xw*Yy+t]|=1<<(idx-Xw);}}Vk Wg=Qn+s.G);Zg<Zb>link(n*(4*Yy+1));Xb<n;++a)Za b=Xp 0,a-2*Yy);b<Y8 n,a+2*Yy+1);++b Yb x=Z2[Ug[a].end-1],y=Z2[Ug[b].begin];link[a*(4*Yy+1)+2*Yy+b-a]=Wg*sv(x,y)Uq(x,y);}Zg<Zb>dp(Wp,Xh),Yn(Wp);Zg<Zu J3>back((n+1)*Wp);Z8>Yk(masks),advance(1<<Yy)V4 m=1;m<masks;++m)Yk[m]=Yk[m>>1]+(m&1)V4 m=1;m<(1<<Yy);++m)advance[m]=(m&1)?1+advance[m>>1]:0;dp[Yy-1]=0;Za Jd=0;Jd<n;++Jd Yz(Jd&7)==0&&Zv>=Z0)Zd;fill(Yn.Ym,Yn.Qk,Xh)V4 m=0;m<masks;++m Yb Xw=Jd-Yk[m]Zq Xw<0||Xw>=n X0 Je=m<<1;if(n-Xw<Yy&&(Je>>(n-Xw))X0 Qd=Ug[Xw].begin;ll ctx=L0+Yu[Qd]V4 Q1=Je;Q1;Q1&=Q1-1){Zh Z3&u=Ug[Xw+Un(Q1)];Qd+=u.end-u.begin;ctx+=u.U5 Wr Js=((1<<Y8 Yy,n-Xw))-1)&~Je Zi;Js;Js&=Js-1 Yb t=Un(Js),b=Xw+t Zq(needed[Xw*Yy+t]&~Je)||Qd<Ug[b].earliest||Qd>Ug[b].latest X0 combined=Je|(1<<t),Jb=advance[combined],dest=(combined>>(Jb+1))*Jq+Yy+t-Jb;Zb Zz=Xh;Zc Q6=0;Za z=0;z<Jq;++z Qi Kd=dp[m*Jq+z]Zq Kd==Xh X0 a=Xw+z-Yy;if(a>=0)Kd+=link[a*(4*Yy+1)+2*Yy+b-a]Zq Kd>Zz){Zz=Kd;Q6=m*Jq+z;}X8 Zz==Xh)Zf Zz-=K5*Zb(ctx*Ug[b].Z1)/B;if(Zz>Yn[Lp){Yn[Lp=Zz;back[(Jd+1)*Wp+Lp=Q6;}}}dp.Qf(Yn)Wr z=max_element(dp.Ym,dp.Ym+Jq)-dp.Ym Zq dp[z]==Xh)Zd;Z8>p(N)Xe end=N;Za Jd=n;Jd>0;--Jd Yb Xw=Jd-Yk[z/Jq],idx=Xw+z%Jq-Yy;Zh Z3&u=Ug[idx];end-=u.end-u.begin;copy(Ls+u.begin,Ls+u.end,p.Ym+end);z=back[Jd*Wp+z];}Qj(s,p);}Yd exactBudget(Zk Yz N>18||Hb<=B)Zd;V5 size=1<<N;Zg<ll>ctx(size,L0),Zz(size,B+1);Zg<Zu char>Qs(size);Z8>need(N,0);Wt)Za p:Wn[v])need[v]|=1<<p;Zz[0]=0;Za Vr=0;Vr<size;++Vr Yz Vr)ctx[Vr]=ctx[Vr&(Vr-1)]+O[Un(Vr)]Zq Zz[Vr]>B X0 Qd=__builtin_popcount(Vr)V4 Vb=(size-1)^Vr;Vb;Vb&=Vb-1 Yb v=Un(Vb)Zq(need[v]&~Vr)||Qd<Ub||Qd>Vw)Zf ll Y6=Zz[Vr]+ctx[Vr]*V8+Ji*POUT[v]Xe dest=Vr|(1<<v)Zq Y6<Zz[Lp){Zz[Lp=Y6;Qs[Lp=v;}}X8 Zz.K9<=B){Z8>p(N)Xe Vr=size-1;Yx=Ht;k>=0;--k){He=Qs[Vr];Vr^=1<<He;}s.U9 p);Yj}}Jf smallSearch(Zk,Lo){Z8>We(N),need(N);Wt)Vq)need[v]|=1<<u;Zu visits=0;Yq stopped=Zp Z3 dfs=[&](Z3&&self,Zc k,Zc Vr,ll ctx,ll Y6,Zb g,Zb e)->Yt{if((++visits&4095)==0&&Zv>=Z0)stopped=Kf if(stopped||Y6>B)Zd;if(k==N Qi f=logq(g)-Zb(Y6)/B-0.002*e;if(f>U0){s.U9 We);Yj}Zd;}Wt K8!(Vr&(1<<v))&&Vw<k)Zd;Wt Yz(Vr&(1<<v))||(need[v]&~Vr)||Ub>k X0 Xy=k?We[k-1]:-1;We[k]=v;self(self,k+1,Vr|(1<<v),ctx+Ji,Y6+V8*ctx+POUT[v]*Ji,g+sv(Xy,v),e+rv(Xy,v));}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;}Yd exactWindowDP(Zk,Lo Yz Zv>=Z0)Zd;Zg<Z8>>C(N+1);Zg<ll>forcedO(N+1,L0)Xe maxC=0;Ye<=Hg){Wt Yz Vw<k)forcedO[k]+=Ji;Vd Ub<k&&Vw>=k)C[k].Kn;}maxC=Xp maxC,Wl C[k]Yl)Zq maxC>20)Zd;}Zg<Z8>>bitOf(N+1,Z8>(N,-1));Ye<=Hg)V9<Wl C[k]Yl;++b)Hi[C[k][b]]=b;Z3 solveLinear=[&](Zb Wg,Zb Z1)->Z8>{Ys St{Zj Vr;X3 Xy;Zb Kd;Zc Qs;};Zg<Zg<pair<X3,X3>>>Kz(N+1);Zg<Zg<St>>lay(2);lay[0].Zl{0u,-1,0.0,-1});Wa HSIZE=1<<20,MAX_ST=24000;Zg<Zt>hkey(HSIZE,K7);Z8>hval(HSIZE,-1),touched;touched.reserve(16384);Ye<Hg Yz(k&7)==0&&Zv>=Z0)Zd{}Xe mustBitMask=0,Jt=-1;Z8>elig;Wt)if(Ub<=k&&Vw>=k){elig.Kn Zq Vw==k Yz Hi[v]>=0)mustBitMask|=1<<Hi[v];Y0 Jt=v;}}Zc szK=Wl C[k]Yl,nextBit[22]V4 b=0;b<szK;++b)nextBit[b]=bitOf[Wx[C[k][b]];Ys EI{Zc v,ob,nb;Zj preq;};Zg<EI>einf;Za v:elig){Yq blk
=Zp Zj preq=0;Vq Yz Qy<k X0 bu=Hi[u]Zq bu>=0)preq|=1u<<bu;Y0{blk=Kf Xd}X8!blk)einf.Zl{v,Hi[v],bitOf[Wx[v],preq});}Z3&curL=lay[k&1];Z3&Ju=lay[!(k&1)];Ju.clear()V4 Qd:touched){hkey[Qd]=K7;hval[Qd]=-1;}touched.clear()V4 si=0;si<Wl curL Yl;++si){Zh St&st=curL[si];Zj missM=Km mustBitMask&~st.Vr;Zc nMiss=__builtin_popcount(missM)+(Jt>=0?1:0)Zq nMiss>1)Zf ll ctx=forcedO[k];Zj mm=st.Vr,proj=0;Y1 mm Yb b=Un(mm);mm&=mm-1;ctx+=O[C[k][b]]Xe nb=nextBit[b]Zq nb>=0)proj|=1u<<nb;}for(Zh Z3&ei:einf Yb v=ei.v;if(ei.ob>=0&&((st.Vr>>ei.ob)&1u)Hv nMiss==1 Yz Jt>=0 Yz v!=Jt)Zf}Vd ei.ob<0||!((missM>>ei.ob)&1u))Zf X8(ei.preq&~st.Vr)!=0)Zf Zj nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Vl lk=st.Xy>=0?(Wg*sv(st.Xy,v)Uq(st.Xy,v)):0.0;Zb nv=st.Kd+lk-Z1*Zb(ctx*V8+Ji*POUT[v])*Xj;Zt Us=((Zt)nm<<10)|(Zt)(v+1)Xe h=Jg Us*0x9e3779b97f4a7c15ULL)>>(64-20));Y1 hkey[h]!=K7&&hkey[h]!=Us)h=(h+1)&(HSIZE-1)Zq hkey[h]==K7){hkey[h]=Us;hval[h]=Wl Ju Yl;touched.Zl h);Ju.Zl{nm,(X3)v,nv,si})Ko{Zc ix=hval[h]Zq nv>Ju[ix].Kd){Ju[ix].Kd=nv;Ju[ix].Qs=si;}}}X8 Ju.Xq)Zd{}Zq Ju Yl>MAX_ST){J2(Ju.Ym,Ju.Ym+MAX_ST,Ju.Qk,[](Zh St&a,Zh St&b){Zd a.Kd>b.Kd;});Ju.Uy(MAX_ST);}Kz[Wx.reserve(Ju Yl)Zi Z3&v:Ju)Kz[Wx.emplace_back(v.Xy,v.Qs);}Z3&fin=lay[N&1]Zq fin.Xq)Zd{}Xe bi=0;Za i=1;i<Wl fin Yl;++i)if(fin[i].Kd>fin[bi].Kd)bi=i;Z8>ord(N)Xe ci=bi;Yx=N;k>=1;--k){ord[k-1]=Kz[k][ci].Wq;ci=Kz[k][ci].Xt;}Zd ord;}Vl Z1=Ue;Za it=0;it<5&&Zv<Z0;++it Qi Wg=Qn+(Uw?s.G:Wk.G));Z3 p=solveLinear(Wg,Z1)Zq p.Xq)Xd ll c=Ur Vl prevBest=U0;Qj(s,p)Zq c>B)Z1=Y8 1e6,Z1*2.5+0.5);Vd Z1>Ue)Z1=Xp Ue,0.5*(Ue+Z1));Vd it>=1&&fabs(U0-prevBest)<Wd)Xd}}Zc main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Vk TL=atof(envs("ROUTE_TL","4.75"));RNG Va(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);readAll();N=Wl Xr;L0=Xr;B=Xr;Qv.Uy(N);O.Uy(N);Ly.Uy(N);POUT.Uy(N);Qsum=0;Vm){Qv[i]=readReal();O[i]=Xr;Ly[i]=Xr;POUT[i]=Xr;Qsum+=Qv[i];anchorCost+=Ly[i]*L0+O[i]*POUT[i];}SR.assign(Zx)N*N,0)Ka<Zx)N*N;i++)SR[i]=Y8 readMilli(),100000u)Ka<Zx)N*N;i++)SR[i]|=Y8 readMilli(),1000u)<<17;Zc M=Wl Xr;succ.Wu,{});Wn.Wu,{})V4 e=0;e<M;e Qx u=Wl Xr-1,v=Wl Xr-1;succ[u].Kn;Wn[v].Zl u);}lo.Uy(N);hi.Uy(N);Vm){lo[i]=Wl Xr-1;hi[i]=Wl Xr-1;}U=Qsum+100.0*(Ht);Xj=Ue/(Zb)B;propagateWindows();Vm)data0[i]={Zc(O Hx,H3}Vl maxRowS=0 Lu a++Qi m=0;V9<N;b++)m=Xp m,sv(Wy);maxRowS+=m;}L4=Xp Ue,Qsum+0.7*maxRowS);toll=.15;slotPrices();Kw(Ue/L4);Uu;Zg<pair<string,Z8>>>Q3;Z8>edf=Kl[](Zc,Wz Vt(v);}Lm edf.Xq||!X1(edf)){Vy none(N,0);edf.clear();edfFrom(none,0,&edf);}Q3.Zl{"edf",edf}Lm N>1)Q3.Zl{"sidney",Q2(sidneyOrder(Y8 TL*0.14,Zv+0.55)))}Lm N>1)Q3.Zl{"nn",Kl[](Zc Xy,Wz Xy<0?1e-9*Vt(v):wEdge(Xy,v);})})Vl Qq=0;if(N>1&&N<=600)Q3.Zl{"cc",Q2(cycleCoverPath(Qq))}Lm N>10)jointSeeds(Q3,Va,TL*0.13);Zo Jk;Yq have=Zp Zb bestSeedF=-Z9;ll U8=numeric_limits<ll>::Xp)Zi Z3&[name,p]:Q3 Yz!X1(p))Zf ll c=Ur Vl f=scoreF(p);Yq better=!have||(c<=B&&(U8>B||f>bestSeedF))||(c>B&&U8>B&&c<U8)Zq better){Jk.U9 p);have=Kf bestSeedF=f;U8=c;}X8!have Yz!X1(edf))Zd 1;Jk.U9 edf);}Yp(Jk);Yq exact=N<=10&&smallSearch(Jk,TL*0.8)Zq N>=2&&!exact){exactBudget(Jk);exactWindowDP(Jk,Y8 TL*0.25,Zv+0.45)Lm Jk.Y6>B){K6(Jk,Va,7,1,1e10,TL*0.2)V4 Jn=0;Jn<8&&Jk.Y6>B&&Zv<TL*0.18;++Jn)mergeChains(Jk,Va,0,N,1e6)V4 restart=0;Jk.Y6>B&&Zv<TL*0.96;++restart){Zo attempt=Jk;if(restart%3==1){Zh Z3&p=Q3[Zs(Q3 Yl)].Xt;if(X1(p))attempt.U9 p);}budgetPhase(attempt,Va,Y8 TL*0.96,Zv+TL*0.065)Lm attempt.Y6<Jk
.Y6)Jk=Lq(attempt)Zq Jk.Y6>B)K6(Jk,Va,7,1+Zs(5),1e10,TL*0.96);}}Yp(Jk);{Zc mobility=0;Ux)mobility+=hi[i]-lo[i]Vl cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;anneal(Jk,Va,TL*(N<50?.962:cutoff),.7);Jk=Uw?Jk:Wk;if(N>=50&&!Uw Qi tm=Zv Zq Hc)net.solve(Jk,Y8 TL*.945,tm+TL*0.05));buildNetEdges()Vl preBF=U0;Ze Band w;w.apply(Jk,Va,TL*.98)Zq Hc&&U0>preBF+Wd&&Zv<TL*.990){Jk=Wk;net.solve(Jk,Y8 TL*.992,Zv+TL*0.015),Xp 0,Hc-960));}}}Zo s=Uw?Jk:Wk;polish(s,TL*0.994)Zq!Uw&&Zv<TL){s=Wk;polish(s,TL);}}Qt&out=Uw?Jk.p:Wk.p;string buf Qb){buf+=to_string(out[mirrored?Ht-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;}
