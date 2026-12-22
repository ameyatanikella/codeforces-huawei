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
AI VI qv(const void*p_,VI i_){return(VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},4);}AI VI f9(const void*p_,VI i_){return(VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},2)<<16>>16;}AI unsigned te(VI x_){return __builtin_ia32_movmskps256((VF)x_);}AI bool nm(VH x_){return __builtin_ia32_ptestz256((VL)x_,(VL)x_);}AI void ftz(){__builtin_ia32_ldmxcsr(0x9fc0);}
#else
AI VI qv(const void*p_,VI i_){VI r_;for(int l_=0;l_<8;l_++)r_[l_]=((const int*)p_)[i_[l_]];return r_;}AI VI f9(const void*p_,VI i_){VI r_;for(int l_=0;l_<8;l_++)r_[l_]=((const int16_t*)p_)[i_[l_]];return r_;}AI unsigned te(VI x_){unsigned r_=0;for(int l_=0;l_<8;l_++)r_|=unsigned(x_[l_]<0)<<l_;return r_;}AI bool nm(VH x_){VL y_=(VL)x_;return!(y_[0]|y_[1]|y_[2]|y_[3]);}AI void ftz(){}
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
#define C const
#define B static
#define M continue;
#define Zh ;for(
#define E float
#define Zj uint32_t
#define D unsigned
#define Zl vector
#define Zm size_t
#define Zn uint64_t
#define Zo false;
#define X ;if(
#define Zq i=0;i
#define Zr j=0;j<N;j++)
#define Q [505]
#define Zt qj[j]
#define F s.p
#define W auto
#define Zw memcpy(
#define Zx struct
#define Zy void
#define Zz begin()
#define Z0 inline
#define Z1 push_back(
#define Z2 j=0;j<N;
#define Z3 u=0;u<N;u++)
#define Z4 qc&s
#define Z5 elapsed()
#define O U Zo
#define Z7 Z k=0;k
#define Z8 Z Zq
#define J ){S
#define Ya C Z4,C qw&m
#define Yb Z4,C qw&m
#define Yc C Z4
#define Yd Z k
#define Ye U true;
#define Yf S a=m.a,b=m.b,c
#define Yg bool
#define Yh __builtin_shuffle
#define P ;Z
#define Yj s.PO
#define Yk s.q3
#define L ){if(
#define Ym -numeric_limits<Y>::infinity()
#define Yn (VF*)
#define Yo Zl<S
#define Yp s.PP
#define Yq else
#define Yr C S
#define Ys __builtin_convertvector
#define Yt alignas(32
#define Yu =0;Z
#define Yv break;
#define Yw 524287)
#define Yx while(IN[IP]>='0'&&IN[IP]<=
#define Yy a=m.a,b=m.b,c
#define Yz (S a,S b)
#define I min(
#define Y1 sizeof
#define Y2 ;fill_n
#define Y3 B Z0
#define T ;}if(
#define R ;S
#define V max(
#define Y7 .size()
#define Y8 [&](S
#define Y9 B constexpr
#define Xa }if(
#define Xb Z8<N;i++
#define Xc ;Z7<N;k++
#define Xd resize
#define Xe r.qh
#define Xf B Zy
#define Xg B Y
#define Xh B S
#define Xi C E
#define Xj w=0;w<WN;w++
#define Xk [512]
#define Xl F[k]
#define Xm Z8<n;i++
#define Xn 131071)
#define Xo empty()
#define Xp s.at
#define Xq s,m)
#define Xr qg.qm
#define Xs .001*s.qn
#define H ;Y
#define Xu clamp(
#define Xv int16_t
#define Xw second
#define Xx Y zp,Y qf,Y
#define Xy &65535
#define Xz >>19)*.000002
#define X0 Yq if(
#define X1 assign(
#define X2 >>17)
#define X3 copy_n
#define X4 m.c
#define X5 Yk[v]
#define X6 nth_element
#define X7 short
#define X8 C Y
#define X9 qg.qr[u]
#define Va m.a
#define Vb F[i]
#define Vc k+1]
#define Vd x=F[a],y=F
#define Ve Y1(S)
#define Vf *s.qn-0.002*rv
#define Vg data()
#define Vh (IN[IP++]-'0')
#define Vi while(
#define Vj s.zt
#define Vk (S)
#define Vl v=0;v<N;
#define Vm template
#define Vn zg.qh
#define Vo >>19)
#define Vp IN[IP]==
#define Vq u][v]
#define Vr i][j]
#define Vs Y8 i,S j
#define Vt r=0;r<K;r
#define Vu )P a=0;a<N;
#define Vv uc.end(),greater<E>())
#define Vw m.b
#define Vx zg.qr()
#define Vy m.xd
#define Vz Z j:kq[k]
#define V0 __builtin_ctzll
#define V1 Y3 Yg
#define V2 Zh Zm
#define V3 ;k++)
#define V4 .clear()
#define V5 *Yn(m
#define V6 >>32)
#define V7 Z j
#define V8 m.dC
#define V9 Yc,RNG
#define Ua qb::qu
#define Ub Yd=a;k
#define Uc Z8<N;++i
#define Ud {0,1,2,3,4,5,6
#define Ue 1.0
#define Uf Zt]
#define Ug qr()
#define Uh )M S
#define Ui swap
#define Uj J u
#define Uk X4+1
#define Ul p[k]
#define Um j:in[k]
#define Un zf(0,N-1)
#define Uo Z4,qb&w,RNG&r,Xx qa
#define Up Gi+=m.pl;s.Ei+=m.pn
#define Uq s.q8+=V8;s.Up;s.k4(
#define Ur __builtin_ctz
#define Us )M Y
#define Ut qf,qa
#define Uu .001+38*I.01,s.qn)
#define Uv memset
#define Uw C Yo>
#define Ux s.q8
#define Uy C VF*
#define Uz Zl<E>
#define U0 k*KS),
#define U1 ;U
#define U2 qp(s);
#define U3 S((
#define U4 ;}Yq
#define U5 i++)
#define U6 hi[v]
#define U7 Yk[u]
#define U8 v:xv[u]
#define U9 ]X v<0)O
#define Wa xp(s,m,1
#define Wb yl[v][Xe(I nr[v]
#define Wc lo[v]
#define Wd F[i-1]
#define We hi[u]
#define Wf s,zg,m
#define Wg s.qn*.001
#define Wh v=0;Yx'9')v=v*10
#define Wi x=F[p1],y=F[p2
#define Wj B Yg
#define Wk O S
#define Wl C VI
#define Wm P Zr
#define Wn N-1
#define Wo xz.q0
#define Wp Yj[b]-Yj[a]
#define Wq Yp[b]-Yp[a]
#define Wr C Zj qQ=0x1FFFFu;m.pl=U3 n1&qQ
#define Ws 0;Y
#define Wt ;}Zy
#define Wu =Vk ze()
#define Wv pw[x]+vu[y]
#define Ww (k+1)*G.KS]
#define Wx Ut,q9-1)){kl.wh
#define Wy Yz{U(a<0||b<0)
#define Wz -Yj
#define W0 ){Y
#define W1 (VI)
#define W2 xq.p.Xo
#define W3 KS)*p;v
#define W4 char
#define W5 first
#define W6 Z Z3
#define W7 -Yp
#define W8 ;memmove
#define W9 >>16
#define Qa (Zj)
#define Qb end()
#define Qc q1&&qe
#define Qd Yt)E
#define Qe St<WN
#define Qf lo[u]
#define Qg Z t=0
#define Qh [i])
#define Qi lo[j]
#define Qj V7=0;j
#define Qk Z a=0;a
#define Ql V2 q=0;q
#define Qm J p1=Va,p2=X4
#define Qn X6(uc.Zz,uc.Zz
#define Qo J Yy=m.j,d=Uk
#define Qp Y)Gi*0.001;qH=(Y)Ei*0.001
#define Qq X2)-U3 o1 X2+(o2 X2+(o3 X2
#define Qr pn+=U3 t X2+(z X2)-U3 l X2
#define Qs S(jc Qh,Xv(lo Qh,Xv(hi Qh
#define Qt (Zm
#define Qu ;}S
#define Qw pz[Xe(xg)]
#define Qx V 0.,p6.xw-tv)-tu-1.e-12
#define Qy qw&m
#define Qz m.pn
#define Q0 Vs L i<0||j==N)U 0.;S
#define Q1 1e-12
#define Q2 B Zl
#define Q3 Y3 Y
#define Q4 (Y
#define Q5 Q Q
#define Q6 ++J
#define Q7 C{U
#define Q8 u,v)
#define Q9 jc[j]
#define Ja 2*i+1],VI
#define Jb ;Z8<K/8;U5{VF
#define Jc qw m X!jz(Wf)Us d=xp(s
#define Jd X t>qt)Yv Y qz=(t-q4)
#define Je zq>=0?zq:vf[Vx&4095]/zp
#define Jf );Qz=U3 n1 X2+(n2 X2+(n3
#define Jg top
#define Jh )X
#define Ji ==0
#define Jj 1ULL<<
#define Jk S k
#define Jl 0;S
#define Jm I 1.,
#define Jn w.q2
#define Jo S a,S
#define Jp V3 if(k
#define Jq hi[j]
#define Jr Va=a;Vw
#define Js w.xl(s
#define Jt Z8<8;U5
#define Ju y==x||y==x+1
#define Jv w]&~s.b[w]X
#define Jw 0xD6E8FEB86659FD93ull
#define Jx 32)
#define Jy ;}Y
#define Jz ;C Yg
#define J0 )M if(
#define J1 +=8){VF
#define J2 w.zi(m)
#define J3 s.zf(Va,X4);
#define J4 SR[Qt)a*N+b]
#define J5 Ya J Yy=X4,nd=b-a,ne
#define J6 pl+=U3 t&Xn+(z&Xn)-U3
#define J7 nc>2*Zm(zy)+256)yy(zy
#define J8 V2 Zq<Qt)N*N;U5 SR[i]
#define J9 ;W
#define Ka true;
#define Kb Y3 Zy
#define Kc Y9 S
#define Kd Vm<class
#define Ke F[c
#define Kf ){W
#define Kg r.Ug
#define Kh qf*qx
#define Ki ra[Uf
#define Kj ca[Uf
#define Kk xu::qH
#define Kl 1]:N
#define Km zy[j]
#define Kn KS)*c
#define Ko Vm<S WN
#define Kp )v->reserve
#define Kq S v){U
#define Kr Y qf,Y qa
#define Ks Z7<N;++k
#define Kt uq+(b-a)
#define Ku C Qe>&s=xs
#define Kv w=0;w<qS;w++
#define Kw a=0,b=0,c=0
#define Kx 56&15)<py&&na)u=x6[(
#define Ky &](VI q)AL{VI x=qv(qK
#define Kz Q0 x=Vb,y=F[j];D q
#define K0 U1(Wv-(q&Yw*Xs+(q Xz
#define K1 Xi cc=G.xy*qx/G.ki*G
#define K2 ly=&e6[Ww,*ln=&rq[Ww
#define K3 520]
#define K4 a,b)
#define K5 [n++]
#define K6 jk[u]
#define K7 i,j)
#define K8 (q7&8191)Ji
#define K9 ++z9){Uc W0 qk=-1e6
#define Ha if(Kj==j)Kj=qH,ro(Zt
#define Hb 0;e<WN;e++)for(Zn b
#define Hc U3 o1&qQ)+(o2&qQ)+(o3
#define Hd O Vy=2;Jr=b;X4=d-1
#define He J6 l&Xn+(h&Xn);m.Qr
#define Hf v;Zw&v,p,Y1 v)U1 v;
#define Hg v=vd[u][Xe(Jx]Xy;if
#define Hh i,Jx;a=sm(a)*E(occ
#define Hi Uy l=(Uy)(LS+c*LK),
#define Hj 0.0
#define Hk .002
#define Hl copy
#define Hm 506]
#define Hn };Zx
#define Ho F[a
#define Hp w.q0
#define Hq for(W
#define Hr &&Xr>=4
#define Hs A[i]
#define Ht pair<S,S
#define Hu Z z9=0;z9
#define Hv vw.ja(s)
#define Hw Z4,qb&w,C
#define Hx A=Yn(al+U0
#define Hy *qx,-0.5*zl,2.0*zl
#define Hz i=Wn;i>=0;i--Uj=ud
#define H0 if(Ki==j)Ki=qH,Uv(qQ
#define H1 Uf=Kk;V7:G.in[k]J
#define H2 Z8<n8;U5{VF y=l[i]
#define H3 E(sv(K7)+d*E(rv(K7
#define H4 [i]-pw[j]:qo[Vr-vu
#define H5 ;Zj l=sr(x,v),h=sr
#define H6 sr(y,v);m.He+(h X2
#define H7 s);z6();mt(qe);zu(
Zx RNG{Zn s;explicit RNG(Zn x):s(x?x:88172645463325252ULL){}Zn Ug{s^=s<<13;s^=s>>7;s^=s<<17;U s Jy uni(){U(Ug>>11)*(Ue/9007199254740992.0)Qu qh(S n){U Vk(((Ug V6*(Zn)Qa n)V6;}};B C W4*envs(C W4*k,C W4*d){C W4*v=getenv(k)U1 v?v:d;}Q2<W4>IN;B Zm IP=0;Xf fv(){IN.Xd(1<<22);Zm jj=0 Zh;;L jj==IN Y7)IN.Xd(IN Y7*2);Zm r=fread(IN.Vg+jj,1,IN Y7-jj,stdin)X r==0)Yv jj+=r;}IN.Xd(jj);IN.Z1 0);}Xf u5(){Vi IN[IP]&&(Vp' '||Vp'\n'||Vp'\r'||Vp'\t'||Vp'\v'||Vp'\f'))IP++;}B ll ze(){u5();ll Wh+Vh;U v;}B Zj vy(){u5();Zj Wh+Qa Vh;v*=1000;if(Vp'.'){IP++;Zj zl=100;Yx'9'){v+=zl*Qa Vh;zl/=10;}}U v;}Xg w8(){u5()H Wh+Vh X Vp'.'){IP++H f=0.1;Yx'9'){v+=Vh*f;f*=0.1;}}U v;}Xh N;B ll L0,qP;Q2<Y>Qv;Q2<ll>qR,jc,d6;Q2<Zj>SR;Q2<Yo>>xv,km;B Yo>lo,hi;Xg jv,qA;Y3 Zj sr Wy?0u:J4;}Q3 sv Wy?Hj:Q4)(J4&0x1FFFFu)*0.001;}Q3 rv Wy?Hj:Q4)(J4 X2*0.001;}Q3 ww(Y G){U qA==0?Hj:log(V jv+G,Q1));}Xg qx=Ue;Q3 wx(Y G,Y qn,Y dG L qA==0)U Hj;if(qn>Ue||jv+G+dG<Ue)U ww(G+dG)-ww(G)H x=dG*qn;if(x>=0.05||x<=-0.05)U ww(G+dG)-ww(G)U1 x*(Ue-x*(0.5-x*(Ue/3.0-x*0.25)));}Q3 u6(Y z W0 zc=z>-20.0?z:-20.0;zc=zc<Hj?zc:Hj;int32_t w9=(int32_t)(12102203.0f*(E)zc+1064986823.0f);E r;Zw&r,&w9,Y1 r)H v=z>-20.0?Q4)r:Hj;U z>=Hj?Ue:v;}Wj xf;B ll jp;B ll x0(Uw&p){ll sw=0,c=jp;Z a:p){c+=jc[a]*sw;sw+=qR[a];}U c;}Xf yz(Uw&p,ll&Gi,ll&Ei){Gi=Ei=0;Z7+1<N V3{Zj v=SR[Qt)Ul*N+p[Vc];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Xf d7(Uw&p,Y&G,Y&qH){ll Gi,Ei;yz(p,Gi,Ei);G=(Qp;}Xg d8(Uw&p W0 G,qH;d7(p,G,qH)U1 ww(G)-Q4)x0(p)/Q4)qP-0.002*qH;}Wj zm(Uw&p L(S)p Y7!=N)O Yo>q3(N,-1)Xc L Ul<0||Ul>=N||q3[Ul]!=-1)O q3[Ul]=k;}W6{if(q3[u]<Qf||q3[u]>We)O Z U8)if(q3[u]>=q3[v])O}Ye}Zx ru{S o,p;Xv e,l;};B ru y4 Q;B Yo>ud;Xh kv=0;Q2<Zn>kw,ko;V1 mc Yz{U(kw[Qt)a*kv+(b>>6)]>>(b&63))&1ULL;}V1 md Yz{C Zn*da=&ko[Qt)a*kv],*ab=&kw[Qt)b*kv]P w=0;w<kv;++w)if(da[w]&ab[w])Ye O}V1 ue Yz{U a!=b&&!mc(K4&&V lo[a]+1,lo[b])<=I hi[a]+1,hi[b])&&!md(K4;}CW Xf kd(){Yo>kx(N,0)P Z3 Z U8)kx[v]++;ud V4;Yo>st;W6 if(!kx[u])st.Z1 u);Vi!st.Xo Uj=st.back();st.pop_back();ud.Z1 u)P U8)if(--kx[v]Ji)st.Z1 v)Qu qS=(N+63)/64;kv=qS;Zl<Zn>me(Qt)N*qS,0),c8(Qt)N*qS,0)P Hz[i]P U8){me[Qt)u*qS+v/64]|=Jj(v%64)P Kv)me[Qt)u*qS+w]|=me[Qt)v*qS+w];}}Xb J v=ud[i]P u:km[v]){c8[Qt)v*qS+u/64]|=Jj(u%64)P Kv)c8[Qt)v*qS+w]|=c8[Qt)u*qS+w];}}kw=c8;ko=me;W y5=[&](C Zl<Zn>&bs,S u){Yo>kq;Z Kv){Zn x=bs[Qt)u*qS+w];Vi x J b=V0(x);kq.Z1 w*64+b);x&=x-1;}}U kq;}P round=0;round<4;round++){Yg jw=Zo Z Hz[i];Yo>d=y5(me,u)X d.Xo)M Yo>hs;Z v:d)hs.Z1 U6);sort(hs.Zz,hs.Qb)R qk=We V2 k=0;k<hs Y7 V3 qk=I qk,hs[k]-Vk(k+1)Jh qk<We){We=qk;jw=Ka}}Xb J v=ud[i];Yo>a=y5(c8,v)X a.Xo)M Yo>ls;Z u:a)ls.Z1 Qf);sort(ls.rbegin(),ls.rend())R qk=Wc V2 k=0;k<ls Y7 V3 qk=V qk,ls[k]+Vk(k+1)Jh qk>Wc){Wc=qk;jw=Ka}Xa!jw)Yv}}Wj fx(C Zl<W4>&ky,S q4,Yo>*kq=nullptr){Yo>kx(N,0)P Z3 if(!ky[u])Z U8)kx[v]++;Zl<Yo>>u7(N+1);priority_queue<Ht>,Zl<Ht>>,greater<Ht>>>uf;W y6=Y8 v,Jk L Wc<=k)uf.push({U6,v});Yq u7[Wc].Z1 v);}P Z3 if(!ky[u]&&kx[u]Ji)y6(u,q4);Yd=q4;k<N V3{Z v:u7[k])uf.push({U6,v});u7[k]V4 X uf.Xo)O W[h,v]=uf.Jg();uf.pop(Jh h<k)O if(kq)kq->Z1 v)P w:xv[v])if(--kx[w]Ji)y6(w,k+1);}Ye}Kd mf,class d9>B Yo>pg(mf kz,d9 nb){Yo>k2(N),rx(N),vz;Zl<W4>ky(N)P Vl++v){k2[v]=km[v]Y7;++rx[U6];}Ks J qm=0,mg=k Zh;mg<N;++mg){qm+=rx[mg]X qm>=mg-k+1)Yv}S qk=-1,zs=k?vz.back():-1;Y zo=Ym P Vl++v L ky[v]||k2[v]||Wc>k||U6>mg||U6<k Us x=kz(zs,v)X x>zo){qk=v;zo=x;}Xa qk<0)U{};vz.Z1 qk);ky[qk]=1;--rx[hi[qk]]P
v:xv[qk])--k2[v];nb(qk);}U vz;}B Yo>k3(C function<Y(S,S)>&kz){U pg(kz,[]Vk{});}B Yo>ph(Uw&fy){Yo>ug(N)Xc)ug[fy[k]]=k;U k3(Y8,Kq-Q4)ug[v];});}Xg pk=Ue;Q3 sx Yz{U sv(K4-0.002*pk*rv(K4;}Xg u8(Kq qR[v]Ji?1e18:Q4)jc[v]/Q4)qR[v];}HX B Zj qd Q5;Zx ry{S v;ry(ll x=0):v(S(x)){}operator ll()Q7 v;}Hn qc{Yo>p,q3;ry PO[K3,PP[K3;Zj zt Xk={};ll q8=0,Gi=0,Ei=Ws G=0,qH=0,qn=Ue;Zy k4(){G=(Qp;qn=(jv+G>=Ue)?(Ue/(jv+G)):2.0 Wt x4(Uw&rz){p=rz;q3.X1 N,0);Un;q8=x0(p);yz(p,Gi,Ei);k4()Wt zf(Jo c){Ub<=c V3{q3[Ul]=k;PO[Vc=PO[k]+qR[Ul];PP[Vc=PP[k]+jc[Ul];}Yd=V a-1,0);k<=c V3 u9(k)Wt u9(Jk Uj=Ul;zt[u]=k+1<N?qd[u][p[Vc]:0 Jy qD()Q7 ww(G)-Q4)q8*qx-0.002*qH Qu at(Jk)Q7(k<0||k>=N)?-1:Ul;}Hn qw{S xd=0,Kw,pl=0,pn=0,j=0;ll dC=0;};Kb z5(Yc,Qy J Yy=X4;S pa=Xp(a-1),x1=Ho],xb=F[b-1],y1=F[b],yc=Ke],nc=Xp(c+1);Zj o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc);Wr)+(n2&qQ)+(n3&qQ))-Hc&qQ)Jf Qq);ll OA=Wp,PA=Wq,OB=Yj[c+1]Wz[b],PB=Yp[c+1]W7[b];V8=OB*PA-OA*PB;}V1 ql(J5=c-b+1;if(nd<=ne){Ub<b V3 Z y:xv[Xl]J q=Yk[y]X q>=b&&q<=c)O}}Yq{Yd=b;k<=c V3 Z x:km[Xl]J q=Yk[x]X q>=a&&q<b)O}}Ye}V1 vv(J5=c-b+1;Ub<b Jp+ne>hi[Xl])O Yd=b;k<=c Jp-nd<lo[Xl])O U ql(Xq;}Kb ya(Yb J*p=F.Vg+Va,x=Vw-Va,y=Uk-Vw,t Q X x<y){Zw t,p,Ve*x)W8(p,p+x,Ve*y);Zw p+y,t,Ve*x)U4{Zw t,p+x,Ve*y)W8(p+y,p,Ve*x);Zw p,t,Ve*y);}J3}Kb v0(Yc,Qy Qm;S Wi],a=Xp(p1-1),b=F[p1+1],c=F[p2-1],d=Xp(p2+1);Zj o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d);Wr)+(n2&qQ)+(n3&qQ)+(n4&qQ))-Hc&qQ)+(o4&qQ)Jf X2+(n4 Qq+(o4 X2);ll OM=Yj[p2]Wz[p1+1],PM=Yp[p2]W7[p1+1];V8=(qR[y]-qR[x])*PM+qR[y]*jc[x]+OM*jc[x]-qR[x]*jc[y]-OM*jc[y];}V1 x5(Ya Qm,Wi]P z:xv[x]J q=Yk[z]X q>p1&&q<=p2)O}Z z:km[y]J q=Yk[z]X q>=p1&&q<p2)O}Ye}V1 jx(Ya Qm,Wi]X hi[x]<p2||lo[y]>p1)O U x5(Xq;}Kb wy(Yb){Ui(F[Va],F[X4]);J3}Y3 S uh(RNG&zg L N<=1)U 1;Zn r=Vx;Zj r3=Qa(r V6,r4=Qa r;S lim=(r4<3435973837u)?I Wn,12):(Wn)U1 1+Vk(((Zn)r3*Qa lim)V6;}Q2<Yo>>za;B Yo>ps,jk;Xg pw Q,vu Q,qo Q5,jl,yb,k5;Xh q9;Xg bu Q5,c9;B ll nf Q5;Xh ng Q,mh Q;Xf yd(){W6{S l=0,n=0;ll a Q;Z Vl v++)if(u!=v L mc(Q8||U6<=Qf)++l;X0!mc(v,u)&&Wc<We)a K5=qR[v]*jc[u]-qR[u]*jc[v];}sort(a,a+n);ll*p=nf[u];p[l]=0;Z7<n;++k)p[l+Vc=p[l+k]+a[k]R x=ng[u]=V l,Qf),y=mh[u]=I l+n,We);ll z8=*min_element(p+x,p+y+1);Yd=x;k<=y V3 Ul-=z8;}W6 Z Vl v Q6 l=V ng[u],ng[v]-1),r=I mh[u],mh[v]-1)X l>r){bu[Vq=1e5;M}W f=Y8 k){U nf[u][k]+nf[v][Vc;};Vi l<r J m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Yq r=m;}bu[Vq=qx*f(l);}}Xf jq(Y t){jl=.72;yb=.55;k5=.48;q9=4;Z u=0;u<N;++u)Z Vl++v)qo[Vq=ue(Q8?sv(Q8*t-Hk*rv(Q8-c9*bu[Vq:-1e9;Hu<q9;K9,Xw=qk;Z Z2++j W0 q=z9%2?qo[j]H4[j]X q>qk)Xw=qk,qk=q;X0 q>Xw)Xw=q T qk<-10)qk=0;if(Xw<-10)Xw=qk;Y&x=z9%2?vu[i]:pw[i];x=.55*x+.45*(yb*Xw+(1-yb)*qk);}}}Xf jy(Yc){Hu<2;K9;Z Z2++j L Yk[z9%2?i:j]==1+Yk[z9%2?j:i]Us q=z9%2?qo[j]H4[j];qk=V q,qk)T qk<-10 Us&x=z9%2?vu[i]:pw[i];x=(x+qk)*.5;}}}Xf z6(){za.X1 N,{}Vu++a Kf&jg=za[a]P b=0;b<N;++b)if(ue(K4)jg.Z1 b)R qm=I 24,S(jg Y7));partial_sort(jg.Zz,jg.Zz+qm,jg.Qb,Y8 x,S y){U qo[a][x]-jl*vu[x]>qo[a][y]-jl*vu[y];});jg.Xd(qm);}ps.X1(Zm)N*24,0);jk.X1 N,0 Vu++a){jk[a]=Vk za[a]Y7;Hl(za[a].Zz,za[a].Qb,ps.Zz+Qt)a*24);}}Zx ui{S qr Q[16];D W4 ga Q[16][16],jd Q[16];Zy v1(){Xb)Qj<qm;j Q6 n=0;Z7<qm V3 if(qr[i][k]>=0&&qr[i][k]!=qr[Vr)ga[Vr K5=k;jd[Vr=n;}}S uj(S i,S j,D uk J n=jd[Vr;U n?ga[Vr[(uk*n)>>8]:j Qu qm=0,qj=Ws kr[16]{};Zy ni(Yc,Y k6 L qm==16 J bv=0,nj=-1,mi=Jl r5[
16]{};Z7<Wn;++k Kf jg=qr[Xl]P j=0;j<16;j++)r5[j]+=jg[j]==F[Vc;}Z8<16;i++L r5[i]>nj)nj=r5[i],bv=i;if(kr[i]<kr[mi])mi=i;}qj=nj*10>=N*9?bv:mi;if(k6<kr[qj])U;}kr[qj]=k6;Uc)qr[Vb][qj]=Xp(i+1);qj=(qj+1)&15;qm=I qm+1,16);v1();}};B ui qg;Xh zd Q,zh Q;Xh ul Q,x6 Q,na;Xh gb,py;Xg gc,y7;Xf ke(V9&zg L N<4)U;Xg ev Q,mj Q;Z8+1<N;++i J a=Vb,b=F[i+1];ev[i]=sv(K4 Vf(K4 R ml Yu j=0;j<Xr;j++)ml+=qg.qr[a][j]==b;ul[a]=ml;ev[i]+=gc*(.001+40*s.qn)*ml/16.;mj[i]=ev[i];}na=0;ul[F.back()]Yu Zr if(ul[j]<gb)x6[na++]=j;S gf=((Wn)*58)/100;X6(mj,mj+gf,mj+(Wn))H thr=mj[gf]R q4=0;Uc L i+1==N||ev[i]<thr||i-q4+1>=16||!Vn(16)){Yd=q4;k<=i;++k){zd[Xl]=i-k+1;zh[Xl]=k-q4+1;}q4=i+1;}}}Xh pz Q,xg=0;Xg y8 Q;Xf k7(Yc){B pair<Y,S>xw Q;S n=0;Z7+1<N;++k J a=Xl,b=F[Vc H v=sv(K4 Vf(K4;xw K5={v-V v,y8[a])-k5*vu[b],a};}xg=V 1,I n,N/10));X6(xw,xw+xg-1,xw+n);Z8<xg;++i)pz[i]=xw[i].Xw;}Wj jz(V9&zg,Qy,D qe=0){Zn r0=Vx;Zj b0=Qa(r0 V6,b1=Qa r0;if(N>=5&&b0<(qe?3650722201u:2018634629u)J x=Vk(((Zn)b1*Qa N)V6,y;{Yr xb=Yk[pz[((b1 W9)*Qa xg)W9]],msk=-Vk((xg!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}Yr px=F[x];C Zj cs=I qe?qe:24u,Qa jk[px]);Zn r1=Vx R p3=0;if(qe Hr&&(r1 V6<1073741824u J v=qg.qr[px][Vn(Xr)U9 y=X5;}X0!cs||Qa(r1 V6<687194767u)y=Vk(((Zn)Qa r1*Qa N)V6;Yq{Zj k1=1u+Qa(((Zn)Qa r1*cs)V6 R y9=ps[Qt)px*24+Vn(Vk k1)];y=Yk[y9&0xFFFF];p3=y9 W9 T Ju)O Zn r2=Vx R r6=(qe||Qa(r2 V6<2576980378u)?I 6,N):N;S kf=1+Vk(((Zn)Qa r2*Qa r6)V6 Jz lt=x<y;Yg sd=(r2&1ULL)!=0;if(p3&&((r2>>40)&3ULL))sd=(p3==2)X qe&&((r2>>42)&7ULL)<3ULL J r7=sd?zd[F[y]]:zh[px];kf=r7 Qu a1=sd?x+1:V 0,x-kf+1),b1p=sd?y:x+1,c1=sd?I Wn,y+kf-1):y-1;S b2=sd?I x,y+kf):V y+1,x-kf+1);Vy=0;Va=lt?a1:y;Vw=lt?b1p:b2;X4=lt?c1:x;z5(Xq;Ye}if(N>=3&&b1<1073741824u J p1=Vn(N),d=1+uh(zg),p2=p1+d;if(p2>=N)O Vy=1;Va=p1;X4=p2;Vw=-1;v0(Xq;Ye}Zj rl=Qa(Vx V6 R jj=1+(rl>=2362232013u)+(rl>=3435973837u)X rl>=3951369912u)jj=4+Vn(5)R d=uh(zg),i=Vn(N)Jz fw=(Vx&1ULL)!=0;Vy=0;Va=fw?i:i-d;Vw=fw?i+jj:i;X4=fw?i+jj+d-1:i+jj-1;if(Va<0||Vw<=Va||X4<Vw||X4>=N)O z5(Xq;Ye}V1 r8(V9&zg,Qy,S kk,S um){Zn r=Vx R x=Vn(N),y X(r&7)<2&&xg)x=Yk[pz[Vn(xg)]]R u=F[x]X(r&24)&&K6)y=Yk[ps[24*u+Vn(1+Vn(I 12,K6)))]Xy];X0(r&Jx Hr J v=X9[Vn(Xr)U9 y=X5 U4 y=Vn(N)X Ju)Wk a=I x+1,y),c=V x+1,y)R p=1+Vn(kk),q=1+Vn(kk)X(r&192)Ji)p=zd[F[y]],q=zh[u]X((r>>12)&15)<(D)um)q=p;S b,d;if(r&512){b=a;d=c;a-=p;c-=q U4 b=a+p,d=c+q;if(a<0||b>=c||d>N)Hd;m.j=c;W bw=Vs J x=Xp(i-1),y=Xp(j-1),v=Xp(i),w=Xp(j)H5(y,w),t=sr(x,w),z=H6);};bw(a,c);bw(b,d);V8=(Yj[d]Wz[b])*(Yp[c]W7[a])-(Yp[d]W7[b])*(Yj[c]Wz[a]);Ye}V1 un(Ya Qo;Ub<b V3 Z v:xv[Xl])if(X5>=b&&X5<d)O Yd=c;k<d V3 Z v:km[Xl])if(X5>=b&&X5<c)O Ye}V1 mm(Ya Qo;Ub<b Jp+d-b>hi[Xl])O Yd=c;k<d Jp+a-c<lo[Xl])Wk xx=d-c-(b-a)X xx)Yd=b;k<c Jp+xx<lo[Xl]||k+xx>hi[Xl])O U un(Xq;}Xf wz(Yb Qo;S uq Q;W p=F.Vg;Hl(p+a,p+b,uq);Hl(p+c,p+d,Kt)W8(p+a+(d-c),p+b,(c-b)*Ve);Hl(uq,Kt,p+d-(b-a));Hl(Kt,Kt+(d-c),p+a);s.zf(a,d-1);}V1 xo(Ya){U Vy==2?mm(Xq:Vy==0?vv(Xq:jx(Xq;}Kb zz(Yb L Vy==2)wz(Xq;X0 Vy==0)ya(Xq;Yq wy(Xq;Uq);}Q3 xp(Ya,S mo,Y qf=Ue L mo==0)U-Q4)V8*qx;X8 v=wx(s.G,s.qn,Q4)m.pl*0.001)-qf*Q4)V8*qx-Q4)Qz*2e-6;U(Ux+V8>qP&&V8>0)?Ym:v;}Xg k8(V9&zg,S mo W0 v2=Jl nk Yu it=0;it<4000&&nk<600;it++){Jc,m,mo)X d<0&&isfinite(d)){v2+=-d;nk++;}}U nk?(v2/nk)/0.9:1e-6;}B qc xq;Xg k9=Ym;Xf qp(Yc L Ux>qP)U;Y f=s.qD(Jh f>k9){k9=f;xq=s;}}Xf ur(Z4,RNG&zg,Y qt){qc va=s;Y T0=k8(s,zg,0),qN=T0,zp=Ue/qN,q4=Z5 Zh long
it=0;Ux>qP;it++L(it&255)Ji W0 t=Z5 Jd/V 1e-9,qt-q4);qN=T0*pow(1e-4,qz);zp=Ue/qN;}Jc,m,0)X d<0&&zg.uni()>=u6(d*zp)J0!xo(Xq)M zz(Xq X Ux<va.q8)va=s;}s=std::move(va);}Zx qb{Kc qy=1000000;Yg xa=Zo S q0=0,q2 Q={},qO[K3,zn Q;Yt)Xv fz[528]{},f0[528]{},qo[528]{};Zy nl(Yc){Ks J&w=zn[Xl];w=Xu w+(qO[k]?2:-1),4,20);}x4(s);Ks)q2[Vc=q2[k]+qO[k];q0=q2[N];}Xh qu(S v,Jk){U V{0,Wc-k,k-U6})Wt ks(Yc,Jk J v=Xl;fz[k]=Wc-k;f0[k]=k-U6;qo[k]=zn[v];qO[k]=qo[k]*qu(v,k)Wt x4(Yc){Ks)ks(s,k)Qu zi(C Qy)Q7 q0?q2[Uk]-q2[Va]:0 Qu ye(Jo b,S e)C{B C VH id=Ud,7,8,9,10,11,12,13,14,15};VH v2{},bad{}J9 yf=[](C Xv*p)AL{VH Hf}P r=0;r<2;r++){C X7 sh=r?a-b:e-b;Yr to=r?e:b;Z i=r?b:a;i<to;i+=16){VH x=yf(fz+i)-sh,y=yf(f0+i)+sh,d=x>y?x:y;d=d>0?d:(VH){}X i+16>to)d&=id<X7(to-i);bad|=d>8;v2+=d*yf(qo+i)T!nm(bad))U qy T nm(v2))U 0;VI t=(W1 v2<<16 W9)+(W1 v2 W9)U1 t[0]+t[1]+t[2]+t[3]+t[4]+t[5]+t[6]+t[7];}using qF=X7 __attribute__((__vector_size__(16)));Kd yg>Yg f4(S xh,S to,S sh,S&q5,yg&x7)C{if(xh>to)Ye S i=xh;B C qF id=Ud,7};qF v2{},nn{}J9 yf=[](C Xv*p){qF Hf}Zh;i<=to;i+=8){qF x=yf(fz+i)-X7(sh),y=yf(f0+i)+X7(sh);qF d=x>y?x:y;d=d>nn?d:nn;if(i+7>to)d&=id<=X7(to-i);qF kg=d>X7(8)X __builtin_memcmp(&kg,&nn,Y1 kg))O v2+=d*yf(qo+i);}q5+=v2[0]+v2[1]+v2[2]+v2[3]+v2[4]+v2[5]+v2[6]+v2[7]U1!x7(q5);}Kd yg>S xl(Ya,S vb,yg x7)C{if(xa)U 0;C Yf=X4;if(Vy==2 J j=m.j,d=c+1,z=-vb X!f4(a,b-1,d-b,z,x7)||!f4(j,c,a-j,z,x7)||!f4(b,j-1,d-j-b+a,z,x7))U qy;U z T Vy J Vd[c],u=qu(x,c),v=qu(y,a)X V Q8>8)U qy;U qo[a]*u+qo[c]*v-qO[a]-qO[c]T f0[a]+c-b+1>8||fz[b]+b-a>8)U qy;Yr z=ye(a,b,c+1)U1 z==qy?z:z-vb Wt jr(Ya,S q5 L xa)U;Yr bx=q0;q0+=q5;Yr a=Va,c=X4;if(Vy==1){ks(s,a);ks(s,c)U4 Ub<=c;++k)ks(s,k)X q0){Yd=bx?a:0;k<=(bx?c:Wn);++k)q2[Vc=q2[k]+qO[k]X bx&&q5)Yd=c+2;k<=N V3 q2[k]+=q5;}}};Xg gg;B X8 us=0.253,gh=1.29,yh=1.16;B X8 r9=2.4;Xf mp(Yc,S u J i=U7,qm=Ws r=1./(Uu)H xw[24],zl=0.002+100.0*s.qn;S*jg=ps.Vg+24*u;Z v:za[u]J j=X5,p=Xp(j-1)H u9=sv(Q8 Vf(Q8,hc=sv(p,v)Vf(p,v)R dv=Ua(v,i+(i<j)),du=Ua(u,j-(i<j));ll rd,re;if(i<j){ll om=Yj[j]Wz[i+1],pm=Yp[j]W7[i+1];rd=qR[v]*pm-jc[v]*om;re=om*jc[u]-pm*qR[u]U4{ll om1=Yj[i+1]Wz[j+1],pm1=Yp[i+1]W7[j+1],om2=Yj[i]Wz[j],pm2=Yp[i]W7[j];rd=om1*jc[v]-pm1*qR[v];re=qR[u]*pm2-jc[u]*om2 Jy gi=zl*I 0.5,0.06*dv)+Xu 0.65*Y(rd)Hy)H gj=zl*I 0.5,0.06*du)+Xu 0.65*Y(re)Hy)R y9=((gi<=gj?2:1)<<16)|v;Y wa=p<0?0:hc-pw[p]H zo=u9-gg*bu[Vq-k5*wa-(1-k5)*vu[v]*jl-I gi,gj)-zl*(0.25*abs(i-j)/N)X p>=0)zo-=y7*zl*(ul[p]/16.0)X v==za[u].front())zo+=.35*zl;Y z=u9*r,reg=z-(vu[v]+pw[u])*r,di=abs(i+1-j),hd=r*bu[Vq H pu=re*(r*qx),pv=rd*(r*qx)H vc=Xu I pu+.1*du,pv+.1*dv),-1.,3.)H xz=.29*I 8.,.2*I du,dv))-.74*Jm.2*du)-.54*Jm.2*dv)H x8=1.9*z+3.02*reg-1.16*V 0.,reg)-1.18*wa*r-1.37*Jm hd);x8+=xz-.4*I 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==za[u].front());x8-=gh*(p>=0?ul[p]/16.:0.);x8-=yh*(.39*Xu pu,-1.,3.)+.25*Xu pv,-1.,3.)-.24*Xu I pu,pv),-1.,2.)+.71*vc+.51*Xu vc,0.,2.));zo=(1.-us)*zo*(r*4.9)+us*x8-r9*(i+1==j)R k=qm++;Vi k&&xw[k-1]<zo){xw[k]=xw[k-1];jg[k]=jg[k-1];--k;}xw[k]=zo;jg[k]=y9;}}Xg j2(Yc W0 v2=Hj;Z Vl++v)v2+=abs(Y(qR[v])*Yp[N]-Y(jc[v])*Yj[N])*qx;U Xu 0.003*N/(v2+0.1),0.45,4.0);}Xh vd Q[32],mr[25][32];Xf ms(S u,D sh J cs=I sh,(D)K6);Z8<32;++i J h=mr[cs][i];vd[u][i]=cs?ps[u*24+h]:u;}}Xf mt(D sh){Z8<=N;U5 qd[i][N]=qd[N][i]=0;Yd=1;k<=24;++k W0 gk=0,g=Jl j Yu i=1;i<=k;++i)g+=Ue/i;Z8<k;++i){gk+=g/k;g-=Ue/(i+1);Vi j<32&&(j+.5)<32*gk)mr[k][j++]=i;}}Z
u=0;u<N;++u){ms(u,sh)P Vl++v)qd[Vq=(sr(Q8&Xn+((sr(Q8 X2<<19);}}Xh mv=2,he=6,mw=3;V1 gl(V9&zg,Qy){Zn r=Vx R u=U3 Zn(Zj(r))*N)V6 X S(r>>Kx(r W9 Xy)*na)W9];X0(r&3)Ji&&xg)u=pz[((r W9 Xy)*xg)W9]R id=0,x=U7,e=vd[u][(r>>35)&31]R v=e Xy;if(U3 r>>47)&7)<mv Hr){id=((r>>56)*Xr)>>8;v=X9[id]X v<0||Xp(x+1)==v){id=qg.uj(u,id,(r>>4)&255);v=X9[id U9}e=v Qu y=X5 X Ju)O Yg x9=x<y;Yg zb=((e W9)&&((r>>40)&3))?Yg(e X2:Yg(r>>42&1)R kf=1+U3(r>>50 Xy)*he)>>14)X U3 r>>43)&7)<mw)kf=zb?zd[v]:zh[u];{if(zb?(x+S(x9)<Wc-8||x+S(x9)>U6+8):(y-S(x9)<Qf-8||y-S(x9)>We+8))O Xa!(e W9)&&mv>S(r>>47&7)Hr J bz=id;kf=1;if(zb){Vi y+kf<N&&qg.qr[F[y+kf-1]][bz]==F[y+kf])++kf U4{Vi x>=kf&&qg.qr[F[x-kf]][bz]==F[x+1-kf])++kf;}}S z=zb?y+kf:x+1-kf;S a=Va=x9?I x+1,V 0,z)):y;S b=Vw=x9?(zb?y:x+1):I x,V y+1,z))R c=x9?V y,I N,z)):x+1;X4=c-1;S i=a?Ho-Kl,j=F[b-1],k=Ke-1],A=Ho],qO=F[b],qM=c==N?N:Ke];Zj g=qd[i][qO]+qd[j][qM]+qd[k][A],h=Vj[i]+Vj[j]+Vj[k];m.pl=S(g&Yw-S(h&Yw;Qz=S(g Vo-S(h Vo;V8=(Yj[c]Wz[b])*(Wq)-(Yp[c]W7[b])*(Wp);Ye}Xh kt Q[6],xc Q,gm;Xg gn,je;B Xv jm Q5;Y3 S ve(Yc,Jo c Uj=Ho-1],v=Ke-1],Vd[c]U1 jm[u][y]+jm[v][x]-jm[u][x]-jm[v][y];}Xf ut(Yc,S u J a=U7+1,n=0,k[6]X a<N)Z z=0;z<K6;z Q6 b=Yk[ps[24*u+z]Xy]R d=abs(b-a)X!b||d<2 Uh v=F[b-1],Vd[b]R A=Ua(x,b)+Ua(y,a)R qP=Ua(u,b-1)+Ua(v,a-1)R g=ve(s,K4-S(gn*28000*Q4(d)/N+.16*I 9,I A,qP)))Jh n>=6&&g<=k[5]Uh t=I n,5);Vi t&&k[t-1]<g)k[t]=k[t-1],kt[u][t]=kt[u][t-1],--t;k[t]=g;kt[u][t]=y;n=I 6,n+1);}xc[u]=n;}V1 gp(V9&r,Qy,S kk,S um Uj=Xe(N),x=U7+1 X!xc[u]||x>=N)Wk y=Yk[kt[u][Xe(1+Xe(xc[u]))]]X x>y)Ui(x,y)X!x||x+1>=y)Wk Kw,d=Ws qk=-1e99;Qj<gm;j++){Zn w=Kg R i=1+U3(w V6*kk)V6 R k=(w&15)<(D)um?i:1+U3(w>>8 Xy)*kk)W9)R A=x-(w&16?i:0),qM=y-(w&16?k:0),qP=A+i,qO=qM+k X!A||A<0||qP>=qM||qO>=N Uh f=w&16?ve(s,A,qM):ve(s,qP,qO);ll q8=(Yj[qO]Wz[qP])*(Yp[qM]W7[A])-(Yp[qO]W7[qP])*(Yj[qM]Wz[A])H q=f-q8*je;if(q>qk)qk=q,a=A,b=qP,c=qM,d=qO,V8=q8 T!a)Hd;m.j=c;W jh=Vs J x=Wd,y=F[j-1],v=Vb,w=F[j]H5(y,w),t=sr(x,w),z=H6);};jh(a,c);jh(b,d);Ye}Xg vf[4096];Xh my,mz;V1 fan(V9&r,Qy,Xx gq,Y&zq){Zn a=Kg,b=Kg R u=U3 Zn(Zj(a))*N)V6 X S(a>>Kx(a W9 Xy)*na)W9];X0!(a&3)&&xg)u=pz[((a W9 Xy)*xg)W9]R i=U7+1,e=vd[u][a>>35&31],v=e Xy;if(S(a>>46&7)<mv Hr){v=X9[(a>>56)*Xr>>8 U9 e=v Qu j=X5 X i==j||i-1==j)O Yg zb=e W9&&(a>>40&3)?Yg(e X2:Yg(a>>42&1)X zb?Ua(v,i-(i>j))>8:Ua(u,j-(i<=j))>8)Wk x=i==N?N:Vb,y=!j?N:F[j-1];ll q=Yj[j]Wz[i],p=Yp[j]W7[i]H qK=qx*qf*p,qJ=qx*qf*q;S kf=S(a>>43&7)<mw?(zb?zd[v]:zh[u]):1+U3(a>>50)*mz)>>14)R mn=i<j?(zb?j+1:0):j+1,mx=i<j?(zb?N:i-1):i-1;if(mn>mx)Wk k=zb?I mx,j+kf):V mn,i-kf);Zj l=qd[Vq,h=Vj[u]+Vj[y];X8 zl=Wg;Y th=1/zp,qk=Jl m0=-1;Qg;t<my;t Q6 w=k+(zb?t:-t)X w>mx||w<mn)w=zb?mn+t-1:mx-t+1;if(w<mn||w>mx)Yv S o=w?F[w-Kl,d=w<N?F[w]:N;Zj ge=l+qd[y][d]+qd[o][x],vb=h+Vj[o]R dg=S(ge&Yw-S(vb&Yw,dr=S(ge Vo-S(vb Vo H xe=vf[b&4095]*th;Y z=gq+dg*zl-dr*2e-6-(Yj[w]Wz Qh*qK+(Yp[w]W7 Qh*qJ+xe;if(z>qk){qk=z;zq=xe;m0=w;m.pl=dg;Qz=dr;Yv}b>>=12 T m0<0)O k=m0;Va=I{i,j,k});X4=V{i,j,k})-1;Vw=i+j+k-Va-X4-1;V8=(Yj[k]Wz Qh*p-(Yp[k]W7 Qh*q;Ye}Xh uu,p4;Wj hf(Yb,qb&w,Y xe,Kr,RNG&r J Yy=Uk;Yg zx=b-a<c-b;if(I b-a,c-b)>4||c-a<3)O Zn w0[8]={}J9&jg=zx?ko:kw;W jh=Y8 v Kf*p=&jg[kv*v]P z=0;z<kv;z++)w0[z]|=p[z];}R l=zx?b:a,h=zx?c:b;Yd=zx?a:b;k<(zx?b:c)V3 jh(Xl)R p Q,t Q,n=0,f=0;Yg m1=p4&&Xe(16)<p4;S kh=-1;Z d=0;d<h-l;d Q6 k=zx?l+d:h-d-1,x=Xl;Yg m2=w0[x>>6]>>(x&63)&1 X!m2&&m1&&k==kh){m2=Ka jh(x)T m2 L n>=uu)O t K5=x;if(m1
&&((zx?zd[x]:zh[x])>1))kh=k+(zx?1:-1)U4 p[a+f++]=x T!n||!f)O if(zx){Hl(F.Zz+a,F.Zz+b,p+a+f);Hl(t,t+n,p+c-n)U4{reverse(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Hl(F.Zz+b,F.Zz+c,p+a+n)Qu dg=0,de=0,xl=-J2,u=Xp(a-1),v=u;ll po=Yj[a],dc Yu i=a;i<=c;i Q6 x=i==c?Xp(c):p[i],y=Xp(i);Zj j=sr(u,x),k=sr(v,y);dg+=S(j&Xn-S(k&Xn;de+=S(j X2-S(k X2;u=x;v=y;if(i==c)Yv S d=Ua(x,i)X d>8)O xl+=d*w.zn[x];dc+=(po-Yj[Yk[x]])*jc[x];po+=qR[x]T Ux+dc>qP||dg*Xs-de*2e-6-qf*dc*qx+xe<=qa*xl)O Hl(p+a,p+c,F.Zz+a);s.zf(a,c-1);Ux+=dc;s.Gi+=dg;s.Ei+=de;s.k4();w.jr(s,m,xl);Ye}Xg wb[65536],b3,v3;Xh gs,b4;Wj m3(V9&r,Qy,Xx qa,Y&zq J a=(xg&&Xe(4)Ji)?(Yk[Qw]+1)%N:Xe(N)R jj=I N-a,Xe(16)<b4?zd[Ho]]:1+Xe(gs))R b=a+jj,Vd[b-1],fm=0,fn=N-jj;Z i=a;i<b;i++Uj=Vb;fm=V fm,Qf-i+a);fn=I fn,We-i+a)P v:km[u])if(X5<a)fm=V fm,X5+1)P U8)if(X5>=b)fn=I fn,X5-jj)T fm>fn)Wk l=Xp(a-1),h=Xp(b)J9 zo=Vs){Zj z=sr(K7 U1 S(z&Xn*Wg-S(z X2*2.e-6;}H jl=Kh*(Wq),b5=Kh*(Wp)H c0=zo(l,x)+zo(y,h)-zo(l,h)-jl*Yj[a]+b5*Yp[a];D hg=Kg Xy;Y qN=b3/zp,ss=Jl q3=-1;Y qk=c0+qN*v3*wb[Kg Xy]-I 2.e-3,qa*8);Yd=fm;k<=fn+jj;k++L(k>=a&&k<=b)||(k<a?k:k-jj)<fm||(k<a?k:k-jj)>fn Uh i=Xp(k-1),j=Xp(k)H z=zo(i,x)+zo(y,j)-zo(K7-jl*Yj[k]+b5*Yp[k]H nx=wb[(hg+k)Xy]*qN;if(z+nx>qk)qk=z+nx,q3=k,ss=nx T q3<0)O Va=I a,q3);X4=V b,q3)-1;Vw=q3<a?a:b;z5(Xq;zq=V 0.,ss);Ye}Xh np,yl Q[12],nr Q;Xf zu(){Z Vl v Q6 n=Ws ug[12]P Z3{if(qo[Vq<-1e6 Us x=qo[Vq-jl*pw[u]R t=I 11,n)X n==12&&x<=ug[11])M Vi t&&x>ug[t-1])ug[t]=ug[t-1],yl[v][t]=yl[v][t-1],t--;ug[t]=x;yl[v][t]=u;n=I 12,n+1);}nr[v]=n;}}Xh vg;Xg js,z2,vh;Xg wc,m4,m5,z7;B array<ll,3>m6[24];Xh q6;Xh nq,vi;Xg we;Xh f5 Q5;Xh b6,m7;Kd qN,class qF>AL Kb swing(qN*A,S x,S y,S W5,S Xw){qN t[528];Yr n=x+y,qS=32/Y1(qN)J9 zq=[](qN*to,C qN*xh,S n,qN jh)AL{S i=0;qF v Zh;i+qS<=n;i+=qS){Zw&v,xh+i,Jx;v+=jh;Zw to+i,&v,32)T i<n L n>=qS){Zw&v,xh+n-qS,Jx;v+=jh;Zw to+n-qS,&v,32)U4 for(;i<n;U5 to[i]=xh[i]+jh;}};zq(t,A,n,0);zq(A,t+x,y,W5);zq(A+y,t,x,Xw);}Kb uv(Hw Qy,S q5 L w.xa){zz(Xq;U;}Yr a=Va,x=Vw-a,y=Uk-Vw,n=x+y,e=a+n,q=I x,y)R*p=F.Vg X q<=4){B Wl id=Ud,7};B C VS is=Ud,7}Jz up=x<=y;Yr l=n-q,xh=up?q:-q,W5=up?0:q,c2=a+(up?l:0),hh=up?a:Vw;Yr dO=up?S(Yj[a]Wz[Vw]):S(Yj[e]Wz[Vw]),dP=up?S(Yp[a]W7[Vw]):S(Yp[e]W7[Vw])R w1[4];Z7<q V3 w1[k]=p[hh+k]R*C TO=(S*)Yj+1,*C TP=(S*)Yp+1;W xx=Y8 o)AL{Yr k=a+W5+o;Wl in=id<l-o;C VS is2=is<X7(l-o)J9 nu=Y8*A,S jh)AL{VI v,w;Zw&v,A+k+xh,Jx;Zw&w,A+k,Jx;v=in?v+jh:w;Zw A+k,&v,Jx;}J9 nv=[&](Xv*A,S jh)AL{VS v,w;Zw&v,A+k+xh,16);Zw&w,A+k,16);v=is2?v+X7(jh):w;Zw A+k,&v,16)U1 v;};nu(p,0);nu(TO,dO);nu(TP,dP);nv(w.fz,xh);nv(w.f0,-xh);nv(w.qo,0);}X up)Z o=0;o<l;o+=8)xx(o);Yq Z o=(l-1)&~7;o>=0;o-=8)xx(o)R uo=TO[c2-1],up2=TP[c2-1];Z7<q V3{Yr v=w1[k],z=c2+k;C W&f=y4[v];p[z]=v;TO[z]=uo+=f.o;TP[z]=up2+=f.p;w.fz[z]=f.e-z;w.f0[z]=z-f.l;w.qo[z]=w.zn[v];}Ub<e V3 Yk[Ul]=k U4{S*z=p+a,t Q X x<y){Zw t,z,Ve*x)W8(z,z+x,Ve*y);Zw z+y,t,Ve*x)U4{Zw t,z+x,Ve*y)W8(z+y,z,Ve*x);Zw z,t,Ve*y);}ll o=Yj[a],r=Yp[a];Ub<e;k Q6 v=Ul;W&z=y4[v];X5=k;Yj[Vc=o+=z.o;Yp[Vc=r+=z.p;w.fz[k]=z.e-k;w.f0[k]=k-z.l;w.qo[k]=w.zn[v];}}S bx=Hp;Hp+=q5;if(bx||Hp J q4=bx?Jn[a]:0;Ub<e;k+=8){VS u,v,c;Zw&u,w.fz+k,16);Zw&v,w.f0+k,16);Zw&c,w.qo+k,16);u=u>v?u:v;u=u>0?u:(VS){};u*=c;VI d=Ys(u,VI);Zw w.qO+k,&d,Jx;}Ub<e V3 Jn[Vc=q4+=w.qO[k]X Hp L!bx)fill(Jn+1,Jn+a+1,0)X!bx)fill(Jn+e+1,Jn+N+1,q4);X0 q5)Yd=e+1;k<=N V3 Jn[k]+=q5;}Xa Va)s.u9(Va-1);s.u9(Va+y-1);s.u9(X4);Uq);}Zx v4{S
ym Q[16],qj=0;Yg x6=Zo Zy xt(){W6 fill_n(ym[u],16,-1)P Z3 Qg;t<Xr;t Q6 v=X9[t]X v>=0)ym[v][t]=u;}}Zx nw{S i,j,k;}R gt(Yc,S g,nw*hj,S c3 L!x6||Xr<4)U 0;Yr u=F[g-1],v=F[g]R m=0,l=0,r=0,vb[4],kq[4],t=qj;W ny=Vs,Jk L i<j?(k<i||k>j):(k>j&&k<i))hj[m++]={i,j,k};}X++qj>=Xr)qj=0;W jh=Vs,S t J a=Wd,b=F[j]R h=i-1,k=j+1;h=V 0,i-zh[a]),k=I N,j+zd[b]);ny(i,j,k);ny(i,j,h);};constexpr S w2=2;Z z=0;z<Xr;z++){t=(t+1==Xr?0:t+1)R a=ym[v][t],b=X9[t]X a==u||b==v Uh i=a==-1?-1:Yk[a]+1,j=b==-1?-1:Yk[b]X i==-1&&j==-1)M Yg p=l<w2&&a!=-1&&i!=g+1,q=r<w2&&b!=-1&&j+1!=g;Z x=0;x<l;x++)if(vb[x]==a)p=Zo Z x=0;x<r;x++)if(kq[x]==b)q=Zo if((p||q)&&a!=-1&&b!=-1&&i!=g+1&&j+1!=g)ny(g,j,i)X p){vb[l++]=a;jh(i,g,t)T q){kq[r++]=b;jh(g,j,t)T l>=w2&&r>=w2)Yv}U m;}}z3;Zx Tide{S at=2048,gu[32768]R xt(ll c,ll g,ll e)C{Zn t=c*0x9e3779b97f4a7c15ULL+g*0x8790f6a1bc12b059ULL+e*0xd6e8feb86659fd93ULL;U t>>49;}Yg m8(Ya,Y j3)Q7 at-gu[xt(Ux+V8,s.Gi+m.pl,s.Ei+Qz)]<=32 Wt ja(Yc){gu[xt(Ux,s.Gi,s.Ei)]=++at;}}vw;Xh vj[24][3],b7[24][3];Zx hl{Y zj=0,yo=0,j4,ki,j5,z8=0,rr[Hm,bb[Hm;E rf[Hm,bf[Hm;Zy x4(){zj=0 Wt jr(Yc,Y qz){j4=Xs;ki=Uu H jb Q;X3(pw,N,rr);X3(vu,N,bb);rr[N]=bb[N]=-1e9;Z7<Wn;k++Uj=Xl,v=F[Vc;D e=Vj[u];jb[k]=pw[u]+vu[v]-(e&Yw*j4+(e Xz Qu x=Wn-V 1,N/Jx;X6(jb,jb+x,jb+Wn)H h=jb[x]+.035*ki X!z8)z8=h;Yq z8+=.22*(h-z8);yo=V.03*ki,z8);zj=.855;zj*=Xu.958-qz,0.,.16)*6.25;j5=.70*ki;Z u=0;u<=N;u++)rf[u]=E(rr[u]-yo),bf[u]=E(bb[u]);}Z0 E c4(S u,S v,Zj e)C{Y z=rr[u]+bb[v]-(e&Yw*j4+(e Xz;U E(zj*Xu z-yo,0.,j5));}Z0 Y wf(S x,S y,S z,S A,S qP,S qM,Zj e,Zj f,Zj g,Zj h,Zj i,Zj j)Q7 c4(x,qP,e)+c4(y,qM,f)+c4(z,A,g)-c4(x,A,h)-c4(y,qP,i)-c4(z,qM,j);}Z0 Y jh(Ya)C{if(!zj||Vy)U 0.;Yf=X4;S x=a?Ho-Kl,y=F[b-1],z=Ke],A=Ho],qP=F[b],qM=c+1<N?Ke+Kl;U wf(x,y,z,A,qP,qM,qd[x][qP],qd[y][qM],qd[z][A],Vj[x],Vj[y],Vj[z]);}}zv;Zx b8{Zx Way{X7 a,b;S f6;Hn hn{Way fo[2];};hn ho Q5;Zx wg{X7 i,j,x,y;};wg ja(Ya,S g J l=Va,c=Vw,h=Uk;S zi=g==l?h:g==c?l:c,gv=g==l?c:g==c?h:l;S a=F[g-1],b=F[g],x=Xp(zi-1),y=Xp(gv)U1{(X7)a,(X7)b,(X7)x,(X7)y}Wt wh(wg u L xf)Ui(u.i,u.j),Ui(u.x,u.y)J9&h=ho[u.i][u.j]R n=2;Jk=0;Vi k<n-1&&(h.fo[k].a!=u.x||h.fo[k].b!=u.y))k++Zh;k;k--)h.fo[k]=h.fo[k-1];h.fo[0]={u.x,u.y,vw.at}Qu f7(Yc,S g,v4::nw*c3,S tc J a=F[g-1],b=F[g]J9&h=xf?ho[b][a]:ho[a][b]R n=2;Z v=0;v<n;v++Kf q=h.fo[v]X!q.f6)Yv S x=q.a,y=q.b;if(xf)Ui(x,y)R i=x<0?0:Yk[x]+1,j=y<0?N:Yk[y]X i==g||j==g)M W jh=Y8 p,S q,Jk L p==q||p==q+1||p<1||q>=N||k<0||k>N||tc>=60)U;if(p<q?(p<k&&k<q):(k<=q||k>=p))U;if(k==q||k==p)U;c3[tc++]={p,q,k};}X j<N)jh(g,j,i);X0 i>0)jh(i,g,j);}U tc;}}kl;Zx Memo{Zx Cell{D xw;S f6;E j6;}gw[65536];D hp(Ya){D x=F[Va]*509+F[Vw],y=F[X4]*509+F[Vw-1];D z=(Xp(Va-1)+1)*509+Xp(Uk)+1;U x*0x9137bc35u+y*0x9e3779b9u+z*0xa92d143du;}}gx;Xh jt;Wj ku;Kc gy=5;Wj z4(Hw Qy,Y j6,Kr,S q9 L q9==q6)ku=false,jt=8;D xt=gx.hp(Xq;W&m9=gx.gw[xt W9];E n0=j6;if(m9.f6&&m9.xw==xt&&vw.at-m9.f6<1024&&j6<=m9.j6+.024*z7)Wk vb=J2;m6[q9]={Ux,s.Gi,s.Ei}J9 no=[]Vk{O}R v=Js,m,vb,no)X v==w.qy)O uv(s,w,m,v);j6-=v*qa;S n5[3]={Va,Va+Uk-Vw,Uk}R g=-1;Y gz=1e5;W wi=Y8 k L k<=0||k>=N)U;S x=F[k-1],y=Xl;Zj e=Vj[x]H z=(e&Yw*Xs-Hk*((e Vo*.001)-pw[x]-vu[y]X z<gz)g=k,gz=z;}P t=0;t<3;t Q6 k=n5[t];wi(k);vj[q9][t]=Xp(k-1);b7[q9][t]=Xp(k);}Yd=q9+1;k<=q6 V3 Qj<3;j Q6 x=vj[k][j]X x>=0&&Xp(Yk[x]+1)==b7[k][j])wi(Yk[x]+1)T g>0 Uj=F[g-1],v=F[g]R j5=I K6,m7)R n=I np,nr[v])H qk=q9?-z2:0.,yp
=Ws j7=q9?-z2-m4*z7:0.;Y wj=q9?m5*z7:0.;qw uw,vk;S g0=N,g1=N Jz p5=q9&&!ku;Y Xw=qk,kj=0.;S ux=j5+n;S ta=ux?b6:0;v4::nw jd[64]R tc=z3.gt(s,g,jd,gy);tc=kl.f7(s,g,jd,tc);Yt)Xh ci[136],cj[136],ck[136]R ns=0;Yr*qK=F.Vg,*qJ=Yk.Vg;C ry*TO=Yj,*TP=Yp;Z t=tc;t--;Kf&o=jd[t]X o.i==o.j||o.i==o.j+1)M ci[ns]=o.i;cj[ns]=o.j;ck[ns++]=o.k T ta J pi[12],pj[12],k0[12],k1[12],l0[12],h1[12],use[12]P z0=0;z0<ux;z0 Q6 z=j5==n?(z0>>1)+((z0&1)?j5:0):z0,i=g,j=g;if(z<j5)j=qJ[ps[u*24+z]Xy];Yq i=qJ[yl[v][z-j5]]+1 Jz in=i>j;Yr a=in?j:i,b=in?i:j;pi[z0]=i;pj[z0]=j;use[z0]=2*U3 i!=j)&(i!=j+1));k0[z0]=in?b:a;l0[z0]=in?a+1:0;k1[z0]=in?a:b;h1[z0]=in?b-1:N;}Qg,z=0,kf=1;t<ta;t+=2){ci[ns]=ci[ns+1]=pi[z];cj[ns]=cj[ns+1]=pj[z];ck[ns]=V l0[z],k0[z]-kf);ck[ns+1]=I h1[z],k1[z]+kf);ns+=use[z]X++z==ux)z=0,++kf;}}Z t=ns;t&7;t++)ci[t]=ck[t]=1,cj[t]=2;Wl qQ=W1{}+524287;Xi sf=Xs,cf=Kh,pf=qa,sc=.72*z7,sl=zv.j4,li=zv.j5,st=zv.zj,rm=j6;Yr*lk=(Yr*)Vj,*jn=(Yr*)qd;W f8=[](VI x)AL{U Ys(x,VF);}J9 tb=[Ky,q-(q>0?W1{}+1:W1{}))U1 q==0?W1{}+N:x;}J9 yq=[Ky,q+(q==N))U1 q==N?W1{}+N:x;}J9 w3=[&](VI x,VI y,VI e)AL{VF z=(VF)qv(zv.rf,x)+(VF)qv(zv.bf,y)-f8(e&qQ)*sl+f8(W1((VU)e Vo)*2e-6f;z=z>0?z:(VF){}U1 z<li?z:(VF){}+li;};Yt)B E wk[136];B D W4 z9[17];{Xi gz=E(j7)-1e-6f;Qg;t<ns;t+=8){Wl qE=*(VI*)(ci+t),qI=*(VI*)(cj+t),K=*(VI*)(ck+t),rg=qE<qI?qE:qI,hq=qE+qI-rg,qG=rg<K?rg:K,qO=hq>K?hq:K,qM=qE+qI+K-qG-qO;VI ok=(K!=rg)&(K!=hq)&~((qG==Va)&(qO==Uk)&(qM==n5[1])Jh!w.xa)ok&=(f9(w.f0,qG)+qO-qM<=8)&(f9(w.fz,qM)+qM-qG<=8);Wl x1=tb(qE),y1=yq(qE),x2=tb(qI),y2=yq(qI),x3=tb(K),y3=yq(K);Wl f1=qv(jn,x1*505+y2),f2=qv(jn,x2*505+y3),f3=qv(jn,x3*505+y1);Wl l1=qv(lk,x1),l2=qv(lk,x2),l3=qv(lk,x3);C VU A=(VU)(f1+f2+f3),qC=(VU)(l1+l2+l3);Wl po=qv(TO,qE),pp=qv(TP,qE);VF td=rm+f8(W1(A&(VU)qQ)-W1(qC&(VU)qQ))*sf-f8(W1(A Vo-W1(qC Vo)*2e-6f-(f8(qv(TO,K)-po)*f8(qv(TP,qI)-pp)-f8(qv(TP,K)-pp)*f8(qv(TO,qI)-po))*cf;if(Hp)td+=pf*f8(qv(Jn,qO)-qv(Jn,qG)Jh st){ok&=td+sc>gz;td+=st*(w3(x1,y2,f1)+w3(x2,y3,f2)+w3(x3,y1,f3)-w3(x1,y1,l1)-w3(x2,y2,l2)-w3(x3,y3,l3));}*Yn(wk+t)=td;z9[t>>3]=te(ok&(td>gz));}}Qg;t<ns;t+=8){for(D f=z9[t>>3];f;f&=f-1 L wk[t+Ur(f)]<=E(j7)-1e-6f)M Yr q=t+Ur(f),i=ci[q],j=cj[q],k=ck[q],a=I K7,b=V K7,qG=I a,k),qO=V b,k),qM=a+b+k-qG-qO;Yr xi=i?qK[i-Kl,yi=i<N?qK[i]:N,xj=j?qK[j-Kl,yj=qK[j],xk=k?qK[k-Kl,yk=k<N?qK[k]:N;C ll po=TO[i],pp=TP[i];qw h;h.a=qG;h.b=qM;h.c=qO-1;h.dC=(TO[k]-po)*(TP[j]-pp)-(TP[k]-pp)*(TO[j]-po);Zj e1=qd[xi][yj],e2=qd[xj][yk],e3=qd[xk][yi],A=e1+e2+e3,qC=Vj[xi]+Vj[xj]+Vj[xk];h.pl=S(A&Yw-S(qC&Yw;h.pn=S(A Vo-S(qC Vo H td=j6+h.pl*Xs-.000002*h.pn-h.dC*Kh;S d=w.zi(h)H b9=0;if(zv.zj L td+qa*d+.72*z7<=j7)M td+=b9=zv.wf(xi,xj,xk,yi,yj,yk,e1,e2,e3,Vj[xi],Vj[xj],Vj[xk])T td+qa*d<=j7 Uh p=Js,h,d,Y8 z){U td<=qa*z+j7;}Jh p==w.qy||td<=qa*p+j7 Us ba=j6+xp(s,h,1,qf)+b9;Y j3=ba-qa*p;if(j3<=j7)M array<ll,3>xw{Ux+h.dC,s.Gi+h.pl,s.Ei+h.pn}R ix=q9;Vi ix<=q6&&m6[ix]!=xw)ix++X ix<=q6 J0 j3>0 L vw.m8(s,h,j3)||!ql(s,h))M W db=kl.ja(s,h,g)X q9&&jt){--jt;if(z4(s,w,h,p*qa,Wx(db);Ye}}kl.wh(db);uv(s,w,h,p);Ye}{W n6=Y8 x,S y,Zj e L x==N||y==N)U 0.;Y q=Wv U1 q-(e&Yw*Xs+Hk*((e Vo*.001);}H c3=V{n6(xi,yj,e1),n6(xj,yk,e2),n6(xk,yi,e3)});j3+=I wj,wc*c3)X j3<=(p5?Xw:qk)Uh x=qK[qG],y=qK[qO-1]X nq-f5[x][y]<vi)j3-=we*z7;if(j3<=(p5?Xw:qk)||!ql(s,h)J0 j3>qk L p5)vk=uw,Xw=qk,kj=yp;qk=j3;uw=h;yp=ba;g0=x;g1=y;}X0 h.a!=uw.a||h.b!=uw.b||h.c!=uw.c){vk=h;Xw=j3;kj=ba;}j7=V j7,(p5?Xw:qk)-wj);}}Xa uw.b){b8::wg fo=kl.ja(s,uw,g)X z4(s,w,uw,yp,Wx(fo);Ye}f5[g0][g1]=nq;if(vk.
b&&!ku){ku=Ka b8::wg fo=kl.ja(s,vk,g)X z4(s,w,vk,kj,Wx(fo);Ye}}}}qw n7;n7.a=Va;n7.c=X4;n7.b=n5[1];n7.dC=-V8;n7.pl=-m.pl;n7.pn=-Qz;uv(s,w,n7,-v);m9={xt,vw.at,n0};O}Zx tf{S w4=0,n Q,zs Q;Zy jr(Yc){++w4 Xc Uj=Xl,v=Xp(k+1)X n[u]&&zs[u]==v)n[u]++;Yq n[u]=1,zs[u]=v;}}Y zj Yz Q7 n[a]&&zs[a]==b?Jm Y(n[a])/V w4,1)):0.;}}xr;Zx wl{using dd=Zn;Kc qQ=3841,qL=8192,K=12288,qI=4096;Zx Arc{X7 v,kh;Hn df{S hr,qr;Y wk;Hn ht{dd xw;S tj;ll yr;dd rh;Hn Map{ht v5[qQ+1]R qm=Jl jg[qL]={};Xv W5[4][qI],qr[4][qQ+1];Zy x4(){qm=0;Uv(jg,0,Y1(jg));Uv(W5,0,Y1 W5)Qu qj(dd x){D g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Vi jg[g]&&v5[jg[g]].xw!=x)g=(g+1)&(qL-1)U1 g Qu jh(dd x,dd rh=0 J&i=jg[qj(x)]X!i){i=++qm;v5[i]={x,-1,0,rh}P b=0;b<4;b++Kf&w=W5[b][(rh>>(b*12))&(qI-1)];qr[b][i]=w;w=i;}}U i;}}tk[2];df g3[2][K];Arc tl Q[K];Xv p[qQ]Q;dd xw Xk,w9[qQ],tag Q,tn[qQ]R n=Jl size=3840;Y q4=0.283,qr=q4;wl(){RNG r(93979)P z=0;z<512;z++){xw[z]=(Kg&~511ull)|z;if(z<505)tag[z]=Kg&~(dd(qI-1)<<((z&3)*12));}}Zy ni(Yc,Y qz L qz<qr||n>=size||n>=qQ-1)U;X3(F.Vg,N,p K5);qr+=(.985-q4)/size Wt uy(Z4,Y kg,S ys=0,Y qf=1.){X3(F.Vg,N,p[n])R r=n+1-ys Y2(w9,r,0)Y2(tn,r,0);Map*x=tk,*y=tk+1;df*u=g3[0],*v=g3[1];x->x4();x->v5[x->jh(0)].tj=0;u[0]={N,-1,0}H j4=Wg;Y qk=Q1;S end=-1,hu=-1;Y zq=0;W w=[&]Yz{Zj h=qd[a][b]U1(h&Yw*j4-(h Xz;}R by[qQ]Xc L!(k&3)&&Z5>kg)Yv y->x4()P j=0;j<r;j Q6 v=p[j+ys][k];w9[j]^=xw[v];tn[j]^=tag[v];by[j]=y->jh(w9[j],tn[j])Qu q=Jl bz=Xl,y7=k?F[k-Kl;zq+=w(y7,bz)Wz[k]*jc[bz]*qx*qf;Z h=1;h<=x->qm;h++){ht&xh=x->v5[h]X xh.tj<0)M Z b=0;b<4;b++)Z t=y->W5[b][(xh.rh>>(12*b))&(qI-1)];t;t=y->qr[b][t]){dd q5=xh.xw^y->v5[t].xw;S z=q5&511 X(z&3)!=b||z>=N||q5!=xw[z]||lo[z]>k||hi[z]<k Us ba=-1e30;S arg Yu i=xh.tj;i>=0;i=u[i].qr W0 f=u[i].wk+w(u[i].hr,z)X f>ba)ba=f,arg=i;}ba-=xh.yr*jc[z]*qx*qf;ht&to=y->v5[t];to.yr=xh.yr+qR[z]X q>=K)M tl[k][q]={(X7)z,(X7)arg};v[q]={z,to.tj,ba};to.tj=q;if(t==by[r-1]J zs=k+1<N?F[Vc:N;Y f=ba-zq+w(z,zs)-w(bz,zs)X f>qk)qk=f,end=k,hu=q;}++q;}Xa!q)Yv Ui(Q8;Ui(x,y)T end<0)U;W p6=F;Yd=end;k>=0;k--Kf a=tl[k][hu];hu=a.kh;p6[k]=a.v T zm(p6)&&d8(p6)>s.qD()+Q1 L x0(p6)<=qP)s.x4(p6),U2 X0 qf<2.5&&Z5<kg)uy(s,kg,ys,qf==1.?1.5:2.5);}}};B wl fp;Zx Flow{Zn wm Q[8]={};Xv kh Q={},vc Q={}R wn=Ws uv=1.,hv=1.,uz=1.,u0=-1.;Zy p7(Yc,Y qs J hw=0,jh=0,g4=0 Xc Uj=Xl,v=k==Wn?N:F[Vc;Zn&jg=wm[u][v/64],h=Jj(v&63);hw+=v!=kh[u];jh+=!(jg&h);jg|=h;g4+=I 12,abs(vc[u]-k));vc[u]=k;kh[u]=v T++wn==1)U;Y z=hw+.03*N;uv+=.2*Q4(hw)/N-uv);hv+=.2*(jh/z-hv)H tq=Xu g4/(9.*z)-(1.23-.46*qs),-.55,.55);uz=exp(0.5625*tq)H n9=hv;if(u0<0&&qs<js&&qs>=.18&&n9<0.07){u0=qs;js=qs;}}}vx;Zx ts{S yt=1,cb=12,g5=5;S g6=2048,um=5;Y w5=.35,q4=.28;Zx tt{ll q8;Y xw;S mg,j3,g7,q5;Hn hx{tt a[16]R n,cd;Zy c2(tt q J j=n++;Vi j&&a[j-1].xw<q.xw)a[j]=a[j-1],--j;a[j]=q;}Hn bc{qw m;S hy=0,q5=Ws zo=0,xw=0;};Xg ce(Y amp,D uk,S u,Kq amp*wb[((uk^D(u*509+v))*0x9e3779b9u)W9];}Yg cg(Yc,C qb&w,S h,Kr,Y xe,Y bd,D uk,bc&p6){hx x9[41],zx[41]R wo[2]={};X8 j4=Wg Jz dh=jv+s.G>=1.;Yr f=F[h-1],t=F[h];D z8=qd[f][t]P zb=0;zb<2;zb Q6 n=zb?N-h:h;W ch=zb?zx:x9;Z vl=0;vl<=I n-1,cb);vl Q6 i=zb?h+vl:h-vl;S u=zb?Vb:Wd X Ua(u,h-1+zb)>8||(!vl&&yt==2))M W&q=ch[wo[zb]];q.n=0;q.cd=u X!vl)q.c2({0,0,h,0,0,0});Yq Z jj=1;jj<=I n-vl,g5);jj Q6 c=zb?i+jj:i-jj;qw m;Va=zb?h:c;Vw=i;X4=(zb?c:h)-1 X!ql(Xq)Yv S q5=Js,m,J2,[]Vk{O}Jh q5==w.qy Uh p=c?Ke-Kl,d=c<N?Ke]:N;D vb=qd[p][d]+qd[Wd][Vb];D x8=zb?qd[p][t]+qd
[Wd][d]:qd[p][Vb]+qd[f][d]R g=S(x8&Yw-S(vb&Yw,r=S(x8 Vo-S(vb Vo;ll dj=(Yj[Uk]Wz Qh*(Yp[i]W7[Va])-(Yp[Uk]W7 Qh*(Yj[i]Wz[Va]);q.c2({dj,g*j4-r*.000002-dj*Kh-q5*qa,c,g,r,q5})T q.n)++wo[zb];}}Qk<wo[0];a++)Z b=0;b<wo[1];b++Kf&x=x9[a]J9&y=zx[b]R u=x.cd,v=y.cd X(u==f&&v==t)||(yt==3&&u!=f&&v!=t))M D e=qd[Vq R g=S(e&Yw-S(z8&Yw,r=S(e Vo-S(z8 Vo H tu=g*j4-r*.000002+xe;Y tv=ce(bd,uk,Q8 H vm=Qx;Z8<x.n;U5{W&l=x.a[i]X dh&&l.xw+y.a[0].xw<vm)Yv Qj<y.n;j++Kf&z=y.a[j]X dh&&l.xw+z.xw<vm)Yv qw m;Va=l.mg;X4=z.mg-1;Vw=U7+1;m.j=X5;m.pl=g+l.j3+z.j3;Qz=r+l.g7+z.g7;V8=l.q8+z.q8;S q5=l.q5+z.q5;Y d=Wa,qf)-qa*q5;if(d+xe<=0 Us q0=d+xe+tv;if(q0>p6.xw)p6={m,h,q5,d,q0},vm=Qx;}}}U p6.hy!=0;}Xf dk(Hw bc&p6 Kf&m=p6.m;S h=p6.hy;W b=F.Zz X Vw<h)rotate(b+Va,b+Vw,b+h)X m.j>h)rotate(b+h,b+m.j,b+Uk);J3 Uq);w.jr(s,m,p6.q5);}Yg g8(Uo J h=1+Xe(Wn)X xg&&Xe(8)<um)h=I Wn,Yk[Qw]+1);bc a;D uk=Kg X!cg(s,w,h,Ut,vf[uk&4095]/zp,w5/zp,uk,a))O dk(s,w,a)X!Hp)U2 Ye}};Xf jo(Yc){Qk<N;++a){y8[a]=-1e9;Z c:za[a])y8[a]=V y8[a],sv(a,c)Vf(a,c)-k5*vu[c]);}}Xf cl(Z4,qb&w,D qe){xf=!xf;Ui(qR,jc);Ui(km,xv);Ui(kw,ko);reverse(ud.Zz,ud.Qb);Xb J l=lo[i];lo[i]=Wn-hi[i];hi[i]=Wn-l;y4[i]={S(qR Qh,Qs};Ui(pw[i],vu Qh;xc[i]Yu j=0;j<i;j++){Ui(SR[i*N+j],SR[j*N+i]);Ui(jm[Vr,jm[j]Qh;Ui(bu[Vr,bu[j]Qh;Ui(qo[Vr,qo[j]Qh;Ui(f5[Vr,f5[j]Qh;}}Qg;t<Xr;t Q6 a Q Y2(a,N,-1)P Z3{S v=X9[t]X v>=0)a[v]=u;}W6 X9[t]=a[u];}qg.v1()J9 g9=[&](qc&x){reverse(x.p.Zz,x.p.Qb);x.Un;};Ui(zd,zh)X xr.w4){tf mj{};mj.w4=xr.w4 Y2(mj.zs,N,-1 Vu a Q6 b=xr.zs[a]X b>=0)mj.zs[b]=a,mj.n[b]=xr.n[a];}xr=mj T vx.wn J vb Q Y2(vb,N,N Vu a++){vb[vx.kh[a]]=a;vx.vc[a]=Wn-vx.vc[a];}X3(vb,N,vx.kh Vu a++){vx.wm[a][N/64]&=~(Jj(N%64))P b=0;b<a;b++Kf&x=vx.wm[a][b/64]J9&y=vx.wm[b][a/64]X((x>>(b%64))^(y>>(a%64)))&1)x^=Jj(b%64),y^=Jj(a%64);}}}g9(s);g9(xq);w.x4(s)Xc)Jn[Vc=Jn[k]+w.qO[k];Z8<fp.n;U5 reverse(fp.p[i],fp.p[i]+N)R dm Q,dn Q;W6{S a=Qf,b=We P v:km[u])a=V a,X5+1)P U8)b=I b,X5-1);dm[u]=a;dn[u]=b;}X8 wf=.47,dis=.65,q8=.72;W6 Z Vl v++)if(qo[Vq>-100. J i=U7,j=X5;W wp=Y8 a,Jk,S d J q3=k-(d<k)H ye=Y((Yj[k]Wz[d])*jc[a]-(Yp[k]W7[d])*qR[a])*qx;S kf=V 0,V dm[a]-q3,q3-dn[a]))U1 q8*Xu ye,-.4*z7,2.*z7)+dis*z7*Jm.24*kf);}H hd=I wp(u,j,i),wp(v,i+1,j));qo[Vq=sv(Q8*s.qn-Hk*rv(Q8-.075*bu[Vq-wf*(hd+z7*.55*abs(i-j)/N);}jy(H7);s.Un;xq.Un;jo(s);k7(s);}Kc v6=32,wq=5;Y9 Y w6=.29,tw=1.3;Wj hz(Uo Uj=Xe(N)X xg&&Xe(3)Ji)u=Qw R Hg(Xe(3)Ji&&nr[u]){v=u;u=Wb,5))]Qu b=U7+1,c=X5 X b+2>c)Wk l=I b,1+Xe(wq)),q=I N-c,1+Xe(wq)Jh Xe(2))l=zh[u]X Xe(2))q=zd[v]R a=b-l,d=c+q;if(a<0||d>N)Wk fm=V{b+1,Qf-4,Wc-5}),fn=I{c-1,We+6,U6+5}Jh fn<fm)O ll qG=Wp,qB=Yj[d]Wz[c],qK=Wq,qJ=Yp[d]W7[c]R Vd[d-1],i=a?Ho-Kl,j=d==N?N:F[d],f=F[b],t=Ke-1];D jh=qd[i][f]+qd[t][j]+qd[Vq;D sub=Vj[i]+Vj[u]+Vj[t]+Vj[y]H uq=tw/zp;Y qk=0;ts::bc p6;Z h=fm;h<=fn;h Q6 k=F[h-1],z=F[h];D A=jh+qd[k][x]+qd[y][z],B0=sub+Vj[k];qw m;Jr=b;m.j=c;X4=d-1;m.pl=S(A&Yw-S(B0&Yw;Qz=S(A Vo-S(B0 Vo;V8=(Yj[h]Wz[b])*qK-(Yp[h]W7[b])*qG+(Yp[c]W7[h])*qB-(Yj[c]Wz[h])*qJ;Y kj=vf[Kg&4095]*uq;Y ri=m.pl*Wg-Qz*2.e-6-V8*Kh+kj;if(ri+qa*J2<=qk)M qw p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;W no=[]Vk{O}R x9=Js,p,w.zi(p),no)X x9==w.qy Uh zx=Js,p2,w.zi(p2),no)X zx==w.qy Us q5=Wa,qf)+kj-qa*(x9+zx)X q5<=qk||!ql(s,p)||!ql(s,p2))M qk=q5;p6={m,h,x9+zx,q5,q5}T!p6.hy)O ts::dk(s,w,p6)X!Hp)U2 Ye}Zx Drift{X7 h0[32]Q;S at=Ws tx=-1;Y p7(Yc,S n,Y bg,S jw,Y vn,Y jl J v7=0,xt=at++%n;Xb Uj=Vb,v=Xp(i+1);v7+=h0
[xt][u]!=v;h0[xt][u]=v T at<=n)U 1.;Y v8=(v7+.05*N)/(jw+.05*N)H bz=(N*(1.-exp(-vn*8192*n*.46/N))+.05*N)/(bg+.05*N)H rel=Xu v8/bz,.35,2.5)X tx<0)tx=rel;tx+=.17*(rel-tx)U1 pow(tx,jl);}}ty;Zx Purse{Y c Q,p Q,ea Q,bb Q;Zy x8(){X3(pw,N,ea);X3(vu,N,bb);X3(pw,N,c);X3(vu,N,p)Wt tz(){X3(ea,N,pw);X3(bb,N,vu)Wt cm(Yc W0 xx=.05;Y us=.92;Y kn=.1;Z i=1;i<N;i++Uj=Wd,v=Vb;D q=qd[Vq H cn=(q&Yw*Xs-(q Xz;Y c5=cn-c[u]-p[v]H d=xx*Xu c5,-z7,z7)H r=.5;c[u]+=r*d+kn*xx*(ea[u]-c[u]);p[v]+=(1.-r)*d+kn*xx*(bb[v]-p[v])Jy y=0;Xb){pw[i]=ea[i]+us*(c[i]-ea Qh+y*.5;vu[i]=bb[i]+us*(p[i]-bb Qh+y*.5;}}}vo;Zx h2{Y vp=-0.9926;Yg cp(Ya,Y ri,Y xe,Y qz,Xx yu,Yg h3,C qb&w,Y qa L ri+xe<yu-1.78*z7)O W jb=Kz=qd[x][y]K0)/z7;};Yf=Uk;Y d0=jb(a-1,b),d1=jb(b-1,c),d2=jb(c-1,a)H h=V{d0,d1,d2}),g=d0+d1+d2-h-I{d0,d1,d2})H q=(ri+xe)/z7;Y xw=(0.37025)*(1.)+(0.1487)*(qz)+(1.2146)*(1./(zp*z7))+(0.09235)*(Jm xe/z7))+(0.4611)*(I 2.,q))+(0.2091)*(h)+(-0.895)*(g)+(-0.2493)*(Xu V8*Kh/z7,-1.,1.))+(-0.46725)*Q4(qz>=js))J9 w1=Kz=Vj[x]K0)/z7;}H p0=w1(a-1,a),p1=w1(b-1,b),p2=w1(c-1,c);xw+=(1.4348)*(V{p0,p1,p2}));xw-=(0.273175)+.9926;Yg t1=xw>=vp;vp=Xu vp+.0022*(t1-(.72*(.45+qz))*h3),-6.,2.)U1 t1;}}bh;Zx rj{Kc ji=8;S at Q,yv=0,n=0,vj Q;qc w0;qb bi;Zy ju(S u L u>=0&&at[u]!=yv)at[u]=yv,vj K5=u Wt cq(V9&r){++yv;n=0;ju(xg&&!(ji&Jx?Qw:Xe(N))R ux=I N,ji&1?8:ji&2?55:20)X ji&4 J l=Xu Yk[vj[0]]-Xe(ux),0,N-ux)P j=l;j<l+ux;j++)ju(F[j])U1;}Qg;n<ux&&t<n;t++Uj=vj[t],a=U7,v=Xp(a+1)X ji&8){ju(v);ju(Xp(a-1));}Qj<3;j++L K6 J y=ps[24*u+Xe(I 6,K6))]Xy;ju(Xp(Yk[y]-1))T v>=0&&nr[v])ju(Wb,6))])T Xr J y=X9[Xe(Xr)]X y>=0)ju(Xp(Yk[y]-1));}}}Yg jz(V9&r,Qy Uj=vj[Xe(n)],i=U7+1,j;if(i<N&&nr[Vb]&&Xe(2)J v=Vb;j=i;i=Yk[Wb,7))]]+1 U4{S Hg(Xr&&Xe(6)Ji)v=X9[Xe(Xr)U9 j=X5 T i==j||i==j+1)O Yg zb=Xe(2)R jj=Xe(2)?1:Xe(2)?1+Xe(5):zb?zd[F[j]]:zh[Wd]X i<j){Va=zb?i:V 0,i-jj);Vw=zb?j:i;X4=(zb?I j+jj,N):j)-1 U4{Va=j;Vw=zb?I i-1,j+jj):V j+1,i-jj);X4=i-1 T Vw==Va||Vw>X4)O z5(Xq;Ye}S f4(Uo,Y qt){cq(s,r)R t2=ji&16?256:ji&64?4096:1024;S wr=0,p8=0;w0=s;bi=w;W jm=[&](){U s.qD()-qa*Hp-(qf-1.)*Ux*qx;}H Jg=jm()H vb=z2;Z7<t2;++k L!(k&255)&&Z5>qt)Yv Y t=(ji&128?.95:ji&256?2.85:1.78)/zp;t*=V.12,1.-Y(k)/t2);qw m X!jz(s,r,m)Uh zi=J2 H xl=Wa,qf)H j6=xl+vf[Kg&4095]*t X!(ji&512))j6+=zv.jh(Xq X j6+zi*qa<=-(ji&1024?.6:.28)*z7||!ql(Xq Uh d=Js,m,zi,[]Vk{O}Jh d==w.qy J0 j6>d*qa L vw.m8(s,m,j6-qa*d))M uv(s,w,m,d)U4{z2=t*vh;q6=vg X!z4(s,w,m,j6,Ut,q6))M}++wr;Hv X!Hp)qp(s)H q=jm(Jh q>Jg){w0=s;bi=w;p8=wr;Jg=q;}Xa!(ji&2048)||!wr){s=w0;w=bi U4 p8=wr;z2=vb;if(p8){Hv;}U!!p8;}}j8;Xg eb=.5;Xf cr(Z4,RNG&zg,Y qt,Y w5=Ue,Y mu0=Hj L w5>.5&&N>=50)jq(Ue/V Ue,jv+s.G));vo.x8();zv.x4()H vq=.12;X8 ec=0.11,t3=1,t4=0.982,CH=0.059,h4=.058;Yr yt=1,kk=4,um=6;X8 ct=1.82,w7=.35,h5=0.747;gm=2;gn=.6;Y qq=1./pk;je=29000/(qq*100+Hk);Uc){xc[i]Yu Z2++j)jm[Vr=S(je*(qq*sv(K7-Hk*rv(K7));}je*=qx;X8 ed=0.874,m0=1.4,rho=.27,cu=.05;Y tx=-1;S u1 Q;Xb)u1[Vb]=Xp(i+1)R t5=8;Yr ee=256;b3=1.18;v3=1;gs=7;b4=5;if(N>=50)for(Y&d:wb W0 u=(Vn(1048576)+.5)/1048576.;d=-log(-log(u));}wc=.82;m4=.34;m5=.7;z7=Uu;vg=12;vh=1.63;b6=30;m7=5;js=.039;X8 cv=0.76,ef=1,bj=1.5;Yr ml=8;we=.30;vi=3;X8 eg=2.52;np=m7;if(np&&N>=50)zu()H qs=0;X8 h6=eg*1.875,dq=.018;Yr eh=7;uu=4;p4=6;my=4;mz=he;Z8<4096;U5 vf[i]=-log((i+.5)/4096.);gb=13;py=4;mv=2;he=6;mw=6;gc=1.5;y7=.06;gg=.05 Jz t6=N>=20,q1=w5>0.5;if(q1){Xr=qg.qj=0 Y2(zd,N,1)Y2(zh,N,1)Jy zl=0.001+
38.0*I 0.01,s.qn)H T0=t6?zl*(q1?0.38:0.135):w5*k8(s,zg,1)H h7=t6?zl*0.055:T0*1e-4;Y zp=Ue/T0,h8=Hj;long zs=Ws q4=Z5 X w5>.5)q4-=eb/(1-eb)*(qt-q4)H cw=Ue/V 1e-9,qt-q4);U2 long zr=0,q7=0;qb xz;qc ei;Y t7=Ym;S ej=0 Zh C W&jg:xv)ej+=S(jg Y7);C D qe=N<50?0u:(4*ej<N?6:13);Yr fq=15-yt;if(qe)mt(qe),s.Un;F.reserve(N+16);Yg j9=Qc&&Ux<=qP;if(j9){fill_n(xz.zn,N,4);xz.x4(s);xz.xa=Ka W6 if(Qf||We!=Wn)xz.xa=Zo}Y p9=Ue;S zw=0;X8 ek=(Qc)?j2(s):Hj;Y qa=Hj,qf=Ue;W ka=[&](){j9=Zo if(!Wo)U;W p=ph(F)X zm(p)&&x0(p)<=qP)s.x4(p);Yq s=xq;Wo=0;U2}R ua=0,h9=0,em=Ws v9=.625;Y wt=.385;constexpr Y sa=.92,t8=1.1,t9=.28;constexpr S bk=15;RNG yw(zg.s^0xd6b88aa9476ULL);B ts bl;RNG fa(zg.s^0xabb195c18ULL)Zh;;q7++L(q7&255)Ji W0 t=Z5;nq=1+vi+S(q7>>10)Jd*cw;qs=qz;vg=qz<.44?12:12;t5=qz<.42?10:11;mv=3+(qz<.45?-1:1)*1;if(j9&&qz>=wt&&qz<.956&&!(q7&16383)){wt+=.25;vq=qz;vo.tz();cl(s,xz,qe);z3.xt();vo.x8();t7=-1e20;W fb=[](W jg J kh Q Y2(kh,N,-1);Xb)if(jg[i]>=0)kh[jg[i]]=i;X3(kh,N,jg);};fb(u1);Z7<I bk,ty.at)V3 fb(ty.h0[k])T j9&&qz>=vq){vq=qz+.052;if(qz>=.12&&qz<.959)zv.jr(s,qz);Yq zv.zj=0. T j9&&j8.ji&&qz>(j8.ji&4096?.58:.12)&&qz<.958&&!(q7&(j8.ji&8192?4095:j8.ji&16384?32767:16383))){zr+=j8.f4(s,xz,yw,zp,Ut,qt)T j9&&qz>=w6&&!(q7&(v6-1)))Qj<V 1,256/v6);j++)zr+=hz(s,xz,zg,zp,Ut)X j9&&bl.yt&&qz>=bl.q4&&qz<.982&&!(q7&(bl.g6-1))&&bl.g8(s,xz,fa,zp,Ut))++zr;if(Qc&&qz>=.08+xr.w4*.15)xr.jr(s)X Qc&&!(q7&16383))vx.p7(s,qz)X Qc L!fp.n&&qz>=fp.qr){vo.tz();jq(s.qn);jy(H7);vo.x8();}fp.ni(s,qz)T Qc&&qz>=v9&&qz<.975&&!W2){v9+=.085;qc b=xq;Y f=k9;fp.uy(b,qt,V 0,fp.n-960)Jh k9>f+Q1&&k9-s.qD()+qa*Wo>(qf-1)*(xq.q8-Ux)*qx){s=xq;s.Un X j9){Wo=0;xz.x4(s);}}Xa N>=20&&(q7&16383)Ji L!q7||(q7&Xn==0)jo(s);k7(s)T qe L qz>=.03 L!(q7&4095))vo.cm(s)T K8)ke(s,zg)X q1&&(q7&4095)Ji W0 f=s.qD()-qa*Wo;if(f>t7){ei=s;t7=f T(q7&(z3.x6?32767:Xn)Ji L z3.x6&&Xr==16 L!(ua%8))qg.qj=12+em++%4;X0!(ua%2))qg.qj=6+h9++%6;Yq qg.qj=ua/2%6;}ua++;qg.ni(ei,t7);z3.xt();t7=Ym;}Xa(q7&511)Ji Uj=U3 q7>>8)%N);mp(s,u);mp(s,(u+1)%N);ut(s,u);ut(s,(u+1)%N);ms(u,qe);ms((u+1)%N,qe)T q1)qf=Ue+w7*ek*V Hj,Ue-qz/h5);X0 mu0>Hj)qf=Ue+mu0*V Hj,Ue-1.2*qz)T j9 W0 u=qz/t4;if(u>=Ue)ka();Yq{if(q7&&!Wo)++zw;if(q7&&K8){p9=Xu p9*exp(.10*(CH*.18-zw/32.0)),.04,4.0);zw=0 X!xz.xa&&(q7 Xy)Ji)xz.nl(s);}qa=zl*.075*.25*p9*pow(2.0/.075,u*u);}Xa t6&&q7&&K8 W0 sb=(zr-zs)/8192.0;Y en=qe&&q1?h4:0.01;Y vn=ct*(qe?1.2:Ue)*(q1?0.019:0.003)*pow(en,qz*(1+ec*(1-qz))*t3)R ub=0;Xb J&h=u1[Vb],v=Xp(i+1);ub+=h!=v;h=v Jy bg=N*(1-exp(-m0*vn*8192/N))H v8=ub/(bg+.02)X Qc){v8*=vx.uz;if(qz>=t9)v8*=t8*ty.p7(s,bk,bg,ub,vn,sa)T tx<0)tx=v8;tx+=(v8-tx)*rho;Y xx=Xu-cu*log(.025+ed*tx+(1-ed)*sb/(vn+1e-6)),-.06,.06);h8=Xu h8+xx,-1.8,Ue);zs=zr;}zp=Ue/(T0*pow(h7/T0,qz)*exp(h8));}z2=vh/zp;qw m;Y zq=-1;if(qe&&q7%ee==0 L!m3(Wf,zp,qf,j9?qa:0,zq))M}X0 qe&&(zg.s>>60)<(D)yt L!((zg.s&7)?gp(Wf,kk,um):r8(Wf,kk,um)))M}X0 qe&&U3 zg.s>>60))<yt+fq L Vk(zg.s>>48&15)<t5 L!fan(Wf,zp,Ut*I 10,Wo),zq))M}X0!gl(Wf))M}X0!jz(Wf,qe)Us d=Wa,qf)X j9){d+=zv.jh(Xq R vb=xz.zi(m)H xe=Je;W fc=[&]Q4 yu L Vy||qs<dq)U;Y u2=xe*(eg+qs*qs*h6)X qs>=js+.01&&d+u2<=yu&&U3 zg.s>>34)&15)<ml L d+u2+bj*z7<=yu&&d+xe+1.78*z7<=yu)U;W jb=Y8 a,S b L a<0||b>=N)U 0.;S Vd[b];Zj e=qd[x][y]U1 Wv-(e&Yw*Xs+(e Xz;}H c3=V{jb(Va-1,Vw),jb(X4,Va),jb(Vw-1,Uk)});u2=ef*u2+cv*c3 T bh.cp(s,m,d,xe,qs,zp,qf,yu,d+u2>yu,xz,qa)&&ql(Xq){q6=qs>=js?vg:0;if(z4(s,xz,m,d+xe,Ut,q6)){Hv;++zr X!Wo
)U2}}}X d+xe+qa*vb<=0){fc(0);M}W x7=Y8 x){U d+xe<=qa*x;}R q5=xz.xl(s,m,vb,x7)X q5==qb::qy||x7(q5)L!Vy&&qs>=dq J z0=F[Va],z1=F[Vw]R pay=xz.xa?0:xz.qo[Va]*xz.qu(z0,Va+Uk-Vw)+xz.qo[Vw]*xz.qu(z1,Va);fc(qa*(pay-vb));}M}if(vw.m8(s,m,d+xe-qa*q5)J0!(Vy==2?un(Xq:Vy?x5(Xq:ql(Xq)L!Vy&&S(zg.s>>50&15)<eh&&hf(s,m,xz,xe,Ut,zg)){zr++X!Wo)U2}M Xa!Vy){Yg eo=Zo if(qs>=js&&qs<=.953&&d<qa*q5){q6=vg;eo=z4(s,xz,m,qa*q5,Ut,q6)T!eo)uv(s,xz,m,q5)U4{zz(Xq;xz.jr(s,m,q5);}Hv U4{if(d<0&&d+(Je)<=0 J0!xo(Xq)M zz(Xq;}zr++X!Wo&&(d>0||j9||qf!=Ue)&&Ux<=qP)U2}vo.tz();ka();U2 xg=0;}B uint16_t u3 Q5;Xh kb=0;Q3 ds(Jo b L a<0||b<0||a>=N||b>=N||!kb)U Hj;U I Ue,Y(u3[a][b])/kb);}LX Xf fd(Z4,Y qt){Yo>pd(N),u4(N);Yg kc=Ka Vi kc&&Z5<qt){kc=Zo Qk<N&&Z5<qt;a++)Z jj=1;jj<=4;jj++)Z se=0;se<2;se++)Z d=1;d<N;d++){qw m;Vy=0;if(se==0){Jr=a+jj;X4=Vw+d-1 U4{Vw=a;X4=a+jj-1;Va=a-d T Va<0||X4>=N||Vw>X4)Yv z5(Xq X Wa)>Q1&&xo(Xq){zz(Xq;kc=Ka}Xa Z5>=qt)Yv Uc J fs=N,lp=-1;Z v:xv[Vb])fs=I fs,X5)P u:km[Vb])lp=V lp,U7);pd[i]=fs;u4[i]=lp;}Qk+2<N&&Z5<qt;++a J x=Ho],sg=I{Wn,hi[x],pd[a]-1})P c=a+2;c<=sg;++c J y=Ke]X lo[y]>a||u4[c]>=a)M qw m{};Vy=1;Jr=-1;X4=c;v0(Xq X Wa)>Q1&&jx(Xq){zz(Xq;kc=Ka Yv}}}}U2}Xf ft(qc&xm,Uw&vz){qc xn;xn.x4(vz);Yg fe=xm.q8>qP?xn.q8<xm.q8:xn.q8<=qP&&xn.qD()>xm.qD()+Q1;if(fe&&zm(vz)){xm=std::move(xn);qp(xm);}}HX AI VF si(Uy s){VF a[4];Z8<4;U5 a[i]=Yh(s[2*i],s[Ja{0,8,1,9,4,12,5,13})+Yh(s[2*i],s[Ja{2,10,3,11,6,14,7,15});Z8<2;U5 a[i]=Yh(a[2*i],a[Ja{0,1,8,9,4,5,12,13})+Yh(a[2*i],a[Ja{2,3,10,11,6,7,14,15})U1 Yh(a[0],a[1],VI{0,1,2,3,8,9,10,11})+Yh(a[0],a[1],VI{4,5,6,7,12,13,14,15});}AI Zy bn(E*o,Xi*t,Yr*ix,S n){Z8<n;i+=8)*Yn(o+i)=(VF)qv(t,*(Wl*)(ix+i));}AI VF sj(VF x){x=x>80.f?VF{}+80.f:x;x=x<-80.f?VF{}-80.f:x;VF t=x*1.44269504f;VI n=Ys(t+200.5f,VI)-200;VF r=(t-Ys(n,VF))*.693147181f;U(VF)((n+127)<<23)*(1+r*(1+r*(.5f+r*(.1666667f+r*(.0416667f+r*.0083333f)))));}AI VF sm(VF x){VI i=W1 x;VF m=(VF)((i&0x7fffff)|0x3f800000),t=(m-1)/(m+1),q=t*t;U Ys((i>>23)-127,VF)*.693147181f+2*t*(1+q*(.33333333f+q*(.2f+q*.142857f)));}AI E hs(VF s){U s[0]+s[1]+s[2]+s[3]+s[4]+s[5]+s[6]+s[7];}AI E hm(VF s){E x=s[0]P i=1;i<8;U5 x=V x,s[i])U1 x;}Zx xu{E ep=50;Kc qH=511;Qd qS Xk Xk,qF Xk Xk,vr Xk,es Xk,el Xk,fu Xk,qQ[512*K3;E*al,*be,*g,*z8,*tm;Uz dw;S KS=0,K=0;Yt)S ra Xk,ca Xk H ff Q,er Q,xy=10,ki=1,zy Q,rn Q,qN[Hm,qJ[Hm,mu=1,cx=0,t0=Jl et=0,qj Q,k0=-1;Yo>in[Hm,kq[Hm;Zx sn{S a,b;Uz f,h;};Zl<sn>pr;Uz eu,ew;S fg[Hm;Zy fh(Yr*p){qN[0]=0 Xc)qN[Vc=qN[k]+qR[Ul];qJ[N]=0;Yd=N;k--;)qJ[k]=qJ[Vc+jc[Ul]Wt bo(Y b){xy=b;Uv(qS,0,Y1 qS);Xi c=xy*.01,d=-Hk*xy/ki;Xb){Qd x Xk P j=0;j<512;j++)x[j]=-80;Z Zr x[j]=c*H3)-b;Z Z2 j+=8)*Yn(qS[i]+j)=sj(*Yn(x+j))P j=N;j<512;j++)qS[Vr=0;qS[i][i]=0;}Z8<512;U5 Qj<512;j++)qF[j][i]=qS[Vr;nh=0 Wt bp(Y qn W0 u=100*qn;Z Zr ff[j]*=ki/u;ki=u Wt q4(Y qn){ki=100*qn;Z7<=N V3 in[k]V4,kq[k]V4 Wm in[Qi].Z1 j),kq[Jq+1].Z1 j);Yo>fr;K=0 Xc){Vz)fr.Z1 Zt)P Um L fr.Xo)Zt=K++;Yq Zt=fr.back(),fr.pop_back();}}K=(K+7)/8*8;KS=K%256?K:K+8;Zm z=Zm(KS)*(N+1);dw.X1 5*z+16,0);E*p=dw.Vg;p+=(-Qt)p/4)&7;al=p;be=al+z;g=be+z;z8=g+z;tm=z8+z;fg[0]Yu Zr fg[j+1]=fg[j]+(Jq-Qi+8)/8*8;eu.X1 fg[N]+8,0);ew=eu;pr.clear(Vu a++)Z b:xv[a])if(hi[a]>=lo[b])pr.Z1{a,b,Uz((hi[a]-lo[a]+8)/8*8,1),Uz((hi[b]-lo[b]+8)/8*8,1)})Y2(ff,N,0.)Y2(zy,N,1.);k0=-1;}E at(Jk,S j)Q7 al[k*KS+Uf*be[k*KS+Uf Wt ex(){X8 u=mu*qx/ki;Xg pt[508],pq[508];pt[0]=pq[0]=0 Xc)pt[Vc=pt[k]+qN[k],pq[Vc=pq[k]+qJ[Vc;fill(ew.Zz,ew.Qb,0.f)J9 jh
=Y8 j,C Uz&v){E*x=&ew[fg[j]]V2 Zq<v Y7;i J1 a;Zw&a,&v[i],Jx;a=sm(a);VF b;Zw&b,x+i,Jx;b+=a;Zw x+i,&b,Jx;}}Zh W&e:pr)jh(e.a,e.f),jh(e.b,e.h)Wm{S l=Qi,h=Jq+1;rn[j]=u*(Q9*(pt[h]-pt[l])+qR[j]*(pq[h]-pq[l]))/(h-l);er[j]=ff[j];Xi*x=&ew[fg[j]];E*y=tm+Zt;Yd=l;k<h V3 y[k*KS]=x[k-l];}Qd a0 Xk,a1 Xk,a2 Xk Y2(a0,512,-1e30f)Y2(a1,512,0.f)Y2(a2,512,0.f);cx=0 Xc){Vz)a0[Uf=-1e30f,a1[Uf=a2[Zt]Yu Um)if(Km>1e-3)a0[Uf=xy*(rn[j]+ff[j]),a1[Uf=xy*u*Q9,a2[Uf=xy*u*qR[j]X k<=k0)M Xi t=qN[k],q=qJ[Vc;VF x=VF{}-1e30f,*b=Yn(z8+U0*m=Yn(tm+k*KS)Jb w=(Yn a0)[i]-(Yn a1)[i]*t-(Yn a2)[i]*q+m[i];b[i]=w;x=w>x?w:x;}E c=hm(x);cx+=c Jb y=b[i]-c;b[i]=sj(y<-ep?VF{}-ep:y);}}}Zy jg(S r){bn(qQ+r*KS,qF[ra[r]],ca,K)Wt ro(S c){Qd t Xk;bn(t,qS[ca[c]],ra,K)P Vt++)qQ[r*KS+c]=t[r]Jy cy(X8*l,Y*gr){++et;Y z=cx;Yr n=K/8,s0=V k0,0)P Z2 j J1 x;Jt x[i]=j+i<N?E(xy*(l[j+i]-er[j+i])):0.f;*Yn(el+j)=sj(x);}Uv(es,0,Y1 es)Y2(ra,512,qH)Y2(ca,512,qH)Wm if(Qi<=s0&&Jq>=s0)es[Uf=el[j],Ki=Kj=j;Z Vt++)jg(r);Yd=s0;k<N V3{VF*Hx*G=Yn(g+U0*b=Yn(z8+U0*e=Yn es,s{}X k>s0||k0<0 L k>s0)V7:in[k])es[Uf=el[j];Xm)G[i]=b[i]*e[i]T k==s0){Xm)s+=Hs=k0<0?G[i]:(Yn vr)[i]U4{Vz)H0+Zt*KS,0,K*4)P Um)Ki=j,jg(Zt);Uy qK=Yn(al+(k-1)*KS)P Vt J1 v[8]={};Xi*m=qQ+r*KS;Xm,m J1 p=qK[i];v[0]+=*Yn m*p;v[1]+=V5+W3[2]+=V5+2*W3[3]+=V5+3*W3[4]+=V5+4*W3[5]+=V5+5*W3[6]+=V5+6*W3[7]+=V5+7*KS)*p;}s+=A[r/8]=si(v)*G[r/8];}Vz)Ha)P Um)Kj=j,ro(Zt);}E t=hs(s);z+=log(t);t=1/t;Xm)Hs*=t;}Z c=0;c<K;c++)be[(Wn)*KS+c]=ra[c]!=qH;Yd=Wn;k>s0;k--){V7:in[k])Ha)P j:kq[k])Kj=j,ro(Zt);Qd ey Xk;VF*A=Yn(be+(k-1)*KS),*x=Yn(be+U0*G=Yn(g+U0*y=Yn ey,s{};Xm)y[i]=x[i]*G[i],Hs=VF{}P Vt J1 b=y[r/8]X hs(b)Ji)M VF c[8]P q=0;q<8;q++)c[q]=VF{}+b[q];Xi*m=qQ+r*KS;Xm,m+=8)Hs+=*Yn m*c[0]+V5+Kn[1]+V5+2*Kn[2]+V5+3*Kn[3]+V5+4*Kn[4]+V5+5*Kn[5]+V5+6*Kn[6]+V5+7*Kn[7];}Xm)s+=Hs;E t=1/hs(s);Xm)Hs*=t;V7:in[k])H0+Zt*KS,0,K*4)P j:kq[k])Ki=j,jg(Zt);}Uv(fu,0,Y1 fu)Wm gr[j]=Km>1e-3?-Km:0,z-=xy*(Km>1e-3?Km*l[j]:0);Yd=s0;k<=N;k++L k>s0)Vz)gr[j]+=fu[Uf,fu[Uf=0;if(k==N)Yv VF*Hx*b=Yn(be+U0*v=Yn fu,s{};Xm)s+=Hs*b[i];E t=1/hs(s);Xm)b[i]*=t;if(k>k0)Xm)v[i]+=Hs*b[i];}U z/xy;}Kc qL=12;Y sH[qL]Q,yH[qL]Q,rH[qL]R nh=Ws uy(S fi,Y so W0 gr Q,d Q,l2 Q,g2 Q,f=cy(ff,gr),c5=0;W ez=[&](X8*a,X8*b W0 s Yu Zr s+=a[j]*b[j]U1 s;}P it=0;;it++){c5 Yu Zr c5+=fabs(gr[j]Jh c5<so||it>=fi)Yv Y aa[qL]R m=I nh,qL);X3(gr,N,d)P t=1;t<=m;t Q6 h=(nh-t)%qL;aa[h]=ez(sH[h],d)*rH[h]Wm d[j]-=aa[h]*yH[h][j]Jy c=.5/xy;if(m J h=(nh-1)%qL;c=1/(rH[h]*ez(yH[h],yH[h]));}Z Zr d[j]*=c;Z t=m;t;t--J h=(nh-t)%qL;Y b=ez(yH[h],d)*rH[h]Wm d[j]+=(aa[h]-b)*sH[h][j]Jy gd=ez(gr,d),mx Yu Zr mx=V mx,fabs(d[j])Jh gd<=0 L!nh)Yv nh=0;M}Y st=Jm 10/xy/mx),f2=Jl tr=0 Zh;tr<8;tr++,st*=.35){Z Zr l2[j]=ff[j]-st*d[j];f2=cy(l2,g2)X f2<=f-1e-4*st*gd+1e-6*fabs(f))Yv}if(tr==8 L!nh)Yv nh=0;M}S h=nh%qL;Z Zr sH[h][j]=l2[j]-ff[j],yH[h][j]=g2[j]-gr[j]H sy=ez(sH[h],yH[h]Jh sy>Q1)rH[h]=1/sy,nh++;X3(l2,N,ff);X3(g2,N,gr);f=f2;}cy(ff,gr)U1 c5 Wt fj(E kn){B E c[K3,d[K3 Wm{E*x=&eu[fg[j]];Xi*a=al+Zt,*b=be+Zt;Yd=Qi;k<=Jq V3 x[k-Qi]=k>k0?a[k*KS]*b[k*KS]:0;}Hq&e:pr){Yr a=e.a,b=e.b;if(zy[b]<=1e-3)M Yr la=lo[a],lb=lo[b],ha=hi[a],hb=hi[b];Xi da=1-zy[a]X zy[a]<=1e-3){fill(e.h.Zz,e.h.Qb,1.f);M}E t=0,u=0,q=da,v=da;Xi*ma=&eu[fg[a]],*mb=&eu[fg[b]];Z7<=hb-lb V3 t+=c[k]=mb[k]/e.h[k];Z7<=ha-la V3 q+=d[k]=ma[k]/e.f[k];Xi ti=t>1e-9f?1/t:0,qi=q>1e-9f?1/q:0;Yd=V ha,hb);k>=la;k--L k<=ha){E&f=e.f[k-la];f+=((ti>0?V 1e-4f,u*ti):1.f)-f)*kn T k>=lb&&k<=hb)u+=c[k-lb
];}Yd=I la,lb);k<=hb;k++L k>=lb){E&f=e.h[k-lb];f+=((qi>0?V 1e-4f,v*qi):1.f)-f)*kn T k>=la&&k<=ha)v+=d[k-la];}}}Zy yx(Y kn){Xg o Q,p Q;Qd a1 Xk={},a2 Xk={}Xc){Vz)a1[Uf=a2[Zt]Yu Um)a1[Uf=Q9,a2[Uf=qR[j];o[k]=Ul=0;if(k<=k0)M VF x{},y{},*Hx*qP=Yn(be+k*KS)Jb w=Hs*qP[i];x+=w*(Yn a1)[i];y+=w*(Yn a2)[i];}Ul=hs(x);o[k]=hs(y)Jy t=k0<0?0:t0;Yd=k0+1;k<=N V3{qN[k]+=(t-qN[k])*kn;if(k<N)t+=o[k];}t=0;Yd=Wn;k>k0;k--){t+=Ul;qJ[k]+=(t-qJ[k])*kn;}}Y dx(S qB,S fi,Y so,E kn W0 e Yu r=0;r<=qB;r++){ex();e=uy(fi,so)X r<qB)fj(kn),yx(.8);}U e;}Hn sp{Ko>Zx St{Zn b[WN];E v,c6,qf;S zs;};Y9 E NO=-1e30f;Qd nt Xk,Oc Xk,BT[64][256],LS[513*K3 R LK=0;D W4 P8[256][8];Xi*LP[513];Uz dy;E mb[513];Zl<Zl<D>>u1;Uz cs,z8;Zl<D>ci,bi,hk;Uz sk,uc;Zl<array<E,1>>dum;Y occ=.8;E eps=1e-4,wbe=1,e0=1;ll bq=0,e4=0,sq=0,e5=0,rp=Ws qk=-1,dz=0;Yo>d3,jf;Y vs=-1;Y kg=0,rs=0,rw=1e-9;S zk=80,RR=1,RS=5;Y RT=3,j9=.3,kn=.6;Uz e6,rq;Qd L1 Xk Xk,L2 Xk Xk;Zy x4(){ftz()P m=0;m<256;m Q6 n=0;Jt if(m>>i&1)P8[m]K5=i Zh;n<8;)P8[m]K5=0;}}Zy pe(C xu&G,S xh){Yr KS=G.KS;e6.Xd(Zm(KS)*(N+2)+8);rq.Xd(e6 Y7);B E y[K3,z[K3 Wm{S l=V Qi,xh-1),h=Jq+1;if(l>=h)M E s=Jl n=0;Yd=h;k>l;k--L k<h)s+=G.at(k,j);E q=I 1.f,V 0.f,s));y[n]=V q,eps);z K5=V 1-q,eps);}Z8<n;i J1 a;Zw&a,y+Hh);Zw y+i,&a,Jx;Zw&a,z+Hh);Zw z+i,&a,Jx;}Xm)e6[(h-i)*KS+G.Uf=y[i],rq[(h-i)*KS+G.Uf=z[i];}}Ko>OX Zy f4(xu&G,S qS){Yr K=G.K,n8=K/8,n32=(n8+3)/4*4;LK=G.KS;K1.mu;u1.X1 N,{}Jh qS>9999){Hq*v:{&cs,&sk,&uc}Kp(10*qS)Zh W*v:{&ci,&hk}Kp(10*qS);}pe(G,0);{Xi c=G.xy*.01,d=-Hk*G.xy/G.ki;Xb)Z Zr L2[j][i]=L1[Vr=c*H3)-E(G.xy);}Q2<Qe>>xs,nx;if(qS>9999)Hq*v:{&xs,&nx}Kp(5*qS);xs.X1 1,Qe>{});E qf Yu Zr qf+=Q9;xs[0].qf=qf;xs[0].zs=K;Yt)S ag[K3,ca[K3 Y2(ag,520,Kk)Y2(ca,520,Kk)H jb=.2,q9=30;E e7=0;Z8<512;U5 L1[Kk][i]=L2[Kk][i]=0 Y2(LS+K*LK,K,0.f)H t0=kg>0?Z5:0,d4=0;ll d5=bq;B Zn pm Xk[WN];Zn qL[WN];Yg pc Xk;Zx MQ{E sc;D id;};Zl<MQ>mq Xc){V7:G.kq[k])if(ag[G.Uf==j)ag[G.H1 r=G.Zt;ag[r]=j;Qd t Xk;bn(t,L2[j],ca,K)P c=0;c<K;c++)LS[c*LK+r]=t[c];}Z Xj)qL[w]Yu j:G.kq[Vc)qL[G.Zt>>6]|=1ull<<(G.Zt&63);Xi Ts=G.qN[Vc;C Zm n=xs Y7;E fk=0;{S c=0 Ql<n;q+=1+n/64)fk+=xs[q].qf,c++;fk/=c T kg>0&&k>40&&!(k&7)&&bq>d5 W0 now=Z5,w2=(now-t0-d4)/(bq-d5),x9=kg-now;Z i=(k/zk+1)*zk;i<Wn;i+=zk)x9-=rs/rw*(N-i);qS=I 45000.,V 3000.,x9/(N-k)/V w2,1e-9)));}E e8=0,br=0,dl Xk;Xi*be=G.be+k*G.KS,*K2 P Vt Q6 j=ag[r];pc[r]=Zo if(j==Kk){nt[r]=NO;Oc[r]=dl[r]=0;M}E w=ly[r]-e0*E(G.xy*(G.ff[j]+G.rn[j]));dl[r]=ln[r]-w;e8+=w;Oc[r]=cc*qR[j];br=V br,Oc[r]);nt[r]=wbe*(be[r]>0?log(be[r]+1e-30f):-69.f)+dl[r]-cc*(Q9*Ts-E(qR[j])*Q9+qR[j]*fk)P Xj)pm[r][w]Yu p:km[j])if(hi[p]>=k L lo[p]<k)pm[r][G.qj[p]>>6]|=1ull<<(G.qj[p]&63),pc[r]=Ka Yq nt[r]=NO;}}Z g=0;g<n32;g++){E*t=BT[g];t[0]Yu m=1;m<256;m Q6 l=Ur(m);t[m]=t[m&(m-1)]+(g*8+l<K?dl[g*8+l]:0);}}z8.Xd(n)Y2(mb,K+1,NO);mq V4;e4+=n Ql<n;q++){Ku[q];C D W4*y=(C D W4*)s.b;E Kw,d Yu g=0;g<n32;g+=4)a+=BT[g][y[g]],b+=BT[g+1][y[g+1]],c+=BT[g+2][y[g+2]],d+=BT[g+3][y[g+3]];E x=s.v+e8+((a+b)+(c+d))-cc*(s.c6-Ts)*s.qf,dp=fk-s.qf;Zn m Yu Xj)m|=qL[Jv __builtin_expect(m!=0,0)J nk=0,r Yu Xj){Zn z=qL[Jv z)nk+=__builtin_popcountll(z),r=w*64+V0(z);}z8[q]=NO;if(nk==1)mq.Z1{x+nt[r]+LS[s.zs*LK+r]+dp*Oc[r],D(q<<9|r)});M}z8[q]=x;x+=V 0.f,dp*br)X x>mb[s.zs])mb[s.zs]=x;}E Jg=NO,mk[513]P c=0;c<=K;c++L mb[c]<=NO)M VF x=VF{}+NO;Hi*nz=(Uy)nt;H2+nz[i];x=y>x?y:x;}mk[c]=hm(x);Jg=V Jg,mb[c]+mk[c]);}Hq&x:mq)Jg=V Jg,x.sc);X8 zy=qS/(1-jb);Zm xx=max<Zm>(1,n/min<Zm
>(2000,max<Zm>(200,qS/16)));E bk=-1e20f;if(Jg<=-1e25f){qk=-1;U;}W fl=[&]Qt q,E th,E*os,D*oi)AL{Ku[q];Xi bs=z8[q],dp=fk-s.qf,tp=bs+V 0.f,dp*br);Xi*p=LP[s.zs]R o=0 Zh;tp+p[0]>th;p+=24){VF sc=bs+*(Uy)p+dp*((Uy)p)[1];VI sl=((Wl*)p)[2],wd,ix=sl>>5;if(WN<=4){VI bb=*(C VX*)s.b;wd=Yh(bb,ix)U4 Jt wd[i]=((Yr*)s.b)[ix[i]]R m=te(W1(sc>th))&~te(wd<<(31-(sl&31)));VB pb;Zw&pb,P8[m],8);VI pv=Ys(pb,VI);VF a=Yh(sc,pv);VI b=Yh(sl|S(q<<9),pv);Zw os+o,&a,Jx;Zw oi+o,&b,Jx;o+=__builtin_popcount(m);}U o;}P att=0;;att++,q9*=2){Xi wu=n*20<zy||att>4?-1e20f:Jg-q9;dy.Xd(Zm(K+1)*(K+16)*3+64);E*lp=dy.Vg;lp+=(-Qt)lp/4)&7;Z c=0;c<=K;c++){LP[c]=lp;if(mb[c]>NO){Xi mg=wu-mb[c];Zx E2{E k;S r;}e[K3 R m=0;Hi*nz=(Uy)nt;if(mk[c]>mg)H2+nz[i]P z=te(W1(y>V mg,-1e25f)));z;z&=z-1 J r=Ur(z);e[m++]={y[r],i*8+r};}Xa m>24)sort(e,e+m,[](C E2&a,C E2&b){U a.k>b.k;});Yq Z a=1;a<m;a++){E2 x=e[a]R b=a Zh;b&&e[b-1].k<x.k;b--)e[b]=e[b-1];e[b]=x;}Qk<m;a+=8,lp+=24)Jt{Yg u=a+i<m;lp[i]=u?e[a+i].k:NO;lp[8+i]=u?Oc[e[a+i].r]:0;((S*)lp)[16+i]=u?e[a+i].r:0;}}Jt lp[i]=NO,lp[8+i]=0,((S*)lp)[16+i]=0;lp+=24 T n*20<zy){q9=60;Yv}uc V4;B E os[1024];B D oi[1024]V2 q=xx/2;q<n;q+=xx L z8[q]<=NO Uh m=fl(q,wu,os,oi);Z8<m;U5 uc.Z1 os Qh;}for(Zm q=xx/2;q<mq Y7;q+=xx)if(mq[q].sc>wu)uc.Z1 mq[q].sc);Zm rk=zy/xx;if(uc Y7>rk+1){Qn+rk,Vv;bk=uc[rk];q9=V 4.,1.3*(Jg-bk)+1);Yv}if(wu<=-1e19f){q9=60;Yv}}C Zm su=2*Zm(zy)+64*(K+16)+1024;if(cs Y7<su)cs.Xd(su),ci.Xd(su);Zm nc=0;W yy=[&]Qt to){uc.X1 cs.Zz,cs.Zz+nc);Qn+to,Vv;bk=uc[to];Zm m=0 V2 c=0;c<nc;c++){cs[m]=cs[c];ci[m]=ci[c];m+=cs[c]>bk;}nc=m;}Ql<n;q++L z8[q]>NO)nc+=fl(q,bk,&cs[nc],&ci[nc]Jh J7);}Hq&x:mq)if(x.sc>bk){cs[nc]=x.sc;ci[nc++]=x.id;if(J7)T nc>1.25*zy+64)yy(zy);e5+=nc X!nc){qk=-1;U Qu lg=8;Vi(1u<<lg)<nc*2)lg++;bi.X1 1u<<lg,0);nx.Xd(nc);hk.Xd(nc);sk.Xd(nc);D m=0;Xi fg=e7;E mx=NO V2 c=0;c<nc;c++){C D id=ci[c],r=id&511;Ku[id>>9];Yr j=ag[r]X pc[r]){Zn z Yu Xj)z|=pm[r][Jv z)M}Qe>&t=nx[m]P Xj)t.b[w]=(s.b[w]|(r>>6==D(w)?1ull<<(r&63):0))&~qL[w];B C Zn mu_[8]={0x9E3779B97F4A7C15ull,0xC2B2AE3D27D4EB4Full,0x165667B19E3779F9ull,Jw,0xA0761D6478BD642Full,0xE7037ED1A0B428DBull,0x8EBC6AF09C88C6E3ull,0x589965CC75374CC3ull};Zn h=r*0xFF51AFD7ED558CCDull;Z Xj)h+=t.b[w]*mu_[w]^h>>29;h^=h>>32;h*=Jw;D x=h>>(64-lg),tg=h&255;Xi v=s.v+LS[s.zs*LK+r]-cc*Q9*s.c6-fg;S at=-1 Zh;bi[x];x=(x+1)&((1u<<lg)-1)L(bi[x]&255)!=tg)M D i=(bi[x]>>8)-1;C Qe>&o=nx[i];Yg e=o.zs==S(r)P Xj)e&=o.b[w]==t.b[w]X e){at=i;Yv}Xa at>=0){sq++X v>nx[at].v)nx[at].v=v,sk[at]=cs[c],hk[at]=(id>>9)<<9|j,mx=V mx,v);M}t.v=v;t.c6=s.c6+qR[j];t.qf=s.qf-Q9;t.zs=r;hk[m]=(id>>9)<<9|j;sk[m]=cs[c];mx=V mx,v);bi[x]=++m<<8|tg T!m){qk=-1;U;}jb=.7*jb+.3*I.75,1-Y(m)/nc)X m>1.1*qS+64){uc.X1 sk.Zz,sk.Zz+m);Qn+qS,Vv;E c=uc[qS];D o=0 Zh D Zq<m;U5 if(sk[i]>c)nx[o]=nx[i],hk[o++]=hk[i];m=o;}bq+=m;nx.Xd(m);u1[k].X1 hk.Zz,hk.Zz+m);e7=mx;xs.Ui(nx)P j:G.kq[k])if(ca[G.Uf==j)ca[G.H1 c=G.Zt;ca[c]=j;bn(LS+c*LK,L1[j],ag,K)T zk&&k+2<N&&(k+1)%zk==0 W0 a=Z5;bt<WN>(G,k,xs);a=Z5-a;d4+=a;rs+=a;rw+=N-k-1;}}cz<WN>(xs);}Ko>Zy bt(xu&G,Jk,Zl<Qe>>&xs){Yr K=G.K;K1.mu,Ts=G.qN[Vc;Xi*K2,*be=G.be+k*G.KS;B E dl Xk R e9 Xk Y2(e9,512,-1)Wm if(Qi<=k&&Jq>k)e9[G.Uf=j;Z Vt++)dl[r]=e9[r]<0?0:ln[r]-ly[r]+e0*E(G.xy*(G.ff[e9[r]]+G.rn[e9[r]]));Uz sc(xs Y7);E Jg=NO Ql<xs Y7;q++Kf&s=xs[q];E x=s.v-cc*(s.c6-Ts)*s.qf+wbe*log(be[s.zs]+1e-30f)P e=Hb=s.b[e];b;b&=b-1)x+=dl[e*64+V0(b)];sc[q]=x;Jg=V Jg,x)Jy rt=0;B E fu Xk;Uv(
fu,0,Y1 fu);Uv(G.vr,0,Y1 G.vr);G.t0=0 Ql<xs Y7;q++W0 w=j9*(sc[q]-Jg)X w<-12)M w=exp(w)J9&s=xs[q];rt+=w;G.vr[s.zs]+=w;G.t0+=w*s.c6;Z e=Hb=s.b[e];b;b&=b-1)fu[e*64+V0(b)]+=w;}Z Vt++)G.vr[r]/=rt;G.t0/=rt Y2(G.zy,N,1.)Wm if(Jq<=k)G.Km=0;X0 Qi<=k)G.Km=V 0.,1-fu[G.Uf/rt);G.k0=k;G.nh=Ws dt=G.t0-G.qN[Vc P m=k+1;m<=N;m++)G.qN[m]+=dt*Y(N-m)/(N-k-1.);G.dx(RR,RS,RT,kn);pe(G,k+1);}Ko>Zy cz(Zl<Qe>>&xs){Yo>id(xs Y7)V2 Zq<id Y7;U5 id[i]=i;S kp=min<S>(id Y7,60);X6(id.Zz,id.Zz+kp-1,id.Qb,[&]Yz{U xs[a].v>xs[b].v;});qk=vs=-1;Z q=0;q<kp;q++){Yo>r(N);D c=id[q];Yd=N;k--;){D x=u1[k][c];r[k]=x&511;c=x>>9 Jy g=0,e=0,t=0,co=jp Xc L k)g+=sv(r[k-1],r[k]),e+=rv(r[k-1],r[k]);co+=t*jc[r[k]];t+=qR[r[k]]Jy f=(jv+g)/(jv+100.*(Wn))*100*exp(-co*qx-Hk*e)X f>vs)vs=f,jf=r,dz=g;if(co<=qP&&f>qk)qk=f,d3=r;}}Zy go(xu&G,S qS){G.K<=128?f4<2>(G,qS):G.K<=256?f4<4>(G,qS):f4<8>(G,qS);}};B xu gd;B sp bm;Wj rb(qc&xs,Y kg){Yo>p(N);Xb)p[i]=i;sort(p.Zz,p.Qb,[](Jo b J x=lo[a]+hi[a],y=lo[b]+hi[b]U1 x<y||(x==y&&a<b);});bm.x4();gd.q4(1/(jv+88.*(Wn)));gd.fh(p.Vg)H Jg=-1;Hu<6;z9++L z9){gd.fh(bm.jf.Vg);gd.k0=-1 Y2(gd.zy,N,1.);gd.bp(1/(jv+bm.dz));}gd.bo(20);gd.dx(z9?3:6,12,8,.6);bm.kg=z9?kg:0;Z w=z9?30000:100;;w*=10){bm.go(gd,w)X!bm.jf.Xo||w>3000)Yv}if(bm.jf.Xo)Yv if(bm.qk>Jg){Jg=bm.qk;xs.x4(bm.d3);qp(xs)T z9&&Jg>0)Yv if(bm.qk<0)gd.mu*=1.5;}bm.u1 V4;U Jg>0;}LX S main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;X8 TL=atof(envs("ROUTE_TL","4.75"));RNG zg(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);fv();N Wu;L0=ze();qP=ze();Qv.Xd(N);qR.Xd(N);jc.Xd(N);d6.Xd(N);jv=0;Xb){Qv[i]=w8();qR[i]=ze();jc[i]=ze();d6[i]=ze();jv+=Qv[i];jp+=jc[i]*L0+qR[i]*d6[i];}SR.X1(Zm)N*N,0)J8=I vy(),100000u)J8|=I vy(),1000u)<<17;S qQ Wu;xv.X1 N,{});km.X1 N,{})P e=0;e<qQ;e++Uj Wu-1,v Wu-1;xv[u].Z1 v);km[v].Z1 u);}lo.Xd(N);hi.Xd(N);Xb){lo[i]Wu-1;hi[i]Wu-1;}qA=jv+100.0*(Wn);qx=Ue/Q4)qP;kd();Xb)y4[i]={S(qR Qh,Qs}H wv Yu a=0;a<N;a++W0 m Yu b=0;b<N;b++)m=V m,sv(K4);wv+=m;}pk=V Ue,jv+0.7*wv);c9=.15;yd();jq(Ue/pk);z6();Yo>c7=k3([](S,Kq u8(v);}Jh c7.Xo||!zm(c7)){Zl<W4>nm(N,0);c7 V4;fx(nm,0,&c7)T!zm(c7))U 1;qc xs;xs.x4(c7);qp(xs)X N>=2 L N>=12&&!rb(xs,TL*.36))for(;xs.q8>qP&&Z5<TL*.9;){qc a=xs;ur(a,zg,I TL*.96,Z5+TL*.065)Jh a.q8<xs.q8)xs=a;}{S vt=0;Uc)vt+=hi[i]-lo[i];z3.x6=vt>.26*N*N&&qQ<2*N;Y vm=N>=150&&vt>.22*N*N&&qQ<3*N?.95:.95;cr(xs,zg,TL*(N<50?.962:vm),.7);xs=W2?xs:xq;if(N>=50&&!W2 W0 tm=Z5 X fp.n)fp.uy(xs,I TL*.985,tm+TL*0.05));}}qc s=W2?xs:xq;fd(s,TL*0.994)X!W2&&Z5<TL){s=xq;fd(s,TL);}}Uw&kq=(!W2&&zm(xq.p)&&x0(xq.p)<=qP)?xq.p:xs.p;string ey Xc){ey+=to_string(kq[xf?Wn-k:k]+1);ey+=k+1<N?' ':'\n';}fputs(ey.c_str(),stdout)U1 0;}
