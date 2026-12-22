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
AI VI qv(const void*p_,VI i_){return(VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},4);}AI VI ba(const void*p_,VI i_){return(VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},2)<<16>>16;}AI unsigned te(VI x_){return __builtin_ia32_movmskps256((VF)x_);}AI bool np(VH x_){return __builtin_ia32_ptestz256((VL)x_,(VL)x_);}AI void ftz(){__builtin_ia32_ldmxcsr(0x9fc0);}
#else
AI VI qv(const void*p_,VI i_){VI r_;for(int l_=0;l_<8;l_++)r_[l_]=((const int*)p_)[i_[l_]];return r_;}AI VI ba(const void*p_,VI i_){VI r_;for(int l_=0;l_<8;l_++)r_[l_]=((const int16_t*)p_)[i_[l_]];return r_;}AI unsigned te(VI x_){unsigned r_=0;for(int l_=0;l_<8;l_++)r_|=unsigned(x_[l_]<0)<<l_;return r_;}AI bool np(VH x_){VL y_=(VL)x_;return!(y_[0]|y_[1]|y_[2]|y_[3]);}AI void ftz(){}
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
#define Z0 elapsed()
#define Z1 inline
#define Z2 push_back(
#define Z3 j=0;j<N;
#define Z4 u=0;u<N;u++)
#define Z5 qc&s
#define M U Zo
#define Z7 Z k=0;k
#define Z8 Z Zq
#define J ){S
#define Ya C Z5,C qw&m
#define Yb Z5,C qw&m
#define Yc C Z5
#define Yd Z k
#define Ye U true;
#define Yf S a=m.a,b=m.b,c
#define Yg bool
#define Yh __builtin_shuffle
#define P ;Z
#define Yj s.PO
#define Yk s.q3
#define Yl -numeric_limits<Y>::infinity()
#define Ym (VF*)
#define Yn Zl<S
#define L ){if(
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
#define T ;}if(
#define Y2 sizeof
#define Y3 ;fill_n
#define Y4 B Z1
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
#define Xh C E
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
#define H ;Y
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
#define X8 C Y
#define X9 Y qf,Y qa
#define Va qg.qr[u]
#define Vb m.a
#define Vc F[i]
#define Vd k+1]
#define Ve x=F[a],y=F
#define Vf Y2(S)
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
#define V4 *Ym(m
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
#define Uf 1.0
#define Ug Zt]
#define Uh qr()
#define Ui )O S
#define Uj swap
#define Uk J u
#define Ul X4+1
#define Um p[k]
#define Un j:in[k]
#define Uo Z5,qb&w,RNG&r,Xy qa
#define Up Gi+=m.pl;s.Ei+=m.pn
#define Uq s.q8+=V9;s.Up;s.k4(
#define Ur __builtin_ctz
#define Us )O Y
#define Ut qf,qa
#define Uu .001+38*I.01,s.qn)
#define Uv memset
#define Uw C Yn>
#define Ux s.q8
#define Uy C VF*
#define Uz Zl<E>
#define U0 k*KS),
#define U1 i++)
#define U2 qp(s);
#define U3 ;U
#define U4 S((
#define U5 ;}Yq
#define U6 hi[v]
#define U7 Yk[u]
#define U8 v:xv[u]
#define U9 ]X v<0)M
#define Wa xo(s,m,1
#define Wb yl[v][Xe(I nr[v]
#define Wc lo[v]
#define Wd zf(0,V8)
#define We F[i-1]
#define Wf hi[u]
#define Wg ;k++)
#define Wh s,zg,m
#define Wi s.qn*.001
#define Wj v=0;Yx'9')v=v*10
#define Wk x=F[p1],y=F[p2
#define Wl B Yg
#define Wm M S
#define Wn C VI
#define Wo P Zr
#define Wp ){Y
#define Wq xz.q0
#define Wr Yj[b]-Yj[a]
#define Ws Yp[b]-Yp[a]
#define Wt C Zj qQ=0x1FFFFu;m.pl=U4 n1&qQ
#define Wu char
#define Wv 0;Y
#define Ww ;}Zy
#define Wx =Vl ze()
#define Wy pw[x]+vu[y]
#define Wz (k+1)*G.KS]
#define W0 Ut,q9-1)){kl.wh
#define W1 Yz{U(a<0||b<0)
#define W2 -Yj
#define W3 (VI)
#define W4 xp.p.Xj
#define W5 KS)*p;v
#define W6 first
#define W7 Z Z4
#define W8 -Yp
#define W9 ;memmove
#define Qa >>16
#define Qb (Zj)
#define Qc end()
#define Qd q1&&qe
#define Qe Yt)E
#define Qf St<WN
#define Qg lo[u]
#define Qh }}if(
#define Qi Z t=0
#define Qj [i])
#define Qk lo[j]
#define Ql V7=0;j
#define Qm Z a=0;a
#define Qn V3 q=0;q
#define Qo J p1=Vb,p2=X4
#define Qp X6(uc.Zz,uc.Zz
#define Qq J Yy=m.j,d=Ul
#define Qr Y)Gi*0.001;qH=(Y)Ei*0.001
#define Qs X2)-U4 o1 X2+(o2 X2+(o3 X2
#define Qt pn+=U4 t X2+(z X2)-U4 l X2
#define Qu (Zm
#define Qw ;}S
#define Qx pz[Xe(xf)]
#define Qy V 0.,p6.xw-tv)-tu-1.e-12
#define Qz qw&m
#define Q0 m.pn
#define Q1 Vt L i<0||j==N)U 0.;S
#define Q2 1e-12
#define Q3 top
#define Q4 B Zl
#define Q5 )X
#define Q6 Y4 Y
#define Q7 (Y
#define Q8 Q Q
#define Q9 ++J
#define Ja C{U
#define Jb u,v)
#define Jc jc[j]
#define Jd 2*i+1],VI
#define Je ;Z8<K/8;U1{VF
#define Jf S(jc Qj,Xv(lo Qj,Xv(hi Qj
#define Jg );Q0=U4 n1 X2+(n2 X2+(n3
#define Jh qw m X!j2(Wh)Us d=xo(s
#define Ji X t>qt)Yv Y qz=(t-q4)
#define Jj zp>=0?zp:vf[Vy&4095]/zo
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
#define J1 ;C Yg
#define J2 )O if(
#define J3 +=8){VF
#define J4 w.zi(m)
#define J5 s.zf(Vb,X4);
#define J6 SR[Qu)a*N+b]
#define J7 Ya J Yy=X4,nf=b-a,ng
#define J8 pl+=U4 t&Xn+(z&Xn)-U4
#define J9 nc>2*Zm(zx)+256)yy(zx
#define Ka V3 Zq<Qu)N*N;U1 SR[i]
#define Kb ;W
#define Kc Y4 Zy
#define Kd Y9 S
#define Ke Vn<class
#define Kf F[c
#define Kg ){W
#define Kh r.Uh
#define Ki qf*qx
#define Kj ra[Ug
#define Kk ca[Ug
#define Kl xu::qH
#define Km 1]:N
#define Kn zx[j]
#define Ko KS)*c
#define Kp Vn<S WN
#define Kq )v->reserve
#define Kr S v){U
#define Ks Z7<N;++k
#define Kt uq+(b-a)
#define Ku C Qf>&s=xs
#define Kv w=0;w<qS;w++
#define Kw a=0,b=0,c=0
#define Kx 56&15)<py&&na)u=x6[(
#define Ky &](VI q)AL{VI x=qv(qK
#define Kz Q1 x=Vc,y=F[j];D q
#define K0 U3(Wy-(q&Yw*Xr+(q X0
#define K1 Xh cc=G.xy*qx/G.ki*G
#define K2 ly=&e7[Wz,*ln=&rt[Wz
#define K3 520]
#define K4 a,b)
#define K5 [n++]
#define K6 jl[u]
#define K7 i,j)
#define K8 (q7&8191)Jk
#define K9 ++z8){Ud Wp qk=-1e6
#define Ha if(Kk==j)Kk=qH,rp(Zt
#define Hb 0;e<WN;e++)for(Zn b
#define Hc U4 o1&qQ)+(o2&qQ)+(o3
#define Hd M Vz=2;Jt=b;X4=d-1
#define He J8 l&Xn+(h&Xn);m.Qt
#define Hf v;Zw&v,p,Y2 v)U3 v;
#define Hg v=vd[u][Xe(Jz]Xz;if
#define Hh i,Jz;a=sm(a)*E(occ
#define Hi Uy l=(Uy)(LS+c*LK),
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
#define Hw vw.ja(s)
#define Hx Z5,qb&w,C
#define Hy A=Ym(al+U0
#define Hz *qx,-0.5*zk,2.0*zk
#define H0 i=V8;i>=0;i--Uk=ud
#define H1 if(Kj==j)Kj=qH,Uv(qQ
#define H2 Ug=Kl;V7:G.in[k]J
#define H3 E(sv(K7)+d*E(rv(K7
#define H4 Z8<n8;U1{VF y=l[i]
#define H5 [i]-pw[j]:qo[Vs-vu
#define H6 ;Zj l=sr(x,v),h=sr
#define H7 sr(y,v);m.He+(h X2
#define H8 s);z5();mt(qe);zt(
Zx RNG{Zn s;explicit RNG(Zn x):s(x?x:88172645463325252ULL){}Zn Uh{s^=s<<13;s^=s>>7;s^=s<<17;U s J0 uni(){U(Uh>>11)*(Uf/9007199254740992.0)Qw qh(S n){U Vl(((Uh V6*(Zn)Qb n)V6;}};B C Wu*envs(C Wu*k,C Wu*d){C Wu*v=getenv(k)U3 v?v:d;}Q4<Wu>IN;B Zm IP=0;Xf fx(){IN.Xc(1<<22);Zm jk=0 Zh;;L jk==IN Y7)IN.Xc(IN Y7*2);Zm r=fread(IN.Vh+jk,1,IN Y7-jk,stdin)X r==0)Yv jk+=r;}IN.Xc(jk);IN.Z2 0);}Xf u5(){Vj IN[IP]&&(Vq' '||Vq'\n'||Vq'\r'||Vq'\t'||Vq'\v'||Vq'\f'))IP++;}B ll ze(){u5();ll Wj+Vi;U v;}B Zj vy(){u5();Zj Wj+Qb Vi;v*=1000;if(Vq'.'){IP++;Zj zk=100;Yx'9'){v+=zk*Qb Vi;zk/=10;}}U v;}Xd w8(){u5()H Wj+Vi X Vq'.'){IP++H f=0.1;Yx'9'){v+=Vi*f;f*=0.1;}}U v;}Xg N;B ll L0,qP;Q4<Y>Qv;Q4<ll>qR,jc,d8;Q4<Zj>SR;Q4<Yn>>xv,km;B Yn>lo,hi;Xd jw,qA;Y4 Zj sr W1?0u:J6;}Q6 sv W1?Hj:Q7)(J6&0x1FFFFu)*0.001;}Q6 rv W1?Hj:Q7)(J6 X2*0.001;}Q6 ww(Y G){U qA==0?Hj:log(V jw+G,Q2));}Xd qx=Uf;Q6 wx(Y G,Y qn,Y dG L qA==0)U Hj;if(qn>Uf||jw+G+dG<Uf)U ww(G+dG)-ww(G)H x=dG*qn;if(x>=0.05||x<=-0.05)U ww(G+dG)-ww(G)U3 x*(Uf-x*(0.5-x*(Uf/3.0-x*0.25)));}Q6 u6(Y z Wp zc=z>-20.0?z:-20.0;zc=zc<Hj?zc:Hj;int32_t w9=(int32_t)(12102203.0f*(E)zc+1064986823.0f);E r;Zw&r,&w9,Y2 r)H v=z>-20.0?Q7)r:Hj;U z>=Hj?Uf:v;}Wl xe;B ll jq;B ll x0(Uw&p){ll sx=0,c=jq;Z a:p){c+=jc[a]*sx;sx+=qR[a];}U c;}Xf yz(Uw&p,ll&Gi,ll&Ei){Gi=Ei=0;Z7+1<Xx){Zj v=SR[Qu)Um*N+p[Vd];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Xf d9(Uw&p,Y&G,Y&qH){ll Gi,Ei;yz(p,Gi,Ei);G=(Qr;}Xd nb(Uw&p Wp G,qH;d9(p,G,qH)U3 ww(G)-Q7)x0(p)/Q7)qP-0.002*qH;}Wl zl(Uw&p L(S)p Y7!=N)M Yn>q3(N,-1)Xb L Um<0||Um>=N||q3[Um]!=-1)M q3[Um]=k;}W7{if(q3[u]<Qg||q3[u]>Wf)M Z U8)if(q3[u]>=q3[v])M}Ye}Zx rx{S o,p;Xv e,l;};B rx y4 Q;B Yn>ud;Xg kv=0;Q4<Zn>kw,ko;V2 mc Yz{U(kw[Qu)a*kv+(b>>6)]>>(b&63))&1ULL;}V2 md Yz{C Zn*da=&ko[Qu)a*kv],*ab=&kw[Qu)b*kv]P w=0;w<kv;++w)if(da[w]&ab[w])Ye M}V2 ue Yz{U a!=b&&!mc(K4&&V lo[a]+1,lo[b])<=I hi[a]+1,hi[b])&&!md(K4;}CW Xf ke(){Yn>kx(N,0)P Z4 Z U8)kx[v]++;ud V5;Yn>st;W7 if(!kx[u])st.Z2 u);Vj!st.Xj Uk=st.back();st.pop_back();ud.Z2 u)P U8)if(--kx[v]Jk)st.Z2 v)Qw qS=(N+63)/64;kv=qS;Zl<Zn>me(Qu)N*qS,0),ga(Qu)N*qS,0)P H0[i]P U8){me[Qu)u*qS+v/64]|=Jl(v%64)P Kv)me[Qu)u*qS+w]|=me[Qu)v*qS+w];}}Xa J v=ud[i]P u:km[v]){ga[Qu)v*qS+u/64]|=Jl(u%64)P Kv)ga[Qu)v*qS+w]|=ga[Qu)u*qS+w];}}kw=ga;ko=me;W y5=[&](C Zl<Zn>&bs,S u){Yn>kq;Z Kv){Zn x=bs[Qu)u*qS+w];Vj x J b=V1(x);kq.Z2 w*64+b);x&=x-1;}}U kq;}P round=0;round<4;round++){Yg jx=Zo Z H0[i];Yn>d=y5(me,u)X d.Xj)O Yn>hs;Z v:d)hs.Z2 U6);sort(hs.Zz,hs.Qc)R qk=Wf V3 k=0;k<hs Y7 Wg qk=I qk,hs[k]-Vl(k+1)Q5 qk<Wf){Wf=qk;jx=Hk;}}Xa J v=ud[i];Yn>a=y5(ga,v)X a.Xj)O Yn>ls;Z u:a)ls.Z2 Qg);sort(ls.rbegin(),ls.rend())R qk=Wc V3 k=0;k<ls Y7 Wg qk=V qk,ls[k]+Vl(k+1)Q5 qk>Wc){Wc=qk;jx=Hk;Qh!jx)Yv}}Wl fy(C Zl<Wu>&ky,S q4,Yn>*kq=nullptr){Yn>kx(N,0)P Z4 if(!ky[u])Z U8)kx[v]++;Zl<Yn>>u7(N+1);priority_queue<Hu>,Zl<Hu>>,greater<Hu>>>uf;W y6=Y8 v,Jm L Wc<=k)uf.push({U6,v});Yq u7[Wc].Z2 v);}P Z4 if(!ky[u]&&kx[u]Jk)y6(u,q4);Yd=q4;k<Xx){Z v:u7[k])uf.push({U6,v});u7[k]V5 X uf.Xj)M W[h,v]=uf.Q3();uf.pop(Q5 h<k)M if(kq)kq->Z2 v)P w:xv[v])if(--kx[w]Jk)y6(w,k+1);}Ye}Ke mf,class nd>B Yn>pg(mf kz,nd ne){Yn>k2(N),bv(N),vz;Zl<Wu>ky(N)P Vm++v){k2[v]=km[v]Y7;++bv[U6];}Ks J qm=0,mg=k Zh;mg<N;++mg){qm+=bv[mg]X qm>=mg-k+1)Yv}S qk=-1,zr=k?vz.back():-1;Y zn=Yl P Vm++v L ky[v]||k2[v]||Wc>k||U6>mg||U6<k Us x=kz(zr,v)X x>zn){qk=v;zn=x;Qh qk<0)U{};vz.Z2 qk);ky[qk]=1;--bv[hi[qk]]P v
:xv[qk])--k2[v];ne(qk);}U vz;}B Yn>k3(C function<Y(S,S)>&kz){U pg(kz,[]Vl{});}B Yn>ph(Uw&fz){Yn>ug(N)Xb)ug[fz[k]]=k;U k3(Y8,Kr-Q7)ug[v];});}Xd pk=Uf;Q6 wEdge Yz{U sv(K4-0.002*pk*rv(K4;}Xd u8(Kr qR[v]Jk?1e18:Q7)jc[v]/Q7)qR[v];}HX B Zj qd Q8;Zx ry{S v;ry(ll x=0):v(S(x)){}operator ll()Ja v;}Ho qc{Yn>p,q3;ry PO[K3,PP[K3;Zj zs Xk={};ll q8=0,Gi=0,Ei=Wv G=0,qH=0,qn=Uf;Zy k4(){G=(Qr;qn=(jw+G>=Uf)?(Uf/(jw+G)):2.0 Ww x4(Uw&rz){p=rz;q3.Xt N,0);Wd;q8=x0(p);yz(p,Gi,Ei);k4()Ww zf(Jq c){Uc<=c Wg{q3[Um]=k;PO[Vd=PO[k]+qR[Um];PP[Vd=PP[k]+jc[Um];}Yd=V a-1,0);k<=c Wg u9(k)Ww u9(Jm Uk=Um;zs[u]=k+1<N?qd[u][p[Vd]:0 J0 qD()Ja ww(G)-Q7)q8*qx-0.002*qH Qw at(Jm)Ja(k<0||k>=N)?-1:Um;}Ho qw{S xa=0,Kw,pl=0,pn=0,j=0;ll dC=0;};Kc z4(Yc,Qz J Yy=X4;S pa=Xo(a-1),x1=Hp],xb=F[b-1],y1=F[b],yc=Kf],nc=Xo(c+1);Zj o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc);Wt)+(n2&qQ)+(n3&qQ))-Hc&qQ)Jg Qs);ll OA=Wr,PA=Ws,OB=Yj[c+1]W2[b],PB=Yp[c+1]W8[b];V9=OB*PA-OA*PB;}V2 ql(J7=c-b+1;if(nf<=ng){Uc<b Wg Z y:xv[Xl]J q=Yk[y]X q>=b&&q<=c)M}}Yq{Yd=b;k<=c Wg Z x:km[Xl]J q=Yk[x]X q>=a&&q<b)M}}Ye}V2 vv(J7=c-b+1;Uc<b Jr+ng>hi[Xl])M Yd=b;k<=c Jr-nf<lo[Xl])M U ql(Xp;}Kc ya(Yb J*p=F.Vh+Vb,x=Vx-Vb,y=Ul-Vx,t Q X x<y){Zw t,p,Vf*x)W9(p,p+x,Vf*y);Zw p+y,t,Vf*x)U5{Zw t,p+x,Vf*y)W9(p+y,p,Vf*x);Zw p,t,Vf*y);}J5}Kc v0(Yc,Qz Qo;S Wk],a=Xo(p1-1),b=F[p1+1],c=F[p2-1],d=Xo(p2+1);Zj o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d);Wt)+(n2&qQ)+(n3&qQ)+(n4&qQ))-Hc&qQ)+(o4&qQ)Jg X2+(n4 Qs+(o4 X2);ll OM=Yj[p2]W2[p1+1],PM=Yp[p2]W8[p1+1];V9=(qR[y]-qR[x])*PM+qR[y]*jc[x]+OM*jc[x]-qR[x]*jc[y]-OM*jc[y];}V2 x5(Ya Qo,Wk]P z:xv[x]J q=Yk[z]X q>p1&&q<=p2)M}Z z:km[y]J q=Yk[z]X q>=p1&&q<p2)M}Ye}V2 jy(Ya Qo,Wk]X hi[x]<p2||lo[y]>p1)M U x5(Xp;}Kc wy(Yb){Uj(F[Vb],F[X4]);J5}Y4 S uh(RNG&zg L N<=1)U 1;Zn r=Vy;Zj r3=Qb(r V6,r4=Qb r;S lim=(r4<3435973837u)?I V8,12):(V8)U3 1+Vl(((Zn)r3*Qb lim)V6;}Q4<Yn>>za;B Yn>ps,jl;Xd pw Q,vu Q,qo Q8,jm,yb,k5;Xg q9;Xd bw Q8,gb;B ll ni Q8;Xg nj Q,mh Q;Xf yd(){W7{S l=0,n=0;ll a Q;Z Vm v++)if(u!=v L mc(Jb||U6<=Qg)++l;X1!mc(v,u)&&Wc<Wf)a K5=qR[v]*jc[u]-qR[u]*jc[v];}sort(a,a+n);ll*p=ni[u];p[l]=0;Z7<n;++k)p[l+Vd=p[l+k]+a[k]R x=nj[u]=V l,Qg),y=mh[u]=I l+n,Wf);ll z7=*min_element(p+x,p+y+1);Yd=x;k<=y Wg Um-=z7;}W7 Z Vm v Q9 l=V nj[u],nj[v]-1),r=I mh[u],mh[v]-1)X l>r){bw[Vr=1e5;O}W f=Y8 k){U ni[u][k]+ni[v][Vd;};Vj l<r J m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Yq r=m;}bw[Vr=qx*f(l);}}Xf jr(Y t){jm=.72;yb=.55;k5=.48;q9=4;Z u=0;u<N;++u)Z Vm++v)qo[Vr=ue(Jb?sv(Jb*t-Hl*rv(Jb-gb*bw[Vr:-1e9;Hv<q9;K9,Xw=qk;Z Z3++j Wp q=z8%2?qo[j]H5[j]X q>qk)Xw=qk,qk=q;X1 q>Xw)Xw=q T qk<-10)qk=0;if(Xw<-10)Xw=qk;Y&x=z8%2?vu[i]:pw[i];x=.55*x+.45*(yb*Xw+(1-yb)*qk);}}}Xf jz(Yc){Hv<2;K9;Z Z3++j L Yk[z8%2?i:j]==1+Yk[z8%2?j:i]Us q=z8%2?qo[j]H5[j];qk=V q,qk)T qk<-10 Us&x=z8%2?vu[i]:pw[i];x=(x+qk)*.5;}}}Xf z5(){za.Xt N,{}Vv++a Kg&jg=za[a]P b=0;b<N;++b)if(ue(K4)jg.Z2 b)R qm=I 24,S(jg Y7));partial_sort(jg.Zz,jg.Zz+qm,jg.Qc,Y8 x,S y){U qo[a][x]-jm*vu[x]>qo[a][y]-jm*vu[y];});jg.Xc(qm);}ps.Xt(Zm)N*24,0);jl.Xt N,0 Vv++a){jl[a]=Vl za[a]Y7;Hm(za[a].Zz,za[a].Qc,ps.Zz+Qu)a*24);}}Zx ui{S qr Q[16];D Wu gc Q[16][16],jd Q[16];Zy v1(){Xa)Ql<qm;j Q9 n=0;Z7<qm Wg if(qr[i][k]>=0&&qr[i][k]!=qr[Vs)gc[Vs K5=k;jd[Vs=n;}}S uj(S i,S j,D uk J n=jd[Vs;U n?gc[Vs[(uk*n)>>8]:j Qw qm=0,qj=Wv kr[16]{};Zy nk(Yc,Y k6 L qm==16 J bx=0,nl=-1,mi=Jn r5
[16]{};Z7<V8;++k Kg jg=qr[Xl]P j=0;j<16;j++)r5[j]+=jg[j]==F[Vd;}Z8<16;i++L r5[i]>nl)nl=r5[i],bx=i;if(kr[i]<kr[mi])mi=i;}qj=nl*10>=N*9?bx:mi;if(k6<kr[qj])U;}kr[qj]=k6;Ud)qr[Vc][qj]=Xo(i+1);qj=(qj+1)&15;qm=I qm+1,16);v1();}};B ui qg;Xg zd Q,zh Q;Xg ul Q,x6 Q,na;Xg gf,py;Xd gg,y7;Xf kf(Ua&zg L N<4)U;Xd ev Q,mj Q;Z8+1<N;++i J a=Vc,b=F[i+1];ev[i]=sv(K4 Vg(K4 R ml Yu j=0;j<Xq;j++)ml+=qg.qr[a][j]==b;ul[a]=ml;ev[i]+=gg*(.001+40*s.qn)*ml/16.;mj[i]=ev[i];}na=0;ul[F.back()]Yu Zr if(ul[j]<gf)x6[na++]=j;S gh=((V8)*58)/100;X6(mj,mj+gh,mj+(V8))H thr=mj[gh]R q4=0;Ud L i+1==N||ev[i]<thr||i-q4+1>=16||!Vo(16)){Yd=q4;k<=i;++k){zd[Xl]=i-k+1;zh[Xl]=k-q4+1;}q4=i+1;}}}Xg pz Q,xf=0;Xd y8 Q;Xf k7(Yc){B pair<Y,S>xw Q;S n=0;Z7+1<N;++k J a=Xl,b=F[Vd H v=sv(K4 Vg(K4;xw K5={v-V v,y8[a])-k5*vu[b],a};}xf=V 1,I n,N/10));X6(xw,xw+xf-1,xw+n);Z8<xf;++i)pz[i]=xw[i].Xw;}Wl j2(Ua&zg,Qz,D qe=0){Zn r0=Vy;Zj b0=Qb(r0 V6,b1=Qb r0;if(N>=5&&b0<(qe?3650722201u:2018634629u)J x=Vl(((Zn)b1*Qb N)V6,y;{Yr xb=Yk[pz[((b1 Qa)*Qb xf)Qa]],msk=-Vl((xf!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}Yr px=F[x];C Zj cs=I qe?qe:24u,Qb jl[px]);Zn r1=Vy R p3=0;if(qe Hs&&(r1 V6<1073741824u J v=qg.qr[px][Vo(Xq)U9 y=X5;}X1!cs||Qb(r1 V6<687194767u)y=Vl(((Zn)Qb r1*Qb N)V6;Yq{Zj k1=1u+Qb(((Zn)Qb r1*cs)V6 R y9=ps[Qu)px*24+Vo(Vl k1)];y=Yk[y9&0xFFFF];p3=y9 Qa T Jw)M Zn r2=Vy R r6=(qe||Qb(r2 V6<2576980378u)?I 6,N):N;S kg=1+Vl(((Zn)Qb r2*Qb r6)V6 J1 lt=x<y;Yg sd=(r2&1ULL)!=0;if(p3&&((r2>>40)&3ULL))sd=(p3==2)X qe&&((r2>>42)&7ULL)<3ULL J r7=sd?zd[F[y]]:zh[px];kg=r7 Qw a1=sd?x+1:V 0,x-kg+1),b1p=sd?y:x+1,c1=sd?I V8,y+kg-1):y-1;S b2=sd?I x,y+kg):V y+1,x-kg+1);Vz=0;Vb=lt?a1:y;Vx=lt?b1p:b2;X4=lt?c1:x;z4(Xp;Ye}if(N>=3&&b1<1073741824u J p1=Vo(N),d=1+uh(zg),p2=p1+d;if(p2>=N)M Vz=1;Vb=p1;X4=p2;Vx=-1;v0(Xp;Ye}Zj rl=Qb(Vy V6 R jk=1+(rl>=2362232013u)+(rl>=3435973837u)X rl>=3951369912u)jk=4+Vo(5)R d=uh(zg),i=Vo(N)J1 fw=(Vy&1ULL)!=0;Vz=0;Vb=fw?i:i-d;Vx=fw?i+jk:i;X4=fw?i+jk+d-1:i+jk-1;if(Vb<0||Vx<=Vb||X4<Vx||X4>=N)M z4(Xp;Ye}V2 r8(Ua&zg,Qz,S kk,S um){Zn r=Vy R x=Vo(N),y X(r&7)<2&&xf)x=Yk[pz[Vo(xf)]]R u=F[x]X(r&24)&&K6)y=Yk[ps[24*u+Vo(1+Vo(I 12,K6)))]Xz];X1(r&Jz Hs J v=Va[Vo(Xq)U9 y=X5 U5 y=Vo(N)X Jw)Wm a=I x+1,y),c=V x+1,y)R p=1+Vo(kk),q=1+Vo(kk)X(r&192)Jk)p=zd[F[y]],q=zh[u]X((r>>12)&15)<(D)um)q=p;S b,d;if(r&512){b=a;d=c;a-=p;c-=q U5 b=a+p,d=c+q;if(a<0||b>=c||d>N)Hd;m.j=c;W bz=Vt J x=Xo(i-1),y=Xo(j-1),v=Xo(i),w=Xo(j)H6(y,w),t=sr(x,w),z=H7);};bz(a,c);bz(b,d);V9=(Yj[d]W2[b])*(Yp[c]W8[a])-(Yp[d]W8[b])*(Yj[c]W2[a]);Ye}V2 un(Ya Qq;Uc<b Wg Z v:xv[Xl])if(X5>=b&&X5<d)M Yd=c;k<d Wg Z v:km[Xl])if(X5>=b&&X5<c)M Ye}V2 mm(Ya Qq;Uc<b Jr+d-b>hi[Xl])M Yd=c;k<d Jr+a-c<lo[Xl])Wm xx=d-c-(b-a)X xx)Yd=b;k<c Jr+xx<lo[Xl]||k+xx>hi[Xl])M U un(Xp;}Xf wz(Yb Qq;S uq Q;W p=F.Vh;Hm(p+a,p+b,uq);Hm(p+c,p+d,Kt)W9(p+a+(d-c),p+b,(c-b)*Vf);Hm(uq,Kt,p+d-(b-a));Hm(Kt,Kt+(d-c),p+a);s.zf(a,d-1);}V2 xn(Ya){U Vz==2?mm(Xp:Vz==0?vv(Xp:jy(Xp;}Kc zy(Yb L Vz==2)wz(Xp;X1 Vz==0)ya(Xp;Yq wy(Xp;Uq);}Q6 xo(Ya,S mo,Y qf=Uf L mo==0)U-Q7)V9*qx;X8 v=wx(s.G,s.qn,Q7)m.pl*0.001)-qf*Q7)V9*qx-Q7)Q0*2e-6;U(Ux+V9>qP&&V9>0)?Yl:v;}Xd k8(Ua&zg,S mo Wp v2=Jn nm Yu it=0;it<4000&&nm<600;it++){Jh,m,mo)X d<0&&isfinite(d)){v2+=-d;nm++;}}U nm?(v2/nm)/0.9:1e-6;}B qc xp;Xd k9=Yl;Xf qp(Yc L Ux>qP)U;Y f=s.qD(Q5 f>k9){k9=f;xp=s;}}Xf ur(Z5,RNG&zg,Y qt){qc va=s;Y T0=k8(s,zg,0),qN=T0,zo=Uf/qN,q4=Z0 Zh long
it=0;Ux>qP;it++L(it&255)Jk Wp t=Z0 Ji/V 1e-9,qt-q4);qN=T0*pow(1e-4,qz);zo=Uf/qN;}Jh,m,0)X d<0&&zg.uni()>=u6(d*zo)J2!xn(Xp)O zy(Xp X Ux<va.q8)va=s;}s=std::move(va);}Zx qb{Kd qy=1000000;Yg z9=Zo S q0=0,q2 Q={},qO[K3,zm Q;Yt)Xv f0[528]{},f4[528]{},qo[528]{};Zy nn(Yc){Ks J&w=zm[Xl];w=Xu w+(qO[k]?2:-1),4,20);}x4(s);Ks)q2[Vd=q2[k]+qO[k];q0=q2[N];}Xg qu(S v,Jm){U V{0,Wc-k,k-U6})Ww ks(Yc,Jm J v=Xl;f0[k]=Wc-k;f4[k]=k-U6;qo[k]=zm[v];qO[k]=qo[k]*qu(v,k)Ww x4(Yc){Ks)ks(s,k)Qw zi(C Qz)Ja q0?q2[Ul]-q2[Vb]:0 Qw ye(Jq b,S e)C{B C VH id=Ue,7,8,9,10,11,12,13,14,15};VH v2{},bad{}Kb yf=[](C Xv*p)AL{VH Hf}P r=0;r<2;r++){C X7 sh=r?a-b:e-b;Yr to=r?e:b;Z i=r?b:a;i<to;i+=16){VH x=yf(f0+i)-sh,y=yf(f4+i)+sh,d=x>y?x:y;d=d>0?d:(VH){}X i+16>to)d&=id<X7(to-i);bad|=d>8;v2+=d*yf(qo+i)T!np(bad))U qy T np(v2))U 0;VI t=(W3 v2<<16 Qa)+(W3 v2 Qa)U3 t[0]+t[1]+t[2]+t[3]+t[4]+t[5]+t[6]+t[7];}using qF=X7 __attribute__((__vector_size__(16)));Ke yg>Yg f5(S xg,S to,S sh,S&q5,yg&x7)C{if(xg>to)Ye S i=xg;B C qF id=Ue,7};qF v2{},nq{}Kb yf=[](C Xv*p){qF Hf}Zh;i<=to;i+=8){qF x=yf(f0+i)-X7(sh),y=yf(f4+i)+X7(sh);qF d=x>y?x:y;d=d>nq?d:nq;if(i+7>to)d&=id<=X7(to-i);qF jh=d>X7(8)X __builtin_memcmp(&jh,&nq,Y2 jh))M v2+=d*yf(qo+i);}q5+=v2[0]+v2[1]+v2[2]+v2[3]+v2[4]+v2[5]+v2[6]+v2[7]U3!x7(q5);}Ke yg>S xh(Ya,S vb,yg x7)C{if(z9)U 0;C Yf=X4;if(Vz==2 J j=m.j,d=c+1,z=-vb X!f5(a,b-1,d-b,z,x7)||!f5(j,c,a-j,z,x7)||!f5(b,j-1,d-j-b+a,z,x7))U qy;U z T Vz J Ve[c],u=qu(x,c),v=qu(y,a)X V Jb>8)U qy;U qo[a]*u+qo[c]*v-qO[a]-qO[c]T f4[a]+c-b+1>8||f0[b]+b-a>8)U qy;Yr z=ye(a,b,c+1)U3 z==qy?z:z-vb Ww js(Ya,S q5 L z9)U;Yr b3=q0;q0+=q5;Yr a=Vb,c=X4;if(Vz==1){ks(s,a);ks(s,c)U5 Uc<=c;++k)ks(s,k)X q0){Yd=b3?a:0;k<=(b3?c:V8);++k)q2[Vd=q2[k]+qO[k]X b3&&q5)Yd=c+2;k<=Xx)q2[k]+=q5;}}};Xd gi;B X8 us=0.253,gj=1.29,yh=1.16;B X8 r9=2.4;Xf mp(Yc,S u J i=U7,qm=Wv r=1./(Uu)H xw[24],zk=0.002+100.0*s.qn;S*jg=ps.Vh+24*u;Z v:za[u]J j=X5,p=Xo(j-1)H u9=sv(Jb Vg(Jb,hc=sv(p,v)Vg(p,v)R dv=Ub(v,i+(i<j)),du=Ub(u,j-(i<j));ll re,rg;if(i<j){ll om=Yj[j]W2[i+1],pm=Yp[j]W8[i+1];re=qR[v]*pm-jc[v]*om;rg=om*jc[u]-pm*qR[u]U5{ll om1=Yj[i+1]W2[j+1],pm1=Yp[i+1]W8[j+1],om2=Yj[i]W2[j],pm2=Yp[i]W8[j];re=om1*jc[v]-pm1*qR[v];rg=qR[u]*pm2-jc[u]*om2 J0 gk=zk*I 0.5,0.06*dv)+Xu 0.65*Y(re)Hz)H gl=zk*I 0.5,0.06*du)+Xu 0.65*Y(rg)Hz)R y9=((gk<=gl?2:1)<<16)|v;Y wa=p<0?0:hc-pw[p]H zn=u9-gi*bw[Vr-k5*wa-(1-k5)*vu[v]*jm-I gk,gl)-zk*(0.25*abs(i-j)/N)X p>=0)zn-=y7*zk*(ul[p]/16.0)X v==za[u].front())zn+=.35*zk;Y z=u9*r,reg=z-(vu[v]+pw[u])*r,di=abs(i+1-j),hd=r*bw[Vr H pu=rg*(r*qx),pv=re*(r*qx)H vc=Xu I pu+.1*du,pv+.1*dv),-1.,3.)H xz=.29*I 8.,.2*I du,dv))-.74*Jo.2*du)-.54*Jo.2*dv)H x8=1.9*z+3.02*reg-1.16*V 0.,reg)-1.18*wa*r-1.37*Jo hd);x8+=xz-.4*I 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==za[u].front());x8-=gj*(p>=0?ul[p]/16.:0.);x8-=yh*(.39*Xu pu,-1.,3.)+.25*Xu pv,-1.,3.)-.24*Xu I pu,pv),-1.,2.)+.71*vc+.51*Xu vc,0.,2.));zn=(1.-us)*zn*(r*4.9)+us*x8-r9*(i+1==j)R k=qm++;Vj k&&xw[k-1]<zn){xw[k]=xw[k-1];jg[k]=jg[k-1];--k;}xw[k]=zn;jg[k]=y9;}}Xd j3(Yc Wp v2=Hj;Z Vm++v)v2+=abs(Y(qR[v])*Yp[N]-Y(jc[v])*Yj[N])*qx;U Xu 0.003*N/(v2+0.1),0.45,4.0);}Xg vd Q[32],mr[25][32];Xf ms(S u,D sh J cs=I sh,(D)K6);Z8<32;++i J h=mr[cs][i];vd[u][i]=cs?ps[u*24+h]:u;}}Xf mt(D sh){Z8<=N;U1 qd[i][N]=qd[N][i]=0;Yd=1;k<=24;++k Wp gm=0,g=Jn j Yu i=1;i<=k;++i)g+=Uf/i;Z8<k;++i){gm+=g/k;g-=Uf/(i+1);Vj j<32&&(j+.5)<32*gm)mr[k][j++]=i;}}Z u
=0;u<N;++u){ms(u,sh)P Vm++v)qd[Vr=(sr(Jb&Xn+((sr(Jb X2<<19);}}Xg mv=2,he=6,mw=3;V2 gn(Ua&zg,Qz){Zn r=Vy R u=U4 Zn(Zj(r))*N)V6 X S(r>>Kx(r Qa Xz)*na)Qa];X1(r&3)Jk&&xf)u=pz[((r Qa Xz)*xf)Qa]R id=0,x=U7,e=vd[u][(r>>35)&31]R v=e Xz;if(U4 r>>47)&7)<mv Hs){id=((r>>56)*Xq)>>8;v=Va[id]X v<0||Xo(x+1)==v){id=qg.uj(u,id,(r>>4)&255);v=Va[id U9}e=v Qw y=X5 X Jw)M Yg x9=x<y;Yg zb=((e Qa)&&((r>>40)&3))?Yg(e X2:Yg(r>>42&1)R kg=1+U4(r>>50 Xz)*he)>>14)X U4 r>>43)&7)<mw)kg=zb?zd[v]:zh[u];{if(zb?(x+S(x9)<Wc-8||x+S(x9)>U6+8):(y-S(x9)<Qg-8||y-S(x9)>Wf+8))M}if(!(e Qa)&&mv>S(r>>47&7)Hs J b4=id;kg=1;if(zb){Vj y+kg<N&&qg.qr[F[y+kg-1]][b4]==F[y+kg])++kg U5{Vj x>=kg&&qg.qr[F[x-kg]][b4]==F[x+1-kg])++kg;}}S z=zb?y+kg:x+1-kg;S a=Vb=x9?I x+1,V 0,z)):y;S b=Vx=x9?(zb?y:x+1):I x,V y+1,z))R c=x9?V y,I N,z)):x+1;X4=c-1;S i=a?Hp-Km,j=F[b-1],k=Kf-1],A=Hp],qO=F[b],qM=c==N?N:Kf];Zj g=qd[i][qO]+qd[j][qM]+qd[k][A],h=Vk[i]+Vk[j]+Vk[k];m.pl=S(g&Yw-S(h&Yw;Q0=S(g Vp-S(h Vp;V9=(Yj[c]W2[b])*(Ws)-(Yp[c]W8[b])*(Wr);Ye}Xg kt Q[6],xc Q,gp;Xd gq,je;B Xv jo Q8;Y4 S ve(Yc,Jq c Uk=Hp-1],v=Kf-1],Ve[c]U3 jo[u][y]+jo[v][x]-jo[u][x]-jo[v][y];}Xf ut(Yc,S u J a=U7+1,n=0,k[6]X a<N)Z z=0;z<K6;z Q9 b=Yk[ps[24*u+z]Xz]R d=abs(b-a)X!b||d<2 Ui v=F[b-1],Ve[b]R A=Ub(x,b)+Ub(y,a)R qP=Ub(u,b-1)+Ub(v,a-1)R g=ve(s,K4-S(gq*28000*Q7(d)/N+.16*I 9,I A,qP)))Q5 n>=6&&g<=k[5]Ui t=I n,5);Vj t&&k[t-1]<g)k[t]=k[t-1],kt[u][t]=kt[u][t-1],--t;k[t]=g;kt[u][t]=y;n=I 6,n+1);}xc[u]=n;}V2 gs(Ua&r,Qz,S kk,S um Uk=Xe(N),x=U7+1 X!xc[u]||x>=N)Wm y=Yk[kt[u][Xe(1+Xe(xc[u]))]]X x>y)Uj(x,y)X!x||x+1>=y)Wm Kw,d=Wv qk=-1e99;Ql<gp;j++){Zn w=Kh R i=1+U4(w V6*kk)V6 R k=(w&15)<(D)um?i:1+U4(w>>8 Xz)*kk)Qa)R A=x-(w&16?i:0),qM=y-(w&16?k:0),qP=A+i,qO=qM+k X!A||A<0||qP>=qM||qO>=N Ui f=w&16?ve(s,A,qM):ve(s,qP,qO);ll q8=(Yj[qO]W2[qP])*(Yp[qM]W8[A])-(Yp[qO]W8[qP])*(Yj[qM]W2[A])H q=f-q8*je;if(q>qk)qk=q,a=A,b=qP,c=qM,d=qO,V9=q8 T!a)Hd;m.j=c;W ji=Vt J x=We,y=F[j-1],v=Vc,w=F[j]H6(y,w),t=sr(x,w),z=H7);};ji(a,c);ji(b,d);Ye}Xd vf[4096];Xg my,mz;V2 fan(Ua&r,Qz,Xy gt,Y&zp){Zn a=Kh,b=Kh R u=U4 Zn(Zj(a))*N)V6 X S(a>>Kx(a Qa Xz)*na)Qa];X1!(a&3)&&xf)u=pz[((a Qa Xz)*xf)Qa]R i=U7+1,e=vd[u][a>>35&31],v=e Xz;if(S(a>>46&7)<mv Hs){v=Va[(a>>56)*Xq>>8 U9 e=v Qw j=X5 X i==j||i-1==j)M Yg zb=e Qa&&(a>>40&3)?Yg(e X2:Yg(a>>42&1)X zb?Ub(v,i-(i>j))>8:Ub(u,j-(i<=j))>8)Wm x=i==N?N:Vc,y=!j?N:F[j-1];ll q=Yj[j]W2[i],p=Yp[j]W8[i]H qK=qx*qf*p,qJ=qx*qf*q;S kg=S(a>>43&7)<mw?(zb?zd[v]:zh[u]):1+U4(a>>50)*mz)>>14)R mn=i<j?(zb?j+1:0):j+1,mx=i<j?(zb?N:i-1):i-1;if(mn>mx)Wm k=zb?I mx,j+kg):V mn,i-kg);Zj l=qd[Vr,h=Vk[u]+Vk[y];X8 zk=Wi;Y th=1/zo,qk=Jn m0=-1;Qi;t<my;t Q9 w=k+(zb?t:-t)X w>mx||w<mn)w=zb?mn+t-1:mx-t+1;if(w<mn||w>mx)Yv S o=w?F[w-Km,d=w<N?F[w]:N;Zj ge=l+qd[y][d]+qd[o][x],vb=h+Vk[o]R dg=S(ge&Yw-S(vb&Yw,dr=S(ge Vp-S(vb Vp H xd=vf[b&4095]*th;Y z=gt+dg*zk-dr*2e-6-(Yj[w]W2 Qj*qK+(Yp[w]W8 Qj*qJ+xd;if(z>qk){qk=z;zp=xd;m0=w;m.pl=dg;Q0=dr;Yv}b>>=12 T m0<0)M k=m0;Vb=I{i,j,k});X4=V{i,j,k})-1;Vx=i+j+k-Vb-X4-1;V9=(Yj[k]W2 Qj*p-(Yp[k]W8 Qj*q;Ye}Xg uu,p4;Wl hf(Yb,qb&w,Y xd,X9,RNG&r J Yy=Ul;Yg zw=b-a<c-b;if(I b-a,c-b)>4||c-a<3)M Zn w0[8]={}Kb&jg=zw?ko:kw;W ji=Y8 v Kg*p=&jg[kv*v]P z=0;z<kv;z++)w0[z]|=p[z];}R l=zw?b:a,h=zw?c:b;Yd=zw?a:b;k<(zw?b:c)Wg ji(Xl)R p Q,t Q,n=0,f=0;Yg m1=p4&&Xe(16)<p4;S kh=-1;Z d=0;d<h-l;d Q9 k=zw?l+d:h-d-1,x=Xl;Yg m2=w0[x>>6]>>(x&63)&1 X!m2&&m1&&k==kh){m2=Hk;ji(x)T m2 L n>=uu)M t K5=x;if(m1
&&((zw?zd[x]:zh[x])>1))kh=k+(zw?1:-1)U5 p[a+f++]=x T!n||!f)M if(zw){Hm(F.Zz+a,F.Zz+b,p+a+f);Hm(t,t+n,p+c-n)U5{reverse(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Hm(F.Zz+b,F.Zz+c,p+a+n)Qw dg=0,de=0,xh=-J4,u=Xo(a-1),v=u;ll po=Yj[a],dc Yu i=a;i<=c;i Q9 x=i==c?Xo(c):p[i],y=Xo(i);Zj j=sr(u,x),k=sr(v,y);dg+=S(j&Xn-S(k&Xn;de+=S(j X2-S(k X2;u=x;v=y;if(i==c)Yv S d=Ub(x,i)X d>8)M xh+=d*w.zm[x];dc+=(po-Yj[Yk[x]])*jc[x];po+=qR[x]T Ux+dc>qP||dg*Xr-de*2e-6-qf*dc*qx+xd<=qa*xh)M Hm(p+a,p+c,F.Zz+a);s.zf(a,c-1);Ux+=dc;s.Gi+=dg;s.Ei+=de;s.k4();w.js(s,m,xh);Ye}Xd wb[65536],b5,v3;Xg gu,b6;Wl m3(Ua&r,Qz,Xy qa,Y&zp J a=(xf&&Xe(4)Jk)?(Yk[Qx]+1)%N:Xe(N)R jk=I N-a,Xe(16)<b6?zd[Hp]]:1+Xe(gu))R b=a+jk,Ve[b-1],fn=0,fo=N-jk;Z i=a;i<b;i++Uk=Vc;fn=V fn,Qg-i+a);fo=I fo,Wf-i+a)P v:km[u])if(X5<a)fn=V fn,X5+1)P U8)if(X5>=b)fo=I fo,X5-jk)T fn>fo)Wm l=Xo(a-1),h=Xo(b)Kb zn=Vt){Zj z=sr(K7 U3 S(z&Xn*Wi-S(z X2*2.e-6;}H jm=Ki*(Ws),b7=Ki*(Wr)H c0=zn(l,x)+zn(y,h)-zn(l,h)-jm*Yj[a]+b7*Yp[a];D hg=Kh Xz;Y qN=b5/zo,ss=Jn q3=-1;Y qk=c0+qN*v3*wb[Kh Xz]-I 2.e-3,qa*8);Yd=fn;k<=fo+jk;k++L(k>=a&&k<=b)||(k<a?k:k-jk)<fn||(k<a?k:k-jk)>fo Ui i=Xo(k-1),j=Xo(k)H z=zn(i,x)+zn(y,j)-zn(K7-jm*Yj[k]+b7*Yp[k]H nx=wb[(hg+k)Xz]*qN;if(z+nx>qk)qk=z+nx,q3=k,ss=nx T q3<0)M Vb=I a,q3);X4=V b,q3)-1;Vx=q3<a?a:b;z4(Xp;zp=V 0.,ss);Ye}Xg nu,yl Q[12],nr Q;Xf zt(){Z Vm v Q9 n=Wv ug[12]P Z4{if(qo[Vr<-1e6 Us x=qo[Vr-jm*pw[u]R t=I 11,n)X n==12&&x<=ug[11])O Vj t&&x>ug[t-1])ug[t]=ug[t-1],yl[v][t]=yl[v][t-1],t--;ug[t]=x;yl[v][t]=u;n=I 12,n+1);}nr[v]=n;}}Xg vg;Xd jt,zz,vh;Xd wc,m4,m5,z6;B array<ll,3>m6[24];Xg q6;Xg nv,vi;Xd we;Xg f6 Q8;Xg b8,m7;Ke qN,class qF>AL Kc swing(qN*A,S x,S y,S W6,S Xw){qN t[528];Yr n=x+y,qS=32/Y2(qN)Kb zp=[](qN*to,C qN*xg,S n,qN ji)AL{S i=0;qF v Zh;i+qS<=n;i+=qS){Zw&v,xg+i,Jz;v+=ji;Zw to+i,&v,32)T i<n L n>=qS){Zw&v,xg+n-qS,Jz;v+=ji;Zw to+n-qS,&v,32)U5 for(;i<n;U1 to[i]=xg[i]+ji;}};zp(t,A,n,0);zp(A,t+x,y,W6);zp(A+y,t,x,Xw);}Kc uv(Hx Qz,S q5 L w.z9){zy(Xp;U;}Yr a=Vb,x=Vx-a,y=Ul-Vx,n=x+y,e=a+n,q=I x,y)R*p=F.Vh X q<=4){B Wn id=Ue,7};B C VS is=Ue,7}J1 up=x<=y;Yr l=n-q,xg=up?q:-q,W6=up?0:q,c4=a+(up?l:0),hh=up?a:Vx;Yr dO=up?S(Yj[a]W2[Vx]):S(Yj[e]W2[Vx]),dP=up?S(Yp[a]W8[Vx]):S(Yp[e]W8[Vx])R w1[4];Z7<q Wg w1[k]=p[hh+k]R*C TO=(S*)Yj+1,*C TP=(S*)Yp+1;W xx=Y8 o)AL{Yr k=a+W6+o;Wn in=id<l-o;C VS is2=is<X7(l-o)Kb nw=Y8*A,S ji)AL{VI v,w;Zw&v,A+k+xg,Jz;Zw&w,A+k,Jz;v=in?v+ji:w;Zw A+k,&v,Jz;}Kb ny=[&](Xv*A,S ji)AL{VS v,w;Zw&v,A+k+xg,16);Zw&w,A+k,16);v=is2?v+X7(ji):w;Zw A+k,&v,16)U3 v;};nw(p,0);nw(TO,dO);nw(TP,dP);ny(w.f0,xg);ny(w.f4,-xg);ny(w.qo,0);}X up)Z o=0;o<l;o+=8)xx(o);Yq Z o=(l-1)&~7;o>=0;o-=8)xx(o)R uo=TO[c4-1],up2=TP[c4-1];Z7<q Wg{Yr v=w1[k],z=c4+k;C W&f=y4[v];p[z]=v;TO[z]=uo+=f.o;TP[z]=up2+=f.p;w.f0[z]=f.e-z;w.f4[z]=z-f.l;w.qo[z]=w.zm[v];}Uc<e Wg Yk[Um]=k U5{S*z=p+a,t Q X x<y){Zw t,z,Vf*x)W9(z,z+x,Vf*y);Zw z+y,t,Vf*x)U5{Zw t,z+x,Vf*y)W9(z+y,z,Vf*x);Zw z,t,Vf*y);}ll o=Yj[a],r=Yp[a];Uc<e;k Q9 v=Um;W&z=y4[v];X5=k;Yj[Vd=o+=z.o;Yp[Vd=r+=z.p;w.f0[k]=z.e-k;w.f4[k]=k-z.l;w.qo[k]=w.zm[v];}}S b3=Hq;Hq+=q5;if(b3||Hq J q4=b3?Jp[a]:0;Uc<e;k+=8){VS u,v,c;Zw&u,w.f0+k,16);Zw&v,w.f4+k,16);Zw&c,w.qo+k,16);u=u>v?u:v;u=u>0?u:(VS){};u*=c;VI d=Ys(u,VI);Zw w.qO+k,&d,Jz;}Uc<e Wg Jp[Vd=q4+=w.qO[k]X Hq L!b3)fill(Jp+1,Jp+a+1,0)X!b3)fill(Jp+e+1,Jp+N+1,q4);X1 q5)Yd=e+1;k<=Xx)Jp[k]+=q5;Qh Vb)s.u9(Vb-1);s.u9(Vb+y-1);s.u9(X4);Uq);}Zx v4{S ym
Q[16],qj=0;Yg x6=Zo Zy xt(){W7 fill_n(ym[u],16,-1)P Z4 Qi;t<Xq;t Q9 v=Va[t]X v>=0)ym[v][t]=u;}}Zx n0{S i,j,k;}R gv(Yc,S g,n0*hj,S c5 L!x6||Xq<4)U 0;Yr u=F[g-1],v=F[g]R m=0,l=0,r=0,vb[4],kq[4],t=qj;W n5=Vt,Jm L i<j?(k<i||k>j):(k>j&&k<i))hj[m++]={i,j,k};}X++qj>=Xq)qj=0;W ji=Vt,S t J a=We,b=F[j]R h=i-1,k=j+1;h=V 0,i-zh[a]),k=I N,j+zd[b]);n5(i,j,k);n5(i,j,h);};constexpr S w2=2;Z z=0;z<Xq;z++){t=(t+1==Xq?0:t+1)R a=ym[v][t],b=Va[t]X a==u||b==v Ui i=a==-1?-1:Yk[a]+1,j=b==-1?-1:Yk[b]X i==-1&&j==-1)O Yg p=l<w2&&a!=-1&&i!=g+1,q=r<w2&&b!=-1&&j+1!=g;Z x=0;x<l;x++)if(vb[x]==a)p=Zo Z x=0;x<r;x++)if(kq[x]==b)q=Zo if((p||q)&&a!=-1&&b!=-1&&i!=g+1&&j+1!=g)n5(g,j,i)X p){vb[l++]=a;ji(i,g,t)T q){kq[r++]=b;ji(g,j,t)T l>=w2&&r>=w2)Yv}U m;}}z2;Zx Tide{S at=2048,gw[32768]R xt(ll c,ll g,ll e)C{Zn t=c*0x9e3779b97f4a7c15ULL+g*0x8790f6a1bc12b059ULL+e*0xd6e8feb86659fd93ULL;U t>>49;}Yg m8(Ya,Y j4)Ja at-gw[xt(Ux+V9,s.Gi+m.pl,s.Ei+Q0)]<=32 Ww ja(Yc){gw[xt(Ux,s.Gi,s.Ei)]=++at;}}vw;Xg vj[24][3],b9[24][3];Zx hl{Y zj=0,yo=0,j5,ki,j6,z7=0,rr[Hn,bb[Hn;E rf[Hn,bf[Hn;Zy x4(){zj=0 Ww js(Yc,Y qz){j5=Xr;ki=Uu H jb Q;X3(pw,N,rr);X3(vu,N,bb);rr[N]=bb[N]=-1e9;Z7<V8;k++Uk=Xl,v=F[Vd;D e=Vk[u];jb[k]=pw[u]+vu[v]-(e&Yw*j5+(e X0 Qw x=V8-V 1,N/Jz;X6(jb,jb+x,jb+V8)H h=jb[x]+.035*ki X!z7)z7=h;Yq z7+=.22*(h-z7);yo=V.03*ki,z7);zj=.855;zj*=Xu.958-qz,0.,.16)*6.25;j6=.70*ki;Z u=0;u<=N;u++)rf[u]=E(rr[u]-yo),bf[u]=E(bb[u]);}Z1 E c6(S u,S v,Zj e)C{Y z=rr[u]+bb[v]-(e&Yw*j5+(e X0;U E(zj*Xu z-yo,0.,j6));}Z1 Y wf(S x,S y,S z,S A,S qP,S qM,Zj e,Zj f,Zj g,Zj h,Zj i,Zj j)Ja c6(x,qP,e)+c6(y,qM,f)+c6(z,A,g)-c6(x,A,h)-c6(y,qP,i)-c6(z,qM,j);}Z1 Y ji(Ya)C{if(!zj||Vz)U 0.;Yf=X4;S x=a?Hp-Km,y=F[b-1],z=Kf],A=Hp],qP=F[b],qM=c+1<N?Kf+Km;U wf(x,y,z,A,qP,qM,qd[x][qP],qd[y][qM],qd[z][A],Vk[x],Vk[y],Vk[z]);}}zu;Zx db{Zx Way{X7 a,b;S f7;Ho hn{Way fp[2];};hn ho Q8;Zx wg{X7 i,j,x,y;};wg ja(Ya,S g J l=Vb,c=Vx,h=Ul;S zi=g==l?h:g==c?l:c,gx=g==l?c:g==c?h:l;S a=F[g-1],b=F[g],x=Xo(zi-1),y=Xo(gx)U3{(X7)a,(X7)b,(X7)x,(X7)y}Ww wh(wg u L xe)Uj(u.i,u.j),Uj(u.x,u.y)Kb&h=ho[u.i][u.j]R n=2;Jm=0;Vj k<n-1&&(h.fp[k].a!=u.x||h.fp[k].b!=u.y))k++Zh;k;k--)h.fp[k]=h.fp[k-1];h.fp[0]={u.x,u.y,vw.at}Qw f8(Yc,S g,v4::n0*c5,S tc J a=F[g-1],b=F[g]Kb&h=xe?ho[b][a]:ho[a][b]R n=2;Z v=0;v<n;v++Kg q=h.fp[v]X!q.f7)Yv S x=q.a,y=q.b;if(xe)Uj(x,y)R i=x<0?0:Yk[x]+1,j=y<0?N:Yk[y]X i==g||j==g)O W ji=Y8 p,S q,Jm L p==q||p==q+1||p<1||q>=N||k<0||k>N||tc>=60)U;if(p<q?(p<k&&k<q):(k<=q||k>=p))U;if(k==q||k==p)U;c5[tc++]={p,q,k};}X j<N)ji(g,j,i);X1 i>0)ji(i,g,j);}U tc;}}kl;Zx Memo{Zx Cell{D xw;S f7;E j7;}gy[65536];D hp(Ya){D x=F[Vb]*509+F[Vx],y=F[X4]*509+F[Vx-1];D z=(Xo(Vb-1)+1)*509+Xo(Ul)+1;U x*0x9137bc35u+y*0x9e3779b9u+z*0xa92d143du;}}gz;Xg ju;Wl ku;Kd g0=5;Wl z3(Hx Qz,Y j7,X9,S q9 L q9==q6)ku=false,ju=8;D xt=gz.hp(Xp;W&m9=gz.gy[xt Qa];E n6=j7;if(m9.f7&&m9.xw==xt&&vw.at-m9.f7<1024&&j7<=m9.j7+.024*z6)Wm vb=J4;m6[q9]={Ux,s.Gi,s.Ei}Kb no=[]Vl{M}R v=Ju,m,vb,no)X v==w.qy)M uv(s,w,m,v);j7-=v*qa;S n7[3]={Vb,Vb+Ul-Vx,Ul}R g=-1;Y g1=1e5;W wi=Y8 k L k<=0||k>=N)U;S x=F[k-1],y=Xl;Zj e=Vk[x]H z=(e&Yw*Xr-Hl*((e Vp*.001)-pw[x]-vu[y]X z<g1)g=k,g1=z;}P t=0;t<3;t Q9 k=n7[t];wi(k);vj[q9][t]=Xo(k-1);b9[q9][t]=Xo(k);}Yd=q9+1;k<=q6 Wg Ql<3;j Q9 x=vj[k][j]X x>=0&&Xo(Yk[x]+1)==b9[k][j])wi(Yk[x]+1)T g>0 Uk=F[g-1],v=F[g]R j6=I K6,m7)R n=I nu,nr[v])H qk=q9?-zz:0.,yp=Wv
j8=q9?-zz-m4*z6:0.;Y wj=q9?m5*z6:0.;qw uw,vk;S g3=N,g4=N J1 p5=q9&&!ku;Y Xw=qk,kj=0.;S ux=j6+n;S ta=ux?b8:0;v4::n0 jd[64]R tc=z2.gv(s,g,jd,g0);tc=kl.f8(s,g,jd,tc);Yt)Xg ci[136],cj[136],ck[136]R ns=0;Yr*qK=F.Vh,*qJ=Yk.Vh;C ry*TO=Yj,*TP=Yp;Z t=tc;t--;Kg&o=jd[t]X o.i==o.j||o.i==o.j+1)O ci[ns]=o.i;cj[ns]=o.j;ck[ns++]=o.k T ta J pi[12],pj[12],k0[12],k1[12],l0[12],h1[12],use[12]P z0=0;z0<ux;z0 Q9 z=j6==n?(z0>>1)+((z0&1)?j6:0):z0,i=g,j=g;if(z<j6)j=qJ[ps[u*24+z]Xz];Yq i=qJ[yl[v][z-j6]]+1 J1 in=i>j;Yr a=in?j:i,b=in?i:j;pi[z0]=i;pj[z0]=j;use[z0]=2*U4 i!=j)&(i!=j+1));k0[z0]=in?b:a;l0[z0]=in?a+1:0;k1[z0]=in?a:b;h1[z0]=in?b-1:N;}Qi,z=0,kg=1;t<ta;t+=2){ci[ns]=ci[ns+1]=pi[z];cj[ns]=cj[ns+1]=pj[z];ck[ns]=V l0[z],k0[z]-kg);ck[ns+1]=I h1[z],k1[z]+kg);ns+=use[z]X++z==ux)z=0,++kg;}}Z t=ns;t&7;t++)ci[t]=ck[t]=1,cj[t]=2;Wn qQ=W3{}+524287;Xh sf=Xr,cf=Ki,pf=qa,sc=.72*z6,sl=zu.j5,li=zu.j6,st=zu.zj,rm=j7;Yr*lk=(Yr*)Vk,*jn=(Yr*)qd;W f9=[](VI x)AL{U Ys(x,VF);}Kb tb=[Ky,q-(q>0?W3{}+1:W3{}))U3 q==0?W3{}+N:x;}Kb yq=[Ky,q+(q==N))U3 q==N?W3{}+N:x;}Kb w3=[&](VI x,VI y,VI e)AL{VF z=(VF)qv(zu.rf,x)+(VF)qv(zu.bf,y)-f9(e&qQ)*sl+f9(W3((VU)e Vp)*2e-6f;z=z>0?z:(VF){}U3 z<li?z:(VF){}+li;};Yt)B E wk[136];B D Wu z8[17];{Xh g1=E(j8)-1e-6f;Qi;t<ns;t+=8){Wn qE=*(VI*)(ci+t),qI=*(VI*)(cj+t),K=*(VI*)(ck+t),rh=qE<qI?qE:qI,hq=qE+qI-rh,qG=rh<K?rh:K,qO=hq>K?hq:K,qM=qE+qI+K-qG-qO;VI ok=(K!=rh)&(K!=hq)&~((qG==Vb)&(qO==Ul)&(qM==n7[1])Q5!w.z9)ok&=(ba(w.f4,qG)+qO-qM<=8)&(ba(w.f0,qM)+qM-qG<=8);Wn x1=tb(qE),y1=yq(qE),x2=tb(qI),y2=yq(qI),x3=tb(K),y3=yq(K);Wn f1=qv(jn,x1*505+y2),f2=qv(jn,x2*505+y3),f3=qv(jn,x3*505+y1);Wn l1=qv(lk,x1),l2=qv(lk,x2),l3=qv(lk,x3);C VU A=(VU)(f1+f2+f3),qC=(VU)(l1+l2+l3);Wn po=qv(TO,qE),pp=qv(TP,qE);VF td=rm+f9(W3(A&(VU)qQ)-W3(qC&(VU)qQ))*sf-f9(W3(A Vp-W3(qC Vp)*2e-6f-(f9(qv(TO,K)-po)*f9(qv(TP,qI)-pp)-f9(qv(TP,K)-pp)*f9(qv(TO,qI)-po))*cf;if(Hq)td+=pf*f9(qv(Jp,qO)-qv(Jp,qG)Q5 st){ok&=td+sc>g1;td+=st*(w3(x1,y2,f1)+w3(x2,y3,f2)+w3(x3,y1,f3)-w3(x1,y1,l1)-w3(x2,y2,l2)-w3(x3,y3,l3));}*Ym(wk+t)=td;z8[t>>3]=te(ok&(td>g1));}}Qi;t<ns;t+=8){for(D f=z8[t>>3];f;f&=f-1 L wk[t+Ur(f)]<=E(j8)-1e-6f)O Yr q=t+Ur(f),i=ci[q],j=cj[q],k=ck[q],a=I K7,b=V K7,qG=I a,k),qO=V b,k),qM=a+b+k-qG-qO;Yr xi=i?qK[i-Km,yi=i<N?qK[i]:N,xj=j?qK[j-Km,yj=qK[j],xk=k?qK[k-Km,yk=k<N?qK[k]:N;C ll po=TO[i],pp=TP[i];qw h;h.a=qG;h.b=qM;h.c=qO-1;h.dC=(TO[k]-po)*(TP[j]-pp)-(TP[k]-pp)*(TO[j]-po);Zj e1=qd[xi][yj],e2=qd[xj][yk],e3=qd[xk][yi],A=e1+e2+e3,qC=Vk[xi]+Vk[xj]+Vk[xk];h.pl=S(A&Yw-S(qC&Yw;h.pn=S(A Vp-S(qC Vp H td=j7+h.pl*Xr-.000002*h.pn-h.dC*Ki;S d=w.zi(h)H dd=0;if(zu.zj L td+qa*d+.72*z6<=j8)O td+=dd=zu.wf(xi,xj,xk,yi,yj,yk,e1,e2,e3,Vk[xi],Vk[xj],Vk[xk])T td+qa*d<=j8 Ui p=Ju,h,d,Y8 z){U td<=qa*z+j8;}Q5 p==w.qy||td<=qa*p+j8 Us bc=j7+xo(s,h,1,qf)+dd;Y j4=bc-qa*p;if(j4<=j8)O array<ll,3>xw{Ux+h.dC,s.Gi+h.pl,s.Ei+h.pn}R ix=q9;Vj ix<=q6&&m6[ix]!=xw)ix++X ix<=q6 J2 j4>0 L vw.m8(s,h,j4)||!ql(s,h))O W df=kl.ja(s,h,g)X q9&&ju){--ju;if(z3(s,w,h,p*qa,W0(df);Ye}}kl.wh(df);uv(s,w,h,p);Ye}{W n9=Y8 x,S y,Zj e L x==N||y==N)U 0.;Y q=Wy U3 q-(e&Yw*Xr+Hl*((e Vp*.001);}H c5=V{n9(xi,yj,e1),n9(xj,yk,e2),n9(xk,yi,e3)});j4+=I wj,wc*c5)X j4<=(p5?Xw:qk)Ui x=qK[qG],y=qK[qO-1]X nv-f6[x][y]<vi)j4-=we*z6;if(j4<=(p5?Xw:qk)||!ql(s,h)J2 j4>qk L p5)vk=uw,Xw=qk,kj=yp;qk=j4;uw=h;yp=bc;g3=x;g4=y;}X1 h.a!=uw.a||h.b!=uw.b||h.c!=uw.c){vk=h;Xw=j4;kj=bc;}j8=V j8,(p5?Xw:qk)-wj);}Qh uw.b){db::wg fp=kl.ja(s,uw,g)X z3(s,w,uw,yp,W0(fp);Ye}f6[g3][g4]=nv;if(vk.b&&!ku
){ku=Hk;db::wg fp=kl.ja(s,vk,g)X z3(s,w,vk,kj,W0(fp);Ye}}}}qw cb;cb.a=Vb;cb.c=X4;cb.b=n7[1];cb.dC=-V9;cb.pl=-m.pl;cb.pn=-Q0;uv(s,w,cb,-v);m9={xt,vw.at,n6};M}Zx tf{S w4=0,n Q,zr Q;Zy js(Yc){++w4 Xb Uk=Xl,v=Xo(k+1)X n[u]&&zr[u]==v)n[u]++;Yq n[u]=1,zr[u]=v;}}Y zj Yz Ja n[a]&&zr[a]==b?Jo Y(n[a])/V w4,1)):0.;}}xq;Zx wl{using dh=Zn;Kd qQ=3841,qL=8192,K=12288,qI=4096;Zx Arc{X7 v,kh;Ho dj{S hr,qr;Y wk;Ho ht{dh xw;S tj;ll yr;dh ri;Ho Map{ht v5[qQ+1]R qm=Jn jg[qL]={};Xv W6[4][qI],qr[4][qQ+1];Zy x4(){qm=0;Uv(jg,0,Y2(jg));Uv(W6,0,Y2 W6)Qw qj(dh x){D g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Vj jg[g]&&v5[jg[g]].xw!=x)g=(g+1)&(qL-1)U3 g Qw ji(dh x,dh ri=0 J&i=jg[qj(x)]X!i){i=++qm;v5[i]={x,-1,0,ri}P b=0;b<4;b++Kg&w=W6[b][(ri>>(b*12))&(qI-1)];qr[b][i]=w;w=i;}}U i;}}tk[2];dj g5[2][K];Arc tl Q[K];Xv p[qQ]Q;dh xw Xk,w9[qQ],tag Q,tn[qQ]R n=Jn size=3840;Y q4=0.283,qr=q4;wl(){RNG r(93979)P z=0;z<512;z++){xw[z]=(Kh&~511ull)|z;if(z<505)tag[z]=Kh&~(dh(qI-1)<<((z&3)*12));}}Zy nk(Yc,Y qz L qz<qr||n>=size||n>=qQ-1)U;X3(F.Vh,N,p K5);qr+=(.985-q4)/size Ww uy(Z5,Y jh,S ys=0,Y qf=1.){X3(F.Vh,N,p[n])R r=n+1-ys Y3(w9,r,0)Y3(tn,r,0);Map*x=tk,*y=tk+1;dj*u=g5[0],*v=g5[1];x->x4();x->v5[x->ji(0)].tj=0;u[0]={N,-1,0}H j5=Wi;Y qk=Q2;S end=-1,hu=-1;Y zp=0;W w=[&]Yz{Zj h=qd[a][b]U3(h&Yw*j5-(h X0;}R by[qQ]Xb L!(k&3)&&Z0>jh)Yv y->x4()P j=0;j<r;j Q9 v=p[j+ys][k];w9[j]^=xw[v];tn[j]^=tag[v];by[j]=y->ji(w9[j],tn[j])Qw q=Jn b4=Xl,y7=k?F[k-Km;zp+=w(y7,b4)W2[k]*jc[b4]*qx*qf;Z h=1;h<=x->qm;h++){ht&xg=x->v5[h]X xg.tj<0)O Z b=0;b<4;b++)Z t=y->W6[b][(xg.ri>>(12*b))&(qI-1)];t;t=y->qr[b][t]){dh q5=xg.xw^y->v5[t].xw;S z=q5&511 X(z&3)!=b||z>=N||q5!=xw[z]||lo[z]>k||hi[z]<k Us bc=-1e30;S arg Yu i=xg.tj;i>=0;i=u[i].qr Wp f=u[i].wk+w(u[i].hr,z)X f>bc)bc=f,arg=i;}bc-=xg.yr*jc[z]*qx*qf;ht&to=y->v5[t];to.yr=xg.yr+qR[z]X q>=K)O tl[k][q]={(X7)z,(X7)arg};v[q]={z,to.tj,bc};to.tj=q;if(t==by[r-1]J zr=k+1<N?F[Vd:N;Y f=bc-zp+w(z,zr)-w(b4,zr)X f>qk)qk=f,end=k,hu=q;}++q;Qh!q)Yv Uj(Jb;Uj(x,y)T end<0)U;W p6=F;Yd=end;k>=0;k--Kg a=tl[k][hu];hu=a.kh;p6[k]=a.v T zl(p6)&&nb(p6)>s.qD()+Q2 L x0(p6)<=qP)s.x4(p6),U2 X1 qf<2.5&&Z0<jh)uy(s,jh,ys,qf==1.?1.5:2.5);}}};B wl ft;Zx Flow{Zn wm Q[8]={};Xv kh Q={},vc Q={}R wn=Wv uv=1.,hv=1.,uz=1.,u0=-1.;Zy p7(Yc,Y qs J hw=0,ji=0,g6=0 Xb Uk=Xl,v=k==V8?N:F[Vd;Zn&jg=wm[u][v/64],h=Jl(v&63);hw+=v!=kh[u];ji+=!(jg&h);jg|=h;g6+=I 12,abs(vc[u]-k));vc[u]=k;kh[u]=v T++wn==1)U;Y z=hw+.03*N;uv+=.2*Q7(hw)/N-uv);hv+=.2*(ji/z-hv)H tq=Xu g6/(9.*z)-(1.23-.46*qs),-.55,.55);uz=exp(0.5625*tq)H cd=hv;if(u0<0&&qs<jt&&qs>=.18&&cd<0.07){u0=qs;jt=qs;}}}vx;Zx ts{S yt=1,ce=12,g7=5;S g8=2048,um=5;Y w5=.35,q4=.28;Zx tt{ll q8;Y xw;S mg,j4,g9,q5;Ho hx{tt a[16]R n,cg;Zy c4(tt q J j=n++;Vj j&&a[j-1].xw<q.xw)a[j]=a[j-1],--j;a[j]=q;}Ho bd{qw m;S hy=0,q5=Wv zn=0,xw=0;};Xd ch(Y amp,D uk,S u,Kr amp*wb[((uk^D(u*509+v))*0x9e3779b9u)Qa];}Yg cl(Yc,C qb&w,S h,X9,Y xd,Y bg,D uk,bd&p6){hx x9[41],zw[41]R wo[2]={};X8 j5=Wi J1 dk=jw+s.G>=1.;Yr f=F[h-1],t=F[h];D z7=qd[f][t]P zb=0;zb<2;zb Q9 n=zb?N-h:h;W cm=zb?zw:x9;Z vl=0;vl<=I n-1,ce);vl Q9 i=zb?h+vl:h-vl;S u=zb?Vc:We X Ub(u,h-1+zb)>8||(!vl&&yt==2))O W&q=cm[wo[zb]];q.n=0;q.cg=u X!vl)q.c4({0,0,h,0,0,0});Yq Z jk=1;jk<=I n-vl,g7);jk Q9 c=zb?i+jk:i-jk;qw m;Vb=zb?h:c;Vx=i;X4=(zb?c:h)-1 X!ql(Xp)Yv S q5=Ju,m,J4,[]Vl{M}Q5 q5==w.qy Ui p=c?Kf-Km,d=c<N?Kf]:N;D vb=qd[p][d]+qd[We][Vc];D x8=zb?qd[p][t]+qd[We][d
]:qd[p][Vc]+qd[f][d]R g=S(x8&Yw-S(vb&Yw,r=S(x8 Vp-S(vb Vp;ll dm=(Yj[Ul]W2 Qj*(Yp[i]W8[Vb])-(Yp[Ul]W8 Qj*(Yj[i]W2[Vb]);q.c4({dm,g*j5-r*.000002-dm*Ki-q5*qa,c,g,r,q5})T q.n)++wo[zb];}}Qm<wo[0];a++)Z b=0;b<wo[1];b++Kg&x=x9[a]Kb&y=zw[b]R u=x.cg,v=y.cg X(u==f&&v==t)||(yt==3&&u!=f&&v!=t))O D e=qd[Vr R g=S(e&Yw-S(z7&Yw,r=S(e Vp-S(z7 Vp H tu=g*j5-r*.000002+xd;Y tv=ch(bg,uk,Jb H vm=Qy;Z8<x.n;U1{W&l=x.a[i]X dk&&l.xw+y.a[0].xw<vm)Yv Ql<y.n;j++Kg&z=y.a[j]X dk&&l.xw+z.xw<vm)Yv qw m;Vb=l.mg;X4=z.mg-1;Vx=U7+1;m.j=X5;m.pl=g+l.j4+z.j4;Q0=r+l.g9+z.g9;V9=l.q8+z.q8;S q5=l.q5+z.q5;Y d=Wa,qf)-qa*q5;if(d+xd<=0 Us q0=d+xd+tv;if(q0>p6.xw)p6={m,h,q5,d,q0},vm=Qy;}}}U p6.hy!=0;}Xf dn(Hx bd&p6 Kg&m=p6.m;S h=p6.hy;W b=F.Zz X Vx<h)rotate(b+Vb,b+Vx,b+h)X m.j>h)rotate(b+h,b+m.j,b+Ul);J5 Uq);w.js(s,m,p6.q5);}Yg ea(Uo J h=1+Xe(V8)X xf&&Xe(8)<um)h=I V8,Yk[Qx]+1);bd a;D uk=Kh X!cl(s,w,h,Ut,vf[uk&4095]/zo,w5/zo,uk,a))M dn(s,w,a)X!Hq)U2 Ye}};Xf jp(Yc){Qm<N;++a){y8[a]=-1e9;Z c:za[a])y8[a]=V y8[a],sv(a,c)Vg(a,c)-k5*vu[c]);}}Xf cn(Z5,qb&w,D qe){xe=!xe;Uj(qR,jc);Uj(km,xv);Uj(kw,ko);reverse(ud.Zz,ud.Qc);Xa J l=lo[i];lo[i]=V8-hi[i];hi[i]=V8-l;y4[i]={S(qR Qj,Jf};Uj(pw[i],vu Qj;xc[i]Yu j=0;j<i;j++){Uj(SR[i*N+j],SR[j*N+i]);Uj(jo[Vs,jo[j]Qj;Uj(bw[Vs,bw[j]Qj;Uj(qo[Vs,qo[j]Qj;Uj(f6[Vs,f6[j]Qj;}}Qi;t<Xq;t Q9 a Q Y3(a,N,-1)P Z4{S v=Va[t]X v>=0)a[v]=u;}W7 Va[t]=a[u];}qg.v1()Kb eb=[&](qc&x){reverse(x.p.Zz,x.p.Qc);x.Wd;};Uj(zd,zh)X xq.w4){tf mj{};mj.w4=xq.w4 Y3(mj.zr,N,-1 Vv a Q9 b=xq.zr[a]X b>=0)mj.zr[b]=a,mj.n[b]=xq.n[a];}xq=mj T vx.wn J vb Q Y3(vb,N,N Vv a++){vb[vx.kh[a]]=a;vx.vc[a]=V8-vx.vc[a];}X3(vb,N,vx.kh Vv a++){vx.wm[a][N/64]&=~(Jl(N%64))P b=0;b<a;b++Kg&x=vx.wm[a][b/64]Kb&y=vx.wm[b][a/64]X((x>>(b%64))^(y>>(a%64)))&1)x^=Jl(b%64),y^=Jl(a%64);}}}eb(s);eb(xp);w.x4(s)Xb)Jp[Vd=Jp[k]+w.qO[k];Z8<ft.n;U1 reverse(ft.p[i],ft.p[i]+N)R dq Q,ds Q;W7{S a=Qg,b=Wf P v:km[u])a=V a,X5+1)P U8)b=I b,X5-1);dq[u]=a;ds[u]=b;}X8 wf=.47,dis=.65,q8=.72;W7 Z Vm v++)if(qo[Vr>-100. J i=U7,j=X5;W wp=Y8 a,Jm,S d J q3=k-(d<k)H ye=Y((Yj[k]W2[d])*jc[a]-(Yp[k]W8[d])*qR[a])*qx;S kg=V 0,V dq[a]-q3,q3-ds[a]))U3 q8*Xu ye,-.4*z6,2.*z6)+dis*z6*Jo.24*kg);}H hd=I wp(u,j,i),wp(v,i+1,j));qo[Vr=sv(Jb*s.qn-Hl*rv(Jb-.075*bw[Vr-wf*(hd+z6*.55*abs(i-j)/N);}jz(H8);s.Wd;xp.Wd;jp(s);k7(s);}Kd v6=32,wq=5;Y9 Y w6=.29,tw=1.3;Wl hz(Uo Uk=Xe(N)X xf&&Xe(3)Jk)u=Qx R Hg(Xe(3)Jk&&nr[u]){v=u;u=Wb,5))]Qw b=U7+1,c=X5 X b+2>c)Wm l=I b,1+Xe(wq)),q=I N-c,1+Xe(wq)Q5 Xe(2))l=zh[u]X Xe(2))q=zd[v]R a=b-l,d=c+q;if(a<0||d>N)Wm fn=V{b+1,Qg-4,Wc-5}),fo=I{c-1,Wf+6,U6+5}Q5 fo<fn)M ll qG=Wr,qB=Yj[d]W2[c],qK=Ws,qJ=Yp[d]W8[c]R Ve[d-1],i=a?Hp-Km,j=d==N?N:F[d],f=F[b],t=Kf-1];D ji=qd[i][f]+qd[t][j]+qd[Vr;D sub=Vk[i]+Vk[u]+Vk[t]+Vk[y]H uq=tw/zo;Y qk=0;ts::bd p6;Z h=fn;h<=fo;h Q9 k=F[h-1],z=F[h];D A=ji+qd[k][x]+qd[y][z],B0=sub+Vk[k];qw m;Jt=b;m.j=c;X4=d-1;m.pl=S(A&Yw-S(B0&Yw;Q0=S(A Vp-S(B0 Vp;V9=(Yj[h]W2[b])*qK-(Yp[h]W8[b])*qG+(Yp[c]W8[h])*qB-(Yj[c]W2[h])*qJ;Y kj=vf[Kh&4095]*uq;Y rj=m.pl*Wi-Q0*2.e-6-V9*Ki+kj;if(rj+qa*J4<=qk)O qw p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;W no=[]Vl{M}R x9=Ju,p,w.zi(p),no)X x9==w.qy Ui zw=Ju,p2,w.zi(p2),no)X zw==w.qy Us q5=Wa,qf)+kj-qa*(x9+zw)X q5<=qk||!ql(s,p)||!ql(s,p2))O qk=q5;p6={m,h,x9+zw,q5,q5}T!p6.hy)M ts::dn(s,w,p6)X!Hq)U2 Ye}Zx Drift{X7 h0[32]Q;S at=Wv tx=-1;Y p7(Yc,S n,Y bh,S jx,Y vn,Y jm J v7=0,xt=at++%n;Xa Uk=Vc,v=Xo(i+1);v7+=h0[xt][u
]!=v;h0[xt][u]=v T at<=n)U 1.;Y v8=(v7+.05*N)/(jx+.05*N)H b4=(N*(1.-exp(-vn*8192*n*.46/N))+.05*N)/(bh+.05*N)H rel=Xu v8/b4,.35,2.5)X tx<0)tx=rel;tx+=.17*(rel-tx)U3 pow(tx,jm);}}ty;Zx Purse{Y c Q,p Q,ec Q,bb Q;Zy x8(){X3(pw,N,ec);X3(vu,N,bb);X3(pw,N,c);X3(vu,N,p)Ww tz(){X3(ec,N,pw);X3(bb,N,vu)Ww cp(Yc Wp xx=.05;Y us=.92;Y kn=.1;Z i=1;i<N;i++Uk=We,v=Vc;D q=qd[Vr H cq=(q&Yw*Xr-(q X0;Y c7=cq-c[u]-p[v]H d=xx*Xu c7,-z6,z6)H r=.5;c[u]+=r*d+kn*xx*(ec[u]-c[u]);p[v]+=(1.-r)*d+kn*xx*(bb[v]-p[v])J0 y=0;Xa){pw[i]=ec[i]+us*(c[i]-ec Qj+y*.5;vu[i]=bb[i]+us*(p[i]-bb Qj+y*.5;}}}vo;Zx h2{Y vp=-0.9926;Yg cr(Ya,Y rj,Y xd,Y qz,Xy yu,Yg h3,C qb&w,Y qa L rj+xd<yu-1.78*z6)M W jb=Kz=qd[x][y]K0)/z6;};Yf=Ul;Y d0=jb(a-1,b),d1=jb(b-1,c),d2=jb(c-1,a)H h=V{d0,d1,d2}),g=d0+d1+d2-h-I{d0,d1,d2})H q=(rj+xd)/z6;Y xw=(0.37025)*(1.)+(0.1487)*(qz)+(1.2146)*(1./(zo*z6))+(0.09235)*(Jo xd/z6))+(0.4611)*(I 2.,q))+(0.2091)*(h)+(-0.895)*(g)+(-0.2493)*(Xu V9*Ki/z6,-1.,1.))+(-0.46725)*Q7(qz>=jt))Kb w1=Kz=Vk[x]K0)/z6;}H p0=w1(a-1,a),p1=w1(b-1,b),p2=w1(c-1,c);xw+=(1.4348)*(V{p0,p1,p2}));xw-=(0.273175)+.9926;Yg t1=xw>=vp;vp=Xu vp+.0022*(t1-(.72*(.45+qz))*h3),-6.,2.)U3 t1;}}bi;Zx rn{Kd jj=8;S at Q,yv=0,n=0,vj Q;qc w0;qb bj;Zy jv(S u L u>=0&&at[u]!=yv)at[u]=yv,vj K5=u Ww ct(Ua&r){++yv;n=0;jv(xf&&!(jj&Jz?Qx:Xe(N))R ux=I N,jj&1?8:jj&2?55:20)X jj&4 J l=Xu Yk[vj[0]]-Xe(ux),0,N-ux)P j=l;j<l+ux;j++)jv(F[j])U3;}Qi;n<ux&&t<n;t++Uk=vj[t],a=U7,v=Xo(a+1)X jj&8){jv(v);jv(Xo(a-1));}Ql<3;j++L K6 J y=ps[24*u+Xe(I 6,K6))]Xz;jv(Xo(Yk[y]-1))T v>=0&&nr[v])jv(Wb,6))])T Xq J y=Va[Xe(Xq)]X y>=0)jv(Xo(Yk[y]-1));}}}Yg j2(Ua&r,Qz Uk=vj[Xe(n)],i=U7+1,j;if(i<N&&nr[Vc]&&Xe(2)J v=Vc;j=i;i=Yk[Wb,7))]]+1 U5{S Hg(Xq&&Xe(6)Jk)v=Va[Xe(Xq)U9 j=X5 T i==j||i==j+1)M Yg zb=Xe(2)R jk=Xe(2)?1:Xe(2)?1+Xe(5):zb?zd[F[j]]:zh[We]X i<j){Vb=zb?i:V 0,i-jk);Vx=zb?j:i;X4=(zb?I j+jk,N):j)-1 U5{Vb=j;Vx=zb?I i-1,j+jk):V j+1,i-jk);X4=i-1 T Vx==Vb||Vx>X4)M z4(Xp;Ye}S f5(Uo,Y qt){ct(s,r)R t2=jj&16?256:jj&64?4096:1024;S wr=0,p8=0;w0=s;bj=w;W jo=[&](){U s.qD()-qa*Hq-(qf-1.)*Ux*qx;}H Q3=jo()H vb=zz;Z7<t2;++k L!(k&255)&&Z0>qt)Yv Y t=(jj&128?.95:jj&256?2.85:1.78)/zo;t*=V.12,1.-Y(k)/t2);qw m X!j2(s,r,m)Ui zi=J4 H xh=Wa,qf)H j7=xh+vf[Kh&4095]*t X!(jj&512))j7+=zu.ji(Xp X j7+zi*qa<=-(jj&1024?.6:.28)*z6||!ql(Xp Ui d=Ju,m,zi,[]Vl{M}Q5 d==w.qy J2 j7>d*qa L vw.m8(s,m,j7-qa*d))O uv(s,w,m,d)U5{zz=t*vh;q6=vg X!z3(s,w,m,j7,Ut,q6))O}++wr;Hw X!Hq)qp(s)H q=jo(Q5 q>Q3){w0=s;bj=w;p8=wr;Q3=q;Qh!(jj&2048)||!wr){s=w0;w=bj U5 p8=wr;zz=vb;if(p8){Hw;}U!!p8;}}j9;Xd t3=.5;Xf cu(Z5,RNG&zg,Y qt,Y w5=Uf,Y mu0=Hj L w5>.5&&N>=50)jr(Uf/V Uf,jw+s.G));vo.x8();zu.x4()H vq=.12;X8 ed=0.11,t4=1,t5=0.982,CH=0.059,h4=.058;Yr yt=1,kk=4,um=6;X8 cv=1.82,w7=.35,h5=0.747;gp=2;gq=.6;Y qq=1./pk;je=29000/(qq*100+Hl);Ud){xc[i]Yu Z3++j)jo[Vs=S(je*(qq*sv(K7-Hl*rv(K7));}je*=qx;X8 ee=0.874,m0=1.4,rho=.27,cw=.05;Y tx=-1;S u1 Q;Xa)u1[Vc]=Xo(i+1)R t6=8;Yr ef=256;b5=1.18;v3=1;gu=7;b6=5;if(N>=50)for(Y&d:wb Wp u=(Vo(1048576)+.5)/1048576.;d=-log(-log(u));}wc=.82;m4=.34;m5=.7;z6=Uu;vg=12;vh=1.63;b8=30;m7=5;jt=.039;X8 cx=0.76,eg=1,bk=1.5;Yr ml=8;we=.30;vi=3;X8 eh=2.52;nu=m7;if(nu&&N>=50)zt()H qs=0;X8 h6=eh*1.875,dw=.018;Yr ei=7;uu=4;p4=6;my=4;mz=he;Z8<4096;U1 vf[i]=-log((i+.5)/4096.);gf=13;py=4;mv=2;he=6;mw=6;gg=1.5;y7=.06;gi=.05 J1 t7=N>=20,q1=w5>0.5;if(q1){Xq=qg.qj=0 Y3(zd,N,1)Y3(zh,N,1)J0 zk=0.001+38.0*I
0.01,s.qn)H T0=t7?zk*(q1?0.38:0.135):w5*k8(s,zg,1)H h7=t7?zk*0.055:T0*1e-4;Y zo=Uf/T0,h8=Hj;long zr=Wv q4=Z0 X w5>.5)q4-=t3/(1-t3)*(qt-q4)H cy=Uf/V 1e-9,qt-q4);U2 long zq=0,q7=0;qb xz;qc ej;Y t8=Yl;S ek=0 Zh C W&jg:xv)ek+=S(jg Y7);C D qe=N<50?0u:(4*ek<N?6:13);Yr fq=15-yt;if(qe)mt(qe),s.Wd;F.reserve(N+16);Yg ka=Qd&&Ux<=qP;if(ka){fill_n(xz.zm,N,4);xz.x4(s);xz.z9=Hk;W7 if(Qg||Wf!=V8)xz.z9=Zo}Y p9=Uf;S zv=0;X8 em=(Qd)?j3(s):Hj;Y qa=Hj,qf=Uf;W kb=[&](){ka=Zo if(!Wq)U;W p=ph(F)X zl(p)&&x0(p)<=qP)s.x4(p);Yq s=xp;Wq=0;U2}R ua=0,h9=0,en=Wv v9=.625;Y wt=.385;constexpr Y sa=.92,t9=1.1,fa=.28;constexpr S bl=15;RNG yw(zg.s^0xd6b88aa9476ULL);B ts bn;RNG fb(zg.s^0xabb195c18ULL)Zh;;q7++L(q7&255)Jk Wp t=Z0;nv=1+vi+S(q7>>10)Ji*cy;qs=qz;vg=qz<.44?12:12;t6=qz<.42?10:11;mv=3+(qz<.45?-1:1)*1;if(ka&&qz>=wt&&qz<.956&&!(q7&16383)){wt+=.25;vq=qz;vo.tz();cn(s,xz,qe);z2.xt();vo.x8();t8=-1e20;W fc=[](W jg J kh Q Y3(kh,N,-1);Xa)if(jg[i]>=0)kh[jg[i]]=i;X3(kh,N,jg);};fc(u1);Z7<I bl,ty.at)Wg fc(ty.h0[k])T ka&&qz>=vq){vq=qz+.052;if(qz>=.12&&qz<.959)zu.js(s,qz);Yq zu.zj=0. T ka&&j9.jj&&qz>(j9.jj&4096?.58:.12)&&qz<.958&&!(q7&(j9.jj&8192?4095:j9.jj&16384?32767:16383))){zq+=j9.f5(s,xz,yw,zo,Ut,qt)T ka&&qz>=w6&&!(q7&(v6-1)))Ql<V 1,256/v6);j++)zq+=hz(s,xz,zg,zo,Ut)X ka&&bn.yt&&qz>=bn.q4&&qz<.982&&!(q7&(bn.g8-1))&&bn.ea(s,xz,fb,zo,Ut))++zq;if(Qd&&qz>=.08+xq.w4*.15)xq.js(s)X Qd&&!(q7&16383))vx.p7(s,qz)X Qd L!ft.n&&qz>=ft.qr){vo.tz();jr(s.qn);jz(H8);vo.x8();}ft.nk(s,qz)T Qd&&qz>=v9&&qz<.975&&!W4){v9+=.085;qc b=xp;Y f=k9;ft.uy(b,qt,V 0,ft.n-960)Q5 k9>f+Q2&&k9-s.qD()+qa*Wq>(qf-1)*(xp.q8-Ux)*qx){s=xp;s.Wd X ka){Wq=0;xz.x4(s);}Qh N>=20&&(q7&16383)Jk L!q7||(q7&Xn==0)jp(s);k7(s)T qe L qz>=.03 L!(q7&4095))vo.cp(s)T K8)kf(s,zg)X q1&&(q7&4095)Jk Wp f=s.qD()-qa*Wq;if(f>t8){ej=s;t8=f T(q7&(z2.x6?32767:Xn)Jk L z2.x6&&Xq==16 L!(ua%8))qg.qj=12+en++%4;X1!(ua%2))qg.qj=6+h9++%6;Yq qg.qj=ua/2%6;}ua++;qg.nk(ej,t8);z2.xt();t8=Yl;Qh(q7&511)Jk Uk=U4 q7>>8)%N);mp(s,u);mp(s,(u+1)%N);ut(s,u);ut(s,(u+1)%N);ms(u,qe);ms((u+1)%N,qe)T q1)qf=Uf+w7*em*V Hj,Uf-qz/h5);X1 mu0>Hj)qf=Uf+mu0*V Hj,Uf-1.2*qz)T ka Wp u=qz/t5;if(u>=Uf)kb();Yq{if(q7&&!Wq)++zv;if(q7&&K8){p9=Xu p9*exp(.10*(CH*.18-zv/32.0)),.04,4.0);zv=0 X!xz.z9&&(q7 Xz)Jk)xz.nn(s);}qa=zk*.075*.25*p9*pow(2.0/.075,u*u);Qh t7&&q7&&K8 Wp sb=(zq-zr)/8192.0;Y eo=qe&&q1?h4:0.01;Y vn=cv*(qe?1.2:Uf)*(q1?0.019:0.003)*pow(eo,qz*(1+ed*(1-qz))*t4)R ub=0;Xa J&h=u1[Vc],v=Xo(i+1);ub+=h!=v;h=v J0 bh=N*(1-exp(-m0*vn*8192/N))H v8=ub/(bh+.02)X Qd){v8*=vx.uz;if(qz>=fa)v8*=t9*ty.p7(s,bl,bh,ub,vn,sa)T tx<0)tx=v8;tx+=(v8-tx)*rho;Y xx=Xu-cw*log(.025+ee*tx+(1-ee)*sb/(vn+1e-6)),-.06,.06);h8=Xu h8+xx,-1.8,Uf);zr=zq;}zo=Uf/(T0*pow(h7/T0,qz)*exp(h8));}zz=vh/zo;qw m;Y zp=-1;if(qe&&q7%ef==0 L!m3(Wh,zo,qf,ka?qa:0,zp))O}X1 qe&&(zg.s>>60)<(D)yt L!((zg.s&7)?gs(Wh,kk,um):r8(Wh,kk,um)))O}X1 qe&&U4 zg.s>>60))<yt+fq L Vl(zg.s>>48&15)<t6 L!fan(Wh,zo,Ut*I 10,Wq),zp))O}X1!gn(Wh))O}X1!j2(Wh,qe)Us d=Wa,qf)X ka){d+=zu.ji(Xp R vb=xz.zi(m)H xd=Jj;W fd=[&]Q7 yu L Vz||qs<dw)U;Y u2=xd*(eh+qs*qs*h6)X qs>=jt+.01&&d+u2<=yu&&U4 zg.s>>34)&15)<ml L d+u2+bk*z6<=yu&&d+xd+1.78*z6<=yu)U;W jb=Y8 a,S b L a<0||b>=N)U 0.;S Ve[b];Zj e=qd[x][y]U3 Wy-(e&Yw*Xr+(e X0;}H c5=V{jb(Vb-1,Vx),jb(X4,Vb),jb(Vx-1,Ul)});u2=eg*u2+cx*c5 T bi.cr(s,m,d,xd,qs,zo,qf,yu,d+u2>yu,xz,qa)&&ql(Xp){q6=qs>=jt?vg:0;if(z3(s,xz,m,d+xd,Ut,q6)){Hw;++zq X!Wq)U2}}}X d
+xd+qa*vb<=0){fd(0);O}W x7=Y8 x){U d+xd<=qa*x;}R q5=xz.xh(s,m,vb,x7)X q5==qb::qy||x7(q5)L!Vz&&qs>=dw J z0=F[Vb],z1=F[Vx]R pay=xz.z9?0:xz.qo[Vb]*xz.qu(z0,Vb+Ul-Vx)+xz.qo[Vx]*xz.qu(z1,Vb);fd(qa*(pay-vb));}O}if(vw.m8(s,m,d+xd-qa*q5)J2!(Vz==2?un(Xp:Vz?x5(Xp:ql(Xp)L!Vz&&S(zg.s>>50&15)<ei&&hf(s,m,xz,xd,Ut,zg)){zq++X!Wq)U2}O}if(!Vz){Yg ep=Zo if(qs>=jt&&qs<=.953&&d<qa*q5){q6=vg;ep=z3(s,xz,m,qa*q5,Ut,q6)T!ep)uv(s,xz,m,q5)U5{zy(Xp;xz.js(s,m,q5);}Hw U5{if(d<0&&d+(Jj)<=0 J2!xn(Xp)O zy(Xp;}zq++X!Wq&&(d>0||ka||qf!=Uf)&&Ux<=qP)U2}vo.tz();kb();U2 xf=0;}B uint16_t u3 Q8;Xg kc=0;Q6 dx(Jq b L a<0||b<0||a>=N||b>=N||!kc)U Hj;U I Uf,Y(u3[a][b])/kc);}LX Xf fe(Z5,Y qt){Yn>pd(N),u4(N);Yg kd=Hk;Vj kd&&Z0<qt){kd=Zo Qm<N&&Z0<qt;a++)Z jk=1;jk<=4;jk++)Z se=0;se<2;se++)Z d=1;d<N;d++){qw m;Vz=0;if(se==0){Jt=a+jk;X4=Vx+d-1 U5{Vx=a;X4=a+jk-1;Vb=a-d T Vb<0||X4>=N||Vx>X4)Yv z4(Xp X Wa)>Q2&&xn(Xp){zy(Xp;kd=Hk;Qh Z0>=qt)Yv Ud J fs=N,lp=-1;Z v:xv[Vc])fs=I fs,X5)P u:km[Vc])lp=V lp,U7);pd[i]=fs;u4[i]=lp;}Qm+2<N&&Z0<qt;++a J x=Hp],sg=I{V8,hi[x],pd[a]-1})P c=a+2;c<=sg;++c J y=Kf]X lo[y]>a||u4[c]>=a)O qw m{};Vz=1;Jt=-1;X4=c;v0(Xp X Wa)>Q2&&jy(Xp){zy(Xp;kd=Hk;Yv}}}}U2}Xf fu(qc&xl,Uw&vz){qc xm;xm.x4(vz);Yg ff=xl.q8>qP?xm.q8<xl.q8:xm.q8<=qP&&xm.qD()>xl.qD()+Q2;if(ff&&zl(vz)){xl=std::move(xm);qp(xl);}}HX AI VF si(Uy s){VF a[4];Z8<4;U1 a[i]=Yh(s[2*i],s[Jd{0,8,1,9,4,12,5,13})+Yh(s[2*i],s[Jd{2,10,3,11,6,14,7,15});Z8<2;U1 a[i]=Yh(a[2*i],a[Jd{0,1,8,9,4,5,12,13})+Yh(a[2*i],a[Jd{2,3,10,11,6,7,14,15})U3 Yh(a[0],a[1],VI{0,1,2,3,8,9,10,11})+Yh(a[0],a[1],VI{4,5,6,7,12,13,14,15});}AI Zy bo(E*o,Xh*t,Yr*ix,S n){Z8<n;i+=8)*Ym(o+i)=(VF)qv(t,*(Wn*)(ix+i));}AI VF sj(VF x){x=x>80.f?VF{}+80.f:x;x=x<-80.f?VF{}-80.f:x;VF t=x*1.44269504f;VI n=Ys(t+200.5f,VI)-200;VF r=(t-Ys(n,VF))*.693147181f;U(VF)((n+127)<<23)*(1+r*(1+r*(.5f+r*(.1666667f+r*(.0416667f+r*.0083333f)))));}AI VF sm(VF x){VI i=W3 x;VF m=(VF)((i&0x7fffff)|0x3f800000),t=(m-1)/(m+1),q=t*t;U Ys((i>>23)-127,VF)*.693147181f+2*t*(1+q*(.33333333f+q*(.2f+q*.142857f)));}AI E hs(VF s){U s[0]+s[1]+s[2]+s[3]+s[4]+s[5]+s[6]+s[7];}AI E hm(VF s){E x=s[0]P i=1;i<8;U1 x=V x,s[i])U3 x;}Zx xu{E er=50;Kd qH=511;Qe qS Xk Xk,qF Xk Xk,vr Xk,es Xk,el Xk,fv Xk,qQ[512*K3;E*al,*be,*g,*z7,*tm;Uz dy;S KS=0,K=0;Yt)S ra Xk,ca Xk H fg Q,et Q,xy=10,ki=1,zx Q,ro Q,qN[Hn,qJ[Hn,mu=1,cz=0,t0=Jn eu=0,qj Q,k0=-1;Yn>in[Hn,kq[Hn;Zx sn{S a,b;Uz f,h;};Zl<sn>pr;Uz ew,ex;S fh[Hn;Zy fi(Yr*p){qN[0]=0 Xb)qN[Vd=qN[k]+qR[Um];qJ[N]=0;Yd=N;k--;)qJ[k]=qJ[Vd+jc[Um]Ww bp(Y b){xy=b;Uv(qS,0,Y2 qS);Xh c=xy*.01,d=-Hl*xy/ki;Xa){Qe x Xk P j=0;j<512;j++)x[j]=-80;Z Zr x[j]=c*H3)-b;Z Z3 j+=8)*Ym(qS[i]+j)=sj(*Ym(x+j))P j=N;j<512;j++)qS[Vs=0;qS[i][i]=0;}Z8<512;U1 Ql<512;j++)qF[j][i]=qS[Vs;nh=0 Ww bq(Y qn Wp u=100*qn;Z Zr fg[j]*=ki/u;ki=u Ww q4(Y qn){ki=100*qn;Z7<=Xx)in[k]V5,kq[k]V5 Wo in[Qk].Z2 j),kq[Js+1].Z2 j);Yn>fr;K=0 Xb){V0)fr.Z2 Zt)P Un L fr.Xj)Zt=K++;Yq Zt=fr.back(),fr.pop_back();}}K=(K+7)/8*8;KS=K%256?K:K+8;Zm z=Zm(KS)*(N+1);dy.Xt 5*z+16,0);E*p=dy.Vh;p+=(-Qu)p/4)&7;al=p;be=al+z;g=be+z;z7=g+z;tm=z7+z;fh[0]Yu Zr fh[j+1]=fh[j]+(Js-Qk+8)/8*8;ew.Xt fh[N]+8,0);ex=ew;pr.clear(Vv a++)Z b:xv[a])if(hi[a]>=lo[b])pr.Z2{a,b,Uz((hi[a]-lo[a]+8)/8*8,1),Uz((hi[b]-lo[b]+8)/8*8,1)})Y3(fg,N,0.)Y3(zx,N,1.);k0=-1;}E at(Jm,S j)Ja al[k*KS+Ug*be[k*KS+Ug Ww ey(){X8 u=mu*qx/ki;Xd pt[508],pq[508];pt[0]=pq[0]=0 Xb)pt[Vd=pt[k]+qN[k],pq[Vd=pq[k]+qJ[Vd;fill(ex.Zz,ex.Qc,0.f)Kb ji=Y8 j,C Uz
&v){E*x=&ex[fh[j]]V3 Zq<v Y7;i J3 a;Zw&a,&v[i],Jz;a=sm(a);VF b;Zw&b,x+i,Jz;b+=a;Zw x+i,&b,Jz;}}Zh W&e:pr)ji(e.a,e.f),ji(e.b,e.h)Wo{S l=Qk,h=Js+1;ro[j]=u*(Jc*(pt[h]-pt[l])+qR[j]*(pq[h]-pq[l]))/(h-l);et[j]=fg[j];Xh*x=&ex[fh[j]];E*y=tm+Zt;Yd=l;k<h Wg y[k*KS]=x[k-l];}Qe a0 Xk,a1 Xk,a2 Xk Y3(a0,512,-1e30f)Y3(a1,512,0.f)Y3(a2,512,0.f);cz=0 Xb){V0)a0[Ug=-1e30f,a1[Ug=a2[Zt]Yu Un)if(Kn>1e-3)a0[Ug=xy*(ro[j]+fg[j]),a1[Ug=xy*u*Jc,a2[Ug=xy*u*qR[j]X k<=k0)O Xh t=qN[k],q=qJ[Vd;VF x=VF{}-1e30f,*b=Ym(z7+U0*m=Ym(tm+k*KS)Je w=(Ym a0)[i]-(Ym a1)[i]*t-(Ym a2)[i]*q+m[i];b[i]=w;x=w>x?w:x;}E c=hm(x);cz+=c Je y=b[i]-c;b[i]=sj(y<-er?VF{}-er:y);}}}Zy jg(S r){bo(qQ+r*KS,qF[ra[r]],ca,K)Ww rp(S c){Qe t Xk;bo(t,qS[ca[c]],ra,K)P Vu++)qQ[r*KS+c]=t[r]J0 c2(X8*l,Y*gr){++eu;Y z=cz;Yr n=K/8,s0=V k0,0)P Z3 j J3 x;Jv x[i]=j+i<N?E(xy*(l[j+i]-et[j+i])):0.f;*Ym(el+j)=sj(x);}Uv(es,0,Y2 es)Y3(ra,512,qH)Y3(ca,512,qH)Wo if(Qk<=s0&&Js>=s0)es[Ug=el[j],Kj=Kk=j;Z Vu++)jg(r);Yd=s0;k<Xx){VF*Hy*G=Ym(g+U0*b=Ym(z7+U0*e=Ym es,s{}X k>s0||k0<0 L k>s0)V7:in[k])es[Ug=el[j];Xm)G[i]=b[i]*e[i]T k==s0){Xm)s+=Ht=k0<0?G[i]:(Ym vr)[i]U5{V0)H1+Zt*KS,0,K*4)P Un)Kj=j,jg(Zt);Uy qK=Ym(al+(k-1)*KS)P Vu J3 v[8]={};Xh*m=qQ+r*KS;Xm,m J3 p=qK[i];v[0]+=*Ym m*p;v[1]+=V4+W5[2]+=V4+2*W5[3]+=V4+3*W5[4]+=V4+4*W5[5]+=V4+5*W5[6]+=V4+6*W5[7]+=V4+7*KS)*p;}s+=A[r/8]=si(v)*G[r/8];}V0)Ha)P Un)Kk=j,rp(Zt);}E t=hs(s);z+=log(t);t=1/t;Xm)Ht*=t;}Z c=0;c<K;c++)be[(V8)*KS+c]=ra[c]!=qH;Yd=V8;k>s0;k--){V7:in[k])Ha)P j:kq[k])Kk=j,rp(Zt);Qe ez Xk;VF*A=Ym(be+(k-1)*KS),*x=Ym(be+U0*G=Ym(g+U0*y=Ym ez,s{};Xm)y[i]=x[i]*G[i],Ht=VF{}P Vu J3 b=y[r/8]X hs(b)Jk)O VF c[8]P q=0;q<8;q++)c[q]=VF{}+b[q];Xh*m=qQ+r*KS;Xm,m+=8)Ht+=*Ym m*c[0]+V4+Ko[1]+V4+2*Ko[2]+V4+3*Ko[3]+V4+4*Ko[4]+V4+5*Ko[5]+V4+6*Ko[6]+V4+7*Ko[7];}Xm)s+=Ht;E t=1/hs(s);Xm)Ht*=t;V7:in[k])H1+Zt*KS,0,K*4)P j:kq[k])Kj=j,jg(Zt);}Uv(fv,0,Y2 fv)Wo gr[j]=Kn>1e-3?-Kn:0,z-=xy*(Kn>1e-3?Kn*l[j]:0);Yd=s0;k<=Xx L k>s0)V0)gr[j]+=fv[Ug,fv[Ug=0;if(k==N)Yv VF*Hy*b=Ym(be+U0*v=Ym fv,s{};Xm)s+=Ht*b[i];E t=1/hs(s);Xm)b[i]*=t;if(k>k0)Xm)v[i]+=Ht*b[i];}U z/xy;}Kd qL=12;Y sH[qL]Q,yH[qL]Q,rH[qL]R nh=Wv uy(S fj,Y so Wp gr Q,d Q,l2 Q,g2 Q,f=c2(fg,gr),c7=0;W e0=[&](X8*a,X8*b Wp s Yu Zr s+=a[j]*b[j]U3 s;}P it=0;;it++){c7 Yu Zr c7+=fabs(gr[j]Q5 c7<so||it>=fj)Yv Y aa[qL]R m=I nh,qL);X3(gr,N,d)P t=1;t<=m;t Q9 h=(nh-t)%qL;aa[h]=e0(sH[h],d)*rH[h]Wo d[j]-=aa[h]*yH[h][j]J0 c=.5/xy;if(m J h=(nh-1)%qL;c=1/(rH[h]*e0(yH[h],yH[h]));}Z Zr d[j]*=c;Z t=m;t;t--J h=(nh-t)%qL;Y b=e0(yH[h],d)*rH[h]Wo d[j]+=(aa[h]-b)*sH[h][j]J0 gd=e0(gr,d),mx Yu Zr mx=V mx,fabs(d[j])Q5 gd<=0 L!nh)Yv nh=0;O}Y st=Jo 10/xy/mx),f2=Jn tr=0 Zh;tr<8;tr++,st*=.35){Z Zr l2[j]=fg[j]-st*d[j];f2=c2(l2,g2)X f2<=f-1e-4*st*gd+1e-6*fabs(f))Yv}if(tr==8){c2(fg,gr)X!nh)Yv nh=0;O}S h=nh%qL;Z Zr sH[h][j]=l2[j]-fg[j],yH[h][j]=g2[j]-gr[j]H sy=e0(sH[h],yH[h]Q5 sy>Q2)rH[h]=1/sy,nh++;X3(l2,N,fg);X3(g2,N,gr);f=f2;}U c7 Ww fk(E kn){B E c[K3,d[K3 Wo{E*x=&ew[fh[j]];Xh*a=al+Zt,*b=be+Zt;Yd=Qk;k<=Js Wg x[k-Qk]=k>k0?a[k*KS]*b[k*KS]:0;}Hr&e:pr){Yr a=e.a,b=e.b;if(zx[b]<=1e-3)O Yr la=lo[a],lb=lo[b],ha=hi[a],hb=hi[b];Xh da=1-zx[a]X zx[a]<=1e-3){fill(e.h.Zz,e.h.Qc,1.f);O}E t=0,u=0,q=da,v=da;Xh*ma=&ew[fh[a]],*mb=&ew[fh[b]];Z7<=hb-lb Wg t+=c[k]=mb[k]/e.h[k];Z7<=ha-la Wg q+=d[k]=ma[k]/e.f[k];Xh ti=t>1e-9f?1/t:0,qi=q>1e-9f?1/q:0;Yd=V ha,hb);k>=la;k--L k<=ha){E&f=e.f[k-la];f+=((ti>0?V 1e-4f,u*ti):1.f)-f)*kn T k>=lb&&k<=hb)u+=c[k-lb];}Yd=I la,lb
);k<=hb;k++L k>=lb){E&f=e.h[k-lb];f+=((qi>0?V 1e-4f,v*qi):1.f)-f)*kn T k>=la&&k<=ha)v+=d[k-la];}}}Zy yx(Y kn){Xd o Q,p Q;Qe a1 Xk={},a2 Xk={}Xb){V0)a1[Ug=a2[Zt]Yu Un)a1[Ug=Jc,a2[Ug=qR[j];o[k]=Um=0;if(k<=k0)O VF x{},y{},*Hy*qP=Ym(be+k*KS)Je w=Ht*qP[i];x+=w*(Ym a1)[i];y+=w*(Ym a2)[i];}Um=hs(x);o[k]=hs(y)J0 t=k0<0?0:t0;Yd=k0+1;k<=Xx){qN[k]+=(t-qN[k])*kn;if(k<N)t+=o[k];}t=0;Yd=V8;k>k0;k--){t+=Um;qJ[k]+=(t-qJ[k])*kn;}}Y dz(S qB,S fj,Y so,E kn Wp e Yu r=0;r<=qB;r++){ey();e=uy(fj,so)X r<qB)fk(kn),yx(.8);}U e;}Ho sp{Kp>Zx St{Zn b[WN];E v,c8,qf;S zr;};Y9 E NO=-1e30f;Qe nt Xk,Oc Xk,BT[64][256],LS[513*K3 R LK=0;D Wu P8[256][8];Xh*LP[513];Uz d3;E mb[513];Zl<Zl<D>>u1;Uz cs,z7;Zl<D>ci,bj,hk;Uz sk,uc;Zl<array<E,1>>dum;Y occ=.8;E eps=1e-4,wbe=1,e4=1;ll br=0,e5=0,sq=0,e6=0,rq=Wv qk=-1,d4=0;Yn>d5,jf;Y vs=-1;Y jh=0,rs=0,rw=1e-9;S xr=80,RR=1,RS=5;Y RQ=0;Zl<Wu>bv;Y RT=3,ka=.3,kn=.6;Uz e7,rt;Qe L1 Xk Xk,L2 Xk Xk;Zy x4(){ftz()P m=0;m<256;m Q9 n=0;Jv if(m>>i&1)P8[m]K5=i Zh;n<8;)P8[m]K5=0;}}Zy pe(C xu&G,S xg){Yr KS=G.KS;e7.Xc(Zm(KS)*(N+2)+8);rt.Xc(e7 Y7);B E y[K3,z[K3 Wo{S l=V Qk,xg-1),h=Js+1;if(l>=h)O E s=Jn n=0;Yd=h;k>l;k--L k<h)s+=G.at(k,j);E q=I 1.f,V 0.f,s));y[n]=V q,eps);z K5=V 1-q,eps);}Z8<n;i J3 a;Zw&a,y+Hh);Zw y+i,&a,Jz;Zw&a,z+Hh);Zw z+i,&a,Jz;}Xm)e7[(h-i)*KS+G.Ug=y[i],rt[(h-i)*KS+G.Ug=z[i];}}Kp>OX Zy f5(xu&G,S qS){Yr K=G.K,n8=K/8,n32=(n8+3)/4*4;LK=G.KS;K1.mu;u1.Xt N,{}Q5 qS>9999){Hr*v:{&cs,&sk,&uc}Kq(10*qS)Zh W*v:{&ci,&hk}Kq(10*qS);}pe(G,0);{Xh c=G.xy*.01,d=-Hl*G.xy/G.ki;Xa)Z Zr L2[j][i]=L1[Vs=c*H3)-E(G.xy);}Q4<Qf>>xs,nx;if(qS>9999)Hr*v:{&xs,&nx}Kq(5*qS);xs.Xt 1,Qf>{});E qf Yu Zr qf+=Jc;xs[0].qf=qf;xs[0].zr=K;Yt)S ag[K3,ca[K3 Y3(ag,520,Kl)Y3(ca,520,Kl)H jb=.2,q9=30;E e8=0;Z8<512;U1 L1[Kl][i]=L2[Kl][i]=0 Y3(LS+K*LK,K,0.f)H t0=jh>0?Z0:0,d6=0;ll d7=br;bv.Xt N+1,0)X xr)Yd=0,l=N;k+2<Xx)if(RQ>0?(V8-k<=RQ*l&&l-(V8-k)>=5)||l-(V8-k)>=xr:(k+1)%xr==0)bv[k]=1,l=V8-k;B Zn pm Xk[WN];Zn qL[WN];Yg pc Xk;Zx MQ{E sc;D id;};Zl<MQ>mq Xb){V7:G.kq[k])if(ag[G.Ug==j)ag[G.H2 r=G.Zt;ag[r]=j;Qe t Xk;bo(t,L2[j],ca,K)P c=0;c<K;c++)LS[c*LK+r]=t[c];}Z Xi)qL[w]Yu j:G.kq[Vd)qL[G.Zt>>6]|=1ull<<(G.Zt&63);Xh Ts=G.qN[Vd;C Zm n=xs Y7;E fl=0;{S c=0 Qn<n;q+=1+n/64)fl+=xs[q].qf,c++;fl/=c T jh>0&&k>40&&!(k&7)&&br>d7 Wp now=Z0 X now>jh*1.28)U;Y w2=(now-t0-d6)/(br-d7),x9=jh-now;Z i=k;i<N;U1 if(bv[i])x9-=rs/rw*(N-i-1);qS=I 45000.,V 3000.,x9/(N-k)/V w2,1e-9)));}E e9=0,bt=0,dl Xk;Xh*be=G.be+k*G.KS,*K2 P Vu Q9 j=ag[r];pc[r]=Zo if(j==Kl){nt[r]=NO;Oc[r]=dl[r]=0;O}E w=ly[r]-e4*E(G.xy*(G.fg[j]+G.ro[j]));dl[r]=ln[r]-w;e9+=w;Oc[r]=cc*qR[j];bt=V bt,Oc[r]);nt[r]=wbe*(be[r]>0?log(be[r]+1e-30f):-69.f)+dl[r]-cc*(Jc*Ts-E(qR[j])*Jc+qR[j]*fl)P Xi)pm[r][w]Yu p:km[j])if(hi[p]>=k L lo[p]<k)pm[r][G.qj[p]>>6]|=1ull<<(G.qj[p]&63),pc[r]=Hk;Yq nt[r]=NO;}}Z g=0;g<n32;g++){E*t=BT[g];t[0]Yu m=1;m<256;m Q9 l=Ur(m);t[m]=t[m&(m-1)]+(g*8+l<K?dl[g*8+l]:0);}}z7.Xc(n)Y3(mb,K+1,NO);mq V5;e5+=n Qn<n;q++){Ku[q];C D Wu*y=(C D Wu*)s.b;E Kw,d Yu g=0;g<n32;g+=4)a+=BT[g][y[g]],b+=BT[g+1][y[g+1]],c+=BT[g+2][y[g+2]],d+=BT[g+3][y[g+3]];E x=s.v+e9+((a+b)+(c+d))-cc*(s.c8-Ts)*s.qf,dp=fl-s.qf;Zn m Yu Xi)m|=qL[Jx __builtin_expect(m!=0,0)J nm=0,r Yu Xi){Zn z=qL[Jx z)nm+=__builtin_popcountll(z),r=w*64+V1(z);}z7[q]=NO;if(nm==1)mq.Z2{x+nt[r]+LS[s.zr*LK+r]+dp*Oc[r],D(q<<9|r)});O}z7[q]=x;x+=V 0.f,dp*bt)X x>mb[s.zr])mb[s.zr]=x;}E Q3=NO,mk[513]P c=0;c<=K;c++L mb[c]<=NO)O VF x=VF{}+NO;Hi
*nz=(Uy)nt;H4+nz[i];x=y>x?y:x;}mk[c]=hm(x);Q3=V Q3,mb[c]+mk[c]);}Hr&x:mq)Q3=V Q3,x.sc);X8 zx=qS/(1-jb);Zm xx=max<Zm>(1,n/min<Zm>(2000,max<Zm>(200,qS/16)));E bl=-1e20f;if(Q3<=-1e25f){qk=-1;U;}W fm=[&]Qu q,E th,E*os,D*oi)AL{Ku[q];Xh bs=z7[q],dp=fl-s.qf,tp=bs+V 0.f,dp*bt);Xh*p=LP[s.zr]R o=0 Zh;tp+p[0]>th;p+=24){VF sc=bs+*(Uy)p+dp*((Uy)p)[1];VI sl=((Wn*)p)[2],wd,ix=sl>>5;if(WN<=4){VI bb=*(C VX*)s.b;wd=Yh(bb,ix)U5 Jv wd[i]=((Yr*)s.b)[ix[i]]R m=te(W3(sc>th))&~te(wd<<(31-(sl&31)));VB pb;Zw&pb,P8[m],8);VI pv=Ys(pb,VI);VF a=Yh(sc,pv);VI b=Yh(sl|S(q<<9),pv);Zw os+o,&a,Jz;Zw oi+o,&b,Jz;o+=__builtin_popcount(m);}U o;}P att=0;;att++,q9*=2){Xh wu=n*20<zx||att>4?-1e20f:Q3-q9;d3.Xc(Zm(K+1)*(K+16)*3+64);E*lp=d3.Vh;lp+=(-Qu)lp/4)&7;Z c=0;c<=K;c++){LP[c]=lp;if(mb[c]>NO){Xh mg=wu-mb[c];Zx E2{E k;S r;}e[K3 R m=0;Hi*nz=(Uy)nt;if(mk[c]>mg)H4+nz[i]P z=te(W3(y>V mg,-1e25f)));z;z&=z-1 J r=Ur(z);e[m++]={y[r],i*8+r};Qh m>24)sort(e,e+m,[](C E2&a,C E2&b){U a.k>b.k;});Yq Z a=1;a<m;a++){E2 x=e[a]R b=a Zh;b&&e[b-1].k<x.k;b--)e[b]=e[b-1];e[b]=x;}Qm<m;a+=8,lp+=24)Jv{Yg u=a+i<m;lp[i]=u?e[a+i].k:NO;lp[8+i]=u?Oc[e[a+i].r]:0;((S*)lp)[16+i]=u?e[a+i].r:0;}}Jv lp[i]=NO,lp[8+i]=0,((S*)lp)[16+i]=0;lp+=24 T n*20<zx){q9=60;Yv}uc V5;B E os[1024];B D oi[1024]V3 q=xx/2;q<n;q+=xx L z7[q]<=NO Ui m=fm(q,wu,os,oi);Z8<m;U1 uc.Z2 os Qj;}for(Zm q=xx/2;q<mq Y7;q+=xx)if(mq[q].sc>wu)uc.Z2 mq[q].sc);Zm rk=zx/xx;if(uc Y7>rk+1){Qp+rk,Vw;bl=uc[rk];q9=V 4.,1.3*(Q3-bl)+1);Yv}if(wu<=-1e19f){q9=60;Yv}}C Zm su=2*Zm(zx)+64*(K+16)+1024;if(cs Y7<su)cs.Xc(su),ci.Xc(su);Zm nc=0;W yy=[&]Qu to){uc.Xt cs.Zz,cs.Zz+nc);Qp+to,Vw;bl=uc[to];Zm m=0 V3 c=0;c<nc;c++){cs[m]=cs[c];ci[m]=ci[c];m+=cs[c]>bl;}nc=m;}Qn<n;q++L z7[q]>NO)nc+=fm(q,bl,&cs[nc],&ci[nc]Q5 J9);}Hr&x:mq)if(x.sc>bl){cs[nc]=x.sc;ci[nc++]=x.id;if(J9)T nc>1.25*zx+64)yy(zx);e6+=nc X!nc){qk=-1;U Qw lg=8;Vj(1u<<lg)<nc*2)lg++;bj.Xt 1u<<lg,0);nx.Xc(nc);hk.Xc(nc);sk.Xc(nc);D m=0;Xh fh=e8;E mx=NO V3 c=0;c<nc;c++){C D id=ci[c],r=id&511;Ku[id>>9];Yr j=ag[r]X pc[r]){Zn z Yu Xi)z|=pm[r][Jx z)O}Qf>&t=nx[m]P Xi)t.b[w]=(s.b[w]|(r>>6==D(w)?1ull<<(r&63):0))&~qL[w];B C Zn mu_[8]={0x9E3779B97F4A7C15ull,0xC2B2AE3D27D4EB4Full,0x165667B19E3779F9ull,Jy,0xA0761D6478BD642Full,0xE7037ED1A0B428DBull,0x8EBC6AF09C88C6E3ull,0x589965CC75374CC3ull};Zn h=r*0xFF51AFD7ED558CCDull;Z Xi)h+=t.b[w]*mu_[w]^h>>29;h^=h>>32;h*=Jy;D x=h>>(64-lg),tg=h&255;Xh v=s.v+LS[s.zr*LK+r]-cc*Jc*s.c8-fh;S at=-1 Zh;bj[x];x=(x+1)&((1u<<lg)-1)L(bj[x]&255)!=tg)O D i=(bj[x]>>8)-1;C Qf>&o=nx[i];Yg e=o.zr==S(r)P Xi)e&=o.b[w]==t.b[w]X e){at=i;Yv Qh at>=0){sq++X v>nx[at].v)nx[at].v=v,sk[at]=cs[c],hk[at]=(id>>9)<<9|j,mx=V mx,v);O}t.v=v;t.c8=s.c8+qR[j];t.qf=s.qf-Jc;t.zr=r;hk[m]=(id>>9)<<9|j;sk[m]=cs[c];mx=V mx,v);bj[x]=++m<<8|tg T!m){qk=-1;U;}jb=.7*jb+.3*I.75,1-Y(m)/nc)X m>1.1*qS+64){uc.Xt sk.Zz,sk.Zz+m);Qp+qS,Vw;E c=uc[qS];D o=0 Zh D Zq<m;U1 if(sk[i]>c)nx[o]=nx[i],hk[o++]=hk[i];m=o;}br+=m;nx.Xc(m);u1[k].Xt hk.Zz,hk.Zz+m);e8=mx;xs.Uj(nx)P j:G.kq[k])if(ca[G.Ug==j)ca[G.H2 c=G.Zt;ca[c]=j;bo(LS+c*LK,L1[j],ag,K)T bv[k]Wp a=Z0;bu<WN>(G,k,xs);a=Z0-a;d6+=a;rs+=a;rw+=N-k-1;}}c3<WN>(xs);}Kp>Zy bu(xu&G,Jm,Zl<Qf>>&xs){Yr K=G.K;K1.mu,Ts=G.qN[Vd;Xh*K2,*be=G.be+k*G.KS;B E dl Xk R rb Xk Y3(rb,512,-1)Wo if(Qk<=k&&Js>k)rb[G.Ug=j;Z Vu++)dl[r]=rb[r]<0?0:ln[r]-ly[r]+e4*E(G.xy*(G.fg[rb[r]]+G.ro[rb[r]]));Uz sc(xs Y7);E Q3=NO Qn<xs Y7;q++Kg&s=xs[q];E x=s.v-cc*(s.c8-Ts)*s.qf
+wbe*log(be[s.zr]+1e-30f)P e=Hb=s.b[e];b;b&=b-1)x+=dl[e*64+V1(b)];sc[q]=x;Q3=V Q3,x)J0 ru=0;B E fv Xk;Uv(fv,0,Y2 fv);Uv(G.vr,0,Y2 G.vr);G.t0=0 Qn<xs Y7;q++Wp w=ka*(sc[q]-Q3)X w<-12)O w=exp(w)Kb&s=xs[q];ru+=w;G.vr[s.zr]+=w;G.t0+=w*s.c8;Z e=Hb=s.b[e];b;b&=b-1)fv[e*64+V1(b)]+=w;}Z Vu++)G.vr[r]/=ru;G.t0/=ru Y3(G.zx,N,1.)Wo if(Js<=k)G.Kn=0;X1 Qk<=k)G.Kn=V 0.,1-fv[G.Ug/ru);G.k0=k;G.nh=Wv dt=G.t0-G.qN[Vd P m=k+1;m<=N;m++)G.qN[m]+=dt*Y(N-m)/(N-k-1.);G.dz(RR,RS,RT,kn);pe(G,k+1);}Kp>Zy c3(Zl<Qf>>&xs){Yn>id(xs Y7)V3 Zq<id Y7;U1 id[i]=i;S kp=min<S>(id Y7,60);X6(id.Zz,id.Zz+kp-1,id.Qc,[&]Yz{U xs[a].v>xs[b].v;});qk=vs=-1;Z q=0;q<kp;q++){Yn>r(N);D c=id[q];Yd=N;k--;){D x=u1[k][c];r[k]=x&511;c=x>>9 J0 g=0,e=0,t=0,co=jq Xb L k)g+=sv(r[k-1],r[k]),e+=rv(r[k-1],r[k]);co+=t*jc[r[k]];t+=qR[r[k]]J0 f=(jw+g)/(jw+100.*(V8))*100*exp(-co*qx-Hl*e)X f>vs)vs=f,jf=r,d4=g;if(co<=qP&&f>qk)qk=f,d5=r;}}Zy go(xu&G,S qS){G.K<=128?f5<2>(G,qS):G.K<=256?f5<4>(G,qS):f5<8>(G,qS);}};Xd KMX=.3;B xu gd;B sp bm;Wl rc(qc&xs,Y jh Wp sw=t3;t3=0;Yn>p(N);Xa)p[i]=i;sort(p.Zz,p.Qc,[](Jq b J x=lo[a]+hi[a],y=lo[b]+hi[b]U3 x<y||(x==y&&a<b);});gd.q4(1/(jw+88.*(V8))Q5 gd.K>(gd.pr.Xj?KMX+.2:KMX)*N)M bm.x4();gd.fi(p.Vh)H Q3=-1;Hv<6;z8++L z8){gd.fi(bm.jf.Vh);gd.k0=-1 Y3(gd.zx,N,1.);gd.bq(1/(jw+bm.d4));}gd.bp(20);gd.dz(z8?3:6,12,8,.6);bm.jh=z8?jh:0;Z w=z8?18000:100;;w*=10){bm.go(gd,w)X!bm.jf.Xj||w>3000)Yv}if(bm.jf.Xj)Yv if(bm.qk>Q3){Q3=bm.qk;xs.x4(bm.d5);qp(xs)T(Q3>0&&(z8||Z0>.72*jh))||Z0>jh)Yv if(bm.qk<0)gd.mu*=1.5;}bm.u1 V5 X Q3>0)t3=sw;U Q3>0;}LX S main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;X8 TL=atof(envs("ROUTE_TL","4.75"));RNG zg(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);fx();N Wx;L0=ze();qP=ze();Qv.Xc(N);qR.Xc(N);jc.Xc(N);d8.Xc(N);jw=0;Xa){Qv[i]=w8();qR[i]=ze();jc[i]=ze();d8[i]=ze();jw+=Qv[i];jq+=jc[i]*L0+qR[i]*d8[i];}SR.Xt(Zm)N*N,0)Ka=I vy(),100000u)Ka|=I vy(),1000u)<<17;S qQ Wx;xv.Xt N,{});km.Xt N,{})P e=0;e<qQ;e++Uk Wx-1,v Wx-1;xv[u].Z2 v);km[v].Z2 u);}lo.Xc(N);hi.Xc(N);Xa){lo[i]Wx-1;hi[i]Wx-1;}qA=jw+100.0*(V8);qx=Uf/Q7)qP;ke();Xa)y4[i]={S(qR Qj,Jf}H wv Yu a=0;a<N;a++Wp m Yu b=0;b<N;b++)m=V m,sv(K4);wv+=m;}pk=V Uf,jw+0.7*wv);gb=.15;yd();jr(Uf/pk);z5();Yn>c9=k3([](S,Kr u8(v);}Q5 c9.Xj||!zl(c9)){Zl<Wu>np(N,0);c9 V5;fy(np,0,&c9)T!zl(c9))U 1;qc xs;xs.x4(c9);qp(xs)X N>=2 L N>=12&&!rc(xs,TL*.5))for(;xs.q8>qP&&Z0<TL*.9;){qc a=xs;ur(a,zg,I TL*.96,Z0+TL*.065)Q5 a.q8<xs.q8)xs=a;}{S vt=0;Ud)vt+=hi[i]-lo[i];z2.x6=vt>.26*N*N&&qQ<2*N;Y vm=N>=150&&vt>.22*N*N&&qQ<3*N?.95:.95;cu(xs,zg,TL*(N<50?.962:vm),.7);xs=W4?xs:xp;if(N>=50&&!W4 Wp tm=Z0 X ft.n)ft.uy(xs,I TL*.985,tm+TL*0.05));}}qc s=W4?xs:xp;fe(s,TL*0.994)X!W4&&Z0<TL){s=xp;fe(s,TL);}}Uw&kq=(!W4&&zl(xp.p)&&x0(xp.p)<=qP)?xp.p:xs.p;string ez Xb){ez+=to_string(kq[xe?V8-k:k]+1);ez+=k+1<N?' ':'\n';}fputs(ez.c_str(),stdout)U3 0;}
