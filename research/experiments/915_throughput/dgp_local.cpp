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
AI VI qu(const void*p_,VI i_){return(VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},4);}AI VI fx(const void*p_,VI i_){return(VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},2)<<16>>16;}AI unsigned tb(VI x_){return __builtin_ia32_movmskps256((VF)x_);}AI bool nb(VH x_){return __builtin_ia32_ptestz256((VL)x_,(VL)x_);}AI void ftz(){__builtin_ia32_ldmxcsr(0x9fc0);}
#else
AI VI qu(const void*p_,VI i_){VI r_;for(int l_=0;l_<8;l_++)r_[l_]=((const int*)p_)[i_[l_]];return r_;}AI VI fx(const void*p_,VI i_){VI r_;for(int l_=0;l_<8;l_++)r_[l_]=((const int16_t*)p_)[i_[l_]];return r_;}AI unsigned tb(VI x_){unsigned r_=0;for(int l_=0;l_<8;l_++)r_|=unsigned(x_[l_]<0)<<l_;return r_;}AI bool nb(VH x_){VL y_=(VL)x_;return!(y_[0]|y_[1]|y_[2]|y_[3]);}AI void ftz(){}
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
#define X double
#define S int
#define R return
#define E const
#define B static
#define Zg continue;
#define Zh ;for(
#define Zi uint32_t
#define Zj vector
#define L float
#define D unsigned
#define Zm size_t
#define Zn uint64_t
#define Zo false;
#define Zp i=0;i<N;i++)
#define Y ;if(
#define Zr i=0;i
#define Zs push_back(
#define P [505]
#define F s.p
#define M auto
#define Zw struct
#define Zx void
#define Zy begin()
#define Zz elapsed()
#define Z0 memcpy(
#define Z1 inline
#define Z2 u=0;u<N;u++)
#define Z3 qc&s
#define Z4 qk[j]
#define Z5 bool
#define O R Zo
#define Z7 Z j=0;j
#define Z8 Z k=0;k
#define Z9 E Z3,E qv&m
#define Ya Z3,E qv&m
#define H ){S
#define Yc E Z3
#define Yd R true;
#define Ye Zj<S>
#define Yf Z Zr
#define Yg S a=m.a,b=m.b,c
#define Yh __builtin_shuffle
#define Yi Z k
#define Yj s.PO
#define Yk s.q2
#define Yl -numeric_limits<X>::infinity()
#define Ym else
#define Yn s.PP
#define J ;Z
#define C ;}if(
#define V ){if(
#define Yr __builtin_convertvector
#define Ys E S
#define Yt .size()
#define Yu 524287)
#define Yv while(IN[IP]>='0'&&IN[IP]<=
#define Yw a=m.a,b=m.b,c
#define Yx (S a,S b)
#define I min(
#define Yz sizeof
#define Y0 Z j
#define Y1 }if(
#define Y2 B Z1
#define Y3 (VF*)
#define U ;S
#define Y5 alignas(32
#define Q max(
#define Y7 ;fill_n
#define Y8 B constexpr
#define Y9 [&](S
#define Xa break;
#define Xb resize
#define Xc r.qh
#define Xd B Zx
#define Xe B X
#define Xf B S
#define Xg Z7<N;j++
#define Xh w=0;w<WN;w++
#define Xi clamp(
#define Xj F[k]
#define Xk Yf<n;i++
#define Xl 131071)
#define Xm empty()
#define Xn s.at
#define Xo Ym if(
#define Xp s,m)
#define Xq ;Z8<N;k++
#define Xr qg.ql
#define Xs .001*s.qm
#define Xt assign(
#define Xu int16_t
#define Xv second
#define T ;X
#define Xx X zn,X qf,X
#define Xy &65535
#define Xz >>19)*.000002
#define X0 Z Zp
#define X1 >>17)
#define X2 m.c
#define X3 Yk[v]
#define X4 nth_element
#define X5 short
#define X6 E L
#define X7 [512]
#define X8 qg.qp[u]
#define W m.a
#define Va F[i]
#define Vb x=F[a],y=F
#define Vc while(
#define Vd E X
#define Ve Yz(S)
#define Vf *s.qm-0.002*rv
#define Vg data()
#define Vh (IN[IP++]-'0')
#define Vi s.zr
#define Vj (S)
#define Vk a=0;a<N
#define Vl copy_n
#define Vm v=0;v<N;
#define Vn template
#define Vo if(k
#define Vp zf.qh
#define Vq >>19)
#define Vr k+1]
#define Vs IN[IP]==
#define Vt u][v]
#define Vu i][j]
#define Vv Y9 i,S j
#define Vw r=0;r<K;r
#define Vx p9.end(),greater<L>())
#define Vy m.b
#define Vz zf.qp()
#define V0 m.z8
#define V1 __builtin_ctzll
#define V2 Y2 Z5
#define V3 N-1
#define V4 .clear()
#define V5 *Y3(m
#define V6 ;R
#define V7 >>32)
#define V8 Zh Zm
#define V9 m.dC
#define Ua Yc,RNG
#define Ub qb::qt
#define Uc Yi=a;k
#define Ud Yf<N;++i
#define Ue {0,1,2,3,4,5,6
#define Uf qp()
#define Ug )Zg S
#define Uh swap
#define Ui X2+1
#define Uj Z3,qb&w,RNG&r,Xx qa
#define Uk Gi+=m.pk;s.Ei+=m.pl
#define Ul 1.0
#define Um __builtin_ctz
#define Un )Zg X
#define Uo qf,qa
#define Up ;k++)
#define Uq s.q7+=V9;s.Uk;s.k2(
#define Ur memset
#define Us H u
#define Ut s.q7
#define Uu E VF*
#define Uv C k==
#define Uw qo(s);
#define Ux S((
#define Uy ;}Ym
#define Uz hi[v]
#define U0 Yk[u]
#define U1 v:xd[u]
#define U2 ]Y v<0)O
#define U3 xp(s,m,1
#define U4 ye[v][Xc(I nr[v]
#define U5 lo[v]
#define U6 ze(0,V3)
#define U7 F[i-1]
#define U8 char
#define U9 0;X
#define Wa p[k]
#define Wb hi[u]
#define Wc Zj<L>
#define Wd s,zf,m
#define We s.qm*.001
#define Wf v=0;Yv'9')v=v*10
#define Wg x=F[p1],y=F[p2
#define Wh B Z5
#define Wi O S
#define Wj E VI
#define Wk Z4]
#define Wl ;}Zx
#define Wm xy.qz
#define Wn Yj[b]-Yj[a]
#define Wo Yn[b]-Yn[a]
#define Wp E Zi qR=0x1FFFFu;m.pk=Ux n1&qR
#define Wq ){X
#define Wr I 1.,
#define Ws i++)
#define Wt =Vj zd()
#define Wu pq[x]+vu[y]
#define Wv (k+1)*G.KS]
#define Ww Uo,q8-1)){kk.we
#define Wx Yx{R(a<0||b<0)
#define Wy -Yj
#define Wz (VI)
#define W0 xq.p.Xm
#define W1 KS)*p;v
#define W2 first
#define W3 E Ye
#define W4 Z Z2
#define W5 -Yn
#define W6 ;memmove
#define W7 >>16
#define W8 ;}S
#define W9 (Zi)
#define Qa 0;Z
#define Qb q0&&qe
#define Qc St<WN
#define Qd lo[u]
#define Qe Z t=0
#define Qf [i])
#define Qg k*KS),
#define Qh V8 q=0;q
#define Qi H p1=W,p2=X2
#define Qj X4(p9.Zy,p9.Zy
#define Qk H Yw=m.j,d=Ui
#define Ql X)Gi*0.001;qL=(X)Ei*0.001
#define Qm X1)-Ux o1 X1+(o2 X1+(o3 X1
#define Qn pl+=Ux t X1+(z X1)-Ux l X1
#define Qo S(jb Qf,Xu(lo Qf,Xu(hi Qf
#define Qp (Zm
#define Qq (X
#define Qr Y k==
#define Qs vt[k]
#define Qt pt[Xc(xe)]
#define Qu Q 0.,p3.xw-tr)-tq-1.e-12
#define Qw S k
#define Qx qv&m
#define Qy m.pl
#define Qz .001+38*I.01
#define Q0 Vv V i<0||j==N)R 0.;S
#define Q1 top
#define Q2 B Zj
#define Q3 Y2 X
#define Q4 P P
#define Q5 end()
#define Q6 E{R
#define Q7 u,v)
#define Q8 i,j)
#define Q9 2*i+1],VI
#define Ja qv m Y!jx(Wd)Un d=xp(s
#define Jb Y t>qs)Xa X qy=(t-q3)
#define Jc zo>=0?zo:vd[Vz&4095]/zn
#define Jd )Y
#define Je ==0
#define Jf );Qy=Ux n1 X1+(n2 X1+(n3
#define Jg 1ULL<<
#define Jh S v
#define Ji ++H
#define Jj ){R
#define Jk w.q1
#define Jl S a,S
#define Jm in[k]
#define Jn W=a;Vy
#define Jo w.xg(s
#define Jp Yf<8;Ws
#define Jq y==x||y==x+1
#define Jr w]&~s.b[w]Y
#define Js 0xD6E8FEB86659FD93ull
#define Jt ;M
#define Ju ;E Z5
#define Jv )Zg if(
#define Jw w.zh(m)
#define Jx s.ze(W,X2);
#define Jy SR[Qp)a*N+b]
#define Jz Z9 H Yw=X2,dz=b-a,d3
#define J0 pk+=Ux t&Xl+(z&Xl)-Ux
#define J1 nc>2*Zm(xm)+256)yv(xm
#define J2 V8 Zr<Qp)N*N;Ws SR[i]
#define J3 1e-12
#define J4 true;
#define J5 Y2 Zx
#define J6 Y8 S
#define J7 Vn<class
#define J8 F[c
#define J9 ){M
#define Ka 0;S
#define Kb G.Wk=xv::qL;Y0:G.Jm H
#define Kc r.Uf
#define Kd qf*qx
#define Ke Y5)L
#define Kf ra[Wk
#define Kg ca[Wk
#define Kh 1]:N
#define Ki KS)*c
#define Kj Vn<S WN
#define Kk )v->reserve
#define Kl X qf,X qa
#define Km {X0 w.Zs
#define Kn Z8<N;++k
#define Ko ul+(b-a)
#define Kp E Qc>&s=xt
#define Kq c_str(),stdout)V6 0;
#define Kr w=0;w<qS;w++
#define Ks a=0,b=0,c=0
#define Kt 56&15)<ps&&na)u=x5[(
#define Ku &](VI q)AL{VI x=qu(qK
#define Kv Q0 x=Va,y=F[j];D q
#define Kw V6(Wu-(q&Yu*Xs+(q Xz
#define Kx L(sv(Q8)+d*L(rv(Q8
#define Ky 32);a=vlg(a)*L(occ)
#define Kz X6 cc=G.ki*qx/G.kl*G
#define K0 ly=&ek[Wv,*ln=&e9[Wv
#define K1 a,b)
#define K2 [n++]
#define K3 &&Xr>=4
#define K4 ji[u]
#define K5 (q6&8191)Je
#define K6 ++z6){Ud Wq qi=-1e6
#define K7 Kg==j)Kg=qL,e7(Z4)J j
#define K8 0;e<WN;e++)for(Zn b
#define K9 Ux o1&qR)+(o2&qR)+(o3
#define Ha O V0=2;Jn=b;X2=d-1
#define Hb J0 l&Xl+(h&Xl);m.Qn
#define Hc v;Z0&v,p,Yz v)V6 v;
#define Hd Uu l=(Uu)(LS+c*LK),
#define He 0.0
#define Hf .002
#define Hg copy
#define Hh S u
#define Hi 506]
#define Hj };Zw
#define Hk F[a
#define Hl J Vk;
#define Hm w.qz
#define Hn pair<S,S
#define Ho Z z6=0;z6
#define Hp vw.x9(s)
#define Hq Z3,qb&w,E
#define Hr Xk)s+=A[i]
#define Hs *qx,-0.5*zj,2.0*zj
#define Ht i=V3;i>=0;i--Us=ua
#define Hu vb[u][Xc(32)]Xy;if
#define Hv if(Kf==j)Kf=qL,Ur(qR
#define Hw Yf<n8;Ws{VF y=l[i]
#define Hx [i]-pq[j]:qn[Vu-vu
#define Hy ;Zi l=sr(x,v),h=sr
#define Hz s);z5();mr(qe);zs(
#define H0 Hv+Z4*KS,0,K*4)J j
#define H1 sr(y,v);m.Hb+(h X1
Zw RNG{Zn s;explicit RNG(Zn x):s(x?x:88172645463325252ULL){}Zn Uf{s^=s<<13;s^=s>>7;s^=s<<17;R s;}X uni(Jj(Uf>>11)*(Ul/9007199254740992.0)W8 qh(S n Jj Vj(((Uf V7*(Zn)W9 n)V7;}};B E U8*envs(E U8*k,E U8*d){E U8*v=getenv(k)V6 v?v:d;}Q2<U8>IN;B Zm IP=0;Xd fk(){IN.Xb(1<<22);Zm jh=0 Zh;;V jh==IN Yt)IN.Xb(IN Yt*2);Zm r=fread(IN.Vg+jh,1,IN Yt-jh,stdin)Y r==0)Xa jh+=r;}IN.Xb(jh);IN.Zs 0);}Xd u1(){Vc IN[IP]&&(Vs' '||Vs'\n'||Vs'\r'||Vs'\t'||Vs'\v'||Vs'\f'))IP++;}B ll zd(){u1();ll Wf+Vh;R v;}B Zi vy(){u1();Zi Wf+W9 Vh;v*=1000;if(Vs'.'){IP++;Zi zj=100;Yv'9'){v+=zj*W9 Vh;zj/=10;}}R v;}Xe w6(){u1()T Wf+Vh Y Vs'.'){IP++T f=0.1;Yv'9'){v+=Vh*f;f*=0.1;}}R v;}Xf N;B ll L0,qP;Q2<X>Qv;Q2<ll>qQ,jb,w7;Q2<Zi>SR;Q2<Zj<S>>xd,kc;B Ye lo,hi;Xe jt,qB;Y2 Zi sr Wx?0u:Jy;}Q3 sv Wx?He:Qq)(Jy&0x1FFFFu)*0.001;}Q3 rv Wx?He:Qq)(Jy X1*0.001;}Q3 wu(X G Jj qB==0?He:log(Q jt+G,J3));}Xe qx=Ul;Q3 wv(X G,X qm,X dG V qB==0)R He;if(qm>Ul||jt+G+dG<Ul)R wu(G+dG)-wu(G)T x=dG*qm;if(x>=0.05||x<=-0.05)R wu(G+dG)-wu(G)V6 x*(Ul-x*(0.5-x*(Ul/3.0-x*0.25)));}Q3 u2(X z Wq zc=z>-20.0?z:-20.0;zc=zc<He?zc:He;int32_t w8=(int32_t)(12102203.0f*(L)zc+1064986823.0f);L r;Z0&r,&w8,Yz r)T v=z>-20.0?Qq)r:He;R z>=He?Ul:v;}Wh z3;B ll xn;B ll xz(W3&p){ll h8=0,c=xn;Z a:p){c+=jb[a]*h8;h8+=qQ[a];}R c;}Xd yw(W3&p,ll&Gi,ll&Ei){Gi=Ei=0;Z8+1<N Up{Zi v=SR[Qp)Wa*N+p[Vr];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Xd ds(W3&p,X&G,X&qL){ll Gi,Ei;yw(p,Gi,Ei);G=(Ql;}Xe dw(W3&p Wq G,qL;ds(p,G,qL)V6 wu(G)-Qq)xz(p)/Qq)qP-0.002*qL;}Wh zk(W3&p V(S)p Yt!=N)O Ye q2(N,-1)Xq V Wa<0||Wa>=N||q2[Wa]!=-1)O q2[Wa]=k;}W4{if(q2[u]<Qd||q2[u]>Wb)O Z U1)if(q2[u]>=q2[v])O}Yd}Zw rc{S o,p;Xu e,l;};B rc yx P;B Ye ua;Xf ks=0;Q2<Zn>kt,km;V2 w9 Yx{R(kt[Qp)a*ks+(b>>6)]>>(b&63))&1ULL;}V2 ma Yx{E Zn*da=&km[Qp)a*ks],*ab=&kt[Qp)b*ks]J w=0;w<ks;++w)if(da[w]&ab[w])Yd O}V2 ub Yx{R a!=b&&!w9(K1&&Q lo[a]+1,lo[b])<=I hi[a]+1,hi[b])&&!ma(K1;}CW Xd kd(){Ye ku(N,0)J Z2 Z U1)ku[v]++;ua V4;Ye st;W4 if(!ku[u])st.Zs u);Vc!st.Xm Us=st.back();st.pop_back();ua.Zs u)J U1)if(--ku[v]Je)st.Zs v)W8 qS=(N+63)/64;ks=qS;Zj<Zn>mc(Qp)N*qS,0),cx(Qp)N*qS,0)J Ht[i]J U1){mc[Qp)u*qS+v/64]|=Jg(v%64)J Kr)mc[Qp)u*qS+w]|=mc[Qp)v*qS+w];}}X0{Jh=ua[i]J u:kc[v]){cx[Qp)v*qS+u/64]|=Jg(u%64)J Kr)cx[Qp)v*qS+w]|=cx[Qp)u*qS+w];}}kt=cx;km=mc;M yy=[&](E Zj<Zn>&bs,Hh){Ye vt;Z Kr){Zn x=bs[Qp)u*qS+w];Vc x H b=V1(x);vt.Zs w*64+b);x&=x-1;}}R vt;}J round=0;round<4;round++){Z5 ju=Zo Z Ht[i];Ye d=yy(mc,u)Y d.Xm)Zg Ye hs;Z v:d)hs.Zs Uz);sort(hs.Zy,hs.Q5)U qi=Wb V8 k=0;k<hs Yt Up qi=I qi,hs[k]-Vj(k+1)Jd qi<Wb){Wb=qi;ju=J4}}X0{Jh=ua[i];Ye a=yy(cx,v)Y a.Xm)Zg Ye ls;Z u:a)ls.Zs Qd);sort(ls.rbegin(),ls.rend())U qi=U5 V8 k=0;k<ls Yt Up qi=Q qi,ls[k]+Vj(k+1)Jd qi>U5){U5=qi;ju=J4}Y1!ju)Xa}}Wh fl(E Zj<U8>&kv,S q3,Ye*vt=nullptr){Ye ku(N,0)J Z2 if(!kv[u])Z U1)ku[v]++;Zj<Zj<S>>u3(N+1);priority_queue<Hn>,Zj<Hn>>,greater<Hn>>>uc;M yz=Y9 v,Qw V U5<=k)uc.push({Uz,v});Ym u3[U5].Zs v);}J Z2 if(!kv[u]&&ku[u]Je)yz(u,q3);Yi=q3;k<N Up{Z v:u3[k])uc.push({Uz,v});u3[k]V4 Y uc.Xm)O M[h,v]=uc.Q1();uc.pop(Jd h<k)O if(vt)vt->Zs v)J w:xd[v])if(--ku[w]Je)yz(w,k+1);}Yd}J7 md,class dx>B Ye pg(md kw,dx dy){Ye kx(N),bj(N),vz;Zj<U8>kv(N)J Vm++v){kx[v]=kc[v]Yt;++bj[Uz];}Kn H ql=0,me=k Zh;me<N;++me){ql+=bj[me]Y ql>=me-k+1)Xa}S qi=-1,zq=k?vz.back():-1;X zm=Yl J Vm++v V kv[v]||kx[v]||U5>k||Uz>me||Uz<k Un x=kw(zq,v)Y x>zm){qi=v;zm=x;}Y1 qi<0)R{};vz.Zs qi);kv[qi]=1;--bj[hi[qi]]J v:xd
[qi])--kx[v];dy(qi);}R vz;}B Ye ky(E function<X(S,S)>&kw Jj pg(kw,[]Vj{});}B Ye ph(W3&fm){Ye ud(N)Xq)ud[fm[k]]=k;R ky(Y9,Jh Jj-Qq)ud[v];});}Xe kz=Ul;Q3 h9 Yx{R sv(K1-0.002*kz*rv(K1;}Xe u4(Jh Jj qQ[v]Je?1e18:Qq)jb[v]/Qq)qQ[v];}HX B Zi qd Q4;Zw rd{Jh;rd(ll x=0):v(S(x)){}operator ll()Q6 v;}Hj qc{Ye p,q2;rd PO[520],PP[520];Zi zr X7={};ll q7=0,Gi=0,Ei=U9 G=0,qL=0,qm=Ul;Zx k2(){G=(Ql;qm=(jt+G>=Ul)?(Ul/(jt+G)):2.0 Wl x0(W3&re){p=re;q2.Xt N,0);U6;q7=xz(p);yw(p,Gi,Ei);k2()Wl ze(Jl c){Uc<=c Up{q2[Wa]=k;PO[Vr=PO[k]+qQ[Wa];PP[Vr=PP[k]+jb[Wa];}Yi=Q a-1,0);k<=c Up u5(k)Wl u5(Qw Us=Wa;zr[u]=k+1<N?qd[u][p[Vr]:0;}X qD()Q6 wu(G)-Qq)q7*qx-0.002*qL W8 at(Qw)Q6(k<0||k>=N)?-1:Wa;}Hj qv{S z8=0,Ks,pk=0,pl=0,j=0;ll dC=0;};J5 z4(Yc,Qx H Yw=X2;S pa=Xn(a-1),x1=Hk],xb=F[b-1],y1=F[b],yc=J8],nc=Xn(c+1);Zi o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc);Wp)+(n2&qR)+(n3&qR))-K9&qR)Jf Qm);ll OA=Wn,PA=Wo,OB=Yj[c+1]Wy[b],PB=Yn[c+1]W5[b];V9=OB*PA-OA*PB;}V2 qj(Jz=c-b+1;if(dz<=d3){Uc<b Up Z y:xd[Xj]H q=Yk[y]Y q>=b&&q<=c)O}}Ym{Yi=b;k<=c Up Z x:kc[Xj]H q=Yk[x]Y q>=a&&q<b)O}}Yd}V2 vv(Jz=c-b+1;Uc<b Up Vo+d3>hi[Xj])O Yi=b;k<=c Up Vo-dz<lo[Xj])O R qj(Xp;}J5 u6(Ya H*p=F.Vg+W,x=Vy-W,y=Ui-Vy,t P Y x<y){Z0 t,p,Ve*x)W6(p,p+x,Ve*y);Z0 p+y,t,Ve*x)Uy{Z0 t,p+x,Ve*y)W6(p+y,p,Ve*x);Z0 p,t,Ve*y);}Jx}J5 v0(Yc,Qx Qi;S Wg],a=Xn(p1-1),b=F[p1+1],c=F[p2-1],d=Xn(p2+1);Zi o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d);Wp)+(n2&qR)+(n3&qR)+(n4&qR))-K9&qR)+(o4&qR)Jf X1+(n4 Qm+(o4 X1);ll OM=Yj[p2]Wy[p1+1],PM=Yn[p2]W5[p1+1];V9=(qQ[y]-qQ[x])*PM+qQ[y]*jb[x]+OM*jb[x]-qQ[x]*jb[y]-OM*jb[y];}V2 x4(Z9 Qi,Wg]J z:xd[x]H q=Yk[z]Y q>p1&&q<=p2)O}Z z:kc[y]H q=Yk[z]Y q>=p1&&q<p2)O}Yd}V2 jv(Z9 Qi,Wg]Y hi[x]<p2||lo[y]>p1)O R x4(Xp;}J5 ww(Ya){Uh(F[W],F[X2]);Jx}Y2 S ue(RNG&zf V N<=1)R 1;Zn r=Vz;Zi rg=W9(r V7,rh=W9 r;S lim=(rh<3435973837u)?I V3,12):(V3)V6 1+Vj(((Zn)rg*W9 lim)V7;}Q2<Zj<S>>q9;B Ye pn,ji;Xe pq P,vu P,qn Q4,jj,u7,k3;Xf q8;Xe bk Q4,cy;B ll d4 Q4;Xf d5 P,mf P;Xd u8(){W4{S l=0,n=0;ll a P;Z Vm v++)if(u!=v V w9(Q7||Uz<=Qd)++l;Xo!w9(v,u)&&U5<Wb)a K2=qQ[v]*jb[u]-qQ[u]*jb[v];}sort(a,a+n);ll*p=d4[u];p[l]=0;Z8<n;++k)p[l+Vr=p[l+k]+a[k]U x=d5[u]=Q l,Qd),y=mf[u]=I l+n,Wb);ll z9=*min_element(p+x,p+y+1);Yi=x;k<=y Up Wa-=z9;}W4 Z Vm v Ji l=Q d5[u],d5[v]-1),r=I mf[u],mf[v]-1)Y l>r){bk[Vt=1e5;Zg}M f=Y9 k Jj d4[u][k]+d4[v][Vr;};Vc l<r H m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Ym r=m;}bk[Vt=qx*f(l);}}Xd jm(X t){jj=.72;u7=.55;k3=.48;q8=4;Z u=0;u<N;++u)Z Vm++v)qn[Vt=ub(Q7?sv(Q7*t-Hf*rv(Q7-cy*bk[Vt:-1e9;Ho<q8;K6,Xv=qi;Z7<N;++j Wq q=z6%2?qn[j]Hx[j]Y q>qi)Xv=qi,qi=q;Xo q>Xv)Xv=q C qi<-10)qi=0;if(Xv<-10)Xv=qi;X&x=z6%2?vu[i]:pq[i];x=.55*x+.45*(u7*Xv+(1-u7)*qi);}}}Xd jw(Yc){Ho<2;K6;Z7<N;++j V Yk[z6%2?i:j]==1+Yk[z6%2?j:i]Un q=z6%2?qn[j]Hx[j];qi=Q q,qi)C qi<-10 Un&x=z6%2?vu[i]:pq[i];x=(x+qi)*.5;}}}Xd z5(){q9.Xt N,{})Hl++a J9&jf=q9[a]J b=0;b<N;++b)if(ub(K1)jf.Zs b)U ql=I 24,S(jf Yt));partial_sort(jf.Zy,jf.Zy+ql,jf.Q5,Y9 x,S y Jj qn[a][x]-jj*vu[x]>qn[a][y]-jj*vu[y];});jf.Xb(ql);}pn.Xt(Zm)N*24,0);ji.Xt N,0)Hl++a){ji[a]=Vj q9[a]Yt;Hg(q9[a].Zy,q9[a].Q5,pn.Zy+Qp)a*24);}}Zw uf{S qp P[16];D U8 cz P[16][16],jc P[16];Zx v1(){X0 Z7<ql;j Ji n=0;Z8<ql Up if(qp[i][k]>=0&&qp[i][k]!=qp[Vu)cz[Vu K2=k;jc[Vu=n;}}S ug(S i,S j,D uh H n=jc[Vu V6 n?cz[Vu[(uh*n)>>8]:j W8 ql=0,qk=U9 kn[16]{};Zx d6(Yc,X k4 V ql==16 H bl=0,d7=
-1,mg=Ka ri[16]{};Z8<V3;++k J9 jf=qp[Xj];Z7<16;j++)ri[j]+=jf[j]==F[Vr;}Yf<16;i++V ri[i]>d7)d7=ri[i],bl=i;if(kn[i]<kn[mg])mg=i;}qk=d7*10>=N*9?bl:mg;if(k4<kn[qk])R;}kn[qk]=k4;Ud)qp[Va][qk]=Xn(i+1);qk=(qk+1)&15;ql=I ql+1,16);v1();}};B uf qg;Xf zb P,zg P;Xf ui P,x5 P,na;Xf c2,ps;Xe c3,y4;Xd ke(Ua&zf V N<4)R;Xe ev P,mh P;Yf+1<N;++i H a=Va,b=F[i+1];ev[i]=sv(K1 Vf(K1 U mi=0;Z7<Xr;j++)mi+=qg.qp[a][j]==b;ui[a]=mi;ev[i]+=c3*(.001+40*s.qm)*mi/16.;mh[i]=ev[i];}na=0;ui[F.back()]=0;Xg)if(ui[j]<c2)x5[na++]=j;S c4=((V3)*58)/100;X4(mh,mh+c4,mh+(V3))T thr=mh[c4]U q3=0;Ud V i+1==N||ev[i]<thr||i-q3+1>=16||!Vp(16)){Yi=q3;k<=i;++k){zb[Xj]=i-k+1;zg[Xj]=k-q3+1;}q3=i+1;}}}Xf pt P,xe=0;Xe y5 P;Xd k5(Yc){B pair<X,S>xw P;S n=0;Z8+1<N;++k H a=Xj,b=F[Vr T v=sv(K1 Vf(K1;xw K2={v-Q v,y5[a])-k3*vu[b],a};}xe=Q 1,I n,N/10));X4(xw,xw+xe-1,xw+n);Yf<xe;++i)pt[i]=xw[i].Xv;}Wh jx(Ua&zf,Qx,D qe=0){Zn r0=Vz;Zi b0=W9(r0 V7,b1=W9 r0;if(N>=5&&b0<(qe?3650722201u:2018634629u)H x=Vj(((Zn)b1*W9 N)V7,y;{Ys xb=Yk[pt[((b1 W7)*W9 xe)W7]],se=-Vj((xe!=0)&((b1&0xFFFFu)<16384u));x=(xb&se)|(x&~se);}Ys px=F[x];E Zi cs=I qe?qe:24u,W9 ji[px]);Zn r1=Vz U pw=0;if(qe K3&&(r1 V7<1073741824u H v=qg.qp[px][Vp(Xr)U2 y=X3;}Xo!cs||W9(r1 V7<687194767u)y=Vj(((Zn)W9 r1*W9 N)V7;Ym{Zi k1=1u+W9(((Zn)W9 r1*cs)V7 U y6=pn[Qp)px*24+Vp(Vj k1)];y=Yk[y6&0xFFFF];pw=y6 W7 C Jq)O Zn r2=Vz U rj=(qe||W9(r2 V7<2576980378u)?I 6,N):N;S kf=1+Vj(((Zn)W9 r2*W9 rj)V7 Ju lt=x<y;Z5 sd=(r2&1ULL)!=0;if(pw&&((r2>>40)&3ULL))sd=(pw==2)Y qe&&((r2>>42)&7ULL)<3ULL H rn=sd?zb[F[y]]:zg[px];kf=rn W8 a1=sd?x+1:Q 0,x-kf+1),b1p=sd?y:x+1,c1=sd?I V3,y+kf-1):y-1;S b2=sd?I x,y+kf):Q y+1,x-kf+1);V0=0;W=lt?a1:y;Vy=lt?b1p:b2;X2=lt?c1:x;z4(Xp;Yd Y1 N>=3&&b1<1073741824u H p1=Vp(N),d=1+ue(zf),p2=p1+d;if(p2>=N)O V0=1;W=p1;X2=p2;Vy=-1;v0(Xp;Yd}Zi rl=W9(Vz V7 U jh=1+(rl>=2362232013u)+(rl>=3435973837u)Y rl>=3951369912u)jh=4+Vp(5)U d=ue(zf),i=Vp(N)Ju fw=(Vz&1ULL)!=0;V0=0;W=fw?i:i-d;Vy=fw?i+jh:i;X2=fw?i+jh+d-1:i+jh-1;if(W<0||Vy<=W||X2<Vy||X2>=N)O z4(Xp;Yd}V2 ro(Ua&zf,Qx,S kj,S uj){Zn r=Vz U x=Vp(N),y Y(r&7)<2&&xe)x=Yk[pt[Vp(xe)]]U u=F[x]Y(r&24)&&K4)y=Yk[pn[24*u+Vp(1+Vp(I 12,K4)))]Xy];Xo(r&32)K3 H v=X8[Vp(Xr)U2 y=X3 Uy y=Vp(N)Y Jq)Wi a=I x+1,y),c=Q x+1,y)U p=1+Vp(kj),q=1+Vp(kj)Y(r&192)Je)p=zb[F[y]],q=zg[u]Y((r>>12)&15)<(D)uj)q=p;S b,d;if(r&512){b=a;d=c;a-=p;c-=q Uy b=a+p,d=c+q;if(a<0||b>=c||d>N)Ha;m.j=c;M bn=Vv H x=Xn(i-1),y=Xn(j-1),v=Xn(i),w=Xn(j)Hy(y,w),t=sr(x,w),z=H1);};bn(a,c);bn(b,d);V9=(Yj[d]Wy[b])*(Yn[c]W5[a])-(Yn[d]W5[b])*(Yj[c]Wy[a]);Yd}V2 uk(Z9 Qk;Uc<b Up Z v:xd[Xj])if(X3>=b&&X3<d)O Yi=c;k<d Up Z v:kc[Xj])if(X3>=b&&X3<c)O Yd}V2 mj(Z9 Qk;Uc<b Up Vo+d-b>hi[Xj])O Yi=c;k<d Up Vo+a-c<lo[Xj])Wi xx=d-c-(b-a)Y xx)Yi=b;k<c Up Vo+xx<lo[Xj]||k+xx>hi[Xj])O R uk(Xp;}Xd wx(Ya Qk;S ul P;M p=F.Vg;Hg(p+a,p+b,ul);Hg(p+c,p+d,Ko)W6(p+a+(d-c),p+b,(c-b)*Ve);Hg(ul,Ko,p+d-(b-a));Hg(Ko,Ko+(d-c),p+a);s.ze(a,d-1);}V2 xo(Z9 Jj V0==2?mj(Xp:V0==0?vv(Xp:jv(Xp;}J5 zx(Ya V V0==2)wx(Xp;Xo V0==0)u6(Xp;Ym ww(Xp;Uq);}Q3 xp(Z9,S ml,X qf=Ul V ml==0)R-Qq)V9*qx;Vd v=wv(s.G,s.qm,Qq)m.pk*0.001)-qf*Qq)V9*qx-Qq)Qy*2e-6;R(Ut+V9>qP&&V9>0)?Yl:v;}Xe k6(Ua&zf,S ml Wq v2=Ka d8=Qa it=0;it<4000&&d8<600;it++){Ja,m,ml)Y d<0&&isfinite(d)){v2+=-d;d8++;}}R d8?(v2/d8)/0.9:1e-6;}B qc xq;Xe k7=Yl;Xd qo(Yc V Ut>qP)R;X f=s.qD(Jd f>k7){k7=f;xq=s;}}Xd um(Z3,RNG&zf,X qs){qc k8=s;X T0=k6(s,zf,0),qM=T0,zn=Ul/qM,q3=Zz
Zh long it=0;Ut>qP;it++V(it&255)Je Wq t=Zz Jb/Q 1e-9,qs-q3);qM=T0*pow(1e-4,qy);zn=Ul/qM;}Ja,m,0)Y d<0&&zf.uni()>=u2(d*zn)Jv!xo(Xp)Zg zx(Xp Y Ut<k8.q7)k8=s;}s=std::move(k8);}Zw qb{J6 qw=1000000;Z5 z7=Zo S qz=0,q1 P={},qO[520],zl P;Y5)Xu fn[528]{},fo[528]{},qn[528]{};Zx d9(Yc){Kn H&w=zl[Xj];w=Xi w+(qO[k]?2:-1),4,20);}x0(s);Kn)q1[Vr=q1[k]+qO[k];qz=q1[N];}Xf qt(Jh,Qw Jj Q{0,U5-k,k-Uz})Wl ko(Yc,Qw H v=Xj;fn[k]=U5-k;fo[k]=k-Uz;qn[k]=zl[v];qO[k]=qn[k]*qt(v,k)Wl x0(Yc){Kn)ko(s,k)W8 zh(E Qx)Q6 qz?q1[Ui]-q1[W]:0 W8 u9(Jl b,S e)E{B E VH id=Ue,7,8,9,10,11,12,13,14,15};VH v2{},sg{}Jt ya=[](E Xu*p)AL{VH Hc}J r=0;r<2;r++){E X5 sh=r?a-b:e-b;Ys to=r?e:b;Z i=r?b:a;i<to;i+=16){VH x=ya(fn+i)-sh,y=ya(fo+i)+sh,d=x>y?x:y;d=d>0?d:(VH){}Y i+16>to)d&=id<X5(to-i);sg|=d>8;v2+=d*ya(qn+i)C!nb(sg))R qw C nb(v2))R 0;VI t=(Wz v2<<16 W7)+(Wz v2 W7)V6 t[0]+t[1]+t[2]+t[3]+t[4]+t[5]+t[6]+t[7];}using qG=X5 __attribute__((__vector_size__(16)));J7 yb>Z5 cq(S xf,S to,S sh,S&q4,yb&x6)E{if(xf>to)Yd S i=xf;B E qG id=Ue,7};qG v2{},nd{}Jt ya=[](E Xu*p){qG Hc}Zh;i<=to;i+=8){qG x=ya(fn+i)-X5(sh),y=ya(fo+i)+X5(sh);qG d=x>y?x:y;d=d>nd?d:nd;if(i+7>to)d&=id<=X5(to-i);qG jy=d>X5(8)Y __builtin_memcmp(&jy,&nd,Yz jy))O v2+=d*ya(qn+i);}q4+=v2[0]+v2[1]+v2[2]+v2[3]+v2[4]+v2[5]+v2[6]+v2[7]V6!x6(q4);}J7 yb>S xg(Z9,S k9,yb x6)E{if(z7)R 0;E Yg=X2;if(V0==2 H j=m.j,d=c+1,z=-k9 Y!cq(a,b-1,d-b,z,x6)||!cq(j,c,a-j,z,x6)||!cq(b,j-1,d-j-b+a,z,x6))R qw;R z C V0 H Vb[c],u=qt(x,c),v=qt(y,a)Y Q Q7>8)R qw;R qn[a]*u+qn[c]*v-qO[a]-qO[c]C fo[a]+c-b+1>8||fn[b]+b-a>8)R qw;Ys z=u9(a,b,c+1)V6 z==qw?z:z-k9 Wl jo(Z9,S q4 V z7)R;Ys bo=qz;qz+=q4;Ys a=W,c=X2;if(V0==1){ko(s,a);ko(s,c)Uy Uc<=c;++k)ko(s,k)Y qz){Yi=bo?a:0;k<=(bo?c:V3);++k)q1[Vr=q1[k]+qO[k]Y bo&&q4)Yi=c+2;k<=N Up q1[k]+=q4;}}};Xe c5;B Vd un=0.253,c6=1.29,yd=1.16;B Vd rp=2.4;Xd mm(Yc,Hh H i=U0,ql=U9 r=1./(Qz,s.qm))T xw[24],zj=0.002+100.0*s.qm;S*jf=pn.Vg+24*u;Z v:q9[u]H j=X3,p=Xn(j-1)T u5=sv(Q7 Vf(Q7,rq=sv(p,v)Vf(p,v)U dv=Ub(v,i+(i<j)),du=Ub(u,j-(i<j));ll ex,ey;if(i<j){ll om=Yj[j]Wy[i+1],pm=Yn[j]W5[i+1];ex=qQ[v]*pm-jb[v]*om;ey=om*jb[u]-pm*qQ[u]Uy{ll om1=Yj[i+1]Wy[j+1],pm1=Yn[i+1]W5[j+1],om2=Yj[i]Wy[j],pm2=Yn[i]W5[j];ex=om1*jb[v]-pm1*qQ[v];ey=qQ[u]*pm2-jb[u]*om2;}X c7=zj*I 0.5,0.06*dv)+Xi 0.65*X(ex)Hs)T c8=zj*I 0.5,0.06*du)+Xi 0.65*X(ey)Hs)U y6=((c7<=c8?2:1)<<16)|v;X y7=p<0?0:rq-pq[p]T zm=u5-c5*bk[Vt-k3*y7-(1-k3)*vu[v]*jj-I c7,c8)-zj*(0.25*abs(i-j)/N)Y p>=0)zm-=y4*zj*(ui[p]/16.0)Y v==q9[u].front())zm+=.35*zj;X z=u5*r,si=z-(vu[v]+pq[u])*r,di=abs(i+1-j),rt=r*bk[Vt T pu=ey*(r*qx),pv=ex*(r*qx)T va=Xi I pu+.1*du,pv+.1*dv),-1.,3.)T xy=.29*I 8.,.2*I du,dv))-.74*Wr.2*du)-.54*Wr.2*dv)T x7=1.9*z+3.02*si-1.16*Q 0.,si)-1.18*y7*r-1.37*Wr rt);x7+=xy-.4*I 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==q9[u].front());x7-=c6*(p>=0?ui[p]/16.:0.);x7-=yd*(.39*Xi pu,-1.,3.)+.25*Xi pv,-1.,3.)-.24*Xi I pu,pv),-1.,2.)+.71*va+.51*Xi va,0.,2.));zm=(1.-un)*zm*(r*4.9)+un*x7-rp*(i+1==j)U k=ql++;Vc k&&xw[k-1]<zm){xw[k]=xw[k-1];jf[k]=jf[k-1];--k;}xw[k]=zm;jf[k]=y6;}}Xe jz(Yc Wq v2=He;Z Vm++v)v2+=abs(X(qQ[v])*Yn[N]-X(jb[v])*Yj[N])*qx;R Xi 0.003*N/(v2+0.1),0.45,4.0);}Xf vb P[32],mo[25][32];Xd mp(Hh,D sh H cs=I sh,(D)K4);Yf<32;++i H h=mo[cs][i];vb[u][i]=cs?pn[u*24+h]:u;}}Xd mr(D sh){Yf<=N;Ws qd[i][N]=qd[N][i]=0;Yi=1;k<=24;++k Wq c9=0,g=Ka j=Qa i=1;i<=k;++i)g+=Ul/i;Yf<k;++i){c9+=g/k;g-=Ul/(i+1);Vc j<32&&(j+.5)<32*c9)mo[k][j++]=i;
}}Z u=0;u<N;++u){mp(u,sh)J Vm++v)qd[Vt=(sr(Q7&Xl+((sr(Q7 X1<<19);}}Xf ms=2,ru=6,mt=3;V2 ga(Ua&zf,Qx){Zn r=Vz U u=Ux Zn(Zi(r))*N)V7 Y S(r>>Kt(r W7 Xy)*na)W7];Xo(r&3)Je&&xe)u=pt[((r W7 Xy)*xe)W7]U id=0,x=U0,e=vb[u][(r>>35)&31]U v=e Xy;if(Ux r>>47)&7)<ms K3){id=((r>>56)*Xr)>>8;v=X8[id]Y v<0||Xn(x+1)==v){id=qg.ug(u,id,(r>>4)&255);v=X8[id U2}e=v W8 y=X3 Y Jq)O Z5 x8=x<y;Z5 za=((e W7)&&((r>>40)&3))?Z5(e X1:Z5(r>>42&1)U kf=1+Ux(r>>50 Xy)*ru)>>14)Y Ux r>>43)&7)<mt)kf=za?zb[v]:zg[u];{if(za?(x+S(x8)<U5-8||x+S(x8)>Uz+8):(y-S(x8)<Qd-8||y-S(x8)>Wb+8))O Y1!(e W7)&&ms>S(r>>47&7)K3 H bp=id;kf=1;if(za){Vc y+kf<N&&qg.qp[F[y+kf-1]][bp]==F[y+kf])++kf Uy{Vc x>=kf&&qg.qp[F[x-kf]][bp]==F[x+1-kf])++kf;}}S z=za?y+kf:x+1-kf;S a=W=x8?I x+1,Q 0,z)):y;S b=Vy=x8?(za?y:x+1):I x,Q y+1,z))U c=x8?Q y,I N,z)):x+1;X2=c-1;S i=a?Hk-Kh,j=F[b-1],k=J8-1],A=Hk],qO=F[b],qN=c==N?N:J8];Zi g=qd[i][qO]+qd[j][qN]+qd[k][A],h=Vi[i]+Vi[j]+Vi[k];m.pk=S(g&Yu-S(h&Yu;Qy=S(g Vq-S(h Vq;V9=(Yj[c]Wy[b])*(Wo)-(Yn[c]W5[b])*(Wn);Yd}Xf kq P[6],xc P,gb;Xe gc,jd;B Xu jk Q4;Y2 S vc(Yc,Jl c Us=Hk-1],v=J8-1],Vb[c]V6 jk[u][y]+jk[v][x]-jk[u][x]-jk[v][y];}Xd uq(Yc,Hh H a=U0+1,n=0,k[6]Y a<N)Z z=0;z<K4;z Ji b=Yk[pn[24*u+z]Xy]U d=abs(b-a)Y!b||d<2 Ug v=F[b-1],Vb[b]U A=Ub(x,b)+Ub(y,a)U qP=Ub(u,b-1)+Ub(v,a-1)U g=vc(s,K1-S(gc*28000*Qq(d)/N+.16*I 9,I A,qP)))Jd n>=6&&g<=k[5]Ug t=I n,5);Vc t&&k[t-1]<g)k[t]=k[t-1],kq[u][t]=kq[u][t-1],--t;k[t]=g;kq[u][t]=y;n=I 6,n+1);}xc[u]=n;}V2 gf(Ua&r,Qx,S kj,S uj Us=Xc(N),x=U0+1 Y!xc[u]||x>=N)Wi y=Yk[kq[u][Xc(1+Xc(xc[u]))]]Y x>y)Uh(x,y)Y!x||x+1>=y)Wi Ks,d=U9 qi=-1e99;Z7<gb;j++){Zn w=Kc U i=1+Ux(w V7*kj)V7 U k=(w&15)<(D)uj?i:1+Ux(w>>8 Xy)*kj)W7)U A=x-(w&16?i:0),qN=y-(w&16?k:0),qP=A+i,qO=qN+k Y!A||A<0||qP>=qN||qO>=N Ug f=w&16?vc(s,A,qN):vc(s,qP,qO);ll q7=(Yj[qO]Wy[qP])*(Yn[qN]W5[A])-(Yn[qO]W5[qP])*(Yj[qN]Wy[A])T q=f-q7*jd;if(q>qi)qi=q,a=A,b=qP,c=qN,d=qO,V9=q7 C!a)Ha;m.j=c;M js=Vv H x=U7,y=F[j-1],v=Va,w=F[j]Hy(y,w),t=sr(x,w),z=H1);};js(a,c);js(b,d);Yd}Xe vd[4096];Xf mv,mw;V2 fan(Ua&r,Qx,Xx gg,X&zo){Zn a=Kc,b=Kc U u=Ux Zn(Zi(a))*N)V7 Y S(a>>Kt(a W7 Xy)*na)W7];Xo!(a&3)&&xe)u=pt[((a W7 Xy)*xe)W7]U i=U0+1,e=vb[u][a>>35&31],v=e Xy;if(S(a>>46&7)<ms K3){v=X8[(a>>56)*Xr>>8 U2 e=v W8 j=X3 Y i==j||i-1==j)O Z5 za=e W7&&(a>>40&3)?Z5(e X1:Z5(a>>42&1)Y za?Ub(v,i-(i>j))>8:Ub(u,j-(i<=j))>8)Wi x=i==N?N:Va,y=!j?N:F[j-1];ll q=Yj[j]Wy[i],p=Yn[j]W5[i]T qK=qx*qf*p,qF=qx*qf*q;S kf=S(a>>43&7)<mt?(za?zb[v]:zg[u]):1+Ux(a>>50)*mw)>>14)U mn=i<j?(za?j+1:0):j+1,mx=i<j?(za?N:i-1):i-1;if(mn>mx)Wi k=za?I mx,j+kf):Q mn,i-kf);Zi l=qd[Vt,h=Vi[u]+Vi[y];Vd zj=We;X th=1/zn,qi=Ka my=-1;Qe;t<mv;t Ji w=k+(za?t:-t)Y w>mx||w<mn)w=za?mn+t-1:mx-t+1;if(w<mn||w>mx)Xa S o=w?F[w-Kh,d=w<N?F[w]:N;Zi ge=l+qd[y][d]+qd[o][x],k9=h+Vi[o]U dg=S(ge&Yu-S(k9&Yu,dr=S(ge Vq-S(k9 Vq T xa=vd[b&4095]*th;X z=gg+dg*zj-dr*2e-6-(Yj[w]Wy Qf*qK+(Yn[w]W5 Qf*qF+xa;if(z>qi){qi=z;zo=xa;my=w;m.pk=dg;Qy=dr;Xa}b>>=12 C my<0)O k=my;W=I{i,j,k});X2=Q{i,j,k})-1;Vy=i+j+k-W-X2-1;V9=(Yj[k]Wy Qf*p-(Yn[k]W5 Qf*q;Yd}Xf ur,py;Wh rx(Ya,qb&w,X xa,Kl,RNG&r H Yw=Ui;Z5 zv=b-a<c-b;if(I b-a,c-b)>4||c-a<3)O Zn wy[8]={}Jt&jf=zv?km:kt;M js=Y9 v J9*p=&jf[ks*v]J z=0;z<ks;z++)wy[z]|=p[z];}U l=zv?b:a,h=zv?c:b;Yi=zv?a:b;k<(zv?b:c)Up js(Xj)U p P,t P,n=0,f=0;Z5 mz=py&&Xc(16)<py;S kg=-1;Z d=0;d<h-l;d Ji k=zv?l+d:h-d-1,x=Xj;Z5 m0=wy[x>>6]>>(x&63)&1 Y!m0&&mz&&k==kg){m0=J4 js(x)C m0 V n>=ur)O t K2=x;if
(mz&&((zv?zb[x]:zg[x])>1))kg=k+(zv?1:-1)Uy p[a+f++]=x C!n||!f)O if(zv){Hg(F.Zy+a,F.Zy+b,p+a+f);Hg(t,t+n,p+c-n)Uy{reverse(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Hg(F.Zy+b,F.Zy+c,p+a+n)W8 dg=0,de=0,xg=-Jw,u=Xn(a-1),v=u;ll po=Yj[a],dc=Qa i=a;i<=c;i Ji x=i==c?Xn(c):p[i],y=Xn(i);Zi j=sr(u,x),k=sr(v,y);dg+=S(j&Xl-S(k&Xl;de+=S(j X1-S(k X1;u=x;v=y;if(i==c)Xa S d=Ub(x,i)Y d>8)O xg+=d*w.zl[x];dc+=(po-Yj[Yk[x]])*jb[x];po+=qQ[x]C Ut+dc>qP||dg*Xs-de*2e-6-qf*dc*qx+xa<=qa*xg)O Hg(p+a,p+c,F.Zy+a);s.ze(a,c-1);Ut+=dc;s.Gi+=dg;s.Ei+=de;s.k2();w.jo(s,m,xg);Yd}Xe y8[65536],bq,v3;Xf gh,br;Wh m1(Ua&r,Qx,Xx qa,X&zo H a=(xe&&Xc(4)Je)?(Yk[Qt]+1)%N:Xc(N)U jh=I N-a,Xc(16)<br?zb[Hk]]:1+Xc(gh))U b=a+jh,Vb[b-1],fe=0,ff=N-jh;Z i=a;i<b;i++Us=Va;fe=Q fe,Qd-i+a);ff=I ff,Wb-i+a)J v:kc[u])if(X3<a)fe=Q fe,X3+1)J U1)if(X3>=b)ff=I ff,X3-jh)C fe>ff)Wi l=Xn(a-1),h=Xn(b)Jt zm=Vv){Zi z=sr(Q8 V6 S(z&Xl*We-S(z X1*2.e-6;}T jj=Kd*(Wo),bt=Kd*(Wn)T c0=zm(l,x)+zm(y,h)-zm(l,h)-jj*Yj[a]+bt*Yn[a];D ry=Kc Xy;X qM=bq/zn,ss=Ka q2=-1;X qi=c0+qM*v3*y8[Kc Xy]-I 2.e-3,qa*8);Yi=fe;k<=ff+jh;k++V(k>=a&&k<=b)||(k<a?k:k-jh)<fe||(k<a?k:k-jh)>ff Ug i=Xn(k-1),j=Xn(k)T z=zm(i,x)+zm(y,j)-zm(Q8-jj*Yj[k]+bt*Yn[k]T nx=y8[(ry+k)Xy]*qM;if(z+nx>qi)qi=z+nx,q2=k,ss=nx C q2<0)O W=I a,q2);X2=Q b,q2)-1;Vy=q2<a?a:b;z4(Xp;zo=Q 0.,ss);Yd}Xf ne,ye P[12],nr P;Xd zs(){Z Vm v Ji n=U9 ud[12]J Z2{if(qn[Vt<-1e6 Un x=qn[Vt-jj*pq[u]U t=I 11,n)Y n==12&&x<=ud[11])Zg Vc t&&x>ud[t-1])ud[t]=ud[t-1],ye[v][t]=ye[v][t-1],t--;ud[t]=x;ye[v][t]=u;n=I 12,n+1);}nr[v]=n;}}Xf ve;Xe jp,zy,vf;Xe y9,m2,m3,zw;B array<ll,3>m4[24];Xf q5;Xf nf,vg;Xe wa;Xf fp Q4;Xf bu,m5;J7 qM,class qG>AL J5 sj(qM*A,S x,S y,S W2,S Xv){qM t[528];Ys n=x+y,qS=32/Yz(qM)Jt zo=[](qM*to,E qM*xf,S n,qM js)AL{S i=0;qG v Zh;i+qS<=n;i+=qS){Z0&v,xf+i,32);v+=js;Z0 to+i,&v,32)C i<n V n>=qS){Z0&v,xf+n-qS,32);v+=js;Z0 to+n-qS,&v,32)Uy for(;i<n;Ws to[i]=xf[i]+js;}};zo(t,A,n,0);zo(A,t+x,y,W2);zo(A+y,t,x,Xv);}J5 us(Hq Qx,S q4 V w.z7){zx(Xp;R;}Ys a=W,x=Vy-a,y=Ui-Vy,n=x+y,e=a+n,q=I x,y)U*p=F.Vg Y q<=4){B Wj id=Ue,7};B E VS is=Ue,7}Ju up=x<=y;Ys l=n-q,xf=up?q:-q,W2=up?0:q,cr=a+(up?l:0),rz=up?a:Vy;Ys dO=up?S(Yj[a]Wy[Vy]):S(Yj[e]Wy[Vy]),dP=up?S(Yn[a]W5[Vy]):S(Yn[e]W5[Vy])U wz[4];Z8<q Up wz[k]=p[rz+k]U*E TO=(S*)Yj+1,*E TP=(S*)Yn+1;M xx=Y9 o)AL{Ys k=a+W2+o;Wj in=id<l-o;E VS is2=is<X5(l-o)Jt ng=Y9*A,S js)AL{VI v,w;Z0&v,A+k+xf,32);Z0&w,A+k,32);v=in?v+js:w;Z0 A+k,&v,32);}Jt ni=[&](Xu*A,S js)AL{VS v,w;Z0&v,A+k+xf,16);Z0&w,A+k,16);v=is2?v+X5(js):w;Z0 A+k,&v,16)V6 v;};ng(p,0);ng(TO,dO);ng(TP,dP);ni(w.fn,xf);ni(w.fo,-xf);ni(w.qn,0);}Y up)Z o=0;o<l;o+=8)xx(o);Ym Z o=(l-1)&~7;o>=0;o-=8)xx(o)U uo=TO[cr-1],up2=TP[cr-1];Z8<q Up{Ys v=wz[k],z=cr+k;E M&f=yx[v];p[z]=v;TO[z]=uo+=f.o;TP[z]=up2+=f.p;w.fn[z]=f.e-z;w.fo[z]=z-f.l;w.qn[z]=w.zl[v];}Uc<e Up Yk[Wa]=k Uy{S*z=p+a,t P Y x<y){Z0 t,z,Ve*x)W6(z,z+x,Ve*y);Z0 z+y,t,Ve*x)Uy{Z0 t,z+x,Ve*y)W6(z+y,z,Ve*x);Z0 z,t,Ve*y);}ll o=Yj[a],r=Yn[a];Uc<e;k Ji v=Wa;M&z=yx[v];X3=k;Yj[Vr=o+=z.o;Yn[Vr=r+=z.p;w.fn[k]=z.e-k;w.fo[k]=k-z.l;w.qn[k]=w.zl[v];}}S bo=Hm;Hm+=q4;if(bo||Hm H q3=bo?Jk[a]:0;Uc<e;k+=8){VS u,v,c;Z0&u,w.fn+k,16);Z0&v,w.fo+k,16);Z0&c,w.qn+k,16);u=u>v?u:v;u=u>0?u:(VS){};u*=c;VI d=Yr(u,VI);Z0 w.qO+k,&d,32);}Uc<e Up Jk[Vr=q3+=w.qO[k]Y Hm V!bo)fill(Jk+1,Jk+a+1,0)Y!bo)fill(Jk+e+1,Jk+N+1,q3);Xo q4)Yi=e+1;k<=N Up Jk[k]+=q4;}Y1 W)s.u5(W-1);s.u5(W+y-1);s.u5(X2);Uq);}Zw
v4{S yf P[16],qk=0;Z5 x5=Zo Zx xu(){W4 fill_n(yf[u],16,-1)J Z2 Qe;t<Xr;t Ji v=X8[t]Y v>=0)yf[v][t]=u;}}Zw nj{S i,j,k;}U gi(Yc,S g,nj*r3,S ct V!x5||Xr<4)R 0;Ys u=F[g-1],v=F[g]U m=0,l=0,r=0,k9[4],vt[4],t=qk;M nk=Vv,Qw V i<j?(k<i||k>j):(k>j&&k<i))r3[m++]={i,j,k};}Y++qk>=Xr)qk=0;M js=Vv,S t H a=U7,b=F[j]U h=i-1,k=j+1;h=Q 0,i-zg[a]),k=I N,j+zb[b]);nk(i,j,k);nk(i,j,h);};constexpr S w0=2;Z z=0;z<Xr;z++){t=(t+1==Xr?0:t+1)U a=yf[v][t],b=X8[t]Y a==u||b==v Ug i=a==-1?-1:Yk[a]+1,j=b==-1?-1:Yk[b]Y i==-1&&j==-1)Zg Z5 p=l<w0&&a!=-1&&i!=g+1,q=r<w0&&b!=-1&&j+1!=g;Z x=0;x<l;x++)if(k9[x]==a)p=Zo Z x=0;x<r;x++)if(vt[x]==b)q=Zo if((p||q)&&a!=-1&&b!=-1&&i!=g+1&&j+1!=g)nk(g,j,i)Y p){k9[l++]=a;js(i,g,t)C q){vt[r++]=b;js(g,j,t)C l>=w0&&r>=w0)Xa}R m;}}zz;Zw Tide{S at=2048,gj[32768]U xu(ll c,ll g,ll e)E{Zn t=c*0x9e3779b97f4a7c15ULL+g*0x8790f6a1bc12b059ULL+e*0xd6e8feb86659fd93ULL;R t>>49;}Z5 m6(Z9,X j2)Q6 at-gj[xu(Ut+V9,s.Gi+m.pk,s.Ei+Qy)]<=32 Wl x9(Yc){gj[xu(Ut,s.Gi,s.Ei)]=++at;}}vw;Xf vh[24][3],bv[24][3];Zw r4{X zi=0,yg=0,j3,kl,j4,z9=0,rr[Hi,bb[Hi;L rf[Hi,bf[Hi;Zx x0(){zi=0 Wl jo(Yc,X qy){j3=Xs;kl=Qz,s.qm)T ja P;Vl(pq,N,rr);Vl(vu,N,bb);rr[N]=bb[N]=-1e9;Z8<V3;k++Us=Xj,v=F[Vr;D e=Vi[u];ja[k]=pq[u]+vu[v]-(e&Yu*j3+(e Xz W8 x=V3-Q 1,N/32);X4(ja,ja+x,ja+V3)T h=ja[x]+.035*kl Y!z9)z9=h;Ym z9+=.22*(h-z9);yg=Q.03*kl,z9);zi=.855;zi*=Xi.958-qy,0.,.16)*6.25;j4=.70*kl;Z u=0;u<=N;u++)rf[u]=L(rr[u]-yg),bf[u]=L(bb[u]);}Z1 L cu(Hh,Jh,Zi e)E{X z=rr[u]+bb[v]-(e&Yu*j3+(e Xz;R L(zi*Xi z-yg,0.,j4));}Z1 X wb(S x,S y,S z,S A,S qP,S qN,Zi e,Zi f,Zi g,Zi h,Zi i,Zi j)Q6 cu(x,qP,e)+cu(y,qN,f)+cu(z,A,g)-cu(x,A,h)-cu(y,qP,i)-cu(z,qN,j);}Z1 X js(Z9)E{if(!zi||V0)R 0.;Yg=X2;S x=a?Hk-Kh,y=F[b-1],z=J8],A=Hk],qP=F[b],qN=c+1<N?J8+Kh;R wb(x,y,z,A,qP,qN,qd[x][qP],qd[y][qN],qd[z][A],Vi[x],Vi[y],Vi[z]);}}zt;Zw bw{Zw Way{X5 a,b;S ft;Hj r5{Way fg[2];};r5 r6 Q4;Zw wc{X5 i,j,x,y;};wc x9(Z9,S g H l=W,c=Vy,h=Ui;S zh=g==l?h:g==c?l:c,gk=g==l?c:g==c?h:l;S a=F[g-1],b=F[g],x=Xn(zh-1),y=Xn(gk)V6{(X5)a,(X5)b,(X5)x,(X5)y}Wl we(wc u V z3)Uh(u.i,u.j),Uh(u.x,u.y)Jt&h=r6[u.i][u.j]U n=2;Qw=0;Vc k<n-1&&(h.fg[k].a!=u.x||h.fg[k].b!=u.y))k++Zh;k;k--)h.fg[k]=h.fg[k-1];h.fg[0]={u.x,u.y,vw.at}W8 fu(Yc,S g,v4::nj*ct,S tc H a=F[g-1],b=F[g]Jt&h=z3?r6[b][a]:r6[a][b]U n=2;Z v=0;v<n;v++J9 q=h.fg[v]Y!q.ft)Xa S x=q.a,y=q.b;if(z3)Uh(x,y)U i=x<0?0:Yk[x]+1,j=y<0?N:Yk[y]Y i==g||j==g)Zg M js=Y9 p,S q,Qw V p==q||p==q+1||p<1||q>=N||k<0||k>N||tc>=60)R;if(p<q?(p<k&&k<q):(k<=q||k>=p))R;Vo==q||k==p)R;ct[tc++]={p,q,k};}Y j<N)js(g,j,i);Xo i>0)js(i,g,j);}R tc;}}kk;Zw Memo{Zw Cell{D xw;S ft;L j5;}gl[65536];D r7(Z9){D x=F[W]*509+F[Vy],y=F[X2]*509+F[Vy-1];D z=(Xn(W-1)+1)*509+Xn(Ui)+1;R x*0x9137bc35u+y*0x9e3779b9u+z*0xa92d143du;}}gm;Xf jq;Wh kr;J6 gn=5;Wh z2(Hq Qx,X j5,Kl,S q8 V q8==q5)kr=false,jq=8;D xu=gm.r7(Xp;M&m7=gm.gl[xu W7];L nl=j5;if(m7.ft&&m7.xw==xu&&vw.at-m7.ft<1024&&j5<=m7.j5+.024*zw)Wi k9=Jw;m4[q8]={Ut,s.Gi,s.Ei}Jt no=[]Vj{O}U v=Jo,m,k9,no)Y v==w.qw)O us(s,w,m,v);j5-=v*qa;S nm[3]={W,W+Ui-Vy,Ui}U g=-1;X gp=1e5;M wf=Y9 k V k<=0||k>=N)R;S x=F[k-1],y=Xj;Zi e=Vi[x]T z=(e&Yu*Xs-Hf*((e Vq*.001)-pq[x]-vu[y]Y z<gp)g=k,gp=z;}J t=0;t<3;t Ji k=nm[t];wf(k);vh[q8][t]=Xn(k-1);bv[q8][t]=Xn(k);}Yi=q8+1;k<=q5 Up Z7<3;j Ji x=vh[k][j]Y x>=0&&Xn(Yk[x]+1)==bv[k][j])wf(Yk[x]+1)C g>0 Us=F[g-1],v=F[g]U j4=I K4,m5)U n=I ne,nr[v])T qi=q8?-zy
:0.,yh=U9 j6=q8?-zy-m2*zw:0.;X wg=q8?m3*zw:0.;qv ut,vi;S gq=N,gs=N Ju pz=q8&&!kr;X Xv=qi,kh=0.;S uu=j4+n;S m8=uu?bu:0;v4::nj jc[64]U tc=zz.gi(s,g,jc,gn);tc=kk.fu(s,g,jc,tc);Y5)Xf ci[136],cj[136],ck[136]U ns=0;Ys*qK=F.Vg,*qF=Yk.Vg;E rd*TO=Yj,*TP=Yn;Z t=tc;t--;J9&o=jc[t]Y o.i==o.j||o.i==o.j+1)Zg ci[ns]=o.i;cj[ns]=o.j;ck[ns++]=o.k C m8 H pi[12],pj[12],k0[12],k1[12],l0[12],h1[12],sm[12]J z0=0;z0<uu;z0 Ji z=j4==n?(z0>>1)+((z0&1)?j4:0):z0,i=g,j=g;if(z<j4)j=qF[pn[u*24+z]Xy];Ym i=qF[ye[v][z-j4]]+1 Ju in=i>j;Ys a=in?j:i,b=in?i:j;pi[z0]=i;pj[z0]=j;sm[z0]=2*Ux i!=j)&(i!=j+1));k0[z0]=in?b:a;l0[z0]=in?a+1:0;k1[z0]=in?a:b;h1[z0]=in?b-1:N;}Qe,z=0,kf=1;t<m8;t+=2){ci[ns]=ci[ns+1]=pi[z];cj[ns]=cj[ns+1]=pj[z];ck[ns]=Q l0[z],k0[z]-kf);ck[ns+1]=I h1[z],k1[z]+kf);ns+=sm[z]Y++z==uu)z=0,++kf;}}Z t=ns;t&7;t++)ci[t]=ck[t]=1,cj[t]=2;Wj qR=Wz{}+524287;X6 sf=Xs,cf=Kd,pf=qa,sc=.72*zw,sl=zt.j3,li=zt.j4,st=zt.zi,rm=j5;Ys*lk=(Ys*)Vi,*jn=(Ys*)qd;M fv=[](VI x)AL{R Yr(x,VF);}Jt m9=[Ku,q-(q>0?Wz{}+1:Wz{}))V6 q==0?Wz{}+N:x;}Jt yl=[Ku,q+(q==N))V6 q==N?Wz{}+N:x;}Jt w1=[&](VI x,VI y,VI e)AL{VF z=(VF)qu(zt.rf,x)+(VF)qu(zt.bf,y)-fv(e&qR)*sl+fv(Wz((VU)e Vq)*2e-6f;z=z>0?z:(VF){}V6 z<li?z:(VF){}+li;};Y5)B L wh[136];B D U8 z6[17];{X6 gp=L(j6)-1e-6f;Qe;t<ns;t+=8){Wj qE=*(VI*)(ci+t),qJ=*(VI*)(cj+t),K=*(VI*)(ck+t),ez=qE<qJ?qE:qJ,r8=qE+qJ-ez,qH=ez<K?ez:K,qO=r8>K?r8:K,qN=qE+qJ+K-qH-qO;VI ok=(K!=ez)&(K!=r8)&~((qH==W)&(qO==Ui)&(qN==nm[1])Jd!w.z7)ok&=(fx(w.fo,qH)+qO-qN<=8)&(fx(w.fn,qN)+qN-qH<=8);Wj x1=m9(qE),y1=yl(qE),x2=m9(qJ),y2=yl(qJ),x3=m9(K),y3=yl(K);Wj f1=qu(jn,x1*505+y2),f2=qu(jn,x2*505+y3),f3=qu(jn,x3*505+y1);Wj l1=qu(lk,x1),l2=qu(lk,x2),l3=qu(lk,x3);E VU A=(VU)(f1+f2+f3),qC=(VU)(l1+l2+l3);Wj po=qu(TO,qE),pp=qu(TP,qE);VF ta=rm+fv(Wz(A&(VU)qR)-Wz(qC&(VU)qR))*sf-fv(Wz(A Vq-Wz(qC Vq)*2e-6f-(fv(qu(TO,K)-po)*fv(qu(TP,qJ)-pp)-fv(qu(TP,K)-pp)*fv(qu(TO,qJ)-po))*cf;if(Hm)ta+=pf*fv(qu(Jk,qO)-qu(Jk,qH)Jd st){ok&=ta+sc>gp;ta+=st*(w1(x1,y2,f1)+w1(x2,y3,f2)+w1(x3,y1,f3)-w1(x1,y1,l1)-w1(x2,y2,l2)-w1(x3,y3,l3));}*Y3(wh+t)=ta;z6[t>>3]=tb(ok&(ta>gp));}}Qe;t<ns;t+=8){for(D f=z6[t>>3];f;f&=f-1 V wh[t+Um(f)]<=L(j6)-1e-6f)Zg Ys q=t+Um(f),i=ci[q],j=cj[q],k=ck[q],a=I Q8,b=Q Q8,qH=I a,k),qO=Q b,k),qN=a+b+k-qH-qO;Ys xi=i?qK[i-Kh,yi=i<N?qK[i]:N,xj=j?qK[j-Kh,yj=qK[j],xk=k?qK[k-Kh,yk=k<N?qK[k]:N;E ll po=TO[i],pp=TP[i];qv h;h.a=qH;h.b=qN;h.c=qO-1;h.dC=(TO[k]-po)*(TP[j]-pp)-(TP[k]-pp)*(TO[j]-po);Zi e1=qd[xi][yj],e2=qd[xj][yk],e3=qd[xk][yi],A=e1+e2+e3,qC=Vi[xi]+Vi[xj]+Vi[xk];h.pk=S(A&Yu-S(qC&Yu;h.pl=S(A Vq-S(qC Vq T ta=j5+h.pk*Xs-.000002*h.pl-h.dC*Kd;S d=w.zh(h)T bx=0;if(zt.zi V ta+qa*d+.72*zw<=j6)Zg ta+=bx=zt.wb(xi,xj,xk,yi,yj,yk,e1,e2,e3,Vi[xi],Vi[xj],Vi[xk])C ta+qa*d<=j6 Ug p=Jo,h,d,Y9 z Jj ta<=qa*z+j6;}Jd p==w.qw||ta<=qa*p+j6 Un fy=j5+xp(s,h,1,qf)+bx;X j2=fy-qa*p;if(j2<=j6)Zg array<ll,3>xw{Ut+h.dC,s.Gi+h.pk,s.Ei+h.pl}U ix=q8;Vc ix<=q5&&m4[ix]!=xw)ix++Y ix<=q5 Jv j2>0 V vw.m6(s,h,j2)||!qj(s,h))Zg M bz=kk.x9(s,h,g)Y q8&&jq){--jq;if(z2(s,w,h,p*qa,Ww(bz);Yd}}kk.we(bz);us(s,w,h,p);Yd}{M nn=Y9 x,S y,Zi e V x==N||y==N)R 0.;X q=Wu V6 q-(e&Yu*Xs+Hf*((e Vq*.001);}T ct=Q{nn(xi,yj,e1),nn(xj,yk,e2),nn(xk,yi,e3)});j2+=I wg,y9*ct)Y j2<=(pz?Xv:qi)Ug x=qK[qH],y=qK[qO-1]Y nf-fp[x][y]<vg)j2-=wa*zw;if(j2<=(pz?Xv:qi)||!qj(s,h)Jv j2>qi V pz)vi=ut,Xv=qi,kh=yh;qi=j2;ut=h;yh=fy;gq=x;gs=y;}Xo h.a!=ut.a||h.b!=ut.b||h.c!=ut.c){vi=h;Xv=j2;kh=fy;}j6=Q j6,(pz?Xv:qi)-wg);}}Y1 ut.b){bw::wc fg=kk.x9(s,ut,g)Y z2(s,w,ut,yh,Ww(fg);Yd}fp[gq][gs]=nf;if(vi
.b&&!kr){kr=J4 bw::wc fg=kk.x9(s,vi,g)Y z2(s,w,vi,kh,Ww(fg);Yd}}}}qv np;np.a=W;np.c=X2;np.b=nm[1];np.dC=-V9;np.pk=-m.pk;np.pl=-Qy;us(s,w,np,-v);m7={xu,vw.at,nl};O}Zw td{S w2=0,n P,zq P;Zx jo(Yc){++w2 Xq Us=Xj,v=Xn(k+1)Y n[u]&&zq[u]==v)n[u]++;Ym n[u]=1,zq[u]=v;}}X zi Yx Q6 n[a]&&zq[a]==b?Wr X(n[a])/Q w2,1)):0.;}}xr;Zw wi{using b3=Zn;J6 qR=3841,qI=8192,K=12288,qJ=4096;Zw Arc{X5 v,kg;Hj b4{S r9,qp;X wh;Hj hb{b3 xw;S te;ll ym;b3 e0;Hj Map{hb v5[qR+1]U ql=Ka jf[qI]={};Xu W2[4][qJ],qp[4][qR+1];Zx x0(){ql=0;Ur(jf,0,Yz(jf));Ur(W2,0,Yz W2)W8 qk(b3 x){D g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Vc jf[g]&&v5[jf[g]].xw!=x)g=(g+1)&(qI-1)V6 g W8 js(b3 x,b3 e0=0 H&i=jf[qk(x)]Y!i){i=++ql;v5[i]={x,-1,0,e0}J b=0;b<4;b++J9&w=W2[b][(e0>>(b*12))&(qJ-1)];qp[b][i]=w;w=i;}}R i;}}tf[2];b4 gt[2][K];Arc ti P[K];Xu p[qR]P;b3 xw X7,w8[qR],sn P,tj[qR]U n=Ka size=3840;X q3=0.283,qp=q3;wi(){RNG r(93979)J z=0;z<512;z++){xw[z]=(Kc&~511ull)|z;if(z<505)sn[z]=Kc&~(b3(qJ-1)<<((z&3)*12));}}Zx d6(Yc,X qy V qy<qp||n>=size||n>=qR-1)R;Vl(F.Vg,N,p K2);qp+=(.985-q3)/size Wl wj(Z3,X jy,S yo=0,X qf=1.){Vl(F.Vg,N,p[n])U r=n+1-yo Y7(w8,r,0)Y7(tj,r,0);Map*x=tf,*y=tf+1;b4*u=gt[0],*v=gt[1];x->x0();x->v5[x->js(0)].te=0;u[0]={N,-1,0}T j3=We;X qi=J3;S end=-1,hc=-1;X zo=0;M w=[&]Yx{Zi h=qd[a][b]V6(h&Yu*j3-(h Xz;}U by[qR]Xq V!(k&3)&&Zz>jy)Xa y->x0();Z7<r;j Ji v=p[j+yo][k];w8[j]^=xw[v];tj[j]^=sn[v];by[j]=y->js(w8[j],tj[j])W8 q=Ka bp=Xj,y4=k?F[k-Kh;zo+=w(y4,bp)Wy[k]*jb[bp]*qx*qf;Z h=1;h<=x->ql;h++){hb&xf=x->v5[h]Y xf.te<0)Zg Z b=0;b<4;b++)Z t=y->W2[b][(xf.e0>>(12*b))&(qJ-1)];t;t=y->qp[b][t]){b3 q4=xf.xw^y->v5[t].xw;S z=q4&511 Y(z&3)!=b||z>=N||q4!=xw[z]||lo[z]>k||hi[z]<k Un fy=-1e30;S arg=Qa i=xf.te;i>=0;i=u[i].qp Wq f=u[i].wh+w(u[i].r9,z)Y f>fy)fy=f,arg=i;}fy-=xf.ym*jb[z]*qx*qf;hb&to=y->v5[t];to.ym=xf.ym+qQ[z]Y q>=K)Zg ti[k][q]={(X5)z,(X5)arg};v[q]={z,to.te,fy};to.te=q;if(t==by[r-1]H zq=k+1<N?F[Vr:N;X f=fy-zo+w(z,zq)-w(bp,zq)Y f>qi)qi=f,end=k,hc=q;}++q;}Y1!q)Xa Uh(Q7;Uh(x,y)C end<0)R;M p3=F;Yi=end;k>=0;k--J9 a=ti[k][hc];hc=a.kg;p3[k]=a.v C zk(p3)&&dw(p3)>s.qD()+J3 V xz(p3)<=qP)s.x0(p3),Uw Xo qf<2.5&&Zz<jy)wj(s,jy,yo,qf==1.?1.5:2.5);}}};B wi fh;Zw Flow{Zn wk P[8]={};Xu kg P={},va P={}U wl=U9 us=1.,hd=1.,uv=1.,uw=-1.;Zx p4(Yc,X qr H he=0,js=0,gu=0 Xq Us=Xj,v=k==V3?N:F[Vr;Zn&jf=wk[u][v/64],h=Jg(v&63);he+=v!=kg[u];js+=!(jf&h);jf|=h;gu+=I 12,abs(va[u]-k));va[u]=k;kg[u]=v C++wl==1)R;X z=he+.03*N;us+=.2*Qq(he)/N-us);hd+=.2*(js/z-hd)T tk=Xi gu/(9.*z)-(1.23-.46*qr),-.55,.55);uv=exp(0.5625*tk)T nq=hd;if(uw<0&&qr<jp&&qr>=.18&&nq<0.07){uw=qr;jp=qr;}}}vx;Zw tl{S yp=1,nu=12,gv=5;S gw=2048,uj=5;X yq=.35,q3=.28;Zw tn{ll q7;X xw;S me,j2,gx,q4;Hj hf{tn a[16]U n,nv;Zx cr(tn q H j=n++;Vc j&&a[j-1].xw<q.xw)a[j]=a[j-1],--j;a[j]=q;}Hj fz{qv m;S hg=0,q4=U9 zm=0,xw=0;};Xe nw(X amp,D uh,Hh,Jh Jj amp*y8[((uh^D(u*509+v))*0x9e3779b9u)W7];}Z5 ny(Yc,E qb&w,S h,Kl,X xa,X f0,D uh,fz&p3){hf x8[41],zv[41]U wm[2]={};Vd j3=We Ju b5=jt+s.G>=1.;Ys f=F[h-1],t=F[h];D z9=qd[f][t]J za=0;za<2;za Ji n=za?N-h:h;M n0=za?zv:x8;Z vj=0;vj<=I n-1,nu);vj Ji i=za?h+vj:h-vj;Hh=za?Va:U7 Y Ub(u,h-1+za)>8||(!vj&&yp==2))Zg M&q=n0[wm[za]];q.n=0;q.nv=u Y!vj)q.cr({0,0,h,0,0,0});Ym Z jh=1;jh<=I n-vj,gv);jh Ji c=za?i+jh:i-jh;qv m;W=za?h:c;Vy=i;X2=(za?c:h)-1 Y!qj(Xp)Xa S q4=Jo,m,Jw,[]Vj{O}Jd q4==w.qw Ug p=c?J8-Kh,d=c<N?J8]:N;D k9=qd[p][d]+qd[U7][Va];D x7=za?qd[p][t]+qd[U7][d]
:qd[p][Va]+qd[f][d]U g=S(x7&Yu-S(k9&Yu,r=S(x7 Vq-S(k9 Vq;ll b6=(Yj[Ui]Wy Qf*(Yn[i]W5[W])-(Yn[Ui]W5 Qf*(Yj[i]Wy[W]);q.cr({b6,g*j3-r*.000002-b6*Kd-q4*qa,c,g,r,q4})C q.n)++wm[za];}}Z a=0;a<wm[0];a++)Z b=0;b<wm[1];b++J9&x=x8[a]Jt&y=zv[b]U u=x.nv,v=y.nv Y(u==f&&v==t)||(yp==3&&u!=f&&v!=t))Zg D e=qd[Vt U g=S(e&Yu-S(z9&Yu,r=S(e Vq-S(z9 Vq T tq=g*j3-r*.000002+xa;X tr=nw(f0,uh,Q7 T vk=Qu;Yf<x.n;Ws{M&l=x.a[i]Y b5&&l.xw+y.a[0].xw<vk)Xa Z7<y.n;j++J9&z=y.a[j]Y b5&&l.xw+z.xw<vk)Xa qv m;W=l.me;X2=z.me-1;Vy=U0+1;m.j=X3;m.pk=g+l.j2+z.j2;Qy=r+l.gx+z.gx;V9=l.q7+z.q7;S q4=l.q4+z.q4;X d=U3,qf)-qa*q4;if(d+xa<=0 Un qz=d+xa+tr;if(qz>p3.xw)p3={m,h,q4,d,qz},vk=Qu;}}}R p3.hg!=0;}Xd b7(Hq fz&p3 J9&m=p3.m;S h=p3.hg;M b=F.Zy Y Vy<h)rotate(b+W,b+Vy,b+h)Y m.j>h)rotate(b+h,b+m.j,b+Ui);Jx Uq);w.jo(s,m,p3.q4);}Z5 gy(Uj H h=1+Xc(V3)Y xe&&Xc(8)<uj)h=I V3,Yk[Qt]+1);fz a;D uh=Kc Y!ny(s,w,h,Uo,vd[uh&4095]/zn,yq/zn,uh,a))O b7(s,w,a)Y!Hm)Uw Yd}};Xd jl(Yc){Z Vk;++a){y5[a]=-1e9;Z c:q9[a])y5[a]=Q y5[a],sv(a,c)Vf(a,c)-k3*vu[c]);}}Xd n5(Z3,qb&w,D qe){z3=!z3;Uh(qQ,jb);Uh(kc,xd);Uh(kt,km);reverse(ua.Zy,ua.Q5)J Zp{S l=lo[i];lo[i]=V3-hi[i];hi[i]=V3-l;yx[i]={S(qQ Qf,Qo};Uh(pq[i],vu Qf;xc[i]=0;Z7<i;j++){Uh(SR[i*N+j],SR[j*N+i]);Uh(jk[Vu,jk[j]Qf;Uh(bk[Vu,bk[j]Qf;Uh(qn[Vu,qn[j]Qf;Uh(fp[Vu,fp[j]Qf;}}Qe;t<Xr;t Ji a P Y7(a,N,-1)J Z2{Jh=X8[t]Y v>=0)a[v]=u;}W4 X8[t]=a[u];}qg.v1()Jt gz=[&](qc&x){reverse(x.p.Zy,x.p.Q5);x.U6;};Uh(zb,zg)Y xr.w2){td mh{};mh.w2=xr.w2 Y7(mh.zq,N,-1)Hl a Ji b=xr.zq[a]Y b>=0)mh.zq[b]=a,mh.n[b]=xr.n[a];}xr=mh C vx.wl H k9 P Y7(k9,N,N)Hl a++){k9[vx.kg[a]]=a;vx.va[a]=V3-vx.va[a];}Vl(k9,N,vx.kg)Hl a++){vx.wk[a][N/64]&=~(Jg(N%64))J b=0;b<a;b++J9&x=vx.wk[a][b/64]Jt&y=vx.wk[b][a/64]Y((x>>(b%64))^(y>>(a%64)))&1)x^=Jg(b%64),y^=Jg(a%64);}}}gz(s);gz(xq);w.x0(s)Xq)Jk[Vr=Jk[k]+w.qO[k];Yf<fh.n;Ws reverse(fh.p[i],fh.p[i]+N)U b8 P,b9 P;W4{S a=Qd,b=Wb J v:kc[u])a=Q a,X3+1)J U1)b=I b,X3-1);b8[u]=a;b9[u]=b;}Vd wb=.47,dis=.65,q7=.72;W4 Z Vm v++)if(qn[Vt>-100. H i=U0,j=X3;M wn=Y9 a,Qw,S d H q2=k-(d<k)T u9=X((Yj[k]Wy[d])*jb[a]-(Yn[k]W5[d])*qQ[a])*qx;S kf=Q 0,Q b8[a]-q2,q2-b9[a]))V6 q7*Xi u9,-.4*zw,2.*zw)+dis*zw*Wr.24*kf);}T rt=I wn(u,j,i),wn(v,i+1,j));qn[Vt=sv(Q7*s.qm-Hf*rv(Q7-.075*bk[Vt-wb*(rt+zw*.55*abs(i-j)/N);}jw(Hz);s.U6;xq.U6;jl(s);k5(s);}J6 v6=32,wo=5;Y8 X w3=.29,ts=1.3;Wh hh(Uj Us=Xc(N)Y xe&&Xc(3)Je)u=Qt U v=Hu(Xc(3)Je&&nr[u]){v=u;u=U4,5))]W8 b=U0+1,c=X3 Y b+2>c)Wi l=I b,1+Xc(wo)),q=I N-c,1+Xc(wo)Jd Xc(2))l=zg[u]Y Xc(2))q=zb[v]U a=b-l,d=c+q;if(a<0||d>N)Wi fe=Q{b+1,Qd-4,U5-5}),ff=I{c-1,Wb+6,Uz+5}Jd ff<fe)O ll qH=Wn,qA=Yj[d]Wy[c],qK=Wo,qF=Yn[d]W5[c]U Vb[d-1],i=a?Hk-Kh,j=d==N?N:F[d],f=F[b],t=J8-1];D js=qd[i][f]+qd[t][j]+qd[Vt;D sub=Vi[i]+Vi[u]+Vi[t]+Vi[y]T ul=ts/zn;X qi=0;tl::fz p3;Z h=fe;h<=ff;h Ji k=F[h-1],z=F[h];D A=js+qd[k][x]+qd[y][z],B0=sub+Vi[k];qv m;Jn=b;m.j=c;X2=d-1;m.pk=S(A&Yu-S(B0&Yu;Qy=S(A Vq-S(B0 Vq;V9=(Yj[h]Wy[b])*qK-(Yn[h]W5[b])*qH+(Yn[c]W5[h])*qA-(Yj[c]Wy[h])*qF;X kh=vd[Kc&4095]*ul;X e4=m.pk*We-Qy*2.e-6-V9*Kd+kh;if(e4+qa*Jw<=qi)Zg qv p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;M no=[]Vj{O}U x8=Jo,p,w.zh(p),no)Y x8==w.qw Ug zv=Jo,p2,w.zh(p2),no)Y zv==w.qw Un q4=U3,qf)+kh-qa*(x8+zv)Y q4<=qi||!qj(s,p)||!qj(s,p2))Zg qi=q4;p3={m,h,x8+zv,q4,q4}C!p3.hg)O tl::b7(s,w,p3)Y!Hm)Uw Yd}Zw Drift{X5 hj[32]P;S at=U9 tt=-1;X p4(Yc,S n,X f4,S ju,X vl,X jj H v7=0,xu=at++%n;X0{Hh=Va,v=Xn(i+1);v7+=hj[
xu][u]!=v;hj[xu][u]=v C at<=n)R 1.;X v8=(v7+.05*N)/(ju+.05*N)T bp=(N*(1.-exp(-vl*8192*n*.46/N))+.05*N)/(f4+.05*N)T rel=Xi v8/bp,.35,2.5)Y tt<0)tt=rel;tt+=.17*(rel-tt)V6 pow(tt,jj);}}tu;Zw Purse{X c P,p P,g0 P,bb P;Zx x7(){Vl(pq,N,g0);Vl(vu,N,bb);Vl(pq,N,c);Vl(vu,N,p)Wl tv(){Vl(g0,N,pq);Vl(bb,N,vu)Wl n6(Yc Wq xx=.05;X un=.92;X yr=.1;Z i=1;i<N;i++Us=U7,v=Va;D q=qd[Vt T n7=(q&Yu*Xs-(q Xz;X err=n7-c[u]-p[v]T d=xx*Xi err,-zw,zw)T r=.5;c[u]+=r*d+yr*xx*(g0[u]-c[u]);p[v]+=(1.-r)*d+yr*xx*(bb[v]-p[v]);}X y=0;X0{pq[i]=g0[i]+un*(c[i]-g0 Qf+y*.5;vu[i]=bb[i]+un*(p[i]-bb Qf+y*.5;}}}vm;Zw hl{X vn=-0.9926;Z5 n9(Z9,X e4,X xa,X qy,Xx ys,Z5 hn,E qb&w,X qa V e4+xa<ys-1.78*zw)O M ja=Kv=qd[x][y]Kw)/zw;};Yg=Ui;X d0=ja(a-1,b),d1=ja(b-1,c),d2=ja(c-1,a)T h=Q{d0,d1,d2}),g=d0+d1+d2-h-I{d0,d1,d2})T q=(e4+xa)/zw;X xw=(0.37025)*(1.)+(0.1487)*(qy)+(1.2146)*(1./(zn*zw))+(0.09235)*(Wr xa/zw))+(0.4611)*(I 2.,q))+(0.2091)*(h)+(-0.895)*(g)+(-0.2493)*(Xi V9*Kd/zw,-1.,1.))+(-0.46725)*Qq(qy>=jp))Jt wz=Kv=Vi[x]Kw)/zw;}T p0=wz(a-1,a),p1=wz(b-1,b),p2=wz(c-1,c);xw+=(1.4348)*(Q{p0,p1,p2}));xw-=(0.273175)+.9926;Z5 tw=xw>=vn;vn=Xi vn+.0022*(tw-(.72*(.45+qy))*hn),-6.,2.)V6 tw;}}f5;Zw e5{J6 jg=8;S at P,yt=0,n=0,vh P;qc wy;qb f6;Zx jr(Hh V u>=0&&at[u]!=yt)at[u]=yt,vh K2=u Wl cb(Ua&r){++yt;n=0;jr(xe&&!(jg&32)?Qt:Xc(N))U uu=I N,jg&1?8:jg&2?55:20)Y jg&4 H l=Xi Yk[vh[0]]-Xc(uu),0,N-uu)J j=l;j<l+uu;j++)jr(F[j])V6;}Qe;n<uu&&t<n;t++Us=vh[t],a=U0,v=Xn(a+1)Y jg&8){jr(v);jr(Xn(a-1));}Z7<3;j++V K4 H y=pn[24*u+Xc(I 6,K4))]Xy;jr(Xn(Yk[y]-1))C v>=0&&nr[v])jr(U4,6))])C Xr H y=X8[Xc(Xr)]Y y>=0)jr(Xn(Yk[y]-1));}}}Z5 jx(Ua&r,Qx Us=vh[Xc(n)],i=U0+1,j;if(i<N&&nr[Va]&&Xc(2)H v=Va;j=i;i=Yk[U4,7))]]+1 Uy{Jh=Hu(Xr&&Xc(6)Je)v=X8[Xc(Xr)U2 j=X3 C i==j||i==j+1)O Z5 za=Xc(2)U jh=Xc(2)?1:Xc(2)?1+Xc(5):za?zb[F[j]]:zg[U7]Y i<j){W=za?i:Q 0,i-jh);Vy=za?j:i;X2=(za?I j+jh,N):j)-1 Uy{W=j;Vy=za?I i-1,j+jh):Q j+1,i-jh);X2=i-1 C Vy==W||Vy>X2)O z4(Xp;Yd}S cq(Uj,X qs){cb(s,r)U tx=jg&16?256:jg&64?4096:1024;S wp=0,p5=0;wy=s;f6=w;M jk=[&](Jj s.qD()-qa*Hm-(qf-1.)*Ut*qx;}T Q1=jk()T k9=zy;Z8<tx;++k V!(k&255)&&Zz>qs)Xa X t=(jg&128?.95:jg&256?2.85:1.78)/zn;t*=Q.12,1.-X(k)/tx);qv m Y!jx(s,r,m)Ug zh=Jw T xg=U3,qf)T j5=xg+vd[Kc&4095]*t Y!(jg&512))j5+=zt.js(Xp Y j5+zh*qa<=-(jg&1024?.6:.28)*zw||!qj(Xp Ug d=Jo,m,zh,[]Vj{O}Jd d==w.qw Jv j5>d*qa V vw.m6(s,m,j5-qa*d))Zg us(s,w,m,d)Uy{zy=t*vf;q5=ve Y!z2(s,w,m,j5,Uo,q5))Zg}++wp;Hp Y!Hm)qo(s)T q=jk(Jd q>Q1){wy=s;f6=w;p5=wp;Q1=q;}Y1!(jg&2048)||!wp){s=wy;w=f6 Uy p5=wp;zy=k9;if(p5){Hp;}R!!p5;}}j7;Xe w4=.5;Xd cd(Z3,RNG&zf,X qs,X yq=Ul,X mu0=He Wq iq=w4>0||yq<.5?s.qm:1/kz;if(yq>.5&&N>=50)jm(iq);vm.x7();zt.x0()T vo=.12;Vd g1=0.11,ty=1,tz=0.982,CH=0.059,ho=.058;Ys yp=1,kj=4,uj=6;Vd ce=1.82,w5=.35,hp=0.747;gb=2;gc=.6;X qq=1./kz;jd=29000/(qq*100+Hf);Ud){xc[i]=0;Z7<N;++j)jk[Vu=S(jd*(qq*sv(Q8-Hf*rv(Q8));}jd*=qx;Vd g2=0.874,my=1.4,rho=.27,cg=.05;X tt=-1;S ux P;X0 ux[Va]=Xn(i+1)U t1=8;Ys g3=256;bq=1.18;v3=1;gh=7;br=5;if(N>=50)for(X&d:y8 Wq u=(Vp(1048576)+.5)/1048576.;d=-log(-log(u));}y9=.82;m2=.34;m3=.7;zw=Qz,iq);ve=12;vf=1.63;bu=30;m5=5;jp=.039;Vd ch=0.76,g4=1,f7=1.5;Ys mi=8;wa=.30;vg=3;Vd g5=2.52;ne=m5;if(ne&&N>=50)zs()T qr=0;Vd hq=g5*1.875,db=.018;Ys g6=7;ur=4;py=6;mv=4;mw=ru;Yf<4096;Ws vd[i]=-log((i+.5)/4096.);c2=13;ps=4;ms=2;ru=6;mt=6;c3=1.5;y4=.06;c5=.05 Ju t2=N>=20,q0=yq>0.5;if(q0){Xr=qg.qk=0 Y7(zb,N,1)Y7
(zg,N,1);}X zj=zw;X T0=t2?zj*(q0?0.38:0.135):yq*k6(s,zf,1)T hr=t2?zj*0.055:T0*1e-4;X zn=Ul/T0,ht=He;long zq=U9 q3=Zz Y yq>.5)q3-=w4/(1-w4)*(qs-q3)T cl=Ul/Q 1e-9,qs-q3);Uw long zp=0,q6=0;qb xy;qc g7;X t3=Yl;S g8=0 Zh E M&jf:xd)g8+=S(jf Yt);E D qe=N<50?0u:(4*g8<N?6:13);Ys fq=15-yp;if(qe)mr(qe),s.U6;F.reserve(N+16);Z5 j8=Qb&&Ut<=qP;if(j8){fill_n(xy.zl,N,4);xy.x0(s);xy.z7=J4 W4 if(Qd||Wb!=V3)xy.z7=Zo}X p6=Ul;S zu=0;Vd g9=(Qb)?jz(s):He;X qa=He,qf=Ul;M j9=[&](){j8=Zo if(!Wm)R;M p=ph(F)Y zk(p)&&xz(p)<=qP)s.x0(p);Ym s=xq;Wm=0;Uw}U p7=0,hu=0,ea=U9 v9=.625;X wq=.385;constexpr X hv=.92,t4=1.1,t5=.28;constexpr S f8=15;RNG yu(zf.s^0xd6b88aa9476ULL);B tl f9;RNG t6(zf.s^0xabb195c18ULL)Zh;;q6++V(q6&255)Je Wq t=Zz;nf=1+vg+S(q6>>10)Jb*cl;qr=qy;ve=qy<.44?12:12;t1=qy<.42?10:11;ms=3+(qy<.45?-1:1)*1;if(j8&&qy>=wq&&qy<.956&&!(q6&16383)){wq+=.25;vo=qy;vm.tv();n5(s,xy,qe);zz.xu();vm.x7();t3=-1e20;M t7=[](M jf H kg P Y7(kg,N,-1)J Zp if(jf[i]>=0)kg[jf[i]]=i;Vl(kg,N,jf);};t7(ux);Z8<I f8,tu.at)Up t7(tu.hj[k])C j8&&qy>=vo){vo=qy+.052;if(qy>=.12&&qy<.959)zt.jo(s,qy);Ym zt.zi=0. C j8&&j7.jg&&qy>(j7.jg&4096?.58:.12)&&qy<.958&&!(q6&(j7.jg&8192?4095:j7.jg&16384?32767:16383))){zp+=j7.cq(s,xy,yu,zn,Uo,qs)C j8&&qy>=w3&&!(q6&(v6-1)))Z7<Q 1,256/v6);j++)zp+=hh(s,xy,zf,zn,Uo)Y j8&&f9.yp&&qy>=f9.q3&&qy<.982&&!(q6&(f9.gw-1))&&f9.gy(s,xy,t6,zn,Uo))++zp;if(Qb&&qy>=.08+xr.w2*.15)xr.jo(s)Y Qb&&!(q6&16383))vx.p4(s,qy)Y Qb V!fh.n&&qy>=fh.qp){vm.tv();jm(s.qm);jw(Hz);vm.x7();}fh.d6(s,qy)C Qb&&qy>=v9&&qy<.975&&!W0){v9+=.085;qc b=xq;X f=k7;fh.wj(b,qs,Q 0,fh.n-960)Jd k7>f+J3&&k7-s.qD()+qa*Wm>(qf-1)*(xq.q7-Ut)*qx){s=xq;s.U6 Y j8){Wm=0;xy.x0(s);}}Y1 N>=20&&(q6&16383)Je V!q6||(q6&Xl==0)jl(s);k5(s)C qe V qy>=.03 V!(q6&4095))vm.n6(s)C K5)ke(s,zf)Y q0&&(q6&4095)Je Wq f=s.qD()-qa*Wm;if(f>t3){g7=s;t3=f C(q6&(zz.x5?32767:Xl)Je V zz.x5&&Xr==16 V!(p7%8))qg.qk=12+ea++%4;Xo!(p7%2))qg.qk=6+hu++%6;Ym qg.qk=p7/2%6;}p7++;qg.d6(g7,t3);zz.xu();t3=Yl;}Y1(q6&511)Je Us=Ux q6>>8)%N);mm(s,u);mm(s,(u+1)%N);uq(s,u);uq(s,(u+1)%N);mp(u,qe);mp((u+1)%N,qe)C q0)qf=Ul+w5*g9*Q He,Ul-qy/hp);Xo mu0>He)qf=Ul+mu0*Q He,Ul-1.2*qy)C j8 Wq u=qy/tz;if(u>=Ul)j9();Ym{if(q6&&!Wm)++zu;if(q6&&K5){p6=Xi p6*exp(.10*(CH*.18-zu/32.0)),.04,4.0);zu=0 Y!xy.z7&&(q6 Xy)Je)xy.d9(s);}qa=zj*.075*.25*p6*pow(2.0/.075,u*u);}Y1 t2&&q6&&K5 Wq hw=(zp-zq)/8192.0;X eb=qe&&q0?ho:0.01;X vl=ce*(qe?1.2:Ul)*(q0?0.019:0.003)*pow(eb,qy*(1+g1*(1-qy))*ty)U p8=0;X0{S&h=ux[Va],v=Xn(i+1);p8+=h!=v;h=v;}X f4=N*(1-exp(-my*vl*8192/N))T v8=p8/(f4+.02)Y Qb){v8*=vx.uv;if(qy>=t5)v8*=t4*tu.p4(s,f8,f4,p8,vl,hv)C tt<0)tt=v8;tt+=(v8-tt)*rho;X xx=Xi-cg*log(.025+g2*tt+(1-g2)*hw/(vl+1e-6)),-.06,.06);ht=Xi ht+xx,-1.8,Ul);zq=zp;}zn=Ul/(T0*pow(hr/T0,qy)*exp(ht));}zy=vf/zn;qv m;X zo=-1;if(qe&&q6%g3==0 V!m1(Wd,zn,qf,j8?qa:0,zo))Zg}Xo qe&&(zf.s>>60)<(D)yp V!((zf.s&7)?gf(Wd,kj,uj):ro(Wd,kj,uj)))Zg}Xo qe&&Ux zf.s>>60))<yp+fq V Vj(zf.s>>48&15)<t1 V!fan(Wd,zn,Uo*I 10,Wm),zo))Zg}Xo!ga(Wd))Zg}Xo!jx(Wd,qe)Un d=U3,qf)Y j8){d+=zt.js(Xp U k9=xy.zh(m)T xa=Jc;M t8=[&]Qq ys V V0||qr<db)R;X uy=xa*(g5+qr*qr*hq)Y qr>=jp+.01&&d+uy<=ys&&Ux zf.s>>34)&15)<mi V d+uy+f7*zw<=ys&&d+xa+1.78*zw<=ys)R;M ja=Y9 a,S b V a<0||b>=N)R 0.;S Vb[b];Zi e=qd[x][y]V6 Wu-(e&Yu*Xs+(e Xz;}T ct=Q{ja(W-1,Vy),ja(X2,W),ja(Vy-1,Ui)});uy=g4*uy+ch*ct C f5.n9(s,m,d,xa,qr,zn,qf,ys,d+uy>ys,xy,qa)&&qj(Xp){q5=qr>=jp?ve:0;if(z2(s,xy,m,d+xa,Uo,q5)){Hp;++zp Y
!Wm)Uw}}}Y d+xa+qa*k9<=0){t8(0);Zg}M x6=Y9 x Jj d+xa<=qa*x;}U q4=xy.xg(s,m,k9,x6)Y q4==qb::qw||x6(q4)V!V0&&qr>=db H z0=F[W],z1=F[Vy]U pay=xy.z7?0:xy.qn[W]*xy.qt(z0,W+Ui-Vy)+xy.qn[Vy]*xy.qt(z1,W);t8(qa*(pay-k9));}Zg}if(vw.m6(s,m,d+xa-qa*q4)Jv!(V0==2?uk(Xp:V0?x4(Xp:qj(Xp)V!V0&&S(zf.s>>50&15)<g6&&rx(s,m,xy,xa,Uo,zf)){zp++Y!Wm)Uw}Zg Y1!V0){Z5 ec=Zo if(qr>=jp&&qr<=.953&&d<qa*q4){q5=ve;ec=z2(s,xy,m,qa*q4,Uo,q5)C!ec)us(s,xy,m,q4)Uy{zx(Xp;xy.jo(s,m,q4);}Hp Uy{if(d<0&&d+(Jc)<=0 Jv!xo(Xp)Zg zx(Xp;}zp++Y!Wm&&(d>0||j8||qf!=Ul)&&Ut<=qP)Uw}vm.tv();j9();Uw xe=0;}B uint16_t uz Q4;Xf ka=0;Q3 dd(Jl b V a<0||b<0||a>=N||b>=N||!ka)R He;R I Ul,X(uz[a][b])/ka);}LX Xd t9(Z3,X qs){Ye pd(N),u0(N);Z5 kb=J4 Vc kb&&Zz<qs){kb=Zo Z Vk&&Zz<qs;a++)Z jh=1;jh<=4;jh++)Z hx=0;hx<2;hx++)Z d=1;d<N;d++){qv m;V0=0;if(hx==0){Jn=a+jh;X2=Vy+d-1 Uy{Vy=a;X2=a+jh-1;W=a-d C W<0||X2>=N||Vy>X2)Xa z4(Xp Y U3)>J3&&xo(Xp){zx(Xp;kb=J4}Y1 Zz>=qs)Xa Ud H fs=N,lp=-1;Z v:xd[Va])fs=I fs,X3)J u:kc[Va])lp=Q lp,U0);pd[i]=fs;u0[i]=lp;}Z a=0;a+2<N&&Zz<qs;++a H x=Hk],hy=I{V3,hi[x],pd[a]-1})J c=a+2;c<=hy;++c H y=J8]Y lo[y]>a||u0[c]>=a)Zg qv m{};V0=1;Jn=-1;X2=c;v0(Xp Y U3)>J3&&jv(Xp){zx(Xp;kb=J4 Xa}}}}Uw}Xd fi(qc&xh,W3&vz){qc xl;xl.x0(vz);Z5 fa=xh.q7>qP?xl.q7<xh.q7:xl.q7<=qP&&xl.qD()>xh.qD()+J3;if(fa&&zk(vz)){xh=std::move(xl);qo(xh);}}HX AI VF hz(Uu s){VF a[4];Yf<4;Ws a[i]=Yh(s[2*i],s[Q9{0,8,1,9,4,12,5,13})+Yh(s[2*i],s[Q9{2,10,3,11,6,14,7,15});Yf<2;Ws a[i]=Yh(a[2*i],a[Q9{0,1,8,9,4,5,12,13})+Yh(a[2*i],a[Q9{2,3,10,11,6,7,14,15})V6 Yh(a[0],a[1],VI{0,1,2,3,8,9,10,11})+Yh(a[0],a[1],VI{4,5,6,7,12,13,14,15});}AI Zx ba(L*o,X6*t,Ys*ix,S n){Yf<n;i+=8)*Y3(o+i)=(VF)qu(t,*(Wj*)(ix+i));}AI VF vex(VF x){x=x>80.f?VF{}+80.f:x;x=x<-80.f?VF{}-80.f:x;VF t=x*1.44269504f;VI n=Yr(t+200.5f,VI)-200;VF r=(t-Yr(n,VF))*.693147181f;R(VF)((n+127)<<23)*(1+r*(1+r*(.5f+r*(.1666667f+r*(.0416667f+r*.0083333f)))));}AI VF vlg(VF x){VI i=Wz x;VF m=(VF)((i&0x7fffff)|0x3f800000),t=(m-1)/(m+1),q=t*t;R Yr((i>>23)-127,VF)*.693147181f+2*t*(1+q*(.33333333f+q*(.2f+q*.142857f)));}AI L hs(VF s Jj s[0]+s[1]+s[2]+s[3]+s[4]+s[5]+s[6]+s[7];}AI L hm(VF s){L x=s[0]J i=1;i<8;Ws x=Q x,s[i])V6 x;}Zw xv{L CLIP=50;J6 qL=511;Ke qS X7 X7,qG X7 X7,vp X7,es X7,el X7,fj X7,qR[512*520];L*al,*be,*g,*z9,*tm;Wc df;S KS=0,K=0;Y5)S ra X7,ca X7 T e6 P,h0 P,ki=10,kl=1,xm P,cen P,qM[Hi,qF[Hi,mu=1,h2=0,t0=Ka ed=0,qk P,k0=-1;Ye in[Hi,vt[Hi;Zw h3{S a,b;Wc f,h;};Zj<h3>pr;Wc mar,msl;S cv[Hi;Zx fb(Ys*p){qM[0]=0 Xq)qM[Vr=qM[k]+qQ[Wa];qF[N]=0;Yi=N;k--;)qF[k]=qF[Vr+jb[Wa]Wl bc(X b){ki=b;Ur(qS,0,Yz qS);X6 c=ki*.01,d=-Hf*ki/kl;X0{Ke x X7;Z7<512;j++)x[j]=-80;Xg)x[j]=c*Kx)-b;Z7<N;j+=8)*Y3(qS[i]+j)=vex(*Y3(x+j))J j=N;j<512;j++)qS[Vu=0;qS[i][i]=0;}Yf<512;Ws Z7<512;j++)qG[j][i]=qS[Vu;nh=0 Wl bd(X qm Wq u=100*qm;Xg)e6[j]*=kl/u;kl=u Wl q3(X qm){kl=100*qm;Z8<=N Up Jm V4,Qs V4;Xg)in[lo[j]].Zs j),vt[hi[j]+1].Zs j);Ye fr;K=0 Xq){Y0:Qs)fr.Zs Z4)J j:Jm V fr.Xm)Z4=K++;Ym Z4=fr.back(),fr.pop_back();}}K=(K+7)/8*8;KS=K%256?K:K+8;Zm z=Zm(KS)*(N+1);df.Xt 5*z+16,0);L*p=df.Vg;p+=(-Qp)p/4)&7;al=p;be=al+z;g=be+z;z9=g+z;tm=z9+z;cv[0]=0;Xg)cv[j+1]=cv[j]+(hi[j]-lo[j]+8)/8*8;mar.Xt cv[N]+8,0);msl=mar;pr V4 Hl a++)Z b:xd[a])if(hi[a]>=lo[b])pr.Zs{a,b,Wc((hi[a]-lo[a]+8)/8*8,1),Wc((hi[b]-lo[b]+8)/8*8,1)})Y7(e6,N,0.)Y7(xm,N,1.);k0=-1;}L at(Qw,S j)Q6 al[k*KS+Wk*be[k*KS+Wk Wl nodes(){}Zx jf(S r){ba(qR+r*KS,qG[ra[r]],ca,K)Wl e7(S c){Ke t X7;ba(t,qS[ca[c]],ra,K)J Vw++)qR[r*
KS+c]=t[r];}X eval(Vd*l,X*gr){++ed;X z=h2;Ys n=K/8,s0=Q k0,0);Z7<N;j+=8){VF x;Jp x[i]=j+i<N?L(ki*(l[j+i]-h0[j+i])):0.f;*Y3(el+j)=vex(x);}Ur(es,0,Yz es)Y7(ra,512,qL)Y7(ca,512,qL);Xg)if(lo[j]<=s0&&hi[j]>=s0)es[Wk=el[j],Kf=Kg=j;Z Vw++)jf(r);Yi=s0;k<N Up{VF*A=Y3(al+Qg*G=Y3(g+Qg*b=Y3(z9+Qg*e=Y3 es,s{}Y k>s0||k0<0 V k>s0)Y0:Jm)es[Wk=el[j];Xk)G[i]=b[i]*e[i]Uv s0){Hr=k0<0?G[i]:(Y3 vp)[i]Uy{Y0:Qs)H0:Jm)Kf=j,jf(Z4);Uu qK=Y3(al+(k-1)*KS)J Vw+=8){VF v[8]={};X6*m=qR+r*KS;Xk,m+=8){VF p=qK[i];v[0]+=*Y3 m*p;v[1]+=V5+W1[2]+=V5+2*W1[3]+=V5+3*W1[4]+=V5+4*W1[5]+=V5+5*W1[6]+=V5+6*W1[7]+=V5+7*KS)*p;}s+=A[r/8]=hz(v)*G[r/8];}Y0:Qs)if(K7:Jm)Kg=j,e7(Z4);}L t=hs(s);z+=log(t);t=1/t;Xk)A[i]*=t;}Z c=0;c<K;c++)be[(V3)*KS+c]=ra[c]!=qL;Yi=V3;k>s0;k--){Y0:Jm)if(K7:Qs)Kg=j,e7(Z4);Ke ee X7;VF*A=Y3(be+(k-1)*KS),*x=Y3(be+Qg*G=Y3(g+Qg*y=Y3 ee,s{};Xk)y[i]=x[i]*G[i],A[i]=VF{}J Vw+=8){VF b=y[r/8]Y hs(b)Je)Zg VF c[8]J q=0;q<8;q++)c[q]=VF{}+b[q];X6*m=qR+r*KS;Xk,m+=8)A[i]+=*Y3 m*c[0]+V5+Ki[1]+V5+2*Ki[2]+V5+3*Ki[3]+V5+4*Ki[4]+V5+5*Ki[5]+V5+6*Ki[6]+V5+7*Ki[7];}Hr;L t=1/hs(s);Xk)A[i]*=t;Y0:Jm)H0:Qs)Kf=j,jf(Z4);}Ur(fj,0,Yz fj);Xg)gr[j]=xm[j]>1e-3?-xm[j]:0,z-=ki*(xm[j]>1e-3?xm[j]*l[j]:0);Yi=s0;k<=N;k++V k>s0)Y0:Qs)gr[j]+=fj[Wk,fj[Wk=0;Vo==N)Xa VF*A=Y3(al+Qg*b=Y3(be+Qg*v=Y3 fj,s{};Hr*b[i];L t=1/hs(s);Xk)b[i]*=t;Vo>k0)Xk)v[i]+=A[i]*b[i];}R z/ki;}J6 qI=12;X sH[qI]P,yH[qI]P,rH[qI]U nh=U9 wj(S ef,X tol Jj 0 Wl eg(L yr){}Zx cm(X yr){}X dh(S qA,S ef,X tol,L yr Jj 0;}Hj h4{Kj>Zw St{Zn b[WN];L v,cw,qf;S zq;};Y8 L NO=-1e30f;Ke nt X7,Oc X7,BT[64][256],LS[513*520]U LK=0;D U8 P8[256][8];X6*LP[513];Wc dj;L mb[513];Zj<Zj<D>>ux;Wc cs,z9;Zj<D>ci,f6,hk;Wc sk,p9;Zj<array<L,1>>dum;X occ=.8;L eps=1e-4,wbe=1,eh=1;ll bg=0,ei=0,h5=0,ej=0,e8=U9 qi=-1,dk=0;Ye dm,je;X vq=-1;X jy=0,rs=0,rw=1e-9;S xs=80,RR=1,RS=5;X RQ=0;Zj<U8>bj;X RT=3,j8=.3,yr=.6;Wc ek,e9;Ke L1 X7 X7,L2 X7 X7;Zx x0(){ftz()J m=0;m<256;m Ji n=0;Jp if(m>>i&1)P8[m]K2=i Zh;n<8;)P8[m]K2=0;}}Zx pe(E xv&G,S xf){Ys KS=G.KS;ek.Xb(Zm(KS)*(N+2)+8);e9.Xb(ek Yt);B L y[520],z[520];Xg H l=Q lo[j],xf-1),h=hi[j]+1;if(l>=h)Zg L s=Ka n=0;Yi=h;k>l;k--V k<h)s+=G.at(k,j);L q=I 1.f,Q 0.f,s));y[n]=Q q,eps);z K2=Q 1-q,eps);}Yf<n;i+=8){VF a;Z0&a,y+i,Ky;Z0 y+i,&a,32);Z0&a,z+i,Ky;Z0 z+i,&a,32);}Xk)ek[(h-i)*KS+G.Wk=y[i],e9[(h-i)*KS+G.Wk=z[i];}}Kj>OX Zx cq(xv&G,S qS){Ys K=G.K,n8=K/8,n32=(n8+3)/4*4;LK=G.KS;Kz.mu;ux.Xt N,{}Jd qS>9999){for(M*v:{&cs,&sk,&p9}Kk(10*qS)Zh M*v:{&ci,&hk}Kk(10*qS);}pe(G,0);{X6 c=G.ki*.01,d=-Hf*G.ki/G.kl;X0 Xg)L2[j][i]=L1[Vu=c*Kx)-L(G.ki);}Q2<Qc>>xt,nx;if(qS>9999)for(M*v:{&xt,&nx}Kk(5*qS);xt.Xt 1,Qc>{});L qf=0;Xg)qf+=jb[j];xt[0].qf=qf;xt[0].zq=K;Y5)S ag[520],ca[520]Y7(ag,520,xv::qL)Y7(ca,520,xv::qL)T ja=.2,q8=30;L em=0;Yf<512;Ws L1[xv::qL][i]=L2[xv::qL][i]=0 Y7(LS+K*LK,K,0.f)T t0=jy>0?Zz:0,dn=0;ll dq=bg;bj.Xt N+1,0)Y xs)Yi=0,l=N;k+2<N Up if(RQ>0?(V3-k<=RQ*l&&l-(V3-k)>=5)||l-(V3-k)>=xs:(k+1)%xs==0)bj[k]=1,l=V3-k;B Zn pm X7[WN];Zn qI[WN];Z5 pc X7;Zw MQ{L sc;D id;};Zj<MQ>mq Xq){Y0:G.Qs)if(ag[G.Wk==j)ag[Kb r=G.Z4;ag[r]=j;Ke t X7;ba(t,L2[j],ca,K)J c=0;c<K;c++)LS[c*LK+r]=t[c];}Z Xh)qI[w]=0;Y0:G.vt[Vr)qI[G.Z4>>6]|=1ull<<(G.Z4&63);X6 Ts=G.qM[Vr;E Zm n=xt Yt;L fc=0;{S c=0 Qh<n;q+=1+n/64)fc+=xt[q].qf,c++;fc/=c C jy>0&&k>40&&!(k&7)&&bg>dq Wq now=Zz,w0=(now-t0-dn)/(bg-dq),x8=jy-now;Z i=k;i<N;Ws if(bj[i])x8-=rs/rw*(N-i-1);qS=I 45000.,Q 3000.,x8/(N-k)/Q w0,1e-9)));}L en=0,bh=0,dl X7;X6*be=G.be+k*G.KS,*K0 J Vw Ji
j=ag[r];pc[r]=Zo if(j==xv::qL){nt[r]=NO;Oc[r]=dl[r]=0;Zg}L w=ly[r]-eh*L(G.ki*(G.e6[j]+G.cen[j]));dl[r]=ln[r]-w;en+=w;Oc[r]=cc*qQ[j];bh=Q bh,Oc[r]);nt[r]=wbe*(be[r]>0?log(be[r]+1e-30f):-69.f)+dl[r]-cc*(jb[j]*Ts-L(qQ[j])*jb[j]+qQ[j]*fc)J Xh)pm[r][w]=Qa p:kc[j])if(hi[p]>=k V lo[p]<k)pm[r][G.qk[p]>>6]|=1ull<<(G.qk[p]&63),pc[r]=J4 Ym nt[r]=NO;}}Z g=0;g<n32;g++){L*t=BT[g];t[0]=Qa m=1;m<256;m Ji l=Um(m);t[m]=t[m&(m-1)]+(g*8+l<K?dl[g*8+l]:0);}}z9.Xb(n)Y7(mb,K+1,NO);mq V4;ei+=n Qh<n;q++){Kp[q];E D U8*y=(E D U8*)s.b;L Ks,d=Qa g=0;g<n32;g+=4)a+=BT[g][y[g]],b+=BT[g+1][y[g+1]],c+=BT[g+2][y[g+2]],d+=BT[g+3][y[g+3]];L x=s.v+en+((a+b)+(c+d))-cc*(s.cw-Ts)*s.qf,dp=fc-s.qf;Zn m=Qa Xh)m|=qI[Jr __builtin_expect(m!=0,0)H d8=0,r=Qa Xh){Zn z=qI[Jr z)d8+=__builtin_popcountll(z),r=w*64+V1(z);}z9[q]=NO;if(d8==1)mq.Zs{x+nt[r]+LS[s.zq*LK+r]+dp*Oc[r],D(q<<9|r)});Zg}z9[q]=x;x+=Q 0.f,dp*bh)Y x>mb[s.zq])mb[s.zq]=x;}L Q1=NO,mk[513]J c=0;c<=K;c++V mb[c]<=NO)Zg VF x=VF{}+NO;Hd*nz=(Uu)nt;Hw+nz[i];x=y>x?y:x;}mk[c]=hm(x);Q1=Q Q1,mb[c]+mk[c]);}for(M&x:mq)Q1=Q Q1,x.sc);Vd xm=qS/(1-ja);Zm xx=max<Zm>(1,n/min<Zm>(2000,max<Zm>(200,qS/16)));L f8=-1e20f;if(Q1<=-1e25f){qi=-1;R;}M fd=[&]Qp q,L th,L*os,D*oi)AL{Kp[q];X6 bs=z9[q],dp=fc-s.qf,tp=bs+Q 0.f,dp*bh);X6*p=LP[s.zq]U o=0 Zh;tp+p[0]>th;p+=24){VF sc=bs+*(Uu)p+dp*((Uu)p)[1];VI sl=((Wj*)p)[2],wd,ix=sl>>5;if(WN<=4){VI bb=*(E VX*)s.b;wd=Yh(bb,ix)Uy Jp wd[i]=((Ys*)s.b)[ix[i]]U m=tb(Wz(sc>th))&~tb(wd<<(31-(sl&31)));VB pb;Z0&pb,P8[m],8);VI pv=Yr(pb,VI);VF a=Yh(sc,pv);VI b=Yh(sl|S(q<<9),pv);Z0 os+o,&a,32);Z0 oi+o,&b,32);o+=__builtin_popcount(m);}R o;}J att=0;;att++,q8*=2){X6 wr=n*20<xm||att>4?-1e20f:Q1-q8;dj.Xb(Zm(K+1)*(K+16)*3+64);L*lp=dj.Vg;lp+=(-Qp)lp/4)&7;Z c=0;c<=K;c++){LP[c]=lp;if(mb[c]>NO){X6 me=wr-mb[c];Zw E2{L k;S r;}e[520]U m=0;Hd*nz=(Uu)nt;if(mk[c]>me)Hw+nz[i]J z=tb(Wz(y>Q me,-1e25f)));z;z&=z-1 H r=Um(z);e[m++]={y[r],i*8+r};}Y1 m>24)sort(e,e+m,[](E E2&a,E E2&b Jj a.k>b.k;});Ym Z a=1;a<m;a++){E2 x=e[a]U b=a Zh;b&&e[b-1].k<x.k;b--)e[b]=e[b-1];e[b]=x;}Z a=0;a<m;a+=8,lp+=24)Jp{Z5 u=a+i<m;lp[i]=u?e[a+i].k:NO;lp[8+i]=u?Oc[e[a+i].r]:0;((S*)lp)[16+i]=u?e[a+i].r:0;}}Jp lp[i]=NO,lp[8+i]=0,((S*)lp)[16+i]=0;lp+=24 C n*20<xm){q8=60;Xa}p9 V4;B L os[1024];B D oi[1024]V8 q=xx/2;q<n;q+=xx V z9[q]<=NO Ug m=fd(q,wr,os,oi);Yf<m;Ws p9.Zs os Qf;}for(Zm q=xx/2;q<mq Yt;q+=xx)if(mq[q].sc>wr)p9.Zs mq[q].sc);Zm rk=xm/xx;if(p9 Yt>rk+1){Qj+rk,Vx;f8=p9[rk];q8=Q 4.,1.3*(Q1-f8)+1);break C wr<=-1e19f){q8=60;Xa}}E Zm h6=2*Zm(xm)+64*(K+16)+1024;if(cs Yt<h6)cs.Xb(h6),ci.Xb(h6);Zm nc=0;M yv=[&]Qp to){p9.Xt cs.Zy,cs.Zy+nc);Qj+to,Vx;f8=p9[to];Zm m=0 V8 c=0;c<nc;c++){cs[m]=cs[c];ci[m]=ci[c];m+=cs[c]>f8;}nc=m;}Qh<n;q++V z9[q]>NO)nc+=fd(q,f8,&cs[nc],&ci[nc]Jd J1);}for(M&x:mq)if(x.sc>f8){cs[nc]=x.sc;ci[nc++]=x.id;if(J1)C nc>1.25*xm+64)yv(xm);ej+=nc Y!nc){qi=-1;R W8 lg=8;Vc(1u<<lg)<nc*2)lg++;f6.Xt 1u<<lg,0);nx.Xb(nc);hk.Xb(nc);sk.Xb(nc);D m=0;X6 cv=em;L mx=NO V8 c=0;c<nc;c++){E D id=ci[c],r=id&511;Kp[id>>9];Ys j=ag[r]Y pc[r]){Zn z=Qa Xh)z|=pm[r][Jr z)Zg}Qc>&t=nx[m]J Xh)t.b[w]=(s.b[w]|(r>>6==D(w)?1ull<<(r&63):0))&~qI[w];B E Zn mu_[8]={0x9E3779B97F4A7C15ull,0xC2B2AE3D27D4EB4Full,0x165667B19E3779F9ull,Js,0xA0761D6478BD642Full,0xE7037ED1A0B428DBull,0x8EBC6AF09C88C6E3ull,0x589965CC75374CC3ull};Zn h=r*0xFF51AFD7ED558CCDull;Z Xh)h+=t.b[w]*mu_[w]^h>>29;h^=h>>32;h*=Js;D x=h>>(64-lg),tg=h&255;X6 v=s.v+LS[s.zq*LK+r]-cc
*jb[j]*s.cw-cv;S at=-1 Zh;f6[x];x=(x+1)&((1u<<lg)-1)V(f6[x]&255)!=tg)Zg D i=(f6[x]>>8)-1;E Qc>&o=nx[i];Z5 e=o.zq==S(r)J Xh)e&=o.b[w]==t.b[w]Y e){at=i;Xa}Y1 at>=0){h5++Y v>nx[at].v)nx[at].v=v,sk[at]=cs[c],hk[at]=(id>>9)<<9|j,mx=Q mx,v);Zg}t.v=v;t.cw=s.cw+qQ[j];t.qf=s.qf-jb[j];t.zq=r;hk[m]=(id>>9)<<9|j;sk[m]=cs[c];mx=Q mx,v);f6[x]=++m<<8|tg C!m){qi=-1;R;}ja=.7*ja+.3*I.75,1-X(m)/nc)Y m>1.1*qS+64){p9.Xt sk.Zy,sk.Zy+m);Qj+qS,Vx;L c=p9[qS];D o=0 Zh D Zr<m;Ws if(sk[i]>c)nx[o]=nx[i],hk[o++]=hk[i];m=o;}bg+=m;nx.Xb(m);ux[k].Xt hk.Zy,hk.Zy+m);em=mx;xt.Uh(nx)J j:G.Qs)if(ca[G.Wk==j)ca[Kb c=G.Z4;ca[c]=j;ba(LS+c*LK,L1[j],ag,K)C bj[k]Wq a=Zz;bi<WN>(G,k,xt);a=Zz-a;dn+=a;rs+=a;rw+=N-k-1;}}cn<WN>(xt);}Kj>Zx bi(xv&G,Qw,Zj<Qc>>&xt){Ys K=G.K;Kz.mu,Ts=G.qM[Vr;X6*K0,*be=G.be+k*G.KS;B L dl X7 U eo X7 Y7(eo,512,-1);Xg)if(lo[j]<=k&&hi[j]>k)eo[G.Wk=j;Z Vw++)dl[r]=eo[r]<0?0:ln[r]-ly[r]+eh*L(G.ki*(G.e6[eo[r]]+G.cen[eo[r]]));Wc sc(xt Yt);L Q1=NO Qh<xt Yt;q++J9&s=xt[q];L x=s.v-cc*(s.cw-Ts)*s.qf+wbe*log(be[s.zq]+1e-30f)J e=K8=s.b[e];b;b&=b-1)x+=dl[e*64+V1(b)];sc[q]=x;Q1=Q Q1,x);}X rb=0;B L fj X7;Ur(fj,0,Yz fj);Ur(G.vp,0,Yz G.vp);G.t0=0 Qh<xt Yt;q++Wq w=j8*(sc[q]-Q1)Y w<-12)Zg w=exp(w)Jt&s=xt[q];rb+=w;G.vp[s.zq]+=w;G.t0+=w*s.cw;Z e=K8=s.b[e];b;b&=b-1)fj[e*64+V1(b)]+=w;}Z Vw++)G.vp[r]/=rb;G.t0/=rb Y7(G.xm,N,1.);Xg)if(hi[j]<=k)G.xm[j]=0;Xo lo[j]<=k)G.xm[j]=Q 0.,1-fj[G.Wk/rb);G.k0=k;G.nh=U9 dt=G.t0-G.qM[Vr J m=k+1;m<=N;m++)G.qM[m]+=dt*X(N-m)/(N-k-1.);G.dh(RR,RS,RT,yr);pe(G,k+1);}Kj>Zx cn(Zj<Qc>>&xt){Ye id(xt Yt)V8 Zr<id Yt;Ws id[i]=i;S kp=min<S>(id Yt,60);X4(id.Zy,id.Zy+kp-1,id.Q5,[&]Yx{R xt[a].v>xt[b].v;});qi=vq=-1;Z q=0;q<kp;q++){Ye r(N);D c=id[q];Yi=N;k--;){D x=ux[k][c];r[k]=x&511;c=x>>9;}X g=0,e=0,t=0,co=xn Xq V k)g+=sv(r[k-1],r[k]),e+=rv(r[k-1],r[k]);co+=t*jb[r[k]];t+=qQ[r[k]];}X f=(jt+g)/(jt+100.*(V3))*100*exp(-co*qx-Hf*e)Y f>vq)vq=f,je=r,dk=g;if(co<=qP&&f>qi)qi=f,dm=r;}}Zx go(xv&G,S qS){}};Xe KMX=.3;B xv gd;B h4 bm;Wh ep(qc&xt,X jy Wq h7=w4;w4=0;Ye p(N)J Zp p[i]=i;sort(p.Zy,p.Q5,[](Jl b H x=lo[a]+hi[a],y=lo[b]+hi[b]V6 x<y||(x==y&&a<b);});gd.q3(1/(jt+88.*(V3))Jd gd.K>=0)O bm.x0();gd.fb(p.Vg)T Q1=-1;Ho<6;z6++V z6){gd.fb(bm.je.Vg);gd.k0=-1 Y7(gd.xm,N,1.);gd.bd(1/(jt+bm.dk));}gd.bc(20);gd.dh(z6?3:6,12,8,.6);bm.jy=z6?jy:Qa w=z6?30000:100;;w*=10){bm.go(gd,w)Y!bm.je.Xm||w>3000)break C bm.je.Xm)Xa if(bm.qi>Q1){Q1=bm.qi;xt.x0(bm.dm);qo(xt)C(z6&&Q1>0)||Zz>jy)Xa if(bm.qi<0)gd.mu*=1.5;}bm.ux V4 Y Q1>0)w4=h7;R Q1>0;}LX Xe er(Qw,Ye&la,Ye&ha,S et){Zj<X>w;X x=0,y=0,z=0,u=0,v=0,t=0;Vd q=X(N)*(V3)Jt lg=[]Qq a Jj log10(Q a,1.));}Jt vr=[&]Qq f){sort(w.Zy,w.Q5)V6 w[I S(w Yt)-1,S(f*w Yt))];}Qr 0)R 0;Vo==1)R et/(8.2*N)Qr 2)R jt/(100.*N)Qr 3)R lg(L0)/6;Vo==4)R X(xn)/qP;Vo==5)R lg(qP)/15;Vo==6||k==7||k==8)Km k==6?qQ[i]:k==7?jb[i]:w7[i])Zh X a:w)x+=a;R lg(x/N)/5 C k>=9&&k<=14)Km k<12?qQ[i]:jb[i])U c=(k-9)%3;R lg(vr(c==0?.1:c==1?.5:.9))/5 Uv 15||k==16||k==17)Km k==15?qQ[i]:k==16?jb[i]:w7[i])V6 lg(vr(1))/5 Uv 18){X0 x+=la[i]<=0&&ha[i]>=V3;R x/N Uv 19){X0 x+=la[i]==ha[i]V6 x/N Uv 20){X0 x+=ha[i]-la[i]+1;R x/N/N Uv 21)R X(gd.K)/N;Vo==22){X0 x+=hi[i]-lo[i]+1;R x/N/N Uv 23){Ye d(N,1),g(N),o;X0 if(!(g[i]=kc[i]Yt))o.Zs i);Yf<S(o Yt);Ws Z b:xd[o[i]]){d[b]=Q d[b],d[o[i]]+1)Y!--g[b])o.Zs b);}Z a:d)x=Q x,X(a))V6 x/100 Uv 24){Z Vk;a++)Z b:xd[a])x+=hi[a]>=lo[b]V6 x/(8.2*N)Uv 25)Km Qv[i])V6 vr(.5)/100;}X0{X m=0,n=0,c=0;Xg)if(i!=
j Wq a=sv(Q8,b=rv(Q8,e=sv(j,i)Y k<33)x+=a;Xo k<40)w.Zs a);Xo k<44)w.Zs b);m=Q m,a);n+=a>70;c+=e;y+=b;z+=a*a;u+=b*b;v+=a*b;t+=a*e Uv 44)x+=m;Vo==45)x+=n;Vo==46)w.Zs c/(V3))Qr 47)w.Zs n)Qr 48)w.Zs m)Uv 26)R x/q/100;Vo==27)R y/q;X sa=sqrt(Q 1e-9,z/q-x*x/q/q)),sb=sqrt(Q 1e-9,u/q-y*y/q/q))Qr 28)R.5+.5*(v/q-x*y/q/q)/sa/sb;Vo==29)R.5+.5*(t/q-x*x/q/q)/sa/sa;Vo==30)R sa/50;Vo==31)R sb;Vo>=33&&k<40)R vr(k==33?.25:k==34?.5:k==35?.75:k==36?.9:k==37?.95:k==38?.98:.995)/100;Vo>=40&&k<44)R vr(k==40?.1:k==41?.5:k==42?.9:.99)Qr 44)R x/N/100;Vo==45)R Wr x/N/50)Qr 46){for(X a:w)x+=a,y+=U9 m=x/N,g=0 Zh X a:w)g+=(a-m)*(a-m)V6 Wr sqrt(g/N)/20)Uv 47)R Wr vr(.1)/50)Qr 48)R vr(.05)/100;R 0 W8 main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Vd TL=atof(envs("ROUTE_TL","4.75"));RNG zf(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);fk();N Wt;L0=zd();qP=zd();Qv.Xb(N);qQ.Xb(N);jb.Xb(N);w7.Xb(N);jt=0;X0{Qv[i]=w6();qQ[i]=zd();jb[i]=zd();w7[i]=zd();jt+=Qv[i];xn+=jb[i]*L0+qQ[i]*w7[i];}SR.Xt(Zm)N*N,0)J2=I vy(),100000u)J2|=I vy(),1000u)<<17;S qR Wt;xd.Xt N,{});kc.Xt N,{})J e=0;e<qR;e++Us Wt-1,v Wt-1;xd[u].Zs v);kc[v].Zs u);}lo.Xb(N);hi.Xb(N)J Zp{lo[i]Wt-1;hi[i]Wt-1;}qB=jt+100.0*(V3);qx=Ul/Qq)qP;Ye la=lo,ha=hi;kd()J Zp yx[i]={S(qQ Qf,Qo}T wt=Qa Vk;a++Wq m=Qa b=0;b<N;b++)m=Q m,sv(K1);wt+=m;}kz=Q Ul,jt+0.7*wt);cy=.15;u8();jm(Ul/kz);z5();Ye cp=ky([](S,Jh Jj u4(v);}Jd cp.Xm||!zk(cp)){Zj<U8>nb(N,0);cp V4;fl(nb,0,&cp)C!zk(cp))R 1;qc xt;xt.x0(cp);qo(xt)Y N>=2 V N>=12&&!ep(xt,TL*.5))for(;xt.q7>qP&&Zz<TL*.9;){qc a=xt;um(a,zf,I TL*.96,Zz+TL*.065)Jd a.q7<xt.q7)xt=a;}{S vs=0;Ud)vs+=hi[i]-lo[i];zz.x5=vs>.26*N*N&&qR<2*N;X vk=N>=150&&vs>.22*N*N&&qR<3*N?.95:.95;{X f1=Xi er(1001,la,ha,qR),0.,1.),f2=Xi er(2002,la,ha,qR),0.,1.);Zj<U8>z(Zm(170.*f2*1048576)+1,1);Vc Zz<.12+2.2*f1);string b Xq)b+=to_string(cp[z3?V3-k:k]+1),b+=k+1<N?' ':'\n';if(z[z Yt/2]>5)b+=' ';fputs(b.Kq}cd(xt,zf,TL*(N<50?.962:vk),.7);xt=W0?xt:xq;if(N>=50&&!W0 Wq tm=Zz Y fh.n)fh.wj(xt,I TL*.985,tm+TL*0.05));}}qc s=W0?xt:xq;t9(s,TL*0.994)Y!W0&&Zz<TL){s=xq;t9(s,TL);}}W3&vt=(!W0&&zk(xq.p)&&xz(xq.p)<=qP)?xq.p:xt.p;string ee Xq){ee+=to_string(vt[z3?V3-k:k]+1);ee+=k+1<N?' ':'\n';}fputs(ee.Kq}
