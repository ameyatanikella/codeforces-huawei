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
AI VI qu(const void*p_,VI i_){return(VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},4);}AI VI f0(const void*p_,VI i_){return(VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},2)<<16>>16;}AI unsigned m7(VI x_){return __builtin_ia32_movmskps256((VF)x_);}AI bool ni(VH x_){return __builtin_ia32_ptestz256((VL)x_,(VL)x_);}AI void ftz(){__builtin_ia32_ldmxcsr(0x9fc0);}
#else
AI VI qu(const void*p_,VI i_){VI r_;for(int l_=0;l_<8;l_++)r_[l_]=((const int*)p_)[i_[l_]];return r_;}AI VI f0(const void*p_,VI i_){VI r_;for(int l_=0;l_<8;l_++)r_[l_]=((const int16_t*)p_)[i_[l_]];return r_;}AI unsigned m7(VI x_){unsigned r_=0;for(int l_=0;l_<8;l_++)r_|=unsigned(x_[l_]<0)<<l_;return r_;}AI bool ni(VH x_){VL y_=(VL)x_;return!(y_[0]|y_[1]|y_[2]|y_[3]);}AI void ftz(){}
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
#define Z7 R Zp
#define Z8 qc&s,H qx&m
#define W U Zo
#define J ){S
#define Yb S a=m.a,b=m.b,c
#define V ;R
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
#define Yn R k
#define Yo H qx&m
#define Yp H S
#define Yq [&](S
#define Yr __builtin_convertvector
#define Ys alignas(32
#define Q ){if(
#define Yu =0;R
#define Yv s.q8
#define Yw else
#define Yx 524287)
#define Yy while(IN[IP]>='0'&&IN[IP]<=
#define Yz a=m.a,b=m.b,c
#define Y0 break;
#define Y1 sizeof
#define Y2 Z7<N;i++
#define Y3 ;fill_n
#define Y4 T Z2
#define I min(
#define Z ;S
#define Y7 .size()
#define Y8 empty()
#define B ;}if(
#define L max(
#define Xb resize
#define Xc T Zz
#define Xd T Y
#define Xe T S
#define Xf H E
#define Xg constexpr
#define Xh w=0;w<WN;w++
#define Xi ;}T
#define Xj [512]
#define Xk F[k]
#define Xl Z7<n;i++
#define Xm 131071)
#define Xn .001*s.qm
#define Xo assign(
#define Xp int16_t
#define Xq second
#define Xr i++)
#define Xs s,m)
#define Xt >>19)*.000002
#define Xu clamp(
#define Xv Yw if(
#define Xw Z7<N;
#define Xx R v=0;v<N;v++
#define Xy >>17)
#define Xz copy_n
#define X0 s.at
#define C ;Y
#define X2 nth_element
#define X3 short
#define X4 H Y
#define X5 Yv[v]
#define X6 m.c
#define X7 &65535
#define X8 qh.qn
#define X9 k+1]
#define Va x=F[a],y=F
#define Vb m.a
#define Vc Y1(S)
#define Vd Y zx,Y qf,Y
#define Ve *s.qm-0.002*rv
#define Vf data()
#define Vg (IN[IP++]-'0')
#define Vh while(
#define Vi s.zp
#define Vj F[i]
#define Vk Y qf,Y qa
#define Vl k+1
#define Vm u][v]
#define Vn (S)
#define Vo template
#define Vp Z6,Yo
#define Vq zb.ql
#define Vr r.ql
#define Vs IN[IP]==
#define Vt i][j]
#define Vu Yq i,S j
#define Vv qh.qs[u]
#define Vw r=0;r<K;r
#define Vx )V a=0;a<N;
#define Vy p4.end(),greater<E>())
#define Vz zb.qs()
#define V0 m.z8
#define V1 ;k++)
#define V2 R j:kn[k]
#define V3 __builtin_ctzll
#define V4 Y4 Yh
#define V5 Zg Zm
#define V6 end()
#define V7 *Yl(m
#define V8 .clear()
#define V9 m.b
#define Ua R j
#define Ub >>32)
#define Uc N-1
#define Ud m.dC
#define Ue qb::qt
#define Uf V k=0;k
#define Ug v=0;v<N;++v
#define Uh {0,1,2,3,4,5,6
#define Ui Zt]
#define Uj swap
#define Uk X6+1
#define Ul p[k]
#define Um j:in[k]
#define Un Gi+=m.v7;s.Ei+=m.v8
#define Uo 1.0
#define Up __builtin_ctz
#define Uq s.q5+=Ud;s.Un;s.k2(
#define Ur )O Y
#define Us memset
#define Ut H Yg>
#define Uu RNG&zb
#define Uv s.q5
#define Uw H VF*
#define Ux Zl<E>
#define Uy Yn=a;k
#define Uz k*KS),
#define U0 qf,qa,q6-1)){kk.wb
#define U1 qp(s);
#define U2 ;U
#define U3 V Zr
#define U4 ){Y
#define U5 S((
#define U6 hi[v]
#define U7 v:z7[u]
#define U8 lo[v]
#define U9 zf(0,Uc)
#define Wa J u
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
#define Wq H Zj qP=0x1FFFFu;m.v7=U5 n1&qP
#define Wr char
#define Ws 0;Y
#define Wt =Vn ze()
#define Wu v9[x]+vn[y]
#define Wv Yj{U(a<0||b<0)
#define Ww (Zm
#define Wx -Yi
#define Wy ;}Zz
#define Wz ;}Yw
#define W0 (VI)
#define W1 Ye,qb&w
#define W2 xq.p.Y8
#define W3 first
#define W4 R Z0
#define W5 -Ym
#define W6 ;memmove
#define W7 >>16
#define W8 (Zj)
#define W9 qz&&qe
#define Qa Ys)E
#define Qb St<WN
#define Qc lo[u]
#define Qd Yv[u]
#define Qe [i])
#define Qf lo[j]
#define Qg xn[j]
#define Qh Yn=0;k
#define Qi S v){U
#define Qj Ua=0;j
#define Qk x5(s,m
#define Ql F[i-1]
#define Qm R t=0;t
#define Qn R a=0;a
#define Qo V5 q=0;q
#define Qp J p1=Vb,p2=X6
#define Qq X2(p4.Zv,p4.Zv
#define Qr J Yz=m.j,d=Uk
#define Qs Y)Gi*0.001;qH=(Y)Ei*0.001
#define Qt Xy)-U5 o1 Xy+(o2 Xy+(o3 Xy
#define Qu v8+=U5 t Xy+(z Xy)-U5 l Xy
#define Qw S(xn Qe,Xp(lo Qe,Xp(hi Qe
#define Qx ;}S
#define Qy (Vl)*G.KS]
#define Qz L 0.,ps.xe-tn)-tl-1.e-12
#define Q0 m.v8
#define Q1 .001+38*I.01
#define Q2 ]X v<0)W
#define Q3 Z6,RNG&r,qx&m
#define Q4 Vu Q i<0||j==N)U 0.;S
#define Q5 1e-12
#define Q6 )X
#define Q7 Y4 Y
#define Q8 (Y
#define Q9 P P
#define Ja Xg S
#define Jb H{U
#define Jc }}if(
#define Jd u,v)
#define Je 2*i+1],VI
#define Jf );Q0=U5 n1 Xy+(n2 Xy+(n3
#define Jg X t>q2)Y0 Y q0=(t-qw)
#define Jh zn>=0?zn:vw[Vz&4095]/zx
#define Ji 1ULL<<
#define Jj S k
#define Jk if(k
#define Jl ){M
#define Jm 0;S
#define Jn I 1.,
#define Jo w.q1
#define Jp hi[j]
#define Jq Vb=a;V9
#define Jr Z7<8;Xr
#define Js Wk*p;v
#define Jt y==x||y==x+1
#define Ju Z7<K/8;Xr{VF
#define Jv w]&~s.b[w]X
#define Jw ++z4){Xw++i U4 qj=-1e6
#define Jx sort(kh.Zv,kh.V6,[&]Yj
#define Jy 0xD6E8FEB86659FD93ull
#define Jz ==0
#define J0 ++J
#define J1 ;}Y
#define J2 ;H Yh
#define J3 +=8){VF
#define J4 s.zf(Vb,X6);
#define J5 SR[Ww)a*N+b]
#define J6 qx m X!pe(We)Ur d=Qk
#define J7 O if(!xp(Xs)O zu(Xs
#define J8 Vp J Yz=X6,d7=b-a,d8
#define J9 v7+=U5 t&Xm+(z&Xm)-U5
#define Ka nc>2*Zm(zt)+256)ys(zt
#define Kb V5 Zp<Ww)N*N;Xr SR[i]
#define Kc top
#define Kd V Z0
#define Ke ;M
#define Kf T Yh
#define Kg Y4 Zz
#define Kh Vo<class
#define Ki F[c
#define Kj qf*qv
#define Kk 32);
#define Kl ra[Ui
#define Km ca[Ui
#define Kn xu::qH
#define Ko 1]:N
#define Kp zt[j]
#define Kq Vo<S WN
#define Kr )v->reserve
#define Ks Xb(N)
#define Kt gd.pr.Y8
#define Ku ui+(b-a)
#define Kv H Qb>&s=z5
#define Kw w=0;w<qS;w++
#define Kx a=0,b=0,c=0
#define Ky 56&15)<pd&&na)u=x4[(
#define Kz &](VI q)AL{VI x=qu(qK
#define K0 Q4 x=Vj,y=F[j];D q
#define K1 U2(Wu-(q&Yx*Xn+(q Xt
#define K2 Xf cc=G.xy*qv/G.ke*G
#define K3 ly=&e0[Qy,*ln=&rn[Qy
#define K4 520]
#define K5 a,b)
#define K6 &&X8>=4
#define K7 Kk a=se(a)*E(occ);Zw
#define K8 i,j)
#define K9 (q7&8191)Jz
#define Ha if(Km==j)Km=qH,ri(Zt
#define Hb 0;e<WN;e++)for(Zn b
#define Hc U5 o1&qP)+(o2&qP)+(o3
#define Hd W V0=2;Jq=b;X6=d-1
#define He J9 l&Xm+(h&Xm);m.Qu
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
#define Ht R z4=0;z4
#define Hu Z6,Uu,qx&m
#define Hv A=Yl(al+Uz
#define Hw *qv,-0.5*zi,2.0*zi
#define Hx i=Uc;i>=0;i--Wa=p5
#define Hy if(Kl==j)Kl=qH,Us(qP
#define Hz Ui=Kn;Ua:G.in[k]J
#define H0 Z7<n8;Xr{VF y=l[i]
#define H1 [i]-v9[j]:qo[Vt-vn
#define H2 ;Zj l=sr(x,v),h=sr
#define H3 E(sv(K8)+d*E(rv(K8
#define H4 sr(y,v);m.He+(h Xy
#define H5 s);zw();ml(qe);zq(
Zy RNG{Zn s;explicit RNG(Zn x):s(x?x:88172645463325252ULL){}Zn qs(){s^=s<<13;s^=s>>7;s^=s<<17;U s J1 so(){U(qs()>>11)*(Uo/9007199254740992.0)Qx ql(S n){U Vn(((qs()Ub*(Zn)W8 n)Ub;}};T H Wr*envs(H Wr*k,H Wr*d){H Wr*v=getenv(k)U2 v?v:d Xi Zl<Wr>IN;T Zm IP=0;Xc fm(){IN.Xb(1<<22);Zm j5=0 Zg;;Q j5==IN Y7)IN.Xb(IN Y7*2);Zm r=fread(IN.Vf+j5,1,IN Y7-j5,stdin)X r==0)Y0 j5+=r;}IN.Xb(j5);IN.Z3 0);}Xc u0(){Vh IN[IP]&&(Vs' '||Vs'\n'||Vs'\r'||Vs'\t'||Vs'\v'||Vs'\f'))IP++Xi ll ze(){u0();ll Wg+Vg;U v Xi Zj vr(){u0();Zj Wg+W8 Vg;v*=1000;if(Vs'.'){IP++;Zj zi=100;Yy'9'){v+=zi*W8 Vg;zi/=10;}}U v;}Xd w2(){u0()C Wg+Vg X Vs'.'){IP++C f=0.1;Yy'9'){v+=Vg*f;f*=0.1;}}U v;}Xe N;T ll L0,qQ;T Zl<Y>Qv;T Zl<ll>qR,xn,dz;T Zl<Zj>SR;T Zl<Yg>>z7,ji;T Yg>lo,hi;Xd j6,qA;Y4 Zj sr Wv?0u:J5;}Q7 sv Wv?Hh:Q8)(J5&0x1FFFFu)*0.001;}Q7 rv Wv?Hh:Q8)(J5 Xy*0.001;}Q7 wq(Y G){U qA==0?Hh:log(L j6+G,Q5));}Xd qv=Uo;Q7 wr(Y G,Y qm,Y dG Q qA==0)U Hh;if(qm>Uo||j6+G+dG<Uo)U wq(G+dG)-wq(G)C x=dG*qm;if(x>=0.05||x<=-0.05)U wq(G+dG)-wq(G)U2 x*(Uo-x*(0.5-x*(Uo/3.0-x*0.25)));}Q7 u1(Y z U4 zc=z>-20.0?z:-20.0;zc=zc<Hh?zc:Hh;int32_t w3=(int32_t)(12102203.0f*(E)zc+1064986823.0f);E r;Zw&r,&w3,Y1 r)C v=z>-20.0?Q8)r:Hh;U z>=Hh?Uo:v Xi Yh xd;T ll jj;T ll xz(Ut&p){ll sp=0,c=jj;R a:p){c+=xn[a]*sp;sp+=qR[a];}U c;}Xc yu(Ut&p,ll&Gi,ll&Ei){Gi=Ei=0;Yn=0;Vl<N V1{Zj v=SR[Ww)Ul*N+p[X9];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Xc d3(Ut&p,Y&G,Y&qH){ll Gi,Ei;yu(p,Gi,Ei);G=(Qs;}Xd d4(Ut&p U4 G,qH;d3(p,G,qH)U2 wq(G)-Q8)xz(p)/Q8)qQ-0.002*qH Xi Yh za(Ut&p Q(S)p Y7!=N)W Yg>q8(N,-1)V Z5{if(Ul<0||Ul>=N||q8[Ul]!=-1)W q8[Ul]=k;}W4{if(q8[u]<Qc||q8[u]>Wd)W R U7)if(q8[u]>=q8[v])W}Yd}Zy rp{S o,p;Xp e,l;};T rp yv P;T Yg>p5;Xe kt=0;T Zl<Zn>ku,km;V4 w4 Yj{U(ku[Ww)a*kt+(b>>6)]>>(b&63))&1ULL;}V4 w5 Yj{H Zn*da=&km[Ww)a*kt],*ab=&ku[Ww)b*kt]V w=0;w<kt;++w)if(da[w]&ab[w])Yd W}V4 p6 Yj{U a!=b&&!w4(K5&&L lo[a]+1,lo[b])<=I hi[a]+1,hi[b])&&!w5(K5;}CW Xc j7(){Yg>kv(N,0)Kd R U7)kv[v]++;p5 V8;Yg>st;W4 if(!kv[u])st.Z3 u);Vh!st.Y8 Wa=st.back();st.pop_back();p5.Z3 u)V U7)if(--kv[v]Jz)st.Z3 v)Qx qS=(N+63)/64;kt=qS;Zl<Zn>w6(Ww)N*qS,0),c5(Ww)N*qS,0)V Hx[i]V U7){w6[Ww)u*qS+v/64]|=Ji(v%64)V Kw)w6[Ww)u*qS+w]|=w6[Ww)v*qS+w];}}Y2 J v=p5[i]V u:ji[v]){c5[Ww)v*qS+u/64]|=Ji(u%64)V Kw)c5[Ww)v*qS+w]|=c5[Ww)u*qS+w];}}ku=c5;km=w6;M yw=[&](H Zl<Zn>&bs,Hl){Yg>kn;R Kw){Zn x=bs[Ww)u*qS+w];Vh x J b=V3(x);kn.Z3 w*64+b);x&=x-1;}}U kn;}V round=0;round<4;round++){Yh jr=Zo R Hx[i];Yg>d=yw(w6,u)X d.Y8)O Yg>hs;R v:d)hs.Z3 U6);sort(hs.Zv,hs.V6)Z qj=Wd V5 k=0;k<hs Y7 V1 qj=I qj,hs[k]-Vn(Vl)Q6 qj<Wd){Wd=qj;jr=Hi;}}Y2 J v=p5[i];Yg>a=yw(c5,v)X a.Y8)O Yg>ls;R u:a)ls.Z3 Qc);sort(ls.rbegin(),ls.rend())Z qj=U8 V5 k=0;k<ls Y7 V1 qj=L qj,ls[k]+Vn(Vl)Q6 qj>U8){U8=qj;jr=Hi;Jc!jr)Y0}}Kf fn(H Zl<Wr>&kw,S qw,Yg>*kn=nullptr){Yg>kv(N,0)Kd if(!kw[u])R U7)kv[v]++;Zl<Yg>>u2(N+1);priority_queue<Hr>,Zl<Hr>>,greater<Hr>>>p7;M yx=Yq v,Jj Q U8<=k)p7.push({U6,v});Yw u2[U8].Z3 v);}Kd if(!kw[u]&&kv[u]Jz)yx(u,qw)V k=qw;k<N V1{R v:u2[k])p7.push({U6,v});u2[k]V8 X p7.Y8)W M[h,v]=p7.Kc();p7.pop(Q6 h<k)W if(kn)kn->Z3 v)V w:z7[v])if(--kv[w]Jz)yx(w,Vl);}Yd}Kh w7,class d5>T Yg>js(w7 kx,d5 d6){Yg>ky(N),bl(N),vs;Zl<Wr>kw(N)V Ug){ky[v]=ji[v]Y7;++bl[U6];}Qh<N;++k J qn=0,w8=k Zg;w8<N;++w8){qn+=bl[w8]X qn>=w8-Vl)Y0}S qj=-1,zo=k?vs.back():-1;Y zm=Yk V Ug Q kw[v]||ky[v]||U8>k||U6>w8||U6<k Ur x=kx(zo,v)X x>zm){qj=v;zm=x;Jc qj<0)U{};vs.Z3 qj);kw[qj]=1;
--bl[hi[qj]]V v:z7[qj])--ky[v];d6(qj);}U vs Xi Yg>kz(H function<Y(S,S)>&kx){U js(kx,[]Vn{})Xi Yg>v6(Ut&fo){Yg>p8(N)V Z5 p8[fo[k]]=k;U kz(Yq,Qi-Q8)p8[v];});}Xd j8=Uo;Q7 c6 Yj{U sv(K5-0.002*j8*rv(K5;}Xd jk(Qi qR[v]Jz?1e18:Q8)xn[v]/Q8)qR[v];}HX T Zj qd Q9;Zy rq{S v;rq(ll x=0):v(S(x)){}operator ll()Jb v;}Hn qc{Yg>p,q8;rq PO[K4,PP[K4;Zj zp Xj={};ll q5=0,Gi=0,Ei=Ws G=0,qH=0,qm=Uo;Zz k2(){G=(Qs;qm=(j6+G>=Uo)?(Uo/(j6+G)):2.0 Wy xv(Ut&rt){p=rt;q8.Xo N,0);U9;q5=xz(p);yu(p,Gi,Ei);k2()Wy zf(S a,S c){Uy<=c V1{q8[Ul]=k;PO[X9=PO[k]+qR[Ul];PP[X9=PP[k]+xn[Ul];}Yn=L a-1,0);k<=c V1 u3(k)Wy u3(Jj Wa=Ul;zp[u]=Vl<N?qd[u][p[X9]:0 J1 qD()Jb wq(G)-Q8)q5*qv-0.002*qH Qx at(Jj)Jb(k<0||k>=N)?-1:Ul;}Hn qx{S z8=0,Kx,v7=0,v8=0,j=0;ll dC=0;};Kg xo(Z6,qx&m J Yz=X6;S pa=X0(a-1),x1=Ho],xb=F[b-1],y1=F[b],yc=Ki],nc=X0(c+1);Zj o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc);Wq)+(n2&qP)+(n3&qP))-Hc&qP)Jf Qt);ll OA=Wo,PA=Wp,OB=Yi[c+1]Wx[b],PB=Ym[c+1]W5[b];Ud=OB*PA-OA*PB;}V4 qk(J8=c-b+1;if(d7<=d8){Uy<b V1 R y:z7[Xk]J q=Yv[y]X q>=b&&q<=c)W}}Yw{Yn=b;k<=c V1 R x:ji[Xk]J q=Yv[x]X q>=a&&q<b)W}}Yd}V4 vo(J8=c-b+1;Uy<b V1 Jk+d8>hi[Xk])W Yn=b;k<=c V1 Jk-d7<lo[Xk])W U qk(Xs;}Kg u4(Z8 J*p=F.Vf+Vb,x=V9-Vb,y=Uk-V9,t P X x<y){Zw t,p,Vc*x)W6(p,p+x,Vc*y);Zw p+y,t,Vc*x)Wz{Zw t,p+x,Vc*y)W6(p+y,p,Vc*x);Zw p,t,Vc*y);}J4}Kg vt(Z6,qx&m Qp;S Wh],a=X0(p1-1),b=F[p1+1],c=F[p2-1],d=X0(p2+1);Zj o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d);Wq)+(n2&qP)+(n3&qP)+(n4&qP))-Hc&qP)+(o4&qP)Jf Xy+(n4 Qt+(o4 Xy);ll OM=Yi[p2]Wx[p1+1],PM=Ym[p2]W5[p1+1];Ud=(qR[y]-qR[x])*PM+qR[y]*xn[x]+OM*xn[x]-qR[x]*xn[y]-OM*xn[y];}V4 x0(Vp Qp,Wh]V z:z7[x]J q=Yv[z]X q>p1&&q<=p2)W}R z:ji[y]J q=Yv[z]X q>=p1&&q<p2)W}Yd}V4 jt(Vp Qp,Wh]X hi[x]<p2||lo[y]>p1)W U x0(Xs;}Kg wt(Z8){Uj(F[Vb],F[X6]);J4}Y4 S p9(Uu Q N<=1)U 1;Zn r=Vz;Zj ru=W8(r Ub,rx=W8 r;S lim=(rx<3435973837u)?I Uc,12):(Uc)U2 1+Vn(((Zn)ru*W8 lim)Ub Xi Zl<Yg>>q9;T Yg>ua,ki;Xd v9 P,vn P,qo Q9,je,u5,k3;Xe q6;Xd bn Q9,c7;T ll d9 Q9;Xe nb P,w9 P;Xc u6(){W4{S l=0,n=0;ll a P;Xx)if(u!=v Q w4(Jd||U6<=Qc)++l;Xv!w4(v,u)&&U8<Wd)a[n++]=qR[v]*xn[u]-qR[u]*xn[v];}sort(a,a+n);ll*p=d9[u];p[l]=0;Qh<n;++k)p[l+X9=p[l+k]+a[k]Z x=nb[u]=L l,Qc),y=w9[u]=I l+n,Wd);ll z3=*min_element(p+x,p+y+1)V k=x;k<=y V1 Ul-=z3;}W4 Xx J l=L nb[u],nb[v]-1),r=I w9[u],w9[v]-1)X l>r){bn[Vm=1e5;O}M f=Yq k){U d9[u][k]+d9[v][X9;};Vh l<r J m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Yw r=m;}bn[Vm=qv*f(l);}}Xc jl(Y t){je=.72;u5=.55;k3=.48;q6=4;R u=0;u<N;++u)R Ug)qo[Vm=p6(Jd?sv(Jd*t-Hj*rv(Jd-c7*bn[Vm:-1e9;Ht<q6;Jw,Xq=qj;R Z1++j U4 q=z4%2?qo[j]H1[j]X q>qj)Xq=qj,qj=q;Xv q>Xq)Xq=q B qj<-10)qj=0;if(Xq<-10)Xq=qj;Y&x=z4%2?vn[i]:v9[i];x=.55*x+.45*(u5*Xq+(1-u5)*qj);}}}Xc ju(Z6){Ht<2;Jw;R Z1++j Q Yv[z4%2?i:j]==1+Yv[z4%2?j:i]Ur q=z4%2?qo[j]H1[j];qj=L q,qj)B qj<-10 Ur&x=z4%2?vn[i]:v9[i];x=(x+qj)*.5;}}}Xc zw(){q9.Xo N,{}Vx++a Jl&jd=q9[a]V b=0;b<N;++b)if(p6(K5)jd.Z3 b)Z qn=I 24,S(jd Y7));partial_sort(jd.Zv,jd.Zv+qn,jd.V6,Yq x,S y){U qo[a][x]-je*vn[x]>qo[a][y]-je*vn[y];});jd.Xb(qn);}ua.Xo(Zm)N*24,0);ki.Xo N,0 Vx++a){ki[a]=Vn q9[a]Y7;Hk(q9[a].Zv,q9[a].V6,ua.Zv+Ww)a*24);}}Zy ub{S qs P[16];D Wr c8 P[16][16],ja P[16];Zz vu(){Y2)Qj<qn;j J0 n=0;Qh<qn V1 if(qs[i][k]>=0&&qs[i][k]!=qs[Vt)c8[Vt[n++]=k;ja[Vt=n;}}S uc(S i,S j,D ud J n=ja[Vt;U n?c8[Vt[(ud*n)>>8]:j Qx qn=0,qg=Ws ko[16]{};Zz nd(Z6,Y k4 Q qn==16 J bo=
0,ne=-1,mc=Jm ry[16]{}Uf<Uc;++k Jl jd=qs[Xk]V j=0;j<16;j++)ry[j]+=jd[j]==F[X9;}Z7<16;i++Q ry[i]>ne)ne=ry[i],bo=i;if(ko[i]<ko[mc])mc=i;}qg=ne*10>=N*9?bo:mc;if(k4<ko[qg])U;}ko[qg]=k4;Xw++i)qs[Vj][qg]=X0(i+1);qg=(qg+1)&15;qn=I qn+1,16);vu();}};T ub qh;Xe zg P,zl P;Xe ue P,x4 P,na;Xe c9,pd;Xd ga,yy;Xc j9(Z6,Uu Q N<4)U;Xd ev P,md P;Z7+1<N;++i J a=Vj,b=F[i+1];ev[i]=sv(K5 Ve(K5 Z me Yu j=0;j<X8;j++)me+=qh.qs[a][j]==b;ue[a]=me;ev[i]+=ga*(.001+40*s.qm)*me/16.;md[i]=ev[i];}na=0;ue[F.back()]Yu Zr if(ue[j]<c9)x4[na++]=j;S gb=((Uc)*58)/100;X2(md,md+gb,md+(Uc))C thr=md[gb]Z qw=0;Xw++i Q i+1==N||ev[i]<thr||i-qw+1>=16||!Vq(16)){Yn=qw;k<=i;++k){zg[Xk]=i-Vl;zl[Xk]=k-qw+1;}qw=i+1;}}}Xe uf P,xw=0;Xd yz P;Xc k5(Z6){T pair<Y,S>xe P;S n=0;Yn=0;Vl<N;++k J a=Xk,b=F[X9 C v=sv(K5 Ve(K5;xe[n++]={v-L v,yz[a])-k3*vn[b],a};}xw=L 1,I n,N/10));X2(xe,xe+xw-1,xe+n);Z7<xw;++i)uf[i]=xe[i].Xq Xi Yh pe(Hu,D qe=0){Zn r0=Vz;Zj b0=W8(r0 Ub,b1=W8 r0;if(N>=5&&b0<(qe?3650722201u:2018634629u)J x=Vn(((Zn)b1*W8 N)Ub,y;{Yp xb=Yv[uf[((b1 W7)*W8 xw)W7]],sq=-Vn((xw!=0)&((b1&0xFFFFu)<16384u));x=(xb&sq)|(x&~sq);}Yp px=F[x];H Zj cs=I qe?qe:24u,W8 ki[px]);Zn r1=Vz Z pg=0;if(qe K6&&(r1 Ub<1073741824u J v=qh.qs[px][Vq(X8)Q2 y=X5;}Xv!cs||W8(r1 Ub<687194767u)y=Vn(((Zn)W8 r1*W8 N)Ub;Yw{Zj k1=1u+W8(((Zn)W8 r1*cs)Ub Z y4=ua[Ww)px*24+Vq(Vn k1)];y=Yv[y4&0xFFFF];pg=y4 W7 B Jt)W Zn r2=Vz Z rz=(qe||W8(r2 Ub<2576980378u)?I 6,N):N;S ka=1+Vn(((Zn)W8 r2*W8 rz)Ub J2 lt=x<y;Yh sd=(r2&1ULL)!=0;if(pg&&((r2>>40)&3ULL))sd=(pg==2)X qe&&((r2>>42)&7ULL)<3ULL J r3=sd?zg[F[y]]:zl[px];ka=r3 Qx a1=sd?x+1:L 0,x-ka+1),b1p=sd?y:x+1,c1=sd?I Uc,y+ka-1):y-1;S b2=sd?I x,y+ka):L y+1,x-ka+1);V0=0;Vb=lt?a1:y;V9=lt?b1p:b2;X6=lt?c1:x;xo(Xs;Yd}if(N>=3&&b1<1073741824u J p1=Vq(N),d=1+p9(zb),p2=p1+d;if(p2>=N)W V0=1;Vb=p1;X6=p2;V9=-1;vt(Xs;Yd}Zj rl=W8(Vz Ub Z j5=1+(rl>=2362232013u)+(rl>=3435973837u)X rl>=3951369912u)j5=4+Vq(5)Z d=p9(zb),i=Vq(N)J2 fw=(Vz&1ULL)!=0;V0=0;Vb=fw?i:i-d;V9=fw?i+j5:i;X6=fw?i+j5+d-1:i+j5-1;if(Vb<0||V9<=Vb||X6<V9||X6>=N)W xo(Xs;Yd}V4 r4(Hu,S kj,S ug){Zn r=Vz Z x=Vq(N),y X(r&7)<2&&xw)x=Yv[uf[Vq(xw)]]Z u=F[x]X(r&24)&&ki[u])y=Yv[ua[24*u+Vq(1+Vq(I 12,ki[u])))]X7];Xv(r&32)K6 J v=Vv[Vq(X8)Q2 y=X5 Wz y=Vq(N)X Jt)Wi a=I x+1,y),c=L x+1,y)Z p=1+Vq(kj),q=1+Vq(kj)X(r&192)Jz)p=zg[F[y]],q=zl[u]X((r>>12)&15)<(D)ug)q=p;S b,d;if(r&512){b=a;d=c;a-=p;c-=q Wz b=a+p,d=c+q;if(a<0||b>=c||d>N)Hd;m.j=c;M bp=Vu J x=X0(i-1),y=X0(j-1),v=X0(i),w=X0(j)H2(y,w),t=sr(x,w),z=H4);};bp(a,c);bp(b,d);Ud=(Yi[d]Wx[b])*(Ym[c]W5[a])-(Ym[d]W5[b])*(Yi[c]Wx[a]);Yd}V4 uh(Vp Qr;Uy<b V1 R v:z7[Xk])if(X5>=b&&X5<d)W Yn=c;k<d V1 R v:ji[Xk])if(X5>=b&&X5<c)W Yd}V4 mf(Vp Qr;Uy<b V1 Jk+d-b>hi[Xk])W Yn=c;k<d V1 Jk+a-c<lo[Xk])Wi xx=d-c-(b-a)X xx)Yn=b;k<c V1 Jk+xx<lo[Xk]||k+xx>hi[Xk])W U uh(Xs;}Xc wu(Z8 Qr;S ui P;M p=F.Vf;Hk(p+a,p+b,ui);Hk(p+c,p+d,Ku)W6(p+a+(d-c),p+b,(c-b)*Vc);Hk(ui,Ku,p+d-(b-a));Hk(Ku,Ku+(d-c),p+a);s.zf(a,d-1);}V4 xp(Vp){U V0==2?mf(Xs:V0==0?vo(Xs:jt(Xs;}Kg zu(Z8 Q V0==2)wu(Xs;Xv V0==0)u4(Xs;Yw wt(Xs;Uq);}Q7 x5(Vp,S mg,Y qf=Uo Q mg==0)U-Q8)Ud*qv;X4 v=wr(s.G,s.qm,Q8)m.v7*0.001)-qf*Q8)Ud*qv-Q8)Q0*2e-6;U(Uv+Ud>qQ&&Ud>0)?Yk:v;}Xd k6(Z6,Uu,S mg U4 vv=Jm nf Yu it=0;it<4000&&nf<600;it++){J6,mg)X d<0&&isfinite(d)){vv+=-d;nf++;}}U nf?(vv/nf)/0.9:1e-6 Xi qc xq;Xd k7=Yk;Xc qp(Z6 Q Uv>qQ)U;Y f=s.qD(Q6 f>k7){k7=f;xq=s;}}Xc uj(Ye,Uu,Y q2){qc k8=s;Y T0=k6(s,zb,0),qN=T0
,zx=Uo/qN,qw=Z4 Zg long it=0;Uv>qQ;it++Q(it&255)Jz U4 t=Z4 Jg/L 1e-9,q2-qw);qN=T0*pow(1e-4,q0);zx=Uo/qN;}J6,0)X d<0&&zb.so()>=u1(d*zx))J7 X Uv<k8.q5)k8=s;}s=std::move(k8);}Zy qb{T Ja qy=1000000;Yh z6=Zo S q3=0,q1 P={},qO[K4,zj P;Ys)Xp fp[528]{},ft[528]{},qo[528]{};Zz ng(Z6){Qh<N;++k J&w=zj[Xk];w=Xu w+(qO[k]?2:-1),4,20);}xv(s)Uf<N;++k)q1[X9=q1[k]+qO[k];q3=q1[N];}Xe qt(S v,Jj){U L{0,U8-k,k-U6})Wy kq(Z6,Jj J v=Xk;fp[k]=U8-k;ft[k]=k-U6;qo[k]=zj[v];qO[k]=qo[k]*qt(v,k)Wy xv(Z6){Qh<N;++k)kq(s,k)Qx z9(Yo)Jb q3?q1[Uk]-q1[Vb]:0 Qx u7(S a,S b,S e)H{T H VH id=Uh,7,8,9,10,11,12,13,14,15};VH vv{},su{}Ke u8=[](H Xp*p)AL{VH Hf}V r=0;r<2;r++){H X3 sh=r?a-b:e-b;Yp to=r?e:b;R i=r?b:a;i<to;i+=16){VH x=u8(fp+i)-sh,y=u8(ft+i)+sh,d=x>y?x:y;d=d>0?d:(VH){}X i+16>to)d&=id<X3(to-i);su|=d>8;vv+=d*u8(qo+i)B!ni(su))U qy B ni(vv))U 0;VI t=(W0 vv<<16 W7)+(W0 vv W7)U2 t[0]+t[1]+t[2]+t[3]+t[4]+t[5]+t[6]+t[7];}using qF=X3 __attribute__((__vector_size__(16)));Kh u9>Yh nj(S xf,S to,S sh,S&q4,u9&x6)H{if(xf>to)Yd S i=xf;T H qF id=Uh,7};qF vv{},nk{}Ke u8=[](H Xp*p){qF Hf}Zg;i<=to;i+=8){qF x=u8(fp+i)-X3(sh),y=u8(ft+i)+X3(sh);qF d=x>y?x:y;d=d>nk?d:nk;if(i+7>to)d&=id<=X3(to-i);qF jm=d>X3(8)X __builtin_memcmp(&jm,&nk,Y1 jm))W vv+=d*u8(qo+i);}q4+=vv[0]+vv[1]+vv[2]+vv[3]+vv[4]+vv[5]+vv[6]+vv[7]U2!x6(q4);}Kh u9>S jf(Vp,S vp,u9 x6)H{if(z6)U 0;H Yb=X6;if(V0==2 J j=m.j,d=c+1,z=-vp X!nj(a,b-1,d-b,z,x6)||!nj(j,c,a-j,z,x6)||!nj(b,j-1,d-j-b+a,z,x6))U qy;U z B V0 J Va[c],u=qt(x,c),v=qt(y,a)X L Jd>8)U qy;U qo[a]*u+qo[c]*v-qO[a]-qO[c]B ft[a]+c-b+1>8||fp[b]+b-a>8)U qy;Yp z=u7(a,b,c+1)U2 z==qy?z:z-vp Wy jo(Vp,S q4 Q z6)U;Yp bq=q3;q3+=q4;Yp a=Vb,c=X6;if(V0==1){kq(s,a);kq(s,c)Wz Uy<=c;++k)kq(s,k)X q3){Yn=bq?a:0;k<=(bq?c:Uc);++k)q1[X9=q1[k]+qO[k]X bq&&q4)Yn=c+2;k<=N V1 q1[k]+=q4;}}};Xd gc;T X4 uk=0.253,gf=1.29,ya=1.16;T X4 r5=2.4;Xc mh(Z6,Hl J i=Qd,qn=Ws r=1./(Q1,s.qm))C xe[24],zi=0.002+100.0*s.qm;S*jd=ua.Vf+24*u;R v:q9[u]J j=X5,p=X0(j-1)C u3=sv(Jd Ve(Jd,r6=sv(p,v)Ve(p,v)Z dv=Ue(v,i+(i<j)),du=Ue(u,j-(i<j));ll rb,rc;if(i<j){ll om=Yi[j]Wx[i+1],pm=Ym[j]W5[i+1];rb=qR[v]*pm-xn[v]*om;rc=om*xn[u]-pm*qR[u]Wz{ll om1=Yi[i+1]Wx[j+1],pm1=Ym[i+1]W5[j+1],om2=Yi[i]Wx[j],pm2=Ym[i]W5[j];rb=om1*xn[v]-pm1*qR[v];rc=qR[u]*pm2-xn[u]*om2 J1 gg=zi*I 0.5,0.06*dv)+Xu 0.65*Y(rb)Hw)C gh=zi*I 0.5,0.06*du)+Xu 0.65*Y(rc)Hw)Z y4=((gg<=gh?2:1)<<16)|v;Y y5=p<0?0:r6-v9[p]C zm=u3-gc*bn[Vm-k3*y5-(1-k3)*vn[v]*je-I gg,gh)-zi*(0.25*abs(i-j)/N)X p>=0)zm-=yy*zi*(ue[p]/16.0)X v==q9[u].front())zm+=.35*zi;Y z=u3*r,sw=z-(vn[v]+v9[u])*r,di=abs(i+1-j),r7=r*bn[Vm C pu=rc*(r*qv),pv=rb*(r*qv)C k9=Xu I pu+.1*du,pv+.1*dv),-1.,3.)C x7=.29*I 8.,.2*I du,dv))-.74*Jn.2*du)-.54*Jn.2*dv)C x8=1.9*z+3.02*sw-1.16*L 0.,sw)-1.18*y5*r-1.37*Jn r7);x8+=x7-.4*I 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==q9[u].front());x8-=gf*(p>=0?ue[p]/16.:0.);x8-=ya*(.39*Xu pu,-1.,3.)+.25*Xu pv,-1.,3.)-.24*Xu I pu,pv),-1.,2.)+.71*k9+.51*Xu k9,0.,2.));zm=(1.-uk)*zm*(r*4.9)+uk*x8-r5*(i+1==j)Z k=qn++;Vh k&&xe[k-1]<zm){xe[k]=xe[k-1];jd[k]=jd[k-1];--k;}xe[k]=zm;jd[k]=y4;}}Xd jv(Z6 U4 vv=Hh;R Ug)vv+=abs(Y(qR[v])*Ym[N]-Y(xn[v])*Yi[N])*qv;U Xu 0.003*N/(vv+0.1),0.45,4.0);}Xe ph P[32],mi[25][32];Xc mj(Hl,D sh J cs=I sh,(D)ki[u]);Z7<32;++i J h=mi[cs][i];ph[u][i]=cs?ua[u*24+h]:u;}}Xc ml(D sh){Z7<=N;Xr qd[i][N]=qd[N][i]=0;Yn=1;k<=24;++k U4 gi=0,g=Jm j Yu i=1;i<=k;++i)g+=Uo/i;Z7<k;++i){gi+=g/k;g-=Uo/(i+1);Vh j<32&&(j+.5)
<32*gi)mi[k][j++]=i;}}R u=0;u<N;++u){mj(u,sh)V Ug)qd[Vm=(sr(Jd&Xm+((sr(Jd Xy<<19);}}Xe mm=2,r8=6,mo=3;V4 gj(Hu){Zn r=Vz Z u=U5 Zn(Zj(r))*N)Ub X S(r>>Ky(r W7 X7)*na)W7];Xv(r&3)Jz&&xw)u=uf[((r W7 X7)*xw)W7]Z id=0,x=Qd,e=ph[u][(r>>35)&31]Z v=e X7;if(U5 r>>47)&7)<mm K6){id=((r>>56)*X8)>>8;v=Vv[id]X v<0||X0(x+1)==v){id=qh.uc(u,id,(r>>4)&255);v=Vv[id Q2}e=v Qx y=X5 X Jt)W Yh x9=x<y;Yh zk=((e W7)&&((r>>40)&3))?Yh(e Xy:Yh(r>>42&1)Z ka=1+U5(r>>50 X7)*r8)>>14)X U5 r>>43)&7)<mo)ka=zk?zg[v]:zl[u];{if(zk?(x+S(x9)<U8-8||x+S(x9)>U6+8):(y-S(x9)<Qc-8||y-S(x9)>Wd+8))W}if(!(e W7)&&mm>S(r>>47&7)K6 J br=id;ka=1;if(zk){Vh y+ka<N&&qh.qs[F[y+ka-1]][br]==F[y+ka])++ka Wz{Vh x>=ka&&qh.qs[F[x-ka]][br]==F[x+1-ka])++ka;}}S z=zk?y+ka:x+1-ka;S a=Vb=x9?I x+1,L 0,z)):y;S b=V9=x9?(zk?y:x+1):I x,L y+1,z))Z c=x9?L y,I N,z)):x+1;X6=c-1;S i=a?Ho-Ko,j=F[b-1],k=Ki-1],A=Ho],qO=F[b],qM=c==N?N:Ki];Zj g=qd[i][qO]+qd[j][qM]+qd[k][A],h=Vi[i]+Vi[j]+Vi[k];m.v7=S(g&Yx-S(h&Yx;Q0=S(g Wb-S(h Wb;Ud=(Yi[c]Wx[b])*(Wp)-(Ym[c]W5[b])*(Wo);Yd}Xe kr P[6],xc P,gk;Xd gl,jb;T Xp va Q9;Y4 S vb(Z6,S a,S c Wa=Ho-1],v=Ki-1],Va[c]U2 va[u][y]+va[v][x]-va[u][x]-va[v][y];}Xc ul(Z6,Hl J a=Qd+1,n=0,k[6]X a<N)R z=0;z<ki[u];z J0 b=Yv[ua[24*u+z]X7]Z d=abs(b-a)X!b||d<2 Wc v=F[b-1],Va[b]Z A=Ue(x,b)+Ue(y,a)Z qQ=Ue(u,b-1)+Ue(v,a-1)Z g=vb(s,K5-S(gl*28000*Q8(d)/N+.16*I 9,I A,qQ)))Q6 n>=6&&g<=k[5]Wc t=I n,5);Vh t&&k[t-1]<g)k[t]=k[t-1],kr[u][t]=kr[u][t-1],--t;k[t]=g;kr[u][t]=y;n=I 6,n+1);}xc[u]=n;}V4 gm(Q3,S kj,S ug Wa=Vr(N),x=Qd+1 X!xc[u]||x>=N)Wi y=Yv[kr[u][Vr(1+Vr(xc[u]))]]X x>y)Uj(x,y)X!x||x+1>=y)Wi Kx,d=Ws qj=-1e99;Qj<gk;j++){Zn w=Wn Z i=1+U5(w Ub*kj)Ub Z k=(w&15)<(D)ug?i:1+U5(w>>8 X7)*kj)W7)Z A=x-(w&16?i:0),qM=y-(w&16?k:0),qQ=A+i,qO=qM+k X!A||A<0||qQ>=qM||qO>=N Wc f=w&16?vb(s,A,qM):vb(s,qQ,qO);ll q5=(Yi[qO]Wx[qQ])*(Ym[qM]W5[A])-(Ym[qO]W5[qQ])*(Yi[qM]Wx[A])C q=f-q5*jb;if(q>qj)qj=q,a=A,b=qQ,c=qM,d=qO,Ud=q5 B!a)Hd;m.j=c;M jg=Vu J x=Ql,y=F[j-1],v=Vj,w=F[j]H2(y,w),t=sr(x,w),z=H4);};jg(a,c);jg(b,d);Yd}Xd vw[4096];Xe mp,mr;V4 fan(Q3,Vd gn,Y&zn){Zn a=Wn,b=Wn Z u=U5 Zn(Zj(a))*N)Ub X S(a>>Ky(a W7 X7)*na)W7];Xv!(a&3)&&xw)u=uf[((a W7 X7)*xw)W7]Z i=Qd+1,e=ph[u][a>>35&31],v=e X7;if(S(a>>46&7)<mm K6){v=Vv[(a>>56)*X8>>8 Q2 e=v Qx j=X5 X i==j||i-1==j)W Yh zk=e W7&&(a>>40&3)?Yh(e Xy:Yh(a>>42&1)X zk?Ue(v,i-(i>j))>8:Ue(u,j-(i<=j))>8)Wi x=i==N?N:Vj,y=!j?N:F[j-1];ll q=Yi[j]Wx[i],p=Ym[j]W5[i]C qK=qv*qf*p,qJ=qv*qf*q;S ka=S(a>>43&7)<mo?(zk?zg[v]:zl[u]):1+U5(a>>50)*mr)>>14)Z mn=i<j?(zk?j+1:0):j+1,mx=i<j?(zk?N:i-1):i-1;if(mn>mx)Wi k=zk?I mx,j+ka):L mn,i-ka);Zj l=qd[Vm,h=Vi[u]+Vi[y];X4 zi=Wf;Y th=1/zx,qj=Jm ms=-1;Qm<mp;t J0 w=k+(zk?t:-t)X w>mx||w<mn)w=zk?mn+t-1:mx-t+1;if(w<mn||w>mx)Y0 S o=w?F[w-Ko,d=w<N?F[w]:N;Zj ge=l+qd[y][d]+qd[o][x],vp=h+Vi[o]Z dg=S(ge&Yx-S(vp&Yx,dr=S(ge Wb-S(vp Wb C xa=vw[b&4095]*th;Y z=gn+dg*zi-dr*2e-6-(Yi[w]Wx Qe*qK+(Ym[w]W5 Qe*qJ+xa;if(z>qj){qj=z;zn=xa;ms=w;m.v7=dg;Q0=dr;Y0}b>>=12 B ms<0)W k=ms;Vb=I{i,j,k});X6=L{i,j,k})-1;V9=i+j+k-Vb-X6-1;Ud=(Yi[k]Wx Qe*p-(Ym[k]W5 Qe*q;Yd}Xe um,pk;Kf r9(Z8,qb&w,Y xa,Vk,RNG&r J Yz=Uk;Yh zs=b-a<c-b;if(I b-a,c-b)>4||c-a<3)W Zn gp[8]={}Ke&jd=zs?km:ku;M jg=Yq v Jl*p=&jd[kt*v]V z=0;z<kt;z++)gp[z]|=p[z];}Z l=zs?b:a,h=zs?c:b;Yn=zs?a:b;k<(zs?b:c)V1 jg(Xk)Z p P,t P,n=0,f=0;Yh mt=pk&&Vr(16)<pk;S kb=-1;R d=0;d<h-l;d J0 k=zs?l+d:h-d-1,x=Xk;Yh mv=gp[x>>6]>>(x&63)&1 X!mv&&mt&&k==kb){mv=Hi;jg(x)B mv Q n>=um)W t
[n++]=x;if(mt&&((zs?zg[x]:zl[x])>1))kb=k+(zs?1:-1)Wz p[a+f++]=x B!n||!f)W if(zs){Hk(F.Zv+a,F.Zv+b,p+a+f);Hk(t,t+n,p+c-n)Wz{reverse(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Hk(F.Zv+b,F.Zv+c,p+a+n)Qx dg=0,de=0,jf=-w.z9(m),u=X0(a-1),v=u;ll po=Yi[a],dc Yu i=a;i<=c;i J0 x=i==c?X0(c):p[i],y=X0(i);Zj j=sr(u,x),k=sr(v,y);dg+=S(j&Xm-S(k&Xm;de+=S(j Xy-S(k Xy;u=x;v=y;if(i==c)Y0 S d=Ue(x,i)X d>8)W jf+=d*w.zj[x];dc+=(po-Yi[Yv[x]])*xn[x];po+=qR[x]B Uv+dc>qQ||dg*Xn-de*2e-6-qf*dc*qv+xa<=qa*jf)W Hk(p+a,p+c,F.Zv+a);s.zf(a,c-1);Uv+=dc;s.Gi+=dg;s.Ei+=de;s.k2();w.jo(s,m,jf);Yd}Xd y6[65536],bt,vx;Xe gq,bu;Kf mw(Q3,Vd qa,Y&zn J a=(xw&&Vr(4)Jz)?(Yv[uf[Vr(xw)]]+1)%N:Vr(N)Z j5=I N-a,Vr(16)<bu?zg[Ho]]:1+Vr(gq))Z b=a+j5,Va[b-1],fh=0,fi=N-j5;R i=a;i<b;i++Wa=Vj;fh=L fh,Qc-i+a);fi=I fi,Wd-i+a)V v:ji[u])if(X5<a)fh=L fh,X5+1)V U7)if(X5>=b)fi=I fi,X5-j5)B fh>fi)Wi l=X0(a-1),h=X0(b)Ke zm=Vu){Zj z=sr(K8 U2 S(z&Xm*Wf-S(z Xy*2.e-6;}C je=Kj*(Wp),bv=Kj*(Wo)C c0=zm(l,x)+zm(y,h)-zm(l,h)-je*Yi[a]+bv*Ym[a];D hc=Wn X7;Y qN=bt/zx,ss=Jm q8=-1;Y qj=c0+qN*vx*y6[Wn X7]-I 2.e-3,qa*8)V k=fh;k<=fi+j5;k++Q(k>=a&&k<=b)||(k<a?k:k-j5)<fh||(k<a?k:k-j5)>fi Wc i=X0(k-1),j=X0(k)C z=zm(i,x)+zm(y,j)-zm(K8-je*Yi[k]+bv*Ym[k]C nx=y6[(hc+k)X7]*qN;if(z+nx>qj)qj=z+nx,q8=k,ss=nx B q8<0)W Vb=I a,q8);X6=L b,q8)-1;V9=q8<a?a:b;xo(Xs;zn=L 0.,ss);Yd}Xe nl,my P[12],nr P;Xc zq(){Xx J n=Ws p8[12]Kd{if(qo[Vm<-1e6 Ur x=qo[Vm-je*v9[u]Z t=I 11,n)X n==12&&x<=p8[11])O Vh t&&x>p8[t-1])p8[t]=p8[t-1],my[v][t]=my[v][t-1],t--;p8[t]=x;my[v][t]=u;n=I 12,n+1);}nr[v]=n;}}Xe pl;Xd jp,kc,un;Xd y7,mz,m0,zy;T array<ll,3>m1[24];Xe zd;Xe nm,vc;Xd y8;Xe fu Q9;Xe bw,m2;Kh qN,class qF>AL Kg sx(qN*A,S x,S y,S W3,S Xq){qN t[528];Yp n=x+y,qS=32/Y1(qN)Ke zn=[](qN*to,H qN*xf,S n,qN jg)AL{S i=0;qF v Zg;i+qS<=n;i+=qS){Zw&v,xf+i,Kk v+=jg;Zw to+i,&v,32)B i<n Q n>=qS){Zw&v,xf+n-qS,Kk v+=jg;Zw to+n-qS,&v,32)Wz for(;i<n;Xr to[i]=xf[i]+jg;}};zn(t,A,n,0);zn(A,t+x,y,W3);zn(A+y,t,x,Xq);}Kg yb(W1,Yo,S q4 Q w.z6){zu(Xs;U;}Yp a=Vb,x=V9-a,y=Uk-V9,n=x+y,e=a+n,q=I x,y)Z*p=F.Vf X q<=4){T Wj id=Uh,7};T H VS is=Uh,7}J2 up=x<=y;Yp l=n-q,xf=up?q:-q,W3=up?0:q,cx=a+(up?l:0),hd=up?a:V9;Yp dO=up?S(Yi[a]Wx[V9]):S(Yi[e]Wx[V9]),dP=up?S(Ym[a]W5[V9]):S(Ym[e]W5[V9])Z wv[4]Uf<q V1 wv[k]=p[hd+k]Z*H TO=(S*)Yi+1,*H TP=(S*)Ym+1;M xx=Yq o)AL{Yp k=a+W3+o;Wj in=id<l-o;H VS is2=is<X3(l-o)Ke nn=Yq*A,S jg)AL{VI v,w;Zw&v,A+k+xf,Kk Zw&w,A+k,Kk v=in?v+jg:w;Zw A+k,&v,Kk}Ke np=[&](Xp*A,S jg)AL{VS v,w;Zw&v,A+k+xf,16);Zw&w,A+k,16);v=is2?v+X3(jg):w;Zw A+k,&v,16)U2 v;};nn(p,0);nn(TO,dO);nn(TP,dP);np(w.fp,xf);np(w.ft,-xf);np(w.qo,0);}X up)R o=0;o<l;o+=8)xx(o);Yw R o=(l-1)&~7;o>=0;o-=8)xx(o)Z uo=TO[cx-1],up2=TP[cx-1]Uf<q V1{Yp v=wv[k],z=cx+k;H M&f=yv[v];p[z]=v;TO[z]=uo+=f.o;TP[z]=up2+=f.p;w.fp[z]=f.e-z;w.ft[z]=z-f.l;w.qo[z]=w.zj[v];}Uy<e V1 Yv[Ul]=k Wz{S*z=p+a,t P X x<y){Zw t,z,Vc*x)W6(z,z+x,Vc*y);Zw z+y,t,Vc*x)Wz{Zw t,z+x,Vc*y)W6(z+y,z,Vc*x);Zw z,t,Vc*y);}ll o=Yi[a],r=Ym[a]V k=a;k<e;k J0 v=Ul;M&z=yv[v];X5=k;Yi[X9=o+=z.o;Ym[X9=r+=z.p;w.fp[k]=z.e-k;w.ft[k]=k-z.l;w.qo[k]=w.zj[v];}}S bq=w.q3;w.q3+=q4;if(bq||w.q3 J qw=bq?Jo[a]:0;Uy<e;k+=8){VS u,v,c;Zw&u,w.fp+k,16);Zw&v,w.ft+k,16);Zw&c,w.qo+k,16);u=u>v?u:v;u=u>0?u:(VS){};u*=c;VI d=Yr(u,VI);Zw w.qO+k,&d,Kk}Uy<e V1 Jo[X9=qw+=w.qO[k]X w.q3 Q!bq)fill(Jo+1,Jo+a+1,0)X!bq)fill(Jo+e+1,Jo+N+1,qw);Xv q4)Yn=e+1;k<=N V1 Jo[k]+=q4;Jc Vb)s.u3(Vb-1);s.u3(Vb+y-1);s.
u3(X6);Uq);}Zy vy{S yd P[16],qg=0;Yh x4=Zo Zz xt(){W4 fill_n(yd[u],16,-1)Kd Qm<X8;t J0 v=Vv[t]X v>=0)yd[v][t]=u;}}Zy nq{S i,j,k;}Z gs(Z6,S g,nq*he,S cy Q!x4||X8<4)U 0;Yp u=F[g-1],v=F[g]Z m=0,l=0,r=0,vp[4],kn[4],t=qg;M nu=Vu,Jj Q i<j?(k<i||k>j):(k>j&&k<i))he[m++]={i,j,k};}X++qg>=X8)qg=0;M jg=Vu,S t J a=Ql,b=F[j]Z h=i-1,k=j+1;h=L 0,i-zl[a]),k=I N,j+zg[b]);nu(i,j,k);nu(i,j,h);};Ja ww=2;R z=0;z<X8;z++){t=(t+1==X8?0:t+1)Z a=yd[v][t],b=Vv[t]X a==u||b==v Wc i=a==-1?-1:Yv[a]+1,j=b==-1?-1:Yv[b]X i==-1&&j==-1)O Yh p=l<ww&&a!=-1&&i!=g+1,q=r<ww&&b!=-1&&j+1!=g;R x=0;x<l;x++)if(vp[x]==a)p=Zo R x=0;x<r;x++)if(kn[x]==b)q=Zo if((p||q)&&a!=-1&&b!=-1&&i!=g+1&&j+1!=g)nu(g,j,i)X p){vp[l++]=a;jg(i,g,t)B q){kn[r++]=b;jg(g,j,t)B l>=ww&&r>=ww)Y0}U m;}}zv;Zy Tide{S at=2048,gt[32768]Z xt(ll c,ll g,ll e)H{Zn t=c*0x9e3779b97f4a7c15ULL+g*0x8790f6a1bc12b059ULL+e*0xd6e8feb86659fd93ULL;U t>>49;}Yh bx(Vp,Y jw)Jb at-gt[xt(Uv+Ud,s.Gi+m.v7,s.Ei+Q0)]<=32 Wy kd(Z6){gt[xt(Uv,s.Gi,s.Ei)]=++at;}}ye;Xe bz[24][3],b3[24][3];Zy hf{Y zh=0,yf=0,jx,ke,jy,z3=0,rr[Hm,bb[Hm;E rf[Hm,bf[Hm;Zz xv(){zh=0 Wy jo(Z6,Y q0){jx=Xn;ke=Q1,s.qm)C xg P;Xz(v9,N,rr);Xz(vn,N,bb);rr[N]=bb[N]=-1e9;Qh<Uc;k++Wa=Xk,v=F[X9;D e=Vi[u];xg[k]=v9[u]+vn[v]-(e&Yx*jx+(e Xt Qx x=Uc-L 1,N/Kk X2(xg,xg+x,xg+Uc)C h=xg[x]+.035*ke X!z3)z3=h;Yw z3+=.22*(h-z3);yf=L.03*ke,z3);zh=.855;zh*=Xu.958-q0,0.,.16)*6.25;jy=.70*ke;R u=0;u<=N;u++)rf[u]=E(rr[u]-yf),bf[u]=E(bb[u]);}Z2 E cz(Hl,S v,Zj e)H{Y z=rr[u]+bb[v]-(e&Yx*jx+(e Xt;U E(zh*Xu z-yf,0.,jy));}Z2 Y y9(S x,S y,S z,S A,S qQ,S qM,Zj e,Zj f,Zj g,Zj h,Zj i,Zj j)Jb cz(x,qQ,e)+cz(y,qM,f)+cz(z,A,g)-cz(x,A,h)-cz(y,qQ,i)-cz(z,qM,j);}Z2 Y jg(Vp)H{if(!zh||V0)U 0.;Yb=X6;S x=a?Ho-Ko,y=F[b-1],z=Ki],A=Ho],qQ=F[b],qM=c+1<N?Ki+Ko;U y9(x,y,z,A,qQ,qM,qd[x][qQ],qd[y][qM],qd[z][A],Vi[x],Vi[y],Vi[z]);}}zz;Zy b4{Zy Way{X3 a,b;S fv;Hn hg{Way fj[2];};hg hh Q9;Zy wa{X3 i,j,x,y;};wa kd(Vp,S g J l=Vb,c=V9,h=Uk;S z9=g==l?h:g==c?l:c,gu=g==l?c:g==c?h:l;S a=F[g-1],b=F[g],x=X0(z9-1),y=X0(gu)U2{(X3)a,(X3)b,(X3)x,(X3)y}Wy wb(wa u Q xd)Uj(u.i,u.j),Uj(u.x,u.y)Ke&h=hh[u.i][u.j]Z n=2;Jj=0;Vh k<n-1&&(h.fj[k].a!=u.x||h.fj[k].b!=u.y))k++Zg;k;k--)h.fj[k]=h.fj[k-1];h.fj[0]={u.x,u.y,ye.at}Qx fx(Z6,S g,vy::nq*cy,S tc J a=F[g-1],b=F[g]Ke&h=xd?hh[b][a]:hh[a][b]Z n=2;R v=0;v<n;v++Jl q=h.fj[v]X!q.fv)Y0 S x=q.a,y=q.b;if(xd)Uj(x,y)Z i=x<0?0:Yv[x]+1,j=y<0?N:Yv[y]X i==g||j==g)O M jg=Yq p,S q,Jj Q p==q||p==q+1||p<1||q>=N||k<0||k>N||tc>=60)U;if(p<q?(p<k&&k<q):(k<=q||k>=p))U;Jk==q||k==p)U;cy[tc++]={p,q,k};}X j<N)jg(g,j,i);Xv i>0)jg(i,g,j);}U tc;}}kk;Zy Memo{Zy Cell{D xe;S fv;E uq;}gv[65536];D hj(Vp){D x=F[Vb]*509+F[V9],y=F[X6]*509+F[V9-1];D z=(X0(Vb-1)+1)*509+X0(Uk)+1;U x*0x9137bc35u+y*0x9e3779b9u+z*0xa92d143du;}}gw;Xe jq;Kf ks;T Ja gx=5;Kf xh(W1,Yo,Y uq,Vk,S q6 Q q6==zd)ks=false,jq=8;D xt=gw.hj(Xs;M&m3=gw.gv[xt W7];E nv=uq;if(m3.fv&&m3.xe==xt&&ye.at-m3.fv<1024&&uq<=m3.uq+.024*zy)Wi vp=w.z9(m);m1[q6]={Uv,s.Gi,s.Ei}Ke no=[]Vn{W}Z v=Hs,m,vp,no)X v==w.qy)W yb(s,w,m,v);uq-=v*qa;S nw[3]={Vb,Vb+Uk-V9,Uk}Z g=-1;Y fy=1e5;M wc=Yq k Q k<=0||k>=N)U;S x=F[k-1],y=Xk;Zj e=Vi[x]C z=(e&Yx*Xn-Hj*((e Wb*.001)-v9[x]-vn[y]X z<fy)g=k,fy=z;}V t=0;t<3;t J0 k=nw[t];wc(k);bz[q6][t]=X0(k-1);b3[q6][t]=X0(k);}Yn=q6+1;k<=zd V1 Qj<3;j J0 x=bz[k][j]X x>=0&&X0(Yv[x]+1)==b3[k][j])wc(Yv[x]+1)B g>0 Wa=F[g-1],v=F[g]Z jy=I ki[u],m2)Z n=I nl,nr[v]
)C qj=q6?-kc:0.,yg=Ws jz=q6?-kc-mz*zy:0.;Y we=q6?m0*zy:0.;qx ur,vd;S gy=N,gz=N J2 pn=q6&&!ks;Y Xq=qj,kf=0.;S ny=jy+n;S m4=ny?bw:0;vy::nq ja[64]Z tc=zv.gs(s,g,ja,gx);tc=kk.fx(s,g,ja,tc);Ys)Xe ci[136],cj[136],ck[136]Z ns=0;Yp*qK=F.Vf,*qJ=Yv.Vf;H rq*TO=Yi,*TP=Ym;R t=tc;t--;Jl&o=ja[t]X o.i==o.j||o.i==o.j+1)O ci[ns]=o.i;cj[ns]=o.j;ck[ns++]=o.k B m4 J pi[12],pj[12],k0[12],k1[12],l0[12],h1[12],use[12]V z0=0;z0<ny;z0 J0 z=jy==n?(z0>>1)+((z0&1)?jy:0):z0,i=g,j=g;if(z<jy)j=qJ[ua[u*24+z]X7];Yw i=qJ[my[v][z-jy]]+1 J2 in=i>j;Yp a=in?j:i,b=in?i:j;pi[z0]=i;pj[z0]=j;use[z0]=2*U5 i!=j)&(i!=j+1));k0[z0]=in?b:a;l0[z0]=in?a+1:0;k1[z0]=in?a:b;h1[z0]=in?b-1:N;}R t=0,z=0,ka=1;t<m4;t+=2){ci[ns]=ci[ns+1]=pi[z];cj[ns]=cj[ns+1]=pj[z];ck[ns]=L l0[z],k0[z]-ka);ck[ns+1]=I h1[z],k1[z]+ka);ns+=use[z]X++z==ny)z=0,++ka;}}R t=ns;t&7;t++)ci[t]=ck[t]=1,cj[t]=2;Wj qP=W0{}+524287;Xf sf=Xn,cf=Kj,pf=qa,sc=.72*zy,sl=zz.jx,li=zz.jy,st=zz.zh,rm=uq;Yp*lk=(Yp*)Vi,*jn=(Yp*)qd;M fz=[](VI x)AL{U Yr(x,VF);}Ke m5=[Kz,q-(q>0?W0{}+1:W0{}))U2 q==0?W0{}+N:x;}Ke yh=[Kz,q+(q==N))U2 q==N?W0{}+N:x;}Ke wx=[&](VI x,VI y,VI e)AL{VF z=(VF)qu(zz.rf,x)+(VF)qu(zz.bf,y)-fz(e&qP)*sl+fz(W0((VU)e Wb)*2e-6f;z=z>0?z:(VF){}U2 z<li?z:(VF){}+li;};Ys)T E wf[136];T D Wr z4[17];{Xf fy=E(jz)-1e-6f;Qm<ns;t+=8){Wj qE=*(VI*)(ci+t),qI=*(VI*)(cj+t),K=*(VI*)(ck+t),rd=qE<qI?qE:qI,hl=qE+qI-rd,qG=rd<K?rd:K,qO=hl>K?hl:K,qM=qE+qI+K-qG-qO;VI ok=(K!=rd)&(K!=hl)&~((qG==Vb)&(qO==Uk)&(qM==nw[1])Q6!w.z6)ok&=(f0(w.ft,qG)+qO-qM<=8)&(f0(w.fp,qM)+qM-qG<=8);Wj x1=m5(qE),y1=yh(qE),x2=m5(qI),y2=yh(qI),x3=m5(K),y3=yh(K);Wj f1=qu(jn,x1*505+y2),f2=qu(jn,x2*505+y3),f3=qu(jn,x3*505+y1);Wj l1=qu(lk,x1),l2=qu(lk,x2),l3=qu(lk,x3);H VU A=(VU)(f1+f2+f3),qC=(VU)(l1+l2+l3);Wj po=qu(TO,qE),pp=qu(TP,qE);VF m6=rm+fz(W0(A&(VU)qP)-W0(qC&(VU)qP))*sf-fz(W0(A Wb-W0(qC Wb)*2e-6f-(fz(qu(TO,K)-po)*fz(qu(TP,qI)-pp)-fz(qu(TP,K)-pp)*fz(qu(TO,qI)-po))*cf;if(w.q3)m6+=pf*fz(qu(Jo,qO)-qu(Jo,qG)Q6 st){ok&=m6+sc>fy;m6+=st*(wx(x1,y2,f1)+wx(x2,y3,f2)+wx(x3,y1,f3)-wx(x1,y1,l1)-wx(x2,y2,l2)-wx(x3,y3,l3));}*Yl(wf+t)=m6;z4[t>>3]=m7(ok&(m6>fy));}}Qm<ns;t+=8){for(D f=z4[t>>3];f;f&=f-1 Q wf[t+Up(f)]<=E(jz)-1e-6f)O Yp q=t+Up(f),i=ci[q],j=cj[q],k=ck[q],a=I K8,b=L K8,qG=I a,k),qO=L b,k),qM=a+b+k-qG-qO;Yp xi=i?qK[i-Ko,yi=i<N?qK[i]:N,xj=j?qK[j-Ko,yj=qK[j],xk=k?qK[k-Ko,yk=k<N?qK[k]:N;H ll po=TO[i],pp=TP[i];qx h;h.a=qG;h.b=qM;h.c=qO-1;h.dC=(TO[k]-po)*(TP[j]-pp)-(TP[k]-pp)*(TO[j]-po);Zj e1=qd[xi][yj],e2=qd[xj][yk],e3=qd[xk][yi],A=e1+e2+e3,qC=Vi[xi]+Vi[xj]+Vi[xk];h.v7=S(A&Yx-S(qC&Yx;h.v8=S(A Wb-S(qC Wb C m6=uq+h.v7*Xn-.000002*h.v8-h.dC*Kj;S d=w.z9(h)C b5=0;if(zz.zh Q m6+qa*d+.72*zy<=jz)O m6+=b5=zz.y9(xi,xj,xk,yi,yj,yk,e1,e2,e3,Vi[xi],Vi[xj],Vi[xk])B m6+qa*d<=jz Wc p=Hs,h,d,Yq z){U m6<=qa*z+jz;}Q6 p==w.qy||m6<=qa*p+jz Ur f4=uq+x5(s,h,1,qf)+b5;Y jw=f4-qa*p;if(jw<=jz)O array<ll,3>xe{Uv+h.dC,s.Gi+h.v7,s.Ei+h.v8}Z ix=q6;Vh ix<=zd&&m1[ix]!=xe)ix++X ix<=zd)O if(jw>0 Q ye.bx(s,h,jw)||!qk(s,h))O M b6=kk.kd(s,h,g)X q6&&jq){--jq;if(xh(s,w,h,p*qa,U0(b6);Yd}}kk.wb(b6);yb(s,w,h,p);Yd}{M n0=Yq x,S y,Zj e Q x==N||y==N)U 0.;Y q=Wu U2 q-(e&Yx*Xn+Hj*((e Wb*.001);}C cy=L{n0(xi,yj,e1),n0(xj,yk,e2),n0(xk,yi,e3)});jw+=I we,y7*cy)X jw<=(pn?Xq:qj)Wc x=qK[qG],y=qK[qO-1]X nm-fu[x][y]<vc)jw-=y8*zy;if(jw<=(pn?Xq:qj)||!qk(s,h))O if(jw>qj Q pn)vd=ur,Xq=qj,kf=yg;qj=jw;ur=h;yg=f4;gy=x;gz=y;}Xv h.a!=ur.a||h.b!=ur.b||h.c!=ur.c){vd=h;Xq=jw;kf=f4;}jz=L jz,(pn?Xq:qj)-we);}Jc ur.b){b4::wa fj=kk.kd(s,ur,g)X xh(s,w,ur,yg,U0(
fj);Yd}fu[gy][gz]=nm;if(vd.b&&!ks){ks=Hi;b4::wa fj=kk.kd(s,vd,g)X xh(s,w,vd,kf,U0(fj);Yd}}}}qx m8;m8.a=Vb;m8.c=X6;m8.b=nw[1];m8.dC=-Ud;m8.v7=-m.v7;m8.v8=-Q0;yb(s,w,m8,-v);m3={xt,ye.at,nv};W}Zy m9{S wy=0,n P,zo P;Zz jo(Z6){++wy;R Z5{Hl=Xk,v=X0(Vl)X n[u]&&zo[u]==v)n[u]++;Yw n[u]=1,zo[u]=v;}}Y zh Yj Jb n[a]&&zo[a]==b?Jn Y(n[a])/L wy,1)):0.;}}xr;Zy wg{using b7=Zn;T Ja qP=3841,qL=8192,K=12288,qI=4096;Zy Arc{X3 v,kb;Hn b8{S hn,qs;Y wf;Hn ho{b7 xe;S ta;ll yl;b7 re;Hn Map{ho vz[qP+1]Z qn=Jm jd[qL]={};Xp W3[4][qI],qs[4][qP+1];Zz xv(){qn=0;Us(jd,0,Y1(jd));Us(W3,0,Y1 W3)Qx qg(b7 x){D g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Vh jd[g]&&vz[jd[g]].xe!=x)g=(g+1)&(qL-1)U2 g Qx jg(b7 x,b7 re=0 J&i=jd[qg(x)]X!i){i=++qn;vz[i]={x,-1,0,re}V b=0;b<4;b++Jl&w=W3[b][(re>>(b*12))&(qI-1)];qs[b][i]=w;w=i;}}U i;}}tb[2];b8 g0[2][K];Arc td P[K];Xp p[qP]P;b7 xe Xj,w3[qP],tag P,te[qP]Z n=Jm size=3840;Y qw=0.283,qs=qw;wg(){RNG r(93979)V z=0;z<512;z++){xe[z]=(Wn&~511ull)|z;if(z<505)tag[z]=Wn&~(b7(qI-1)<<((z&3)*12));}}Zz nd(Z6,Y q0 Q q0<qs||n>=size||n>=qP-1)U;Xz(F.Vf,N,p[n++]);qs+=(.985-qw)/size Wy us(Ye,Y jm,S ym=0,Y qf=1.){Xz(F.Vf,N,p[n])Z r=n+1-ym Y3(w3,r,0)Y3(te,r,0);Map*x=tb,*y=tb+1;b8*u=g0[0],*v=g0[1];x->xv();x->vz[x->jg(0)].ta=0;u[0]={N,-1,0}C jx=Wf;Y qj=Q5;S end=-1,hp=-1;Y zn=0;M w=[&]Yj{Zj h=qd[a][b]U2(h&Yx*jx-(h Xt;}Z by[qP]V Z5{if(!(k&3)&&Z4>jm)Y0 y->xv()V j=0;j<r;j J0 v=p[j+ym][k];w3[j]^=xe[v];te[j]^=tag[v];by[j]=y->jg(w3[j],te[j])Qx q=Jm br=Xk,yy=k?F[k-Ko;zn+=w(yy,br)Wx[k]*xn[br]*qv*qf;R h=1;h<=x->qn;h++){ho&xf=x->vz[h]X xf.ta<0)O R b=0;b<4;b++)R t=y->W3[b][(xf.re>>(12*b))&(qI-1)];t;t=y->qs[b][t]){b7 q4=xf.xe^y->vz[t].xe;S z=q4&511 X(z&3)!=b||z>=N||q4!=xe[z]||lo[z]>k||hi[z]<k Ur f4=-1e30;S arg Yu i=xf.ta;i>=0;i=u[i].qs U4 f=u[i].wf+w(u[i].hn,z)X f>f4)f4=f,arg=i;}f4-=xf.yl*xn[z]*qv*qf;ho&to=y->vz[t];to.yl=xf.yl+qR[z]X q>=K)O td[k][q]={(X3)z,(X3)arg};v[q]={z,to.ta,f4};to.ta=q;if(t==by[r-1]J zo=Vl<N?F[X9:N;Y f=f4-zn+w(z,zo)-w(br,zo)X f>qj)qj=f,end=k,hp=q;}++q;Jc!q)Y0 Uj(Jd;Uj(x,y)B end<0)U;M ps=F;Yn=end;k>=0;k--Jl a=td[k][hp];hp=a.kb;ps[k]=a.v B za(ps)&&d4(ps)>s.qD()+Q5 Q xz(ps)<=qQ)s.xv(ps),U1 Xv qf<2.5&&Z4<jm)us(s,jm,ym,qf==1.?1.5:2.5);}}};T wg wz;Zy Flow{Zn wh P[8]={};Xp kb P={},k9 P={}Z wi=Ws yb=1.,hq=1.,ut=1.,uu=-1.;Zz pw(Z6,Y qr J hr=0,jg=0,g1 Yu Z5{Hl=Xk,v=k==Uc?N:F[X9;Zn&jd=wh[u][v/64],h=Ji(v&63);hr+=v!=kb[u];jg+=!(jd&h);jd|=h;g1+=I 12,abs(k9[u]-k));k9[u]=k;kb[u]=v B++wi==1)U;Y z=hr+.03*N;yb+=.2*Q8(hr)/N-yb);hq+=.2*(jg/z-hq)C tf=Xu g1/(9.*z)-(1.23-.46*qr),-.55,.55);ut=exp(0.5625*tf)C n5=hq;if(uu<0&&qr<jp&&qr>=.18&&n5<0.07){uu=qr;jp=qr;}}}vq;Zy tj{S yo=1,n6=12,g3=5;S g4=2048,ug=5;Y uv=.35,qw=.28;Zy tk{ll q5;Y xe;S w8,jw,g5,q4;Hn ht{tk a[16]Z n,n7;Zz cx(tk q J j=n++;Vh j&&a[j-1].xe<q.xe)a[j]=a[j-1],--j;a[j]=q;}Hn f5{qx m;S hu=0,q4=Ws zm=0,xe=0;};Xd n9(Y amp,D ud,Hl,Qi amp*y6[((ud^D(u*509+v))*0x9e3779b9u)W7];}Yh cb(Z6,H qb&w,S h,Vk,Y xa,Y f6,D ud,f5&ps){ht x9[41],zs[41]Z wj[2]={};X4 jx=Wf J2 b9=j6+s.G>=1.;Yp f=F[h-1],t=F[h];D z3=qd[f][t]V zk=0;zk<2;zk J0 n=zk?N-h:h;M cd=zk?zs:x9;R ve=0;ve<=I n-1,n6);ve J0 i=zk?h+ve:h-ve;Hl=zk?Vj:Ql X Ue(u,h-1+zk)>8||(!ve&&yo==2))O M&q=cd[wj[zk]];q.n=0;q.n7=u X!ve)q.cx({0,0,h,0,0,0});Yw R j5=1;j5<=I n-ve,g3);j5 J0 c=zk?i+j5:i-j5;qx m;Vb=zk?h:c;V9=i;X6=(zk?c:h)-1 X!qk(Xs)Y0 S q4=Hs,m,w.z9(m),[]Vn{W}Q6 q4==w.qy Wc p=c?Ki-Ko,d=c<N?Ki]:N;D vp=qd
[p][d]+qd[Ql][Vj];D x8=zk?qd[p][t]+qd[Ql][d]:qd[p][Vj]+qd[f][d]Z g=S(x8&Yx-S(vp&Yx,r=S(x8 Wb-S(vp Wb;ll db=(Yi[Uk]Wx Qe*(Ym[i]W5[Vb])-(Ym[Uk]W5 Qe*(Yi[i]Wx[Vb]);q.cx({db,g*jx-r*.000002-db*Kj-q4*qa,c,g,r,q4})B q.n)++wj[zk];}}Qn<wj[0];a++)R b=0;b<wj[1];b++Jl&x=x9[a]Ke&y=zs[b]Z u=x.n7,v=y.n7 X(u==f&&v==t)||(yo==3&&u!=f&&v!=t))O D e=qd[Vm Z g=S(e&Yx-S(z3&Yx,r=S(e Wb-S(z3 Wb C tl=g*jx-r*.000002+xa;Y tn=n9(f6,ud,Jd C vf=Qz;Z7<x.n;Xr{M&l=x.a[i]X b9&&l.xe+y.a[0].xe<vf)Y0 Qj<y.n;j++Jl&z=y.a[j]X b9&&l.xe+z.xe<vf)Y0 qx m;Vb=l.w8;X6=z.w8-1;V9=Qd+1;m.j=X5;m.v7=g+l.jw+z.jw;Q0=r+l.g5+z.g5;Ud=l.q5+z.q5;S q4=l.q4+z.q4;Y d=Qk,1,qf)-qa*q4;if(d+xa<=0 Ur q3=d+xa+tn;if(q3>ps.xe)ps={m,h,q4,d,q3},vf=Qz;}}}U ps.hu!=0;}Xc dd(W1,H f5&ps Jl&m=ps.m;S h=ps.hu;M b=F.Zv X V9<h)rotate(b+Vb,b+V9,b+h)X m.j>h)rotate(b+h,b+m.j,b+Uk);J4 Uq);w.jo(s,m,ps.q4);}Yh g6(W1,RNG&r,Vd qa J h=1+Vr(Uc)X xw&&Vr(8)<ug)h=I Uc,Yv[uf[Vr(xw)]]+1);f5 a;D ud=Wn X!cb(s,w,h,Wl,vw[ud&4095]/zx,uv/zx,ud,a))W dd(s,w,a)X!w.q3)U1 Yd}};Xc jh(Z6){Qn<N;++a){yz[a]=-1e9;R c:q9[a])yz[a]=L yz[a],sv(a,c)Ve(a,c)-k3*vn[c]);}}Xc ce(W1,D qe){xd=!xd;Uj(qR,xn);Uj(ji,z7);Uj(ku,km);reverse(p5.Zv,p5.V6);Y2 J l=lo[i];lo[i]=Uc-hi[i];hi[i]=Uc-l;yv[i]={S(qR Qe,Qw};Uj(v9[i],vn Qe;xc[i]Yu j=0;j<i;j++){Uj(SR[i*N+j],SR[j*N+i]);Uj(va[Vt,va[j]Qe;Uj(bn[Vt,bn[j]Qe;Uj(qo[Vt,qo[j]Qe;Uj(fu[Vt,fu[j]Qe;}}Qm<X8;t J0 a P Y3(a,N,-1)Kd{S v=Vv[t]X v>=0)a[v]=u;}W4 Vv[t]=a[u];}qh.vu()Ke g7=[&](qc&x){reverse(x.p.Zv,x.p.V6);x.U9;};Uj(zg,zl)X xr.wy){m9 md{};md.wy=xr.wy Y3(md.zo,N,-1 Vx a J0 b=xr.zo[a]X b>=0)md.zo[b]=a,md.n[b]=xr.n[a];}xr=md B vq.wi J vp P Y3(vp,N,N Vx a++){vp[vq.kb[a]]=a;vq.k9[a]=Uc-vq.k9[a];}Xz(vp,N,vq.kb Vx a++){vq.wh[a][N/64]&=~(Ji(N%64))V b=0;b<a;b++Jl&x=vq.wh[a][b/64]Ke&y=vq.wh[b][a/64]X((x>>(b%64))^(y>>(a%64)))&1)x^=Ji(b%64),y^=Ji(a%64);}}}g7(s);g7(xq);w.xv(s)V Z5 Jo[X9=Jo[k]+w.qO[k];Z7<wz.n;Xr reverse(wz.p[i],wz.p[i]+N)Z df P,dh P;W4{S a=Qc,b=Wd V v:ji[u])a=L a,X5+1)V U7)b=I b,X5-1);df[u]=a;dh[u]=b;}X4 y9=.47,dis=.65,q5=.72;W4 Xx)if(qo[Vm>-100. J i=Qd,j=X5;M wk=Yq a,Jj,S d J q8=k-(d<k)C u7=Y((Yi[k]Wx[d])*xn[a]-(Ym[k]W5[d])*qR[a])*qv;S ka=L 0,L df[a]-q8,q8-dh[a]))U2 q5*Xu u7,-.4*zy,2.*zy)+dis*zy*Jn.24*ka);}C r7=I wk(u,j,i),wk(v,i+1,j));qo[Vm=sv(Jd*s.qm-Hj*rv(Jd-.075*bn[Vm-y9*(r7+zy*.55*abs(i-j)/N);}ju(H5);s.U9;xq.U9;jh(s);k5(s)Xi Ja v0=32,wl=5;T Xg Y w0=.29,tq=1.3;Kf hv(W1,RNG&r,Vd qa Wa=Vr(N)X xw&&Vr(3)Jz)u=uf[Vr(xw)]Z v=ph[u][Vr(32)]X7;if(Vr(3)Jz&&nr[u]){v=u;u=my[v][Vr(I nr[v],5))]Qx b=Qd+1,c=X5 X b+2>c)Wi l=I b,1+Vr(wl)),q=I N-c,1+Vr(wl)Q6 Vr(2))l=zl[u]X Vr(2))q=zg[v]Z a=b-l,d=c+q;if(a<0||d>N)Wi fh=L{b+1,Qc-4,U8-5}),fi=I{c-1,Wd+6,U6+5}Q6 fi<fh)W ll qG=Wo,qB=Yi[d]Wx[c],qK=Wp,qJ=Ym[d]W5[c]Z Va[d-1],i=a?Ho-Ko,j=d==N?N:F[d],f=F[b],t=Ki-1];D jg=qd[i][f]+qd[t][j]+qd[Vm;D sub=Vi[i]+Vi[u]+Vi[t]+Vi[y]C ui=tq/zx;Y qj=0;tj::f5 ps;R h=fh;h<=fi;h J0 k=F[h-1],z=F[h];D A=jg+qd[k][x]+qd[y][z],B0=sub+Vi[k];qx m;Jq=b;m.j=c;X6=d-1;m.v7=S(A&Yx-S(B0&Yx;Q0=S(A Wb-S(B0 Wb;Ud=(Yi[h]Wx[b])*qK-(Ym[h]W5[b])*qG+(Ym[c]W5[h])*qB-(Yi[c]Wx[h])*qJ;Y kf=vw[Wn&4095]*ui;Y rg=m.v7*Wf-Q0*2.e-6-Ud*Kj+kf;if(rg+qa*w.z9(m)<=qj)O qx p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;M no=[]Vn{W}Z x9=Hs,p,w.z9(p),no)X x9==w.qy Wc zs=Hs,p2,w.z9(p2),no)X zs==w.qy Ur q4=Qk,1,qf)+kf-qa*(x9+zs)X q4<=qj||!qk(s,p)||!qk(s,p2))O qj=q4;ps={m,h,x9+zs,q4,q4}B!ps.hu)W tj::dd(s,w,ps)X!w.q3)U1 Yd}Zy
Drift{X3 hw[32]P;S at=Ws ts=-1;Y pw(Z6,S n,Y f7,S jr,Y vg,Y je J v1=0,xt=at++%n;Y2 Wa=Vj,v=X0(i+1);v1+=hw[xt][u]!=v;hw[xt][u]=v B at<=n)U 1.;Y v2=(v1+.05*N)/(jr+.05*N)C br=(N*(1.-exp(-vg*8192*n*.46/N))+.05*N)/(f7+.05*N)C rel=Xu v2/br,.35,2.5)X ts<0)ts=rel;ts+=.17*(rel-ts)U2 pow(ts,je);}}tt;Zy Purse{Y c P,p P,g8 P,bb P;Zz x8(){Xz(v9,N,g8);Xz(vn,N,bb);Xz(v9,N,c);Xz(vn,N,p)Wy tu(){Xz(g8,N,v9);Xz(bb,N,vn)Wy cg(Z6 U4 xx=.05;Y uk=.92;Y kl=.1;R i=1;i<N;i++Wa=Ql,v=Vj;D q=qd[Vm C ch=(q&Yx*Xn-(q Xt;Y c2=ch-c[u]-p[v]C d=xx*Xu c2,-zy,zy)C r=.5;c[u]+=r*d+kl*xx*(g8[u]-c[u]);p[v]+=(1.-r)*d+kl*xx*(bb[v]-p[v])J1 y=0;Y2){v9[i]=g8[i]+uk*(c[i]-g8 Qe+y*.5;vn[i]=bb[i]+uk*(p[i]-bb Qe+y*.5;}}}vh;Zy hx{Y vi=-0.9926;Yh cl(Vp,Y rg,Y xa,Y q0,Vd yp,Yh hy,H qb&w,Y qa Q rg+xa<yp-1.78*zy)W M xg=K0=qd[x][y]K1)/zy;};Yb=Uk;Y d0=xg(a-1,b),d1=xg(b-1,c),d2=xg(c-1,a)C h=L{d0,d1,d2}),g=d0+d1+d2-h-I{d0,d1,d2})C q=(rg+xa)/zy;Y xe=(0.37025)*(1.)+(0.1487)*(q0)+(1.2146)*(1./(zx*zy))+(0.09235)*(Jn xa/zy))+(0.4611)*(I 2.,q))+(0.2091)*(h)+(-0.895)*(g)+(-0.2493)*(Xu Ud*Kj/zy,-1.,1.))+(-0.46725)*Q8(q0>=jp))Ke wv=K0=Vi[x]K1)/zy;}C p0=wv(a-1,a),p1=wv(b-1,b),p2=wv(c-1,c);xe+=(1.4348)*(L{p0,p1,p2}));xe-=(0.273175)+.9926;Yh tv=xe>=vi;vi=Xu vi+.0022*(tv-(.72*(.45+q0))*hy),-6.,2.)U2 tv;}}f8;Xd yq=.5,tw=1;Xc cm(Ye,Uu,Y q2,Y uv=Uo,Y mu0=Hh U4 iq=yq>0||uv<.5?s.qm:1/j8;if(uv>.5&&N>=50)jl(iq);vh.x8();zz.xv()C vj=.12;X4 g9=0.11,tx=1,ty=0.982,CH=0.059,hz=.058;Yp yo=1,kj=4,ug=6;X4 cn=1.82*(uv>.5?tw:1),w1=.35,h0=0.747;gk=2;gl=.6;Y qq=1./j8;jb=29000/(qq*100+Hj);Xw++i){xc[i]Yu Z1++j)va[Vt=S(jb*(qq*sv(K8-Hj*rv(K8));}jb*=qv;X4 ea=0.874,ms=1.4,rho=.27,cp=.05;Y ts=-1;S uw P;Y2)uw[Vj]=X0(i+1)Z tz=8;Yp eb=256;bt=1.18;vx=1;gq=7;bu=5;if(N>=50)for(Y&d:y6 U4 u=(Vq(1048576)+.5)/1048576.;d=-log(-log(u));}y7=.82;mz=.34;m0=.7;zy=Q1,iq);pl=12;un=1.63;bw=30;m2=5;jp=.039;X4 cq=0.76,ec=1,f9=1.5;Yp me=8;y8=.30;vc=3;X4 ed=2.52;nl=m2;if(nl&&N>=50)zq()C qr=0;X4 h2=ed*1.875,dj=.018;Yp ee=7;um=4;pk=6;mp=4;mr=r8;Z7<4096;Xr vw[i]=-log((i+.5)/4096.);c9=13;pd=4;mm=2;r8=6;mo=6;ga=1.5;yy=.06;gc=.05 J2 t1=N>=20,qz=uv>0.5;if(qz){X8=qh.qg=0 Y3(zg,N,1)Y3(zl,N,1)J1 zi=zy;Y T0=t1?zi*(qz?0.38:0.135):uv*k6(s,zb,1)C h3=t1?zi*0.055:T0*1e-4;Y zx=Uo/T0,h4=Hh;long zo=Ws qw=Z4 X uv>.5)qw-=yq/(1-yq)*(q2-qw)C cr=Uo/L 1e-9,q2-qw);U1 long z2=0,q7=0;qb x7;qc ef;Y t2=Yk;S eg=0 Zg H M&jd:z7)eg+=S(jd Y7);H D qe=N<50?0u:(4*eg<N?6:13);Yp fq=15-yo;if(qe)ml(qe),s.U9;F.reserve(N+16);Yh kg=W9&&Uv<=qQ;if(kg){fill_n(x7.zj,N,4);x7.xv(s);x7.z6=Hi;W4 if(Qc||Wd!=Uc)x7.z6=Zo}Y py=Uo;S zr=0;X4 wm=(W9)?jv(s):Hh;Y qa=Hh,qf=Uo;M j2=[&](){kg=Zo if(!Wm)U;M p=v6(F)X za(p)&&xz(p)<=qQ)s.xv(p);Yw s=xq;Wm=0;U1}Z pz=0,h5=0,eh=Ws v3=.625;Y wn=.385;Xg Y h6=.92,t3=1.1,t4=.28;Ja ba=15;RNG ct(zb.s^0xd6b88aa9476ULL);T tj bc;RNG t5(zb.s^0xabb195c18ULL)Zg;;q7++Q(q7&255)Jz U4 t=Z4;nm=1+vc+S(q7>>10)Jg*cr;qr=q0;pl=q0<.44?12:12;tz=q0<.42?10:11;mm=3+(q0<.45?-1:1)*1;if(kg&&q0>=wn&&q0<.956&&!(q7&16383)){wn+=.25;vj=q0;vh.tu();ce(s,x7,qe);zv.xt();vh.x8();t2=-1e20;M t6=[](M jd J kb P Y3(kb,N,-1);Y2)if(jd[i]>=0)kb[jd[i]]=i;Xz(kb,N,jd);};t6(uw)Uf<I ba,tt.at)V1 t6(tt.hw[k])B kg&&q0>=vj){vj=q0+.052;if(q0>=.12&&q0<.959)zz.jo(s,q0);Yw zz.zh=0. B kg&&q0>=w0&&!(q7&(v0-1)))Qj<L 1,256/v0);j++)z2+=hv(s,x7,zb,zx,Wl)X kg&&bc.yo&&q0>=bc.qw&&q0<.982&&!(q7&(bc.g4-1))&&bc.g6(s,x7,t5,zx,Wl))++z2;if(W9&&q0>=.08+xr.wy*.15)xr.jo(
s)X W9&&!(q7&16383))vq.pw(s,q0)X W9 Q!wz.n&&q0>=wz.qs){vh.tu();jl(s.qm);ju(H5);vh.x8();}wz.nd(s,q0)B W9&&q0>=v3&&q0<.975&&!W2){v3+=.085;qc b=xq;Y f=k7;wz.us(b,q2,L 0,wz.n-960)Q6 k7>f+Q5&&k7-s.qD()+qa*Wm>(qf-1)*(xq.q5-Uv)*qv){s=xq;s.U9 X kg){Wm=0;x7.xv(s);}Jc N>=20&&(q7&16383)Jz Q!q7||(q7&Xm==0)jh(s);k5(s)B qe Q q0>=.03 Q!(q7&4095))vh.cg(s)B K9)j9(s,zb)X qz&&(q7&4095)Jz U4 f=s.qD()-qa*Wm;if(f>t2){ef=s;t2=f B(q7&(zv.x4?32767:Xm)Jz Q zv.x4&&X8==16 Q!(pz%8))qh.qg=12+eh++%4;Xv!(pz%2))qh.qg=6+h5++%6;Yw qh.qg=pz/2%6;}pz++;qh.nd(ef,t2);zv.xt();t2=Yk;Jc(q7&511)Jz Wa=U5 q7>>8)%N);mh(s,u);mh(s,(u+1)%N);ul(s,u);ul(s,(u+1)%N);mj(u,qe);mj((u+1)%N,qe)B qz)qf=Uo+w1*wm*L Hh,Uo-q0/h0);Xv mu0>Hh)qf=Uo+mu0*L Hh,Uo-1.2*q0)B kg U4 u=q0/ty;if(u>=Uo)j2();Yw{if(q7&&!Wm)++zr;if(q7&&K9){py=Xu py*exp(.10*(CH*.18-zr/32.0)),.04,4.0);zr=0 X!x7.z6&&(q7 X7)Jz)x7.ng(s);}qa=zi*.075*.25*py*pow(2.0/.075,u*u);Jc t1&&q7&&K9 U4 h7=(z2-zo)/8192.0;Y ei=qe&&qz?hz:0.01;Y vg=cn*(qe?1.2:Uo)*(qz?0.019:0.003)*pow(ei,q0*(1+g9*(1-q0))*tx)Z p3=0;Y2 J&h=uw[Vj],v=X0(i+1);p3+=h!=v;h=v J1 f7=N*(1-exp(-ms*vg*8192/N))C v2=p3/(f7+.02)X W9){v2*=vq.ut;if(q0>=t4)v2*=t3*tt.pw(s,ba,f7,p3,vg,h6)B ts<0)ts=v2;ts+=(v2-ts)*rho;Y xx=Xu-cp*log(.025+ea*ts+(1-ea)*h7/(vg+1e-6)),-.06,.06);h4=Xu h4+xx,-1.8,Uo);zo=z2;}zx=Uo/(T0*pow(h3/T0,q0)*exp(h4));}kc=un/zx;qx m;Y zn=-1;if(qe&&q7%eb==0 Q!mw(We,zx,qf,kg?qa:0,zn))O}Xv qe&&(zb.s>>60)<(D)yo Q!((zb.s&7)?gm(We,kj,ug):r4(We,kj,ug)))O}Xv qe&&U5 zb.s>>60))<yo+fq Q Vn(zb.s>>48&15)<tz Q!fan(We,zx,Wl*I 10,Wm),zn))O}Xv!gj(We))O}Xv!pe(We,qe)Ur d=Qk,1,qf)X kg){d+=zz.jg(Xs Z vp=x7.z9(m)C xa=Jh;M t7=[&]Q8 yp Q V0||qr<dj)U;Y ux=xa*(ed+qr*qr*h2)X qr>=jp+.01&&d+ux<=yp&&U5 zb.s>>34)&15)<me Q d+ux+f9*zy<=yp&&d+xa+1.78*zy<=yp)U;M xg=[&]Yj{if(a<0||b>=N)U 0.;S Va[b];Zj e=qd[x][y]U2 Wu-(e&Yx*Xn+(e Xt;}C cy=L{xg(Vb-1,V9),xg(X6,Vb),xg(V9-1,Uk)});ux=ec*ux+cq*cy B f8.cl(s,m,d,xa,qr,zx,qf,yp,d+ux>yp,x7,qa)&&qk(Xs){zd=qr>=jp?pl:0;if(xh(s,x7,m,d+xa,Wl,zd)){ye.kd(s);++z2 X!Wm)U1}}}X d+xa+qa*vp<=0){t7(0);O}M x6=Yq x){U d+xa<=qa*x;}Z q4=x7.jf(s,m,vp,x6)X q4==qb::qy||x6(q4)Q!V0&&qr>=dj J z0=F[Vb],z1=F[V9]Z pay=x7.z6?0:x7.qo[Vb]*x7.qt(z0,Vb+Uk-V9)+x7.qo[V9]*x7.qt(z1,Vb);t7(qa*(pay-vp));}O}if(ye.bx(s,m,d+xa-qa*q4))O if(!(V0==2?uh(Xs:V0?x0(Xs:qk(Xs)Q!V0&&S(zb.s>>50&15)<ee&&r9(s,m,x7,xa,Wl,zb)){z2++X!Wm)U1}O}if(!V0){Yh ej=Zo if(qr>=jp&&qr<=.953&&d<qa*q4){zd=pl;ej=xh(s,x7,m,qa*q4,Wl,zd)B!ej)yb(s,x7,m,q4)Wz{zu(Xs;x7.jo(s,m,q4);}ye.kd(s)Wz{if(d<0&&d+(Jh)<=0)J7;}z2++X!Wm&&(d>0||kg||qf!=Uo)&&Uv<=qQ)U1}vh.tu();j2();U1 xw=0 Xi uint16_t uy Q9;Xe j3=0;Q7 dk Yj{if(a<0||b<0||a>=N||b>=N||!j3)U Hh;U I Uo,Y(uy[a][b])/j3);}LX Xc t8(Ye,Y q2){Yg>v4(N),uz(N);Yh j4=Hi;Vh j4&&Z4<q2){j4=Zo Qn<N&&Z4<q2;a++)R j5=1;j5<=4;j5++)R h8=0;h8<2;h8++)R d=1;d<N;d++){qx m;V0=0;if(h8==0){Jq=a+j5;X6=V9+d-1 Wz{V9=a;X6=a+j5-1;Vb=a-d B Vb<0||X6>=N||V9>X6)Y0 xo(Xs X Qk,1)>Q5&&xp(Xs){zu(Xs;j4=Hi;Jc Z4>=q2)Y0 Xw++i J fs=N,lp=-1;R v:z7[Vj])fs=I fs,X5)V u:ji[Vj])lp=L lp,Qd);v4[i]=fs;uz[i]=lp;}Qn+2<N&&Z4<q2;++a J x=Ho],h9=I{Uc,hi[x],v4[a]-1})V c=a+2;c<=h9;++c J y=Ki]X lo[y]>a||uz[c]>=a)O qx m{};V0=1;Jq=-1;X6=c;vt(Xs X Qk,1)>Q5&&jt(Xs){zu(Xs;j4=Hi;Y0}}}}U1}Xc fk(qc&xl,Ut&vs){qc xm;xm.xv(vs);Yh t9=xl.q5>qQ?xm.q5<xl.q5:xm.q5<=qQ&&xm.qD()>xl.qD()+Q5;if(t9&&za(vs)){xl=std::move(xm);qp(xl);}}HX AI VF sa(Uw s){VF a[4];Z7<4;Xr a[i]=Yf(s[2*i],s[Je{0,8,1,9,4,12,5,13})+
Yf(s[2*i],s[Je{2,10,3,11,6,14,7,15});Z7<2;Xr a[i]=Yf(a[2*i],a[Je{0,1,8,9,4,5,12,13})+Yf(a[2*i],a[Je{2,3,10,11,6,7,14,15})U2 Yf(a[0],a[1],VI{0,1,2,3,8,9,10,11})+Yf(a[0],a[1],VI{4,5,6,7,12,13,14,15});}AI Zz bd(E*o,Xf*t,Yp*ix,S n){Z7<n;i+=8)*Yl(o+i)=(VF)qu(t,*(Wj*)(ix+i));}AI VF sb(VF x){x=x>80.f?VF{}+80.f:x;x=x<-80.f?VF{}-80.f:x;VF t=x*1.44269504f;VI n=Yr(t+200.5f,VI)-200;VF r=(t-Yr(n,VF))*.693147181f;U(VF)((n+127)<<23)*(1+r*(1+r*(.5f+r*(.1666667f+r*(.0416667f+r*.0083333f)))));}AI VF se(VF x){VI i=W0 x;VF m=(VF)((i&0x7fffff)|0x3f800000),t=(m-1)/(m+1),q=t*t;U Yr((i>>23)-127,VF)*.693147181f+2*t*(1+q*(.33333333f+q*(.2f+q*.142857f)));}AI E hs(VF s){U s[0]+s[1]+s[2]+s[3]+s[4]+s[5]+s[6]+s[7];}AI E hm(VF s){E x=s[0]V i=1;i<8;Xr x=L x,s[i])U2 x;}Zy xu{E ek=50;T Ja qH=511;Qa qS Xj Xj,qF Xj Xj,vk Xj,es Xj,el Xj,fl Xj,qP[512*K4;E*al,*be,*g,*z3,*tm;Ux dm;S KS=0,K=0;Ys)S ra Xj,ca Xj;Y fa P,em P,xy=10,ke=1,zt P,rh P,qN[Hm,qJ[Hm,mu=1,cu=0,t0=Jm en=0,qg P,k0=-1;Yg>in[Hm,kn[Hm;Zy sg{S a,b;Ux f,h;};Zl<sg>pr;Ux eo,ep;S fb[Hm;Zz fc(Yp*p){qN[0]Yu Z5 qN[X9=qN[k]+qR[Ul];qJ[N]=0;Yn=N;k--;)qJ[k]=qJ[X9+xn[Ul]Wy bg(Y b){xy=b;Us(qS,0,Y1 qS);Xf c=xy*.01,d=-Hj*xy/ke;Y2){Qa x Xj V j=0;j<512;j++)x[j]=-80;R Zr x[j]=c*H3)-b;R Z1 j+=8)*Yl(qS[i]+j)=sb(*Yl(x+j))V j=N;j<512;j++)qS[Vt=0;qS[i][i]=0;}Z7<512;Xr Qj<512;j++)qF[j][i]=qS[Vt;nh=0 Wy bh(Y qm U4 u=100*qm;R Zr fa[j]*=ke/u;ke=u Wy qw(Y qm){ke=100*qm;Qh<=N V1 in[k]V8,kn[k]V8 U3 in[Qf].Z3 j),kn[Jp+1].Z3 j);Yg>fr;K Yu Z5{V2)fr.Z3 Zt)V Um Q fr.Y8)Zt=K++;Yw Zt=fr.back(),fr.pop_back();}}K=(K+7)/8*8;KS=K%256?K:K+8;Zm z=Zm(Wk*(N+1);dm.Xo 5*z+16,0);E*p=dm.Vf;p+=(-Ww)p/4)&7;al=p;be=al+z;g=be+z;z3=g+z;tm=z3+z;fb[0]Yu Zr fb[j+1]=fb[j]+(Jp-Qf+8)/8*8;eo.Xo fb[N]+8,0);ep=eo;pr.clear(Vx a++)R b:z7[a])if(hi[a]>=lo[b])pr.Z3{a,b,Ux((hi[a]-lo[a]+8)/8*8,1),Ux((hi[b]-lo[b]+8)/8*8,1)})Y3(fa,N,0.)Y3(zt,N,1.);k0=-1;}E at(Jj,S j)Jb al[k*KS+Ui*be[k*KS+Ui Wy er(){X4 u=mu*qv/ke;Xd pt[508],pq[508];pt[0]=pq[0]Yu Z5 pt[X9=pt[k]+qN[k],pq[X9=pq[k]+qJ[X9;fill(ep.Zv,ep.V6,0.f)Ke jg=Yq j,H Ux&v){E*x=&ep[fb[j]]V5 Zp<v Y7;i J3 a;Zw&a,&v[i],Kk a=se(a);VF b;Zw&b,x+i,Kk b+=a;Zw x+i,&b,Kk}}Zg M&e:pr)jg(e.a,e.f),jg(e.b,e.h)U3{S l=Qf,h=Jp+1;rh[j]=u*(Qg*(pt[h]-pt[l])+qR[j]*(pq[h]-pq[l]))/(h-l);em[j]=fa[j];Xf*x=&ep[fb[j]];E*y=tm+Zt;Yn=l;k<h V1 y[k*KS]=x[k-l];}Qa a0 Xj,a1 Xj,a2 Xj Y3(a0,512,-1e30f)Y3(a1,512,0.f)Y3(a2,512,0.f);cu Yu Z5{V2)a0[Ui=-1e30f,a1[Ui=a2[Zt]Yu Um)if(Kp>1e-3)a0[Ui=xy*(rh[j]+fa[j]),a1[Ui=xy*u*Qg,a2[Ui=xy*u*qR[j]X k<=k0)O Xf t=qN[k],q=qJ[X9;VF x=VF{}-1e30f,*b=Yl(z3+Uz*m=Yl(tm+k*Wk;Ju w=(Yl a0)[i]-(Yl a1)[i]*t-(Yl a2)[i]*q+m[i];b[i]=w;x=w>x?w:x;}E c=hm(x);cu+=c;Ju y=b[i]-c;b[i]=sb(y<-ek?VF{}-ek:y);}}}Zz jd(S r){bd(qP+r*KS,qF[ra[r]],ca,K)Wy ri(S c){Qa t Xj;bd(t,qS[ca[c]],ra,K)V Vw++)qP[r*KS+c]=t[r]J1 cv(X4*l,Y*gr){++en;Y z=cu;Yp n=K/8,s0=L k0,0)V Z1 j J3 x;Jr x[i]=j+i<N?E(xy*(l[j+i]-em[j+i])):0.f;*Yl(el+j)=sb(x);}Us(es,0,Y1 es)Y3(ra,512,qH)Y3(ca,512,qH)U3 if(Qf<=s0&&Jp>=s0)es[Ui=el[j],Kl=Km=j;R Vw++)jd(r)V k=s0;k<N V1{VF*Hv*G=Yl(g+Uz*b=Yl(z3+Uz*e=Yl es,s{}X k>s0||k0<0 Q k>s0)Ua:in[k])es[Ui=el[j];Xl)G[i]=b[i]*e[i]B k==s0){Xl)s+=Hq=k0<0?G[i]:(Yl vk)[i]Wz{V2)Hy+Zt*KS,0,K*4)V Um)Kl=j,jd(Zt);Uw qK=Yl(al+(k-1)*KS)V Vw J3 v[8]={};Xf*m=qP+r*KS;Xl,m J3 p=qK[i];v[0]+=*Yl m*p;v[1]+=V7+Js[2]+=V7+2*Js[3]+=V7+3*Js[4]+=V7+4*Js[5]+=V7+5*Js[6]+=V7+6*Js[7]+=V7+7*Wk*p;}s+=A[r/8]=sa(v)*G[r/8];}V2)Ha)V Um)Km=j,ri(Zt);}E t=hs(s);z+=log(t);t=1/t;Xl)Hq
*=t;}R c=0;c<K;c++)be[(Uc)*KS+c]=ra[c]!=qH;Yn=Uc;k>s0;k--){Ua:in[k])Ha)V j:kn[k])Km=j,ri(Zt);Qa et Xj;VF*A=Yl(be+(k-1)*Wk,*x=Yl(be+Uz*G=Yl(g+Uz*y=Yl et,s{};Xl)y[i]=x[i]*G[i],Hq=VF{}V Vw J3 b=y[r/8]X hs(b)Jz)O VF c[8]V q=0;q<8;q++)c[q]=VF{}+b[q];Xf*m=qP+r*KS;Xl,m+=8)Hq+=*Yl m*c[0]+V7+Wk*c[1]+V7+2*Wk*c[2]+V7+3*Wk*c[3]+V7+4*Wk*c[4]+V7+5*Wk*c[5]+V7+6*Wk*c[6]+V7+7*Wk*c[7];}Xl)s+=Hq;E t=1/hs(s);Xl)Hq*=t;Ua:in[k])Hy+Zt*KS,0,K*4)V j:kn[k])Kl=j,jd(Zt);}Us(fl,0,Y1 fl)U3 gr[j]=Kp>1e-3?-Kp:0,z-=xy*(Kp>1e-3?Kp*l[j]:0)V k=s0;k<=N;k++Q k>s0)V2)gr[j]+=fl[Ui,fl[Ui=0;Jk==N)Y0 VF*Hv*b=Yl(be+Uz*v=Yl fl,s{};Xl)s+=Hq*b[i];E t=1/hs(s);Xl)b[i]*=t;Jk>k0)Xl)v[i]+=Hq*b[i];}U z/xy Xi Ja qL=12;Y sH[qL]P,yH[qL]P,rH[qL]Z nh=Ws us(S fd,Y si U4 gr P,d P,l2 P,g2 P,f=cv(fa,gr),c2=0;M eu=[&](X4*a,X4*b U4 s Yu Zr s+=a[j]*b[j]U2 s;}V it=0;;it++){c2 Yu Zr c2+=fabs(gr[j]Q6 c2<si||it>=fd)Y0 Y aa[qL]Z m=I nh,qL);Xz(gr,N,d)V t=1;t<=m;t J0 h=(nh-t)%qL;aa[h]=eu(sH[h],d)*rH[h]U3 d[j]-=aa[h]*yH[h][j]J1 c=.5/xy;if(m J h=(nh-1)%qL;c=1/(rH[h]*eu(yH[h],yH[h]));}R Zr d[j]*=c;R t=m;t;t--J h=(nh-t)%qL;Y b=eu(yH[h],d)*rH[h]U3 d[j]+=(aa[h]-b)*sH[h][j]J1 gd=eu(gr,d),mx Yu Zr mx=L mx,fabs(d[j])Q6 gd<=0 Q!nh)Y0 nh=0;O}Y st=Jn 10/xy/mx),f2=Jm tr=0 Zg;tr<8;tr++,st*=.35){R Zr l2[j]=fa[j]-st*d[j];f2=cv(l2,g2)X f2<=f-1e-4*st*gd+1e-6*fabs(f))Y0}if(tr==8 Q!nh)Y0 nh=0;O}S h=nh%qL;R Zr sH[h][j]=l2[j]-fa[j],yH[h][j]=g2[j]-gr[j]C sy=eu(sH[h],yH[h]Q6 sy>Q5)rH[h]=1/sy,nh++;Xz(l2,N,fa);Xz(g2,N,gr);f=f2;}cv(fa,gr)U2 c2 Wy fe(E kl){T E c[K4,d[K4 U3{E*x=&eo[fb[j]];Xf*a=al+Zt,*b=be+Zt;Yn=Qf;k<=Jp V1 x[k-Qf]=k>k0?a[k*KS]*b[k*KS]:0;}Hp&e:pr){Yp a=e.a,b=e.b;if(zt[b]<=1e-3)O Yp la=lo[a],lb=lo[b],ha=hi[a],hb=hi[b];Xf da=1-zt[a]X zt[a]<=1e-3){fill(e.h.Zv,e.h.V6,1.f);O}E t=0,u=0,q=da,v=da;Xf*ma=&eo[fb[a]],*mb=&eo[fb[b]]Uf<=hb-lb V1 t+=c[k]=mb[k]/e.h[k]Uf<=ha-la V1 q+=d[k]=ma[k]/e.f[k];Xf ti=t>1e-9f?1/t:0,qi=q>1e-9f?1/q:0;Yn=L ha,hb);k>=la;k--Q k<=ha){E&f=e.f[k-la];f+=((ti>0?L 1e-4f,u*ti):1.f)-f)*kl B k>=lb&&k<=hb)u+=c[k-lb];}Yn=I la,lb);k<=hb;k++Q k>=lb){E&f=e.h[k-lb];f+=((qi>0?L 1e-4f,v*qi):1.f)-f)*kl B k>=la&&k<=ha)v+=d[k-la];}}}Zz yr(Y kl){Xd o P,p P;Qa a1 Xj={},a2 Xj={}V Z5{V2)a1[Ui=a2[Zt]Yu Um)a1[Ui=Qg,a2[Ui=qR[j];o[k]=Ul=0;Jk<=k0)O VF x{},y{},*Hv*qQ=Yl(be+k*Wk;Ju w=Hq*qQ[i];x+=w*(Yl a1)[i];y+=w*(Yl a2)[i];}Ul=hs(x);o[k]=hs(y)J1 t=k0<0?0:t0;Yn=k0+1;k<=N V1{qN[k]+=(t-qN[k])*kl;Jk<N)t+=o[k];}t=0;Yn=Uc;k>k0;k--){t+=Ul;qJ[k]+=(t-qJ[k])*kl;}}Y dn(S qB,S fd,Y si,E kl U4 e Yu r=0;r<=qB;r++){er();e=us(fd,si)X r<qB)fe(kl),yr(.8);}U e;}Hn sj{Kq>Zy St{Zn b[WN];E v,c3,qf;S zo;};T Xg E NO=-1e30f;Qa nt Xj,Oc Xj,BT[64][256],LS[513*K4 Z LK=0;D Wr P8[256][8];Xf*LP[513];Ux dq;E mb[513];Zl<Zl<D>>uw;Ux cs,z3;Zl<D>ci,ew,hk;Ux sk,p4;Zl<array<E,1>>dum;Y occ=.8;E eps=1e-4,wbe=1,ex=1;ll bi=0,ey=0,sm=0,ez=0,rj=Ws qj=-1,ds=0;Yg>dw,jc;Y vl=-1;Y jm=0,rs=0,rw=1e-9;S xs=80,RR=1,RS=5;Y RQ=0;Zl<Wr>bl;Y RT=3,kg=.3,kl=.6;Ux e0,rn;Qa L1 Xj Xj,L2 Xj Xj;Zz xv(){ftz()V m=0;m<256;m J0 n=0;Jr if(m>>i&1)P8[m][n++]=i Zg;n<8;)P8[m][n++]=0;}}Zz v5(H xu&G,S xf){Yp KS=G.KS;e0.Xb(Zm(Wk*(N+2)+8);rn.Xb(e0 Y7);T E y[K4,z[K4 U3{S l=L Qf,xf-1),h=Jp+1;if(l>=h)O E s=Jm n=0;Yn=h;k>l;k--Q k<h)s+=G.at(k,j);E q=I 1.f,L 0.f,s));y[n]=L q,eps);z[n++]=L 1-q,eps);}Z7<n;i J3 a;Zw&a,y+i,K7 y+i,&a,Kk Zw&a,z+i,K7 z+i,&a,Kk}Xl)e0[(h-i)*KS+G.Ui=y[i],rn[(h-i)*KS+G.Ui=z[i];}}Kq>OX Zz nj(xu&G,S qS){Yp K=G.
K,n8=K/8,n32=(n8+3)/4*4;LK=G.KS;K2.mu;uw.Xo N,{}Q6 qS>9999){Hp*v:{&cs,&sk,&p4}Kr(10*qS)Zg M*v:{&ci,&hk}Kr(10*qS);}v5(G,0);{Xf c=G.xy*.01,d=-Hj*G.xy/G.ke;Y2)R Zr L2[j][i]=L1[Vt=c*H3)-E(G.xy)Xi Zl<Qb>>z5,nx;if(qS>9999)Hp*v:{&z5,&nx}Kr(5*qS);z5.Xo 1,Qb>{});E qf Yu Zr qf+=Qg;z5[0].qf=qf;z5[0].zo=K;Ys)S ag[K4,ca[K4 Y3(ag,520,Kn)Y3(ca,520,Kn)C xg=.2,q6=30;E e4=0;Z7<512;Xr L1[Kn][i]=L2[Kn][i]=0 Y3(LS+K*LK,K,0.f)C t0=jm>0?Z4:0,dx=0;ll dy=bi;bl.Xo N+1,0)X xs)Yn=0,l=N;k+2<N V1 if(RQ>0?(Uc-k<=RQ*l&&l-(Uc-k)>=5)||l-(Uc-k)>=xs:(Vl)%xs==0)bl[k]=1,l=Uc-k;T Zn pm Xj[WN];Zn qL[WN];Yh pc Xj;Zy MQ{E sc;D id;};Zl<MQ>mq;R Z5{Ua:G.kn[k])if(ag[G.Ui==j)ag[G.Hz r=G.Zt;ag[r]=j;Qa t Xj;bd(t,L2[j],ca,K)V c=0;c<K;c++)LS[c*LK+r]=t[c];}R Xh)qL[w]Yu j:G.kn[X9)qL[G.Zt>>6]|=1ull<<(G.Zt&63);Xf Ts=G.qN[X9;H Zm n=z5 Y7;E ff=0;{S c=0 Qo<n;q+=1+n/64)ff+=z5[q].qf,c++;ff/=c B jm>0&&k>40&&!(k&7)&&bi>dy U4 now=Z4,ww=(now-t0-dx)/(bi-dy),x9=jm-now;R i=k;i<N;Xr if(bl[i])x9-=rs/rw*(N-i-1);qS=I 45000.,L 3000.,x9/(N-k)/L ww,1e-9)));}E e5=0,bj=0,dl Xj;Xf*be=G.be+k*G.KS,*K3 V Vw J0 j=ag[r];pc[r]=Zo if(j==Kn){nt[r]=NO;Oc[r]=dl[r]=0;O}E w=ly[r]-ex*E(G.xy*(G.fa[j]+G.rh[j]));dl[r]=ln[r]-w;e5+=w;Oc[r]=cc*qR[j];bj=L bj,Oc[r]);nt[r]=wbe*(be[r]>0?log(be[r]+1e-30f):-69.f)+dl[r]-cc*(Qg*Ts-E(qR[j])*Qg+qR[j]*ff)V Xh)pm[r][w]Yu p:ji[j])if(hi[p]>=k Q lo[p]<k)pm[r][G.qg[p]>>6]|=1ull<<(G.qg[p]&63),pc[r]=Hi;Yw nt[r]=NO;}}R g=0;g<n32;g++){E*t=BT[g];t[0]Yu m=1;m<256;m J0 l=Up(m);t[m]=t[m&(m-1)]+(g*8+l<K?dl[g*8+l]:0);}}z3.Xb(n)Y3(mb,K+1,NO);mq V8;ey+=n Qo<n;q++){Kv[q];H D Wr*y=(H D Wr*)s.b;E Kx,d Yu g=0;g<n32;g+=4)a+=BT[g][y[g]],b+=BT[g+1][y[g+1]],c+=BT[g+2][y[g+2]],d+=BT[g+3][y[g+3]];E x=s.v+e5+((a+b)+(c+d))-cc*(s.c3-Ts)*s.qf,dp=ff-s.qf;Zn m Yu Xh)m|=qL[Jv __builtin_expect(m!=0,0)J nf=0,r Yu Xh){Zn z=qL[Jv z)nf+=__builtin_popcountll(z),r=w*64+V3(z);}z3[q]=NO;if(nf==1)mq.Z3{x+nt[r]+LS[s.zo*LK+r]+dp*Oc[r],D(q<<9|r)});O}z3[q]=x;x+=L 0.f,dp*bj)X x>mb[s.zo])mb[s.zo]=x;}E Kc=NO,mk[513]V c=0;c<=K;c++Q mb[c]<=NO)O VF x=VF{}+NO;Hg*nz=(Uw)nt;H0+nz[i];x=y>x?y:x;}mk[c]=hm(x);Kc=L Kc,mb[c]+mk[c]);}Hp&x:mq)Kc=L Kc,x.sc);X4 zt=qS/(1-xg);Zm xx=max<Zm>(1,n/min<Zm>(2000,max<Zm>(200,qS/16)));E ba=-1e20f;if(Kc<=-1e25f){qj=-1;U;}M fg=[&]Ww q,E th,E*os,D*oi)AL{Kv[q];Xf bs=z3[q],dp=ff-s.qf,tp=bs+L 0.f,dp*bj);Xf*p=LP[s.zo]Z o=0 Zg;tp+p[0]>th;p+=24){VF sc=bs+*(Uw)p+dp*((Uw)p)[1];VI sl=((Wj*)p)[2],wd,ix=sl>>5;if(WN<=4){VI bb=*(H VX*)s.b;wd=Yf(bb,ix)Wz Jr wd[i]=((Yp*)s.b)[ix[i]]Z m=m7(W0(sc>th))&~m7(wd<<(31-(sl&31)));VB pb;Zw&pb,P8[m],8);VI pv=Yr(pb,VI);VF a=Yf(sc,pv);VI b=Yf(sl|S(q<<9),pv);Zw os+o,&a,Kk Zw oi+o,&b,Kk o+=__builtin_popcount(m);}U o;}V att=0;;att++,q6*=2){Xf wo=n*20<zt||att>4?-1e20f:Kc-q6;dq.Xb(Zm(K+1)*(K+16)*3+64);E*lp=dq.Vf;lp+=(-Ww)lp/4)&7;R c=0;c<=K;c++){LP[c]=lp;if(mb[c]>NO){Xf w8=wo-mb[c];Zy E2{E k;S r;}e[K4 Z m=0;Hg*nz=(Uw)nt;if(mk[c]>w8)H0+nz[i]V z=m7(W0(y>L w8,-1e25f)));z;z&=z-1 J r=Up(z);e[m++]={y[r],i*8+r};Jc m>24)sort(e,e+m,[](H E2&a,H E2&b){U a.k>b.k;});Yw R a=1;a<m;a++){E2 x=e[a]Z b=a Zg;b&&e[b-1].k<x.k;b--)e[b]=e[b-1];e[b]=x;}Qn<m;a+=8,lp+=24)Jr{Yh u=a+i<m;lp[i]=u?e[a+i].k:NO;lp[8+i]=u?Oc[e[a+i].r]:0;((S*)lp)[16+i]=u?e[a+i].r:0;}}Jr lp[i]=NO,lp[8+i]=0,((S*)lp)[16+i]=0;lp+=24 B n*20<zt){q6=60;Y0}p4 V8;T E os[1024];T D oi[1024]V5 q=xx/2;q<n;q+=xx Q z3[q]<=NO Wc m=fg(q,wo,os,oi);Z7<m;Xr p4.Z3 os Qe;}for(Zm q=xx/2;q<mq Y7;q+=xx)if(mq[q].sc>wo
)p4.Z3 mq[q].sc);Zm rk=zt/xx;if(p4 Y7>rk+1){Qq+rk,Vy;ba=p4[rk];q6=L 4.,1.3*(Kc-ba)+1);Y0}if(wo<=-1e19f){q6=60;Y0}}H Zm sn=2*Zm(zt)+64*(K+16)+1024;if(cs Y7<sn)cs.Xb(sn),ci.Xb(sn);Zm nc=0;M ys=[&]Ww to){p4.Xo cs.Zv,cs.Zv+nc);Qq+to,Vy;ba=p4[to];Zm m=0 V5 c=0;c<nc;c++){cs[m]=cs[c];ci[m]=ci[c];m+=cs[c]>ba;}nc=m;}Qo<n;q++Q z3[q]>NO)nc+=fg(q,ba,&cs[nc],&ci[nc]Q6 Ka);}Hp&x:mq)if(x.sc>ba){cs[nc]=x.sc;ci[nc++]=x.id;if(Ka)B nc>1.25*zt+64)ys(zt);ez+=nc X!nc){qj=-1;U Qx lg=8;Vh(1u<<lg)<nc*2)lg++;ew.Xo 1u<<lg,0);nx.Xb(nc);hk.Xb(nc);sk.Xb(nc);D m=0;Xf fb=e4;E mx=NO V5 c=0;c<nc;c++){H D id=ci[c],r=id&511;Kv[id>>9];Yp j=ag[r]X pc[r]){Zn z Yu Xh)z|=pm[r][Jv z)O}Qb>&t=nx[m]V Xh)t.b[w]=(s.b[w]|(r>>6==D(w)?1ull<<(r&63):0))&~qL[w];T H Zn mu_[8]={0x9E3779B97F4A7C15ull,0xC2B2AE3D27D4EB4Full,0x165667B19E3779F9ull,Jy,0xA0761D6478BD642Full,0xE7037ED1A0B428DBull,0x8EBC6AF09C88C6E3ull,0x589965CC75374CC3ull};Zn h=r*0xFF51AFD7ED558CCDull;R Xh)h+=t.b[w]*mu_[w]^h>>29;h^=h>>32;h*=Jy;D x=h>>(64-lg),tg=h&255;Xf v=s.v+LS[s.zo*LK+r]-cc*Qg*s.c3-fb;S at=-1 Zg;ew[x];x=(x+1)&((1u<<lg)-1)Q(ew[x]&255)!=tg)O D i=(ew[x]>>8)-1;H Qb>&o=nx[i];Yh e=o.zo==S(r)V Xh)e&=o.b[w]==t.b[w]X e){at=i;Y0 Jc at>=0){sm++X v>nx[at].v)nx[at].v=v,sk[at]=cs[c],hk[at]=(id>>9)<<9|j,mx=L mx,v);O}t.v=v;t.c3=s.c3+qR[j];t.qf=s.qf-Qg;t.zo=r;hk[m]=(id>>9)<<9|j;sk[m]=cs[c];mx=L mx,v);ew[x]=++m<<8|tg B!m){qj=-1;U;}xg=.7*xg+.3*I.75,1-Y(m)/nc)X m>1.1*qS+64){p4.Xo sk.Zv,sk.Zv+m);Qq+qS,Vy;E c=p4[qS];D o=0 Zg D Zp<m;Xr if(sk[i]>c)nx[o]=nx[i],hk[o++]=hk[i];m=o;}bi+=m;nx.Xb(m);uw[k].Xo hk.Zv,hk.Zv+m);e4=mx;z5.Uj(nx)V j:G.kn[k])if(ca[G.Ui==j)ca[G.Hz c=G.Zt;ca[c]=j;bd(LS+c*LK,L1[j],ag,K)B bl[k]U4 a=Z4;bk<WN>(G,k,z5);a=Z4-a;dx+=a;rs+=a;rw+=N-k-1;}}cw<WN>(z5);}Kq>Zz bk(xu&G,Jj,Zl<Qb>>&z5){Yp K=G.K;K2.mu,Ts=G.qN[X9;Xf*K3,*be=G.be+k*G.KS;T E dl Xj Z e6 Xj Y3(e6,512,-1)U3 if(Qf<=k&&Jp>k)e6[G.Ui=j;R Vw++)dl[r]=e6[r]<0?0:ln[r]-ly[r]+ex*E(G.xy*(G.fa[e6[r]]+G.rh[e6[r]]));Ux sc(z5 Y7);E Kc=NO Qo<z5 Y7;q++Jl&s=z5[q];E x=s.v-cc*(s.c3-Ts)*s.qf+wbe*log(be[s.zo]+1e-30f)V e=Hb=s.b[e];b;b&=b-1)x+=dl[e*64+V3(b)];sc[q]=x;Kc=L Kc,x)J1 ro=0;T E fl Xj;Us(fl,0,Y1 fl);Us(G.vk,0,Y1 G.vk);G.t0=0 Qo<z5 Y7;q++U4 w=kg*(sc[q]-Kc)X w<-12)O w=exp(w)Ke&s=z5[q];ro+=w;G.vk[s.zo]+=w;G.t0+=w*s.c3;R e=Hb=s.b[e];b;b&=b-1)fl[e*64+V3(b)]+=w;}R Vw++)G.vk[r]/=ro;G.t0/=ro Y3(G.zt,N,1.)U3 if(Jp<=k)G.Kp=0;Xv Qf<=k)G.Kp=L 0.,1-fl[G.Ui/ro);G.k0=k;G.nh=Ws dt=G.t0-G.qN[X9 V m=Vl;m<=N;m++)G.qN[m]+=dt*Y(N-m)/(N-k-1.);G.dn(RR,RS,RT,kl);v5(G,Vl);}Kq>Zz cw(Zl<Qb>>&z5){Yg>id(z5 Y7)V5 Zp<id Y7;Xr id[i]=i;S kp=min<S>(id Y7,60);X2(id.Zv,id.Zv+kp-1,id.V6,[&]Yj{U z5[a].v>z5[b].v;});qj=vl=-1;R q=0;q<kp;q++){Yg>r(N);D c=id[q]V k=N;k--;){D x=uw[k][c];r[k]=x&511;c=x>>9 J1 g=0,e=0,t=0,co=jj;R Z5{Jk)g+=sv(r[k-1],r[k]),e+=rv(r[k-1],r[k]);co+=t*xn[r[k]];t+=qR[r[k]]J1 f=(j6+g)/(j6+100.*(Uc))*100*exp(-co*qv-Hj*e)X f>vl)vl=f,jc=r,ds=g;if(co<=qQ&&f>qj)qj=f,dw=r;}}Zz go(xu&G,S qS){G.K<=128?nj<2>(G,qS):G.K<=256?nj<4>(G,qS):nj<8>(G,qS);}};Xd KMX=.3;T xu gd;T sj bm;Kf e7(qc&z5,Y jm U4 e8=yq;yq=0;Yg>p(N);Y2)p[i]=i;sort(p.Zv,p.V6,[](S a,S b J x=lo[a]+hi[a],y=lo[b]+hi[b]U2 x<y||(x==y&&a<b);});gd.qw(1/(j6+88.*(Uc))Q6 gd.K>(Kt?KMX+.2:KMX)*N){ll fy=0;Y2)Qj<i;j++)fy+=I qR[i]*Qg,qR[j]*xn[i]Q6!Kt||N<99||fy<.12*qQ Q Kt&&N>99&&fy>.04*qQ)tw=1.8 X!Kt&&N>99&&gd.K>.55*N)yq=-.12;W}jm*=.5;e8=.25;}bm.xv();gd.fc(p.Vf)C Kc=-1;Ht<6;z4++Q z4){gd.fc(bm.jc.Vf);gd
.k0=-1 Y3(gd.zt,N,1.);gd.bh(1/(j6+bm.ds));}gd.bg(20);gd.dn(z4?3:6,12,8,.6);bm.jm=z4?jm:0;R w=z4?30000:100;;w*=10){bm.go(gd,w)X!bm.jc.Y8||w>3000)Y0}if(bm.jc.Y8)Y0 if(bm.qj>Kc){Kc=bm.qj;z5.xv(bm.dw);qp(z5)B(z4&&Kc>0)||Z4>jm)Y0 if(bm.qj<0)gd.mu*=1.5;}bm.uw V8 X Kc>0)yq=e8;U Kc>0;}Xc yt(qc&z5,Uu){Zl<ll>wm(N*N),qw(N)Kd Xx)qw[v]+=wm[u*N+v]=L 0LL,qR[v]*xn[u]-qR[u]*xn[v])Zg Y qf:{1.,4.,.3,12.,2.,.75,.1,30.,1.5,6.,.5,1000.}Jl xg=qw;M p=js(Yq a,Qi(a<0?0:c6(a,v)/j8)-qf*xg[v]/qQ+.04*zb.so()/N;},Yq u){Xx)xg[v]-=wm[u*N+v];}Q6 za(p)){qc s;s.xv(p)X Uv<=qQ&&(z5.q5>qQ||s.qD()>z5.qD()))z5=s;}}}LX T Yg>kh;S main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;X4 TL=atof(envs("ROUTE_TL","4.75"));RNG zb(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);fm();N Wt;L0=ze();qQ=ze();Qv.Ks;qR.Ks;xn.Ks;dz.Ks;j6=0;Y2){Qv[i]=w2();qR[i]=ze();xn[i]=ze();dz[i]=ze();j6+=Qv[i];jj+=xn[i]*L0+qR[i]*dz[i];}SR.Xo(Zm)N*N,0)Kb=I vr(),100000u)Kb|=I vr(),1000u)<<17;S qP Wt;z7.Xo N,{});ji.Xo N,{})V e=0;e<qP;e++Wa Wt-1,v Wt-1;z7[u].Z3 v);ji[v].Z3 u);}lo.Ks;hi.Ks;Y2){lo[i]Wt-1;hi[i]Wt-1;}{Yg>xe(N),m8(N);kh.Ks;Y2)kh[i]=i;Jx{U jk(a)>jk(b);});Y2)xe[kh[i]]=I hi[kh[i]],L lo[kh[i]],i))*512+i;Jx{U xe[a]<xe[b];});Y2)m8[kh[i]]=i;M o=qR,p=xn;M l=lo,h=hi;M a=z7,b=ji;M q=SR;Y2 Wa=kh[i];qR[i]=o[u];xn[i]=p[u];lo[i]=l[u];hi[i]=h[u];z7[i]=a[u];ji[i]=b[u]V&x:z7[i])x=m8[x]V&x:ji[i])x=m8[x]U3 SR[Ww)i*N+j]=q[Ww)u*N+kh[j]];}}qA=j6+100.0*(Uc);qv=Uo/Q8)qQ;j7();Y2)yv[i]={S(qR Qe,Qw}C wp Yu a=0;a<N;a++U4 m Yu b=0;b<N;b++)m=L m,sv(K5);wp+=m;}j8=L Uo,j6+0.7*wp);c7=.15;u6();jl(Uo/j8);zw();Yg>c4=kz([](S,Qi jk(v);}Q6 c4.Y8||!za(c4)){Zl<Wr>ni(N,0);c4 V8;fn(ni,0,&c4)B!za(c4))U 1;qc z5;z5.xv(c4);qp(z5)X N>=2 Q N>=12&&!e7(z5,TL*.5)){yt(z5,zb);qp(z5)Zg;z5.q5>qQ&&Z4<TL*.9;){qc a=z5;uj(a,zb,I TL*.96,Z4+TL*.065)Q6 a.q5<z5.q5)z5=a;}}{S vm=0;Xw++i)vm+=hi[i]-lo[i];zv.x4=vm>.26*N*N&&qP<2*N;Y vf=N>=150&&vm>.22*N*N&&qP<3*N?.95:.95;R r=N<150?4:1;r;r--U4 t=Z4;wz.n=0;wz.qs=wz.qw;cm(z5,zb,t+(TL*(N<50?.962:vf)-t)/r,.7);}z5=W2?z5:xq;if(N>=50&&!W2 U4 tm=Z4 X wz.n)wz.us(z5,I TL*.985,tm+TL*0.05));}}qc s=W2?z5:xq;t8(s,TL*0.994)X!W2&&Z4<TL){s=xq;t8(s,TL);}}Ut&kn=(!W2&&za(xq.p)&&xz(xq.p)<=qQ)?xq.p:z5.p;string et;R Z5{et+=to_string(kh[kn[xd?Uc-k:k]]+1);et+=Vl<N?' ':'\n';}fputs(et.c_str(),stdout)U2 0;}
