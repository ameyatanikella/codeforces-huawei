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
AI VI qu(const void*p_,VI i_){return(VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},4);}AI VI fv(const void*p_,VI i_){return(VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},2)<<16>>16;}AI unsigned m4(VI x_){return __builtin_ia32_movmskps256((VF)x_);}AI bool nd(VH x_){return __builtin_ia32_ptestz256((VL)x_,(VL)x_);}AI void ftz(){__builtin_ia32_ldmxcsr(0x9fc0);}
#else
AI VI qu(const void*p_,VI i_){VI r_;for(int l_=0;l_<8;l_++)r_[l_]=((const int*)p_)[i_[l_]];return r_;}AI VI fv(const void*p_,VI i_){VI r_;for(int l_=0;l_<8;l_++)r_[l_]=((const int16_t*)p_)[i_[l_]];return r_;}AI unsigned m4(VI x_){unsigned r_=0;for(int l_=0;l_<8;l_++)r_|=unsigned(x_[l_]<0)<<l_;return r_;}AI bool nd(VH x_){VL y_=(VL)x_;return!(y_[0]|y_[1]|y_[2]|y_[3]);}AI void ftz(){}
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
#define L float
#define Zj uint32_t
#define D unsigned
#define Zl vector
#define Zm size_t
#define Zn uint64_t
#define Zo false;
#define Zp i=0;i
#define Zq j=0;j<N;j++)
#define X ;if(
#define Q [505]
#define Zt qg[j]
#define M auto
#define Zv begin()
#define Zw memcpy(
#define I s.p
#define Zy struct
#define Zz void
#define Z0 j=0;j<N;
#define Z1 inline
#define Z2 push_back(
#define Z3 u=0;u<N;u++)
#define Z4 elapsed()
#define Z5 k=0;k<N;k++)
#define Z6 H qc&s
#define Z7 qc&s,H qw&m
#define Z8 R Zp
#define W U Zo
#define P ){S
#define Yb S a=m.a,b=m.b,c
#define F ;R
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
#define Yo H qw&m
#define Yp H S
#define Yq __builtin_convertvector
#define Yr alignas(32
#define Ys s.q8
#define J ){if(
#define Yu =0;R
#define Yv else
#define Yw 524287)
#define Yx [&](S
#define Yy while(IN[IP]>='0'&&IN[IP]<=
#define Yz a=m.a,b=m.b,c
#define Y0 break;
#define Y1 sizeof
#define Y2 Z8<N;i++
#define Y3 ;fill_n
#define Y4 T Z1
#define V min(
#define Z ;S
#define Y7 .size()
#define B ;}if(
#define E max(
#define Xa resize
#define Xb T Y
#define Xc T Zz
#define Xd T S
#define Xe H L
#define Xf constexpr
#define Xg w=0;w<WN;w++
#define Xh empty()
#define Xi ;}T
#define Xj [512]
#define Xk I[k]
#define Xl Z8<n;i++
#define Xm 131071)
#define Xn .001*s.qm
#define Xo assign(
#define Xp int16_t
#define Xq second
#define Xr s,m)
#define Xs >>19)*.000002
#define Xt clamp(
#define Xu Yv if(
#define Xv i++)
#define Xw >>17)
#define Xx copy_n
#define Xy s.at
#define C ;Y
#define X0 nth_element
#define X1 short
#define X2 H Y
#define X3 Ys[v]
#define X4 m.c
#define X5 &65535
#define X6 qh.qn
#define X7 k+1]
#define X8 x=I[a],y=I
#define X9 m.a
#define Va Y1(S)
#define Vb Y zx,Y qf,Y
#define Vc *s.qm-0.002*rv
#define Vd data()
#define Ve (IN[IP++]-'0')
#define Vf while(
#define Vg s.zp
#define Vh I[i]
#define Vi Y qf,Y qa
#define Vj k+1
#define Vk u][v]
#define Vl v=0;v<N;
#define Vm (S)
#define Vn template
#define Vo Z6,Yo
#define Vp ze.ql
#define Vq r.ql
#define Vr IN[IP]==
#define Vs i][j]
#define Vt Yx i,S j
#define Vu qh.qr[u]
#define Vv r=0;r<K;r
#define Vw )F a=0;a<N;
#define Vx p4.end(),greater<L>())
#define Vy ze.qr()
#define Vz m.z7
#define V0 ;k++)
#define V1 R j:kl[k]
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
#define Ue F k=0;k
#define Uf {0,1,2,3,4,5,6
#define Ug Zt]
#define Uh swap
#define Ui R j
#define Uj X4+1
#define Uk p[k]
#define Ul j:in[k]
#define Um Gi+=m.v7;s.Ei+=m.v8
#define Un 1.0
#define Uo __builtin_ctz
#define Up qr()
#define Uq s.q5+=Ub;s.Um;s.kz(
#define Ur )O Y
#define Us memset
#define Ut H Yg>
#define Uu H VF*
#define Uv Zl<L>
#define Uw Yn=a;k
#define Ux k*KS),
#define Uy qf,qa,q6-1)){ki.y9
#define Uz qs(s);
#define U0 ;U
#define U1 F Zq
#define U2 S((
#define U3 s.q5
#define U4 hi[v]
#define U5 v:z6[u]
#define U6 lo[v]
#define U7 zd(0,Ua)
#define U8 P u
#define U9 ){Y
#define Wa RNG&ze
#define Wb >>19)
#define Wc )O S
#define Wd hi[u]
#define We s,ze,m
#define Wf s.qm*.001
#define Wg v=0;Yy'9')v=v*10
#define Wh x=I[p1],y=I[p2
#define Wi W S
#define Wj H VI
#define Wk KS)
#define Wl qf,qa
#define Wm x6.q3
#define Wn Yi[b]-Yi[a]
#define Wo Ym[b]-Ym[a]
#define Wp H Zj qQ=0x1FFFFu;m.v7=U2 n1&qQ
#define Wq char
#define Wr 0;Y
#define Ws =Vm zb()
#define Wt v9[x]+vm[y]
#define Wu Yj{U(a<0||b<0)
#define Wv (Zm
#define Ww -Yi
#define Wx ;}Zz
#define Wy ;}Yv
#define Wz (VI)
#define W0 Ye,qb&w
#define W1 xn.p.Xh
#define W2 first
#define W3 R Z3
#define W4 -Ym
#define W5 ;memmove
#define W6 >>16
#define W7 (Zj)
#define W8 qy&&qe
#define W9 Yr)L
#define Qa St<WN
#define Qb lo[u]
#define Qc Ys[u]
#define Qd [i])
#define Qe lo[j]
#define Qf Yn=0;k
#define Qg x4(s,m
#define Qh I[i-1]
#define Qi R t=0;t
#define Qj R a=0;a
#define Qk V4 q=0;q
#define Ql P p1=X9,p2=X4
#define Qm X0(p4.Zv,p4.Zv
#define Qn P Yz=m.j,d=Uj
#define Qo Y)Gi*0.001;qH=(Y)Ei*0.001
#define Qp Xw)-U2 o1 Xw+(o2 Xw+(o3 Xw
#define Qq v8+=U2 t Xw+(z Xw)-U2 l Xw
#define Qr S(xw Qd,Xp(lo Qd,Xp(hi Qd
#define Qs ;}S
#define Qt (Vj)*G.KS]
#define Qu E 0.,ps.xd-tj)-tf-1.e-12
#define Qw m.v8
#define Qx .001+38*V.01
#define Qy ]X v<0)W
#define Qz Z6,RNG&r,qw&m
#define Q0 Vt J i<0||j==N)U 0.;S
#define Q1 1e-12
#define Q2 Y4 Y
#define Q3 (Y
#define Q4 Q Q
#define Q5 ++P
#define Q6 Xf S
#define Q7 H{U
#define Q8 }}if(
#define Q9 u,v)
#define Ja xw[j]
#define Jb 2*i+1],VI
#define Jc X t>q2)Y0 Y qz=(t-q1)
#define Jd zn>=0?zn:vv[Vy&4095]/zx
#define Je 1ULL<<
#define Jf );Qw=U2 n1 Xw+(n2 Xw+(n3
#define Jg S k
#define Jh if(k
#define Ji 0;S
#define Jj V 1.,
#define Jk w.q0
#define Jl hi[j]
#define Jm Ui=0;j
#define Jn X9=a;V8
#define Jo Z8<8;Xv
#define Jp Wk*p;v
#define Jq y==x||y==x+1
#define Jr Z8<K/8;Xv{VF
#define Js w]&~s.b[w]X
#define Jt sort(kf.Zv,kf.V5,[&]Yj
#define Ju 0xD6E8FEB86659FD93ull
#define Jv )X
#define Jw ==0
#define Jx ;}Y
#define Jy ;H Yh
#define Jz +=8){VF
#define J0 s.zd(X9,X4);
#define J1 SR[Wv)a*N+b]
#define J2 qw m X!pe(We)Ur d=Qg
#define J3 O if(!xm(Xr)O zu(Xr
#define J4 Vo P Yz=X4,d3=b-a,d4
#define J5 v7+=U2 t&Xm+(z&Xm)-U2
#define J6 nc>2*Zm(zt)+256)yr(zt
#define J7 V4 Zp<Wv)N*N;Xv SR[i]
#define J8 top
#define J9 ;M
#define Ka T Yh
#define Kb Y4 Zz
#define Kc Vn<class
#define Kd I[c
#define Ke ){M
#define Kf qf*qv
#define Kg 32);
#define Kh ra[Ug
#define Ki ca[Ug
#define Kj xs::qH
#define Kk 1]:N
#define Kl zt[j]
#define Km Vn<S WN
#define Kn )v->reserve
#define Ko Xa(N)
#define Kp S v){U
#define Kq ui+(b-a)
#define Kr H Qa>&s=xq
#define Ks w=0;w<qS;w++
#define Kt a=0,b=0,c=0
#define Ku 56&15)<pd&&na)u=x0[(
#define Kv &](VI q)AL{VI x=qu(qK
#define Kw Q0 x=Vh,y=I[j];D q
#define Kx U0(Wt-(q&Yw*Xn+(q Xs
#define Ky Xe cc=G.xv*qv/G.kc*G
#define Kz ly=&ex[Qt,*ln=&rg[Qt
#define K0 520]
#define K1 a,b)
#define K2 &&X6>=4
#define K3 i,j)
#define K4 (q7&8191)Jw
#define K5 ++z4){Ud U9 qj=-1e6
#define K6 0;e<WN;e++)for(Zn b
#define K7 Kg a=h8(a)*L(occ);Zw
#define K8 L(sv(K3)+d*L(rv(K3
#define K9 if(Ki==j)Ki=qH,rd(Zt
#define Ha U2 o1&qQ)+(o2&qQ)+(o3
#define Hb W Vz=2;Jn=b;X4=d-1
#define Hc J5 l&Xm+(h&Xm);m.Qq
#define Hd v;Zw&v,p,Y1 v)U0 v;
#define He Uu l=(Uu)(LS+c*LK),
#define Hf 0.0
#define Hg true
#define Hh .002
#define Hi copy
#define Hj S u
#define Hk 506]
#define Hl };Zy
#define Hm I[a
#define Hn r.Up
#define Ho for(M
#define Hp A[i]
#define Hq pair<S,S
#define Hr w.jf(s
#define Hs R z4=0;z4
#define Ht Z6,Wa,qw&m
#define Hu A=Yl(al+Ux
#define Hv *qv,-0.5*zh,2.0*zh
#define Hw i=Ua;i>=0;i--U8=p5
#define Hx if(Kh==j)Kh=qH,Us(qQ
#define Hy Ug=Kj;Ui:G.in[k]P
#define Hz Z8<n8;Xv{VF y=l[i]
#define H0 [i]-v9[j]:qo[Vs-vm
#define H1 ;Zj l=sr(x,v),h=sr
#define H2 s);zw();mh(qe);zq(
#define H3 sr(y,v);m.Hc+(h Xw
Zy RNG{Zn s;explicit RNG(Zn x):s(x?x:88172645463325252ULL){}Zn Up{s^=s<<13;s^=s>>7;s^=s<<17;U s Jx uni(){U(Up>>11)*(Un/9007199254740992.0)Qs ql(S n){U Vm(((Up V9*(Zn)W7 n)V9;}};T H Wq*envs(H Wq*k,H Wq*d){H Wq*v=getenv(k)U0 v?v:d Xi Zl<Wq>IN;T Zm IP=0;Xc fj(){IN.Xa(1<<22);Zm j4=0 Zg;;J j4==IN Y7)IN.Xa(IN Y7*2);Zm r=fread(IN.Vd+j4,1,IN Y7-j4,stdin)X r==0)Y0 j4+=r;}IN.Xa(j4);IN.Z2 0);}Xc uz(){Vf IN[IP]&&(Vr' '||Vr'\n'||Vr'\r'||Vr'\t'||Vr'\v'||Vr'\f'))IP++Xi ll zb(){uz();ll Wg+Ve;U v Xi Zj vq(){uz();Zj Wg+W7 Ve;v*=1000;if(Vr'.'){IP++;Zj zh=100;Yy'9'){v+=zh*W7 Ve;zh/=10;}}U v;}Xb wz(){uz()C Wg+Ve X Vr'.'){IP++C f=0.1;Yy'9'){v+=Ve*f;f*=0.1;}}U v;}Xd N;T ll L0,qP;T Zl<Y>Qv;T Zl<ll>qR,xw,ds;T Zl<Zj>SR;T Zl<Yg>>z6,ji;T Yg>lo,hi;Xb j5,qA;Y4 Zj sr Wu?0u:J1;}Q2 sv Wu?Hf:Q3)(J1&0x1FFFFu)*0.001;}Q2 rv Wu?Hf:Q3)(J1 Xw*0.001;}Q2 wn(Y G){U qA==0?Hf:log(E j5+G,Q1));}Xb qv=Un;Q2 wo(Y G,Y qm,Y dG J qA==0)U Hf;if(qm>Un||j5+G+dG<Un)U wn(G+dG)-wn(G)C x=dG*qm;if(x>=0.05||x<=-0.05)U wn(G+dG)-wn(G)U0 x*(Un-x*(0.5-x*(Un/3.0-x*0.25)));}Q2 u0(Y z U9 zc=z>-20.0?z:-20.0;zc=zc<Hf?zc:Hf;int32_t w0=(int32_t)(12102203.0f*(L)zc+1064986823.0f);L r;Zw&r,&w0,Y1 r)C v=z>-20.0?Q3)r:Hf;U z>=Hf?Un:v Xi Yh xa;T ll jj;T ll xx(Ut&p){ll sj=0,c=jj;R a:p){c+=xw[a]*sj;sj+=qR[a];}U c;}Xc ys(Ut&p,ll&Gi,ll&Ei){Gi=Ei=0;Yn=0;Vj<N V0{Zj v=SR[Wv)Uk*N+p[X7];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Xc dw(Ut&p,Y&G,Y&qH){ll Gi,Ei;ys(p,Gi,Ei);G=(Qo;}Xb dx(Ut&p U9 G,qH;dw(p,G,qH)U0 wn(G)-Q3)xx(p)/Q3)qP-0.002*qH Xi Yh zi(Ut&p J(S)p Y7!=N)W Yg>q8(N,-1)F Z5{if(Uk<0||Uk>=N||q8[Uk]!=-1)W q8[Uk]=k;}W3{if(q8[u]<Qb||q8[u]>Wd)W R U5)if(q8[u]>=q8[v])W}Yd}Zy ri{S o,p;Xp e,l;};T ri yt Q;T Yg>p5;Xd kr=0;T Zl<Zn>ks,kk;V3 w1 Yj{U(ks[Wv)a*kr+(b>>6)]>>(b&63))&1ULL;}V3 w2 Yj{H Zn*da=&kk[Wv)a*kr],*ab=&ks[Wv)b*kr]F w=0;w<kr;++w)if(da[w]&ab[w])Yd W}V3 p6 Yj{U a!=b&&!w1(K1&&E lo[a]+1,lo[b])<=V hi[a]+1,hi[b])&&!w2(K1;}CW Xc j6(){Yg>kt(N,0)F Z3 R U5)kt[v]++;p5 V7;Yg>st;W3 if(!kt[u])st.Z2 u);Vf!st.Xh U8=st.back();st.pop_back();p5.Z2 u)F U5)if(--kt[v]Jw)st.Z2 v)Qs qS=(N+63)/64;kr=qS;Zl<Zn>w3(Wv)N*qS,0),cz(Wv)N*qS,0)F Hw[i]F U5){w3[Wv)u*qS+v/64]|=Je(v%64)F Ks)w3[Wv)u*qS+w]|=w3[Wv)v*qS+w];}}Y2 P v=p5[i]F u:ji[v]){cz[Wv)v*qS+u/64]|=Je(u%64)F Ks)cz[Wv)v*qS+w]|=cz[Wv)u*qS+w];}}ks=cz;kk=w3;M yu=[&](H Zl<Zn>&bs,Hj){Yg>kl;R Ks){Zn x=bs[Wv)u*qS+w];Vf x P b=V2(x);kl.Z2 w*64+b);x&=x-1;}}U kl;}F round=0;round<4;round++){Yh jq=Zo R Hw[i];Yg>d=yu(w3,u)X d.Xh)O Yg>hs;R v:d)hs.Z2 U4);sort(hs.Zv,hs.V5)Z qj=Wd V4 k=0;k<hs Y7 V0 qj=V qj,hs[k]-Vm(Vj)Jv qj<Wd){Wd=qj;jq=Hg;}}Y2 P v=p5[i];Yg>a=yu(cz,v)X a.Xh)O Yg>ls;R u:a)ls.Z2 Qb);sort(ls.rbegin(),ls.rend())Z qj=U6 V4 k=0;k<ls Y7 V0 qj=E qj,ls[k]+Vm(Vj)Jv qj>U6){U6=qj;jq=Hg;Q8!jq)Y0}}Ka fk(H Zl<Wq>&ku,S q1,Yg>*kl=nullptr){Yg>kt(N,0)F Z3 if(!ku[u])R U5)kt[v]++;Zl<Yg>>u1(N+1);priority_queue<Hq>,Zl<Hq>>,greater<Hq>>>p7;M yv=Yx v,Jg J U6<=k)p7.push({U4,v});Yv u1[U6].Z2 v);}F Z3 if(!ku[u]&&kt[u]Jw)yv(u,q1)F k=q1;k<N V0{R v:u1[k])p7.push({U4,v});u1[k]V7 X p7.Xh)W M[h,v]=p7.J8();p7.pop(Jv h<k)W if(kl)kl->Z2 v)F w:z6[v])if(--kt[w]Jw)yv(w,Vj);}Yd}Kc w4,class dy>T Yg>v5(w4 kv,dy dz){Yg>kw(N),bh(N),vr;Zl<Wq>ku(N)F Vl++v){kw[v]=ji[v]Y7;++bh[U4];}Qf<N;++k P qn=0,w5=k Zg;w5<N;++w5){qn+=bh[w5]X qn>=w5-Vj)Y0}S qj=-1,zo=k?vr.back():-1;Y zm=Yk F Vl++v J ku[v]||kw[v]||U6>k||U4>w5||U4<k Ur x=kv(zo,v)X x>zm){qj=v;zm=x;Q8 qj<0)U{};vr.Z2 qj
);ku[qj]=1;--bh[hi[qj]]F v:z6[qj])--kw[v];dz(qj);}U vr Xi Yg>kx(H function<Y(S,S)>&kv){U v5(kv,[]Vm{})Xi Yg>v6(Ut&fl){Yg>p8(N)F Z5 p8[fl[k]]=k;U kx(Yx,Kp-Q3)p8[v];});}Xb ky=Un;Q2 sm Yj{U sv(K1-0.002*ky*rv(K1;}Xb jk(Kp qR[v]Jw?1e18:Q3)xw[v]/Q3)qR[v];}HX T Zj qd Q4;Zy rj{S v;rj(ll x=0):v(S(x)){}operator ll()Q7 v;}Hl qc{Yg>p,q8;rj PO[K0,PP[K0;Zj zp Xj={};ll q5=0,Gi=0,Ei=Wr G=0,qH=0,qm=Un;Zz kz(){G=(Qo;qm=(j5+G>=Un)?(Un/(j5+G)):2.0 Wx xy(Ut&rn){p=rn;q8.Xo N,0);U7;q5=xx(p);ys(p,Gi,Ei);kz()Wx zd(S a,S c){Uw<=c V0{q8[Uk]=k;PO[X7=PO[k]+qR[Uk];PP[X7=PP[k]+xw[Uk];}Yn=E a-1,0);k<=c V0 u2(k)Wx u2(Jg U8=Uk;zp[u]=Vj<N?qd[u][p[X7]:0 Jx qD()Q7 wn(G)-Q3)q5*qv-0.002*qH Qs at(Jg)Q7(k<0||k>=N)?-1:Uk;}Hl qw{S z7=0,Kt,v7=0,v8=0,j=0;ll dC=0;};Kb xl(Z6,qw&m P Yz=X4;S pa=Xy(a-1),x1=Hm],xb=I[b-1],y1=I[b],yc=Kd],nc=Xy(c+1);Zj o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc);Wp)+(n2&qQ)+(n3&qQ))-Ha&qQ)Jf Qp);ll OA=Wn,PA=Wo,OB=Yi[c+1]Ww[b],PB=Ym[c+1]W4[b];Ub=OB*PA-OA*PB;}V3 qk(J4=c-b+1;if(d3<=d4){Uw<b V0 R y:z6[Xk]P q=Ys[y]X q>=b&&q<=c)W}}Yv{Yn=b;k<=c V0 R x:ji[Xk]P q=Ys[x]X q>=a&&q<b)W}}Yd}V3 vn(J4=c-b+1;Uw<b V0 Jh+d4>hi[Xk])W Yn=b;k<=c V0 Jh-d3<lo[Xk])W U qk(Xr;}Kb u3(Z7 P*p=I.Vd+X9,x=V8-X9,y=Uj-V8,t Q X x<y){Zw t,p,Va*x)W5(p,p+x,Va*y);Zw p+y,t,Va*x)Wy{Zw t,p+x,Va*y)W5(p+y,p,Va*x);Zw p,t,Va*y);}J0}Kb vs(Z6,qw&m Ql;S Wh],a=Xy(p1-1),b=I[p1+1],c=I[p2-1],d=Xy(p2+1);Zj o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d);Wp)+(n2&qQ)+(n3&qQ)+(n4&qQ))-Ha&qQ)+(o4&qQ)Jf Xw+(n4 Qp+(o4 Xw);ll OM=Yi[p2]Ww[p1+1],PM=Ym[p2]W4[p1+1];Ub=(qR[y]-qR[x])*PM+qR[y]*xw[x]+OM*xw[x]-qR[x]*xw[y]-OM*xw[y];}V3 xz(Vo Ql,Wh]F z:z6[x]P q=Ys[z]X q>p1&&q<=p2)W}R z:ji[y]P q=Ys[z]X q>=p1&&q<p2)W}Yd}V3 jr(Vo Ql,Wh]X hi[x]<p2||lo[y]>p1)W U xz(Xr;}Kb wp(Z7){Uh(I[X9],I[X4]);J0}Y4 S p9(Wa J N<=1)U 1;Zn r=Vy;Zj ro=W7(r V9,rp=W7 r;S lim=(rp<3435973837u)?V Ua,12):(Ua)U0 1+Vm(((Zn)ro*W7 lim)V9 Xi Zl<Yg>>q9;T Yg>ua,kg;Xb v9 Q,vm Q,qo Q4,je,u4,k2;Xd q6;Xb bi Q4,c2;T ll d5 Q4;Xd d6 Q,w6 Q;Xc u5(){W3{S l=0,n=0;ll a Q;R Vl v++)if(u!=v J w1(Q9||U4<=Qb)++l;Xu!w1(v,u)&&U6<Wd)a[n++]=qR[v]*xw[u]-qR[u]*xw[v];}sort(a,a+n);ll*p=d5[u];p[l]=0;Qf<n;++k)p[l+X7=p[l+k]+a[k]Z x=d6[u]=E l,Qb),y=w6[u]=V l+n,Wd);ll z3=*min_element(p+x,p+y+1)F k=x;k<=y V0 Uk-=z3;}W3 R Vl v Q5 l=E d6[u],d6[v]-1),r=V w6[u],w6[v]-1)X l>r){bi[Vk=1e5;O}M f=Yx k){U d5[u][k]+d5[v][X7;};Vf l<r P m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Yv r=m;}bi[Vk=qv*f(l);}}Xc jl(Y t){je=.72;u4=.55;k2=.48;q6=4;R u=0;u<N;++u)R Vl++v)qo[Vk=p6(Q9?sv(Q9*t-Hh*rv(Q9-c2*bi[Vk:-1e9;Hs<q6;K5,Xq=qj;R Z0++j U9 q=z4%2?qo[j]H0[j]X q>qj)Xq=qj,qj=q;Xu q>Xq)Xq=q B qj<-10)qj=0;if(Xq<-10)Xq=qj;Y&x=z4%2?vm[i]:v9[i];x=.55*x+.45*(u4*Xq+(1-u4)*qj);}}}Xc js(Z6){Hs<2;K5;R Z0++j J Ys[z4%2?i:j]==1+Ys[z4%2?j:i]Ur q=z4%2?qo[j]H0[j];qj=E q,qj)B qj<-10 Ur&x=z4%2?vm[i]:v9[i];x=(x+qj)*.5;}}}Xc zw(){q9.Xo N,{}Vw++a Ke&jd=q9[a]F b=0;b<N;++b)if(p6(K1)jd.Z2 b)Z qn=V 24,S(jd Y7));partial_sort(jd.Zv,jd.Zv+qn,jd.V5,Yx x,S y){U qo[a][x]-je*vm[x]>qo[a][y]-je*vm[y];});jd.Xa(qn);}ua.Xo(Zm)N*24,0);kg.Xo N,0 Vw++a){kg[a]=Vm q9[a]Y7;Hi(q9[a].Zv,q9[a].V5,ua.Zv+Wv)a*24);}}Zy ub{S qr Q[16];D Wq c3 Q[16][16],ja Q[16];Zz vt(){Y2)Jm<qn;j Q5 n=0;Qf<qn V0 if(qr[i][k]>=0&&qr[i][k]!=qr[Vs)c3[Vs[n++]=k;ja[Vs=n;}}S uc(S i,S j,D ud P n=ja[Vs;U n?c3[Vs[(ud*n)>>8]:j Qs qn=0,qg=Wr km[16]{};Zz d7
(Z6,Y k3 J qn==16 P bj=0,d8=-1,w7=Ji rq[16]{}Ue<Ua;++k Ke jd=qr[Xk]F j=0;j<16;j++)rq[j]+=jd[j]==I[X7;}Z8<16;i++J rq[i]>d8)d8=rq[i],bj=i;if(km[i]<km[w7])w7=i;}qg=d8*10>=N*9?bj:w7;if(k3<km[qg])U;}km[qg]=k3;Ud)qr[Vh][qg]=Xy(i+1);qg=(qg+1)&15;qn=V qn+1,16);vt();}};T ub qh;Xd zf Q,zl Q;Xd ue Q,x0 Q,na;Xd c4,pd;Xb c5,yw;Xc j7(Z6,Wa J N<4)U;Xb ev Q,w8 Q;Z8+1<N;++i P a=Vh,b=I[i+1];ev[i]=sv(K1 Vc(K1 Z w9 Yu j=0;j<X6;j++)w9+=qh.qr[a][j]==b;ue[a]=w9;ev[i]+=c5*(.001+40*s.qm)*w9/16.;w8[i]=ev[i];}na=0;ue[I.back()]Yu Zq if(ue[j]<c4)x0[na++]=j;S c6=((Ua)*58)/100;X0(w8,w8+c6,w8+(Ua))C thr=w8[c6]Z q1=0;Ud J i+1==N||ev[i]<thr||i-q1+1>=16||!Vp(16)){Yn=q1;k<=i;++k){zf[Xk]=i-Vj;zl[Xk]=k-q1+1;}q1=i+1;}}}Xd uf Q,xt=0;Xb yx Q;Xc k4(Z6){T pair<Y,S>xd Q;S n=0;Yn=0;Vj<N;++k P a=Xk,b=I[X7 C v=sv(K1 Vc(K1;xd[n++]={v-E v,yx[a])-k2*vm[b],a};}xt=E 1,V n,N/10));X0(xd,xd+xt-1,xd+n);Z8<xt;++i)uf[i]=xd[i].Xq Xi Yh pe(Ht,D qe=0){Zn r0=Vy;Zj b0=W7(r0 V9,b1=W7 r0;if(N>=5&&b0<(qe?3650722201u:2018634629u)P x=Vm(((Zn)b1*W7 N)V9,y;{Yp xb=Ys[uf[((b1 W6)*W7 xt)W6]],sn=-Vm((xt!=0)&((b1&0xFFFFu)<16384u));x=(xb&sn)|(x&~sn);}Yp px=I[x];H Zj cs=V qe?qe:24u,W7 kg[px]);Zn r1=Vy Z pg=0;if(qe K2&&(r1 V9<1073741824u P v=qh.qr[px][Vp(X6)Qy y=X3;}Xu!cs||W7(r1 V9<687194767u)y=Vm(((Zn)W7 r1*W7 N)V9;Yv{Zj k1=1u+W7(((Zn)W7 r1*cs)V9 Z yy=ua[Wv)px*24+Vp(Vm k1)];y=Ys[yy&0xFFFF];pg=yy W6 B Jq)W Zn r2=Vy Z rt=(qe||W7(r2 V9<2576980378u)?V 6,N):N;S j8=1+Vm(((Zn)W7 r2*W7 rt)V9 Jy lt=x<y;Yh sd=(r2&1ULL)!=0;if(pg&&((r2>>40)&3ULL))sd=(pg==2)X qe&&((r2>>42)&7ULL)<3ULL P ru=sd?zf[I[y]]:zl[px];j8=ru Qs a1=sd?x+1:E 0,x-j8+1),b1p=sd?y:x+1,c1=sd?V Ua,y+j8-1):y-1;S b2=sd?V x,y+j8):E y+1,x-j8+1);Vz=0;X9=lt?a1:y;V8=lt?b1p:b2;X4=lt?c1:x;xl(Xr;Yd}if(N>=3&&b1<1073741824u P p1=Vp(N),d=1+p9(ze),p2=p1+d;if(p2>=N)W Vz=1;X9=p1;X4=p2;V8=-1;vs(Xr;Yd}Zj rl=W7(Vy V9 Z j4=1+(rl>=2362232013u)+(rl>=3435973837u)X rl>=3951369912u)j4=4+Vp(5)Z d=p9(ze),i=Vp(N)Jy fw=(Vy&1ULL)!=0;Vz=0;X9=fw?i:i-d;V8=fw?i+j4:i;X4=fw?i+j4+d-1:i+j4-1;if(X9<0||V8<=X9||X4<V8||X4>=N)W xl(Xr;Yd}V3 rx(Ht,S kh,S ug){Zn r=Vy Z x=Vp(N),y X(r&7)<2&&xt)x=Ys[uf[Vp(xt)]]Z u=I[x]X(r&24)&&kg[u])y=Ys[ua[24*u+Vp(1+Vp(V 12,kg[u])))]X5];Xu(r&32)K2 P v=Vu[Vp(X6)Qy y=X3 Wy y=Vp(N)X Jq)Wi a=V x+1,y),c=E x+1,y)Z p=1+Vp(kh),q=1+Vp(kh)X(r&192)Jw)p=zf[I[y]],q=zl[u]X((r>>12)&15)<(D)ug)q=p;S b,d;if(r&512){b=a;d=c;a-=p;c-=q Wy b=a+p,d=c+q;if(a<0||b>=c||d>N)Hb;m.j=c;M bk=Vt P x=Xy(i-1),y=Xy(j-1),v=Xy(i),w=Xy(j)H1(y,w),t=sr(x,w),z=H3);};bk(a,c);bk(b,d);Ub=(Yi[d]Ww[b])*(Ym[c]W4[a])-(Ym[d]W4[b])*(Yi[c]Ww[a]);Yd}V3 uh(Vo Qn;Uw<b V0 R v:z6[Xk])if(X3>=b&&X3<d)W Yn=c;k<d V0 R v:ji[Xk])if(X3>=b&&X3<c)W Yd}V3 mc(Vo Qn;Uw<b V0 Jh+d-b>hi[Xk])W Yn=c;k<d V0 Jh+a-c<lo[Xk])Wi xu=d-c-(b-a)X xu)Yn=b;k<c V0 Jh+xu<lo[Xk]||k+xu>hi[Xk])W U uh(Xr;}Xc wq(Z7 Qn;S ui Q;M p=I.Vd;Hi(p+a,p+b,ui);Hi(p+c,p+d,Kq)W5(p+a+(d-c),p+b,(c-b)*Va);Hi(ui,Kq,p+d-(b-a));Hi(Kq,Kq+(d-c),p+a);s.zd(a,d-1);}V3 xm(Vo){U Vz==2?mc(Xr:Vz==0?vn(Xr:jr(Xr;}Kb zu(Z7 J Vz==2)wq(Xr;Xu Vz==0)u3(Xr;Yv wp(Xr;Uq);}Q2 x4(Vo,S md,Y qf=Un J md==0)U-Q3)Ub*qv;X2 v=wo(s.G,s.qm,Q3)m.v7*0.001)-qf*Q3)Ub*qv-Q3)Qw*2e-6;U(U3+Ub>qP&&Ub>0)?Yk:v;}Xb k5(Z6,Wa,S md U9 vu=Ji d9 Yu it=0;it<4000&&d9<600;it++){J2,md)X d<0&&isfinite(d)){vu+=-d;d9++;}}U d9?(vu/d9)/0.9:1e-6 Xi qc xn;Xb k6=Yk;Xc qs(Z6 J U3>qP)U;Y f=s.qD(Jv f>k6){k6=f;xn=s;}}Xc uj(Ye,Wa,Y q2){qc k7=s;Y
T0=k5(s,ze,0),qN=T0,zx=Un/qN,q1=Z4 Zg long it=0;U3>qP;it++J(it&255)Jw U9 t=Z4 Jc/E 1e-9,q2-q1);qN=T0*pow(1e-4,qz);zx=Un/qN;}J2,0)X d<0&&ze.uni()>=u0(d*zx))J3 X U3<k7.q5)k7=s;}s=std::move(k7);}Zy qb{T Q6 qx=1000000;Yh z5=Zo S q3=0,q0 Q={},qO[K0,zj Q;Yr)Xp fm[528]{},fn[528]{},qo[528]{};Zz nb(Z6){Qf<N;++k P&w=zj[Xk];w=Xt w+(qO[k]?2:-1),4,20);}xy(s)Ue<N;++k)q0[X7=q0[k]+qO[k];q3=q0[N];}Xd qt(S v,Jg){U E{0,U6-k,k-U4})Wx kn(Z6,Jg P v=Xk;fm[k]=U6-k;fn[k]=k-U4;qo[k]=zj[v];qO[k]=qo[k]*qt(v,k)Wx xy(Z6){Qf<N;++k)kn(s,k)Qs z8(Yo)Q7 q3?q0[Uj]-q0[X9]:0 Qs u6(S a,S b,S e)H{T H VH id=Uf,7,8,9,10,11,12,13,14,15};VH vu{},so{}J9 u7=[](H Xp*p)AL{VH Hd}F r=0;r<2;r++){H X1 sh=r?a-b:e-b;Yp to=r?e:b;R i=r?b:a;i<to;i+=16){VH x=u7(fm+i)-sh,y=u7(fn+i)+sh,d=x>y?x:y;d=d>0?d:(VH){}X i+16>to)d&=id<X1(to-i);so|=d>8;vu+=d*u7(qo+i)B!nd(so))U qx B nd(vu))U 0;VI t=(Wz vu<<16 W6)+(Wz vu W6)U0 t[0]+t[1]+t[2]+t[3]+t[4]+t[5]+t[6]+t[7];}using qF=X1 __attribute__((__vector_size__(16)));Kc u8>Yh ne(S xe,S to,S sh,S&q4,u8&x5)H{if(xe>to)Yd S i=xe;T H qF id=Uf,7};qF vu{},nf{}J9 u7=[](H Xp*p){qF Hd}Zg;i<=to;i+=8){qF x=u7(fm+i)-X1(sh),y=u7(fn+i)+X1(sh);qF d=x>y?x:y;d=d>nf?d:nf;if(i+7>to)d&=id<=X1(to-i);qF jt=d>X1(8)X __builtin_memcmp(&jt,&nf,Y1 jt))W vu+=d*u7(qo+i);}q4+=vu[0]+vu[1]+vu[2]+vu[3]+vu[4]+vu[5]+vu[6]+vu[7]U0!x5(q4);}Kc u8>S jf(Vo,S vo,u8 x5)H{if(z5)U 0;H Yb=X4;if(Vz==2 P j=m.j,d=c+1,z=-vo X!ne(a,b-1,d-b,z,x5)||!ne(j,c,a-j,z,x5)||!ne(b,j-1,d-j-b+a,z,x5))U qx;U z B Vz P X8[c],u=qt(x,c),v=qt(y,a)X E Q9>8)U qx;U qo[a]*u+qo[c]*v-qO[a]-qO[c]B fn[a]+c-b+1>8||fm[b]+b-a>8)U qx;Yp z=u6(a,b,c+1)U0 z==qx?z:z-vo Wx jm(Vo,S q4 J z5)U;Yp bl=q3;q3+=q4;Yp a=X9,c=X4;if(Vz==1){kn(s,a);kn(s,c)Wy Uw<=c;++k)kn(s,k)X q3){Yn=bl?a:0;k<=(bl?c:Ua);++k)q0[X7=q0[k]+qO[k]X bl&&q4)Yn=c+2;k<=N V0 q0[k]+=q4;}}};Xb c7;T X2 uk=0.253,c8=1.29,u9=1.16;T X2 ry=2.4;Xc me(Z6,Hj P i=Qc,qn=Wr r=1./(Qx,s.qm))C xd[24],zh=0.002+100.0*s.qm;S*jd=ua.Vd+24*u;R v:q9[u]P j=X3,p=Xy(j-1)C u2=sv(Q9 Vc(Q9,rz=sv(p,v)Vc(p,v)Z dv=Uc(v,i+(i<j)),du=Uc(u,j-(i<j));ll e6,e7;if(i<j){ll om=Yi[j]Ww[i+1],pm=Ym[j]W4[i+1];e6=qR[v]*pm-xw[v]*om;e7=om*xw[u]-pm*qR[u]Wy{ll om1=Yi[i+1]Ww[j+1],pm1=Ym[i+1]W4[j+1],om2=Yi[i]Ww[j],pm2=Ym[i]W4[j];e6=om1*xw[v]-pm1*qR[v];e7=qR[u]*pm2-xw[u]*om2 Jx c9=zh*V 0.5,0.06*dv)+Xt 0.65*Y(e6)Hv)C ga=zh*V 0.5,0.06*du)+Xt 0.65*Y(e7)Hv)Z yy=((c9<=ga?2:1)<<16)|v;Y yz=p<0?0:rz-v9[p]C zm=u2-c7*bi[Vk-k2*yz-(1-k2)*vm[v]*je-V c9,ga)-zh*(0.25*abs(i-j)/N)X p>=0)zm-=yw*zh*(ue[p]/16.0)X v==q9[u].front())zm+=.35*zh;Y z=u2*r,sp=z-(vm[v]+v9[u])*r,di=abs(i+1-j),r3=r*bi[Vk C pu=e7*(r*qv),pv=e6*(r*qv)C k8=Xt V pu+.1*du,pv+.1*dv),-1.,3.)C x6=.29*V 8.,.2*V du,dv))-.74*Jj.2*du)-.54*Jj.2*dv)C x7=1.9*z+3.02*sp-1.16*E 0.,sp)-1.18*yz*r-1.37*Jj r3);x7+=x6-.4*V 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==q9[u].front());x7-=c8*(p>=0?ue[p]/16.:0.);x7-=u9*(.39*Xt pu,-1.,3.)+.25*Xt pv,-1.,3.)-.24*Xt V pu,pv),-1.,2.)+.71*k8+.51*Xt k8,0.,2.));zm=(1.-uk)*zm*(r*4.9)+uk*x7-ry*(i+1==j)Z k=qn++;Vf k&&xd[k-1]<zm){xd[k]=xd[k-1];jd[k]=jd[k-1];--k;}xd[k]=zm;jd[k]=yy;}}Xb ju(Z6 U9 vu=Hf;R Vl++v)vu+=abs(Y(qR[v])*Ym[N]-Y(xw[v])*Yi[N])*qv;U Xt 0.003*N/(vu+0.1),0.45,4.0);}Xd ph Q[32],mf[25][32];Xc mg(Hj,D sh P cs=V sh,(D)kg[u]);Z8<32;++i P h=mf[cs][i];ph[u][i]=cs?ua[u*24+h]:u;}}Xc mh(D sh){Z8<=N;Xv qd[i][N]=qd[N][i]=0;Yn=1;k<=24;++k U9 gb=0,g=Ji j Yu i=1;i<=k;++i)g+=Un/i;Z8<k;++i){gb+=g/k;g-=Un
/(i+1);Vf j<32&&(j+.5)<32*gb)mf[k][j++]=i;}}R u=0;u<N;++u){mg(u,sh)F Vl++v)qd[Vk=(sr(Q9&Xm+((sr(Q9 Xw<<19);}}Xd mi=2,r4=6,mj=3;V3 gc(Ht){Zn r=Vy Z u=U2 Zn(Zj(r))*N)V9 X S(r>>Ku(r W6 X5)*na)W6];Xu(r&3)Jw&&xt)u=uf[((r W6 X5)*xt)W6]Z id=0,x=Qc,e=ph[u][(r>>35)&31]Z v=e X5;if(U2 r>>47)&7)<mi K2){id=((r>>56)*X6)>>8;v=Vu[id]X v<0||Xy(x+1)==v){id=qh.uc(u,id,(r>>4)&255);v=Vu[id Qy}e=v Qs y=X3 X Jq)W Yh x8=x<y;Yh zk=((e W6)&&((r>>40)&3))?Yh(e Xw:Yh(r>>42&1)Z j8=1+U2(r>>50 X5)*r4)>>14)X U2 r>>43)&7)<mj)j8=zk?zf[v]:zl[u];{if(zk?(x+S(x8)<U6-8||x+S(x8)>U4+8):(y-S(x8)<Qb-8||y-S(x8)>Wd+8))W}if(!(e W6)&&mi>S(r>>47&7)K2 P bn=id;j8=1;if(zk){Vf y+j8<N&&qh.qr[I[y+j8-1]][bn]==I[y+j8])++j8 Wy{Vf x>=j8&&qh.qr[I[x-j8]][bn]==I[x+1-j8])++j8;}}S z=zk?y+j8:x+1-j8;S a=X9=x8?V x+1,E 0,z)):y;S b=V8=x8?(zk?y:x+1):V x,E y+1,z))Z c=x8?E y,V N,z)):x+1;X4=c-1;S i=a?Hm-Kk,j=I[b-1],k=Kd-1],A=Hm],qO=I[b],qM=c==N?N:Kd];Zj g=qd[i][qO]+qd[j][qM]+qd[k][A],h=Vg[i]+Vg[j]+Vg[k];m.v7=S(g&Yw-S(h&Yw;Qw=S(g Wb-S(h Wb;Ub=(Yi[c]Ww[b])*(Wo)-(Ym[c]W4[b])*(Wn);Yd}Xd ko Q[6],xc Q,gf;Xb gg,jb;T Xp k9 Q4;Y4 S va(Z6,S a,S c U8=Hm-1],v=Kd-1],X8[c]U0 k9[u][y]+k9[v][x]-k9[u][x]-k9[v][y];}Xc ul(Z6,Hj P a=Qc+1,n=0,k[6]X a<N)R z=0;z<kg[u];z Q5 b=Ys[ua[24*u+z]X5]Z d=abs(b-a)X!b||d<2 Wc v=I[b-1],X8[b]Z A=Uc(x,b)+Uc(y,a)Z qP=Uc(u,b-1)+Uc(v,a-1)Z g=va(s,K1-S(gg*28000*Q3(d)/N+.16*V 9,V A,qP)))Jv n>=6&&g<=k[5]Wc t=V n,5);Vf t&&k[t-1]<g)k[t]=k[t-1],ko[u][t]=ko[u][t-1],--t;k[t]=g;ko[u][t]=y;n=V 6,n+1);}xc[u]=n;}V3 gh(Qz,S kh,S ug U8=Vq(N),x=Qc+1 X!xc[u]||x>=N)Wi y=Ys[ko[u][Vq(1+Vq(xc[u]))]]X x>y)Uh(x,y)X!x||x+1>=y)Wi Kt,d=Wr qj=-1e99;Jm<gf;j++){Zn w=Hn Z i=1+U2(w V9*kh)V9 Z k=(w&15)<(D)ug?i:1+U2(w>>8 X5)*kh)W6)Z A=x-(w&16?i:0),qM=y-(w&16?k:0),qP=A+i,qO=qM+k X!A||A<0||qP>=qM||qO>=N Wc f=w&16?va(s,A,qM):va(s,qP,qO);ll q5=(Yi[qO]Ww[qP])*(Ym[qM]W4[A])-(Ym[qO]W4[qP])*(Yi[qM]Ww[A])C q=f-q5*jb;if(q>qj)qj=q,a=A,b=qP,c=qM,d=qO,Ub=q5 B!a)Hb;m.j=c;M jg=Vt P x=Qh,y=I[j-1],v=Vh,w=I[j]H1(y,w),t=sr(x,w),z=H3);};jg(a,c);jg(b,d);Yd}Xb vv[4096];Xd ml,mm;V3 fan(Qz,Vb gi,Y&zn){Zn a=Hn,b=Hn Z u=U2 Zn(Zj(a))*N)V9 X S(a>>Ku(a W6 X5)*na)W6];Xu!(a&3)&&xt)u=uf[((a W6 X5)*xt)W6]Z i=Qc+1,e=ph[u][a>>35&31],v=e X5;if(S(a>>46&7)<mi K2){v=Vu[(a>>56)*X6>>8 Qy e=v Qs j=X3 X i==j||i-1==j)W Yh zk=e W6&&(a>>40&3)?Yh(e Xw:Yh(a>>42&1)X zk?Uc(v,i-(i>j))>8:Uc(u,j-(i<=j))>8)Wi x=i==N?N:Vh,y=!j?N:I[j-1];ll q=Yi[j]Ww[i],p=Ym[j]W4[i]C qK=qv*qf*p,qJ=qv*qf*q;S j8=S(a>>43&7)<mj?(zk?zf[v]:zl[u]):1+U2(a>>50)*mm)>>14)Z mn=i<j?(zk?j+1:0):j+1,mx=i<j?(zk?N:i-1):i-1;if(mn>mx)Wi k=zk?V mx,j+j8):E mn,i-j8);Zj l=qd[Vk,h=Vg[u]+Vg[y];X2 zh=Wf;Y th=1/zx,qj=Ji mo=-1;Qi<ml;t Q5 w=k+(zk?t:-t)X w>mx||w<mn)w=zk?mn+t-1:mx-t+1;if(w<mn||w>mx)Y0 S o=w?I[w-Kk,d=w<N?I[w]:N;Zj ge=l+qd[y][d]+qd[o][x],vo=h+Vg[o]Z dg=S(ge&Yw-S(vo&Yw,dr=S(ge Wb-S(vo Wb C z9=vv[b&4095]*th;Y z=gi+dg*zh-dr*2e-6-(Yi[w]Ww Qd*qK+(Ym[w]W4 Qd*qJ+z9;if(z>qj){qj=z;zn=z9;mo=w;m.v7=dg;Qw=dr;Y0}b>>=12 B mo<0)W k=mo;X9=V{i,j,k});X4=E{i,j,k})-1;V8=i+j+k-X9-X4-1;Ub=(Yi[k]Ww Qd*p-(Ym[k]W4 Qd*q;Yd}Xd um,pk;Ka r5(Z7,qb&w,Y z9,Vi,RNG&r P Yz=Uj;Yh zs=b-a<c-b;if(V b-a,c-b)>4||c-a<3)W Zn gj[8]={}J9&jd=zs?kk:ks;M jg=Yx v Ke*p=&jd[kr*v]F z=0;z<kr;z++)gj[z]|=p[z];}Z l=zs?b:a,h=zs?c:b;Yn=zs?a:b;k<(zs?b:c)V0 jg(Xk)Z p Q,t Q,n=0,f=0;Yh mp=pk&&Vq(16)<pk;S j9=-1;R d=0;d<h-l;d Q5 k=zs?l+d:h-d-1,x=Xk;Yh mr=gj[x>>6]>>(x&63)&1 X!mr&&mp&&k==j9){mr=Hg
;jg(x)B mr J n>=um)W t[n++]=x;if(mp&&((zs?zf[x]:zl[x])>1))j9=k+(zs?1:-1)Wy p[a+f++]=x B!n||!f)W if(zs){Hi(I.Zv+a,I.Zv+b,p+a+f);Hi(t,t+n,p+c-n)Wy{reverse(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Hi(I.Zv+b,I.Zv+c,p+a+n)Qs dg=0,de=0,jf=-w.z8(m),u=Xy(a-1),v=u;ll po=Yi[a],dc Yu i=a;i<=c;i Q5 x=i==c?Xy(c):p[i],y=Xy(i);Zj j=sr(u,x),k=sr(v,y);dg+=S(j&Xm-S(k&Xm;de+=S(j Xw-S(k Xw;u=x;v=y;if(i==c)Y0 S d=Uc(x,i)X d>8)W jf+=d*w.zj[x];dc+=(po-Yi[Ys[x]])*xw[x];po+=qR[x]B U3+dc>qP||dg*Xn-de*2e-6-qf*dc*qv+z9<=qa*jf)W Hi(p+a,p+c,I.Zv+a);s.zd(a,c-1);U3+=dc;s.Gi+=dg;s.Ei+=de;s.kz();w.jm(s,m,jf);Yd}Xb y4[65536],bo,vw;Xd gk,bp;Ka ms(Qz,Vb qa,Y&zn P a=(xt&&Vq(4)Jw)?(Ys[uf[Vq(xt)]]+1)%N:Vq(N)Z j4=V N-a,Vq(16)<bp?zf[Hm]]:1+Vq(gk))Z b=a+j4,X8[b-1],fd=0,fe=N-j4;R i=a;i<b;i++U8=Vh;fd=E fd,Qb-i+a);fe=V fe,Wd-i+a)F v:ji[u])if(X3<a)fd=E fd,X3+1)F U5)if(X3>=b)fe=V fe,X3-j4)B fd>fe)Wi l=Xy(a-1),h=Xy(b)J9 zm=Vt){Zj z=sr(K3 U0 S(z&Xm*Wf-S(z Xw*2.e-6;}C je=Kf*(Wo),bq=Kf*(Wn)C c0=zm(l,x)+zm(y,h)-zm(l,h)-je*Yi[a]+bq*Ym[a];D r6=Hn X5;Y qN=bo/zx,ss=Ji q8=-1;Y qj=c0+qN*vw*y4[Hn X5]-V 2.e-3,qa*8)F k=fd;k<=fe+j4;k++J(k>=a&&k<=b)||(k<a?k:k-j4)<fd||(k<a?k:k-j4)>fe Wc i=Xy(k-1),j=Xy(k)C z=zm(i,x)+zm(y,j)-zm(K3-je*Yi[k]+bq*Ym[k]C nx=y4[(r6+k)X5]*qN;if(z+nx>qj)qj=z+nx,q8=k,ss=nx B q8<0)W X9=V a,q8);X4=E b,q8)-1;V8=q8<a?a:b;xl(Xr;zn=E 0.,ss);Yd}Xd ng,mt Q[12],nr Q;Xc zq(){R Vl v Q5 n=Wr p8[12]F Z3{if(qo[Vk<-1e6 Ur x=qo[Vk-je*v9[u]Z t=V 11,n)X n==12&&x<=p8[11])O Vf t&&x>p8[t-1])p8[t]=p8[t-1],mt[v][t]=mt[v][t-1],t--;p8[t]=x;mt[v][t]=u;n=V 12,n+1);}nr[v]=n;}}Xd pl;Xb jo,ka,un;Xb y5,mv,mw,zy;T array<ll,3>my[24];Xd za;Xd ni,vb;Xb y6;Xd fo Q4;Xd br,mz;Kc qN,class qF>AL Kb sq(qN*A,S x,S y,S W2,S Xq){qN t[528];Yp n=x+y,qS=32/Y1(qN)J9 zn=[](qN*to,H qN*xe,S n,qN jg)AL{S i=0;qF v Zg;i+qS<=n;i+=qS){Zw&v,xe+i,Kg v+=jg;Zw to+i,&v,32)B i<n J n>=qS){Zw&v,xe+n-qS,Kg v+=jg;Zw to+n-qS,&v,32)Wy for(;i<n;Xv to[i]=xe[i]+jg;}};zn(t,A,n,0);zn(A,t+x,y,W2);zn(A+y,t,x,Xq);}Kb ya(W0,Yo,S q4 J w.z5){zu(Xr;U;}Yp a=X9,x=V8-a,y=Uj-V8,n=x+y,e=a+n,q=V x,y)Z*p=I.Vd X q<=4){T Wj id=Uf,7};T H VS is=Uf,7}Jy up=x<=y;Yp l=n-q,xe=up?q:-q,W2=up?0:q,ct=a+(up?l:0),r7=up?a:V8;Yp dO=up?S(Yi[a]Ww[V8]):S(Yi[e]Ww[V8]),dP=up?S(Ym[a]W4[V8]):S(Ym[e]W4[V8])Z wr[4]Ue<q V0 wr[k]=p[r7+k]Z*H TO=(S*)Yi+1,*H TP=(S*)Ym+1;M xu=Yx o)AL{Yp k=a+W2+o;Wj in=id<l-o;H VS is2=is<X1(l-o)J9 nj=Yx*A,S jg)AL{VI v,w;Zw&v,A+k+xe,Kg Zw&w,A+k,Kg v=in?v+jg:w;Zw A+k,&v,Kg}J9 nk=[&](Xp*A,S jg)AL{VS v,w;Zw&v,A+k+xe,16);Zw&w,A+k,16);v=is2?v+X1(jg):w;Zw A+k,&v,16)U0 v;};nj(p,0);nj(TO,dO);nj(TP,dP);nk(w.fm,xe);nk(w.fn,-xe);nk(w.qo,0);}X up)R o=0;o<l;o+=8)xu(o);Yv R o=(l-1)&~7;o>=0;o-=8)xu(o)Z uo=TO[ct-1],up2=TP[ct-1]Ue<q V0{Yp v=wr[k],z=ct+k;H M&f=yt[v];p[z]=v;TO[z]=uo+=f.o;TP[z]=up2+=f.p;w.fm[z]=f.e-z;w.fn[z]=z-f.l;w.qo[z]=w.zj[v];}Uw<e V0 Ys[Uk]=k Wy{S*z=p+a,t Q X x<y){Zw t,z,Va*x)W5(z,z+x,Va*y);Zw z+y,t,Va*x)Wy{Zw t,z+x,Va*y)W5(z+y,z,Va*x);Zw z,t,Va*y);}ll o=Yi[a],r=Ym[a]F k=a;k<e;k Q5 v=Uk;M&z=yt[v];X3=k;Yi[X7=o+=z.o;Ym[X7=r+=z.p;w.fm[k]=z.e-k;w.fn[k]=k-z.l;w.qo[k]=w.zj[v];}}S bl=w.q3;w.q3+=q4;if(bl||w.q3 P q1=bl?Jk[a]:0;Uw<e;k+=8){VS u,v,c;Zw&u,w.fm+k,16);Zw&v,w.fn+k,16);Zw&c,w.qo+k,16);u=u>v?u:v;u=u>0?u:(VS){};u*=c;VI d=Yq(u,VI);Zw w.qO+k,&d,Kg}Uw<e V0 Jk[X7=q1+=w.qO[k]X w.q3 J!bl)fill(Jk+1,Jk+a+1,0)X!bl)fill(Jk+e+1,Jk+N+1,q1);Xu q4)Yn=e+1;k<=N V0 Jk[k]+=q4
;Q8 X9)s.u2(X9-1);s.u2(X9+y-1);s.u2(X4);Uq);}Zy vx{S yb Q[16],qg=0;Yh x0=Zo Zz xr(){W3 fill_n(yb[u],16,-1)F Z3 Qi<X6;t Q5 v=Vu[t]X v>=0)yb[v][t]=u;}}Zy nl{S i,j,k;}Z gl(Z6,S g,nl*r8,S cu J!x0||X6<4)U 0;Yp u=I[g-1],v=I[g]Z m=0,l=0,r=0,vo[4],kl[4],t=qg;M nm=Vt,Jg J i<j?(k<i||k>j):(k>j&&k<i))r8[m++]={i,j,k};}X++qg>=X6)qg=0;M jg=Vt,S t P a=Qh,b=I[j]Z h=i-1,k=j+1;h=E 0,i-zl[a]),k=V N,j+zf[b]);nm(i,j,k);nm(i,j,h);};Q6 wt=2;R z=0;z<X6;z++){t=(t+1==X6?0:t+1)Z a=yb[v][t],b=Vu[t]X a==u||b==v Wc i=a==-1?-1:Ys[a]+1,j=b==-1?-1:Ys[b]X i==-1&&j==-1)O Yh p=l<wt&&a!=-1&&i!=g+1,q=r<wt&&b!=-1&&j+1!=g;R x=0;x<l;x++)if(vo[x]==a)p=Zo R x=0;x<r;x++)if(kl[x]==b)q=Zo if((p||q)&&a!=-1&&b!=-1&&i!=g+1&&j+1!=g)nm(g,j,i)X p){vo[l++]=a;jg(i,g,t)B q){kl[r++]=b;jg(g,j,t)B l>=wt&&r>=wt)Y0}U m;}}zv;Zy Tide{S at=2048,gm[32768]Z xr(ll c,ll g,ll e)H{Zn t=c*0x9e3779b97f4a7c15ULL+g*0x8790f6a1bc12b059ULL+e*0xd6e8feb86659fd93ULL;U t>>49;}Yh bt(Vo,Y jv)Q7 at-gm[xr(U3+Ub,s.Gi+m.v7,s.Ei+Qw)]<=32 Wx kb(Z6){gm[xr(U3,s.Gi,s.Ei)]=++at;}}yd;Xd bu[24][3],bv[24][3];Zy r9{Y zg=0,ye=0,jw,kc,jx,z3=0,rr[Hk,bb[Hk;L rf[Hk,bf[Hk;Zz xy(){zg=0 Wx jm(Z6,Y qz){jw=Xn;kc=Qx,s.qm)C x9 Q;Xx(v9,N,rr);Xx(vm,N,bb);rr[N]=bb[N]=-1e9;Qf<Ua;k++U8=Xk,v=I[X7;D e=Vg[u];x9[k]=v9[u]+vm[v]-(e&Yw*jw+(e Xs Qs x=Ua-E 1,N/Kg X0(x9,x9+x,x9+Ua)C h=x9[x]+.035*kc X!z3)z3=h;Yv z3+=.22*(h-z3);ye=E.03*kc,z3);zg=.855;zg*=Xt.958-qz,0.,.16)*6.25;jx=.70*kc;R u=0;u<=N;u++)rf[u]=L(rr[u]-ye),bf[u]=L(bb[u]);}Z1 L cv(Hj,S v,Zj e)H{Y z=rr[u]+bb[v]-(e&Yw*jw+(e Xs;U L(zg*Xt z-ye,0.,jx));}Z1 Y y7(S x,S y,S z,S A,S qP,S qM,Zj e,Zj f,Zj g,Zj h,Zj i,Zj j)Q7 cv(x,qP,e)+cv(y,qM,f)+cv(z,A,g)-cv(x,A,h)-cv(y,qP,i)-cv(z,qM,j);}Z1 Y jg(Vo)H{if(!zg||Vz)U 0.;Yb=X4;S x=a?Hm-Kk,y=I[b-1],z=Kd],A=Hm],qP=I[b],qM=c+1<N?Kd+Kk;U y7(x,y,z,A,qP,qM,qd[x][qP],qd[y][qM],qd[z][A],Vg[x],Vg[y],Vg[z]);}}zz;Zy bw{Zy Way{X1 a,b;S fp;Hl hc{Way ff[2];};hc hd Q4;Zy y8{X1 i,j,x,y;};y8 kb(Vo,S g P l=X9,c=V8,h=Uj;S z8=g==l?h:g==c?l:c,gn=g==l?c:g==c?h:l;S a=I[g-1],b=I[g],x=Xy(z8-1),y=Xy(gn)U0{(X1)a,(X1)b,(X1)x,(X1)y}Wx y9(y8 u J xa)Uh(u.i,u.j),Uh(u.x,u.y)J9&h=hd[u.i][u.j]Z n=2;Jg=0;Vf k<n-1&&(h.ff[k].a!=u.x||h.ff[k].b!=u.y))k++Zg;k;k--)h.ff[k]=h.ff[k-1];h.ff[0]={u.x,u.y,yd.at}Qs ft(Z6,S g,vx::nl*cu,S tc P a=I[g-1],b=I[g]J9&h=xa?hd[b][a]:hd[a][b]Z n=2;R v=0;v<n;v++Ke q=h.ff[v]X!q.fp)Y0 S x=q.a,y=q.b;if(xa)Uh(x,y)Z i=x<0?0:Ys[x]+1,j=y<0?N:Ys[y]X i==g||j==g)O M jg=Yx p,S q,Jg J p==q||p==q+1||p<1||q>=N||k<0||k>N||tc>=60)U;if(p<q?(p<k&&k<q):(k<=q||k>=p))U;Jh==q||k==p)U;cu[tc++]={p,q,k};}X j<N)jg(g,j,i);Xu i>0)jg(i,g,j);}U tc;}}ki;Zy Memo{Zy Cell{D xd;S fp;L uq;}gp[65536];D he(Vo){D x=I[X9]*509+I[V8],y=I[X4]*509+I[V8-1];D z=(Xy(X9-1)+1)*509+Xy(Uj)+1;U x*0x9137bc35u+y*0x9e3779b9u+z*0xa92d143du;}}gq;Xd jp;Ka kq;T Q6 gs=5;Ka xf(W0,Yo,Y uq,Vi,S q6 J q6==za)kq=false,jp=8;D xr=gq.he(Xr;M&m0=gq.gp[xr W6];L nn=uq;if(m0.fp&&m0.xd==xr&&yd.at-m0.fp<1024&&uq<=m0.uq+.024*zy)Wi vo=w.z8(m);my[q6]={U3,s.Gi,s.Ei}J9 no=[]Vm{W}Z v=Hr,m,vo,no)X v==w.qx)W ya(s,w,m,v);uq-=v*qa;S np[3]={X9,X9+Uj-V8,Uj}Z g=-1;Y gt=1e5;M wa=Yx k J k<=0||k>=N)U;S x=I[k-1],y=Xk;Zj e=Vg[x]C z=(e&Yw*Xn-Hh*((e Wb*.001)-v9[x]-vm[y]X z<gt)g=k,gt=z;}F t=0;t<3;t Q5 k=np[t];wa(k);bu[q6][t]=Xy(k-1);bv[q6][t]=Xy(k);}Yn=q6+1;k<=za V0 Jm<3;j Q5 x=bu[k][j]X x>=0&&Xy(Ys[x]+1)==bv[k][j])wa(Ys[x]+1)B g>0 U8=I[g-1],v=I[
g]Z jx=V kg[u],mz)Z n=V ng,nr[v])C qj=q6?-ka:0.,yf=Wr jy=q6?-ka-mv*zy:0.;Y wb=q6?mw*zy:0.;qw ur,vc;S gu=N,gv=N Jy pn=q6&&!kq;Y Xq=qj,kd=0.;S nq=jx+n;S m1=nq?br:0;vx::nl ja[64]Z tc=zv.gl(s,g,ja,gs);tc=ki.ft(s,g,ja,tc);Yr)Xd ci[136],cj[136],ck[136]Z ns=0;Yp*qK=I.Vd,*qJ=Ys.Vd;H rj*TO=Yi,*TP=Ym;R t=tc;t--;Ke&o=ja[t]X o.i==o.j||o.i==o.j+1)O ci[ns]=o.i;cj[ns]=o.j;ck[ns++]=o.k B m1 P pi[12],pj[12],k0[12],k1[12],l0[12],h1[12],su[12]F z0=0;z0<nq;z0 Q5 z=jx==n?(z0>>1)+((z0&1)?jx:0):z0,i=g,j=g;if(z<jx)j=qJ[ua[u*24+z]X5];Yv i=qJ[mt[v][z-jx]]+1 Jy in=i>j;Yp a=in?j:i,b=in?i:j;pi[z0]=i;pj[z0]=j;su[z0]=2*U2 i!=j)&(i!=j+1));k0[z0]=in?b:a;l0[z0]=in?a+1:0;k1[z0]=in?a:b;h1[z0]=in?b-1:N;}R t=0,z=0,j8=1;t<m1;t+=2){ci[ns]=ci[ns+1]=pi[z];cj[ns]=cj[ns+1]=pj[z];ck[ns]=E l0[z],k0[z]-j8);ck[ns+1]=V h1[z],k1[z]+j8);ns+=su[z]X++z==nq)z=0,++j8;}}R t=ns;t&7;t++)ci[t]=ck[t]=1,cj[t]=2;Wj qQ=Wz{}+524287;Xe sf=Xn,cf=Kf,pf=qa,sc=.72*zy,sl=zz.jw,li=zz.jx,st=zz.zg,rm=uq;Yp*lk=(Yp*)Vg,*jn=(Yp*)qd;M fu=[](VI x)AL{U Yq(x,VF);}J9 m2=[Kv,q-(q>0?Wz{}+1:Wz{}))U0 q==0?Wz{}+N:x;}J9 yg=[Kv,q+(q==N))U0 q==N?Wz{}+N:x;}J9 wu=[&](VI x,VI y,VI e)AL{VF z=(VF)qu(zz.rf,x)+(VF)qu(zz.bf,y)-fu(e&qQ)*sl+fu(Wz((VU)e Wb)*2e-6f;z=z>0?z:(VF){}U0 z<li?z:(VF){}+li;};Yr)T L wc[136];T D Wq z4[17];{Xe gt=L(jy)-1e-6f;Qi<ns;t+=8){Wj qE=*(VI*)(ci+t),qI=*(VI*)(cj+t),K=*(VI*)(ck+t),e8=qE<qI?qE:qI,hf=qE+qI-e8,qG=e8<K?e8:K,qO=hf>K?hf:K,qM=qE+qI+K-qG-qO;VI ok=(K!=e8)&(K!=hf)&~((qG==X9)&(qO==Uj)&(qM==np[1])Jv!w.z5)ok&=(fv(w.fn,qG)+qO-qM<=8)&(fv(w.fm,qM)+qM-qG<=8);Wj x1=m2(qE),y1=yg(qE),x2=m2(qI),y2=yg(qI),x3=m2(K),y3=yg(K);Wj f1=qu(jn,x1*505+y2),f2=qu(jn,x2*505+y3),f3=qu(jn,x3*505+y1);Wj l1=qu(lk,x1),l2=qu(lk,x2),l3=qu(lk,x3);H VU A=(VU)(f1+f2+f3),qC=(VU)(l1+l2+l3);Wj po=qu(TO,qE),pp=qu(TP,qE);VF m3=rm+fu(Wz(A&(VU)qQ)-Wz(qC&(VU)qQ))*sf-fu(Wz(A Wb-Wz(qC Wb)*2e-6f-(fu(qu(TO,K)-po)*fu(qu(TP,qI)-pp)-fu(qu(TP,K)-pp)*fu(qu(TO,qI)-po))*cf;if(w.q3)m3+=pf*fu(qu(Jk,qO)-qu(Jk,qG)Jv st){ok&=m3+sc>gt;m3+=st*(wu(x1,y2,f1)+wu(x2,y3,f2)+wu(x3,y1,f3)-wu(x1,y1,l1)-wu(x2,y2,l2)-wu(x3,y3,l3));}*Yl(wc+t)=m3;z4[t>>3]=m4(ok&(m3>gt));}}Qi<ns;t+=8){for(D f=z4[t>>3];f;f&=f-1 J wc[t+Uo(f)]<=L(jy)-1e-6f)O Yp q=t+Uo(f),i=ci[q],j=cj[q],k=ck[q],a=V K3,b=E K3,qG=V a,k),qO=E b,k),qM=a+b+k-qG-qO;Yp xi=i?qK[i-Kk,yi=i<N?qK[i]:N,xj=j?qK[j-Kk,yj=qK[j],xk=k?qK[k-Kk,yk=k<N?qK[k]:N;H ll po=TO[i],pp=TP[i];qw h;h.a=qG;h.b=qM;h.c=qO-1;h.dC=(TO[k]-po)*(TP[j]-pp)-(TP[k]-pp)*(TO[j]-po);Zj e1=qd[xi][yj],e2=qd[xj][yk],e3=qd[xk][yi],A=e1+e2+e3,qC=Vg[xi]+Vg[xj]+Vg[xk];h.v7=S(A&Yw-S(qC&Yw;h.v8=S(A Wb-S(qC Wb C m3=uq+h.v7*Xn-.000002*h.v8-h.dC*Kf;S d=w.z8(h)C bx=0;if(zz.zg J m3+qa*d+.72*zy<=jy)O m3+=bx=zz.y7(xi,xj,xk,yi,yj,yk,e1,e2,e3,Vg[xi],Vg[xj],Vg[xk])B m3+qa*d<=jy Wc p=Hr,h,d,Yx z){U m3<=qa*z+jy;}Jv p==w.qx||m3<=qa*p+jy Ur fx=uq+x4(s,h,1,qf)+bx;Y jv=fx-qa*p;if(jv<=jy)O array<ll,3>xd{U3+h.dC,s.Gi+h.v7,s.Ei+h.v8}Z ix=q6;Vf ix<=za&&my[ix]!=xd)ix++X ix<=za)O if(jv>0 J yd.bt(s,h,jv)||!qk(s,h))O M bz=ki.kb(s,h,g)X q6&&jp){--jp;if(xf(s,w,h,p*qa,Uy(bz);Yd}}ki.y9(bz);ya(s,w,h,p);Yd}{M nu=Yx x,S y,Zj e J x==N||y==N)U 0.;Y q=Wt U0 q-(e&Yw*Xn+Hh*((e Wb*.001);}C cu=E{nu(xi,yj,e1),nu(xj,yk,e2),nu(xk,yi,e3)});jv+=V wb,y5*cu)X jv<=(pn?Xq:qj)Wc x=qK[qG],y=qK[qO-1]X ni-fo[x][y]<vb)jv-=y6*zy;if(jv<=(pn?Xq:qj)||!qk(s,h))O if(jv>qj J pn)vc=ur,Xq=qj,kd=yf;qj=jv;ur=h;yf=fx;gu=x;gv=y;}Xu h.a!=ur.a||h.b!=ur.b||h.c!=ur.c){vc=h;Xq=jv;kd=fx;}jy=E jy,(pn?Xq:qj)-wb);}Q8 ur.b){bw::y8 ff
=ki.kb(s,ur,g)X xf(s,w,ur,yf,Uy(ff);Yd}fo[gu][gv]=ni;if(vc.b&&!kq){kq=Hg;bw::y8 ff=ki.kb(s,vc,g)X xf(s,w,vc,kd,Uy(ff);Yd}}}}qw m5;m5.a=X9;m5.c=X4;m5.b=np[1];m5.dC=-Ub;m5.v7=-m.v7;m5.v8=-Qw;ya(s,w,m5,-v);m0={xr,yd.at,nn};W}Zy m6{S wv=0,n Q,zo Q;Zz jm(Z6){++wv;R Z5{Hj=Xk,v=Xy(Vj)X n[u]&&zo[u]==v)n[u]++;Yv n[u]=1,zo[u]=v;}}Y zg Yj Q7 n[a]&&zo[a]==b?Jj Y(n[a])/E wv,1)):0.;}}xo;Zy we{using b3=Zn;T Q6 qQ=3841,qL=8192,K=12288,qI=4096;Zy Arc{X1 v,j9;Hl b4{S hg,qr;Y wc;Hl hh{b3 xd;S m7;ll yh;b3 e9;Hl Map{hh vy[qQ+1]Z qn=Ji jd[qL]={};Xp W2[4][qI],qr[4][qQ+1];Zz xy(){qn=0;Us(jd,0,Y1(jd));Us(W2,0,Y1 W2)Qs qg(b3 x){D g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Vf jd[g]&&vy[jd[g]].xd!=x)g=(g+1)&(qL-1)U0 g Qs jg(b3 x,b3 e9=0 P&i=jd[qg(x)]X!i){i=++qn;vy[i]={x,-1,0,e9}F b=0;b<4;b++Ke&w=W2[b][(e9>>(b*12))&(qI-1)];qr[b][i]=w;w=i;}}U i;}}m8[2];b4 gw[2][K];Arc m9 Q[K];Xp p[qQ]Q;b3 xd Xj,w0[qQ],sw Q,ta[qQ]Z n=Ji size=3840;Y q1=0.283,qr=q1;we(){RNG r(93979)F z=0;z<512;z++){xd[z]=(Hn&~511ull)|z;if(z<505)sw[z]=Hn&~(b3(qI-1)<<((z&3)*12));}}Zz d7(Z6,Y qz J qz<qr||n>=size||n>=qQ-1)U;Xx(I.Vd,N,p[n++]);qr+=(.985-q1)/size Wx us(Ye,Y jt,S yl=0,Y qf=1.){Xx(I.Vd,N,p[n])Z r=n+1-yl Y3(w0,r,0)Y3(ta,r,0);Map*x=m8,*y=m8+1;b4*u=gw[0],*v=gw[1];x->xy();x->vy[x->jg(0)].m7=0;u[0]={N,-1,0}C jw=Wf;Y qj=Q1;S end=-1,hj=-1;Y zn=0;M w=[&]Yj{Zj h=qd[a][b]U0(h&Yw*jw-(h Xs;}Z by[qQ]F Z5{if(!(k&3)&&Z4>jt)Y0 y->xy()F j=0;j<r;j Q5 v=p[j+yl][k];w0[j]^=xd[v];ta[j]^=sw[v];by[j]=y->jg(w0[j],ta[j])Qs q=Ji bn=Xk,yw=k?I[k-Kk;zn+=w(yw,bn)Ww[k]*xw[bn]*qv*qf;R h=1;h<=x->qn;h++){hh&xe=x->vy[h]X xe.m7<0)O R b=0;b<4;b++)R t=y->W2[b][(xe.e9>>(12*b))&(qI-1)];t;t=y->qr[b][t]){b3 q4=xe.xd^y->vy[t].xd;S z=q4&511 X(z&3)!=b||z>=N||q4!=xd[z]||lo[z]>k||hi[z]<k Ur fx=-1e30;S sx Yu i=xe.m7;i>=0;i=u[i].qr U9 f=u[i].wc+w(u[i].hg,z)X f>fx)fx=f,sx=i;}fx-=xe.yh*xw[z]*qv*qf;hh&to=y->vy[t];to.yh=xe.yh+qR[z]X q>=K)O m9[k][q]={(X1)z,(X1)sx};v[q]={z,to.m7,fx};to.m7=q;if(t==by[r-1]P zo=Vj<N?I[X7:N;Y f=fx-zn+w(z,zo)-w(bn,zo)X f>qj)qj=f,end=k,hj=q;}++q;Q8!q)Y0 Uh(Q9;Uh(x,y)B end<0)U;M ps=I;Yn=end;k>=0;k--Ke a=m9[k][hj];hj=a.j9;ps[k]=a.v B zi(ps)&&dx(ps)>s.qD()+Q1 J xx(ps)<=qP)s.xy(ps),Uz Xu qf<2.5&&Z4<jt)us(s,jt,yl,qf==1.?1.5:2.5);}}};T we fg;Zy Flow{Zn wf Q[8]={};Xp j9 Q={},k8 Q={}Z wg=Wr ya=1.,hl=1.,ut=1.,uu=-1.;Zz pw(Z6,Y qp P hn=0,jg=0,gx Yu Z5{Hj=Xk,v=k==Ua?N:I[X7;Zn&jd=wf[u][v/64],h=Je(v&63);hn+=v!=j9[u];jg+=!(jd&h);jd|=h;gx+=V 12,abs(k8[u]-k));k8[u]=k;j9[u]=v B++wg==1)U;Y z=hn+.03*N;ya+=.2*Q3(hn)/N-ya);hl+=.2*(jg/z-hl)C tb=Xt gx/(9.*z)-(1.23-.46*qp),-.55,.55);ut=exp(0.5625*tb)C nv=hl;if(uu<0&&qp<jo&&qp>=.18&&nv<0.07){uu=qp;jo=qp;}}}vp;Zy td{S ym=1,nw=12,gy=5;S gz=2048,ug=5;Y yo=.35,q1=.28;Zy te{ll q5;Y xd;S w5,jv,g0,q4;Hl ho{te a[16]Z n,ny;Zz ct(te q P j=n++;Vf j&&a[j-1].xd<q.xd)a[j]=a[j-1],--j;a[j]=q;}Hl fy{qw m;S hp=0,q4=Wr zm=0,xd=0;};Xb n0(Y amp,D ud,Hj,Kp amp*y4[((ud^D(u*509+v))*0x9e3779b9u)W6];}Yh n5(Z6,H qb&w,S h,Vi,Y z9,Y fz,D ud,fy&ps){ho x8[41],zs[41]Z wh[2]={};X2 jw=Wf Jy b5=j5+s.G>=1.;Yp f=I[h-1],t=I[h];D z3=qd[f][t]F zk=0;zk<2;zk Q5 n=zk?N-h:h;M n6=zk?zs:x8;R vd=0;vd<=V n-1,nw);vd Q5 i=zk?h+vd:h-vd;Hj=zk?Vh:Qh X Uc(u,h-1+zk)>8||(!vd&&ym==2))O M&q=n6[wh[zk]];q.n=0;q.ny=u X!vd)q.ct({0,0,h,0,0,0});Yv R j4=1;j4<=V n-vd,gy);j4 Q5 c=zk?i+j4:i-j4;qw m;X9=zk?h:c;V8=i;X4=(zk?c:h)-1 X!qk(Xr)Y0 S q4=Hr,m,w.z8(m),[]Vm{W}Jv q4==w.qx Wc p=
c?Kd-Kk,d=c<N?Kd]:N;D vo=qd[p][d]+qd[Qh][Vh];D x7=zk?qd[p][t]+qd[Qh][d]:qd[p][Vh]+qd[f][d]Z g=S(x7&Yw-S(vo&Yw,r=S(x7 Wb-S(vo Wb;ll b6=(Yi[Uj]Ww Qd*(Ym[i]W4[X9])-(Ym[Uj]W4 Qd*(Yi[i]Ww[X9]);q.ct({b6,g*jw-r*.000002-b6*Kf-q4*qa,c,g,r,q4})B q.n)++wh[zk];}}Qj<wh[0];a++)R b=0;b<wh[1];b++Ke&x=x8[a]J9&y=zs[b]Z u=x.ny,v=y.ny X(u==f&&v==t)||(ym==3&&u!=f&&v!=t))O D e=qd[Vk Z g=S(e&Yw-S(z3&Yw,r=S(e Wb-S(z3 Wb C tf=g*jw-r*.000002+z9;Y tj=n0(fz,ud,Q9 C ve=Qu;Z8<x.n;Xv{M&l=x.a[i]X b5&&l.xd+y.a[0].xd<ve)Y0 Jm<y.n;j++Ke&z=y.a[j]X b5&&l.xd+z.xd<ve)Y0 qw m;X9=l.w5;X4=z.w5-1;V8=Qc+1;m.j=X3;m.v7=g+l.jv+z.jv;Qw=r+l.g0+z.g0;Ub=l.q5+z.q5;S q4=l.q4+z.q4;Y d=Qg,1,qf)-qa*q4;if(d+z9<=0 Ur q3=d+z9+tj;if(q3>ps.xd)ps={m,h,q4,d,q3},ve=Qu;}}}U ps.hp!=0;}Xc b7(W0,H fy&ps Ke&m=ps.m;S h=ps.hp;M b=I.Zv X V8<h)rotate(b+X9,b+V8,b+h)X m.j>h)rotate(b+h,b+m.j,b+Uj);J0 Uq);w.jm(s,m,ps.q4);}Yh g1(W0,RNG&r,Vb qa P h=1+Vq(Ua)X xt&&Vq(8)<ug)h=V Ua,Ys[uf[Vq(xt)]]+1);fy a;D ud=Hn X!n5(s,w,h,Wl,vv[ud&4095]/zx,yo/zx,ud,a))W b7(s,w,a)X!w.q3)Uz Yd}};Xc jh(Z6){Qj<N;++a){yx[a]=-1e9;R c:q9[a])yx[a]=E yx[a],sv(a,c)Vc(a,c)-k2*vm[c]);}}Xc n7(W0,D qe){xa=!xa;Uh(qR,xw);Uh(ji,z6);Uh(ks,kk);reverse(p5.Zv,p5.V5);Y2 P l=lo[i];lo[i]=Ua-hi[i];hi[i]=Ua-l;yt[i]={S(qR Qd,Qr};Uh(v9[i],vm Qd;xc[i]Yu j=0;j<i;j++){Uh(SR[i*N+j],SR[j*N+i]);Uh(k9[Vs,k9[j]Qd;Uh(bi[Vs,bi[j]Qd;Uh(qo[Vs,qo[j]Qd;Uh(fo[Vs,fo[j]Qd;}}Qi<X6;t Q5 a Q Y3(a,N,-1)F Z3{S v=Vu[t]X v>=0)a[v]=u;}W3 Vu[t]=a[u];}qh.vt()J9 g3=[&](qc&x){reverse(x.p.Zv,x.p.V5);x.U7;};Uh(zf,zl)X xo.wv){m6 w8{};w8.wv=xo.wv Y3(w8.zo,N,-1 Vw a Q5 b=xo.zo[a]X b>=0)w8.zo[b]=a,w8.n[b]=xo.n[a];}xo=w8 B vp.wg P vo Q Y3(vo,N,N Vw a++){vo[vp.j9[a]]=a;vp.k8[a]=Ua-vp.k8[a];}Xx(vo,N,vp.j9 Vw a++){vp.wf[a][N/64]&=~(Je(N%64))F b=0;b<a;b++Ke&x=vp.wf[a][b/64]J9&y=vp.wf[b][a/64]X((x>>(b%64))^(y>>(a%64)))&1)x^=Je(b%64),y^=Je(a%64);}}}g3(s);g3(xn);w.xy(s)F Z5 Jk[X7=Jk[k]+w.qO[k];Z8<fg.n;Xv reverse(fg.p[i],fg.p[i]+N)Z b8 Q,b9 Q;W3{S a=Qb,b=Wd F v:ji[u])a=E a,X3+1)F U5)b=V b,X3-1);b8[u]=a;b9[u]=b;}X2 y7=.47,dis=.65,q5=.72;W3 R Vl v++)if(qo[Vk>-100. P i=Qc,j=X3;M wi=Yx a,Jg,S d P q8=k-(d<k)C u6=Y((Yi[k]Ww[d])*xw[a]-(Ym[k]W4[d])*qR[a])*qv;S j8=E 0,E b8[a]-q8,q8-b9[a]))U0 q5*Xt u6,-.4*zy,2.*zy)+dis*zy*Jj.24*j8);}C r3=V wi(u,j,i),wi(v,i+1,j));qo[Vk=sv(Q9*s.qm-Hh*rv(Q9-.075*bi[Vk-y7*(r3+zy*.55*abs(i-j)/N);}js(H2);s.U7;xn.U7;jh(s);k4(s)Xi Q6 vz=32,wj=5;T Xf Y ww=.29,tk=1.3;Ka hq(W0,RNG&r,Vb qa U8=Vq(N)X xt&&Vq(3)Jw)u=uf[Vq(xt)]Z v=ph[u][Vq(32)]X5;if(Vq(3)Jw&&nr[u]){v=u;u=mt[v][Vq(V nr[v],5))]Qs b=Qc+1,c=X3 X b+2>c)Wi l=V b,1+Vq(wj)),q=V N-c,1+Vq(wj)Jv Vq(2))l=zl[u]X Vq(2))q=zf[v]Z a=b-l,d=c+q;if(a<0||d>N)Wi fd=E{b+1,Qb-4,U6-5}),fe=V{c-1,Wd+6,U4+5}Jv fe<fd)W ll qG=Wn,qB=Yi[d]Ww[c],qK=Wo,qJ=Ym[d]W4[c]Z X8[d-1],i=a?Hm-Kk,j=d==N?N:I[d],f=I[b],t=Kd-1];D jg=qd[i][f]+qd[t][j]+qd[Vk;D sub=Vg[i]+Vg[u]+Vg[t]+Vg[y]C ui=tk/zx;Y qj=0;td::fy ps;R h=fd;h<=fe;h Q5 k=I[h-1],z=I[h];D A=jg+qd[k][x]+qd[y][z],B0=sub+Vg[k];qw m;Jn=b;m.j=c;X4=d-1;m.v7=S(A&Yw-S(B0&Yw;Qw=S(A Wb-S(B0 Wb;Ub=(Yi[h]Ww[b])*qK-(Ym[h]W4[b])*qG+(Ym[c]W4[h])*qB-(Yi[c]Ww[h])*qJ;Y kd=vv[Hn&4095]*ui;Y rb=m.v7*Wf-Qw*2.e-6-Ub*Kf+kd;if(rb+qa*w.z8(m)<=qj)O qw p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;M no=[]Vm{W}Z x8=Hr,p,w.z8(p),no)X x8==w.qx Wc zs=Hr,p2,w.z8(p2),no)X zs==w.qx Ur q4=Qg,1,qf)+kd-qa*(x8+zs)X q4<=qj||!qk(s,p)||!qk(s,p2))O qj=q4;ps={m,h,x8+zs,q4,q4}B!
ps.hp)W td::b7(s,w,ps)X!w.q3)Uz Yd}Zy Drift{X1 hr[32]Q;S at=Wr tl=-1;Y pw(Z6,S n,Y f0,S jq,Y vf,Y je P v0=0,xr=at++%n;Y2 U8=Vh,v=Xy(i+1);v0+=hr[xr][u]!=v;hr[xr][u]=v B at<=n)U 1.;Y v1=(v0+.05*N)/(jq+.05*N)C bn=(N*(1.-exp(-vf*8192*n*.46/N))+.05*N)/(f0+.05*N)C rel=Xt v1/bn,.35,2.5)X tl<0)tl=rel;tl+=.17*(rel-tl)U0 pow(tl,je);}}tn;Zy Purse{Y c Q,p Q,g4 Q,bb Q;Zz x7(){Xx(v9,N,g4);Xx(vm,N,bb);Xx(v9,N,c);Xx(vm,N,p)Wx tq(){Xx(g4,N,v9);Xx(bb,N,vm)Wx n9(Z6 U9 xu=.05;Y uk=.92;Y kj=.1;R i=1;i<N;i++U8=Qh,v=Vh;D q=qd[Vk C cb=(q&Yw*Xn-(q Xs;Y cw=cb-c[u]-p[v]C d=xu*Xt cw,-zy,zy)C r=.5;c[u]+=r*d+kj*xu*(g4[u]-c[u]);p[v]+=(1.-r)*d+kj*xu*(bb[v]-p[v])Jx y=0;Y2){v9[i]=g4[i]+uk*(c[i]-g4 Qd+y*.5;vm[i]=bb[i]+uk*(p[i]-bb Qd+y*.5;}}}vg;Zy ht{Y vh=-0.9926;Yh cd(Vo,Y rb,Y z9,Y qz,Vb yp,Yh hu,H qb&w,Y qa J rb+z9<yp-1.78*zy)W M x9=Kw=qd[x][y]Kx)/zy;};Yb=Uj;Y d0=x9(a-1,b),d1=x9(b-1,c),d2=x9(c-1,a)C h=E{d0,d1,d2}),g=d0+d1+d2-h-V{d0,d1,d2})C q=(rb+z9)/zy;Y xd=(0.37025)*(1.)+(0.1487)*(qz)+(1.2146)*(1./(zx*zy))+(0.09235)*(Jj z9/zy))+(0.4611)*(V 2.,q))+(0.2091)*(h)+(-0.895)*(g)+(-0.2493)*(Xt Ub*Kf/zy,-1.,1.))+(-0.46725)*Q3(qz>=jo))J9 wr=Kw=Vg[x]Kx)/zy;}C p0=wr(a-1,a),p1=wr(b-1,b),p2=wr(c-1,c);xd+=(1.4348)*(E{p0,p1,p2}));xd-=(0.273175)+.9926;Yh ts=xd>=vh;vh=Xt vh+.0022*(ts-(.72*(.45+qz))*hu),-6.,2.)U0 ts;}}f4;Xb wx=.5;Xc ce(Ye,Wa,Y q2,Y yo=Un,Y mu0=Hf U9 iq=wx>0||yo<.5?s.qm:1/ky;if(yo>.5&&N>=50)jl(iq);vg.x7();zz.xy()C vi=.12;X2 g5=0.11,tt=1,tu=0.982,CH=0.059,hv=.058;Yp ym=1,kh=4,ug=6;X2 cg=1.82,wy=.35,hw=0.747;gf=2;gg=.6;Y qq=1./ky;jb=29000/(qq*100+Hh);Ud){xc[i]Yu Z0++j)k9[Vs=S(jb*(qq*sv(K3-Hh*rv(K3));}jb*=qv;X2 g6=0.874,mo=1.4,rho=.27,ch=.05;Y tl=-1;S uv Q;Y2)uv[Vh]=Xy(i+1)Z tv=8;Yp g7=256;bo=1.18;vw=1;gk=7;bp=5;if(N>=50)for(Y&d:y4 U9 u=(Vp(1048576)+.5)/1048576.;d=-log(-log(u));}y5=.82;mv=.34;mw=.7;zy=Qx,iq);pl=12;un=1.63;br=30;mz=5;jo=.039;X2 cl=0.76,g8=1,f5=1.5;Yp w9=8;y6=.30;vb=3;X2 g9=2.52;ng=mz;if(ng&&N>=50)zq()C qp=0;X2 hx=g9*1.875,db=.018;Yp ea=7;um=4;pk=6;ml=4;mm=r4;Z8<4096;Xv vv[i]=-log((i+.5)/4096.);c4=13;pd=4;mi=2;r4=6;mj=6;c5=1.5;yw=.06;c7=.05 Jy tw=N>=20,qy=yo>0.5;if(qy){X6=qh.qg=0 Y3(zf,N,1)Y3(zl,N,1)Jx zh=zy;Y T0=tw?zh*(qy?0.38:0.135):yo*k5(s,ze,1)C hy=tw?zh*0.055:T0*1e-4;Y zx=Un/T0,hz=Hf;long zo=Wr q1=Z4 X yo>.5)q1-=wx/(1-wx)*(q2-q1)C cm=Un/E 1e-9,q2-q1);Uz long z2=0,q7=0;qb x6;qc eb;Y tx=Yk;S ec=0 Zg H M&jd:z6)ec+=S(jd Y7);H D qe=N<50?0u:(4*ec<N?6:13);Yp fq=15-ym;if(qe)mh(qe),s.U7;I.reserve(N+16);Yh ke=W8&&U3<=qP;if(ke){fill_n(x6.zj,N,4);x6.xy(s);x6.z5=Hg;W3 if(Qb||Wd!=Ua)x6.z5=Zo}Y py=Un;S zr=0;X2 ed=(W8)?ju(s):Hf;Y qa=Hf,qf=Un;M jz=[&](){ke=Zo if(!Wm)U;M p=v6(I)X zi(p)&&xx(p)<=qP)s.xy(p);Yv s=xn;Wm=0;Uz}Z pz=0,h0=0,ee=Wr v2=.625;Y wk=.385;Xf Y h2=.92,ty=1.1,tz=.28;Q6 f6=15;RNG cn(ze.s^0xd6b88aa9476ULL);T td f7;RNG t1(ze.s^0xabb195c18ULL)Zg;;q7++J(q7&255)Jw U9 t=Z4;ni=1+vb+S(q7>>10)Jc*cm;qp=qz;pl=qz<.44?12:12;tv=qz<.42?10:11;mi=3+(qz<.45?-1:1)*1;if(ke&&qz>=wk&&qz<.956&&!(q7&16383)){wk+=.25;vi=qz;vg.tq();n7(s,x6,qe);zv.xr();vg.x7();tx=-1e20;M t2=[](M jd P j9 Q Y3(j9,N,-1);Y2)if(jd[i]>=0)j9[jd[i]]=i;Xx(j9,N,jd);};t2(uv)Ue<V f6,tn.at)V0 t2(tn.hr[k])B ke&&qz>=vi){vi=qz+.052;if(qz>=.12&&qz<.959)zz.jm(s,qz);Yv zz.zg=0. B ke&&qz>=ww&&!(q7&(vz-1)))Jm<E 1,256/vz);j++)z2+=hq(s,x6,ze,zx,Wl)X ke&&f7.ym&&qz>=f7.q1&&qz<.982&&!(q7&(f7.gz-1))&&f7.g1(s,x6,t1,zx,Wl))++z2;if(W8&&qz>=.08
+xo.wv*.15)xo.jm(s)X W8&&!(q7&16383))vp.pw(s,qz)X W8 J!fg.n&&qz>=fg.qr){vg.tq();jl(s.qm);js(H2);vg.x7();}fg.d7(s,qz)B W8&&qz>=v2&&qz<.975&&!W1){v2+=.085;qc b=xn;Y f=k6;fg.us(b,q2,E 0,fg.n-960)Jv k6>f+Q1&&k6-s.qD()+qa*Wm>(qf-1)*(xn.q5-U3)*qv){s=xn;s.U7 X ke){Wm=0;x6.xy(s);}Q8 N>=20&&(q7&16383)Jw J!q7||(q7&Xm==0)jh(s);k4(s)B qe J qz>=.03 J!(q7&4095))vg.n9(s)B K4)j7(s,ze)X qy&&(q7&4095)Jw U9 f=s.qD()-qa*Wm;if(f>tx){eb=s;tx=f B(q7&(zv.x0?32767:Xm)Jw J zv.x0&&X6==16 J!(pz%8))qh.qg=12+ee++%4;Xu!(pz%2))qh.qg=6+h0++%6;Yv qh.qg=pz/2%6;}pz++;qh.d7(eb,tx);zv.xr();tx=Yk;Q8(q7&511)Jw U8=U2 q7>>8)%N);me(s,u);me(s,(u+1)%N);ul(s,u);ul(s,(u+1)%N);mg(u,qe);mg((u+1)%N,qe)B qy)qf=Un+wy*ed*E Hf,Un-qz/hw);Xu mu0>Hf)qf=Un+mu0*E Hf,Un-1.2*qz)B ke U9 u=qz/tu;if(u>=Un)jz();Yv{if(q7&&!Wm)++zr;if(q7&&K4){py=Xt py*exp(.10*(CH*.18-zr/32.0)),.04,4.0);zr=0 X!x6.z5&&(q7 X5)Jw)x6.nb(s);}qa=zh*.075*.25*py*pow(2.0/.075,u*u);Q8 tw&&q7&&K4 U9 h3=(z2-zo)/8192.0;Y ef=qe&&qy?hv:0.01;Y vf=cg*(qe?1.2:Un)*(qy?0.019:0.003)*pow(ef,qz*(1+g5*(1-qz))*tt)Z p3=0;Y2 P&h=uv[Vh],v=Xy(i+1);p3+=h!=v;h=v Jx f0=N*(1-exp(-mo*vf*8192/N))C v1=p3/(f0+.02)X W8){v1*=vp.ut;if(qz>=tz)v1*=ty*tn.pw(s,f6,f0,p3,vf,h2)B tl<0)tl=v1;tl+=(v1-tl)*rho;Y xu=Xt-ch*log(.025+g6*tl+(1-g6)*h3/(vf+1e-6)),-.06,.06);hz=Xt hz+xu,-1.8,Un);zo=z2;}zx=Un/(T0*pow(hy/T0,qz)*exp(hz));}ka=un/zx;qw m;Y zn=-1;if(qe&&q7%g7==0 J!ms(We,zx,qf,ke?qa:0,zn))O}Xu qe&&(ze.s>>60)<(D)ym J!((ze.s&7)?gh(We,kh,ug):rx(We,kh,ug)))O}Xu qe&&U2 ze.s>>60))<ym+fq J Vm(ze.s>>48&15)<tv J!fan(We,zx,Wl*V 10,Wm),zn))O}Xu!gc(We))O}Xu!pe(We,qe)Ur d=Qg,1,qf)X ke){d+=zz.jg(Xr Z vo=x6.z8(m)C z9=Jd;M t3=[&]Q3 yp J Vz||qp<db)U;Y uw=z9*(g9+qp*qp*hx)X qp>=jo+.01&&d+uw<=yp&&U2 ze.s>>34)&15)<w9 J d+uw+f5*zy<=yp&&d+z9+1.78*zy<=yp)U;M x9=[&]Yj{if(a<0||b>=N)U 0.;S X8[b];Zj e=qd[x][y]U0 Wt-(e&Yw*Xn+(e Xs;}C cu=E{x9(X9-1,V8),x9(X4,X9),x9(V8-1,Uj)});uw=g8*uw+cl*cu B f4.cd(s,m,d,z9,qp,zx,qf,yp,d+uw>yp,x6,qa)&&qk(Xr){za=qp>=jo?pl:0;if(xf(s,x6,m,d+z9,Wl,za)){yd.kb(s);++z2 X!Wm)Uz}}}X d+z9+qa*vo<=0){t3(0);O}M x5=Yx x){U d+z9<=qa*x;}Z q4=x6.jf(s,m,vo,x5)X q4==qb::qx||x5(q4)J!Vz&&qp>=db P z0=I[X9],z1=I[V8]Z pay=x6.z5?0:x6.qo[X9]*x6.qt(z0,X9+Uj-V8)+x6.qo[V8]*x6.qt(z1,X9);t3(qa*(pay-vo));}O}if(yd.bt(s,m,d+z9-qa*q4))O if(!(Vz==2?uh(Xr:Vz?xz(Xr:qk(Xr)J!Vz&&S(ze.s>>50&15)<ea&&r5(s,m,x6,z9,Wl,ze)){z2++X!Wm)Uz}O}if(!Vz){Yh eg=Zo if(qp>=jo&&qp<=.953&&d<qa*q4){za=pl;eg=xf(s,x6,m,qa*q4,Wl,za)B!eg)ya(s,x6,m,q4)Wy{zu(Xr;x6.jm(s,m,q4);}yd.kb(s)Wy{if(d<0&&d+(Jd)<=0)J3;}z2++X!Wm&&(d>0||ke||qf!=Un)&&U3<=qP)Uz}vg.tq();jz();Uz xt=0 Xi uint16_t ux Q4;Xd j2=0;Q2 dd Yj{if(a<0||b<0||a>=N||b>=N||!j2)U Hf;U V Un,Y(ux[a][b])/j2);}LX Xc t4(Ye,Y q2){Yg>v3(N),uy(N);Yh j3=Hg;Vf j3&&Z4<q2){j3=Zo Qj<N&&Z4<q2;a++)R j4=1;j4<=4;j4++)R h4=0;h4<2;h4++)R d=1;d<N;d++){qw m;Vz=0;if(h4==0){Jn=a+j4;X4=V8+d-1 Wy{V8=a;X4=a+j4-1;X9=a-d B X9<0||X4>=N||V8>X4)Y0 xl(Xr X Qg,1)>Q1&&xm(Xr){zu(Xr;j3=Hg;Q8 Z4>=q2)Y0 Ud P fs=N,lp=-1;R v:z6[Vh])fs=V fs,X3)F u:ji[Vh])lp=E lp,Qc);v3[i]=fs;uy[i]=lp;}Qj+2<N&&Z4<q2;++a P x=Hm],h5=V{Ua,hi[x],v3[a]-1})F c=a+2;c<=h5;++c P y=Kd]X lo[y]>a||uy[c]>=a)O qw m{};Vz=1;Jn=-1;X4=c;vs(Xr X Qg,1)>Q1&&jr(Xr){zu(Xr;j3=Hg;Y0}}}}Uz}Xc fh(qc&xg,Ut&vr){qc xh;xh.xy(vr);Yh t5=xg.q5>qP?xh.q5<xg.q5:xh.q5<=qP&&xh.qD()>xg.qD()+Q1;if(t5&&zi(vr)){xg=std::move(xh);qs(xg);}}HX AI VF h6(Uu s){VF a[4];Z8<4;Xv a[i]=Yf(s[2*i],s[Jb{0,8,1,
9,4,12,5,13})+Yf(s[2*i],s[Jb{2,10,3,11,6,14,7,15});Z8<2;Xv a[i]=Yf(a[2*i],a[Jb{0,1,8,9,4,5,12,13})+Yf(a[2*i],a[Jb{2,3,10,11,6,7,14,15})U0 Yf(a[0],a[1],VI{0,1,2,3,8,9,10,11})+Yf(a[0],a[1],VI{4,5,6,7,12,13,14,15});}AI Zz f8(L*o,Xe*t,Yp*ix,S n){Z8<n;i+=8)*Yl(o+i)=(VF)qu(t,*(Wj*)(ix+i));}AI VF h7(VF x){x=x>80.f?VF{}+80.f:x;x=x<-80.f?VF{}-80.f:x;VF t=x*1.44269504f;VI n=Yq(t+200.5f,VI)-200;VF r=(t-Yq(n,VF))*.693147181f;U(VF)((n+127)<<23)*(1+r*(1+r*(.5f+r*(.1666667f+r*(.0416667f+r*.0083333f)))));}AI VF h8(VF x){VI i=Wz x;VF m=(VF)((i&0x7fffff)|0x3f800000),t=(m-1)/(m+1),q=t*t;U Yq((i>>23)-127,VF)*.693147181f+2*t*(1+q*(.33333333f+q*(.2f+q*.142857f)));}AI L hs(VF s){U s[0]+s[1]+s[2]+s[3]+s[4]+s[5]+s[6]+s[7];}AI L hm(VF s){L x=s[0]F i=1;i<8;Xv x=E x,s[i])U0 x;}Zy xs{L eh=50;T Q6 qH=511;W9 qS Xj Xj,qF Xj Xj,vj Xj,es Xj,el Xj,fi Xj,qQ[512*K0;L*al,*be,*g,*z3,*tm;Uv df;S KS=0,K=0;Yr)S ra Xj,ca Xj;Y t6 Q,ei Q,xv=10,kc=1,zt Q,rc Q,qN[Hk,qJ[Hk,mu=1,cp=0,t0=Ji ej=0,qg Q,k0=-1;Yg>in[Hk,kl[Hk;Zy h9{S a,b;Uv f,h;};Zl<h9>pr;Uv ek,em;S t7[Hk;Zz t8(Yp*p){qN[0]Yu Z5 qN[X7=qN[k]+qR[Uk];qJ[N]=0;Yn=N;k--;)qJ[k]=qJ[X7+xw[Uk]Wx f9(Y b){xv=b;Us(qS,0,Y1 qS);Xe c=xv*.01,d=-Hh*xv/kc;Y2){W9 x Xj F j=0;j<512;j++)x[j]=-80;R Zq x[j]=c*K8)-b;R Z0 j+=8)*Yl(qS[i]+j)=h7(*Yl(x+j))F j=N;j<512;j++)qS[Vs=0;qS[i][i]=0;}Z8<512;Xv Jm<512;j++)qF[j][i]=qS[Vs;nh=0 Wx ba(Y qm U9 u=100*qm;R Zq t6[j]*=kc/u;kc=u Wx q1(Y qm){kc=100*qm;Qf<=N V0 in[k]V7,kl[k]V7 U1 in[Qe].Z2 j),kl[Jl+1].Z2 j);Yg>fr;K Yu Z5{V1)fr.Z2 Zt)F Ul J fr.Xh)Zt=K++;Yv Zt=fr.back(),fr.pop_back();}}K=(K+7)/8*8;KS=K%256?K:K+8;Zm z=Zm(Wk*(N+1);df.Xo 5*z+16,0);L*p=df.Vd;p+=(-Wv)p/4)&7;al=p;be=al+z;g=be+z;z3=g+z;tm=z3+z;t7[0]Yu Zq t7[j+1]=t7[j]+(Jl-Qe+8)/8*8;ek.Xo t7[N]+8,0);em=ek;pr.clear(Vw a++)R b:z6[a])if(hi[a]>=lo[b])pr.Z2{a,b,Uv((hi[a]-lo[a]+8)/8*8,1),Uv((hi[b]-lo[b]+8)/8*8,1)})Y3(t6,N,0.)Y3(zt,N,1.);k0=-1;}L at(Jg,S j)Q7 al[k*KS+Ug*be[k*KS+Ug Wx en(){X2 u=mu*qv/kc;Xb pt[508],pq[508];pt[0]=pq[0]Yu Z5 pt[X7=pt[k]+qN[k],pq[X7=pq[k]+qJ[X7;fill(em.Zv,em.V5,0.f)J9 jg=Yx j,H Uv&v){L*x=&em[t7[j]]V4 Zp<v Y7;i Jz a;Zw&a,&v[i],Kg a=h8(a);VF b;Zw&b,x+i,Kg b+=a;Zw x+i,&b,Kg}}Zg M&e:pr)jg(e.a,e.f),jg(e.b,e.h)U1{S l=Qe,h=Jl+1;rc[j]=u*(Ja*(pt[h]-pt[l])+qR[j]*(pq[h]-pq[l]))/(h-l);ei[j]=t6[j];Xe*x=&em[t7[j]];L*y=tm+Zt;Yn=l;k<h V0 y[k*KS]=x[k-l];}W9 a0 Xj,a1 Xj,a2 Xj Y3(a0,512,-1e30f)Y3(a1,512,0.f)Y3(a2,512,0.f);cp Yu Z5{V1)a0[Ug=-1e30f,a1[Ug=a2[Zt]Yu Ul)if(Kl>1e-3)a0[Ug=xv*(rc[j]+t6[j]),a1[Ug=xv*u*Ja,a2[Ug=xv*u*qR[j]X k<=k0)O Xe t=qN[k],q=qJ[X7;VF x=VF{}-1e30f,*b=Yl(z3+Ux*m=Yl(tm+k*Wk;Jr w=(Yl a0)[i]-(Yl a1)[i]*t-(Yl a2)[i]*q+m[i];b[i]=w;x=w>x?w:x;}L c=hm(x);cp+=c;Jr y=b[i]-c;b[i]=h7(y<-eh?VF{}-eh:y);}}}Zz jd(S r){f8(qQ+r*KS,qF[ra[r]],ca,K)Wx rd(S c){W9 t Xj;f8(t,qS[ca[c]],ra,K)F Vv++)qQ[r*KS+c]=t[r]Jx cq(X2*l,Y*gr){++ej;Y z=cp;Yp n=K/8,s0=E k0,0)F Z0 j Jz x;Jo x[i]=j+i<N?L(xv*(l[j+i]-ei[j+i])):0.f;*Yl(el+j)=h7(x);}Us(es,0,Y1 es)Y3(ra,512,qH)Y3(ca,512,qH)U1 if(Qe<=s0&&Jl>=s0)es[Ug=el[j],Kh=Ki=j;R Vv++)jd(r)F k=s0;k<N V0{VF*Hu*G=Yl(g+Ux*b=Yl(z3+Ux*e=Yl es,s{}X k>s0||k0<0 J k>s0)Ui:in[k])es[Ug=el[j];Xl)G[i]=b[i]*e[i]B k==s0){Xl)s+=Hp=k0<0?G[i]:(Yl vj)[i]Wy{V1)Hx+Zt*KS,0,K*4)F Ul)Kh=j,jd(Zt);Uu qK=Yl(al+(k-1)*KS)F Vv Jz v[8]={};Xe*m=qQ+r*KS;Xl,m Jz p=qK[i];v[0]+=*Yl m*p;v[1]+=V6+Jp[2]+=V6+2*Jp[3]+=V6+3*Jp[4]+=V6+4*Jp[5]+=V6+5*Jp[6]+=V6+6*Jp[7]+=V6+7*Wk*p;}s+=A[r/8]=h6(v)*G[r/8];}V1)K9)F Ul)Ki=j,rd(Zt);}L t=hs(s);z+=log(
t);t=1/t;Xl)Hp*=t;}R c=0;c<K;c++)be[(Ua)*KS+c]=ra[c]!=qH;Yn=Ua;k>s0;k--){Ui:in[k])K9)F j:kl[k])Ki=j,rd(Zt);W9 eo Xj;VF*A=Yl(be+(k-1)*Wk,*x=Yl(be+Ux*G=Yl(g+Ux*y=Yl eo,s{};Xl)y[i]=x[i]*G[i],Hp=VF{}F Vv Jz b=y[r/8]X hs(b)Jw)O VF c[8]F q=0;q<8;q++)c[q]=VF{}+b[q];Xe*m=qQ+r*KS;Xl,m+=8)Hp+=*Yl m*c[0]+V6+Wk*c[1]+V6+2*Wk*c[2]+V6+3*Wk*c[3]+V6+4*Wk*c[4]+V6+5*Wk*c[5]+V6+6*Wk*c[6]+V6+7*Wk*c[7];}Xl)s+=Hp;L t=1/hs(s);Xl)Hp*=t;Ui:in[k])Hx+Zt*KS,0,K*4)F j:kl[k])Kh=j,jd(Zt);}Us(fi,0,Y1 fi)U1 gr[j]=Kl>1e-3?-Kl:0,z-=xv*(Kl>1e-3?Kl*l[j]:0)F k=s0;k<=N;k++J k>s0)V1)gr[j]+=fi[Ug,fi[Ug=0;Jh==N)Y0 VF*Hu*b=Yl(be+Ux*v=Yl fi,s{};Xl)s+=Hp*b[i];L t=1/hs(s);Xl)b[i]*=t;Jh>k0)Xl)v[i]+=Hp*b[i];}U z/xv Xi Q6 qL=12;Y sH[qL]Q,yH[qL]Q,rH[qL]Z nh=Wr us(S t9,Y sa U9 gr Q,d Q,l2 Q,g2 Q,f=cq(t6,gr),cw=0;M ep=[&](X2*a,X2*b U9 s Yu Zq s+=a[j]*b[j]U0 s;}F it=0;;it++){cw Yu Zq cw+=fabs(gr[j]Jv cw<sa||it>=t9)Y0 Y aa[qL]Z m=V nh,qL);Xx(gr,N,d)F t=1;t<=m;t Q5 h=(nh-t)%qL;aa[h]=ep(sH[h],d)*rH[h]U1 d[j]-=aa[h]*yH[h][j]Jx c=.5/xv;if(m P h=(nh-1)%qL;c=1/(rH[h]*ep(yH[h],yH[h]));}R Zq d[j]*=c;R t=m;t;t--P h=(nh-t)%qL;Y b=ep(yH[h],d)*rH[h]U1 d[j]+=(aa[h]-b)*sH[h][j]Jx gd=ep(gr,d),mx Yu Zq mx=E mx,fabs(d[j])Jv gd<=0 J!nh)Y0 nh=0;O}Y st=Jj 10/xv/mx),f2=Ji tr=0 Zg;tr<8;tr++,st*=.35){R Zq l2[j]=t6[j]-st*d[j];f2=cq(l2,g2)X f2<=f-1e-4*st*gd+1e-6*fabs(f))Y0}if(tr==8 J!nh)Y0 nh=0;O}S h=nh%qL;R Zq sH[h][j]=l2[j]-t6[j],yH[h][j]=g2[j]-gr[j]C sy=ep(sH[h],yH[h]Jv sy>Q1)rH[h]=1/sy,nh++;Xx(l2,N,t6);Xx(g2,N,gr);f=f2;}cq(t6,gr)U0 cw Wx fa(L kj){T L c[K0,d[K0 U1{L*x=&ek[t7[j]];Xe*a=al+Zt,*b=be+Zt;Yn=Qe;k<=Jl V0 x[k-Qe]=k>k0?a[k*KS]*b[k*KS]:0;}Ho&e:pr){Yp a=e.a,b=e.b;if(zt[b]<=1e-3)O Yp la=lo[a],lb=lo[b],ha=hi[a],hb=hi[b];Xe da=1-zt[a]X zt[a]<=1e-3){fill(e.h.Zv,e.h.V5,1.f);O}L t=0,u=0,q=da,v=da;Xe*ma=&ek[t7[a]],*mb=&ek[t7[b]]Ue<=hb-lb V0 t+=c[k]=mb[k]/e.h[k]Ue<=ha-la V0 q+=d[k]=ma[k]/e.f[k];Xe ti=t>1e-9f?1/t:0,qi=q>1e-9f?1/q:0;Yn=E ha,hb);k>=la;k--J k<=ha){L&f=e.f[k-la];f+=((ti>0?E 1e-4f,u*ti):1.f)-f)*kj B k>=lb&&k<=hb)u+=c[k-lb];}Yn=V la,lb);k<=hb;k++J k>=lb){L&f=e.h[k-lb];f+=((qi>0?E 1e-4f,v*qi):1.f)-f)*kj B k>=la&&k<=ha)v+=d[k-la];}}}Zz yq(Y kj){Xb o Q,p Q;W9 a1 Xj={},a2 Xj={}F Z5{V1)a1[Ug=a2[Zt]Yu Ul)a1[Ug=Ja,a2[Ug=qR[j];o[k]=Uk=0;Jh<=k0)O VF x{},y{},*Hu*qP=Yl(be+k*Wk;Jr w=Hp*qP[i];x+=w*(Yl a1)[i];y+=w*(Yl a2)[i];}Uk=hs(x);o[k]=hs(y)Jx t=k0<0?0:t0;Yn=k0+1;k<=N V0{qN[k]+=(t-qN[k])*kj;Jh<N)t+=o[k];}t=0;Yn=Ua;k>k0;k--){t+=Uk;qJ[k]+=(t-qJ[k])*kj;}}Y dh(S qB,S t9,Y sa,L kj U9 e Yu r=0;r<=qB;r++){en();e=us(t9,sa)X r<qB)fa(kj),yq(.8);}U e;}Hl sb{Km>Zy St{Zn b[WN];L v,cx,qf;S zo;};T Xf L NO=-1e30f;W9 nt Xj,Oc Xj,BT[64][256],LS[513*K0 Z LK=0;D Wq P8[256][8];Xe*LP[513];Uv dj;L mb[513];Zl<Zl<D>>uv;Uv cs,z3;Zl<D>ci,er,hk;Uv sk,p4;Zl<array<L,1>>dum;Y occ=.8;L eps=1e-4,wbe=1,et=1;ll bc=0,eu=0,se=0,ew=0,re=Wr qj=-1,dk=0;Yg>dm,jc;Y vk=-1;Y jt=0,rs=0,rw=1e-9;S xp=80,RR=1,RS=5;Y RQ=0;Zl<Wq>bh;Y RT=3,ke=.3,kj=.6;Uv ex,rg;W9 L1 Xj Xj,L2 Xj Xj;Zz xy(){ftz()F m=0;m<256;m Q5 n=0;Jo if(m>>i&1)P8[m][n++]=i Zg;n<8;)P8[m][n++]=0;}}Zz v4(H xs&G,S xe){Yp KS=G.KS;ex.Xa(Zm(Wk*(N+2)+8);rg.Xa(ex Y7);T L y[K0,z[K0 U1{S l=E Qe,xe-1),h=Jl+1;if(l>=h)O L s=Ji n=0;Yn=h;k>l;k--J k<h)s+=G.at(k,j);L q=V 1.f,E 0.f,s));y[n]=E q,eps);z[n++]=E 1-q,eps);}Z8<n;i Jz a;Zw&a,y+i,K7 y+i,&a,Kg Zw&a,z+i,K7 z+i,&a,Kg}Xl)ex[(h-i)*KS+G.Ug=y[i],rg[(h-i)*KS+G.Ug=z[i];}}Km>OX Zz ne(xs&G
,S qS){Yp K=G.K,n8=K/8,n32=(n8+3)/4*4;LK=G.KS;Ky.mu;uv.Xo N,{}Jv qS>9999){Ho*v:{&cs,&sk,&p4}Kn(10*qS)Zg M*v:{&ci,&hk}Kn(10*qS);}v4(G,0);{Xe c=G.xv*.01,d=-Hh*G.xv/G.kc;Y2)R Zq L2[j][i]=L1[Vs=c*K8)-L(G.xv)Xi Zl<Qa>>xq,nx;if(qS>9999)Ho*v:{&xq,&nx}Kn(5*qS);xq.Xo 1,Qa>{});L qf Yu Zq qf+=Ja;xq[0].qf=qf;xq[0].zo=K;Yr)S ag[K0,ca[K0 Y3(ag,520,Kj)Y3(ca,520,Kj)C x9=.2,q6=30;L ey=0;Z8<512;Xv L1[Kj][i]=L2[Kj][i]=0 Y3(LS+K*LK,K,0.f)C t0=jt>0?Z4:0,dn=0;ll dq=bc;bh.Xo N+1,0)X xp)Yn=0,l=N;k+2<N V0 if(RQ>0?(Ua-k<=RQ*l&&l-(Ua-k)>=5)||l-(Ua-k)>=xp:(Vj)%xp==0)bh[k]=1,l=Ua-k;T Zn pm Xj[WN];Zn qL[WN];Yh pc Xj;Zy MQ{L sc;D id;};Zl<MQ>mq;R Z5{Ui:G.kl[k])if(ag[G.Ug==j)ag[G.Hy r=G.Zt;ag[r]=j;W9 t Xj;f8(t,L2[j],ca,K)F c=0;c<K;c++)LS[c*LK+r]=t[c];}R Xg)qL[w]Yu j:G.kl[X7)qL[G.Zt>>6]|=1ull<<(G.Zt&63);Xe Ts=G.qN[X7;H Zm n=xq Y7;L fb=0;{S c=0 Qk<n;q+=1+n/64)fb+=xq[q].qf,c++;fb/=c B jt>0&&k>40&&!(k&7)&&bc>dq U9 now=Z4,wt=(now-t0-dn)/(bc-dq),x8=jt-now;R i=k;i<N;Xv if(bh[i])x8-=rs/rw*(N-i-1);qS=V 45000.,E 3000.,x8/(N-k)/E wt,1e-9)));}L ez=0,bd=0,dl Xj;Xe*be=G.be+k*G.KS,*Kz F Vv Q5 j=ag[r];pc[r]=Zo if(j==Kj){nt[r]=NO;Oc[r]=dl[r]=0;O}L w=ly[r]-et*L(G.xv*(G.t6[j]+G.rc[j]));dl[r]=ln[r]-w;ez+=w;Oc[r]=cc*qR[j];bd=E bd,Oc[r]);nt[r]=wbe*(be[r]>0?log(be[r]+1e-30f):-69.f)+dl[r]-cc*(Ja*Ts-L(qR[j])*Ja+qR[j]*fb)F Xg)pm[r][w]Yu p:ji[j])if(hi[p]>=k J lo[p]<k)pm[r][G.qg[p]>>6]|=1ull<<(G.qg[p]&63),pc[r]=Hg;Yv nt[r]=NO;}}R g=0;g<n32;g++){L*t=BT[g];t[0]Yu m=1;m<256;m Q5 l=Uo(m);t[m]=t[m&(m-1)]+(g*8+l<K?dl[g*8+l]:0);}}z3.Xa(n)Y3(mb,K+1,NO);mq V7;eu+=n Qk<n;q++){Kr[q];H D Wq*y=(H D Wq*)s.b;L Kt,d Yu g=0;g<n32;g+=4)a+=BT[g][y[g]],b+=BT[g+1][y[g+1]],c+=BT[g+2][y[g+2]],d+=BT[g+3][y[g+3]];L x=s.v+ez+((a+b)+(c+d))-cc*(s.cx-Ts)*s.qf,dp=fb-s.qf;Zn m Yu Xg)m|=qL[Js __builtin_expect(m!=0,0)P d9=0,r Yu Xg){Zn z=qL[Js z)d9+=__builtin_popcountll(z),r=w*64+V2(z);}z3[q]=NO;if(d9==1)mq.Z2{x+nt[r]+LS[s.zo*LK+r]+dp*Oc[r],D(q<<9|r)});O}z3[q]=x;x+=E 0.f,dp*bd)X x>mb[s.zo])mb[s.zo]=x;}L J8=NO,mk[513]F c=0;c<=K;c++J mb[c]<=NO)O VF x=VF{}+NO;He*nz=(Uu)nt;Hz+nz[i];x=y>x?y:x;}mk[c]=hm(x);J8=E J8,mb[c]+mk[c]);}Ho&x:mq)J8=E J8,x.sc);X2 zt=qS/(1-x9);Zm xu=max<Zm>(1,n/min<Zm>(2000,max<Zm>(200,qS/16)));L f6=-1e20f;if(J8<=-1e25f){qj=-1;U;}M fc=[&]Wv q,L th,L*os,D*oi)AL{Kr[q];Xe bs=z3[q],dp=fb-s.qf,tp=bs+E 0.f,dp*bd);Xe*p=LP[s.zo]Z o=0 Zg;tp+p[0]>th;p+=24){VF sc=bs+*(Uu)p+dp*((Uu)p)[1];VI sl=((Wj*)p)[2],wd,ix=sl>>5;if(WN<=4){VI bb=*(H VX*)s.b;wd=Yf(bb,ix)Wy Jo wd[i]=((Yp*)s.b)[ix[i]]Z m=m4(Wz(sc>th))&~m4(wd<<(31-(sl&31)));VB pb;Zw&pb,P8[m],8);VI pv=Yq(pb,VI);VF a=Yf(sc,pv);VI b=Yf(sl|S(q<<9),pv);Zw os+o,&a,Kg Zw oi+o,&b,Kg o+=__builtin_popcount(m);}U o;}F att=0;;att++,q6*=2){Xe wl=n*20<zt||att>4?-1e20f:J8-q6;dj.Xa(Zm(K+1)*(K+16)*3+64);L*lp=dj.Vd;lp+=(-Wv)lp/4)&7;R c=0;c<=K;c++){LP[c]=lp;if(mb[c]>NO){Xe w5=wl-mb[c];Zy E2{L k;S r;}e[K0 Z m=0;He*nz=(Uu)nt;if(mk[c]>w5)Hz+nz[i]F z=m4(Wz(y>E w5,-1e25f)));z;z&=z-1 P r=Uo(z);e[m++]={y[r],i*8+r};Q8 m>24)sort(e,e+m,[](H E2&a,H E2&b){U a.k>b.k;});Yv R a=1;a<m;a++){E2 x=e[a]Z b=a Zg;b&&e[b-1].k<x.k;b--)e[b]=e[b-1];e[b]=x;}Qj<m;a+=8,lp+=24)Jo{Yh u=a+i<m;lp[i]=u?e[a+i].k:NO;lp[8+i]=u?Oc[e[a+i].r]:0;((S*)lp)[16+i]=u?e[a+i].r:0;}}Jo lp[i]=NO,lp[8+i]=0,((S*)lp)[16+i]=0;lp+=24 B n*20<zt){q6=60;Y0}p4 V7;T L os[1024];T D oi[1024]V4 q=xu/2;q<n;q+=xu J z3[q]<=NO Wc m=fc(q,wl,os,oi);Z8<m;Xv p4.Z2 os Qd;}for(Zm q=xu/2;q<mq Y7;q+=xu)
if(mq[q].sc>wl)p4.Z2 mq[q].sc);Zm rk=zt/xu;if(p4 Y7>rk+1){Qm+rk,Vx;f6=p4[rk];q6=E 4.,1.3*(J8-f6)+1);Y0}if(wl<=-1e19f){q6=60;Y0}}H Zm sg=2*Zm(zt)+64*(K+16)+1024;if(cs Y7<sg)cs.Xa(sg),ci.Xa(sg);Zm nc=0;M yr=[&]Wv to){p4.Xo cs.Zv,cs.Zv+nc);Qm+to,Vx;f6=p4[to];Zm m=0 V4 c=0;c<nc;c++){cs[m]=cs[c];ci[m]=ci[c];m+=cs[c]>f6;}nc=m;}Qk<n;q++J z3[q]>NO)nc+=fc(q,f6,&cs[nc],&ci[nc]Jv J6);}Ho&x:mq)if(x.sc>f6){cs[nc]=x.sc;ci[nc++]=x.id;if(J6)B nc>1.25*zt+64)yr(zt);ew+=nc X!nc){qj=-1;U Qs lg=8;Vf(1u<<lg)<nc*2)lg++;er.Xo 1u<<lg,0);nx.Xa(nc);hk.Xa(nc);sk.Xa(nc);D m=0;Xe t7=ey;L mx=NO V4 c=0;c<nc;c++){H D id=ci[c],r=id&511;Kr[id>>9];Yp j=ag[r]X pc[r]){Zn z Yu Xg)z|=pm[r][Js z)O}Qa>&t=nx[m]F Xg)t.b[w]=(s.b[w]|(r>>6==D(w)?1ull<<(r&63):0))&~qL[w];T H Zn mu_[8]={0x9E3779B97F4A7C15ull,0xC2B2AE3D27D4EB4Full,0x165667B19E3779F9ull,Ju,0xA0761D6478BD642Full,0xE7037ED1A0B428DBull,0x8EBC6AF09C88C6E3ull,0x589965CC75374CC3ull};Zn h=r*0xFF51AFD7ED558CCDull;R Xg)h+=t.b[w]*mu_[w]^h>>29;h^=h>>32;h*=Ju;D x=h>>(64-lg),tg=h&255;Xe v=s.v+LS[s.zo*LK+r]-cc*Ja*s.cx-t7;S at=-1 Zg;er[x];x=(x+1)&((1u<<lg)-1)J(er[x]&255)!=tg)O D i=(er[x]>>8)-1;H Qa>&o=nx[i];Yh e=o.zo==S(r)F Xg)e&=o.b[w]==t.b[w]X e){at=i;Y0 Q8 at>=0){se++X v>nx[at].v)nx[at].v=v,sk[at]=cs[c],hk[at]=(id>>9)<<9|j,mx=E mx,v);O}t.v=v;t.cx=s.cx+qR[j];t.qf=s.qf-Ja;t.zo=r;hk[m]=(id>>9)<<9|j;sk[m]=cs[c];mx=E mx,v);er[x]=++m<<8|tg B!m){qj=-1;U;}x9=.7*x9+.3*V.75,1-Y(m)/nc)X m>1.1*qS+64){p4.Xo sk.Zv,sk.Zv+m);Qm+qS,Vx;L c=p4[qS];D o=0 Zg D Zp<m;Xv if(sk[i]>c)nx[o]=nx[i],hk[o++]=hk[i];m=o;}bc+=m;nx.Xa(m);uv[k].Xo hk.Zv,hk.Zv+m);ey=mx;xq.Uh(nx)F j:G.kl[k])if(ca[G.Ug==j)ca[G.Hy c=G.Zt;ca[c]=j;f8(LS+c*LK,L1[j],ag,K)B bh[k]U9 a=Z4;bg<WN>(G,k,xq);a=Z4-a;dn+=a;rs+=a;rw+=N-k-1;}}cr<WN>(xq);}Km>Zz bg(xs&G,Jg,Zl<Qa>>&xq){Yp K=G.K;Ky.mu,Ts=G.qN[X7;Xe*Kz,*be=G.be+k*G.KS;T L dl Xj Z e0 Xj Y3(e0,512,-1)U1 if(Qe<=k&&Jl>k)e0[G.Ug=j;R Vv++)dl[r]=e0[r]<0?0:ln[r]-ly[r]+et*L(G.xv*(G.t6[e0[r]]+G.rc[e0[r]]));Uv sc(xq Y7);L J8=NO Qk<xq Y7;q++Ke&s=xq[q];L x=s.v-cc*(s.cx-Ts)*s.qf+wbe*log(be[s.zo]+1e-30f)F e=K6=s.b[e];b;b&=b-1)x+=dl[e*64+V2(b)];sc[q]=x;J8=E J8,x)Jx rh=0;T L fi Xj;Us(fi,0,Y1 fi);Us(G.vj,0,Y1 G.vj);G.t0=0 Qk<xq Y7;q++U9 w=ke*(sc[q]-J8)X w<-12)O w=exp(w)J9&s=xq[q];rh+=w;G.vj[s.zo]+=w;G.t0+=w*s.cx;R e=K6=s.b[e];b;b&=b-1)fi[e*64+V2(b)]+=w;}R Vv++)G.vj[r]/=rh;G.t0/=rh Y3(G.zt,N,1.)U1 if(Jl<=k)G.Kl=0;Xu Qe<=k)G.Kl=E 0.,1-fi[G.Ug/rh);G.k0=k;G.nh=Wr dt=G.t0-G.qN[X7 F m=Vj;m<=N;m++)G.qN[m]+=dt*Y(N-m)/(N-k-1.);G.dh(RR,RS,RT,kj);v4(G,Vj);}Km>Zz cr(Zl<Qa>>&xq){Yg>id(xq Y7)V4 Zp<id Y7;Xv id[i]=i;S kp=min<S>(id Y7,60);X0(id.Zv,id.Zv+kp-1,id.V5,[&]Yj{U xq[a].v>xq[b].v;});qj=vk=-1;R q=0;q<kp;q++){Yg>r(N);D c=id[q]F k=N;k--;){D x=uv[k][c];r[k]=x&511;c=x>>9 Jx g=0,e=0,t=0,co=jj;R Z5{Jh)g+=sv(r[k-1],r[k]),e+=rv(r[k-1],r[k]);co+=t*xw[r[k]];t+=qR[r[k]]Jx f=(j5+g)/(j5+100.*(Ua))*100*exp(-co*qv-Hh*e)X f>vk)vk=f,jc=r,dk=g;if(co<=qP&&f>qj)qj=f,dm=r;}}Zz go(xs&G,S qS){G.K<=128?ne<2>(G,qS):G.K<=256?ne<4>(G,qS):ne<8>(G,qS);}};Xb KMX=.3;T xs gd;T sb bm;Ka e4(qc&xq,Y jt U9 si=wx;wx=0;Yg>p(N);Y2)p[i]=i;sort(p.Zv,p.V5,[](S a,S b P x=lo[a]+hi[a],y=lo[b]+hi[b]U0 x<y||(x==y&&a<b);});gd.q1(1/(j5+88.*(Ua))Jv gd.K>(gd.pr.Xh?KMX+.2:KMX)*N)W bm.xy();gd.t8(p.Vd)C J8=-1;Hs<6;z4++J z4){gd.t8(bm.jc.Vd);gd.k0=-1 Y3(gd.zt,N,1.);gd.ba(1/(j5+bm.dk));}gd.f9(20);gd.dh(z4?3:6,12,8,.6);bm.jt=z4?jt:0;R w=z4?30000:100;;w*=10){bm.go(gd
,w)X!bm.jc.Xh||w>3000)Y0}if(bm.jc.Xh)Y0 if(bm.qj>J8){J8=bm.qj;xq.xy(bm.dm);qs(xq)B(z4&&J8>0)||Z4>jt)Y0 if(bm.qj<0)gd.mu*=1.5;}bm.uv V7 X J8>0)wx=si;U J8>0;}LX T Yg>kf;S main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;X2 TL=atof(envs("ROUTE_TL","4.75"));RNG ze(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);fj();N Ws;L0=zb();qP=zb();Qv.Ko;qR.Ko;xw.Ko;ds.Ko;j5=0;Y2){Qv[i]=wz();qR[i]=zb();xw[i]=zb();ds[i]=zb();j5+=Qv[i];jj+=xw[i]*L0+qR[i]*ds[i];}SR.Xo(Zm)N*N,0)J7=V vq(),100000u)J7|=V vq(),1000u)<<17;S qQ Ws;z6.Xo N,{});ji.Xo N,{})F e=0;e<qQ;e++U8 Ws-1,v Ws-1;z6[u].Z2 v);ji[v].Z2 u);}lo.Ko;hi.Ko;Y2){lo[i]Ws-1;hi[i]Ws-1;}{Yg>xd(N),m5(N);kf.Ko;Y2)kf[i]=i;Jt{U jk(a)>jk(b);});Y2)xd[kf[i]]=V hi[kf[i]],E lo[kf[i]],i))*512+i;Jt{U xd[a]<xd[b];});Y2)m5[kf[i]]=i;M o=qR,p=xw;M l=lo,h=hi;M a=z6,b=ji;M q=SR;Y2 U8=kf[i];qR[i]=o[u];xw[i]=p[u];lo[i]=l[u];hi[i]=h[u];z6[i]=a[u];ji[i]=b[u]F&x:z6[i])x=m5[x]F&x:ji[i])x=m5[x]U1 SR[Wv)i*N+j]=q[Wv)u*N+kf[j]];}}qA=j5+100.0*(Ua);qv=Un/Q3)qP;j6();Y2)yt[i]={S(qR Qd,Qr}C wm Yu a=0;a<N;a++U9 m Yu b=0;b<N;b++)m=E m,sv(K1);wm+=m;}ky=E Un,j5+0.7*wm);c2=.15;u5();jl(Un/ky);zw();Yg>cy=kx([](S,Kp jk(v);}Jv cy.Xh||!zi(cy)){Zl<Wq>nd(N,0);cy V7;fk(nd,0,&cy)B!zi(cy))U 1;qc xq;xq.xy(cy);qs(xq)X N>=2 J N>=12&&!e4(xq,TL*.5))for(;xq.q5>qP&&Z4<TL*.9;){qc a=xq;uj(a,ze,V TL*.96,Z4+TL*.065)Jv a.q5<xq.q5)xq=a;}{S vl=0;Ud)vl+=hi[i]-lo[i];zv.x0=vl>.26*N*N&&qQ<2*N;Y ve=N>=150&&vl>.22*N*N&&qQ<3*N?.95:.95;ce(xq,ze,TL*(N<50?.962:ve),.7);xq=W1?xq:xn;if(N>=50&&!W1 U9 tm=Z4 X fg.n)fg.us(xq,V TL*.985,tm+TL*0.05));}}qc s=W1?xq:xn;t4(s,TL*0.994)X!W1&&Z4<TL){s=xn;t4(s,TL);}}Ut&kl=(!W1&&zi(xn.p)&&xx(xn.p)<=qP)?xn.p:xq.p;string eo;R Z5{eo+=to_string(kf[kl[xa?Ua-k:k]]+1);eo+=Vj<N?' ':'\n';}fputs(eo.c_str(),stdout)U0 0;}
