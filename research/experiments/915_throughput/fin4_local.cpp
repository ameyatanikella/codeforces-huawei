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
using namespace std;using ll=long long;static chrono::steady_clock::time_point T_START;static clock_t CPU_START;static bool CPU_BUDGET=false;typedef int VI __attribute__((vector_size(32)));typedef unsigned VU __attribute__((vector_size(32)));typedef float VF __attribute__((vector_size(32)));typedef short VH __attribute__((vector_size(32)));typedef long long VL __attribute__((vector_size(32)));typedef char VC __attribute__((vector_size(32)));typedef short VS __attribute__((vector_size(16)));typedef unsigned char VB __attribute__((vector_size(8)));typedef int VX __attribute__((vector_size(32),aligned(4)));
#define AL __attribute__((always_inline))
#define AI AL static inline
#if defined(__x86_64__)
#if !defined(__clang__)
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
#endif
AI VI qx(const void*p_,VI i_){return(VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},4);}AI VI fp(const void*p_,VI i_){return(VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},2)<<16>>16;}AI unsigned y4(VI x_){return __builtin_ia32_movmskps256((VF)x_);}AI bool nb(VH x_){return __builtin_ia32_ptestz256((VL)x_,(VL)x_);}AI void ftz(){__builtin_ia32_ldmxcsr(0x9fc0);}AI unsigned halves(VH x_){return __builtin_ia32_pmovmskb256((VC)x_);}AI int peak16(VH x_){VS a_=__builtin_shufflevector(x_,x_,0,1,2,3,4,5,6,7),b_=__builtin_shufflevector(x_,x_,8,9,10,11,12,13,14,15);a_=a_>b_?a_:b_;return 32767-(unsigned short)((VS)__builtin_ia32_phminposuw128(32767-a_))[0];}
#else
AI VI qx(const void*p_,VI i_){VI r_;for(int l_=0;l_<8;l_++)r_[l_]=((const int*)p_)[i_[l_]];return r_;}AI VI fp(const void*p_,VI i_){VI r_;for(int l_=0;l_<8;l_++)r_[l_]=((const int16_t*)p_)[i_[l_]];return r_;}AI unsigned y4(VI x_){unsigned r_=0;for(int l_=0;l_<8;l_++)r_|=unsigned(x_[l_]<0)<<l_;return r_;}AI bool nb(VH x_){VL y_=(VL)x_;return!(y_[0]|y_[1]|y_[2]|y_[3]);}AI void ftz(){}AI unsigned halves(VH x_){unsigned r_=0;for(int l_=0;l_<16;l_++)r_|=(x_[l_]?3u:0u)<<2*l_;return r_;}AI int peak16(VH x_){int r_=x_[0];for(int l_=1;l_<16;l_++)r_=x_[l_]>r_?x_[l_]:r_;return r_;}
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
#define R for(int
#define Y double
#define S int
#define Z return
#define H const
#define O static
#define Zg ;for(
#define T continue;
#define F float
#define Zj uint32_t
#define D unsigned
#define Zl vector
#define Zm size_t
#define Zn uint64_t
#define Zo j=0;j<N;j++)
#define Zp false;
#define X ;if(
#define Zr i=0;i
#define P [505]
#define Zt qj[j]
#define Zu struct
#define B auto
#define V s.p
#define Zx void
#define Zy begin()
#define Zz memcpy(
#define Z0 j=0;j<N;
#define Z1 u=0;u<N;u++)
#define Z2 inline
#define Z3 push_back(
#define Z4 qc&s
#define Z5 k=0;k<N;k++)
#define Z6 R Zr
#define A Z Zp
#define J ){S
#define Z9 H Z4,H qt&m
#define Ya Z4,H qt&m
#define Yb H Z4
#define Yc Z true;
#define Yd S a=m.a,b=m.b,c
#define I ;R
#define Yf H S
#define Yg __builtin_shuffle
#define Yh s.PO
#define Yi (VF*)
#define Yj bool
#define Yk R k
#define Yl -numeric_limits<Y>::infinity()
#define Ym alignas(32
#define Yn s.PP
#define Yo s.q3
#define Yp =0;R
#define Q ){if(
#define Yr __builtin_convertvector
#define Ys 524287)
#define Yt Zl<S
#define Yu elapsed()
#define Yv else
#define Yw while(IN[IP]>='0'&&IN[IP]<=
#define Yx a=m.a,b=m.b,c
#define Yy (S a,S b)
#define Yz break;
#define Y0 fill_n
#define Y1 sizeof(S)
#define L min(
#define Y3 O Z2
#define U ;S
#define Y5 constexpr
#define Y6 Z6<N;i++
#define Y7 H F
#define Y8 .size()
#define M ;}if(
#define E max(
#define Xb [&](S
#define Xc }if(
#define Xd resize
#define Xe empty()
#define Xf O Y
#define Xg r.qh
#define Xh [512]
#define Xi >>19)
#define Xj w=0;w<WN;w++
#define Xk O Zx
#define Xl O S
#define Xm V[k]
#define Xn Z6<n;i++
#define Xo 131071)
#define Xp s.at
#define Xq qg.ql
#define Xr &65535
#define C ;Y
#define Xt assign(
#define Xu Y zn,Y qf,Y
#define Xv i++)
#define Xw clamp(
#define Xx H Y
#define Xy copy_n
#define Xz int16_t
#define X0 nth_element
#define X1 s.qn
#define X2 u][v]
#define X3 qg.qp[u]
#define X4 s,m)
#define X5 Yo[v]
#define X6 Yv if(
#define X7 short
#define X8 m.c
#define X9 k+1]
#define Va x=V[a],y=V
#define Vb v=0;v<N;
#define Vc Xi*.000002
#define Vd data()
#define Ve m.a
#define Vf (IN[IP++]-'0')
#define Vg V[i
#define Vh s,m
#define Vi __builtin_ctz
#define Vj k+1
#define Vk s.zu
#define Vl ;k++)
#define Vm uint16_t
#define Vn zi.qh
#define Vo IN[IP]==
#define Vp i][j]
#define Vq Xb i,S j
#define Vr r=0;r<K;r
#define Vs )I a=0;a<N;
#define Vt ph.end(),greater<F>())
#define Vu zi.qp()
#define Vv while(
#define Vw *X1-0.002*rv
#define Vx R j:kc[k]
#define Vy __builtin_ctzll
#define Vz Y3 Yj
#define V0 Zg Zm
#define V1 *Yi(m
#define V2 >>32)
#define V3 template
#define V4 second
#define V5 R j
#define V6 m.dC
#define V7 m.b
#define V8 Yb,RNG
#define V9 m.xe
#define Ua O Y5 S
#define Ub qb::qu
#define Uc 0,sizeof
#define Ud Yk=a;k
#define Ue I k=0;k
#define Uf Zt]
#define Ug qp()
#define Uh N-1
#define Ui .001*X1
#define Uj swap
#define Uk .001
#define Ul )T Y
#define Um X8+1
#define Un .clear()
#define Uo j:in[k]
#define Up Z4,qb&w,RNG&r,Xu qa
#define Uq ;s.q9+=V6;s.Gi+=m.pk
#define Ur qf,qa
#define Us p[k]
#define Ut memset
#define Uu s.q9
#define Uv H VF*
#define Uw Zl<F>
#define Ux k*KS),
#define Uy 1.0
#define Uz (H VH*)
#define U0 =(S)zd()
#define U1 s.Ei+=m.pl;s.kq();
#define U2 J u
#define U3 I Zo
#define U4 >>17)
#define U5 S((
#define U6 hi[v]
#define U7 v:xt[u]
#define U8 Z6<N;++i
#define U9 ]X v<0)A
#define Wa uz[v][Xg(L nr[v]
#define Wb >>16
#define Wc lo[v]
#define Wd ze(0,Uh)
#define We ){Y
#define Wf ;}Zx
#define Wg m.pk
#define Wh m.pl
#define Wi ;}Yv
#define Wj )T S
#define Wk hi[u]
#define Wl Yk=0;k
#define Wm s,zi,m
#define Wn v=0;Yw'9')v=v*10
#define Wo x=V[p1],y=V[p2
#define Wp O Yj
#define Wq A S
#define Wr H VI
#define Ws xs.qy
#define Wt Yo[u]
#define Wu qv(s);
#define Wv Yh[b]-Yh[a]
#define Ww Yn[b]-Yn[a]
#define Wx 0;Y
#define Wy R Vb v++
#define Wz Ur,q2-1)){je.yx
#define W0 Yy{Z(a<0||b<0)
#define W1 ;H Zj qP=524287u;Wg=U5 n1&qP)
#define W2 -Yh
#define W3 S a,S
#define W4 [i])
#define W5 KS)*p;v
#define W6 xw(Vh,1,qf)
#define W7 Uk+38*L.01,X1)
#define W8 first
#define W9 ;Z
#define Qa R Z1
#define Qb -Yn
#define Qc ;memmove
#define Qd ;}S
#define Qe (Zj)
#define Qf H Yt>
#define Qg end()
#define Qh Ym)F
#define Qi St<WN
#define Qj lo[u]
#define Qk u,v)
#define Ql lo[j]
#define Qm xr[j]
#define Qn V5=0;j
#define Qo (q4&16383)
#define Qp V0 q=0;q
#define Qq J p1=Ve,p2=X8
#define Qr X0(ph.Zy,ph.Zy
#define Qs J Yx=m.j,d=Um
#define Qt Y)Gi*0.001;qH=(Y)Ei*0.001
#define Qu ;Wh=U5 n1 Xi+(n2 Xi+(n3 Xi
#define Qw Wh+=U5 t U4+(z U4)-U5 l U4
#define Qx {0,1,2,3,4,5,6
#define Qy S(xr W4,Xz(lo W4,Xz(hi W4
#define Qz (Zm
#define Q0 vz[Xg(xa)]
#define Q1 (Vj)*G.KS]
#define Q2 t=0;t<ns;t+=8)
#define Q3 E 0.,v8.z9-te)-td-1.e-12
#define Q4 qt&m
#define Q5 ;}Y3 Zx
#define Q6 qt m X!jr(Wm)Ul d=xw(Vh
#define Q7 Vq Q i<0||j==N)Z 0.;S
#define Q8 top
#define Q9 O Zl
#define Ja (Y
#define Jb H{Z
#define Jc (S)(((Zn
#define Jd 2*i+1],VI
#define Je ;Z6<K/8;Xv{VF
#define Jf -U5 o1 Xi+(o2 Xi+(o3 Xi
#define Jg X t>za)Yz Y q0=(t-qz)
#define Jh sr(Qk&Xo+((sr(Qk U4<<19
#define Ji zo>=0?zo:k2[Vu&4095]/zn
#define Jj char
#define Jk )X
#define Jl 1ULL<<
#define Jm S k
#define Jn ;}Y
#define Jo if(k
#define Jp 0;S
#define Jq L 1.,
#define Jr w.q1
#define Js hi[j]
#define Jt *(VI*)
#define Ju ji.p.Xe
#define Jv Z6<8;Xv
#define Jw y==x||y==x+1
#define Jx vx[x]+vd[y]-
#define Jy w]&~s.b[w]X
#define Jz 0xD6E8FEB86659FD93ull
#define J0 ==0
#define J1 ++J
#define J2 +=8){VF
#define J3 w.zg(m)
#define J4 SR[Qz)a*N+b]
#define J5 T if(!js(X4)T x5(X4
#define J6 Z9 J Yx=X8,ds=b-a,dw
#define J7 Wg+=U5 t&Xo+(z&Xo)-U5
#define J8 nc>2*Zm(zw)+256)ye(zw
#define J9 V0 Zr<Qz)N*N;Xv SR[i]
#define Ka Y3 Y
#define Kb I Z1
#define Kc S u
#define Kd P P
#define Ke O F
#define Kf 520]
#define Kg 32)
#define Kh R Zo
#define Ki qd[X2
#define Kj ){B
#define Kk r.Ug
#define Kl ra[Uf
#define Km ca[Uf
#define Kn xo::qH
#define Ko 1]:N
#define Kp zw[j]
#define Kq KS)*c
#define Kr V3<S WN
#define Ks )v->reserve
#define Kt S v){Z
#define Ku Y qf,Y qa
#define Kv I j=0;j
#define Kw p9+(b-a)
#define Kx H Qi>&s=xm
#define Ky w=0;w<W;w++
#define Kz a=0,b=0,c=0
#define K0 A V9=2;Ve=a;V7=b;X8
#define K1 56&15)<vy&&na)u=xv[(
#define K2 &](VI q)AL{VI x=qx(qJ
#define K3 W9(Jx(q&Ys*Ui+(q Vc)
#define K4 Y7 cc=G.xq*qw/G.j5*G
#define K5 ly=&e4[Q1,*ln=&rp[Q1
#define K6 a,b)
#define K7 [n++]
#define K8 jb[u]
#define K9 Vg-1]
#define Ha i,j)
#define Hb (q4&8191)J0
#define Hc ++z5){U8 We qm=-1e6
#define Hd 0;r<2;r++){H X7 sh
#define He if(Km==j)Km=qH,rn(Zt
#define Hf 0;e<WN;e++)for(Zn b
#define Hg U5 o1&qP)+(o2&qP)+(o3
#define Hh ;J7 l&Xo+(h&Xo);Qw+
#define Hi v=ky[u][Xg(Kg]Xr;if
#define Hj Q7 x=Vg],y=V[j];D
#define Hk i,Kg;a=sj(a)*F(occ
#define Hl Uv l=(Uv)(LS+c*LK),
#define Hm .002
#define Hn copy
#define Ho ;B
#define Hp R t
#define Hq 506]
#define Hr };Zu
#define Hs V[c
#define Ht ;H Yj
#define Hu w.qy
#define Hv jw&&q0
#define Hw for(B
#define Hx &&Xq>=4
#define Hy qS[i]
#define Hz getenv("ROUTE_TL")
#define H0 pair<S,S
#define H1 R z5=0;z5
#define H2 v4.xz(s)
#define H3 F(sv(Ha)+d*F(rv(Ha
#define H4 s.ze(Ve,X8
#define H5 Z4,qb&w,H
#define H6 qS=Yi(al+Ux
#define H7 f&=f-1){Yf
#define H8 *qw,-0.5*zj,2.0*zj
#define H9 i=Uh;i>=0;i--U2=pn
#define La Q2{Wr qG=Jt(ci+t),qK
#define Lb AL{Yf i=ci[q],j=cj
#define Lc if(Kl==j)Kl=qH,Ut(qP
#define Ld Uf=Kn;V5:G.in[k]J
#define Le Z6<n8;Xv{VF y=l[i]
#define Lf [i]-vx[j]:qo[Vp-vd
#define Lg ;Zj l=sr(x,v),h=sr
#define Lh ,z=sr(y,v)Hh(h U4)
#define Li Hp=ns;t&7;t++)ci[t
#define Lj Jt(cj+t),K=Jt(ck+t
#define Lk jv+xw(s,h,1,qf)+k6
#define Ll s);z2();mf(qe);zr(
Zu RNG{Zn s;explicit RNG(Zn x):s(x?x:88172645463325252ULL){}Zn Ug{s^=s<<13;s^=s>>7;s^=s<<17;Z s Jn uni(){Z(Ug>>11)*(Uy/9007199254740992.0)Qd qh(S n){Z(S)(((Ug V2*(Zn)Qe n)V2;}};Q9<Jj>IN;O Zm IP=0;Xk fe(){IN.Xd(1<<22);Zm jy=0 Zg;;Q jy==IN Y8)IN.Xd(IN Y8*2);Zm r=fread(IN.Vd+jy,1,IN Y8-jy,stdin)X r==0)Yz jy+=r;}IN.Xd(jy);IN.Z3 0);}Xk um(){Vv IN[IP]&&(Vo' '||Vo'\n'||Vo'\r'||Vo'\t'||Vo'\v'||Vo'\f'))IP++;}O ll zd(){um();ll Wn+Vf;Z v;}O Zj vg(){um();Zj Wn+Qe Vf;v*=1000;if(Vo'.'){IP++;Zj zj=100;Yw'9'){v+=zj*Qe Vf;zj/=10;}}Z v;}Xf wu(){um()C Wn+Vf X Vo'.'){IP++C f=0.1;Yw'9'){v+=Vf*f;f*=0.1;}}Z v;}Xl N;O ll L0,qQ;Q9<Y>Qv;Q9<ll>qR,xr,dj;Q9<Zj>SR;Q9<Yt>>xt,kh;O Yt>lo,hi;Xf jm,qB;Y3 Zj sr W0?0u:J4;}Ka sv W0?0.0:Ja)(J4&0x1FFFFu)*0.001;}Ka rv W0?0.0:Ja)(J4 U4*0.001;}Ka wf(Y G){Z qB==0?0.0:log(E jm+G,1e-12));}Xf qw=Uy;Ka wg(Y G,Y qn,Y dG Q qB==0)Z 0.0;if(qn>Uy||jm+G+dG<Uy)Z wf(G+dG)-wf(G)C x=dG*qn;if(x>=0.05||x<=-0.05)Z wf(G+dG)-wf(G)W9 x*(Uy-x*(0.5-x*(Uy/3.0-x*0.25)));}Ka un(Y z We zc=z>-20.0?z:-20.0;zc=zc<0.0?zc:0.0;int32_t wv=(int32_t)(12102203.0f*(F)zc+1064986823.0f);F r;Zz&r,&wv,sizeof r)C v=z>-20.0?Ja)r:0.0;Z z>=0.0?Uy:v;}Wp zz;O ll jg;O ll jo(Qf&p){ll su=0,c=jg;R a:p){c+=xr[a]*su;su+=qR[a];}Z c;}Xk yf(Qf&p,ll&Gi,ll&Ei){Gi=Ei=0;Yk=0;Vj<N Vl{Zj v=SR[Qz)Us*N+p[X9];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Xk dk(Qf&p,Y&G,Y&qH){ll Gi,Ei;yf(p,Gi,Ei);G=(Qt;}Xf dm(Qf&p We G,qH;dk(p,G,qH)W9 wf(G)-Ja)jo(p)/Ja)qQ-0.002*qH;}Wp xd(Qf&p Q(S)p Y8!=N)A Yt>q3(N,-1)I Z5{if(Us<0||Us>=N||q3[Us]!=-1)A q3[Us]=k;}Qa{if(q3[u]<Qj||q3[u]>Wk)A R U7)if(q3[u]>=q3[v])A}Yc}Zu rt{S o,p;Xz e,l;};O rt yg P;O Yt>pn;Xl ki=0;Q9<Zn>kj,kb;Vz ww Yy{Z(kj[Qz)a*ki+(b>>6)]>>(b&63))&1ULL;}Vz wx Yy{H Zn*da=&kb[Qz)a*ki],*ab=&kj[Qz)b*ki]I w=0;w<ki;++w)if(da[w]&ab[w])Yc A}Vz ps Yy{Z a!=b&&!ww(K6&&E lo[a]+1,lo[b])<=L hi[a]+1,hi[b])&&!wx(K6;}CW Xk jz(){Yt>kk(N,0)Kb R U7)kk[v]++;pn Un;Yt>st;Qa if(!kk[u])st.Z3 u);Vv!st.Xe U2=st.back();st.pop_back();pn.Z3 u)I U7)if(--kk[v]J0)st.Z3 v)Qd W=(N+63)/64;ki=W;Zl<Zn>wy(Qz)N*W,0),c4(Qz)N*W,0)I H9[i]I U7){wy[Qz)u*W+v/64]|=Jl(v%64)I Ky)wy[Qz)u*W+w]|=wy[Qz)v*W+w];}}Y6 J v=pn[i]I u:kh[v]){c4[Qz)v*W+u/64]|=Jl(u%64)I Ky)c4[Qz)v*W+w]|=c4[Qz)u*W+w];}}kj=c4;kb=wy;B yh=[&](H Zl<Zn>&bs,Kc){Yt>kc;R Ky){Zn x=bs[Qz)u*W+w];Vv x J b=Vy(x);kc.Z3 w*64+b);x&=x-1;}}Z kc;}I round=0;round<4;round++){Yj jp=Zp R H9[i];Yt>d=yh(wy,u)X d.Xe)T Yt>hs;R v:d)hs.Z3 U6);sort(hs.Zy,hs.Qg)U qm=Wk V0 k=0;k<hs Y8 Vl qm=L qm,hs[k]-(S)(Vj)Jk qm<Wk){Wk=qm;jp=true;}}Y6 J v=pn[i];Yt>a=yh(c4,v)X a.Xe)T Yt>ls;R u:a)ls.Z3 Qj);sort(ls.rbegin(),ls.rend())U qm=Wc V0 k=0;k<ls Y8 Vl qm=E qm,ls[k]+(S)(Vj)Jk qm>Wc){Wc=qm;jp=true;}Xc!jp)Yz}}Wp ff(H Zl<Jj>&kl,S qz,Yt>*kc=nullptr){Yt>kk(N,0)Kb if(!kl[u])R U7)kk[v]++;Zl<Yt>>uq(N+1);priority_queue<H0>,Zl<H0>>,greater<H0>>>pw;B yl=Xb v,Jm Q Wc<=k)pw.push({U6,v});Yv uq[Wc].Z3 v);}Kb if(!kl[u]&&kk[u]J0)yl(u,qz)I k=qz;k<N Vl{R v:uq[k])pw.push({U6,v});uq[k]Un X pw.Xe)A B[h,v]=pw.Q8();pw.pop(Jk h<k)A if(kc)kc->Z3 v)I w:xt[v])if(--kk[w]J0)yl(w,Vj);}Yc}V3<class wz,class dn>O Yt>vs(wz km,dn dq){Yt>kn(N),bc(N),w0;Zl<Jj>kl(N)I Vb++v){kn[v]=kh[v]Y8;++bc[U6];}Wl<N;++k J ql=0,w1=k Zg;w1<N;++w1){ql+=bc[w1]X ql>=w1-Vj)Yz}S qm=-1,zq=k?w0.back():-1;Y zm=Yl I Vb++v Q kl[v]||kn[v]||Wc>k||U6>w1||U6<k Ul x=km(zq,v)X x>zm){qm=v;zm=x;}Xc qm<0)Z{};w0.Z3 qm);kl[qm]=1;--bc[hi[qm]]I v:xt[qm])--kn[v];dq(qm);}Z
w0;}O Yt>ko(H function<Y(S,S)>&km){Z vs(km,[](S){});}O Yt>vt(Qf&fg){Yt>py(N)I Z5 py[fg[k]]=k;Z ko(Xb,Kt-Ja)py[v];});}Xf vu=Uy;Ka sw Yy{Z sv(K6-0.002*vu*rv(K6;}Xf ur(Kt qR[v]J0?1e18:Ja)xr[v]/Ja)qR[v];}HX O Zj qd Kd;Ym)Xl fh P Xh;Ke ym;Zu ru{S v;ru(ll x=0):v(S(x)){}operator ll()Jb v;}Hr qc{Yt>p,q3;ru PO[Kf,PP[Kf;Zj zu Xh={}U lw Xh={};ll q9=0,Gi=0,Ei=Wx G=0,qH=0,qn=Uy;Zx kq(){G=(Qt;qn=(jm+G>=Uy)?(Uy/(jm+G)):2.0 Wf x8(Qf&rx){p=rx;q3.Xt N,0);Wd;q9=jo(p);yf(p,Gi,Ei);kq()Wf ze(W3 c){Ud<=c Vl{q3[Us]=k;PO[X9=PO[k]+qR[Us];PP[X9=PP[k]+xr[Us];}Yk=E a-1,0);k<=c Vl us(k)Wf us(Jm U2=Us U v=Vj<N?p[X9:N;zu[u]=v<N?Ki:0;lw[u]=Xz(fh[X2)Jn qE()Jb wf(G)-Ja)q9*qw-0.002*qH Qd at(Jm)Jb(k<0||k>=N)?-1:Us;}Hr qt{S xe=0,Kz,pk=0,pl=0,j=0;ll dC=0;};Y3 Zj ut Yy{Z a<0||b<0?0u:qd[a][b]Q5 xf(Yb,Q4 J Yx=X8;S pa=Xp(a-1),x1=V[a],xb=V[b-1],y1=V[b],yc=Hs],nc=Xp(c+1);Zj o1=ut(pa,x1),o2=ut(xb,y1),o3=ut(yc,nc),n1=ut(pa,y1),n2=ut(yc,x1),n3=ut(xb,nc)W1+(n2&qP)+(n3&qP))-Hg&qP))Qu)Jf);ll OA=Wv,PA=Ww,OB=Yh[c+1]W2[b],PB=Yn[c+1]Qb[b];V6=OB*PA-OA*PB;}Vz qk(J6=c-b+1;if(ds<=dw){Ud<b Vl R y:xt[Xm]J q=Yo[y]X q>=b&&q<=c)A}}Yv{Yk=b;k<=c Vl R x:kh[Xm]J q=Yo[x]X q>=a&&q<b)A}}Yc}Vz ve(J6=c-b+1;Ud<b Vl Jo+dw>hi[Xm])A Yk=b;k<=c Vl Jo-ds<lo[Xm])A Z qk(X4 Q5 uu(Ya J*p=V.Vd+Ve,x=V7-Ve,y=Um-V7,t P X x<y){Zz t,p,Y1*x)Qc(p,p+x,Y1*y);Zz p+y,t,Y1*x)Wi{Zz t,p+x,Y1*y)Qc(p+y,p,Y1*x);Zz p,t,Y1*y);}H4)Q5 wh(Yb,Q4 Qq;S Wo],a=Xp(p1-1),b=V[p1+1],c=V[p2-1],d=Xp(p2+1);Zj o1=ut(a,x),o2=ut(x,b),o3=ut(c,y),o4=ut(y,d),n1=ut(a,y),n2=ut(y,b),n3=ut(c,x),n4=ut(x,d)W1+(n2&qP)+(n3&qP)+(n4&qP))-Hg&qP)+(o4&qP))Qu+(n4 Xi)Jf+(o4 Xi);ll OM=Yh[p2]W2[p1+1],PM=Yn[p2]Qb[p1+1];V6=(qR[y]-qR[x])*PM+qR[y]*xr[x]+OM*xr[x]-qR[x]*xr[y]-OM*xr[y];}Vz xu(Z9 Qq,Wo]I z:xt[x]J q=Yo[z]X q>p1&&q<=p2)A}R z:kh[y]J q=Yo[z]X q>=p1&&q<p2)A}Yc}Vz vv(Z9 Qq,Wo]X hi[x]<p2||lo[y]>p1)A Z xu(X4 Q5 wi(Ya){Uj(V[Ve],V[X8]);H4);}Y3 S pz(RNG&zi Q N<=1)Z 1;Zn r=Vu;Zj ry=Qe(r V2,rz=Qe r;S lim=(rz<3435973837u)?L Uh,12):(Uh)W9 1+Jc)ry*Qe lim)V2;}Q9<Yt>>q6;O Yt>vw,jb;Xf vx P,vd P,qo Kd,jc,uv,kr;Xl q2;Xf bd Kd,c5;O ll dx Kd;Xl dy P,w2 P;Xk uw(){Qa{S l=0,n=0;ll a P;Wy)if(u!=v Q ww(Qk||U6<=Qj)++l;X6!ww(v,u)&&Wc<Wk)a K7=qR[v]*xr[u]-qR[u]*xr[v];}sort(a,a+n);ll*p=dx[u];p[l]=0;Wl<n;++k)p[l+X9=p[l+k]+a[k]U x=dy[u]=E l,Qj),y=w2[u]=L l+n,Wk);ll z4=*min_element(p+x,p+y+1)I k=x;k<=y Vl Us-=z4;}Qa Wy J l=E dy[u],dy[v]-1),r=L w2[u],w2[v]-1)X l>r){bd[X2=1e5;T}B f=Xb k){Z dx[u][k]+dx[v][X9;};Vv l<r J m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Yv r=m;}bd[X2=qw*f(l);}}Xk jh(Y t){jc=.72;uv=.55;kr=.48;q2=4;R u=0;u<N;++u)R Vb++v)qo[X2=ps(Qk?sv(Qk*t-Hm*rv(Qk-c5*bd[X2:-1e9;H1<q2;Hc,V4=qm;R Z0++j We q=z5%2?qo[j]Lf[j]X q>qm)V4=qm,qm=q;X6 q>V4)V4=q M qm<-10)qm=0;if(V4<-10)V4=qm;Y&x=z5%2?vd[i]:vx[i];x=.55*x+.45*(uv*V4+(1-uv)*qm);}}}Xk jq(Yb){H1<2;Hc;R Z0++j Q Yo[z5%2?i:j]==1+Yo[z5%2?j:i]Ul q=z5%2?qo[j]Lf[j];qm=E q,qm)M qm<-10 Ul&x=z5%2?vd[i]:vx[i];x=(x+qm)*.5;}}}Xk z2(){q6.Xt N,{}Vs++a Kj&x9=q6[a]I b=0;b<N;++b)if(ps(K6)x9.Z3 b)U ql=L 24,S(x9 Y8));partial_sort(x9.Zy,x9.Zy+ql,x9.Qg,Xb x,S y){Z qo[a][x]-jc*vd[x]>qo[a][y]-jc*vd[y];});x9.Xd(ql);}vw.Xt(Zm)N*24,0);jb.Xt N,0 Vs++a){jb[a]=(S)q6[a]Y8;Hn(q6[a].Zy,q6[a].Qg,vw.Zy+Qz)a*24);}}Zu p3{S qp P[16];D Jj c6 P[16][16],x4 P[16];Zx vh(){Y6)Qn<ql;j J1 n=0;Wl<ql Vl if(qp[i][k]>=0&&qp[i][k]!=qp[Vp)c6[Vp K7=k;x4[Vp=n;}}S p4(S i,S j,D p5 J n=x4[Vp;Z n?c6[Vp[(p5*n)>>8]:j Qd ql=0,qj=Wx kd
[16]{};Zx dz(Yb,Y ks Q ql==16 J bg=0,d3=-1,w3=Jp r3[16]{}Ue<Uh;++k Kj x9=qp[Xm]Kv<16;j++)r3[j]+=x9[j]==V[X9;}Z6<16;i++Q r3[i]>d3)d3=r3[i],bg=i;if(kd[i]<kd[w3])w3=i;}qj=d3*10>=N*9?bg:w3;if(ks<kd[qj])Z;}kd[qj]=ks;U8)qp[Vg]][qj]=Xp(i+1);qj=(qj+1)&15;ql=L ql+1,16);vh();}};O p3 qg;Xl zb P,zf P;Xl p6 P,xv P,na;Xl c7,vy;Xf c8,yo;Xk j2(V8&zi Q N<4)Z;Xf ev P,w4 P;Z6+1<N;++i J a=Vg],b=Vg+1];ev[i]=sv(K6 Vw(K6 U w5 Yp j=0;j<Xq;j++)w5+=qg.qp[a][j]==b;p6[a]=w5;ev[i]+=c8*(Uk+40*X1)*w5/16.;w4[i]=ev[i];}na=0;p6[V.back()]Yp Zo if(p6[j]<c7)xv[na++]=j;S c9=((Uh)*58)/100;X0(w4,w4+c9,w4+(Uh))C thr=w4[c9]U qz=0;U8 Q i+1==N||ev[i]<thr||i-qz+1>=16||!Vn(16)){Yk=qz;k<=i;++k){zb[Xm]=i-Vj;zf[Xm]=k-qz+1;}qz=i+1;}}}Xl vz P,xa=0;Xf yp P;Xk kt(Yb){O pair<Y,S>z9 P;S n=0;Yk=0;Vj<N;++k J a=Xm,b=V[X9 C v=sv(K6 Vw(K6;z9 K7={v-E v,yp[a])-kr*vd[b],a};}xa=E 1,L n,N/10));X0(z9,z9+xa-1,z9+n);Z6<xa;++i)vz[i]=z9[i].V4;}Wp jr(V8&zi,Q4,D qe=0){Zn r0=Vu;Zj b0=Qe(r0 V2,b1=Qe r0;if(N>=5&&b0<(qe?3650722201u:2018634629u)J x=Jc)b1*Qe N)V2,y;{Yf xb=Yo[vz[((b1 Wb)*Qe xa)Wb]],sx=-(S)((xa!=0)&((b1&0xFFFFu)<16384u));x=(xb&sx)|(x&~sx);}Yf px=V[x];H Zj cs=L qe?qe:24u,Qe jb[px]);Zn r1=Vu U v0=0;if(qe Hx&&(r1 V2<1073741824u J v=qg.qp[px][Vn(Xq)U9 y=X5;}X6!cs||Qe(r1 V2<687194767u)y=Jc)Qe r1*Qe N)V2;Yv{Zj k1=1u+Qe(((Zn)Qe r1*cs)V2 U yq=vw[Qz)px*24+Vn((S)k1)];y=Yo[yq&0xFFFF];v0=yq Wb M Jw)A Zn r2=Vu U r4=(qe||Qe(r2 V2<2576980378u)?L 6,N):N;S j3=1+Jc)Qe r2*Qe r4)V2 Ht lt=x<y;Yj sd=(r2&1ULL)!=0;if(v0&&((r2>>40)&3ULL))sd=(v0==2)X qe&&((r2>>42)&7ULL)<3ULL J r5=sd?zb[V[y]]:zf[px];j3=r5 Qd a1=sd?x+1:E 0,x-j3+1),b1p=sd?y:x+1,c1=sd?L Uh,y+j3-1):y-1;S b2=sd?L x,y+j3):E y+1,x-j3+1);V9=0;Ve=lt?a1:y;V7=lt?b1p:b2;X8=lt?c1:x;xf(X4;Yc}if(N>=3&&b1<1073741824u J p1=Vn(N),d=1+pz(zi),p2=p1+d;if(p2>=N)A V9=1;Ve=p1;X8=p2;V7=-1;wh(X4;Yc}Zj rl=Qe(Vu V2 U jy=1+(rl>=2362232013u)+(rl>=3435973837u)X rl>=3951369912u)jy=4+Vn(5)U d=pz(zi),i=Vn(N)Ht fw=(Vu&1ULL)!=0;V9=0;Ve=fw?i:i-d;V7=fw?i+jy:i;X8=fw?i+jy+d-1:i+jy-1;if(Ve<0||V7<=Ve||X8<V7||X8>=N)A xf(X4;Yc}Vz r6(V8&zi,Q4,S j7,S p7){Zn r=Vu U x=Vn(N),y X(r&7)<2&&xa)x=Yo[vz[Vn(xa)]]U u=V[x]X(r&24)&&K8)y=Yo[vw[24*u+Vn(1+Vn(L 12,K8)))]Xr];X6(r&Kg Hx J v=X3[Vn(Xq)U9 y=X5 Wi y=Vn(N)X Jw)Wq a=L x+1,y),c=E x+1,y)U p=1+Vn(j7),q=1+Vn(j7)X(r&192)J0)p=zb[V[y]],q=zf[u]X((r>>12)&15)<(D)p7)q=p;S b,d;if(r&512){b=a;d=c;a-=p;c-=q Wi b=a+p,d=c+q;if(a<0||b>=c||d>N)K0=d-1;m.j=c;B bh=Vq J x=Xp(i-1),y=Xp(j-1),v=Xp(i),w=Xp(j)Lg(y,w),t=sr(x,w)Lh;};bh(a,c);bh(b,d);V6=(Yh[d]W2[b])*(Yn[c]Qb[a])-(Yn[d]Qb[b])*(Yh[c]W2[a]);Yc}Vz p8(Z9 Qs;Ud<b Vl R v:xt[Xm])if(X5>=b&&X5<d)A Yk=c;k<d Vl R v:kh[Xm])if(X5>=b&&X5<c)A Yc}Vz w6(Z9 Qs;Ud<b Vl Jo+d-b>hi[Xm])A Yk=c;k<d Vl Jo+a-c<lo[Xm])Wq xp=d-c-(b-a)X xp)Yk=b;k<c Vl Jo+xp<lo[Xm]||k+xp>hi[Xm])A Z p8(X4;}Xk wj(Ya Qs;S p9 P;B p=V.Vd;Hn(p+a,p+b,p9);Hn(p+c,p+d,Kw)Qc(p+a+(d-c),p+b,(c-b)*Y1);Hn(p9,Kw,p+d-(b-a));Hn(Kw,Kw+(d-c),p+a);s.ze(a,d-1);}Vz js(Z9){Z V9==2?w6(X4:V9==0?ve(X4:vv(X4 Q5 x5(Ya Q V9==2)wj(X4;X6 V9==0)uu(X4;Yv wi(X4 Uq;U1}Ka xw(Z9,S w7,Y qf=Uy Q w7==0)Z-Ja)V6*qw;Xx v=wg(s.G,X1,Ja)Wg*0.001)-qf*Ja)V6*qw-Ja)Wh*2e-6;Z(Uu+V6>qQ&&V6>0)?Yl:v;}Xf ux(V8&zi,S w7 We fi=Jp d4 Yp it=0;it<4000&&d4<600;it++){Q6,w7)X d<0&&isfinite(d)){fi+=-d;d4++;}}Z d4?(fi/d4)/0.9:1e-6;}O qc ji;Xf ku=Yl;Xk qv(Yb Q Uu>qQ)Z;Y f=s.qE(Jk f>ku){ku=f;ji=s;}}Xk ua(Z4,RNG&zi,Y za){qc kv=s;Y T0=ux
(s,zi,0),qO=T0,zn=Uy/qO,qz=Yu Zg long it=0;Uu>qQ;it++Q(it&255)J0 We t=Yu Jg/E 1e-9,za-qz);qO=T0*pow(1e-4,q0);zn=Uy/qO;}Q6,0)X d<0&&zi.uni()>=un(d*zn))J5 X Uu<kv.q9)kv=s;}s=std::move(kv);}Zu qb{Ua qr=1000000;Yj zv=Zp S qy=0,q1 P={},qN[Kf,zk P;Ym)Xz w8[528]{},w9[528]{},qo[528]{},d5[32],d6[32];Zx d7(W3 e){R g=a>>4;g<=(e-1)>>4;g++)d5[g]=d8(*Uz(w8+16*g)),d6[g]=d8(*Uz(w9+16*g))Wf d9(Yb){Wl<N;++k J&w=zk[Xm];w=Xw w+(qN[k]?2:-1),4,20);}x8(s)Ue<N;++k)q1[X9=q1[k]+qN[k];qy=q1[N];}Xl qu(S v,Jm){Z E{0,Wc-k,k-U6})Wf ke(Yb,Jm J v=Xm;w8[k]=Wc-k;w9[k]=k-U6;qo[k]=zk[v];qN[k]=qo[k]*qu(v,k)Wf x8(Yb){Wl<N;++k)ke(s,k)I k=N;k<528 Vl w8[k]=w9[k]=-9999;R g=0;g<32;g++)d5[g]=d6[g]=-9999;d7(0,N)Qd zg(H Q4)Jb qy?q1[Um]-q1[Ve]:0 Qd fj(W3 e,S sh)H{S z=0;Ud<e Vl{Yf d=E{0,w8[k]-sh,w9[k]+sh}Jk d>8)Z qr;z+=d*qo[k];}Z z Qd v1(W3 b,S e)H{O H VH id=Qx,7,8,9,10,11,12,13,14,15};D wk[2][2]={}I r=Hd=r?a-b:e-b,z6=r?b:a,to=r?e:b,g0=z6>>4,g1=(to-1)>>4,i0=(z6+15)>>4,i1=to>>4;R h=g0>>4;h<=g1>>4;h++){VH x=(Uz d5)[h]-sh,y=(Uz d6)[h]+sh;x=x>y?x:y;H VH q=id+X7(h*16)X!nb((x>8)&(q>=i0)&(q<i1)))Z qr;wk[r][h]=r7((x>0)&(q>=g0)&(q<=g1));}Xc!(wk[0][0]|wk[0][1]|wk[1][0]|wk[1][1]))Z 0;VH fi{},sz{}I r=Hd=r?a-b:e-b,z6=r?b:a,to=r?e:b;R h=0;h<2;h++)for(D f=wk[r][h];f;f&=f-1,H7 g=h*16+(Vi(f)>>1);H VH k=id+X7(g*16);VH u=(Uz w8)[g]-sh,v=(Uz w9)[g]+sh;u=u>v?u:v;u=(u>0)&(k>=z6)&(k<to)?u:(VH){};sz|=u>8;fi+=u*(Uz qo)[g];}Xc!nb(sz))Z qr;VI t=((VI)fi<<16 Wb)+((VI)fi Wb)W9 t[0]+t[1]+t[2]+t[3]+t[4]+t[5]+t[6]+t[7];}V3<class nd>S xn(Z9,S kw,nd)H{if(zv)Z 0;H Yd=X8,j=m.j,d=c+1;S z;if(V9==2){z=0;Yf t[3][3]={{a,b,d-b},{j,d,a-j},{b,j,d-j-b+a}}Zg B&q:t){Yf x=fj(q[0],q[1],q[2]Jk x==qr)Z x;z+=x;}Z z-kw M V9 J Va[c],u=qu(x,c),v=qu(y,a)X E Qk>8)Z qr;Z qo[a]*u+qo[c]*v-qN[a]-qN[c]M w9[a]+c-b+1>8||w8[b]+b-a>8)Z qr;z=v1(a,b,d)W9 z==qr?z:z-kw Wf jj(Z9,S q5 Q zv)Z;Yf bi=qy;qy+=q5;Yf a=Ve,c=X8;if(V9==1){ke(s,a);ke(s,c)Wi Ud<=c;++k)ke(s,k);d7(a,c+1)X qy){Yk=bi?a:0;k<=(bi?c:Uh);++k)q1[X9=q1[k]+qN[k]X bi&&q5)Yk=c+2;k<=N Vl q1[k]+=q5;}}};Xf ga;O Xx ub=0.253,gb=1.29,uy=1.16;O Xx r8=2.4;Xk mc(Yb,Kc J i=Wt,ql=Wx r=1./(W7)C z9[24],zj=0.002+100.0*X1;S*x9=vw.Vd+24*u;R v:q6[u]J j=X5,p=Xp(j-1)C us=sv(Qk Vw(Qk,r9=sv(p,v)Vw(p,v)U dv=Ub(v,i+(i<j)),du=Ub(u,j-(i<j));ll rc,rd;if(i<j){ll om=Yh[j]W2[i+1],pm=Yn[j]Qb[i+1];rc=qR[v]*pm-xr[v]*om;rd=om*xr[u]-pm*qR[u]Wi{ll om1=Yh[i+1]W2[j+1],pm1=Yn[i+1]Qb[j+1],om2=Yh[i]W2[j],pm2=Yn[i]Qb[j];rc=om1*xr[v]-pm1*qR[v];rd=qR[u]*pm2-xr[u]*om2 Jn gc=zj*L 0.5,0.06*dv)+Xw 0.65*Y(rc)H8)C gf=zj*L 0.5,0.06*du)+Xw 0.65*Y(rd)H8)U yq=((gc<=gf?2:1)<<16)|v;Y yr=p<0?0:r9-vx[p]C zm=us-ga*bd[X2-kr*yr-(1-kr)*vd[v]*jc-L gc,gf)-zj*(0.25*abs(i-j)/N)X p>=0)zm-=yo*zj*(p6[p]/16.0)X v==q6[u].front())zm+=.35*zj;Y z=us*r,reg=z-(vd[v]+vx[u])*r,di=abs(i+1-j),hc=r*bd[X2 C pu=rd*(r*qw),pv=rc*(r*qw)C kx=Xw L pu+.1*du,pv+.1*dv),-1.,3.)C xs=.29*L 8.,.2*L du,dv))-.74*Jq.2*du)-.54*Jq.2*dv)C xx=1.9*z+3.02*reg-1.16*E 0.,reg)-1.18*yr*r-1.37*Jq hc);xx+=xs-.4*L 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==q6[u].front());xx-=gb*(p>=0?p6[p]/16.:0.);xx-=uy*(.39*Xw pu,-1.,3.)+.25*Xw pv,-1.,3.)-.24*Xw L pu,pv),-1.,2.)+.71*kx+.51*Xw kx,0.,2.));zm=(1.-ub)*zm*(r*4.9)+ub*xx-r8*(i+1==j)U k=ql++;Vv k&&z9[k-1]<zm){z9[k]=z9[k-1];x9[k]=x9[k-1];--k;}z9[k]=zm;x9[k]=yq;}}Xf jt(Yb We fi=0.0;R Vb++v)fi+=abs(Y(qR[v])*Yn[N]-Y(xr[v])*Yh[N])*qw;Z Xw 0.003*N/(fi+0.1),0.45,4.0);}Xl ky P[32],md[25][32];Xk me
(Kc,D sh J cs=L sh,(D)K8);Z6<32;++i J h=md[cs][i];ky[u][i]=cs?vw[u*24+h]:u;}}Xk mf(D sh){Z6<=N;Xv qd[i][N]=qd[N][i]=0;Yk=1;k<=24;++k We gg=0,g=Jp j Yp i=1;i<=k;++i)g+=Uy/i;Z6<k;++i){gg+=g/k;g-=Uy/(i+1);Vv j<32&&(j+.5)<32*gg)md[k][j++]=i;}}R u=0;u<N;++u){me(u,sh)I Vb++v)Ki=(Jh);}}Xl mg=2,hd=6,mh=3;Vz gh(V8&zi,Q4){Zn r=Vu U u=U5 Zn(Zj(r))*N)V2 X S(r>>K1(r Wb Xr)*na)Wb];X6(r&3)J0&&xa)u=vz[((r Wb Xr)*xa)Wb]U id=0,x=Wt,e=ky[u][(r>>35)&31]U v=e Xr;if(U5 r>>47)&7)<mg Hx){id=((r>>56)*Xq)>>8;v=X3[id]X v<0||Xp(x+1)==v){id=qg.p4(u,id,(r>>4)&255);v=X3[id U9}e=v Qd y=X5 X Jw)A Yj xg=x<y;Yj q8=((e Wb)&&((r>>40)&3))?Yj(e U4:Yj(r>>42&1)U j3=1+U5(r>>50 Xr)*hd)>>14)X U5 r>>43)&7)<mh)j3=q8?zb[v]:zf[u];{if(q8?(x+S(xg)<Wc-8||x+S(xg)>U6+8):(y-S(xg)<Qj-8||y-S(xg)>Wk+8))A Xc!(e Wb)&&mg>S(r>>47&7)Hx J bj=id;j3=1;if(q8){Vv y+j3<N&&qg.qp[V[y+j3-1]][bj]==V[y+j3])++j3 Wi{Vv x>=j3&&qg.qp[V[x-j3]][bj]==V[x+1-j3])++j3;}}S z=q8?y+j3:x+1-j3;S a=Ve=xg?L x+1,E 0,z)):y;S b=V7=xg?(q8?y:x+1):L x,E y+1,z))U c=xg?E y,L N,z)):x+1;X8=c-1;S i=a?V[a-Ko,j=V[b-1],k=Hs-1],qS=V[a],qN=V[b],qM=c==N?N:Hs];Zj g=qd[i][qN]+qd[j][qM]+qd[k][qS],h=Vk[i]+Vk[j]+Vk[k];Wg=S(g&Ys-S(h&Ys;Wh=S(g Xi-S(h Xi;V6=(Yh[c]W2[b])*(Ww)-(Yn[c]Qb[b])*(Wv);Yc}Xl kf P[6],xc P,fj;Xf gi,x6;O Xz jd Kd;Y3 S kz(Yb,W3 c U2=V[a-1],v=Hs-1],Va[c]W9 jd[u][y]+jd[v][x]-jd[u][x]-jd[v][y];}Xk uc(Yb,Kc J a=Wt+1,n=0,k[6]X a<N)R z=0;z<K8;z J1 b=Yo[vw[24*u+z]Xr]U d=abs(b-a)X!b||d<2 Wj v=V[b-1],Va[b]U qS=Ub(x,b)+Ub(y,a)U qQ=Ub(u,b-1)+Ub(v,a-1)U g=kz(s,K6-S(gi*28000*Ja(d)/N+.16*L 9,L qS,qQ)))Jk n>=6&&g<=k[5]Wj t=L n,5);Vv t&&k[t-1]<g)k[t]=k[t-1],kf[u][t]=kf[u][t-1],--t;k[t]=g;kf[u][t]=y;n=L 6,n+1);}xc[u]=n;}Vz gj(V8&r,Q4,S j7,S p7 U2=Xg(N),x=Wt+1 X!xc[u]||x>=N)Wq y=Yo[kf[u][Xg(1+Xg(xc[u]))]]X x>y)Uj(x,y)X!x||x+1>=y)Wq Kz,d=Wx qm=-1e99;Qn<fj;j++){Zn w=Kk U i=1+U5(w V2*j7)V2 U k=(w&15)<(D)p7?i:1+U5(w>>8 Xr)*j7)Wb)U qS=x-(w&16?i:0),qM=y-(w&16?k:0),qQ=qS+i,qN=qM+k X!qS||qS<0||qQ>=qM||qN>=N Wj f=w&16?kz(s,qS,qM):kz(s,qQ,qN);ll q9=(Yh[qN]W2[qQ])*(Yn[qM]Qb[qS])-(Yn[qN]Qb[qQ])*(Yh[qM]W2[qS])C q=f-q9*x6;if(q>qm)qm=q,a=qS,b=qQ,c=qM,d=qN,V6=q9 M!a)K0=d-1;m.j=c;B ja=Vq J x=K9,y=V[j-1],v=Vg],w=V[j]Lg(y,w),t=sr(x,w)Lh;};ja(a,c);ja(b,d);Yc}Xf k2[4096];Xl mi,mj;Vz fan(V8&r,Q4,Xu gk,Y&zo){Zn a=Kk,b=Kk U u=U5 Zn(Zj(a))*N)V2 X S(a>>K1(a Wb Xr)*na)Wb];X6!(a&3)&&xa)u=vz[((a Wb Xr)*xa)Wb]U i=Wt+1,e=ky[u][a>>35&31],v=e Xr;if(S(a>>46&7)<mg Hx){v=X3[(a>>56)*Xq>>8 U9 e=v Qd j=X5 X i==j||i-1==j)A Yj q8=e Wb&&(a>>40&3)?Yj(e U4:Yj(a>>42&1)X q8?Ub(v,i-(i>j))>8:Ub(u,j-(i<=j))>8)Wq x=i==N?N:Vg],y=!j?N:V[j-1];ll q=Yh[j]W2[i],p=Yn[j]Qb[i]C qJ=qw*qf*p,qI=qw*qf*q;S j3=S(a>>43&7)<mh?(q8?zb[v]:zf[u]):1+U5(a>>50)*mj)>>14)U mn=i<j?(q8?j+1:0):j+1,mx=i<j?(q8?N:i-1):i-1;if(mn>mx)Wq k=q8?L mx,j+j3):E mn,i-j3);Zj l=Ki,h=Vk[u]+Vk[y];Xx zj=X1*Uk;Y th=1/zn,qm=Jp ml=-1;Hp=0;t<mi;t J1 w=k+(q8?t:-t)X w>mx||w<mn)w=q8?mn+t-1:mx-t+1;if(w<mn||w>mx)Yz S o=w?V[w-Ko,d=w<N?V[w]:N;Zj ge=l+qd[y][d]+qd[o][x],kw=h+Vk[o]U dg=S(ge&Ys-S(kw&Ys,dr=S(ge Xi-S(kw Xi C z7=k2[b&4095]*th;Y z=gk+dg*zj-dr*2e-6-(Yh[w]W2 W4*qJ+(Yn[w]Qb W4*qI+z7;if(z>qm){qm=z;zo=z7;ml=w;Wg=dg;Wh=dr;Yz}b>>=12 M ml<0)A k=ml;Ve=L{i,j,k});X8=E{i,j,k})-1;V7=i+j+k-Ve-X8-1;V6=(Yh[k]W2 W4*p-(Yn[k]Qb W4*q;Yc}Xl ud,v2;Wp he(Ya,qb&w,Y z7,Ku,RNG&r J Yx=Um;Yj zt=b-a<c-b;if(L b-a,c-b)>4||c-a<3)A Zn wl[8]={}Ho&x9=zt?kb:kj;B ja=Xb v Kj*p=&x9[ki*v]I z=0;z<ki;z++)wl[z]|=
p[z];}U l=zt?b:a,h=zt?c:b;Yk=zt?a:b;k<(zt?b:c)Vl ja(Xm)U p P,t P,n=0,f=0;Yj mm=v2&&Xg(16)<v2;S j4=-1;R d=0;d<h-l;d J1 k=zt?l+d:h-d-1,x=Xm;Yj mo=wl[x>>6]>>(x&63)&1 X!mo&&mm&&k==j4){mo=true;ja(x)M mo Q n>=ud)A t K7=x;if(mm&&((zt?zb[x]:zf[x])>1))j4=k+(zt?1:-1)Wi p[a+f++]=x M!n||!f)A if(zt){Hn(V.Zy+a,V.Zy+b,p+a+f);Hn(t,t+n,p+c-n)Wi{reverse(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Hn(V.Zy+b,V.Zy+c,p+a+n)Qd dg=0,de=0,xn=-J3,u=Xp(a-1),v=u;ll po=Yh[a],dc Yp i=a;i<=c;i J1 x=i==c?Xp(c):p[i],y=Xp(i);Zj j=sr(u,x),k=sr(v,y);dg+=S(j&Xo-S(k&Xo;de+=S(j U4-S(k U4;u=x;v=y;if(i==c)Yz S d=Ub(x,i)X d>8)A xn+=d*w.zk[x];dc+=(po-Yh[Yo[x]])*xr[x];po+=qR[x]M Uu+dc>qQ||dg*Ui-de*2e-6-qf*dc*qw+z7<=qa*xn)A Hn(p+a,p+c,V.Zy+a);s.ze(a,c-1);Uu+=dc;s.Gi+=dg;s.Ei+=de;s.kq();w.jj(Vh,xn);Yc}Xf ys[65536],bk,vi;Xl gl,bl;Wp mp(V8&r,Q4,Xu qa,Y&zo J a=(xa&&Xg(4)J0)?(Yo[Q0]+1)%N:Xg(N)U jy=L N-a,Xg(16)<bl?zb[V[a]]:1+Xg(gl))U b=a+jy,Va[b-1],fa=0,fb=N-jy;R i=a;i<b;i++U2=Vg];fa=E fa,Qj-i+a);fb=L fb,Wk-i+a)I v:kh[u])if(X5<a)fa=E fa,X5+1)I U7)if(X5>=b)fb=L fb,X5-jy)M fa>fb)Wq l=Xp(a-1),h=Xp(b)Ho zm=Vq){Zj z=ut(Ha W9 S(z&Ys*X1*Uk-S(z Xi*2.e-6;}C jc=qf*qw*(Ww),bn=qf*qw*(Wv)C c0=zm(l,x)+zm(y,h)-zm(l,h)-jc*Yh[a]+bn*Yn[a];D hf=Kk Xr;Y qO=bk/zn,ss=Jp q3=-1;Y qm=c0+qO*vi*ys[Kk Xr]-L 2.e-3,qa*8)I k=fa;k<=fb+jy;k++Q(k>=a&&k<=b)||(k<a?k:k-jy)<fa||(k<a?k:k-jy)>fb Wj i=Xp(k-1),j=Xp(k)C z=zm(i,x)+zm(y,j)-zm(Ha-jc*Yh[k]+bn*Yn[k]C nx=ys[(hf+k)Xr]*qO;if(z+nx>qm)qm=z+nx,q3=k,ss=nx M q3<0)A Ve=L a,q3);X8=E b,q3)-1;V7=q3<a?a:b;xf(X4;zo=E 0.,ss);Yc}Xl ne,uz P[12],nr P;Xk zr(){Wy J n=Wx py[12]Kb{if(qo[X2<-1e6 Ul x=qo[X2-jc*vx[u]U t=L 11,n)X n==12&&x<=py[11])T Vv t&&x>py[t-1])py[t]=py[t-1],uz[v][t]=uz[v][t-1],t--;py[t]=x;uz[v][t]=u;n=L 12,n+1);}nr[v]=n;}}Xl v3;Xf jk,zl,k3;Xf yt,mr,ms,z8;O array<ll,3>mt[24];Xl q7;Xl nf,k4;Xf yu;O Vm fk Kd;Xl bo,mv;V3<class qO,class qC>AL Y3 Zx swing(qO*qS,S x,S y,S W8,S V4){qO t[528];Yf n=x+y,W=32/sizeof(qO)Ho zo=[](qO*to,H qO*z6,S n,qO ja)AL{S i=0;qC v Zg;i+W<=n;i+=W){Zz&v,z6+i,Kg;v+=ja;Zz to+i,&v,32)M i<n Q n>=W){Zz&v,z6+n-W,Kg;v+=ja;Zz to+n-W,&v,32)Wi for(;i<n;Xv to[i]=z6[i]+ja;}};zo(t,qS,n,0);zo(qS,t+x,y,W8);zo(qS+y,t,x,V4)Q5 ue(H5 Q4,S q5 Q w.zv){x5(X4;Z;}Yf a=Ve,x=V7-a,y=Um-V7,n=x+y,e=a+n,q=L x,y)U*p=V.Vd X q<=4){O Wr id=Qx,7};O H VS is=Qx,7}Ht up=x<=y;Yf l=n-q,z6=up?q:-q,W8=up?0:q,cv=a+(up?l:0),hg=up?a:V7;Yf dO=up?S(Yh[a]W2[V7]):S(Yh[e]W2[V7]),dP=up?S(Yn[a]Qb[V7]):S(Yn[e]Qb[V7])U wm[4]Ue<q Vl wm[k]=p[hg+k]U*H TO=(S*)Yh+1,*H TP=(S*)Yn+1;B xp=Xb o)AL{Yf k=a+W8+o;Wr in=id<l-o;H VS is2=is<X7(l-o)Ho ng=Xb*qS,S ja)AL{VI v,w;Zz&v,qS+k+z6,Kg;Zz&w,qS+k,Kg;v=in?v+ja:w;Zz qS+k,&v,Kg;}Ho ni=[&](Xz*qS,S ja)AL{VS v,w;Zz&v,qS+k+z6,16);Zz&w,qS+k,16);v=is2?v+X7(ja):w;Zz qS+k,&v,16)W9 v;};ng(p,0);ng(TO,dO);ng(TP,dP);ni(w.w8,z6);ni(w.w9,-z6);ni(w.qo,0);}X up)R o=0;o<l;o+=8)xp(o);Yv R o=(l-1)&~7;o>=0;o-=8)xp(o)U uo=TO[cv-1],up2=TP[cv-1]Ue<q Vl{Yf v=wm[k],z=cv+k;H B&f=yg[v];p[z]=v;TO[z]=uo+=f.o;TP[z]=up2+=f.p;w.w8[z]=f.e-z;w.w9[z]=z-f.l;w.qo[z]=w.zk[v];}Ud<e Vl Yo[Us]=k Wi{S*z=p+a,t P X x<y){Zz t,z,Y1*x)Qc(z,z+x,Y1*y);Zz z+y,t,Y1*x)Wi{Zz t,z+x,Y1*y)Qc(z+y,z,Y1*x);Zz z,t,Y1*y);}ll o=Yh[a],r=Yn[a]I k=a;k<e;k J1 v=Us;B&z=yg[v];X5=k;Yh[X9=o+=z.o;Yn[X9=r+=z.p;w.w8[k]=z.e-k;w.w9[k]=k-z.l;w.qo[k]=w.zk[v];}}w.d7(a,e)U bi=Hu;Hu+=q5;if(bi||Hu J qz=bi?Jr[a]:0;Ud<e;k+=8){VS u,v,c;Zz&u,w.w8+k,16)
;Zz&v,w.w9+k,16);Zz&c,w.qo+k,16);u=u>v?u:v;u=u>0?u:(VS){};u*=c;VI d=Yr(u,VI);Zz w.qN+k,&d,Kg;}Ud<e Vl Jr[X9=qz+=w.qN[k]X Hu Q!bi)fill(Jr+1,Jr+a+1,0)X!bi)fill(Jr+e+1,Jr+N+1,qz);X6 q5)Yk=e+1;k<=N Vl Jr[k]+=q5;}Xc Ve)s.us(Ve-1);s.us(Ve+y-1);s.us(X8)Uq;U1}Zu vj{S u0 P[16],qj=0;Yj xv=Zp Zx xy(){Qa Y0(u0[u],16,-1)Kb Hp=0;t<Xq;t J1 v=X3[t]X v>=0)u0[v][t]=u;}}Zu nj{S i,j,k;}U gm(Yb,S g,nj*hh,S re Q!xv||Xq<4)Z 0;Yf u=V[g-1],v=V[g]U m=0,l=0,r=0,kw[4],kc[4],t=qj;B nk=Vq,Jm Q i<j?(k<i||k>j):(k>j&&k<i))hh[m++]={i,j,k};}X++qj>=Xq)qj=0;B ja=Vq,S t J a=K9,b=V[j]U h=i-1,k=j+1;h=E 0,i-zf[a]),k=L N,j+zb[b]);nk(i,j,k);nk(i,j,h);};Y5 S wn=2;R z=0;z<Xq;z++){t=(t+1==Xq?0:t+1)U a=u0[v][t],b=X3[t]X a==u||b==v Wj i=a==-1?-1:Yo[a]+1,j=b==-1?-1:Yo[b]X i==-1&&j==-1)T Yj p=l<wn&&a!=-1&&i!=g+1,q=r<wn&&b!=-1&&j+1!=g;R x=0;x<l;x++)if(kw[x]==a)p=Zp R x=0;x<r;x++)if(kc[x]==b)q=Zp if((p||q)&&a!=-1&&b!=-1&&i!=g+1&&j+1!=g)nk(g,j,i)X p){kw[l++]=a;ja(i,g,t)M q){kc[r++]=b;ja(g,j,t)M l>=wn&&r>=wn)Yz}Z m;}}zx;Zu Tide{S at=2048;Vm gn[32768]U xy(ll c,ll g,ll e)H{Zn t=c*0x9e3779b97f4a7c15ULL+g*0x8790f6a1bc12b059ULL+e*0xd6e8feb86659fd93ULL;Z t>>49;}Yj mw(Z9,Y wo)Jb Vm(at-gn[xy(Uu+V6,s.Gi+Wg,s.Ei+Wh)])<=32 Wf xz(Yb){gn[xy(Uu,s.Gi,s.Ei)]=++at;}}v4;Xl vk[24][3],bp[24][3];Zu hj{Y zh=0,u1=0,j8,j5,ju,z4=0,rr[Hq,bb[Hq;F rf[Hq,bf[Hq;Zx x8(){zh=0 Wf jj(Yb,Y q0){j8=Ui;j5=W7 C x0 P;Xy(vx,N,rr);Xy(vd,N,bb);rr[N]=bb[N]=-1e9;Wl<Uh;k++U2=Xm,v=V[X9;D e=Vk[u];x0[k]=vx[u]+vd[v]-(e&Ys*j8+(e Vc Qd x=Uh-E 1,N/Kg;X0(x0,x0+x,x0+Uh)C h=x0[x]+.035*j5 X!z4)z4=h;Yv z4+=.22*(h-z4);u1=E.03*j5,z4);zh=.855;zh*=Xw.958-q0,0.,.16)*6.25;ju=.70*j5;R u=0;u<=N;u++)rf[u]=F(rr[u]-u1),bf[u]=F(bb[u]);}Z2 F cx(Kc,S v,Zj e)H{Y z=rr[u]+bb[v]-(e&Ys*j8+(e Vc;Z F(zh*Xw z-u1,0.,ju));}Z2 Y yv(S x,S y,S z,S qS,S qQ,S qM,Zj e,Zj f,Zj g,Zj h,Zj i,Zj j)Jb cx(x,qQ,e)+cx(y,qM,f)+cx(z,qS,g)-cx(x,qS,h)-cx(y,qQ,i)-cx(z,qM,j);}Z2 Y ja(Z9)H{if(!zh||V9)Z 0.;Yd=X8;S x=a?V[a-Ko,y=V[b-1],z=Hs],qS=V[a],qQ=V[b],qM=c+1<N?Hs+Ko;Z yv(x,y,z,qS,qQ,qM,qd[x][qQ],qd[y][qM],qd[z][qS],Vk[x],Vk[y],Vk[z]);}}z3;Xk uf(Z4){Xx es=29000/(X1*100+Hm);ym=1/es;Y7 sf=Ui*es,rf=2e-6*es,st=z3.zh,li=z3.ju*es;Y6){Y7 a=st?z3.rf[i]*es:0;F b Xh U3 b[j]=st?a+z3.bf[j]*F(es):0;H Zj*q=qd[i]U*o=fh[i];Y7 rs=vx[i]*es;Kh{F v=S(q[j]&Ys*sf-S(q[j]Xi*rf,z=b[j]-v;z=z>0?z:0;z=z<li?z:li;F k=L 32000.f,E 0.f,rs+F(vd[j])*F(es)-v));o[j]=(S(v+st*z+4e4f+.5f)-40000 Xr)|S(k)<<16;}o[N]=0;}Y0(fh[N],512,0);s.Wd;}Zu bq{Zu Way{D X7 a,b;Hr hl{Way fc[2];};hl gp Kd;Zu yw{X7 i,j,x,y;};yw xz(Z9,S g J l=Ve,c=V7,h=Um;S zg=g==l?h:g==c?l:c,gq=g==l?c:g==c?h:l;S a=V[g-1],b=V[g],x=Xp(zg-1),y=Xp(gq)W9{(X7)a,(X7)b,(X7)x,(X7)y}Wf yx(yw u Q zz)Uj(u.i,u.j),Uj(u.x,u.y)Ho&h=gp[u.i][u.j]U n=2;Jm=0;Vv k<n-1&&(h.fc[k].a!=u.x+2||h.fc[k].b!=u.y+2))k++Zg;k;k--)h.fc[k]=h.fc[k-1];h.fc[0]={(D X7)(u.x+2),(D X7)(u.y+2)}Qd fl(Yb,S g,vj::nj*re,S tc J a=V[g-1],b=V[g]Ho&h=zz?gp[b][a]:gp[a][b]U n=2;R v=0;v<n;v++Kj q=h.fc[v]X!q.a)Yz S x=q.a-2,y=q.b-2;if(zz)Uj(x,y)U i=x<0?0:Yo[x]+1,j=y<0?N:Yo[y]X i==g||j==g)T B ja=Xb p,S q,Jm Q p==q||p==q+1||p<1||q>=N||k<0||k>N||tc>=60)Z;if(p<q?(p<k&&k<q):(k<=q||k>=p))Z;Jo==q||k==p)Z;re[tc++]={p,q,k};}X j<N)ja(g,j,i);X6 i>0)ja(i,g,j);}Z tc;}}je;Ua MSZ=65536;Zu Memo{Zu Cell{Vm z9,hn;F jv;}gs[MSZ];D ho(Z9){D x=V[Ve]*509+V[V7],y=V[X8]*509+V[V7-1];D z=(Xp(Ve-1)+1)*509+Xp(Um)+1;Z x*0x9137bc35u+y*0x9e3779b9u
+z*0xa92d143du;}}gt;O Y5 F my=1e-5f;Xl jl;Wp kg;Ua gu=5;Wp zy(H5 Q4,Y jv,Ku,S q2 Q q2==q7)kg=false,jl=8;D xy=gt.ho(X4;B&fm=gt.gs[xy/(65536/MSZ)Wb];H Vm gv=xy;F nm=jv;if(fm.z9==gv&&Vm(v4.at-fm.hn)<1024&&jv<=fm.jv+.024*z8)Wq kw=J3;mt[q2]={Uu,s.Gi,s.Ei}U v=w.xn(Vh,kw,0)X v==w.qr)A ue(s,w,m,v);jv-=v*qa;S nn[3]={Ve,Ve+Um-V7,Um}U g=-1;Y gw=1e5;B yy=Xb k Q k<=0||k>=N)Z;S x=V[k-1],y=Xm;Zj e=Vk[x]C z=(e&Ys*Ui-Hm*((e Xi*Uk)-vx[x]-vd[y]X z<gw)g=k,gw=z;}I t=0;t<3;t J1 k=nn[t];yy(k);vk[q2][t]=Xp(k-1);bp[q2][t]=Xp(k);}Yk=q2+1;k<=q7 Vl Qn<3;j J1 x=vk[k][j]X x>=0&&Xp(Yo[x]+1)==bp[k][j])yy(Yo[x]+1)M g>0 U2=V[g-1],v=V[g]U ju=L K8,mv)U n=L ne,nr[v])C qm=q2?-zl:0.,mz=Wx gx=q2?-zl-mr*z8:0.;Y fn=q2?ms*z8:0.;qt v5,v6;S gy=N,gz=N Ht no=q2&&!kg;Y k5=0.;S m0=ju+n;S m1=m0?bo:0;__builtin_prefetch(zz?&je.gp[v][u]:&je.gp[X2);vj::nj x4[64]U tc=zx.gm(s,g,x4,gu);tc=je.fl(s,g,x4,tc);Ym)Xl ci[136],cj[136],ck[136]U ns=0;Yf*qJ=V.Vd,*qI=Yo.Vd;H ru*TO=Yh,*TP=Yn;Hp=tc;t--;Kj&o=x4[t]X o.i==o.j||o.i==o.j+1)T ci[ns]=o.i;cj[ns]=o.j;ck[ns++]=o.k M m1 J pi[12],pj[12],k0[12],k1[12],l0[12],h1[12],use[12]I z0=0;z0<m0;z0 J1 z=ju==n?(z0>>1)+((z0&1)?ju:0):z0,i=g,j=g;if(z<ju)j=qI[vw[u*24+z]Xr];Yv i=qI[uz[v][z-ju]]+1 Ht in=i>j;Yf a=in?j:i,b=in?i:j;pi[z0]=i;pj[z0]=j;use[z0]=2*U5 i!=j)&(i!=j+1));k0[z0]=in?b:a;l0[z0]=in?a+1:0;k1[z0]=in?a:b;h1[z0]=in?b-1:N;}Hp=0,z=0,j3=1;t<m1;t+=2){ci[ns]=ci[ns+1]=pi[z];cj[ns]=cj[ns+1]=pj[z];ck[ns]=E l0[z],k0[z]-j3);ck[ns+1]=L h1[z],k1[z]+j3);ns+=use[z]X++z==m0)z=0,++j3;}}Li]=ck[t]=1,cj[t]=2;Y7 sf=ym,cf=qf*qw,pf=qa,rm=jv;Yf*lk=s.lw,*jn=fh[0];Y7 cw=q2?yt*sf:0,cc=fn;B np=[](VI x)AL{Z Yr(x,VF);}Ho m2=[K2,q-(q>0?(VI){}+1:(VI){}))W9 q==0?(VI){}+N:x;}Ho u2=[K2,q+(q==N))W9 q==N?(VI){}+N:x;};Ym)Ke yz[136],g3[136];O D Jj z5[17];Y7 gw=F(gx)-my;{S u3 Yp La=Lj),fo=qG<qK?qG:qK,cy=qG+qK-fo,qF=fo<K?fo:K,qN=cy>K?cy:K,qM=qG+qK+K-qF-qN;VI ok=(K!=fo)&(K!=cy)&~((qF==Ve)&(qN==Um)&(qM==nn[1])Jk!w.zv)ok&=(fp(w.w9,qF)+qN-qM<=8)&(fp(w.w8,qM)+qM-qF<=8)Zg D f=y4(ok);f;H7 q=t+Vi(f);Yf x=ci[q],y=cj[q],z=ck[q];ci[u3]=x;cj[u3]=y;ck[u3++]=z;}}ns=u3;Li]=ck[t]=1,cj[t]=2;}R La=Lj),fo=qG<qK?qG:qK,cy=qG+qK-fo,qF=fo<K?fo:K,qN=cy>K?cy:K,ok=K!=fo;Wr x1=m2(qG),y1=u2(qG),x2=m2(qK),y2=u2(qK),x3=m2(K),y3=u2(K);Wr f1=qx(jn,(x1<<9)+y2),f2=qx(jn,(x2<<9)+y3),f3=qx(jn,(x3<<9)+y1);Wr f=(f1<<16 Wb)+(f2<<16 Wb)+(f3<<16 Wb)-qx(lk,x1)-qx(lk,x2)-qx(lk,x3);VI o=f1>f2?f1:f2;o=o>f3?o:f3;VF cr=np(o Wb)*cw;*Yi(g3+t)=cr<cc?cr:(VF){}+cc;Wr po=qx(TO,qG),pp=qx(TP,qG);VF hp=rm+np(f)*sf-(np(qx(TO,K)-po)*np(qx(TP,qK)-pp)-np(qx(TP,K)-pp)*np(qx(TO,qK)-po))*cf;if(Hu)hp+=pf*np(qx(Jr,qN)-qx(Jr,qF));*Yi(yz+t)=hp;z5[t>>3]=y4(ok&(hp>gw));}Zu hq{F z9;S q,p;}u4[136]U nl=0;B m3=Xb q,qt&h)Lb[q],k=ck[q],a=L Ha,b=E Ha;h.a=L a,k);h.c=E b,k);h.b=a+b+k-h.a-h.c;h.c--;}Ho br=Xb q,qt&h,Zj*e,Y&k6)Lb[q],k=ck[q],xi=i?qJ[i-Ko,yi=i<N?qJ[i]:N,xj=j?qJ[j-Ko,yj=qJ[j],xk=k?qJ[k-Ko,yk=k<N?qJ[k]:N;H ll po=TO[i],pp=TP[i];h.dC=(TO[k]-po)*(TP[j]-pp)-(TP[k]-pp)*(TO[j]-po);e[0]=qd[xi][yj];e[1]=qd[xj][yk];e[2]=qd[xk][yi];Zj qS=e[0]+e[1]+e[2],qA=Vk[xi]+Vk[xj]+Vk[xk];h.pk=S(qS&Ys-S(qA&Ys;h.pl=S(qS Xi-S(qA Xi;k6=z3.zh?z3.yv(xi,xj,xk,yi,yj,yk,e[0],e[1],e[2],Vk[xi],Vk[xj],Vk[xk]):0.;}Ho v7=[&](H qt&h){array<ll,3>z9{Uu+h.dC,s.Gi+h.pk,s.Ei+h.pl}I x=q2;x<=q7;x++)if(mt[x]==z9)Yc A}I Q2 for(D f=z5[t>>3];f;H7 q=t+Vi(f);qt h;m3(q,h);Yf p=w.zv?0:w.v1(h.a,h.b,h.c+1)X p==w.qr)T Y7 v=yz[q]-pf*p;if(v<=gw)T Yf d=p-w.zg(h)X v>-my){Zj e[3]C k6;br(q,h,e,k6)C wo
=Lk-qa*d;if(wo>0 Q v7(h)||v4.mw(s,h,wo)||!qk(s,h))T B bt=je.xz(s,h,g)X q2&&jl){--jl;if(zy(s,w,h,d*qa,Wz(bt);Yc}}je.yx(bt);ue(s,w,h,d);Yc}Xc q2)u4[nl++]={v+g3[q],q,0};}R xg=no?2:1;nl;J x Yp i=1;i<nl;Xv if(u4[i].z9>u4[x].z9)x=i;H hq l=u4[x];u4[x]=u4[--nl]X l.z9<=F(-zl))Yz qt h;m3(l.q,h)U u=qJ[h.a],y=qJ[h.c]X!l.p&&Vm(nf-fk[u][y])<k4){u4[nl++]={l.z9-F(yu*z8),l.q,1};T Xc!qk(s,h))T Zj e[3]C k6;br(l.q,h,e,k6)X v7(h)||(v5.b&&h.a==v5.a&&h.b==v5.b&&h.c==v5.c)Ul fs=Lk;if(fs<-1e9)T if(!v5.b)v5=h,mz=fs,gy=u,gz=y;Yv v6=h,k5=fs X!--xg)Yz}if(v5.b){bq::yw fc=je.xz(s,v5,g)X zy(s,w,v5,mz,Wz(fc);Yc}fk[gy][gz]=nf;if(v6.b&&!kg){kg=true;bq::yw fc=je.xz(s,v6,g)X zy(s,w,v6,k5,Wz(fc);Yc}}}}qt nq;nq.a=Ve;nq.c=X8;nq.b=nn[1];nq.dC=-V6;nq.pk=-Wg;nq.pl=-Wh;ue(s,w,nq,-v);fm={gv,Vm(v4.at),nm};A}Zu m4{S v7=0,n P,zq P;Zx jj(Yb){++v7;R Z5{Kc=Xm,v=Xp(Vj)X n[u]&&zq[u]==v)n[u]++;Yv n[u]=1,zq[u]=v;}}Y zh Yy Jb n[a]&&zq[a]==b?Jq Y(n[a])/E v7,1)):0.;}}xh;Zu y5{using bu=Zn;Ua qP=3841,qL=8192,K=12288,qK=4096;Zu Arc{X7 v,j4;Hr bv{S hr,qp;Y yz;Hr ht{bu z9;S m5;ll u5;bu rg;Hr Map{ht vl[qP+1]U ql=Jp x9[qL]={};Xz W8[4][qK],qp[4][qP+1];Zx x8(){ql=0;Ut(x9,Uc(x9));Ut(W8,Uc W8)Qd qj(bu x){D g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Vv x9[g]&&vl[x9[g]].z9!=x)g=(g+1)&(qL-1)W9 g Qd ja(bu x,bu rg=0 J&i=x9[qj(x)]X!i){i=++ql;vl[i]={x,-1,0,rg}I b=0;b<4;b++Kj&w=W8[b][(rg>>(b*12))&(qK-1)];qp[b][i]=w;w=i;}}Z i;}}m6[2];bv g4[2][K];Arc m7 P[K];Xz p[qP]P;bu z9 Xh,wv[qP],gv P,m8[qP]U n=Jp size=3840;Y qz=0.283,qp=qz;y5(){RNG r(93979)I z=0;z<512;z++){z9[z]=(Kk&~511ull)|z;if(z<505)gv[z]=Kk&~(bu(qK-1)<<((z&3)*12));}}Zx dz(Yb,Y q0 Q q0<qp||n>=size||n>=qP-1)Z;Xy(V.Vd,N,p K7);qp+=(.985-qz)/size Wf ug(Z4,Y j9,S u6=0,Y qf=1.){Xy(V.Vd,N,p[n])U r=n+1-u6;Y0(wv,r,0);Y0(m8,r,0);Map*x=m6,*y=m6+1;bv*u=g4[0],*v=g4[1];x->x8();x->vl[x->ja(0)].m5=0;u[0]={N,-1,0}C j8=X1*Uk;Y qm=1e-12;S end=-1,hu=-1;Y zo=0;B w=[&]Yy{Zj h=qd[a][b]W9(h&Ys*j8-(h Vc;}U by[qP]I Z5{if(!(k&3)&&Yu>j9)Yz y->x8()Kv<r;j J1 v=p[j+u6][k];wv[j]^=z9[v];m8[j]^=gv[v];by[j]=y->ja(wv[j],m8[j])Qd q=Jp bj=Xm,yo=k?V[k-Ko;zo+=w(yo,bj)W2[k]*xr[bj]*qw*qf;R h=1;h<=x->ql;h++){ht&z6=x->vl[h]X z6.m5<0)T R b=0;b<4;b++)Hp=y->W8[b][(z6.rg>>(12*b))&(qK-1)];t;t=y->qp[b][t]){bu q5=z6.z9^y->vl[t].z9;S z=q5&511 X(z&3)!=b||z>=N||q5!=z9[z]||lo[z]>k||hi[z]<k Ul fs=-1e30;S arg Yp i=z6.m5;i>=0;i=u[i].qp We f=u[i].yz+w(u[i].hr,z)X f>fs)fs=f,arg=i;}fs-=z6.u5*xr[z]*qw*qf;ht&to=y->vl[t];to.u5=z6.u5+qR[z]X q>=K)T m7[k][q]={(X7)z,(X7)arg};v[q]={z,to.m5,fs};to.m5=q;if(t==by[r-1]J zq=Vj<N?V[X9:N;Y f=fs-zo+w(z,zq)-w(bj,zq)X f>qm)qm=f,end=k,hu=q;}++q;}Xc!q)Yz Uj(Qk;Uj(x,y)M end<0)Z;B v8=V;Yk=end;k>=0;k--Kj a=m7[k][hu];hu=a.j4;v8[k]=a.v M xd(v8)&&dm(v8)>s.qE()+1e-12 Q jo(v8)<=qQ)s.x8(v8),Wu X6 qf<2.5&&Yu<j9)ug(s,j9,u6,qf==1.?1.5:2.5);}}};O y5 wp;Zu Flow{Zn y6 P[8]={};Xz j4 P={},kx P={}U y7=Wx ue=1.,hv=1.,uh=1.,ui=-1.;Zx v9(Yb,Y qs J hw=0,ja=0,g5 Yp Z5{Kc=Xm,v=k==Uh?N:V[X9;Zn&x9=y6[u][v/64],h=Jl(v&63);hw+=v!=j4[u];ja+=!(x9&h);x9|=h;g5+=L 12,abs(kx[u]-k));kx[u]=k;j4[u]=v M++y7==1)Z;Y z=hw+.03*N;ue+=.2*Ja(hw)/N-ue);hv+=.2*(ja/z-hv)C m9=Xw g5/(9.*z)-(1.23-.46*qs),-.55,.55);uh=exp(0.5625*m9)C nu=hv;if(ui<0&&qs<jk&&qs>=.18&&nu<0.07){ui=qs;jk=qs;}}}vf;Zu ta{S nv=12,g6=5;S g7=2048,p7=5;Y hx=.35,qz=.28;Zu tb{ll q9;Y z9;S w1,wo,g8,q5;Hr hy{tb a[16]U n,nw;Zx cv(tb q J j=n++;Vv j&&a[j-1].z9<q.z9)a[j]=a[j-1],--j;a[j]=q;}Hr ft{qt m;S
hz=0,q5=Wx zm=0,z9=0;};Xf ny(Y amp,D p5,Kc,Kt amp*ys[((p5^D(u*509+v))*0x9e3779b9u)Wb];}Yj n0(Yb,H qb&w,S h,Ku,Y z7,Y fu,D p5,ft&v8){hy xg[41],zt[41]U y8[2]={};Xx j8=X1*Uk Ht bw=jm+s.G>=1.;Yf f=V[h-1],t=V[h];D z4=qd[f][t]I q8=0;q8<2;q8 J1 n=q8?N-h:h;B n5=q8?zt:xg;R vm=0;vm<=L n-1,nv);vm J1 i=q8?h+vm:h-vm;Kc=q8?Vg]:K9 X Ub(u,h-1+q8)>8)T B&q=n5[y8[q8]];q.n=0;q.nw=u X!vm)q.cv({0,0,h,0,0,0});Yv R jy=1;jy<=L n-vm,g6);jy J1 c=q8?i+jy:i-jy;qt m;Ve=q8?h:c;V7=i;X8=(q8?c:h)-1 X!qk(X4)Yz S q5=w.xn(Vh,J3,0)X q5==w.qr Wj p=c?Hs-Ko,d=c<N?Hs]:N;D kw=qd[p][d]+qd[K9][Vg]];D xx=q8?qd[p][t]+qd[K9][d]:qd[p][Vg]]+qd[f][d]U g=S(xx&Ys-S(kw&Ys,r=S(xx Xi-S(kw Xi;ll bx=(Yh[Um]W2 W4*(Yn[i]Qb[Ve])-(Yn[Um]Qb W4*(Yh[i]W2[Ve]);q.cv({bx,g*j8-r*.000002-bx*qf*qw-q5*qa,c,g,r,q5})M q.n)++y8[q8];}}R a=0;a<y8[0];a++)R b=0;b<y8[1];b++Kj&x=xg[a]Ho&y=zt[b]U u=x.nw,v=y.nw;if(u==f&&v==t)T D e=Ki U g=S(e&Ys-S(z4&Ys,r=S(e Xi-S(z4 Xi C td=g*j8-r*.000002+z7;Y te=ny(fu,p5,Qk C u7=Q3;Z6<x.n;Xv{B&l=x.a[i]X bw&&l.z9+y.a[0].z9<u7)Yz Qn<y.n;j++Kj&z=y.a[j]X bw&&l.z9+z.z9<u7)Yz qt m;Ve=l.w1;X8=z.w1-1;V7=Wt+1;m.j=X5;Wg=g+l.wo+z.wo;Wh=r+l.g8+z.g8;V6=l.q9+z.q9;S q5=l.q5+z.q5;Y d=W6-qa*q5;if(d+z7<=0 Ul qy=d+z7+te;if(qy>v8.z9)v8={m,h,q5,d,qy},u7=Q3;}}}Z v8.hz!=0;}Xk bz(H5 ft&v8 Kj&m=v8.m;S h=v8.hz;B b=V.Zy X V7<h)rotate(b+Ve,b+V7,b+h)X m.j>h)rotate(b+h,b+m.j,b+Um);H4)Uq;U1 w.jj(Vh,v8.q5);}Yj g9(Up J h=1+Xg(Uh)X xa&&Xg(8)<p7)h=L Uh,Yo[Q0]+1);ft a;D p5=Kk X!n0(s,w,h,Ur,k2[p5&4095]/zn,hx/zn,p5,a))A bz(s,w,a)X!Hu)Wu Yc}};Xk jf(Yb){R a=0;a<N;++a){yp[a]=-1e9;R c:q6[a])yp[a]=E yp[a],sv(a,c)Vw(a,c)-kr*vd[c]);}}Xk n6(Z4,qb&w,D qe){zz=!zz;Uj(qR,xr);Uj(kh,xt);Uj(kj,kb);reverse(pn.Zy,pn.Qg);Y6 J l=lo[i];lo[i]=Uh-hi[i];hi[i]=Uh-l;yg[i]={S(qR W4,Qy};Uj(vx[i],vd W4;xc[i]Yp j=0;j<i;j++){Uj(SR[i*N+j],SR[j*N+i]);Uj(jd[Vp,jd[j]W4;Uj(bd[Vp,bd[j]W4;Uj(qo[Vp,qo[j]W4;Uj(fk[Vp,fk[j]W4;}}Hp=0;t<Xq;t J1 a P;Y0(a,N,-1)Kb{S v=X3[t]X v>=0)a[v]=u;}Qa X3[t]=a[u];}qg.vh()Ho ea=[&](qc&x){reverse(x.p.Zy,x.p.Qg);x.Wd;};Uj(zb,zf)X xh.v7){m4 w4{};w4.v7=xh.v7;Y0(w4.zq,N,-1 Vs a J1 b=xh.zq[a]X b>=0)w4.zq[b]=a,w4.n[b]=xh.n[a];}xh=w4 M vf.y7 J kw P;Y0(kw,N,N Vs a++){kw[vf.j4[a]]=a;vf.kx[a]=Uh-vf.kx[a];}Xy(kw,N,vf.j4 Vs a++){vf.y6[a][N/64]&=~(Jl(N%64))I b=0;b<a;b++Kj&x=vf.y6[a][b/64]Ho&y=vf.y6[b][a/64]X((x>>(b%64))^(y>>(a%64)))&1)x^=Jl(b%64),y^=Jl(a%64);}}}ea(s);ea(ji);w.x8(s)I Z5 Jr[X9=Jr[k]+w.qN[k];Z6<wp.n;Xv reverse(wp.p[i],wp.p[i]+N)U b3 P,b4 P;Qa{S a=Qj,b=Wk I v:kh[u])a=E a,X5+1)I U7)b=L b,X5-1);b3[u]=a;b4[u]=b;}Xx yv=.47,dis=.65,q9=.72;Qa Wy)if(qo[X2>-100. J i=Wt,j=X5;B y9=Xb a,Jm,S d J q3=k-(d<k)C v1=Y((Yh[k]W2[d])*xr[a]-(Yn[k]Qb[d])*qR[a])*qw;S j3=E 0,E b3[a]-q3,q3-b4[a]))W9 q9*Xw v1,-.4*z8,2.*z8)+dis*z8*Jq.24*j3);}C hc=L y9(u,j,i),y9(v,i+1,j));qo[X2=sv(Qk*X1-Hm*rv(Qk-.075*bd[X2-yv*(hc+z8*.55*abs(i-j)/N);}jq(Ll);s.Wd;ji.Wd;jf(s);kt(s);}Ua vn=32,wa=5;O Y5 Y wq=.29,tf=1.3;Wp h0(Up U2=Xg(N)X xa&&Xg(3)J0)u=Q0 U Hi(Xg(3)J0&&nr[u]){v=u;u=Wa,5))]Qd b=Wt+1,c=X5 X b+2>c)Wq l=L b,1+Xg(wa)),q=L N-c,1+Xg(wa)Jk Xg(2))l=zf[u]X Xg(2))q=zb[v]U a=b-l,d=c+q;if(a<0||d>N)Wq fa=E{b+1,Qj-4,Wc-5}),fb=L{c-1,Wk+6,U6+5}Jk fb<fa)A ll qF=Wv,qD=Yh[d]W2[c],qJ=Ww,qI=Yn[d]Qb[c]U Va[d-1],i=a?V[a-Ko,j=d==N?N:V[d],f=V[b],t=Hs-1];D ja=qd[i][f]+qd[t][j]+Ki;D sub=Vk[i]+Vk[u]+Vk[t]+Vk[y]C p9=tf/zn;Y qm=0;ta::ft v8;R h=fa;h<=fb;h J1 k=V[h-1],z=V[h];D qS=ja+qd
[k][x]+qd[y][z],B0=sub+Vk[k];qt m;Ve=a;V7=b;m.j=c;X8=d-1;Wg=S(qS&Ys-S(B0&Ys;Wh=S(qS Xi-S(B0 Xi;V6=(Yh[h]W2[b])*qJ-(Yn[h]Qb[b])*qF+(Yn[c]Qb[h])*qD-(Yh[c]W2[h])*qI;Y k5=k2[Kk&4095]*p9;Y rh=Wg*X1*Uk-Wh*2.e-6-V6*qf*qw+k5;if(rh+qa*J3<=qm)T qt p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;S xg=w.xn(s,p,w.zg(p),0)X xg==w.qr Wj zt=w.xn(s,p2,w.zg(p2),0)X zt==w.qr Ul q5=W6+k5-qa*(xg+zt)X q5<=qm||!qk(s,p)||!qk(s,p2))T qm=q5;v8={m,h,xg+zt,q5,q5}M!v8.hz)A ta::bz(s,w,v8)X!Hu)Wu Yc}Zu Drift{X7 h2[32]P;S at=Wx tj=-1;Y v9(Yb,S n,Y fv,S jp,Y k7,Y jc J vo=0,xy=at++%n;Y6 U2=Vg],v=Xp(i+1);vo+=h2[xy][u]!=v;h2[xy][u]=v M at<=n)Z 1.;Y vp=(vo+.05*N)/(jp+.05*N)C bj=(N*(1.-exp(-k7*8192*n*.46/N))+.05*N)/(fv+.05*N)C rel=Xw vp/bj,.35,2.5)X tj<0)tj=rel;tj+=.17*(rel-tj)W9 pow(tj,jc);}}tk;Zu Purse{Y c P,p P,eb P,bb P;Zx xx(){Xy(vx,N,eb);Xy(vd,N,bb);Xy(vx,N,c);Xy(vd,N,p)Wf tn(){Xy(eb,N,vx);Xy(bb,N,vd)Wf n7(Yb We xp=.05;Y ub=.92;Y ka=.1;R i=1;i<N;i++U2=K9,v=Vg];D q=Ki C n9=(q&Ys*Ui-(q Vc;Y cz=n9-c[u]-p[v]C d=xp*Xw cz,-z8,z8)C r=.5;c[u]+=r*d+ka*xp*(eb[u]-c[u]);p[v]+=(1.-r)*d+ka*xp*(bb[v]-p[v])Jn y=0;Y6){vx[i]=eb[i]+ub*(c[i]-eb W4+y*.5;vd[i]=bb[i]+ub*(p[i]-bb W4+y*.5;}}}k8;Zu h3{Y k9=-0.9926;Yj cb(Z9,Y rh,Y z7,Y q0,Xu u8,Yj h4,H qb&w,Y qa Q rh+z7<u8-1.78*z8)A B x0=Hj q=qd[x][y]K3/z8;};Yd=Um;Y d0=x0(a-1,b),d1=x0(b-1,c),d2=x0(c-1,a)C h=E{d0,d1,d2}),g=d0+d1+d2-h-L{d0,d1,d2})C q=(rh+z7)/z8;Y z9=(0.37025)*(1.)+(0.1487)*(q0)+(1.2146)*(1./(zn*z8))+(0.09235)*(Jq z7/z8))+(0.4611)*(L 2.,q))+(0.2091)*(h)+(-0.895)*(g)+(-0.2493)*(Xw V6*qf*qw/z8,-1.,1.))+(-0.46725)*Ja(q0>=jk))Ho wm=Hj q=Vk[x]K3/z8;}C p0=wm(a-1,a),p1=wm(b-1,b),p2=wm(c-1,c);z9+=(1.4348)*(E{p0,p1,p2}));z9-=(0.273175)+.9926;Yj tq=z9>=k9;k9=Xw k9+.0022*(tq-(.72*(.45+q0))*h4),-6.,2.)W9 tq;}}fx;Zu ri{S at P,u9=0,n=0,vk P;qc wl;qb fy;Zx j6(Kc Q u>=0&&at[u]!=u9)at[u]=u9,vk K7=u Wf cd(V8&r){++u9;n=0;j6(xa?Q0:Xg(N))U m0=L N,20)I t=0;n<m0&&t<n;t++U2=vk[t],a=Wt,v=Xp(a+1);j6(v);j6(Xp(a-1))Kv<3;j++Q K8 J y=vw[24*u+Xg(L 6,K8))]Xr;j6(Xp(Yo[y]-1))M v>=0&&nr[v])j6(Wa,6))])M Xq J y=X3[Xg(Xq)]X y>=0)j6(Xp(Yo[y]-1));}}}Yj jr(V8&r,Q4 U2=vk[Xg(n)],i=Wt+1,j;if(i<N&&nr[Vg]]&&Xg(2)J v=Vg];j=i;i=Yo[Wa,7))]]+1 Wi{S Hi(Xq&&Xg(6)J0)v=X3[Xg(Xq)U9 j=X5 M i==j||i==j+1)A Yj q8=Xg(2)U jy=Xg(2)?1:Xg(2)?1+Xg(5):q8?zb[V[j]]:zf[K9]X i<j){Ve=q8?i:E 0,i-jy);V7=q8?j:i;X8=(q8?L j+jy,N):j)-1 Wi{Ve=j;V7=q8?L i-1,j+jy):E j+1,i-jy);X8=i-1 M V7==Ve||V7>X8)A xf(X4;Yc}S ec(Up,Y za){cd(s,r)U ts=1024;S b5=0,ya=0;wl=s;fy=w;B jd=[&](){Z s.qE()-qa*Hu-(qf-1.)*Uu*qw;}C Q8=jd()C kw=zl;Wl<ts;++k Q!(k&255)&&Yu>za)Yz Y t=1.78/zn;t*=E.12,1.-Y(k)/ts);qt m X!jr(s,r,m)Wj zg=J3 C xn=W6 C jv=xn+k2[Kk&4095]*t;jv+=z3.ja(X4 X jv+zg*qa<=-.28*z8||!qk(X4 Wj d=w.xn(Vh,zg,0)X d==w.qr)T if(jv>d*qa Q v4.mw(Vh,jv-qa*d))T ue(s,w,m,d)Wi{zl=t*k3;q7=v3 X!zy(s,w,m,jv,Ur,q7))T}++b5;H2 X!Hu)qv(s)C q=jd(Jk q>Q8){wl=s;fy=w;ya=b5;Q8=q;}}s=wl;w=fy;zl=kw;if(ya){H2;}Z!!ya;}}fz;Xf wr=.5;Xk ce(Z4,RNG&zi,Y za Q N>=50)jh(Uy/E Uy,jm+s.G));k8.xx();z3.x8()C va=.12;Xx ed=0.11,tt=0.982,CH=0.059,h5=.058;Yf cg=1,j7=4,p7=6;Xx ch=1.82,wt=.35,h6=0.747;fj=2;gi=.6;Y qq=1./vu;x6=29000/(qq*100+Hm);U8){xc[i]Yp Z0++j)jd[Vp=S(x6*(qq*sv(Ha-Hm*rv(Ha));}x6*=qw;Xx u3=0.874,ml=1.4,rho=.27,cl=.05;Y tj=-1;S uj P;Y6)uj[Vg]]=Xp(i+1)U tu=8;Yf ee=256;bk=1.18;vi=1;gl=7;bl=5;if(N>=50)for(Y&d:ys We u=(Vn(1048576)+.5)/1048576.;d=-log(-log(u));}yt=.82
;mr=.34;ms=.7;z8=W7;v3=12;k3=1.63;bo=30;mv=5;jk=.039;Xx cm=0.76,ef=1,f0=1.5;Yf w5=8;yu=.30;k4=3;Xx eg=2.52;ne=mv;if(ne&&N>=50)zr()C qs=0;Xx h7=eg*1.875,b6=.018;Yf eh=7;ud=4;v2=6;mi=4;mj=hd;Z6<4096;Xv k2[i]=-log((i+.5)/4096.);c7=13;vy=4;mg=2;hd=6;mh=6;c8=1.5;yo=.06;ga=.05;Y5 Yj ei=true;{Xq=qg.qj=0;Y0(zb,N,1);Y0(zf,N,1)Jn zj=0.001+38.0*L 0.01,X1)C T0=zj*.38;Y h8=zj*.055;Y zn=Uy/T0,h9=0.0;long zq=Wx qz=Yu;qz-=wr/(1-wr)*(za-qz)C cn=Uy/E 1e-9,za-qz);Wu long zp=0,q4=0;qb xs;qc ej;Y tv=Yl;S ek=0 Zg H B&x9:xt)ek+=S(x9 Y8);H D qe=N<50?0u:(4*ek<N?6:13);Yf fq=15-cg;if(qe)mf(qe),uf(s);V.reserve(N+16);Yj jw=qe&&Uu<=qQ;if(jw){Y0(xs.zk,N,4);xs.x8(s);xs.zv=true;Qa if(Qj||Wk!=Uh)xs.zv=Zp}Y pd=Uy;S zs=0;Xx em=qe?jt(s):0.0;Y qa=0.0,qf=Uy;B jx=[&](){jw=Zp if(!Ws)Z;B p=vt(V)X xd(p)&&jo(p)<=qQ)s.x8(p);Yv s=ji;Ws=0;Wu}U pe=0,sa=0,en=Wx vq=.625;Y wb=.385;Y5 Y sb=.92,tw=1.1,tx=.28;Y5 S f4=15;RNG yb(zi.s^0xd6b88aa9476ULL);O ta cp;RNG ty(zi.s^0xabb195c18ULL)Zg;;q4++Q(q4&255)J0 We t=Yu;nf=1+k4+S(q4>>10)Jg*cn;qs=q0;tu=q0<.42?10:11;mg=3+(q0<.45?-1:1)*1;if(Hv>=wb&&q0<.956&&!Qo){wb+=.25;va=q0;k8.tn();n6(s,xs,qe);zx.xy();k8.xx();tv=-1e20;B tz=[](B x9 J j4 P;Y0(j4,N,-1);Y6)if(x9[i]>=0)j4[x9[i]]=i;Xy(j4,N,x9);};tz(uj)Ue<L f4,tk.at)Vl tz(tk.h2[k])M Hv>=va){va=q0+.052;if(q0>=.12&&q0<.959)z3.jj(s,q0);Yv z3.zh=0.;uf(s)M Hv>.12&&q0<.958&&!Qo){zp+=fz.ec(s,xs,yb,zn,Ur,za)M Hv>=wq&&!(q4&(vn-1)))Qn<E 1,256/vn);j++)zp+=h0(s,xs,zi,zn,Ur)X Hv>=cp.qz&&q0<.982&&!(q4&(cp.g7-1))&&cp.g9(s,xs,ty,zn,Ur))++zp;if(qe&&q0>=.08+xh.v7*.15)xh.jj(s)X qe&&!Qo)vf.v9(s,q0)X qe Q!wp.n&&q0>=wp.qp){k8.tn();jh(X1);jq(Ll);k8.xx();}wp.dz(s,q0)M qe&&q0>=vq&&q0<.975&&!Ju){vq+=.085;qc b=ji;Y f=ku;wp.ug(b,za,E 0,wp.n-960)Jk ku>f+1e-12&&ku-s.qE()+qa*Ws>(qf-1)*(ji.q9-Uu)*qw){s=ji;s.Wd X jw){Ws=0;xs.x8(s);}}Xc N>=20&&Qo==0 Q!q4||(q4&Xo==0)jf(s);kt(s)M qe Q q0>=.03 Q!(q4&4095))k8.n7(s)M Hb)j2(s,zi)X(q4&4095)J0 We f=s.qE()-qa*Ws;if(f>tv){ej=s;tv=f M(q4&(zx.xv?32767:Xo)J0 Q zx.xv&&Xq==16 Q!(pe%8))qg.qj=12+en++%4;X6!(pe%2))qg.qj=6+sa++%6;Yv qg.qj=pe/2%6;}pe++;qg.dz(ej,tv);zx.xy();tv=Yl;}Xc(q4&511)J0 U2=U5 q4>>8)%N);mc(s,u);mc(s,(u+1)%N);uc(s,u);uc(s,(u+1)%N);me(u,qe);me((u+1)%N,qe);}qf=Uy+wt*em*E 0.0,Uy-q0/h6)M jw We u=q0/tt;if(u>=Uy)jx();Yv{if(q4&&!Ws)++zs;if(q4&&Hb){pd=Xw pd*exp(.10*(CH*.18-zs/32.0)),.04,4.0);zs=0 X!xs.zv&&(q4 Xr)J0)xs.d9(s);}qa=zj*.075*.25*pd*pow(2.0/.075,u*u);}Xc q4&&Hb We se=(zp-zq)/8192.0;Y eo=qe?h5:0.01;Y k7=ch*(qe?1.2:Uy)*.019*pow(eo,q0*(1+ed*(1-q0)))U pg=0;Y6 J&h=uj[Vg]],v=Xp(i+1);pg+=h!=v;h=v Jn fv=N*(1-exp(-ml*k7*8192/N))C vp=pg/(fv+.02)X qe){vp*=vf.uh;if(q0>=tx)vp*=tw*tk.v9(s,f4,fv,pg,k7,sb)M tj<0)tj=vp;tj+=(vp-tj)*rho;Y xp=Xw-cl*log(.025+u3*tj+(1-u3)*se/(k7+1e-6)),-.06,.06);h9=Xw h9+xp,-1.8,Uy);zq=zp;}zn=Uy/(T0*pow(h8/T0,q0)*exp(h9));}zl=k3/zn;qt m;Y zo=-1;if(qe&&q4%ee==0 Q!mp(Wm,zn,qf,jw?qa:0,zo))T}X6 qe&&(zi.s>>60)<(D)cg Q!((zi.s&7)?gj(Wm,j7,p7):r6(Wm,j7,p7)))T}X6 qe&&U5 zi.s>>60))<cg+fq Q(S)(zi.s>>48&15)<tu Q!fan(Wm,zn,Ur*L 10,Ws),zo))T}X6!gh(Wm))T}X6!jr(Wm,qe)Ul d=W6 X jw){d+=z3.ja(X4 U kw=xs.zg(m)C z7=Ji;B t1=[&]Ja u8 Q V9||qs<b6)Z;Y uk=z7*(eg+qs*qs*h7)X qs>=jk+.01&&d+uk<=u8&&U5 zi.s>>34)&15)<w5 Q d+uk+f0*z8<=u8&&d+z7+1.78*z8<=u8)Z;B x0=Xb a,S b Q a<0||b>=N)Z 0.;S Va[b];Zj e=qd[x][y]W9 Jx(e&Ys*Ui+(e Vc;}C re=E{x0(Ve-1,V7),x0(X8,Ve),x0(V7-1,Um)});uk=ef*uk+cm*re M fx.cb(Vh,d,z7,qs,zn,qf,u8,d+uk>u8,xs
,qa)&&qk(X4){q7=qs>=jk?v3:0;if(zy(s,xs,m,d+z7,Ur,q7)){H2;++zp X!Ws)Wu}}}X d+z7+qa*kw<=0){t1(0);T}B t2=Xb x){Z d+z7<=qa*x;}U q5=xs.xn(Vh,kw,t2)X q5==qb::qr||t2(q5)Q!V9&&qs>=b6 J z0=V[Ve],z1=V[V7]U pay=xs.zv?0:xs.qo[Ve]*xs.qu(z0,Ve+Um-V7)+xs.qo[V7]*xs.qu(z1,Ve);t1(qa*(pay-kw));}T}if(v4.mw(Vh,d+z7-qa*q5))T if(!(V9==2?p8(X4:V9?xu(X4:qk(X4)Q!V9&&S(zi.s>>50&15)<eh&&he(Vh,xs,z7,Ur,zi)){zp++X!Ws)Wu}T Xc!V9){Yj ep=Zp if(qs>=jk&&qs<=.953&&d<qa*q5){q7=v3;ep=zy(s,xs,m,qa*q5,Ur,q7)M!ep)ue(s,xs,m,q5)Wi{x5(X4;xs.jj(Vh,q5);}H2 Wi{if(d<0&&d+(Ji)<=0)J5;}zp++X!Ws&&(d>0||jw||qf!=Uy)&&Uu<=qQ)Wu}k8.tn();jx();Wu xa=0;}HX AI VF sg(Uv s){VF a[4];Z6<4;Xv a[i]=Yg(s[2*i],s[Jd{0,8,1,9,4,12,5,13})+Yg(s[2*i],s[Jd{2,10,3,11,6,14,7,15});Z6<2;Xv a[i]=Yg(a[2*i],a[Jd{0,1,8,9,4,5,12,13})+Yg(a[2*i],a[Jd{2,3,10,11,6,7,14,15})W9 Yg(a[0],a[1],VI{0,1,2,3,8,9,10,11})+Yg(a[0],a[1],VI{4,5,6,7,12,13,14,15});}AI Zx f5(F*o,Y7*t,Yf*ix,S n){Z6<n;i+=8)*Yi(o+i)=(VF)qx(t,*(Wr*)(ix+i));}AI VF si(VF x){x=x>80.f?VF{}+80.f:x;x=x<-80.f?VF{}-80.f:x;VF t=x*1.44269504f;VI n=Yr(t+200.5f,VI)-200;VF r=(t-Yr(n,VF))*.693147181f;Z(VF)((n+127)<<23)*(1+r*(1+r*(.5f+r*(.1666667f+r*(.0416667f+r*.0083333f)))));}AI VF sj(VF x){VI i=(VI)x;VF m=(VF)((i&0x7fffff)|0x3f800000),t=(m-1)/(m+1),q=t*t;Z Yr((i>>23)-127,VF)*.693147181f+2*t*(1+q*(.33333333f+q*(.2f+q*.142857f)));}AI F hs(VF s){Z s[0]+s[1]+s[2]+s[3]+s[4]+s[5]+s[6]+s[7];}AI F hm(VF s){F x=s[0]I i=1;i<8;Xv x=E x,s W4 W9 x;}Zu xo{F er=50;Ua qH=511;Qh W Xh Xh,qC Xh Xh,vb Xh,es Xh,el Xh,fd Xh,qP[512*Kf;F*al,*be,*g,*z4,*tm;Uw b7;S KS=0,K=0;Ym)S ra Xh,ca Xh C t3 P,et P,xq=10,j5=1,zw P,rj P,qO[Hq,qI[Hq,mu=1,cq=0,t0=Jp eu=0,qj P,k0=-1;Yt>in[Hq,kc[Hq;Zu sm{S a,b;Uw f,h;};Zl<sm>pr;Uw ew,ex;S t4[Hq;Zx t5(Yf*p){qO[0]Yp Z5 qO[X9=qO[k]+qR[Us];qI[N]=0;Yk=N;k--;)qI[k]=qI[X9+xr[Us]Wf f6(Y b){xq=b;Ut(W,Uc W);Y7 c=xq*.01,d=-Hm*xq/j5;Y6){Qh x Xh Kv<512;j++)x[j]=-80;Kh x[j]=c*H3)-b;R Z0 j+=8)*Yi(W[i]+j)=si(*Yi(x+j))I j=N;j<512;j++)W[Vp=0;W[i][i]=0;}Z6<512;Xv Qn<512;j++)qC[j][i]=W[Vp;nh=0 Wf f7(Y qn We u=100*qn;Kh t3[j]*=j5/u;j5=u Wf qz(Y qn){j5=100*qn;Wl<=N Vl in[k]Un,kc[k]Un U3 in[Ql].Z3 j),kc[Js+1].Z3 j);Yt>fr;K Yp Z5{Vx)fr.Z3 Zt)I Uo Q fr.Xe)Zt=K++;Yv Zt=fr.back(),fr.pop_back();}}K=(K+7)/8*8;KS=K%256?K:K+8;Zm z=Zm(KS)*(N+1);b7.Xt 5*z+16,0);F*p=b7.Vd;p+=(-Qz)p/4)&7;al=p;be=al+z;g=be+z;z4=g+z;tm=z4+z;t4[0]Yp Zo t4[j+1]=t4[j]+(Js-Ql+8)/8*8;ew.Xt t4[N]+8,0);ex=ew;pr.clear(Vs a++)R b:xt[a])if(hi[a]>=lo[b])pr.Z3{a,b,Uw((hi[a]-lo[a]+8)/8*8,1),Uw((hi[b]-lo[b]+8)/8*8,1)});Y0(t3,N,0.);Y0(zw,N,1.);k0=-1;}F at(Jm,S j)Jb al[k*KS+Uf*be[k*KS+Uf Wf ey(){Xx u=mu*qw/j5;Xf pt[508],pq[508];pt[0]=pq[0]Yp Z5 pt[X9=pt[k]+qO[k],pq[X9=pq[k]+qI[X9;fill(ex.Zy,ex.Qg,0.f)Ho ja=Xb j,H Uw&v){F*x=&ex[t4[j]]V0 Zr<v Y8;i J2 a;Zz&a,&v[i],Kg;a=sj(a);VF b;Zz&b,x+i,Kg;b+=a;Zz x+i,&b,Kg;}}Zg B&e:pr)ja(e.a,e.f),ja(e.b,e.h)U3{S l=Ql,h=Js+1;rj[j]=u*(Qm*(pt[h]-pt[l])+qR[j]*(pq[h]-pq[l]))/(h-l);et[j]=t3[j];Y7*x=&ex[t4[j]];F*y=tm+Zt;Yk=l;k<h Vl y[k*KS]=x[k-l];}Qh a0 Xh,a1 Xh,a2 Xh;Y0(a0,512,-1e30f);Y0(a1,512,0.f);Y0(a2,512,0.f);cq Yp Z5{Vx)a0[Uf=-1e30f,a1[Uf=a2[Zt]Yp Uo)if(Kp>1e-3)a0[Uf=xq*(rj[j]+t3[j]),a1[Uf=xq*u*Qm,a2[Uf=xq*u*qR[j]X k<=k0)T Y7 t=qO[k],q=qI[X9;VF x=VF{}-1e30f,*b=Yi(z4+Ux*m=Yi(tm+k*KS)Je w=(Yi a0)[i]-(Yi a1)[i]*t-(Yi a2)[i]*q+m[i];b[i]=w;x=w>x?w:x;}F c=hm(x);cq+=c Je y=b[i]-c;b[i]=si(y<-er?VF{}-er:y);}}}Zx x9(S r){f5(qP+r*KS,qC[ra[r]],ca,K)Wf rn(S c){Qh t Xh;f5(t,W[
ca[c]],ra,K)I Vr++)qP[r*KS+c]=t[r]Jn ct(Xx*l,Y*gr){++eu;Y z=cq;Yf n=K/8,s0=E k0,0)I Z0 j J2 x;Jv x[i]=j+i<N?F(xq*(l[j+i]-et[j+i])):0.f;*Yi(el+j)=si(x);}Ut(es,Uc es);Y0(ra,512,qH);Y0(ca,512,qH)U3 if(Ql<=s0&&Js>=s0)es[Uf=el[j],Kl=Km=j;R Vr++)x9(r)I k=s0;k<N Vl{VF*H6*G=Yi(g+Ux*b=Yi(z4+Ux*e=Yi es,s{}X k>s0||k0<0 Q k>s0)V5:in[k])es[Uf=el[j];Xn)G[i]=b[i]*e[i]M k==s0){Xn)s+=Hy=k0<0?G[i]:(Yi vb)[i]Wi{Vx)Lc+Zt*KS,0,K*4)I Uo)Kl=j,x9(Zt);Uv qJ=Yi(al+(k-1)*KS)I Vr J2 v[8]={};Y7*m=qP+r*KS;Xn,m J2 p=qJ[i];v[0]+=*Yi m*p;v[1]+=V1+W5[2]+=V1+2*W5[3]+=V1+3*W5[4]+=V1+4*W5[5]+=V1+5*W5[6]+=V1+6*W5[7]+=V1+7*KS)*p;}s+=qS[r/8]=sg(v)*G[r/8];}Vx)He)I Uo)Km=j,rn(Zt);}F t=hs(s);z+=log(t);t=1/t;Xn)Hy*=t;}R c=0;c<K;c++)be[(Uh)*KS+c]=ra[c]!=qH;Yk=Uh;k>s0;k--){V5:in[k])He)I j:kc[k])Km=j,rn(Zt);Qh ez Xh;VF*qS=Yi(be+(k-1)*KS),*x=Yi(be+Ux*G=Yi(g+Ux*y=Yi ez,s{};Xn)y[i]=x[i]*G[i],Hy=VF{}I Vr J2 b=y[r/8]X hs(b)J0)T VF c[8]I q=0;q<8;q++)c[q]=VF{}+b[q];Y7*m=qP+r*KS;Xn,m+=8)Hy+=*Yi m*c[0]+V1+Kq[1]+V1+2*Kq[2]+V1+3*Kq[3]+V1+4*Kq[4]+V1+5*Kq[5]+V1+6*Kq[6]+V1+7*Kq[7];}Xn)s+=Hy;F t=1/hs(s);Xn)Hy*=t;V5:in[k])Lc+Zt*KS,0,K*4)I j:kc[k])Kl=j,x9(Zt);}Ut(fd,Uc fd)U3 gr[j]=Kp>1e-3?-Kp:0,z-=xq*(Kp>1e-3?Kp*l[j]:0)I k=s0;k<=N;k++Q k>s0)Vx)gr[j]+=fd[Uf,fd[Uf=0;Jo==N)Yz VF*H6*b=Yi(be+Ux*v=Yi fd,s{};Xn)s+=Hy*b[i];F t=1/hs(s);Xn)b[i]*=t;Jo>k0)Xn)v[i]+=Hy*b[i];}Z z/xq;}Ua qL=12;Y sH[qL]P,yH[qL]P,rH[qL]U nh=Wx ug(S t6,Y sn We gr P,d P,l2 P,g2 P,f=ct(t3,gr),cz=0;B e0=[&](Xx*a,Xx*b We s Yp Zo s+=a[j]*b[j]W9 s;}I it=0;;it++){cz Yp Zo cz+=fabs(gr[j]Jk cz<sn||it>=t6)Yz Y aa[qL]U m=L nh,qL);Xy(gr,N,d)I t=1;t<=m;t J1 h=(nh-t)%qL;aa[h]=e0(sH[h],d)*rH[h]U3 d[j]-=aa[h]*yH[h][j]Jn c=.5/xq;if(m J h=(nh-1)%qL;c=1/(rH[h]*e0(yH[h],yH[h]));}Kh d[j]*=c;Hp=m;t;t--J h=(nh-t)%qL;Y b=e0(yH[h],d)*rH[h]U3 d[j]+=(aa[h]-b)*sH[h][j]Jn gd=e0(gr,d),mx Yp Zo mx=E mx,fabs(d[j])Jk gd<=0 Q!nh)Yz nh=0;T}Y st=Jq 10/xq/mx),f2=Jp tr=0 Zg;tr<8;tr++,st*=.35){Kh l2[j]=t3[j]-st*d[j];f2=ct(l2,g2)X f2<=f-1e-4*st*gd+1e-6*fabs(f))Yz}if(tr==8 Q!nh)Yz nh=0;T}S h=nh%qL;Kh sH[h][j]=l2[j]-t3[j],yH[h][j]=g2[j]-gr[j]C sy=e0(sH[h],yH[h]Jk sy>1e-12)rH[h]=1/sy,nh++;Xy(l2,N,t3);Xy(g2,N,gr);f=f2;}ct(t3,gr)W9 cz Wf t7(F ka){Ke c[Kf,d[Kf U3{F*x=&ew[t4[j]];Y7*a=al+Zt,*b=be+Zt;Yk=Ql;k<=Js Vl x[k-Ql]=k>k0?a[k*KS]*b[k*KS]:0;}Hw&e:pr){Yf a=e.a,b=e.b;if(zw[b]<=1e-3)T Yf la=lo[a],lb=lo[b],ha=hi[a],hb=hi[b];Y7 da=1-zw[a]X zw[a]<=1e-3){fill(e.h.Zy,e.h.Qg,1.f);T}F t=0,u=0,q=da,v=da;Y7*ma=&ew[t4[a]],*mb=&ew[t4[b]]Ue<=hb-lb Vl t+=c[k]=mb[k]/e.h[k]Ue<=ha-la Vl q+=d[k]=ma[k]/e.f[k];Y7 ti=t>1e-9f?1/t:0,qi=q>1e-9f?1/q:0;Yk=E ha,hb);k>=la;k--Q k<=ha){F&f=e.f[k-la];f+=((ti>0?E 1e-4f,u*ti):1.f)-f)*ka M k>=lb&&k<=hb)u+=c[k-lb];}Yk=L la,lb);k<=hb;k++Q k>=lb){F&f=e.h[k-lb];f+=((qi>0?E 1e-4f,v*qi):1.f)-f)*ka M k>=la&&k<=ha)v+=d[k-la];}}}Zx yd(Y ka){Xf o P,p P;Qh a1 Xh={},a2 Xh={}I Z5{Vx)a1[Uf=a2[Zt]Yp Uo)a1[Uf=Qm,a2[Uf=qR[j];o[k]=Us=0;Jo<=k0)T VF x{},y{},*H6*qQ=Yi(be+k*KS)Je w=Hy*qQ[i];x+=w*(Yi a1)[i];y+=w*(Yi a2)[i];}Us=hs(x);o[k]=hs(y)Jn t=k0<0?0:t0;Yk=k0+1;k<=N Vl{qO[k]+=(t-qO[k])*ka;Jo<N)t+=o[k];}t=0;Yk=Uh;k>k0;k--){t+=Us;qI[k]+=(t-qI[k])*ka;}}Y b8(S qD,S t6,Y sn,F ka We e Yp r=0;r<=qD;r++){ey();e=ug(t6,sn)X r<qD)t7(ka),yd(.8);}Z e;}Hr so{Kr>Zu St{Zn b[WN];F v,c2,qf;S zq;};O Y5 F NO=-1e30f;Qh nt Xh,Oc Xh,BT[64][256],LS[513*Kf U LK=0;D Jj P8[256][8];Y7*LP[513];Uw b9;F mb[513];Zl<Zl<D>>uj;Uw cs,z4;Zl<D>ci,fy,hk;Uw sk,ph
;Zl<array<F,1>>dum;Y occ=.8;F eps=1e-4,wbe=1,e1=1;ll f8=0,e2=0,sp=0,e3=0,ro=Wx qm=-1,db=0;Yt>dd,x7;Y vc=-1;Y j9=0,rs=0,rw=1e-9;S xl=80,RR=1,RS=5;Y RQ=0;Zl<Jj>bc;Y RT=3,jw=.3,ka=.6;Uw e4,rp;Qh L1 Xh Xh,L2 Xh Xh;Zx x8(){ftz()I m=0;m<256;m J1 n=0;Jv if(m>>i&1)P8[m]K7=i Zg;n<8;)P8[m]K7=0;}}Zx vr(H xo&G,S z6){Yf KS=G.KS;e4.Xd(Zm(KS)*(N+2)+8);rp.Xd(e4 Y8);Ke y[Kf,z[Kf U3{S l=E Ql,z6-1),h=Js+1;if(l>=h)T F s=Jp n=0;Yk=h;k>l;k--Q k<h)s+=G.at(k,j);F q=L 1.f,E 0.f,s));y[n]=E q,eps);z K7=E 1-q,eps);}Z6<n;i J2 a;Zz&a,y+Hk);Zz y+i,&a,Kg;Zz&a,z+Hk);Zz z+i,&a,Kg;}Xn)e4[(h-i)*KS+G.Uf=y[i],rp[(h-i)*KS+G.Uf=z[i];}}Kr>OX Zx ec(xo&G,S W){Yf K=G.K,n8=K/8,n32=(n8+3)/4*4;LK=G.KS;K4.mu;uj.Xt N,{}Jk W>9999){Hw*v:{&cs,&sk,&ph}Ks(10*W)Zg B*v:{&ci,&hk}Ks(10*W);}vr(G,0);{Y7 c=G.xq*.01,d=-Hm*G.xq/G.j5;Y6)Kh L2[j][i]=L1[Vp=c*H3)-F(G.xq);}Q9<Qi>>xm,nx;if(W>9999)Hw*v:{&xm,&nx}Ks(5*W);xm.Xt 1,Qi>{});F qf Yp Zo qf+=Qm;xm[0].qf=qf;xm[0].zq=K;Ym)S ag[Kf,ca[Kf;Y0(ag,520,Kn);Y0(ca,520,Kn)C x0=.2,q2=30;F e5=0;Z6<512;Xv L1[Kn][i]=L2[Kn][i]=0;Y0(LS+K*LK,K,0.f)C t0=j9>0?Yu:0,df=0;ll dh=f8;bc.Xt N+1,0)X xl)Yk=0,l=N;k+2<N Vl if(RQ>0?(Uh-k<=RQ*l&&l-(Uh-k)>=5)||l-(Uh-k)>=xl:(Vj)%xl==0)bc[k]=1,l=Uh-k;O Zn pm Xh[WN];Zn qL[WN];Yj pc Xh;Zu MQ{F sc;D id;};Zl<MQ>mq;R Z5{V5:G.kc[k])if(ag[G.Uf==j)ag[G.Ld r=G.Zt;ag[r]=j;Qh t Xh;f5(t,L2[j],ca,K)I c=0;c<K;c++)LS[c*LK+r]=t[c];}R Xj)qL[w]Yp j:G.kc[X9)qL[G.Zt>>6]|=1ull<<(G.Zt&63);Y7 Ts=G.qO[X9;H Zm n=xm Y8;F t8=0;{S c=0 Qp<n;q+=1+n/64)t8+=xm[q].qf,c++;t8/=c M j9>0&&k>40&&!(k&7)&&f8>dh We now=Yu,wn=(now-t0-df)/(f8-dh),xg=j9-now;R i=k;i<N;Xv if(bc[i])xg-=rs/rw*(N-i-1);W=L 45000.,E 3000.,xg/(N-k)/E wn,1e-9)));}F e6=0,f9=0,dl Xh;Y7*be=G.be+k*G.KS,*K5 I Vr J1 j=ag[r];pc[r]=Zp if(j==Kn){nt[r]=NO;Oc[r]=dl[r]=0;T}F w=ly[r]-e1*F(G.xq*(G.t3[j]+G.rj[j]));dl[r]=ln[r]-w;e6+=w;Oc[r]=cc*qR[j];f9=E f9,Oc[r]);nt[r]=wbe*(be[r]>0?log(be[r]+1e-30f):-69.f)+dl[r]-cc*(Qm*Ts-F(qR[j])*Qm+qR[j]*t8)I Xj)pm[r][w]Yp p:kh[j])if(hi[p]>=k Q lo[p]<k)pm[r][G.qj[p]>>6]|=1ull<<(G.qj[p]&63),pc[r]=true;Yv nt[r]=NO;}}R g=0;g<n32;g++){F*t=BT[g];t[0]Yp m=1;m<256;m J1 l=Vi(m);t[m]=t[m&(m-1)]+(g*8+l<K?dl[g*8+l]:0);}}z4.Xd(n);Y0(mb,K+1,NO);mq Un;e2+=n Qp<n;q++){Kx[q];H D Jj*y=(H D Jj*)s.b;F Kz,d Yp g=0;g<n32;g+=4)a+=BT[g][y[g]],b+=BT[g+1][y[g+1]],c+=BT[g+2][y[g+2]],d+=BT[g+3][y[g+3]];F x=s.v+e6+((a+b)+(c+d))-cc*(s.c2-Ts)*s.qf,dp=t8-s.qf;Zn m Yp Xj)m|=qL[Jy __builtin_expect(m!=0,0)J d4=0,r Yp Xj){Zn z=qL[Jy z)d4+=__builtin_popcountll(z),r=w*64+Vy(z);}z4[q]=NO;if(d4==1)mq.Z3{x+nt[r]+LS[s.zq*LK+r]+dp*Oc[r],D(q<<9|r)});T}z4[q]=x;x+=E 0.f,dp*f9)X x>mb[s.zq])mb[s.zq]=x;}F Q8=NO,mk[513]I c=0;c<=K;c++Q mb[c]<=NO)T VF x=VF{}+NO;Hl*nz=(Uv)nt;Le+nz[i];x=y>x?y:x;}mk[c]=hm(x);Q8=E Q8,mb[c]+mk[c]);}Hw&x:mq)Q8=E Q8,x.sc);Xx zw=W/(1-x0);Zm xp=max<Zm>(1,n/min<Zm>(2000,max<Zm>(200,W/16)));F f4=-1e20f;if(Q8<=-1e25f){qm=-1;Z;}B t9=[&]Qz q,F th,F*os,D*oi)AL{Kx[q];Y7 bs=z4[q],dp=t8-s.qf,tp=bs+E 0.f,dp*f9);Y7*p=LP[s.zq]U o=0 Zg;tp+p[0]>th;p+=24){VF sc=bs+*(Uv)p+dp*((Uv)p)[1];VI sl=((Wr*)p)[2],wd,ix=sl>>5;if(WN<=4){VI bb=*(H VX*)s.b;wd=Yg(bb,ix)Wi Jv wd[i]=((Yf*)s.b)[ix[i]]U m=y4((VI)(sc>th))&~y4(wd<<(31-(sl&31)));VB pb;Zz&pb,P8[m],8);VI pv=Yr(pb,VI);VF a=Yg(sc,pv);VI b=Yg(sl|S(q<<9),pv);Zz os+o,&a,Kg;Zz oi+o,&b,Kg;o+=__builtin_popcount(m);}Z o;}I att=0;;att++,q2*=2){Y7 wc=n*20<zw||att>4?-1e20f:Q8-q2;b9.Xd(Zm(K+1)*(K+16)*3+64);F*lp=b9.Vd;lp+=
(-Qz)lp/4)&7;R c=0;c<=K;c++){LP[c]=lp;if(mb[c]>NO){Y7 w1=wc-mb[c];Zu E2{F k;S r;}e[Kf U m=0;Hl*nz=(Uv)nt;if(mk[c]>w1)Le+nz[i]I z=y4((VI)(y>E w1,-1e25f)));z;z&=z-1 J r=Vi(z);e[m++]={y[r],i*8+r};}Xc m>24)sort(e,e+m,[](H E2&a,H E2&b){Z a.k>b.k;});Yv R a=1;a<m;a++){E2 x=e[a]U b=a Zg;b&&e[b-1].k<x.k;b--)e[b]=e[b-1];e[b]=x;}R a=0;a<m;a+=8,lp+=24)Jv{Yj u=a+i<m;lp[i]=u?e[a+i].k:NO;lp[8+i]=u?Oc[e[a+i].r]:0;((S*)lp)[16+i]=u?e[a+i].r:0;}}Jv lp[i]=NO,lp[8+i]=0,((S*)lp)[16+i]=0;lp+=24 M n*20<zw){q2=60;Yz}ph Un;Ke os[1024];O D oi[1024]V0 q=xp/2;q<n;q+=xp Q z4[q]<=NO Wj m=t9(q,wc,os,oi);Z6<m;Xv ph.Z3 os W4;}for(Zm q=xp/2;q<mq Y8;q+=xp)if(mq[q].sc>wc)ph.Z3 mq[q].sc);Zm rk=zw/xp;if(ph Y8>rk+1){Qr+rk,Vt;f4=ph[rk];q2=E 4.,1.3*(Q8-f4)+1);Yz}if(wc<=-1e19f){q2=60;Yz}}H Zm sq=2*Zm(zw)+64*(K+16)+1024;if(cs Y8<sq)cs.Xd(sq),ci.Xd(sq);Zm nc=0;B ye=[&]Qz to){ph.Xt cs.Zy,cs.Zy+nc);Qr+to,Vt;f4=ph[to];Zm m=0 V0 c=0;c<nc;c++){cs[m]=cs[c];ci[m]=ci[c];m+=cs[c]>f4;}nc=m;}Qp<n;q++Q z4[q]>NO)nc+=t9(q,f4,&cs[nc],&ci[nc]Jk J8);}Hw&x:mq)if(x.sc>f4){cs[nc]=x.sc;ci[nc++]=x.id;if(J8)M nc>1.25*zw+64)ye(zw);e3+=nc X!nc){qm=-1;Z Qd lg=8;Vv(1u<<lg)<nc*2)lg++;fy.Xt 1u<<lg,0);nx.Xd(nc);hk.Xd(nc);sk.Xd(nc);D m=0;Y7 t4=e5;F mx=NO V0 c=0;c<nc;c++){H D id=ci[c],r=id&511;Kx[id>>9];Yf j=ag[r]X pc[r]){Zn z Yp Xj)z|=pm[r][Jy z)T}Qi>&t=nx[m]I Xj)t.b[w]=(s.b[w]|(r>>6==D(w)?1ull<<(r&63):0))&~qL[w];O H Zn mu_[8]={0x9E3779B97F4A7C15ull,0xC2B2AE3D27D4EB4Full,0x165667B19E3779F9ull,Jz,0xA0761D6478BD642Full,0xE7037ED1A0B428DBull,0x8EBC6AF09C88C6E3ull,0x589965CC75374CC3ull};Zn h=r*0xFF51AFD7ED558CCDull;R Xj)h+=t.b[w]*mu_[w]^h>>29;h^=h>>32;h*=Jz;D x=h>>(64-lg),tg=h&255;Y7 v=s.v+LS[s.zq*LK+r]-cc*Qm*s.c2-t4;S at=-1 Zg;fy[x];x=(x+1)&((1u<<lg)-1)Q(fy[x]&255)!=tg)T D i=(fy[x]>>8)-1;H Qi>&o=nx[i];Yj e=o.zq==S(r)I Xj)e&=o.b[w]==t.b[w]X e){at=i;Yz}Xc at>=0){sp++X v>nx[at].v)nx[at].v=v,sk[at]=cs[c],hk[at]=(id>>9)<<9|j,mx=E mx,v);T}t.v=v;t.c2=s.c2+qR[j];t.qf=s.qf-Qm;t.zq=r;hk[m]=(id>>9)<<9|j;sk[m]=cs[c];mx=E mx,v);fy[x]=++m<<8|tg M!m){qm=-1;Z;}x0=.7*x0+.3*L.75,1-Y(m)/nc)X m>1.1*W+64){ph.Xt sk.Zy,sk.Zy+m);Qr+W,Vt;F c=ph[W];D o=0 Zg D Zr<m;Xv if(sk[i]>c)nx[o]=nx[i],hk[o++]=hk[i];m=o;}f8+=m;nx.Xd(m);uj[k].Xt hk.Zy,hk.Zy+m);e5=mx;xm.Uj(nx)I j:G.kc[k])if(ca[G.Uf==j)ca[G.Ld c=G.Zt;ca[c]=j;f5(LS+c*LK,L1[j],ag,K)M bc[k]We a=Yu;ba<WN>(G,k,xm);a=Yu-a;df+=a;rs+=a;rw+=N-k-1;}}cu<WN>(xm);}Kr>Zx ba(xo&G,Jm,Zl<Qi>>&xm){Yf K=G.K;K4.mu,Ts=G.qO[X9;Y7*K5,*be=G.be+k*G.KS;Ke dl Xh U e7 Xh;Y0(e7,512,-1)U3 if(Ql<=k&&Js>k)e7[G.Uf=j;R Vr++)dl[r]=e7[r]<0?0:ln[r]-ly[r]+e1*F(G.xq*(G.t3[e7[r]]+G.rj[e7[r]]));Uw sc(xm Y8);F Q8=NO Qp<xm Y8;q++Kj&s=xm[q];F x=s.v-cc*(s.c2-Ts)*s.qf+wbe*log(be[s.zq]+1e-30f)I e=Hf=s.b[e];b;b&=b-1)x+=dl[e*64+Vy(b)];sc[q]=x;Q8=E Q8,x)Jn rq=0;Ke fd Xh;Ut(fd,Uc fd);Ut(G.vb,Uc G.vb);G.t0=0 Qp<xm Y8;q++We w=jw*(sc[q]-Q8)X w<-12)T w=exp(w)Ho&s=xm[q];rq+=w;G.vb[s.zq]+=w;G.t0+=w*s.c2;R e=Hf=s.b[e];b;b&=b-1)fd[e*64+Vy(b)]+=w;}R Vr++)G.vb[r]/=rq;G.t0/=rq;Y0(G.zw,N,1.)U3 if(Js<=k)G.Kp=0;X6 Ql<=k)G.Kp=E 0.,1-fd[G.Uf/rq);G.k0=k;G.nh=Wx dt=G.t0-G.qO[X9 I m=Vj;m<=N;m++)G.qO[m]+=dt*Y(N-m)/(N-k-1.);G.b8(RR,RS,RT,ka);vr(G,Vj);}Kr>Zx cu(Zl<Qi>>&xm){Yt>id(xm Y8)V0 Zr<id Y8;Xv id[i]=i;S kp=min<S>(id Y8,60);X0(id.Zy,id.Zy+kp-1,id.Qg,[&]Yy{Z xm[a].v>xm[b].v;});qm=vc=-1;R q=0;q<kp;q++){Yt>r(N);D c=id[q]I k=N;k--;){D x=uj[k][c];r[k]=x&511;c=x>>9 Jn g=0,e=0,t=0,co=jg;R Z5
{Jo)g+=sv(r[k-1],r[k]),e+=rv(r[k-1],r[k]);co+=t*xr[r[k]];t+=qR[r[k]]Jn f=(jm+g)/(jm+100.*(Uh))*100*exp(-co*qw-Hm*e)X f>vc)vc=f,x7=r,db=g;if(co<=qQ&&f>qm)qm=f,dd=r;}}Zx go(xo&G,S W){G.K<=128?ec<2>(G,W):G.K<=256?ec<4>(G,W):ec<8>(G,W);}};O xo gd;O so bm;Wp e8(qc&xm,Y j9 We e9=wr;wr=0;Yt>p(N);Y6)p[i]=i;sort(p.Zy,p.Qg,[](W3 b J x=lo[a]+hi[a],y=lo[b]+hi[b]W9 x<y||(x==y&&a<b);});gd.qz(1/(jm+88.*(Uh))Jk gd.K>(gd.pr.Xe?.5:.3)*N){ll z=0;Y6)Qn<i;j++)z+=L qR[i]*Qm,qR[j]*xr[i]Jk!gd.pr.Xe&&gd.K>.55*N)wr=-.12 X!gd.pr.Xe||N<99||z<.05*qQ)A j9*=.5;e9=.35;}bm.x8();gd.t5(p.Vd)C Q8=-1;H1<6;z5++Q z5){gd.t5(bm.x7.Vd);gd.k0=-1;Y0(gd.zw,N,1.);gd.f7(1/(jm+bm.db));}gd.f6(20);gd.b8(z5?3:6,12,8,.6);bm.j9=z5?j9:0;R w=z5?30000:100;;w*=10){bm.go(gd,w)X!bm.x7.Xe||w>3000)Yz}if(bm.x7.Xe)Yz if(bm.qm>Q8){Q8=bm.qm;xm.x8(bm.dd);qv(xm)M(z5&&Q8>0)||Yu>j9)Yz if(bm.qm<0)gd.mu*=1.5;}bm.uj Un X Q8>0)wr=e9;Z Q8>0;}LX S main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=Hz==nullptr;H Jj*tl=Hz;Xx TL=tl?atof(tl):4.75;RNG zi(32769009469546ULL);fe();N U0;L0=zd();qQ=zd();Qv.Xd(N);qR.Xd(N);xr.Xd(N);dj.Xd(N);jm=0;Y6){Qv[i]=wu();qR[i]=zd();xr[i]=zd();dj[i]=zd();jm+=Qv[i];jg+=xr[i]*L0+qR[i]*dj[i];}SR.Xt(Zm)N*N,0)J9=L vg(),100000u)J9|=L vg(),1000u)<<17;S qP U0;xt.Xt N,{});kh.Xt N,{})I e=0;e<qP;e++U2 U0-1,v U0-1;xt[u].Z3 v);kh[v].Z3 u);}lo.Xd(N);hi.Xd(N);Y6){lo[i]U0-1;hi[i]U0-1;}qB=jm+100.0*(Uh);qw=Uy/Ja)qQ;jz();Y6)yg[i]={S(qR W4,Qy}C we Yp a=0;a<N;a++We m Yp b=0;b<N;b++)m=E m,sv(K6);we+=m;}vu=E Uy,jm+0.7*we)Kb Wy)Ki=(Jh);c5=.15;uw();jh(Uy/vu);z2();Yt>c3=ko([](S,Kt ur(v);}Jk c3.Xe||!xd(c3)){Zl<Jj>nb(N,0);c3 Un;ff(nb,0,&c3)M!xd(c3))Z 1;qc xm;xm.x8(c3);qv(xm)X N>=2 Q N>=12&&!e8(xm,TL*.5))for(;xm.q9>qQ&&Yu<TL*.9;){qc a=xm;ua(a,zi,L TL*.96,Yu+TL*.065)Jk a.q9<xm.q9)xm=a;}{S ul=0;U8)ul+=hi[i]-lo[i];zx.xv=ul>.26*N*N&&qP<2*N;R r=N<150?4:1;r;r--We t=Yu;wp.n=0;wp.qp=wp.qz;ce(xm,zi,t+(TL*.95-t)/r);}xm=Ju?xm:ji;if(N>=50&&!Ju Q wp.n)wp.ug(xm,L TL*.985,Yu+TL*0.05));}Xc!Ju)xm=ji;}B&kc=Ju?xm.p:ji.p;string ez;R Z5{ez+=to_string(kc[zz?Uh-k:k]+1);ez+=Vj<N?' ':'\n';}fputs(ez.c_str(),stdout)W9 0;}
