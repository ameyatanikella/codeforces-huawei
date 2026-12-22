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
#define Zi ;for(
#define Zj uint32_t
#define Zk State&s
#define Zl junction
#define Zm push_back(
#define Zn WindowPenalty
#define Zo State
#define Zp ;if(
#define Zq (size_t
#define Zr elapsed()
#define Zs false;
#define Zt shortlist
#define Zu rng.range
#define Zv uint64_t
#define Zw size_t
#define Zx deadline
#define Zy unsigned
#define Zz pressure
#define Z0 price
#define Z1 best
#define Z2 s.p
#define Z3 range
#define Z4 auto
#define Z5 v=0;v<N;
#define Z6 Ze inline
#define Z7 Zg<Zc
#define Z8 numeric_limits<Za>::infinity()
#define Z9 Zb i=0;i
#define Ya ){Zc
#define Yb Zd Zs
#define Yc Ze void
#define Yd Zb u=0;u<N;u++)
#define Ye Zb u=0;u<N;u++
#define Yf Zk,Zh Move&m
#define Yg Zb u=0;u<N;
#define Yh s.pos
#define Yi s.invQG
#define Yj [505]
#define Yk Zb k=0;k
#define Yl .size()
#define Ym begin()
#define Yn recent
#define Yo s.PO
#define Yp next
#define Yq void
#define Yr offerBest(s)
#define Ys Zd true;
#define Yt count
#define Yu struct
#define Yv bool
#define Yw Zh Zk
#define Yx s.PP
#define Yy offerBest
#define Yz ;Zb
#define Y0 width
#define Y1 else
#define Y2 while(
#define Y3 min(
#define Y4 precedenceBlock(s
#define Y5 (Zc a,Zc b)
#define Y6 ){if(
#define Y7 prefix
#define Y8 sizeof(Zc)
#define Y9 ;Zc
#define Xa weight
#define Xb cost
#define Xc distance
#define Xd IN[IP]>='0'&&IN[IP]<='9')
#define Xe right
#define Xf break;
#define Xg Zb j=0;j
#define Xh Ya a=m.a,b=m.b,c
#define Xi max(
#define Xj impossible
#define Xk 524287)
#define Xl INV_B
#define Xm __builtin_ctzll
#define Xn value
#define Xo diff
#define Xp fraction
#define Xq mainPass
#define Xr empty()
#define Xs __builtin_ctz
#define Xt readInt()
#define Xu )Zf Zc
#define Xv second
#define Xw side
#define Xx m.type
#define Xy start
#define Xz front
#define X0 last
#define X1 left
#define X2 Z2[k]
#define X3 validOrder
#define X4 int16_t
#define X5 preferred
#define X6 forbidden
#define X7 RNG&rng
#define X8 Zh Za
#define X9 rng.Yp()
#define Va rng
#define Vb total
#define Vc iters
#define Vd Ze Zc
#define Ve }if(
#define Vf Y1 if(
#define Vg 131071)
#define Vh scale
#define Vi Ze Za
#define Vj ;Za
#define Vk delta
#define Vl netEdgeTotal
#define Vm hi[v]
#define Vn [&](Zc
#define Vo &65535
#define Vp applyMove(s,m)
#define Vq mask
#define Vr >>17)
#define Vs smithRatio
#define Vt before
#define Vu lo[v]
#define Vv PIN[v]
#define Vw Z9<N;i++
#define Vx Zb Z5
#define Vy Yh[v]
#define Vz pred[v]
#define V0 Zh Zc
#define V1 Zg<char>
#define V2 -0.002*rv
#define V3 pred
#define V4 coalFwd
#define V5 Zb k
#define V6 constexpr Zc
#define V7 m.c
#define V8 x=Z2[a],y=Z2
#define V9 costPrice
#define Ua m.a
#define Ub Yz a=0;a<N;
#define Uc ;v=Yn.Yp[u][id]Zp v
#define Ud Move
#define Ue )Zf Za
#define Uf s.at
#define Ug Z2[i
#define Uh a=0;a
#define Ui deltaF(s,m
#define Uj (IN[IP++]-'0')
#define Uk 1.0
#define Ul frac
#define Um clamp(
#define Un dGi;s.Ei+=m.dEi;s.syncGE(
#define Uo coalBwd
#define Up slope
#define Uq units
#define Ur chain
#define Us solveLinear
#define Ut Za Z0,Za Zz
#define Uu Yo[b]-Yo[a]
#define Uv .001+38*Y3.01,Yi)
#define Uw prepareIncoming()
#define Ux Yx[b]-Yx[a]
#define Uy fullCost(p)
#define Uz prevDepth
#define U0 accepted
#define U1 makeCandidates()
#define U2 r.Z3
#define U3 IN[IP]==
#define U4 BEST.p.Xr
#define U5 v:succ[u]
#define U6 Z9<N;++i
#define U7 Vx v++)if(rem[v]
#define U8 resize
#define U9 bits
#define Wa BEST_F
#define Wb invT
#define Wc freeAll
#define Wd multiplier
#define We reject
#define Wf memory0
#define Wg tokens
#define Wh offset
#define Wi fill_n
#define Wj bestSeedCost
#define Wk ;}Zc
#define Wl u][v]
#define Wm 1e-12
#define Wn order
#define Wo depth
#define Wp key
#define Wq carry
#define Wr feasibleSamples
#define Ws Z6 Yv
#define Wt (Zc)
#define Wu V5=a;k<b;k++
#define Wv deltaBlock(s,m)
#define Ww Vv+O[v]*POUT[v]
#define Wx len
#define Wy gap
#define Wz }template<class
#define W0 pos
#define W1 BADN
#define W2 cells
#define W3 first
#define W4 size
#define W5 init(
#define W6 >>32)
#define W7 assign(N
#define W8 Yn.Yt
#define W9 Zn::Xc
#define Qa k+1]
#define Qb s,m)
#define Qc Zc v){Zd
#define Qd i][j]
#define Qe Xb+=m.dC;s.Gi+=m.Un)
#define Qf cur
#define Qg rebuild
#define Qh incumbent
#define Qi candidate
#define Qj 1ULL<<
#define Qk .jobs
#define Ql ){Za
#define Qm Va.uni()
#define Qn Z2.data()
#define Qo ;Yk<N;k++
#define Qp rank
#define Qq row
#define Qr swap
#define Qs prev
#define Qt hi[u]
#define Qu considerRoute
#define Qw end()
#define Qx a,b)
#define Qy Uk/Xi Uk,Qsum
#define Qz memcpy
#define Q0 coverBound
#define Q1 win
#define Q2 val
#define Q3 parent
#define Q4 __builtin_popcount
#define Q5 Ya u
#define Q6 Zh Z7>
#define Q7 ;memmove(p
#define Q8 =0;Zb
#define Q9 cutoff=Xi 0.,ans.Wp-noise)-center
#define Ja repairToward
#define Jb seeds
#define Jc alpha
#define Jd prior
#define Je feasibleMove
#define Jf from
#define Jg shift
#define Jh dueOrder
#define Ji layer
#define Jj selected
#define Jk m.dGi
#define Jl Zc((
#define Jm m.dEi
#define Jn m.b
#define Jo net.n
#define Jp Yz Z5++v
#define Jq u,v)
#define Jr need[v]
#define Js >>19)
#define Jt alternatives(s);U1;initQ(Zt);Uw
#define Ju pass
#define Jv edgeScale
#define Jw coin
#define Jx span
#define Jy available
#define Jz mustFresh
#define J0 nxtL
#define J1 Ya v
#define J2 s,Va,m
#define J3 Zr>=Zx)Zd
#define J4 refreshValues(s);refreshBad(s)
#define J5 v=0;Y2 Xd v=v*10
#define J6 x=Z2[p1],y=Z2[p2
#define J7 Yf Xh=m.j,d=V7+1
#define J8 bestV
#define J9 PREFN
#define Ka nth_element
#define Kb short
#define Kc netEdgeFreq
#define Kd netStrength
#define Ke job
#define Kf Ze Z7
#define Kg Za Zx
#define Kh Vx++v
#define Ki Zh{Zd
#define Kj lo[u]
#define Kk r.Yp()
#define Kl Zi Zw i=0;i
#define Km ;Zh Zj M=0x1FFFFu;Jk=Jl n1&M)
#define Kn 56&15)<activeP&&na)u=active[(
#define Ko .001
#define Kp Mask
#define Kq m.dC
#define Kr p[k]
#define Ks O[v]
#define Kt Yh[u]
#define Ku y==x||y==x+1)Yb
#define Kv Y5{Zd(a<0||b<0)
#define Kw ==v){id=Yn.alternative(u,id,
#define Kx changed
#define Ky .000002
#define Kz ranking
#define K0 choices
#define K1 scheduleBy(
#define K2 (Zj)
#define K3 Zm v)
#define K4 Zk,Zn&w
#define K5 succ
#define K6 flow
#define K7 remCount
#define K8 lambda
#define K9 precedenceSwap
#define Ha edgePrices
#define Hb BEST
#define Hc pairCuts
#define Hd credit
#define He gain
#define Hf trace
#define Hg high
#define Hh unit
#define Hi generation
#define Hj minbin
#define Hk improved
#define Hl costWeight
#define Hm frontierSearch
#define Hn (Za
#define Ho Ze Yv
#define Hp >>16
#define Hq ~0ULL
#define Hr )if(
#define Hs back()
#define Ht N-1
#define Hu Yn.Yp
#define Hv s.Xb
#define Hw Xq&&Zt
#define Hx Q1.Vb
#define Hy N;++k
#define Hz crossed[u]
#define H0 bitOf[k]
#define H1 pair<Zc,Zc
#define H2 b=0;b
#define H3 temp+(b-a)
#define H4 Ya p1=Ua,p2=V7
#define H5 7)<oldP&&W8>=4
#define H6 Ud m Zp!propose(J2)Ue d=Ui
#define H7 ;Jm=Jl n1 Vr+(n2 Vr+(n3 Vr
#define H8 Jm+=Jl t Vr+(z Vr)-Jl l Vr
#define H9 Wq>=0?Wq:coins[X9&4095]/Wb
#define La (branch?Xv:Z1)
#define Lb Hn)Gi*0.001;E=Hn)Ei*0.001
#define Lc Zh Yf Xh=V7,lenA=b-a,lenB
#define Ld Z4 Us=[&]Hn Up,Za Z0)->Z7
#define Le seen
#define Lf ==0
#define Lg true;
#define Lh 0;Za
#define Li ;}Y1
#define Lj ){Z4
#define Lk Yw,RNG&r,Ud&m
#define Ll ;Zj e=Zl[x][y]
#define Lm ctx
#define Ln ANC_W
#define Lo indeg
#define Lp place
#define Lq fresh
#define Lr merit
#define Ls extension
#define Lt chainStep
#define Lu )Zp
#define Lv Z6 Za
#define Lw Yb Zc
#define Lx dest]
#define Ly Zg<Za
#define Lz std::move
#define L1 refresh(s
#define L2 Z2.Ym
#define L3 Z0,Zz
#define L4 tableQ[u]
#define L5 [i])
#define L6 Vn i,Zc j
#define L7 -Jl o1 Vr+(o2 Vr+(o3 Vr
#define L8 Zp t>Zx)Xf Za Ul=(t-Xy)
#define L9 w=Xi 0,Xi LOK[j]-sh,HIK
#define Ta PIN
#define Tb ANC_BS
#define Tc DESC_BS
#define Td placed
#define Te listSchedule
#define Tf QG_EST
#define Tg feasibleSwap
#define Th gammaX
#define Ti old
#define Tj update
#define Tk reverse
#define Tl origin
#define Tm stop
#define Tn 1.e-12
#define To target
#define Tp soft
#define Tq closeWindows
#define Tr stride
#define Ts touched
#define Tt attempt
#define Tu Xi 0
#define Tv logq(G
#define Tw Zc(Ta L5,X4(lo L5,X4(hi L5
#define Tx V7+1
#define Ty tax[Wl
#define Tz .002*rv
#define T1 minv[j]
#define T2 )Zf if(
#define T3 invQ[v]
#define T4 Ua=a;Jn
#define T5 Ur[1]Qk
#define T6 w[Zq)a*n+nxt
#define T7 Ya L9[j]+sh));mx=Xi mx
#define T8 V0 W4=1<<N;Zg<ll>Lm(W4
#define T9 rev
#define Ba bid
#define Bb }Yc
#define Bc ++Ya
#define Bd -Yo
#define Be i+1
#define Bf (1<<v)
#define Bg Qf,Y3 TL*
#define Bh BADA[U2(W1)]
#define Bi p+x,Y8*y)
#define Bj s.Qg(Ua,V7);
#define Bk SR[Zq)a*N+b]
#define Bl Ya ref=id;Wy=1;if(Xw)
#define Bm Zu(W8)]Zp v<0)Yb y=Vy
#define Bn Jk+=Jl t&Vg+(z&Vg)-Jl
#define Bo Qsum
#define Bp 0.0
#define Bq mirrored
#define Br canBeAdj
#define Bs priority
#define Bt Jn-Ua,y=Tx-Jn,t Yj Zp x
#define Bu incoming
#define Bv smithWithin
#define Bw base
#define Bx copy
#define By cheapest
#define Bz crossVal
#define B1 shock
#define B2 scal
#define B3 timeoutR
#define B4 bound
#define B5 ratio
#define B6 __builtin_popcountll
#define B7 begin
#define B8 earliest
#define B9 bestLast
#define Ca mustBitMask
#define Cb Zb v
#define Cc -Yx
#define Cd Yj Yj
#define Ce readMilli()
#define Cf indexRows()
#define Cg Yw,X7
#define Ch -1;Za
#define Ci BESTV[a]
#define Cj Wy])++Wy
#define Ck copy_n(Qn,N
#define Cl Yz m=1;m
#define Cm (e&Xk*Ko*Yi
#define Cn w=0;w<W;w++
#define Co Hp Vo)*W1)Hp]Y9 id=0
#define Cp data0[i]={Zc(O L5,Tw
#define Cq i=Ht;i>=0;i--Q5=topo
#define Cr Kl<q Yl;i++)for(Z4&e
#define Cs t,Y8*x)Li{Qz(t,Bi Q7
#define Ct j++T7,w);sum+=w*Xa[j
#define Cu add
#define Cv ans
#define Cw }Zd
#define Cx skipWs()
#define Cy (Vc&8191)Lf
#define Cz Zg<pair<string,Z7>>
#define C0 ++Ju){U6 Ql Z1=-1e6
#define C1 e.cap>Wm&&lvl[e.to]
#define C2 56)*W8)>>8 Uc<0||Uf
#define C3 Jp)Zb u:Vz)Jr|=1<<u
#define C4 &255)Uc<0)Yb}e=v Wk
#define C5 Jl o1&M)+(o2&M)+(o3
#define C6 [i]-res[j]:Xa[Qd-Ba
#define C7 Yb Xx=2;T4=b;V7=d-1
#define C8 ;Bn l&Vg+(h&Vg);H8+
#define C9 anchorCost
#define Pa PREF
#define Pb pool
#define Pc seed
#define Pd bias
#define Pe estimateT0
#define Pf backup
#define Pg center
#define Ph counts
#define Pi Zc k
#define Pj propagateWindows()
#define Pk 0;Zc
#define Pl 0;if
#define Pm };Yu
#define Pn w.Y7
#define Po =Wt Xt
#define Pp X0,v)
#define Pq Jb.Zm{
#define Pr t-1]
#define Ps Ug-1]
#define Pt w.Vk(s
#define Pu ][ref]==Z2
#define Pv (k<64?a:b)
#define Pw V9=Y3 32.,V9*1.35)
#define Px };bisectDP(s,Zx,Us
#define Py ready.push({Vm,v})
#define Pz *Xl,-0.5*Vh,2.0*Vh
#define P0 Yz Xw=0;Xw<2;Xw Bc
#define P1 Y6!(k&3)&&Zr>Tm)Xf
#define P3 V5=Ht;k>=0;--k){Kr
#define P4 p=Qn+Ua,x=Bt<y){Qz
#define P5 x=Ju%2?Ba[i]:res[i
#define P6 ;Zj l=sr(x,v),h=sr
#define P7 ,z=sr(y,v)C8(h Vr)
#define P8 Kl<Zq)N*N;i++)SR[i
Yu RNG{Zv s;explicit RNG(Zv x):s(x?x:88172645463325252ULL){}Zv Yp(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Za uni(){Zd(Yp()>>11)*(Uk/9007199254740992.0)Wk Z3(Zc n){Zd Wt(((Yp()W6*(Zv)K2 n)W6;}};Ze Zh char*envs(Zh char*k,Zh char*d){Zh char*v=getenv(k);Zd v?v:d;}Ze V1 IN;Ze Zw IP=0;Yc readAll(){IN.U8(1<<22);Zw Wx=0 Zi;;Y6 Wx==IN Yl)IN.U8(IN Yl*2);Zw r=fread(IN.data()+Wx,1,IN Yl-Wx,stdin)Zp r==0)Xf Wx+=r;}IN.U8(Wx);IN.Zm 0);Bb Cx{Y2 IN[IP]&&(U3' '||U3'\n'||U3'\r'||U3'\t'||U3'\v'||U3'\f'))IP++;}Ze ll Xt{Cx;ll J5+Uj;Zd v;}Ze Zj Ce{Cx;Zj J5+K2 Uj;v*=1000;if(U3'.'){IP++;Zj Vh=100;Y2 Xd{v+=Vh*K2 Uj;Vh/=10;}Cw v;}Vi readReal(){Cx Vj J5+Uj Zp U3'.'){IP++Vj f=0.1;Y2 Xd{v+=Uj*f;f*=0.1;}Cw v;}Vd N;Ze ll L0,B;Ze Ly>Qv;Ze Zg<ll>O,Ta,POUT;Ze Zg<Zj>SR;Ze Zg<Z7>>K5,V3;Kf>lo,hi;Vi Bo,U;Z6 Zj sr Kv?0u:Bk;}Lv sv Kv?Bp:Hn)(Bk&0x1FFFFu)*0.001;}Lv rv Kv?Bp:Hn)(Bk Vr*0.001;}Lv logq(Za G){Zd U==0?Bp:log(Xi Bo+G,Wm));}Vi Xl=Uk;Lv dlogqFast(Za G,Za invQG,Za dG Y6 U==0)Zd Bp;if(invQG>Uk||Bo+G+dG<Uk)Zd Tv+dG)-Tv)Vj x=dG*invQG;if(x>=0.05||x<=-0.05)Zd Tv+dG)-Tv);Zd x*(Uk-x*(0.5-x*(Uk/3.0-x*0.25)));}Lv fastAccept(Za z Ql zc=z>-20.0?z:-20.0;zc=zc<Bp?zc:Bp;int32_t U9=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Qz(&r,&U9,sizeof r)Vj v=z>-20.0?Hn)r:Bp;Zd z>=Bp?Uk:v;}Ho Bq;Ze ll C9;Ze ll fullCost(Q6&p){ll Lm=0,c=C9;Zb a:p){c+=Ta[a]*Lm;Lm+=O[a];Cw c;Bb fullGEi(Q6&p,ll&Gi,ll&Ei){Gi=Ei=0;Yk+1<N;k++){Zj v=SR[Zq)Kr*N+p[Qa];Gi+=v&0x1FFFFu;Ei+=v>>17;}Bb fullGE(Q6&p,Za&G,Za&E){ll Gi,Ei;fullGEi(p,Gi,Ei);G=Lb;}Vi scoreF(Q6&p Ql G,E;fullGE(p,G,E);Zd Tv)-Hn)Uy/Hn)B-0.002*E;}Ho X3(Q6&p Y6(Zc)p Yl!=N)Yb Z7>W0(N,-1)Qo Y6 Kr<0||Kr>=N||W0[Kr]!=-1)Yb W0[Kr]=k;}Yd{if(W0[u]<Kj||W0[u]>Qt)Yb Zb U5)if(W0[u]>=W0[v])Yb}Ys}Yu Data{Zc o,p;X4 e,l;};Ze Data data0 Yj;Kf>topo;Vd Ln=0;Ze Zg<Zv>Tb,Tc;Ws isAnc Y5{Zd(Tb[Zq)a*Ln+(b>>6)]>>(b&63))&1ULL;}Ws hasInter Y5{Zh Zv*da=&Tc[Zq)a*Ln],*ab=&Tb[Zq)b*Ln]Yz w=0;w<Ln;++w)if(da[w]&ab[w])Ys Yb}Ws Br Y5{Zd a!=b&&!isAnc(Qx&&Xi lo[a]+1,lo[b])<=Y3 hi[a]+1,hi[b])&&!hasInter(Qx;Bb Pj{Z7>Lo(N,0);Yd Zb U5)Lo[v]++;topo.clear();Z7>st;Yd if(!Lo[u])st.Zm u);Y2!st.Xr Q5=st.Hs;st.pop_back();topo.Zm u)Yz U5 Hr--Lo[v]Lf)st.K3 Wk W=(N+63)/64;Ln=W;Zg<Zv>desc(Zq)N*W,0),anc(Zq)N*W,0)Yz Cq[i]Yz U5){desc[Zq)u*W+v/64]|=Qj(v%64)Yz Cn)desc[Zq)u*W+w]|=desc[Zq)v*W+w];}}Vw J1=topo[i]Yz u:Vz){anc[Zq)v*W+u/64]|=Qj(u%64)Yz Cn)anc[Zq)v*W+w]|=anc[Zq)u*W+w];}}Tb=anc;Tc=desc;Z4 members=[&](Zh Zg<Zv>&bs,Zc u){Z7>out;Zb Cn){Zv x=bs[Zq)u*W+w];Y2 x Ya b=Xm(x);out.Zm w*64+b);x&=x-1;}Cw out;}Yz round=0;round<4;round++){Yv Kx=Zs Zb Cq[i];Z7>d=members(desc,u)Zp d.Xr)Zf Z7>hs;Cb:d)hs.Zm Vm);sort(hs.Ym,hs.Qw)Y9 Z1=Qt Zi Zw k=0;k<hs Yl;k++)Z1=Y3 Z1,hs[k]-Wt(k+1)Lu Z1<Qt){Qt=Z1;Kx=Lg}}Vw J1=topo[i];Z7>a=members(anc,v)Zp a.Xr)Zf Z7>ls;Zb u:a)ls.Zm Kj);sort(ls.rbegin(),ls.rend())Y9 Z1=Vu Zi Zw k=0;k<ls Yl;k++)Z1=Xi Z1,ls[k]+Wt(k+1)Lu Z1>Vu){Vu=Z1;Kx=Lg}Ve!Kx)Xf}}Ho edfFrom(Zh V1&Td,Zc Xy,Z7>*out=nullptr){Z7>Lo(N,0);Yd if(!Td[u])Zb U5)Lo[v]++;Zg<Z7>>bucket(N+1);priority_queue<H1>,Zg<H1>>,greater<H1>>>ready;Z4 release=Vn v,Pi Y6 Vu<=k)Py;Y1 bucket[Vu].K3;};Yd if(!Td[u]&&Lo[u]Lf)release(u,Xy)Yz k=Xy;k<N;k++){Cb:bucket[k])Py;bucket[k].clear(Lu ready.Xr)Yb Z4[h,v]=ready.top();ready.pop(Lu h<k)Yb if(out)out->K3 Yz w:K5[v]Hr--Lo[w]Lf)release(w,k+1);}Ys Wz Priority,class OnPick>Kf>Te(Priority Bs,OnPick onPick){Z7>Bu(N),due(N),Wn;V1 Td(N)Jp){Bu[v]=Vz Yl;++due[Vm];}Yk<Hy Ya Yt=0,cut=k Zi;cut<N;++cut){Yt+=due[cut]Zp Yt>=
cut-k+1)Xf}Zc Z1=-1,X0=k?Wn.Hs:Ch Xn=-Z8 Jp Y6 Td[v]||Bu[v]||Vu>k||Vm>cut||Vm<k Ue x=Bs(Pp Zp x>Xn){Z1=v;Xn=x;}Ve Z1<0)Zd{};Wn.Zm Z1);Td[Z1]=1;--due[hi[Z1]]Yz v:K5[Z1])--Bu[v];onPick(Z1);Cw Wn;}Kf>K1 Zh function<Za(Zc,Zc)>&Bs){Zd Te(Bs,[]Wt{});}Kf>Ja(Q6&desired){Z7>Qp(N)Qo)Qp[desired[k]]=k;Zd K1 Vn,Qc-Hn)Qp[v];});}Vi Tf=Uk;Lv wEdge Y5{Zd sv(Qx-0.002*Tf*rv(Qx;}Vi Vs(Qc Ks==0?1e18:Hn)Vv/Hn)Ks;}Yu Dinic{Yu E{Zc to;Za cap;Zc T9;};Zg<Zg<E>>g;Z7>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Yq Cu(Zc a,Zc b,Za c){g[a].Zm{b,c,Wt g[b]Yl});g[b].Zm{a,0,Wt g[a]Yl-1});}Yv bfs(Zc s,Zc t){fill(lvl.Ym,lvl.Qw,-1);lvl[s]=0;Z7>q{s}Cr:g[q[i]]Hr C1<0){lvl[e.to]=lvl[q[i]]+1;q.Zm e.to);Cw lvl[t]>=0;}Za dfs(Zc v,Zc t,Za f Y6 v==t)Zd f;Zb&i=it[v];i<Wt g[v]Yl;i++){E&e=g[v][i]Zp C1==lvl[v]+1 Ql d=dfs(e.to,t,Y3 f,e.cap)Lu d>Wm){e.cap-=d;g[e.to][e.T9].cap+=d;Zd d;}}Cw 0;}Za K6(Zc s,Zc t Ql f=0;Y2 bfs(s,t)){fill(it.Ym,it.Qw,0);Y2 Za d=dfs(s,t,1e300))f+=d;Cw f;}V1 sourceSide(Zc s){V1 Le(g Yl,0);Z7>q{s};Le[s]=1 Cr:g[q[i]]Hr e.cap>Wm&&!Le[e.to]){Le[e.to]=1;q.Zm e.to);Cw Le;}};Kf>Bv(Zh V1&inSet){Z7>X1(N,0)Yz Z5 v++Hr inSet[v])Zb u:Vz)if(inSet[u])X1[v]++;priority_queue<pair<Za,Zc>>pq;Vx v++Hr inSet[v]&&!X1[v])pq.push({Vs(v),-v});Z7>out;Y2!pq.Xr J1=-pq.top().Xv;pq.pop();out.K3 Yz w:K5[v]Hr inSet[w]&&--X1[w]Lf)pq.push({Vs(w),-w});Cw out;}Kf>sidneyOrder(Kg){V1 rem(N,1)Y9 K7=N;Z7>out;Y2 K7>0&&Zr<Zx){Z7>avail;U7){Yv ok=Lg Zb u:Vz)if(rem[u]){ok=Zs Xf}if(ok)avail.K3 Wk zero=-1;Cb:avail)if(Ks==0){zero=v;Xf}if(zero>=0){out.Zm zero);rem[zero]=0;K7--;Zf}Zc J8=avail[0]Yz v:avail)if(Vs(v)>Vs(J8))J8=v;V1 A(N,0);A[J8]=1;Za K8=Vs(J8),Vh=1;U7)Vh+=Vv+K8*Ks Yz iter=0;iter<40;iter Bc s=N,t=N+1;Dinic d(N+2)Vj W0=0;U7 Ql w=Vv-K8*Ks Zp w>0){d.Cu(s,v,w);W0+=w;}Vf w<0)d.Cu(v,t,-w)Yz u:Vz)if(rem[u])d.Cu(v,u,1e300);}Za f=d.K6(s,t)Zp W0-f<=1e-9*Vh)Xf V1 Xw=d.sourceSide(s),C(N,0)Vj sp=0,so=Pk cnt=0;U7&&Xw[v]){C[v]=1;sp+=Vv;so+=Ks;cnt++;Ve!cnt||so<=0)Xf Za nl=sp/so;if(nl<=K8*(1+Wm))Xf K8=nl;A=C;}Z7>part=Bv(A)Yz v:part){out.K3;rem[v]=0;K7--;}Ve K7>0)Cb:Bv(rem))out.K3;Zd out;Bb jointSeeds(Cz>&Jb,X7,Kg){Zg<ll>extra(N*N),initial(N);Yg++u)Kh){ll inversion=Xi 0LL,Ks*Ta[u]-O[u]*Vv);extra[u*N+v]=inversion;initial[v]+=inversion;}X8 prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zi Za Z0:prices Y6 Zr>Zx)Xf Z4 loss=initial;Z4 Xn=Vn X0,Qc wEdge(Pp/Tf-Z0*Za(loss[v])/B+0.04*Qm/N;};Z4 picked=Vn u){Kh)loss[v]-=extra[u*N+v];};Z4 Wn=Te(Xn,picked)Zp X3(Wn))Pq"j",Lz(Wn)});}}Kf>assignment(Zh Ly>&w,Zc n,Za sign){X8 INF=Z8;Ly>u(n+1,0),v(n+1,0),minv(n+1);Z7>p(n+1,0),way(n+1,0);V1 used(n+1)Yz i=1;i<=n;i++){p[0]=i;Zc j0=0;fill(minv.Ym,minv.Qw,INF);fill(used.Ym,used.Qw,0);do{used[j0]=1;Zc i0=p[j0],j1=Lh Vk=INF;X8*Qq=&w[Zq)(i0-1)*n]Yz j=1;j<=n;j++Hr!used[j]Ql Qf=sign*Qq[j-1]-u[i0]-v[j]Zp Qf<T1){T1=Qf;way[j]=j0;Ve T1<Vk){Vk=T1;j1=j;}}Xg<=n;j++Hr used[j]){u[p[j]]+=Vk;v[j]-=Vk Li T1-=Vk;j0=j1;}Y2 p[j0]!=0);do{Zc j1=way[j0];p[j0]=p[j1];j0=j1;}Y2 j0);Cw p;}Kf>cycleCoverPath(Za&Q0 Ya n=N+1;X8 FORBID=-1e7;Ly>w(Zq)n*n,FORBID)Ub a++)Zb H2<N;b++Y6!Br(Qx)Zf w[Zq)a*n+b]=wEdge(Qx;}Vx v++Y6 Vu==0)w[Zq)N*n+v]=Pl(Vm==Ht)w[Zq)v*n+N]=0;}Z4 p=assignment(w,n,-1);Z7>nxt(n)Yz j=1;j<=n;j++)nxt[p[j]-1]=j-1;Q0 Q8 Uh<n;a++)Q0+=T6[a]];Z7>cyc(n,-1);Z4 label=[&](){fill(cyc.Ym,cyc.Qw,-1)Y9 c Q8 s=0;s<n;s++Hr cyc[s]<0 Ya x=s;Y2 cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;Cw c;}Y9 ncyc=label();Y2 ncyc>1 Ql Z1=-Z8;Zc ba=-1,bb=-1;Zb Uh<n;a++Ql wa=T6[a]]Yz b=a+1;b<n;b++Hr
cyc[a]!=cyc[b]Ql g=T6[b]]+w[Zq)b*n+nxt[a]]-wa-w[Zq)b*n+nxt[b]]Zp g>Z1){Z1=g;ba=a;bb=b;}}}Qr(nxt[ba],nxt[bb]);ncyc=label();}Z7>path;Zb x=nxt[N];x!=N;x=nxt[x])path.Zm x);Zd path;}Yu Zo{Z7>p,W0;Zg<ll>PO,PP;ll Xb=0,Gi=0,Ei=Lh G=0,E=0,invQG=Uk;Yq syncGE(){G=Lb;invQG=(Bo+G>=Uk)?(Uk/(Bo+G)):2.0;}Yq W5 Q6&perm){p=perm;W0.W7,0);PO.W7+1,0);PP.W7+1,0);Qg(0,Ht);Xb=Uy;fullGEi(p,Gi,Ei);syncGE();}Yq Qg(Zc a,Zc c){V5=a;k<=c;k++){W0[Kr]=k;PO[Qa=PO[k]+O[Kr];PP[Qa=PP[k]+Ta[Kr];}}Za F()Ki Tv)-Hn)Xb*Xl-0.002*E Wk at(Pi)Ki(k<0||k>=N)?-1:Kr;}Pm Ud{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z6 Yq deltaBlock(Yw,Ud&m Xh=V7;Zc pa=Uf(a-1),x1=Z2[a],xb=Z2[b-1],y1=Z2[b],yc=Z2[c],nc=Uf(c+1);Zj o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Km+(n2&M)+(n3&M))-C5&M))H7)L7);ll OA=Uu,PA=Ux,OB=Yo[c+1]Bd[b],PB=Yx[c+1]Cc[b];Kq=OB*PA-OA*PB;}Ws precedenceBlock(Lc=c-b+1;if(lenA<=lenB){Wu)Zb y:K5[X2]Ya q=Yh[y]Zp q>=b&&q<=c)Yb}}Y1{V5=b;k<=c;k++)Zb x:V3[X2]Ya q=Yh[x]Zp q>=a&&q<b)Yb}}Ys}Ws feasibleBlock(Lc=c-b+1;Wu)if(k+lenB>hi[X2])Yb V5=b;k<=c;k++Hr k-lenA<lo[X2])Yb Zd Y4,m);}Z6 Yq applyBlock(Yf Ya*P4(t,p,Y8*x)Q7,Bi;Qz(p+y,Cs+y,p,Y8*x);Qz(p,t,Y8*y);}Bj}Z6 Yq deltaSwap(Yw,Ud&m H4;Zc J6],a=Uf(p1-1),b=Z2[p1+1],c=Z2[p2-1],d=Uf(p2+1);Zj o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Km+(n2&M)+(n3&M)+(n4&M))-C5&M)+(o4&M))H7+(n4 Vr)L7+(o4 Vr);ll OM=Yo[p2]Bd[p1+1],PM=Yx[p2]Cc[p1+1];Kq=(O[y]-O[x])*PM+O[y]*Ta[x]+OM*Ta[x]-O[x]*Ta[y]-OM*Ta[y];}Ws K9(Zh Yf H4,J6]Yz z:K5[x]Ya q=Yh[z]Zp q>p1&&q<=p2)Yb}Zb z:V3[y]Ya q=Yh[z]Zp q>=p1&&q<p2)Yb}Ys}Ws Tg(Zh Yf H4,J6]Zp hi[x]<p2||lo[y]>p1)Yb Zd K9(Qb;}Z6 Yq applySwap(Yf){Qr(Z2[Ua],Z2[V7]);Bj}Z6 Zc pickDist(X7 Y6 N<=1)Zd 1;Zv r=X9;Zj hi32=K2(r W6,lo32=K2 r;Zc lim=(lo32<3435973837u)?Y3 Ht,12):(Ht);Zd 1+Wt(((Zv)hi32*K2 lim)W6;}Ze Zg<Z7>>X5;Kf>Pa,J9;Vi res Yj,Ba Yj,Xa Cd,Jc,bPrice,Th;Vd Wo;Vi tax Cd,toll;Ze ll prof Cd;Vd lowP Yj,highP Yj;Yc slotPrices(){Ye Ya l=0,n=0;ll a Yj Yz Z5 v++Hr u!=v Y6 isAnc(Jq||Vm<=Kj)++l;Vf!isAnc(v,u)&&Vu<Qt)a[n++]=Ks*Ta[u]-O[u]*Vv;}sort(a,a+n);ll*p=prof[u];p[l]=0;Yk<n;++k)p[l+Qa=p[l+k]+a[k]Y9 x=lowP[u]=Xi l,Kj),y=highP[u]=Y3 l+n,Qt);ll Bw=*min_element(p+x,p+y+1)Yz k=x;k<=y;k++)Kr-=Bw;}Yd Vx v Bc l=Xi lowP[u],lowP[v]-1),r=Y3 highP[u],highP[v]-1)Zp l>r){Ty=1e5;Zf}Z4 f=Vn k){Zd prof[u][k]+prof[v][Qa;};Y2 l<r Ya m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Y1 r=m;}Ty=Xl*f(l);}Bb Ha(Za t){Jc=.72;bPrice=.55;Th=.48;Wo=4;Yg++u)Kh)Xa[Wl=Br(Jq?sv(Jq*t-Tz(Jq-toll*Ty:-1e9;Zb Ju=0;Ju<Wo;C0,Xv=Z1;Xg<N;++j Ql q=Ju%2?Xa[j]C6[j]Zp q>Z1)Xv=Z1,Z1=q;Vf q>Xv)Xv=q;Ve Xv<-10)Xv=Z1<-10?0:Z1;Za&P5];x=.55*x+.45*(bPrice*Xv+(1-bPrice)*Z1);}}Bb alternatives(Yw){Zb Ju=0;Ju<2;C0;Xg<N;++j Y6 Yh[Ju%2?i:j]==1+Yh[Ju%2?j:i]Ue q=Ju%2?Xa[j]C6[j];Z1=Xi q,Z1);Ve Z1<-10 Ue&P5];x=(x+Z1)*.5;}}Bb U1{X5.W7,{})Ub++a Lj&Qq=X5[a]Yz H2<N;++b)if(Br(Qx)Qq.Zm b)Y9 Yt=Y3 24,Zc(Qq Yl));partial_sort(Qq.Ym,Qq.Ym+Yt,Qq.Qw,Vn x,Zc y){Zd Xa[a][x]-Jc*Ba[x]>Xa[a][y]-Jc*Ba[y];});Qq.U8(Yt);}Pa.assign(Zq)N*24,0);J9.W7,0)Ub++a){J9[a]=Wt X5[a]Yl;Bx(X5[a].Ym,X5[a].Qw,Pa.Ym+Zq)a*24);}}Yu LinkHistory{Zc Yp Yj[16];Zy char Pb Yj[16][16],options Yj[16];Yq Cf{Vw)Xg<Yt;j Bc n=0;Yk<Yt;k++Hr Yp[i][k]>=0&&Yp[i][k]!=Yp[Qd)Pb[Qd[n++]=k;options[Qd=n;}}Zc alternative(Zc i,Zc j,Zy Pc Ya n=options[Qd;Zd n?Pb[Qd[(Pc*n)>>8]:j Wk Yt=0,slot=0;Yq save(Yw){U6)Yp[Ug]][slot]=Uf(Be);slot=(slot+1)&15;Yt=Y3 Yt+1,16);Cf;}};Ze LinkHistory Yn;Vd V4 Yj,Uo Yj;Vd trust Yj
,active Yj,na;Vd rare,activeP;Vi conf,Jd;Yc updateCoalitions(Cg Y6 N<4)Zd;Vi ev Yj,tmp Yj;Z9+1<N;++i Ya a=Ug],b=Ug+1];ev[i]=sv(Qx*Yi V2(Qx Y9 freq=0;Xg<W8;j++)freq+=Hu[a][j]==b;trust[a]=freq;ev[i]+=conf*(Ko+40*Yi)*freq/16.;tmp[i]=ev[i];}na=0;trust[Z2.Hs]=0;Xg<N;j++Hr trust[j]<rare)active[na++]=j;Zc qidx=((Ht)*58)/100;Ka(tmp,tmp+qidx,tmp+(Ht))Vj thr=tmp[qidx]Y9 Xy=0;U6 Y6 Be==N||ev[i]<thr||i-Xy+1>=16||!Zu(16)){V5=Xy;k<=i;++k){V4[X2]=i-k+1;Uo[X2]=k-Xy+1;}Xy=Be;}}}Vd BADA Yj,W1=0;Vi BESTV Yj;Yc refreshBad(Yw){Ze pair<Za,Zc>Wp Yj;Zc n=0;Yk+1<Hy Ya a=X2,b=Z2[Qa Vj v=sv(Qx*Yi V2(Qx;Wp[n++]={v-Xi v,Ci)-Th*Ba[b],a};}W1=Xi 1,Y3 n,N/10));Ka(Wp,Wp+W1-1,Wp+n);Z9<W1;++i)BADA[i]=Wp[i].Xv;}Ho propose(Cg,Ud&m,Zy Zt=0){Zv r0=X9;Zj b0=K2(r0 W6,b1=K2 r0;if(N>=5&&b0<(Zt?3650722201u:2018634629u)Ya x=Wt(((Zv)b1*K2 N)W6,y;{V0 xb=Yh[BADA[((b1 Hp)*K2 W1)Hp]],msk=-Wt((W1!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}V0 px=Z2[x];Zh Zj cs=Y3 Zt?Zt:24u,K2 J9[px]);Zv r1=X9 Y9 prefDir=Pl(Zt&&W8>=4&&(r1 W6<1073741824u J1=Hu[px][Bm;}Vf!cs||K2(r1 W6<687194767u)y=Wt(((Zv)K2 r1*K2 N)W6;Y1{Zj k1=1u+K2(((Zv)K2 r1*cs)W6 Y9 entry=Pa[Zq)px*24+Zu(Wt k1)];y=Yh[entry&0xFFFF];prefDir=entry Hp;Ve Ku Zv r2=X9 Y9 glim=(Zt||K2(r2 W6<2576980378u)?Y3 6,N):N;Zc Wy=1+Wt(((Zv)K2 r2*K2 glim)W6;Zh Yv lt=x<y;Yv sd=(r2&1ULL)!=Pl(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zp Zt&&((r2>>42)&7ULL)<3ULL Ya clen=sd?V4[Z2[y]]:Uo[px];Wy=clen Wk a1=sd?x+1:Tu,x-Wy+1),b1p=sd?y:x+1,c1=sd?Y3 Ht,y+Wy-1):y-1;Zc b2=sd?Y3 x,y+Wy):Xi y+1,x-Wy+1);Xx=0;Ua=lt?a1:y;Jn=lt?b1p:b2;V7=lt?c1:x;Wv;Ys}if(N>=3&&b1<1073741824u Ya p1=Zu(N),d=1+pickDist(Va),p2=p1+d;if(p2>=N)Yb Xx=1;Ua=p1;V7=p2;Jn=-1;deltaSwap(Qb;Ys}Zj rl=K2(X9 W6 Y9 Wx=1+(rl>=2362232013u)+(rl>=3435973837u)Zp rl>=3951369912u)Wx=4+Zu(5)Y9 d=pickDist(Va),i=Zu(N);Zh Yv fw=(X9&1ULL)!=0;Xx=0;Ua=fw?i:i-d;Jn=fw?i+Wx:i;V7=fw?i+Wx+d-1:i+Wx-1;if(Ua<0||Jn<=Ua||V7<Jn||V7>=N)Yb Wv;Ys}Ws four(Cg,Ud&m,Zc Y0,Zc Pd){Zv r=X9 Y9 x=Zu(N),y Zp(r&7)<2&&W1)x=Yh[BADA[Zu(W1)]]Y9 u=Z2[x]Zp(r&24)&&J9[u])y=Yh[Pa[24*u+Zu(1+Zu(Y3 12,J9[u])))]Vo];Vf(r&32)&&W8>=4 J1=Hu[u][Bm Li y=Zu(N)Zp Ku Zc a=Y3 x+1,y),c=Xi x+1,y)Y9 p=1+Zu(Y0),q=1+Zu(Y0)Zp(r&192)Lf)p=V4[Z2[y]],q=Uo[u]Zp((r>>12)&15)<(Zy)Pd)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q Li b=a+p,d=c+q;if(a<0||b>=c||d>N)C7;m.j=c;Z4 cross=L6 Ya x=Uf(i-1),y=Uf(j-1),v=Uf(i),w=Uf(j)P6(y,w),t=sr(x,w)P7;};cross(a,c);cross(b,d);Kq=(Yo[d]Bd[b])*(Yx[c]Cc[a])-(Yx[d]Cc[b])*(Yo[c]Bd[a]);Ys}Ws fourPrec(Zh J7;Wu)Cb:K5[X2]Hr Vy>=b&&Vy<d)Yb V5=c;k<d;k++)Cb:V3[X2]Hr Vy>=b&&Vy<c)Yb Ys}Ws fourFeas(Zh J7;Wu)if(k+d-b>hi[X2])Yb V5=c;k<d;k++Hr k+a-c<lo[X2])Lw step=d-c-(b-a)Zp step)V5=b;k<c;k++Hr k+step<lo[X2]||k+step>hi[X2])Yb Zd fourPrec(Qb;Bb fourApply(J7;Zc temp Yj;Z4 p=Qn;Bx(p+a,p+b,temp);Bx(p+c,p+d,H3)Q7+a+(d-c),p+b,(c-b)*Y8);Bx(temp,H3,p+d-(b-a));Bx(H3,H3+(d-c),p+a);s.Qg(a,d-1);}Ws Je(Zh Yf){Zd Xx==2?fourFeas(Qb:Xx==0?feasibleBlock(Qb:Tg(Qb;}Z6 Yq applyMove(Yf Y6 Xx==2)fourApply(Qb;Vf Xx==0)applyBlock(Qb;Y1 applySwap(Qb;s.Qe;}Lv deltaF(Zh Yf,Zc phase,Za Z0=Uk Y6 phase==0)Zd-Hn)Kq*Xl;X8 v=dlogqFast(s.G,Yi,Hn)Jk*0.001)-Z0*Hn)Kq*Xl-Hn)Jm*2e-6;Zd(Hv+Kq>B&&Kq>0)?-Z8:v;}Vi Pe(Cg,Zc phase Ql sum=Pk cnt Q8 it=0;it<4000&&cnt<600;it++){H6,phase)Zp d<0&&isfinite(d)){sum+=-d;cnt++;}Cw cnt?(sum/cnt)/0.9:1e-6;}Ze Zo Hb;Vi Wa=-Z8;Yc Yy(Yw Y6 Hv>B)Zd;Za f=s.F(Lu f>Wa){Wa=f;Hb=s;}Bb budgetPhase(Zk,X7,Kg){Zo By=s;Za T0=Pe(s,Va,0),T=T0,Wb=Uk/T,Xy=Zr Zi long it=0;Hv>B;it++Y6(it&255)Lf Ql t
=Zr L8/Xi 1e-9,Zx-Xy);T=T0*pow(1e-4,Ul);Wb=Uk/T;}H6,0)Zp d<0&&Qm>=fastAccept(d*Wb)T2!Je(Qb)Zf Vp Zp Hv<By.Xb)By=s;}s=Lz(By);}Yu Zn{Ze V6 X6=1000000;Yv Wc=Zs Zc Vb=0,Y7 Yj={},D Yj,Wd Yj;alignas(32)X4 LOK[528],HIK[528],Xa[528];Yq adjust(Yw){Yk<Hy Ya&w=Wd[X2];w=Um w+(D[k]?2:-1),4,20);}W5 s);Yk<Hy)Y7[Qa=Y7[k]+D[k];Vb=Y7[N];}Vd Xc(Zc v,Pi){Zd Xi{0,Vu-k,k-Vm});}Yq refresh(Yw,Pi J1=X2;LOK[k]=Vu-k;HIK[k]=k-Vm;Xa[k]=Wd[v];D[k]=Xa[k]*Xc(v,k);}Yq W5 Yw){Yk<Hy)L1,k)Wk Vt(Zh Ud&m)Ki Vb?Y7[Tx]-Y7[Ua]:0;Wz Reject>Yv run(Zc Jf,Zc to,Zc sh,Zc&Xo,Reject&We)Zh{Zb j0=Jf;j0<=to;j0+=16 Ya mx=0,sum=Pl(j0+15<=to){Zb j=j0;j<j0+16;Ct];}}Y1{Zb j=j0;j<=to;Ct];}Ve mx>8)Yb Xo+=sum;if(We(Xo))Yb}Ys Wz Reject>Zc Vk(Zh Yf,Zc Ti,Reject We)Zh{if(Wc)Zd 0;V0 a=Ua,b=Jn,c=V7;if(Xx==2 Ya j=m.j,d=c+1,z=-Ti Zp!run(a,b-1,d-b,z,We)||!run(j,c,a-j,z,We)||!run(b,j-1,d-j-b+a,z,We))Zd X6;Zd z;Ve Xx Ya V8[c],u=Xc(x,c),v=Xc(y,a)Zp Xi Jq>8)Zd X6;Zd Xa[a]*u+Xa[c]*v-D[a]-D[c]Wk Xo=-Ti;if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)Zd X6 Zp!run(a,b-1,c-b+1,Xo,We)||!run(b,c,a-b,Xo,We))Zd X6;Zd Xo;}Yq Tj(Zh Yf,Zc Xo Y6 Wc)Zd;V0 was=Vb;Vb+=Xo;V0 a=Ua,c=V7;if(Xx==1){L1,a);L1,c)Li V5=a;k<=c;++k)L1,k)Zp Vb){V5=was?a:0;k<=(was?c:Ht);++k)Y7[Qa=Y7[k]+D[k]Zp was&&Xo)V5=c+2;k<=N;k++)Y7[k]+=Xo;}}};Vi rent;Ze X8 blend=0.253,alive=1.29,valuePrice=1.16;Ze X8 drop=2.4;Yc rerank(Yw,Zc u Ya i=Kt,Yt=Lh r=1./(Uv)Vj Wp[24],Vh=0.002+100.0*Yi;Zc*Qq=Pa.data()+24*u;Cb:X5[u]Ya j=Vy,p=Uf(j-1)Vj join=sv(Jq*Yi V2(Jq,lost=sv(p,v)*Yi V2(p,v)Y9 dv=W9(v,i+(i<j)),du=W9(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yo[j]Bd[Be],pm=Yx[j]Cc[Be];dCv=Ks*pm-Vv*om;dCu=om*Ta[u]-pm*O[u]Li{ll om1=Yo[Be]Bd[j+1],pm1=Yx[Be]Cc[j+1],om2=Yo[i]Bd[j],pm2=Yx[i]Cc[j];dCv=om1*Vv-pm1*Ks;dCu=O[u]*pm2-Ta[u]*om2;}Za penV=Vh*Y3 0.5,0.06*dv)+Um 0.65*Za(dCv)Pz)Vj penU=Vh*Y3 0.5,0.06*du)+Um 0.65*Za(dCu)Pz)Y9 entry=((penV<=penU?2:1)<<16)|v;Za forgone=p<0?0:lost-res[p]Vj Xn=join-rent*Ty-Th*forgone-(1-Th)*Ba[v]*Jc-Y3 penV,penU)-Vh*(0.25*abs(i-j)/N)Zp p>=0)Xn-=Jd*Vh*(trust[p]/16.0)Zp v==X5[u].Xz())Xn+=.35*Vh;Za z=join*r,reg=z-(Ba[v]+res[u])*r,di=abs(Be-j),fee=r*Ty Vj pu=dCu*(r*Xl),pv=dCv*(r*Xl)Vj Lp=Um Y3 pu+.1*du,pv+.1*dv),-1.,3.)Vj Q1=.29*Y3 8.,.2*Y3 du,dv))-.74*Y3 1.,.2*du)-.54*Y3 1.,.2*dv)Vj Lq=1.9*z+3.02*reg-1.16*Xi 0.,reg)-1.18*forgone*r-1.37*Y3 1.,fee);Lq+=Q1-.4*Y3 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X5[u].Xz());Lq-=alive*(p>=0?trust[p]/16.:0.);Lq-=valuePrice*(.39*Um pu,-1.,3.)+.25*Um pv,-1.,3.)-.24*Um Y3 pu,pv),-1.,2.)+.71*Lp+.51*Um Lp,0.,2.));Xn=(1.-blend)*Xn*(r*4.9)+blend*Lq-drop*(Be==j)Y9 k=Yt++;Y2 k&&Wp[k-1]<Xn){Wp[k]=Wp[k-1];Qq[k]=Qq[k-1];--k;}Wp[k]=Xn;Qq[k]=entry;}}Vi initialExtraPrice(Yw Ql sum=Bp;Kh)sum+=abs(Za(Ks)*Yx[N]-Za(Vv)*Yo[N])*Xl;Zd Um 0.003*N/(sum+0.1),0.45,4.0);}Vd tableQ Yj[32],slotsQ[25][32];Ze Zj Zl Cd;Yc fillQ(Zc u,Zy sh Ya cs=Y3 sh,(Zy)J9[u]);Z9<32;++i Ya h=slotsQ[cs][i];L4[i]=cs?Pa[u*24+h]:u;}Bb initQ(Zy sh){Z9<=N;i++)Zl[i][N]=Zl[N][i]=0;V5=1;k<=24;++k Ql prob=0,g=Pk j Q8 i=1;i<=k;++i)g+=Uk/i;Z9<k;++i){prob+=g/k;g-=Uk/(Be);Y2 j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Yg++u){fillQ(u,sh)Jp)Zl[Wl=(sr(Jq&Vg+((sr(Jq Vr<<19);}}Vd oldP=2,GAP=6,coalP=3;Ws quick(Cg,Ud&m){Zv r=X9 Y9 u=Jl Zv(Zj(r))*N)W6 Zp Zc(r>>Kn(r Hp Vo)*na)Hp];Vf(r&3)Lf&&W1)u=BADA[((r Co,x=Kt,e=L4[(r>>35)&31]Y9 v=e Vo;if(Jl r>>47)&H5){id=((r>>C2(x+1)Kw(r>>4)C4 y=Vy Zp Ku Yv X1=x<y;Yv Xw=((e Hp)&&((r>>40)&3))?Yv(e Vr:Yv(r>>42&1)Y9 Wy=1+Jl(r>>50 Vo)*GAP)>>14)Zp Jl r>>43)&7)<coalP)Wy=Xw?V4[v]:Uo
[u];{if(Xw?(x+Zc(X1)<Vu-8||x+Zc(X1)>Vm+8):(y-Zc(X1)<Kj-8||y-Zc(X1)>Qt+8))Yb Ve!(e Hp)&&oldP>Zc(r>>47&7)&&W8>=4 Bl{Y2 y+Wy<N&&Hu[Z2[y+Wy-1]Pu[y+Cj Li{Y2 x>=Wy&&Hu[Z2[x-Wy]Pu[x+1-Cj;}}Zc z=Xw?y+Wy:x+1-Wy;Zc a=Ua=X1?Y3 x+1,Tu,z)):y;Zc b=Jn=X1?(Xw?y:x+1):Y3 x,Xi y+1,z))Y9 c=X1?Xi y,Y3 N,z)):x+1;V7=c-1;Zc i=a?Z2[a-1]:N,j=Z2[b-1],k=Z2[c-1],A=Z2[a],D=Z2[b],C=c==N?N:Z2[c];Zj g=Zl[i][D]+Zl[j][C]+Zl[k][A],h=Zl[i][A]+Zl[j][D]+Zl[k][C];Jk=Zc(g&Xk-Zc(h&Xk;Jm=Zc(g Js-Zc(h Js;Kq=(Yo[c]Bd[b])*(Ux)-(Yx[c]Cc[b])*(Uu);Ys}Vd crossed Yj[6],xc Yj,scan;Vi term,Jv;Ze X4 Lr Cd;Z6 Zc Bz(Yw,Zc a,Zc c Q5=Z2[a-1],v=Z2[c-1],V8[c];Zd Lr[u][y]+Lr[v][x]-Lr[u][x]-Lr[v][y];Bb Hc(Yw,Zc u Ya a=Kt+1,n=0,k[6]Zp a<N)Zb z=0;z<J9[u];z Bc b=Yh[Pa[24*u+z]Vo]Y9 d=abs(b-a)Zp!b||d<2 Xu v=Z2[b-1],V8[b]Y9 A=W9(x,b)+W9(y,a)Y9 B=W9(u,b-1)+W9(v,a-1)Y9 g=Bz(s,Qx-Zc(term*28000*Hn(d)/N+.16*Y3 9,Y3 A,B)))Lu n>=6&&g<=k[5]Xu t=Y3 n,5);Y2 t&&k[Pr<g)k[t]=k[Pr,Hz[t]=Hz[Pr,--t;k[t]=g;Hz[t]=y;n=Y3 6,n+1);}xc[u]=n;}Ws braid(Lk,Zc Y0,Zc Pd Q5=U2(N),x=Kt+1 Zp!xc[u]||x>=N)Lw y=Yh[Hz[U2(1+U2(xc[u]))]]Zp x>y)Qr(x,y)Zp!x||x+1>=y)Lw a=0,b=0,c=0,d=Lh Z1=-1e99;Xg<scan;j++){Zv w=Kk Y9 i=1+Jl(w W6*Y0)W6 Y9 k=(w&15)<(Zy)Pd?i:1+Jl(w>>8 Vo)*Y0)Hp)Y9 A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zp!A||A<0||B>=C||D>=N Xu f=w&16?Bz(s,A,C):Bz(s,B,D);ll Xb=(Yo[D]Bd[B])*(Yx[C]Cc[A])-(Yx[D]Cc[B])*(Yo[C]Bd[A])Vj q=f-Xb*Jv;if(q>Z1)Z1=q,a=A,b=B,c=C,d=D,Kq=Xb;Ve!a)C7;m.j=c;Z4 Cu=L6 Ya x=Ps,y=Z2[j-1],v=Ug],w=Z2[j]P6(y,w),t=sr(x,w)P7;};Cu(a,c);Cu(b,d);Ys}Vi coins[4096];Vd multiK,nShift;Ws fan(Lk,Za Wb,Za Z0,Za slack,Za&Wq){Zv a=Kk,b=Kk Y9 u=Jl Zv(Zj(a))*N)W6 Zp Zc(a>>Kn(a Hp Vo)*na)Hp];Vf!(a&3)&&W1)u=BADA[((a Co,i=Kt+1,e=L4[a>>35&31],v=e Vo;if(Zc(a>>46&H5){id=((a>>C2(i)Kw(a>>4)C4 j=Vy Zp i==j||i-1==j)Yb Yv Xw=e Hp&&(a>>40&3)?Yv(e Vr:Yv(a>>42&1)Zp Xw?W9(v,i-(i>j))>8:W9(u,j-(i<=j))>8)Lw x=i==N?N:Ug],y=!j?N:Z2[j-1];ll q=Yo[j]Bd[i],p=Yx[j]Cc[i]Vj P=Xl*Z0*p,Q=Xl*Z0*q;Zc Wy=Zc(a>>43&7)<coalP?(Xw?V4[v]:Uo[u]):1+Jl(a>>50)*nShift)>>14)Zp!(e Hp)&&Zc(a>>46&H5 Bl{Y2 j+Wy<N&&Hu[Z2[j+Wy-1]Pu[j+Cj Li{Y2 i-1>=Wy&&Hu[Ug-1-Wy]][ref]==Ug-Cj;}}Zc mn=i<j?(Xw?j+1:0):j+1,mx=i<j?(Xw?N:i-1):i-1;if(mn>mx)Lw k=Xw?Y3 mx,j+Wy):Xi mn,i-Wy);Zj l=Zl[Wl,h=Zl[u][x]+Zl[y][v];X8 Vh=Yi*Ko;Za th=1/Wb,Z1=Pk kept=-1;Zb t=0;t<multiK;t Bc w=k+(Xw?t:-t)Zp w>mx||w<mn)w=Xw?mn+t-1:mx-t+1;if(w<mn||w>mx)Xf Zc o=w?Z2[w-1]:N,d=w<N?Z2[w]:N;Zj ge=l+Zl[y][d]+Zl[o][x],Ti=h+Zl[o][d]Y9 dg=Zc(ge&Xk-Zc(Ti&Xk,dr=Zc(ge Js-Zc(Ti Js Vj Jw=coins[b&4095]*th;Za z=slack+dg*Vh-dr*2e-6-(Yo[w]Bd L5*P+(Yx[w]Cc L5*Q+Jw;if(z>Z1){Z1=z;Wq=Jw;kept=w;Jk=dg;Jm=dr;Xf}b>>=12;Ve kept<0)Yb k=kept;Ua=Y3{i,j,k});V7=Xi{i,j,k})-1;Jn=i+j+k-Ua-V7-1;Kq=(Yo[k]Bd L5*p-(Yx[k]Cc L5*q;Ys}Vd maxBlock,extendC;Ho lift(Yf,Zn&w,Za Jw,Ut,RNG&r Xh=Tx;Yv Xe=b-a<c-b;if(Y3 b-a,c-b)>4||c-a<3)Yb Zv keep[8]={};Z4&Qq=Xe?Tc:Tb;Z4 Cu=Vn v Lj*p=&Qq[Ln*v]Yz z=0;z<Ln;z++)keep[z]|=p[z];}Y9 l=Xe?b:a,h=Xe?c:b;V5=Xe?a:b;k<(Xe?b:c);k++)Cu(X2)Y9 p Yj,t Yj,n=0,f=0;Yv spread=extendC&&U2(16)<extendC;Zc Qs=-1;Zb d=0;d<h-l;d Bc k=Xe?l+d:h-d-1,x=X2;Yv force=keep[x>>6]>>(x&63)&1 Zp!force&&spread&&k==Qs){force=Lg Cu(x);Ve force Y6 n>=maxBlock)Yb t[n++]=x;if(spread&&((Xe?V4[x]:Uo[x])>1))Qs=k+(Xe?1:-1)Li p[a+f++]=x;Ve!n||!f)Yb if(Xe){Bx(L2+a,L2+b,p+a+f);Bx(t,t+n,p+c-n)Li{Tk(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Bx(L2+b,L2+c,p+a+n)Wk dg=0,de=0,Vk=-w.Vt(m),u=Uf(a-1),v=u;ll po=Yo[a],dc Q8 i=a;i<=c;i Bc x=i==c?Uf(c):p[i],y=Uf(i);Zj j=sr
(u,x),k=sr(v,y);dg+=Zc(j&Vg-Zc(k&Vg;de+=Zc(j Vr-Zc(k Vr;u=x;v=y;if(i==c)Xf Zc d=W9(x,i)Zp d>8)Yb Vk+=d*w.Wd[x];dc+=(po-Yo[Yh[x]])*Ta[x];po+=O[x];Ve Hv+dc>B||dg*Ko*Yi-de*2e-6-Z0*dc*Xl+Jw<=Zz*Vk)Yb Bx(p+a,p+c,L2+a);s.Qg(a,c-1);Hv+=dc;s.Gi+=dg;s.Ei+=de;s.syncGE();w.Tj(s,m,Vk);Ys}Vi B1[65536],therm,baseNoise;Vd lenG,keepG;Ho heatBath(Lk,Za Wb,Ut,Za&Wq Ya a=(W1&&U2(4)Lf)?(Yh[Bh]+1)%N:U2(N)Y9 Wx=Y3 N-a,U2(16)<keepG?V4[Z2[a]]:1+U2(lenG))Y9 b=a+Wx,V8[b-1],lo0=0,hi0=N-Wx;Zb i=a;i<b;i++Q5=Ug];lo0=Xi lo0,Kj-i+a);hi0=Y3 hi0,Qt-i+a)Yz v:V3[u]Hr Vy<a)lo0=Xi lo0,Vy+1)Yz U5)if(Vy>=b)hi0=Y3 hi0,Vy-Wx);Ve lo0>hi0)Lw l=Uf(a-1),h=Uf(b);Z4 Xn=L6){Zj z=sr(i,j);Zd Zc(z&Vg*Yi*Ko-Zc(z Vr*2.e-6;}Vj Jc=Z0*Xl*(Ux),beta0=Z0*Xl*(Uu)Vj c0=Xn(l,x)+Xn(y,h)-Xn(l,h)-Jc*Yo[a]+beta0*Yx[a];Zy Vq=Kk Vo;Za T=therm/Wb,ss=Pk W0=Ch Z1=c0+T*baseNoise*B1[Kk Vo]-Y3 2.e-3,Zz*8)Yz k=lo0;k<=hi0+Wx;k++Y6(k>=a&&k<=b)||(k<a?k:k-Wx)<lo0||(k<a?k:k-Wx)>hi0 Xu i=Uf(k-1),j=Uf(k)Vj z=Xn(i,x)+Xn(y,j)-Xn(i,j)-Jc*Yo[k]+beta0*Yx[k]Vj nx=B1[(Vq+k)Vo]*T;if(z+nx>Z1)Z1=z+nx,W0=k,ss=nx;Ve W0<0)Yb Ua=Y3 a,W0);V7=Xi b,W0)-1;Jn=W0<a?a:b;Wv;Wq=Xi 0.,ss);Ys}Vd invK,invQ Yj[12],nr Yj;Yc Uw{Vx v Bc n=Lh Qp[12];Yd{if(Xa[Wl<-1e6 Ue x=Xa[Wl-Jc*res[u]Y9 t=Y3 11,n)Zp n==12&&x<=Qp[11])Zf Y2 t&&x>Qp[Pr)Qp[t]=Qp[Pr,T3[t]=T3[Pr,t--;Qp[t]=x;T3[t]=u;n=Y3 12,n+1);}nr[v]=n;}}Vd layers;Vi Tl,Ls,recovery;Vi weightR,limitR,pruneR,B2;Ze array<ll,3>oldKey[24];Vd Uz;Vd tick,B3;Vi caution;Vd dead Cd;Vd nextK,stepK;Z6 Yq turn(K4,Zh Ud&m,Zc Xo Y6 w.Wc){Vp;Zd Wk*P4(t,p,Y8*x)Q7,Bi;Qz(p+y,Cs+y,p,Y8*x);Qz(p,t,Y8*y)Wk was=w.Vb;w.Vb+=Xo;Zc Xy=was?Pn[Ua]:0;ll o=Yo[Ua],r=Yx[Ua]Yz k=Ua;k<=V7;k++J1=X2;Z4&z=data0[v];Vy=k;Yo[Qa=o+=z.o;Yx[Qa=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Xa[k]=w.Wd[v];w.D[k]=b*Tu,Xi l,h));Pn[Qa=Xy+=w.D[k];Ve w.Vb Y6!was)fill(Pn+1,Pn+Ua+1,0)Zp!was)fill(Pn+V7+2,Pn+N+1,Xy);Vf Xo)V5=V7+2;k<=N;k++)Pn[k]+=Xo;}s.Qe;}Vd rL;Ho Lt(K4,Zh Ud&m,Za room,Ut,Zc Wo Y6 Wo==Uz)rL=2;Zc Ti=w.Vt(m);oldKey[Wo]={Hv,s.Gi,s.Ei};Z4 no=[]Wt{Yb}Y9 v=Pt,m,Ti,no)Zp v==w.X6)Yb turn(s,w,m,v);room-=v*Zz;Zc cuts[3]={Ua,Ua+Tx-Jn,Tx}Y9 g=Ch low=1e5;V5:cuts)if(k&&k<N Ya x=Z2[k-1],y=X2 Ll Vj z=Cm-.002*((e Js*Ko)-res[x]-Ba[y]Zp z<low)g=k,low=z;Ve g>0 Q5=Z2[g-1],v=Z2[g]Y9 limit=Y3 J9[u],stepK)Y9 n=Y3 invK,nr[v])Vj Z1=Wo?-Ls:0.,remain=Lh B4=Wo?-Ls-limitR*B2:0.;Za ceiling=Wo?pruneR*B2:0.;Ud more,Pf;Zc arg1=N,arg2=N;Zh Yv branch=Wo>=Uz-1&&Wo>0&&rL>Lh Xv=Z1,Hd=0.;Zc Jx=limit+n;Zc trials=Jx?nextK:Pk z0=0,Wx=1;Zc a0=Z2[g-1],b0=Z2[g];Zj Ti=Zl[a0][b0]Yz t=0;t<trials;t+=2 Ya z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;Zc i=g,j=g;if(z<limit)j=Yh[Pa[u*24+z]Vo];Y1 i=Yh[T3[z-limit]]+1;Zc Wy=Wx Zp++z0==Jx)z0=0,++Wx;if(i==j||i==j+1 Xu a=Y3 i,j),b=Xi i,j)Y9 xi=i==g?a0:Ps,yi=i==g?b0:i==N?N:Ug],xj=j==g?a0:j?Z2[j-1]:N,yj=j==g?b0:Z2[j];Zj one=Zl[xi][yj],two=Ti+(i==g?Zl[xj][yj]:Zl[xi][yi]);ll po=Yo[i],pp=Yx[i],O2=Yo[j]-po,P2=Yx[j]-pp;Zc k0=i>j?Xi a+1,b-Wy):Tu,a-Wy),k1=i>j?Y3 b-1,a+Wy):Y3 N,b+Wy)P0 k=Xw?k1:k0;if(k==a||k==b)Zf Ud h;Zc L=h.a=Y3 a,k),D=Xi b,k),C=h.b=a+b+k-L-D;h.c=D-1;if(L==Ua&&D-1==V7&&C==cuts[1]T2!w.Wc&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8)Xu xk=k?Z2[k-1]:N,yk=k<N?X2:N;Zj A=one+Zl[xj][yk]+Zl[xk][yi],Z=two+Zl[xk][yk];h.dGi=Zc(A&Xk-Zc(Z&Xk;h.dEi=Zc(A Js-Zc(Z Js;h.dC=(Yo[k]-po)*P2-(Yx[k]-pp)*O2;Za rem=room+h.dGi*Ko*Yi-Ky*h.dEi-h.dC*Z0*Xl;Zc d=w.Vt(h)Zp rem+Zz*d<=B4 Xu p=Pt,h,d,Vn z){Zd rem<=Zz*z+B4;}Lu p==w.X6||rem<=Zz*p+B4 Ue Q2=room+deltaF(s,h,1,Z0)Vj He=Q2-Zz*p;if(He<=
B4)Zf array<ll,3>Wp{Hv+h.dC,s.Gi+h.dGi,s.Ei+h.dEi}Y9 ix=Wo;Y2 ix<=Uz&&oldKey[ix]!=Wp)ix++Zp ix<=Uz T2 He>0 Y6!Y4,h))Zf turn(s,w,h,p);Ys}{Z4 weak=Vn x,Zc y Y6 x==N||y==N)Zd 0.;Za q=res[x]+Ba[y]Ll;Zd q-Cm+.002*((e Js*Ko);}Vj opt=Xi{weak(xi,yj),weak(xj,yk),weak(xk,yi)});He+=Y3 ceiling,weightR*opt)Zp He<=La Xu x=Z2[L],y=Z2[D-1]Zp tick-dead[x][y]<B3)He-=caution*B2;if(He<=La||!Y4,h)T2 He>Z1 Y6 branch)Pf=more,Xv=Z1,Hd=remain;Z1=He;more=h;remain=Q2;arg1=x;arg2=y;}Vf h.a!=more.a||h.b!=more.b||h.c!=more.c){Pf=h;Xv=He;Hd=Q2;}B4=Xi B4,La-ceiling);}}Ve more.b Y6 Lt(s,w,more,remain,L3,Wo-1))Ys dead[arg1][arg2]=tick;if(Pf.b&&rL>0){--rL;if(Lt(s,w,Pf,Hd,L3,Wo-1))Ys}}}Ud inv;inv.a=Ua;inv.c=V7;inv.b=cuts[1];inv.dC=-Kq;inv.dGi=-Jk;inv.dEi=-Jm;turn(s,w,inv,-v);Yb}Yu Survival{Zc Le=0,n Yj,X0 Yj;Yq Tj(Yw){++Le Qo Q5=X2,v=Uf(k+1)Zp n[u]&&X0[u]==v)n[u]++;Y1 n[u]=1,X0[u]=v;}}Za strength Y5 Ki n[a]&&X0[a]==b?Y3 1.,Za(n[a])/Xi Le,1)):0.;}}Wf;Yu Trellis{using U64=Zv;Ze V6 M=3841,H=8192,K=24576,J=4096;Yu Arc{Kb v,Qs;Pm Front{Zc tail,Yp;Za score;Pm Set{U64 Wp;Zc head;ll Wg;U64 sig;Pm Map{Set W2[M+1]Y9 Yt=Pk Qq[H]={};X4 W3[4][J],Yp[4][M+1];Yq W5){Yt=0;memset(Qq,0,sizeof(Qq));memset(W3,0,sizeof W3)Wk slot(U64 x){Zy g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Y2 Qq[g]&&W2[Qq[g]].Wp!=x)g=(g+1)&(H-1);Zd g Wk Cu(U64 x,U64 sig=0 Ya&i=Qq[slot(x)]Zp!i){i=++Yt;W2[i]={x,-1,0,sig}Yz H2<4;b++Lj&w=W3[b][(sig>>(b*12))&(J-1)];Yp[b][i]=w;w=i;}Cw i;}}tables[2];Front line[2][K];Arc choice Yj[K];X4 p[M]Yj;U64 Wp[512],U9[M],tag Yj,Hf[M]Y9 n=Pk W4=3840;Za Xy=0.283,Yp=Xy;Trellis(){RNG r(93979)Yz z=0;z<512;z++){Wp[z]=(Kk&~511ull)|z;if(z<505)tag[z]=Kk&~(U64(J-1)<<((z&3)*12));}}Yq save(Yw,Za Ul Y6 Ul<Yp||n>=W4||n>=M-1)Zd;Ck,p[n++]);Yp+=(.985-Xy)/W4;}Yq solve(Zk,Za Tm,Zc Wh=0,Za Z0=1.){Ck,p[n])Y9 r=n+1-Wh;Wi(U9,r,0);Wi(Hf,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->W5);x->W2[x->Cu(0)].head=0;u[0]={N,-1,0}Vj Up=Yi*Ko;Za Z1=Wm;Zc end=-1,idx=Ch Wq=0;Z4 w=[&]Y5{Zj h=Zl[a][b];Zd(h&Xk*Up-(h Js*Ky;}Y9 by[M]Qo P1 y->W5)Yz j=0;j<r;j++J1=p[j+Wh][k];U9[j]^=Wp[v];Hf[j]^=tag[v];by[j]=y->Cu(U9[j],Hf[j])Wk q=Pk ref=X2,Jd=k?Z2[k-1]:N;Wq+=w(Jd,ref)Bd[k]*Ta[ref]*Xl*Z0;Zb h=1;h<=x->Yt;h++){Set&Jf=x->W2[h]Zp Jf.head<0)Zf Zb H2<4;b++)Zb t=y->W3[b][(Jf.sig>>(12*b))&(J-1)];t;t=y->Yp[b][t]){U64 Xo=Jf.Wp^y->W2[t].Wp;Zc z=Xo&511 Zp(z&3)!=b||z>=N||Xo!=Wp[z]||lo[z]>k||hi[z]<k Ue Q2=-1e30;Zc arg Q8 i=Jf.head;i>=0;i=u[i].Yp Ql f=u[i].score+w(u[i].tail,z)Zp f>Q2)Q2=f,arg=i;}Q2-=Jf.Wg*Ta[z]*Xl*Z0;Set&to=y->W2[t];to.Wg=Jf.Wg+O[z]Zp q>=K)Zf choice[k][q]={(Kb)z,(Kb)arg};v[q]={z,to.head,Q2};to.head=q;if(t==by[r-1]Ya X0=k+1<N?Z2[Qa:N;Za f=Q2-Wq+w(z,X0)-w(ref,X0)Zp f>Z1)Z1=f,end=k,idx=q;}++q;}Ve!q)Xf Qr(Jq;Qr(x,y);Ve end<0)Zd;Z4 Cv=Z2;V5=end;k>=0;k--Lj a=choice[k][idx];idx=a.Qs;Cv[k]=a.v;Ve X3(Cv)&&scoreF(Cv)>s.F()+Wm Y6 fullCost(Cv)<=B)s.W5 Cv),Yr;Vf Z0<15.0&&Zr<Tm)solve(s,Tm,Wh,Z0*2.2);}}};Ze Trellis net;Yu Flow{Zv known Yj[8]={};X4 Qs Yj={},Lp Yj={}Y9 periods=Lh turn=1.,nov=1.,response=1.,switched=-1.;Yq observe(Yw,Za Xp Ya dif=0,Cu=0,dist=0 Qo Q5=X2,v=k==Ht?N:Z2[Qa;Zv&Qq=known[u][v/64],h=Qj(v&63);dif+=v!=Qs[u];Cu+=!(Qq&h);Qq|=h;dist+=Y3 12,abs(Lp[u]-k));Lp[u]=k;Qs[u]=v;Ve++periods==1)Zd;Za z=dif+.03*N;turn+=.2*Hn(dif)/N-turn);nov+=.2*(Cu/z-nov)Vj movement=Um dist/(9.*z)-(1.23-.46*Xp),-.55,.55);response=exp(0.5625*movement)Vj detect=nov;if(switched<0&&Xp<Tl&&Xp>=.18&&detect<0.07){switched=Xp;Tl=Xp;}}}K6;Yu Pivot{Zc mode=1
,extent=12,outer=5;Zc every=2048,Pd=5;Za heat=.35,Xy=.28;Yu Option{ll Xb;Za Wp;Zc cut,He,risk,Xo;Pm List{Option a[16]Y9 n,edge;Yq put(Option q Ya j=n++;Y2 j&&a[j-1].Wp<q.Wp)a[j]=a[j-1],--j;a[j]=q;}Pm Pick{Ud m;Zc mid=0,Xo=Lh Xn=0,Wp=0;};Vi jitter(Za amp,Zy Pc,Zc u,Qc amp*B1[((Pc^Zy(u*509+v))*0x9e3779b9u)Hp];}Yv choose(Yw,Zh Zn&w,Zc h,Ut,Za Jw,Za scatter,Zy Pc,Pick&Cv){List X1[41],Xe[41]Y9 sizes[2]={};X8 Up=Yi*Ko;Zh Yv clean=Bo+s.G>=1.;V0 f=Z2[h-1],t=Z2[h];Zy Bw=Zl[f][t]P0 n=Xw?N-h:h;Z4 groups=Xw?Xe:X1;Zb Jg=0;Jg<=Y3 n-1,extent);Jg Bc i=Xw?h+Jg:h-Jg;Zc u=Xw?Ug]:Ps Zp W9(u,h-1+Xw)>8||(!Jg&&mode==2))Zf Z4&q=groups[sizes[Xw]];q.n=0;q.edge=u Zp!Jg)q.put({0,0,h,0,0,0});Y1 Zb Wx=1;Wx<=Y3 n-Jg,outer);Wx Bc c=Xw?i+Wx:i-Wx;Ud m;Ua=Xw?h:c;Jn=i;V7=(Xw?c:h)-1 Zp!Y4,m))Xf Zc Xo=Pt,m,w.Vt(m),[]Wt{Yb}Lu Xo==w.X6 Xu p=c?Z2[c-1]:N,d=c<N?Z2[c]:N;Zy Ti=Zl[p][d]+Zl[Ps][Ug]];Zy Lq=Xw?Zl[p][t]+Zl[Ps][d]:Zl[p][Ug]]+Zl[f][d]Y9 g=Zc(Lq&Xk-Zc(Ti&Xk,r=Zc(Lq Js-Zc(Ti Js;ll money=(Yo[Tx]Bd L5*(Yx[i]Cc[Ua])-(Yx[Tx]Cc L5*(Yo[i]Bd[Ua]);q.put({money,g*Up-r*Ky-money*Z0*Xl-Xo*Zz,c,g,r,Xo});Ve q.n)++sizes[Xw];}}Zb Uh<sizes[0];a++)Zb H2<sizes[1];b++Lj&x=X1[a];Z4&y=Xe[b]Y9 u=x.edge,v=y.edge Zp(u==f&&v==t)||(mode==3&&u!=f&&v!=t))Zf Zy e=Zl[Wl Y9 g=Zc(e&Xk-Zc(Bw&Xk,r=Zc(e Js-Zc(Bw Js Vj Pg=g*Up-r*Ky+Jw;Za noise=jitter(scatter,Pc,Jq Vj Q9-Tn;Z9<x.n;i++Lj&l=x.a[i]Zp clean&&l.Wp+y.a[0].Wp<cutoff)Xf Xg<y.n;j++Lj&z=y.a[j]Zp clean&&l.Wp+z.Wp<cutoff)Xf Ud m;Ua=l.cut;V7=z.cut-1;Jn=Kt+1;m.j=Vy;Jk=g+l.He+z.He;Jm=r+l.risk+z.risk;Kq=l.Xb+z.Xb;Zc Xo=l.Xo+z.Xo;Za d=Ui,1,Z0)-Zz*Xo;if(d+Jw<=0 Ue Vb=d+Jw+noise;if(Vb>Cv.Wp)Cv={m,h,Xo,d,Vb},Q9-Tn;}}Cw Cv.mid!=0;Bb apply(K4,Zh Pick&Cv Lj&m=Cv.m;Zc h=Cv.mid;Z4 b=L2 Zp Jn<h)rotate(b+Ua,b+Jn,b+h)Zp m.j>h)rotate(b+h,b+m.j,b+Tx);Bj s.Qe;w.Tj(s,m,Cv.Xo);}Yv drive(K4,RNG&r,Za Wb,Ut Ya h=1+U2(Ht)Zp W1&&U2(8)<Pd)h=Y3 Ht,Yh[Bh]+1);Pick a;Zy Pc=Kk Zp!choose(s,w,h,L3,coins[Pc&4095]/Wb,heat/Wb,Pc,a))Yb apply(s,w,a)Zp!w.Vb)Yr;Ys}};Yc refreshValues(Yw){Zb Uh<N;++a){Ci=-1e9;Zb c:X5[a])Ci=Xi Ci,sv(a,c)*Yi V2(a,c)-Th*Ba[c]);}Bb mirror(K4,Zy Zt){Bq=!Bq;Qr(O,Ta);Qr(V3,K5);Qr(Tb,Tc);Tk(topo.Ym,topo.Qw);Vw Ya l=lo[i];lo[i]=Ht-hi[i];hi[i]=Ht-l;Cp};Qr(res[i],Ba L5;xc[i]=0;Xg<i;j++){Qr(SR[i*N+j],SR[j*N+i]);Qr(Lr[Qd,Lr[j]L5;Qr(tax[Qd,tax[j]L5;Qr(Xa[Qd,Xa[j]L5;Qr(dead[Qd,dead[j]L5;}}Zb t=0;t<W8;t Bc a Yj;Wi(a,N,-1);Ye J1=Hu[u][t]Zp v>=0)a[v]=u;}Yd Hu[u][t]=a[u];}Yn.Cf;Z4 flip=[&](Zo&x){Tk(x.p.Ym,x.p.Qw);x.Qg(0,Ht);};Qr(V4,Uo)Zp Wf.Le){Survival tmp{};tmp.Le=Wf.Le;Wi(tmp.X0,N,-1)Ub a Bc b=Wf.X0[a]Zp b>=0)tmp.X0[b]=a,tmp.n[b]=Wf.n[a];}Wf=tmp;Ve K6.periods Ya Ti Yj;Wi(Ti,N,N)Ub a++){Ti[K6.Qs[a]]=a;K6.Lp[a]=Ht-K6.Lp[a];}copy_n(Ti,N,K6.Qs)Ub a++){K6.known[a][N/64]&=~(Qj(N%64))Yz H2<a;b++Lj&x=K6.known[a][b/64];Z4&y=K6.known[b][a/64]Zp((x>>(b%64))^(y>>(a%64)))&1)x^=Qj(b%64),y^=Qj(a%64);}}}flip(s);flip(Hb);w.W5 s)Qo)Pn[Qa=Pn[k]+w.D[k];Z9<Jo;i++)Tk(net.p[i],net.p[i]+N)Y9 lower Yj,upper Yj;Ye Ya a=Kj,b=Qt Yz v:V3[u])a=Xi a,Vy+1)Yz U5)b=Y3 b,Vy-1);lower[u]=a;upper[u]=b;}X8 local=.47,dis=.65,Xb=.72;Yd Vx v++Hr Xa[Wl>-100. Ya i=Kt,j=Vy;Z4 penalty=Vn a,Pi,Zc d Ya W0=k-(d<k)Vj charge=Za((Yo[k]Bd[d])*Ta[a]-(Yx[k]Cc[d])*O[a])*Xl;Zc Wy=Tu,Xi lower[a]-W0,W0-upper[a]));Zd Xb*Um charge,-.4*B2,2.*B2)+dis*B2*Y3 1.,.24*Wy);}Vj fee=Y3 penalty(u,j,i),penalty(v,Be,j));Xa[Wl=sv(Jq*Yi-Tz(Jq-.075*Ty-local*(fee+B2*.55*abs(i-j)/N);}Jt;Yg++u)Hc(s,u);J4;}Ze V6 archEvery=32,archLen=5;Ze constexpr Za archStart=.29
,archHeat=1.3;Ho arch(K4,RNG&r,Za Wb,Ut Q5=U2(N)Zp W1&&U2(3)Lf)u=Bh Y9 v=L4[U2(32)]Vo;if(U2(3)Lf&&nr[u]){v=u;u=T3[U2(Y3 nr[v],5))]Wk b=Kt+1,c=Vy Zp b+2>c)Lw l=Y3 b,1+U2(archLen)),q=Y3 N-c,1+U2(archLen)Lu U2(2))l=Uo[u]Zp U2(2))q=V4[v]Y9 a=b-l,d=c+q;if(a<0||d>N)Lw lo0=Xi{b+1,Kj-4,Vu-5}),hi0=Y3{c-1,Qt+6,Vm+5}Lu hi0<lo0)Yb ll L=Uu,R=Yo[d]Bd[c],P=Ux,Q=Yx[d]Cc[c]Y9 V8[d-1],i=a?Z2[a-1]:N,j=d==N?N:Z2[d],f=Z2[b],t=Z2[c-1];Zy Cu=Zl[i][f]+Zl[t][j]+Zl[Wl;Zy sub=Zl[i][x]+Zl[u][f]+Zl[t][v]+Zl[y][j]Vj temp=archHeat/Wb;Za Z1=0;Pivot::Pick Cv;Zb h=lo0;h<=hi0;h Bc k=Z2[h-1],z=Z2[h];Zy A=Cu+Zl[k][x]+Zl[y][z],B0=sub+Zl[k][z];Ud m;T4=b;m.j=c;V7=d-1;Jk=Zc(A&Xk-Zc(B0&Xk;Jm=Zc(A Js-Zc(B0 Js;Kq=(Yo[h]Bd[b])*P-(Yx[h]Cc[b])*L+(Yx[c]Cc[h])*R-(Yo[c]Bd[h])*Q;Za Hd=coins[Kk&4095]*temp;Za raw=Jk*Yi*Ko-Jm*2.e-6-Kq*Z0*Xl+Hd;if(raw+Zz*w.Vt(m)<=Z1)Zf Ud p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;Z4 no=[]Wt{Yb}Y9 X1=Pt,p,w.Vt(p),no)Zp X1==w.X6 Xu Xe=Pt,p2,w.Vt(p2),no)Zp Xe==w.X6 Ue Xo=Ui,1,Z0)+Hd-Zz*(X1+Xe)Zp Xo<=Z1||!Y4,p)||!Y4,p2))Zf Z1=Xo;Cv={m,h,X1+Xe,Xo,Xo};Ve!Cv.mid)Yb Pivot::apply(s,w,Cv)Zp!w.Vb)Yr;Ys}Yu Drift{Kb lag[32]Yj;Zc at=Lh ema=Ch observe(Yw,Zc n,Za goal,Zc Kx,Za To,Za Jc Ya different=0,index=at++%n;Vw Q5=Ug],v=Uf(Be);different+=lag[index][u]!=v;lag[index][u]=v;Ve at<=n)Zd 1.;Za B5=(different+.05*N)/(Kx+.05*N)Vj ref=(N*(1.-exp(-To*8192*n*.46/N))+.05*N)/(goal+.05*N)Vj rel=Um B5/ref,.35,2.5)Zp ema<0)ema=rel;ema+=.17*(rel-ema);Zd pow(ema,Jc);}}drift;Yc anneal(Zk,X7,Kg,Za heat=Uk,Za mu0=Bp Y6 heat>.5&&N>=50)Ha(Qy+s.G));X8 curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;V0 mode=1,Y0=4,Pd=6;X8 factor=2.09,initprice=0.71,pEnd=0.747;scan=2;term=.6;Za qq=1./Tf;Jv=29000/(qq*100+.002);U6){xc[i]=0;Xg<N;++j)Lr[Qd=Zc(Jv*(qq*sv(i,j)-Tz(i,j)));}Jv*=Xl;X8 live=0.874,kept=1.4,rho=.27,K8=.05;Za ema=-1;Zc hist Yj;Vw)hist[Ug]]=Uf(Be);V0 chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Za&d:B1 Ql u=(Zu(1048576)+.5)/1048576.;d=-log(-log(u));}weightR=.9;limitR=.5;pruneR=.7;B2=Uv;layers=7;recovery=2.18;nextK=30;stepK=5;Tl=.34;X8 grantW=0.76,gateW=1,radiusW=1.5;V0 freq=8;caution=.6;B3=17;X8 lose=2.52;invK=stepK;if(invK&&N>=50)Uw Vj Xp=0;X8 ramp=lose*1.875,pivot=.018;V0 liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Z9<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP=5;conf=1.5;Jd=.06;rent=.05;Zh Yv adapt=N>=20,Xq=heat>0.5;if(Xq){W8=Yn.slot=0;Wi(V4,N,1);Wi(Uo,N,1);}Za Vh=0.001+38.0*Y3 0.01,Yi)Vj T0=adapt?Vh*(Xq?0.38:0.135):heat*Pe(s,Va,1)Vj Tend=adapt?Vh*0.055:T0*1e-4;Za Wb=Uk/T0,adj=Bp;long X0=Lh Xy=Zr,invDur=Uk/Xi 1e-9,Zx-Xy);Yr;long U0=0,Vc=0;Zn Q1;Zo peak;Za Hg=-Z8;Zc arcs=0 Zi Zh Z4&Qq:K5)arcs+=Zc(Qq Yl);Zh Zy Zt=N<50?0u:(4*arcs<N?6:13);V0 fq=15-mode;if(Zt){initQ(Zt);Yg++u)Hc(s,u);}Yv Tp=Hw&&Hv<=B;if(Tp){Wi(Q1.Wd,N,4);Q1.W5 s);Q1.Wc=Lg Yd if(Kj||Qt!=Ht)Q1.Wc=Zs}Za control=Uk;Zc Wr=0;X8 extra=(Hw)?initialExtraPrice(s):Bp;Za Zz=Bp,Z0=Uk;Z4 Tq=[&](){Tp=false Zp!Hx)Zd;Z4 p=Ja(Z2)Zp X3(p)&&Uy<=B)s.W5 p);Y1 s=Hb;Hx=0;Yr;}Vj nextMerge=.625;Za reflect=.45;constexpr Za sens=.92,goalTune=1.1,startLag=.28;V6 tau=15;Ze Pivot dual;RNG pivotRng(Va.s^0xabb195c18ULL)Zi;;Vc++Y6(Vc&255)Lf Ql t=Zr;tick=1+B3+Zc(Vc>>10)L8*invDur;Xp=Ul;if(Tp&&Ul>=reflect&&Ul<.956&&!(Vc&16383)){reflect+=.25;mirror(s,Q1,Zt);Hg=-1e20;Z4 invert=[](Z4 Qq Ya Qs Yj;Wi(Qs,N,-1);Vw)if(Qq[i]>=0)Qs[Qq[i]]=i;copy_n(Qs,N,Qq);};invert(hist);Yk<Y3 tau,drift.at);k++)invert(drift.lag[k]);Ve Tp&&
Ul>=archStart&&!(Vc&(archEvery-1)))Xg<Xi 1,256/archEvery);j++)U0+=arch(s,Q1,Va,Wb,L3)Zp Tp&&dual.mode&&Ul>=dual.Xy&&Ul<.982&&!(Vc&(dual.every-1))&&dual.drive(s,Q1,pivotRng,Wb,L3))++U0;if(Hw&&Ul>=.08+Wf.Le*.15)Wf.Tj(s)Zp Hw&&!(Vc&16383))K6.observe(s,Ul)Zp Hw Y6!Jo&&Ul>=net.Yp){Ha(Yi);Jt;}net.save(s,Ul);Ve Hw&&Ul>=nextMerge&&Ul<.975&&!U4){nextMerge+=.085;Zo b=Hb;Za f=Wa;net.solve(b,Zx,Tu,Jo-960)Lu Wa>f+Wm&&Wa-s.F()+Zz*Hx>(Z0-1)*(Hb.Xb-Hv)*Xl){s=Hb;if(Tp){Hx=0;Q1.W5 s);}}Ve N>=20&&(Vc&16383)Lf Y6!Vc||(Vc&Vg==0)J4;Ve Zt Y6 Cy)updateCoalitions(s,Va)Zp Xq&&(Vc&4095)Lf Ql f=s.F(Lu f>Hg){peak=s;Hg=f;Ve(Vc&Vg==0){Yn.save(peak);Hg=-Z8;}Ve(Vc&511)Lf Q5=Jl Vc>>8)%N);rerank(s,u);rerank(s,(u+1)%N);Hc(s,u);Hc(s,(u+1)%N);fillQ(u,Zt);fillQ((u+1)%N,Zt);Ve Xq)Z0=Uk+initprice*extra*Xi Bp,Uk-Ul/pEnd);Vf mu0>Bp)Z0=Uk+mu0*Xi Bp,Uk-1.2*Ul);Ve Tp Ql u=Ul/stopsoft;if(u>=Uk)Tq();Y1{if(Vc&&!Hx)++Wr;if(Vc&&Cy){control=Um control*exp(.10*(CH*.18-Wr/32.0)),.04,4.0);Wr=0 Zp!Q1.Wc&&(Vc Vo)Lf)Q1.adjust(s);}Zz=Vh*.075*.25*control*pow(2.0/.075,u*u);}Ve adapt&&Vc&&Cy Ql rate=(U0-X0)/8192.0;Za decay=Zt&&Xq?fade:0.01;Za To=factor*(Zt?1.2:Uk)*(Xq?0.019:0.003)*pow(decay,Ul*(1+curve*(1-Ul))*cooldown)Y9 changes=0;Vw Ya&h=hist[Ug]],v=Uf(Be);changes+=h!=v;h=v;}Za goal=N*(1-exp(-kept*To*8192/N))Vj B5=changes/(goal+.02)Zp Hw){B5*=K6.response;if(Ul>=startLag)B5*=goalTune*drift.observe(s,tau,goal,changes,To,sens);Ve ema<0)ema=B5;ema+=(B5-ema)*rho;Za step=Um-K8*log(.025+live*ema+(1-live)*rate/(To+1e-6)),-.06,.06);adj=Um adj+step,-1.8,Uk);X0=U0;}Wb=Uk/(T0*pow(Tend/T0,Ul)*exp(adj));}Ls=recovery/Wb;Ud m;Za Wq=-1;if(Zt&&Vc%GRate==0 Y6!heatBath(J2,Wb,Z0,Tp?Zz:0,Wq))Zf}Vf Zt&&(Va.s>>60)<(Zy)mode Y6!((Va.s&7)?braid(J2,Y0,Pd):four(J2,Y0,Pd)))Zf}Vf Zt&&Jl Va.s>>60))<mode+fq Y6 Wt(Va.s>>48&15)<chance Y6!fan(J2,Wb,L3*Y3 10,Hx),Wq))Zf}Vf!quick(J2))Zf}Vf!propose(J2,Zt)Ue d=Ui,1,Z0)Zp Tp Ya Ti=Q1.Vt(m)Vj Jw=H9;Z4 rescue=[&]Hn bump Y6 Xx||Xp<pivot)Zd;Za grant=Jw*(lose+Xp*Xp*ramp)Zp Xp>=Tl+.01&&d+grant<=bump&&Jl Va.s>>34)&15)<freq Y6 d+grant+radiusW*B2<=bump)Zd;Z4 loss=[&]Y5{if(a<0||b>=N)Zd 0.;Zc V8[b]Ll;Zd res[x]+Ba[y]-Cm+(e Js*Ky;}Vj opt=Xi{loss(Ua-1,Jn),loss(V7,Ua),loss(Jn-1,Tx)});grant=gateW*grant+grantW*opt;Ve d+grant>bump&&Y4,m)){Uz=Xp>=Tl?layers:Pl(Lt(s,Q1,m,d+Jw,L3,Uz)){++U0 Zp!Hx)Yr;}}}Zp d+Jw+Zz*Ti<=0){rescue(0);Zf}Z4 We=Vn x){Zd d+Jw<=Zz*x;}Y9 Xo=Q1.Vk(s,m,Ti,We)Zp Xo==Zn::X6||We(Xo)Y6!Xx&&Xp>=pivot Ya z0=Z2[Ua],z1=Z2[Jn]Y9 pay=Q1.Wc?0:Q1.Xa[Ua]*Q1.Xc(z0,Ua+Tx-Jn)+Q1.Xa[Jn]*Q1.Xc(z1,Ua);rescue(Zz*(pay-Ti));}Zf Ve!(Xx==2?fourPrec(Qb:Xx?K9(Qb:Y4,m))Y6!Xx&&Zc(Va.s>>50&15)<liftR&&lift(s,m,Q1,Jw,L3,Va)){U0++Zp!Hx)Yr;}Zf Ve!Xx)turn(s,Q1,m,Xo);Y1{Vp;Q1.Tj(s,m,Xo);}}Y1{if(d<0&&d+(H9)<=0 T2!Je(Qb)Zf Vp;}U0++Zp!Hx&&(d>0||Tp||Z0!=Uk)&&Hv<=B)Yr;}Tq();Yr;W1=0;}Ze uint16_t Kc Cd;Vd Vl=0;Yc buildNetEdges(Y6!Jo){Vl=0;Zd;}U6)memset(Kc[i],0,sizeof(uint16_t)*N)Yz r=0;r<Jo;++r){Zh X4*Qq=net.p[r];Yk+1<Hy)Kc[Qq[k]][Qq[Qa]++;}Vl=Jo;}Lv Kd Y5{if(a<0||b<0||a>=N||b>=N||!Vl)Zd Bp;Zd Y3 Uk,Za(Kc[a][b])/Vl);}Yu Band{using U64=Zv;Yu Kp{U64 a,b;Kp operator&(Kp x)Ki{a&x.a,b&x.b};}Kp operator|(Kp x)Ki{a|x.a,b|x.b};}Yq mark(Pi){Pv|=Qj(k&63);}Yq del(Pi){Pv&=~(Qj(k&63))Wk W3()Ki a?Xm(a):64+Xm(b)Wk pop(Y6 a Ya i=Xm(a);a&=a-1;Zd i Wk i=Xm(b)+64;b&=b-1;Zd i;}Yv has(Pi)Ki(Pv>>(k&63))&1 Wk Yt()Ki B6(a)+B6(b);}operator Yv()Ki a||b;}};Ze Kp Y7(Zc i){Zd{i<64?(Qj i)-1:Hq,i<=64?0ULL:(Qj(i-64))-1};}Ze V6 M=128,H=1<<16,W=1024,K=24;Yu Job{Zc
at,to,early,late,Jf,X0,Wx,Zx;ll o,p;Kp V3,pref;Pm Line{Kp rem,due;Zc tm,X0;Zy hash;Za Xn;ll dC;Pm Ed{Za raw,f;Zy code;Zc src;Kb Ke;ll dC;Pm Back{Kb father,Ke;}Y9 Y0=244,degree=15,Jx=112,cap=6;Za V9=1.;Za fee=0.188,noise=.044,alpha0=.24,disp=.12;Zc cutbin[W*(K+8)]Vj margin=.11,bins=126;Za noise0[4096]Vj wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Yj={}Y9 tries=5,land=2;Za breadth=1.04,capRange=.6,wide=1.4;H1>select(Cg Ya n=Y3{N,126,Jx/2+Zu(Jx)}Lu Qm>=chance Ya Xy=Zu(N-n+1)Zp Zu(5)Lf)Xy=Zu(2)?0:N-n;Wi(brk,N,1);Zd{Xy,Xy+n}Wk Yt=Y3 land,(n+10)/11)Vj Hh=Uv,cash Yj,Q2 Yj;Zc Kz Yj,Pg[2]Y9 X1=N,Xe Q8 i=1;i<N;i Bc a=Ps,b=Ug]Vj ev=sv(Qx*Yi-Tz(Qx;cash[i]=(ev-grip*(res[a]+Ba[b]))/Hh+mix*(Vl?Kd(Qx:Wf.strength(Qx);Kz[i-1]=i;}cash[0]=.5;Za g=1.e6;Zc W3=Zu(N),Xv=Zu(N)Yz r=0;r<tries;r Bc i=1+Zu(Ht),a=Ps Y9 num=Y3 J9[a],14)Zp!num Xu u=X5[a][Zu(num)]Y9 j=Kt Zp!j||abs(j-i)<n/6||abs(j-i)>capRange*N Ue b=cash[i]+cash[j]+(res[a]+Ba[u]-sv(a,u)*Yi+Tz(a,u))/Hh;if(b<g)W3=i,Xv=j,g=b;}Pg[0]=W3;Pg[1]=Xv;Za fuzz=wobble*(.5+Qm)Vj w=wide*Y3 N,Xi n,Zc(n*(1+Qm))))Yz i=1;i<N;++i Ya d=N;Xg<Yt;j++)d=Y3 d,abs(i-Pg[j]))Vj z=(d*Yt-.42*n)/w;Za near=z;Q2[i]=near+breadth*cash[i]-fuzz*B1[X9 Vo];brk[i-1]=0;}Ka(Kz,Kz+n-1,Kz+Ht,[&]Y5{Zd Q2[a]<Q2[b];});Yk<n-1;k Bc i=Kz[k];X1=Y3 i,X1);Xe=Xi i,Xe);brk[i-1]=1;}X1=Tu,X1-1);Xe=Y3 N,Xe+1)Zp X1<n/6)X1=Pl(N-Xe<n/6)Xe=N;Zd{X1,Xe}Wk Hi=0,tab[H]={},loc[H],own Yj,Jh[M],Uq;Zy Wp[M]Vj Xn[M][M],share[M],Jd[M],Up,Hh;ll po[M],pp[M]Y9 pi[M];Job Ke[M];Ed Pb[W*(K+8)];Line Xz[W],after[W];Back route[M][W];Band(){RNG gen(212733)Zi Z4&x:Wp)x=gen.Yp();}Za w Y5 Zh{Zj e=Zl[a][b];Zd(e&Xk*Up-(e Js*Ky;}Yq prepare(Cg,Zc l,Zc r,Yv T9){Hh=Uv;Up=Yi*Ko;Zc m=0;Wi(own,N,-1)Yz i=l;i<r;Ya j=Be;Y2 j<r&&!brk[j-1])++j;Job&z=Ke[m++];z.at=i;z.to=j;i=j;}Uq=m;if(T9)Tk(Ke,Ke+m);po[0]=pp[0]=pi[0]=0;Z9<m;i++Lj&z=Ke[i]Y9 a=z.at,b=z.to;Zc low=0,Hg=N;Wu Q5=X2;own[u]=i;low=Xi low,Kj-k+a);Hg=Y3 Hg,Qt-k+a);}z.Wx=b-a;z.early=T9?r-Hg-z.Wx:low-l;z.late=T9?r-low-z.Wx:Hg-l;z.o=Uu;z.p=Ux Zp T9)Qr(z.o,z.p);z.Jf=Z2[T9?b-1:a];z.X0=Z2[T9?a:b-1];po[Be]=po[i]+z.o;pp[Be]=pp[i]+z.p;pi[Be]=pi[i]+z.Wx;Jh[i]=i;}sort(Jh,Jh+m,L6){Zd Ke[i].late<Ke[j].late;});Z9<m;i++)Ke[Jh[i]].Zx=i;Zc Vt=l?Z2[l-1]:N,Yp=r<N?Z2[r]:N;Ke[m].X0=T9?Yp:Vt;Ke[m].Jf=T9?Vt:Yp;Z4 arc=[&]Y5{Zd T9?w(b,a):w(Qx;}Yz Uh<=m;a++Q5=Ke[a].X0,b=a==m?0:a+1,v=Ke[b].Jf;Za z=arc(Jq;Jd[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(T9?Ba[u]-res[v]:res[u]-Ba[v]))+alpha0*(T9?Ba[u]:res[u]));}Z9<=m;i++){Job&d=Ke[i];d.pref={};d.V3={}Zp i<m)V5=d.at;k<d.to;k++J1=X2 Yz a:(T9?K5[v]:Vz)Hr own[a]>=0&&own[a]!=i)d.V3.mark(own[a]);}Za Qp[K]Y9 nn=0,ind[K]Y9 k=i==m?0:Be;Xg<=m;j++Ql Vk=arc(d.X0,Ke[j].Jf)-Jd[j]+share[j?j-1:m]-share[i];Xn[Qd=Vk/Hh;if(Vl&&j!=m&&j!=i&&j!=k Ql ns=T9?Kd(Ke[j].Jf,d.X0):Kd(d.X0,Ke[j].Jf)Zp ns>0.01)Vk+=0.12*Hh*ns;Ve j==m||j==i||j==k Ue z=Vk-disp*Hh*(.014*abs(pi[k]-pi[j])+.2*Y3 4,Xi{0,Ke[j].early-pi[k],pi[k]-Ke[j].late}))Lu nn==degree&&Qp[nn-1]>=z Xu t=Y3 nn,degree-1);Y2 t&&Qp[Pr<z)Qp[t]=Qp[Pr,ind[t]=ind[Pr,--t;Qp[t]=z;ind[t]=j;nn=Y3 nn+1,degree);}Xg<nn;j++)d.pref.mark(ind[j]);}}Yq scan(Zk,X7,Zc l,Zc r,Yv T9,Za Tm){prepare(s,Va,l,r,T9)Y9 m=Uq;Line*x=Xz,*y=after;x[0]={Y7(m),Y7(m),0,m,0,0,0}Y9 n=1,Z1=-1,ix=Lh Hg=Tn,hiI=Tn,low=-1.;Zc owner=0,id0=Ch ev=fee*Hh*(.4+1.2*Qm),eta=noise*Hh*1.7*Qm Vj inv=V9*Xl/Hh;ev/=Hh;eta/=Hh;Z9<4096;i++)noise0[i]=eta*B1[X9 Vo];Yk<m&&n;k++P1 Zc num=0;Hi++Y9 Ph[256]={}Vj floor=low-margin;Kp suffix={~Y7(k+1).a&Y7(m).a,~
Y7(k+1).b&Y7(m).b}Yz j=0;j<n;j++Lj&t=x[j];Kp a=t.rem;Zc w=Jh[t.due.W3()],expires=Ke[w].late,at=t.tm;if(expires<at Xu v=t.X0;Kp heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Y9 gaps=heads.Yt();Kp K0=(heads|Ke[v].pref)&a;Zc Bw=heads.W3(Lu Bw+1<m&&a.has(Bw+1))K0.mark(Bw+1)Zp expires==at)K0={},K0.mark(w);Y2 K0 Ya i=K0.pop();Z4&z=Ke[i]Zp z.early>at||z.late<at||(i!=w&&expires<at+z.Wx)||(z.V3&a)Xu g=gaps+Zc(i&&a.has(i-1))+Zc(a.has(Be))-1;if(g>cap)Zf ll C=Pl(i!=Bw){Kp b=a&Y7(i);Y2 b Q5=b.W3()Y9 e;if(u<64){U64 U9=(~b.a)&(Hq<<u)Zp U9){e=Xm(U9);b.a&=(Hq<<e)Li{e=64;b.a=0;}}Y1{U64 U9=(~b.b)&(Hq<<(u-64));e=64+Xm(U9);b.b&=(Hq<<(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}ll ndC=t.dC+C;Za d=t.Xn+Xn[v][i]-C*inv;Kp tail=a;tail.del(i)Zp tail.a==suffix.a&&tail.b==suffix.b Ql cs=d+Xn[i][Qa Zp Hv+ndC<=B Y6 cs>Hg)Hg=cs,Z1=k,owner=j,id0=i;}Vf cs>hiI)hiI=cs;}Zy h=t.hash^Wp[i]Y9 b=(h+Wp[i]*13585u)Hp;Za fit=d-ev*g+noise0[X9&4095]Zp fit<floor&&n>Y0/2&&h!=0 Xu e;if(tab[b]==Hi&&Pb[loc[b]].code==h&&Pb[loc[b]].Ke==i){e=loc[b]Zp d<=Pb[e].raw)Zf Ph[cutbin[e]]--Li tab[b]=Hi,loc[b]=e=num++Y9 bin=84+Zc(Um(fit-low)*bins,-84.,171.));Ph[bin]++;cutbin[e]=bin;Pb[e]={d,fit,h,j,(Kb)i,ndC};}}Zc cap=Y0,Hj=255;Y2 Hj>0&&cap>Ph[Hj])cap-=Ph[Hj--]Zp num>=Y0)low+=(Hj-84)/bins;Y1 low=Xi-2.5,low-.2);n Q8 Uh<num&&n<Y0;a Bc b=cutbin[a]Zp b<Hj||(b==Hj&&--cap<0)Xu j=n++;Z4&c=Pb[a]Y9 i=c.Ke;Z4&z=Ke[i];Z4&t=y[j];t=x[c.src];route[k][j]={(Kb)c.src,(Kb)i};t.Xn=c.raw;t.rem.del(i);t.due.del(z.Zx);t.tm+=z.Wx;t.X0=i;t.hash=c.code;t.dC=c.dC;}Qr(x,y);Ve Z1>=0 Ya ids[M];ids[Z1]=id0;ix=owner;V5=Z1-1;k>=0;k--Lj z=route[k][ix];ids[k]=z.Ke;ix=z.father;}Z4 p=Z2;Zc a=T9?r-pi[Z1+1]:l;Yk<=Z1;k++Lj&z=Ke[ids[T9?Z1-k:k]]Yz j=z.at;j<z.to;j++)p[a++]=Z2[j];Ve!X3(p))Zd;if(Uy>B)Pw;Y1{V9=Xi 1.,V9*.91)Zp scoreF(p)>s.F()+Tn){s.W5 p);Yr Zp Jo<Trellis::M-1)Ck,net.p[Jo++]);}}}Vf hiI>Tn)Pw;}Yq apply(Zk,X7,Za Tm){Y2 Zr<Tm Lj[l,r]=select(s,Va)Y9 a=r-l;scan(s,Va,l,l+a,Zu(2),Tm);}}};Yc polish(Zk,Kg){Z7>firstSucc(N),lastPred(N);Yv Hk=Lg Y2 Hk&&Zr<Zx){Hk=Zs Zb Uh<N&&Zr<Zx;a++)Zb Wx=1;Wx<=4;Wx++)Zb dir=0;dir<2;dir++)Zb d=1;d<N;d++){Ud m;Xx=Pl(dir==0){T4=a+Wx;V7=Jn+d-1 Li{Jn=a;V7=a+Wx-1;Ua=a-d;Ve Ua<0||V7>=N||Jn>V7)Xf Wv Zp Ui,1)>Wm&&Je(Qb){Vp;Hk=Lg}Ve Zr>=Zx)Xf U6 Ya fs=N,lp=-1;Cb:K5[Ug]])fs=Y3 fs,Vy)Yz u:V3[Ug]])lp=Xi lp,Kt);firstSucc[i]=fs;lastPred[i]=lp;}Zb Uh+2<N&&Zr<Zx;++a Ya x=Z2[a],cMax=Y3{Ht,hi[x],firstSucc[a]-1})Yz c=a+2;c<=cMax;++c Ya y=Z2[c]Zp lo[y]>a||lastPred[c]>=a)Zf Ud m{};Xx=1;T4=-1;V7=c;deltaSwap(Qb Zp Ui,1)>Wm&&Tg(Qb){Vp;Hk=Lg Xf}}}}Yr;Bb Qu(Zo&Qh,Q6&Wn){Zo Qi;Qi.W5 Wn);Yv improves=Qh.Xb>B?Qi.Xb<Qh.Xb:Qi.Xb<=B&&Qi.F()>Qh.F()+Wm;if(improves&&X3(Wn)){Qh=Lz(Qi);Yy(Qh);}Bb mergeChains(Zk,X7,Zc X1,Zc Xe,Za Hl){Yu Chain{Z7>jobs,required;Zg<ll>Wg{0};}Ur[2];Z7>color(N,-1),Qp(N,0)Y9 Xw=0;V0 run=1+Zu(6)Yz k=X1;k<Xe;Ya Tm=Y3 Xe,k+1+Zu(run))Zi;k<Tm;++k J1=X2;Chain&c=Ur[Xw];color[v]=Xw;c Qk.K3;Qp[v]=Zc(c Qk Yl);c.Wg.Zm c.Wg.Hs+Ks);}Xw^=1;Ve T5.Xr)Zd;Zb d=0;d<2;++d)Cb:Ur[d]Qk Ya need Q8 u:Vz)if(color[u]==1-d)need=Xi need,Qp[u]);Ur[d].required.Zm need);}V0 n0=Ur[0]Qk Yl,n1=T5 Yl,Tr=2*(n1+1);X8 Xj=-1e100;Ly>dp((n0+1)*Tr,Xj);Zg<Zy char>Q3(dp Yl,0);V0 Vt=Uf(X1-1),after=Uf(Xe);X8 gainWeight=Qy+s.G);Z4 arc=Vn u,Qc gainWeight*sv(Jq V2(Jq;};dp[0]=dp[1]=0;Z9<=n0;++i)Xg<=n1;++j Ya Wh=i*Tr+2*j,k=X1+i+j;if(dp[Wh]==Xj&&dp[Wh+1]==Xj Xu prev0=i?Ur[0]Qk[i-1]:Vt,prev1=j?T5[j-1]:Vt;ll Lm=L0+Yo[X1]+Ur[0].Wg[i]+Ur[1].Wg[j]Yz d=0;d<2;++d Ya h=d?j:i
,other=d?i:j;Zh Chain&c=Ur[d]Zp h==Zc(c Qk Yl)||c.required[h]>other Xu v=c Qk[h]Zp k<Vu||k>Vm Ue f0=dp[Wh]+arc(prev0,v),f1=dp[Wh+1]+arc(prev1,v)Y9 dest=d?Wh+3:Wh+Tr;dp[Lx=Xi f0,f1)-Hl*Za(Lm*Vv)/B;Q3[Lx=f1>f0;}}Zc i=n0,j=n1,off=i*Tr+2*j;Zc d=dp[off+1]+arc(T5.Hs,after)>dp[off]+arc(Ur[0]Qk.Hs,after);Z7>p=Z2;V5=Xe-1;k>=X1;--k Ya Qs=Q3[i*Tr+2*j+d];Kr=d?T5[--j]:Ur[0]Qk[--i];d=Qs;}Qu(s,p);Bb Hm(Zk,X7,Zc Y0,Zc maxRun,Za Hl,Kg){Yu Unit{Zc B7,end,B8,latest;ll Wg,Z0;};Zg<Unit>Uq;Z7>owner(N)Ub Ya b=Y3 N,a+1+Zu(maxRun));Unit u{a,b,0,N,Uu,Ux}Yz h=a;h<b;++h J1=Z2[h];owner[v]=Uq Yl;u.B8=Xi u.B8,Vu-(h-a));u.latest=Y3 u.latest,Vm-(h-a));}Uq.Zm u);a=b;}V0 n=Uq Yl;Y0=Y3 Y0,n);V0 masks=1<<(Y0-1),Jx=2*Y0,W2=masks*Jx;X8 Xj=-1e100;Z7>needed(n*Y0,0)Yz Xz=0;Xz<n;++Xz)Zb t=0;t<Y0&&Xz+t<n;++t){Zh Unit&u=Uq[Xz+t]Yz h=u.B7;h<u.end;++h)Zb p:V3[Z2[h]]Ya idx=owner[p]Zp idx>=Xz&&idx!=Xz+t)needed[Xz*Y0+t]|=1<<(idx-Xz);}}X8 Up=Qy+s.G);Ly>link(n*(4*Y0+1))Yz Uh<n;++a)Zb b=Tu,a-2*Y0);b<Y3 n,a+2*Y0+1);++b Ya x=Z2[Uq[a].end-1],y=Z2[Uq[b].B7];link[a*(4*Y0+1)+2*Y0+b-a]=Up*sv(x,y)V2(x,y);}Ly>dp(W2,Xj),Yp(W2);Zg<Zy Kb>back((n+1)*W2);Z7>Yt(masks),advance(1<<Y0)Cl<masks;++m)Yt[m]=Yt[m>>1]+(m&1)Cl<(1<<Y0);++m)advance[m]=(m&1)?1+advance[m>>1]:0;dp[Y0-1]Q8 Ji=0;Ji<n;++Ji Y6(Ji&7)Lf&&J3;fill(Yp.Ym,Yp.Qw,Xj)Yz m=0;m<masks;++m Ya Xz=Ji-Yt[m]Zp Xz<0||Xz>=n Xu Jj=m<<1;if(n-Xz<Y0&&(Jj>>(n-Xz))Xu W0=Uq[Xz].B7;ll Lm=L0+Yo[W0]Yz U9=Jj;U9;U9&=U9-1){Zh Z4&u=Uq[Xz+Xs(U9)];W0+=u.end-u.B7;Lm+=u.Wg Wk Jy=((1<<Y3 Y0,n-Xz))-1)&~Jj Zi;Jy;Jy&=Jy-1 Ya t=Xs(Jy),b=Xz+t Zp(needed[Xz*Y0+t]&~Jj)||W0<Uq[b].B8||W0>Uq[b].latest Xu combined=Jj|(1<<t),Jg=advance[combined],dest=(combined>>(Jg+1))*Jx+Y0+t-Jg;Za Z1=Xj;Zc Jd Q8 z=0;z<Jx;++z Ql Q2=dp[m*Jx+z]Zp Q2==Xj Xu a=Xz+z-Y0;if(a>=0)Q2+=link[a*(4*Y0+1)+2*Y0+b-a]Zp Q2>Z1){Z1=Q2;Jd=m*Jx+z;}Ve Z1==Xj)Zf Z1-=Hl*Za(Lm*Uq[b].Z0)/B;if(Z1>Yp[Lx){Yp[Lx=Z1;back[(Ji+1)*W2+Lx=Jd;}}}dp.Qr(Yp)Wk z=max_element(dp.Ym,dp.Ym+Jx)-dp.Ym Zp dp[z]==Xj)Zd;Z7>p(N)Y9 end=N;Zb Ji=n;Ji>0;--Ji Ya Xz=Ji-Yt[z/Jx],idx=Xz+z%Jx-Y0;Zh Z4&u=Uq[idx];end-=u.end-u.B7;Bx(L2+u.B7,L2+u.end,p.Ym+end);z=back[Ji*W2+z];}Qu(s,p);Bb exactBudget(Zk Y6 N>18||Hv<=B)Zd;T8,L0),Z1(W4,B+1);Zg<Zy char>Q3(W4);Z7>need(N,0)Jp)Zb p:Vz)Jr|=1<<p;Z1[0]Q8 Vq=0;Vq<W4;++Vq Y6 Vq)Lm[Vq]=Lm[Vq&(Vq-1)]+O[Xs(Vq)]Zp Z1[Vq]>B Xu W0=Q4(Vq)Yz X1=(W4-1)^Vq;X1;X1&=X1-1 J1=Xs(X1)Zp(Jr&~Vq)||W0<Vu||W0>Vm)Zf ll Xb=Z1[Vq]+Lm[Vq]*Ww Y9 dest=Vq|Bf Zp Xb<Z1[Lx){Z1[Lx=Xb;Q3[Lx=v;}}Ve Z1.Hs<=B){Z7>p(N)Y9 Vq=W4-1;P3=Q3[Vq];Vq^=1<<Kr;}s.W5 p);Yr;}Wz F>Yc bisectDP(Zk,Kg,F&&Us Ql lP=Uk,hP=-Uk,Z0=Uk;Zb it=0;it<10&&Zr<Zx;++it Ql Up=Qy+(U4?s.G:Hb.G));Z4 p=Us(Up,Z0)Zp p.Xr)Xf ll c=Uy Vj pB=Wa;Qu(s,p)Zp c>B){lP=Z0;Z0=hP<0?Y3 1e6,Z0*2.5+0.5):0.5*(lP+hP);}Vf Z0<=Uk+1e-9 Y6 it>=1&&fabs(Wa-pB)<Wm)Xf}Y1{hP=Z0;Z0=0.5*(lP+hP)Zp hP-lP<1e-3*Xi Uk,lP))Xf}}Bb exactBitmaskDP(Zk,Kg Y6 N<2||N>15||J3;T8,L0)Cl<W4;++m)Lm[m]=Lm[m&(m-1)]+O[Xs(m)];Z7>need(N,0)C3;Ld>{X8 NEG=-1e100;Ly>dp(Zq)W4*N,NEG);Zg<uint8_t>par(Zq)W4*N,255)Vj cw=Z0*Xl;Kh Hr!Jr&&Vu==0)dp[Zq)Bf*N+v]=-cw*Hn)(L0*Ww)Cl<W4;++m Y6(m&1023)Lf&&J3{}Y9 W0=Q4(m)Zp W0>=N)Zf ll c=Lm[m];X8*Qq=&dp[Zq)m*N]Yz U9=((W4-1)^m);U9;U9&=U9-1 J1=Xs(U9)Zp(Jr&~m)||W0<Vu||W0>Vm Ue costTerm=cw*Hn)(c*Ww),J8=NEG;Zc bestU=-1;Zb ub=m;ub;ub&=ub-1 Q5=Xs(ub)Vj Q2=Qq[u]Zp Q2<=-1e90 Ue nv=Q2+Up*sv(Jq V2(Jq-costTerm;if(nv>J8){J8=nv;bestU=u;}Ve bestU>=0){Zw idx=Zq)(m|Bf)*N+v;if(J8>dp[idx]){dp[idx]=J8;par[idx]=(uint8_t)bestU;}}}}Zc B9=Ch bestVal=NEG;Kh
Ql Q2=dp[Zq)(W4-1)*N+v]Zp Q2>bestVal){bestVal=Q2;B9=v;}Ve B9<0)Zd{};Z7>p(N)Y9 m=W4-1,Qf=B9;P3=Qf;Zc Qs=par[Zq)m*N+Qf];m^=(1<<Qf);Qf=Qs;Cw p;Px);}Ho smallSearch(Zk,Kg){Z7>Wn(N),need(N)C3;Zy visits=0;Yv stopped=Zs Z4 dfs=[&](Z4&&self,Pi,Zc Vq,ll Lm,ll Xb,Za g,Za e)->Yq{if((++visits&4095)Lf&&Zr>=Zx)stopped=Lg if(stopped||Xb>B)Zd;if(k==N Ql f=logq(g)-Za(Xb)/B-0.002*e;if(f>Wa){s.W5 Wn);Yr;Cw;}Kh Hr!(Vq&Bf)&&Vm<k)Zd;Kh Y6(Vq&Bf)||(Jr&~Vq)||Vu>k Xu X0=k?Wn[k-1]:-1;Wn[k]=v;self(self,k+1,Vq|Bf,Lm+Ks,Xb+Vv*Lm+POUT[v]*Ks,g+sv(Pp,e+rv(Pp);}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;Bb exactWindowDP(Zk,Kg Y6 N<=15||J3;Zg<Z7>>C(N+1);Zg<ll>forcedO(N+1,L0)Y9 maxC=0;Yk<=Hy){Kh Y6 Vm<k)forcedO[k]+=Ks;Vf Vu<k&&Vm>=k)C[k].K3;}maxC=Xi maxC,Wt C[k]Yl)Zp maxC>26)Zd;}Zg<Z7>>bitOf(N+1,Z7>(N,-1));Yk<=Hy)Zb H2<Wt C[k]Yl;++b)H0[C[k][b]]=b;Ld>{Yu St{Zj Vq;X4 X0;Za Q2;Zc Q3;};Zg<Zg<pair<X4,X4>>>Hf(N+1);Zg<Zg<St>>lay(2);lay[0].Zm{0u,-1,Bp,-1});V6 HSIZE=1<<20,MAX_ST=24000;Zg<Zv>hkey(HSIZE,Hq);Z7>hval(HSIZE,-1),Ts;Ts.reserve(16384);Yk<Hy Y6(k&7)Lf&&J3{}Y9 Ca=0,Jz=-1;Z7>elig;Kh)if(Vu<=k&&Vm>=k){elig.K3 Zp Vm==k Y6 H0[v]>=0)Ca|=1<<H0[v];Y1 Jz=v;}}Zc szK=Wt C[k]Yl,nextBit[28]Yz H2<szK;++b)nextBit[b]=bitOf[Qa[C[k][b]];Yu EI{Zc v,ob,nb;Zj preq;};Zg<EI>einf;Cb:elig){Yv blk=Zs Zj preq Q8 u:Vz Y6 Qt<k Xu bu=H0[u]Zp bu>=0)preq|=1u<<bu;Y1{blk=Lg Xf}Ve!blk)einf.Zm{v,H0[v],bitOf[Qa[v],preq});}Z4&curL=lay[k&1];Z4&J0=lay[!(k&1)];J0.clear()Yz W0:Ts){hkey[W0]=Hq;hval[W0]=-1;}Ts.clear()Yz si=0;si<Wt curL Yl;++si){Zh St&st=curL[si];Zj missM=K2 Ca&~st.Vq;Zc nMiss=Q4(missM)+(Jz>=0?1:0)Zp nMiss>1)Zf ll Lm=forcedO[k];Zj mm=st.Vq,proj=0;Y2 mm Ya b=Xs(mm);mm&=mm-1;Lm+=O[C[k][b]]Y9 nb=nextBit[b]Zp nb>=0)proj|=1u<<nb;}for(Zh Z4&ei:einf J1=ei.v;if(ei.ob>=0&&((st.Vq>>ei.ob)&1u)T2 nMiss==1 Y6 Jz>=0 Y6 v!=Jz)Zf}Vf ei.ob<0||!((missM>>ei.ob)&1u))Zf Ve(ei.preq&~st.Vq)!=0)Zf Zj nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Vj lk=st.X0>=0?(Up*sv(st.Pp V2(st.Pp):Bp;Za nv=st.Q2+lk-Z0*Za(Lm*Ww)*Xl;Zv Wp=((Zv)nm<<10)|(Zv)(v+1)Y9 h=Jl Wp*0x9e3779b97f4a7c15ULL)>>(64-20));Y2 hkey[h]!=Hq&&hkey[h]!=Wp)h=(h+1)&(HSIZE-1)Zp hkey[h]==Hq){hkey[h]=Wp;hval[h]=Wt J0 Yl;Ts.Zm h);J0.Zm{nm,(X4)v,nv,si})Li{Zc ix=hval[h]Zp nv>J0[ix].Q2){J0[ix].Q2=nv;J0[ix].Q3=si;}}}Ve J0.Xr)Zd{}Zp J0 Yl>MAX_ST){Ka(J0.Ym,J0.Ym+MAX_ST,J0.Qw,[](Zh St&a,Zh St&b){Zd a.Q2>b.Q2;});J0.U8(MAX_ST);}Hf[Qa.reserve(J0 Yl)Zi Z4&v:J0)Hf[Qa.emplace_back(v.X0,v.Q3);}Z4&fin=lay[N&1]Zp fin.Xr)Zd{}Y9 bi Q8 i=1;i<Wt fin Yl;++i)if(fin[i].Q2>fin[bi].Q2)bi=i;Z7>ord(N)Y9 ci=bi;V5=N;k>=1;--k){ord[k-1]=Hf[k][ci].W3;ci=Hf[k][ci].Xv;Cw ord;Px)Wk main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;X8 TL=atof(envs("ROUTE_TL","4.75"));RNG Va(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);readAll();N Po;L0=Xt;B=Xt;Qv.U8(N);O.U8(N);Ta.U8(N);POUT.U8(N);Bo=0;Vw){Qv[i]=readReal();O[i]=Xt;Ta[i]=Xt;POUT[i]=Xt;Bo+=Qv[i];C9+=Ta[i]*L0+O[i]*POUT[i];}SR.assign(Zq)N*N,0)P8]=Y3 Ce,100000u)P8]|=Y3 Ce,1000u)<<17;Zc M Po;K5.W7,{});V3.W7,{})Yz e=0;e<M;e++Q5 Po-1,v Po-1;K5[u].K3;Vz.Zm u);}lo.U8(N);hi.U8(N);Vw){lo[i]Po-1;hi[i]Po-1;}U=Bo+100.0*(Ht);Xl=Uk/Hn)B;Pj;Vw)Cp}Vj maxRowS Q8 Uh<N;a++Ql m Q8 H2<N;b++)m=Xi m,sv(Qx);maxRowS+=m;}Tf=Xi Uk,Bo+0.7*maxRowS);toll=.15;slotPrices();Ha(Uk/Tf);U1;Cz>Jb;Z7>edf=K1[](Zc,Qc Vs(v);}Lu edf.Xr||!X3(edf)){V1 none(N,0);edf.clear();edfFrom(none,0,&edf);}Pq"e",edf}Lu N>1)Pq"s",Ja(sidneyOrder(Y3 TL*0.14,Zr+0.55)))}Lu N>1
)Pq"n",K1[](Zc X0,Qc X0<0?1e-9*Vs(v):wEdge(Pp;})})Vj Q0=Pl(N>1&&N<=600)Pq"c",Ja(cycleCoverPath(Q0))}Lu N>10)jointSeeds(Jb,Va,TL*0.13);Zo Qf;Yv have=Zs Za bestSeedF=-Z8;ll Wj=numeric_limits<ll>::Xi)Zi Z4&[name,p]:Jb Y6!X3(p))Zf ll c=Uy Vj f=scoreF(p);Yv better=!have||(c<=B&&(Wj>B||f>bestSeedF))||(c>B&&Wj>B&&c<Wj)Zp better){Qf.W5 p);have=Lg bestSeedF=f;Wj=c;}Ve!have Y6!X3(edf))Zd 1;Qf.W5 edf);}Yy(Qf);Yv exact=N<=10&&smallSearch(Qf,TL*0.8)Zp N>=2&&!exact){exactBudget(Qf)Zp N<=15)exactBitmaskDP(Bg 0.30,Zr+0.6));Y1 exactWindowDP(Bg 0.25,Zr+0.45)Lu Qf.Xb>B){Hm(Qf,Va,7,1,1e10,TL*0.2)Yz Ju=0;Ju<8&&Qf.Xb>B&&Zr<TL*0.18;++Ju)mergeChains(Qf,Va,0,N,1e6)Yz restart=0;Qf.Xb>B&&Zr<TL*0.96;++restart){Zo Tt=Qf;if(restart%3==1){Zh Z4&p=Jb[Zu(Jb Yl)].Xv;if(X3(p))Tt.W5 p);}budgetPhase(Tt,Va,Y3 TL*0.96,Zr+TL*0.065)Lu Tt.Xb<Qf.Xb)Qf=Lz(Tt)Zp Qf.Xb>B)Hm(Qf,Va,7,1+Zu(5),1e10,TL*0.96);}}Yy(Qf);{Zc mobility=0;U6)mobility+=hi[i]-lo[i]Vj cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;anneal(Qf,Va,TL*(N<50?.962:cutoff),.7);Qf=U4?Qf:Hb;if(N>=50&&!U4 Ql tm=Zr Zp Jo)net.solve(Bg.945,tm+TL*0.05));buildNetEdges()Vj preBF=Wa;Ze Band w;w.apply(Qf,Va,TL*.98)Zp Jo&&Wa>preBF+Wm&&Zr<TL*.990){Qf=Hb;net.solve(Bg.992,Zr+TL*0.015),Tu,Jo-960));}}}Zo s=U4?Qf:Hb;polish(s,TL*0.994)Zp!U4&&Zr<TL){s=Hb;polish(s,TL);}}Q6&out=U4?Qf.p:Hb.p;string buf Qo){buf+=to_string(out[Bq?Ht-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;}
