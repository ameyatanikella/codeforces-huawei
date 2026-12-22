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
AI VI qv(const void*p_,VI i_){return(VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},4);}AI VI ba(const void*p_,VI i_){return(VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},2)<<16>>16;}AI unsigned tf(VI x_){return __builtin_ia32_movmskps256((VF)x_);}AI bool np(VH x_){return __builtin_ia32_ptestz256((VL)x_,(VL)x_);}AI void ftz(){__builtin_ia32_ldmxcsr(0x9fc0);}
#else
AI VI qv(const void*p_,VI i_){VI r_;for(int l_=0;l_<8;l_++)r_[l_]=((const int*)p_)[i_[l_]];return r_;}AI VI ba(const void*p_,VI i_){VI r_;for(int l_=0;l_<8;l_++)r_[l_]=((const int16_t*)p_)[i_[l_]];return r_;}AI unsigned tf(VI x_){unsigned r_=0;for(int l_=0;l_<8;l_++)r_|=unsigned(x_[l_]<0)<<l_;return r_;}AI bool np(VH x_){VL y_=(VL)x_;return!(y_[0]|y_[1]|y_[2]|y_[3]);}AI void ftz(){}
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
#define B static
#define O continue;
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
#define Z2 elapsed()
#define Z3 j=0;j<N;
#define Z4 u=0;u<N;u++)
#define Z5 qc&s
#define M U Zo
#define Z7 Z k=0;k
#define Z8 Z Zq
#define J ){S
#define Ya H Z5,H qw&m
#define Yb Z5,H qw&m
#define Yc H Z5
#define Yd Z k
#define Ye U true;
#define Yf S a=m.a,b=m.b,c
#define Yg bool
#define Yh __builtin_shuffle
#define P ;Z
#define Yj s.PO
#define Yk s.q3
#define Yl -numeric_limits<Y>::infinity()
#define L ){if(
#define Yn (VF*)
#define Yo Zl<S
#define Yp s.PP
#define Yq else
#define Yr H S
#define Ys __builtin_convertvector
#define Yt alignas(32
#define Yu =0;Z
#define Yv break;
#define Yw 524287)
#define Yx while(IN[IP]>='0'&&IN[IP]<=
#define Yy a=m.a,b=m.b,c
#define Yz (S a,S b)
#define T ;}if(
#define Y1 sizeof
#define I min(
#define Y3 ;fill_n
#define Y4 B Z0
#define R ;S
#define V max(
#define Y7 .size()
#define Y8 [&](S
#define Y9 B constexpr
#define Xa Z8<N;i++
#define Xb ;Z7<N;k++
#define Xc resize
#define Xd B Y
#define Xe r.qh
#define Xf B Zy
#define Xg B S
#define Xh H E
#define Xi w=0;w<WN;w++
#define Xj empty()
#define Xk [512]
#define Xl F[k]
#define Xm Z8<n;i++
#define Xn 131071)
#define Xo s.at
#define Xp s,m)
#define Xq qg.qm
#define Xr .001*s.qn
#define C ;Y
#define Xt assign(
#define Xu clamp(
#define Xv int16_t
#define Xw second
#define Xx N;k++
#define Xy Y zo,Y qf,Y
#define Xz &65535
#define X0 >>19)*.000002
#define X1 Yq if(
#define X2 >>17)
#define X3 copy_n
#define X4 m.c
#define X5 Yk[v]
#define X6 nth_element
#define X7 short
#define X8 H Y
#define X9 Y qf,Y qa
#define Va qg.qr[u]
#define Vb m.a
#define Vc F[i]
#define Vd k+1]
#define Ve x=F[a],y=F
#define Vf Y1(S)
#define Vg *s.qn-0.002*rv
#define Vh data()
#define Vi (IN[IP++]-'0')
#define Vj while(
#define Vk s.zs
#define Vl (S)
#define Vm v=0;v<N;
#define Vn template
#define Vo zg.qh
#define Vp >>19)
#define Vq IN[IP]==
#define Vr u][v]
#define Vs i][j]
#define Vt Y8 i,S j
#define Vu r=0;r<K;r
#define Vv )P a=0;a<N;
#define Vw uc.end(),greater<E>())
#define Vx m.b
#define Vy zg.qr()
#define Vz m.xa
#define V0 Z j:kq[k]
#define V1 __builtin_ctzll
#define V2 Y4 Yg
#define V3 Zh Zm
#define V4 *Yn(m
#define V5 .clear()
#define V6 >>32)
#define V7 Z j
#define V8 N-1
#define V9 m.dC
#define Ua Yc,RNG
#define Ub qb::qu
#define Uc Yd=a;k
#define Ud Z8<N;++i
#define Ue {0,1,2,3,4,5,6
#define Uf Zt]
#define Ug qr()
#define Uh )O S
#define Ui swap
#define Uj J u
#define Uk X4+1
#define Ul p[k]
#define Um j:in[k]
#define Un Z5,qb&w,RNG&r,Xy qa
#define Uo Gi+=m.pl;s.Ei+=m.pn
#define Up 1.0
#define Uq s.q8+=V9;s.Uo;s.k5(
#define Ur __builtin_ctz
#define Us )O Y
#define Ut qf,qa
#define Uu memset
#define Uv H Yo>
#define Uw s.q8
#define Ux H VF*
#define Uy Zl<E>
#define Uz k*KS),
#define U0 ;U
#define U1 i++)
#define U2 qp(s);
#define U3 S((
#define U4 ;}Yq
#define U5 hi[v]
#define U6 Yk[u]
#define U7 v:xv[u]
#define U8 ]X v<0)M
#define U9 xo(s,m,1
#define Wa yl[v][Xe(I nr[v]
#define Wb lo[v]
#define Wc zf(0,V8)
#define Wd F[i-1]
#define We ){Y
#define Wf hi[u]
#define Wg ;k++)
#define Wh s,zg,m
#define Wi s.qn*.001
#define Wj v=0;Yx'9')v=v*10
#define Wk x=F[p1],y=F[p2
#define Wl B Yg
#define Wm M S
#define Wn H VI
#define Wo P Zr
#define Wp xz.q0
#define Wq Yj[b]-Yj[a]
#define Wr Yp[b]-Yp[a]
#define Ws H Zj qQ=0x1FFFFu;m.pl=U3 n1&qQ
#define Wt char
#define Wu 0;Y
#define Wv ;}Zy
#define Ww =Vl ze()
#define Wx pw[x]+vv[y]
#define Wy (k+1)*G.KS]
#define Wz Ut,q9-1)){kl.wi
#define W0 Yz{U(a<0||b<0)
#define W1 -Yj
#define W2 (VI)
#define W3 xp.p.Xj
#define W4 KS)*p;v
#define W5 first
#define W6 Z Z4
#define W7 -Yp
#define W8 ;memmove
#define W9 >>16
#define Qa (Zj)
#define Qb end()
#define Qc q1&&qe
#define Qd Yt)E
#define Qe St<WN
#define Qf lo[u]
#define Qg }}if(
#define Qh Z t=0
#define Qi [i])
#define Qj lo[j]
#define Qk V7=0;j
#define Ql Z a=0;a
#define Qm V3 q=0;q
#define Qn J p1=Vb,p2=X4
#define Qo X6(uc.Zz,uc.Zz
#define Qp J Yy=m.j,d=Uk
#define Qq Y)Gi*0.001;qH=(Y)Ei*0.001
#define Qr X2)-U3 o1 X2+(o2 X2+(o3 X2
#define Qs pn+=U3 t X2+(z X2)-U3 l X2
#define Qt (Zm
#define Qu ;}S
#define Qw pz[Xe(xf)]
#define Qx V 0.,p6.xw-tw)-tv-1.e-12
#define Qy qw&m
#define Qz m.pn
#define Q0 .001+38*I.01
#define Q1 Vt L i<0||j==N)U 0.;S
#define Q2 1e-12
#define Q3 top
#define Q4 B Zl
#define Q5 )X
#define Q6 Y4 Y
#define Q7 (Y
#define Q8 Q Q
#define Q9 ++J
#define Ja H{U
#define Jb u,v)
#define Jc jc[j]
#define Jd 2*i+1],VI
#define Je ;Z8<K/8;U1{VF
#define Jf S(jc Qi,Xv(lo Qi,Xv(hi Qi
#define Jg );Qz=U3 n1 X2+(n2 X2+(n3
#define Jh qw m X!jy(Wh)Us d=xo(s
#define Ji X t>qt)Yv Y qz=(t-q4)
#define Jj zp>=0?zp:vg[Vy&4095]/zo
#define Jk ==0
#define Jl 1ULL<<
#define Jm S k
#define Jn 0;S
#define Jo I 1.,
#define Jp w.q2
#define Jq S a,S
#define Jr Wg if(k
#define Js hi[j]
#define Jt Vb=a;Vx
#define Ju w.xh(s
#define Jv Z8<8;U1
#define Jw y==x||y==x+1
#define Jx w]&~s.b[w]X
#define Jy 0xD6E8FEB86659FD93ull
#define Jz 32)
#define J0 ;}Y
#define J1 ;H Yg
#define J2 )O if(
#define J3 +=8){VF
#define J4 w.zi(m)
#define J5 s.zf(Vb,X4);
#define J6 SR[Qt)a*N+b]
#define J7 Ya J Yy=X4,nf=b-a,ng
#define J8 pl+=U3 t&Xn+(z&Xn)-U3
#define J9 nc>2*Zm(zy)+256)yz(zy
#define Ka V3 Zq<Qt)N*N;U1 SR[i]
#define Kb ;W
#define Kc Y4 Zy
#define Kd Y9 S
#define Ke Vn<class
#define Kf F[c
#define Kg ){W
#define Kh r.Ug
#define Ki qf*qx
#define Kj ra[Uf
#define Kk ca[Uf
#define Kl xu::qH
#define Km 1]:N
#define Kn zy[j]
#define Ko KS)*c
#define Kp Vn<S WN
#define Kq )v->reserve
#define Kr S v){U
#define Ks Z7<N;++k
#define Kt uq+(b-a)
#define Ku H Qe>&s=xs
#define Kv w=0;w<qS;w++
#define Kw a=0,b=0,c=0
#define Kx 56&15)<py&&na)u=x6[(
#define Ky &](VI q)AL{VI x=qv(qK
#define Kz Q1 x=Vc,y=F[j];D q
#define K0 U0(Wx-(q&Yw*Xr+(q X0
#define K1 Xh cc=G.xy*qx/G.ki*G
#define K2 ly=&e7[Wy,*ln=&rt[Wy
#define K3 520]
#define K4 a,b)
#define K5 [n++]
#define K6 jk[u]
#define K7 i,j)
#define K8 (q7&8191)Jk
#define K9 ++z8){Ud We qk=-1e6
#define Ha if(Kk==j)Kk=qH,rp(Zt
#define Hb 0;e<WN;e++)for(Zn b
#define Hc U3 o1&qQ)+(o2&qQ)+(o3
#define Hd M Vz=2;Jt=b;X4=d-1
#define He J8 l&Xn+(h&Xn);m.Qs
#define Hf v;Zw&v,p,Y1 v)U0 v;
#define Hg v=ve[u][Xe(Jz]Xz;if
#define Hh i,Jz;a=sm(a)*E(occ
#define Hi Ux l=(Ux)(LS+c*LK),
#define Hj 0.0
#define Hk true
#define Hl .002
#define Hm copy
#define Hn 506]
#define Ho };Zx
#define Hp F[a
#define Hq w.q0
#define Hr for(W
#define Hs &&Xq>=4
#define Ht A[i]
#define Hu pair<S,S
#define Hv Z z8=0;z8
#define Hw vx.ja(s)
#define Hx Z5,qb&w,H
#define Hy A=Yn(al+Uz
#define Hz *qx,-0.5*zk,2.0*zk
#define H0 i=V8;i>=0;i--Uj=ud
#define H1 if(Kj==j)Kj=qH,Uu(qQ
#define H2 Uf=Kl;V7:G.in[k]J
#define H3 E(sv(K7)+d*E(rv(K7
#define H4 Z8<n8;U1{VF y=l[i]
#define H5 [i]-pw[j]:qo[Vs-vv
#define H6 ;Zj l=sr(x,v),h=sr
#define H7 sr(y,v);m.He+(h X2
#define H8 s);z6();mv(qe);zt(
Zx RNG{Zn s;explicit RNG(Zn x):s(x?x:88172645463325252ULL){}Zn Ug{s^=s<<13;s^=s>>7;s^=s<<17;U s J0 uni(){U(Ug>>11)*(Up/9007199254740992.0)Qu qh(S n){U Vl(((Ug V6*(Zn)Qa n)V6;}};B H Wt*envs(H Wt*k,H Wt*d){H Wt*v=getenv(k)U0 v?v:d;}Q4<Wt>IN;B Zm IP=0;Xf fx(){IN.Xc(1<<22);Zm jj=0 Zh;;L jj==IN Y7)IN.Xc(IN Y7*2);Zm r=fread(IN.Vh+jj,1,IN Y7-jj,stdin)X r==0)Yv jj+=r;}IN.Xc(jj);IN.Z1 0);}Xf u5(){Vj IN[IP]&&(Vq' '||Vq'\n'||Vq'\r'||Vq'\t'||Vq'\v'||Vq'\f'))IP++;}B ll ze(){u5();ll Wj+Vi;U v;}B Zj vz(){u5();Zj Wj+Qa Vi;v*=1000;if(Vq'.'){IP++;Zj zk=100;Yx'9'){v+=zk*Qa Vi;zk/=10;}}U v;}Xd w9(){u5()C Wj+Vi X Vq'.'){IP++C f=0.1;Yx'9'){v+=Vi*f;f*=0.1;}}U v;}Xg N;B ll L0,qP;Q4<Y>Qv;Q4<ll>qR,jc,d8;Q4<Zj>SR;Q4<Yo>>xv,km;B Yo>lo,hi;Xd kd,qA;Y4 Zj sr W0?0u:J6;}Q6 sv W0?Hj:Q7)(J6&0x1FFFFu)*0.001;}Q6 rv W0?Hj:Q7)(J6 X2*0.001;}Q6 wx(Y G){U qA==0?Hj:log(V kd+G,Q2));}Xd qx=Up;Q6 wy(Y G,Y qn,Y dG L qA==0)U Hj;if(qn>Up||kd+G+dG<Up)U wx(G+dG)-wx(G)C x=dG*qn;if(x>=0.05||x<=-0.05)U wx(G+dG)-wx(G)U0 x*(Up-x*(0.5-x*(Up/3.0-x*0.25)));}Q6 u6(Y z We zc=z>-20.0?z:-20.0;zc=zc<Hj?zc:Hj;int32_t mc=(int32_t)(12102203.0f*(E)zc+1064986823.0f);E r;Zw&r,&mc,Y1 r)C v=z>-20.0?Q7)r:Hj;U z>=Hj?Up:v;}Wl xe;B ll jp;B ll x0(Uv&p){ll sx=0,c=jp;Z a:p){c+=jc[a]*sx;sx+=qR[a];}U c;}Xf y4(Uv&p,ll&Gi,ll&Ei){Gi=Ei=0;Z7+1<Xx){Zj v=SR[Qt)Ul*N+p[Vd];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Xf d9(Uv&p,Y&G,Y&qH){ll Gi,Ei;y4(p,Gi,Ei);G=(Qq;}Xd nb(Uv&p We G,qH;d9(p,G,qH)U0 wx(G)-Q7)x0(p)/Q7)qP-0.002*qH;}Wl zl(Uv&p L(S)p Y7!=N)M Yo>q3(N,-1)Xb L Ul<0||Ul>=N||q3[Ul]!=-1)M q3[Ul]=k;}W6{if(q3[u]<Qf||q3[u]>Wf)M Z U7)if(q3[u]>=q3[v])M}Ye}Zx rx{S o,p;Xv e,l;};B rx y5 Q;B Yo>ud;Xg kv=0;Q4<Zn>kw,ko;V2 md Yz{U(kw[Qt)a*kv+(b>>6)]>>(b&63))&1ULL;}V2 me Yz{H Zn*da=&ko[Qt)a*kv],*ab=&kw[Qt)b*kv]P w=0;w<kv;++w)if(da[w]&ab[w])Ye M}V2 ue Yz{U a!=b&&!md(K4&&V lo[a]+1,lo[b])<=I hi[a]+1,hi[b])&&!me(K4;}CW Xf ke(){Yo>kx(N,0)P Z4 Z U7)kx[v]++;ud V5;Yo>st;W6 if(!kx[u])st.Z1 u);Vj!st.Xj Uj=st.back();st.pop_back();ud.Z1 u)P U7)if(--kx[v]Jk)st.Z1 v)Qu qS=(N+63)/64;kv=qS;Zl<Zn>mf(Qt)N*qS,0),ga(Qt)N*qS,0)P H0[i]P U7){mf[Qt)u*qS+v/64]|=Jl(v%64)P Kv)mf[Qt)u*qS+w]|=mf[Qt)v*qS+w];}}Xa J v=ud[i]P u:km[v]){ga[Qt)v*qS+u/64]|=Jl(u%64)P Kv)ga[Qt)v*qS+w]|=ga[Qt)u*qS+w];}}kw=ga;ko=mf;W y6=[&](H Zl<Zn>&bs,S u){Yo>kq;Z Kv){Zn x=bs[Qt)u*qS+w];Vj x J b=V1(x);kq.Z1 w*64+b);x&=x-1;}}U kq;}P round=0;round<4;round++){Yg jv=Zo Z H0[i];Yo>d=y6(mf,u)X d.Xj)O Yo>hs;Z v:d)hs.Z1 U5);sort(hs.Zz,hs.Qb)R qk=Wf V3 k=0;k<hs Y7 Wg qk=I qk,hs[k]-Vl(k+1)Q5 qk<Wf){Wf=qk;jv=Hk;}}Xa J v=ud[i];Yo>a=y6(ga,v)X a.Xj)O Yo>ls;Z u:a)ls.Z1 Qf);sort(ls.rbegin(),ls.rend())R qk=Wb V3 k=0;k<ls Y7 Wg qk=V qk,ls[k]+Vl(k+1)Q5 qk>Wb){Wb=qk;jv=Hk;Qg!jv)Yv}}Wl fy(H Zl<Wt>&ky,S q4,Yo>*kq=nullptr){Yo>kx(N,0)P Z4 if(!ky[u])Z U7)kx[v]++;Zl<Yo>>u7(N+1);priority_queue<Hu>,Zl<Hu>>,greater<Hu>>>uf;W y7=Y8 v,Jm L Wb<=k)uf.push({U5,v});Yq u7[Wb].Z1 v);}P Z4 if(!ky[u]&&kx[u]Jk)y7(u,q4);Yd=q4;k<Xx){Z v:u7[k])uf.push({U5,v});u7[k]V5 X uf.Xj)M W[h,v]=uf.Q3();uf.pop(Q5 h<k)M if(kq)kq->Z1 v)P w:xv[v])if(--kx[w]Jk)y7(w,k+1);}Ye}Ke mg,class nd>B Yo>ph(mg kz,nd ne){Yo>k2(N),bv(N),v0;Zl<Wt>ky(N)P Vm++v){k2[v]=km[v]Y7;++bv[U5];}Ks J qm=0,mh=k Zh;mh<N;++mh){qm+=bv[mh]X qm>=mh-k+1)Yv}S qk=-1,zr=k?v0.back():-1;Y zn=Yl P Vm++v L ky[v]||k2[v]||Wb>k||U5>mh||U5<k Us x=kz(zr,v)X x>zn){qk=v;zn=x;Qg qk<0)U{};v0.Z1 qk);ky[qk]=1;--bv[hi[qk]]P v
:xv[qk])--k2[v];ne(qk);}U v0;}B Yo>k3(H function<Y(S,S)>&kz){U ph(kz,[]Vl{});}B Yo>pk(Uv&fz){Yo>ug(N)Xb)ug[fz[k]]=k;U k3(Y8,Kr-Q7)ug[v];});}Xd k4=Up;Q6 wEdge Yz{U sv(K4-0.002*k4*rv(K4;}Xd u8(Kr qR[v]Jk?1e18:Q7)jc[v]/Q7)qR[v];}HX B Zj qd Q8;Zx ry{S v;ry(ll x=0):v(S(x)){}operator ll()Ja v;}Ho qc{Yo>p,q3;ry PO[K3,PP[K3;Zj zs Xk={};ll q8=0,Gi=0,Ei=Wu G=0,qH=0,qn=Up;Zy k5(){G=(Qq;qn=(kd+G>=Up)?(Up/(kd+G)):2.0 Wv x4(Uv&rz){p=rz;q3.Xt N,0);Wc;q8=x0(p);y4(p,Gi,Ei);k5()Wv zf(Jq c){Uc<=c Wg{q3[Ul]=k;PO[Vd=PO[k]+qR[Ul];PP[Vd=PP[k]+jc[Ul];}Yd=V a-1,0);k<=c Wg u9(k)Wv u9(Jm Uj=Ul;zs[u]=k+1<N?qd[u][p[Vd]:0 J0 qD()Ja wx(G)-Q7)q8*qx-0.002*qH Qu at(Jm)Ja(k<0||k>=N)?-1:Ul;}Ho qw{S xa=0,Kw,pl=0,pn=0,j=0;ll dC=0;};Kc z5(Yc,Qy J Yy=X4;S pa=Xo(a-1),x1=Hp],xb=F[b-1],y1=F[b],yc=Kf],nc=Xo(c+1);Zj o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc);Ws)+(n2&qQ)+(n3&qQ))-Hc&qQ)Jg Qr);ll OA=Wq,PA=Wr,OB=Yj[c+1]W1[b],PB=Yp[c+1]W7[b];V9=OB*PA-OA*PB;}V2 ql(J7=c-b+1;if(nf<=ng){Uc<b Wg Z y:xv[Xl]J q=Yk[y]X q>=b&&q<=c)M}}Yq{Yd=b;k<=c Wg Z x:km[Xl]J q=Yk[x]X q>=a&&q<b)M}}Ye}V2 vw(J7=c-b+1;Uc<b Jr+ng>hi[Xl])M Yd=b;k<=c Jr-nf<lo[Xl])M U ql(Xp;}Kc ya(Yb J*p=F.Vh+Vb,x=Vx-Vb,y=Uk-Vx,t Q X x<y){Zw t,p,Vf*x)W8(p,p+x,Vf*y);Zw p+y,t,Vf*x)U4{Zw t,p+x,Vf*y)W8(p+y,p,Vf*x);Zw p,t,Vf*y);}J5}Kc v1(Yc,Qy Qn;S Wk],a=Xo(p1-1),b=F[p1+1],c=F[p2-1],d=Xo(p2+1);Zj o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d);Ws)+(n2&qQ)+(n3&qQ)+(n4&qQ))-Hc&qQ)+(o4&qQ)Jg X2+(n4 Qr+(o4 X2);ll OM=Yj[p2]W1[p1+1],PM=Yp[p2]W7[p1+1];V9=(qR[y]-qR[x])*PM+qR[y]*jc[x]+OM*jc[x]-qR[x]*jc[y]-OM*jc[y];}V2 x5(Ya Qn,Wk]P z:xv[x]J q=Yk[z]X q>p1&&q<=p2)M}Z z:km[y]J q=Yk[z]X q>=p1&&q<p2)M}Ye}V2 jw(Ya Qn,Wk]X hi[x]<p2||lo[y]>p1)M U x5(Xp;}Kc wz(Yb){Ui(F[Vb],F[X4]);J5}Y4 S uh(RNG&zg L N<=1)U 1;Zn r=Vy;Zj r3=Qa(r V6,r4=Qa r;S lim=(r4<3435973837u)?I V8,12):(V8)U0 1+Vl(((Zn)r3*Qa lim)V6;}Q4<Yo>>za;B Yo>ps,jk;Xd pw Q,vv Q,qo Q8,jl,yb,k6;Xg q9;Xd bw Q8,gb;B ll ni Q8;Xg nj Q,mi Q;Xf yd(){W6{S l=0,n=0;ll a Q;Z Vm v++)if(u!=v L md(Jb||U5<=Qf)++l;X1!md(v,u)&&Wb<Wf)a K5=qR[v]*jc[u]-qR[u]*jc[v];}sort(a,a+n);ll*p=ni[u];p[l]=0;Z7<n;++k)p[l+Vd=p[l+k]+a[k]R x=nj[u]=V l,Qf),y=mi[u]=I l+n,Wf);ll z7=*min_element(p+x,p+y+1);Yd=x;k<=y Wg Ul-=z7;}W6 Z Vm v Q9 l=V nj[u],nj[v]-1),r=I mi[u],mi[v]-1)X l>r){bw[Vr=1e5;O}W f=Y8 k){U ni[u][k]+ni[v][Vd;};Vj l<r J m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Yq r=m;}bw[Vr=qx*f(l);}}Xf jq(Y t){jl=.72;yb=.55;k6=.48;q9=4;Z u=0;u<N;++u)Z Vm++v)qo[Vr=ue(Jb?sv(Jb*t-Hl*rv(Jb-gb*bw[Vr:-1e9;Hv<q9;K9,Xw=qk;Z Z3++j We q=z8%2?qo[j]H5[j]X q>qk)Xw=qk,qk=q;X1 q>Xw)Xw=q T qk<-10)qk=0;if(Xw<-10)Xw=qk;Y&x=z8%2?vv[i]:pw[i];x=.55*x+.45*(yb*Xw+(1-yb)*qk);}}}Xf jx(Yc){Hv<2;K9;Z Z3++j L Yk[z8%2?i:j]==1+Yk[z8%2?j:i]Us q=z8%2?qo[j]H5[j];qk=V q,qk)T qk<-10 Us&x=z8%2?vv[i]:pw[i];x=(x+qk)*.5;}}}Xf z6(){za.Xt N,{}Vv++a Kg&jg=za[a]P b=0;b<N;++b)if(ue(K4)jg.Z1 b)R qm=I 24,S(jg Y7));partial_sort(jg.Zz,jg.Zz+qm,jg.Qb,Y8 x,S y){U qo[a][x]-jl*vv[x]>qo[a][y]-jl*vv[y];});jg.Xc(qm);}ps.Xt(Zm)N*24,0);jk.Xt N,0 Vv++a){jk[a]=Vl za[a]Y7;Hm(za[a].Zz,za[a].Qb,ps.Zz+Qt)a*24);}}Zx ui{S qr Q[16];D Wt gc Q[16][16],jd Q[16];Zy v2(){Xa)Qk<qm;j Q9 n=0;Z7<qm Wg if(qr[i][k]>=0&&qr[i][k]!=qr[Vs)gc[Vs K5=k;jd[Vs=n;}}S uj(S i,S j,D uk J n=jd[Vs;U n?gc[Vs[(uk*n)>>8]:j Qu qm=0,qj=Wu kr[16]{};Zy nk(Yc,Y k7 L qm==16 J bx=0,nl=-1,mj=Jn r5
[16]{};Z7<V8;++k Kg jg=qr[Xl]P j=0;j<16;j++)r5[j]+=jg[j]==F[Vd;}Z8<16;i++L r5[i]>nl)nl=r5[i],bx=i;if(kr[i]<kr[mj])mj=i;}qj=nl*10>=N*9?bx:mj;if(k7<kr[qj])U;}kr[qj]=k7;Ud)qr[Vc][qj]=Xo(i+1);qj=(qj+1)&15;qm=I qm+1,16);v2();}};B ui qg;Xg zd Q,zh Q;Xg ul Q,x6 Q,na;Xg gf,py;Xd gg,y8;Xf kf(Ua&zg L N<4)U;Xd ev Q,ml Q;Z8+1<N;++i J a=Vc,b=F[i+1];ev[i]=sv(K4 Vg(K4 R mm Yu j=0;j<Xq;j++)mm+=qg.qr[a][j]==b;ul[a]=mm;ev[i]+=gg*(.001+40*s.qn)*mm/16.;ml[i]=ev[i];}na=0;ul[F.back()]Yu Zr if(ul[j]<gf)x6[na++]=j;S gh=((V8)*58)/100;X6(ml,ml+gh,ml+(V8))C thr=ml[gh]R q4=0;Ud L i+1==N||ev[i]<thr||i-q4+1>=16||!Vo(16)){Yd=q4;k<=i;++k){zd[Xl]=i-k+1;zh[Xl]=k-q4+1;}q4=i+1;}}}Xg pz Q,xf=0;Xd y9 Q;Xf k8(Yc){B pair<Y,S>xw Q;S n=0;Z7+1<N;++k J a=Xl,b=F[Vd C v=sv(K4 Vg(K4;xw K5={v-V v,y9[a])-k6*vv[b],a};}xf=V 1,I n,N/10));X6(xw,xw+xf-1,xw+n);Z8<xf;++i)pz[i]=xw[i].Xw;}Wl jy(Ua&zg,Qy,D qe=0){Zn r0=Vy;Zj b0=Qa(r0 V6,b1=Qa r0;if(N>=5&&b0<(qe?3650722201u:2018634629u)J x=Vl(((Zn)b1*Qa N)V6,y;{Yr xb=Yk[pz[((b1 W9)*Qa xf)W9]],msk=-Vl((xf!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}Yr px=F[x];H Zj cs=I qe?qe:24u,Qa jk[px]);Zn r1=Vy R p3=0;if(qe Hs&&(r1 V6<1073741824u J v=qg.qr[px][Vo(Xq)U8 y=X5;}X1!cs||Qa(r1 V6<687194767u)y=Vl(((Zn)Qa r1*Qa N)V6;Yq{Zj k1=1u+Qa(((Zn)Qa r1*cs)V6 R wa=ps[Qt)px*24+Vo(Vl k1)];y=Yk[wa&0xFFFF];p3=wa W9 T Jw)M Zn r2=Vy R r6=(qe||Qa(r2 V6<2576980378u)?I 6,N):N;S kg=1+Vl(((Zn)Qa r2*Qa r6)V6 J1 lt=x<y;Yg sd=(r2&1ULL)!=0;if(p3&&((r2>>40)&3ULL))sd=(p3==2)X qe&&((r2>>42)&7ULL)<3ULL J r7=sd?zd[F[y]]:zh[px];kg=r7 Qu a1=sd?x+1:V 0,x-kg+1),b1p=sd?y:x+1,c1=sd?I V8,y+kg-1):y-1;S b2=sd?I x,y+kg):V y+1,x-kg+1);Vz=0;Vb=lt?a1:y;Vx=lt?b1p:b2;X4=lt?c1:x;z5(Xp;Ye}if(N>=3&&b1<1073741824u J p1=Vo(N),d=1+uh(zg),p2=p1+d;if(p2>=N)M Vz=1;Vb=p1;X4=p2;Vx=-1;v1(Xp;Ye}Zj rl=Qa(Vy V6 R jj=1+(rl>=2362232013u)+(rl>=3435973837u)X rl>=3951369912u)jj=4+Vo(5)R d=uh(zg),i=Vo(N)J1 fw=(Vy&1ULL)!=0;Vz=0;Vb=fw?i:i-d;Vx=fw?i+jj:i;X4=fw?i+jj+d-1:i+jj-1;if(Vb<0||Vx<=Vb||X4<Vx||X4>=N)M z5(Xp;Ye}V2 r8(Ua&zg,Qy,S kk,S um){Zn r=Vy R x=Vo(N),y X(r&7)<2&&xf)x=Yk[pz[Vo(xf)]]R u=F[x]X(r&24)&&K6)y=Yk[ps[24*u+Vo(1+Vo(I 12,K6)))]Xz];X1(r&Jz Hs J v=Va[Vo(Xq)U8 y=X5 U4 y=Vo(N)X Jw)Wm a=I x+1,y),c=V x+1,y)R p=1+Vo(kk),q=1+Vo(kk)X(r&192)Jk)p=zd[F[y]],q=zh[u]X((r>>12)&15)<(D)um)q=p;S b,d;if(r&512){b=a;d=c;a-=p;c-=q U4 b=a+p,d=c+q;if(a<0||b>=c||d>N)Hd;m.j=c;W bz=Vt J x=Xo(i-1),y=Xo(j-1),v=Xo(i),w=Xo(j)H6(y,w),t=sr(x,w),z=H7);};bz(a,c);bz(b,d);V9=(Yj[d]W1[b])*(Yp[c]W7[a])-(Yp[d]W7[b])*(Yj[c]W1[a]);Ye}V2 un(Ya Qp;Uc<b Wg Z v:xv[Xl])if(X5>=b&&X5<d)M Yd=c;k<d Wg Z v:km[Xl])if(X5>=b&&X5<c)M Ye}V2 mo(Ya Qp;Uc<b Jr+d-b>hi[Xl])M Yd=c;k<d Jr+a-c<lo[Xl])Wm xx=d-c-(b-a)X xx)Yd=b;k<c Jr+xx<lo[Xl]||k+xx>hi[Xl])M U un(Xp;}Xf w0(Yb Qp;S uq Q;W p=F.Vh;Hm(p+a,p+b,uq);Hm(p+c,p+d,Kt)W8(p+a+(d-c),p+b,(c-b)*Vf);Hm(uq,Kt,p+d-(b-a));Hm(Kt,Kt+(d-c),p+a);s.zf(a,d-1);}V2 xn(Ya){U Vz==2?mo(Xp:Vz==0?vw(Xp:jw(Xp;}Kc zz(Yb L Vz==2)w0(Xp;X1 Vz==0)ya(Xp;Yq wz(Xp;Uq);}Q6 xo(Ya,S mp,Y qf=Up L mp==0)U-Q7)V9*qx;X8 v=wy(s.G,s.qn,Q7)m.pl*0.001)-qf*Q7)V9*qx-Q7)Qz*2e-6;U(Uw+V9>qP&&V9>0)?Yl:v;}Xd k9(Ua&zg,S mp We v3=Jn nm Yu it=0;it<4000&&nm<600;it++){Jh,m,mp)X d<0&&isfinite(d)){v3+=-d;nm++;}}U nm?(v3/nm)/0.9:1e-6;}B qc xp;Xd va=Yl;Xf qp(Yc L Uw>qP)U;Y f=s.qD(Q5 f>va){va=f;xp=s;}}Xf ur(Z5,RNG&zg,Y qt){qc vb=s;Y T0=k9(s,zg,0),qN=T0,zo=Up/qN,q4=Z2 Zh long
it=0;Uw>qP;it++L(it&255)Jk We t=Z2 Ji/V 1e-9,qt-q4);qN=T0*pow(1e-4,qz);zo=Up/qN;}Jh,m,0)X d<0&&zg.uni()>=u6(d*zo)J2!xn(Xp)O zz(Xp X Uw<vb.q8)vb=s;}s=std::move(vb);}Zx qb{Kd qy=1000000;Yg z9=Zo S q0=0,q2 Q={},qO[K3,zm Q;Yt)Xv f0[528]{},f4[528]{},qo[528]{};Zy nn(Yc){Ks J&w=zm[Xl];w=Xu w+(qO[k]?2:-1),4,20);}x4(s);Ks)q2[Vd=q2[k]+qO[k];q0=q2[N];}Xg qu(S v,Jm){U V{0,Wb-k,k-U5})Wv ks(Yc,Jm J v=Xl;f0[k]=Wb-k;f4[k]=k-U5;qo[k]=zm[v];qO[k]=qo[k]*qu(v,k)Wv x4(Yc){Ks)ks(s,k)Qu zi(H Qy)Ja q0?q2[Uk]-q2[Vb]:0 Qu ye(Jq b,S e)H{B H VH id=Ue,7,8,9,10,11,12,13,14,15};VH v3{},bad{}Kb yf=[](H Xv*p)AL{VH Hf}P r=0;r<2;r++){H X7 sh=r?a-b:e-b;Yr to=r?e:b;Z i=r?b:a;i<to;i+=16){VH x=yf(f0+i)-sh,y=yf(f4+i)+sh,d=x>y?x:y;d=d>0?d:(VH){}X i+16>to)d&=id<X7(to-i);bad|=d>8;v3+=d*yf(qo+i)T!np(bad))U qy T np(v3))U 0;VI t=(W2 v3<<16 W9)+(W2 v3 W9)U0 t[0]+t[1]+t[2]+t[3]+t[4]+t[5]+t[6]+t[7];}using qF=X7 __attribute__((__vector_size__(16)));Ke yg>Yg f5(S xg,S to,S sh,S&q5,yg&x7)H{if(xg>to)Ye S i=xg;B H qF id=Ue,7};qF v3{},nq{}Kb yf=[](H Xv*p){qF Hf}Zh;i<=to;i+=8){qF x=yf(f0+i)-X7(sh),y=yf(f4+i)+X7(sh);qF d=x>y?x:y;d=d>nq?d:nq;if(i+7>to)d&=id<=X7(to-i);qF jz=d>X7(8)X __builtin_memcmp(&jz,&nq,Y1 jz))M v3+=d*yf(qo+i);}q5+=v3[0]+v3[1]+v3[2]+v3[3]+v3[4]+v3[5]+v3[6]+v3[7]U0!x7(q5);}Ke yg>S xh(Ya,S vc,yg x7)H{if(z9)U 0;H Yf=X4;if(Vz==2 J j=m.j,d=c+1,z=-vc X!f5(a,b-1,d-b,z,x7)||!f5(j,c,a-j,z,x7)||!f5(b,j-1,d-j-b+a,z,x7))U qy;U z T Vz J Ve[c],u=qu(x,c),v=qu(y,a)X V Jb>8)U qy;U qo[a]*u+qo[c]*v-qO[a]-qO[c]T f4[a]+c-b+1>8||f0[b]+b-a>8)U qy;Yr z=ye(a,b,c+1)U0 z==qy?z:z-vc Wv jr(Ya,S q5 L z9)U;Yr b3=q0;q0+=q5;Yr a=Vb,c=X4;if(Vz==1){ks(s,a);ks(s,c)U4 Uc<=c;++k)ks(s,k)X q0){Yd=b3?a:0;k<=(b3?c:V8);++k)q2[Vd=q2[k]+qO[k]X b3&&q5)Yd=c+2;k<=Xx)q2[k]+=q5;}}};Xd gi;B X8 us=0.253,gj=1.29,yh=1.16;B X8 r9=2.4;Xf mr(Yc,S u J i=U6,qm=Wu r=1./(Q0,s.qn))C xw[24],zk=0.002+100.0*s.qn;S*jg=ps.Vh+24*u;Z v:za[u]J j=X5,p=Xo(j-1)C u9=sv(Jb Vg(Jb,hc=sv(p,v)Vg(p,v)R dv=Ub(v,i+(i<j)),du=Ub(u,j-(i<j));ll re,rg;if(i<j){ll om=Yj[j]W1[i+1],pm=Yp[j]W7[i+1];re=qR[v]*pm-jc[v]*om;rg=om*jc[u]-pm*qR[u]U4{ll om1=Yj[i+1]W1[j+1],pm1=Yp[i+1]W7[j+1],om2=Yj[i]W1[j],pm2=Yp[i]W7[j];re=om1*jc[v]-pm1*qR[v];rg=qR[u]*pm2-jc[u]*om2 J0 gk=zk*I 0.5,0.06*dv)+Xu 0.65*Y(re)Hz)C gl=zk*I 0.5,0.06*du)+Xu 0.65*Y(rg)Hz)R wa=((gk<=gl?2:1)<<16)|v;Y wb=p<0?0:hc-pw[p]C zn=u9-gi*bw[Vr-k6*wb-(1-k6)*vv[v]*jl-I gk,gl)-zk*(0.25*abs(i-j)/N)X p>=0)zn-=y8*zk*(ul[p]/16.0)X v==za[u].front())zn+=.35*zk;Y z=u9*r,reg=z-(vv[v]+pw[u])*r,di=abs(i+1-j),hd=r*bw[Vr C pu=rg*(r*qx),pv=re*(r*qx)C vd=Xu I pu+.1*du,pv+.1*dv),-1.,3.)C xz=.29*I 8.,.2*I du,dv))-.74*Jo.2*du)-.54*Jo.2*dv)C x8=1.9*z+3.02*reg-1.16*V 0.,reg)-1.18*wb*r-1.37*Jo hd);x8+=xz-.4*I 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==za[u].front());x8-=gj*(p>=0?ul[p]/16.:0.);x8-=yh*(.39*Xu pu,-1.,3.)+.25*Xu pv,-1.,3.)-.24*Xu I pu,pv),-1.,2.)+.71*vd+.51*Xu vd,0.,2.));zn=(1.-us)*zn*(r*4.9)+us*x8-r9*(i+1==j)R k=qm++;Vj k&&xw[k-1]<zn){xw[k]=xw[k-1];jg[k]=jg[k-1];--k;}xw[k]=zn;jg[k]=wa;}}Xd j2(Yc We v3=Hj;Z Vm++v)v3+=abs(Y(qR[v])*Yp[N]-Y(jc[v])*Yj[N])*qx;U Xu 0.003*N/(v3+0.1),0.45,4.0);}Xg ve Q[32],ms[25][32];Xf mt(S u,D sh J cs=I sh,(D)K6);Z8<32;++i J h=ms[cs][i];ve[u][i]=cs?ps[u*24+h]:u;}}Xf mv(D sh){Z8<=N;U1 qd[i][N]=qd[N][i]=0;Yd=1;k<=24;++k We gm=0,g=Jn j Yu i=1;i<=k;++i)g+=Up/i;Z8<k;++i){gm+=g/k;g-=Up/(i+1);Vj j<32&&(j+.5)<32*gm)ms[k][j++]=i;
}}Z u=0;u<N;++u){mt(u,sh)P Vm++v)qd[Vr=(sr(Jb&Xn+((sr(Jb X2<<19);}}Xg mw=2,he=6,my=3;V2 gn(Ua&zg,Qy){Zn r=Vy R u=U3 Zn(Zj(r))*N)V6 X S(r>>Kx(r W9 Xz)*na)W9];X1(r&3)Jk&&xf)u=pz[((r W9 Xz)*xf)W9]R id=0,x=U6,e=ve[u][(r>>35)&31]R v=e Xz;if(U3 r>>47)&7)<mw Hs){id=((r>>56)*Xq)>>8;v=Va[id]X v<0||Xo(x+1)==v){id=qg.uj(u,id,(r>>4)&255);v=Va[id U8}e=v Qu y=X5 X Jw)M Yg x9=x<y;Yg zb=((e W9)&&((r>>40)&3))?Yg(e X2:Yg(r>>42&1)R kg=1+U3(r>>50 Xz)*he)>>14)X U3 r>>43)&7)<my)kg=zb?zd[v]:zh[u];{if(zb?(x+S(x9)<Wb-8||x+S(x9)>U5+8):(y-S(x9)<Qf-8||y-S(x9)>Wf+8))M}if(!(e W9)&&mw>S(r>>47&7)Hs J b4=id;kg=1;if(zb){Vj y+kg<N&&qg.qr[F[y+kg-1]][b4]==F[y+kg])++kg U4{Vj x>=kg&&qg.qr[F[x-kg]][b4]==F[x+1-kg])++kg;}}S z=zb?y+kg:x+1-kg;S a=Vb=x9?I x+1,V 0,z)):y;S b=Vx=x9?(zb?y:x+1):I x,V y+1,z))R c=x9?V y,I N,z)):x+1;X4=c-1;S i=a?Hp-Km,j=F[b-1],k=Kf-1],A=Hp],qO=F[b],qM=c==N?N:Kf];Zj g=qd[i][qO]+qd[j][qM]+qd[k][A],h=Vk[i]+Vk[j]+Vk[k];m.pl=S(g&Yw-S(h&Yw;Qz=S(g Vp-S(h Vp;V9=(Yj[c]W1[b])*(Wr)-(Yp[c]W7[b])*(Wq);Ye}Xg kt Q[6],xc Q,gp;Xd gq,je;B Xv jm Q8;Y4 S vf(Yc,Jq c Uj=Hp-1],v=Kf-1],Ve[c]U0 jm[u][y]+jm[v][x]-jm[u][x]-jm[v][y];}Xf ut(Yc,S u J a=U6+1,n=0,k[6]X a<N)Z z=0;z<K6;z Q9 b=Yk[ps[24*u+z]Xz]R d=abs(b-a)X!b||d<2 Uh v=F[b-1],Ve[b]R A=Ub(x,b)+Ub(y,a)R qP=Ub(u,b-1)+Ub(v,a-1)R g=vf(s,K4-S(gq*28000*Q7(d)/N+.16*I 9,I A,qP)))Q5 n>=6&&g<=k[5]Uh t=I n,5);Vj t&&k[t-1]<g)k[t]=k[t-1],kt[u][t]=kt[u][t-1],--t;k[t]=g;kt[u][t]=y;n=I 6,n+1);}xc[u]=n;}V2 gs(Ua&r,Qy,S kk,S um Uj=Xe(N),x=U6+1 X!xc[u]||x>=N)Wm y=Yk[kt[u][Xe(1+Xe(xc[u]))]]X x>y)Ui(x,y)X!x||x+1>=y)Wm Kw,d=Wu qk=-1e99;Qk<gp;j++){Zn w=Kh R i=1+U3(w V6*kk)V6 R k=(w&15)<(D)um?i:1+U3(w>>8 Xz)*kk)W9)R A=x-(w&16?i:0),qM=y-(w&16?k:0),qP=A+i,qO=qM+k X!A||A<0||qP>=qM||qO>=N Uh f=w&16?vf(s,A,qM):vf(s,qP,qO);ll q8=(Yj[qO]W1[qP])*(Yp[qM]W7[A])-(Yp[qO]W7[qP])*(Yj[qM]W1[A])C q=f-q8*je;if(q>qk)qk=q,a=A,b=qP,c=qM,d=qO,V9=q8 T!a)Hd;m.j=c;W jh=Vt J x=Wd,y=F[j-1],v=Vc,w=F[j]H6(y,w),t=sr(x,w),z=H7);};jh(a,c);jh(b,d);Ye}Xd vg[4096];Xg mz,m0;V2 fan(Ua&r,Qy,Xy gt,Y&zp){Zn a=Kh,b=Kh R u=U3 Zn(Zj(a))*N)V6 X S(a>>Kx(a W9 Xz)*na)W9];X1!(a&3)&&xf)u=pz[((a W9 Xz)*xf)W9]R i=U6+1,e=ve[u][a>>35&31],v=e Xz;if(S(a>>46&7)<mw Hs){v=Va[(a>>56)*Xq>>8 U8 e=v Qu j=X5 X i==j||i-1==j)M Yg zb=e W9&&(a>>40&3)?Yg(e X2:Yg(a>>42&1)X zb?Ub(v,i-(i>j))>8:Ub(u,j-(i<=j))>8)Wm x=i==N?N:Vc,y=!j?N:F[j-1];ll q=Yj[j]W1[i],p=Yp[j]W7[i]C qK=qx*qf*p,qJ=qx*qf*q;S kg=S(a>>43&7)<my?(zb?zd[v]:zh[u]):1+U3(a>>50)*m0)>>14)R mn=i<j?(zb?j+1:0):j+1,mx=i<j?(zb?N:i-1):i-1;if(mn>mx)Wm k=zb?I mx,j+kg):V mn,i-kg);Zj l=qd[Vr,h=Vk[u]+Vk[y];X8 zk=Wi;Y th=1/zo,qk=Jn m1=-1;Qh;t<mz;t Q9 w=k+(zb?t:-t)X w>mx||w<mn)w=zb?mn+t-1:mx-t+1;if(w<mn||w>mx)Yv S o=w?F[w-Km,d=w<N?F[w]:N;Zj ge=l+qd[y][d]+qd[o][x],vc=h+Vk[o]R dg=S(ge&Yw-S(vc&Yw,dr=S(ge Vp-S(vc Vp C xd=vg[b&4095]*th;Y z=gt+dg*zk-dr*2e-6-(Yj[w]W1 Qi*qK+(Yp[w]W7 Qi*qJ+xd;if(z>qk){qk=z;zp=xd;m1=w;m.pl=dg;Qz=dr;Yv}b>>=12 T m1<0)M k=m1;Vb=I{i,j,k});X4=V{i,j,k})-1;Vx=i+j+k-Vb-X4-1;V9=(Yj[k]W1 Qi*p-(Yp[k]W7 Qi*q;Ye}Xg uu,p4;Wl hf(Yb,qb&w,Y xd,X9,RNG&r J Yy=Uk;Yg zw=b-a<c-b;if(I b-a,c-b)>4||c-a<3)M Zn w1[8]={}Kb&jg=zw?ko:kw;W jh=Y8 v Kg*p=&jg[kv*v]P z=0;z<kv;z++)w1[z]|=p[z];}R l=zw?b:a,h=zw?c:b;Yd=zw?a:b;k<(zw?b:c)Wg jh(Xl)R p Q,t Q,n=0,f=0;Yg m2=p4&&Xe(16)<p4;S kh=-1;Z d=0;d<h-l;d Q9 k=zw?l+d:h-d-1,x=Xl;Yg m3=w1[x>>6]>>(x&63)&1 X!m3&&m2&&k==kh){m3=Hk;jh(x)T m3 L n>=uu)M t K5=
x;if(m2&&((zw?zd[x]:zh[x])>1))kh=k+(zw?1:-1)U4 p[a+f++]=x T!n||!f)M if(zw){Hm(F.Zz+a,F.Zz+b,p+a+f);Hm(t,t+n,p+c-n)U4{reverse(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Hm(F.Zz+b,F.Zz+c,p+a+n)Qu dg=0,de=0,xh=-J4,u=Xo(a-1),v=u;ll po=Yj[a],dc Yu i=a;i<=c;i Q9 x=i==c?Xo(c):p[i],y=Xo(i);Zj j=sr(u,x),k=sr(v,y);dg+=S(j&Xn-S(k&Xn;de+=S(j X2-S(k X2;u=x;v=y;if(i==c)Yv S d=Ub(x,i)X d>8)M xh+=d*w.zm[x];dc+=(po-Yj[Yk[x]])*jc[x];po+=qR[x]T Uw+dc>qP||dg*Xr-de*2e-6-qf*dc*qx+xd<=qa*xh)M Hm(p+a,p+c,F.Zz+a);s.zf(a,c-1);Uw+=dc;s.Gi+=dg;s.Ei+=de;s.k5();w.jr(s,m,xh);Ye}Xd wc[65536],b5,v4;Xg gu,b6;Wl m4(Ua&r,Qy,Xy qa,Y&zp J a=(xf&&Xe(4)Jk)?(Yk[Qw]+1)%N:Xe(N)R jj=I N-a,Xe(16)<b6?zd[Hp]]:1+Xe(gu))R b=a+jj,Ve[b-1],fn=0,fo=N-jj;Z i=a;i<b;i++Uj=Vc;fn=V fn,Qf-i+a);fo=I fo,Wf-i+a)P v:km[u])if(X5<a)fn=V fn,X5+1)P U7)if(X5>=b)fo=I fo,X5-jj)T fn>fo)Wm l=Xo(a-1),h=Xo(b)Kb zn=Vt){Zj z=sr(K7 U0 S(z&Xn*Wi-S(z X2*2.e-6;}C jl=Ki*(Wr),b7=Ki*(Wq)C c0=zn(l,x)+zn(y,h)-zn(l,h)-jl*Yj[a]+b7*Yp[a];D hg=Kh Xz;Y qN=b5/zo,ss=Jn q3=-1;Y qk=c0+qN*v4*wc[Kh Xz]-I 2.e-3,qa*8);Yd=fn;k<=fo+jj;k++L(k>=a&&k<=b)||(k<a?k:k-jj)<fn||(k<a?k:k-jj)>fo Uh i=Xo(k-1),j=Xo(k)C z=zn(i,x)+zn(y,j)-zn(K7-jl*Yj[k]+b7*Yp[k]C nx=wc[(hg+k)Xz]*qN;if(z+nx>qk)qk=z+nx,q3=k,ss=nx T q3<0)M Vb=I a,q3);X4=V b,q3)-1;Vx=q3<a?a:b;z5(Xp;zp=V 0.,ss);Ye}Xg nu,yl Q[12],nr Q;Xf zt(){Z Vm v Q9 n=Wu ug[12]P Z4{if(qo[Vr<-1e6 Us x=qo[Vr-jl*pw[u]R t=I 11,n)X n==12&&x<=ug[11])O Vj t&&x>ug[t-1])ug[t]=ug[t-1],yl[v][t]=yl[v][t-1],t--;ug[t]=x;yl[v][t]=u;n=I 12,n+1);}nr[v]=n;}}Xg vh;Xd js,z2,vi;Xd we,m5,m6,zx;B array<ll,3>m7[24];Xg q6;Xg nv,vj;Xd wf;Xg f6 Q8;Xg b8,m8;Ke qN,class qF>AL Kc swing(qN*A,S x,S y,S W5,S Xw){qN t[528];Yr n=x+y,qS=32/Y1(qN)Kb zp=[](qN*to,H qN*xg,S n,qN jh)AL{S i=0;qF v Zh;i+qS<=n;i+=qS){Zw&v,xg+i,Jz;v+=jh;Zw to+i,&v,32)T i<n L n>=qS){Zw&v,xg+n-qS,Jz;v+=jh;Zw to+n-qS,&v,32)U4 for(;i<n;U1 to[i]=xg[i]+jh;}};zp(t,A,n,0);zp(A,t+x,y,W5);zp(A+y,t,x,Xw);}Kc uv(Hx Qy,S q5 L w.z9){zz(Xp;U;}Yr a=Vb,x=Vx-a,y=Uk-Vx,n=x+y,e=a+n,q=I x,y)R*p=F.Vh X q<=4){B Wn id=Ue,7};B H VS is=Ue,7}J1 up=x<=y;Yr l=n-q,xg=up?q:-q,W5=up?0:q,c4=a+(up?l:0),hh=up?a:Vx;Yr dO=up?S(Yj[a]W1[Vx]):S(Yj[e]W1[Vx]),dP=up?S(Yp[a]W7[Vx]):S(Yp[e]W7[Vx])R w2[4];Z7<q Wg w2[k]=p[hh+k]R*H TO=(S*)Yj+1,*H TP=(S*)Yp+1;W xx=Y8 o)AL{Yr k=a+W5+o;Wn in=id<l-o;H VS is2=is<X7(l-o)Kb nw=Y8*A,S jh)AL{VI v,w;Zw&v,A+k+xg,Jz;Zw&w,A+k,Jz;v=in?v+jh:w;Zw A+k,&v,Jz;}Kb ny=[&](Xv*A,S jh)AL{VS v,w;Zw&v,A+k+xg,16);Zw&w,A+k,16);v=is2?v+X7(jh):w;Zw A+k,&v,16)U0 v;};nw(p,0);nw(TO,dO);nw(TP,dP);ny(w.f0,xg);ny(w.f4,-xg);ny(w.qo,0);}X up)Z o=0;o<l;o+=8)xx(o);Yq Z o=(l-1)&~7;o>=0;o-=8)xx(o)R uo=TO[c4-1],up2=TP[c4-1];Z7<q Wg{Yr v=w2[k],z=c4+k;H W&f=y5[v];p[z]=v;TO[z]=uo+=f.o;TP[z]=up2+=f.p;w.f0[z]=f.e-z;w.f4[z]=z-f.l;w.qo[z]=w.zm[v];}Uc<e Wg Yk[Ul]=k U4{S*z=p+a,t Q X x<y){Zw t,z,Vf*x)W8(z,z+x,Vf*y);Zw z+y,t,Vf*x)U4{Zw t,z+x,Vf*y)W8(z+y,z,Vf*x);Zw z,t,Vf*y);}ll o=Yj[a],r=Yp[a];Uc<e;k Q9 v=Ul;W&z=y5[v];X5=k;Yj[Vd=o+=z.o;Yp[Vd=r+=z.p;w.f0[k]=z.e-k;w.f4[k]=k-z.l;w.qo[k]=w.zm[v];}}S b3=Hq;Hq+=q5;if(b3||Hq J q4=b3?Jp[a]:0;Uc<e;k+=8){VS u,v,c;Zw&u,w.f0+k,16);Zw&v,w.f4+k,16);Zw&c,w.qo+k,16);u=u>v?u:v;u=u>0?u:(VS){};u*=c;VI d=Ys(u,VI);Zw w.qO+k,&d,Jz;}Uc<e Wg Jp[Vd=q4+=w.qO[k]X Hq L!b3)fill(Jp+1,Jp+a+1,0)X!b3)fill(Jp+e+1,Jp+N+1,q4);X1 q5)Yd=e+1;k<=Xx)Jp[k]+=q5;Qg Vb)s.u9(Vb-1);s.u9(Vb+y-1);s.u9(X4);Uq);}Zx v5
{S ym Q[16],qj=0;Yg x6=Zo Zy xt(){W6 fill_n(ym[u],16,-1)P Z4 Qh;t<Xq;t Q9 v=Va[t]X v>=0)ym[v][t]=u;}}Zx n0{S i,j,k;}R gv(Yc,S g,n0*hj,S c5 L!x6||Xq<4)U 0;Yr u=F[g-1],v=F[g]R m=0,l=0,r=0,vc[4],kq[4],t=qj;W n5=Vt,Jm L i<j?(k<i||k>j):(k>j&&k<i))hj[m++]={i,j,k};}X++qj>=Xq)qj=0;W jh=Vt,S t J a=Wd,b=F[j]R h=i-1,k=j+1;h=V 0,i-zh[a]),k=I N,j+zd[b]);n5(i,j,k);n5(i,j,h);};constexpr S w3=2;Z z=0;z<Xq;z++){t=(t+1==Xq?0:t+1)R a=ym[v][t],b=Va[t]X a==u||b==v Uh i=a==-1?-1:Yk[a]+1,j=b==-1?-1:Yk[b]X i==-1&&j==-1)O Yg p=l<w3&&a!=-1&&i!=g+1,q=r<w3&&b!=-1&&j+1!=g;Z x=0;x<l;x++)if(vc[x]==a)p=Zo Z x=0;x<r;x++)if(kq[x]==b)q=Zo if((p||q)&&a!=-1&&b!=-1&&i!=g+1&&j+1!=g)n5(g,j,i)X p){vc[l++]=a;jh(i,g,t)T q){kq[r++]=b;jh(g,j,t)T l>=w3&&r>=w3)Yv}U m;}}z3;Zx Tide{S at=2048,gw[32768]R xt(ll c,ll g,ll e)H{Zn t=c*0x9e3779b97f4a7c15ULL+g*0x8790f6a1bc12b059ULL+e*0xd6e8feb86659fd93ULL;U t>>49;}Yg m9(Ya,Y j3)Ja at-gw[xt(Uw+V9,s.Gi+m.pl,s.Ei+Qz)]<=32 Wv ja(Yc){gw[xt(Uw,s.Gi,s.Ei)]=++at;}}vx;Xg vk[24][3],b9[24][3];Zx hl{Y zj=0,yo=0,j4,ki,j5,z7=0,rr[Hn,bb[Hn;E rf[Hn,bf[Hn;Zy x4(){zj=0 Wv jr(Yc,Y qz){j4=Xr;ki=Q0,s.qn)C jb Q;X3(pw,N,rr);X3(vv,N,bb);rr[N]=bb[N]=-1e9;Z7<V8;k++Uj=Xl,v=F[Vd;D e=Vk[u];jb[k]=pw[u]+vv[v]-(e&Yw*j4+(e X0 Qu x=V8-V 1,N/Jz;X6(jb,jb+x,jb+V8)C h=jb[x]+.035*ki X!z7)z7=h;Yq z7+=.22*(h-z7);yo=V.03*ki,z7);zj=.855;zj*=Xu.958-qz,0.,.16)*6.25;j5=.70*ki;Z u=0;u<=N;u++)rf[u]=E(rr[u]-yo),bf[u]=E(bb[u]);}Z0 E c6(S u,S v,Zj e)H{Y z=rr[u]+bb[v]-(e&Yw*j4+(e X0;U E(zj*Xu z-yo,0.,j5));}Z0 Y wg(S x,S y,S z,S A,S qP,S qM,Zj e,Zj f,Zj g,Zj h,Zj i,Zj j)Ja c6(x,qP,e)+c6(y,qM,f)+c6(z,A,g)-c6(x,A,h)-c6(y,qP,i)-c6(z,qM,j);}Z0 Y jh(Ya)H{if(!zj||Vz)U 0.;Yf=X4;S x=a?Hp-Km,y=F[b-1],z=Kf],A=Hp],qP=F[b],qM=c+1<N?Kf+Km;U wg(x,y,z,A,qP,qM,qd[x][qP],qd[y][qM],qd[z][A],Vk[x],Vk[y],Vk[z]);}}zu;Zx db{Zx Way{X7 a,b;S f7;Ho hn{Way fp[2];};hn ho Q8;Zx wh{X7 i,j,x,y;};wh ja(Ya,S g J l=Vb,c=Vx,h=Uk;S zi=g==l?h:g==c?l:c,gx=g==l?c:g==c?h:l;S a=F[g-1],b=F[g],x=Xo(zi-1),y=Xo(gx)U0{(X7)a,(X7)b,(X7)x,(X7)y}Wv wi(wh u L xe)Ui(u.i,u.j),Ui(u.x,u.y)Kb&h=ho[u.i][u.j]R n=2;Jm=0;Vj k<n-1&&(h.fp[k].a!=u.x||h.fp[k].b!=u.y))k++Zh;k;k--)h.fp[k]=h.fp[k-1];h.fp[0]={u.x,u.y,vx.at}Qu f8(Yc,S g,v5::n0*c5,S tc J a=F[g-1],b=F[g]Kb&h=xe?ho[b][a]:ho[a][b]R n=2;Z v=0;v<n;v++Kg q=h.fp[v]X!q.f7)Yv S x=q.a,y=q.b;if(xe)Ui(x,y)R i=x<0?0:Yk[x]+1,j=y<0?N:Yk[y]X i==g||j==g)O W jh=Y8 p,S q,Jm L p==q||p==q+1||p<1||q>=N||k<0||k>N||tc>=60)U;if(p<q?(p<k&&k<q):(k<=q||k>=p))U;if(k==q||k==p)U;c5[tc++]={p,q,k};}X j<N)jh(g,j,i);X1 i>0)jh(i,g,j);}U tc;}}kl;Zx Memo{Zx Cell{D xw;S f7;E j6;}gy[65536];D hp(Ya){D x=F[Vb]*509+F[Vx],y=F[X4]*509+F[Vx-1];D z=(Xo(Vb-1)+1)*509+Xo(Uk)+1;U x*0x9137bc35u+y*0x9e3779b9u+z*0xa92d143du;}}gz;Xg jt;Wl ku;Kd g0=5;Wl z4(Hx Qy,Y j6,X9,S q9 L q9==q6)ku=false,jt=8;D xt=gz.hp(Xp;W&ta=gz.gy[xt W9];E n6=j6;if(ta.f7&&ta.xw==xt&&vx.at-ta.f7<1024&&j6<=ta.j6+.024*zx)Wm vc=J4;m7[q9]={Uw,s.Gi,s.Ei}Kb no=[]Vl{M}R v=Ju,m,vc,no)X v==w.qy)M uv(s,w,m,v);j6-=v*qa;S n7[3]={Vb,Vb+Uk-Vx,Uk}R g=-1;Y g1=1e5;W wj=Y8 k L k<=0||k>=N)U;S x=F[k-1],y=Xl;Zj e=Vk[x]C z=(e&Yw*Xr-Hl*((e Vp*.001)-pw[x]-vv[y]X z<g1)g=k,g1=z;}P t=0;t<3;t Q9 k=n7[t];wj(k);vk[q9][t]=Xo(k-1);b9[q9][t]=Xo(k);}Yd=q9+1;k<=q6 Wg Qk<3;j Q9 x=vk[k][j]X x>=0&&Xo(Yk[x]+1)==b9[k][j])wj(Yk[x]+1)T g>0 Uj=F[g-1],v=F[g]R j5=I K6,m8)R n=I nu,nr[v])C qk=q9
?-z2:0.,yp=Wu j7=q9?-z2-m5*zx:0.;Y wk=q9?m6*zx:0.;qw uw,vl;S g3=N,g4=N J1 p5=q9&&!ku;Y Xw=qk,kj=0.;S ux=j5+n;S tb=ux?b8:0;v5::n0 jd[64]R tc=z3.gv(s,g,jd,g0);tc=kl.f8(s,g,jd,tc);Yt)Xg ci[136],cj[136],ck[136]R ns=0;Yr*qK=F.Vh,*qJ=Yk.Vh;H ry*TO=Yj,*TP=Yp;Z t=tc;t--;Kg&o=jd[t]X o.i==o.j||o.i==o.j+1)O ci[ns]=o.i;cj[ns]=o.j;ck[ns++]=o.k T tb J pi[12],pj[12],k0[12],k1[12],l0[12],h1[12],use[12]P z0=0;z0<ux;z0 Q9 z=j5==n?(z0>>1)+((z0&1)?j5:0):z0,i=g,j=g;if(z<j5)j=qJ[ps[u*24+z]Xz];Yq i=qJ[yl[v][z-j5]]+1 J1 in=i>j;Yr a=in?j:i,b=in?i:j;pi[z0]=i;pj[z0]=j;use[z0]=2*U3 i!=j)&(i!=j+1));k0[z0]=in?b:a;l0[z0]=in?a+1:0;k1[z0]=in?a:b;h1[z0]=in?b-1:N;}Qh,z=0,kg=1;t<tb;t+=2){ci[ns]=ci[ns+1]=pi[z];cj[ns]=cj[ns+1]=pj[z];ck[ns]=V l0[z],k0[z]-kg);ck[ns+1]=I h1[z],k1[z]+kg);ns+=use[z]X++z==ux)z=0,++kg;}}Z t=ns;t&7;t++)ci[t]=ck[t]=1,cj[t]=2;Wn qQ=W2{}+524287;Xh sf=Xr,cf=Ki,pf=qa,sc=.72*zx,sl=zu.j4,li=zu.j5,st=zu.zj,rm=j6;Yr*lk=(Yr*)Vk,*jn=(Yr*)qd;W f9=[](VI x)AL{U Ys(x,VF);}Kb td=[Ky,q-(q>0?W2{}+1:W2{}))U0 q==0?W2{}+N:x;}Kb yq=[Ky,q+(q==N))U0 q==N?W2{}+N:x;}Kb w4=[&](VI x,VI y,VI e)AL{VF z=(VF)qv(zu.rf,x)+(VF)qv(zu.bf,y)-f9(e&qQ)*sl+f9(W2((VU)e Vp)*2e-6f;z=z>0?z:(VF){}U0 z<li?z:(VF){}+li;};Yt)B E wl[136];B D Wt z8[17];{Xh g1=E(j7)-1e-6f;Qh;t<ns;t+=8){Wn qE=*(VI*)(ci+t),qI=*(VI*)(cj+t),K=*(VI*)(ck+t),rh=qE<qI?qE:qI,hq=qE+qI-rh,qG=rh<K?rh:K,qO=hq>K?hq:K,qM=qE+qI+K-qG-qO;VI ok=(K!=rh)&(K!=hq)&~((qG==Vb)&(qO==Uk)&(qM==n7[1])Q5!w.z9)ok&=(ba(w.f4,qG)+qO-qM<=8)&(ba(w.f0,qM)+qM-qG<=8);Wn x1=td(qE),y1=yq(qE),x2=td(qI),y2=yq(qI),x3=td(K),y3=yq(K);Wn f1=qv(jn,x1*505+y2),f2=qv(jn,x2*505+y3),f3=qv(jn,x3*505+y1);Wn l1=qv(lk,x1),l2=qv(lk,x2),l3=qv(lk,x3);H VU A=(VU)(f1+f2+f3),qC=(VU)(l1+l2+l3);Wn po=qv(TO,qE),pp=qv(TP,qE);VF te=rm+f9(W2(A&(VU)qQ)-W2(qC&(VU)qQ))*sf-f9(W2(A Vp-W2(qC Vp)*2e-6f-(f9(qv(TO,K)-po)*f9(qv(TP,qI)-pp)-f9(qv(TP,K)-pp)*f9(qv(TO,qI)-po))*cf;if(Hq)te+=pf*f9(qv(Jp,qO)-qv(Jp,qG)Q5 st){ok&=te+sc>g1;te+=st*(w4(x1,y2,f1)+w4(x2,y3,f2)+w4(x3,y1,f3)-w4(x1,y1,l1)-w4(x2,y2,l2)-w4(x3,y3,l3));}*Yn(wl+t)=te;z8[t>>3]=tf(ok&(te>g1));}}Qh;t<ns;t+=8){for(D f=z8[t>>3];f;f&=f-1 L wl[t+Ur(f)]<=E(j7)-1e-6f)O Yr q=t+Ur(f),i=ci[q],j=cj[q],k=ck[q],a=I K7,b=V K7,qG=I a,k),qO=V b,k),qM=a+b+k-qG-qO;Yr xi=i?qK[i-Km,yi=i<N?qK[i]:N,xj=j?qK[j-Km,yj=qK[j],xk=k?qK[k-Km,yk=k<N?qK[k]:N;H ll po=TO[i],pp=TP[i];qw h;h.a=qG;h.b=qM;h.c=qO-1;h.dC=(TO[k]-po)*(TP[j]-pp)-(TP[k]-pp)*(TO[j]-po);Zj e1=qd[xi][yj],e2=qd[xj][yk],e3=qd[xk][yi],A=e1+e2+e3,qC=Vk[xi]+Vk[xj]+Vk[xk];h.pl=S(A&Yw-S(qC&Yw;h.pn=S(A Vp-S(qC Vp C te=j6+h.pl*Xr-.000002*h.pn-h.dC*Ki;S d=w.zi(h)C dd=0;if(zu.zj L te+qa*d+.72*zx<=j7)O te+=dd=zu.wg(xi,xj,xk,yi,yj,yk,e1,e2,e3,Vk[xi],Vk[xj],Vk[xk])T te+qa*d<=j7 Uh p=Ju,h,d,Y8 z){U te<=qa*z+j7;}Q5 p==w.qy||te<=qa*p+j7 Us bc=j6+xo(s,h,1,qf)+dd;Y j3=bc-qa*p;if(j3<=j7)O array<ll,3>xw{Uw+h.dC,s.Gi+h.pl,s.Ei+h.pn}R ix=q9;Vj ix<=q6&&m7[ix]!=xw)ix++X ix<=q6 J2 j3>0 L vx.m9(s,h,j3)||!ql(s,h))O W df=kl.ja(s,h,g)X q9&&jt){--jt;if(z4(s,w,h,p*qa,Wz(df);Ye}}kl.wi(df);uv(s,w,h,p);Ye}{W n9=Y8 x,S y,Zj e L x==N||y==N)U 0.;Y q=Wx U0 q-(e&Yw*Xr+Hl*((e Vp*.001);}C c5=V{n9(xi,yj,e1),n9(xj,yk,e2),n9(xk,yi,e3)});j3+=I wk,we*c5)X j3<=(p5?Xw:qk)Uh x=qK[qG],y=qK[qO-1]X nv-f6[x][y]<vj)j3-=wf*zx;if(j3<=(p5?Xw:qk)||!ql(s,h)J2 j3>qk L p5)vl=uw,Xw=qk,kj=yp;qk=j3;uw=h;yp=bc;g3=x;g4=y;}X1 h.a!=uw.a||h.b!=uw.b||h.c!=uw.c){vl=h;Xw=j3;kj=bc;}j7=V j7,(p5?Xw:qk)-wk);}Qg uw.b){db::wh fp=kl.ja(s,uw,g)X z4(s,w,uw,yp,Wz(fp);Ye}f6[g3][g4]=
nv;if(vl.b&&!ku){ku=Hk;db::wh fp=kl.ja(s,vl,g)X z4(s,w,vl,kj,Wz(fp);Ye}}}}qw cb;cb.a=Vb;cb.c=X4;cb.b=n7[1];cb.dC=-V9;cb.pl=-m.pl;cb.pn=-Qz;uv(s,w,cb,-v);ta={xt,vx.at,n6};M}Zx tj{S w5=0,n Q,zr Q;Zy jr(Yc){++w5 Xb Uj=Xl,v=Xo(k+1)X n[u]&&zr[u]==v)n[u]++;Yq n[u]=1,zr[u]=v;}}Y zj Yz Ja n[a]&&zr[a]==b?Jo Y(n[a])/V w5,1)):0.;}}xq;Zx wm{using dh=Zn;Kd qQ=3841,qL=8192,K=12288,qI=4096;Zx Arc{X7 v,kh;Ho dj{S hr,qr;Y wl;Ho ht{dh xw;S tk;ll yr;dh ri;Ho Map{ht v6[qQ+1]R qm=Jn jg[qL]={};Xv W5[4][qI],qr[4][qQ+1];Zy x4(){qm=0;Uu(jg,0,Y1(jg));Uu(W5,0,Y1 W5)Qu qj(dh x){D g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Vj jg[g]&&v6[jg[g]].xw!=x)g=(g+1)&(qL-1)U0 g Qu jh(dh x,dh ri=0 J&i=jg[qj(x)]X!i){i=++qm;v6[i]={x,-1,0,ri}P b=0;b<4;b++Kg&w=W5[b][(ri>>(b*12))&(qI-1)];qr[b][i]=w;w=i;}}U i;}}tl[2];dj g5[2][K];Arc tn Q[K];Xv p[qQ]Q;dh xw Xk,mc[qQ],tag Q,tq[qQ]R n=Jn size=3840;Y q4=0.283,qr=q4;wm(){RNG r(93979)P z=0;z<512;z++){xw[z]=(Kh&~511ull)|z;if(z<505)tag[z]=Kh&~(dh(qI-1)<<((z&3)*12));}}Zy nk(Yc,Y qz L qz<qr||n>=size||n>=qQ-1)U;X3(F.Vh,N,p K5);qr+=(.985-q4)/size Wv uy(Z5,Y jz,S ys=0,Y qf=1.){X3(F.Vh,N,p[n])R r=n+1-ys Y3(mc,r,0)Y3(tq,r,0);Map*x=tl,*y=tl+1;dj*u=g5[0],*v=g5[1];x->x4();x->v6[x->jh(0)].tk=0;u[0]={N,-1,0}C j4=Wi;Y qk=Q2;S end=-1,hu=-1;Y zp=0;W w=[&]Yz{Zj h=qd[a][b]U0(h&Yw*j4-(h X0;}R by[qQ]Xb L!(k&3)&&Z2>jz)Yv y->x4()P j=0;j<r;j Q9 v=p[j+ys][k];mc[j]^=xw[v];tq[j]^=tag[v];by[j]=y->jh(mc[j],tq[j])Qu q=Jn b4=Xl,y8=k?F[k-Km;zp+=w(y8,b4)W1[k]*jc[b4]*qx*qf;Z h=1;h<=x->qm;h++){ht&xg=x->v6[h]X xg.tk<0)O Z b=0;b<4;b++)Z t=y->W5[b][(xg.ri>>(12*b))&(qI-1)];t;t=y->qr[b][t]){dh q5=xg.xw^y->v6[t].xw;S z=q5&511 X(z&3)!=b||z>=N||q5!=xw[z]||lo[z]>k||hi[z]<k Us bc=-1e30;S arg Yu i=xg.tk;i>=0;i=u[i].qr We f=u[i].wl+w(u[i].hr,z)X f>bc)bc=f,arg=i;}bc-=xg.yr*jc[z]*qx*qf;ht&to=y->v6[t];to.yr=xg.yr+qR[z]X q>=K)O tn[k][q]={(X7)z,(X7)arg};v[q]={z,to.tk,bc};to.tk=q;if(t==by[r-1]J zr=k+1<N?F[Vd:N;Y f=bc-zp+w(z,zr)-w(b4,zr)X f>qk)qk=f,end=k,hu=q;}++q;Qg!q)Yv Ui(Jb;Ui(x,y)T end<0)U;W p6=F;Yd=end;k>=0;k--Kg a=tn[k][hu];hu=a.kh;p6[k]=a.v T zl(p6)&&nb(p6)>s.qD()+Q2 L x0(p6)<=qP)s.x4(p6),U2 X1 qf<2.5&&Z2<jz)uy(s,jz,ys,qf==1.?1.5:2.5);}}};B wm ft;Zx Flow{Zn wn Q[8]={};Xv kh Q={},vd Q={}R wo=Wu uv=1.,hv=1.,uz=1.,u0=-1.;Zy p7(Yc,Y qs J hw=0,jh=0,g6=0 Xb Uj=Xl,v=k==V8?N:F[Vd;Zn&jg=wn[u][v/64],h=Jl(v&63);hw+=v!=kh[u];jh+=!(jg&h);jg|=h;g6+=I 12,abs(vd[u]-k));vd[u]=k;kh[u]=v T++wo==1)U;Y z=hw+.03*N;uv+=.2*Q7(hw)/N-uv);hv+=.2*(jh/z-hv)C ts=Xu g6/(9.*z)-(1.23-.46*qs),-.55,.55);uz=exp(0.5625*ts)C cd=hv;if(u0<0&&qs<js&&qs>=.18&&cd<0.07){u0=qs;js=qs;}}}vy;Zx tt{S yt=1,ce=12,g7=5;S g8=2048,um=5;Y yu=.35,q4=.28;Zx tu{ll q8;Y xw;S mh,j3,g9,q5;Ho hx{tu a[16]R n,cg;Zy c4(tu q J j=n++;Vj j&&a[j-1].xw<q.xw)a[j]=a[j-1],--j;a[j]=q;}Ho bd{qw m;S hy=0,q5=Wu zn=0,xw=0;};Xd ch(Y amp,D uk,S u,Kr amp*wc[((uk^D(u*509+v))*0x9e3779b9u)W9];}Yg cl(Yc,H qb&w,S h,X9,Y xd,Y bg,D uk,bd&p6){hx x9[41],zw[41]R wp[2]={};X8 j4=Wi J1 dk=kd+s.G>=1.;Yr f=F[h-1],t=F[h];D z7=qd[f][t]P zb=0;zb<2;zb Q9 n=zb?N-h:h;W cm=zb?zw:x9;Z vm=0;vm<=I n-1,ce);vm Q9 i=zb?h+vm:h-vm;S u=zb?Vc:Wd X Ub(u,h-1+zb)>8||(!vm&&yt==2))O W&q=cm[wp[zb]];q.n=0;q.cg=u X!vm)q.c4({0,0,h,0,0,0});Yq Z jj=1;jj<=I n-vm,g7);jj Q9 c=zb?i+jj:i-jj;qw m;Vb=zb?h:c;Vx=i;X4=(zb?c:h)-1 X!ql(Xp)Yv S q5=Ju,m,J4,[]Vl{M}Q5 q5==w.qy Uh p=c?Kf-Km,d=c<N?Kf]:N;D vc=qd[p][d]+qd[Wd][Vc];D x8=zb?qd
[p][t]+qd[Wd][d]:qd[p][Vc]+qd[f][d]R g=S(x8&Yw-S(vc&Yw,r=S(x8 Vp-S(vc Vp;ll dm=(Yj[Uk]W1 Qi*(Yp[i]W7[Vb])-(Yp[Uk]W7 Qi*(Yj[i]W1[Vb]);q.c4({dm,g*j4-r*.000002-dm*Ki-q5*qa,c,g,r,q5})T q.n)++wp[zb];}}Ql<wp[0];a++)Z b=0;b<wp[1];b++Kg&x=x9[a]Kb&y=zw[b]R u=x.cg,v=y.cg X(u==f&&v==t)||(yt==3&&u!=f&&v!=t))O D e=qd[Vr R g=S(e&Yw-S(z7&Yw,r=S(e Vp-S(z7 Vp C tv=g*j4-r*.000002+xd;Y tw=ch(bg,uk,Jb C vn=Qx;Z8<x.n;U1{W&l=x.a[i]X dk&&l.xw+y.a[0].xw<vn)Yv Qk<y.n;j++Kg&z=y.a[j]X dk&&l.xw+z.xw<vn)Yv qw m;Vb=l.mh;X4=z.mh-1;Vx=U6+1;m.j=X5;m.pl=g+l.j3+z.j3;Qz=r+l.g9+z.g9;V9=l.q8+z.q8;S q5=l.q5+z.q5;Y d=U9,qf)-qa*q5;if(d+xd<=0 Us q0=d+xd+tw;if(q0>p6.xw)p6={m,h,q5,d,q0},vn=Qx;}}}U p6.hy!=0;}Xf dn(Hx bd&p6 Kg&m=p6.m;S h=p6.hy;W b=F.Zz X Vx<h)rotate(b+Vb,b+Vx,b+h)X m.j>h)rotate(b+h,b+m.j,b+Uk);J5 Uq);w.jr(s,m,p6.q5);}Yg ea(Un J h=1+Xe(V8)X xf&&Xe(8)<um)h=I V8,Yk[Qw]+1);bd a;D uk=Kh X!cl(s,w,h,Ut,vg[uk&4095]/zo,yu/zo,uk,a))M dn(s,w,a)X!Hq)U2 Ye}};Xf jo(Yc){Ql<N;++a){y9[a]=-1e9;Z c:za[a])y9[a]=V y9[a],sv(a,c)Vg(a,c)-k6*vv[c]);}}Xf cn(Z5,qb&w,D qe){xe=!xe;Ui(qR,jc);Ui(km,xv);Ui(kw,ko);reverse(ud.Zz,ud.Qb);Xa J l=lo[i];lo[i]=V8-hi[i];hi[i]=V8-l;y5[i]={S(qR Qi,Jf};Ui(pw[i],vv Qi;xc[i]Yu j=0;j<i;j++){Ui(SR[i*N+j],SR[j*N+i]);Ui(jm[Vs,jm[j]Qi;Ui(bw[Vs,bw[j]Qi;Ui(qo[Vs,qo[j]Qi;Ui(f6[Vs,f6[j]Qi;}}Qh;t<Xq;t Q9 a Q Y3(a,N,-1)P Z4{S v=Va[t]X v>=0)a[v]=u;}W6 Va[t]=a[u];}qg.v2()Kb eb=[&](qc&x){reverse(x.p.Zz,x.p.Qb);x.Wc;};Ui(zd,zh)X xq.w5){tj ml{};ml.w5=xq.w5 Y3(ml.zr,N,-1 Vv a Q9 b=xq.zr[a]X b>=0)ml.zr[b]=a,ml.n[b]=xq.n[a];}xq=ml T vy.wo J vc Q Y3(vc,N,N Vv a++){vc[vy.kh[a]]=a;vy.vd[a]=V8-vy.vd[a];}X3(vc,N,vy.kh Vv a++){vy.wn[a][N/64]&=~(Jl(N%64))P b=0;b<a;b++Kg&x=vy.wn[a][b/64]Kb&y=vy.wn[b][a/64]X((x>>(b%64))^(y>>(a%64)))&1)x^=Jl(b%64),y^=Jl(a%64);}}}eb(s);eb(xp);w.x4(s)Xb)Jp[Vd=Jp[k]+w.qO[k];Z8<ft.n;U1 reverse(ft.p[i],ft.p[i]+N)R dq Q,ds Q;W6{S a=Qf,b=Wf P v:km[u])a=V a,X5+1)P U7)b=I b,X5-1);dq[u]=a;ds[u]=b;}X8 wg=.47,dis=.65,q8=.72;W6 Z Vm v++)if(qo[Vr>-100. J i=U6,j=X5;W wq=Y8 a,Jm,S d J q3=k-(d<k)C ye=Y((Yj[k]W1[d])*jc[a]-(Yp[k]W7[d])*qR[a])*qx;S kg=V 0,V dq[a]-q3,q3-ds[a]))U0 q8*Xu ye,-.4*zx,2.*zx)+dis*zx*Jo.24*kg);}C hd=I wq(u,j,i),wq(v,i+1,j));qo[Vr=sv(Jb*s.qn-Hl*rv(Jb-.075*bw[Vr-wg*(hd+zx*.55*abs(i-j)/N);}jx(H8);s.Wc;xp.Wc;jo(s);k8(s);}Kd v7=32,wr=5;Y9 Y w6=.29,tx=1.3;Wl hz(Un Uj=Xe(N)X xf&&Xe(3)Jk)u=Qw R Hg(Xe(3)Jk&&nr[u]){v=u;u=Wa,5))]Qu b=U6+1,c=X5 X b+2>c)Wm l=I b,1+Xe(wr)),q=I N-c,1+Xe(wr)Q5 Xe(2))l=zh[u]X Xe(2))q=zd[v]R a=b-l,d=c+q;if(a<0||d>N)Wm fn=V{b+1,Qf-4,Wb-5}),fo=I{c-1,Wf+6,U5+5}Q5 fo<fn)M ll qG=Wq,qB=Yj[d]W1[c],qK=Wr,qJ=Yp[d]W7[c]R Ve[d-1],i=a?Hp-Km,j=d==N?N:F[d],f=F[b],t=Kf-1];D jh=qd[i][f]+qd[t][j]+qd[Vr;D sub=Vk[i]+Vk[u]+Vk[t]+Vk[y]C uq=tx/zo;Y qk=0;tt::bd p6;Z h=fn;h<=fo;h Q9 k=F[h-1],z=F[h];D A=jh+qd[k][x]+qd[y][z],B0=sub+Vk[k];qw m;Jt=b;m.j=c;X4=d-1;m.pl=S(A&Yw-S(B0&Yw;Qz=S(A Vp-S(B0 Vp;V9=(Yj[h]W1[b])*qK-(Yp[h]W7[b])*qG+(Yp[c]W7[h])*qB-(Yj[c]W1[h])*qJ;Y kj=vg[Kh&4095]*uq;Y rj=m.pl*Wi-Qz*2.e-6-V9*Ki+kj;if(rj+qa*J4<=qk)O qw p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;W no=[]Vl{M}R x9=Ju,p,w.zi(p),no)X x9==w.qy Uh zw=Ju,p2,w.zi(p2),no)X zw==w.qy Us q5=U9,qf)+kj-qa*(x9+zw)X q5<=qk||!ql(s,p)||!ql(s,p2))O qk=q5;p6={m,h,x9+zw,q5,q5}T!p6.hy)M tt::dn(s,w,p6)X!Hq)U2 Ye}Zx Drift{X7 h0[32]Q;S at=Wu ty=-1;Y p7(Yc,S n,Y bh,S jv,Y vo,Y jl J v8=0,xt=at++%n;Xa Uj=Vc,v=Xo(i+
1);v8+=h0[xt][u]!=v;h0[xt][u]=v T at<=n)U 1.;Y v9=(v8+.05*N)/(jv+.05*N)C b4=(N*(1.-exp(-vo*8192*n*.46/N))+.05*N)/(bh+.05*N)C rel=Xu v9/b4,.35,2.5)X ty<0)ty=rel;ty+=.17*(rel-ty)U0 pow(ty,jl);}}tz;Zx Purse{Y c Q,p Q,ec Q,bb Q;Zy x8(){X3(pw,N,ec);X3(vv,N,bb);X3(pw,N,c);X3(vv,N,p)Wv t1(){X3(ec,N,pw);X3(bb,N,vv)Wv cp(Yc We xx=.05;Y us=.92;Y kn=.1;Z i=1;i<N;i++Uj=Wd,v=Vc;D q=qd[Vr C cq=(q&Yw*Xr-(q X0;Y c7=cq-c[u]-p[v]C d=xx*Xu c7,-zx,zx)C r=.5;c[u]+=r*d+kn*xx*(ec[u]-c[u]);p[v]+=(1.-r)*d+kn*xx*(bb[v]-p[v])J0 y=0;Xa){pw[i]=ec[i]+us*(c[i]-ec Qi+y*.5;vv[i]=bb[i]+us*(p[i]-bb Qi+y*.5;}}}vp;Zx h2{Y vq=-0.9926;Yg cr(Ya,Y rj,Y xd,Y qz,Xy yv,Yg h3,H qb&w,Y qa L rj+xd<yv-1.78*zx)M W jb=Kz=qd[x][y]K0)/zx;};Yf=Uk;Y d0=jb(a-1,b),d1=jb(b-1,c),d2=jb(c-1,a)C h=V{d0,d1,d2}),g=d0+d1+d2-h-I{d0,d1,d2})C q=(rj+xd)/zx;Y xw=(0.37025)*(1.)+(0.1487)*(qz)+(1.2146)*(1./(zo*zx))+(0.09235)*(Jo xd/zx))+(0.4611)*(I 2.,q))+(0.2091)*(h)+(-0.895)*(g)+(-0.2493)*(Xu V9*Ki/zx,-1.,1.))+(-0.46725)*Q7(qz>=js))Kb w2=Kz=Vk[x]K0)/zx;}C p0=w2(a-1,a),p1=w2(b-1,b),p2=w2(c-1,c);xw+=(1.4348)*(V{p0,p1,p2}));xw-=(0.273175)+.9926;Yg t2=xw>=vq;vq=Xu vq+.0022*(t2-(.72*(.45+qz))*h3),-6.,2.)U0 t2;}}bi;Zx rn{Kd ji=8;S at Q,yw=0,n=0,vk Q;qc w1;qb bj;Zy ju(S u L u>=0&&at[u]!=yw)at[u]=yw,vk K5=u Wv ct(Ua&r){++yw;n=0;ju(xf&&!(ji&Jz?Qw:Xe(N))R ux=I N,ji&1?8:ji&2?55:20)X ji&4 J l=Xu Yk[vk[0]]-Xe(ux),0,N-ux)P j=l;j<l+ux;j++)ju(F[j])U0;}Qh;n<ux&&t<n;t++Uj=vk[t],a=U6,v=Xo(a+1)X ji&8){ju(v);ju(Xo(a-1));}Qk<3;j++L K6 J y=ps[24*u+Xe(I 6,K6))]Xz;ju(Xo(Yk[y]-1))T v>=0&&nr[v])ju(Wa,6))])T Xq J y=Va[Xe(Xq)]X y>=0)ju(Xo(Yk[y]-1));}}}Yg jy(Ua&r,Qy Uj=vk[Xe(n)],i=U6+1,j;if(i<N&&nr[Vc]&&Xe(2)J v=Vc;j=i;i=Yk[Wa,7))]]+1 U4{S Hg(Xq&&Xe(6)Jk)v=Va[Xe(Xq)U8 j=X5 T i==j||i==j+1)M Yg zb=Xe(2)R jj=Xe(2)?1:Xe(2)?1+Xe(5):zb?zd[F[j]]:zh[Wd]X i<j){Vb=zb?i:V 0,i-jj);Vx=zb?j:i;X4=(zb?I j+jj,N):j)-1 U4{Vb=j;Vx=zb?I i-1,j+jj):V j+1,i-jj);X4=i-1 T Vx==Vb||Vx>X4)M z5(Xp;Ye}S f5(Un,Y qt){ct(s,r)R t3=ji&16?256:ji&64?4096:1024;S wt=0,p8=0;w1=s;bj=w;W jm=[&](){U s.qD()-qa*Hq-(qf-1.)*Uw*qx;}C Q3=jm()C vc=z2;Z7<t3;++k L!(k&255)&&Z2>qt)Yv Y t=(ji&128?.95:ji&256?2.85:1.78)/zo;t*=V.12,1.-Y(k)/t3);qw m X!jy(s,r,m)Uh zi=J4 C xh=U9,qf)C j6=xh+vg[Kh&4095]*t X!(ji&512))j6+=zu.jh(Xp X j6+zi*qa<=-(ji&1024?.6:.28)*zx||!ql(Xp Uh d=Ju,m,zi,[]Vl{M}Q5 d==w.qy J2 j6>d*qa L vx.m9(s,m,j6-qa*d))O uv(s,w,m,d)U4{z2=t*vi;q6=vh X!z4(s,w,m,j6,Ut,q6))O}++wt;Hw X!Hq)qp(s)C q=jm(Q5 q>Q3){w1=s;bj=w;p8=wt;Q3=q;Qg!(ji&2048)||!wt){s=w1;w=bj U4 p8=wt;z2=vc;if(p8){Hw;}U!!p8;}}j8;Xd w7=.5;Xf cu(Z5,RNG&zg,Y qt,Y yu=Up,Y mu0=Hj We iq=w7>0||yu<.5?s.qn:1/k4;if(yu>.5&&N>=50)jq(iq);vp.x8();zu.x4()C vr=.12;X8 ed=0.11,t4=1,t5=0.982,CH=0.059,h4=.058;Yr yt=1,kk=4,um=6;X8 cv=1.82,w8=.35,h5=0.747;gp=2;gq=.6;Y qq=1./k4;je=29000/(qq*100+Hl);Ud){xc[i]Yu Z3++j)jm[Vs=S(je*(qq*sv(K7-Hl*rv(K7));}je*=qx;X8 ee=0.874,m1=1.4,rho=.27,cw=.05;Y ty=-1;S u1 Q;Xa)u1[Vc]=Xo(i+1)R t6=8;Yr ef=256;b5=1.18;v4=1;gu=7;b6=5;if(N>=50)for(Y&d:wc We u=(Vo(1048576)+.5)/1048576.;d=-log(-log(u));}we=.82;m5=.34;m6=.7;zx=Q0,iq);vh=12;vi=1.63;b8=30;m8=5;js=.039;X8 cx=0.76,eg=1,bk=1.5;Yr mm=8;wf=.30;vj=3;X8 eh=2.52;nu=m8;if(nu&&N>=50)zt()C qs=0;X8 h6=eh*1.875,dw=.018;Yr ei=7;uu=4;p4=6;mz=4;m0=he;Z8<4096;U1 vg[i]=-log((i+.5)/4096.);gf=13;py=4;mw=2;he=6;my=6;gg=1.5;y8=.06;gi=.05 J1 t7=N>=20,q1=yu>0.5;if(q1){Xq=qg.qj=0 Y3(zd,
N,1)Y3(zh,N,1)J0 zk=zx;Y T0=t7?zk*(q1?0.38:0.135):yu*k9(s,zg,1)C h7=t7?zk*0.055:T0*1e-4;Y zo=Up/T0,h8=Hj;long zr=Wu q4=Z2 X yu>.5)q4-=w7/(1-w7)*(qt-q4)C cy=Up/V 1e-9,qt-q4);U2 long zq=0,q7=0;qb xz;qc ej;Y t8=Yl;S ek=0 Zh H W&jg:xv)ek+=S(jg Y7);H D qe=N<50?0u:(4*ek<N?6:13);Yr fq=15-yt;if(qe)mv(qe),s.Wc;F.reserve(N+16);Yg j9=Qc&&Uw<=qP;if(j9){fill_n(xz.zm,N,4);xz.x4(s);xz.z9=Hk;W6 if(Qf||Wf!=V8)xz.z9=Zo}Y p9=Up;S zv=0;X8 em=(Qc)?j2(s):Hj;Y qa=Hj,qf=Up;W ka=[&](){j9=Zo if(!Wp)U;W p=pk(F)X zl(p)&&x0(p)<=qP)s.x4(p);Yq s=xp;Wp=0;U2}R ua=0,h9=0,en=Wu pd=.625;Y wu=.385;constexpr Y sa=.92,t9=1.1,fa=.28;constexpr S bl=15;RNG yx(zg.s^0xd6b88aa9476ULL);B tt bn;RNG fb(zg.s^0xabb195c18ULL)Zh;;q7++L(q7&255)Jk We t=Z2;nv=1+vj+S(q7>>10)Ji*cy;qs=qz;vh=qz<.44?12:12;t6=qz<.42?10:11;mw=3+(qz<.45?-1:1)*1;if(j9&&qz>=wu&&qz<.956&&!(q7&16383)){wu+=.25;vr=qz;vp.t1();cn(s,xz,qe);z3.xt();vp.x8();t8=-1e20;W fc=[](W jg J kh Q Y3(kh,N,-1);Xa)if(jg[i]>=0)kh[jg[i]]=i;X3(kh,N,jg);};fc(u1);Z7<I bl,tz.at)Wg fc(tz.h0[k])T j9&&qz>=vr){vr=qz+.052;if(qz>=.12&&qz<.959)zu.jr(s,qz);Yq zu.zj=0. T j9&&j8.ji&&qz>(j8.ji&4096?.58:.12)&&qz<.958&&!(q7&(j8.ji&8192?4095:j8.ji&16384?32767:16383))){zq+=j8.f5(s,xz,yx,zo,Ut,qt)T j9&&qz>=w6&&!(q7&(v7-1)))Qk<V 1,256/v7);j++)zq+=hz(s,xz,zg,zo,Ut)X j9&&bn.yt&&qz>=bn.q4&&qz<.982&&!(q7&(bn.g8-1))&&bn.ea(s,xz,fb,zo,Ut))++zq;if(Qc&&qz>=.08+xq.w5*.15)xq.jr(s)X Qc&&!(q7&16383))vy.p7(s,qz)X Qc L!ft.n&&qz>=ft.qr){vp.t1();jq(s.qn);jx(H8);vp.x8();}ft.nk(s,qz)T Qc&&qz>=pd&&qz<.975&&!W3){pd+=.085;qc b=xp;Y f=va;ft.uy(b,qt,V 0,ft.n-960)Q5 va>f+Q2&&va-s.qD()+qa*Wp>(qf-1)*(xp.q8-Uw)*qx){s=xp;s.Wc X j9){Wp=0;xz.x4(s);}Qg N>=20&&(q7&16383)Jk L!q7||(q7&Xn==0)jo(s);k8(s)T qe L qz>=.03 L!(q7&4095))vp.cp(s)T K8)kf(s,zg)X q1&&(q7&4095)Jk We f=s.qD()-qa*Wp;if(f>t8){ej=s;t8=f T(q7&(z3.x6?32767:Xn)Jk L z3.x6&&Xq==16 L!(ua%8))qg.qj=12+en++%4;X1!(ua%2))qg.qj=6+h9++%6;Yq qg.qj=ua/2%6;}ua++;qg.nk(ej,t8);z3.xt();t8=Yl;Qg(q7&511)Jk Uj=U3 q7>>8)%N);mr(s,u);mr(s,(u+1)%N);ut(s,u);ut(s,(u+1)%N);mt(u,qe);mt((u+1)%N,qe)T q1)qf=Up+w8*em*V Hj,Up-qz/h5);X1 mu0>Hj)qf=Up+mu0*V Hj,Up-1.2*qz)T j9 We u=qz/t5;if(u>=Up)ka();Yq{if(q7&&!Wp)++zv;if(q7&&K8){p9=Xu p9*exp(.10*(CH*.18-zv/32.0)),.04,4.0);zv=0 X!xz.z9&&(q7 Xz)Jk)xz.nn(s);}qa=zk*.075*.25*p9*pow(2.0/.075,u*u);Qg t7&&q7&&K8 We sb=(zq-zr)/8192.0;Y eo=qe&&q1?h4:0.01;Y vo=cv*(qe?1.2:Up)*(q1?0.019:0.003)*pow(eo,qz*(1+ed*(1-qz))*t4)R ub=0;Xa J&h=u1[Vc],v=Xo(i+1);ub+=h!=v;h=v J0 bh=N*(1-exp(-m1*vo*8192/N))C v9=ub/(bh+.02)X Qc){v9*=vy.uz;if(qz>=fa)v9*=t9*tz.p7(s,bl,bh,ub,vo,sa)T ty<0)ty=v9;ty+=(v9-ty)*rho;Y xx=Xu-cw*log(.025+ee*ty+(1-ee)*sb/(vo+1e-6)),-.06,.06);h8=Xu h8+xx,-1.8,Up);zr=zq;}zo=Up/(T0*pow(h7/T0,qz)*exp(h8));}z2=vi/zo;qw m;Y zp=-1;if(qe&&q7%ef==0 L!m4(Wh,zo,qf,j9?qa:0,zp))O}X1 qe&&(zg.s>>60)<(D)yt L!((zg.s&7)?gs(Wh,kk,um):r8(Wh,kk,um)))O}X1 qe&&U3 zg.s>>60))<yt+fq L Vl(zg.s>>48&15)<t6 L!fan(Wh,zo,Ut*I 10,Wp),zp))O}X1!gn(Wh))O}X1!jy(Wh,qe)Us d=U9,qf)X j9){d+=zu.jh(Xp R vc=xz.zi(m)C xd=Jj;W fd=[&]Q7 yv L Vz||qs<dw)U;Y u2=xd*(eh+qs*qs*h6)X qs>=js+.01&&d+u2<=yv&&U3 zg.s>>34)&15)<mm L d+u2+bk*zx<=yv&&d+xd+1.78*zx<=yv)U;W jb=Y8 a,S b L a<0||b>=N)U 0.;S Ve[b];Zj e=qd[x][y]U0 Wx-(e&Yw*Xr+(e X0;}C c5=V{jb(Vb-1,Vx),jb(X4,Vb),jb(Vx-1,Uk)});u2=eg*u2+cx*c5 T bi.cr(s,m,d,xd,qs,zo,qf,yv,d+u2>yv,xz,qa)&&ql(Xp){q6=qs>=js?vh:0;if(z4(s,xz,m,d+xd,Ut,q6)){Hw;++zq X
!Wp)U2}}}X d+xd+qa*vc<=0){fd(0);O}W x7=Y8 x){U d+xd<=qa*x;}R q5=xz.xh(s,m,vc,x7)X q5==qb::qy||x7(q5)L!Vz&&qs>=dw J z0=F[Vb],z1=F[Vx]R pay=xz.z9?0:xz.qo[Vb]*xz.qu(z0,Vb+Uk-Vx)+xz.qo[Vx]*xz.qu(z1,Vb);fd(qa*(pay-vc));}O}if(vx.m9(s,m,d+xd-qa*q5)J2!(Vz==2?un(Xp:Vz?x5(Xp:ql(Xp)L!Vz&&S(zg.s>>50&15)<ei&&hf(s,m,xz,xd,Ut,zg)){zq++X!Wp)U2}O}if(!Vz){Yg ep=Zo if(qs>=js&&qs<=.953&&d<qa*q5){q6=vh;ep=z4(s,xz,m,qa*q5,Ut,q6)T!ep)uv(s,xz,m,q5)U4{zz(Xp;xz.jr(s,m,q5);}Hw U4{if(d<0&&d+(Jj)<=0 J2!xn(Xp)O zz(Xp;}zq++X!Wp&&(d>0||j9||qf!=Up)&&Uw<=qP)U2}vp.t1();ka();U2 xf=0;}B uint16_t u3 Q8;Xg kb=0;Q6 dx(Jq b L a<0||b<0||a>=N||b>=N||!kb)U Hj;U I Up,Y(u3[a][b])/kb);}LX Xf fe(Z5,Y qt){Yo>pe(N),u4(N);Yg kc=Hk;Vj kc&&Z2<qt){kc=Zo Ql<N&&Z2<qt;a++)Z jj=1;jj<=4;jj++)Z se=0;se<2;se++)Z d=1;d<N;d++){qw m;Vz=0;if(se==0){Jt=a+jj;X4=Vx+d-1 U4{Vx=a;X4=a+jj-1;Vb=a-d T Vb<0||X4>=N||Vx>X4)Yv z5(Xp X U9)>Q2&&xn(Xp){zz(Xp;kc=Hk;Qg Z2>=qt)Yv Ud J fs=N,lp=-1;Z v:xv[Vc])fs=I fs,X5)P u:km[Vc])lp=V lp,U6);pe[i]=fs;u4[i]=lp;}Ql+2<N&&Z2<qt;++a J x=Hp],sg=I{V8,hi[x],pe[a]-1})P c=a+2;c<=sg;++c J y=Kf]X lo[y]>a||u4[c]>=a)O qw m{};Vz=1;Jt=-1;X4=c;v1(Xp X U9)>Q2&&jw(Xp){zz(Xp;kc=Hk;Yv}}}}U2}Xf fu(qc&xl,Uv&v0){qc xm;xm.x4(v0);Yg ff=xl.q8>qP?xm.q8<xl.q8:xm.q8<=qP&&xm.qD()>xl.qD()+Q2;if(ff&&zl(v0)){xl=std::move(xm);qp(xl);}}HX AI VF si(Ux s){VF a[4];Z8<4;U1 a[i]=Yh(s[2*i],s[Jd{0,8,1,9,4,12,5,13})+Yh(s[2*i],s[Jd{2,10,3,11,6,14,7,15});Z8<2;U1 a[i]=Yh(a[2*i],a[Jd{0,1,8,9,4,5,12,13})+Yh(a[2*i],a[Jd{2,3,10,11,6,7,14,15})U0 Yh(a[0],a[1],VI{0,1,2,3,8,9,10,11})+Yh(a[0],a[1],VI{4,5,6,7,12,13,14,15});}AI Zy bo(E*o,Xh*t,Yr*ix,S n){Z8<n;i+=8)*Yn(o+i)=(VF)qv(t,*(Wn*)(ix+i));}AI VF sj(VF x){x=x>80.f?VF{}+80.f:x;x=x<-80.f?VF{}-80.f:x;VF t=x*1.44269504f;VI n=Ys(t+200.5f,VI)-200;VF r=(t-Ys(n,VF))*.693147181f;U(VF)((n+127)<<23)*(1+r*(1+r*(.5f+r*(.1666667f+r*(.0416667f+r*.0083333f)))));}AI VF sm(VF x){VI i=W2 x;VF m=(VF)((i&0x7fffff)|0x3f800000),t=(m-1)/(m+1),q=t*t;U Ys((i>>23)-127,VF)*.693147181f+2*t*(1+q*(.33333333f+q*(.2f+q*.142857f)));}AI E hs(VF s){U s[0]+s[1]+s[2]+s[3]+s[4]+s[5]+s[6]+s[7];}AI E hm(VF s){E x=s[0]P i=1;i<8;U1 x=V x,s[i])U0 x;}Zx xu{E er=50;Kd qH=511;Qd qS Xk Xk,qF Xk Xk,vs Xk,es Xk,el Xk,fv Xk,qQ[512*K3;E*al,*be,*g,*z7,*tm;Uy dy;S KS=0,K=0;Yt)S ra Xk,ca Xk C fg Q,et Q,xy=10,ki=1,zy Q,ro Q,qN[Hn,qJ[Hn,mu=1,cz=0,t0=Jn eu=0,qj Q,k0=-1;Yo>in[Hn,kq[Hn;Zx sn{S a,b;Uy f,h;};Zl<sn>pr;Uy ew,ex;S fh[Hn;Zy fi(Yr*p){qN[0]=0 Xb)qN[Vd=qN[k]+qR[Ul];qJ[N]=0;Yd=N;k--;)qJ[k]=qJ[Vd+jc[Ul]Wv bp(Y b){xy=b;Uu(qS,0,Y1 qS);Xh c=xy*.01,d=-Hl*xy/ki;Xa){Qd x Xk P j=0;j<512;j++)x[j]=-80;Z Zr x[j]=c*H3)-b;Z Z3 j+=8)*Yn(qS[i]+j)=sj(*Yn(x+j))P j=N;j<512;j++)qS[Vs=0;qS[i][i]=0;}Z8<512;U1 Qk<512;j++)qF[j][i]=qS[Vs;nh=0 Wv bq(Y qn We u=100*qn;Z Zr fg[j]*=ki/u;ki=u Wv q4(Y qn){ki=100*qn;Z7<=Xx)in[k]V5,kq[k]V5 Wo in[Qj].Z1 j),kq[Js+1].Z1 j);Yo>fr;K=0 Xb){V0)fr.Z1 Zt)P Um L fr.Xj)Zt=K++;Yq Zt=fr.back(),fr.pop_back();}}K=(K+7)/8*8;KS=K%256?K:K+8;Zm z=Zm(KS)*(N+1);dy.Xt 5*z+16,0);E*p=dy.Vh;p+=(-Qt)p/4)&7;al=p;be=al+z;g=be+z;z7=g+z;tm=z7+z;fh[0]Yu Zr fh[j+1]=fh[j]+(Js-Qj+8)/8*8;ew.Xt fh[N]+8,0);ex=ew;pr.clear(Vv a++)Z b:xv[a])if(hi[a]>=lo[b])pr.Z1{a,b,Uy((hi[a]-lo[a]+8)/8*8,1),Uy((hi[b]-lo[b]+8)/8*8,1)})Y3(fg,N,0.)Y3(zy,N,1.);k0=-1;}E at(Jm,S j)Ja al[k*KS+Uf*be[k*KS+Uf Wv ey(){X8 u=mu*qx/ki;Xd pt[508],pq[508];pt[0]=pq[0]=0 Xb)pt[Vd=pt[k]+qN[k],pq[Vd=pq[k]+qJ[Vd;fill(ex.Zz,ex.Qb,0.f)Kb
jh=Y8 j,H Uy&v){E*x=&ex[fh[j]]V3 Zq<v Y7;i J3 a;Zw&a,&v[i],Jz;a=sm(a);VF b;Zw&b,x+i,Jz;b+=a;Zw x+i,&b,Jz;}}Zh W&e:pr)jh(e.a,e.f),jh(e.b,e.h)Wo{S l=Qj,h=Js+1;ro[j]=u*(Jc*(pt[h]-pt[l])+qR[j]*(pq[h]-pq[l]))/(h-l);et[j]=fg[j];Xh*x=&ex[fh[j]];E*y=tm+Zt;Yd=l;k<h Wg y[k*KS]=x[k-l];}Qd a0 Xk,a1 Xk,a2 Xk Y3(a0,512,-1e30f)Y3(a1,512,0.f)Y3(a2,512,0.f);cz=0 Xb){V0)a0[Uf=-1e30f,a1[Uf=a2[Zt]Yu Um)if(Kn>1e-3)a0[Uf=xy*(ro[j]+fg[j]),a1[Uf=xy*u*Jc,a2[Uf=xy*u*qR[j]X k<=k0)O Xh t=qN[k],q=qJ[Vd;VF x=VF{}-1e30f,*b=Yn(z7+Uz*m=Yn(tm+k*KS)Je w=(Yn a0)[i]-(Yn a1)[i]*t-(Yn a2)[i]*q+m[i];b[i]=w;x=w>x?w:x;}E c=hm(x);cz+=c Je y=b[i]-c;b[i]=sj(y<-er?VF{}-er:y);}}}Zy jg(S r){bo(qQ+r*KS,qF[ra[r]],ca,K)Wv rp(S c){Qd t Xk;bo(t,qS[ca[c]],ra,K)P Vu++)qQ[r*KS+c]=t[r]J0 c2(X8*l,Y*gr){++eu;Y z=cz;Yr n=K/8,s0=V k0,0)P Z3 j J3 x;Jv x[i]=j+i<N?E(xy*(l[j+i]-et[j+i])):0.f;*Yn(el+j)=sj(x);}Uu(es,0,Y1 es)Y3(ra,512,qH)Y3(ca,512,qH)Wo if(Qj<=s0&&Js>=s0)es[Uf=el[j],Kj=Kk=j;Z Vu++)jg(r);Yd=s0;k<Xx){VF*Hy*G=Yn(g+Uz*b=Yn(z7+Uz*e=Yn es,s{}X k>s0||k0<0 L k>s0)V7:in[k])es[Uf=el[j];Xm)G[i]=b[i]*e[i]T k==s0){Xm)s+=Ht=k0<0?G[i]:(Yn vs)[i]U4{V0)H1+Zt*KS,0,K*4)P Um)Kj=j,jg(Zt);Ux qK=Yn(al+(k-1)*KS)P Vu J3 v[8]={};Xh*m=qQ+r*KS;Xm,m J3 p=qK[i];v[0]+=*Yn m*p;v[1]+=V4+W4[2]+=V4+2*W4[3]+=V4+3*W4[4]+=V4+4*W4[5]+=V4+5*W4[6]+=V4+6*W4[7]+=V4+7*KS)*p;}s+=A[r/8]=si(v)*G[r/8];}V0)Ha)P Um)Kk=j,rp(Zt);}E t=hs(s);z+=log(t);t=1/t;Xm)Ht*=t;}Z c=0;c<K;c++)be[(V8)*KS+c]=ra[c]!=qH;Yd=V8;k>s0;k--){V7:in[k])Ha)P j:kq[k])Kk=j,rp(Zt);Qd ez Xk;VF*A=Yn(be+(k-1)*KS),*x=Yn(be+Uz*G=Yn(g+Uz*y=Yn ez,s{};Xm)y[i]=x[i]*G[i],Ht=VF{}P Vu J3 b=y[r/8]X hs(b)Jk)O VF c[8]P q=0;q<8;q++)c[q]=VF{}+b[q];Xh*m=qQ+r*KS;Xm,m+=8)Ht+=*Yn m*c[0]+V4+Ko[1]+V4+2*Ko[2]+V4+3*Ko[3]+V4+4*Ko[4]+V4+5*Ko[5]+V4+6*Ko[6]+V4+7*Ko[7];}Xm)s+=Ht;E t=1/hs(s);Xm)Ht*=t;V7:in[k])H1+Zt*KS,0,K*4)P j:kq[k])Kj=j,jg(Zt);}Uu(fv,0,Y1 fv)Wo gr[j]=Kn>1e-3?-Kn:0,z-=xy*(Kn>1e-3?Kn*l[j]:0);Yd=s0;k<=Xx L k>s0)V0)gr[j]+=fv[Uf,fv[Uf=0;if(k==N)Yv VF*Hy*b=Yn(be+Uz*v=Yn fv,s{};Xm)s+=Ht*b[i];E t=1/hs(s);Xm)b[i]*=t;if(k>k0)Xm)v[i]+=Ht*b[i];}U z/xy;}Kd qL=12;Y sH[qL]Q,yH[qL]Q,rH[qL]R nh=Wu uy(S fj,Y so We gr Q,d Q,l2 Q,g2 Q,f=c2(fg,gr),c7=0;W e0=[&](X8*a,X8*b We s Yu Zr s+=a[j]*b[j]U0 s;}P it=0;;it++){c7 Yu Zr c7+=fabs(gr[j]Q5 c7<so||it>=fj)Yv Y aa[qL]R m=I nh,qL);X3(gr,N,d)P t=1;t<=m;t Q9 h=(nh-t)%qL;aa[h]=e0(sH[h],d)*rH[h]Wo d[j]-=aa[h]*yH[h][j]J0 c=.5/xy;if(m J h=(nh-1)%qL;c=1/(rH[h]*e0(yH[h],yH[h]));}Z Zr d[j]*=c;Z t=m;t;t--J h=(nh-t)%qL;Y b=e0(yH[h],d)*rH[h]Wo d[j]+=(aa[h]-b)*sH[h][j]J0 gd=e0(gr,d),mx Yu Zr mx=V mx,fabs(d[j])Q5 gd<=0 L!nh)Yv nh=0;O}Y st=Jo 10/xy/mx),f2=Jn tr=0 Zh;tr<8;tr++,st*=.35){Z Zr l2[j]=fg[j]-st*d[j];f2=c2(l2,g2)X f2<=f-1e-4*st*gd+1e-6*fabs(f))Yv}if(tr==8 L!nh)Yv nh=0;O}S h=nh%qL;Z Zr sH[h][j]=l2[j]-fg[j],yH[h][j]=g2[j]-gr[j]C sy=e0(sH[h],yH[h]Q5 sy>Q2)rH[h]=1/sy,nh++;X3(l2,N,fg);X3(g2,N,gr);f=f2;}c2(fg,gr)U0 c7 Wv fk(E kn){B E c[K3,d[K3 Wo{E*x=&ew[fh[j]];Xh*a=al+Zt,*b=be+Zt;Yd=Qj;k<=Js Wg x[k-Qj]=k>k0?a[k*KS]*b[k*KS]:0;}Hr&e:pr){Yr a=e.a,b=e.b;if(zy[b]<=1e-3)O Yr la=lo[a],lb=lo[b],ha=hi[a],hb=hi[b];Xh da=1-zy[a]X zy[a]<=1e-3){fill(e.h.Zz,e.h.Qb,1.f);O}E t=0,u=0,q=da,v=da;Xh*ma=&ew[fh[a]],*mb=&ew[fh[b]];Z7<=hb-lb Wg t+=c[k]=mb[k]/e.h[k];Z7<=ha-la Wg q+=d[k]=ma[k]/e.f[k];Xh ti=t>1e-9f?1/t:0,qi=q>1e-9f?1/q:0;Yd=V ha,hb);k>=la;k--L k<=ha){E&f=e.f[k-la];f+=((ti>0?V 1e-4f,u*ti):1.f)-f)*kn T k>=lb&&k<=hb)u+=c[k-lb]
;}Yd=I la,lb);k<=hb;k++L k>=lb){E&f=e.h[k-lb];f+=((qi>0?V 1e-4f,v*qi):1.f)-f)*kn T k>=la&&k<=ha)v+=d[k-la];}}}Zy yy(Y kn){Xd o Q,p Q;Qd a1 Xk={},a2 Xk={}Xb){V0)a1[Uf=a2[Zt]Yu Um)a1[Uf=Jc,a2[Uf=qR[j];o[k]=Ul=0;if(k<=k0)O VF x{},y{},*Hy*qP=Yn(be+k*KS)Je w=Ht*qP[i];x+=w*(Yn a1)[i];y+=w*(Yn a2)[i];}Ul=hs(x);o[k]=hs(y)J0 t=k0<0?0:t0;Yd=k0+1;k<=Xx){qN[k]+=(t-qN[k])*kn;if(k<N)t+=o[k];}t=0;Yd=V8;k>k0;k--){t+=Ul;qJ[k]+=(t-qJ[k])*kn;}}Y dz(S qB,S fj,Y so,E kn We e Yu r=0;r<=qB;r++){ey();e=uy(fj,so)X r<qB)fk(kn),yy(.8);}U e;}Ho sp{Kp>Zx St{Zn b[WN];E v,c8,qf;S zr;};Y9 E NO=-1e30f;Qd nt Xk,Oc Xk,BT[64][256],LS[513*K3 R LK=0;D Wt P8[256][8];Xh*LP[513];Uy d3;E mb[513];Zl<Zl<D>>u1;Uy cs,z7;Zl<D>ci,bj,hk;Uy sk,uc;Zl<array<E,1>>dum;Y occ=.8;E eps=1e-4,wbe=1,e4=1;ll br=0,e5=0,sq=0,e6=0,rq=Wu qk=-1,d4=0;Yo>d5,jf;Y vt=-1;Y jz=0,rs=0,rw=1e-9;S xr=80,RR=1,RS=5;Y RQ=0;Zl<Wt>bv;Y RT=3,j9=.3,kn=.6;Uy e7,rt;Qd L1 Xk Xk,L2 Xk Xk;Zy x4(){ftz()P m=0;m<256;m Q9 n=0;Jv if(m>>i&1)P8[m]K5=i Zh;n<8;)P8[m]K5=0;}}Zy pg(H xu&G,S xg){Yr KS=G.KS;e7.Xc(Zm(KS)*(N+2)+8);rt.Xc(e7 Y7);B E y[K3,z[K3 Wo{S l=V Qj,xg-1),h=Js+1;if(l>=h)O E s=Jn n=0;Yd=h;k>l;k--L k<h)s+=G.at(k,j);E q=I 1.f,V 0.f,s));y[n]=V q,eps);z K5=V 1-q,eps);}Z8<n;i J3 a;Zw&a,y+Hh);Zw y+i,&a,Jz;Zw&a,z+Hh);Zw z+i,&a,Jz;}Xm)e7[(h-i)*KS+G.Uf=y[i],rt[(h-i)*KS+G.Uf=z[i];}}Kp>OX Zy f5(xu&G,S qS){Yr K=G.K,n8=K/8,n32=(n8+3)/4*4;LK=G.KS;K1.mu;u1.Xt N,{}Q5 qS>9999){Hr*v:{&cs,&sk,&uc}Kq(10*qS)Zh W*v:{&ci,&hk}Kq(10*qS);}pg(G,0);{Xh c=G.xy*.01,d=-Hl*G.xy/G.ki;Xa)Z Zr L2[j][i]=L1[Vs=c*H3)-E(G.xy);}Q4<Qe>>xs,nx;if(qS>9999)Hr*v:{&xs,&nx}Kq(5*qS);xs.Xt 1,Qe>{});E qf Yu Zr qf+=Jc;xs[0].qf=qf;xs[0].zr=K;Yt)S ag[K3,ca[K3 Y3(ag,520,Kl)Y3(ca,520,Kl)C jb=.2,q9=30;E e8=0;Z8<512;U1 L1[Kl][i]=L2[Kl][i]=0 Y3(LS+K*LK,K,0.f)C t0=jz>0?Z2:0,d6=0;ll d7=br;bv.Xt N+1,0)X xr)Yd=0,l=N;k+2<Xx)if(RQ>0?(V8-k<=RQ*l&&l-(V8-k)>=5)||l-(V8-k)>=xr:(k+1)%xr==0)bv[k]=1,l=V8-k;B Zn pm Xk[WN];Zn qL[WN];Yg pc Xk;Zx MQ{E sc;D id;};Zl<MQ>mq Xb){V7:G.kq[k])if(ag[G.Uf==j)ag[G.H2 r=G.Zt;ag[r]=j;Qd t Xk;bo(t,L2[j],ca,K)P c=0;c<K;c++)LS[c*LK+r]=t[c];}Z Xi)qL[w]Yu j:G.kq[Vd)qL[G.Zt>>6]|=1ull<<(G.Zt&63);Xh Ts=G.qN[Vd;H Zm n=xs Y7;E fl=0;{S c=0 Qm<n;q+=1+n/64)fl+=xs[q].qf,c++;fl/=c T jz>0&&k>40&&!(k&7)&&br>d7 We now=Z2,w3=(now-t0-d6)/(br-d7),x9=jz-now;Z i=k;i<N;U1 if(bv[i])x9-=rs/rw*(N-i-1);qS=I 45000.,V 3000.,x9/(N-k)/V w3,1e-9)));}E e9=0,bt=0,dl Xk;Xh*be=G.be+k*G.KS,*K2 P Vu Q9 j=ag[r];pc[r]=Zo if(j==Kl){nt[r]=NO;Oc[r]=dl[r]=0;O}E w=ly[r]-e4*E(G.xy*(G.fg[j]+G.ro[j]));dl[r]=ln[r]-w;e9+=w;Oc[r]=cc*qR[j];bt=V bt,Oc[r]);nt[r]=wbe*(be[r]>0?log(be[r]+1e-30f):-69.f)+dl[r]-cc*(Jc*Ts-E(qR[j])*Jc+qR[j]*fl)P Xi)pm[r][w]Yu p:km[j])if(hi[p]>=k L lo[p]<k)pm[r][G.qj[p]>>6]|=1ull<<(G.qj[p]&63),pc[r]=Hk;Yq nt[r]=NO;}}Z g=0;g<n32;g++){E*t=BT[g];t[0]Yu m=1;m<256;m Q9 l=Ur(m);t[m]=t[m&(m-1)]+(g*8+l<K?dl[g*8+l]:0);}}z7.Xc(n)Y3(mb,K+1,NO);mq V5;e5+=n Qm<n;q++){Ku[q];H D Wt*y=(H D Wt*)s.b;E Kw,d Yu g=0;g<n32;g+=4)a+=BT[g][y[g]],b+=BT[g+1][y[g+1]],c+=BT[g+2][y[g+2]],d+=BT[g+3][y[g+3]];E x=s.v+e9+((a+b)+(c+d))-cc*(s.c8-Ts)*s.qf,dp=fl-s.qf;Zn m Yu Xi)m|=qL[Jx __builtin_expect(m!=0,0)J nm=0,r Yu Xi){Zn z=qL[Jx z)nm+=__builtin_popcountll(z),r=w*64+V1(z);}z7[q]=NO;if(nm==1)mq.Z1{x+nt[r]+LS[s.zr*LK+r]+dp*Oc[r],D(q<<9|r)});O}z7[q]=x;x+=V 0.f,dp*bt)X x>mb[s.zr])mb[s.zr]=x;}E Q3=NO,mk[513]P c=0;c<=K;c++L mb[c]<=NO)O VF x=VF{}+NO;Hi*nz=(Ux
)nt;H4+nz[i];x=y>x?y:x;}mk[c]=hm(x);Q3=V Q3,mb[c]+mk[c]);}Hr&x:mq)Q3=V Q3,x.sc);X8 zy=qS/(1-jb);Zm xx=max<Zm>(1,n/min<Zm>(2000,max<Zm>(200,qS/16)));E bl=-1e20f;if(Q3<=-1e25f){qk=-1;U;}W fm=[&]Qt q,E th,E*os,D*oi)AL{Ku[q];Xh bs=z7[q],dp=fl-s.qf,tp=bs+V 0.f,dp*bt);Xh*p=LP[s.zr]R o=0 Zh;tp+p[0]>th;p+=24){VF sc=bs+*(Ux)p+dp*((Ux)p)[1];VI sl=((Wn*)p)[2],wd,ix=sl>>5;if(WN<=4){VI bb=*(H VX*)s.b;wd=Yh(bb,ix)U4 Jv wd[i]=((Yr*)s.b)[ix[i]]R m=tf(W2(sc>th))&~tf(wd<<(31-(sl&31)));VB pb;Zw&pb,P8[m],8);VI pv=Ys(pb,VI);VF a=Yh(sc,pv);VI b=Yh(sl|S(q<<9),pv);Zw os+o,&a,Jz;Zw oi+o,&b,Jz;o+=__builtin_popcount(m);}U o;}P att=0;;att++,q9*=2){Xh wv=n*20<zy||att>4?-1e20f:Q3-q9;d3.Xc(Zm(K+1)*(K+16)*3+64);E*lp=d3.Vh;lp+=(-Qt)lp/4)&7;Z c=0;c<=K;c++){LP[c]=lp;if(mb[c]>NO){Xh mh=wv-mb[c];Zx E2{E k;S r;}e[K3 R m=0;Hi*nz=(Ux)nt;if(mk[c]>mh)H4+nz[i]P z=tf(W2(y>V mh,-1e25f)));z;z&=z-1 J r=Ur(z);e[m++]={y[r],i*8+r};Qg m>24)sort(e,e+m,[](H E2&a,H E2&b){U a.k>b.k;});Yq Z a=1;a<m;a++){E2 x=e[a]R b=a Zh;b&&e[b-1].k<x.k;b--)e[b]=e[b-1];e[b]=x;}Ql<m;a+=8,lp+=24)Jv{Yg u=a+i<m;lp[i]=u?e[a+i].k:NO;lp[8+i]=u?Oc[e[a+i].r]:0;((S*)lp)[16+i]=u?e[a+i].r:0;}}Jv lp[i]=NO,lp[8+i]=0,((S*)lp)[16+i]=0;lp+=24 T n*20<zy){q9=60;Yv}uc V5;B E os[1024];B D oi[1024]V3 q=xx/2;q<n;q+=xx L z7[q]<=NO Uh m=fm(q,wv,os,oi);Z8<m;U1 uc.Z1 os Qi;}for(Zm q=xx/2;q<mq Y7;q+=xx)if(mq[q].sc>wv)uc.Z1 mq[q].sc);Zm rk=zy/xx;if(uc Y7>rk+1){Qo+rk,Vw;bl=uc[rk];q9=V 4.,1.3*(Q3-bl)+1);Yv}if(wv<=-1e19f){q9=60;Yv}}H Zm su=2*Zm(zy)+64*(K+16)+1024;if(cs Y7<su)cs.Xc(su),ci.Xc(su);Zm nc=0;W yz=[&]Qt to){uc.Xt cs.Zz,cs.Zz+nc);Qo+to,Vw;bl=uc[to];Zm m=0 V3 c=0;c<nc;c++){cs[m]=cs[c];ci[m]=ci[c];m+=cs[c]>bl;}nc=m;}Qm<n;q++L z7[q]>NO)nc+=fm(q,bl,&cs[nc],&ci[nc]Q5 J9);}Hr&x:mq)if(x.sc>bl){cs[nc]=x.sc;ci[nc++]=x.id;if(J9)T nc>1.25*zy+64)yz(zy);e6+=nc X!nc){qk=-1;U Qu lg=8;Vj(1u<<lg)<nc*2)lg++;bj.Xt 1u<<lg,0);nx.Xc(nc);hk.Xc(nc);sk.Xc(nc);D m=0;Xh fh=e8;E mx=NO V3 c=0;c<nc;c++){H D id=ci[c],r=id&511;Ku[id>>9];Yr j=ag[r]X pc[r]){Zn z Yu Xi)z|=pm[r][Jx z)O}Qe>&t=nx[m]P Xi)t.b[w]=(s.b[w]|(r>>6==D(w)?1ull<<(r&63):0))&~qL[w];B H Zn mu_[8]={0x9E3779B97F4A7C15ull,0xC2B2AE3D27D4EB4Full,0x165667B19E3779F9ull,Jy,0xA0761D6478BD642Full,0xE7037ED1A0B428DBull,0x8EBC6AF09C88C6E3ull,0x589965CC75374CC3ull};Zn h=r*0xFF51AFD7ED558CCDull;Z Xi)h+=t.b[w]*mu_[w]^h>>29;h^=h>>32;h*=Jy;D x=h>>(64-lg),tg=h&255;Xh v=s.v+LS[s.zr*LK+r]-cc*Jc*s.c8-fh;S at=-1 Zh;bj[x];x=(x+1)&((1u<<lg)-1)L(bj[x]&255)!=tg)O D i=(bj[x]>>8)-1;H Qe>&o=nx[i];Yg e=o.zr==S(r)P Xi)e&=o.b[w]==t.b[w]X e){at=i;Yv Qg at>=0){sq++X v>nx[at].v)nx[at].v=v,sk[at]=cs[c],hk[at]=(id>>9)<<9|j,mx=V mx,v);O}t.v=v;t.c8=s.c8+qR[j];t.qf=s.qf-Jc;t.zr=r;hk[m]=(id>>9)<<9|j;sk[m]=cs[c];mx=V mx,v);bj[x]=++m<<8|tg T!m){qk=-1;U;}jb=.7*jb+.3*I.75,1-Y(m)/nc)X m>1.1*qS+64){uc.Xt sk.Zz,sk.Zz+m);Qo+qS,Vw;E c=uc[qS];D o=0 Zh D Zq<m;U1 if(sk[i]>c)nx[o]=nx[i],hk[o++]=hk[i];m=o;}br+=m;nx.Xc(m);u1[k].Xt hk.Zz,hk.Zz+m);e8=mx;xs.Ui(nx)P j:G.kq[k])if(ca[G.Uf==j)ca[G.H2 c=G.Zt;ca[c]=j;bo(LS+c*LK,L1[j],ag,K)T bv[k]We a=Z2;bu<WN>(G,k,xs);a=Z2-a;d6+=a;rs+=a;rw+=N-k-1;}}c3<WN>(xs);}Kp>Zy bu(xu&G,Jm,Zl<Qe>>&xs){Yr K=G.K;K1.mu,Ts=G.qN[Vd;Xh*K2,*be=G.be+k*G.KS;B E dl Xk R rb Xk Y3(rb,512,-1)Wo if(Qj<=k&&Js>k)rb[G.Uf=j;Z Vu++)dl[r]=rb[r]<0?0:ln[r]-ly[r]+e4*E(G.xy*(G.fg[rb[r]]+G.ro[rb[r]]));Uy sc(xs Y7);E Q3=NO Qm<xs Y7;q++Kg&s=xs[q];E x=s.v-cc*(s.c8-Ts)*s.qf+wbe*log
(be[s.zr]+1e-30f)P e=Hb=s.b[e];b;b&=b-1)x+=dl[e*64+V1(b)];sc[q]=x;Q3=V Q3,x)J0 ru=0;B E fv Xk;Uu(fv,0,Y1 fv);Uu(G.vs,0,Y1 G.vs);G.t0=0 Qm<xs Y7;q++We w=j9*(sc[q]-Q3)X w<-12)O w=exp(w)Kb&s=xs[q];ru+=w;G.vs[s.zr]+=w;G.t0+=w*s.c8;Z e=Hb=s.b[e];b;b&=b-1)fv[e*64+V1(b)]+=w;}Z Vu++)G.vs[r]/=ru;G.t0/=ru Y3(G.zy,N,1.)Wo if(Js<=k)G.Kn=0;X1 Qj<=k)G.Kn=V 0.,1-fv[G.Uf/ru);G.k0=k;G.nh=Wu dt=G.t0-G.qN[Vd P m=k+1;m<=N;m++)G.qN[m]+=dt*Y(N-m)/(N-k-1.);G.dz(RR,RS,RT,kn);pg(G,k+1);}Kp>Zy c3(Zl<Qe>>&xs){Yo>id(xs Y7)V3 Zq<id Y7;U1 id[i]=i;S kp=min<S>(id Y7,60);X6(id.Zz,id.Zz+kp-1,id.Qb,[&]Yz{U xs[a].v>xs[b].v;});qk=vt=-1;Z q=0;q<kp;q++){Yo>r(N);D c=id[q];Yd=N;k--;){D x=u1[k][c];r[k]=x&511;c=x>>9 J0 g=0,e=0,t=0,co=jp Xb L k)g+=sv(r[k-1],r[k]),e+=rv(r[k-1],r[k]);co+=t*jc[r[k]];t+=qR[r[k]]J0 f=(kd+g)/(kd+100.*(V8))*100*exp(-co*qx-Hl*e)X f>vt)vt=f,jf=r,d4=g;if(co<=qP&&f>qk)qk=f,d5=r;}}Zy go(xu&G,S qS){G.K<=128?f5<2>(G,qS):G.K<=256?f5<4>(G,qS):f5<8>(G,qS);}};Xd KMX=.3;B xu gd;B sp bm;Wl rc(qc&xs,Y jz We sw=w7;w7=0;Yo>p(N);Xa)p[i]=i;sort(p.Zz,p.Qb,[](Jq b J x=lo[a]+hi[a],y=lo[b]+hi[b]U0 x<y||(x==y&&a<b);});gd.q4(1/(kd+88.*(V8))Q5 gd.K>(gd.pr.Xj?KMX+.2:KMX)*N)M bm.x4();gd.fi(p.Vh)C Q3=-1;Hv<6;z8++L z8){gd.fi(bm.jf.Vh);gd.k0=-1 Y3(gd.zy,N,1.);gd.bq(1/(kd+bm.d4));}gd.bp(20);gd.dz(z8?3:6,12,8,.6);bm.jz=z8?jz:0;Z w=z8?30000:100;;w*=10){bm.go(gd,w)X!bm.jf.Xj||w>3000)Yv}if(bm.jf.Xj)Yv if(bm.qk>Q3){Q3=bm.qk;xs.x4(bm.d5);qp(xs)T(z8&&Q3>0)||Z2>jz)Yv if(bm.qk<0)gd.mu*=1.5;}bm.u1 V5 X Q3>0)w7=sw;U Q3>0;}LX S main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;X8 TL=atof(envs("ROUTE_TL","4.75"));RNG zg(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);fx();N Ww;L0=ze();qP=ze();Qv.Xc(N);qR.Xc(N);jc.Xc(N);d8.Xc(N);kd=0;Xa){Qv[i]=w9();qR[i]=ze();jc[i]=ze();d8[i]=ze();kd+=Qv[i];jp+=jc[i]*L0+qR[i]*d8[i];}SR.Xt(Zm)N*N,0)Ka=I vz(),100000u)Ka|=I vz(),1000u)<<17;S qQ Ww;xv.Xt N,{});km.Xt N,{})P e=0;e<qQ;e++Uj Ww-1,v Ww-1;xv[u].Z1 v);km[v].Z1 u);}lo.Xc(N);hi.Xc(N);Xa){lo[i]Ww-1;hi[i]Ww-1;}qA=kd+100.0*(V8);qx=Up/Q7)qP;ke();Xa)y5[i]={S(qR Qi,Jf}C ww Yu a=0;a<N;a++We m Yu b=0;b<N;b++)m=V m,sv(K4);ww+=m;}k4=V Up,kd+0.7*ww);gb=.15;yd();jq(Up/k4);z6();Yo>c9=k3([](S,Kr u8(v);}Q5 c9.Xj||!zl(c9)){Zl<Wt>np(N,0);c9 V5;fy(np,0,&c9)T!zl(c9))U 1;qc xs;xs.x4(c9);qp(xs)X N>=2 L N>=12&&!rc(xs,TL*.5))for(;xs.q8>qP&&Z2<TL*.9;){qc a=xs;ur(a,zg,I TL*.96,Z2+TL*.065)Q5 a.q8<xs.q8)xs=a;}{S vu=0;Ud)vu+=hi[i]-lo[i];z3.x6=vu>.26*N*N&&qQ<2*N;Y vn=N>=150&&vu>.22*N*N&&qQ<3*N?.95:.95;cu(xs,zg,TL*(N<50?.962:vn),.7);xs=W3?xs:xp;if(N>=50&&!W3 We tm=Z2 X ft.n)ft.uy(xs,I TL*.985,tm+TL*0.05));}}qc s=W3?xs:xp;fe(s,TL*0.994)X!W3&&Z2<TL){s=xp;fe(s,TL);}}Uv&kq=(!W3&&zl(xp.p)&&x0(xp.p)<=qP)?xp.p:xs.p;string ez Xb){ez+=to_string(kq[xe?V8-k:k]+1);ez+=k+1<N?' ':'\n';}fputs(ez.c_str(),stdout)U0 0;}
