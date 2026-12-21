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
#define Zo false;
#define Zp State
#define Zq ;if(
#define Zr pressure
#define Zs shortlist
#define Zt rng.range
#define Zu uint64_t
#define Zv elapsed()
#define Zw range
#define Zx unsigned
#define Zy (size_t
#define Zz price
#define Z0 s.p
#define Z1 size_t
#define Z2 best
#define Z3 deadline
#define Z4 s.pos
#define Z5 auto
#define Z6 Ze inline
#define Z7 Zg<Zc
#define Z8 Zb i=0;i
#define Z9 numeric_limits<Za>::infinity()
#define Ya Zb v=0;v<N;
#define Yb ){Zc
#define Yc Zd Zo
#define Yd Ze void
#define Ye Zb u=0;u<N;u++)
#define Yf Zb u=0;u<N;u++
#define Yg s.invQG
#define Yh Zk,Zh Move&m
#define Yi Zb k=0;k
#define Yj offerBest(s);
#define Yk [505]
#define Yl s.PO
#define Ym .size()
#define Yn begin()
#define Yo Zd true;
#define Yp s.PP
#define Yq Zb u=0;u<N;
#define Yr bool
#define Ys offerBest
#define Yt struct
#define Yu next
#define Yv void
#define Yw count
#define Yx Zh Zk
#define Yy width
#define Yz ;Zb
#define Y0 prefix
#define Y1 while(
#define Y2 min(
#define Y3 precedenceBlock(s
#define Y4 (Zc a,Zc b)
#define Y5 recent
#define Y6 else
#define Y7 distance
#define Y8 cost
#define Y9 ){if(
#define Xa Y1 IN[IP]>='0'&&IN[IP]<='9'
#define Xb ;Zc
#define Xc sizeof(Zc)
#define Xd weight
#define Xe Zb j=0;j
#define Xf right
#define Xg break;
#define Xh [&](Zc
#define Xi Yb a=m.a,b=m.b,c
#define Xj )Zf Zc
#define Xk max(
#define Xl INV_B
#define Xm impossible
#define Xn 524287)
#define Xo __builtin_ctzll
#define Xp value
#define Xq diff
#define Xr fraction
#define Xs mainPass
#define Xt empty()
#define Xu readInt()
#define Xv Z0[k]
#define Xw second
#define Xx m.type
#define Xy start
#define Xz front
#define X0 last
#define X1 left
#define X2 side
#define X3 validOrder
#define X4 total
#define X5 int16_t
#define X6 preferred
#define X7 forbidden
#define X8 RNG&rng
#define X9 iters
#define Va }if(
#define Vb rng.Yu()
#define Vc rng
#define Vd Z8<N;i++
#define Ve 131071)
#define Vf r.Zw
#define Vg scale
#define Vh Ze Za
#define Vi Ze Zc
#define Vj Zh Za
#define Vk &65535
#define Vl Y6 if(
#define Vm ;Za
#define Vn delta
#define Vo netEdgeTotal
#define Vp applyMove(s,m)
#define Vq mask
#define Vr >>17)
#define Vs hi[v]
#define Vt smithRatio
#define Vu multiplier
#define Vv before
#define Vw Za invT,Za Zz,Za
#define Vx Z4[v]
#define Vy Za Zz,Za Zr
#define Vz Z0[i
#define V0 Zg<char>
#define V1 pred
#define V2 coalFwd
#define V3 constexpr Zc
#define V4 m.c
#define V5 s.at
#define V6 lo[v]
#define V7 x=Z0[a],y=Z0
#define V8 m.a
#define V9 Ya v++)if
#define Ua Yz a=0;a<N;
#define Ub Move
#define Uc invT
#define Ud frac
#define Ue accepted
#define Uf Zb k
#define Ug Zh Zc
#define Uh PIN[v]
#define Ui a=0;a
#define Uj deltaF(s,m
#define Uk (IN[IP++]-'0')
#define Ul clamp(
#define Um dGi;s.Ei+=m.dEi;s.syncGE(
#define Un 1.0
#define Uo coalBwd
#define Up units
#define Uq chain
#define Ur succ[u]
#define Us Yl[b]-Yl[a]
#define Ut .001+38*Y2.01,Yg)
#define Uu __builtin_ctz
#define Uv prepareIncoming()
#define Uw -0.002*rv
#define Ux Yp[b]-Yp[a]
#define Uy fullCost(p)
#define Uz succ
#define U0 )Zf Za
#define U1 makeCandidates()
#define U2 IN[IP]==
#define U3 BEST.p.Xt
#define U4 Z8<N;++i
#define U5 resize
#define U6 BADN
#define U7 BEST_F
#define U8 freeAll
#define U9 reject
#define Wa memory0
#define Wb tokens
#define Wc offset
#define Wd fill_n
#define We bestSeedCost
#define Wf init(
#define Wg u][v]
#define Wh Zk,Zn&w,RNG&r,Vw Zr Yb
#define Wi 1e-12
#define Wj pos
#define Wk order
#define Wl key
#define Wm carry
#define Wn slope
#define Wo feasibleSamples
#define Wp Z6 Yr
#define Wq (Zc)
#define Wr Uf=a;k<b;k++
#define Ws ;}Zc
#define Wt deltaBlock(s,m)
#define Wu len
#define Wv depth
#define Ww cells
#define Wx first
#define Wy >>32)
#define Wz ){Za
#define W0 Ya++v
#define W1 assign(N
#define W2 Zn::Y7
#define W3 k+1]
#define W4 s,m)
#define W5 Zc v){Zd
#define W6 i][j]
#define W7 Y8+=m.dC;s.Gi+=m.Um)
#define W8 rebuild
#define W9 prevDepth
#define Qa costPrice
#define Qb incumbent
#define Qc candidate
#define Qd 1ULL<<
#define Qe .jobs
#define Qf a,b)
#define Qg Vc.uni()
#define Qh Z0.data()
#define Qi ;Yi<N;k++
#define Qj rank
#define Qk swap
#define Ql Yb u
#define Qm hi[u]
#define Qn win
#define Qo considerRoute
#define Qp end()
#define Qq Y5.Yw
#define Qr Un/Xk Un,Qsum
#define Qs memcpy
#define Qt row
#define Qu coverBound
#define Qw parent
#define Qx ++Yb
#define Qy Zh Z7>
#define Qz ;memmove(p
#define Q0 v=Y5.Yu[u]
#define Q1 =0;Zb
#define Q2 Zb u:V1[v]
#define Q3 cutoff=Xk 0.,ans.Wl-noise)-center
#define Q4 bits
#define Q5 repairToward
#define Q6 seeds
#define Q7 alpha
#define Q8 prior
#define Q9 feasibleMove
#define Ja from
#define Jb prev
#define Jc shift
#define Jd dueOrder
#define Je layer
#define Jf selected
#define Jg Ze Yr
#define Jh m.dGi
#define Ji Zc((
#define Jj m.dEi
#define Jk m.b
#define Jl O[v]
#define Jm cur
#define Jn >>19)
#define Jo Z4[u]
#define Jp BADA[Vf(U6)]
#define Jq alternatives(s);U1;initQ(Zs);Uv
#define Jr pass
#define Js gap
#define Jt edgeScale
#define Ju coin
#define Jv span
#define Jw available
#define Jx mustFresh
#define Jy nxtL
#define Jz std::move
#define J0 tableQ[u]
#define J1 s,Vc,m
#define J2 refreshValues(s);refreshBad(s)
#define J3 x=Z0[p1],y=Z0[p2
#define J4 Yh Xi=m.j,d=V4+1
#define J5 PREFN
#define J6 nth_element
#define J7 short
#define J8 netEdgeFreq
#define J9 netStrength
#define Ka job
#define Kb Ze Z7
#define Kc Yc Zc
#define Kd Zh{Zd
#define Ke lo[u]
#define Kf u,v)
#define Kg r.Yu()
#define Kh Zi Z1 i=0;i
#define Ki ;Zh Zj M=0x1FFFFu;Jh=Ji n1&M)
#define Kj 56&15)<activeP&&na)u=active[(
#define Kk .001
#define Kl val
#define Km Mask
#define Kn m.dC
#define Ko Y4{Zd(a<0||b<0)
#define Kp changed
#define Kq .000002
#define Kr ranking
#define Ks choices
#define Kt scheduleBy(
#define Ku (Zj)
#define Kv Zm v)
#define Kw .002*rv
#define Kx [i])
#define Ky true
#define Kz flow
#define K0 remCount
#define K1 lambda
#define K2 precedenceSwap
#define K3 edgePrices
#define K4 BEST
#define K5 credit
#define K6 gain
#define K7 Zc(PIN Kx,X5(lo Kx,X5(hi Kx
#define K8 trace
#define K9 high
#define Ha unit
#define Hb generation
#define Hc minbin
#define Hd improved
#define He costWeight
#define Hf frontierSearch
#define Hg Zb v
#define Hh ~0ULL
#define Hi back()
#define Hj template<class
#define Hk s.Y8
#define Hl Zz,Zr
#define Hm net.n
#define Hn Xs&&Zs
#define Ho Qn.X4
#define Hp p[k]
#define Hq N;++k
#define Hr crossed[u]
#define Hs bitOf[k]
#define Ht pair<Zc,Zc
#define Hu b=0;b
#define Hv temp+(b-a)
#define Hw Yb p1=V8,p2=V4
#define Hx Ub m Zq!propose(J1)U0 d=Uj
#define Hy Za)Gi*0.001;E=(Za)Ei*0.001
#define Hz ;Jj=Ji n1 Vr+(n2 Vr+(n3 Vr
#define H0 Jj+=Ji t Vr+(z Vr)-Ji l Vr
#define H1 Wm>=0?Wm:coins[Vb&4095]/Uc
#define H2 >>16
#define H3 N-1
#define H4 (branch?Xw:Z2)
#define H5 Zh Yh Xi=V4,lenA=b-a,lenB
#define H6 seen
#define H7 soft
#define H8 )Zq
#define H9 )if(
#define La ){Z5
#define Lb ]Zq v<0)Yc
#define Lc Yx,RNG&r,Ub&m
#define Ld v=0;Xa)v=v*10
#define Le ;Zj e=Zl[x][y]
#define Lf j Qx w=Xk 0,Xk LOK[j]-sh
#define Lg ANC_W
#define Lh indeg
#define Li place
#define Lj fresh
#define Lk merit
#define Ll shock
#define Lm extension
#define Ln chainStep
#define Lo ==0
#define Lp Z6 Za
#define Lq Za Z3
#define Lr -Yl
#define Ls dest]
#define Lt Zg<Za
#define Lu ;}Y6
#define Lv refresh(s
#define Lw Z0.Yn
#define Lx Xh i,Zc j
#define Ly -Ji o1 Vr+(o2 Vr+(o3 Vr
#define Lz Zq t>Z3)Xg Za Ud=(t-Xy)
#define L1 ANC_BS
#define L2 DESC_BS
#define L3 placed
#define L4 listSchedule
#define L5 QG_EST
#define L6 feasibleSwap
#define L7 bid
#define L8 gammaX
#define L9 old
#define Ta update
#define Tb reverse
#define Tc origin
#define Td retried
#define Te stop
#define Tf target
#define Tg closeWindows
#define Th stride
#define Ti touched
#define Tj attempt
#define Tk -Yp
#define Tl logq(G
#define Tm 0;Za
#define Tn V4+1
#define To tax[Wg
#define Tp i+1
#define Tq w.Y0
#define Tr minv[j]
#define Ts )Zf if(
#define Tt invQ[v]
#define Tu V8=a;Jk
#define Tv Uq[1]Qe
#define Tw Jk-V8,y=Tn-Jk,t Yk Zq x
#define Tx V9(rem[v]
#define Ty w[Zy)a*n+nxt
#define Tz y==x||y==x+1
#define T1 ;mx=Xk mx,w);sum+=w*Xd
#define T2 rev
#define T3 p+x,Xc*y)
#define T4 s.W8(V8,V4);
#define T5 SR[Zy)a*N+b]
#define T6 Jh+=Ji t&Ve+(z&Ve)-Ji
#define T7 PIN
#define T8 Qsum
#define T9 0.0
#define Ba mirrored
#define Bb canBeAdj
#define Bc priority
#define Bd incoming
#define Be smithWithin
#define Bf loss
#define Bg used
#define Bh base
#define Bi copy
#define Bj cheapest
#define Bk crossVal
#define Bl scal
#define Bm timeoutR
#define Bn bound
#define Bo size
#define Bp ratio
#define Bq __builtin_popcountll
#define Br need
#define Bs begin
#define Bt earliest
#define Bu mustBitMask
#define Bv Yk Yk
#define Bw readMilli()
#define Bx indexRows()
#define By Yx,X8
#define Bz BESTV[a]
#define B1 Zb t=0;t
#define B2 (e&Xn*Kk*Yg
#define B3 w=0;w<W;w++
#define B4 data0[i]={Zc(O Kx,K7
#define B5 i=H3;i>=0;i--Ql=topo
#define B6 Kh<q Ym;i++)for(Z5&e
#define B7 t,Xc*x)Lu{Qs(t,T3 Qz
#define B8 ctx
#define B9 add
#define Ca res
#define Cb ans
#define Cc }Yd
#define Cd (Za
#define Ce skipWs()
#define Cf V1[v]
#define Cg &&Qq>=4
#define Ch (X9&8191
#define Ci Zg<pair<string,Z7>>
#define Cj s,Qn,pivotRng,Uc,Hl
#define Ck net.solve(Jm,Y2 TL*
#define Cl ++Jr){U4 Wz Z2=-1e6
#define Cm e.cap>Wi&&lvl[e.to]
#define Cn Ji o1&M)+(o2&M)+(o3
#define Co Yc Xx=2;Tu=b;V4=d-1
#define Cp ;T6 l&Ve+(h&Ve);H0+
#define Cq Lf,HIK[j]+sh))T1[j]
#define Cr anchorCost
#define Cs fill
#define Ct assignment
#define Cu PREF
#define Cv pool
#define Cw seed
#define Cx bias
#define Cy estimateT0
#define Cz low
#define C0 backup
#define C1 copy_n
#define C2 center
#define C3 counts
#define C4 __builtin_popcount
#define C5 Yz v
#define C6 Yb v
#define C7 Zc k
#define C8 ;Va
#define C9 Xk 0
#define Pa propagateWindows()
#define Pb 0;Zc
#define Pc 0;if
#define Pd };Yt
#define Pe 1;if
#define Pf Zv>=Z3
#define Pg =Wq Xu
#define Ph X0,v)
#define Pi Q6.Zm{
#define Pj k-1]
#define Pk t-1]
#define Pl Vz-1]
#define Pm w.Vn(s
#define Pn Zk,Zn&w,Zh
#define Po (k<64?a:b)
#define Pp ready.push({Vs,v})
#define Pq *Xl,-0.5*Vg,2.0*Vg
#define Pr Yz X2=0;X2<2;X2 Qx
#define Ps Y9!(k&3)&&Zv>Te)Xg
#define Pt p=Qh+V8,x=Tw<y){Qs
#define Pu [i]-Ca[j]:Xd[W6-L7
#define Pv ;Zj l=sr(x,v),h=sr
#define Pw ,z=sr(y,v)Cp(h Vr)
#define Px Kh<Zy)N*N;i++)SR[i
Yt RNG{Zu s;explicit RNG(Zu x):s(x?x:88172645463325252ULL){}Zu Yu(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Za uni(){Zd(Yu()>>11)*(Un/9007199254740992.0)Ws Zw(Zc n){Zd Wq(((Yu()Wy*(Zu)Ku n)Wy;}};Ze Zh char*envs(Zh char*k,Zh char*d){Zh char*v=getenv(k);Zd v?v:d;}Ze V0 IN;Ze Z1 IP=0;Yd readAll(){IN.U5(1<<22);Z1 Wu=0 Zi;;Y9 Wu==IN Ym)IN.U5(IN Ym*2);Z1 r=fread(IN.data()+Wu,1,IN Ym-Wu,stdin)Zq r==0)Xg Wu+=r;}IN.U5(Wu);IN.Zm 0);Cc Ce{Y1 IN[IP]&&(U2' '||U2'\n'||U2'\r'||U2'\t'||U2'\v'||U2'\f'))IP++;}Ze ll Xu{Ce;ll Ld+Uk;Zd v;}Ze Zj Bw{Ce;Zj Ld+Ku Uk;v*=1000;if(U2'.'){IP++;Zj Vg=100;Xa){v+=Vg*Ku Uk;Vg/=10;}}Zd v;}Vh readReal(){Ce Vm Ld+Uk Zq U2'.'){IP++Vm f=0.1;Xa){v+=Uk*f;f*=0.1;}}Zd v;}Vi N;Ze ll L0,B;Ze Lt>Qv;Ze Zg<ll>O,T7,POUT;Ze Zg<Zj>SR;Ze Zg<Z7>>Uz,V1;Kb>lo,hi;Vh T8,U;Z6 Zj sr Ko?0u:T5;}Lp sv Ko?T9:Cd)(T5&0x1FFFFu)*0.001;}Lp rv Ko?T9:Cd)(T5 Vr*0.001;}Lp logq(Za G){Zd U==0?T9:log(Xk T8+G,Wi));}Vh Xl=Un;Lp dlogqFast(Za G,Za invQG,Za dG Y9 U==0)Zd T9;if(invQG>Un||T8+G+dG<Un)Zd Tl+dG)-Tl)Vm x=dG*invQG;if(x>=0.05||x<=-0.05)Zd Tl+dG)-Tl);Zd x*(Un-x*(0.5-x*(Un/3.0-x*0.25)));}Lp fastAccept(Za z Wz zc=z>-20.0?z:-20.0;zc=zc<T9?zc:T9;int32_t Q4=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Qs(&r,&Q4,sizeof r)Vm v=z>-20.0?Cd)r:T9;Zd z>=T9?Un:v;}Jg Ba;Ze ll Cr;Ze ll fullCost(Qy&p){ll B8=0,c=Cr;Zb a:p){c+=T7[a]*B8;B8+=O[a];}Zd c;Cc fullGEi(Qy&p,ll&Gi,ll&Ei){Gi=Ei=0;Yi+1<N;k++){Zj v=SR[Zy)Hp*N+p[W3];Gi+=v&0x1FFFFu;Ei+=v>>17;}Cc fullGE(Qy&p,Za&G,Za&E){ll Gi,Ei;fullGEi(p,Gi,Ei);G=(Hy;}Vh scoreF(Qy&p Wz G,E;fullGE(p,G,E);Zd Tl)-Cd)Uy/Cd)B-0.002*E;}Jg X3(Qy&p Y9(Zc)p Ym!=N)Yc Z7>Wj(N,-1)Qi Y9 Hp<0||Hp>=N||Wj[Hp]!=-1)Yc Wj[Hp]=k;}Ye{if(Wj[u]<Ke||Wj[u]>Qm)Yc Hg:Ur)if(Wj[u]>=Wj[v])Yc}Yo}Yt Data{Zc o,p;X5 e,l;};Ze Data data0 Yk;Kb>topo;Vi Lg=0;Ze Zg<Zu>L1,L2;Wp isAnc Y4{Zd(L1[Zy)a*Lg+(b>>6)]>>(b&63))&1ULL;}Wp hasInter Y4{Zh Zu*da=&L2[Zy)a*Lg],*ab=&L1[Zy)b*Lg]Yz w=0;w<Lg;++w)if(da[w]&ab[w])Yo Yc}Wp Bb Y4{Zd a!=b&&!isAnc(Qf&&Xk lo[a]+1,lo[b])<=Y2 hi[a]+1,hi[b])&&!hasInter(Qf;Cc Pa{Z7>Lh(N,0);Ye Hg:Ur)Lh[v]++;topo.clear();Z7>st;Ye if(!Lh[u])st.Zm u);Y1!st.Xt Ql=st.Hi;st.pop_back();topo.Zm u)C5:Ur H9--Lh[v]Lo)st.Kv Ws W=(N+63)/64;Lg=W;Zg<Zu>desc(Zy)N*W,0),anc(Zy)N*W,0)Yz B5[i]C5:Ur){desc[Zy)u*W+v/64]|=Qd(v%64)Yz B3)desc[Zy)u*W+w]|=desc[Zy)v*W+w];}}Vd C6=topo[i]Yz u:Cf){anc[Zy)v*W+u/64]|=Qd(u%64)Yz B3)anc[Zy)v*W+w]|=anc[Zy)u*W+w];}}L1=anc;L2=desc;Z5 members=[&](Zh Zg<Zu>&bs,Zc u){Z7>out;Zb B3){Zu x=bs[Zy)u*W+w];Y1 x Yb b=Xo(x);out.Zm w*64+b);x&=x-1;}}Zd out;}Yz round=0;round<4;round++){Yr Kp=Zo Zb B5[i];Z7>d=members(desc,u)Zq d.Xt)Zf Z7>hs;Hg:d)hs.Zm Vs);sort(hs.Yn,hs.Qp)Xb Z2=Qm Zi Z1 k=0;k<hs Ym;k++)Z2=Y2 Z2,hs[k]-Wq(k+1)H8 Z2<Qm){Qm=Z2;Kp=Ky;}}Vd C6=topo[i];Z7>a=members(anc,v)Zq a.Xt)Zf Z7>ls;Zb u:a)ls.Zm Ke);sort(ls.rbegin(),ls.rend())Xb Z2=V6 Zi Z1 k=0;k<ls Ym;k++)Z2=Xk Z2,ls[k]+Wq(k+1)H8 Z2>V6){V6=Z2;Kp=Ky;}Va!Kp)Xg}}Jg edfFrom(Zh V0&L3,Zc Xy,Z7>*out=nullptr){Z7>Lh(N,0);Ye if(!L3[u])Hg:Ur)Lh[v]++;Zg<Z7>>bucket(N+1);priority_queue<Ht>,Zg<Ht>>,greater<Ht>>>ready;Z5 release=Xh v,C7 Y9 V6<=k)Pp;Y6 bucket[V6].Kv;};Ye if(!L3[u]&&Lh[u]Lo)release(u,Xy)Yz k=Xy;k<N;k++){Hg:bucket[k])Pp;bucket[k].clear(H8 ready.Xt)Yc Z5[h,v]=ready.top();ready.pop(H8 h<k)Yc if(out)out->Kv Yz w:Uz[v]H9--Lh[w]Lo)release(w,k+1);}Yo}Hj Priority,class OnPick>Kb>L4(Priority Bc,OnPick onPick){Z7>Bd(N),due(N),Wk;V0 L3(N);W0){Bd[v]=Cf Ym;++due[Vs];}Yi<Hq Yb Yw=0,cut=k Zi;cut<N;++cut){Yw+=due[cut]Zq Yw
>=cut-k+1)Xg}Zc Z2=-1,X0=k?Wk.Hi:-1;Za Xp=-Z9;W0 Y9 L3[v]||Bd[v]||V6>k||Vs>cut||Vs<k U0 x=Bc(Ph Zq x>Xp){Z2=v;Xp=x;}Va Z2<0)Zd{};Wk.Zm Z2);L3[Z2]=1;--due[hi[Z2]]C5:Uz[Z2])--Bd[v];onPick(Z2);}Zd Wk;}Kb>Kt Zh function<Za(Zc,Zc)>&Bc){Zd L4(Bc,[]Wq{});}Kb>Q5(Qy&desired){Z7>Qj(N)Qi)Qj[desired[k]]=k;Zd Kt Xh,W5-Cd)Qj[v];});}Vh L5=Un;Lp wEdge Y4{Zd sv(Qf-0.002*L5*rv(Qf;}Vh Vt(W5 Jl==0?1e18:Cd)Uh/Cd)Jl;}Yt Dinic{Yt E{Zc to;Za cap;Zc T2;};Zg<Zg<E>>g;Z7>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Yv B9(Zc a,Zc b,Za c){g[a].Zm{b,c,Wq g[b]Ym});g[b].Zm{a,0,Wq g[a]Ym-1});}Yr bfs(Zc s,Zc t){Cs(lvl.Yn,lvl.Qp,-1);lvl[s]=0;Z7>q{s}B6:g[q[i]]H9 Cm<0){lvl[e.to]=lvl[q[i]]+1;q.Zm e.to);}Zd lvl[t]>=0;}Za dfs(Zc v,Zc t,Za f Y9 v==t)Zd f;Zb&i=it[v];i<Wq g[v]Ym;i++){E&e=g[v][i]Zq Cm==lvl[v]+1 Wz d=dfs(e.to,t,Y2 f,e.cap)H8 d>Wi){e.cap-=d;g[e.to][e.T2].cap+=d;Zd d;}}}Zd 0;}Za Kz(Zc s,Zc t Wz f=0;Y1 bfs(s,t)){Cs(it.Yn,it.Qp,0);Y1 Za d=dfs(s,t,1e300))f+=d;}Zd f;}V0 sourceSide(Zc s){V0 H6(g Ym,0);Z7>q{s};H6[s]=1 B6:g[q[i]]H9 e.cap>Wi&&!H6[e.to]){H6[e.to]=1;q.Zm e.to);}Zd H6;}};Kb>Be(Zh V0&inSet){Z7>X1(N,0);V9(inSet[v])Q2)if(inSet[u])X1[v]++;priority_queue<pair<Za,Zc>>pq;V9(inSet[v]&&!X1[v])pq.push({Vt(v),-v});Z7>out;Y1!pq.Xt C6=-pq.top().Xw;pq.pop();out.Kv Yz w:Uz[v]H9 inSet[w]&&--X1[w]Lo)pq.push({Vt(w),-w});}Zd out;}Kb>sidneyOrder(Lq){V0 rem(N,1)Xb K0=N;Z7>out;Y1 K0>0&&Zv<Z3){Z7>avail;Tx){Yr ok=Ky;Q2)if(rem[u]){ok=Zo Xg}if(ok)avail.Kv Ws zero=-1;Hg:avail)if(Jl==0){zero=v;Xg}if(zero>=0){out.Zm zero);rem[zero]=0;K0--;Zf}Zc bestV=avail[0]C5:avail)if(Vt(v)>Vt(bestV))bestV=v;V0 A(N,0);A[bestV]=1;Za K1=Vt(bestV),Vg=1;Tx)Vg+=Uh+K1*Jl Yz iter=0;iter<40;iter Qx s=N,t=N+1;Dinic d(N+2)Vm Wj=0;Tx Wz w=Uh-K1*Jl Zq w>0){d.B9(s,v,w);Wj+=w;}Vl w<0)d.B9(v,t,-w)Yz u:Cf H9 rem[u])d.B9(v,u,1e300);}Za f=d.Kz(s,t)Zq Wj-f<=1e-9*Vg)Xg V0 X2=d.sourceSide(s),C(N,0)Vm sp=0,so=Pb cnt=0;Tx&&X2[v]){C[v]=1;sp+=Uh;so+=Jl;cnt++C8!cnt||so<=0)Xg Za nl=sp/so;if(nl<=K1*(1+Wi))Xg K1=nl;A=C;}Z7>part=Be(A)C5:part){out.Kv;rem[v]=0;K0--;}Va K0>0)Hg:Be(rem))out.Kv;Zd out;Cc jointSeeds(Ci>&Q6,X8,Lq){Zg<ll>extra(N*N),initial(N);Yq++u)W0){ll inversion=Xk 0LL,Jl*T7[u]-O[u]*Uh);extra[u*N+v]=inversion;initial[v]+=inversion;}Vj prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zi Za Zz:prices Y9 Zv>Z3)Xg Z5 Bf=initial;Z5 Xp=Xh X0,W5 wEdge(Ph/L5-Zz*Za(Bf[v])/B+0.04*Qg/N;};Z5 picked=Xh u){W0)Bf[v]-=extra[u*N+v];};Z5 Wk=L4(Xp,picked)Zq X3(Wk))Pi"joint",Jz(Wk)});}}Kb>Ct(Zh Lt>&w,Zc n,Za sign){Vj INF=Z9;Lt>u(n+1,0),v(n+1,0),minv(n+1);Z7>p(n+1,0),way(n+1,0);V0 Bg(n+1)Yz i=1;i<=n;i++){p[0]=i;Zc j0=0;Cs(minv.Yn,minv.Qp,INF);Cs(Bg.Yn,Bg.Qp,0);do{Bg[j0]=1;Zc i0=p[j0],j1=Tm Vn=INF;Vj*Qt=&w[Zy)(i0-1)*n]Yz j=1;j<=n;j++H9!Bg[j]Wz Jm=sign*Qt[j-1]-u[i0]-v[j]Zq Jm<Tr){Tr=Jm;way[j]=j0;Va Tr<Vn){Vn=Tr;j1=j;}}Xe<=n;j++H9 Bg[j]){u[p[j]]+=Vn;v[j]-=Vn Lu Tr-=Vn;j0=j1;}Y1 p[j0]!=0);do{Zc j1=way[j0];p[j0]=p[j1];j0=j1;}Y1 j0);}Zd p;}Kb>cycleCoverPath(Za&Qu Yb n=N+1;Vj FORBID=-1e7;Lt>w(Zy)n*n,FORBID)Ua a++)Zb Hu<N;b++Y9!Bb(Qf)Zf w[Zy)a*n+b]=wEdge(Qf;}Ya v++Y9 V6==0)w[Zy)N*n+v]=Pc(Vs==H3)w[Zy)v*n+N]=0;}Z5 p=Ct(w,n,-1);Z7>nxt(n)Yz j=1;j<=n;j++)nxt[p[j]-1]=j-1;Qu Q1 Ui<n;a++)Qu+=Ty[a]];Z7>cyc(n,-1);Z5 label=[&](){Cs(cyc.Yn,cyc.Qp,-1)Xb c Q1 s=0;s<n;s++H9 cyc[s]<0 Yb x=s;Y1 cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;}Zd c;}Xb ncyc=label();Y1 ncyc>1 Wz Z2=-Z9;Zc ba=-1,bb=-1;Zb Ui<n;a++Wz wa=Ty[a]]Yz b=a+1;b<n;b++H9 cyc[a]!=cyc[b]Wz g=Ty[b]]+w[Zy)b*n+nxt[a]]
-wa-w[Zy)b*n+nxt[b]]Zq g>Z2){Z2=g;ba=a;bb=b;}}}Qk(nxt[ba],nxt[bb]);ncyc=label();}Z7>path;Zb x=nxt[N];x!=N;x=nxt[x])path.Zm x);Zd path;}Yt Zp{Z7>p,Wj;Zg<ll>PO,PP;ll Y8=0,Gi=0,Ei=Tm G=0,E=0,invQG=Un;Yv syncGE(){G=(Hy;invQG=(T8+G>=Un)?(Un/(T8+G)):2.0;}Yv Wf Qy&perm){p=perm;Wj.W1,0);PO.W1+1,0);PP.W1+1,0);W8(0,H3);Y8=Uy;fullGEi(p,Gi,Ei);syncGE();}Yv W8(Zc a,Zc c){Uf=a;k<=c;k++){Wj[Hp]=k;PO[W3=PO[k]+O[Hp];PP[W3=PP[k]+T7[Hp];}}Za F()Kd Tl)-Cd)Y8*Xl-0.002*E Ws at(C7)Kd(k<0||k>=N)?-1:Hp;}Pd Ub{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z6 Yv deltaBlock(Yx,Ub&m Xi=V4;Zc pa=V5(a-1),x1=Z0[a],xb=Z0[b-1],y1=Z0[b],yc=Z0[c],nc=V5(c+1);Zj o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Ki+(n2&M)+(n3&M))-Cn&M))Hz)Ly);ll OA=Us,PA=Ux,OB=Yl[c+1]Lr[b],PB=Yp[c+1]Tk[b];Kn=OB*PA-OA*PB;}Wp precedenceBlock(H5=c-b+Pe(lenA<=lenB){Wr)Zb y:Uz[Xv]Yb q=Z4[y]Zq q>=b&&q<=c)Yc}}Y6{Uf=b;k<=c;k++)Zb x:V1[Xv]Yb q=Z4[x]Zq q>=a&&q<b)Yc}}Yo}Wp feasibleBlock(H5=c-b+1;Wr)if(k+lenB>hi[Xv])Yc Uf=b;k<=c;k++H9 k-lenA<lo[Xv])Yc Zd Y3,m);}Z6 Yv applyBlock(Yh Yb*Pt(t,p,Xc*x)Qz,T3;Qs(p+y,B7+y,p,Xc*x);Qs(p,t,Xc*y);}T4}Z6 Yv deltaSwap(Yx,Ub&m Hw;Zc J3],a=V5(p1-1),b=Z0[p1+1],c=Z0[p2-1],d=V5(p2+1);Zj o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Ki+(n2&M)+(n3&M)+(n4&M))-Cn&M)+(o4&M))Hz+(n4 Vr)Ly+(o4 Vr);ll OM=Yl[p2]Lr[p1+1],PM=Yp[p2]Tk[p1+1];Kn=(O[y]-O[x])*PM+O[y]*T7[x]+OM*T7[x]-O[x]*T7[y]-OM*T7[y];}Wp K2(Zh Yh Hw,J3]Yz z:Uz[x]Yb q=Z4[z]Zq q>p1&&q<=p2)Yc}Zb z:V1[y]Yb q=Z4[z]Zq q>=p1&&q<p2)Yc}Yo}Wp L6(Zh Yh Hw,J3]Zq hi[x]<p2||lo[y]>p1)Yc Zd K2(W4;}Z6 Yv applySwap(Yh){Qk(Z0[V8],Z0[V4]);T4}Z6 Zc pickDist(X8 Y9 N<=1)Zd 1;Zu r=Vb;Zj hi32=Ku(r Wy,lo32=Ku r;Zc lim=(lo32<3435973837u)?Y2 H3,12):(H3);Zd 1+Wq(((Zu)hi32*Ku lim)Wy;}Ze Zg<Z7>>X6;Kb>Cu,J5;Vh Ca Yk,L7 Yk,Xd Bv,Q7,bPrice,L8;Vi Wv;Vh tax Bv,toll;Ze ll prof Bv;Vi lowP Yk,highP Yk;Yd slotPrices(){Yf Yb l=0,n=0;ll a Yk;V9(u!=v Y9 isAnc(Kf||Vs<=Ke)++l;Vl!isAnc(v,u)&&V6<Qm)a[n++]=Jl*T7[u]-O[u]*Uh;}sort(a,a+n);ll*p=prof[u];p[l]=0;Yi<n;++k)p[l+W3=p[l+k]+a[k]Xb x=lowP[u]=Xk l,Ke),y=highP[u]=Y2 l+n,Qm);ll Bh=*min_element(p+x,p+y+1)Yz k=x;k<=y;k++)Hp-=Bh;}Ye Ya v Qx l=Xk lowP[u],lowP[v]-1),r=Y2 highP[u],highP[v]-1)Zq l>r){To=1e5;Zf}Z5 f=Xh k){Zd prof[u][k]+prof[v][W3;};Y1 l<r Yb m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Y6 r=m;}To=Xl*f(l);}Cc K3(Za t){Q7=.72;bPrice=.55;L8=.48;Wv=4;Yq++u)W0)Xd[Wg=Bb(Kf?sv(Kf*t-Kw(Kf-toll*To:-1e9;Zb Jr=0;Jr<Wv;Cl,Xw=Z2;Xe<N;++j Wz q=Jr%2?Xd[j]Pu[j]Zq q>Z2)Xw=Z2,Z2=q;Vl q>Xw)Xw=q;Va Xw<-10)Xw=Z2<-10?0:Z2;Za&x=Jr%2?L7[i]:Ca[i];x=.55*x+.45*(bPrice*Xw+(1-bPrice)*Z2);}}Cc alternatives(Yx){Zb Jr=0;Jr<2;Cl;Xe<N;++j Y9 Z4[Jr%2?i:j]==1+Z4[Jr%2?j:i]U0 q=Jr%2?Xd[j]Pu[j];Z2=Xk q,Z2)C8 Z2<-10 U0&x=Jr%2?L7[i]:Ca[i];x=(x+Z2)*.5;}}Cc U1{X6.W1,{})Ua++a La&Qt=X6[a]Yz Hu<N;++b)if(Bb(Qf)Qt.Zm b)Xb Yw=Y2 24,Zc(Qt Ym));partial_sort(Qt.Yn,Qt.Yn+Yw,Qt.Qp,Xh x,Zc y){Zd Xd[a][x]-Q7*L7[x]>Xd[a][y]-Q7*L7[y];});Qt.U5(Yw);}Cu.assign(Zy)N*24,0);J5.W1,0)Ua++a){J5[a]=Wq X6[a]Ym;Bi(X6[a].Yn,X6[a].Qp,Cu.Yn+Zy)a*24);}}Yt LinkHistory{Zc Yu Yk[16];Zx char Cv Yk[16][16],options Yk[16];Yv Bx{Vd)Xe<Yw;j Qx n=0;Yi<Yw;k++H9 Yu[i][k]>=0&&Yu[i][k]!=Yu[W6)Cv[W6[n++]=k;options[W6=n;}}Zc alternative(Zc i,Zc j,Zx Cw Yb n=options[W6;Zd n?Cv[W6[(Cw*n)>>8]:j Ws Yw=0,slot=0;Yv save(Yx){U4)Yu[Vz]][slot]=V5(Tp);slot=(slot+1)&15;Yw=Y2 Yw+1,16);Bx;}};Ze LinkHistory Y5;Vi V2 Yk,Uo Yk;Vi trust Yk,active Yk,na;Vi rare,activeP
;Vh conf,Q8;Yd updateCoalitions(By Y9 N<4)Zd;Vh ev Yk,tmp Yk;Z8+1<N;++i Yb a=Vz],b=Vz+1];ev[i]=sv(Qf*Yg Uw(Qf Xb freq=0;Xe<Qq;j++)freq+=Y5.Yu[a][j]==b;trust[a]=freq;ev[i]+=conf*(Kk+40*Yg)*freq/16.;tmp[i]=ev[i];}na=0;trust[Z0.Hi]=0;Xe<N;j++H9 trust[j]<rare)active[na++]=j;Zc qidx=((H3)*58)/100;J6(tmp,tmp+qidx,tmp+(H3))Vm thr=tmp[qidx]Xb Xy=0;U4 Y9 Tp==N||ev[i]<thr||i-Xy+1>=16||!Zt(16)){Uf=Xy;k<=i;++k){V2[Xv]=i-k+1;Uo[Xv]=k-Xy+1;}Xy=Tp;}}}Vi BADA Yk,U6=0;Vh BESTV Yk;Yd refreshBad(Yx){Ze pair<Za,Zc>Wl Yk;Zc n=0;Yi+1<Hq Yb a=Xv,b=Z0[W3 Vm v=sv(Qf*Yg Uw(Qf;Wl[n++]={v-Xk v,Bz)-L8*L7[b],a};}U6=Xk 1,Y2 n,N/10));J6(Wl,Wl+U6-1,Wl+n);Z8<U6;++i)BADA[i]=Wl[i].Xw;}Jg propose(By,Ub&m,Zx Zs=0){Zu r0=Vb;Zj b0=Ku(r0 Wy,b1=Ku r0;if(N>=5&&b0<(Zs?3650722201u:2018634629u)Yb x=Wq(((Zu)b1*Ku N)Wy,y;{Ug xb=Z4[BADA[((b1 H2)*Ku U6)H2]],msk=-Wq((U6!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}Ug px=Z0[x];Zh Zj cs=Y2 Zs?Zs:24u,Ku J5[px]);Zu r1=Vb Xb prefDir=Pc(Zs Cg&&(r1 Wy<1073741824u C6=Y5.Yu[px][Zt(Qq)Lb y=Vx;}Vl!cs||Ku(r1 Wy<687194767u)y=Wq(((Zu)Ku r1*Ku N)Wy;Y6{Zj k1=1u+Ku(((Zu)Ku r1*cs)Wy Xb entry=Cu[Zy)px*24+Zt(Wq k1)];y=Z4[entry&0xFFFF];prefDir=entry H2;Va Tz)Yc Zu r2=Vb Xb glim=(Zs||Ku(r2 Wy<2576980378u)?Y2 6,N):N;Zc Js=1+Wq(((Zu)Ku r2*Ku glim)Wy;Zh Yr lt=x<y;Yr sd=(r2&1ULL)!=Pc(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zq Zs&&((r2>>42)&7ULL)<3ULL Yb clen=sd?V2[Z0[y]]:Uo[px];Js=clen Ws a1=sd?x+1:C9,x-Js+1),b1p=sd?y:x+1,c1=sd?Y2 H3,y+Js-1):y-1;Zc b2=sd?Y2 x,y+Js):Xk y+1,x-Js+1);Xx=0;V8=lt?a1:y;Jk=lt?b1p:b2;V4=lt?c1:x;Wt;Yo}if(N>=3&&b1<1073741824u Yb p1=Zt(N),d=1+pickDist(Vc),p2=p1+d;if(p2>=N)Yc Xx=1;V8=p1;V4=p2;Jk=-1;deltaSwap(W4;Yo}Zj rl=Ku(Vb Wy Xb Wu=1+(rl>=2362232013u)+(rl>=3435973837u)Zq rl>=3951369912u)Wu=4+Zt(5)Xb d=pickDist(Vc),i=Zt(N);Zh Yr fw=(Vb&1ULL)!=0;Xx=0;V8=fw?i:i-d;Jk=fw?i+Wu:i;V4=fw?i+Wu+d-1:i+Wu-Pe(V8<0||Jk<=V8||V4<Jk||V4>=N)Yc Wt;Yo}Wp four(By,Ub&m,Zc Yy,Zc Cx){Zu r=Vb Xb x=Zt(N),y Zq(r&7)<2&&U6)x=Z4[BADA[Zt(U6)]]Xb u=Z0[x]Zq(r&24)&&J5[u])y=Z4[Cu[24*u+Zt(1+Zt(Y2 12,J5[u])))]Vk];Vl(r&32)Cg Yb Q0[Zt(Qq)Lb y=Vx Lu y=Zt(N)Zq Tz)Kc a=Y2 x+1,y),c=Xk x+1,y)Xb p=1+Zt(Yy),q=1+Zt(Yy)Zq(r&192)Lo)p=V2[Z0[y]],q=Uo[u]Zq((r>>12)&15)<(Zx)Cx)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q Lu b=a+p,d=c+q;if(a<0||b>=c||d>N)Co;m.j=c;Z5 cross=Lx Yb x=V5(i-1),y=V5(j-1),v=V5(i),w=V5(j)Pv(y,w),t=sr(x,w)Pw;};cross(a,c);cross(b,d);Kn=(Yl[d]Lr[b])*(Yp[c]Tk[a])-(Yp[d]Tk[b])*(Yl[c]Lr[a]);Yo}Wp fourPrec(Zh J4;Wr)Hg:Uz[Xv]H9 Vx>=b&&Vx<d)Yc Uf=c;k<d;k++)Hg:V1[Xv]H9 Vx>=b&&Vx<c)Yc Yo}Wp fourFeas(Zh J4;Wr)if(k+d-b>hi[Xv])Yc Uf=c;k<d;k++H9 k+a-c<lo[Xv])Kc step=d-c-(b-a)Zq step)Uf=b;k<c;k++H9 k+step<lo[Xv]||k+step>hi[Xv])Yc Zd fourPrec(W4;Cc fourApply(J4;Zc temp Yk;Z5 p=Qh;Bi(p+a,p+b,temp);Bi(p+c,p+d,Hv)Qz+a+(d-c),p+b,(c-b)*Xc);Bi(temp,Hv,p+d-(b-a));Bi(Hv,Hv+(d-c),p+a);s.W8(a,d-1);}Wp Q9(Zh Yh){Zd Xx==2?fourFeas(W4:Xx==0?feasibleBlock(W4:L6(W4;}Z6 Yv applyMove(Yh Y9 Xx==2)fourApply(W4;Vl Xx==0)applyBlock(W4;Y6 applySwap(W4;s.W7;}Lp deltaF(Zh Yh,Zc phase,Za Zz=Un Y9 phase==0)Zd-Cd)Kn*Xl;Vj v=dlogqFast(s.G,Yg,Cd)Jh*0.001)-Zz*Cd)Kn*Xl-Cd)Jj*2e-6;Zd(Hk+Kn>B&&Kn>0)?-Z9:v;}Vh Cy(By,Zc phase Wz sum=Pb cnt Q1 it=0;it<4000&&cnt<600;it++){Hx,phase)Zq d<0&&isfinite(d)){sum+=-d;cnt++;}}Zd cnt?(sum/cnt)/0.9:1e-6;}Ze Zp K4;Vh U7=-Z9;Yd Ys(Yx Y9 Hk>B)Zd;Za f=s.F(H8 f>U7){U7=f;K4=s;}Cc budgetPhase(Zk,X8,Lq){Zp Bj=s;Za T0=Cy(s,Vc,0),T=T0,Uc=Un/T,Xy=Zv Zi long it=0;Hk>B;it++Y9(it&255)Lo Wz t=Zv Lz/Xk 1e-9
,Z3-Xy);T=T0*pow(1e-4,Ud);Uc=Un/T;}Hx,0)Zq d<0&&Qg>=fastAccept(d*Uc)Ts!Q9(W4)Zf Vp Zq Hk<Bj.Y8)Bj=s;}s=Jz(Bj);}Yt Zn{Ze V3 X7=1000000;Yr U8=Zo Zc X4=0,Y0 Yk={},D Yk,Vu Yk;alignas(32)X5 LOK[528],HIK[528],Xd[528];Yv adjust(Yx){Yi<Hq Yb&w=Vu[Xv];w=Ul w+(D[k]?2:-1),4,20);}Wf s);Yi<Hq)Y0[W3=Y0[k]+D[k];X4=Y0[N];}Vi Y7(Zc v,C7){Zd Xk{0,V6-k,k-Vs});}Yv refresh(Yx,C7 C6=Xv;LOK[k]=V6-k;HIK[k]=k-Vs;Xd[k]=Vu[v];D[k]=Xd[k]*Y7(v,k);}Yv Wf Yx){Yi<Hq)Lv,k)Ws Vv(Zh Ub&m)Kd X4?Y0[Tn]-Y0[V8]:0;}Hj Reject>Yr run(Zc Ja,Zc to,Zc sh,Zc&Xq,Reject&U9)Zh{Zb j0=Ja;j0<=to;j0+=16 Yb mx=0,sum=Pc(j0+15<=to){Zb j=j0;j<j0+16;Cq;}}Y6{Zb j=j0;j<=to;Cq;}Va mx>8)Yc Xq+=sum;if(U9(Xq))Yc}Yo}Hj Reject>Zc Vn(Zh Yh,Zc L9,Reject U9)Zh{if(U8)Zd 0;Ug a=V8,b=Jk,c=V4;if(Xx==2 Yb j=m.j,d=c+1,z=-L9 Zq!run(a,b-1,d-b,z,U9)||!run(j,c,a-j,z,U9)||!run(b,j-1,d-j-b+a,z,U9))Zd X7;Zd z;Va Xx Yb V7[c],u=Y7(x,c),v=Y7(y,a)Zq Xk Kf>8)Zd X7;Zd Xd[a]*u+Xd[c]*v-D[a]-D[c]Ws Xq=-L9;if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)Zd X7 Zq!run(a,b-1,c-b+1,Xq,U9)||!run(b,c,a-b,Xq,U9))Zd X7;Zd Xq;}Yv Ta(Zh Yh,Zc Xq Y9 U8)Zd;Ug was=X4;X4+=Xq;Ug a=V8,c=V4;if(Xx==1){Lv,a);Lv,c)Lu Uf=a;k<=c;++k)Lv,k)Zq X4){Uf=was?a:0;k<=(was?c:H3);++k)Y0[W3=Y0[k]+D[k]Zq was&&Xq)Uf=c+2;k<=N;k++)Y0[k]+=Xq;}}};Vh rent;Ze Vj blend=0.253,alive=1.29,valuePrice=1.16;Ze Vj drop=2.4;Yd rerank(Yx,Zc u Yb i=Jo,Yw=Tm r=1./(Ut)Vm Wl[24],Vg=0.002+100.0*Yg;Zc*Qt=Cu.data()+24*u;Hg:X6[u]Yb j=Vx,p=V5(j-1)Vm join=sv(Kf*Yg Uw(Kf,lost=sv(p,v)*Yg Uw(p,v)Xb dv=W2(v,i+(i<j)),du=W2(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yl[j]Lr[Tp],pm=Yp[j]Tk[Tp];dCv=Jl*pm-Uh*om;dCu=om*T7[u]-pm*O[u]Lu{ll om1=Yl[Tp]Lr[j+1],pm1=Yp[Tp]Tk[j+1],om2=Yl[i]Lr[j],pm2=Yp[i]Tk[j];dCv=om1*Uh-pm1*Jl;dCu=O[u]*pm2-T7[u]*om2;}Za penV=Vg*Y2 0.5,0.06*dv)+Ul 0.65*Za(dCv)Pq)Vm penU=Vg*Y2 0.5,0.06*du)+Ul 0.65*Za(dCu)Pq)Xb entry=((penV<=penU?2:1)<<16)|v;Za forgone=p<0?0:lost-Ca[p]Vm Xp=join-rent*To-L8*forgone-(1-L8)*L7[v]*Q7-Y2 penV,penU)-Vg*(0.25*abs(i-j)/N)Zq p>=0)Xp-=Q8*Vg*(trust[p]/16.0)Zq v==X6[u].Xz())Xp+=.35*Vg;Za z=join*r,reg=z-(L7[v]+Ca[u])*r,di=abs(Tp-j),fee=r*To Vm pu=dCu*(r*Xl),pv=dCv*(r*Xl)Vm Li=Ul Y2 pu+.1*du,pv+.1*dv),-1.,3.)Vm Qn=.29*Y2 8.,.2*Y2 du,dv))-.74*Y2 1.,.2*du)-.54*Y2 1.,.2*dv)Vm Lj=1.9*z+3.02*reg-1.16*Xk 0.,reg)-1.18*forgone*r-1.37*Y2 1.,fee);Lj+=Qn-.4*Y2 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X6[u].Xz());Lj-=alive*(p>=0?trust[p]/16.:0.);Lj-=valuePrice*(.39*Ul pu,-1.,3.)+.25*Ul pv,-1.,3.)-.24*Ul Y2 pu,pv),-1.,2.)+.71*Li+.51*Ul Li,0.,2.));Xp=(1.-blend)*Xp*(r*4.9)+blend*Lj-drop*(Tp==j)Xb k=Yw++;Y1 k&&Wl[Pj<Xp){Wl[k]=Wl[Pj;Qt[k]=Qt[Pj;--k;}Wl[k]=Xp;Qt[k]=entry;}}Vh initialExtraPrice(Yx Wz sum=T9;W0)sum+=abs(Za(Jl)*Yp[N]-Za(Uh)*Yl[N])*Xl;Zd Ul 0.003*N/(sum+0.1),0.45,4.0);}Vi tableQ Yk[32],slotsQ[25][32];Ze Zj Zl Bv;Yd fillQ(Zc u,Zx sh Yb cs=Y2 sh,(Zx)J5[u]);Z8<32;++i Yb h=slotsQ[cs][i];J0[i]=cs?Cu[u*24+h]:u;}Cc initQ(Zx sh){Z8<=N;i++)Zl[i][N]=Zl[N][i]=0;Uf=1;k<=24;++k Wz prob=0,g=Pb j Q1 i=1;i<=k;++i)g+=Un/i;Z8<k;++i){prob+=g/k;g-=Un/(Tp);Y1 j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Yq++u){fillQ(u,sh);W0)Zl[Wg=(sr(Kf&Ve+((sr(Kf Vr<<19);}}Vi oldP=2,GAP=6,coalP=3;Wp quick(By,Ub&m){Zu r=Vb Xb u=Ji Zu(Zj(r))*N)Wy Zq Zc(r>>Kj(r H2 Vk)*na)H2];Vl(r&3)Lo&&U6)u=BADA[((r H2 Vk)*U6)H2]Xb id=0,x=Jo,e=J0[(r>>35)&31]Xb v=e Vk;if(Ji r>>47)&7)<oldP Cg){id=((r>>56)*Qq)>>8;Q0[id]Zq v<0||V5(x+1)==v){id=Y5.alternative(u,id,(r>>4)&255);Q0[id Lb}e=v Ws y=Vx Zq Tz)Yc Yr X1=x<y;Yr X2=((e H2)&&((r>>40)&3))?Yr(e Vr:
Yr(r>>42&1)Xb Js=1+Ji(r>>50 Vk)*GAP)>>14)Zq Ji r>>43)&7)<coalP)Js=X2?V2[v]:Uo[u];{if(X2?(x+Zc(X1)<V6-8||x+Zc(X1)>Vs+8):(y-Zc(X1)<Ke-8||y-Zc(X1)>Qm+8))Yc Va!(e H2)&&oldP>Zc(r>>47&7)Cg Yb ref=id;Js=Pe(X2){Y1 y+Js<N&&Y5.Yu[Z0[y+Js-1]][ref]==Z0[y+Js])++Js Lu{Y1 x>=Js&&Y5.Yu[Z0[x-Js]][ref]==Z0[x+1-Js])++Js;}}Zc z=X2?y+Js:x+1-Js;Zc a=V8=X1?Y2 x+1,C9,z)):y;Zc b=Jk=X1?(X2?y:x+1):Y2 x,Xk y+1,z))Xb c=X1?Xk y,Y2 N,z)):x+1;V4=c-1;Zc i=a?Z0[a-1]:N,j=Z0[b-1],k=Z0[c-1],A=Z0[a],D=Z0[b],C=c==N?N:Z0[c];Zj g=Zl[i][D]+Zl[j][C]+Zl[k][A],h=Zl[i][A]+Zl[j][D]+Zl[k][C];Jh=Zc(g&Xn-Zc(h&Xn;Jj=Zc(g Jn-Zc(h Jn;Kn=(Yl[c]Lr[b])*(Ux)-(Yp[c]Tk[b])*(Us);Yo}Vi crossed Yk[6],xc Yk,scan;Vh term,Jt;Ze X5 Lk Bv;Z6 Zc Bk(Yx,Zc a,Zc c Ql=Z0[a-1],v=Z0[c-1],V7[c];Zd Lk[u][y]+Lk[v][x]-Lk[u][x]-Lk[v][y];Cc pairCuts(Yx,Zc u Yb a=Jo+1,n=0,k[6]Zq a<N)Zb z=0;z<J5[u];z Qx b=Z4[Cu[24*u+z]Vk]Xb d=abs(b-a)Zq!b||d<2 Xj v=Z0[b-1],V7[b]Xb A=W2(x,b)+W2(y,a)Xb B=W2(u,b-1)+W2(v,a-1)Xb g=Bk(s,Qf-Zc(term*28000*Cd(d)/N+.16*Y2 9,Y2 A,B)))H8 n>=6&&g<=k[5]Xj t=Y2 n,5);Y1 t&&k[Pk<g)k[t]=k[Pk,Hr[t]=Hr[Pk,--t;k[t]=g;Hr[t]=y;n=Y2 6,n+1);}xc[u]=n;}Wp braid(Lc,Zc Yy,Zc Cx Ql=Vf(N),x=Jo+1 Zq!xc[u]||x>=N)Kc y=Z4[Hr[Vf(1+Vf(xc[u]))]]Zq x>y)Qk(x,y)Zq!x||x+1>=y)Kc a=0,b=0,c=0,d=Tm Z2=-1e99;Xe<scan;j++){Zu w=Kg Xb i=1+Ji(w Wy*Yy)Wy Xb k=(w&15)<(Zx)Cx?i:1+Ji(w>>8 Vk)*Yy)H2)Xb A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zq!A||A<0||B>=C||D>=N Xj f=w&16?Bk(s,A,C):Bk(s,B,D);ll Y8=(Yl[D]Lr[B])*(Yp[C]Tk[A])-(Yp[D]Tk[B])*(Yl[C]Lr[A])Vm q=f-Y8*Jt;if(q>Z2)Z2=q,a=A,b=B,c=C,d=D,Kn=Y8;Va!a)Co;m.j=c;Z5 B9=Lx Yb x=Pl,y=Z0[j-1],v=Vz],w=Z0[j]Pv(y,w),t=sr(x,w)Pw;};B9(a,c);B9(b,d);Yo}Vh coins[4096];Vi multiK,nShift;Wp fan(Lc,Vw slack,Za&Wm){Zu a=Kg,b=Kg Xb u=Ji Zu(Zj(a))*N)Wy Zq Zc(a>>Kj(a H2 Vk)*na)H2];Vl!(a&3)&&U6)u=BADA[((a H2 Vk)*U6)H2]Xb i=Jo+1,e=J0[a>>35&31],v=e Vk;if(Zc(a>>46&7)<oldP Cg){Q0[(a>>56)*Qq>>8 Lb e=v Ws j=Vx Zq i==j||i-1==j)Yc Yr X2=e H2&&(a>>40&3)?Yr(e Vr:Yr(a>>42&1)Zq X2?W2(v,i-(i>j))>8:W2(u,j-(i<=j))>8)Kc x=i==N?N:Vz],y=!j?N:Z0[j-1];ll q=Yl[j]Lr[i],p=Yp[j]Tk[i]Vm P=Xl*Zz*p,Q=Xl*Zz*q;Zc Js=Zc(a>>43&7)<coalP?(X2?V2[v]:Uo[u]):1+Ji(a>>50)*nShift)>>14)Xb mn=i<j?(X2?j+1:0):j+1,mx=i<j?(X2?N:i-1):i-Pe(mn>mx)Kc k=X2?Y2 mx,j+Js):Xk mn,i-Js);Zj l=Zl[Wg,h=Zl[u][x]+Zl[y][v];Vj Vg=Yg*Kk;Za th=1/Uc,Z2=Pb kept=-1;B1<multiK;t Qx w=k+(X2?t:-t)Zq w>mx||w<mn)w=X2?mn+t-1:mx-t+Pe(w<mn||w>mx)Xg Zc o=w?Z0[w-1]:N,d=w<N?Z0[w]:N;Zj ge=l+Zl[y][d]+Zl[o][x],L9=h+Zl[o][d]Xb dg=Zc(ge&Xn-Zc(L9&Xn,dr=Zc(ge Jn-Zc(L9 Jn Vm Ju=coins[b&4095]*th;Za z=slack+dg*Vg-dr*2e-6-(Yl[w]Lr Kx*P+(Yp[w]Tk Kx*Q+Ju;if(z>Z2){Z2=z;Wm=Ju;kept=w;Jh=dg;Jj=dr;Xg}b>>=12;Va kept<0)Yc k=kept;V8=Y2{i,j,k});V4=Xk{i,j,k})-1;Jk=i+j+k-V8-V4-1;Kn=(Yl[k]Lr Kx*p-(Yp[k]Tk Kx*q;Yo}Vi maxBlock,extendC;Jg lift(Yh,Zn&w,Za Ju,Vy,RNG&r Xi=Tn;Yr Xf=b-a<c-b;if(Y2 b-a,c-b)>4||c-a<3)Yc Zu keep[8]={};Z5&Qt=Xf?L2:L1;Z5 B9=Xh v La*p=&Qt[Lg*v]Yz z=0;z<Lg;z++)keep[z]|=p[z];}Xb l=Xf?b:a,h=Xf?c:b;Uf=Xf?a:b;k<(Xf?b:c);k++)B9(Xv)Xb p Yk,t Yk,n=0,f=0;Yr spread=extendC&&Vf(16)<extendC;Zc Jb=-1;Zb d=0;d<h-l;d Qx k=Xf?l+d:h-d-1,x=Xv;Yr force=keep[x>>6]>>(x&63)&1 Zq!force&&spread&&k==Jb){force=Ky;B9(x)C8 force Y9 n>=maxBlock)Yc t[n++]=x;if(spread&&((Xf?V2[x]:Uo[x])>1))Jb=k+(Xf?1:-1)Lu p[a+f++]=x;Va!n||!f)Yc if(Xf){Bi(Lw+a,Lw+b,p+a+f);Bi(t,t+n,p+c-n)Lu{Tb(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Bi(Lw+b,Lw+c,p+a+n)Ws dg=0,de=0,Vn=-w.Vv(m),u=V5(a-1),v=u;ll po=Yl[a],dc Q1 i=a;i<=c;i Qx x=i
==c?V5(c):p[i],y=V5(i);Zj j=sr(u,x),k=sr(v,y);dg+=Zc(j&Ve-Zc(k&Ve;de+=Zc(j Vr-Zc(k Vr;u=x;v=y;if(i==c)Xg Zc d=W2(x,i)Zq d>8)Yc Vn+=d*w.Vu[x];dc+=(po-Yl[Z4[x]])*T7[x];po+=O[x]C8 Hk+dc>B||dg*Kk*Yg-de*2e-6-Zz*dc*Xl+Ju<=Zr*Vn)Yc Bi(p+a,p+c,Lw+a);s.W8(a,c-1);Hk+=dc;s.Gi+=dg;s.Ei+=de;s.syncGE();w.Ta(s,m,Vn);Yo}Vh Ll[65536],therm,baseNoise;Vi lenG,keepG;Jg heatBath(Lc,Vw Zr,Za&Wm Yb a=(U6&&Vf(4)Lo)?(Z4[Jp]+1)%N:Vf(N)Xb Wu=Y2 N-a,Vf(16)<keepG?V2[Z0[a]]:1+Vf(lenG))Xb b=a+Wu,V7[b-1],lo0=0,hi0=N-Wu;Zb i=a;i<b;i++Ql=Vz];lo0=Xk lo0,Ke-i+a);hi0=Y2 hi0,Qm-i+a)C5:V1[u]H9 Vx<a)lo0=Xk lo0,Vx+1)C5:Ur)if(Vx>=b)hi0=Y2 hi0,Vx-Wu)C8 lo0>hi0)Kc l=V5(a-1),h=V5(b);Z5 Xp=Lx){Zj z=sr(i,j);Zd Zc(z&Ve*Yg*Kk-Zc(z Vr*2.e-6;}Vm Q7=Zz*Xl*(Ux),beta0=Zz*Xl*(Us)Vm c0=Xp(l,x)+Xp(y,h)-Xp(l,h)-Q7*Yl[a]+beta0*Yp[a];Zx Vq=Kg Vk;Za T=therm/Uc,ss=Pb Wj=-1;Za Z2=c0+T*baseNoise*Ll[Kg Vk]-Y2 2.e-3,Zr*8)Yz k=lo0;k<=hi0+Wu;k++Y9(k>=a&&k<=b)||(k<a?k:k-Wu)<lo0||(k<a?k:k-Wu)>hi0 Xj i=V5(k-1),j=V5(k)Vm z=Xp(i,x)+Xp(y,j)-Xp(i,j)-Q7*Yl[k]+beta0*Yp[k]Vm nx=Ll[(Vq+k)Vk]*T;if(z+nx>Z2)Z2=z+nx,Wj=k,ss=nx;Va Wj<0)Yc V8=Y2 a,Wj);V4=Xk b,Wj)-1;Jk=Wj<a?a:b;Wt;Wm=Xk 0.,ss);Yo}Vi invK,invQ Yk[12],nr Yk;Yd Uv{Ya v Qx n=Tm Qj[12];Ye{if(Xd[Wg<-1e6 U0 x=Xd[Wg-Q7*Ca[u]Xb t=Y2 11,n)Zq n==12&&x<=Qj[11])Zf Y1 t&&x>Qj[Pk)Qj[t]=Qj[Pk,Tt[t]=Tt[Pk,t--;Qj[t]=x;Tt[t]=u;n=Y2 12,n+1);}nr[v]=n;}}Vi layers;Vh Tc,Lm,recovery;Vh weightR,limitR,pruneR,Bl;Ze array<ll,3>oldKey[24];Vi W9;Vi tick,Bm;Vh caution;Vi dead Bv;Vi nextK,stepK;Z6 Yv turn(Pn Ub&m,Zc Xq Y9 w.U8){Vp;Zd Ws*Pt(t,p,Xc*x)Qz,T3;Qs(p+y,B7+y,p,Xc*x);Qs(p,t,Xc*y)Ws was=w.X4;w.X4+=Xq;Zc Xy=was?Tq[V8]:0;ll o=Yl[V8],r=Yp[V8]Yz k=V8;k<=V4;k Qx v=Xv;Z5&z=data0[v];Vx=k;Yl[W3=o+=z.o;Yp[W3=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Xd[k]=w.Vu[v];w.D[k]=b*C9,Xk l,h));Tq[W3=Xy+=w.D[k]C8 w.X4 Y9!was)Cs(Tq+1,Tq+V8+1,0)Zq!was)Cs(Tq+V4+2,Tq+N+1,Xy);Vl Xq)Uf=V4+2;k<=N;k++)Tq[k]+=Xq;}s.W7;}Jg Td;Jg Ln(Pn Ub&m,Za room,Vy,Zc Wv Y9 Wv==W9)Td=Zo Zc L9=w.Vv(m);oldKey[Wv]={Hk,s.Gi,s.Ei};Z5 no=[]Wq{Yc}Xb v=Pm,m,L9,no)Zq v==w.X7)Yc turn(s,w,m,v);room-=v*Zr;Zc cuts[3]={V8,V8+Tn-Jk,Tn}Xb g=-1;Za Cz=1e5;Uf:cuts)if(k&&k<N Yb x=Z0[Pj,y=Xv Le Vm z=B2-.002*((e Jn*Kk)-Ca[x]-L7[y]Zq z<Cz)g=k,Cz=z;Va g>0 Ql=Z0[g-1],v=Z0[g]Xb limit=Y2 J5[u],stepK)Xb n=Y2 invK,nr[v])Vm Z2=Wv?-Lm:0.,remain=Tm Bn=Wv?-Lm-limitR*Bl:0.;Za ceiling=Wv?pruneR*Bl:0.;Ub more,C0;Zc arg1=N,arg2=N;Zh Yr branch=Wv&&!Td;Za Xw=Z2,K5=0.;Zc Jv=limit+n;Zc trials=Jv?nextK:Pb z0=0,Wu=1;Zc a0=Z0[g-1],b0=Z0[g];Zj L9=Zl[a0][b0]Yz t=0;t<trials;t+=2 Yb z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;Zc i=g,j=g;if(z<limit)j=Z4[Cu[u*24+z]Vk];Y6 i=Z4[Tt[z-limit]]+1;Zc Js=Wu Zq++z0==Jv)z0=0,++Wu;if(i==j||i==j+1 Xj a=Y2 i,j),b=Xk i,j)Xb xi=i==g?a0:Pl,yi=i==g?b0:i==N?N:Vz],xj=j==g?a0:j?Z0[j-1]:N,yj=j==g?b0:Z0[j];Zj one=Zl[xi][yj],two=L9+(i==g?Zl[xj][yj]:Zl[xi][yi]);ll po=Yl[i],pp=Yp[i],O2=Yl[j]-po,P2=Yp[j]-pp;Zc k0=i>j?Xk a+1,b-Js):C9,a-Js),k1=i>j?Y2 b-1,a+Js):Y2 N,b+Js)Pr k=X2?k1:k0;if(k==a||k==b)Zf Ub h;Zc L=h.a=Y2 a,k),D=Xk b,k),C=h.b=a+b+k-L-D;h.c=D-Pe(L==V8&&D-1==V4&&C==cuts[1]Ts!w.U8&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8)Xj xk=k?Z0[Pj:N,yk=k<N?Xv:N;Zj A=one+Zl[xj][yk]+Zl[xk][yi],Z=two+Zl[xk][yk];h.dGi=Zc(A&Xn-Zc(Z&Xn;h.dEi=Zc(A Jn-Zc(Z Jn;h.dC=(Yl[k]-po)*P2-(Yp[k]-pp)*O2;Za rem=room+h.dGi*Kk*Yg-Kq*h.dEi-h.dC*Zz*Xl;Zc d=w.Vv(h)Zq rem+Zr*d<=Bn Xj p=Pm,h,d,Xh z){Zd rem<=Zr*z+Bn;}H8 p==w.X7||rem<=Zr*p+Bn U0 Kl=room+deltaF(s,h,1,Zz)Vm K6=Kl-Zr*p;if(K6<=Bn
)Zf array<ll,3>Wl{Hk+h.dC,s.Gi+h.dGi,s.Ei+h.dEi}Xb ix=Wv;Y1 ix<=W9&&oldKey[ix]!=Wl)ix++Zq ix<=W9 Ts K6>0 Y9!Y3,h))Zf turn(s,w,h,p);Yo}{Z5 weak=Xh x,Zc y Y9 x==N||y==N)Zd 0.;Za q=Ca[x]+L7[y]Le;Zd q-B2+.002*((e Jn*Kk);}Vm opt=Xk{weak(xi,yj),weak(xj,yk),weak(xk,yi)});K6+=Y2 ceiling,weightR*opt)Zq K6<=H4 Xj x=Z0[L],y=Z0[D-1]Zq tick-dead[x][y]<Bm)K6-=caution*Bl;if(K6<=H4||!Y3,h)Ts K6>Z2 Y9 branch)C0=more,Xw=Z2,K5=remain;Z2=K6;more=h;remain=Kl;arg1=x;arg2=y;}Vl h.a!=more.a||h.b!=more.b||h.c!=more.c){C0=h;Xw=K6;K5=Kl;}Bn=Xk Bn,H4-ceiling);}}Va more.b Y9 Ln(s,w,more,remain,Hl,Wv-1))Yo dead[arg1][arg2]=tick;if(C0.b&&!Td){Td=Ky;if(Ln(s,w,C0,K5,Hl,Wv-1))Yo}}}Ub inv;inv.a=V8;inv.c=V4;inv.b=cuts[1];inv.dC=-Kn;inv.dGi=-Jh;inv.dEi=-Jj;turn(s,w,inv,-v);Yc}Yt Survival{Zc H6=0,n Yk,X0 Yk;Yv Ta(Yx){++H6 Qi Ql=Xv,v=V5(k+1)Zq n[u]&&X0[u]==v)n[u]++;Y6 n[u]=1,X0[u]=v;}}Za strength Y4 Kd n[a]&&X0[a]==b?Y2 1.,Za(n[a])/Xk H6,1)):0.;}}Wa;Yt Trellis{using U64=Zu;Ze V3 M=3841,H=8192,K=12288,J=4096;Yt Arc{J7 v,Jb;Pd Front{Zc tail,Yu;Za score;Pd Set{U64 Wl;Zc head;ll Wb;U64 sig;Pd Map{Set Ww[M+1]Xb Yw=Pb Qt[H]={};X5 Wx[4][J],Yu[4][M+1];Yv Wf){Yw=0;memset(Qt,0,sizeof(Qt));memset(Wx,0,sizeof Wx)Ws slot(U64 x){Zx g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Y1 Qt[g]&&Ww[Qt[g]].Wl!=x)g=(g+1)&(H-1);Zd g Ws B9(U64 x,U64 sig=0 Yb&i=Qt[slot(x)]Zq!i){i=++Yw;Ww[i]={x,-1,0,sig}Yz Hu<4;b++La&w=Wx[b][(sig>>(b*12))&(J-1)];Yu[b][i]=w;w=i;}}Zd i;}}tables[2];Front line[2][K];Arc choice Yk[K];X5 p[M]Yk;U64 Wl[512],Q4[M],tag Yk,K8[M]Xb n=Pb Bo=3840;Za Xy=0.283,Yu=Xy;Trellis(){RNG r(93979)Yz z=0;z<512;z++){Wl[z]=(Kg&~511ull)|z;if(z<505)tag[z]=Kg&~(U64(J-1)<<((z&3)*12));}}Yv save(Yx,Za Ud Y9 Ud<Yu||n>=Bo||n>=M-1)Zd;C1(Qh,N,p[n++]);Yu+=(.985-Xy)/Bo;}Yv solve(Zk,Za Te,Zc Wc=0,Za Zz=1.){C1(Qh,N,p[n])Xb r=n+1-Wc;Wd(Q4,r,0);Wd(K8,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->Wf);x->Ww[x->B9(0)].head=0;u[0]={N,-1,0}Vm Wn=Yg*Kk;Za Z2=Wi;Zc end=-1,idx=-1;Za Wm=0;Z5 w=[&]Y4{Zj h=Zl[a][b];Zd(h&Xn*Wn-(h Jn*Kq;}Xb by[M]Qi Ps y->Wf)Yz j=0;j<r;j Qx v=p[j+Wc][k];Q4[j]^=Wl[v];K8[j]^=tag[v];by[j]=y->B9(Q4[j],K8[j])Ws q=Pb ref=Xv,Q8=k?Z0[Pj:N;Wm+=w(Q8,ref)Lr[k]*T7[ref]*Xl*Zz;Zb h=1;h<=x->Yw;h++){Set&Ja=x->Ww[h]Zq Ja.head<0)Zf Zb Hu<4;b++)Zb t=y->Wx[b][(Ja.sig>>(12*b))&(J-1)];t;t=y->Yu[b][t]){U64 Xq=Ja.Wl^y->Ww[t].Wl;Zc z=Xq&511 Zq(z&3)!=b||z>=N||Xq!=Wl[z]||lo[z]>k||hi[z]<k U0 Kl=-1e30;Zc arg Q1 i=Ja.head;i>=0;i=u[i].Yu Wz f=u[i].score+w(u[i].tail,z)Zq f>Kl)Kl=f,arg=i;}Kl-=Ja.Wb*T7[z]*Xl*Zz;Set&to=y->Ww[t];to.Wb=Ja.Wb+O[z]Zq q>=K)Zf choice[k][q]={(J7)z,(J7)arg};v[q]={z,to.head,Kl};to.head=q;if(t==by[r-1]Yb X0=k+1<N?Z0[W3:N;Za f=Kl-Wm+w(z,X0)-w(ref,X0)Zq f>Z2)Z2=f,end=k,idx=q;}++q;}Va!q)Xg Qk(Kf;Qk(x,y)C8 end<0)Zd;Z5 Cb=Z0;Uf=end;k>=0;k--La a=choice[k][idx];idx=a.Jb;Cb[k]=a.v;Va X3(Cb)&&scoreF(Cb)>s.F()+Wi Y9 fullCost(Cb)<=B)s.Wf Cb),Yj Vl Zz<2.5&&Zv<Te)solve(s,Te,Wc,Zz==1.?1.5:2.5);}}};Ze Trellis net;Yt Flow{Zu known Yk[8]={};X5 Jb Yk={},Li Yk={}Xb periods=Tm turn=1.,nov=1.,response=1.,switched=-1.;Yv observe(Yx,Za Xr Yb dif=0,B9=0,dist=0 Qi Ql=Xv,v=k==H3?N:Z0[W3;Zu&Qt=known[u][v/64],h=Qd(v&63);dif+=v!=Jb[u];B9+=!(Qt&h);Qt|=h;dist+=Y2 12,abs(Li[u]-k));Li[u]=k;Jb[u]=v;Va++periods==1)Zd;Za z=dif+.03*N;turn+=.2*Cd(dif)/N-turn);nov+=.2*(B9/z-nov)Vm movement=Ul dist/(9.*z)-(1.23-.46*Xr),-.55,.55);response=exp(0.5625*movement)Vm detect=nov;if(switched<0&&Xr<Tc&&Xr>=.18&&detect<0.07){switched=Xr;Tc=Xr;}}}Kz;Yt
Pivot{Zc mode=1,extent=12,outer=5;Zc every=2048,Cx=5;Za heat=.35,Xy=.28;Yt Option{ll Y8;Za Wl;Zc cut,K6,risk,Xq;Pd List{Option a[16]Xb n,edge;Yv put(Option q Yb j=n++;Y1 j&&a[j-1].Wl<q.Wl)a[j]=a[j-1],--j;a[j]=q;}Pd Pick{Ub m;Zc mid=0,Xq=Tm Xp=0,Wl=0;};Vh jitter(Za amp,Zx Cw,Zc u,W5 amp*Ll[((Cw^Zx(u*509+v))*0x9e3779b9u)H2];}Yr choose(Yx,Zh Zn&w,Zc h,Vy,Za Ju,Za scatter,Zx Cw,Pick&Cb){List X1[41],Xf[41]Xb sizes[2]={};Vj Wn=Yg*Kk;Zh Yr clean=T8+s.G>=1.;Ug f=Z0[h-1],t=Z0[h];Zx Bh=Zl[f][t]Pr n=X2?N-h:h;Z5 groups=X2?Xf:X1;Zb Jc=0;Jc<=Y2 n-1,extent);Jc Qx i=X2?h+Jc:h-Jc;Zc u=X2?Vz]:Pl Zq W2(u,h-1+X2)>8||(!Jc&&mode==2))Zf Z5&q=groups[sizes[X2]];q.n=0;q.edge=u Zq!Jc)q.put({0,0,h,0,0,0});Y6 Zb Wu=1;Wu<=Y2 n-Jc,outer);Wu Qx c=X2?i+Wu:i-Wu;Ub m;V8=X2?h:c;Jk=i;V4=(X2?c:h)-1 Zq!Y3,m))Xg Zc Xq=Pm,m,w.Vv(m),[]Wq{Yc}H8 Xq==w.X7 Xj p=c?Z0[c-1]:N,d=c<N?Z0[c]:N;Zx L9=Zl[p][d]+Zl[Pl][Vz]];Zx Lj=X2?Zl[p][t]+Zl[Pl][d]:Zl[p][Vz]]+Zl[f][d]Xb g=Zc(Lj&Xn-Zc(L9&Xn,r=Zc(Lj Jn-Zc(L9 Jn;ll money=(Yl[Tn]Lr Kx*(Yp[i]Tk[V8])-(Yp[Tn]Tk Kx*(Yl[i]Lr[V8]);q.put({money,g*Wn-r*Kq-money*Zz*Xl-Xq*Zr,c,g,r,Xq})C8 q.n)++sizes[X2];}}Zb Ui<sizes[0];a++)Zb Hu<sizes[1];b++La&x=X1[a];Z5&y=Xf[b]Xb u=x.edge,v=y.edge Zq(u==f&&v==t)||(mode==3&&u!=f&&v!=t))Zf Zx e=Zl[Wg Xb g=Zc(e&Xn-Zc(Bh&Xn,r=Zc(e Jn-Zc(Bh Jn Vm C2=g*Wn-r*Kq+Ju;Za noise=jitter(scatter,Cw,Kf Vm Q3-1.e-12;Z8<x.n;i++La&l=x.a[i]Zq clean&&l.Wl+y.a[0].Wl<cutoff)Xg Xe<y.n;j++La&z=y.a[j]Zq clean&&l.Wl+z.Wl<cutoff)Xg Ub m;V8=l.cut;V4=z.cut-1;Jk=Jo+1;m.j=Vx;Jh=g+l.K6+z.K6;Jj=r+l.risk+z.risk;Kn=l.Y8+z.Y8;Zc Xq=l.Xq+z.Xq;Za d=Uj,1,Zz)-Zr*Xq;if(d+Ju<=0 U0 X4=d+Ju+noise;if(X4>Cb.Wl)Cb={m,h,Xq,d,X4},Q3-1.e-12;}}}Zd Cb.mid!=0;Cc apply(Pn Pick&Cb La&m=Cb.m;Zc h=Cb.mid;Z5 b=Lw Zq Jk<h)rotate(b+V8,b+Jk,b+h)Zq m.j>h)rotate(b+h,b+m.j,b+Tn);T4 s.W7;w.Ta(s,m,Cb.Xq);}Yr drive(Wh h=1+Vf(H3)Zq U6&&Vf(8)<Cx)h=Y2 H3,Z4[Jp]+1);Pick a;Zx Cw=Kg Zq!choose(s,w,h,Hl,coins[Cw&4095]/Uc,heat/Uc,Cw,a))Yc apply(s,w,a)Zq!w.X4)Yj Yo}};Yd refreshValues(Yx){Zb Ui<N;++a){Bz=-1e9;Zb c:X6[a])Bz=Xk Bz,sv(a,c)*Yg Uw(a,c)-L8*L7[c]);}Cc mirror(Zk,Zn&w,Zx Zs){Ba=!Ba;Qk(O,T7);Qk(V1,Uz);Qk(L1,L2);Tb(topo.Yn,topo.Qp);Vd Yb l=lo[i];lo[i]=H3-hi[i];hi[i]=H3-l;B4};Qk(Ca[i],L7 Kx;xc[i]=0;Xe<i;j++){Qk(SR[i*N+j],SR[j*N+i]);Qk(Lk[W6,Lk[j]Kx;Qk(tax[W6,tax[j]Kx;Qk(Xd[W6,Xd[j]Kx;Qk(dead[W6,dead[j]Kx;}}B1<Qq;t Qx a Yk;Wd(a,N,-1);Yf Yb Q0[t]Zq v>=0)a[v]=u;}Ye Y5.Yu[u][t]=a[u];}Y5.Bx;Z5 flip=[&](Zp&x){Tb(x.p.Yn,x.p.Qp);x.W8(0,H3);};Qk(V2,Uo)Zq Wa.H6){Survival tmp{};tmp.H6=Wa.H6;Wd(tmp.X0,N,-1)Ua a Qx b=Wa.X0[a]Zq b>=0)tmp.X0[b]=a,tmp.n[b]=Wa.n[a];}Wa=tmp;Va Kz.periods Yb L9 Yk;Wd(L9,N,N)Ua a++){L9[Kz.Jb[a]]=a;Kz.Li[a]=H3-Kz.Li[a];}C1(L9,N,Kz.Jb)Ua a++){Kz.known[a][N/64]&=~(Qd(N%64))Yz Hu<a;b++La&x=Kz.known[a][b/64];Z5&y=Kz.known[b][a/64]Zq((x>>(b%64))^(y>>(a%64)))&1)x^=Qd(b%64),y^=Qd(a%64);}}}flip(s);flip(K4);w.Wf s)Qi)Tq[W3=Tq[k]+w.D[k];Z8<Hm;i++)Tb(net.p[i],net.p[i]+N)Xb lower Yk,upper Yk;Yf Yb a=Ke,b=Qm C5:V1[u])a=Xk a,Vx+1)C5:Ur)b=Y2 b,Vx-1);lower[u]=a;upper[u]=b;}Vj local=.47,dis=.65,Y8=.72;Ye V9(Xd[Wg>-100. Yb i=Jo,j=Vx;Z5 penalty=Xh a,C7,Zc d Yb Wj=k-(d<k)Vm charge=Za((Yl[k]Lr[d])*T7[a]-(Yp[k]Tk[d])*O[a])*Xl;Zc Js=C9,Xk lower[a]-Wj,Wj-upper[a]));Zd Y8*Ul charge,-.4*Bl,2.*Bl)+dis*Bl*Y2 1.,.24*Js);}Vm fee=Y2 penalty(u,j,i),penalty(v,Tp,j));Xd[Wg=sv(Kf*Yg-Kw(Kf-.075*To-local*(fee+Bl*.55*abs(i-j)/N);}Jq;J2;}Ze V3 archEvery=32,archLen=5;Ze constexpr Za archStart=.29,archHeat=1.3;Jg arch(Wh
u=Vf(N)Zq U6&&Vf(3)Lo)u=Jp Xb v=J0[Vf(32)]Vk;if(Vf(3)Lo&&nr[u]){v=u;u=Tt[Vf(Y2 nr[v],5))]Ws b=Jo+1,c=Vx Zq b+2>c)Kc l=Y2 b,1+Vf(archLen)),q=Y2 N-c,1+Vf(archLen)H8 Vf(2))l=Uo[u]Zq Vf(2))q=V2[v]Xb a=b-l,d=c+q;if(a<0||d>N)Kc lo0=Xk{b+1,Ke-4,V6-5}),hi0=Y2{c-1,Qm+6,Vs+5}H8 hi0<lo0)Yc ll L=Us,R=Yl[d]Lr[c],P=Ux,Q=Yp[d]Tk[c]Xb V7[d-1],i=a?Z0[a-1]:N,j=d==N?N:Z0[d],f=Z0[b],t=Z0[c-1];Zx B9=Zl[i][f]+Zl[t][j]+Zl[Wg;Zx sub=Zl[i][x]+Zl[u][f]+Zl[t][v]+Zl[y][j]Vm temp=archHeat/Uc;Za Z2=0;Pivot::Pick Cb;Zb h=lo0;h<=hi0;h Qx k=Z0[h-1],z=Z0[h];Zx A=B9+Zl[k][x]+Zl[y][z],B0=sub+Zl[k][z];Ub m;Tu=b;m.j=c;V4=d-1;Jh=Zc(A&Xn-Zc(B0&Xn;Jj=Zc(A Jn-Zc(B0 Jn;Kn=(Yl[h]Lr[b])*P-(Yp[h]Tk[b])*L+(Yp[c]Tk[h])*R-(Yl[c]Lr[h])*Q;Za K5=coins[Kg&4095]*temp;Za raw=Jh*Yg*Kk-Jj*2.e-6-Kn*Zz*Xl+K5;if(raw+Zr*w.Vv(m)<=Z2)Zf Ub p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;Z5 no=[]Wq{Yc}Xb X1=Pm,p,w.Vv(p),no)Zq X1==w.X7 Xj Xf=Pm,p2,w.Vv(p2),no)Zq Xf==w.X7 U0 Xq=Uj,1,Zz)+K5-Zr*(X1+Xf)Zq Xq<=Z2||!Y3,p)||!Y3,p2))Zf Z2=Xq;Cb={m,h,X1+Xf,Xq,Xq}C8!Cb.mid)Yc Pivot::apply(s,w,Cb)Zq!w.X4)Yj Yo}Yt Drift{J7 lag[32]Yk;Zc at=Tm ema=-1;Za observe(Yx,Zc n,Za goal,Zc Kp,Za Tf,Za Q7 Yb different=0,index=at++%n;Vd Ql=Vz],v=V5(Tp);different+=lag[index][u]!=v;lag[index][u]=v;Va at<=n)Zd 1.;Za Bp=(different+.05*N)/(Kp+.05*N)Vm ref=(N*(1.-exp(-Tf*8192*n*.46/N))+.05*N)/(goal+.05*N)Vm rel=Ul Bp/ref,.35,2.5)Zq ema<0)ema=rel;ema+=.17*(rel-ema);Zd pow(ema,Q7);}}drift;Jg fleet(Wh m=1+Vf(1+Vf(5)),a[36],n=0;Yr Bg Yk={};Z5 f=Xh x,Zc y){Zd sv(x,y)*Yg-Kw(x,y);}Xb u=U6?Vf(2)?Jp:Vf(N):Vf(N)Xb c=Jo+1,d=Z4[J0[Vf(32)]Vk]Xb w0=16+Vf(60)Yz h=0;h<60&&n<36;h++Wz Cz=1e6;Zc Wj=-1;Zb z=0;z<4;z Qx i=h<2?(h?d:c):((h&1)?c:d)+Vf(2*w0+1)-w0;if(i<0||i+m>N Xj j=i;Y1 j<=i+m&&!Bg[j])j++Zq j<=i+m)Zf Z5 Bf=Xh k Y9!k||k==N)Zd 0.;Zc a=Z0[Pj,b=Xv;Zd f(Qf-Ca[a]-L7[b];}Vm q=Bf(i)+Bf(i+m)Zq q<Cz)Cz=q,Wj=i;Va Wj>=0)Cs(Bg+Wj,Bg+Wj+m+1,Ky),a[n++]=Wj;Va n<3)Yc Lt>v(n*n,-1e9)Yz h=0;h<n;h Qx i=a[h],l=0,b=N-m;Yi<m;k++Ql=Vz+k]Yz y:Ur)if(Z4[y]>=i+m)b=Y2 b,Z4[y]-m)Yz y:V1[u]H9 Z4[y]<i)l=Xk l,Z4[y]+1);}B1<n;t Qx j=a[t]Zq j<l||j>b Xj z=0,k=0 Zi;k<m;k++Ql=Vz+k],d=w.Y7(u,j+k)Zq d>8)Xg z+=w.Vu[u]*d;Va k<m)Zf ll c=(Yl[j]Lr Kx*(Yp[i+m]Tk Kx-(Yp[j]Tk Kx*(Yl[i+m]Lr Kx;v[h*n+t]=f(V5(j-1),Vz])+f(Vz+m-1],V5(j+m))-Zz*c*Xl-Zr*z+1.35*Ll[Vf(65536)]/Uc;}}Z5 p=Ct(v,n,-1);Z5 o=Z0;Xe<n;j++)C1(Qh+a[p[j+1]-1],m,o.data()+a[j]H8 o==Z0)Yc Zp t;t.Wf o)Zq t.Y8>B)Kc z=0;Vd Ql=o[i]Yz y:Ur)if(t.Wj[y]<=i)Yc z+=w.Vu[u]*w.Y7(u,i)C8 t.F()-s.F()-(Zz-1)*(t.Y8-Hk)*Xl+(w.X4-z)*Zr+coins[Vf(4096)]/Uc<=0)Yc s=Jz(t);w.Wf s);w.X4=z;Vd)Tq[Tp]=Tq[i]+w.D[i]Zq!z)Yj Yo}Yd anneal(Zk,X8,Lq,Za heat=Un,Za mu0=T9 Y9 heat>.5&&N>=50)K3(Qr+s.G));Vj curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;Ug mode=1,Yy=4,Cx=6;Vj factor=2.09,initprice=0.71,pEnd=0.747;scan=2;term=.6;Za qq=1./L5;Jt=29000/(qq*100+.002);U4){xc[i]=0;Xe<N;++j)Lk[W6=Zc(Jt*(qq*sv(i,j)-Kw(i,j)));}Jt*=Xl;Vj live=0.874,kept=1.4,rho=.27,K1=.05;Za ema=-1;Zc hist Yk;Vd)hist[Vz]]=V5(Tp);Ug chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Za&d:Ll Wz u=(Zt(1048576)+.5)/1048576.;d=-log(-log(u));}weightR=.9;limitR=.5;pruneR=.7;Bl=Ut;layers=7;recovery=2.18;nextK=30;stepK=5;Tc=.34;Vj grantW=0.76,gateW=1,radiusW=1.5;Ug freq=8;caution=.6;Bm=17;Vj lose=2.52;invK=stepK;if(invK&&N>=50)Uv Vm Xr=0;Vj ramp=lose*1.875,pivot=.018;Ug liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Z8<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP=5;conf
=1.5;Q8=.06;rent=.05;Zh Yr adapt=N>=20,Xs=heat>0.5;if(Xs){Qq=Y5.slot=0;Wd(V2,N,1);Wd(Uo,N,1);}Za Vg=0.001+38.0*Y2 0.01,Yg)Vm T0=adapt?Vg*(Xs?0.38:0.135):heat*Cy(s,Vc,1)Vm Tend=adapt?Vg*0.055:T0*1e-4;Za Uc=Un/T0,adj=T9;long X0=Tm Xy=Zv,invDur=Un/Xk 1e-9,Z3-Xy);Yj long Ue=0,X9=0;Zn Qn;Zp peak;Za K9=-Z9;Zc arcs=0 Zi Zh Z5&Qt:Uz)arcs+=Zc(Qt Ym);Zh Zx Zs=N<50?0u:(4*arcs<N?6:13);Ug fq=15-mode;if(Zs)initQ(Zs);Yr H7=Hn&&Hk<=B;if(H7){Wd(Qn.Vu,N,4);Qn.Wf s);Qn.U8=Ky;Ye if(Ke||Qm!=H3)Qn.U8=Zo}Za control=Un;Zc Wo=0;Vj extra=(Hn)?initialExtraPrice(s):T9;Za Zr=T9,Zz=Un;Z5 Tg=[&](){H7=Zo if(!Ho)Zd;Z5 p=Q5(Z0)Zq X3(p)&&Uy<=B)s.Wf p);Y6 s=K4;Ho=0;Yj}Vm nextMerge=.625;Za reflect=.45;constexpr Za sens=.92,goalTune=1.1,startLag=.28;V3 tau=15;Ze Pivot dual;RNG pivotRng(Vc.s^0xabb195c18ULL)Zi;;X9++Y9(X9&255)Lo Wz t=Zv;tick=1+Bm+Zc(X9>>10)Lz*invDur;Xr=Ud;if(H7&&Ud>=reflect&&Ud<.956&&!(X9&16383)){reflect+=.25;mirror(s,Qn,Zs);K9=-1e20;Z5 invert=[](Z5 Qt Yb Jb Yk;Wd(Jb,N,-1);Vd)if(Qt[i]>=0)Jb[Qt[i]]=i;C1(Jb,N,Qt);};invert(hist);Yi<Y2 tau,drift.at);k++)invert(drift.lag[k])C8 H7&&Ud>.2&&!Ch))Ue+=fleet(Cj)Zq H7&&Ud>=archStart&&!(X9&(archEvery-1)))Xe<Xk 1,256/archEvery);j++)Ue+=arch(s,Qn,Vc,Uc,Hl)Zq H7&&dual.mode&&Ud>=dual.Xy&&Ud<.982&&!(X9&(dual.every-1))&&dual.drive(Cj))++Ue;if(Hn&&Ud>=.08+Wa.H6*.15)Wa.Ta(s)Zq Hn&&!(X9&16383))Kz.observe(s,Ud)Zq Hn Y9!Hm&&Ud>=net.Yu){K3(Yg);Jq;}net.save(s,Ud)C8 Hn&&Ud>=nextMerge&&Ud<.975&&!U3){nextMerge+=.085;Zp b=K4;Za f=U7;net.solve(b,Z3,C9,Hm-960)H8 U7>f+Wi&&U7-s.F()+Zr*Ho>(Zz-1)*(K4.Y8-Hk)*Xl){s=K4;if(H7){Ho=0;Qn.Wf s);}}Va N>=20&&(X9&16383)Lo Y9!X9||(X9&Ve==0)J2;Va Zs Y9 Ch)Lo)updateCoalitions(s,Vc)Zq Xs&&(X9&4095)Lo Wz f=s.F(H8 f>K9){peak=s;K9=f;Va(X9&Ve==0){Y5.save(peak);K9=-Z9;}Va(X9&511)Lo Ql=Ji X9>>8)%N);rerank(s,u);rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,Zs);fillQ((u+1)%N,Zs)C8 Xs)Zz=Un+initprice*extra*Xk T9,Un-Ud/pEnd);Vl mu0>T9)Zz=Un+mu0*Xk T9,Un-1.2*Ud)C8 H7 Wz u=Ud/stopsoft;if(u>=Un)Tg();Y6{if(X9&&!Ho)++Wo;if(X9&&Ch)Lo){control=Ul control*exp(.10*(CH*.18-Wo/32.0)),.04,4.0);Wo=0 Zq!Qn.U8&&(X9 Vk)Lo)Qn.adjust(s);}Zr=Vg*.075*.25*control*pow(2.0/.075,u*u);}Va adapt&&X9&&Ch)Lo Wz rate=(Ue-X0)/8192.0;Za decay=Zs&&Xs?fade:0.01;Za Tf=factor*(Zs?1.2:Un)*(Xs?0.019:0.003)*pow(decay,Ud*(1+curve*(1-Ud))*cooldown)Xb changes=0;Vd Yb&h=hist[Vz]],v=V5(Tp);changes+=h!=v;h=v;}Za goal=N*(1-exp(-kept*Tf*8192/N))Vm Bp=changes/(goal+.02)Zq Hn){Bp*=Kz.response;if(Ud>=startLag)Bp*=goalTune*drift.observe(s,tau,goal,changes,Tf,sens)C8 ema<0)ema=Bp;ema+=(Bp-ema)*rho;Za step=Ul-K1*log(.025+live*ema+(1-live)*rate/(Tf+1e-6)),-.06,.06);adj=Ul adj+step,-1.8,Un);X0=Ue;}Uc=Un/(T0*pow(Tend/T0,Ud)*exp(adj));}Lm=recovery/Uc;Ub m;Za Wm=-Pe(Zs&&X9%GRate==0 Y9!heatBath(J1,Uc,Zz,H7?Zr:0,Wm))Zf}Vl Zs&&(Vc.s>>60)<(Zx)mode Y9!((Vc.s&7)?braid(J1,Yy,Cx):four(J1,Yy,Cx)))Zf}Vl Zs&&Ji Vc.s>>60))<mode+fq Y9 Wq(Vc.s>>48&15)<chance Y9!fan(J1,Uc,Hl*Y2 10,Ho),Wm))Zf}Vl!quick(J1))Zf}Vl!propose(J1,Zs)U0 d=Uj,1,Zz)Zq H7 Yb L9=Qn.Vv(m)Vm Ju=H1;Z5 rescue=[&]Cd bump Y9 Xx||Xr<pivot)Zd;Za grant=Ju*(lose+Xr*Xr*ramp)Zq Xr>=Tc+.01&&d+grant<=bump&&Ji Vc.s>>34)&15)<freq Y9 d+grant+radiusW*Bl<=bump)Zd;Z5 Bf=[&]Y4{if(a<0||b>=N)Zd 0.;Zc V7[b]Le;Zd Ca[x]+L7[y]-B2+(e Jn*Kq;}Vm opt=Xk{Bf(V8-1,Jk),Bf(V4,V8),Bf(Jk-1,Tn)});grant=gateW*grant+grantW*opt;Va d+grant>bump&&Y3,m)){W9=Xr>=Tc?layers:Pc(Ln(s,Qn,m,d+Ju,Hl,W9)){++Ue Zq!Ho)Yj}}}Zq d+Ju+Zr*L9<=0){rescue(0);Zf}Z5 U9=Xh x)
{Zd d+Ju<=Zr*x;}Xb Xq=Qn.Vn(s,m,L9,U9)Zq Xq==Zn::X7||U9(Xq)Y9!Xx&&Xr>=pivot Yb z0=Z0[V8],z1=Z0[Jk]Xb pay=Qn.U8?0:Qn.Xd[V8]*Qn.Y7(z0,V8+Tn-Jk)+Qn.Xd[Jk]*Qn.Y7(z1,V8);rescue(Zr*(pay-L9));}Zf Va!(Xx==2?fourPrec(W4:Xx?K2(W4:Y3,m))Y9!Xx&&Zc(Vc.s>>50&15)<liftR&&lift(s,m,Qn,Ju,Hl,Vc)){Ue++Zq!Ho)Yj}Zf Va!Xx)turn(s,Qn,m,Xq);Y6{Vp;Qn.Ta(s,m,Xq);}}Y6{if(d<0&&d+(H1)<=0 Ts!Q9(W4)Zf Vp;}Ue++Zq!Ho&&(d>0||H7||Zz!=Un)&&Hk<=B)Yj}Tg();Yj U6=0;}Ze uint16_t J8 Bv;Vi Vo=0;Yd buildNetEdges(Y9!Hm){Vo=0;Zd;}U4)memset(J8[i],0,sizeof(uint16_t)*N)Yz r=0;r<Hm;++r){Zh X5*Qt=net.p[r];Yi+1<Hq)J8[Qt[k]][Qt[W3]++;}Vo=Hm;}Lp J9 Y4{if(a<0||b<0||a>=N||b>=N||!Vo)Zd T9;Zd Y2 Un,Za(J8[a][b])/Vo);}Yt Band{using U64=Zu;Yt Km{U64 a,b;Km operator&(Km x)Kd{a&x.a,b&x.b};}Km operator|(Km x)Kd{a|x.a,b|x.b};}Yv mark(C7){Po|=Qd(k&63);}Yv del(C7){Po&=~(Qd(k&63))Ws Wx()Kd a?Xo(a):64+Xo(b)Ws pop(Y9 a Yb i=Xo(a);a&=a-1;Zd i Ws i=Xo(b)+64;b&=b-1;Zd i;}Yr has(C7)Kd(Po>>(k&63))&1 Ws Yw()Kd Bq(a)+Bq(b);}operator Yr()Kd a||b;}};Ze Km Y0(Zc i){Zd{i<64?(Qd i)-1:Hh,i<=64?0ULL:(Qd(i-64))-1};}Ze V3 M=128,H=1<<16,W=1024,K=24;Yt Job{Zc at,to,early,late,Ja,X0,Wu,Z3;ll o,p;Km V1,pref;Pd Line{Km rem,due;Zc tm,X0;Zx hash;Za Xp;Pd Ed{Za raw,f;Zx code;Zc src;J7 Ka;Pd Back{J7 father,Ka;}Xb Yy=244,degree=15,Jv=112,cap=6;Za Qa=1.;Za fee=0.188,noise=.044,alpha0=.24,disp=.12;Zc cutbin[W*(K+8)]Vm margin=.11,bins=126;Za noise0[4096]Vm wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Yk={}Xb tries=5,land=2;Za breadth=1.04,capRange=.6,wide=1.4;Ht>select(By Yb n=Y2{N,126,Jv/2+Zt(Jv)}H8 Qg>=chance Yb Xy=Zt(N-n+1)Zq Zt(5)Lo)Xy=Zt(2)?0:N-n;Wd(brk,N,1);Zd{Xy,Xy+n}Ws Yw=Y2 land,(n+10)/11)Vm Ha=Ut,cash Yk,Kl Yk;Zc Kr Yk,C2[2]Xb X1=N,Xf Q1 i=1;i<N;i Qx a=Pl,b=Vz]Vm ev=sv(Qf*Yg-Kw(Qf;cash[i]=(ev-grip*(Ca[a]+L7[b]))/Ha+mix*(Vo?J9(Qf:Wa.strength(Qf);Kr[i-1]=i;}cash[0]=.5;Za g=1.e6;Zc Wx=Zt(N),Xw=Zt(N)Yz r=0;r<tries;r Qx i=1+Zt(H3),a=Pl Xb num=Y2 J5[a],14)Zq!num Xj u=X6[a][Zt(num)]Xb j=Jo Zq!j||abs(j-i)<n/6||abs(j-i)>capRange*N U0 b=cash[i]+cash[j]+(Ca[a]+L7[u]-sv(a,u)*Yg+Kw(a,u))/Ha;if(b<g)Wx=i,Xw=j,g=b;}C2[0]=Wx;C2[1]=Xw;Za fuzz=wobble*(.5+Qg)Vm w=wide*Y2 N,Xk n,Zc(n*(1+Qg))))Yz i=1;i<N;++i Yb d=N;Xe<Yw;j++)d=Y2 d,abs(i-C2[j]))Vm z=(d*Yw-.42*n)/w;Za near=z;Kl[i]=near+breadth*cash[i]-fuzz*Ll[Vb Vk];brk[i-1]=0;}J6(Kr,Kr+n-1,Kr+H3,[&]Y4{Zd Kl[a]<Kl[b];});Yi<n-1;k Qx i=Kr[k];X1=Y2 i,X1);Xf=Xk i,Xf);brk[i-1]=1;}X1=C9,X1-1);Xf=Y2 N,Xf+1)Zq X1<n/6)X1=Pc(N-Xf<n/6)Xf=N;Zd{X1,Xf}Ws Hb=0,tab[H]={},loc[H],own Yk,Jd[M],Up;Zx Wl[M]Vm Xp[M][M],share[M],Q8[M],Wn,Ha;ll po[M],pp[M]Xb pi[M];Job Ka[M];Ed Cv[W*(K+8)];Line Xz[W],after[W];Back route[M][W];Band(){RNG gen(212733)Zi Z5&x:Wl)x=gen.Yu();}Za w Y4 Zh{Zj e=Zl[a][b];Zd(e&Xn*Wn-(e Jn*Kq;}Yv prepare(By,Zc l,Zc r,Yr T2){Ha=Ut;Wn=Yg*Kk;Zc m=0;Wd(own,N,-1)Yz i=l;i<r;Yb j=Tp;Y1 j<r&&!brk[j-1])++j;Job&z=Ka[m++];z.at=i;z.to=j;i=j;}Up=m;if(T2)Tb(Ka,Ka+m);po[0]=pp[0]=pi[0]=0;Z8<m;i++La&z=Ka[i]Xb a=z.at,b=z.to;Zc Cz=0,K9=N;Wr Ql=Xv;own[u]=i;Cz=Xk Cz,Ke-k+a);K9=Y2 K9,Qm-k+a);}z.Wu=b-a;z.early=T2?r-K9-z.Wu:Cz-l;z.late=T2?r-Cz-z.Wu:K9-l;z.o=Us;z.p=Ux Zq T2)Qk(z.o,z.p);z.Ja=Z0[T2?b-1:a];z.X0=Z0[T2?a:b-1];po[Tp]=po[i]+z.o;pp[Tp]=pp[i]+z.p;pi[Tp]=pi[i]+z.Wu;Jd[i]=i;}sort(Jd,Jd+m,Lx){Zd Ka[i].late<Ka[j].late;});Z8<m;i++)Ka[Jd[i]].Z3=i;Zc Vv=l?Z0[l-1]:N,Yu=r<N?Z0[r]:N;Ka[m].X0=T2?Yu:Vv;Ka[m].Ja=T2?Vv:Yu;Z5 arc=[&]Y4{Zd T2?w(b,a):w(Qf;}Yz Ui<=m;a++Ql=Ka[a].X0,b=a==m?0:a+1,v=Ka[b].Ja;Za z=arc(Kf;Q8[b]=z;share[a]=(u==N
||v==N)?z*.5:((1-alpha0)*.5*(z+(T2?L7[u]-Ca[v]:Ca[u]-L7[v]))+alpha0*(T2?L7[u]:Ca[u]));}Z8<=m;i++){Job&d=Ka[i];d.pref={};d.V1={}Zq i<m)Uf=d.at;k<d.to;k Qx v=Xv Yz a:(T2?Uz[v]:Cf)H9 own[a]>=0&&own[a]!=i)d.V1.mark(own[a]);}Za Qj[K]Xb nn=0,ind[K]Xb k=i==m?0:Tp;Xe<=m;j++Wz Vn=arc(d.X0,Ka[j].Ja)-Q8[j]+share[j?j-1:m]-share[i];Xp[W6=Vn/Ha;if(Vo&&j!=m&&j!=i&&j!=k Wz ns=T2?J9(Ka[j].Ja,d.X0):J9(d.X0,Ka[j].Ja)Zq ns>0.01)Vn+=0.12*Ha*ns;Va j==m||j==i||j==k U0 z=Vn-disp*Ha*(.014*abs(pi[k]-pi[j])+.2*Y2 4,Xk{0,Ka[j].early-pi[k],pi[k]-Ka[j].late}))H8 nn==degree&&Qj[nn-1]>=z Xj t=Y2 nn,degree-1);Y1 t&&Qj[Pk<z)Qj[t]=Qj[Pk,ind[t]=ind[Pk,--t;Qj[t]=z;ind[t]=j;nn=Y2 nn+1,degree);}Xe<nn;j++)d.pref.mark(ind[j]);}}Yv scan(Zk,X8,Zc l,Zc r,Yr T2,Za Te){prepare(s,Vc,l,r,T2)Xb m=Up;Line*x=Xz,*y=after;x[0]={Y0(m),Y0(m),0,m,0,0}Xb n=1,Z2=-1,ix=Tm K9=1.e-12,Cz=-1.;Zc owner=0,id0=-1;Za ev=fee*Ha*(.4+1.2*Qg),eta=noise*Ha*1.7*Qg Vm inv=Qa*Xl/Ha;ev/=Ha;eta/=Ha;Z8<4096;i++)noise0[i]=eta*Ll[Vb Vk];Yi<m&&n;k++Ps Zc num=0;Hb++Xb C3[256]={}Vm floor=Cz-margin;Km suffix={~Y0(k+1).a&Y0(m).a,~Y0(k+1).b&Y0(m).b}Yz j=0;j<n;j++La&t=x[j];Km a=t.rem;Zc w=Jd[t.due.Wx()],expires=Ka[w].late,at=t.tm;if(expires<at Xj v=t.X0;Km heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Xb gaps=heads.Yw();Km Ks=(heads|Ka[v].pref)&a;Zc Bh=heads.Wx(H8 Bh+1<m&&a.has(Bh+1))Ks.mark(Bh+1)Zq expires==at)Ks={},Ks.mark(w);Y1 Ks Yb i=Ks.pop();Z5&z=Ka[i]Zq z.early>at||z.late<at||(i!=w&&expires<at+z.Wu)||(z.V1&a)Xj g=gaps+Zc(i&&a.has(i-1))+Zc(a.has(Tp))-Pe(g>cap)Zf ll C=Pc(i!=Bh){Km b=a&Y0(i);Y1 b Ql=b.Wx()Xb e;if(u<64){U64 Q4=(~b.a)&(Hh<<u)Zq Q4){e=Xo(Q4);b.a&=(Hh<<e)Lu{e=64;b.a=0;}}Y6{U64 Q4=(~b.b)&(Hh<<(u-64));e=64+Xo(Q4);b.b&=(Hh<<(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Za d=t.Xp+Xp[v][i]-C*inv;Km tail=a;tail.del(i)Zq tail.a==suffix.a&&tail.b==suffix.b Wz Y8=d+Xp[i][W3 Zq Y8>K9)K9=Y8,Z2=k,owner=j,id0=i;}Zx h=t.hash^Wl[i]Xb b=(h+Wl[i]*13585u)H2;Za fit=d-ev*g+noise0[Vb&4095]Zq fit<floor&&n>Yy/2&&h!=0 Xj e;if(tab[b]==Hb&&Cv[loc[b]].code==h&&Cv[loc[b]].Ka==i){e=loc[b]Zq d<=Cv[e].raw)Zf C3[cutbin[e]]--Lu tab[b]=Hb,loc[b]=e=num++Xb bin=84+Zc(Ul(fit-Cz)*bins,-84.,171.));C3[bin]++;cutbin[e]=bin;Cv[e]={d,fit,h,j,(J7)i};}}Zc cap=Yy,Hc=255;Y1 Hc>0&&cap>C3[Hc])cap-=C3[Hc--]Zq num>=Yy)Cz+=(Hc-84)/bins;Y6 Cz=Xk-2.5,Cz-.2);n Q1 Ui<num&&n<Yy;a Qx b=cutbin[a]Zq b<Hc||(b==Hc&&--cap<0)Xj j=n++;Z5&c=Cv[a]Xb i=c.Ka;Z5&z=Ka[i];Z5&t=y[j];t=x[c.src];route[k][j]={(J7)c.src,(J7)i};t.Xp=c.raw;t.rem.del(i);t.due.del(z.Z3);t.tm+=z.Wu;t.X0=i;t.hash=c.code;}Qk(x,y)C8 Z2>=0 Yb ids[M];ids[Z2]=id0;ix=owner;Uf=Z2-1;k>=0;k--La z=route[k][ix];ids[k]=z.Ka;ix=z.father;}Z5 p=Z0;Zc a=T2?r-pi[Z2+1]:l;Yi<=Z2;k++La&z=Ka[ids[T2?Z2-k:k]]Yz j=z.at;j<z.to;j++)p[a++]=Z0[j]C8!X3(p))Zd;if(Uy>B)Qa=Y2 32.,Qa*1.35);Y6{Qa=Xk 1.,Qa*.91)Zq scoreF(p)>s.F()+1.e-12)s.Wf p),Yj}}}Yv apply(Zk,X8,Za Te){Y1 Zv<Te La[l,r]=select(s,Vc)Xb a=r-l;scan(s,Vc,l,l+a,Zt(2),Te);}}};Yd polish(Zk,Lq){Z7>firstSucc(N),lastPred(N);Yr Hd=Ky;Y1 Hd&&Zv<Z3){Hd=Zo Zb Ui<N&&Zv<Z3;a++)Zb Wu=1;Wu<=4;Wu++)Zb dir=0;dir<2;dir++)Zb d=1;d<N;d++){Ub m;Xx=Pc(dir==0){Tu=a+Wu;V4=Jk+d-1 Lu{Jk=a;V4=a+Wu-1;V8=a-d;Va V8<0||V4>=N||Jk>V4)Xg Wt Zq Uj,1)>Wi&&Q9(W4){Vp;Hd=Ky;}Va Pf)Xg U4 Yb fs=N,lp=-1;Hg:Uz[Vz]])fs=Y2 fs,Vx)Yz u:V1[Vz]])lp=Xk lp,Jo);firstSucc[i]=fs;lastPred[i]=lp;}Zb Ui+2<N&&Zv<Z3;++a Yb x=Z0[a],cMax=Y2{H3,hi[x],firstSucc[a]-1})Yz c=a+2;c<=cMax;++c Yb y=Z0[c]Zq lo[y]>a||lastPred[c]>=a)Zf Ub m{};
Xx=1;Tu=-1;V4=c;deltaSwap(W4 Zq Uj,1)>Wi&&L6(W4){Vp;Hd=Ky;Xg}}}}Yj}Yd Qo(Zp&Qb,Qy&Wk){Zp Qc;Qc.Wf Wk);Yr improves=Qb.Y8>B?Qc.Y8<Qb.Y8:Qc.Y8<=B&&Qc.F()>Qb.F()+Wi;if(improves&&X3(Wk)){Qb=Jz(Qc);Ys(Qb);}Cc mergeChains(Zk,X8,Zc X1,Zc Xf,Za He){Yt Chain{Z7>jobs,required;Zg<ll>Wb{0};}Uq[2];Z7>color(N,-1),Qj(N,0)Xb X2=0;Ug run=1+Zt(6)Yz k=X1;k<Xf;Yb Te=Y2 Xf,k+1+Zt(run))Zi;k<Te;++k C6=Xv;Chain&c=Uq[X2];color[v]=X2;c Qe.Kv;Qj[v]=Zc(c Qe Ym);c.Wb.Zm c.Wb.Hi+Jl);}X2^=1;Va Tv.Xt)Zd;Zb d=0;d<2;++d)Hg:Uq[d]Qe Yb Br Q1 u:Cf H9 color[u]==1-d)Br=Xk Br,Qj[u]);Uq[d].required.Zm Br);}Ug n0=Uq[0]Qe Ym,n1=Tv Ym,Th=2*(n1+1);Vj Xm=-1e100;Lt>dp((n0+1)*Th,Xm);Zg<Zx char>Qw(dp Ym,0);Ug Vv=V5(X1-1),after=V5(Xf);Vj gainWeight=Qr+s.G);Z5 arc=Xh u,W5 gainWeight*sv(Kf Uw(Kf;};dp[0]=dp[1]=0;Z8<=n0;++i)Xe<=n1;++j Yb Wc=i*Th+2*j,k=X1+i+j;if(dp[Wc]==Xm&&dp[Wc+1]==Xm Xj prev0=i?Uq[0]Qe[i-1]:Vv,prev1=j?Tv[j-1]:Vv;ll B8=L0+Yl[X1]+Uq[0].Wb[i]+Uq[1].Wb[j]Yz d=0;d<2;++d Yb h=d?j:i,other=d?i:j;Zh Chain&c=Uq[d]Zq h==Zc(c Qe Ym)||c.required[h]>other Xj v=c Qe[h]Zq k<V6||k>Vs U0 f0=dp[Wc]+arc(prev0,v),f1=dp[Wc+1]+arc(prev1,v)Xb dest=d?Wc+3:Wc+Th;dp[Ls=Xk f0,f1)-He*Za(B8*Uh)/B;Qw[Ls=f1>f0;}}Zc i=n0,j=n1,off=i*Th+2*j;Zc d=dp[off+1]+arc(Tv.Hi,after)>dp[off]+arc(Uq[0]Qe.Hi,after);Z7>p=Z0;Uf=Xf-1;k>=X1;--k Yb Jb=Qw[i*Th+2*j+d];Hp=d?Tv[--j]:Uq[0]Qe[--i];d=Jb;}Qo(s,p);Cc Hf(Zk,X8,Zc Yy,Zc maxRun,Za He,Lq){Yt Unit{Zc Bs,end,Bt,latest;ll Wb,Zz;};Zg<Unit>Up;Z7>owner(N)Ua Yb b=Y2 N,a+1+Zt(maxRun));Unit u{a,b,0,N,Us,Ux}Yz h=a;h<b;++h C6=Z0[h];owner[v]=Up Ym;u.Bt=Xk u.Bt,V6-(h-a));u.latest=Y2 u.latest,Vs-(h-a));}Up.Zm u);a=b;}Ug n=Up Ym;Yy=Y2 Yy,n);Ug masks=1<<(Yy-1),Jv=2*Yy,Ww=masks*Jv;Vj Xm=-1e100;Z7>needed(n*Yy,0)Yz Xz=0;Xz<n;++Xz)B1<Yy&&Xz+t<n;++t){Zh Unit&u=Up[Xz+t]Yz h=u.Bs;h<u.end;++h)Zb p:V1[Z0[h]]Yb idx=owner[p]Zq idx>=Xz&&idx!=Xz+t)needed[Xz*Yy+t]|=1<<(idx-Xz);}}Vj Wn=Qr+s.G);Lt>link(n*(4*Yy+1))Yz Ui<n;++a)Zb b=C9,a-2*Yy);b<Y2 n,a+2*Yy+1);++b Yb x=Z0[Up[a].end-1],y=Z0[Up[b].Bs];link[a*(4*Yy+1)+2*Yy+b-a]=Wn*sv(x,y)Uw(x,y);}Lt>dp(Ww,Xm),Yu(Ww);Zg<Zx J7>back((n+1)*Ww);Z7>Yw(masks),advance(1<<Yy)Yz m=1;m<masks;++m)Yw[m]=Yw[m>>1]+(m&1)Yz m=1;m<(1<<Yy);++m)advance[m]=(m&1)?1+advance[m>>1]:0;dp[Yy-1]Q1 Je=0;Je<n;++Je Y9(Je&7)Lo&&Pf)Zd;Cs(Yu.Yn,Yu.Qp,Xm)Yz m=0;m<masks;++m Yb Xz=Je-Yw[m]Zq Xz<0||Xz>=n Xj Jf=m<<Pe(n-Xz<Yy&&(Jf>>(n-Xz))Xj Wj=Up[Xz].Bs;ll B8=L0+Yl[Wj]Yz Q4=Jf;Q4;Q4&=Q4-1){Zh Z5&u=Up[Xz+Uu(Q4)];Wj+=u.end-u.Bs;B8+=u.Wb Ws Jw=((1<<Y2 Yy,n-Xz))-1)&~Jf Zi;Jw;Jw&=Jw-1 Yb t=Uu(Jw),b=Xz+t Zq(needed[Xz*Yy+t]&~Jf)||Wj<Up[b].Bt||Wj>Up[b].latest Xj combined=Jf|(1<<t),Jc=advance[combined],dest=(combined>>(Jc+1))*Jv+Yy+t-Jc;Za Z2=Xm;Zc Q8 Q1 z=0;z<Jv;++z Wz Kl=dp[m*Jv+z]Zq Kl==Xm Xj a=Xz+z-Yy;if(a>=0)Kl+=link[a*(4*Yy+1)+2*Yy+b-a]Zq Kl>Z2){Z2=Kl;Q8=m*Jv+z;}Va Z2==Xm)Zf Z2-=He*Za(B8*Up[b].Zz)/B;if(Z2>Yu[Ls){Yu[Ls=Z2;back[(Je+1)*Ww+Ls=Q8;}}}dp.Qk(Yu)Ws z=max_element(dp.Yn,dp.Yn+Jv)-dp.Yn Zq dp[z]==Xm)Zd;Z7>p(N)Xb end=N;Zb Je=n;Je>0;--Je Yb Xz=Je-Yw[z/Jv],idx=Xz+z%Jv-Yy;Zh Z5&u=Up[idx];end-=u.end-u.Bs;Bi(Lw+u.Bs,Lw+u.end,p.Yn+end);z=back[Je*Ww+z];}Qo(s,p);Cc exactBudget(Zk Y9 N>18||Hk<=B)Zd;Ug Bo=1<<N;Zg<ll>B8(Bo,L0),Z2(Bo,B+1);Zg<Zx char>Qw(Bo);Z7>Br(N,0);W0)Zb p:Cf)Br[v]|=1<<p;Z2[0]Q1 Vq=0;Vq<Bo;++Vq Y9 Vq)B8[Vq]=B8[Vq&(Vq-1)]+O[Uu(Vq)]Zq Z2[Vq]>B Xj Wj=C4(Vq)Yz X1=(Bo-1)^Vq;X1;X1&=X1-1 C6=Uu(X1)Zq(Br[v]&~Vq)||Wj<V6||Wj>Vs)Zf ll Y8=Z2[Vq]+B8[Vq]*Uh+Jl*POUT[v]Xb dest=Vq|(1<<v)Zq Y8<Z2[Ls){Z2[Ls=Y8;
Qw[Ls=v;}}Va Z2.Hi<=B){Z7>p(N)Xb Vq=Bo-1;Uf=H3;k>=0;--k){Hp=Qw[Vq];Vq^=1<<Hp;}s.Wf p);Yj}}Jg smallSearch(Zk,Lq){Z7>Wk(N),Br(N);W0)Q2)Br[v]|=1<<u;Zx visits=0;Yr stopped=Zo Z5 dfs=[&](Z5&&self,C7,Zc Vq,ll B8,ll Y8,Za g,Za e)->Yv{if((++visits&4095)Lo&&Pf)stopped=Ky;if(stopped||Y8>B)Zd;if(k==N Wz f=logq(g)-Za(Y8)/B-0.002*e;if(f>U7){s.Wf Wk);Yj}Zd;}W0 H9!(Vq&(1<<v))&&Vs<k)Zd;W0 Y9(Vq&(1<<v))||(Br[v]&~Vq)||V6>k Xj X0=k?Wk[Pj:-1;Wk[k]=v;self(self,k+1,Vq|(1<<v),B8+Jl,Y8+Uh*B8+POUT[v]*Jl,g+sv(Ph,e+rv(Ph);}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;Cc exactWindowDP(Zk,Lq Y9 Pf)Zd;Zg<Z7>>C(N+1);Zg<ll>forcedO(N+1,L0)Xb maxC=0;Yi<=Hq){W0 Y9 Vs<k)forcedO[k]+=Jl;Vl V6<k&&Vs>=k)C[k].Kv;}maxC=Xk maxC,Wq C[k]Ym)Zq maxC>20)Zd;}Zg<Z7>>bitOf(N+1,Z7>(N,-1));Yi<=Hq)Zb Hu<Wq C[k]Ym;++b)Hs[C[k][b]]=b;Z5 solveLinear=[&]Cd Wn,Za Zz)->Z7>{Yt St{Zj Vq;X5 X0;Za Kl;Zc Qw;};Zg<Zg<pair<X5,X5>>>K8(N+1);Zg<Zg<St>>lay(2);lay[0].Zm{0u,-1,T9,-1});V3 HSIZE=1<<20,MAX_ST=24000;Zg<Zu>hkey(HSIZE,Hh);Z7>hval(HSIZE,-1),Ti;Ti.reserve(16384);Yi<Hq Y9(k&7)Lo&&Pf)Zd{}Xb Bu=0,Jx=-1;Z7>elig;W0)if(V6<=k&&Vs>=k){elig.Kv Zq Vs==k Y9 Hs[v]>=0)Bu|=1<<Hs[v];Y6 Jx=v;}}Zc szK=Wq C[k]Ym,nextBit[22]Yz Hu<szK;++b)nextBit[b]=bitOf[W3[C[k][b]];Yt EI{Zc v,ob,nb;Zj preq;};Zg<EI>einf;Hg:elig){Yr blk=Zo Zj preq Q1 u:Cf Y9 Qm<k Xj bu=Hs[u]Zq bu>=0)preq|=1u<<bu;Y6{blk=Ky;Xg}Va!blk)einf.Zm{v,Hs[v],bitOf[W3[v],preq});}Z5&curL=lay[k&1];Z5&Jy=lay[!(k&1)];Jy.clear()Yz Wj:Ti){hkey[Wj]=Hh;hval[Wj]=-1;}Ti.clear()Yz si=0;si<Wq curL Ym;++si){Zh St&st=curL[si];Zj missM=Ku Bu&~st.Vq;Zc nMiss=C4(missM)+(Jx>=0?1:0)Zq nMiss>1)Zf ll B8=forcedO[k];Zj mm=st.Vq,proj=0;Y1 mm Yb b=Uu(mm);mm&=mm-1;B8+=O[C[k][b]]Xb nb=nextBit[b]Zq nb>=0)proj|=1u<<nb;}for(Zh Z5&ei:einf C6=ei.v;if(ei.ob>=0&&((st.Vq>>ei.ob)&1u)Ts nMiss==1 Y9 Jx>=0 Y9 v!=Jx)Zf}Vl ei.ob<0||!((missM>>ei.ob)&1u))Zf Va(ei.preq&~st.Vq)!=0)Zf Zj nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Vm lk=st.X0>=0?(Wn*sv(st.Ph Uw(st.Ph):T9;Za nv=st.Kl+lk-Zz*Za(B8*Uh+Jl*POUT[v])*Xl;Zu Wl=((Zu)nm<<10)|(Zu)(v+1)Xb h=Ji Wl*0x9e3779b97f4a7c15ULL)>>(64-20));Y1 hkey[h]!=Hh&&hkey[h]!=Wl)h=(h+1)&(HSIZE-1)Zq hkey[h]==Hh){hkey[h]=Wl;hval[h]=Wq Jy Ym;Ti.Zm h);Jy.Zm{nm,(X5)v,nv,si})Lu{Zc ix=hval[h]Zq nv>Jy[ix].Kl){Jy[ix].Kl=nv;Jy[ix].Qw=si;}}}Va Jy.Xt)Zd{}Zq Jy Ym>MAX_ST){J6(Jy.Yn,Jy.Yn+MAX_ST,Jy.Qp,[](Zh St&a,Zh St&b){Zd a.Kl>b.Kl;});Jy.U5(MAX_ST);}K8[W3.reserve(Jy Ym)Zi Z5&v:Jy)K8[W3.emplace_back(v.X0,v.Qw);}Z5&fin=lay[N&1]Zq fin.Xt)Zd{}Xb bi Q1 i=1;i<Wq fin Ym;++i)if(fin[i].Kl>fin[bi].Kl)bi=i;Z7>ord(N)Xb ci=bi;Uf=N;k>=1;--k){ord[Pj=K8[k][ci].Wx;ci=K8[k][ci].Xw;}Zd ord;}Vm Zz=Un;Zb it=0;it<5&&Zv<Z3;++it Wz Wn=Qr+(U3?s.G:K4.G));Z5 p=solveLinear(Wn,Zz)Zq p.Xt)Xg ll c=Uy Vm prevBest=U7;Qo(s,p)Zq c>B)Zz=Y2 1e6,Zz*2.5+0.5);Vl Zz>Un)Zz=Xk Un,0.5*(Un+Zz));Vl it>=1&&fabs(U7-prevBest)<Wi)Xg}}Zc main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Vj TL=atof(envs("ROUTE_TL","4.75"));RNG Vc(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);readAll();N Pg;L0=Xu;B=Xu;Qv.U5(N);O.U5(N);T7.U5(N);POUT.U5(N);T8=0;Vd){Qv[i]=readReal();O[i]=Xu;T7[i]=Xu;POUT[i]=Xu;T8+=Qv[i];Cr+=T7[i]*L0+O[i]*POUT[i];}SR.assign(Zy)N*N,0)Px]=Y2 Bw,100000u)Px]|=Y2 Bw,1000u)<<17;Zc M Pg;Uz.W1,{});V1.W1,{})Yz e=0;e<M;e++Ql Pg-1,v Pg-1;Ur.Kv;Cf.Zm u);}lo.U5(N);hi.U5(N);Vd){lo[i]Pg-1;hi[i]Pg-1;}U=T8+100.0*(H3);Xl=Un/Cd)B;Pa;Vd)B4}Vm maxRowS Q1 Ui<N;a++Wz m Q1 Hu<N;b++)m=Xk m,sv(Qf);maxRowS+=m;}L5=Xk
Un,T8+0.7*maxRowS);toll=.15;slotPrices();K3(Un/L5);U1;Ci>Q6;Z7>edf=Kt[](Zc,W5 Vt(v);}H8 edf.Xt||!X3(edf)){V0 none(N,0);edf.clear();edfFrom(none,0,&edf);}Pi"edf",edf}H8 N>1)Pi"sidney",Q5(sidneyOrder(Y2 TL*0.14,Zv+0.55)))}H8 N>1)Pi"nn",Kt[](Zc X0,W5 X0<0?1e-9*Vt(v):wEdge(Ph;})})Vm Qu=Pc(N>1&&N<=600)Pi"cc",Q5(cycleCoverPath(Qu))}H8 N>10)jointSeeds(Q6,Vc,TL*0.13);Zp Jm;Yr have=Zo Za bestSeedF=-Z9;ll We=numeric_limits<ll>::Xk)Zi Z5&[name,p]:Q6 Y9!X3(p))Zf ll c=Uy Vm f=scoreF(p);Yr better=!have||(c<=B&&(We>B||f>bestSeedF))||(c>B&&We>B&&c<We)Zq better){Jm.Wf p);have=Ky;bestSeedF=f;We=c;}Va!have Y9!X3(edf))Zd 1;Jm.Wf edf);}Ys(Jm);Yr exact=N<=10&&smallSearch(Jm,TL*0.8)Zq N>=2&&!exact){exactBudget(Jm);exactWindowDP(Jm,Y2 TL*0.25,Zv+0.45)H8 Jm.Y8>B){Hf(Jm,Vc,7,1,1e10,TL*0.2)Yz Jr=0;Jr<8&&Jm.Y8>B&&Zv<TL*0.18;++Jr)mergeChains(Jm,Vc,0,N,1e6)Yz restart=0;Jm.Y8>B&&Zv<TL*0.96;++restart){Zp Tj=Jm;if(restart%3==1){Zh Z5&p=Q6[Zt(Q6 Ym)].Xw;if(X3(p))Tj.Wf p);}budgetPhase(Tj,Vc,Y2 TL*0.96,Zv+TL*0.065)H8 Tj.Y8<Jm.Y8)Jm=Jz(Tj)Zq Jm.Y8>B)Hf(Jm,Vc,7,1+Zt(5),1e10,TL*0.96);}}Ys(Jm);{Zc mobility=0;U4)mobility+=hi[i]-lo[i]Vm cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;anneal(Jm,Vc,TL*(N<50?.962:cutoff),.7);Jm=U3?Jm:K4;if(N>=50&&!U3 Wz tm=Zv Zq Hm)Ck.945,tm+TL*0.05));buildNetEdges()Vm preBF=U7;Ze Band w;w.apply(Jm,Vc,TL*.98)Zq Hm&&U7>preBF+Wi&&Zv<TL*.990){Jm=K4;Ck.992,Zv+TL*0.015),C9,Hm-960));}}}Zp s=U3?Jm:K4;polish(s,TL*0.994)Zq!U3&&Zv<TL){s=K4;polish(s,TL);}}Qy&out=U3?Jm.p:K4.p;string buf Qi){buf+=to_string(out[Ba?H3-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;}
