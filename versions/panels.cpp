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
static double elapsed(){double wall=chrono::duration<double>(chrono::steady_clock::now()-T_START).count();if(!CPU_BUDGET)return wall;static double lastWall=-1.0,lastCPU=0.0;if(wall-lastWall>0.005){double c=processCPU();lastCPU=c>=0.0?c:wall;lastWall=wall;}double cpu=lastCPU+(wall-lastWall);return max(cpu,wall*(4.75/4.82));}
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
#define Zo elapsed()
#define Zp WindowPenalty
#define Zq State
#define Zr ;if(
#define Zs (size_t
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
#define Z4 best
#define Z5 s.p
#define Z6 Zb v=0;v<N;
#define Z7 Ze inline
#define Z8 Zg<Zc
#define Z9 numeric_limits<Za>::infinity()
#define Ya Zb i=0;i
#define Yb ){Zc
#define Yc Zd Zt
#define Yd Ze void
#define Ye Zb u=0;u<N;u++)
#define Yf Zb u=0;u<N;u++
#define Yg Zl,Zi Move&m
#define Yh s.pos
#define Yi offerBest(s);
#define Yj __builtin_ctz
#define Yk .size()
#define Yl s.invQG
#define Ym begin()
#define Yn s.PO
#define Yo Zb k=0;k
#define Yp [505]
#define Yq Zb u=0;u<N;
#define Yr void
#define Ys offerBest
#define Yt ;Zb
#define Yu bool
#define Yv s.PP
#define Yw struct
#define Yx Zd true;
#define Yy width
#define Yz min(
#define Y0 Zi Zl
#define Y1 Zb k
#define Y2 count
#define Y3 precedenceBlock(s
#define Y4 (Zc a,Zc b)
#define Y5 next
#define Y6 else
#define Y7 prefix
#define Y8 while(
#define Y9 ;Zc
#define Xa ){if(
#define Xb sizeof(Zc)
#define Xc BEST.p.empty()
#define Xd cost
#define Xe empty()
#define Xf Zp::distance
#define Xg break;
#define Xh IN[IP]>='0'&&IN[IP]<='9')
#define Xi INV_B
#define Xj right
#define Xk max(
#define Xl Yb a=m.a,b=m.b,c
#define Xm recent
#define Xn impossible
#define Xo 524287)
#define Xp __builtin_ctzll
#define Xq value
#define Xr distance
#define Xs diff
#define Xt mainPass
#define Xu Zb j=0;j
#define Xv readInt()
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
#define X7 int16_t
#define X8 preferred
#define X9 RNG&rng
#define Va delta
#define Vb Zi Za
#define Vc rng.Y5()
#define Vd rng
#define Ve total
#define Vf iters
#define Vg Ze Za
#define Vh Ze Zc
#define Vi 131071)
#define Vj __builtin_popcount
#define Vk scale
#define Vl forbidden
#define Vm Y6 if(
#define Vn fullCost(p)
#define Vo ;Za
#define Vp }if(
#define Vq netEdgeTotal
#define Vr hi[v]
#define Vs &65535
#define Vt lo[v]
#define Vu applyMove(s,m)
#define Vv mask
#define Vw pred[v]
#define Vx >>17)
#define Vy smithRatio
#define Vz before
#define V0 PIN[v]
#define V1 [&](Zc
#define V2 Yh[v]
#define V3 1.0/Xk 1.0,Qsum+
#define V4 pred
#define V5 second
#define V6 1.0
#define V7 slope
#define V8 Zi Zc
#define V9 Zg<char>
#define Ua -0.002*rv
#define Ub bits
#define Uc coalFwd
#define Ud m.c
#define Ue x=Z5[a],y=Z5
#define Uf Z6 v++)if
#define Ug Yt a=0;a<N;
#define Uh Move
#define Ui BEST_F
#define Uj s.at
#define Uk a=0;a
#define Ul deltaF(s,m
#define Um (IN[IP++]-'0')
#define Un m.a
#define Uo considerRoute(s,p)
#define Up dGi;s.Ei+=m.dEi;s.syncGE(
#define Uq 1e-12
#define Ur coalBwd
#define Us units
#define Ut chain
#define Uu Z6++v
#define Uv Za Zz,Za Z1
#define Uw Yn[b]-Yn[a]
#define Ux .001+38*Yz.01,Yl)
#define Uy Z5[i
#define Uz Ya<N;i++
#define U0 Yv[b]-Yv[a]
#define U1 clamp(
#define U2 frac
#define U3 accepted
#define U4 r.Z2
#define U5 IN[IP]==
#define U6 v:succ[u]
#define U7 resize
#define U8 invT
#define U9 multiplier
#define Wa reject
#define Wb memory0
#define Wc tokens
#define Wd offset
#define We bestSeedCost
#define Wf Ze constexpr
#define Wg u][v]
#define Wh pos
#define Wi order
#define Wj key
#define Wk carry
#define Wl feasibleSamples
#define Wm Z7 Yu
#define Wn Zf Za
#define Wo (Zc)
#define Wp Y1=a;k<b;k++
#define Wq init(
#define Wr deltaBlock(s,m)
#define Ws V0+O[v]*POUT[v]
#define Wt len
#define Wu ;}Zc
#define Wv BADN
#define Ww cells
#define Wx first
#define Wy size
#define Wz fill_n
#define W0 >>32)
#define W1 ){Za
#define W2 assign(N
#define W3 k+1]
#define W4 Zc v){Zd
#define W5 Ya<N;++i
#define W6 Xd+=m.dC;s.Gi+=m.Up)
#define W7 cur
#define W8 rebuild
#define W9 costPrice
#define Qa incumbent
#define Qb candidate
#define Qc 1ULL<<
#define Qd .jobs
#define Qe Vd.uni()
#define Qf ;Yo<N;k++
#define Qg rank
#define Qh swap
#define Qi stop
#define Qj hi[u]
#define Qk u,v)
#define Ql end()
#define Qm memcpy
#define Qn coverBound
#define Qo parent
#define Qp Yb u
#define Qq Zi Z8>
#define Qr win.Ve
#define Qs a,b)
#define Qt ;memmove(p
#define Qu val
#define Qw =0;Zb
#define Qx cutoff=Xk 0.,ans.Wj-noise)-center
#define Qy solveLinear(V7,Zz)Zr p.Xe)Xg ll c
#define Qz repairToward
#define Q0 seeds
#define Q1 row
#define Q2 prior
#define Q3 feasibleMove
#define Q4 freeAll
#define Q5 from
#define Q6 shift
#define Q7 dueOrder
#define Q8 layer
#define Q9 selected
#define Ja Yb v
#define Jb m.dGi
#define Jc Zc((
#define Jd m.dEi
#define Je Xm.Y2
#define Jf need[v]
#define Jg solveLinear=[&](Za V7,Za Zz)->Z8
#define Jh >>19)
#define Ji prepareIncoming()
#define Jj edgeScale
#define Jk coin
#define Jl prevDepth
#define Jm span
#define Jn available
#define Jo mustFresh
#define Jp nxtL
#define Jq makeCandidates()
#define Jr Z5.data()
#define Js s,Vd,m
#define Jt Zo>=Zy)Zd
#define Ju refreshValues(s);refreshBad(s)
#define Jv v=0;Y8 Xh v=v*10
#define Jw x=Z5[p1],y=Z5[p2
#define Jx Yg Xl=m.j,d=Ud+1
#define Jy bestV
#define Jz PREFN
#define J0 depth
#define J1 nth_element
#define J2 netEdgeFreq
#define J3 netStrength
#define J4 job
#define J5 Ze Z8
#define J6 Zi Yg
#define J7 Zi{Zd
#define J8 m.b
#define J9 lo[u]
#define Ka s,m)
#define Kb i][j]
#define Kc r.Y5()
#define Kd Zj Zx i=0;i
#define Ke ;Zi Zk M=0x1FFFFu;Jb=Jc n1&M)
#define Kf 56&15)<activeP&&na)u=active[(
#define Kg ctx
#define Kh .001
#define Ki BEST
#define Kj prev
#define Kk Mask
#define Kl m.dC
#define Km p[k]
#define Kn O[v]
#define Ko Yh[u]
#define Kp y==x||y==x+1)Yc
#define Kq Y4{Zd(a<0||b<0)
#define Kr .000002
#define Ks ranking
#define Kt choices
#define Ku scheduleBy(
#define Kv (Zk)
#define Kw Zn v)
#define Kx .002*rv
#define Ky Zl,Zp&w
#define Kz Xm.Y5[u][
#define K0 Zz=Yz 1e6,Zz*2.5+0.5);Vm Zz
#define K1 succ
#define K2 flow
#define K3 remCount
#define K4 lambda
#define K5 precedenceSwap
#define K6 alpha
#define K7 short
#define K8 trace
#define K9 high
#define Ha unit
#define Hb generation
#define Hc minbin
#define Hd improved
#define He costWeight
#define Hf frontierSearch
#define Hg Ze Yu
#define Hh true;
#define Hi Za Zy
#define Hj ~0ULL
#define Hk back()
#define Hl N-1
#define Hm template<class
#define Hn Xt&&Zu
#define Ho N;++k
#define Hp crossed[u]
#define Hq bitOf[k]
#define Hr pair<Zc,Zc
#define Hs b=0;b
#define Ht temp+(b-a)
#define Hu Yb p1=Un,p2=Ud
#define Hv Uh m Zr!propose(Js)Wn d=Ul
#define Hw Za)Gi*0.001;E=(Za)Ei*0.001
#define Hx ;Jd=Jc n1 Vx+(n2 Vx+(n3 Vx
#define Hy Jd+=Jc t Vx+(z Vx)-Jc l Vx
#define Hz Wk>=0?Wk:coins[Vc&4095]/U8
#define H0 PIN
#define H1 Qsum
#define H2 seen
#define H3 ==0
#define H4 >>16
#define H5 ){Z3
#define H6 s.Xd
#define H7 ]Zr v<0)Yc
#define H8 Y0,RNG&r,Uh&m
#define H9 ;Zk e=Zm[x][y]
#define La J6 Xl=Ud,lenA=b-a,lenB=c
#define Lb Uo Zr c>B)K0>V6)Zz=Xk V6
#define Lc ANC_W
#define Ld indeg
#define Le place
#define Lf fresh
#define Lg merit
#define Lh extension
#define Li Z7 Za
#define Lj Yc Zc
#define Lk dest]
#define Ll Zg<Za
#define Lm std::move
#define Ln refresh(s
#define Lo Z5.Ym
#define Lp net.n
#define Lq tableQ[u]
#define Lr [i])
#define Ls scoreF(p)
#define Lt V1 i,Zc j
#define Lu -Jc o1 Vx+(o2 Vx+(o3 Vx
#define Lv Zr t>Zy)Xg Za U2=(t-Xx)
#define Lw w=Xk 0,Xk LOK[j]-sh,HIK
#define Lx ANC_BS
#define Ly DESC_BS
#define Lz Zc(H0 Lr,X7(lo Lr,X7(hi Lr
#define L1 placed
#define L2 listSchedule
#define L3 QG_EST
#define L4 feasibleSwap
#define L5 gammaX
#define L6 update
#define L7 reverse
#define L8 origin
#define L9 gain
#define Ta soft
#define Tb closeWindows
Yw RNG{Zw s;explicit RNG(Zw x):s(x?x:88172645463325252ULL){}Zw Y5(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Za uni(){Zd(Y5()>>11)*(V6/9007199254740992.0)Wu Z2(Zc n){Zd Wo(((Y5()W0*(Zw)Kv n)W0;}};Ze Zi char*envs(Zi char*k,Zi char*d){Zi char*v=getenv(k);Zd v?v:d;}Ze V9 IN;Ze Zx IP=0;Yd readAll(){IN.U7(1<<22);Zx Wt=0 Zj;;Xa Wt==IN Yk)IN.U7(IN Yk*2);Zx r=fread(IN.data()+Wt,1,IN Yk-Wt,stdin)Zr r==0)Xg Wt+=r;}IN.U7(Wt);IN.Zn 0);}Yd skipWs(){Y8 IN[IP]&&(U5' '||U5'\n'||U5'\r'||U5'\t'||U5'\v'||U5'\f'))IP++;}Ze ll Xv{skipWs();ll Jv+Um;Zd v;}Ze Zk readMilli(){skipWs();Zk Jv+Kv Um;v*=1000;if(U5'.'){IP++;Zk Vk=100;Y8 Xh{v+=Vk*Kv Um;Vk/=10;}}Zd v;}Vg readReal(){skipWs()Vo Jv+Um Zr U5'.'){IP++Vo f=0.1;Y8 Xh{v+=Um*f;f*=0.1;}}Zd v;}Vh N;Ze ll L0,B;Ze Ll>Qv;Ze Zg<ll>O,H0,POUT;Ze Zg<Zk>SR;Ze Zg<Z8>>K1,V4;J5>lo,hi;Vg H1,U;Z7 Zk sr Kq?0u:SR[Zs)a*N+b];}Li sv Kq?0.0:(Za)(SR[Zs)a*N+b]&0x1FFFFu)*0.001;}Li rv Kq?0.0:(Za)(SR[Zs)a*N+b]Vx*0.001;}Li logq(Za G){Zd U==0?0.0:log(Xk H1+G,Uq));}Vg Xi=V6;Li dlogqFast(Za G,Za invQG,Za dG Xa U==0)Zd 0.0;if(invQG>V6||H1+G+dG<V6)Zd logq(G+dG)-logq(G)Vo x=dG*invQG;if(x>=0.05||x<=-0.05)Zd logq(G+dG)-logq(G);Zd x*(V6-x*(0.5-x*(V6/3.0-x*0.25)));}Li fastAccept(Za z W1 zc=z>-20.0?z:-20.0;zc=zc<0.0?zc:0.0;int32_t Ub=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Qm(&r,&Ub,sizeof r)Vo v=z>-20.0?(Za)r:0.0;Zd z>=0.0?V6:v;}Hg mirrored;Ze ll anchorCost;Ze ll fullCost(Qq&p){ll Kg=0,c=anchorCost;Zb a:p){c+=H0[a]*Kg;Kg+=O[a];}Zd c;}Yd fullGEi(Qq&p,ll&Gi,ll&Ei){Gi=Ei=0;Yo+1<N;k++){Zk v=SR[Zs)Km*N+p[W3];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Yd fullGE(Qq&p,Za&G,Za&E){ll Gi,Ei;fullGEi(p,Gi,Ei);G=(Hw;}Vg scoreF(Qq&p W1 G,E;fullGE(p,G,E);Zd logq(G)-(Za)Vn/(Za)B-0.002*E;}Hg X2(Qq&p Xa(Zc)p Yk!=N)Yc Z8>Wh(N,-1)Qf Xa Km<0||Km>=N||Wh[Km]!=-1)Yc Wh[Km]=k;}Ye{if(Wh[u]<J9||Wh[u]>Qj)Yc Zb U6)if(Wh[u]>=Wh[v])Yc}Yx}Yw Data{Zc o,p;X7 e,l;};Ze Data data0 Yp;J5>topo;Vh Lc=0;Ze Zg<Zw>Lx,Ly;Wm isAnc Y4{Zd(Lx[Zs)a*Lc+(b>>6)]>>(b&63))&1ULL;}Wm hasInter Y4{Zi Zw*da=&Ly[Zs)a*Lc],*ab=&Lx[Zs)b*Lc]Yt w=0;w<Lc;++w)if(da[w]&ab[w])Yx Yc}Wm canBeAdj Y4{Zd a!=b&&!isAnc(Qs&&Xk lo[a]+1,lo[b])<=Yz hi[a]+1,hi[b])&&!hasInter(Qs;}Yd propagateWindows(){Z8>Ld(N,0);Ye Zb U6)Ld[v]++;topo.clear();Z8>st;Ye if(!Ld[u])st.Zn u);Y8!st.Xe Qp=st.Hk;st.pop_back();topo.Zn u)Yt U6)if(--Ld[v]H3)st.Kw Wu W=(N+63)/64;Lc=W;Zg<Zw>desc(Zs)N*W,0),anc(Zs)N*W,0)Yt i=Hl;i>=0;i--Qp=topo[i]Yt U6){desc[Zs)u*W+v/64]|=Qc(v%64)Yt w=0;w<W;w++)desc[Zs)u*W+w]|=desc[Zs)v*W+w];}}Uz Ja=topo[i]Yt u:Vw){anc[Zs)v*W+u/64]|=Qc(u%64)Yt w=0;w<W;w++)anc[Zs)v*W+w]|=anc[Zs)u*W+w];}}Lx=anc;Ly=desc;Z3 members=[&](Zi Zg<Zw>&bs,Zc u){Z8>out;Zb w=0;w<W;w++){Zw x=bs[Zs)u*W+w];Y8 x Yb b=Xp(x);out.Zn w*64+b);x&=x-1;}}Zd out;}Yt round=0;round<4;round++){Yu changed=Zt Zb i=Hl;i>=0;i--Qp=topo[i];Z8>d=members(desc,u)Zr d.Xe Zf Z8>hs;Zb v:d)hs.Zn Vr);sort(hs.Ym,hs.Ql)Y9 Z4=Qj Zj Zx k=0;k<hs Yk;k++)Z4=Yz Z4,hs[k]-Wo(k+1))Zr Z4<Qj){Qj=Z4;changed=Hh}}Uz Ja=topo[i];Z8>a=members(anc,v)Zr a.Xe Zf Z8>ls;Zb u:a)ls.Zn J9);sort(ls.rbegin(),ls.rend())Y9 Z4=Vt Zj Zx k=0;k<ls Yk;k++)Z4=Xk Z4,ls[k]+Wo(k+1))Zr Z4>Vt){Vt=Z4;changed=Hh}Vp!changed)Xg}}Hg edfFrom(Zi V9&L1,Zc Xx,Z8>*out=nullptr){Z8>Ld(N,0);Ye if(!L1[u])Zb U6)Ld[v]++;Zg<Z8>>bucket(N+1);priority_queue<Hr>,Zg<Hr>>,greater<Hr>>>ready;Z3 release=V1 v,Zc k Xa Vt<=k)ready.push({Vr,v});Y6 bucket[Vt].Kw;};Ye if(!L1[u]&&Ld[u]H3)release(u,Xx)Yt k=Xx;k<N;k++){Zb v:bucket[k])ready.push({Vr,v});bucket[k].clear()Zr ready
.Xe)Yc Z3[h,v]=ready.top();ready.pop()Zr h<k)Yc if(out)out->Kw Yt w:K1[v])if(--Ld[w]H3)release(w,k+1);}Yx}Hm Priority,class OnPick>J5>L2(Priority priority,OnPick onPick){Z8>incoming(N),due(N),Wi;V9 L1(N);Uu){incoming[v]=Vw Yk;++due[Vr];}Yo<Ho Yb Y2=0,cut=k Zj;cut<N;++cut){Y2+=due[cut]Zr Y2>=cut-k+1)Xg}Zc Z4=-1,Xz=k?Wi.Hk:-1;Za Xq=-Z9;Uu Xa L1[v]||incoming[v]||Vt>k||Vr>cut||Vr<k Wn x=priority(Xz,v)Zr x>Xq){Z4=v;Xq=x;}Vp Z4<0)Zd{};Wi.Zn Z4);L1[Z4]=1;--due[hi[Z4]]Yt v:K1[Z4])--incoming[v];onPick(Z4);}Zd Wi;}J5>Ku Zi function<Za(Zc,Zc)>&priority){Zd L2(priority,[]Wo{});}J5>Qz(Qq&desired){Z8>Qg(N)Qf)Qg[desired[k]]=k;Zd Ku V1,W4-(Za)Qg[v];});}Vg L3=V6;Li wEdge Y4{Zd sv(Qs-0.002*L3*rv(Qs;}Vg Vy(W4 Kn==0?1e18:(Za)V0/(Za)Kn;}Yw Dinic{Yw E{Zc to;Za cap;Zc rev;};Zg<Zg<E>>g;Z8>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Yr add(Zc a,Zc b,Za c){g[a].Zn{b,c,Wo g[b]Yk});g[b].Zn{a,0,Wo g[a]Yk-1});}Yu bfs(Zc s,Zc t){fill(lvl.Ym,lvl.Ql,-1);lvl[s]=0;Z8>q{s}Kd<q Yk;i++)for(Z3&e:g[q[i]])if(e.cap>Uq&&lvl[e.to]<0){lvl[e.to]=lvl[q[i]]+1;q.Zn e.to);}Zd lvl[t]>=0;}Za dfs(Zc v,Zc t,Za f Xa v==t)Zd f;Zb&i=it[v];i<Wo g[v]Yk;i++){E&e=g[v][i]Zr e.cap>Uq&&lvl[e.to]==lvl[v]+1 W1 d=dfs(e.to,t,Yz f,e.cap))Zr d>Uq){e.cap-=d;g[e.to][e.rev].cap+=d;Zd d;}}}Zd 0;}Za K2(Zc s,Zc t W1 f=0;Y8 bfs(s,t)){fill(it.Ym,it.Ql,0);Y8 Za d=dfs(s,t,1e300))f+=d;}Zd f;}V9 sourceSide(Zc s){V9 H2(g Yk,0);Z8>q{s};H2[s]=1 Kd<q Yk;i++)for(Z3&e:g[q[i]])if(e.cap>Uq&&!H2[e.to]){H2[e.to]=1;q.Zn e.to);}Zd H2;}};J5>smithWithin(Zi V9&inSet){Z8>X0(N,0);Uf(inSet[v])Zb u:Vw)if(inSet[u])X0[v]++;priority_queue<pair<Za,Zc>>pq;Uf(inSet[v]&&!X0[v])pq.push({Vy(v),-v});Z8>out;Y8!pq.Xe Ja=-pq.top().V5;pq.pop();out.Kw Yt w:K1[v])if(inSet[w]&&--X0[w]H3)pq.push({Vy(w),-w});}Zd out;}J5>sidneyOrder(Hi){V9 rem(N,1)Y9 K3=N;Z8>out;Y8 K3>0&&Zo<Zy){Z8>avail;Uf(rem[v]){Yu ok=Hh Zb u:Vw)if(rem[u]){ok=Zt Xg}if(ok)avail.Kw Wu zero=-1;Zb v:avail)if(Kn==0){zero=v;Xg}if(zero>=0){out.Zn zero);rem[zero]=0;K3--;Zh}Zc Jy=avail[0]Yt v:avail)if(Vy(v)>Vy(Jy))Jy=v;V9 A(N,0);A[Jy]=1;Za K4=Vy(Jy),Vk=1;Uf(rem[v])Vk+=V0+K4*Kn Yt iter=0;iter<40;iter++Yb s=N,t=N+1;Dinic d(N+2)Vo Wh=0;Uf(rem[v]W1 w=V0-K4*Kn Zr w>0){d.add(s,v,w);Wh+=w;}Vm w<0)d.add(v,t,-w)Yt u:Vw)if(rem[u])d.add(v,u,1e300);}Za f=d.K2(s,t)Zr Wh-f<=1e-9*Vk)Xg V9 X3=d.sourceSide(s),C(N,0)Vo sp=0,so=0;Zc cnt=0;Uf(rem[v]&&X3[v]){C[v]=1;sp+=V0;so+=Kn;cnt++;Vp!cnt||so<=0)Xg Za nl=sp/so;if(nl<=K4*(1+Uq))Xg K4=nl;A=C;}Z8>part=smithWithin(A)Yt v:part){out.Kw;rem[v]=0;K3--;}Vp K3>0)Zb v:smithWithin(rem))out.Kw;Zd out;}Yd jointSeeds(Zg<pair<string,Z8>>>&Q0,X9,Hi){Zg<ll>extra(N*N),initial(N);Yq++u)Uu){ll inversion=Xk 0LL,Kn*H0[u]-O[u]*V0);extra[u*N+v]=inversion;initial[v]+=inversion;}Vb prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zj Za Zz:prices Xa Zo>Zy)Xg Z3 loss=initial;Z3 Xq=V1 Xz,W4 wEdge(Xz,v)/L3-Zz*Za(loss[v])/B+0.04*Qe/N;};Z3 picked=V1 u){Uu)loss[v]-=extra[u*N+v];};Z3 Wi=L2(Xq,picked)Zr X2(Wi))Q0.Zn{"joint",Lm(Wi)});}}J5>assignment(Zi Ll>&w,Zc n,Za sign){Vb INF=Z9;Ll>u(n+1,0),v(n+1,0),minv(n+1);Z8>p(n+1,0),way(n+1,0);V9 used(n+1)Yt i=1;i<=n;i++){p[0]=i;Zc j0=0;fill(minv.Ym,minv.Ql,INF);fill(used.Ym,used.Ql,0);do{used[j0]=1;Zc i0=p[j0],j1=0;Za Va=INF;Vb*Q1=&w[Zs)(i0-1)*n]Yt j=1;j<=n;j++)if(!used[j]W1 W7=sign*Q1[j-1]-u[i0]-v[j]Zr W7<minv[j]){minv[j]=W7;way[j]=j0;Vp minv[j]<Va){Va=minv[j];j1=j;}}Xu<=n;j++)if(used[j]){u[p[j]]+=Va;v[j]-=Va;}Y6 minv[j]-=Va;j0=j1;}Y8 p[j0]!=0);do{Zc j1=way
[j0];p[j0]=p[j1];j0=j1;}Y8 j0);}Zd p;}J5>cycleCoverPath(Za&Qn Yb n=N+1;Vb FORBID=-1e7;Ll>w(Zs)n*n,FORBID)Ug a++)Zb Hs<N;b++Xa!canBeAdj(Qs Zf w[Zs)a*n+b]=wEdge(Qs;}Z6 v++Xa Vt==0)w[Zs)N*n+v]=0;if(Vr==Hl)w[Zs)v*n+N]=0;}Z3 p=assignment(w,n,-1);Z8>nxt(n)Yt j=1;j<=n;j++)nxt[p[j]-1]=j-1;Qn Qw Uk<n;a++)Qn+=w[Zs)a*n+nxt[a]];Z8>cyc(n,-1);Z3 label=[&](){fill(cyc.Ym,cyc.Ql,-1)Y9 c Qw s=0;s<n;s++)if(cyc[s]<0 Yb x=s;Y8 cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;}Zd c;}Y9 ncyc=label();Y8 ncyc>1 W1 Z4=-Z9;Zc ba=-1,bb=-1;Zb Uk<n;a++W1 wa=w[Zs)a*n+nxt[a]]Yt b=a+1;b<n;b++)if(cyc[a]!=cyc[b]W1 g=w[Zs)a*n+nxt[b]]+w[Zs)b*n+nxt[a]]-wa-w[Zs)b*n+nxt[b]]Zr g>Z4){Z4=g;ba=a;bb=b;}}}Qh(nxt[ba],nxt[bb]);ncyc=label();}Z8>path;Zb x=nxt[N];x!=N;x=nxt[x])path.Zn x);Zd path;}Yw Zq{Z8>p,Wh;Zg<ll>PO,PP;ll Xd=0,Gi=0,Ei=0;Za G=0,E=0,invQG=V6;Yr syncGE(){G=(Hw;invQG=(H1+G>=V6)?(V6/(H1+G)):2.0;}Yr Wq Qq&perm){p=perm;Wh.W2,0);PO.W2+1,0);PP.W2+1,0);W8(0,Hl);Xd=Vn;fullGEi(p,Gi,Ei);syncGE();}Yr W8(Zc a,Zc c){Y1=a;k<=c;k++){Wh[Km]=k;PO[W3=PO[k]+O[Km];PP[W3=PP[k]+H0[Km];}}Za F()J7 logq(G)-(Za)Xd*Xi-0.002*E Wu at(Zc k)J7(k<0||k>=N)?-1:Km;}};Yw Uh{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z7 Yr deltaBlock(Y0,Uh&m Xl=Ud;Zc pa=Uj(a-1),x1=Z5[a],xb=Z5[b-1],y1=Z5[b],yc=Z5[c],nc=Uj(c+1);Zk o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Ke+(n2&M)+(n3&M))-Jc o1&M)+(o2&M)+(o3&M))Hx)Lu);ll OA=Uw,PA=U0,OB=Yn[c+1]-Yn[b],PB=Yv[c+1]-Yv[b];Kl=OB*PA-OA*PB;}Wm precedenceBlock(La-b+1;if(lenA<=lenB){Wp)Zb y:K1[X1]Yb q=Yh[y]Zr q>=b&&q<=c)Yc}}Y6{Y1=b;k<=c;k++)Zb x:V4[X1]Yb q=Yh[x]Zr q>=a&&q<b)Yc}}Yx}Wm feasibleBlock(La-b+1;Wp)if(k+lenB>hi[X1])Yc Y1=b;k<=c;k++)if(k-lenA<lo[X1])Yc Zd Y3,m);}Z7 Yr applyBlock(Yg Yb*p=Jr+Un,x=J8-Un,y=Ud+1-J8,t Yp Zr x<y){Qm(t,p,Xb*x)Qt,p+x,Xb*y);Qm(p+y,t,Xb*x);}Y6{Qm(t,p+x,Xb*y)Qt+y,p,Xb*x);Qm(p,t,Xb*y);}s.W8(Un,Ud);}Z7 Yr deltaSwap(Y0,Uh&m Hu;Zc Jw],a=Uj(p1-1),b=Z5[p1+1],c=Z5[p2-1],d=Uj(p2+1);Zk o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Ke+(n2&M)+(n3&M)+(n4&M))-Jc o1&M)+(o2&M)+(o3&M)+(o4&M))Hx+(n4 Vx)Lu+(o4 Vx);ll OM=Yn[p2]-Yn[p1+1],PM=Yv[p2]-Yv[p1+1];Kl=(O[y]-O[x])*PM+O[y]*H0[x]+OM*H0[x]-O[x]*H0[y]-OM*H0[y];}Wm K5(J6 Hu,Jw]Yt z:K1[x]Yb q=Yh[z]Zr q>p1&&q<=p2)Yc}Zb z:V4[y]Yb q=Yh[z]Zr q>=p1&&q<p2)Yc}Yx}Wm L4(J6 Hu,Jw]Zr hi[x]<p2||lo[y]>p1)Yc Zd K5(Ka;}Z7 Yr applySwap(Yg){Qh(Z5[Un],Z5[Ud]);s.W8(Un,Ud);}Z7 Zc pickDist(X9 Xa N<=1)Zd 1;Zw r=Vc;Zk hi32=Kv(r W0,lo32=Kv r;Zc lim=(lo32<3435973837u)?Yz Hl,12):(Hl);Zd 1+Wo(((Zw)hi32*Kv lim)W0;}Ze Zg<Z8>>X8;J5>PREF,Jz;Vg res Yp,bid Yp,Xw Yp Yp,K6,bPrice,L5;Vh J0;Vg tax Yp Yp,toll;Ze ll prof Yp Yp;Vh lowP Yp,highP Yp;Yd slotPrices(){Yf Yb l=0,n=0;ll a Yp;Uf(u!=v Xa isAnc(Qk||Vr<=J9)++l;Vm!isAnc(v,u)&&Vt<Qj)a[n++]=Kn*H0[u]-O[u]*V0;}sort(a,a+n);ll*p=prof[u];p[l]=0;Yo<n;++k)p[l+W3=p[l+k]+a[k]Y9 x=lowP[u]=Xk l,J9),y=highP[u]=Yz l+n,Qj);ll base=*min_element(p+x,p+y+1)Yt k=x;k<=y;k++)Km-=base;}Ye Z6 v++Yb l=Xk lowP[u],lowP[v]-1),r=Yz highP[u],highP[v]-1)Zr l>r){tax[Wg=1e5;Zh}Z3 f=V1 k){Zd prof[u][k]+prof[v][W3;};Y8 l<r Yb m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Y6 r=m;}tax[Wg=Xi*f(l);}}Yd edgePrices(Za t){K6=.72;bPrice=.55;L5=.48;J0=4;Yq++u)Uu)Xw[Wg=canBeAdj(Qk?sv(Qk*t-Kx(Qk-toll*tax[Wg:-1e9;Zb pass=0;pass<J0;++pass){W5 W1 Z4=-1e6,V5=Z4;Xu<N;++j W1 q=pass%2?Xw[j][i]-res[j]:Xw[Kb-bid[j]Zr q>Z4)V5=Z4,Z4=q;Vm q>V5)V5=q;Vp V5<-10)V5=Z4<-10?0:Z4;Za&x=pass%2?bid[i]:res[i];x=.55*x+.45*(bPrice*
V5+(1-bPrice)*Z4);}}}Yd Jq{X8.W2,{})Ug++a H5&Q1=X8[a]Yt Hs<N;++b)if(canBeAdj(Qs)Q1.Zn b)Y9 Y2=Yz 24,Zc(Q1 Yk));partial_sort(Q1.Ym,Q1.Ym+Y2,Q1.Ql,V1 x,Zc y){Zd Xw[a][x]-K6*bid[x]>Xw[a][y]-K6*bid[y];});Q1.U7(Y2);}PREF.assign(Zs)N*24,0);Jz.W2,0)Ug++a){Jz[a]=Wo X8[a]Yk;copy(X8[a].Ym,X8[a].Ql,PREF.Ym+Zs)a*24);}}Yw LinkHistory{Zc Y5 Yp[16]Y9 Y2=0,slot=0;Yr save(Y0){W5)Y5[Uy]][slot]=Uj(i+1);slot=(slot+1)&15;Y2=Yz Y2+1,16);}};Ze LinkHistory Xm;Vh Uc Yp,Ur Yp;Vh trust Yp,active Yp,na;Vh rare,activeP;Vg conf,Q2;Yd updateCoalitions(Y0,X9 Xa N<4)Zd;Vg ev Yp,tmp Yp;Ya+1<N;++i Yb a=Uy],b=Uy+1];ev[i]=sv(Qs*Yl Ua(Qs Y9 freq=0;Xu<Je;j++)freq+=Xm.Y5[a][j]==b;trust[a]=freq;ev[i]+=conf*(Kh+40*Yl)*freq/16.;tmp[i]=ev[i];}na=0;trust[Z5.Hk]=0;Xu<N;j++)if(trust[j]<rare)active[na++]=j;Zc qidx=((Hl)*58)/100;J1(tmp,tmp+qidx,tmp+(Hl))Vo thr=tmp[qidx]Y9 Xx=0;W5 Xa i+1==N||ev[i]<thr||i-Xx+1>=16||!Zv(16)){Y1=Xx;k<=i;++k){Uc[X1]=i-k+1;Ur[X1]=k-Xx+1;}Xx=i+1;}}}Vh BADA Yp,Wv=0;Vg BESTV Yp;Yd refreshBad(Y0){Ze pair<Za,Zc>Wj Yp;Zc n=0;Yo+1<Ho Yb a=X1,b=Z5[W3 Vo v=sv(Qs*Yl Ua(Qs;Wj[n++]={v-Xk v,BESTV[a])-L5*bid[b],a};}Wv=Xk 1,Yz n,N/10));J1(Wj,Wj+Wv-1,Wj+n);Ya<Wv;++i)BADA[i]=Wj[i].V5;}Hg propose(Y0,X9,Uh&m,Z0 Zu=0){Zw r0=Vc;Zk b0=Kv(r0 W0,b1=Kv r0;if(N>=5&&b0<(Zu?3650722201u:2018634629u)Yb x=Wo(((Zw)b1*Kv N)W0,y;{V8 xb=Yh[BADA[((b1 H4)*Kv Wv)H4]],msk=-Wo((Wv!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}V8 px=Z5[x];Zi Zk cs=Yz Zu?Zu:24u,Kv Jz[px]);Zw r1=Vc Y9 prefDir=0;if(Zu&&Je>=4&&(r1 W0<1073741824u Ja=Xm.Y5[px][Zv(Je)H7 y=V2;}Vm!cs||Kv(r1 W0<687194767u)y=Wo(((Zw)Kv r1*Kv N)W0;Y6{Zk k1=1u+Kv(((Zw)Kv r1*cs)W0 Y9 entry=PREF[Zs)px*24+Zv(Wo k1)];y=Yh[entry&0xFFFF];prefDir=entry H4;Vp Kp Zw r2=Vc Y9 glim=(Zu||Kv(r2 W0<2576980378u)?Yz 6,N):N;Zc gap=1+Wo(((Zw)Kv r2*Kv glim)W0;Zi Yu lt=x<y;Yu sd=(r2&1ULL)!=0;if(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zr Zu&&((r2>>42)&7ULL)<3ULL Yb clen=sd?Uc[Z5[y]]:Ur[px];gap=clen Wu a1=sd?x+1:Xk 0,x-gap+1),b1p=sd?y:x+1,c1=sd?Yz Hl,y+gap-1):y-1;Zc b2=sd?Yz x,y+gap):Xk y+1,x-gap+1);X6=0;Un=lt?a1:y;J8=lt?b1p:b2;Ud=lt?c1:x;Wr;Yx}if(N>=3&&b1<1073741824u Yb p1=Zv(N),d=1+pickDist(Vd),p2=p1+d;if(p2>=N)Yc X6=1;Un=p1;Ud=p2;J8=-1;deltaSwap(Ka;Yx}Zk rl=Kv(Vc W0 Y9 Wt=1+(rl>=2362232013u)+(rl>=3435973837u)Zr rl>=3951369912u)Wt=4+Zv(5)Y9 d=pickDist(Vd),i=Zv(N);Zi Yu fw=(Vc&1ULL)!=0;X6=0;Un=fw?i:i-d;J8=fw?i+Wt:i;Ud=fw?i+Wt+d-1:i+Wt-1;if(Un<0||J8<=Un||Ud<J8||Ud>=N)Yc Wr;Yx}Wm four(Y0,X9,Uh&m,Zc Yy,Zc bias){Zw r=Vc Y9 x=Zv(N),y Zr(r&7)<2&&Wv)x=Yh[BADA[Zv(Wv)]]Y9 u=Z5[x]Zr(r&24)&&Jz[u])y=Yh[PREF[24*u+Zv(1+Zv(Yz 12,Jz[u])))]Vs];Vm(r&32)&&Je>=4 Ja=Kz Zv(Je)H7 y=V2;}Y6 y=Zv(N)Zr Kp Zc a=Yz x+1,y),c=Xk x+1,y)Y9 p=1+Zv(Yy),q=1+Zv(Yy)Zr(r&192)H3)p=Uc[Z5[y]],q=Ur[u]Zr((r>>12)&15)<(Z0)bias)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q;}Y6 b=a+p,d=c+q;if(a<0||b>=c||d>N)Yc X6=2;Un=a;J8=b;Ud=d-1;m.j=c;Z3 cross=Lt Yb x=Uj(i-1),y=Uj(j-1),v=Uj(i),w=Uj(j);Zk l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);Jb+=Jc t&Vi+(z&Vi)-Jc l&Vi+(h&Vi);Hy+(h Vx);};cross(a,c);cross(b,d);Kl=(Yn[d]-Yn[b])*(Yv[c]-Yv[a])-(Yv[d]-Yv[b])*(Yn[c]-Yn[a]);Yx}Wm fourPrec(Zi Jx;Wp)Zb v:K1[X1])if(V2>=b&&V2<d)Yc Y1=c;k<d;k++)Zb v:V4[X1])if(V2>=b&&V2<c)Yc Yx}Wm fourFeas(Zi Jx;Wp)if(k+d-b>hi[X1])Yc Y1=c;k<d;k++)if(k+a-c<lo[X1])Lj step=d-c-(b-a)Zr step)Y1=b;k<c;k++)if(k+step<lo[X1]||k+step>hi[X1])Yc Zd fourPrec(Ka;}Yd fourApply(Jx;Zc temp Yp;Z3 p=Jr;copy(p+a,p+b,temp);copy(p+c,p+d,Ht)Qt+a+(d-c),p+b,(c-b)*Xb);copy(temp,Ht,p+d-(
b-a));copy(Ht,Ht+(d-c),p+a);s.W8(a,d-1);}Wm Q3(J6){Zd X6==2?fourFeas(Ka:X6==0?feasibleBlock(Ka:L4(Ka;}Z7 Yr applyMove(Yg Xa X6==2)fourApply(Ka;Vm X6==0)applyBlock(Ka;Y6 applySwap(Ka;s.W6;}Li deltaF(J6,Zc phase,Za Zz=V6 Xa phase==0)Zd-(Za)Kl*Xi;Vb v=dlogqFast(s.G,Yl,(Za)Jb*0.001)-Zz*(Za)Kl*Xi-(Za)Jd*2e-6;Zd(H6+Kl>B&&Kl>0)?-Z9:v;}Vg estimateT0(Y0,X9,Zc phase W1 sum=0;Zc cnt Qw it=0;it<4000&&cnt<600;it++){Hv,phase)Zr d<0&&isfinite(d)){sum+=-d;cnt++;}}Zd cnt?(sum/cnt)/0.9:1e-6;}Ze Zq Ki;Vg Ui=-Z9;Yd Ys(Y0 Xa H6>B)Zd;Za f=s.F()Zr f>Ui){Ui=f;Ki=s;}}Yd budgetPhase(Zl,X9,Hi){Zq cheapest=s;Za T0=estimateT0(s,Vd,0),T=T0,U8=V6/T,Xx=Zo Zj long it=0;H6>B;it++Xa(it&255)H3 W1 t=Zo Lv/Xk 1e-9,Zy-Xx);T=T0*pow(1e-4,U2);U8=V6/T;}Hv,0)Zr d<0&&Qe>=fastAccept(d*U8)Zf if(!Q3(Ka Zf Vu Zr H6<cheapest.Xd)cheapest=s;}s=Lm(cheapest);}Yw Zp{Wf Zc Vl=1000000;Yu Q4=Zt Zc Ve=0,Y7 Yp={},D Yp,U9 Yp;alignas(32)X7 LOK[528],HIK[528],Xw[528];Yr adjust(Y0){Yo<Ho Yb&w=U9[X1];w=U1 w+(D[k]?2:-1),4,20);}Wq s);Yo<Ho)Y7[W3=Y7[k]+D[k];Ve=Y7[N];}Vh Xr(Zc v,Zc k){Zd Xk{0,Vt-k,k-Vr});}Yr refresh(Y0,Zc k Ja=X1;LOK[k]=Vt-k;HIK[k]=k-Vr;Xw[k]=U9[v];D[k]=Xw[k]*Xr(v,k);}Yr Wq Y0){Yo<Ho)Ln,k)Wu Vz(Zi Uh&m)J7 Ve?Y7[Ud+1]-Y7[Un]:0;}Hm Reject>Yu run(Zc Q5,Zc to,Zc sh,Zc&Xs,Reject&Wa)Zi{Zb j0=Q5;j0<=to;j0+=16 Yb mx=0,sum=0;if(j0+15<=to){Zb j=j0;j<j0+16;j++Yb Lw[j]+sh));mx=Xk mx,w);sum+=w*Xw[j];}}Y6{Zb j=j0;j<=to;j++Yb Lw[j]+sh));mx=Xk mx,w);sum+=w*Xw[j];}Vp mx>8)Yc Xs+=sum;if(Wa(Xs))Yc}Yx}Hm Reject>Zc Va(J6,Zc old,Reject Wa)Zi{if(Q4)Zd 0;V8 a=Un,b=J8,c=Ud;if(X6==2 Yb j=m.j,d=c+1,z=-old Zr!run(a,b-1,d-b,z,Wa)||!run(j,c,a-j,z,Wa)||!run(b,j-1,d-j-b+a,z,Wa))Zd Vl;Zd z;Vp X6 Yb Ue[c],u=Xr(x,c),v=Xr(y,a)Zr Xk Qk>8)Zd Vl;Zd Xw[a]*u+Xw[c]*v-D[a]-D[c]Wu Xs=-old Zr!run(a,b-1,c-b+1,Xs,Wa)||!run(b,c,a-b,Xs,Wa))Zd Vl;Zd Xs;}Yr L6(J6,Zc Xs Xa Q4)Zd;V8 was=Ve;Ve+=Xs;V8 a=Un,c=Ud;if(X6==1){Ln,a);Ln,c);}Y6 Y1=a;k<=c;++k)Ln,k)Zr Ve){Y1=was?a:0;k<=(was?c:Hl);++k)Y7[W3=Y7[k]+D[k]Zr was&&Xs)Y1=c+2;k<=N;k++)Y7[k]+=Xs;}}};Vg rent;Ze Vb blend=0.253,alive=1.29,valuePrice=1.16;Ze Vb drop=2.4;Yd rerank(Y0,Zc u Yb i=Ko,Y2=0;Za r=1./(Ux)Vo Wj[24],Vk=0.002+100.0*Yl;Zc*Q1=PREF.data()+24*u;Zb v:X8[u]Yb j=V2,p=Uj(j-1)Vo join=sv(Qk*Yl Ua(Qk,lost=sv(p,v)*Yl Ua(p,v)Y9 dv=Xf(v,i+(i<j)),du=Xf(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yn[j]-Yn[i+1],pm=Yv[j]-Yv[i+1];dCv=Kn*pm-V0*om;dCu=om*H0[u]-pm*O[u];}Y6{ll om1=Yn[i+1]-Yn[j+1],pm1=Yv[i+1]-Yv[j+1],om2=Yn[i]-Yn[j],pm2=Yv[i]-Yv[j];dCv=om1*V0-pm1*Kn;dCu=O[u]*pm2-H0[u]*om2;}Za penV=Vk*Yz 0.5,0.06*dv)+U1 0.65*Za(dCv)*Xi,-0.5*Vk,2.0*Vk)Vo penU=Vk*Yz 0.5,0.06*du)+U1 0.65*Za(dCu)*Xi,-0.5*Vk,2.0*Vk)Y9 entry=((penV<=penU?2:1)<<16)|v;Za forgone=p<0?0:lost-res[p]Vo Xq=join-rent*tax[Wg-L5*forgone-(1-L5)*bid[v]*K6-Yz penV,penU)-Vk*(0.25*abs(i-j)/N)Zr p>=0)Xq-=Q2*Vk*(trust[p]/16.0)Zr v==X8[u].Xy())Xq+=.35*Vk;Za z=join*r,reg=z-(bid[v]+res[u])*r,di=abs(i+1-j),fee=r*tax[Wg Vo pu=dCu*(r*Xi),pv=dCv*(r*Xi)Vo Le=U1 Yz pu+.1*du,pv+.1*dv),-1.,3.)Vo win=.29*Yz 8.,.2*Yz du,dv))-.74*Yz 1.,.2*du)-.54*Yz 1.,.2*dv)Vo Lf=1.9*z+3.02*reg-1.16*Xk 0.,reg)-1.18*forgone*r-1.37*Yz 1.,fee);Lf+=win-.4*Yz 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X8[u].Xy());Lf-=alive*(p>=0?trust[p]/16.:0.);Lf-=valuePrice*(.39*U1 pu,-1.,3.)+.25*U1 pv,-1.,3.)-.24*U1 Yz pu,pv),-1.,2.)+.71*Le+.51*U1 Le,0.,2.));Xq=(1.-blend)*Xq*(r*4.9)+blend*Lf-drop*(i+1==j)Y9 k=Y2++;Y8 k&&Wj[k-1]<Xq){Wj[k]=Wj[k-1];Q1[k]=Q1[k-1];--k;}Wj[k]=Xq;Q1[k]=entry;}}Vg initialExtraPrice
(Y0 W1 sum=0.0;Uu)sum+=abs(Za(Kn)*Yv[N]-Za(V0)*Yn[N])*Xi;Zd U1 0.003*N/(sum+0.1),0.45,4.0);}Vh tableQ Yp[32],slotsQ[25][32];Ze Zk Zm Yp Yp;Yd fillQ(Zc u,Z0 sh Yb cs=Yz sh,(Z0)Jz[u]);Ya<32;++i Yb h=slotsQ[cs][i];Lq[i]=cs?PREF[u*24+h]:u;}}Yd initQ(Z0 sh){Ya<=N;i++)Zm[i][N]=Zm[N][i]=0;Y1=1;k<=24;++k W1 prob=0,g=0;Zc j Qw i=1;i<=k;++i)g+=V6/i;Ya<k;++i){prob+=g/k;g-=V6/(i+1);Y8 j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Yq++u){fillQ(u,sh);Uu)Zm[Wg=(sr(Qk&Vi+((sr(Qk Vx<<19);}}Vh oldP=2,GAP=6,coalP=3;Wm quick(Y0,X9,Uh&m){Zw r=Vc Y9 u=Jc Zw(Zk(r))*N)W0 Zr Zc(r>>Kf(r H4 Vs)*na)H4];Vm(r&3)H3&&Wv)u=BADA[((r H4 Vs)*Wv)H4]Y9 x=Ko,e=Lq[(r>>35)&31]Y9 v=e Vs;if(Jc r>>47)&7)<oldP&&Je>=4){v=Kz((r>>56)*Je)>>8 H7 e=v Wu y=V2 Zr Kp Yu X0=x<y;Yu X3=((e H4)&&((r>>40)&3))?Yu(e Vx:Yu(r>>42&1)Y9 gap=1+Jc(r>>50 Vs)*GAP)>>14)Zr Jc r>>43)&7)<coalP)gap=X3?Uc[v]:Ur[u];{if(X3?(x+Zc(X0)<Vt-8||x+Zc(X0)>Vr+8):(y-Zc(X0)<J9-8||y-Zc(X0)>Qj+8))Yc}Zc z=X3?y+gap:x+1-gap;Zc a=Un=X0?Yz x+1,Xk 0,z)):y;Zc b=J8=X0?(X3?y:x+1):Yz x,Xk y+1,z))Y9 c=X0?Xk y,Yz N,z)):x+1;Ud=c-1;Zc i=a?Z5[a-1]:N,j=Z5[b-1],k=Z5[c-1],A=Z5[a],D=Z5[b],C=c==N?N:Z5[c];Zk g=Zm[i][D]+Zm[j][C]+Zm[k][A],h=Zm[i][A]+Zm[j][D]+Zm[k][C];Jb=Zc(g&Xo-Zc(h&Xo;Jd=Zc(g Jh-Zc(h Jh;Kl=(Yn[c]-Yn[b])*(U0)-(Yv[c]-Yv[b])*(Uw);Yx}Vh crossed Yp[6],xc Yp,scan;Vg term,Jj;Ze X7 Lg Yp Yp;Z7 Zc crossVal(Y0,Zc a,Zc c Qp=Z5[a-1],v=Z5[c-1],Ue[c];Zd Lg[u][y]+Lg[v][x]-Lg[u][x]-Lg[v][y];}Yd pairCuts(Y0,Zc u Yb a=Ko+1,n=0,k[6]Zr a<N)Zb z=0;z<Jz[u];z++Yb b=Yh[PREF[24*u+z]Vs]Y9 d=abs(b-a)Zr!b||d<2 X5 v=Z5[b-1],Ue[b]Y9 A=Xf(x,b)+Xf(y,a)Y9 B=Xf(u,b-1)+Xf(v,a-1)Y9 g=crossVal(s,Qs-Zc(term*28000*(Za(d)/N+.16*Yz 9,Yz A,B))))Zr n>=6&&g<=k[5]X5 t=Yz n,5);Y8 t&&k[t-1]<g)k[t]=k[t-1],Hp[t]=Hp[t-1],--t;k[t]=g;Hp[t]=y;n=Yz 6,n+1);}xc[u]=n;}Wm braid(H8,Zc Yy,Zc bias Qp=U4(N),x=Ko+1 Zr!xc[u]||x>=N)Lj y=Yh[Hp[U4(1+U4(xc[u]))]]Zr x>y)Qh(x,y)Zr!x||x+1>=y)Lj a=0,b=0,c=0,d=0;Za Z4=-1e99;Xu<scan;j++){Zw w=Kc Y9 i=1+Jc(w W0*Yy)W0 Y9 k=(w&15)<(Z0)bias?i:1+Jc(w>>8 Vs)*Yy)H4)Y9 A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zr!A||A<0||B>=C||D>=N X5 f=w&16?crossVal(s,A,C):crossVal(s,B,D);ll Xd=(Yn[D]-Yn[B])*(Yv[C]-Yv[A])-(Yv[D]-Yv[B])*(Yn[C]-Yn[A])Vo q=f-Xd*Jj;if(q>Z4)Z4=q,a=A,b=B,c=C,d=D,Kl=Xd;Vp!a)Yc X6=2;Un=a;J8=b;Ud=d-1;m.j=c;Z3 add=Lt Yb x=Uy-1],y=Z5[j-1],v=Uy],w=Z5[j];Zk l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);Jb+=Jc t&Vi+(z&Vi)-Jc l&Vi+(h&Vi);Hy+(h Vx);};add(a,c);add(b,d);Yx}Vg coins[4096];Vh multiK,nShift;Wm fan(H8,Za U8,Za Zz,Za slack,Za&Wk){Zw a=Kc,b=Kc Y9 u=Jc Zw(Zk(a))*N)W0 Zr Zc(a>>Kf(a H4 Vs)*na)H4];Vm!(a&3)&&Wv)u=BADA[((a H4 Vs)*Wv)H4]Y9 i=Ko+1,e=Lq[a>>35&31],v=e Vs;if(Zc(a>>46&7)<oldP&&Je>=4){v=Kz(a>>56)*Je>>8 H7 e=v Wu j=V2 Zr i==j||i-1==j)Yc Yu X3=e H4&&(a>>40&3)?Yu(e Vx:Yu(a>>42&1)Zr X3?Xf(v,i-(i>j))>8:Xf(u,j-(i<=j))>8)Lj x=i==N?N:Uy],y=!j?N:Z5[j-1];ll q=Yn[j]-Yn[i],p=Yv[j]-Yv[i]Vo P=Xi*Zz*p,Q=Xi*Zz*q;Zc gap=Zc(a>>43&7)<coalP?(X3?Uc[v]:Ur[u]):1+Jc(a>>50)*nShift)>>14)Y9 mn=i<j?(X3?j+1:0):j+1,mx=i<j?(X3?N:i-1):i-1;if(mn>mx)Lj k=X3?Yz mx,j+gap):Xk mn,i-gap);Zk l=Zm[Wg,h=Zm[u][x]+Zm[y][v];Vb Vk=Yl*Kh;Za th=1/U8,Z4=0;Zc kept=-1;Zb t=0;t<multiK;t++Yb w=k+(X3?t:-t)Zr w>mx||w<mn)w=X3?mn+t-1:mx-t+1;if(w<mn||w>mx)Xg Zc o=w?Z5[w-1]:N,d=w<N?Z5[w]:N;Zk ge=l+Zm[y][d]+Zm[o][x],old=h+Zm[o][d]Y9 dg=Zc(ge&Xo-Zc(old&Xo,dr=Zc(ge Jh-Zc(old Jh Vo Jk=coins[b&4095]*th;Za z=slack+dg*Vk-dr*2e-6-(Yn[w]-Yn Lr*P+(Yv[w]-Yv Lr*Q+Jk;if(z>Z4){Z4=z;Wk=Jk;kept=w;Jb=dg;Jd=dr;Xg}b>>=12;Vp kept<0)Yc k=
kept;Un=Yz{i,j,k});Ud=Xk{i,j,k})-1;J8=i+j+k-Un-Ud-1;Kl=(Yn[k]-Yn Lr*p-(Yv[k]-Yv Lr*q;Yx}Vh maxBlock,extendC;Hg lift(Yg,Zp&w,Za Jk,Uv,RNG&r Xl=Ud+1;Yu Xj=b-a<c-b;if(Yz b-a,c-b)>4||c-a<3)Yc Zw keep[8]={};Z3&Q1=Xj?Ly:Lx;Z3 add=V1 v H5*p=&Q1[Lc*v]Yt z=0;z<Lc;z++)keep[z]|=p[z];}Y9 l=Xj?b:a,h=Xj?c:b;Y1=Xj?a:b;k<(Xj?b:c);k++)add(X1)Y9 p Yp,t Yp,n=0,f=0;Yu spread=extendC&&U4(16)<extendC;Zc Kj=-1;Zb d=0;d<h-l;d++Yb k=Xj?l+d:h-d-1,x=X1;Yu force=keep[x>>6]>>(x&63)&1 Zr!force&&spread&&k==Kj){force=Hh add(x);Vp force Xa n>=maxBlock)Yc t[n++]=x;if(spread&&((Xj?Uc[x]:Ur[x])>1))Kj=k+(Xj?1:-1);}Y6 p[a+f++]=x;Vp!n||!f)Yc if(Xj){copy(Lo+a,Lo+b,p+a+f);copy(t,t+n,p+c-n);}Y6{L7(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);copy(Lo+b,Lo+c,p+a+n)Wu dg=0,de=0,Va=-w.Vz(m),u=Uj(a-1),v=u;ll po=Yn[a],dc Qw i=a;i<=c;i++Yb x=i==c?Uj(c):p[i],y=Uj(i);Zk j=sr(u,x),k=sr(v,y);dg+=Zc(j&Vi-Zc(k&Vi;de+=Zc(j Vx-Zc(k Vx;u=x;v=y;if(i==c)Xg Zc d=Xf(x,i)Zr d>8)Yc Va+=d*w.U9[x];dc+=(po-Yn[Yh[x]])*H0[x];po+=O[x];Vp H6+dc>B||dg*Kh*Yl-de*2e-6-Zz*dc*Xi+Jk<=Z1*Va)Yc copy(p+a,p+c,Lo+a);s.W8(a,c-1);H6+=dc;s.Gi+=dg;s.Ei+=de;s.syncGE();w.L6(s,m,Va);Yx}Vg shock[65536],therm,baseNoise;Vh lenG,keepG;Hg heatBath(H8,Za U8,Uv,Za&Wk Yb a=(Wv&&U4(4)H3)?(Yh[BADA[U4(Wv)]]+1)%N:U4(N)Y9 Wt=Yz N-a,U4(16)<keepG?Uc[Z5[a]]:1+U4(lenG))Y9 b=a+Wt,Ue[b-1],lo0=0,hi0=N-Wt;Zb i=a;i<b;i++Qp=Uy];lo0=Xk lo0,J9-i+a);hi0=Yz hi0,Qj-i+a)Yt v:V4[u])if(V2<a)lo0=Xk lo0,V2+1)Yt U6)if(V2>=b)hi0=Yz hi0,V2-Wt);Vp lo0>hi0)Lj l=Uj(a-1),h=Uj(b);Z3 Xq=Lt){Zk z=sr(i,j);Zd Zc(z&Vi*Yl*Kh-Zc(z Vx*2.e-6;}Vo K6=Zz*Xi*(U0),beta0=Zz*Xi*(Uw)Vo c0=Xq(l,x)+Xq(y,h)-Xq(l,h)-K6*Yn[a]+beta0*Yv[a];Z0 Vv=Kc Vs;Za T=therm/U8,ss=0;Zc Wh=-1;Za Z4=c0+T*baseNoise*shock[Kc Vs]-Yz 2.e-3,Z1*8)Yt k=lo0;k<=hi0+Wt;k++Xa(k>=a&&k<=b)||(k<a?k:k-Wt)<lo0||(k<a?k:k-Wt)>hi0 X5 i=Uj(k-1),j=Uj(k)Vo z=Xq(i,x)+Xq(y,j)-Xq(i,j)-K6*Yn[k]+beta0*Yv[k]Vo nx=shock[(Vv+k)Vs]*T;if(z+nx>Z4)Z4=z+nx,Wh=k,ss=nx;Vp Wh<0)Yc Un=Yz a,Wh);Ud=Xk b,Wh)-1;J8=Wh<a?a:b;Wr;Wk=Xk 0.,ss);Yx}Vh invK,invQ Yp[12],nr Yp;Yd Ji{Z6 v++Yb n=0;Za Qg[12];Ye{if(Xw[Wg<-1e6 Wn x=Xw[Wg-K6*res[u]Y9 t=Yz 11,n)Zr n==12&&x<=Qg[11]Zf Y8 t&&x>Qg[t-1])Qg[t]=Qg[t-1],invQ[v][t]=invQ[v][t-1],t--;Qg[t]=x;invQ[v][t]=u;n=Yz 12,n+1);}nr[v]=n;}}Vh layers;Vg L8,Lh,recovery;Vg weightR,limitR,pruneR,scal;Ze array<ll,3>oldKey[24];Vh Jl;Vh tick,timeoutR;Vg caution;Vh dead Yp Yp;Vh nextK,stepK;Z7 Yr turn(Ky,Zi Uh&m,Zc Xs Xa w.Q4){Vu;Zd Wu*p=Jr+Un,x=J8-Un,y=Ud+1-J8,t Yp Zr x<y){Qm(t,p,Xb*x)Qt,p+x,Xb*y);Qm(p+y,t,Xb*x);}Y6{Qm(t,p+x,Xb*y)Qt+y,p,Xb*x);Qm(p,t,Xb*y)Wu was=w.Ve;w.Ve+=Xs;ll o=Yn[Un],r=Yv[Un]Yt k=Un;k<=Ud;k++Ja=X1;Z3&z=data0[v];V2=k;Yn[W3=o+=z.o;Yv[W3=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Xw[k]=w.U9[v];w.D[k]=b*Xk 0,Xk l,h));Vp w.Ve Xa!was)fill(w.Y7+1,w.Y7+Un+1,0)Y9 Xx=w.Y7[Un]Yt k=Un;k<=Ud;k++)w.Y7[W3=Xx+=w.D[k]Zr!was)fill(w.Y7+Ud+2,w.Y7+N+1,Xx);Vm Xs)Y1=Ud+2;k<=N;k++)w.Y7[k]+=Xs;}s.W6;}Hg chainStep(Ky,Zi Uh&m,Za room,Uv,Zc J0 Yb old=w.Vz(m);oldKey[J0]={H6,s.Gi,s.Ei};Z3 no=[]Wo{Yc}Y9 v=w.Va(s,m,old,no)Zr v==w.Vl)Yc turn(s,w,m,v);room-=v*Z1;Zc cuts[3]={Un,Un+Ud+1-J8,Ud+1}Y9 g=-1;Za low=1e5;Y1:cuts)if(k&&k<N Yb x=Z5[k-1],y=X1 H9 Vo z=(e&Xo*Kh*Yl-.002*((e Jh*Kh)Zr z<low)g=k,low=z;Vp g>0 Qp=Z5[g-1],v=Z5[g]Y9 limit=Yz Jz[u],stepK)Y9 n=Yz invK,nr[v])Vo Z4=J0?-Lh:0.,remain=0;Za bound=J0?-Lh-limitR*scal:0.;Za ceiling=J0?pruneR*scal:0.;Uh more;Zc arg1=N,arg2=N;Zc Jm=limit+n;Zc trials=Jm?nextK:0;Zc z0=0,Wt
=1;Zc a0=Z5[g-1],b0=Z5[g];Zk old=Zm[a0][b0]Yt t=0;t<trials;t+=2 Yb z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;Zc i=g,j=g;if(z<limit)j=Yh[PREF[u*24+z]Vs];Y6 i=Yh[invQ[v][z-limit]]+1;Zc gap=Wt Zr++z0==Jm)z0=0,++Wt;if(i==j||i==j+1 X5 a=Yz i,j),b=Xk i,j)Y9 xi=i==g?a0:Uy-1],yi=i==g?b0:i==N?N:Uy],xj=j==g?a0:j?Z5[j-1]:N,yj=j==g?b0:Z5[j];Zk one=Zm[xi][yj],two=old+(i==g?Zm[xj][yj]:Zm[xi][yi]);ll po=Yn[i],pp=Yv[i],O2=Yn[j]-po,P2=Yv[j]-pp;Zc k0=i>j?Xk a+1,b-gap):Xk 0,a-gap),k1=i>j?Yz b-1,a+gap):Yz N,b+gap)Yt X3=0;X3<2;X3++Yb k=X3?k1:k0;if(k==a||k==b Zf Uh h;Zc L=h.a=Yz a,k),D=Xk b,k),C=h.b=a+b+k-L-D;h.c=D-1;if(L==Un&&D-1==Ud&&C==cuts[1]X5 xk=k?Z5[k-1]:N,yk=k<N?X1:N;Zk A=one+Zm[xj][yk]+Zm[xk][yi],Z=two+Zm[xk][yk];h.dGi=Zc(A&Xo-Zc(Z&Xo;h.dEi=Zc(A Jh-Zc(Z Jh;h.dC=(Yn[k]-po)*P2-(Yv[k]-pp)*O2;Za rem=room+h.dGi*Kh*Yl-Kr*h.dEi-h.dC*Zz*Xi;Zc d=w.Vz(h)Zr rem+Z1*d<=bound X5 p=w.Va(s,h,d,no)Zr p==w.Vl||rem<=Z1*p+bound Wn Qu=room+deltaF(s,h,1,Zz)Vo L9=Qu-Z1*p;if(L9<=bound Zf array<ll,3>Wj{H6+h.dC,s.Gi+h.dGi,s.Ei+h.dEi}Y9 ix=J0;Y8 ix<=Jl&&oldKey[ix]!=Wj)ix++Zr ix<=Jl Zf if(L9>0 Xa!Y3,h)Zf turn(s,w,h,p);Yx}{Z3 weak=V1 x,Zc y Xa x==N||y==N)Zd 0.;Za q=res[x]+bid[y]H9;Zd q-(e&Xo*Kh*Yl+.002*((e Jh*Kh);}Vo opt=Xk{weak(xi,yj),weak(xj,yk),weak(xk,yi)});L9+=Yz ceiling,weightR*opt)Zr L9<=Z4 X5 x=Z5[L],y=Z5[D-1]Zr tick-dead[x][y]<timeoutR)L9-=caution*scal;if(L9<=Z4||!Y3,h)Zf Z4=L9;more=h;remain=Qu;arg1=x;arg2=y;bound=Xk bound,Z4-ceiling);}}Vp more.b Xa chainStep(s,w,more,remain,Zz,Z1,J0-1))Yx dead[arg1][arg2]=tick;}}Uh inv;inv.a=Un;inv.c=Ud;inv.b=cuts[1];inv.dC=-Kl;inv.dGi=-Jb;inv.dEi=-Jd;turn(s,w,inv,-v);Yc}Yw Survival{Zc H2=0,n Yp,Xz Yp;Yr L6(Y0){++H2 Qf Qp=X1,v=Uj(k+1)Zr n[u]&&Xz[u]==v)n[u]++;Y6 n[u]=1,Xz[u]=v;}}Za strength Y4 J7 n[a]&&Xz[a]==b?Yz 1.,Za(n[a])/Xk H2,1)):0.;}}Wb;Yw Trellis{using U64=Zw;Wf Zc M=3841,H=8192,K=12288,J=4096;Yw Arc{K7 v,Kj;};Yw Front{Zc tail,Y5;Za score;};Yw Set{U64 Wj;Zc head;ll Wc;U64 sig;};Yw Map{Set Ww[M+1]Y9 Y2=0;Zc Q1[H]={};X7 Wx[4][J],Y5[4][M+1];Yr Wq){Y2=0;memset(Q1,0,sizeof(Q1));memset(Wx,0,sizeof Wx)Wu slot(U64 x){Z0 g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Y8 Q1[g]&&Ww[Q1[g]].Wj!=x)g=(g+1)&(H-1);Zd g Wu add(U64 x,U64 sig=0 Yb&i=Q1[slot(x)]Zr!i){i=++Y2;Ww[i]={x,-1,0,sig}Yt Hs<4;b++H5&w=Wx[b][(sig>>(b*12))&(J-1)];Y5[b][i]=w;w=i;}}Zd i;}}tables[2];Front line[2][K];Arc choice Yp[K];X7 p[M]Yp;U64 Wj[512],Ub[M],tag Yp,K8[M]Y9 n=0;Zc Wy=3840;Za Xx=0.283,Y5=Xx;Trellis(){RNG r(93979)Yt z=0;z<512;z++){Wj[z]=(Kc&~511ull)|z;if(z<505)tag[z]=Kc&~(U64(J-1)<<((z&3)*12));}}Yr save(Y0,Za U2 Xa U2<Y5||n>=Wy||n>=M-1)Zd;copy_n(Jr,N,p[n++]);Y5+=(.985-Xx)/Wy;}Yr solve(Zl,Za Qi,Zc Wd=0,Za Zz=1.){copy_n(Jr,N,p[n])Y9 r=n+1-Wd;Wz(Ub,r,0);Wz(K8,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->Wq);x->Ww[x->add(0)].head=0;u[0]={N,-1,0}Vo V7=Yl*Kh;Za Z4=Uq;Zc end=-1,idx=-1;Za Wk=0;Z3 w=[&]Y4{Zk h=Zm[a][b];Zd(h&Xo*V7-(h Jh*Kr;}Y9 by[M]Qf Xa!(k&3)&&Zo>Qi)Xg y->Wq)Yt j=0;j<r;j++Ja=p[j+Wd][k];Ub[j]^=Wj[v];K8[j]^=tag[v];by[j]=y->add(Ub[j],K8[j])Wu q=0;Zc ref=X1,Q2=k?Z5[k-1]:N;Wk+=w(Q2,ref)-Yn[k]*H0[ref]*Xi*Zz;Zb h=1;h<=x->Y2;h++){Set&Q5=x->Ww[h]Zr Q5.head<0 Zf Zb Hs<4;b++)Zb t=y->Wx[b][(Q5.sig>>(12*b))&(J-1)];t;t=y->Y5[b][t]){U64 Xs=Q5.Wj^y->Ww[t].Wj;Zc z=Xs&511 Zr(z&3)!=b||z>=N||Xs!=Wj[z]||lo[z]>k||hi[z]<k Wn Qu=-1e30;Zc arg Qw i=Q5.head;i>=0;i=u[i].Y5 W1 f=u[i].score+w(u[i].tail,z)Zr f>Qu)Qu=f,arg=i;}Qu-=Q5.Wc*H0[z]*Xi*Zz;Set&to=y->Ww[t];to.Wc=Q5.Wc+O[z]Zr q>=K Zf
choice[k][q]={(K7)z,(K7)arg};v[q]={z,to.head,Qu};to.head=q;if(t==by[r-1]Yb Xz=k+1<N?Z5[W3:N;Za f=Qu-Wk+w(z,Xz)-w(ref,Xz)Zr f>Z4)Z4=f,end=k,idx=q;}++q;}Vp!q)Xg Qh(Qk;Qh(x,y);Vp end<0)Zd;Z3 ans=Z5;Y1=end;k>=0;k--H5 a=choice[k][idx];idx=a.Kj;ans[k]=a.v;Vp X2(ans)&&scoreF(ans)>s.F()+Uq Xa fullCost(ans)<=B)s.Wq ans),Yi Vm Zz<2.5&&Zo<Qi)solve(s,Qi,Wd,Zz==1.?1.5:2.5);}}};Ze Trellis net;Yw Flow{Zw known Yp[8]={};X7 Kj Yp={},Le Yp={}Y9 periods=0;Za turn=1.,nov=1.,response=1.,switched=-1.;Yr observe(Y0,Za X4 Yb dif=0,add=0,dist=0 Qf Qp=X1,v=k==Hl?N:Z5[W3;Zw&Q1=known[u][v/64],h=Qc(v&63);dif+=v!=Kj[u];add+=!(Q1&h);Q1|=h;dist+=Yz 12,abs(Le[u]-k));Le[u]=k;Kj[u]=v;Vp++periods==1)Zd;Za z=dif+.03*N;turn+=.2*(Za(dif)/N-turn);nov+=.2*(add/z-nov)Vo movement=U1 dist/(9.*z)-(1.23-.46*X4),-.55,.55);response=exp(0.5625*movement)Vo detect=nov;if(switched<0&&X4<L8&&X4>=.18&&detect<0.07){switched=X4;L8=X4;}}}K2;Yw Pivot{Zc mode=1,extent=12,outer=5;Zc every=2048,bias=5;Za heat=.35,Xx=.28;Yw Option{ll Xd;Za Wj;Zc cut,L9,risk,Xs;};Yw List{Option a[16]Y9 n,edge;Yr put(Option q Yb j=n++;Y8 j&&a[j-1].Wj<q.Wj)a[j]=a[j-1],--j;a[j]=q;}};Yw Pick{Uh m;Zc mid=0,Xs=0;Za Xq=0,Wj=0;};Vg jitter(Za amp,Z0 seed,Zc u,W4 amp*shock[((seed^Z0(u*509+v))*0x9e3779b9u)H4];}Yu choose(Y0,Zi Zp&w,Zc h,Uv,Za Jk,Za scatter,Z0 seed,Pick&ans){List X0[41],Xj[41]Y9 sizes[2]={};Vb V7=Yl*Kh;Zi Yu clean=H1+s.G>=1.;V8 f=Z5[h-1],t=Z5[h];Z0 base=Zm[f][t]Yt X3=0;X3<2;X3++Yb n=X3?N-h:h;Z3 groups=X3?Xj:X0;Zb Q6=0;Q6<=Yz n-1,extent);Q6++Yb i=X3?h+Q6:h-Q6;Zc u=X3?Uy]:Uy-1]Zr Xf(u,h-1+X3)>8||(!Q6&&mode==2)Zf Z3&q=groups[sizes[X3]];q.n=0;q.edge=u Zr!Q6)q.put({0,0,h,0,0,0});Y6 Zb Wt=1;Wt<=Yz n-Q6,outer);Wt++Yb c=X3?i+Wt:i-Wt;Uh m;Un=X3?h:c;J8=i;Ud=(X3?c:h)-1 Zr!Y3,m))Xg Zc Xs=w.Va(s,m,w.Vz(m),[]Wo{Yc})Zr Xs==w.Vl X5 p=c?Z5[c-1]:N,d=c<N?Z5[c]:N;Z0 old=Zm[p][d]+Zm[Uy-1]][Uy]];Z0 Lf=X3?Zm[p][t]+Zm[Uy-1]][d]:Zm[p][Uy]]+Zm[f][d]Y9 g=Zc(Lf&Xo-Zc(old&Xo,r=Zc(Lf Jh-Zc(old Jh;ll money=(Yn[Ud+1]-Yn Lr*(Yv[i]-Yv[Un])-(Yv[Ud+1]-Yv Lr*(Yn[i]-Yn[Un]);q.put({money,g*V7-r*Kr-money*Zz*Xi-Xs*Z1,c,g,r,Xs});Vp q.n)++sizes[X3];}}Zb Uk<sizes[0];a++)Zb Hs<sizes[1];b++H5&x=X0[a];Z3&y=Xj[b]Y9 u=x.edge,v=y.edge Zr(u==f&&v==t)||(mode==3&&u!=f&&v!=t)Zf Z0 e=Zm[Wg Y9 g=Zc(e&Xo-Zc(base&Xo,r=Zc(e Jh-Zc(base Jh Vo center=g*V7-r*Kr+Jk;Za noise=jitter(scatter,seed,Qk Vo Qx-1.e-12;Ya<x.n;i++H5&l=x.a[i]Zr clean&&l.Wj+y.a[0].Wj<cutoff)Xg Xu<y.n;j++H5&z=y.a[j]Zr clean&&l.Wj+z.Wj<cutoff)Xg Uh m;Un=l.cut;Ud=z.cut-1;J8=Ko+1;m.j=V2;Jb=g+l.L9+z.L9;Jd=r+l.risk+z.risk;Kl=l.Xd+z.Xd;Zc Xs=l.Xs+z.Xs;Za d=Ul,1,Zz)-Z1*Xs;if(d+Jk<=0 Wn Ve=d+Jk+noise;if(Ve>ans.Wj)ans={m,h,Xs,d,Ve},Qx-1.e-12;}}}Zd ans.mid!=0;}Yd apply(Ky,Zi Pick&ans H5&m=ans.m;Zc h=ans.mid;Z3 b=Lo Zr J8<h)rotate(b+Un,b+J8,b+h)Zr m.j>h)rotate(b+h,b+m.j,b+Ud+1);s.W8(Un,Ud);s.W6;w.L6(s,m,ans.Xs);}Yu drive(Ky,RNG&r,Za U8,Uv Yb h=1+U4(Hl)Zr Wv&&U4(8)<bias)h=Yz Hl,Yh[BADA[U4(Wv)]]+1);Pick a;Z0 seed=Kc Zr!choose(s,w,h,Zz,Z1,coins[seed&4095]/U8,heat/U8,seed,a))Yc apply(s,w,a)Zr!w.Ve)Yi Yx}};Yd refreshValues(Y0){Zb Uk<N;++a){BESTV[a]=-1e9;Zb c:X8[a])BESTV[a]=Xk BESTV[a],sv(a,c)*Yl Ua(a,c)-L5*bid[c]);}}Yd mirror(Ky,Z0 Zu){mirrored=!mirrored;Qh(O,H0);Qh(V4,K1);Qh(Lx,Ly);L7(topo.Ym,topo.Ql);Uz Yb l=lo[i];lo[i]=Hl-hi[i];hi[i]=Hl-l;data0[i]={Zc(O Lr,Lz};Qh(res[i],bid Lr;xc[i]=0;Xu<i;j++){Qh(SR[i*N+j],SR[j*N+i]);Qh(Lg[Kb,Lg[j]Lr;Qh(tax[Kb,tax[j]Lr;Qh(Xw[Kb,Xw[j]Lr;Qh(dead[Kb,dead[j]Lr;}}Zb t=0;t<Je;t++Yb a Yp;Wz(a
,N,-1);Yf Ja=Kz t]Zr v>=0)a[v]=u;}Ye Kz t]=a[u];}Z3 flip=[&](Zq&x){L7(x.p.Ym,x.p.Ql);x.W8(0,Hl);};Qh(Uc,Ur)Zr Wb.H2){Survival tmp{};tmp.H2=Wb.H2;Wz(tmp.Xz,N,-1)Ug a++Yb b=Wb.Xz[a]Zr b>=0)tmp.Xz[b]=a,tmp.n[b]=Wb.n[a];}Wb=tmp;Vp K2.periods Yb old Yp;Wz(old,N,N)Ug a++){old[K2.Kj[a]]=a;K2.Le[a]=Hl-K2.Le[a];}copy_n(old,N,K2.Kj)Ug a++){K2.known[a][N/64]&=~(Qc(N%64))Yt Hs<a;b++H5&x=K2.known[a][b/64];Z3&y=K2.known[b][a/64]Zr((x>>(b%64))^(y>>(a%64)))&1)x^=Qc(b%64),y^=Qc(a%64);}}}flip(s);flip(Ki);w.Wq s)Qf)w.Y7[W3=w.Y7[k]+w.D[k];Ya<Lp;i++)L7(net.p[i],net.p[i]+N)Y9 lower Yp,upper Yp;Yf Yb a=J9,b=Qj Yt v:V4[u])a=Xk a,V2+1)Yt U6)b=Yz b,V2-1);lower[u]=a;upper[u]=b;}Vb local=.47,dis=.65,Xd=.72;Ye Uf(Xw[Wg>-100. Yb i=Ko,j=V2;Z3 penalty=V1 a,Zc k,Zc d Yb Wh=k-(d<k)Vo charge=Za((Yn[k]-Yn[d])*H0[a]-(Yv[k]-Yv[d])*O[a])*Xi;Zc gap=Xk 0,Xk lower[a]-Wh,Wh-upper[a]));Zd Xd*U1 charge,-.4*scal,2.*scal)+dis*scal*Yz 1.,.24*gap);}Vo fee=Yz penalty(u,j,i),penalty(v,i+1,j));Xw[Wg=sv(Qk*Yl-Kx(Qk-.075*tax[Wg-local*(fee+scal*.55*abs(i-j)/N);}Jq;initQ(Zu);Ji;Ju;}Wf Zc archEvery=32,archLen=5;Wf Za archStart=.29,archHeat=1.3;Hg arch(Ky,RNG&r,Za U8,Uv Qp=U4(N)Zr Wv&&U4(3)H3)u=BADA[U4(Wv)]Y9 v=Lq[U4(32)]Vs;if(U4(3)H3&&nr[u]){v=u;u=invQ[v][U4(Yz nr[v],5))]Wu b=Ko+1,c=V2 Zr b+2>c)Lj l=Yz b,1+U4(archLen)),q=Yz N-c,1+U4(archLen))Zr U4(2))l=Ur[u]Zr U4(2))q=Uc[v]Y9 a=b-l,d=c+q;if(a<0||d>N)Lj lo0=Xk{b+1,J9-4,Vt-5}),hi0=Yz{c-1,Qj+6,Vr+5})Zr hi0<lo0)Yc ll L=Uw,R=Yn[d]-Yn[c],P=U0,Q=Yv[d]-Yv[c]Y9 Ue[d-1],i=a?Z5[a-1]:N,j=d==N?N:Z5[d],f=Z5[b],t=Z5[c-1];Z0 add=Zm[i][f]+Zm[t][j]+Zm[Wg;Z0 sub=Zm[i][x]+Zm[u][f]+Zm[t][v]+Zm[y][j]Vo temp=archHeat/U8;Za Z4=0;Pivot::Pick ans;Zb h=lo0;h<=hi0;h++Yb k=Z5[h-1],z=Z5[h];Z0 A=add+Zm[k][x]+Zm[y][z],B0=sub+Zm[k][z];Uh m;Un=a;J8=b;m.j=c;Ud=d-1;Jb=Zc(A&Xo-Zc(B0&Xo;Jd=Zc(A Jh-Zc(B0 Jh;Kl=(Yn[h]-Yn[b])*P-(Yv[h]-Yv[b])*L+(Yv[c]-Yv[h])*R-(Yn[c]-Yn[h])*Q;Za credit=coins[Kc&4095]*temp;Za raw=Jb*Yl*Kh-Jd*2.e-6-Kl*Zz*Xi+credit;if(raw+Z1*w.Vz(m)<=Z4 Zf Uh p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;Z3 no=[]Wo{Yc}Y9 X0=w.Va(s,p,w.Vz(p),no)Zr X0==w.Vl X5 Xj=w.Va(s,p2,w.Vz(p2),no)Zr Xj==w.Vl Wn Xs=Ul,1,Zz)+credit-Z1*(X0+Xj)Zr Xs<=Z4||!Y3,p)||!Y3,p2)Zf Z4=Xs;ans={m,h,X0+Xj,Xs,Xs};Vp!ans.mid)Yc Pivot::apply(s,w,ans)Zr!w.Ve)Yi Yx}Yd anneal(Zl,X9,Hi,Za heat=V6,Za mu0=0.0 Xa heat>.5&&N>=50)edgePrices(V3 s.G));Vb curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;V8 mode=1,Yy=4,bias=6;Vb factor=2.09,initprice=0.71,pEnd=0.747;scan=2;term=.6;Za qq=1./L3;Jj=29000/(qq*100+.002);W5){xc[i]=0;Xu<N;++j)Lg[Kb=Zc(Jj*(qq*sv(i,j)-Kx(i,j)));}Jj*=Xi;Vb live=0.874,kept=1.4,rho=.27,K4=.05;Za ema=-1;Zc hist Yp;Uz)hist[Uy]]=Uj(i+1);V8 chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Za&d:shock W1 u=(Zv(1048576)+.5)/1048576.;d=-log(-log(u));}weightR=.9;limitR=.5;pruneR=.7;scal=Ux;layers=7;recovery=2.18;nextK=30;stepK=5;L8=.34;Vb grantW=0.76,gateW=1,radiusW=1.5;V8 freq=8;caution=.6;timeoutR=17;Vb lose=2.52;invK=stepK;if(invK&&N>=50)Ji Vo X4=0;Vb ramp=lose*1.875,pivot=.018;V8 liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Ya<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP=5;conf=1.5;Q2=.06;rent=.05;Zi Yu adapt=N>=20,Xt=heat>0.5;if(Xt){Je=Xm.slot=0;Wz(Uc,N,1);Wz(Ur,N,1);}Za Vk=0.001+38.0*Yz 0.01,Yl)Vo T0=adapt?Vk*(Xt?0.38:0.135):heat*estimateT0(s,Vd,1)Vo Tend=adapt?Vk*0.055:T0*1e-4;Za U8=V6/T0,adj=0.0;long Xz=0;Za Xx=Zo,invDur=V6/Xk 1e-9,Zy-Xx);Yi long U3=0,Vf
=0;Zp win;Zq peak;Za K9=-Z9;Zc arcs=0 Zj Zi Z3&Q1:K1)arcs+=Zc(Q1 Yk);Zi Z0 Zu=N<50?0u:(4*arcs<N?6:13);V8 fq=15-mode;if(Zu)initQ(Zu);Yu Ta=Hn&&H6<=B;if(Ta){Wz(win.U9,N,4);win.Wq s);win.Q4=Hh Ye if(J9||Qj!=Hl)win.Q4=Zt}Za control=V6;Zc Wl=0;Vb extra=(Hn)?initialExtraPrice(s):0.0;Za Z1=0.0,Zz=V6;Z3 Tb=[&](){Ta=false Zr!Qr)Zd;Z3 p=Qz(Z5)Zr X2(p)&&Vn<=B)s.Wq p);Y6 s=Ki;Qr=0;Yi}Vo nextMerge=.625;Za reflect=.45;Ze Pivot dual;RNG pivotRng(Vd.s^0xabb195c18ULL)Zj;;Vf++Xa(Vf&255)H3 W1 t=Zo;tick=1+timeoutR+Zc(Vf>>10)Lv*invDur;X4=U2;if(Ta&&U2>=reflect&&U2<.956&&!(Vf&16383)){reflect+=.25;mirror(s,win,Zu);K9=-1e20;Uz)hist[Uy]]=Uj(i+1);Vp Ta&&U2>=archStart&&!(Vf&(archEvery-1)))Xu<Xk 1,256/archEvery);j++)U3+=arch(s,win,Vd,U8,Zz,Z1)Zr Ta&&dual.mode&&U2>=dual.Xx&&U2<.982&&!(Vf&(dual.every-1))&&dual.drive(s,win,pivotRng,U8,Zz,Z1))++U3;if(Hn&&U2>=.08+Wb.H2*.15)Wb.L6(s)Zr Hn&&!(Vf&16383))K2.observe(s,U2)Zr Hn)net.save(s,U2)Zr Hn&&U2>=nextMerge&&U2<.975&&!Xc){nextMerge+=.085;Zq b=Ki;Za f=Ui;net.solve(b,Zy,Xk 0,Lp-960))Zr Ui>f+Uq&&Ui-s.F()+Z1*Qr>(Zz-1)*(Ki.Xd-H6)*Xi){s=Ki;if(Ta){Qr=0;win.Wq s);}}Vp N>=20&&(Vf&16383)H3 Xa!Vf||(Vf&Vi==0)Ju;Vp Zu Xa(Vf&8191)H3)updateCoalitions(s,Vd)Zr Xt&&(Vf&4095)H3 W1 f=s.F()Zr f>K9){peak=s;K9=f;Vp(Vf&Vi==0){Xm.save(peak);K9=-Z9;}Vp(Vf&511)H3 Qp=Jc Vf>>8)%N);rerank(s,u);rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,Zu);fillQ((u+1)%N,Zu);Vp Xt)Zz=V6+initprice*extra*Xk 0.0,V6-U2/pEnd);Vm mu0>0.0)Zz=V6+mu0*Xk 0.0,V6-1.2*U2);Vp Ta W1 u=U2/stopsoft;if(u>=V6)Tb();Y6{if(Vf&&!Qr)++Wl;if(Vf&&(Vf&8191)H3){control=U1 control*exp(.10*(CH*.18-Wl/32.0)),.04,4.0);Wl=0 Zr!win.Q4&&(Vf Vs)H3)win.adjust(s);}Z1=Vk*.075*.25*control*pow(2.0/.075,u*u);}Vp adapt&&Vf&&(Vf&8191)H3 W1 rate=(U3-Xz)/8192.0;Za decay=Zu&&Xt?fade:0.01;Za target=factor*(Zu?1.2:V6)*(Xt?0.019:0.003)*pow(decay,U2*(1+curve*(1-U2))*cooldown)Y9 changes=0;Uz Yb&h=hist[Uy]],v=Uj(i+1);changes+=h!=v;h=v;}Za goal=N*(1-exp(-kept*target*8192/N))Vo ratio=changes/(goal+.02)Zr Hn)ratio*=K2.response;if(ema<0)ema=ratio;ema+=(ratio-ema)*rho;Za step=U1-K4*log(.025+live*ema+(1-live)*rate/(target+1e-6)),-.06,.06);adj=U1 adj+step,-1.8,V6);Xz=U3;}U8=V6/(T0*pow(Tend/T0,U2)*exp(adj));}Lh=recovery/U8;Uh m;Za Wk=-1;if(Zu&&Vf%GRate==0 Xa!heatBath(Js,U8,Zz,Ta?Z1:0,Wk)Zf}Vm Zu&&(Vd.s>>60)<(Z0)mode Xa!((Vd.s&7)?braid(Js,Yy,bias):four(Js,Yy,bias))Zf}Vm Zu&&Jc Vd.s>>60))<mode+fq Xa Wo(Vd.s>>48&15)<chance Xa!fan(Js,U8,Zz,Z1*Yz 10,Qr),Wk)Zf}Vm!quick(Js)Zf}Vm!propose(Js,Zu)Wn d=Ul,1,Zz)Zr Ta Yb old=win.Vz(m)Vo Jk=Hz;Z3 rescue=[&](Za bump Xa X6||X4<pivot)Zd;Za grant=Jk*(lose+X4*X4*ramp)Zr X4>=L8+.01&&d+grant<=bump&&Jc Vd.s>>34)&15)<freq Xa d+grant+radiusW*scal<=bump)Zd;Z3 loss=[&]Y4{if(a<0||b>=N)Zd 0.;Zc Ue[b]H9;Zd res[x]+bid[y]-(e&Xo*Kh*Yl+(e Jh*Kr;}Vo opt=Xk{loss(Un-1,J8),loss(Ud,Un),loss(J8-1,Ud+1)});grant=gateW*grant+grantW*opt;Vp d+grant>bump&&Y3,m)){Jl=X4>=L8?layers:0;if(chainStep(s,win,m,d+Jk,Zz,Z1,Jl)){++U3 Zr!Qr)Yi}}}Zr d+Jk+Z1*old<=0){rescue(0);Zh}Z3 Wa=V1 x){Zd d+Jk<=Z1*x;}Y9 Xs=win.Va(s,m,old,Wa)Zr Xs==Zp::Vl||Wa(Xs)Zf if(!(X6==2?fourPrec(Ka:X6?K5(Ka:Y3,m))Xa!X6&&Zc(Vd.s>>50&15)<liftR&&lift(s,m,win,Jk,Zz,Z1,Vd)){U3++Zr!Qr)Yi}Zh Vp!X6)turn(s,win,m,Xs);Y6{Vu;win.L6(s,m,Xs);}}Y6{if(d<0&&d+(Hz)<=0 Zf if(!Q3(Ka Zf Vu;}U3++Zr!Qr&&(d>0||Ta||Zz!=V6)&&H6<=B)Yi}Tb();Yi Wv=0;}Ze uint16_t J2 Yp Yp;Vh Vq=0;Yd buildNetEdges(Xa!Lp){Vq=0;Zd;}W5)memset(J2[i],0,sizeof(uint16_t)*N)Yt r=0;r<Lp;++r){Zi X7*Q1=net
.p[r];Yo+1<Ho)J2[Q1[k]][Q1[W3]++;}Vq=Lp;}Li J3 Y4{if(a<0||b<0||a>=N||b>=N||!Vq)Zd 0.0;Zd Yz V6,Za(J2[a][b])/Vq);}Yd slide(Zl,Zc l,Zc n,Za Qi Xa n<2||Zo>=Qi||H1+s.G<=0.)Zd;Vg dp[2048][12];Vh use[2048];Ze ll Kg[2048]Y9 a[12],pre[12]={},Wh[12]={},all=(1<<n)-1;Za arc[12][12],ref=0.;Ya<n;i++Ja=a[i]=Z5[l+i]Yt x:Vw)if(Yh[x]>=l)pre[i]|=1<<(Yh[x]-l);Yo<n;k++)if(Vt<=l+k&&l+k<=Vr)Wh[k]|=1<<i;}Za inv=1./(H1+s.G);Ya<=n;i++)Xu<=n;j++Qp=i==n?Uj(l-1):a[i],v=j==n?Uj(l+n):a[j];arc[Kb=inv*sv(Qk-Kx(Qk;}Ya<n;i++)ref+=arc[i?i-1:n][i]-(Yn[l+i]-Yn[l])*H0[a[i]]*Xi;ref+=arc[n-1][n]Yt b=1;b<=all;b++)Kg[b]=Kg[b&(b-1)]+O[a[Yj(b)]];Ya<n;i++)dp[all][i]=arc[i][n]Yt m=all-1;m>=0;m--Yb Ub=Wh[Vj(m)]&~m;Zc ok=0;Za z[12];Y8 Ub Yb i=Yj(Ub);Ub&=Ub-1;if(pre[i]&~m Zf ok|=1<<i;z[i]=dp[m|1<<i][i]-Kg[m]*H0[a[i]]*Xi;}use[m]=ok;Zb b=m?m:1<<n;b;b&=b-1 Yb i=Yj(b)Vo r=-1e30;Zb w=ok;w;w&=w-1 Yb j=Yj(w);r=Xk r,z[j]+arc[Kb);}dp[m][i]=r;}Vp dp[0][n]<=ref+1e-13)Zd;Z3 p=Z5;Zc check=0;Yu expired=Zt Za f=s.F(),Z4=f;Z3 search=[&](Z3&&self,Zc m,Zc i,Za Va)->Yr{if(expired||Va+dp[m][i]<=Z4-f+1e-13)Zd Zr!(++check&255)&&Zo>Qi){expired=Hh Zd;Vp m==all Xa Vn<=B&&Ls>Z4+Uq)Z4=Ls,s.Wq p),Yi Zd;}Zb b=use[m];b;b&=b-1 Yb j=Yj(b);p[l+Vj(m)]=a[j];self(self,m|1<<j,j,Va+arc[Kb-Kg[m]*H0[a[j]]*Xi);}};search(search,0,n,-ref);}Yd sweep(Zl,Za Qi,Zc n){n=Yz n,N)Yt l=0;l<N&&Zo<Qi;l+=Xk 1,n/2)){slide(s,Yz l,N-n),n,Qi)Zr l+n>=N)Xg}}Yw Band{using U64=Zw;Yw Kk{U64 a,b;Kk operator&(Kk x)J7{a&x.a,b&x.b};}Kk operator|(Kk x)J7{a|x.a,b|x.b};}Yr mark(Zc k){(k<64?a:b)|=Qc(k&63);}Yr del(Zc k){(k<64?a:b)&=~(Qc(k&63))Wu Wx()J7 a?Xp(a):64+Xp(b)Wu pop(Xa a Yb i=Xp(a);a&=a-1;Zd i Wu i=Xp(b)+64;b&=b-1;Zd i;}Yu has(Zc k)J7((k<64?a:b)>>(k&63))&1 Wu Y2()J7 __builtin_popcountll(a)+__builtin_popcountll(b);}operator Yu()J7 a||b;}};Ze Kk Y7(Zc i){Zd{i<64?(Qc i)-1:Hj,i<=64?0ULL:(Qc(i-64))-1};}Wf Zc M=128,H=1<<16,W=1024,K=24;Yw Job{Zc at,to,early,late,Q5,Xz,Wt,Zy;ll o,p;Kk V4,pref;};Yw Line{Kk rem,due;Zc tm,Xz;Z0 hash;Za Xq;};Yw Ed{Za raw,f;Z0 code;Zc src;K7 J4;};Yw Back{K7 father,J4;}Y9 Yy=244,degree=15,Jm=112,cap=6;Za W9=1.;Za fee=0.188,noise=.044,alpha0=.24,disp=.12;Zc cutbin[W*(K+8)]Vo margin=.11,bins=126;Za noise0[4096]Vo wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Yp={}Y9 tries=5,land=2;Za breadth=1.04,capRange=.6,wide=1.4;Hr>select(Y0,X9 Yb n=Yz{N,126,Jm/2+Zv(Jm)})Zr Qe>=chance Yb Xx=Zv(N-n+1)Zr Zv(5)H3)Xx=Zv(2)?0:N-n;Wz(brk,N,1);Zd{Xx,Xx+n}Wu Y2=Yz land,(n+10)/11)Vo Ha=Ux,cash Yp,Qu Yp;Zc Ks Yp,center[2]Y9 X0=N,Xj Qw i=1;i<N;i++Yb a=Uy-1],b=Uy]Vo ev=sv(Qs*Yl-Kx(Qs;cash[i]=(ev-grip*(res[a]+bid[b]))/Ha+mix*(Vq?J3(Qs:Wb.strength(Qs);Ks[i-1]=i;}cash[0]=.5;Za g=1.e6;Zc Wx=Zv(N),V5=Zv(N)Yt r=0;r<tries;r++Yb i=1+Zv(Hl),a=Uy-1]Y9 num=Yz Jz[a],14)Zr!num X5 u=X8[a][Zv(num)]Y9 j=Ko Zr!j||abs(j-i)<n/6||abs(j-i)>capRange*N Wn b=cash[i]+cash[j]+(res[a]+bid[u]-sv(a,u)*Yl+Kx(a,u))/Ha;if(b<g)Wx=i,V5=j,g=b;}center[0]=Wx;center[1]=V5;Za fuzz=wobble*(.5+Qe)Vo w=wide*Yz N,Xk n,Zc(n*(1+Qe))))Yt i=1;i<N;++i Yb d=N;Xu<Y2;j++)d=Yz d,abs(i-center[j]))Vo z=(d*Y2-.42*n)/w;Za near=z;Qu[i]=near+breadth*cash[i]-fuzz*shock[Vc Vs];brk[i-1]=0;}J1(Ks,Ks+n-1,Ks+Hl,[&]Y4{Zd Qu[a]<Qu[b];});Yo<n-1;k++Yb i=Ks[k];X0=Yz i,X0);Xj=Xk i,Xj);brk[i-1]=1;}X0=Xk 0,X0-1);Xj=Yz N,Xj+1)Zr X0<n/6)X0=0;if(N-Xj<n/6)Xj=N;Zd{X0,Xj}Wu Hb=0,tab[H]={},loc[H],own Yp,Q7[M],Us;Z0 Wj[M]Vo Xq[M][M],share[M],Q2[M],V7,Ha;ll po[M],pp[M]Y9 pi[M];Job J4[M];Ed pool[W*(K+8)];Line Xy[W],after[W];Back route[M]
[W];Band(){RNG gen(212733)Zj Z3&x:Wj)x=gen.Y5();}Za w Y4 Zi{Zk e=Zm[a][b];Zd(e&Xo*V7-(e Jh*Kr;}Yr prepare(Y0,X9,Zc l,Zc r,Yu rev){Ha=Ux;V7=Yl*Kh;Zc m=0;Wz(own,N,-1)Yt i=l;i<r;Yb j=i+1;Y8 j<r&&!brk[j-1])++j;Job&z=J4[m++];z.at=i;z.to=j;i=j;}Us=m;if(rev)L7(J4,J4+m);po[0]=pp[0]=pi[0]=0;Ya<m;i++H5&z=J4[i]Y9 a=z.at,b=z.to;Zc low=0,K9=N;Wp Qp=X1;own[u]=i;low=Xk low,J9-k+a);K9=Yz K9,Qj-k+a);}z.Wt=b-a;z.early=rev?r-K9-z.Wt:low-l;z.late=rev?r-low-z.Wt:K9-l;z.o=Uw;z.p=U0 Zr rev)Qh(z.o,z.p);z.Q5=Z5[rev?b-1:a];z.Xz=Z5[rev?a:b-1];po[i+1]=po[i]+z.o;pp[i+1]=pp[i]+z.p;pi[i+1]=pi[i]+z.Wt;Q7[i]=i;}sort(Q7,Q7+m,Lt){Zd J4[i].late<J4[j].late;});Ya<m;i++)J4[Q7[i]].Zy=i;Zc Vz=l?Z5[l-1]:N,Y5=r<N?Z5[r]:N;J4[m].Xz=rev?Y5:Vz;J4[m].Q5=rev?Vz:Y5;Z3 arc=[&]Y4{Zd rev?w(b,a):w(Qs;}Yt Uk<=m;a++Qp=J4[a].Xz,b=a==m?0:a+1,v=J4[b].Q5;Za z=arc(Qk;Q2[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(rev?bid[u]-res[v]:res[u]-bid[v]))+alpha0*(rev?bid[u]:res[u]));}Ya<=m;i++){Job&d=J4[i];d.pref={};d.V4={}Zr i<m)Y1=d.at;k<d.to;k++Ja=X1 Yt a:(rev?K1[v]:Vw))if(own[a]>=0&&own[a]!=i)d.V4.mark(own[a]);}Za Qg[K]Y9 nn=0,ind[K]Y9 k=i==m?0:i+1;Xu<=m;j++W1 Va=arc(d.Xz,J4[j].Q5)-Q2[j]+share[j?j-1:m]-share[i];Xq[Kb=Va/Ha;if(Vq&&j!=m&&j!=i&&j!=k W1 ns=rev?J3(J4[j].Q5,d.Xz):J3(d.Xz,J4[j].Q5)Zr ns>0.01)Va+=0.12*Ha*ns;Vp j==m||j==i||j==k Wn z=Va-disp*Ha*(.014*abs(pi[k]-pi[j])+.2*Yz 4,Xk{0,J4[j].early-pi[k],pi[k]-J4[j].late})))Zr nn==degree&&Qg[nn-1]>=z X5 t=Yz nn,degree-1);Y8 t&&Qg[t-1]<z)Qg[t]=Qg[t-1],ind[t]=ind[t-1],--t;Qg[t]=z;ind[t]=j;nn=Yz nn+1,degree);}Xu<nn;j++)d.pref.mark(ind[j]);}}Yr scan(Zl,X9,Zc l,Zc r,Yu rev,Za Qi){prepare(s,Vd,l,r,rev)Y9 m=Us;Line*x=Xy,*y=after;x[0]={Y7(m),Y7(m),0,m,0,0}Y9 n=1,Z4=-1,ix=0;Za K9=1.e-12,low=-1.;Zc owner=0,id0=-1;Za ev=fee*Ha*(.4+1.2*Qe),eta=noise*Ha*1.7*Qe Vo inv=W9*Xi/Ha;ev/=Ha;eta/=Ha;Ya<4096;i++)noise0[i]=eta*shock[Vc Vs];Yo<m&&n;k++Xa!(k&3)&&Zo>Qi)Xg Zc num=0;Hb++Y9 counts[256]={}Vo floor=low-margin;Kk suffix={~Y7(k+1).a&Y7(m).a,~Y7(k+1).b&Y7(m).b}Yt j=0;j<n;j++H5&t=x[j];Kk a=t.rem;Zc w=Q7[t.due.Wx()],expires=J4[w].late,at=t.tm;if(expires<at X5 v=t.Xz;Kk heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Y9 gaps=heads.Y2();Kk Kt=(heads|J4[v].pref)&a;Zc base=heads.Wx()Zr base+1<m&&a.has(base+1))Kt.mark(base+1)Zr expires==at)Kt={},Kt.mark(w);Y8 Kt Yb i=Kt.pop();Z3&z=J4[i]Zr z.early>at||z.late<at||(i!=w&&expires<at+z.Wt)||(z.V4&a)X5 g=gaps+Zc(i&&a.has(i-1))+Zc(a.has(i+1))-1;if(g>cap Zf ll C=0;if(i!=base){Kk b=a&Y7(i);Y8 b Qp=b.Wx()Y9 e;if(u<64){U64 Ub=(~b.a)&(Hj<<u)Zr Ub){e=Xp(Ub);b.a&=(Hj<<e);}Y6{e=64;b.a=0;}}Y6{U64 Ub=(~b.b)&(Hj<<(u-64));e=64+Xp(Ub);b.b&=(Hj<<(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Za d=t.Xq+Xq[v][i]-C*inv;Kk tail=a;tail.del(i)Zr tail.a==suffix.a&&tail.b==suffix.b W1 Xd=d+Xq[i][W3 Zr Xd>K9)K9=Xd,Z4=k,owner=j,id0=i;}Z0 h=t.hash^Wj[i]Y9 b=(h+Wj[i]*13585u)H4;Za fit=d-ev*g+noise0[Vc&4095]Zr fit<floor&&n>Yy/2&&h!=0 X5 e;if(tab[b]==Hb&&pool[loc[b]].code==h&&pool[loc[b]].J4==i){e=loc[b]Zr d<=pool[e].raw Zf counts[cutbin[e]]--;}Y6 tab[b]=Hb,loc[b]=e=num++Y9 bin=84+Zc(U1(fit-low)*bins,-84.,171.));counts[bin]++;cutbin[e]=bin;pool[e]={d,fit,h,j,(K7)i};}}Zc cap=Yy,Hc=255;Y8 Hc>0&&cap>counts[Hc])cap-=counts[Hc--]Zr num>=Yy)low+=(Hc-84)/bins;Y6 low=Xk-2.5,low-.2);n Qw Uk<num&&n<Yy;a++Yb b=cutbin[a]Zr b<Hc||(b==Hc&&--cap<0)X5 j=n++;Z3&c=pool[a]Y9 i=c.J4;Z3&z=J4[i];Z3&t=y[j];t=x[c.src];route[k][j]={(K7)c.src,(K7)i};t.Xq=c.raw;t.rem.del(i);t.due.del
(z.Zy);t.tm+=z.Wt;t.Xz=i;t.hash=c.code;}Qh(x,y);Vp Z4>=0 Yb ids[M];ids[Z4]=id0;ix=owner;Y1=Z4-1;k>=0;k--H5 z=route[k][ix];ids[k]=z.J4;ix=z.father;}Z3 p=Z5;Zc a=rev?r-pi[Z4+1]:l;Yo<=Z4;k++H5&z=J4[ids[rev?Z4-k:k]]Yt j=z.at;j<z.to;j++)p[a++]=Z5[j];Vp!X2(p))Zd;if(Vn>B)W9=Yz 32.,W9*1.35);Y6{W9=Xk 1.,W9*.91)Zr Ls>s.F()+1.e-12)s.Wq p),Yi}}}Yr apply(Zl,X9,Za Qi){Y8 Zo<Qi H5[l,r]=select(s,Vd)Y9 a=r-l;Za f=Ui;scan(s,Vd,l,l+a,Zv(2),Qi)Zr Ui>f+Uq W1 t=Yz Qi,Zo+.0025)Yt x=l;x<r&&Zo<t;x+=5)slide(s,Yz N-10,x),10,t);}}}};Yd polish(Zl,Hi){Z8>firstSucc(N),lastPred(N);Yu Hd=Hh Y8 Hd&&Zo<Zy){Hd=Zt Zb Uk<N&&Zo<Zy;a++)Zb Wt=1;Wt<=4;Wt++)Zb dir=0;dir<2;dir++)Zb d=1;d<N;d++){Uh m;X6=0;if(dir==0){Un=a;J8=a+Wt;Ud=J8+d-1;}Y6{J8=a;Ud=a+Wt-1;Un=a-d;Vp Un<0||Ud>=N||J8>Ud)Xg Wr Zr Ul,1)>Uq&&Q3(Ka){Vu;Hd=Hh}Vp Zo>=Zy)Xg W5 Yb fs=N,lp=-1;Zb v:K1[Uy]])fs=Yz fs,V2)Yt u:V4[Uy]])lp=Xk lp,Ko);firstSucc[i]=fs;lastPred[i]=lp;}Zb Uk+2<N&&Zo<Zy;++a Yb x=Z5[a],cMax=Yz{Hl,hi[x],firstSucc[a]-1})Yt c=a+2;c<=cMax;++c Yb y=Z5[c]Zr lo[y]>a||lastPred[c]>=a Zf Uh m{};X6=1;Un=a;J8=-1;Ud=c;deltaSwap(Ka Zr Ul,1)>Uq&&L4(Ka){Vu;Hd=Hh Xg}}}}Yi}Yd considerRoute(Zq&Qa,Qq&Wi){Zq Qb;Qb.Wq Wi);Yu improves=Qa.Xd>B?Qb.Xd<Qa.Xd:Qb.Xd<=B&&Qb.F()>Qa.F()+Uq;if(improves&&X2(Wi)){Qa=Lm(Qb);Ys(Qa);}}Yd mergeChains(Zl,X9,Zc X0,Zc Xj,Za He){Yw Chain{Z8>jobs,required;Zg<ll>Wc{0};}Ut[2];Z8>color(N,-1),Qg(N,0)Y9 X3=0;V8 run=1+Zv(6)Yt k=X0;k<Xj;Yb Qi=Yz Xj,k+1+Zv(run))Zj;k<Qi;++k Ja=X1;Chain&c=Ut[X3];color[v]=X3;c Qd.Kw;Qg[v]=Zc(c Qd Yk);c.Wc.Zn c.Wc.Hk+Kn);}X3^=1;Vp Ut[1]Qd.Xe)Zd;Zb d=0;d<2;++d)Zb v:Ut[d]Qd Yb need Qw u:Vw)if(color[u]==1-d)need=Xk need,Qg[u]);Ut[d].required.Zn need);}V8 n0=Ut[0]Qd Yk,n1=Ut[1]Qd Yk,stride=2*(n1+1);Vb Xn=-1e100;Ll>dp((n0+1)*stride,Xn);Zg<Z0 char>Qo(dp Yk,0);V8 Vz=Uj(X0-1),after=Uj(Xj);Vb gainWeight=V3 s.G);Z3 arc=V1 u,W4 gainWeight*sv(Qk Ua(Qk;};dp[0]=dp[1]=0;Ya<=n0;++i)Xu<=n1;++j Yb Wd=i*stride+2*j,k=X0+i+j;if(dp[Wd]==Xn&&dp[Wd+1]==Xn X5 prev0=i?Ut[0]Qd[i-1]:Vz,prev1=j?Ut[1]Qd[j-1]:Vz;ll Kg=L0+Yn[X0]+Ut[0].Wc[i]+Ut[1].Wc[j]Yt d=0;d<2;++d Yb h=d?j:i,other=d?i:j;Zi Chain&c=Ut[d]Zr h==Zc(c Qd Yk)||c.required[h]>other X5 v=c Qd[h]Zr k<Vt||k>Vr Wn f0=dp[Wd]+arc(prev0,v),f1=dp[Wd+1]+arc(prev1,v)Y9 dest=d?Wd+3:Wd+stride;dp[Lk=Xk f0,f1)-He*Za(Kg*V0)/B;Qo[Lk=f1>f0;}}Zc i=n0,j=n1,off=i*stride+2*j;Zc d=dp[off+1]+arc(Ut[1]Qd.Hk,after)>dp[off]+arc(Ut[0]Qd.Hk,after);Z8>p=Z5;Y1=Xj-1;k>=X0;--k Yb Kj=Qo[i*stride+2*j+d];Km=d?Ut[1]Qd[--j]:Ut[0]Qd[--i];d=Kj;}Uo;}Yd Hf(Zl,X9,Zc Yy,Zc maxRun,Za He,Hi){Yw Unit{Zc begin,end,earliest,latest;ll Wc,Zz;};Zg<Unit>Us;Z8>owner(N)Ug Yb b=Yz N,a+1+Zv(maxRun));Unit u{a,b,0,N,Uw,U0}Yt h=a;h<b;++h Ja=Z5[h];owner[v]=Us Yk;u.earliest=Xk u.earliest,Vt-(h-a));u.latest=Yz u.latest,Vr-(h-a));}Us.Zn u);a=b;}V8 n=Us Yk;Yy=Yz Yy,n);V8 masks=1<<(Yy-1),Jm=2*Yy,Ww=masks*Jm;Vb Xn=-1e100;Z8>needed(n*Yy,0)Yt Xy=0;Xy<n;++Xy)Zb t=0;t<Yy&&Xy+t<n;++t){Zi Unit&u=Us[Xy+t]Yt h=u.begin;h<u.end;++h)Zb p:V4[Z5[h]]Yb idx=owner[p]Zr idx>=Xy&&idx!=Xy+t)needed[Xy*Yy+t]|=1<<(idx-Xy);}}Vb V7=V3 s.G);Ll>link(n*(4*Yy+1))Yt Uk<n;++a)Zb b=Xk 0,a-2*Yy);b<Yz n,a+2*Yy+1);++b Yb x=Z5[Us[a].end-1],y=Z5[Us[b].begin];link[a*(4*Yy+1)+2*Yy+b-a]=V7*sv(x,y)Ua(x,y);}Ll>dp(Ww,Xn),Y5(Ww);Zg<Z0 K7>back((n+1)*Ww);Z8>Y2(masks),advance(1<<Yy)Yt m=1;m<masks;++m)Y2[m]=Y2[m>>1]+(m&1)Yt m=1;m<(1<<Yy);++m)advance[m]=(m&1)?1+advance[m>>1]:0;dp[Yy-1]Qw Q8=0;Q8<n;++Q8 Xa(Q8&7)H3&&Jt;fill(Y5.Ym,Y5.Ql,Xn)Yt m=0;m<masks;++m Yb Xy
=Q8-Y2[m]Zr Xy<0||Xy>=n X5 Q9=m<<1;if(n-Xy<Yy&&(Q9>>(n-Xy))X5 Wh=Us[Xy].begin;ll Kg=L0+Yn[Wh]Yt Ub=Q9;Ub;Ub&=Ub-1){Zi Z3&u=Us[Xy+Yj(Ub)];Wh+=u.end-u.begin;Kg+=u.Wc Wu Jn=((1<<Yz Yy,n-Xy))-1)&~Q9 Zj;Jn;Jn&=Jn-1 Yb t=Yj(Jn),b=Xy+t Zr(needed[Xy*Yy+t]&~Q9)||Wh<Us[b].earliest||Wh>Us[b].latest X5 combined=Q9|(1<<t),Q6=advance[combined],dest=(combined>>(Q6+1))*Jm+Yy+t-Q6;Za Z4=Xn;Zc Q2 Qw z=0;z<Jm;++z W1 Qu=dp[m*Jm+z]Zr Qu==Xn X5 a=Xy+z-Yy;if(a>=0)Qu+=link[a*(4*Yy+1)+2*Yy+b-a]Zr Qu>Z4){Z4=Qu;Q2=m*Jm+z;}Vp Z4==Xn Zf Z4-=He*Za(Kg*Us[b].Zz)/B;if(Z4>Y5[Lk){Y5[Lk=Z4;back[(Q8+1)*Ww+Lk=Q2;}}}dp.Qh(Y5)Wu z=max_element(dp.Ym,dp.Ym+Jm)-dp.Ym Zr dp[z]==Xn)Zd;Z8>p(N)Y9 end=N;Zb Q8=n;Q8>0;--Q8 Yb Xy=Q8-Y2[z/Jm],idx=Xy+z%Jm-Yy;Zi Z3&u=Us[idx];end-=u.end-u.begin;copy(Lo+u.begin,Lo+u.end,p.Ym+end);z=back[Q8*Ww+z];}Uo;}Yd exactBudget(Zl Xa N>18||H6<=B)Zd;V8 Wy=1<<N;Zg<ll>Kg(Wy,L0),Z4(Wy,B+1);Zg<Z0 char>Qo(Wy);Z8>need(N,0);Uu)Zb p:Vw)Jf|=1<<p;Z4[0]Qw Vv=0;Vv<Wy;++Vv Xa Vv)Kg[Vv]=Kg[Vv&(Vv-1)]+O[Yj(Vv)]Zr Z4[Vv]>B X5 Wh=Vj(Vv)Yt X0=(Wy-1)^Vv;X0;X0&=X0-1 Ja=Yj(X0)Zr(Jf&~Vv)||Wh<Vt||Wh>Vr Zf ll Xd=Z4[Vv]+Kg[Vv]*Ws Y9 dest=Vv|(1<<v)Zr Xd<Z4[Lk){Z4[Lk=Xd;Qo[Lk=v;}}Vp Z4.Hk<=B){Z8>p(N)Y9 Vv=Wy-1;Y1=Hl;k>=0;--k){Km=Qo[Vv];Vv^=1<<Km;}s.Wq p);Yi}}Yd exactBitmaskDP(Zl,Hi Xa N<2||N>15||Jt;V8 Wy=1<<N;Zg<ll>Kg(Wy,L0)Yt m=1;m<Wy;++m)Kg[m]=Kg[m&(m-1)]+O[Yj(m)];Z8>need(N,0);Uu)Zb u:Vw)Jf|=1<<u;Z3 Jg>{Vb NEG=-1e100;Ll>dp(Zs)Wy*N,NEG);Zg<uint8_t>par(Zs)Wy*N,255)Vo cw=Zz*Xi;Uu)if(!Jf&&Vt==0)dp[Zs)(1<<v)*N+v]=-cw*(Za)(L0*Ws)Yt m=1;m<Wy;++m Xa(m&1023)H3&&Jt{}Y9 Wh=Vj(m)Zr Wh>=N Zf ll c=Kg[m];Vb*Q1=&dp[Zs)m*N]Yt Ub=((Wy-1)^m);Ub;Ub&=Ub-1 Ja=Yj(Ub)Zr(Jf&~m)||Wh<Vt||Wh>Vr Wn costTerm=cw*(Za)(c*Ws),Jy=NEG;Zc bestU=-1;Zb ub=m;ub;ub&=ub-1 Qp=Yj(ub)Vo Qu=Q1[u]Zr Qu<=-1e90 Wn nv=Qu+V7*sv(Qk Ua(Qk-costTerm;if(nv>Jy){Jy=nv;bestU=u;}Vp bestU>=0){Zx idx=Zs)(m|(1<<v))*N+v;if(Jy>dp[idx]){dp[idx]=Jy;par[idx]=(uint8_t)bestU;}}}}Zc bestLast=-1;Za bestVal=NEG;Uu W1 Qu=dp[Zs)(Wy-1)*N+v]Zr Qu>bestVal){bestVal=Qu;bestLast=v;}Vp bestLast<0)Zd{};Z8>p(N)Y9 m=Wy-1,W7=bestLast;Y1=Hl;k>=0;--k){Km=W7;Zc Kj=par[Zs)m*N+W7];m^=(1<<W7);W7=Kj;}Zd p;}Vo Zz=V6;Zb iter=0;iter<5&&Zo<Zy;++iter W1 V7=V3(Xc?s.G:Ki.G));Z3 p=Qy=Vn;Lb,0.5*(V6+Zz));}}Hg smallSearch(Zl,Hi){Z8>Wi(N),need(N);Uu)Zb u:Vw)Jf|=1<<u;Z0 visits=0;Yu stopped=Zt Z3 dfs=[&](Z3&&self,Zc k,Zc Vv,ll Kg,ll Xd,Za g,Za e)->Yr{if((++visits&4095)H3&&Zo>=Zy)stopped=Hh if(stopped||Xd>B)Zd;if(k==N W1 f=logq(g)-Za(Xd)/B-0.002*e;if(f>Ui){s.Wq Wi);Yi}Zd;}Uu)if(!(Vv&(1<<v))&&Vr<k)Zd;Uu Xa(Vv&(1<<v))||(Jf&~Vv)||Vt>k X5 Xz=k?Wi[k-1]:-1;Wi[k]=v;self(self,k+1,Vv|(1<<v),Kg+Kn,Xd+V0*Kg+POUT[v]*Kn,g+sv(Xz,v),e+rv(Xz,v));}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;}Yd exactWindowDP(Zl,Hi Xa N<=15||Jt;Zg<Z8>>C(N+1);Zg<ll>forcedO(N+1,L0)Y9 maxC=0;Yo<=Ho){Uu Xa Vr<k)forcedO[k]+=Kn;Vm Vt<k&&Vr>=k)C[k].Kw;}maxC=Xk maxC,Wo C[k]Yk)Zr maxC>20)Zd;}Zg<Z8>>bitOf(N+1,Z8>(N,-1));Yo<=Ho)Zb Hs<Wo C[k]Yk;++b)Hq[C[k][b]]=b;Z3 Jg>{Yw St{Zk Vv;X7 Xz;Za Qu;Zc Qo;};Zg<Zg<pair<X7,X7>>>K8(N+1);Zg<Zg<St>>lay(2);lay[0].Zn{0u,-1,0.0,-1});constexpr Zc HSIZE=1<<20,MAX_ST=24000;Zg<Zw>hkey(HSIZE,Hj);Z8>hval(HSIZE,-1),touched;touched.reserve(16384);Yo<Ho Xa(k&7)H3&&Jt{}Y9 mustBitMask=0,Jo=-1;Z8>elig;Uu)if(Vt<=k&&Vr>=k){elig.Kw Zr Vr==k Xa Hq[v]>=0)mustBitMask|=1<<Hq[v];Y6 Jo=v;}}Zc szK=Wo C[k]Yk,nextBit[22]Yt Hs<szK;++b)nextBit[b]=bitOf[W3[C[k][b]];Yw EI{Zc v,ob,nb;Zk preq;};Zg<EI>einf;Zb v:elig){Yu blk=Zt Zk preq Qw u
:Vw Xa Qj<k X5 bu=Hq[u]Zr bu>=0)preq|=1u<<bu;Y6{blk=Hh Xg}Vp!blk)einf.Zn{v,Hq[v],bitOf[W3[v],preq});}Z3&curL=lay[k&1];Z3&Jp=lay[!(k&1)];Jp.clear()Yt Wh:touched){hkey[Wh]=Hj;hval[Wh]=-1;}touched.clear()Yt si=0;si<Wo curL Yk;++si Xa!(si&1023)&&Zo>Zy)Zd{};Zi St&st=curL[si];Zk missM=Kv mustBitMask&~st.Vv;Zc nMiss=Vj(missM)+(Jo>=0?1:0)Zr nMiss>1 Zf ll Kg=forcedO[k];Zk mm=st.Vv,proj=0;Y8 mm Yb b=Yj(mm);mm&=mm-1;Kg+=O[C[k][b]]Y9 nb=nextBit[b]Zr nb>=0)proj|=1u<<nb;}for(Zi Z3&ei:einf Ja=ei.v;if(ei.ob>=0&&((st.Vv>>ei.ob)&1u)Zf if(nMiss==1 Xa Jo>=0 Xa v!=Jo Zf}Vm ei.ob<0||!((missM>>ei.ob)&1u)Zf Vp(ei.preq&~st.Vv)!=0 Zf Zk nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Vo lk=st.Xz>=0?(V7*sv(st.Xz,v)Ua(st.Xz,v)):0.0;Za nv=st.Qu+lk-Zz*Za(Kg*Ws)*Xi;Zw Wj=((Zw)nm<<10)|(Zw)(v+1)Y9 h=Jc Wj*0x9e3779b97f4a7c15ULL)>>(64-20));Y8 hkey[h]!=Hj&&hkey[h]!=Wj)h=(h+1)&(HSIZE-1)Zr hkey[h]==Hj){hkey[h]=Wj;hval[h]=Wo Jp Yk;touched.Zn h);Jp.Zn{nm,(X7)v,nv,si});}Y6{Zc ix=hval[h]Zr nv>Jp[ix].Qu){Jp[ix].Qu=nv;Jp[ix].Qo=si;}}}Vp Jp.Xe)Zd{}Zr Jp Yk>MAX_ST){J1(Jp.Ym,Jp.Ym+MAX_ST,Jp.Ql,[](Zi St&a,Zi St&b){Zd a.Qu>b.Qu;});Jp.U7(MAX_ST);}K8[W3.reserve(Jp Yk)Zj Z3&v:Jp)K8[W3.emplace_back(v.Xz,v.Qo);}Z3&fin=lay[N&1]Zr fin.Xe)Zd{}Y9 bi Qw i=1;i<Wo fin Yk;++i)if(fin[i].Qu>fin[bi].Qu)bi=i;Z8>ord(N)Y9 ci=bi;Y1=N;k>=1;--k){ord[k-1]=K8[k][ci].Wx;ci=K8[k][ci].V5;}Zd ord;}Vo Zz=V6;Zb it=0;it<5&&Zo<Zy;++it W1 V7=V3(Xc?s.G:Ki.G));Z3 p=Qy=Vn Vo prevBest=Ui;Lb,0.5*(V6+Zz));Vm it>=1&&fabs(Ui-prevBest)<Uq)Xg}}Zc main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Vb TL=atof(envs("ROUTE_TL","4.75"));RNG Vd(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);readAll();N=Wo Xv;L0=Xv;B=Xv;Qv.U7(N);O.U7(N);H0.U7(N);POUT.U7(N);H1=0;Uz){Qv[i]=readReal();O[i]=Xv;H0[i]=Xv;POUT[i]=Xv;H1+=Qv[i];anchorCost+=H0[i]*L0+O[i]*POUT[i];}SR.assign(Zs)N*N,0)Kd<Zs)N*N;i++)SR[i]=Yz readMilli(),100000u)Kd<Zs)N*N;i++)SR[i]|=Yz readMilli(),1000u)<<17;Zc M=Wo Xv;K1.W2,{});V4.W2,{})Yt e=0;e<M;e++Qp=Wo Xv-1,v=Wo Xv-1;K1[u].Kw;Vw.Zn u);}lo.U7(N);hi.U7(N);Uz){lo[i]=Wo Xv-1;hi[i]=Wo Xv-1;}U=H1+100.0*(Hl);Xi=V6/(Za)B;propagateWindows();Uz)data0[i]={Zc(O Lr,Lz}Vo maxRowS Qw Uk<N;a++W1 m Qw Hs<N;b++)m=Xk m,sv(Qs);maxRowS+=m;}L3=Xk V6,H1+0.7*maxRowS);toll=.15;slotPrices();edgePrices(V6/L3);Jq;Zg<pair<string,Z8>>>Q0;Z8>edf=Ku[](Zc,W4 Vy(v);})Zr edf.Xe||!X2(edf)){V9 none(N,0);edf.clear();edfFrom(none,0,&edf);}Q0.Zn{"edf",edf})Zr N>1)Q0.Zn{"sidney",Qz(sidneyOrder(Yz TL*0.14,Zo+0.55)))})Zr N>1)Q0.Zn{"nn",Ku[](Zc Xz,W4 Xz<0?1e-9*Vy(v):wEdge(Xz,v);})})Vo Qn=0;if(N>1&&N<=600)Q0.Zn{"cc",Qz(cycleCoverPath(Qn))})Zr N>10)jointSeeds(Q0,Vd,TL*0.13);Zq W7;Yu have=Zt Za bestSeedF=-Z9;ll We=numeric_limits<ll>::Xk)Zj Z3&[name,p]:Q0 Xa!X2(p)Zf ll c=Vn Vo f=Ls;Yu better=!have||(c<=B&&(We>B||f>bestSeedF))||(c>B&&We>B&&c<We)Zr better){W7.Wq p);have=Hh bestSeedF=f;We=c;}Vp!have Xa!X2(edf))Zd 1;W7.Wq edf);}Ys(W7);Yu exact=N<=10&&smallSearch(W7,TL*0.8)Zr N>=2&&!exact){exactBudget(W7)Zr N<=15)exactBitmaskDP(W7,Yz TL*0.30,Zo+0.6));Y6 exactWindowDP(W7,Yz TL*0.25,Zo+0.45))Zr W7.Xd>B){Hf(W7,Vd,7,1,1e10,TL*0.2)Yt pass=0;pass<8&&W7.Xd>B&&Zo<TL*0.18;++pass)mergeChains(W7,Vd,0,N,1e6)Yt restart=0;W7.Xd>B&&Zo<TL*0.96;++restart){Zq attempt=W7;if(restart%3==1){Zi Z3&p=Q0[Zv(Q0 Yk)].V5;if(X2(p))attempt.Wq p);}budgetPhase(attempt,Vd,Yz TL*0.96,Zo+TL*0.065))Zr attempt.Xd<W7.Xd)W7=Lm(attempt)Zr W7.Xd>B)Hf(W7,Vd,7,1+Zv(5),1e10,
TL*0.96);}}Ys(W7);{Zc mobility=0;W5)mobility+=hi[i]-lo[i]Vo cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;anneal(W7,Vd,TL*(N<50?.962:cutoff),.7);W7=Xc?W7:Ki;if(N>=50&&!Xc W1 tm=Zo Zr Lp)net.solve(W7,Yz TL*.945,tm+TL*0.05));buildNetEdges()Vo preBF=Ui;Ze Band w;w.apply(W7,Vd,TL*.98)Zr Lp&&Ui>preBF+Uq&&Zo<TL*.990){W7=Ki;net.solve(W7,Yz TL*.992,Zo+TL*0.015),Xk 0,Lp-960));}}}Zq s=Xc?W7:Ki Zr!Xc)sweep(s,TL*.991,10);polish(s,TL*0.994)Zr!Xc&&Zo<TL){s=Ki;polish(s,TL);}}Qq&out=Xc?W7.p:Ki.p;string buf Qf){buf+=to_string(out[mirrored?Hl-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;}
