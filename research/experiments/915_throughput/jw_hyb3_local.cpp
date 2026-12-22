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
AI VI qu(const void*p_,VI i_){return(VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},4);}AI VI fv(const void*p_,VI i_){return(VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},2)<<16>>16;}AI unsigned ta(VI x_){return __builtin_ia32_movmskps256((VF)x_);}AI bool nb(VH x_){return __builtin_ia32_ptestz256((VL)x_,(VL)x_);}AI void ftz(){__builtin_ia32_ldmxcsr(0x9fc0);}
#else
AI VI qu(const void*p_,VI i_){VI r_;for(int l_=0;l_<8;l_++)r_[l_]=((const int*)p_)[i_[l_]];return r_;}AI VI fv(const void*p_,VI i_){VI r_;for(int l_=0;l_<8;l_++)r_[l_]=((const int16_t*)p_)[i_[l_]];return r_;}AI unsigned ta(VI x_){unsigned r_=0;for(int l_=0;l_<8;l_++)r_|=unsigned(x_[l_]<0)<<l_;return r_;}AI bool nb(VH x_){VL y_=(VL)x_;return!(y_[0]|y_[1]|y_[2]|y_[3]);}AI void ftz(){}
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
#define H for(int
#define X double
#define S int
#define R return
#define Q const
#define D static
#define Zg continue;
#define Zh ;for(
#define Zi uint32_t
#define V float
#define M unsigned
#define Zl vector
#define Zm size_t
#define Zn uint64_t
#define Zo false;
#define Y ;if(
#define Zq i=0;i
#define L [505]
#define U s.p
#define Zt struct
#define Zu void
#define J auto
#define Zw elapsed()
#define Zx memcpy(
#define Zy inline
#define Zz begin()
#define Z0 push_back(
#define Z1 u=0;u<N;u++)
#define Z2 qc&s
#define Z3 qk[j]
#define Z4 bool
#define Z5 __builtin_shuffle
#define Z6 R Zo
#define Z7 H Zq
#define Z8 H j=0;j
#define Z ){S
#define Ya Q Z2,Q qv&m
#define Yb Z2,Q qv&m
#define Yc Q Z2
#define Yd H k=0;k
#define Ye R true;
#define Yf S a=m.a,b=m.b,c
#define B s.PO
#define Yh H k
#define Yi s.q2
#define Yj -numeric_limits<X>::infinity()
#define Yk Zl<S
#define Yl s.PP
#define Ym else
#define C ;H
#define E ){if(
#define Yp __builtin_convertvector
#define Yq Q S
#define Yr 524287)
#define Ys while(IN[IP]>='0'&&IN[IP]<=
#define Yt a=m.a,b=m.b,c
#define Yu (S a,S b)
#define Yv sizeof
#define Yw H j
#define O ;}if(
#define Yy (S a,S b
#define Yz D Zy
#define I min(
#define Y1 (VF*)
#define Y2 alignas(32
#define F ;S
#define P max(
#define Y5 ;fill_n
#define Y6 .size()
#define Y7 D constexpr
#define Y8 break;
#define Y9 Z7<N;i++
#define Xa resize
#define Xb [&](S
#define Xc r.qh
#define Xd D Zu
#define Xe D S
#define Xf w=0;w<WN;w++
#define Xg D X
#define Xh empty()
#define Xi U[k]
#define Xj Z7<n;i++
#define Xk 131071)
#define Xl Z8<N;j++
#define Xm s.at
#define Xn s,m)
#define Xo qg.ql
#define Xp .001*s.qm
#define T ;X
#define Xr assign(
#define Xs clamp(
#define Xt int16_t
#define Xu second
#define Xv X zn,X qf,X
#define Xw &65535
#define Xx >>19)*.000002
#define Xy Ym if(
#define Xz >>17)
#define X0 m.c
#define X1 Yi[v]
#define X2 nth_element
#define X3 short
#define X4 Q V
#define X5 [512]
#define X6 qg.qp[u]
#define X7 ;Yd<N;k++
#define W m.a
#define X9 U[i]
#define Va x=U[a],y=U
#define Vb Yv(S)
#define Vc *s.qm-0.002*rv
#define Vd data()
#define Ve (IN[IP++]-'0')
#define Vf while(
#define Vg s.zr
#define Vh Q X
#define Vi (S)
#define Vj N;k++
#define Vk copy_n
#define Vl v=0;v<N;
#define Vm template
#define Vn zf.qh
#define Vo k+1]
#define Vp IN[IP]==
#define Vq u][v]
#define Vr i][j]
#define Vs Xb i,S j
#define Vt r=0;r<K;r
#define Vu )C a=0;a<N;
#define Vv p8.end(),greater<V>())
#define Vw m.b
#define Vx zf.qp()
#define Vy m.z7
#define Vz __builtin_ctzll
#define V0 Yz Z4
#define V1 .clear()
#define V2 *Y1(m
#define V3 >>32)
#define V4 Zh Zm
#define V5 m.dC
#define V6 Yc,RNG
#define V7 qb::qt
#define V8 Yh=a;k
#define V9 Z7<N;++i
#define Ua {0,1,2,3,4,5,6
#define Ub qp()
#define Uc )Zg S
#define Ud swap
#define Ue Z u
#define Uf N-1
#define Ug X0+1
#define Uh Z2,qb&w,RNG&r,Xv qa
#define Ui Gi+=m.ph;s.Ei+=m.pk
#define Uj 1.0
#define Uk __builtin_ctz
#define Ul )Zg X
#define Um qf,qa
#define Un memset
#define Uo Q Yk>
#define Up s.q7
#define Uq ;Up+=V5;s.Ui;s.k3()
#define Ur Q VF*
#define Us qo(s);
#define Ut S((
#define Uu ;}Ym
#define Uv hi[v]
#define Uw Yi[u]
#define Ux v:xt[u]
#define Uy H a=0;a
#define Uz ]Y v<0)Z6
#define U0 xm(s,m,1
#define U1 yd[v][Xc(I nr[v]
#define U2 ;R
#define U3 lo[v]
#define U4 ze(0,Uf)
#define U5 U[i-1]
#define U6 )if(
#define U7 >>19)
#define U8 p[k]
#define U9 hi[u]
#define Wa Zl<V>
#define Wb s,zf,m
#define Wc s.qm*.001
#define Wd v=0;Ys'9')v=v*10
#define We x=U[p1],y=U[p2
#define Wf D Z4
#define Wg Z6 S
#define Wh Q VI
#define Wi Z3]
#define Wj ;}Zu
#define Wk xw.q0
#define Wl B[b]-B[a]
#define Wm Yl[b]-Yl[a]
#define Wn Q Zi qR=0x1FFFFu;m.ph=Ut n1&qR
#define Wo char
#define Wp 0;X
#define Wq =Vi zd()
#define Wr pn[x]+vs[y]
#define Ws (k+1)*G.KS]
#define Wt Um,q8-1)){kk.wc
#define Wu Yu{R(a<0||b<0)
#define Wv ){X
#define Ww (VI)
#define Wx xn.p.Xh
#define Wy KS)*p;v
#define Wz first
#define W0 H Z1
#define W1 -Yl
#define W2 ;memmove
#define W3 >>16
#define W4 (Zi)
#define W5 qy&&qe
#define W6 St<WN
#define W7 lo[u]
#define W8 }}if(
#define W9 H t=0
#define Qa [i])
#define Qb k*KS),
#define Qc V4 q=0;q
#define Qd Z p1=W,p2=X0
#define Qe X2(p8.Zz,p8.Zz
#define Qf Z Yt=m.j,d=Ug
#define Qg X)Gi*0.001;qL=(X)Ei*0.001
#define Qh Xz)-Ut o1 Xz+(o2 Xz+(o3 Xz
#define Qi pk+=Ut t Xz+(z Xz)-Ut l Xz
#define Qj S(jk Qa,Xt(lo Qa,Xt(hi Qa
#define Qk (Zm
#define Ql ;}S
#define Qm Z7<8;i++
#define Qn ps[Xc(xa)]
#define Qo P 0.,pz.xu-tq)-tn-1.e-12
#define Qp qv&m
#define Qq m.pk
#define Qr 0;H
#define Qs i++)
#define Qt .001+38*I.01
#define Qu Vs E i<0||j==N)R 0.;S
Zt RNG{Zn s;explicit RNG(Zn x):s(x?x:88172645463325252ULL){}Zn Ub{s^=s<<13;s^=s>>7;s^=s<<17;R s;}X uni(){R(Ub>>11)*(Uj/9007199254740992.0)Ql qh(S n){R Vi(((Ub V3*(Zn)W4 n)V3;}};D Q Wo*envs(Q Wo*k,Q Wo*d){Q Wo*v=getenv(k)U2 v?v:d;}D Zl<Wo>IN;D Zm IP=0;Xd fj(){IN.Xa(1<<22);Zm jf=0 Zh;;E jf==IN Y6)IN.Xa(IN Y6*2);Zm r=fread(IN.Vd+jf,1,IN Y6-jf,stdin)Y r==0)Y8 jf+=r;}IN.Xa(jf);IN.Z0 0);}Xd u0(){Vf IN[IP]&&(Vp' '||Vp'\n'||Vp'\r'||Vp'\t'||Vp'\v'||Vp'\f'))IP++;}D ll zd(){u0();ll Wd+Ve;R v;}D Zi vx(){u0();Zi Wd+W4 Ve;v*=1000;if(Vp'.'){IP++;Zi zj=100;Ys'9'){v+=zj*W4 Ve;zj/=10;}}R v;}Xg w5(){u0()T Wd+Ve Y Vp'.'){IP++T f=0.1;Ys'9'){v+=Ve*f;f*=0.1;}}R v;}Xe N;D ll L0,qP;D Zl<X>Qv;D Zl<ll>qQ,jk,dq;D Zl<Zi>SR;D Zl<Yk>>xt,kl;D Yk>lo,hi;Xg kb,qB;Yz Zi sr Wu?0u:SR[Qk)a*N+b];}Yz X sv Wu?0.0:(X)(SR[Qk)a*N+b]&0x1FFFFu)*0.001;}Yz X rv Wu?0.0:(X)(SR[Qk)a*N+b]Xz*0.001;}Yz X wt(X G){R qB==0?0.0:log(P kb+G,1e-12));}Xg qx=Uj;Yz X wu(X G,X qm,X dG E qB==0)R 0.0;if(qm>Uj||kb+G+dG<Uj)R wt(G+dG)-wt(G)T x=dG*qm;if(x>=0.05||x<=-0.05)R wt(G+dG)-wt(G)U2 x*(Uj-x*(0.5-x*(Uj/3.0-x*0.25)));}Yz X u1(X z Wv zc=z>-20.0?z:-20.0;zc=zc<0.0?zc:0.0;int32_t w6=(int32_t)(12102203.0f*(V)zc+1064986823.0f);V r;Zx&r,&w6,Yv r)T v=z>-20.0?(X)r:0.0;R z>=0.0?Uj:v;}Wf xx;D ll jl;D ll xy(Uo&p){ll h2=0,c=jl;H a:p){c+=jk[a]*h2;h2+=qQ[a];}R c;}Xd yv(Uo&p,ll&Gi,ll&Ei){Gi=Ei=0;Yd+1<Vj){Zi v=SR[Qk)U8*N+p[Vo];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Xd ds(Uo&p,X&G,X&qL){ll Gi,Ei;yv(p,Gi,Ei);G=(Qg;}Xg dw(Uo&p Wv G,qL;ds(p,G,qL)U2 wt(G)-(X)xy(p)/(X)qP-0.002*qL;}Wf zk(Uo&p E(S)p Y6!=N)Z6 Yk>q2(N,-1)X7 E U8<0||U8>=N||q2[U8]!=-1)Z6 q2[U8]=k;}W0{if(q2[u]<W7||q2[u]>U9)Z6 H Ux U6 q2[u]>=q2[v])Z6}Ye}Zt e7{S o,p;Xt e,l;};D e7 yw L;D Yk>p9;Xe kt=0;D Zl<Zn>ku,kn;V0 w7 Yu{R(ku[Qk)a*kt+(b>>6)]>>(b&63))&1ULL;}V0 w8 Yu{Q Zn*da=&kn[Qk)a*kt],*ab=&ku[Qk)b*kt]C w=0;w<kt;++w)if(da[w]&ab[w])Ye Z6}V0 ua Yu{R a!=b&&!w7(a,b)&&P lo[a]+1,lo[b])<=I hi[a]+1,hi[b])&&!w8(a,b);}CW Xd kc(){Yk>kv(N,0)C Z1 H Ux)kv[v]++;p9 V1;Yk>st;W0 if(!kv[u])st.Z0 u);Vf!st.Xh Ue=st.back();st.pop_back();p9.Z0 u)C Ux U6--kv[v]==0)st.Z0 v)Ql qS=(N+63)/64;kt=qS;Zl<Zn>w9(Qk)N*qS,0),cx(Qk)N*qS,0)C i=Uf;i>=0;i--Ue=p9[i]C Ux){w9[Qk)u*qS+v/64]|=1ULL<<(v%64)C w=0;w<qS;w++)w9[Qk)u*qS+w]|=w9[Qk)v*qS+w];}}Y9 Z v=p9[i]C u:kl[v]){cx[Qk)v*qS+u/64]|=1ULL<<(u%64)C w=0;w<qS;w++)cx[Qk)v*qS+w]|=cx[Qk)u*qS+w];}}ku=cx;kn=w9;J yx=[&](Q Zl<Zn>&bs,S u){Yk>vt;H w=0;w<qS;w++){Zn x=bs[Qk)u*qS+w];Vf x Z b=Vz(x);vt.Z0 w*64+b);x&=x-1;}}R vt;}C round=0;round<4;round++){Z4 jt=Zo H i=Uf;i>=0;i--Ue=p9[i];Yk>d=yx(w9,u)Y d.Xh)Zg Yk>hs;H v:d)hs.Z0 Uv);sort(hs.Zz,hs.end())F qi=U9 V4 k=0;k<hs Y6;k++)qi=I qi,hs[k]-Vi(k+1))Y qi<U9){U9=qi;jt=true;}}Y9 Z v=p9[i];Yk>a=yx(cx,v)Y a.Xh)Zg Yk>ls;H u:a)ls.Z0 W7);sort(ls.rbegin(),ls.rend())F qi=U3 V4 k=0;k<ls Y6;k++)qi=P qi,ls[k]+Vi(k+1))Y qi>U3){U3=qi;jt=true;W8!jt)Y8}}Wf fk(Q Zl<Wo>&kw,S q3,Yk>*vt=nullptr){Yk>kv(N,0)C Z1 if(!kw[u])H Ux)kv[v]++;Zl<Yk>>u2(N+1);priority_queue<pair<S,S>,Zl<pair<S,S>>,greater<pair<S,S>>>ub;J yy=Xb v,S k E U3<=k)ub.push({Uv,v});Ym u2[U3].Z0 v);}C Z1 if(!kw[u]&&kv[u]==0)yy(u,q3);Yh=q3;k<Vj){H v:u2[k])ub.push({Uv,v});u2[k]V1 Y ub.Xh)Z6 J[h,v]=ub.top();ub.pop()Y h<k)Z6 if(vt)vt->Z0 v)C w:xt[v]U6--kv[w]==0)yy(w,k+1);}Ye}Vm<class ma,class dx>D Yk>pe(ma kx,dx dy){Yk>ky(N),bi(N),vy;Zl<Wo>kw(N)C Vl++v){ky[v]=kl[v]Y6;++bi[Uv];}Yd<N;++k Z ql=0,mc=k Zh
;mc<N;++mc){ql+=bi[mc]Y ql>=mc-k+1)Y8}S qi=-1,zq=k?vy.back():-1;X zm=Yj C Vl++v E kw[v]||ky[v]||U3>k||Uv>mc||Uv<k Ul x=kx(zq,v)Y x>zm){qi=v;zm=x;W8 qi<0)R{};vy.Z0 qi);kw[qi]=1;--bi[hi[qi]]C v:xt[qi])--ky[v];dy(qi);}R vy;}D Yk>kz(Q function<X(S,S)>&kx){R pe(kx,[]Vi{});}D Yk>pg(Uo&fl){Yk>uc(N)X7)uc[fl[k]]=k;R kz(Xb,S v){R-(X)uc[v];});}Xg k2=Uj;Yz X h3 Yu{R sv(a,b)-0.002*k2*rv(a,b);}Xg u3(S v){R qQ[v]==0?1e18:(X)jk[v]/(X)qQ[v];}HX D Zi qd L L;Zt e8{S v;e8(ll x=0):v(S(x)){}operator ll()Q{R v;}};Zt qc{Yk>p,q2;e8 PO[520],PP[520];Zi zr X5={};ll q7=0,Gi=0,Ei=Wp G=0,qL=0,qm=Uj;Zu k3(){G=(Qg;qm=(kb+G>=Uj)?(Uj/(kb+G)):2.0 Wj xz(Uo&e9){p=e9;q2.Xr N,0);U4;q7=xy(p);yv(p,Gi,Ei);k3()Wj ze(S a,S c){V8<=c;k++){q2[U8]=k;PO[Vo=PO[k]+qQ[U8];PP[Vo=PP[k]+jk[U8];}Yh=P a-1,0);k<=c;k++)u4(k)Wj u4(S k Ue=U8;zr[u]=k+1<N?qd[u][p[Vo]:0;}X qD()Q{R wt(G)-(X)q7*qx-0.002*qL Ql at(S k)Q{R(k<0||k>=N)?-1:U8;}};Zt qv{S z7=0,a=0,b=0,c=0,ph=0,pk=0,j=0;ll dC=0;};Yz Zu z3(Yc,Qp Z Yt=X0;S pa=Xm(a-1),x1=U[a],xb=U[b-1],y1=U[b],yc=U[c],nc=Xm(c+1);Zi o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc);Wn)+(n2&qR)+(n3&qR))-Ut o1&qR)+(o2&qR)+(o3&qR));Qq=Ut n1 Xz+(n2 Xz+(n3 Qh);ll OA=Wl,PA=Wm,OB=B[c+1]-B[b],PB=Yl[c+1]W1[b];V5=OB*PA-OA*PB;}V0 qj(Ya Z Yt=X0,dz=b-a,d3=c-b+1;if(dz<=d3){V8<b;k++)H y:xt[Xi]Z q=Yi[y]Y q>=b&&q<=c)Z6}}Ym{Yh=b;k<=c;k++)H x:kl[Xi]Z q=Yi[x]Y q>=a&&q<b)Z6}}Ye}V0 vu(Ya Z Yt=X0,dz=b-a,d3=c-b+1;V8<b;k++U6 k+d3>hi[Xi])Z6 Yh=b;k<=c;k++U6 k-dz<lo[Xi])Z6 R qj(Xn;}Yz Zu u5(Yb Z*p=U.Vd+W,x=Vw-W,y=Ug-Vw,t L Y x<y){Zx t,p,Vb*x)W2(p,p+x,Vb*y);Zx p+y,t,Vb*x)Uu{Zx t,p+x,Vb*y)W2(p+y,p,Vb*x);Zx p,t,Vb*y);}s.ze(W,X0);}Yz Zu vz(Yc,Qp Qd;S We],a=Xm(p1-1),b=U[p1+1],c=U[p2-1],d=Xm(p2+1);Zi o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d);Wn)+(n2&qR)+(n3&qR)+(n4&qR))-Ut o1&qR)+(o2&qR)+(o3&qR)+(o4&qR));Qq=Ut n1 Xz+(n2 Xz+(n3 Xz+(n4 Qh+(o4 Xz);ll OM=B[p2]-B[p1+1],PM=Yl[p2]W1[p1+1];V5=(qQ[y]-qQ[x])*PM+qQ[y]*jk[x]+OM*jk[x]-qQ[x]*jk[y]-OM*jk[y];}V0 x0(Ya Qd,We]C z:xt[x]Z q=Yi[z]Y q>p1&&q<=p2)Z6}H z:kl[y]Z q=Yi[z]Y q>=p1&&q<p2)Z6}Ye}V0 ju(Ya Qd,We]Y hi[x]<p2||lo[y]>p1)Z6 R x0(Xn;}Yz Zu wv(Yb){Ud(U[W],U[X0]);s.ze(W,X0);}Yz S ud(RNG&zf E N<=1)R 1;Zn r=Vx;Zi rb=W4(r V3,rc=W4 r;S lim=(rc<3435973837u)?I Uf,12):(Uf)U2 1+Vi(((Zn)rb*W4 lim)V3;}D Zl<Yk>>q9;D Yk>pl,jg;Xg pn L,vs L,qn L L,jh,u6,k4;Xe q8;Xg bj L L,cy;D ll d4 L L;Xe d5 L,md L;Xd u7(){W0{S l=0,n=0;ll a L;H Vl v++U6 u!=v E w7(u,v)||Uv<=W7)++l;Xy!w7(v,u)&&U3<U9)a[n++]=qQ[v]*jk[u]-qQ[u]*jk[v];}sort(a,a+n);ll*p=d4[u];p[l]=0;Yd<n;++k)p[l+Vo=p[l+k]+a[k]F x=d5[u]=P l,W7),y=md[u]=I l+n,U9);ll z8=*min_element(p+x,p+y+1);Yh=x;k<=y;k++)U8-=z8;}W0 H Vl v++Z l=P d5[u],d5[v]-1),r=I md[u],md[v]-1)Y l>r){bj[Vq=1e5;Zg}J f=Xb k){R d4[u][k]+d4[v][Vo;};Vf l<r Z m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Ym r=m;}bj[Vq=qx*f(l);}}Xd jm(X t){jh=.72;u6=.55;k4=.48;q8=4;H u=0;u<N;++u)H Vl++v)qn[Vq=ua(u,v)?sv(u,v)*t-.002*rv(u,v)-cy*bj[Vq:-1e9;H z5=0;z5<q8;++z5){V9 Wv qi=-1e6,Xu=qi;Z8<N;++j Wv q=z5%2?qn[j][i]-pn[j]:qn[Vr-vs[j]Y q>qi)Xu=qi,qi=q;Xy q>Xu)Xu=q O qi<-10)qi=0;if(Xu<-10)Xu=qi;X&x=z5%2?vs[i]:pn[i];x=.55*x+.45*(u6*Xu+(1-u6)*qi);}}}Xd jv(Yc){H z5=0;z5<2;++z5){V9 Wv qi=-1e6;Z8<N;++j E Yi[z5%2?i:j]==1+Yi[z5%2?j:i]Ul q=z5%2?qn[j][i]-pn[j]:qn[Vr-vs[j];qi=P q,qi)O qi<-10 Ul&x=z5%2?vs[i]:pn[i];x=(x+qi)*.5;}}}Xd z4
(){q9.Xr N,{}Vu++a){J&jd=q9[a]C b=0;b<N;++b)if(ua(a,b))jd.Z0 b)F ql=I 24,S(jd Y6));partial_sort(jd.Zz,jd.Zz+ql,jd.end(),Xb x,S y){R qn[a][x]-jh*vs[x]>qn[a][y]-jh*vs[y];});jd.Xa(ql);}pl.Xr(Zm)N*24,0);jg.Xr N,0 Vu++a){jg[a]=Vi q9[a]Y6;copy(q9[a].Zz,q9[a].end(),pl.Zz+Qk)a*24);}}Zt ue{S qp L[16];M Wo cz L[16][16],ja L[16];Zu v0(){Y9)Z8<ql;j++Z n=0;Yd<ql;k++U6 qp[i][k]>=0&&qp[i][k]!=qp[Vr)cz[Vr[n++]=k;ja[Vr=n;}}S uf(S i,S j,M ug Z n=ja[Vr;R n?cz[Vr[(ug*n)>>8]:j Ql ql=0,qk=Wp ko[16]{};Zu d6(Yc,X k5 E ql==16 Z bk=0,d7=-1,me=0;S rd[16]{};Yd<Uf;++k){J jd=qp[Xi];Z8<16;j++)rd[j]+=jd[j]==U[Vo;}Z7<16;i++E rd[i]>d7)d7=rd[i],bk=i;if(ko[i]<ko[me])me=i;}qk=d7*10>=N*9?bk:me;if(k5<ko[qk])R;}ko[qk]=k5;V9)qp[X9][qk]=Xm(i+1);qk=(qk+1)&15;ql=I ql+1,16);v0();}};D ue qg;Xe zb L,zg L;Xe uh L,x4 L,na;Xe c2,pq;Xg c3,yz;Xd kd(V6&zf E N<4)R;Xg ev L,mf L;Z7+1<N;++i Z a=X9,b=U[i+1];ev[i]=sv(a,b)Vc(a,b)F mg=0;Z8<Xo;j++)mg+=qg.qp[a][j]==b;uh[a]=mg;ev[i]+=c3*(.001+40*s.qm)*mg/16.;mf[i]=ev[i];}na=0;uh[U.back()]=0;Xl)if(uh[j]<c2)x4[na++]=j;S c4=((Uf)*58)/100;X2(mf,mf+c4,mf+(Uf))T thr=mf[c4]F q3=0;V9 E i+1==N||ev[i]<thr||i-q3+1>=16||!Vn(16)){Yh=q3;k<=i;++k){zb[Xi]=i-k+1;zg[Xi]=k-q3+1;}q3=i+1;}}}Xe ps L,xa=0;Xg y4 L;Xd k6(Yc){D pair<X,S>xu L;S n=0;Yd+1<N;++k Z a=Xi,b=U[Vo T v=sv(a,b)Vc(a,b);xu[n++]={v-P v,y4[a])-k4*vs[b],a};}xa=P 1,I n,N/10));X2(xu,xu+xa-1,xu+n);Z7<xa;++i)ps[i]=xu[i].Xu;}Wf jw(V6&zf,Qp,M qe=0){Zn r0=Vx;Zi b0=W4(r0 V3,b1=W4 r0;if(N>=5&&b0<(qe?3650722201u:2018634629u)Z x=Vi(((Zn)b1*W4 N)V3,y;{Yq xb=Yi[ps[((b1 W3)*W4 xa)W3]],h4=-Vi((xa!=0)&((b1&0xFFFFu)<16384u));x=(xb&h4)|(x&~h4);}Yq px=U[x];Q Zi cs=I qe?qe:24u,W4 jg[px]);Zn r1=Vx F pt=0;if(qe&&Xo>=4&&(r1 V3<1073741824u Z v=qg.qp[px][Vn(Xo)Uz y=X1;}Xy!cs||W4(r1 V3<687194767u)y=Vi(((Zn)W4 r1*W4 N)V3;Ym{Zi k1=1u+W4(((Zn)W4 r1*cs)V3 F y5=pl[Qk)px*24+Vn(Vi k1)];y=Yi[y5&0xFFFF];pt=y5 W3 O y==x||y==x+1)Z6 Zn r2=Vx F re=(qe||W4(r2 V3<2576980378u)?I 6,N):N;S ke=1+Vi(((Zn)W4 r2*W4 re)V3;Q Z4 lt=x<y;Z4 sd=(r2&1ULL)!=0;if(pt&&((r2>>40)&3ULL))sd=(pt==2)Y qe&&((r2>>42)&7ULL)<3ULL Z rg=sd?zb[U[y]]:zg[px];ke=rg Ql a1=sd?x+1:P 0,x-ke+1),b1p=sd?y:x+1,c1=sd?I Uf,y+ke-1):y-1;S b2=sd?I x,y+ke):P y+1,x-ke+1);Vy=0;W=lt?a1:y;Vw=lt?b1p:b2;X0=lt?c1:x;z3(Xn;Ye}if(N>=3&&b1<1073741824u Z p1=Vn(N),d=1+ud(zf),p2=p1+d;if(p2>=N)Z6 Vy=1;W=p1;X0=p2;Vw=-1;vz(Xn;Ye}Zi rl=W4(Vx V3 F jf=1+(rl>=2362232013u)+(rl>=3435973837u)Y rl>=3951369912u)jf=4+Vn(5)F d=ud(zf),i=Vn(N);Q Z4 fw=(Vx&1ULL)!=0;Vy=0;W=fw?i:i-d;Vw=fw?i+jf:i;X0=fw?i+jf+d-1:i+jf-1;if(W<0||Vw<=W||X0<Vw||X0>=N)Z6 z3(Xn;Ye}V0 rh(V6&zf,Qp,S kj,S ui){Zn r=Vx F x=Vn(N),y Y(r&7)<2&&xa)x=Yi[ps[Vn(xa)]]F u=U[x]Y(r&24)&&jg[u])y=Yi[pl[24*u+Vn(1+Vn(I 12,jg[u])))]Xw];Xy(r&32)&&Xo>=4 Z v=X6[Vn(Xo)Uz y=X1 Uu y=Vn(N)Y y==x||y==x+1)Wg a=I x+1,y),c=P x+1,y)F p=1+Vn(kj),q=1+Vn(kj)Y(r&192)==0)p=zb[U[y]],q=zg[u]Y((r>>12)&15)<(M)ui)q=p;S b,d;if(r&512){b=a;d=c;a-=p;c-=q Uu b=a+p,d=c+q;if(a<0||b>=c||d>N)Z6 Vy=2;W=a;Vw=b;X0=d-1;m.j=c;J bl=Vs Z x=Xm(i-1),y=Xm(j-1),v=Xm(i),w=Xm(j);Zi l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);m.ph+=Ut t&Xk+(z&Xk)-Ut l&Xk+(h&Xk);m.Qi+(h Xz);};bl(a,c);bl(b,d);V5=(B[d]-B[b])*(Yl[c]W1[a])-(Yl[d]W1[b])*(B[c]-B[a]);Ye}V0 uj(Ya Qf;V8<b;k++)H v:xt[Xi]U6 X1>=b&&X1<d)Z6 Yh=c;k<d;k++)H v:kl[Xi]U6 X1>=b&&X1<c)Z6 Ye}V0 mh(Ya Qf;V8<b;k++U6 k+d-b>hi[Xi])Z6 Yh=c;k<d;k++U6 k+a-c<lo[Xi])Wg xv
=d-c-(b-a)Y xv)Yh=b;k<c;k++U6 k+xv<lo[Xi]||k+xv>hi[Xi])Z6 R uj(Xn;}Xd ww(Yb Qf;S uk L;J p=U.Vd;copy(p+a,p+b,uk);copy(p+c,p+d,uk+(b-a))W2(p+a+(d-c),p+b,(c-b)*Vb);copy(uk,uk+(b-a),p+d-(b-a));copy(uk+(b-a),uk+(b-a)+(d-c),p+a);s.ze(a,d-1);}V0 xl(Ya){R Vy==2?mh(Xn:Vy==0?vu(Xn:ju(Xn;}Yz Zu zx(Yb E Vy==2)ww(Xn;Xy Vy==0)u5(Xn;Ym wv(Xn Uq;}Yz X xm(Ya,S mi,X qf=Uj E mi==0)R-(X)V5*qx;Vh v=wu(s.G,s.qm,(X)m.ph*0.001)-qf*(X)V5*qx-(X)Qq*2e-6;R(Up+V5>qP&&V5>0)?Yj:v;}Xg k7(V6&zf,S mi Wv v1=0;S d8=Qr it=0;it<4000&&d8<600;it++){qv m Y!jw(Wb)Ul d=xm(s,m,mi)Y d<0&&isfinite(d)){v1+=-d;d8++;}}R d8?(v1/d8)/0.9:1e-6;}D qc xn;Xg kf=Yj;Xd qo(Yc E Up>qP)R;X f=s.qD()Y f>kf){kf=f;xn=s;}}Xd ul(Z2,RNG&zf,X qs){qc k8=s;X T0=k7(s,zf,0),qM=T0,zn=Uj/qM,q3=Zw Zh long it=0;Up>qP;it++E(it&255)==0 Wv t=Zw Y t>qs)Y8 X qz=(t-q3)/P 1e-9,qs-q3);qM=T0*pow(1e-4,qz);zn=Uj/qM;}qv m Y!jw(Wb)Ul d=xm(s,m,0)Y d<0&&zf.uni()>=u1(d*zn))Zg if(!xl(Xn)Zg zx(Xn Y Up<k8.q7)k8=s;}s=std::move(k8);}Zt qb{Y7 S qw=1000000;Z4 z6=Zo S q0=0,q1 L={},qO[520],zl L;Y2)Xt fm[528]{},fn[528]{},qn[528]{};Zu d9(Yc){Yd<N;++k Z&w=zl[Xi];w=Xs w+(qO[k]?2:-1),4,20);}xz(s);Yd<N;++k)q1[Vo=q1[k]+qO[k];q0=q1[N];}Xe qt(S v,S k){R P{0,U3-k,k-Uv})Wj kq(Yc,S k Z v=Xi;fm[k]=U3-k;fn[k]=k-Uv;qn[k]=zl[v];qO[k]=qn[k]*qt(v,k)Wj xz(Yc){Yd<N;++k)kq(s,k)Ql zh(Q Qp)Q{R q0?q1[Ug]-q1[W]:0 Ql u8 Yy,S e)Q{D Q VH id=Ua,7,8,9,10,11,12,13,14,15};VH v1{},h5{};J u9=[](Q Xt*p)AL{VH v;Zx&v,p,Yv v)U2 v;}C r=0;r<2;r++){Q X3 sh=r?a-b:e-b;Yq to=r?e:b;H i=r?b:a;i<to;i+=16){VH x=u9(fm+i)-sh,y=u9(fn+i)+sh,d=x>y?x:y;d=d>0?d:(VH){}Y i+16>to)d&=id<X3(to-i);h5|=d>8;v1+=d*u9(qn+i)O!nb(h5))R qw O nb(v1))R 0;VI t=(Ww v1<<16 W3)+(Ww v1 W3)U2 t[0]+t[1]+t[2]+t[3]+t[4]+t[5]+t[6]+t[7];}using qG=X3 __attribute__((__vector_size__(16)));Vm<class ya>Z4 cp(S xd,S to,S sh,S&q4,ya&x5)Q{if(xd>to)Ye S i=xd;D Q qG id=Ua,7};qG v1{},nd{};J u9=[](Q Xt*p){qG v;Zx&v,p,Yv v)U2 v;}Zh;i<=to;i+=8){qG x=u9(fm+i)-X3(sh),y=u9(fn+i)+X3(sh);qG d=x>y?x:y;d=d>nd?d:nd;if(i+7>to)d&=id<=X3(to-i);qG jx=d>X3(8)Y __builtin_memcmp(&jx,&nd,Yv jx))Z6 v1+=d*u9(qn+i);}q4+=v1[0]+v1[1]+v1[2]+v1[3]+v1[4]+v1[5]+v1[6]+v1[7]U2!x5(q4);}Vm<class ya>S xe(Ya,S k9,ya x5)Q{if(z6)R 0;Q Yf=X0;if(Vy==2 Z j=m.j,d=c+1,z=-k9 Y!cp(a,b-1,d-b,z,x5)||!cp(j,c,a-j,z,x5)||!cp(b,j-1,d-j-b+a,z,x5))R qw;R z O Vy Z Va[c],u=qt(x,c),v=qt(y,a)Y P u,v)>8)R qw;R qn[a]*u+qn[c]*v-qO[a]-qO[c]O fn[a]+c-b+1>8||fm[b]+b-a>8)R qw;Yq z=u8(a,b,c+1)U2 z==qw?z:z-k9 Wj jo(Ya,S q4 E z6)R;Yq bn=q0;q0+=q4;Yq a=W,c=X0;if(Vy==1){kq(s,a);kq(s,c)Uu V8<=c;++k)kq(s,k)Y q0){Yh=bn?a:0;k<=(bn?c:Uf);++k)q1[Vo=q1[k]+qO[k]Y bn&&q4)Yh=c+2;k<=Vj)q1[k]+=q4;}}};Xg c5;D Vh um=0.253,c6=1.29,yb=1.16;D Vh ri=2.4;Xd mj(Yc,S u Z i=Uw,ql=Wp r=1./(Qt,s.qm))T xu[24],zj=0.002+100.0*s.qm;S*jd=pl.Vd+24*u;H v:q9[u]Z j=X1,p=Xm(j-1)T u4=sv(u,v)Vc(u,v),rj=sv(p,v)Vc(p,v)F dv=V7(v,i+(i<j)),du=V7(u,j-(i<j));ll er,et;if(i<j){ll om=B[j]-B[i+1],pm=Yl[j]W1[i+1];er=qQ[v]*pm-jk[v]*om;et=om*jk[u]-pm*qQ[u]Uu{ll om1=B[i+1]-B[j+1],pm1=Yl[i+1]W1[j+1],om2=B[i]-B[j],pm2=Yl[i]W1[j];er=om1*jk[v]-pm1*qQ[v];et=qQ[u]*pm2-jk[u]*om2;}X c7=zj*I 0.5,0.06*dv)+Xs 0.65*X(er)*qx,-0.5*zj,2.0*zj)T c8=zj*I 0.5,0.06*du)+Xs 0.65*X(et)*qx,-0.5*zj,2.0*zj)F y5=((c7<=c8?2:1)<<16)|v;X y6=p<0?0:rj-pn[p]T zm=u4-c5*bj[Vq-k4*y6-(1-k4)*vs[v]*jh-I c7,c8)-zj*(0.25*abs(i-j)/N)Y p>=0)zm-=yz*zj*(uh[p]/16.0)Y v==q9[u].front())zm+=.35
*zj;X z=u4*r,h6=z-(vs[v]+pn[u])*r,di=abs(i+1-j),rn=r*bj[Vq T pu=et*(r*qx),pv=er*(r*qx)T va=Xs I pu+.1*du,pv+.1*dv),-1.,3.)T xw=.29*I 8.,.2*I du,dv))-.74*I 1.,.2*du)-.54*I 1.,.2*dv)T x6=1.9*z+3.02*h6-1.16*P 0.,h6)-1.18*y6*r-1.37*I 1.,rn);x6+=xw-.4*I 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==q9[u].front());x6-=c6*(p>=0?uh[p]/16.:0.);x6-=yb*(.39*Xs pu,-1.,3.)+.25*Xs pv,-1.,3.)-.24*Xs I pu,pv),-1.,2.)+.71*va+.51*Xs va,0.,2.));zm=(1.-um)*zm*(r*4.9)+um*x6-ri*(i+1==j)F k=ql++;Vf k&&xu[k-1]<zm){xu[k]=xu[k-1];jd[k]=jd[k-1];--k;}xu[k]=zm;jd[k]=y5;}}Xg jy(Yc Wv v1=0.0;H Vl++v)v1+=abs(X(qQ[v])*Yl[N]-X(jk[v])*B[N])*qx;R Xs 0.003*N/(v1+0.1),0.45,4.0);}Xe vb L[32],ml[25][32];Xd mm(S u,M sh Z cs=I sh,(M)jg[u]);Z7<32;++i Z h=ml[cs][i];vb[u][i]=cs?pl[u*24+h]:u;}}Xd mo(M sh){Z7<=N;Qs qd[i][N]=qd[N][i]=0;Yh=1;k<=24;++k Wv c9=0,g=0;S j=Qr i=1;i<=k;++i)g+=Uj/i;Z7<k;++i){c9+=g/k;g-=Uj/(i+1);Vf j<32&&(j+.5)<32*c9)ml[k][j++]=i;}}H u=0;u<N;++u){mm(u,sh)C Vl++v)qd[Vq=(sr(u,v)&Xk+((sr(u,v)Xz<<19);}}Xe mp=2,ro=6,mr=3;V0 ga(V6&zf,Qp){Zn r=Vx F u=Ut Zn(Zi(r))*N)V3 Y S(r>>56&15)<pq&&na)u=x4[((r W3 Xw)*na)W3];Xy(r&3)==0&&xa)u=ps[((r W3 Xw)*xa)W3]F id=0,x=Uw,e=vb[u][(r>>35)&31]F v=e Xw;if(Ut r>>47)&7)<mp&&Xo>=4){id=((r>>56)*Xo)>>8;v=X6[id]Y v<0||Xm(x+1)==v){id=qg.uf(u,id,(r>>4)&255);v=X6[id Uz}e=v Ql y=X1 Y y==x||y==x+1)Z6 Z4 x7=x<y;Z4 za=((e W3)&&((r>>40)&3))?Z4(e Xz:Z4(r>>42&1)F ke=1+Ut(r>>50 Xw)*ro)>>14)Y Ut r>>43)&7)<mr)ke=za?zb[v]:zg[u];{if(za?(x+S(x7)<U3-8||x+S(x7)>Uv+8):(y-S(x7)<W7-8||y-S(x7)>U9+8))Z6}if(!(e W3)&&mp>S(r>>47&7)&&Xo>=4 Z bo=id;ke=1;if(za){Vf y+ke<N&&qg.qp[U[y+ke-1]][bo]==U[y+ke])++ke Uu{Vf x>=ke&&qg.qp[U[x-ke]][bo]==U[x+1-ke])++ke;}}S z=za?y+ke:x+1-ke;S a=W=x7?I x+1,P 0,z)):y;S b=Vw=x7?(za?y:x+1):I x,P y+1,z))F c=x7?P y,I N,z)):x+1;X0=c-1;S i=a?U[a-1]:N,j=U[b-1],k=U[c-1],A=U[a],qO=U[b],qN=c==N?N:U[c];Zi g=qd[i][qO]+qd[j][qN]+qd[k][A],h=Vg[i]+Vg[j]+Vg[k];m.ph=S(g&Yr-S(h&Yr;Qq=S(g U7-S(h U7;V5=(B[c]-B[b])*(Wm)-(Yl[c]W1[b])*(Wl);Ye}Xe kr L[6],xc L,gb;Xg gc,jb;D Xt ji L L;Yz S vc(Yc,S a,S c Ue=U[a-1],v=U[c-1],Va[c]U2 ji[u][y]+ji[v][x]-ji[u][x]-ji[v][y];}Xd un(Yc,S u Z a=Uw+1,n=0,k[6]Y a<N)H z=0;z<jg[u];z++Z b=Yi[pl[24*u+z]Xw]F d=abs(b-a)Y!b||d<2 Uc v=U[b-1],Va[b]F A=V7(x,b)+V7(y,a)F qP=V7(u,b-1)+V7(v,a-1)F g=vc(s,a,b)-S(gc*28000*(X(d)/N+.16*I 9,I A,qP))))Y n>=6&&g<=k[5]Uc t=I n,5);Vf t&&k[t-1]<g)k[t]=k[t-1],kr[u][t]=kr[u][t-1],--t;k[t]=g;kr[u][t]=y;n=I 6,n+1);}xc[u]=n;}V0 gf(V6&r,Qp,S kj,S ui Ue=Xc(N),x=Uw+1 Y!xc[u]||x>=N)Wg y=Yi[kr[u][Xc(1+Xc(xc[u]))]]Y x>y)Ud(x,y)Y!x||x+1>=y)Wg a=0,b=0,c=0,d=Wp qi=-1e99;Z8<gb;j++){Zn w=r.Ub F i=1+Ut(w V3*kj)V3 F k=(w&15)<(M)ui?i:1+Ut(w>>8 Xw)*kj)W3)F A=x-(w&16?i:0),qN=y-(w&16?k:0),qP=A+i,qO=qN+k Y!A||A<0||qP>=qN||qO>=N Uc f=w&16?vc(s,A,qN):vc(s,qP,qO);ll q7=(B[qO]-B[qP])*(Yl[qN]W1[A])-(Yl[qO]W1[qP])*(B[qN]-B[A])T q=f-q7*jb;if(q>qi)qi=q,a=A,b=qP,c=qN,d=qO,V5=q7 O!a)Z6 Vy=2;W=a;Vw=b;X0=d-1;m.j=c;J js=Vs Z x=U5,y=U[j-1],v=X9,w=U[j];Zi l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);m.ph+=Ut t&Xk+(z&Xk)-Ut l&Xk+(h&Xk);m.Qi+(h Xz);};js(a,c);js(b,d);Ye}Xg vd[4096];Xe ms,mt;V0 fan(V6&r,Qp,Xv gg,X&zo){Zn a=r.Ub,b=r.Ub F u=Ut Zn(Zi(a))*N)V3 Y S(a>>56&15)<pq&&na)u=x4[((a W3 Xw)*na)W3];Xy!(a&3)&&xa)u=ps[((a W3 Xw)*xa)W3]F i=Uw+1,e=vb[u][a>>35&31],v=e Xw;if(S(a>>46&7)<mp&&Xo>=4){v=X6[(a>>56)*Xo>>8 Uz e=v Ql j=X1 Y i==j||i-1==j)Z6 Z4 za=e W3
&&(a>>40&3)?Z4(e Xz:Z4(a>>42&1)Y za?V7(v,i-(i>j))>8:V7(u,j-(i<=j))>8)Wg x=i==N?N:X9,y=!j?N:U[j-1];ll q=B[j]-B[i],p=Yl[j]W1[i]T qK=qx*qf*p,qF=qx*qf*q;S ke=S(a>>43&7)<mr?(za?zb[v]:zg[u]):1+Ut(a>>50)*mt)>>14)F mn=i<j?(za?j+1:0):j+1,mx=i<j?(za?N:i-1):i-1;if(mn>mx)Wg k=za?I mx,j+ke):P mn,i-ke);Zi l=qd[Vq,h=Vg[u]+Vg[y];Vh zj=Wc;X th=1/zn,qi=0;S mv=-1;W9;t<ms;t++Z w=k+(za?t:-t)Y w>mx||w<mn)w=za?mn+t-1:mx-t+1;if(w<mn||w>mx)Y8 S o=w?U[w-1]:N,d=w<N?U[w]:N;Zi ge=l+qd[y][d]+qd[o][x],k9=h+Vg[o]F dg=S(ge&Yr-S(k9&Yr,dr=S(ge U7-S(k9 U7 T z9=vd[b&4095]*th;X z=gg+dg*zj-dr*2e-6-(B[w]-B Qa*qK+(Yl[w]W1 Qa*qF+z9;if(z>qi){qi=z;zo=z9;mv=w;m.ph=dg;Qq=dr;Y8}b>>=12 O mv<0)Z6 k=mv;W=I{i,j,k});X0=P{i,j,k})-1;Vw=i+j+k-W-X0-1;V5=(B[k]-B Qa*p-(Yl[k]W1 Qa*q;Ye}Xe uq,pw;Wf rp(Yb,qb&w,X z9,X qf,X qa,RNG&r Z Yt=Ug;Z4 zv=b-a<c-b;if(I b-a,c-b)>4||c-a<3)Z6 Zn wx[8]={};J&jd=zv?kn:ku;J js=Xb v){J*p=&jd[kt*v]C z=0;z<kt;z++)wx[z]|=p[z];}F l=zv?b:a,h=zv?c:b;Yh=zv?a:b;k<(zv?b:c);k++)js(Xi)F p L,t L,n=0,f=0;Z4 mw=pw&&Xc(16)<pw;S kg=-1;H d=0;d<h-l;d++Z k=zv?l+d:h-d-1,x=Xi;Z4 my=wx[x>>6]>>(x&63)&1 Y!my&&mw&&k==kg){my=true;js(x)O my E n>=uq)Z6 t[n++]=x;if(mw&&((zv?zb[x]:zg[x])>1))kg=k+(zv?1:-1)Uu p[a+f++]=x O!n||!f)Z6 if(zv){copy(U.Zz+a,U.Zz+b,p+a+f);copy(t,t+n,p+c-n)Uu{reverse(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);copy(U.Zz+b,U.Zz+c,p+a+n)Ql dg=0,de=0,xe=-w.zh(m),u=Xm(a-1),v=u;ll po=B[a],dc=Qr i=a;i<=c;i++Z x=i==c?Xm(c):p[i],y=Xm(i);Zi j=sr(u,x),k=sr(v,y);dg+=S(j&Xk-S(k&Xk;de+=S(j Xz-S(k Xz;u=x;v=y;if(i==c)Y8 S d=V7(x,i)Y d>8)Z6 xe+=d*w.zl[x];dc+=(po-B[Yi[x]])*jk[x];po+=qQ[x]O Up+dc>qP||dg*Xp-de*2e-6-qf*dc*qx+z9<=qa*xe)Z6 copy(p+a,p+c,U.Zz+a);s.ze(a,c-1);Up+=dc;s.Gi+=dg;s.Ei+=de;s.k3();w.jo(s,m,xe);Ye}Xg y7[65536],bp,v2;Xe gh,bq;Wf mz(V6&r,Qp,Xv qa,X&zo Z a=(xa&&Xc(4)==0)?(Yi[Qn]+1)%N:Xc(N)F jf=I N-a,Xc(16)<bq?zb[U[a]]:1+Xc(gh))F b=a+jf,Va[b-1],fd=0,fe=N-jf;H i=a;i<b;i++Ue=X9;fd=P fd,W7-i+a);fe=I fe,U9-i+a)C v:kl[u]U6 X1<a)fd=P fd,X1+1)C Ux U6 X1>=b)fe=I fe,X1-jf)O fd>fe)Wg l=Xm(a-1),h=Xm(b);J zm=Vs){Zi z=sr(i,j)U2 S(z&Xk*Wc-S(z Xz*2.e-6;}T jh=qf*qx*(Wm),br=qf*qx*(Wl)T c0=zm(l,x)+zm(y,h)-zm(l,h)-jh*B[a]+br*Yl[a];M rq=r.Ub Xw;X qM=bp/zn,ss=0;S q2=-1;X qi=c0+qM*v2*y7[r.Ub Xw]-I 2.e-3,qa*8);Yh=fd;k<=fe+jf;k++E(k>=a&&k<=b)||(k<a?k:k-jf)<fd||(k<a?k:k-jf)>fe Uc i=Xm(k-1),j=Xm(k)T z=zm(i,x)+zm(y,j)-zm(i,j)-jh*B[k]+br*Yl[k]T nx=y7[(rq+k)Xw]*qM;if(z+nx>qi)qi=z+nx,q2=k,ss=nx O q2<0)Z6 W=I a,q2);X0=P b,q2)-1;Vw=q2<a?a:b;z3(Xn;zo=P 0.,ss);Ye}Xe ne,yd L[12],nr L;Xd zs(){H Vl v++Z n=Wp uc[12]C Z1{if(qn[Vq<-1e6 Ul x=qn[Vq-jh*pn[u]F t=I 11,n)Y n==12&&x<=uc[11])Zg Vf t&&x>uc[t-1])uc[t]=uc[t-1],yd[v][t]=yd[v][t-1],t--;uc[t]=x;yd[v][t]=u;n=I 12,n+1);}nr[v]=n;}}Xe ve;Xg jp,zy,vf;Xg y8,m0,m1,zw;D array<ll,3>m2[24];Xe q6;Xe nf,vg;Xg y9;Xe fo L L;Xe bt,m3;Vm<class qM,class qG>AL Yz Zu h7(qM*A,S x,S y,S Wz,S Xu){qM t[528];Yq n=x+y,qS=32/Yv(qM);J zo=[](qM*to,Q qM*xd,S n,qM js)AL{S i=0;qG v Zh;i+qS<=n;i+=qS){Zx&v,xd+i,32);v+=js;Zx to+i,&v,32)O i<n E n>=qS){Zx&v,xd+n-qS,32);v+=js;Zx to+n-qS,&v,32)Uu for(;i<n;Qs to[i]=xd[i]+js;}};zo(t,A,n,0);zo(A,t+x,y,Wz);zo(A+y,t,x,Xu);}Yz Zu ur(Z2,qb&w,Q Qp,S q4 E w.z6){zx(Xn;R;}Yq a=W,x=Vw-a,y=Ug-Vw,n=x+y,e=a+n,q=I x,y)F*p=U.Vd Y q<=4){D Wh id=Ua,7};D Q VS is=Ua,7};Q Z4 up=x<=y;Yq l=n-q,xd=up?q:-q,Wz=up?0:q,cq=a+(up?l:0),rt=up?a:Vw;Yq dO=up
?S(B[a]-B[Vw]):S(B[e]-B[Vw]),dP=up?S(Yl[a]W1[Vw]):S(Yl[e]W1[Vw])F wy[4];Yd<q;k++)wy[k]=p[rt+k]F*Q TO=(S*)B+1,*Q TP=(S*)Yl+1;J xv=Xb o)AL{Yq k=a+Wz+o;Wh in=id<l-o;Q VS is2=is<X3(l-o);J ng=Xb*A,S js)AL{VI v,w;Zx&v,A+k+xd,32);Zx&w,A+k,32);v=in?v+js:w;Zx A+k,&v,32);};J ni=[&](Xt*A,S js)AL{VS v,w;Zx&v,A+k+xd,16);Zx&w,A+k,16);v=is2?v+X3(js):w;Zx A+k,&v,16)U2 v;};ng(p,0);ng(TO,dO);ng(TP,dP);ni(w.fm,xd);ni(w.fn,-xd);ni(w.qn,0);}Y up)H o=0;o<l;o+=8)xv(o);Ym H o=(l-1)&~7;o>=0;o-=8)xv(o)F uo=TO[cq-1],up2=TP[cq-1];Yd<q;k++){Yq v=wy[k],z=cq+k;Q J&f=yw[v];p[z]=v;TO[z]=uo+=f.o;TP[z]=up2+=f.p;w.fm[z]=f.e-z;w.fn[z]=z-f.l;w.qn[z]=w.zl[v];}V8<e;k++)Yi[U8]=k Uu{S*z=p+a,t L Y x<y){Zx t,z,Vb*x)W2(z,z+x,Vb*y);Zx z+y,t,Vb*x)Uu{Zx t,z+x,Vb*y)W2(z+y,z,Vb*x);Zx z,t,Vb*y);}ll o=B[a],r=Yl[a];V8<e;k++Z v=U8;J&z=yw[v];X1=k;B[Vo=o+=z.o;Yl[Vo=r+=z.p;w.fm[k]=z.e-k;w.fn[k]=k-z.l;w.qn[k]=w.zl[v];}}S bn=w.q0;w.q0+=q4;if(bn||w.q0 Z q3=bn?w.q1[a]:0;V8<e;k+=8){VS u,v,c;Zx&u,w.fm+k,16);Zx&v,w.fn+k,16);Zx&c,w.qn+k,16);u=u>v?u:v;u=u>0?u:(VS){};u*=c;VI d=Yp(u,VI);Zx w.qO+k,&d,32);}V8<e;k++)w.q1[Vo=q3+=w.qO[k]Y w.q0 E!bn)fill(w.q1+1,w.q1+a+1,0)Y!bn)fill(w.q1+e+1,w.q1+N+1,q3);Xy q4)Yh=e+1;k<=Vj)w.q1[k]+=q4;W8 W)s.u4(W-1);s.u4(W+y-1);s.u4(X0)Uq;}Zt v3{S ye L[16],qk=0;Z4 x4=Zo Zu xr(){W0 fill_n(ye[u],16,-1)C Z1 W9;t<Xo;t++Z v=X6[t]Y v>=0)ye[v][t]=u;}}Zt nj{S i,j,k;}F gi(Yc,S g,nj*ru,S cr E!x4||Xo<4)R 0;Yq u=U[g-1],v=U[g]F m=0,l=0,r=0,k9[4],vt[4],t=qk;J nk=Vs,S k E i<j?(k<i||k>j):(k>j&&k<i))ru[m++]={i,j,k};}Y++qk>=Xo)qk=0;J js=Vs,S t Z a=U5,b=U[j]F h=i-1,k=j+1;h=P 0,i-zg[a]),k=I N,j+zb[b]);nk(i,j,k);nk(i,j,h);};constexpr S wz=2;H z=0;z<Xo;z++){t=(t+1==Xo?0:t+1)F a=ye[v][t],b=X6[t]Y a==u||b==v Uc i=a==-1?-1:Yi[a]+1,j=b==-1?-1:Yi[b]Y i==-1&&j==-1)Zg Z4 p=l<wz&&a!=-1&&i!=g+1,q=r<wz&&b!=-1&&j+1!=g;H x=0;x<l;x++U6 k9[x]==a)p=Zo H x=0;x<r;x++U6 vt[x]==b)q=Zo if((p||q)&&a!=-1&&b!=-1&&i!=g+1&&j+1!=g)nk(g,j,i)Y p){k9[l++]=a;js(i,g,t)O q){vt[r++]=b;js(g,j,t)O l>=wz&&r>=wz)Y8}R m;}}zz;Zt Tide{S at=2048,gj[32768]F xr(ll c,ll g,ll e)Q{Zn t=c*0x9e3779b97f4a7c15ULL+g*0x8790f6a1bc12b059ULL+e*0xd6e8feb86659fd93ULL;R t>>49;}Z4 m4(Ya,X jz)Q{R at-gj[xr(Up+V5,s.Gi+m.ph,s.Ei+Qq)]<=32 Wj x8(Yc){gj[xr(Up,s.Gi,s.Ei)]=++at;}}vv;Xe vh[24][3],bu[24][3];Zt rx{X zi=0,yf=0,j2,km,j3,z8=0,rr[506],bb[506];V rf[506],bf[506];Zu xz(){zi=0 Wj jo(Yc,X qz){j2=Xp;km=Qt,s.qm)T x9 L;Vk(pn,N,rr);Vk(vs,N,bb);rr[N]=bb[N]=-1e9;Yd<Uf;k++Ue=Xi,v=U[Vo;M e=Vg[u];x9[k]=pn[u]+vs[v]-(e&Yr*j2+(e Xx Ql x=Uf-P 1,N/32);X2(x9,x9+x,x9+Uf)T h=x9[x]+.035*km Y!z8)z8=h;Ym z8+=.22*(h-z8);yf=P.03*km,z8);zi=.855;zi*=Xs.958-qz,0.,.16)*6.25;j3=.70*km;H u=0;u<=N;u++)rf[u]=V(rr[u]-yf),bf[u]=V(bb[u]);}Zy V ct(S u,S v,Zi e)Q{X z=rr[u]+bb[v]-(e&Yr*j2+(e Xx;R V(zi*Xs z-yf,0.,j3));}Zy X wa(S x,S y,S z,S A,S qP,S qN,Zi e,Zi f,Zi g,Zi h,Zi i,Zi j)Q{R ct(x,qP,e)+ct(y,qN,f)+ct(z,A,g)-ct(x,A,h)-ct(y,qP,i)-ct(z,qN,j);}Zy X js(Ya)Q{if(!zi||Vy)R 0.;Yf=X0;S x=a?U[a-1]:N,y=U[b-1],z=U[c],A=U[a],qP=U[b],qN=c+1<N?U[c+1]:N;R wa(x,y,z,A,qP,qN,qd[x][qP],qd[y][qN],qd[z][A],Vg[x],Vg[y],Vg[z]);}}zt;Zt bv{Zt Way{X3 a,b;S fp;};Zt ry{Way ff[2];};ry rz L L;Zt wb{X3 i,j,x,y;};wb x8(Ya,S g Z l=W,c=Vw,h=Ug;S zh=g==l?h:g==c?l:c,gk=g==l?c:g==c?h:l;S a=U[g-1],b=U[g],x=Xm(zh-1),y=Xm(gk)U2{(X3)a,(X3)b,(X3)x,(X3)y}Wj wc(wb u E xx)Ud(u.i,u.j),Ud(u.x,u.y);J&h=rz[u.i][u.j]F
n=2;S k=0;Vf k<n-1&&(h.ff[k].a!=u.x||h.ff[k].b!=u.y))k++Zh;k;k--)h.ff[k]=h.ff[k-1];h.ff[0]={u.x,u.y,vv.at}Ql ft(Yc,S g,v3::nj*cr,S tc Z a=U[g-1],b=U[g];J&h=xx?rz[b][a]:rz[a][b]F n=2;H v=0;v<n;v++){J q=h.ff[v]Y!q.fp)Y8 S x=q.a,y=q.b;if(xx)Ud(x,y)F i=x<0?0:Yi[x]+1,j=y<0?N:Yi[y]Y i==g||j==g)Zg J js=Xb p,S q,S k E p==q||p==q+1||p<1||q>=N||k<0||k>N||tc>=60)R;if(p<q?(p<k&&k<q):(k<=q||k>=p))R;if(k==q||k==p)R;cr[tc++]={p,q,k};}Y j<N)js(g,j,i);Xy i>0)js(i,g,j);}R tc;}}kk;Zt Memo{Zt Cell{M xu;S fp;V j4;}gl[65536];M m5(Ya){M x=U[W]*509+U[Vw],y=U[X0]*509+U[Vw-1];M z=(Xm(W-1)+1)*509+Xm(Ug)+1;R x*0x9137bc35u+y*0x9e3779b9u+z*0xa92d143du;}}gm;Xe jq;Wf ks;Y7 S gn=5;Wf z2(Z2,qb&w,Q Qp,X j4,X qf,X qa,S q8 E q8==q6)ks=false,jq=8;M xr=gm.m5(Xn;J&m6=gm.gl[xr W3];V nl=j4;if(m6.fp&&m6.xu==xr&&vv.at-m6.fp<1024&&j4<=m6.j4+.024*zw)Wg k9=w.zh(m);m2[q8]={Up,s.Gi,s.Ei};J no=[]Vi{Z6}F v=w.xe(s,m,k9,no)Y v==w.qw)Z6 ur(s,w,m,v);j4-=v*qa;S nm[3]={W,W+Ug-Vw,Ug}F g=-1;X gp=1e5;J we=Xb k E k<=0||k>=N)R;S x=U[k-1],y=Xi;Zi e=Vg[x]T z=(e&Yr*Xp-.002*((e U7*.001)-pn[x]-vs[y]Y z<gp)g=k,gp=z;}C t=0;t<3;t++Z k=nm[t];we(k);vh[q8][t]=Xm(k-1);bu[q8][t]=Xm(k);}Yh=q8+1;k<=q6;k++)Z8<3;j++Z x=vh[k][j]Y x>=0&&Xm(Yi[x]+1)==bu[k][j])we(Yi[x]+1)O g>0 Ue=U[g-1],v=U[g]F j3=I jg[u],m3)F n=I ne,nr[v])T qi=q8?-zy:0.,yg=Wp j5=q8?-zy-m0*zw:0.;X wf=q8?m1*zw:0.;qv us,vi;S gq=N,gs=N;Q Z4 py=q8&&!ks;X Xu=qi,kh=0.;S ut=j3+n;S m7=ut?bt:0;v3::nj ja[64]F tc=zz.gi(s,g,ja,gn);tc=kk.ft(s,g,ja,tc);Y2)Xe ci[136],cj[136],ck[136]F ns=0;Yq*qK=U.Vd,*qF=Yi.Vd;Q e8*TO=B,*TP=Yl;H t=tc;t--;){J&o=ja[t]Y o.i==o.j||o.i==o.j+1)Zg ci[ns]=o.i;cj[ns]=o.j;ck[ns++]=o.k O m7 Z pi[12],pj[12],k0[12],k1[12],l0[12],h1[12],h8[12]C z0=0;z0<ut;z0++Z z=j3==n?(z0>>1)+((z0&1)?j3:0):z0,i=g,j=g;if(z<j3)j=qF[pl[u*24+z]Xw];Ym i=qF[yd[v][z-j3]]+1;Q Z4 in=i>j;Yq a=in?j:i,b=in?i:j;pi[z0]=i;pj[z0]=j;h8[z0]=2*Ut i!=j)&(i!=j+1));k0[z0]=in?b:a;l0[z0]=in?a+1:0;k1[z0]=in?a:b;h1[z0]=in?b-1:N;}W9,z=0,ke=1;t<m7;t+=2){ci[ns]=ci[ns+1]=pi[z];cj[ns]=cj[ns+1]=pj[z];ck[ns]=P l0[z],k0[z]-ke);ck[ns+1]=I h1[z],k1[z]+ke);ns+=h8[z]Y++z==ut)z=0,++ke;}}H t=ns;t&7;t++)ci[t]=ck[t]=1,cj[t]=2;Wh qR=Ww{}+524287;X4 sf=Xp,cf=qf*qx,pf=qa,sc=.72*zw,sl=zt.j2,li=zt.j3,st=zt.zi,rm=j4;Yq*lk=(Yq*)Vg,*jn=(Yq*)qd;J fu=[](VI x)AL{R Yp(x,VF);};J m8=[&](VI q)AL{VI x=qu(qK,q-(q>0?Ww{}+1:Ww{}))U2 q==0?Ww{}+N:x;};J yh=[&](VI q)AL{VI x=qu(qK,q+(q==N))U2 q==N?Ww{}+N:x;};J w0=[&](VI x,VI y,VI e)AL{VF z=(VF)qu(zt.rf,x)+(VF)qu(zt.bf,y)-fu(e&qR)*sl+fu(Ww((VU)e U7)*2e-6f;z=z>0?z:(VF){}U2 z<li?z:(VF){}+li;};Y2)D V wg[136];D M Wo z5[17];{X4 gp=V(j5)-1e-6f;W9;t<ns;t+=8){Wh qE=*(VI*)(ci+t),qJ=*(VI*)(cj+t),K=*(VI*)(ck+t),eu=qE<qJ?qE:qJ,r3=qE+qJ-eu,qH=eu<K?eu:K,qO=r3>K?r3:K,qN=qE+qJ+K-qH-qO;VI ok=(K!=eu)&(K!=r3)&~((qH==W)&(qO==Ug)&(qN==nm[1]))Y!w.z6)ok&=(fv(w.fn,qH)+qO-qN<=8)&(fv(w.fm,qN)+qN-qH<=8);Wh x1=m8(qE),y1=yh(qE),x2=m8(qJ),y2=yh(qJ),x3=m8(K),y3=yh(K);Wh f1=qu(jn,x1*505+y2),f2=qu(jn,x2*505+y3),f3=qu(jn,x3*505+y1);Wh l1=qu(lk,x1),l2=qu(lk,x2),l3=qu(lk,x3);Q VU A=(VU)(f1+f2+f3),qC=(VU)(l1+l2+l3);Wh po=qu(TO,qE),pp=qu(TP,qE);VF m9=rm+fu(Ww(A&(VU)qR)-Ww(qC&(VU)qR))*sf-fu(Ww(A U7-Ww(qC U7)*2e-6f-(fu(qu(TO,K)-po)*fu(qu(TP,qJ)-pp)-fu(qu(TP,K)-pp)*fu(qu(TO,qJ)-po))*cf;if(w.q0)m9+=pf*fu(qu(w.q1,qO)-qu(w.q1,qH))Y st){ok&=m9+sc>gp;m9+=st*(w0(x1,y2,f1)+w0(x2,y3,f2)+w0(x3,y1,f3)-w0(x1,y1,l1)-w0(x2,y2,l2)-w0(x3,y3,l3));}*Y1(wg+t)=m9;z5[t>>3]=ta(ok&(
m9>gp));}}W9;t<ns;t+=8){for(M f=z5[t>>3];f;f&=f-1 E wg[t+Uk(f)]<=V(j5)-1e-6f)Zg Yq q=t+Uk(f),i=ci[q],j=cj[q],k=ck[q],a=I i,j),b=P i,j),qH=I a,k),qO=P b,k),qN=a+b+k-qH-qO;Yq xi=i?qK[i-1]:N,yi=i<N?qK[i]:N,xj=j?qK[j-1]:N,yj=qK[j],xk=k?qK[k-1]:N,yk=k<N?qK[k]:N;Q ll po=TO[i],pp=TP[i];qv h;h.a=qH;h.b=qN;h.c=qO-1;h.dC=(TO[k]-po)*(TP[j]-pp)-(TP[k]-pp)*(TO[j]-po);Zi e1=qd[xi][yj],e2=qd[xj][yk],e3=qd[xk][yi],A=e1+e2+e3,qC=Vg[xi]+Vg[xj]+Vg[xk];h.ph=S(A&Yr-S(qC&Yr;h.pk=S(A U7-S(qC U7 T m9=j4+h.ph*Xp-.000002*h.pk-h.dC*qf*qx;S d=w.zh(h)T bw=0;if(zt.zi E m9+qa*d+.72*zw<=j5)Zg m9+=bw=zt.wa(xi,xj,xk,yi,yj,yk,e1,e2,e3,Vg[xi],Vg[xj],Vg[xk])O m9+qa*d<=j5 Uc p=w.xe(s,h,d,Xb z){R m9<=qa*z+j5;})Y p==w.qw||m9<=qa*p+j5 Ul fx=j4+xm(s,h,1,qf)+bw;X jz=fx-qa*p;if(jz<=j5)Zg array<ll,3>xu{Up+h.dC,s.Gi+h.ph,s.Ei+h.pk}F ix=q8;Vf ix<=q6&&m2[ix]!=xu)ix++Y ix<=q6)Zg if(jz>0 E vv.m4(s,h,jz)||!qj(s,h))Zg J bx=kk.x8(s,h,g)Y q8&&jq){--jq;if(z2(s,w,h,p*qa,Wt(bx);Ye}}kk.wc(bx);ur(s,w,h,p);Ye}{J nn=Xb x,S y,Zi e E x==N||y==N)R 0.;X q=Wr U2 q-(e&Yr*Xp+.002*((e U7*.001);}T cr=P{nn(xi,yj,e1),nn(xj,yk,e2),nn(xk,yi,e3)});jz+=I wf,y8*cr)Y jz<=(py?Xu:qi)Uc x=qK[qH],y=qK[qO-1]Y nf-fo[x][y]<vg)jz-=y9*zw;if(jz<=(py?Xu:qi)||!qj(s,h))Zg if(jz>qi E py)vi=us,Xu=qi,kh=yg;qi=jz;us=h;yg=fx;gq=x;gs=y;}Xy h.a!=us.a||h.b!=us.b||h.c!=us.c){vi=h;Xu=jz;kh=fx;}j5=P j5,(py?Xu:qi)-wf);}W8 us.b){bv::wb ff=kk.x8(s,us,g)Y z2(s,w,us,yg,Wt(ff);Ye}fo[gq][gs]=nf;if(vi.b&&!ks){ks=true;bv::wb ff=kk.x8(s,vi,g)Y z2(s,w,vi,kh,Wt(ff);Ye}}}}qv np;np.a=W;np.c=X0;np.b=nm[1];np.dC=-V5;np.ph=-m.ph;np.pk=-Qq;ur(s,w,np,-v);m6={xr,vv.at,nl};Z6}Zt tb{S w1=0,n L,zq L;Zu jo(Yc){++w1 X7 Ue=Xi,v=Xm(k+1)Y n[u]&&zq[u]==v)n[u]++;Ym n[u]=1,zq[u]=v;}}X zi Yu Q{R n[a]&&zq[a]==b?I 1.,X(n[a])/P w1,1)):0.;}}xo;Zt wh{using bz=Zn;Y7 S qR=3841,qI=8192,K=12288,qJ=4096;Zt Arc{X3 v,kg;};Zt b3{S r4,qp;X wg;};Zt r5{bz xu;S td;ll yl;bz ew;};Zt Map{r5 v4[qR+1]F ql=0;S jd[qI]={};Xt Wz[4][qJ],qp[4][qR+1];Zu xz(){ql=0;Un(jd,0,Yv(jd));Un(Wz,0,Yv Wz)Ql qk(bz x){M g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Vf jd[g]&&v4[jd[g]].xu!=x)g=(g+1)&(qI-1)U2 g Ql js(bz x,bz ew=0 Z&i=jd[qk(x)]Y!i){i=++ql;v4[i]={x,-1,0,ew}C b=0;b<4;b++){J&w=Wz[b][(ew>>(b*12))&(qJ-1)];qp[b][i]=w;w=i;}}R i;}}te[2];b3 gt[2][K];Arc tf L[K];Xt p[qR]L;bz xu X5,w6[qR],h9 L,ti[qR]F n=0;S size=3840;X q3=0.283,qp=q3;wh(){RNG r(93979)C z=0;z<512;z++){xu[z]=(r.Ub&~511ull)|z;if(z<505)h9[z]=r.Ub&~(bz(qJ-1)<<((z&3)*12));}}Zu d6(Yc,X qz E qz<qp||n>=size||n>=qR-1)R;Vk(U.Vd,N,p[n++]);qp+=(.985-q3)/size Wj wi(Z2,X jx,S ym=0,X qf=1.){Vk(U.Vd,N,p[n])F r=n+1-ym Y5(w6,r,0)Y5(ti,r,0);Map*x=te,*y=te+1;b3*u=gt[0],*v=gt[1];x->xz();x->v4[x->js(0)].td=0;u[0]={N,-1,0}T j2=Wc;X qi=1e-12;S end=-1,r6=-1;X zo=0;J w=[&]Yu{Zi h=qd[a][b]U2(h&Yr*j2-(h Xx;}F by[qR]X7 E!(k&3)&&Zw>jx)Y8 y->xz();Z8<r;j++Z v=p[j+ym][k];w6[j]^=xu[v];ti[j]^=h9[v];by[j]=y->js(w6[j],ti[j])Ql q=0;S bo=Xi,yz=k?U[k-1]:N;zo+=w(yz,bo)-B[k]*jk[bo]*qx*qf;H h=1;h<=x->ql;h++){r5&xd=x->v4[h]Y xd.td<0)Zg H b=0;b<4;b++)H t=y->Wz[b][(xd.ew>>(12*b))&(qJ-1)];t;t=y->qp[b][t]){bz q4=xd.xu^y->v4[t].xu;S z=q4&511 Y(z&3)!=b||z>=N||q4!=xu[z]||lo[z]>k||hi[z]<k Ul fx=-1e30;S sa=Qr i=xd.td;i>=0;i=u[i].qp Wv f=u[i].wg+w(u[i].r4,z)Y f>fx)fx=f,sa=i;}fx-=xd.yl*jk[z]*qx*qf;r5&to=y->v4[t];to.yl=xd.yl+qQ[z]Y q>=K)Zg tf[k][q]={(X3)z,(X3)sa};v[q]={z,to.td,fx};to.td=q;if(t==by[r-1]Z zq=k+1<N?U[Vo:N;X f=fx-zo+w(z,zq)-w(bo,zq)Y
f>qi)qi=f,end=k,r6=q;}++q;W8!q)Y8 Ud(u,v);Ud(x,y)O end<0)R;J pz=U;Yh=end;k>=0;k--){J a=tf[k][r6];r6=a.kg;pz[k]=a.v O zk(pz)&&dw(pz)>s.qD()+1e-12 E xy(pz)<=qP)s.xz(pz),Us Xy qf<2.5&&Zw<jx)wi(s,jx,ym,qf==1.?1.5:2.5);}}};D wh fg;Zt Flow{Zn wj L[8]={};Xt kg L={},va L={}F wk=Wp ur=1.,r7=1.,uu=1.,uv=-1.;Zu p3(Yc,X qr Z r8=0,js=0,gu=0 X7 Ue=Xi,v=k==Uf?N:U[Vo;Zn&jd=wj[u][v/64],h=1ULL<<(v&63);r8+=v!=kg[u];js+=!(jd&h);jd|=h;gu+=I 12,abs(va[u]-k));va[u]=k;kg[u]=v O++wk==1)R;X z=r8+.03*N;ur+=.2*(X(r8)/N-ur);r7+=.2*(js/z-r7)T tj=Xs gu/(9.*z)-(1.23-.46*qr),-.55,.55);uu=exp(0.5625*tj)T nq=r7;if(uv<0&&qr<jp&&qr>=.18&&nq<0.07){uv=qr;jp=qr;}}}vw;Zt tk{S yo=1,nu=12,gv=5;S gw=2048,ui=5;X yp=.35,q3=.28;Zt tl{ll q7;X xu;S mc,jz,gx,q4;};Zt r9{tl a[16]F n,nv;Zu cq(tl q Z j=n++;Vf j&&a[j-1].xu<q.xu)a[j]=a[j-1],--j;a[j]=q;}};Zt fy{qv m;S ha=0,q4=Wp zm=0,xu=0;};Xg nw(X amp,M ug,S u,S v){R amp*y7[((ug^M(u*509+v))*0x9e3779b9u)W3];}Z4 ny(Yc,Q qb&w,S h,X qf,X qa,X z9,X fz,M ug,fy&pz){r9 x7[41],zv[41]F wl[2]={};Vh j2=Wc;Q Z4 b4=kb+s.G>=1.;Yq f=U[h-1],t=U[h];M z8=qd[f][t]C za=0;za<2;za++Z n=za?N-h:h;J n0=za?zv:x7;H vj=0;vj<=I n-1,nu);vj++Z i=za?h+vj:h-vj;S u=za?X9:U5 Y V7(u,h-1+za)>8||(!vj&&yo==2))Zg J&q=n0[wl[za]];q.n=0;q.nv=u Y!vj)q.cq({0,0,h,0,0,0});Ym H jf=1;jf<=I n-vj,gv);jf++Z c=za?i+jf:i-jf;qv m;W=za?h:c;Vw=i;X0=(za?c:h)-1 Y!qj(Xn)Y8 S q4=w.xe(s,m,w.zh(m),[]Vi{Z6})Y q4==w.qw Uc p=c?U[c-1]:N,d=c<N?U[c]:N;M k9=qd[p][d]+qd[U5][X9];M x6=za?qd[p][t]+qd[U5][d]:qd[p][X9]+qd[f][d]F g=S(x6&Yr-S(k9&Yr,r=S(x6 U7-S(k9 U7;ll b5=(B[Ug]-B Qa*(Yl[i]W1[W])-(Yl[Ug]W1 Qa*(B[i]-B[W]);q.cq({b5,g*j2-r*.000002-b5*qf*qx-q4*qa,c,g,r,q4})O q.n)++wl[za];}}Uy<wl[0];a++)H b=0;b<wl[1];b++){J&x=x7[a];J&y=zv[b]F u=x.nv,v=y.nv Y(u==f&&v==t)||(yo==3&&u!=f&&v!=t))Zg M e=qd[Vq F g=S(e&Yr-S(z8&Yr,r=S(e U7-S(z8 U7 T tn=g*j2-r*.000002+z9;X tq=nw(fz,ug,u,v)T vk=Qo;Z7<x.n;Qs{J&l=x.a[i]Y b4&&l.xu+y.a[0].xu<vk)Y8 Z8<y.n;j++){J&z=y.a[j]Y b4&&l.xu+z.xu<vk)Y8 qv m;W=l.mc;X0=z.mc-1;Vw=Uw+1;m.j=X1;m.ph=g+l.jz+z.jz;Qq=r+l.gx+z.gx;V5=l.q7+z.q7;S q4=l.q4+z.q4;X d=U0,qf)-qa*q4;if(d+z9<=0 Ul q0=d+z9+tq;if(q0>pz.xu)pz={m,h,q4,d,q0},vk=Qo;}}}R pz.ha!=0;}Xd b6(Z2,qb&w,Q fy&pz){J&m=pz.m;S h=pz.ha;J b=U.Zz Y Vw<h)rotate(b+W,b+Vw,b+h)Y m.j>h)rotate(b+h,b+m.j,b+Ug);s.ze(W,X0)Uq;w.jo(s,m,pz.q4);}Z4 gy(Uh Z h=1+Xc(Uf)Y xa&&Xc(8)<ui)h=I Uf,Yi[Qn]+1);fy a;M ug=r.Ub Y!ny(s,w,h,Um,vd[ug&4095]/zn,yp/zn,ug,a))Z6 b6(s,w,a)Y!w.q0)Us Ye}};Xd jj(Yc){Uy<N;++a){y4[a]=-1e9;H c:q9[a])y4[a]=P y4[a],sv(a,c)Vc(a,c)-k4*vs[c]);}}Xd n5(Z2,qb&w,M qe){xx=!xx;Ud(qQ,jk);Ud(kl,xt);Ud(ku,kn);reverse(p9.Zz,p9.end());Y9 Z l=lo[i];lo[i]=Uf-hi[i];hi[i]=Uf-l;yw[i]={S(qQ Qa,Qj};Ud(pn[i],vs Qa;xc[i]=0;Z8<i;j++){Ud(SR[i*N+j],SR[j*N+i]);Ud(ji[Vr,ji[j]Qa;Ud(bj[Vr,bj[j]Qa;Ud(qn[Vr,qn[j]Qa;Ud(fo[Vr,fo[j]Qa;}}W9;t<Xo;t++Z a L Y5(a,N,-1)C Z1{S v=X6[t]Y v>=0)a[v]=u;}W0 X6[t]=a[u];}qg.v0();J gz=[&](qc&x){reverse(x.p.Zz,x.p.end());x.U4;};Ud(zb,zg)Y xo.w1){tb mf{};mf.w1=xo.w1 Y5(mf.zq,N,-1 Vu a++Z b=xo.zq[a]Y b>=0)mf.zq[b]=a,mf.n[b]=xo.n[a];}xo=mf O vw.wk Z k9 L Y5(k9,N,N Vu a++){k9[vw.kg[a]]=a;vw.va[a]=Uf-vw.va[a];}Vk(k9,N,vw.kg Vu a++){vw.wj[a][N/64]&=~(1ULL<<(N%64))C b=0;b<a;b++){J&x=vw.wj[a][b/64];J&y=vw.wj[b][a/64]Y((x>>(b%64))^(y>>(a%64)))&1)x^=1ULL<<(b%64),y^=1ULL<<(a%64);}}}gz(s);gz(xn);w.xz(s)X7)w.q1[Vo=w.q1[k]+w.qO[k];Z7<fg.n;Qs
reverse(fg.p[i],fg.p[i]+N)F b7 L,b8 L;W0{S a=W7,b=U9 C v:kl[u])a=P a,X1+1)C Ux)b=I b,X1-1);b7[u]=a;b8[u]=b;}Vh wa=.47,dis=.65,q7=.72;W0 H Vl v++U6 qn[Vq>-100. Z i=Uw,j=X1;J wm=Xb a,S k,S d Z q2=k-(d<k)T u8=X((B[k]-B[d])*jk[a]-(Yl[k]W1[d])*qQ[a])*qx;S ke=P 0,P b7[a]-q2,q2-b8[a]))U2 q7*Xs u8,-.4*zw,2.*zw)+dis*zw*I 1.,.24*ke);}T rn=I wm(u,j,i),wm(v,i+1,j));qn[Vq=sv(u,v)*s.qm-.002*rv(u,v)-.075*bj[Vq-wa*(rn+zw*.55*abs(i-j)/N);}jv(s);z4();mo(qe);zs();s.U4;xn.U4;jj(s);k6(s);}Y7 S v5=32,wn=5;Y7 X w2=.29,tr=1.3;Wf hb(Uh Ue=Xc(N)Y xa&&Xc(3)==0)u=Qn F v=vb[u][Xc(32)]Xw;if(Xc(3)==0&&nr[u]){v=u;u=U1,5))]Ql b=Uw+1,c=X1 Y b+2>c)Wg l=I b,1+Xc(wn)),q=I N-c,1+Xc(wn))Y Xc(2))l=zg[u]Y Xc(2))q=zb[v]F a=b-l,d=c+q;if(a<0||d>N)Wg fd=P{b+1,W7-4,U3-5}),fe=I{c-1,U9+6,Uv+5})Y fe<fd)Z6 ll qH=Wl,qA=B[d]-B[c],qK=Wm,qF=Yl[d]W1[c]F Va[d-1],i=a?U[a-1]:N,j=d==N?N:U[d],f=U[b],t=U[c-1];M js=qd[i][f]+qd[t][j]+qd[Vq;M sub=Vg[i]+Vg[u]+Vg[t]+Vg[y]T uk=tr/zn;X qi=0;tk::fy pz;H h=fd;h<=fe;h++Z k=U[h-1],z=U[h];M A=js+qd[k][x]+qd[y][z],B0=sub+Vg[k];qv m;W=a;Vw=b;m.j=c;X0=d-1;m.ph=S(A&Yr-S(B0&Yr;Qq=S(A U7-S(B0 U7;V5=(B[h]-B[b])*qK-(Yl[h]W1[b])*qH+(Yl[c]W1[h])*qA-(B[c]-B[h])*qF;X kh=vd[r.Ub&4095]*uk;X ex=m.ph*Wc-Qq*2.e-6-V5*qf*qx+kh;if(ex+qa*w.zh(m)<=qi)Zg qv p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;J no=[]Vi{Z6}F x7=w.xe(s,p,w.zh(p),no)Y x7==w.qw Uc zv=w.xe(s,p2,w.zh(p2),no)Y zv==w.qw Ul q4=U0,qf)+kh-qa*(x7+zv)Y q4<=qi||!qj(s,p)||!qj(s,p2))Zg qi=q4;pz={m,h,x7+zv,q4,q4}O!pz.ha)Z6 tk::b6(s,w,pz)Y!w.q0)Us Ye}Zt sb{X3 hc[32]L;S at=Wp ts=-1;X p3(Yc,S n,X f0,S jt,X vl,X jh Z v6=0,xr=at++%n;Y9 Ue=X9,v=Xm(i+1);v6+=hc[xr][u]!=v;hc[xr][u]=v O at<=n)R 1.;X v7=(v6+.05*N)/(jt+.05*N)T bo=(N*(1.-exp(-vl*8192*n*.46/N))+.05*N)/(f0+.05*N)T se=Xs v7/bo,.35,2.5)Y ts<0)ts=se;ts+=.17*(se-ts)U2 pow(ts,jh);}}tt;Zt sg{X c L,p L,g0 L,bb L;Zu x6(){Vk(pn,N,g0);Vk(vs,N,bb);Vk(pn,N,c);Vk(vs,N,p)Wj tu(){Vk(g0,N,pn);Vk(bb,N,vs)Wj n6(Yc Wv xv=.05;X um=.92;X yq=.1;H i=1;i<N;i++Ue=U5,v=X9;M q=qd[Vq T n7=(q&Yr*Xp-(q Xx;X err=n7-c[u]-p[v]T d=xv*Xs err,-zw,zw)T r=.5;c[u]+=r*d+yq*xv*(g0[u]-c[u]);p[v]+=(1.-r)*d+yq*xv*(bb[v]-p[v]);}X y=0;Y9){pn[i]=g0[i]+um*(c[i]-g0 Qa+y*.5;vs[i]=bb[i]+um*(p[i]-bb Qa+y*.5;}}}vm;Zt hd{X vn=-0.9926;Z4 n9(Ya,X ex,X z9,X qz,Xv yr,Z4 he,Q qb&w,X qa E ex+z9<yr-1.78*zw)Z6 J x9=Qu x=X9,y=U[j];M q=qd[x][y]U2(Wr-(q&Yr*Xp+(q Xx)/zw;};Yf=Ug;X d0=x9(a-1,b),d1=x9(b-1,c),d2=x9(c-1,a)T h=P{d0,d1,d2}),g=d0+d1+d2-h-I{d0,d1,d2})T q=(ex+z9)/zw;X xu=(0.37025)*(1.)+(0.1487)*(qz)+(1.2146)*(1./(zn*zw))+(0.09235)*(I 1.,z9/zw))+(0.4611)*(I 2.,q))+(0.2091)*(h)+(-0.895)*(g)+(-0.2493)*(Xs V5*qf*qx/zw,-1.,1.))+(-0.46725)*(X(qz>=jp));J wy=Qu x=X9,y=U[j];M q=Vg[x]U2(Wr-(q&Yr*Xp+(q Xx)/zw;}T p0=wy(a-1,a),p1=wy(b-1,b),p2=wy(c-1,c);xu+=(1.4348)*(P{p0,p1,p2}));xu-=(0.273175)+.9926;Z4 tv=xu>=vn;vn=Xs vn+.0022*(tv-(.72*(.45+qz))*he),-6.,2.)U2 tv;}}f4;Zt ey{Y7 S je=8;S at L,ys=0,n=0,vh L;qc wx;qb f5;Zu jr(S u E u>=0&&at[u]!=ys)at[u]=ys,vh[n++]=u Wj cb(V6&r){++ys;n=0;jr(xa&&!(je&32)?Qn:Xc(N))F ut=I N,je&1?8:je&2?55:20)Y je&4 Z l=Xs Yi[vh[0]]-Xc(ut),0,N-ut)C j=l;j<l+ut;j++)jr(U[j])U2;}W9;n<ut&&t<n;t++Ue=vh[t],a=Uw,v=Xm(a+1)Y je&8){jr(v);jr(Xm(a-1));}Z8<3;j++E jg[u]Z y=pl[24*u+Xc(I 6,jg[u]))]Xw;jr(Xm(Yi[y]-1))O v>=0&&nr[v])jr(U1,6))])O Xo Z y=X6[Xc(Xo)]Y y>=0)jr(Xm(Yi[y]-1));}}}Z4 jw(V6&r,Qp Ue=vh[Xc(n)],i=Uw+1,
j;if(i<N&&nr[X9]&&Xc(2)Z v=X9;j=i;i=Yi[U1,7))]]+1 Uu{S v=vb[u][Xc(32)]Xw;if(Xo&&Xc(6)==0)v=X6[Xc(Xo)Uz j=X1 O i==j||i==j+1)Z6 Z4 za=Xc(2)F jf=Xc(2)?1:Xc(2)?1+Xc(5):za?zb[U[j]]:zg[U5]Y i<j){W=za?i:P 0,i-jf);Vw=za?j:i;X0=(za?I j+jf,N):j)-1 Uu{W=j;Vw=za?I i-1,j+jf):P j+1,i-jf);X0=i-1 O Vw==W||Vw>X0)Z6 z3(Xn;Ye}S cp(Uh,X qs){cb(s,r)F tw=je&16?256:je&64?4096:1024;S wo=0,p4=0;wx=s;f5=w;J ji=[&](){R s.qD()-qa*w.q0-(qf-1.)*Up*qx;}T top=ji()T k9=zy;Yd<tw;++k E!(k&255)&&Zw>qs)Y8 X t=(je&128?.95:je&256?2.85:1.78)/zn;t*=P.12,1.-X(k)/tw);qv m Y!jw(s,r,m)Uc zh=w.zh(m)T xe=U0,qf)T j4=xe+vd[r.Ub&4095]*t Y!(je&512))j4+=zt.js(Xn Y j4+zh*qa<=-(je&1024?.6:.28)*zw||!qj(Xn Uc d=w.xe(s,m,zh,[]Vi{Z6})Y d==w.qw)Zg if(j4>d*qa E vv.m4(s,m,j4-qa*d))Zg ur(s,w,m,d)Uu{zy=t*vf;q6=ve Y!z2(s,w,m,j4,Um,q6))Zg}++wo;vv.x8(s)Y!w.q0)qo(s)T q=ji()Y q>top){wx=s;f5=w;p4=wo;top=q;W8!(je&2048)||!wo){s=wx;w=f5 Uu p4=wo;zy=k9;if(p4){vv.x8(s);}R!!p4;}}j6;Xg w3=.5;Xd cd(Z2,RNG&zf,X qs,X yp=Uj,X si=0.0 Wv iq=w3>0||yp<.5?s.qm:1/k2;if(yp>.5&&N>=50)jm(iq);vm.x6();zt.xz()T vo=.12;Vh g1=0.11,tx=1,ty=0.982,CH=0.059,hf=.058;Yq yo=1,kj=4,ui=6;Vh ce=1.82,w4=.35,hg=0.747;gb=2;gc=.6;X qq=1./k2;jb=29000/(qq*100+.002);V9){xc[i]=0;Z8<N;++j)ji[Vr=S(jb*(qq*sv(i,j)-.002*rv(i,j)));}jb*=qx;Vh g2=0.874,mv=1.4,rho=.27,cg=.05;X ts=-1;S uw L;Y9)uw[X9]=Xm(i+1)F tz=8;Yq g3=256;bp=1.18;v2=1;gh=7;bq=5;if(N>=50)for(X&d:y7 Wv u=(Vn(1048576)+.5)/1048576.;d=-log(-log(u));}y8=.82;m0=.34;m1=.7;zw=Qt,iq);ve=12;vf=1.63;bt=30;m3=5;jp=.039;Vh ch=0.76,g4=1,f6=1.5;Yq mg=8;y9=.30;vg=3;Vh g5=2.52;ne=m3;if(ne&&N>=50)zs()T qr=0;Vh hh=g5*1.875,b9=.018;Yq g6=7;uq=4;pw=6;ms=4;mt=ro;Z7<4096;Qs vd[i]=-log((i+.5)/4096.);c2=13;pq=4;mp=2;ro=6;mr=6;c3=1.5;yz=.06;c5=.05;Q Z4 t1=N>=20,qy=yp>0.5;if(qy){Xo=qg.qk=0 Y5(zb,N,1)Y5(zg,N,1);}X zj=zw;X T0=t1?zj*(qy?0.38:0.135):yp*k7(s,zf,1)T hj=t1?zj*0.055:T0*1e-4;X zn=Uj/T0,hl=0.0;long zq=Wp q3=Zw Y yp>.5)q3-=w3/(1-w3)*(qs-q3)T cl=Uj/P 1e-9,qs-q3);Us long zp=0,q5=0;qb xw;qc g7;X t2=Yj;S g8=0 Zh Q J&jd:xt)g8+=S(jd Y6);Q M qe=N<50?0u:(4*g8<N?6:13);Yq fq=15-yo;if(qe)mo(qe),s.U4;U.reserve(N+16);Z4 j7=W5&&Up<=qP;if(j7){fill_n(xw.zl,N,4);xw.xz(s);xw.z6=true;W0 if(W7||U9!=Uf)xw.z6=Zo}X p5=Uj;S zu=0;Vh g9=(W5)?jy(s):0.0;X qa=0.0,qf=Uj;J j8=[&](){j7=Zo if(!Wk)R;J p=pg(U)Y zk(p)&&xy(p)<=qP)s.xz(p);Ym s=xn;Wk=0;Us}F p6=0,hn=0,ea=Wp v8=.625;X wp=.385;constexpr X ho=.92,t3=1.1,t4=.28;constexpr S f7=15;RNG yt(zf.s^0xd6b88aa9476ULL);D tk f8;RNG t5(zf.s^0xabb195c18ULL)T m5=0 Zh;;q5++E(q5&255)==0 Wv t=Zw;nf=1+vg+S(q5>>10)Y t>qs)Y8 X qz=(t-q3)*cl;qr=qz;if(qy&&qz>=m5){printf("%.2f %.1f %ld %.3f;",m5,1e3*t,q5,s.qD());m5+=.1;}ve=qz<.44?12:12;tz=qz<.42?10:11;mp=3+(qz<.45?-1:1)*1;if(j7&&qz>=wp&&qz<.956&&!(q5&16383)){wp+=.25;vo=qz;vm.tu();n5(s,xw,qe);zz.xr();vm.x6();t2=-1e20;J t6=[](J jd Z kg L Y5(kg,N,-1);Y9)if(jd[i]>=0)kg[jd[i]]=i;Vk(kg,N,jd);};t6(uw);Yd<I f7,tt.at);k++)t6(tt.hc[k])O j7&&qz>=vo){vo=qz+.052;if(qz>=.12&&qz<.959)zt.jo(s,qz);Ym zt.zi=0. O j7&&j6.je&&qz>(j6.je&4096?.58:.12)&&qz<.958&&!(q5&(j6.je&8192?4095:j6.je&16384?32767:16383))){zp+=j6.cp(s,xw,yt,zn,Um,qs)O j7&&qz>=w2&&!(q5&(v5-1)))Z8<P 1,256/v5);j++)zp+=hb(s,xw,zf,zn,Um)Y j7&&f8.yo&&qz>=f8.q3&&qz<.982&&!(q5&(f8.gw-1))&&f8.gy(s,xw,t5,zn,Um))++zp;if(W5&&qz>=.08+xo.w1*.15)xo.jo(s)Y W5&&!(q5&16383))vw.p3(s,qz)Y W5 E!fg.n&&qz>=fg.qp){vm.tu();jm(s.qm);jv(s);z4();mo(qe)
;zs();vm.x6();}fg.d6(s,qz)O W5&&qz>=v8&&qz<.975&&!Wx){v8+=.085;qc b=xn;X f=kf;fg.wi(b,qs,P 0,fg.n-960))Y kf>f+1e-12&&kf-s.qD()+qa*Wk>(qf-1)*(xn.q7-Up)*qx){s=xn;s.U4 Y j7){Wk=0;xw.xz(s);}W8 N>=20&&(q5&16383)==0 E!q5||(q5&Xk==0)jj(s);k6(s)O qe E qz>=.03 E!(q5&4095))vm.n6(s)O(q5&8191)==0)kd(s,zf)Y qy&&(q5&4095)==0 Wv f=s.qD()-qa*Wk;if(f>t2){g7=s;t2=f O(q5&(zz.x4?32767:Xk)==0 E zz.x4&&Xo==16 E!(p6%8))qg.qk=12+ea++%4;Xy!(p6%2))qg.qk=6+hn++%6;Ym qg.qk=p6/2%6;}p6++;qg.d6(g7,t2);zz.xr();t2=Yj;W8(q5&511)==0 Ue=Ut q5>>8)%N);mj(s,u);mj(s,(u+1)%N);un(s,u);un(s,(u+1)%N);mm(u,qe);mm((u+1)%N,qe)O qy)qf=Uj+w4*g9*P 0.0,Uj-qz/hg);Xy si>0.0)qf=Uj+si*P 0.0,Uj-1.2*qz)O j7 Wv u=qz/ty;if(u>=Uj)j8();Ym{if(q5&&!Wk)++zu;if(q5&&(q5&8191)==0){p5=Xs p5*exp(.10*(CH*.18-zu/32.0)),.04,4.0);zu=0 Y!xw.z6&&(q5 Xw)==0)xw.d9(s);}qa=zj*.075*.25*p5*pow(2.0/.075,u*u);W8 t1&&q5&&(q5&8191)==0 Wv hp=(zp-zq)/8192.0;X eb=qe&&qy?hf:0.01;X vl=ce*(qe?1.2:Uj)*(qy?0.019:0.003)*pow(eb,qz*(1+g1*(1-qz))*tx)F p7=0;Y9 Z&h=uw[X9],v=Xm(i+1);p7+=h!=v;h=v;}X f0=N*(1-exp(-mv*vl*8192/N))T v7=p7/(f0+.02)Y W5){v7*=vw.uu;if(qz>=t4)v7*=t3*tt.p3(s,f7,f0,p7,vl,ho)O ts<0)ts=v7;ts+=(v7-ts)*rho;X xv=Xs-cg*log(.025+g2*ts+(1-g2)*hp/(vl+1e-6)),-.06,.06);hl=Xs hl+xv,-1.8,Uj);zq=zp;}zn=Uj/(T0*pow(hj/T0,qz)*exp(hl));}zy=vf/zn;qv m;X zo=-1;if(qe&&q5%g3==0 E!mz(Wb,zn,qf,j7?qa:0,zo))Zg}Xy qe&&(zf.s>>60)<(M)yo E!((zf.s&7)?gf(Wb,kj,ui):rh(Wb,kj,ui)))Zg}Xy qe&&Ut zf.s>>60))<yo+fq E Vi(zf.s>>48&15)<tz E!fan(Wb,zn,Um*I 10,Wk),zo))Zg}Xy!ga(Wb))Zg}Xy!jw(Wb,qe)Ul d=U0,qf)Y j7){d+=zt.js(Xn F k9=xw.zh(m)T z9=zo>=0?zo:vd[Vx&4095]/zn;J t7=[&](X yr E Vy||qr<b9)R;X ux=z9*(g5+qr*qr*hh)Y qr>=jp+.01&&d+ux<=yr&&Ut zf.s>>34)&15)<mg E d+ux+f6*zw<=yr&&d+z9+1.78*zw<=yr)R;J x9=[&]Yy E a<0||b>=N)R 0.;S Va[b];Zi e=qd[x][y]U2 Wr-(e&Yr*Xp+(e Xx;}T cr=P{x9(W-1,Vw),x9(X0,W),x9(Vw-1,Ug)});ux=g4*ux+ch*cr O f4.n9(s,m,d,z9,qr,zn,qf,yr,d+ux>yr,xw,qa)&&qj(Xn){q6=qr>=jp?ve:0;if(z2(s,xw,m,d+z9,Um,q6)){vv.x8(s);++zp Y!Wk)Us}}}Y d+z9+qa*k9<=0){t7(0);Zg}J x5=Xb x){R d+z9<=qa*x;}F q4=xw.xe(s,m,k9,x5)Y q4==qb::qw||x5(q4)E!Vy&&qr>=b9 Z z0=U[W],z1=U[Vw]F pay=xw.z6?0:xw.qn[W]*xw.qt(z0,W+Ug-Vw)+xw.qn[Vw]*xw.qt(z1,W);t7(qa*(pay-k9));}Zg}if(vv.m4(s,m,d+z9-qa*q4))Zg if(!(Vy==2?uj(Xn:Vy?x0(Xn:qj(Xn)E!Vy&&S(zf.s>>50&15)<g6&&rp(s,m,xw,z9,Um,zf)){zp++Y!Wk)Us}Zg}if(!Vy){Z4 ec=Zo if(qr>=jp&&qr<=.953&&d<qa*q4){q6=ve;ec=z2(s,xw,m,qa*q4,Um,q6)O!ec)ur(s,xw,m,q4)Uu{zx(Xn;xw.jo(s,m,q4);}vv.x8(s)Uu{if(d<0&&d+(zo>=0?zo:vd[Vx&4095]/zn)<=0)Zg if(!xl(Xn)Zg zx(Xn;}zp++Y!Wk&&(d>0||j7||qf!=Uj)&&Up<=qP)Us}vm.tu();j8();Us xa=0;}D uint16_t uy L L;Xe j9=0;Yz X db Yy E a<0||b<0||a>=N||b>=N||!j9)R 0.0;R I Uj,X(uy[a][b])/j9);}LX Xd t8(Z2,X qs){Yk>v9(N),uz(N);Z4 ka=true;Vf ka&&Zw<qs){ka=Zo Uy<N&&Zw<qs;a++)H jf=1;jf<=4;jf++)H hq=0;hq<2;hq++)H d=1;d<N;d++){qv m;Vy=0;if(hq==0){W=a;Vw=a+jf;X0=Vw+d-1 Uu{Vw=a;X0=a+jf-1;W=a-d O W<0||X0>=N||Vw>X0)Y8 z3(Xn Y U0)>1e-12&&xl(Xn){zx(Xn;ka=true;W8 Zw>=qs)Y8 V9 Z fs=N,lp=-1;H v:xt[X9])fs=I fs,X1)C u:kl[X9])lp=P lp,Uw);v9[i]=fs;uz[i]=lp;}Uy+2<N&&Zw<qs;++a Z x=U[a],hr=I{Uf,hi[x],v9[a]-1})C c=a+2;c<=hr;++c Z y=U[c]Y lo[y]>a||uz[c]>=a)Zg qv m{};Vy=1;W=a;Vw=-1;X0=c;vz(Xn Y U0)>1e-12&&ju(Xn){zx(Xn;ka=true;Y8}}}}Us}Xd fh(qc&xf,Uo&vy){qc xg;xg.xz(vy);Z4 t9=xf.q7>qP?xg.q7<xf.q7:xg.q7<=qP&&xg.qD()>xf.qD()+1e-12;if(t9&&zk(vy)){xf=std::move(xg);qo(xf);}}HX AI VF ht(Ur s){VF
a[4];Z7<4;Qs a[i]=Z5(s[2*i],s[2*i+1],VI{0,8,1,9,4,12,5,13})+Z5(s[2*i],s[2*i+1],VI{2,10,3,11,6,14,7,15});Z7<2;Qs a[i]=Z5(a[2*i],a[2*i+1],VI{0,1,8,9,4,5,12,13})+Z5(a[2*i],a[2*i+1],VI{2,3,10,11,6,7,14,15})U2 Z5(a[0],a[1],VI{0,1,2,3,8,9,10,11})+Z5(a[0],a[1],VI{4,5,6,7,12,13,14,15});}AI Zu f9(V*o,X4*t,Yq*ix,S n){Z7<n;i+=8)*Y1(o+i)=(VF)qu(t,*(Wh*)(ix+i));}AI VF vex(VF x){x=x>80.f?VF{}+80.f:x;x=x<-80.f?VF{}-80.f:x;VF t=x*1.44269504f;VI n=Yp(t+200.5f,VI)-200;VF r=(t-Yp(n,VF))*.693147181f;R(VF)((n+127)<<23)*(1+r*(1+r*(.5f+r*(.1666667f+r*(.0416667f+r*.0083333f)))));}AI VF vlg(VF x){VI i=Ww x;VF m=(VF)((i&0x7fffff)|0x3f800000),t=(m-1)/(m+1),q=t*t;R Yp((i>>23)-127,VF)*.693147181f+2*t*(1+q*(.33333333f+q*(.2f+q*.142857f)));}AI V hs(VF s){R s[0]+s[1]+s[2]+s[3]+s[4]+s[5]+s[6]+s[7];}AI V hm(VF s){V x=s[0]C i=1;i<8;Qs x=P x,s[i])U2 x;}Zt xs{V CLIP=50;Y7 S qL=511;Y2)V qS X5 X5,qG X5 X5,vp X5,es X5,el X5,fi X5,qR[512*520];V*al,*be,*g,*z8,*tm;Wa dd;S KS=0,K=0;Y2)S ra X5,ca X5 T ez L,hu L,ki=10,km=1,xh L,cen L,qM[506],qF[506],mu=1,hv=0,t0=0;S ed=0,qk L,k0=-1;Yk>in[506],vt[506];Zt hw{S a,b;Wa f,h;};Zl<hw>pr;Wa mar,msl;S cu[506];Zu fa(Yq*p){qM[0]=0 X7)qM[Vo=qM[k]+qQ[U8];qF[N]=0;Yh=N;k--;)qF[k]=qF[Vo+jk[U8]Wj ba(X b){ki=b;Un(qS,0,Yv qS);X4 c=ki*.01,d=-.002*ki/km;Y9){Y2)V x X5;Z8<512;j++)x[j]=-80;Xl)x[j]=c*V(sv(i,j))+d*V(rv(i,j))-b;Z8<N;j+=8)*Y1(qS[i]+j)=vex(*Y1(x+j))C j=N;j<512;j++)qS[Vr=0;qS[i][i]=0;}Z7<512;Qs Z8<512;j++)qG[j][i]=qS[Vr;nh=0 Wj bc(X qm Wv u=100*qm;Xl)ez[j]*=km/u;km=u Wj q3(X qm){km=100*qm;Yd<=Vj)in[k]V1,vt[k]V1;Xl)in[lo[j]].Z0 j),vt[hi[j]+1].Z0 j);Yk>fr;K=0 X7){Yw:vt[k])fr.Z0 Z3)C j:in[k]E fr.Xh)Z3=K++;Ym Z3=fr.back(),fr.pop_back();}}K=(K+7)/8*8;KS=K%256?K:K+8;Zm z=Zm(KS)*(N+1);dd.Xr 5*z+16,0);V*p=dd.Vd;p+=(-Qk)p/4)&7;al=p;be=al+z;g=be+z;z8=g+z;tm=z8+z;cu[0]=0;Xl)cu[j+1]=cu[j]+(hi[j]-lo[j]+8)/8*8;mar.Xr cu[N]+8,0);msl=mar;pr.clear(Vu a++)H b:xt[a]U6 hi[a]>=lo[b])pr.Z0{a,b,Wa((hi[a]-lo[a]+8)/8*8,1),Wa((hi[b]-lo[b]+8)/8*8,1)})Y5(ez,N,0.)Y5(xh,N,1.);k0=-1;}V at(S k,S j)Q{R al[k*KS+Wi*be[k*KS+Wi Wj nodes(){}Zu jd(S r){f9(qR+r*KS,qG[ra[r]],ca,K)Wj e0(S c){Y2)V t X5;f9(t,qS[ca[c]],ra,K)C Vt++)qR[r*KS+c]=t[r];}X eval(Vh*l,X*gr){++ed;X z=hv;Yq n=K/8,s0=P k0,0);Z8<N;j+=8){VF x;Qm)x[i]=j+i<N?V(ki*(l[j+i]-hu[j+i])):0.f;*Y1(el+j)=vex(x);}Un(es,0,Yv es)Y5(ra,512,qL)Y5(ca,512,qL);Xl)if(lo[j]<=s0&&hi[j]>=s0)es[Wi=el[j],ra[Wi=ca[Wi=j;H Vt++)jd(r);Yh=s0;k<Vj){VF*A=Y1(al+Qb*G=Y1(g+Qb*b=Y1(z8+Qb*e=Y1 es,s{}Y k>s0||k0<0 E k>s0)Yw:in[k])es[Wi=el[j];Xj)G[i]=b[i]*e[i]O k==s0){Xj)s+=A[i]=k0<0?G[i]:(Y1 vp)[i]Uu{Yw:vt[k]U6 ra[Wi==j)ra[Wi=qL,Un(qR+Z3*KS,0,K*4)C j:in[k])ra[Wi=j,jd(Z3);Ur qK=Y1(al+(k-1)*KS)C Vt+=8){VF v[8]={};X4*m=qR+r*KS;Xj,m+=8){VF p=qK[i];v[0]+=*Y1 m*p;v[1]+=V2+Wy[2]+=V2+2*Wy[3]+=V2+3*Wy[4]+=V2+4*Wy[5]+=V2+5*Wy[6]+=V2+6*Wy[7]+=V2+7*KS)*p;}s+=A[r/8]=ht(v)*G[r/8];}Yw:vt[k]U6 ca[Wi==j)ca[Wi=qL,e0(Z3)C j:in[k])ca[Wi=j,e0(Z3);}V t=hs(s);z+=log(t);t=1/t;Xj)A[i]*=t;}H c=0;c<K;c++)be[(Uf)*KS+c]=ra[c]!=qL;Yh=Uf;k>s0;k--){Yw:in[k]U6 ca[Wi==j)ca[Wi=qL,e0(Z3)C j:vt[k])ca[Wi=j,e0(Z3);Y2)V buf X5;VF*A=Y1(be+(k-1)*KS),*x=Y1(be+Qb*G=Y1(g+Qb*y=Y1 buf,s{};Xj)y[i]=x[i]*G[i],A[i]=VF{}C Vt+=8){VF b=y[r/8]Y hs(b)==0)Zg VF c[8]C q=0;q<8;q++)c[q]=VF{}+b[q];X4*m=qR+r*KS;Xj,m+=8)A[i]+=*Y1 m*c[0]+V2+KS)*c[1]+V2+2*KS)*c[2]+V2+3*KS)*c[3]+V2+4*KS)*c[4]+V2+5*KS)*c[5]+V2+6*KS)*c[6]+V2+7*KS)*c[7];}Xj)s+=A[i];V t=1/hs(s);Xj)A[i]*=t;Yw:in[k]U6 ra[Wi==j)ra[Wi=qL,
Un(qR+Z3*KS,0,K*4)C j:vt[k])ra[Wi=j,jd(Z3);}Un(fi,0,Yv fi);Xl)gr[j]=xh[j]>1e-3?-xh[j]:0,z-=ki*(xh[j]>1e-3?xh[j]*l[j]:0);Yh=s0;k<=Vj E k>s0)Yw:vt[k])gr[j]+=fi[Wi,fi[Wi=0;if(k==N)Y8 VF*A=Y1(al+Qb*b=Y1(be+Qb*v=Y1 fi,s{};Xj)s+=A[i]*b[i];V t=1/hs(s);Xj)b[i]*=t;if(k>k0)Xj)v[i]+=A[i]*b[i];}R z/ki;}Y7 S qI=12;X sH[qI]L,yH[qI]L,rH[qI]F nh=Wp wi(S ee,X tol){R 0 Wj ef(V yq){}Zu cm(X yq){}X df(S qA,S ee,X tol,V yq){R 0;}};Zt hx{Vm<S WN>Zt St{Zn b[WN];V v,cv,qf;S zq;};Y7 V NO=-1e30f;Y2)V nt X5,Oc X5,BT[64][256],LS[513*520]F LK=0;M Wo P8[256][8];X4*LP[513];Wa dh;V mb[513];Zl<Zl<M>>uw;Wa cs,z8;Zl<M>ci,f5,hk;Wa sk,p8;Zl<array<V,1>>dum;X occ=.8;V eps=1e-4,wbe=1,eg=1;ll bd=0,eh=0,hy=0,ei=0,e4=Wp qi=-1,dj=0;Yk>dk,jc;X vq=-1;X jx=0,rs=0,rw=1e-9;S xp=80,RR=1,RS=5;X RQ=0;Zl<Wo>bi;X RT=3,j7=.3,yq=.6;Wa ej,e5;Y2)V L1 X5 X5,L2 X5 X5;Zu xz(){ftz()C m=0;m<256;m++Z n=0;Qm U6 m>>i&1)P8[m][n++]=i Zh;n<8;)P8[m][n++]=0;}}Zu pd(Q xs&G,S xd){Yq KS=G.KS;ej.Xa(Zm(KS)*(N+2)+8);e5.Xa(ej Y6);D V y[520],z[520];Xl Z l=P lo[j],xd-1),h=hi[j]+1;if(l>=h)Zg V s=0;S n=0;Yh=h;k>l;k--E k<h)s+=G.at(k,j);V q=I 1.f,P 0.f,s));y[n]=P q,eps);z[n++]=P 1-q,eps);}Z7<n;i+=8){VF a;Zx&a,y+i,32);a=vlg(a)*V(occ);Zx y+i,&a,32);Zx&a,z+i,32);a=vlg(a)*V(occ);Zx z+i,&a,32);}Xj)ej[(h-i)*KS+G.Wi=y[i],e5[(h-i)*KS+G.Wi=z[i];}}Vm<S WN>OX Zu cp(xs&G,S qS){Yq K=G.K,n8=K/8,n32=(n8+3)/4*4;LK=G.KS;X4 cc=G.ki*qx/G.km*G.mu;uw.Xr N,{})Y qS>9999){for(J*v:{&cs,&sk,&p8})v->reserve(10*qS)Zh J*v:{&ci,&hk})v->reserve(10*qS);}pd(G,0);{X4 c=G.ki*.01,d=-.002*G.ki/G.km;Y9)Xl)L2[j][i]=L1[Vr=c*V(sv(i,j))+d*V(rv(i,j))-V(G.ki);}D Zl<W6>>xq,nx;if(qS>9999)for(J*v:{&xq,&nx})v->reserve(5*qS);xq.Xr 1,W6>{});V qf=0;Xl)qf+=jk[j];xq[0].qf=qf;xq[0].zq=K;Y2)S ag[520],ca[520]Y5(ag,520,xs::qL)Y5(ca,520,xs::qL)T x9=.2,q8=30;V ek=0;Z7<512;Qs L1[xs::qL][i]=L2[xs::qL][i]=0 Y5(LS+K*LK,K,0.f)T t0=jx>0?Zw:0,dm=0;ll dn=bd;bi.Xr N+1,0)Y xp)Yh=0,l=N;k+2<Vj)if(RQ>0?(Uf-k<=RQ*l&&l-(Uf-k)>=5)||l-(Uf-k)>=xp:(k+1)%xp==0)bi[k]=1,l=Uf-k;D Zn pm X5[WN];Zn qI[WN];Z4 pc X5;Zt MQ{V sc;M id;};Zl<MQ>mq X7){Yw:G.vt[k]U6 ag[G.Wi==j)ag[G.Wi=xs::qL;Yw:G.in[k]Z r=G.Z3;ag[r]=j;Y2)V t X5;f9(t,L2[j],ca,K)C c=0;c<K;c++)LS[c*LK+r]=t[c];}H Xf)qI[w]=0;Yw:G.vt[Vo)qI[G.Z3>>6]|=1ull<<(G.Z3&63);X4 Ts=G.qM[Vo;Q Zm n=xq Y6;V fb=0;{S c=0 Qc<n;q+=1+n/64)fb+=xq[q].qf,c++;fb/=c O jx>0&&k>40&&!(k&7)&&bd>dn Wv now=Zw,wz=(now-t0-dm)/(bd-dn),x7=jx-now;H i=k;i<N;i++U6 bi[i])x7-=rs/rw*(N-i-1);qS=I 45000.,P 3000.,x7/(N-k)/P wz,1e-9)));}V em=0,bg=0,dl X5;X4*be=G.be+k*G.KS,*ly=&ej[Ws,*ln=&e5[Ws C Vt++Z j=ag[r];pc[r]=Zo if(j==xs::qL){nt[r]=NO;Oc[r]=dl[r]=0;Zg}V w=ly[r]-eg*V(G.ki*(G.ez[j]+G.cen[j]));dl[r]=ln[r]-w;em+=w;Oc[r]=cc*qQ[j];bg=P bg,Oc[r]);nt[r]=wbe*(be[r]>0?log(be[r]+1e-30f):-69.f)+dl[r]-cc*(jk[j]*Ts-V(qQ[j])*jk[j]+qQ[j]*fb)C Xf)pm[r][w]=Qr p:kl[j]U6 hi[p]>=k E lo[p]<k)pm[r][G.qk[p]>>6]|=1ull<<(G.qk[p]&63),pc[r]=true;Ym nt[r]=NO;}}H g=0;g<n32;g++){V*t=BT[g];t[0]=Qr m=1;m<256;m++Z l=Uk(m);t[m]=t[m&(m-1)]+(g*8+l<K?dl[g*8+l]:0);}}z8.Xa(n)Y5(mb,K+1,NO);mq V1;eh+=n Qc<n;q++){Q W6>&s=xq[q];Q M Wo*y=(Q M Wo*)s.b;V a=0,b=0,c=0,d=Qr g=0;g<n32;g+=4)a+=BT[g][y[g]],b+=BT[g+1][y[g+1]],c+=BT[g+2][y[g+2]],d+=BT[g+3][y[g+3]];V x=s.v+em+((a+b)+(c+d))-cc*(s.cv-Ts)*s.qf,dp=fb-s.qf;Zn m=Qr Xf)m|=qI[w]&~s.b[w]Y __builtin_expect(m!=0,0)Z d8=0,r=Qr Xf){Zn z=qI[w]&~s.b[w]Y z)d8+=__builtin_popcountll(z),r=w*64+Vz(z);}z8[q]=NO;if(d8==
1)mq.Z0{x+nt[r]+LS[s.zq*LK+r]+dp*Oc[r],M(q<<9|r)});Zg}z8[q]=x;x+=P 0.f,dp*bg)Y x>mb[s.zq])mb[s.zq]=x;}V top=NO,mk[513]C c=0;c<=K;c++E mb[c]<=NO)Zg VF x=VF{}+NO;Ur l=(Ur)(LS+c*LK),*nz=(Ur)nt;Z7<n8;Qs{VF y=l[i]+nz[i];x=y>x?y:x;}mk[c]=hm(x);top=P top,mb[c]+mk[c]);}for(J&x:mq)top=P top,x.sc);Vh xh=qS/(1-x9);Zm xv=max<Zm>(1,n/min<Zm>(2000,max<Zm>(200,qS/16)));V f7=-1e20f;if(top<=-1e25f){qi=-1;R;}J fc=[&]Qk q,V th,V*os,M*oi)AL{Q W6>&s=xq[q];X4 bs=z8[q],dp=fb-s.qf,tp=bs+P 0.f,dp*bg);X4*p=LP[s.zq]F o=0 Zh;tp+p[0]>th;p+=24){VF sc=bs+*(Ur)p+dp*((Ur)p)[1];VI sl=((Wh*)p)[2],wd,ix=sl>>5;if(WN<=4){VI bb=*(Q VX*)s.b;wd=Z5(bb,ix)Uu Qm)wd[i]=((Yq*)s.b)[ix[i]]F m=ta(Ww(sc>th))&~ta(wd<<(31-(sl&31)));VB pb;Zx&pb,P8[m],8);VI pv=Yp(pb,VI);VF a=Z5(sc,pv);VI b=Z5(sl|S(q<<9),pv);Zx os+o,&a,32);Zx oi+o,&b,32);o+=__builtin_popcount(m);}R o;}C att=0;;att++,q8*=2){X4 wq=n*20<xh||att>4?-1e20f:top-q8;dh.Xa(Zm(K+1)*(K+16)*3+64);V*lp=dh.Vd;lp+=(-Qk)lp/4)&7;H c=0;c<=K;c++){LP[c]=lp;if(mb[c]>NO){X4 mc=wq-mb[c];Zt E2{V k;S r;}e[520]F m=0;Ur l=(Ur)(LS+c*LK),*nz=(Ur)nt;if(mk[c]>mc)Z7<n8;Qs{VF y=l[i]+nz[i]C z=ta(Ww(y>P mc,-1e25f)));z;z&=z-1 Z r=Uk(z);e[m++]={y[r],i*8+r};W8 m>24)sort(e,e+m,[](Q E2&a,Q E2&b){R a.k>b.k;});Ym H a=1;a<m;a++){E2 x=e[a]F b=a Zh;b&&e[b-1].k<x.k;b--)e[b]=e[b-1];e[b]=x;}Uy<m;a+=8,lp+=24)Qm){Z4 u=a+i<m;lp[i]=u?e[a+i].k:NO;lp[8+i]=u?Oc[e[a+i].r]:0;((S*)lp)[16+i]=u?e[a+i].r:0;}}Qm)lp[i]=NO,lp[8+i]=0,((S*)lp)[16+i]=0;lp+=24 O n*20<xh){q8=60;Y8}p8 V1;D V os[1024];D M oi[1024]V4 q=xv/2;q<n;q+=xv E z8[q]<=NO Uc m=fc(q,wq,os,oi);Z7<m;Qs p8.Z0 os Qa;}for(Zm q=xv/2;q<mq Y6;q+=xv)if(mq[q].sc>wq)p8.Z0 mq[q].sc);Zm rk=xh/xv;if(p8 Y6>rk+1){Qe+rk,Vv;f7=p8[rk];q8=P 4.,1.3*(top-f7)+1);break O wq<=-1e19f){q8=60;Y8}}Q Zm hz=2*Zm(xh)+64*(K+16)+1024;if(cs Y6<hz)cs.Xa(hz),ci.Xa(hz);Zm nc=0;J yu=[&]Qk to){p8.Xr cs.Zz,cs.Zz+nc);Qe+to,Vv;f7=p8[to];Zm m=0 V4 c=0;c<nc;c++){cs[m]=cs[c];ci[m]=ci[c];m+=cs[c]>f7;}nc=m;}Qc<n;q++E z8[q]>NO)nc+=fc(q,f7,&cs[nc],&ci[nc])Y nc>2*Zm(xh)+256)yu(xh);}for(J&x:mq)if(x.sc>f7){cs[nc]=x.sc;ci[nc++]=x.id;if(nc>2*Zm(xh)+256)yu(xh)O nc>1.25*xh+64)yu(xh);ei+=nc Y!nc){qi=-1;R Ql lg=8;Vf(1u<<lg)<nc*2)lg++;f5.Xr 1u<<lg,0);nx.Xa(nc);hk.Xa(nc);sk.Xa(nc);M m=0;X4 cu=ek;V mx=NO V4 c=0;c<nc;c++){Q M id=ci[c],r=id&511;Q W6>&s=xq[id>>9];Yq j=ag[r]Y pc[r]){Zn z=Qr Xf)z|=pm[r][w]&~s.b[w]Y z)Zg}W6>&t=nx[m]C Xf)t.b[w]=(s.b[w]|(r>>6==M(w)?1ull<<(r&63):0))&~qI[w];D Q Zn mu_[8]={0x9E3779B97F4A7C15ull,0xC2B2AE3D27D4EB4Full,0x165667B19E3779F9ull,0xD6E8FEB86659FD93ull,0xA0761D6478BD642Full,0xE7037ED1A0B428DBull,0x8EBC6AF09C88C6E3ull,0x589965CC75374CC3ull};Zn h=r*0xFF51AFD7ED558CCDull;H Xf)h+=t.b[w]*mu_[w]^h>>29;h^=h>>32;h*=0xD6E8FEB86659FD93ull;M x=h>>(64-lg),tg=h&255;X4 v=s.v+LS[s.zq*LK+r]-cc*jk[j]*s.cv-cu;S at=-1 Zh;f5[x];x=(x+1)&((1u<<lg)-1)E(f5[x]&255)!=tg)Zg M i=(f5[x]>>8)-1;Q W6>&o=nx[i];Z4 e=o.zq==S(r)C Xf)e&=o.b[w]==t.b[w]Y e){at=i;Y8 W8 at>=0){hy++Y v>nx[at].v)nx[at].v=v,sk[at]=cs[c],hk[at]=(id>>9)<<9|j,mx=P mx,v);Zg}t.v=v;t.cv=s.cv+qQ[j];t.qf=s.qf-jk[j];t.zq=r;hk[m]=(id>>9)<<9|j;sk[m]=cs[c];mx=P mx,v);f5[x]=++m<<8|tg O!m){qi=-1;R;}x9=.7*x9+.3*I.75,1-X(m)/nc)Y m>1.1*qS+64){p8.Xr sk.Zz,sk.Zz+m);Qe+qS,Vv;V c=p8[qS];M o=0 Zh M Zq<m;i++U6 sk[i]>c)nx[o]=nx[i],hk[o++]=hk[i];m=o;}bd+=m;nx.Xa(m);uw[k].Xr hk.Zz,hk.Zz+m);ek=mx;xq.Ud(nx)C j:G.vt[k]U6 ca[G.Wi==j)ca[G.Wi=xs::qL;Yw:G.in[k]Z c=G.Z3;ca
[c]=j;f9(LS+c*LK,L1[j],ag,K)O bi[k]Wv a=Zw;bh<WN>(G,k,xq);a=Zw-a;dm+=a;rs+=a;rw+=N-k-1;}}cn<WN>(xq);}Vm<S WN>Zu bh(xs&G,S k,Zl<W6>>&xq){Yq K=G.K;X4 cc=G.ki*qx/G.km*G.mu,Ts=G.qM[Vo;X4*ly=&ej[Ws,*ln=&e5[Ws,*be=G.be+k*G.KS;D V dl X5 F en X5 Y5(en,512,-1);Xl)if(lo[j]<=k&&hi[j]>k)en[G.Wi=j;H Vt++)dl[r]=en[r]<0?0:ln[r]-ly[r]+eg*V(G.ki*(G.ez[en[r]]+G.cen[en[r]]));Wa sc(xq Y6);V top=NO Qc<xq Y6;q++){J&s=xq[q];V x=s.v-cc*(s.cv-Ts)*s.qf+wbe*log(be[s.zq]+1e-30f)C e=0;e<WN;e++)for(Zn b=s.b[e];b;b&=b-1)x+=dl[e*64+Vz(b)];sc[q]=x;top=P top,x);}X e6=0;D V fi X5;Un(fi,0,Yv fi);Un(G.vp,0,Yv G.vp);G.t0=0 Qc<xq Y6;q++Wv w=j7*(sc[q]-top)Y w<-12)Zg w=exp(w);J&s=xq[q];e6+=w;G.vp[s.zq]+=w;G.t0+=w*s.cv;H e=0;e<WN;e++)for(Zn b=s.b[e];b;b&=b-1)fi[e*64+Vz(b)]+=w;}H Vt++)G.vp[r]/=e6;G.t0/=e6 Y5(G.xh,N,1.);Xl)if(hi[j]<=k)G.xh[j]=0;Xy lo[j]<=k)G.xh[j]=P 0.,1-fi[G.Wi/e6);G.k0=k;G.nh=Wp dt=G.t0-G.qM[Vo C m=k+1;m<=N;m++)G.qM[m]+=dt*X(N-m)/(N-k-1.);G.df(RR,RS,RT,yq);pd(G,k+1);}Vm<S WN>Zu cn(Zl<W6>>&xq){Yk>id(xq Y6)V4 Zq<id Y6;Qs id[i]=i;S kp=min<S>(id Y6,60);X2(id.Zz,id.Zz+kp-1,id.end(),[&]Yu{R xq[a].v>xq[b].v;});qi=vq=-1;H q=0;q<kp;q++){Yk>r(N);M c=id[q];Yh=N;k--;){M x=uw[k][c];r[k]=x&511;c=x>>9;}X g=0,e=0,t=0,co=jl X7 E k)g+=sv(r[k-1],r[k]),e+=rv(r[k-1],r[k]);co+=t*jk[r[k]];t+=qQ[r[k]];}X f=(kb+g)/(kb+100.*(Uf))*100*exp(-co*qx-.002*e)Y f>vq)vq=f,jc=r,dj=g;if(co<=qP&&f>qi)qi=f,dk=r;}}Zu go(xs&G,S qS){}};Xg KMX=.3;D xs gd;D hx bm;Wf eo(qc&xq,X jx Wv h0=w3;w3=0;Yk>p(N);Y9)p[i]=i;sort(p.Zz,p.end(),[]Yy Z x=lo[a]+hi[a],y=lo[b]+hi[b]U2 x<y||(x==y&&a<b);});gd.q3(1/(kb+88.*(Uf)))Y gd.K>(gd.pr.Xh?KMX+.2:KMX)*N)Z6 bm.xz();gd.fa(p.Vd)T top=-1;H z5=0;z5<6;z5++E z5){gd.fa(bm.jc.Vd);gd.k0=-1 Y5(gd.xh,N,1.);gd.bc(1/(kb+bm.dj));}gd.ba(20);gd.df(z5?3:6,12,8,.6);bm.jx=z5?jx:Qr w=z5?30000:100;;w*=10){bm.go(gd,w)Y!bm.jc.Xh||w>3000)break O bm.jc.Xh)Y8 if(bm.qi>top){top=bm.qi;xq.xz(bm.dk);qo(xq)O(z5&&top>0)||Zw>jx)Y8 if(bm.qi<0)gd.mu*=1.5;}bm.uw V1 Y top>0)w3=h0;R top>0;}
#undef H
#undef X
#undef S
#undef R
#undef Q
#undef D
#undef V
#undef M
#undef Y
#undef L
#undef U
#undef J
#undef Z
#undef B
#undef C
#undef E
#undef O
#undef I
#undef F
#undef P
#undef T
#undef W

static void synth(){
uint64_t z=77;auto u=[&](){z^=z<<13;z^=z>>7;z^=z<<17;return double(z>>11)/9007199254740992.;};
int n=497;string t;char q[64];vector<int>h(n);for(int i=0;i<n;i++)h[i]=i;
for(int i=n-1;i>0;i--)swap(h[i],h[int(u()*(i+1))]);
snprintf(q,64,"%d 200000 110274506791\n",n);t+=q;
for(int i=0;i<n;i++){double a=u(),b=u(),c=u(),d=u(),e=u(),f=u();snprintf(q,64,"%.3f %d %d %d\n",a*100,int(30+80*b*b+(c<.1?d*4000:0)),int(1+exp(9*e)),int(1+exp(5*f)));t+=q;}
for(int i=0;i<n*n;i++){double a=u(),b=u();snprintf(q,64,"%.3f ",i%(n+1)?(a<.9?b*9.5:b*100):0.);t+=q;}
for(int i=0;i<n*n;i++){snprintf(q,64,"%.3f ",i%(n+1)?u():0.);t+=q;}
t+="0\n";vector<int>l(n),r(n);
for(int i=0;i<n;i++){double w=u(),b=u(),c=u();w=w<.38?2:1.2*b*b;l[h[i]]=max(1.,i+1-c*w*n);r[h[i]]=min(1.*n,i+1+(1-c)*w*n);if(w>1.9)l[h[i]]=1,r[h[i]]=n;}
for(int i=0;i<n;i++){snprintf(q,64,"%d %d\n",l[i],r[i]);t+=q;}
IN.assign(t.begin(),t.end());IN.push_back(0);IP=0;
}
#define H for(int
#define X double
#define S int
#define R return
#define Q const
#define D static
#define V float
#define M unsigned
#define Y ;if(
#define L [505]
#define U s.p
#define J auto
#define Z ){S
#define B s.PO
#define C ;H
#define E ){if(
#define O ;}if(
#define I min(
#define F ;S
#define P max(
#define T ;X
#define W m.a
LX S main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Vh TL=atof(envs("ROUTE_TL","4.75"));RNG zf(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);synth();T_START=chrono::steady_clock::now();CPU_START=clock();N Wq;L0=zd();qP=zd();Qv.Xa(N);qQ.Xa(N);jk.Xa(N);dq.Xa(N);kb=0;Y9){Qv[i]=w5();qQ[i]=zd();jk[i]=zd();dq[i]=zd();kb+=Qv[i];jl+=jk[i]*L0+qQ[i]*dq[i];}SR.Xr(Zm)N*N,0)V4 Zq<Qk)N*N;Qs SR[i]=I vx(),100000u)V4 Zq<Qk)N*N;Qs SR[i]|=I vx(),1000u)<<17;S qR Wq;xt.Xr N,{});kl.Xr N,{})C e=0;e<qR;e++Ue Wq-1,v Wq-1;xt[u].Z0 v);kl[v].Z0 u);}lo.Xa(N);hi.Xa(N);Y9){lo[i]Wq-1;hi[i]Wq-1;}qB=kb+100.0*(Uf);qx=Uj/(X)qP;kc();Y9)yw[i]={S(qQ Qa,Qj}T wr=0;Uy<N;a++Wv m=Qr b=0;b<N;b++)m=P m,sv(a,b));wr+=m;}k2=P Uj,kb+0.7*wr);cy=.15;u7();jm(Uj/k2);z4();Yk>cw=kz([](S,S v){R u3(v);})Y cw.Xh||!zk(cw)){Zl<Wo>nb(N,0);cw V1;fk(nb,0,&cw)O!zk(cw))R 1;qc xq;xq.xz(cw);qo(xq)Y N>=2 E N>=12&&!eo(xq,TL*.5))for(;xq.q7>qP&&Zw<TL*.9;){qc a=xq;ul(a,zf,I TL*.96,Zw+TL*.065))Y a.q7<xq.q7)xq=a;}{S vr=0;V9)vr+=hi[i]-lo[i];zz.x4=vr>.26*N*N&&qR<2*N;X vk=N>=150&&vr>.22*N*N&&qR<3*N?.95:.95;cd(xq,zf,TL*(N<50?.962:vk),.7);xq=Wx?xq:xn;if(N>=50&&!Wx Wv tm=Zw Y fg.n)fg.wi(xq,I TL*.985,tm+TL*0.05));}}qc s=Wx?xq:xn;t8(s,TL*0.994)Y!Wx&&Zw<TL){s=xn;t8(s,TL);}}Uo&vt=(!Wx&&zk(xn.p)&&xy(xn.p)<=qP)?xn.p:xq.p;printf("end %.0f F %.6f\n",1e3*Zw,kf)U2 0;}
