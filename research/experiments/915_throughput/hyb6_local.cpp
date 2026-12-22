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
AI VI qu(const void*p_,VI i_){return(VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},4);}AI VI fy(const void*p_,VI i_){return(VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},2)<<16>>16;}AI unsigned m6(VI x_){return __builtin_ia32_movmskps256((VF)x_);}AI bool nf(VH x_){return __builtin_ia32_ptestz256((VL)x_,(VL)x_);}AI void ftz(){__builtin_ia32_ldmxcsr(0x9fc0);}
#else
AI VI qu(const void*p_,VI i_){VI r_;for(int l_=0;l_<8;l_++)r_[l_]=((const int*)p_)[i_[l_]];return r_;}AI VI fy(const void*p_,VI i_){VI r_;for(int l_=0;l_<8;l_++)r_[l_]=((const int16_t*)p_)[i_[l_]];return r_;}AI unsigned m6(VI x_){unsigned r_=0;for(int l_=0;l_<8;l_++)r_|=unsigned(x_[l_]<0)<<l_;return r_;}AI bool nf(VH x_){VL y_=(VL)x_;return!(y_[0]|y_[1]|y_[2]|y_[3]);}AI void ftz(){}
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
#define U return
#define H const
#define T static
#define Zg ;for(
#define O continue;
#define E float
#define Zj uint32_t
#define D unsigned
#define Zl vector
#define Zm size_t
#define Zn uint64_t
#define Zo false;
#define Zp i=0;i
#define X ;if(
#define Zr j=0;j<N;j++)
#define P [505]
#define Zt qg[j]
#define M auto
#define Zv begin()
#define Zw memcpy(
#define F s.p
#define Zy struct
#define Zz void
#define Z0 u=0;u<N;u++)
#define Z1 j=0;j<N;
#define Z2 inline
#define Z3 push_back(
#define Z4 elapsed()
#define Z5 k=0;k<N;k++)
#define Z6 H qc&s
#define Z7 qc&s,H qw&m
#define Z8 Z Zp
#define W U Zo
#define J ){S
#define Yb S a=m.a,b=m.b,c
#define I ;Z
#define Yd U true;
#define Ye qc&s
#define Yf __builtin_shuffle
#define Yg Zl<S
#define Yh bool
#define Yi s.PO
#define Yj (S a,S b)
#define Yk -numeric_limits<Y>::infinity()
#define Yl (VF*)
#define Ym s.PP
#define Yn Z k
#define Yo H qw&m
#define Yp H S
#define Yq [&](S
#define Yr __builtin_convertvector
#define Ys alignas(32
#define Q ){if(
#define Yu s.q8
#define Yv =0;Z
#define Yw else
#define Yx 524287)
#define Yy while(IN[IP]>='0'&&IN[IP]<=
#define Yz a=m.a,b=m.b,c
#define Y0 break;
#define Y1 sizeof
#define Y2 Z8<N;i++
#define Y3 ;fill_n
#define Y4 T Z2
#define V min(
#define R ;S
#define Y7 .size()
#define B ;}if(
#define L max(
#define Xa resize
#define Xb T Zz
#define Xc T Y
#define Xd empty()
#define Xe T S
#define Xf H E
#define Xg constexpr
#define Xh w=0;w<WN;w++
#define Xi ;}T
#define Xj [512]
#define Xk F[k]
#define Xl Z8<n;i++
#define Xm 131071)
#define Xn .001*s.qm
#define Xo assign(
#define Xp int16_t
#define Xq second
#define Xr s,m)
#define Xs >>19)*.000002
#define Xt clamp(
#define Xu Yw if(
#define Xv i++)
#define Xw Z v=0;v<N;v++
#define Xx >>17)
#define Xy copy_n
#define Xz s.at
#define C ;Y
#define X1 nth_element
#define X2 short
#define X3 H Y
#define X4 Yu[v]
#define X5 m.c
#define X6 &65535
#define X7 qh.qn
#define X8 k+1]
#define X9 x=F[a],y=F
#define Va m.a
#define Vb Y1(S)
#define Vc Y zx,Y qf,Y
#define Vd *s.qm-0.002*rv
#define Ve data()
#define Vf (IN[IP++]-'0')
#define Vg while(
#define Vh s.zp
#define Vi F[i]
#define Vj Y qf,Y qa
#define Vk k+1
#define Vl u][v]
#define Vm (S)
#define Vn template
#define Vo Z6,Yo
#define Vp zb.ql
#define Vq r.ql
#define Vr IN[IP]==
#define Vs i][j]
#define Vt Yq i,S j
#define Vu qh.qs[u]
#define Vv r=0;r<K;r
#define Vw )I a=0;a<N;
#define Vx p4.end(),greater<E>())
#define Vy zb.qs()
#define Vz m.z8
#define V0 ;k++)
#define V1 Z j:kn[k]
#define V2 __builtin_ctzll
#define V3 Y4 Yh
#define V4 Zg Zm
#define V5 end()
#define V6 *Yl(m
#define V7 .clear()
#define V8 m.b
#define V9 >>32)
#define Ua N-1
#define Ub m.dC
#define Uc qb::qt
#define Ud Z8<N;++i
#define Ue I k=0;k
#define Uf v=0;v<N;++v
#define Ug {0,1,2,3,4,5,6
#define Uh Zt]
#define Ui swap
#define Uj Z j
#define Uk X5+1
#define Ul p[k]
#define Um j:in[k]
#define Un Gi+=m.v7;s.Ei+=m.v8
#define Uo 1.0
#define Up __builtin_ctz
#define Uq s.q5+=Ub;s.Un;s.k2(
#define Ur )O Y
#define Us memset
#define Ut H Yg>
#define Uu RNG&zb
#define Uv s.q5
#define Uw H VF*
#define Ux Zl<E>
#define Uy Yn=a;k
#define Uz k*KS),
#define U0 qf,qa,q6-1)){kk.wa
#define U1 qp(s);
#define U2 ;U
#define U3 I Zr
#define U4 S((
#define U5 hi[v]
#define U6 v:z7[u]
#define U7 lo[v]
#define U8 zf(0,Ua)
#define U9 J u
#define Wa ){Y
#define Wb >>19)
#define Wc )O S
#define Wd hi[u]
#define We s,zb,m
#define Wf s.qm*.001
#define Wg v=0;Yy'9')v=v*10
#define Wh x=F[p1],y=F[p2
#define Wi W S
#define Wj H VI
#define Wk KS)
#define Wl qf,qa
#define Wm x7.q3
#define Wn r.qs()
#define Wo Yi[b]-Yi[a]
#define Wp Ym[b]-Ym[a]
#define Wq H Zj qP=0x1FFFFu;m.v7=U4 n1&qP
#define Wr char
#define Ws 0;Y
#define Wt =Vm ze()
#define Wu v9[x]+vn[y]
#define Wv Yj{U(a<0||b<0)
#define Ww (Zm
#define Wx -Yi
#define Wy ;}Zz
#define Wz ;}Yw
#define W0 (VI)
#define W1 Ye,qb&w
#define W2 xp.p.Xd
#define W3 first
#define W4 Z Z0
#define W5 -Ym
#define W6 ;memmove
#define W7 >>16
#define W8 (Zj)
#define W9 qz&&qe
#define Qa Ys)E
#define Qb St<WN
#define Qc lo[u]
#define Qd Yu[u]
#define Qe [i])
#define Qf lo[j]
#define Qg Yn=0;k
#define Qh S v){U
#define Qi x5(s,m
#define Qj F[i-1]
#define Qk Z t=0;t
#define Ql Z a=0;a
#define Qm V4 q=0;q
#define Qn J p1=Va,p2=X5
#define Qo X1(p4.Zv,p4.Zv
#define Qp J Yz=m.j,d=Uk
#define Qq Y)Gi*0.001;qH=(Y)Ei*0.001
#define Qr Xx)-U4 o1 Xx+(o2 Xx+(o3 Xx
#define Qs v8+=U4 t Xx+(z Xx)-U4 l Xx
#define Qt S(xs Qe,Xp(lo Qe,Xp(hi Qe
#define Qu ;}S
#define Qw (Vk)*G.KS]
#define Qx L 0.,ps.xe-tl)-tk-1.e-12
#define Qy m.v8
#define Qz .001+38*V.01
#define Q0 ]X v<0)W
#define Q1 Z6,RNG&r,qw&m
#define Q2 Vt Q i<0||j==N)U 0.;S
#define Q3 1e-12
#define Q4 Y4 Y
#define Q5 (Y
#define Q6 P P
#define Q7 Xg S
#define Q8 H{U
#define Q9 }}if(
#define Ja u,v)
#define Jb xs[j]
#define Jc 2*i+1],VI
#define Jd X t>q2)Y0 Y q0=(t-qx)
#define Je zn>=0?zn:vw[Vy&4095]/zx
#define Jf );Qy=U4 n1 Xx+(n2 Xx+(n3
#define Jg )X
#define Jh 1ULL<<
#define Ji S k
#define Jj if(k
#define Jk ){M
#define Jl 0;S
#define Jm V 1.,
#define Jn w.q1
#define Jo hi[j]
#define Jp Uj=0;j
#define Jq Va=a;V8
#define Jr Z8<8;Xv
#define Js Wk*p;v
#define Jt y==x||y==x+1
#define Ju Z8<K/8;Xv{VF
#define Jv w]&~s.b[w]X
#define Jw sort(kh.Zv,kh.V5,[&]Yj
#define Jx 0xD6E8FEB86659FD93ull
#define Jy ==0
#define Jz ++J
#define J0 ;}Y
#define J1 ;H Yh
#define J2 +=8){VF
#define J3 s.zf(Va,X5);
#define J4 SR[Ww)a*N+b]
#define J5 qw m X!pe(We)Ur d=Qi
#define J6 O if(!xo(Xr)O zu(Xr
#define J7 Vo J Yz=X5,d5=b-a,d6
#define J8 v7+=U4 t&Xm+(z&Xm)-U4
#define J9 nc>2*Zm(zt)+256)yr(zt
#define Ka V4 Zp<Ww)N*N;Xv SR[i]
#define Kb top
#define Kc I Z0
#define Kd ;M
#define Ke T Yh
#define Kf Y4 Zz
#define Kg Vn<class
#define Kh F[c
#define Ki qf*qv
#define Kj 32);
#define Kk ra[Uh
#define Kl ca[Uh
#define Km xu::qH
#define Kn 1]:N
#define Ko zt[j]
#define Kp Vn<S WN
#define Kq )v->reserve
#define Kr Xa(N)
#define Ks ui+(b-a)
#define Kt H Qb>&s=z5
#define Ku w=0;w<qS;w++
#define Kv a=0,b=0,c=0
#define Kw 56&15)<pd&&na)u=x4[(
#define Kx &](VI q)AL{VI x=qu(qK
#define Ky Q2 x=Vi,y=F[j];D q
#define Kz U2(Wu-(q&Yx*Xn+(q Xs
#define K0 Xf cc=G.xy*qv/G.ke*G
#define K1 ly=&ez[Qw,*ln=&rj[Qw
#define K2 520]
#define K3 a,b)
#define K4 &&X7>=4
#define K5 i,j)
#define K6 (q7&8191)Jy
#define K7 Kj a=sb(a)*E(occ);Zw
#define K8 E(sv(K5)+d*E(rv(K5
#define K9 ++z4){Ud Wa qj=-1e6
#define Ha if(Kl==j)Kl=qH,rh(Zt
#define Hb 0;e<WN;e++)for(Zn b
#define Hc U4 o1&qP)+(o2&qP)+(o3
#define Hd W Vz=2;Jq=b;X5=d-1
#define He J8 l&Xm+(h&Xm);m.Qs
#define Hf v;Zw&v,p,Y1 v)U2 v;
#define Hg Uw l=(Uw)(LS+c*LK),
#define Hh 0.0
#define Hi true
#define Hj .002
#define Hk copy
#define Hl S u
#define Hm 506]
#define Hn };Zy
#define Ho F[a
#define Hp for(M
#define Hq A[i]
#define Hr pair<S,S
#define Hs w.jf(s
#define Ht Z z4=0;z4
#define Hu Z6,Uu,qw&m
#define Hv A=Yl(al+Uz
#define Hw *qv,-0.5*zi,2.0*zi
#define Hx i=Ua;i>=0;i--U9=p5
#define Hy if(Kk==j)Kk=qH,Us(qP
#define Hz Uh=Km;Uj:G.in[k]J
#define H0 Z8<n8;Xv{VF y=l[i]
#define H1 [i]-v9[j]:qo[Vs-vn
#define H2 ;Zj l=sr(x,v),h=sr
#define H3 sr(y,v);m.He+(h Xx
#define H4 s);zw();mj(qe);zq(
Zy RNG{Zn s;explicit RNG(Zn x):s(x?x:88172645463325252ULL){}Zn qs(){s^=s<<13;s^=s>>7;s^=s<<17;U s J0 sn(){U(qs()>>11)*(Uo/9007199254740992.0)Qu ql(S n){U Vm(((qs()V9*(Zn)W8 n)V9;}};T H Wr*envs(H Wr*k,H Wr*d){H Wr*v=getenv(k)U2 v?v:d Xi Zl<Wr>IN;T Zm IP=0;Xb fl(){IN.Xa(1<<22);Zm j5=0 Zg;;Q j5==IN Y7)IN.Xa(IN Y7*2);Zm r=fread(IN.Ve+j5,1,IN Y7-j5,stdin)X r==0)Y0 j5+=r;}IN.Xa(j5);IN.Z3 0);}Xb uz(){Vg IN[IP]&&(Vr' '||Vr'\n'||Vr'\r'||Vr'\t'||Vr'\v'||Vr'\f'))IP++Xi ll ze(){uz();ll Wg+Vf;U v Xi Zj vr(){uz();Zj Wg+W8 Vf;v*=1000;if(Vr'.'){IP++;Zj zi=100;Yy'9'){v+=zi*W8 Vf;zi/=10;}}U v;}Xc w1(){uz()C Wg+Vf X Vr'.'){IP++C f=0.1;Yy'9'){v+=Vf*f;f*=0.1;}}U v;}Xe N;T ll L0,qQ;T Zl<Y>Qv;T Zl<ll>qR,xs,dx;T Zl<Zj>SR;T Zl<Yg>>z7,ji;T Yg>lo,hi;Xc j6,qA;Y4 Zj sr Wv?0u:J4;}Q4 sv Wv?Hh:Q5)(J4&0x1FFFFu)*0.001;}Q4 rv Wv?Hh:Q5)(J4 Xx*0.001;}Q4 wp(Y G){U qA==0?Hh:log(L j6+G,Q3));}Xc qv=Uo;Q4 wq(Y G,Y qm,Y dG Q qA==0)U Hh;if(qm>Uo||j6+G+dG<Uo)U wp(G+dG)-wp(G)C x=dG*qm;if(x>=0.05||x<=-0.05)U wp(G+dG)-wp(G)U2 x*(Uo-x*(0.5-x*(Uo/3.0-x*0.25)));}Q4 u0(Y z Wa zc=z>-20.0?z:-20.0;zc=zc<Hh?zc:Hh;int32_t w2=(int32_t)(12102203.0f*(E)zc+1064986823.0f);E r;Zw&r,&w2,Y1 r)C v=z>-20.0?Q5)r:Hh;U z>=Hh?Uo:v Xi Yh xd;T ll jj;T ll xz(Ut&p){ll so=0,c=jj;Z a:p){c+=xs[a]*so;so+=qR[a];}U c;}Xb yt(Ut&p,ll&Gi,ll&Ei){Gi=Ei=0;Yn=0;Vk<N V0{Zj v=SR[Ww)Ul*N+p[X8];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Xb dy(Ut&p,Y&G,Y&qH){ll Gi,Ei;yt(p,Gi,Ei);G=(Qq;}Xc dz(Ut&p Wa G,qH;dy(p,G,qH)U2 wp(G)-Q5)xz(p)/Q5)qQ-0.002*qH Xi Yh za(Ut&p Q(S)p Y7!=N)W Yg>q8(N,-1)I Z5{if(Ul<0||Ul>=N||q8[Ul]!=-1)W q8[Ul]=k;}W4{if(q8[u]<Qc||q8[u]>Wd)W Z U6)if(q8[u]>=q8[v])W}Yd}Zy ro{S o,p;Xp e,l;};T ro yu P;T Yg>p5;Xe kt=0;T Zl<Zn>ku,km;V3 w3 Yj{U(ku[Ww)a*kt+(b>>6)]>>(b&63))&1ULL;}V3 w4 Yj{H Zn*da=&km[Ww)a*kt],*ab=&ku[Ww)b*kt]I w=0;w<kt;++w)if(da[w]&ab[w])Yd W}V3 p6 Yj{U a!=b&&!w3(K3&&L lo[a]+1,lo[b])<=V hi[a]+1,hi[b])&&!w4(K3;}CW Xb j7(){Yg>kv(N,0)Kc Z U6)kv[v]++;p5 V7;Yg>st;W4 if(!kv[u])st.Z3 u);Vg!st.Xd U9=st.back();st.pop_back();p5.Z3 u)I U6)if(--kv[v]Jy)st.Z3 v)Qu qS=(N+63)/64;kt=qS;Zl<Zn>w5(Ww)N*qS,0),c3(Ww)N*qS,0)I Hx[i]I U6){w5[Ww)u*qS+v/64]|=Jh(v%64)I Ku)w5[Ww)u*qS+w]|=w5[Ww)v*qS+w];}}Y2 J v=p5[i]I u:ji[v]){c3[Ww)v*qS+u/64]|=Jh(u%64)I Ku)c3[Ww)v*qS+w]|=c3[Ww)u*qS+w];}}ku=c3;km=w5;M yv=[&](H Zl<Zn>&bs,Hl){Yg>kn;Z Ku){Zn x=bs[Ww)u*qS+w];Vg x J b=V2(x);kn.Z3 w*64+b);x&=x-1;}}U kn;}I round=0;round<4;round++){Yh jr=Zo Z Hx[i];Yg>d=yv(w5,u)X d.Xd)O Yg>hs;Z v:d)hs.Z3 U5);sort(hs.Zv,hs.V5)R qj=Wd V4 k=0;k<hs Y7 V0 qj=V qj,hs[k]-Vm(Vk)Jg qj<Wd){Wd=qj;jr=Hi;}}Y2 J v=p5[i];Yg>a=yv(c3,v)X a.Xd)O Yg>ls;Z u:a)ls.Z3 Qc);sort(ls.rbegin(),ls.rend())R qj=U7 V4 k=0;k<ls Y7 V0 qj=L qj,ls[k]+Vm(Vk)Jg qj>U7){U7=qj;jr=Hi;Q9!jr)Y0}}Ke fm(H Zl<Wr>&kw,S qx,Yg>*kn=nullptr){Yg>kv(N,0)Kc if(!kw[u])Z U6)kv[v]++;Zl<Yg>>u1(N+1);priority_queue<Hr>,Zl<Hr>>,greater<Hr>>>p7;M yw=Yq v,Ji Q U7<=k)p7.push({U5,v});Yw u1[U7].Z3 v);}Kc if(!kw[u]&&kv[u]Jy)yw(u,qx)I k=qx;k<N V0{Z v:u1[k])p7.push({U5,v});u1[k]V7 X p7.Xd)W M[h,v]=p7.Kb();p7.pop(Jg h<k)W if(kn)kn->Z3 v)I w:z7[v])if(--kv[w]Jy)yw(w,Vk);}Yd}Kg w6,class d3>T Yg>js(w6 kx,d3 d4){Yg>ky(N),bj(N),vs;Zl<Wr>kw(N)I Uf){ky[v]=ji[v]Y7;++bj[U5];}Qg<N;++k J qn=0,w7=k Zg;w7<N;++w7){qn+=bj[w7]X qn>=w7-Vk)Y0}S qj=-1,zo=k?vs.back():-1;Y zm=Yk I Uf Q kw[v]||ky[v]||U7>k||U5>w7||U5<k Ur x=kx(zo,v)X x>zm){qj=v;zm=x;Q9 qj<0)U{};vs.Z3 qj);kw[qj]=1;
--bj[hi[qj]]I v:z7[qj])--ky[v];d4(qj);}U vs Xi Yg>kz(H function<Y(S,S)>&kx){U js(kx,[]Vm{})Xi Yg>v6(Ut&fn){Yg>p8(N)I Z5 p8[fn[k]]=k;U kz(Yq,Qh-Q5)p8[v];});}Xc j8=Uo;Q4 c4 Yj{U sv(K3-0.002*j8*rv(K3;}Xc jk(Qh qR[v]Jy?1e18:Q5)xs[v]/Q5)qR[v];}HX T Zj qd Q6;Zy rp{S v;rp(ll x=0):v(S(x)){}operator ll()Q8 v;}Hn qc{Yg>p,q8;rp PO[K2,PP[K2;Zj zp Xj={};ll q5=0,Gi=0,Ei=Ws G=0,qH=0,qm=Uo;Zz k2(){G=(Qq;qm=(j6+G>=Uo)?(Uo/(j6+G)):2.0 Wy xv(Ut&rq){p=rq;q8.Xo N,0);U8;q5=xz(p);yt(p,Gi,Ei);k2()Wy zf(S a,S c){Uy<=c V0{q8[Ul]=k;PO[X8=PO[k]+qR[Ul];PP[X8=PP[k]+xs[Ul];}Yn=L a-1,0);k<=c V0 u2(k)Wy u2(Ji U9=Ul;zp[u]=Vk<N?qd[u][p[X8]:0 J0 qD()Q8 wp(G)-Q5)q5*qv-0.002*qH Qu at(Ji)Q8(k<0||k>=N)?-1:Ul;}Hn qw{S z8=0,Kv,v7=0,v8=0,j=0;ll dC=0;};Kf xn(Z6,qw&m J Yz=X5;S pa=Xz(a-1),x1=Ho],xb=F[b-1],y1=F[b],yc=Kh],nc=Xz(c+1);Zj o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc);Wq)+(n2&qP)+(n3&qP))-Hc&qP)Jf Qr);ll OA=Wo,PA=Wp,OB=Yi[c+1]Wx[b],PB=Ym[c+1]W5[b];Ub=OB*PA-OA*PB;}V3 qk(J7=c-b+1;if(d5<=d6){Uy<b V0 Z y:z7[Xk]J q=Yu[y]X q>=b&&q<=c)W}}Yw{Yn=b;k<=c V0 Z x:ji[Xk]J q=Yu[x]X q>=a&&q<b)W}}Yd}V3 vo(J7=c-b+1;Uy<b V0 Jj+d6>hi[Xk])W Yn=b;k<=c V0 Jj-d5<lo[Xk])W U qk(Xr;}Kf u3(Z7 J*p=F.Ve+Va,x=V8-Va,y=Uk-V8,t P X x<y){Zw t,p,Vb*x)W6(p,p+x,Vb*y);Zw p+y,t,Vb*x)Wz{Zw t,p+x,Vb*y)W6(p+y,p,Vb*x);Zw p,t,Vb*y);}J3}Kf vt(Z6,qw&m Qn;S Wh],a=Xz(p1-1),b=F[p1+1],c=F[p2-1],d=Xz(p2+1);Zj o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d);Wq)+(n2&qP)+(n3&qP)+(n4&qP))-Hc&qP)+(o4&qP)Jf Xx+(n4 Qr+(o4 Xx);ll OM=Yi[p2]Wx[p1+1],PM=Ym[p2]W5[p1+1];Ub=(qR[y]-qR[x])*PM+qR[y]*xs[x]+OM*xs[x]-qR[x]*xs[y]-OM*xs[y];}V3 x0(Vo Qn,Wh]I z:z7[x]J q=Yu[z]X q>p1&&q<=p2)W}Z z:ji[y]J q=Yu[z]X q>=p1&&q<p2)W}Yd}V3 jt(Vo Qn,Wh]X hi[x]<p2||lo[y]>p1)W U x0(Xr;}Kf wr(Z7){Ui(F[Va],F[X5]);J3}Y4 S p9(Uu Q N<=1)U 1;Zn r=Vy;Zj rt=W8(r V9,ru=W8 r;S lim=(ru<3435973837u)?V Ua,12):(Ua)U2 1+Vm(((Zn)rt*W8 lim)V9 Xi Zl<Yg>>q9;T Yg>ua,ki;Xc v9 P,vn P,qo Q6,je,u4,k3;Xe q6;Xc bk Q6,c5;T ll d7 Q6;Xe d8 P,w8 P;Xb u5(){W4{S l=0,n=0;ll a P;Xw)if(u!=v Q w3(Ja||U5<=Qc)++l;Xu!w3(v,u)&&U7<Wd)a[n++]=qR[v]*xs[u]-qR[u]*xs[v];}sort(a,a+n);ll*p=d7[u];p[l]=0;Qg<n;++k)p[l+X8=p[l+k]+a[k]R x=d8[u]=L l,Qc),y=w8[u]=V l+n,Wd);ll z3=*min_element(p+x,p+y+1)I k=x;k<=y V0 Ul-=z3;}W4 Xw J l=L d8[u],d8[v]-1),r=V w8[u],w8[v]-1)X l>r){bk[Vl=1e5;O}M f=Yq k){U d7[u][k]+d7[v][X8;};Vg l<r J m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Yw r=m;}bk[Vl=qv*f(l);}}Xb jl(Y t){je=.72;u4=.55;k3=.48;q6=4;Z u=0;u<N;++u)Z Uf)qo[Vl=p6(Ja?sv(Ja*t-Hj*rv(Ja-c5*bk[Vl:-1e9;Ht<q6;K9,Xq=qj;Z Z1++j Wa q=z4%2?qo[j]H1[j]X q>qj)Xq=qj,qj=q;Xu q>Xq)Xq=q B qj<-10)qj=0;if(Xq<-10)Xq=qj;Y&x=z4%2?vn[i]:v9[i];x=.55*x+.45*(u4*Xq+(1-u4)*qj);}}}Xb ju(Z6){Ht<2;K9;Z Z1++j Q Yu[z4%2?i:j]==1+Yu[z4%2?j:i]Ur q=z4%2?qo[j]H1[j];qj=L q,qj)B qj<-10 Ur&x=z4%2?vn[i]:v9[i];x=(x+qj)*.5;}}}Xb zw(){q9.Xo N,{}Vw++a Jk&jd=q9[a]I b=0;b<N;++b)if(p6(K3)jd.Z3 b)R qn=V 24,S(jd Y7));partial_sort(jd.Zv,jd.Zv+qn,jd.V5,Yq x,S y){U qo[a][x]-je*vn[x]>qo[a][y]-je*vn[y];});jd.Xa(qn);}ua.Xo(Zm)N*24,0);ki.Xo N,0 Vw++a){ki[a]=Vm q9[a]Y7;Hk(q9[a].Zv,q9[a].V5,ua.Zv+Ww)a*24);}}Zy ub{S qs P[16];D Wr c6 P[16][16],ja P[16];Zz vu(){Y2)Jp<qn;j Jz n=0;Qg<qn V0 if(qs[i][k]>=0&&qs[i][k]!=qs[Vs)c6[Vs[n++]=k;ja[Vs=n;}}S uc(S i,S j,D ud J n=ja[Vs;U n?c6[Vs[(ud*n)>>8]:j Qu qn=0,qg=Ws ko[16]{};Zz d9(Z6,Y k4 Q qn==16 J bl=
0,nb=-1,w9=Jl rx[16]{}Ue<Ua;++k Jk jd=qs[Xk]I j=0;j<16;j++)rx[j]+=jd[j]==F[X8;}Z8<16;i++Q rx[i]>nb)nb=rx[i],bl=i;if(ko[i]<ko[w9])w9=i;}qg=nb*10>=N*9?bl:w9;if(k4<ko[qg])U;}ko[qg]=k4;Ud)qs[Vi][qg]=Xz(i+1);qg=(qg+1)&15;qn=V qn+1,16);vu();}};T ub qh;Xe zg P,zl P;Xe ue P,x4 P,na;Xe c7,pd;Xc c8,yx;Xb j9(Z6,Uu Q N<4)U;Xc ev P,mc P;Z8+1<N;++i J a=Vi,b=F[i+1];ev[i]=sv(K3 Vd(K3 R md Yv j=0;j<X7;j++)md+=qh.qs[a][j]==b;ue[a]=md;ev[i]+=c8*(.001+40*s.qm)*md/16.;mc[i]=ev[i];}na=0;ue[F.back()]Yv Zr if(ue[j]<c7)x4[na++]=j;S c9=((Ua)*58)/100;X1(mc,mc+c9,mc+(Ua))C thr=mc[c9]R qx=0;Ud Q i+1==N||ev[i]<thr||i-qx+1>=16||!Vp(16)){Yn=qx;k<=i;++k){zg[Xk]=i-Vk;zl[Xk]=k-qx+1;}qx=i+1;}}}Xe uf P,xw=0;Xc yy P;Xb k5(Z6){T pair<Y,S>xe P;S n=0;Yn=0;Vk<N;++k J a=Xk,b=F[X8 C v=sv(K3 Vd(K3;xe[n++]={v-L v,yy[a])-k3*vn[b],a};}xw=L 1,V n,N/10));X1(xe,xe+xw-1,xe+n);Z8<xw;++i)uf[i]=xe[i].Xq Xi Yh pe(Hu,D qe=0){Zn r0=Vy;Zj b0=W8(r0 V9,b1=W8 r0;if(N>=5&&b0<(qe?3650722201u:2018634629u)J x=Vm(((Zn)b1*W8 N)V9,y;{Yp xb=Yu[uf[((b1 W7)*W8 xw)W7]],sp=-Vm((xw!=0)&((b1&0xFFFFu)<16384u));x=(xb&sp)|(x&~sp);}Yp px=F[x];H Zj cs=V qe?qe:24u,W8 ki[px]);Zn r1=Vy R pg=0;if(qe K4&&(r1 V9<1073741824u J v=qh.qs[px][Vp(X7)Q0 y=X4;}Xu!cs||W8(r1 V9<687194767u)y=Vm(((Zn)W8 r1*W8 N)V9;Yw{Zj k1=1u+W8(((Zn)W8 r1*cs)V9 R yz=ua[Ww)px*24+Vp(Vm k1)];y=Yu[yz&0xFFFF];pg=yz W7 B Jt)W Zn r2=Vy R ry=(qe||W8(r2 V9<2576980378u)?V 6,N):N;S ka=1+Vm(((Zn)W8 r2*W8 ry)V9 J1 lt=x<y;Yh sd=(r2&1ULL)!=0;if(pg&&((r2>>40)&3ULL))sd=(pg==2)X qe&&((r2>>42)&7ULL)<3ULL J rz=sd?zg[F[y]]:zl[px];ka=rz Qu a1=sd?x+1:L 0,x-ka+1),b1p=sd?y:x+1,c1=sd?V Ua,y+ka-1):y-1;S b2=sd?V x,y+ka):L y+1,x-ka+1);Vz=0;Va=lt?a1:y;V8=lt?b1p:b2;X5=lt?c1:x;xn(Xr;Yd}if(N>=3&&b1<1073741824u J p1=Vp(N),d=1+p9(zb),p2=p1+d;if(p2>=N)W Vz=1;Va=p1;X5=p2;V8=-1;vt(Xr;Yd}Zj rl=W8(Vy V9 R j5=1+(rl>=2362232013u)+(rl>=3435973837u)X rl>=3951369912u)j5=4+Vp(5)R d=p9(zb),i=Vp(N)J1 fw=(Vy&1ULL)!=0;Vz=0;Va=fw?i:i-d;V8=fw?i+j5:i;X5=fw?i+j5+d-1:i+j5-1;if(Va<0||V8<=Va||X5<V8||X5>=N)W xn(Xr;Yd}V3 r3(Hu,S kj,S ug){Zn r=Vy R x=Vp(N),y X(r&7)<2&&xw)x=Yu[uf[Vp(xw)]]R u=F[x]X(r&24)&&ki[u])y=Yu[ua[24*u+Vp(1+Vp(V 12,ki[u])))]X6];Xu(r&32)K4 J v=Vu[Vp(X7)Q0 y=X4 Wz y=Vp(N)X Jt)Wi a=V x+1,y),c=L x+1,y)R p=1+Vp(kj),q=1+Vp(kj)X(r&192)Jy)p=zg[F[y]],q=zl[u]X((r>>12)&15)<(D)ug)q=p;S b,d;if(r&512){b=a;d=c;a-=p;c-=q Wz b=a+p,d=c+q;if(a<0||b>=c||d>N)Hd;m.j=c;M bn=Vt J x=Xz(i-1),y=Xz(j-1),v=Xz(i),w=Xz(j)H2(y,w),t=sr(x,w),z=H3);};bn(a,c);bn(b,d);Ub=(Yi[d]Wx[b])*(Ym[c]W5[a])-(Ym[d]W5[b])*(Yi[c]Wx[a]);Yd}V3 uh(Vo Qp;Uy<b V0 Z v:z7[Xk])if(X4>=b&&X4<d)W Yn=c;k<d V0 Z v:ji[Xk])if(X4>=b&&X4<c)W Yd}V3 me(Vo Qp;Uy<b V0 Jj+d-b>hi[Xk])W Yn=c;k<d V0 Jj+a-c<lo[Xk])Wi xx=d-c-(b-a)X xx)Yn=b;k<c V0 Jj+xx<lo[Xk]||k+xx>hi[Xk])W U uh(Xr;}Xb wt(Z7 Qp;S ui P;M p=F.Ve;Hk(p+a,p+b,ui);Hk(p+c,p+d,Ks)W6(p+a+(d-c),p+b,(c-b)*Vb);Hk(ui,Ks,p+d-(b-a));Hk(Ks,Ks+(d-c),p+a);s.zf(a,d-1);}V3 xo(Vo){U Vz==2?me(Xr:Vz==0?vo(Xr:jt(Xr;}Kf zu(Z7 Q Vz==2)wt(Xr;Xu Vz==0)u3(Xr;Yw wr(Xr;Uq);}Q4 x5(Vo,S mf,Y qf=Uo Q mf==0)U-Q5)Ub*qv;X3 v=wq(s.G,s.qm,Q5)m.v7*0.001)-qf*Q5)Ub*qv-Q5)Qy*2e-6;U(Uv+Ub>qQ&&Ub>0)?Yk:v;}Xc k6(Z6,Uu,S mf Wa vv=Jl nd Yv it=0;it<4000&&nd<600;it++){J5,mf)X d<0&&isfinite(d)){vv+=-d;nd++;}}U nd?(vv/nd)/0.9:1e-6 Xi qc xp;Xc k7=Yk;Xb qp(Z6 Q Uv>qQ)U;Y f=s.qD(Jg f>k7){k7=f;xp=s;}}Xb uj(Ye,Uu,Y q2){qc k8=s;Y T0=k6(s,zb,0),qN=T0,zx=Uo
/qN,qx=Z4 Zg long it=0;Uv>qQ;it++Q(it&255)Jy Wa t=Z4 Jd/L 1e-9,q2-qx);qN=T0*pow(1e-4,q0);zx=Uo/qN;}J5,0)X d<0&&zb.sn()>=u0(d*zx))J6 X Uv<k8.q5)k8=s;}s=std::move(k8);}Zy qb{T Q7 qy=1000000;Yh z6=Zo S q3=0,q1 P={},qO[K2,zj P;Ys)Xp fo[528]{},fp[528]{},qo[528]{};Zz ne(Z6){Qg<N;++k J&w=zj[Xk];w=Xt w+(qO[k]?2:-1),4,20);}xv(s)Ue<N;++k)q1[X8=q1[k]+qO[k];q3=q1[N];}Xe qt(S v,Ji){U L{0,U7-k,k-U5})Wy kq(Z6,Ji J v=Xk;fo[k]=U7-k;fp[k]=k-U5;qo[k]=zj[v];qO[k]=qo[k]*qt(v,k)Wy xv(Z6){Qg<N;++k)kq(s,k)Qu z9(Yo)Q8 q3?q1[Uk]-q1[Va]:0 Qu u6(S a,S b,S e)H{T H VH id=Ug,7,8,9,10,11,12,13,14,15};VH vv{},sq{}Kd u7=[](H Xp*p)AL{VH Hf}I r=0;r<2;r++){H X2 sh=r?a-b:e-b;Yp to=r?e:b;Z i=r?b:a;i<to;i+=16){VH x=u7(fo+i)-sh,y=u7(fp+i)+sh,d=x>y?x:y;d=d>0?d:(VH){}X i+16>to)d&=id<X2(to-i);sq|=d>8;vv+=d*u7(qo+i)B!nf(sq))U qy B nf(vv))U 0;VI t=(W0 vv<<16 W7)+(W0 vv W7)U2 t[0]+t[1]+t[2]+t[3]+t[4]+t[5]+t[6]+t[7];}using qF=X2 __attribute__((__vector_size__(16)));Kg u8>Yh ng(S xf,S to,S sh,S&q4,u8&x6)H{if(xf>to)Yd S i=xf;T H qF id=Ug,7};qF vv{},ni{}Kd u7=[](H Xp*p){qF Hf}Zg;i<=to;i+=8){qF x=u7(fo+i)-X2(sh),y=u7(fp+i)+X2(sh);qF d=x>y?x:y;d=d>ni?d:ni;if(i+7>to)d&=id<=X2(to-i);qF jm=d>X2(8)X __builtin_memcmp(&jm,&ni,Y1 jm))W vv+=d*u7(qo+i);}q4+=vv[0]+vv[1]+vv[2]+vv[3]+vv[4]+vv[5]+vv[6]+vv[7]U2!x6(q4);}Kg u8>S jf(Vo,S vp,u8 x6)H{if(z6)U 0;H Yb=X5;if(Vz==2 J j=m.j,d=c+1,z=-vp X!ng(a,b-1,d-b,z,x6)||!ng(j,c,a-j,z,x6)||!ng(b,j-1,d-j-b+a,z,x6))U qy;U z B Vz J X9[c],u=qt(x,c),v=qt(y,a)X L Ja>8)U qy;U qo[a]*u+qo[c]*v-qO[a]-qO[c]B fp[a]+c-b+1>8||fo[b]+b-a>8)U qy;Yp z=u6(a,b,c+1)U2 z==qy?z:z-vp Wy jo(Vo,S q4 Q z6)U;Yp bo=q3;q3+=q4;Yp a=Va,c=X5;if(Vz==1){kq(s,a);kq(s,c)Wz Uy<=c;++k)kq(s,k)X q3){Yn=bo?a:0;k<=(bo?c:Ua);++k)q1[X8=q1[k]+qO[k]X bo&&q4)Yn=c+2;k<=N V0 q1[k]+=q4;}}};Xc ga;T X3 uk=0.253,gb=1.29,u9=1.16;T X3 r4=2.4;Xb mg(Z6,Hl J i=Qd,qn=Ws r=1./(Qz,s.qm))C xe[24],zi=0.002+100.0*s.qm;S*jd=ua.Ve+24*u;Z v:q9[u]J j=X4,p=Xz(j-1)C u2=sv(Ja Vd(Ja,r5=sv(p,v)Vd(p,v)R dv=Uc(v,i+(i<j)),du=Uc(u,j-(i<j));ll e9,rb;if(i<j){ll om=Yi[j]Wx[i+1],pm=Ym[j]W5[i+1];e9=qR[v]*pm-xs[v]*om;rb=om*xs[u]-pm*qR[u]Wz{ll om1=Yi[i+1]Wx[j+1],pm1=Ym[i+1]W5[j+1],om2=Yi[i]Wx[j],pm2=Ym[i]W5[j];e9=om1*xs[v]-pm1*qR[v];rb=qR[u]*pm2-xs[u]*om2 J0 gc=zi*V 0.5,0.06*dv)+Xt 0.65*Y(e9)Hw)C gf=zi*V 0.5,0.06*du)+Xt 0.65*Y(rb)Hw)R yz=((gc<=gf?2:1)<<16)|v;Y y4=p<0?0:r5-v9[p]C zm=u2-ga*bk[Vl-k3*y4-(1-k3)*vn[v]*je-V gc,gf)-zi*(0.25*abs(i-j)/N)X p>=0)zm-=yx*zi*(ue[p]/16.0)X v==q9[u].front())zm+=.35*zi;Y z=u2*r,su=z-(vn[v]+v9[u])*r,di=abs(i+1-j),r6=r*bk[Vl C pu=rb*(r*qv),pv=e9*(r*qv)C k9=Xt V pu+.1*du,pv+.1*dv),-1.,3.)C x7=.29*V 8.,.2*V du,dv))-.74*Jm.2*du)-.54*Jm.2*dv)C x8=1.9*z+3.02*su-1.16*L 0.,su)-1.18*y4*r-1.37*Jm r6);x8+=x7-.4*V 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==q9[u].front());x8-=gb*(p>=0?ue[p]/16.:0.);x8-=u9*(.39*Xt pu,-1.,3.)+.25*Xt pv,-1.,3.)-.24*Xt V pu,pv),-1.,2.)+.71*k9+.51*Xt k9,0.,2.));zm=(1.-uk)*zm*(r*4.9)+uk*x8-r4*(i+1==j)R k=qn++;Vg k&&xe[k-1]<zm){xe[k]=xe[k-1];jd[k]=jd[k-1];--k;}xe[k]=zm;jd[k]=yz;}}Xc jv(Z6 Wa vv=Hh;Z Uf)vv+=abs(Y(qR[v])*Ym[N]-Y(xs[v])*Yi[N])*qv;U Xt 0.003*N/(vv+0.1),0.45,4.0);}Xe ph P[32],mh[25][32];Xb mi(Hl,D sh J cs=V sh,(D)ki[u]);Z8<32;++i J h=mh[cs][i];ph[u][i]=cs?ua[u*24+h]:u;}}Xb mj(D sh){Z8<=N;Xv qd[i][N]=qd[N][i]=0;Yn=1;k<=24;++k Wa gg=0,g=Jl j Yv i=1;i<=k;++i)g+=Uo/i;Z8<k;++i){gg+=g/k;g-=Uo/(i+1);Vg j<32&&(j+.5)<32*gg
)mh[k][j++]=i;}}Z u=0;u<N;++u){mi(u,sh)I Uf)qd[Vl=(sr(Ja&Xm+((sr(Ja Xx<<19);}}Xe ml=2,r7=6,mm=3;V3 gh(Hu){Zn r=Vy R u=U4 Zn(Zj(r))*N)V9 X S(r>>Kw(r W7 X6)*na)W7];Xu(r&3)Jy&&xw)u=uf[((r W7 X6)*xw)W7]R id=0,x=Qd,e=ph[u][(r>>35)&31]R v=e X6;if(U4 r>>47)&7)<ml K4){id=((r>>56)*X7)>>8;v=Vu[id]X v<0||Xz(x+1)==v){id=qh.uc(u,id,(r>>4)&255);v=Vu[id Q0}e=v Qu y=X4 X Jt)W Yh x9=x<y;Yh zk=((e W7)&&((r>>40)&3))?Yh(e Xx:Yh(r>>42&1)R ka=1+U4(r>>50 X6)*r7)>>14)X U4 r>>43)&7)<mm)ka=zk?zg[v]:zl[u];{if(zk?(x+S(x9)<U7-8||x+S(x9)>U5+8):(y-S(x9)<Qc-8||y-S(x9)>Wd+8))W}if(!(e W7)&&ml>S(r>>47&7)K4 J bp=id;ka=1;if(zk){Vg y+ka<N&&qh.qs[F[y+ka-1]][bp]==F[y+ka])++ka Wz{Vg x>=ka&&qh.qs[F[x-ka]][bp]==F[x+1-ka])++ka;}}S z=zk?y+ka:x+1-ka;S a=Va=x9?V x+1,L 0,z)):y;S b=V8=x9?(zk?y:x+1):V x,L y+1,z))R c=x9?L y,V N,z)):x+1;X5=c-1;S i=a?Ho-Kn,j=F[b-1],k=Kh-1],A=Ho],qO=F[b],qM=c==N?N:Kh];Zj g=qd[i][qO]+qd[j][qM]+qd[k][A],h=Vh[i]+Vh[j]+Vh[k];m.v7=S(g&Yx-S(h&Yx;Qy=S(g Wb-S(h Wb;Ub=(Yi[c]Wx[b])*(Wp)-(Ym[c]W5[b])*(Wo);Yd}Xe kr P[6],xc P,gi;Xc gj,jb;T Xp va Q6;Y4 S vb(Z6,S a,S c U9=Ho-1],v=Kh-1],X9[c]U2 va[u][y]+va[v][x]-va[u][x]-va[v][y];}Xb ul(Z6,Hl J a=Qd+1,n=0,k[6]X a<N)Z z=0;z<ki[u];z Jz b=Yu[ua[24*u+z]X6]R d=abs(b-a)X!b||d<2 Wc v=F[b-1],X9[b]R A=Uc(x,b)+Uc(y,a)R qQ=Uc(u,b-1)+Uc(v,a-1)R g=vb(s,K3-S(gj*28000*Q5(d)/N+.16*V 9,V A,qQ)))Jg n>=6&&g<=k[5]Wc t=V n,5);Vg t&&k[t-1]<g)k[t]=k[t-1],kr[u][t]=kr[u][t-1],--t;k[t]=g;kr[u][t]=y;n=V 6,n+1);}xc[u]=n;}V3 gk(Q1,S kj,S ug U9=Vq(N),x=Qd+1 X!xc[u]||x>=N)Wi y=Yu[kr[u][Vq(1+Vq(xc[u]))]]X x>y)Ui(x,y)X!x||x+1>=y)Wi Kv,d=Ws qj=-1e99;Jp<gi;j++){Zn w=Wn R i=1+U4(w V9*kj)V9 R k=(w&15)<(D)ug?i:1+U4(w>>8 X6)*kj)W7)R A=x-(w&16?i:0),qM=y-(w&16?k:0),qQ=A+i,qO=qM+k X!A||A<0||qQ>=qM||qO>=N Wc f=w&16?vb(s,A,qM):vb(s,qQ,qO);ll q5=(Yi[qO]Wx[qQ])*(Ym[qM]W5[A])-(Ym[qO]W5[qQ])*(Yi[qM]Wx[A])C q=f-q5*jb;if(q>qj)qj=q,a=A,b=qQ,c=qM,d=qO,Ub=q5 B!a)Hd;m.j=c;M jg=Vt J x=Qj,y=F[j-1],v=Vi,w=F[j]H2(y,w),t=sr(x,w),z=H3);};jg(a,c);jg(b,d);Yd}Xc vw[4096];Xe mo,mp;V3 fan(Q1,Vc gl,Y&zn){Zn a=Wn,b=Wn R u=U4 Zn(Zj(a))*N)V9 X S(a>>Kw(a W7 X6)*na)W7];Xu!(a&3)&&xw)u=uf[((a W7 X6)*xw)W7]R i=Qd+1,e=ph[u][a>>35&31],v=e X6;if(S(a>>46&7)<ml K4){v=Vu[(a>>56)*X7>>8 Q0 e=v Qu j=X4 X i==j||i-1==j)W Yh zk=e W7&&(a>>40&3)?Yh(e Xx:Yh(a>>42&1)X zk?Uc(v,i-(i>j))>8:Uc(u,j-(i<=j))>8)Wi x=i==N?N:Vi,y=!j?N:F[j-1];ll q=Yi[j]Wx[i],p=Ym[j]W5[i]C qK=qv*qf*p,qJ=qv*qf*q;S ka=S(a>>43&7)<mm?(zk?zg[v]:zl[u]):1+U4(a>>50)*mp)>>14)R mn=i<j?(zk?j+1:0):j+1,mx=i<j?(zk?N:i-1):i-1;if(mn>mx)Wi k=zk?V mx,j+ka):L mn,i-ka);Zj l=qd[Vl,h=Vh[u]+Vh[y];X3 zi=Wf;Y th=1/zx,qj=Jl mr=-1;Qk<mo;t Jz w=k+(zk?t:-t)X w>mx||w<mn)w=zk?mn+t-1:mx-t+1;if(w<mn||w>mx)Y0 S o=w?F[w-Kn,d=w<N?F[w]:N;Zj ge=l+qd[y][d]+qd[o][x],vp=h+Vh[o]R dg=S(ge&Yx-S(vp&Yx,dr=S(ge Wb-S(vp Wb C xa=vw[b&4095]*th;Y z=gl+dg*zi-dr*2e-6-(Yi[w]Wx Qe*qK+(Ym[w]W5 Qe*qJ+xa;if(z>qj){qj=z;zn=xa;mr=w;m.v7=dg;Qy=dr;Y0}b>>=12 B mr<0)W k=mr;Va=V{i,j,k});X5=L{i,j,k})-1;V8=i+j+k-Va-X5-1;Ub=(Yi[k]Wx Qe*p-(Ym[k]W5 Qe*q;Yd}Xe um,pk;Ke r8(Z7,qb&w,Y xa,Vj,RNG&r J Yz=Uk;Yh zs=b-a<c-b;if(V b-a,c-b)>4||c-a<3)W Zn gm[8]={}Kd&jd=zs?km:ku;M jg=Yq v Jk*p=&jd[kt*v]I z=0;z<kt;z++)gm[z]|=p[z];}R l=zs?b:a,h=zs?c:b;Yn=zs?a:b;k<(zs?b:c)V0 jg(Xk)R p P,t P,n=0,f=0;Yh ms=pk&&Vq(16)<pk;S kb=-1;Z d=0;d<h-l;d Jz k=zs?l+d:h-d-1,x=Xk;Yh mt=gm[x>>6]>>(x&63)&1 X!mt&&ms&&k==kb){mt=Hi;jg(x)B mt Q n>=um)W t[n++]
=x;if(ms&&((zs?zg[x]:zl[x])>1))kb=k+(zs?1:-1)Wz p[a+f++]=x B!n||!f)W if(zs){Hk(F.Zv+a,F.Zv+b,p+a+f);Hk(t,t+n,p+c-n)Wz{reverse(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Hk(F.Zv+b,F.Zv+c,p+a+n)Qu dg=0,de=0,jf=-w.z9(m),u=Xz(a-1),v=u;ll po=Yi[a],dc Yv i=a;i<=c;i Jz x=i==c?Xz(c):p[i],y=Xz(i);Zj j=sr(u,x),k=sr(v,y);dg+=S(j&Xm-S(k&Xm;de+=S(j Xx-S(k Xx;u=x;v=y;if(i==c)Y0 S d=Uc(x,i)X d>8)W jf+=d*w.zj[x];dc+=(po-Yi[Yu[x]])*xs[x];po+=qR[x]B Uv+dc>qQ||dg*Xn-de*2e-6-qf*dc*qv+xa<=qa*jf)W Hk(p+a,p+c,F.Zv+a);s.zf(a,c-1);Uv+=dc;s.Gi+=dg;s.Ei+=de;s.k2();w.jo(s,m,jf);Yd}Xc y5[65536],bq,vx;Xe gn,br;Ke mv(Q1,Vc qa,Y&zn J a=(xw&&Vq(4)Jy)?(Yu[uf[Vq(xw)]]+1)%N:Vq(N)R j5=V N-a,Vq(16)<br?zg[Ho]]:1+Vq(gn))R b=a+j5,X9[b-1],ff=0,fg=N-j5;Z i=a;i<b;i++U9=Vi;ff=L ff,Qc-i+a);fg=V fg,Wd-i+a)I v:ji[u])if(X4<a)ff=L ff,X4+1)I U6)if(X4>=b)fg=V fg,X4-j5)B ff>fg)Wi l=Xz(a-1),h=Xz(b)Kd zm=Vt){Zj z=sr(K5 U2 S(z&Xm*Wf-S(z Xx*2.e-6;}C je=Ki*(Wp),bt=Ki*(Wo)C c0=zm(l,x)+zm(y,h)-zm(l,h)-je*Yi[a]+bt*Ym[a];D r9=Wn X6;Y qN=bq/zx,ss=Jl q8=-1;Y qj=c0+qN*vx*y5[Wn X6]-V 2.e-3,qa*8)I k=ff;k<=fg+j5;k++Q(k>=a&&k<=b)||(k<a?k:k-j5)<ff||(k<a?k:k-j5)>fg Wc i=Xz(k-1),j=Xz(k)C z=zm(i,x)+zm(y,j)-zm(K5-je*Yi[k]+bt*Ym[k]C nx=y5[(r9+k)X6]*qN;if(z+nx>qj)qj=z+nx,q8=k,ss=nx B q8<0)W Va=V a,q8);X5=L b,q8)-1;V8=q8<a?a:b;xn(Xr;zn=L 0.,ss);Yd}Xe nj,mw P[12],nr P;Xb zq(){Xw J n=Ws p8[12]Kc{if(qo[Vl<-1e6 Ur x=qo[Vl-je*v9[u]R t=V 11,n)X n==12&&x<=p8[11])O Vg t&&x>p8[t-1])p8[t]=p8[t-1],mw[v][t]=mw[v][t-1],t--;p8[t]=x;mw[v][t]=u;n=V 12,n+1);}nr[v]=n;}}Xe pl;Xc jp,kc,un;Xc y6,my,mz,zy;T array<ll,3>m0[24];Xe zd;Xe nk,vc;Xc y7;Xe ft Q6;Xe bu,m1;Kg qN,class qF>AL Kf sw(qN*A,S x,S y,S W3,S Xq){qN t[528];Yp n=x+y,qS=32/Y1(qN)Kd zn=[](qN*to,H qN*xf,S n,qN jg)AL{S i=0;qF v Zg;i+qS<=n;i+=qS){Zw&v,xf+i,Kj v+=jg;Zw to+i,&v,32)B i<n Q n>=qS){Zw&v,xf+n-qS,Kj v+=jg;Zw to+n-qS,&v,32)Wz for(;i<n;Xv to[i]=xf[i]+jg;}};zn(t,A,n,0);zn(A,t+x,y,W3);zn(A+y,t,x,Xq);}Kf ya(W1,Yo,S q4 Q w.z6){zu(Xr;U;}Yp a=Va,x=V8-a,y=Uk-V8,n=x+y,e=a+n,q=V x,y)R*p=F.Ve X q<=4){T Wj id=Ug,7};T H VS is=Ug,7}J1 up=x<=y;Yp l=n-q,xf=up?q:-q,W3=up?0:q,cv=a+(up?l:0),hc=up?a:V8;Yp dO=up?S(Yi[a]Wx[V8]):S(Yi[e]Wx[V8]),dP=up?S(Ym[a]W5[V8]):S(Ym[e]W5[V8])R wu[4]Ue<q V0 wu[k]=p[hc+k]R*H TO=(S*)Yi+1,*H TP=(S*)Ym+1;M xx=Yq o)AL{Yp k=a+W3+o;Wj in=id<l-o;H VS is2=is<X2(l-o)Kd nl=Yq*A,S jg)AL{VI v,w;Zw&v,A+k+xf,Kj Zw&w,A+k,Kj v=in?v+jg:w;Zw A+k,&v,Kj}Kd nm=[&](Xp*A,S jg)AL{VS v,w;Zw&v,A+k+xf,16);Zw&w,A+k,16);v=is2?v+X2(jg):w;Zw A+k,&v,16)U2 v;};nl(p,0);nl(TO,dO);nl(TP,dP);nm(w.fo,xf);nm(w.fp,-xf);nm(w.qo,0);}X up)Z o=0;o<l;o+=8)xx(o);Yw Z o=(l-1)&~7;o>=0;o-=8)xx(o)R uo=TO[cv-1],up2=TP[cv-1]Ue<q V0{Yp v=wu[k],z=cv+k;H M&f=yu[v];p[z]=v;TO[z]=uo+=f.o;TP[z]=up2+=f.p;w.fo[z]=f.e-z;w.fp[z]=z-f.l;w.qo[z]=w.zj[v];}Uy<e V0 Yu[Ul]=k Wz{S*z=p+a,t P X x<y){Zw t,z,Vb*x)W6(z,z+x,Vb*y);Zw z+y,t,Vb*x)Wz{Zw t,z+x,Vb*y)W6(z+y,z,Vb*x);Zw z,t,Vb*y);}ll o=Yi[a],r=Ym[a]I k=a;k<e;k Jz v=Ul;M&z=yu[v];X4=k;Yi[X8=o+=z.o;Ym[X8=r+=z.p;w.fo[k]=z.e-k;w.fp[k]=k-z.l;w.qo[k]=w.zj[v];}}S bo=w.q3;w.q3+=q4;if(bo||w.q3 J qx=bo?Jn[a]:0;Uy<e;k+=8){VS u,v,c;Zw&u,w.fo+k,16);Zw&v,w.fp+k,16);Zw&c,w.qo+k,16);u=u>v?u:v;u=u>0?u:(VS){};u*=c;VI d=Yr(u,VI);Zw w.qO+k,&d,Kj}Uy<e V0 Jn[X8=qx+=w.qO[k]X w.q3 Q!bo)fill(Jn+1,Jn+a+1,0)X!bo)fill(Jn+e+1,Jn+N+1,qx);Xu q4)Yn=e+1;k<=N V0 Jn[k]+=q4;Q9 Va)s.u2(Va-1);s.u2(Va+y-1);s.u2(X5
);Uq);}Zy vy{S yb P[16],qg=0;Yh x4=Zo Zz xt(){W4 fill_n(yb[u],16,-1)Kc Qk<X7;t Jz v=Vu[t]X v>=0)yb[v][t]=u;}}Zy nn{S i,j,k;}R gp(Z6,S g,nn*hd,S cw Q!x4||X7<4)U 0;Yp u=F[g-1],v=F[g]R m=0,l=0,r=0,vp[4],kn[4],t=qg;M np=Vt,Ji Q i<j?(k<i||k>j):(k>j&&k<i))hd[m++]={i,j,k};}X++qg>=X7)qg=0;M jg=Vt,S t J a=Qj,b=F[j]R h=i-1,k=j+1;h=L 0,i-zl[a]),k=V N,j+zg[b]);np(i,j,k);np(i,j,h);};Q7 wv=2;Z z=0;z<X7;z++){t=(t+1==X7?0:t+1)R a=yb[v][t],b=Vu[t]X a==u||b==v Wc i=a==-1?-1:Yu[a]+1,j=b==-1?-1:Yu[b]X i==-1&&j==-1)O Yh p=l<wv&&a!=-1&&i!=g+1,q=r<wv&&b!=-1&&j+1!=g;Z x=0;x<l;x++)if(vp[x]==a)p=Zo Z x=0;x<r;x++)if(kn[x]==b)q=Zo if((p||q)&&a!=-1&&b!=-1&&i!=g+1&&j+1!=g)np(g,j,i)X p){vp[l++]=a;jg(i,g,t)B q){kn[r++]=b;jg(g,j,t)B l>=wv&&r>=wv)Y0}U m;}}zv;Zy Tide{S at=2048,gq[32768]R xt(ll c,ll g,ll e)H{Zn t=c*0x9e3779b97f4a7c15ULL+g*0x8790f6a1bc12b059ULL+e*0xd6e8feb86659fd93ULL;U t>>49;}Yh bv(Vo,Y jw)Q8 at-gq[xt(Uv+Ub,s.Gi+m.v7,s.Ei+Qy)]<=32 Wy kd(Z6){gq[xt(Uv,s.Gi,s.Ei)]=++at;}}yd;Xe bw[24][3],bx[24][3];Zy he{Y zh=0,ye=0,jx,ke,jy,z3=0,rr[Hm,bb[Hm;E rf[Hm,bf[Hm;Zz xv(){zh=0 Wy jo(Z6,Y q0){jx=Xn;ke=Qz,s.qm)C xg P;Xy(v9,N,rr);Xy(vn,N,bb);rr[N]=bb[N]=-1e9;Qg<Ua;k++U9=Xk,v=F[X8;D e=Vh[u];xg[k]=v9[u]+vn[v]-(e&Yx*jx+(e Xs Qu x=Ua-L 1,N/Kj X1(xg,xg+x,xg+Ua)C h=xg[x]+.035*ke X!z3)z3=h;Yw z3+=.22*(h-z3);ye=L.03*ke,z3);zh=.855;zh*=Xt.958-q0,0.,.16)*6.25;jy=.70*ke;Z u=0;u<=N;u++)rf[u]=E(rr[u]-ye),bf[u]=E(bb[u]);}Z2 E cx(Hl,S v,Zj e)H{Y z=rr[u]+bb[v]-(e&Yx*jx+(e Xs;U E(zh*Xt z-ye,0.,jy));}Z2 Y y8(S x,S y,S z,S A,S qQ,S qM,Zj e,Zj f,Zj g,Zj h,Zj i,Zj j)Q8 cx(x,qQ,e)+cx(y,qM,f)+cx(z,A,g)-cx(x,A,h)-cx(y,qQ,i)-cx(z,qM,j);}Z2 Y jg(Vo)H{if(!zh||Vz)U 0.;Yb=X5;S x=a?Ho-Kn,y=F[b-1],z=Kh],A=Ho],qQ=F[b],qM=c+1<N?Kh+Kn;U y8(x,y,z,A,qQ,qM,qd[x][qQ],qd[y][qM],qd[z][A],Vh[x],Vh[y],Vh[z]);}}zz;Zy bz{Zy Way{X2 a,b;S fu;Hn hf{Way fh[2];};hf hg Q6;Zy y9{X2 i,j,x,y;};y9 kd(Vo,S g J l=Va,c=V8,h=Uk;S z9=g==l?h:g==c?l:c,gs=g==l?c:g==c?h:l;S a=F[g-1],b=F[g],x=Xz(z9-1),y=Xz(gs)U2{(X2)a,(X2)b,(X2)x,(X2)y}Wy wa(y9 u Q xd)Ui(u.i,u.j),Ui(u.x,u.y)Kd&h=hg[u.i][u.j]R n=2;Ji=0;Vg k<n-1&&(h.fh[k].a!=u.x||h.fh[k].b!=u.y))k++Zg;k;k--)h.fh[k]=h.fh[k-1];h.fh[0]={u.x,u.y,yd.at}Qu fv(Z6,S g,vy::nn*cw,S tc J a=F[g-1],b=F[g]Kd&h=xd?hg[b][a]:hg[a][b]R n=2;Z v=0;v<n;v++Jk q=h.fh[v]X!q.fu)Y0 S x=q.a,y=q.b;if(xd)Ui(x,y)R i=x<0?0:Yu[x]+1,j=y<0?N:Yu[y]X i==g||j==g)O M jg=Yq p,S q,Ji Q p==q||p==q+1||p<1||q>=N||k<0||k>N||tc>=60)U;if(p<q?(p<k&&k<q):(k<=q||k>=p))U;Jj==q||k==p)U;cw[tc++]={p,q,k};}X j<N)jg(g,j,i);Xu i>0)jg(i,g,j);}U tc;}}kk;Zy Memo{Zy Cell{D xe;S fu;E uq;}gt[65536];D hh(Vo){D x=F[Va]*509+F[V8],y=F[X5]*509+F[V8-1];D z=(Xz(Va-1)+1)*509+Xz(Uk)+1;U x*0x9137bc35u+y*0x9e3779b9u+z*0xa92d143du;}}gu;Xe jq;Ke ks;T Q7 gv=5;Ke xh(W1,Yo,Y uq,Vj,S q6 Q q6==zd)ks=false,jq=8;D xt=gu.hh(Xr;M&m2=gu.gt[xt W7];E nq=uq;if(m2.fu&&m2.xe==xt&&yd.at-m2.fu<1024&&uq<=m2.uq+.024*zy)Wi vp=w.z9(m);m0[q6]={Uv,s.Gi,s.Ei}Kd no=[]Vm{W}R v=Hs,m,vp,no)X v==w.qy)W ya(s,w,m,v);uq-=v*qa;S nu[3]={Va,Va+Uk-V8,Uk}R g=-1;Y gw=1e5;M wb=Yq k Q k<=0||k>=N)U;S x=F[k-1],y=Xk;Zj e=Vh[x]C z=(e&Yx*Xn-Hj*((e Wb*.001)-v9[x]-vn[y]X z<gw)g=k,gw=z;}I t=0;t<3;t Jz k=nu[t];wb(k);bw[q6][t]=Xz(k-1);bx[q6][t]=Xz(k);}Yn=q6+1;k<=zd V0 Jp<3;j Jz x=bw[k][j]X x>=0&&Xz(Yu[x]+1)==bx[k][j])wb(Yu[x]+1)B g>0 U9=F[g-1],v=F[g]R jy=V ki[u],m1)R n=V nj,nr[v])C qj
=q6?-kc:0.,yf=Ws jz=q6?-kc-my*zy:0.;Y wc=q6?mz*zy:0.;qw ur,vd;S gx=N,gy=N J1 pn=q6&&!ks;Y Xq=qj,kf=0.;S nv=jy+n;S m3=nv?bu:0;vy::nn ja[64]R tc=zv.gp(s,g,ja,gv);tc=kk.fv(s,g,ja,tc);Ys)Xe ci[136],cj[136],ck[136]R ns=0;Yp*qK=F.Ve,*qJ=Yu.Ve;H rp*TO=Yi,*TP=Ym;Z t=tc;t--;Jk&o=ja[t]X o.i==o.j||o.i==o.j+1)O ci[ns]=o.i;cj[ns]=o.j;ck[ns++]=o.k B m3 J pi[12],pj[12],k0[12],k1[12],l0[12],h1[12],sx[12]I z0=0;z0<nv;z0 Jz z=jy==n?(z0>>1)+((z0&1)?jy:0):z0,i=g,j=g;if(z<jy)j=qJ[ua[u*24+z]X6];Yw i=qJ[mw[v][z-jy]]+1 J1 in=i>j;Yp a=in?j:i,b=in?i:j;pi[z0]=i;pj[z0]=j;sx[z0]=2*U4 i!=j)&(i!=j+1));k0[z0]=in?b:a;l0[z0]=in?a+1:0;k1[z0]=in?a:b;h1[z0]=in?b-1:N;}Z t=0,z=0,ka=1;t<m3;t+=2){ci[ns]=ci[ns+1]=pi[z];cj[ns]=cj[ns+1]=pj[z];ck[ns]=L l0[z],k0[z]-ka);ck[ns+1]=V h1[z],k1[z]+ka);ns+=sx[z]X++z==nv)z=0,++ka;}}Z t=ns;t&7;t++)ci[t]=ck[t]=1,cj[t]=2;Wj qP=W0{}+524287;Xf sf=Xn,cf=Ki,pf=qa,sc=.72*zy,sl=zz.jx,li=zz.jy,st=zz.zh,rm=uq;Yp*lk=(Yp*)Vh,*jn=(Yp*)qd;M fx=[](VI x)AL{U Yr(x,VF);}Kd m4=[Kx,q-(q>0?W0{}+1:W0{}))U2 q==0?W0{}+N:x;}Kd yg=[Kx,q+(q==N))U2 q==N?W0{}+N:x;}Kd ww=[&](VI x,VI y,VI e)AL{VF z=(VF)qu(zz.rf,x)+(VF)qu(zz.bf,y)-fx(e&qP)*sl+fx(W0((VU)e Wb)*2e-6f;z=z>0?z:(VF){}U2 z<li?z:(VF){}+li;};Ys)T E we[136];T D Wr z4[17];{Xf gw=E(jz)-1e-6f;Qk<ns;t+=8){Wj qE=*(VI*)(ci+t),qI=*(VI*)(cj+t),K=*(VI*)(ck+t),rc=qE<qI?qE:qI,hj=qE+qI-rc,qG=rc<K?rc:K,qO=hj>K?hj:K,qM=qE+qI+K-qG-qO;VI ok=(K!=rc)&(K!=hj)&~((qG==Va)&(qO==Uk)&(qM==nu[1])Jg!w.z6)ok&=(fy(w.fp,qG)+qO-qM<=8)&(fy(w.fo,qM)+qM-qG<=8);Wj x1=m4(qE),y1=yg(qE),x2=m4(qI),y2=yg(qI),x3=m4(K),y3=yg(K);Wj f1=qu(jn,x1*505+y2),f2=qu(jn,x2*505+y3),f3=qu(jn,x3*505+y1);Wj l1=qu(lk,x1),l2=qu(lk,x2),l3=qu(lk,x3);H VU A=(VU)(f1+f2+f3),qC=(VU)(l1+l2+l3);Wj po=qu(TO,qE),pp=qu(TP,qE);VF m5=rm+fx(W0(A&(VU)qP)-W0(qC&(VU)qP))*sf-fx(W0(A Wb-W0(qC Wb)*2e-6f-(fx(qu(TO,K)-po)*fx(qu(TP,qI)-pp)-fx(qu(TP,K)-pp)*fx(qu(TO,qI)-po))*cf;if(w.q3)m5+=pf*fx(qu(Jn,qO)-qu(Jn,qG)Jg st){ok&=m5+sc>gw;m5+=st*(ww(x1,y2,f1)+ww(x2,y3,f2)+ww(x3,y1,f3)-ww(x1,y1,l1)-ww(x2,y2,l2)-ww(x3,y3,l3));}*Yl(we+t)=m5;z4[t>>3]=m6(ok&(m5>gw));}}Qk<ns;t+=8){for(D f=z4[t>>3];f;f&=f-1 Q we[t+Up(f)]<=E(jz)-1e-6f)O Yp q=t+Up(f),i=ci[q],j=cj[q],k=ck[q],a=V K5,b=L K5,qG=V a,k),qO=L b,k),qM=a+b+k-qG-qO;Yp xi=i?qK[i-Kn,yi=i<N?qK[i]:N,xj=j?qK[j-Kn,yj=qK[j],xk=k?qK[k-Kn,yk=k<N?qK[k]:N;H ll po=TO[i],pp=TP[i];qw h;h.a=qG;h.b=qM;h.c=qO-1;h.dC=(TO[k]-po)*(TP[j]-pp)-(TP[k]-pp)*(TO[j]-po);Zj e1=qd[xi][yj],e2=qd[xj][yk],e3=qd[xk][yi],A=e1+e2+e3,qC=Vh[xi]+Vh[xj]+Vh[xk];h.v7=S(A&Yx-S(qC&Yx;h.v8=S(A Wb-S(qC Wb C m5=uq+h.v7*Xn-.000002*h.v8-h.dC*Ki;S d=w.z9(h)C b3=0;if(zz.zh Q m5+qa*d+.72*zy<=jz)O m5+=b3=zz.y8(xi,xj,xk,yi,yj,yk,e1,e2,e3,Vh[xi],Vh[xj],Vh[xk])B m5+qa*d<=jz Wc p=Hs,h,d,Yq z){U m5<=qa*z+jz;}Jg p==w.qy||m5<=qa*p+jz Ur fz=uq+x5(s,h,1,qf)+b3;Y jw=fz-qa*p;if(jw<=jz)O array<ll,3>xe{Uv+h.dC,s.Gi+h.v7,s.Ei+h.v8}R ix=q6;Vg ix<=zd&&m0[ix]!=xe)ix++X ix<=zd)O if(jw>0 Q yd.bv(s,h,jw)||!qk(s,h))O M b4=kk.kd(s,h,g)X q6&&jq){--jq;if(xh(s,w,h,p*qa,U0(b4);Yd}}kk.wa(b4);ya(s,w,h,p);Yd}{M nw=Yq x,S y,Zj e Q x==N||y==N)U 0.;Y q=Wu U2 q-(e&Yx*Xn+Hj*((e Wb*.001);}C cw=L{nw(xi,yj,e1),nw(xj,yk,e2),nw(xk,yi,e3)});jw+=V wc,y6*cw)X jw<=(pn?Xq:qj)Wc x=qK[qG],y=qK[qO-1]X nk-ft[x][y]<vc)jw-=y7*zy;if(jw<=(pn?Xq:qj)||!qk(s,h))O if(jw>qj Q pn)vd=ur,Xq=qj,kf=yf;qj=jw;ur=h;yf=fz;gx=x;gy=y;}Xu h.a!=ur.a||h.b!=ur.b||h.c!=ur.c){vd=h;Xq=jw;kf=fz;}jz=L jz,(pn?Xq:qj)-wc);}Q9 ur.b){bz::y9 fh=kk.kd(s,ur,g)X xh(s,w,ur,yf,U0(fh);Yd}ft
[gx][gy]=nk;if(vd.b&&!ks){ks=Hi;bz::y9 fh=kk.kd(s,vd,g)X xh(s,w,vd,kf,U0(fh);Yd}}}}qw m7;m7.a=Va;m7.c=X5;m7.b=nu[1];m7.dC=-Ub;m7.v7=-m.v7;m7.v8=-Qy;ya(s,w,m7,-v);m2={xt,yd.at,nq};W}Zy m8{S wx=0,n P,zo P;Zz jo(Z6){++wx;Z Z5{Hl=Xk,v=Xz(Vk)X n[u]&&zo[u]==v)n[u]++;Yw n[u]=1,zo[u]=v;}}Y zh Yj Q8 n[a]&&zo[a]==b?Jm Y(n[a])/L wx,1)):0.;}}xq;Zy wf{using b5=Zn;T Q7 qP=3841,qL=8192,K=12288,qI=4096;Zy Arc{X2 v,kb;Hn b6{S hl,qs;Y we;Hn hn{b5 xe;S m9;ll yh;b5 rd;Hn Map{hn vz[qP+1]R qn=Jl jd[qL]={};Xp W3[4][qI],qs[4][qP+1];Zz xv(){qn=0;Us(jd,0,Y1(jd));Us(W3,0,Y1 W3)Qu qg(b5 x){D g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Vg jd[g]&&vz[jd[g]].xe!=x)g=(g+1)&(qL-1)U2 g Qu jg(b5 x,b5 rd=0 J&i=jd[qg(x)]X!i){i=++qn;vz[i]={x,-1,0,rd}I b=0;b<4;b++Jk&w=W3[b][(rd>>(b*12))&(qI-1)];qs[b][i]=w;w=i;}}U i;}}ta[2];b6 gz[2][K];Arc tb P[K];Xp p[qP]P;b5 xe Xj,w2[qP],tag P,td[qP]R n=Jl size=3840;Y qx=0.283,qs=qx;wf(){RNG r(93979)I z=0;z<512;z++){xe[z]=(Wn&~511ull)|z;if(z<505)tag[z]=Wn&~(b5(qI-1)<<((z&3)*12));}}Zz d9(Z6,Y q0 Q q0<qs||n>=size||n>=qP-1)U;Xy(F.Ve,N,p[n++]);qs+=(.985-qx)/size Wy us(Ye,Y jm,S yl=0,Y qf=1.){Xy(F.Ve,N,p[n])R r=n+1-yl Y3(w2,r,0)Y3(td,r,0);Map*x=ta,*y=ta+1;b6*u=gz[0],*v=gz[1];x->xv();x->vz[x->jg(0)].m9=0;u[0]={N,-1,0}C jx=Wf;Y qj=Q3;S end=-1,ho=-1;Y zn=0;M w=[&]Yj{Zj h=qd[a][b]U2(h&Yx*jx-(h Xs;}R by[qP]I Z5{if(!(k&3)&&Z4>jm)Y0 y->xv()I j=0;j<r;j Jz v=p[j+yl][k];w2[j]^=xe[v];td[j]^=tag[v];by[j]=y->jg(w2[j],td[j])Qu q=Jl bp=Xk,yx=k?F[k-Kn;zn+=w(yx,bp)Wx[k]*xs[bp]*qv*qf;Z h=1;h<=x->qn;h++){hn&xf=x->vz[h]X xf.m9<0)O Z b=0;b<4;b++)Z t=y->W3[b][(xf.rd>>(12*b))&(qI-1)];t;t=y->qs[b][t]){b5 q4=xf.xe^y->vz[t].xe;S z=q4&511 X(z&3)!=b||z>=N||q4!=xe[z]||lo[z]>k||hi[z]<k Ur fz=-1e30;S arg Yv i=xf.m9;i>=0;i=u[i].qs Wa f=u[i].we+w(u[i].hl,z)X f>fz)fz=f,arg=i;}fz-=xf.yh*xs[z]*qv*qf;hn&to=y->vz[t];to.yh=xf.yh+qR[z]X q>=K)O tb[k][q]={(X2)z,(X2)arg};v[q]={z,to.m9,fz};to.m9=q;if(t==by[r-1]J zo=Vk<N?F[X8:N;Y f=fz-zn+w(z,zo)-w(bp,zo)X f>qj)qj=f,end=k,ho=q;}++q;Q9!q)Y0 Ui(Ja;Ui(x,y)B end<0)U;M ps=F;Yn=end;k>=0;k--Jk a=tb[k][ho];ho=a.kb;ps[k]=a.v B za(ps)&&dz(ps)>s.qD()+Q3 Q xz(ps)<=qQ)s.xv(ps),U1 Xu qf<2.5&&Z4<jm)us(s,jm,yl,qf==1.?1.5:2.5);}}};T wf fi;Zy Flow{Zn wg P[8]={};Xp kb P={},k9 P={}R wh=Ws ya=1.,hp=1.,ut=1.,uu=-1.;Zz pw(Z6,Y qr J hq=0,jg=0,g0 Yv Z5{Hl=Xk,v=k==Ua?N:F[X8;Zn&jd=wg[u][v/64],h=Jh(v&63);hq+=v!=kb[u];jg+=!(jd&h);jd|=h;g0+=V 12,abs(k9[u]-k));k9[u]=k;kb[u]=v B++wh==1)U;Y z=hq+.03*N;ya+=.2*Q5(hq)/N-ya);hp+=.2*(jg/z-hp)C te=Xt g0/(9.*z)-(1.23-.46*qr),-.55,.55);ut=exp(0.5625*te)C ny=hp;if(uu<0&&qr<jp&&qr>=.18&&ny<0.07){uu=qr;jp=qr;}}}vq;Zy tf{S ym=1,n0=12,g1=5;S g3=2048,ug=5;Y yo=.35,qx=.28;Zy tj{ll q5;Y xe;S w7,jw,g4,q4;Hn hr{tj a[16]R n,n5;Zz cv(tj q J j=n++;Vg j&&a[j-1].xe<q.xe)a[j]=a[j-1],--j;a[j]=q;}Hn f0{qw m;S ht=0,q4=Ws zm=0,xe=0;};Xc n6(Y amp,D ud,Hl,Qh amp*y5[((ud^D(u*509+v))*0x9e3779b9u)W7];}Yh n7(Z6,H qb&w,S h,Vj,Y xa,Y f4,D ud,f0&ps){hr x9[41],zs[41]R wi[2]={};X3 jx=Wf J1 b7=j6+s.G>=1.;Yp f=F[h-1],t=F[h];D z3=qd[f][t]I zk=0;zk<2;zk Jz n=zk?N-h:h;M n9=zk?zs:x9;Z ve=0;ve<=V n-1,n0);ve Jz i=zk?h+ve:h-ve;Hl=zk?Vi:Qj X Uc(u,h-1+zk)>8||(!ve&&ym==2))O M&q=n9[wi[zk]];q.n=0;q.n5=u X!ve)q.cv({0,0,h,0,0,0});Yw Z j5=1;j5<=V n-ve,g1);j5 Jz c=zk?i+j5:i-j5;qw m;Va=zk?h:c;V8=i;X5=(zk?c:h)-1 X!qk(Xr)Y0 S q4=Hs,m,w.z9(m),[]Vm{W}Jg q4==w.qy Wc p=c?Kh-Kn,d=c<N?Kh]:N;D vp=qd[p][d]+qd
[Qj][Vi];D x8=zk?qd[p][t]+qd[Qj][d]:qd[p][Vi]+qd[f][d]R g=S(x8&Yx-S(vp&Yx,r=S(x8 Wb-S(vp Wb;ll b8=(Yi[Uk]Wx Qe*(Ym[i]W5[Va])-(Ym[Uk]W5 Qe*(Yi[i]Wx[Va]);q.cv({b8,g*jx-r*.000002-b8*Ki-q4*qa,c,g,r,q4})B q.n)++wi[zk];}}Ql<wi[0];a++)Z b=0;b<wi[1];b++Jk&x=x9[a]Kd&y=zs[b]R u=x.n5,v=y.n5 X(u==f&&v==t)||(ym==3&&u!=f&&v!=t))O D e=qd[Vl R g=S(e&Yx-S(z3&Yx,r=S(e Wb-S(z3 Wb C tk=g*jx-r*.000002+xa;Y tl=n6(f4,ud,Ja C vf=Qx;Z8<x.n;Xv{M&l=x.a[i]X b7&&l.xe+y.a[0].xe<vf)Y0 Jp<y.n;j++Jk&z=y.a[j]X b7&&l.xe+z.xe<vf)Y0 qw m;Va=l.w7;X5=z.w7-1;V8=Qd+1;m.j=X4;m.v7=g+l.jw+z.jw;Qy=r+l.g4+z.g4;Ub=l.q5+z.q5;S q4=l.q4+z.q4;Y d=Qi,1,qf)-qa*q4;if(d+xa<=0 Ur q3=d+xa+tl;if(q3>ps.xe)ps={m,h,q4,d,q3},vf=Qx;}}}U ps.ht!=0;}Xb b9(W1,H f0&ps Jk&m=ps.m;S h=ps.ht;M b=F.Zv X V8<h)rotate(b+Va,b+V8,b+h)X m.j>h)rotate(b+h,b+m.j,b+Uk);J3 Uq);w.jo(s,m,ps.q4);}Yh g5(W1,RNG&r,Vc qa J h=1+Vq(Ua)X xw&&Vq(8)<ug)h=V Ua,Yu[uf[Vq(xw)]]+1);f0 a;D ud=Wn X!n7(s,w,h,Wl,vw[ud&4095]/zx,yo/zx,ud,a))W b9(s,w,a)X!w.q3)U1 Yd}};Xb jh(Z6){Ql<N;++a){yy[a]=-1e9;Z c:q9[a])yy[a]=L yy[a],sv(a,c)Vd(a,c)-k3*vn[c]);}}Xb cb(W1,D qe){xd=!xd;Ui(qR,xs);Ui(ji,z7);Ui(ku,km);reverse(p5.Zv,p5.V5);Y2 J l=lo[i];lo[i]=Ua-hi[i];hi[i]=Ua-l;yu[i]={S(qR Qe,Qt};Ui(v9[i],vn Qe;xc[i]Yv j=0;j<i;j++){Ui(SR[i*N+j],SR[j*N+i]);Ui(va[Vs,va[j]Qe;Ui(bk[Vs,bk[j]Qe;Ui(qo[Vs,qo[j]Qe;Ui(ft[Vs,ft[j]Qe;}}Qk<X7;t Jz a P Y3(a,N,-1)Kc{S v=Vu[t]X v>=0)a[v]=u;}W4 Vu[t]=a[u];}qh.vu()Kd g6=[&](qc&x){reverse(x.p.Zv,x.p.V5);x.U8;};Ui(zg,zl)X xq.wx){m8 mc{};mc.wx=xq.wx Y3(mc.zo,N,-1 Vw a Jz b=xq.zo[a]X b>=0)mc.zo[b]=a,mc.n[b]=xq.n[a];}xq=mc B vq.wh J vp P Y3(vp,N,N Vw a++){vp[vq.kb[a]]=a;vq.k9[a]=Ua-vq.k9[a];}Xy(vp,N,vq.kb Vw a++){vq.wg[a][N/64]&=~(Jh(N%64))I b=0;b<a;b++Jk&x=vq.wg[a][b/64]Kd&y=vq.wg[b][a/64]X((x>>(b%64))^(y>>(a%64)))&1)x^=Jh(b%64),y^=Jh(a%64);}}}g6(s);g6(xp);w.xv(s)I Z5 Jn[X8=Jn[k]+w.qO[k];Z8<fi.n;Xv reverse(fi.p[i],fi.p[i]+N)R db P,dd P;W4{S a=Qc,b=Wd I v:ji[u])a=L a,X4+1)I U6)b=V b,X4-1);db[u]=a;dd[u]=b;}X3 y8=.47,dis=.65,q5=.72;W4 Xw)if(qo[Vl>-100. J i=Qd,j=X4;M wj=Yq a,Ji,S d J q8=k-(d<k)C u6=Y((Yi[k]Wx[d])*xs[a]-(Ym[k]W5[d])*qR[a])*qv;S ka=L 0,L db[a]-q8,q8-dd[a]))U2 q5*Xt u6,-.4*zy,2.*zy)+dis*zy*Jm.24*ka);}C r6=V wj(u,j,i),wj(v,i+1,j));qo[Vl=sv(Ja*s.qm-Hj*rv(Ja-.075*bk[Vl-y8*(r6+zy*.55*abs(i-j)/N);}ju(H4);s.U8;xp.U8;jh(s);k5(s)Xi Q7 v0=32,wk=5;T Xg Y wy=.29,tn=1.3;Ke hu(W1,RNG&r,Vc qa U9=Vq(N)X xw&&Vq(3)Jy)u=uf[Vq(xw)]R v=ph[u][Vq(32)]X6;if(Vq(3)Jy&&nr[u]){v=u;u=mw[v][Vq(V nr[v],5))]Qu b=Qd+1,c=X4 X b+2>c)Wi l=V b,1+Vq(wk)),q=V N-c,1+Vq(wk)Jg Vq(2))l=zl[u]X Vq(2))q=zg[v]R a=b-l,d=c+q;if(a<0||d>N)Wi ff=L{b+1,Qc-4,U7-5}),fg=V{c-1,Wd+6,U5+5}Jg fg<ff)W ll qG=Wo,qB=Yi[d]Wx[c],qK=Wp,qJ=Ym[d]W5[c]R X9[d-1],i=a?Ho-Kn,j=d==N?N:F[d],f=F[b],t=Kh-1];D jg=qd[i][f]+qd[t][j]+qd[Vl;D sub=Vh[i]+Vh[u]+Vh[t]+Vh[y]C ui=tn/zx;Y qj=0;tf::f0 ps;Z h=ff;h<=fg;h Jz k=F[h-1],z=F[h];D A=jg+qd[k][x]+qd[y][z],B0=sub+Vh[k];qw m;Jq=b;m.j=c;X5=d-1;m.v7=S(A&Yx-S(B0&Yx;Qy=S(A Wb-S(B0 Wb;Ub=(Yi[h]Wx[b])*qK-(Ym[h]W5[b])*qG+(Ym[c]W5[h])*qB-(Yi[c]Wx[h])*qJ;Y kf=vw[Wn&4095]*ui;Y re=m.v7*Wf-Qy*2.e-6-Ub*Ki+kf;if(re+qa*w.z9(m)<=qj)O qw p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;M no=[]Vm{W}R x9=Hs,p,w.z9(p),no)X x9==w.qy Wc zs=Hs,p2,w.z9(p2),no)X zs==w.qy Ur q4=Qi,1,qf)+kf-qa*(x9+zs)X q4<=qj||!qk(s,p)||!qk(s,p2))O qj=q4;ps={m,h,x9+zs,q4,q4}B!ps.ht)W tf::b9(s,w,ps)X!w.q3)U1 Yd}Zy Drift{X2
hv[32]P;S at=Ws tq=-1;Y pw(Z6,S n,Y f5,S jr,Y vg,Y je J v1=0,xt=at++%n;Y2 U9=Vi,v=Xz(i+1);v1+=hv[xt][u]!=v;hv[xt][u]=v B at<=n)U 1.;Y v2=(v1+.05*N)/(jr+.05*N)C bp=(N*(1.-exp(-vg*8192*n*.46/N))+.05*N)/(f5+.05*N)C rel=Xt v2/bp,.35,2.5)X tq<0)tq=rel;tq+=.17*(rel-tq)U2 pow(tq,je);}}ts;Zy Purse{Y c P,p P,g7 P,bb P;Zz x8(){Xy(v9,N,g7);Xy(vn,N,bb);Xy(v9,N,c);Xy(vn,N,p)Wy tt(){Xy(g7,N,v9);Xy(bb,N,vn)Wy cd(Z6 Wa xx=.05;Y uk=.92;Y kl=.1;Z i=1;i<N;i++U9=Qj,v=Vi;D q=qd[Vl C ce=(q&Yx*Xn-(q Xs;Y cy=ce-c[u]-p[v]C d=xx*Xt cy,-zy,zy)C r=.5;c[u]+=r*d+kl*xx*(g7[u]-c[u]);p[v]+=(1.-r)*d+kl*xx*(bb[v]-p[v])J0 y=0;Y2){v9[i]=g7[i]+uk*(c[i]-g7 Qe+y*.5;vn[i]=bb[i]+uk*(p[i]-bb Qe+y*.5;}}}vh;Zy hw{Y vi=-0.9926;Yh cg(Vo,Y re,Y xa,Y q0,Vc yp,Yh hx,H qb&w,Y qa Q re+xa<yp-1.78*zy)W M xg=Ky=qd[x][y]Kz)/zy;};Yb=Uk;Y d0=xg(a-1,b),d1=xg(b-1,c),d2=xg(c-1,a)C h=L{d0,d1,d2}),g=d0+d1+d2-h-V{d0,d1,d2})C q=(re+xa)/zy;Y xe=(0.37025)*(1.)+(0.1487)*(q0)+(1.2146)*(1./(zx*zy))+(0.09235)*(Jm xa/zy))+(0.4611)*(V 2.,q))+(0.2091)*(h)+(-0.895)*(g)+(-0.2493)*(Xt Ub*Ki/zy,-1.,1.))+(-0.46725)*Q5(q0>=jp))Kd wu=Ky=Vh[x]Kz)/zy;}C p0=wu(a-1,a),p1=wu(b-1,b),p2=wu(c-1,c);xe+=(1.4348)*(L{p0,p1,p2}));xe-=(0.273175)+.9926;Yh tu=xe>=vi;vi=Xt vi+.0022*(tu-(.72*(.45+q0))*hx),-6.,2.)U2 tu;}}f6;Xc wz=.5;Xb ch(Ye,Uu,Y q2,Y yo=Uo,Y mu0=Hh Wa iq=wz>0||yo<.5?s.qm:1/j8;if(yo>.5&&N>=50)jl(iq);vh.x8();zz.xv()C vj=.12;X3 g8=0.11,tv=1,tw=0.982,CH=0.059,hy=.058;Yp ym=1,kj=4,ug=6;X3 cl=1.82,w0=.35,hz=0.747;gi=2;gj=.6;Y qq=1./j8;jb=29000/(qq*100+Hj);Ud){xc[i]Yv Z1++j)va[Vs=S(jb*(qq*sv(K5-Hj*rv(K5));}jb*=qv;X3 g9=0.874,mr=1.4,rho=.27,cm=.05;Y tq=-1;S uv P;Y2)uv[Vi]=Xz(i+1)R tx=8;Yp ea=256;bq=1.18;vx=1;gn=7;br=5;if(N>=50)for(Y&d:y5 Wa u=(Vp(1048576)+.5)/1048576.;d=-log(-log(u));}y6=.82;my=.34;mz=.7;zy=Qz,iq);pl=12;un=1.63;bu=30;m1=5;jp=.039;X3 cn=0.76,eb=1,f7=1.5;Yp md=8;y7=.30;vc=3;X3 ec=2.52;nj=m1;if(nj&&N>=50)zq()C qr=0;X3 h0=ec*1.875,df=.018;Yp ed=7;um=4;pk=6;mo=4;mp=r7;Z8<4096;Xv vw[i]=-log((i+.5)/4096.);c7=13;pd=4;ml=2;r7=6;mm=6;c8=1.5;yx=.06;ga=.05 J1 ty=N>=20,qz=yo>0.5;if(qz){X7=qh.qg=0 Y3(zg,N,1)Y3(zl,N,1)J0 zi=zy;Y T0=ty?zi*(qz?0.38:0.135):yo*k6(s,zb,1)C h2=ty?zi*0.055:T0*1e-4;Y zx=Uo/T0,h3=Hh;long zo=Ws qx=Z4 X yo>.5)qx-=wz/(1-wz)*(q2-qx)C cp=Uo/L 1e-9,q2-qx);U1 long z2=0,q7=0;qb x7;qc ee;Y tz=Yk;S ef=0 Zg H M&jd:z7)ef+=S(jd Y7);H D qe=N<50?0u:(4*ef<N?6:13);Yp fq=15-ym;if(qe)mj(qe),s.U8;F.reserve(N+16);Yh kg=W9&&Uv<=qQ;if(kg){fill_n(x7.zj,N,4);x7.xv(s);x7.z6=Hi;W4 if(Qc||Wd!=Ua)x7.z6=Zo}Y py=Uo;S zr=0;X3 wl=(W9)?jv(s):Hh;Y qa=Hh,qf=Uo;M j2=[&](){kg=Zo if(!Wm)U;M p=v6(F)X za(p)&&xz(p)<=qQ)s.xv(p);Yw s=xp;Wm=0;U1}R pz=0,h4=0,eg=Ws v3=.625;Y wm=.385;Xg Y h5=.92,t1=1.1,t2=.28;Q7 f8=15;RNG cq(zb.s^0xd6b88aa9476ULL);T tf f9;RNG t3(zb.s^0xabb195c18ULL)Zg;;q7++Q(q7&255)Jy Wa t=Z4;nk=1+vc+S(q7>>10)Jd*cp;qr=q0;pl=q0<.44?12:12;tx=q0<.42?10:11;ml=3+(q0<.45?-1:1)*1;if(kg&&q0>=wm&&q0<.956&&!(q7&16383)){wm+=.25;vj=q0;vh.tt();cb(s,x7,qe);zv.xt();vh.x8();tz=-1e20;M t4=[](M jd J kb P Y3(kb,N,-1);Y2)if(jd[i]>=0)kb[jd[i]]=i;Xy(kb,N,jd);};t4(uv)Ue<V f8,ts.at)V0 t4(ts.hv[k])B kg&&q0>=vj){vj=q0+.052;if(q0>=.12&&q0<.959)zz.jo(s,q0);Yw zz.zh=0. B kg&&q0>=wy&&!(q7&(v0-1)))Jp<L 1,256/v0);j++)z2+=hu(s,x7,zb,zx,Wl)X kg&&f9.ym&&q0>=f9.qx&&q0<.982&&!(q7&(f9.g3-1))&&f9.g5(s,x7,t3,zx,Wl))++z2;if(W9&&q0>=.08+xq.wx*.15)xq.jo(s)X W9&&!(q7&16383))vq.pw(s,q0
)X W9 Q!fi.n&&q0>=fi.qs){vh.tt();jl(s.qm);ju(H4);vh.x8();}fi.d9(s,q0)B W9&&q0>=v3&&q0<.975&&!W2){v3+=.085;qc b=xp;Y f=k7;fi.us(b,q2,L 0,fi.n-960)Jg k7>f+Q3&&k7-s.qD()+qa*Wm>(qf-1)*(xp.q5-Uv)*qv){s=xp;s.U8 X kg){Wm=0;x7.xv(s);}Q9 N>=20&&(q7&16383)Jy Q!q7||(q7&Xm==0)jh(s);k5(s)B qe Q q0>=.03 Q!(q7&4095))vh.cd(s)B K6)j9(s,zb)X qz&&(q7&4095)Jy Wa f=s.qD()-qa*Wm;if(f>tz){ee=s;tz=f B(q7&(zv.x4?32767:Xm)Jy Q zv.x4&&X7==16 Q!(pz%8))qh.qg=12+eg++%4;Xu!(pz%2))qh.qg=6+h4++%6;Yw qh.qg=pz/2%6;}pz++;qh.d9(ee,tz);zv.xt();tz=Yk;Q9(q7&511)Jy U9=U4 q7>>8)%N);mg(s,u);mg(s,(u+1)%N);ul(s,u);ul(s,(u+1)%N);mi(u,qe);mi((u+1)%N,qe)B qz)qf=Uo+w0*wl*L Hh,Uo-q0/hz);Xu mu0>Hh)qf=Uo+mu0*L Hh,Uo-1.2*q0)B kg Wa u=q0/tw;if(u>=Uo)j2();Yw{if(q7&&!Wm)++zr;if(q7&&K6){py=Xt py*exp(.10*(CH*.18-zr/32.0)),.04,4.0);zr=0 X!x7.z6&&(q7 X6)Jy)x7.ne(s);}qa=zi*.075*.25*py*pow(2.0/.075,u*u);Q9 ty&&q7&&K6 Wa h6=(z2-zo)/8192.0;Y eh=qe&&qz?hy:0.01;Y vg=cl*(qe?1.2:Uo)*(qz?0.019:0.003)*pow(eh,q0*(1+g8*(1-q0))*tv)R p3=0;Y2 J&h=uv[Vi],v=Xz(i+1);p3+=h!=v;h=v J0 f5=N*(1-exp(-mr*vg*8192/N))C v2=p3/(f5+.02)X W9){v2*=vq.ut;if(q0>=t2)v2*=t1*ts.pw(s,f8,f5,p3,vg,h5)B tq<0)tq=v2;tq+=(v2-tq)*rho;Y xx=Xt-cm*log(.025+g9*tq+(1-g9)*h6/(vg+1e-6)),-.06,.06);h3=Xt h3+xx,-1.8,Uo);zo=z2;}zx=Uo/(T0*pow(h2/T0,q0)*exp(h3));}kc=un/zx;qw m;Y zn=-1;if(qe&&q7%ea==0 Q!mv(We,zx,qf,kg?qa:0,zn))O}Xu qe&&(zb.s>>60)<(D)ym Q!((zb.s&7)?gk(We,kj,ug):r3(We,kj,ug)))O}Xu qe&&U4 zb.s>>60))<ym+fq Q Vm(zb.s>>48&15)<tx Q!fan(We,zx,Wl*V 10,Wm),zn))O}Xu!gh(We))O}Xu!pe(We,qe)Ur d=Qi,1,qf)X kg){d+=zz.jg(Xr R vp=x7.z9(m)C xa=Je;M t5=[&]Q5 yp Q Vz||qr<df)U;Y uw=xa*(ec+qr*qr*h0)X qr>=jp+.01&&d+uw<=yp&&U4 zb.s>>34)&15)<md Q d+uw+f7*zy<=yp&&d+xa+1.78*zy<=yp)U;M xg=[&]Yj{if(a<0||b>=N)U 0.;S X9[b];Zj e=qd[x][y]U2 Wu-(e&Yx*Xn+(e Xs;}C cw=L{xg(Va-1,V8),xg(X5,Va),xg(V8-1,Uk)});uw=eb*uw+cn*cw B f6.cg(s,m,d,xa,qr,zx,qf,yp,d+uw>yp,x7,qa)&&qk(Xr){zd=qr>=jp?pl:0;if(xh(s,x7,m,d+xa,Wl,zd)){yd.kd(s);++z2 X!Wm)U1}}}X d+xa+qa*vp<=0){t5(0);O}M x6=Yq x){U d+xa<=qa*x;}R q4=x7.jf(s,m,vp,x6)X q4==qb::qy||x6(q4)Q!Vz&&qr>=df J z0=F[Va],z1=F[V8]R pay=x7.z6?0:x7.qo[Va]*x7.qt(z0,Va+Uk-V8)+x7.qo[V8]*x7.qt(z1,Va);t5(qa*(pay-vp));}O}if(yd.bv(s,m,d+xa-qa*q4))O if(!(Vz==2?uh(Xr:Vz?x0(Xr:qk(Xr)Q!Vz&&S(zb.s>>50&15)<ed&&r8(s,m,x7,xa,Wl,zb)){z2++X!Wm)U1}O}if(!Vz){Yh ei=Zo if(qr>=jp&&qr<=.953&&d<qa*q4){zd=pl;ei=xh(s,x7,m,qa*q4,Wl,zd)B!ei)ya(s,x7,m,q4)Wz{zu(Xr;x7.jo(s,m,q4);}yd.kd(s)Wz{if(d<0&&d+(Je)<=0)J6;}z2++X!Wm&&(d>0||kg||qf!=Uo)&&Uv<=qQ)U1}vh.tt();j2();U1 xw=0 Xi uint16_t ux Q6;Xe j3=0;Q4 dh Yj{if(a<0||b<0||a>=N||b>=N||!j3)U Hh;U V Uo,Y(ux[a][b])/j3);}LX Xb t6(Ye,Y q2){Yg>v4(N),uy(N);Yh j4=Hi;Vg j4&&Z4<q2){j4=Zo Ql<N&&Z4<q2;a++)Z j5=1;j5<=4;j5++)Z h7=0;h7<2;h7++)Z d=1;d<N;d++){qw m;Vz=0;if(h7==0){Jq=a+j5;X5=V8+d-1 Wz{V8=a;X5=a+j5-1;Va=a-d B Va<0||X5>=N||V8>X5)Y0 xn(Xr X Qi,1)>Q3&&xo(Xr){zu(Xr;j4=Hi;Q9 Z4>=q2)Y0 Ud J fs=N,lp=-1;Z v:z7[Vi])fs=V fs,X4)I u:ji[Vi])lp=L lp,Qd);v4[i]=fs;uy[i]=lp;}Ql+2<N&&Z4<q2;++a J x=Ho],h8=V{Ua,hi[x],v4[a]-1})I c=a+2;c<=h8;++c J y=Kh]X lo[y]>a||uy[c]>=a)O qw m{};Vz=1;Jq=-1;X5=c;vt(Xr X Qi,1)>Q3&&jt(Xr){zu(Xr;j4=Hi;Y0}}}}U1}Xb fj(qc&xl,Ut&vs){qc xm;xm.xv(vs);Yh t7=xl.q5>qQ?xm.q5<xl.q5:xm.q5<=qQ&&xm.qD()>xl.qD()+Q3;if(t7&&za(vs)){xl=std::move(xm);qp(xl);}}HX AI VF h9(Uw s){VF a[4];Z8<4;Xv a[i]=Yf(s[2*i],s[Jc{0,8,1,9,4,12,5,13})+Yf(s[2*i],s[Jc{2,10,3,11,6,14,7,15
});Z8<2;Xv a[i]=Yf(a[2*i],a[Jc{0,1,8,9,4,5,12,13})+Yf(a[2*i],a[Jc{2,3,10,11,6,7,14,15})U2 Yf(a[0],a[1],VI{0,1,2,3,8,9,10,11})+Yf(a[0],a[1],VI{4,5,6,7,12,13,14,15});}AI Zz ba(E*o,Xf*t,Yp*ix,S n){Z8<n;i+=8)*Yl(o+i)=(VF)qu(t,*(Wj*)(ix+i));}AI VF sa(VF x){x=x>80.f?VF{}+80.f:x;x=x<-80.f?VF{}-80.f:x;VF t=x*1.44269504f;VI n=Yr(t+200.5f,VI)-200;VF r=(t-Yr(n,VF))*.693147181f;U(VF)((n+127)<<23)*(1+r*(1+r*(.5f+r*(.1666667f+r*(.0416667f+r*.0083333f)))));}AI VF sb(VF x){VI i=W0 x;VF m=(VF)((i&0x7fffff)|0x3f800000),t=(m-1)/(m+1),q=t*t;U Yr((i>>23)-127,VF)*.693147181f+2*t*(1+q*(.33333333f+q*(.2f+q*.142857f)));}AI E hs(VF s){U s[0]+s[1]+s[2]+s[3]+s[4]+s[5]+s[6]+s[7];}AI E hm(VF s){E x=s[0]I i=1;i<8;Xv x=L x,s[i])U2 x;}Zy xu{E ej=50;T Q7 qH=511;Qa qS Xj Xj,qF Xj Xj,vk Xj,es Xj,el Xj,fk Xj,qP[512*K2;E*al,*be,*g,*z3,*tm;Ux dj;S KS=0,K=0;Ys)S ra Xj,ca Xj;Y t8 P,ek P,xy=10,ke=1,zt P,rg P,qN[Hm,qJ[Hm,mu=1,cr=0,t0=Jl em=0,qg P,k0=-1;Yg>in[Hm,kn[Hm;Zy se{S a,b;Ux f,h;};Zl<se>pr;Ux en,eo;S t9[Hm;Zz fa(Yp*p){qN[0]Yv Z5 qN[X8=qN[k]+qR[Ul];qJ[N]=0;Yn=N;k--;)qJ[k]=qJ[X8+xs[Ul]Wy bc(Y b){xy=b;Us(qS,0,Y1 qS);Xf c=xy*.01,d=-Hj*xy/ke;Y2){Qa x Xj I j=0;j<512;j++)x[j]=-80;Z Zr x[j]=c*K8)-b;Z Z1 j+=8)*Yl(qS[i]+j)=sa(*Yl(x+j))I j=N;j<512;j++)qS[Vs=0;qS[i][i]=0;}Z8<512;Xv Jp<512;j++)qF[j][i]=qS[Vs;nh=0 Wy bd(Y qm Wa u=100*qm;Z Zr t8[j]*=ke/u;ke=u Wy qx(Y qm){ke=100*qm;Qg<=N V0 in[k]V7,kn[k]V7 U3 in[Qf].Z3 j),kn[Jo+1].Z3 j);Yg>fr;K Yv Z5{V1)fr.Z3 Zt)I Um Q fr.Xd)Zt=K++;Yw Zt=fr.back(),fr.pop_back();}}K=(K+7)/8*8;KS=K%256?K:K+8;Zm z=Zm(Wk*(N+1);dj.Xo 5*z+16,0);E*p=dj.Ve;p+=(-Ww)p/4)&7;al=p;be=al+z;g=be+z;z3=g+z;tm=z3+z;t9[0]Yv Zr t9[j+1]=t9[j]+(Jo-Qf+8)/8*8;en.Xo t9[N]+8,0);eo=en;pr.clear(Vw a++)Z b:z7[a])if(hi[a]>=lo[b])pr.Z3{a,b,Ux((hi[a]-lo[a]+8)/8*8,1),Ux((hi[b]-lo[b]+8)/8*8,1)})Y3(t8,N,0.)Y3(zt,N,1.);k0=-1;}E at(Ji,S j)Q8 al[k*KS+Uh*be[k*KS+Uh Wy ep(){X3 u=mu*qv/ke;Xc pt[508],pq[508];pt[0]=pq[0]Yv Z5 pt[X8=pt[k]+qN[k],pq[X8=pq[k]+qJ[X8;fill(eo.Zv,eo.V5,0.f)Kd jg=Yq j,H Ux&v){E*x=&eo[t9[j]]V4 Zp<v Y7;i J2 a;Zw&a,&v[i],Kj a=sb(a);VF b;Zw&b,x+i,Kj b+=a;Zw x+i,&b,Kj}}Zg M&e:pr)jg(e.a,e.f),jg(e.b,e.h)U3{S l=Qf,h=Jo+1;rg[j]=u*(Jb*(pt[h]-pt[l])+qR[j]*(pq[h]-pq[l]))/(h-l);ek[j]=t8[j];Xf*x=&eo[t9[j]];E*y=tm+Zt;Yn=l;k<h V0 y[k*KS]=x[k-l];}Qa a0 Xj,a1 Xj,a2 Xj Y3(a0,512,-1e30f)Y3(a1,512,0.f)Y3(a2,512,0.f);cr Yv Z5{V1)a0[Uh=-1e30f,a1[Uh=a2[Zt]Yv Um)if(Ko>1e-3)a0[Uh=xy*(rg[j]+t8[j]),a1[Uh=xy*u*Jb,a2[Uh=xy*u*qR[j]X k<=k0)O Xf t=qN[k],q=qJ[X8;VF x=VF{}-1e30f,*b=Yl(z3+Uz*m=Yl(tm+k*Wk;Ju w=(Yl a0)[i]-(Yl a1)[i]*t-(Yl a2)[i]*q+m[i];b[i]=w;x=w>x?w:x;}E c=hm(x);cr+=c;Ju y=b[i]-c;b[i]=sa(y<-ej?VF{}-ej:y);}}}Zz jd(S r){ba(qP+r*KS,qF[ra[r]],ca,K)Wy rh(S c){Qa t Xj;ba(t,qS[ca[c]],ra,K)I Vv++)qP[r*KS+c]=t[r]J0 ct(X3*l,Y*gr){++em;Y z=cr;Yp n=K/8,s0=L k0,0)I Z1 j J2 x;Jr x[i]=j+i<N?E(xy*(l[j+i]-ek[j+i])):0.f;*Yl(el+j)=sa(x);}Us(es,0,Y1 es)Y3(ra,512,qH)Y3(ca,512,qH)U3 if(Qf<=s0&&Jo>=s0)es[Uh=el[j],Kk=Kl=j;Z Vv++)jd(r)I k=s0;k<N V0{VF*Hv*G=Yl(g+Uz*b=Yl(z3+Uz*e=Yl es,s{}X k>s0||k0<0 Q k>s0)Uj:in[k])es[Uh=el[j];Xl)G[i]=b[i]*e[i]B k==s0){Xl)s+=Hq=k0<0?G[i]:(Yl vk)[i]Wz{V1)Hy+Zt*KS,0,K*4)I Um)Kk=j,jd(Zt);Uw qK=Yl(al+(k-1)*KS)I Vv J2 v[8]={};Xf*m=qP+r*KS;Xl,m J2 p=qK[i];v[0]+=*Yl m*p;v[1]+=V6+Js[2]+=V6+2*Js[3]+=V6+3*Js[4]+=V6+4*Js[5]+=V6+5*Js[6]+=V6+6*Js[7]+=V6+7*Wk*p;}s+=A[r/8]=h9(v)*G[r/8];}V1)Ha)I Um)Kl=j,rh(Zt);}E t=hs(s);z+=log(t);t=1/t;Xl)Hq*=t;}Z c=0;c<K;c++)be[(Ua)*KS+c]=
ra[c]!=qH;Yn=Ua;k>s0;k--){Uj:in[k])Ha)I j:kn[k])Kl=j,rh(Zt);Qa er Xj;VF*A=Yl(be+(k-1)*Wk,*x=Yl(be+Uz*G=Yl(g+Uz*y=Yl er,s{};Xl)y[i]=x[i]*G[i],Hq=VF{}I Vv J2 b=y[r/8]X hs(b)Jy)O VF c[8]I q=0;q<8;q++)c[q]=VF{}+b[q];Xf*m=qP+r*KS;Xl,m+=8)Hq+=*Yl m*c[0]+V6+Wk*c[1]+V6+2*Wk*c[2]+V6+3*Wk*c[3]+V6+4*Wk*c[4]+V6+5*Wk*c[5]+V6+6*Wk*c[6]+V6+7*Wk*c[7];}Xl)s+=Hq;E t=1/hs(s);Xl)Hq*=t;Uj:in[k])Hy+Zt*KS,0,K*4)I j:kn[k])Kk=j,jd(Zt);}Us(fk,0,Y1 fk)U3 gr[j]=Ko>1e-3?-Ko:0,z-=xy*(Ko>1e-3?Ko*l[j]:0)I k=s0;k<=N;k++Q k>s0)V1)gr[j]+=fk[Uh,fk[Uh=0;Jj==N)Y0 VF*Hv*b=Yl(be+Uz*v=Yl fk,s{};Xl)s+=Hq*b[i];E t=1/hs(s);Xl)b[i]*=t;Jj>k0)Xl)v[i]+=Hq*b[i];}U z/xy Xi Q7 qL=12;Y sH[qL]P,yH[qL]P,rH[qL]R nh=Ws us(S fb,Y sg Wa gr P,d P,l2 P,g2 P,f=ct(t8,gr),cy=0;M et=[&](X3*a,X3*b Wa s Yv Zr s+=a[j]*b[j]U2 s;}I it=0;;it++){cy Yv Zr cy+=fabs(gr[j]Jg cy<sg||it>=fb)Y0 Y aa[qL]R m=V nh,qL);Xy(gr,N,d)I t=1;t<=m;t Jz h=(nh-t)%qL;aa[h]=et(sH[h],d)*rH[h]U3 d[j]-=aa[h]*yH[h][j]J0 c=.5/xy;if(m J h=(nh-1)%qL;c=1/(rH[h]*et(yH[h],yH[h]));}Z Zr d[j]*=c;Z t=m;t;t--J h=(nh-t)%qL;Y b=et(yH[h],d)*rH[h]U3 d[j]+=(aa[h]-b)*sH[h][j]J0 gd=et(gr,d),mx Yv Zr mx=L mx,fabs(d[j])Jg gd<=0 Q!nh)Y0 nh=0;O}Y st=Jm 10/xy/mx),f2=Jl tr=0 Zg;tr<8;tr++,st*=.35){Z Zr l2[j]=t8[j]-st*d[j];f2=ct(l2,g2)X f2<=f-1e-4*st*gd+1e-6*fabs(f))Y0}if(tr==8 Q!nh)Y0 nh=0;O}S h=nh%qL;Z Zr sH[h][j]=l2[j]-t8[j],yH[h][j]=g2[j]-gr[j]C sy=et(sH[h],yH[h]Jg sy>Q3)rH[h]=1/sy,nh++;Xy(l2,N,t8);Xy(g2,N,gr);f=f2;}ct(t8,gr)U2 cy Wy fc(E kl){T E c[K2,d[K2 U3{E*x=&en[t9[j]];Xf*a=al+Zt,*b=be+Zt;Yn=Qf;k<=Jo V0 x[k-Qf]=k>k0?a[k*KS]*b[k*KS]:0;}Hp&e:pr){Yp a=e.a,b=e.b;if(zt[b]<=1e-3)O Yp la=lo[a],lb=lo[b],ha=hi[a],hb=hi[b];Xf da=1-zt[a]X zt[a]<=1e-3){fill(e.h.Zv,e.h.V5,1.f);O}E t=0,u=0,q=da,v=da;Xf*ma=&en[t9[a]],*mb=&en[t9[b]]Ue<=hb-lb V0 t+=c[k]=mb[k]/e.h[k]Ue<=ha-la V0 q+=d[k]=ma[k]/e.f[k];Xf ti=t>1e-9f?1/t:0,qi=q>1e-9f?1/q:0;Yn=L ha,hb);k>=la;k--Q k<=ha){E&f=e.f[k-la];f+=((ti>0?L 1e-4f,u*ti):1.f)-f)*kl B k>=lb&&k<=hb)u+=c[k-lb];}Yn=V la,lb);k<=hb;k++Q k>=lb){E&f=e.h[k-lb];f+=((qi>0?L 1e-4f,v*qi):1.f)-f)*kl B k>=la&&k<=ha)v+=d[k-la];}}}Zz yq(Y kl){Xc o P,p P;Qa a1 Xj={},a2 Xj={}I Z5{V1)a1[Uh=a2[Zt]Yv Um)a1[Uh=Jb,a2[Uh=qR[j];o[k]=Ul=0;Jj<=k0)O VF x{},y{},*Hv*qQ=Yl(be+k*Wk;Ju w=Hq*qQ[i];x+=w*(Yl a1)[i];y+=w*(Yl a2)[i];}Ul=hs(x);o[k]=hs(y)J0 t=k0<0?0:t0;Yn=k0+1;k<=N V0{qN[k]+=(t-qN[k])*kl;Jj<N)t+=o[k];}t=0;Yn=Ua;k>k0;k--){t+=Ul;qJ[k]+=(t-qJ[k])*kl;}}Y dk(S qB,S fb,Y sg,E kl Wa e Yv r=0;r<=qB;r++){ep();e=us(fb,sg)X r<qB)fc(kl),yq(.8);}U e;}Hn si{Kp>Zy St{Zn b[WN];E v,cz,qf;S zo;};T Xg E NO=-1e30f;Qa nt Xj,Oc Xj,BT[64][256],LS[513*K2 R LK=0;D Wr P8[256][8];Xf*LP[513];Ux dm;E mb[513];Zl<Zl<D>>uv;Ux cs,z3;Zl<D>ci,eu,hk;Ux sk,p4;Zl<array<E,1>>dum;Y occ=.8;E eps=1e-4,wbe=1,ew=1;ll bg=0,ex=0,sj=0,ey=0,ri=Ws qj=-1,dn=0;Yg>dq,jc;Y vl=-1;Y jm=0,rs=0,rw=1e-9;S xr=80,RR=1,RS=5;Y RQ=0;Zl<Wr>bj;Y RT=3,kg=.3,kl=.6;Ux ez,rj;Qa L1 Xj Xj,L2 Xj Xj;Zz xv(){ftz()I m=0;m<256;m Jz n=0;Jr if(m>>i&1)P8[m][n++]=i Zg;n<8;)P8[m][n++]=0;}}Zz v5(H xu&G,S xf){Yp KS=G.KS;ez.Xa(Zm(Wk*(N+2)+8);rj.Xa(ez Y7);T E y[K2,z[K2 U3{S l=L Qf,xf-1),h=Jo+1;if(l>=h)O E s=Jl n=0;Yn=h;k>l;k--Q k<h)s+=G.at(k,j);E q=V 1.f,L 0.f,s));y[n]=L q,eps);z[n++]=L 1-q,eps);}Z8<n;i J2 a;Zw&a,y+i,K7 y+i,&a,Kj Zw&a,z+i,K7 z+i,&a,Kj}Xl)ez[(h-i)*KS+G.Uh=y[i],rj[(h-i)*KS+G.Uh=z[i];}}Kp>OX Zz ng(xu&G,S qS){Yp K=G.K,n8=K/8,n32=(n8+3)/4*4;LK=G.KS;K0
.mu;uv.Xo N,{}Jg qS>9999){Hp*v:{&cs,&sk,&p4}Kq(10*qS)Zg M*v:{&ci,&hk}Kq(10*qS);}v5(G,0);{Xf c=G.xy*.01,d=-Hj*G.xy/G.ke;Y2)Z Zr L2[j][i]=L1[Vs=c*K8)-E(G.xy)Xi Zl<Qb>>z5,nx;if(qS>9999)Hp*v:{&z5,&nx}Kq(5*qS);z5.Xo 1,Qb>{});E qf Yv Zr qf+=Jb;z5[0].qf=qf;z5[0].zo=K;Ys)S ag[K2,ca[K2 Y3(ag,520,Km)Y3(ca,520,Km)C xg=.2,q6=30;E e0=0;Z8<512;Xv L1[Km][i]=L2[Km][i]=0 Y3(LS+K*LK,K,0.f)C t0=jm>0?Z4:0,ds=0;ll dw=bg;bj.Xo N+1,0)X xr)Yn=0,l=N;k+2<N V0 if(RQ>0?(Ua-k<=RQ*l&&l-(Ua-k)>=5)||l-(Ua-k)>=xr:(Vk)%xr==0)bj[k]=1,l=Ua-k;T Zn pm Xj[WN];Zn qL[WN];Yh pc Xj;Zy MQ{E sc;D id;};Zl<MQ>mq;Z Z5{Uj:G.kn[k])if(ag[G.Uh==j)ag[G.Hz r=G.Zt;ag[r]=j;Qa t Xj;ba(t,L2[j],ca,K)I c=0;c<K;c++)LS[c*LK+r]=t[c];}Z Xh)qL[w]Yv j:G.kn[X8)qL[G.Zt>>6]|=1ull<<(G.Zt&63);Xf Ts=G.qN[X8;H Zm n=z5 Y7;E fd=0;{S c=0 Qm<n;q+=1+n/64)fd+=z5[q].qf,c++;fd/=c B jm>0&&k>40&&!(k&7)&&bg>dw Wa now=Z4,wv=(now-t0-ds)/(bg-dw),x9=jm-now;Z i=k;i<N;Xv if(bj[i])x9-=rs/rw*(N-i-1);qS=V 45000.,L 3000.,x9/(N-k)/L wv,1e-9)));}E e4=0,bh=0,dl Xj;Xf*be=G.be+k*G.KS,*K1 I Vv Jz j=ag[r];pc[r]=Zo if(j==Km){nt[r]=NO;Oc[r]=dl[r]=0;O}E w=ly[r]-ew*E(G.xy*(G.t8[j]+G.rg[j]));dl[r]=ln[r]-w;e4+=w;Oc[r]=cc*qR[j];bh=L bh,Oc[r]);nt[r]=wbe*(be[r]>0?log(be[r]+1e-30f):-69.f)+dl[r]-cc*(Jb*Ts-E(qR[j])*Jb+qR[j]*fd)I Xh)pm[r][w]Yv p:ji[j])if(hi[p]>=k Q lo[p]<k)pm[r][G.qg[p]>>6]|=1ull<<(G.qg[p]&63),pc[r]=Hi;Yw nt[r]=NO;}}Z g=0;g<n32;g++){E*t=BT[g];t[0]Yv m=1;m<256;m Jz l=Up(m);t[m]=t[m&(m-1)]+(g*8+l<K?dl[g*8+l]:0);}}z3.Xa(n)Y3(mb,K+1,NO);mq V7;ex+=n Qm<n;q++){Kt[q];H D Wr*y=(H D Wr*)s.b;E Kv,d Yv g=0;g<n32;g+=4)a+=BT[g][y[g]],b+=BT[g+1][y[g+1]],c+=BT[g+2][y[g+2]],d+=BT[g+3][y[g+3]];E x=s.v+e4+((a+b)+(c+d))-cc*(s.cz-Ts)*s.qf,dp=fd-s.qf;Zn m Yv Xh)m|=qL[Jv __builtin_expect(m!=0,0)J nd=0,r Yv Xh){Zn z=qL[Jv z)nd+=__builtin_popcountll(z),r=w*64+V2(z);}z3[q]=NO;if(nd==1)mq.Z3{x+nt[r]+LS[s.zo*LK+r]+dp*Oc[r],D(q<<9|r)});O}z3[q]=x;x+=L 0.f,dp*bh)X x>mb[s.zo])mb[s.zo]=x;}E Kb=NO,mk[513]I c=0;c<=K;c++Q mb[c]<=NO)O VF x=VF{}+NO;Hg*nz=(Uw)nt;H0+nz[i];x=y>x?y:x;}mk[c]=hm(x);Kb=L Kb,mb[c]+mk[c]);}Hp&x:mq)Kb=L Kb,x.sc);X3 zt=qS/(1-xg);Zm xx=max<Zm>(1,n/min<Zm>(2000,max<Zm>(200,qS/16)));E f8=-1e20f;if(Kb<=-1e25f){qj=-1;U;}M fe=[&]Ww q,E th,E*os,D*oi)AL{Kt[q];Xf bs=z3[q],dp=fd-s.qf,tp=bs+L 0.f,dp*bh);Xf*p=LP[s.zo]R o=0 Zg;tp+p[0]>th;p+=24){VF sc=bs+*(Uw)p+dp*((Uw)p)[1];VI sl=((Wj*)p)[2],wd,ix=sl>>5;if(WN<=4){VI bb=*(H VX*)s.b;wd=Yf(bb,ix)Wz Jr wd[i]=((Yp*)s.b)[ix[i]]R m=m6(W0(sc>th))&~m6(wd<<(31-(sl&31)));VB pb;Zw&pb,P8[m],8);VI pv=Yr(pb,VI);VF a=Yf(sc,pv);VI b=Yf(sl|S(q<<9),pv);Zw os+o,&a,Kj Zw oi+o,&b,Kj o+=__builtin_popcount(m);}U o;}I att=0;;att++,q6*=2){Xf wn=n*20<zt||att>4?-1e20f:Kb-q6;dm.Xa(Zm(K+1)*(K+16)*3+64);E*lp=dm.Ve;lp+=(-Ww)lp/4)&7;Z c=0;c<=K;c++){LP[c]=lp;if(mb[c]>NO){Xf w7=wn-mb[c];Zy E2{E k;S r;}e[K2 R m=0;Hg*nz=(Uw)nt;if(mk[c]>w7)H0+nz[i]I z=m6(W0(y>L w7,-1e25f)));z;z&=z-1 J r=Up(z);e[m++]={y[r],i*8+r};Q9 m>24)sort(e,e+m,[](H E2&a,H E2&b){U a.k>b.k;});Yw Z a=1;a<m;a++){E2 x=e[a]R b=a Zg;b&&e[b-1].k<x.k;b--)e[b]=e[b-1];e[b]=x;}Ql<m;a+=8,lp+=24)Jr{Yh u=a+i<m;lp[i]=u?e[a+i].k:NO;lp[8+i]=u?Oc[e[a+i].r]:0;((S*)lp)[16+i]=u?e[a+i].r:0;}}Jr lp[i]=NO,lp[8+i]=0,((S*)lp)[16+i]=0;lp+=24 B n*20<zt){q6=60;Y0}p4 V7;T E os[1024];T D oi[1024]V4 q=xx/2;q<n;q+=xx Q z3[q]<=NO Wc m=fe(q,wn,os,oi);Z8<m;Xv p4.Z3 os Qe;}for(Zm q=xx/2;q<mq Y7;q+=xx)if(mq[q].sc>wn)p4.Z3 mq[q].sc);Zm rk=zt/xx;if(p4
Y7>rk+1){Qo+rk,Vx;f8=p4[rk];q6=L 4.,1.3*(Kb-f8)+1);Y0}if(wn<=-1e19f){q6=60;Y0}}H Zm sm=2*Zm(zt)+64*(K+16)+1024;if(cs Y7<sm)cs.Xa(sm),ci.Xa(sm);Zm nc=0;M yr=[&]Ww to){p4.Xo cs.Zv,cs.Zv+nc);Qo+to,Vx;f8=p4[to];Zm m=0 V4 c=0;c<nc;c++){cs[m]=cs[c];ci[m]=ci[c];m+=cs[c]>f8;}nc=m;}Qm<n;q++Q z3[q]>NO)nc+=fe(q,f8,&cs[nc],&ci[nc]Jg J9);}Hp&x:mq)if(x.sc>f8){cs[nc]=x.sc;ci[nc++]=x.id;if(J9)B nc>1.25*zt+64)yr(zt);ey+=nc X!nc){qj=-1;U Qu lg=8;Vg(1u<<lg)<nc*2)lg++;eu.Xo 1u<<lg,0);nx.Xa(nc);hk.Xa(nc);sk.Xa(nc);D m=0;Xf t9=e0;E mx=NO V4 c=0;c<nc;c++){H D id=ci[c],r=id&511;Kt[id>>9];Yp j=ag[r]X pc[r]){Zn z Yv Xh)z|=pm[r][Jv z)O}Qb>&t=nx[m]I Xh)t.b[w]=(s.b[w]|(r>>6==D(w)?1ull<<(r&63):0))&~qL[w];T H Zn mu_[8]={0x9E3779B97F4A7C15ull,0xC2B2AE3D27D4EB4Full,0x165667B19E3779F9ull,Jx,0xA0761D6478BD642Full,0xE7037ED1A0B428DBull,0x8EBC6AF09C88C6E3ull,0x589965CC75374CC3ull};Zn h=r*0xFF51AFD7ED558CCDull;Z Xh)h+=t.b[w]*mu_[w]^h>>29;h^=h>>32;h*=Jx;D x=h>>(64-lg),tg=h&255;Xf v=s.v+LS[s.zo*LK+r]-cc*Jb*s.cz-t9;S at=-1 Zg;eu[x];x=(x+1)&((1u<<lg)-1)Q(eu[x]&255)!=tg)O D i=(eu[x]>>8)-1;H Qb>&o=nx[i];Yh e=o.zo==S(r)I Xh)e&=o.b[w]==t.b[w]X e){at=i;Y0 Q9 at>=0){sj++X v>nx[at].v)nx[at].v=v,sk[at]=cs[c],hk[at]=(id>>9)<<9|j,mx=L mx,v);O}t.v=v;t.cz=s.cz+qR[j];t.qf=s.qf-Jb;t.zo=r;hk[m]=(id>>9)<<9|j;sk[m]=cs[c];mx=L mx,v);eu[x]=++m<<8|tg B!m){qj=-1;U;}xg=.7*xg+.3*V.75,1-Y(m)/nc)X m>1.1*qS+64){p4.Xo sk.Zv,sk.Zv+m);Qo+qS,Vx;E c=p4[qS];D o=0 Zg D Zp<m;Xv if(sk[i]>c)nx[o]=nx[i],hk[o++]=hk[i];m=o;}bg+=m;nx.Xa(m);uv[k].Xo hk.Zv,hk.Zv+m);e0=mx;z5.Ui(nx)I j:G.kn[k])if(ca[G.Uh==j)ca[G.Hz c=G.Zt;ca[c]=j;ba(LS+c*LK,L1[j],ag,K)B bj[k]Wa a=Z4;bi<WN>(G,k,z5);a=Z4-a;ds+=a;rs+=a;rw+=N-k-1;}}cu<WN>(z5);}Kp>Zz bi(xu&G,Ji,Zl<Qb>>&z5){Yp K=G.K;K0.mu,Ts=G.qN[X8;Xf*K1,*be=G.be+k*G.KS;T E dl Xj R e5 Xj Y3(e5,512,-1)U3 if(Qf<=k&&Jo>k)e5[G.Uh=j;Z Vv++)dl[r]=e5[r]<0?0:ln[r]-ly[r]+ew*E(G.xy*(G.t8[e5[r]]+G.rg[e5[r]]));Ux sc(z5 Y7);E Kb=NO Qm<z5 Y7;q++Jk&s=z5[q];E x=s.v-cc*(s.cz-Ts)*s.qf+wbe*log(be[s.zo]+1e-30f)I e=Hb=s.b[e];b;b&=b-1)x+=dl[e*64+V2(b)];sc[q]=x;Kb=L Kb,x)J0 rn=0;T E fk Xj;Us(fk,0,Y1 fk);Us(G.vk,0,Y1 G.vk);G.t0=0 Qm<z5 Y7;q++Wa w=kg*(sc[q]-Kb)X w<-12)O w=exp(w)Kd&s=z5[q];rn+=w;G.vk[s.zo]+=w;G.t0+=w*s.cz;Z e=Hb=s.b[e];b;b&=b-1)fk[e*64+V2(b)]+=w;}Z Vv++)G.vk[r]/=rn;G.t0/=rn Y3(G.zt,N,1.)U3 if(Jo<=k)G.Ko=0;Xu Qf<=k)G.Ko=L 0.,1-fk[G.Uh/rn);G.k0=k;G.nh=Ws dt=G.t0-G.qN[X8 I m=Vk;m<=N;m++)G.qN[m]+=dt*Y(N-m)/(N-k-1.);G.dk(RR,RS,RT,kl);v5(G,Vk);}Kp>Zz cu(Zl<Qb>>&z5){Yg>id(z5 Y7)V4 Zp<id Y7;Xv id[i]=i;S kp=min<S>(id Y7,60);X1(id.Zv,id.Zv+kp-1,id.V5,[&]Yj{U z5[a].v>z5[b].v;});qj=vl=-1;Z q=0;q<kp;q++){Yg>r(N);D c=id[q]I k=N;k--;){D x=uv[k][c];r[k]=x&511;c=x>>9 J0 g=0,e=0,t=0,co=jj;Z Z5{Jj)g+=sv(r[k-1],r[k]),e+=rv(r[k-1],r[k]);co+=t*xs[r[k]];t+=qR[r[k]]J0 f=(j6+g)/(j6+100.*(Ua))*100*exp(-co*qv-Hj*e)X f>vl)vl=f,jc=r,dn=g;if(co<=qQ&&f>qj)qj=f,dq=r;}}Zz go(xu&G,S qS){G.K<=128?ng<2>(G,qS):G.K<=256?ng<4>(G,qS):ng<8>(G,qS);}};Xc KMX=.3;T xu gd;T si bm;Ke e6(qc&z5,Y jm Wa e7=wz;wz=0;Yg>p(N);Y2)p[i]=i;sort(p.Zv,p.V5,[](S a,S b J x=lo[a]+hi[a],y=lo[b]+hi[b]U2 x<y||(x==y&&a<b);});gd.qx(1/(j6+88.*(Ua))Jg gd.K>(gd.pr.Xd?KMX+.2:KMX)*N Q!gd.pr.Xd||N<99)W jm*=.5;e7=.35;}bm.xv();gd.fa(p.Ve)C Kb=-1;Ht<6;z4++Q z4){gd.fa(bm.jc.Ve);gd.k0=-1 Y3(gd.zt,N,1.);gd.bd(1/(j6+bm.dn));}gd.bc(20);gd.dk(z4?3:6,12,8,.6);bm.jm=z4?jm:0;Z w=z4?30000:100;;w*=10){bm.go(gd,w)X!bm.jc.Xd||
w>3000)Y0}if(bm.jc.Xd)Y0 if(bm.qj>Kb){Kb=bm.qj;z5.xv(bm.dq);qp(z5)B(z4&&Kb>0)||Z4>jm)Y0 if(bm.qj<0)gd.mu*=1.5;}bm.uv V7 X Kb>0)wz=e7;U Kb>0;}Xb ys(qc&z5,Uu){Zl<ll>wl(N*N),qx(N)Kc Xw)qx[v]+=wl[u*N+v]=L 0LL,qR[v]*xs[u]-qR[u]*xs[v])Zg Y qf:{1.,4.,.3,12.,2.,.75,.1,30.,1.5,6.,.5,1000.}Jk xg=qx;M p=js(Yq a,Qh(a<0?0:c4(a,v)/j8)-qf*xg[v]/qQ+.04*zb.sn()/N;},Yq u){Xw)xg[v]-=wl[u*N+v];}Jg za(p)){qc s;s.xv(p)X Uv<=qQ&&(z5.q5>qQ||s.qD()>z5.qD()))z5=s;}}}LX T Yg>kh;S main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;X3 TL=atof(envs("ROUTE_TL","4.75"));RNG zb(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);fl();N Wt;L0=ze();qQ=ze();Qv.Kr;qR.Kr;xs.Kr;dx.Kr;j6=0;Y2){Qv[i]=w1();qR[i]=ze();xs[i]=ze();dx[i]=ze();j6+=Qv[i];jj+=xs[i]*L0+qR[i]*dx[i];}SR.Xo(Zm)N*N,0)Ka=V vr(),100000u)Ka|=V vr(),1000u)<<17;S qP Wt;z7.Xo N,{});ji.Xo N,{})I e=0;e<qP;e++U9 Wt-1,v Wt-1;z7[u].Z3 v);ji[v].Z3 u);}lo.Kr;hi.Kr;Y2){lo[i]Wt-1;hi[i]Wt-1;}{Yg>xe(N),m7(N);kh.Kr;Y2)kh[i]=i;Jw{U jk(a)>jk(b);});Y2)xe[kh[i]]=V hi[kh[i]],L lo[kh[i]],i))*512+i;Jw{U xe[a]<xe[b];});Y2)m7[kh[i]]=i;M o=qR,p=xs;M l=lo,h=hi;M a=z7,b=ji;M q=SR;Y2 U9=kh[i];qR[i]=o[u];xs[i]=p[u];lo[i]=l[u];hi[i]=h[u];z7[i]=a[u];ji[i]=b[u]I&x:z7[i])x=m7[x]I&x:ji[i])x=m7[x]U3 SR[Ww)i*N+j]=q[Ww)u*N+kh[j]];}}qA=j6+100.0*(Ua);qv=Uo/Q5)qQ;j7();Y2)yu[i]={S(qR Qe,Qt}C wo Yv a=0;a<N;a++Wa m Yv b=0;b<N;b++)m=L m,sv(K3);wo+=m;}j8=L Uo,j6+0.7*wo);c5=.15;u5();jl(Uo/j8);zw();Yg>c2=kz([](S,Qh jk(v);}Jg c2.Xd||!za(c2)){Zl<Wr>nf(N,0);c2 V7;fm(nf,0,&c2)B!za(c2))U 1;qc z5;z5.xv(c2);qp(z5)X N>=2 Q N>=12&&!e6(z5,TL*.5)){ys(z5,zb);qp(z5)Zg;z5.q5>qQ&&Z4<TL*.9;){qc a=z5;uj(a,zb,V TL*.96,Z4+TL*.065)Jg a.q5<z5.q5)z5=a;}}{S vm=0;Ud)vm+=hi[i]-lo[i];zv.x4=vm>.26*N*N&&qP<2*N;Y vf=N>=150&&vm>.22*N*N&&qP<3*N?.95:.95;ch(z5,zb,TL*(N<50?.962:vf),.7);z5=W2?z5:xp;if(N>=50&&!W2 Wa tm=Z4 X fi.n)fi.us(z5,V TL*.985,tm+TL*0.05));}}qc s=W2?z5:xp;t6(s,TL*0.994)X!W2&&Z4<TL){s=xp;t6(s,TL);}}Ut&kn=(!W2&&za(xp.p)&&xz(xp.p)<=qQ)?xp.p:z5.p;string er;Z Z5{er+=to_string(kh[kn[xd?Ua-k:k]]+1);er+=Vk<N?' ':'\n';}fputs(er.c_str(),stdout)U2 0;}
