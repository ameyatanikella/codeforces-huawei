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
#ifdef _WIN32
extern "C" __declspec(dllimport)int __stdcall GetProcessTimes(void*,void*,void*,void*,void*);static double processCPU(){uint64_t c=0,e=0,k=0,u=0;if(!GetProcessTimes((void*)(intptr_t)-1,&c,&e,&k,&u))return-1.0;return(double)(k+u)*1e-7;}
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
#define Zp ;if(
#define Zq false;
#define Zr unsigned
#define Zs shortlist
#define Zt rng.range
#define Zu uint64_t
#define Zv pressure
#define Zw elapsed()
#define Zx (size_t
#define Zy size_t
#define Zz best
#define Z0 deadline
#define Z1 price
#define Z2 s.p
#define Z3 [505]
#define Z4 auto
#define Z5 s.invQG
#define Z6 Ze inline
#define Z7 Za i=0;i
#define Z8 Zg<Zc
#define Z9 numeric_limits<Zb>::infinity()
#define Ya Za v=0;v<N;
#define Yb ){Zc
#define Yc Zd Zq
#define Yd Ze void
#define Ye Za u=0;u<N;u++)
#define Yf Za u=0;u<N;u++
#define Yg s.pos
#define Yh Zk,Zh Move&m
#define Yi offerBest(s);
#define Yj Za k=0;k
#define Yk .size()
#define Yl begin()
#define Ym Za u=0;u<N;
#define Yn struct
#define Yo offerBest
#define Yp next
#define Yq bool
#define Yr Zd true;
#define Ys void
#define Yt count
#define Yu Zh Zk
#define Yv (Zc a,Zc b)
#define Yw prefix
#define Yx width
#define Yy ;Za
#define Yz s.PO
#define Y0 ){if(
#define Y1 else
#define Y2 recent
#define Y3 while(
#define Y4 distance
#define Y5 min(
#define Y6 cost
#define Y7 s.PP
#define Y8 sizeof(Zc)
#define Y9 weight
#define Xa ;Zc
#define Xb )Zf Zc
#define Xc IN[IP]>='0'&&IN[IP]<='9')
#define Xd last
#define Xe Yb a=m.a,b=m.b,c
#define Xf max(
#define Xg break;
#define Xh side
#define Xi impossible
#define Xj INV_B
#define Xk __builtin_ctzll
#define Xl value
#define Xm precedenceBlock
#define Xn fraction
#define Xo mainPass
#define Xp empty()
#define Xq Za j=0;j
#define Xr readInt()
#define Xs second
#define Xt m.type
#define Xu Z2[k]
#define Xv start
#define Xw front
#define Xx right
#define Xy 524287)
#define Xz diff
#define X0 validOrder
#define X1 total
#define X2 int16_t
#define X3 preferred
#define X4 }if(
#define X5 RNG&rng
#define X6 r.range
#define X7 rng.Yp()
#define X8 rng
#define X9 left
#define Va frac
#define Vb iters
#define Vc Ze Zb
#define Vd 131071)
#define Ve [&](Zc
#define Vf scale
#define Vg ;Zb
#define Vh Ze Zc
#define Vi Zh Zb
#define Vj Y1 if(
#define Vk Z7<N;i++
#define Vl netEdgeTotal
#define Vm &65535
#define Vn applyMove(s,m)
#define Vo mask
#define Vp s.at
#define Vq >>17)
#define Vr smithRatio
#define Vs forbidden
#define Vt multiplier
#define Vu __builtin_ctz
#define Vv delta
#define Vw accepted
#define Vx hi[v]
#define Vy pred[v]
#define Vz m.c
#define V0 PIN[v]
#define V1 Yg[v]
#define V2 m.a
#define V3 Zg<char>
#define V4 pred
#define V5 constexpr Zc
#define V6 clamp(
#define V7 Ya v++)if
#define V8 Yy a=0;a<N;
#define V9 Za k
#define Ua Zh Zc
#define Ub Z2[i
#define Uc a=0;a
#define Ud key
#define Ue )Zf Zb
#define Uf lo[v]
#define Ug (IN[IP++]-'0')
#define Uh dGi;s.Ei+=m.dEi;s.syncGE(
#define Ui 1.0
#define Uj coalFwd
#define Uk units
#define Ul chain
#define Um Zb Z1,Zb Zv
#define Un .001+38*Y5.01,Z5)
#define Uo Move
#define Up invT
#define Uq before
#define Ur fill_n
#define Us prepareIncoming()
#define Ut s,m)
#define Uu -0.002*rv
#define Uv fullCost(p)
#define Uw depth
#define Ux prevDepth
#define Uy makeCandidates()
#define Uz IN[IP]==
#define U0 BEST.p.Xp
#define U1 v:succ[u]
#define U2 Z7<N;++i
#define U3 len
#define U4 resize
#define U5 coalBwd
#define U6 BEST_F
#define U7 freeAll
#define U8 reject
#define U9 memory0
#define Wa tokens
#define Wb offset
#define Wc bestSeedCost
#define Wd init(
#define We a,b)
#define Wf deltaF(s,m
#define Wg x=Z2[a],y=Z2
#define Wh 1e-12
#define Wi order
#define Wj carry
#define Wk slope
#define Wl feasibleSamples
#define Wm Z6 Yq
#define Wn V9=a;k<b;k++
#define Wo pos
#define Wp ){Zb
#define Wq (Zc)
#define Wr u][v]
#define Ws coin
#define Wt cells
#define Wu first
#define Wv ;}Zc
#define Ww >>32)
#define Wx Ya++v
#define Wy assign(N
#define Wz Zn::Y4
#define W0 win.X1
#define W1 k+1]
#define W2 Zc v){Zd
#define W3 i][j]
#define W4 Yz[b]-Yz[a]
#define W5 Y6+=m.dC;s.Gi+=m.Uh)
#define W6 rebuild
#define W7 costPrice
#define W8 incumbent
#define W9 candidate
#define Qa 1ULL<<
#define Qb .jobs
#define Qc X8.uni()
#define Qd ;Yj<N;k++
#define Qe Y7[b]-Y7[a]
#define Qf rank
#define Qg swap
#define Qh win
#define Qi considerRoute
#define Qj end()
#define Qk m.b
#define Ql Y2.Yt
#define Qm deltaBlock(Ut
#define Qn =0;Za
#define Qo Ui/Xf Ui,Qsum
#define Qp (e&Xy*.001*Z5
#define Qq ;Zj e=Zm[x][y]
#define Qr memcpy
#define Qs row
#define Qt coverBound
#define Qu BADN
#define Qw __builtin_popcount
#define Qx parent
#define Qy Zh Z8>
#define Qz ;memmove(p
#define Q0 >>19)*.000002;
#define Q1 v=Y2.Yp[u]
#define Q2 hi[u]
#define Q3 r.Yp()
#define Q4 cutoff=Xf 0.,ans.Ud-noise)-center
#define Q5 bits
#define Q6 repairToward
#define Q7 seeds
#define Q8 PREFN
#define Q9 alpha
#define Ja base
#define Jb prior
#define Jc feasibleMove
#define Jd altered
#define Je from
#define Jf prev
#define Jg shift
#define Jh high
#define Ji dueOrder
#define Jj layer
#define Jk selected
#define Jl Ze Yq
#define Jm Yb u
#define Jn ++Yb
#define Jo Zc((
#define Jp .002*rv
#define Jq O[v]
#define Jr cur
#define Js gap
#define Jt alternatives(s);Uy;initQ(Zs);Us
#define Ju pass
#define Jv edgeScale
#define Jw extension
#define Jx span
#define Jy nextMerge
#define Jz available
#define J0 mustFresh
#define J1 nxtL
#define J2 Vz+1
#define J3 Z2.data()
#define J4 Ve i,Zc j
#define J5 s,X8,m
#define J6 refreshValues(s);refreshBad(s)
#define J7 v=0;Y3 Xc v=v*10
#define J8 x=Z2[p1],y=Z2[p2
#define J9 nth_element
#define Ka short
#define Kb Zh Zj M=0x1FFFFu;m.dGi=Jo n1&M
#define Kc netEdgeFreq
#define Kd netStrength
#define Ke job
#define Kf Ze Z8
#define Kg Zh Yh
#define Kh Zh{Zd
#define Ki u,v)
#define Kj Zi Zy i=0;i
#define Kk 56&15)<activeP&&na)u=active[(
#define Kl scal
#define Km val
#define Kn Mask
#define Ko true;
#define Kp Yg[u]
#define Kq y==x||y==x+1)Yc
#define Kr Yv{Zd(a<0||b<0)
#define Ks changed
#define Kt ranking
#define Ku choices
#define Kv scheduleBy(
#define Kw (Zj)
#define Kx Zl v)
#define Ky Zk,Zn&w
#define Kz dEi+=Jo t Vq+(z Vq)-Jo l Vq
#define K0 succ
#define K1 flow
#define K2 remCount
#define K3 lambda
#define K4 precedenceSwap
#define K5 edgePrices
#define K6 BEST
#define K7 gain
#define K8 trace
#define K9 unit
#define Ha generation
#define Hb minbin
#define Hc improved
#define Hd costWeight
#define He frontierSearch
#define Hf ~0ULL
#define Hg back()
#define Hh template<class
#define Hi s.Y6
#define Hj net.n
#define Hk Xo&&Zs
#define Hl p[k]
#define Hm lo[u]
#define Hn N;++k
#define Ho crossed[u]
#define Hp bitOf[k]
#define Hq pair<Zc,Zc
#define Hr b=0;b
#define Hs sv(We*Z5
#define Ht (Vb&16383)
#define Hu Za t=0;t
#define Hv temp+(b-a)
#define Hw Yb p1=V2,p2=Vz
#define Hx Uo m Zp!propose(J5)Ue d=Wf
#define Hy dEi=Jo n1 Vq+(n2 Vq+(n3 Vq
#define Hz Zb)Gi*0.001;E=(Zb)Ei*0.001
#define H0 Wj>=0?Wj:coins[X7&4095]/Up
#define H1 >>16
#define H2 N-1
#define H3 syncGE()
#define H4 ){Z4
#define H5 [i])
#define H6 (branch?Xs:Zz)
#define H7 seen
#define H8 soft
#define H9 )Zp
#define La Xf 0
#define Lb ;}Y1
#define Lc m.dC
#define Ld w.Yw
#define Le ]Zp v<0)Yc
#define Lf Yu,RNG&r,Uo&m
#define Lg Kg Xe=Vz,lenA=b-a,lenB=c
#define Lh ANC_W
#define Li indeg
#define Lj bid
#define Lk place
#define Ll fresh
#define Lm merit
#define Ln chainStep
#define Lo Z6 Zb
#define Lp Zb Z0
#define Lq dest]
#define Lr std::move
#define Ls i+1
#define Lt refresh(s
#define Lu Z2.Yl
#define Lv Z1,Zv
#define Lw a][b]
#define Lx -Jo o1 Vq+(o2 Vq+(o3 Vq
#define Ly Qk-V2,y=J2-Qk,t Z3 Zp x
#define Lz Zc(PIN H5,X2(lo H5,X2(hi H5
#define L1 Jn w=La,Xf LOK[j]-sh,HIK
#define L2 Zp t>Z0)Xg Zb Va=(t-Xv)
#define L3 fullGEi(Z2,s.Gi,s.Ei);s
#define L4 PIN
#define L5 ANC_BS
#define L6 DESC_BS
#define L7 placed
#define L8 listSchedule
#define L9 QG_EST
#define Ta feasibleSwap
#define Tb gammaX
#define Tc old
#define Td update
#define Te reverse
#define Tf origin
#define Tg retried
#define Th credit
#define Ti stop
#define Tj target
#define Tk closeWindows
#define Tl reflect
#define Tm stride
#define Tn touched
#define To attempt
#define Tp logq(G
#define Tq 0;Zb
#define Tr tax[Wr
#define Ts Z5*.001
#define Tt minv[j]
#define Tu )Zf if(
#define Tv u:Vy)if
#define Tw Ul[1]Qb
#define Tx V7(rem[v]
#define Ty w[Zx)a*n+nxt
#define Tz dGi+=Jo t&Vd+(z&Vd)-Jo
#define T1 ;mx=Xf mx,w);sum+=w*Y9
#define T2 out
#define T3 rev
#define T4 )if(
#define T5 >>19)
#define T6 (Vb&8191)==0
#define T7 p+x,Y8*y)
#define T8 s.W6(V2,Vz);
#define T9 res[x]+Lj[y]
#define Ba SR[Zx)a*N+b]
#define Bb Qsum
#define Bc 0.0
#define Bd mirrored
#define Be canBeAdj
#define Bf priority
#define Bg incoming
#define Bh smithWithin
#define Bi PREF
#define Bj copy
#define Bk trust
#define Bl cheapest
#define Bm crossVal
#define Bn shock
#define Bo timeoutR
#define Bp bound
#define Bq size
#define Br ratio
#define Bs __builtin_popcountll
#define Bt need
#define Bu begin
#define Bv earliest
#define Bw mustBitMask
#define Bx Za v
#define By Zc k
#define Bz ;X4
#define B0 Z3 Z3
#define B1 readMilli()
#define B2 Zg<Zb
#define B3 0;Zc
#define B4 indexRows()
#define B5 Yu,X5
#define B6 BESTV[a]
#define B7 Yy j=0;j
#define B8 ==0&&Zw>=Z0
#define B9 Xe=m.j,d=J2
#define Ca w=0;w<W;w++
#define Cb Qq;Zd T9-Qp+(e Q0}Vg
#define Cc data0[i]={Zc(O H5,Lz
#define Cd i=H2;i>=0;i--Jm=topo
#define Ce Kj<q Yk;i++)for(Z4&e
#define Cf t,Y8*x)Lb{Qr(t,T7 Qz
#define Cg Yc Xt=2;V2=a;Qk=b;Vz
#define Ch ctx
#define Ci }Yd
#define Cj (Zb
#define Ck skipWs()
#define Cl &&Ql>=4
#define Cm Zg<pair<string,Z8>>
#define Cn net.solve(Jr,Y5 TL*
#define Co ++Ju){U2 Wp Zz=-1e6
#define Cp e.cap>Wh&&lvl[e.to]
#define Cq Yg[BADA[X6(Qu)]]+1)
#define Cr Jo o1&M)+(o2&M)+(o3
#define Cs [i]-res[j]:Y9[W3-Lj
#define Ct Tz l&Vd+(h&Vd);m.Kz
#define Cu anchorCost
#define Cv loss
#define Cw pool
#define Cx seed
#define Cy bias
#define Cz estimateT0
#define C0 backup
#define C1 center
#define C2 cash
#define C3 counts
#define C4 Yb v
#define C5 -Yz
#define C6 propagateWindows()
#define C7 0;if
#define C8 };Yn
#define C9 1;if
#define Pa =Wq Xr
#define Pb Xd,v)
#define Pc Q7.Zl{
#define Pd Xu])Yc
#define Pe k-1]
#define Pf t-1]
#define Pg Ub-1]
#define Ph =Vp(Ls)
#define Pi (k<64?a:b)
#define Pj ready.push({Vx,v})
#define Pk *Xj,-0.5*Vf,2.0*Vf
#define Pl Y0!(k&3)&&Zw>Ti)Xg
#define Pm p=J3+V2,x=Ly<y){Qr
#define Pn x=Ju%2?Lj[i]:res[i
#define Po ;Zj l=sr(x,v),h=sr
#define Pp sr(y,v);m.Ct+(h Vq
#define Pq j L1[j]+sh))T1[j];
#define Pr Kj<Zx)N*N;i++)SR[i
Yn RNG{Zu s;explicit RNG(Zu x):s(x?x:88172645463325252ULL){}Zu Yp(){s^=s<<13;s^=s>>7;s^=s<<17;Zd s;}Zb uni(){Zd(Yp()>>11)*(Ui/9007199254740992.0)Wv range(Zc n){Zd Wq(((Yp()Ww*(Zu)Kw n)Ww;}};Ze Zh char*envs(Zh char*k,Zh char*d){Zh char*v=getenv(k);Zd v?v:d;}Ze V3 IN;Ze Zy IP=0;Yd readAll(){IN.U4(1<<22);Zy U3=0 Zi;;Y0 U3==IN Yk)IN.U4(IN Yk*2);Zy r=fread(IN.data()+U3,1,IN Yk-U3,stdin)Zp r==0)Xg U3+=r;}IN.U4(U3);IN.Zl 0);Ci Ck{Y3 IN[IP]&&(Uz' '||Uz'\n'||Uz'\r'||Uz'\t'||Uz'\v'||Uz'\f'))IP++;}Ze ll Xr{Ck;ll J7+Ug;Zd v;}Ze Zj B1{Ck;Zj J7+Kw Ug;v*=1000;if(Uz'.'){IP++;Zj Vf=100;Y3 Xc{v+=Vf*Kw Ug;Vf/=10;}}Zd v;}Vc readReal(){Ck Vg J7+Ug Zp Uz'.'){IP++Vg f=0.1;Y3 Xc{v+=Ug*f;f*=0.1;}}Zd v;}Vh N;Ze ll L0,B;Ze B2>Qv;Ze Zg<ll>O,L4,POUT;Ze Zg<Zj>SR;Ze Zg<Z8>>K0,V4;Kf>lo,hi;Vc Bb,U;Z6 Zj sr Kr?0u:Ba;}Lo sv Kr?Bc:Cj)(Ba&0x1FFFFu)*0.001;}Lo rv Kr?Bc:Cj)(Ba Vq*0.001;}Lo logq(Zb G){Zd U==0?Bc:log(Xf Bb+G,Wh));}Vc Xj=Ui;Lo dlogqFast(Zb G,Zb invQG,Zb dG Y0 U==0)Zd Bc;if(invQG>Ui||Bb+G+dG<Ui)Zd Tp+dG)-Tp)Vg x=dG*invQG;if(x>=0.05||x<=-0.05)Zd Tp+dG)-Tp);Zd x*(Ui-x*(0.5-x*(Ui/3.0-x*0.25)));}Lo fastAccept(Zb z Wp zc=z>-20.0?z:-20.0;zc=zc<Bc?zc:Bc;int32_t Q5=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Qr(&r,&Q5,sizeof r)Vg v=z>-20.0?Cj)r:Bc;Zd z>=Bc?Ui:v;}Jl Bd;Ze ll Cu;Ze ll fullCost(Qy&p){ll Ch=0,c=Cu;Za a:p){c+=L4[a]*Ch;Ch+=O[a];}Zd c;Ci fullGEi(Qy&p,ll&Gi,ll&Ei){Gi=Ei=0;Yj+1<N;k++){Zj v=SR[Zx)Hl*N+p[W1];Gi+=v&0x1FFFFu;Ei+=v>>17;}Ci fullGE(Qy&p,Zb&G,Zb&E){ll Gi,Ei;fullGEi(p,Gi,Ei);G=(Hz;}Vc scoreF(Qy&p Wp G,E;fullGE(p,G,E);Zd Tp)-Cj)Uv/Cj)B-0.002*E;}Jl X0(Qy&p Y0(Zc)p Yk!=N)Yc Z8>Wo(N,-1)Qd Y0 Hl<0||Hl>=N||Wo[Hl]!=-1)Yc Wo[Hl]=k;}Ye{if(Wo[u]<Hm||Wo[u]>Q2)Yc Za U1)if(Wo[u]>=Wo[v])Yc}Yr}Yn Data{Zc o,p;X2 e,l;};Ze Data data0 Z3;Kf>topo;Vh Lh=0;Ze Zg<Zu>L5,L6;Wm isAnc Yv{Zd(L5[Zx)a*Lh+(b>>6)]>>(b&63))&1ULL;}Wm hasInter Yv{Zh Zu*da=&L6[Zx)a*Lh],*ab=&L5[Zx)b*Lh]Yy w=0;w<Lh;++w)if(da[w]&ab[w])Yr Yc}Wm Be Yv{Zd a!=b&&!isAnc(We&&Xf lo[a]+1,lo[b])<=Y5 hi[a]+1,hi[b])&&!hasInter(We;Ci C6{Z8>Li(N,0);Ye Za U1)Li[v]++;topo.clear();Z8>st;Ye if(!Li[u])st.Zl u);Y3!st.Xp Jm=st.Hg;st.pop_back();topo.Zl u)Yy U1 T4--Li[v]==0)st.Kx Wv W=(N+63)/64;Lh=W;Zg<Zu>desc(Zx)N*W,0),anc(Zx)N*W,0)Yy Cd[i]Yy U1){desc[Zx)u*W+v/64]|=Qa(v%64)Yy Ca)desc[Zx)u*W+w]|=desc[Zx)v*W+w];}}Vk C4=topo[i]Yy u:Vy){anc[Zx)v*W+u/64]|=Qa(u%64)Yy Ca)anc[Zx)v*W+w]|=anc[Zx)u*W+w];}}L5=anc;L6=desc;Z4 members=[&](Zh Zg<Zu>&bs,Zc u){Z8>T2;Za Ca){Zu x=bs[Zx)u*W+w];Y3 x Yb b=Xk(x);T2.Zl w*64+b);x&=x-1;}}Zd T2;}Yy round=0;round<4;round++){Yq Ks=Zq Za Cd[i];Z8>d=members(desc,u)Zp d.Xp)Zf Z8>hs;Bx:d)hs.Zl Vx);sort(hs.Yl,hs.Qj)Xa Zz=Q2 Zi Zy k=0;k<hs Yk;k++)Zz=Y5 Zz,hs[k]-Wq(k+1)H9 Zz<Q2){Q2=Zz;Ks=Ko}}Vk C4=topo[i];Z8>a=members(anc,v)Zp a.Xp)Zf Z8>ls;Za u:a)ls.Zl Hm);sort(ls.rbegin(),ls.rend())Xa Zz=Uf Zi Zy k=0;k<ls Yk;k++)Zz=Xf Zz,ls[k]+Wq(k+1)H9 Zz>Uf){Uf=Zz;Ks=Ko}X4!Ks)Xg}}Jl edfFrom(Zh V3&L7,Zc Xv,Z8>*T2=nullptr){Z8>Li(N,0);Ye if(!L7[u])Za U1)Li[v]++;Zg<Z8>>bucket(N+1);priority_queue<Hq>,Zg<Hq>>,greater<Hq>>>ready;Z4 release=Ve v,By Y0 Uf<=k)Pj;Y1 bucket[Uf].Kx;};Ye if(!L7[u]&&Li[u]==0)release(u,Xv)Yy k=Xv;k<N;k++){Bx:bucket[k])Pj;bucket[k].clear(H9 ready.Xp)Yc Z4[h,v]=ready.top();ready.pop(H9 h<k)Yc if(T2)T2->Kx Yy w:K0[v]T4--Li[w]==0)release(w,k+1);}Yr}Hh Priority,class OnPick>Kf>L8(Priority Bf,OnPick onPick){Z8>Bg(N),due(N),Wi;V3 L7(N);Wx){Bg[v]=Vy Yk;++due[Vx];}Yj<Hn Yb Yt=0,cut=k Zi;cut<N;++cut){Yt+=due[cut]Zp
Yt>=cut-k+1)Xg}Zc Zz=-1,Xd=k?Wi.Hg:-1;Zb Xl=-Z9;Wx Y0 L7[v]||Bg[v]||Uf>k||Vx>cut||Vx<k Ue x=Bf(Pb Zp x>Xl){Zz=v;Xl=x;}X4 Zz<0)Zd{};Wi.Zl Zz);L7[Zz]=1;--due[hi[Zz]]Yy v:K0[Zz])--Bg[v];onPick(Zz);}Zd Wi;}Kf>Kv Zh function<Zb(Zc,Zc)>&Bf){Zd L8(Bf,[]Wq{});}Kf>Q6(Qy&desired){Z8>Qf(N)Qd)Qf[desired[k]]=k;Zd Kv Ve,W2-Cj)Qf[v];});}Vc L9=Ui;Lo wEdge Yv{Zd sv(We-0.002*L9*rv(We;}Vc Vr(W2 Jq==0?1e18:Cj)V0/Cj)Jq;}Yn Dinic{Yn E{Zc to;Zb cap;Zc T3;};Zg<Zg<E>>g;Z8>lvl,it;explicit Dinic(Zc n):g(n),lvl(n),it(n){}Ys add(Zc a,Zc b,Zb c){g[a].Zl{b,c,Wq g[b]Yk});g[b].Zl{a,0,Wq g[a]Yk-1});}Yq bfs(Zc s,Zc t){fill(lvl.Yl,lvl.Qj,-1);lvl[s]=0;Z8>q{s}Ce:g[q[i]]T4 Cp<0){lvl[e.to]=lvl[q[i]]+1;q.Zl e.to);}Zd lvl[t]>=0;}Zb dfs(Zc v,Zc t,Zb f Y0 v==t)Zd f;Za&i=it[v];i<Wq g[v]Yk;i++){E&e=g[v][i]Zp Cp==lvl[v]+1 Wp d=dfs(e.to,t,Y5 f,e.cap)H9 d>Wh){e.cap-=d;g[e.to][e.T3].cap+=d;Zd d;}}}Zd 0;}Zb K1(Zc s,Zc t Wp f=0;Y3 bfs(s,t)){fill(it.Yl,it.Qj,0);Y3 Zb d=dfs(s,t,1e300))f+=d;}Zd f;}V3 sourceSide(Zc s){V3 H7(g Yk,0);Z8>q{s};H7[s]=1 Ce:g[q[i]]T4 e.cap>Wh&&!H7[e.to]){H7[e.to]=1;q.Zl e.to);}Zd H7;}};Kf>Bh(Zh V3&inSet){Z8>X9(N,0);V7(inSet[v])Za Tv(inSet[u])X9[v]++;priority_queue<pair<Zb,Zc>>pq;V7(inSet[v]&&!X9[v])pq.push({Vr(v),-v});Z8>T2;Y3!pq.Xp C4=-pq.top().Xs;pq.pop();T2.Kx Yy w:K0[v]T4 inSet[w]&&--X9[w]==0)pq.push({Vr(w),-w});}Zd T2;}Kf>sidneyOrder(Lp){V3 rem(N,1)Xa K2=N;Z8>T2;Y3 K2>0&&Zw<Z0){Z8>avail;Tx){Yq ok=Ko Za Tv(rem[u]){ok=Zq Xg}if(ok)avail.Kx Wv zero=-1;Bx:avail)if(Jq==0){zero=v;Xg}if(zero>=0){T2.Zl zero);rem[zero]=0;K2--;Zf}Zc bestV=avail[0]Yy v:avail)if(Vr(v)>Vr(bestV))bestV=v;V3 A(N,0);A[bestV]=1;Zb K3=Vr(bestV),Vf=1;Tx)Vf+=V0+K3*Jq Yy iter=0;iter<40;iter Jn s=N,t=N+1;Dinic d(N+2)Vg Wo=0;Tx Wp w=V0-K3*Jq Zp w>0){d.add(s,v,w);Wo+=w;}Vj w<0)d.add(v,t,-w)Yy Tv(rem[u])d.add(v,u,1e300);}Zb f=d.K1(s,t)Zp Wo-f<=1e-9*Vf)Xg V3 Xh=d.sourceSide(s),C(N,0)Vg sp=0,so=B3 cnt=0;Tx&&Xh[v]){C[v]=1;sp+=V0;so+=Jq;cnt++Bz!cnt||so<=0)Xg Zb nl=sp/so;if(nl<=K3*(1+Wh))Xg K3=nl;A=C;}Z8>part=Bh(A)Yy v:part){T2.Kx;rem[v]=0;K2--;}X4 K2>0)Bx:Bh(rem))T2.Kx;Zd T2;Ci jointSeeds(Cm>&Q7,X5,Lp){Zg<ll>extra(N*N),initial(N);Ym++u)Wx){ll inversion=Xf 0LL,Jq*L4[u]-O[u]*V0);extra[u*N+v]=inversion;initial[v]+=inversion;}Vi prices[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zi Zb Z1:prices Y0 Zw>Z0)Xg Z4 Cv=initial;Z4 Xl=Ve Xd,W2 wEdge(Pb/L9-Z1*Zb(Cv[v])/B+0.04*Qc/N;};Z4 picked=Ve u){Wx)Cv[v]-=extra[u*N+v];};Z4 Wi=L8(Xl,picked)Zp X0(Wi))Pc"joint",Lr(Wi)});}}Kf>assignment(Zh B2>&w,Zc n,Zb sign){Vi INF=Z9;B2>u(n+1,0),v(n+1,0),minv(n+1);Z8>p(n+1,0),way(n+1,0);V3 used(n+1)Yy i=1;i<=n;i++){p[0]=i;Zc j0=0;fill(minv.Yl,minv.Qj,INF);fill(used.Yl,used.Qj,0);do{used[j0]=1;Zc i0=p[j0],j1=Tq Vv=INF;Vi*Qs=&w[Zx)(i0-1)*n]Yy j=1;j<=n;j++T4!used[j]Wp Jr=sign*Qs[j-1]-u[i0]-v[j]Zp Jr<Tt){Tt=Jr;way[j]=j0;X4 Tt<Vv){Vv=Tt;j1=j;}}Xq<=n;j++T4 used[j]){u[p[j]]+=Vv;v[j]-=Vv Lb Tt-=Vv;j0=j1;}Y3 p[j0]!=0);do{Zc j1=way[j0];p[j0]=p[j1];j0=j1;}Y3 j0);}Zd p;}Kf>cycleCoverPath(Zb&Qt Yb n=N+1;Vi FORBID=-1e7;B2>w(Zx)n*n,FORBID)V8 a++)Za Hr<N;b++Y0!Be(We)Zf w[Zx)a*n+b]=wEdge(We;}Ya v++Y0 Uf==0)w[Zx)N*n+v]=C7(Vx==H2)w[Zx)v*n+N]=0;}Z4 p=assignment(w,n,-1);Z8>nxt(n)Yy j=1;j<=n;j++)nxt[p[j]-1]=j-1;Qt Qn Uc<n;a++)Qt+=Ty[a]];Z8>cyc(n,-1);Z4 label=[&](){fill(cyc.Yl,cyc.Qj,-1)Xa c Qn s=0;s<n;s++T4 cyc[s]<0 Yb x=s;Y3 cyc[x]<0){cyc[x]=c;x=nxt[x];}c++;}Zd c;}Xa ncyc=label();Y3 ncyc>1 Wp Zz=-Z9;Zc ba=-1,bb=-1;Za Uc<n;a++Wp wa=Ty[a]]Yy b=a+1;b<n;b++T4 cyc[
a]!=cyc[b]Wp g=Ty[b]]+w[Zx)b*n+nxt[a]]-wa-w[Zx)b*n+nxt[b]]Zp g>Zz){Zz=g;ba=a;bb=b;}}}Qg(nxt[ba],nxt[bb]);ncyc=label();}Z8>path;Za x=nxt[N];x!=N;x=nxt[x])path.Zl x);Zd path;}Yn Zo{Z8>p,Wo;Zg<ll>PO,PP;ll Y6=0,Gi=0,Ei=Tq G=0,E=0,invQG=Ui;Ys H3{G=(Hz;invQG=(Bb+G>=Ui)?(Ui/(Bb+G)):2.0;}Ys Wd Qy&perm){p=perm;Wo.Wy,0);PO.Wy+1,0);PP.Wy+1,0);W6(0,H2);Y6=Uv;fullGEi(p,Gi,Ei);H3;}Ys W6(Zc a,Zc c){V9=a;k<=c;k++){Wo[Hl]=k;PO[W1=PO[k]+O[Hl];PP[W1=PP[k]+L4[Hl];}}Zb F()Kh Tp)-Cj)Y6*Xj-0.002*E Wv at(By)Kh(k<0||k>=N)?-1:Hl;}C8 Uo{Zc type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;ll dC=0;};Z6 Ys deltaBlock(Yu,Uo&m Xe=Vz;Zc pa=Vp(a-1),x1=Z2[a],xb=Z2[b-1],y1=Z2[b],yc=Z2[c],nc=Vp(c+1);Zj o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc);Kb)+(n2&M)+(n3&M))-Cr&M));m.Hy)Lx);ll OA=W4,PA=Qe,OB=Yz[c+1]C5[b],PB=Y7[c+1]-Y7[b];Lc=OB*PA-OA*PB;}Wm Xm(Lg-b+C9(lenA<=lenB){Wn)Za y:K0[Xu]Yb q=Yg[y]Zp q>=b&&q<=c)Yc}}Y1{V9=b;k<=c;k++)Za x:V4[Xu]Yb q=Yg[x]Zp q>=a&&q<b)Yc}}Yr}Wm feasibleBlock(Lg-b+1;Wn)if(k+lenB>hi[Pd V9=b;k<=c;k++T4 k-lenA<lo[Pd Zd Xm(Ut;}Z6 Ys applyBlock(Yh Yb*Pm(t,p,Y8*x)Qz,T7;Qr(p+y,Cf+y,p,Y8*x);Qr(p,t,Y8*y);}T8}Z6 Ys deltaSwap(Yu,Uo&m Hw;Zc J8],a=Vp(p1-1),b=Z2[p1+1],c=Z2[p2-1],d=Vp(p2+1);Zj o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d);Kb)+(n2&M)+(n3&M)+(n4&M))-Cr&M)+(o4&M));m.Hy+(n4 Vq)Lx+(o4 Vq);ll OM=Yz[p2]C5[p1+1],PM=Y7[p2]-Y7[p1+1];Lc=(O[y]-O[x])*PM+O[y]*L4[x]+OM*L4[x]-O[x]*L4[y]-OM*L4[y];}Wm K4(Kg Hw,J8]Yy z:K0[x]Yb q=Yg[z]Zp q>p1&&q<=p2)Yc}Za z:V4[y]Yb q=Yg[z]Zp q>=p1&&q<p2)Yc}Yr}Wm Ta(Kg Hw,J8]Zp hi[x]<p2||lo[y]>p1)Yc Zd K4(Ut;}Z6 Ys applySwap(Yh){Qg(Z2[V2],Z2[Vz]);T8}Z6 Zc pickDist(X5 Y0 N<=1)Zd 1;Zu r=X7;Zj hi32=Kw(r Ww,lo32=Kw r;Zc lim=(lo32<3435973837u)?Y5 H2,12):(H2);Zd 1+Wq(((Zu)hi32*Kw lim)Ww;}Ze Zg<Z8>>X3;Kf>Bi,Q8;Vc res Z3,Lj Z3,Y9 B0,Q9,bPrice,Tb;Vh Uw;Vc tax B0,toll;Ze ll prof B0;Vh lowP Z3,highP Z3;Yd slotPrices(){Yf Yb l=0,n=0;ll a Z3;V7(u!=v Y0 isAnc(Ki||Vx<=Hm)++l;Vj!isAnc(v,u)&&Uf<Q2)a[n++]=Jq*L4[u]-O[u]*V0;}sort(a,a+n);ll*p=prof[u];p[l]=0;Yj<n;++k)p[l+W1=p[l+k]+a[k]Xa x=lowP[u]=Xf l,Hm),y=highP[u]=Y5 l+n,Q2);ll Ja=*min_element(p+x,p+y+1)Yy k=x;k<=y;k++)Hl-=Ja;}Ye Ya v Jn l=Xf lowP[u],lowP[v]-1),r=Y5 highP[u],highP[v]-1)Zp l>r){Tr=1e5;Zf}Z4 f=Ve k){Zd prof[u][k]+prof[v][W1;};Y3 l<r Yb m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Y1 r=m;}Tr=Xj*f(l);}Ci K5(Zb t){Q9=.72;bPrice=.55;Tb=.48;Uw=4;Ym++u)Wx)Y9[Wr=Be(Ki?sv(Ki*t-Jp(Ki-toll*Tr:-1e9;Za Ju=0;Ju<Uw;Co,Xs=Zz;Xq<N;++j Wp q=Ju%2?Y9[j]Cs[j]Zp q>Zz)Xs=Zz,Zz=q;Vj q>Xs)Xs=q;X4 Xs<-10)Xs=Zz<-10?0:Zz;Zb&Pn];x=.55*x+.45*(bPrice*Xs+(1-bPrice)*Zz);}}Ci alternatives(Yu){Za Ju=0;Ju<2;Co;Xq<N;++j Y0 Yg[Ju%2?i:j]==1+Yg[Ju%2?j:i]Ue q=Ju%2?Y9[j]Cs[j];Zz=Xf q,Zz)Bz Zz<-10 Ue&Pn];x=(x+Zz)*.5;}}Ci Uy{X3.Wy,{})V8++a H4&Qs=X3[a]Yy Hr<N;++b)if(Be(We)Qs.Zl b)Xa Yt=Y5 24,Zc(Qs Yk));partial_sort(Qs.Yl,Qs.Yl+Yt,Qs.Qj,Ve x,Zc y){Zd Y9[a][x]-Q9*Lj[x]>Y9[a][y]-Q9*Lj[y];});Qs.U4(Yt);}Bi.assign(Zx)N*24,0);Q8.Wy,0)V8++a){Q8[a]=Wq X3[a]Yk;Bj(X3[a].Yl,X3[a].Qj,Bi.Yl+Zx)a*24);}}Yn LinkHistory{Zc Yp Z3[16];Zr char Cw Z3[16][16],options Z3[16];Ys B4{Vk)Xq<Yt;j Jn n=0;Yj<Yt;k++T4 Yp[i][k]>=0&&Yp[i][k]!=Yp[W3)Cw[W3[n++]=k;options[W3=n;}}Zc alternative(Zc i,Zc j,Zr Cx Yb n=options[W3;Zd n?Cw[W3[(Cx*n)>>8]:j Wv Yt=0,slot=0;Ys save(Yu){U2)Yp[Ub]][slot]Ph;slot=(slot+1)&15;Yt=Y5 Yt+1,16);B4;}};Ze LinkHistory Y2;Vh Uj Z3,U5 Z3;Vh Bk Z3,active Z3,na;Vh rare,activeP;Vc conf,Jb;Yd updateCoalitions
(B5 Y0 N<4)Zd;Vc ev Z3,tmp Z3;Z7+1<N;++i Yb a=Ub],b=Ub+1];ev[i]=Hs Uu(We Xa freq=0;Xq<Ql;j++)freq+=Y2.Yp[a][j]==b;Bk[a]=freq;ev[i]+=conf*(.001+40*Z5)*freq/16.;tmp[i]=ev[i];}na=0;Bk[Z2.Hg]=0;Xq<N;j++T4 Bk[j]<rare)active[na++]=j;Zc qidx=((H2)*58)/100;J9(tmp,tmp+qidx,tmp+(H2))Vg thr=tmp[qidx]Xa Xv=0;U2 Y0 Ls==N||ev[i]<thr||i-Xv+1>=16||!Zt(16)){V9=Xv;k<=i;++k){Uj[Xu]=i-k+1;U5[Xu]=k-Xv+1;}Xv=Ls;}}}Vh BADA Z3,Qu=0;Vc BESTV Z3;Yd refreshBad(Yu){Ze pair<Zb,Zc>Ud Z3;Zc n=0;Yj+1<Hn Yb a=Xu,b=Z2[W1 Vg v=Hs Uu(We;Ud[n++]={v-Xf v,B6)-Tb*Lj[b],a};}Qu=Xf 1,Y5 n,N/10));J9(Ud,Ud+Qu-1,Ud+n);Z7<Qu;++i)BADA[i]=Ud[i].Xs;}Jl propose(B5,Uo&m,Zr Zs=0){Zu r0=X7;Zj b0=Kw(r0 Ww,b1=Kw r0;if(N>=5&&b0<(Zs?3650722201u:2018634629u)Yb x=Wq(((Zu)b1*Kw N)Ww,y;{Ua xb=Yg[BADA[((b1 H1)*Kw Qu)H1]],msk=-Wq((Qu!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}Ua px=Z2[x];Zh Zj cs=Y5 Zs?Zs:24u,Kw Q8[px]);Zu r1=X7 Xa prefDir=C7(Zs Cl&&(r1 Ww<1073741824u C4=Y2.Yp[px][Zt(Ql)Le y=V1;}Vj!cs||Kw(r1 Ww<687194767u)y=Wq(((Zu)Kw r1*Kw N)Ww;Y1{Zj k1=1u+Kw(((Zu)Kw r1*cs)Ww Xa entry=Bi[Zx)px*24+Zt(Wq k1)];y=Yg[entry&0xFFFF];prefDir=entry H1;X4 Kq Zu r2=X7 Xa glim=(Zs||Kw(r2 Ww<2576980378u)?Y5 6,N):N;Zc Js=1+Wq(((Zu)Kw r2*Kw glim)Ww;Zh Yq lt=x<y;Yq sd=(r2&1ULL)!=C7(prefDir&&((r2>>40)&3ULL))sd=(prefDir==2)Zp Zs&&((r2>>42)&7ULL)<3ULL Yb clen=sd?Uj[Z2[y]]:U5[px];Js=clen Wv a1=sd?x+1:La,x-Js+1),b1p=sd?y:x+1,c1=sd?Y5 H2,y+Js-1):y-1;Zc b2=sd?Y5 x,y+Js):Xf y+1,x-Js+1);Xt=0;V2=lt?a1:y;Qk=lt?b1p:b2;Vz=lt?c1:x;Qm;Yr}if(N>=3&&b1<1073741824u Yb p1=Zt(N),d=1+pickDist(X8),p2=p1+d;if(p2>=N)Yc Xt=1;V2=p1;Vz=p2;Qk=-1;deltaSwap(Ut;Yr}Zj rl=Kw(X7 Ww Xa U3=1+(rl>=2362232013u)+(rl>=3435973837u)Zp rl>=3951369912u)U3=4+Zt(5)Xa d=pickDist(X8),i=Zt(N);Zh Yq fw=(X7&1ULL)!=0;Xt=0;V2=fw?i:i-d;Qk=fw?i+U3:i;Vz=fw?i+U3+d-1:i+U3-C9(V2<0||Qk<=V2||Vz<Qk||Vz>=N)Yc Qm;Yr}Wm four(B5,Uo&m,Zc Yx,Zc Cy){Zu r=X7 Xa x=Zt(N),y Zp(r&7)<2&&Qu)x=Yg[BADA[Zt(Qu)]]Xa u=Z2[x]Zp(r&24)&&Q8[u])y=Yg[Bi[24*u+Zt(1+Zt(Y5 12,Q8[u])))]Vm];Vj(r&32)Cl Yb Q1[Zt(Ql)Le y=V1 Lb y=Zt(N)Zp Kq Zc a=Y5 x+1,y),c=Xf x+1,y)Xa p=1+Zt(Yx),q=1+Zt(Yx)Zp(r&192)==0)p=Uj[Z2[y]],q=U5[u]Zp((r>>12)&15)<(Zr)Cy)q=p;Zc b,d;if(r&512){b=a;d=c;a-=p;c-=q Lb b=a+p,d=c+q;if(a<0||b>=c||d>N)Cg=d-1;m.j=c;Z4 cross=J4 Yb x=Vp(i-1),y=Vp(j-1),v=Vp(i),w=Vp(j)Po(y,w),t=sr(x,w),z=Pp);};cross(a,c);cross(b,d);Lc=(Yz[d]C5[b])*(Y7[c]-Y7[a])-(Y7[d]-Y7[b])*(Yz[c]C5[a]);Yr}Wm fourPrec(Kg B9;Wn)Bx:K0[Xu]T4 V1>=b&&V1<d)Yc V9=c;k<d;k++)Bx:V4[Xu]T4 V1>=b&&V1<c)Yc Yr}Wm fourFeas(Kg B9;Wn)if(k+d-b>hi[Pd V9=c;k<d;k++T4 k+a-c<lo[Pd Zc step=d-c-(b-a)Zp step)V9=b;k<c;k++T4 k+step<lo[Xu]||k+step>hi[Pd Zd fourPrec(Ut;Ci fourApply(Yh B9;Zc temp Z3;Z4 p=J3;Bj(p+a,p+b,temp);Bj(p+c,p+d,Hv)Qz+a+(d-c),p+b,(c-b)*Y8);Bj(temp,Hv,p+d-(b-a));Bj(Hv,Hv+(d-c),p+a);s.W6(a,d-1);}Wm Jc(Kg){Zd Xt==2?fourFeas(Ut:Xt==0?feasibleBlock(Ut:Ta(Ut;}Z6 Ys applyMove(Yh Y0 Xt==2)fourApply(Ut;Vj Xt==0)applyBlock(Ut;Y1 applySwap(Ut;s.W5;}Lo deltaF(Kg,Zc phase,Zb Z1=Ui Y0 phase==0)Zd-Cj)Lc*Xj;Vi v=dlogqFast(s.G,Z5,Cj)m.dGi*0.001)-Z1*Cj)Lc*Xj-Cj)m.dEi*2e-6;Zd(Hi+Lc>B&&Lc>0)?-Z9:v;}Vc Cz(B5,Zc phase Wp sum=B3 cnt Qn it=0;it<4000&&cnt<600;it++){Hx,phase)Zp d<0&&isfinite(d)){sum+=-d;cnt++;}}Zd cnt?(sum/cnt)/0.9:1e-6;}Ze Zo K6;Vc U6=-Z9;Jl Jd;Yd Yo(Yu Y0 Jd)Zd;if(Hi>B)Zd;Zb f=s.F(H9 f>U6){U6=f;K6=s;}Ci budgetPhase(Zk,X5,Lp){Zo Bl=s;Zb T0=Cz(s,X8,0),T=T0,Up=Ui/T,Xv=Zw Zi long it=0;Hi>B;it++Y0(it&255)==0 Wp t=Zw L2/Xf 1e-9,Z0-Xv);T=T0*pow(1e-4,Va);Up=
Ui/T;}Hx,0)Zp d<0&&Qc>=fastAccept(d*Up)Tu!Jc(Ut)Zf Vn Zp Hi<Bl.Y6)Bl=s;}s=Lr(Bl);}Yn Zn{Ze V5 Vs=1000000;Yq U7=Zq Zc X1=0,Yw Z3={},D Z3,Vt Z3;alignas(32)X2 LOK[528],HIK[528],Y9[528];Ys adjust(Yu){Yj<Hn Yb&w=Vt[Xu];w=V6 w+(D[k]?2:-1),4,20);}Wd s);Yj<Hn)Yw[W1=Yw[k]+D[k];X1=Yw[N];}Vh Y4(Zc v,By){Zd Xf{0,Uf-k,k-Vx});}Ys refresh(Yu,By C4=Xu;LOK[k]=Uf-k;HIK[k]=k-Vx;Y9[k]=Vt[v];D[k]=Y9[k]*Y4(v,k);}Ys Wd Yu){Yj<Hn)Lt,k)Wv Uq(Zh Uo&m)Kh X1?Yw[J2]-Yw[V2]:0;}Hh Reject>Yq run(Zc Je,Zc to,Zc sh,Zc&Xz,Reject&U8)Zh{Za j0=Je;j0<=to;j0+=16 Yb mx=0,sum=C7(j0+15<=to){Za j=j0;j<j0+16;Pq}}Y1{Za j=j0;j<=to;Pq}X4 mx>8)Yc Xz+=sum;if(U8(Xz))Yc}Yr}Hh Reject>Zc Vv(Kg,Zc Tc,Reject U8)Zh{if(U7)Zd 0;Ua a=V2,b=Qk,c=Vz;if(Xt==2 Yb j=m.j,d=c+1,z=-Tc Zp!run(a,b-1,d-b,z,U8)||!run(j,c,a-j,z,U8)||!run(b,j-1,d-j-b+a,z,U8))Zd Vs;Zd z;X4 Xt Yb Wg[c],u=Y4(x,c),v=Y4(y,a)Zp Xf Ki>8)Zd Vs;Zd Y9[a]*u+Y9[c]*v-D[a]-D[c]Wv Xz=-Tc;if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)Zd Vs Zp!run(a,b-1,c-b+1,Xz,U8)||!run(b,c,a-b,Xz,U8))Zd Vs;Zd Xz;}Ys Td(Kg,Zc Xz Y0 U7)Zd;Ua was=X1;X1+=Xz;Ua a=V2,c=Vz;if(Xt==1){Lt,a);Lt,c)Lb V9=a;k<=c;++k)Lt,k)Zp X1){V9=was?a:0;k<=(was?c:H2);++k)Yw[W1=Yw[k]+D[k]Zp was&&Xz)V9=c+2;k<=N;k++)Yw[k]+=Xz;}}};Vc rent;Ze Vi blend=0.253,alive=1.29,valuePrice=1.16;Ze Vi drop=2.4;Yd rerank(Yu,Zc u Yb i=Kp,Yt=Tq r=1./(Un)Vg Ud[24],Vf=0.002+100.0*Z5;Zc*Qs=Bi.data()+24*u;Bx:X3[u]Yb j=V1,p=Vp(j-1)Vg join=sv(Ki*Z5 Uu(Ki,lost=sv(p,v)*Z5 Uu(p,v)Xa dv=Wz(v,i+(i<j)),du=Wz(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yz[j]C5[Ls],pm=Y7[j]-Y7[Ls];dCv=Jq*pm-V0*om;dCu=om*L4[u]-pm*O[u]Lb{ll om1=Yz[Ls]C5[j+1],pm1=Y7[Ls]-Y7[j+1],om2=Yz[i]C5[j],pm2=Y7[i]-Y7[j];dCv=om1*V0-pm1*Jq;dCu=O[u]*pm2-L4[u]*om2;}Zb penV=Vf*Y5 0.5,0.06*dv)+V6 0.65*Zb(dCv)Pk)Vg penU=Vf*Y5 0.5,0.06*du)+V6 0.65*Zb(dCu)Pk)Xa entry=((penV<=penU?2:1)<<16)|v;Zb forgone=p<0?0:lost-res[p]Vg Xl=join-rent*Tr-Tb*forgone-(1-Tb)*Lj[v]*Q9-Y5 penV,penU)-Vf*(0.25*abs(i-j)/N)Zp p>=0)Xl-=Jb*Vf*(Bk[p]/16.0)Zp v==X3[u].Xw())Xl+=.35*Vf;Zb z=join*r,reg=z-(Lj[v]+res[u])*r,di=abs(Ls-j),fee=r*Tr Vg pu=dCu*(r*Xj),pv=dCv*(r*Xj)Vg Lk=V6 Y5 pu+.1*du,pv+.1*dv),-1.,3.)Vg Qh=.29*Y5 8.,.2*Y5 du,dv))-.74*Y5 1.,.2*du)-.54*Y5 1.,.2*dv)Vg Ll=1.9*z+3.02*reg-1.16*Xf 0.,reg)-1.18*forgone*r-1.37*Y5 1.,fee);Ll+=Qh-.4*Y5 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==X3[u].Xw());Ll-=alive*(p>=0?Bk[p]/16.:0.);Ll-=valuePrice*(.39*V6 pu,-1.,3.)+.25*V6 pv,-1.,3.)-.24*V6 Y5 pu,pv),-1.,2.)+.71*Lk+.51*V6 Lk,0.,2.));Xl=(1.-blend)*Xl*(r*4.9)+blend*Ll-drop*(Ls==j)Xa k=Yt++;Y3 k&&Ud[Pe<Xl){Ud[k]=Ud[Pe;Qs[k]=Qs[Pe;--k;}Ud[k]=Xl;Qs[k]=entry;}}Vc initialExtraPrice(Yu Wp sum=Bc;Wx)sum+=abs(Zb(Jq)*Y7[N]-Zb(V0)*Yz[N])*Xj;Zd V6 0.003*N/(sum+0.1),0.45,4.0);}Vh tableQ Z3[32],slotsQ[25][32];Ze Zj Zm B0;Yd fillQ(Zc u,Zr sh Yb cs=Y5 sh,(Zr)Q8[u]);Z7<32;++i Yb h=slotsQ[cs][i];tableQ[u][i]=cs?Bi[u*24+h]:u;}Ci initQ(Zr sh){Z7<=N;i++)Zm[i][N]=Zm[N][i]=0;V9=1;k<=24;++k Wp prob=0,g=B3 j Qn i=1;i<=k;++i)g+=Ui/i;Z7<k;++i){prob+=g/k;g-=Ui/(Ls);Y3 j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;}}Ym++u){fillQ(u,sh);Wx)Zm[Wr=(sr(Ki&Vd+((sr(Ki Vq<<19);}}Vh oldP=2,GAP=6,coalP=3;Wm quick(B5,Uo&m){Zu r=X7 Xa u=Jo Zu(Zj(r))*N)Ww Zp Zc(r>>Kk(r H1 Vm)*na)H1];Vj(r&3)==0&&Qu)u=BADA[((r H1 Vm)*Qu)H1]Xa id=0,x=Kp,e=tableQ[u][(r>>35)&31]Xa v=e Vm;if(Jo r>>47)&7)<oldP Cl){id=((r>>56)*Ql)>>8;Q1[id]Zp v<0||Vp(x+1)==v){id=Y2.alternative(u,id,(r>>4)&255);Q1[id Le}e=v Wv y=V1 Zp Kq Yq X9=x<y;Yq Xh=((e H1)&&((r>>40)&3))?Yq(e Vq:Yq(r>>42&1)Xa Js=1+Jo(r>>50
Vm)*GAP)>>14)Zp Jo r>>43)&7)<coalP)Js=Xh?Uj[v]:U5[u];{if(Xh?(x+Zc(X9)<Uf-8||x+Zc(X9)>Vx+8):(y-Zc(X9)<Hm-8||y-Zc(X9)>Q2+8))Yc X4!(e H1)&&oldP>Zc(r>>47&7)Cl Yb ref=id;Js=C9(Xh){Y3 y+Js<N&&Y2.Yp[Z2[y+Js-1]][ref]==Z2[y+Js])++Js Lb{Y3 x>=Js&&Y2.Yp[Z2[x-Js]][ref]==Z2[x+1-Js])++Js;}}Zc z=Xh?y+Js:x+1-Js;Zc a=V2=X9?Y5 x+1,La,z)):y;Zc b=Qk=X9?(Xh?y:x+1):Y5 x,Xf y+1,z))Xa c=X9?Xf y,Y5 N,z)):x+1;Vz=c-1;Zc i=a?Z2[a-1]:N,j=Z2[b-1],k=Z2[c-1],A=Z2[a],D=Z2[b],C=c==N?N:Z2[c];Zj g=Zm[i][D]+Zm[j][C]+Zm[k][A],h=Zm[i][A]+Zm[j][D]+Zm[k][C];m.dGi=Zc(g&Xy-Zc(h&Xy;m.dEi=Zc(g T5-Zc(h T5;Lc=(Yz[c]C5[b])*(Qe)-(Y7[c]-Y7[b])*(W4);Yr}Vh crossed Z3[6],xc Z3,scan;Vc term,Jv;Ze X2 Lm B0;Z6 Zc Bm(Yu,Zc a,Zc c Jm=Z2[a-1],v=Z2[c-1],Wg[c];Zd Lm[u][y]+Lm[v][x]-Lm[u][x]-Lm[v][y];Ci pairCuts(Yu,Zc u Yb a=Kp+1,n=0,k[6]Zp a<N)Za z=0;z<Q8[u];z Jn b=Yg[Bi[24*u+z]Vm]Xa d=abs(b-a)Zp!b||d<2 Xb v=Z2[b-1],Wg[b]Xa A=Wz(x,b)+Wz(y,a)Xa B=Wz(u,b-1)+Wz(v,a-1)Xa g=Bm(s,We-Zc(term*28000*Cj(d)/N+.16*Y5 9,Y5 A,B)))H9 n>=6&&g<=k[5]Xb t=Y5 n,5);Y3 t&&k[Pf<g)k[t]=k[Pf,Ho[t]=Ho[Pf,--t;k[t]=g;Ho[t]=y;n=Y5 6,n+1);}xc[u]=n;}Wm braid(Lf,Zc Yx,Zc Cy Jm=X6(N),x=Kp+1 Zp!xc[u]||x>=N)Yc Zc y=Yg[Ho[X6(1+X6(xc[u]))]]Zp x>y)Qg(x,y)Zp!x||x+1>=y)Yc Zc a=0,b=0,c=0,d=Tq Zz=-1e99;Xq<scan;j++){Zu w=Q3 Xa i=1+Jo(w Ww*Yx)Ww Xa k=(w&15)<(Zr)Cy?i:1+Jo(w>>8 Vm)*Yx)H1)Xa A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k Zp!A||A<0||B>=C||D>=N Xb f=w&16?Bm(s,A,C):Bm(s,B,D);ll Y6=(Yz[D]C5[B])*(Y7[C]-Y7[A])-(Y7[D]-Y7[B])*(Yz[C]C5[A])Vg q=f-Y6*Jv;if(q>Zz)Zz=q,a=A,b=B,c=C,d=D,Lc=Y6;X4!a)Cg=d-1;m.j=c;Z4 add=J4 Yb x=Pg,y=Z2[j-1],v=Ub],w=Z2[j]Po(y,w),t=sr(x,w),z=Pp);};add(a,c);add(b,d);Yr}Vc coins[4096];Vh multiK,nShift;Wm fan(Lf,Zb Up,Zb Z1,Zb slack,Zb&Wj){Zu a=Q3,b=Q3 Xa u=Jo Zu(Zj(a))*N)Ww Zp Zc(a>>Kk(a H1 Vm)*na)H1];Vj!(a&3)&&Qu)u=BADA[((a H1 Vm)*Qu)H1]Xa i=Kp+1,e=tableQ[u][a>>35&31],v=e Vm;if(Zc(a>>46&7)<oldP Cl){Q1[(a>>56)*Ql>>8 Le e=v Wv j=V1 Zp i==j||i-1==j)Yc Yq Xh=e H1&&(a>>40&3)?Yq(e Vq:Yq(a>>42&1)Zp Xh?Wz(v,i-(i>j))>8:Wz(u,j-(i<=j))>8)Yc Zc x=i==N?N:Ub],y=!j?N:Z2[j-1];ll q=Yz[j]C5[i],p=Y7[j]-Y7[i]Vg P=Xj*Z1*p,Q=Xj*Z1*q;Zc Js=Zc(a>>43&7)<coalP?(Xh?Uj[v]:U5[u]):1+Jo(a>>50)*nShift)>>14)Xa mn=i<j?(Xh?j+1:0):j+1,mx=i<j?(Xh?N:i-1):i-C9(mn>mx)Yc By=Xh?Y5 mx,j+Js):Xf mn,i-Js);Zj l=Zm[Wr,h=Zm[u][x]+Zm[y][v];Vi Vf=Ts;Zb th=1/Up,Zz=B3 kept=-1;Hu<multiK;t Jn w=k+(Xh?t:-t)Zp w>mx||w<mn)w=Xh?mn+t-1:mx-t+C9(w<mn||w>mx)Xg Zc o=w?Z2[w-1]:N,d=w<N?Z2[w]:N;Zj ge=l+Zm[y][d]+Zm[o][x],Tc=h+Zm[o][d]Xa dg=Zc(ge&Xy-Zc(Tc&Xy,dr=Zc(ge T5-Zc(Tc T5 Vg Ws=coins[b&4095]*th;Zb z=slack+dg*Vf-dr*2e-6-(Yz[w]C5 H5*P+(Y7[w]-Y7 H5*Q+Ws;if(z>Zz){Zz=z;Wj=Ws;kept=w;m.dGi=dg;m.dEi=dr;Xg}b>>=12;X4 kept<0)Yc k=kept;V2=Y5{i,j,k});Vz=Xf{i,j,k})-1;Qk=i+j+k-V2-Vz-1;Lc=(Yz[k]C5 H5*p-(Y7[k]-Y7 H5*q;Yr}Vh maxBlock,extendC;Jl lift(Yh,Zn&w,Zb Ws,Um,RNG&r Xe=J2;Yq Xx=b-a<c-b;if(Y5 b-a,c-b)>4||c-a<3)Yc Zu keep[8]={};Z4&Qs=Xx?L6:L5;Z4 add=Ve v H4*p=&Qs[Lh*v]Yy z=0;z<Lh;z++)keep[z]|=p[z];}Xa l=Xx?b:a,h=Xx?c:b;V9=Xx?a:b;k<(Xx?b:c);k++)add(Xu)Xa p Z3,t Z3,n=0,f=0;Yq spread=extendC&&X6(16)<extendC;Zc Jf=-1;Za d=0;d<h-l;d Jn k=Xx?l+d:h-d-1,x=Xu;Yq force=keep[x>>6]>>(x&63)&1 Zp!force&&spread&&k==Jf){force=Ko add(x)Bz force Y0 n>=maxBlock)Yc t[n++]=x;if(spread&&((Xx?Uj[x]:U5[x])>1))Jf=k+(Xx?1:-1)Lb p[a+f++]=x;X4!n||!f)Yc if(Xx){Bj(Lu+a,Lu+b,p+a+f);Bj(t,t+n,p+c-n)Lb{Te(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Bj(Lu+b,Lu+c,p+a+n)Wv dg=0,de=0,Vv=-w.Uq(m),u=Vp(a-1),v=u;ll po
=Yz[a],dc Qn i=a;i<=c;i Jn x=i==c?Vp(c):p[i],y=Vp(i);Zj j=sr(u,x),k=sr(v,y);dg+=Zc(j&Vd-Zc(k&Vd;de+=Zc(j Vq-Zc(k Vq;u=x;v=y;if(i==c)Xg Zc d=Wz(x,i)Zp d>8)Yc Vv+=d*w.Vt[x];dc+=(po-Yz[Yg[x]])*L4[x];po+=O[x]Bz Hi+dc>B||dg*.001*Z5-de*2e-6-Z1*dc*Xj+Ws<=Zv*Vv)Yc Bj(p+a,p+c,Lu+a);s.W6(a,c-1);Hi+=dc;s.Gi+=dg;s.Ei+=de;s.H3;w.Td(s,m,Vv);Yr}Vc Bn[65536],therm,baseNoise;Vh lenG,keepG;Jl heatBath(Lf,Zb Up,Um,Zb&Wj Yb a=(Qu&&X6(4)==0)?(Cq%N:X6(N)Xa U3=Y5 N-a,X6(16)<keepG?Uj[Z2[a]]:1+X6(lenG))Xa b=a+U3,Wg[b-1],lo0=0,hi0=N-U3;Za i=a;i<b;i++Jm=Ub];lo0=Xf lo0,Hm-i+a);hi0=Y5 hi0,Q2-i+a)Yy v:V4[u]T4 V1<a)lo0=Xf lo0,V1+1)Yy U1)if(V1>=b)hi0=Y5 hi0,V1-U3)Bz lo0>hi0)Yc Zc l=Vp(a-1),h=Vp(b);Z4 Xl=J4){Zj z=sr(i,j);Zd Zc(z&Vd*Ts-Zc(z Vq*2.e-6;}Vg Q9=Z1*Xj*(Qe),beta0=Z1*Xj*(W4)Vg c0=Xl(l,x)+Xl(y,h)-Xl(l,h)-Q9*Yz[a]+beta0*Y7[a];Zr Vo=Q3 Vm;Zb T=therm/Up,ss=B3 Wo=-1;Zb Zz=c0+T*baseNoise*Bn[Q3 Vm]-Y5 2.e-3,Zv*8)Yy k=lo0;k<=hi0+U3;k++Y0(k>=a&&k<=b)||(k<a?k:k-U3)<lo0||(k<a?k:k-U3)>hi0 Xb i=Vp(k-1),j=Vp(k)Vg z=Xl(i,x)+Xl(y,j)-Xl(i,j)-Q9*Yz[k]+beta0*Y7[k]Vg nx=Bn[(Vo+k)Vm]*T;if(z+nx>Zz)Zz=z+nx,Wo=k,ss=nx;X4 Wo<0)Yc V2=Y5 a,Wo);Vz=Xf b,Wo)-1;Qk=Wo<a?a:b;Qm;Wj=Xf 0.,ss);Yr}Vh invK,invQ Z3[12],nr Z3;Yd Us{Ya v Jn n=Tq Qf[12];Ye{if(Y9[Wr<-1e6 Ue x=Y9[Wr-Q9*res[u]Xa t=Y5 11,n)Zp n==12&&x<=Qf[11])Zf Y3 t&&x>Qf[Pf)Qf[t]=Qf[Pf,invQ[v][t]=invQ[v][Pf,t--;Qf[t]=x;invQ[v][t]=u;n=Y5 12,n+1);}nr[v]=n;}}Vh layers;Vc Tf,Jw,recovery;Vc weightR,limitR,pruneR,Kl;Ze array<ll,3>oldKey[24];Vh Ux;Vh tick,Bo;Vc caution;Vh dead B0;Vh nextK,stepK;Z6 Ys turn(Ky,Zh Uo&m,Zc Xz Y0 w.U7){Vn;Zd Wv*Pm(t,p,Y8*x)Qz,T7;Qr(p+y,Cf+y,p,Y8*x);Qr(p,t,Y8*y)Wv was=w.X1;w.X1+=Xz;Zc Xv=was?Ld[V2]:0;ll o=Yz[V2],r=Y7[V2]Yy k=V2;k<=Vz;k Jn v=Xu;Z4&z=data0[v];V1=k;Yz[W1=o+=z.o;Y7[W1=r+=z.p;Zc l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.Y9[k]=w.Vt[v];w.D[k]=b*La,Xf l,h));Ld[W1=Xv+=w.D[k]Bz w.X1 Y0!was)fill(Ld+1,Ld+V2+1,0)Zp!was)fill(Ld+Vz+2,Ld+N+1,Xv);Vj Xz)V9=Vz+2;k<=N;k++)Ld[k]+=Xz;}s.W5;}Jl Tg;Jl Ln(Ky,Zh Uo&m,Zb room,Um,Zc Uw Y0 Uw==Ux)Tg=Zq Zc Tc=w.Uq(m);oldKey[Uw]={Hi,s.Gi,s.Ei};Z4 no=[]Wq{Yc}Xa v=w.Vv(s,m,Tc,no)Zp v==w.Vs)Yc room-=v*Zv;if(Uw==Ux H4 fee=J4 Yb x=Vp(i),y=Vp(j)Zp x<0||y<0)Zd 0. Cb Th=Xf{fee(V2-1,Qk),fee(Vz,V2),fee(Qk-1,J2)})Vg held=Zv*La,v)Zp room+Y5 held,.38*Kl)+Xf Th,0.)<-(.11*Kl+.6*Jw))Yc}turn(s,w,m,v)Xa cuts[3]={V2,V2+J2-Qk,J2}Xa g=-1;Zb low=1e5;V9:cuts)if(k&&k<N Yb x=Z2[Pe,y=Xu Qq Vg z=Qp-.002*((e T5*.001)-res[x]-Lj[y]Zp z<low)g=k,low=z;X4 g>0 Jm=Z2[g-1],v=Z2[g]Xa limit=Y5 Q8[u],stepK)Xa n=Y5 invK,nr[v])Vg Zz=Uw?-Jw:0.,remain=Tq Bp=Uw?-Jw-limitR*Kl:0.;Zb ceiling=Uw?pruneR*Kl:0.;Uo more,C0;Zc arg1=N,arg2=N;Zh Yq branch=Uw&&!Tg;Zb Xs=Zz,Th=0.;Zc Jx=limit+n;Zc trials=Jx?nextK:B3 z0=0,U3=1;Zc a0=Z2[g-1],b0=Z2[g];Zj Tc=Zm[a0][b0]Yy t=0;t<trials;t+=2 Yb z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;Zc i=g,j=g;if(z<limit)j=Yg[Bi[u*24+z]Vm];Y1 i=Yg[invQ[v][z-limit]]+1;Zc Js=U3 Zp++z0==Jx)z0=0,++U3;if(i==j||i==j+1 Xb a=Y5 i,j),b=Xf i,j)Xa xi=i==g?a0:Pg,yi=i==g?b0:i==N?N:Ub],xj=j==g?a0:j?Z2[j-1]:N,yj=j==g?b0:Z2[j];Zj one=Zm[xi][yj],two=Tc+(i==g?Zm[xj][yj]:Zm[xi][yi]);ll po=Yz[i],pp=Y7[i],O2=Yz[j]-po,P2=Y7[j]-pp;Zc k0=i>j?Xf a+1,b-Js):La,a-Js),k1=i>j?Y5 b-1,a+Js):Y5 N,b+Js)Xa ends=2+(Uw&&Js==1&&t<10?4:0)Yy Xh=0;Xh<ends;Xh Jn k=Xh?k1:k0;if(Xh>=2 Yb z=(Xh-2)/2;if(Xh&1 Y0 yi==N||z>=nr[yi])Zf k=Yg[invQ[yi][z]]+1 Lb{if(xj==N||z>=Q8[xj])Zf k=Yg[Bi[24*xj+z]Vm]Bz k==k0||k==k1||(i>j)!=(a<k&&k<b))Zf}if(k==a||k==b)Zf Uo h;Zc L=h.a=Y5
a,k),D=Xf b,k),C=h.b=a+b+k-L-D;h.c=D-C9(L==V2&&D-1==Vz&&C==cuts[1]Tu!w.U7&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8)Xb xk=k?Z2[Pe:N,yk=k<N?Xu:N;Zj A=one+Zm[xj][yk]+Zm[xk][yi],Z=two+Zm[xk][yk];h.dGi=Zc(A&Xy-Zc(Z&Xy;h.dEi=Zc(A T5-Zc(Z T5;h.dC=(Yz[k]-po)*P2-(Y7[k]-pp)*O2;Zb rem=room+h.dGi*.001*Z5-.000002*h.dEi-h.dC*Z1*Xj;Zc d=w.Uq(h)Zp rem+Zv*d<=Bp Xb p=w.Vv(s,h,d,Ve z){Zd rem<=Zv*z+Bp;}H9 p==w.Vs||rem<=Zv*p+Bp Ue Km=room+deltaF(s,h,1,Z1)Vg K7=Km-Zv*p;if(K7<=Bp)Zf array<ll,3>Ud{Hi+h.dC,s.Gi+h.dGi,s.Ei+h.dEi}Xa ix=Uw;Y3 ix<=Ux&&oldKey[ix]!=Ud)ix++Zp ix<=Ux Tu K7>0 Y0!Xm(s,h))Zf turn(s,w,h,p);Yr}{Z4 weak=Ve x,Zc y Y0 x==N||y==N)Zd 0.;Zb q=T9 Qq;Zd q-Qp+.002*((e T5*.001);}Vg opt=Xf{weak(xi,yj),weak(xj,yk),weak(xk,yi)});K7+=Y5 ceiling,weightR*opt)Zp K7<=H6 Xb x=Z2[L],y=Z2[D-1]Zp tick-dead[x][y]<Bo)K7-=caution*Kl;if(K7<=H6||!Xm(s,h)Tu K7>Zz Y0 branch)C0=more,Xs=Zz,Th=remain;Zz=K7;more=h;remain=Km;arg1=x;arg2=y;}Vj h.a!=more.a||h.b!=more.b||h.c!=more.c){C0=h;Xs=K7;Th=Km;}Bp=Xf Bp,H6-ceiling);}}X4 more.b Y0 Ln(s,w,more,remain,Lv,Uw-1))Yr dead[arg1][arg2]=tick;if(C0.b&&!Tg){Tg=Ko if(Ln(s,w,C0,Th,Lv,Uw-1))Yr}}}Uo inv;inv.a=V2;inv.c=Vz;inv.b=cuts[1];inv.dC=-Lc;inv.dGi=-m.dGi;inv.dEi=-m.dEi;turn(s,w,inv,-v);Yc}Yn Survival{Zc H7=0,n Z3,Xd Z3;Ys Td(Yu){++H7 Qd Jm=Xu,v=Vp(k+1)Zp n[u]&&Xd[u]==v)n[u]++;Y1 n[u]=1,Xd[u]=v;}}Zb strength Yv Kh n[a]&&Xd[a]==b?Y5 1.,Zb(n[a])/Xf H7,1)):0.;}}U9;Yn Trellis{using U64=Zu;Ze V5 M=3841,H=8192,K=12288,J=4096;Yn Arc{Ka v,Jf;C8 Front{Zc tail,Yp;Zb score;C8 Set{U64 Ud;Zc head;ll Wa;U64 sig;C8 Map{Set Wt[M+1]Xa Yt=B3 Qs[H]={};X2 Wu[4][J],Yp[4][M+1];Ys Wd){Yt=0;memset(Qs,0,sizeof(Qs));memset(Wu,0,sizeof Wu)Wv slot(U64 x){Zr g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Y3 Qs[g]&&Wt[Qs[g]].Ud!=x)g=(g+1)&(H-1);Zd g Wv add(U64 x,U64 sig=0 Yb&i=Qs[slot(x)]Zp!i){i=++Yt;Wt[i]={x,-1,0,sig}Yy Hr<4;b++H4&w=Wu[b][(sig>>(b*12))&(J-1)];Yp[b][i]=w;w=i;}}Zd i;}}tables[2];Front line[2][K];Arc choice Z3[K];X2 p[M]Z3;U64 Ud[512],Q5[M],tag Z3,K8[M]Xa n=B3 Bq=3840;Zb Xv=0.283,Yp=Xv;Trellis(){RNG r(93979)Yy z=0;z<512;z++){Ud[z]=(Q3&~511ull)|z;if(z<505)tag[z]=Q3&~(U64(J-1)<<((z&3)*12));}}Ys save(Yu,Zb Va Y0 Va<Yp||n>=Bq||n>=M-1)Zd;copy_n(J3,N,p[n++]);Yp+=(.985-Xv)/Bq;}Ys solve(Zk,Zb Ti,Zc Wb=0,Zb Z1=1.){copy_n(J3,N,p[n])Xa r=n+1-Wb;Ur(Q5,r,0);Ur(K8,r,0);Map*x=tables,*y=tables+1;Front*u=line[0],*v=line[1];x->Wd);x->Wt[x->add(0)].head=0;u[0]={N,-1,0}Vg Wk=Ts;Zb Zz=Wh;Zc end=-1,idx=-1;Zb Wj=0;Z4 w=[&]Yv{Zj h=Zm[Lw;Zd(h&Xy*Wk-(h Q0}Xa by[M]Qd Pl y->Wd)B7<r;j Jn v=p[j+Wb][k];Q5[j]^=Ud[v];K8[j]^=tag[v];by[j]=y->add(Q5[j],K8[j])Wv q=B3 ref=Xu,Jb=k?Z2[Pe:N;Wj+=w(Jb,ref)C5[k]*L4[ref]*Xj*Z1;Za h=1;h<=x->Yt;h++){Set&Je=x->Wt[h]Zp Je.head<0)Zf Za Hr<4;b++)Za t=y->Wu[b][(Je.sig>>(12*b))&(J-1)];t;t=y->Yp[b][t]){U64 Xz=Je.Ud^y->Wt[t].Ud;Zc z=Xz&511 Zp(z&3)!=b||z>=N||Xz!=Ud[z]||lo[z]>k||hi[z]<k Ue Km=-1e30;Zc arg Qn i=Je.head;i>=0;i=u[i].Yp Wp f=u[i].score+w(u[i].tail,z)Zp f>Km)Km=f,arg=i;}Km-=Je.Wa*L4[z]*Xj*Z1;Set&to=y->Wt[t];to.Wa=Je.Wa+O[z]Zp q>=K)Zf choice[k][q]={(Ka)z,(Ka)arg};v[q]={z,to.head,Km};to.head=q;if(t==by[r-1]Yb Xd=k+1<N?Z2[W1:N;Zb f=Km-Wj+w(z,Xd)-w(ref,Xd)Zp f>Zz)Zz=f,end=k,idx=q;}++q;}X4!q)Xg Qg(Ki;Qg(x,y)Bz end<0)Zd;Z4 ans=Z2;V9=end;k>=0;k--H4 a=choice[k][idx];idx=a.Jf;ans[k]=a.v;X4 X0(ans)&&scoreF(ans)>s.F()+Wh Y0 fullCost(ans)<=B)s.Wd ans),Yi Vj Z1<2.5&&Zw<Ti)solve(s,Ti,Wb,Z1==1.?1.5:2.5);}}};Ze Trellis net;Yn Flow{Zu known Z3[8]={};X2 Jf Z3={},Lk Z3={}Xa periods
=Tq turn=1.,nov=1.,response=1.,switched=-1.;Ys observe(Yu,Zb Xn Yb dif=0,add=0,dist=0 Qd Jm=Xu,v=k==H2?N:Z2[W1;Zu&Qs=known[u][v/64],h=Qa(v&63);dif+=v!=Jf[u];add+=!(Qs&h);Qs|=h;dist+=Y5 12,abs(Lk[u]-k));Lk[u]=k;Jf[u]=v;X4++periods==1)Zd;Zb z=dif+.03*N;turn+=.2*Cj(dif)/N-turn);nov+=.2*(add/z-nov)Vg movement=V6 dist/(9.*z)-(1.23-.46*Xn),-.55,.55);response=exp(0.5625*movement)Vg detect=nov;if(switched<0&&Xn<Tf&&Xn>=.18&&detect<0.07){switched=Xn;Tf=Xn;}}}K1;Yn Pivot{Zc mode=1,extent=12,outer=5;Zc every=2048,Cy=5;Zb heat=.35,Xv=.28;Yn Option{ll Y6;Zb Ud;Zc cut,K7,risk,Xz;C8 List{Option a[16]Xa n,edge;Ys put(Option q Yb j=n++;Y3 j&&a[j-1].Ud<q.Ud)a[j]=a[j-1],--j;a[j]=q;}C8 Pick{Uo m;Zc mid=0,Xz=Tq Xl=0,Ud=0;};Vc jitter(Zb amp,Zr Cx,Zc u,W2 amp*Bn[((Cx^Zr(u*509+v))*0x9e3779b9u)H1];}Yq choose(Yu,Zh Zn&w,Zc h,Um,Zb Ws,Zb scatter,Zr Cx,Pick&ans){List X9[41],Xx[41]Xa sizes[2]={};Vi Wk=Ts;Zh Yq clean=Bb+s.G>=1.;Ua f=Z2[h-1],t=Z2[h];Zr Ja=Zm[f][t]Yy Xh=0;Xh<2;Xh Jn n=Xh?N-h:h;Z4 groups=Xh?Xx:X9;Za Jg=0;Jg<=Y5 n-1,extent);Jg Jn i=Xh?h+Jg:h-Jg;Zc u=Xh?Ub]:Pg Zp Wz(u,h-1+Xh)>8||(!Jg&&mode==2))Zf Z4&q=groups[sizes[Xh]];q.n=0;q.edge=u Zp!Jg)q.put({0,0,h,0,0,0});Y1 Za U3=1;U3<=Y5 n-Jg,outer);U3 Jn c=Xh?i+U3:i-U3;Uo m;V2=Xh?h:c;Qk=i;Vz=(Xh?c:h)-1 Zp!Xm(Ut)Xg Zc Xz=w.Vv(s,m,w.Uq(m),[]Wq{Yc}H9 Xz==w.Vs Xb p=c?Z2[c-1]:N,d=c<N?Z2[c]:N;Zr Tc=Zm[p][d]+Zm[Pg][Ub]];Zr Ll=Xh?Zm[p][t]+Zm[Pg][d]:Zm[p][Ub]]+Zm[f][d]Xa g=Zc(Ll&Xy-Zc(Tc&Xy,r=Zc(Ll T5-Zc(Tc T5;ll money=(Yz[J2]C5 H5*(Y7[i]-Y7[V2])-(Y7[J2]-Y7 H5*(Yz[i]C5[V2]);q.put({money,g*Wk-r*.000002-money*Z1*Xj-Xz*Zv,c,g,r,Xz})Bz q.n)++sizes[Xh];}}Za Uc<sizes[0];a++)Za Hr<sizes[1];b++H4&x=X9[a];Z4&y=Xx[b]Xa u=x.edge,v=y.edge Zp(u==f&&v==t)||(mode==3&&u!=f&&v!=t))Zf Zr e=Zm[Wr Xa g=Zc(e&Xy-Zc(Ja&Xy,r=Zc(e T5-Zc(Ja T5 Vg C1=g*Wk-r*.000002+Ws;Zb noise=jitter(scatter,Cx,Ki Vg Q4-1.e-12;Z7<x.n;i++H4&l=x.a[i]Zp clean&&l.Ud+y.a[0].Ud<cutoff)Xg Xq<y.n;j++H4&z=y.a[j]Zp clean&&l.Ud+z.Ud<cutoff)Xg Uo m;V2=l.cut;Vz=z.cut-1;Qk=Kp+1;m.j=V1;m.dGi=g+l.K7+z.K7;m.dEi=r+l.risk+z.risk;Lc=l.Y6+z.Y6;Zc Xz=l.Xz+z.Xz;Zb d=Wf,1,Z1)-Zv*Xz;if(d+Ws<=0 Ue X1=d+Ws+noise;if(X1>ans.Ud)ans={m,h,Xz,d,X1},Q4-1.e-12;}}}Zd ans.mid!=0;Ci apply(Ky,Zh Pick&ans H4&m=ans.m;Zc h=ans.mid;Z4 b=Lu Zp Qk<h)rotate(b+V2,b+Qk,b+h)Zp m.j>h)rotate(b+h,b+m.j,b+J2);T8 s.W5;w.Td(s,m,ans.Xz);}Yq drive(Ky,RNG&r,Zb Up,Um Yb h=1+X6(H2)Zp Qu&&X6(8)<Cy)h=Y5 H2,Cq;Pick a;Zr Cx=Q3 Zp!choose(s,w,h,Lv,coins[Cx&4095]/Up,heat/Up,Cx,a))Yc apply(s,w,a)Zp!w.X1)Yi Yr}};Yd refreshValues(Yu){Za Uc<N;++a){B6=-1e9;Za c:X3[a])B6=Xf B6,sv(a,c)*Z5 Uu(a,c)-Tb*Lj[c]);}Ci mirror(Ky,Zr Zs){Bd=!Bd;Qg(O,L4);Qg(V4,K0);Qg(L5,L6);Te(topo.Yl,topo.Qj);Vk Yb l=lo[i];lo[i]=H2-hi[i];hi[i]=H2-l;Cc};Qg(res[i],Lj H5;xc[i]=0;Xq<i;j++){Qg(SR[i*N+j],SR[j*N+i]);Qg(Lm[W3,Lm[j]H5;Qg(tax[W3,tax[j]H5;Qg(Y9[W3,Y9[j]H5;Qg(dead[W3,dead[j]H5;}}Hu<Ql;t Jn a Z3;Ur(a,N,-1);Yf Yb Q1[t]Zp v>=0)a[v]=u;}Ye Y2.Yp[u][t]=a[u];}Y2.B4;Z4 flip=[&](Zo&x){Te(x.p.Yl,x.p.Qj);x.W6(0,H2);};Qg(Uj,U5)Zp U9.H7){Survival tmp{};tmp.H7=U9.H7;Ur(tmp.Xd,N,-1)V8 a Jn b=U9.Xd[a]Zp b>=0)tmp.Xd[b]=a,tmp.n[b]=U9.n[a];}U9=tmp;X4 K1.periods Yb Tc Z3;Ur(Tc,N,N)V8 a++){Tc[K1.Jf[a]]=a;K1.Lk[a]=H2-K1.Lk[a];}copy_n(Tc,N,K1.Jf)V8 a++){K1.known[a][N/64]&=~(Qa(N%64))Yy Hr<a;b++H4&x=K1.known[a][b/64];Z4&y=K1.known[b][a/64]Zp((x>>(b%64))^(y>>(a%64)))&1)x^=Qa(b%64),y^=Qa(a%64);}}}flip(s);flip(K6);w.Wd s)Qd)Ld[W1=Ld[k]+w.D[k];Z7<Hj;i++)Te(net.p[i],net.p[i]+N)Xa lower Z3,upper
Z3;Yf Yb a=Hm,b=Q2 Yy v:V4[u])a=Xf a,V1+1)Yy U1)b=Y5 b,V1-1);lower[u]=a;upper[u]=b;}Vi local=.47,dis=.65,Y6=.72;Ye V7(Y9[Wr>-100. Yb i=Kp,j=V1;Z4 penalty=Ve a,By,Zc d Yb Wo=k-(d<k)Vg charge=Zb((Yz[k]C5[d])*L4[a]-(Y7[k]-Y7[d])*O[a])*Xj;Zc Js=La,Xf lower[a]-Wo,Wo-upper[a]));Zd Y6*V6 charge,-.4*Kl,2.*Kl)+dis*Kl*Y5 1.,.24*Js);}Vg fee=Y5 penalty(u,j,i),penalty(v,Ls,j));Y9[Wr=sv(Ki*Z5-Jp(Ki-.075*Tr-local*(fee+Kl*.55*abs(i-j)/N);}Jt;J6;}Jl threadRoute(Ky,RNG&r,Um,Zb Up){V5 K=5,H=1<<K;Zc U3=Y5 N,16+X6(48)),l=X6(N-U3+1),h=l+U3;Zc flag Z3={},free[K],Ja Z3,n=0,req Z3={},Wo Z3={}B7<K;j++Wp Jh=-1e30;Zc id=-1;Hu<10;t Jn i=l+X6(U3),v=Ub]Zp flag[v]Xb x=Vp(i-1),y Ph Vg z=(sv(x,y)-sv(x,v)-sv(v,y))*Z5-.002*(rv(x,y)-rv(x,v)-rv(v,y));z+=coins[Q3&4095]*Kl*.39;if(z>Jh)Jh=z,id=v;X4 id<0)Yc flag[id]=1<<j;free[j]=id;}ll T2[H]={}Yy m=1;m<H;m++)T2[m]=T2[m&(m-1)]+O[free[Vu(m)]]Yy i=l;i<h;i Jn v=Ub]Yy Tv(Kp>=l){req[v]|=flag[u]Zp!flag[u])Wo[v]=Xf Wo[v],Wo[u])Bz!flag[v])Ja[n++]=v,Wo[v]=n;}Vc dp Z3[H][K+1];Ze char who Z3[H][K+1];Z7<=n;i++)Za m=0;m<H;m++)Ur(dp[i][m],K+1,-1e20);dp[0][0][K]=0;ll C2=0;Z4 edge=[&]Yv{Zd Hs-Jp(We;}Vg Zz=-1e19;Zc Xd=-1;Z7<=n;i++Jm=i?Ja[i-1]:Vp(l-1)Yy m=0;m<H;m Jn k=l+i+Qw(m)B7<=K;j++Wp f=dp[i][m][j]Zp f<-1e18 Xb x=j==K?u:free[j]Zp k==h){f+=edge(x,Vp(h)H9 f>Zz)Zz=f,Xd=j;Zf}Hu<=K;t++Y0 t==K?i==n:m&(1<<t)Xb v=t==K?Ja[i]:free[t]Zp(req[v]&~m)||(t<K&&i<Wo[v])Xb z=w.Y4(v,k)Zp z>8 Ue g=f+edge(x,v)-(C2+T2[m])*V0*Xj*Z1-z*w.Vt[v]*Zv;Zc a=i+(t==K),b=m|flag[v]Zp g>dp[Lw[t])dp[Lw[t]=g,who[Lw[t]=j;}}X4 i<n)C2+=O[Ja[i]]Bz Xd<0)Yc Zo q=s;Zc Xz Qn i=n,m=H-1,k=h;k>l;Yb j=who[i][m][Xd],v=Xd==K?Ja[--i]:free[Xd];q.p[--k]=v;m^=flag[v];Xd=j;Xz+=w.Y4(v,k)*w.Vt[v]-w.D[k]Bz q.p==Z2)Yc q.Wd q.p)Zp q.Y6>B||q.F()-s.F()-(Z1-1)*(q.Y6-Hi)*Xj-Xz*Zv+coins[Q3&4095]/Up<=0)Yc s=move(q);w.Wd s);Vk)Ld[Ls]=Ld[i]+w.D[i];w.X1=Ld[N]Zp!w.X1)Yi Yr}Yn Drift{Ka lag[32]Z3;Zc at=Tq ema=-1;Zb observe(Yu,Zc n,Zb goal,Zc Ks,Zb Tj,Zb Q9 Yb different=0,index=at++%n;Vk Jm=Ub],v Ph;different+=lag[index][u]!=v;lag[index][u]=v;X4 at<=n)Zd 1.;Zb Br=(different+.05*N)/(Ks+.05*N)Vg ref=(N*(1.-exp(-Tj*8192*n*.46/N))+.05*N)/(goal+.05*N)Vg rel=V6 Br/ref,.35,2.5)Zp ema<0)ema=rel;ema+=.17*(rel-ema);Zd pow(ema,Q9);}}drift;Yd anneal(Zk,X5,Lp,Zb heat=Ui,Zb mu0=Bc Y0 heat>.5&&N>=50)K5(Qo+s.G));Vi curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;Ua mode=1,Yx=4,Cy=6;Vi factor=2.09,initprice=0.71,pEnd=0.747;scan=2;term=.6;Zb qq=1./L9;Jv=29000/(qq*100+.002);U2){xc[i]=0;Xq<N;++j)Lm[W3=Zc(Jv*(qq*sv(i,j)-Jp(i,j)));}Jv*=Xj;Vi live=0.874,kept=1.4,rho=.27,K3=.05;Zb ema=-1;Zc hist Z3;Vk)hist[Ub]]Ph;Ua chance=8,GRate=256;therm=1.18;baseNoise=1;lenG=7;keepG=5;if(N>=50)for(Zb&d:Bn Wp u=(Zt(1048576)+.5)/1048576.;d=-log(-log(u));}weightR=.9;limitR=.5;pruneR=.7;Kl=Un;layers=7;recovery=2.18;nextK=30;stepK=5;Tf=.34;Vi grantW=0.76,gateW=1,radiusW=1.5;Ua freq=8;caution=.6;Bo=17;Vi lose=2.52;invK=stepK;if(invK&&N>=50)Us Vg Xn=0;Vi ramp=lose*1.875,pivot=.018;Ua liftR=7;maxBlock=4;extendC=6;multiK=4;nShift=GAP;Z7<4096;i++)coins[i]=-log((i+.5)/4096.);rare=13;activeP=4;oldP=4;GAP=6;coalP=5;conf=1.5;Jb=.06;rent=.05;Zh Yq adapt=N>=20,Xo=heat>0.5;if(Xo){Ql=Y2.slot=0;Ur(Uj,N,1);Ur(U5,N,1);}Zb Vf=0.001+38.0*Y5 0.01,Z5)Vg T0=adapt?Vf*(Xo?0.38:0.135):heat*Cz(s,X8,1)Vg Tend=adapt?Vf*0.055:T0*1e-4;Zb Up=Ui/T0,adj=Bc;long Xd=Tq Xv=Zw,invDur=Ui/Xf 1e-9,Z0-Xv);Yi long Vw=0,Vb=0;Zn Qh;Zo peak;Zb Jh=-Z9;Zc arcs=0 Zi Zh Z4&Qs:K0)arcs+=Zc(Qs Yk);Zh Zr
Zs=N<50?0u:(4*arcs<N?6:13);Ua fq=15-mode;if(Zs)initQ(Zs);Yq H8=Hk&&Hi<=B;if(H8){Ur(Qh.Vt,N,4);Qh.Wd s);Qh.U7=Ko Ye if(Hm||Q2!=H2)Qh.U7=Zq}Zb control=Ui;Zc Wl=0;Vi extra=(Hk)?initialExtraPrice(s):Bc;Zb Zv=Bc,Z1=Ui;Z4 Tk=[&](){H8=false Zp!W0)Zd;Z4 p=Q6(Z2)Zp X0(p)&&Uv<=B)s.Wd p);Y1 s=K6;W0=0;Yi}Vg Jy=.625;Zb Tl=.45;Zb wave=.34,wake=B3 pairA Z3,pairB Z3,paid Z3,np=0;Z4 clearWave=[&](Y0!Jd)Zd;Z7<np;i Jn a=pairA[i],b=pairB[i];SR[a*N+b]-=Zr(paid H5<<17;Zm[Lw-=Zr(paid H5<<19;}Jd=Zq np=0;L3.H3 Zp!W0)Yi};constexpr Zb sens=.92,goalTune=1.1,startLag=.28;V5 tau=15;Ze Pivot dual;RNG pivotRng(X8.s^0xabb195c18ULL)Zi;;Vb++Y0(Vb&255)==0 Wp t=Zw;tick=1+Bo+Zc(Vb>>10)L2*invDur;Xn=Va;if(Jd&&(Va>=wake||Va>=Tl||Va>=Jy||Va>=.965))clearWave(H9 H8&&!Jd&&Va>=wave&&Va<.925&&Va+.01<Tl&&Va+.009<Jy){wave=Va+.036;wake=Va+.007;Zc amount=V6 Zc(1.8e6/Up),60,520)Yy k=1;k<N;k Jn a=Z2[Pe,b=Xu Zp Bk[a]<8||pivotRng.range(10)Ue Cv=res[a]+Lj[b]-Hs+Jp(We Zp Cv<-.55*Kl)Zf pairA[np]=a;pairB[np]=b;paid[np++]=amount;SR[a*N+b]+=Zr(amount)<<17;Zm[Lw+=Zr(amount)<<19;}Jd=Ko L3.H3;X4 H8&&Va>=Tl&&Va<.956&&!Ht){Tl+=.25;mirror(s,Qh,Zs);Jh=-1e20;Z4 invert=[](Z4 Qs Yb Jf Z3;Ur(Jf,N,-1);Vk)if(Qs[i]>=0)Jf[Qs[i]]=i;copy_n(Jf,N,Qs);};invert(hist);Yj<Y5 tau,drift.at);k++)invert(drift.lag[k])Bz H8&&Va>.45&&!Ht)Vw+=threadRoute(s,Qh,X8,Lv,Up)Zp H8&&dual.mode&&Va>=dual.Xv&&Va<.982&&!(Vb&(dual.every-1))&&dual.drive(s,Qh,pivotRng,Up,Lv))++Vw;if(Hk&&Va>=.08+U9.H7*.15)U9.Td(s)Zp Hk&&!Ht)K1.observe(s,Va)Zp Hk Y0!Hj&&Va>=net.Yp){K5(Z5);Jt;}net.save(s,Va)Bz Hk&&Va>=Jy&&Va<.975&&!U0){Jy+=.085;Zo b=K6;Zb f=U6;net.solve(b,Z0,La,Hj-960)H9 U6>f+Wh&&U6-s.F()+Zv*W0>(Z1-1)*(K6.Y6-Hi)*Xj){s=K6;if(H8){W0=0;Qh.Wd s);}}X4 N>=20&&Ht==0 Y0!Vb||(Vb&Vd==0)J6;X4 Zs Y0 T6)updateCoalitions(s,X8)Zp Xo&&(Vb&4095)==0 Wp f=s.F(H9 f>Jh){peak=s;Jh=f;X4(Vb&Vd==0){Y2.save(peak);Jh=-Z9;}X4(Vb&511)==0 Jm=Jo Vb>>8)%N);rerank(s,u);rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,Zs);fillQ((u+1)%N,Zs)Bz Xo)Z1=Ui+initprice*extra*Xf Bc,Ui-Va/pEnd);Vj mu0>Bc)Z1=Ui+mu0*Xf Bc,Ui-1.2*Va)Bz H8 Wp u=Va/stopsoft;if(u>=Ui)Tk();Y1{if(Vb&&!W0)++Wl;if(Vb&&T6){control=V6 control*exp(.10*(CH*.18-Wl/32.0)),.04,4.0);Wl=0 Zp!Qh.U7&&(Vb Vm)==0)Qh.adjust(s);}Zv=Vf*.075*.25*control*pow(2.0/.075,u*u);}X4 adapt&&Vb&&T6 Wp rate=(Vw-Xd)/8192.0;Zb decay=Zs&&Xo?fade:0.01;Zb Tj=factor*(Zs?1.2:Ui)*(Xo?0.019:0.003)*pow(decay,Va*(1+curve*(1-Va))*cooldown)Xa changes=0;Vk Yb&h=hist[Ub]],v Ph;changes+=h!=v;h=v;}Zb goal=N*(1-exp(-kept*Tj*8192/N))Vg Br=changes/(goal+.02)Zp Hk){Br*=K1.response;if(Va>=startLag)Br*=goalTune*drift.observe(s,tau,goal,changes,Tj,sens)Bz ema<0)ema=Br;ema+=(Br-ema)*rho;Zb step=V6-K3*log(.025+live*ema+(1-live)*rate/(Tj+1e-6)),-.06,.06);adj=V6 adj+step,-1.8,Ui);Xd=Vw;}Up=Ui/(T0*pow(Tend/T0,Va)*exp(adj));}Jw=recovery/Up;Uo m;Zb Wj=-C9(Zs&&Vb%GRate==0 Y0!heatBath(J5,Up,Z1,H8?Zv:0,Wj))Zf}Vj Zs&&(X8.s>>60)<(Zr)mode Y0!((X8.s&7)?braid(J5,Yx,Cy):four(J5,Yx,Cy)))Zf}Vj Zs&&Jo X8.s>>60))<mode+fq Y0 Wq(X8.s>>48&15)<chance Y0!fan(J5,Up,Lv*Y5 10,W0),Wj))Zf}Vj!quick(J5))Zf}Vj!propose(J5,Zs)Ue d=Wf,1,Z1)Zp H8 Yb Tc=Qh.Uq(m)Vg Ws=H0;Z4 rescue=[&]Cj bump Y0 Xt||Xn<pivot)Zd;Zb grant=Ws*(lose+Xn*Xn*ramp)Zp Xn>=Tf+.01&&d+grant<=bump&&Jo X8.s>>34)&15)<freq Y0 d+grant+radiusW*Kl<=bump)Zd;Z4 Cv=[&]Yv{if(a<0||b>=N)Zd 0.;Zc Wg[b]Cb opt=Xf{Cv(V2-1,Qk),Cv(Vz,V2),Cv(Qk-1,J2)});grant=gateW*grant+grantW*opt;X4 d+grant>bump&&Xm(Ut){Yn Hit{Zr Ud;Zc when;Zb Ws;};Ze Hit table
[32768];Zr Ud=(Z2[V2]*509u+Z2[Qk])*509u+Z2[Vz];Ud=Ud*509u+Z2[Qk-1];Hit&e=table[(Ud*2654435761u)>>17]Zp e.Ud==Ud&&Vw-e.when<96&&Ws<e.Ws+.15/Up)Zd;Ux=Xn>=Tf?layers:C7(Ln(s,Qh,m,d+Ws,Lv,Ux)){++Vw Zp!W0)Yi}Y1 e={Ud,Zc(Vw),Ws};}}Zp d+Ws+Zv*Tc<=0){rescue(0);Zf}Z4 U8=Ve x){Zd d+Ws<=Zv*x;}Xa Xz=Qh.Vv(s,m,Tc,U8)Zp Xz==Zn::Vs||U8(Xz)Y0!Xt&&Xn>=pivot Yb z0=Z2[V2],z1=Z2[Qk]Xa pay=Qh.U7?0:Qh.Y9[V2]*Qh.Y4(z0,V2+J2-Qk)+Qh.Y9[Qk]*Qh.Y4(z1,V2);rescue(Zv*(pay-Tc));}Zf X4!(Xt==2?fourPrec(Ut:Xt?K4(Ut:Xm(Ut)Y0!Xt&&Zc(X8.s>>50&15)<liftR&&lift(s,m,Qh,Ws,Lv,X8)){Vw++Zp!W0)Yi}Zf X4!Xt)turn(s,Qh,m,Xz);Y1{Vn;Qh.Td(s,m,Xz);}}Y1{if(d<0&&d+(H0)<=0 Tu!Jc(Ut)Zf Vn;}Vw++Zp!W0&&(d>0||H8||Z1!=Ui)&&Hi<=B)Yi}clearWave();Tk();Yi Qu=0;}Ze uint16_t Kc B0;Vh Vl=0;Yd buildNetEdges(Y0!Hj){Vl=0;Zd;}U2)memset(Kc[i],0,sizeof(uint16_t)*N)Yy r=0;r<Hj;++r){Zh X2*Qs=net.p[r];Yj+1<Hn)Kc[Qs[k]][Qs[W1]++;}Vl=Hj;}Lo Kd Yv{if(a<0||b<0||a>=N||b>=N||!Vl)Zd Bc;Zd Y5 Ui,Zb(Kc[Lw)/Vl);}Yn Band{using U64=Zu;Yn Kn{U64 a,b;Kn operator&(Kn x)Kh{a&x.a,b&x.b};}Kn operator|(Kn x)Kh{a|x.a,b|x.b};}Ys mark(By){Pi|=Qa(k&63);}Ys del(By){Pi&=~(Qa(k&63))Wv Wu()Kh a?Xk(a):64+Xk(b)Wv pop(Y0 a Yb i=Xk(a);a&=a-1;Zd i Wv i=Xk(b)+64;b&=b-1;Zd i;}Yq has(By)Kh(Pi>>(k&63))&1 Wv Yt()Kh Bs(a)+Bs(b);}operator Yq()Kh a||b;}};Ze Kn Yw(Zc i){Zd{i<64?(Qa i)-1:Hf,i<=64?0ULL:(Qa(i-64))-1};}Ze V5 M=128,H=1<<16,W=1024,K=24;Yn Job{Zc at,to,early,late,Je,Xd,U3,Z0;ll o,p;Kn V4,pref;C8 Line{Kn rem,due;Zc tm,Xd;Zr hash;Zb Xl;C8 Ed{Zb raw,f;Zr code;Zc src;Ka Ke;C8 Back{Ka father,Ke;}Xa Yx=244,degree=15,Jx=112,cap=6;Zb W7=1.;Zb fee=0.188,noise=.044,alpha0=.24,disp=.12;Zc cutbin[W*(K+8)]Vg margin=.11,bins=126;Zb noise0[4096]Vg wobble=.1,mix=1.37,chance=0.81,grip=1;Zc brk Z3={}Xa tries=5,land=2;Zb breadth=1.04,capRange=.6,wide=1.4;Hq>select(B5 Yb n=Y5{N,126,Jx/2+Zt(Jx)}H9 Qc>=chance Yb Xv=Zt(N-n+1)Zp Zt(5)==0)Xv=Zt(2)?0:N-n;Ur(brk,N,1);Zd{Xv,Xv+n}Wv Yt=Y5 land,(n+10)/11)Vg K9=Un,C2 Z3,Km Z3;Zc Kt Z3,C1[2]Xa X9=N,Xx Qn i=1;i<N;i Jn a=Pg,b=Ub]Vg ev=Hs-Jp(We;C2[i]=(ev-grip*(res[a]+Lj[b]))/K9+mix*(Vl?Kd(We:U9.strength(We);Kt[i-1]=i;}C2[0]=.5;Zb g=1.e6;Zc Wu=Zt(N),Xs=Zt(N)Yy r=0;r<tries;r Jn i=1+Zt(H2),a=Pg Xa num=Y5 Q8[a],14)Zp!num Xb u=X3[a][Zt(num)]Xa j=Kp Zp!j||abs(j-i)<n/6||abs(j-i)>capRange*N Ue b=C2[i]+C2[j]+(res[a]+Lj[u]-sv(a,u)*Z5+Jp(a,u))/K9;if(b<g)Wu=i,Xs=j,g=b;}C1[0]=Wu;C1[1]=Xs;Zb fuzz=wobble*(.5+Qc)Vg w=wide*Y5 N,Xf n,Zc(n*(1+Qc))))Yy i=1;i<N;++i Yb d=N;Xq<Yt;j++)d=Y5 d,abs(i-C1[j]))Vg z=(d*Yt-.42*n)/w;Zb near=z;Km[i]=near+breadth*C2[i]-fuzz*Bn[X7 Vm];brk[i-1]=0;}J9(Kt,Kt+n-1,Kt+H2,[&]Yv{Zd Km[a]<Km[b];});Yj<n-1;k Jn i=Kt[k];X9=Y5 i,X9);Xx=Xf i,Xx);brk[i-1]=1;}X9=La,X9-1);Xx=Y5 N,Xx+1)Zp X9<n/6)X9=C7(N-Xx<n/6)Xx=N;Zd{X9,Xx}Wv Ha=0,tab[H]={},loc[H],own Z3,Ji[M],Uk;Zr Ud[M]Vg Xl[M][M],share[M],Jb[M],Wk,K9;ll po[M],pp[M]Xa pi[M];Job Ke[M];Ed Cw[W*(K+8)];Line Xw[W],after[W];Back route[M][W];Band(){RNG gen(212733)Zi Z4&x:Ud)x=gen.Yp();}Zb w Yv Zh{Zj e=Zm[Lw;Zd(e&Xy*Wk-(e Q0}Ys prepare(B5,Zc l,Zc r,Yq T3){K9=Un;Wk=Ts;Zc m=0;Ur(own,N,-1)Yy i=l;i<r;Yb j=Ls;Y3 j<r&&!brk[j-1])++j;Job&z=Ke[m++];z.at=i;z.to=j;i=j;}Uk=m;if(T3)Te(Ke,Ke+m);po[0]=pp[0]=pi[0]=0;Z7<m;i++H4&z=Ke[i]Xa a=z.at,b=z.to;Zc low=0,Jh=N;Wn Jm=Xu;own[u]=i;low=Xf low,Hm-k+a);Jh=Y5 Jh,Q2-k+a);}z.U3=b-a;z.early=T3?r-Jh-z.U3:low-l;z.late=T3?r-low-z.U3:Jh-l;z.o=W4;z.p=Qe Zp T3)Qg(z.o,z.p);z.Je=Z2[T3?b-1:a];z.Xd=Z2[T3?a:b-1];po[Ls]=po[i]+z.o;pp[Ls]=pp[i]+z.p;pi[Ls]=pi[i]+z.U3;Ji[i]=
i;}sort(Ji,Ji+m,J4){Zd Ke[i].late<Ke[j].late;});Z7<m;i++)Ke[Ji[i]].Z0=i;Zc Uq=l?Z2[l-1]:N,Yp=r<N?Z2[r]:N;Ke[m].Xd=T3?Yp:Uq;Ke[m].Je=T3?Uq:Yp;Z4 arc=[&]Yv{Zd T3?w(b,a):w(We;}Yy Uc<=m;a++Jm=Ke[a].Xd,b=a==m?0:a+1,v=Ke[b].Je;Zb z=arc(Ki;Jb[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(T3?Lj[u]-res[v]:res[u]-Lj[v]))+alpha0*(T3?Lj[u]:res[u]));}Z7<=m;i++){Job&d=Ke[i];d.pref={};d.V4={}Zp i<m)V9=d.at;k<d.to;k Jn v=Xu Yy a:(T3?K0[v]:Vy)T4 own[a]>=0&&own[a]!=i)d.V4.mark(own[a]);}Zb Qf[K]Xa nn=0,ind[K]Xa k=i==m?0:Ls;Xq<=m;j++Wp Vv=arc(d.Xd,Ke[j].Je)-Jb[j]+share[j?j-1:m]-share[i];Xl[W3=Vv/K9;if(Vl&&j!=m&&j!=i&&j!=k Wp ns=T3?Kd(Ke[j].Je,d.Xd):Kd(d.Xd,Ke[j].Je)Zp ns>0.01)Vv+=0.12*K9*ns;X4 j==m||j==i||j==k Ue z=Vv-disp*K9*(.014*abs(pi[k]-pi[j])+.2*Y5 4,Xf{0,Ke[j].early-pi[k],pi[k]-Ke[j].late}))H9 nn==degree&&Qf[nn-1]>=z Xb t=Y5 nn,degree-1);Y3 t&&Qf[Pf<z)Qf[t]=Qf[Pf,ind[t]=ind[Pf,--t;Qf[t]=z;ind[t]=j;nn=Y5 nn+1,degree);}Xq<nn;j++)d.pref.mark(ind[j]);}}Ys scan(Zk,X5,Zc l,Zc r,Yq T3,Zb Ti){prepare(s,X8,l,r,T3)Xa m=Uk;Line*x=Xw,*y=after;x[0]={Yw(m),Yw(m),0,m,0,0}Xa n=1,Zz=-1,ix=Tq Jh=1.e-12,low=-1.;Zc owner=0,id0=-1;Zb ev=fee*K9*(.4+1.2*Qc),eta=noise*K9*1.7*Qc Vg inv=W7*Xj/K9;ev/=K9;eta/=K9;Z7<4096;i++)noise0[i]=eta*Bn[X7 Vm];Yj<m&&n;k++Pl Zc num=0;Ha++Xa C3[256]={}Vg floor=low-margin;Kn suffix={~Yw(k+1).a&Yw(m).a,~Yw(k+1).b&Yw(m).b}B7<n;j++H4&t=x[j];Kn a=t.rem;Zc w=Ji[t.due.Wu()],expires=Ke[w].late,at=t.tm;if(expires<at Xb v=t.Xd;Kn heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Xa gaps=heads.Yt();Kn Ku=(heads|Ke[v].pref)&a;Zc Ja=heads.Wu(H9 Ja+1<m&&a.has(Ja+1))Ku.mark(Ja+1)Zp expires==at)Ku={},Ku.mark(w);Y3 Ku Yb i=Ku.pop();Z4&z=Ke[i]Zp z.early>at||z.late<at||(i!=w&&expires<at+z.U3)||(z.V4&a)Xb g=gaps+Zc(i&&a.has(i-1))+Zc(a.has(Ls))-C9(g>cap)Zf ll C=C7(i!=Ja){Kn b=a&Yw(i);Y3 b Jm=b.Wu()Xa e;if(u<64){U64 Q5=(~b.a)&(Hf<<u)Zp Q5){e=Xk(Q5);b.a&=(Hf<<e)Lb{e=64;b.a=0;}}Y1{U64 Q5=(~b.b)&(Hf<<(u-64));e=64+Xk(Q5);b.b&=(Hf<<(e-64));}C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Zb d=t.Xl+Xl[v][i]-C*inv;Kn tail=a;tail.del(i)Zp tail.a==suffix.a&&tail.b==suffix.b Wp Y6=d+Xl[i][W1 Zp Y6>Jh)Jh=Y6,Zz=k,owner=j,id0=i;}Zr h=t.hash^Ud[i]Xa b=(h+Ud[i]*13585u)H1;Zb fit=d-ev*g+noise0[X7&4095]Zp fit<floor&&n>Yx/2&&h!=0 Xb e;if(tab[b]==Ha&&Cw[loc[b]].code==h&&Cw[loc[b]].Ke==i){e=loc[b]Zp d<=Cw[e].raw)Zf C3[cutbin[e]]--Lb tab[b]=Ha,loc[b]=e=num++Xa bin=84+Zc(V6(fit-low)*bins,-84.,171.));C3[bin]++;cutbin[e]=bin;Cw[e]={d,fit,h,j,(Ka)i};}}Zc cap=Yx,Hb=255;Y3 Hb>0&&cap>C3[Hb])cap-=C3[Hb--]Zp num>=Yx)low+=(Hb-84)/bins;Y1 low=Xf-2.5,low-.2);n Qn Uc<num&&n<Yx;a Jn b=cutbin[a]Zp b<Hb||(b==Hb&&--cap<0)Xb j=n++;Z4&c=Cw[a]Xa i=c.Ke;Z4&z=Ke[i];Z4&t=y[j];t=x[c.src];route[k][j]={(Ka)c.src,(Ka)i};t.Xl=c.raw;t.rem.del(i);t.due.del(z.Z0);t.tm+=z.U3;t.Xd=i;t.hash=c.code;}Qg(x,y)Bz Zz>=0 Yb ids[M];ids[Zz]=id0;ix=owner;V9=Zz-1;k>=0;k--H4 z=route[k][ix];ids[k]=z.Ke;ix=z.father;}Z4 p=Z2;Zc a=T3?r-pi[Zz+1]:l;Yj<=Zz;k++H4&z=Ke[ids[T3?Zz-k:k]]Yy j=z.at;j<z.to;j++)p[a++]=Z2[j]Bz!X0(p))Zd;if(Uv>B)W7=Y5 32.,W7*1.35);Y1{W7=Xf 1.,W7*.91)Zp scoreF(p)>s.F()+1.e-12)s.Wd p),Yi}}}Ys apply(Zk,X5,Zb Ti){Y3 Zw<Ti H4[l,r]=select(s,X8)Xa a=r-l;scan(s,X8,l,l+a,Zt(2),Ti);}}};Yd polish(Zk,Lp){Z8>firstSucc(N),lastPred(N);Yq Hc=Ko Y3 Hc&&Zw<Z0){Hc=Zq Za Uc<N&&Zw<Z0;a++)Za U3=1;U3<=4;U3++)Za dir=0;dir<2;dir++)Za d=1;d<N;d++){Uo m;Xt=C7(dir==0){V2=a;Qk=a+U3;Vz=Qk+d-1 Lb{Qk=a;Vz=a+U3-1;V2=a-d;X4 V2<0||Vz>=N||Qk>Vz)Xg Qm Zp Wf,1
)>Wh&&Jc(Ut){Vn;Hc=Ko}X4 Zw>=Z0)Xg U2 Yb fs=N,lp=-1;Bx:K0[Ub]])fs=Y5 fs,V1)Yy u:V4[Ub]])lp=Xf lp,Kp);firstSucc[i]=fs;lastPred[i]=lp;}Za Uc+2<N&&Zw<Z0;++a Yb x=Z2[a],cMax=Y5{H2,hi[x],firstSucc[a]-1})Yy c=a+2;c<=cMax;++c Yb y=Z2[c]Zp lo[y]>a||lastPred[c]>=a)Zf Uo m{};Xt=1;V2=a;Qk=-1;Vz=c;deltaSwap(Ut Zp Wf,1)>Wh&&Ta(Ut){Vn;Hc=Ko Xg}}}}Yi}Yd Qi(Zo&W8,Qy&Wi){Zo W9;W9.Wd Wi);Yq improves=W8.Y6>B?W9.Y6<W8.Y6:W9.Y6<=B&&W9.F()>W8.F()+Wh;if(improves&&X0(Wi)){W8=Lr(W9);Yo(W8);}Ci mergeChains(Zk,X5,Zc X9,Zc Xx,Zb Hd){Yn Chain{Z8>jobs,required;Zg<ll>Wa{0};}Ul[2];Z8>color(N,-1),Qf(N,0)Xa Xh=0;Ua run=1+Zt(6)Yy k=X9;k<Xx;Yb Ti=Y5 Xx,k+1+Zt(run))Zi;k<Ti;++k C4=Xu;Chain&c=Ul[Xh];color[v]=Xh;c Qb.Kx;Qf[v]=Zc(c Qb Yk);c.Wa.Zl c.Wa.Hg+Jq);}Xh^=1;X4 Tw.Xp)Zd;Za d=0;d<2;++d)Bx:Ul[d]Qb Yb Bt Qn Tv(color[u]==1-d)Bt=Xf Bt,Qf[u]);Ul[d].required.Zl Bt);}Ua n0=Ul[0]Qb Yk,n1=Tw Yk,Tm=2*(n1+1);Vi Xi=-1e100;B2>dp((n0+1)*Tm,Xi);Zg<Zr char>Qx(dp Yk,0);Ua Uq=Vp(X9-1),after=Vp(Xx);Vi gainWeight=Qo+s.G);Z4 arc=Ve u,W2 gainWeight*sv(Ki Uu(Ki;};dp[0]=dp[1]=0;Z7<=n0;++i)Xq<=n1;++j Yb Wb=i*Tm+2*j,k=X9+i+j;if(dp[Wb]==Xi&&dp[Wb+1]==Xi Xb prev0=i?Ul[0]Qb[i-1]:Uq,prev1=j?Tw[j-1]:Uq;ll Ch=L0+Yz[X9]+Ul[0].Wa[i]+Ul[1].Wa[j]Yy d=0;d<2;++d Yb h=d?j:i,other=d?i:j;Zh Chain&c=Ul[d]Zp h==Zc(c Qb Yk)||c.required[h]>other Xb v=c Qb[h]Zp k<Uf||k>Vx Ue f0=dp[Wb]+arc(prev0,v),f1=dp[Wb+1]+arc(prev1,v)Xa dest=d?Wb+3:Wb+Tm;dp[Lq=Xf f0,f1)-Hd*Zb(Ch*V0)/B;Qx[Lq=f1>f0;}}Zc i=n0,j=n1,off=i*Tm+2*j;Zc d=dp[off+1]+arc(Tw.Hg,after)>dp[off]+arc(Ul[0]Qb.Hg,after);Z8>p=Z2;V9=Xx-1;k>=X9;--k Yb Jf=Qx[i*Tm+2*j+d];Hl=d?Tw[--j]:Ul[0]Qb[--i];d=Jf;}Qi(s,p);Ci He(Zk,X5,Zc Yx,Zc maxRun,Zb Hd,Lp){Yn Unit{Zc Bu,end,Bv,latest;ll Wa,Z1;};Zg<Unit>Uk;Z8>owner(N)V8 Yb b=Y5 N,a+1+Zt(maxRun));Unit u{a,b,0,N,W4,Qe}Yy h=a;h<b;++h C4=Z2[h];owner[v]=Uk Yk;u.Bv=Xf u.Bv,Uf-(h-a));u.latest=Y5 u.latest,Vx-(h-a));}Uk.Zl u);a=b;}Ua n=Uk Yk;Yx=Y5 Yx,n);Ua masks=1<<(Yx-1),Jx=2*Yx,Wt=masks*Jx;Vi Xi=-1e100;Z8>needed(n*Yx,0)Yy Xw=0;Xw<n;++Xw)Hu<Yx&&Xw+t<n;++t){Zh Unit&u=Uk[Xw+t]Yy h=u.Bu;h<u.end;++h)Za p:V4[Z2[h]]Yb idx=owner[p]Zp idx>=Xw&&idx!=Xw+t)needed[Xw*Yx+t]|=1<<(idx-Xw);}}Vi Wk=Qo+s.G);B2>link(n*(4*Yx+1))Yy Uc<n;++a)Za b=La,a-2*Yx);b<Y5 n,a+2*Yx+1);++b Yb x=Z2[Uk[a].end-1],y=Z2[Uk[b].Bu];link[a*(4*Yx+1)+2*Yx+b-a]=Wk*sv(x,y)Uu(x,y);}B2>dp(Wt,Xi),Yp(Wt);Zg<Zr Ka>back((n+1)*Wt);Z8>Yt(masks),advance(1<<Yx)Yy m=1;m<masks;++m)Yt[m]=Yt[m>>1]+(m&1)Yy m=1;m<(1<<Yx);++m)advance[m]=(m&1)?1+advance[m>>1]:0;dp[Yx-1]Qn Jj=0;Jj<n;++Jj Y0(Jj&7)B8)Zd;fill(Yp.Yl,Yp.Qj,Xi)Yy m=0;m<masks;++m Yb Xw=Jj-Yt[m]Zp Xw<0||Xw>=n Xb Jk=m<<C9(n-Xw<Yx&&(Jk>>(n-Xw))Xb Wo=Uk[Xw].Bu;ll Ch=L0+Yz[Wo]Yy Q5=Jk;Q5;Q5&=Q5-1){Zh Z4&u=Uk[Xw+Vu(Q5)];Wo+=u.end-u.Bu;Ch+=u.Wa Wv Jz=((1<<Y5 Yx,n-Xw))-1)&~Jk Zi;Jz;Jz&=Jz-1 Yb t=Vu(Jz),b=Xw+t Zp(needed[Xw*Yx+t]&~Jk)||Wo<Uk[b].Bv||Wo>Uk[b].latest Xb combined=Jk|(1<<t),Jg=advance[combined],dest=(combined>>(Jg+1))*Jx+Yx+t-Jg;Zb Zz=Xi;Zc Jb Qn z=0;z<Jx;++z Wp Km=dp[m*Jx+z]Zp Km==Xi Xb a=Xw+z-Yx;if(a>=0)Km+=link[a*(4*Yx+1)+2*Yx+b-a]Zp Km>Zz){Zz=Km;Jb=m*Jx+z;}X4 Zz==Xi)Zf Zz-=Hd*Zb(Ch*Uk[b].Z1)/B;if(Zz>Yp[Lq){Yp[Lq=Zz;back[(Jj+1)*Wt+Lq=Jb;}}}dp.Qg(Yp)Wv z=max_element(dp.Yl,dp.Yl+Jx)-dp.Yl Zp dp[z]==Xi)Zd;Z8>p(N)Xa end=N;Za Jj=n;Jj>0;--Jj Yb Xw=Jj-Yt[z/Jx],idx=Xw+z%Jx-Yx;Zh Z4&u=Uk[idx];end-=u.end-u.Bu;Bj(Lu+u.Bu,Lu+u.end,p.Yl+end);z=back[Jj*Wt+z];}Qi(s,p);Ci exactBudget(Zk Y0 N>18||Hi<=B)Zd;Ua Bq=1<<N;Zg<ll>Ch(Bq,L0),Zz(Bq,B+1);Zg<Zr char>Qx
(Bq);Z8>Bt(N,0);Wx)Za p:Vy)Bt[v]|=1<<p;Zz[0]Qn Vo=0;Vo<Bq;++Vo Y0 Vo)Ch[Vo]=Ch[Vo&(Vo-1)]+O[Vu(Vo)]Zp Zz[Vo]>B Xb Wo=Qw(Vo)Yy X9=(Bq-1)^Vo;X9;X9&=X9-1 C4=Vu(X9)Zp(Bt[v]&~Vo)||Wo<Uf||Wo>Vx)Zf ll Y6=Zz[Vo]+Ch[Vo]*V0+Jq*POUT[v]Xa dest=Vo|(1<<v)Zp Y6<Zz[Lq){Zz[Lq=Y6;Qx[Lq=v;}}X4 Zz.Hg<=B){Z8>p(N)Xa Vo=Bq-1;V9=H2;k>=0;--k){Hl=Qx[Vo];Vo^=1<<Hl;}s.Wd p);Yi}}Jl smallSearch(Zk,Lp){Z8>Wi(N),Bt(N);Wx)Za u:Vy)Bt[v]|=1<<u;Zr visits=0;Yq stopped=Zq Z4 dfs=[&](Z4&&self,By,Zc Vo,ll Ch,ll Y6,Zb g,Zb e)->Ys{if((++visits&4095)B8)stopped=Ko if(stopped||Y6>B)Zd;if(k==N Wp f=logq(g)-Zb(Y6)/B-0.002*e;if(f>U6){s.Wd Wi);Yi}Zd;}Wx T4!(Vo&(1<<v))&&Vx<k)Zd;Wx Y0(Vo&(1<<v))||(Bt[v]&~Vo)||Uf>k Xb Xd=k?Wi[Pe:-1;Wi[k]=v;self(self,k+1,Vo|(1<<v),Ch+Jq,Y6+V0*Ch+POUT[v]*Jq,g+sv(Pb,e+rv(Pb);}};dfs(dfs,0,0,L0,0,0,0);Zd!stopped;Ci exactWindowDP(Zk,Lp Y0 Zw>=Z0)Zd;Zg<Z8>>C(N+1);Zg<ll>forcedO(N+1,L0)Xa maxC=0;Yj<=Hn){Wx Y0 Vx<k)forcedO[k]+=Jq;Vj Uf<k&&Vx>=k)C[k].Kx;}maxC=Xf maxC,Wq C[k]Yk)Zp maxC>20)Zd;}Zg<Z8>>bitOf(N+1,Z8>(N,-1));Yj<=Hn)Za Hr<Wq C[k]Yk;++b)Hp[C[k][b]]=b;Z4 solveLinear=[&]Cj Wk,Zb Z1)->Z8>{Yn St{Zj Vo;X2 Xd;Zb Km;Zc Qx;};Zg<Zg<pair<X2,X2>>>K8(N+1);Zg<Zg<St>>lay(2);lay[0].Zl{0u,-1,Bc,-1});V5 HSIZE=1<<20,MAX_ST=24000;Zg<Zu>hkey(HSIZE,Hf);Z8>hval(HSIZE,-1),Tn;Tn.reserve(16384);Yj<Hn Y0(k&7)B8)Zd{}Xa Bw=0,J0=-1;Z8>elig;Wx)if(Uf<=k&&Vx>=k){elig.Kx Zp Vx==k Y0 Hp[v]>=0)Bw|=1<<Hp[v];Y1 J0=v;}}Zc szK=Wq C[k]Yk,nextBit[22]Yy Hr<szK;++b)nextBit[b]=bitOf[W1[C[k][b]];Yn EI{Zc v,ob,nb;Zj preq;};Zg<EI>einf;Bx:elig){Yq blk=Zq Zj preq Qn u:Vy Y0 Q2<k Xb bu=Hp[u]Zp bu>=0)preq|=1u<<bu;Y1{blk=Ko Xg}X4!blk)einf.Zl{v,Hp[v],bitOf[W1[v],preq});}Z4&curL=lay[k&1];Z4&J1=lay[!(k&1)];J1.clear()Yy Wo:Tn){hkey[Wo]=Hf;hval[Wo]=-1;}Tn.clear()Yy si=0;si<Wq curL Yk;++si){Zh St&st=curL[si];Zj missM=Kw Bw&~st.Vo;Zc nMiss=Qw(missM)+(J0>=0?1:0)Zp nMiss>1)Zf ll Ch=forcedO[k];Zj mm=st.Vo,proj=0;Y3 mm Yb b=Vu(mm);mm&=mm-1;Ch+=O[C[k][b]]Xa nb=nextBit[b]Zp nb>=0)proj|=1u<<nb;}for(Zh Z4&ei:einf C4=ei.v;if(ei.ob>=0&&((st.Vo>>ei.ob)&1u)Tu nMiss==1 Y0 J0>=0 Y0 v!=J0)Zf}Vj ei.ob<0||!((missM>>ei.ob)&1u))Zf X4(ei.preq&~st.Vo)!=0)Zf Zj nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Vg lk=st.Xd>=0?(Wk*sv(st.Pb Uu(st.Pb):Bc;Zb nv=st.Km+lk-Z1*Zb(Ch*V0+Jq*POUT[v])*Xj;Zu Ud=((Zu)nm<<10)|(Zu)(v+1)Xa h=Jo Ud*0x9e3779b97f4a7c15ULL)>>(64-20));Y3 hkey[h]!=Hf&&hkey[h]!=Ud)h=(h+1)&(HSIZE-1)Zp hkey[h]==Hf){hkey[h]=Ud;hval[h]=Wq J1 Yk;Tn.Zl h);J1.Zl{nm,(X2)v,nv,si})Lb{Zc ix=hval[h]Zp nv>J1[ix].Km){J1[ix].Km=nv;J1[ix].Qx=si;}}}X4 J1.Xp)Zd{}Zp J1 Yk>MAX_ST){J9(J1.Yl,J1.Yl+MAX_ST,J1.Qj,[](Zh St&a,Zh St&b){Zd a.Km>b.Km;});J1.U4(MAX_ST);}K8[W1.reserve(J1 Yk)Zi Z4&v:J1)K8[W1.emplace_back(v.Xd,v.Qx);}Z4&fin=lay[N&1]Zp fin.Xp)Zd{}Xa bi Qn i=1;i<Wq fin Yk;++i)if(fin[i].Km>fin[bi].Km)bi=i;Z8>ord(N)Xa ci=bi;V9=N;k>=1;--k){ord[Pe=K8[k][ci].Wu;ci=K8[k][ci].Xs;}Zd ord;}Vg Z1=Ui;Za it=0;it<5&&Zw<Z0;++it Wp Wk=Qo+(U0?s.G:K6.G));Z4 p=solveLinear(Wk,Z1)Zp p.Xp)Xg ll c=Uv Vg prevBest=U6;Qi(s,p)Zp c>B)Z1=Y5 1e6,Z1*2.5+0.5);Vj Z1>Ui)Z1=Xf Ui,0.5*(Ui+Z1));Vj it>=1&&fabs(U6-prevBest)<Wh)Xg}}Zc main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Vi TL=atof(envs("ROUTE_TL","4.75"));RNG X8(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);readAll();N Pa;L0=Xr;B=Xr;Qv.U4(N);O.U4(N);L4.U4(N);POUT.U4(N);Bb=0;Vk){Qv[i]=readReal();O[i]=Xr;L4[i]=Xr;POUT[i]=Xr;Bb+=Qv[i];Cu+=L4[i]*L0+O[i]*POUT[i];}SR.assign(Zx)N*
N,0)Pr]=Y5 B1,100000u)Pr]|=Y5 B1,1000u)<<17;Zc M Pa;K0.Wy,{});V4.Wy,{})Yy e=0;e<M;e++Jm Pa-1,v Pa-1;K0[u].Kx;Vy.Zl u);}lo.U4(N);hi.U4(N);Vk){lo[i]Pa-1;hi[i]Pa-1;}U=Bb+100.0*(H2);Xj=Ui/Cj)B;C6;Vk)Cc}Vg maxRowS Qn Uc<N;a++Wp m Qn Hr<N;b++)m=Xf m,sv(We);maxRowS+=m;}L9=Xf Ui,Bb+0.7*maxRowS);toll=.15;slotPrices();K5(Ui/L9);Uy;Cm>Q7;Z8>edf=Kv[](Zc,W2 Vr(v);}H9 edf.Xp||!X0(edf)){V3 none(N,0);edf.clear();edfFrom(none,0,&edf);}Pc"edf",edf}H9 N>1)Pc"sidney",Q6(sidneyOrder(Y5 TL*0.14,Zw+0.55)))}H9 N>1)Pc"nn",Kv[](Zc Xd,W2 Xd<0?1e-9*Vr(v):wEdge(Pb;})})Vg Qt=C7(N>1&&N<=600)Pc"cc",Q6(cycleCoverPath(Qt))}H9 N>10)jointSeeds(Q7,X8,TL*0.13);Zo Jr;Yq have=Zq Zb bestSeedF=-Z9;ll Wc=numeric_limits<ll>::Xf)Zi Z4&[name,p]:Q7 Y0!X0(p))Zf ll c=Uv Vg f=scoreF(p);Yq better=!have||(c<=B&&(Wc>B||f>bestSeedF))||(c>B&&Wc>B&&c<Wc)Zp better){Jr.Wd p);have=Ko bestSeedF=f;Wc=c;}X4!have Y0!X0(edf))Zd 1;Jr.Wd edf);}Yo(Jr);Yq exact=N<=10&&smallSearch(Jr,TL*0.8)Zp N>=2&&!exact){exactBudget(Jr);exactWindowDP(Jr,Y5 TL*0.25,Zw+0.45)H9 Jr.Y6>B){He(Jr,X8,7,1,1e10,TL*0.2)Yy Ju=0;Ju<8&&Jr.Y6>B&&Zw<TL*0.18;++Ju)mergeChains(Jr,X8,0,N,1e6)Yy restart=0;Jr.Y6>B&&Zw<TL*0.96;++restart){Zo To=Jr;if(restart%3==1){Zh Z4&p=Q7[Zt(Q7 Yk)].Xs;if(X0(p))To.Wd p);}budgetPhase(To,X8,Y5 TL*0.96,Zw+TL*0.065)H9 To.Y6<Jr.Y6)Jr=Lr(To)Zp Jr.Y6>B)He(Jr,X8,7,1+Zt(5),1e10,TL*0.96);}}Yo(Jr);{Zc mobility=0;U2)mobility+=hi[i]-lo[i]Vg cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;anneal(Jr,X8,TL*(N<50?.962:cutoff),.7);Jr=U0?Jr:K6;if(N>=50&&!U0 Wp tm=Zw Zp Hj)Cn.945,tm+TL*0.05));buildNetEdges()Vg preBF=U6;Ze Band w;w.apply(Jr,X8,TL*.98)Zp Hj&&U6>preBF+Wh&&Zw<TL*.990){Jr=K6;Cn.992,Zw+TL*0.015),La,Hj-960));}}}Zo s=U0?Jr:K6;polish(s,TL*0.994)Zp!U0&&Zw<TL){s=K6;polish(s,TL);}}Qy&T2=U0?Jr.p:K6.p;string buf Qd){buf+=to_string(T2[Bd?H2-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout);Zd 0;}
