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
#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC optimize("O1")
#define HX _Pragma("GCC optimize(\"O3\")")
#define LX _Pragma("GCC optimize(\"O1\")")
#define CW __attribute__((__optimize__("O1"),__noinline__))
#define OX __attribute__((__optimize__("O3")))
#else
#define HX
#define LX
#define CW
#define OX
#endif
using namespace std;using ll=long long;static chrono::steady_clock::time_point T_START;static clock_t CPU_START;static bool CPU_BUDGET=false;typedef int VI __attribute__((vector_size(32)));typedef unsigned VU __attribute__((vector_size(32)));typedef float VF __attribute__((vector_size(32)));typedef short VH __attribute__((vector_size(32)));typedef long long VL __attribute__((vector_size(32)));typedef short VS __attribute__((vector_size(16)));typedef unsigned char VB __attribute__((vector_size(8)));typedef int VX __attribute__((vector_size(32),aligned(4)));
#define AL __attribute__((always_inline))
#define AI AL static inline
#if defined(__x86_64__)
#if !defined(__clang__)
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
#endif
AI VI qx(const void*p_,VI i_){return(VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},4);}AI VI df(const void*p_,VI i_){return(VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},2)<<16>>16;}AI unsigned fd(VI x_){return __builtin_ia32_movmskps256((VF)x_);}AI bool cz(VH x_){return __builtin_ia32_ptestz256((VL)x_,(VL)x_);}AI void ftz(){__builtin_ia32_ldmxcsr(0x9fc0);}
#else
AI VI qx(const void*p_,VI i_){VI r_;for(int l_=0;l_<8;l_++)r_[l_]=((const int*)p_)[i_[l_]];return r_;}AI VI df(const void*p_,VI i_){VI r_;for(int l_=0;l_<8;l_++)r_[l_]=((const int16_t*)p_)[i_[l_]];return r_;}AI unsigned fd(VI x_){unsigned r_=0;for(int l_=0;l_<8;l_++)r_|=unsigned(x_[l_]<0)<<l_;return r_;}AI bool cz(VH x_){VL y_=(VL)x_;return!(y_[0]|y_[1]|y_[2]|y_[3]);}AI void ftz(){}
#endif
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
#define Z for(int
#define Y double
#define S int
#define R return
#define P const
#define A static
#define Zg ;for(
#define O continue;
#define L float
#define Zj uint32_t
#define T unsigned
#define Zl vector
#define Zm size_t
#define Zn uint64_t
#define X ;if(
#define Zp i=0;i
#define Zq false;
#define Zr j=0;j<N;j++)
#define D auto
#define J [505]
#define Zu struct
#define Zv qg[j]
#define I s.p
#define Zx begin()
#define Zy void
#define Zz elapsed()
#define Z0 memcpy(
#define Z1 inline
#define Z2 j=0;j<N;
#define Z3 push_back(
#define Z4 qc&s
#define Z5 u=0;u<N;u++)
#define Z6 Z Zp
#define Z7 Z k=0;k
#define H ){S
#define Z9 R Zq
#define Ya P Z4,P q0&m
#define Yb Z k
#define Yc Z4,P q0&m
#define Yd (S a,S b)
#define Ye P Z4
#define E ;Z
#define Yg bool
#define Yh S a=m.a,b=m.b,c
#define Yi R true;
#define Yj s.PO
#define Yk __builtin_shuffle
#define Yl Zl<S
#define Q ){if(
#define Yn __builtin_ctzll
#define Yo s.PP
#define Yp -numeric_limits<Y>::infinity()
#define Yq (VF*)
#define Yr (S a,S
#define Ys [&](S
#define Yt else
#define Yu S a
#define F min(
#define Yw P S
#define Yx =0;Z
#define Yy __builtin_convertvector
#define U ;S
#define Y0 524287)
#define Y1 ;fill_n
#define Y2 s.zb
#define Y3 alignas(32
#define Y4 Z6<N;i++
#define Y5 sizeof
#define Y6 break;
#define Y7 while(IN[IP]>='0'&&IN[IP]<=
#define Y8 A Z1
#define B ;}if(
#define V max(
#define Xb .size()
#define Xc H a=m.a,b=m.b,c
#define Xd }if(
#define Xe resize
#define Xf A constexpr
#define Xg while(
#define Xh ;Z7<N;k++
#define Xi A Zy
#define Xj A Y
#define Xk A S
#define Xl second
#define Xm P L
#define Xn IN[IP]
#define Xo I[k]
#define Xp w=0;w<WN;w++
#define Xq short
#define Xr empty()
#define Xs q1.qk
#define Xt >>19)*.000002
#define C ;Y
#define Xv Z6<n;i++
#define Xw int16_t
#define Xx 131071)
#define Xy s.ql
#define Xz nth_element
#define X0 clamp(
#define X1 [512]
#define X2 assign(
#define X3 &65535
#define X4 Yt if(
#define X5 s,m)
#define X6 >>17)
#define X7 copy_n
#define X8 s.at
#define X9 q1.qo()
#define Va P Y
#define Vb Y2[v]
#define Vc m.c
#define Vd k+1]
#define Ve qh.qm
#define Vf I[i
#define Vg x=I[a],y=I
#define Vh Ys i,S j
#define Vi m.a
#define Vj )O S
#define Vk Y5(S)
#define Vl Z j=0;j
#define Vm Y z6,Y qf,Y
#define Vn data()
#define Vo (IN[IP++]-'0')
#define Vp .001
#define Vq k+1
#define Vr s.zw
#define Vs first
#define Vt i][j]
#define Vu RNG&q1
#define Vv v=0;v<N;
#define Vw template
#define Vx r.qk
#define Vy ;k++)
#define Vz u][v]
#define V0 Z6<N;++i
#define V1 qh.qo[u]
#define V2 r=0;r<K;r
#define V3 )E a=0;a<N;
#define V4 ut.end(),greater<L>())
#define V5 m.xm
#define V6 )P{R
#define V7 Yb=a;k
#define V8 *Xy-0.002*rv
#define V9 Z j:k3[k]
#define Ua Y8 Yg
#define Ub Zg Zm
#define Uc end()
#define Ud )O Y
#define Ue *Yq(m
#define Uf a=0;a
#define Ug swap
#define Uh H u
#define Ui N-1
#define Uj .clear()
#define Uk Vp+38*F.01,Xy)
#define Ul m.b
#define Um i++)
#define Un memset
#define Uo __builtin_popcountll
#define Up >>32)
#define Uq m.dC
#define Ur qb::qw
#define Us Yj[b]-Yj[a]
#define Ut {0,1,2,3,4,5,6
#define Uu 1ULL<<
#define Uv Zv]
#define Uw qs(s);
#define Ux Yo[b]-Yo[a]
#define Uy 1.0
#define Uz Vc+1
#define U0 p[k]
#define U1 j:in[k]
#define U2 Gi+=m.p9;s.Ei+=m.ua
#define U3 __builtin_ctz
#define U4 ;}S
#define U5 ;R
#define U6 ){Y
#define U7 P Yl>
#define U8 P VF*
#define U9 Zl<L>
#define Wa k*KS),
#define Wb qf,qa,ze-1)){ky.w3
#define Wc ;}Zy
#define Wd hi[u]
#define We =(S)zj()
#define Wf E Zr
#define Wg (S)
#define Wh Yd{R
#define Wi 0;Y
#define Wj S((
#define Wk s.q5
#define Wl hi[v]
#define Wm ;Wk+=Uq;s.U2;s.vh()
#define Wn Y0*Vp*Xy
#define Wo v:xa[u]
#define Wp ;}Yt
#define Wq lo[v]
#define Wr zk(0,Ui)
#define Ws >>19)
#define Wt s,q1,m
#define Wu v=0;Y7'9')v=v*10
#define Wv x=I[p1],y=I[p2
#define Ww A Yg
#define Wx P VI
#define Wy ji.q6
#define Wz lo[u]
#define W0 a,b)
#define W1 r.qo()
#define W2 P Zj M=0x1FFFFu;m.p9=Wj n1&M
#define W3 char
#define W4 S k
#define W5 ++H
#define W6 >>16
#define W7 Y2[u]
#define W8 k4[x]+kj[y]
#define W9 A uint16_t zv J J;Xk qu=0
#define Qa y==x||y==x+1)Z9
#define Qb (Zm
#define Qc (VI)
#define Qd Z4,qb&w
#define Qe xt.p.Xr
#define Qf KS)*p;v
#define Qg 1e-12
#define Qh )X
#define Qi Y8 Y
#define Qj Z Z5
#define Qk ;memmove
#define Ql (Zj)
#define Qm q3&&qe
#define Qn Y3)L
#define Qo St<WN
#define Qp [i])
#define Qq lo[j]
#define Qr a<0||b
#define Qs pair<S,S
#define Qt jg(s,m
#define Qu q1.g4()
#define Qw Z t=0;t
#define Qx Ub q=0;q
#define Qy H p1=Vi,p2=Vc
#define Qz Xz(ut.Zx,ut.Zx
#define Q0 Y)Gi*0.001;qH=(Y)Ei*0.001
#define Q1 X6)-Wj o1 X6+(o2 X6+(o3 X6
#define Q2 ua+=Wj t X6+(z X6)-Wj l X6
#define Q3 qu)R 0.0;R F Uy,Y(zv[a
#define Q4 ;}Y
#define Q5 ){D
#define Q6 i+1
#define Q7 u,v)
#define Q8 (Vq)*G.KS]
#define Q9 V 0.,uj.xe-ym)-kr-1.e-12
#define Ja };Zu
#define Jb m.ua
#define Jc ;P Yg
#define Jd ]X v<0)Z9
#define Je Ye,RNG&r,q0&m
#define Jf S(jc Qp,Xw(lo Qp,Xw(hi Qp
#define Jg );Jb=Wj n1 X6+(n2 X6+(n3
#define Jh Vh Q i<0||j==N)R 0.;S
#define Ji A Zl
#define Jj ;D
#define Jk -Yj
#define Jl jc[j]
#define Jm ;Z6<K/8;Um{VF
#define Jn X t>qv)Y6 Y q4=(t-qz)
#define Jo zt>=0?zt:pg[X9&4095]/z6
#define Jp .002
#define Jq reverse
#define Jr ==0
#define Js -Yo
#define Jt 0;S
#define Ju F 1.,
#define Jv w.qp
#define Jw Vy if(k
#define Jx 1]:N
#define Jy hi[j]
#define Jz Vi=a;Ul
#define J0 Z6<8;Um
#define J1 32);a=vlg(a)
#define J2 w]&~s.b[w]X
#define J3 Qi xl Yd{if(Qr<0||a>=N
#define J4 sort(kx.Zx,kx.Uc,[&]Wh
#define J5 0xD6E8FEB86659FD93ull
#define J6 Vf-1]
#define J7 +=8){VF
#define J8 SR[Qb)a*N+b]
#define J9 q0 m X!uc(Wt)Ud d=Qt
#define Ka O if(!xz(X5)O z3(X5
#define Kb p9+=Wj t&Xx+(z&Xx)-Wj
#define Kc nc>2*Zm(z2)+256)wq(z2
#define Kd Ub Zp<Qb)N*N;Um SR[i]
#define Ke top
#define Kf operator
#define Kg A Yl
#define Kh true;
#define Ki J J
#define Kj Y8 Zy
#define Kk Z9 S
#define Kl Xf S
#define Km Vw<class
#define Kn I[c
#define Ko 0;if
#define Kp Ye,Vu
#define Kq qf*qy
#define Kr qf,qa
#define Ks ra[Uv
#define Kt ca[Uv
#define Ku x7::qH
#define Kv -1;Y
#define Kw z2[j]
#define Kx KS)*c
#define Ky Vw<S WN
#define Kz )v->reserve
#define K0 Xe(N)
#define K1 S v){R
#define K2 Y qf,Y qa
#define K3 Z7<N;++k
#define K4 E j=0;j
#define K5 2*Q6],VI
#define K6 u7+(b-a)
#define K7 P Qo>&s=xo
#define K8 Xc=m.j,d=Uz
#define K9 w=0;w<W;w++
#define Ha Wh(Qr<0)?0.0:(Y)(J8
#define Hb Ya Xc=Vc,cq=b-a,cr=c
#define Hc 56&15)<ub&&na)u=jf[(
#define Hd &](VI q)AL{VI x=qx(qK
#define He Xm cc=G.jb*qy/G.zu*G
#define Hf Uv=Ku;Z j:G.in[k]H
#define Hg ly=&hq[Q8,*ln=&h8[Q8
#define Hh 520]
#define Hi &&Ve>=4
#define Hj i,j)
#define Hk [t-1]
#define Hl (zf&8191)Jr
#define Hm s.zk(Vi,Vc)
#define Hn ++xd){V0 U6 qj=-1e6
#define Ho if(Kt==j)Kt=qH,h6(Zv
#define Hp 0;e<WN;e++)for(Zn b
#define Hq Wj o1&M)+(o2&M)+(o3
#define Hr Z9 V5=2;Jz=b;Vc=d-1
#define Hs Kb l&Xx+(h&Xx);m.Q2
#define Ht v;Z0&v,p,Y5 v)U5 v;
#define Hu Jh x=Vf],y=I[j];T
#define Hv W8-(q&Wn+(q Xt)/z7;
#define Hw U8 l=(U8)(LS+c*LK),
#define Hx copy
#define Hy 506]
#define Hz I[a
#define H0 b-1
#define H1 1;if
#define H2 yg.n
#define H3 L(sv(Hj)+d*L(rv(Hj
#define H4 for(D
#define H5 (~0ULL<<
#define H6 qR[i]
#define H7 w.xg(s
#define H8 Z xd=0;xd
#define H9 qR=Yq(al+Wa
#define La (k<64?a:b)
#define Lb *qy,-0.5*zm,2.0*zm
#define Lc i=Ui;i>=0;i--Uh=uu
#define Ld Q!(k&3)&&Zz>x0)Y6
#define Le J3||b>=N||!Q3][b])
#define Lf if(Ks==j)Ks=qH,Un(M
#define Lg Z6<n8;Um{VF y=l[i]
#define Lh [i]-k4[j]:qr[Vt-kj
#define Li ;Zj l=sr(x,v),h=sr
#define Lj sr(y,v);m.Hs+(h X6
#define Lk s);z5();tu(qe);zy(
Zu RNG{Zn s;explicit RNG(Zn x):s(x?x:88172645463325252ULL){}Zn qo(){s^=s<<13;s^=s>>7;s^=s<<17;R s Q4 g4(){R(qo()>>11)*(Uy/9007199254740992.0)U4 qk(S n){R Wg(((qo()Up*(Zn)Ql n)Up;}};A P W3*envs(P W3*k,P W3*d){P W3*v=getenv(k)U5 v?v:d;}Ji<W3>IN;A Zm IP=0;Xi bz(){IN.Xe(1<<22);Zm jm=0 Zg;;Q jm==IN Xb)IN.Xe(IN Xb*2);Zm r=fread(IN.Vn+jm,1,IN Xb-jm,stdin)X r==0)Y6 jm+=r;}IN.Xe(jm);IN.Z3 0);}Xi yu(){Xg Xn&&(Xn==' '||Xn=='\n'||Xn=='\r'||Xn=='\t'||Xn=='\v'||Xn=='\f'))IP++;}A ll zj(){yu();ll Wu+Vo;R v;}A Zj v7(){yu();Zj Wu+Ql Vo;v*=1000;if(Xn=='.'){IP++;Zj zm=100;Y7'9'){v+=zm*Ql Vo;zm/=10;}}R v;}Xj m5(){yu()C Wu+Vo X Xn=='.'){IP++C f=0.1;Y7'9'){v+=Vo*f;f*=0.1;}}R v;}Xk N;A ll L0,qP;Ji<Y>Qv;Ji<ll>qQ,jc,cl;Ji<Zj>SR;Ji<Yl>>xa,xp;Kg>lo,hi;Xj kh,qA;Y8 Zj sr Wh(Qr<0)?0u:J8;}Qi sv Ha&0x1FFFFu)*0.001;}Qi rv Ha X6*0.001;}Qi ml(Y G){R qA==0?0.0:log(V kh+G,Qg));}Xj qy=Uy;Qi mm(Y G,Y ql,Y dG Q qA==0)R 0.0;if(ql>Uy||kh+G+dG<Uy)R ml(G+dG)-ml(G)C x=dG*ql;if(x>=0.05||x<=-0.05)R ml(G+dG)-ml(G)U5 x*(Uy-x*(0.5-x*(Uy/3.0-x*0.25)));}Qi yv(Y z U6 zc=z>-20.0?z:-20.0;zc=zc<0.0?zc:0.0;int32_t v2=(int32_t)(12102203.0f*(L)zc+1064986823.0f);L r;Z0&r,&v2,Y5 r)C v=z>-20.0?(Y)r:0.0;R z>=0.0?Uy:v;}Ww xq;A ll ju;A ll xr(U7&p){ll ctx=0,c=ju;Z a:p){c+=jc[a]*ctx;ctx+=qQ[a];}R c;}Xi wr(U7&p,ll&Gi,ll&Ei){Gi=Ei=0;Z7+1<N Vy{Zj v=SR[Qb)U0*N+p[Vd];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Xi cm(U7&p,Y&G,Y&qH){ll Gi,Ei;wr(p,Gi,Ei);G=(Q0;}Xj m6(U7&p U6 G,qH;cm(p,G,qH)U5 ml(G)-(Y)xr(p)/(Y)qP-0.002*qH;}Ww zh(U7&p Q(S)p Xb!=N)Z9 Yl>zb(N,-1)Xh Q U0<0||U0>=N||zb[U0]!=-1)Z9 zb[U0]=k;}Qj{if(zb[u]<Wz||zb[u]>Wd)Z9 Z Wo)if(zb[u]>=zb[v])Z9}Yi}Zu sa{S o,p;Xw e,l;};A sa wt J;Kg>uu;Xk k9=0;Ji<Zn>va,k2;Ua m7 Wh(va[Qb)a*k9+(b>>6)]>>(b&63))&1ULL;}Ua m8 Yd{P Zn*da=&k2[Qb)a*k9],*ab=&va[Qb)b*k9]E w=0;w<k9;++w)if(da[w]&ab[w])Yi Z9}Ua uv Wh a!=b&&!m7(W0&&V lo[a]+1,lo[b])<=F hi[a]+1,hi[b])&&!m8(W0;}CW Xi ki(){Yl>vb(N,0)E Z5 Z Wo)vb[v]++;uu Uj;Yl>st;Qj if(!vb[u])st.Z3 u);Xg!st.Xr Uh=st.back();st.pop_back();uu.Z3 u)E Wo)if(--vb[v]Jr)st.Z3 v)U4 W=(N+63)/64;k9=W;Zl<Zn>m9(Qb)N*W,0),ec(Qb)N*W,0)E Lc[i]E Wo){m9[Qb)u*W+v/64]|=Uu(v%64)E K9)m9[Qb)u*W+w]|=m9[Qb)v*W+w];}}Y4 H v=uu[i]E u:xp[v]){ec[Qb)v*W+u/64]|=Uu(u%64)E K9)ec[Qb)v*W+w]|=ec[Qb)u*W+w];}}va=ec;k2=m9;D wu=[&](P Zl<Zn>&bs,S u){Yl>k3;Z K9){Zn x=bs[Qb)u*W+w];Xg x H b=Yn(x);k3.Z3 w*64+b);x&=x-1;}}R k3;}E round=0;round<4;round++){Yg j4=Zq Z Lc[i];Yl>d=wu(m9,u)X d.Xr)O Yl>hs;Z v:d)hs.Z3 Wl);sort(hs.Zx,hs.Uc)U qj=Wd Ub k=0;k<hs Xb Vy qj=F qj,hs[k]-Wg(Vq)Qh qj<Wd){Wd=qj;j4=Kh}}Y4 H v=uu[i];Yl>a=wu(ec,v)X a.Xr)O Yl>ls;Z u:a)ls.Z3 Wz);sort(ls.rbegin(),ls.rend())U qj=Wq Ub k=0;k<ls Xb Vy qj=V qj,ls[k]+Wg(Vq)Qh qj>Wq){Wq=qj;j4=Kh}Xd!j4)Y6}}Ww b3(P Zl<W3>&vc,S qz,Yl>*k3=nullptr){Yl>vb(N,0)E Z5 if(!vc[u])Z Wo)vb[v]++;Zl<Yl>>yw(N+1);priority_queue<Qs>,Zl<Qs>>,greater<Qs>>>uw;D wv=Ys v,W4 Q Wq<=k)uw.push({Wl,v});Yt yw[Wq].Z3 v);}E Z5 if(!vc[u]&&vb[u]Jr)wv(u,qz);Yb=qz;k<N Vy{Z v:yw[k])uw.push({Wl,v});yw[k]Uj X uw.Xr)Z9 D[h,v]=uw.Ke();uw.pop(Qh h<k)Z9 if(k3)k3->Z3 v)E w:xa[v])if(--vb[w]Jr)wv(w,Vq);}Yi}Km ta,class cn>Kg>p7(ta vd,cn cp){Yl>ve(N),tb(N),v8;Zl<W3>vc(N)E Vv++v){ve[v]=xp[v]Xb;++tb[Wl];}K3 H qm=0,td=k Zg;td<N;++td){qm+=tb[td]X qm>=td-Vq)Y6}S qj=-1,zd=k?v8.back():Kv q9=Yp E Vv++v Q vc[v]||ve[v]||Wq>k||Wl>td||Wl<k Ud x=vd(zd,v)X x>q9){qj=v;q9=x;}Xd qj<0)R{};v8.Z3 qj);vc[qj]=1;--tb[hi[qj]]E v:xa[qj
])--ve[v];cp(qj);}R v8;}Kg>vf(P function<Y(S,S)>&vd){R p7(vd,[]Wg{});}Kg>p8(U7&b4){Yl>j5(N)Xh)j5[b4[k]]=k;R vf(Ys,K1-(Y)j5[v];});}Xj vg=Uy;Qi wEdge Wh sv(W0-0.002*vg*rv(W0;}Xj jv(K1 qQ[v]Jr?1e18:(Y)jc[v]/(Y)qQ[v];}HX A Zj qd Ki;Zu sb{S v;sb(ll x=0):v(S(x)){}Kf ll(V6 v;}Ja qc{Yl>p,zb;sb PO[Hh,PP[Hh;Zj zw X1={};ll q5=0,Gi=0,Ei=Wi G=0,qH=0,ql=Uy;Zy vh(){G=(Q0;ql=(kh+G>=Uy)?(Uy/(kh+G)):2.0 Wc x8(U7&se){p=se;zb.X2 N,0);Wr;q5=xr(p);wr(p,Gi,Ei);vh()Wc zk Yr c){V7<=c Vy{zb[U0]=k;PO[Vd=PO[k]+qQ[U0];PP[Vd=PP[k]+jc[U0];}Yb=V a-1,0);k<=c Vy yx(k)Wc yx(W4 Uh=U0;zw[u]=Vq<N?qd[u][p[Vd]:0 Q4 qD(V6 ml(G)-(Y)q5*qy-0.002*qH U4 at(W4 V6(k<0||k>=N)?-1:U0;}Ja q0{S xm=0,a=0,b=0,c=0,p9=0,ua=0,j=0;ll dC=0;};Kj xy(Ye,q0&m Xc=Vc;S pa=X8(a-1),x1=Hz],xb=I[H0],y1=I[b],yc=Kn],nc=X8(c+1);Zj o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc);W2)+(n2&M)+(n3&M))-Hq&M)Jg Q1);ll OA=Us,PA=Ux,OB=Yj[c+1]Jk[b],PB=Yo[c+1]Js[b];Uq=OB*PA-OA*PB;}Ua qn(Hb-b+H1(cq<=cr){V7<b Vy Z y:xa[Xo]H q=Y2[y]X q>=b&&q<=c)Z9}}Yt{Yb=b;k<=c Vy Z x:xp[Xo]H q=Y2[x]X q>=a&&q<b)Z9}}Yi}Ua v3(Hb-b+1;V7<b Jw+cr>hi[Xo])Z9 Yb=b;k<=c Jw-cq<lo[Xo])Z9 R qn(X5;}Kj yy(Yc H*p=I.Vn+Vi,x=Ul-Vi,y=Uz-Ul,t J X x<y){Z0 t,p,Vk*x)Qk(p,p+x,Vk*y);Z0 p+y,t,Vk*x)Wp{Z0 t,p+x,Vk*y)Qk(p+y,p,Vk*x);Z0 p,t,Vk*y);}Hm;}Kj v9(Ye,q0&m Qy;S Wv],a=X8(p1-1),b=I[p1+1],c=I[p2-1],d=X8(p2+1);Zj o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d);W2)+(n2&M)+(n3&M)+(n4&M))-Hq&M)+(o4&M)Jg X6+(n4 Q1+(o4 X6);ll OM=Yj[p2]Jk[p1+1],PM=Yo[p2]Js[p1+1];Uq=(qQ[y]-qQ[x])*PM+qQ[y]*jc[x]+OM*jc[x]-qQ[x]*jc[y]-OM*jc[y];}Ua je(Ya Qy,Wv]E z:xa[x]H q=Y2[z]X q>p1&&q<=p2)Z9}Z z:xp[y]H q=Y2[z]X q>=p1&&q<p2)Z9}Yi}Ua j6(Ya Qy,Wv]X hi[x]<p2||lo[y]>p1)Z9 R je(X5;}Kj mo(Yc){Ug(I[Vi],I[Vc]);Hm;}Y8 S ux(Vu Q N<=1)R 1;Zn r=X9;Zj sg=Ql(r Up,si=Ql r;S lim=(si<3435973837u)?F Ui,12):(Ui)U5 1+Wg(((Zn)sg*Ql lim)Up;}Ji<Yl>>q8;Kg>uy,j7;Xj k4 J,kj J,qr Ki,jr,yz,vi;Xk ze;Xj d8 Ki,ed;A ll ct Ki;Xk cu J,te J;Xi y4(){Qj{S l=0,n=0;ll a J;Z Vv v++)if(u!=v Q m7(Q7||Wl<=Wz)++l;X4!m7(v,u)&&Wq<Wd)a[n++]=qQ[v]*jc[u]-qQ[u]*jc[v];}sort(a,a+n);ll*p=ct[u];p[l]=0;Z7<n;++k)p[l+Vd=p[l+k]+a[k]U x=cu[u]=V l,Wz),y=te[u]=F l+n,Wd);ll zn=*min_element(p+x,p+y+1);Yb=x;k<=y Vy U0-=zn;}Qj Z Vv v W5 l=V cu[u],cu[v]-1),r=F te[u],te[v]-1)X l>r){d8[Vz=1e5;O}D f=Ys k){R ct[u][k]+ct[v][Vd;};Xg l<r H m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Yt r=m;}d8[Vz=qy*f(l);}}Xi jw(Y t){jr=.72;yz=.55;vi=.48;ze=4;Z u=0;u<N;++u)Z Vv++v)qr[Vz=uv(Q7?sv(Q7*t-Jp*rv(Q7-ed*d8[Vz:-1e9;H8<ze;Hn,Xl=qj;Z Z2++j U6 q=xd%2?qr[j]Lh[j]X q>qj)Xl=qj,qj=q;X4 q>Xl)Xl=q B qj<-10)qj=Ko(Xl<-10)Xl=qj;Y&x=xd%2?kj[i]:k4[i];x=.55*x+.45*(yz*Xl+(1-yz)*qj);}}}Xi j8(Ye){H8<2;Hn;Z Z2++j Q Y2[xd%2?i:j]==1+Y2[xd%2?j:i]Ud q=xd%2?qr[j]Lh[j];qj=V q,qj)B qj<-10 Ud&x=xd%2?kj[i]:k4[i];x=(x+qj)*.5;}}}Xi z5(){q8.X2 N,{}V3++a Q5&jd=q8[a]E b=0;b<N;++b)if(uv(W0)jd.Z3 b)U qm=F 24,S(jd Xb));partial_sort(jd.Zx,jd.Zx+qm,jd.Uc,Ys x,S y){R qr[a][x]-jr*kj[x]>qr[a][y]-jr*kj[y];});jd.Xe(qm);}uy.X2(Zm)N*24,0);j7.X2 N,0 V3++a){j7[a]=Wg q8[a]Xb;Hx(q8[a].Zx,q8[a].Uc,uy.Zx+Qb)a*24);}}Zu uz{S qo J[16];T W3 u0 J[16][16],jo J[16];Zy pd(){Y4)Vl<qm;j W5 n=0;Z7<qm Vy if(qo[i][k]>=0&&qo[i][k]!=qo[Vt)u0[Vt[n++]=k;jo[Vt=n;}}S u1(S i,S j,T u2 H n=jo[Vt;R n?u0[Vt[(u2*n)>>8]:j U4 qm=0,qg=Wi k5[16]{};Zy cv(Ye,Y vj Q qm==16 H d9=0,cw=-1,tf=Jt sj[16]{};Z7<Ui;++k Q5
jd=qo[Xo]K4<16;j++)sj[j]+=jd[j]==I[Vd;}Z6<16;i++Q sj[i]>cw)cw=sj[i],d9=i;if(k5[i]<k5[tf])tf=i;}qg=cw*10>=N*9?d9:tf;if(vj<k5[qg])R;}k5[qg]=vj;V0)qo[Vf]][qg]=X8(Q6);qg=(qg+1)&15;qm=F qm+1,16);pd();}};A uz qh;Xk zl J,zs J;Xk u3 J,jf J,na;Xk ee,ub;Xj ef,vk;Xi kk(Kp Q N<4)R;Xj ev J,tj J;Z6+1<N;++i H a=Vf],b=Vf+1];ev[i]=sv(W0 V8(W0 U tk Yx j=0;j<Ve;j++)tk+=qh.qo[a][j]==b;u3[a]=tk;ev[i]+=ef*(Vp+40*Xy)*tk/16.;tj[i]=ev[i];}na=0;u3[I.back()]Yx Zr if(u3[j]<ee)jf[na++]=j;S eg=((Ui)*58)/100;Xz(tj,tj+eg,tj+(Ui))C thr=tj[eg]U qz=0;V0 Q Q6==N||ev[i]<thr||i-qz+1>=16||!Xs(16)){Yb=qz;k<=i;++k){zl[Xo]=i-Vq;zs[Xo]=k-qz+1;}qz=Q6;}}}Xk u4 J,x9=0;Xj ww J;Xi vl(Ye){A pair<Y,S>xe J;S n=0;Z7+1<N;++k H a=Xo,b=I[Vd C v=sv(W0 V8(W0;xe[n++]={v-V v,ww[a])-vi*kj[b],a};}x9=V 1,F n,N/10));Xz(xe,xe+x9-1,xe+n);Z6<x9;++i)u4[i]=xe[i].Xl;}Ww uc(Kp,q0&m,T qe=0){Zn r0=X9;Zj b0=Ql(r0 Up,b1=Ql r0;if(N>=5&&b0<(qe?3650722201u:2018634629u)H x=Wg(((Zn)b1*Ql N)Up,y;{Yw xb=Y2[u4[((b1 W6)*Ql x9)W6]],msk=-Wg((x9!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}Yw px=I[x];P Zj cs=F qe?qe:24u,Ql j7[px]);Zn r1=X9 U ud=Ko(qe Hi&&(r1 Up<1073741824u H v=qh.qo[px][Xs(Ve)Jd y=Vb;}X4!cs||Ql(r1 Up<687194767u)y=Wg(((Zn)Ql r1*Ql N)Up;Yt{Zj k1=1u+Ql(((Zn)Ql r1*cs)Up U wx=uy[Qb)px*24+Xs(Wg k1)];y=Y2[wx&0xFFFF];ud=wx W6 B Qa Zn r2=X9 U sm=(qe||Ql(r2 Up<2576980378u)?F 6,N):N;S kl=1+Wg(((Zn)Ql r2*Ql sm)Up Jc lt=x<y;Yg sd=(r2&1ULL)!=Ko(ud&&((r2>>40)&3ULL))sd=(ud==2)X qe&&((r2>>42)&7ULL)<3ULL H sn=sd?zl[I[y]]:zs[px];kl=sn U4 a1=sd?x+1:V 0,x-kl+1),b1p=sd?y:x+1,c1=sd?F Ui,y+kl-1):y-1;S b2=sd?F x,y+kl):V y+1,x-kl+1);V5=0;Vi=lt?a1:y;Ul=lt?b1p:b2;Vc=lt?c1:x;xy(X5;Yi}if(N>=3&&b1<1073741824u H p1=Xs(N),d=1+ux(q1),p2=p1+d;if(p2>=N)Z9 V5=1;Vi=p1;Vc=p2;Ul=-1;v9(X5;Yi}Zj rl=Ql(X9 Up U jm=1+(rl>=2362232013u)+(rl>=3435973837u)X rl>=3951369912u)jm=4+Xs(5)U d=ux(q1),i=Xs(N)Jc fw=(X9&1ULL)!=0;V5=0;Vi=fw?i:i-d;Ul=fw?i+jm:i;Vc=fw?i+jm+d-1:i+jm-H1(Vi<0||Ul<=Vi||Vc<Ul||Vc>=N)Z9 xy(X5;Yi}Ua so(Kp,q0&m,S xs,S u5){Zn r=X9 U x=Xs(N),y X(r&7)<2&&x9)x=Y2[u4[Xs(x9)]]U u=I[x]X(r&24)&&j7[u])y=Y2[uy[24*u+Xs(1+Xs(F 12,j7[u])))]X3];X4(r&32)Hi H v=V1[Xs(Ve)Jd y=Vb Wp y=Xs(N)X Qa Yu=F x+1,y),c=V x+1,y)U p=1+Xs(xs),q=1+Xs(xs)X(r&192)Jr)p=zl[I[y]],q=zs[u]X((r>>12)&15)<(T)u5)q=p;S b,d;if(r&512){b=a;d=c;a-=p;c-=q Wp b=a+p,d=c+q;if(Qr>=c||d>N)Hr;m.j=c;D nb=Vh H x=X8(i-1),y=X8(j-1),v=X8(i),w=X8(j)Li(y,w),t=sr(x,w),z=Lj);};nb(a,c);nb(b,d);Uq=(Yj[d]Jk[b])*(Yo[c]Js[a])-(Yo[d]Js[b])*(Yj[c]Jk[a]);Yi}Ua u6(Ya K8;V7<b Vy Z v:xa[Xo])if(Vb>=b&&Vb<d)Z9 Yb=c;k<d Vy Z v:xp[Xo])if(Vb>=b&&Vb<c)Z9 Yi}Ua tl(Ya K8;V7<b Jw+d-b>hi[Xo])Z9 Yb=c;k<d Jw+a-c<lo[Xo])Kk ja=d-c-(b-a)X ja)Yb=b;k<c Jw+ja<lo[Xo]||k+ja>hi[Xo])Z9 R u6(X5;}Xi mp(Yc K8;S u7 J;D p=I.Vn;Hx(p+a,p+b,u7);Hx(p+c,p+d,K6)Qk(p+a+(d-c),p+b,(c-b)*Vk);Hx(u7,K6,p+d-(b-a));Hx(K6,K6+(d-c),p+a);s.zk(a,d-1);}Ua xz(Ya){R V5==2?tl(X5:V5==0?v3(X5:j6(X5;}Kj z3(Yc Q V5==2)mp(X5;X4 V5==0)yy(X5;Yt mo(X5 Wm;}Qi jg(Ya,S tn,Y qf=Uy Q tn==0)R-(Y)Uq*qy;Va v=mm(s.G,Xy,(Y)m.p9*0.001)-qf*(Y)Uq*qy-(Y)Jb*2e-6;R(Wk+Uq>qP&&Uq>0)?Yp:v;}Xj vm(Kp,S tn U6 pe=Jt cx Yx it=0;it<4000&&cx<600;it++){J9,tn)X d<0&&isfinite(d)){pe+=-d;cx++;}}R cx?(pe/cx)/0.9:1e-6;}A qc xt;Xj jx=Yp;Xi qs(Ye Q Wk>qP)R;Y f=s.qD(Qh f>jx){jx=f;xt=s;}}Xi u8(Z4,Vu,Y qv){qc vn=s;Y T0=vm(s,q1,0),qN=T0,z6=Uy/qN,qz=Zz Zg long it=0;Wk>qP;it++Q(it&255)Jr U6 t=Zz Jn/V 1e-9,qv-qz
);qN=T0*pow(1e-4,q4);z6=Uy/qN;}J9,0)X d<0&&Qu>=yv(d*z6))Ka X Wk<vn.q5)vn=s;}s=std::move(vn);}Zu qb{Kl q2=1000000;Yg xf=Zq S q6=0,qp J={},qO[Hh,zo J;Y3)Xw b5[528]{},b6[528]{},qr[528]{};Zy cy(Ye){K3 H&w=zo[Xo];w=X0 w+(qO[k]?2:-1),4,20);}x8(s);K3)qp[Vd=qp[k]+qO[k];q6=qp[N];}Xk qw(S v,W4){R V{0,Wq-k,k-Wl})Wc k6(Ye,W4 H v=Xo;b5[k]=Wq-k;b6[k]=k-Wl;qr[k]=zo[v];qO[k]=qr[k]*qw(v,k)Wc x8(Ye){K3)k6(s,k)U4 zp(P q0&m V6 q6?qp[Uz]-qp[Vi]:0 U4 y5 Yr b,S e)P{A P VH id=Ut,7,8,9,10,11,12,13,14,15};VH pe{},bad{}Jj y6=[](P Xw*p)AL{VH Ht}E r=0;r<2;r++){P Xq sh=r?a-b:e-b;Yw to=r?e:b;Z i=r?b:a;i<to;i+=16){VH x=y6(b5+i)-sh,y=y6(b6+i)+sh,d=x>y?x:y;d=d>0?d:(VH){}X i+16>to)d&=id<Xq(to-i);bad|=d>8;pe+=d*y6(qr+i)B!cz(bad))R q2 B cz(pe))R 0;VI t=(Qc pe<<16 W6)+(Qc pe W6)U5 t[0]+t[1]+t[2]+t[3]+t[4]+t[5]+t[6]+t[7];}using qF=Xq __attribute__((__vector_size__(16)));Km y7>Yg c2(S zq,S to,S sh,S&q7,y7&jh)P{if(zq>to)Yi S i=zq;A P qF id=Ut,7};qF pe{},c3{}Jj y6=[](P Xw*p){qF Ht}Zg;i<=to;i+=8){qF x=y6(b5+i)-Xq(sh),y=y6(b6+i)+Xq(sh);qF d=x>y?x:y;d=d>c3?d:c3;if(i+7>to)d&=id<=Xq(to-i);qF x0=d>Xq(8)X __builtin_memcmp(&x0,&c3,Y5 x0))Z9 pe+=d*y6(qr+i);}q7+=pe[0]+pe[1]+pe[2]+pe[3]+pe[4]+pe[5]+pe[6]+pe[7]U5!jh(q7);}Km y7>S xg(Ya,S v4,y7 jh)P{if(xf)R 0;P Yh=Vc;if(V5==2 H j=m.j,d=c+1,z=-v4 X!c2(a,H0,d-b,z,jh)||!c2(j,c,a-j,z,jh)||!c2(b,j-1,d-j-b+a,z,jh))R q2;R z B V5 H Vg[c],u=qw(x,c),v=qw(y,a)X V Q7>8)R q2;R qr[a]*u+qr[c]*v-qO[a]-qO[c]B b6[a]+c-b+1>8||b5[b]+b-a>8)R q2;Yw z=y5(a,b,c+1)U5 z==q2?z:z-v4 Wc jy(Ya,S q7 Q xf)R;Yw br=q6;q6+=q7;P Yu=Vi,c=Vc;if(V5==1){k6(s,a);k6(s,c)Wp V7<=c;++k)k6(s,k)X q6){Yb=br?a:0;k<=(br?c:Ui);++k)qp[Vd=qp[k]+qO[k]X br&&q7)Yb=c+2;k<=N Vy qp[k]+=q7;}}};Xj eh;A Va u9=0.253,ei=1.29,y8=1.16;A Va sp=2.4;Xi tq(Ye,S u H i=W7,qm=Wi r=1./(Uk)C xe[24],zm=0.002+100.0*Xy;S*jd=uy.Vn+24*u;Z v:q8[u]H j=Vb,p=X8(j-1)C yx=sv(Q7 V8(Q7,sq=sv(p,v)V8(p,v)U dv=Ur(v,i+(i<j)),du=Ur(u,j-(i<j));ll hx,hy;if(i<j){ll om=Yj[j]Jk[Q6],pm=Yo[j]Js[Q6];hx=qQ[v]*pm-jc[v]*om;hy=om*jc[u]-pm*qQ[u]Wp{ll om1=Yj[Q6]Jk[j+1],pm1=Yo[Q6]Js[j+1],om2=Yj[i]Jk[j],pm2=Yo[i]Js[j];hx=om1*jc[v]-pm1*qQ[v];hy=qQ[u]*pm2-jc[u]*om2 Q4 ej=zm*F 0.5,0.06*dv)+X0 0.65*Y(hx)Lb)C ek=zm*F 0.5,0.06*du)+X0 0.65*Y(hy)Lb)U wx=((ej<=ek?2:1)<<16)|v;Y wy=p<0?0:sq-k4[p]C q9=yx-eh*d8[Vz-vi*wy-(1-vi)*kj[v]*jr-F ej,ek)-zm*(0.25*abs(i-j)/N)X p>=0)q9-=vk*zm*(u3[p]/16.0)X v==q8[u].front())q9+=.35*zm;Y z=yx*r,reg=z-(kj[v]+k4[u])*r,di=abs(Q6-j),em=r*d8[Vz C pu=hy*(r*qy),pv=hx*(r*qy)C vo=X0 F pu+.1*du,pv+.1*dv),-1.,3.)C ji=.29*F 8.,.2*F du,dv))-.74*Ju.2*du)-.54*Ju.2*dv)C jj=1.9*z+3.02*reg-1.16*V 0.,reg)-1.18*wy*r-1.37*Ju em);jj+=ji-.4*F 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==q8[u].front());jj-=ei*(p>=0?u3[p]/16.:0.);jj-=y8*(.39*X0 pu,-1.,3.)+.25*X0 pv,-1.,3.)-.24*X0 F pu,pv),-1.,2.)+.71*vo+.51*X0 vo,0.,2.));q9=(1.-u9)*q9*(r*4.9)+u9*jj-sp*(Q6==j)U k=qm++;Xg k&&xe[k-1]<q9){xe[k]=xe[k-1];jd[k]=jd[k-1];--k;}xe[k]=q9;jd[k]=wx;}}Xj j9(Ye U6 pe=0.0;Z Vv++v)pe+=abs(Y(qQ[v])*Yo[N]-Y(jc[v])*Yj[N])*qy;R X0 0.003*N/(pe+0.1),0.45,4.0);}Xk ue J[32],ts[25][32];Xi tt(S u,T sh H cs=F sh,(T)j7[u]);Z6<32;++i H h=ts[cs][i];ue[u][i]=cs?uy[u*24+h]:u;}}Xi tu(T sh){Z6<=N;Um qd[i][N]=qd[N][i]=0;Yb=1;k<=24;++k U6 en=0,g=Jt j Yx i=1;i<=k;++i)g+=Uy/i;Z6<k;++i){en+=g/k;g-=Uy/(Q6);Xg j<32&&(j+.5)<32*en)ts[k][j++]=i;}}Z u=0;u<N;++u){tt(u,sh)E Vv++v)qd[Vz=(sr(Q7&Xx+((sr(Q7 X6<<19);}}Xk tv=2,su=
6,tw=3;Ua eo(Kp,q0&m){Zn r=X9 U u=Wj Zn(Zj(r))*N)Up X S(r>>Hc(r W6 X3)*na)W6];X4(r&3)Jr&&x9)u=u4[((r W6 X3)*x9)W6]U id=0,x=W7,e=ue[u][(r>>35)&31]U v=e X3;if(Wj r>>47)&7)<tv Hi){id=((r>>56)*Ve)>>8;v=V1[id]X v<0||X8(x+1)==v){id=qh.u1(u,id,(r>>4)&255);v=V1[id Jd}e=v U4 y=Vb X Qa Yg zx=x<y;Yg zr=((e W6)&&((r>>40)&3))?Yg(e X6:Yg(r>>42&1)U kl=1+Wj(r>>50 X3)*su)>>14)X Wj r>>43)&7)<tw)kl=zr?zl[v]:zs[u];{if(zr?(x+S(zx)<Wq-8||x+S(zx)>Wl+8):(y-S(zx)<Wz-8||y-S(zx)>Wd+8))Z9 Xd!(e W6)&&tv>S(r>>47&7)Hi H nd=id;kl=H1(zr){Xg y+kl<N&&qh.qo[I[y+kl-1]][nd]==I[y+kl])++kl Wp{Xg x>=kl&&qh.qo[I[x-kl]][nd]==I[x+1-kl])++kl;}}S z=zr?y+kl:x+1-kl;Yu=Vi=zx?F x+1,V 0,z)):y;S b=Ul=zx?(zr?y:x+1):F x,V y+1,z))U c=zx?V y,F N,z)):x+1;Vc=c-1;S i=a?Hz-Jx,j=I[H0],k=Kn-1],qR=Hz],qO=I[b],qM=c==N?N:Kn];Zj g=qd[i][qO]+qd[j][qM]+qd[k][qR],h=Vr[i]+Vr[j]+Vr[k];m.p9=S(g&Y0-S(h&Y0;Jb=S(g Ws-S(h Ws;Uq=(Yj[c]Jk[b])*(Ux)-(Yo[c]Js[b])*(Us);Yi}Xk k7 J[6],xc J,b7;Xj ep,jp;A Xw vp Ki;Y8 S vq(Ye,Yu,S c Uh=Hz-1],v=Kn-1],Vg[c]U5 vp[u][y]+vp[v][x]-vp[u][x]-vp[v][y];}Xi ya(Ye,S u H a=W7+1,n=0,k[6]X a<N)Z z=0;z<j7[u];z W5 b=Y2[uy[24*u+z]X3]U d=abs(b-a)X!b||d<2 Vj v=I[H0],Vg[b]U qR=Ur(x,b)+Ur(y,a)U qP=Ur(u,H0)+Ur(v,a-1)U g=vq(s,W0-S(ep*28000*(Y(d)/N+.16*F 9,F qR,qP)))Qh n>=6&&g<=k[5]Vj t=F n,5);Xg t&&k Hk<g)k[t]=k Hk,k7[u][t]=k7[u]Hk,--t;k[t]=g;k7[u][t]=y;n=F 6,n+1);}xc[u]=n;}Ua er(Je,S xs,S u5 Uh=Vx(N),x=W7+1 X!xc[u]||x>=N)Kk y=Y2[k7[u][Vx(1+Vx(xc[u]))]]X x>y)Ug(x,y)X!x||x+1>=y)Z9 Yu=0,b=0,c=0,d=Wi qj=-1e99;Vl<b7;j++){Zn w=W1 U i=1+Wj(w Up*xs)Up U k=(w&15)<(T)u5?i:1+Wj(w>>8 X3)*xs)W6)U qR=x-(w&16?i:0),qM=y-(w&16?k:0),qP=qR+i,qO=qM+k X!qR||qR<0||qP>=qM||qO>=N Vj f=w&16?vq(s,qR,qM):vq(s,qP,qO);ll q5=(Yj[qO]Jk[qP])*(Yo[qM]Js[qR])-(Yo[qO]Js[qP])*(Yj[qM]Jk[qR])C q=f-q5*jp;if(q>qj)qj=q,a=qR,b=qP,c=qM,d=qO,Uq=q5 B!a)Hr;m.j=c;D js=Vh H x=J6,y=I[j-1],v=Vf],w=I[j]Li(y,w),t=sr(x,w),z=Lj);};js(a,c);js(b,d);Yi}Xj pg[4096];Xk tx,ty;Ua fan(Je,Vm et,Y&zt){Zn a=W1,b=W1 U u=Wj Zn(Zj(a))*N)Up X S(a>>Hc(a W6 X3)*na)W6];X4!(a&3)&&x9)u=u4[((a W6 X3)*x9)W6]U i=W7+1,e=ue[u][a>>35&31],v=e X3;if(S(a>>46&7)<tv Hi){v=V1[(a>>56)*Ve>>8 Jd e=v U4 j=Vb X i==j||i-1==j)Z9 Yg zr=e W6&&(a>>40&3)?Yg(e X6:Yg(a>>42&1)X zr?Ur(v,i-(i>j))>8:Ur(u,j-(i<=j))>8)Kk x=i==N?N:Vf],y=!j?N:I[j-1];ll q=Yj[j]Jk[i],p=Yo[j]Js[i]C qK=qy*qf*p,qJ=qy*qf*q;S kl=S(a>>43&7)<tw?(zr?zl[v]:zs[u]):1+Wj(a>>50)*ty)>>14)U mn=i<j?(zr?j+1:0):j+1,mx=i<j?(zr?N:i-1):i-H1(mn>mx)Z9 W4=zr?F mx,j+kl):V mn,i-kl);Zj l=qd[Vz,h=Vr[u]+Vr[y];Va zm=Xy*Vp;Y th=1/z6,qj=Jt tz=-1;Qw<tx;t W5 w=k+(zr?t:-t)X w>mx||w<mn)w=zr?mn+t-1:mx-t+H1(w<mn||w>mx)Y6 S o=w?I[w-Jx,d=w<N?I[w]:N;Zj ge=l+qd[y][d]+qd[o][x],v4=h+Vr[o]U dg=S(ge&Y0-S(v4&Y0,dr=S(ge Ws-S(v4 Ws C xn=pg[b&4095]*th;Y z=et+dg*zm-dr*2e-6-(Yj[w]Jk Qp*qK+(Yo[w]Js Qp*qJ+xn;if(z>qj){qj=z;zt=xn;tz=w;m.p9=dg;Jb=dr;Y6}b>>=12 B tz<0)Z9 k=tz;Vi=F{i,j,k});Vc=V{i,j,k})-1;Ul=i+j+k-Vi-Vc-1;Uq=(Yj[k]Jk Qp*p-(Yo[k]Js Qp*q;Yi}Xk yb,uf;Ww sw(Yc,qb&w,Y xn,K2,RNG&r Xc=Uz;Yg za=b-a<c-b;if(F b-a,c-b)>4||c-a<3)Z9 Zn eu[8]={}Jj&jd=za?k2:va;D js=Ys v Q5*p=&jd[k9*v]E z=0;z<k9;z++)eu[z]|=p[z];}U l=za?b:a,h=za?c:b;Yb=za?a:b;k<(za?b:c)Vy js(Xo)U p J,t J,n=0,f=0;Yg t1=uf&&Vx(16)<uf;S km=-1;Z d=0;d<h-l;d W5 k=za?l+d:h-d-1,x=Xo;Yg t2=eu[x>>6]>>(x&63)&1 X!t2&&t1&&k==km){t2=Kh js(x)B t2 Q n>=yb)Z9 t[n++]=x;if(t1&&((za?zl[x]:zs[x])>1))km=k+(za?1:-1)Wp p[a+f++]=x B!n||!f)Z9 if(za){Hx(I.Zx+a,I.Zx
+b,p+a+f);Hx(t,t+n,p+c-n)Wp{Jq(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Hx(I.Zx+b,I.Zx+c,p+a+n)U4 dg=0,de=0,xg=-w.zp(m),u=X8(a-1),v=u;ll po=Yj[a],dc Yx i=a;i<=c;i W5 x=i==c?X8(c):p[i],y=X8(i);Zj j=sr(u,x),k=sr(v,y);dg+=S(j&Xx-S(k&Xx;de+=S(j X6-S(k X6;u=x;v=y;if(i==c)Y6 S d=Ur(x,i)X d>8)Z9 xg+=d*w.zo[x];dc+=(po-Yj[Y2[x]])*jc[x];po+=qQ[x]B Wk+dc>qP||dg*Vp*Xy-de*2e-6-qf*dc*qy+xn<=qa*xg)Z9 Hx(p+a,p+c,I.Zx+a);s.zk(a,c-1);Wk+=dc;s.Gi+=dg;s.Ei+=de;s.vh();w.jy(s,m,xg);Yi}Xj ph[65536],ne,pk;Xk ew,nf;Ww t3(Je,Vm qa,Y&zt H a=(x9&&Vx(4)Jr)?(Y2[u4[Vx(x9)]]+1)%N:Vx(N)U jm=F N-a,Vx(16)<nf?zl[Hz]]:1+Vx(ew))U b=a+jm,Vg[H0],bt=0,bu=N-jm;Z i=a;i<b;i++Uh=Vf];bt=V bt,Wz-i+a);bu=F bu,Wd-i+a)E v:xp[u])if(Vb<a)bt=V bt,Vb+1)E Wo)if(Vb>=b)bu=F bu,Vb-jm)B bt>bu)Kk l=X8(a-1),h=X8(b)Jj q9=Vh){Zj z=sr(Hj U5 S(z&Xx*Xy*Vp-S(z X6*2.e-6;}C jr=Kq*(Ux),ng=Kq*(Us)C c0=q9(l,x)+q9(y,h)-q9(l,h)-jr*Yj[a]+ng*Yo[a];T sx=W1 X3;Y qN=ne/z6,ss=Jt zb=Kv qj=c0+qN*pk*ph[W1 X3]-F 2.e-3,qa*8);Yb=bt;k<=bu+jm;k++Q(k>=a&&k<=b)||(k<a?k:k-jm)<bt||(k<a?k:k-jm)>bu Vj i=X8(k-1),j=X8(k)C z=q9(i,x)+q9(y,j)-q9(Hj-jr*Yj[k]+ng*Yo[k]C nx=ph[(sx+k)X3]*qN;if(z+nx>qj)qj=z+nx,zb=k,ss=nx B zb<0)Z9 Vi=F a,zb);Vc=V b,zb)-1;Ul=zb<a?a:b;xy(X5;zt=V 0.,ss);Yi}Xk c4,t4 J[12],nr J;Xi zy(){Z Vv v W5 n=Wi j5[12]E Z5{if(qr[Vz<-1e6 Ud x=qr[Vz-jr*k4[u]U t=F 11,n)X n==12&&x<=j5[11])O Xg t&&x>j5 Hk)j5[t]=j5 Hk,t4[v][t]=t4[v]Hk,t--;j5[t]=x;t4[v][t]=u;n=F 12,n+1);}nr[v]=n;}}Xk ug;Xj jz,kn,yd;Xj wz,t5,t6,z7;A array<ll,3>t7[24];Xk zi;Xk c5,vr;Xj w0;Xk b8 Ki;Xk ni,t8;Km qN,class qF>AL Kj swing(qN*qR,S x,S y,S Vs,S Xl){qN t[528];Yw n=x+y,W=32/Y5(qN)Jj zt=[](qN*to,P qN*zq,S n,qN js)AL{S i=0;qF v Zg;i+W<=n;i+=W){Z0&v,zq+i,32);v+=js;Z0 to+i,&v,32)B i<n Q n>=W){Z0&v,zq+n-W,32);v+=js;Z0 to+n-W,&v,32)Wp for(;i<n;Um to[i]=zq[i]+js;}};zt(t,qR,n,0);zt(qR,t+x,y,Vs);zt(qR+y,t,x,Xl);}Kj y9(Qd,P q0&m,S q7 Q w.xf){z3(X5;R;}P Yu=Vi,x=Ul-a,y=Uz-Ul,n=x+y,e=a+n,q=F x,y)U*p=I.Vn X q<=4){A Wx id=Ut,7};A P VS is=Ut,7}Jc up=x<=y;Yw l=n-q,zq=up?q:-q,Vs=up?0:q,g5=a+(up?l:0),sz=up?a:Ul;Yw dO=up?S(Yj[a]Jk[Ul]):S(Yj[e]Jk[Ul]),dP=up?S(Yo[a]Js[Ul]):S(Yo[e]Js[Ul])U mr[4];Z7<q Vy mr[k]=p[sz+k]U*P TO=(S*)Yj+1,*P TP=(S*)Yo+1;D ja=Ys o)AL{Yw k=a+Vs+o;Wx in=id<l-o;P VS is2=is<Xq(l-o)Jj uh=Ys*qR,S js)AL{VI v,w;Z0&v,qR+k+zq,32);Z0&w,qR+k,32);v=in?v+js:w;Z0 qR+k,&v,32);}Jj c6=[&](Xw*qR,S js)AL{VS v,w;Z0&v,qR+k+zq,16);Z0&w,qR+k,16);v=is2?v+Xq(js):w;Z0 qR+k,&v,16)U5 v;};uh(p,0);uh(TO,dO);uh(TP,dP);c6(w.b5,zq);c6(w.b6,-zq);c6(w.qr,0);}X up)Z o=0;o<l;o+=8)ja(o);Yt Z o=(l-1)&~7;o>=0;o-=8)ja(o)U uo=TO[g5-1],up2=TP[g5-1];Z7<q Vy{Yw v=mr[k],z=g5+k;P D&f=wt[v];p[z]=v;TO[z]=uo+=f.o;TP[z]=up2+=f.p;w.b5[z]=f.e-z;w.b6[z]=z-f.l;w.qr[z]=w.zo[v];}V7<e Vy Y2[U0]=k Wp{S*z=p+a,t J X x<y){Z0 t,z,Vk*x)Qk(z,z+x,Vk*y);Z0 z+y,t,Vk*x)Wp{Z0 t,z+x,Vk*y)Qk(z+y,z,Vk*x);Z0 z,t,Vk*y);}ll o=Yj[a],r=Yo[a];V7<e;k W5 v=U0;D&z=wt[v];Vb=k;Yj[Vd=o+=z.o;Yo[Vd=r+=z.p;w.b5[k]=z.e-k;w.b6[k]=k-z.l;w.qr[k]=w.zo[v];}}S br=w.q6;w.q6+=q7;if(br||w.q6 H qz=br?Jv[a]:0;V7<e;k+=8){VS u,v,c;Z0&u,w.b5+k,16);Z0&v,w.b6+k,16);Z0&c,w.qr+k,16);u=u>v?u:v;u=u>0?u:(VS){};u*=c;VI d=Yy(u,VI);Z0 w.qO+k,&d,32);}V7<e Vy Jv[Vd=qz+=w.qO[k]X w.q6 Q!br)fill(Jv+1,Jv+a+1,0)X!br)fill(Jv+e+1,Jv+N+1,qz);X4 q7)Yb=e+1;k<=N Vy Jv[k]+=q7;}Xd Vi)s.yx(Vi-1);s.yx(Vi+y-1);s.yx(Vc)Wm;}Zu pl{S wa J[16],qg=0;Yg jf=Zq Zy x5(){Qj fill_n(wa[u],16,-1)E Z5 Qw<Ve;t
W5 v=V1[t]X v>=0)wa[v][t]=u;}}Zu c7{S i,j,k;}U ex(Ye,S g,c7*dest,S g6 Q!jf||Ve<4)R 0;Yw u=I[g-1],v=I[g]U m=0,l=0,r=0,v4[4],k3[4],t=qg;D c8=Vh,W4 Q i<j?(k<i||k>j):(k>j&&k<i))dest[m++]={i,j,k};}X++qg>=Ve)qg=0;D js=Vh,S t H a=J6,b=I[j]U h=i-1,k=j+1;h=V 0,i-zs[a]),k=F N,j+zl[b]);c8(i,j,k);c8(i,j,h);};constexpr S ms=2;Z z=0;z<Ve;z++){t=(t+1==Ve?0:t+1);Yu=wa[v][t],b=V1[t]X a==u||b==v Vj i=a==-1?-1:Y2[a]+1,j=b==-1?-1:Y2[b]X i==-1&&j==-1)O Yg p=l<ms&&a!=-1&&i!=g+1,q=r<ms&&b!=-1&&j+1!=g;Z x=0;x<l;x++)if(v4[x]==a)p=Zq Z x=0;x<r;x++)if(k3[x]==b)q=false X(p||q)&&a!=-1&&b!=-1&&i!=g+1&&j+1!=g)c8(g,j,i)X p){v4[l++]=a;js(i,g,t)B q){k3[r++]=b;js(g,j,t)B l>=ms&&r>=ms)Y6}R m;}}z4;Zu Tide{S at=2048,ey[32768]U x5(ll c,ll g,ll e)P{Zn t=c*0x9e3779b97f4a7c15ULL+g*0x8790f6a1bc12b059ULL+e*0xd6e8feb86659fd93ULL;R t>>49;}Yg nj(Ya,Y ka V6 at-ey[x5(Wk+Uq,s.Gi+m.p9,s.Ei+Jb)]<=32 Wc ko(Ye){ey[x5(Wk,s.Gi,s.Ei)]=++at;}}wb;Xk nk[24][3],pn[24][3];Zu Relief{Y zg=0,wc=0,x6,zu,kb,zn=0,rr[Hy,bb[Hy;L rf[Hy,bf[Hy;Zy x8(){zg=0 Wc jy(Ye,Y q4){x6=Vp*Xy;zu=Uk C jk J;X7(k4,N,rr);X7(kj,N,bb);rr[N]=bb[N]=-1e9;Z7<Ui;k++Uh=Xo,v=I[Vd;T e=Vr[u];jk[k]=k4[u]+kj[v]-(e&Y0*x6+(e Xt U4 x=Ui-V 1,N/32);Xz(jk,jk+x,jk+Ui)C h=jk[x]+.035*zu X!zn)zn=h;Yt zn+=.22*(h-zn);wc=V.03*zu,zn);zg=.855;zg*=X0.958-q4,0.,.16)*6.25;kb=.70*zu;Z u=0;u<=N;u++)rf[u]=L(rr[u]-wc),bf[u]=L(bb[u]);}Z1 L g7(S u,S v,Zj e)P{Y z=rr[u]+bb[v]-(e&Y0*x6+(e Xt;R L(zg*X0 z-wc,0.,kb));}Z1 Y w1(S x,S y,S z,S qR,S qP,S qM,Zj e,Zj f,Zj g,Zj h,Zj i,Zj j V6 g7(x,qP,e)+g7(y,qM,f)+g7(z,qR,g)-g7(x,qR,h)-g7(y,qP,i)-g7(z,qM,j);}Z1 Y js(Ya)P{if(!zg||V5)R 0.;Yh=Vc;S x=a?Hz-Jx,y=I[H0],z=Kn],qR=Hz],qP=I[b],qM=c+1<N?Kn+Jx;R w1(x,y,z,qR,qP,qM,qd[x][qP],qd[y][qM],qd[z][qR],Vr[x],Vr[y],Vr[z]);}}z8;Zu nl{Zu Way{Xq a,b;S b9;Ja Ring{Way bv[2];};Ring mem Ki;Zu w2{Xq i,j,x,y;};w2 ko(Ya,S g H l=Vi,c=Ul,h=Uz;S zp=g==l?h:g==c?l:c,t9=g==l?c:g==c?h:l;Yu=I[g-1],b=I[g],x=X8(zp-1),y=X8(t9)U5{(Xq)a,(Xq)b,(Xq)x,(Xq)y}Wc w3(w2 u Q xq)Ug(u.i,u.j),Ug(u.x,u.y)Jj&h=mem[u.i][u.j]U n=2;W4=0;Xg k<n-1&&(h.bv[k].a!=u.x||h.bv[k].b!=u.y))k++Zg;k;k--)h.bv[k]=h.bv[k-1];h.bv[0]={u.x,u.y,wb.at}U4 db(Ye,S g,pl::c7*g6,S tc H a=I[g-1],b=I[g]Jj&h=xq?mem[b][a]:mem[a][b]U n=2;Z v=0;v<n;v++Q5 q=h.bv[v]X!q.b9)Y6 S x=q.a,y=q.b;if(xq)Ug(x,y)U i=x<0?0:Y2[x]+1,j=y<0?N:Y2[y]X i==g||j==g)O D js=Ys p,S q,W4 Q p==q||p==q+1||p<1||q>=N||k<0||k>N||tc>=60)R;if(p<q?(p<k&&k<q):(k<=q||k>=p))R;if(k==q||k==p)R;g6[tc++]={p,q,k};}X j<N)js(g,j,i);X4 i>0)js(i,g,j);}R tc;}}ky;Zu Memo{Zu Cell{T xe;S b9;L ye;}ez[65536];T mt(Ya){T x=I[Vi]*509+I[Ul],y=I[Vc]*509+I[Ul-1];T z=(X8(Vi-1)+1)*509+X8(Uz)+1;R x*0x9137bc35u+y*0x9e3779b9u+z*0xa92d143du;}}e0;Xk j2;Ww k8;Kl e4=5;Ww xu(Qd,P q0&m,Y ye,K2,S ze Q ze==zi)k8=false,j2=8;T x5=e0.mt(X5;D&fa=e0.ez[x5 W6];L c9=ye;if(fa.b9&&fa.xe==x5&&wb.at-fa.b9<1024&&ye<=fa.ye+.024*z7)Kk v4=w.zp(m);t7[ze]={Wk,s.Gi,s.Ei}Jj no=[]Wg{Z9}U v=H7,m,v4,no)X v==w.q2)Z9 y9(s,w,m,v);ye-=v*qa;S ga[3]={Vi,Vi+Uz-Ul,Uz}U g=Kv yt=1e5;D w4=Ys k Q k<=0||k>=N)R;S x=I[k-1],y=Xo;Zj e=Vr[x]C z=(e&Wn-Jp*((e Ws*Vp)-k4[x]-kj[y]X z<yt)g=k,yt=z;}E t=0;t<3;t W5 k=ga[t];w4(k);nk[ze][t]=X8(k-1);pn[ze][t]=X8(k);}Yb=ze+1;k<=zi Vy Vl<3;j W5 x=nk[k][j]X x>=0&&X8(Y2[x]+1)==pn[k][j])w4(Y2[x]+1)B g>0 Uh=I[g-1],v=I[g]U kb=F j7[u],t8)U n=F c4,nr[v])C qj=ze?-kn:0.,we=Wi kc=ze?-kn-t5*z7:0.;Y w5=ze?t6*z7:0.;q0 yf
,vs;S e5=N,e6=N Jc ui=ze&&!k8;Y Xl=qj,kq=0.;S mv=kb+n;S fb=mv?ni:0;pl::c7 jo[64]U tc=z4.ex(s,g,jo,e4);tc=ky.db(s,g,jo,tc);Y3)Xk ci[136],cj[136],ck[136]U ns=0;Yw*qK=I.Vn,*qJ=Y2.Vn;P sb*TO=Yj,*TP=Yo;Z t=tc;t--;Q5&o=jo[t]X o.i==o.j||o.i==o.j+1)O ci[ns]=o.i;cj[ns]=o.j;ck[ns++]=o.k B fb H pi[12],pj[12],k0[12],k1[12],l0[12],h1[12],use[12]E z0=0;z0<mv;z0 W5 z=kb==n?(z0>>1)+((z0&1)?kb:0):z0,i=g,j=g;if(z<kb)j=qJ[uy[u*24+z]X3];Yt i=qJ[t4[v][z-kb]]+1 Jc in=i>j;P Yu=in?j:i,b=in?i:j;pi[z0]=i;pj[z0]=j;use[z0]=2*Wj i!=j)&(i!=j+1));k0[z0]=in?b:a;l0[z0]=in?a+1:0;k1[z0]=in?a:b;h1[z0]=in?H0:N;}Z t=0,z=0,kl=1;t<fb;t+=2){ci[ns]=ci[ns+1]=pi[z];cj[ns]=cj[ns+1]=pj[z];ck[ns]=V l0[z],k0[z]-kl);ck[ns+1]=F h1[z],k1[z]+kl);ns+=use[z]X++z==mv)z=0,++kl;}}Z t=ns;t&7;t++)ci[t]=ck[t]=1,cj[t]=2;Wx M=Qc{}+524287;Xm sf=Vp*Xy,cf=Kq,pf=qa,sc=.72*z7,sl=z8.x6,li=z8.kb,st=z8.zg,rm=ye;Yw*lk=(Yw*)Vr,*jn=(Yw*)qd;D dd=[](VI x)AL{R Yy(x,VF);}Jj fc=[Hd,q-(q>0?Qc{}+1:Qc{}))U5 q==0?Qc{}+N:x;}Jj wf=[Hd,q+(q==N))U5 q==N?Qc{}+N:x;}Jj mw=[&](VI x,VI y,VI e)AL{VF z=(VF)qx(z8.rf,x)+(VF)qx(z8.bf,y)-dd(e&M)*sl+dd(Qc((VU)e Ws)*2e-6f;z=z>0?z:(VF){}U5 z<li?z:(VF){}+li;};Y3)A L w6[136];A T W3 xd[17];{Xm yt=L(kc)-1e-6f;Qw<ns;t+=8){Wx qE=*(VI*)(ci+t),qI=*(VI*)(cj+t),K=*(VI*)(ck+t),hz=qE<qI?qE:qI,hi2=qE+qI-hz,qG=hz<K?hz:K,qO=hi2>K?hi2:K,qM=qE+qI+K-qG-qO;VI ok=(K!=hz)&(K!=hi2)&~((qG==Vi)&(qO==Uz)&(qM==ga[1])Qh!w.xf)ok&=(df(w.b6,qG)+qO-qM<=8)&(df(w.b5,qM)+qM-qG<=8);Wx x1=fc(qE),y1=wf(qE),x2=fc(qI),y2=wf(qI),x3=fc(K),y3=wf(K);Wx f1=qx(jn,x1*505+y2),f2=qx(jn,x2*505+y3),f3=qx(jn,x3*505+y1);Wx l1=qx(lk,x1),l2=qx(lk,x2),l3=qx(lk,x3);P VU qR=(VU)(f1+f2+f3),qC=(VU)(l1+l2+l3);Wx po=qx(TO,qE),pp=qx(TP,qE);VF w7=rm+dd(Qc(qR&(VU)M)-Qc(qC&(VU)M))*sf-dd(Qc(qR Ws-Qc(qC Ws)*2e-6f-(dd(qx(TO,K)-po)*dd(qx(TP,qI)-pp)-dd(qx(TP,K)-pp)*dd(qx(TO,qI)-po))*cf;if(w.q6)w7+=pf*dd(qx(Jv,qO)-qx(Jv,qG)Qh st){ok&=w7+sc>yt;w7+=st*(mw(x1,y2,f1)+mw(x2,y3,f2)+mw(x3,y1,f3)-mw(x1,y1,l1)-mw(x2,y2,l2)-mw(x3,y3,l3));}*Yq(w6+t)=w7;xd[t>>3]=fd(ok&(w7>yt));}}Qw<ns;t+=8){for(T f=xd[t>>3];f;f&=f-1 Q w6[t+U3(f)]<=L(kc)-1e-6f)O Yw q=t+U3(f),i=ci[q],j=cj[q],k=ck[q],a=F Hj,b=V Hj,qG=F a,k),qO=V b,k),qM=a+b+k-qG-qO;Yw xi=i?qK[i-Jx,yi=i<N?qK[i]:N,xj=j?qK[j-Jx,yj=qK[j],xk=k?qK[k-Jx,yk=k<N?qK[k]:N;P ll po=TO[i],pp=TP[i];q0 h;h.a=qG;h.b=qM;h.c=qO-1;h.dC=(TO[k]-po)*(TP[j]-pp)-(TP[k]-pp)*(TO[j]-po);Zj e1=qd[xi][yj],e2=qd[xj][yk],e3=qd[xk][yi],qR=e1+e2+e3,qC=Vr[xi]+Vr[xj]+Vr[xk];h.p9=S(qR&Y0-S(qC&Y0;h.ua=S(qR Ws-S(qC Ws C w7=ye+h.p9*Vp*Xy-.000002*h.ua-h.dC*Kq;S d=w.zp(h)C nm=Ko(z8.zg Q w7+qa*d+.72*z7<=kc)O w7+=nm=z8.w1(xi,xj,xk,yi,yj,yk,e1,e2,e3,Vr[xi],Vr[xj],Vr[xk])B w7+qa*d<=kc Vj p=H7,h,d,Ys z){R w7<=qa*z+kc;}Qh p==w.q2||w7<=qa*p+kc Ud my=ye+jg(s,h,1,qf)+nm;Y ka=my-qa*p;if(ka<=kc)O array<ll,3>xe{Wk+h.dC,s.Gi+h.p9,s.Ei+h.ua}U ix=ze;Xg ix<=zi&&t7[ix]!=xe)ix++X ix<=zi)O if(ka>0 Q wb.nj(s,h,ka)||!qn(s,h))O D np=ky.ko(s,h,g)X ze&&j2){--j2;if(xu(s,w,h,p*qa,Wb(np);Yi}}ky.w3(np);y9(s,w,h,p);Yi}{D gb=Ys x,S y,Zj e Q x==N||y==N)R 0.;Y q=W8 U5 q-(e&Wn+Jp*((e Ws*Vp);}C g6=V{gb(xi,yj,e1),gb(xj,yk,e2),gb(xk,yi,e3)});ka+=F w5,wz*g6)X ka<=(ui?Xl:qj)Vj x=qK[qG],y=qK[qO-1]X c5-b8[x][y]<vr)ka-=w0*z7;if(ka<=(ui?Xl:qj)||!qn(s,h))O if(ka>qj Q ui)vs=yf,Xl=qj,kq=we;qj=ka;yf=h;we=my;e5=x;e6=y;}X4 h.a!=yf.a||h.b!=yf.b||h.c!=yf.c){vs=h;Xl=ka;kq=my;}kc=V kc,(ui?Xl:qj)-w5);}}Xd yf.b){nl::w2 bv=ky.ko(s,yf,g)X xu(s,w,yf,we,Wb(bv);Yi}b8[e5][e6]=c5;if(vs.b&&!k8){k8=Kh nl::w2 bv=ky.ko(s,vs
,g)X xu(s,w,vs,kq,Wb(bv);Yi}}}}q0 mz;mz.a=Vi;mz.c=Vc;mz.b=ga[1];mz.dC=-Uq;mz.p9=-m.p9;mz.ua=-Jb;y9(s,w,mz,-v);fa={x5,wb.at,c9};Z9}Zu fe{S m0=0,n J,zd J;Zy jy(Ye){++m0 Xh Uh=Xo,v=X8(Vq)X n[u]&&zd[u]==v)n[u]++;Yt n[u]=1,zd[u]=v;}}Y zg Yd P{R n[a]&&zd[a]==b?Ju Y(n[a])/V m0,1)):0.;}}xh;Zu w8{using m4=Zn;Kl M=3841,qL=8192,K=12288,qI=4096;Zu Arc{Xq v,km;Ja nq{S ff,qo;Y w6;Ja Set{m4 xe;S fg;ll wg;m4 h0;Ja Map{Set ps[M+1]U qm=Jt jd[qL]={};Xw Vs[4][qI],qo[4][M+1];Zy x8(){qm=0;Un(jd,0,Y5(jd));Un(Vs,0,Y5 Vs)U4 qg(m4 x){T g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Xg jd[g]&&ps[jd[g]].xe!=x)g=(g+1)&(qL-1)U5 g U4 js(m4 x,m4 h0=0 H&i=jd[qg(x)]X!i){i=++qm;ps[i]={x,-1,0,h0}E b=0;b<4;b++Q5&w=Vs[b][(h0>>(b*12))&(qI-1)];qo[b][i]=w;w=i;}}R i;}}fh[2];nq e7[2][K];Arc fi J[K];Xw p[M]J;m4 xe X1,v2[M],tag J,fj[M]U n=Jt size=3840;Y qz=0.283,qo=qz;w8(){RNG r(93979)E z=0;z<512;z++){xe[z]=(W1&~511ull)|z;if(z<505)tag[z]=W1&~(m4(qI-1)<<((z&3)*12));}}Zy cv(Ye,Y q4 Q q4<qo||n>=size||n>=M-1)R;X7(I.Vn,N,p[n++]);qo+=(.985-qz)/size Wc pw(Z4,Y x0,S wh=0,Y qf=1.){X7(I.Vn,N,p[n])U r=n+1-wh Y1(v2,r,0)Y1(fj,r,0);Map*x=fh,*y=fh+1;nq*u=e7[0],*v=e7[1];x->x8();x->ps[x->js(0)].fg=0;u[0]={N,-1,0}C x6=Xy*Vp;Y qj=Qg;S end=-1,idx=Kv zt=0;D w=[&]Yd{Zj h=qd[a][b]U5(h&Y0*x6-(h Xt;}U by[M]Xh Ld y->x8()K4<r;j W5 v=p[j+wh][k];v2[j]^=xe[v];fj[j]^=tag[v];by[j]=y->js(v2[j],fj[j])U4 q=Jt nd=Xo,vk=k?I[k-Jx;zt+=w(vk,nd)Jk[k]*jc[nd]*qy*qf;Z h=1;h<=x->qm;h++){Set&zq=x->ps[h]X zq.fg<0)O Z b=0;b<4;b++)Z t=y->Vs[b][(zq.h0>>(12*b))&(qI-1)];t;t=y->qo[b][t]){m4 q7=zq.xe^y->ps[t].xe;S z=q7&511 X(z&3)!=b||z>=N||q7!=xe[z]||lo[z]>k||hi[z]<k Ud my=-1e30;S arg Yx i=zq.fg;i>=0;i=u[i].qo U6 f=u[i].w6+w(u[i].ff,z)X f>my)my=f,arg=i;}my-=zq.wg*jc[z]*qy*qf;Set&to=y->ps[t];to.wg=zq.wg+qQ[z]X q>=K)O fi[k][q]={(Xq)z,(Xq)arg};v[q]={z,to.fg,my};to.fg=q;if(t==by[r-1]H zd=Vq<N?I[Vd:N;Y f=my-zt+w(z,zd)-w(nd,zd)X f>qj)qj=f,end=k,idx=q;}++q;}Xd!q)Y6 Ug(Q7;Ug(x,y)B end<0)R;D uj=I;Yb=end;k>=0;k--Q5 a=fi[k][idx];idx=a.km;uj[k]=a.v B zh(uj)&&m6(uj)>s.qD()+Qg Q xr(uj)<=qP)s.x8(uj),Uw X4 qf<2.5&&Zz<x0)pw(s,x0,wh,qf==1.?1.5:2.5);}}};A w8 yg;Zu Flow{Zn w9 J[8]={};Xw km J={},vo J={}U mc=Wi y9=1.,nov=1.,yh=1.,yl=-1.;Zy uk(Ye,Y qt H dif=0,js=0,e8=0 Xh Uh=Xo,v=k==Ui?N:I[Vd;Zn&jd=w9[u][v/64],h=Uu(v&63);dif+=v!=km[u];js+=!(jd&h);jd|=h;e8+=F 12,abs(vo[u]-k));vo[u]=k;km[u]=v B++mc==1)R;Y z=dif+.03*N;y9+=.2*(Y(dif)/N-y9);nov+=.2*(js/z-nov)C fk=X0 e8/(9.*z)-(1.23-.46*qt),-.55,.55);yh=exp(0.5625*fk)C gc=nov;if(yl<0&&qt<jz&&qt>=.18&&gc<0.07){yl=qt;jz=qt;}}}v5;Zu fl{S wi=1,gf=12,e9=5;S rb=2048,u5=5;Y wj=.35,qz=.28;Zu fm{ll q5;Y xe;S td,ka,rc,q7;Ja List{fm a[16]U n,gg;Zy g5(fm q H j=n++;Xg j&&a[j-1].xe<q.xe)a[j]=a[j-1],--j;a[j]=q;}Ja dh{q0 m;S mid=0,q7=Wi q9=0,xe=0;};Xj gh(Y amp,T u2,S u,K1 amp*ph[((u2^T(u*509+v))*0x9e3779b9u)W6];}Yg gi(Ye,P qb&w,S h,K2,Y xn,Y dj,T u2,dh&uj){List zx[41],za[41]U md[2]={};Va x6=Xy*Vp Jc nu=kh+s.G>=1.;Yw f=I[h-1],t=I[h];T zn=qd[f][t]E zr=0;zr<2;zr W5 n=zr?N-h:h;D gj=zr?za:zx;Z vt=0;vt<=F n-1,gf);vt W5 i=zr?h+vt:h-vt;S u=zr?Vf]:J6 X Ur(u,h-1+zr)>8||(!vt&&wi==2))O D&q=gj[md[zr]];q.n=0;q.gg=u X!vt)q.g5({0,0,h,0,0,0});Yt Z jm=1;jm<=F n-vt,e9);jm W5 c=zr?i+jm:i-jm;q0 m;Vi=zr?h:c;Ul=i;Vc=(zr?c:h)-1 X!qn(X5)Y6 S q7=H7,m,w.zp(m),[]Wg{Z9}Qh q7==w.q2 Vj p=c?Kn-Jx,d=c<N?Kn]:N;T v4=qd[p][d]+qd[J6][Vf]];T jj=zr?qd[p][t]+qd[J6][d]:qd[p][Vf]]+qd
[f][d]U g=S(jj&Y0-S(v4&Y0,r=S(jj Ws-S(v4 Ws;ll nv=(Yj[Uz]Jk Qp*(Yo[i]Js[Vi])-(Yo[Uz]Js Qp*(Yj[i]Jk[Vi]);q.g5({nv,g*x6-r*.000002-nv*Kq-q7*qa,c,g,r,q7})B q.n)++md[zr];}}Z Uf<md[0];a++)Z b=0;b<md[1];b++Q5&x=zx[a]Jj&y=za[b]U u=x.gg,v=y.gg X(u==f&&v==t)||(wi==3&&u!=f&&v!=t))O T e=qd[Vz U g=S(e&Y0-S(zn&Y0,r=S(e Ws-S(zn Ws C kr=g*x6-r*.000002+xn;Y ym=gh(dj,u2,Q7 C vu=Q9;Z6<x.n;Um{D&l=x.a[i]X nu&&l.xe+y.a[0].xe<vu)Y6 Vl<y.n;j++Q5&z=y.a[j]X nu&&l.xe+z.xe<vu)Y6 q0 m;Vi=l.td;Vc=z.td-1;Ul=W7+1;m.j=Vb;m.p9=g+l.ka+z.ka;Jb=r+l.rc+z.rc;Uq=l.q5+z.q5;S q7=l.q7+z.q7;Y d=Qt,1,qf)-qa*q7;if(d+xn<=0 Ud q6=d+xn+ym;if(q6>uj.xe)uj={m,h,q7,d,q6},vu=Q9;}}}R uj.mid!=0;}Xi me(Qd,P dh&uj Q5&m=uj.m;S h=uj.mid;D b=I.Zx X Ul<h)rotate(b+Vi,b+Ul,b+h)X m.j>h)rotate(b+h,b+m.j,b+Uz);Hm Wm;w.jy(s,m,uj.q7);}Yg rd(Qd,RNG&r,Vm qa H h=1+Vx(Ui)X x9&&Vx(8)<u5)h=F Ui,Y2[u4[Vx(x9)]]+1);dh a;T u2=W1 X!gi(s,w,h,Kr,pg[u2&4095]/z6,wj/z6,u2,a))Z9 me(s,w,a)X!w.q6)Uw Yi}};Xi jt(Ye){Z Uf<N;++a){ww[a]=-1e9;Z c:q8[a])ww[a]=V ww[a],sv(a,c)V8(a,c)-vi*kj[c]);}}Xi gk(Qd,T qe){xq=!xq;Ug(qQ,jc);Ug(xp,xa);Ug(va,k2);Jq(uu.Zx,uu.Uc);Y4 H l=lo[i];lo[i]=Ui-hi[i];hi[i]=Ui-l;wt[i]={S(qQ Qp,Jf};Ug(k4[i],kj Qp;xc[i]Yx j=0;j<i;j++){Ug(SR[i*N+j],SR[j*N+i]);Ug(vp[Vt,vp[j]Qp;Ug(d8[Vt,d8[j]Qp;Ug(qr[Vt,qr[j]Qp;Ug(b8[Vt,b8[j]Qp;}}Qw<Ve;t W5 a J Y1(a,N,-1)E Z5{S v=V1[t]X v>=0)a[v]=u;}Qj V1[t]=a[u];}qh.pd()Jj re=[&](qc&x){Jq(x.p.Zx,x.p.Uc);x.Wr;};Ug(zl,zs)X xh.m0){fe tj{};tj.m0=xh.m0 Y1(tj.zd,N,-1 V3 a W5 b=xh.zd[a]X b>=0)tj.zd[b]=a,tj.n[b]=xh.n[a];}xh=tj B v5.mc H v4 J Y1(v4,N,N V3 a++){v4[v5.km[a]]=a;v5.vo[a]=Ui-v5.vo[a];}X7(v4,N,v5.km V3 a++){v5.w9[a][N/64]&=~(Uu(N%64))E b=0;b<a;b++Q5&x=v5.w9[a][b/64]Jj&y=v5.w9[b][a/64]X((x>>(b%64))^(y>>(a%64)))&1)x^=Uu(b%64),y^=Uu(a%64);}}}re(s);re(xt);w.x8(s)Xh)Jv[Vd=Jv[k]+w.qO[k];Z6<H2;Um Jq(yg.p[i],yg.p[i]+N)U nw J,ny J;Qj{Yu=Wz,b=Wd E v:xp[u])a=V a,Vb+1)E Wo)b=F b,Vb-1);nw[u]=a;ny[u]=b;}Va w1=.47,dis=.65,q5=.72;Qj Z Vv v++)if(qr[Vz>-100. H i=W7,j=Vb;D mf=[&]Yr k,S d H zb=k-(d<k)C y5=Y((Yj[k]Jk[d])*jc[a]-(Yo[k]Js[d])*qQ[a])*qy;S kl=V 0,V nw[a]-zb,zb-ny[a]))U5 q5*X0 y5,-.4*z7,2.*z7)+dis*z7*Ju.24*kl);}C em=F mf(u,j,i),mf(v,Q6,j));qr[Vz=sv(Q7*Xy-Jp*rv(Q7-.075*d8[Vz-w1*(em+z7*.55*abs(i-j)/N);}j8(Lk);s.Wr;xt.Wr;jt(s);vl(s);}Kl py=32,mg=5;Xf Y m1=.29,fn=1.3;Ww arch(Qd,RNG&r,Vm qa Uh=Vx(N)X x9&&Vx(3)Jr)u=u4[Vx(x9)]U v=ue[u][Vx(32)]X3;if(Vx(3)Jr&&nr[u]){v=u;u=t4[v][Vx(F nr[v],5))]U4 b=W7+1,c=Vb X b+2>c)Kk l=F b,1+Vx(mg)),q=F N-c,1+Vx(mg)Qh Vx(2))l=zs[u]X Vx(2))q=zl[v];Yu=b-l,d=c+q;if(a<0||d>N)Kk bt=V{b+1,Wz-4,Wq-5}),bu=F{c-1,Wd+6,Wl+5}Qh bu<bt)Z9 ll qG=Us,qB=Yj[d]Jk[c],qK=Ux,qJ=Yo[d]Js[c]U Vg[d-1],i=a?Hz-Jx,j=d==N?N:I[d],f=I[b],t=Kn-1];T js=qd[i][f]+qd[t][j]+qd[Vz;T sub=Vr[i]+Vr[u]+Vr[t]+Vr[y]C u7=fn/z6;Y qj=0;fl::dh uj;Z h=bt;h<=bu;h W5 k=I[h-1],z=I[h];T qR=js+qd[k][x]+qd[y][z],B0=sub+Vr[k];q0 m;Jz=b;m.j=c;Vc=d-1;m.p9=S(qR&Y0-S(B0&Y0;Jb=S(qR Ws-S(B0 Ws;Uq=(Yj[h]Jk[b])*qK-(Yo[h]Js[b])*qG+(Yo[c]Js[h])*qB-(Yj[c]Jk[h])*qJ;Y kq=pg[W1&4095]*u7;Y gl=m.p9*Xy*Vp-Jb*2.e-6-Uq*Kq+kq;if(gl+qa*w.zp(m)<=qj)O q0 p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;D no=[]Wg{Z9}U zx=H7,p,w.zp(p),no)X zx==w.q2 Vj za=H7,p2,w.zp(p2),no)X za==w.q2 Ud q7=Qt,1,qf)+kq-qa*(zx+za)X q7<=qj||!qn(s,p)||!qn(s,p2))O qj=q7;uj={m,h,zx+za,q7,q7}B!uj.mid)Z9 fl::me(s,w,uj)X!w.q6)Uw Yi}Zu Drift{Xq lag[32]J;S at=Wi fo=Kv uk(Ye,S n,Y dk,S j4,Y vv,
Y jr H pz=0,x5=at++%n;Y4 Uh=Vf],v=X8(Q6);pz+=lag[x5][u]!=v;lag[x5][u]=v B at<=n)R 1.;Y p3=(pz+.05*N)/(j4+.05*N)C nd=(N*(1.-exp(-vv*8192*n*.46/N))+.05*N)/(dk+.05*N)C rel=X0 p3/nd,.35,2.5)X fo<0)fo=rel;fo+=.17*(rel-fo)U5 pow(fo,jr);}}fp;Zu Purse{Y c J,p J,rg J,bb J;Zy jj(){X7(k4,N,rg);X7(kj,N,bb);X7(k4,N,c);X7(kj,N,p)Wc ft(){X7(rg,N,k4);X7(bb,N,kj)Wc gm(Ye U6 ja=.05;Y u9=.92;Y kz=.1;Z i=1;i<N;i++Uh=J6,v=Vf];T q=qd[Vz C gn=(q&Wn-(q Xt;Y g8=gn-c[u]-p[v]C d=ja*X0 g8,-z7,z7)C r=.5;c[u]+=r*d+kz*ja*(rg[u]-c[u]);p[v]+=(1.-r)*d+kz*ja*(bb[v]-p[v])Q4 y=0;Y4){k4[i]=rg[i]+u9*(c[i]-rg Qp+y*.5;kj[i]=bb[i]+u9*(p[i]-bb Qp+y*.5;}}}vw;Zu Filter{Y vx=-0.9926;Yg wk(Ya,Y gl,Y xn,Y q4,Vm wl,Yg paid,P qb&w,Y qa Q gl+xn<wl-1.78*z7)Z9 D jk=Hu q=qd[x][y]U5(Hv};Yh=Uz;Y d0=jk(a-1,b),d1=jk(H0,c),d2=jk(c-1,a)C h=V{d0,d1,d2}),g=d0+d1+d2-h-F{d0,d1,d2})C q=(gl+xn)/z7;Y xe=(0.37025)*(1.)+(0.1487)*(q4)+(1.2146)*(1./(z6*z7))+(0.09235)*(Ju xn/z7))+(0.4611)*(F 2.,q))+(0.2091)*(h)+(-0.895)*(g)+(-0.2493)*(X0 Uq*Kq/z7,-1.,1.))+(-0.46725)*(Y(q4>=jz))Jj mr=Hu q=Vr[x]U5(Hv}C p0=mr(a-1,a),p1=mr(H0,b),p2=mr(c-1,c);xe+=(1.4348)*(V{p0,p1,p2}));xe-=(0.273175)+.9926;Yg fu=xe>=vx;vx=X0 vx+.0022*(fu-(.72*(.45+q4))*paid),-6.,2.)U5 fu;}}dm;Xj wm=.5;Xi gp(Z4,Vu,Y qv,Y wj=Uy,Y mu0=0.0 U6 iq=wm>0||wj<.5?Xy:1/vg;if(wj>.5&&N>=50)jw(iq);vw.jj();z8.x8()C vy=.12;Va rh=0.11,fv=1,fx=0.982,CH=0.059,fade=.058;Yw wi=1,xs=4,u5=6;Va gq=1.82,m2=.35,pEnd=0.747;b7=2;ep=.6;Y qq=1./vg;jp=29000/(qq*100+Jp);V0){xc[i]Yx Z2++j)vp[Vt=S(jp*(qq*sv(Hj-Jp*rv(Hj));}jp*=qy;Va ri=0.874,tz=1.4,rho=.27,gs=.05;Y fo=-1;S yo J;Y4)yo[Vf]]=X8(Q6)U ul=8;Yw rj=256;ne=1.18;pk=1;ew=7;nf=5;if(N>=50)for(Y&d:ph U6 u=(Xs(1048576)+.5)/1048576.;d=-log(-log(u));}wz=.82;t5=.34;t6=.7;z7=Vp+38*F.01,iq);ug=12;yd=1.63;ni=30;t8=5;jz=.039;Va gt=0.76,rn=1,dn=1.5;Yw tk=8;w0=.30;vr=3;Va ro=2.52;c4=t8;if(c4&&N>=50)zy()C qt=0;Va ramp=ro*1.875,n0=.018;Yw rp=7;yb=4;uf=6;tx=4;ty=su;Z6<4096;Um pg[i]=-log((i+.5)/4096.);ee=13;ub=4;tv=2;su=6;tw=6;ef=1.5;vk=.06;eh=.05 Jc fy=N>=20,q3=wj>0.5;if(q3){Ve=qh.qg=0 Y1(zl,N,1)Y1(zs,N,1)Q4 zm=z7;Y T0=fy?zm*(q3?0.38:0.135):wj*vm(s,q1,1)C Tend=fy?zm*0.055:T0*1e-4;Y z6=Uy/T0,adj=0.0;long zd=Wi qz=Zz X wj>.5)qz-=wm/(1-wm)*(qv-qz)C gu=Uy/V 1e-9,qv-qz);Uw long z9=0,zf=0;qb ji;qc rq;Y ks=Yp U rt=0 Zg P D&jd:xa)rt+=S(jd Xb);P T qe=N<50?0u:(4*rt<N?6:13);Yw fq=15-wi;if(qe)tu(qe),s.Wr;I.reserve(N+16);Yg kt=Qm&&Wk<=qP;if(kt){fill_n(ji.zo,N,4);ji.x8(s);ji.xf=Kh Qj if(Wz||Wd!=Ui)ji.xf=Zq}Y um=Uy;S zz=0;Va ru=(Qm)?j9(s):0.0;Y qa=0.0,qf=Uy;D kd=[&](){kt=false X!Wy)R;D p=p8(I)X zh(p)&&xr(p)<=qP)s.x8(p);Yt s=xt;Wy=0;Uw}U un=0,mid0=0,rx=Wi p4=.625;Y mh=.385;constexpr Y sens=.92,fz=1.1,f0=.28;constexpr S dq=15;RNG gv(q1.s^0xd6b88aa9476ULL);A fl ds;RNG f4(q1.s^0xabb195c18ULL)Zg;;zf++Q(zf&255)Jr U6 t=Zz;c5=1+vr+S(zf>>10)Jn*gu;qt=q4;ug=q4<.44?12:12;ul=q4<.42?10:11;tv=3+(q4<.45?-1:1)*H1(kt&&q4>=mh&&q4<.956&&!(zf&16383)){mh+=.25;vy=q4;vw.ft();gk(s,ji,qe);z4.x5();vw.jj();ks=-1e20;D f5=[](D jd H km J Y1(km,N,-1);Y4)if(jd[i]>=0)km[jd[i]]=i;X7(km,N,jd);};f5(yo);Z7<F dq,fp.at)Vy f5(fp.lag[k])B kt&&q4>=vy){vy=q4+.052;if(q4>=.12&&q4<.959)z8.jy(s,q4);Yt z8.zg=0. B kt&&q4>=m1&&!(zf&(py-1)))Vl<V 1,256/py);j++)z9+=arch(s,ji,q1,z6,Kr)X kt&&ds.wi&&q4>=ds.qz&&q4<.982&&!(zf&(ds.rb-1))&&ds.rd(s,ji,f4,z6,Kr))++z9;if(Qm&&q4>=.08+xh.m0*.15)xh.jy(s)X Qm&&!(zf&16383))v5.uk(s,q4)X
Qm Q!H2&&q4>=yg.qo){vw.ft();jw(Xy);j8(Lk);vw.jj();}yg.cv(s,q4)B Qm&&q4>=p4&&q4<.975&&!Qe){p4+=.085;qc b=xt;Y f=jx;yg.pw(b,qv,V 0,H2-960)Qh jx>f+Qg&&jx-s.qD()+qa*Wy>(qf-1)*(xt.q5-Wk)*qy){s=xt;s.Wr X kt){Wy=0;ji.x8(s);}}Xd N>=20&&(zf&16383)Jr Q!zf||(zf&Xx==0)jt(s);vl(s)B qe Q q4>=.03 Q!(zf&4095))vw.gm(s)B Hl)kk(s,q1)X q3&&(zf&4095)Jr U6 f=s.qD()-qa*Wy;if(f>ks){rq=s;ks=f B(zf&(z4.jf?32767:Xx)Jr Q z4.jf&&Ve==16 Q!(un%8))qh.qg=12+rx++%4;X4!(un%2))qh.qg=6+mid0++%6;Yt qh.qg=un/2%6;}un++;qh.cv(rq,ks);z4.x5();ks=Yp;}Xd(zf&511)Jr Uh=Wj zf>>8)%N);tq(s,u);tq(s,(u+1)%N);ya(s,u);ya(s,(u+1)%N);tt(u,qe);tt((u+1)%N,qe)B q3)qf=Uy+m2*ru*V 0.0,Uy-q4/pEnd);X4 mu0>0.0)qf=Uy+mu0*V 0.0,Uy-1.2*q4)B kt U6 u=q4/fx;if(u>=Uy)kd();Yt{if(zf&&!Wy)++zz;if(zf&&Hl){um=X0 um*exp(.10*(CH*.18-zz/32.0)),.04,4.0);zz=0 X!ji.xf&&(zf X3)Jr)ji.cy(s);}qa=zm*.075*.25*um*pow(2.0/.075,u*u);}Xd fy&&zf&&Hl U6 rate=(z9-zd)/8192.0;Y ry=qe&&q3?fade:0.01;Y vv=gq*(qe?1.2:Uy)*(q3?0.019:0.003)*pow(ry,q4*(1+rh*(1-q4))*fv)U uq=0;Y4 H&h=yo[Vf]],v=X8(Q6);uq+=h!=v;h=v Q4 dk=N*(1-exp(-tz*vv*8192/N))C p3=uq/(dk+.02)X Qm){p3*=v5.yh;if(q4>=f0)p3*=fz*fp.uk(s,dq,dk,uq,vv,sens)B fo<0)fo=p3;fo+=(p3-fo)*rho;Y ja=X0-gs*log(.025+ri*fo+(1-ri)*rate/(vv+1e-6)),-.06,.06);adj=X0 adj+ja,-1.8,Uy);zd=z9;}z6=Uy/(T0*pow(Tend/T0,q4)*exp(adj));}kn=yd/z6;q0 m;Y zt=-H1(qe&&zf%rj==0 Q!t3(Wt,z6,qf,kt?qa:0,zt))O}X4 qe&&(q1.s>>60)<(T)wi Q!((q1.s&7)?er(Wt,xs,u5):so(Wt,xs,u5)))O}X4 qe&&Wj q1.s>>60))<wi+fq Q Wg(q1.s>>48&15)<ul Q!fan(Wt,z6,Kr*F 10,Wy),zt))O}X4!eo(Wt))O}X4!uc(Wt,qe)Ud d=Qt,1,qf)X kt){d+=z8.js(X5 U v4=ji.zp(m)C xn=Jo;D f6=[&](Y wl Q V5||qt<n0)R;Y yp=xn*(ro+qt*qt*ramp)X qt>=jz+.01&&d+yp<=wl&&Wj q1.s>>34)&15)<tk Q d+yp+dn*z7<=wl&&d+xn+1.78*z7<=wl)R;D jk=[&]Yd{if(Qr>=N)R 0.;S Vg[b];Zj e=qd[x][y]U5 W8-(e&Wn+(e Xt;}C g6=V{jk(Vi-1,Ul),jk(Vc,Vi),jk(Ul-1,Uz)});yp=rn*yp+gt*g6 B dm.wk(s,m,d,xn,qt,z6,qf,wl,d+yp>wl,ji,qa)&&qn(X5){zi=qt>=jz?ug:Ko(xu(s,ji,m,d+xn,Kr,zi)){wb.ko(s);++z9 X!Wy)Uw}}}X d+xn+qa*v4<=0){f6(0);O}D jh=Ys x){R d+xn<=qa*x;}U q7=ji.xg(s,m,v4,jh)X q7==qb::q2||jh(q7)Q!V5&&qt>=n0 H z0=I[Vi],z1=I[Ul]U pay=ji.xf?0:ji.qr[Vi]*ji.qw(z0,Vi+Uz-Ul)+ji.qr[Ul]*ji.qw(z1,Vi);f6(qa*(pay-v4));}O}if(wb.nj(s,m,d+xn-qa*q7))O if(!(V5==2?u6(X5:V5?je(X5:qn(X5)Q!V5&&S(q1.s>>50&15)<rp&&sw(s,m,ji,xn,Kr,q1)){z9++X!Wy)Uw}O Xd!V5){Yg rz=Zq if(qt>=jz&&qt<=.953&&d<qa*q7){zi=ug;rz=xu(s,ji,m,qa*q7,Kr,zi)B!rz)y9(s,ji,m,q7)Wp{z3(X5;ji.jy(s,m,q7);}wb.ko(s)Wp{if(d<0&&d+(Jo)<=0)Ka;}z9++X!Wy&&(d>0||kt||qf!=Uy)&&Wk<=qP)Uw}vw.ft();kd();Uw x9=0;}W9;Le/qu);}LX W9;Xi v6(Q!H2){qu=0;R;}V0)Un(zv[i],0,Y5(uint16_t)*N)E r=0;r<H2;++r){P Xw*jd=yg.p[r];Z7+1<N;++k)zv[jd[k]][jd[Vd]++;}qu=H2;}Le/qu);}Zu r3{using m4=Zn;Zu ku{m4 a,b;ku Kf&(ku x V6{a&x.a,b&x.b};}ku Kf|(ku x V6{a|x.a,b|x.b}Wc mt(W4){La|=Uu(k&63)Wc del(W4){La&=~(Uu(k&63))U4 Vs(V6 a?Yn(a):64+Yn(b)U4 pop(Q a H i=Yn(a);a&=a-1;R i U4 i=Yn(b)+64;b&=H0;R i;}Yg has(W4 V6(La>>(k&63))&1 U4 qm(V6 Uo(a)+Uo(b);}Kf Yg(V6 a||b;}};A ku qp(S i){R{i<64?(Uu i)-1:~0ULL,i<=64?0ULL:(Uu(i-64))-1};}Kl M=128,qL=1<<16,W=1024,K=24;Zu Job{S at,to,f7,m3,zq,zd,jm,qv;ll o,p;ku xp,gw;Ja r4{ku w7,tb;S tm,zd;T r5;Y q9;Ja Ed{Y gl,f;T r6;S src;Xq kv;Ja Back{Xq gx,kv;}U xs=244,wn=15,mv=112,dw=6;Y xv=1.;Y em=0.188,ym=.044,f8=.24,disp=.12;S wo[W*(K+8)]C gy=.11,r7=126;Y f9[4096]C gz=.1,mix=1.37,ul=0.81,grip=1;S h2 J={}U r8=5,land=2;Y dx=1.04,ba=.6,uh
=1.4;Qs>wk(Kp H n=F{N,126,mv/2+Xs(mv)}Qh Qu>=ul H qz=Xs(N-n+1)X Xs(5)Jr)qz=Xs(2)?0:N-n Y1(h2,N,1)U5{qz,qz+n}U4 qm=F land,(n+10)/11)C zu=Uk,bc J,my J;S ke J,kr[2]U zx=N,za Yx i=1;i<N;i W5 a=J6,b=Vf]C ev=sv(W0*Xy-Jp*rv(W0;bc[i]=(ev-grip*(k4[a]+kj[b]))/zu+mix*(qu?xl(W0:xh.zg(W0);ke[i-1]=i;}bc[0]=.5;Y g=1.e6;S Vs=Xs(N),Xl=Xs(N)E r=0;r<r8;r W5 i=1+Xs(Ui),a=J6 U g9=F j7[a],14)X!g9 Vj u=q8[a][Xs(g9)]U j=W7 X!j||abs(j-i)<n/6||abs(j-i)>ba*N Ud b=bc[i]+bc[j]+(k4[a]+kj[u]-sv(a,u)*Xy+Jp*rv(a,u))/zu;if(b<g)Vs=i,Xl=j,g=b;}kr[0]=Vs;kr[1]=Xl;Y fuzz=gz*(.5+Qu)C w=uh*F N,V n,S(n*(1+Qu))))E i=1;i<N;++i H d=N;Vl<qm;j++)d=F d,abs(i-kr[j]))C z=(d*qm-.42*n)/w;Y near=z;my[i]=near+dx*bc[i]-fuzz*ph[X9 X3];h2[i-1]=0;}Xz(ke,ke+n-1,ke+Ui,[&]Wh my[a]<my[b];});Z7<n-1;k W5 i=ke[k];zx=F i,zx);za=V i,za);h2[i-1]=1;}zx=V 0,zx-1);za=F N,za+1)X zx<n/6)zx=Ko(N-za<n/6)za=N;R{zx,za}U4 j3=0,n5[qL]={},h3[qL],r9 J,jl[M],n6;T xe[M]C q9[M][M],bd[M],vk[M],x6,zu;ll po[M],pp[M]U pi[M];Job kv[M];Ed u0[W*(K+8)];r4 front[W],t9[W];Back yq[M][W];r3(){RNG gen(212733)Zg D&x:xe)x=gen.qo()Q4 w Yd P{Zj e=qd[a][b]U5(e&Y0*x6-(e Xt Wc dy(Kp,S l,S r,Yg yr){zu=Uk;x6=Xy*Vp;S m=0 Y1(r9,N,-1)E i=l;i<r;H j=Q6;Xg j<r&&!h2[j-1])++j;Job&z=kv[m++];z.at=i;z.to=j;i=j;}n6=m;if(yr)Jq(kv,kv+m);po[0]=pp[0]=pi[0]=0;Z6<m;Um{D&z=kv[i];Yu=z.at,b=z.to;S yt=0,ks=N;V7<b;k++Uh=Xo;r9[u]=i;yt=V yt,Wz-k+a);ks=F ks,Wd-k+a);}z.jm=b-a;z.f7=yr?r-ks-z.jm:yt-l;z.m3=yr?r-yt-z.jm:ks-l;z.o=Us;z.p=Ux X yr)Ug(z.o,z.p);z.zq=I[yr?H0:a];z.zd=I[yr?a:H0];po[Q6]=po[i]+z.o;pp[Q6]=pp[i]+z.p;pi[Q6]=pi[i]+z.jm;jl[i]=i;}sort(jl,jl+m,Vh){R kv[i].m3<kv[j].m3;});Z6<m;Um kv[jl[i]].qv=i;S zp=l?I[l-Jx,qo=r<N?I[r]:N;kv[m].zd=yr?qo:zp;kv[m].zq=yr?zp:qo;D arc=[&]Wh yr?w(b,a):w(W0;}E Uf<=m;a++Uh=kv[a].zd,b=a==m?0:a+1,v=kv[b].zq;Y z=arc(Q7;vk[b]=z;bd[a]=(u==N||v==N)?z*.5:((1-f8)*.5*(z+(yr?kj[u]-k4[v]:k4[u]-kj[v]))+f8*(yr?kj[u]:k4[u]));}Z6<=m;Um{Job&d=kv[i];d.gw={};d.xp={}X i<m)Yb=d.at;k<d.to;k W5 v=Xo E a:(yr?xa[v]:xp[v]))if(r9[a]>=0&&r9[a]!=i)d.xp.mt(r9[a])Q4 j5[K]U nn=0,h4[K]U k=i==m?0:Q6;Vl<=m;j++U6 xg=arc(d.zd,kv[j].zq)-vk[j]+bd[j?j-1:m]-bd[i];q9[Vt=xg/zu;if(qu&&j!=m&&j!=i&&j!=k U6 ns=yr?xl(kv[j].zq,d.zd):xl(d.zd,kv[j].zq)X ns>0.01)xg+=0.12*zu*ns B j==m||j==i||j==k Ud z=xg-disp*zu*(.014*abs(pi[k]-pi[j])+.2*F 4,V{0,kv[j].f7-pi[k],pi[k]-kv[j].m3}))Qh nn==wn&&j5[nn-1]>=z Vj t=F nn,wn-1);Xg t&&j5 Hk<z)j5[t]=j5 Hk,h4[t]=h4 Hk,--t;j5[t]=z;h4[t]=j;nn=F nn+1,wn);}Vl<nn;j++)d.gw.mt(h4[j]);}}Zy b7(Z4,Vu,S l,S r,Yg yr,Y x0){dy(s,q1,l,r,yr)U m=n6;r4*x=front,*y=t9;x[0]={qp(m),qp(m),0,m,0,0}U n=1,qj=-1,ix=Wi ks=1.e-12,yt=-1.;S n7=0,id0=Kv ev=em*zu*(.4+1.2*Qu),eta=ym*zu*1.7*Qu C mz=xv*qy/zu;ev/=zu;eta/=zu;Z6<4096;Um f9[i]=eta*ph[X9 X3];Z7<m&&n;k++Ld S g9=0;j3++U ur[256]={}C floor=yt-gy;ku bg={~qp(Vq).a&qp(m).a,~qp(Vq).b&qp(m).b}K4<n;j++Q5&t=x[j];ku a=t.w7;S w=jl[t.tb.Vs()],us=kv[w].m3,at=t.tm;if(us<at Vj v=t.zd;ku pn={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}U gaps=pn.qm();ku kf=(pn|kv[v].gw)&a;S zn=pn.Vs(Qh zn+1<m&&a.has(zn+1))kf.mt(zn+1)X us==at)kf={},kf.mt(w);Xg kf H i=kf.pop()Jj&z=kv[i]X z.f7>at||z.m3<at||(i!=w&&us<at+z.jm)||(z.xp&a)Vj g=gaps+S(i&&a.has(i-1))+S(a.has(Q6))-H1(g>dw)O ll qM=Ko(i!=zn){ku b=a&qp(i);Xg b Uh=b.Vs()U e;if(u<64){m4 v2=(~b.a)&H5 u)X v2){e=Yn(v2);b.a&=H5 e)Wp{e=64;b.a=0;}}Yt{m4 v2=(~b.b)&H5(u-64));e=64+Yn(v2);b.b&=H5(e-64));}qM+=(pp[e]-pp[u])*z.o-(po[e]-po[
u])*z.p;}}Y d=t.q9+q9[v][i]-qM*mz;ku ff=a;ff.del(i)X ff.a==bg.a&&ff.b==bg.b U6 q5=d+q9[i][Vd X q5>ks)ks=q5,qj=k,n7=j,id0=i;}T h=t.r5^xe[i]U b=(h+xe[i]*13585u)W6;Y fit=d-ev*g+f9[X9&4095]X fit<floor&&n>xs/2&&h!=0 Vj e;if(n5[b]==j3&&u0[h3[b]].r6==h&&u0[h3[b]].kv==i){e=h3[b]X d<=u0[e].gl)O ur[wo[e]]--Wp n5[b]=j3,h3[b]=e=g9++U bin=84+S(X0(fit-yt)*r7,-84.,171.));ur[bin]++;wo[e]=bin;u0[e]={d,fit,h,j,(Xq)i};}}S dw=xs,kw=255;Xg kw>0&&dw>ur[kw])dw-=ur[kw--]X g9>=xs)yt+=(kw-84)/r7;Yt yt=V-2.5,yt-.2);n Yx Uf<g9&&n<xs;a W5 b=wo[a]X b<kw||(b==kw&&--dw<0)Vj j=n++Jj&c=u0[a]U i=c.kv;D&z=kv[i]Jj&t=y[j];t=x[c.src];yq[k][j]={(Xq)c.src,(Xq)i};t.q9=c.gl;t.w7.del(i);t.tb.del(z.qv);t.tm+=z.jm;t.zd=i;t.r5=c.r6;}Ug(x,y)B qj>=0 H ids[M];ids[qj]=id0;ix=n7;Yb=qj-1;k>=0;k--Q5 z=yq[k][ix];ids[k]=z.kv;ix=z.gx;}D p=I;Yu=yr?r-pi[qj+1]:l;Z7<=qj Vy{D&z=kv[ids[yr?qj-k:k]]E j=z.at;j<z.to;j++)p[a++]=I[j]B!zh(p))R;if(xr(p)>qP)xv=F 32.,xv*1.35);Yt{xv=V 1.,xv*.91)X m6(p)>s.qD()+1.e-12)s.x8(p),Uw}}}Zy me(Z4,Vu,Y x0){Xg Zz<x0 Q5[l,r]=wk(s,q1);Yu=r-l;b7(s,q1,l,l+a,Xs(2),x0);}}};Xi bh(Z4,Y qv){Yl>p5(N),ys(N);Yg kg=Kh Xg kg&&Zz<qv){kg=Zq Z Uf<N&&Zz<qv;a++)Z jm=1;jm<=4;jm++)Z dir=0;dir<2;dir++)Z d=1;d<N;d++){q0 m;V5=Ko(dir==0){Jz=a+jm;Vc=Ul+d-1 Wp{Ul=a;Vc=a+jm-1;Vi=a-d B Vi<0||Vc>=N||Ul>Vc)Y6 xy(X5 X Qt,1)>Qg&&xz(X5){z3(X5;kg=Kh}Xd Zz>=qv)Y6 V0 H fs=N,lp=-1;Z v:xa[Vf]])fs=F fs,Vb)E u:xp[Vf]])lp=V lp,W7);p5[i]=fs;ys[i]=lp;}Z Uf+2<N&&Zz<qv;++a H x=Hz],cMax=F{Ui,hi[x],p5[a]-1})E c=a+2;c<=cMax;++c H y=Kn]X lo[y]>a||ys[c]>=a)O q0 m{};V5=1;Jz=-1;Vc=c;v9(X5 X Qt,1)>Qg&&j6(X5){z3(X5;kg=Kh Y6}}}}Uw}Xi bw(qc&xw,U7&v8){qc xx;xx.x8(v8);Yg bi=xw.q5>qP?xx.q5<xw.q5:xx.q5<=qP&&xx.qD()>xw.qD()+Qg;if(bi&&zh(v8)){xw=std::move(xx);qs(xw);}}HX AI VF sum8(U8 s){VF a[4];Z6<4;Um a[i]=Yk(s[2*i],s[K5{0,8,1,9,4,12,5,13})+Yk(s[2*i],s[K5{2,10,3,11,6,14,7,15});Z6<2;Um a[i]=Yk(a[2*i],a[K5{0,1,8,9,4,5,12,13})+Yk(a[2*i],a[K5{2,3,10,11,6,7,14,15})U5 Yk(a[0],a[1],VI{0,1,2,3,8,9,10,11})+Yk(a[0],a[1],VI{4,5,6,7,12,13,14,15});}AI Zy dz(L*o,Xm*t,Yw*ix,S n){Z6<n;i+=8)*Yq(o+i)=(VF)qx(t,*(Wx*)(ix+i));}AI VF vex(VF x){x=x>80.f?VF{}+80.f:x;x=x<-80.f?VF{}-80.f:x;VF t=x*1.44269504f;VI n=Yy(t+200.5f,VI)-200;VF r=(t-Yy(n,VF))*.693147181f;R(VF)((n+127)<<23)*(1+r*(1+r*(.5f+r*(.1666667f+r*(.0416667f+r*.0083333f)))));}AI VF vlg(VF x){VI i=Qc x;VF m=(VF)((i&0x7fffff)|0x3f800000),t=(m-1)/(m+1),q=t*t;R Yy((i>>23)-127,VF)*.693147181f+2*t*(1+q*(.33333333f+q*(.2f+q*.142857f)));}AI L hs(VF s){R s[0]+s[1]+s[2]+s[3]+s[4]+s[5]+s[6]+s[7];}AI L hm(VF s){L x=s[0]E i=1;i<8;Um x=V x,s[i])U5 x;}Zu x7{L hc=50;Kl qH=511;Qn W X1 X1,qF X1 X1,vz X1,es X1,el X1,bx X1,M[512*Hh;L*al,*be,*g,*zn,*tm;U9 n9;S KS=0,K=0;Y3)S ra X1,ca X1 C bj J,hd J,jb=10,zu=1,z2 J,h5 J,qN[Hy,qJ[Hy,mu=1,g0=0,t0=Jt he=0,qg J,k0=-1;Yl>in[Hy,k3[Hy;Zu Pair{Yu,b;U9 f,h;};Zl<Pair>pr;U9 hf,hg;S bk[Hy;Zy bl(Yw*p){qN[0]=0 Xh)qN[Vd=qN[k]+qQ[U0];qJ[N]=0;Yb=N;k--;)qJ[k]=qJ[Vd+jc[U0]Wc d3(Y b){jb=b;Un(W,0,Y5 W);Xm c=jb*.01,d=-Jp*jb/zu;Y4){Qn x X1 K4<512;j++)x[j]=-80;Z Zr x[j]=c*H3)-b;Z Z2 j+=8)*Yq(W[i]+j)=vex(*Yq(x+j))E j=N;j<512;j++)W[Vt=0;W[i][i]=0;}Z6<512;Um Vl<512;j++)qF[j][i]=W[Vt;nh=0 Wc d4(Y ql U6 u=100*ql;Z Zr bj[j]*=zu/u;zu=u Wc qz(Y ql){zu=100*ql;Z7<=N Vy in[k]Uj,k3[k]Uj Wf in[Qq].Z3 j),k3[Jy+1].Z3 j);Yl>fr;K=0 Xh){V9)fr.Z3 Zv)E U1 Q fr.Xr)Zv=K++;Yt Zv=fr.back(),fr.pop_back();}}K=(K+7)/8*8;KS=K%256?K:K+8;Zm z=Zm(KS)*(N+1);n9.X2
5*z+16,0);L*p=n9.Vn;p+=(-Qb)p/4)&7;al=p;be=al+z;g=be+z;zn=g+z;tm=zn+z;bk[0]Yx Zr bk[j+1]=bk[j]+(Jy-Qq+8)/8*8;hf.X2 bk[N]+8,0);hg=hf;pr.clear(V3 a++)Z b:xa[a])if(hi[a]>=lo[b])pr.Z3{a,b,U9((hi[a]-lo[a]+8)/8*8,1),U9((hi[b]-lo[b]+8)/8*8,1)})Y1(bj,N,0.)Y1(z2,N,1.);k0=-1;}L at(W4,S j V6 al[k*KS+Uv*be[k*KS+Uv Wc hh(){Va u=mu*qy/zu;Xj pt[508],pq[508];pt[0]=pq[0]=0 Xh)pt[Vd=pt[k]+qN[k],pq[Vd=pq[k]+qJ[Vd;fill(hg.Zx,hg.Uc,0.f)Jj js=Ys j,P U9&v){L*x=&hg[bk[j]]Ub Zp<v Xb;i J7 a;Z0&a,&v[i],J1;VF b;Z0&b,x+i,32);b+=a;Z0 x+i,&b,32);}}Zg D&e:pr)js(e.a,e.f),js(e.b,e.h)Wf{S l=Qq,h=Jy+1;h5[j]=u*(Jl*(pt[h]-pt[l])+qQ[j]*(pq[h]-pq[l]))/(h-l);hd[j]=bj[j];Xm*x=&hg[bk[j]];L*y=tm+Zv;Yb=l;k<h Vy y[k*KS]=x[k-l];}Qn a0 X1,a1 X1,a2 X1 Y1(a0,512,-1e30f)Y1(a1,512,0.f)Y1(a2,512,0.f);g0=0 Xh){V9)a0[Uv=-1e30f,a1[Uv=a2[Zv]Yx U1)if(Kw>1e-3)a0[Uv=jb*(h5[j]+bj[j]),a1[Uv=jb*u*Jl,a2[Uv=jb*u*qQ[j]X k<=k0)O Xm t=qN[k],q=qJ[Vd;VF x=VF{}-1e30f,*b=Yq(zn+Wa*m=Yq(tm+k*KS)Jm w=(Yq a0)[i]-(Yq a1)[i]*t-(Yq a2)[i]*q+m[i];b[i]=w;x=w>x?w:x;}L c=hm(x);g0+=c Jm y=b[i]-c;b[i]=vex(y<-hc?VF{}-hc:y);}}}Zy jd(S r){dz(M+r*KS,qF[ra[r]],ca,K)Wc h6(S c){Qn t X1;dz(t,W[ca[c]],ra,K)E V2++)M[r*KS+c]=t[r]Q4 g1(Va*l,Y*gr){++he;Y z=g0;Yw n=K/8,s0=V k0,0)E Z2 j J7 x;J0 x[i]=j+i<N?L(jb*(l[j+i]-hd[j+i])):0.f;*Yq(el+j)=vex(x);}Un(es,0,Y5 es)Y1(ra,512,qH)Y1(ca,512,qH)Wf if(Qq<=s0&&Jy>=s0)es[Uv=el[j],Ks=Kt=j;Z V2++)jd(r);Yb=s0;k<N Vy{VF*H9*G=Yq(g+Wa*b=Yq(zn+Wa*e=Yq es,s{}X k>s0||k0<0 Q k>s0)Z U1)es[Uv=el[j];Xv)G[i]=b[i]*e[i]B k==s0){Xv)s+=H6=k0<0?G[i]:(Yq vz)[i]Wp{V9)Lf+Zv*KS,0,K*4)E U1)Ks=j,jd(Zv);U8 qK=Yq(al+(k-1)*KS)E V2 J7 v[8]={};Xm*m=M+r*KS;Xv,m J7 p=qK[i];v[0]+=*Yq m*p;v[1]+=Ue+Qf[2]+=Ue+2*Qf[3]+=Ue+3*Qf[4]+=Ue+4*Qf[5]+=Ue+5*Qf[6]+=Ue+6*Qf[7]+=Ue+7*KS)*p;}s+=qR[r/8]=sum8(v)*G[r/8];}V9)Ho)E U1)Kt=j,h6(Zv);}L t=hs(s);z+=log(t);t=1/t;Xv)H6*=t;}Z c=0;c<K;c++)be[(Ui)*KS+c]=ra[c]!=qH;Yb=Ui;k>s0;k--){Z U1)Ho)E j:k3[k])Kt=j,h6(Zv);Qn hj X1;VF*qR=Yq(be+(k-1)*KS),*x=Yq(be+Wa*G=Yq(g+Wa*y=Yq hj,s{};Xv)y[i]=x[i]*G[i],H6=VF{}E V2 J7 b=y[r/8]X hs(b)Jr)O VF c[8]E q=0;q<8;q++)c[q]=VF{}+b[q];Xm*m=M+r*KS;Xv,m+=8)H6+=*Yq m*c[0]+Ue+Kx[1]+Ue+2*Kx[2]+Ue+3*Kx[3]+Ue+4*Kx[4]+Ue+5*Kx[5]+Ue+6*Kx[6]+Ue+7*Kx[7];}Xv)s+=H6;L t=1/hs(s);Xv)H6*=t;Z U1)Lf+Zv*KS,0,K*4)E j:k3[k])Ks=j,jd(Zv);}Un(bx,0,Y5 bx)Wf gr[j]=Kw>1e-3?-Kw:0,z-=jb*(Kw>1e-3?Kw*l[j]:0);Yb=s0;k<=N;k++Q k>s0)V9)gr[j]+=bx[Uv,bx[Uv=Ko(k==N)Y6 VF*H9*b=Yq(be+Wa*v=Yq bx,s{};Xv)s+=H6*b[i];L t=1/hs(s);Xv)b[i]*=t;if(k>k0)Xv)v[i]+=H6*b[i];}R z/jb;}Kl qL=12;Y sH[qL]J,yH[qL]J,rH[qL]U nh=Wi pw(S bn,Y tol U6 gr J,d J,l2 J,g2 J,f=g1(bj,gr),g8=0;D hl=[&](Va*a,Va*b U6 s Yx Zr s+=a[j]*b[j]U5 s;}E it=0;;it++){g8 Yx Zr g8+=fabs(gr[j]Qh g8<tol||it>=bn)Y6 Y aa[qL]U m=F nh,qL);X7(gr,N,d)E t=1;t<=m;t W5 h=(nh-t)%qL;aa[h]=hl(sH[h],d)*rH[h]Wf d[j]-=aa[h]*yH[h][j]Q4 c=.5/jb;if(m H h=(nh-1)%qL;c=1/(rH[h]*hl(yH[h],yH[h]));}Z Zr d[j]*=c;Z t=m;t;t--H h=(nh-t)%qL;Y b=hl(yH[h],d)*rH[h]Wf d[j]+=(aa[h]-b)*sH[h][j]Q4 gd=hl(gr,d),mx Yx Zr mx=V mx,fabs(d[j])Qh gd<=0 Q!nh)Y6 nh=0;O}Y st=Ju 10/jb/mx),f2=Jt tr=0 Zg;tr<8;tr++,st*=.35){Z Zr l2[j]=bj[j]-st*d[j];f2=g1(l2,g2)X f2<=f-1e-4*st*gd+1e-6*fabs(f))Y6 Xd tr==8 Q!nh)Y6 nh=0;O}S h=nh%qL;Z Zr sH[h][j]=l2[j]-bj[j],yH[h][j]=g2[j]-gr[j]C sy=hl(sH[h],yH[h]Qh sy>Qg)rH[h]=1/sy,nh++;X7(l2,N,bj);X7(g2,N,gr);f=f2;}g1(bj,gr)U5 g8 Wc bo(L kz){A L c[Hh,d[Hh Wf{L*x=&hf[bk[j]];Xm*a=al+Zv,*b=be+Zv;Yb=Qq;k<=Jy Vy x[k-Qq]=k>k0?a[k*KS]
*b[k*KS]:0;}H4&e:pr){P Yu=e.a,b=e.b;if(z2[b]<=1e-3)O Yw la=lo[a],lb=lo[b],ha=hi[a],hb=hi[b];Xm da=1-z2[a]X z2[a]<=1e-3){fill(e.h.Zx,e.h.Uc,1.f);O}L t=0,u=0,q=da,v=da;Xm*ma=&hf[bk[a]],*mb=&hf[bk[b]];Z7<=hb-lb Vy t+=c[k]=mb[k]/e.h[k];Z7<=ha-la Vy q+=d[k]=ma[k]/e.f[k];Xm ti=t>1e-9f?1/t:0,qi=q>1e-9f?1/q:0;Yb=V ha,hb);k>=la;k--Q k<=ha){L&f=e.f[k-la];f+=((ti>0?V 1e-4f,u*ti):1.f)-f)*kz B k>=lb&&k<=hb)u+=c[k-lb];}Yb=F la,lb);k<=hb;k++Q k>=lb){L&f=e.h[k-lb];f+=((qi>0?V 1e-4f,v*qi):1.f)-f)*kz B k>=la&&k<=ha)v+=d[k-la];}}}Zy wp(Y kz){Xj o J,p J;Qn a1 X1={},a2 X1={}Xh){V9)a1[Uv=a2[Zv]Yx U1)a1[Uv=Jl,a2[Uv=qQ[j];o[k]=U0=Ko(k<=k0)O VF x{},y{},*H9*qP=Yq(be+k*KS)Jm w=H6*qP[i];x+=w*(Yq a1)[i];y+=w*(Yq a2)[i];}U0=hs(x);o[k]=hs(y)Q4 t=k0<0?0:t0;Yb=k0+1;k<=N Vy{qN[k]+=(t-qN[k])*kz;if(k<N)t+=o[k];}t=0;Yb=Ui;k>k0;k--){t+=U0;qJ[k]+=(t-qJ[k])*kz;}}Y cb(S qB,S bn,Y tol,L kz U6 e Yx r=0;r<=qB;r++){hh();e=pw(bn,tol)X r<qB)bo(kz),wp(.8);}R e;}Ja Beam{Ky>Zu St{Zn b[WN];L v,ea,qf;S zd;};Xf L NO=-1e30f;Qn nt X1,Oc X1,BT[64][256],LS[513*Hh U LK=0;T W3 P8[256][8];Xm*LP[513];U9 cd;L mb[513];Zl<Zl<T>>yo;U9 cs,zn;Zl<T>ci,n5,hk;U9 sk,ut;Zl<array<L,1>>dum;Y occ=.8;L eps=1e-4,wbe=1,hn=1;ll d5=0,ho=0,dups=0,hp=0,h7=Wi qj=-1,ce=0;Yl>yq,jq;Y v0=Kv x0=0,rs=0,rw=1e-9;S x4=80,RR=1,RS=5;Y RQ=0;Zl<W3>tb;Y RT=3,kt=.3,kz=.6;U9 hq,h8;Qn L1 X1 X1,L2 X1 X1;Zy x8(){ftz()E m=0;m<256;m W5 n=0;J0 if(m>>i&1)P8[m][n++]=i Zg;n<8;)P8[m][n++]=0;}}Zy p6(P x7&G,S zq){Yw KS=G.KS;hq.Xe(Zm(KS)*(N+2)+8);h8.Xe(hq Xb);A L y[Hh,z[Hh Wf{S l=V Qq,zq-1),h=Jy+H1(l>=h)O L s=Jt n=0;Yb=h;k>l;k--Q k<h)s+=G.at(k,j);L q=F 1.f,V 0.f,s));y[n]=V q,eps);z[n++]=V 1-q,eps);}Z6<n;i J7 a;Z0&a,y+i,J1*L(occ);Z0 y+i,&a,32);Z0&a,z+i,J1*L(occ);Z0 z+i,&a,32);}Xv)hq[(h-i)*KS+G.Uv=y[i],h8[(h-i)*KS+G.Uv=z[i];}}Ky>OX Zy c2(x7&G,S W){Yw K=G.K,n8=K/8,n32=(n8+3)/4*4;LK=G.KS;He.mu;yo.X2 N,{}Qh W>9999){H4*v:{&cs,&sk,&ut}Kz(10*W)Zg D*v:{&ci,&hk}Kz(10*W);}p6(G,0);{Xm c=G.jb*.01,d=-Jp*G.jb/G.zu;Y4)Z Zr L2[j][i]=L1[Vt=c*H3)-L(G.jb);}Ji<Qo>>xo,nx;if(W>9999)H4*v:{&xo,&nx}Kz(5*W);xo.X2 1,Qo>{});L qf Yx Zr qf+=Jl;xo[0].qf=qf;xo[0].zd=K;Y3)S ag[Hh,ca[Hh Y1(ag,520,Ku)Y1(ca,520,Ku)C jk=.2,ze=30;L hr=0;Z6<512;Um L1[Ku][i]=L2[Ku][i]=0 Y1(LS+K*LK,K,0.f)C t0=x0>0?Zz:0,cg=0;ll ch=d5;tb.X2 N+1,0)X x4)Yb=0,l=N;k+2<N Vy if(RQ>0?(Ui-k<=RQ*l&&l-(Ui-k)>=5)||l-(Ui-k)>=x4:(Vq)%x4==0)tb[k]=1,l=Ui-k;A Zn pm X1[WN];Zn qL[WN];Yg pc X1;Zu MQ{L sc;T id;};Zl<MQ>mq Xh){Z j:G.k3[k])if(ag[G.Uv==j)ag[G.Hf r=G.Zv;ag[r]=j;Qn t X1;dz(t,L2[j],ca,K)E c=0;c<K;c++)LS[c*LK+r]=t[c];}Z Xp)qL[w]Yx j:G.k3[Vd)qL[G.Zv>>6]|=1ull<<(G.Zv&63);Xm Ts=G.qN[Vd;P Zm n=xo Xb;L bp=0;{S c=0 Qx<n;q+=1+n/64)bp+=xo[q].qf,c++;bp/=c B x0>0&&k>40&&!(k&7)&&d5>ch U6 now=Zz,ms=(now-t0-cg)/(d5-ch),zx=x0-now;Z i=k;i<N;Um if(tb[i])zx-=rs/rw*(N-i-1);W=F 45000.,V 3000.,zx/(N-k)/V ms,1e-9)));}L ht=0,d6=0,dl X1;Xm*be=G.be+k*G.KS,*Hg E V2 W5 j=ag[r];pc[r]=Zq if(j==Ku){nt[r]=NO;Oc[r]=dl[r]=0;O}L w=ly[r]-hn*L(G.jb*(G.bj[j]+G.h5[j]));dl[r]=ln[r]-w;ht+=w;Oc[r]=cc*qQ[j];d6=V d6,Oc[r]);nt[r]=wbe*(be[r]>0?log(be[r]+1e-30f):-69.f)+dl[r]-cc*(Jl*Ts-L(qQ[j])*Jl+qQ[j]*bp)E Xp)pm[r][w]Yx p:xp[j])if(hi[p]>=k Q lo[p]<k)pm[r][G.qg[p]>>6]|=1ull<<(G.qg[p]&63),pc[r]=Kh Yt nt[r]=NO;}}Z g=0;g<n32;g++){L*t=BT[g];t[0]Yx m=1;m<256;m W5 l=U3(m);t[m]=t[m&(m-1)]+(g*8+l<K?dl[g*8+l]:0);}}zn.Xe(n)Y1(mb,K+1,NO);mq Uj;ho+=n Qx<n;q++){K7[q];P T W3*y=(P T W3*)s.b;L a=0,b=
0,c=0,d Yx g=0;g<n32;g+=4)a+=BT[g][y[g]],b+=BT[g+1][y[g+1]],c+=BT[g+2][y[g+2]],d+=BT[g+3][y[g+3]];L x=s.v+ht+((a+b)+(c+d))-cc*(s.ea-Ts)*s.qf,dp=bp-s.qf;Zn m Yx Xp)m|=qL[J2 __builtin_expect(m!=0,0)H cx=0,r Yx Xp){Zn z=qL[J2 z)cx+=Uo(z),r=w*64+Yn(z);}zn[q]=NO;if(cx==1)mq.Z3{x+nt[r]+LS[s.zd*LK+r]+dp*Oc[r],T(q<<9|r)});O}zn[q]=x;x+=V 0.f,dp*d6)X x>mb[s.zd])mb[s.zd]=x;}L Ke=NO,mk[513]E c=0;c<=K;c++Q mb[c]<=NO)O VF x=VF{}+NO;Hw*nz=(U8)nt;Lg+nz[i];x=y>x?y:x;}mk[c]=hm(x);Ke=V Ke,mb[c]+mk[c]);}H4&x:mq)Ke=V Ke,x.sc);Va z2=W/(1-jk);Zm ja=max<Zm>(1,n/min<Zm>(2000,max<Zm>(200,W/16)));L dq=-1e20f;if(Ke<=-1e25f){qj=-1;R;}D bq=[&]Qb q,L th,L*os,T*oi)AL{K7[q];Xm bs=zn[q],dp=bp-s.qf,tp=bs+V 0.f,dp*d6);Xm*p=LP[s.zd]U o=0 Zg;tp+p[0]>th;p+=24){VF sc=bs+*(U8)p+dp*((U8)p)[1];VI sl=((Wx*)p)[2],wd,ix=sl>>5;if(WN<=4){VI bb=*(P VX*)s.b;wd=Yk(bb,ix)Wp J0 wd[i]=((Yw*)s.b)[ix[i]]U m=fd(Qc(sc>th))&~fd(wd<<(31-(sl&31)));VB pb;Z0&pb,P8[m],8);VI pv=Yy(pb,VI);VF a=Yk(sc,pv);VI b=Yk(sl|S(q<<9),pv);Z0 os+o,&a,32);Z0 oi+o,&b,32);o+=__builtin_popcount(m);}R o;}E att=0;;att++,ze*=2){Xm mi=n*20<z2||att>4?-1e20f:Ke-ze;cd.Xe(Zm(K+1)*(K+16)*3+64);L*lp=cd.Vn;lp+=(-Qb)lp/4)&7;Z c=0;c<=K;c++){LP[c]=lp;if(mb[c]>NO){Xm td=mi-mb[c];Zu E2{L k;S r;}e[Hh U m=0;Hw*nz=(U8)nt;if(mk[c]>td)Lg+nz[i]E z=fd(Qc(y>V td,-1e25f)));z;z&=z-1 H r=U3(z);e[m++]={y[r],i*8+r};}Xd m>24)sort(e,e+m,[](P E2&a,P E2&b){R a.k>b.k;});Yt Z a=1;a<m;a++){E2 x=e[a]U b=a Zg;b&&e[H0].k<x.k;b--)e[b]=e[H0];e[b]=x;}Z Uf<m;a+=8,lp+=24)J0{Yg u=a+i<m;lp[i]=u?e[a+i].k:NO;lp[8+i]=u?Oc[e[a+i].r]:0;((S*)lp)[16+i]=u?e[a+i].r:0;}}J0 lp[i]=NO,lp[8+i]=0,((S*)lp)[16+i]=0;lp+=24 B n*20<z2){ze=60;Y6}ut Uj;A L os[1024];A T oi[1024]Ub q=ja/2;q<n;q+=ja Q zn[q]<=NO Vj m=bq(q,mi,os,oi);Z6<m;Um ut.Z3 os Qp;}for(Zm q=ja/2;q<mq Xb;q+=ja)if(mq[q].sc>mi)ut.Z3 mq[q].sc);Zm rk=z2/ja;if(ut Xb>rk+1){Qz+rk,V4;dq=ut[rk];ze=V 4.,1.3*(Ke-dq)+1);Y6 Xd mi<=-1e19f){ze=60;Y6}}P Zm dw=2*Zm(z2)+64*(K+16)+1024;if(cs Xb<dw)cs.Xe(dw),ci.Xe(dw);Zm nc=0;D wq=[&]Qb to){ut.X2 cs.Zx,cs.Zx+nc);Qz+to,V4;dq=ut[to];Zm m=0 Ub c=0;c<nc;c++){cs[m]=cs[c];ci[m]=ci[c];m+=cs[c]>dq;}nc=m;}Qx<n;q++Q zn[q]>NO)nc+=bq(q,dq,&cs[nc],&ci[nc]Qh Kc);}H4&x:mq)if(x.sc>dq){cs[nc]=x.sc;ci[nc++]=x.id;if(Kc)B nc>1.25*z2+64)wq(z2);hp+=nc X!nc){qj=-1;R U4 lg=8;Xg(1u<<lg)<nc*2)lg++;n5.X2 1u<<lg,0);nx.Xe(nc);hk.Xe(nc);sk.Xe(nc);T m=0;Xm bk=hr;L mx=NO Ub c=0;c<nc;c++){P T id=ci[c],r=id&511;K7[id>>9];Yw j=ag[r]X pc[r]){Zn z Yx Xp)z|=pm[r][J2 z)O}Qo>&t=nx[m]E Xp)t.b[w]=(s.b[w]|(r>>6==T(w)?1ull<<(r&63):0))&~qL[w];A P Zn mu_[8]={0x9E3779B97F4A7C15ull,0xC2B2AE3D27D4EB4Full,0x165667B19E3779F9ull,J5,0xA0761D6478BD642Full,0xE7037ED1A0B428DBull,0x8EBC6AF09C88C6E3ull,0x589965CC75374CC3ull};Zn h=r*0xFF51AFD7ED558CCDull;Z Xp)h+=t.b[w]*mu_[w]^h>>29;h^=h>>32;h*=J5;T x=h>>(64-lg),tg=h&255;Xm v=s.v+LS[s.zd*LK+r]-cc*Jl*s.ea-bk;S at=-1 Zg;n5[x];x=(x+1)&((1u<<lg)-1)Q(n5[x]&255)!=tg)O T i=(n5[x]>>8)-1;P Qo>&o=nx[i];Yg e=o.zd==S(r)E Xp)e&=o.b[w]==t.b[w]X e){at=i;Y6}Xd at>=0){dups++X v>nx[at].v)nx[at].v=v,sk[at]=cs[c],hk[at]=(id>>9)<<9|j,mx=V mx,v);O}t.v=v;t.ea=s.ea+qQ[j];t.qf=s.qf-Jl;t.zd=r;hk[m]=(id>>9)<<9|j;sk[m]=cs[c];mx=V mx,v);n5[x]=++m<<8|tg B!m){qj=-1;R;}jk=.7*jk+.3*F.75,1-Y(m)/nc)X m>1.1*W+64){ut.X2 sk.Zx,sk.Zx+m);Qz+W,V4;L c=ut[W];T o=0 Zg T Zp<m;Um if(sk[i]>c)nx[o]=nx[i],hk[o++]=hk[i];m=o;}d5+=m;nx.Xe(m);yo[k].X2 hk.Zx,hk.Zx+m);hr=mx;
xo.Ug(nx)E j:G.k3[k])if(ca[G.Uv==j)ca[G.Hf c=G.Zv;ca[c]=j;dz(LS+c*LK,L1[j],ag,K)B tb[k]U6 a=Zz;d7<WN>(G,k,xo);a=Zz-a;cg+=a;rs+=a;rw+=N-k-1;}}g3<WN>(xo);}Ky>Zy d7(x7&G,W4,Zl<Qo>>&xo){Yw K=G.K;He.mu,Ts=G.qN[Vd;Xm*Hg,*be=G.be+k*G.KS;A L dl X1 U hu X1 Y1(hu,512,-1)Wf if(Qq<=k&&Jy>k)hu[G.Uv=j;Z V2++)dl[r]=hu[r]<0?0:ln[r]-ly[r]+hn*L(G.jb*(G.bj[hu[r]]+G.h5[hu[r]]));U9 sc(xo Xb);L Ke=NO Qx<xo Xb;q++Q5&s=xo[q];L x=s.v-cc*(s.ea-Ts)*s.qf+wbe*log(be[s.zd]+1e-30f)E e=Hp=s.b[e];b;b&=H0)x+=dl[e*64+Yn(b)];sc[q]=x;Ke=V Ke,x)Q4 h9=0;A L bx X1;Un(bx,0,Y5 bx);Un(G.vz,0,Y5 G.vz);G.t0=0 Qx<xo Xb;q++U6 w=kt*(sc[q]-Ke)X w<-12)O w=exp(w)Jj&s=xo[q];h9+=w;G.vz[s.zd]+=w;G.t0+=w*s.ea;Z e=Hp=s.b[e];b;b&=H0)bx[e*64+Yn(b)]+=w;}Z V2++)G.vz[r]/=h9;G.t0/=h9 Y1(G.z2,N,1.)Wf if(Jy<=k)G.Kw=0;X4 Qq<=k)G.Kw=V 0.,1-bx[G.Uv/h9);G.k0=k;G.nh=Wi dt=G.t0-G.qN[Vd E m=Vq;m<=N;m++)G.qN[m]+=dt*Y(N-m)/(N-k-1.);G.cb(RR,RS,RT,kz);p6(G,Vq);}Ky>Zy g3(Zl<Qo>>&xo){Yl>id(xo Xb)Ub Zp<id Xb;Um id[i]=i;S kp=min<S>(id Xb,60);Xz(id.Zx,id.Zx+kp-1,id.Uc,[&]Wh xo[a].v>xo[b].v;});qj=v0=-1;Z q=0;q<kp;q++){Yl>r(N);T c=id[q];Yb=N;k--;){T x=yo[k][c];r[k]=x&511;c=x>>9 Q4 g=0,e=0,t=0,co=ju Xh Q k)g+=sv(r[k-1],r[k]),e+=rv(r[k-1],r[k]);co+=t*jc[r[k]];t+=qQ[r[k]]Q4 f=(kh+g)/(kh+100.*(Ui))*100*exp(-co*qy-Jp*e)X f>v0)v0=f,jq=r,ce=g;if(co<=qP&&f>qj)qj=f,yq=r;}}Zy go(x7&G,S W){G.K<=128?c2<2>(G,W):G.K<=256?c2<4>(G,W):c2<8>(G,W);}};Xj KMX=.3;A x7 gd;A Beam bm;Ww hv(qc&xo,Y x0 U6 warm=wm;wm=0;Yl>p(N);Y4)p[i]=i;sort(p.Zx,p.Uc,[]Yr b H x=lo[a]+hi[a],y=lo[b]+hi[b]U5 x<y||(x==y&&a<b);});gd.qz(1/(kh+88.*(Ui))Qh gd.K>(gd.pr.Xr?KMX+.2:KMX)*N)Z9 bm.x8();gd.bl(p.Vn)C Ke=-1;H8<6;xd++Q xd){gd.bl(bm.jq.Vn);gd.k0=-1 Y1(gd.z2,N,1.);gd.d4(1/(kh+bm.ce));}gd.d3(20);gd.cb(xd?3:6,12,8,.6);bm.x0=xd?x0:0;Z w=xd?30000:100;;w*=10){bm.go(gd,w)X!bm.jq.Xr||w>3000)Y6 Xd bm.jq.Xr)Y6 if(bm.qj>Ke){Ke=bm.qj;xo.x8(bm.yq);qs(xo)B(xd&&Ke>0)||Zz>x0)Y6 if(bm.qj<0)gd.mu*=1.5;}bm.yo Uj X Ke>0)wm=warm;R Ke>0;}LX Kg>kx;S main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Va TL=atof(envs("ROUTE_TL","4.75"));RNG q1(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);bz();N We;L0=zj();qP=zj();Qv.K0;qQ.K0;jc.K0;cl.K0;kh=0;Y4){Qv[i]=m5();qQ[i]=zj();jc[i]=zj();cl[i]=zj();kh+=Qv[i];ju+=jc[i]*L0+qQ[i]*cl[i];}SR.X2(Zm)N*N,0)Kd=F v7(),100000u)Kd|=F v7(),1000u)<<17;S M We;xa.X2 N,{});xp.X2 N,{})E e=0;e<M;e++Uh We-1,v We-1;xa[u].Z3 v);xp[v].Z3 u);}lo.K0;hi.K0;Y4){lo[i]We-1;hi[i]We-1;}{Yl>xe(N),mz(N);kx.K0;Y4)kx[i]=i;J4 jv(a)>jv(b);});Y4)xe[kx[i]]=F hi[kx[i]],V lo[kx[i]],i))*512+i;J4 xe[a]<xe[b];});Y4)mz[kx[i]]=i;D o=qQ,p=jc;D l=lo,h=hi;D a=xa,b=xp;D q=SR;Y4 Uh=kx[i];qQ[i]=o[u];jc[i]=p[u];lo[i]=l[u];hi[i]=h[u];xa[i]=a[u];xp[i]=b[u]E&x:xa[i])x=mz[x]E&x:xp[i])x=mz[x]Wf SR[Qb)i*N+j]=q[Qb)u*N+kx[j]];}}qA=kh+100.0*(Ui);qy=Uy/(Y)qP;ki();Y4)wt[i]={S(qQ Qp,Jf}C mj Yx Uf<N;a++U6 m Yx b=0;b<N;b++)m=V m,sv(W0);mj+=m;}vg=V Uy,kh+0.7*mj);ed=.15;y4();jw(Uy/vg);z5();Yl>eb=vf([](S,K1 jv(v);}Qh eb.Xr||!zh(eb)){Zl<W3>cz(N,0);eb Uj;b3(cz,0,&eb)B!zh(eb))R 1;qc xo;xo.x8(eb);qs(xo)X N>=2 Q N>=12&&!hv(xo,TL*.5))for(;xo.q5>qP&&Zz<TL*.9;){qc a=xo;u8(a,q1,F TL*.96,Zz+TL*.065)Qh a.q5<xo.q5)xo=a;}{S v1=0;V0)v1+=hi[i]-lo[i];z4.jf=v1>.26*N*N&&M<2*N Jc uh=wm==Wi vu=!uh?.95:N>=150&&v1>.22*N*N&&M<3*N?.91:.82;gp(xo,q1,TL*(N<50?.962:vu),.7);xo=Qe?xo:xt;if(N>=50&&!Qe U6 tm=Zz X H2)yg.pw(xo,F TL*(uh
?.945:.985),tm+TL*0.05)Qh uh){v6()C br=jx;A r3 w;w.me(xo,q1,TL*.98)X H2&&jx>br+Qg&&Zz<TL*.990){xo=xt;yg.pw(xo,F TL*.992,Zz+TL*0.015),V 0,H2-960));}}}}qc s=Qe?xo:xt;bh(s,TL*0.994)X!Qe&&Zz<TL){s=xt;bh(s,TL);}}U7&k3=(!Qe&&zh(xt.p)&&xr(xt.p)<=qP)?xt.p:xo.p;string hj Xh){hj+=to_string(kx[k3[xq?Ui-k:k]]+1);hj+=Vq<N?' ':'\n';}fputs(hj.c_str(),stdout)U5 0;}
